// The picture and the bar while a race or the menus load.
// Files: loadtrk.lyt, *uibig.res/l-%s.img, arialbi.gtx, loadbth.lyt, loadkiosk.lyt, *uibig.res/load_out.img, c-check1.img, c-main.img, loading.lyt.
// Names it looks up (settings, widgets, parts): image_name, legal_symbol, scene_name, gold, silver, bronze, track1, track2, LOADING, prev_image,
// circle_list.
// State: 0x3DC978, 0x3DC97C, 0x3DC980, 0x3DC984, 0x4A83E8, 0x4A83F0, 0x4A83E0, 0x4A8404, 0x4A8400, 0x419AFC.
// Called by: menu_main, menu_champion, cheats, career_run, town.
// Native code around it: hle_stream.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/view.h"

extern "C" {
void f_0011F4A8(void), f_00125558(void), f_00270C10(void), f_00273790(void), f_00273890(void), f_00273988(void), f_00298900(void);
void f_0029B2C8(void), f_0029B2D0(void), f_002A0B50(void), f_002BF960(void), f_002C2420(void), f_002C2738(void), f_002C27C8(void);
void f_002C27E0(void), f_002C2898(void), f_002C2C90(void), f_002C2DA0(void), f_00331DF0(void), f_0033EC78(void), f_00349078(void);
void f_00349288(void), f_0034A0C8(void), f_0034D5C0(void), f_0034D8A0(void), f_0034D988(void), f_0034E530(void), f_0034FC78(void);
void f_003A5FD0(void), f_003A7068(void), f_003A7648(void), f_003A778C(void);
}

using namespace decomp_lang;

// LoadingTrackScreen
static void decomp_002C18B8(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    call(f_002C27C8, 0x2C18CC);
    call(f_002C2898, 0x2C18D8, frame.sp, self);
    i32(frame.sp + 0x48) = 0x2C2990;
    i32(frame.sp + 0x44) = 8;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x58) = 3;
    i32(frame.sp + 0x60) = 0x40;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x5C) = frame.sp;
    i32(frame.sp + 0x74) = 2;
    i32(frame.sp + 0x6C) = 8;
    i32(frame.sp + 0x70) = 0x29FB78;
    i32(frame.sp + 0x78) = 0;
    i32(frame.sp + 0x54) = 0x419A18 /* "image_name" */;
    i32(frame.sp + 0x80) = 8;
    i32(frame.sp + 0x7C) = 0x419A10;
    i32(frame.sp + 0x84) = 0x2C2730;
    i32(frame.sp + 0x88) = 1;
    i32(frame.sp + 0x8C) = 0;
    i32(frame.sp + 0x40) = 0x419A10;
    i32(frame.sp + 0x68) = 0x419A10;
    uint64_t v38 = u64(0x4A83E8);
    int32_t v39 = i32(0x4A83F0);
    u64(frame.sp + 0x90) = u64(0x4A83E0);
    u64(frame.sp + 0x98) = v38;
    i32(frame.sp + 0xA0) = v39;
    call(f_003A5FD0, 0x2C19B4, frame.sp + 0xD0, 0, 0x14);
    i32(frame.sp + 0xD4) = frame.sp + 0x40;
    i32(frame.sp + 0xD0) = 0x419A28 /* "loadtrk.lyt" */;
    i32(frame.sp + 0xD8) = 0x2C2B10;
    u64(frame.sp + 0xB0) = u64(frame.sp + 0xD0);
    u64(frame.sp + 0xB8) = u64(frame.sp + 0xD8);
    i32(frame.sp + 0xC0) = i32(frame.sp + 0xE0);
    return ret(call(f_00270C10, 0x2C1A0C, frame.sp + 0xB0, -999, -999, 1));
}
DECOMP_PORT(002C18B8, kDiffNoResult)

// LoadingScreenEventProgress
static void decomp_002C1A20(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_0011F4A8, 0x2C1A50);
    int32_t v17 = call(f_00125558, 0x2C1A58, self);
    call(f_003A7068, 0x2C1A6C, frame.sp, 0x419A38 /* "*uibig.res/l-%s.img" */, v17 + 8);
    int32_t v28 = call(f_00349078, 0x2C1A74, frame.sp);
    int32_t v31 = v28;
    if (v31 != 0) {
        call(f_0034D5C0, 0x2C1A88);
        call(f_002C2DA0, 0x2C1AA0, Num(255.0f), Num(0.0f), Num(0.0f));
        call(f_0034D8A0, 0x2C1AC0, 0, 0, view::screen_width(), view::screen_height());
        int32_t v58 = 1;
        call(f_0034D988, 0x2C1AD4, 3);
        call(f_0034E530, 0x2C1AF8, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        Num r73 = to_float(draw_state::screen_width());
        Num r76 = to_float(draw_state::screen_height());
        call(f_0034A0C8, 0x2C1B24, v31, 0, Num(-r73 * 0.5f), Num(r76 * 0.5f), Num(0.0f), r73, r76);
        call(f_0034FC78, 0x2C1B2C);
        call(f_0033EC78, 0x2C1B34);
        for (;;) {
            v58 -= 2;
            call(f_0034D5C0, 0x2C1B40);
            call(f_002C2DA0, 0x2C1B54, Num(255.0f), Num(0.0f), Num(0.0f));
            call(f_0034D8A0, 0x2C1B68, 0, 0, view::screen_width(), view::screen_height());
            call(f_0034D988, 0x2C1B70, 3);
            call(f_0034E530, 0x2C1B94, Num(1.0f), Num(1000.0f), Num(1.4398968f));
            Num r123 = to_float(draw_state::screen_width());
            Num r126 = to_float(draw_state::screen_height());
            call(f_0034A0C8, 0x2C1BC0, v31, 0, Num(-r123 * 0.5f), Num(r126 * 0.5f), Num(0.0f), r123, r126);
            call(f_0034FC78, 0x2C1BC8);
            call(f_0033EC78, 0x2C1BD0);
            call(f_0034D5C0, 0x2C1BD8);
            call(f_002C2DA0, 0x2C1BEC, Num(255.0f), Num(0.0f), Num(0.0f));
            call(f_0034D8A0, 0x2C1C00, 0, 0, view::screen_width(), view::screen_height());
            call(f_0034D988, 0x2C1C08, 3);
            call(f_0034E530, 0x2C1C2C, Num(1.0f), Num(1000.0f), Num(1.4398968f));
            Num r173 = to_float(draw_state::screen_width());
            Num r176 = to_float(draw_state::screen_height());
            call(f_0034A0C8, 0x2C1C58, v31, 0, Num(-r173 * 0.5f), Num(r176 * 0.5f), Num(0.0f), r173, r176);
            call(f_0034FC78, 0x2C1C60);
            call(f_0033EC78, 0x2C1C68);
            if (v58 < 0) {
                v28 = call(f_00349288, 0x2C1C78, v31);
                break;
            }
        }
    }
    return ret(v28);
}
DECOMP_PORT_INSIDE(002C1A20, kDiffNoResult)

// LoadingRaceScreen
static void decomp_002C1CA8(void) {
    Frame frame(0x450);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_002C27C8, 0x2C1CEC);
    call(f_002C2738, 0x2C1D08, frame.sp, frame.sp + 0x100, frame.sp + 0x200, self);
    call(f_002C27E0, 0x2C1D18, frame.sp + 0x210, self);
    i32(frame.sp + 0x264) = 0x419BA0;
    i32(frame.sp + 0x260) = 0;
    i32(frame.sp + 0x268) = frame.sp + 0x200;
    if (call(f_003A7648, 0x2C1D48, 0x419A10, frame.sp + 0x200) == 0) {
        i32(frame.sp + 0x26C) = 0;
        f32(frame.sp + 0x270) = 1.0f;
        i32(frame.sp + 0x274) = 0;
    } else {
        int32_t v52 = call(f_00298900, 0x2C1D58, 0x419A50 /* "arialbi.gtx" */);
        i32(frame.sp + 0x274) = v52;
        f32(frame.sp + 0x270) = 24.0f / to_float(call(f_0029B2C8, 0x2C1D64, v52));
        Num r70 = call_f(f_0029B2D0, 0x2C1D94, i32(frame.sp + 0x274), frame.sp + 0x100, Num(1.0f));
        f32(frame.sp + 0x26C) = r70 * f32(frame.sp + 0x270);
    }
    int32_t v75 = i8(c);
    i32(frame.sp + 0x27C) = 0;
    i32(frame.sp + 0x278) = 0;
    if (v75 == 0 && i8(d) == 0 && i8(e) == 0) {
        i32(0x4A8404) = 1;
    } else {
        i32(0x4A8404) = 0;
    }
    i32(frame.sp + 0x288) = 0x2C2A08;
    i32(frame.sp + 0x284) = 8;
    i32(frame.sp + 0x28C) = 0;
    i32(frame.sp + 0x290) = 0;
    i32(frame.sp + 0x298) = 5;
    i32(frame.sp + 0x29C) = frame.sp + 0x250;
    i32(frame.sp + 0x2A4) = 0;
    i32(frame.sp + 0x2A0) = 0;
    i32(frame.sp + 0x2AC) = 3;
    i32(frame.sp + 0x2B0) = frame.sp + 0x210;
    i32(frame.sp + 0x2B4) = 0x40;
    i32(frame.sp + 0x2B8) = 0;
    i32(frame.sp + 0x2C0) = 3;
    i32(frame.sp + 0x2C4) = b;
    i32(frame.sp + 0x2C8) = 4;
    i32(frame.sp + 0x2CC) = 0;
    i32(frame.sp + 0x294) = 0x419A60 /* "legal_symbol" */;
    i32(frame.sp + 0x2D4) = 3;
    i32(frame.sp + 0x2D8) = c;
    i32(frame.sp + 0x2DC) = 4;
    i32(frame.sp + 0x2E0) = 0;
    i32(frame.sp + 0x2A8) = 0x419A18 /* "image_name" */;
    i32(frame.sp + 0x2E8) = 3;
    i32(frame.sp + 0x2EC) = d;
    i32(frame.sp + 0x2F0) = 4;
    i32(frame.sp + 0x2F4) = 0;
    i32(frame.sp + 0x2BC) = 0x419A70 /* "scene_name" */;
    i32(frame.sp + 0x2D0) = 0x419A80 /* "gold" */;
    i32(frame.sp + 0x2E4) = 0x419A88 /* "silver" */;
    i32(frame.sp + 0x2F8) = 0x419A90 /* "bronze" */;
    i32(frame.sp + 0x2FC) = 3;
    i32(frame.sp + 0x300) = e;
    i32(frame.sp + 0x280) = 0x419A10;
    i32(frame.sp + 0x304) = 4;
    i32(frame.sp + 0x308) = 0;
    i32(frame.sp + 0x30C) = 0x419A98 /* "track1" */;
    i32(frame.sp + 0x31C) = 0;
    i32(frame.sp + 0x310) = 3;
    i32(frame.sp + 0x314) = frame.sp;
    i32(frame.sp + 0x318) = 0x100;
    i32(frame.sp + 0x320) = 0x419AA0 /* "track2" */;
    i32(frame.sp + 0x328) = frame.sp + 0x100;
    i32(frame.sp + 0x324) = 3;
    i32(frame.sp + 0x32C) = 0x100;
    i32(frame.sp + 0x330) = 0;
    i32(frame.sp + 0x348) = 0x419A10;
    i32(frame.sp + 0x340) = 2;
    i32(frame.sp + 0x33C) = 0x29FB78;
    i32(frame.sp + 0x344) = 0;
    i32(frame.sp + 0x338) = 8;
    i32(frame.sp + 0x334) = 0x419A10;
    i32(frame.sp + 0x34C) = 8;
    i32(frame.sp + 0x350) = 0x2C2730;
    i32(frame.sp + 0x354) = 1;
    i32(frame.sp + 0x358) = 0;
    uint64_t v131 = u64(0x4A83E8);
    int32_t v132 = i32(0x4A83F0);
    u64(frame.sp + 0x35C) = u64(0x4A83E0);
    u64(frame.sp + 0x364) = v131;
    i32(frame.sp + 0x36C) = v132;
    call(f_003A5FD0, 0x2C1FC0, frame.sp + 0x390, 0, 0x14);
    i32(frame.sp + 0x394) = frame.sp + 0x280;
    i32(frame.sp + 0x390) = 0x419AA8 /* "loadbth.lyt" */;
    i32(frame.sp + 0x398) = 0x2C2B10;
    u64(frame.sp + 0x370) = u64(frame.sp + 0x390);
    u64(frame.sp + 0x378) = u64(frame.sp + 0x398);
    i32(frame.sp + 0x380) = i32(frame.sp + 0x3A0);
    call(f_00270C10, 0x2C2018, frame.sp + 0x370, -999, -999, 1);
    return ret(call(f_002C2C90, 0x2C2024, frame.sp + 0x250, 2));
}
DECOMP_PORT(002C1CA8, 0)

// LoadingKioskScreen
static void decomp_002C2058(void) {
    Frame frame(0xB0);
    call(f_002C27C8, 0x2C206C);
    i32(frame.sp + 8) = 0x2C2AA0;
    i32(frame.sp + 4) = 8;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x20) = 2;
    i32(frame.sp + 0x1C) = 0x29FB78;
    i32(frame.sp + 0x18) = 8;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0x419A10;
    i32(frame.sp + 0x2C) = 8;
    i32(frame.sp + 0x34) = 1;
    i32(frame.sp + 0x30) = 0x2C2730;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp) = 0x419A10;
    i32(frame.sp + 0x14) = 0x419A10;
    uint64_t v26 = u64(0x4A83E8);
    int32_t v27 = i32(0x4A83F0);
    u64(frame.sp + 0x3C) = u64(0x4A83E0);
    u64(frame.sp + 0x44) = v26;
    i32(frame.sp + 0x4C) = v27;
    call(f_003A5FD0, 0x2C2120, frame.sp + 0x70, 0, 0x14);
    i32(frame.sp + 0x70) = 0x419AB8 /* "loadkiosk.lyt" */;
    i32(frame.sp + 0x78) = 0x2C2B10;
    i32(frame.sp + 0x74) = frame.sp;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x78);
    i32(frame.sp + 0x60) = i32(frame.sp + 0x80);
    return ret(call(f_00270C10, 0x2C2178, frame.sp + 0x50, -999, -999, 1));
}
DECOMP_PORT(002C2058, kDiffNoResult)

// LoadingScreenMenuProgress
static void decomp_002C2188(void) {
    Frame frame(0x80);
    call(f_0011F4A8, 0x2C21B4);
    int32_t v16 = call(f_00349078, 0x2C21C0, 0x419AC8 /* "*uibig.res/load_out.img" */);
    if (v16 == 0) return ret(v16);
    call(f_0034D5C0, 0x2C21D8);
    call(f_002C2DA0, 0x2C21F0, Num(0.0f), Num(0.0f), Num(0.0f));
    int32_t v41 = 1;
    call(f_0034D8A0, 0x2C2214, 0, 0, view::screen_width(), view::screen_height());
    call(f_0034D988, 0x2C221C, 3);
    call(f_0034E530, 0x2C2240, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    Num r60 = to_float(draw_state::screen_width());
    Num r63 = to_float(draw_state::screen_height());
    call(f_0034A0C8, 0x2C226C, v16, 0, Num(-r60 * 0.5f), Num(r63 * 0.5f), Num(0.0f), r60, r63);
    call(f_0034FC78, 0x2C2274);
    call(f_0033EC78, 0x2C227C);
    for (;;) {
        v41 -= 2;
        call(f_0034D5C0, 0x2C2288);
        call(f_002C2DA0, 0x2C2298, Num(0.0f), Num(0.0f), Num(0.0f));
        call(f_0034D8A0, 0x2C22AC, 0, 0, view::screen_width(), view::screen_height());
        call(f_0034D988, 0x2C22B4, 3);
        call(f_0034E530, 0x2C22D8, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        Num r109 = to_float(draw_state::screen_width());
        Num r112 = to_float(draw_state::screen_height());
        call(f_0034A0C8, 0x2C2304, v16, 0, Num(-r109 * 0.5f), Num(r112 * 0.5f), Num(0.0f), r109, r112);
        call(f_0034FC78, 0x2C230C);
        call(f_0033EC78, 0x2C2314);
        call(f_0034D5C0, 0x2C231C);
        call(f_002C2DA0, 0x2C232C, Num(0.0f), Num(0.0f), Num(0.0f));
        call(f_0034D8A0, 0x2C2340, 0, 0, view::screen_width(), view::screen_height());
        call(f_0034D988, 0x2C2348, 3);
        call(f_0034E530, 0x2C236C, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        Num r158 = to_float(draw_state::screen_width());
        Num r161 = to_float(draw_state::screen_height());
        call(f_0034A0C8, 0x2C2398, v16, 0, Num(-r158 * 0.5f), Num(r161 * 0.5f), Num(0.0f), r158, r161);
        call(f_0034FC78, 0x2C23A0);
        call(f_0033EC78, 0x2C23A8);
        if (v41 < 0) return tail(frame, f_00349288, v16);
    }
}
DECOMP_PORT_INSIDE(002C2188, 0)

// LoadingScreenPick
static void decomp_002C2408(void) {
    const int32_t self = arg(0);
    f32(0x4A8400) = -1.0f;
    return tail(f_002C2420, self);
}
DECOMP_PORT(002C2408, 0)

// LoadingScreenDraw
static void decomp_002C2420(void) {
    Frame frame(0x290);
    const int32_t self = arg(0);
    int32_t v23;
    if ((uint32_t)self >= (uint32_t)4) {
        if (self != 4) {
            if (self != 5) {
                call(f_00331DF0, 0x2C24D8, 0x419B00 /* "MLoad: bad action mode %d" */, self);
            } else {
                int32_t v36 = u8(0x419AFC);
                int32_t v37 = i32(0x419AF8 /* ".img" */);
                u64(frame.sp) = u64(0x419AF0 /* "c-check1.img" */);
                i32(frame.sp + 8) = v37;
                i8(frame.sp + 0xC) = v36;
            }
        } else {
            int32_t v30 = u8(0x419AEA);
            int32_t v31 = u16(0x419AE8);
            u64(frame.sp) = u64(0x419AE0 /* "c-main.img" */);
            i16(frame.sp + 8) = v31;
            i8(frame.sp + 0xA) = v30;
        }
        v23 = frame.sp + 0x100;
    } else {
        int32_t v15 = call(f_002BF960, 0x2C2460, self);
        call(f_003A778C, 0x2C246C, frame.sp, v15);
        v23 = frame.sp + 0x100;
    }
    call(f_00273790, 0x2C24EC, v23, 0xA, 0x20);
    i32(frame.sp + 0x1E0) = frame.sp + 0x1A0;
    call(f_00273988, 0x2C2524, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2534, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2544, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2554, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2564, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2574, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2584, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C2594, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C25A4, v23, 0x419B20 /* "LOADING" */, 0);
    call(f_00273988, 0x2C25B4, v23, 0x419B20 /* "LOADING" */, 0);
    i32(frame.sp + 0x12C) = 0;
    i32(frame.sp + 0x124) = 8;
    i32(frame.sp + 0x130) = 0;
    i32(frame.sp + 0x138) = 3;
    i32(frame.sp + 0x140) = 0x100;
    i32(frame.sp + 0x144) = 0;
    i32(frame.sp + 0x128) = 0x2C2AA0;
    i32(frame.sp + 0x14C) = 0xA;
    i32(frame.sp + 0x13C) = frame.sp;
    i32(frame.sp + 0x158) = 0;
    i32(frame.sp + 0x154) = 0;
    i32(frame.sp + 0x150) = v23;
    i32(frame.sp + 0x168) = 2;
    i32(frame.sp + 0x160) = 8;
    i32(frame.sp + 0x16C) = 0;
    i32(frame.sp + 0x164) = 0x29FB78;
    i32(frame.sp + 0x134) = 0x419B28 /* "prev_image" */;
    i32(frame.sp + 0x148) = 0x419B38 /* "circle_list" */;
    i32(frame.sp + 0x174) = 8;
    i32(frame.sp + 0x170) = 0x419A10;
    i32(frame.sp + 0x178) = 0x2C2730;
    i32(frame.sp + 0x17C) = 1;
    i32(frame.sp + 0x180) = 0;
    i32(frame.sp + 0x120) = 0x419A10;
    i32(frame.sp + 0x15C) = 0x419A10;
    uint64_t v139 = u64(0x4A83E8);
    int32_t v140 = i32(0x4A83F0);
    u64(frame.sp + 0x184) = u64(0x4A83E0);
    u64(frame.sp + 0x18C) = v139;
    i32(frame.sp + 0x194) = v140;
    call(f_003A5FD0, 0x2C269C, frame.sp + 0x1C0, 0, 0x14);
    i32(frame.sp + 0x1C4) = frame.sp + 0x120;
    i32(frame.sp + 0x1C0) = 0x419B48 /* "loading.lyt" */;
    i32(frame.sp + 0x1C8) = 0x2C2B10;
    u64(frame.sp + 0x1A0) = u64(frame.sp + 0x1C0);
    u64(frame.sp + 0x1A8) = u64(frame.sp + 0x1C8);
    i32(frame.sp + 0x1B0) = i32(frame.sp + 0x1D0);
    call(f_00270C10, 0x2C26F4, i32(frame.sp + 0x1E0), -999, -999, 1);
    return ret(call(f_00273890, 0x2C2700, v23, 2));
}
DECOMP_PORT(002C2420, 0)

// LoadingScreenClose
static void decomp_002C2730(void) {
    return tail(f_002A0B50);
}
DECOMP_PORT(002C2730, 0)
