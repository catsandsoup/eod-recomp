// decomp_race_trailer_chain.cpp - Bit-exact, portable C++ decompilation of:
//   Group A: RaceMaster / FootballMaster (Red Rover) / DemoDerbyMaster (0x0013F3F0..0x00141B08)
//   Group B: TrailerMaster (0x00174710..0x00175190)
//   Group C: Spring-Damper Tether & TrailerCar Chain/Hitch Detach/Reglue (0x001AD7F8..0x001DBCD8)
//   Group D: TrackRenderTeardown / legacy DetachTrailer hook symbol (0x002149E8)
//
// All wrapped functions run through diff_run() so EOD_DIFF verifies 0 mismatches
// against the recompiled SLUS_209.10 originals.
#include "battle_layout.h"
#include "decomp_race_trailer_chain.h"
#include "netplay_towed.h"
#include <vector>

#include "core/diff_harness.h"
#include "ee.h"

#include <cstdint>

extern "C" {
// Recompiled originals (config/hle.txt `wrap` entries)
void f_0013F3F0_orig(void);
void f_0013FB08_orig(void);
void f_001402D0_orig(void);
void f_00140358_orig(void);
void f_00140608_orig(void);
void f_00140718_orig(void);
void f_00140860_orig(void);
void f_00140D38_orig(void);
void f_00140E18_orig(void);
void f_00141310_orig(void);
void f_00141430_orig(void);
void f_001415E8_orig(void);
void f_001418C0_orig(void);
void f_00141930_orig(void);
void f_00141AA8_orig(void);
void f_00141B08_orig(void);

void f_00174710_orig(void);
void f_001747D8_orig(void);
void f_00174860_orig(void);
void f_00174A98_orig(void);
void f_00174B20_orig(void);
void f_00174BC0_orig(void);
void f_00174C40_orig(void);
void f_00174D28_orig(void);
void f_00174DB8_orig(void);
void f_00174FC0_orig(void);
void f_00174FD8_orig(void);
void f_00175150_orig(void);
void f_00175190_orig(void);

void f_001AD7F8_orig(void);
void f_001AE188_orig(void);
void f_001AE2C8_orig(void);
void f_001DAE68_orig(void);
void f_001DB2B0_orig(void);
void f_001DB2D8_orig(void);
void f_001DB300_orig(void);
void f_001DB360_orig(void);
void f_001DB438_orig(void);
void f_001DB9B0_orig(void);
void f_001DB9E0_orig(void);
void f_001DBCD8_orig(void);

void f_002149E8_orig(void);

// External guest callees invoked via public symbols (so nested diffs/HLE hooks apply)
void f_0011C7B0(void);
void f_0011DF78(void);
void f_00120C50(void);
void f_00120D10(void);
void f_0012A270(void);
void f_0012DC30(void);
void f_0012DC38(void);
void f_0012E7D0(void);
void f_0012E870(void);
void f_00132548(void);
void f_00141638(void);
void f_00141660(void);
void f_00141680(void);
void f_00143958(void);
void f_00143BA8(void);
void f_001440B8(void);
void f_001443E8(void);
void f_00144418(void);
void f_00144640(void);
void f_00144730(void);
void f_00144858(void);
void f_00144868(void);
void f_00144878(void);
void f_001448D8(void);
void f_00144AB0(void);
void f_001511F0(void);
void f_00151408(void);
void f_00151700(void);
void f_00151768(void);
void f_00151930(void);
void f_00151958(void);
void f_00151BA0(void);
void f_00176768(void);
void f_00177328(void);
void f_00179A08(void);
void f_0017AD98(void);
void f_0017B708(void);
void f_0017D770(void);
void f_0017D860(void);
void f_00185470(void);
void f_00187210(void);
void f_00187BC8(void);
void f_0018AA80(void);
void f_0018AA88(void);
void f_0018AA90(void);
void f_001BBED0(void);
void f_001BC2C0(void);
void f_001BC328(void);
void f_001BC348(void);
void f_001DA5D8(void);
void f_001DA9C8(void);
void f_00201368(void);
void f_002018E0(void);
void f_00205BD8(void);
void f_00205EA0(void);
void f_00206908(void);
void f_00206B60(void);
void f_002112E8(void);
void f_00211CB8(void);
void f_00213238(void);
void f_002140E0(void);
void f_00215808(void);
void f_00238630(void);
void f_00331E48(void);
void f_0034B968(void);
void f_0034CA40(void);
void f_0034CB98(void);
void f_00351320(void);
void f_00354D08(void);
void f_003A5FD0(void);
} // extern "C"

namespace {

inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline int32_t sreg(int r) { return g_ee.r[r].sw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void setu(int r, uint32_t v) { g_ee.r[r].sd[0] = static_cast<int32_t>(v); }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }

inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint16_t lhu(uint32_t a) { return static_cast<uint16_t>(MEM_LH(a)); }
inline int16_t lh(uint32_t a) { return static_cast<int16_t>(MEM_LH(a)); }
inline uint8_t lbu(uint32_t a) { return static_cast<uint8_t>(MEM_LB(a)); }
inline int8_t lb(uint32_t a) { return static_cast<int8_t>(MEM_LB(a)); }
inline uint64_t ld(uint32_t a) { return MEM_LD(a); }

inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }
inline void sh(uint32_t a, uint16_t v) { MEM_SH(a, v); }
inline void sb(uint32_t a, uint8_t v) { MEM_SB(a, v); }
inline void sd(uint32_t a, uint64_t v) { MEM_SD(a, v); }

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

inline void copy64(uint32_t dst, uint32_t src) {
    sd(dst, ld(src));
}
inline void copy_vec3(uint32_t dst, uint32_t src) {
    sd(dst, ld(src));
    sw(dst + 8, lwu(src + 8));
}

inline uint32_t sp_addr() { return reg(29); }

inline void call(void (*fn)(void), uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    fn();
}
inline void icall(uint32_t target, uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    ee_call(target);
}

// Scoped guest stack frame that keeps original $sp and $ra clean on all exit paths.
struct Frame {
    uint32_t size;
    uint64_t saved_ra;
    explicit Frame(uint32_t bytes) : size(bytes), saved_ra(g_ee.r[31].ud[0]) {
        setu(29, reg(29) - size);
    }
    ~Frame() {
        setu(29, reg(29) + size);
        g_ee.r[31].ud[0] = saved_ra;
    }
    void release_for_tailcall() {
        setu(29, reg(29) + size);
        g_ee.r[31].ud[0] = saved_ra;
        size = 0;
    }
};

// Known retail globals in SLUS_209.10
constexpr uint32_t kEndzoneA           = 0x003CD210u; // 0x3D0000 - 11760
constexpr uint32_t kEndzoneAGeo        = 0x003CD208u; // 0x3D0000 + 0xFFFFD208
constexpr uint32_t kEndzoneB           = 0x003CD398u; // 0x3D0000 - 11368
constexpr uint32_t kFootballMasterGlob = 0x003CD578u; // 0x3D0000 - 10888
constexpr uint32_t kRaceBound          = 0x003CD580u; // 0x3D0000 - 10880
constexpr uint32_t kFrameTick          = 0x003CDA8Cu; // 0x3D0000 - 9588
constexpr uint32_t kTrailerCars        = battle_layout::kTrailerCars;
constexpr uint32_t kKdCount            = battle_layout::kKillDerbyTail + 0x00u; // native 1448 (0x5A8)
constexpr uint32_t kKdDone             = battle_layout::kKillDerbyTail + 0x04u; // native 1452 (0x5AC)
constexpr uint32_t kKdState5B0         = battle_layout::kKillDerbyTail + 0x08u; // native 1456 (0x5B0)
constexpr uint32_t kKdAliveHumans      = battle_layout::kKillDerbyTail + 0x0Cu; // native 1460 (0x5B4)
constexpr uint32_t kKdHumanCount       = battle_layout::kKillDerbyTail + 0x10u; // native 1464 (0x5B8)
constexpr uint32_t kKdOutCount         = battle_layout::kKillDerbyTail + 0x14u; // native 1468 (0x5BC)
constexpr uint32_t kKdFlag5C0          = battle_layout::kKillDerbyTail + 0x18u; // native 1472 (0x5C0)
constexpr uint32_t kTmLeader           = battle_layout::kTrailerMasterTail + 0x00u; // native 572 (0x23C)
constexpr uint32_t kTmRank             = battle_layout::kTrailerMasterTail + 0x04u; // native 576 (0x240)
constexpr uint32_t kTmActive           = battle_layout::kTrailerMasterTail + 0x08u; // native 580 (0x244)
constexpr uint32_t kTmFinished         = battle_layout::kTrailerMasterTail + 0x0Cu; // native 584 (0x248)
constexpr uint32_t kTmMode             = battle_layout::kTrailerMasterTail + 0x10u; // native 588 (0x24C)

// Shared RaceMaster car-slot init loop used by both FootballMaster (Red Rover) and DemoDerbyMaster.
void init_race_master_car_slots(uint32_t master, uint32_t session) {
    const int32_t num_cars = lw(master + 12);
    sw(master + 28, 0u);
    if (num_cars <= 0) return;

    const uint32_t slots = lwu(master + 8);
    int32_t alive = 0;
    for (int32_t i = 0; i < num_cars; ++i) {
        const uint32_t car_type = lwu(session + 0x2C + static_cast<uint32_t>(i) * 0x78);
        const uint32_t active = (car_type == 0x50u) ? 1u : 0u;
        sw(slots + static_cast<uint32_t>(i) * 16u + 4u, active);
        if (active) {
            ++alive;
            sw(master + 28, static_cast<uint32_t>(alive));
        }
    }
}

// Shared FootballMaster (0x00140358) / DemoDerbyMaster (0x00141930) per-frame update body.
void update_race_master_common(uint32_t master, bool is_football) {
    if (is_football) {
        call(f_00143BA8, 0x00140378u);
    }
    const uint32_t done_flag = lwu(master + 20);
    if (done_flag != 0u) {
        setu(2, done_flag);
        return;
    }

    const uint32_t ra_car = is_football ? 0x001403A0u : 0x00141970u;
    const uint32_t ra_act = is_football ? 0x001403B0u : 0x00141980u;
    const uint32_t ra_chk = is_football ? 0x001403D0u : 0x001419A0u;
    const uint32_t ra_fin = is_football ? 0x00140438u : 0x00141A08u;
    const uint32_t ra_ac2 = is_football ? 0x0014046Cu : 0x00141A3Cu;
    const uint32_t ra_ui1 = is_football ? 0x00140488u : 0x00141A58u;
    const uint32_t ra_ui2 = is_football ? 0x001404A8u : 0x00141A78u;

    const int32_t num_cars = lw(master + 12);
    for (int32_t i = 0; i < num_cars; ++i) {
        set(4, i);
        call(f_00179A08, ra_car); // CarGetByParticipantIndex
        const uint32_t car = reg(2);
        const uint32_t slot = lwu(master + 8) + static_cast<uint32_t>(i) * 16u;
        setu(4, slot);
        call(f_00141680, ra_act);
        if (reg(2) == 0) continue;

        const uint32_t vtbl = lwu(master);
        setu(4, master);
        setu(5, car);
        setu(6, slot);
        icall(lwu(vtbl + 156), ra_chk);
        if (reg(2) == 0) continue;

        const int32_t finish_order = lw(master + 16);
        sw(slot + 8, static_cast<uint32_t>(finish_order));
        sw(master + 16, finish_order + 1);
        if (lw(slot + 4) != 0) {
            sw(master + 24, static_cast<uint32_t>(lw(master + 24) - 1));
        }
        if (lw(master + 32) == 0) {
            sw(slot + 12, lwu(slot + 8));
        }
    }

    setu(4, master);
    call(f_00141638, ra_fin);
    if (lw(master + 20) == 0) {
        set(2, 0);
        return;
    }
    if (num_cars <= 0) {
        set(2, num_cars);
        return;
    }

    const uint32_t dead_str = 0x003F3A58u;
    for (int32_t i = 0; i < num_cars; ++i) {
        const uint32_t slot = lwu(master + 8) + static_cast<uint32_t>(i) * 16u;
        setu(4, slot);
        call(f_00141680, ra_ac2);
        set(4, i);
        if (reg(2) != 0) {
            sw(slot, dead_str);
            set(5, 1);
            call(f_002018E0, ra_ui1);
        } else {
            const int32_t order = lw(slot + 8);
            set(5, num_cars - order);
            call(f_002018E0, ra_ui2);
        }
    }
    set(2, 0);
}

// ============================================================================
// Group A: RaceMaster / FootballMaster (Red Rover) / DemoDerbyMaster
// ============================================================================

// 0x0013F3F0: RaceMasterCtor(session) -> FootballMaster* or DemoDerbyMaster*
void decomp_0013F3F0(void) {
    Frame frame(0xC0);
    const uint32_t session = reg(4);
    const uint32_t event_type = lwu(session + battle_layout::setup_off(2468));
    const uint32_t sp = sp_addr();

    if (event_type == eod::race_trailer_chain::kFlagRedRoverEventType) {
        set(4, eod::race_trailer_chain::kSizeFootballMaster);
        setu(5, 0x003F3D20u); // "FootballMaster"
        call(f_0012E870, 0x0013F444u);
        const uint32_t obj = reg(2);
        const int32_t num_cars = lw(session + battle_layout::setup_off(2444));
        sw(obj, eod::race_trailer_chain::kVtableRaceMasterBase);
        sw(obj + 12, static_cast<uint32_t>(num_cars));

        set(4, num_cars << 4);
        setu(5, 0x003F3A40u);
        call(f_0012E7D0, 0x0013F46Cu);
        sw(obj + 8, reg(2));

        if (lwu(session + battle_layout::setup_off(2468)) != eod::race_trailer_chain::kFlagRedRoverEventType) {
            setu(4, 0x003F3A50u);
            call(f_00151BA0, 0x0013F48Cu);
            sw(kRaceBound, reg(2));
            setu(4, lwu(session + battle_layout::setup_off(2512)));
            set(5, 2);
            call(f_00151958, 0x0013F49Cu);
            setu(4, sp);
            setu(5, lwu(kRaceBound));
            call(f_00151408, 0x0013F4A8u);
            copy64(kEndzoneAGeo, sp);
        } else {
            sw(kRaceBound, 0u);
        }

        init_race_master_car_slots(obj, session);

        sw(obj, eod::race_trailer_chain::kVtableFootballMaster);
        sw(obj + 32, 0u);
        sw(obj + 4, 0u);

        setu(4, 0x003F3B80u);
        call(f_00151BA0, 0x0013F598u);
        sw(kEndzoneA, reg(2));

        setu(4, 0x003F3B90u);
        call(f_00151BA0, 0x0013F5A4u);
        sw(kEndzoneB, reg(2));

        setu(4, obj);
        call(f_0013FB08, 0x0013F5B0u);

        setu(4, sp + 0x10);
        setu(5, 0x003F3BB0u);
        setu(6, 0x003F3BA0u);
        call(f_00151768, 0x0013F5C0u);
        if (lwu(sp + 0x10) == 0u) {
            sw(obj + 44, 0u);
        } else {
            setu(4, 0x003F3BA0u);
            call(f_00151BA0, 0x0013F5D4u);
            sw(obj + 44, reg(2));
        }

        setu(4, 0x003F3BC8u);
        set(5, 1);
        call(f_00238630, 0x0013F5E4u);
        sw(obj + 48, reg(2));
        if (reg(2) == 0u) {
            setu(4, 0x003F3BD8u);
            call(f_00331E48, 0x0013F5F8u); // DebugPrintf
        }

        sw(kFootballMasterGlob, obj);
        sw(obj + 60, lwu(session + battle_layout::setup_off(2444)));
        sw(obj + 4, 1u);
        setu(4, sp + 0x10);
        set(5, 2);
        call(f_00151700, 0x0013F618u);
        setu(2, obj);
        return;
    }

    // DemoDerbyMaster
    set(4, eod::race_trailer_chain::kSizeDemoDerbyMaster);
    setu(5, 0x003F3D30u); // "DemoDerbyMaster"
    call(f_0012E870, 0x0013F62Cu);
    const uint32_t obj = reg(2);
    const int32_t num_cars = lw(session + battle_layout::setup_off(2444));
    sw(obj, eod::race_trailer_chain::kVtableRaceMasterBase);
    sw(obj + 12, static_cast<uint32_t>(num_cars));

    set(4, num_cars << 4);
    setu(5, 0x003F3A40u);
    call(f_0012E7D0, 0x0013F654u);
    sw(obj + 8, reg(2));

    if (lwu(session + battle_layout::setup_off(2468)) != eod::race_trailer_chain::kFlagRedRoverEventType) {
        setu(4, 0x003F3A50u);
        call(f_00151BA0, 0x0013F674u);
        sw(kRaceBound, reg(2));
        setu(4, lwu(session + battle_layout::setup_off(2512)));
        set(5, 2);
        call(f_00151958, 0x0013F684u);
        setu(4, sp);
        setu(5, lwu(kRaceBound));
        call(f_00151408, 0x0013F690u);
        copy64(kEndzoneAGeo, sp);
    } else {
        sw(kRaceBound, 0u);
    }

    init_race_master_car_slots(obj, session);

    sw(obj, eod::race_trailer_chain::kVtableDemoDerbyMaster);
    sw(obj + 32, 0u);
    sw(obj + 4, 0u);
    setu(4, 0x003F3A78u);
    call(f_00151BA0, 0x0013F740u);
    sw(obj + 40, reg(2));
    sw(obj + eod::race_trailer_chain::kOffDemoDerbyNumCars, lwu(session + battle_layout::setup_off(2444)));
    setu(2, obj);
}

// 0x0013FB08: FootballMasterInitBounds(obj_ignored_in_setup)
void decomp_0013FB08(void) {
    Frame frame(0x110);
    const uint32_t sp = sp_addr();

    setu(4, sp);
    setu(5, lwu(kEndzoneA));
    call(f_00151408, 0x0013FB68u);
    copy64(kEndzoneA + 4, sp);

    setu(4, sp);
    setu(5, lwu(kEndzoneB));
    call(f_00151408, 0x0013FB8Cu);
    copy64(kEndzoneB + 4, sp);

    float ax = bf(lwu(kEndzoneA + 4));
    float az = bf(lwu(kEndzoneA + 8));
    float bx = bf(lwu(kEndzoneB + 4));
    float bz = bf(lwu(kEndzoneB + 8));
    const float dx = fsub_ps2(bx, ax);
    const float dz = fsub_ps2(bz, az);
    const float neg100 = bf(0xC2C80000u);
    const float pos100 = bf(0x42C80000u);

    sw(sp, fb(dx));
    sw(sp + 4, fb(dz));
    sw(kEndzoneA + 12, fb(fadd_ps2(ax, fmul_ps2(dx, neg100))));
    sw(kEndzoneB + 12, fb(fadd_ps2(bx, fmul_ps2(dx, pos100))));
    sw(kEndzoneA + 16, fb(fadd_ps2(az, fmul_ps2(dz, neg100))));
    sw(kEndzoneB + 16, fb(fadd_ps2(bz, fmul_ps2(dz, pos100))));

    const float half = bf(0x3F000000u);
    for (int32_t side = 0; side < 2; ++side) {
        const uint32_t zone = (side == 0) ? kEndzoneA : kEndzoneB;
        const uint32_t other_pts = (side == 0) ? (kEndzoneB + 4) : (kEndzoneA + 4);
        copy64(sp + 16, other_pts);

        const uint32_t bound_poly = lwu(zone);
        const float px0 = bf(lwu(bound_poly));
        const float px3 = bf(lwu(bound_poly + 24));
        const float pz0 = bf(lwu(bound_poly + 4));
        const float pz3 = bf(lwu(bound_poly + 28));
        const float px1 = bf(lwu(bound_poly + 8));
        const float px2 = bf(lwu(bound_poly + 16));
        const float pz1 = bf(lwu(bound_poly + 12));
        const float pz2 = bf(lwu(bound_poly + 20));

        sw(zone + 36, fb(fmul_ps2(fadd_ps2(px0, px3), half)));
        sw(zone + 40, fb(fmul_ps2(fadd_ps2(pz0, pz3), half)));
        sw(zone + 44, fb(fmul_ps2(fadd_ps2(px1, px2), half)));
        sw(zone + 48, fb(fmul_ps2(fadd_ps2(pz1, pz2), half)));

        const float ox = bf(lwu(sp + 16));
        const float oz = bf(lwu(sp + 20));
        const float t0x = fsub_ps2(ox, px0);
        const float t0z = fsub_ps2(oz, pz0);
        float sum0 = fadd_ps2(fmul_ps2(t0x, t0x), fmul_ps2(t0z, t0z));
        const float t1z = fsub_ps2(oz, pz1);
        const float t1x = fsub_ps2(ox, px1);
        sum0 = fadd_ps2(sum0, fadd_ps2(fmul_ps2(t1x, t1x), fmul_ps2(t1z, t1z)));

        const float t2x = fsub_ps2(ox, px2);
        const float t2z = fsub_ps2(oz, pz2);
        float sum2 = fadd_ps2(fmul_ps2(t2x, t2x), fmul_ps2(t2z, t2z));
        const float t3x = fsub_ps2(ox, px3);
        const float t3z = fsub_ps2(oz, pz3);
        sum2 = fadd_ps2(sum2, fadd_ps2(fmul_ps2(t3x, t3x), fmul_ps2(t3z, t3z)));

        sw(sp + 32, fb(t3x));
        sw(sp + 36, fb(t3z));

        float scale = fcmp_lt(sum0, sum2) ? bf(0x3E4CCCCDu) : bf(0x3F4CCCCDu);

        // Interpolate the 4 endzone boundary points along their edges by `scale`.
        const float sx0 = fadd_ps2(px0, fmul_ps2(fsub_ps2(px3, px0), scale));
        const float sz0 = fadd_ps2(pz0, fmul_ps2(fsub_ps2(pz3, pz0), scale));
        sw(sp + 32, fb(sx0));
        sw(sp + 36, fb(sz0));
        copy64(zone + 20, sp + 32);

        const uint32_t bp = lwu(zone);
        const float q1x = bf(lwu(bp + 8));
        const float q1z = bf(lwu(bp + 12));
        const float q2x = bf(lwu(bp + 16));
        const float q2z = bf(lwu(bp + 20));
        sw(sp + 32, fb(fadd_ps2(q1x, fmul_ps2(fsub_ps2(q2x, q1x), scale))));
        sw(sp + 36, fb(fadd_ps2(q1z, fmul_ps2(fsub_ps2(q2z, q1z), scale))));
        copy64(zone + 28, sp + 32);

        const uint32_t bp2 = lwu(zone);
        const float r2x = bf(lwu(bp2 + 16));
        const float r2z = bf(lwu(bp2 + 20));
        const float r1x = bf(lwu(bp2 + 8));
        const float r1z = bf(lwu(bp2 + 12));
        sw(sp + 32, fb(fadd_ps2(r2x, fmul_ps2(fsub_ps2(r1x, r2x), scale))));
        sw(sp + 36, fb(fadd_ps2(r2z, fmul_ps2(fsub_ps2(r1z, r2z), scale))));
        copy64(zone + 52, sp + 32);

        const uint32_t bp3 = lwu(zone);
        const float u0x = bf(lwu(bp3));
        const float u0z = bf(lwu(bp3 + 4));
        const float u3x = bf(lwu(bp3 + 24));
        const float u3z = bf(lwu(bp3 + 28));
        sw(sp + 32, fb(fadd_ps2(u3x, fmul_ps2(fsub_ps2(u0x, u3x), scale))));
        sw(sp + 36, fb(fadd_ps2(u3z, fmul_ps2(fsub_ps2(u0z, u3z), scale))));
        copy64(zone + 60, sp + 32);

        const uint32_t pcount_ptr = lwu(zone);
        const int32_t npts = lw(pcount_ptr + 2048);
        if (npts > 0) {
            for (int32_t i = 0; i < npts; ++i) {
                const uint32_t poly = lwu(zone);
                const int32_t next_i = (i + 1) % lw(poly + 2048);
                copy64(sp + 32, poly + static_cast<uint32_t>(i) * 8u);
                copy64(sp + 48, poly + static_cast<uint32_t>(next_i) * 8u);
                const int32_t steps = static_cast<int32_t>(24u / static_cast<uint32_t>(lw(poly + 2048)));
                for (int32_t j = 0; j < steps; ++j) {
                    const float p0x = bf(lwu(sp + 32));
                    const float p0z = bf(lwu(sp + 36));
                    const float p1x = bf(lwu(sp + 48));
                    const float p1z = bf(lwu(sp + 52));
                    const float t = fdiv_ps2(static_cast<float>(j), static_cast<float>(steps - 1));
                    const float rx = fadd_ps2(p0x, fmul_ps2(fsub_ps2(p1x, p0x), t));
                    const float rz = fadd_ps2(p0z, fmul_ps2(fsub_ps2(p1z, p0z), t));
                    sw(sp + 64, fb(rx));
                    sw(sp + 68, fb(rz));

                    const uint32_t dst_pt = zone + 0x44u + static_cast<uint32_t>(i * steps + j) * 12u;
                    sw(dst_pt, fb(rx));
                    sw(dst_pt + 4, 0u);
                    sw(dst_pt + 8, fb(rz));
                    setu(4, dst_pt);
                    call(f_00211CB8, 0x0013FFA0u);
                }
            }
        }

        if (side == 0) {
            sw(zone + 356, 0xFF0000FFu);
            const uint32_t label = 0x003F3C90u;
            sw(zone + 360, lwu(label));
            sb(zone + 364, lbu(label + 4));
        } else {
            sw(zone + 356, 0xFFFF0000u);
            const uint32_t label = 0x003F3C98u;
            sw(zone + 360, lwu(label));
            sb(zone + 364, lbu(label + 4));
        }
    }
    set(2, 0);
}

// 0x001402D0: FootballMasterResetCounters(obj)
void decomp_001402D0(void) {
    Frame frame(0x30);
    const uint32_t obj = reg(4);
    const int32_t num_cars = lw(obj + 12);
    for (int32_t i = 0; i < num_cars; ++i) {
        setu(4, lwu(obj + 8) + static_cast<uint32_t>(i) * 16u);
        setu(5, lwu(obj + 32));
        call(f_00141660, 0x0014030Cu);
    }
    sw(obj + 16, 0u);
    sw(obj + 20, 0u);
    sw(obj + 52, 0u);
    sw(obj + 24, lwu(obj + 28));
    sw(obj + 40, 2u);
    sw(obj + 56, lwu(obj + 60));

    setu(4, obj);
    frame.release_for_tailcall();
    f_00143958();
}

// 0x00140358: FootballMasterUpdate(obj)
void decomp_00140358(void) {
    Frame frame(0x50);
    update_race_master_common(reg(4), true);
}

// 0x00140608: FootballMasterDtor(obj, flags)
void decomp_00140608(void) {
    Frame frame(0x50);
    const uint32_t obj = reg(4);
    const uint32_t flags = reg(5);
    sw(obj, eod::race_trailer_chain::kVtableFootballMaster);
    sw(kFootballMasterGlob, 0u);

    const uint32_t horn = lwu(obj + 48);
    if (horn != 0u) {
        const uint32_t horn_vt = lwu(horn + 128);
        setu(4, horn);
        set(5, 3);
        icall(lwu(horn_vt + 8), 0x00140654u);
    }

    const uint32_t bound_extra = lwu(obj + 44);
    sw(obj + 48, 0u);
    if (bound_extra != 0u) {
        setu(4, bound_extra);
        call(f_0012DC30, 0x00140668u);
        sw(obj + 44, 0u);
    }

    setu(4, lwu(kEndzoneA));
    call(f_0012DC30, 0x0014067Cu);
    sw(kEndzoneA, 0u);

    setu(4, lwu(kEndzoneB));
    call(f_0012DC30, 0x00140688u);
    sw(kEndzoneB, 0u);

    setu(4, obj);
    setu(5, flags);
    frame.release_for_tailcall();
    f_00141B08();
}

// 0x00140718: FootballMasterInitSlots(obj)
void decomp_00140718(void) {
    Frame frame(0x30);
    static constexpr uint32_t kCallRas[5] = {
        0x00140748u, 0x00140758u, 0x00140768u, 0x00140778u, 0x0014078Cu
    };
    uint32_t p = reg(4) + 8u;
    for (uint32_t i = 0; i < battle_layout::kRaceMasterSlots; ++i) {
        setu(4, p + i * 0x48u);
        set(5, -1);
        set(6, 0);
        call(f_00144878, kCallRas[i % 5]);
    }
    set(2, 0);
}

// 0x00140860: FootballMasterStep(obj)
void decomp_00140860(void) {
    Frame frame(0x90);
    const uint32_t obj = reg(4);
    int32_t any_score = 0;

    if (lw(obj + kKdDone) == 0) {
        const int32_t num_cars = lw(obj + kKdCount);
        for (int32_t i = 0; i < num_cars; ++i) {
            set(4, i);
            call(f_00179A08, 0x001408B0u);
            const uint32_t car = reg(2);
            const uint32_t slot_off = static_cast<uint32_t>(i) * 0x48u;
            setu(4, obj + slot_off + 8u);
            call(f_00144858, 0x001408C8u);
            if (reg(2) == 0u) continue;

            const uint32_t comp = lwu(car + 608);
            const uint32_t comp_vt = lwu(comp);
            setu(4, comp);
            icall(lwu(comp_vt + 60), 0x001408E4u);

            int32_t state = 0;
            if (reg(2) != 0u) {
                state = 2;
                sw(obj + 0x3Cu + slot_off, static_cast<uint32_t>(state));
            } else {
                setu(4, obj);
                set(5, i);
                call(f_00144730, 0x00140900u);
                if (reg(2) != 0u) {
                    state = 1;
                    sw(obj + 0x3Cu + slot_off, static_cast<uint32_t>(state));
                } else {
                    setu(4, car);
                    setu(5, lwu(obj + 4));
                    call(f_00151930, 0x0014091Cu);
                    if (reg(2) == 0u) {
                        state = 3;
                        sw(obj + 0x3Cu + slot_off, static_cast<uint32_t>(state));
                    }
                }
            }

            const uint32_t entry = obj + slot_off;
            if (lw(entry + 0x3Cu) == 0) continue;

            set(4, i);
            call(f_001BBED0, 0x00140950u);
            const uint32_t ai = reg(2);
            const uint32_t ai_vt = lwu(ai);
            setu(4, ai);
            set(5, -1);
            icall(lwu(ai_vt + 52), 0x00140964u);

            sw(entry + 52, 1u);
            const int32_t out_cnt = lw(obj + kKdOutCount) + 1;
            sw(obj + kKdOutCount, static_cast<uint32_t>(out_cnt));
            if (lw(entry + 56) != 0) {
                sw(obj + kKdAliveHumans, static_cast<uint32_t>(lw(obj + kKdAliveHumans) - 1));
            }

            const int32_t raw_attacker = lw(entry + 12);
            int32_t attacker_for_hud = -1;
            if (raw_attacker != -1 && (lw(kFrameTick) - lw(entry + 8)) < 239) {
                const uint32_t atk_stat = obj + 0x24u + static_cast<uint32_t>(raw_attacker) * 0x48u;
                const int32_t prev_kills = lw(atk_stat);
                sw(atk_stat, static_cast<uint32_t>(prev_kills + 1));
                attacker_for_hud = raw_attacker;
                if (lwu(entry + 0x3Cu) == 2u) {
                    sw(atk_stat, static_cast<uint32_t>(prev_kills + 2));
                }
            }

            const int32_t cur_nc = lw(obj + kKdCount);
            if (lw(obj + kKdOutCount) == cur_nc - 2 && cur_nc > 0) {
                for (int32_t j = 0; j < lw(obj + kKdCount); ++j) {
                    setu(4, obj + static_cast<uint32_t>(j) * 0x48u + 8u);
                    call(f_00144868, 0x00140A2Cu);
                }
            }

            const uint32_t cur_state = lwu(entry + 0x3Cu);
            if (cur_state == 1u && (cur_nc - lw(obj + kKdOutCount)) < 3) {
                set(4, i);
                set(5, attacker_for_hud);
                set(6, 5);
                call(f_00201368, 0x00140A80u);
            } else {
                int32_t hud_msg = 0;
                switch (cur_state) {
                    case 0: hud_msg = 3; break;
                    case 1: hud_msg = 2; break;
                    case 2: hud_msg = 1; break;
                    default: hud_msg = 0; break;
                }
                set(4, i);
                set(5, attacker_for_hud);
                set(6, hud_msg);
                call(f_00201368, 0x00140AE4u);
            }
        }

        setu(4, obj);
        call(f_001443E8, 0x00140B08u);
        if (lw(obj + kKdDone) != 0) {
            setu(4, obj);
            any_score = 1;
            call(f_001440B8, 0x00140B1Cu);
        }
    }

    const int32_t n_final = lw(obj + kKdCount);
    for (int32_t i = 0; i < n_final; ++i) {
        const uint32_t slot_off = static_cast<uint32_t>(i) * 0x48u;
        const int32_t atk = lw(obj + 0xCu + slot_off);
        if (atk == -1) continue;
        setu(4, obj + static_cast<uint32_t>(atk) * 0x48u + 8u);
        call(f_00144858, 0x00140B54u);
        if (reg(2) == 0u) {
            sw(obj + 0xCu + slot_off, static_cast<uint32_t>(-1));
        }
    }

    setu(4, obj);
    call(f_00144418, 0x00140B78u);
    if (any_score != 0) {
        const int32_t n_cars2 = lw(obj + kKdCount);
        for (int32_t i = 0; i < n_cars2; ++i) {
            set(4, i);
            setu(5, lwu(obj + 0x2Cu + static_cast<uint32_t>(i) * 0x48u));
            call(f_002018E0, 0x00140BB0u);
        }
    }
    set(2, 0);
}

// 0x00140D38: FootballMasterWaveReset(obj)
void decomp_00140D38(void) {
    Frame frame(0x40);
    static constexpr uint32_t kCallRas[10] = {
        0x00140D6Cu, 0x00140D78u, 0x00140D84u, 0x00140D90u, 0x00140D9Cu,
        0x00140DA8u, 0x00140DB4u, 0x00140DC0u, 0x00140DCCu, 0x00140DDCu
    };
    const uint32_t obj = reg(4);
    setu(4, obj);
    call(f_00144640, 0x00140D5Cu);

    uint32_t p = obj + 8u;
    for (uint32_t i = 0; i < battle_layout::kRaceMasterSlots; ++i) {
        setu(4, p + i * 0x48u);
        setu(5, lwu(obj + kKdState5B0));
        call(f_001448D8, kCallRas[i % 10]);
    }

    const uint32_t start_cnt = lwu(obj + kKdHumanCount);
    sw(obj + kKdFlag5C0, 0u);
    sw(obj + kKdAliveHumans, start_cnt);
    sw(obj + kKdOutCount, 0u);
    sw(obj + kKdDone, 0u);
    setu(2, start_cnt);
}

// 0x00140E18: FootballMasterOnContact(obj, car_a, car_b, unused, hit_vel)
void decomp_00140E18(void) {
    Frame frame(0x70);
    const uint32_t obj = reg(4);
    const uint32_t car_a = reg(5);
    const uint32_t car_b = reg(6);
    const uint32_t vel_ptr = reg(8);

    const int32_t idx_a = lw(car_a + 476);
    const int32_t idx_b = lw(car_b + 476);
    const uint32_t vt = lwu(obj);

    setu(4, obj);
    set(5, idx_a);
    icall(lwu(vt + 36), 0x00140E58u);
    if (reg(2) == 0u) return;

    setu(4, obj);
    set(5, idx_b);
    icall(lwu(lwu(obj) + 36), 0x00140E70u);
    if (reg(2) == 0u) return;

    const float vx = bf(lwu(vel_ptr));
    const float vy = bf(lwu(vel_ptr + 4));
    const float vz = bf(lwu(vel_ptr + 8));
    float sq = fadd_ps2(fmul_ps2(vx, vx), fmul_ps2(vy, vy));
    sq = fadd_ps2(sq, fmul_ps2(vz, vz));
    const uint32_t strong = fcmp_lt(bf(0x491C4000u), sq) ? 1u : 0u;

    const uint32_t entry_a = obj + static_cast<uint32_t>(idx_a) * 0x48u + 8u;
    setu(4, entry_a);
    set(5, idx_b);
    setu(6, strong);
    call(f_00144878, 0x00140ECCu);

    const uint32_t entry_b = obj + static_cast<uint32_t>(idx_b) * 0x48u + 8u;
    setu(4, entry_b);
    set(5, idx_a);
    setu(6, strong);
    call(f_00144878, 0x00140EE8u);

    if (lw(obj + kKdCount) - lw(obj + kKdOutCount) < 3) {
        set(2, 1);
        return;
    }

    setu(4, entry_a);
    call(f_00144868, 0x00140F08u);

    setu(4, entry_b);
    frame.release_for_tailcall();
    f_00144868();
}

// 0x00141310: DemoDerbyMasterInitSlots(obj)
void decomp_00141310(void) {
    Frame frame(0x30);
    const uint32_t base = reg(4) + 0x2Cu;
    for (uint32_t i = 0; i < battle_layout::kRaceMasterSlots; ++i) {
        setu(4, base + i * 8u);
        call(f_00144AB0, 0x00141334u + (i % 10u) * 8u);
    }
    set(2, 0);
}

// 0x00141430: DemoDerbyMasterReset(obj)
void decomp_00141430(void) {
    Frame frame(0x40);
    const uint32_t obj = reg(4);
    const int32_t num_cars = lw(obj + 12);
    for (int32_t i = 0; i < num_cars; ++i) {
        setu(4, lwu(obj + 8) + static_cast<uint32_t>(i) * 16u);
        setu(5, lwu(obj + 32));
        call(f_00141660, 0x0014146Cu);
    }
    sw(obj + 16, 0u);
    sw(obj + 24, lwu(obj + 28));
    sw(obj + 20, 0u);

    const uint32_t base = obj + 0x2Cu;
    for (uint32_t i = 0; i < battle_layout::kRaceMasterSlots; ++i) {
        setu(4, base + i * 8u);
        call(f_00144AB0, 0x001414A4u + (i % 10u) * 8u);
    }
    set(2, 0);
}

// 0x001415E8: DemoDerbyMasterDtor(obj, flags)
void decomp_001415E8(void) {
    Frame frame(0x30);
    const uint32_t obj = reg(4);
    const uint32_t flags = reg(5);
    sw(obj, eod::race_trailer_chain::kVtableDemoDerbyMaster);
    setu(4, lwu(obj + 40));
    call(f_0012DC30, 0x00141614u);
    sw(obj + 40, 0u);

    setu(4, obj);
    setu(5, flags);
    frame.release_for_tailcall();
    f_00141B08();
}

// 0x001418C0: DemoDerbyMasterReset2(obj)
void decomp_001418C0(void) {
    Frame frame(0x30);
    const uint32_t obj = reg(4);
    const int32_t num_cars = lw(obj + 12);
    for (int32_t i = 0; i < num_cars; ++i) {
        setu(4, lwu(obj + 8) + static_cast<uint32_t>(i) * 16u);
        setu(5, lwu(obj + 32));
        call(f_00141660, 0x001418FCu);
    }
    const uint32_t init_alive = lwu(obj + 28);
    sw(obj + 16, 0u);
    sw(obj + 24, init_alive);
    sw(obj + 20, 0u);
    setu(2, init_alive);
}

// 0x00141930: DemoDerbyMasterUpdate(obj)
void decomp_00141930(void) {
    Frame frame(0x50);
    update_race_master_common(reg(4), false);
}

// 0x00141AA8: DemoDerbyMasterOnHit(obj, a1, car_idx)
void decomp_00141AA8(void) {
    Frame frame(0x40);
    const uint32_t obj = reg(4);
    const uint32_t a1 = reg(5);
    const uint32_t car_idx = reg(6);
    setu(4, car_idx);
    call(f_00179A08, 0x00141AD0u);
    const uint32_t car = reg(2);

    setu(4, lwu(kRaceBound));
    setu(5, a1);
    setu(6, car_idx);
    setu(7, lwu(obj + 12));
    setu(8, car + 0x224u);
    call(f_001511F0, 0x00141AECu);
}

// 0x00141B08: RaceMasterBaseDtor(obj, flags)
void decomp_00141B08(void) {
    Frame frame(0x40);
    const uint32_t obj = reg(4);
    const uint32_t flags = reg(5);
    sw(obj, eod::race_trailer_chain::kVtableRaceMasterBase);
    const uint32_t slots = lwu(obj + 8);
    if (slots != 0u) {
        setu(4, slots);
        call(f_0012DC38, 0x00141B40u);
    }
    const uint32_t bound = lwu(kRaceBound);
    if (bound != 0u) {
        setu(4, bound);
        call(f_0012DC30, 0x00141B58u);
        sw(kRaceBound, 0u);
    }
    setu(4, obj);
    setu(5, flags);
    frame.release_for_tailcall();
    f_001DA9C8();
}

// ============================================================================
// Group B: TrailerMaster (0x00174710..0x00175190)
// ============================================================================

// 0x00174710: TrailerMasterCtor(session) -> TrailerMaster*
void decomp_00174710(void) {
    Frame frame(0x220);
    const uint32_t session = reg(4);
    const uint32_t sp = sp_addr();

    set(4, eod::race_trailer_chain::kSizeTrailerMaster);
    setu(5, 0x003F8A50u); // "TrailerMaster"
    call(f_0012E870, 0x00174734u);
    const uint32_t obj = reg(2);

    const uint32_t total_slots = lwu(session + battle_layout::setup_off(2444));
    sw(obj + 8, total_slots);
    sw(obj, eod::race_trailer_chain::kVtableTrailerMaster);
    sw(obj + kTmLeader, static_cast<uint32_t>(-1));
    sw(obj + 4, static_cast<uint32_t>(-1));

    call(f_00120C50, 0x0017475Cu);
    if (sreg(2) > 0) {
        setu(4, sp);
        call(f_00120D10, 0x0017476Cu);
        const int32_t count = lw(sp + 480);
        for (int32_t i = 0; i < count; ++i) {
            const uint32_t item = sp + static_cast<uint32_t>(i) * 16u;
            if (lw(item + 4) == 1) {
                sw(obj + kTmLeader, lwu(item));
            }
        }
    }

    sw(obj + kTmMode, 0u);
    setu(4, obj);
    call(f_001747D8, 0x001747C0u);
    setu(2, obj);
}

// 0x001747D8: TrailerMasterReset(master)
void decomp_001747D8(void) {
    const uint32_t master = reg(4);
    const int32_t total = lw(master + 8);
    for (int32_t i = 0; i < total; ++i) {
        const uint32_t entry = master + 0xCu + static_cast<uint32_t>(i) * 0x1Cu;
        sw(entry + 4, 0u);
        sw(entry + 8, static_cast<uint32_t>(-1));
        sw(entry + 12, static_cast<uint32_t>(-1));
        sw(entry + 20, 0u);
        sw(entry, 1u);
    }
    sw(master + kTmFinished, 0u);
    sw(master + kTmRank, 1u);
    sw(master + kTmActive, 0u);
    set(2, 1);
}

// 0x00174860: TrailerMasterBuildResults(master, results_out)
void decomp_00174860(void) {
    Frame frame(0x80);
    const uint32_t master = reg(4);
    const uint32_t out = reg(5);

    setu(4, out);
    set(5, 0);
    set(6, static_cast<int32_t>(battle_layout::kResultsBytes)); // native 0x100 (20 cars)
    call(f_003A5FD0, 0x00174888u);

    if (lwu(master + kTmActive) == 0u) {
        sw(out + 12, 0u);
        sw(out, 0u);
        sw(out + 4, 0u);
        setu(2, out);
        return;
    }

    const int32_t total_raw = lw(master + 8);
    const int32_t out_cap = static_cast<int32_t>(battle_layout::kMaxCars);  // as many records as kResultsBytes holds: at 20 every car past them had no place
    sw(out, static_cast<uint32_t>(total_raw > out_cap ? out_cap : total_raw));
    call(f_0012A270, 0x001748A0u);
    sw(out + 4, reg(2));
    sb(out + 8, 0u);
    sw(out + 12, lwu(master + kTmFinished));

    int32_t num_cars = lw(master + 4);
    if (num_cars < 0) num_cars = 0;
    std::vector<uint8_t> used(static_cast<size_t>(num_cars), 0u);

    for (int32_t rank = 0; rank < num_cars; ++rank) {
        int32_t best = -1;
        for (int32_t idx = 0; idx < num_cars; ++idx) {
            if (used[static_cast<size_t>(idx)] != 0u) continue;
            if (best == -1) {
                best = idx;
                continue;
            }
            const uint32_t e_best = master + 0x10u + static_cast<uint32_t>(best) * 0x1Cu;
            const uint32_t e_cur = master + 0x10u + static_cast<uint32_t>(idx) * 0x1Cu;
            const int32_t prog_best = lw(e_best);
            const int32_t prog_cur = lw(e_cur);
            if (prog_best < prog_cur) {
                best = idx;
            } else if (prog_cur == prog_best) {
                const int32_t time_best = lw(e_best + 4);
                const int32_t time_cur = lw(e_cur + 4);
                if (time_best == -1 || (time_cur != -1 && time_cur < time_best)) {
                    best = idx;
                }
            }
        }
        if (best >= 0 && best < out_cap)
            sw(out + 0x10u + static_cast<uint32_t>(best) * 0xCu, static_cast<uint32_t>(rank + 1));
        if (best >= 0) used[static_cast<size_t>(best)] = 1u;
    }

    const int32_t total = total_raw > out_cap ? out_cap : total_raw;
    uint32_t last_write = 0u;
    if (num_cars < total) {
        for (int32_t i = num_cars; i < total; ++i) {
            last_write = out + 0x18u + static_cast<uint32_t>(i) * 0xCu;
            sw(last_write, 1u);
        }
        setu(2, last_write);
    } else {
        set(2, 0);
    }
}

// 0x00174A98: TrailerMasterIsPlayerActiveOrRanked(master, slot) -> bool
void decomp_00174A98(void) {
    Frame frame(0x40);
    const uint32_t master = reg(4);
    const int32_t slot = sreg(5);
    if (slot >= lw(master + 4)) {
        set(2, 0);
        return;
    }

    call(f_001DA5D8, 0x00174ACCu);
    int32_t res = 0;
    if (reg(2) != 0u) {
        const uint32_t vt = lwu(master);
        setu(4, master);
        set(5, slot);
        icall(lwu(vt + 36), 0x00174AE4u);
        if (reg(2) != 0u) {
            set(2, 0);
            return;
        }
        const uint32_t entry = master + static_cast<uint32_t>(slot) * 0x1Cu;
        const uint32_t finish_rank = lwu(entry + 20);
        res = ((~finish_rank) == 0u) ? 1 : 0;
    }
    set(2, res);
}

// 0x00174B20: TrailerMasterIsPlayerVariant(master, slot) -> bool
void decomp_00174B20(void) {
    Frame frame(0x20);
    const uint32_t master = reg(4);
    const int32_t slot = sreg(5);
    if (slot >= lw(master + 4)) {
        set(2, 0);
        return;
    }
    set(4, slot);
    call(f_00213238, 0x00174B4Cu);
    const uint32_t car = reg(2);
    set(2, (lw(car + 284) == lw(master + kTmLeader)) ? 1 : 0);
}

// 0x00174BC0: TrailerMasterOnCollision(master, car_a, car_b)
void decomp_00174BC0(void) {
    Frame frame(0x40);
    const uint32_t master = reg(4);
    if (lwu(master + kTmActive) == 0u) {
        set(2, 0);
        return;
    }
    const uint32_t finished = lwu(master + kTmFinished);
    if (finished != 0u) {
        setu(2, finished);
        return;
    }
    const uint32_t idx_a = lwu(reg(5) + 476);
    const uint32_t idx_b = lwu(reg(6) + 476);
    setu(4, master);
    setu(5, idx_a);
    setu(6, idx_b);
    call(f_00175190, 0x00174C04u);

    setu(4, master);
    setu(5, idx_b);
    setu(6, idx_a);
    frame.release_for_tailcall();
    f_00175190();
}

// 0x00174C40: TrailerMasterUpdateHudToast(master, slot)
void decomp_00174C40(void) {
    Frame frame(0xA0);
    const uint32_t master = reg(4);
    const uint32_t slot = reg(5);
    const uint32_t sp = sp_addr();

    setu(4, slot);
    call(f_002112E8, 0x00174C58u);
    const uint32_t idx = reg(2);
    const uint32_t entry = master + idx * 0x1Cu;
    const int32_t finish_ord = lw(entry + 20);

    if (finish_ord == -1) {
        setu(4, 0x003F8A38u);
        set(5, 13);
        call(f_0011C7B0, 0x00174D14u);
    } else {
        if (finish_ord == 1) {
            copy64(sp, 0x003F89F8u);
            sw(sp + 8, lwu(0x003F8A00u));
            copy64(sp + 64, 0x003F8A08u);
            sh(sp + 72, lhu(0x003F8A10u));
        } else {
            copy64(sp, 0x003F8A18u);
            sw(sp + 8, lwu(0x003F8A20u));
            sh(sp + 12, lhu(0x003F8A24u));
            copy64(sp + 64, 0x003F8A28u);
            sb(sp + 72, lbu(0x003F8A30u));
        }
        setu(4, sp);
        set(5, 13);
        call(f_0011C7B0, 0x00174CF0u);

        setu(4, sp + 64);
        set(5, 14);
        call(f_0011C7B0, 0x00174CFCu);
    }
    set(2, 1);
}

// 0x00174D28: TrailerMasterDrawEggHud(master, slot)
void decomp_00174D28(void) {
    Frame frame(0x20);
    const uint32_t master = reg(4);
    setu(4, reg(5));
    call(f_002112E8, 0x00174D40u);
    const uint32_t entry = master + reg(2) * 0x1Cu;
    const int32_t total = lw(entry + 16) + lw(entry + 32);

    g_ee.fpr[12].u = 0x3F800000u; // 1.0f
    setu(4, 0x003F89F0u);
    set(5, total);
    set(6, 0);
    set(7, 3);
    frame.release_for_tailcall();
    f_0011DF78();
}

// 0x00174DB8: TrailerMasterUpdate(master)
void decomp_00174DB8(void) {
    Frame frame(0x70);
    const uint32_t master = reg(4);
    if (lwu(master + kTmActive) == 0u) {
        set(2, 0);
        return;
    }
    const uint32_t finished = lwu(master + kTmFinished);
    if (finished != 0u) {
        setu(2, finished);
        return;
    }

    const int32_t num_cars = lw(master + 4);
    int32_t any_alive = 0;

    if (num_cars <= 0) {
        if (any_alive != 0) {
            set(2, num_cars);
            return;
        }
        sw(master + kTmFinished, 1u);
        setu(4, master);
        frame.release_for_tailcall();
        f_00174FD8();
        return;
    }

    for (int32_t i = 0; i < num_cars; ++i) {
        const uint32_t stride_off = static_cast<uint32_t>(i) * 0x1Cu;
        if (lwu(master + kTmMode) == 0u) {
            const uint32_t hits_ptr = master + 0x20u + stride_off;
            const int32_t lap_hits = lw(hits_ptr);
            if (lap_hits > 0 && lw(kFrameTick) >= lw(master + stride_off + 36)) {
                const uint32_t score_ptr = master + 0x10u + stride_off;
                sw(score_ptr, static_cast<uint32_t>(lw(score_ptr) + lap_hits));
                sw(hits_ptr, 0u);
            }
        }

        const uint32_t active_ptr = master + 0xCu + stride_off;
        if (lwu(active_ptr) == 0u) continue;

        set(4, i);
        call(f_001DB300, 0x00174E84u);
        if (reg(2) != 0u) {
            setu(4, master);
            set(5, i);
            call(f_00175150, 0x00174E94u);
            set(4, i);
            call(f_001DB2D8, 0x00174E9Cu);
            const uint32_t partner_slot = reg(2);
            const uint32_t part_entry = master + partner_slot * 0x1Cu;
            const int32_t cur_tick = lw(kFrameTick);
            if (cur_tick < lw(part_entry + 28)) {
                const uint32_t atk_slot = lwu(part_entry + 24);
                const uint32_t atk_off = atk_slot * 0x1Cu;
                sw(master + atk_off + 36, static_cast<uint32_t>(cur_tick + 0x77));
                const uint32_t atk_hits = master + 0x20u + atk_off;
                sw(atk_hits, static_cast<uint32_t>(lw(atk_hits) + 1));
            }
        } else {
            set(4, i);
            call(f_001BC328, 0x00174EF0u);
            if (reg(2) != 0u) {
                setu(4, master);
                set(5, i);
                call(f_00175150, 0x00174F00u);
                if (lwu(master + kTmMode) == 0u) {
                    const uint32_t score_ptr = master + 0x10u + stride_off;
                    const uint32_t entry = master + stride_off;
                    sw(score_ptr, static_cast<uint32_t>(lw(score_ptr) + 1));
                    const uint32_t rank = lwu(master + kTmRank);
                    sw(entry + 20, rank);
                    if (rank == 1u) {
                        sw(score_ptr, static_cast<uint32_t>(lw(score_ptr) + 1));
                    }
                }
                sw(master + kTmRank, static_cast<uint32_t>(lw(master + kTmRank) + 1));
            } else {
                any_alive = 1;
            }
        }
    }

    if (any_alive != 0) {
        set(2, 0);
        return;
    }
    sw(master + kTmFinished, 1u);
    setu(4, master);
    frame.release_for_tailcall();
    f_00174FD8();
}

// 0x00174FC0: TrailerMasterDtor(master, flags)
void decomp_00174FC0(void) {
    sw(reg(4), eod::race_trailer_chain::kVtableTrailerMaster);
    f_001DA9C8();
}

// 0x00174FD8: TrailerMasterSortStandings(master)
void decomp_00174FD8(void) {
    Frame frame(0xA0);
    const uint32_t master = reg(4);

    const uint32_t mode_flag = lwu(master + kTmMode);
    if (mode_flag != 0u) {
        setu(2, mode_flag);
        return;
    }

    const int32_t num_cars = lw(master + 4);
    std::vector<int32_t> laps(num_cars > 0 ? static_cast<size_t>(num_cars) : 0u, 0);
    int32_t any_finished = 0;
    for (int32_t i = 0; i < num_cars; ++i) {
        set(4, i);
        call(f_001BC2C0, 0x00175020u);
        laps[static_cast<size_t>(i)] = sreg(2);
        if (lwu(master + 0x14u + static_cast<uint32_t>(i) * 0x1Cu) == 1u) {
            any_finished = 1;
        }
    }

    if (any_finished == 0) {
        int32_t winner = -1;
        for (int32_t i = 0; i < num_cars; ++i) {
            if (lwu(master + 0xCu + static_cast<uint32_t>(i) * 0x1Cu) == 0u) continue;
            if (winner == -1 ||
                laps[static_cast<size_t>(winner)] < laps[static_cast<size_t>(i)]) {
                winner = i;
            }
        }
        if (winner != -1) {
            const uint32_t w_score = master + 0x10u + static_cast<uint32_t>(winner) * 0x1Cu;
            sw(w_score, static_cast<uint32_t>(lw(w_score) + 1));
        }
    }

    const int32_t num_cars_end = lw(master + 4);
    for (int32_t i = 0; i < num_cars_end; ++i) {
        const uint32_t off = static_cast<uint32_t>(i) * 0x1Cu;
        if (lwu(master + 0xCu + off) != 0u) {
            const uint32_t score = master + 0x10u + off;
            sw(score, static_cast<uint32_t>(lw(score) + 1));
        }
    }
    set(2, (num_cars_end <= 0) ? num_cars_end : 0x1C);
}

// 0x00175150: TrailerMasterOnLap(master, slot)
void decomp_00175150(void) {
    const uint32_t master = reg(4);
    const uint32_t slot = reg(5);
    const uint32_t off = slot * 0x1Cu;
    const uint32_t entry = master + off;
    sw(entry + 12, 0u);
    if (lwu(master + kTmMode) == 0u) {
        const uint32_t score_ptr = master + 0x10u + off;
        const int32_t new_score = lw(score_ptr) + lw(entry + 32);
        sw(score_ptr, static_cast<uint32_t>(new_score));
        set(2, new_score);
    } else {
        setu(2, entry);
    }
}

// 0x00175190: TrailerMasterOnHit(master, victim_slot, other_slot)
void decomp_00175190(void) {
    Frame frame(0x30);
    const uint32_t master = reg(4);
    const int32_t victim_slot = sreg(5);
    int32_t attacker_slot = sreg(6);

    if (attacker_slot >= lw(master + 4)) {
        set(4, attacker_slot);
        call(f_001DB2B0, 0x001751C0u);
        attacker_slot = sreg(2);
    }

    const uint32_t atk_entry = master + static_cast<uint32_t>(attacker_slot) * 0x1Cu;
    if (lwu(atk_entry + 12) == 0u || attacker_slot == victim_slot) {
        setu(2, atk_entry);
        return;
    }

    const uint32_t vic_entry = master + static_cast<uint32_t>(victim_slot) * 0x1Cu;
    sw(vic_entry + 24, static_cast<uint32_t>(attacker_slot));
    sw(vic_entry + 28, static_cast<uint32_t>(lw(kFrameTick) + 0xEF));
    setu(2, vic_entry);
}

// ============================================================================
// Group C: Spring-Damper Tether & TrailerCar Chain/Hitch Detach/Reglue
// ============================================================================

// 0x001AD7F8: SpringDamperTetherStep(tether)
void decomp_001AD7F8(void) {
    Frame frame(0xD0);
    const uint32_t tether = reg(4);
    const uint32_t sp = sp_addr();

    setu(4, lwu(tether + 52));
    setu(5, sp);
    setu(6, tether + 16u);
    call(f_0017AD98, 0x001AD820u);

    const uint32_t body_b = lwu(tether + 12);
    if (body_b != 0u) {
        setu(4, body_b);
        setu(5, sp + 16u);
        setu(6, tether);
        call(f_0017AD98, 0x001AD834u);
    } else {
        copy_vec3(sp + 16u, tether);
    }

    const float ax = bf(lwu(sp));
    const float ay = bf(lwu(sp + 4));
    const float az = bf(lwu(sp + 8));
    const float bx = bf(lwu(sp + 16));
    const float by = bf(lwu(sp + 20));
    const float bz = bf(lwu(sp + 24));

    const float dx = fsub_ps2(bx, ax);
    const float dy = fsub_ps2(by, ay);
    const float dz = fsub_ps2(bz, az);

    const float rest = bf(lwu(tether + 40));
    float dsq = fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dy, dy));
    dsq = fadd_ps2(dsq, fmul_ps2(dz, dz));
    const float dist = fsqrt_ps2(dsq);

    sw(sp + 32, fb(dx));
    sw(sp + 36, fb(dy));
    sw(sp + 40, fb(dz));

    const float planar_sq = fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dz, dz));
    const float planar = fsqrt_ps2(planar_sq);
    sw(tether + 44, fb(fsub_ps2(dist, rest)));
    sw(tether + 48, fb(planar));

    if (!fcmp_lt(bf(0x3A83126Fu), dist)) return;
    const float brk = bf(lwu(tether + 36));
    if (!fcmp_lt(dist, fadd_ps2(rest, brk))) return;

    const float inv_dist = fdiv_ps2(1.0f, dist);
    sw(sp + 80, 0u);
    sw(sp + 84, 0u);
    sw(sp + 88, 0u);
    const float nx = fmul_ps2(dx, inv_dist);
    const float ny = fmul_ps2(dy, inv_dist);
    const float nz = fmul_ps2(dz, inv_dist);
    sw(sp + 64, fb(nx));
    sw(sp + 68, fb(ny));
    sw(sp + 72, fb(nz));

    setu(4, lwu(tether + 52));
    setu(5, sp + 0x60u);
    setu(6, sp);
    call(f_0017D770, 0x001AD91Cu);

    const uint32_t body_b2 = lwu(tether + 12);
    if (body_b2 != 0u) {
        setu(4, body_b2);
        setu(5, sp + 0x70u);
        setu(6, sp + 0x10u);
        call(f_0017D770, 0x001AD930u);
    } else {
        sw(sp + 112, 0u);
        sw(sp + 116, 0u);
        sw(sp + 120, 0u);
    }

    const float rvx = fsub_ps2(bf(lwu(sp + 112)), bf(lwu(sp + 96)));
    const float rvy = fsub_ps2(bf(lwu(sp + 116)), bf(lwu(sp + 100)));
    const float rvz = fsub_ps2(bf(lwu(sp + 120)), bf(lwu(sp + 104)));
    sw(sp + 128, fb(rvx));
    sw(sp + 132, fb(rvy));
    sw(sp + 136, fb(rvz));

    const float damp = bf(lwu(tether + 32));
    float fx = fmul_ps2(rvx, damp);
    float fy = fmul_ps2(rvy, damp);
    float fz = fmul_ps2(rvz, damp);
    sw(sp + 80, fb(fx));
    sw(sp + 84, fb(fy));
    sw(sp + 88, fb(fz));

    const float cur_rest = bf(lwu(tether + 40));
    if (fcmp_lt(cur_rest, dist)) {
        const float stretch = fsub_ps2(dist, cur_rest);
        const float k = bf(lwu(tether + 28));
        const float spr = fmul_ps2(stretch, k);
        fx = fadd_ps2(fx, fmul_ps2(bf(lwu(sp + 64)), spr));
        fy = fadd_ps2(fy, fmul_ps2(bf(lwu(sp + 68)), spr));
        fz = fadd_ps2(fz, fmul_ps2(bf(lwu(sp + 72)), spr));
        sw(sp + 80, fb(fx));
        sw(sp + 84, fb(fy));
        sw(sp + 88, fb(fz));
    }

    const uint32_t impulse_ptr = sp + 0x50u;
    setu(4, lwu(tether + 52));
    setu(5, impulse_ptr);
    setu(6, sp);
    call(f_0017B708, 0x001AD9ECu);

    const uint32_t body_b3 = lwu(tether + 12);
    if (body_b3 != 0u) {
        sw(sp + 80, lwu(sp + 80) ^ 0x80000000u);
        sw(sp + 84, lwu(sp + 84) ^ 0x80000000u);
        sw(sp + 88, lwu(sp + 88) ^ 0x80000000u);
        setu(4, body_b3);
        setu(5, impulse_ptr);
        setu(6, sp);
        call(f_0017B708, 0x001ADA24u);
    }
}

// 0x001AE188: TetherConstraintInitTwoBody(tether, anchor_a, body_b, anchor_b, f12=k, f13=margin)
void decomp_001AE188(void) {
    Frame frame(0x90);
    const uint32_t tether = reg(4);
    const uint32_t anchor_a = reg(5);
    const uint32_t body_b = reg(6);
    const uint32_t anchor_b = reg(7);
    const float k = g_ee.fpr[12].f;
    const float margin = g_ee.fpr[13].f;
    const uint32_t sp = sp_addr();

    setu(4, lwu(tether + 52));
    setu(5, sp);
    setu(6, anchor_a);
    call(f_0017AD98, 0x001AE1D0u);

    if (body_b != 0u) {
        setu(4, body_b);
        setu(5, sp + 0x10u);
        setu(6, anchor_b);
        call(f_0017AD98, 0x001AE1E4u);
    } else {
        copy_vec3(sp + 16u, anchor_b);
    }

    const float dx = fsub_ps2(bf(lwu(sp + 16)), bf(lwu(sp)));
    const float dy = fsub_ps2(bf(lwu(sp + 20)), bf(lwu(sp + 4)));
    const float dz = fsub_ps2(bf(lwu(sp + 24)), bf(lwu(sp + 8)));
    float dsq = fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dy, dy));
    dsq = fadd_ps2(dsq, fmul_ps2(dz, dz));
    const float rest = fsqrt_ps2(dsq);
    const float damp = fmul_ps2(k, bf(0x3B03126Fu));

    copy_vec3(tether, anchor_b);
    sw(tether + 12, body_b);
    copy_vec3(tether + 16, anchor_a);
    sw(tether + 36, fb(margin));
    sw(tether + 32, fb(damp));
    sw(tether + 40, fb(rest));
    sw(tether + 44, 0u);
    sw(sp + 32, fb(dx));
    sw(sp + 36, fb(dy));
    sw(sp + 40, fb(dz));
    sw(tether + 28, fb(k));
    set64(2, ld(anchor_a));
}

// 0x001AE2C8: TetherConstraintInitSingle(tether, anchor_a, frame_obj, f12=k, f13=margin)
void decomp_001AE2C8(void) {
    Frame frame(0x70);
    const uint32_t tether = reg(4);
    const uint32_t anchor_a = reg(5);
    const uint32_t frame_obj = reg(6);
    const float k = g_ee.fpr[12].f;
    const float margin = g_ee.fpr[13].f;
    const uint32_t sp = sp_addr();

    setu(4, lwu(tether + 52));
    setu(5, sp);
    setu(6, anchor_a);
    call(f_0017AD98, 0x001AE308u);

    if (frame_obj != 0u) {
        const uint32_t m = frame_obj + 0x64u;
        const uint32_t p = frame_obj + 0x88u;
        const float vx = fsub_ps2(bf(lwu(sp)), bf(lwu(p)));
        const float vy = fsub_ps2(bf(lwu(sp + 4)), bf(lwu(p + 4)));
        const float vz = fsub_ps2(bf(lwu(sp + 8)), bf(lwu(p + 8)));

        float rx = fadd_ps2(fmul_ps2(vx, bf(lwu(m))), fmul_ps2(vy, bf(lwu(m + 4))));
        rx = fadd_ps2(rx, fmul_ps2(vz, bf(lwu(m + 8))));
        float ry = fadd_ps2(fmul_ps2(vx, bf(lwu(m + 12))), fmul_ps2(vy, bf(lwu(m + 16))));
        ry = fadd_ps2(ry, fmul_ps2(vz, bf(lwu(m + 20))));
        float rz = fadd_ps2(fmul_ps2(vx, bf(lwu(m + 24))), fmul_ps2(vy, bf(lwu(m + 28))));
        rz = fadd_ps2(rz, fmul_ps2(vz, bf(lwu(m + 32))));

        sw(sp + 16, fb(rx));
        sw(sp + 20, fb(ry));
        sw(sp + 24, fb(rz));
    } else {
        copy_vec3(sp + 16u, sp);
    }

    const float damp = fmul_ps2(k, bf(0x3B03126Fu));
    sw(tether + 40, 0u);
    sw(tether + 44, 0u);
    copy_vec3(tether, sp + 16u);
    sw(tether + 12, frame_obj);
    copy_vec3(tether + 16, anchor_a);
    sw(tether + 36, fb(margin));
    sw(tether + 28, fb(k));
    sw(tether + 32, fb(damp));
    set64(2, ld(anchor_a));
}

// Helper shared between TrailerCarSetupTether (0x001DAE68) and TrailerCarReglueToPartner (0x001DBCD8)
void position_and_bind_tether_partner(uint32_t car, uint32_t sp, uint32_t call_ra) {
    const float sx = fsub_ps2(fsub_ps2(bf(lwu(car + 7248)), bf(lwu(car + 7236))), bf(lwu(car + 40)));
    const float sy = fsub_ps2(fsub_ps2(bf(lwu(car + 7252)), bf(lwu(car + 7240))), bf(lwu(car + 44)));
    float sz = fsub_ps2(fsub_ps2(bf(lwu(car + 7256)), bf(lwu(car + 7244))), bf(lwu(car + 48)));
    if (lwu(car + 7272) != 0u) {
        sz = fsub_ps2(sz, 2.0f);
    }
    sw(sp, fb(sx));
    sw(sp + 4, fb(sy));
    sw(sp + 8, fb(sz));

    const uint32_t partner = lwu(car + 7260);
    const uint32_t pm = partner + 0x34u;
    const uint32_t pp = partner + 0x58u;
    sh(sp + 80, static_cast<uint16_t>(-1));

    float wx = fadd_ps2(fmul_ps2(sx, bf(lwu(pm))), fmul_ps2(sy, bf(lwu(pm + 12))));
    wx = fadd_ps2(wx, fmul_ps2(sz, bf(lwu(pm + 24))));
    wx = fadd_ps2(wx, bf(lwu(pp)));
    float wy = fadd_ps2(fmul_ps2(sx, bf(lwu(pm + 4))), fmul_ps2(sy, bf(lwu(pm + 16))));
    wy = fadd_ps2(wy, fmul_ps2(sz, bf(lwu(pm + 28))));
    wy = fadd_ps2(wy, bf(lwu(pp + 4)));
    float wz = fadd_ps2(fmul_ps2(sx, bf(lwu(pm + 8))), fmul_ps2(sy, bf(lwu(pm + 20))));
    wz = fadd_ps2(wz, fmul_ps2(sz, bf(lwu(pm + 32))));
    wz = fadd_ps2(wz, bf(lwu(pp + 8)));

    sw(sp + 52, fb(wx));
    sw(sp + 56, fb(wy));
    sw(sp + 60, fb(wz));

    for (uint32_t off = 0; off < 32u; off += 8u) {
        copy64(sp + 16u + off, pm + off);
    }
    sw(sp + 48, lwu(partner + 84));

    const uint32_t car_fwd = car + 0x7Cu;
    const uint32_t part_up = partner + 0x104u;
    float dot = fmul_ps2(bf(lwu(partner + 260)), bf(lwu(car + 124)));
    dot = fadd_ps2(dot, fmul_ps2(bf(lwu(part_up + 4)), bf(lwu(car_fwd + 4))));
    dot = fadd_ps2(dot, fmul_ps2(bf(lwu(part_up + 8)), bf(lwu(car_fwd + 8))));

    sw(sp + 64, fb(fmul_ps2(bf(lwu(sp + 40)), dot)));
    sw(sp + 68, fb(fmul_ps2(bf(lwu(sp + 44)), dot)));
    sw(sp + 72, fb(fmul_ps2(bf(lwu(sp + 48)), dot)));
    sh(sp + 80, lhu(partner + 148));

    const uint32_t vt = lwu(car + 152);
    setu(4, car);
    setu(5, sp + 0x10u);
    icall(lwu(vt + 80), call_ra);
}

void attach_tether_constraint(uint32_t car, uint32_t sp, uint32_t ra_single, uint32_t ra_two) {
    const uint32_t tether = car + 0x1C0Cu;
    sw(tether + 52, car);
    sw(sp + 96, fb(fadd_ps2(bf(lwu(car + 7236)), bf(lwu(car + 40)))));
    sw(sp + 100, fb(fadd_ps2(bf(lwu(car + 7240)), bf(lwu(car + 44)))));
    sw(sp + 104, fb(fadd_ps2(bf(lwu(car + 7244)), bf(lwu(car + 48)))));

    g_ee.fpr[12].u = eod::race_trailer_chain::kTetherStiffnessBits;
    setu(4, tether);
    setu(5, sp + 0x60u);
    setu(6, lwu(car + 7260));
    if (lwu(car + 7272) == 0u) {
        g_ee.fpr[13].u = eod::race_trailer_chain::kTrailerBreakMarginBits;
        call(f_001AE2C8, ra_single);
    } else {
        setu(7, car + 0x1C50u);
        g_ee.fpr[13].u = eod::race_trailer_chain::kChainBreakMarginBits;
        call(f_001AE188, ra_two);
    }
}

// 0x001DAE68: TrailerCarSetupTether(slot_idx)
void decomp_001DAE68(void) {
    Frame frame(0xC0);
    const uint32_t slot_idx = reg(4);
    if (slot_idx >= battle_layout::kMaxCars || slot_idx >= lwu(0x003CF1F8u)) return;
    const uint32_t car = lwu(kTrailerCars + (slot_idx << 2));
    if (!car) return;
    const uint32_t sp = sp_addr();

    setu(4, car);
    call(f_0018AA90, 0x001DAEA0u);

    position_and_bind_tether_partner(car, sp, 0x001DB070u);
    attach_tether_constraint(car, sp, 0x001DB0D4u, 0x001DB130u);

    setu(4, car);
    call(f_0018AA88, 0x001DB138u);
}

// 0x001DB2B0: TrailerCarGetPartnerSlot(car_slot) -> partner_participant_idx
void decomp_001DB2B0(void) {
    Frame frame(0x10);
    call(f_00179A08, 0x001DB2C0u);
    const uint32_t partner = lwu(reg(2) + 7260);
    setu(2, lwu(partner + 476));
}

// 0x001DB2D8: TrailerCarToGlobalParticipantSlot(trailer_idx) -> participant_idx
void decomp_001DB2D8(void) {
    Frame frame(0x20);
    const uint32_t idx = reg(4);
    call(f_001BC348, 0x001DB2ECu);
    set(2, sreg(2) + static_cast<int32_t>(idx));
}

// 0x001DB300: TrailerCarIsHitchBroken(trailer_idx) -> bool
void decomp_001DB300(void) {
    Frame frame(0x20);
    const uint32_t idx = reg(4);
    call(f_001BC348, 0x001DB314u);
    set(4, sreg(2) + static_cast<int32_t>(idx));
    call(f_00179A08, 0x001DB31Cu);
    setu(2, lwu(reg(2) + 7268));
}

// 0x001DB360: TrailerCarBreakHitch(trailer_car)
void decomp_001DB360(void) {
    Frame frame(0x10);
    const uint32_t car = reg(4);
    sw(car + 7268, 1u);
    const uint32_t partner = lwu(car + 7260);
    const uint32_t comp = lwu(partner + 608);
    const uint32_t vt = lwu(comp);
    setu(4, comp);
    set(5, -1);
    icall(lwu(vt + 52), 0x001DB388u);
}

// 0x001DB438: TrailerCarStep(trailer_car)
void decomp_001DB438(void) {
    Frame frame(0xD0);
    const uint32_t car = reg(4);
    const uint32_t sp = sp_addr();

    const uint32_t partner = lwu(car + 7260);
    const float dz = fsub_ps2(bf(lwu(car + 272)), bf(lwu(partner + 272)));
    const float dx = fsub_ps2(bf(lwu(car + 276)), bf(lwu(partner + 276)));
    const float dy = fsub_ps2(bf(lwu(car + 280)), bf(lwu(partner + 280)));

    sw(sp + 16, fb(dz));
    sw(sp + 20, fb(dx));
    sw(sp + 24, fb(dy));
    sw(sp + 4, fb(fmul_ps2(dx, bf(0xC57E7BFFu))));
    sw(sp, 0u);
    sw(sp + 8, 0u);

    setu(4, car);
    setu(5, sp);
    call(f_0017D860, 0x001DB4B4u);

    if (lwu(car + 7272) == 0u) {
        g_ee.fpr[12].u = (lwu(car + 7268) == 0u) ? 0u : 0x3E800000u;
        setu(4, car);
        call(f_0018AA80, 0x001DB4DCu);
    } else {
        const uint32_t part2 = lwu(car + 7260);
        const float vx = fsub_ps2(bf(lwu(part2 + 136)), bf(lwu(car + 136)));
        const float vy = fsub_ps2(bf(lwu(part2 + 140)), bf(lwu(car + 140)));
        const float vz = fsub_ps2(bf(lwu(part2 + 144)), bf(lwu(car + 144)));
        const uint32_t m = car + 0x64u;

        float lhz = fadd_ps2(fmul_ps2(vx, bf(lwu(m + 24))), fmul_ps2(vy, bf(lwu(m + 28))));
        lhz = fadd_ps2(lhz, fmul_ps2(vz, bf(lwu(m + 32))));
        float lhx = fadd_ps2(fmul_ps2(vx, bf(lwu(m))), fmul_ps2(vy, bf(lwu(m + 4))));
        lhx = fadd_ps2(lhx, fmul_ps2(vz, bf(lwu(m + 8))));
        float lhy = fadd_ps2(fmul_ps2(vx, bf(lwu(m + 12))), fmul_ps2(vy, bf(lwu(m + 16))));
        lhy = fadd_ps2(lhy, fmul_ps2(vz, bf(lwu(m + 20))));

        sw(sp, fb(lhx));
        sw(sp + 4, fb(lhy));
        sw(sp + 8, fb(lhz));

        const float steer_p = fmul_ps2(lhx, bf(0x3E4CCCCDu));
        const float spd_err = fsub_ps2(bf(lwu(car + 260)), bf(lwu(part2 + 260)));
        const float ux = fsub_ps2(bf(lwu(car + 264)), bf(lwu(part2 + 264)));
        const float uy = fsub_ps2(bf(lwu(car + 268)), bf(lwu(part2 + 268)));
        sw(sp + 32, fb(spd_err));
        sw(sp + 36, fb(ux));
        sw(sp + 40, fb(uy));

        float fwd_d = fmul_ps2(spd_err, bf(lwu(car + 124)));
        fwd_d = fadd_ps2(fwd_d, fmul_ps2(ux, bf(lwu(car + 128))));
        fwd_d = fadd_ps2(fwd_d, fmul_ps2(uy, bf(lwu(car + 132))));
        float damp_steer = fmul_ps2(fwd_d, bf(0x3E19999Au));
        damp_steer = fmin_ps2(damp_steer, bf(0x3E800000u));
        damp_steer = fmax_ps2(bf(0xBE800000u), damp_steer);

        float target = fsub_ps2(steer_p, fmul_ps2(bf(lwu(car + 276)), bf(0x3E99999Au)));
        target = fsub_ps2(target, damp_steer);
        target = fmin_ps2(target, bf(0x3F800000u));
        target = fmax_ps2(bf(0xBF800000u), target);
        if (!netplay_towed::rear_drives || !netplay_towed::rear_drives(car)) {
            g_ee.fpr[12].f = target;
            setu(4, car);
            call(f_0018AA80, 0x001DB638u);
        }
    }

    setu(4, car);
    call(f_00187BC8, 0x001DB640u);

    if (lwu(car + 7268) == 0u) {
        const uint32_t tether = car + 0x1C0Cu;
        setu(4, tether);
        call(f_001AD7F8, 0x001DB658u);

        if (fcmp_lt(bf(lwu(tether + 36)), bf(lwu(tether + 44)))) {
            const float dt = bf(0x3C88AB86u);
            sw(car + 7264, fb(fadd_ps2(bf(lwu(car + 7264)), dt)));
        }
        const float stretch_time = bf(lwu(car + 7264));
        if (fcmp_lt(bf(eod::race_trailer_chain::kChainReglueDelayBits), stretch_time)) {
            const uint32_t part = lwu(car + 7260);
            if (fcmp_lt(bf(eod::race_trailer_chain::kChainReglueMinSpeedBits), bf(lwu(part + 7012)))) {
                sw(car + 7264, 0u);
                setu(4, 0x00400880u);
                call(f_00331E48, 0x001DB6ECu);
                setu(4, car);
                call(f_001DBCD8, 0x001DB6F4u);
            }
        }
    }

    const uint32_t is_chain = lwu(car + 7272);
    if (is_chain == 0u) {
        setu(2, car + 0x34u);
        return;
    }

    // Transform local anchors for both cars into world space & send chain netplay sync message.
    const uint32_t cm = car + 0x34u;
    const uint32_t cp = car + 0x58u;
    const float lax = bf(lwu(car + 7236));
    const float lay = bf(lwu(car + 7240));
    const float laz = bf(lwu(car + 7244));
    float wax = fadd_ps2(fadd_ps2(fmul_ps2(lax, bf(lwu(car + 52))), fmul_ps2(lay, bf(lwu(cm + 12)))),
                         fmul_ps2(laz, bf(lwu(cm + 24))));
    float way = fadd_ps2(fadd_ps2(fmul_ps2(lax, bf(lwu(cm + 4))), fmul_ps2(lay, bf(lwu(cm + 16)))),
                         fmul_ps2(laz, bf(lwu(cm + 28))));
    float waz = fadd_ps2(fadd_ps2(fmul_ps2(lax, bf(lwu(cm + 8))), fmul_ps2(lay, bf(lwu(cm + 20)))),
                         fmul_ps2(laz, bf(lwu(cm + 32))));
    wax = fadd_ps2(wax, bf(lwu(cm + 36)));
    way = fadd_ps2(way, bf(lwu(cp + 4)));
    waz = fadd_ps2(waz, bf(lwu(cp + 8)));
    sw(sp, fb(wax));
    sw(sp + 4, fb(way));
    sw(sp + 8, fb(waz));

    const uint32_t part = lwu(car + 7260);
    const uint32_t pm = part + 0x34u;
    const uint32_t pp = part + 0x58u;
    const float lbx = bf(lwu(car + 7248));
    const float lby = bf(lwu(car + 7252));
    const float lbz = bf(lwu(car + 7256));
    float wbx = fadd_ps2(fadd_ps2(fmul_ps2(lbx, bf(lwu(part + 52))), fmul_ps2(lby, bf(lwu(pm + 12)))),
                         fmul_ps2(lbz, bf(lwu(pm + 24))));
    float wby = fadd_ps2(fadd_ps2(fmul_ps2(lbx, bf(lwu(pm + 4))), fmul_ps2(lby, bf(lwu(pm + 16)))),
                         fmul_ps2(lbz, bf(lwu(pm + 28))));
    float wbz = fadd_ps2(fadd_ps2(fmul_ps2(lbx, bf(lwu(pm + 8))), fmul_ps2(lby, bf(lwu(pm + 20)))),
                         fmul_ps2(lbz, bf(lwu(pm + 32))));
    wbx = fadd_ps2(wbx, bf(lwu(pm + 36)));
    wby = fadd_ps2(wby, bf(lwu(pp + 4)));
    wbz = fadd_ps2(wbz, bf(lwu(pp + 8)));
    sw(sp + 16, fb(wbx));
    sw(sp + 20, fb(wby));
    sw(sp + 24, fb(wbz));

    sw(sp + 48, 1u);
    sw(sp + 56, 2u);
    sw(sp + 52, lwu(part + 476));
    copy_vec3(sp + 60, sp);
    copy_vec3(sp + 72, sp + 16);

    set(4, 8);
    setu(5, sp + 0x30u);
    set(6, 0x54);
    call(f_00177328, 0x001DB988u);

    setu(4, car);
    call(f_0018AA90, 0x001DB990u);

    setu(4, lwu(car + 7260));
    call(f_0018AA90, 0x001DB998u);
}

// 0x001DB9B0: TrailerCarReglueReset(trailer_car)
void decomp_001DB9B0(void) {
    Frame frame(0x20);
    const uint32_t car = reg(4);
    sw(car + 7268, 0u);
    sw(car + 7264, 0u);
    call(f_00187210, 0x001DB9CCu);

    setu(4, car);
    frame.release_for_tailcall();
    f_001DBCD8();
}

// 0x001DB9E0: TrailerCarInitHitchOrChainAnchors(trailer_car, arg1)
void decomp_001DB9E0(void) {
    Frame frame(0xF0);
    const uint32_t car = reg(4);
    const uint32_t arg1 = reg(5);
    const uint32_t sp = sp_addr();
    const uint32_t anchor_name = 0x00400878u;

    call(f_00176768, 0x001DBA10u);
    const uint32_t is_chain = (lwu(reg(2) + 20) >> 15) & 1u;
    sw(car + 7272, is_chain);

    setu(4, car);
    setu(5, arg1);
    call(f_00185470, 0x001DBA2Cu);

    sw(sp + 16, 0u);
    sw(sp + 20, 0u);
    sw(sp + 24, 0x40400000u); // 3.0f
    copy_vec3(sp + 48u, sp + 16u);

    const uint32_t model_a = lwu(car + 976);
    setu(4, model_a);
    setu(5, anchor_name);
    call(f_00206B60, 0x001DBA68u);
    if (reg(2) != 0u) {
        setu(4, model_a);
        setu(5, anchor_name);
        set(6, -1);
        call(f_00205BD8, 0x001DBA7Cu);
        const uint32_t bone = reg(2);
        if (bone != 0u) {
            setu(4, sp + 0x30u);
            setu(5, bone);
            call(f_00206908, 0x001DBA90u);
            setu(4, bone);
            call(f_00205EA0, 0x001DBA98u);
        }
    } else {
        setu(4, model_a);
        call(f_0034CA40, 0x001DBAB0u);
        setu(4, 0x00400858u);
        setu(5, anchor_name);
        setu(6, reg(2));
        call(f_00331E48, 0x001DBAC0u);
    }

    copy_vec3(sp, sp + 48u);
    copy_vec3(car + 7236u, sp);

    setu(4, lwu(car + 976));
    setu(5, sp);
    call(f_0034CB98, 0x001DBAFCu);

    if (lwu(car + 7272) != 0u) {
        sw(sp + 32, 0u);
        sw(sp + 36, 0u);
        sw(sp + 40, fb(fsub_ps2(bf(lwu(sp + 20)), bf(0x3E5013A9u))));
        copy_vec3(car + 7236u, sp + 32u);
    }

    const uint32_t partner = lwu(car + 7260);
    setu(4, lwu(partner + 976));
    setu(5, sp + 0x20u);
    call(f_0034CB98, 0x001DBB4Cu);

    sw(sp + 64, 0u);
    if (lwu(car + 7272) != 0u) {
        sw(sp + 68, 0u);
        sw(sp + 72, fb(fsub_ps2(bf(lwu(sp + 48)), bf(0x3E1C0EBFu))));
    } else {
        sw(sp + 68, 0x3EDD14E4u);
        sw(sp + 72, fb(fsub_ps2(bf(lwu(sp + 48)), bf(0x3E5013A9u))));
    }
    copy_vec3(sp + 96u, sp + 64u);
    copy_vec3(sp + 128u, sp + 96u);

    const uint32_t model_b = lwu(lwu(car + 7260) + 976);
    setu(4, model_b);
    setu(5, anchor_name);
    call(f_00206B60, 0x001DBBE4u);
    if (reg(2) != 0u) {
        setu(4, model_b);
        setu(5, anchor_name);
        set(6, -1);
        call(f_00205BD8, 0x001DBBF8u);
        const uint32_t bone = reg(2);
        if (bone != 0u) {
            setu(4, sp + 0x80u);
            setu(5, bone);
            call(f_00206908, 0x001DBC0Cu);
            setu(4, bone);
            call(f_00205EA0, 0x001DBC14u);
        }
    } else {
        setu(4, model_b);
        call(f_0034CA40, 0x001DBC28u);
        setu(4, 0x00400858u);
        setu(5, anchor_name);
        setu(6, reg(2));
        call(f_00331E48, 0x001DBC38u);
    }

    copy_vec3(sp + 80u, sp + 128u);
    copy_vec3(car + 7248u, sp + 80u);

    const float new_by = fadd_ps2(bf(lwu(car + 7252)), bf(0x3E020C4Au));
    sw(car + 7252, fb(new_by));
    set(2, lw(sp + 136));
}

// 0x001DBCD8: TrailerCarReglueToPartner(trailer_car)
void decomp_001DBCD8(void) {
    Frame frame(0xC0);
    const uint32_t car = reg(4);
    const uint32_t sp = sp_addr();

    sw(sp + 76, 0u);
    position_and_bind_tether_partner(car, sp, 0x001DBEC8u);
    attach_tether_constraint(car, sp, 0x001DBF2Cu, 0x001DBF88u);
}

// ============================================================================
// Group D: 0x002149E8 (TrackRenderTeardown; legacy DetachTrailer hook symbol)
// ============================================================================

// 0x002149E8: TrackRenderTeardown()
void decomp_002149E8(void) {
    Frame frame(0x80);
    const uint32_t sp = sp_addr();

    setu(4, lwu(0x003D1B18u));
    call(f_0034B968, 0x00214A24u);
    sw(0x003D1B18u, static_cast<uint32_t>(-1));

    setu(4, lwu(0x003D1B1Cu));
    call(f_00351320, 0x00214A34u);
    sw(0x003D1B1Cu, static_cast<uint32_t>(-1));

    const int32_t h1 = lw(0x003D1BC4u);
    if (h1 != -2) {
        set(4, h1);
        call(f_00354D08, 0x00214A48u);
    }
    const int32_t h2 = lw(0x003D1BC0u);
    if (h2 != -2) {
        set(4, h2);
        call(f_00354D08, 0x00214A5Cu);
    }

    sw(0x003D1BC4u, static_cast<uint32_t>(-2));
    sw(0x003D1BC0u, static_cast<uint32_t>(-2));

    const uint32_t graf_ctx = lwu(0x003D1C18u);
    sw(sp, 0x00406960u);
    setu(4, lwu(graf_ctx));
    setu(5, sp);
    call(f_002140E0, 0x00214A84u);

    uint32_t slot = 0x003D1B38u;
    for (uint32_t i = 0; i < 34u; i += 2u) {
        setu(4, slot);
        call(f_00215808, 0x00214A9Cu);
        setu(4, slot + 4u);
        call(f_00215808, 0x00214AA4u);
        slot += 8u;
    }

    setu(4, lwu(0x003D1C18u));
    call(f_00132548, 0x00214AB8u);
    sw(0x003D1C18u, 0u);
}

} // namespace

// ============================================================================
// Public diff_run() wrappers matching config/hle.txt
// ============================================================================

extern "C" {
void f_0013F3F0(void) { diff_run(0x0013F3F0u, decomp_0013F3F0, f_0013F3F0_orig); }
void f_0013FB08(void) { diff_run(0x0013FB08u, decomp_0013FB08, f_0013FB08_orig); }
void f_001402D0(void) { diff_run(0x001402D0u, decomp_001402D0, f_001402D0_orig); }
void f_00140358(void) { diff_run(0x00140358u, decomp_00140358, f_00140358_orig); }
void f_00140608(void) { diff_run(0x00140608u, decomp_00140608, f_00140608_orig); }
void f_00140718(void) { diff_run(0x00140718u, decomp_00140718, f_00140718_orig); }
void f_00140860(void) { diff_run(0x00140860u, decomp_00140860, f_00140860_orig); }
void f_00140D38(void) { diff_run(0x00140D38u, decomp_00140D38, f_00140D38_orig); }
void f_00140E18(void) { diff_run(0x00140E18u, decomp_00140E18, f_00140E18_orig); }
void f_00141310(void) { diff_run(0x00141310u, decomp_00141310, f_00141310_orig); }
void f_00141430(void) { diff_run(0x00141430u, decomp_00141430, f_00141430_orig); }
void f_001415E8(void) { diff_run(0x001415E8u, decomp_001415E8, f_001415E8_orig); }
void f_001418C0(void) { diff_run(0x001418C0u, decomp_001418C0, f_001418C0_orig); }
void f_00141930(void) { diff_run(0x00141930u, decomp_00141930, f_00141930_orig); }
void f_00141AA8(void) { diff_run(0x00141AA8u, decomp_00141AA8, f_00141AA8_orig); }
void f_00141B08(void) { diff_run(0x00141B08u, decomp_00141B08, f_00141B08_orig); }

void f_00174710(void) { diff_run(0x00174710u, decomp_00174710, f_00174710_orig); }
void f_001747D8(void) { diff_run(0x001747D8u, decomp_001747D8, f_001747D8_orig); }
void f_00174860(void) { diff_run(0x00174860u, decomp_00174860, f_00174860_orig); }
void f_00174A98(void) { diff_run(0x00174A98u, decomp_00174A98, f_00174A98_orig); }
void f_00174B20(void) { diff_run(0x00174B20u, decomp_00174B20, f_00174B20_orig); }
void f_00174BC0(void) { diff_run(0x00174BC0u, decomp_00174BC0, f_00174BC0_orig); }
void f_00174C40(void) { diff_run(0x00174C40u, decomp_00174C40, f_00174C40_orig); }
void f_00174D28(void) { diff_run(0x00174D28u, decomp_00174D28, f_00174D28_orig); }
void f_00174DB8(void) { diff_run(0x00174DB8u, decomp_00174DB8, f_00174DB8_orig); }
void f_00174FC0(void) { diff_run(0x00174FC0u, decomp_00174FC0, f_00174FC0_orig); }
void f_00174FD8(void) { diff_run(0x00174FD8u, decomp_00174FD8, f_00174FD8_orig); }
void f_00175150(void) { diff_run(0x00175150u, decomp_00175150, f_00175150_orig); }
void f_00175190(void) { diff_run(0x00175190u, decomp_00175190, f_00175190_orig); }

void f_001AD7F8(void) { diff_run(0x001AD7F8u, decomp_001AD7F8, f_001AD7F8_orig); }
void f_001AE188(void) { diff_run(0x001AE188u, decomp_001AE188, f_001AE188_orig); }
void f_001AE2C8(void) { diff_run(0x001AE2C8u, decomp_001AE2C8, f_001AE2C8_orig); }
void f_001DAE68(void) { diff_run(0x001DAE68u, decomp_001DAE68, f_001DAE68_orig); }
void f_001DB2B0(void) { diff_run(0x001DB2B0u, decomp_001DB2B0, f_001DB2B0_orig); }
void f_001DB2D8(void) { diff_run(0x001DB2D8u, decomp_001DB2D8, f_001DB2D8_orig); }
void f_001DB300(void) { diff_run(0x001DB300u, decomp_001DB300, f_001DB300_orig); }
void f_001DB360(void) {
    if (!netplay_towed::may_break(reg(4))) return;   // online the host decides
    diff_run(0x001DB360u, decomp_001DB360, f_001DB360_orig);
}
void f_001DB438(void) { diff_run(0x001DB438u, decomp_001DB438, f_001DB438_orig); }
void f_001DB9B0(void) { diff_run(0x001DB9B0u, decomp_001DB9B0, f_001DB9B0_orig); }
void f_001DB9E0(void) { diff_run(0x001DB9E0u, decomp_001DB9E0, f_001DB9E0_orig); }
void f_001DBCD8(void) { diff_run(0x001DBCD8u, decomp_001DBCD8, f_001DBCD8_orig); }

void f_002149E8(void) { diff_run(0x002149E8u, decomp_002149E8, f_002149E8_orig); }
} // extern "C"
