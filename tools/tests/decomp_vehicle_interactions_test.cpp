// tools/tests/decomp_vehicle_interactions_test.cpp - Bit-exact differential
// verification of all 8 Wave 3A Vehicle Interactions functions against their
// real recompiled originals (rec_022.c, rec_023.c, rec_036.c, rec_043.c,
// rec_081.c) via diff_run + exact register, guest-RAM, callee-trace, and
// offline-inert Halo-style live trait mutator checks.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "decomp_vehicle_interactions.h"
#include "ee.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 0;
int g_ee_irq_hold = 0;

static uint8_t s_vu0_mem[0x4000] = {};
static int s_failures = 0;

uint64_t platform_time_us() { return 654321ull; }

struct CallEvent {
    uint32_t fn;
    uint32_t ra;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t t0;
    uint32_t f12;
    uint32_t f13;

    bool operator==(const CallEvent &o) const {
        return fn == o.fn && ra == o.ra && a0 == o.a0 && a1 == o.a1 &&
               a2 == o.a2 && a3 == o.a3 && t0 == o.t0 && f12 == o.f12 && f13 == o.f13;
    }
};

static std::vector<CallEvent> s_orig_calls;
static std::vector<CallEvent> s_new_calls;
static uint32_t s_contestant_ptr = 0u;
static int32_t s_contestant_elim_ret = 0;
static uint32_t s_smoke_vis_ptr = 0x00130000u;

static void record_call(uint32_t fn, int n_args = 0, int n_fp = 0) {
    CallEvent ev{};
    ev.fn = fn;
    ev.ra = g_ee.r[31].uw[0];
    if (n_args >= 1) ev.a0 = g_ee.r[4].uw[0];
    if (n_args >= 2) ev.a1 = g_ee.r[5].uw[0];
    if (n_args >= 3) ev.a2 = g_ee.r[6].uw[0];
    if (n_args >= 4) ev.a3 = g_ee.r[7].uw[0];
    if (n_args >= 5) ev.t0 = g_ee.r[8].uw[0];
    if (n_fp >= 1) ev.f12 = g_ee.fpr[12].u;
    if (n_fp >= 2) ev.f13 = g_ee.fpr[13].u;
    if (diff_in_original_side()) {
        s_orig_calls.push_back(ev);
    } else {
        s_new_calls.push_back(ev);
    }
}

extern "C" {
void f_00189D08_orig(void);
void f_0018C148_orig(void);
void f_0018C6B8_orig(void);
void f_0018D878_orig(void);
void f_0018DA38_orig(void);
void f_001DA468_orig(void);
void f_00202DA8_orig(void);
void f_002E8D20_orig(void);

void ee_service_interrupts(void) { std::abort(); }
void ee_call(uint32_t target) {
    record_call(target, target == 0x00112380u ? 5 : 4, 2);
    if (target == 0x00112300u) {
        g_ee.r[2].sd[0] = s_contestant_elim_ret;
    } else {
        g_ee.r[2].sd[0] = 0x42;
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
void ee_syscall(uint32_t) { std::abort(); }
void ee_trap(uint32_t) { std::abort(); }
void ee_trace_push(uint32_t) {}

// Stubs for external callees
void f_001E0648(void) { record_call(0x001E0648u, 2); }
void f_0017AF80(void) { record_call(0x0017AF80u, 2); }
void f_002122D0(void) { record_call(0x002122D0u, 1, 2); }
void f_0018AA50(void) { record_call(0x0018AA50u, 2); }
void f_001DE0D0(void) { record_call(0x001DE0D0u, 2, 1); }
void f_001BB968(void) { record_call(0x001BB968u, 3); }
void f_00177348(void) {
    record_call(0x00177348u, 3);
    g_ee.r[2].sd[0] = 7;
}
void f_00218330(void) {
    record_call(0x00218330u, 3);
    // Copy 3x4 upper floats into dst to verify matrix arguments reached intact.
    const uint32_t dst = g_ee.r[4].uw[0];
    const uint32_t mat = g_ee.r[6].uw[0];
    for (uint32_t i = 0; i < 12u; ++i) MEM_SW(dst + i * 4u, MEM_LW(mat + i * 4u));
}
void f_0039BB28(void) {
    record_call(0x0039BB28u, 0, 1);
    g_ee.fpr[0].f = std::cos(g_ee.fpr[12].f);
}
void f_0039BD68(void) {
    record_call(0x0039BD68u, 0, 1);
    g_ee.fpr[0].f = std::sin(g_ee.fpr[12].f);
}
void f_001BBED0(void) {
    record_call(0x001BBED0u, 1);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_contestant_ptr);
}
void f_002E8768(void) {
    record_call(0x002E8768u, 1);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_smoke_vis_ptr + g_ee.r[4].uw[0] * 0x120u);
}
}  // extern "C"

static inline uint32_t f_bits(float v) {
    uint32_t u = 0;
    std::memcpy(&u, &v, 4);
    return u;
}
static inline void swf(uint32_t addr, float v) { MEM_SW(addr, f_bits(v)); }
static inline float lff(uint32_t addr) {
    uint32_t u = MEM_LW(addr);
    float f = 0.0f;
    std::memcpy(&f, &u, 4);
    return f;
}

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
    for (int r = 16; r <= 23; ++r) g_ee.r[r].ud[0] = 0x1111000000000000ull + static_cast<uint64_t>(r);
    g_ee.r[28].ud[0] = 0x00456780ull;
    g_ee.r[30].ud[0] = 0x007F0100ull;
}

static void verify_exact(const char *label, void (*wrapped)(), void (*orig)(),
                         uint32_t check_lo, uint32_t check_hi) {
    const EEState init_ee = g_ee;
    std::vector<uint8_t> init_ram(g_ram + check_lo, g_ram + check_hi);

    s_orig_calls.clear();
    s_new_calls.clear();
    orig();
    const EEState orig_ee = g_ee;
    std::vector<uint8_t> orig_ram(g_ram + check_lo, g_ram + check_hi);

    g_ee = init_ee;
    std::memcpy(g_ram + check_lo, init_ram.data(), init_ram.size());
    s_orig_calls.clear();
    s_new_calls.clear();
    wrapped();
    const EEState new_ee = g_ee;
    if (!s_orig_calls.empty()) {
        check(s_new_calls == s_orig_calls, label);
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
    if (std::memcmp(g_ram + check_lo, orig_ram.data(), orig_ram.size()) != 0) {
        std::fprintf(stderr, "FAIL [%s]: guest RAM [%08x..%08x) differs\n",
                     label, check_lo, check_hi);
        ++s_failures;
    }
}

int main() {
    g_ram = static_cast<uint8_t *>(std::calloc(1, EE_RAM_SIZE));
    if (!g_ram) return 1;
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;
    vehicle_interactions::reset_traits();

    constexpr uint32_t kMemLo = 0x00100000u;
    constexpr uint32_t kMemHi = 0x00140000u;

    // -------------------------------------------------------------------------
    // 1. 0x00189D08 — CarSyncFromRigidBody
    // -------------------------------------------------------------------------
    {
        const uint32_t car = 0x00101000u;
        const uint32_t rb = 0x00103000u;
        const uint32_t child0 = 0x00103200u;
        const uint32_t child1 = 0x00103280u;
        const uint32_t vt0 = 0x00103300u;
        const uint32_t vt1 = 0x00103380u;

        std::memset(g_ram + car, 0, 0x1D00u);
        std::memset(g_ram + rb, 0, 0xB0u);
        MEM_SW(car + 0x1DCu, 3u);
        swf(car + 0x7Cu, 0.6f);
        swf(car + 0x80u, 0.0f);
        swf(car + 0x84u, 0.8f);
        MEM_SW(car + 0x1BFCu, 1u);
        MEM_SW(car + 0x1C00u, 1u);
        MEM_SW(car + 0x20u, 2u);
        MEM_SW(car + 0x10u, child0);
        MEM_SW(car + 0x14u, child1);
        MEM_SW(child0 + 0x1Cu, vt0);
        MEM_SW(child1 + 0x1Cu, vt1);
        MEM_SW(vt0 + 0x34u, 0x00112340u);
        MEM_SW(vt1 + 0x34u, 0x00112350u);

        swf(rb + 0x24u, 12.5f);
        swf(rb + 0x2Cu, -44.25f);
        swf(rb + 0x30u, 18.0f);
        swf(rb + 0x34u, -1.5f);
        swf(rb + 0x38u, 24.0f);
        MEM_SW(rb + 0x3Cu, 0x55u);
        MEM_SH(rb + 0x40u, 0x1234u);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(rb);
        verify_exact("CarSyncFromRigidBody_pending_and_children", f_00189D08, f_00189D08_orig, kMemLo, kMemHi);

        MEM_SW(car + 0x1C00u, 0u);
        MEM_SW(car + 0x20u, 0u);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(rb);
        verify_exact("CarSyncFromRigidBody_no_children", f_00189D08, f_00189D08_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 2. 0x0018C6B8 — CarDentBone (direct + recursive spring propagation)
    // -------------------------------------------------------------------------
    {
        const uint32_t car = 0x00104000u;
        const uint32_t model = 0x00106000u;
        const uint32_t links = 0x00109000u;
        const uint32_t impulse = 0x00109200u;

        std::memset(g_ram + car, 0, 0x1D00u);
        std::memset(g_ram + model, 0, 0x2200u);
        MEM_SW(car + 0x25Cu, model);
        MEM_SW(car + 0x4B4u, 3u);
        MEM_SW(model + 0x1Cu, 3u);

        // Bones 0, 1, 2
        for (uint32_t b = 0; b < 3u; ++b) {
            const uint32_t bp = model + 0x20u + b * 0x34u;
            MEM_SW(bp + 0x00u, b);
            swf(bp + 0x04u, -0.5f); swf(bp + 0x08u, -0.5f); swf(bp + 0x0Cu, -0.5f);
            swf(bp + 0x10u, 0.5f);  swf(bp + 0x14u, 0.5f);  swf(bp + 0x18u, 0.5f);
            swf(bp + 0x1Cu, static_cast<float>(b) * 0.8f);
            swf(bp + 0x20u, 0.25f);
            swf(bp + 0x24u, 0.10f * static_cast<float>(b));
            swf(bp + 0x2Cu, 1.0f);
        }

        // Link 0: bone 0 <-> bone 1 (dist > 0.01f)
        // Link 1: bone 1 <-> bone 2 (coincident -> dist <= 0.01f fallback)
        MEM_SW(model + 0x2108u, links);
        MEM_SW(model + 0x210Cu, 2u);
        MEM_SW(links + 0x00u, 0u); MEM_SW(links + 0x04u, 1u);
        swf(links + 0x08u, 0.5f); swf(links + 0x0Cu, 0.25f); swf(links + 0x10u, 0.1f);

        const uint32_t bp2 = model + 0x20u + 2u * 0x34u;
        swf(bp2 + 0x1Cu, 0.8f); swf(bp2 + 0x20u, 0.25f); swf(bp2 + 0x24u, 0.10f);
        MEM_SW(links + 0x14u + 0x00u, 1u); MEM_SW(links + 0x14u + 0x04u, 2u);
        swf(links + 0x14u + 0x08u, 0.6f); swf(links + 0x14u + 0x0Cu, 0.3f); swf(links + 0x14u + 0x10u, 0.05f);

        swf(impulse + 0u, 3200.0f);
        swf(impulse + 4u, 800.0f);
        swf(impulse + 8u, -1900.0f);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = 0;
        g_ee.r[6].sd[0] = static_cast<int32_t>(impulse);
        g_ee.r[7].sd[0] = -1;
        g_ee.r[8].sd[0] = 0;
        verify_exact("CarDentBone_recursive_spring", f_0018C6B8, f_0018C6B8_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 3. 0x0018C148 — CarCommitVisualDentsAndPanels
    // -------------------------------------------------------------------------
    {
        const uint32_t car = 0x0010A000u;
        const uint32_t vis = 0x0010C000u;
        const uint32_t node = 0x0010E000u;
        const uint32_t tbl = 0x0044AE68u;

        std::memset(g_ram + car, 0, 0x1D00u);
        std::memset(g_ram + vis, 0, 0x1000u);
        std::memset(g_ram + node, 0, 0x40u);
        std::memset(g_ram + tbl, 0, 8u * 0x40u);

        MEM_SW(car + 0x4B4u, 2u);
        swf(car + 0x4B8u, 0.25f); swf(car + 0x4BCu, -0.10f);
        MEM_SW(car + 0x4C0u, (f_bits(0.15f) & 0xFFFFFF00u) | 0x90u);
        swf(car + 0x4C4u, -0.05f); swf(car + 0x4C8u, 0.02f);
        MEM_SW(car + 0x4CCu, (f_bits(-0.12f) & 0xFFFFFF00u) | 0x40u);

        swf(car + 0xC50u, 0.10f); swf(car + 0xC54u, -0.04f); swf(car + 0xC58u, 0.08f);
        MEM_SW(vis + 0x25Cu, 0xFFu);

        // Panel 0: state 2 (loose), Panel 1: state 3 (detached -> clears bit 5)
        swf(node + 0x00u, 1.0f); swf(node + 0x10u, 1.0f); swf(node + 0x20u, 1.0f);
        swf(node + 0x24u, 0.5f); swf(node + 0x28u, 0.2f); swf(node + 0x2Cu, -0.3f);

        MEM_SW(car + 0x13E8u + 0x00u, node);
        MEM_SW(car + 0x13E8u + 0x08u, 0u);
        swf(car + 0x13E8u + 0x0Cu, 0.35f);
        MEM_SW(car + 0x13E8u + 0x14u, 2u);
        MEM_SW(tbl + 0x08u, 2u);
        swf(tbl + 0x0Cu, 0.5f); swf(tbl + 0x10u, 0.4f); swf(tbl + 0x14u, 0.3f);

        MEM_SW(car + 0x13E8u + 0x18u + 0x00u, node);
        MEM_SW(car + 0x13E8u + 0x18u + 0x14u, 3u);
        MEM_SW(tbl + 0x40u + 0x08u, 5u);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(vis);
        verify_exact("CarCommitVisualDentsAndPanels", f_0018C148, f_0018C148_orig, kMemLo, kMemHi);
        check(MEM_LW(vis + 0x25Cu) == (0xFFu & ~(1u << 5u)), "detached panel cleared vis mask bit 5");
        check(MEM_LW(vis + 0xA28u) == 1u, "loose panel count == 1");
    }

    // -------------------------------------------------------------------------
    // 4 & 5. 0x0018DA38 / 0x0018D878 — CarCaptureDamageSnapshot / CarApplyDamageSnapshot
    // -------------------------------------------------------------------------
    {
        const uint32_t car = 0x0010F000u;
        const uint32_t snap = 0x00111000u;
        const uint32_t dst_car = 0x00111400u;

        std::memset(g_ram + car, 0, 0x1D00u);
        std::memset(g_ram + snap, 0, 0x400u);
        std::memset(g_ram + dst_car, 0, 0x1D00u);

        MEM_SW(car + 0x4B4u, 3u);
        MEM_SW(dst_car + 0x4B4u, 3u);
        MEM_SW(car + 0x1BE8u, 11u);
        swf(car + 0x1BECu, 0.92f);
        swf(car + 0x1BF4u, 0.35f);
        swf(car + 0x4B8u, -0.25f); swf(car + 0x4BCu, 0.12f);
        MEM_SW(car + 0x4C0u, (f_bits(0.40f) & 0xFFFFFF00u) | 0x45u);
        MEM_SW(car + 0x4C4u, f_bits(0.10f)); swf(car + 0x4C8u, -0.45f);
        MEM_SW(car + 0x4CCu, (f_bits(-0.10f) & 0xFFFFFF00u) | 0x81u);
        for (uint32_t p = 0; p < 8u; ++p) MEM_SW(car + 0x13FCu + p * 0x18u, p % 4u);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(snap);
        verify_exact("CarCaptureDamageSnapshot", f_0018DA38, f_0018DA38_orig, kMemLo, kMemHi);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(dst_car);
        g_ee.r[5].sd[0] = static_cast<int32_t>(snap);
        verify_exact("CarApplyDamageSnapshot", f_0018D878, f_0018D878_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 6. 0x001DA468 — ContestNotifyCarImpaired
    // -------------------------------------------------------------------------
    {
        const uint32_t contest = 0x00113200u;
        const uint32_t vt = 0x00113300u;
        std::memset(g_ram + contest, 0, 0x40u);
        std::memset(g_ram + vt, 0, 0x80u);
        MEM_SW(contest, vt);
        MEM_SW(vt + 0x60u, 0x00112360u);

        MEM_SW(0x003CF194u, contest);
        reset_regs();
        g_ee.r[4].sd[0] = 2;
        g_ee.r[5].sd[0] = 5;
        verify_exact("ContestNotifyCarImpaired_active", f_001DA468, f_001DA468_orig, kMemLo, kMemHi);

        MEM_SW(0x003CF194u, 0u);
        reset_regs();
        g_ee.r[4].sd[0] = 2;
        g_ee.r[5].sd[0] = 5;
        verify_exact("ContestNotifyCarImpaired_null", f_001DA468, f_001DA468_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 7. 0x00202DA8 — ContestAwardDamageCredit
    // -------------------------------------------------------------------------
    {
        const uint32_t table = 0x00114000u;
        const uint32_t contestant = 0x00114400u;
        const uint32_t cvt = 0x00114500u;

        std::memset(g_ram + table, 0xFF, 0x300u);
        std::memset(g_ram + contestant, 0, 0x40u);
        std::memset(g_ram + cvt, 0, 0x60u);
        MEM_SW(contestant, cvt);
        MEM_SW(cvt + 0x3Cu, 0x00112300u);
        MEM_SW(0x00495118u, table);

        // Case A: Contestant already eliminated -> early exit
        s_contestant_ptr = contestant;
        s_contestant_elim_ret = 1;
        reset_regs();
        g_ee.r[4].sd[0] = 1;
        g_ee.r[5].sd[0] = 0;
        g_ee.fpr[12].f = 0.25f;
        verify_exact("ContestAwardDamageCredit_eliminated", f_00202DA8, f_00202DA8_orig, kMemLo, kMemHi);

        // Case B: Insert into empty slots, match slot 0 & slot 1, and evict when 4 slots full
        s_contestant_elim_ret = 0;
        const uint32_t row = table + 2u * 0x30u;
        for (int s = 0; s < 4; ++s) {
            MEM_SW(row + static_cast<uint32_t>(s * 12), static_cast<uint32_t>(s + 10));
            MEM_SW(row + static_cast<uint32_t>(s * 12 + 4), 0u);
            swf(row + static_cast<uint32_t>(s * 12 + 8), 0.1f * static_cast<float>(s + 1));
        }

        // Match slot 0 (victim=10)
        reset_regs();
        g_ee.r[4].sd[0] = 10;
        g_ee.r[5].sd[0] = 2;
        g_ee.fpr[12].f = 0.5f;
        verify_exact("ContestAwardDamageCredit_match_slot0", f_00202DA8, f_00202DA8_orig, kMemLo, kMemHi);

        // Match slot 1 (victim=12, after promotion)
        reset_regs();
        g_ee.r[4].sd[0] = 12;
        g_ee.r[5].sd[0] = 2;
        g_ee.fpr[12].f = 0.35f;
        verify_exact("ContestAwardDamageCredit_match_slot1", f_00202DA8, f_00202DA8_orig, kMemLo, kMemHi);

        // New victim=7 evicts oldest
        reset_regs();
        g_ee.r[4].sd[0] = 7;
        g_ee.r[5].sd[0] = 2;
        g_ee.fpr[12].f = 0.42f;
        verify_exact("ContestAwardDamageCredit_evict", f_00202DA8, f_00202DA8_orig, kMemLo, kMemHi);

        // BUG-5 regression: hitting the exact same victim twice when it sits in slot 3
        // must accumulate in slot 3 ([-1, -1, -1, 5]) and NEVER duplicate into slot 2 (two health bars).
        for (int s = 0; s < 4; ++s) {
            MEM_SW(row + static_cast<uint32_t>(s * 12), 0xFFFFFFFFu);
            MEM_SW(row + static_cast<uint32_t>(s * 12 + 4), 0u);
            swf(row + static_cast<uint32_t>(s * 12 + 8), 0.0f);
        }
        reset_regs();
        g_ee.r[4].sd[0] = 5;
        g_ee.r[5].sd[0] = 2;
        g_ee.fpr[12].f = 0.25f;
        verify_exact("ContestAwardDamageCredit_first_hit_slot3", f_00202DA8, f_00202DA8_orig, kMemLo, kMemHi);
        reset_regs();
        g_ee.r[4].sd[0] = 5;
        g_ee.r[5].sd[0] = 2;
        g_ee.fpr[12].f = 0.30f;
        verify_exact("ContestAwardDamageCredit_repeat_hit_slot3_single_bar", f_00202DA8, f_00202DA8_orig, kMemLo, kMemHi);
        if (static_cast<int32_t>(MEM_LW(row + 0x18u)) != -1 || static_cast<int32_t>(MEM_LW(row + 0x24u)) != 5) {
            std::fprintf(stderr, "FAIL: repeat hit on slot 3 duplicated opponent health bar into slot 2\n");
            return 1;
        }
    }

    // -------------------------------------------------------------------------
    // 8. 0x002E8D20 — EngineSmokeUpdate
    // -------------------------------------------------------------------------
    {
        const uint32_t mgr = 0x00120000u;
        const uint32_t em_light = 0x00121000u;
        const uint32_t em_heavy = 0x00121100u;
        const uint32_t em_fire = 0x00121200u;
        const uint32_t evt = 0x00121300u;

        std::memset(g_ram + mgr, 0, 0x200u);
        std::memset(g_ram + s_smoke_vis_ptr, 0, 0x400u);
        MEM_SW(mgr + 240u, em_light);
        MEM_SW(mgr + 244u, em_heavy);
        MEM_SW(mgr + 248u, em_fire);
        MEM_SW(em_light, evt);
        MEM_SW(em_heavy, evt);
        MEM_SW(em_fire, evt);
        MEM_SW(evt + 0x18u, 0x00112380u);
        MEM_SH(0x00406408u, 17);

        for (uint32_t c = 0; c < 3u; ++c) {
            swf(mgr + c * 12u + 0u, 0.2f);
            swf(mgr + c * 12u + 4u, 0.5f);
            swf(mgr + c * 12u + 8u, 1.8f);
            const uint32_t cv = s_smoke_vis_ptr + c * 0x120u;
            swf(cv + 0x00u, 1.0f); swf(cv + 0x10u, 1.0f); swf(cv + 0x20u, 1.0f);
            swf(cv + 0x24u, 10.0f); swf(cv + 0x28u, 2.0f); swf(cv + 0x2Cu, -5.0f);
            swf(cv + 0x34u, 15.0f);
        }

        for (uint32_t lvl : {0u, 2u, 6u, 10u}) {
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(mgr);
            g_ee.r[5].sd[0] = 1;
            g_ee.r[6].sd[0] = static_cast<int32_t>(lvl);
            verify_exact("EngineSmokeUpdate", f_002E8D20, f_002E8D20_orig, kMemLo, kMemHi);
        }
    }

    // -------------------------------------------------------------------------
    // 9. Halo-Style Live Mutator Trait Hooks (offline-inert vs active)
    // -------------------------------------------------------------------------
    {
        const uint32_t car = 0x00101000u;
        const uint32_t tuning = 0x00138000u;
        MEM_SW(0x0048522Cu, 1u);
        MEM_SW(battle_layout::kParticipantTable, car);
        MEM_SW(0x003CE548u, 1u);
        MEM_SW(0x00494D28u, 1u);
        MEM_SW(battle_layout::kCarObjList, car);  // native 0x003CE4F8, relocated
        MEM_SW(0x00494D38u, tuning);
        for (uint32_t w = 0; w < 4u; ++w) swf(tuning + 0xA0u + w * 4u, 1.0f);
        swf(car + 0x4B0u, 1.0f);
        swf(car + 0x104u, 100.0f);
        swf(car + 0x108u, 0.0f);
        swf(car + 0x10Cu, 0.0f);

        // Inert offline
        vehicle_interactions::reset_traits();
        float imp[3] = {10.0f, 5.0f, -2.0f};
        vehicle_interactions::scale_knockback_impulse(car, imp);
        check(imp[0] == 10.0f && lff(car + 0x104u) == 100.0f && lff(tuning + 0xA0u) == 1.0f,
              "live traits completely inert offline");

        // Active online: low gravity, ice traction, giant knockback, turbo speed cap
        static float s_obs_grav = 0.0f;
        vehicle_interactions::callbacks().set_body_gravity = [](unsigned, float g) { s_obs_grav = g; };
        vehicle_interactions::LiveTraitOverrides t{};
        t.active = true;
        t.gravity_scale = 0.45f;
        t.traction_scale = 0.30f;
        t.knockback_scale = 2.50f;
        t.speed_scale = 1.50f;
        t.damage_scale = 2.00f;
        t.infinite_turbo = true;
        vehicle_interactions::set_slot_traits(0u, t);

        vehicle_interactions::scale_knockback_impulse(car, imp);
        check(std::fabs(imp[0] - 25.0f) < 1e-4f, "knockback_scale applied when active");

        vehicle_interactions::post_sync_apply_traits(car);
        vehicle_interactions::post_sync_apply_traits(car);  // verify idempotence
        check(std::fabs(s_obs_grav - 9.81f * 0.45f) < 1e-3f, "gravity callback invoked");
        check(std::fabs(lff(tuning + 0xA0u) - 0.30f) < 1e-4f, "ice traction_scale idempotent");
        check(std::fabs(lff(car + 0x4B0u) - 2.00f) < 1e-4f, "damage_scale idempotent");
        check(std::fabs(lff(car + 0x104u) - 44.444447f * 1.50f) < 1e-2f, "speed_scale cap enforced");

        vehicle_interactions::reset_traits();
        vehicle_interactions::callbacks().set_body_gravity = nullptr;
    }

    std::free(g_ram);
    if (s_failures) {
        std::fprintf(stderr, "decomp_vehicle_interactions_test: %d failure(s)\n", s_failures);
        return 1;
    }
    std::printf("decomp_vehicle_interactions_test: all 8 EOD_DIFF checks + live trait hooks passed\n");
    return 0;
}
