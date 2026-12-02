// decomp_mmo_entity_physics.cpp - Behaviorally exact, portable C++
// decompilation of 5 tightly coupled hot physics/collider/rigid-body callees
// dispatched inside DynamicEntitiesPhysicsStep (0x00177CA0) from SLUS_209.10:
//
//   0x0019C110  SphereColliderPreStep (99 lines, 0 callees)
//               Transforms local sphere collider center (+0x24, plus optional
//               SphereGroupPart parent offset +0x28) through the owner's 3x3
//               orientation matrix and world position (+0x04) into world_pt (+0x30).
//   0x001A12D8  WheelSphereColliderPreStep (50 lines, 1 callee: 0x0019C110)
//               Updates wheel sphere local center from live wheel hub position,
//               suspension travel, lateral x-bias (+0x54), and radius + 0.06m
//               margin, then delegates to SphereColliderPreStep.
//   0x0019C288  SphereColliderCollideWith (118 lines, 6 callees)
//               FourCC narrow-phase dispatcher for 'SPHR' / wheel colliders
//               against 'SPHR', 'FLSR', 'BOX ', 'RING', 'TUBE', 'POLY', 'GRUP',
//               and 'RAGD' shapes.
//   0x0019A030  SphereVsSphereCollide (93 lines, 1 callee: 0x00199478)
//               Core narrow-phase sphere-vs-sphere intersection: AABB quick
//               reject, Euclidean distance & penetration depth, vertically
//               damped (0.2x Y) unit normal via frsqrt_ps2, midpoint contact
//               position, and contact-solver dispatch (0x00199478).
//   0x0017B708  RigidBodyApplyImpulseAtOffset (68 lines, 0 callees)
//               Rigid-body impulse & torque accumulator: rejects negligible
//               impulses (|F|^2 <= 2^-23), computes lever arm r = pt - pos and
//               torque r x F, and accumulates force (+0x11C) and torque (+0x128).
//
// Every replacement mirrors exact PS2 EE FPU ops (fadd_ps2, fsub_ps2, fmul_ps2,
// fdiv_ps2, fsqrt_ps2, frsqrt_ps2, fcmp_lt, fcmp_le), guest call order, return
// addresses ($ra), stack frames, and $v0 exit values so EOD_DIFF proves 0
// mismatches against the recompiled originals.
//
// Cross-platform C++ (Windows/macOS/Linux safe, zero platform-specific code).
// Full ledger, struct maps & Xbox MSVC x86 cross-references:
//   docs/DECOMP_MMO_ENTITY_PHYSICS.md.
#include "decomp_mmo_entity_physics.h"

#include "core/diff_harness.h"
#include "ee.h"

#include <cstdint>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_0019C110_orig(void);
void f_001A12D8_orig(void);
void f_0019C288_orig(void);
void f_0019A030_orig(void);
void f_0017B708_orig(void);

// ---- Guest callees (invoked via public symbols so hooks/traces/nested diffs apply) ----
// SphereColliderCollideWith (0x0019C288):
void f_0019A1C0(void);  // SphereVsTubeBodyCollide(sphere, tube) -> bool hit
void f_0019A5A0(void);  // SphereVsBoxCollide(sphere, box, arg2, arg3)
void f_0019AF60(void);  // SphereVsRingCollide(sphere, ring)
void f_001A1CB0(void);  // FlatSphereComputeEffectiveRadius(flsr, target_pos) -> $f0
void f_00331DF0(void);  // panic(fmt, ...)

// SphereVsSphereCollide (0x0019A030):
void f_00199478(void);  // ColliderResolveContact(a, b, pt, normal, extra2, extra3, f12=pen, f13=0, f14=0)
}

namespace {

// ---- Guest register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void setu(int r, uint32_t v) { g_ee.r[r].sd[0] = static_cast<int32_t>(v); }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }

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
inline float fabs_ps2(float v) {
    return bf(fb(v) & 0x7FFFFFFFu);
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
    explicit Frame(uint32_t size) : caller_sp(reg(29)), ra(reg64(31)) {
        set(29, static_cast<int32_t>(caller_sp - size));
    }
    ~Frame() {
        set(29, static_cast<int32_t>(caller_sp));
        set64(31, ra);
    }
};

// ---- Verified Guest Struct Offsets & Constants ----

// Collider base / SphereCollider / WheelSphereCollider offsets
constexpr uint32_t kColParentPartOff          = 0x00u;        // SphereGroupPart* optional parent (+0x28 offset)
constexpr uint32_t kColTransformPtrOff        = 0x04u;        // Matrix3x4* (3x3 orientation + world_pos at +0x24)
constexpr uint32_t kColShapeFourCCOff         = 0x10u;        // uint32 FourCC ('SPHR', 'FLSR', 'BOX ', etc.)
constexpr uint32_t kColVtablePtrOff           = 0x1Cu;        // Collider vtable pointer
constexpr uint32_t kColVtCollideWithOff       = 0x14u;        // vtable+0x14: Collider::CollideWith(self, other)
constexpr uint32_t kColRadiusOff              = 0x20u;        // float sphere radius
constexpr uint32_t kColLocalOffsetOff         = 0x24u;        // float[3] local center offset
constexpr uint32_t kColWorldPtOff             = 0x30u;        // float[3] world-space center (world_pt)

constexpr uint32_t kGroupPartLocalOffsetOff   = 0x28u;        // float[3] parent SphereGroupPart offset
constexpr uint32_t kTransformWorldPosOff      = 0x24u;        // float[3] world translation inside Matrix3x4

// WheelSphereCollider extra offsets
constexpr uint32_t kWheelColWheelPtrOff       = 0x50u;        // Wheel* owning wheel object
constexpr uint32_t kWheelColLateralBiasOff    = 0x54u;        // float lateral X bias
constexpr uint32_t kWheelSuspTravelOff        = 0x0Cu;        // float live wheel vertical travel
constexpr uint32_t kWheelHubLocalPosOff       = 0x2Cu;        // float[3] wheel hub local rest offset

// TubeCollider endcap sphere offsets
constexpr uint32_t kTubeEndcapSphereAOff      = 0x28u;        // SphereCollider embedded at tube+0x28
constexpr uint32_t kTubeEndcapSphereBOff      = 0x78u;        // SphereCollider embedded at tube+0x78

// RigidBody (Car / Phob) offsets
constexpr uint32_t kRigidBodyWorldPosOff      = 0x88u;        // float[3] center of mass world position
constexpr uint32_t kRigidBodyForceAccumOff    = 0x11Cu;       // float[3] linear impulse/force accumulator
constexpr uint32_t kRigidBodyTorqueAccumOff   = 0x128u;       // float[3] angular torque accumulator

// Collider shape FourCC tags
constexpr uint32_t kShapeFourCCBox            = 0x424F5820u;  // 'BOX '
constexpr uint32_t kShapeFourCCFlatSphere     = 0x464C5352u;  // 'FLSR'
constexpr uint32_t kShapeFourCCGroup          = 0x47525550u;  // 'GRUP'
constexpr uint32_t kShapeFourCCPoly           = 0x504F4C59u;  // 'POLY'
constexpr uint32_t kShapeFourCCRagdoll        = 0x52414744u;  // 'RAGD'
constexpr uint32_t kShapeFourCCRing           = 0x52494E47u;  // 'RING'
constexpr uint32_t kShapeFourCCSphere         = 0x53504852u;  // 'SPHR'
constexpr uint32_t kShapeFourCCTube           = 0x54554245u;  // 'TUBE'

// Panic format string in SLUS_209.10 .rodata: "Unsupported collision type: Sphere-%x"
constexpr uint32_t kStrUnsupportedSphereType  = 0x003FAAF8u;

// Exact EE float constants
constexpr uint32_t kFltEps2PowNeg23           = 0x34000000u;  // 1.1920929e-7f (2^-23)
constexpr uint32_t kFltWheelRadiusMargin      = 0x3D75C28Fu;  // 0.06f
constexpr uint32_t kFltNormalVerticalDamp     = 0x3E4CCCCDu;  // 0.2f
constexpr uint32_t kFltOne                    = 0x3F800000u;  // 1.0f
constexpr uint32_t kFltNegHalf                = 0xBF000000u;  // -0.5f

// ----------------------------------------------------------------------------
// 0x0019C110  SphereColliderPreStep(SphereCollider* col)
// ----------------------------------------------------------------------------
// Computes world_pt (+0x30) = (local_offset [+ parent_offset]) * M_3x3 + world_pos
// using exact PS2 EE multiply-accumulate order.
void decomp_0019C110(void) {
    uint32_t xform_pos_ptr = 0u;
    {
        Frame frame(0x10);
        const uint32_t col = reg(4);
        const uint32_t parent = lwu(col + kColParentPartOff);

        uint32_t lx_bits, ly_bits, lz_bits;
        if (parent != 0u) {
            const uint32_t local_addr = col + kColLocalOffsetOff;
            const uint32_t parent_off = parent + kGroupPartLocalOffsetOff;
            lx_bits = fb(fadd_ps2(bf(lwu(local_addr + 0u)), bf(lwu(parent_off + 0u))));
            ly_bits = fb(fadd_ps2(bf(lwu(local_addr + 4u)), bf(lwu(parent_off + 4u))));
            lz_bits = fb(fadd_ps2(bf(lwu(local_addr + 8u)), bf(lwu(parent_off + 8u))));
        } else {
            lx_bits = lwu(col + kColLocalOffsetOff + 0u);
            ly_bits = lwu(col + kColLocalOffsetOff + 4u);
            lz_bits = lwu(col + kColLocalOffsetOff + 8u);
        }

        const float lx = bf(lx_bits);
        const float ly = bf(ly_bits);
        const float lz = bf(lz_bits);

        const uint32_t xform = lwu(col + kColTransformPtrOff);
        const float m00 = bf(lwu(xform + 0u));
        const float m01 = bf(lwu(xform + 4u));
        const float m02 = bf(lwu(xform + 8u));
        const float m10 = bf(lwu(xform + 12u));
        const float m11 = bf(lwu(xform + 16u));
        const float m12 = bf(lwu(xform + 20u));
        const float m20 = bf(lwu(xform + 24u));
        const float m21 = bf(lwu(xform + 28u));
        const float m22 = bf(lwu(xform + 32u));

        // Row-vector multiply: rotated = local * M_3x3 (exact FACC order).
        float acc = fmul_ps2(lx, m00);
        acc = fadd_ps2(acc, fmul_ps2(ly, m10));
        const float rx = fadd_ps2(acc, fmul_ps2(lz, m20));

        acc = fmul_ps2(lx, m01);
        acc = fadd_ps2(acc, fmul_ps2(ly, m11));
        const float ry = fadd_ps2(acc, fmul_ps2(lz, m21));

        acc = fmul_ps2(lx, m02);
        acc = fadd_ps2(acc, fmul_ps2(ly, m12));
        const float rz = fadd_ps2(acc, fmul_ps2(lz, m22));

        xform_pos_ptr = xform + kTransformWorldPosOff;
        const float wx = fadd_ps2(rx, bf(lwu(xform_pos_ptr + 0u)));
        const float wy = fadd_ps2(ry, bf(lwu(xform_pos_ptr + 4u)));
        const float wz = fadd_ps2(rz, bf(lwu(xform_pos_ptr + 8u)));

        const uint32_t world_pt = col + kColWorldPtOff;
        sw(world_pt + 0u, fb(wx));
        sw(world_pt + 4u, fb(wy));
        sw(world_pt + 8u, fb(wz));
    }
    setu(2, xform_pos_ptr);
}

// ----------------------------------------------------------------------------
// 0x001A12D8  WheelSphereColliderPreStep(WheelSphereCollider* col)
// ----------------------------------------------------------------------------
// Positions the wheel's collision sphere in parent-relative local coordinates
// from the wheel hub rest offset (+0x2C), lateral bias (+0x54), sphere radius
// (+0x20) + 0.06m margin, and live suspension travel (+0x0C), then updates
// world_pt via SphereColliderPreStep (0x0019C110).
void decomp_001A12D8(void) {
    Frame frame(0x20);
    const uint32_t col = reg(4);
    const uint32_t wheel = lwu(col + kWheelColWheelPtrOff);
    const uint32_t parent = lwu(col + kColParentPartOff);

    const uint32_t hub_addr = wheel + kWheelHubLocalPosOff;
    const uint32_t parent_off = parent + kGroupPartLocalOffsetOff;

    const float hub_x = bf(lwu(hub_addr + 0u));
    const float hub_y = bf(lwu(hub_addr + 4u));
    const float hub_z = bf(lwu(hub_addr + 8u));

    const float par_x = bf(lwu(parent_off + 0u));
    const float par_y = bf(lwu(parent_off + 4u));
    const float par_z = bf(lwu(parent_off + 8u));

    const float radius = bf(lwu(col + kColRadiusOff));
    const float x_bias = bf(lwu(col + kWheelColLateralBiasOff));
    const float susp_travel = bf(lwu(wheel + kWheelSuspTravelOff));

    const float lx = fadd_ps2(fsub_ps2(hub_x, par_x), x_bias);
    const float y_lift = fadd_ps2(fadd_ps2(radius, bf(kFltWheelRadiusMargin)), susp_travel);
    const float ly = fadd_ps2(fsub_ps2(hub_y, par_y), y_lift);
    const float lz = fsub_ps2(hub_z, par_z);

    sw(col + kColLocalOffsetOff + 0u, fb(lx));
    sw(col + kColLocalOffsetOff + 4u, fb(ly));
    sw(col + kColLocalOffsetOff + 8u, fb(lz));

    setu(4, col);
    call(f_0019C110, 0x001A1388u);
}

// ----------------------------------------------------------------------------
// 0x0019C288  SphereColliderCollideWith(SphereCollider* self, Collider* other)
// ----------------------------------------------------------------------------
// Dispatches narrow-phase collision for a Sphere/WheelSphere collider based on
// the other collider's FourCC tag (+0x10).
void decomp_0019C288(void) {
    const uint32_t self = reg(4);
    const uint32_t other = reg(5);
    const uint32_t other_type = lwu(other + kColShapeFourCCOff);

    switch (other_type) {
        case kShapeFourCCSphere:
            // Tail-call SphereVsSphereCollide(self, other, 0, 0) preserving caller $sp/$ra.
            setu(4, self);
            setu(5, other);
            set(6, 0);
            set(7, 0);
            f_0019A030();
            return;

        case kShapeFourCCBox:
            // Tail-call SphereVsBoxCollide(self, other, 0, 0).
            setu(4, self);
            setu(5, other);
            set(6, 0);
            set(7, 0);
            f_0019A5A0();
            return;

        case kShapeFourCCRing:
            // Tail-call SphereVsRingCollide(self, other).
            setu(4, self);
            setu(5, other);
            f_0019AF60();
            return;

        case kShapeFourCCRagdoll:
            // Sphere vs Ragdoll is intentionally ignored.
            setu(2, kShapeFourCCRagdoll);
            return;

        case kShapeFourCCFlatSphere: {
            Frame frame(0x30);
            setu(4, other);
            setu(5, self + kColWorldPtOff);
            call(f_001A1CB0, 0x0019C358u);
            sw(other + kColRadiusOff, g_ee.fpr[0].u);

            setu(4, self);
            setu(5, other);
            set(6, 0);
            set(7, 0);
            call(f_0019A030, 0x0019C3C8u);
            return;
        }

        case kShapeFourCCTube: {
            Frame frame(0x30);
            setu(4, self);
            setu(5, other);
            call(f_0019A1C0, 0x0019C398u);
            if (reg(2) != 0u) {
                return;
            }

            setu(4, self);
            setu(5, other + kTubeEndcapSphereAOff);
            set(6, 0);
            set(7, 0);
            call(f_0019A030, 0x0019C3B4u);

            setu(4, self);
            setu(5, other + kTubeEndcapSphereBOff);
            set(6, 0);
            set(7, 0);
            call(f_0019A030, 0x0019C3C8u);
            return;
        }

        case kShapeFourCCPoly:
        case kShapeFourCCGroup: {
            Frame frame(0x30);
            const uint32_t vt = lwu(other + kColVtablePtrOff);
            const uint32_t fn = lwu(vt + kColVtCollideWithOff);
            setu(4, other);
            setu(5, self);
            setu(2, fn);
            call_at(fn, 0x0019C424u);
            return;
        }

        default:
            // Tail-call panic("Unsupported collision type: Sphere-%x", other_type).
            setu(4, kStrUnsupportedSphereType);
            setu(5, other_type);
            f_00331DF0();
            return;
    }
}

// ----------------------------------------------------------------------------
// 0x0019A030  SphereVsSphereCollide(SphereCollider* a, SphereCollider* b,
//                                   uint32_t extra2, uint32_t extra3)
// ----------------------------------------------------------------------------
// Narrow-phase sphere-vs-sphere test and contact emission:
//   1. Quick AABB reject on |dx|, |dz|, |dy| < rA + rB.
//   2. Euclidean distance check (dist > 2^-23) and penetration = (rA - dist) + rB > 0.
//   3. Vertically damped unit normal: normalize(dx/dist, (dy/dist)*0.2f, dz/dist).
//   4. Midpoint contact point: centerA + normal * (-0.5f * (rA + dist - rB)).
//   5. Calls ColliderResolveContact (0x00199478) and returns 1 (else 0).
void decomp_0019A030(void) {
    int32_t hit = 0;
    {
        Frame frame(0x40);
        const uint32_t sp = reg(29);
        const uint32_t a = reg(4);
        const uint32_t b = reg(5);
        const uint32_t extra2 = reg(6);
        const uint32_t extra3 = reg(7);

        const uint32_t pt_a = a + kColWorldPtOff;
        const uint32_t pt_b = b + kColWorldPtOff;

        const float ax = bf(lwu(pt_a + 0u));
        const float ay = bf(lwu(pt_a + 4u));
        const float az = bf(lwu(pt_a + 8u));
        const float bx = bf(lwu(pt_b + 0u));
        const float by = bf(lwu(pt_b + 4u));
        const float bz = bf(lwu(pt_b + 8u));

        const float r_a = bf(lwu(a + kColRadiusOff));
        const float r_b = bf(lwu(b + kColRadiusOff));
        const float r_sum = fadd_ps2(r_a, r_b);

        const float dx = fsub_ps2(ax, bx);
        const float dy = fsub_ps2(ay, by);
        const float dz = fsub_ps2(az, bz);

        sw(sp + 0u, fb(dx));
        sw(sp + 4u, fb(dy));
        sw(sp + 8u, fb(dz));

        if (fcmp_lt(fabs_ps2(dx), r_sum) &&
            fcmp_lt(fabs_ps2(dz), r_sum) &&
            fcmp_lt(fabs_ps2(dy), r_sum)) {
            float dist_sq = fmul_ps2(dx, dx);
            dist_sq = fadd_ps2(dist_sq, fmul_ps2(dy, dy));
            dist_sq = fadd_ps2(dist_sq, fmul_ps2(dz, dz));
            const float dist = fsqrt_ps2(dist_sq);

            if (!fcmp_le(fabs_ps2(dist), bf(kFltEps2PowNeg23))) {
                const float penetration = fadd_ps2(fsub_ps2(r_a, dist), r_b);
                if (fcmp_lt(0.0f, penetration)) {
                    const float one = bf(kFltOne);
                    const float inv_dist = fdiv_ps2(one, dist);
                    const float damp_y = bf(kFltNormalVerticalDamp);

                    float nx = fmul_ps2(dx, inv_dist);
                    float ny = fmul_ps2(fmul_ps2(dy, inv_dist), damp_y);
                    float nz = fmul_ps2(dz, inv_dist);

                    float n_len_sq = fmul_ps2(nx, nx);
                    n_len_sq = fadd_ps2(n_len_sq, fmul_ps2(ny, ny));
                    n_len_sq = fadd_ps2(n_len_sq, fmul_ps2(nz, nz));
                    const float inv_n_len = frsqrt_ps2(one, n_len_sq);

                    nx = fmul_ps2(nx, inv_n_len);
                    ny = fmul_ps2(ny, inv_n_len);
                    nz = fmul_ps2(nz, inv_n_len);

                    const float offset_dist =
                        fmul_ps2(fsub_ps2(fadd_ps2(r_a, dist), r_b), bf(kFltNegHalf));
                    const float cx = fadd_ps2(ax, fmul_ps2(nx, offset_dist));
                    const float cy = fadd_ps2(ay, fmul_ps2(ny, offset_dist));
                    const float cz = fadd_ps2(az, fmul_ps2(nz, offset_dist));

                    const uint32_t normal_out = sp + 0x10u;
                    const uint32_t contact_out = sp + 0x20u;
                    sw(normal_out + 0u, fb(nx));
                    sw(normal_out + 4u, fb(ny));
                    sw(normal_out + 8u, fb(nz));
                    sw(contact_out + 0u, fb(cx));
                    sw(contact_out + 4u, fb(cy));
                    sw(contact_out + 8u, fb(cz));

                    setu(4, a);
                    setu(5, b);
                    setu(6, contact_out);
                    setu(7, normal_out);
                    setu(8, extra2);
                    setu(9, extra3);
                    g_ee.fpr[12].f = penetration;
                    g_ee.fpr[13].u = 0u;
                    g_ee.fpr[14].u = 0u;
                    call(f_00199478, 0x0019A1ACu);
                    hit = 1;
                }
            }
        }
    }
    set(2, hit);
}

// ----------------------------------------------------------------------------
// 0x0017B708  RigidBodyApplyImpulseAtOffset(RigidBody* body, const Vec3* impulse,
//                                           const Vec3* world_pt)
// ----------------------------------------------------------------------------
// Accumulates a world-space impulse/force at world_pt into body->force_accum
// (+0x11C) and torque r x impulse into body->torque_accum (+0x128), skipping
// negligible impulses (|impulse|^2 <= 2^-23).
void decomp_0017B708(void) {
    uint32_t exit_v0 = 0u;
    {
        Frame frame(0x20);
        const uint32_t body = reg(4);
        const uint32_t imp_ptr = reg(5);
        const uint32_t pt_ptr = reg(6);

        const float ix = bf(lwu(imp_ptr + 0u));
        const float iy = bf(lwu(imp_ptr + 4u));
        const float iz = bf(lwu(imp_ptr + 8u));

        float imp_sq = fmul_ps2(ix, ix);
        imp_sq = fadd_ps2(imp_sq, fmul_ps2(iy, iy));
        imp_sq = fadd_ps2(imp_sq, fmul_ps2(iz, iz));

        const uint32_t body_pos = body + kRigidBodyWorldPosOff;
        if (fcmp_le(fabs_ps2(imp_sq), bf(kFltEps2PowNeg23))) {
            exit_v0 = body_pos;
        } else {
            // Lever arm r = world_pt - body->world_pos
            const float rx = fsub_ps2(bf(lwu(pt_ptr + 0u)), bf(lwu(body_pos + 0u)));
            const float ry = fsub_ps2(bf(lwu(pt_ptr + 4u)), bf(lwu(body_pos + 4u)));
            const float rz = fsub_ps2(bf(lwu(pt_ptr + 8u)), bf(lwu(body_pos + 8u)));

            // Torque tau = r x impulse (exact EE FACC order)
            const float tz = fsub_ps2(fmul_ps2(rx, iy), fmul_ps2(ry, ix));
            const float ty = fsub_ps2(fmul_ps2(rz, ix), fmul_ps2(rx, iz));
            const float tx = fsub_ps2(fmul_ps2(ry, iz), fmul_ps2(rz, iy));

            const uint32_t force_accum = body + kRigidBodyForceAccumOff;
            const uint32_t torque_accum = body + kRigidBodyTorqueAccumOff;

            // Accumulate linear force/impulse (reload imp_ptr+4/+8 after store to match aliasing semantics)
            sw(force_accum + 0u, fb(fadd_ps2(bf(lwu(force_accum + 0u)), ix)));
            const float iy2 = bf(lwu(imp_ptr + 4u));
            sw(force_accum + 4u, fb(fadd_ps2(bf(lwu(force_accum + 4u)), iy2)));
            const float iz2 = bf(lwu(imp_ptr + 8u));
            sw(force_accum + 8u, fb(fadd_ps2(bf(lwu(force_accum + 8u)), iz2)));

            // Accumulate angular torque
            sw(torque_accum + 0u, fb(fadd_ps2(bf(lwu(torque_accum + 0u)), tx)));
            sw(torque_accum + 4u, fb(fadd_ps2(bf(lwu(torque_accum + 4u)), ty)));
            sw(torque_accum + 8u, fb(fadd_ps2(bf(lwu(torque_accum + 8u)), tz)));

            exit_v0 = force_accum;
        }
    }
    setu(2, exit_v0);
}

}  // namespace

extern "C" {

void f_0019C110(void) { diff_run(0x0019C110u, decomp_0019C110, f_0019C110_orig); }
void f_001A12D8(void) { diff_run(0x001A12D8u, decomp_001A12D8, f_001A12D8_orig); }
void f_0019C288(void) { diff_run(0x0019C288u, decomp_0019C288, f_0019C288_orig); }
void f_0019A030(void) { diff_run(0x0019A030u, decomp_0019A030, f_0019A030_orig); }
void f_0017B708(void) { diff_run(0x0017B708u, decomp_0017B708, f_0017B708_orig); }

}  // extern "C"
