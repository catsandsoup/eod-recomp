// What a widget says when something changed in it.
// Files: HGSlider.img, HGTab.img, uifnt.gtx.
// Names it looks up (settings, widgets, parts): multi_vlist, Foo.
// Memory it takes, bytes: "WidgetNotify::old_data" 4.
// Called by: widgets, ui_loading, ui_layout, widgets_more, ui_lists_more, widgets_scroll, ui_windows, ui_style.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/widget.h"

extern "C" {
void f_0012DC30(void), f_0012E7D0(void), f_001348F0(void), f_0020B198(void), f_0020B328(void), f_0020B6B8(void), f_0020B740(void);
void f_0020B790(void), f_0020B800(void), f_0020B870(void), f_002694B8(void), f_002718F8(void), f_00273758(void), f_00274348(void);
void f_00274668(void), f_0027B7E8(void), f_0027E798(void), f_0027E888(void), f_0027ED20(void), f_0027F010(void), f_0027F090(void);
void f_0027F1A8(void), f_0027F950(void), f_0027FB88(void), f_0027FC80(void), f_0027FD30(void), f_002800C0(void), f_00282F58(void);
void f_002862C8(void), f_00286E18(void), f_0028BA68(void), f_0028D3D8(void), f_0028E788(void), f_0028EB90(void), f_0028F1B8(void);
void f_0028F4D0(void), f_0028F7D0(void), f_0028F978(void), f_00291238(void), f_00291258(void), f_00291290(void), f_002912F8(void);
void f_002913C0(void), f_002918E8(void), f_00291D30(void), f_00291E80(void), f_00292148(void), f_00292158(void), f_002921D8(void);
void f_00292308(void), f_00292D80(void), f_00292F20(void), f_002934F0(void), f_002941D0(void), f_00294798(void), f_00294D40(void);
void f_00294D68(void), f_00295370(void), f_002955B0(void), f_00298900(void), f_0029B2C0(void), f_0029B2C8(void), f_0029B2D0(void);
void f_0029C778(void), f_00335298(void), f_00347828(void), f_00348660(void), f_003486A0(void), f_003486B8(void), f_00348C40(void);
void f_00349078(void), f_00349288(void), f_00349FC0(void), f_0034A080(void), f_0034A098(void), f_0034A0B0(void), f_003A3CC8(void);
void f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A74B8(void), f_003A7648(void), f_003A778C(void), f_003A78A0(void);
void f_003A7C70(void), f_003A7E80(void);
}

using namespace decomp_lang;

// MultiInit
static void decomp_0028E920(void) {
    Frame frame(0xA0);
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
    int32_t v60;
    int32_t v19 = e;
    widget::kind(self) = 0x413380;
    int32_t v33 = i32(frame.sp + 0xA0);
    call(f_002912F8, 0x28E98C, self, b, c, b, c, 0);
    int32_t v37 = call(f_00273758, 0x28E994);
    i32(self + 0x258) = f;
    i32(self + 0x264) = g;
    i32(self + 0x268) = h;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    i32(self + 0x25C) = d;
    i32(self + 0x260) = 0;
    widget::animation(self) = v37;
    widget::kind(self) = 0x412590;
    i32(self + 0x26C) = v33;
    call(f_00274668, 0x28E9D0, v19);
    int32_t v47 = call(f_00274668, 0x28E9D8, v19);
    i32(self + 0x2C0) = call(f_0012E7D0, 0x28E9E8, v47 * 4, 0x411430 /* "multi_vlist" */);
    if (i8(v19) == 0) {
        v58 = self + 0x38;
        v59 = self + 0x40;
        v60 = self + 0x44;
    } else {
        v58 = self + 0x38;
        v59 = self + 0x40;
        v60 = self + 0x44;
        int32_t v61 = i32(self + 0x260);
        for (;;) {
            i32(v61 * 4 + i32(self + 0x2C0)) = v19;
            i32(self + 0x260) = v61 + 1;
            v19 = v19 + call(f_003A78A0, 0x28EA28, v19) + 1;
            if (i8(v19) == 0) break;
            v61 = i32(self + 0x260);
        }
    }
    int32_t v75 = call(f_0012E7D0, 0x28EA60, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v86 = widget::watched_count(self) * 0x10;
    i32(v59 + v86) = 4;
    i32(v58 + v86) = d;
    i32(v60 + widget::watched_count(self) * 0x10) = v75;
    call(f_003A5E1C, 0x28EAAC, v75, d, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    call(f_0028E788, 0x28EAC0, self);
    i32(self + 0x2C4) = 0;
    i32(self + 0x2C8) = call(f_0028BA68, 0x28EAD0, b, c);
    return ret(self);
}
DECOMP_PORT(0028E920, 0)

// IntNumericWatchedChanged
static void decomp_0028EB08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_003A7068, 0x28EB5C, self + 0x26C, i32(self + 0x268), to_int(to_float(i32(i32(self + 0x264))) * f32(self + 0x25C) + f32(self + 0x260) + 0.5f));
    call(f_001348F0, 0x28EB64, self + 0x26C);
    call(f_002800C0, 0x28EB6C, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028EB08, 0)

// IntNumericTakeText
static void decomp_0028EB90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_003A7068, 0x28EBE4, self + 0x26C, i32(self + 0x268), to_int(to_float(i32(i32(self + 0x264))) * f32(self + 0x25C) + f32(self + 0x260) + 0.5f));
    call(f_001348F0, 0x28EBEC, self + 0x26C);
    call(f_002800C0, 0x28EBF4, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028EB90, kDiffNoResult)

// IntNumericInit
static void decomp_0028EC18(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28EC70, self, b, c, b, c, 0);
    int32_t v33 = call(f_00273758, 0x28EC78);
    i32(self + 0x258) = f;
    f32(self + 0x25C) = x0;
    f32(self + 0x260) = x1;
    i32(self + 0x268) = e;
    i32(self + 0x264) = d;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    i8(self + 0x26C) = 0;
    widget::animation(self) = v33;
    widget::kind(self) = 0x4126A0;
    int32_t v41 = call(f_0012E7D0, 0x28ECBC, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v52 = self + widget::watched_count(self) * 0x10;
    i32(v52 + 0x40) = 4;
    i32(v52 + 0x38) = d;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v41;
    call(f_003A5E1C, 0x28ED04, v41, d, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    call(f_0028EB90, 0x28ED18, self);
    return ret(self);
}
DECOMP_PORT(0028EC18, 0)

// SpinSldrLeftUp
static void decomp_0028ED48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(widget::kind(self) + 0x48), 0x28ED68, self);
    i32(self + 0x24C) = 0;
    return ret(v9);
}
DECOMP_PORT(0028ED48, 0)

// SpinSldrMouseMove
static void decomp_0028ED80(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x24C);
    if (v4 != 0) v4 = call_at(i32(widget::kind(self) + 0x38), 0x28EDA4, self);
    return ret(v4);
}
DECOMP_PORT(0028ED80, 0)

// SpinSldrLeftDown
static void decomp_0028EDB0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v71;
    int32_t v41;
    if (i32(self + 0x24C) == 0) {
        int32_t v14 = i32(self + 0x250);
        i32(self + 0x24C) = 1;
        f32(self + 0x260) = call_f_at(i32(i32(v14) + 0x24), 0x28EDF8, v14, b, c);
    }
    int32_t v22 = widget::left(self);
    if (b < v22 - 0x20) {
        v41 = i32(self + 0x250);
    } else if (c < widget::top(self) - 0x20) {
        v41 = i32(self + 0x250);
    } else if (v22 + call_at(i32(widget::kind(self) + 0x74), 0x28EE34, self) + 0x20 < b) {
        v41 = i32(self + 0x250);
    } else {
        if (widget::bottom(self) + 0x20 >= c) {
            int32_t v46 = widget::left(self);
            int32_t v47 = call_at(i32(widget::kind(self) + 0x74), 0x28EE88, self);
            int32_t v50 = i32(self + 0x25C);
            int32_t v52 = i32(self + 0x250);
            int32_t v54 = (int32_t)((uint32_t)v50 >> 0x1F);
            v71 = call_at(i32(i32(v52) + 0x28), 0x28EEE4, v52, v54, Num(max(0.0f, min(to_float(b - v46 - ((v50 + v54) >> 1)) / to_float(v47 - v50), 1.0f))));
            return ret(v71);
        }
        v41 = i32(self + 0x250);
    }
    v71 = call_at(i32(i32(v41) + 0x28), 0x28EE70, v41, Num(f32(self + 0x260)));
    return ret(v71);
}
DECOMP_PORT(0028EDB0, 0)

// SpinSldrDrawOnCanvas
static void decomp_0028EF00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x28EF18, b);
    int32_t v11 = i32(self + 0x250);
    call_at(i32(i32(v11) + 0x24), 0x28EF2C, v11);
    return ret(call_at(i32(widget::kind(self) + 0x74), 0x28EF3C, self));
}
DECOMP_PORT(0028EF00, 0)

// SpinSldrInit
static void decomp_0028EF50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28EF88, self, b, c, b + d, c + e, 0);
    widget::animation(self) = call(f_00273758, 0x28EF90);
    i32(self + 0x24C) = 0;
    widget::kind(self) = 0x412728;
    i32(self + 0x250) = f;
    call_at(i32(i32(f) + 0xC), 0x28EFC0, f, frame.sp, frame.sp + 4);
    int32_t v36 = i32(frame.sp + 4);
    if (v36 > 0) {
        int32_t v38 = i32(frame.sp);
        int32_t v41 = call(f_0012E7D0, 0x28EFDC, v36, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
        int32_t v52 = self + widget::watched_count(self) * 0x10;
        i32(v52 + 0x40) = v36;
        i32(v52 + 0x38) = v38;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v41;
        call(f_003A5E1C, 0x28F024, v41, v38, v36);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    i32(self + 0x254) = call(f_00349078, 0x28F03C, 0x411410 /* "HGSlider.img" */);
    int32_t v69 = call(f_00349078, 0x28F04C, 0x411420 /* "HGTab.img" */);
    i32(self + 0x258) = v69;
    i32(self + 0x25C) = call(f_0034A098, 0x28F058, v69);
    f32(self + 0x260) = -1.0f;
    return ret(self);
}
DECOMP_PORT(0028EF50, 0)

// SpinArrowPressed
static void decomp_0028F088(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v5 = i32(self + 0x25C);
    if (i32(self + 0x260) <= 0) {
        v9 = call_at(i32(i32(v5) + 0x18), 0x28F0C4, v5);
    } else {
        v9 = call_at(i32(i32(v5) + 0x14), 0x28F0AC, v5);
    }
    return ret(v9);
}
DECOMP_PORT(0028F088, 0)

// SpinArrowInit
static void decomp_0028F0D0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v23 = call(f_0034A098, 0x28F114, d);
    int32_t v28 = call(f_0034A080, 0x28F120, d);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28F148, self, b, c, b + v23, c + v28, 0);
    widget::animation(self) = call(f_00273758, 0x28F150);
    i32(self + 0x258) = d;
    i32(self + 0x260) = e;
    i32(self + 0x25C) = f;
    f32(self + 0x254) = 0.3f;
    widget::kind(self) = 0x4127A8;
    i32(self + 0x24C) = 0;
    i32(self + 0x250) = 0;
    return ret(self);
}
DECOMP_PORT(0028F0D0, 0)

// SpinTextGetTextState
static void decomp_0028F1B0(void) {
    return ret(0);
}
DECOMP_PORT(0028F1B0, 0)

// SpinTextTakeText
static void decomp_0028F1B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x2AC);
    call_at(i32(i32(v7) + 0x10), 0x28F1E0, v7, self + 0x25C, 0x50);
    call(f_002800C0, 0x28F1E8, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028F1B8, 0)

// SpinTextAdded
static void decomp_0028F208(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28F228);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28F244, widget::window(self), i32(self + 0x2B4), self);
        i32(self + 0x2B0) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28F25C, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28F2A4, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028F208, 0)

// SpinTextInit
static void decomp_0028F2D0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    widget::kind(self) = 0x413380;
    int32_t v33 = i32(frame.sp + 0xB8);
    call(f_002912F8, 0x28F33C, self, b, c, b, c, 0);
    int32_t v37 = call(f_00273758, 0x28F344);
    i32(self + 0x258) = e;
    i32(self + 0x2C0) = h;
    widget::kind(self) = 0x412828;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    i32(self + 0x2AC) = d;
    i32(self + 0x2B8) = f;
    i32(self + 0x2BC) = g;
    widget::animation(self) = v37;
    i32(self + 0x2D0) = i32(frame.sp + 0xB0);
    if (v33 != 1) {
        i32(self + 0x2D4) = 1;
    } else {
        i32(self + 0x2D4) = 0;
    }
    i32(self + 0x2C4) = f;
    i32(self + 0x2CC) = 8;
    int32_t v47 = call(f_002694B8, 0x28F3A8, 1, 2);
    int32_t v51 = call(f_0034A098, 0x28F3B0, v47);
    int32_t v57 = call(f_00292D80, 0x28F3C0, i32(self + 0x2CC), i32(frame.sp + 0xB0));
    int32_t v60 = i32(d);
    i32(self + 0x2D8) = 0;
    int32_t v63 = i32(v60 + 0xC);
    i32(self + 0x2C8) = g + v51 - v57;
    call_at(v63, 0x28F3E8, d, frame.sp, frame.sp + 4);
    int32_t v71 = i32(frame.sp + 4);
    if (v71 > 0) {
        int32_t v73 = i32(frame.sp);
        int32_t v76 = call(f_0012E7D0, 0x28F404, v71, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
        int32_t v87 = self + widget::watched_count(self) * 0x10;
        i32(v87 + 0x40) = v71;
        i32(v87 + 0x38) = v73;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v76;
        call(f_003A5E1C, 0x28F44C, v76, v73, v71);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    call(f_0028F1B8, 0x28F460, self);
    i32(self + 0x2B0) = 0;
    i32(self + 0x2B4) = call(f_0028BA68, 0x28F470, b, c);
    return ret(self);
}
DECOMP_PORT(0028F2D0, 0)

// SpinCtlGetTextState
static void decomp_0028F4A8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x2B0);
    if (v1 != 0) return ret(i32(v1) == i32(self + 0x2B4));
    return ret(0);
}
DECOMP_PORT(0028F4A8, 0)

// SpinCtlTakeText
static void decomp_0028F4D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x2AC);
    call_at(i32(i32(v7) + 0x10), 0x28F4F8, v7, self + 0x25C, 0x50);
    call(f_002800C0, 0x28F500, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028F4D0, 0)

// SpinCtlAdded
static void decomp_0028F520(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28F540);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28F55C, widget::window(self), i32(self + 0x2B4), self);
        i32(self + 0x2B0) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28F574, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28F5BC, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028F520, 0)

// SpinCtlInit
static void decomp_0028F5E8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28F64C, self, b, c, b, c, 0);
    int32_t v35 = call(f_00273758, 0x28F654);
    i32(self + 0x2BC) = g;
    i32(self + 0x258) = e;
    widget::kind(self) = 0x4128B0;
    i32(self + 0x2B8) = f;
    int32_t v42 = i32(d);
    i32(self + 0x2C0) = h;
    int32_t v44 = i32(v42 + 0xC);
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    i32(self + 0x2AC) = d;
    widget::animation(self) = v35;
    call_at(v44, 0x28F69C, d, frame.sp, frame.sp + 4, v44);
    int32_t v49 = i32(frame.sp + 4);
    if (v49 > 0) {
        int32_t v51 = i32(frame.sp);
        int32_t v54 = call(f_0012E7D0, 0x28F6B8, v49, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
        int32_t v65 = self + widget::watched_count(self) * 0x10;
        i32(v65 + 0x40) = v49;
        i32(v65 + 0x38) = v51;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v54;
        call(f_003A5E1C, 0x28F700, v54, v51, v49);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    call(f_0028F4D0, 0x28F714, self);
    i32(self + 0x2B0) = 0;
    i32(self + 0x2B4) = call(f_0028BA68, 0x28F724, b, c);
    return ret(self);
}
DECOMP_PORT(0028F5E8, 0)

// NumericWatchedChanged
static void decomp_0028F758(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    uint64_t v14 = call_wide(f_003A3CC8, 0x28F78C, Num(f32(i32(self + 0x264)) * f32(self + 0x25C) + f32(self + 0x260)));
    call(f_003A7068, 0x28F79C, self + 0x26C, i32(self + 0x268), v14);
    call(f_001348F0, 0x28F7A4, self + 0x26C);
    call(f_002800C0, 0x28F7AC, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028F758, 0)

// NumericTakeText
static void decomp_0028F7D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    uint64_t v14 = call_wide(f_003A3CC8, 0x28F804, Num(f32(i32(self + 0x264)) * f32(self + 0x25C) + f32(self + 0x260)));
    call(f_003A7068, 0x28F814, self + 0x26C, i32(self + 0x268), v14);
    call(f_001348F0, 0x28F81C, self + 0x26C);
    call(f_002800C0, 0x28F824, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028F7D0, kDiffNoResult)

// NumericInit
static void decomp_0028F848(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28F8A0, self, b, c, b, c, 0);
    int32_t v33 = call(f_00273758, 0x28F8A8);
    i32(self + 0x258) = f;
    f32(self + 0x25C) = x0;
    f32(self + 0x260) = x1;
    i32(self + 0x268) = e;
    i32(self + 0x264) = d;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    i8(self + 0x26C) = 0;
    widget::animation(self) = v33;
    widget::kind(self) = 0x412938;
    int32_t v41 = call(f_0012E7D0, 0x28F8EC, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v52 = self + widget::watched_count(self) * 0x10;
    i32(v52 + 0x40) = 4;
    i32(v52 + 0x38) = d;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v41;
    call(f_003A5E1C, 0x28F934, v41, d, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    call(f_0028F7D0, 0x28F948, self);
    return ret(self);
}
DECOMP_PORT(0028F848, 0)

// StaticTextSetUp
static void decomp_0028F978(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v30;
    int32_t v10 = i32(frame.sp + 0x118);
    int32_t v19 = 0;
    i32(frame.sp + 0x50) = c;
    i32(self + 0x264) = e;
    i32(self + 0x258) = v10;
    i32(self + 0x25C) = d;
    i32(self + 0x260) = 0;
    if ((g & 4) == 0) {
        v30 = (g & 2) == 0 ? 0 : b;
    } else {
        v30 = (b + (int32_t)((uint32_t)b >> 0x1F)) >> 1;
    }
    if ((g & 0x60) == 0) {
        if ((g & 0x10) != 0) v19 = (v10 + (int32_t)((uint32_t)v10 >> 0x1F)) >> 1;
    } else {
        v19 = v10;
    }
    call(f_003A5FD0, 0x28FA30, frame.sp, 0, 0x48);
    i32(frame.sp + 0x28) = i32(frame.sp + 0x108);
    int32_t v50 = i32(frame.sp + 0x110);
    int32_t v51 = i32(frame.sp + 0x120);
    i32(frame.sp) = f;
    i32(frame.sp + 8) = g;
    i32(frame.sp + 0xC) = h;
    i32(frame.sp + 0x34) = v30;
    i32(frame.sp + 0x38) = v19;
    i32(frame.sp + 0x18) = v30;
    i32(frame.sp + 0x1C) = v19;
    f32(frame.sp + 4) = 1.0f;
    i32(frame.sp + 0x2C) = v50;
    i32(frame.sp + 0x30) = v51;
    i32(frame.sp + 0x10) = v50;
    i32(frame.sp + 0x14) = v51;
    int32_t v52 = call(f_002941D0, 0x28FA80, frame.sp);
    i32(self + 0x24C) = v52;
    int32_t v58 = call(f_00292F20, 0x28FA94, v52, 0x411408 /* "Foo" */);
    i32(self + 0x268) = (v58 + (int32_t)((uint32_t)(v58 - 0x17) >> 0x1F) - 0x17) >> 1;
    int32_t v68 = call(f_0012E7D0, 0x28FAB8, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + i32(self + 0x238) * 0x10 + 0x3C) = 0;
    int32_t v79 = self + i32(self + 0x238) * 0x10;
    i32(v79 + 0x40) = 4;
    i32(v79 + 0x38) = d + 0x24;
    i32(self + i32(self + 0x238) * 0x10 + 0x44) = v68;
    call(f_003A5E1C, 0x28FB00, v68, d + 0x24, 4);
    int32_t v87 = i32(frame.sp + 0x50);
    i32(self + 0x238) = i32(self + 0x238) + 1;
    return ret(call(f_00274348, 0x28FB20, d, quotient(v87, v10)));
}
DECOMP_PORT(0028F978, kDiffNoResult)

// ColumnInit
static void decomp_0028FB50(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self + 0x248) = 0x413380;
    int32_t v17 = i32(b + 8);
    int32_t v18 = i32(b + 0xC);
    call(f_002912F8, 0x28FBA4, self, v17, v18, v17 + i32(b + 0x14), v18 + i32(b + 0x18), i32(b + 0x10));
    Num r29 = f32(b + 0x1C);
    i32(self + 0x244) = i32(b + 0x8C);
    i32(self + 0x248) = 0x412AC0;
    int32_t v33 = i32(b + 0xA4);
    int32_t v35 = i32(b + 0x94);
    int32_t v37 = i32(b + 0x98);
    f32(frame.sp + 0x18) = bits(to_int(r29));
    int32_t v39 = i32(b + 0x84);
    int32_t v40 = i32(b + 0x90);
    int32_t v41 = i32(b + 0x14);
    int32_t v42 = i32(b + 0x18);
    int32_t v43 = i32(b + 4);
    i32(frame.sp) = v33;
    i32(frame.sp + 8) = v35;
    i32(frame.sp + 0x10) = v37;
    i32(frame.sp + 0x20) = v39;
    call(f_0028F978, 0x28FC08, self, v41, v42, c, d, b + 0x20, v43, v40);
    return ret(self);
}
DECOMP_PORT(0028FB50, 0)

// ColumnInit2
static void decomp_0028FC28(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    i32(self + 0x248) = 0x413380;
    int32_t v30 = i32(frame.sp + 0x100);
    uint64_t v31 = u64(frame.sp + 0xE8);
    uint64_t v32 = u64(frame.sp + 0xF0);
    uint64_t v33 = u64(frame.sp + 0xF8);
    call(f_002912F8, 0x28FC94, self, b, c, b + e, c + f, d);
    i32(self + 0x244) = call(f_00273758, 0x28FC9C);
    i32(self + 0x248) = 0x412AC0;
    i32(frame.sp) = (int32_t)v31;
    i32(frame.sp + 8) = (int32_t)v32;
    i32(frame.sp + 0x10) = (int32_t)v33;
    i32(frame.sp + 0x18) = v30;
    i32(frame.sp + 0x20) = 0;
    call(f_0028F978, 0x28FD04, self, e, f, g, h, i32(frame.sp + 0xD0), i32(frame.sp + 0xD8), (int32_t)u64(frame.sp + 0xE0));
    return ret(self);
}
DECOMP_PORT(0028FC28, 0)

// CustomTextInit2
static void decomp_0028FD38(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    widget::kind(self) = 0x413380;
    int32_t v32 = i32(frame.sp + 0xF8);
    uint64_t v33 = u64(frame.sp + 0xF0);
    call(f_002912F8, 0x28FDA4, self, b, c, b, c, d);
    int32_t v37 = call(f_00273758, 0x28FDAC);
    i32(self + 0x254) = d;
    i32(self + 0x258) = 8;
    i32(self + 0x25C) = e;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    widget::animation(self) = v37;
    widget::kind(self) = 0x412BC8;
    call(f_003A778C, 0x28FDDC, self + 0x270, e);
    i32(self + 0x26C) = 0;
    call(f_002800C0, 0x28FDE8, self);
    i32(self + 0x374) = (int32_t)((uint32_t)g >> 0x1F);
    widget::kind(self) = 0x412B40;
    call(f_003A5FD0, 0x28FE0C, frame.sp, 0, 0x48);
    int32_t v63 = (int32_t)h;
    int32_t v65 = (int32_t)v33;
    i32(frame.sp) = f;
    i32(frame.sp + 8) = g;
    i32(frame.sp + 0x2C) = v63;
    i32(frame.sp + 0x30) = v65;
    i32(frame.sp + 0xC) = v63;
    i32(frame.sp + 0x10) = v63;
    i32(frame.sp + 0x14) = v65;
    i32(frame.sp + 0x28) = v63;
    f32(frame.sp + 4) = to_float(v32);
    int32_t v67 = call(f_002941D0, 0x28FE54, frame.sp);
    i32(self + 0x370) = v67;
    call(f_00292148, 0x28FE64, self, v67);
    return ret(self);
}
DECOMP_PORT(0028FD38, 0)

// LineInit
static void decomp_0028FE98(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const uint64_t f = arg_pair(5);
    int32_t v24 = b + (0 < d ? d : 1);
    int32_t v25 = c + (0 < e ? e : 1);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28FF08, self, b, c, v24, v25, 0);
    widget::animation(self) = call(f_00273758, 0x28FF10);
    i32(self + 0x24C) = b;
    i32(self + 0x250) = c;
    i32(self + 0x254) = v24;
    i32(self + 0x258) = v25;
    u64(self + 0x260) = f;
    widget::kind(self) = 0x412A40;
    return ret(self);
}
DECOMP_PORT(0028FE98, 0)

// StaticTextGetTextState
static void decomp_0028FF60(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x26C);
    if (v1 == 0) return ret(0);
    return ret(i32(v1));
}
DECOMP_PORT(0028FF60, 0)

// StaticTextCheckWatched
static void decomp_0028FF80(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0027FD30, 0x28FF98, self);
    int32_t v13 = call(f_003A7648, 0x28FFA8, i32(self + 0x25C), self + 0x270);
    if (v13 != 0) {
        call(f_003A778C, 0x28FFBC, self + 0x270, i32(self + 0x25C));
        call(f_002800C0, 0x28FFC4, self);
        v13 = 1;
        if (widget::is_shown(self) != 0) widget::needs_draw(self) = v13;
    }
    return ret(v13);
}
DECOMP_PORT(0028FF80, 0)

// StaticTextInit
static void decomp_0028FFE8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x290034, self, b, c, b, c, g);
    int32_t v28 = call(f_00273758, 0x29003C);
    i32(self + 0x254) = g;
    i32(self + 0x258) = e;
    i32(self + 0x25C) = d;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    widget::animation(self) = v28;
    widget::kind(self) = 0x412BC8;
    call(f_003A778C, 0x29006C, self + 0x270, d);
    i32(self + 0x26C) = f;
    call(f_002800C0, 0x290078, self);
    return ret(self);
}
DECOMP_PORT(0028FFE8, 0)

// ScrollBtnPressed
static void decomp_002900A0(void) {
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v6;
    int32_t v7;
    int32_t v3 = i32(self + 0x260);
    if (i32(self + 0x25C) != 1) {
        v5 = i32(v3);
        v6 = i32(v3 + 4);
        v7 = i32(v3 + 8) - 1;
    } else {
        v5 = i32(v3);
        v6 = i32(v3 + 4);
        v7 = i32(v3 + 8) + 1;
    }
    i32(v3 + 8) = v7;
    int32_t v9 = v5 - v6;
    if (v9 < v7) i32(v3 + 8) = v9;
    int32_t v11 = i32(v3 + 8);
    if (v11 < 0) i32(v3 + 8) = 0;
    return ret(v11);
}
DECOMP_PORT(002900A0, 0)

// ScrollBtnInit
static void decomp_00290100(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v23 = call(f_0034A098, 0x290144, f);
    int32_t v28 = call(f_0034A080, 0x290150, f);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x290178, self, b, c, b + v23, c + v28, 0);
    widget::animation(self) = call(f_00273758, 0x290180);
    i32(self + 0x258) = f;
    i32(self + 0x25C) = e;
    i32(self + 0x260) = d;
    f32(self + 0x254) = 0.3f;
    widget::kind(self) = 0x412EE8;
    i32(self + 0x24C) = 0;
    i32(self + 0x250) = 0;
    return ret(self);
}
DECOMP_PORT(00290100, 0)

// IntArrowBtnPressed
static void decomp_002901E0(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x25C);
    int32_t v6 = i32(self + 0x260);
    int32_t v7 = i32(v2) + i32(self + 0x268);
    int32_t v8 = i32(self + 0x264);
    i32(v2) = v7;
    int32_t v10 = i32(self + 0x264);
    int32_t v13 = v8 - v6 == 2;
    if (v7 >= v10) {
        int32_t v14 = v10 - 1;
        if (v13 != 0) v14 = i32(self + 0x260);
        i32(v2) = v14;
    }
    int32_t v16 = i32(self + 0x260);
    int32_t v17 = i32(v2) < v16;
    if (v17 != 0) {
        if (v13 != 0) {
            int32_t v18 = i32(self + 0x264);
            i32(v2) = v18 - 1;
            return ret(v18 - 1);
        }
        i32(v2) = v16;
    }
    return ret(v17);
}
DECOMP_PORT(002901E0, 0)

// IntArrowBtnInit
static void decomp_00290260(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v29 = call(f_0034A098, 0x2902B4, h);
    int32_t v34 = call(f_0034A080, 0x2902C0, h);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x2902E8, self, b, c, b + v29, c + v34, 0);
    widget::animation(self) = call(f_00273758, 0x2902F0);
    i32(self + 0x258) = h;
    i32(self + 0x25C) = d;
    i32(self + 0x260) = e;
    i32(self + 0x264) = f;
    i32(self + 0x268) = g;
    f32(self + 0x254) = 0.3f;
    widget::kind(self) = 0x412F68;
    i32(self + 0x24C) = 0;
    i32(self + 0x250) = 0;
    return ret(self);
}
DECOMP_PORT(00290260, 0)

// ArrowBtnPressed
static void decomp_00290360(void) {
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x25C);
    Num r14 = (f32(self + 0x264) - f32(self + 0x260)) / to_float(i32(self + 0x268) - 1);
    int32_t v20 = to_int((f32(v9) + to_float(i32(self + 0x26C)) * r14) / r14 + 0.5f);
    Num r23 = to_float(v20) * r14;
    f32(v9) = r23;
    Num r24 = f32(self + 0x260);
    if (r23 < r24) f32(v9) = r24;
    Num r27 = f32(self + 0x264);
    Num r28 = f32(v9);
    if (r27 < r28) f32(v9) = r27;
    return ret_f(r28, v20);
}
DECOMP_PORT(00290360, kDiffFloatRet)

// ArrowBtnInit
static void decomp_00290408(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v32 = call(f_0034A098, 0x290464, g);
    int32_t v37 = call(f_0034A080, 0x290470, g);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x290498, self, b, c, b + v32, c + v37, 0);
    widget::animation(self) = call(f_00273758, 0x2904A0);
    i32(self + 0x258) = g;
    i32(self + 0x25C) = d;
    f32(self + 0x260) = x0;
    f32(self + 0x264) = x1;
    i32(self + 0x268) = e;
    i32(self + 0x26C) = f;
    f32(self + 0x254) = 0.3f;
    widget::kind(self) = 0x412FE8;
    i32(self + 0x24C) = 0;
    i32(self + 0x250) = 0;
    return ret(self);
}
DECOMP_PORT(00290408, 0)

// ArrowWidgetCheckWatched
static void decomp_00290518(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r12;
    int32_t v10 = i32(self + 0x24C);
    if (v10 != 0) {
        v10 = widget::is_hovered(self);
        if (v10 != 0) {
            call(f_002718F8, 0x290558);
            v10 = result();
            r12 = result_f();
            Num r15 = f32(self + 0x250) - r12;
            f32(self + 0x250) = r15;
            if (!(r15 < 0.0f)) return ret_f(r12, v10);
            int32_t v22 = 0xA;
            for (;;) {
                Num r23 = f32(self + 0x250);
                if (!(r23 < 0.0f)) break;
                --v22;
                int32_t v29 = i32(widget::kind(self) + 0x7C);
                f32(self + 0x250) = r23 + f32(self + 0x254);
                v10 = call_at(v29, 0x2905C0, self);
                f32(self + 0x254) = 1.0f / (1.0f / f32(self + 0x254) + 2.0f);
                if (v22 < 0) break;
            }
            r12 = f32(self + 0x254);
            f32(self + 0x250) = r12;
            return ret_f(r12, v10);
        }
    }
    r12 = 0.3f;
    i32(self + 0x250) = 0;
    f32(self + 0x254) = 0.3f;
    return ret_f(r12, v10);
}
DECOMP_PORT(00290518, kDiffFloatRet)

// ArrowWidgetDrawOnCanvas
static void decomp_00290618(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x290630, b);
    call(f_0034A0B0, 0x290638, i32(self + 0x258));
    int32_t v16 = call(f_0034A0B0, 0x290640, i32(self + 0x258));
    if (v16 > 0) v16 = call(f_0034A0B0, 0x290650, i32(self + 0x258));
    return ret(v16);
}
DECOMP_PORT(00290618, 0)

// ArrowWidgetInit
static void decomp_00290660(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v17 = call(f_0034A098, 0x290694, d);
    int32_t v22 = call(f_0034A080, 0x2906A0, d);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x2906C8, self, b, c, b + v17, c + v22, 0);
    widget::animation(self) = call(f_00273758, 0x2906D0);
    i32(self + 0x258) = d;
    widget::kind(self) = 0x413068;
    f32(self + 0x254) = 0.3f;
    i32(self + 0x24C) = 0;
    i32(self + 0x250) = 0;
    return ret_f(0.3f, self);
}
DECOMP_PORT(00290660, kDiffFloatRet)

// TabButtonKeyDown
static void decomp_00290720(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v8 = b & 0xFFFF;
    int32_t v9 = call(f_0027FB88, 0x29073C);
    if (i32(v9) == 0) {
        v17 = 0;
    } else if (v8 == 0x126) {
        call(f_0027F090, 0x290768, widget::window(self));
        v17 = 1;
    } else {
        v17 = 0;
        if (v8 == 0x128) {
            call(f_0027F1A8, 0x290778, widget::window(self));
            v17 = 1;
        }
    }
    return ret(v17);
}
DECOMP_PORT(00290720, 0)

// TabButtonDraw
static void decomp_00290798(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v7 = 0;
    int32_t v10 = call(f_00294D40, 0x2907BC);
    int32_t v13 = i32(self + 0x25C);
    uint64_t v15 = u64(v10 + 8);
    uint64_t v16 = u64(v10 + 0x10);
    uint64_t v17 = u64(v10 + 0x18);
    u64(frame.sp) = u64(v10);
    u64(frame.sp + 8) = v15;
    u64(frame.sp + 0x10) = v16;
    u64(frame.sp + 0x18) = v17;
    uint64_t v19 = u64(v10 + 0x28);
    uint64_t v20 = u64(v10 + 0x30);
    u64(frame.sp + 0x20) = u64(v10 + 0x20);
    u64(frame.sp + 0x28) = v19;
    u64(frame.sp + 0x30) = v20;
    if (v13 != 0) v7 = i32(v13) == i32(self + 0x260);
    int32_t v24 = call(f_0027FB88, 0x29084C);
    if (i32(v24) == 0) {
        Num r28 = f32(frame.sp + 0x30);
        if (v7 == 0) f32(frame.sp + 0x30) = r28 * 0.3f;
    }
    call(f_00294D68, 0x290880, frame.sp);
    int32_t v37 = widget::kind(self);
    int32_t v42 = i32(i32(self + 0x24C));
    int32_t v43 = call_at(i32(v37 + 0x74), 0x290898, self, v37);
    int32_t v46 = widget::kind(self);
    int32_t v48 = widget::bottom(self);
    int32_t v50 = widget::top(self);
    int32_t v54 = call_at(i32(v46 + 0x80), 0x2908B8, self, v46);
    call_at(i32(v42 + 0xC), 0x2908DC, i32(self + 0x24C), i32(self + 0x250), i32(self + 0x254), i32(self + 0x258), v43, v48 - v50, v54);
    return ret(call(f_00294798, 0x2908E4));
}
DECOMP_PORT(00290798, 0)

// TabButtonGetStill
static void decomp_00290900(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v5 = i32(self + 0x25C);
    int32_t v6 = 0;
    if (v5 != 0) v6 = i32(v5) == i32(self + 0x260);
    int32_t v10 = call(f_0027FB88, 0x290930);
    return ret(i32(v10) == 0 ? v6 : v6 | 2);
}
DECOMP_PORT(00290900, 0)

// TabButtonWatchedChanged
static void decomp_00290950(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v9 = i32(self + 0x260);
    if (i32(i32(self + 0x25C)) != v9) {
        Num r22 = 0.3f;
        int32_t v23 = widget::window(self);
        if (b == 2) r22 = 0.0f;
        call(f_0027E888, 0x2909C0, v23, v9, r22);
        v19 = widget::kind(self);
    } else {
        Num r14 = 0.3f;
        int32_t v15 = widget::window(self);
        if (b == 2) r14 = 0.0f;
        call(f_0027E798, 0x290998, v15, v9, r14);
        v19 = widget::kind(self);
    }
    return ret(call_at(i32(v19 + 0x7C), 0x2909D0, self));
}
DECOMP_PORT(00290950, 0)

// TabButtonInit
static void decomp_002909E0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v32;
    int32_t v36;
    int32_t v39;
    int32_t v40;
    call(f_0028D3D8, 0x290A28, self, b, c, 0, 0, 0, f);
    i32(self + 0x260) = d;
    i32(self + 0x25C) = e;
    widget::kind(self) = 0x412C50;
    if (e == 0) {
        v32 = self + 0x3C;
        v39 = self + 0x38;
        v36 = self + 0x40;
        v40 = self + 0x44;
    } else {
        v32 = self + 0x3C;
        int32_t v33 = call(f_0012E7D0, 0x290A54, 4, 0x411328 /* "WidgetNotify::old_data" */);
        v36 = self + 0x40;
        v39 = self + 0x38;
        v40 = self + 0x44;
        i32(v32 + widget::watched_count(self) * 0x10) = 0;
        int32_t v47 = widget::watched_count(self) * 0x10;
        i32(v36 + v47) = 4;
        i32(v39 + v47) = e;
        i32(v40 + widget::watched_count(self) * 0x10) = v33;
        call(f_003A5E1C, 0x290AAC, v33, e, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    int32_t v59 = call(f_0027FB88, 0x290AD8);
    int32_t v66 = call(f_0012E7D0, 0x290AEC, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(v32 + widget::watched_count(self) * 0x10) = 1;
    int32_t v76 = widget::watched_count(self) * 0x10;
    i32(v36 + v76) = 4;
    i32(v39 + v76) = v59;
    i32(v40 + widget::watched_count(self) * 0x10) = v66;
    call(f_003A5E1C, 0x290B34, v66, v59, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(self);
}
DECOMP_PORT(002909E0, 0)

// RadioButtonKeyDown
static void decomp_00290B70(void) {
    return ret(0);
}
DECOMP_PORT(00290B70, 0)

// RadioButtonInit
static void decomp_00290B78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    call(f_0028D3D8, 0x290BAC, self, b, c, 0, 0, 0, f);
    i32(self + 0x260) = d;
    i32(self + 0x25C) = e;
    widget::kind(self) = 0x412CD8;
    if (e != 0) {
        int32_t v28 = call(f_0012E7D0, 0x290BD8, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
        int32_t v39 = self + widget::watched_count(self) * 0x10;
        i32(v39 + 0x40) = 4;
        i32(v39 + 0x38) = e;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v28;
        call(f_003A5E1C, 0x290C20, v28, e, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(self);
}
DECOMP_PORT(00290B78, 0)

// BackWidgetClose
static void decomp_00290C48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002955B0, 0x290C60, i32(self + 0x24C));
    i32(self + 0x24C) = 0;
    return ret(v7);
}
DECOMP_PORT(00290C48, 0)

// BackWidgetOpen
static void decomp_00290C78(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x260) = 1;
    i32(self + 0x258) = 1;
    i32(self + 0x25C) = 1;
    f32(self + 0x254) = 30.0f;
    int32_t v14 = call(f_00295370, 0x290CBC, i32(self + 0x250), 1, 1, 1, Num(30.0f));
    i32(self + 0x24C) = v14;
    return ret(v14);
}
DECOMP_PORT(00290C78, 0)

// BackWidgetInit
static void decomp_00290CD0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x290D30, self, 0, 0, 0, 0, to_int(x0));
    widget::animation(self) = call(f_00273758, 0x290D38);
    i32(self + 0x250) = b;
    f32(self + 0x254) = x0;
    i32(self + 0x258) = c;
    i32(self + 0x25C) = d;
    i32(self + 0x260) = e;
    widget::kind(self) = 0x412D60;
    i32(self + 0x24C) = 0;
    return ret(self);
}
DECOMP_PORT(00290CD0, 0)

// PlainImageWidgetInit
static void decomp_00290D88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    call(f_0028D3D8, 0x290DB4, self, b, c, d, 0, 0, e);
    i32(self + 0x25C) = f;
    widget::kind(self) = 0x412E60;
    if (f != 0) {
        int32_t v26 = call(f_0012E7D0, 0x290DDC, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
        int32_t v37 = self + widget::watched_count(self) * 0x10;
        i32(v37 + 0x40) = 4;
        i32(v37 + 0x38) = f;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v26;
        call(f_003A5E1C, 0x290E24, v26, f, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(self);
}
DECOMP_PORT(00290D88, 0)

// CheckBoxKeyDown
static void decomp_00290E50(void) {
    return ret(0);
}
DECOMP_PORT(00290E50, 0)

// CheckBoxInit
static void decomp_00290E58(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x290EA0, self, b, c, b, c, 0);
    int32_t v27 = call(f_00273758, 0x290EA8);
    i32(self + 0x258) = f;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    widget::animation(self) = v27;
    widget::kind(self) = 0x4130E8;
    call(f_003A778C, 0x290ED4, self + 0x260, d);
    i32(self + 0x25C) = e;
    int32_t v40 = call(f_0012E7D0, 0x290EE8, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v51 = self + widget::watched_count(self) * 0x10;
    i32(v51 + 0x40) = 4;
    i32(v51 + 0x38) = e;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v40;
    call(f_003A5E1C, 0x290F30, v40, e, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    call(f_002800C0, 0x290F44, self);
    return ret(self);
}
DECOMP_PORT(00290E58, 0)

// TextWidgetDraw
static void decomp_00290F68(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v11 = widget::left(self);
    int32_t v12 = text_widget::width(self);
    int32_t v13 = widget::kind(self);
    int32_t v15 = widget::top(self);
    int32_t v16 = text_widget::height(self);
    int32_t v20 = call_at(i32(v13 + 0x74), 0x290FB0, self, v13);
    int32_t v23 = widget::kind(self);
    int32_t v25 = widget::bottom(self);
    int32_t v27 = widget::top(self);
    int32_t v31 = call_at(i32(v23 + 0x80), 0x290FD0, self, v23);
    int32_t v39 = call_at(i32(widget::kind(self) + 0x7C), 0x290FE4, self);
    int32_t v42 = i32(self + 0x254);
    int32_t v44 = i32(self + 0x258);
    i32(frame.sp) = 0;
    return ret(call(f_002934F0, 0x291014, v44, v11 + v12, v15 + v16, v42, v20, v25 - v27, v31, v39));
}
DECOMP_PORT(00290F68, 0)

// TextWidgetInit
static void decomp_00291038(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x291074, self, b, c, b + f, c + g, d);
    widget::animation(self) = call(f_00273758, 0x29107C);
    i32(self + 0x254) = d;
    i32(self + 0x258) = e;
    widget::kind(self) = 0x4132F8;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    return ret(self);
}
DECOMP_PORT(00291038, 0)

// WidgetWatch
static void decomp_002910B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v18 = call(f_0012E7D0, 0x2910F0, d, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + i32(self + 0x238) * 0x10 + 0x3C) = b;
    int32_t v29 = self + i32(self + 0x238) * 0x10;
    i32(v29 + 0x40) = d;
    i32(v29 + 0x38) = c;
    i32(self + i32(self + 0x238) * 0x10 + 0x44) = v18;
    int32_t v34 = call(f_003A5E1C, 0x291138, v18, c, d);
    i32(self + 0x238) = i32(self + 0x238) + 1;
    return ret(v34);
}
DECOMP_PORT(002910B8, 0)

// WidgetFadeOut
static void decomp_00291160(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v11;
    if (!(x0 < 0.1f)) {
        v11 = i32(self + 0x1C);
        if (v11 != 0 && f32(self + 0x24) < -0.1f) {
            f32(self + 0x24) = 1.0f;
            f32(self + 0x2C) = 1.0f / max(0.1f, x0);
        }
        f32(self + 0x28) = -1.0f;
    } else {
        v11 = i32(self + 0x1C);
        if (v11 != 0) {
            v11 = call(f_002921D8, 0x291198, self);
            i32(self + 0x1C) = 0;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00291160, kDiffNoResult)

// WidgetTakeChanged
static void decomp_00291208(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x23C) == 0) return ret(0);
    i32(self + 0x23C) = 0;
    return ret(1);
}
DECOMP_PORT(00291208, 0)

// WidgetKeyDown
static void decomp_00291228(void) {
    return ret(0);
}
DECOMP_PORT(00291228, 0)

// WidgetDrawOnCanvas
static void decomp_00291230(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00291230, 0)

// WidgetSetSize
static void decomp_00291238(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = widget::left(self) + b;
    widget::right(self) = v4;
    widget::bottom(self) = widget::top(self) + c;
    return ret(v4);
}
DECOMP_PORT(00291238, kDiffNoResult)

// WidgetMoveBy
static void decomp_00291258(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5 = widget::kind(self);
    int32_t v7 = widget::top(self);
    int32_t v8 = i32(v5 + 0x1C);
    return ret(call_at(v8, 0x291280, self, widget::left(self) + b, v7 + c, v7, v8, v5));
}
DECOMP_PORT(00291258, 0)

// WidgetMoveTo
static void decomp_00291290(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19 = b + call_at(i32(widget::kind(self) + 0x74), 0x2912BC, self, b, c);
    int32_t v20 = widget::top(self);
    widget::left(self) = b;
    widget::top(self) = c;
    widget::right(self) = v19;
    widget::bottom(self) = c + (widget::bottom(self) - v20);
    return ret(v19);
}
DECOMP_PORT(00291290, 0)

// WidgetSetUp
static void decomp_002912F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    f32(self + 0x28) = -1.0f;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x23C) = 1;
    i32(self) = b;
    i32(self + 8) = d;
    i32(self + 4) = c;
    i32(self + 0xC) = e;
    i32(self + 0x10) = f;
    i32(self + 0x34) = 0;
    i32(self + 0x1C) = 1;
    i32(self + 0x20) = 1;
    f32(self + 0x24) = -1.0f;
    f32(self + 0x2C) = 1.0f;
    i32(self + 0x240) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x238) = 0;
    i32(self + 0x18) = 0;
    return ret(1);
}
DECOMP_PORT(002912F8, kDiffNoResult)

// WidgetInit
static void decomp_00291358(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x413380;
    int32_t v11 = i32(b + 8);
    int32_t v12 = i32(b + 0xC);
    call(f_002912F8, 0x29139C, self, v11, v12, v11 + i32(b + 0x14), v12 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    return ret(self);
}
DECOMP_PORT(00291358, 0)

// WidgetInit2
static void decomp_002913C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x2913E0, self, b, c, d, e, f);
    widget::animation(self) = call(f_00273758, 0x2913E8);
    return ret(self);
}
DECOMP_PORT(002913C0, kDiffNoResult)

// ClipNarrow
static void decomp_00291400(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v1 = i32(self + 0x14);
    int32_t v2 = i32(self + 0x18);
    int32_t v3 = i32(self + 0x1C);
    int32_t v6 = i32(self + 0x20);
    int32_t v16 = v6 >= e ? e : v6;
    i32(self + 0x14) = b >= v1 ? b : v1;
    i32(self + 0x20) = v16;
    i32(self + 0x18) = c >= v2 ? c : v2;
    i32(self + 0x1C) = v3 >= d ? d : v3;
    return ret(v16);
}
DECOMP_PORT(00291400, 0)

// ClipSet
static void decomp_00291448(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = i32(b);
    i32(self + 0x18) = i32(b + 4);
    int32_t v4 = i32(b + 8);
    i32(self + 0x1C) = v4;
    i32(self + 0x20) = i32(b + 0xC);
    return ret(v4);
}
DECOMP_PORT(00291448, 0)

// ClipGet
static void decomp_00291470(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b) = i32(self + 0x14);
    i32(b + 4) = i32(self + 0x18);
    int32_t v4 = i32(self + 0x1C);
    i32(b + 8) = v4;
    i32(b + 0xC) = i32(self + 0x20);
    return ret(v4);
}
DECOMP_PORT(00291470, 0)

// BarTabDestroy
static void decomp_00291498(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00286E18, self, b);
}
DECOMP_PORT(00291498, 0)

// MenuDestroy
static void decomp_002914A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(002914A0, 0)

// ColourWidgetInit
static void decomp_002914A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_002913C0, 0x2914D8, self, b, c, b + i32(d + 8), c + i32(d + 0xC), 0);
    i32(self + 0x24C) = d;
    widget::kind(self) = 0x412100;
    return ret(self);
}
DECOMP_PORT(002914A8, 0)

// ColourWidgetDestroy
static void decomp_00291500(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(00291500, 0)

// ScrollBarDestroy
static void decomp_00291508(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412180;
    call(f_00349288, 0x291534, scroll_bar::bar_picture(self));
    call(f_00349288, 0x29153C, scroll_bar::thumb_picture(self));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00291508, 0)

// SliderSetValue
static void decomp_00291558(void) {
    const int32_t self = arg(0);
    Num x0 = arg_f(0);
    Num r1 = f32(self + 0x250);
    if (x0 < r1) x0 = r1;
    Num r4 = f32(self + 0x254);
    if (r4 < x0) x0 = r4;
    int32_t v6 = i32(self + 0x258);
    f32(v6) = x0;
    return ret_f(r4, v6);
}
DECOMP_PORT(00291558, kDiffFloatRet)

// SliderValueOfStep
static void decomp_00291590(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(self + 0x250);
    int32_t v6 = i32(self + 0x25C);
    return ret_f(r1 + to_float(b) * (f32(self + 0x254) - r1) / to_float(v6 - 1), v6 - 1);
}
DECOMP_PORT(00291590, kDiffFloatRet)

// SliderStepOfValue
static void decomp_002915D0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r2 = f32(self + 0x250);
    Num r16 = bits(to_int((x0 - r2) * to_float(i32(self + 0x25C) - 1) / (f32(self + 0x254) - r2) + 0.005f));
    return ret_f(r16, bits_of(r16));
}
DECOMP_PORT(002915D0, kDiffFloatRet)

// SliderMouseLeave
static void decomp_00291620(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    widget::is_hovered(self) = 0;
    return ret(1);
}
DECOMP_PORT(00291620, 0)

// SliderMouseEnter
static void decomp_00291638(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    widget::is_hovered(self) = 1;
    return ret(1);
}
DECOMP_PORT(00291638, 0)

// SliderLeftUp
static void decomp_00291658(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    slider::is_held(self) = 0;
    return;
}
DECOMP_PORT(00291658, 0)

// SliderLeftDown
static void decomp_00291660(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    slider::is_held(self) = 1;
    int32_t v6 = widget::kind(self);
    return ret(call_at(i32(v6 + 0x48), 0x291684, self, kKeep, kKeep, v6));
}
DECOMP_PORT(00291660, 0)

// SliderDestroy
static void decomp_00291690(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412280;
    call(f_00349288, 0x2916BC, slider::bar_picture(self));
    call(f_00349288, 0x2916C4, slider::thumb_picture(self));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00291690, 0)

// CDetectGetTextState
static void decomp_002916E0(void) {
    const int32_t self = arg(0);
    return ret(widget::is_hovered(self) == 0 ? 0 : 2);
}
DECOMP_PORT(002916E0, 0)

// CDetectGetText
static void decomp_002916F0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x25C);
}
DECOMP_PORT(002916F0, 0)

// CDetectMouseLeave
static void decomp_002916F8(void) {
    const int32_t self = arg(0);
    int32_t v1 = widget::is_shown(self);
    widget::is_hovered(self) = 0;
    if (v1 != 0) {
        v1 = 1;
        widget::needs_draw(self) = 1;
    }
    return ret(v1);
}
DECOMP_PORT(002916F8, 0)

// CDetectMouseEnter
static void decomp_00291718(void) {
    const int32_t self = arg(0);
    int32_t v2 = widget::is_shown(self);
    widget::is_hovered(self) = 1;
    if (v2 != 0) widget::needs_draw(self) = 1;
    return ret(v2);
}
DECOMP_PORT(00291718, 0)

// CDetectDestroy
static void decomp_00291738(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291738, 0)

// InputGetCaretImage
static void decomp_00291740(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xA64));
}
DECOMP_PORT(00291740, 0)

// InputGetText
static void decomp_00291748(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xA5C));
}
DECOMP_PORT(00291748, 0)

// InputSetText
static void decomp_00291750(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A7C70, i32(self + 0xA5C), b, i32(self + 0x250) * i32(self + 0x254));
}
DECOMP_PORT(00291750, 0)

// InputUnhover
static void decomp_00291768(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x1C) != 0) i32(self + 0x23C) = 1;
    i32(self + 0x14) = 0;
    return ret(1);
}
DECOMP_PORT(00291768, 0)

// InputHover
static void decomp_00291780(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x1C) != 0) i32(self + 0x23C) = 1;
    i32(self + 0x14) = 1;
    return ret(1);
}
DECOMP_PORT(00291780, 0)

// InputCanFocus
static void decomp_002917A0(void) {
    return ret(1);
}
DECOMP_PORT(002917A0, 0)

// DropListMouseMove
static void decomp_002917A8(void) {
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    return tail(f_00282F58, self, kKeep, c - (widget::bottom(self) - widget::top(self)) - 3);
}
DECOMP_PORT(002917A8, 0)

// DropListLeftDown
static void decomp_002917C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    list_box::is_held(self) = 1;
    int32_t v8 = widget::kind(self);
    list_box::mouse_is_outside(self) = 0;
    int32_t v12 = i32(v8 + 0x48);
    return ret(call_at(v12, 0x291800, self, kKeep, c - (widget::bottom(self) - widget::top(self)) - 3, v12, v8, 1));
}
DECOMP_PORT(002917C8, 0)

// DropListDestroy
static void decomp_00291810(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002918E8, self, b);
}
DECOMP_PORT(00291810, 0)

// ListBoxCanFocus
static void decomp_00291818(void) {
    return ret(1);
}
DECOMP_PORT(00291818, 0)

// ListBoxLeftUp
static void decomp_00291820(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    list_box::mouse_is_outside(self) = 0;
    list_box::is_held(self) = 0;
    return;
}
DECOMP_PORT(00291820, 0)

// ListBoxLeftDown
static void decomp_00291830(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    list_box::is_held(self) = 1;
    int32_t v6 = widget::kind(self);
    list_box::mouse_is_outside(self) = 0;
    return ret(call_at(i32(v6 + 0x48), 0x291858, self, kKeep, kKeep, v6));
}
DECOMP_PORT(00291830, 0)

// ListBoxWheelUp
static void decomp_00291868(void) {
    const int32_t self = arg(0);
    int32_t v1 = list_box::scroll(self);
    int32_t v2 = i32(v1 + 8);
    i32(v1 + 8) = v2 - 1;
    int32_t v6 = i32(v1) - i32(v1 + 4);
    if (v6 < v2 - 1) i32(v1 + 8) = v6;
    int32_t v8 = i32(v1 + 8);
    if (v8 < 0) i32(v1 + 8) = 0;
    return ret(v8);
}
DECOMP_PORT(00291868, 0)

// ListBoxWheelDown
static void decomp_002918A8(void) {
    const int32_t self = arg(0);
    int32_t v1 = list_box::scroll(self);
    int32_t v2 = i32(v1 + 8);
    i32(v1 + 8) = v2 + 1;
    int32_t v6 = i32(v1) - i32(v1 + 4);
    if (v6 < v2 + 1) i32(v1 + 8) = v6;
    int32_t v8 = i32(v1 + 8);
    if (v8 < 0) i32(v1 + 8) = 0;
    return ret(v8);
}
DECOMP_PORT(002918A8, 0)

// ListBoxDestroy
static void decomp_002918E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412488;
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(002918E8, 0)

// MultiGetText
static void decomp_00291900(void) {
    const int32_t self = arg(0);
    return ret(self + 0x270);
}
DECOMP_PORT(00291900, 0)

// MutableMultiDestroy
static void decomp_00291908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x412618;
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291908, 0)

// IntNumericGetText
static void decomp_00291920(void) {
    const int32_t self = arg(0);
    return ret(self + 0x26C);
}
DECOMP_PORT(00291920, 0)

// IntNumericDestroy
static void decomp_00291928(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291928, 0)

// SpinArrowDestroy
static void decomp_00291930(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00291D30, self, b);
}
DECOMP_PORT(00291930, 0)

// SpinTextGetText
static void decomp_00291938(void) {
    const int32_t self = arg(0);
    return ret(self + 0x25C);
}
DECOMP_PORT(00291938, 0)

// SpinTextDestroy
static void decomp_00291940(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291940, 0)

// SpinCtlGetText
static void decomp_00291948(void) {
    const int32_t self = arg(0);
    return ret(self + 0x25C);
}
DECOMP_PORT(00291948, 0)

// SpinCtlDestroy
static void decomp_00291950(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291950, 0)

// NumericGetText
static void decomp_00291958(void) {
    const int32_t self = arg(0);
    return ret(self + 0x26C);
}
DECOMP_PORT(00291958, 0)

// NumericDestroy
static void decomp_00291960(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291960, 0)

// ImageOnlyWidgetCheckWatched
static void decomp_00291968(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0027FD30, 0x291980, self);
    int32_t v13 = call(f_003A7648, 0x291990, i32(self + 0x24C), self + 0x250);
    if (v13 != 0) {
        call(f_003A778C, 0x2919A4, self + 0x250, i32(self + 0x24C));
        int32_t v26 = call_at(i32(widget::kind(self) + 0x74), 0x2919B4, self);
        int32_t v32 = call(f_0020B870, 0x2919C4, i32(self + 0x350), i32(self + 0x24C));
        int32_t v38 = call(f_0020B6B8, 0x2919D4, i32(self + 0x350));
        call(f_00291238, 0x2919E4, self, v32 >= v26 ? v32 : v26, v38);
        v13 = 1;
        if (widget::is_shown(self) != 0) widget::needs_draw(self) = v13;
    }
    return ret(v13);
}
DECOMP_PORT(00291968, 0)

// ImageOnlyWidgetDestroy
static void decomp_00291A08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x4129C0;
    call(f_0020B328, 0x291A34, i32(self + 0x350));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00291A08, 0)

// ImageOnlyWidgetInit
static void decomp_00291A50(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_002913C0, 0x291A80, self, b, c, b, c, 0);
    i32(self + 0x24C) = d;
    widget::kind(self) = 0x4129C0;
    i32(self + 0x350) = call(f_0020B198, 0x291A98, e);
    i8(self + 0x250) = 0;
    return ret(self);
}
DECOMP_PORT(00291A50, 0)

// LineDestroy
static void decomp_00291AC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(00291AC0, 0)

// CustomTextGetWidth
static void decomp_00291AC8(void) {
    return ret(0);
}
DECOMP_PORT(00291AC8, 0)

// StaticTextGetText
static void decomp_00291AD0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x25C));
}
DECOMP_PORT(00291AD0, 0)

// StaticTextDestroy
static void decomp_00291AD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291AD8, 0)

// TabButtonCanFocus
static void decomp_00291AE0(void) {
    return ret(1);
}
DECOMP_PORT(00291AE0, 0)

// TabButtonLeftDown
static void decomp_00291AE8(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x25C);
    if (v1 != 0) {
        v2 = i32(self + 0x260);
        i32(v1) = v2;
    }
    return ret(v2);
}
DECOMP_PORT(00291AE8, 0)

// TabButtonGotFocus
static void decomp_00291B08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00292308, 0x291B1C, self);
    return ret(call_at(i32(widget::kind(self) + 0x38), 0x291B34, self, widget::left(self), widget::top(self)));
}
DECOMP_PORT(00291B08, 0)

// TabButtonDestroy
static void decomp_00291B48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002862C8, self, b);
}
DECOMP_PORT(00291B48, 0)

// RadioButtonGetStill
static void decomp_00291B50(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x25C);
    int32_t v2 = 0;
    if (v1 != 0) v2 = i32(v1) == i32(self + 0x260);
    return ret(widget::is_hovered(self) == 0 ? v2 : v2 | 2);
}
DECOMP_PORT(00291B50, 0)

// RadioButtonLeftDown
static void decomp_00291B80(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x25C);
    if (v1 != 0) {
        v2 = i32(self + 0x260);
        i32(v1) = v2;
    }
    return ret(v2);
}
DECOMP_PORT(00291B80, 0)

// RadioButtonMouseLeave
static void decomp_00291BA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(widget::kind(self) + 0x7C), 0x291BC0, self);
    widget::is_hovered(self) = 0;
    return ret(v9);
}
DECOMP_PORT(00291BA0, 0)

// RadioButtonMouseEnter
static void decomp_00291BD8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(widget::kind(self) + 0x7C), 0x291BF8, self);
    widget::is_hovered(self) = 1;
    return ret(v9);
}
DECOMP_PORT(00291BD8, 0)

// RadioButtonOpen
static void decomp_00291C10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(widget::kind(self) + 0x70), 0x291C2C, self, 0, 0));
}
DECOMP_PORT(00291C10, 0)

// RadioButtonDestroy
static void decomp_00291C38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002862C8, self, b);
}
DECOMP_PORT(00291C38, 0)

// BackWidgetDrawOnCanvas
static void decomp_00291C40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00291C40, 0)

// ArtWidgetDrawOnCanvas
static void decomp_00291C48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00291C48, 0)

// PlainImageWidgetGetStill
static void decomp_00291C50(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x25C);
    int32_t v2 = 0;
    if (v1 != 0) v2 = i32(v1);
    return ret(v2);
}
DECOMP_PORT(00291C50, 0)

// ScrollBtnDestroy
static void decomp_00291C68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00291D30, self, b);
}
DECOMP_PORT(00291C68, 0)

// IntArrowBtnDestroy
static void decomp_00291C70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00291D30, self, b);
}
DECOMP_PORT(00291C70, 0)

// ArrowBtnDestroy
static void decomp_00291C78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00291D30, self, b);
}
DECOMP_PORT(00291C78, 0)

// ArrowWidgetContains
static void decomp_00291C80(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(call(f_00349FC0, 0x291CA4, i32(self + 0x258), b - widget::left(self), c - widget::top(self), 0));
}
DECOMP_PORT(00291C80, 0)

// ArrowWidgetMouseLeave
static void decomp_00291CB0(void) {
    const int32_t self = arg(0);
    int32_t v1 = widget::is_shown(self);
    widget::is_hovered(self) = 0;
    if (v1 != 0) {
        v1 = 1;
        widget::needs_draw(self) = 1;
    }
    return ret(v1);
}
DECOMP_PORT(00291CB0, 0)

// ArrowWidgetMouseEnter
static void decomp_00291CD0(void) {
    const int32_t self = arg(0);
    int32_t v2 = widget::is_shown(self);
    widget::is_hovered(self) = 1;
    i32(self + 0x250) = 0;
    if (v2 != 0) widget::needs_draw(self) = 1;
    return ret(v2);
}
DECOMP_PORT(00291CD0, 0)

// ArrowWidgetLeftUp
static void decomp_00291CF0(void) {
    const int32_t self = arg(0);
    int32_t v1 = widget::is_shown(self);
    i32(self + 0x24C) = 0;
    if (v1 != 0) {
        v1 = 1;
        widget::needs_draw(self) = 1;
    }
    return ret(v1);
}
DECOMP_PORT(00291CF0, 0)

// ArrowWidgetLeftDown
static void decomp_00291D10(void) {
    const int32_t self = arg(0);
    int32_t v2 = widget::is_shown(self);
    i32(self + 0x24C) = 1;
    i32(self + 0x250) = 0;
    if (v2 != 0) widget::needs_draw(self) = 1;
    return ret(v2);
}
DECOMP_PORT(00291D10, 0)

// ArrowWidgetDestroy
static void decomp_00291D30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(00291D30, 0)

// CheckBoxGetTextState
static void decomp_00291D38(void) {
    const int32_t self = arg(0);
    int32_t v4 = i32(i32(self + 0x25C)) != 0;
    return ret(widget::is_hovered(self) != 0 ? v4 | 2 : v4);
}
DECOMP_PORT(00291D38, 0)

// CheckBoxGetText
static void decomp_00291D58(void) {
    const int32_t self = arg(0);
    return ret(self + 0x260);
}
DECOMP_PORT(00291D58, 0)

// CheckBoxMouseLeave
static void decomp_00291D60(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    widget::is_hovered(self) = 0;
    return ret(1);
}
DECOMP_PORT(00291D60, 0)

// CheckBoxMouseEnter
static void decomp_00291D78(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    widget::is_hovered(self) = 1;
    return ret(1);
}
DECOMP_PORT(00291D78, 0)

// CheckBoxLeftDown
static void decomp_00291D98(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x25C);
    int32_t v3 = i32(v1) ^ 1;
    i32(v1) = v3;
    return ret(v3);
}
DECOMP_PORT(00291D98, 0)

// CheckBoxDestroy
static void decomp_00291DB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00292158, self, b);
}
DECOMP_PORT(00291DB0, 0)

// MenuBtnDestroy
static void decomp_00291DB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00291E80, self, b);
}
DECOMP_PORT(00291DB8, 0)

// ImageButtonCheckWatched
static void decomp_00291DC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = self;
    if (i32(self + 0x268) != 0 && i32(self + 0x25C) != 0) {
        if (widget::is_hovered(self) != 0) call(f_0027B7E8, 0x291DFC, self + 0x26C, 0);
        v7 = self;
    }
    return tail(frame, f_0027FD30, v7);
}
DECOMP_PORT(00291DC0, 0)

// ImageButtonMouseLeave
static void decomp_00291E10(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(widget::kind(self) + 0x7C), 0x291E30, self);
    widget::is_hovered(self) = 0;
    return ret(v9);
}
DECOMP_PORT(00291E10, 0)

// ImageButtonMouseEnter
static void decomp_00291E48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(widget::kind(self) + 0x7C), 0x291E68, self);
    widget::is_hovered(self) = 1;
    return ret(v9);
}
DECOMP_PORT(00291E48, 0)

// ImageButtonDestroy
static void decomp_00291E80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002862C8, self, b);
}
DECOMP_PORT(00291E80, 0)

// ImageWidgetMoveBy
static void decomp_00291E88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00291258, 0x291EAC, self, b, c);
    int32_t v17 = i32(self + 0x250) + b;
    i32(self + 0x250) = v17;
    i32(self + 0x254) = i32(self + 0x254) + c;
    return ret(v17);
}
DECOMP_PORT(00291E88, 0)

// ImageWidgetMoveTo
static void decomp_00291EE0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v12 = call(f_00291290, 0x291F04, self, b, c);
    i32(self + 0x254) = c;
    i32(self + 0x250) = b;
    return ret(v12);
}
DECOMP_PORT(00291EE0, 0)

// ImageWidgetGetImage
static void decomp_00291F28(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x24C));
}
DECOMP_PORT(00291F28, 0)

// ImageWidgetGetStill
static void decomp_00291F30(void) {
    return ret(0);
}
DECOMP_PORT(00291F30, 0)

// ImageWidgetContains
static void decomp_00291F38(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9 = i32(self + 0x24C);
    return ret(call_at(i32(i32(v9) + 0x18), 0x291F68, v9, i32(self + 0x250), i32(self + 0x254), b, c));
}
DECOMP_PORT(00291F38, 0)

// ImageWidgetDraw
static void decomp_00291F78(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = widget::kind(self);
    int32_t v13 = i32(i32(self + 0x24C));
    int32_t v14 = call_at(i32(v9 + 0x74), 0x291FA8, self, v9);
    int32_t v17 = widget::kind(self);
    int32_t v19 = widget::bottom(self);
    int32_t v21 = widget::top(self);
    int32_t v25 = call_at(i32(v17 + 0x80), 0x291FC8, self, v17);
    return ret(call_at(i32(v13 + 0xC), 0x291FEC, i32(self + 0x24C), i32(self + 0x250), i32(self + 0x254), i32(self + 0x258), v14, v19 - v21, v25));
}
DECOMP_PORT(00291F78, 0)

// ArtImageStillCount
static void decomp_00292008(void) {
    return ret(1);
}
DECOMP_PORT(00292008, 0)

// ArtImageDrawOnCanvas
static void decomp_00292010(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292010, 0)

// TextImageStillCount
static void decomp_00292018(void) {
    return ret(1);
}
DECOMP_PORT(00292018, 0)

// TextImageDrawOnCanvas
static void decomp_00292020(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292020, 0)

// UiImageContains2
static void decomp_00292028(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call_at(i32(i32(self) + 0x14), 0x29205C, self, kKeep, kKeep, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v22 = 0;
    if (d >= i32(frame.sp)) if (d < i32(frame.sp + 8) && e >= i32(frame.sp + 4)) v22 = e < i32(frame.sp + 0xC);
    return ret(v22);
}
DECOMP_PORT(00292028, 0)

// UiImageDrawJump
static void decomp_002920A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t g = arg(6);
    return ret(call_at(i32(i32(self) + 0x10), 0x2920C0, self, kKeep, kKeep, kKeep, g));
}
DECOMP_PORT(002920A8, 0)

// UiImageDestroy2
static void decomp_002920D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410BA8;
    if ((b & 1) == 0) return ret(0x410BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002920D0, 0)

// ButtonActionRun
static void decomp_002920F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v6 = i32(self);
    if (v6 == 0) {
        v13 = i32(self + 4);
    } else {
        int32_t v9 = call_at(v6, 0x29211C, i32(self + 4));
        if (v9 == 0) return ret(v9);
        v13 = i32(self + 4);
    }
    return tail(frame, f_0027F950, v13);
}
DECOMP_PORT(002920F8, 0)

// TextWidgetSetStyle
static void decomp_00292148(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x258) = b;
    return tail(f_002800C0, self);
}
DECOMP_PORT(00292148, kDiffNoResult)

// TextWidgetGetTextState
static void decomp_00292150(void) {
    return ret(0);
}
DECOMP_PORT(00292150, 0)

// TextWidgetDestroy
static void decomp_00292158(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FC80, self, b);
}
DECOMP_PORT(00292158, 0)

// WindowSetFocusJump
static void decomp_00292160(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027ED20, self, b);
}
DECOMP_PORT(00292160, 0)

// WidgetGetContext
static void decomp_00292168(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x244));
}
DECOMP_PORT(00292168, 0)

// WidgetGetFade
static void decomp_00292170(void) {
    int32_t v7 = result();
    const int32_t self = arg(0);
    Num r2 = f32(self + 0x28);
    if (0.0f <= r2) return ret_f(1.0f - r2, v7);
    Num r8 = f32(self + 0x24);
    if (!(0.0f <= r8)) {
        v7 = i32(self + 0x1C);
        r8 = 0.0f;
        if (v7 != 0) r8 = 1.0f;
    }
    return ret_f(r8, v7);
}
DECOMP_PORT(00292170, kDiffFloatRet)

// WidgetGetFadeOut
static void decomp_002921C8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x24));
}
DECOMP_PORT(002921C8, kDiffFloatRet)

// WidgetGetFadeIn
static void decomp_002921D0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x28));
}
DECOMP_PORT(002921D0, kDiffFloatRet)

// WidgetMarkChanged
static void decomp_002921D8(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(002921D8, 0)

// WidgetGetWindow
static void decomp_002921F0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x34));
}
DECOMP_PORT(002921F0, 0)

// WidgetSetWindow
static void decomp_002921F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x34) = b;
    return;
}
DECOMP_PORT(002921F8, 0)

// WidgetGetHeight
static void decomp_00292200(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC) - i32(self + 4));
}
DECOMP_PORT(00292200, 0)

// WidgetGetWidth
static void decomp_00292210(void) {
    const int32_t self = arg(0);
    return ret(widget::right(self) - widget::left(self));
}
DECOMP_PORT(00292210, 0)

// WidgetGetStyle
static void decomp_00292220(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x10));
}
DECOMP_PORT(00292220, 0)

// WidgetGetTop
static void decomp_00292228(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(00292228, 0)

// WidgetGetLeft
static void decomp_00292230(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(00292230, 0)

// WidgetWatchedChanged
static void decomp_00292238(void) {
    const int32_t self = arg(0);
    return tail(f_002921D8, self);
}
DECOMP_PORT(00292238, 0)

// WidgetContains
static void decomp_00292240(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = 0;
    if (b >= widget::left(self) && b < widget::right(self) && c >= widget::top(self)) v4 = c < widget::bottom(self);
    return ret(v4);
}
DECOMP_PORT(00292240, 0)

// WidgetIsFocused
static void decomp_00292280(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x18));
}
DECOMP_PORT(00292280, 0)

// WidgetIsHovered
static void decomp_00292288(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(00292288, 0)

// WidgetHotKey
static void decomp_00292290(void) {
    return ret(0);
}
DECOMP_PORT(00292290, 0)

// WidgetCanFocus
static void decomp_00292298(void) {
    return ret(0);
}
DECOMP_PORT(00292298, 0)

// WidgetGetCursor
static void decomp_002922A0(void) {
    return ret(0);
}
DECOMP_PORT(002922A0, 0)

// WidgetMouseLeave
static void decomp_002922A8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    widget::is_hovered(self) = 0;
    return;
}
DECOMP_PORT(002922A8, 0)

// WidgetMouseEnter
static void decomp_002922B0(void) {
    const int32_t self = arg(0);
    widget::is_hovered(self) = 1;
    return ret(1);
}
DECOMP_PORT(002922B0, 0)

// WidgetWheelDown
static void decomp_002922C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922C0, 0)

// WidgetWheelUp
static void decomp_002922C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922C8, 0)

// WidgetMouseMove
static void decomp_002922D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922D0, 0)

// WidgetRightUp
static void decomp_002922D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922D8, 0)

// WidgetRightDown
static void decomp_002922E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922E0, 0)

// WidgetLeftUp
static void decomp_002922E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922E8, 0)

// WidgetLeftDown
static void decomp_002922F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002922F0, 0)

// WidgetLostFocus
static void decomp_002922F8(void) {
    const int32_t self = arg(0);
    widget::is_focused(self) = 0;
    return tail(f_002921D8, self);
}
DECOMP_PORT(002922F8, 0)

// WidgetGotFocus
static void decomp_00292308(void) {
    const int32_t self = arg(0);
    widget::is_focused(self) = 1;
    return tail(f_002921D8, self);
}
DECOMP_PORT(00292308, 0)

// WidgetUpdate
static void decomp_00292318(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292318, 0)

// WidgetDraw
static void decomp_00292320(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292320, 0)

// WidgetGetId
static void decomp_00292328(void) {
    return ret(-1);
}
DECOMP_PORT(00292328, 0)

// WidgetIsEnabled
static void decomp_00292330(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20));
}
DECOMP_PORT(00292330, 0)

// WidgetIsVisible
static void decomp_00292338(void) {
    const int32_t self = arg(0);
    int32_t v2 = 0;
    if (i32(self + 0x1C) != 0 || 0.0f <= f32(self + 0x28)) v2 = 1;
    return ret(v2);
}
DECOMP_PORT(00292338, 0)

// WidgetAdded
static void decomp_00292370(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292370, 0)

// WidgetClose
static void decomp_00292378(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292378, 0)

// WidgetOpen
static void decomp_00292380(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292380, 0)

// WidgetDisable
static void decomp_00292388(void) {
    const int32_t self = arg(0);
    i32(self + 0x20) = 0;
    return tail(f_002921D8, self);
}
DECOMP_PORT(00292388, kDiffNoResult)

// WidgetEnable
static void decomp_00292398(void) {
    const int32_t self = arg(0);
    i32(self + 0x20) = 1;
    return tail(f_002921D8, self);
}
DECOMP_PORT(00292398, kDiffNoResult)

// WidgetHide
static void decomp_002923A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x1C);
    if (v6 != 0) {
        v6 = call(f_002921D8, 0x2923CC, self);
        i32(self + 0x1C) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(002923A8, 0)

// WidgetShow
static void decomp_002923E0(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) return ret(1);
    widget::is_shown(self) = 1;
    return tail(f_002921D8, self);
}
DECOMP_PORT(002923E0, 0)

// WidgetGetGroups
static void decomp_00292400(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x240));
}
DECOMP_PORT(00292400, 0)

// WidgetSetGroups
static void decomp_00292408(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x240) = b;
    return;
}
DECOMP_PORT(00292408, 0)

// ImageButtonGetStill
static void decomp_00292410(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = 1;
    if (i32(self + 0x270) != (int32_t)0xFFFEFB96u) {
        if (widget::is_hovered(self) == 0) {
            v8 = 0;
        } else {
            v8 = i32(self + 0x25C) != 0 ? 3 : 2;
        }
    }
    int32_t v13 = i32(self + 0x24C);
    int32_t v22 = v8;
    if (call_at(i32(i32(v13) + 0x1C), 0x292464, v13) == 3) v22 = v8 == 3 ? 1 : v8;
    return ret(v22);
}
DECOMP_PORT(00292410, 0)

// ImageButtonLeftUp
static void decomp_00292490(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call_at(i32(widget::kind(self) + 0x7C), 0x2924B0, self);
    int32_t v12 = widget::is_hovered(self);
    i32(self + 0x25C) = 0;
    if (v12 != 0) {
        v12 = (int32_t)0xFFFEFB96u;
        if (i32(self + 0x270) != (int32_t)0xFFFEFB96u) return tail(frame, f_0027B7E8, self + 0x26C, 1);
    }
    return ret(v12);
}
DECOMP_PORT(00292490, 0)

// ImageButtonLeftDown
static void decomp_002924F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 0x25C) = 1;
    int32_t v6 = widget::kind(self);
    return ret(call_at(i32(v6 + 0x7C), 0x29251C, self, 1, v6));
}
DECOMP_PORT(002924F8, 0)

// StylesReady
static void decomp_00292528(void) {
    return ret(1);
}
DECOMP_PORT(00292528, 0)

// StylesNothing
static void decomp_00292530(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00292530, 0)

// StyleInit
static void decomp_00292538(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r38;
    int32_t v15 = self * 0x60 + 0x4A1CB0;
    int32_t v18 = i32(b);
    i32(v15) = 1;
    i32(v15 + 4) = 0;
    i32(v15 + 8) = 0;
    if (call(f_003A7E80, 0x292584, v18, 0x4134D8 /* ".fnt" */) != 0) i32(v15 + 8) = call(f_00298900, 0x292594, 0x4134E0 /* "uifnt.gtx" */);
    if (call(f_003A7E80, 0x2925A8, i32(b), 0x4134F0 /* ".gtx" */) == 0) {
        r38 = f32(b + 4);
    } else {
        i32(v15 + 8) = call(f_00298900, 0x2925B8, i32(b));
        r38 = f32(b + 4);
    }
    f32(v15 + 0x34) = r38;
    int32_t v50 = (int32_t)u32(b + 0xC);
    int32_t v52 = (int32_t)((uint32_t)v50 >> 0x18);
    i32(v15 + 0xC) = (v50 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v52 - 1) & 0xFF) ? v52 : 0xFF) << 0x18);
    int32_t v65 = (int32_t)u32(b + 0x28);
    int32_t v66 = (int32_t)((uint32_t)v65 >> 0x18);
    i32(v15 + 0x10) = (v65 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v66 - 1) & 0xFF) ? v66 : 0xFF) << 0x18);
    int32_t v76 = (int32_t)u32(b + 0x10);
    int32_t v77 = (int32_t)((uint32_t)v76 >> 0x18);
    i32(v15 + 0x14) = (v76 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v77 - 1) & 0xFF) ? v77 : 0xFF) << 0x18);
    int32_t v87 = (int32_t)u32(b + 0x2C);
    int32_t v88 = (int32_t)((uint32_t)v87 >> 0x18);
    i32(v15 + 0x18) = (v87 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v88 - 1) & 0xFF) ? v88 : 0xFF) << 0x18);
    int32_t v98 = (int32_t)i32(b + 0x1C);
    int32_t v99 = (int32_t)((uint32_t)v98 >> 0x18);
    i32(v15 + 0x1C) = (v98 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v99 - 1) & 0xFF) ? v99 : 0xFF) << 0x18);
    int32_t v109 = (int32_t)u32(b + 0x14);
    int32_t v110 = (int32_t)((uint32_t)v109 >> 0x18);
    i32(v15 + 0x20) = (v109 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v110 - 1) & 0xFF) ? v110 : 0xFF) << 0x18);
    int32_t v120 = (int32_t)u32(b + 0x30);
    int32_t v121 = (int32_t)((uint32_t)v120 >> 0x18);
    i32(v15 + 0x24) = (v120 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v121 - 1) & 0xFF) ? v121 : 0xFF) << 0x18);
    int32_t v131 = (int32_t)u32(b + 0x18);
    int32_t v132 = (int32_t)((uint32_t)v131 >> 0x18);
    i32(v15 + 0x28) = (v131 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v132 - 1) & 0xFF) ? v132 : 0xFF) << 0x18);
    int32_t v142 = (int32_t)u32(b + 0x34);
    int32_t v143 = (int32_t)((uint32_t)v142 >> 0x18);
    i32(v15 + 0x2C) = (v142 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v143 - 1) & 0xFF) ? v143 : 0xFF) << 0x18);
    int32_t v153 = (int32_t)u32(b + 0x14);
    int32_t v154 = (int32_t)((uint32_t)v153 >> 0x18);
    i32(v15 + 0x30) = (v153 & 0xFFFFFF) | (((uint32_t)0x1E < (uint32_t)((v154 - 1) & 0xFF) ? v154 : 0xFF) << 0x18);
    i32(v15 + 0x38) = i32(b + 8);
    i32(v15 + 0x3C) = i32(b + 0x1C);
    i32(v15 + 0x40) = i32(b + 0x38);
    i32(v15 + 0x44) = i32(b + 0x20);
    i32(v15 + 0x48) = i32(b + 0x24);
    i32(v15 + 0x4C) = i32(b + 0x3C);
    int32_t v168 = i32(b + 0x40);
    int32_t v169 = i32(b + 0x44);
    i32(v15 + 0x54) = 0;
    i32(v15 + 0x50) = v168;
    i32(v15 + 0x58) = 0;
    i32(v15 + 0x5C) = 0;
    if (v169 != 0) {
        if (call(f_003A7E80, 0x292830, v169, 0x4134C8 /* ".img" */) == 0) {
            if (call(f_003A7E80, 0x292854, i32(b + 0x44), 0x4134D0 /* ".art" */) == 0) {
                v168 = call(f_00347828, 0x292874, i32(b + 0x44));
                i32(v15 + 0x54) = v168;
            } else {
                v168 = call(f_0029C778, 0x292864, i32(b + 0x44));
                i32(v15 + 0x5C) = v168;
            }
        } else {
            v168 = call(f_00349078, 0x292840, i32(b + 0x44));
            i32(v15 + 0x58) = v168;
        }
    }
    return ret(v168);
}
DECOMP_PORT(00292538, kDiffNoResult)

// StyleTextBounds
static void decomp_00292890(void) {
    Frame frame(0x8E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v258;
    int32_t v260;
    int32_t v5;
    int32_t v266;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v33;
    int32_t v40;
    int32_t v45;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    int32_t v55;
    int32_t v57;
    int32_t v60;
    int32_t v64;
    int32_t v70;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t v80;
    int32_t v83;
    int32_t v91;
    int32_t v92;
    int32_t v103;
    int32_t v108;
    int32_t v124;
    int32_t v127;
    int32_t v130;
    int32_t v135;
    int32_t v136;
    int32_t v138;
    int32_t v142;
    int32_t v143;
    int32_t v161;
    int32_t v162;
    Num r175;
    int32_t v178;
    int32_t v188;
    int32_t v193;
    int32_t v194;
    int32_t v195;
    int32_t v197;
    int32_t v200;
    int32_t v205;
    int32_t v207;
    int32_t v208;
    int32_t v213;
    int32_t v217;
    int32_t v222;
    int32_t v226;
    int32_t v228;
    int32_t v230;
    int32_t v232;
    int32_t v252;
    int32_t v253;
    int32_t v255;
    i32(frame.sp + 0x808) = c;
    v5 = b;
    i32(frame.sp + 0x80C) = d;
    i32(frame.sp + 0x810) = e;
    i32(frame.sp + 0x814) = f;
    i32(frame.sp + 0x818) = g;
    i32(frame.sp + 0x81C) = h;
    i32(frame.sp + 0x820) = c;
    v29 = d;
    v30 = c;
    v31 = self * 0x60 + 0x4A1CB0;
    v32 = i32(v31 + 0x54);
    v33 = v29;
    if (v32 == 0) {
        v60 = i32(v31 + 0x58);
        if (v60 != 0) {
            v64 = v30 + call(f_0034A098, 0x292984, v60);
            v30 = v64 >= v30 ? v64 : v30;
            v70 = v33 + call(f_0034A080, 0x292998, i32(v31 + 0x58));
            v33 = v70 >= v33 ? v70 : v33;
        }
    } else {
        call(f_00348660, 0x292918, v32, frame.sp + 0x800, frame.sp + 0x804);
        v40 = call(f_003486B8, 0x292920, i32(v31 + 0x54));
        v45 = call(f_003486A0, 0x29292C, i32(v31 + 0x54));
        v50 = v33 - i32(frame.sp + 0x804);
        v51 = v50 + v45;
        v52 = v33 < v50;
        v54 = v30 - i32(frame.sp + 0x800);
        v33 = v51 >= v33 ? v51 : v33;
        v55 = v54 + v40;
        v57 = v30 < v54;
        v29 = v52 == 0 ? v50 : v29;
        v30 = v55 >= v30 ? v55 : v30;
        i32(frame.sp + 0x820) = v57 == 0 ? v54 : (int32_t)i32(frame.sp + 0x820);
    }
    v72 = v5;
    if (v5 != 0) {
        v73 = i8(v5);
        i32(frame.sp + 0x824) = 0;
        v74 = 0;
        v75 = u8(v5);
        if (v73 == 0) {
            v76 = i32(v31 + 4);
            v83 = v74 + 1;
        } else {
            v76 = i32(v31 + 4);
            v77 = v75;
            for (;;) {
                ++v72;
                v80 = u8(v72);
                v74 = (int8_t)v77 == 0xA ? v74 + 1 : v74;
                v77 = v80;
                if (v80 == 0) {
                    v83 = v74 + 1;
                    break;
                }
            }
        }
        if (v76 == 0) {
            v91 = i32(v31 + 8);
        } else {
            i32(frame.sp + 0x824) = call(f_0020B6B8, 0x292A0C, v76) * v83;
            v91 = i32(v31 + 8);
        }
        v92 = 0;
        if (v91 != 0) {
            if (!(f32(v31 + 0x34) <= 1.0f)) {
                v92 = 0;
                v103 = call(f_0029B2C8, 0x292A5C, v91);
                v108 = call(f_0029B2C8, 0x292A68, i32(v31 + 8));
                f32(frame.sp + 0x824) = bits(to_int(to_float(v103 * v83) * f32(v31 + 0x34) / to_float(v108)));
            } else {
                i32(frame.sp + 0x824) = call(f_0029B2C8, 0x292A48, v91) * v83;
            }
        }
        if (v83 <= 0) {
            v193 = i32(v31 + 0x38);
        } else {
            v124 = v83;
            for (;;) {
                v127 = call(f_003A74B8, 0x292ABC, v5, 0xA);
                v130 = v127 - v5;
                if (v127 == 0) v130 = call(f_003A78A0, 0x292ACC, v5);
                v135 = i32(v31 + 4);
                v136 = v5;
                if (v135 != 0) {
                    v138 = call(f_0020B800, 0x292AE4, v135, v136, v130);
                    v92 = v138 >= v92 ? v138 : v92;
                }
                v142 = i32(v31 + 8);
                v143 = v5;
                if (v142 != 0) {
                    if (!(f32(v31 + 0x34) <= 1.0f)) {
                        call(f_003A7C70, 0x292B50, frame.sp, v5, v130);
                        i8(frame.sp + v130) = 0;
                        r175 = call_f(f_0029B2D0, 0x292B6C, v142, frame.sp, Num(1.0f));
                        v178 = call(f_0029B2C8, 0x292B78, i32(v31 + 8));
                        v161 = to_int(r175 * f32(v31 + 0x34) / to_float(v178));
                        v162 = v161 < v92;
                    } else {
                        call(f_003A7C70, 0x292B18, frame.sp, v5, v130);
                        i8(frame.sp + v130) = 0;
                        v161 = to_int(call_f(f_0029B2D0, 0x292B34, v142, frame.sp, Num(1.0f)));
                        v162 = v161 < v92;
                    }
                    v92 = v162 == 0 ? v161 : v92;
                    v143 = v5;
                }
                v188 = call(f_003A74B8, 0x292BB0, v143, 0xA);
                --v124;
                v5 = v188 != 0 ? v188 + 1 : 0;
                if (v124 == 0) {
                    v193 = i32(v31 + 0x38);
                    break;
                }
            }
        }
        v194 = 0;
        v195 = 0;
        v197 = v193;
        if ((v193 & 2) == 0) {
            v200 = 0 - v92;
            if ((v193 & 4) != 0) v194 = (v200 + (int32_t)((uint32_t)v200 >> 0x1F)) >> 1;
        } else {
            v194 = 0 - v92;
        }
        v205 = i32(frame.sp + 0x824);
        if ((v197 & 0x40) == 0) {
            v207 = i32(frame.sp + 0x824);
            if ((v193 & 0x10) != 0) {
                v208 = 0 - v207;
                v195 = (v208 + (int32_t)((uint32_t)v208 >> 0x1F)) >> 1;
                goto L292C68;
            }
            if ((v193 & 0x20) == 0) goto L292C68;
            v213 = i32(v31 + 4);
            v195 = 0;
            if (v213 != 0) v195 = 0 - call(f_0020B790, 0x292C48, v213);
            v217 = i32(v31 + 8);
            if (v217 == 0) goto L292C68;
            v205 = call(f_0029B2C0, 0x292C60, v217);
        }
        v195 = 0 - v205;
L292C68:
        v222 = call(f_0020B870, 0x292C74, i32(v31 + 4), 0x413518);
        v226 = i32(v31 + 0x4C);
        v228 = i32(v31 + 0x44);
        v230 = i32(v31 + 0x50);
        v232 = i32(v31 + 0x48);
        v252 = i32(frame.sp + 0x80C) + (v230 >= v232 ? v230 : v232) + (i32(frame.sp + 0x824) + v195);
        v253 = i32(frame.sp + 0x808) + v194 + (v228 >= v226 ? v226 : v228);
        v255 = i32(frame.sp + 0x820);
        v258 = i32(frame.sp + 0x80C) + v195 + (v232 >= v230 ? v230 : v232);
        v260 = i32(frame.sp + 0x808) + (v226 >= v228 ? v226 : v228) + (v92 + ((v222 + (int32_t)((uint32_t)(v222 + 1) >> 0x1F) + 1) >> 1) + v194);
        i32(frame.sp + 0x820) = v255 >= v253 ? v253 : v255;
        v30 = v260 >= v30 ? v260 : v30;
        v29 = v29 >= v258 ? v258 : v29;
        v33 = v252 >= v33 ? v252 : v33;
    }
    v266 = i32(frame.sp + 0x810);
    i32(v266) = i32(frame.sp + 0x820);
    i32(i32(frame.sp + 0x818)) = v30;
    i32(i32(frame.sp + 0x814)) = v29;
    i32(i32(frame.sp + 0x81C)) = v33;
    return ret(v266);
}
DECOMP_PORT(00292890, 0)

// StyleImageWidth
static void decomp_00292D80(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v68;
    int32_t v69;
    int32_t v73;
    int32_t v75;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v36;
    Num r41;
    int32_t v42;
    int32_t v56;
    int32_t v58;
    int32_t v61;
    v18 = self * 0x60 + 0x4A1CB0;
    v19 = i32(v18 + 0x54);
    v20 = 0;
    if (v19 == 0) {
        v24 = i32(v18 + 0x58);
        if (v24 != 0) v20 = call(f_0034A098, 0x292DEC, v24);
    } else {
        v20 = call(f_003486B8, 0x292DCC, v19);
    }
    v28 = 0;
    if (b == 0) {
        v75 = v20;
    } else {
        v29 = i32(v18 + 4);
        v30 = 0;
        v31 = 0;
        if (v29 != 0) v31 = call(f_0020B870, 0x292E10, v29, b);
        v36 = i32(v18 + 8);
        if (v36 == 0) {
            v56 = i32(v18 + 0x38);
        } else {
            r41 = 1.0f;
            if (!(f32(v18 + 0x34) == 1.0f)) {
                v42 = call(f_0029B2C8, 0x292E48, v36);
                r41 = f32(v18 + 0x34) / to_float(v42);
                v36 = i32(v18 + 8);
            }
            v31 = to_int(call_f(f_0029B2D0, 0x292E70, v36, b, Num(1.0f)) * r41);
            v56 = i32(v18 + 0x38);
        }
        v58 = v56;
        if ((v56 & 2) == 0) {
            v61 = 0 - v31;
            if ((v56 & 4) != 0) v28 = (v61 + (int32_t)((uint32_t)v61 >> 0x1F)) >> 1;
        } else {
            v28 = 0 - v31;
        }
        if ((v58 & 1) == 0) {
            if ((v56 & 4) == 0) {
                v68 = i32(v18 + 0x4C);
                goto L292ED8;
            }
            v30 = (v31 + (int32_t)((uint32_t)v31 >> 0x1F)) >> 1;
        } else {
            v30 = v31;
        }
        v68 = i32(v18 + 0x4C);
L292ED8:
        v69 = i32(v18 + 0x44);
        v73 = (v68 >= v69 ? v68 : v69) + v30 - v28;
        v75 = v73 < v20 ? v20 : v73;
    }
    return ret(v75);
}
DECOMP_PORT(00292D80, 0)

// StyleImageHeight
static void decomp_00292F20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v131;
    int32_t v71;
    int32_t v72;
    int32_t v76;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v22;
    int32_t v89;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    Num r91;
    int32_t v94;
    int32_t v100;
    int32_t v38;
    int32_t v46;
    int32_t v47;
    Num r49;
    int32_t v113;
    int32_t v116;
    int32_t v57;
    int32_t v62;
    int32_t v127;
    v16 = self * 0x60 + 0x4A1CB0;
    v17 = i32(v16 + 0x54);
    v18 = 0;
    if (v17 == 0) {
        v22 = i32(v16 + 0x58);
        if (v22 != 0) v18 = call(f_0034A080, 0x292F84, v22);
    } else {
        v18 = call(f_003486A0, 0x292F64, v17);
    }
    v26 = v18;
    if (b != 0) {
        v27 = i32(v16 + 4);
        v28 = 0;
        if (v27 != 0) {
            v29 = i32(v16 + 0x38);
            if ((v29 & 8) == 0) {
                if ((v29 & 0x10) == 0) {
                    if ((v29 & 0x20) == 0) {
                        v46 = i32(v16 + 8);
                        goto L292FF4;
                    }
                    v28 = call(f_0020B740, 0x292FEC, v27);
                } else {
                    v38 = call(f_0020B6B8, 0x292FCC, v27);
                    v28 = ((int32_t)((uint32_t)v38 >> 0x1F) + v38) >> 1;
                }
            } else {
                v28 = call(f_0020B6B8, 0x292FB4, v27);
            }
        }
        v46 = i32(v16 + 8);
L292FF4:
        if (v46 == 0) {
            v57 = i32(v16 + 4);
        } else {
            v47 = i32(v16 + 0x38);
            r49 = f32(v16 + 0x34);
            if ((v47 & 8) == 0) {
                v28 = 0;
                if ((v47 & 0x10) != 0) {
                    if (!(r49 == 1.0f)) {
                        v28 = to_int(r49 * 0.5f);
                        v57 = i32(v16 + 4);
                        goto L2930AC;
                    }
                    v62 = call(f_0029B2C8, 0x293078, v46);
                    v28 = ((int32_t)((uint32_t)v62 >> 0x1F) + v62) >> 1;
                }
            } else {
                if (!(r49 == 1.0f)) {
                    v28 = to_int(r49);
                    v57 = i32(v16 + 4);
                    goto L2930AC;
                }
                v28 = call(f_0029B2C8, 0x293030, v46);
            }
            v57 = i32(v16 + 4);
        }
L2930AC:
        v71 = 0;
        if (v57 != 0) {
            v72 = i32(v16 + 0x38);
            if ((v72 & 0x10) == 0) {
                if ((v72 & 0x20) == 0) {
                    if ((v72 & 0x40) == 0) {
                        v89 = i32(v16 + 8);
                        goto L29310C;
                    }
                    v71 = call(f_0020B6B8, 0x293104, v57);
                } else {
                    v71 = call(f_0020B790, 0x2930EC, v57);
                }
            } else {
                v76 = call(f_0020B6B8, 0x2930CC, v57);
                v71 = ((int32_t)((uint32_t)v76 >> 0x1F) + v76) >> 1;
            }
        }
        v89 = i32(v16 + 8);
L29310C:
        if (v89 == 0) {
            v113 = i32(v16 + 0x50);
        } else {
            r91 = 1.0f;
            if (f32(v16 + 0x34) == 1.0f) {
                v100 = i32(v16 + 0x38);
            } else {
                v94 = call(f_0029B2C8, 0x293138, v89);
                r91 = f32(v16 + 0x34) / to_float(v94);
                v100 = i32(v16 + 0x38);
            }
            if ((v100 & 0x10) == 0) {
                if ((v100 & 0x20) == 0) {
                    v71 = 0;
                    if ((v100 & 0x40) == 0) {
                        v113 = i32(v16 + 0x50);
                        goto L2931E0;
                    }
                    v116 = call(f_0029B2C8, 0x2931BC, i32(v16 + 8));
                } else {
                    v116 = call(f_0029B2C0, 0x2931A4, i32(v16 + 8));
                }
                v71 = to_int(to_float(v116) * r91);
                v113 = i32(v16 + 0x50);
            } else {
                v71 = to_int(to_float(call(f_0029B2C8, 0x293164, i32(v16 + 8))) * r91 * 0.5f);
                v113 = i32(v16 + 0x50);
            }
        }
L2931E0:
        v127 = i32(v16 + 0x48);
        v131 = (v113 >= v127 ? v113 : v127) + v71 + v28;
        v26 = v131 < v18 ? v18 : v131;
    }
    return ret(v26);
}
DECOMP_PORT(00292F20, 0)
