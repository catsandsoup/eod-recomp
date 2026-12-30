// tools/tests/decomp_asymmetric_events_test.cpp - Bit-exact differential
// verification of all 8 Wave-3A asymmetric event controllers and BattleMaster
// lifecycle callees against their real recompiled originals (rec_010.c,
// rec_011.c, rec_012.c, rec_014.c, rec_016.c, rec_017.c) via diff_run + exact
// register, guest-RAM, and callee-trace comparison.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/log.h"
#include "core/memory.h"
#include "decomp_asymmetric_events.h"
#include "ee.h"
#include "match_rules.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>
#include <vector>

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 0;
int g_ee_irq_hold = 0;

static uint8_t s_vu0_mem[0x4000] = {};
static int s_failures = 0;

uint64_t platform_time_us() { return 123456ull; }
void log_write(LogCat, const char *, ...) {}

struct CallEvent {
    uint32_t fn;
    uint32_t ra;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t f12;
    uint32_t f13;

    bool operator==(const CallEvent &o) const {
        return fn == o.fn && ra == o.ra && a0 == o.a0 && a1 == o.a1 &&
               a2 == o.a2 && a3 == o.a3 && f12 == o.f12 && f13 == o.f13;
    }
};

static std::vector<CallEvent> s_orig_calls;
static std::vector<CallEvent> s_new_calls;

static bool s_any_return_address = false;  // where the console code was called from says nothing about a native method
static void record_call(uint32_t fn, int n_args = 0, bool has_f12 = false, bool has_f13 = false) {
    CallEvent ev{};
    ev.fn = fn;
    ev.ra = g_ee.r[31].uw[0];
    if (s_any_return_address) ev.ra = 0;
    if (n_args >= 1) ev.a0 = g_ee.r[4].uw[0];
    if (n_args >= 2) ev.a1 = g_ee.r[5].uw[0];
    if (n_args >= 3) ev.a2 = g_ee.r[6].uw[0];
    if (n_args >= 4) ev.a3 = g_ee.r[7].uw[0];
    if (has_f12) ev.f12 = g_ee.fpr[12].u;
    if (has_f13) ev.f13 = g_ee.fpr[13].u;
    if (diff_in_original_side()) {
        s_orig_calls.push_back(ev);
    } else {
        s_new_calls.push_back(ev);
    }
}

// Guest RAM addresses for stateful stubs so diff_run snapshots & restores them.
static constexpr uint32_t kStubHeapCursorAddr = 0x0010F800u;
static constexpr uint32_t kStubRngCursorAddr  = 0x0010F804u;
static constexpr uint32_t kStubSurfOnceAddr   = 0x0010F808u;
static constexpr uint32_t kStubBoundIdxAddr   = 0x0010F80Cu;

static constexpr uint32_t kHeapBase           = 0x00110000u;
static constexpr uint32_t kDescBase           = 0x00101000u;
static constexpr uint32_t kValWrapBase        = 0x00103000u;
static constexpr uint32_t kValObjBase         = 0x00103100u;
static constexpr uint32_t kValObjVt           = 0x00103200u;
static constexpr uint32_t kPointsObjBase      = 0x00103300u;
static constexpr uint32_t kPointsVt           = 0x00103400u;
static constexpr uint32_t kSplineGoal1        = 0x00104000u;
static constexpr uint32_t kSplineGoal2        = 0x00105000u;
static constexpr uint32_t kSplineBound        = 0x00106000u;
static constexpr uint32_t kMasterBufBase      = 0x00107000u;
static constexpr uint32_t kCarBase            = 0x00108000u;
static constexpr uint32_t kCtrlBase           = 0x0010A000u;
static constexpr uint32_t kCtrlVt             = 0x0010A100u;
static constexpr uint32_t kPhysBase           = 0x0010A200u;
static constexpr uint32_t kPoseRetAddr        = 0x0010A300u;

// Configurable test-case parameters read by stubs.
static int32_t s_stub_soccer_max_cars = 10;
static int32_t s_stub_soccer_over_back = 1;
static float   s_stub_soccer_time_limit = 120.0f;
static int32_t s_stub_wrangle_diff = 1;
static int32_t s_stub_wrangle_has_ringout = 1;
static int32_t s_stub_capture_fail_first = 0;

// Gauntlet / Detention runs: per-car wrecked and finished flags, the places handed out, the quarry each driver sees.
static constexpr uint32_t kHuntCars = 0x00120000u, kHuntCarStride = 0x400u, kHuntCtrlVt = 0x0012F000u, kHuntTactic = 0x0012F100u;
static bool s_hunting = false;
static int32_t s_hunt_wrecked[8], s_hunt_finished[8], s_hunt_lap[8], s_hunt_place[8], s_hunt_quarry[8];

static inline uint32_t f_bits(float v) {
    uint32_t u;
    std::memcpy(&u, &v, 4);
    return u;
}
static inline float bits_f(uint32_t u) {
    float v;
    std::memcpy(&v, &u, 4);
    return v;
}
static inline void swf(uint32_t addr, float v) { MEM_SW(addr, f_bits(v)); }

static uint32_t guest_alloc(uint32_t size) {
    uint32_t cur = MEM_LW(kStubHeapCursorAddr);
    if (cur == 0u) cur = kHeapBase;
    const uint32_t aligned = (size + 15u) & ~15u;
    MEM_SW(kStubHeapCursorAddr, cur + (aligned ? aligned : 16u));
    return cur;
}

extern "C" {
void f_00147920_orig(void);
void f_00165D20_orig(void);
void f_0013F780_orig(void);
void f_0014B1F0_orig(void);
void f_001645B0_orig(void);
void f_001597E8_orig(void);
void f_00166F48_orig(void);
void f_001675C0_orig(void);
void f_00166A38_orig(void);
// HUD and message drawing: not generated here, the cases below do not reach it.
// The ports of src/decomp/ have a test of their own; the native code around them gets the originals here.
void f_00147BF8_orig(void); void port_00147BF8(void) { f_00147BF8_orig(); }
void f_00147CD0_orig(void); void port_00147CD0(void) { f_00147CD0_orig(); }
void f_00149AD8_orig(void); void port_00149AD8(void) { f_00149AD8_orig(); }
void f_0015A4E8_orig(void); void port_0015A4E8(void) { f_0015A4E8_orig(); }
void port_00149D38(void) { std::abort(); }
void port_00149E20(void) { std::abort(); }
void port_00149E58(void) { std::abort(); }
void f_002112E8(void) { record_call(0x002112E8u, 1); g_ee.r[2].sd[0] = g_ee.r[4].sw[0] - 100; }  // viewport 100 + n shows car n
#define DETENTION(X) X(166468) X(165E88) X(165F08) X(165F58) X(1660A0) X(166918) X(1662B8) X(165C98) X(165CE8) X(165E80) X(165EC0) X(165ED0) X(165ED8) X(165EF0) X(166200) X(166208) X(166218) X(1663D8) X(166438) X(166460) X(166950) X(1669A8) X(1669B0) X(1669B8) X(1669C0) X(1669C8) X(1669D0) X(1669D8) X(166A00) X(166AF8)
#define DECLARE(n) void f_00##n(void); void f_00##n##_orig(void);
DETENTION(DECLARE)
#undef DECLARE
void f_0011DC90(void) {}  // screen edges the original looks up and never uses
void f_0011DC50(void) {}
void f_0011DC30(void) {}
void f_0011DF78(void) { record_call(0x0011DF78u, 4, true); }
void f_0013F8B8(void) { record_call(0x0013F8B8u, 2); }
void f_0011C7B0(void) { g_ee.r[6].ud[0] = MEM_LW(g_ee.r[4].uw[0]); g_ee.r[7].ud[0] = MEM_LW(g_ee.r[4].uw[0] + 19u - 3u); record_call(0x0011C7B0u, 4); }
void f_00119290(void) { record_call(0x00119290u, 1); }
void f_0012F2A8(void) { record_call(0x0012F2A8u, 2, true, true); g_ee.fpr[0].u = f_bits(41.7f); }
void f_0012DC38(void) { record_call(0x0012DC38u, 1); g_ee.r[2].sd[0] = 5; }
void f_0012DC30(void) { record_call(0x0012DC30u, 1); g_ee.r[2].sd[0] = 6; }
void f_001DA5D8(void) { g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(0x003CF198u)); }
void f_001DA9C8(void) { record_call(0x001DA9C8u, 2); g_ee.r[2].sd[0] = 7; }
void f_00148E68(void) { record_call(0x00148E68u, 2); g_ee.r[2].sd[0] = 8; }

void ee_service_interrupts(void) { std::abort(); }

void ee_call(uint32_t target) {
    if (target == 0x00310000u) {
        // ValObj vtable +0x20: getInt(obj, key, default)
        record_call(target, 3);
        g_ee.r[2].sd[0] = s_stub_soccer_max_cars;
    } else if (target == 0x00310004u) {
        // ValObj vtable +0x28: getFloat(obj, key, default_obj, $f12=default)
        record_call(target, 3, true);
        g_ee.fpr[0].u = f_bits(s_stub_soccer_time_limit);
    } else if (target == 0x00310008u) {
        // ValObj vtable +0x30: getBool(obj, key, default)
        record_call(target, 3);
        g_ee.r[2].sd[0] = s_stub_soccer_over_back;
    } else if (target == 0x0031000Cu) {
        // ValObj vtable +0x3C: getVec2(out_xz, obj, key)
        record_call(target, 3);
        const uint32_t out = g_ee.r[4].uw[0];
        const uint32_t key = g_ee.r[6].uw[0];
        if (key == 0x003F5CE8u) {  // gizmo_start
            swf(out + 0u, 25.0f);
            swf(out + 4u, -10.0f);
        } else if (key == 0x003F5CF8u) {  // wrangler_start
            swf(out + 0u, 5.0f);
            swf(out + 4u, 10.0f);
        } else {  // start_point
            swf(out + 0u, 12.5f);
            swf(out + 4u, -7.5f);
        }
    } else if (target == 0x00310010u) {
        // ValObj vtable +0x54: hasKey(obj, key)
        record_call(target, 2);
        g_ee.r[2].sd[0] = s_stub_wrangle_has_ringout;
    } else if (target == 0x00310014u) {
        // PointsObj vtable +0x40: getVec2(sret out_xz, obj, key_buf, sentinel_xz)
        record_call(target, 4);
        const uint32_t out = g_ee.r[4].uw[0];
        const uint32_t sentinel = g_ee.r[7].uw[0];
        const uint32_t idx = MEM_LW(kStubBoundIdxAddr);
        MEM_SW(kStubBoundIdxAddr, idx + 1u);
        if (idx < 2u) {
            swf(out + 0u, static_cast<float>(idx) * 20.0f + 10.0f);
            swf(out + 4u, static_cast<float>(idx) * -15.0f + 5.0f);
        } else {
            MEM_SW(out + 0u, MEM_LW(sentinel + 0u));
            MEM_SW(out + 4u, MEM_LW(sentinel + 4u));
        }
    } else if (target == 0x00310020u || target == 0x00310024u) {
        // Battle respawn: ctrl vt+0x38 / phys+0x50
        record_call(target, 2);
        g_ee.r[2].sd[0] = 0;
    } else if (target == 0x00310030u) {  // controller vt+0x3C: IsWrecked
        g_ee.r[2].sd[0] = s_hunt_wrecked[MEM_LW(g_ee.r[4].uw[0] + 4u)];
    } else if (target == 0x00310034u) {  // controller vt+0x10: driver status {+0 lap, +80 == 3 once finished}
        const uint32_t slot = MEM_LW(g_ee.r[4].uw[0] + 4u), st = kHuntCars + slot * kHuntCarStride + 0x300u;
        MEM_SW(st, static_cast<uint32_t>(s_hunt_lap[slot]));
        MEM_SW(st + 80u, s_hunt_finished[slot] ? 3u : 1u);
        g_ee.r[2].sd[0] = static_cast<int32_t>(st);
    } else if (target == 0x00310038u) {  // a tactic of the computer drivers: drive(tactic, out, out, slot, ..)
        s_hunt_quarry[g_ee.r[7].uw[0]] = static_cast<int32_t>(MEM_LW(decomp_asymmetric::kGauntletSlotAddr));
        g_ee.r[2].sd[0] = 1;
    } else if (target == 0x00310040u) {  // referee vt+0x24: is this car still in
        record_call(target, 2);
        g_ee.r[2].sd[0] = g_ee.r[5].sw[0] % 3 ? 1 : 0;
    } else {
        std::fprintf(stderr, "Unexpected ee_call target %08x\n", target);
        std::abort();
    }
}

uint8_t ee_read8_slow(uint32_t a) { return a < EE_RAM_SIZE ? g_ram[a] : 0; }
uint16_t ee_read16_slow(uint32_t a) {
    uint16_t v = 0;
    if (a + 2 <= EE_RAM_SIZE) std::memcpy(&v, g_ram + a, 2);
    return v;
}
uint32_t ee_read32_slow(uint32_t a) {
    uint32_t v = 0;
    if (a + 4 <= EE_RAM_SIZE) std::memcpy(&v, g_ram + a, 4);
    return v;
}
uint64_t ee_read64_slow(uint32_t a) {
    uint64_t v = 0;
    if (a + 8 <= EE_RAM_SIZE) std::memcpy(&v, g_ram + a, 8);
    return v;
}
void ee_write8_slow(uint32_t a, uint8_t v) { if (a < EE_RAM_SIZE) g_ram[a] = v; }
void ee_write16_slow(uint32_t a, uint16_t v) { if (a + 2 <= EE_RAM_SIZE) std::memcpy(g_ram + a, &v, 2); }
void ee_write32_slow(uint32_t a, uint32_t v) { if (a + 4 <= EE_RAM_SIZE) std::memcpy(g_ram + a, &v, 4); }
void ee_write64_slow(uint32_t a, uint64_t v) { if (a + 8 <= EE_RAM_SIZE) std::memcpy(g_ram + a, &v, 8); }
void ee_write128_slow(uint32_t a, const R128 *p) { if (a + 16 <= EE_RAM_SIZE) std::memcpy(g_ram + a, p, 16); }
void ee_read128_slow(uint32_t a, R128 *p) {
    if (a + 16 <= EE_RAM_SIZE) std::memcpy(p, g_ram + a, 16);
    else std::memset(p, 0, 16);
}
void *ee_ptr(uint32_t a) { return a < EE_RAM_SIZE ? (g_ram + a) : nullptr; }

// ---- Callee stubs ----
void f_0012E870(void) {
    record_call(0x0012E870u, 2);
    g_ee.r[2].sd[0] = static_cast<int32_t>(guest_alloc(g_ee.r[4].uw[0]));
}
void f_0012E7D0(void) {
    record_call(0x0012E7D0u, 2);
    g_ee.r[2].sd[0] = static_cast<int32_t>(guest_alloc(g_ee.r[4].uw[0]));
}
void f_00165E10(void) {
    record_call(0x00165E10u, 1);
    const uint32_t master = g_ee.r[4].uw[0];
    MEM_SW(master + 16u, 0x11111111u);
    g_ee.r[2].sd[0] = 0;
}
void f_003A5FD0(void) {
    record_call(0x003A5FD0u, 3);
    const uint32_t dst = g_ee.r[4].uw[0];
    const uint8_t val = static_cast<uint8_t>(g_ee.r[5].uw[0]);
    const uint32_t len = g_ee.r[6].uw[0];
    std::memset(g_ram + dst, val, len);
    g_ee.r[2].sd[0] = static_cast<int32_t>(dst);
}
void f_003A7068(void) {
    record_call(0x003A7068u, 3);
    const uint32_t dst = g_ee.r[4].uw[0];
    std::snprintf(reinterpret_cast<char *>(g_ram + dst), 32, "bound%u", g_ee.r[6].uw[0]);
    g_ee.r[2].sd[0] = 6;
}
void f_00151BA0(void) {
    record_call(0x00151BA0u, 1);
    const uint32_t key = g_ee.r[4].uw[0];
    if (key == 0x003F4F18u) g_ee.r[2].sd[0] = static_cast<int32_t>(kSplineGoal1);
    else if (key == 0x003F4F20u) g_ee.r[2].sd[0] = static_cast<int32_t>(kSplineGoal2);
    else if (key == 0x003F4F10u) g_ee.r[2].sd[0] = static_cast<int32_t>(kSplineBound);
    else g_ee.r[2].sd[0] = 0x00106800;
}
void f_00151958(void) {
    record_call(0x00151958u, 2);
    g_ee.r[2].sd[0] = 1;
}
void f_00151408(void) {
    record_call(0x00151408u, 2);
    const uint32_t out = g_ee.r[4].uw[0];
    const uint32_t spline = g_ee.r[5].uw[0];
    if (spline == kSplineGoal1) {
        swf(out + 0u, -50.0f);
        swf(out + 4u, 0.0f);
    } else if (spline == kSplineGoal2) {
        swf(out + 0u, 50.0f);
        swf(out + 4u, 0.0f);
    } else {
        swf(out + 0u, 3.5f);
        swf(out + 4u, -4.5f);
    }
    g_ee.r[2].sd[0] = 0;
}
void f_00355290(void) {
    record_call(0x00355290u, 2);
    g_ee.r[2].sd[0] = 0x0010F100;
}
void f_00125388(void) {
    record_call(0x00125388u, 1);
    g_ee.r[2].sd[0] = static_cast<int32_t>(kValWrapBase);
}
void f_00176768(void) {
    record_call(0x00176768u, 0);
    g_ee.r[2].sd[0] = static_cast<int32_t>(kValWrapBase + 0x100u);
}
void f_00151878(void) {
    record_call(0x00151878u, 1, true, true);
    const uint32_t spline = g_ee.r[4].uw[0];
    const float x = g_ee.fpr[12].f;
    const float z = g_ee.fpr[13].f;
    if (spline == kSplineGoal1) {
        g_ee.r[2].sd[0] = (x < -40.0f) ? 1 : 0;
    } else if (spline == kSplineGoal2) {
        g_ee.r[2].sd[0] = (x > 40.0f) ? 1 : 0;
    } else {
        g_ee.r[2].sd[0] = (std::fabs(x) < 35.0f && std::fabs(z) < 25.0f) ? 1 : 0;
    }
}
void f_00211D88(void) {
    record_call(0x00211D88u, 0, true, true);
    const float x = g_ee.fpr[12].f;
    const float z = g_ee.fpr[13].f;
    g_ee.fpr[0].f = 1.5f + 0.01f * x - 0.02f * z;
}
void f_0014FE40(void) {
    record_call(0x0014FE40u, 1);
    g_ee.r[2].sd[0] = 0;
}
void f_001D8F58(void) {
    record_call(0x001D8F58u, 3);
    const uint32_t out = g_ee.r[4].uw[0];
    const uint32_t pos_xz = g_ee.r[5].uw[0];
    const uint32_t dir_xz = g_ee.r[6].uw[0];
    std::memset(g_ram + out, 0, 0x44u);
    MEM_SW(out + 0x24u, MEM_LW(pos_xz + 0u));
    swf(out + 0x28u, 2.0f);
    MEM_SW(out + 0x2Cu, MEM_LW(pos_xz + 4u));
    MEM_SW(out + 0x00u, MEM_LW(dir_xz + 0u));
    MEM_SW(out + 0x08u, MEM_LW(dir_xz + 4u));
    g_ee.r[2].sd[0] = 0;
}
void f_0013D2F8(void) {
    record_call(0x0013D2F8u, 2);
    const uint32_t dst = g_ee.r[4].uw[0];
    const uint32_t src = g_ee.r[5].uw[0];
    std::memcpy(g_ram + dst, g_ram + src, 16u);
    g_ee.r[2].sd[0] = 0;
}
void f_0014ED38(void) {
    record_call(0x0014ED38u, 1);
    g_ee.r[2].sd[0] = 0;
}
void f_00151768(void) {
    record_call(0x00151768u, 3);
    MEM_SW(g_ee.r[4].uw[0], kPointsObjBase);
    g_ee.r[2].sd[0] = 1;
}
void f_00151700(void) {
    record_call(0x00151700u, 2);
    g_ee.r[2].sd[0] = 0;
}
void f_00164A78(void) {
    record_call(0x00164A78u, 3);
    const uint32_t a = g_ee.r[5].uw[0];
    const uint32_t b = g_ee.r[6].uw[0];
    const int eq = (MEM_LW(a) == MEM_LW(b) && MEM_LW(a + 4u) == MEM_LW(b + 4u));
    g_ee.r[2].sd[0] = eq ? 1 : 0;
}
void f_00212778(void) {
    record_call(0x00212778u, 1);
    MEM_SW(g_ee.r[4].uw[0], 0u);
    g_ee.r[2].sd[0] = 0;
}
void f_00212600(void) {
    record_call(0x00212600u, 2);
    if (s_stub_capture_fail_first && MEM_LW(kStubSurfOnceAddr) == 0u) {
        MEM_SW(kStubSurfOnceAddr, 1u);
        g_ee.r[2].sd[0] = 0;
    } else {
        g_ee.r[2].sd[0] = 1;
    }
}
void f_0039BB28(void) {
    record_call(0x0039BB28u, 0, true);
    g_ee.fpr[0].f = std::cos(g_ee.fpr[12].f);
}
void f_0039BD68(void) {
    record_call(0x0039BD68u, 0, true);
    g_ee.fpr[0].f = std::sin(g_ee.fpr[12].f);
}
void f_003A3CC8(void) {
    record_call(0x003A3CC8u, 0, true);
    const double d = static_cast<double>(g_ee.fpr[12].f);
    uint64_t bits = 0;
    std::memcpy(&bits, &d, 8);
    g_ee.r[2].ud[0] = static_cast<uint64_t>(static_cast<int32_t>(bits & 0xFFFFFFFFu));
    g_ee.r[3].ud[0] = static_cast<uint64_t>(static_cast<int32_t>(bits >> 32));
}
void f_00331E48(void) {
    record_call(0x00331E48u, 3);
    g_ee.r[2].sd[0] = 0;
}
void f_001653D8(void) {
    record_call(0x001653D8u, 1);
    g_ee.r[2].sd[0] = 0;
}
void f_0012A270(void) {
    record_call(0x0012A270u, 0);
    g_ee.r[2].sd[0] = s_stub_wrangle_diff;
}
void f_00159BA0(void) {
    record_call(0x00159BA0u, 2);
    g_ee.r[2].sd[0] = 0;
}
void f_0015A678(void) {
    record_call(0x0015A678u, 1);
    g_ee.r[2].sd[0] = 0;
}
void f_0012F4F0(void) {
    record_call(0x0012F4F0u, 2);
    const int32_t bound = g_ee.r[5].sw[0];
    const uint32_t cur = MEM_LW(kStubRngCursorAddr);
    MEM_SW(kStubRngCursorAddr, cur + 1u);
    g_ee.r[2].sd[0] = (bound > 0) ? static_cast<int32_t>(cur % static_cast<uint32_t>(bound)) : 0;
}
void f_00167E30(void) {
    record_call(0x00167E30u, 1);
    const uint32_t q = g_ee.r[4].uw[0];
    const uint32_t head = MEM_LW(q + 48u);
    MEM_SW(q + 48u, (head + 1u) & 3u);
    g_ee.r[2].sd[0] = 0;
}
void f_00179A08(void) {
    record_call(0x00179A08u, 1);
    if (s_hunting) {
        const uint32_t slot = g_ee.r[4].uw[0], car = kHuntCars + slot * kHuntCarStride;
        MEM_SW(car + 608u, car + 0x280u);
        MEM_SW(car + 0x280u, kHuntCtrlVt);
        MEM_SW(car + 0x284u, slot);
        g_ee.r[2].sd[0] = static_cast<int32_t>(car);
        return;
    }
    g_ee.r[2].sd[0] = static_cast<int32_t>(kCarBase);
}
void f_0018A968(void) {
    record_call(0x0018A968u, 1);
    g_ee.r[2].sd[0] = 0;
}
void f_00201368(void) {
    record_call(0x00201368u, 3);
    g_ee.r[2].sd[0] = 77;
}
void f_001673B8(void) {
    record_call(0x001673B8u, 2);
    g_ee.r[2].sd[0] = static_cast<int32_t>(kPoseRetAddr);
}
void f_00189F50(void) {
    record_call(0x00189F50u, 1);
    g_ee.r[2].sd[0] = 0;
}
void f_00201848(void) {
    record_call(0x00201848u, 1);
    g_ee.r[2].sd[0] = 55;
}
// src/race_setup.cpp (setup-frame registry) also holds eod_awards_fix_humans, which no case reaches.
void f_00179920(void) { std::abort(); }
void f_00213260(void) { std::abort(); }
// Multi-target (match_rules targets != 0) paths of the event natives; the diff cases run the retail rules.
void f_00138178(void) { std::abort(); }
void f_0013A950(void) { std::abort(); }
void f_0013ABF0(void) { std::abort(); }
void f_0013EA08(void) { std::abort(); }
void f_0014A1C8(void) { g_ee.r[2].sd[0] = (s_hunt_lap[MEM_LW(decomp_asymmetric::kGauntletSlotAddr)] - 1) * 50; }  // 2 laps
void f_001BC348(void) { g_ee.r[2].sd[0] = 6; }
void f_00148E90(void) {}
void f_00148EC0(void) { MEM_SW(g_ee.r[4].uw[0], 7u); }
void f_00148ED8(void) { std::abort(); }
void f_00148FB0(void) { std::abort(); }
void f_001DA580(void) { g_ee.r[2].sd[0] = 1; }
void f_001657D0(void) { std::abort(); }
void f_00165B80(void) { std::abort(); }
void f_00178DB0(void) { std::abort(); }
void f_001BBED0(void) { f_00179A08(); g_ee.r[2].sd[0] += 0x280; }
void f_001BC2B0(void) { g_ee.r[2].sd[0] = 2; }
void f_001BC2C0(void) { g_ee.r[2].sd[0] = s_hunt_lap[g_ee.r[4].uw[0]]; }
void f_001BC328(void) { g_ee.r[2].sd[0] = s_hunt_finished[g_ee.r[4].uw[0]]; }
void f_001D95D0(void) { std::abort(); }
void f_001DA528(void) { record_call(0x001DA528u, 1); g_ee.r[2].sd[0] = g_ee.r[4].sw[0] % 2; }
void f_002018E0(void) { s_hunt_place[g_ee.r[4].uw[0]] = g_ee.r[5].sw[0]; }
}  // extern "C"

static void check(bool ok, const char *msg) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        ++s_failures;
    }
}

static void reset_regs() {
    std::memset(&g_ee, 0, sizeof g_ee);
    g_ee.r[29].sd[0] = 0x007F0000;
    g_ee.r[31].sd[0] = 0x00112230;
    for (int r = 16; r <= 23; ++r) g_ee.r[r].ud[0] = 0x2222000000000000ull + static_cast<uint64_t>(r);
    g_ee.r[28].ud[0] = 0x00456780ull;
    g_ee.r[30].ud[0] = 0x007F0100ull;
    for (int f = 20; f <= 31; ++f) g_ee.fpr[f].u = 0x3F800000u + static_cast<uint32_t>(f);
}

// The description is a race-setup WD in the grown layout (battle_layout::setup_off); in the game it
// is a live owner frame, so the lifted originals' eod_setup_fix moves their tail reads the same way.
static void setup_desc(int32_t count, const uint32_t *types) {
    std::memset(g_ram + kDescBase, 0, battle_layout::kSetupTail);
    std::memset(g_ram + kDescBase + battle_layout::setup_off(battle_layout::kSetupTail), 0,
                battle_layout::kSetupEnd - battle_layout::kSetupTail);
    eod_setup_enter(kDescBase);
    MEM_SW(kDescBase + decomp_asymmetric::kDescOffCarCount, static_cast<uint32_t>(count));
    MEM_SW(kDescBase + decomp_asymmetric::kDescOffTrackHandle, 0x0010E000u);
    MEM_SW(kDescBase + decomp_asymmetric::kDescOffValHandle, 0x0010E100u);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t rec = kDescBase + decomp_asymmetric::kDescOffRecords +
                             static_cast<uint32_t>(i) * decomp_asymmetric::kCarRecordStride;
        MEM_SW(rec + 0x00u, types[i]);
        std::snprintf(reinterpret_cast<char *>(g_ram + rec + 0x04u), 64, "Driver_%d", i);
    }
}

static void setup_val_tables() {
    MEM_SW(kValWrapBase + 0x20u, kValObjBase);
    MEM_SW(kValWrapBase + 0x100u + 0x40u, 0x0010E200u);
    MEM_SW(kValObjBase + 0x00u, kValObjVt);
    MEM_SW(kValObjVt + 0x20u, 0x00310000u);
    MEM_SW(kValObjVt + 0x28u, 0x00310004u);
    MEM_SW(kValObjVt + 0x30u, 0x00310008u);
    MEM_SW(kValObjVt + 0x3Cu, 0x0031000Cu);
    MEM_SW(kValObjVt + 0x54u, 0x00310010u);

    MEM_SW(kPointsObjBase + 0x00u, kPointsVt);
    MEM_SW(kPointsVt + 0x40u, 0x00310014u);
}

static void verify_exact(const char *label, void (*wrapped)(), void (*orig)(),
                         uint32_t ram_lo, uint32_t ram_hi,
                         uint32_t glob_lo = 0x003CD000u, uint32_t glob_hi = 0x003CE000u) {
    const EEState init_ee = g_ee;
    std::vector<uint8_t> init_ram(g_ram + ram_lo, g_ram + ram_hi);
    std::vector<uint8_t> init_glob(g_ram + glob_lo, g_ram + glob_hi);

    // 1. Run original directly for reference.
    s_orig_calls.clear();
    s_new_calls.clear();
    orig();
    const EEState orig_ee = g_ee;
    std::vector<uint8_t> orig_ram(g_ram + ram_lo, g_ram + ram_hi);
    std::vector<uint8_t> orig_glob(g_ram + glob_lo, g_ram + glob_hi);

    // 2. Run wrapped (under EOD_DIFF=all, diff_run compares both sides).
    g_ee = init_ee;
    std::memcpy(g_ram + ram_lo, init_ram.data(), init_ram.size());
    std::memcpy(g_ram + glob_lo, init_glob.data(), init_glob.size());
    s_orig_calls.clear();
    s_new_calls.clear();
    wrapped();
    const EEState new_ee = g_ee;
    if (!s_orig_calls.empty()) {
        if (!(s_new_calls == s_orig_calls)) {
            std::fprintf(stderr, "FAIL [%s]: call trace differs (new=%zu orig=%zu)\n",
                         label, s_new_calls.size(), s_orig_calls.size());
            const size_t n = std::min(s_new_calls.size(), s_orig_calls.size());
            for (size_t i = 0; i < n; ++i) {
                if (!(s_new_calls[i] == s_orig_calls[i])) {
                    const auto &a = s_new_calls[i];
                    const auto &b = s_orig_calls[i];
                    std::fprintf(stderr,
                        "  [%zu] new: fn=%08x ra=%08x a0=%08x a1=%08x a2=%08x a3=%08x f12=%08x f13=%08x\n"
                        "  [%zu] orig: fn=%08x ra=%08x a0=%08x a1=%08x a2=%08x a3=%08x f12=%08x f13=%08x\n",
                        i, a.fn, a.ra, a.a0, a.a1, a.a2, a.a3, a.f12, a.f13,
                        i, b.fn, b.ra, b.a0, b.a1, b.a2, b.a3, b.f12, b.f13);
                    break;
                }
            }
            ++s_failures;
        }
    }

    const int kGpr[] = {2, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
    for (int r : kGpr) {
        if (std::memcmp(&new_ee.r[r], &orig_ee.r[r], 16) != 0) {
            std::fprintf(stderr, "FAIL [%s]: r%d new=%016llx orig=%016llx\n",
                         label, r,
                         (unsigned long long)new_ee.r[r].ud[0],
                         (unsigned long long)orig_ee.r[r].ud[0]);
            ++s_failures;
        }
    }
    for (int f = 20; f <= 31; ++f) {
        if (new_ee.fpr[f].u != orig_ee.fpr[f].u) {
            std::fprintf(stderr, "FAIL [%s]: f%d new=%08x orig=%08x\n",
                         label, f, new_ee.fpr[f].u, orig_ee.fpr[f].u);
            ++s_failures;
        }
    }
    if (std::memcmp(g_ram + ram_lo, orig_ram.data(), orig_ram.size()) != 0) {
        uint32_t at = 0;
        while (g_ram[ram_lo + at] == orig_ram[at]) ++at;
        std::fprintf(stderr, "FAIL [%s]: RAM [%08x..%08x) differs from %08x (new %02x, orig %02x)\n", label, ram_lo, ram_hi,
                     ram_lo + at, g_ram[ram_lo + at], orig_ram[at]);
        ++s_failures;
    }
    if (std::memcmp(g_ram + glob_lo, orig_glob.data(), orig_glob.size()) != 0) {
        std::fprintf(stderr, "FAIL [%s]: globals [%08x..%08x) differ\n", label, glob_lo, glob_hi);
        ++s_failures;
    }
}

int main() {
    g_ram = static_cast<uint8_t *>(std::calloc(1, EE_RAM_SIZE));
    if (!g_ram) return 1;
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;

    constexpr uint32_t kMemLo = 0x00100000u;
    constexpr uint32_t kMemHi = 0x00140000u;

    // -------------------------------------------------------------------------
    // 1. 0x00147920 — GauntletMaster
    // -------------------------------------------------------------------------
    {
        const uint32_t types_ai[] = {0x51u, 0x51u, 0x51u};
        const uint32_t types_h0[] = {0x50u, 0x51u, 0x51u};
        const uint32_t types_h2[] = {0x51u, 0x51u, 0x50u};

        MEM_SW(decomp_asymmetric::kGauntletDefaultLapsAddr, 7u);
        setup_desc(0, types_ai);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("GauntletMaster_empty", f_00147920, f_00147920_orig, kMemLo, kMemHi);
        check(static_cast<int32_t>(MEM_LW(decomp_asymmetric::kGauntletSlotAddr)) == -1, "gauntlet empty -> -1");

        setup_desc(3, types_ai);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_00147920();  // the original leaves -1 here: an event without a hearse
        check(MEM_LW(decomp_asymmetric::kGauntletSlotAddr) == 0u && decomp_asymmetric::is_gauntlet_target(0), "no humans still picks a hearse");

        setup_desc(3, types_h0);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("GauntletMaster_human_slot0", f_00147920, f_00147920_orig, kMemLo, kMemHi);
        check(MEM_LW(decomp_asymmetric::kGauntletSlotAddr) == 0u, "gauntlet human 0");

        setup_desc(3, types_h2);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("GauntletMaster_human_slot2", f_00147920, f_00147920_orig, kMemLo, kMemHi);
        check(MEM_LW(decomp_asymmetric::kGauntletSlotAddr) == 2u, "gauntlet human 2");
    }

    // -------------------------------------------------------------------------
    // 2. 0x00165D20 — DetentionMaster
    // -------------------------------------------------------------------------
    {
        const uint32_t types_ai[] = {0x51u, 0x51u};
        const uint32_t types_h1[] = {0x51u, 0x50u, 0x51u};

        setup_desc(0, types_ai);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("DetentionMaster_empty", f_00165D20, f_00165D20_orig, kMemLo, kMemHi);
        check(static_cast<int32_t>(MEM_LW(decomp_asymmetric::kDetentionBusSlotAddr)) == -1, "detention empty -> -1");

        setup_desc(2, types_ai);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_00165D20();
        check(MEM_LW(decomp_asymmetric::kDetentionBusSlotAddr) == 0u && decomp_asymmetric::is_detention_target(0), "no humans still picks a bus");

        setup_desc(3, types_h1);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("DetentionMaster_human_slot1", f_00165D20, f_00165D20_orig, kMemLo, kMemHi);
        check(MEM_LW(decomp_asymmetric::kDetentionBusSlotAddr) == 1u, "detention human 1");
    }

    // -------------------------------------------------------------------------
    // 2b. Gauntlet and Detention played out: the generated originals with one target, the native rules with several
    // -------------------------------------------------------------------------
    {
        s_hunting = true;
        MEM_SW(kHuntCtrlVt + 0x3Cu, 0x00310030u);
        MEM_SW(kHuntCtrlVt + 0x10u, 0x00310034u);
        MEM_SW(kHuntTactic, kHuntTactic + 0x10u);
        MEM_SW(kHuntTactic + 0x20u, 0x00310038u);
        const uint32_t types[] = {0x51u, 0x50u, 0x51u, 0x51u, 0x51u, 0x51u};
        const auto start = [&](void (*ctor)(void), int targets) {
            match_rules::Rules rules{};
            rules.targets = targets;
            match_rules::set_active(rules);
            for (int i = 0; i < 8; ++i) s_hunt_wrecked[i] = s_hunt_finished[i] = s_hunt_place[i] = 0, s_hunt_lap[i] = 1;
            setup_desc(6, types);
            MEM_SW(kStubHeapCursorAddr, kHeapBase);
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
            ctor();
            return g_ee.r[2].uw[0];
        };
        const auto call = [&](void (*fn)(void), uint32_t a0, uint32_t a1 = 0) {
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(a0);
            g_ee.r[5].sd[0] = static_cast<int32_t>(a1);
            fn();
        };
        const auto sides = [&](std::vector<int> winners) {
            bool ok = true;
            for (int i = 0; i < 6; ++i) ok = ok && s_hunt_place[i] == (std::find(winners.begin(), winners.end(), i) != winners.end() ? 1 : 2);
            return ok;
        };
        const uint32_t results = 0x0012E000u;
        const auto row = [&](uint32_t slot, uint32_t at) { return static_cast<int32_t>(MEM_LW(results + 0x10u + slot * 12u + at)); };

        for (const bool wrecked : {true, false}) {
            const uint32_t m = start(f_00147920, 0);
            MEM_SW(m + decomp_asymmetric::kGauntletOffState, 2u);
            call(f_00149F90, m);
            check(MEM_LW(m + decomp_asymmetric::kGauntletOffState) == 2u && !s_hunt_place[1], "one hearse drives: keep going");
            s_hunt_lap[1] = wrecked ? 2 : 3;
            (wrecked ? s_hunt_wrecked : s_hunt_finished)[1] = 1;
            call(f_00149F90, m);
            check(wrecked ? sides({0, 2, 3, 4, 5}) : sides({1}), wrecked ? "wreck = hunters win" : "finish = hearse wins");
            call(f_00149AD8, m, results);
            check(row(1, 4) == (wrecked ? 50 : 100) && row(1, 8) == 0 && row(0, 8) == 1, "one hearse: results rows");
        }
        {
            const uint32_t m = start(f_00147920, 3);  // cars 1, 0, 2
            MEM_SW(m + decomp_asymmetric::kGauntletOffState, 2u);
            s_hunt_wrecked[1] = 1;
            call(f_00149F90, m);
            check(MEM_LW(m + decomp_asymmetric::kGauntletOffState) == 2u && !s_hunt_place[1], "1 of 3 wrecked = keep going");

            // The original drivers' code (0x147BF8, 0x147CD0): hearses get the hearse's part, each hunter its own quarry.
            const uint32_t mgr = 0x0012C000u, tactics = mgr + 0xC10u;
            for (uint32_t i = 0; i < 6; ++i) MEM_SW(tactics + i * 8u, kHuntTactic);
            call(f_00147BF8, mgr);
            for (uint32_t s = 0; s < 6; ++s) check(MEM_LW(mgr + 8u + s * 0x18u) == (s < 3 ? 5u : 7u), "hearses drive as hearses");
            int hunted[6] = {};
            for (uint32_t s = 3; s < 6; ++s) {
                MEM_SW(mgr + 8u + s * 0x18u, 0u);  // on the first tactic
                reset_regs();
                g_ee.r[4].sd[0] = static_cast<int32_t>(mgr);
                g_ee.r[5].sd[0] = static_cast<int32_t>(mgr + 0xF00u);
                g_ee.r[6].sd[0] = static_cast<int32_t>(mgr + 0xF10u);
                g_ee.r[7].sd[0] = static_cast<int32_t>(s);
                g_ee.r[8].sd[0] = static_cast<int32_t>(mgr + 0xF20u);
                g_ee.r[9].sd[0] = static_cast<int32_t>(mgr + 0xF30u);
                f_00147CD0();
                ++hunted[s_hunt_quarry[s]];
            }
            check(hunted[0] >= 1 && hunted[2] >= 1 && hunted[1] == 0, "every live hearse gets a hunter");

            s_hunt_lap[2] = 3;
            s_hunt_finished[2] = s_hunt_wrecked[0] = 1;
            call(f_00149F90, m);
            check(MEM_LW(m + decomp_asymmetric::kGauntletOffState) == 1u && sides({0, 1, 2}), "3 hearses, one home = hearses win");
            call(f_00149AD8, m, results);
            check(row(2, 4) == 100 && row(0, 4) == 0 && !row(0, 8) && !row(1, 8) && !row(2, 8) && row(3, 8) == 1, "3 hearses: results rows");
        }
        for (const int buses : {0, 2}) for (const bool wrecked : {true, false}) {
            const uint32_t m = start(f_00165D20, buses);  // bus 1, or buses 1 and 0
            for (uint32_t i = 0; i < 5; ++i) MEM_SW(m + 12u + i * 4u, 0u);  // the work of 0x165E10, a stub here
            std::memset(g_ram + MEM_LW(m + 4u), 0, 6u * 16u);
            for (int i = 0; i < 6; ++i) if (!decomp_asymmetric::is_detention_target(i)) (wrecked ? s_hunt_wrecked : s_hunt_finished)[i] = 1, s_hunt_lap[i] = wrecked ? 1 : 3;
            for (int tick = 0; tick < 2; ++tick) call(f_00166708, m);
            check(MEM_LW(m + 16u) == 1u, "detention over");
            check(sides(buses ? (wrecked ? std::vector{0, 1} : std::vector{2, 3, 4, 5}) : (wrecked ? std::vector{1} : std::vector{0, 2, 3, 4, 5})),
                  wrecked ? "runners wrecked = the bus side wins" : "runners home = the runners win");
            call(f_001662B8, m, results);
            check(row(1, 4) == (wrecked ? 100 : 0) && row(0, 8) == (buses ? 0 : 1) && row(5, 8) == 1, "detention results rows");
        }
        start(f_00165D20, 0);
        for (const uint32_t driven : {0u, 1u, 2u}) {
            const uint32_t m = 0x0012D000u, tab = m + 0x40u;
            MEM_SW(m + 4u, tab);
            MEM_SW(m + 8u, 6u);
            MEM_SW(m + 32u, 2u);
            for (uint32_t i = 0; i < 6; ++i) MEM_SW(tab + i * 16u + 8u, i % 2 ? driven : 1u);
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(m);
            verify_exact("DetentionScore", f_00166A38, f_00166A38_orig, kMemLo, kMemHi);
        }
        // Every other method of Detention against the original, on random tables.
        {
            const struct { const char *name; void (*now)(void); void (*orig)(void); } methods[] = {
#define ROW(n) {#n, f_00##n, f_00##n##_orig},
                DETENTION(ROW)
#undef ROW
            };
            const uint32_t m = 0x0012D000u, tab = m + 0x40u, out = 0x0012E000u;
            uint32_t seed = 7;
            const auto next = [&](uint32_t n) { seed = seed * 1664525u + 1013904223u; return (seed >> 16) % n; };
            s_any_return_address = true;
            for (const auto &method : methods) for (int round = 0; round < 40; ++round) {
                const std::string_view name = method.name;
                const uint32_t count = next(7), bus = next(6);
                for (uint32_t w = 0; w < 0x1000u; w += 4) MEM_SW(m + w, next(4));
                for (uint32_t w = 0; w < 0x700u; w += 4) MEM_SW(out + w, 0xCCCCCCCCu);
                MEM_SW(m + 4u, name == "166950" && round % 2 ? 0u : tab);
                MEM_SW(m + 8u, count);
                MEM_SW(m, m + 0x800u);
                MEM_SW(m + 0x800u + 36u, 0x00310040u);
                MEM_SW(m + 32u, 1u + next(3));
                std::memcpy(g_ram + 0x003F7398u, "You Finished the Race!", 23);
                MEM_SW(0x003CD8F4u, bus);
                MEM_SW(0x003CF198u, next(2));
                MEM_SW(kStubHeapCursorAddr, kHeapBase);
                const bool viewport = name == "165F58" || name == "1660A0" || name == "166918";
                const uint32_t second = viewport ? 100u + (round % 2 ? bus : next(6)) : name == "1662B8" || name == "166218" ? out : next(6);
                reset_regs();
                g_ee.r[4].sd[0] = static_cast<int32_t>(m);
                g_ee.r[5].sd[0] = static_cast<int32_t>(second);
                g_ee.r[6].sd[0] = static_cast<int32_t>(name == "165EC0" || name == "166468" ? out : count);
                verify_exact(method.name, method.now, method.orig, kMemLo, kMemHi);
            }
            s_any_return_address = false;
        }
        match_rules::set_active({});
        decomp_asymmetric::clear_multitarget_state();
        s_hunting = false;
    }

    // -------------------------------------------------------------------------
    // 3. 0x0013F780 — KillDerbyMaster
    // -------------------------------------------------------------------------
    {
        const uint32_t types_mix[] = {0x50u, 0x51u, 0x50u, 0x51u};
        setup_desc(0, types_mix);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("KillDerbyMaster_empty", f_0013F780, f_0013F780_orig, kMemLo, kMemHi);

        setup_desc(4, types_mix);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("KillDerbyMaster_mixed4", f_0013F780, f_0013F780_orig, kMemLo, kMemHi);
        const uint32_t kd_ptr = MEM_LW(decomp_asymmetric::kKillDerbyMasterPtrAddr);
        check(MEM_LW(kd_ptr + decomp_asymmetric::kKillDerbyOffHumanCount) == 2u, "derby human count == 2");
    }

    // -------------------------------------------------------------------------
    // 4. 0x0014B1F0 — SoccerMaster
    // -------------------------------------------------------------------------
    {
        setup_val_tables();
        // Set up goal_1 and goal_2 polygons (4 vertices each -> ~8m subdivided)
        auto write_rect = [](uint32_t base, float x0, float x1, float z0, float z1) {
            MEM_SW(base + 0x800u, 4u);
            swf(base + 0u, x0); swf(base + 4u, z0);
            swf(base + 8u, x1); swf(base + 12u, z0);
            swf(base + 16u, x1); swf(base + 20u, z1);
            swf(base + 24u, x0); swf(base + 28u, z1);
        };
        write_rect(kSplineGoal1, -60.0f, -40.0f, -10.0f, 10.0f);
        write_rect(kSplineGoal2, 40.0f, 60.0f, -10.0f, 10.0f);
        MEM_SW(decomp_asymmetric::kSoccerBallHandleAddr, 0x0010E300u);

        const uint32_t types_10[] = {0x50u, 0x51u, 0x50u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u};
        s_stub_soccer_max_cars = 10;
        s_stub_soccer_over_back = 1;
        s_stub_soccer_time_limit = 120.0f;
        setup_desc(10, types_10);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("SoccerMaster_10cars", f_0014B1F0, f_0014B1F0_orig, kMemLo, kMemHi);
        const uint32_t soc_ptr = MEM_LW(decomp_asymmetric::kSoccerMasterPtrAddr);
        check(MEM_LW(soc_ptr + decomp_asymmetric::kSoccerOffCarsPerTeam) == 5u, "soccer 5 per team");
        check(MEM_LW(soc_ptr + decomp_asymmetric::kSoccerOffAssignedHumans) == 2u, "soccer 2 humans");

        // Track limit SoccerMaxCars = 4 (2 per team), grid filled to that limit. A grid above the track's
        // limit is expanded on purpose by the native constructor (all spawned cars get a team slot), so
        // byte parity only holds up to the track's own limit.
        s_stub_soccer_max_cars = 4;
        setup_desc(s_stub_soccer_max_cars, types_10);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("SoccerMaster_clamped4", f_0014B1F0, f_0014B1F0_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 5. 0x001645B0 — CaptureMaster
    // -------------------------------------------------------------------------
    {
        setup_val_tables();
        const uint32_t types_4[] = {0x50u, 0x51u, 0x51u, 0x51u};
        setup_desc(4, types_4);

        s_stub_capture_fail_first = 0;
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        MEM_SW(kStubBoundIdxAddr, 0u);
        MEM_SW(kStubSurfOnceAddr, 0u);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("CaptureMaster_valid_ground", f_001645B0, f_001645B0_orig, kMemLo, kMemHi);
        const uint32_t cap_ptr = g_ee.r[2].uw[0];
        check(MEM_LW(cap_ptr + decomp_asymmetric::kCaptureOffBoundCount) == 2u, "capture 2 bounds");
        check(MEM_LW(cap_ptr + decomp_asymmetric::kCaptureOffState885C) == 0x10u, "capture final flag");

        s_stub_capture_fail_first = 1;
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        MEM_SW(kStubBoundIdxAddr, 0u);
        MEM_SW(kStubSurfOnceAddr, 0u);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("CaptureMaster_surface_retry", f_001645B0, f_001645B0_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 6. 0x001597E8 — WrangleMaster
    // -------------------------------------------------------------------------
    {
        setup_val_tables();
        const uint32_t types_4[] = {0x50u, 0x51u, 0x51u, 0x51u};

        s_stub_wrangle_diff = 1;
        s_stub_wrangle_has_ringout = 0;
        setup_desc(0, types_4);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("WrangleMaster_diff1_noring", f_001597E8, f_001597E8_orig, kMemLo, kMemHi);

        s_stub_wrangle_diff = 3;
        s_stub_wrangle_has_ringout = 1;
        setup_desc(4, types_4);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("WrangleMaster_diff3_ring", f_001597E8, f_001597E8_orig, kMemLo, kMemHi);
        const uint32_t wr_ptr = MEM_LW(decomp_asymmetric::kWrangleMasterPtrAddr);
        check(MEM_LW(wr_ptr + decomp_asymmetric::kWrangleOffTimeLimit) == 0x42340000u, "wrangle diff3 45s");

        s_stub_wrangle_diff = 4;
        setup_desc(4, types_4);
        MEM_SW(kStubHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        verify_exact("WrangleMaster_diff4", f_001597E8, f_001597E8_orig, kMemLo, kMemHi);
        check(MEM_LW(MEM_LW(decomp_asymmetric::kWrangleMasterPtrAddr) + decomp_asymmetric::kWrangleOffTimeLimit) == 0x41F00000u,
              "wrangle diff4 30s");
    }

    // -------------------------------------------------------------------------
    // 7. 0x00166F48 — BattleMaster::participantKilled
    // -------------------------------------------------------------------------
    {
        std::memset(g_ram + kMasterBufBase, 0, 0xA00u);
        swf(decomp_asymmetric::kBattleSimTimeAddr, 42.5f);
        MEM_SW(decomp_asymmetric::kBattleVictimFmtTblAddr + 0u, 0x003FA000u);
        MEM_SW(decomp_asymmetric::kBattleVictimFmtTblAddr + 4u, 0x003FA020u);
        MEM_SW(decomp_asymmetric::kBattleKillFmtTblAddr + 0u, 0x003FA040u);
        MEM_SW(decomp_asymmetric::kBattleKillFmtTblAddr + 4u, 0x003FA060u);
        MEM_SW(decomp_asymmetric::kBattleKillFmtTblAddr + 8u, 0x003FA080u);
        MEM_SW(decomp_asymmetric::kBattleSuicideFmtTblAddr + 0u, 0x003FA0A0u);

        // Normal kill with wrap-around on victim queue (tail=3, head=0 -> advances head)
        const uint32_t victim_q = kMasterBufBase + 1u * 0x50u + decomp_asymmetric::kBattlePartMsgQueueOff;
        MEM_SW(victim_q + 48u, 0u);
        MEM_SW(victim_q + 52u, 3u);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kMasterBufBase);
        g_ee.r[5].sd[0] = 1;  // victim
        g_ee.r[6].sd[0] = 2;  // attacker
        verify_exact("BattleParticipantKilled_normal_wrap", f_00166F48, f_00166F48_orig, kMemLo, kMemHi);

        // Environment kill (attacker == -1)
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kMasterBufBase);
        g_ee.r[5].sd[0] = 0;
        g_ee.r[6].sd[0] = -1;
        verify_exact("BattleParticipantKilled_env", f_00166F48, f_00166F48_orig, kMemLo, kMemHi);

        // Suicide (victim == attacker)
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kMasterBufBase);
        g_ee.r[5].sd[0] = 3;
        g_ee.r[6].sd[0] = 3;
        verify_exact("BattleParticipantKilled_suicide", f_00166F48, f_00166F48_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 8. 0x001675C0 — BattleMaster::respawn
    // -------------------------------------------------------------------------
    {
        std::memset(g_ram + kMasterBufBase, 0, 0xA00u);
        MEM_SW(kMasterBufBase + 2u * 0x50u + decomp_asymmetric::kBattlePartDeadOff, 1u);
        MEM_SW(kCarBase + 0x260u, kCtrlBase);
        MEM_SW(kCtrlBase + 0x00u, kCtrlVt);
        MEM_SW(kCtrlVt + 0x38u, 0x00310020u);
        MEM_SW(kCarBase + 0x98u, kPhysBase);
        MEM_SW(kPhysBase + 0x50u, 0x00310024u);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kMasterBufBase);
        g_ee.r[5].sd[0] = 2;
        verify_exact("BattleRespawn", f_001675C0, f_001675C0_orig, kMemLo, kMemHi);
        check(MEM_LW(kMasterBufBase + 2u * 0x50u + decomp_asymmetric::kBattlePartDeadOff) == 0u, "dead flag cleared");
    }

    diff_report();
    if (s_failures) {
        std::fprintf(stderr, "decomp_asymmetric_events_test: %d failure(s)\n", s_failures);
        return 1;
    }
    std::puts("decomp_asymmetric_events_test: ALL 8 FUNCTIONS PASS (0 mismatches)");
    return 0;
}
