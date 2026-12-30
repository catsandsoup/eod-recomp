// race_results.cpp - final standings collector for the Unified UI results view (see race_results.h).
//
// Guest layouts read here (all grown to battle_layout::kMaxCars by tools/recomp.py):
//   g_DriverTable kDriverTable (count 0x48522C), one Driver per grid slot:
//     +0x04 car, +0x08 slot, +0x24 race time (float s, frozen at the finish), +0x2C best lap (float s),
//     +0x40 lap counter (1 after the start line, laps + 1 once finished; 0x1B9650), +0x44 rank (1-based,
//     finishers in crossing order; 0x1B7560 sort), +0x94 state (3 = event over).
//   Race lap count 0x48501C (0x1B9650 compares +0x40 against it).
//   CarMgr::info (*0x495D80, stride 0x12C, indexed by slot): +0xB8 driver name, +0xF8 vehicle name.
//   Car: +0x1BE8 wrecked (non-zero), type 0x50 human (netplay_car::is_human).
//   Event master *0x3CF194 (derby, battle, trailer, ... ; 0 in lap races): vtable+116 GetResults(master, out).
#include "race_results.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "battle_layout.h"
#include "mutator_hooks.h"
#include "event_contract.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "added_car_files.h"
#include "netplay_car.h"
#include "netplay_hooks.h"
#include "netplay_puppet.h"
#include "session_start.h"
#include "soccer_teams.h"

extern uint64_t kernel_vblank_count();  // runtime/core/kernel.cpp

namespace race_results {
namespace {
constexpr uint32_t kDriverCount = 0x0048522Cu;
constexpr uint32_t kRaceLaps = 0x0048501Cu;
constexpr uint32_t kCarInfoPtr = 0x00495D80u;
constexpr uint32_t kCarInfoStride = 0x12Cu;
constexpr uint32_t kMasterPtr = 0x003CF194u;
constexpr uint32_t kRecords = 0x10u, kRecordStride = 0xCu;

bool ptr_ok(uint32_t p, uint32_t size) { return p && !(p & 3) && p < EE_RAM_SIZE - size; }

float f32(uint32_t a) {
    const uint32_t u = ee_r32(a);
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

std::string cstr(uint32_t a, uint32_t max) {
    std::string s;
    for (uint32_t i = 0; i < max; ++i) {
        const char ch = (char)ee_r8(a + i);
        if (!ch) break;
        s.push_back(ch >= 32 && ch < 127 ? ch : '?');
    }
    return s;
}

// The master's own results (vtable+116) into a guest stack buffer below the current frame.
bool master_places(std::vector<int> &place, uint32_t cars, bool verdict = false) {
    const uint32_t master = ee_r32(kMasterPtr);
    if (!ptr_ok(master, 4) || !ptr_ok(ee_r32(master), 120)) return false;
    const uint32_t fn = ee_r32(ee_r32(master) + 116);
    if (!fn) return false;
    const auto saved = g_ee;
    const uint32_t buf = (g_ee.r[29].uw[0] - battle_layout::kResultsBytes - 0x200) & ~0xFu;
    g_ee.r[29].ud[0] = buf - 0x200;
    g_ee.r[4].ud[0] = master;
    g_ee.r[5].ud[0] = buf;
    g_ee.r[31].ud[0] = 0;
    ee_call(fn);
    g_ee = saved;
    bool any = false;
    for (uint32_t i = 0; i < cars; ++i) {
        place[i] = (int)ee_r32(buf + kRecords + i * kRecordStride);
        any |= place[i] > 0;
    }
    if (any || !verdict) return any;
    // One side against the other (Gauntlet, Detention, Wrangling): +4 is the score of the hunted, +8 marks hunters.
    bool asymmetric = false;
    for (uint32_t i = 0; i < cars; ++i) asymmetric |= ee_r32(buf + kRecords + i * kRecordStride + 8) != 0;
    if (!asymmetric) return false;
    const bool gauntlet = events::running().referee == events::Referee::Gauntlet;
    bool escaped = false;
    for (uint32_t i = 0; i < cars; ++i) {
        const int score = (int)ee_r32(buf + kRecords + i * kRecordStride + 4);
        escaped |= gauntlet ? (score >= 100) : (score > 0);
    }
    for (uint32_t i = 0; i < cars; ++i) {
        const bool hunter = ee_r32(buf + kRecords + i * kRecordStride + 8) != 0;
        place[i] = hunter == escaped ? 2 : 1;
    }
    return true;
}

// Who won, where a place alone does not say it: a side, a team, or nobody.
void judge(unified_results::RaceResults &r) {
    using unified_results::Verdict;
    const auto me = std::find_if(r.entries.begin(), r.entries.end(), [](const auto &e) { return e.local; });
    if (r.kind != unified_results::Kind::Arena || r.aborted || me == r.entries.end() || r.entries.size() < 2) return;
    const events::Contract &event = events::running();
    const uint32_t referee = ee_r32(kMasterPtr);
    if (event.referee == events::Referee::Soccer && ptr_ok(referee, 0x10000)) {
        const int each = (int)std::min<uint32_t>(ee_r32(referee + 4), soccer_teams::kMostPerTeam);
        for (int team = 0; team < 2; ++team)
            for (int i = 0; i < each; ++i)
                for (auto &e : r.entries)
                    if (e.slot == (int)ee_r32((uint32_t)soccer_teams::seat((int32_t)referee, team, i) + 4)) e.team = team;
        if (me->team < 0) return;
        const auto goals = [&](int team) { return (int)ee_r32(referee + (uint32_t)(team * soccer_teams::kTeam + soccer_teams::kTeamGoals)); };
        r.goals = goals(me->team);
        r.goals_against = goals(1 - me->team);
        r.verdict = r.goals > r.goals_against ? Verdict::Won : r.goals < r.goals_against ? Verdict::Lost : Verdict::Draw;
        return;
    }
    if (event.order == events::Order::Sides) { r.verdict = me->place == 1 ? Verdict::Won : Verdict::Lost; return; }
    if (event.order == events::Order::Points && std::all_of(r.entries.begin(), r.entries.end(), [](const auto &e) { return e.place == 1; })) r.verdict = Verdict::Draw;
}
}  // namespace

bool referee_places(std::vector<int> &place, uint32_t cars) { place.assign(cars, 0); return master_places(place, cars, true); }

unified_results::RaceResults collect(uint32_t result_buf, bool aborted, const std::string &track, const std::string &event) {
    using unified_results::Entry;
    using unified_results::Status;
    unified_results::RaceResults out;
    out.aborted = aborted;
    out.track = track;
    out.event = event;
    if (out.track.empty() || out.event.empty()) {
        const auto &pending = session_pending_offline();
        if (pending.active) {
            if (out.track.empty()) out.track = pending.track;
            if (out.event.empty()) out.event = pending.event;
        }
    }
    const uint32_t cars = std::min<uint32_t>(ee_r32(kDriverCount), battle_layout::kMaxCars);
    const uint32_t info = ee_r32(kCarInfoPtr);
    const bool arena = ee_r32(kMasterPtr) != 0;
    out.kind = arena ? unified_results::Kind::Arena : unified_results::Kind::Race;

    std::vector<int> place(cars, 0);
    bool have_places = false;
    if (result_buf && ptr_ok(result_buf, battle_layout::kResultsBytes)) {
        for (uint32_t i = 0; i < cars; ++i) {
            place[i] = (int)ee_r32(result_buf + kRecords + i * kRecordStride);
            have_places |= place[i] > 0;
        }
    }
    if (!have_places && arena) have_places = master_places(place, cars, !aborted);
    // A Battle that kills do not decide (Infection, Tips) keeps its order in the referee's ranking; the places above count kills.
    if (const uint32_t master = ee_r32(kMasterPtr); !mutator_hooks::kills_decide() && ptr_ok(master, battle_layout::kMasterSize) && ee_r32(master) == battle_layout::kMasterVtable && ee_r32(master + 4) >= 2) {
        const uint32_t ranked = std::min(cars, ee_r32(master + battle_layout::kCount));
        for (uint32_t i = 0; i < ranked; ++i)
            if (const uint32_t slot = ee_r32(master + battle_layout::kRanking + 4 * i); slot < cars) place[slot] = (int)i + 1, have_places = true;
    }

    const int race_laps = arena ? 0 : (int)ee_r32(kRaceLaps);
    if (!arena) out.laps_total = std::max(0, race_laps);
    struct Row { Entry e; int rank; };
    std::vector<Row> rows;
    for (uint32_t i = 0; i < cars; ++i) {
        const uint32_t d = ee_r32(battle_layout::kDriverTable + i * 4);
        if (!ptr_ok(d, 0x100)) continue;
        Row row{};
        Entry &e = row.e;
        e.slot = (int)ee_r32(d + 0x08);
        if (e.slot < 0 || e.slot >= (int)battle_layout::kMaxCars) e.slot = (int)i;
        const uint32_t car = ee_r32(d + 0x04);
        if (ptr_ok(info, 0) && ptr_ok(info + (uint32_t)e.slot * kCarInfoStride, kCarInfoStride)) {
            const uint32_t rec = info + (uint32_t)e.slot * kCarInfoStride;
            e.driver = cstr(rec + 0xB8, 0x40);
            e.car = cstr(rec + 0xF8, 0x34);
            if (auto title = added_car::title(e.car); !title.empty()) e.car = std::move(title);
        }
        e.human = netplay_car::is_human(car);
        e.local = e.human && !netplay_car::is_puppet(car);
        const bool wrecked = ptr_ok(car, 0x1C34) && ee_r32(car + 0x1BE8) >= 10;  // 1 to 4: damaged, still driving
        row.rank = (int)ee_r32(d + 0x44);
        if (row.rank <= 0) row.rank = 0x10000 + (int)i;
        bool finished = false;
        if (!arena) {
            const int lap = (int)ee_r32(d + 0x40);
            finished = race_laps > 0 && lap > race_laps;
            e.laps = std::clamp(lap - 1, 0, std::max(0, race_laps));
            if (finished) e.time_s = f32(d + 0x24);
            const float best = f32(d + 0x2C);
            if (std::isfinite(best) && best > 0.5f && best < 36000.0f && lap > 1) e.best_lap_s = best;
        }
        if (arena) e.status = wrecked ? Status::Wrecked : Status::Finished;
        else e.status = finished ? Status::Finished : wrecked ? Status::Wrecked : (aborted ? Status::Quit : Status::Running);
        // Capture the Flag's referee (src/decomp/capture_the_flag.cpp): +0x802C a 12-byte row per car, flags at +4.
        if (const uint32_t referee = ee_r32(0x003CF194u); arena && ptr_ok(referee, 0x8860) && ee_r32(referee) == 0x003F7238u && i < ee_r32(referee + 0x8030))
            if (const uint32_t flags = ee_r32(referee + 0x802C) + i * 12; ptr_ok(flags, 12)) e.flags = (int)ee_r32(flags + 4);
        e.place = have_places ? place[i] : 0;
        rows.push_back(std::move(row));
    }
    if (!have_places) {
        // The director's standings: finishers in crossing order, then the field by position.
        std::stable_sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) {
            const bool fa = a.e.status == Status::Finished, fb = b.e.status == Status::Finished;
            if (fa != fb) return fa;
            return a.rank < b.rank;
        });
        for (size_t i = 0; i < rows.size(); ++i) rows[i].e.place = (int)i + 1;
    } else {
        // A slot the results struct left without a place goes after the placed ones, by rank.
        int last = 0;
        for (const auto &r : rows) last = std::max(last, r.e.place);
        std::vector<Row *> unplaced;
        for (auto &r : rows) if (r.e.place <= 0) unplaced.push_back(&r);
        std::stable_sort(unplaced.begin(), unplaced.end(), [](const Row *a, const Row *b) { return a->rank < b->rank; });
        for (auto *r : unplaced) r->e.place = ++last;
    }
    for (auto &r : rows) out.entries.push_back(std::move(r.e));
    std::stable_sort(out.entries.begin(), out.entries.end(), [](const Entry &a, const Entry &b) {
        return a.place != b.place ? a.place < b.place : a.slot < b.slot;
    });
    if (netplay_hooks::official_results) netplay_hooks::official_results(out);
    judge(out);
    return out;
}

void log(const unified_results::RaceResults &r) {
    using unified_results::Status;
    int finished = 0, wrecked = 0, running = 0;
    for (const auto &e : r.entries) {
        const char *st = e.status == Status::Finished ? "finished" : e.status == Status::Wrecked ? "wrecked"
                       : e.status == Status::Quit ? "quit" : "running";
        finished += e.status == Status::Finished;
        wrecked += e.status == Status::Wrecked;
        running += e.status == Status::Running;
        std::fprintf(stderr, "[results] place=%d slot=%d driver=\"%s\" car=\"%s\" %s%s time=%.2f laps=%d best=%.2f\n", e.place, e.slot,
                     e.driver.c_str(), e.car.c_str(), st, e.local ? " local" : e.human ? " human" : "", e.time_s, e.laps, e.best_lap_s);
    }
    std::fprintf(stderr, "[results] summary kind=%s event=\"%s\" track=\"%s\" cars=%zu finished=%d wrecked=%d running=%d laps=%d%s frame=%llu\n",
                 r.kind == unified_results::Kind::Race ? "race" : "arena", r.event.c_str(), r.track.c_str(), r.entries.size(),
                 finished, wrecked, running, r.laps_total, r.aborted ? " aborted" : "",
                 (unsigned long long)kernel_vblank_count());
}

void tick() {
    static const bool preview = [] { const char *v = std::getenv("EOD_RESULTS_PREVIEW"); return v && *v && *v != '0'; }();
    if (!preview) return;
    static uint32_t last_tick = 0, finished_at = 0;
    static bool shown = false;
    const uint32_t tick = ee_r32(0x003CDA8Cu);
    if (tick < last_tick) { shown = false; finished_at = 0; }  // a new race
    last_tick = tick;
    if (shown) return;
    const uint32_t cars = std::min<uint32_t>(ee_r32(kDriverCount), battle_layout::kMaxCars);
    bool local_done = false;
    for (uint32_t i = 0; i < cars && !local_done; ++i) {
        const uint32_t d = ee_r32(battle_layout::kDriverTable + i * 4);
        if (!ptr_ok(d, 0x100)) continue;
        const uint32_t car = ee_r32(d + 4);
        if (!netplay_car::is_human(car) || netplay_car::is_puppet(car)) continue;
        local_done = (!ee_r32(kMasterPtr) && (int)ee_r32(d + 0x40) > (int)ee_r32(kRaceLaps)) || ee_r32(d + 0x94) == 3 ||
                     (ee_r32(kMasterPtr) && ptr_ok(car, 0x1C34) && ee_r32(car + 0x1BE8));
    }
    if (!local_done) return;
    if (!finished_at) finished_at = tick;
    if (tick - finished_at < 120) return;  // let the pack cross the line
    shown = true;
    const auto r = collect();
    log(r);
    unified_results::show(r);
}

}  // namespace race_results
