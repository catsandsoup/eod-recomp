// Going from one place of the town to another.
// Files: donfont.gtx, tunick.lyt, teleport.lyt, tel_drive.lyt.
// Names it looks up (settings, widgets, parts): bolt_slider, red_bar, name, left, right, home, malt, next_eve, junkyard, paintshop, gate1, gate2,
// petes, tablist, drive.
// State: 0x4DDEC0, 0x4DDEC8, 0x4DDEB8, 0x4DDE98, 0x4DDEA0, 0x4DDE90, 0x4DDEE0, 0x4DDE94, 0x4DDE88, 0x4DDE9C.
// Called by: menu_video, race_loop, town.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0011C278(void), f_0012DC30(void), f_0012DC38(void), f_0012E6C0(void), f_0012E6D0(void);
void f_0012E6E0(void), f_0012ED48(void), f_0016F488(void), f_0020F168(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_002715E0(void), f_002718F8(void), f_00275420(void), f_002754E8(void), f_0027F8D8(void), f_0027F8E8(void), f_0028D570(void);
void f_0028D6E8(void), f_002979A8(void), f_00298900(void), f_00298B00(void), f_0029AD68(void), f_002BA1C0(void), f_002BA388(void);
void f_002BBD08(void), f_002BBD38(void), f_002BBD58(void), f_002BBD90(void), f_002BBD98(void), f_002E0578(void), f_002E27F8(void);
void f_002E6508(void), f_002E66B8(void), f_002E66D8(void), f_002E66F8(void), f_002E6708(void), f_00337718(void), f_00368680(void);
void f_00369840(void), f_00384478(void), f_00385F80(void), f_00386560(void), f_00386810(void), f_003868D0(void), f_00386C50(void);
void f_00386D98(void), f_00386DE8(void), f_00387080(void), f_00387398(void), f_00387788(void), f_00387F38(void), f_00393FD0(void);
void f_00394290(void), f_0039B570(void), f_003A5FD0(void), f_003A778C(void);
}

using namespace decomp_lang;

// DriverNameScreen
static void decomp_00385F80(void) {
    Frame frame(0x220);
    call(f_002E6508, 0x385FA0);
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0x4183F0;
    call(f_002BA1C0, 0x385FC4, frame.sp + 0x38, Num(0.05f));
    i32(frame.sp + 0x14) = 0x42F198;
    i32(frame.sp + 0x80) = 0x42F260;
    i32(frame.sp + 0x7C) = 0;
    i32(frame.sp + 0x9C) = 0x42F1F8;
    i32(frame.sp + 0x24) = 2;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x84) = frame.sp;
    i32(frame.sp + 0x98) = 0;
    call(f_002E66F8, 0x386018);
    i32(frame.sp + 0xA0) = 0;
    i32(frame.sp + 0xA4) = call(f_00298900, 0x386028, 0x42F148 /* "donfont.gtx" */);
    i32(frame.sp + 0xA8) = 1;
    i32(frame.sp + 0xAC) = 1;
    int32_t v37 = call(f_00337718, 0x38603C);
    i32(frame.sp + 0xB0) = v37 - 0xFA;
    i32(frame.sp + 0xB4) = v37 - 0xFA;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0xC4) = 6;
    i32(frame.sp + 0xCC) = -2;
    i32(frame.sp + 0xD0) = 0xD;
    i32(frame.sp + 0xC8) = 0;
    i32(frame.sp + 0xD8) = 5;
    i32(frame.sp + 0xE4) = 0;
    i32(frame.sp + 0xDC) = frame.sp;
    i32(frame.sp + 0xE0) = 0;
    i32(frame.sp + 0xF0) = frame.sp + 0x6C;
    i32(frame.sp + 0xEC) = 5;
    i32(frame.sp + 0xF8) = 0;
    i32(frame.sp + 0xF4) = 0;
    i32(frame.sp + 0x100) = 5;
    i32(frame.sp + 0x104) = frame.sp + 0x88;
    i32(frame.sp + 0x10C) = 0;
    i32(frame.sp + 0x108) = 0;
    i32(frame.sp + 0xC0) = 0x42EFC0;
    i32(frame.sp + 0x118) = frame.sp + 0xA8;
    i32(frame.sp + 0x114) = 2;
    i32(frame.sp + 0x120) = 0;
    i32(frame.sp + 0x11C) = 0;
    i32(frame.sp + 0xD4) = 0x42F158 /* "bolt_slider" */;
    i32(frame.sp + 0xE8) = 0x42F168 /* "red_bar" */;
    i32(frame.sp + 0xFC) = 0x42F170 /* "name" */;
    i32(frame.sp + 0x110) = 0x42F178 /* "left" */;
    i32(frame.sp + 0x128) = 2;
    i32(frame.sp + 0x124) = 0x42F180 /* "right" */;
    i32(frame.sp + 0x12C) = frame.sp + 0xAC;
    i32(frame.sp + 0x134) = 0;
    i32(frame.sp + 0x130) = 0;
    uint64_t v71 = u64(0x4DDE98);
    int32_t v72 = i32(0x4DDEA0);
    u64(frame.sp + 0x138) = u64(0x4DDE90);
    u64(frame.sp + 0x140) = v71;
    i32(frame.sp + 0x148) = v72;
    call(f_003A5FD0, 0x386168, frame.sp + 0x170, 0, 0x14);
    i32(frame.sp + 0x174) = frame.sp + 0xC0;
    i32(frame.sp + 0x170) = 0x42F188 /* "tunick.lyt" */;
    u64(frame.sp + 0x150) = u64(frame.sp + 0x170);
    u64(frame.sp + 0x158) = u64(frame.sp + 0x178);
    i32(frame.sp + 0x160) = i32(frame.sp + 0x180);
    call(f_00270C10, 0x3861B4, frame.sp + 0x150, -999, -999, 3);
    int32_t v92 = call(f_002E66D8, 0x3861C4, i32(frame.sp + 0xA0));
    call(f_003A778C, 0x3861D0, frame.sp + 0x1B4, v92);
    call(f_003A778C, 0x3861DC, frame.sp + 0x194, frame.sp + 0x1B4);
    int32_t v106 = call(f_002E66B8, 0x3861E4, i32(frame.sp + 0xA0));
    i32(frame.sp + 0x190) = v106;
    call(f_0012ED48, 0x3861F4, v106 + 2, 0);
    call(f_002E0578, 0x3861FC, frame.sp + 0x190);
    call(f_002E6708, 0x386204);
    return ret(call(f_00386560, 0x386210, frame.sp, 2));
}
DECOMP_PORT(00385F80, kDiffNoResult)

// TownPlacesStaticInit
static void decomp_00386230(void) {
    Frame frame(0x10);
    call(f_00119290, 0x386244, 0x4DDEA8);
    i32(0x4DDE94) = 0x7B;
    i32(0x4DDE88) = 0x7F000000;
    i32(0x4DDE90) = 0;
    i32(0x4DDEA0) = 0;
    i32(0x4DDE98) = 0;
    i32(0x4DDE9C) = 0;
    return ret(0x4DDE90);
}
DECOMP_PORT(00386230, 0)

// CareerAskDriverName
static void decomp_00386280(void) {
    Frame frame(0x10);
    call(f_00385F80, 0x386290);
    return ret(1);
}
DECOMP_PORT(00386280, kDiffNoResult)

// SlidingDriverNameUpdate
static void decomp_003862A0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v19;
    int32_t v85;
    int32_t v8 = i32(self + 0x20);
    if (v8 == i32(self + 0x24)) {
        v19 = i32(self + 0x4C);
    } else {
        if (v8 != 0) {
            call(f_00271420, 0x3862E8, i32(self + 0x1C));
            v14 = i32(self + 0x20);
        } else {
            call(f_00271490, 0x3862D8, i32(self + 0x1C));
            v14 = i32(self + 0x20);
        }
        i32(self + 0x24) = v14;
        v19 = i32(self + 0x4C);
    }
    if (v19 != 0) {
        int32_t v21 = i32(self + 0x44);
        int32_t v22 = i32(self + 0x48);
        i32(self + 0x30) = v21;
        i32(self + 0x28) = v21;
        i32(self + 0x34) = v22;
        i32(self + 0x2C) = v22;
        call(f_002715E0, 0x38632C, i32(self + 0x1C), v21 - page::left(self), v22 - page::top(self));
        call(f_002BBD98, 0x386334, self + 0x38);
        i32(self + 0x4C) = 0;
    }
    if (i32(self + 0x58) != 0) {
        i32(self + 0x28) = page::left(self);
        i32(self + 0x2C) = page::top(self);
        i32(self + 0x30) = i32(self + 0x50);
        i32(self + 0x34) = i32(self + 0x54);
        call(f_002BBD90, 0x386368, self + 0x38);
        i32(self + 0x58) = 0;
    }
    call(f_002BBD58, 0x386374, self + 0x38);
    Num r51 = call_f(f_002BBD38, 0x38637C, self + 0x38);
    Num r53 = to_float(i32(self + 0x28));
    Num r59 = to_float(i32(self + 0x2C));
    call(f_002715E0, 0x3863DC, i32(self + 0x1C), to_int(r53 + (to_float(i32(self + 0x30)) - r53) * r51) - page::left(self), to_int(r59 + (to_float(i32(self + 0x34)) - r59) * r51) - page::top(self));
    if (i32(self + 0x40) == 0) {
        v85 = self + 0x88;
    } else {
        if (call(f_002BBD08, 0x3863F0, self + 0x38) != 0) {
            i32(self + 0x40) = 0;
            i32(self + 0x20) = 1;
        }
        v85 = self + 0x88;
    }
    int32_t v86 = i32(self + 0x5C);
    int32_t v87 = i32(v85 + 0x18);
    if (v87 != v86) {
        int32_t v89 = call(f_002E66F8, 0x38641C);
        Num r93 = f32(v85 + 0x18);
        int32_t v97 = i32(self + 0x60);
        v86 = i32(self + 0x64) - v97;
        i32(self + 0x5C) = v87;
        i32(self + 0x58) = 1;
        i32(self + 0x54) = i32(self + 0x68);
        i32(self + 0x40) = 0;
        f32(self + 0x50) = bits(to_int(to_float(v97) + to_float(v86) * (to_float(bits_of(r93)) / to_float(v89 - 1))));
    }
    return ret(v86);
}
DECOMP_PORT(003862A0, 0)

// SlidingDriverNameOpen
static void decomp_003864A0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(self + 0x18) = 1;
    int32_t v10 = call(f_0028D570, 0x3864C8, self);
    int32_t v13 = page::left(self);
    i32(self + 0x1C) = v10;
    i32(self + 0x64) = v13 + page::width(self);
    i32(self + 0x68) = page::top(self);
    i32(self + 0x60) = v13;
    int32_t v17 = call(f_002E66F8, 0x3864EC);
    int32_t v25 = i32(self + 0x60);
    int32_t v31 = i32(self + 0x64) - v25;
    i32(self + 0x4C) = 1;
    i32(self + 0x48) = i32(self + 0x68);
    Num r39 = bits(to_int(to_float(v25) + to_float(v31) * (to_float(i32(self + 0xA0)) / to_float(v17 - 1))));
    f32(self + 0x44) = r39;
    return ret_f(r39, v31);
}
DECOMP_PORT(003864A0, kDiffFloatRet)

// SlidingDriverNameDestroy
static void decomp_00386560(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42F198;
    call(f_00386810, 0x386590, self + 0x88, 2);
    call(f_003868D0, 0x38659C, self + 0x6C, 2);
    return tail(frame, f_002BA388, self, b);
}
DECOMP_PORT(00386560, 0)

// DriverNamePageNext
static void decomp_003865B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E66F8, 0x3865CC);
    int32_t v9 = i32(self + 0x18);
    int32_t v14 = v6 - 1 >= v9 + 1 ? v9 + 1 : v6 - 1;
    i32(self + 0x18) = v14;
    return ret(v14);
}
DECOMP_PORT(003865B8, 0)

// DriverNamePagePrevious
static void decomp_003865F8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x18);
    int32_t v5 = -1 >= v1 - 1 ? 0 : v1 - 1;
    i32(self + 0x18) = v5;
    return ret(v5);
}
DECOMP_PORT(003865F8, 0)

// DriverNamePageName
static void decomp_00386618(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002E66D8, 0x386628, i32(self + 0x18)));
}
DECOMP_PORT(00386618, 0)

// DriverNamePageDraw
static void decomp_00386638(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    call(f_002979A8, 0x38666C, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    Num r18 = f32(self + 8);
    Num r20 = f32(self + 0xC);
    int32_t v25 = call_at(i32(page::kind(self) + 0x5C), 0x38668C, self);
    Num r33 = to_float(bits_of(r20)) * 0.5f;
    Num r35 = to_float(bits_of(r18)) * 0.5f;
    call(f_0029AD68, 0x3866D4, v25, i32(self + 0x1C), (int32_t)0xFF000000u, 0x14, Num(f32(frame.sp) + r35 + 2.0f), Num(f32(frame.sp + 4) - r33 - 2.0f), Num(0.0f));
    int32_t v52 = call_at(i32(page::kind(self) + 0x5C), 0x3866E4, self);
    return ret(call(f_0029AD68, 0x386710, v52, i32(self + 0x1C), -1, 0x14, Num(f32(frame.sp) + r35), Num(f32(frame.sp + 4) - r33), Num(0.0f)));
}
DECOMP_PORT(00386638, 0)

// DriverNamePageUpdate
static void decomp_00386730(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_00337718, 0x386744);
    v6 = result();
    r8 = result_f();
    i32(self + 0x20) = 0xF9 >= v6 - i32(self + 0x28) ? 2 : 1;
    i32(self + 0x24) = 0xF9 < v6 - i32(self + 0x2C) ? 1 : 2;
    return ret_f(r8, 1);
}
DECOMP_PORT(00386730, kDiffFloatRet)

// DriverNamePageKeyDown
static void decomp_00386790(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v3 = b & 0xFFFF;
    if (v3 == 0x125) {
        call_at(i32(page::kind(self) + 0x60), 0x3867D0, self, v3);
        i32(self + 0x28) = call(f_00337718, 0x3867D8);
    } else {
        v11 = 0;
        if (v3 != 0x127) return ret(v11);
        call_at(i32(page::kind(self) + 0x64), 0x3867F0, self, v3);
        i32(self + 0x2C) = call(f_00337718, 0x3867F8);
    }
    v11 = 1;
    return ret(v11);
}
DECOMP_PORT(00386790, 0)

// DriverNamePageDestroy
static void decomp_00386810(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42F1F8;
    call(f_00298B00, 0x38683C, i32(self + 0x1C));
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(00386810, 0)

// RedBarDraw
static void decomp_00386858(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_002979A8, 0x386884, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    Num r15 = f32(self + 8);
    Num r17 = f32(self + 0xC);
    Num r22 = call_f(f_00386C50, 0x38689C, i32(self + 0x18));
    return ret(call(f_0011C278, 0x3868B8, (int32_t)0xFF640101u, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(to_float(bits_of(r15)) * r22), Num(to_float(bits_of(r17)))));
}
DECOMP_PORT(00386858, 0)

// RedBarDestroy
static void decomp_003868D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42F260;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(003868D0, 0)

// MotionTimerIsDone3
static void decomp_003868E8(void) {
    const int32_t self = arg(0);
    int32_t v5 = 1;
    if (!(1.0f <= f32(self + 4))) v5 = 0;
    return ret_f(1.0f, v5);
}
DECOMP_PORT(003868E8, kDiffFloatRet)

// MotionTimerSquare3
static void decomp_00386918(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    Num r4 = min(1.0f, f32(self + 4));
    return ret_f(r4 * r4);
}
DECOMP_PORT(00386918, kDiffFloatRet)

// MotionTimerStep3
static void decomp_00386938(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_002718F8, 0x38694C);
    v6 = result();
    r8 = result_f();
    Num r11 = r8 * f32(self);
    f32(self + 4) = f32(self + 4) + r11;
    return ret_f(r11, v6);
}
DECOMP_PORT(00386938, kDiffFloatRet)

// MotionTimerRestart3
static void decomp_00386970(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(00386970, 0)

// MotionTimerFinish3
static void decomp_00386978(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    f32(self + 4) = 1.1f;
    return ret_f(1.1f);
}
DECOMP_PORT(00386978, kDiffFloatRet)

// MotionTimerInit3
static void decomp_00386990(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    f32(self + 4) = 1.0f;
    f32(self) = 1.0f / x0;
    return ret_f(1.0f, self);
}
DECOMP_PORT(00386990, kDiffFloatRet)

// GroupVisiblePageStep3
static void decomp_003869B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v18;
    int32_t v7 = i32(self + 0x20);
    if (v7 == i32(self + 0x24)) {
        v18 = i32(self + 0x4C);
    } else {
        if (v7 != 0) {
            call(f_00271420, 0x3869F4, i32(self + 0x1C));
            v13 = i32(self + 0x20);
        } else {
            call(f_00271490, 0x3869E4, i32(self + 0x1C));
            v13 = i32(self + 0x20);
        }
        i32(self + 0x24) = v13;
        v18 = i32(self + 0x4C);
    }
    if (v18 != 0) {
        int32_t v20 = i32(self + 0x44);
        int32_t v21 = i32(self + 0x48);
        i32(self + 0x30) = v20;
        i32(self + 0x28) = v20;
        i32(self + 0x34) = v21;
        i32(self + 0x2C) = v21;
        call(f_002715E0, 0x386A38, i32(self + 0x1C), v20 - i32(self), v21 - i32(self + 4));
        call(f_002BBD98, 0x386A40, self + 0x38);
        i32(self + 0x4C) = 0;
    }
    if (i32(self + 0x58) != 0) {
        i32(self + 0x28) = i32(self);
        i32(self + 0x2C) = i32(self + 4);
        i32(self + 0x30) = i32(self + 0x50);
        i32(self + 0x34) = i32(self + 0x54);
        call(f_002BBD90, 0x386A74, self + 0x38);
        i32(self + 0x58) = 0;
    }
    call(f_002BBD58, 0x386A80, self + 0x38);
    Num r50 = call_f(f_002BBD38, 0x386A88, self + 0x38);
    Num r52 = to_float(i32(self + 0x28));
    Num r58 = to_float(i32(self + 0x2C));
    call(f_002715E0, 0x386AE8, i32(self + 0x1C), to_int(r52 + (to_float(i32(self + 0x30)) - r52) * r50) - i32(self), to_int(r58 + (to_float(i32(self + 0x34)) - r58) * r50) - i32(self + 4));
    int32_t v77 = i32(self + 0x40);
    if (v77 != 0) {
        v77 = 1;
        if (call(f_002BBD08, 0x386AFC, self + 0x38) != 0) {
            i32(self + 0x40) = 0;
            i32(self + 0x20) = v77;
        }
    }
    return ret(v77);
}
DECOMP_PORT(003869B0, 0)

// GroupVisiblePageOff3
static void decomp_00386B20(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x18) = 0;
    return;
}
DECOMP_PORT(00386B20, 0)

// GroupVisiblePageOn3
static void decomp_00386B28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x18) = 1;
    int32_t v7 = call(f_0028D570, 0x386B44, self);
    i32(self + 0x1C) = v7;
    return ret(v7);
}
DECOMP_PORT(00386B28, 0)

// SlidingGroupDestroy3
static void decomp_00386B58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4183F0;
    sliding_group::was_hidden(self) = 1;
    sliding_group::is_open(self) = 0;
    sliding_group::has_jump(self) = 0;
    sliding_group::has_next(self) = 0;
    sliding_group::is_hidden(self) = 0;
    sliding_group::is_moving(self) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(00386B58, 0)

// TownPlacesUnusedZero1
static void decomp_00386B88(void) {
    return ret(0);
}
DECOMP_PORT(00386B88, 0)

// TownPlacesUnusedZero2
static void decomp_00386B90(void) {
    return ret(0);
}
DECOMP_PORT(00386B90, 0)

// TownPlacesUnusedZero3
static void decomp_00386B98(void) {
    return ret(0);
}
DECOMP_PORT(00386B98, 0)

// TownPlacesUnusedNothing1
static void decomp_00386BA0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BA0, 0)

// TownPlacesUnusedNothing2
static void decomp_00386BA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BA8, 0)

// TownPlacesUnusedNothing3
static void decomp_00386BB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BB0, 0)

// TownPlacesUnusedNothing4
static void decomp_00386BB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BB8, 0)

// TownPlacesUnusedNothing5
static void decomp_00386BC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BC0, 0)

// TownPlacesUnusedNothing6
static void decomp_00386BC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BC8, 0)

// TownPlacesUnusedNothing7
static void decomp_00386BD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BD0, 0)

// TownPlacesUnusedNothing8
static void decomp_00386BD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BD8, 0)

// TownPlacesUnusedNothing9
static void decomp_00386BE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BE0, 0)

// TownPlacesUnusedNothing10
static void decomp_00386BE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BE8, 0)

// TownPlacesUnusedNothing11
static void decomp_00386BF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BF0, 0)

// TownPlacesUnusedNothing12
static void decomp_00386BF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386BF8, 0)

// TownPlacesUnusedNothing13
static void decomp_00386C00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386C00, 0)

// TownPlacesUnusedRedraw1
static void decomp_00386C08(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00386C08, 0)

// TownPlacesUnusedNothing14
static void decomp_00386C10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386C10, 0)

// TownPlacesUnusedNothing15
static void decomp_00386C18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386C18, 0)

// TownPlacesUnusedNothing16
static void decomp_00386C20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00386C20, 0)

// PageDestroy29
static void decomp_00386C28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00386C28, 0)

// RedBarFraction
static void decomp_00386C50(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E66F8, 0x386C64);
    return ret_f(to_float(i32(self + 0xA0)) / to_float(v6 - 1), v6 - 1);
}
DECOMP_PORT(00386C50, kDiffFloatRet | kDiffNoResult)

// CareerJumpTo
static void decomp_00386C90(void) {
    Frame frame(0x50);
    int32_t v4;
    int32_t v24;
    int32_t v33;
    v4 = 0;
    call(f_00386D98, 0x386CB0);
    call(f_0027F8D8, 0x386CBC, 0x386D88);
    call(f_0027F8E8, 0x386CC8, 0x20EEC0);
    v24 = 8;
    if (call(f_0012E6C0, 0x386CD0) == 0) {
        v4 = 1;
        call(f_0012E6D0, 0x386CE0);
        v24 = 8;
    }
    for (;;) {
        if (v24 != 8) {
            v33 = v24 - 8;
            if (v24 != 9) goto L386D20;
            v24 = call(f_00387080, 0x386D18);
        } else {
            v24 = call(f_00386DE8, 0x386D00);
        }
        v33 = v24 - 8;
L386D20:
        if ((uint32_t)v33 >= (uint32_t)2) {
            if (v4 != 0) call(f_0012E6E0, 0x386D3C);
            call(f_00386D98, 0x386D44);
            call(f_00369840, 0x386D4C);
            if (v24 == 0xA) return ret(0xA);
            return tail(frame, f_00384478);
        }
    }
}
DECOMP_PORT(00386C90, kDiffNoResult)

// TeleportDrawBehind
static void decomp_00386D88(void) {
    return tail(f_0020F168, kKeep, 0);
}
DECOMP_PORT(00386D88, 0)

// TeleportHooksOff
static void decomp_00386D98(void) {
    Frame frame(0x10);
    call(f_0027F8D8, 0x386DA8, 0);
    return tail(frame, f_0027F8E8, 0);
}
DECOMP_PORT(00386D98, kDiffNoResult)

// TeleportShowRows
static void decomp_00386DB8(void) {
    Frame frame(0x10);
    if (call(f_002E27F8, 0x386DC8, 0) == 0) return tail(frame, f_00271420, 1);
    return tail(frame, f_00271490, 1);
}
DECOMP_PORT(00386DB8, 0)

// TeleportScreen
static void decomp_00386DE8(void) {
    Frame frame(0x1D0);
    call(f_00275420, 0x386E10, frame.sp, 0x3E6600, 2, 0);
    i32(frame.sp + 0x54) = 8;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = 0x386DB8;
    i32(frame.sp + 0x74) = 0x125;
    i32(frame.sp + 0x68) = 6;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x70) = 9;
    i32(frame.sp + 0x88) = 0x127;
    i32(frame.sp + 0x84) = 9;
    i32(frame.sp + 0x7C) = 6;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x98) = 0;
    i32(frame.sp + 0x78) = 0x42F380;
    i32(frame.sp + 0xAC) = 1;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0x8C) = 0x42F3A0 /* "home" */;
    i32(frame.sp + 0xC0) = 2;
    i32(frame.sp + 0xB8) = 0;
    i32(frame.sp + 0xBC) = 0;
    i32(frame.sp + 0xC4) = 0;
    i32(frame.sp + 0xA0) = 0x42F3A8 /* "malt" */;
    i32(frame.sp + 0xB4) = 0x42F3B0 /* "next_eve" */;
    i32(frame.sp + 0xC8) = 0x42F3C0 /* "junkyard" */;
    i32(frame.sp + 0xCC) = 0;
    i32(frame.sp + 0xD0) = 0;
    i32(frame.sp + 0x50) = 0x42F380;
    i32(frame.sp + 0x64) = 0x42F380;
    i32(frame.sp + 0xD4) = 3;
    i32(frame.sp + 0xD8) = 0;
    i32(frame.sp + 0xDC) = 0x42F3D0 /* "paintshop" */;
    i32(frame.sp + 0xE8) = 4;
    i32(frame.sp + 0xEC) = 0;
    i32(frame.sp + 0xE0) = 0;
    i32(frame.sp + 0xE4) = 0;
    i32(frame.sp + 0xF0) = 0x42F3E0 /* "gate1" */;
    i32(frame.sp + 0xFC) = 5;
    i32(frame.sp + 0x100) = 0;
    i32(frame.sp + 0xF4) = 0;
    i32(frame.sp + 0xF8) = 0;
    i32(frame.sp + 0x104) = 0x42F3E8 /* "gate2" */;
    i32(frame.sp + 0x110) = 6;
    i32(frame.sp + 0x114) = 0;
    i32(frame.sp + 0x108) = 0;
    i32(frame.sp + 0x10C) = 0;
    i32(frame.sp + 0x118) = 0x42F3F0 /* "petes" */;
    i32(frame.sp + 0x124) = 7;
    i32(frame.sp + 0x128) = 0;
    i32(frame.sp + 0x11C) = 0;
    i32(frame.sp + 0x120) = 0;
    i32(frame.sp + 0x12C) = 0x42F3F8 /* "tablist" */;
    i32(frame.sp + 0x130) = 0xF;
    i32(frame.sp + 0x13C) = 0;
    i32(frame.sp + 0x134) = frame.sp;
    i32(frame.sp + 0x138) = 0;
    uint64_t v64 = u64(0x4DDEC0);
    int32_t v65 = i32(0x4DDEC8);
    u64(frame.sp + 0x140) = u64(0x4DDEB8);
    u64(frame.sp + 0x148) = v64;
    i32(frame.sp + 0x150) = v65;
    call(f_003A5FD0, 0x386FF8, frame.sp + 0x180, 0, 0x14);
    i32(frame.sp + 0x184) = frame.sp + 0x50;
    i32(frame.sp + 0x180) = 0x42F400 /* "teleport.lyt" */;
    u64(frame.sp + 0x160) = u64(frame.sp + 0x180);
    u64(frame.sp + 0x168) = u64(frame.sp + 0x188);
    i32(frame.sp + 0x170) = i32(frame.sp + 0x190);
    int32_t v79 = call(f_00270C10, 0x387044, frame.sp + 0x160, -999, -999, 3);
    int32_t v84 = frame.sp;
    if ((uint32_t)v79 < (uint32_t)8) {
        call(f_0016F488, 0x38705C, v79);
        v84 = frame.sp;
    }
    call(f_002754E8, 0x387068, v84, 2);
    return ret(v79);
}
DECOMP_PORT(00386DE8, 0)

// TeleportDriveScreen
static void decomp_00387080(void) {
    Frame frame(0x120);
    call(f_00275420, 0x3870A4, frame.sp, 0x3E6600, 2, 1);
    i32(frame.sp + 0x60) = 0x125;
    i32(frame.sp + 0x54) = 6;
    i32(frame.sp + 0x5C) = 8;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x74) = 0x127;
    i32(frame.sp + 0x68) = 6;
    i32(frame.sp + 0x70) = 8;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x84) = 0xA;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x7C) = 0;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x64) = 0x42F380;
    i32(frame.sp + 0x78) = 0x42F410 /* "drive" */;
    i32(frame.sp + 0x90) = 0xF;
    i32(frame.sp + 0x8C) = 0x42F3F8 /* "tablist" */;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x50) = 0x42F380;
    i32(frame.sp + 0x94) = frame.sp;
    i32(frame.sp + 0x98) = 0;
    uint64_t v33 = u64(0x4DDEC0);
    int32_t v34 = i32(0x4DDEC8);
    u64(frame.sp + 0xA0) = u64(0x4DDEB8);
    u64(frame.sp + 0xA8) = v33;
    i32(frame.sp + 0xB0) = v34;
    call(f_003A5FD0, 0x387174, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE4) = frame.sp + 0x50;
    i32(frame.sp + 0xE0) = 0x42F418 /* "tel_drive.lyt" */;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    int32_t v48 = call(f_00270C10, 0x3871C0, frame.sp + 0xC0, -999, -999, 3);
    call(f_002754E8, 0x3871D0, frame.sp, 2);
    return ret(v48);
}
DECOMP_PORT(00387080, 0)

// TownPlacesStaticInit2
static void decomp_003871E8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x3871FC, 0x4DDED0);
    i32(0x4DDEBC) = 0x7B;
    i32(0x4DDEB0) = 0x7F000000;
    i32(0x4DDEB8) = 0;
    i32(0x4DDEC8) = 0;
    i32(0x4DDEC0) = 0;
    i32(0x4DDEC4) = 0;
    return ret(0x4DDEB8);
}
DECOMP_PORT(003871E8, 0)

// MovieWaitSync
static void decomp_00387238(void) {
    Frame frame(0x10);
    call(f_0039B570, 0x387248);
    return tail(frame, f_00393FD0);
}
DECOMP_PORT(00387238, kDiffNoResult)

// MovieRewindJump
static void decomp_00387258(void) {
    const int32_t self = arg(0);
    return tail(f_00387788, self);
}
DECOMP_PORT(00387258, 0)

// MovieFillIfOpen
static void decomp_00387260(void) {
    if (i32(i32(0x4DDEE0) + 0x100) != 0) return ret(0x4E0000);
    return tail(f_00387F38, 0);
}
DECOMP_PORT(00387260, 0)

// MovieClose
static void decomp_00387288(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v33;
    int32_t v37;
    int32_t v41;
    int32_t v45;
    int32_t i = 0;
    int32_t v16 = i32(self + 0xFC) == 0 ? 1 : 2;
    call(f_00394290, 0x3872C8);
    if (v16 == 0) {
        v29 = i32(self + 0x94);
    } else {
        int32_t v21 = i * 4;
        for (;;) {
            int32_t v23 = i32(self + v21 + 0x8C);
            ++i;
            if (v23 != 0) call(f_0012DC38, 0x3872F0, v23);
            v21 = i * 4;
            if (i >= v16) {
                v29 = i32(self + 0x94);
                break;
            }
        }
    }
    if (v29 == 0) {
        v33 = i32(self + 0x98);
    } else {
        call(f_0012DC38, 0x387310, v29);
        v33 = i32(self + 0x98);
    }
    if (v33 == 0) {
        v37 = i32(self + 0xB0);
    } else {
        call(f_0012DC38, 0x387324, v33);
        v37 = i32(self + 0xB0);
    }
    if (v37 == 0) {
        v41 = i32(self + 0x9C);
    } else {
        call(f_0012DC38, 0x387338, v37);
        v41 = i32(self + 0x9C);
    }
    if (v41 == 0) {
        v45 = i32(self + 0x48);
    } else {
        call(f_0012DC38, 0x38734C, v41);
        v45 = i32(self + 0x48);
    }
    if (v45 != 0) call(f_0012DC38, 0x387360, v45);
    call(f_00387398, 0x387368);
    int32_t v53 = call(f_0012DC30, 0x387370, self);
    i32(0x4DDEE0) = 0;
    return ret(v53);
}
DECOMP_PORT(00387288, kDiffNoResult)

// MovieFileClose
static void decomp_00387398(void) {
    return tail(f_00368680);
}
DECOMP_PORT(00387398, kDiffNoResult)
