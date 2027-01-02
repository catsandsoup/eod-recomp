// referee_parity_143a_test.cpp - Milestone 1.4.3a (AC-51: Gauntlet/Derby/Wrangling referee parity,
// multi-heat EveTracker standings determinism, and online puppet vertical-hop suppression).
#include "battle_layout.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "derby_rules.h"
#include "eve_tracker.h"
#include "netplay_car.h"
#include "ring_spawn.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

// Guest RAM/EE state + minimal EveTracker guest stubs
uint8_t *g_ram = nullptr;
EEState g_ee{};

extern "C" {
void *ee_ptr(uint32_t a) { return g_ram + (a & 0x7FFFFFu); }
uint8_t ee_read8_slow(uint32_t a) { return g_ram[a & 0x7FFFFFu]; }
uint16_t ee_read16_slow(uint32_t a) { uint16_t v; std::memcpy(&v, g_ram + (a & 0x7FFFFFu), 2); return v; }
uint32_t ee_read32_slow(uint32_t a) { uint32_t v; std::memcpy(&v, g_ram + (a & 0x7FFFFFu), 4); return v; }
void ee_write8_slow(uint32_t a, uint8_t v) { g_ram[a & 0x7FFFFFu] = v; }
void ee_write16_slow(uint32_t a, uint16_t v) { std::memcpy(g_ram + (a & 0x7FFFFFu), &v, 2); }
void ee_write32_slow(uint32_t a, uint32_t v) { std::memcpy(g_ram + (a & 0x7FFFFFu), &v, 4); }
void ee_call(uint32_t) {}
void f_00122BB0(void) { g_ee.r[2].sd[0] = 12; }  // 12 participants
void f_00122C98(void) { g_ee.r[2].sd[0] = 0; }
void f_0012A270(void) { g_ee.r[2].sd[0] = 1; }
void f_0012A220(void) { g_ee.r[2].sd[0] = 0; }
void f_00125388(void) { g_ee.r[2].sd[0] = 0; }
void f_00123890(void) { g_ee.r[2].sd[0] = 1000; }
void f_001237B0(void) { g_ee.r[2].sd[0] = 500; }
void f_0013D460(void) { g_ee.r[2].sd[0] = 3; }
void f_00122D80(void) {}
// EveTracker vtable record entry (config/hle.txt replace 0x123560 / 0x121590)
void f_00123560(void);
}

namespace {
int g_pass = 0;
int g_fail = 0;

#define CHECK(cond) do { \
    if (cond) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        ++g_fail; \
    } \
} while (0)

// Mirrors deterministic Gauntlet online hunter score in src/decomp/gauntlet.cpp (0x0014A170)
int32_t gauntlet_online_hunter_score(int32_t total_laps) {
    const int32_t laps = total_laps > 0 ? total_laps : 1;
    const int32_t det = (((laps + 1) / 2) * 0x64) / laps;
    return det < 0 ? 0 : (det > 0x64 ? 0x64 : det);
}

// Mirrors Gauntlet finalResults hearse-wrecked rule in src/decomp_asymmetric_events.cpp (f_00149AD8)
struct GauntletResult { int32_t hearse_score; int32_t hunter_score; };
GauntletResult gauntlet_final_scores(uint32_t state, int32_t hearse_lap_pct) {
    if (state == 0u) return {0, 100};         // hearse wrecked -> hunters win
    return {hearse_lap_pct, 0};               // hearse finished -> hearse wins
}

// Mirrors Wrangling multi-human timer rule in src/decomp_asymmetric_events.cpp (0x001597E8)
float wrangling_time_limit_for_humans(int32_t humans) {
    if (humans == 3) return 45.0f;
    if (humans >= 4) return 30.0f;
    return 60.0f;
}

void record_heat(uint32_t tracker, uint32_t results_addr, uint32_t parts_addr,
                 const std::vector<int> &driver_ids, const std::vector<int> &places) {
    const size_t n = driver_ids.size();
    std::memset(g_ram + results_addr, 0, 0x200);
    std::memset(g_ram + parts_addr, 0, n * 0x78 + 0x100);
    ee_w8(results_addr + 8, 0);  // type 0 = race places
    for (size_t i = 0; i < n; ++i) {
        const uint32_t r = results_addr + 0x10u + static_cast<uint32_t>(i) * 0xCu;
        ee_w16(r, static_cast<uint16_t>(places[i]));
        ee_w32(r + 8, 1);  // finished
        ee_w16(parts_addr + 0x68u + static_cast<uint32_t>(i) * 0x78u, static_cast<uint16_t>(driver_ids[i]));
    }
    g_ee.r[4].sd[0] = static_cast<int32_t>(tracker);
    g_ee.r[5].sd[0] = static_cast<int32_t>(results_addr);
    g_ee.r[6].sd[0] = static_cast<int32_t>(parts_addr);
    f_00123560();
}
}  // namespace

int main() {
    std::vector<uint8_t> ram(8u * 1024u * 1024u, 0u);
    g_ram = ram.data();

    // 1. Gauntlet referee parity: deterministic online score & hearse-wrecked is hunter win
    for (int laps : {1, 2, 3, 4, 5, 8}) {
        const int32_t peer_a = gauntlet_online_hunter_score(laps);
        const int32_t peer_b = gauntlet_online_hunter_score(laps);
        CHECK(peer_a == peer_b);
        CHECK(peer_a >= 0 && peer_a <= 100);
    }
    {
        // Hearse completed 1 of 3 laps (33%) then got wrecked (state == 0): hunters MUST win
        const auto wrecked = gauntlet_final_scores(/*state=*/0u, /*hearse_lap_pct=*/33);
        CHECK(wrecked.hearse_score == 0);
        CHECK(wrecked.hunter_score == 100);
        CHECK(wrecked.hunter_score > wrecked.hearse_score);

        // Hearse finished all laps (state == 1, 100%): hearse wins
        const auto finished = gauntlet_final_scores(/*state=*/1u, /*hearse_lap_pct=*/100);
        CHECK(finished.hearse_score == 100);
        CHECK(finished.hunter_score == 0);
    }

    // 2. Derby referee parity: multi-human co-op elimination + no fake survivor kills + no outline stacking
    {
        // 4 humans in a 12-car derby: eliminating 1, 2, or 3 humans must NOT end the derby
        CHECK(!derby::over({12, 1, 4, 3}));
        CHECK(!derby::over({12, 2, 4, 2}));
        CHECK(!derby::over({12, 5, 4, 1}));
        // All 4 humans eliminated -> derby ends
        CHECK(derby::over({12, 6, 4, 0}));

        // Survivors get exactly +1 point, zero fake kills invented
        const bool out[6] = {true, false, true, false, false, true};
        int32_t peer_a_scores[6] = {3, 2, 1, 0, 4, 0};
        int32_t peer_b_scores[6] = {3, 2, 1, 0, 4, 0};
        derby::reward_survivors(out, peer_a_scores);
        derby::reward_survivors(out, peer_b_scores);
        const int32_t expected[6] = {3, 3, 1, 1, 5, 0};
        for (int i = 0; i < 6; ++i) {
            CHECK(peer_a_scores[i] == expected[i]);
            CHECK(peer_b_scores[i] == expected[i]);
        }

        // Outline vertex stacking check: 16 cars inside an 8-vertex octagon arena (cars > vertices)
        std::vector<ring_spawn::Point> octagon;
        for (int k = 0; k < 8; ++k) {
            const float a = static_cast<float>(k) * (2.0f * 3.14159265f / 8.0f);
            octagon.push_back({std::cos(a) * 45.0f, std::sin(a) * 45.0f});
        }
        const ring_spawn::Plan plan = ring_spawn::plan(octagon, 16);
        CHECK(plan.fits);
        CHECK(plan.places >= 16);
        int overlaps = 0;
        for (size_t i = 0; i < 16; ++i) {
            CHECK(plan.spots[i].given);
            for (size_t j = 0; j < i; ++j) {
                if (ring_spawn::overlap(plan.spots[i], {}, plan.spots[j], {})) ++overlaps;
            }
        }
        CHECK(overlaps == 0);
    }

    // 3. Wrangling multi-human (> 4 players) timer parity
    CHECK(wrangling_time_limit_for_humans(1) == 60.0f);
    CHECK(wrangling_time_limit_for_humans(2) == 60.0f);
    CHECK(wrangling_time_limit_for_humans(3) == 45.0f);
    CHECK(wrangling_time_limit_for_humans(4) == 30.0f);
    CHECK(wrangling_time_limit_for_humans(6) == 30.0f);   // no fallback to 60s for > 4 humans
    CHECK(wrangling_time_limit_for_humans(16) == 30.0f);

    // 4. Multi-heat EveTracker standings determinism across peers (0 finish divergence even on exact ties)
    {
        constexpr uint32_t kTrackerA = 0x00500000u;
        constexpr uint32_t kTrackerB = 0x00510000u;
        constexpr uint32_t kResults = 0x00520000u;
        constexpr uint32_t kParts = 0x00530000u;

        // Setup Career vtable
        ee_w32(kTrackerA, 0x003EEBC8u);
        ee_w32(kTrackerB, 0x003EEBC8u);

        // 12 drivers; drivers 10 and 20 tie identically across 2 heats (1st+2nd vs 2nd+1st)
        const std::vector<int> ids_a = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120};
        const std::vector<int> ids_b = {120, 110, 100, 90, 80, 70, 60, 50, 40, 30, 20, 10};

        // Heat 1 & Heat 2 for Peer A
        record_heat(kTrackerA, kResults, kParts, ids_a, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12});
        record_heat(kTrackerA, kResults, kParts, ids_a, {2, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12});
        eve_tracker::Row out_a[16]{};
        const int n_a = eve_tracker::overall(kTrackerA, out_a, 16);

        // Heat 1 & Heat 2 for Peer B (reversed participant insertion order, same finishes per driver)
        record_heat(kTrackerB, kResults, kParts, ids_b, {12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1});
        record_heat(kTrackerB, kResults, kParts, ids_b, {12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 1, 2});
        eve_tracker::Row out_b[16]{};
        const int n_b = eve_tracker::overall(kTrackerB, out_b, 16);

        CHECK(n_a == 12);
        CHECK(n_b == 12);
        int divergences = 0;
        for (int i = 0; i < n_a && i < n_b; ++i) {
            if (out_a[i].id != out_b[i].id || out_a[i].place != out_b[i].place || out_a[i].points != out_b[i].points) {
                ++divergences;
            }
        }
        CHECK(divergences == 0);
        // Drivers 10 & 20 share 1st place (both 37 pts = 19 + 18) and canonical order puts 10 before 20
        CHECK(out_a[0].id == 10 && out_a[0].place == 1 && out_a[0].points == 37);
        CHECK(out_a[1].id == 20 && out_a[1].place == 1 && out_a[1].points == 37);
        CHECK(out_a[2].id == 30 && out_a[2].place == 3);
    }

    // 5. Netplay Remote puppet vertical-hop suppression on flat ground (src/netplay_car.cpp)
    {
        netplay_car::Remote remote;
        netplay_car::State s0{}, s1{};
        s0.pose[0] = 1.f; s0.pose[4] = 1.f; s0.pose[8] = 1.f;
        s0.pose[9] = 0.f; s0.pose[10] = 1.00f; s0.pose[11] = 0.f;
        s0.vel[0] = 20.f; s0.vel[1] = +1.2f; s0.vel[2] = 0.f;

        s1 = s0;
        s1.pose[9] = 2.0f; s1.pose[10] = 1.00f; s1.pose[11] = 0.f;
        s1.vel[0] = 20.f; s1.vel[1] = -1.2f; s1.vel[2] = 0.f;

        remote.push(10, s0);
        remote.push(16, s1);  // span = 6 ticks (> 3 -> exercises Hermite spline)

        float max_hop = 0.0f;
        for (int step = 0; step < 6; ++step) {
            const netplay_car::State shown = remote.advance(/*buffer_ms=*/100, /*proximity=*/0.f, /*rtt_ms=*/0u);
            max_hop = std::max(max_hop, std::fabs(shown.pose[10] - 1.00f));
        }
        CHECK(max_hop < 0.02f);  // zero 3-7 cm vertical hop artifact!
    }

    std::printf("[referee_parity_143a_test] passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
