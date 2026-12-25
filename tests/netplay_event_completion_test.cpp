#include "netplay_event_completion.h"
#include "netplay_referee.h"
#include "netplay_wire.h"
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { \
    if (!(condition)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #condition); std::exit(1); } \
} while (false)

// One page after another, each with its length, as they arrive.
static void put_rows(netplay::Writer &w, const std::vector<netplay::EventResultRow> &rows) {
    for (uint8_t page = 0; page < netplay::event_results_page_count(rows.size()); ++page) {
        netplay::Writer one; netplay::put_event_results_page(one, rows, page);
        w.u16(uint32_t(one.b.size())); w.b.insert(w.b.end(), one.b.begin(), one.b.end());
    }
}
static bool get_rows(netplay::Reader &r, std::vector<netplay::EventResultRow> &rows) {
    std::vector<netplay::EventResultRow> all;
    for (uint8_t next = 0, pages = 1; next < pages; ++next) {
        const size_t size = r.u16();
        if (!r.ok || size_t(r.e - r.p) < size) return false;
        netplay::Reader one(r.p, size); r.p += size;
        uint8_t total = 0, page = 0; std::vector<netplay::EventResultRow> part;
        if (!netplay::get_event_results_page(one, total, page, pages, part) || page != next) return false;
        for (auto &row : part) all.push_back(std::move(row));
    }
    if (r.p != r.e || !netplay::validate_assembled_event_results(all)) return false;
    rows = std::move(all);
    return true;
}
int main() {
    using namespace netplay;
    constexpr uint64_t second = 1000000;
    const EventFinishState active = EventFinishState::Active;
    const EventFinishState finished = EventFinishState::Finished;
    const EventFinishState totalled = EventFinishState::Totalled;
    const EventFinishState timed_out = EventFinishState::TimedOut;

    CHECK(event_completion_mode(0x2110) == EventCompletionMode::Race);
    CHECK(event_completion_mode(0x210e) == EventCompletionMode::Race);
    CHECK(event_completion_mode(0x1002105) == EventCompletionMode::Race);
    CHECK(event_completion_mode(0x100210f) == EventCompletionMode::Race);
    CHECK(event_completion_mode(0x1880221e) == EventCompletionMode::Derby);
    CHECK(event_completion_mode(0x18000224) == EventCompletionMode::Battle);
    CHECK(event_completion_mode(0x2b02) == EventCompletionMode::Race);
    CHECK(event_completion_mode(0x11f) == EventCompletionMode::Race);
    CHECK(event_completion_mode(0x82118) == EventCompletionMode::LastMan);
    CHECK(event_completion_mode(0x18000215) == EventCompletionMode::Native);
    {
        EventCompletion last;   // the host going out does not end it; one car left does
        last.reset(EventCompletionMode::LastMan, 0b111);
        last.record(0, EventFinishState::Eliminated, 1000000);
        CHECK(!last.update(1100000));
        last.record(2, EventFinishState::Totalled, 1200000);
        CHECK(last.update(1300000));
        CHECK(last.state(1) == EventFinishState::Survivor && last.state(0) == EventFinishState::Eliminated);
    }
    {
        netplay_referee::Follower guest;
        constexpr uint32_t kRam = 0x10000000;
        const auto play = [&](uint32_t from, uint32_t to, std::vector<uint32_t> words) { for (uint32_t t = from; t < to; ++t) guest.remember(t, words); };
        play(1, 40, {1, 0x00200000, 5});
        CHECK(guest.compare(36, 0, {1, 0x00300000, 5}, kRam).empty());      // an address is never taken over
        play(40, 50, {2, 0x00200000, 5});
        CHECK(guest.compare(46, 0, {1, 0, 5}, kRam).empty());               // scored here a moment before the host
        CHECK(guest.compare(47, 0, {2, 0, 6}, kRam).empty());               // a new difference waits
        play(50, 66, {2, 0x00200000, 5});
        const auto fix = guest.compare(62, 0, {2, 0, 6}, kRam);
        CHECK(fix.size() == 1 && fix[0].word == 2 && fix[0].value == 6);    // and then the host is right
    }

    EventCompletion race;
    race.reset(EventCompletionMode::Race, 0b0111);
    race.record(2, totalled, second);
    CHECK(!race.update(second));
    CHECK(race.deadline() == 0);

    race.record(1, finished, 2 * second);
    CHECK(race.deadline() == 32 * second);
    CHECK(!race.update(2 * second));
    CHECK(race.state(0) == active);
    race.record(1, totalled, 3 * second);
    CHECK(race.state(1) == finished);

    race.record(0, finished, 30 * second);
    CHECK(race.update(30 * second));
    CHECK(!race.update(31 * second));
    CHECK(race.rank(1) == 1);
    CHECK(race.rank(0) == 2);
    CHECK(race.rank(2) == 0);
    CHECK(race.state(2) == totalled);

    race.reset(EventCompletionMode::Race, 0b0111);
    race.record(0, finished, second);
    race.record(2, totalled, 2 * second);
    race.record(1, finished, 31 * second);
    CHECK(!race.update(31 * second));
    CHECK(race.update(31 * second + EventCompletion::kReportSettleUs));
    CHECK(race.state(1) == timed_out);

    // The guest crossed just before 0:00. Its first three 100 ms reports
    // were lost; the fourth arrived over the long side of a 150 ms path.
    race.reset(EventCompletionMode::Race, 0b11);
    race.record(0, finished, second);
    CHECK(!race.update(31 * second + 400000));
    race.record(1, finished, 31 * second + 450000, 31 * second - 1000);
    CHECK(race.update(31 * second + 450000));
    CHECK(race.rank(1) == 2);

    race.reset(EventCompletionMode::Race, 0b0011);
    race.record(0, totalled, second);
    race.record(1, totalled, second);
    CHECK(race.update(second));

    race.reset(EventCompletionMode::Race, 0b1111);
    race.record(2, finished, 2 * second, second + 8000);
    race.record(1, finished, 2 * second + 100, second + 2000);
    CHECK(race.deadline() == 31 * second + 2000);
    race.record(0, EventFinishState::Withdrawn, 3 * second);
    race.record(3, finished, 31 * second + 50000, 31 * second - 10000);
    CHECK(race.update(31 * second + 50000));
    CHECK(race.rank(1) == 1 && race.rank(2) == 2 && race.rank(3) == 3);
    CHECK(race.rank(0) == 0 && race.state(0) == EventFinishState::Withdrawn);

    // A delayed earlier crossing can shorten a live countdown. A crossing
    // inside the old window but outside the corrected one is a timeout.
    race.reset(EventCompletionMode::Race, 0b0111);
    race.record(0, finished, 2 * second);
    race.record(1, finished, 31 * second + 50000);
    race.record(2, finished, 31 * second + 100000, second);
    CHECK(race.update(31 * second + 100000));
    CHECK(race.rank(2) == 1 && race.rank(0) == 2);
    CHECK(race.state(1) == timed_out && race.rank(1) == 0);

    // Reports for the same wire-clock millisecond tie by grid slot. Packet
    // receipt microseconds and the host's more precise timer cannot break it.
    race.reset(EventCompletionMode::Race, 0b0011);
    race.record(1, finished, 2 * second, second + 100);
    race.record(0, finished, 3 * second, second + 900);
    CHECK(race.update(3 * second));
    CHECK(race.rank(0) == 1 && race.rank(1) == 2);

    EventHostClock clock;
    clock.anchor(55, 5);
    CHECK(clock.host_ms(10) == 60);
    clock.observe(0xfffffff0u, 0x10, 100);
    CHECK(clock.host_ms(0) == 100);
    clock.observe(18, 750, 999);
    CHECK(clock.host_ms(10) == 110);

    // A phone hotspot: one reading a second, now and then very late. The slow one that falls on the 30th second does not count.
    EventHostClock phone;
    int32_t off = 0;
    for (uint32_t i = 0; i < 200; ++i) {
        const uint32_t sent = 1000 * i, back = i % 10 == 0 && i ? 985 : i ? 40 + i % 7 : 30;   // the first reading is the best
        phone.observe(sent, sent + back, sent + back - 15 + 5000);                             // the way back is the slow one's rest
        off = std::max(off, std::abs(int32_t(phone.host_ms(0)) - 5000));
        CHECK(phone.round_trip_ms() < 60);
    }
    CHECK(off < 20);

    // Pings every 0.5 s against a radio that is away 95 ms every 0.524 s: they drift through the pauses for seconds.
    RoutePing route;
    uint32_t longest = 0, at = 0xfffff000u;   // the clock wraps on the way
    for (int i = 0; i < 400; ++i, at += 500) {
        const uint32_t phase = uint32_t(i * 500) % 524;
        route.observe(16 + (phase < 95 ? 95 - phase : 0), at);
        if (i > 20) longest = std::max(longest, route.ms());
    }
    CHECK(longest == 16);
    for (int i = 0; i < 44; ++i, at += 500) route.observe(80, at);   // another route
    CHECK(route.ms() == 80);

    EventCompletion derby;
    derby.reset(EventCompletionMode::Derby, 0b0111);
    derby.record(2, totalled, second);
    CHECK(!derby.update(second));
    derby.record(0, totalled, 2 * second);
    CHECK(!derby.update(2 * second));
    CHECK(derby.update(2 * second + 250000));
    CHECK(derby.state(1) == EventFinishState::Survivor);
    CHECK(derby.rank(1) == 1);
    CHECK(derby.state(0) == totalled);

    derby.reset(EventCompletionMode::Derby, 0b0011);
    derby.record(0, totalled, second);
    CHECK(!derby.update(second));
    derby.record(1, totalled, second + 150000);
    CHECK(derby.update(second + 150000));
    CHECK(derby.rank(0) == 0 && derby.rank(1) == 0);
    CHECK(derby.state(0) == totalled && derby.state(1) == totalled);

    derby.reset(EventCompletionMode::Derby, 0b0111);
    derby.record(2, totalled, second);
    CHECK(derby.update(2 * second, true));
    CHECK(derby.state(0) == timed_out);
    CHECK(derby.state(1) == timed_out);
    CHECK(derby.state(2) == totalled);
    derby.reset(EventCompletionMode::Derby, 0b0111);   // nobody wrecked, every clock ran out: the referee ends it
    CHECK(!derby.update(second));
    CHECK(derby.update(second, false, true));

    EventCompletion objective;
    objective.reset(EventCompletionMode::Native, 0b111);
    objective.record(0, totalled, second);
    objective.record(1, EventFinishState::Withdrawn, second);
    CHECK(!objective.update(second));
    objective.record(2, EventFinishState::Completed, 2 * second);
    CHECK(objective.update(2 * second));
    CHECK(objective.state(0) == totalled && objective.rank(2) == 0);
    objective.reset(EventCompletionMode::Native, 0b111);
    CHECK(objective.update(second, true));
    CHECK(objective.state(2) == EventFinishState::Completed);
    objective.reset(EventCompletionMode::Native, 0b111);
    CHECK(objective.update(second, false, true));

    EventCompletion battle;
    battle.reset(EventCompletionMode::Battle, 0b111);
    battle.record(0, totalled, second);
    battle.record(1, EventFinishState::Completed, second);
    battle.record(2, EventFinishState::Withdrawn, second);
    CHECK(!battle.update(second, true));
    CHECK(battle.state(0) == active && battle.state(1) == active);
    CHECK(battle.update(2 * second, false, true));
    CHECK(battle.state(0) == EventFinishState::BattleScore && battle.state(2) == EventFinishState::Withdrawn);

    Writer battle_wire;
    put_rows(battle_wire, {{1, EventFinishState::BattleScore, 1, "Guest", 5},
                                    {0, EventFinishState::BattleScore, 2, "Host", -2}});
    Reader battle_reader(battle_wire.b.data(), battle_wire.b.size());
    std::vector<EventResultRow> battle_rows;
    CHECK(get_rows(battle_reader, battle_rows));
    CHECK(battle_rows.size() == 2 && battle_rows[0].score == 5 && battle_rows[1].score == -2);

    Writer writer;
    put_rows(writer, {{1, finished, 1, "Guest"}, {2, totalled, 0, "Host"}});
    Reader reader(writer.b.data(), writer.b.size());
    std::vector<EventResultRow> rows;
    CHECK(get_rows(reader, rows));
    CHECK(rows.size() == 2 && rows[0].rank == 1 && rows[1].state == totalled && rows[1].name == "Host");
    Reader truncated(writer.b.data(), writer.b.size() - 1);
    CHECK(!get_rows(truncated, rows));
    CHECK(rows.size() == 2);
    Writer duplicate;
    put_rows(duplicate, {{1, finished, 1, "Guest"}, {1, totalled, 0, "Host"}});
    Reader invalid(duplicate.b.data(), duplicate.b.size());
    CHECK(!get_rows(invalid, rows));
}
