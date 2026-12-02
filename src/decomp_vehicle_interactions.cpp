// decomp_vehicle_interactions.cpp - Behaviorally exact, portable C++
// decompilation of 8 SLUS_209.10 vehicle interaction, dent/panel commit,
// damage snapshot, smoke update, and contest credit/impairment functions:
//
//   0x00189D08  CarSyncFromRigidBody          (94 instructions, 7 callees + vtable+0x34)
//   0x0018C148  CarCommitVisualDentsAndPanels (347 instructions, 3 callees)
//   0x0018C6B8  CarDentBone                   (248 instructions, recursive spring spread)
//   0x0018D878  CarApplyDamageSnapshot        (111 instructions, 0 callees)
//   0x0018DA38  CarCaptureDamageSnapshot      (112 instructions, 0 callees)
//   0x001DA468  ContestNotifyCarImpaired      (14 instructions, contest vtable+0x60)
//   0x00202DA8  ContestAwardDamageCredit      (130 instructions, 1 callee + vtable+0x3C)
//   0x002E8D20  EngineSmokeUpdate             (272 instructions, 1 callee + emitter vtable+0x18)
//
// Every replacement mirrors exact PS2 EE FPU ops (fadd_ps2, fsub_ps2, fmul_ps2,
// fdiv_ps2, fsqrt_ps2, fmin_ps2, fmax_ps2, fcvtw_ps2, fcmp_lt, fcmp_le), guest
// call order, return addresses ($ra), stack frames, and $v0 exit values so
// EOD_DIFF proves 0 mismatches against the recompiled originals.
#include "decomp_vehicle_interactions.h"

#include "core/diff_harness.h"
#include "core/memory.h"
#include "ee.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_00189D08_orig(void);
void f_0018C148_orig(void);
void f_0018C6B8_orig(void);
void f_0018D878_orig(void);
void f_0018DA38_orig(void);
void f_001DA468_orig(void);
void f_00202DA8_orig(void);
void f_002E8D20_orig(void);

// ---- Guest callees (invoked via public symbols so hooks/traces/nested diffs apply) ----
// CarSyncFromRigidBody (0x00189D08):
void f_001E0648(void);  // ResetPendingCollisionFlag(car_idx, 0)
void f_0017AF80(void);  // SceneObjectSetPose(car, rb)
void f_002122D0(void);  // TrackSectorUpdateXZ(f12=x, f13=z)
void f_0018AA50(void);  // CarSetGear(car, gear)
void f_001DE0D0(void);  // PhysicsBodySyncTelemetry(car_idx, rb, f12=fwd_speed)
void f_001BB968(void);  // AudioSyncEngineRpmOrContact(car_idx, 0, rb_flags)
void f_00177348(void);  // SpawnParticleOrNotify(type=9, buf_ptr, size=4)

// CarCommitVisualDentsAndPanels (0x0018C148):
void f_00218330(void);  // VisualPanelBuildMatrix(dst, vis_car, mat_ptr)
void f_0039BB28(void);  // cosf($f12)
void f_0039BD68(void);  // sinf($f12)

// CarDentBone (0x0018C6B8):
// Calls f_0018C6B8 recursively up to depth < 3.

// ContestAwardDamageCredit (0x00202DA8):
void f_001BBED0(void);  // ContestantGetBySlot(slot)

// EngineSmokeUpdate (0x002E8D20):
void f_002E8768(void);  // SmokeGetCarVisualState(car_idx)
}

namespace {

// ---- Guest register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline int32_t reg_s32(int r) { return static_cast<int32_t>(g_ee.r[r].uw[0]); }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline int16_t lh(uint32_t a) { return static_cast<int16_t>(MEM_LH(a)); }
inline int8_t lb(uint32_t a) { return static_cast<int8_t>(MEM_LB(a)); }
inline uint8_t lbu(uint32_t a) { return static_cast<uint8_t>(MEM_LB(a)); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }
inline void sh(uint32_t a, uint16_t v) { MEM_SH(a, v); }
inline void sb(uint32_t a, uint8_t v) { MEM_SB(a, v); }

inline float bf(uint32_t u) {
    FReg f;
    f.u = u;
    return f.f;
}
inline uint32_t fb(float v) {
    FReg f;
    f.f = v;
    return f.u;
}
inline float lf(uint32_t a) { return bf(MEM_LW(a)); }
inline void sf(uint32_t a, float v) { MEM_SW(a, fb(v)); }
inline float fneg_ps2(float v) { return bf(fb(v) ^ 0x80000000u); }

inline float madd3(float a0, float b0, float a1, float b1, float a2, float b2) {
    return fadd_ps2(fadd_ps2(fmul_ps2(a0, b0), fmul_ps2(a1, b1)), fmul_ps2(a2, b2));
}

inline void copy3(uint32_t dst, uint32_t src) {
    const uint32_t x = lwu(src + 0u);
    const uint32_t y = lwu(src + 4u);
    const uint32_t z = lwu(src + 8u);
    sw(dst + 0u, x);
    sw(dst + 4u, y);
    sw(dst + 8u, z);
}

inline void call(void (*fn)(void), uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    fn();
}
inline void call_at(uint32_t fn, uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    ee_call(fn);
}

struct Frame {
    uint32_t caller_sp;
    uint64_t ra;
    uint32_t sp;
    explicit Frame(uint32_t size) : caller_sp(reg(29)), ra(reg64(31)), sp(caller_sp - size) {
        set(29, static_cast<int32_t>(sp));
    }
    ~Frame() {
        set(29, static_cast<int32_t>(caller_sp));
        set64(31, ra);
    }
};

// ---- Verified Guest Struct Offsets & Constants ----
constexpr uint32_t kPanelTableAddr          = 0x0044AE68u;
constexpr uint32_t kDamageCreditTablePtr    = 0x00495118u;
constexpr uint32_t kActiveContestPtrAddr    = 0x003CF194u;
constexpr uint32_t kSmokeGlobalUnknown16    = 0x00406408u;
constexpr uint32_t kParticipantTableAddr    = 0x00447458u;
constexpr uint32_t kParticipantCountAddr    = 0x0048522Cu;
constexpr uint32_t kWorldEntitiesCountAddr  = 0x003CE548u;
constexpr uint32_t kWorldEntitiesTableAddr  = 0x003CE4F8u;
constexpr uint32_t kBodyCountAddr           = 0x00494D28u;
constexpr uint32_t kTuningArrayPtrAddr      = 0x00494D38u;

constexpr uint32_t kCarChildCountOff        = 0x0020u;
constexpr uint32_t kCarChildArrayOff        = 0x0010u;
constexpr uint32_t kCarFwdAxisOff           = 0x007Cu;
constexpr uint32_t kCarSurfFlags16Off       = 0x0094u;
constexpr uint32_t kCarVelOff               = 0x0104u;
constexpr uint32_t kCarAngVelZeroOff        = 0x0110u;
constexpr uint32_t kCarIndexOff             = 0x01DCu;
constexpr uint32_t kCarDamageModelOff       = 0x025Cu;
constexpr uint32_t kCarSavedVelOff          = 0x0294u;
constexpr uint32_t kCarBoneCountOff         = 0x04B4u;
constexpr uint32_t kCarDentRawOff           = 0x04B8u;
constexpr uint32_t kCarDentSmoothOff        = 0x0C50u;
constexpr uint32_t kCarPanelsOff            = 0x13E8u;
constexpr uint32_t kCarForwardSpeedOff      = 0x1B5Cu;
constexpr uint32_t kCarResetFlagAOff        = 0x1BACu;
constexpr uint32_t kCarResetFlagBOff        = 0x1BB0u;
constexpr uint32_t kCarWreckStateOff        = 0x1BE8u;
constexpr uint32_t kCarDamageOff            = 0x1BECu;
constexpr uint32_t kCarDamageCopyOff        = 0x1BF0u;
constexpr uint32_t kCarDamageFlashOff       = 0x1BF4u;
constexpr uint32_t kCarSyncClearAOff        = 0x1BFCu;
constexpr uint32_t kCarSyncResetBOff        = 0x1C00u;

constexpr uint32_t kBitsFloatOne            = 0x3F800000u;
constexpr uint32_t kBitsFloatHalf           = 0x3F000000u;
constexpr uint32_t kBitsDentGain            = 0x36E5FAD5u;  // 6.8539325e-6f
constexpr uint32_t kBitsLinkMinDist         = 0x3C23D70Au;  // 0.01f
constexpr uint32_t kBitsDecayOld            = 0x3F4CCCCDu;  // 0.8f
constexpr uint32_t kBitsDecayNew            = 0x3E4CCCCCu;  // 0.2f
constexpr uint32_t kBitsDentRange           = 0x3F820C4Au;  // 1.016f
constexpr uint32_t kBitsDentMin             = 0xBF020C4Au;  // -0.508f
constexpr uint32_t kBits255                 = 0x437F0000u;  // 255.0f

// ============================================================================
// 1. 0x00189D08 — CarSyncFromRigidBody(car, rb)
// ============================================================================
void car_sync_from_rigid_body_impl(void) {
    const uint32_t car = reg(4);
    const uint32_t rb = reg(5);
    Frame frame(0x50u);
    const uint32_t sp = frame.sp;

    if (lw(car + kCarSyncResetBOff) != 0) {
        sw(car + kCarSyncResetBOff, 0u);
        set(4, lw(car + kCarIndexOff));
        set(5, 0);
        call(f_001E0648, 0x00189D3Cu);
    }

    sw(car + kCarSyncClearAOff, 0u);
    set(4, static_cast<int32_t>(car));
    set(5, static_cast<int32_t>(rb));
    call(f_0017AF80, 0x00189D50u);  // SceneObjectSetPose

    copy3(car + kCarSavedVelOff, rb + 0x30u);
    copy3(car + kCarVelOff, car + kCarSavedVelOff);

    sw(car + kCarAngVelZeroOff + 0u, 0u);
    sw(car + kCarAngVelZeroOff + 8u, 0u);
    sw(car + kCarAngVelZeroOff + 4u, 0u);

    const float vx = lf(car + kCarVelOff + 0u);
    const float vy = lf(car + kCarVelOff + 4u);
    const float vz = lf(car + kCarVelOff + 8u);
    const float fx = lf(car + kCarFwdAxisOff + 0u);
    const float fy = lf(car + kCarFwdAxisOff + 4u);
    const float fz = lf(car + kCarFwdAxisOff + 8u);
    const float fwd_speed = madd3(vx, fx, vy, fy, vz, fz);

    sh(car + kCarSurfFlags16Off, static_cast<uint16_t>(lh(rb + 0x40u)));
    sf(car + kCarForwardSpeedOff, fwd_speed);

    set(4, static_cast<int32_t>(car + kCarSurfFlags16Off));
    g_ee.fpr[12].u = lwu(rb + 0x24u);
    g_ee.fpr[13].u = lwu(rb + 0x2Cu);
    call(f_002122D0, 0x00189DD8u);

    sw(car + kCarResetFlagAOff, 0u);
    sw(car + kCarResetFlagBOff, 0u);
    set(4, static_cast<int32_t>(car));
    set(5, 0);
    call(f_0018AA50, 0x00189DECu);  // CarSetGear

    set(4, lw(car + kCarIndexOff));
    set(5, static_cast<int32_t>(rb));
    g_ee.fpr[12].u = lwu(car + kCarForwardSpeedOff);
    call(f_001DE0D0, 0x00189DFCu);

    set(4, lw(car + kCarIndexOff));
    set(5, 0);
    set(6, lw(rb + 0x3Cu));
    call(f_001BB968, 0x00189E0Cu);

    int32_t child_count = lw(car + kCarChildCountOff);
    uint32_t child_ptr = car + kCarChildArrayOff;
    for (int32_t idx = 0; idx < child_count; ++idx) {
        const uint32_t child = (idx >= 0 && idx < child_count) ? lwu(child_ptr) : 0u;
        const uint32_t vt = lwu(child + 0x1Cu);
        const uint32_t fn = lwu(vt + 0x34u);
        set(4, static_cast<int32_t>(child));
        child_ptr += 4u;
        call_at(fn, 0x00189E40u);
        child_count = lw(car + kCarChildCountOff);
    }

    sw(sp, lwu(car + kCarIndexOff));
    set(4, 9);
    set(5, static_cast<int32_t>(sp));
    set(6, 4);
    call(f_00177348, 0x00189E68u);
}

// ============================================================================
// 2. 0x0018C148 — CarCommitVisualDentsAndPanels(car, vis_car)
// ============================================================================
void car_commit_visual_dents_and_panels_impl(void) {
    const uint32_t car = reg(4);
    const uint32_t vis_car = reg(5);
    Frame frame(0x140u);
    const uint32_t sp = frame.sp;

    const int32_t bone_count = lw(car + kCarBoneCountOff);
    const float kDecayOld = bf(kBitsDecayOld);
    const float kDecayNew = bf(kBitsDecayNew);
    for (int32_t i = 0; i < bone_count; ++i) {
        const uint32_t off = static_cast<uint32_t>(i) * 12u;
        const uint32_t smooth = car + kCarDentSmoothOff + off;
        const uint32_t raw = car + kCarDentRawOff + off;
        const uint32_t vis_dent = vis_car + 0x290u + off;

        sf(smooth + 0u, fmul_ps2(lf(smooth + 0u), kDecayOld));
        sf(smooth + 4u, fmul_ps2(lf(smooth + 4u), kDecayOld));
        sf(smooth + 8u, fmul_ps2(lf(smooth + 8u), kDecayOld));

        sf(smooth + 0u, fadd_ps2(lf(smooth + 0u), fmul_ps2(lf(raw + 0u), kDecayNew)));
        sf(smooth + 4u, fadd_ps2(lf(smooth + 4u), fmul_ps2(lf(raw + 4u), kDecayNew)));
        sf(smooth + 8u, fadd_ps2(lf(smooth + 8u), fmul_ps2(lf(raw + 8u), kDecayNew)));

        // Retail packs raw low-byte shade via `lbu` before ORing into smooth.z.
        const uint32_t z_bits = (lwu(smooth + 8u) & 0xFFFFFF00u) | static_cast<uint32_t>(lbu(raw + 8u));
        sw(smooth + 8u, z_bits);
        copy3(vis_dent, smooth);
    }

    sw(vis_car + 0xA28u, 0u);
    const float kOne = bf(kBitsFloatOne);
    int32_t loose_count = 0;

    for (uint32_t p = 0u; p < 8u; ++p) {
        const uint32_t panel_tbl = kPanelTableAddr + p * 0x40u;
        const uint32_t panel = car + kCarPanelsOff + p * 0x18u;
        const uint32_t node = lwu(panel + 0u);
        if (node == 0u) continue;

        const uint32_t state = lwu(panel + 0x14u);
        if (state == 0u || state == 1u) continue;

        if (state == 3u) {
            const uint32_t bit = lwu(panel_tbl + 8u) & 31u;
            sw(vis_car + 0x25Cu, lwu(vis_car + 0x25Cu) & ~(1u << bit));
            continue;
        }
        if (state != 2u) continue;

        const int32_t next_loose = loose_count + 1;
        sw(vis_car + 0xA28u, static_cast<uint32_t>(next_loose));
        const uint32_t dst = vis_car + 0xA2Cu + static_cast<uint32_t>(loose_count) * 0x34u;

        const float strain_a = lf(panel + 0x0Cu);
        const float ang_x = fmul_ps2(lf(panel_tbl + 0x10u), strain_a);
        const float ang_y = fmul_ps2(lf(panel_tbl + 0x0Cu), strain_a);
        const float ang_z = fmul_ps2(lf(panel_tbl + 0x14u), strain_a);

        const uint32_t bone_dent = car + kCarDentSmoothOff + lwu(panel + 8u) * 12u;
        sf(sp + 0x24u, fadd_ps2(lf(node + 0x24u), lf(bone_dent + 0u)));
        sf(sp + 0x28u, fadd_ps2(lf(node + 0x28u), lf(bone_dent + 4u)));
        sf(sp + 0x2Cu, fadd_ps2(lf(node + 0x2Cu), lf(bone_dent + 8u)));

        // Stage Euler scratch slots identically to 0x0018C3AC..0x0018C3E4
        sf(sp + 0x34u, ang_x);
        sf(sp + 0x30u, ang_y);
        sf(sp + 0x38u, ang_z);

        g_ee.fpr[12].f = ang_x;
        call(f_0039BB28, 0x0018C3E8u);
        const float c0 = g_ee.fpr[0].f;
        g_ee.fpr[12].f = ang_x;
        call(f_0039BD68, 0x0018C3F4u);
        const float s0 = g_ee.fpr[0].f;

        sf(sp + 0x00u, c0);
        sf(sp + 0x04u, 0.0f);
        sf(sp + 0x08u, fneg_ps2(s0));
        sf(sp + 0x0Cu, 0.0f);
        sf(sp + 0x10u, kOne);
        sf(sp + 0x14u, 0.0f);
        sf(sp + 0x18u, s0);
        sf(sp + 0x1Cu, 0.0f);
        sf(sp + 0x20u, c0);

        g_ee.fpr[12].f = ang_y;
        call(f_0039BB28, 0x0018C424u);
        const float c1 = g_ee.fpr[0].f;
        g_ee.fpr[12].f = ang_y;
        call(f_0039BD68, 0x0018C430u);
        const float s1 = g_ee.fpr[0].f;

        sf(sp + 0x40u, kOne);
        sf(sp + 0x44u, 0.0f);
        sf(sp + 0x48u, 0.0f);
        sf(sp + 0x4Cu, 0.0f);
        sf(sp + 0x50u, c1);
        sf(sp + 0x54u, s1);
        sf(sp + 0x58u, 0.0f);
        sf(sp + 0x5Cu, fneg_ps2(s1));
        sf(sp + 0x60u, c1);

        {
            const float a00 = lf(sp + 0x00u), a01 = lf(sp + 0x04u), a02 = lf(sp + 0x08u);
            const float a10 = lf(sp + 0x0Cu), a11 = lf(sp + 0x10u), a12 = lf(sp + 0x14u);
            const float a20 = lf(sp + 0x18u), a21 = lf(sp + 0x1Cu), a22 = lf(sp + 0x20u);
            const float b00 = kOne, b01 = lf(sp + 0x44u), b02 = lf(sp + 0x48u);
            const float b10 = lf(sp + 0x4Cu), b11 = lf(sp + 0x50u), b12 = lf(sp + 0x54u);
            const float b20 = lf(sp + 0x58u), b21 = lf(sp + 0x5Cu), b22 = lf(sp + 0x60u);

            const float r00 = madd3(a00, b00, a10, b01, a20, b02);
            const float r20 = madd3(a00, b20, a10, b21, a20, b22);
            const float r10 = madd3(a00, b10, a10, b11, a20, b12);
            const float r01 = madd3(a01, b00, a11, b01, a21, b02);
            const float r21 = madd3(a01, b20, a11, b21, a21, b22);
            const float r11 = madd3(a01, b10, a11, b11, a21, b12);
            const float r02 = madd3(a02, b00, a12, b01, a22, b02);
            const float r12 = madd3(a02, b10, a12, b11, a22, b12);
            const float r22 = madd3(a02, b20, a12, b21, a22, b22);

            sf(sp + 0x00u, r00);
            sf(sp + 0x0Cu, r10);
            sf(sp + 0x18u, r20);
            sf(sp + 0x04u, r01);
            sf(sp + 0x10u, r11);
            sf(sp + 0x1Cu, r21);
            sf(sp + 0x08u, r02);
            sf(sp + 0x14u, r12);
            sf(sp + 0x20u, r22);
        }

        g_ee.fpr[12].f = ang_z;
        call(f_0039BB28, 0x0018C538u);
        const float c2 = g_ee.fpr[0].f;
        g_ee.fpr[12].f = ang_z;
        call(f_0039BD68, 0x0018C544u);
        const float s2 = g_ee.fpr[0].f;

        sf(sp + 0x40u, c2);
        sf(sp + 0x44u, s2);
        sf(sp + 0x48u, 0.0f);
        sf(sp + 0x4Cu, fneg_ps2(s2));
        sf(sp + 0x50u, c2);
        sf(sp + 0x54u, 0.0f);
        sf(sp + 0x58u, 0.0f);
        sf(sp + 0x5Cu, 0.0f);
        sf(sp + 0x60u, kOne);

        {
            const float a00 = lf(sp + 0x00u), a01 = lf(sp + 0x04u), a02 = lf(sp + 0x08u);
            const float a10 = lf(sp + 0x0Cu), a11 = lf(sp + 0x10u), a12 = lf(sp + 0x14u);
            const float a20 = lf(sp + 0x18u), a21 = lf(sp + 0x1Cu), a22 = lf(sp + 0x20u);
            const float b00 = lf(sp + 0x40u), b01 = lf(sp + 0x44u), b02 = lf(sp + 0x48u);
            const float b10 = lf(sp + 0x4Cu), b11 = lf(sp + 0x50u), b12 = lf(sp + 0x54u);
            const float b20 = lf(sp + 0x58u), b21 = lf(sp + 0x5Cu), b22 = kOne;

            const float r00 = madd3(a00, b00, a10, b01, a20, b02);
            const float r20 = madd3(a00, b20, a10, b21, a20, b22);
            const float r10 = madd3(a00, b10, a10, b11, a20, b12);
            const float r01 = madd3(a01, b00, a11, b01, a21, b02);
            const float r21 = madd3(a01, b20, a11, b21, a21, b22);
            const float r11 = madd3(a01, b10, a11, b11, a21, b12);
            const float r02 = madd3(a02, b00, a12, b01, a22, b02);
            const float r12 = madd3(a02, b10, a12, b11, a22, b12);
            const float r22 = madd3(a02, b20, a12, b21, a22, b22);

            sf(sp + 0x00u, r00);
            sf(sp + 0x0Cu, r10);
            sf(sp + 0x18u, r20);
            sf(sp + 0x04u, r01);
            sf(sp + 0x10u, r11);
            sf(sp + 0x1Cu, r21);
            sf(sp + 0x08u, r02);
            sf(sp + 0x14u, r12);
            sf(sp + 0x20u, r22);
        }

        set(4, static_cast<int32_t>(dst));
        set(5, static_cast<int32_t>(vis_car));
        set(6, static_cast<int32_t>(sp));
        call(f_00218330, 0x0018C650u);

        const uint32_t bit = lwu(panel_tbl + 8u) & 31u;
        sw(dst + 0x30u, 1u << bit);
        loose_count = lw(vis_car + 0xA28u);
    }
    set(2, 0);
}

// ============================================================================
// 3. 0x0018C6B8 — CarDentBone(car, bone_idx, impulse_ptr, parent_bone, depth)
// ============================================================================
void car_dent_bone_impl(void) {
    const uint32_t car = reg(4);
    const int32_t bone_idx = reg_s32(5);
    const uint32_t impulse_ptr = reg(6);
    const int32_t parent_bone = reg_s32(7);
    const int32_t depth = reg_s32(8);
    Frame frame(0xF0u);
    const uint32_t sp = frame.sp;

    const float kDentGain = bf(kBitsDentGain);
    const uint32_t model = lwu(car + kCarDamageModelOff);
    const uint32_t bone = model + 0x20u + static_cast<uint32_t>(bone_idx) * 0x34u;
    const uint32_t dent_slot = lwu(bone + 0x00u);
    const float scale = fmul_ps2(lf(bone + 0x2Cu), kDentGain);

    const float ix_in = lf(impulse_ptr + 0u);
    const float iy_in = lf(impulse_ptr + 4u);
    const float iz_in = lf(impulse_ptr + 8u);

    const float dx = fmul_ps2(ix_in, scale);
    const float dy = fmin_ps2(0.0f, fmul_ps2(iy_in, scale));
    const float dz = fmul_ps2(iz_in, scale);

    const uint32_t dent = car + kCarDentRawOff + dent_slot * 12u;
    float ox = fadd_ps2(lf(dent + 0u), dx);
    float oy = fadd_ps2(lf(dent + 4u), dy);
    float oz = fadd_ps2(lf(dent + 8u), dz);

    sf(sp + 0u, dx);
    sf(sp + 4u, dy);
    sf(sp + 8u, dz);
    sf(dent + 0u, ox);
    sf(dent + 4u, oy);
    sf(dent + 8u, oz);

    ox = fadd_ps2(ox, dx);
    oy = fadd_ps2(oy, dy);
    oz = fadd_ps2(oz, dz);

    ox = fmax_ps2(lf(bone + 0x04u), fmin_ps2(ox, lf(bone + 0x10u)));
    sf(dent + 0u, ox);
    oy = fmax_ps2(lf(bone + 0x08u), fmin_ps2(oy, lf(bone + 0x14u)));
    sf(dent + 4u, oy);
    oz = fmax_ps2(lf(bone + 0x0Cu), fmin_ps2(oz, lf(bone + 0x18u)));
    sf(dent + 8u, oz);

    if (depth >= 3) {
        set(2, static_cast<int32_t>(dent));
        return;
    }

    const float imp_x = lf(impulse_ptr + 0u);
    const float imp_y = lf(impulse_ptr + 4u);
    const float imp_z = lf(impulse_ptr + 8u);
    const float imp_len = fsqrt_ps2(madd3(imp_x, imp_x, imp_y, imp_y, imp_z, imp_z));

    const uint32_t dent_by_idx = car + kCarDentRawOff + static_cast<uint32_t>(bone_idx) * 12u;
    const float bx = fadd_ps2(lf(bone + 0x1Cu), lf(dent_by_idx + 0u));
    const float by = fadd_ps2(lf(bone + 0x20u), lf(dent_by_idx + 4u));
    const float bz = fadd_ps2(lf(bone + 0x24u), lf(dent_by_idx + 8u));
    sf(sp + 16u, bx);
    sf(sp + 20u, by);
    sf(sp + 24u, bz);

    const float kOne = bf(kBitsFloatOne);
    const float kMinDist = bf(kBitsLinkMinDist);
    uint32_t cur_model = model;
    int32_t link_count = lw(cur_model + 0x210Cu);
    if (link_count <= 0) {
        set(2, static_cast<int32_t>(dent_by_idx));
        return;
    }
    for (int32_t li = 0; li < link_count; ++li) {
        const uint32_t link = lwu(cur_model + 0x2108u) + static_cast<uint32_t>(li) * 0x14u;
        const int32_t a = lw(link + 0u);
        const int32_t b = lw(link + 4u);

        int32_t other = -1;
        if (a == bone_idx && b != parent_bone) {
            other = b;
        } else if (b == bone_idx && a != parent_bone) {
            other = a;
        } else {
            link_count = lw(cur_model + 0x210Cu);
            continue;
        }

        const uint32_t other_dent = car + kCarDentRawOff + static_cast<uint32_t>(other) * 12u;
        const uint32_t other_bone = cur_model + 0x20u + static_cast<uint32_t>(other) * 0x34u;

        const float tx = fadd_ps2(lf(other_bone + 0x1Cu), lf(other_dent + 0u));
        const float ty = fadd_ps2(lf(other_bone + 0x20u), lf(other_dent + 4u));
        const float tz = fadd_ps2(lf(other_bone + 0x24u), lf(other_dent + 8u));
        sf(sp + 32u, tx);
        sf(sp + 36u, ty);
        sf(sp + 40u, tz);

        float vx = fsub_ps2(tx, bx);
        float vy = fsub_ps2(ty, by);
        float vz = fsub_ps2(tz, bz);
        const float dist = fsqrt_ps2(madd3(vx, vx, vy, vy, vz, vz));
        sf(sp + 48u, vx);
        sf(sp + 52u, vy);
        sf(sp + 56u, vz);

        if (fcmp_lt(kMinDist, dist)) {
            const float inv_d = fdiv_ps2(kOne, dist);
            const float sx = lf(impulse_ptr + 0u);
            const float sy = lf(impulse_ptr + 4u);
            const float sz = lf(impulse_ptr + 8u);

            vz = fmul_ps2(vz, inv_d);
            vx = fmul_ps2(vx, inv_d);
            vy = fmul_ps2(vy, inv_d);
            sf(sp + 56u, vz);
            sf(sp + 48u, vx);
            sf(sp + 52u, vy);

            const float dot1 = madd3(vx, sx, vy, sy, vz, sz);
            const float dot2 = madd3(sx, vx, sy, vy, sz, vz);
            const float neg_dot1 = fneg_ps2(dot1);

            float pz = fadd_ps2(sz, fmul_ps2(vz, neg_dot1));
            float px = fadd_ps2(sx, fmul_ps2(vx, neg_dot1));
            float py = fadd_ps2(sy, fmul_ps2(vy, neg_dot1));

            const float k_perp = lf(link + 0x0Cu);
            px = fmul_ps2(px, k_perp);
            py = fmul_ps2(py, k_perp);
            pz = fmul_ps2(pz, k_perp);

            const float k_par = lf(link + 0x08u);
            const float par_gain = fmul_ps2(dot2, k_par);
            px = fadd_ps2(px, fmul_ps2(vx, par_gain));
            py = fadd_ps2(py, fmul_ps2(vy, par_gain));
            pz = fadd_ps2(pz, fmul_ps2(vz, par_gain));

            // Up-vector bias (sp+0x50 = {0.0f, 1.0f, 0.0f}) scaled by |impulse| * link[4]
            sw(sp + 80u, 0u);
            sf(sp + 84u, kOne);
            sw(sp + 88u, 0u);
            const float up_gain = fmul_ps2(imp_len, lf(link + 0x10u));
            py = fadd_ps2(py, fmul_ps2(lf(sp + 84u), up_gain));
            px = fadd_ps2(px, fmul_ps2(lf(sp + 80u), up_gain));

            sf(sp + 64u, px);
            sf(sp + 68u, py);
            sf(sp + 72u, pz);
        } else {
            const float k_par = lf(link + 0x08u);
            sf(sp + 64u, fmul_ps2(lf(impulse_ptr + 0u), k_par));
            sf(sp + 68u, fmul_ps2(lf(impulse_ptr + 4u), k_par));
            sf(sp + 72u, fmul_ps2(lf(impulse_ptr + 8u), k_par));
        }

        set(4, static_cast<int32_t>(car));
        set(5, other);
        set(6, static_cast<int32_t>(sp + 64u));
        set(7, bone_idx);
        set(8, depth + 1);
        call(f_0018C6B8, 0x0018CA50u);

        cur_model = lwu(car + kCarDamageModelOff);
        link_count = lw(cur_model + 0x210Cu);
    }
    set(2, 0x14);
}

// ============================================================================
// 4. 0x0018D878 — CarApplyDamageSnapshot(car, snap)
// ============================================================================
void car_apply_damage_snapshot_impl(void) {
    const uint32_t car = reg(4);
    const uint32_t snap = reg(5);
    Frame frame(0x40u);
    (void)frame;

    const uint32_t dmg_bits = lwu(snap + 0x290u);
    const uint32_t wreck_state = lwu(snap + 0x298u);
    const uint32_t flash_bits = lwu(snap + 0x294u);

    sw(car + kCarDamageCopyOff, dmg_bits);
    sw(car + kCarDamageOff, dmg_bits);
    sw(car + kCarWreckStateOff, wreck_state);
    sw(car + kCarDamageFlashOff, flash_bits);

    const int32_t bone_count = lw(car + kCarBoneCountOff);
    const float k255 = bf(kBits255);
    const float kOne = bf(kBitsFloatOne);
    const float kRange = bf(kBitsDentRange);
    const float kMin = bf(kBitsDentMin);

    auto decode_axis = [&](uint8_t v) -> float {
        const float norm = fmax_ps2(0.0f, fmin_ps2(fdiv_ps2(static_cast<float>(v), k255), kOne));
        return fadd_ps2(fmul_ps2(norm, kRange), kMin);
    };

    for (int32_t i = 0; i < bone_count; ++i) {
        const uint32_t src = snap + static_cast<uint32_t>(i) * 4u;
        const uint32_t dst = car + kCarDentRawOff + static_cast<uint32_t>(i) * 12u;

        sf(dst + 0u, decode_axis(lbu(src + 0u)));
        sf(dst + 4u, decode_axis(lbu(src + 1u)));
        const uint32_t z_raw = fb(decode_axis(lbu(src + 2u)));
        const uint32_t z_packed = (z_raw & 0xFFFFFF00u) | static_cast<uint32_t>(lbu(src + 3u));
        sw(dst + 8u, z_packed);
    }

    for (uint32_t p = 0u; p < 8u; ++p) {
        sw(car + kCarPanelsOff + 0x14u + p * 0x18u, static_cast<uint32_t>(lbu(snap + 0x29Cu + p)));
    }
    set(2, static_cast<int32_t>(lbu(snap + 0x29Cu + 6u)));
}

// ============================================================================
// 5. 0x0018DA38 — CarCaptureDamageSnapshot(car, snap)
// ============================================================================
void car_capture_damage_snapshot_impl(void) {
    const uint32_t car = reg(4);
    const uint32_t snap = reg(5);
    Frame frame(0x30u);
    (void)frame;

    sw(snap + 0x290u, lwu(car + kCarDamageOff));
    sw(snap + 0x298u, lwu(car + kCarWreckStateOff));
    sw(snap + 0x294u, lwu(car + kCarDamageFlashOff));

    const int32_t bone_count = lw(car + kCarBoneCountOff);
    const float kMin = bf(kBitsDentMin);
    const float kRange = bf(kBitsDentRange);
    const float kOne = bf(kBitsFloatOne);
    const float k255 = bf(kBits255);
    const float kHalf = bf(kBitsFloatHalf);

    auto encode_axis = [&](float v) -> uint8_t {
        const float norm = fmax_ps2(0.0f, fmin_ps2(fdiv_ps2(fsub_ps2(v, kMin), kRange), kOne));
        const int32_t q = fcvtw_ps2(fadd_ps2(fmul_ps2(norm, k255), kHalf));
        return static_cast<uint8_t>(q);
    };

    for (int32_t i = 0; i < bone_count; ++i) {
        const uint32_t src = car + kCarDentRawOff + static_cast<uint32_t>(i) * 12u;
        const uint32_t dst = snap + static_cast<uint32_t>(i) * 4u;

        sb(dst + 0u, encode_axis(lf(src + 0u)));
        sb(dst + 1u, encode_axis(lf(src + 4u)));
        sb(dst + 2u, encode_axis(lf(src + 8u)));
        sb(dst + 3u, static_cast<uint8_t>(lwu(src + 8u)));
    }

    for (uint32_t p = 0u; p < 8u; ++p) {
        sb(snap + 0x29Cu + p, lbu(car + kCarPanelsOff + 0x14u + p * 0x18u));
    }
    set(2, static_cast<int32_t>(lbu(car + kCarPanelsOff + 0x14u + 6u * 0x18u)));
}

// ============================================================================
// 6. 0x001DA468 — ContestNotifyCarImpaired(victim_slot, attacker_slot)
// ============================================================================
void contest_notify_car_impaired_impl(void) {
    const int32_t victim_slot = reg_s32(4);
    const int32_t attacker_slot = reg_s32(5);
    Frame frame(0x10u);
    (void)frame;

    set(2, 0x003D0000);
    set(7, victim_slot);
    const uint32_t contest = lwu(kActiveContestPtrAddr);
    if (contest != 0u) {
        const uint32_t vt = lwu(contest);
        const uint32_t fn = lwu(vt + 0x60u);
        set(4, static_cast<int32_t>(contest));
        set(5, victim_slot);
        set(6, attacker_slot);
        call_at(fn, 0x001DA494u);
    }
}

// ============================================================================
// 7. 0x00202DA8 — ContestAwardDamageCredit(victim_slot, attacker_slot, $f12 amount)
// ============================================================================
void contest_award_damage_credit_impl(void) {
    const int32_t victim_slot = reg_s32(4);
    const int32_t attacker_slot = reg_s32(5);
    const float amount = g_ee.fpr[12].f;
    Frame frame(0x50u);
    const uint32_t sp = frame.sp;

    set(4, victim_slot);
    call(f_001BBED0, 0x00202DCCu);
    const uint32_t contestant = reg(2);
    if (contestant != 0u) {
        const uint32_t vt = lwu(contestant);
        const uint32_t fn = lwu(vt + 0x3Cu);
        set(4, static_cast<int32_t>(contestant));
        call_at(fn, 0x00202DE4u);
        if (reg(2) != 0u) return;
    }

    const uint32_t base = lwu(kDamageCreditTablePtr);
    const uint32_t row = base + static_cast<uint32_t>(attacker_slot) * 0x30u;

    sw(sp + 0u, static_cast<uint32_t>(victim_slot));
    sw(sp + 4u, 0u);
    sf(sp + 8u, amount);

    int32_t idx = 0;
    uint32_t byte_off = 0u;
    uint32_t cur = row;
    while (idx < 4) {
        if (lw(cur + 0u) == victim_slot) {
            copy3(sp, cur);
            sf(sp + 8u, fadd_ps2(lf(sp + 8u), amount));
            if (idx < 3) {
                for (uint32_t p = row + byte_off; p < row + 0x24u; p += 12u) {
                    copy3(p, p + 12u);
                }
                sw(row + 0x24u, 0xFFFFFFFFu);
            }
            break;
        }
        byte_off += 12u;
        if (lw(cur + 12u) == victim_slot) {
            copy3(sp, cur + 12u);
            sf(sp + 8u, fadd_ps2(lf(sp + 8u), amount));
            if (idx + 1 < 3) {
                for (uint32_t p = row + byte_off; p < row + 0x24u; p += 12u) {
                    copy3(p, p + 12u);
                }
                sw(row + 0x24u, 0xFFFFFFFFu);
            }
            break;
        }
        idx += 2;
        cur += 24u;
        byte_off += 12u;
    }

    int32_t exit_v0 = lw(row + 0x24u);
    if (exit_v0 >= 0) {
        copy3(row + 0x00u, row + 0x0Cu);
        copy3(row + 0x0Cu, row + 0x18u);
        copy3(row + 0x18u, row + 0x24u);
        sw(row + 0x24u, 0xFFFFFFFFu);
        exit_v0 = -1;
    }

    copy3(row + 0x24u, sp);
    set(2, exit_v0);
}

// ============================================================================
// 8. 0x002E8D20 — EngineSmokeUpdate(mgr, car_idx, smoke_level)
// ============================================================================
void engine_smoke_update_impl(void) {
    const uint32_t mgr = reg(4);
    const int32_t car_idx = reg_s32(5);
    const uint32_t smoke_level = reg(6);
    Frame frame(0x40u);
    const uint32_t sp = frame.sp;

    uint32_t emitter_off = 0u;
    uint32_t call_ra = 0x002E8FC8u;
    if (smoke_level == 2u) {
        emitter_off = 240u;
    } else if (smoke_level - 6u < 2u) {
        emitter_off = 244u;
    } else if (smoke_level - 10u < 2u) {
        emitter_off = 248u;
        call_ra = 0x002E9138u;
    } else {
        set(2, 0);
        return;
    }

    set(4, car_idx);
    call(f_002E8768, 0x002E8D48u + (smoke_level == 2u ? 0u : (smoke_level - 6u < 2u ? 0x12Cu : 0x29Cu)));
    const uint32_t car_vis = reg(2);
    const uint32_t offset_ptr = mgr + static_cast<uint32_t>(car_idx) * 12u;

    const float ox = lf(offset_ptr + 0u);
    const float oy = lf(offset_ptr + 4u);
    const float oz = lf(offset_ptr + 8u);

    const float m00 = lf(car_vis + 0x00u), m01 = lf(car_vis + 0x04u), m02 = lf(car_vis + 0x08u);
    const float m10 = lf(car_vis + 0x0Cu), m11 = lf(car_vis + 0x10u), m12 = lf(car_vis + 0x14u);
    const float m20 = lf(car_vis + 0x18u), m21 = lf(car_vis + 0x1Cu), m22 = lf(car_vis + 0x20u);

    const float wx = fadd_ps2(madd3(ox, m00, oy, m10, oz, m20), lf(car_vis + 0x24u));
    const float wy = fadd_ps2(madd3(ox, m01, oy, m11, oz, m21), lf(car_vis + 0x28u));
    const float wz = fadd_ps2(madd3(ox, m02, oy, m12, oz, m22), lf(car_vis + 0x2Cu));

    sf(sp + 0u, wx);
    sf(sp + 4u, wy);
    sf(sp + 8u, wz);

    const uint32_t emitter = lwu(mgr + emitter_off);
    const uint32_t vt = lwu(emitter);
    const uint32_t fn = lwu(vt + 0x18u);

    set(4, static_cast<int32_t>(emitter));
    set(5, static_cast<int32_t>(sp));
    set(6, static_cast<int32_t>(car_vis + 0x34u));
    set(7, static_cast<int32_t>(lh(kSmokeGlobalUnknown16)));
    set(8, -1);
    g_ee.fpr[12].u = kBitsFloatOne;
    call_at(fn, call_ra);
}

inline bool valid_ram(uint32_t addr, uint32_t size) {
    return addr != 0u && !(addr & 3u) && addr <= EE_RAM_SIZE - size;
}

int body_index_for_car(uint32_t car) {
    if (!g_ram || !valid_ram(car, 0x1C34u)) return -1;
    const uint32_t count = lwu(kWorldEntitiesCountAddr);
    const uint32_t body_count = lwu(kBodyCountAddr);
    if (!count || count > 64u || body_count != count) return -1;
    for (uint32_t i = 0u; i < count; ++i) {
        if (lwu(kWorldEntitiesTableAddr + i * 4u) == car) return static_cast<int>(i);
    }
    return -1;
}

struct TractionBaseline {
    uint32_t tuning_ptr = 0u;
    float base_grip[4] = {};
    bool valid = false;
};

struct DamageBaseline {
    uint32_t car_ptr = 0u;
    float base_mult = 0.0f;
    bool valid = false;
};

std::array<TractionBaseline, vehicle_interactions::kMaxSlots> g_grip_baselines{};
std::array<DamageBaseline, vehicle_interactions::kMaxSlots> g_dmg_baselines{};

}  // namespace

// ---- Registered `wrap` entry points (config/hle.txt) ----
extern "C" void f_00189D08(void) {
    const uint32_t car = reg(4);
    diff_run(0x00189D08u, car_sync_from_rigid_body_impl, f_00189D08_orig);
    if (vehicle_interactions::any_traits_active() && !diff_in_original_side()) {
        vehicle_interactions::post_sync_apply_traits(car);
    }
}

extern "C" void f_0018C148(void) {
    diff_run(0x0018C148u, car_commit_visual_dents_and_panels_impl, f_0018C148_orig);
}

extern "C" void f_0018C6B8(void) {
    diff_run(0x0018C6B8u, car_dent_bone_impl, f_0018C6B8_orig);
}

extern "C" void f_0018D878(void) {
    diff_run(0x0018D878u, car_apply_damage_snapshot_impl, f_0018D878_orig);
}

extern "C" void f_0018DA38(void) {
    diff_run(0x0018DA38u, car_capture_damage_snapshot_impl, f_0018DA38_orig);
}

extern "C" void f_001DA468(void) {
    const int32_t victim_slot = reg_s32(4);
    const int32_t attacker_slot = reg_s32(5);
    diff_run(0x001DA468u, contest_notify_car_impaired_impl, f_001DA468_orig);
    if (!diff_in_original_side() && vehicle_interactions::callbacks().on_car_impaired) {
        vehicle_interactions::callbacks().on_car_impaired(victim_slot, attacker_slot);
    }
}

extern "C" void f_00202DA8(void) {
    const int32_t victim_slot = reg_s32(4);
    const int32_t attacker_slot = reg_s32(5);
    const float amount = g_ee.fpr[12].f;
    diff_run(0x00202DA8u, contest_award_damage_credit_impl, f_00202DA8_orig);
    if (!diff_in_original_side() && vehicle_interactions::callbacks().on_damage_credit) {
        vehicle_interactions::callbacks().on_damage_credit(victim_slot, attacker_slot, amount);
    }
}

extern "C" void f_002E8D20(void) {
    diff_run(0x002E8D20u, engine_smoke_update_impl, f_002E8D20_orig);
}

// ---- Halo-Style Live Mutator Trait Hooks (RT-16, inert offline) ----
namespace vehicle_interactions {

RuntimeCallbacks &callbacks() {
    static RuntimeCallbacks cb{};
    return cb;
}

int slot_for_car(uint32_t car) {
    if (!g_ram || !valid_ram(car, 0x1C34u)) return -1;
    const uint32_t count = lwu(kParticipantCountAddr);
    const uint32_t limit = (count > 0u && count <= kMaxSlots) ? count : kMaxSlots;
    for (uint32_t i = 0u; i < limit; ++i) {
        if (lwu(kParticipantTableAddr + i * 4u) == car) return static_cast<int>(i);
    }
    const uint32_t idx = lwu(car + kCarIndexOff);
    if (idx < kMaxSlots && lwu(kParticipantTableAddr + idx * 4u) == 0u) {
        return static_cast<int>(idx);
    }
    return -1;
}

void reset_traits() {
    traits_enabled() = false;
    for (auto &t : slot_traits()) t = LiveTraitOverrides{};
    g_grip_baselines.fill(TractionBaseline{});
    g_dmg_baselines.fill(DamageBaseline{});
}

void set_slot_traits(uint32_t slot, const LiveTraitOverrides &traits) {
    if (slot >= kMaxSlots) return;
    auto sanitize = [](float v, float lo, float hi) -> float {
        return std::isfinite(v) ? std::clamp(v, lo, hi) : 1.0f;
    };
    LiveTraitOverrides clean = traits;
    clean.gravity_scale = sanitize(clean.gravity_scale, 0.10f, 4.00f);
    clean.traction_scale = sanitize(clean.traction_scale, 0.10f, 3.00f);
    clean.knockback_scale = sanitize(clean.knockback_scale, 0.10f, 8.00f);
    clean.speed_scale = sanitize(clean.speed_scale, 0.40f, 3.00f);
    clean.damage_scale = sanitize(clean.damage_scale, 0.00f, 5.00f);
    slot_traits()[slot] = clean;
    traits_enabled() = any_traits_active();
}

LiveTraitOverrides get_slot_traits(uint32_t slot) {
    if (slot >= kMaxSlots) return LiveTraitOverrides{};
    return slot_traits()[slot];
}

bool any_traits_active() {
    for (const auto &t : slot_traits()) {
        if (t.active) return true;
    }
    return false;
}

void post_sync_apply_traits(uint32_t car) {
    if (!traits_enabled() || !g_ram || !valid_ram(car, 0x1C34u)) return;
    const int slot = slot_for_car(car);
    if (slot < 0) return;
    const LiveTraitOverrides &t = slot_traits()[static_cast<size_t>(slot)];
    if (!t.active) return;

    const int body_idx = body_index_for_car(car);
    if (body_idx >= 0) {
        if (callbacks().set_body_gravity) {
            callbacks().set_body_gravity(static_cast<unsigned>(body_idx), 9.81f * t.gravity_scale);
        }
        const uint32_t tuning_base = lwu(kTuningArrayPtrAddr);
        const uint32_t tuning_ptr = tuning_base + static_cast<uint32_t>(body_idx) * 0x180u;
        if (valid_ram(tuning_ptr, 0x180u) && std::fabs(t.traction_scale - 1.0f) > 0.001f) {
            auto &gb = g_grip_baselines[static_cast<size_t>(slot)];
            if (!gb.valid || gb.tuning_ptr != tuning_ptr) {
                gb.tuning_ptr = tuning_ptr;
                for (uint32_t w = 0u; w < 4u; ++w) gb.base_grip[w] = lf(tuning_ptr + 0xA0u + w * 4u);
                gb.valid = true;
            }
            for (uint32_t w = 0u; w < 4u; ++w) {
                sf(tuning_ptr + 0xA0u + w * 4u, gb.base_grip[w] * t.traction_scale);
            }
        }
    }

    if (std::fabs(t.damage_scale - 1.0f) > 0.001f) {
        auto &db = g_dmg_baselines[static_cast<size_t>(slot)];
        if (!db.valid || db.car_ptr != car) {
            db.car_ptr = car;
            db.base_mult = lf(car + 0x4B0u);
            db.valid = true;
        }
        sf(car + 0x4B0u, db.base_mult * t.damage_scale);
    }

    // Enforce live speed_scale / infinite_turbo cap on forward velocity when active.
    const float max_speed = (t.infinite_turbo ? 44.444447f : 40.0f) * t.speed_scale;
    const float vx = lf(car + kCarVelOff + 0u);
    const float vy = lf(car + kCarVelOff + 4u);
    const float vz = lf(car + kCarVelOff + 8u);
    const float spd_sq = vx * vx + vy * vy + vz * vz;
    if (std::isfinite(spd_sq) && spd_sq > max_speed * max_speed && spd_sq > 1e-6f) {
        const float k = max_speed / std::sqrt(spd_sq);
        sf(car + kCarVelOff + 0u, vx * k);
        sf(car + kCarVelOff + 4u, vy * k);
        sf(car + kCarVelOff + 8u, vz * k);
    }
}

void scale_knockback_impulse(uint32_t car, float impulse_xyz[3]) {
    if (!traits_enabled() || !impulse_xyz) return;
    const int slot = slot_for_car(car);
    if (slot < 0) return;
    const LiveTraitOverrides &t = slot_traits()[static_cast<size_t>(slot)];
    if (!t.active) return;
    impulse_xyz[0] *= t.knockback_scale;
    impulse_xyz[1] *= t.knockback_scale;
    impulse_xyz[2] *= t.knockback_scale;
}

struct TractionBaseline {
    uint32_t tuning_ptr = 0u;
    float base_grip[4] = {};
    bool valid = false;
};

struct DamageBaseline {
    uint32_t car_ptr = 0u;
    float base_mult = 0.0f;
    bool valid = false;
};

std::array<TractionBaseline, vehicle_interactions::kMaxSlots> g_grip_baselines{};
std::array<DamageBaseline, vehicle_interactions::kMaxSlots> g_dmg_baselines{};

}  // namespace vehicle_interactions
