// Flat drawing: boxes, pictures and lines on the screen, all through the state of the menu.
// Memory it takes, bytes: "font name" 64.
// State: 0x3D743C, 0x3D7430, 0x4137E0, 0x4137D8, 0x4A7E14, 0x4A7E04, 0x4A7E00, 0x4A7E10, 0x4A7E08, 0x4A7E0C.
// Called by: paint_shop, widgets, widgets_more, pictures, fonts, town_pages, widgets_scroll, backdrops, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/draw_state.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_0012EF30(void), f_00132548(void), f_002718F8(void), f_00294C28(void);
void f_00294D40(void), f_00294D68(void), f_00294E88(void), f_00296868(void), f_00297298(void), f_002976B8(void), f_00297A00(void);
void f_002988A8(void), f_00298DF8(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void), f_0029C758(void), f_0029CA40(void);
void f_0029DD80(void), f_0029E5B0(void), f_0029E6E0(void), f_002A0CF0(void), f_00331E48(void), f_00337718(void), f_0034DB70(void);
void f_0034F448(void), f_0034F458(void), f_0034F468(void), f_0034F888(void), f_0034F928(void), f_00354D08(void), f_0039BA50(void);
void f_0039C750(void), f_003A3CC8(void), f_003A7068(void), f_003A72D8(void), f_003A778C(void);
}

using namespace decomp_lang;

// MatrixMultiplyFlat
static void decomp_00297030(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    uint64_t v10 = u64(self + 8);
    uint64_t v11 = u64(self + 0x10);
    uint64_t v12 = u64(self + 0x18);
    u64(frame.sp) = u64(self);
    u64(frame.sp + 8) = v10;
    u64(frame.sp + 0x10) = v11;
    u64(frame.sp + 0x18) = v12;
    uint64_t v14 = u64(self + 0x28);
    u64(frame.sp + 0x20) = u64(self + 0x20);
    u64(frame.sp + 0x28) = v14;
    uint64_t v16 = call_wide(f_003A3CC8, 0x2970B4, Num(f32(frame.sp)));
    uint64_t v21 = call_wide(f_003A3CC8, 0x2970C0, Num(f32(frame.sp + 4)));
    uint64_t v26 = call_wide(f_003A3CC8, 0x2970CC, Num(f32(frame.sp + 8)));
    call(f_00331E48, 0x2970E0, 0x4137E8, v16, v21, v26);
    uint64_t v37 = call_wide(f_003A3CC8, 0x2970E8, Num(f32(frame.sp + 0xC)));
    uint64_t v42 = call_wide(f_003A3CC8, 0x2970F4, Num(f32(frame.sp + 0x10)));
    uint64_t v47 = call_wide(f_003A3CC8, 0x297100, Num(f32(frame.sp + 0x14)));
    call(f_00331E48, 0x297114, 0x4137E8, v37, v42, v47);
    uint64_t v58 = call_wide(f_003A3CC8, 0x29711C, Num(f32(frame.sp + 0x18)));
    uint64_t v63 = call_wide(f_003A3CC8, 0x297128, Num(f32(frame.sp + 0x1C)));
    uint64_t v68 = call_wide(f_003A3CC8, 0x297134, Num(f32(frame.sp + 0x20)));
    call(f_00331E48, 0x297148, 0x4137E8, v58, v63, v68);
    uint64_t v81 = call_wide(f_003A3CC8, 0x297158, Num(f32(frame.sp + 0x24)));
    uint64_t v86 = call_wide(f_003A3CC8, 0x297164, Num(f32(frame.sp + 0x28)));
    uint64_t v91 = call_wide(f_003A3CC8, 0x297170, Num(f32(frame.sp + 0x2C)));
    return ret(call(f_00331E48, 0x297184, 0x4137F8, v81, v86, v91));
}
DECOMP_PORT(00297030, 0)

// DrawingFlatUnusedNothing1
static void decomp_002971A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002971A0, 0)

// DrawingFlatStaticInit
static void decomp_002971A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2971BC, 0x4A7E18);
    i32(0x4A7E14) = 0x7F000000;
    i32(0x4A7E04) = 0x7B;
    i32(0x4A7E00) = 0;
    i32(0x4A7E10) = 0;
    i32(0x4A7E08) = 0;
    i32(0x4A7E0C) = 0;
    return ret(0x4A7E00);
}
DECOMP_PORT(002971A8, 0)

// TimeAsText
static void decomp_002971F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = abs(x0);
    int32_t v18 = to_int(r1 * 0.016666668f);
    Num r22 = r1 - to_float(v18) * 60.0f;
    int32_t v24 = to_int(r22);
    Num r28 = (r22 - to_float(v24)) * 10.0f;
    call(f_003A7068, 0x297280, self, 0x413810 /* "%d:%02d.%d" */, v18, v24, to_int(r28), r28);
    return ret(self);
}
DECOMP_PORT(002971F8, 0)

// FlatQuadSet
static void decomp_00297298(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    f32(self + 0x1C) = x4;
    f32(self) = x0;
    f32(self + 4) = x1;
    f32(self + 8) = x2;
    i32(self + 0x10) = b;
    i32(self + 0x14) = (int32_t)0xFF000000u;
    f32(self + 0x18) = x3;
    i32(self + 0xC) = 0;
    return ret((int32_t)0xFF000000u);
}
DECOMP_PORT(00297298, kDiffNoResult)

// DrawTexturedAt
static void decomp_002972C0(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    Num r31 = x0 + x2;
    Num r33 = x1 - x3;
    int32_t v34 = call(f_00294D40, 0x297324);
    call(f_0034F928, 0x297334, self, v34);
    i8(frame.sp + 2) = 0xFF;
    i8(frame.sp + 3) = -1;
    i8(frame.sp) = 0xFF;
    i8(frame.sp + 1) = 0xFF;
    int32_t v46 = call(f_00294D40, 0x297354);
    int32_t v71 = (to_int(f32(v46 + 0x30) * to_float(u8(frame.sp))) << 0x18) | u8(frame.sp + 3) | ((u8(frame.sp + 2) * 0x100) | (u8(frame.sp + 1) << 0x10));
    call(f_00297298, 0x2973BC, frame.sp + 0x10, v71, x0, x1, Num(0.0f), x4, x5);
    call(f_00297298, 0x2973DC, frame.sp + 0x30, v71, r31, x1, Num(0.0f), x6, x5);
    call(f_00297298, 0x2973FC, frame.sp + 0x50, v71, x0, r33, Num(0.0f), x4, x7);
    call(f_00297298, 0x29741C, frame.sp + 0x70, v71, r31, r33, Num(0.0f), x6, x7);
    int32_t v112 = i32(0x4137E0);
    u64(frame.sp + 0x90) = u64(0x4137D8);
    i32(frame.sp + 0x98) = v112;
    call(f_0034DB70, 0x297458, frame.sp + 0x10, kKeep, frame.sp + 0x90, 6);
    return ret(call(f_0034F888, 0x297460));
}
DECOMP_PORT(002972C0, 0)

// ScreenSafeMargins
static void decomp_00297498(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(c) = 0x30;
    i32(d) = 0x30;
    i32(self) = 0x24;
    i32(b) = 0x24;
    int32_t v21 = -58;
    if (call(f_0034F458, 0x2974DC) == 0) {
        v21 = -58;
        if (call(f_0034F468, 0x2974EC) == 0) {
            v21 = 0xF;
            if (call(f_0034F448, 0x29750C) == 0) return ret(v21);
            i32(c) = v21;
            i32(d) = v21;
            i32(self) = 0x18;
            i32(b) = 4;
            return ret(v21);
        }
    }
    i32(c) = v21;
    i32(d) = -53;
    return ret(v21);
}
DECOMP_PORT(00297498, kDiffNoResult)

// BlinkSmooth
static void decomp_00297548(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v13;
    Num r14;
    Num r15;
    Num r24;
    if (self != 1) {
        r15 = call_f(f_0029E6E0, 0x297590);
        v13 = 0x3D0000;
        r14 = f32(0x3D7430);
    } else {
        int32_t v5 = call(f_00337718, 0x297560);
        v13 = 0x3D0000;
        r14 = f32(0x3D7430);
        r15 = to_float(v5) * 0.001f;
    }
    Num r18 = r15 + r14;
    Num r19 = 0.0f;
    if (0.0f < r18) {
        call(f_0039C750, 0x2975C4, r18, Num(2.0f));
        v13 = result();
        r24 = result_f();
        r19 = r24;
    }
    if (1.0f < r19) r19 = 2.0f - r19;
    return ret_f(r19 * 0.5f + 0.5f, v13);
}
DECOMP_PORT(00297548, kDiffFloatRet | kDiffNoResult)

// BlinkOnOff
static void decomp_00297610(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r32;
    Num r14;
    if (self != 1) {
        r14 = call_f(f_0029E6E0, 0x297654);
    } else {
        r14 = to_float(call(f_00337718, 0x29762C)) * 0.001f;
    }
    int32_t v23 = to_int(call_f(f_0039BA50, 0x297660, r14));
    Num r26 = to_float(v23);
    int32_t v27 = v23 & 1;
    if (v27 != 0) {
        r32 = r26 - r14;
    } else {
        r32 = r26 + 1.0f - r14;
    }
    f32(0x3D7430) = r32;
    return ret(v27);
}
DECOMP_PORT(00297610, kDiffNoResult)

// TypewriterCount
static void decomp_002976B8(void) {
    int32_t v17 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r1;
    Num r20;
    Num r5;
    Num r21;
    Num r31;
    r1 = f32(self);
    r5 = f32(b);
    if (r1 < x0 && r5 < x0) {
        v17 = to_int((x0 - max(r5, r1)) / x2) + 1;
        r20 = to_float(v17) * x2;
        r5 += r20;
        r21 = r1 + r20;
    } else {
        if (!(x1 < r1)) {
            f32(self) = r1;
            goto L297790;
        }
        if (!(x1 < r5)) {
            f32(self) = r1;
            goto L297790;
        }
        v17 = to_int((min(r5, r1) - x1) / x2) + 1;
        r31 = to_float(v17) * x2;
        r5 -= r31;
        r21 = r1 - r31;
    }
    f32(self) = r21;
L297790:
    f32(b) = r5;
    return ret(v17);
}
DECOMP_PORT(002976B8, kDiffNoResult)

// EaseInOut
static void decomp_00297798(void) {
    const Num x0 = arg_f(0);
    if (abs(x0) <= 1.1920929e-07f || abs(x0 - 1.0f) <= 1.1920929e-07f) return ret_f(x0, 1);
    Num r15 = -1.0f;
    if (!(x0 < -1.0f)) {
        r15 = 1.0f;
        if (!(1.0f < x0)) {
            Num r20 = x0 * x0;
            if (0.0f < x0) return ret_f(r20 * (x0 * -2.0f) + x0 * (x0 * 3.0f), 0);
            r15 = r20 * (x0 * -2.0f) - x0 * (x0 * 3.0f);
        }
    }
    return ret_f(r15, 0);
}
DECOMP_PORT(00297798, kDiffFloatRet)

// FadeStepDown
static void decomp_002978A0(void) {
    Frame frame(0x30);
    int32_t v11 = result();
    const int32_t self = arg(0);
    Num r16;
    Num r8 = f32(self);
    if (0.0f < r8) {
        call(f_002718F8, 0x2978D4);
        v11 = result();
        r8 = result_f();
        if (0.0f < r8) {
            call(f_002718F8, 0x2978EC);
            v11 = result();
            r16 = result_f();
            r8 = r16 * 4.0f;
            f32(self) = max(0.0f, f32(self) - r8);
        }
    }
    return ret_f(r8, v11);
}
DECOMP_PORT(002978A0, kDiffFloatRet)

// FadeStepUp
static void decomp_00297920(void) {
    Frame frame(0x30);
    int32_t v12 = result();
    const int32_t self = arg(0);
    Num r18;
    Num r9 = f32(self);
    if (r9 < 1.0f) {
        call(f_002718F8, 0x297958);
        v12 = result();
        r9 = result_f();
        if (0.0f < r9) {
            call(f_002718F8, 0x297978);
            v12 = result();
            r18 = result_f();
            r9 = r18 * 4.0f;
            f32(self) = min(1.0f, f32(self) + r9);
        }
    }
    return ret_f(r9, v12);
}
DECOMP_PORT(00297920, kDiffFloatRet)

// UiToScreen
static void decomp_002979A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v2 = draw_state::screen_width();
    f32(self) = to_float(c - ((v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1));
    int32_t v11 = draw_state::screen_height();
    int32_t v16 = ((v11 + (int32_t)((uint32_t)v11 >> 0x1F)) >> 1) - d;
    f32(b) = to_float(v16);
    return ret(v16);
}
DECOMP_PORT(002979A8, 0)

// ColourSwapOrder
static void decomp_00297A00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i8(frame.sp + 1) = (int32_t)((uint32_t)self >> 0x10) & 0xFF;
    i8(frame.sp) = (int32_t)((uint32_t)self >> 0x18);
    i8(frame.sp + 2) = (int32_t)((uint32_t)(self & 0xFF00) >> 8);
    i8(frame.sp + 3) = self;
    int32_t v9 = call(f_00294D40, 0x297A30);
    return ret((to_int(f32(v9 + 0x30) * to_float(u8(frame.sp))) << 0x18) | u8(frame.sp + 3) | ((u8(frame.sp + 2) * 0x100) | (u8(frame.sp + 1) << 0x10)));
}
DECOMP_PORT(00297A00, 0)

// FlatCameraSet
static void decomp_00297A88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x28) = 0.0f;
    f32(frame.sp + 0x2C) = -365.0f;
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0xC) = 0.0f;
    f32(frame.sp + 8) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x24) = 0.0f;
    uint64_t v11 = u64(frame.sp + 8);
    uint64_t v12 = u64(frame.sp + 0x10);
    uint64_t v13 = u64(frame.sp + 0x18);
    u64(self) = u64(frame.sp);
    u64(self + 8) = v11;
    u64(self + 0x10) = v12;
    u64(self + 0x18) = v13;
    uint64_t v15 = u64(frame.sp + 0x28);
    u64(self + 0x20) = u64(frame.sp + 0x20);
    u64(self + 0x28) = v15;
    return ret(self);
}
DECOMP_PORT(00297A88, kDiffNoResult)

// ColourToBytes
static void decomp_00297B40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v1 = (int32_t)((uint32_t)self >> 0x18);
    i8(b) = v1;
    i8(c) = (int32_t)((uint32_t)self >> 0x10);
    i8(d) = (int32_t)((uint32_t)self >> 8);
    i8(e) = self;
    return ret(v1);
}
DECOMP_PORT(00297B40, kDiffNoResult)

// FlatQuadSetTurned
static void decomp_00297B60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    f32(frame.sp) = x0;
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = x2;
    f32(frame.sp + 0x18) = x3;
    f32(frame.sp + 0x1C) = x4;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = b;
    i32(frame.sp + 0x14) = c;
    uint64_t v12 = u64(frame.sp + 8);
    uint64_t v13 = u64(frame.sp + 0x10);
    uint64_t v14 = u64(frame.sp + 0x18);
    u64(self) = u64(frame.sp);
    u64(self + 8) = v12;
    u64(self + 0x10) = v13;
    u64(self + 0x18) = v14;
    return ret(self);
}
DECOMP_PORT(00297B60, kDiffNoResult)

// DrawFilledRect
static void decomp_00297BD0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v87;
    Num r89;
    int32_t v22 = call(f_00294D40, 0x297C10);
    call(f_0034F928, 0x297C20, -1, v22);
    int32_t v32 = call(f_00297A00, 0x297C28, self);
    call(f_00297298, 0x297C4C, frame.sp, v32, x0, x1, x4, Num(0.0f), Num(0.0f));
    call(f_00297298, 0x297C6C, frame.sp + 0x20, v32, x2, x1, x4, Num(0.0f), Num(0.0f));
    call(f_00297298, 0x297C8C, frame.sp + 0x40, v32, x0, x3, x4, Num(0.0f), Num(0.0f));
    call(f_00297298, 0x297CAC, frame.sp + 0x60, v32, x2, x3, x4, Num(0.0f), Num(0.0f));
    int32_t v82 = i32(0x4137E0);
    u64(frame.sp + 0x80) = u64(0x4137D8);
    i32(frame.sp + 0x88) = v82;
    call(f_0034DB70, 0x297CE8, frame.sp, kKeep, frame.sp + 0x80, 6);
    call(f_0034F888, 0x297CF0);
    v87 = result();
    r89 = result_f();
    return ret_f(r89, v87);
}
DECOMP_PORT(00297BD0, kDiffFloatRet)

// ArtDrawSlidingSide
static void decomp_00297D18(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    int32_t v58;
    Num r31 = call_f(f_0029DD80, 0x297D6C, self, b);
    Num r33 = -320.0f;
    Num r38 = -320.0f - x5;
    Num r41 = x5 + 320.0f;
    Num r42 = x0 + x4 * x3;
    Num r44 = r41 - r38;
    f32(frame.sp) = r42;
    f32(frame.sp + 4) = r42 + r31;
    call(f_002976B8, 0x297DB8, frame.sp, frame.sp + 4, r38, r41, r44);
    Num r51 = f32(frame.sp);
    int32_t v53 = 0;
    if (r51 < r38) {
        r33 = r51 + r44;
        v53 = 1;
    }
    Num r54 = f32(frame.sp + 4);
    if (!(r41 < r54)) {
        v58 = self;
        if (v53 == 0) return ret(call(f_0029CA40, 0x297E28, self, b, r51, x1, x2));
    } else {
        r33 = r54 - r44 - r31;
        v58 = self;
    }
    call(f_0029CA40, 0x297E10, v58, b, r33, x1, x2);
    r51 = f32(frame.sp);
    return ret(call(f_0029CA40, 0x297E28, self, b, r51, x1, x2));
}
DECOMP_PORT(00297D18, 0)

// TextDrawSlidingUp
static void decomp_00297E60(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    int32_t v70;
    Num r43 = -240.0f;
    Num r50 = x6 + 240.0f;
    Num r52 = x1 + x5 * x4;
    Num r53 = -240.0f - x6;
    Num r54 = to_float(call(f_0029B2C8, 0x297ED0, b)) * x3;
    f32(frame.sp + 4) = r52;
    Num r56 = r50 - r53;
    f32(frame.sp) = r52 - r54;
    call(f_002976B8, 0x297F28, frame.sp, frame.sp + 4, r53, r50, r56);
    Num r63 = f32(frame.sp);
    int32_t v65 = 0;
    if (r63 < r53) {
        v65 = 1;
        r43 = r63 + r56 + r54;
    }
    Num r67 = f32(frame.sp + 4);
    if (!(r50 < r67)) {
        v70 = self;
        if (v65 == 0) return ret(call(f_0029B0E8, 0x297FC0, self, b, c, d, x0, r67, x3, x2, Num(1.0f)));
    } else {
        r43 = r67 - r56;
        v70 = self;
    }
    call(f_0029B0E8, 0x297F94, v70, b, c, d, x0, r43, x3, x2, Num(1.0f));
    r67 = f32(frame.sp + 4);
    return ret(call(f_0029B0E8, 0x297FC0, self, b, c, d, x0, r67, x3, x2, Num(1.0f)));
}
DECOMP_PORT(00297E60, kDiffNoResult)

// TextDrawSlidingUpLetters
static void decomp_00298000(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    int32_t v71;
    Num r46 = -244.0f;
    Num r47 = call_f(f_0029B2D0, 0x29807C, b, self, Num(1.0f)) * x3;
    Num r53 = x6 + 244.0f;
    Num r54 = x1 + x5 * x4;
    Num r55 = -244.0f - x6;
    f32(frame.sp + 4) = r54;
    Num r58 = r53 - r55;
    f32(frame.sp) = r54 - r47;
    call(f_002976B8, 0x2980CC, frame.sp, frame.sp + 4, r55, r53, r58);
    Num r64 = f32(frame.sp);
    int32_t v66 = 0;
    if (r64 < r55) {
        v66 = 1;
        r46 = r64 + r58 + r47;
    }
    Num r68 = f32(frame.sp + 4);
    if (!(r53 < r68)) {
        v71 = self;
        if (v66 == 0) return ret(call(f_00298DF8, 0x298154, self, b, c, d, x0, r68, x3, x2));
    } else {
        r46 = r68 - r58;
        v71 = self;
    }
    call(f_00298DF8, 0x298130, v71, b, c, d, x0, r46, x3, x2);
    r68 = f32(frame.sp + 4);
    return ret(call(f_00298DF8, 0x298154, self, b, c, d, x0, r68, x3, x2));
}
DECOMP_PORT(00298000, kDiffNoResult)

// TextDrawSlidingSide
static void decomp_00298198(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    int32_t v73;
    Num r48 = -320.0f;
    Num r49 = call_f(f_0029B2D0, 0x29821C, b, self, Num(1.0f)) * x3;
    Num r55 = x6 + 320.0f;
    Num r56 = x0 + x5 * x4;
    Num r57 = -320.0f - x6;
    f32(frame.sp) = r56;
    Num r60 = r55 - r57;
    f32(frame.sp + 4) = r56 + r49;
    call(f_002976B8, 0x298268, frame.sp, frame.sp + 4, r57, r55, r60);
    Num r66 = f32(frame.sp);
    int32_t v68 = 0;
    if (r66 < r57) {
        r48 = r66 + r60;
        v68 = 1;
    }
    Num r69 = f32(frame.sp + 4);
    if (!(r55 < r69)) {
        v73 = self;
        if (v68 == 0) return ret(call(f_0029B0E8, 0x2982F8, self, b, c, d, r66, x1, x3, x2, Num(1.0f)));
    } else {
        r48 = r69 - r60 - r49;
        v73 = self;
    }
    call(f_0029B0E8, 0x2982D0, v73, b, c, d, r48, x1, x3, x2, Num(1.0f));
    r66 = f32(frame.sp);
    return ret(call(f_0029B0E8, 0x2982F8, self, b, c, d, r66, x1, x3, x2, Num(1.0f)));
}
DECOMP_PORT(00298198, kDiffNoResult)

// MenuDrawBegin
static void decomp_00298340(void) {
    Frame frame(0x40);
    call(f_0012EF30, 0x298350, 2);
    call(f_00294E88, 0x298358);
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    int32_t v15 = call(f_00294C28, 0x2983A0, frame.sp, Num(1.0f));
    i32(0x3D7434) = v15;
    call(f_00294D68, 0x2983B0, v15);
    call(f_002988A8, 0x2983B8);
    call(f_00296868, 0x2983C0);
    call(f_0029C758, 0x2983C8);
    call(f_0029E5B0, 0x2983D0);
    return ret(call(f_002A0CF0, 0x2983D8));
}
DECOMP_PORT(00298340, kDiffNoResult)

// FontKeep
static void decomp_002983E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = fonts::kept();
    int32_t v13 = i32(v8 + 0x168);
    i32(v8 + 0x168) = v13 + 1;
    int32_t v18 = v13 * 0xC + v8;
    i32(v18) = self;
    i32(v18 + 8) = 1;
    int32_t v21 = call(f_0012E7D0, 0x298438, 0x40, 0x413820 /* "font name" */);
    i32(v18 + 4) = v21;
    return tail(frame, f_003A778C, v21, b);
}
DECOMP_PORT(002983E8, kDiffNoResult)

// FontFindKept
static void decomp_00298458(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v17;
    int32_t v22;
    int32_t v25;
    int32_t v26;
    int32_t v33;
    int32_t v34;
    int32_t v36;
    int32_t v46;
    int32_t v47;
    int32_t v51;
    int32_t v52;
    int32_t v57;
    i = 0;
    if (i32(fonts::kept() + 0x168) > 0) {
        v17 = 0;
        for (;;) {
            v22 = call(f_003A72D8, 0x2984B4, i32(fonts::kept() + v17 + 4), self);
            v25 = fonts::kept();
            if (v22 == 0) {
                v26 = i;
                goto L2984DC;
            }
            ++i;
            v17 += 0xC;
            if (i >= i32(v25 + 0x168)) break;
        }
    }
    v26 = -1;
L2984DC:
    v33 = v26 * 0xC;
    v34 = fonts::kept() + v33;
    v36 = i32(v34 + 8) - 1;
    i32(v34 + 8) = v36;
    if (v36 <= 0) {
        call(f_00354D08, 0x298508, i32(i32(v34)));
        call(f_00132548, 0x298510, i32(v34));
        v46 = i32(v34 + 4);
        v47 = fonts::kept();
        if (v46 != 0) {
            call(f_0012DC38, 0x298524, v46);
            v47 = fonts::kept();
        }
        v51 = i32(v47 + 0x168);
        v52 = v33 + v47;
        i32(v47 + 0x168) = v51 - 1;
        v57 = v51 * 0xC + v47 - 0xC;
        v36 = i32(v57 + 8);
        u64(v52) = u64(v57);
        i32(v52 + 8) = v36;
    }
    return ret(v36);
}
DECOMP_PORT(00298458, 0)
