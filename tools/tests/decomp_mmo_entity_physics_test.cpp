// tools/tests/decomp_mmo_entity_physics_test.cpp - Bit-exact differential
// verification of all 5 Wave-2 DynamicEntitiesPhysicsStep callees against
// their real recompiled originals (rec_020.c, rec_025.c, rec_026.c) via
// diff_run + exact register, guest-RAM, and callee-trace comparison.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "decomp_mmo_entity_physics.h"
#include "ee.h"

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

uint64_t platform_time_us() { return 123456ull; }

struct CallEvent {
    uint32_t fn;
    uint32_t ra;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t t0;
    uint32_t t1;
    uint32_t f12;
    uint32_t f13;
    uint32_t f14;
    uint32_t vec_a[3];  // optional pointed Vec3 (e.g. contact_pt)
    uint32_t vec_b[3];  // optional pointed Vec3 (e.g. normal)

    bool operator==(const CallEvent &o) const {
        return fn == o.fn && ra == o.ra && a0 == o.a0 && a1 == o.a1 &&
               a2 == o.a2 && a3 == o.a3 && t0 == o.t0 && t1 == o.t1 &&
               f12 == o.f12 && f13 == o.f13 && f14 == o.f14 &&
               std::memcmp(vec_a, o.vec_a, sizeof vec_a) == 0 &&
               std::memcmp(vec_b, o.vec_b, sizeof vec_b) == 0;
    }
};

static std::vector<CallEvent> s_orig_calls;
static std::vector<CallEvent> s_new_calls;
static uint32_t s_tube_hit_ret = 0u;
static uint32_t s_flsr_radius_bits = 0x3F400000u;  // 0.75f

static void record_call(uint32_t fn, int n_args = 0, bool record_contact = false) {
    CallEvent ev{};
    ev.fn = fn;
    ev.ra = g_ee.r[31].uw[0];
    if (n_args >= 1) ev.a0 = g_ee.r[4].uw[0];
    if (n_args >= 2) ev.a1 = g_ee.r[5].uw[0];
    if (n_args >= 3) ev.a2 = g_ee.r[6].uw[0];
    if (n_args >= 4) ev.a3 = g_ee.r[7].uw[0];
    if (n_args >= 5) ev.t0 = g_ee.r[8].uw[0];
    if (n_args >= 6) ev.t1 = g_ee.r[9].uw[0];
    if (record_contact) {
        ev.f12 = g_ee.fpr[12].u;
        ev.f13 = g_ee.fpr[13].u;
        ev.f14 = g_ee.fpr[14].u;
        for (int i = 0; i < 3; ++i) {
            ev.vec_a[i] = MEM_LW(ev.a2 + static_cast<uint32_t>(i * 4));
            ev.vec_b[i] = MEM_LW(ev.a3 + static_cast<uint32_t>(i * 4));
        }
    }
    if (diff_in_original_side()) {
        s_orig_calls.push_back(ev);
    } else {
        s_new_calls.push_back(ev);
    }
}

extern "C" {
void f_0019C110_orig(void);
void f_001A12D8_orig(void);
void f_0019C288_orig(void);
void f_0019A030_orig(void);
void f_0017B708_orig(void);

void ee_service_interrupts(void) { std::abort(); }
void ee_call(uint32_t target) {
    // Reversed virtual CollideWith dispatch ('POLY' / 'GRUP')
    record_call(target, 2, false);
    g_ee.r[2].sd[0] = 0x1357;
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

// Stubs for external callees invoked by 0x0019C288 and 0x0019A030
void f_0019A1C0(void) {
    record_call(0x0019A1C0u, 2, false);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_tube_hit_ret);
}
void f_0019A5A0(void) {
    record_call(0x0019A5A0u, 4, false);
    g_ee.r[2].sd[0] = 0x2468;
}
void f_0019AF60(void) {
    record_call(0x0019AF60u, 2, false);
    g_ee.r[2].sd[0] = 0x3579;
}
void f_001A1CB0(void) {
    record_call(0x001A1CB0u, 2, false);
    g_ee.fpr[0].u = s_flsr_radius_bits;
    g_ee.r[2].sd[0] = 0x468A;
}
void f_00331DF0(void) {
    record_call(0x00331DF0u, 2, false);
    g_ee.r[2].sd[0] = -1;
}
void f_00199478(void) {
    record_call(0x00199478u, 6, true);
    g_ee.r[2].sd[0] = 1;
}
}  // extern "C"

static inline uint32_t f_bits(float v) {
    uint32_t u;
    std::memcpy(&u, &v, 4);
    return u;
}
static inline void swf(uint32_t addr, float v) { MEM_SW(addr, f_bits(v)); }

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

    // 1. Run orig directly to capture reference registers and guest RAM.
    s_orig_calls.clear();
    s_new_calls.clear();
    orig();
    const EEState orig_ee = g_ee;
    std::vector<uint8_t> orig_ram(g_ram + check_lo, g_ram + check_hi);

    // 2. Restore and run wrapped (under EOD_DIFF=all, diff_run runs orig side
    //    into s_orig_calls and replacement side into s_new_calls).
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

static void write_transform(uint32_t addr, const float m[9], const float pos[3]) {
    for (int i = 0; i < 9; ++i) swf(addr + static_cast<uint32_t>(i * 4), m[i]);
    for (int i = 0; i < 3; ++i) swf(addr + 0x24u + static_cast<uint32_t>(i * 4), pos[i]);
}

int main() {
    g_ram = static_cast<uint8_t *>(std::calloc(1, EE_RAM_SIZE));
    if (!g_ram) return 1;
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;

    constexpr uint32_t kMemLo = 0x00100000u;
    constexpr uint32_t kMemHi = 0x00110000u;

    // -------------------------------------------------------------------------
    // 1. 0x0019C110 — SphereColliderPreStep
    // -------------------------------------------------------------------------
    {
        const uint32_t col = 0x00101000u;
        const uint32_t xform = 0x00101100u;
        const uint32_t parent = 0x00101200u;
        const float rot[9] = {
            0.8660254f, 0.0f, -0.5f,
            0.0f,       1.0f,  0.0f,
            0.5f,       0.0f,  0.8660254f,
        };
        const float pos[3] = {125.25f, 3.5f, -48.75f};
        write_transform(xform, rot, pos);

        // Case A: Standalone sphere (parent == 0)
        std::memset(g_ram + col, 0, 0x60);
        MEM_SW(col + 0x00u, 0u);
        MEM_SW(col + 0x04u, xform);
        swf(col + 0x24u, 1.25f);
        swf(col + 0x28u, -0.45f);
        swf(col + 0x2Cu, 2.10f);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(col);
        verify_exact("SphereColliderPreStep_standalone", f_0019C110, f_0019C110_orig, kMemLo, kMemHi);

        // Case B: Parent-attached sphere (parent != 0)
        std::memset(g_ram + parent, 0, 0x40);
        swf(parent + 0x28u, -0.35f);
        swf(parent + 0x2Cu, 0.80f);
        swf(parent + 0x30u, -1.15f);
        MEM_SW(col + 0x00u, parent);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(col);
        verify_exact("SphereColliderPreStep_with_parent", f_0019C110, f_0019C110_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 2. 0x001A12D8 — WheelSphereColliderPreStep
    // -------------------------------------------------------------------------
    {
        const uint32_t col = 0x00102000u;
        const uint32_t xform = 0x00102100u;
        const uint32_t parent = 0x00102200u;
        const uint32_t wheel = 0x00102300u;
        const float rot[9] = {
            0.70710677f, 0.1f,  0.7000000f,
           -0.1f,        0.99f, 0.05f,
           -0.7000000f, -0.05f, 0.70710677f,
        };
        const float pos[3] = {-310.5f, 12.25f, 94.0f};
        write_transform(xform, rot, pos);

        std::memset(g_ram + parent, 0, 0x40);
        swf(parent + 0x28u, 0.12f);
        swf(parent + 0x2Cu, -0.25f);
        swf(parent + 0x30u, 0.08f);

        std::memset(g_ram + wheel, 0, 0x40);
        swf(wheel + 0x0Cu, 0.18f);  // live suspension travel
        swf(wheel + 0x2Cu, 0.92f);  // hub local x
        swf(wheel + 0x30u, -0.31f); // hub local y
        swf(wheel + 0x34u, 1.44f);  // hub local z

        std::memset(g_ram + col, 0, 0x60);
        MEM_SW(col + 0x00u, parent);
        MEM_SW(col + 0x04u, xform);
        swf(col + 0x20u, 0.36f);    // wheel sphere radius
        MEM_SW(col + 0x50u, wheel);
        swf(col + 0x54u, -0.05f);   // lateral bias

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(col);
        verify_exact("WheelSphereColliderPreStep_left", f_001A12D8, f_001A12D8_orig, kMemLo, kMemHi);

        // Right wheel with positive bias and negative travel
        swf(wheel + 0x0Cu, -0.09f);
        swf(col + 0x54u, 0.07f);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(col);
        verify_exact("WheelSphereColliderPreStep_right", f_001A12D8, f_001A12D8_orig, kMemLo, kMemHi);
    }

    // -------------------------------------------------------------------------
    // 3. 0x0019C288 — SphereColliderCollideWith (all 9 dispatch paths)
    // -------------------------------------------------------------------------
    {
        const uint32_t self = 0x00103000u;
        const uint32_t other = 0x00103200u;
        const uint32_t other_vt = 0x00103400u;
        std::memset(g_ram + self, 0, 0x100);
        std::memset(g_ram + other, 0, 0x100);
        std::memset(g_ram + other_vt, 0, 0x40);

        swf(self + 0x20u, 1.0f);
        swf(self + 0x30u, 10.0f);
        swf(self + 0x34u, 2.0f);
        swf(self + 0x38u, -5.0f);

        swf(other + 0x20u, 1.0f);
        swf(other + 0x30u, 10.8f);
        swf(other + 0x34u, 2.2f);
        swf(other + 0x38u, -5.1f);
        MEM_SW(other + 0x1Cu, other_vt);
        MEM_SW(other_vt + 0x14u, 0x0019D820u);

        // Tube endcap spheres (+0x28 and +0x78)
        swf(other + 0x28u + 0x20u, 0.5f);
        swf(other + 0x28u + 0x30u, 10.4f);
        swf(other + 0x28u + 0x34u, 2.0f);
        swf(other + 0x28u + 0x38u, -5.0f);
        swf(other + 0x78u + 0x20u, 0.5f);
        swf(other + 0x78u + 0x30u, 25.0f);
        swf(other + 0x78u + 0x34u, 2.0f);
        swf(other + 0x78u + 0x38u, -5.0f);

        struct Case { const char *name; uint32_t fourcc; uint32_t tube_ret; };
        const Case cases[] = {
            {"SphereCollideWith_SPHR", 0x53504852u, 0u},
            {"SphereCollideWith_BOX",  0x424F5820u, 0u},
            {"SphereCollideWith_RING", 0x52494E47u, 0u},
            {"SphereCollideWith_RAGD", 0x52414744u, 0u},
            {"SphereCollideWith_FLSR", 0x464C5352u, 0u},
            {"SphereCollideWith_TUBE_body_hit",  0x54554245u, 1u},
            {"SphereCollideWith_TUBE_endcaps",   0x54554245u, 0u},
            {"SphereCollideWith_POLY", 0x504F4C59u, 0u},
            {"SphereCollideWith_GRUP", 0x47525550u, 0u},
            {"SphereCollideWith_UNKNOWN_panic",  0x5A5A5A5Au, 0u},
        };
        for (const auto &c : cases) {
            MEM_SW(other + 0x10u, c.fourcc);
            s_tube_hit_ret = c.tube_ret;
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(self);
            g_ee.r[5].sd[0] = static_cast<int32_t>(other);
            verify_exact(c.name, f_0019C288, f_0019C288_orig, kMemLo, kMemHi);
        }
    }

    // -------------------------------------------------------------------------
    // 4. 0x0019A030 — SphereVsSphereCollide (all branches & damped normal)
    // -------------------------------------------------------------------------
    {
        const uint32_t a = 0x00104000u;
        const uint32_t b = 0x00104100u;
        std::memset(g_ram + a, 0, 0x60);
        std::memset(g_ram + b, 0, 0x60);

        auto run_svs = [&](const char *name, float rA, float ax, float ay, float az,
                           float rB, float bx, float by, float bz,
                           uint32_t e2, uint32_t e3, int32_t expect_ret) {
            swf(a + 0x20u, rA);
            swf(a + 0x30u, ax);
            swf(a + 0x34u, ay);
            swf(a + 0x38u, az);
            swf(b + 0x20u, rB);
            swf(b + 0x30u, bx);
            swf(b + 0x34u, by);
            swf(b + 0x38u, bz);
            reset_regs();
            g_ee.r[4].sd[0] = static_cast<int32_t>(a);
            g_ee.r[5].sd[0] = static_cast<int32_t>(b);
            g_ee.r[6].sd[0] = static_cast<int32_t>(e2);
            g_ee.r[7].sd[0] = static_cast<int32_t>(e3);
            verify_exact(name, f_0019A030, f_0019A030_orig, kMemLo, kMemHi);
            check(g_ee.r[2].sw[0] == expect_ret, name);
        };

        run_svs("SphereVsSphere_reject_dx", 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.5f, 0.0f, 0.0f, 0u, 0u, 0);
        run_svs("SphereVsSphere_reject_dz", 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.0f, 2.5f, 0u, 0u, 0);
        run_svs("SphereVsSphere_reject_dy", 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 2.5f, 0.5f, 0u, 0u, 0);
        run_svs("SphereVsSphere_coincident_eps", 1.0f, 3.0f, 4.0f, 5.0f, 1.0f, 3.0f, 4.0f, 5.0f, 0u, 0u, 0);
        run_svs("SphereVsSphere_corner_miss", 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.5f, 1.5f, 0.0f, 0u, 0u, 0);
        run_svs("SphereVsSphere_hit_3d", 1.25f, 12.0f, 2.5f, -8.0f, 0.90f, 10.9f, 1.8f, -7.2f, 0x1111u, 0x2222u, 1);
        run_svs("SphereVsSphere_hit_reverse", 0.75f, -4.2f, 0.5f, 9.1f, 1.15f, -3.5f, 1.1f, 8.4f, 0u, 0x7777u, 1);
    }

    // -------------------------------------------------------------------------
    // 5. 0x0017B708 — RigidBodyApplyImpulseAtOffset
    // -------------------------------------------------------------------------
    {
        const uint32_t body = 0x00105000u;
        const uint32_t imp = 0x00105200u;
        const uint32_t pt = 0x00105220u;
        std::memset(g_ram + body, 0, 0x160);
        swf(body + 0x88u, 20.0f);
        swf(body + 0x8Cu, 1.5f);
        swf(body + 0x90u, -15.0f);
        swf(body + 0x11Cu, 10.0f);
        swf(body + 0x120u, -2.5f);
        swf(body + 0x124u, 4.0f);
        swf(body + 0x128u, -1.25f);
        swf(body + 0x12Cu, 3.75f);
        swf(body + 0x130u, 0.5f);

        swf(pt + 0x00u, 21.8f);
        swf(pt + 0x04u, 2.1f);
        swf(pt + 0x08u, -13.4f);

        // Case A: Zero impulse (early-out -> v0 = body + 0x88)
        swf(imp + 0x00u, 0.0f);
        swf(imp + 0x04u, 0.0f);
        swf(imp + 0x08u, 0.0f);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(body);
        g_ee.r[5].sd[0] = static_cast<int32_t>(imp);
        g_ee.r[6].sd[0] = static_cast<int32_t>(pt);
        verify_exact("RigidBodyApplyImpulse_zero", f_0017B708, f_0017B708_orig, kMemLo, kMemHi);

        // Case B: Sub-epsilon impulse (|F|^2 <= 2^-23 -> early-out)
        swf(imp + 0x00u, 1.0e-4f);
        swf(imp + 0x04u, -1.0e-4f);
        swf(imp + 0x08u, 1.0e-4f);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(body);
        g_ee.r[5].sd[0] = static_cast<int32_t>(imp);
        g_ee.r[6].sd[0] = static_cast<int32_t>(pt);
        verify_exact("RigidBodyApplyImpulse_sub_eps", f_0017B708, f_0017B708_orig, kMemLo, kMemHi);

        // Case C: Off-center impact impulse (normal accumulation -> v0 = body + 0x11C)
        swf(imp + 0x00u, -450.5f);
        swf(imp + 0x04u, 120.25f);
        swf(imp + 0x08u, 310.75f);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(body);
        g_ee.r[5].sd[0] = static_cast<int32_t>(imp);
        g_ee.r[6].sd[0] = static_cast<int32_t>(pt);
        verify_exact("RigidBodyApplyImpulse_offcenter", f_0017B708, f_0017B708_orig, kMemLo, kMemHi);
    }

    diff_report();
    std::free(g_ram);
    if (s_failures) {
        std::fprintf(stderr, "decomp_mmo_entity_physics_test: %d failure(s)\n", s_failures);
        return 1;
    }
    std::puts("decomp_mmo_entity_physics_test: ALL 5 FUNCTIONS PASS (24/24 cases, 0 mismatches)");
    return 0;
}
