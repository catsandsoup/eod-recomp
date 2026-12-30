// Graphics library: start, stop, end of a frame, fog range.
// Names it looks up (settings, widgets, parts): canvas, format, info, wid, hit, wrap.
// State: 0x3DC968, 0x4C9674, 0x3DC978, 0x3DC97C, 0x3DC964, 0x4C9670, 0x3DC980, 0x3DC984, 0x3DC98C, 0x3DC988.
// Called by: paint_shop, ui_windows, menu_saving, canvas, race_loop, menu_save_names, loading_screen, race_frame, race_screens.
// Native code around it: hle_movie.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/canvas.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0012D6B8(void), f_0012DB78(void), f_0012DC30(void), f_0012DC38(void), f_0012E9B0(void), f_00132548(void);
void f_00206CC8(void), f_00206D08(void), f_0020E230(void), f_0020E298(void), f_0032EBD0(void), f_0032F118(void), f_00330390(void);
void f_00330790(void), f_00331DF0(void), f_00331E48(void), f_00335CF8(void), f_00335D00(void), f_00335D08(void), f_00335D10(void);
void f_00336D20(void), f_0033ECB8(void), f_0033ED98(void), f_0033EDA8(void), f_0033EE80(void), f_00347828(void), f_00347930(void);
void f_00347948(void), f_003486A0(void), f_003486B8(void), f_00348C40(void), f_00348CA8(void), f_00348F60(void), f_0034D080(void);
void f_0034D458(void), f_0034D580(void), f_0034E848(void), f_003507F8(void), f_00350A78(void), f_003552B0(void), f_00359F80(void);
void f_0035C170(void), f_0035C3F8(void), f_0035E340(void), f_0035E488(void), f_0035E918(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// GraphicsBegin
static void decomp_0033EB30(void) {
    Frame frame(0x10);
    i32(0x4C9670) = 6;
    int32_t v6 = call(f_00359F80, 0x33EB4C, 6);
    int32_t v11 = i32(v6 + 4);
    view::screen_width() = i32(v6);
    view::screen_height() = v11;
    i8(0x3DC968) = u8(v6 + 0xC);
    int32_t v21 = i32(v6 + 8);
    int32_t v22 = i32(v6);
    draw_state::screen_width() = 0x280;
    draw_state::screen_height() = 0x1E0;
    i32(0x3DC98C) = (int32_t)((uint32_t)v21 >> 3) * v22;
    call(f_00359F80, 0x33EBA8, 6);
    call(f_0035C170, 0x33EBB0);
    i32(0x3DC964) = call(f_00335D10, 0x33EBBC);
    call(f_003507F8, 0x33EBC8);
    call(f_003552B0, 0x33EBD0, 9);
    i32(0x4C9674) = 0;
    i32(0x3DC988) = 0;
    call(f_00206D08, 0x33EBE4);
    call(f_0034D458, 0x33EBEC);
    call(f_0034E848, 0x33EBF8, (int32_t)0xFF00FF00u);
    call(f_0033ECB8, 0x33EC18, Num(0.0f), Num(1.0f), Num(0.7f));
    return tail(frame, f_0020E298);
}
DECOMP_PORT(0033EB30, kDiffNoResult)

// GraphicsEnd
static void decomp_0033EC28(void) {
    Frame frame(0x20);
    call(f_0020E230, 0x33EC3C);
    call(f_0034D580, 0x33EC44);
    call(f_00206CC8, 0x33EC4C);
    call(f_00350A78, 0x33EC54);
    call(f_00335CF8, 0x33EC64);
    i32(0x3DC964) = 0;
    return tail(frame, f_0035E918);
}
DECOMP_PORT(0033EC28, kDiffNoResult)

// FrameWaitAndService
static void decomp_0033EC78(void) {
    Frame frame(0x10);
    call(f_0034D080, 0x33EC88);
    call(f_0035C3F8, 0x33EC90);
    call(f_0032EBD0, 0x33EC98);
    call(f_0012D6B8, 0x33ECA0);
    return tail(frame, f_00336D20);
}
DECOMP_PORT_INSIDE(0033EC78, 0)

// ScreenFlipMode
static void decomp_0033ECB0(void) {
    const int32_t self = arg(0);
    return tail(f_0035E488, self);
}
DECOMP_PORT(0033ECB0, kDiffNoResult)

// ScreenFade
static void decomp_0033ECC0(void) {
    const Num x0 = arg_f(0);
    return tail(f_0035E340, x0);
}
DECOMP_PORT(0033ECC0, kDiffNoResult)

// GraphicsSetupStaticInit
static void decomp_0033ECC8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x33ECDC, 0x4C9668));
}
DECOMP_PORT(0033ECC8, 0)

// GraphicsSetupUnusedNothing1
static void decomp_0033ECE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0033ECE8, 0)

// GraphicsForget
static void decomp_0033ECF0(void) {
    i32(0x4C9674) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(0033ECF0, kDiffNoResult)

// ScreenCanvasSetUp
static void decomp_0033ED00(void) {
    const int32_t self = arg(0);
    int32_t v2 = u8(0x3DC968);
    i8(self + 1) = 0x84;
    i8(self) = v2;
    int32_t v9 = view::screen_width();
    int32_t v10 = view::screen_height();
    i32(0x4C9674) = 1;
    i32(self + 0x20) = v10;
    i32(self + 0x10) = v9 * 2;
    i32(self + 0x1C) = v9;
    i32(self + 4) = 0;
    i32(self + 8) = v9;
    i32(self + 0xC) = v10;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    return ret(1);
}
DECOMP_PORT(0033ED00, 0)

// CanvasDropTarget
static void decomp_0033ED60(void) {
    return tail(f_00348F60);
}
DECOMP_PORT(0033ED60, 0)

// CanvasDropTargetAgain
static void decomp_0033ED68(void) {
    return tail(f_00348F60);
}
DECOMP_PORT(0033ED68, 0)

// CanvasSetUp
static void decomp_0033ED70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    i8(self) = b;
    i8(self + 1) = 0x80;
    i32(self + 4) = c;
    i32(self + 8) = d;
    i32(self + 0xC) = e;
    i32(self + 0x10) = f;
    return tail(f_00348CA8, self);
}
DECOMP_PORT(0033ED70, kDiffNoResult)

// CanvasInit
static void decomp_0033ED98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0033EDA8, self, b, c, i8(0x3DC968));
}
DECOMP_PORT(0033ED98, kDiffNoResult)

// CanvasInitFormat
static void decomp_0033EDA8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v17 = (int8_t)d;
    call(f_00335D08, 0x33EDF4);
    int32_t v26 = v17 ^ 5;
    i8(self) = v17;
    i8(self + 1) = 0x82;
    int32_t v40 = call(f_0012E9B0, 0x33EE2C, 0x427CC8 /* "canvas" */, b * c * (v26 == 0 ? 4 : 2));
    canvas::height(self) = c;
    canvas::width(self) = b;
    canvas::points(self) = v40;
    canvas::row_bytes(self) = (v26 != 0 ? 2 : 4) * b;
    call(f_00348CA8, 0x33EE4C, self);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033EDA8, kDiffNoResult)

// CanvasFree
static void decomp_0033EE80(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335D08, 0x33EEA8);
    call(f_0012DB78, 0x33EEB0, canvas::points(self));
    call(f_003A5FD0, 0x33EEC0, self, 0, 0x24);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033EE80, 0)

// CanvasDestroy
static void decomp_0033EEE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 4);
    if (v6 == 0) {
        i32(self + 4) = 0;
    } else {
        call(f_0012DC38, 0x33EF04, v6);
        i32(self + 4) = 0;
    }
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0033EEE0, 0)

// CanvasFromStamp
static void decomp_0033EF20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00335D08, 0x33EF54);
    int32_t v19 = call(f_00347828, 0x33EF5C, b);
    if (v19 == 0) {
        call(f_00331DF0, 0x33EFCC, 0x427CE0 /* "unable to load canvas from non-existent stamp" */);
    } else {
        int32_t v24 = call(f_003486B8, 0x33EF70, v19);
        int32_t v29 = call(f_003486A0, 0x33EF7C, v19);
        call(f_0033ED98, 0x33EF8C, self, v24, v29);
        call(f_00348C40, 0x33EF94, self);
        call(f_00347948, 0x33EFAC, v19, 0, 0, 0, 0);
        call(f_00348C40, 0x33EFB4, self);
        call(f_00347930, 0x33EFBC, v19);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033EF20, 0)

// CanvasFreeLocked
static void decomp_0033EFF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335D08, 0x33F020);
    call(f_0033EE80, 0x33F028, self);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033EFF8, 0)

// CanvasRead
static void decomp_0033F048(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15;
    int32_t v20;
    int32_t v39;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    int32_t v65;
    int32_t v66;
    int32_t v76;
    int32_t v77;
    int32_t v85;
    int32_t v86;
    int32_t v94;
    int32_t v95;
    v15 = 1;
    call(f_00335D08, 0x33F080);
    v20 = call(f_0032F118, 0x33F088, b);
    i32(frame.sp + 0x50) = v20;
    if (v20 != -1) {
        if (call(f_00330390, 0x33F0A4, v20, frame.sp + 0x30, 0xC) != 0 && i32(frame.sp + 0x30) == 0x52455330) {
            v39 = i32(frame.sp + 0x38);
            if (i32(frame.sp + 0x34) == 0x43414E56 && v39 == v15 && call(f_00330390, 0x33F0E4, i32(frame.sp + 0x50), frame.sp + 0x40, 8) != 0 && i32(frame.sp + 0x44) == 0x4D474921) {
                v53 = call(f_00330390, 0x33F10C, i32(frame.sp + 0x50), frame.sp, 0x24);
                v56 = i8(frame.sp);
                if (v53 != 0) {
                    v57 = i8(self);
                    v15 = 0;
                    if (v56 != v57) {
                        v15 = 1;
                        call(f_00331E48, 0x33F138, 0x427D10 /* "CanvasRead: bad %s (%d != %d)" */, 0x427D30 /* "format" */, v56, v57);
                    }
                    v65 = u8(frame.sp + 1);
                    v66 = u8(self + 1);
                    if (v65 != v66) {
                        v15 = 1;
                        call(f_00331E48, 0x33F164, 0x427D10 /* "CanvasRead: bad %s (%d != %d)" */, 0x427D38 /* "info" */, v65 & 0xFF, v66);
                    }
                    v76 = i32(frame.sp + 8);
                    v77 = i32(self + 8);
                    if (v76 != v77) {
                        v15 = 1;
                        call(f_00331E48, 0x33F188, 0x427D10 /* "CanvasRead: bad %s (%d != %d)" */, 0x427D40 /* "wid" */, v76, v77);
                    }
                    v85 = i32(frame.sp + 0xC);
                    v86 = i32(self + 0xC);
                    if (v85 != v86) {
                        v15 = 1;
                        call(f_00331E48, 0x33F1AC, 0x427D10 /* "CanvasRead: bad %s (%d != %d)" */, 0x427D48 /* "hit" */, v85, v86);
                    }
                    v94 = i32(frame.sp + 0x10);
                    v95 = i32(self + 0x10);
                    if (v94 != v95) {
                        v15 = 1;
                        call(f_00331E48, 0x33F1D0, 0x427D10 /* "CanvasRead: bad %s (%d != %d)" */, 0x427D50 /* "wrap" */, v94, v95);
                        goto L33F21C;
                    }
                    if (v15 != 0 || call(f_00330390, 0x33F1F4, i32(frame.sp + 0x50), i32(self + 4), i32(self + 0x10) * i32(self + 0xC)) != 0) goto L33F21C;
                    v15 = 1;
                    call(f_00331E48, 0x33F208, 0x427D58 /* "CanvasRead: can't read bits" */);
                    goto L33F21C;
                }
            }
        }
        call(f_00331E48, 0x33F21C, 0x427D78 /* "CanvasRead: can't load header" */);
L33F21C:
        call(f_00330790, 0x33F224, frame.sp + 0x50);
    }
    call(f_00335D00, 0x33F234);
    return ret(v15 ^ 1);
}
DECOMP_PORT(0033F048, 0)

// StampFree
static void decomp_0033F258(void) {
    const int32_t self = arg(0);
    return tail(f_00132548, self);
}
DECOMP_PORT(0033F258, 0)
