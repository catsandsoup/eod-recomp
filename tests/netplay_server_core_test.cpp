// Headless server core & cross-platform online invariant test suite.
// Links ONLY eod_headless_server_core (zero Vulkan/D3D11/SDL/ImGui/audio/EE
// runtime dependencies) to verify headless dedicated-server compilation and
// runtime invariants across Windows, macOS, and Linux.
// Include Winsock/POSIX socket headers before EE register macros (`#define R g_ee.r`).
#include "netplay_relay.h"
#include "core/memory.h"
#include "netplay_battle.h"
#include "netplay_car.h"
#include "netplay_event_completion.h"
#include "netplay_invariants.h"
#include "netplay_wire.h"
#include "netplay_snapshot.h"

#include <array>
#include <string>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

// Minimal EE RAM stubs required by netplay_car.cpp in headless unit builds.
uint8_t *g_ram = nullptr;
static std::vector<uint8_t> g_test_ram(EE_RAM_SIZE, 0);
extern "C" uint8_t ee_read8_slow(uint32_t a) { return g_ram[a]; }
extern "C" void ee_write8_slow(uint32_t a, uint8_t v) { g_ram[a] = v; }
extern "C" uint16_t ee_read16_slow(uint32_t a) { uint16_t v; std::memcpy(&v, g_ram + a, 2); return v; }
extern "C" void ee_write16_slow(uint32_t a, uint16_t v) { std::memcpy(g_ram + a, &v, 2); }
extern "C" uint32_t ee_read32_slow(uint32_t a) { uint32_t v; std::memcpy(&v, g_ram + a, 4); return v; }
extern "C" void ee_write32_slow(uint32_t a, uint32_t v) { std::memcpy(g_ram + a, &v, 4); }
extern "C" uint64_t ee_read64_slow(uint32_t a) { uint64_t v; std::memcpy(&v, g_ram + a, 8); return v; }
extern "C" void ee_write64_slow(uint32_t a, uint64_t v) { std::memcpy(g_ram + a, &v, 8); }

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

namespace {

void require(bool ok, const char *msg) {
    if (!ok) {
        std::fprintf(stderr, "[netplay_server_core_test] FAIL: %s\n", msg);
        std::exit(1);
    }
}

struct TestRosterSlot {
    uint32_t driver = 0;
    uint32_t vehicle = 0;
    uint8_t owner = 0xFF;
};

void test_lobby_capacity_invariants() {
    using namespace netplay;
    constexpr int M = LobbyInvariants::kMaxLobbyCapacity;  // battle_layout::kMaxCars
    static_assert(M == static_cast<int>(battle_layout::kMaxCars) && M > 16);
    // Solo host in lobby must never lower capacity below 2 (otherwise no guest can join).
    require(clamp_lobby_capacity(1, 0) == 2u, "solo host floor is 2");
    require(clamp_lobby_capacity(0, 0) == 2u, "zero desired clamps to 2");
    require(clamp_lobby_capacity(-5, 0) == 2u, "negative desired clamps to 2");
    require(clamp_lobby_capacity(2, 0) == 2u, "exact 2 preserved");
    for (int n : {16, 17, 32, 64, M}) require(clamp_lobby_capacity(n, 0) == unsigned(n), "capacity up to kMaxCars preserved");
    require(clamp_lobby_capacity(M + 1, 0) == unsigned(M), "above kMaxCars clamps to kMaxCars");

    // With connected guests, floor is 1 + connected_guests.
    require(clamp_lobby_capacity(2, 3) == 4u, "3 guests require capacity >= 4");
    require(clamp_lobby_capacity(10, 3) == 10u, "capacity above connected count preserved");
    require(clamp_lobby_capacity(5, 31) == 32u, "31 guests require capacity >= 32");
    require(clamp_lobby_capacity(5, M - 1) == unsigned(M), "full lobby clamps to kMaxCars");
    require(clamp_lobby_capacity(M + 4, M + 4) == unsigned(M), "excessive guests still cap at kMaxCars");
}

void test_bot_count_and_grid_size_invariants() {
    using namespace netplay;
    constexpr int M = LobbyInvariants::kMaxLobbyCapacity;
    constexpr int FILL = LobbyInvariants::kAiFillToMax;
    static_assert(FILL == M && LobbyInvariants::kMaxExplicitAiBots == M - 1 && FILL < 0xFE);
    // 1v1 human battle always returns -1 (event default).
    require(resolve_event_ai_count(true, 0, 2, 2) == -1, "human battle returns -1");
    require(resolve_event_ai_count(true, FILL, M, 2) == -1, "human battle ignores FILL TO MAX");

    // OFF (0) -> 0 AI bots.
    require(resolve_event_ai_count(false, 0, M, 4) == 0, "OFF returns 0 bots");

    // Explicit AI clamped to remaining seats (kMaxCars - humans); no 16-car cap.
    require(resolve_event_ai_count(false, 4, M, 2) == 4, "2 humans + 4 AI fits");
    require(resolve_event_ai_count(false, 19, M, 1) == 19, "1 human + 19 AI (20 cars) fits");
    require(resolve_event_ai_count(false, 63, M, 1) == 63, "1 human + 63 AI (64 cars) fits");
    require(resolve_event_ai_count(false, M - 1, M, 4) == M - 4, "4 humans + max AI clamps to kMaxCars - 4");
    require(resolve_event_ai_count(false, 8, M, M) == 0, "full grid of humans leaves 0 AI seats");

    // FILL TO MAX respects host lobby_capacity.
    require(resolve_event_ai_count(false, FILL, 8, 3) == 5, "FILL TO MAX with cap 8 and 3 humans -> 5 AI");
    require(resolve_event_ai_count(false, FILL, 32, 1) == 31, "FILL TO MAX with cap 32 and 1 human -> 31 AI");
    require(resolve_event_ai_count(false, FILL, M, 1) == M - 1, "FILL TO MAX with cap kMaxCars -> kMaxCars-1 AI");
    require(resolve_event_ai_count(false, FILL, 4, 4) == 0, "FILL TO MAX with full cap 4 -> 0 AI");

    // Wire byte validation for K_START.
    for (uint32_t b = 0; b < uint32_t(M); ++b) require(valid_start_ai_byte(b), "0..kMaxCars-1 valid start AI byte");
    for (uint32_t b = M; b <= 253; ++b) require(!valid_start_ai_byte(b), "kMaxCars..253 invalid start AI byte");
    require(valid_start_ai_byte(0xFEu), "0xFE legacy fallback valid");
    require(valid_start_ai_byte(0xFFu), "0xFF event default valid");

    // Host and guest must compute identical event_ai_count for all valid configs.
    const SlotMask mask_3_guests = slot_mask_from64((1u << 1) | (1u << 2) | (1u << 3)); // 4 humans total
    const int host_fill = resolve_event_ai_count(false, FILL, 12, 4);
    const int guest_explicit = resolve_guest_start_ai_count(static_cast<uint32_t>(host_fill), false, FILL, 12, mask_3_guests);
    const int guest_legacy = resolve_guest_start_ai_count(0xFEu, false, FILL, 12, mask_3_guests);
    require(host_fill == 8 && guest_explicit == 8 && guest_legacy == 8, "host/guest FILL TO MAX parity");
    require(resolve_guest_start_ai_count(0xFFu, true, 0, 2, slot_mask_from64(1u << 1)) == -1, "guest 0xFF -> -1");
    // Guests in slots past the old 16-bit mask count as humans.
    SlotMask wide;
    for (int i = 1; i < 40; ++i) wide[i] = true;  // 40 humans
    require(resolve_guest_start_ai_count(uint32_t(M - 1), false, 0, M, wide) == M - 40, "guest explicit byte clamped to remaining seats");
    for (int humans : {17, 32, 64, M}) {
        SlotMask g;
        for (int i = 1; i < humans; ++i) g[i] = true;
        const int host = resolve_event_ai_count(false, FILL, M, humans);
        require(host == M - humans && resolve_guest_start_ai_count(uint32_t(host), false, FILL, M, g) == host,
                "host/guest AI parity at 17/32/64/kMaxCars humans");
    }

    // Event grid driver caps: normal/Battle = kMaxCars, trailer race (0x800) = half (one trailer per driver).
    constexpr uint32_t kNormalRace = 0x00002110u;
    constexpr uint32_t kBattle = 0x18000224u;
    constexpr uint32_t kTrailerRace = 0x00002B02u;
    require(max_drivers_for_event(kNormalRace) == uint32_t(M), "normal race cap kMaxCars");
    require(max_drivers_for_event(kBattle) == uint32_t(M), "battle cap kMaxCars");
    require(max_drivers_for_event(kTrailerRace) == uint32_t(M / 2), "trailer race driver cap kMaxCars/2");
    require(resolve_grid_driver_count(1, 3, 12, kBattle) == 16u, "1+3+12=16 in battle");
    require(resolve_grid_driver_count(1, 3, 60, kBattle) == 64u, "1+3+60=64 in battle");
    require(resolve_grid_driver_count(1, 3, M, kBattle) == uint32_t(M), "battle clamped to kMaxCars");
    require(resolve_grid_driver_count(1, 3, M, kTrailerRace) == uint32_t(M / 2), "trailer race clamped to kMaxCars/2 drivers");
    require(resolve_grid_driver_count(1, 1, 0, kNormalRace) == 2u, "2 humans 0 AI = 2");
}

void test_roster_validation() {
    using namespace netplay;
    // Empty and oversized rosters rejected.
    std::vector<TestRosterSlot> empty;
    require(!validate_guest_roster(empty, 1), "empty roster rejected");

    std::vector<TestRosterSlot> too_large(LobbyInvariants::kMaxLobbyCapacity + 1);
    too_large[0].owner = 0;
    too_large[1].owner = 1;
    require(!validate_guest_roster(too_large, 1), ">kMaxCars roster rejected");

    // Full kMaxCars roster of distinct humans accepted (owner ids past 16).
    std::vector<TestRosterSlot> full(LobbyInvariants::kMaxLobbyCapacity);
    for (size_t i = 0; i < full.size(); ++i) full[i].owner = static_cast<uint8_t>(i);
    require(validate_guest_roster(full, static_cast<uint8_t>(full.size() - 1)), "kMaxCars human roster accepted");

    // Valid 4-slot mixed human + AI roster.
    std::vector<TestRosterSlot> ok(4);
    ok[0].owner = 0;
    ok[1].owner = 2;
    ok[2].owner = 0xFF;
    ok[3].owner = 0xFF;
    require(validate_guest_roster(ok, 2), "valid mixed roster accepted");
    require(!validate_guest_roster(ok, 3), "roster missing local guest rejected");
    require(!validate_guest_roster(ok, 0), "guest local_id=0 rejected");

    // Duplicate human owner rejected.
    auto dup = ok;
    dup[2].owner = 2;
    require(!validate_guest_roster(dup, 2), "duplicate human owner rejected");

    // Missing host rejected.
    auto no_host = ok;
    no_host[0].owner = 0xFF;
    require(!validate_guest_roster(no_host, 2), "missing host owner 0 rejected");

    // Out-of-range non-AI owner rejected.
    auto bad_owner = ok;
    bad_owner[3].owner = static_cast<uint8_t>(LobbyInvariants::kMaxLobbyCapacity);
    require(!validate_guest_roster(bad_owner, 2), "owner >= kMaxCars rejected");
}

void test_deterministic_tick_boundaries() {
    using namespace netplay;
    ServerTickGate gate;
    require(gate.step_allowed(), "offline idle allows steps");
    require(!gate.advance_tick(), "offline idle does not advance online tick");

    gate.begin_event(1);
    require(!gate.step_allowed(), "unbound event blocks simulation steps");
    require(!gate.advance_tick(), "unbound event cannot advance tick");

    gate.mark_bound_and_go();
    require(gate.step_allowed(), "bound + GO allows simulation steps");
    require(gate.tick == 0 && !gate.should_publish_snapshot(), "tick 0 does not publish snapshot");

    // Tick 1: odd -> no 30 Hz snapshot, half-rate parity = 1.
    require(gate.advance_tick() && gate.tick == 1, "tick 1 advances");
    require(!gate.should_publish_snapshot(), "odd tick skips 30 Hz snapshot");
    require(gate.half_rate_parity() == 1u, "odd tick half-rate parity is 1");

    // Tick 2: even -> publishes 30 Hz snapshot, half-rate parity = 0.
    require(gate.advance_tick() && gate.tick == 2, "tick 2 advances");
    require(gate.should_publish_snapshot(), "even tick publishes 30 Hz snapshot");
    require(gate.half_rate_parity() == 0u, "even tick half-rate parity is 0");

    // Showing results immediately closes the step gate and stops tick/snapshot publication.
    gate.show_results();
    require(!gate.step_allowed(), "results screen blocks simulation steps");
    require(!gate.advance_tick() && gate.tick == 2, "results screen stops tick advance");
    require(!gate.should_publish_snapshot(), "results screen stops snapshot publish");

    // Clean rematch reset.
    gate.end_event();
    require(gate.step_allowed() && gate.tick == 0, "end_event resets gate");
    gate.begin_event(2);
    gate.abort();
    gate.mark_bound_and_go();
    require(!gate.step_allowed(), "aborted event cannot become bound/go");
}

void test_headless_tick_scheduler() {
    using namespace netplay;
    HeadlessTickScheduler sched;
    sched.reset();
    require(sched.pump(1000000ull) == 0u, "first pump anchors clock without burst");
    require(sched.pump(1010000ull) == 0u, "10ms < 16.667ms -> 0 steps");
    require(sched.pump(1016667ull) == 1u, "16.667ms -> exactly 1 step");
    require(sched.pump(1050001ull) == 2u, "33.334ms -> exactly 2 steps");

    // Backwards clock jump must never underflow or burst.
    require(sched.pump(1040000ull) == 0u, "backwards clock produces 0 steps");
    require(sched.pump(1056667ull) == 1u, "clock resumes cleanly after backwards jump");

    // Multi-second stall must cap at max_catchup_steps (4) and shed excess backlog.
    require(sched.pump(5056667ull) == HeadlessTickScheduler::kDefaultMaxCatchupSteps, "stall capped at max_catchup_steps");
    require(sched.pump(5056668ull) == 0u, "excess backlog shed after stall");
}

void test_headless_wire_and_relay_smoke() {
    using namespace netplay;
    g_ram = g_test_ram.data();

    // Verify wire car round-trip and Remote timeline inside headless core library.
    netplay_car::State src{};
    src.pose[9] = 12.5f; src.pose[10] = 0.4f; src.pose[11] = -34.25f;
    src.vel[0] = 18.0f; src.vel[2] = -4.0f;
    src.gas = 0.8f; src.gear = 3; src.damage = 0.35f; src.damage_stage = 2; src.warp_gen = 1;

    Writer w;
    put_car(w, 5, 120, src);
    Reader r(w.b.data(), w.b.size());
    uint8_t slot = 0;
    uint32_t tick = 0;
    netplay_car::State dst{};
    require(get_car(r, slot, tick, dst) && r.p == r.e, "headless put_car/get_car round-trip");
    require(slot == 5 && tick == 120 && dst.damage_stage == 2 && dst.warp_gen == 1, "headless car fields preserved");

    netplay_car::Remote remote;
    remote.push(tick, dst);
    require(remote.ready() && !remote.stalled(), "headless Remote timeline ready");
    const auto shown = remote.advance(100, 0.f, 40);
    require(std::fabs(shown.pose[9] - src.pose[9]) < 0.1f, "headless Remote advance matches pose");

    // Verify GarageRelay address tagging compiles and works headlessly on all OSes.
    GarageRelay relay;
    const sockaddr_in relayed_peer = relay.peer(42);
    require(GarageRelay::relayed(relayed_peer), "GarageRelay tags synthetic relayed sockaddr");
}

// Wire round-trips past the old 16-player / u16-mask cap (protocol 16).
void test_wide_grid_wire() {
    using namespace netplay;
    static_assert(kProtocol == 28 && kMaxPlayers == static_cast<int>(battle_layout::kMaxCars));
    static_assert(EventCompletion::kSlots == battle_layout::kMaxCars);
    for (int n : {17, 32, 64, kMaxPlayers}) {
        // K_START participant mask: every guest slot survives, nothing else is set.
        SlotMask guests;
        for (int i = 1; i < n; ++i) guests[i] = true;
        Writer w;
        put_slot_mask(w, guests);
        require(w.b.size() == kSlotMaskBytes, "slot mask wire size");
        Reader r(w.b.data(), w.b.size());
        SlotMask back;
        require(get_slot_mask(r, back) && r.ok && r.p == r.e && back == guests && back.count() == size_t(n - 1),
                "slot mask round-trip at 17/32/64/kMaxCars players");
        require(slot_in(back, n - 1) && !slot_in(back, n) && !slot_in(back, 0) && !slot_in(back, kMaxPlayers + 5),
                "slot_in bounds");

        // K_EVENT_RESULTS with n distinct slots and ranks.
        std::vector<EventResultRow> rows;
        for (int i = 0; i < n; ++i)
            rows.push_back({static_cast<uint8_t>(n - 1 - i), EventFinishState::Finished, static_cast<uint8_t>(i + 1),
                            "P" + std::to_string(i), 0});
        Writer rw;
        put_rows(rw, rows);
        Reader rr(rw.b.data(), rw.b.size());
        std::vector<EventResultRow> got;
        require(get_rows(rr, got) && got.size() == size_t(n) && got.back().slot == 0 && got.front().rank == 1,
                "event results round-trip at 17/32/64/kMaxCars players");
        // Duplicate slot still rejected.
        rows[1].slot = rows[0].slot;
        Writer dw;
        put_rows(dw, rows);
        Reader dr(dw.b.data(), dw.b.size());
        require(!get_rows(dr, got), "duplicate result slot rejected");

        // Completion tracks every participant slot.
        EventCompletion c;
        c.reset(EventCompletionMode::Race, guests);
        require(c.participates(size_t(n - 1)) && !c.participates(0) && !c.participates(size_t(n)), "completion participants");
    }
    // A slot id at kMaxCars is rejected on the wire.
    std::vector<EventResultRow> bad{{static_cast<uint8_t>(kMaxPlayers), EventFinishState::Finished, 1, "X", 0}};
    Writer bw;
    put_rows(bw, bad);
    Reader br(bw.b.data(), bw.b.size());
    std::vector<EventResultRow> out;
    require(!get_rows(br, out), "slot >= kMaxCars rejected");
    // Mask bytes with a bit past kMaxCars are rejected (only possible when kMaxCars is not a multiple of 8).
    if (kMaxSlotBits % 8) {
        std::vector<uint8_t> raw(kSlotMaskBytes, 0xFF);
        Reader mr(raw.data(), raw.size());
        SlotMask m;
        require(!get_slot_mask(mr, m), "out-of-range mask bit rejected");
    }
}

// Host match rules (lobby option + K_START trailer): wire round-trip, clamping and GAME DEFAULT wrap.
void test_match_rules_wire() {
    using namespace netplay;
    for (int t : {match_rules::kTargetsAllVs1, 0, 1, match_rules::kMaxTargets}) {
        match_rules::Rules in;
        in.kills = 999; in.time_limit_s = 600; in.flags = 12; in.laps = 7; in.targets = t; in.drivers = t ? -1 : 1; in.difficulty = 4;
        Writer w;
        put_rules(w, in);
        Reader r(w.b.data(), w.b.size());
        require(get_rules(r) == in && r.p == r.e, "match rules round-trip including targets");
        if (t == match_rules::kMaxTargets) {
            // Backward-safe 6-byte payload (without targets byte) decodes with targets == 0.
            Reader legacy_r(w.b.data(), 6);
            match_rules::Rules legacy = get_rules(legacy_r);
            require(legacy.kills == 999 && legacy.time_limit_s == 600 && legacy.flags == 12 &&
                    legacy.laps == 7 && legacy.targets == 0, "6-byte rules payload defaults targets to 0");
            Reader short_r(w.b.data(), 3);
            require(get_rules(short_r) == match_rules::Rules{}, "truncated match rules fall back to game defaults");
        }
    }
    match_rules::Rules wild;
    wild.kills = 5000; wild.time_limit_s = 5; wild.flags = -3; wild.laps = 80; wild.targets = 200;
    const match_rules::Rules c = match_rules::clamp(wild);
    require(c.kills == match_rules::kMaxKills && c.time_limit_s == match_rules::kMinTime && c.flags == 0 &&
            c.laps == match_rules::kMaxLaps && c.targets == match_rules::kMaxTargets, "match rules clamp hi");
    wild.targets = -5;
    require(match_rules::clamp(wild).targets == match_rules::kTargetsAllVs1, "match rules clamp lo targets");
    require(match_rules::step_targets(0, +1) == match_rules::kTargetsAllVs1 &&
            match_rules::step_targets(match_rules::kTargetsAllVs1, +1) == 2 &&
            match_rules::step_targets(match_rules::kTargetsAllVs1, -1) == 0 &&
            match_rules::step_targets(0, -1) == match_rules::kMaxTargets &&
            match_rules::step_targets(match_rules::kMaxTargets, +1) == 0,
            "targets step cycles GAME DEFAULT <-> ALL VS 1 <-> 2..kMaxTargets");
    require(match_rules::step_kills(0, +1) == 6 && match_rules::step_kills(0, -1) == 4 &&
            match_rules::step_kills(4, +1) == 0 && match_rules::step_kills(6, -1) == 0 &&
            match_rules::step_kills(1, -1) == match_rules::kMaxKills && match_rules::step_kills(match_rules::kMaxKills, +1) == 1,
            "the usual 5 kills stand between 4 and 6, and the ends meet");
    require(match_rules::step_flags(0, +1) == 5 && match_rules::step_flags(0, -1) == 3 && match_rules::step_flags(3, +1) == 0, "the usual 4 flags stand between 3 and 5");
    require(match_rules::step_kills(20, +1) == 25 && match_rules::step_kills(25, -1) == 20, "kills coarse steps are symmetric");
    match_rules::set_active({});
    require(match_rules::kill_target() == match_rules::kNativeKills, "default kill target is the native 5");
    match_rules::Rules k; k.kills = 40;
    match_rules::set_active(k);
    require(match_rules::kill_target() == 40, "host kill target applies");
    match_rules::set_active({});
}

// Verify all 128-car / 128-player online packets stay strictly <= kMaxDatagramBytes (1200B).
void test_mtu_chunking_128_cars() {
    using namespace netplay;
    constexpr size_t N = static_cast<size_t>(kMaxPlayers);
    static_assert(N == 128);

    auto make_car = [](size_t i) {
        netplay_car::State s{};
        s.pose[9] = float(i) * 3.5f; s.pose[10] = 0.5f; s.pose[11] = -float(i) * 2.0f;
        s.vel[0] = 12.0f; s.vel[2] = -5.0f;
        s.gas = 0.75f; s.gear = 2; s.damage = 0.25f; s.damage_stage = 1; s.warp_gen = uint8_t(i & 7);
        return s;
    };

    // 1. K_SNAP: 32-byte records, one datagram per guest per tick, no car starved on a full grid.
    {
        namespace snap = netplay::snapshot;
        static_assert(kOuterHeaderBytes + snap::kHostHeaderBytes + snap::kMaxCars * snap::kCarBytes <= kMaxDatagramBytes);
        for (size_t i = 0; i < N; ++i) {
            const auto car = make_car(i);
            const auto record = snap::encode(static_cast<uint8_t>(i), 5, car);
            uint8_t slot = 0; uint32_t age = 0; netplay_car::State got{};
            require(snap::decode(record.data(), slot, age, got) && slot == i && age == 5, "K_SNAP record round-trip");
            require(std::fabs(got.pose[9] - car.pose[9]) < .002f && std::fabs(got.vel[0] - car.vel[0]) < .02f &&
                    got.gear == 2 && got.damage <= car.damage && got.damage > car.damage - .002f &&
                    got.damage_stage == 1 && got.warp_gen == car.warp_gen, "K_SNAP record fields");
        }
        for (const size_t guests : {size_t(1), size_t(31), size_t(127)}) {
            snap::Schedule schedule;
            std::vector<int> last(N, 0); int longest = 0, longest_near = 0; size_t cars = 0;
            for (int tick = 1; tick <= 600; ++tick) {
                for (size_t i = 0; i < N; ++i)   // a queue of cars 8 m apart
                    schedule.add(static_cast<uint8_t>(i), snap::Schedule::rate(float(i * i) * 64.f, guests));
                cars += schedule.send(N, snap::Schedule::budget(guests), [&](uint8_t slot) {
                    longest = std::max(longest, tick - last[slot]);
                    if (slot < 5) longest_near = std::max(longest_near, tick - last[slot]);
                    last[slot] = tick;
                });
            }
            require(cars <= 600 * snap::kMaxCars, "K_SNAP stays inside one datagram");
            require(longest < int(netplay_car::Remote::kStallSteps), "no car waits long enough to stall");
            require(longest_near <= (guests == 127 ? 8 : 3), "close cars stay fresh");
        }
    }

    // 2. K_GRID: paginated <= kMaxGridCarsPerPacket cars per datagram + out-of-order reassembly.
    {
        std::vector<netplay_car::State> grid;
        grid.reserve(N);
        for (size_t i = 0; i < N; ++i) grid.push_back(make_car(i));
        const uint8_t pages = grid_page_count(N);
        require(pages > 1, "128-car K_GRID spans multiple pages");
        std::vector<netplay_car::State> reassembled(N);
        SlotMask seen;
        for (int pg = int(pages) - 1; pg >= 0; --pg) {
            Writer w;
            put_grid_page(w, 99u, grid, static_cast<uint8_t>(pg));
            require(kOuterHeaderBytes + w.b.size() <= kMaxDatagramBytes, "K_GRID 128-car page exceeds 1200B MTU");
            Reader r(w.b.data(), w.b.size());
            uint32_t eid = 0; uint8_t total = 0, got_pg = 0, got_pages = 0;
            std::vector<std::pair<uint8_t, netplay_car::State>> cars;
            require(get_grid_page(r, eid, total, got_pg, got_pages, cars) &&
                    eid == 99u && total == N && got_pg == pg && got_pages == pages, "K_GRID page decode");
            for (const auto &entry : cars) {
                reassembled[entry.first] = entry.second;
                slot_set(seen, entry.first);
            }
        }
        require(seen.count() == N && std::fabs(reassembled[N - 1].pose[9] - grid[N - 1].pose[9]) < 0.01f,
                "K_GRID 128-car reassembly");
    }

    // 3. K_BATTLE_STATE: worst-case 128 seats ALL with active respawn car payloads.
    {
        BattleFrame src{};
        src.tick = 1234u;
        for (size_t i = 0; i < N; ++i) {
            src.seats[i].kills = static_cast<uint32_t>(i);
            src.seats[i].deaths = 2u;
            src.seats[i].penalties = 1u;
            src.seats[i].dead = (i & 1u) != 0;
            src.seats[i].spawn_tick = 1200u;
            src.seats[i].spawn = make_car(i);
        }
        const uint8_t pages = battle_frame_page_count(N);
        require(pages > 1, "128-car K_BATTLE_STATE spans multiple pages");
        BattleFrame dst{};
        uint32_t mask = 0;
        for (uint8_t pg = 0; pg < pages; ++pg) {
            Writer w;
            w.u32(42u); // event_id
            put_battle_frame_page(w, src, N, pg);
            require(kOuterHeaderBytes + w.b.size() <= kMaxDatagramBytes, "K_BATTLE_STATE 128-car worst-case page exceeds 1200B MTU");
            Reader r(w.b.data(), w.b.size());
            require(r.u32() == 42u, "K_BATTLE_STATE event_id");
            BattleFramePage decoded{};
            require(get_battle_frame_page(r, N, decoded) && decoded.tick == src.tick && decoded.page == pg && decoded.pages == pages,
                    "K_BATTLE_STATE page decode");
            dst.tick = decoded.tick;
            for (uint8_t k = 0; k < decoded.count; ++k) dst.seats[decoded.start + k] = decoded.seats[k];
            mask |= (1u << pg);
        }
        require(mask == ((1u << pages) - 1u) && dst.seats[N - 1].kills == N - 1 && dst.seats[N - 1].spawn_tick == 1200u,
                "K_BATTLE_STATE 128-car reassembly");
    }

    // 4. K_EVENT_RESULTS: worst-case 128 BattleScore rows with 16-char names.
    {
        std::vector<EventResultRow> rows;
        rows.reserve(N);
        for (size_t i = 0; i < N; ++i) {
            rows.push_back({static_cast<uint8_t>(i), EventFinishState::BattleScore, static_cast<uint8_t>(i + 1),
                            "DriverName123456", static_cast<int32_t>(128 - i)});
        }
        const uint8_t pages = event_results_page_count(N);
        require(pages > 1, "128-car K_EVENT_RESULTS spans multiple pages");
        std::vector<EventResultRow> assembled;
        for (uint8_t pg = 0; pg < pages; ++pg) {
            Writer w;
            w.u32(55u); w.u32(9999u); // event_id, show_ms
            put_event_results_page(w, rows, pg);
            require(kOuterHeaderBytes + w.b.size() <= kMaxDatagramBytes, "K_EVENT_RESULTS 128-car page exceeds 1200B MTU");
            Reader r(w.b.data(), w.b.size());
            require(r.u32() == 55u && r.u32() == 9999u, "K_EVENT_RESULTS header");
            uint8_t total = 0, got_pg = 0, got_pages = 0;
            std::vector<EventResultRow> page_rows;
            require(get_event_results_page(r, total, got_pg, got_pages, page_rows) &&
                    total == N && got_pg == pg && got_pages == pages, "K_EVENT_RESULTS page decode");
            for (auto &row : page_rows) assembled.push_back(std::move(row));
        }
        require(assembled.size() == N && validate_assembled_event_results(assembled) &&
                assembled.back().slot == N - 1 && assembled.back().score == 1,
                "K_EVENT_RESULTS 128-car reassembly");
    }

    // 5. K_LOBBY: worst-case 128 human players + max-length mode/track/map metadata.
    {
        std::vector<LobbyPlayerWire> players;
        players.reserve(N);
        for (size_t i = 0; i < N; ++i) {
            players.push_back({static_cast<uint8_t>(i), "PlayerName123456", (i & 1u) != 0,
                               std::string(48, 'V'), static_cast<uint16_t>(10 + i), (i & 2u) != 0});
        }
        const uint8_t pages = lobby_page_count(N);
        require(pages > 1, "128-player K_LOBBY spans multiple pages");
        std::vector<LobbyPlayerWire> assembled;
        for (uint8_t pg = 0; pg < pages; ++pg) {
            Writer w;
            w.u32(12345u); w.u32(7u); w.u8(0u); w.str(std::string(40, 'M'), 40); w.u8(0u);
            put_lobby_players_page(w, players, pg);
            w.str(std::string(40, 'T'), 40); w.u8(0xFFu); w.u8(static_cast<uint32_t>(N));
            for (int q = 0; q < 4; ++q) w.u8(4u);
            w.str(std::string(64, 'H'), 64); w.u32(1024u); w.str(std::string(160, 'X'), 160);
            w.u8(0u);
            match_rules::Rules mr; mr.targets = match_rules::kTargetsAllVs1;
            put_rules(w, mr);
            require(kOuterHeaderBytes + w.b.size() <= kMaxDatagramBytes, "K_LOBBY 128-player worst-case page exceeds 1200B MTU");
            Reader r(w.b.data(), w.b.size());
            (void)r.u32(); (void)r.u32(); (void)r.u8(); (void)r.str(); (void)r.u8();
            uint8_t total = 0, got_pg = 0, got_pages = 0;
            std::vector<LobbyPlayerWire> page_players;
            require(get_lobby_players_page(r, total, got_pg, got_pages, page_players) &&
                    total == N && got_pg == pg && got_pages == pages, "K_LOBBY page decode");
            (void)r.str(); (void)r.u8(); (void)r.u8();
            for (int q = 0; q < 4; ++q) (void)r.u8();
            (void)r.str(); (void)r.u32(); (void)r.str(); (void)r.u8();
            const match_rules::Rules got_mr = get_rules(r);
            require(r.ok && r.p == r.e && got_mr.targets == match_rules::kTargetsAllVs1, "K_LOBBY trailer round-trip");
            for (auto &pl : page_players) assembled.push_back(std::move(pl));
        }
        require(assembled.size() == N && assembled.front().id == 0 && assembled.back().id == N - 1,
                "K_LOBBY 128-player reassembly");
    }
}

} // namespace

int main() {
    test_match_rules_wire();
    test_mtu_chunking_128_cars();
    test_wide_grid_wire();
    test_lobby_capacity_invariants();
    test_bot_count_and_grid_size_invariants();
    test_roster_validation();
    test_deterministic_tick_boundaries();
    test_headless_tick_scheduler();
    test_headless_wire_and_relay_smoke();
    std::puts("netplay_server_core_test: all cross-platform lobby/grid/bot/tick/headless invariants PASSED");
    return 0;
}
