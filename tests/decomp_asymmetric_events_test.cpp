// tests/decomp_asymmetric_events_test.cpp - Unit tests for multi-target modes
// (Gauntlet multi-hearse, Detention multi-bus, Wrangling multi-quarry, Soccer
// >10-car overflow cap + multi-ball metadata, and shared siren dispatch 0x1DA018).
#include "soccer_teams.h"
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "decomp_asymmetric_events.h"
#include "ee.h"
#include "match_rules.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>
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

static void check(bool ok, const char *msg) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        ++s_failures;
    }
}

// Guest RAM layout for unit test fixtures.
static constexpr uint32_t kHeapCursorAddr = 0x0010F800u;
static constexpr uint32_t kHeapBase       = 0x00110000u;
static constexpr uint32_t kDescBase       = 0x00101000u;
static constexpr uint32_t kValWrapBase    = 0x00103000u;
static constexpr uint32_t kValObjBase     = 0x00103100u;
static constexpr uint32_t kValObjVt       = 0x00103200u;
static constexpr uint32_t kSplineGoal1    = 0x00104000u;
static constexpr uint32_t kSplineGoal2    = 0x00105000u;
static constexpr uint32_t kSplineBound    = 0x00106000u;
static constexpr uint32_t kCarsBase       = 0x00107000u;
static constexpr uint32_t kCtrlVt         = 0x0010A000u;
static constexpr uint32_t kMasterVt       = 0x0010A100u;
static constexpr uint32_t kStatusBase     = 0x0010B000u;

// Configurable mock states for stubs.
static int32_t s_wrangle_diff = 2;
static int32_t s_soccer_max_cars = 10;
static int32_t s_detention_vt36 = 1;
static std::array<int32_t, 16> s_car_finished{};  // driver status +80 == 3, 0x1BC328
static std::array<int32_t, 16> s_car_wrecked{};   // controller vt+60 IsWrecked (src/car_damage.cpp f_001BC6C0)
static std::array<int32_t, 16> s_progress{};      // 0x14A1C8: percent of the race the car at 0x3CD584 has driven
static std::array<int32_t, 16> s_car_busted{};
static std::vector<std::pair<int32_t, int32_t>> s_results;

static inline uint32_t f_bits(float v) {
    uint32_t u;
    std::memcpy(&u, &v, 4);
    return u;
}
static inline void swf(uint32_t addr, float v) { MEM_SW(addr, f_bits(v)); }

static uint32_t guest_alloc(uint32_t size) {
    uint32_t cur = MEM_LW(kHeapCursorAddr);
    if (cur == 0u) cur = kHeapBase;
    const uint32_t aligned = (size + 15u) & ~15u;
    MEM_SW(kHeapCursorAddr, cur + (aligned ? aligned : 16u));
    return cur;
}

static void reset_regs() {
    std::memset(&g_ee, 0, sizeof g_ee);
    g_ee.r[29].sd[0] = 0x007F0000;
    g_ee.r[31].sd[0] = 0x00112230;
}

static void setup_desc(int32_t count, const uint32_t *types) {
    std::memset(g_ram + kDescBase, 0, battle_layout::setup_off(0x9E0u));
    MEM_SW(kDescBase + decomp_asymmetric::kDescOffCarCount, static_cast<uint32_t>(count));
    MEM_SW(kDescBase + decomp_asymmetric::kDescOffTrackHandle, 0x0010E000u);
    MEM_SW(kDescBase + decomp_asymmetric::kDescOffValHandle, 0x0010E100u);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t rec = kDescBase + decomp_asymmetric::kDescOffRecords +
                             static_cast<uint32_t>(i) * decomp_asymmetric::kCarRecordStride;
        MEM_SW(rec + 0x00u, types[i]);
        std::snprintf(reinterpret_cast<char *>(g_ram + rec + 0x04u), 64, "Car_%d", i);
    }
}

extern "C" {

void ee_service_interrupts(void) { std::abort(); }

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

void ee_call(uint32_t target) {
    if (target == 0x00310000u) {
        g_ee.r[2].sd[0] = s_soccer_max_cars;
    } else if (target == 0x00310004u) {
        g_ee.fpr[0].u = f_bits(180.0f);
    } else if (target == 0x00310008u) {
        g_ee.r[2].sd[0] = 0;
    } else if (target == 0x00320010u) {
        // ctrl vt+60: IsWrecked(ctrl)
        const uint32_t ctrl = g_ee.r[4].uw[0];
        const int32_t slot = static_cast<int32_t>(MEM_LW(ctrl + 4u));
        g_ee.r[2].sd[0] = (slot >= 0 && slot < 16) ? s_car_wrecked[static_cast<size_t>(slot)] : 0;
    } else if (target == 0x00320014u) {
        // ctrl vt+16: get_status(ctrl) -> status ptr
        const uint32_t ctrl = g_ee.r[4].uw[0];
        const int32_t slot = static_cast<int32_t>(MEM_LW(ctrl + 4u));
        const uint32_t st = kStatusBase + static_cast<uint32_t>(slot) * 0x80u;
        MEM_SW(st + 80u, (slot >= 0 && slot < 16 && s_car_finished[static_cast<size_t>(slot)]) ? 3u : 0u);
        MEM_SW(st + 88u, (slot >= 0 && slot < 16 && s_car_busted[static_cast<size_t>(slot)]) ? 1u : 0u);
        g_ee.r[2].sd[0] = static_cast<int32_t>(st);
    } else if (target == 0x00320020u) {
        // DetentionMaster vt+36
        g_ee.r[2].sd[0] = s_detention_vt36;
    } else if (target == 0x0031000Cu || target == 0x00310010u) {
        g_ee.r[2].sd[0] = 0;
    } else if (target == 0x00320030u) {
        // EventMaster vt+136 native HasFlashingLight fallback
        g_ee.r[2].sd[0] = 0;
    } else {
        std::fprintf(stderr, "Unexpected ee_call target %08x ra=%08x\n", target, g_ee.r[31].uw[0]);
        std::abort();
    }
}

// ---- Stubs for _orig (not exercised when EOD_DIFF is off, required for link) ----
void f_00147920_orig(void) {}
void port_0015A4E8(void) {}
void f_00147AF0_orig(void) {}
void f_00149A10_orig(void) {}
void f_00149BF8_orig(void) {}
void f_00149C20_orig(void) {}
void f_00149F08_orig(void) {}
void f_00149F90_orig(void) {}
void f_0014A0E8_orig(void) {}
void f_00165D20_orig(void) {}
// The computer drivers' brain reads its quarry from 0x3CD584; the HUD and messages read "is it me?" from there.
static uint32_t s_seen_target = 0;
static void see_gauntlet(void) { s_seen_target = MEM_LW(decomp_asymmetric::kGauntletSlotAddr); }
void port_00147BF8(void) {}
void port_00147CD0(void) { see_gauntlet(); }
void port_00149AD8(void) {}
void port_00149D38(void) { see_gauntlet(); }
void port_00149E20(void) { see_gauntlet(); }
void port_00149E58(void) { see_gauntlet(); }
void f_00165F58_orig(void) {}
void f_001660A0_orig(void) {}
void f_001662B8_orig(void) {}
void f_00166918_orig(void) {}
// The rest of Detention has one version for any number of buses; the generated code is compared in the other test.
#define UNUSED(name) void f_##name(void) {}
UNUSED(00165C98_orig) UNUSED(00165CE8_orig) UNUSED(00165E80_orig) UNUSED(00165EC0_orig)
UNUSED(00165ED0_orig) UNUSED(00165ED8_orig) UNUSED(00165EF0_orig) UNUSED(00166200_orig)
UNUSED(00166208_orig) UNUSED(00166218_orig) UNUSED(001663D8_orig) UNUSED(00166438_orig)
UNUSED(00166460_orig) UNUSED(00166950_orig) UNUSED(001669A8_orig) UNUSED(001669B0_orig)
UNUSED(001669B8_orig) UNUSED(001669C0_orig) UNUSED(001669C8_orig) UNUSED(001669D0_orig)
UNUSED(001669D8_orig) UNUSED(00166A00_orig) UNUSED(00166AF8_orig)
UNUSED(00119290) UNUSED(0012F2A8) UNUSED(0012DC38) UNUSED(0012DC30) UNUSED(001DA5D8) UNUSED(001DA9C8) UNUSED(00148E68)
#undef UNUSED
// What a viewport is shown: the counters by label, and the lines of the result message by format.
static std::vector<std::pair<uint32_t, int32_t>> s_shown;
void f_0011DF78(void) { s_shown.push_back({g_ee.r[4].uw[0], g_ee.r[5].sw[0]}); }
void f_0013F8B8(void) {}
void f_0011C7B0(void) {}
void f_00166A38_orig(void) {}
void f_002112E8(void) { g_ee.r[2].sd[0] = g_ee.r[4].sd[0]; }  // viewport n shows car n
void f_00165E88_orig(void) {}
void f_00165F08_orig(void) {}
void f_00166468_orig(void) {}
void f_00166480_orig(void) {}
void f_00166708_orig(void) {}
void f_0013F780_orig(void) {}
void f_0014B1F0_orig(void) {}
void f_001645B0_orig(void) {}
void f_001597E8_orig(void) {}
void f_00159B60_orig(void) {}
void f_00164E60_orig(void) {}
void f_00166F48_orig(void) {}
void f_001675C0_orig(void) {}
void f_001DA018_orig(void) {}

// ---- Guest callee stubs ----
void f_0012E870(void) { g_ee.r[2].sd[0] = static_cast<int32_t>(guest_alloc(g_ee.r[4].uw[0])); }
void f_0012E7D0(void) { g_ee.r[2].sd[0] = static_cast<int32_t>(guest_alloc(g_ee.r[4].uw[0])); }
void f_00165E10(void) { g_ee.r[2].sd[0] = 0; }
void f_003A5FD0(void) {
    std::memset(g_ram + g_ee.r[4].uw[0], static_cast<uint8_t>(g_ee.r[5].uw[0]), g_ee.r[6].uw[0]);
    g_ee.r[2].sd[0] = static_cast<int32_t>(g_ee.r[4].uw[0]);
}
void f_003A7068(void) { s_shown.push_back({g_ee.r[5].uw[0], g_ee.r[6].sw[0]}); g_ee.r[2].sd[0] = 0; }
void f_00151408(void) {
    const uint32_t out = g_ee.r[4].uw[0];
    const uint32_t sp = g_ee.r[5].uw[0];
    if (sp == kSplineGoal1) { swf(out, -50.0f); swf(out + 4u, 0.0f); }
    else if (sp == kSplineGoal2) { swf(out, 50.0f); swf(out + 4u, 0.0f); }
    else { swf(out, 0.0f); swf(out + 4u, 0.0f); }
    g_ee.r[2].sd[0] = 0;
}
void f_00151700(void) { g_ee.r[2].sd[0] = 0; }
void f_00151768(void) { g_ee.r[2].sd[0] = 0; }
void f_00151878(void) {
    const uint32_t sp = g_ee.r[4].uw[0];
    const float x = g_ee.fpr[12].f, z = g_ee.fpr[13].f;
    if (sp == kSplineGoal1) g_ee.r[2].sd[0] = (x < -40.0f) ? 1 : 0;
    else if (sp == kSplineGoal2) g_ee.r[2].sd[0] = (x > 40.0f) ? 1 : 0;
    else g_ee.r[2].sd[0] = (std::fabs(x) < 35.0f && std::fabs(z) < 25.0f) ? 1 : 0;
}
void f_00151958(void) { g_ee.r[2].sd[0] = 1; }
void f_00151BA0(void) {
    const uint32_t key = g_ee.r[4].uw[0];
    if (key == 0x003F4F18u) g_ee.r[2].sd[0] = static_cast<int32_t>(kSplineGoal1);
    else if (key == 0x003F4F20u) g_ee.r[2].sd[0] = static_cast<int32_t>(kSplineGoal2);
    else g_ee.r[2].sd[0] = static_cast<int32_t>(kSplineBound);
}
void f_00125388(void) { g_ee.r[2].sd[0] = static_cast<int32_t>(kValWrapBase); }
void f_00176768(void) { g_ee.r[2].sd[0] = static_cast<int32_t>(kValWrapBase + 0x100u); }
void f_0013D2F8(void) { g_ee.r[2].sd[0] = 0; }
void f_0014ED38(void) { g_ee.r[2].sd[0] = 0; }
void f_0014FE40(void) { g_ee.r[2].sd[0] = 0; }
void f_001D8F58(void) { g_ee.r[2].sd[0] = 0; }
void f_00211D88(void) { g_ee.fpr[0].f = 1.0f; }
void f_00212600(void) { g_ee.r[2].sd[0] = 1; }
void f_00212778(void) { g_ee.r[2].sd[0] = 0; }
void f_00355290(void) { g_ee.r[2].sd[0] = 0x0010F100; }
void f_00331E48(void) { g_ee.r[2].sd[0] = 0; }
void f_0039BB28(void) { g_ee.fpr[0].f = std::cos(g_ee.fpr[12].f); }
void f_0039BD68(void) { g_ee.fpr[0].f = std::sin(g_ee.fpr[12].f); }
void f_003A3CC8(void) { g_ee.r[2].sd[0] = 0; }
void f_00164A78(void) { g_ee.r[2].sd[0] = 1; }
void f_001653D8(void) { g_ee.r[2].sd[0] = 0; }
void f_0012A270(void) { g_ee.r[2].sd[0] = s_wrangle_diff; }
void f_00159BA0(void) { g_ee.r[2].sd[0] = 0; }
void f_0015A678(void) { g_ee.r[2].sd[0] = 0; }
void f_0012F4F0(void) { g_ee.r[2].sd[0] = 0; }
void f_00167E30(void) { g_ee.r[2].sd[0] = 0; }
void f_00179A08(void) {
    const int32_t slot = g_ee.r[4].sw[0];
    const uint32_t car = kCarsBase + static_cast<uint32_t>(slot) * 0x300u;
    const uint32_t ctrl = car + 0x280u;
    MEM_SW(car + 608u, ctrl);
    MEM_SW(ctrl + 0u, kCtrlVt);
    MEM_SW(ctrl + 4u, static_cast<uint32_t>(slot));
    g_ee.r[2].sd[0] = static_cast<int32_t>(car);
}
void f_0018A968(void) { g_ee.r[2].sd[0] = 0; }
void f_00201368(void) { g_ee.r[2].sd[0] = 0; }
void f_001673B8(void) { g_ee.r[2].sd[0] = 0; }
void f_00189F50(void) { g_ee.r[2].sd[0] = 0; }
void f_00201848(void) { g_ee.r[2].sd[0] = 0; }
void f_001657D0(void) { g_ee.r[2].sd[0] = 0; }
void f_00165B80(void) { g_ee.r[2].sd[0] = 0; }
void f_002018E0(void) {
    s_results.emplace_back(g_ee.r[4].sw[0], g_ee.r[5].sw[0]);
    g_ee.r[2].sd[0] = 0;
}
void f_00178DB0(void) { g_ee.r[2].sd[0] = 0x0010D000; }
void f_00138178(void) { g_ee.fpr[0].f = 100.0f; }
void f_001D95D0(void) { g_ee.r[2].sd[0] = 0; }
void f_0014A1C8(void) {
    const uint32_t slot = MEM_LW(decomp_asymmetric::kGauntletSlotAddr);
    g_ee.r[2].sd[0] = slot < 16u ? s_progress[slot] : 0;
}
void f_001DA528(void) { g_ee.r[2].sd[0] = 7; }
void f_0013EA08(void) { g_ee.fpr[0].f = 4.0f; }
void f_0013ABF0(void) { g_ee.r[2].sd[0] = 0x0010D100; }
void f_0013A950(void) { MEM_SW(g_ee.r[4].uw[0], 0u); g_ee.r[2].sd[0] = 0; }
void f_001BC2B0(void) { g_ee.r[2].sd[0] = 3; }
void f_001BC2C0(void) { g_ee.r[2].sd[0] = 1; }
void f_001BBED0(void) {
    const int32_t slot = g_ee.r[4].sw[0];
    const uint32_t obj = kCarsBase + static_cast<uint32_t>(slot) * 0x300u + 0x280u;
    MEM_SW(obj + 0u, kCtrlVt);
    MEM_SW(obj + 4u, static_cast<uint32_t>(slot));
    g_ee.r[2].sd[0] = static_cast<int32_t>(obj);
}
void f_001BC328(void) {
    const int32_t slot = g_ee.r[4].sw[0];
    g_ee.r[2].sd[0] = (slot >= 0 && slot < 16) ? s_car_finished[static_cast<size_t>(slot)] : 0;
}


}  // extern "C"

int main() {
    g_ram = static_cast<uint8_t *>(std::calloc(1, EE_RAM_SIZE));
    if (!g_ram) return 1;
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;

    MEM_SW(kCtrlVt + 60u, 0x00320010u);
    MEM_SW(kCtrlVt + 16u, 0x00320014u);
    MEM_SW(kMasterVt + 36u, 0x00320020u);
    MEM_SW(kMasterVt + 136u, 0x00320030u);

    // -------------------------------------------------------------------------
    // 1. match_rules::target_count
    // -------------------------------------------------------------------------
    {
        match_rules::Rules r{};
        r.targets = 0;
        match_rules::set_active(r);
        check(match_rules::target_count(6, 1) == 1, "target_count default=1");
        check(match_rules::target_count(6, 3) == 3, "target_count default=3");
        check(match_rules::target_count(2, 5) == 1, "target_count default clamped to grid-1");

        r.targets = match_rules::kTargetsAllVs1;
        match_rules::set_active(r);
        check(match_rules::target_count(12, 4) == 1, "target_count ALL VS 1 == 1");

        r.targets = 3;
        match_rules::set_active(r);
        check(match_rules::target_count(6, 1) == 3, "target_count explicit 3 on 6");
        check(match_rules::target_count(3, 1) == 2, "target_count explicit 3 clamped to 2 on 3");
        check(match_rules::target_count(3, 1, true) == 3, "target_count allow_equal_grid=true");
        check(match_rules::target_count(1, 1) == 1, "target_count grid=1 returns 1");
    }

    // -------------------------------------------------------------------------
    // 2. Gauntlet multi-hearse (3 hearses vs 3 hunters)
    // -------------------------------------------------------------------------
    {
        decomp_asymmetric::clear_multitarget_state();
        match_rules::Rules r{};
        r.targets = 3;
        match_rules::set_active(r);

        const uint32_t types[] = {0x50u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u};
        setup_desc(6, types);
        MEM_SW(kHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_00147920();
        const uint32_t master = g_ee.r[2].uw[0];

        check(decomp_asymmetric::gauntlet_target_count() == 3, "gauntlet 3 targets");
        for (int32_t s = 0; s < 6; ++s) {
            const bool want = (s < 3);
            check(decomp_asymmetric::is_gauntlet_target(s) == want, "gauntlet is_gauntlet_target");

            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = s;
            f_00147AF0();
            check(g_ee.r[2].sw[0] == (want ? 1 : 0), "gauntlet 0x147AF0");

            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = s;
            f_00149A10();
            check(g_ee.r[2].sw[0] == (want ? 1 : 0), "gauntlet 0x149A10");

            const uint32_t params = 0x0010C000u;
            MEM_SW(params + 56u, 0x3F800000u);  // 1.0f
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = s;
            g_ee.r[6].sd[0] = static_cast<int32_t>(params);
            f_00149BF8();
            check(MEM_LW(params + 56u) == (want ? 0x3F800000u : 0x3F000000u), "gauntlet dmg_scale");
        }

        // Shared siren dispatch 0x1DA018 for Gauntlet
        MEM_SW(decomp_asymmetric::kEventMasterPtrAddr, master);
        for (int32_t s = 0; s < 6; ++s) {
            reset_regs();
            g_ee.r[4].sd[0] = s;
            f_001DA018();
            check(g_ee.r[2].sw[0] == (s < 3 ? 1 : 0), "0x1DA018 gauntlet siren");
        }

        const auto step = [&] {
            s_results.clear();
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            f_00149F90();
            return MEM_LW(master + decomp_asymmetric::kGauntletOffState);
        };
        const auto restart = [&] {
            s_car_finished.fill(0);
            s_car_wrecked.fill(0);
            MEM_SW(master + decomp_asymmetric::kGauntletOffState, 2u);
        };
        const auto winners_are_hearses = [&](bool hearses) {
            bool ok = s_results.size() == 6u;
            for (const auto &[slot, place] : s_results) ok = ok && place == ((slot < 3) == hearses ? 1 : 2);
            return ok;
        };

        // 1 of 3 wrecked = keep going, and the lead moves to a hearse that still drives.
        restart();
        s_car_wrecked[0] = 1;
        check(step() == 2u, "1 of 3 hearses wrecked: keep going");
        check(s_results.empty(), "1 of 3 hearses wrecked: nothing scored yet");
        check(MEM_LW(decomp_asymmetric::kGauntletSlotAddr) == 1u, "gauntlet lead moves to live slot 1");

        // Every hearse wrecked = hunters win.
        s_car_wrecked[1] = s_car_wrecked[2] = 1;
        check(step() == 0u, "all hearses wrecked -> state 0 (wrecked)");
        check(winners_are_hearses(false), "wreck = hunters win");

        // One wrecked, one still driving, one home: not over yet. Then the last is wrecked: a hearse got through.
        restart();
        s_car_wrecked[0] = s_car_finished[1] = 1;
        check(step() == 2u, "a hearse still drives: keep going");
        s_car_wrecked[2] = 1;
        check(step() == 1u, "a hearse got home -> state 1 (finished)");
        check(winners_are_hearses(true), "finish = hearse wins");
    }

    // Every live hearse gets a hunter, a hunter keeps its hearse while that one drives, and each driver's brain,
    // HUD and message see the right car. The special cars of the grid are the targets.
    {
        decomp_asymmetric::clear_multitarget_state();
        match_rules::Rules r{};
        r.targets = 3;
        match_rules::set_active(r);
        const uint32_t types[] = {0x51u, 0x50u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u};
        setup_desc(9, types);
        // Special cars 0x3CBEE8: vehicle 77 is the hearse; cars 1 (the person), 4 and 6 sit in one.
        MEM_SW(kDescBase + battle_layout::setup_off(0x9A4u), 0x4214u);
        MEM_SW(0x003CBEE8u, 0x4214u);
        MEM_SW(0x003CBEE8u + 8u, 1u);
        MEM_SW(0x003CBEE8u + 0x10u, 0x0010E200u);
        std::strcpy(reinterpret_cast<char *>(g_ram + 0x0010E200u), "hearse");
        MEM_SW(0x003CBEE4u, 0x0010E300u);
        MEM_SW(0x00439704u, 1u);
        MEM_SW(0x0010E304u, 77u);
        std::strcpy(reinterpret_cast<char *>(g_ram + 0x0010E308u), "Hearse");
        for (const uint32_t s : {1u, 4u, 6u})
            MEM_SW(kDescBase + decomp_asymmetric::kDescOffRecords + s * decomp_asymmetric::kCarRecordStride + 0x6Cu, 77u);
        MEM_SW(kHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_00147920();
        const uint32_t master = g_ee.r[2].uw[0];
        const auto hearse = [](int32_t s) { return s == 1 || s == 4 || s == 6; };
        for (int32_t s = 0; s < 9; ++s) check(decomp_asymmetric::is_gauntlet_target(s) == hearse(s), "targets are the cars in hearses");

        s_car_wrecked.fill(0);
        s_car_finished.fill(0);
        const auto quarry = [&](int32_t slot) {
            reset_regs();
            g_ee.r[7].sd[0] = slot;
            const uint32_t lead = MEM_LW(decomp_asymmetric::kGauntletSlotAddr);
            f_00147CD0();
            check(MEM_LW(decomp_asymmetric::kGauntletSlotAddr) == lead, "the shared slot is put back");
            return static_cast<int32_t>(s_seen_target);
        };
        const auto update = [&] {
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            f_00149F90();
        };
        const auto hunters_on = [&](int32_t target) {
            int n = 0;
            for (int32_t s = 0; s < 9; ++s) n += !hearse(s) && !s_car_wrecked[static_cast<size_t>(s)] && quarry(s) == target;
            return n;
        };
        update();
        check(hunters_on(1) == 2 && hunters_on(4) == 2 && hunters_on(6) == 2, "every live hearse gets a hunter");
        check(quarry(4) == 4, "a hearse's own driver sees itself");
        std::array<int32_t, 9> before{};
        for (int32_t s = 0; s < 9; ++s) before[static_cast<size_t>(s)] = quarry(s);
        // Both hunters of hearse 6 are out: someone else takes over.
        for (int32_t s = 0; s < 9; ++s) if (!hearse(s) && before[static_cast<size_t>(s)] == 6) s_car_wrecked[static_cast<size_t>(s)] = 1;
        update();
        check(hunters_on(1) >= 1 && hunters_on(4) >= 1 && hunters_on(6) >= 1, "a hearse that lost its hunters gets another");
        // Hearse 1 is out: its hunters go after the others, those stay on theirs.
        for (int32_t s = 0; s < 9; ++s) before[static_cast<size_t>(s)] = quarry(s);
        s_car_wrecked[1] = 1;
        update();
        check(hunters_on(1) == 0 && hunters_on(4) + hunters_on(6) == 4, "hunters leave a wrecked hearse");
        for (int32_t s = 0; s < 9; ++s)
            if (!hearse(s) && !s_car_wrecked[static_cast<size_t>(s)] && before[static_cast<size_t>(s)] != 1)
                check(quarry(s) == before[static_cast<size_t>(s)], "a hunter stays on a hearse that drives");
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(master);
        g_ee.r[5].sd[0] = 1;
        f_00149F08();
        check(g_ee.r[2].sw[0] == 1, "the wrecked hearse is out");
        g_ee.r[5].sd[0] = 4;
        f_00149F08();
        check(g_ee.r[2].sw[0] == 0, "the others are not");

        // Final results: each hearse has its own score and none is marked a hunter.
        const uint32_t out = 0x0010C800u;
        for (uint32_t s = 0; s < 9; ++s) MEM_SW(out + 0x10u + s * 12u + 8u, 1u);
        for (const size_t s : {1u, 4u, 6u}) s_progress[s] = static_cast<int32_t>(s) * 10;
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(master);
        g_ee.r[5].sd[0] = static_cast<int32_t>(out);
        f_00149AD8();
        for (uint32_t s = 0; s < 9; ++s) {
            const uint32_t row = out + 0x10u + s * 12u;
            check(MEM_LW(row + 8u) == (hearse(static_cast<int32_t>(s)) ? 0u : 1u), "results: hearses are not hunters");
            if (hearse(static_cast<int32_t>(s))) check(MEM_LW(row + 4u) == s * 10u, "results: each hearse has its own score");
        }
        for (void (*fn)(void) : {f_00149E20, f_00149E58, f_00149D38}) {
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = 6;
            fn();
            check(s_seen_target == 6u, "the second hearse's screen is a hearse's");
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = 2;
            fn();
            check(s_seen_target == 4u || s_seen_target == 6u, "a hunter's screen shows a hearse that drives");
        }
        MEM_SW(0x003CBEE8u, 0u);
    }

    // Online the guest sits in seat 0 in their own car and the host in seat 63 in the hearse: the hearses are hunted.
    {
        hunt::Targets h;
        const auto hearse = [](int s) { return s == 63 || (s >= 1 && s <= 7); };
        h.choose(64, 8, 0, hearse);
        bool right = h.count() == 8;
        for (int s = 0; s < 64; ++s) right = right && h.has(s) == hearse(s);
        check(right, "every hearse is hunted, and nobody in an ordinary car");
        h.choose(64, 1, 0, [](int s) { return s == 63; });
        check(h.lead() == 63 && h.extended(), "one hearse far down the grid is the one hunted");
        h.choose(12, 1, 11, [](int s) { return s == 4 || s == 11; });
        check(h.lead() == 11 && !h.extended(), "a person in a hearse comes before a computer driver in one");
    }

    // The rules at full size: 128 cars, 16 targets.
    {
        hunt::Targets h;
        h.choose(128, 16, -1, [](int) { return false; });
        std::array<bool, 128> out{};
        const auto covered = [&] {
            std::array<int, 128> n{};
            for (int s = 0; s < 128; ++s) if (!h.has(s) && !out[static_cast<size_t>(s)]) ++n[static_cast<size_t>(h.quarry(s))];
            bool ok = true;
            for (int t = 0; t < 128; ++t) if (h.driving(t)) ok = ok && n[static_cast<size_t>(t)] > 0;
            return ok;
        };
        const auto assign = [&] { h.assign_hunters([&](int s) { return !out[static_cast<size_t>(s)]; }); };
        assign();
        check(h.count() == 16 && covered(), "128 cars: every live hearse gets a hunter");
        for (int s = 16; s < 112; ++s) { out[static_cast<size_t>(s)] = true; assign(); check(covered(), "128 cars: still so with 16 hunters left"); }
        for (int t = 0; t < 15; ++t) { h.settle(t, hunt::Fate::Wrecked); assign(); check(covered() && h.outcome() == hunt::Outcome::Running, "128 cars: one left, still on"); }
        h.settle(15, hunt::Fate::Home);
        check(h.outcome() == hunt::Outcome::TargetsWin, "128 cars: the last one gets home");
    }

    // A single hearse, retail rules: the wreck counts even after completed laps.
    for (const bool wrecked : {true, false}) {
        decomp_asymmetric::clear_multitarget_state();
        match_rules::set_active({});
        const uint32_t types[] = {0x51u, 0x50u, 0x51u};
        setup_desc(3, types);
        MEM_SW(kHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_00147920();
        const uint32_t master = g_ee.r[2].uw[0];
        MEM_SW(master + decomp_asymmetric::kGauntletOffState, 2u);
        s_car_wrecked.fill(0);
        s_car_finished.fill(0);
        (wrecked ? s_car_wrecked : s_car_finished)[1] = 1;
        s_progress[1] = wrecked ? 50 : 100;
        std::array<int, 3> place{};
        s_results.clear();
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(master);
        f_00149F90();
        for (const auto &[slot, p] : s_results) place[static_cast<size_t>(slot)] = p;
        check(place == (wrecked ? std::array<int, 3>{1, 2, 1} : std::array<int, 3>{2, 1, 2}),
              wrecked ? "single hearse: wreck = hunters win" : "single hearse: finish = hearse wins");
    }

    // No humans still picks a target, in both events, with the game's own rules and with a chosen count.
    for (const int targets : {0, 2}) {
        match_rules::Rules r{};
        r.targets = targets;
        const uint32_t types[] = {0x51u, 0x51u, 0x51u, 0x51u, 0x51u, 0x51u};
        for (const bool gauntlet : {true, false}) {
            decomp_asymmetric::clear_multitarget_state();
            match_rules::set_active(r);
            setup_desc(6, types);
            MEM_SW(kHeapCursorAddr, kHeapBase);
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
            gauntlet ? f_00147920() : f_00165D20();
            const int32_t lead = static_cast<int32_t>(MEM_LW(gauntlet ? decomp_asymmetric::kGauntletSlotAddr
                                                                     : decomp_asymmetric::kDetentionBusSlotAddr));
            check(lead >= 0 && (gauntlet ? decomp_asymmetric::is_gauntlet_target(lead)
                                         : decomp_asymmetric::is_detention_target(lead)), "no humans still picks a target");
            check((gauntlet ? decomp_asymmetric::gauntlet_target_count()
                            : decomp_asymmetric::detention_target_count()) == (targets ? 2 : 1), "no humans: target count");
        }
    }

    // -------------------------------------------------------------------------
    // 3. Detention multi-bus (2 buses vs 4 runners)
    // -------------------------------------------------------------------------
    {
        decomp_asymmetric::clear_multitarget_state();
        match_rules::Rules r{};
        r.targets = 2;
        match_rules::set_active(r);

        const uint32_t types[] = {0x51u, 0x50u, 0x51u, 0x51u, 0x51u, 0x51u};
        setup_desc(6, types);
        MEM_SW(kHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_00165D20();
        const uint32_t master = g_ee.r[2].uw[0];

        check(decomp_asymmetric::detention_target_count() == 2, "detention 2 buses");
        // Native human at slot 1 + next slot 0 => slots 0 and 1 are buses!
        for (int32_t s = 0; s < 6; ++s) {
            const bool is_bus = (s == 0 || s == 1);
            check(decomp_asymmetric::is_detention_target(s) == is_bus, "detention is_detention_target");

            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = s;
            f_00165E88();
            check(g_ee.r[2].sw[0] == (is_bus ? 0 : 7), "detention 0x165E88 role");

            const uint32_t params = 0x0010C100u;
            MEM_SW(params + 56u, 0x3F800000u);
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = s;
            g_ee.r[6].sd[0] = static_cast<int32_t>(params);
            f_00166468();
            check(MEM_LW(params + 56u) == (is_bus ? 0u : 0x3F800000u), "detention bus invincible");
        }

        // Shared siren dispatch 0x1DA018 for Detention
        MEM_SW(decomp_asymmetric::kEventMasterPtrAddr, master);
        for (int32_t s = 0; s < 6; ++s) {
            reset_regs();
            g_ee.r[4].sd[0] = s;
            f_001DA018();
            check(g_ee.r[2].sw[0] == ((s == 0 || s == 1) ? 1 : 0), "0x1DA018 detention siren");
        }

        // Every runner accounted for ends it. The buses win when they kept any lap from being driven.
        const uint32_t tab = MEM_LW(master + decomp_asymmetric::kDetentionOffTablePtr);
        const auto settle = [&](int32_t busted) {
            for (int32_t s = 0; s < 6; ++s) {
                const uint32_t row = tab + static_cast<uint32_t>(s) * 16u;
                const bool bus = s < 2, caught = s < 2 + busted;
                MEM_SW(row + 4u, bus ? 0u : caught ? 2u : 1u);
                MEM_SW(row + 8u, bus || caught ? 0u : 3u);  // laps driven, of 3
            }
            MEM_SW(master + 16u, 0u);
            s_results.clear();
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            f_00166708();
            check(MEM_LW(master + 16u) == 1u, "detention done when all 4 runners are settled");
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            f_00166A38();
            check(g_ee.r[2].sw[0] == busted * 25, "detention score counts the runners only");
            bool ok = s_results.size() == 6u;
            for (const auto &[slot, place] : s_results) ok = ok && place == ((slot < 2) == (busted > 0) ? 1 : 2);
            return ok;
        };
        check(settle(4), "all runners wrecked = buses win");
        check(settle(1), "one runner wrecked = buses win");
        check(settle(0), "all runners home = runners win");
        // Both buses share the score, each has a bus driver's screen, and the other bus is not one of the "Cars" left.
        const auto at = [&](void (*fn)(void), uint32_t second) {
            s_shown.clear();
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(master);
            g_ee.r[5].sd[0] = static_cast<int32_t>(second);
            fn();
        };
        const uint32_t out = 0x0010C800u;
        settle(1);
        at(f_001662B8, out);
        for (uint32_t s = 0; s < 6; ++s) {
            const uint32_t row = out + 0x14u + s * 12u;
            check(MEM_LW(row + 4u) == (s < 2 ? 0u : 1u), "results: buses are not runners");
            if (s < 2) check(MEM_LW(row) == 25u, "results: both buses have the score");
        }
        MEM_SW(tab + 5u * 16u + 4u, 0u);
        for (const uint32_t viewer : {0u, 1u, 2u}) {
            const bool bus = viewer < 2;
            at(f_00165F58, viewer);
            check(bus ? s_shown.size() == 2 && s_shown[1] == std::pair<uint32_t, int32_t>{0x003F73D0u, 1} : s_shown.empty(), "both buses see how many runners are left");
            at(f_001660A0, viewer);
            check(bus == (s_shown.size() == 2), "both buses are told what became of the runners");
            at(f_00166918, viewer);
            check(g_ee.r[2].sw[0] == (bus ? 0x428 : 0x59), "both buses have the bus driver's map");
        }
        // One runner still driving: keep going.
        MEM_SW(tab + 5u * 16u + 4u, 0u);
        MEM_SW(master + 16u, 0u);
        s_results.clear();
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(master);
        f_00166708();
        check(MEM_LW(master + 16u) == 0u && s_results.empty(), "a runner still drives: keep going");
    }

    // -------------------------------------------------------------------------
    // 4. Wrangling multi-quarry (0x159B60) + 0x1DA018
    // -------------------------------------------------------------------------
    {
        match_rules::Rules r{};
        r.targets = 3;
        match_rules::set_active(r);
        for (int32_t i = 0; i < 6; ++i) {
            reset_regs();
            g_ee.r[4].sd[0] = i;
            g_ee.r[5].sd[0] = 6;
            f_00159B60();
            check(g_ee.r[2].sw[0] == (i < 3 ? 1 : 0), "wrangling 3 quarries on 6");
        }

        r.targets = match_rules::kTargetsAllVs1;
        match_rules::set_active(r);
        for (int32_t i = 0; i < 6; ++i) {
            reset_regs();
            g_ee.r[4].sd[0] = i;
            g_ee.r[5].sd[0] = 6;
            f_00159B60();
            check(g_ee.r[2].sw[0] == (i == 0 ? 1 : 0), "wrangling ALL VS 1");
        }

        // 0x1DA018 reads WrangleMaster tab[slot].role
        const uint32_t wmaster = 0x0010C400u;
        const uint32_t wtab = 0x0010C500u;
        MEM_SW(wmaster + 0x00u, decomp_asymmetric::kWrangleVtableAddr);
        MEM_SW(wmaster + decomp_asymmetric::kWrangleOffTabPtr, wtab);
        MEM_SW(wmaster + decomp_asymmetric::kWrangleOffCount, 6u);
        for (uint32_t i = 0; i < 6u; ++i) {
            MEM_SW(wtab + i * 12u + 4u, (i < 3u) ? 1u : 0u);
        }
        MEM_SW(decomp_asymmetric::kEventMasterPtrAddr, wmaster);
        r.targets = 3;
        match_rules::set_active(r);
        for (int32_t s = 0; s < 6; ++s) {
            reset_regs();
            g_ee.r[4].sd[0] = s;
            f_001DA018();
            check(g_ee.r[2].sw[0] == (s < 3 ? 1 : 0), "0x1DA018 wrangling siren");
        }
    }

    // -------------------------------------------------------------------------
    // 5. Soccer teams of any size (0x14B1F0): everyone in one team, nobody on another's seat, the goals untouched.
    // -------------------------------------------------------------------------
    for (const int cars : {6, 10, 14, 40, 100, 128}) {
        match_rules::Rules r{};
        r.targets = 3;
        match_rules::set_active(r);
        std::vector<uint32_t> types(cars, 0x51u);
        types[0] = 0x50u;
        s_soccer_max_cars = 10;
        setup_desc(cars, types.data());
        MEM_SW(kValWrapBase + 0x20u, kValObjBase);
        MEM_SW(kValObjBase + 0x00u, kValObjVt);
        MEM_SW(kValObjVt + 0x20u, 0x00310000u);
        MEM_SW(kValObjVt + 0x28u, 0x00310004u);
        MEM_SW(kValObjVt + 0x30u, 0x00310008u);
        MEM_SW(kValObjVt + 0x3Cu, 0x0031000Cu);
        MEM_SW(kValObjVt + 0x54u, 0x00310010u);
        auto write_rect = [](uint32_t base, float x0, float x1, float z0, float z1) {
            MEM_SW(base + 0x800u, 4u);
            swf(base + 0u, x0); swf(base + 4u, z0);
            swf(base + 8u, x1); swf(base + 12u, z0);
            swf(base + 16u, x1); swf(base + 20u, z1);
            swf(base + 24u, x0); swf(base + 28u, z1);
        };
        write_rect(kSplineGoal1, -60.0f, -40.0f, -10.0f, 10.0f);
        write_rect(kSplineGoal2, 40.0f, 60.0f, -10.0f, 10.0f);
        MEM_SW(kHeapCursorAddr, kHeapBase);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(kDescBase);
        f_0014B1F0();
        const int32_t soc = static_cast<int32_t>(g_ee.r[2].uw[0]);
        const int32_t each = static_cast<int32_t>(MEM_LW(soc + decomp_asymmetric::kSoccerOffCarsPerTeam));
        check(each == cars / 2, "soccer: half the cars in each team");
        check(MEM_LW(soc + 0x790u) == kSplineGoal1 && MEM_LW(soc + 0xE80u) == kSplineGoal2, "soccer: a seat lies on a goal");
        std::vector<int> seen(cars);
        std::vector<int32_t> seats;
        for (int32_t team = 0; team < 2; ++team)
            for (int32_t i = 0; i < each; ++i) {
                const int32_t s = soccer_teams::seat(soc, team, i);
                seats.push_back(s);
                const uint32_t car = MEM_LW(s + 4);
                if (car < static_cast<uint32_t>(cars)) ++seen[car];
                check(MEM_LW(s + soccer_teams::kGoals) == 0, "soccer: goals at the start");
                check(s + soccer_teams::kSeat <= soc + soccer_teams::bytes(each), "soccer: a seat past the end of the referee");
            }
        check(std::count(seen.begin(), seen.end(), 1) == cars, "soccer: every car has one seat");
        std::sort(seats.begin(), seats.end());
        for (size_t i = 1; i < seats.size(); ++i) check(seats[i] - seats[i - 1] >= soccer_teams::kSeat, "soccer: two seats share memory");
        check(soccer_teams::places(soc, each) + cars * 4 <= soc + soccer_teams::bytes(each), "soccer: places past the end");
        check(decomp_asymmetric::soccer_ball_count() == 3, "soccer 3 balls tracked");
    }
    {   // Where they line up: apart from each other and the first five, on the field. A field too small says so.
        const auto field = [](float wide) { return [wide](float, float side) { return std::fabs(side) + 1.5f <= wide / 2; }; };
        const auto spots = soccer_teams::line_up(59, 55, field(60));
        check(spots.size() == 59, "soccer line-up: 64 a side on half a 110 x 60 m field");
        std::vector<soccer_teams::Spot> all = {{4, 0}, {8, 4}, {8, -4}, {12, 4}, {12, -4}};
        for (const auto &s : spots) {
            for (const auto &o : all) check(std::fabs(s.out - o.out) >= 6 || std::fabs(s.side - o.side) >= 3.9f, "soccer line-up: two cars share a place");
            check(s.out < 55 && std::fabs(s.side) < 29, "soccer line-up: off the field");
            all.push_back(s);
        }
        check(soccer_teams::line_up(59, 20, field(12)).size() < 10, "soccer line-up: a small field took everyone");
        check(soccer_teams::line_up(59, 55, [](float, float) { return false; }).empty(), "soccer line-up: places without a field");
    }

    if (s_failures != 0) {
        std::fprintf(stderr, "tests/decomp_asymmetric_events_test: %d failure(s)\n", s_failures);
        return 1;
    }
    std::puts("tests/decomp_asymmetric_events_test: ALL MULTI-TARGET TESTS PASS");
    return 0;
}
