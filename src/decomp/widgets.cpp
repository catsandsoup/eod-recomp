// Widgets: pictures, words, controls.
// Limits: 16 windows at a time; one more stops the game.
// Files: cancel.lyt, slider1.img, slider2.img.
// Names it looks up (settings, widgets, parts): multi_vlist, title, message.
// Memory it takes, bytes: "WidgetWindow" 3364, "WidgetNotify::old_data" 4, "WidgetNotify::old_data" 12.
// State: 0x3DC984, 0x3DC980, 0x3CD0CC, 0x4A1AD4, 0x3DD5B0, 0x3DD5E8, 0x4A1AC4, 0x4A1AC0, 0x4A1B24, 0x4A1AEC.
// Called by: widgets_events, ui_layout, widgets_scroll, widgets_more, ui_loading, ui_windows, ui_lists_more, dialogs.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/draw_state.h"
#include "layout/window.h"
#include "layout/widget.h"

extern "C" {
void f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_001AA230(void), f_0020B368(void), f_002694B8(void);
void f_00270C10(void), f_002718F8(void), f_00273758(void), f_00273A88(void), f_002741E0(void), f_00274668(void), f_0027C980(void);
void f_0027D550(void), f_0027D560(void), f_0027D570(void), f_0027D580(void), f_0027DD98(void), f_0027E0E8(void), f_0027E200(void);
void f_0027E970(void), f_0027ED20(void), f_0027ED88(void), f_0027EE68(void), f_0027EF38(void), f_0027FB48(void), f_0027FC80(void);
void f_00280058(void), f_002800C0(void), f_002822F8(void), f_00283028(void), f_002862C8(void), f_0028BA68(void), f_0028BAF8(void);
void f_0028E3F0(void), f_0028E788(void), f_0028F1B8(void), f_0028F4D0(void), f_002912F8(void), f_002913C0(void), f_00291AD8(void);
void f_00292148(void), f_00292158(void), f_00292160(void), f_002921D8(void), f_002923E0(void), f_00292890(void), f_00292D80(void);
void f_00292F20(void), f_00293218(void), f_002934F0(void), f_00293E08(void), f_00294088(void), f_002941D0(void), f_00294798(void);
void f_002948E8(void), f_00294BC8(void), f_00294C28(void), f_00294D40(void), f_00294D68(void), f_00295A30(void), f_00296440(void);
void f_002968F0(void), f_00297610(void), f_002979A8(void), f_00297BD0(void), f_00297E60(void), f_00298000(void), f_00298198(void);
void f_00298900(void), f_00298B00(void), f_0029B2C8(void), f_0029B2D0(void), f_0029C778(void), f_0029C968(void), f_0029CB50(void);
void f_0029DC10(void), f_0029DD80(void), f_0029E138(void), f_0029E6E0(void), f_00331DF0(void), f_00331E48(void), f_00337718(void);
void f_0033C2B0(void), f_0033FED0(void), f_00342778(void), f_00345E40(void), f_00348130(void), f_00348C40(void), f_00348CA8(void);
void f_00348CC8(void), f_00349078(void), f_00349288(void), f_003492A8(void), f_003492D0(void), f_0034A080(void), f_0034A098(void);
void f_0034A0B0(void), f_0034A0C8(void), f_0034DEC0(void), f_0034DFE0(void), f_0034F710(void), f_0034F760(void), f_0034FB58(void);
void f_0039BB28(void), f_0039BD68(void), f_003A3BC8(void), f_003A5D88(void), f_003A5E1C(void), f_003A5ECC(void), f_003A5FD0(void);
void f_003A7068(void), f_003A778C(void), f_003A78A0(void), f_003A7C70(void);
}

using namespace decomp_lang;

// WindowPutCloseFunction
static void decomp_0027F908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    window::close_function(self) = b;
    return;
}
DECOMP_PORT(0027F908, 0)

// WindowPutOpenFunction
static void decomp_0027F910(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    window::open_function(self) = b;
    return;
}
DECOMP_PORT(0027F910, 0)

// WindowPutPumpFunction
static void decomp_0027F918(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    window::pump_function(self) = b;
    return;
}
DECOMP_PORT(0027F918, 0)

// WindowFocused
static void decomp_0027F920(void) {
    return ret(window::active());
}
DECOMP_PORT(0027F920, 0)

// WindowGroupIsVisibleJump
static void decomp_0027F930(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_0027E970, 0x27F940, self, b));
}
DECOMP_PORT(0027F930, 0)

// WindowEndRun
static void decomp_0027F950(void) {
    const int32_t self = arg(0);
    window::result() = self;
    window::is_ending() = 1;
    return ret(0x4A0000);
}
DECOMP_PORT(0027F950, 0)

// WindowCreate
static void decomp_0027F968(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v42;
    int32_t v24 = call(f_0012E870, 0x27F9B0, 0xD24, 0x411138 /* "WidgetWindow" */);
    int32_t v34 = call(f_0027C980, 0x27F9D0, v24, self, b, c, d, e, f);
    int32_t v38 = 0;
    int32_t v40 = 0x4A1AE8;
    for (;;) {
        if (i32(v40) == 0) {
            i32(v40) = v34;
            v42 = v34;
            break;
        }
        if (i32(v40 + 4) == 0) {
            i32(v40 + 4) = v34;
            v42 = v34;
            break;
        }
        if (i32(v40 + 8) == 0) {
            i32(v40 + 8) = v34;
            v42 = v34;
            break;
        }
        if (i32(v40 + 0xC) == 0) {
            i32(v40 + 0xC) = v34;
            v42 = v34;
            break;
        }
        if (i32(v40 + 0x10) == 0) {
            i32(v40 + 0x10) = v34;
            v42 = v34;
            break;
        }
        if (i32(v40 + 0x14) == 0) {
            i32(v40 + 0x14) = v34;
            v42 = v34;
            break;
        }
        if (i32(v40 + 0x18) == 0) {
            i32(v40 + 0x18) = v34;
            v42 = v34;
            break;
        }
        v38 += 8;
        if (i32(v40 + 0x1C) == 0) {
            i32(v40 + 0x1C) = v34;
            v42 = v34;
            break;
        }
        v40 += 0x20;
        if (v38 >= 0x10) {
            call(f_00331DF0, 0x27FA9C, 0x411148 /* "Can't allocate another window (increase MAX_WINDOWS)" */, v38);
            v42 = 0;
            break;
        }
    }
    return ret(v42);
}
DECOMP_PORT(0027F968, 0)

// WindowsNothing
static void decomp_0027FAC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0027FAC8, kDiffNoResult)

// WindowsBegin
static void decomp_0027FAD0(void) {
    window::active() = 0;
    i32(0x4A1B24) = 0;
    i32(0x4A1AEC) = 0;
    i32(0x4A1AE8) = 0;
    i32(0x4A1B20) = 0;
    i32(0x4A1B1C) = 0;
    i32(0x4A1B18) = 0;
    i32(0x4A1B14) = 0;
    i32(0x4A1B10) = 0;
    i32(0x4A1B0C) = 0;
    i32(0x4A1B08) = 0;
    i32(0x4A1B04) = 0;
    i32(0x4A1B00) = 0;
    i32(0x4A1AFC) = 0;
    i32(0x4A1AF8) = 0;
    i32(0x4A1AF4) = 0;
    i32(0x4A1AF0) = 0;
    i32(0x3D740C) = 0;
    i32(0x3D7410) = 0;
    i32(0x4A1ADC) = 0;
    i32(0x4A1AE0) = 0;
    return ret(0x4A1AE8);
}
DECOMP_PORT(0027FAD0, kDiffNoResult)

// WindowKeySoundOff
static void decomp_0027FB48(void) {
    i32(0x4A1AD8) = 1;
    return ret(1);
}
DECOMP_PORT(0027FB48, kDiffNoResult)

// WindowMouseOnly
static void decomp_0027FB58(void) {
    Frame frame(0x10);
    call(f_0027ED88, 0x27FB70, window::active());
    i32(0x4A1B28) = 1;
    return ret(1);
}
DECOMP_PORT(0027FB58, 0)

// WindowMouseOnlyFlag
static void decomp_0027FB88(void) {
    return ret(0x4A1B28);
}
DECOMP_PORT(0027FB88, 0)

// TitleBarLeftUp
static void decomp_0027FB98(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x254) = 0;
    return;
}
DECOMP_PORT(0027FB98, 0)

// TitleBarInit
static void decomp_0027FBA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_002913C0, 0x27FBC0, self, b, c, b + d, c + e, 0);
    i32(self + 0x254) = 0;
    widget::kind(self) = 0x411298;
    return ret(self);
}
DECOMP_PORT(0027FBA0, 0)

// TitleBarDestroy
static void decomp_0027FBE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(0027FBE8, 0)

// WindowClearFocus
static void decomp_0027FBF0(void) {
    const int32_t self = arg(0);
    return tail(f_0027ED20, self, 0);
}
DECOMP_PORT(0027FBF0, kDiffNoResult)

// SetClearColourFloat
static void decomp_0027FBF8(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16 = call(f_003A3BC8, 0x27FC2C, Num(x0 * 255.0f));
    int32_t v21 = call(f_003A3BC8, 0x27FC38, Num(x1 * 255.0f));
    int32_t v26 = call(f_003A3BC8, 0x27FC44, Num(x2 * 255.0f));
    return tail(frame, f_0034FB58, (v26 & 0xFF) | (int32_t)0xFF000000u | (((v21 & 0xFF) * 0x100) | ((v16 & 0xFF) << 0x10)));
}
DECOMP_PORT(0027FBF8, kDiffNoResult)

// WidgetDestroy
static void decomp_0027FC80(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v4 = 0x413380;
    widget::kind(self) = 0x413380;
    int32_t v11 = widget::watched_count(self);
    int32_t i = 0;
    if (v11 <= 0) {
        v14 = b & 1;
    } else {
        v14 = b & 1;
        v4 = i * 0x10;
        for (;;) {
            int32_t v17 = i32(self + v4 + 0x44);
            ++i;
            if (v17 != 0) {
                call(f_0012DC38, 0x27FCD8, v17);
                v11 = widget::watched_count(self);
            }
            v4 = i * 0x10;
            if (i >= v11) break;
        }
    }
    if (v14 == 0) return ret(v4);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0027FC80, 0)

// WidgetCheckWatched
static void decomp_0027FD30(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    Num r73;
    int32_t i;
    Num r80;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v45;
    int32_t v47;
    Num r53;
    Num r60;
    i = 0;
    if (widget::watched_count(self) > 0) {
        v19 = i * 0x10;
        for (;;) {
            v20 = self + v19 + 0x38;
            v21 = self + v19 + 0x44;
            v22 = self + v19 + 0x40;
            if (call(f_003A5D88, 0x27FD9C, i32(v20), i32(v21), i32(v22)) == 0) {
                v45 = widget::watched_count(self);
            } else {
                call(f_003A5E1C, 0x27FDB4, i32(v21), i32(v20), i32(v22));
                call_at(i32(widget::kind(self) + 0x70), 0x27FDD0, self, i32(self + v19 + 0x3C), i32(v20));
                v45 = widget::watched_count(self);
            }
            ++i;
            v19 = i * 0x10;
            if (i >= v45) break;
        }
    }
    v47 = widget::is_shown(self);
    if (v47 != 0) {
        if (!(0.0f <= widget::fade_out(self))) goto L27FE70;
        r53 = call_f(f_002718F8, 0x27FE14);
        r60 = widget::fade_out(self) - r53 * widget::fade_out_speed(self);
        widget::fade_out(self) = r60;
        if (!(r60 <= 0.01f)) {
            v47 = widget::is_shown(self);
            goto L27FE70;
        }
        v47 = widget::is_shown(self);
        if (v47 != 0) {
            call(f_002921D8, 0x27FE54, self);
            widget::is_shown(self) = 0;
            v47 = 0;
        }
    }
    widget::fade_out(self) = -1.0f;
L27FE70:
    if (v47 == 0) {
        if (!(0.0f <= widget::fade_in(self))) return ret(v47);
        call(f_002718F8, 0x27FE9C);
        v47 = result();
        r73 = result_f();
        r80 = widget::fade_in(self) - r73 * widget::fade_in_speed(self);
        widget::fade_in(self) = r80;
        if (!(r80 <= 0.01f)) return ret(v47);
        v47 = call(f_002923E0, 0x27FED0, self);
    }
    widget::fade_in(self) = -1.0f;
    return ret(v47);
}
DECOMP_PORT(0027FD30, 0)

// WidgetFadeIn
static void decomp_0027FF10(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (x0 < 0.1f) return tail(f_002923E0, self);
    int32_t v9 = i32(self + 0x1C);
    if (v9 == 0 && f32(self + 0x28) < -0.1f) {
        f32(self + 0x28) = 1.0f;
        f32(self + 0x30) = 1.0f / max(0.1f, x0);
    }
    f32(self + 0x24) = -1.0f;
    return ret(v9);
}
DECOMP_PORT(0027FF10, kDiffNoResult)

// WidgetForgetWatched
static void decomp_0027FF90(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    int32_t i = 0;
    int32_t v9 = i32(self + 0x238);
    int32_t v10 = v9;
    if (v9 > 0) {
        int32_t v12 = i * 0x10;
        for (;;) {
            if (i32(self + v12 + 0x38) == b) {
                int32_t v17 = i32(self + v12 + 0x44);
                if (v17 == 0) {
                    v21 = v12 + 0x38;
                } else {
                    call(f_0012DC38, 0x27FFE8, v17);
                    v9 = i32(self + 0x238);
                    v21 = v12 + 0x38;
                }
                i32(self + 0x238) = v9 - 1;
                return ret(call(f_003A5ECC, 0x280040, self + v21, self + v21 + 0x10, (v9 - 1 - i) * 0x10));
            }
            ++i;
            v12 = i * 0x10;
            if (i >= v10) break;
        }
    }
    return tail(frame, f_00331DF0, 0x411340 /* "Widget: Removing unknown notification" */, b, v9, v10);
}
DECOMP_PORT(0027FF90, 0)

// TextWidgetDrawOnCanvas
static void decomp_00280058(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x280074, b);
    int32_t v16 = call_at(i32(widget::kind(self) + 0x80), 0x280084, self);
    int32_t v24 = call_at(i32(widget::kind(self) + 0x7C), 0x280098, self);
    return tail(frame, f_00293218, i32(self + 0x258), text_widget::width(self), text_widget::height(self), v16, v24);
}
DECOMP_PORT(00280058, 0)

// TextWidgetMeasure
static void decomp_002800C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v10 = call_at(i32(widget::kind(self) + 0x80), 0x2800E4, self);
    call(f_00292890, 0x280118, i32(self + 0x258), v10, widget::left(self) + text_widget::width(self), widget::top(self) + text_widget::height(self), frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v28 = widget::left(self);
    int32_t v30 = i32(frame.sp);
    int32_t v31 = widget::kind(self);
    int32_t v34 = i32(v31 + 0x74);
    i32(frame.sp) = v30 >= v28 ? v28 : v30;
    int32_t v36 = call_at(v34, 0x28013C, self, v31);
    int32_t v39 = widget::top(self);
    int32_t v40 = v28 + v36;
    int32_t v41 = i32(frame.sp + 4);
    int32_t v43 = i32(frame.sp);
    int32_t v45 = widget::bottom(self);
    int32_t v46 = v41 >= v39 ? v39 : v41;
    int32_t v50 = i32(frame.sp + 8);
    int32_t v51 = i32(frame.sp + 0xC);
    int32_t v55 = text_widget::height(self);
    int32_t v56 = text_widget::width(self) + (widget::left(self) - v43);
    int32_t v57 = v45 < v51;
    int32_t v58 = i32(widget::kind(self) + 0x1C);
    int32_t v59 = v40 >= v50 ? v40 : v50;
    int32_t v60 = v57 == 0 ? v45 : v51;
    i32(frame.sp + 8) = v59;
    i32(frame.sp + 0xC) = v60;
    text_widget::width(self) = v56;
    text_widget::height(self) = v55 + (v39 - v46);
    i32(frame.sp + 4) = v46;
    call_at(v58, 0x2801B4, self, v43, v46, v56, v59, v46, v60, v57);
    int32_t v69 = i32(frame.sp + 0xC);
    int32_t v70 = i32(frame.sp + 4);
    int32_t v75 = widget::left(self) + (i32(frame.sp + 8) - i32(frame.sp));
    widget::right(self) = v75;
    widget::bottom(self) = widget::top(self) + (v69 - v70);
    return ret(v75);
}
DECOMP_PORT(002800C0, kDiffNoResult)

// PlainImageWidgetDestroy
static void decomp_002801F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412E60;
    return tail(f_002862C8, self, b);
}
DECOMP_PORT(002801F8, 0)

// ArtWidgetInit
static void decomp_00280210(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v64;
    int32_t v66;
    Num r73;
    Num r75;
    int32_t v76;
    int32_t v77;
    int32_t v78;
    int32_t v87;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v98;
    int32_t v41;
    int32_t v110;
    int32_t v113;
    int32_t v115;
    int32_t v117;
    int32_t v59;
    int32_t v62;
    widget::kind(self) = 0x413380;
    v28 = i32(frame.sp + 0x80);
    v29 = i32(frame.sp + 0x88);
    v30 = i32(frame.sp + 0x90);
    call(f_002912F8, 0x280270, self, b, c, b + e, c + f, d);
    widget::animation(self) = call(f_00273758, 0x280278);
    widget::kind(self) = 0x412DE0;
    v41 = 0;
    i32(self + 0x25C) = v30;
    i32(self + 0x258) = v28;
    f32(self + 0x264) = 1.0f;
    i32(self + 0x254) = v29;
    i32(self + 0x260) = h;
    i32(self + 0x24C) = g;
    i32(self + 0x250) = 0;
    if (g != 6) v41 = g != 3 ? v29 : v41;
    if ((uint32_t)g >= (uint32_t)0xA) {
        call(f_00331DF0, 0x280474, 0x411368 /* "ArtWidget: unknown type %d" */, g);
    } else {
        if (g != 2 && g != 5) {
            if (g == 3 || g == 6 || g == 8) {
                i32(self + 0x250) = call(f_0029C778, 0x28035C, h);
                if (v29 == 0) goto L280474;
                v87 = call(f_0012E7D0, 0x280378, 4, 0x411328 /* "WidgetNotify::old_data" */);
                i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
                v98 = self + widget::watched_count(self) * 0x10;
                i32(v98 + 0x40) = 4;
                i32(v98 + 0x38) = v29;
                i32(self + widget::watched_count(self) * 0x10 + 0x44) = v87;
                call(f_003A5E1C, 0x2803C0, v87, v29, 4);
                widget::watched_count(self) = widget::watched_count(self) + 1;
                goto L280474;
            }
            if (g != 4) {
                if (g != 9) goto L280474;
                i32(self + 0x250) = call(f_0029C778, 0x28034C, h);
                goto L280474;
            }
            if (v41 == 0) {
                v78 = self;
                return ret(v78);
            }
            v59 = call(f_00298900, 0x2802FC, v41);
            v62 = widget::right(self);
            v64 = widget::left(self);
            i32(self + 0x250) = v59;
            v66 = call(f_0029B2C8, 0x280314, v59);
            r73 = to_float(v62 - v64);
            r75 = to_float(0 < v66 ? v66 : 1);
            v76 = widget::bottom(self);
            v77 = widget::top(self);
        } else {
            v78 = self;
            if (v41 == 0) return ret(v78);
            v110 = call(f_00298900, 0x2803E8, v41);
            v113 = widget::bottom(self);
            v115 = widget::top(self);
            i32(self + 0x250) = v110;
            v117 = call(f_0029B2C8, 0x280400, v110);
            r73 = to_float(v113 - v115);
            r75 = to_float(0 < v117 ? v117 : 1);
            v76 = widget::right(self);
            v77 = widget::left(self);
        }
        f32(self + 0x264) = min(to_float(v76 - v77) / max(1.0f, call_f(f_0029B2D0, 0x280444, i32(self + 0x250), h, Num(1.0f))), r73 / r75);
    }
L280474:
    v78 = self;
    return ret(v78);
}
DECOMP_PORT(00280210, 0)

// ArtWidgetDestroy
static void decomp_002804A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412DE0;
    int32_t v9 = i32(self + 0x24C);
    if ((uint32_t)(v9 - 2) < (uint32_t)8) {
        if (v9 != 2 && v9 != 4 && v9 != 5) {
            if (v9 != 7) {
                int32_t v20 = i32(self + 0x250);
                if (v20 == 0) {
                    i32(self + 0x250) = 0;
                    return tail(frame, f_0027FC80, self, b);
                }
                call(f_0029C968, 0x28050C, v20);
                i32(self + 0x250) = 0;
                return tail(frame, f_0027FC80, self, b);
            }
        } else {
            int32_t v24 = i32(self + 0x250);
            if (v24 == 0) {
                i32(self + 0x250) = 0;
                return tail(frame, f_0027FC80, self, b);
            }
            call(f_00298B00, 0x280528, v24);
        }
    }
    i32(self + 0x250) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(002804A8, 0)

// ArtWidgetDraw
static void decomp_00280548(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    Num r266;
    Num r269;
    int32_t v270;
    Num r21;
    int32_t v23;
    int32_t v26;
    int32_t v31;
    int32_t v291;
    Num r292;
    int32_t v40;
    int32_t v42;
    int32_t v43;
    Num r45;
    Num r48;
    int32_t v52;
    int32_t v307;
    Num r308;
    Num r326;
    Num r329;
    int32_t v78;
    int32_t v336;
    int32_t v83;
    int32_t v343;
    Num r344;
    Num r98;
    Num r106;
    Num r108;
    int32_t v115;
    int32_t v121;
    Num r126;
    Num r144;
    Num r147;
    int32_t v148;
    Num r149;
    Num r150;
    Num r152;
    int32_t v153;
    Num r165;
    int32_t v166;
    Num r177;
    int32_t v183;
    Num r198;
    int32_t v214;
    Num r222;
    int32_t v223;
    Num r251;
    call(f_0034DFE0, 0x280574, 8);
    call(f_0034DFE0, 0x28057C, 4);
    r21 = call_f(f_0029E6E0, 0x280584);
    v23 = widget::left(self);
    v26 = widget::top(self);
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp) = 0.0f;
    call(f_002979A8, 0x2805A8, frame.sp, frame.sp + 4, v23, v26);
    v31 = i32(self + 0x24C);
    if ((uint32_t)v31 < (uint32_t)0xA) {
        if (v31 == 2) {
            v343 = i32(self + 0x250);
            r344 = f32(frame.sp + 4);
            if (v343 != 0) call(f_00298198, 0x2809E4, i32(self + 0x260), v343, i32(self + 0x25C), 9, Num(f32(frame.sp)), r344, Num(0.0f), Num(f32(self + 0x264)), Num(to_float(i32(self + 0x258))), r21, Num(60.0f));
        } else {
            if (v31 != 3 && v31 != 6) {
                if (v31 == 4) {
                    v307 = i32(self + 0x250);
                    r308 = f32(frame.sp + 4);
                    if (v307 == 0) goto L280AD4;
                    call(f_00298000, 0x280A28, i32(self + 0x260), v307, i32(self + 0x25C), 0x41, Num(f32(frame.sp)), r308, Num(0.0f), Num(f32(self + 0x264)), Num(to_float(i32(self + 0x258))), r21, Num(40.0f));
                    goto L280AD4;
                }
                if (v31 == 5) {
                    v291 = i32(self + 0x250);
                    r292 = f32(frame.sp + 4);
                    if (v291 == 0) goto L280AD4;
                    call(f_00297E60, 0x280A6C, i32(self + 0x260), v291, i32(self + 0x25C), 9, Num(f32(frame.sp)), r292, Num(0.0f), Num(f32(self + 0x264)), Num(to_float(i32(self + 0x258))), r21, Num(5.0f));
                    goto L280AD4;
                }
                if (v31 == 7) {
                    r266 = f32(frame.sp);
                    r269 = f32(frame.sp + 4);
                    v270 = call_at(i32(widget::kind(self) + 0x74), 0x280A8C, self);
                    call(f_00297BD0, 0x280AD4, i32(self + 0x25C), r266, r269, Num(f32(frame.sp) + to_float(v270)), Num(f32(frame.sp + 4) - to_float(widget::bottom(self) - widget::top(self))), Num(0.0f));
                    goto L280AD4;
                }
                if (v31 == 8) {
                    if (i32(self + 0x250) == 0) goto L280AD4;
                    if (i32(self + 0x258) != 1) {
                        v214 = call_at(i32(widget::kind(self) + 0x74), 0x280870, self);
                        r222 = to_float(v214) + f32(i32(0x3CD0CC) + 0x3C);
                        v223 = call(f_00294D40, 0x280890);
                        r251 = (r222 - 3.0f) * max(0.0f, min(1.0f - f32(v223 + 0x34), 1.0f)) + 3.0f;
                        call(f_0029CB50, 0x280928, i32(self + 0x250), 0, -1, Num(f32(frame.sp) - r222 * 0.5f), Num(f32(frame.sp + 4)), r251, Num(to_float(widget::bottom(self) - widget::top(self))), Num(max(0.0f, min((r251 - r222) / -r222, 1.0f))), Num(0.0f), Num(1.0f), Num(1.0f));
                        goto L280AD4;
                    }
                    r165 = to_float(widget::bottom(self) - widget::top(self));
                    v166 = call(f_00294D40, 0x2807C8);
                    r177 = r165 * max(0.0f, min(1.0f - f32(v166 + 0x34), 1.0f));
                    v183 = call_at(i32(widget::kind(self) + 0x74), 0x280800, self);
                    r198 = to_float(v183) + f32(i32(0x3CD0CC) + 0x3C);
                    call(f_0029CB50, 0x28085C, i32(self + 0x250), 0, -1, Num(f32(frame.sp) - r198 * 0.5f), Num(f32(frame.sp + 4)), r198, r177, Num(0.0f), Num(max(0.0f, min((r177 - r165) / -r165, 1.0f))), Num(1.0f), Num(1.0f));
                    goto L280AD4;
                }
                if (v31 != 9) {
                    v40 = widget::bottom(self);
                    v42 = widget::top(self);
                    v43 = widget::kind(self);
                    r45 = f32(frame.sp + 4);
                    r48 = f32(frame.sp);
                    v52 = call_at(i32(v43 + 0x74), 0x280604, self, v43);
                    call(f_002968F0, 0x280660, i32(self + 0x25C), i32(self + 0x24C) != 0 ? 0xA : 9, r48, Num(r45 - to_float(v40 - v42)), Num(0.0f), Num(to_float(v52)), Num(to_float(widget::bottom(self) - widget::top(self))), Num(to_float(i32(self + 0x258))), r21, Num(60.0f));
                    goto L280AD4;
                }
                v78 = i32(self + 0x250);
                if (v78 == 0) goto L280AD4;
                v83 = call_at(i32(widget::kind(self) + 0x74), 0x280684, self);
                r98 = to_float(v83) + f32(i32(0x3CD0CC) + 0x3C);
                r106 = to_float(widget::bottom(self) - widget::top(self));
                r108 = f32(frame.sp) - r98 * 0.5f;
                f32(frame.sp) = r108;
                call(f_0029E138, 0x2806F8, v78, 0, -1, r108, Num(f32(frame.sp + 4)), Num(0.0f), r98, r106);
                v115 = call(f_0029DC10, 0x280700, v78);
                v121 = v115 < 3;
                if (v115 >= 2) {
                    r126 = call_f(f_0029DD80, 0x28071C, v78, 1);
                    call(f_0029E138, 0x280748, v78, 1, -1, Num(f32(frame.sp) - r126), Num(f32(frame.sp + 4)), Num(0.0f), r126, r106);
                    v121 = v115 < 3;
                }
                if (v121 != 0) goto L280AD4;
                r144 = call_f(f_0029DD80, 0x28075C, v78, 2);
                r147 = f32(frame.sp + 4);
                v148 = v78;
                r149 = f32(frame.sp) + r98;
                r150 = r144;
                r152 = r106;
                v153 = 2;
            } else {
                if (i32(self + 0x250) == 0) goto L280AD4;
                r326 = f32(frame.sp);
                r329 = f32(frame.sp + 4);
                r150 = to_float(call_at(i32(widget::kind(self) + 0x74), 0x280950, self));
                v336 = i32(self + 0x254);
                r152 = to_float(widget::bottom(self) - widget::top(self));
                if (v336 == 0) {
                    v153 = i32(self + 0x258);
                } else {
                    v153 = i32(v336);
                }
                v148 = i32(self + 0x250);
                r149 = r326;
                r147 = r329;
            }
            call(f_0029E138, 0x2809A0, v148, v153, -1, r149, r147, Num(0.0f), r150, r152);
        }
    }
L280AD4:
    call(f_0034DEC0, 0x280ADC, 8);
    return ret(call(f_0034DEC0, 0x280AE4, 4));
}
DECOMP_PORT(00280548, 0)

// BackWidgetDestroy
static void decomp_00280B08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412D60;
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(00280B08, 0)

// BackWidgetDraw
static void decomp_00280B20(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    // reads register 2 on entry: v20
    int32_t v6 = i32(self + 0x24C);
    if (v6 == 0) return;
    call(f_00296440, 0x280B44, v6);
    return tail(frame, f_00295A30, i32(self + 0x24C));
}
DECOMP_PORT(00280B20, 0)

// TabButtonOpen
static void decomp_00280B68(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call_at(i32(widget::kind(self) + 0x70), 0x280B8C, self, 2, 0);
    call(f_0027ED88, 0x280B94, widget::window(self));
    int32_t v20 = i32(i32(self + 0x25C));
    if (v20 != i32(self + 0x260)) return ret(v20);
    return tail(frame, f_00292160, widget::window(self), self);
}
DECOMP_PORT(00280B68, 0)

// ArrowWidgetDraw
static void decomp_00280BC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = 0;
    if (widget::is_hovered(self) != 0) v8 = i32(self + 0x24C) != 0 ? 3 : 2;
    if (call(f_0034A0B0, 0x280C00, i32(self + 0x258)) == 3) v8 = v8 == 3 ? 1 : v8;
    if (call(f_0034A0B0, 0x280C1C, i32(self + 0x258)) > 0) v8 = modulo(v8, call(f_0034A0B0, 0x280C2C, i32(self + 0x258)));
    int32_t v33 = draw_state::screen_width();
    int32_t v35 = draw_state::screen_height();
    return tail(frame, f_003492A8, i32(self + 0x258), v8, Num(to_float(widget::left(self) - ((v33 + (int32_t)((uint32_t)v33 >> 0x1F)) >> 1))), Num(to_float(((v35 + (int32_t)((uint32_t)v35 >> 0x1F)) >> 1) - widget::top(self))), Num(0.0f));
}
DECOMP_PORT(00280BC8, 0)

// LineDrawOnCanvas
static void decomp_00280CA8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x280CC0, b);
    return tail(frame, f_0033FED0, i32(self + 0x24C), i32(self + 0x250), i32(self + 0x254), i32(self + 0x258), u64(self + 0x260));
}
DECOMP_PORT(00280CA8, 0)

// CustomTextInit
static void decomp_00280CE8(void) {
    Frame frame(0x1E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v141;
    widget::kind(self) = 0x413380;
    int32_t v23 = i32(b + 0x10);
    int32_t v24 = i32(b + 8);
    int32_t v25 = i32(b + 0xC);
    call(f_002912F8, 0x280D54, self, v24, v25, v24, v25, v23);
    int32_t v32 = call(f_00273758, 0x280D5C);
    i32(self + 0x254) = v23;
    i32(self + 0x258) = 8;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x25C) = c;
    widget::animation(self) = v32;
    widget::kind(self) = 0x412BC8;
    call(f_003A778C, 0x280D8C, self + 0x270, c);
    i32(self + 0x26C) = 0;
    call(f_002800C0, 0x280D98, self);
    int32_t v46 = i32(b + 4);
    widget::kind(self) = 0x412B40;
    i32(self + 0x374) = (int32_t)((uint32_t)v46 >> 0x1F);
    call(f_003A5FD0, 0x280DC4, frame.sp + 0x50, 0, 0x48);
    int32_t v59 = i32(b + 0x90);
    int32_t v60 = frame.sp;
    int32_t v61 = i32(b + 0x94);
    int32_t v62 = frame.sp + 0x50;
    int32_t v63 = i32(b + 0x84);
    Num r65 = f32(b + 0x1C);
    i32(frame.sp + 0x58) = i32(b + 4);
    i32(frame.sp + 0x50) = b + 0x20;
    f32(frame.sp + 0x54) = r65;
    i32(frame.sp + 0x78) = v59;
    i32(frame.sp + 0x7C) = v61;
    i32(frame.sp + 0x88) = v63;
    i32(frame.sp + 0x5C) = v59;
    i32(frame.sp + 0x60) = v61;
    i32(frame.sp + 0x6C) = v63;
    for (;;) {
        uint64_t v69 = u64(v62 + 8);
        uint64_t v70 = u64(v62 + 0x10);
        uint64_t v71 = u64(v62 + 0x18);
        u64(v60) = u64(v62);
        u64(v60 + 8) = v69;
        u64(v60 + 0x10) = v70;
        u64(v60 + 0x18) = v71;
        v62 += 0x20;
        v60 += 0x20;
        if (v62 == frame.sp + 0x90) {
            u64(v60) = u64(v62);
            int32_t v74 = call(f_002941D0, 0x280E60, frame.sp);
            i32(self + 0x370) = v74;
            call(f_00292148, 0x280E70, self, v74);
            i32(frame.sp + 0x54) = 0;
            f32(frame.sp + 0x50) = 1.0f;
            i32(frame.sp + 0x58) = 0;
            i32(frame.sp + 0x5C) = 0;
            f32(frame.sp + 0x60) = 1.0f;
            i32(frame.sp + 0x64) = 0;
            i32(frame.sp + 0x68) = 0;
            i32(frame.sp + 0x6C) = 0;
            f32(frame.sp + 0x70) = 1.0f;
            i32(frame.sp + 0x74) = 0;
            i32(frame.sp + 0x78) = 0;
            i32(frame.sp + 0x7C) = 0;
            call(f_003A5FD0, 0x280EB8, frame.sp + 0xA0, 0, 0xC);
            Num r94 = f32(b + 8);
            f32(frame.sp + 0xA4) = 240.0f - to_float(i32(b + 0xC));
            f32(frame.sp + 0xA0) = to_float(bits_of(r94)) - 320.0f;
            u64(frame.sp + 0x80) = u64(frame.sp + 0xA0);
            i32(frame.sp + 0x88) = i32(frame.sp + 0xA8);
            Num r105 = f32(frame.sp + 0x84);
            Num r106 = f32(frame.sp + 0x88);
            Num r107 = f32(frame.sp + 0x80);
            f32(frame.sp + 0xB0) = r107 * f32(frame.sp + 0x50) + r105 * f32(frame.sp + 0x5C) + r106 * f32(frame.sp + 0x68);
            f32(frame.sp + 0xB4) = r107 * f32(frame.sp + 0x54) + r105 * f32(frame.sp + 0x60) + r106 * f32(frame.sp + 0x6C);
            f32(frame.sp + 0xB8) = f32(frame.sp + 0x80) * f32(frame.sp + 0x58) + f32(frame.sp + 0x84) * f32(frame.sp + 0x64) + f32(frame.sp + 0x88) * f32(frame.sp + 0x70);
            Num r134 = f32(b + 0xA4);
            Num r137 = f32(b + 0xAC);
            Num r138 = f32(b + 0xA8);
            f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(frame.sp + 0xB0);
            f32(frame.sp + 0x78) = f32(frame.sp + 0x78) + f32(frame.sp + 0xB4);
            f32(frame.sp + 0x7C) = f32(frame.sp + 0x7C) + f32(frame.sp + 0xB8);
            if (!(r134 == 0.0f)) {
                v141 = frame.sp + 0xD0;
            } else {
                v141 = frame.sp + 0xD0;
                if (r138 == 0.0f && r137 == 0.0f) {
                    i32(self + 0x378) = 0;
                    return ret(self);
                }
            }
            call(f_003A5FD0, 0x280FF0, v141, 0, 0xC);
            f32(frame.sp + 0xD8) = r137 * 0.017453294f;
            f32(frame.sp + 0xD0) = r134 * 0.017453294f;
            f32(frame.sp + 0xD4) = r138 * 0.017453294f;
            u64(frame.sp + 0xC0) = u64(frame.sp + 0xD0);
            i32(frame.sp + 0xC8) = i32(frame.sp + 0xD8);
            u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
            i32(frame.sp + 0xA8) = i32(frame.sp + 0xC8);
            Num r163 = f32(frame.sp + 0xA4);
            Num r164 = f32(frame.sp + 0xA0);
            Num r165 = f32(frame.sp + 0xA8);
            Num r169 = call_f(f_0039BB28, 0x281068, r163);
            Num r174 = call_f(f_0039BD68, 0x281074, r163);
            f32(frame.sp + 0xE0) = r169;
            i32(frame.sp + 0xE4) = 0;
            i32(frame.sp + 0xEC) = 0;
            f32(frame.sp + 0xE8) = -r174;
            f32(frame.sp + 0xF0) = 1.0f;
            f32(frame.sp + 0xF8) = r174;
            f32(frame.sp + 0x100) = r169;
            i32(frame.sp + 0xF4) = 0;
            i32(frame.sp + 0xFC) = 0;
            Num r179 = call_f(f_0039BB28, 0x2810A4, r164);
            Num r184 = call_f(f_0039BD68, 0x2810B0, r164);
            f32(frame.sp + 0x130) = r179;
            f32(frame.sp + 0x120) = r179;
            f32(frame.sp + 0x110) = 1.0f;
            i32(frame.sp + 0x114) = 0;
            i32(frame.sp + 0x118) = 0;
            f32(frame.sp + 0x12C) = -r184;
            i32(frame.sp + 0x11C) = 0;
            f32(frame.sp + 0x124) = r184;
            i32(frame.sp + 0x128) = 0;
            Num r187 = f32(frame.sp + 0xE0);
            Num r188 = f32(frame.sp + 0x118);
            Num r189 = f32(frame.sp + 0x120);
            Num r190 = f32(frame.sp + 0x124);
            Num r191 = f32(frame.sp + 0x114);
            Num r192 = f32(frame.sp + 0x11C);
            Num r193 = f32(frame.sp + 0xEC);
            Num r194 = f32(frame.sp + 0xF8);
            Num r195 = f32(frame.sp + 0x128);
            Num r199 = f32(frame.sp + 0x12C);
            Num r203 = f32(frame.sp + 0x130);
            Num r207 = f32(frame.sp + 0xF0);
            Num r208 = f32(frame.sp + 0xFC);
            Num r209 = f32(frame.sp + 0xE4);
            Num r210 = f32(frame.sp + 0xE8);
            Num r214 = f32(frame.sp + 0xF4);
            Num r218 = f32(frame.sp + 0x100);
            f32(frame.sp + 0xE0) = r187 * 1.0f + r193 * r191 + r194 * r188;
            f32(frame.sp + 0xEC) = r187 * r192 + r193 * r189 + r194 * r190;
            f32(frame.sp + 0xF8) = r187 * r195 + r193 * r199 + r194 * r203;
            f32(frame.sp + 0xE4) = r209 * 1.0f + r207 * r191 + r208 * r188;
            f32(frame.sp + 0xF0) = r209 * r192 + r207 * r189 + r208 * r190;
            f32(frame.sp + 0xFC) = r209 * r195 + r207 * r199 + r208 * r203;
            f32(frame.sp + 0xE8) = r210 * 1.0f + r214 * r191 + r218 * r188;
            f32(frame.sp + 0xF4) = r210 * r192 + r214 * r189 + r218 * r190;
            f32(frame.sp + 0x100) = r210 * r195 + r214 * r199 + r218 * r203;
            Num r233 = call_f(f_0039BB28, 0x2811B4, r165);
            Num r238 = call_f(f_0039BD68, 0x2811C0, r165);
            f32(frame.sp + 0x110) = r233;
            f32(frame.sp + 0x120) = r233;
            f32(frame.sp + 0x114) = r238;
            i32(frame.sp + 0x118) = 0;
            f32(frame.sp + 0x11C) = -r238;
            i32(frame.sp + 0x124) = 0;
            i32(frame.sp + 0x128) = 0;
            i32(frame.sp + 0x12C) = 0;
            f32(frame.sp + 0x130) = 1.0f;
            Num r242 = f32(frame.sp + 0x114);
            Num r243 = f32(frame.sp + 0xE0);
            Num r244 = f32(frame.sp + 0x118);
            Num r245 = f32(frame.sp + 0x120);
            Num r246 = f32(frame.sp + 0x124);
            Num r247 = f32(frame.sp + 0x110);
            Num r248 = f32(frame.sp + 0x11C);
            Num r249 = f32(frame.sp + 0xEC);
            Num r250 = f32(frame.sp + 0xF8);
            Num r251 = f32(frame.sp + 0x12C);
            Num r254 = r243 * r248 + r249 * r245 + r250 * r246;
            Num r255 = f32(frame.sp + 0x128);
            Num r261 = r243 * r255 + r249 * r251 + r250 * 1.0f;
            Num r262 = f32(frame.sp + 0xF0);
            Num r263 = f32(frame.sp + 0xFC);
            Num r264 = f32(frame.sp + 0xE4);
            Num r267 = r264 * r247 + r262 * r242 + r263 * r244;
            Num r270 = r264 * r255 + r262 * r251 + r263 * 1.0f;
            Num r271 = f32(frame.sp + 0xE8);
            Num r274 = r264 * r248 + r262 * r245 + r263 * r246;
            Num r275 = f32(frame.sp + 0xF4);
            Num r276 = f32(frame.sp + 0x100);
            Num r279 = r271 * r247 + r275 * r242 + r276 * r244;
            f32(frame.sp + 0xE0) = r243 * r247 + r249 * r242 + r250 * r244;
            Num r282 = r271 * r248 + r275 * r245 + r276 * r246;
            f32(frame.sp + 0xF8) = r261;
            f32(frame.sp + 0xEC) = r254;
            Num r285 = r271 * r255 + r275 * r251 + r276 * 1.0f;
            f32(frame.sp + 0xE4) = r267;
            f32(frame.sp + 0xF0) = r274;
            f32(frame.sp + 0xFC) = r270;
            f32(frame.sp + 0xE8) = r279;
            f32(frame.sp + 0xF4) = r282;
            f32(frame.sp + 0x100) = r285;
            Num r286 = f32(frame.sp + 0x50);
            Num r287 = f32(frame.sp + 0xE0);
            Num r288 = f32(frame.sp + 0x5C);
            Num r289 = f32(frame.sp + 0x68);
            Num r296 = f32(frame.sp + 0x60);
            Num r300 = f32(frame.sp + 0x6C);
            Num r301 = f32(frame.sp + 0x54);
            Num r302 = f32(frame.sp + 0x64);
            Num r306 = f32(frame.sp + 0x70);
            Num r310 = f32(frame.sp + 0x58);
            f32(frame.sp + 0x50) = r286 * r287 + r288 * r267 + r289 * r279;
            f32(frame.sp + 0x5C) = r286 * r254 + r288 * r274 + r289 * r282;
            f32(frame.sp + 0x68) = r286 * r261 + r288 * r270 + r289 * r285;
            f32(frame.sp + 0x54) = r301 * r287 + r296 * r267 + r300 * r279;
            f32(frame.sp + 0x60) = r301 * r254 + r296 * r274 + r300 * r282;
            f32(frame.sp + 0x6C) = r301 * r261 + r296 * r270 + r300 * r285;
            f32(frame.sp + 0x58) = r310 * r287 + r302 * r267 + r306 * r279;
            f32(frame.sp + 0x64) = r310 * r254 + r302 * r274 + r306 * r282;
            f32(frame.sp + 0x70) = r310 * r261 + r302 * r270 + r306 * r285;
            Num r325 = -f32(frame.sp + 0x80);
            Num r326 = f32(frame.sp + 0x88);
            Num r327 = -f32(frame.sp + 0x84);
            f32(frame.sp + 0x80) = r325;
            f32(frame.sp + 0x84) = r327;
            f32(frame.sp + 0xD0) = r325 * f32(frame.sp + 0x50) + r327 * f32(frame.sp + 0x5C) + r326 * f32(frame.sp + 0x68);
            f32(v141 + 4) = r325 * f32(frame.sp + 0x54) + r327 * f32(frame.sp + 0x60) + r326 * f32(frame.sp + 0x6C);
            f32(v141 + 8) = f32(frame.sp + 0x80) * f32(frame.sp + 0x58) + f32(frame.sp + 0x84) * f32(frame.sp + 0x64) + f32(frame.sp + 0x88) * f32(frame.sp + 0x70);
            f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(frame.sp + 0xD0);
            f32(frame.sp + 0x78) = f32(frame.sp + 0x78) + f32(frame.sp + 0xD4);
            f32(frame.sp + 0x7C) = f32(frame.sp + 0x7C) + f32(frame.sp + 0xD8);
            i32(self + 0x378) = call(f_00294C28, 0x28142C, frame.sp + 0x50, Num(1.0f));
            return ret(self);
        }
    }
}
DECOMP_PORT(00280CE8, 0)

// CustomTextDestroy
static void decomp_00281470(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412B40;
    int32_t v9 = i32(self + 0x378);
    if (v9 != 0) {
        call(f_00294BC8, 0x2814A4, v9);
        i32(self + 0x378) = 0;
    }
    call(f_00294088, 0x2814B0, i32(self + 0x370));
    return tail(frame, f_00291AD8, self, b);
}
DECOMP_PORT(00281470, 0)

// CustomTextDraw
static void decomp_002814D0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v34;
    if (i32(self + 0x378) != 0) {
        int32_t v13 = call(f_00294D40, 0x281508);
        call(f_002948E8, 0x281518, frame.sp + 0x10, i32(self + 0x378), v13);
        call(f_00294D68, 0x281520, frame.sp + 0x10);
    }
    call(f_0034F760, 0x281528);
    if (i32(self + 0x374) == 0) {
        v34 = text_widget::width(self);
    } else {
        call(f_0034DFE0, 0x28153C, 4);
        v34 = text_widget::width(self);
    }
    int32_t v37 = widget::kind(self);
    int32_t v38 = widget::left(self) + v34;
    int32_t v39 = widget::top(self);
    int32_t v40 = text_widget::height(self);
    int32_t v44 = call_at(i32(v37 + 0x74), 0x281564, self, v37);
    int32_t v47 = widget::kind(self);
    int32_t v49 = widget::bottom(self);
    int32_t v51 = widget::top(self);
    int32_t v55 = call_at(i32(v47 + 0x80), 0x281584, self, v47);
    int32_t v63 = call_at(i32(widget::kind(self) + 0x7C), 0x281598, self);
    int32_t v66 = i32(self + 0x254);
    int32_t v68 = i32(self + 0x258);
    i32(frame.sp) = 0;
    call(f_002934F0, 0x2815C8, v68, v38, v39 + v40, v66, v44, v49 - v51, v55, v63);
    call(f_0034F710, 0x2815D0);
    int32_t v82 = i32(self + 0x378);
    if (v82 != 0) v82 = call(f_00294798, 0x2815E4);
    return ret(v82);
}
DECOMP_PORT(002814D0, 0)

// ColumnDestroy
static void decomp_00281608(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    i32(self + 0x248) = 0x412AC0;
    call(f_00294088, 0x281634, i32(self + 0x24C));
    int32_t v15 = i32(self + 0x260);
    if (v15 == 0) {
        v19 = self;
    } else {
        call(f_00349288, 0x281648, v15);
        v19 = self;
    }
    return tail(frame, f_0027FC80, v19, b);
}
DECOMP_PORT(00281608, 0)

// ColumnDrawOnCanvas
static void decomp_00281668(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v14 = i32(self + 0x25C);
    int32_t v15 = i32(self);
    int32_t v16 = i32(v14 + 0x10);
    int32_t v18 = i32(v14 + 8);
    int32_t v21 = i32(v14 + 0x20) * v16;
    int32_t v22 = v21 + v16;
    int32_t v23 = v21;
    int32_t v25 = v18 < v22 ? v18 : v22;
    int32_t v26 = v23 < v25;
    int32_t v27 = i32(self + 4);
    if (v26 != 0) {
        for (;;) {
            int32_t v29 = i32(self + 0x25C);
            int32_t v31 = i32(self + 0x264);
            i32(frame.sp + 0x10) = 0;
            int32_t v33 = call(f_002741E0, 0x2816E8, v29, v23, v31, frame.sp + 0x10);
            int32_t v36 = i32(frame.sp + 0x10);
            if (v36 < 3) {
                v68 = i32(self + 0x24C);
            } else {
                int32_t v39 = i32(self + 0x268);
                i32(frame.sp + 0x10) = v36 - 3;
                call(f_002979A8, 0x28171C, frame.sp + 0x14, frame.sp + 0x18, v15 - 0x1C, v27 + v39);
                int32_t v48 = i32(self + 0x260);
                Num r49 = f32(frame.sp + 0x14);
                if (v48 != 0) {
                    Num r50 = f32(frame.sp + 0x18);
                    int32_t v51 = call(f_0034A0B0, 0x281730, v48);
                    call(f_0034A0C8, 0x28175C, i32(self + 0x260), modulo(i32(frame.sp + 0x10), v51), r49, r50, Num(0.0f), Num(25.0f), Num(25.0f));
                }
                v36 = i32(frame.sp + 0x10);
                v68 = i32(self + 0x24C);
            }
            i32(frame.sp) = 0;
            ++v23;
            call(f_002934F0, 0x281790, v68, v15, v27, 0, 0, 0, v33, v36);
            v26 = i32(self + 0x258);
            v27 += v26;
            if (v23 >= v25) break;
        }
    }
    return ret(v26);
}
DECOMP_PORT(00281668, 0)

// ImageOnlyWidgetDrawOnCanvas
static void decomp_002817D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x2817E8, b);
    return tail(frame, f_0020B368, i32(self + 0x350), 0, 9, widget::left(self), widget::top(self), i32(self + 0x24C));
}
DECOMP_PORT(002817D0, 0)

// SpinCtlDraw
static void decomp_00281810(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v12 = text_widget::width(self);
    int32_t v13 = widget::left(self);
    int32_t v14 = widget::kind(self);
    int32_t v16 = widget::top(self);
    int32_t v17 = text_widget::height(self);
    int32_t v21 = call_at(i32(v14 + 0x74), 0x28185C, self, v14);
    int32_t v24 = widget::kind(self);
    int32_t v26 = widget::bottom(self);
    int32_t v28 = widget::top(self);
    int32_t v32 = call_at(i32(v24 + 0x80), 0x28187C, self, v24);
    int32_t v40 = call_at(i32(widget::kind(self) + 0x7C), 0x281890, self);
    int32_t v43 = i32(self + 0x258);
    int32_t v45 = i32(self + 0x254);
    i32(frame.sp) = 0;
    call(f_002934F0, 0x2818C0, v43, v13 + v12, v16 + v17, v45, v21, v26 - v28, v32, v40);
    int32_t v57 = i32(self + 0x2BC);
    if (i32(self + 0x2B8) != v57) {
        int32_t v59 = i32(self + 0x2B0);
        int32_t v60 = 0;
        if (v59 != 0) v60 = i32(self + 0x2B4) == i32(v59);
        int32_t v64 = v60;
        int32_t v68 = call(f_002694B8, 0x281900, 0, 2);
        int32_t v74 = call(f_002694B8, 0x281910, 1, 2);
        int32_t v77 = i32(self + 0x2B8);
        int32_t v79 = i32(self + 0x2C0);
        f32(frame.sp + 0x10) = 0.0f;
        f32(frame.sp + 0x14) = 0.0f;
        call(f_002979A8, 0x281938, frame.sp + 0x10, frame.sp + 0x14, v77, v79);
        int32_t v87 = i32(self + 0x2AC);
        int32_t v91 = call_at(i32(i32(v87) + 0x20), 0x28194C, v87);
        Num r94 = f32(frame.sp + 0x10);
        if (v91 != 0) call(f_003492A8, 0x281968, v68, v64, r94, Num(f32(frame.sp + 0x14)), Num(0.0f));
        call(f_002979A8, 0x28197C, frame.sp + 0x10, frame.sp + 0x14, i32(self + 0x2BC), i32(self + 0x2C0));
        int32_t v109 = i32(self + 0x2AC);
        v57 = call_at(i32(i32(v109) + 0x1C), 0x281990, v109);
        Num r115 = f32(frame.sp + 0x10);
        if (v57 != 0) v57 = call(f_003492A8, 0x2819AC, v74, v64, r115, Num(f32(frame.sp + 0x14)), Num(0.0f));
    }
    return ret(v57);
}
DECOMP_PORT(00281810, 0)

// SpinCtlWatchedChanged
static void decomp_002819D8(void) {
    const int32_t self = arg(0);
    return tail(f_0028F4D0, self);
}
DECOMP_PORT(002819D8, 0)

// SpinCtlKeyDown
static void decomp_002819E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v8 = i32(self + 0x2B0);
    int32_t v10 = b & 0xFFFF;
    if (v8 == 0) {
        v14 = 0;
    } else {
        v14 = 0;
        if (i32(self + 0x2B4) == i32(v8)) {
            int32_t v15 = i32(self + 0x2AC);
            Num r21 = call_f_at(i32(i32(v15) + 0x24), 0x281A28, v15, b);
            if (v10 == 0x126) {
                int32_t v92 = widget::window(self);
                v14 = 0;
                if (window::item_count(v92) >= 2) {
                    call(f_0027EE68, 0x281B54, v92);
                    v14 = 1;
                }
            } else if (v10 >= 0x127) {
                if (v10 == 0x127) {
                    int32_t v65 = i32(self + 0x2AC);
                    call_at(i32(i32(v65) + 0x14), 0x281A80, v65);
                    int32_t v72 = i32(self + 0x2AC);
                    if (!(abs(r21 - call_f_at(i32(i32(v72) + 0x24), 0x281A94, v72)) <= 1.1920929e-07f)) {
                        v14 = 1;
                    } else {
                        call(f_0027FB48, 0x281ACC);
                        v14 = 1;
                    }
                } else {
                    v14 = 0;
                    if (v10 == 0x128) {
                        int32_t v58 = widget::window(self);
                        v14 = 0;
                        if (window::item_count(v58) >= 2) {
                            call(f_0027EF38, 0x281B78, v58);
                            v14 = 1;
                        }
                    }
                }
            } else if (v10 == 0x125) {
                int32_t v27 = i32(self + 0x2AC);
                call_at(i32(i32(v27) + 0x18), 0x281AE4, v27);
                int32_t v34 = i32(self + 0x2AC);
                if (!(abs(r21 - call_f_at(i32(i32(v34) + 0x24), 0x281AF8, v34)) <= 1.1920929e-07f)) {
                    v14 = 1;
                } else {
                    call(f_0027FB48, 0x281B30);
                    v14 = 1;
                }
            } else {
                v14 = 0;
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(002819E0, 0)

// SpinTextDraw
static void decomp_00281BA0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v16;
    int32_t v17;
    int32_t v142;
    Num r148;
    int32_t v21;
    int32_t v24;
    int32_t v26;
    int32_t v28;
    int32_t v32;
    int32_t v40;
    int32_t v43;
    int32_t v45;
    int32_t v56;
    int32_t v57;
    int32_t v61;
    int32_t v63;
    int32_t v65;
    int32_t v66;
    int32_t v68;
    int32_t v76;
    int32_t v78;
    int32_t v80;
    int32_t v81;
    int32_t v83;
    int32_t v90;
    int32_t v92;
    int32_t v93;
    int32_t v97;
    int32_t v101;
    int32_t v107;
    int32_t v110;
    int32_t v112;
    int32_t v120;
    int32_t v124;
    Num r127;
    v12 = text_widget::width(self);
    v13 = widget::left(self);
    v14 = widget::kind(self);
    v16 = widget::top(self);
    v17 = text_widget::height(self);
    v21 = call_at(i32(v14 + 0x74), 0x281BEC, self, v14);
    v24 = widget::kind(self);
    v26 = widget::bottom(self);
    v28 = widget::top(self);
    v32 = call_at(i32(v24 + 0x80), 0x281C0C, self, v24);
    v40 = call_at(i32(widget::kind(self) + 0x7C), 0x281C20, self);
    v43 = i32(self + 0x258);
    v45 = i32(self + 0x254);
    i32(frame.sp) = 0;
    call(f_002934F0, 0x281C50, v43, v13 + v12, v16 + v17, v45, v21, v26 - v28, v32, v40);
    v56 = i32(self + 0x2B0);
    v57 = 0;
    if (v56 != 0) v57 = i32(v56) == i32(self + 0x2B4);
    v61 = i32(self + 0x2D4);
    if (v61 == 0) {
        v63 = i32(self + 0x2D0);
        if (v63 != 0) {
            v65 = i32(self + 0x2C0);
            v66 = i32(self + 0x2CC);
            v68 = i32(self + 0x2C4);
            i32(frame.sp) = 1;
            call(f_002934F0, 0x281CAC, v66, v68, v65 - 3, 0, 0, 0, v63, v57);
            v76 = i32(self + 0x2B8);
            goto L281CF4;
        }
    }
    if (v61 != 1) {
        v76 = i32(self + 0x2B8);
    } else {
        v78 = i32(self + 0x2D0);
        if (v78 != 0) {
            v80 = i32(self + 0x2C0);
            v81 = i32(self + 0x2CC);
            v83 = i32(self + 0x2C8);
            i32(frame.sp) = v61;
            call(f_002934F0, 0x281CF0, v81, v83, v80 - 3, 0, 0, 0, v78, v57);
        }
        v76 = i32(self + 0x2B8);
    }
L281CF4:
    v90 = i32(self + 0x2BC);
    if (v76 != v90) {
        v90 = i32(self + 0x2D8);
        if (v90 != 0) {
            v92 = i32(self + 0x2B0);
            v93 = 0;
            if (v92 != 0) v93 = i32(self + 0x2B4) == i32(v92);
            v97 = v93;
            v101 = call(f_002694B8, 0x281D3C, 0, 2);
            v107 = call(f_002694B8, 0x281D4C, 1, 2);
            v110 = i32(self + 0x2B8);
            v112 = i32(self + 0x2C0);
            f32(frame.sp + 0x10) = 0.0f;
            f32(frame.sp + 0x14) = 0.0f;
            call(f_002979A8, 0x281D74, frame.sp + 0x10, frame.sp + 0x14, v110, v112);
            v120 = i32(self + 0x2AC);
            v124 = call_at(i32(i32(v120) + 0x20), 0x281D88, v120);
            r127 = f32(frame.sp + 0x10);
            if (v124 != 0) call(f_003492A8, 0x281DA4, v101, v97, r127, Num(f32(frame.sp + 0x14)), Num(0.0f));
            call(f_002979A8, 0x281DB8, frame.sp + 0x10, frame.sp + 0x14, i32(self + 0x2BC), i32(self + 0x2C0));
            v142 = i32(self + 0x2AC);
            v90 = call_at(i32(i32(v142) + 0x1C), 0x281DCC, v142);
            r148 = f32(frame.sp + 0x10);
            if (v90 != 0) v90 = call(f_003492A8, 0x281DE8, v107, v97, r148, Num(f32(frame.sp + 0x14)), Num(0.0f));
        }
    }
    return ret(v90);
}
DECOMP_PORT(00281BA0, 0)

// SpinTextWatchedChanged
static void decomp_00281E10(void) {
    const int32_t self = arg(0);
    return tail(f_0028F1B8, self);
}
DECOMP_PORT(00281E10, 0)

// SpinTextKeyDown
static void decomp_00281E18(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v8 = i32(self + 0x2B0);
    int32_t v10 = b & 0xFFFF;
    if (v8 == 0) {
        v14 = 0;
    } else {
        v14 = 0;
        if (i32(self + 0x2B4) == i32(v8)) {
            int32_t v15 = i32(self + 0x2AC);
            Num r21 = call_f_at(i32(i32(v15) + 0x24), 0x281E60, v15, b);
            if (v10 == 0x125) {
                if (i32(self + 0x2D8) == 0) {
                    int32_t v122 = widget::window(self);
                    v14 = 0;
                    if (window::item_count(v122) >= 2) {
                        call(f_0027D550, 0x281FD8, v122);
                        v14 = 1;
                    }
                } else {
                    int32_t v95 = i32(self + 0x2AC);
                    call_at(i32(i32(v95) + 0x18), 0x281F6C, v95);
                    int32_t v102 = i32(self + 0x2AC);
                    if (!(abs(r21 - call_f_at(i32(i32(v102) + 0x24), 0x281F80, v102)) <= 1.1920929e-07f)) {
                        v14 = 1;
                    } else {
                        call(f_0027FB48, 0x281FB8);
                        v14 = 1;
                    }
                }
            } else {
                if (v10 >= 0x126) {
                    if (v10 != 0x127) {
                        if (v10 < 0x127) {
                            v14 = 0;
                            if (i32(self + 0x2D8) != 0) return ret(v14);
                            int32_t v52 = widget::window(self);
                            v14 = 0;
                            if (window::item_count(v52) < 2) return ret(v14);
                            call(f_0027D570, 0x282004, v52);
                            v14 = 1;
                            return ret(v14);
                        }
                        v14 = 0;
                        if (v10 != 0x128) return ret(v14);
                        v14 = 0;
                        if (i32(self + 0x2D8) != 0) return ret(v14);
                        int32_t v43 = widget::window(self);
                        v14 = 0;
                        if (window::item_count(v43) < 2) return ret(v14);
                        call(f_0027D580, 0x282034, v43);
                        v14 = 1;
                        return ret(v14);
                    }
                    if (i32(self + 0x2D8) != 0) {
                        int32_t v60 = i32(self + 0x2AC);
                        call_at(i32(i32(v60) + 0x14), 0x281ED8, v60);
                        int32_t v67 = i32(self + 0x2AC);
                        if (!(abs(r21 - call_f_at(i32(i32(v67) + 0x24), 0x281EEC, v67)) <= 1.1920929e-07f)) {
                            v14 = 1;
                            return ret(v14);
                        }
                        call(f_0027FB48, 0x281F24);
                        v14 = 1;
                        return ret(v14);
                    }
                    int32_t v87 = widget::window(self);
                    v14 = 0;
                    if (window::item_count(v87) < 2) return ret(v14);
                    call(f_0027D560, 0x281F44, v87);
                } else {
                    if (v10 == 0xD) {
                        v14 = 1;
                        i32(self + 0x2D8) = i32(self + 0x2D8) ^ 1;
                        return ret(v14);
                    }
                    v14 = 0;
                    if (v10 != 0x1B) return ret(v14);
                    v14 = 0;
                    if (i32(self + 0x2D8) == 0) return ret(v14);
                    i32(self + 0x2D8) = 0;
                }
                v14 = 1;
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(00281E18, 0)

// SpinSldrDestroy
static void decomp_00282080(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412728;
    call(f_00349288, 0x2820AC, i32(self + 0x254));
    call(f_00349288, 0x2820B4, i32(self + 0x258));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00282080, 0)

// SpinSldrDraw
static void decomp_002820D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v5 = draw_state::screen_height();
    int32_t v13 = draw_state::screen_width();
    Num r22 = to_float(((v5 + (int32_t)((uint32_t)v5 >> 0x1F)) >> 1) - widget::top(self));
    Num r28 = to_float(widget::left(self) - ((v13 + (int32_t)((uint32_t)v13 >> 0x1F)) >> 1));
    int32_t v29 = i32(self + 0x254);
    f32(frame.sp + 4) = r22;
    f32(frame.sp) = r28;
    call(f_003492A8, 0x282164, v29, 0, r28, Num(r22 - 8.0f), Num(0.0f));
    int32_t v37 = i32(self + 0x250);
    Num r43 = call_f_at(i32(i32(v37) + 0x24), 0x282178, v37);
    int32_t v49 = call_at(i32(widget::kind(self) + 0x74), 0x28218C, self);
    call(f_002979A8, 0x2821C8, frame.sp, frame.sp + 4, widget::left(self) + to_int(r43 * to_float(v49 - i32(self + 0x25C))), widget::top(self) + 3);
    return ret(call(f_003492A8, 0x2821E0, i32(self + 0x258), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(0.0f)));
}
DECOMP_PORT(002820D0, 0)

// MultiKeyDown
static void decomp_002821F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v4;
    int32_t v6;
    int32_t v38;
    int32_t v10;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v26;
    v4 = i32(self + 0x2C4);
    v6 = b & 0xFFFF;
    if (v4 == 0) {
        v10 = 0;
    } else {
        v10 = 0;
        if (i32(self + 0x2C8) == i32(v4)) {
            if (v6 == 0x126) {
                v38 = widget::window(self);
                v10 = 0;
                if (i32(v38 + 0x4F4) >= 2) {
                    call(f_0027EE68, 0x2822BC, v38);
                    v10 = 1;
                }
            } else {
                if (v6 >= 0x127) {
                    if (v6 != 0x127) {
                        v10 = 0;
                        if (v6 != 0x128) return ret(v10);
                        v26 = widget::window(self);
                        v10 = 0;
                        if (i32(v26 + 0x4F4) < 2) return ret(v10);
                        call(f_0027EF38, 0x2822E0, v26);
                        v10 = 1;
                        return ret(v10);
                    }
                    v18 = i32(self + 0x25C);
                    v34 = i32(v18);
                    v20 = v34 + 1;
                    if (v34 >= i32(self + 0x260) - 1) {
                        i32(v18) = 0;
                        goto L282298;
                    }
                } else {
                    v10 = 0;
                    if (v6 != 0x125) return ret(v10);
                    v18 = i32(self + 0x25C);
                    v19 = i32(v18);
                    if (v19 <= 0) v19 = i32(self + 0x260);
                    v20 = v19 - 1;
                }
                i32(v18) = v20;
L282298:
                v10 = 1;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(002821F8, 0)

// MultiDestroy
static void decomp_002822F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412590;
    int32_t v9 = i32(self + 0x2C0);
    if (v9 != 0) call(f_0012DC38, 0x28232C, v9);
    return tail(frame, f_00292158, self, b);
}
DECOMP_PORT(002822F8, 0)

// MultiDraw
static void decomp_00282348(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v16 = text_widget::width(self);
    int32_t v17 = widget::left(self);
    int32_t v18 = widget::kind(self);
    int32_t v20 = widget::top(self);
    int32_t v21 = text_widget::height(self);
    int32_t v25 = call_at(i32(v18 + 0x74), 0x2823A4, self, v18);
    int32_t v28 = widget::kind(self);
    int32_t v30 = widget::bottom(self);
    int32_t v32 = widget::top(self);
    int32_t v36 = call_at(i32(v28 + 0x80), 0x2823C4, self, v28);
    int32_t v44 = call_at(i32(widget::kind(self) + 0x7C), 0x2823D8, self);
    int32_t v47 = i32(self + 0x258);
    int32_t v49 = i32(self + 0x254);
    i32(frame.sp) = 0;
    call(f_002934F0, 0x282408, v47, v17 + v16, v20 + v21, v49, v25, v30 - v32, v36, v44);
    int32_t v61 = i32(self + 0x268);
    if (i32(self + 0x264) != v61) {
        int32_t v63 = i32(self + 0x2C4);
        int32_t v64 = 0;
        if (v63 != 0) v64 = i32(self + 0x2C8) == i32(v63);
        int32_t v70 = call(f_002694B8, 0x282440, 0, 2);
        int32_t v77 = call(f_002694B8, 0x282454, 1, 2);
        int32_t v81 = call(f_00294D40, 0x28245C);
        Num r84 = f32(v81 + 0x34);
        int32_t v87 = i32(self + 0x264);
        int32_t v88 = i32(self + 0x26C);
        f32(frame.sp + 0x10) = 0.0f;
        f32(frame.sp + 0x14) = 0.0f;
        call(f_002979A8, 0x282484, frame.sp + 0x10, frame.sp + 0x14, v87, v88);
        int32_t v95 = call(f_0034A080, 0x28248C, v70);
        Num r100 = f32(frame.sp + 0x10);
        Num r102 = to_float(v95) * r84;
        int32_t v103 = call(f_0034A080, 0x2824A8, v70);
        Num r108 = f32(frame.sp + 0x14);
        int32_t v112 = call(f_0034A098, 0x2824C8, v70);
        call(f_0034A0C8, 0x2824F0, v70, v64, r100, Num(r108 - (to_float(v103) - r102)), Num(0.0f), Num(to_float(v112)), r102);
        call(f_002979A8, 0x282504, frame.sp + 0x10, frame.sp + 0x14, i32(self + 0x268), i32(self + 0x26C));
        int32_t v134 = call(f_0034A080, 0x28250C, v77);
        Num r139 = f32(frame.sp + 0x10);
        Num r141 = to_float(v134) * r84;
        int32_t v142 = call(f_0034A080, 0x282528, v77);
        Num r147 = f32(frame.sp + 0x14);
        int32_t v151 = call(f_0034A098, 0x282548, v77);
        v61 = call(f_0034A0C8, 0x282570, v77, v64, r139, Num(r147 - (to_float(v142) - r141)), Num(0.0f), Num(to_float(v151)), r141);
    }
    return ret(v61);
}
DECOMP_PORT(00282348, 0)

// MultiDrawOnCanvas
static void decomp_002825A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    call(f_00348C40, 0x2825D0, b);
    int32_t v15 = i32(self + 0x2C4);
    int32_t v16 = self;
    if (v15 != 0) {
        v19 = b;
        if (i32(self + 0x2C8) != i32(v15)) return tail(frame, f_00280058, v16, v19);
        int32_t v21 = widget::left(self);
        int32_t v25 = widget::top(self);
        int32_t v26 = call_at(i32(widget::kind(self) + 0x74), 0x282604, self, v19);
        call(f_0033FED0, 0x282620, v21, v25, v21 + v26, widget::bottom(self), colours::black());
        v16 = self;
    }
    v19 = b;
    return tail(frame, f_00280058, v16, v19);
}
DECOMP_PORT(002825A8, 0)

// MultiWatchedChanged
static void decomp_00282648(void) {
    const int32_t self = arg(0);
    return tail(f_0028E788, self);
}
DECOMP_PORT(00282648, 0)

// CustomMultiInit
static void decomp_00282650(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v58;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    i32(frame.sp + 0x50) = b;
    i32(frame.sp + 0x54) = c;
    int32_t v20 = e;
    i32(frame.sp + 0x58) = f;
    i32(frame.sp + 0x5C) = g;
    widget::kind(self) = 0x413380;
    uint64_t v32 = u64(frame.sp + 0x100);
    call(f_002912F8, 0x2826C8, self, i32(frame.sp + 0x50), i32(frame.sp + 0x54), b, c, 0);
    int32_t v36 = call(f_00273758, 0x2826D0);
    i32(self + 0x258) = 8;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    i32(self + 0x264) = 0;
    i32(self + 0x268) = 0;
    i32(self + 0x26C) = 0;
    i32(self + 0x25C) = d;
    i32(self + 0x260) = 0;
    widget::animation(self) = v36;
    widget::kind(self) = 0x412590;
    call(f_00274668, 0x28270C, v20);
    int32_t v46 = call(f_00274668, 0x282714, v20);
    i32(self + 0x2C0) = call(f_0012E7D0, 0x282724, v46 * 4, 0x411430 /* "multi_vlist" */);
    if (i8(v20) == 0) {
        v58 = (int32_t)h;
        v60 = (int32_t)v32;
        v61 = self + 0x38;
        v62 = self + 0x40;
        v63 = self + 0x44;
    } else {
        v58 = (int32_t)h;
        v60 = (int32_t)v32;
        v61 = self + 0x38;
        v62 = self + 0x40;
        v63 = self + 0x44;
        int32_t v64 = i32(self + 0x260);
        for (;;) {
            i32(v64 * 4 + i32(self + 0x2C0)) = v20;
            i32(self + 0x260) = v64 + 1;
            v20 = v20 + call(f_003A78A0, 0x282778, v20) + 1;
            if (i8(v20) == 0) break;
            v64 = i32(self + 0x260);
        }
    }
    int32_t v80 = call(f_0012E7D0, 0x2827C0, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v91 = widget::watched_count(self) * 0x10;
    i32(v62 + v91) = 4;
    i32(v61 + v91) = d;
    i32(v63 + widget::watched_count(self) * 0x10) = v80;
    call(f_003A5E1C, 0x28280C, v80, d, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    call(f_0028E788, 0x282820, self);
    i32(self + 0x2C4) = 0;
    i32(self + 0x2C8) = call(f_0028BA68, 0x282830, i32(frame.sp + 0x50), i32(frame.sp + 0x54));
    widget::kind(self) = 0x412508;
    call(f_003A5FD0, 0x282850, frame.sp, 0, 0x48);
    i32(frame.sp) = i32(frame.sp + 0x58);
    i32(frame.sp + 0x2C) = v58;
    i32(frame.sp + 0x30) = v60;
    i32(frame.sp + 0xC) = v58;
    i32(frame.sp + 0x10) = v58;
    i32(frame.sp + 0x14) = v60;
    i32(frame.sp + 0x28) = v58;
    f32(frame.sp + 4) = 1.0f;
    i32(frame.sp + 8) = i32(frame.sp + 0x5C);
    int32_t v124 = call(f_002941D0, 0x28288C, frame.sp);
    i32(self + 0x2CC) = v124;
    call(f_00292148, 0x28289C, self, v124);
    return ret(self);
}
DECOMP_PORT(00282650, 0)

// CustomMultiDestroy
static void decomp_002828D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412508;
    call(f_00294088, 0x2828FC, i32(self + 0x2CC));
    return tail(frame, f_002822F8, self, b);
}
DECOMP_PORT(002828D0, 0)

// MutableMultiKeyDown
static void decomp_00282918(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t v6 = i32(self + 0x260);
    int32_t v8 = b & 0xFFFF;
    if (v6 == 0) {
        v12 = 0;
    } else {
        v12 = 0;
        if (i32(self + 0x264) == i32(v6)) {
            if (v8 == 0x126) {
                int32_t v52 = widget::window(self);
                v12 = 0;
                if (window::item_count(v52) < 2) return ret(v12);
                call(f_0027EE68, 0x2829E8, v52);
            } else if (v8 >= 0x127) {
                if (v8 == 0x127) {
                    int32_t v42 = i32(self + 0x25C);
                    call_at(i32(i32(v42) + 0x14), 0x282998, v42, v8);
                    i32(self + 0x26C) = call(f_00337718, 0x2829A0);
                } else {
                    v12 = 0;
                    if (v8 != 0x128) return ret(v12);
                    int32_t v35 = widget::window(self);
                    v12 = 0;
                    if (window::item_count(v35) < 2) return ret(v12);
                    call(f_0027EF38, 0x282A0C, v35);
                }
            } else {
                v12 = 0;
                if (v8 != 0x125) return ret(v12);
                int32_t v20 = i32(self + 0x25C);
                call_at(i32(i32(v20) + 0x10), 0x2829BC, v20, v8);
                i32(self + 0x268) = call(f_00337718, 0x2829C4);
            }
            call(f_00297610, 0x282A14, 0);
            v12 = 1;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00282918, 0)

// MutableMultiDraw
static void decomp_00282A30(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v96;
    int32_t v105;
    int32_t v17 = i32(self + 0x260);
    int32_t v18 = 0;
    if (v17 != 0) v18 = i32(self + 0x264) == i32(v17);
    int32_t v24 = widget::left(self);
    int32_t v26 = widget::top(self);
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x10) = 0.0f;
    call(f_002979A8, 0x282AA8, frame.sp + 0x10, frame.sp + 0x14, v24, v26);
    int32_t v34 = call_at(i32(widget::kind(self) + 0x74), 0x282AB8, self);
    int32_t v42 = widget::kind(self);
    Num r43 = f32(i32(0x3CD0CC) + 0x3C);
    int32_t v44 = widget::top(self);
    int32_t v45 = widget::left(self);
    int32_t v47 = text_widget::width(self);
    int32_t v48 = text_widget::height(self);
    int32_t v53 = call_at(i32(v42 + 0x74), 0x282AFC, self, v48, v42);
    int32_t v56 = widget::kind(self);
    int32_t v58 = widget::bottom(self);
    int32_t v60 = widget::top(self);
    int32_t v64 = call_at(i32(v56 + 0x80), 0x282B1C, self, v56);
    int32_t v72 = call_at(i32(widget::kind(self) + 0x7C), 0x282B30, self);
    int32_t v75 = i32(self + 0x258);
    int32_t v77 = i32(self + 0x254);
    i32(frame.sp) = 0;
    call(f_002934F0, 0x282B60, v75, v45 + v47, v44 + v48, v77, v53, v58 - v60, v64, v72);
    if (v18 == 0) {
        v96 = 0;
    } else {
        int32_t v89 = i32(self + 0x268);
        v96 = v89 + 0xFA >= call(f_00337718, 0x282B74) ? 2 : 1;
    }
    if (v18 == 0) {
        v105 = 0;
    } else {
        int32_t v98 = i32(self + 0x26C);
        v105 = v98 + 0xFA >= call(f_00337718, 0x282B9C) ? 2 : 1;
    }
    int32_t v108 = call(f_002694B8, 0x282BBC, 0, 2);
    int32_t v117 = call(f_002694B8, 0x282BD8, 1, 2);
    int32_t v122 = call(f_0034A098, 0x282BE4, v108);
    Num r129 = f32(frame.sp + 0x10);
    Num r131 = (to_float(v34) + r43) * 0.5f;
    int32_t v135 = call(f_0034A080, 0x282C14, v108);
    call(f_003492A8, 0x282C48, v108, v96, Num(r129 - r131 - 8.0f - to_float(v122)), Num(f32(frame.sp + 0x14) + to_float(((int32_t)((uint32_t)v135 >> 0x1F) + v135) >> 1)), Num(0.0f));
    Num r152 = f32(frame.sp + 0x10);
    int32_t v156 = call(f_0034A080, 0x282C5C, v117);
    return ret(call(f_003492A8, 0x282C90, v117, v105, Num(r152 + 8.0f + r131), Num(f32(frame.sp + 0x14) + to_float(((int32_t)((uint32_t)v156 >> 0x1F) + v156) >> 1)), Num(0.0f)));
}
DECOMP_PORT(00282A30, 0)

// ListBoxInit
static void decomp_00282CD0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v58;
    int32_t v59;
    int32_t v62;
    int32_t v63;
    i32(frame.sp) = g;
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x282D30, self, b, c, b + d, c + e, 0);
    int32_t v33 = call(f_00273758, 0x282D38);
    list_box::is_held(self) = 0;
    list_box::mouse_is_outside(self) = 0;
    i32(self + 0x274) = 0;
    widget::animation(self) = v33;
    widget::kind(self) = 0x412488;
    int32_t v41 = call(f_00292F20, 0x282D64, 7, 0x411448);
    list_box::lines(self) = f;
    list_box::line_height(self) = v41 + 2;
    int32_t v51 = i32(frame.sp);
    i32(self + 0x260) = (-1 < d ? d : d + 7) >> 3;
    list_box::chosen(self) = v51;
    list_box::scroll(self) = h;
    list_box::lines_shown(self) = quotient(e, v41 + 2);
    if (h == 0) {
        v58 = self + 0x3C;
        v62 = self + 0x38;
        v59 = self + 0x40;
        v63 = self + 0x44;
    } else {
        i32(h) = i32(f + 8);
        v58 = self + 0x3C;
        v59 = self + 0x40;
        v62 = self + 0x38;
        v63 = self + 0x44;
        i32(h + 4) = list_box::lines_shown(self);
        int32_t v64 = call(f_0012E7D0, 0x282DD8, 0xC, 0x411328 /* "WidgetNotify::old_data" */);
        i32(v58 + widget::watched_count(self) * 0x10) = 0;
        int32_t v74 = widget::watched_count(self) * 0x10;
        i32(v59 + v74) = 0xC;
        i32(v62 + v74) = h;
        i32(v63 + widget::watched_count(self) * 0x10) = v64;
        call(f_003A5E1C, 0x282E20, v64, h, 0xC);
        widget::watched_count(self) = widget::watched_count(self) + 1;
        call(f_0028E3F0, 0x282E34, self);
    }
    int32_t v94 = call(f_0012E7D0, 0x282E64, 4, 0x411328 /* "WidgetNotify::old_data" */);
    int32_t v100 = i32(frame.sp);
    i32(v58 + widget::watched_count(self) * 0x10) = 0;
    int32_t v105 = widget::watched_count(self) * 0x10;
    i32(v59 + v105) = 4;
    i32(v62 + v105) = i32(frame.sp);
    i32(v63 + widget::watched_count(self) * 0x10) = v94;
    call(f_003A5E1C, 0x282EB4, v94, v100, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    int32_t v119 = call(f_0012E7D0, 0x282ECC, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(v58 + widget::watched_count(self) * 0x10) = 0;
    int32_t v129 = widget::watched_count(self) * 0x10;
    i32(v59 + v129) = 4;
    i32(v62 + v129) = f + 0xC;
    i32(v63 + widget::watched_count(self) * 0x10) = v119;
    call(f_003A5E1C, 0x282F14, v119, f + 0xC, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(self);
}
DECOMP_PORT(00282CD0, 0)

// ListBoxMouseMove
static void decomp_00282F58(void) {
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v26;
    int32_t v2 = list_box::is_held(self);
    list_box::mouse_is_outside(self) = 0;
    if (v2 != 0) {
        if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
        int32_t v6 = list_box::scroll(self);
        int32_t v7 = 0;
        if (v6 != 0) v7 = i32(v6 + 8);
        int32_t v13 = list_box::lines(self);
        int32_t v17 = i32(v13 + 8);
        v2 = quotient(c - widget::top(self) - 2, list_box::line_height(self));
        int32_t v19 = v2 + v7;
        int32_t v21 = -1 >= v19 ? 0 : v19;
        int32_t v23 = v21 >= v17 ? v17 - 1 : v21;
        if (v6 != 0) {
            int32_t v24 = i32(v6 + 8);
            if (v23 >= v24) {
                v26 = i32(v6 + 4);
            } else {
                list_box::mouse_is_outside(self) = -1;
                v23 = v24;
                v26 = i32(v6 + 4);
                v24 = i32(v6 + 8);
            }
            int32_t v27 = v24 + v26;
            v2 = 1;
            if (v23 >= v27) {
                v23 = v27 - 1;
                list_box::mouse_is_outside(self) = v2;
            }
        }
        if (v23 >= 0) {
            v2 = v23 < i32(v13 + 8);
            if (v2 != 0) {
                v2 = list_box::chosen(self);
                i32(v2) = v23;
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(00282F58, 0)

// ListBoxDrawOnCanvas
static void decomp_00283028(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v67;
    int32_t v23;
    int32_t v4 = 0;
    int32_t v15 = list_box::scroll(self);
    if (v15 != 0) v4 = i32(v15 + 8);
    int32_t v18 = 0;
    call(f_00348C40, 0x283074, b);
    i32(frame.sp) = 0;
    for (;;) {
        v23 = v18 < list_box::lines_shown(self);
        int32_t v24 = v18 + v4;
        if (v23 == 0) break;
        v23 = call(f_00273A88, 0x283170, list_box::lines(self), v24, frame.sp);
        if (v23 == 0) break;
        int32_t v33 = v24 == i32(list_box::chosen(self));
        int32_t v34 = v18 + 1;
        if (v33 == 0) {
            v67 = list_box::line_height(self);
        } else {
            int32_t v37 = widget::kind(self);
            int32_t v40 = v18 * list_box::line_height(self);
            int32_t v41 = widget::top(self);
            int32_t v43 = widget::left(self);
            int32_t v48 = call_at(i32(v37 + 0x74), 0x2830C0, self, v37);
            call(f_0033FED0, 0x2830F0, v43 + 2, v41 + v40 + 2, v43 + v48 - 2, widget::top(self) + v34 * list_box::line_height(self) + 2, colours::grey());
            v67 = list_box::line_height(self);
        }
        int32_t v69 = widget::left(self);
        int32_t v73 = v18 * v67;
        int32_t v74 = widget::top(self);
        v18 = v34;
        int32_t v79 = call(f_00273A88, 0x283128, list_box::lines(self), v24, 0);
        int32_t v84 = v33 != 0;
        call(f_00293218, 0x283150, 7, v69 + 2, v74 + v73 + 2, v79, i32(frame.sp) != 0 ? v84 | 2 : v84);
    }
    return ret(v23);
}
DECOMP_PORT(00283028, 0)

// ListBoxDraw
static void decomp_002831A8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v13 = list_box::scroll(self);
    int32_t v14 = 0;
    if (v13 != 0) v14 = i32(v13 + 8);
    i32(frame.sp + 0x10) = 0;
    int32_t i = 0;
    for (;;) {
        v18 = i < list_box::lines_shown(self);
        int32_t v19 = i + v14;
        if (v18 == 0) break;
        v18 = call(f_00273A88, 0x283294, list_box::lines(self), v19, frame.sp + 0x10);
        if (v18 == 0) break;
        int32_t v31 = i * list_box::line_height(self);
        int32_t v32 = widget::left(self);
        int32_t v33 = i32(list_box::chosen(self));
        ++i;
        int32_t v34 = widget::top(self);
        int32_t v41 = call(f_00273A88, 0x283234, list_box::lines(self), v19, 0);
        int32_t v46 = v19 == v33;
        i32(frame.sp) = 0;
        call(f_002934F0, 0x283274, 7, v32 + 2, v34 + v31 + 2, 0, 0, 0, v41, i32(frame.sp + 0x10) != 0 ? v46 | 2 : v46);
    }
    return ret(v18);
}
DECOMP_PORT(002831A8, 0)

// ListBoxKeyDown
static void decomp_002832C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v66;
    int32_t v15;
    int32_t v17;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v31;
    int32_t v32;
    int32_t v35;
    int32_t v38;
    int32_t v41;
    int32_t v44;
    int32_t v45;
    int32_t v48;
    int32_t v50;
    int32_t v53;
    int32_t v56;
    int32_t v59;
    int32_t v60;
    if ((uint32_t)((b & 0xFFFF) - 0x121) < (uint32_t)8) {
        if ((b & 0xFFFF) == 0x121) {
            v48 = list_box::scroll(self);
            v50 = list_box::chosen(self);
            v53 = i32(v50) - i32(v48 + 4);
            i32(v50) = -1 >= v53 ? 0 : v53;
            v56 = i32(v48 + 4);
            v59 = i32(v48 + 8) - v56;
            v60 = i32(v48) - v56;
            i32(v48 + 8) = v59;
            if (v60 < v59) i32(v48 + 8) = v60;
            if (i32(v48 + 8) < 0) i32(v48 + 8) = 0;
            v21 = self;
        } else {
            if ((b & 0xFFFF) == 0x122) {
                v31 = list_box::scroll(self);
                v32 = list_box::chosen(self);
                v35 = i32(list_box::lines(self) + 8);
                v38 = i32(v32) + i32(v31 + 4);
                i32(v32) = v35 - 1 >= v38 ? v38 : v35 - 1;
                v41 = i32(v31 + 4);
                v44 = i32(v31 + 8) + v41;
                v45 = i32(v31) - v41;
                i32(v31 + 8) = v44;
                if (v45 < v44) i32(v31 + 8) = v45;
                if (i32(v31 + 8) < 0) i32(v31 + 8) = 0;
                v21 = self;
            } else {
                if ((b & 0xFFFF) == 0x123) {
                    v21 = self;
                    i32(list_box::chosen(self)) = i32(list_box::lines(self) + 8) - 1;
                } else {
                    if ((b & 0xFFFF) == 0x124) {
                        v21 = self;
                        i32(list_box::chosen(self)) = 0;
                    } else {
                        if ((b & 0xFFFF) == 0x126) {
                            v22 = list_box::chosen(self);
                            v23 = i32(v22);
                            if (v23 > 0) i32(v22) = v23 - 1;
                            v21 = self;
                        } else {
                            if ((b & 0xFFFF) != 0x128) goto L28343C;
                            v15 = list_box::chosen(self);
                            v17 = i32(v15);
                            if (v17 + 1 < i32(list_box::lines(self) + 8)) i32(v15) = v17 + 1;
                            v21 = self;
                        }
                    }
                }
            }
        }
        call(f_0028E3F0, 0x283434, v21);
        v66 = 1;
        return ret(v66);
    }
L28343C:
    v66 = 0;
    return ret(v66);
}
DECOMP_PORT(002832C8, 0)

// DropListDrawOnCanvas
static void decomp_00283450(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (list_box::is_held(self) != 0) {
        call_at(i32(widget::kind(self) + 0x1C), 0x283490, self, widget::left(self), widget::bottom(self) + 3);
        int32_t v21 = widget::kind(self);
        int32_t v23 = widget::bottom(self);
        int32_t v24 = widget::top(self);
        int32_t v28 = call_at(i32(v21 + 0x74), 0x2834AC, self, v21);
        widget::right(self) = widget::left(self) + i32(self + 0x280);
        widget::bottom(self) = widget::top(self) + i32(self + 0x284);
        call(f_00283028, 0x2834DC, self, b);
        int32_t v43 = widget::top(self);
        int32_t v45 = widget::left(self);
        int32_t v46 = v43 + (v23 - v24);
        int32_t v51 = i32(widget::kind(self) + 0x1C);
        widget::right(self) = v45 + v28;
        widget::bottom(self) = v46;
        call_at(v51, 0x283510, self, v45, v43 - (v46 - v43) - 3, v51);
    }
    call(f_00348C40, 0x283518, b);
    int32_t v63 = widget::left(self);
    int32_t v66 = widget::top(self);
    int32_t v67 = call_at(i32(widget::kind(self) + 0x74), 0x283530, self);
    call(f_0033FED0, 0x28354C, v63, v66, v63 + v67, widget::bottom(self), colours::grey());
    int32_t v83 = call(f_00273A88, 0x283560, list_box::lines(self), i32(list_box::chosen(self)), 0);
    if (v83 == 0) v83 = 0x411320;
    call(f_003A7068, 0x283584, frame.sp, 0x411470, i32(self + 0x260), v83);
    return ret(call(f_00348130, 0x2835A4, widget::left(self) + 1, widget::top(self) + 1, frame.sp, colours::black()));
}
DECOMP_PORT(00283450, 0)

// InputDestroy
static void decomp_002835C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    i32(self + 0x248) = 0x412388;
    call(f_00349288, 0x2835EC, i32(self + 0xA64));
    int32_t v15 = i32(self + 0xA68);
    if (v15 == 0) {
        v19 = self;
    } else {
        call(f_00349288, 0x283600, v15);
        v19 = self;
    }
    return tail(frame, f_0027FC80, v19, b);
}
DECOMP_PORT(002835C0, 0)

// InputDrawOnCanvas
static void decomp_00283620(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x283648, b);
    int32_t v17 = i32(self);
    int32_t v20 = i32(self + 4);
    int32_t v21 = call_at(i32(i32(self + 0x248) + 0x74), 0x283660, self);
    call(f_00348CC8, 0x283678, b, v17, v20, v17 + v21, i32(self + 0xC));
    int32_t v33 = i32(self + 0x248);
    if (i32(self + 0xA68) != 0) {
        call_at(i32(v33 + 0x74), 0x283698, self);
        call(f_0028BAF8, 0x2836B4, b, i32(self + 0xA68));
        v33 = i32(self + 0x248);
    }
    int32_t v51 = i32(self);
    int32_t v55 = i32(self + 4);
    int32_t v56 = call_at(i32(v33 + 0x74), 0x2836CC, self);
    call(f_00348CC8, 0x2836E4, b, v51, v55, v51 + v56, i32(self + 0xC));
    call(f_00293218, 0x283700, i32(self + 0xA60), i32(self), i32(self + 4), i32(self + 0xA5C), i32(self + 0x18) != 0);
    if (i32(self + 0x18) != 0) {
        call(f_00293E08, 0x283720, i32(self + 0xA60), i32(self + 0xA5C), i32(self + 0x258), frame.sp, frame.sp + 4);
        int32_t v90 = i32(self + 4) + i32(frame.sp + 4);
        int32_t v93 = i32(self) + i32(frame.sp);
        call(f_00345E40, 0x283750, v93, v90 + 2, v93, v90 + 0xC, colours::cyan());
    }
    return ret(call(f_00348CA8, 0x283758, b));
}
DECOMP_PORT(00283620, 0)

// InputDraw
static void decomp_00283778(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    if (i32(self + 0xA68) != 0) {
        int32_t v14 = draw_state::screen_width();
        int32_t v15 = draw_state::screen_height();
        int32_t v22 = i32(self + 4);
        int32_t v23 = i32(self) - ((v14 + (int32_t)((uint32_t)v14 >> 0x1F)) >> 1);
        int32_t v24 = i32(self + 0x248);
        int32_t v33 = call_at(i32(v24 + 0x74), 0x283804, self, v24, v23, v22);
        int32_t v39 = call(f_0034A080, 0x283818, i32(self + 0xA68));
        call(f_0034A0C8, 0x283840, i32(self + 0xA68), 0, Num(to_float(v23)), Num(to_float(((v15 + (int32_t)((uint32_t)v15 >> 0x1F)) >> 1) - v22)), Num(0.0f), Num(to_float(v33)), Num(to_float(v39)));
    }
    int32_t v53 = i32(self + 0x18);
    int32_t v58 = i32(self);
    int32_t v60 = i32(self + 4);
    int32_t v62 = i32(self + 0xA60);
    int32_t v64 = i32(self + 0xA5C);
    i32(frame.sp) = 0;
    call(f_002934F0, 0x283878, v62, v58, v60, 0, 0, 0, v64, v53 != 0);
    int32_t v70 = 0x3E0000;
    if (i32(self + 0x18) != 0) {
        int32_t v72 = i32(v70 - 0x3680);
        int32_t v74 = draw_state::screen_height();
        int32_t v76 = i32(self);
        Num r86 = to_float(((v74 + (int32_t)((uint32_t)v74 >> 0x1F)) >> 1) - i32(self + 4));
        call(f_003A778C, 0x2838DC, frame.sp + 0x10, i32(self + 0xA5C));
        int32_t v93 = i32(self + 0x258);
        if (v93 >= 0) i8(frame.sp + v93 + 0x10) = 0;
        Num r108 = to_float(v76 - ((v72 + (int32_t)((uint32_t)v72 >> 0x1F)) >> 1)) + to_float(call(f_00292D80, 0x283900, i32(self + 0xA60), frame.sp + 0x10));
        int32_t v109 = call(f_00292F20, 0x283920, i32(self + 0xA60), frame.sp + 0x10);
        v70 = call(f_00297BD0, 0x283950, -256, r108, Num(r86 - 3.0f), Num(r108 + 1.0f), Num(r86 - to_float(v109) + 3.0f), Num(0.0f));
    }
    return ret(v70);
}
DECOMP_PORT(00283778, 0)

// InputDrawText
static void decomp_00283978(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v66;
    int32_t v68;
    int32_t length;
    int32_t v18;
    int32_t v25;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v43;
    int32_t v53;
    int32_t v58;
    int32_t v62;
    length = call(f_003A78A0, 0x2839A8, i32(self + 0xA5C));
    v18 = frame.sp;
    if (length < i32(self + 0x258)) {
        i32(self + 0x258) = call(f_003A78A0, 0x2839C0, i32(self + 0xA5C));
        v18 = frame.sp;
    }
    v25 = 0;
    call(f_003A5FD0, 0x2839D8, v18, 0, 2);
    v29 = 0;
    i32(self + 0x25C) = 0;
    v30 = -1;
    v31 = i32(self + 0xA5C);
    v33 = u8(v31);
    if (i8(v31) == 0) {
        v35 = self + 0x25C;
        v62 = 1;
    } else {
        v34 = 1;
        v35 = self + 0x25C;
        for (;;) {
            v36 = i32(self + 0xA60);
            i8(frame.sp) = v33;
            v25 += call(f_00292D80, 0x283A10, v36, frame.sp);
            if (i8(v31) != 0x20) {
                v43 = i32(self + 0x248);
                if (call_at(i32(v43 + 0x74), 0x283A38, self) >= v25) {
                    ++v31;
                    goto L283A8C;
                }
                if (v30 < 0) {
                    v53 = i32(self + 0xA60);
                } else {
                    v29 = v30 + 1;
                    v31 = i32(self + 0xA5C) + v29;
                    i8(frame.sp) = u8(v31);
                    v53 = i32(self + 0xA60);
                }
                v30 = -1;
                v58 = v34;
                v25 = call(f_00292D80, 0x283A70, v53, frame.sp);
                v34 = v58 + 1;
                i32(v35 + v58 * 4) = v29;
            } else {
                v30 = v29;
            }
            ++v31;
L283A8C:
            ++v29;
            v33 = u8(v31);
            if (i8(v31) == 0) {
                v62 = v34;
                break;
            }
        }
    }
    v65 = v62;
    v66 = v35 + v62 * 4;
    i32(v66) = v29;
    for (;;) {
        v68 = i32(self + 0x254) < v65;
        if (v68 != 0) return ret(v68);
        i32(v66) = v29;
        ++v65;
        v66 += 4;
    }
}
DECOMP_PORT(00283978, 0)

// GetLine
static void decomp_00283B10(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (b < 0 || b >= i32(self + 0x254)) {
        i8(c) = 0;
        return tail(frame, f_00331E48, 0x411498 /* "GetLine: bad row %d" */, b, c);
    }
    int32_t v16 = self + b * 4 + 0x260;
    int32_t v18 = self + b * 4 + 0x25C;
    int32_t v20 = i32(v18);
    call(f_003A7C70, 0x283B90, c, i32(self + 0xA5C) + v20, i32(v16) - v20);
    int32_t v28 = i32(v18);
    i8(c + (i32(v16) - v28)) = 0;
    return ret(v28);
}
DECOMP_PORT(00283B10, 0)

// InputKeyDown
static void decomp_00283BC0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t length4;
    int32_t v5;
    int32_t v135;
    int32_t length;
    int32_t v20;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v30;
    int32_t v35;
    int32_t v39;
    int32_t v43;
    int32_t v48;
    int32_t v51;
    int32_t v52;
    int32_t v55;
    int32_t v56;
    int32_t v59;
    int32_t v82;
    int32_t v86;
    int32_t length2;
    int32_t v104;
    int32_t v105;
    int32_t v108;
    int32_t v109;
    int32_t length3;
    int32_t v123;
    int32_t v125;
    int32_t v126;
    int32_t v127;
    v5 = b & 0xFFFF;
    length = call(f_003A78A0, 0x283BE4, i32(self + 0xA5C));
    if (length >= i32(self + 0x258)) {
        v20 = i32(self + 0x250);
    } else {
        i32(self + 0x258) = call(f_003A78A0, 0x283BFC, i32(self + 0xA5C));
        v20 = i32(self + 0x250);
    }
    v25 = v20 * i32(self + 0x254);
    if (i32(self + 0x18) != 0) {
        v27 = i32(self + 0x1C);
        if (v27 != 0) i32(self + 0x23C) = 1;
        v30 = (v5 - 0x160) & 0xFFFF;
        if ((uint32_t)v30 < (uint32_t)0xA) v5 = (v30 + 0x30) & 0xFFFF;
        v35 = v5 < 0x125;
        if (v5 == 0x124) {
            i32(self + 0x258) = 0;
            if (v27 == 0) goto L283EB8;
        } else {
            if (v35 == 0) {
                v82 = v5 < 0x128;
                if (v5 == 0x127) {
                    length4 = call(f_003A78A0, 0x283D14, i32(self + 0xA5C));
                    v135 = i32(self + 0x258);
                    if ((uint32_t)v135 >= (uint32_t)length4) goto L283EB8;
                    i32(self + 0x258) = v135 + 1;
                    if (i32(self + 0x1C) == 0) goto L283EB8;
                    goto L283EB4;
                }
                if (v82 == 0) {
                    v43 = v5 & 0x100;
                    if (v5 == 0x12E) {
                        if (call(f_003A78A0, 0x283D40, i32(self + 0xA5C)) == 0) {
                            v59 = i32(self + 0x1C);
                            goto L283EAC;
                        }
                        length3 = call(f_003A78A0, 0x283D50, i32(self + 0xA5C));
                        v123 = i32(self + 0x258);
                        if ((uint32_t)v123 >= (uint32_t)length3) {
                            v59 = i32(self + 0x1C);
                            goto L283EAC;
                        }
                        v125 = i32(self + 0xA5C);
                        v126 = v123;
                        for (;;) {
                            v127 = v125 + v126;
                            if (i8(v127) == 0) {
                                v59 = i32(self + 0x1C);
                                goto L283EAC;
                            }
                            ++v126;
                            i8(v127) = u8(v127 + 1);
                            v125 = i32(self + 0xA5C);
                        }
                    }
                } else {
                    v43 = v5 & 0x100;
                    if (v5 == 0x125) {
                        v86 = i32(self + 0x258);
                        if (v86 <= 0) goto L283EB8;
                        i32(self + 0x258) = v86 - 1;
                        if (v27 == 0) goto L283EB8;
                        goto L283EB4;
                    }
                }
            } else {
                v39 = v5 < 0xA;
                if (v5 == 9) {
                    if (call(f_0033C2B0, 0x283E04) != 0) {
                        call(f_0027E0E8, 0x283E24);
                        v26 = 1;
                        return ret(v26);
                    }
                    call(f_0027E200, 0x283E14);
                    v26 = 1;
                    return ret(v26);
                }
                if (v39 == 0) {
                    v43 = v5 & 0x100;
                    if (v5 == 0x123) {
                        i32(self + 0x258) = call(f_003A78A0, 0x283CDC, i32(self + 0xA5C));
                        if (i32(self + 0x1C) == 0) goto L283EB8;
                        goto L283EB4;
                    }
                } else {
                    v43 = v5 & 0x100;
                    if (v5 == 8) {
                        if (call(f_003A78A0, 0x283D9C, i32(self + 0xA5C)) == 0) {
                            v59 = i32(self + 0x1C);
                            goto L283EAC;
                        }
                        v48 = i32(self + 0x258);
                        if (v48 <= 0) goto L283EA8;
                        v51 = i32(self + 0xA5C);
                        v52 = v48 - 1;
                        i32(self + 0x258) = v48 - 1;
                        if (i8(v51 + v52) == 0) {
                            v59 = i32(self + 0x1C);
                            goto L283EAC;
                        }
                        v55 = v51 + v52;
                        v56 = u8(v55 + 1);
                        for (;;) {
                            ++v52;
                            i8(v55) = v56;
                            v55 = i32(self + 0xA5C) + v52;
                            if (i8(v55) == 0) {
                                v59 = i32(self + 0x1C);
                                goto L283EAC;
                            }
                            v56 = u8(v55 + 1);
                        }
                    }
                }
            }
            v26 = 0;
            if (v43 != 0) return ret(v26);
            v26 = 0;
            if ((uint32_t)v5 < (uint32_t)0x20) return ret(v26);
            if ((uint32_t)call(f_003A78A0, 0x283E48, i32(self + 0xA5C)) >= (uint32_t)(v25 - 1)) {
                v59 = i32(self + 0x1C);
                goto L283EAC;
            }
            length2 = call(f_003A78A0, 0x283E60, i32(self + 0xA5C));
            v104 = i32(self + 0x258);
            v105 = length2 + 1;
            v108 = i32(self + 0xA5C);
            if (v104 < v105) {
                for (;;) {
                    v109 = v108 + v105;
                    --v105;
                    i8(v109) = u8(v109 - 1);
                    v104 = i32(self + 0x258);
                    v108 = i32(self + 0xA5C);
                    if (v104 >= v105) break;
                }
            }
            i8(v108 + v104) = v5;
            i32(self + 0x258) = v104 + 1;
L283EA8:
            v59 = i32(self + 0x1C);
L283EAC:
            if (v59 == 0) goto L283EB8;
        }
L283EB4:
        i32(self + 0x23C) = 1;
L283EB8:
        v26 = 1;
    } else {
        v26 = 0;
    }
    return ret(v26);
}
DECOMP_PORT(00283BC0, 0)

// CDetectLeftUp
static void decomp_00283ED8(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    call(f_001AA230, 0x283EF8);
    call(f_003A778C, 0x283F0C, 0x4A1B68, self + 0x25C);
    int32_t v20 = i32(self + 0x274);
    i32(frame.sp + 8) = 0x4114B8 /* "Set Control" */;
    i32(frame.sp + 4) = 3;
    i32(frame.sp + 0xC) = 0x80;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 3;
    i32(frame.sp + 0x1C) = v20;
    i32(frame.sp + 0x20) = 0x80;
    i32(frame.sp + 0x24) = 0;
    int32_t v32 = i32(self + 0x278);
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x34) = -1;
    i32(frame.sp + 0x4C) = 0x1B;
    i32(frame.sp) = 0x4114B0 /* "title" */;
    i32(frame.sp + 0x14) = 0x4114C8 /* "message" */;
    i32(frame.sp + 0x28) = 0x4114D0;
    i32(frame.sp + 0x40) = 6;
    i32(frame.sp + 0x3C) = 0x411320;
    i32(frame.sp + 0x48) = -1;
    i32(frame.sp + 0x44) = 0;
    i32(0x4A1B80) = v32;
    uint64_t v44 = u64(0x4A1B50);
    int32_t v45 = i32(0x4A1B58);
    u64(frame.sp + 0x50) = u64(0x4A1B48);
    u64(frame.sp + 0x58) = v44;
    i32(frame.sp + 0x60) = v45;
    call(f_003A5FD0, 0x283FF0, frame.sp + 0x90, 0, 0x14);
    i32(frame.sp + 0x90) = 0x4114D8 /* "cancel.lyt" */;
    i32(frame.sp + 0x98) = 0x28DF68;
    i32(frame.sp + 0x94) = frame.sp;
    u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
    i32(frame.sp + 0x80) = i32(frame.sp + 0xA0);
    if (call(f_00270C10, 0x284048, frame.sp + 0x70, -999, -999, 1) == -2) {
        call(f_003A778C, 0x28405C, self + 0x25C, 0x4A1B68);
        call(f_002800C0, 0x284064, self);
    }
    call(f_0027DD98, 0x28406C);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(00283ED8, 0)

// SliderInit
static void decomp_00284098(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v25 = g;
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x284100, self, b, c, b + d, c + e, 0);
    int32_t v37 = call(f_00273758, 0x284108);
    int32_t v40 = (int32_t)((uint32_t)v25 >> 0x1F);
    slider::lowest(self) = x0;
    slider::highest(self) = x1;
    if (v25 < 0) v25 = 0 - v25;
    slider::value(self) = f;
    slider::is_held(self) = 0;
    slider::steps(self) = v25;
    widget::animation(self) = v37;
    widget::kind(self) = 0x412280;
    slider::runs_down(self) = v40;
    slider::bar_picture(self) = call(f_00349078, 0x284148, 0x4114E8 /* "slider1.img" */);
    int32_t v50 = call(f_00349078, 0x284158, 0x4114F8 /* "slider2.img" */);
    int32_t v53 = widget::left(self);
    int32_t v54 = widget::top(self);
    int32_t v57 = widget::right(self) - v53;
    int32_t v59 = widget::bottom(self) - v54;
    slider::bar_width(self) = v57;
    slider::bar_height(self) = v59;
    slider::thumb_picture(self) = v50;
    slider::bar_left(self) = v53;
    slider::bar_top(self) = v54;
    int32_t v60 = call(f_0034A080, 0x28418C, slider::bar_picture(self));
    widget::right(self) = widget::left(self) + v57 - 1;
    widget::bottom(self) = widget::top(self) + (v60 >= v59 ? v60 : v59);
    int32_t v73 = call(f_0012E7D0, 0x2841C0, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v84 = self + widget::watched_count(self) * 0x10;
    i32(v84 + 0x40) = 4;
    i32(v84 + 0x38) = f;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v73;
    call(f_003A5E1C, 0x284208, v73, f, 4);
    i32(self + 0x27C) = 0;
    widget::watched_count(self) = widget::watched_count(self) + 1;
    i32(self + 0x280) = call(f_0028BA68, 0x284224, b, c);
    return ret(self);
}
DECOMP_PORT(00284098, 0)

// SliderKeyDown
static void decomp_00284260(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v4 = i32(self + 0x27C);
    int32_t v6 = b & 0xFFFF;
    if (v4 == 0) {
        v10 = 0;
    } else {
        v10 = 0;
        if (i32(self + 0x280) == i32(v4)) {
            int32_t v11 = slider::value(self);
            Num r13 = f32(v11);
            if (v6 == 0x126) {
                int32_t v105 = widget::window(self);
                v10 = 0;
                if (window::item_count(v105) >= 2) {
                    call(f_0027EE68, 0x284470, v105);
                    v10 = 1;
                }
            } else {
                if (v6 >= 0x127) {
                    if (v6 == 0x127) {
                        Num r69 = slider::lowest(self);
                        Num r71 = slider::highest(self);
                        Num r73 = to_float(slider::steps(self) - 1);
                        Num r78 = r71 - r69;
                        Num r89 = r69 + to_float(to_int((r13 - r69) * r73 / r78 + 0.005f) + 1) * r78 / r73;
                        if (r89 < r69) r89 = r69;
                        if (r71 < r89) r89 = r71;
                        f32(v11) = r89;
                        if (!(abs(r89 - r13) <= 1.1920929e-07f)) {
                            v10 = 1;
                        } else {
                            call(f_0027FB48, 0x284388);
                            v10 = 1;
                        }
                    } else {
                        v10 = 0;
                        if (v6 == 0x128) {
                            int32_t v61 = widget::window(self);
                            v10 = 0;
                            if (window::item_count(v61) >= 2) {
                                call(f_0027EF38, 0x284494, v61);
                                v10 = 1;
                            }
                        }
                    }
                } else {
                    v10 = 0;
                    if (v6 == 0x125) {
                        Num r20 = slider::lowest(self);
                        Num r22 = slider::highest(self);
                        Num r24 = to_float(slider::steps(self) - 1);
                        Num r29 = r22 - r20;
                        Num r40 = r20 + to_float(to_int((r13 - r20) * r24 / r29 + 0.005f) - 1) * r29 / r24;
                        if (r40 < r20) r40 = r20;
                        if (r22 < r40) r40 = r22;
                        f32(v11) = r40;
                        if (!(abs(r40 - r13) <= 1.1920929e-07f)) {
                            v10 = 1;
                        } else {
                            call(f_0027FB48, 0x28444C);
                            v10 = 1;
                        }
                    }
                }
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00284260, 0)

// SliderDrawOnCanvas
static void decomp_002844B0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    call(f_00348C40, 0x2844E4, b);
    call_at(i32(widget::kind(self) + 0x74), 0x2844F4, self);
    if (i32(self + 0x27C) == 0) {
        v42 = widget::kind(self);
    } else {
        v42 = widget::kind(self);
    }
    call_at(i32(v42 + 0x74), 0x284560, self);
    call(f_0028BAF8, 0x28457C, b, slider::bar_picture(self));
    return tail(frame, f_0028BAF8, b, slider::thumb_picture(self));
}
DECOMP_PORT(002844B0, 0)

// SliderDraw
static void decomp_002845C0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v37;
    int32_t v16 = 0;
    int32_t v17 = call_at(i32(widget::kind(self) + 0x74), 0x2845FC, self);
    Num r22 = slider::lowest(self);
    Num r25 = f32(slider::value(self));
    Num r26 = slider::highest(self);
    int32_t v28 = i32(self + 0x27C);
    if (v28 == 0) {
        v37 = widget::kind(self);
    } else {
        v16 = i32(v28) == i32(self + 0x280);
        v37 = widget::kind(self);
    }
    Num r46 = to_float(call_at(i32(v37 + 0x74), 0x284664, self));
    int32_t v49 = draw_state::screen_width();
    int32_t v50 = draw_state::screen_height();
    int32_t v53 = widget::top(self);
    Num r65 = to_float(widget::left(self) - ((v49 + (int32_t)((uint32_t)v49 >> 0x1F)) >> 1));
    Num r68 = to_float(widget::bottom(self) - v53);
    Num r71 = to_float(((v50 + (int32_t)((uint32_t)v50 >> 0x1F)) >> 1) - v53);
    call(f_0034A0C8, 0x2846F4, slider::bar_picture(self), v16, r65, r71, Num(0.0f), r46, r68);
    Num r80 = to_float(to_int((r25 - r22) * to_float(v17 - 0xB) / (r26 - r22)));
    int32_t v84 = slider::thumb_picture(self);
    f32(frame.sp) = 1.0f;
    return ret(call(f_003492D0, 0x284734, v84, v16, r65, r71, Num(0.0f), r80, r68, Num(0.0f), Num(0.0f), Num(r80 / r46)));
}
DECOMP_PORT(002845C0, 0)

// SimpleSliderDestroy
static void decomp_00284760(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412200;
    call(f_00349288, 0x28478C, i32(self + 0x254));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00284760, 0)

// SimpleSliderDraw
static void decomp_002847A8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    Num r130;
    int32_t v134;
    Num r17;
    int32_t v18;
    int32_t v21;
    int32_t v23;
    Num r35;
    int32_t v38;
    int32_t v39;
    Num r42;
    Num r43;
    int32_t v50;
    int32_t v60;
    int32_t v63;
    int32_t v69;
    int32_t v72;
    int32_t v78;
    int32_t v85;
    int32_t v87;
    int32_t v95;
    Num r104;
    int32_t v105;
    Num r108;
    int32_t v114;
    r17 = 1.0f;
    v18 = i32(self + 0x24C);
    if (v18 != 0) r17 = f32(v18);
    v21 = widget::left(self);
    v23 = widget::top(self);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    call(f_002979A8, 0x284814, frame.sp + 0x10, frame.sp + 0x14, v21, v23);
    r35 = to_float(call_at(i32(widget::kind(self) + 0x74), 0x284824, self));
    v38 = 0;
    v39 = i32(self + 0x258);
    r42 = to_float(widget::bottom(self) - widget::top(self));
    r43 = r35 * r17;
    if (v39 != 0) v38 = i32(v39) == i32(self + 0x25C);
    v50 = i32(self + 0x254);
    f32(frame.sp) = 1.0f;
    call(f_003492D0, 0x284898, v50, v38, Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), Num(0.0f), r43, r42, Num(0.0f), Num(0.0f), r17);
    v60 = 0;
    v63 = call(f_002694B8, 0x2848A8, 0, 2);
    v69 = call(f_002694B8, 0x2848B8, 1, 2);
    v72 = i32(self + 0x258);
    if (v72 != 0) {
        v60 = i32(self + 0x25C) == i32(v72);
        if (v60 != 0) {
            v78 = i32(self + 0x260);
            v85 = v78 + 0xFA >= call(f_00337718, 0x2848E8) ? 2 : 1;
            goto L2848FC;
        }
    }
    v85 = 0;
L2848FC:
    if (v60 == 0) {
        v95 = 0;
    } else {
        v87 = i32(self + 0x264);
        v95 = v87 + 0xFA >= call(f_00337718, 0x284914) ? 2 : 1;
    }
    r104 = f32(frame.sp + 0x14) - r42 * 0.5f;
    v105 = call(f_0034A098, 0x284948, v63);
    r108 = f32(frame.sp + 0x10);
    v114 = call(f_0034A080, 0x284968, v63);
    call(f_003492A8, 0x284998, v63, v85, Num(r108 - 16.0f - to_float(v105)), Num(r104 + to_float(((int32_t)((uint32_t)v114 >> 0x1F) + v114) >> 1)), Num(0.0f));
    r130 = f32(frame.sp + 0x10);
    v134 = call(f_0034A080, 0x2849AC, v69);
    return ret(call(f_003492A8, 0x2849DC, v69, v95, Num(r130 + 16.0f + r35), Num(r104 + to_float(((int32_t)((uint32_t)v134 >> 0x1F) + v134) >> 1)), Num(0.0f)));
}
DECOMP_PORT(002847A8, 0)

// SimpleSliderKeyDown
static void decomp_00284A18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t v6 = i32(self + 0x258);
    int32_t v8 = b & 0xFFFF;
    if (v6 == 0) {
        v12 = 0;
    } else {
        v12 = 0;
        if (i32(v6) == i32(self + 0x25C)) {
            if (v8 == 0x126) {
                int32_t v51 = widget::window(self);
                v12 = 0;
                if (window::item_count(v51) >= 2) {
                    call(f_0027EE68, 0x284B04, v51);
                    v12 = 1;
                }
            } else {
                if (v8 >= 0x127) {
                    if (v8 != 0x127) {
                        v12 = 0;
                        if (v8 != 0x128) return ret(v12);
                        int32_t v34 = widget::window(self);
                        v12 = 0;
                        if (window::item_count(v34) < 2) return ret(v12);
                        call(f_0027EF38, 0x284B28, v34);
                        v12 = 1;
                        return ret(v12);
                    }
                    int32_t v41 = call(f_00337718, 0x284A8C);
                    int32_t v44 = i32(self + 0x24C);
                    i32(self + 0x264) = v41;
                    if (v44 != 0) f32(v44) = min(1.0f, f32(v44) + f32(self + 0x250));
                } else {
                    v12 = 0;
                    if (v8 != 0x125) return ret(v12);
                    int32_t v20 = call(f_00337718, 0x284AC0);
                    int32_t v23 = i32(self + 0x24C);
                    i32(self + 0x260) = v20;
                    if (v23 != 0) f32(v23) = max(0.0f, f32(v23) - f32(self + 0x250));
                }
                v12 = 1;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(00284A18, 0)

// IntSliderDestroy
static void decomp_00284B50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412080;
    call(f_00349288, 0x284B7C, i32(self + 0x250));
    call(f_00349288, 0x284B84, i32(self + 0x254));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00284B50, 0)

// IntSliderKeyDown
static void decomp_00284BA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v4 = i32(self + 0x264);
    int32_t v6 = b & 0xFFFF;
    if (v4 == 0) {
        v10 = 0;
    } else {
        v10 = 0;
        if (i32(self + 0x268) == i32(v4)) {
            if (v6 == 0x126) {
                int32_t v49 = widget::window(self);
                v10 = 0;
                if (window::item_count(v49) < 2) return ret(v10);
                call(f_0027EE68, 0x284C84, v49);
            } else if (v6 >= 0x127) {
                if (v6 != 0x127) {
                    v10 = 0;
                    if (v6 != 0x128) return ret(v10);
                    int32_t v32 = widget::window(self);
                    v10 = 0;
                    if (window::item_count(v32) < 2) return ret(v10);
                    call(f_0027EF38, 0x284CA8, v32);
                    v10 = 1;
                    return ret(v10);
                }
                int32_t v39 = i32(self + 0x24C);
                int32_t v41 = i32(v39);
                if (v41 >= i32(self + 0x25C) - 1) {
                    call(f_0027FB48, 0x284C30);
                    v10 = 1;
                    return ret(v10);
                }
                i32(v39) = v41 + 1;
            } else {
                v10 = 0;
                if (v6 != 0x125) return ret(v10);
                int32_t v18 = i32(self + 0x24C);
                int32_t v20 = i32(v18);
                if (i32(self + 0x258) >= v20) {
                    call(f_0027FB48, 0x284C60);
                    v10 = 1;
                    return ret(v10);
                }
                i32(v18) = v20 - 1;
            }
            v10 = 1;
        }
    }
    return ret(v10);
}
DECOMP_PORT(00284BA0, 0)

// IntSliderDrawOnCanvas
static void decomp_00284CC0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v43;
    call(f_00348C40, 0x284CF4, b);
    call_at(i32(widget::kind(self) + 0x74), 0x284D04, self);
    int32_t v25 = i32(self + 0x24C);
    int32_t v27 = i32(self + 0x258);
    int32_t v31 = i32(self + 0x264);
    if (v31 == 0) {
        v43 = widget::kind(self);
    } else {
        v43 = widget::kind(self);
    }
    call_at(i32(v43 + 0x74), 0x284D64, self, v25, v27, v31);
    call(f_0028BAF8, 0x284D80, b, i32(self + 0x250));
    return tail(frame, f_0028BAF8, b, i32(self + 0x254));
}
DECOMP_PORT(00284CC0, 0)

// IntSliderDraw
static void decomp_00284DC8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v16 = 0;
    int32_t v17 = call_at(i32(widget::kind(self) + 0x74), 0x284E04, self);
    int32_t v22 = i32(self + 0x258);
    int32_t v23 = i32(i32(self + 0x24C));
    int32_t v24 = i32(self + 0x25C);
    int32_t v26 = i32(self + 0x264);
    if (v26 != 0) v16 = i32(v26) == i32(self + 0x268);
    int32_t v40 = draw_state::screen_width();
    int32_t v41 = draw_state::screen_height();
    int32_t v49 = widget::top(self);
    int32_t v50 = widget::kind(self);
    int32_t v52 = widget::left(self) - ((v40 + (int32_t)((uint32_t)v40 >> 0x1F)) >> 1);
    Num r57 = to_float(v52);
    Num r59 = to_float(((v41 + (int32_t)((uint32_t)v41 >> 0x1F)) >> 1) - v49);
    int32_t v62 = call_at(i32(v50 + 0x74), 0x284EB8, self, v50, v52, v49);
    int32_t v69 = call(f_0034A080, 0x284ED0, i32(self + 0x250));
    call(f_0034A0C8, 0x284EF8, i32(self + 0x250), v16, r57, r59, Num(0.0f), Num(to_float(v62)), Num(to_float(v69)));
    int32_t v88 = call(f_0034A080, 0x284F10, i32(self + 0x254));
    return tail(frame, f_0034A0C8, i32(self + 0x254), v16, Num(r57 + 5.0f), Num(r59 - 5.0f), Num(0.0f), Num(to_float(quotient((v17 - 0xB) * (v23 - v22), v24 - v22 - 1))), Num(to_float(v88)));
}
DECOMP_PORT(00284DC8, 0)

// ColourWidgetDrawOnCanvas
static void decomp_00284F60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x284F78, b);
    return tail(frame, f_00342778, i32(self + 0x24C), widget::left(self), widget::top(self));
}
DECOMP_PORT(00284F60, 0)
