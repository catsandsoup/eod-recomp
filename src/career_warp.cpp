// career_warp.cpp - the free-roam half of EOD_DIRECT_START="mode=career;place=...;eve=..." (src/session_start.h).
//
// Once the Career hub has answered Drive Around, the Home Driver (vtable 0x3F8398, per-frame update 0x16FE48,
// home object at 0x3CDA04) runs every frame on the game thread. A few frames after it starts (so the world,
// the player's car and the area records are in place) the warp calls the game's own Jump To teleport
// 0x16F488(area) -- the call the pause menu's teleport list (teleport.lyt, 0x386DE8) makes -- once.
// The "where am I" word 0x3CDA00 (9 = no area) is logged for a second afterwards, so a run shows where the
// car arrived. eve= is handled by src/hle_dev_career.cpp (CareerDoEve at the start of free roam).
#include "core/cpu.h"
#include "core/memory.h"
#include "funcs.h"
#include "session_start.h"
#include "career_trace.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" {
void port_0016FE48(void);
}

namespace {
constexpr uint32_t kHome = 0x003CDA04;      // Home Driver object while free roam runs
constexpr uint32_t kArea = 0x003CDA00;      // area the player's car is in (9 = none)
constexpr int kSettleFrames = 30;           // Home Driver updates before the teleport

uint32_t call(void (*fn)(void), uint32_t a0) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = a0;
    fn();
    const uint32_t v0 = g_ee.r[2].uw[0];
    g_ee = saved;
    return v0;
}
float rf(uint32_t a) { const uint32_t v = ee_r32(a); float f; std::memcpy(&f, &v, 4); return f; }
}  // namespace

// HomeDriver::Update(home)
extern "C" void f_0016FE48(void) {
    port_0016FE48();
    if (career_trace::enabled()) {
        static uint32_t last_area = 0xFFFFFFFFu;
        const uint32_t cur_area = ee_r32(kArea);
        if (cur_area != last_area) {
            const uint32_t home = ee_r32(kHome);
            career_trace::log_ee("HomeDriver::Update:area_change", 0x0016FE48u,
                                 "prev_area=%u new_area=%u zone=%d pending=%d driving=%d",
                                 last_area, cur_area,
                                 home ? (int)ee_r32(home + 3056) : -1,
                                 home ? (int)ee_r32(home + 3060) : -1,
                                 home ? (int)ee_r32(home + 3064) : -1);
            last_area = cur_area;
        }
    }
    // Developer (EOD_CAREER_WARP_TRACE=1): the Home Driver's zone fields twice a second, warp or not.
    static const bool trace = std::getenv("EOD_CAREER_WARP_TRACE") != nullptr;
    static int tick = 0;
    if (trace && ++tick % 30 == 0) {
        const uint32_t home = ee_r32(kHome);
        std::fprintf(stderr, "[CAREER_WARP] trace %d: area %u (zone %d, pending %d, driving %d)\n", tick, ee_r32(kArea),
                     (int)ee_r32(home + 3056), (int)ee_r32(home + 3060), (int)ee_r32(home + 3064));
    }
    // Resettable PendingCareerWarp: reusable from both cold-boot direct start
    // and mid-Career Unified Front-End / Pause Rail warp requests.
    PendingCareerWarp &warp = career_warp_state();
    if (!warp.active) {
        const SessionRequest *req = career_warp_request();
        if (req && !req->place.empty() && req->place != "here" && req->place != "Here") {
            static bool boot_armed = false;
            if (!boot_armed) {
                boot_armed = true;
                const int settle = std::getenv("EOD_CAREER_WARP_DELAY") ? std::atoi(std::getenv("EOD_CAREER_WARP_DELAY")) : kSettleFrames;
                career_warp_arm(career_place_index(req->place), req->eve, settle);
            }
        }
    }
    static int after = -1;
    // While the home menu is open its answer still has to put the car on the drive (0x16F480), so the jump comes after.
    if (warp.active && !career_hub_menu_open() && warp.target_place >= 0 && warp.target_place < kCareerPlaces) {
        ++warp.frames_elapsed;
        if (warp.frames_elapsed >= warp.delay_frames && ee_r32(kHome)) {
            const int place = warp.target_place;
            warp.active = false;
            warp.target_place = -1;
            warp.frames_elapsed = 0;
            std::fprintf(stderr, "[CAREER_WARP] teleport to %s (area %d), from area %u\n",
                         career_place_name(place), place, ee_r32(kArea));
            career_trace::log_ee("career_warp:teleport", 0x0016F488u,
                                 "target_place=%s target_area=%d from_area=%u",
                                 career_place_name(place), place, ee_r32(kArea));
            // As the pause menu's Jump To does (0x112F18 opens the pause, 0x113490 closes it): the world is paused
            // around the teleport and resumed right after it (this update does not run while the world is paused).
            const bool was_paused = call(f_001766E8, 0) != 0;
            if (!was_paused) { call(f_00176710, 0); call(f_002393B8, 0); }
            call(f_0016F488, (uint32_t)place);
            if (!was_paused) { call(f_001766F8, 0); call(f_002393A8, 0); }
            after = 0;
        }
    }
    if (after >= 0 && after <= 600 && after % 30 == 0) {
        const uint32_t home = ee_r32(kHome);
        const uint32_t car = call(f_00179A08, call(f_00179920, 0));
        std::fprintf(stderr, "[CAREER_WARP] +%d frames: area %u (home zone %d, pending %d, driving %d), car at %.1f %.1f %.1f\n", after,
                     ee_r32(kArea), (int)ee_r32(home + 3056), (int)ee_r32(home + 3060), (int)ee_r32(home + 3064),
                     car ? rf(car + 0x88) : 0.f, car ? rf(car + 0x8C) : 0.f, car ? rf(car + 0x90) : 0.f);
    }
    if (after >= 0) ++after;
}
