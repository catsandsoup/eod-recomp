// The title page and the choice of a league.
// Files: start.lyt, alt_start.lyt, leagues.lyt.
// Names it looks up (settings, widgets, parts): button, cpy, fader, Points, buttons, circle_list, dirt, modified, truck, cup, points, label, player.
// Memory it takes, bytes: "button_list" 28.
// State: 0x3D7C08, 0x4A8340, 0x4A8348, 0x4A8338, 0x4A8358, 0x3D7BB8, 0x3D7BBC, 0x3D7BC0, 0x4A8370, 0x4A8378.
// Called by: menu_main, menu_players, loading_screen.
// Native code around it: session_start.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_00119428(void), f_00119488(void), f_0012DC30(void), f_0012E870(void), f_00270C10(void);
void f_00271420(void), f_00271490(void), f_00273790(void), f_00273890(void), f_00273988(void), f_00274E80(void), f_00274F20(void);
void f_00274FC8(void), f_002750A0(void), f_0028D640(void), f_0028D6E8(void), f_00294D40(void), f_00297298(void), f_002979A8(void);
void f_002A1BB8(void), f_002B5D98(void), f_002B62C8(void), f_002B75B0(void), f_002BEFE8(void), f_002BF380(void), f_002BFAB8(void);
void f_002BFB78(void), f_00337718(void), f_0034DB70(void), f_0034F888(void), f_0034F928(void), f_003A5FD0(void), f_003A7068(void);
void f_003A778C(void);
}

using namespace decomp_lang;

// TitleScreenUpdate
static void decomp_002BEC08(void) {
    Frame frame(0x170);
    int32_t v77;
    i32(frame.sp + 0x28) = 0x2BF090;
    i32(frame.sp + 0x24) = 8;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x38) = 6;
    i32(frame.sp + 0x44) = 0xD;
    i32(frame.sp + 0x3C) = 0x2BEFF0;
    i32(frame.sp + 0x40) = -2;
    i32(frame.sp + 0x58) = 0x113;
    i32(frame.sp + 0x4C) = 6;
    i32(frame.sp + 0x50) = 0x2BEFF0;
    i32(frame.sp + 0x54) = -2;
    i32(frame.sp + 0x64) = 0x419158 /* "press the START button" */;
    i32(frame.sp + 0x68) = 4;
    i32(frame.sp + 0x60) = 3;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x74) = 3;
    i32(frame.sp + 0x78) = 0x419150;
    i32(frame.sp + 0x7C) = 4;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x88) = 5;
    i32(frame.sp + 0x8C) = frame.sp;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x14) = 0x414148;
    i32(frame.sp + 0x18) = 1;
    i32(frame.sp + 0x5C) = 0x419170 /* "button" */;
    i32(frame.sp + 0x70) = 0x419178 /* "cpy" */;
    i32(frame.sp + 0x84) = 0x419180 /* "fader" */;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x20) = 0x4190B0;
    i32(frame.sp + 0x34) = 0x4190B0;
    i32(frame.sp + 0x48) = 0x4190B0;
    i32(frame.sp + 0x9C) = 8;
    i32(frame.sp + 0xA0) = 0x29FB78;
    i32(frame.sp + 0xA4) = 2;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0x98) = 0x4190B0;
    uint64_t v59 = u64(0x4A8340);
    int32_t v60 = i32(0x4A8348);
    u64(frame.sp + 0xAC) = u64(0x4A8338);
    u64(frame.sp + 0xB4) = v59;
    i32(frame.sp + 0xBC) = v60;
    call(f_003A5FD0, 0x2BEDB4, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE0) = 0x4191A8 /* "start.lyt" */;
    i32(frame.sp + 0xE4) = frame.sp + 0x20;
    i32(frame.sp + 0xE8) = 0x2BF008;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    i32(0x4A8358) = call(f_00337718, 0x2BEDF8);
    i32(0x3D7BB8) = frame.sp;
    for (;;) {
        v77 = call(f_00270C10, 0x2BEE14, frame.sp + 0xC0, -999, -999, 1);
        if (v77 != 5) {
            i32(0x3D7BB8) = 0;
            call(f_002A1BB8, 0x2BEE48, frame.sp, 2);
            return ret(~v77 != 0);
        }
        call(f_002B75B0, 0x2BEE24);
        i32(0x4A8358) = call(f_00337718, 0x2BEE2C);
    }
}
DECOMP_PORT_INSIDE(002BEC08, 0)

// MenuDoAltStart
static void decomp_002BEE70(void) {
    Frame frame(0xC0);
    i32(frame.sp + 0x14) = 0x4191C8;
    i32(frame.sp + 0x24) = 5;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x28) = frame.sp;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(0x3D7BBC) = frame.sp;
    uint64_t v15 = u64(0x4A8340);
    int32_t v16 = i32(0x4A8348);
    u64(frame.sp + 0x34) = u64(0x4A8338);
    u64(frame.sp + 0x3C) = v15;
    i32(frame.sp + 0x44) = v16;
    call(f_003A5FD0, 0x2BEEF8, frame.sp + 0x70, 0, 0x14);
    i32(frame.sp + 0x74) = frame.sp + 0x20;
    i32(frame.sp + 0x70) = 0x4191B8 /* "alt_start.lyt" */;
    i32(frame.sp + 0x78) = 0x2BEFC8;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x78);
    i32(frame.sp + 0x60) = i32(frame.sp + 0x80);
    call(f_00270C10, 0x2BEF50, frame.sp + 0x50, -999, -999, 1);
    i32(0x3D7BBC) = 0;
    return ret(call(f_002BEFE8, 0x2BEF60, frame.sp, 2));
}
DECOMP_PORT(002BEE70, 0)

// MenuTitleStaticInit
static void decomp_002BEF78(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2BEF8C, 0x4A8350);
    i32(0x4A833C) = 0x7B;
    i32(0x4A8330) = 0x7F000000;
    i32(0x4A8338) = 0;
    i32(0x4A8348) = 0;
    i32(0x4A8340) = 0;
    i32(0x4A8344) = 0;
    return ret(0x4A8338);
}
DECOMP_PORT(002BEF78, 0)

// AltStartGetFade
static void decomp_002BEFC8(void) {
    return ret(i32(i32(0x3D7BBC) + 0x18));
}
DECOMP_PORT(002BEFC8, 0)

// AltStartFadeOn
static void decomp_002BEFD8(void) {
    const int32_t self = arg(0);
    i32(self + 0x18) = 1;
    return ret(1);
}
DECOMP_PORT(002BEFD8, 0)

// MenuTitleChoiceDestroy
static void decomp_002BEFE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002BEFE8, 0)

// AltStartFadeOff
static void decomp_002BEFF0(void) {
    i32(i32(0x3D7BB8) + 0x18) = 0;
    return ret(1);
}
DECOMP_PORT(002BEFF0, 0)

// TitleBlinkOrTimeOut
static void decomp_002BF008(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v6 = call(f_00337718, 0x2BF01C);
    if (v6 - i32(0x4A8358) < 0x7531) {
        if (modulo(call(f_00337718, 0x2BF048), 0x5DC) < 0x1F5) {
            call(f_00271420, 0x2BF078, 1);
            v14 = 0;
        } else {
            call(f_00271490, 0x2BF068, 1);
            v14 = 0;
        }
    } else {
        v14 = 1;
        i32(self) = 5;
    }
    return ret(v14);
}
DECOMP_PORT(002BF008, 0)

// TitleNothing
static void decomp_002BF090(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF090, 0)

// TitleFaderDraw
static void decomp_002BF098(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x18);
    if (v11 != 0) {
        v11 = call(f_00294D40, 0x2BF0D0);
        int32_t v15 = v11;
        if (v15 != 0) {
            Num r17 = f32(v15 + 0x30);
            if (!(0.999f <= r17)) {
                int32_t v29 = i32(self);
                int32_t v31 = i32(self + 4);
                f32(frame.sp + 0x90) = 0.0f;
                f32(frame.sp + 0x94) = 0.0f;
                int32_t v37 = to_int(max(0.0f, min((1.0f - r17) * 255.0f, 255.0f))) << 0x18;
                call(f_002979A8, 0x2BF14C, frame.sp + 0x90, frame.sp + 0x94, v29, v31);
                Num r49 = f32(frame.sp + 0x94) - to_float(i32(self + 0xC));
                Num r50 = f32(frame.sp + 0x90) + to_float(i32(self + 8));
                call(f_0034F928, 0x2BF178, -1, v15);
                call(f_00297298, 0x2BF198, frame.sp, v37, Num(f32(frame.sp + 0x90)), r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2BF1B8, frame.sp + 0x20, v37, r50, r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2BF1D8, frame.sp + 0x40, v37, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2BF1F8, frame.sp + 0x60, v37, r50, Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                int32_t v100 = i32(0x4190C0);
                u64(frame.sp + 0x80) = u64(0x4190B8);
                i32(frame.sp + 0x88) = v100;
                call(f_0034DB70, 0x2BF234, frame.sp, kKeep, frame.sp + 0x80, 6);
                v11 = call(f_0034F888, 0x2BF23C);
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(002BF098, 0)

// FaderDestroy3
static void decomp_002BF260(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414148;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002BF260, 0)

// MenuTitleUnusedZero1
static void decomp_002BF278(void) {
    return ret(0);
}
DECOMP_PORT(002BF278, 0)

// MenuTitleUnusedZero2
static void decomp_002BF280(void) {
    return ret(0);
}
DECOMP_PORT(002BF280, 0)

// MenuTitleUnusedZero3
static void decomp_002BF288(void) {
    return ret(0);
}
DECOMP_PORT(002BF288, 0)

// MenuTitleUnusedNothing1
static void decomp_002BF290(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF290, 0)

// MenuTitleUnusedNothing2
static void decomp_002BF298(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF298, 0)

// MenuTitleUnusedNothing3
static void decomp_002BF2A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2A0, 0)

// MenuTitleUnusedNothing4
static void decomp_002BF2A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2A8, 0)

// MenuTitleUnusedNothing5
static void decomp_002BF2B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2B0, 0)

// MenuTitleUnusedNothing6
static void decomp_002BF2B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2B8, 0)

// MenuTitleUnusedNothing7
static void decomp_002BF2C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2C0, 0)

// MenuTitleUnusedNothing8
static void decomp_002BF2C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2C8, 0)

// MenuTitleUnusedNothing9
static void decomp_002BF2D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2D0, 0)

// MenuTitleUnusedNothing10
static void decomp_002BF2D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2D8, 0)

// MenuTitleUnusedNothing11
static void decomp_002BF2E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2E0, 0)

// MenuTitleUnusedNothing12
static void decomp_002BF2E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2E8, 0)

// MenuTitleUnusedNothing13
static void decomp_002BF2F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF2F0, 0)

// MenuTitleUnusedRedraw1
static void decomp_002BF2F8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002BF2F8, 0)

// MenuTitleUnusedNothing14
static void decomp_002BF300(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF300, 0)

// MenuTitleUnusedNothing15
static void decomp_002BF308(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF308, 0)

// MenuTitleUnusedNothing16
static void decomp_002BF310(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BF310, 0)

// PageDestroy12
static void decomp_002BF318(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BF318, 0)

// LeagueMenuEveryFrame
static void decomp_002BF340(void) {
    Frame frame(0x10);
    if (i32(0x3D7BC0) == 0) return ret(0x3D0000);
    call(f_00271420, 0x2BF35C, 0x1C);
    call(f_00271420, 0x2BF364, 0x1D);
    return tail(frame, f_00271420, 0x1E);
}
DECOMP_PORT(002BF340, 0)

// MenuDoLeagues
static void decomp_002BF380(void) {
    Frame frame(0x2E0);
    const int32_t self = arg(0);
    int32_t v253;
    int32_t v3 = u8(0x4192E8);
    i32(frame.sp + 0x1F0) = self;
    i8(0x3D7BC8) = v3;
    call(f_00273790, 0x2BF3D4, frame.sp, 8, 0x20);
    i32(frame.sp + 0x20C) = frame.sp + 0x70;
    i32(frame.sp + 0x218) = frame.sp + 0x20;
    i32(frame.sp + 0x21C) = frame.sp + 0x30;
    i32(frame.sp + 0x224) = frame.sp + 0x40;
    i32(frame.sp + 0x200) = frame.sp + 0x60;
    i32(frame.sp + 0x204) = frame.sp + 0x67;
    i32(frame.sp + 0x214) = frame.sp + 0x90;
    i32(frame.sp + 0x1F4) = frame.sp + 0x144;
    i32(frame.sp + 0x1FC) = frame.sp + 0x158;
    i32(frame.sp + 0x208) = frame.sp + 0x16C;
    i32(frame.sp + 0x210) = frame.sp + 0x180;
    i32(frame.sp + 0x1F8) = frame.sp + 0x1D0;
    i32(frame.sp + 0x220) = frame.sp + 0x1B0;
    call(f_00273988, 0x2BF46C, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF47C, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF48C, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF49C, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF4AC, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF4BC, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF4CC, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    call(f_00273988, 0x2BF4DC, frame.sp, 0x4192F8 /* "SELECT LEAGUE" */, 0);
    uint64_t v95 = u64(0x419338);
    u64(frame.sp + 0x20) = u64(0x419330);
    u64(frame.sp + 0x28) = v95;
    uint64_t v101 = u64(0x419348);
    u64(frame.sp + 0x30) = u64(0x419340);
    u64(frame.sp + 0x38) = v101;
    int32_t v103 = call(f_0012E870, 0x2BF53C, 0x1C, 0x419350 /* "button_list" */);
    int32_t v111 = call(f_00274E80, 0x2BF554, v103, i32(frame.sp + 0x218), i32(frame.sp + 0x21C), 4, 0);
    int32_t v114 = i32(frame.sp + 0x1F0);
    i32(0x3D7C08) = v111;
    int32_t v116 = i32(v114);
    call(f_002750A0, 0x2BF598, v111, i32(frame.sp + 0x3C) == v116 ? 3 : (i32(frame.sp + 0x38) == v116 ? 2 : i32(frame.sp + 0x34) == v116));
    int32_t v132 = call(f_00119488, 0x2BF5A0);
    int32_t v136 = call(f_00119428, 0x2BF5A8, v132);
    call(f_003A778C, 0x2BF5B4, i32(frame.sp + 0x224), v136);
    int32_t v149 = i8(0x419364);
    int32_t v150 = i8(0x419365);
    i32(frame.sp + 0x60) = i32(0x419360 /* "Points" */);
    i8(frame.sp + 0x64) = v149;
    i8(frame.sp + 0x65) = v150;
    i8(frame.sp + 0x66) = i8(0x419366);
    call(f_003A5FD0, 0x2BF5F4, i32(frame.sp + 0x204), 0, 1);
    int32_t v157 = i32(frame.sp + 0x214);
    i32(frame.sp + 0x230) = 0x2BF340;
    i32(v157 + 4) = 8;
    i32(v157 + 8) = 0x2BF340;
    i32(i32(frame.sp + 0x214) + 0xC) = 0;
    i32(i32(frame.sp + 0x214) + 0x10) = 0;
    i32(frame.sp + 0xA8) = 5;
    i32(frame.sp + 0xB4) = 0;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xAC) = i32(frame.sp + 0x20C);
    int32_t v176 = i32(0x3D7C08);
    i32(frame.sp + 0xC0) = 0;
    i32(frame.sp + 0xC8) = 0x1B;
    i32(frame.sp + 0xBC) = 6;
    i32(frame.sp + 0xC4) = -1;
    i32(frame.sp + 0xD4) = v176;
    i32(frame.sp + 0xD0) = 0xE;
    i32(frame.sp + 0xDC) = 0;
    i32(frame.sp + 0xD8) = 0;
    i32(frame.sp + 0xE4) = 0xA;
    i32(frame.sp + 0xF0) = 0;
    i32(frame.sp + 0xEC) = 0;
    i32(frame.sp + 0xE8) = frame.sp;
    i32(frame.sp + 0x84) = 0x419420;
    i32(frame.sp + 0xCC) = 0x419368 /* "buttons" */;
    i32(frame.sp + 0xE0) = 0x419370 /* "circle_list" */;
    i32(frame.sp + 0xF4) = 0x419380 /* "dirt" */;
    int32_t v193 = i32(frame.sp + 0x1F8);
    i32(frame.sp + 0x104) = 0;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x90) = 0x4192E8;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0xB8) = 0x4192E8;
    i32(frame.sp + 0xF8) = 0;
    i32(frame.sp + 0x100) = 0;
    i32(frame.sp + 0xFC) = 0;
    i32(frame.sp + 0x10C) = 0;
    i32(frame.sp + 0x114) = 1;
    i32(frame.sp + 0x118) = 0;
    i32(frame.sp + 0x110) = 0;
    i32(frame.sp + 0x128) = 2;
    i32(frame.sp + 0x12C) = 0;
    i32(frame.sp + 0x120) = 0;
    i32(frame.sp + 0x124) = 0;
    i32(frame.sp + 0x13C) = 3;
    i32(frame.sp + 0x140) = 0;
    i32(frame.sp + 0x134) = 0;
    i32(frame.sp + 0x138) = 0;
    int32_t v204 = i32(frame.sp + 0x1F4);
    i32(v204 + 4) = 3;
    i32(v204 + 0x10) = 0;
    i32(v204 + 8) = 0x3D7BC8;
    i32(v204 + 0xC) = 0x40;
    int32_t v205 = i32(frame.sp + 0x1FC);
    i32(v205 + 0x10) = 0;
    int32_t v206 = i32(frame.sp + 0x200);
    i32(v205 + 0xC) = 8;
    i32(v205 + 4) = 3;
    i32(v205 + 8) = v206;
    int32_t v207 = i32(frame.sp + 0x208);
    i32(v207 + 0xC) = 0x12;
    i32(v207 + 0x10) = 0;
    i32(v207 + 4) = 3;
    i32(v207 + 8) = i32(frame.sp + 0x224);
    int32_t v209 = i32(frame.sp + 0x210);
    i32(frame.sp + 0x108) = 0x419388 /* "modified" */;
    i32(frame.sp + 0x11C) = 0x419398 /* "truck" */;
    i32(frame.sp + 0x130) = 0x4193A0 /* "cup" */;
    i32(frame.sp + 0x144) = 0x4193A8 /* "points" */;
    i32(frame.sp + 0x158) = 0x4193B0 /* "label" */;
    i32(frame.sp + 0x16C) = 0x4193B8 /* "player" */;
    i32(v209 + 4) = 8;
    i32(frame.sp + 0x180) = 0x4192E8;
    i32(v209 + 8) = 0x29FB78;
    i32(v209 + 0xC) = 2;
    i32(v209 + 0x10) = 0;
    uint64_t v213 = u64(0x4A8370);
    int32_t v214 = i32(0x4A8378);
    u64(frame.sp + 0x194) = u64(0x4A8368);
    u64(frame.sp + 0x19C) = v213;
    i32(frame.sp + 0x1A4) = v214;
    call(f_003A5FD0, 0x2BF814, v193, 0, 0x14);
    i32(frame.sp + 0x1D4) = i32(frame.sp + 0x214);
    i32(frame.sp + 0x1D0) = 0x4193C0 /* "leagues.lyt" */;
    i32(frame.sp + 0x1D8) = 0x2BF9D0;
    u64(frame.sp + 0x1B0) = u64(frame.sp + 0x1D0);
    u64(frame.sp + 0x1B8) = u64(frame.sp + 0x1D8);
    i32(frame.sp + 0x1C0) = i32(frame.sp + 0x1E0);
    int32_t v231 = call(f_00270C10, 0x2BF870, i32(frame.sp + 0x220), -999, -999, 1);
    int32_t v235 = i32(0x3D7C08);
    if (v235 != 0) call(f_00274F20, 0x2BF888, v235, 3);
    i32(0x3D7C08) = 0;
    if (v231 != -1) {
        i32(i32(frame.sp + 0x1F0)) = v231;
        call(f_002BFAB8, 0x2BF8CC, i32(frame.sp + 0x20C), 2);
        call(f_00273890, 0x2BF8D8, frame.sp, 2);
        v253 = 1;
    } else {
        call(f_002BFAB8, 0x2BF8A4, i32(frame.sp + 0x20C), 2);
        call(f_00273890, 0x2BF8B0, frame.sp, 2);
        v253 = 0;
    }
    return ret(v253);
}
DECOMP_PORT(002BF380, 0)

// MenuTitleStaticInit2
static void decomp_002BF910(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2BF924, 0x4A8380);
    i32(0x4A836C) = 0x7B;
    i32(0x4A8360) = 0x7F000000;
    i32(0x4A8368) = 0;
    i32(0x4A8378) = 0;
    i32(0x4A8370) = 0;
    i32(0x4A8374) = 0;
    return ret(0x4A8368);
}
DECOMP_PORT(002BF910, 0)

// LeagueNameOf
static void decomp_002BF960(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    uint64_t v5 = u64(0x419418);
    u64(frame.sp) = u64(0x419410);
    u64(frame.sp + 8) = v5;
    return ret(i32(frame.sp + self * 4));
}
DECOMP_PORT(002BF960, 0)

// MenuDoLeaguesInRace
static void decomp_002BF9A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(0x3D7BC0) = 1;
    int32_t v7 = call(f_002BF380, 0x2BF9BC, self);
    i32(0x3D7BC0) = 0;
    return ret(v7);
}
DECOMP_PORT(002BF9A0, 0)

// LeagueMenuTakeLabel
static void decomp_002BF9D0(void) {
    Frame frame(0x10);
    i32(0x3D7C0C) = call(f_00274FC8, 0x2BF9E8, i32(0x3D7C08));
    return ret(0);
}
DECOMP_PORT(002BF9D0, 0)

// LeaguePageOpen
static void decomp_002BFA00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002BFB78, 0x2BFA14);
    call(f_0028D640, 0x2BFA2C, self, 0, 0x3D7C0C, 4);
    return ret(call_at(i32(i32(self + 0x14) + 0x18), 0x2BFA44, self, 0, 0));
}
DECOMP_PORT(002BFA00, 0)

// LeagueWritePoints
static void decomp_002BFA58(void) {
    Frame frame(0x40);
    int32_t v10 = call(f_00119488, 0x2BFA80);
    int32_t v14 = call(f_002B62C8, 0x2BFA88, v10);
    int32_t v18 = call(f_002B5D98, 0x2BFA90);
    return tail(frame, f_003A7068, 0x3D7BC8, 0x4192F0 /* "%d / %d" */, v14, v18);
}
DECOMP_PORT(002BFA58, 0)

// MenuTitleChoiceDestroy2
static void decomp_002BFAB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002BFAB8, 0)

// MenuTitleUnusedZero4
static void decomp_002BFAC0(void) {
    return ret(0);
}
DECOMP_PORT(002BFAC0, 0)

// MenuTitleUnusedZero5
static void decomp_002BFAC8(void) {
    return ret(0);
}
DECOMP_PORT(002BFAC8, 0)

// MenuTitleUnusedZero6
static void decomp_002BFAD0(void) {
    return ret(0);
}
DECOMP_PORT(002BFAD0, 0)

// MenuTitleUnusedNothing17
static void decomp_002BFAD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFAD8, 0)

// MenuTitleUnusedNothing18
static void decomp_002BFAE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFAE0, 0)

// MenuTitleUnusedNothing19
static void decomp_002BFAE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFAE8, 0)

// MenuTitleUnusedNothing20
static void decomp_002BFAF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFAF0, 0)

// MenuTitleUnusedNothing21
static void decomp_002BFAF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFAF8, 0)

// MenuTitleUnusedNothing22
static void decomp_002BFB00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB00, 0)

// MenuTitleUnusedNothing23
static void decomp_002BFB08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB08, 0)

// MenuTitleUnusedNothing24
static void decomp_002BFB10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB10, 0)

// MenuTitleUnusedNothing25
static void decomp_002BFB18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB18, 0)

// MenuTitleUnusedNothing26
static void decomp_002BFB20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB20, 0)

// MenuTitleUnusedNothing27
static void decomp_002BFB28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB28, 0)

// MenuTitleUnusedNothing28
static void decomp_002BFB30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB30, 0)

// MenuTitleUnusedNothing29
static void decomp_002BFB38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB38, 0)

// MenuTitleUnusedNothing30
static void decomp_002BFB40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB40, 0)

// MenuTitleUnusedNothing31
static void decomp_002BFB48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFB48, 0)

// PageDestroy13
static void decomp_002BFB50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BFB50, 0)

// LeaguePageTakeLabel
static void decomp_002BFB78(void) {
    Frame frame(0x10);
    int32_t v5 = call(f_00274FC8, 0x2BFB90, i32(0x3D7C08));
    i32(0x3D7C0C) = v5;
    return ret(v5);
}
DECOMP_PORT(002BFB78, kDiffNoResult)

// MenuTitleUnusedRedraw2
// LeaguePageRedraw
static void decomp_002BFBA8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002BFBA8, 0)

// MenuTitleUnusedNothing32
// LeaguePageNothing
static void decomp_002BFBB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BFBB0, 0)
