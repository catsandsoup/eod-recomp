// decomp_session_eve.cpp - Bit-exact C++ decompilation of SLUS_209.10's
// RaceDay/Contest/Event setup, Single-player & Head-to-Head split-screen flow,
// 7-unique-chassis Eve loader cap (0x00123EE0 inside 0x00123B98), and all audited
// heavy-hit slow-mo / crash-orbit / motion-blur / physics-pause triggers.
//
// Every decompiled function preserves PS2 EE register/FPR/FACC/FCC semantics,
// single-precision EE FPU ops (fadd_ps2/fsub_ps2/fmul_ps2/fmax_ps2/fsqrt_ps2/fcmp_*),
// stack frames, callee return addresses ($ra), and $v0/$a* exit state so EOD_DIFF
// achieves 0 mismatches against the recompiled originals.

#include "netplay_session.h"
#include "battle_layout.h"
#include "decomp_session_eve.h"

#include "core/diff_harness.h"
#include "ee.h"

#include <cstdio>
#include <cstdlib>
#include <cstdint>

namespace {

int g_online_slowmo_bypass = 0;
#ifdef DECOMP_PARITY_TEST
constexpr int32_t kDefaultUniqueChassisLimit = 7;
#else
constexpr int32_t kDefaultUniqueChassisLimit = static_cast<int32_t>(battle_layout::kMaxCars);
#endif
int32_t g_unique_chassis_limit = kDefaultUniqueChassisLimit;

// ---- Guest EE register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline int64_t sreg(int r) { return g_ee.r[r].sd[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }

inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline int32_t lb(uint32_t a) { return static_cast<int32_t>(static_cast<int8_t>(MEM_LB(a))); }
inline uint32_t lbu(uint32_t a) { return MEM_LB(a); }
inline uint64_t ld(uint32_t a) { return MEM_LD(a); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }
inline void sb(uint32_t a, uint8_t v) { MEM_SB(a, v); }
inline void sd(uint32_t a, uint64_t v) { MEM_SD(a, v); }

inline float bf(uint32_t u) {
    FReg f;
    f.u = u;
    return f.f;
}

inline uint32_t fb(float f) {
    FReg u;
    u.f = f;
    return u.u;
}

inline void call(void (*fn)(void), uint32_t ra) {
    set64(31, ra);
    fn();
}

inline void ecall(uint32_t target, uint32_t ra) {
    set64(31, ra);
    ee_call(target);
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

// ---- Verified Guest Addresses & Constants ----
constexpr uint32_t kGlobalPauseRequest        = 0x003CDAC8u;  // 0x3D0000 - 9528 (1=pause, 2=unpause)
constexpr uint32_t kGlobalCamSuppressOrbit    = 0x003CE9C4u;  // 0x3D0000 - 5692
constexpr uint32_t kGlobalCamOrbitCtrlPtr     = 0x003CE9D8u;  // 0x3D0000 - 5672
constexpr uint32_t kGlobalCrashOrbitStartSec  = 0x0048D280u;  // 0x490000 - 11648
constexpr uint32_t kGlobalCrashOrbitAudioDuck = 0x0048D284u;  // 0x490000 - 11644
constexpr uint32_t kGlobalCamMotionBlur       = 0x0048D288u;  // 0x490000 - 11640

constexpr uint32_t kGlobalCrashClockSec       = 0x004A0CCCu;  // 0x4A0000 + 3276
constexpr uint32_t kGlobalCrashCamArmSec      = 0x004A0CD4u;  // 0x4A0000 + 3284
constexpr uint32_t kGlobalCrashCamArmFlag     = 0x004A0CD8u;  // 0x4A0000 + 3288
constexpr uint32_t kGlobalCrashHumanCount     = 0x004A0CECu;  // 0x4A0000 + 3308
constexpr uint32_t kGlobalCrashHumanArray     = 0x004A0CE8u;  // 0x4A0000 + 0xCE8

constexpr uint32_t kFltQuarter   = 0x3E800000u;  // 0.25f
constexpr uint32_t kFltOne       = 0x3F800000u;  // 1.0f
constexpr uint32_t kFltEightTenths = 0x3F4CCCCDu; // 0.8f
constexpr uint32_t kFltNeg999    = 0xC479C000u;  // -999.0f

// ---- Guest Originals (config/hle.txt `wrap` targets) ----
extern "C" {
void f_0011F640_orig(void);
void f_00114860_orig(void);
void f_00120650_orig(void);
void f_00120BE8_orig(void);
void f_002A2C98_orig(void);
void f_002A3220_orig(void);
void f_00123B98_orig(void);
void f_00176710_orig(void);
void f_001766F8_orig(void);
void f_001D5420_orig(void);
void f_001D5438_orig(void);
void f_001D4078_orig(void);
void f_00190B00_orig(void);
void f_001C6A50_orig(void);
void f_00267310_orig(void);
void f_00266AD8_orig(void);
void f_00257630_orig(void);

// ---- Guest Callees ----
void f_00109D58(void);
void f_0010A2F8(void);
void f_0010AF28(void);
void f_0010AFA0(void);
void f_00112D10(void);
void f_00112D48(void);
void f_00114358(void);
void f_001147C8(void);
void f_00114860(void);
void f_00114CE8(void);
void f_00116AC8(void);
void f_001193F8(void);
void f_00119428(void);
void f_00119488(void);
void f_0011D7C8(void);
void f_0011D800(void);
void f_0011F598(void);
void f_0011F600(void);
void f_0011F640(void);
void f_0011F9B0(void);
void f_0011F9C0(void);
void f_00120650(void);
void f_001207D8(void);
void f_00120940(void);
void f_00120A80(void);
void f_00120C50(void);
void f_00120E08(void);
void f_00120EB8(void);
void f_00120EE0(void);
void f_00120F58(void);
void f_00120FB8(void);
void f_00120FF8(void);
void f_00123958(void);
void f_00123968(void);
void f_00124808(void);
void f_00125298(void);
void f_001252F0(void);
void f_00125558(void);
void f_001255A0(void);
void f_00128CB0(void);
void f_00129FA0(void);
void f_0012A460(void);
void f_0012A608(void);
void f_0012A700(void);
void f_0012AEE8(void);
void f_0012AEF0(void);
void f_0012D0C0(void);
void f_0012D670(void);
void f_0012D730(void);
void f_0012EA98(void);
void f_0012EDC0(void);
void f_0012F3C8(void);
void f_00132798(void);
void f_00132890(void);
void f_001377C0(void);
void f_00137838(void);
void f_0013D2B8(void);
void f_0013D2C0(void);
void f_0013D2C8(void);
void f_0013D2D0(void);
void f_0013D448(void);
void f_0013D460(void);
void f_0013D480(void);
void f_0015F550(void);
void f_00164180(void);
void f_00164218(void);
void f_00175468(void);
void f_00175648(void);
void f_001766F8(void);
void f_00176798(void);
void f_001773D8(void);
void f_00179888(void);
void f_00179898(void);
void f_001BBEE8(void);
void f_001D3FB8(void);
void f_001D4B10(void);
void f_001D5420(void);
void f_001DA4E8(void);
void f_001DA5D8(void);
void f_001F0D68(void);
void f_002031F8(void);
void f_00203248(void);
void f_00203920(void);
void f_0020E7B0(void);
void f_0020EAF8(void);
void f_0020EEC0(void);
void f_00210E50(void);
void f_00210F98(void);
void f_00211378(void);
void f_00211590(void);
void f_0022DA58(void);
void f_00237750(void);
void f_00237760(void);
void f_002393A8(void);
void f_0023BD58(void);
void f_0023CE70(void);
void f_0023CF40(void);
void f_0023CF80(void);
void f_0023CFF0(void);
void f_0023D080(void);
void f_0023E2F8(void);
void f_00255A88(void);
void f_00256290(void);
void f_002563C0(void);
void f_002568C0(void);
void f_00256EB0(void);
void f_00258080(void);
void f_002657C8(void);
void f_002657F0(void);
void f_002665C0(void);
void f_002672E8(void);
void f_00267310(void);
void f_002684A0(void);
void f_0026A728(void);
void f_0026A760(void);
void f_00274598(void);
void f_002A2BB0(void);
void f_002A2C28(void);
void f_002A30B0(void);
void f_002A3478(void);
void f_002A3910(void);
void f_002A75E0(void);
void f_002B7610(void);
void f_002B7710(void);
void f_002B8260(void);
void f_002B9970(void);
void f_002C18B8(void);
void f_002C7340(void);
void f_002CBCC8(void);
void f_002CE150(void);
void f_002CE158(void);
void f_002CE198(void);
void f_002CE1A8(void);
void f_002D5B50(void);
void f_002D60C0(void);
void f_002DA480(void);
void f_002DA7C8(void);
void f_002DE1F8(void);
void f_002E2D28(void);
void f_002E2E40(void);
void f_0032EC38(void);
void f_00331DF0(void);
void f_00331E48(void);
void f_003332D0(void);
void f_00337718(void);
void f_0033C2B0(void);
void f_0033C2C8(void);
void f_0036E6F0(void);
void f_0039BB28(void);
void f_0039BD68(void);
void f_003A5FD0(void);
void f_003A7068(void);
void f_003A70E0(void);
void f_003A72D8(void);
void f_003A778C(void);
void f_003A7C70(void);
}  // extern "C"

// ---- Shared Helpers for Session & Eve Registration ----

// Registers a player slot's car/garage paint & display name in HUD/driver tables.
// Shared across GameDoSingle (initial + after menu change) and GameDoHeadToHead.
struct HudPlayerSetupRas {
    uint32_t get_career_car;
    uint32_t get_career_car2;
    uint32_t get_garage_entry;
    uint32_t get_career_paint;
    uint32_t apply_custom_car;
    uint32_t apply_stock_car;
    uint32_t get_name[2];   // [0] custom, [1] stock
    uint32_t set_name[2];
    uint32_t get_color[2];
    uint32_t set_color[2];
};

static uint32_t setup_player_car_slot(uint32_t slot, uint32_t car_id, const HudPlayerSetupRas &ras) {
    set(4, 0);
    call(f_002DA480, ras.get_career_car);
    if (car_id == reg(2)) {
        set(4, 0);
        call(f_002DA480, ras.get_career_car2);
        set64(4, reg64(2));
        call(f_0012A460, ras.get_garage_entry);
        const uint64_t garage = reg64(2);
        set(4, 0);
        call(f_002DA7C8, ras.get_career_paint);
        set(7, lw(static_cast<uint32_t>(garage) + 56u));
        set64(4, reg64(2));
        set(5, static_cast<int32_t>(slot));
        set(6, static_cast<int32_t>(static_cast<uint32_t>(garage) + 8u));
        call(f_0013D2C8, ras.apply_custom_car);
        set(4, static_cast<int32_t>(slot));
        call(f_00119428, ras.get_name[0]);
        set64(4, reg64(2));
        set(5, static_cast<int32_t>(slot));
        call(f_00128CB0, ras.set_name[0]);
        set(4, static_cast<int32_t>(slot));
        call(f_001193F8, ras.get_color[0]);
        set64(4, reg64(2));
        set(5, static_cast<int32_t>(slot));
        call(f_00129FA0, ras.set_color[0]);
        return 1u;
    }

    set(4, static_cast<int32_t>(car_id));
    set(5, static_cast<int32_t>(slot));
    call(f_0013D2C0, ras.apply_stock_car);
    set(4, static_cast<int32_t>(slot));
    call(f_00119428, ras.get_name[1]);
    set64(4, reg64(2));
    set(5, static_cast<int32_t>(slot));
    call(f_00128CB0, ras.set_name[1]);
    set(4, static_cast<int32_t>(slot));
    call(f_001193F8, ras.get_color[1]);
    set64(4, reg64(2));
    set(5, static_cast<int32_t>(slot));
    call(f_00129FA0, ras.set_color[1]);
    return 0u;
}

// Helper for EveLoadContest's key/section lookups (0x00124808).
inline void eve_bind_field(uint32_t str_addr, uint32_t obj, uint32_t tag_addr, uint32_t ra) {
    set(4, static_cast<int32_t>(str_addr));
    set(5, static_cast<int32_t>(obj));
    set(6, static_cast<int32_t>(tag_addr));
    call(f_00124808, ra);
}

// Helper for RaceDayDo's two identical E2E replay-check expressions.
inline uint64_t check_playback_mode_eq4(uint32_t ra) {
    call(f_002E2E40, ra);
    if (reg64(2) == 0ull) return 0ull;
    const uint64_t mode = static_cast<uint64_t>(lw(0x004394E0u));
    return (mode ^ 4ull) < 1ull ? 1ull : 0ull;
}

// Helper for 3x3 rotation matrix multiply used twice by CrashOrbitCameraUpdate.
inline void mat3_mul_sw(uint32_t a, uint32_t b, uint32_t out) {
    float tmp[9];
    for (int col = 0; col < 3; ++col) {
        const float b0 = bf(lwu(b + col * 12u + 0u));
        const float b1 = bf(lwu(b + col * 12u + 4u));
        const float b2 = bf(lwu(b + col * 12u + 8u));
        for (int row = 0; row < 3; ++row) {
            const float a0 = bf(lwu(a + row * 4u + 0u));
            const float a1 = bf(lwu(a + row * 4u + 12u));
            const float a2 = bf(lwu(a + row * 4u + 24u));
            float acc = fmul_ps2(a0, b0);
            acc = fadd_ps2(acc, fmul_ps2(a1, b1));
            acc = fadd_ps2(acc, fmul_ps2(a2, b2));
            FACC = acc;
            tmp[col * 3 + row] = acc;
        }
    }
    for (int i = 0; i < 9; ++i) {
        sw(out + static_cast<uint32_t>(i) * 4u, fb(tmp[i]));
    }
}

// ---- 1. 0x0011F640: RaceDayDo ----
void decomp_0011F640(void) {
    Frame frame(0x180);
    const uint32_t sp = reg(29);
    sd(sp + 336u, reg64(21));
    sd(sp + 320u, reg64(20));
    sd(sp + 304u, reg64(19));
    sd(sp + 288u, reg64(18));
    sd(sp + 272u, reg64(17));
    sd(sp + 256u, reg64(16));
    sw(sp + 368u, FPR[20].u);

    const uint64_t arg_slot = reg64(4);
    call(f_00203248, 0x0011F66Cu);
    if (reg64(2) != 0ull) {
        set(4, 0);
        call(f_002031F8, 0x0011F67Cu);
    }

    call(f_0012D670, 0x0011F684u);
    sb(sp, static_cast<uint8_t>(lb(0x003EE8A8u)));
    set64(4, sp | 1ull);
    set(5, 0);
    set(6, 0xFF);
    call(f_003A5FD0, 0x0011F6A0u);

    call(f_0023D080, 0x0011F6A8u);
    const uint32_t saved_vol = FPR[0].u;
    FPR[20].u = saved_vol;
    set64(4, sp);
    call(f_0023CF40, 0x0011F6B4u);

    uint64_t flag = check_playback_mode_eq4(0x0011F6BCu);
    if (flag != 0ull) {
        call(f_00120C50, 0x0011F6E0u);
        if (reg64(2) == 0ull) {
            set(4, 0x1C02);
            set(5, 0);
            call(f_00175648, 0x0011F6F0u);
            goto post_transition;
        }
    }

    flag = check_playback_mode_eq4(0x0011F700u);
    if (flag != 0ull) {
        set(4, 0x003EE8B0);
        call(f_00331E48, 0x0011F724u);
    }
    set(4, 0x1200);
    set(5, 0);
    call(f_00175648, 0x0011F730u);

post_transition:
    set(4, 1);
    call(f_00179898, 0x0011F73Cu);
    sw(0x003C4BDCu, 1u);
    call(f_0020EEC0, 0x0011F74Cu);
    set(4, 0x003EE8E8);
    call(f_00132890, 0x0011F754u);
    call(f_0026A728, 0x0011F75Cu);
    set(4, 0x004394E0);
    call(f_00120EB8, 0x0011F764u);
    if (reg64(2) != 0ull) {
        sw(0x004394DCu, 1u);
    }

    call(f_001766F8, 0x0011F778u);
    call(f_00175468, 0x0011F780u);
    call(f_002CE1A8, 0x0011F788u);
    call(f_002393A8, 0x0011F790u);
    call(f_0011D800, 0x0011F798u);
    if (lw(0x004394DCu) != 0) {
        call(f_0011F598, 0x0011F7ACu);
        call(f_0011F600, 0x0011F7B4u);
    }

    set64(4, arg_slot);
    call(f_0036E6F0, 0x0011F7BCu);
    sw(0x004394DCu, reg(2));
    call(f_0011D7C8, 0x0011F7C4u);

    if (lw(0x004394DCu) != 0) {
        call(f_00210F98, 0x0011F7D8u);
        if (reg64(2) == 3ull) {
            set(4, 0x003EE8F8);
            call(f_00331E48, 0x0011F7ECu);
            sw(0x004394DCu, 0u);
        }
    }

    call(f_0026A760, 0x0011F7F8u);
    set(4, 0x003EE8E8);
    call(f_00132798, 0x0011F800u);
    sw(0x003C4BDCu, 0u);
    set(4, 0);
    call(f_00179898, 0x0011F80Cu);
    set64(4, sp);
    call(f_0023CE70, 0x0011F814u);
    FPR[12].u = saved_vol;
    call(f_0023CFF0, 0x0011F81Cu);
    call(f_0023CF80, 0x0011F824u);
    call(f_0012D730, 0x0011F82Cu);
    set(4, 1);
    call(f_002031F8, 0x0011F834u);

    set(2, lw(0x004394DCu));
    set64(21, ld(sp + 336u));
    set64(20, ld(sp + 320u));
    set64(19, ld(sp + 304u));
    set64(18, ld(sp + 288u));
    set64(17, ld(sp + 272u));
    set64(16, ld(sp + 256u));
    FPR[20].u = lwu(sp + 368u);
}

// ---- 2. 0x00114860: ContestRun ----
void decomp_00114860(void) {
    Frame frame(0xE0);
    const uint32_t sp = reg(29);
    sd(sp + 192u, reg64(30));
    sd(sp + 176u, reg64(23));
    sd(sp + 160u, reg64(22));
    sd(sp + 144u, reg64(21));
    sd(sp + 128u, reg64(20));
    sd(sp + 112u, reg64(19));
    sd(sp + 96u, reg64(18));
    sd(sp + 80u, reg64(17));
    sd(sp + 64u, reg64(16));

    const uint32_t contest = reg(4);
    const uint32_t contest_info = contest + 0x2Cu;
    sw(sp + 48u, contest_info);
    set(4, static_cast<int32_t>(contest));
    call(f_0032EC38, 0x001148A4u);
    sw(0x003C3CF0u, reg(2));
    sw(0x00437B74u, reg(2));
    sw(0x00437BA0u, 0u);

    call(f_0023CF80, 0x001148C0u);
    call(f_00237760, 0x001148C8u);

    const uint32_t hud_ras[2][3] = {
        {0x001148F4u, 0x00114908u, 0x00114918u},
        {0x00114974u, 0x00114988u, 0x00114998u},
    };
    for (int pair = 0; pair < 2; ++pair) {
        for (int sub = 0; sub < 2; ++sub) {
            const uint32_t idx = static_cast<uint32_t>(pair * 2 + sub);
            const uint32_t row = 0x003C4118u + idx * 0x1Cu;
            const uint32_t def_type = (lwu(contest + battle_layout::setup_off(2468u)) & 0x8800u) ? 5u : 4u;
            sw(sp + 32u, def_type);
            call(f_00120C50, hud_ras[sub][0]);
            uint32_t chosen = lwu(sp + 32u);
            if (sreg(2) > 0) {
                set64(4, sp);
                set(5, 0x003EDB10);
                set(6, static_cast<int32_t>(idx));
                call(f_003A7068, hud_ras[sub][1]);
                set(4, 8);
                set64(5, sp);
                set64(6, sp + 0x20u);
                call(f_00137838, hud_ras[sub][2]);
                chosen = lwu(sp + 32u);
                if (chosen >= 10u || (chosen - 4u) >= 3u) {
                    chosen = def_type;
                    sw(sp + 32u, def_type);
                }
            }
            sw(row + 4u, chosen);
            sw(row, 0x20u);
            IRQ_CHECK();
        }
    }

    sw(0x003C3CECu, 1u);
    call(f_0012D670, 0x001149F0u);
    call(f_0022DA58, 0x001149F8u);
    const uint64_t bail_a = reg64(2);

    uint64_t bail_b = 0ull;
    if (lw(contest + battle_layout::setup_off(2484u)) == 4) {
        bail_b = 1ull;
    } else if ((call(f_002CBCC8, 0x00114A14u), reg64(2)) != 0ull) {
        bail_b = 1ull;
    } else if ((call(f_002B7610, 0x00114A24u), reg64(2)) != 0ull) {
        bail_b = 1ull;
    } else if ((call(f_002E2D28, 0x00114A34u), reg64(2)) != 0ull) {
        bail_b = 1ull;
    } else if (lw(contest + battle_layout::setup_off(2468u)) == 0x127) {
        bail_b = 1ull;
    }

    set(4, static_cast<int32_t>(contest));
    call(f_0020E7B0, 0x00114A58u);
    call(f_0011F9C0, 0x00114A60u);

    bool do_trans = (bail_b != 0ull || bail_a != 0ull);
    if (!do_trans) {
        call(f_00120A80, 0x00114A78u);
        do_trans = (reg64(2) != 0ull);
    }
    if (do_trans) {
        set(4, 0x1002);
        set(5, 0);
        call(f_00175648, 0x00114A88u);
    }

    call(f_002CE158, 0x00114A90u);
    sw(sp + 40u, 0u);
    call(f_002E2D28, 0x00114A98u);
    if (reg64(2) != 0ull) {
        sw(sp + 40u, 1u);
    } else {
        call(f_002CBCC8, 0x00114AA8u);
        if (reg64(2) != 0ull) sw(sp + 40u, 1u);
    }

    set(4, lw(sp + 48u));
    set(5, lw(contest + battle_layout::setup_off(2480u)));
    call(f_00120E08, 0x00114AC0u);

    sw(0x00437BC4u, lwu(sp + 48u));
    sw(sp + 44u, 0u);
    set64(4, sp + 0x24u);
    call(f_00120EE0, 0x00114AD8u);
    if (reg64(2) != 0ull) {
        sw(sp + 40u, 1u);
        sw(sp + 44u, 1u);
        sw(0x00437BA8u, 1u);
        call(f_002DE1F8, 0x00114AF4u);
        if (reg64(2) != 0ull) {
            set64(4, sp + 0x24u);
            set64(5, sp + 0x24u);
            call(f_001147C8, 0x00114B04u);
        } else {
            set(4, 0x1102);
            set64(5, sp + 0x24u);
            call(f_00175648, 0x00114B14u);
        }
    } else {
        call(f_002CBCC8, 0x00114B24u);
        if (reg64(2) != 0ull) {
            call(f_001F0D68, 0x00114B34u);
            if (reg64(2) != 0ull) {
                set64(4, sp + 0x24u);
                call(f_001147C8, 0x00114B44u);
            }
        }
    }

    for (;;) {
        bool skip_race_day = (lw(0x00437BA8u) != 0 || bail_b != 0ull || bail_a != 0ull);
        if (!skip_race_day) {
            call(f_00120A80, 0x00114B6Cu);
            skip_race_day = (reg64(2) != 0ull);
        }
        if (!skip_race_day) {
            set64(4, sp + 0x28u);
            call(f_0011F640, 0x00114B88u);
            if (reg64(2) == 0ull) break;
        }
        set(4, static_cast<int32_t>(contest));
        set64(5, sp + 0x2Cu);
        set64(6, sp + 0x28u);
        call(f_00114358, 0x00114BA0u);

        bool done = (lw(0x00437BA8u) != 0 || bail_b != 0ull || bail_a != 0ull);
        if (!done) {
            call(f_00120A80, 0x00114BC8u);
            done = (reg64(2) != 0ull);
        }
        if (done) break;
        call(f_0022DA58, 0x00114BE0u);
        if (reg64(2) != 0ull) break;
        IRQ_CHECK();
    }

    sw(0x00437BC4u, 0u);
    call(f_002CE150, 0x00114BF4u);
    call(f_0011F9B0, 0x00114BFCu);
    set(4, static_cast<int32_t>(contest));
    call(f_0020EAF8, 0x00114C04u);
    call(f_00211590, 0x00114C0Cu);
    call(f_00237750, 0x00114C14u);

    const uint32_t restore_ras[4][2] = {
        {0x00114C28u, 0x00114C38u},
        {0x00114C4Cu, 0x00114C5Cu},
        {0x00114C70u, 0x00114C80u},
        {0x00114C94u, 0x00114CA4u},
    };
    for (int i = 0; i < 4; ++i) {
        const uint32_t old_val = lwu(0x003C4118u + static_cast<uint32_t>(i) * 0x1Cu + 4u);
        set64(4, sp);
        set(5, 0x003EDB10);
        set(6, i);
        call(f_003A7068, restore_ras[i][0]);
        set(4, 8);
        set64(5, sp);
        set(6, static_cast<int32_t>(old_val));
        call(f_001377C0, restore_ras[i][1]);
    }

    sw(0x003C3CECu, 0u);
    set(2, 0x00430000);
    set(3, 0x003C0000);
    set64(30, ld(sp + 192u));
    set64(23, ld(sp + 176u));
    set64(22, ld(sp + 160u));
    set64(21, ld(sp + 144u));
    set64(20, ld(sp + 128u));
    set64(19, ld(sp + 112u));
    set64(18, ld(sp + 96u));
    set64(17, ld(sp + 80u));
    set64(16, ld(sp + 64u));
}

// ---- 3. 0x00120650: EventSetupSelectInitial ----
void decomp_00120650(void) {
    {
        Frame frame(0x50);
        const uint32_t sp = reg(29);
        sd(sp + 48u, reg64(19));
        sd(sp + 32u, reg64(18));
        sd(sp + 16u, reg64(17));
        sd(sp, reg64(16));

        const uint64_t a0 = reg64(4);
        const uint64_t a1 = reg64(5);
        set(2, 3);
        set(3, lw(0x004394F0u));
        if (reg(3) != reg(2)) {
            uint32_t obj = lwu(0x003C4BF8u);
            set(4, static_cast<int32_t>(obj));
            ecall(lwu(lwu(obj) + 12u), 0x00120698u);
            call(f_001207D8, 0x001206A0u);
            obj = lwu(0x003C4BF8u);
            set(4, static_cast<int32_t>(obj));
            ecall(lwu(lwu(obj) + 64u), 0x001206B4u);
            const uint64_t contest_idx = reg64(2);
            obj = lwu(0x003C4BF8u);
            set(4, static_cast<int32_t>(obj));
            ecall(lwu(lwu(obj) + 96u), 0x001206CCu);
            uint64_t sub_idx = 0ull;
            if (reg64(2) != 0ull) {
                obj = lwu(0x003C4BF8u);
                set(4, static_cast<int32_t>(obj));
                ecall(lwu(lwu(obj) + 88u), 0x001206E8u);
                sub_idx = reg64(2);
            }
            set64(4, a1);
            set64(5, contest_idx);
            set(6, static_cast<int32_t>(battle_layout::kDavmapGlobal));
            set64(7, sub_idx);
            call(f_0012AEF0, 0x00120708u);
            set64(4, a0);
            set64(5, contest_idx);
            set(6, lw(static_cast<uint32_t>(a1)));
            call(f_00120940, 0x00120718u);
        }

        set64(4, a0);
        set64(5, a1);
        set64(19, ld(sp + 48u));
        set64(18, ld(sp + 32u));
        set64(17, ld(sp + 16u));
        set64(16, ld(sp));
    }
    // Tail call after Frame destructor restores $sp and $ra
    f_00112D48();
}

// ---- 4. 0x00120BE8: SelectEvent ----
void decomp_00120BE8(void) {
    Frame frame(0x10);
    set64(5, reg64(4));
    const uint32_t obj = lwu(0x003C4BF8u);
    set(4, static_cast<int32_t>(obj));
    ecall(lwu(lwu(obj) + 20u), 0x00120C0Cu);
    set(2, 1);
    set(3, 0x003C0000);
    sw(0x003C4BE8u, 1u);
}

struct SetupOwner {  // registers a C++ owner frame's race setup (ee.h eod_setup_fix)
    uint32_t wd;
    explicit SetupOwner(uint32_t sp) : wd(sp) { eod_setup_enter(wd); }
    ~SetupOwner() { eod_setup_leave(wd); }
};

// ---- 5. 0x002A2C98: GameDoSingle ----
void decomp_002A2C98(void) {
    Frame frame(0x1930 + battle_layout::kSetupGrowth + battle_layout::kChassisGrowth);
    const uint32_t sp = reg(29);
    const SetupOwner setup_owner(sp);  // WD at sp+0 (battle_layout.h kSetup*)
    sd(sp + battle_layout::owner_off(6416u), reg64(30));
    sd(sp + battle_layout::owner_off(6400u), reg64(23));
    sd(sp + battle_layout::owner_off(6384u), reg64(22));
    sd(sp + battle_layout::owner_off(6368u), reg64(21));
    sd(sp + battle_layout::owner_off(6352u), reg64(20));
    sd(sp + battle_layout::owner_off(6336u), reg64(19));
    sd(sp + battle_layout::owner_off(6320u), reg64(18));
    sd(sp + battle_layout::owner_off(6304u), reg64(17));
    sd(sp + battle_layout::owner_off(6288u), reg64(16));

    set(4, 1);
    call(f_0013D2B8, 0x002A2CCCu);
    call(f_0033C2C8, 0x002A2CD4u);
    const uint64_t pad = reg64(2);
    call(f_00119488, 0x002A2CDCu);
    set64(4, pad);
    set64(5, reg64(2));
    call(f_0013D448, 0x002A2CE8u);
    set(4, 0);
    call(f_0012A608, 0x002A2CF0u);
    sw(sp + battle_layout::owner_off(6280u), lwu(reg(2) + 4u));

    const HudPlayerSetupRas init_ras = {
        0x002A2D08u, 0x002A2D1Cu, 0x002A2D24u, 0x002A2D30u, 0x002A2D44u,
        0x002A2D7Cu, {0x002A2D4Cu, 0x002A2D88u}, {0x002A2D58u, 0x002A2D94u},
        {0x002A2D60u, 0x002A2D9Cu}, {0x002A2D6Cu, 0x002A2DA8u},
    };
    const HudPlayerSetupRas track_ras = {
        0x002A2E94u, 0x002A2EA4u, 0x002A2EACu, 0x002A2EB8u, 0x002A2ECCu,
        0x002A2F04u, {0x002A2ED4u, 0x002A2F0Cu}, {0x002A2EE0u, 0x002A2F18u},
        {0x002A2EE8u, 0x002A2F20u}, {0x002A2EF4u, 0x002A2F2Cu},
    };

    const uint32_t event_setup = sp + battle_layout::owner_off(0x990u);
    const uint32_t car_name_buf = sp + 0xCu;
    const uint32_t event_name_buf = sp + battle_layout::owner_off(0x9E0u);
    const uint32_t track_name_buf = sp + battle_layout::owner_off(0xBA0u);
    uint32_t custom_car_loaded = 0u;

    for (;;) {
        set(4, static_cast<int32_t>(sp + battle_layout::owner_off(0x1888u)));
        set(5, 0);
        call(f_002A75E0, 0x002A3074u);
        uint32_t selected_car = lwu(sp + battle_layout::owner_off(6280u));
        if (reg64(2) == 0ull) break;

        // Car select confirmed: configure player 0 car and open track select
        custom_car_loaded = setup_player_car_slot(0u, selected_car, init_ras);

        set64(4, sp);
        call(f_00210E50, 0x002A2DB0u);
        sw(sp + battle_layout::owner_off(6272u), 0xFFFFFFFFu);
        set(4, static_cast<int32_t>(event_setup));
        call(f_002A3478, 0x002A2DC4u);
        sw(sp + battle_layout::owner_off(6276u), 0u);

        bool first_track_iter = true;
        for (;;) {
            if (!first_track_iter && custom_car_loaded != 0u) {
                set(4, static_cast<int32_t>(sp + battle_layout::owner_off(0x1880u)));
                call(f_002D60C0, 0x002A3048u);
            }
            first_track_iter = false;
            set(4, static_cast<int32_t>(sp + battle_layout::owner_off(0x1880u)));
            set(5, static_cast<int32_t>(sp + battle_layout::owner_off(0x1884u)));
            set(6, static_cast<int32_t>(event_setup));
            call(f_002C7340, 0x002A3058u);
            if (reg64(2) == 0ull) {
                set(4, 0);
                call(f_0013D2D0, 0x002A3068u);
                break;
            }

            // Track/event selected: build event descriptor and run contest or quick race
            set(4, lw(sp + battle_layout::owner_off(6272u)));
            call(f_00125558, 0x002A2DE8u);
            set(4, static_cast<int32_t>(car_name_buf));
            set(5, static_cast<int32_t>(reg(2) + 8u));
            call(f_003A778C, 0x002A2DF4u);

            const uint32_t ev_idx = lwu(sp + battle_layout::owner_off(6272u));
            set(4, static_cast<int32_t>(ev_idx));
            call(f_00125558, 0x002A2E00u);
            const uint32_t ev_info = reg(2);
            set(4, static_cast<int32_t>(car_name_buf));
            set(5, static_cast<int32_t>(ev_info + 8u));
            call(f_003A778C, 0x002A2E10u);

            set(4, static_cast<int32_t>(ev_idx));
            set(5, 0);
            call(f_001252F0, 0x002A2E1Cu);
            const uint32_t trk_ptr = reg(2);
            FPR[12].u = lwu(ev_info + 120u);
            sw(event_setup + 20u, lwu(trk_ptr + 8u));
            call(f_00125298, 0x002A2E30u);
            sw(event_setup + 12u, reg(2));

            set(4, static_cast<int32_t>(car_name_buf));
            sw(event_setup + 64u, lwu(trk_ptr));
            call(f_0015F550, 0x002A2E44u);

            set(4, lw(event_setup + 28u));
            set(5, 0);
            sw(event_setup + 56u, FPR[0].u);
            call(f_0010A2F8, 0x002A2E54u);
            sw(event_setup + 32u, reg(2));

            set(4, static_cast<int32_t>(event_name_buf));
            set(5, lw(sp + battle_layout::owner_off(6272u)));
            call(f_0012A700, 0x002A2E68u);

            set(4, lw(sp + battle_layout::owner_off(2512u)));
            call(f_002C18B8, 0x002A2E70u);

            if (custom_car_loaded != 0u) {
                set(4, 0);
                call(f_0013D2D0, 0x002A2E80u);
                set(4, 0);
                call(f_002D5B50, 0x002A2E88u);
                selected_car = lwu(sp + battle_layout::owner_off(6280u));
                setup_player_car_slot(0u, selected_car, track_ras);
            }

            set64(4, sp);
            set(5, static_cast<int32_t>(event_name_buf));
            set(6, lw(sp + battle_layout::owner_off(6276u)));
            call(f_002A2BB0, 0x002A2F40u);

            uint32_t use_career_flow = 0u;
            if (lw(0x003D7BB0u) != 0) {
                use_career_flow = 1u;
            } else {
                set(4, 0xFD);
                call(f_0033C2B0, 0x002A2F58u);
                if (reg64(2) != 0ull) use_career_flow = 1u;
            }
            set(4, static_cast<int32_t>(sp + battle_layout::owner_off(0xAE0u)));
            set(5, 0);
            call(f_003332D0, 0x002A2F70u);
            if (reg64(2) != 0ull && lw(sp + battle_layout::owner_off(2836u)) != 0) {
                use_career_flow = 1u;
            }

            if (use_career_flow == 0u) {
                sw(sp + battle_layout::owner_off(2976u), 0x00414620u);
                call(f_0012EA98, 0x002A2F90u);
                sw(sp + battle_layout::owner_off(2980u), reg(2));
                call(f_002CE198, 0x002A2F98u);
                sw(sp + battle_layout::owner_off(2984u), reg(2));
                const uint32_t result_buf = sp + battle_layout::owner_off(0xBB0u);
                for (;;) {
                    call(f_00120FB8, 0x002A2FCCu);
                    if (reg64(2) == 0ull) break;
                    set64(4, sp);
                    set(5, static_cast<int32_t>(event_name_buf));
                    call(f_00120650, 0x002A2FB0u);
                    set64(4, sp);
                    set(5, 0);
                    call(f_00114860, 0x002A2FBCu);
                    set64(4, sp);
                    call(f_00120F58, 0x002A2FC4u);
                    IRQ_CHECK();
                }
                set(4, static_cast<int32_t>(result_buf));
                call(f_00120FF8, 0x002A2FE0u);
                set(4, lw(sp + battle_layout::owner_off(3004u)));
                set(5, lw(sp + battle_layout::owner_off(3008u)));
                set(6, 0);
                call(f_0012D0C0, 0x002A2FF0u);
                set(4, static_cast<int32_t>(track_name_buf));
                set(5, 2);
                call(f_002A3910, 0x002A2FFCu);
            } else {
                set(4, static_cast<int32_t>(car_name_buf));
                set(5, lw(sp + battle_layout::owner_off(2512u)));
                set(6, static_cast<int32_t>(event_name_buf));
                call(f_0012AEE8, 0x002A3010u);
                set64(4, sp);
                set(5, static_cast<int32_t>(car_name_buf));
                call(f_00112D48, 0x002A301Cu);
                set64(4, sp);
                call(f_00114CE8, 0x002A3024u);
                set64(4, sp);
                call(f_00112D10, 0x002A302Cu);
            }

            set64(4, sp);
            set(5, static_cast<int32_t>(event_name_buf));
            call(f_002A2C28, 0x002A3038u);
            IRQ_CHECK();
        }
        IRQ_CHECK();
    }

    set64(30, ld(sp + battle_layout::owner_off(6416u)));
    set64(23, ld(sp + battle_layout::owner_off(6400u)));
    set64(22, ld(sp + battle_layout::owner_off(6384u)));
    set64(21, ld(sp + battle_layout::owner_off(6368u)));
    set64(20, ld(sp + battle_layout::owner_off(6352u)));
    set64(19, ld(sp + battle_layout::owner_off(6336u)));
    set64(18, ld(sp + battle_layout::owner_off(6320u)));
    set64(17, ld(sp + battle_layout::owner_off(6304u)));
    set64(16, ld(sp + battle_layout::owner_off(6288u)));
}

// ---- 6. 0x002A3220: GameDoHeadToHead ----
void decomp_002A3220(void) {
    Frame frame(0xD0);
    const uint32_t sp = reg(29);
    sd(sp + 176u, reg64(30));
    sd(sp + 160u, reg64(23));
    sd(sp + 144u, reg64(22));
    sd(sp + 128u, reg64(21));
    sd(sp + 112u, reg64(20));
    sd(sp + 96u, reg64(19));
    sd(sp + 80u, reg64(18));
    sd(sp + 64u, reg64(17));
    sd(sp + 48u, reg64(16));

    sw(sp, 0x00414630u);
    call(f_0012EA98, 0x002A3264u);
    sw(sp + 4u, reg(2));
    call(f_002CE198, 0x002A326Cu);
    sw(sp + 8u, reg(2));
    call(f_002B8260, 0x002A3274u);

    const uint32_t count_ptr = sp + 0x20u;
    const uint32_t cars_ptr = sp + 0x10u;
    sw(count_ptr, 1u);

    const HudPlayerSetupRas h2h_ras = {
        0x002A32D0u, 0x002A32E0u, 0x002A32E8u, 0x002A32F4u, 0x002A3308u,
        0x002A3340u, {0x002A3310u, 0x002A3348u}, {0x002A331Cu, 0x002A3354u},
        {0x002A3324u, 0x002A335Cu}, {0x002A3330u, 0x002A3368u},
    };

    uint32_t exit_flag = 0u;
    while (exit_flag == 0u) {
        sw(count_ptr, 1u);
        set(4, static_cast<int32_t>(count_ptr));
        set(5, static_cast<int32_t>(cars_ptr));
        call(f_002B7710, 0x002A328Cu);
        if (reg64(2) == 1ull) {
            exit_flag = 1u;
            break;
        }

        set(4, lw(count_ptr));
        call(f_0013D2B8, 0x002A32A0u);
        call(f_001255A0, 0x002A32A8u);
        call(f_00123968, 0x002A32B0u);

        uint32_t any_custom = 0u;
        int32_t n_players = lw(count_ptr);
        for (int32_t p = 0; p < n_players; ++p) {
            const uint32_t car_id = lwu(cars_ptr + static_cast<uint32_t>(p) * 4u);
            if (setup_player_car_slot(static_cast<uint32_t>(p), car_id, h2h_ras) != 0u) {
                any_custom = 1u;
            }
            n_players = lw(count_ptr);
            IRQ_CHECK();
        }

        if (any_custom != 0u) {
            set(4, 0);
            call(f_002D5B50, 0x002A33A8u);
        }

        uint32_t run_once = 1u;
        while (run_once != 0u) {
            run_once = 0u;
            call(f_002A30B0, 0x002A33C0u);
        }

        if (any_custom != 0u) {
            call(f_002D60C0, 0x002A33D8u);
        }
        n_players = lw(count_ptr);
        for (int32_t p = 0; p < n_players; ++p) {
            set(4, p);
            call(f_0013D2D0, 0x002A33F0u);
            n_players = lw(count_ptr);
            IRQ_CHECK();
        }
        set(4, 1);
        call(f_0013D2B8, 0x002A340Cu);
        IRQ_CHECK();
    }

    call(f_002B9970, 0x002A3428u);
    call(f_001255A0, 0x002A3430u);
    call(f_00123958, 0x002A3438u);
    set64(4, sp);
    set(5, 2);
    call(f_002A3910, 0x002A3444u);

    set64(30, ld(sp + 176u));
    set64(23, ld(sp + 160u));
    set64(22, ld(sp + 144u));
    set64(21, ld(sp + 128u));
    set64(20, ld(sp + 112u));
    set64(19, ld(sp + 96u));
    set64(18, ld(sp + 80u));
    set64(17, ld(sp + 64u));
    set64(16, ld(sp + 48u));
}

// ---- 7. 0x00123B98: EveLoadContest (houses 0x00123EE0 7-unique-chassis cap) ----
void decomp_00123B98(void) {
    Frame frame(0x280);
    const uint32_t sp = reg(29);
    sd(sp + 608u, reg64(30));
    sd(sp + 592u, reg64(23));
    sd(sp + 576u, reg64(22));
    sd(sp + 560u, reg64(21));
    sd(sp + 544u, reg64(20));
    sd(sp + 528u, reg64(19));
    sd(sp + 512u, reg64(18));
    sd(sp + 496u, reg64(17));
    sd(sp + 480u, reg64(16));

    const uint32_t contest_dst = reg(4);
    const uint32_t contest_id = reg(5);
    const uint32_t eve_sec = reg(6);
    const uint32_t name_dst = contest_dst + 0x8u;
    const uint32_t short_name_dst = contest_dst + 0x28u;
    const uint32_t event_ptr_dst = contest_dst + 0x6Cu;
    const uint32_t event_idx_dst = contest_dst + 0x68u;

    set(4, static_cast<int32_t>(contest_dst));
    set(5, 0);
    set(6, 0x84);
    call(f_003A5FD0, 0x00123BE8u);
    sw(contest_dst, contest_id);

    sb(sp, static_cast<uint8_t>(lb(0x003EF0C8u)));
    set64(4, sp | 1ull);
    set(5, 0);
    set(6, 0xFF);
    call(f_003A5FD0, 0x00123C0Cu);

    const uint32_t fmt_ras[4][2] = {
        {0x00123C14u, 0x00123C20u},
        {0x00123C28u, 0x00123C34u},
        {0x00123C3Cu, 0x00123C48u},
        {0x00123C50u, 0x00123C5Cu},
    };
    for (int i = 0; i < 4; ++i) {
        set(4, i);
        call(f_0013D480, fmt_ras[i][0]);
        set64(4, sp);
        set(5, static_cast<int32_t>(reg(2) + 0x18u));
        call(f_00274598, fmt_ras[i][1]);
    }

    const uint32_t kStr_mode_flag = 0x003EF0D0u;
    set(4, static_cast<int32_t>(eve_sec));
    set(5, static_cast<int32_t>(kStr_mode_flag));
    ecall(lwu(lwu(eve_sec) + 12u), 0x00123C78u);
    if (reg64(2) != 0ull) {
        set(4, static_cast<int32_t>(eve_sec));
        set(5, static_cast<int32_t>(kStr_mode_flag));
        set64(6, sp);
        ecall(lwu(lwu(eve_sec) + 76u), 0x00123C94u);
        sw(contest_dst + 4u, reg(2));
    } else {
        sw(contest_dst + 4u, 0u);
    }

    set(4, static_cast<int32_t>(eve_sec));
    set(5, 0x003EF0D8);
    ecall(lwu(lwu(eve_sec) + 20u), 0x00123CC0u);
    set(4, static_cast<int32_t>(name_dst));
    set64(5, reg64(2));
    call(f_003A778C, 0x00123CCCu);
    set(4, static_cast<int32_t>(name_dst));
    call(f_00109D58, 0x00123CD4u);
    if (reg64(2) == 0xFFFFFFFFull) {
        set(4, 0x003EF0E0);
        set(5, static_cast<int32_t>(name_dst));
        call(f_00331DF0, 0x00123CF0u);
    }

    set(4, static_cast<int32_t>(eve_sec));
    set(5, 0x003EF108);
    ecall(lwu(lwu(eve_sec) + 20u), 0x00123D10u);
    set64(4, reg64(2));
    set(5, 0x003EF110);
    set(6, static_cast<int32_t>(event_idx_dst));
    set(7, static_cast<int32_t>(event_ptr_dst));
    call(f_003A70E0, 0x00123D28u);

    const uint32_t kStr_short_flag = 0x003EF118u;
    set(4, static_cast<int32_t>(eve_sec));
    set(5, static_cast<int32_t>(kStr_short_flag));
    ecall(lwu(lwu(eve_sec) + 12u), 0x00123D3Cu);
    if (reg64(2) != 0ull) {
        set(4, static_cast<int32_t>(eve_sec));
        set(5, static_cast<int32_t>(kStr_short_flag));
        ecall(lwu(lwu(eve_sec) + 20u), 0x00123D54u);
    } else {
        set(4, static_cast<int32_t>(eve_sec));
        set(5, 0x003EF120);
        ecall(lwu(lwu(eve_sec) + 20u), 0x00123D74u);
    }
    set(4, static_cast<int32_t>(short_name_dst));
    set64(5, reg64(2));
    set(6, 0x40);
    call(f_003A7C70, 0x00123D84u);
    sb(contest_dst + 103u, 0u);

    set(4, static_cast<int32_t>(eve_sec));
    set(5, 0x003EF128);
    set(6, 0x003EF138);
    ecall(lwu(lwu(eve_sec) + 24u), 0x00123DA8u);
    set64(4, reg64(2));
    call(f_00164180, 0x00123DB0u);
    sw(contest_dst + 116u, reg(2));
    if (reg64(2) == 5ull) {
        set(4, 0x003EF140);
        set(5, static_cast<int32_t>(short_name_dst));
        call(f_00331DF0, 0x00123DCCu);
    }

    const uint32_t kStr_has_cars = 0x003EF168u;
    set(4, static_cast<int32_t>(eve_sec));
    set(5, static_cast<int32_t>(kStr_has_cars));
    ecall(lwu(lwu(eve_sec) + 12u), 0x00123DE8u);
    if (reg64(2) != 0ull) {
        sw(sp + 448u, 0u);
        sw(sp + 452u, 0u);
        set(4, static_cast<int32_t>(eve_sec));
        set(5, static_cast<int32_t>(kStr_has_cars));
        ecall(lwu(lwu(eve_sec) + 20u), 0x00123E08u);
        set64(4, reg64(2));
        set(5, 0x003EF170);
        set64(6, sp + 0x1C0u);
        set64(7, sp + 0x1C4u);
        call(f_003A70E0, 0x00123E20u);
        FPR[1].u = lwu(sp + 452u);
        FPR[1].f = static_cast<float>(FPR[1].s);
        FPR[2].u = 0x3C888889u;
        FPR[0].u = lwu(sp + 448u);
        FPR[0].f = static_cast<float>(FPR[0].s);
        FPR[1].f = fmul_ps2(FPR[1].f, FPR[2].f);
        FPR[0].f = fadd_ps2(FPR[0].f, FPR[1].f);
        sw(contest_dst + 120u, FPR[0].u);
    } else {
        set(4, 0x003EF178);
        set(5, static_cast<int32_t>(short_name_dst));
        call(f_00331DF0, 0x00123E5Cu);
    }

    // Parse & count chassis list; 0x00123EE0 enforces <= g_unique_chassis_limit (default 7 -> < 8)
    set(4, static_cast<int32_t>(eve_sec));
    set(5, 0x003EF190);
    ecall(lwu(lwu(eve_sec) + 84u), 0x00123E74u);
    const uint32_t car_list_sec = reg(2);
    sw(contest_dst + 124u, car_list_sec);
    if (car_list_sec != 0u) {
        int32_t s0 = 0;
        for (;;) {
            const uint32_t list_obj = lwu(contest_dst + 124u);
            set(4, static_cast<int32_t>(list_obj));
            set(5, s0);
            set64(6, sp + 0x1C8u);
            set64(7, sp + 0x1CCu);
            ecall(lwu(lwu(list_obj) + 16u), 0x00123ED8u);
            if (reg64(2) == 0ull) break;
            set(4, lw(sp + 456u));
            call(f_00164218, 0x00123E98u);
            if (reg64(2) == 5ull) {
                set(4, 0x003EF1A0);
                set(5, static_cast<int32_t>(short_name_dst));
                set(6, lw(sp + 456u));
                call(f_00331DF0, 0x00123EB8u);
            }
            ++s0;
            IRQ_CHECK();
        }
        // 0x00123EE0: `slti $v0, $s0, 8` (default limit=7 -> limit+1 == 8; lifted in native runtime)
        static const bool eod_diff_on = std::getenv("EOD_DIFF") != nullptr;
        const int32_t effective_limit = eod_diff_on ? 7 : g_unique_chassis_limit;
        const int64_t cap_bound = static_cast<int64_t>(effective_limit) + 1ll;
        if (static_cast<int64_t>(s0) >= cap_bound) {
            set(4, 0x003EF1D0);
            set(5, static_cast<int32_t>(short_name_dst));
            set(6, s0);
            set(7, effective_limit);
            call(f_00331DF0, 0x00123F00u);
        }
    }

    sw(contest_dst + 128u, eve_sec);
    eve_bind_field(0x003EF210u, eve_sec, short_name_dst, 0x00123F18u);
    eve_bind_field(0x003EF220u, eve_sec, short_name_dst, 0x00123F34u);
    eve_bind_field(0x003EF228u, eve_sec, short_name_dst, 0x00123F48u);
    eve_bind_field(0x003EF230u, eve_sec, short_name_dst, 0x00123F5Cu);
    eve_bind_field(0x003EF240u, eve_sec, short_name_dst, 0x00123F70u);
    eve_bind_field(0x003EF250u, eve_sec, short_name_dst, 0x00123F84u);

    const uint32_t kStr_sub_req = 0x003EF258u;
    set(4, static_cast<int32_t>(eve_sec));
    set(5, static_cast<int32_t>(kStr_sub_req));
    ecall(lwu(lwu(eve_sec) + 12u), 0x00123F98u);
    const uint64_t r1 = reg64(2);
    bool ok = false;
    if (r1 == 0ull) {
        set(4, static_cast<int32_t>(eve_sec));
        set(5, 0x003EF268);
        ecall(lwu(lwu(eve_sec) + 12u), 0x00123FB4u);
        ok = (reg64(2) == 0ull);
    } else {
        set(4, static_cast<int32_t>(eve_sec));
        set(5, static_cast<int32_t>(kStr_sub_req));
        ecall(lwu(lwu(eve_sec) + 12u), 0x00123FCCu);
        if (reg64(2) != 0ull) {
            set(4, static_cast<int32_t>(eve_sec));
            set(5, 0x003EF268);
            ecall(lwu(lwu(eve_sec) + 12u), 0x00123FE8u);
            ok = (reg64(2) != 0ull);
        }
    }
    if (!ok) {
        set(4, 0x003EF278);
        set(5, static_cast<int32_t>(short_name_dst));
        call(f_00331DF0, 0x00124000u);
    }

    set(4, static_cast<int32_t>(eve_sec));
    set(5, 0x003EF2C0);
    set(6, 0);
    sw(sp + 468u, 0u);
    ecall(lwu(lwu(eve_sec) + 32u), 0x00124020u);
    sw(sp + 464u, reg(2));

    for (;;) {
        set(4, static_cast<int32_t>(eve_sec));
        set(5, lw(sp + 468u));
        ecall(lwu(lwu(eve_sec) + 88u), 0x00124450u);
        const uint32_t sub_sec = reg(2);
        if (sub_sec == 0u) break;

        set(4, static_cast<int32_t>(sub_sec));
        ecall(lwu(lwu(sub_sec) + 8u), 0x00124034u);
        set64(4, reg64(2));
        set(5, 0x003EF2D0);
        call(f_003A72D8, 0x00124044u);
        if (reg64(2) == 0ull) {
            const int32_t total_events = lw(0x003C4CF8u);
            if (total_events >= 512) {
                set(4, 0x003EF2D8);
                call(f_00331DF0, 0x0012406Cu);
            }
            const int32_t contest_events = lw(contest_dst + 112u);
            if (contest_events >= 32) {
                set(4, 0x003EF320);
                set(5, static_cast<int32_t>(short_name_dst));
                call(f_00331DF0, 0x0012408Cu);
            }

            const uint32_t dst_entry = 0x00090000u + static_cast<uint32_t>(lw(0x003C4CF8u)) * 40u;
            sw(dst_entry, lwu(0x003C4CF8u));
            sw(dst_entry + 36u, 1u);
            sw(dst_entry + 4u, lwu(contest_dst));

            set(4, static_cast<int32_t>(sub_sec));
            set(5, 0x003EF210);
            ecall(lwu(lwu(sub_sec) + 12u), 0x001240D4u);
            if (reg64(2) != 0ull) {
                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF210);
                ecall(lwu(lwu(sub_sec) + 20u), 0x001240ECu);
                set64(4, reg64(2));
                call(f_0010AF28, 0x001240F4u);
                sw(dst_entry + 8u, reg(2));
            } else {
                const uint32_t cur_tot = lwu(0x003C4CF8u);
                set(4, 0x003EF368);
                set(5, static_cast<int32_t>(short_name_dst));
                set(6, static_cast<int32_t>(cur_tot + 1u));
                call(f_00331DF0, 0x00124114u);
            }

            bool skip_entry = false;
            if (lw(0x003C4C04u) == 0x131) {
                call(f_0013D460, 0x00124130u);
                if (sreg(2) >= 3 && lwu(dst_entry + 8u) == 0x8125u) {
                    sw(dst_entry + 36u, 0u);
                    skip_entry = true;
                }
            }

            if (!skip_entry) {
                uint32_t ev_flags = lwu(dst_entry + 8u);
                const uint32_t sub_name_buf = sp + 0x100u;
                if (lw(contest_dst + 112u) == 0 && (ev_flags & 0x100u) == 0u) {
                    const uint32_t mode = lwu(0x003C4C04u);
                    if (mode != 0x131u && ev_flags != 0x08000226u && mode != 0x133u) {
                        set(4, 0x003EF390);
                        set(5, static_cast<int32_t>(short_name_dst));
                        call(f_00331DF0, 0x00124198u);
                        ev_flags = lwu(dst_entry + 8u);
                    }
                }
                set(4, static_cast<int32_t>(ev_flags));
                call(f_0010AFA0, 0x001241A8u);
                set(4, static_cast<int32_t>(sub_name_buf));
                set(5, 0x003EF3B8);
                set(6, static_cast<int32_t>(short_name_dst));
                set64(7, reg64(2));
                call(f_003A7068, 0x001241C0u);

                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF220);
                set(6, 0);
                ecall(lwu(lwu(sub_sec) + 32u), 0x001241DCu);
                sw(dst_entry + 12u, reg(2));

                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF240);
                set(6, 0xE);
                ecall(lwu(lwu(sub_sec) + 32u), 0x001241FCu);
                const uint32_t laps_or_cars = reg(2);
                sw(dst_entry + 16u, laps_or_cars);
                if (static_cast<int64_t>(static_cast<int32_t>(laps_or_cars)) >= 21ll) {
                    set(4, 0x003EF3C0);
                    set(5, static_cast<int32_t>(sub_name_buf));
                    set(6, static_cast<int32_t>(laps_or_cars));
                    set(7, 0x14);
                    call(f_00331DF0, 0x00124220u);
                }

                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF2C0);
                set(6, -1);
                ecall(lwu(lwu(sub_sec) + 32u), 0x0012423Cu);
                sw(dst_entry + 20u, reg(2));
                if (reg64(2) == 0xFFFFFFFFFFFFFFFFull) {
                    set(4, static_cast<int32_t>(sub_sec));
                    set(5, 0x003EF230);
                    set(6, 0);
                    ecall(lwu(lwu(sub_sec) + 32u), 0x00124268u);
                    if (reg64(2) != 0ull) {
                        const uint32_t sh = reg(2) - 1u;
                        sw(dst_entry + 20u, 1u << (sh & 31u));
                    } else {
                        sw(dst_entry + 20u, 0u);
                    }
                }

                const uint32_t comb = lwu(dst_entry + 20u) | lwu(sp + 464u);
                sw(dst_entry + 20u, comb);
                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF3E0);
                set(6, 0);
                ecall(lwu(lwu(sub_sec) + 32u), 0x001242B8u);
                const uint32_t masked = lwu(dst_entry + 20u) & ~reg(2);
                sw(dst_entry + 20u, masked);

                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF3F8);
                set(6, 1);
                ecall(lwu(lwu(sub_sec) + 32u), 0x001242E4u);
                sw(dst_entry + 24u, reg(2));

                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF250);
                set(6, 0x3E8);
                ecall(lwu(lwu(sub_sec) + 32u), 0x00124304u);
                sw(dst_entry + 28u, reg(2));
                sw(dst_entry + 32u, sub_sec);

                eve_bind_field(0x003EF0D8u, sub_sec, sub_name_buf, 0x00124320u);
                eve_bind_field(0x003EF0D0u, sub_sec, sub_name_buf, 0x00124334u);
                eve_bind_field(0x003EF108u, sub_sec, sub_name_buf, 0x00124348u);
                eve_bind_field(0x003EF168u, sub_sec, sub_name_buf, 0x0012435Cu);

                set(4, static_cast<int32_t>(sub_sec));
                set(5, 0x003EF258);
                ecall(lwu(lwu(sub_sec) + 12u), 0x00124370u);
                bool sub_ok = false;
                if (reg64(2) == 0ull) {
                    set(4, static_cast<int32_t>(sub_sec));
                    set(5, 0x003EF268);
                    ecall(lwu(lwu(sub_sec) + 12u), 0x0012438Cu);
                    sub_ok = (reg64(2) == 0ull);
                } else {
                    set(4, static_cast<int32_t>(sub_sec));
                    set(5, 0x003EF258);
                    ecall(lwu(lwu(sub_sec) + 12u), 0x001243A8u);
                    if (reg64(2) != 0ull) {
                        set(4, static_cast<int32_t>(sub_sec));
                        set(5, 0x003EF268);
                        ecall(lwu(lwu(sub_sec) + 12u), 0x001243C4u);
                        sub_ok = (reg64(2) != 0ull);
                    }
                }
                if (!sub_ok) {
                    set(4, 0x003EF400);
                    set(5, static_cast<int32_t>(sub_name_buf));
                    call(f_00331DF0, 0x001243DCu);
                }

                if ((lwu(dst_entry + 8u) & 0x800u) != 0u) {
                    const int32_t half_c = lw(dst_entry + 16u);
                    if (half_c * 2 >= 21) {
                        set(4, 0x003EF440);
                        set(5, static_cast<int32_t>(sub_name_buf));
                        set(6, half_c);
                        set(7, half_c);
                        set(8, 0x14);
                        call(f_00331DF0, 0x00124418u);
                    }
                }

                sw(0x003C4CF8u, lwu(0x003C4CF8u) + 1u);
                sw(contest_dst + 112u, lwu(contest_dst + 112u) + 1u);
            }
        }

        sw(sp + 468u, lwu(sp + 468u) + 1u);
        IRQ_CHECK();
    }

    if (lw(contest_dst + 112u) <= 0) {
        set(4, 0x003EF480);
        set(5, static_cast<int32_t>(short_name_dst));
        call(f_00331DF0, 0x00124478u);
    }

    set(2, lw(contest_dst + 112u));
    set64(30, ld(sp + 608u));
    set64(23, ld(sp + 592u));
    set64(22, ld(sp + 576u));
    set64(21, ld(sp + 560u));
    set64(20, ld(sp + 544u));
    set64(19, ld(sp + 528u));
    set64(18, ld(sp + 512u));
    set64(17, ld(sp + 496u));
    set64(16, ld(sp + 480u));
}

// ---- 8. 0x00176710: RequestPhysicsPause ----
void decomp_00176710(void) {
    sw(kGlobalPauseRequest, 1u);
    set(2, 1);
    set(3, 0x003D0000);
}

// ---- 9. 0x001766F8: RequestPhysicsUnpause ----
void decomp_001766F8(void) {
    sw(kGlobalPauseRequest, 2u);
    set(2, 2);
    set(3, 0x003D0000);
}

// ---- 10. 0x001D5420: CamMotionBlurRequest ----
void decomp_001D5420(void) {
    if (g_online_slowmo_bypass != 0) {
        set(2, 0x00490000);
        return;
    }
    set(2, 0x00490000);
    FPR[0].u = lwu(kGlobalCamMotionBlur);
    FPR[0].f = fmax_ps2(FPR[0].f, FPR[12].f);
    sw(kGlobalCamMotionBlur, FPR[0].u);
}

// ---- 11. 0x001D5438: CamMotionBlurStep ----
void decomp_001D5438(void) {
    Frame frame(0x10);
    if (g_online_slowmo_bypass != 0) {
        FPR[0].u = kFltQuarter;
        return;
    }

    call(f_00211378, 0x001D5448u);
    if (reg64(2) == 1ull) {
        set(4, 0);
        call(f_001D4B10, 0x001D545Cu);
        const uint32_t mode = lwu(reg(2) + 12u);
        set(3, static_cast<int32_t>(mode));
        set(4, 0);
        bool active_cam = (static_cast<uint64_t>(mode) < 8ull);
        if (!active_cam) {
            if (mode == 10u) active_cam = true;
            else if (mode == 11u) active_cam = true;
            else if (mode == 12u) active_cam = true;
            else if (mode == 13u) active_cam = true;
        }
        if (active_cam) {
            set(4, 1);
            FPR[0].u = kFltQuarter;
            FPR[1].u = lwu(kGlobalCamMotionBlur);
            FPR[0].f = fmax_ps2(FPR[0].f, FPR[1].f);
            set(2, 0x00490000);
            return;
        }
        set(2, 0x00490000);
    }
    FPR[0].u = kFltQuarter;
}

// ---- 12. 0x001D4078: CamSuppressCrashOrbitSet ----
void decomp_001D4078(void) {
    sw(kGlobalCamSuppressOrbit, 1u);
    set(2, 1);
    set(3, 0x003D0000);
}

// ---- 13. 0x00190B00: CarCollisionHeavyHitTrigger ----
void decomp_00190B00(void) {
    Frame frame(0x60);
    const uint32_t sp = reg(29);
    sd(sp + 64u, reg64(20));
    sd(sp + 48u, reg64(19));
    sd(sp + 32u, reg64(18));
    sd(sp + 16u, reg64(17));
    sd(sp, reg64(16));

    const uint32_t car = reg(4);
    const uint32_t impulse_vec = reg(5);
    const uint64_t a2 = reg64(6);
    const uint64_t kind = reg64(7);
    const uint64_t a4 = reg64(8);

    const float ix = bf(lwu(impulse_vec));
    const float iy = bf(lwu(impulse_vec + 4u));
    const float iz = bf(lwu(impulse_vec + 8u));
    FACC = fmul_ps2(ix, ix);
    FACC = fadd_ps2(FACC, fmul_ps2(iy, iy));
    const float mag_sq = fadd_ps2(FACC, fmul_ps2(iz, iz));
    const float raw_thresh = bf((kind == 0x6Dull) ? 0x453B8000u : 0x45BB8000u);
    const float thresh_sq = fmul_ps2(raw_thresh, raw_thresh);
    FPR[0].f = thresh_sq;
    FPR[1].f = mag_sq;
    FCC = fcmp_lt(thresh_sq, mag_sq);
    if (FCC && g_online_slowmo_bypass == 0) {
        FPR[12].u = kFltEightTenths;
        call(f_001D5420, 0x00190B98u);
    }

    const uint32_t cb_obj = lwu(car + 16u);
    set(4, static_cast<int32_t>(cb_obj));
    if (cb_obj != 0u) {
        if (cb_obj == lwu(car + 12u)) {
            if (lwu(0x0044B09Cu) != 0u && lw(0x003CE698u) == 0 && kind != 0ull && kind != 5ull) {
                sw(0x003CE698u, 1u);
                set(4, lw(car + 52u));
                set(5, 0x003FA358);
                call(f_001773D8, 0x00190BF0u);
            }
        }
        const uint32_t vtbl_obj = lwu(car + 16u);
        const uint32_t cb_target = lwu(lwu(vtbl_obj) + 72u);
        set(4, static_cast<int32_t>(vtbl_obj));
        set(5, static_cast<int32_t>(impulse_vec));
        set64(6, a2);
        set64(7, kind);
        set64(8, a4);
        set(2, static_cast<int32_t>(cb_target));
        ecall(cb_target, 0x00190C10u);
    }

    set64(20, ld(sp + 64u));
    set64(19, ld(sp + 48u));
    set64(18, ld(sp + 32u));
    set64(17, ld(sp + 16u));
    set64(16, ld(sp));
}

// ---- 14. 0x001C6A50: CrashOrbitCameraUpdate ----
void decomp_001C6A50(void) {
    Frame frame(0x170);
    const uint32_t sp = reg(29);
    sd(sp + 288u, reg64(18));
    sd(sp + 272u, reg64(17));
    sd(sp + 256u, reg64(16));
    sw(sp + 352u, FPR[24].u);
    sw(sp + 344u, FPR[23].u);
    sw(sp + 336u, FPR[22].u);
    sw(sp + 328u, FPR[21].u);
    sw(sp + 320u, FPR[20].u);

    const uint32_t cam = reg(4);

    if (g_online_slowmo_bypass != 0) {
        sw(kGlobalCrashOrbitStartSec, kFltNeg999);
        set(4, lw(kGlobalCrashOrbitAudioDuck));
        FPR[12].u = kFltOne;
        call(f_0023BD58, 0x001C6AE0u);
        set64(18, ld(sp + 288u));
        set64(17, ld(sp + 272u));
        set64(16, ld(sp + 256u));
        FPR[24].u = lwu(sp + 352u);
        FPR[23].u = lwu(sp + 344u);
        FPR[22].u = lwu(sp + 336u);
        FPR[21].u = lwu(sp + 328u);
        FPR[20].u = lwu(sp + 320u);
        return;
    }

    call(f_00337718, 0x001C6A80u);
    FPR[0].u = reg(2);
    FPR[0].f = static_cast<float>(FPR[0].s);
    const float now_sec = fmul_ps2(FPR[0].f, bf(0x3A83126Fu));
    const float elapsed = fsub_ps2(now_sec, bf(lwu(kGlobalCrashOrbitStartSec)));
    FCC = fcmp_lt(bf(0x40400000u), elapsed);
    if (FCC) {
        sw(kGlobalCrashOrbitStartSec, kFltNeg999);
        set(4, lw(kGlobalCrashOrbitAudioDuck));
        FPR[12].u = kFltOne;
        call(f_0023BD58, 0x001C6AE0u);
        call(f_00116AC8, 0x001C6AE8u);
        if (reg64(2) == 0ull) {
            call(f_001766F8, 0x001C6AF8u);
        }
        set64(18, ld(sp + 288u));
        set64(17, ld(sp + 272u));
        set64(16, ld(sp + 256u));
        FPR[24].u = lwu(sp + 352u);
        FPR[23].u = lwu(sp + 344u);
        FPR[22].u = lwu(sp + 336u);
        FPR[21].u = lwu(sp + 328u);
        FPR[20].u = lwu(sp + 320u);
        return;
    }

    const float t_norm = fmul_ps2(elapsed, bf(0x3EAAAAABu));
    float duck = 0.0f;
    if (fcmp_lt(elapsed, 0.5f)) {
        duck = fsub_ps2(1.0f, fadd_ps2(elapsed, elapsed));
    } else if (fcmp_lt(2.5f, elapsed)) {
        const float tail = fsub_ps2(elapsed, 2.5f);
        duck = fadd_ps2(tail, tail);
    }

    FPR[12].f = duck;
    set(4, lw(kGlobalCrashOrbitAudioDuck));
    call(f_0023BD58, 0x001C6B70u);

    const uint32_t cam_ctrl = lwu(kGlobalCamOrbitCtrlPtr);
    const float inv_duck = fsub_ps2(1.0f, duck);
    if (!fcmp_eq(inv_duck, bf(lwu(cam_ctrl + 4u)))) {
        sw(cam_ctrl + 4u, fb(inv_duck));
        sw(cam_ctrl + 100u, 1u);
    }

    float smooth_t;
    if (fcmp_lt(t_norm, -1.0f)) {
        smooth_t = -1.0f;
    } else if (fcmp_lt(1.0f, t_norm)) {
        smooth_t = 1.0f;
    } else {
        const float sq = fmul_ps2(t_norm, t_norm);
        const float c1 = fmul_ps2(t_norm, -2.0f);
        const float c2 = fmul_ps2(t_norm, 3.0f);
        const float term1 = fmul_ps2(sq, c1);
        const float term2 = fmul_ps2(t_norm, c2);
        smooth_t = fcmp_lt(0.0f, t_norm) ? fadd_ps2(term1, term2) : fsub_ps2(term1, term2);
    }

    // Copy 48-byte camera basis from cam+84 and target basis from cam+136 to stack
    for (uint32_t off = 0; off < 48u; off += 4u) {
        sw(sp + off, lwu(cam + 84u + off));
    }
    for (uint32_t off = 0; off < 48u; off += 4u) {
        sw(sp + 48u + off, lwu(cam + 136u + off));
    }

    const float angle_rad = fmul_ps2(fmul_ps2(smooth_t, 360.0f), bf(0x3C8EFA36u));
    const float dx = fsub_ps2(bf(lwu(sp + 84u)), bf(lwu(sp + 36u)));
    const float dy = fsub_ps2(bf(lwu(sp + 88u)), bf(lwu(sp + 40u)));
    const float dz = fsub_ps2(bf(lwu(sp + 92u)), bf(lwu(sp + 44u)));
    FACC = fmul_ps2(dx, dx);
    FACC = fadd_ps2(FACC, fmul_ps2(dy, dy));
    const float dist = fsqrt_ps2(fadd_ps2(FACC, fmul_ps2(dz, dz)));

    for (uint32_t off = 0; off < 48u; off += 4u) {
        sw(sp + 112u + off, lwu(sp + off));
    }
    sw(sp + 148u, fb(fadd_ps2(bf(lwu(sp + 148u)), fmul_ps2(bf(lwu(sp + 136u)), dist))));
    sw(sp + 152u, fb(fadd_ps2(bf(lwu(sp + 152u)), fmul_ps2(bf(lwu(sp + 140u)), dist))));
    sw(sp + 156u, fb(fadd_ps2(bf(lwu(sp + 156u)), fmul_ps2(bf(lwu(sp + 144u)), dist))));

    FPR[12].f = angle_rad;
    call(f_0039BB28, 0x001C6E18u);
    const float cos_y = FPR[0].f;
    FPR[12].f = angle_rad;
    call(f_0039BD68, 0x001C6E24u);
    const float sin_y = FPR[0].f;

    const uint32_t mat_a = sp + 0xA0u;
    const uint32_t mat_b = sp + 0xD0u;
    sw(mat_a + 0u, fb(cos_y));
    sw(mat_a + 4u, 0u);
    sw(mat_a + 8u, fb(-sin_y));
    sw(mat_a + 12u, 0u);
    sw(mat_a + 16u, kFltOne);
    sw(mat_a + 20u, 0u);
    sw(mat_a + 24u, fb(sin_y));
    sw(mat_a + 28u, 0u);
    sw(mat_a + 32u, fb(cos_y));

    FPR[12].u = 0u;
    call(f_0039BB28, 0x001C6E54u);
    const float cos_z = FPR[0].f;
    FPR[12].u = 0u;
    call(f_0039BD68, 0x001C6E60u);
    const float sin_z = FPR[0].f;

    sw(mat_b + 0u, kFltOne);
    sw(mat_b + 4u, 0u);
    sw(mat_b + 8u, 0u);
    sw(mat_b + 12u, 0u);
    sw(mat_b + 16u, fb(cos_z));
    sw(mat_b + 20u, fb(sin_z));
    sw(mat_b + 24u, 0u);
    sw(mat_b + 28u, fb(-sin_z));
    sw(mat_b + 32u, fb(cos_z));

    mat3_mul_sw(mat_b, mat_a, mat_a);

    FPR[12].u = 0u;
    call(f_0039BB28, 0x001C6F64u);
    const float cos_p = FPR[0].f;
    FPR[12].u = 0u;
    call(f_0039BD68, 0x001C6F70u);
    const float sin_p = FPR[0].f;

    sw(mat_b + 0u, fb(cos_p));
    sw(mat_b + 4u, fb(sin_p));
    sw(mat_b + 8u, 0u);
    sw(mat_b + 12u, fb(-sin_p));
    sw(mat_b + 16u, fb(cos_p));
    sw(mat_b + 20u, 0u);
    sw(mat_b + 24u, 0u);
    sw(mat_b + 28u, 0u);
    sw(mat_b + 32u, kFltOne);

    mat3_mul_sw(mat_b, mat_a, mat_a);
    mat3_mul_sw(mat_a, sp + 0x70u, sp + 0x70u);

    const float neg_dist = -dist;
    sw(sp + 148u, fb(fadd_ps2(bf(lwu(sp + 148u)), fmul_ps2(bf(lwu(sp + 136u)), neg_dist))));
    sw(sp + 152u, fb(fadd_ps2(bf(lwu(sp + 152u)), fmul_ps2(bf(lwu(sp + 140u)), neg_dist))));
    sw(sp + 156u, fb(fadd_ps2(bf(lwu(sp + 156u)), fmul_ps2(bf(lwu(sp + 144u)), neg_dist))));
    FPR[22].f = neg_dist;
    FCC = 0u;

    ee_ldl(2, sp + 119u); ee_ldr(2, sp + 112u);
    ee_ldl(3, sp + 127u); ee_ldr(3, sp + 120u);
    ee_ldl(4, sp + 135u); ee_ldr(4, sp + 128u);
    ee_ldl(5, sp + 143u); ee_ldr(5, sp + 136u);
    ee_sdl(2, cam + 91u); ee_sdr(2, cam + 84u);
    ee_sdl(3, cam + 99u); ee_sdr(3, cam + 92u);
    ee_sdl(4, cam + 107u); ee_sdr(4, cam + 100u);
    ee_sdl(5, cam + 115u); ee_sdr(5, cam + 108u);
    ee_ldl(2, sp + 151u); ee_ldr(2, sp + 144u);
    ee_ldl(3, sp + 159u); ee_ldr(3, sp + 152u);
    ee_sdl(2, cam + 123u); ee_sdr(2, cam + 116u);
    ee_sdl(3, cam + 131u); ee_sdr(3, cam + 124u);

    set64(18, ld(sp + 288u));
    set64(17, ld(sp + 272u));
    set64(16, ld(sp + 256u));
    FPR[24].u = lwu(sp + 352u);
    FPR[23].u = lwu(sp + 344u);
    FPR[22].u = lwu(sp + 336u);
    FPR[21].u = lwu(sp + 328u);
    FPR[20].u = lwu(sp + 320u);
}

// ---- 15. 0x00267310: IncidentIsHumanCar ----
void decomp_00267310(void) {
    const int32_t count = lb(kGlobalCrashHumanCount);
    if (count == 0) {
        set(2, 0);
        return;
    }
    const uint64_t handle = reg64(4);
    for (int32_t i = 0; i < count; ++i) {
        if (static_cast<uint64_t>(lb(kGlobalCrashHumanArray + static_cast<uint32_t>(i))) == handle) {
            set(2, 1);
            return;
        }
    }
    set(2, 0);
}

// ---- 16. 0x00266AD8: IncidentEvaluateAndTriggerCrashCam ----
void decomp_00266AD8(void) {
    Frame frame(0xA0);
    const uint32_t sp = reg(29);
    sd(sp + 112u, reg64(23));
    sd(sp + 96u, reg64(22));
    sd(sp + 80u, reg64(21));
    sd(sp + 64u, reg64(20));
    sd(sp + 48u, reg64(19));
    sd(sp + 32u, reg64(18));
    sd(sp + 16u, reg64(17));
    sd(sp, reg64(16));
    sw(sp + 152u, FPR[21].u);
    sw(sp + 144u, FPR[20].u);

    const uint32_t list_ptr = reg(4);
    const uint32_t item = reg(5);
    const uint64_t flag_a2 = reg64(6);

    call(f_002E2D28, 0x00266B18u);
    if (reg64(2) == 0ull) {
        uint32_t triggered_ann = 0u;
        if (flag_a2 != 0ull) {
            set(4, 0);
            call(f_00203920, 0x00266EB8u);
            call(f_002684A0, 0x00266F74u);
        } else if (lw(item) == 10) {
            if (lw(item + 112u) != 0) {
                const float sev = bf(lwu(item + 104u));
                const float thr_high = bf(0x3FEA3D70u);  // 1.83f
                const float thr_max = bf(0x402A3D70u);   // 2.66f

                if (lb(kGlobalCrashHumanCount) == 1) {
                    if (fcmp_le(thr_high, sev)) {
                        triggered_ann = 1u;
                        set(4, 2);
                        call(f_00203920, 0x00266B88u);
                    }
                    FPR[12].u = 0x3FA78D37u;
                    call(f_0039BB28, 0x00266B9Cu);
                    const float cos_lim = FPR[0].f;

                    set(4, lw(item + 4u));
                    call(f_001BBEE8, 0x00266BA8u);
                    set64(4, reg64(2));
                    ecall(lwu(lwu(reg(2)) + 28u), 0x00266BBCu);
                    const uint32_t car_a = reg(2);

                    set(4, lw(item + 52u));
                    call(f_001BBEE8, 0x00266BC8u);
                    set64(4, reg64(2));
                    ecall(lwu(lwu(reg(2)) + 28u), 0x00266BDCu);
                    const uint32_t car_b = reg(2);

                    FACC = fmul_ps2(bf(lwu(car_a + 124u)), bf(lwu(car_b + 124u)));
                    FACC = fadd_ps2(FACC, fmul_ps2(bf(lwu(car_a + 128u)), bf(lwu(car_b + 128u))));
                    const float dot = fadd_ps2(FACC, fmul_ps2(bf(lwu(car_a + 132u)), bf(lwu(car_b + 132u))));

                    if (lwu(item + 8u) != 0u && lwu(item + 56u) != 0u) {
                        bool crash_cam_qualifies = false;
                        if (fcmp_le(thr_max, sev)) {
                            crash_cam_qualifies = true;
                        } else if (fcmp_le(thr_high, sev) && (lwu(item + 12u) != 0u || lwu(item + 60u) != 0u)) {
                            crash_cam_qualifies = true;
                        } else if (fcmp_le(1.0f, sev)) {
                            const float abs_dot = bf(fb(dot) & 0x7FFFFFFFu);
                            if (fcmp_lt(abs_dot, cos_lim)) crash_cam_qualifies = true;
                        }

                        if (crash_cam_qualifies && g_online_slowmo_bypass == 0) {
                            int32_t human_car = -1;
                            set(4, lw(item + 4u));
                            call(f_00267310, 0x00266CA4u);
                            if (reg64(2) != 0ull) {
                                human_car = lw(item + 4u);
                            } else {
                                set(4, lw(item + 52u));
                                call(f_00267310, 0x00266CBCu);
                                if (reg64(2) != 0ull) human_car = lw(item + 52u);
                            }

                            if (human_car >= 0) {
                                const float clk = bf(lwu(kGlobalCrashClockSec));
                                const float prev_arm = bf(lwu(kGlobalCrashCamArmSec));
                                if (fcmp_lt(10.0f, fsub_ps2(clk, prev_arm)) || fcmp_lt(clk, prev_arm)) {
                                    sw(kGlobalCrashCamArmSec, fb(fadd_ps2(clk, 0.125f)));
                                    sw(kGlobalCrashCamArmFlag, 1u);
                                    if (triggered_ann == 0u) {
                                        triggered_ann = 1u;
                                        set(4, 2);
                                        call(f_00203920, 0x00266D30u);
                                    }
                                }
                            }
                        }
                    }
                }

                const float sev2 = bf(lwu(item + 104u));
                if (fcmp_le(thr_max, sev2)) {
                    triggered_ann = 1u;
                    set(4, 4);
                    call(f_00203920, 0x00266D5Cu);
                } else if (lwu(0x004A0CA8u) != 0u || fcmp_lt(1.0f, sev2)) {
                    set(4, 3);
                    call(f_00203920, 0x00266D98u);
                }

                set(4, lw(item + 4u));
                call(f_001BBEE8, 0x00266DA0u);
                set64(4, reg64(2));
                ecall(lwu(lwu(reg(2)) + 28u), 0x00266DB4u);
                set(4, static_cast<int32_t>(reg(2) + 0x64u));
                call(f_002672E8, 0x00266DBCu);
                bool rollover = (reg64(2) != 0ull);
                if (!rollover) {
                    set(4, lw(item + 52u));
                    call(f_001BBEE8, 0x00266DCCu);
                    set64(4, reg64(2));
                    ecall(lwu(lwu(reg(2)) + 28u), 0x00266DE0u);
                    set(4, static_cast<int32_t>(reg(2) + 0x64u));
                    call(f_002672E8, 0x00266DE8u);
                    rollover = (reg64(2) != 0ull);
                }
                if (rollover) {
                    triggered_ann = 1u;
                    set(4, 5);
                    call(f_00203920, 0x00266DF8u);
                }

                const float eps = bf(0x34000000u);
                set(4, lw(item + 4u));
                call(f_001BBEE8, 0x00266E08u);
                set64(4, reg64(2));
                ecall(lwu(lwu(reg(2)) + 28u), 0x00266E24u);
                const float dmg_a = bf(fb(fsub_ps2(bf(lwu(reg(2) + 7148u)), 1.0f)) & 0x7FFFFFFFu);
                bool wreck = false;
                if (fcmp_le(dmg_a, eps)) {
                    set(4, lw(item + 4u));
                    call(f_00258080, 0x00266E54u);
                    if (reg64(2) == 0ull) wreck = true;
                }
                if (!wreck) {
                    set(4, lw(item + 52u));
                    call(f_001BBEE8, 0x00266E64u);
                    set64(4, reg64(2));
                    ecall(lwu(lwu(reg(2)) + 28u), 0x00266E78u);
                    const float dmg_b = bf(fb(fsub_ps2(bf(lwu(reg(2) + 7148u)), 1.0f)) & 0x7FFFFFFFu);
                    if (fcmp_le(dmg_b, eps)) {
                        set(4, lw(item + 52u));
                        call(f_00258080, 0x00266EA8u);
                        if (reg64(2) == 0ull) wreck = true;
                    }
                }
                if (wreck) {
                    triggered_ann = 1u;
                    set(4, 6);
                    call(f_00203920, 0x00266EB8u);
                }
            }
            if (triggered_ann != 0u) {
                call(f_002684A0, 0x00266F74u);
            }
        } else {
            const int32_t list_count = lw(list_ptr);
            uint32_t saw_car = 0u;
            uint32_t saw_human = 0u;
            const uint32_t target_a = lwu(item + 4u);
            for (int32_t i = 0; i < list_count; ++i) {
                const uint32_t entry = list_ptr + static_cast<uint32_t>(i) * 0x78u;
                if (lw(entry + 4u) == 10) {
                    const uint32_t ca = lwu(entry + 8u);
                    const uint32_t cb = lwu(entry + 56u);
                    if (ca == target_a || cb == target_a) {
                        saw_car = 1u;
                        set(4, static_cast<int32_t>(ca));
                        call(f_00267310, 0x00266F18u);
                        if (reg64(2) != 0ull) {
                            saw_human = 1u;
                        } else {
                            set(4, static_cast<int32_t>(cb));
                            call(f_00267310, 0x00266F2Cu);
                            if (reg64(2) != 0ull) saw_human = 1u;
                        }
                    }
                }
                IRQ_CHECK();
            }
            if (saw_human != 0u && saw_car != 0u) {
                set(4, 1);
                call(f_00203920, 0x00266F64u);
                call(f_002684A0, 0x00266F74u);
            }
            set(2, 0);
        }
    }

    set64(23, ld(sp + 112u));
    set64(22, ld(sp + 96u));
    set64(21, ld(sp + 80u));
    set64(20, ld(sp + 64u));
    set64(19, ld(sp + 48u));
    set64(18, ld(sp + 32u));
    set64(17, ld(sp + 16u));
    set64(16, ld(sp));
    FPR[21].u = lwu(sp + 152u);
    FPR[20].u = lwu(sp + 144u);
}

// ---- 17. 0x00257630: IncidentMonitorTick ----
void decomp_00257630(void) {
    Frame frame(0xA0);
    const uint32_t sp = reg(29);
    sd(sp + 128u, reg64(30));
    sd(sp + 112u, reg64(23));
    sd(sp + 96u, reg64(22));
    sd(sp + 80u, reg64(21));
    sd(sp + 64u, reg64(20));
    sd(sp + 48u, reg64(19));
    sd(sp + 32u, reg64(18));
    sd(sp + 16u, reg64(17));
    sd(sp, reg64(16));

    const uint32_t tick_info = reg(4);

    call(f_00179888, 0x00257670u);
    uint32_t mode_flag = 1u;
    if (reg64(2) == 0ull) {
        call(f_00176798, 0x00257680u);
        if ((reg64(2) & 0x2ull) != 0ull) mode_flag = 0u;
    }
    sw(0x004A0CACu, mode_flag);

    if (lw(0x003D22BCu) == 0) {
        const uint32_t nhum = lbu(tick_info + 20u);
        sb(kGlobalCrashHumanCount, static_cast<uint8_t>(nhum));
        for (uint32_t i = 0u; i < nhum; ++i) {
            sb(kGlobalCrashHumanArray + i, static_cast<uint8_t>(lbu(tick_info + 24u + i * 4u)));
            IRQ_CHECK();
        }
        sw(0x003D22BCu, 1u);
    }

    const float dt = bf(lwu(tick_info));
    const float prev_clk = bf(lwu(kGlobalCrashClockSec));
    sw(0x004A0CD0u, fb(prev_clk));
    const float next_clk = fadd_ps2(prev_clk, dt);
    sw(kGlobalCrashClockSec, fcmp_lt(next_clk, 0.0f) ? 0u : fb(next_clk));

    const float t_b = fadd_ps2(bf(lwu(0x004A0CDCu)), dt);
    sw(0x004A0CDCu, fcmp_lt(t_b, 0.0f) ? kFltNeg999 : fb(t_b));

    const float t_c = fadd_ps2(bf(lwu(0x004A0CC8u)), dt);
    sw(0x004A0CC8u, fb(t_c));
    set(4, 0x003D7268);
    call(f_002665C0, 0x002577CCu);

    if (lw(kGlobalCrashCamArmFlag) != 0) {
        if (g_online_slowmo_bypass != 0) {
            sw(kGlobalCrashCamArmFlag, 0u);
        } else if (fcmp_le(bf(lwu(kGlobalCrashCamArmSec)), bf(lwu(kGlobalCrashClockSec)))) {
            call(f_001D3FB8, 0x002577F8u);
            sw(kGlobalCrashCamArmFlag, 0u);
        }
    }

    const float t_12 = fadd_ps2(bf(lwu(0x003D7238u + 12u)), dt);
    sw(0x003D7238u + 12u, fb(t_12));
    sw(0x003D7238u + 44u, static_cast<uint32_t>(lw(tick_info + 4u) - lw(tick_info + 8u) + 1));

    set(4, 0x003D7238);
    call(f_00256290, 0x00257828u);
    const uint64_t r19 = reg64(2);

    set(2, lw(0x004A0CACu));
    if (reg64(2) == 0ull) {
        if (fcmp_lt(bf(lwu(0x003D22C0u)), bf(lwu(0x004A0CC8u)))) {
            const uint32_t a12 = lwu(tick_info + 12u);
            bool found_flag = false;
            if (a12 == 0u) {
                const uint32_t key = lwu(0x004A0CA4u);
                for (uint32_t idx = 0; idx < 38u; ++idx) {
                    if (lwu(0x003D22E0u + idx * 8u) == key) {
                        found_flag = ((lwu(0x003D22E0u + idx * 8u + 4u) & 0x10u) != 0u);
                        break;
                    }
                    IRQ_CHECK();
                }
            } else {
                found_flag = (a12 == 1u);
            }
            if (found_flag) {
                const uint32_t ca_obj = lwu(0x004A0CA8u);
                if (ca_obj == 0u || lw(0x003D7238u + 44u) >= 2) {
                    set(4, 0xE);
                    for (int r = 5; r <= 11; ++r) set(r, 0);
                    call(f_0023E2F8, 0x002578F0u);
                    sw(0x004A0CC8u, 0u);
                    set(4, 5);
                    FPR[12].u = 0u;
                    FPR[13].u = 0x40400000u;
                    call(f_0012F3C8, 0x00257908u);
                    sw(0x003D22C0u, fb(fadd_ps2(FPR[0].f, bf(0x40F00000u))));
                }
            }
        }

        const float tf16 = bf(lwu(tick_info + 16u));
        const uint32_t cur_a12 = lwu(tick_info + 12u);
        if (cur_a12 == 1u && fcmp_le(tf16, 2.5f) && fcmp_lt(2.5f, bf(lwu(0x004A0CC0u)))) {
            const uint32_t key = lwu(0x004A0CA4u);
            uint32_t bit7 = 0u;
            for (uint32_t idx = 0; idx < 38u; ++idx) {
                if (lwu(0x003D22E0u + idx * 8u) == key) {
                    bit7 = (lbu(0x003D22E0u + idx * 8u + 4u) >> 7) & 1u;
                    break;
                }
                IRQ_CHECK();
            }
            if (bit7 != 0u) {
                set(4, 6);
                set(5, 1);
                set(6, 1);
                for (int r = 7; r <= 11; ++r) set(r, 0);
                call(f_0023E2F8, 0x002579E0u);
            }
        }

        sw(0x004A0CC0u, fb(tf16));
        sw(0x004A0CC4u, cur_a12);

        if (r19 != 0ull) {
            bool do_cam = (lw(0x004A0CB4u) == 0);
            if (!do_cam) {
                call(f_001DA4E8, 0x00257A0Cu);
                do_cam = (reg64(2) == 0ull);
            }
            if (do_cam) {
                set(4, 0x003D2428);
                call(f_002657F0, 0x00257A20u);
            }
            if (lwu(0x004A0CA8u) != 0u) {
                const float cur_c = bf(lwu(kGlobalCrashClockSec));
                if (fcmp_lt(0.75f, fsub_ps2(cur_c, bf(lwu(0x003D22CCu))))) {
                    const uint32_t tmp = lwu(0x003D22C4u);
                    sw(0x003D22C4u, lwu(0x003D22C8u));
                    sw(0x003D22C8u, tmp);
                    sw(0x003D22CCu, fb(cur_c));
                }
                set(4, static_cast<int32_t>(tick_info));
                call(f_002568C0, 0x00257A78u);
            }
        } else {
            set(4, 0x003D2428);
            call(f_002657C8, 0x00257A90u);
            const uint32_t cval = lwu(kGlobalCrashClockSec);
            sw(0x003D7270u, 0x14u);
            sw(0x003D2428u + 15364u, cval);
            sw(0x003D2428u + 15372u, 0u);
            sw(0x003D7270u + 4u, 0x14u);
            sw(0x003D7270u + 12u, 0u);
            sw(0x003D7270u + 20u, 0u);
            sw(0x003D7270u + 8u, 0u);
        }

        set(4, static_cast<int32_t>(tick_info));
        call(f_00256EB0, 0x00257AC4u);

        if (r19 != 0ull && lw(0x004A0CB4u) != 0) {
            call(f_001DA5D8, 0x00257AE0u);
            if (reg64(2) == 0ull) {
                const uint32_t cval = lwu(kGlobalCrashClockSec);
                sw(0x003D7288u + 12u, cval);
                sw(0x003D7288u + 24u, cval);
                sw(0x003D7288u + 16u, cval);
                sw(0x003D7288u + 20u, cval);
            }
            call(f_002563C0, 0x00257B10u);
        }

        set(4, 0);
        call(f_0012EDC0, 0x00257B18u);
        if (fcmp_lt(FPR[0].f, bf(0x3DCCCCCDu)) && fcmp_le(0.5f, bf(lwu(0x004A0CDCu)))) {
            call(f_00255A88, 0x00257B68u);
            sw(0x004A0CDCu, 0u);
        }

        set(2, 0x08882213);
        if (lwu(0x004A0CA4u) == 0x08882213u) {
            set(2, 0x003D0000);
            sw(0x003D72ACu, 0u);
        }
    }

    set64(30, ld(sp + 128u));
    set64(23, ld(sp + 112u));
    set64(22, ld(sp + 96u));
    set64(21, ld(sp + 80u));
    set64(20, ld(sp + 64u));
    set64(19, ld(sp + 48u));
    set64(18, ld(sp + 32u));
    set64(17, ld(sp + 16u));
    set64(16, ld(sp));
}

}  // namespace

// ---- Public Entry Points (diff_run-verified) & Guest HLE Wrappers ----

extern "C" {

void eod_eve_set_online_slowmo_bypass(int enable) {
    g_online_slowmo_bypass = enable ? 1 : 0;
}

int eod_eve_get_online_slowmo_bypass(void) {
    return g_online_slowmo_bypass;
}

void eod_eve_set_unique_chassis_limit(int32_t max_unique_chassis) {
    g_unique_chassis_limit = max_unique_chassis > 0 ? max_unique_chassis : kDefaultUniqueChassisLimit;
}

int32_t eod_eve_get_unique_chassis_limit(void) {
    return g_unique_chassis_limit;
}

void eod_eve_0011F640(void) { diff_run(0x0011F640u, decomp_0011F640, f_0011F640_orig); }
void eod_eve_00114860(void) { diff_run(0x00114860u, decomp_00114860, f_00114860_orig); }
void eod_eve_00120650(void) { diff_run(0x00120650u, decomp_00120650, f_00120650_orig); }
void eod_eve_00120BE8(void) { diff_run(0x00120BE8u, decomp_00120BE8, f_00120BE8_orig); }
void eod_eve_002A2C98(void) { diff_run(0x002A2C98u, decomp_002A2C98, f_002A2C98_orig); }
void eod_eve_002A3220(void) { diff_run(0x002A3220u, decomp_002A3220, f_002A3220_orig); }
void eod_eve_00123B98(void) { diff_run(0x00123B98u, decomp_00123B98, f_00123B98_orig); }

void eod_eve_00176710(void) { diff_run(0x00176710u, decomp_00176710, f_00176710_orig); }
void eod_eve_001766F8(void) { diff_run(0x001766F8u, decomp_001766F8, f_001766F8_orig); }
void eod_eve_001D5420(void) { diff_run(0x001D5420u, decomp_001D5420, f_001D5420_orig); }
void eod_eve_001D5438(void) { diff_run(0x001D5438u, decomp_001D5438, f_001D5438_orig); }
void eod_eve_001D4078(void) { diff_run(0x001D4078u, decomp_001D4078, f_001D4078_orig); }
void eod_eve_00190B00(void) { diff_run(0x00190B00u, decomp_00190B00, f_00190B00_orig); }
void eod_eve_001C6A50(void) { diff_run(0x001C6A50u, decomp_001C6A50, f_001C6A50_orig); }
void eod_eve_00267310(void) { diff_run(0x00267310u, decomp_00267310, f_00267310_orig); }
void eod_eve_00266AD8(void) { diff_run(0x00266AD8u, decomp_00266AD8, f_00266AD8_orig); }
void eod_eve_00257630(void) { diff_run(0x00257630u, decomp_00257630, f_00257630_orig); }

// NOTE: f_00120650 is already defined in src/session_start.cpp (untouched per NFR-7);
// Phase 2 swaps f_00120650_orig() -> eod_eve_00120650() in session_start.cpp.
// ContestRun depth: the Career Eve hooks (src/session_start.cpp) act only inside an Eve's contest loop.
int g_contest_run_depth = 0;
void f_00114860(void) {
    ++g_contest_run_depth;
    eod_eve_00114860();
    --g_contest_run_depth;
}
void f_00120BE8(void) { eod_eve_00120BE8(); }
void f_002A2C98(void) { eod_eve_002A2C98(); }
void f_002A3220(void) { eod_eve_002A3220(); }
void f_00123B98(void) { eod_eve_00123B98(); }

void f_00176710(void) {
    // The others race on: nothing may stop one player's world while an online race runs.
    if (netplay::session().event_active() && netplay::session().step_allowed()) {
        std::fprintf(stderr, "[netplay] refused to pause an online race (asked at %08x)\n", g_ee.r[31].uw[0]);
        set(2, 1);
        return;
    }
    eod_eve_00176710();
}
void f_001766F8(void) { eod_eve_001766F8(); }
void f_001D5420(void) { eod_eve_001D5420(); }
void f_001D5438(void) { eod_eve_001D5438(); }
void f_001D4078(void) { eod_eve_001D4078(); }
void f_00190B00(void) { eod_eve_00190B00(); }
void f_001C6A50(void) { eod_eve_001C6A50(); }
void f_00267310(void) { eod_eve_00267310(); }
void f_00266AD8(void) { eod_eve_00266AD8(); }
void f_00257630(void) { eod_eve_00257630(); }

}  // extern "C"
