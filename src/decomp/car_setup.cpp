// What a car is built from: engine, gears, driver aids, wheels and collision shapes.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00128ED0(void), f_0012DC30(void), f_0012E870(void), f_0012F3C8(void), f_0012F4F0(void), f_00137750(void), f_00137940(void);
void f_0013B3B0(void), f_0013D3C8(void), f_001766E8(void), f_00176768(void), f_00176778(void), f_00177288(void), f_00177328(void);
void f_00179608(void), f_00179A08(void), f_0017AF80(void), f_0017AFF8(void), f_0017B050(void), f_0017B470(void), f_0017B530(void);
void f_0017D860(void), f_0017D898(void), f_0017DA48(void), f_001832A8(void), f_00184FE0(void), f_00185018(void), f_00185248(void);
void f_00186250(void), f_00186DC8(void), f_00187248(void), f_00187BE8(void), f_0018A948(void), f_0018A950(void), f_0018AA90(void);
void f_0018AFE0(void), f_0018D878(void), f_0018DA38(void), f_0019D738(void), f_001A0630(void), f_001A0D78(void), f_001A9EA8(void);
void f_001AA038(void), f_001AA070(void), f_001AA1D0(void), f_001AA408(void), f_001AEE98(void), f_001B3180(void), f_001B3190(void);
void f_001B47E8(void), f_001BBED0(void), f_001BFA30(void), f_001D3F98(void), f_001D92A8(void), f_001DA388(void), f_001DD050(void);
void f_001DD2F8(void), f_001DD500(void), f_001DD760(void), f_001E0648(void), f_001E0788(void), f_001F0D78(void), f_00203238(void);
void f_00205BD8(void), f_00205EA0(void), f_002066C8(void), f_00238440(void), f_0023C400(void), f_0023CC10(void), f_002DCCE8(void);
void f_002DCE40(void), f_002DD250(void), f_002DD4F8(void), f_002DD5B8(void), f_002DD710(void), f_002DD718(void), f_002DE250(void);
void f_00331E48(void), f_00333398(void), f_00333400(void), f_00333438(void), f_00333470(void), f_003352C8(void), f_0034CBE8(void);
void f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_00184098(void) {
    Frame frame(0x10);
    i32(0x3CE4D8) = 1;
    i32(0x44AD70) = 0;
    i32(0x44AD74) = 0;
    i32(0x44AD6C) = 0;
    i32(0x44AD64) = 0;
    i32(0x44AD60) = 0;
    i32(0x44AD68) = 0;
    call(f_001832A8, 0x1840D8);
    return ret(1);
}
DECOMP_PORT(00184098, kDiffNoResult)

static void decomp_001840E8(void) {
    return ret(i32(0x3CE4D8));
}
DECOMP_PORT(001840E8, 0)

static void decomp_001840F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    if (i32(self + 0x2F8) == 0) {
        v12 = 0;
        if (call(f_001AA038, 0x184118, self + 0x98) == 0) return ret(v12);
    }
    v12 = 1;
    return ret(v12);
}
DECOMP_PORT(001840F8, 0)

static void decomp_00184138(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    if (i32(self + 0x2F8) == 0) {
        v12 = 0;
        if (call(f_001AA038, 0x184158, self + 0xA8) == 0) return ret(v12);
    }
    v12 = 1;
    return ret(v12);
}
DECOMP_PORT(00184138, 0)

static void decomp_00184178(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    if (i32(self + 0x2F8) == 0 && call(f_001AA038, 0x1841A0, self + 0x78) == 0) {
        v18 = 0;
        if (call(f_001AA038, 0x1841B0, self + 0x88) == 0) return ret(v18);
    }
    v18 = 1;
    return ret(v18);
}
DECOMP_PORT(00184178, 0)

static void decomp_001841D8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x2F0));
}
DECOMP_PORT(001841D8, 0)

static void decomp_001841E0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x2EC));
}
DECOMP_PORT(001841E0, kDiffFloatRet)

static void decomp_001841E8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x2E8));
}
DECOMP_PORT(001841E8, kDiffFloatRet)

static void decomp_001841F0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x64) != 0);
}
DECOMP_PORT(001841F0, 0)

static void decomp_00184200(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x60));
}
DECOMP_PORT(00184200, 0)

static void decomp_00184208(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x74));
}
DECOMP_PORT(00184208, 0)

static void decomp_00184210(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x58));
}
DECOMP_PORT(00184210, 0)

static void decomp_00184218(void) {
    const int32_t self = arg(0);
    i32(self + 0x2E0) = 0;
    int32_t v1 = i32(self + 8);
    Num r2 = f32(self + 0x2E0);
    i32(self + 0x2E4) = 0;
    f32(self + 0x2D4) = r2;
    f32(self + 0x2D0) = r2;
    f32(self + 0x2CC) = r2;
    f32(self + 0x2C8) = r2;
    f32(self + 0x2DC) = r2;
    f32(self + 0x2D8) = r2;
    if (v1 < 0) return ret(v1);
    return tail(f_00333398, v1);
}
DECOMP_PORT(00184218, kDiffNoResult)

static void decomp_00184258(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    i32(self + 0x318) = b;
    if (b == 0) {
        int32_t v2 = i32(self + 8);
        if (v2 >= 0) return tail(f_00333398, v2);
    }
    return;
}
DECOMP_PORT(00184258, 0)

static void decomp_00184280(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v56;
    int32_t v59;
    if (call(f_001AA070, 0x1842A0, self + 0x258) != 0) call(f_00179608, 0x1842B4, i32(self + 4), 2, 0);
    if (call(f_001AA070, 0x1842BC, self + 0x268) != 0) call(f_00179608, 0x1842D0, i32(self + 4), 1, 0);
    if (call(f_001AA070, 0x1842D8, self + 0x278) != 0) call(f_00179608, 0x1842EC, i32(self + 4), 3, 0);
    if (call(f_001AA070, 0x1842F4, self + 0x248) != 0) call(f_00179608, 0x184308, i32(self + 4), 0, 0);
    int32_t i = 0;
    int32_t v49 = self + 0x288;
    for (;;) {
        v56 = i;
        if (call(f_001AA070, 0x184334, v49) != 0) {
            v59 = call(f_00179608, 0x184348, i32(self + 4), 4, v56);
            break;
        }
        v49 += 0x10;
        ++i;
        v59 = i < 4;
        if (v59 == 0) break;
    }
    return ret(v59);
}
DECOMP_PORT(00184280, 0)

static void decomp_00184360(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v7
    f32(self + 0x20) = max(0.0f, min(x0, 1.0f));
    return ret_f(1.0f);
}
DECOMP_PORT(00184360, kDiffFloatRet)

static void decomp_00184380(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x50) = b;
    return;
}
DECOMP_PORT(00184380, 0)

static void decomp_00184388(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x50));
}
DECOMP_PORT(00184388, 0)

static void decomp_00184390(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x28));
}
DECOMP_PORT(00184390, kDiffFloatRet)

static void decomp_00184398(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v15
    return ret_f(min(max(1.1f - f32(self + 0x1C) * 1.2f, 0.0f), 1.0f));
}
DECOMP_PORT(00184398, kDiffFloatRet)

static void decomp_001843E0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v7
    return ret_f(min(1.0f, f32(self + 0x14) + f32(self + 0x18)));
}
DECOMP_PORT(001843E0, kDiffFloatRet)

static void decomp_00184400(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v7
    return ret_f(min(1.0f, f32(self + 0x20) + f32(self + 0x24)));
}
DECOMP_PORT(00184400, kDiffFloatRet)

static void decomp_00184420(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r15 = f32(self + 0xC);
    Num r24 = max(min(-1.0f, r15), min(r15 + f32(self + 0x10), max(1.0f, r15)));
    int32_t v25 = call_at(i32(i32(self) + 0x54), 0x184478, self, x0);
    if (v25 != 0) r24 = f32(self + 0xC);
    if (15.555555f < x0) {
        v25 = 0x3D0000;
        if (i32(self + 0x304) == 0) r24 *= (min(x0, 44.444447f) * -0.017307691f + 1.2692307f - 1.0f) * f32(v25 - 0x1B44) + 1.0f;
    }
    Num r52 = r24;
    if (0.0f < x0) {
        v25 = i32(self + 0x300);
        if (v25 == 0) {
            Num r66 = max(0.0f, min(x0 * 0.022222223f, 1.0f));
            r52 = r24 * (1.0f - r66 * 0.5f) * (1.0f - r66 * 0.6f);
        }
    }
    return ret_f(r52, v25);
}
DECOMP_PORT(00184420, kDiffFloatRet)

static void decomp_00184588(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = b < i32(self + 0x50);
    i32(self + 0x54) = b;
    if (v3 != 0) i32(self + 0x50) = b;
    return ret(v3);
}
DECOMP_PORT(00184588, 0)

static void decomp_001845A8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v3
    f32(self + 0x2E4) = x1;
    f32(self + 0x2E0) = x0;
    return;
}
DECOMP_PORT(001845A8, 0)

static void decomp_001845B8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    // reads register 2 on entry: v4
    f32(self + 0x2DC) = x2;
    f32(self + 0x2D4) = x0;
    f32(self + 0x2D8) = x1;
    return;
}
DECOMP_PORT(001845B8, 0)

static void decomp_001845C8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    // reads register 2 on entry: v4
    f32(self + 0x2D0) = x2;
    f32(self + 0x2C8) = x0;
    f32(self + 0x2CC) = x1;
    return;
}
DECOMP_PORT(001845C8, 0)

static void decomp_001845D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v19;
    Num r8 = f32(0x3CE4C4);
    if (call(f_001766E8, 0x1845F8) != 0) {
        v19 = i32(self + 8);
    } else if (call(f_001BFA30, 0x184608) != 0) {
        v19 = i32(self + 8);
    } else if (call(f_001F0D78, 0x184618) != 0) {
        v19 = i32(self + 8);
    } else {
        v19 = i32(self + 8);
        if (i32(self + 0x68) != 0 && i32(self + 0x318) != 0) {
            call(f_00333400, 0x184654, v19, Num(f32(self + 0x2C8) * r8 + f32(self + 0x2D0)));
            call(f_00333438, 0x184670, i32(self + 8), Num(f32(self + 0x2D4) * r8), Num(f32(self + 0x2D8)), Num(f32(self + 0x2DC) * r8));
            return tail(frame, f_00333470, i32(self + 8), Num(abs(f32(self + 0x2E0) * r8) * 0.4f), Num(abs(f32(self + 0x2E4))));
        }
    }
    return tail(frame, f_00333398, v19);
}
DECOMP_PORT(001845D8, kDiffNoResult)

static void decomp_001846C0(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    i32(frame.sp + 0x64) = self + 0x2FC;
    int32_t v22 = call(f_0013D3C8, 0x184718, i32(self + 4));
    f32(self + 0x34) = 1.0f;
    i32(self + 0x2F8) = 0;
    i32(self + 0x2FC) = 0;
    i32(self + 8) = v22;
    f32(self + 0x38) = 0.05f;
    f32(self + 0x44) = 0.15f;
    f32(self + 0x4C) = 0.9f;
    f32(self + 0x3C) = 0.5f;
    f32(self + 0x48) = 0.1f;
    f32(self + 0x2C) = 0.05f;
    f32(self + 0x40) = 0.9f;
    f32(self + 0x30) = 0.1f;
    call(f_00137940, 0x184794, i32(self + 0x314), 0x3F95C0 /* "steer_dead_spot" */, self + 0x2C);
    call(f_00137940, 0x1847A8, i32(self + 0x314), 0x3F95D0 /* "throttle_dead_spot" */, self + 0x38);
    call(f_00137940, 0x1847BC, i32(self + 0x314), 0x3F95E8 /* "brake_dead_spot" */, self + 0x44);
    call(f_00137940, 0x1847D0, i32(self + 0x314), 0x3F95F8 /* "steer_overshoot" */, self + 0x30);
    call(f_00137940, 0x1847E4, i32(self + 0x314), 0x3F9608 /* "throttle_overshoot" */, self + 0x3C);
    call(f_00137940, 0x1847F8, i32(self + 0x314), 0x3F9620 /* "brake_overshoot" */, self + 0x48);
    call(f_00137940, 0x18480C, i32(self + 0x314), 0x3F9630 /* "steer_speed" */, self + 0x34);
    call(f_00137940, 0x184820, i32(self + 0x314), 0x3F9640 /* "throttle_speed" */, self + 0x40);
    call(f_00137940, 0x184834, i32(self + 0x314), 0x3F9650 /* "brake_speed" */, self + 0x4C);
    call(f_00137940, 0x184848, i32(self + 0x314), 0x3F9660 /* "nonlinear_steering" */, self + 0x6C);
    call(f_00137750, 0x18485C, i32(self + 0x314), 0x3F9678 /* "force_feedback" */, self + 0x68);
    call(f_00137750, 0x184870, i32(self + 0x314), 0x3F9688 /* "game_pad" */, self + 0x2F8);
    call(f_00137750, 0x184884, i32(self + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x64));
    call(f_00137940, 0x184898, i32(self + 0x314), 0x3F96A8 /* "speed_sens_steering" */, 0x3CE4BC);
    Num r137 = f32(self + 0x6C);
    Num r139 = f32(0x3CE4BC);
    Num r144 = f32(self + 0x34);
    Num r146 = f32(self + 0x40);
    Num r149 = f32(self + 0x4C);
    int32_t v150 = i32(self);
    f32(self + 0x70) = max(0.0f, min(r137 - 1.0f, 1.0f));
    f32(self + 0x6C) = max(0.0f, min(r137, 1.0f));
    f32(0x3CE4BC) = max(0.0f, min(r139, 1.0f));
    int32_t v157 = i32(v150 + 0x54);
    f32(self + 0x34) = max(0.02f, r144);
    f32(self + 0x40) = max(0.02f, r146);
    f32(self + 0x4C) = max(0.02f, r149);
    if (call_at(v157, 0x184908, self) != 0) f32(self + 0x6C) = 0.0f;
    call(f_003352C8, 0x18492C, i32(self + 0x68), i32(self + 8));
    i32(frame.sp + 0xE4) = self + 0x188;
    i32(frame.sp + 0x78) = frame.sp + 0x20;
    uint64_t v178 = u64(0x3F9700);
    u64(frame.sp) = u64(0x3F96F8);
    u64(frame.sp + 8) = v178;
    uint64_t v182 = u64(0x3F9750);
    u64(frame.sp + 0x10) = u64(0x3F9748);
    u64(frame.sp + 0x18) = v182;
    i32(frame.sp + 0x6C) = self + 0xA8;
    i32(frame.sp + 0x80) = self + 0xC8;
    i32(frame.sp + 0x88) = self + 0xD8;
    i32(frame.sp + 0x98) = self + 0xE8;
    i32(frame.sp + 0xA0) = self + 0xF8;
    i32(frame.sp + 0xC0) = self + 0x248;
    i32(frame.sp + 0xC8) = self + 0x258;
    i32(frame.sp + 0xD0) = self + 0x268;
    i32(frame.sp + 0xD8) = self + 0x278;
    i32(frame.sp + 0x74) = self + 0xB8;
    i32(frame.sp + 0xAC) = self + 0x108;
    i32(frame.sp + 0xB4) = self + 0x118;
    i32(frame.sp + 0xD4) = self + 0x158;
    i32(frame.sp + 0xC4) = self + 0x138;
    i32(frame.sp + 0xCC) = self + 0x148;
    i32(frame.sp + 0xDC) = self + 0x168;
    i32(frame.sp + 0xE0) = self + 0x178;
    i32(frame.sp + 0xBC) = self + 0x128;
    i32(frame.sp + 0xE8) = self + 0x1A8;
    i32(frame.sp + 0x68) = self + 0x1B8;
    i32(frame.sp + 0x70) = self + 0x1C8;
    i32(frame.sp + 0x94) = self + 0x30C;
    i32(frame.sp + 0x8C) = self + 0x308;
    i32(frame.sp + 0xA4) = frame.sp + 0x60;
    i32(frame.sp + 0x7C) = self + 0x1D8;
    i32(frame.sp + 0x84) = self + 0x1E8;
    i32(frame.sp + 0x90) = self + 0x1F8;
    i32(frame.sp + 0x9C) = self + 0x208;
    i32(frame.sp + 0xA8) = self + 0x218;
    i32(frame.sp + 0xB0) = self + 0x228;
    i32(frame.sp + 0xB8) = self + 0x238;
    call(f_001AA1D0, 0x184AA4, i32(frame.sp), i32(frame.sp + 0x10), i32(self + 0x314));
    call(f_001AA408, 0x184AB8, self + 0x288, i32(frame.sp), i32(self + 0x314));
    call(f_001AA1D0, 0x184AC8, i32(frame.sp + 4), i32(frame.sp + 0x14), i32(self + 0x314));
    call(f_001AA408, 0x184ADC, self + 0x298, i32(frame.sp + 4), i32(self + 0x314));
    call(f_001AA1D0, 0x184AEC, i32(frame.sp + 8), i32(frame.sp + 0x18), i32(self + 0x314));
    call(f_001AA408, 0x184B00, self + 0x2A8, i32(frame.sp + 8), i32(self + 0x314));
    call(f_001AA1D0, 0x184B10, i32(frame.sp + 0xC), i32(frame.sp + 0x1C), i32(self + 0x314));
    call(f_001AA408, 0x184B20, self + 0x2B8, i32(frame.sp + 0xC), i32(self + 0x314));
    call(f_001AA408, 0x184B38, self + 0x78, 0x3F9758 /* "steer_left" */, i32(self + 0x314));
    call(f_001AA408, 0x184B4C, self + 0x88, 0x3F9768 /* "steer_right" */, i32(self + 0x314));
    call(f_001AA408, 0x184B5C, i32(frame.sp + 0xE4), 0x3F9778 /* "steer2_left" */, i32(self + 0x314));
    call(f_001AA408, 0x184B70, self + 0x198, 0x3F9788 /* "steer2_right" */, i32(self + 0x314));
    call(f_001AA408, 0x184B84, self + 0x98, 0x3F9798 /* "throttle" */, i32(self + 0x314));
    call(f_001AA408, 0x184B98, i32(frame.sp + 0x6C), 0x3F97A8 /* "braking" */, i32(self + 0x314));
    call(f_001AA408, 0x184BAC, i32(frame.sp + 0x80), 0x3F97B0 /* "dig_throttle" */, i32(self + 0x314));
    call(f_001AA408, 0x184BC0, i32(frame.sp + 0x88), 0x3F97C0 /* "dig_braking" */, i32(self + 0x314));
    call(f_001AA408, 0x184BD4, i32(frame.sp + 0x98), 0x3F97D0 /* "throttle2" */, i32(self + 0x314));
    call(f_001AA408, 0x184BE8, i32(frame.sp + 0xA0), 0x3F97E0 /* "braking2" */, i32(self + 0x314));
    call(f_001AA408, 0x184BFC, i32(frame.sp + 0xC0), 0x3F97F0 /* "view" */, i32(self + 0x314));
    call(f_001AA408, 0x184C10, i32(frame.sp + 0xC8), 0x3F97F8 /* "race_info" */, i32(self + 0x314));
    call(f_001AA408, 0x184C24, i32(frame.sp + 0xD0), 0x3F9808 /* "car_info" */, i32(self + 0x314));
    call(f_001AA408, 0x184C38, i32(frame.sp + 0xD8), 0x3F9818 /* "mirror_control" */, i32(self + 0x314));
    call(f_001AA408, 0x184C4C, i32(frame.sp + 0x74), 0x3F9828 /* "e_brake" */, i32(self + 0x314));
    call(f_001AA408, 0x184C60, i32(frame.sp + 0xAC), 0x3F9830 /* "reverse" */, i32(self + 0x314));
    call(f_001AA408, 0x184C74, i32(frame.sp + 0xB4), 0x3F9838 /* "alt_reverse" */, i32(self + 0x314));
    call(f_001AA408, 0x184C88, i32(frame.sp + 0xD4), 0x3F9848 /* "clutch" */, i32(self + 0x314));
    call(f_001AA408, 0x184C9C, i32(frame.sp + 0xC4), 0x3F9850 /* "upshift" */, i32(self + 0x314));
    call(f_001AA408, 0x184CB0, i32(frame.sp + 0xCC), 0x3F9858 /* "downshift" */, i32(self + 0x314));
    call(f_001AA408, 0x184CC4, i32(frame.sp + 0xDC), 0x3F9868 /* "help" */, i32(self + 0x314));
    call(f_001AA408, 0x184CD8, i32(frame.sp + 0xE0), 0x3F9870 /* "airlift" */, i32(self + 0x314));
    call(f_001AA408, 0x184CEC, i32(frame.sp + 0xBC), 0x3F9878 /* "horn" */, i32(self + 0x314));
    call(f_001AA408, 0x184D00, i32(frame.sp + 0xE8), 0x3F9880 /* "look_left" */, i32(self + 0x314));
    call(f_001AA408, 0x184D14, i32(frame.sp + 0x68), 0x3F9890 /* "look_right" */, i32(self + 0x314));
    call(f_001AA408, 0x184D28, i32(frame.sp + 0x70), 0x3F98A0 /* "look_back" */, i32(self + 0x314));
    call(f_00137940, 0x184D40, i32(self + 0x314), 0x3F98B0 /* "ff_deadband_width" */, 0x3CE4C0);
    call(f_00137940, 0x184D58, i32(self + 0x314), 0x3F98C8 /* "ff_torque_gain" */, 0x3CE4C4);
    call(f_00137940, 0x184D70, i32(self + 0x314), 0x3F98D8 /* "ff_inband_damping" */, 0x3CE4C8);
    call(f_00137940, 0x184D88, i32(self + 0x314), 0x3F98F0 /* "ff_outband_damping" */, 0x3CE4CC);
    call(f_00137940, 0x184DA0, i32(self + 0x314), 0x3F9908 /* "ff_inband_spring" */, 0x3CE4D0);
    call(f_00137940, 0x184DB8, i32(self + 0x314), 0x3F9920 /* "ff_outband_spring" */, 0x3CE4D4);
    i32(self + 0x2FC) = 0;
    call(f_00137750, 0x184DD0, i32(self + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x64));
    i32(self + 0x30C) = 0;
    i32(self + 0x308) = 1;
    call(f_00137750, 0x184DF0, i32(self + 0x314), 0x3F9938 /* "digital_braking" */, i32(frame.sp + 0x94));
    call(f_00137750, 0x184E04, i32(self + 0x314), 0x3F9948 /* "digital_throttle" */, i32(frame.sp + 0x8C));
    int32_t v519 = i32(self + 0x314);
    i32(frame.sp + 0x60) = 0;
    call(f_00137750, 0x184E18, v519, 0x3F9960 /* "has_pedals" */, i32(frame.sp + 0xA4));
    int32_t v526 = i32(frame.sp + 0x7C);
    if (i32(frame.sp + 0x60) != 0) {
        call(f_00331E48, 0x184E2C, 0x3F9960 /* "has_pedals" */);
        i32(self + 0x30C) = 0;
        i32(self + 0x308) = 0;
        v526 = i32(frame.sp + 0x7C);
    }
    int32_t v533 = 0;
    call(f_001A9EA8, 0x184E48, v526, 0x3F9970 /* "Button 6" */);
    int32_t v539 = i32(frame.sp + 0x78);
    call(f_001A9EA8, 0x184E5C, i32(frame.sp + 0x84), 0x3F9980 /* "Button 7" */);
    call(f_001A9EA8, 0x184E6C, i32(frame.sp + 0x90), 0x3F9990 /* "Button 1" */);
    call(f_001A9EA8, 0x184E7C, i32(frame.sp + 0x9C), 0x3F99A0 /* "Button 2" */);
    call(f_001A9EA8, 0x184E8C, i32(frame.sp + 0xA8), 0x3F9708 /* "POV Front" */);
    call(f_001A9EA8, 0x184E9C, i32(frame.sp + 0xB0), 0x3F9728 /* "POV Left" */);
    call(f_001A9EA8, 0x184EAC, i32(frame.sp + 0xB8), 0x3F9738 /* "POV Right" */);
    int32_t v574 = 1;
    for (;;) {
        call(f_003A7068, 0x184EC4, v539, 0x3F99B0 /* "free_g%d" */, v574, 0x400000 /* "rdtrdmg.sfx" */);
        int32_t v582 = v533 * 0x10;
        v533 = v574;
        call(f_001AA408, 0x184EE0, self + v582 + 0x1D8, v539, i32(self + 0x314));
        v574 = v533 + 1;
        if (v533 >= 6) {
            call(f_001AA408, 0x184F00, i32(frame.sp + 0xB8), 0x3F99C0 /* "free_reverse" */, i32(self + 0x314));
            int32_t v598 = i32(self + 8);
            i32(self + 0x1CC) = v598;
            i32(self + 0x7C) = v598;
            i32(self + 0x8C) = v598;
            i32(self + 0x18C) = v598;
            i32(self + 0x19C) = v598;
            i32(self + 0x9C) = v598;
            i32(self + 0xAC) = v598;
            i32(self + 0xBC) = v598;
            i32(self + 0xEC) = v598;
            i32(self + 0xFC) = v598;
            i32(self + 0xCC) = v598;
            i32(self + 0xDC) = v598;
            i32(self + 0x10C) = v598;
            i32(self + 0x11C) = v598;
            i32(self + 0x13C) = v598;
            i32(self + 0x14C) = v598;
            i32(self + 0x15C) = v598;
            i32(self + 0x12C) = v598;
            i32(self + 0x17C) = v598;
            i32(self + 0x24C) = v598;
            i32(self + 0x25C) = v598;
            i32(self + 0x26C) = v598;
            i32(self + 0x27C) = v598;
            i32(self + 0x16C) = v598;
            i32(self + 0x1AC) = v598;
            i32(self + 0x1BC) = v598;
            i32(self + 0x2BC) = v598;
            i32(self + 0x28C) = v598;
            i32(self + 0x2AC) = v598;
            i32(self + 0x29C) = v598;
            return ret(v598);
        }
    }
}
DECOMP_PORT(001846C0, kDiffNoResult)

static void decomp_00184FB8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x310));
}
DECOMP_PORT(00184FB8, 0)

static void decomp_00184FC0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x314));
}
DECOMP_PORT(00184FC0, 0)

static void decomp_00184FC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F9A60;
    return tail(f_00184FE0, self, b);
}
DECOMP_PORT(00184FC8, 0)

static void decomp_00184FE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F9AD8;
    if ((b & 1) == 0) return ret(0x3F9AD8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00184FE0, 0)

static void decomp_00185008(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00185008, 0)

static void decomp_00185010(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00185010, 0)

static void decomp_00185018(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v73;
    Num r75;
    Num r26 = call_f_at(i32(i32(b) + 0x24), 0x185060, b, 0x3F9B88 /* "power_max" */, x0, x1, x2);
    int32_t v31 = i32(i32(b) + 0x24);
    f32(frame.sp) = r26 * x0;
    Num r36 = call_f_at(v31, 0x185080, b, 0x3F9B98 /* "torque_max" */);
    int32_t v41 = i32(i32(b) + 0x24);
    f32(frame.sp + 8) = r36 * x0;
    Num r46 = call_f_at(v41, 0x1850A0, b, 0x3F9BA8 /* "power_rpm" */);
    int32_t v51 = i32(i32(b) + 0x24);
    f32(frame.sp + 4) = r46 * x2;
    Num r56 = call_f_at(v51, 0x1850C0, b, 0x3F9BB8 /* "torque_rpm" */);
    int32_t v61 = i32(i32(b) + 0x24);
    f32(frame.sp + 0xC) = r56 * x1;
    Num r66 = call_f_at(v61, 0x1850E0, b, 0x3F9BC8 /* "idle_speed" */);
    int32_t v67 = i32(b);
    f32(frame.sp + 0x10) = r66;
    call_at(i32(v67 + 0x24), 0x1850FC, b, 0x3F9BD8 /* "drag" */, v67);
    v73 = result();
    r75 = result_f();
    Num r76 = f32(frame.sp);
    Num r80 = f32(frame.sp + 4);
    Num r82 = f32(frame.sp + 0xC);
    Num r83 = f32(frame.sp + 8);
    Num r87 = r80 - r82;
    Num r92 = r83 * 1.3515152f;
    f32(frame.sp + 0x14) = r75;
    Num r101 = f32(frame.sp + 0x10) - r82;
    Num r102 = r82 * -2.0f;
    f32(self + 0x28) = r82;
    Num r103 = r76 * 5252.0f / r80 * 1.3515152f;
    f32(self + 0x1C) = r80;
    Num r104 = r82 * r82;
    i32(self + 0x24) = 0;
    Num r113 = (r103 - r92) / (r87 * r87);
    Num r115 = r75 * 1.3515152f;
    f32(self + 0x20) = r103 * 0.000125f;
    f32(self + 0x18) = r115;
    f32(self) = r113;
    Num r119 = (r83 * 0.3f * 1.3515152f - r92) / (r101 * r101);
    f32(self + 8) = r113 * r104 + r92;
    f32(self + 4) = r113 * r102 + r115;
    f32(self + 0xC) = r119;
    f32(self + 0x14) = r119 * r104 + r92;
    f32(self + 0x10) = r119 * r102 + r115;
    return ret(v73);
}
DECOMP_PORT(00185018, kDiffNoResult)

static void decomp_00185200(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_001D3F98, 0x185218, 0);
    int32_t car = call(f_00179A08, 0x185220, v7);
    if (car == 0) return ret(car);
    return tail(frame, f_0018A948);
}
DECOMP_PORT(00185200, 0)

static void decomp_00185248(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r32;
    int32_t v30;
    Num chance = call_f(f_0012F3C8, 0x185280, 4, Num(0.6f), Num(0.85f));
    Num chance2 = call_f(f_0012F3C8, 0x1852A0, 4, Num(0.05f), Num(0.25f));
    call(f_002DD710, 0x1852AC, self);
    v30 = result();
    r32 = result_f();
    if (chance < r32 && chance2 < r32) return tail(frame, f_002DD250, self, Num(r32 - chance2));
    return ret(v30);
}
DECOMP_PORT(00185248, kDiffNoResult)

static void decomp_00185300(void) {
    Frame frame(0x20);
    i32(0x3CE548) = 0;
    call(f_001DD050, 0x185320, 0x80);
    call(f_001B3190, 0x185328);
    int32_t v13 = call(f_00176768, 0x185330);
    int32_t v16 = i32(v13 + 4);
    i32(0x3CE4F0) = v16;
    if (v16 == 2) {
        call(f_00331E48, 0x18534C, 0x3F9BE0 /* "car: forcing normal damage instead of full damage" */);
        i32(0x3CE4F0) = 1;
    }
    return tail(frame, f_00331E48, 0x3F9C18 /* "car: player_damage_mode = %d" */, i32(0x3CE4F0));
}
DECOMP_PORT(00185300, kDiffNoResult)

static void decomp_00185370(void) {
    Frame frame(0x10);
    call(f_001B3180, 0x185380);
    return tail(frame, f_001E0788);
}
DECOMP_PORT(00185370, kDiffNoResult)

static void decomp_00185390(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1853A8, self);
    i32(self + 0x3EC) = 0;
    i32(self + 0x3E8) = 0;
    i32(self + 0x3E4) = 0;
    i32(self + 0x3E0) = 0;
    i32(self + 0x3DC) = 0;
    i32(self + 0x3D8) = 0;
    i32(self + 0x98) = 0x3F9F38;
    i16(self + 0x2A4) = -1;
    i32(self + 0x3F4) = 0;
    i32(self + 0x3F0) = 0;
    int32_t v17 = 0x86;
    for (;;) {
        v17 -= 0x1B;
        if (v17 == -1) {
            int32_t v19 = 2;
            for (;;) {
                --v19;
                if (v19 == -1) {
                    call(f_001DD2F8, 0x185434);
                    int32_t v25 = i32(0x3CE548);
                    i32(0x3CE548) = v25 + 1;
                    i32(v25 * 4 + 0xA7000) = self;
                    return ret(self);
                }
            }
        }
    }
}
DECOMP_PORT(00185390, kDiffNoResult)

static void decomp_00185470(void) {
    Frame frame(0x1E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v600;
    int32_t v634;
    int32_t v389;
    int32_t v464;
    i32(self + 0x3D0) = i32(b + 0xE4);
    int32_t v21 = i32(b + 0xDC);
    i32(self + 0x3D4) = v21;
    if (v21 == 0) i32(self + 0x3D4) = 0x3FFFF;
    int32_t v24 = call(f_00176768, 0x1854DC);
    if ((i32(v24 + 0x14) & 0x800) != 0) i32(self + 0x3D4) = i32(self + 0x3D4) | 0x40000;
    int32_t v34 = self + 0x1E0;
    int32_t v35 = b + 0x68;
    i32(self + 0x1DC) = i32(b + 0xE0);
    if (((v35 | v34) & 7) == 0) {
        i32(frame.sp + 0x110) = self + 0x3D8;
        i32(frame.sp + 0x114) = frame.sp + 0x20;
        i32(frame.sp + 0x10C) = self + 0x1A38;
        i32(frame.sp + 0x100) = self + 0x304;
        i32(frame.sp + 0x104) = frame.sp + 0xE0;
        v46 = self + 0x224;
        i32(frame.sp + 0x118) = self + 0x1AA8;
        v47 = self + 0x264;
        i32(frame.sp + 0x108) = self + 0x1A00;
        v48 = b + 0x18;
        v49 = b + 0x58;
        v50 = self + 0x498;
        v51 = self + 0x4A4;
        v52 = frame.sp + 0x10;
        v53 = self + 0x2B4;
        for (;;) {
            uint64_t v67 = u64(v35 + 8);
            uint64_t v68 = u64(v35 + 0x10);
            uint64_t v69 = u64(v35 + 0x18);
            u64(v34) = u64(v35);
            u64(v34 + 8) = v67;
            u64(v34 + 0x10) = v68;
            u64(v34 + 0x18) = v69;
            v35 += 0x20;
            v34 += 0x20;
            if (v35 == b + 0xC8) break;
        }
    } else {
        i32(frame.sp + 0x110) = self + 0x3D8;
        i32(frame.sp + 0x114) = frame.sp + 0x20;
        i32(frame.sp + 0x10C) = self + 0x1A38;
        i32(frame.sp + 0x100) = self + 0x304;
        i32(frame.sp + 0x104) = frame.sp + 0xE0;
        v46 = self + 0x224;
        i32(frame.sp + 0x118) = self + 0x1AA8;
        v47 = self + 0x264;
        i32(frame.sp + 0x108) = self + 0x1A00;
        v48 = b + 0x18;
        v49 = b + 0x58;
        v50 = self + 0x498;
        v51 = self + 0x4A4;
        v52 = frame.sp + 0x10;
        v53 = self + 0x2B4;
        for (;;) {
            uint64_t v55 = u64(v35 + 8);
            uint64_t v56 = u64(v35 + 0x10);
            uint64_t v57 = u64(v35 + 0x18);
            u64(v34) = u64(v35);
            u64(v34 + 8) = v55;
            u64(v34 + 0x10) = v56;
            u64(v34 + 0x18) = v57;
            v35 += 0x20;
            v34 += 0x20;
            if (v35 == b + 0xC8) break;
        }
    }
    uint64_t v71 = u64(v35 + 8);
    uint64_t v72 = u64(v35 + 0x10);
    u64(v34) = u64(v35);
    u64(v34 + 8) = v71;
    u64(v34 + 0x10) = v72;
    int32_t v76 = v47;
    int32_t v77 = v48;
    i32(self + 0x25C) = call(f_002DCE40, 0x185690, v46);
    if (((v77 | v76) & 7) == 0) {
        for (;;) {
            uint64_t v85 = u64(v77 + 8);
            uint64_t v86 = u64(v77 + 0x10);
            uint64_t v87 = u64(v77 + 0x18);
            u64(v76) = u64(v77);
            u64(v76 + 8) = v85;
            u64(v76 + 0x10) = v86;
            u64(v76 + 0x18) = v87;
            v77 += 0x20;
            v76 += 0x20;
            if (v77 == v49) break;
        }
    } else {
        for (;;) {
            uint64_t v81 = u64(v77 + 8);
            uint64_t v82 = u64(v77 + 0x10);
            uint64_t v83 = u64(v77 + 0x18);
            u64(v76) = u64(v77);
            u64(v76 + 8) = v81;
            u64(v76 + 0x10) = v82;
            u64(v76 + 0x18) = v83;
            v77 += 0x20;
            v76 += 0x20;
            if (v77 == v49) break;
        }
    }
    uint64_t v89 = u64(v77 + 8);
    u64(v76) = u64(v77);
    u64(v76 + 8) = v89;
    i32(self + 0x300) = call(f_002DD718, 0x185760, i32(self + 0x24C));
    if (call(f_002DE250, 0x185768) == 0) i32(self + 0x300) = 0;
    int32_t v101 = i32(i32(self + 0x25C));
    Num r117 = call_f_at(i32(i32(v101) + 0x28), 0x1857B8, v101, 0x3F9C38 /* "chase_camera_dist" */, 0x400000 /* "rdtrdmg.sfx" */, 0x400000 /* "rdtrdmg.sfx" */, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(0.0f));
    int32_t v121 = i32(self + 0x25C);
    f32(self + 0x488) = r117;
    int32_t v124 = i32(v121);
    Num r131 = call_f_at(i32(i32(v124) + 0x28), 0x1857E8, v124, 0x3F9C50 /* "chase_camera_height" */, v121, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(0.0f));
    int32_t v132 = i32(self + 0x25C);
    f32(self + 0x48C) = r131;
    int32_t v135 = i32(v132);
    call_at(i32(i32(v135) + 0x34), 0x18580C, frame.sp, v135, 0x3F9C68 /* "head_pos" */, v132, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    uint64_t v143 = u64(frame.sp);
    int32_t v144 = i32(frame.sp + 8);
    u64(self + 0x498) = v143;
    i32(self + 0x4A0) = v144;
    u64(self + 0x4A4) = u64(self + 0x498);
    i32(self + 0x4AC) = i32(self + 0x4A0);
    int32_t v155 = i32(self + 0x25C);
    int32_t v158 = i32(v155);
    f32(self + 0x4A4) = f32(self + 0x4A4) * 0.2f;
    f32(self + 0x4A8) = f32(self + 0x4A8) + 3.0f;
    int32_t v159 = i32(v158);
    int32_t v161 = i32(self + 0x4AC);
    u64(frame.sp + 0x10) = u64(self + 0x4A4);
    i32(frame.sp + 0x18) = v161;
    call_at(i32(v159 + 0x38), 0x18589C, frame.sp, i32(v155), 0x3F9C78 /* "lookback_head_pos" */, v52, v155, kKeep, v143);
    int32_t v169 = i32(frame.sp + 8);
    u64(self + 0x4A4) = u64(frame.sp);
    i32(self + 0x4AC) = v169;
    int32_t v175 = i32(i32(self + 0x25C));
    f32(self + 0x498) = f32(self + 0x498) * 0.0254f;
    int32_t v181 = i32(i32(v175) + 0x24);
    f32(v50 + 4) = f32(v50 + 4) * 0.0254f;
    f32(v50 + 8) = f32(v50 + 8) * 0.0254f;
    f32(self + 0x4A4) = f32(self + 0x4A4) * 0.0254f;
    f32(v51 + 4) = f32(v51 + 4) * 0.0254f;
    f32(v51 + 8) = f32(v51 + 8) * 0.0254f;
    f32(self + 0x494) = call_f_at(v181, 0x18591C, v175, 0x3F9C90 /* "head_pitch" */, 0x400000 /* "rdtrdmg.sfx" */) * 0.0174f;
    call(f_00128ED0, 0x18593C, v53, i32(self + 0x24C));
    call(f_001DA388, 0x185948, i32(b + 0xE0), v53);
    int32_t v208 = i32(i32(self + 0x25C));
    Num r215 = call_f_at(i32(i32(v208) + 0x24), 0x185960, v208, 0x3F9CA0 /* "mass" */);
    int32_t v216 = i32(self + 0x25C);
    f32(b + 8) = r215;
    int32_t v217 = i32(v216);
    Num r224 = call_f_at(i32(i32(v217) + 0x24), 0x18597C, v217, 0x3F9CA8, v216);
    int32_t v225 = i32(self + 0x25C);
    f32(b + 0xC) = r224;
    int32_t v226 = i32(v225);
    Num r233 = call_f_at(i32(i32(v226) + 0x24), 0x185998, v226, 0x3F9CB0, v225);
    int32_t v234 = i32(self + 0x25C);
    f32(b + 0x10) = r233;
    int32_t v237 = i32(v234);
    f32(b + 0x14) = call_f_at(i32(i32(v237) + 0x24), 0x1859BC, v237, 0x3F9CB8, v234);
    call(f_0017B470, 0x1859CC, self, b);
    i32(self + 0x260) = call(f_001B47E8, 0x1859D8, i32(self + 0x1DC), self);
    call(f_00177288, 0x1859E8, self, i32(self + 0x1DC));
    Num r264 = 0.9f;
    Num r265 = f32(self + 0x2B8);
    if (i32(b) == 0x50434152) r264 = 1.25f;
    call(f_00185018, 0x185A38, i32(frame.sp + 0x110), i32(i32(self + 0x25C) + 4), Num(r264 * r265), Num(f32(self + 0x2C0)), Num(f32(self + 0x2C4)));
    call(f_001DD500, 0x185A40, i32(frame.sp + 0x114));
    int32_t v287 = i32(i32(self + 0x25C));
    f32(self + 0x484) = 0.52359885f;
    Num r294 = call_f_at(i32(i32(v287) + 0x24), 0x185A68, v287, 0x3F9CA0 /* "mass" */);
    int32_t v302 = i32(i32(self + 0x25C));
    int32_t v305 = i32(i32(v302) + 0x24);
    f32(frame.sp + 0x20) = r294 * (f32(self + 0x2C8) * 0.4545f);
    Num r309 = call_f_at(v305, 0x185A9C, v302, 0x3F9CA8);
    int32_t v312 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x24) = r309 * 0.042279866f;
    Num r319 = call_f_at(i32(i32(v312) + 0x24), 0x185ABC, v312, 0x3F9CB0);
    int32_t v324 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x28) = r319 * 0.042279866f;
    Num r330 = call_f_at(i32(i32(v324) + 0x24), 0x185AE4, v324, 0x3F9CB8);
    int32_t v334 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x2C) = r330 * 0.042279866f;
    Num r341 = call_f_at(i32(i32(v334) + 0x24), 0x185B08, v334, 0x3F9CC0 /* "wheelbase" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    int32_t v345 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x38) = r341 * 0.0254f;
    Num r352 = call_f_at(i32(i32(v345) + 0x24), 0x185B2C, v345, 0x3F9CD0 /* "ftrack" */, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    int32_t v356 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x30) = r352 * 0.0254f;
    Num r363 = call_f_at(i32(i32(v356) + 0x24), 0x185B50, v356, 0x3F9CD8 /* "rtrack" */, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    int32_t v367 = i32(i32(self + 0x25C) + 8);
    f32(frame.sp + 0x34) = r363 * 0.0254f;
    Num r374 = call_f_at(i32(i32(v367) + 0x24), 0x185B74, v367, 0x3F9CE0 /* "torque_balance" */, kKeep, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    Num r377 = 1.0f;
    f32(frame.sp + 0x48) = r374;
    if (r374 < 0.2f) r377 = 0.0f;
    f32(frame.sp + 0x48) = r377;
    int32_t v378 = call(f_00176768, 0x185B94);
    if (i32(v378 + 0x14) != 0x42108) {
        v389 = i32(self + 0x25C);
    } else if (!(f32(frame.sp + 0x48) < 0.2f)) {
        v389 = i32(self + 0x25C);
    } else {
        f32(frame.sp + 0x48) = 0.7f;
        v389 = i32(self + 0x25C);
    }
    int32_t v393 = i32(v389);
    Num r403 = call_f_at(i32(i32(v393) + 0x24), 0x185C04, v393, 0x3F9CF0 /* "cm_height" */);
    int32_t v409 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x40) = r403 * 0.0254f;
    Num r416 = call_f_at(i32(i32(v409) + 0x28), 0x185C30, v409, 0x3F9D00 /* "air_drag" */, 0x400000 /* "rdtrdmg.sfx" */, Num(6.0f));
    int32_t v422 = i32(i32(self + 0x25C));
    int32_t v425 = i32(v422);
    i32(frame.sp) = 0;
    int32_t v427 = i32(v425 + 0xC);
    f32(frame.sp + 0x44) = r416 * 0.09302501f;
    f32(frame.sp + 4) = -f32(frame.sp + 0x40);
    i32(frame.sp + 8) = 0;
    if (call_at(v427, 0x185C70, v422, 0x3F9D10 /* "model_offset" */) != 0) {
        int32_t v434 = i32(i32(self + 0x25C));
        call_at(i32(i32(v434) + 0x34), 0x185C90, frame.sp + 0xF0, v434, 0x3F9D10 /* "model_offset" */);
        f32(frame.sp) = f32(frame.sp) + f32(frame.sp + 0xF0) * 0.0254f;
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(frame.sp + 0xF4) * 0.0254f;
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(frame.sp + 0xF8) * 0.0254f;
    }
    call(f_0017AFF8, 0x185CD8, self, frame.sp);
    if (i32(self + 0xC) != 0x41434152) {
        v464 = i32(self + 0x25C);
    } else {
        f32(frame.sp + 0x48) = 0.75f;
        v464 = i32(self + 0x25C);
    }
    int32_t v466 = i32(frame.sp + 0x10C);
    int32_t v468 = i32(v464 + 4);
    int32_t v469 = self + 0x1A00;
    int32_t v471 = i32(frame.sp + 0x114);
    i32(frame.sp + 0x11C) = v466 + 0x150;
    int32_t v472 = v466 + 0xA8;
    int32_t v484 = v471 + 0x48;
    Num r487 = call_f_at(i32(i32(v468) + 0x24), 0x185D54, v468, 0x3F9B98 /* "torque_max" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */, v466 + 0x150, v471);
    int32_t v491 = i32(i32(self + 0x25C) + 4);
    f32(frame.sp + 0x54) = r487 * 1.35725f;
    Num r498 = call_f_at(i32(i32(v491) + 0x24), 0x185D78, v491, 0x3F9BB8 /* "torque_rpm" */, kKeep, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    int32_t v499 = i32(self + 0x25C);
    f32(frame.sp + 0x5C) = r498;
    int32_t v502 = i32(v499 + 4);
    Num r508 = call_f_at(i32(i32(v502) + 0x24), 0x185D9C, v502, 0x3F9B88 /* "power_max" */, v499);
    int32_t v515 = i32(i32(self + 0x25C) + 4);
    int32_t v518 = i32(i32(v515) + 0x24);
    f32(frame.sp + 0x58) = r508 * 746.0f;
    Num r522 = call_f_at(v518, 0x185DCC, v515, 0x3F9BA8 /* "power_rpm" */);
    int32_t v523 = i32(self + 0x25C);
    f32(frame.sp + 0x60) = r522;
    int32_t v525 = i32(v523 + 4);
    Num r532 = call_f_at(i32(i32(v525) + 0x24), 0x185DEC, v525, 0x3F9BD8 /* "drag" */, 0x400000 /* "rdtrdmg.sfx" */);
    int32_t v539 = i32(i32(self + 0x25C));
    f32(frame.sp + 0x64) = r532 * 1.35725f;
    Num r546 = call_f_at(i32(i32(v539) + 0x28), 0x185E1C, v539, 0x3F9D20 /* "grip" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(1.1f));
    int32_t v559 = i32(i32(self + 0x25C));
    int32_t v566 = i32(i32(v559) + 0x28);
    f32(frame.sp + 0xD8) = max(0.05f, min(r546 * ((f32(self + 0x2D0) + f32(self + 0x2D4)) * 0.5f), 1.2f));
    Num r572 = call_f_at(v566, 0x185E7C, v559, 0x3F9D28 /* "slip" */, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(1.0f));
    int32_t v573 = i32(self + 0x25C);
    f32(frame.sp + 0xDC) = r572;
    int32_t v576 = i32(v573);
    Num r583 = call_f_at(i32(i32(v576) + 0x28), 0x185EA0, v576, 0x3F9D30 /* "load_factor" */, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(1.0f));
    int32_t v584 = i32(self + 0x25C);
    f32(frame.sp + 0xE0) = r583;
    int32_t v587 = i32(v584);
    Num r594 = call_f_at(i32(i32(v587) + 0x28), 0x185EC4, v587, 0x3F9D40 /* "brake_factor" */, v584, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(1.0f));
    f32(frame.sp + 0xE8) = f32(frame.sp + 0xE8) * r594;
    for (;;) {
        int32_t v599 = i32(self + 0x25C);
        if ((uint32_t)v466 >= (uint32_t)v472) {
            v600 = i32(v599 + 0x14);
        } else {
            v600 = i32(v599 + 0x10);
        }
        int32_t v604 = v466 + 0x54;
        int32_t v606 = v469 + 0x54;
        int32_t v608 = v484 + 0x1C;
        Num r611 = call_f_at(i32(i32(v600) + 0x24), 0x185F08, v600, 0x3F9D50 /* "tire_diameter" */);
        int32_t v616 = i32(i32(self + 0x25C));
        int32_t v619 = i32(v616);
        f32(v466) = r611 * 0.0127f;
        Num r624 = call_f_at(i32(v619 + 0x28), 0x185F38, v616, 0x3F9D60 /* "spring_factor" */, Num(1.0f));
        f32(v484 + 0x10) = f32(v469 + 0x38);
        f32(v484 + 4) = f32(v484 + 4) * r624;
        f32(v484 + 8) = f32(v484 + 8) * r624;
        f32(v484 + 0xC) = f32(v484 + 0xC) * r624;
        if ((uint32_t)v604 >= (uint32_t)v472) {
            v634 = i32(i32(self + 0x25C) + 0x14);
        } else {
            v634 = i32(i32(self + 0x25C) + 0x10);
        }
        v466 += 0xA8;
        v469 += 0xA8;
        v484 += 0x38;
        Num r643 = call_f_at(i32(i32(v634) + 0x24), 0x185FA0, v634, 0x3F9D50 /* "tire_diameter" */, 0x400000 /* "rdtrdmg.sfx" */);
        int32_t v649 = i32(i32(self + 0x25C));
        f32(v604) = r643 * 0.0127f;
        Num r656 = call_f_at(i32(i32(v649) + 0x28), 0x185FCC, v649, 0x3F9D60 /* "spring_factor" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(1.0f));
        Num r664 = f32(v606 + 0x38);
        int32_t v665 = v466 < i32(frame.sp + 0x11C);
        f32(v608 + 4) = f32(v608 + 4) * r656;
        f32(v608 + 0x10) = r664;
        f32(v608 + 0xC) = f32(v608 + 0xC) * r656;
        f32(v608 + 8) = f32(v608 + 8) * r656;
        if (v665 == 0) {
            int32_t v666 = i32(frame.sp + 0x100);
            int32_t v668 = i32(frame.sp + 0x114);
            if ((v666 & 7) == 0) {
                for (;;) {
                    uint64_t v675 = u64(v668 + 8);
                    uint64_t v676 = u64(v668 + 0x10);
                    uint64_t v677 = u64(v668 + 0x18);
                    u64(v666) = u64(v668);
                    u64(v666 + 8) = v675;
                    u64(v666 + 0x10) = v676;
                    u64(v666 + 0x18) = v677;
                    v668 += 0x20;
                    v666 += 0x20;
                    if (v668 == i32(frame.sp + 0x104)) break;
                }
            } else {
                for (;;) {
                    uint64_t v670 = u64(v668 + 8);
                    uint64_t v671 = u64(v668 + 0x10);
                    uint64_t v672 = u64(v668 + 0x18);
                    u64(v666) = u64(v668);
                    u64(v666 + 8) = v670;
                    u64(v666 + 0x10) = v671;
                    u64(v666 + 0x18) = v672;
                    v668 += 0x20;
                    v666 += 0x20;
                    if (v668 == i32(frame.sp + 0x104)) break;
                }
            }
            int32_t v680 = i32(v668 + 8);
            u64(v666) = u64(v668);
            i32(v666 + 8) = v680;
            call(f_001DD760, 0x1860C8, i32(self + 0x1DC), i32(frame.sp + 0x100));
            int32_t v690 = i32(i32(self + 0x25C) + 8);
            Num r697 = call_f_at(i32(i32(v690) + 0x28), 0x1860EC, v690, 0x3F9D70 /* "rear_end_ratio" */, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(5.0f));
            int32_t v698 = i32(self + 0x25C);
            f32(self + 0x404) = r697;
            int32_t v700 = i32(v698 + 4);
            Num r707 = call_f_at(i32(i32(v700) + 0x24), 0x18610C, v700, 0x3F9D80 /* "redline" */, v698, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
            Num r708 = f32(frame.sp + 0x48);
            f32(self + 0x408) = r707;
            f32(self + 0x40C) = (r708 * f32(i32(frame.sp + 0x118) + 0x38) + (1.0f - r708) * f32(i32(frame.sp + 0x108) + 0x38)) * 0.104719765f / f32(self + 0x404);
            call(f_00186DC8, 0x186164, self);
            call(f_00186250, 0x186170, self);
            call(f_0018AFE0, 0x18617C, self, b);
            int32_t v740 = i32(b);
            i32(self + 0x1B50) = call(f_0023C400, 0x186198, self);
            i32(self + 0x1B54) = call(f_0023CC10, 0x1861A4, self);
            if (v740 != 0x50434152) {
                i32(self + 0x1B58) = 0;
            } else {
                i32(self + 0x1B58) = call(f_00238440, 0x1861C4, 0x3F9D88 /* "backfire.sfx" */, 5, self + 0x104, self + 0x88);
            }
            int32_t v761 = i32(self + 0x1B58);
            if (v761 != 0) {
                i32(v761 + 0xC) = i32(self + 0x1DC);
                if (!(f32(v761) == 2.0f)) {
                    f32(v761) = 2.0f;
                    i32(v761 + 0x68) = 1;
                }
            }
            return ret(call(f_00187248, 0x186210, self));
        }
    }
}
DECOMP_PORT(00185470, 0)

static void decomp_00186250(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    int32_t v279;
    int32_t v536;
    int32_t v539;
    int32_t v29;
    int32_t v544;
    int32_t v39;
    int32_t v555;
    int32_t v45;
    int32_t v560;
    Num r51;
    int32_t v307;
    Num r57;
    int32_t v62;
    int32_t v66;
    int32_t v68;
    Num r69;
    Num r73;
    Num r74;
    int32_t v334;
    int32_t v79;
    int32_t v83;
    int32_t v86;
    int32_t v95;
    int32_t v97;
    Num r102;
    int32_t v359;
    int32_t v111;
    int32_t v123;
    Num r126;
    Num r128;
    Num r131;
    int32_t v387;
    Num r133;
    Num r137;
    Num r144;
    Num r157;
    Num r158;
    int32_t v414;
    Num r166;
    Num r175;
    Num r179;
    Num r180;
    Num r183;
    int32_t v440;
    Num r198;
    int32_t v207;
    int32_t v467;
    int32_t v230;
    int32_t v506;
    int32_t v255;
    v29 = i32(self + 0x3D0);
    f32(frame.sp + 0x80) = 0.0f;
    f32(frame.sp + 0x84) = 0.0f;
    f32(frame.sp + 0x88) = 0.0f;
    f32(frame.sp + 0x8C) = 0.0f;
    f32(frame.sp + 0x90) = 0.0f;
    f32(frame.sp + 0x94) = 0.0f;
    call(f_0034CBE8, 0x1862DC, v29, frame.sp + 0x80, frame.sp + 0x84, frame.sp + 0x88, frame.sp + 0x8C, frame.sp + 0x90, frame.sp + 0x94);
    v39 = call(f_00205BD8, 0x1862F8, i32(self + 0x3D0), 0x3F9D98 /* "wheel" */, -1);
    if (v39 != 0) {
        v45 = call(f_002066C8, 0x18630C, v39);
        r51 = f32(self + 0x2C);
        r57 = f32(v45 + 8);
        f32(frame.sp) = f32(v45);
        f32(frame.sp + 8) = r57;
        f32(frame.sp + 4) = f32(frame.sp + 0x8C) + r51 + 0.1016f;
        v62 = call(f_001AEE98, 0x186354);
        v66 = i32(frame.sp + 8);
        u64(v62) = u64(frame.sp);
        i32(v62 + 8) = v66;
        f32(v62 + 0xC) = 100000.0f;
        f32(v62 + 0x10) = 0.5f;
        f32(v62 + 0x18) = 0.0f;
        f32(v62 + 0x20) = 0.0f;
        f32(v62 + 0x1C) = 0.0f;
        f32(v62 + 0x14) = 0.0f;
        v68 = i32(self + 0xBC);
        r69 = f32(frame.sp + 0x8C);
        i32(self + v68 * 4 + 0x9C) = v62;
        i32(self + 0xBC) = v68 + 1;
        r73 = f32(self + 0x2C);
        r74 = f32(v45);
        f32(frame.sp + 8) = f32(v45 + 8);
        f32(frame.sp) = -r74;
        f32(frame.sp + 4) = r69 + r73 + 0.1016f;
        v79 = call(f_001AEE98, 0x1863CC);
        v83 = i32(frame.sp + 8);
        u64(v79) = u64(frame.sp);
        i32(v79 + 8) = v83;
        f32(v79 + 0xC) = 100000.0f;
        f32(v79 + 0x10) = 0.5f;
        f32(v79 + 0x18) = 0.0f;
        f32(v79 + 0x20) = 0.0f;
        f32(v79 + 0x1C) = 0.0f;
        f32(v79 + 0x14) = 0.0f;
        v86 = i32(self + 0xBC);
        i32(self + v86 * 4 + 0x9C) = v79;
        i32(self + 0xBC) = v86 + 1;
        call(f_00205EA0, 0x186420, v39);
    }
    v95 = i32(self + 0x1E0);
    f32(frame.sp + 0x88) = max(0.0f, f32(frame.sp + 0x88));
    if (v95 == 0x56) {
        v97 = call(f_00176768, 0x186440);
        r102 = f32(frame.sp + 0x94);
        if ((i32(v97 + 0x14) & 0x8000) != 0) goto L18646C;
        f32(frame.sp + 0x94) = r102 - 0.76199996f;
    }
    r102 = f32(frame.sp + 0x94);
L18646C:
    f32(self + 0x490) = r102;
    v111 = call(f_0012E870, 0x186484, 0x70, 0x3F9DA0 /* "car-volume" */);
    v123 = call(f_001A0D78, 0x1864AC, v111, self + 0x64, self);
    r126 = f32(frame.sp + 0x88);
    r128 = f32(frame.sp + 0x94);
    r131 = f32(frame.sp + 0x84);
    r133 = r128 - 0.45000002f;
    r137 = r131 - 0.45000002f;
    r144 = r126 + 0.36f;
    f32(frame.sp + 0x98) = r126 + 0.45000002f;
    f32(frame.sp) = 0.7f;
    f32(frame.sp + 4) = 0.1f;
    f32(frame.sp + 8) = 1.0f;
    f32(frame.sp + 0x10) = 0.7f;
    f32(frame.sp + 0x14) = 0.1f;
    r157 = r137 * 0.8f;
    f32(frame.sp + 0x18) = 1.0f;
    r158 = (f32(frame.sp + 0x90) + r128) * 0.5f;
    f32(frame.sp + 0x20) = 0.7f;
    f32(frame.sp + 0xA0) = f32(frame.sp + 0x88);
    r166 = f32(frame.sp + 0x90) + 0.45f;
    f32(frame.sp + 0x24) = 0.1f;
    f32(frame.sp + 0x28) = 1.0f;
    f32(frame.sp + 0x40) = -r157;
    r175 = f32(frame.sp + 0x84) - 0.45f;
    f32(frame.sp + 0x44) = r144;
    f32(frame.sp + 0x48) = r133;
    f32(frame.sp + 0xA4) = r175;
    f32(frame.sp + 0x9C) = f32(frame.sp + 0xA0) + 0.45f;
    r179 = (f32(frame.sp + 0x8C) - r126) * 0.5f;
    f32(frame.sp + 0xA8) = (r166 + r158) * 0.5f;
    r180 = (r133 + r158) * 0.5f;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    f32(frame.sp + 0xAC) = -r175;
    r183 = r126 + r179;
    i32(self + 0x258) = v123;
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    r198 = r131 - r179;
    call(f_0019D738, 0x186640, v123, frame.sp + 0x30, Num(0.36f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x44) = r144;
    f32(frame.sp + 0x48) = r133;
    i32(frame.sp + 0x40) = 0;
    v207 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x1866C0, v207, frame.sp + 0x30, Num(0.36f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x40) = r157;
    f32(frame.sp + 0x44) = r144;
    f32(frame.sp + 0x48) = r133;
    v230 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186740, v230, frame.sp + 0x30, Num(0.36f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x48) = r180;
    f32(frame.sp + 0x44) = f32(frame.sp + 0x98);
    v255 = i32(self + 0x258);
    f32(frame.sp + 0x40) = -r137;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x1867C8, v255, frame.sp + 0x30, Num(0.45000002f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x40) = r137;
    f32(frame.sp + 0x44) = f32(frame.sp + 0x98);
    f32(frame.sp + 0x48) = r180;
    v279 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x18684C, v279, frame.sp + 0x30, Num(0.45000002f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x44) = r183;
    f32(frame.sp + 0x48) = r158;
    v307 = i32(self + 0x258);
    f32(frame.sp + 0x40) = -r198 * 0.8f;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x1868E0, v307, frame.sp + 0x30, r179, Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x44) = r183;
    f32(frame.sp + 0x48) = r158;
    v334 = i32(self + 0x258);
    f32(frame.sp + 0x40) = r198 * 0.8f;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186970, v334, frame.sp + 0x30, r179, Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x40) = f32(frame.sp + 0xAC);
    f32(frame.sp + 0x44) = f32(frame.sp + 0x9C);
    f32(frame.sp + 0x48) = f32(frame.sp + 0xA8);
    v359 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186A04, v359, frame.sp + 0x30, Num(0.45f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x48) = f32(frame.sp + 0xA8);
    f32(frame.sp + 0x40) = f32(frame.sp + 0xA4);
    f32(frame.sp + 0x44) = f32(frame.sp + 0x9C);
    v387 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186A98, v387, frame.sp + 0x30, Num(0.45f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x40) = f32(frame.sp + 0xAC);
    f32(frame.sp + 0x44) = f32(frame.sp + 0x9C);
    f32(frame.sp + 0x48) = r166;
    v414 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186B28, v414, frame.sp + 0x30, Num(0.45f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x48) = r166;
    f32(frame.sp + 0x44) = f32(frame.sp + 0x9C);
    i32(frame.sp + 0x40) = 0;
    v440 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186BB4, v440, frame.sp + 0x30, Num(0.45f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x40) = f32(frame.sp + 0xA4);
    f32(frame.sp + 0x44) = f32(frame.sp + 0x9C);
    f32(frame.sp + 0x48) = r166;
    v467 = i32(self + 0x258);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x40);
    i32(frame.sp + 0x58) = i32(frame.sp + 0x48);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x38) = i32(frame.sp + 0x58);
    call(f_0019D738, 0x186C44, v467, frame.sp + 0x30, Num(0.45f), Num(50000.0f), Num(0.3f));
    f32(frame.sp + 0x30) = (f32(frame.sp + 0x84) + f32(frame.sp + 0x80)) * 0.5f;
    f32(frame.sp + 0x34) = (f32(frame.sp + 0x8C) + f32(frame.sp + 0x88)) * 0.5f;
    f32(frame.sp + 0x38) = (f32(frame.sp + 0x94) + f32(frame.sp + 0x90)) * 0.5f;
    v506 = call(f_0012E870, 0x186C9C, 0x40, 0x3F9DC0 /* "car_box" */);
    v536 = call(f_001A0630, 0x186D10, v506, self + 0x64, frame.sp + 0x30, self, Num(50000.0f * 5.0f), Num(0.3f), Num((f32(frame.sp + 0x84) - f32(frame.sp + 0x80)) * 0.5f), Num((f32(frame.sp + 0x8C) - f32(frame.sp + 0x88)) * 0.5f), Num((f32(frame.sp + 0x94) - f32(frame.sp + 0x90)) * 0.5f));
    v539 = i32(self + 0x258);
    i32(v539 + 0x68) = v536;
    call(f_0017B050, 0x186D20, self, v539);
    v544 = i32(self + 0x258);
    i32(self + 0x1D4) = 1;
    call_at(i32(i32(v544 + 0x1C) + 0x2C), 0x186D38, v544, 0x6D);
    v555 = i32(self + 0x258);
    if (i32(self + 0xC) != 0x50434152) {
        v560 = call_at(i32(i32(v555 + 0x1C) + 0x30), 0x186D78, v555, 6);
    } else {
        v560 = call_at(i32(i32(v555 + 0x1C) + 0x30), 0x186D5C, v555, 1);
    }
    return ret(v560);
}
DECOMP_PORT(00186250, kDiffNoResult)

static void decomp_00187168(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v27;
    i32(self + 0x98) = 0x3F9F38;
    int32_t v9 = i32(self + 0x1B50);
    if (v9 != 0) call_at(i32(i32(v9) + 8), 0x1871A4, v9, 3);
    int32_t v19 = i32(self + 0x1B54);
    if (v19 == 0) {
        v27 = i32(self + 0x1B58);
    } else {
        call_at(i32(i32(v19) + 8), 0x1871C0, v19, 3);
        v27 = i32(self + 0x1B58);
    }
    if (v27 != 0) call_at(i32(i32(v27 + 0x80) + 8), 0x1871DC, v27, 3);
    call(f_002DCCE8, 0x1871E4, i32(self + 0x25C));
    i32(0x3CE548) = i32(0x3CE548) - 1;
    return tail(frame, f_0017DA48, self, b);
}
DECOMP_PORT(00187168, 0)

static void decomp_00187210(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017AF80, 0x187228, self, self + 0x264);
    call(f_0017B530, 0x187230, self);
    return tail(frame, f_00187248, self);
}
DECOMP_PORT(00187210, 0)

static void decomp_00187248(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v132;
    int32_t v133;
    int32_t v10;
    int32_t v14;
    int32_t v158;
    int32_t v168;
    int32_t v106;
    int32_t v107;
    int32_t v108;
    int32_t contest_car;
    int32_t v117;
    int32_t v121;
    int32_t v127;
    v10 = 0xA1;
    v14 = self + 0x4B8;
    i32(frame.sp) = self + 0x1754;
    i32(frame.sp + 4) = self + 0x14A8;
    call(f_0018AA90, 0x187298, self);
    call(f_0018A950, 0x1872A4, self, 0);
    f32(self + 0x1B68) = 0.0f;
    f32(self + 0x1B78) = 1.0f;
    f32(self + 0x1B64) = 0.0f;
    f32(self + 0x1B60) = 0.0f;
    f32(self + 0x1B5C) = 0.0f;
    f32(self + 0x1B7C) = 0.0f;
    f32(self + 0x1B74) = 0.0f;
    f32(self + 0x1B70) = 0.0f;
    f32(self + 0x1B6C) = 0.0f;
    f32(self + 0x1B88) = 0.0f;
    f32(self + 0x1B84) = 0.0f;
    f32(self + 0x1B80) = 0.0f;
    f32(self + 0x1B8C) = 0.0f;
    f32(self + 0x1BB0) = 0.0f;
    f32(self + 0x1BAC) = 0.0f;
    f32(self + 0x1BB4) = 0.0f;
    f32(self + 0x1BBC) = 0.0f;
    f32(self + 0x1BC4) = 0.0f;
    f32(self + 0x1BC0) = 0.0f;
    f32(self + 0x1BC8) = 0.0f;
    f32(self + 0x1BD0) = 0.0f;
    f32(self + 0x1BCC) = 0.0f;
    f32(self + 0x1BD4) = 0.0f;
    f32(self + 0x1BDC) = 0.0f;
    f32(self + 0x1BD8) = 0.0f;
    i32(self + 0x1B9C) = 0;
    i32(self + 0x1B98) = 0;
    i32(self + 0x1B94) = 0;
    i32(self + 0x1B90) = 0;
    i32(self + 0x1BA0) = 0;
    i32(self + 0x1BA4) = 0;
    i32(self + 0x1BB8) = 0;
    i32(self + 0x1BE0) = 0;
    i32(self + 0x1BE4) = 0;
    i32(self + 0x1BE8) = 0;
    i32(self + 0x1C00) = 0;
    f32(self + 0x1BFC) = 0.0f;
    f32(self + 0x1BEC) = 0.0f;
    f32(self + 0x1BF0) = 0.0f;
    f32(self + 0x1BF4) = 0.0f;
    f32(self + 0x1BF8) = 0.0f;
    call(f_001E0648, 0x18736C, i32(self + 0x1DC), 0);
    i32(self + 0x1C04) = -1;
    call(f_001DD760, 0x187380, i32(self + 0x1DC), self + 0x304);
    for (;;) {
        call(f_003A5FD0, 0x187394, v14, 0, 0xC);
        i32(v14) = 0;
        i32(v14 + 4) = 0;
        i32(v14 + 8) = 0;
        u64(v14 + 0x798) = u64(v14);
        i32(v14 + 0x7A0) = i32(v14 + 8);
        call(f_003A5FD0, 0x1873D8, v14 + 0xC, 0, 0xC);
        v10 -= 6;
        i32(v14 + 0xC) = 0;
        i32(v14 + 0x10) = 0;
        i32(v14 + 0x14) = 0;
        u64(v14 + 0x7A4) = u64(v14 + 0xC);
        i32(v14 + 0x7AC) = i32(v14 + 0x14);
        call(f_003A5FD0, 0x187410, v14 + 0x18, 0, 0xC);
        i32(v14 + 0x18) = 0;
        i32(v14 + 0x1C) = 0;
        i32(v14 + 0x20) = 0;
        u64(v14 + 0x7B0) = u64(v14 + 0x18);
        i32(v14 + 0x7B8) = i32(v14 + 0x20);
        call(f_003A5FD0, 0x187444, v14 + 0x24, 0, 0xC);
        i32(v14 + 0x24) = 0;
        i32(v14 + 0x28) = 0;
        i32(v14 + 0x2C) = 0;
        u64(v14 + 0x7BC) = u64(v14 + 0x24);
        i32(v14 + 0x7C4) = i32(v14 + 0x2C);
        call(f_003A5FD0, 0x187478, v14 + 0x30, 0, 0xC);
        i32(v14 + 0x30) = 0;
        i32(v14 + 0x34) = 0;
        i32(v14 + 0x38) = 0;
        u64(v14 + 0x7C8) = u64(v14 + 0x30);
        i32(v14 + 0x7D0) = i32(v14 + 0x38);
        call(f_003A5FD0, 0x1874AC, v14 + 0x3C, 0, 0xC);
        i32(v14 + 0x3C) = 0;
        i32(v14 + 0x40) = 0;
        i32(v14 + 0x44) = 0;
        u64(v14 + 0x7D4) = u64(v14 + 0x3C);
        i32(v14 + 0x7DC) = i32(v14 + 0x44);
        v14 += 0x48;
        if (v10 < 0) {
            f32(self + 0x13F8) = 0.0f;
            i32(self + 0x13FC) = 0;
            f32(self + 0x13F4) = 0.0f;
            i32(self + 0x1414) = 0;
            f32(self + 0x1410) = 0.0f;
            f32(self + 0x140C) = 0.0f;
            i32(self + 0x142C) = 0;
            f32(self + 0x1428) = 0.0f;
            f32(self + 0x1424) = 0.0f;
            i32(self + 0x1444) = 0;
            f32(self + 0x1440) = 0.0f;
            f32(self + 0x143C) = 0.0f;
            i32(self + 0x145C) = 0;
            f32(self + 0x1458) = 0.0f;
            f32(self + 0x1454) = 0.0f;
            i32(self + 0x1474) = 0;
            f32(self + 0x1470) = 0.0f;
            f32(self + 0x146C) = 0.0f;
            i32(self + 0x148C) = 0;
            f32(self + 0x1488) = 0.0f;
            f32(self + 0x1484) = 0.0f;
            i32(self + 0x14A4) = 0;
            f32(self + 0x14A0) = 0.0f;
            f32(self + 0x149C) = 0.0f;
            v106 = self + 0x1A2C;
            v107 = 3;
            for (;;) {
                v108 = v106 + 0x54;
                i8(v106 + 0x20) = 0;
                f32(v106 - 0x24) = 0.0f;
                v107 -= 2;
                f32(v106 - 0x28) = 0.0f;
                f32(v106 - 0x2C) = 0.0f;
                f32(v106 - 0x18) = 0.0f;
                f32(v106 - 0x1C) = 0.0f;
                f32(v106 - 0x20) = 0.0f;
                f32(v106 - 0xC) = 0.0f;
                f32(v106 - 8) = 0.0f;
                f32(v106 - 4) = 0.0f;
                f32(v106) = 0.0f;
                f32(v106 + 4) = 0.0f;
                f32(v106 + 8) = 0.0f;
                f32(v106 + 0x10) = 0.0f;
                f32(v106 + 0x14) = 0.0f;
                f32(v106 + 0x1C) = 0.0f;
                f32(v108 - 0x24) = 0.0f;
                f32(v108 - 0x28) = 0.0f;
                f32(v108 - 0x2C) = 0.0f;
                f32(v108 - 0x18) = 0.0f;
                f32(v108 - 0x1C) = 0.0f;
                f32(v108 - 0x20) = 0.0f;
                f32(v108 - 0xC) = 0.0f;
                f32(v108 - 8) = 0.0f;
                f32(v108 - 4) = 0.0f;
                f32(v106 + 0x54) = 0.0f;
                i32(v106 - 0x10) = 0;
                i32(v106 + 0x18) = 0;
                i32(v106 + 0x24) = 0;
                i32(v108 - 0x10) = 0;
                v106 += 0xA8;
                f32(v108 + 4) = 0.0f;
                f32(v108 + 8) = 0.0f;
                f32(v108 + 0x10) = 0.0f;
                f32(v108 + 0x14) = 0.0f;
                i32(v108 + 0x24) = 0;
                i32(v108 + 0x18) = 0;
                f32(v108 + 0x1C) = 0.0f;
                i8(v108 + 0x20) = 0;
                if (v107 < 0) {
                    contest_car = call(f_001BBED0, 0x187618, i32(self + 0x1DC));
                    v117 = call_at(i32(i32(contest_car) + 0x18), 0x18762C, contest_car);
                    i32(v117 + 8) = 0;
                    v121 = call(f_00176768, 0x187638);
                    if ((i32(v121 + 0x14) & 0x40000) != 0) {
                        v132 = i32(v117 + 0x34);
                    } else {
                        v127 = call(f_00176768, 0x187654);
                        if (i32(v127 + 0x14) != 0x4214) {
                            v133 = i32(self + 0x1DC);
                            goto L18767C;
                        }
                        v132 = i32(v117 + 0x34);
                    }
                    call_at(i32(v132 + 0xC), 0x187678, v117, 4);
                    v133 = i32(self + 0x1DC);
L18767C:
                    call(f_001D92A8, 0x187688, self + 0x264, v133, i32(self + 0x1E0));
                    call_at(i32(i32(self + 0x98) + 0x50), 0x18769C, self, self + 0x264);
                    call(f_0013B3B0, 0x1876A4, v117);
                    v158 = call(f_00203238, 0x1876AC);
                    call(f_0018D878, 0x1876C0, self, v158 != 0 ? (int32_t)i32(frame.sp) : (int32_t)i32(frame.sp + 4));
                    v168 = i32(self + 0x258);
                    return ret(call_at(i32(i32(v168 + 0x1C) + 0x24), 0x1876D4, v168));
                }
            }
        }
    }
}
DECOMP_PORT(00187248, 0)

static void decomp_00187708(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x300);
    if (v7 != 0) {
        call(f_0018DA38, 0x187730, self, self + 0x14A8);
        call(f_002DD4F8, 0x18773C, i32(self + 0x300), self + 0x14A8);
        v7 = call(f_00176778, 0x187744);
        if (v7 == 2) {
            int32_t v22 = call(f_00176768, 0x187758);
            v7 = 0x50430000;
            if (i32(v22 + 0x14) != 0x8000226) {
                v7 |= 0x4152;
                if (i32(self + 0xC) != v7) {
                    v7 = u8(self + 0x250) & 4;
                    if (v7 == 0) {
                        call(f_00185248, 0x187794, i32(self + 0x300));
                        return tail(frame, f_002DD5B8, i32(self + 0x300), self + 0x14A8);
                    }
                }
            }
        }
    }
    return ret(v7);
}
DECOMP_PORT(00187708, 0)

static void decomp_001877C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    Num r137;
    Num r10;
    Num r11;
    int32_t v19;
    int32_t v25;
    Num r27;
    Num r36;
    int32_t v166;
    int32_t v167;
    int32_t v168;
    int32_t v45;
    Num r52;
    int32_t v53;
    Num r55;
    Num r60;
    Num r75;
    Num r97;
    Num r100;
    Num r104;
    Num r106;
    Num r107;
    Num r115;
    Num r119;
    Num r122;
    Num r124;
    Num r125;
    Num r126;
    Num r127;
    r10 = f32(self + 0x1B70);
    r11 = f32(self + 0x1B8C) - r10;
    if (0.2f < r11) {
        i32(self + 0x1B8C) = 0;
        if (call(f_0012F4F0, 0x18780C, 4, 0xA) >= 3) {
            r36 = f32(self + 0x1B8C);
        } else {
            v19 = i32(self + 0x1B58);
            if (v19 == 0) {
                v25 = i32(self + 0x1DC);
            } else {
                if (!(f32(v19 + 4) == 1.0f)) {
                    f32(v19 + 4) = 1.0f;
                    i32(v19 + 0x64) = 1;
                }
                i32(v19 + 0x58) = 0;
                i32(v19 + 0x54) = 1;
                i32(v19 + 0x5C) = 0;
                v25 = i32(self + 0x1DC);
            }
            r27 = f32(self + 0x1B60);
            i32(frame.sp) = v25;
            f32(frame.sp + 4) = 1.0f;
            f32(frame.sp + 8) = r27;
            i32(frame.sp + 0xC) = -1;
            call(f_00177328, 0x18788C, 5, frame.sp, 0x10);
            r36 = f32(self + 0x1B8C);
        }
        r10 = f32(self + 0x1B70);
        r11 = r36 - r10;
    }
    f32(self + 0x1B8C) = r10 + r11 * 0.99f;
    if (i32(self + 0xC) == 0x50434152) {
        v45 = i32(self + 0x260);
        if (call_at(i32(i32(v45) + 0x14), 0x1878D4, v45) == 0) {
            r52 = f32(self + 0x1B64);
            goto L187AF8;
        }
    }
    v53 = i32(self + 0x1BB8);
    if (v53 >= 3) {
        i32(self + 0x1BB4) = 0;
    } else {
        r55 = f32(self + 0x74);
        if (!(r55 < 0.35f)) {
            i32(self + 0x1BB4) = 0;
        } else {
            r60 = f32(self + 0x1BB4);
            if (v53 != 0 && abs(r60) <= 1.1920929e-07f && !(r55 < 0.0f)) {
                f32(self + 0x1BB4) = 0.0f;
            } else {
                r75 = r60 + 0.016683351f;
                f32(self + 0x1BB4) = r75;
                if (f32(self + 0x1B64) < 8.0f) f32(self + 0x1BB4) = r75 + 0.025025027f;
            }
        }
    }
    if (f32(self + 0x1BB4) < 3.0f) {
        r52 = f32(self + 0x1B64);
    } else {
        if (!(0.5f < f32(self + 0x74))) {
            if (0.5f < abs(f32(self + 0x80))) {
                r52 = f32(self + 0x1B64);
                goto L187AF8;
            }
            r97 = -f32(self + 0x68);
            r100 = f32(self + 0x7C);
            if (abs(r97) < 0.01f) r97 = 0.1f;
            r104 = f32(self + 0xC0);
            r106 = r100 * r97;
            r107 = f32(self + 0x110);
            f32(frame.sp) = r106;
            r115 = r104 * 29.920502f;
            r119 = r106 * r115;
            r122 = f32(self + 0x80) * r97;
            f32(frame.sp + 4) = r122;
            r124 = r122 * r115;
            r125 = f32(self + 0x84);
            f32(frame.sp + 0x10) = r119;
            r126 = r125 * r97;
            f32(frame.sp + 0x14) = r124;
            r127 = r126 * r115;
            f32(frame.sp + 8) = r126;
            f32(frame.sp + 0x18) = r127;
            r137 = 1.0f - max(0.0f, min((r107 * r106 + f32(self + 0x114) * r122 + f32(self + 0x118) * r126 - 1.5f) * 5.0f, 1.0f));
            f32(frame.sp + 0x18) = r127 * r137;
            f32(frame.sp + 0x10) = r119 * r137;
            f32(frame.sp + 0x14) = r124 * r137;
            call(f_0017D860, 0x187AF4, self, frame.sp + 0x10);
        } else {
            i32(self + 0x1BB4) = 0;
        }
        r52 = f32(self + 0x1B64);
    }
L187AF8:
    if (!(r52 < 0.5f)) {
        i32(self + 0x1BFC) = 0;
    } else if (!(f32(self + 0x1B84) < 0.1f)) {
        i32(self + 0x1BFC) = 0;
    } else if (!(0.9f < f32(self + 0x1B74))) {
        i32(self + 0x1BFC) = 0;
    } else {
        f32(self + 0x1BFC) = f32(self + 0x1BFC) + 0.016683351f;
    }
    v166 = 1;
    if (!(2.0f < f32(self + 0x1BFC))) v166 = 0;
    v167 = i32(self + 0x1C00);
    v168 = v166;
    if (v166 != v167) {
        i32(self + 0x1C00) = v166;
        v167 = call(f_001E0648, 0x187BB4, i32(self + 0x1DC), v168);
    }
    return ret(v167);
}
DECOMP_PORT(001877C8, 0)

static void decomp_00187BC8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x1DC);
    if (v1 != 0) return ret(v1);
    return tail(f_00187BE8);
}
DECOMP_PORT(00187BC8, kDiffNoResult)
