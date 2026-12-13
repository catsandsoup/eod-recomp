// Live race-setup (world description) registry for the recompiled owner frames (ee.h eod_setup_fix,
// src/battle_layout.h kSetup*). Frames nest, so registration is a stack; a frame left by longjmp-like
// unwinding is dropped when a shallower one leaves.
#include "battle_layout.h"

#include "core/log.h"
#include "ee.h"

#include <cstdio>
#include <cstdlib>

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
    if (g_setup_live_n < EOD_SETUP_MAX_LIVE) g_setup_live[g_setup_live_n++] = wd;
    else WARN("race setup: more than %u nested owner frames", EOD_SETUP_MAX_LIVE);
}

void eod_setup_leave(uint32_t wd) {
    while (g_setup_live_n && g_setup_live[g_setup_live_n - 1] <= wd) --g_setup_live_n;
}
}
extern "C" void eod_davmap_dbg(uint32_t sp, uint32_t s5, int32_t s4) {  // TEMP
    static int n; if (n++ > 12) return;
    const uint32_t F = 0x300, D = battle_layout::kDavmapShift, cnt = MEM_LW(s5 + 0x7C + D);
    fprintf(stderr, "[dav] s5=%x s4=%d target=%d t1=%d chassis=%u cands=%d fb=%d flags:", s5, s4, (int)MEM_LW(sp + 0x188 + F), (int)MEM_LW(sp + 0x180 + F), cnt, (int)MEM_LW(s5), g_davmap_fallback);
    for (uint32_t i = 0; i < cnt && i < 40; ++i) fprintf(stderr, " %u:%x", MEM_LW(sp + 0x50 + 4 * i), MEM_LW(s5 + 0x80 + D + 4 * i));
    fprintf(stderr, "\n");
}
