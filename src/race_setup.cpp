// Live race-setup (world description) registry for the recompiled owner frames (ee.h eod_setup_fix,
// src/battle_layout.h kSetup*). Frames nest, so registration is a stack; a frame left by longjmp-like
// unwinding is dropped when a shallower one leaves.
#include "battle_layout.h"

#include "core/func_census.h"
#include "core/log.h"
#include "ee.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

static_assert(EOD_SETUP_GROWTH == battle_layout::kSetupGrowth, "ee.h EOD_SETUP_GROWTH");
static_assert(EOD_SETUP_GLOBAL == battle_layout::kSetupGlobal, "ee.h EOD_SETUP_GLOBAL");
static_assert(EOD_SETUP_TAIL == battle_layout::kSetupTail, "ee.h EOD_SETUP_TAIL");
static_assert(EOD_SETUP_SPAN == battle_layout::kSetupEnd - battle_layout::kSetupTail, "ee.h EOD_SETUP_SPAN");

extern "C" {
int32_t g_davmap_fallback = 0, g_davmap_last = -1;
uint32_t g_setup_live_n = 0;
uint32_t g_setup_live[EOD_SETUP_MAX_LIVE];

void eod_setup_enter(uint32_t wd) {
    // Frames left without their epilogue (stack reset) sit below a new one at the same depth or above.
    while (g_setup_live_n && g_setup_live[g_setup_live_n - 1] <= wd) --g_setup_live_n;
    if (getenv("EOD_SETUP_TRACE")) WARN("race setup: enter %08X (n=%u)", wd, g_setup_live_n);
    func_census_race(true);
    if (g_setup_live_n < EOD_SETUP_MAX_LIVE) g_setup_live[g_setup_live_n++] = wd;
    else WARN("race setup: more than %u nested owner frames", EOD_SETUP_MAX_LIVE);
}

void eod_setup_leave(uint32_t wd) {
    while (g_setup_live_n && g_setup_live[g_setup_live_n - 1] <= wd) --g_setup_live_n;
    if (!g_setup_live_n) func_census_race(false);
}
}

extern "C" void f_00213260(void);
extern "C" void f_0012A270(void);
extern "C" void f_00179920(void);

// Awards eve_info event record (0x200B10 / 0x200C68): entry[kAwardsEntries] of 0xE8 at +8
// {+0 slot, +4 human pad or -1, +8 isHuman}. The fill covers grid slots 0..kAwardsEntries-1 only;
// a human in a later slot takes the last AI entry so 0x201728 still finds every player.
extern "C" void eod_awards_fix_humans(uint32_t rec) {
    R128 saved[32];
    std::memcpy(saved, g_ee.r, sizeof saved);
    g_ee.r[31].ud[0] = 0x00200C2C;
    f_00213260();
    const int32_t cars = g_ee.r[2].sw[0];
    if (cars > static_cast<int32_t>(battle_layout::kAwardsEntries)) {
        f_0012A270();
        const int32_t pads = g_ee.r[2].sw[0];
        int32_t next = static_cast<int32_t>(battle_layout::kAwardsEntries) - 1;
        for (int32_t p = 0; p < pads; ++p) {
            g_ee.r[4].sd[0] = p;
            f_00179920();
            const int32_t slot = g_ee.r[2].sw[0];
            if (slot < static_cast<int32_t>(battle_layout::kAwardsEntries) || slot >= cars) continue;
            while (next >= 0 && static_cast<int32_t>(MEM_LW(rec + 8 + next * 0xE8 + 4)) != -1) --next;
            if (next < 0) break;
            const uint32_t e = rec + 8 + static_cast<uint32_t>(next--) * 0xE8;
            MEM_SW(e + 0, static_cast<uint32_t>(slot));
            MEM_SW(e + 4, static_cast<uint32_t>(p));
            MEM_SW(e + 8, 1u);
        }
    }
    std::memcpy(g_ee.r, saved, sizeof saved);
}
