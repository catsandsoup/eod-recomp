// Pictures behind a menu, and how they move.
// Memory it takes, bytes: "gBack" 184, "gBack tracker" 12.
// State: 0x3D742C, 0x4137D0, 0x4137C8, 0x4137E0, 0x4137D8, 0x413768, 0x413760, 0x4A7DE4, 0x4A7DD8, 0x4A7DE0.
// Called by: widgets, credits, widgets_events, drawing_flat.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012F470(void), f_001326F8(void), f_002718F8(void), f_002945D0(void);
void f_00294798(void), f_00294D40(void), f_00294F20(void), f_00295148(void), f_00295278(void), f_002955B0(void), f_00295640(void);
void f_00295A30(void), f_00295D30(void), f_00295F78(void), f_00296440(void), f_00296610(void), f_00296730(void), f_00296808(void);
void f_00297298(void), f_002976B8(void), f_00297A00(void), f_00297B60(void), f_0029B390(void), f_0029E4C8(void), f_002A0CE0(void);
void f_00331DF0(void), f_00331E48(void), f_0033EC78(void), f_0034D5C0(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void);
void f_0034DB70(void), f_0034E530(void), f_0034F888(void), f_0034F928(void), f_0034FC78(void), f_00351320(void), f_00355290(void);
void f_0039BB28(void), f_0039BD68(void), f_003A72D8(void), f_003A7648(void), f_003A778C(void);
}

using namespace decomp_lang;

// BackdropPieceNew
static void decomp_00295370(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v23;
    int32_t v96;
    if (self != 0) {
        int32_t v25 = backdrop::first();
        if (v25 != 0) {
            int32_t v29 = i32(v25);
            for (;;) {
                if (call(f_003A72D8, 0x2953EC, v29 + 0x3C, self) == 0) break;
                v25 = i32(v25 + 8);
                if (v25 == 0) break;
                v29 = i32(v25);
            }
        }
        int32_t v38 = call(f_0012E870, 0x29541C, 0xB8, 0x4136F0 /* "gBack" */);
        if (call(f_001326F8, 0x295428, self) == 0) {
            i32(v38 + 0x30) = -1;
            call(f_00331E48, 0x29545C, 0x4136F8 /* "gBack: Texture %s not found for background." */, self);
            i32(v38 + 0x80) = 0;
        } else {
            i32(v38 + 0x30) = call(f_00355290, 0x295438, self, 0);
            i32(v38 + 0x80) = d;
        }
        call(f_003A778C, 0x29546C, v38 + 0x3C, self);
        if (call(f_003A7648, 0x295478, self, 0x4A7D5C) == 0) {
            call(f_00295278, 0x2954F8, v38);
        } else {
            call(f_00296730, 0x295488, v38);
            i32(v38 + 0xA0) = c;
            i32(v38 + 0x9C) = b;
            f32(v38 + 0xA4) = 30.0f;
            f32(v38 + 0x7C) = x0;
            f32(v38 + 0xB0) = 0.18f;
            f32(v38 + 0xB4) = 4.5f;
            f32(v38 + 0xA8) = 0.0015f;
            f32(v38 + 0xAC) = 0.035f;
            i32(v38 + 0x84) = 0x2D0;
            i32(v38 + 0x88) = 0x1E0;
        }
        int32_t v91 = backdrop::first();
        if (v38 != 0) {
            int32_t v92 = v91;
            if (v91 != 0) {
                int32_t v100 = i32(v92 + 8);
                if (v100 != 0) {
                    for (;;) {
                        v92 = v100;
                        int32_t v102 = i32(v92 + 8);
                        v100 = v102;
                        if (v102 == 0) break;
                    }
                }
                v96 = call(f_0012E870, 0x295560, 0xC, 0x4136E0 /* "gBack tracker" */);
                i32(v92 + 8) = v96;
            } else {
                v96 = call(f_0012E870, 0x295518, 0xC, 0x4136E0 /* "gBack tracker" */);
                backdrop::first() = v96;
            }
            i32(v96 + 4) = 1;
            i32(v96 + 8) = 0;
            i32(v96) = v38;
        }
        v23 = v38;
    } else {
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(00295370, 0)

// BackdropPieceDelete
static void decomp_002955B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v17;
    int32_t v19;
    call(f_00295148, 0x2955C4, self);
    call(f_00351320, 0x2955CC, i32(self + 0x30));
    v14 = backdrop::first();
    if (i32(v14) == self) {
        v19 = i32(v14 + 8);
    } else {
        for (;;) {
            v17 = v14;
            v14 = i32(v14 + 8);
            if (i32(v14) == self) {
                v19 = i32(v14 + 8);
                if (v17 == 0) break;
                i32(v17 + 8) = v19;
                goto L295610;
            }
        }
    }
    backdrop::first() = v19;
L295610:
    i32(v14 + 4) = 0;
    i32(v14 + 8) = 0;
    i32(v14) = 0;
    call(f_0012DC30, 0x295624, v14);
    return ret(call(f_0012DC30, 0x29562C, self));
}
DECOMP_PORT(002955B0, 0)

// BackdropPieceSetView
static void decomp_00295640(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v10 = u64(b + 8);
    uint64_t v11 = u64(b + 0x10);
    uint64_t v12 = u64(b + 0x18);
    u64(frame.sp) = u64(b);
    u64(frame.sp + 8) = v10;
    u64(frame.sp + 0x10) = v11;
    u64(frame.sp + 0x18) = v12;
    uint64_t v14 = u64(b + 0x28);
    u64(frame.sp + 0x20) = u64(b + 0x20);
    u64(frame.sp + 0x28) = v14;
    int32_t v15 = call(f_00294D40, 0x2956BC);
    if (self + 0x24 != frame.sp + 0x24) {
        Num r42 = f32(frame.sp + 0x28);
        Num r43 = f32(frame.sp + 0x2C);
        Num r44 = f32(frame.sp + 0x24);
        backdrop_piece::x(self) = r44 * f32(v15) + r42 * f32(v15 + 0xC) + r43 * f32(v15 + 0x18);
        backdrop_piece::y(self) = r44 * f32(v15 + 4) + r42 * f32(v15 + 0x10) + r43 * f32(v15 + 0x1C);
        backdrop_piece::z(self) = f32(frame.sp + 0x24) * f32(v15 + 8) + f32(frame.sp + 0x28) * f32(v15 + 0x14) + f32(frame.sp + 0x2C) * f32(v15 + 0x20);
    } else {
        Num r21 = backdrop_piece::x(self);
        Num r22 = backdrop_piece::y(self);
        Num r23 = backdrop_piece::z(self);
        Num r30 = f32(v15 + 4);
        Num r31 = f32(v15 + 0x1C);
        Num r32 = f32(v15 + 0x10);
        Num r36 = f32(v15 + 8);
        Num r37 = f32(v15 + 0x14);
        Num r38 = f32(v15 + 0x20);
        backdrop_piece::x(self) = r21 * f32(v15) + r22 * f32(v15 + 0xC) + r23 * f32(v15 + 0x18);
        backdrop_piece::y(self) = r21 * r30 + r22 * r32 + r23 * r31;
        backdrop_piece::z(self) = r21 * r36 + r22 * r37 + r23 * r38;
    }
    backdrop_piece::x(self) = backdrop_piece::x(self) + f32(v15 + 0x24);
    backdrop_piece::y(self) = backdrop_piece::y(self) + f32(v15 + 0x28);
    backdrop_piece::z(self) = backdrop_piece::z(self) + f32(v15 + 0x2C);
    if (self != frame.sp && self != v15) {
        Num r85 = f32(frame.sp + 0xC);
        f32(self) = f32(v15) * f32(frame.sp) + f32(v15 + 0xC) * f32(frame.sp + 4) + f32(v15 + 0x18) * f32(frame.sp + 8);
        Num r94 = f32(frame.sp + 0x18);
        f32(self + 0xC) = f32(v15) * r85 + f32(v15 + 0xC) * f32(frame.sp + 0x10) + f32(v15 + 0x18) * f32(frame.sp + 0x14);
        Num r103 = f32(frame.sp);
        f32(self + 0x18) = f32(v15) * r94 + f32(v15 + 0xC) * f32(frame.sp + 0x1C) + f32(v15 + 0x18) * f32(frame.sp + 0x20);
        Num r112 = f32(frame.sp + 0xC);
        f32(self + 4) = f32(v15 + 4) * r103 + f32(v15 + 0x10) * f32(frame.sp + 4) + f32(v15 + 0x1C) * f32(frame.sp + 8);
        f32(self + 0x10) = f32(v15 + 4) * r112 + f32(v15 + 0x10) * f32(frame.sp + 0x10) + f32(v15 + 0x1C) * f32(frame.sp + 0x14);
        Num r130 = f32(frame.sp);
        f32(self + 0x1C) = f32(v15 + 4) * f32(frame.sp + 0x18) + f32(v15 + 0x10) * f32(frame.sp + 0x1C) + f32(v15 + 0x1C) * f32(frame.sp + 0x20);
        Num r139 = f32(frame.sp + 0xC);
        f32(self + 8) = f32(v15 + 8) * r130 + f32(v15 + 0x14) * f32(frame.sp + 4) + f32(v15 + 0x20) * f32(frame.sp + 8);
        Num r148 = f32(frame.sp + 0x20);
        f32(self + 0x14) = f32(v15 + 8) * r139 + f32(v15 + 0x14) * f32(frame.sp + 0x10) + f32(v15 + 0x20) * f32(frame.sp + 0x14);
        f32(self + 0x20) = f32(v15 + 8) * f32(frame.sp + 0x18) + f32(v15 + 0x14) * f32(frame.sp + 0x1C) + f32(v15 + 0x20) * r148;
    } else {
        Num r157 = f32(frame.sp + 4);
        Num r158 = f32(frame.sp + 8);
        Num r159 = f32(v15 + 0x20);
        Num r160 = f32(v15);
        Num r161 = f32(v15 + 0xC);
        Num r162 = f32(v15 + 0x18);
        Num r163 = f32(v15 + 8);
        Num r164 = f32(v15 + 0x14);
        Num r165 = f32(frame.sp);
        Num r166 = f32(v15 + 4);
        Num r170 = f32(v15 + 0x10);
        Num r174 = f32(v15 + 0x1C);
        Num r175 = f32(frame.sp + 0xC);
        Num r179 = f32(frame.sp + 0x10);
        Num r180 = f32(frame.sp + 0x14);
        Num r181 = f32(frame.sp + 0x20);
        Num r185 = f32(frame.sp + 0x18);
        Num r189 = f32(frame.sp + 0x1C);
        f32(self + 0x20) = r163 * r185 + r164 * r189 + r159 * r181;
        f32(self) = r160 * r165 + r161 * r157 + r162 * r158;
        f32(self + 0xC) = r160 * r175 + r161 * r179 + r162 * r180;
        f32(self + 0x18) = r160 * r185 + r161 * r189 + r162 * r181;
        f32(self + 4) = r166 * r165 + r170 * r157 + r174 * r158;
        f32(self + 0x10) = r166 * r175 + r170 * r179 + r174 * r180;
        f32(self + 0x1C) = r166 * r185 + r170 * r189 + r174 * r181;
        f32(self + 8) = r163 * r165 + r164 * r157 + r159 * r158;
        f32(self + 0x14) = r163 * r175 + r164 * r179 + r159 * r180;
    }
    return ret(v15 + 0x24);
}
DECOMP_PORT(00295640, kDiffNoResult)

// BackdropPieceDraw
static void decomp_00295A30(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    Num r16 = backdrop_piece::depth(self);
    Num r18 = to_float(backdrop_piece::repeats(self));
    int32_t v21 = call(f_00297A00, 0x295A80, backdrop_piece::colour(self));
    Num r25 = to_float(backdrop_piece::half_width(self));
    int32_t v26 = backdrop_piece::second_colour(self);
    Num r28 = to_float(backdrop_piece::half_height(self));
    Num r32 = -r25;
    call(f_00297B60, 0x295AC4, frame.sp + 0x80, v21, v26, r32, r28, r16, Num(0.0f), Num(0.0f));
    Num r43 = -r28;
    u64(frame.sp) = u64(frame.sp + 0x80);
    u64(frame.sp + 8) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
    call(f_00297B60, 0x295B2C, frame.sp + 0x80, v21, v26, r25, r28, r16, r18, Num(0.0f));
    u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
    call(f_00297B60, 0x295B90, frame.sp + 0x80, v21, v26, r32, r43, r16, Num(0.0f), r18);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
    call(f_00297B60, 0x295BF4, frame.sp + 0x80, v21, v26, r25, r43, r16, r18, r18);
    u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
    int32_t v97 = i32(0x413768);
    u64(frame.sp + 0x80) = u64(0x413760);
    i32(frame.sp + 0x88) = v97;
    uint64_t v100 = u64(self + 8);
    uint64_t v101 = u64(self + 0x10);
    uint64_t v102 = u64(self + 0x18);
    u64(frame.sp + 0xD0) = u64(self);
    u64(frame.sp + 0xD8) = v100;
    u64(frame.sp + 0xE0) = v101;
    u64(frame.sp + 0xE8) = v102;
    uint64_t v104 = u64(self + 0x28);
    u64(frame.sp + 0xF0) = u64(self + 0x20);
    u64(frame.sp + 0xF8) = v104;
    call(f_00295640, 0x295CCC, frame.sp + 0xA0, frame.sp + 0xD0);
    call(f_0034F928, 0x295CD8, backdrop_piece::texture(self), frame.sp + 0xA0);
    call(f_0034DB70, 0x295CEC, frame.sp, kKeep, frame.sp + 0x80, 6);
    return ret(call(f_0034F888, 0x295CF4));
}
DECOMP_PORT(00295A30, 0)

// BackdropPieceShake
static void decomp_00295D30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r70;
    Num r72;
    Num r74;
    int32_t v14;
    int32_t v17;
    int32_t v83;
    Num r26;
    Num r28;
    Num r30;
    Num r94;
    int32_t v32;
    Num r96;
    Num r34;
    Num r35;
    Num r98;
    Num r39;
    Num r45;
    Num r48;
    int32_t v58;
    int32_t v61;
    if (backdrop_piece::turns(self) != 0) {
        v14 = to_int(backdrop_piece::turn_jitter(self) * 10000000.0f);
        v17 = call(f_0012F470, 0x295D78, 2, 0 - v14, v14 + 1);
        r26 = backdrop_piece::turn_most(self);
        r28 = backdrop_piece::turn_speed(self) + to_float(v17) * 1e-07f;
        backdrop_piece::turn_speed(self) = r28;
        if (!(r26 < r28)) {
            r30 = -r26;
            if (r28 < r30) backdrop_piece::turn_speed(self) = r30;
        } else {
            backdrop_piece::turn_speed(self) = r26;
        }
    }
    v32 = backdrop_piece::drifts(self);
    if (v32 != 0) {
        r34 = backdrop_piece::drift_reach(self);
        r35 = backdrop_piece::x(self);
        if (!(r34 < r35)) {
            r39 = backdrop_piece::drift_jitter(self);
            if (r35 < -r34) backdrop_piece::speed_x(self) = backdrop_piece::speed_x(self) + r39;
        } else {
            r39 = backdrop_piece::drift_jitter(self);
            backdrop_piece::speed_x(self) = backdrop_piece::speed_x(self) - r39;
        }
        r45 = backdrop_piece::y(self);
        if (!(r34 < r45)) {
            if (!(r45 < -r34)) goto L295E60;
            r48 = backdrop_piece::speed_y(self) + r39;
        } else {
            r48 = backdrop_piece::speed_y(self) - r39;
        }
        backdrop_piece::speed_y(self) = r48;
L295E60:
        v58 = to_int(r39 * 10000000.0f);
        v61 = call(f_0012F470, 0x295E8C, 2, 0 - v58, v58 + 1);
        r70 = backdrop_piece::drift_most(self);
        r72 = backdrop_piece::speed_x(self) + to_float(v61) * 1e-07f;
        backdrop_piece::speed_x(self) = r72;
        if (!(r70 < r72)) {
            r74 = -r70;
            if (r72 < r74) backdrop_piece::speed_x(self) = r74;
        } else {
            backdrop_piece::speed_x(self) = r70;
        }
        v83 = to_int(backdrop_piece::drift_jitter(self) * 10000000.0f);
        v32 = call(f_0012F470, 0x295F10, 2, 0 - v83, v83 + 1);
        r94 = backdrop_piece::drift_most(self);
        r96 = backdrop_piece::speed_y(self) + to_float(v32) * 1e-07f;
        backdrop_piece::speed_y(self) = r96;
        if (!(r94 < r96)) {
            r98 = -r94;
            if (r96 < r98) backdrop_piece::speed_y(self) = r98;
        } else {
            backdrop_piece::speed_y(self) = r94;
        }
    }
    return ret(v32);
}
DECOMP_PORT(00295D30, kDiffNoResult)

// BackdropPieceStep
static void decomp_00295F78(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v16 = backdrop_piece::turns(self);
    Num r17 = backdrop_piece::turn_speed(self) * x0;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = r17;
    if (v16 != 0) {
        Num r18 = f32(frame.sp);
        Num r26 = call_f(f_0039BB28, 0x295FE0, r18);
        Num r31 = call_f(f_0039BD68, 0x295FEC, r18);
        f32(frame.sp + 0x10) = r26;
        f32(frame.sp + 0x14) = r18;
        f32(frame.sp + 0x1C) = r18;
        f32(frame.sp + 0x18) = -r31;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp + 0x30) = r26;
        f32(frame.sp + 0x24) = r18;
        f32(frame.sp + 0x2C) = r18;
        f32(frame.sp + 0x28) = r31;
        Num r36 = call_f(f_0039BB28, 0x29601C, r18);
        Num r41 = call_f(f_0039BD68, 0x296028, r18);
        f32(frame.sp + 0x60) = r36;
        f32(frame.sp + 0x40) = 1.0f;
        f32(frame.sp + 0x44) = r18;
        f32(frame.sp + 0x48) = r18;
        f32(frame.sp + 0x4C) = r18;
        f32(frame.sp + 0x50) = r36;
        f32(frame.sp + 0x58) = r18;
        f32(frame.sp + 0x5C) = -r41;
        f32(frame.sp + 0x54) = r41;
        Num r44 = f32(frame.sp + 0x10);
        Num r45 = f32(frame.sp + 0x58);
        Num r46 = f32(frame.sp + 0x50);
        Num r47 = f32(frame.sp + 0x5C);
        Num r48 = f32(frame.sp + 0x4C);
        Num r49 = f32(frame.sp + 0x44);
        Num r50 = f32(frame.sp + 0x14);
        Num r51 = f32(frame.sp + 0x18);
        Num r52 = f32(frame.sp + 0x54);
        Num r56 = f32(frame.sp + 0x60);
        Num r60 = f32(frame.sp + 0x48);
        Num r64 = f32(frame.sp + 0x20);
        Num r65 = f32(frame.sp + 0x28);
        Num r66 = f32(frame.sp + 0x2C);
        Num r67 = f32(frame.sp + 0x1C);
        Num r68 = f32(frame.sp + 0x24);
        Num r69 = f32(frame.sp + 0x30);
        f32(frame.sp + 0x10) = 1.0f * r44 + r48 * r50 + r45 * r51;
        f32(frame.sp + 0x1C) = 1.0f * r67 + r48 * r64 + r45 * r68;
        f32(frame.sp + 0x28) = 1.0f * r65 + r48 * r66 + r45 * r69;
        f32(frame.sp + 0x14) = r49 * r44 + r46 * r50 + r47 * r51;
        f32(frame.sp + 0x20) = r49 * r67 + r46 * r64 + r47 * r68;
        f32(frame.sp + 0x2C) = r49 * r65 + r46 * r66 + r47 * r69;
        f32(frame.sp + 0x18) = r60 * r44 + r52 * r50 + r56 * r51;
        f32(frame.sp + 0x24) = r60 * r67 + r52 * r64 + r56 * r68;
        f32(frame.sp + 0x30) = r60 * r65 + r52 * r66 + r56 * r69;
        Num r90 = call_f(f_0039BB28, 0x29612C, r17);
        Num r95 = call_f(f_0039BD68, 0x296138, r17);
        f32(frame.sp + 0x40) = r90;
        f32(frame.sp + 0x50) = r90;
        f32(frame.sp + 0x5C) = r18;
        f32(frame.sp + 0x48) = r18;
        f32(frame.sp + 0x54) = r18;
        f32(frame.sp + 0x58) = r18;
        f32(frame.sp + 0x44) = r95;
        f32(frame.sp + 0x4C) = -r95;
        f32(frame.sp + 0x60) = 1.0f;
        Num r97 = f32(frame.sp + 0x4C);
        Num r98 = f32(frame.sp + 0x58);
        Num r99 = f32(frame.sp + 0x50);
        Num r100 = f32(frame.sp + 0x5C);
        Num r101 = f32(frame.sp + 0x10);
        Num r102 = f32(frame.sp + 0x44);
        Num r103 = f32(frame.sp + 0x40);
        Num r104 = f32(frame.sp + 0x14);
        Num r105 = f32(frame.sp + 0x18);
        Num r106 = f32(frame.sp + 0x54);
        Num r109 = r102 * r101 + r99 * r104 + r100 * r105;
        Num r110 = f32(frame.sp + 0x48);
        Num r116 = r110 * r101 + r106 * r104 + 1.0f * r105;
        Num r117 = f32(frame.sp + 0x20);
        Num r118 = f32(frame.sp + 0x28);
        Num r119 = f32(frame.sp + 0x2C);
        Num r120 = f32(frame.sp + 0x1C);
        Num r121 = f32(frame.sp + 0x24);
        Num r122 = f32(frame.sp + 0x30);
        Num r125 = r103 * r120 + r97 * r117 + r98 * r121;
        Num r128 = r102 * r118 + r99 * r119 + r100 * r122;
        Num r131 = r103 * r118 + r97 * r119 + r98 * r122;
        Num r134 = r102 * r120 + r99 * r117 + r100 * r121;
        f32(frame.sp + 0x10) = r103 * r101 + r97 * r104 + r98 * r105;
        Num r137 = r110 * r120 + r106 * r117 + 1.0f * r121;
        f32(frame.sp + 0x14) = r109;
        f32(frame.sp + 0x18) = r116;
        Num r140 = r110 * r118 + r106 * r119 + 1.0f * r122;
        f32(frame.sp + 0x1C) = r125;
        f32(frame.sp + 0x28) = r131;
        f32(frame.sp + 0x20) = r134;
        f32(frame.sp + 0x2C) = r128;
        f32(frame.sp + 0x24) = r137;
        f32(frame.sp + 0x30) = r140;
        Num r141 = f32(self);
        Num r142 = f32(self + 4);
        Num r143 = f32(self + 8);
        Num r144 = f32(frame.sp + 0x10);
        Num r148 = f32(self + 0xC);
        Num r152 = f32(self + 0x10);
        Num r156 = f32(self + 0x14);
        Num r157 = f32(self + 0x18);
        Num r161 = f32(self + 0x1C);
        Num r165 = f32(self + 0x20);
        f32(self) = r144 * r141 + r125 * r142 + r131 * r143;
        f32(self + 0xC) = r144 * r148 + r125 * r152 + r131 * r156;
        f32(self + 0x18) = r144 * r157 + r125 * r161 + r131 * r165;
        f32(self + 4) = r109 * r141 + r134 * r142 + r128 * r143;
        f32(self + 0x10) = r109 * r148 + r134 * r152 + r128 * r156;
        f32(self + 0x1C) = r109 * r157 + r134 * r161 + r128 * r165;
        f32(self + 8) = r116 * r141 + r137 * r142 + r140 * r143;
        f32(self + 0x14) = r116 * r148 + r137 * r152 + r140 * r156;
        f32(self + 0x20) = r116 * r157 + r137 * r161 + r140 * r165;
    }
    Num r180 = backdrop_piece::speed_x(self) * x0;
    int32_t v181 = backdrop_piece::drifts(self);
    Num r182 = backdrop_piece::speed_y(self) * x0;
    i32(frame.sp + 0x18) = 0;
    f32(frame.sp + 0x10) = r180;
    f32(frame.sp + 0x14) = r182;
    if (v181 != 0) {
        v181 = self + 0x24;
        backdrop_piece::x(self) = backdrop_piece::x(self) + r180;
        f32(v181 + 4) = f32(v181 + 4) + r182;
        f32(v181 + 8) = f32(v181 + 8) + f32(frame.sp + 0x18);
    }
    Num r190 = f32(self);
    Num r191 = f32(self + 4);
    Num r192 = f32(self + 0x18);
    Num r193 = f32(self + 0x1C);
    Num r194 = f32(self + 8);
    Num r196 = r192 * r191 - r193 * r190;
    Num r197 = f32(self + 0x20);
    Num r202 = r197 * r190 - r192 * r194;
    Num r204 = r193 * r194 - r197 * r191;
    Num r210 = rsqrt(1.0f, r204 * r204 + r202 * r202 + r196 * r196);
    Num r212 = rsqrt(1.0f, r190 * r190 + r191 * r191 + r194 * r194);
    Num r213 = r196 * r210;
    Num r214 = r190 * r212;
    Num r216 = r194 * r212;
    Num r218 = r191 * r212;
    f32(self + 0x14) = r213;
    Num r219 = r204 * r210;
    f32(self) = r214;
    Num r220 = r202 * r210;
    Num r222 = r216 * r219 - r214 * r213;
    Num r224 = r218 * r213 - r216 * r220;
    Num r226 = r214 * r220 - r218 * r219;
    f32(self + 8) = r216;
    f32(self + 0x20) = r226;
    f32(self + 4) = r218;
    f32(self + 0xC) = r219;
    f32(self + 0x10) = r220;
    f32(self + 0x18) = r224;
    f32(self + 0x1C) = r222;
    f32(frame.sp + 0x20) = r214;
    f32(frame.sp + 0x24) = r218;
    f32(frame.sp + 0x28) = r216;
    f32(frame.sp + 0x30) = r219;
    f32(frame.sp + 0x34) = r220;
    f32(frame.sp + 0x38) = r213;
    f32(frame.sp + 0x40) = r224;
    f32(frame.sp + 0x44) = r222;
    f32(frame.sp + 0x48) = r226;
    return ret_f(r224, v181);
}
DECOMP_PORT(00295F78, kDiffFloatRet)

// BackdropPieceUpdate
static void decomp_00296440(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00295D30, 0x296454, self);
    Num r11 = call_f(f_002718F8, 0x29645C);
    return tail(frame, f_00295F78, self, r11);
}
DECOMP_PORT(00296440, 0)

// BackdropPieceMoveBack
static void decomp_00296478(void) {
    const int32_t self = arg(0);
    int32_t v3;
    int32_t v4;
    int32_t v5;
    int32_t v7;
    int32_t v8;
    int32_t v9;
    v3 = backdrop::first();
    v4 = v3;
    if (v3 != 0) {
        v5 = i32(v3);
        for (;;) {
            v7 = backdrop::first();
            if (v5 == self) goto L2964AC;
            v3 = i32(v3 + 8);
            if (v3 == 0) break;
            v5 = i32(v3);
        }
    }
    v3 = 0;
    v7 = backdrop::first();
L2964AC:
    v8 = 0;
    if (v3 != v7) {
        if (v4 != 0) {
            v9 = i32(v4 + 8);
            for (;;) {
                if (v9 == v3) {
                    v7 = i32(v3 + 8);
                    i32(v3 + 8) = v4;
                    i32(v4 + 8) = v7;
                    if (v8 == 0) {
                        backdrop::first() = v3;
                        return ret(v7);
                    }
                    i32(v8 + 8) = v3;
                    return ret(v7);
                }
                v8 = v4;
                v4 = v9;
                if (v4 == 0) break;
                v9 = i32(v4 + 8);
            }
        }
        return tail(f_00331E48, 0x413770 /* "gBack: Error in moving %s backwards" */, self + 0x3C, v8, 0x3D0000);
    }
    return ret(v7);
}
DECOMP_PORT(00296478, 0)

// BackdropPieceMoveForward
static void decomp_00296508(void) {
    const int32_t self = arg(0);
    int32_t v3;
    int32_t v5;
    int32_t v6;
    int32_t v7;
    int32_t v9;
    int32_t v10;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    v3 = backdrop::first();
    v5 = v3;
    if (v3 != 0) {
        v6 = i32(v5);
        for (;;) {
            v7 = v5;
            if (v6 == self) goto L296540;
            v5 = i32(v5 + 8);
            if (v5 == 0) break;
            v6 = i32(v5);
        }
    }
    v7 = 0;
L296540:
    if (v7 == backdrop::first()) {
        v9 = i32(v7 + 8);
        v10 = i32(v9 + 8);
        i32(v7 + 8) = v10;
        i32(v10 + 8) = v7;
        backdrop::first() = v9;
        return ret(v10);
    }
    if (v3 != 0) {
        v12 = i32(v3 + 8);
        for (;;) {
            if (v12 == v7) {
                v13 = i32(v12 + 8);
                if (v13 == 0) return ret(v13);
                i32(v3 + 8) = v13;
                v14 = i32(v12 + 8);
                v15 = i32(v14 + 8);
                i32(v14 + 8) = v12;
                i32(v12 + 8) = v15;
                return ret(v14);
            }
            v3 = v12;
            if (v3 == 0) break;
            v12 = i32(v3 + 8);
        }
    }
    return tail(f_00331E48, 0x413798 /* "gBack: Error in moving %s forwards" */, self + 0x3C, v3, v7, 0x3D0000);
}
DECOMP_PORT(00296508, 0)

// BackdropsStaticInit
static void decomp_002965C0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2965D4, 0x4A7DF8);
    i32(0x4A7DE4) = 0x7B;
    i32(0x4A7DD8) = 0x7F000000;
    i32(0x4A7DE0) = 0;
    i32(0x4A7DF0) = 0;
    i32(0x4A7DE8) = 0;
    i32(0x4A7DEC) = 0;
    return ret(0x4A7DE0);
}
DECOMP_PORT(002965C0, 0)

// BackdropPieceCount
static void decomp_00296610(void) {
    int32_t v1 = backdrop::first();
    int32_t i = 0;
    if (v1 != 0) {
        for (;;) {
            v1 = i32(v1 + 8);
            ++i;
            if (v1 == 0) break;
        }
    }
    return ret(i);
}
DECOMP_PORT(00296610, 0)

// BackdropStepAll
static void decomp_00296648(void) {
    Frame frame(0x30);
    int32_t v8 = result();
    int32_t v5 = backdrop::first();
    if (v5 != 0) {
        for (;;) {
            v8 = call(f_00296440, 0x296670, i32(v5));
            v5 = i32(v5 + 8);
            if (v5 == 0) break;
        }
    }
    int32_t v11 = backdrop::first();
    if (v11 != 0) {
        for (;;) {
            v8 = call(f_00295A30, 0x296690, i32(v11));
            v11 = i32(v11 + 8);
            if (v11 == 0) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00296648, 0)

// BackdropPieceSetSpeed
static void decomp_002966B0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    // reads register 2 on entry: v4
    backdrop_piece::depth(self) = x2;
    backdrop_piece::x(self) = x0;
    backdrop_piece::y(self) = x1;
    return;
}
DECOMP_PORT(002966B0, 0)

// BackdropPieceSetTurnJitter
static void decomp_002966C0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v3
    backdrop_piece::turn_most(self) = x1;
    backdrop_piece::turn_jitter(self) = x0;
    return;
}
DECOMP_PORT(002966C0, 0)

// BackdropPieceSetDriftJitter
static void decomp_002966D0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v3
    backdrop_piece::drift_most(self) = x1;
    backdrop_piece::drift_jitter(self) = x0;
    return;
}
DECOMP_PORT(002966D0, 0)

// BackdropPieceSetReach
static void decomp_002966E0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    backdrop_piece::drift_reach(self) = x0;
    return;
}
DECOMP_PORT(002966E0, 0)

// BackdropPieceSetMotion
static void decomp_002966E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v3
    backdrop_piece::drifts(self) = c;
    backdrop_piece::turns(self) = b;
    return;
}
DECOMP_PORT(002966E8, 0)

// BackdropPieceSetMiddle
static void decomp_002966F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6 = ((int32_t)((uint32_t)b >> 0x1F) + b) >> 1;
    backdrop_piece::half_width(self) = v6;
    backdrop_piece::half_height(self) = ((int32_t)((uint32_t)c >> 0x1F) + c) >> 1;
    return ret(v6);
}
DECOMP_PORT(002966F8, 0)

// BackdropPieceSetColour
static void decomp_00296720(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    backdrop_piece::colour(self) = b;
    return;
}
DECOMP_PORT(00296720, 0)

// BackdropPieceSetSecondColour
static void decomp_00296728(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    backdrop_piece::second_colour(self) = b;
    return;
}
DECOMP_PORT(00296728, 0)

// BackdropPieceInit
static void decomp_00296730(void) {
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    f32(self + 0x20) = 1.0f;
    f32(self) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    f32(self + 0x10) = 1.0f;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    backdrop_piece::x(self) = 0.0f;
    backdrop_piece::z(self) = 0.0f;
    backdrop_piece::y(self) = 0.0f;
    backdrop_piece::second_colour(self) = (int32_t)0xFF000000u;
    backdrop_piece::colour(self) = -1;
    backdrop_piece::speed_y(self) = 0.0f;
    backdrop_piece::turn_speed(self) = 0.0f;
    backdrop_piece::speed_x(self) = 0.0f;
    return ret(-1);
}
DECOMP_PORT(00296730, kDiffNoResult)

// BackdropDrawAll
static void decomp_00296790(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v4 = backdrop::first();
    if (v4 != 0) {
        for (;;) {
            v2 = call(f_00295A30, 0x2967B0, i32(v4));
            v4 = i32(v4 + 8);
            if (v4 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(00296790, 0)

// BackdropPieceFind
static void decomp_002967D0(void) {
    const int32_t self = arg(0);
    int32_t v1 = backdrop::first();
    if (v1 != 0) {
        int32_t v2 = i32(v1);
        for (;;) {
            if (v2 == self) return ret(v1);
            v1 = i32(v1 + 8);
            if (v1 == 0) break;
            v2 = i32(v1);
        }
    }
    return ret(0);
}
DECOMP_PORT(002967D0, 0)

// BackdropFreeAll
static void decomp_00296808(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_00296610, 0x29681C);
    if (v5 != 0) {
        v5 = call(f_00331E48, 0x296830, 0x4136A8 /* "gBack: Some backgrounds still set, deallocating now:" */);
        int32_t v13 = backdrop::first();
        if (v13 != 0) {
            call(f_002955B0, 0x296844, i32(v13));
            v5 = i32(v13 + 8);
            backdrop::first() = v5;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00296808, kDiffNoResult)

// BackdropBegin
static void decomp_00296868(void) {
    Frame frame(0x10);
    if (backdrop::first() != 0) call(f_00331DF0, 0x296888, 0x413660 /* "gBack system started twice.  Next time just call gBackBegin " */);
    i8(0x4A7D5C) = u8(0x413658);
    return ret(0x410000);
}
DECOMP_PORT(00296868, kDiffNoResult)

// UiSystemEnd
static void decomp_002968A8(void) {
    Frame frame(0x10);
    call(f_00294798, 0x2968B8);
    call(f_00294F20, 0x2968C4, i32(0x3D7434));
    call(f_002A0CE0, 0x2968CC);
    call(f_0029E4C8, 0x2968D4);
    call(f_00296808, 0x2968DC);
    call(f_0029B390, 0x2968E4);
    return tail(frame, f_002945D0);
}
DECOMP_PORT(002968A8, kDiffNoResult)

// DrawTexturedSkewed
static void decomp_002968F0(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    int32_t v133;
    int32_t v145;
    Num r95;
    Num r96;
    int32_t v121;
    Num r17 = x2;
    f32(frame.sp + 0xA4) = x0 + x3;
    f32(frame.sp + 0xAC) = x1 + x4;
    f32(frame.sp + 0xA0) = x0;
    f32(frame.sp + 0xA8) = x1;
    if ((b & 1) != 0) {
        Num r37 = x1 + x6 * x5;
        f32(frame.sp + 0xA8) = r37;
        f32(frame.sp + 0xAC) = r37 + x4;
    }
    if ((b & 2) != 0) {
        Num r43 = x0 + x6 * x5;
        f32(frame.sp + 0xA0) = r43;
        f32(frame.sp + 0xA4) = r43 + x3;
    }
    if ((b & 4) != 0) r17 += x6 * x5;
    int32_t v46 = call(f_00294D40, 0x2969B4);
    Num r50 = -320.0f;
    call(f_0034F928, 0x2969C8, -1, v46);
    Num r57 = 320.0f;
    Num r59 = -240.0f;
    int32_t v61 = call(f_00297A00, 0x2969E0, self);
    Num r65 = 240.0f;
    if ((b & 8) != 0) {
        r65 = x7 + r65;
        r50 -= x7;
        r57 = x7 + r57;
        r59 -= x7;
    }
    if ((b & 0x18) == 0) {
        v121 = frame.sp + 0x20;
        v133 = frame.sp + 0x40;
        v145 = frame.sp + 0x60;
    } else {
        Num r71 = r57 - r50;
        Num r72 = r65 - r59;
        Num r77 = -1.0f;
        call(f_002976B8, 0x296A34, frame.sp + 0xA0, frame.sp + 0xA4, r50, r57, r71);
        Num r87 = -1.0f;
        call(f_002976B8, 0x296A50, frame.sp + 0xA8, frame.sp + 0xAC, r59, r65, r72);
        Num r91 = -1.0f;
        Num r92 = f32(frame.sp + 0xA0);
        Num r94 = -1.0f;
        if (!(r92 < r50)) {
            r95 = f32(frame.sp + 0xA8);
            r96 = f32(frame.sp + 0xAC);
        } else {
            r91 = f32(frame.sp + 0xA8);
            r87 = r92 + r71;
            r94 = f32(frame.sp + 0xAC);
            r77 = r57;
            r95 = r91;
            r96 = r94;
        }
        Num r97 = f32(frame.sp + 0xA4);
        if (r57 < r97) {
            r77 = r97 - r71;
            r87 = r50;
            r91 = r95;
            r94 = r96;
        }
        if (r95 < r59) {
            r91 = r95 + r72;
            r94 = r65;
            if (r87 == -1.0f) {
                r87 = r92;
                r77 = r97;
            }
        }
        if (r65 < r96) {
            r91 = r59;
            r94 = r96 - (r65 - r91);
            if (r87 == -1.0f) {
                r87 = r92;
                r77 = r97;
            }
        }
        call(f_00297298, 0x296B44, frame.sp, v61, r87, r91, r17, Num(0.0f), Num(0.0f));
        v121 = frame.sp + 0x20;
        call(f_00297298, 0x296B70, v121, v61, r77, r91, r17, Num(1.0f), Num(0.0f));
        v133 = frame.sp + 0x40;
        call(f_00297298, 0x296B98, v133, v61, r87, r94, r17, Num(0.0f), Num(1.0f));
        v145 = frame.sp + 0x60;
        call(f_00297298, 0x296BBC, v145, v61, r77, r94, r17, Num(1.0f), Num(1.0f));
        int32_t v160 = i32(0x4137D0);
        u64(frame.sp + 0x80) = u64(0x4137C8);
        i32(frame.sp + 0x88) = v160;
        call(f_0034DB70, 0x296BF4, frame.sp, kKeep, frame.sp + 0x80, 6);
    }
    call(f_00297298, 0x296C30, frame.sp, v61, Num(f32(frame.sp + 0xA0)), Num(f32(frame.sp + 0xA8)), r17, Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296C58, v121, v61, Num(f32(frame.sp + 0xA4)), Num(f32(frame.sp + 0xA8)), r17, Num(1.0f), Num(0.0f));
    call(f_00297298, 0x296C78, v133, v61, Num(f32(frame.sp + 0xA0)), Num(f32(frame.sp + 0xAC)), r17, Num(0.0f), Num(1.0f));
    call(f_00297298, 0x296C98, v145, v61, Num(f32(frame.sp + 0xA4)), Num(f32(frame.sp + 0xAC)), r17, Num(1.0f), Num(1.0f));
    int32_t v210 = i32(0x4137D0);
    u64(frame.sp + 0x90) = u64(0x4137C8);
    i32(frame.sp + 0x98) = v210;
    call(f_0034DB70, 0x296CD0, frame.sp, kKeep, frame.sp + 0x90, 6);
    return ret(call(f_0034F888, 0x296CD8));
}
DECOMP_PORT(002968F0, kDiffNoResult)

// FlatSceneBegin
static void decomp_00296D28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0034D8A0, 0x296D54, 0, 0, view::screen_width(), view::screen_height());
    call(f_0034D988, 0x296D5C, 3);
    call(f_0034D5C0, 0x296D64);
    call(f_0034D7D0, 0x296D6C, self);
    return tail(frame, f_0034E530, Num(1.0f), Num(1000.0f), Num(1.4398968f));
}
DECOMP_PORT(00296D28, kDiffNoResult)

// FlatSceneEnd
static void decomp_00296D98(void) {
    Frame frame(0x10);
    call(f_0034FC78, 0x296DA8);
    return tail(frame, f_0033EC78);
}
DECOMP_PORT(00296D98, kDiffNoResult)

// DrawCrossAt
static void decomp_00296DB8(void) {
    Frame frame(0x1B0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r19 = x0 + 20.5f;
    Num r21 = x0 - 19.5f;
    Num r23 = x1 + 19.5f;
    Num r25 = x1 + 20.5f;
    Num r27 = x1 - 19.5f;
    Num r29 = x0 - 20.5f;
    Num r31 = x0 + 19.5f;
    Num r33 = x1 - 20.5f;
    int32_t v34 = call(f_00294D40, 0x296E38);
    call(f_0034F928, 0x296E48, -1, v34);
    call(f_00297298, 0x296E74, frame.sp, -1, r21, r25, Num(2.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296E98, frame.sp + 0x20, -1, r19, r27, Num(2.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296EBC, frame.sp + 0x40, -1, r29, r23, Num(2.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296EE0, frame.sp + 0x60, -1, r31, r33, Num(2.0f), Num(0.0f), Num(0.0f));
    int32_t v91 = i32(0x4137E0);
    u64(frame.sp + 0x80) = u64(0x4137D8);
    i32(frame.sp + 0x88) = v91;
    call(f_0034DB70, 0x296F18, frame.sp, kKeep, frame.sp + 0x80, 6);
    call(f_00297298, 0x296F40, frame.sp + 0x90, -1, r29, r27, Num(2.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296F64, frame.sp + 0xB0, -1, r31, r25, Num(2.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296F88, frame.sp + 0xD0, -1, r21, r33, Num(2.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x296FAC, frame.sp + 0xF0, -1, r19, r23, Num(2.0f), Num(0.0f), Num(0.0f));
    int32_t v147 = i32(0x4137E0);
    u64(frame.sp + 0x110) = u64(0x4137D8);
    i32(frame.sp + 0x118) = v147;
    call(f_0034DB70, 0x296FE4, frame.sp + 0x90, kKeep, frame.sp + 0x110, 6);
    return ret(call(f_0034F888, 0x296FEC));
}
DECOMP_PORT(00296DB8, 0)
