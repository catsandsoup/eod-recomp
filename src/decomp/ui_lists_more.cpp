// Lists and tables that scroll.
// State: 0x4A182C, 0x4A1814, 0x3DD5E8, 0x4A1918, 0x4A1B28, 0x4A1AD4.
// Called by: dialogs, ui_layout, ui_loading, ui_lists, widgets_scroll, menu_players, menu_eves, widgets_events, menu_cars.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/window.h"
#include "layout/widget.h"
#include "layout/page.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_001326F8(void), f_00134708(void), f_00274980(void), f_00278558(void), f_00278958(void);
void f_00278D20(void), f_00278E28(void), f_00279338(void), f_00279648(void), f_002796B8(void), f_002796F8(void), f_00279768(void);
void f_002797A8(void), f_002797E0(void), f_00279818(void), f_00279850(void), f_00279CB0(void), f_00279D28(void), f_0027A0C8(void);
void f_0027A120(void), f_0027A1D8(void), f_0027A250(void), f_0027A288(void), f_0027A318(void), f_0027A360(void), f_0027A3A8(void);
void f_0027A3E0(void), f_0027A418(void), f_0027A450(void), f_0027B680(void), f_0027B6A8(void), f_0027B7E8(void), f_0027B880(void);
void f_0027C508(void), f_0027ED98(void), f_0027F950(void), f_0027FC80(void), f_0027FD30(void), f_0028D6E8(void), f_00291228(void);
void f_00291290(void), f_002913C0(void), f_002922A8(void), f_002922B0(void), f_002922D0(void), f_002922D8(void), f_002922E0(void);
void f_002922E8(void), f_002922F0(void), f_002922F8(void), f_00292308(void), f_00292890(void), f_002934F0(void), f_0032FFE0(void);
void f_0033F258(void), f_0033FED0(void), f_00342830(void), f_00347828(void), f_00347930(void), f_00347948(void), f_00348660(void);
void f_00348688(void), f_003486A0(void), f_003486B8(void), f_00348C40(void), f_00348D08(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// UiListsStaticInit
static void decomp_002785B0(void) {
    Frame frame(0x80);
    call(f_0027A450, 0x2785DC, 0x4A1830);
    i32(0x4A182C) = call(f_0027A1D8, 0x2785F4, 0xFF, 0xFF, 0, 0);
    call(f_0027A0C8, 0x278620, 0x4A1818, 0, 0x7B, 0, 0, 0);
    i32(0x4A1814) = call(f_0027A1D8, 0x278638, 0x7F, 0, 0, 0);
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x28) = 0;
    call(f_0027A120, 0x27868C, 0x3D7340, 0, 0, 0, 0, 0, 0, 0, Num(0.0f), Num(0.0f));
    call(f_00134708, 0x2786A4, 0x4A1808, setup_fix(0x410998 /* "UI:Ok" */));
    call(f_00134708, 0x2786BC, 0x4A17F8, setup_fix(0x4109A0 /* "UI:Cancel" */));
    call(f_00134708, 0x2786D4, 0x4A17E8, setup_fix(0x4109B0 /* "UI:Yes" */));
    call(f_00134708, 0x2786EC, 0x4A17D8, setup_fix(0x4109B8 /* "UI:No" */));
    call(f_00134708, 0x278704, 0x4A17C8, setup_fix(0x4109C0 /* "UI:Drat" */));
    call(f_00134708, 0x27871C, 0x4A17B8, setup_fix(0x4109C8 /* "UI:Return" */));
    call(f_00274980, 0x278754, 0x4A1798, 0x3D73F0, Num(0.0f), Num(100.0f), Num(1.0f), Num(0.0f), Num(1.0f));
    call(f_00278958, 0x278764, 0x4A1790);
    call(f_0027A250, 0x278778, 0x4A1780, 0);
    int32_t v124 = 0x4A1600;
    int32_t v125 = 0xF;
    for (;;) {
        call(f_00278558, 0x2787A4, v124);
        v124 += 0x18;
        --v125;
        if (v125 == -1) return ret(call(f_00279CB0, 0x2787E4, 0x4A15F0, 0, 0, 0));
    }
}
DECOMP_PORT(002785B0, 0)

// RectangleFill
static void decomp_00278808(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x278844, b);
    int32_t v20 = call(f_00279850, 0x278850, self);
    int32_t v25 = call(f_00279818, 0x278860, self);
    int32_t v30 = call(f_00279850, 0x278870, self);
    int32_t v35 = call(f_002797E0, 0x278880, self);
    int32_t v40 = call(f_00279818, 0x278890, self);
    int32_t v45 = call(f_002797A8, 0x2788A0, self);
    return ret(call(f_0033FED0, 0x2788C8, v20, v25, v30 + v35, v40 + v45, colours::grey()));
}
DECOMP_PORT(00278808, 0)

// TwoOptionChoiceDestroy
static void decomp_002788F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410A98;
    return ret(call(f_00279648, 0x278934, self, b));
}
DECOMP_PORT(002788F8, 0)

// TwoOptionChoiceInit
static void decomp_00278958(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_002796B8, 0x27897C, self);
    i32(self) = 0x410A98;
    i32(self + 4) = 0;
    return ret(self);
}
DECOMP_PORT(00278958, kDiffNoResult)

// UiRunWindow
static void decomp_002789B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(frame.sp) = call(f_0027C508, 0x2789DC, self);
    if (i32(0x4A1918) != 0) call(f_0032FFE0, 0x2789F8);
    return ret(i32(frame.sp));
}
DECOMP_PORT(002789B8, 0)

// FadeTimeInit
static void decomp_00278A28(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    i32(self) = b;
    f32(self + 4) = x0;
    return ret(call(f_003A5FD0, 0x278A70, self + 8, 0, 0x10));
}
DECOMP_PORT(00278A28, kDiffNoResult)

// CustomInit
static void decomp_00278A98(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    call(f_002913C0, 0x278B08, self, b, c, b + e, c + f, d);
    widget::kind(self) = 0x410AB0;
    i32(self + 0x24C) = g;
    i32(g + 0x10) = self;
    i32(g) = b;
    i32(g + 4) = c;
    i32(g + 8) = e;
    i32(g + 0xC) = f;
    return ret(self);
}
DECOMP_PORT(00278A98, 0)

// CanvasImageInit
static void decomp_00278B70(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00278D20, 0x278BA4, self);
    i32(self) = 0x410B30;
    if (call(f_001326F8, 0x278BBC, b) == 0) {
        i32(self + 4) = 0;
        i32(self + 8) = 0;
    } else {
        i32(self + 4) = call(f_00348D08, 0x278BD0, b);
        i32(self + 8) = quotient(i32(i32(self + 4) + 0xC), c);
    }
    i32(self + 0xC) = c;
    return ret(self);
}
DECOMP_PORT(00278B70, 0)

// FileImageInit
static void decomp_00278C30(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00278D20, 0x278C5C, self);
    i32(self) = 0x410B58;
    i32(self + 4) = call(f_00347828, 0x278C74, b);
    return ret(self);
}
DECOMP_PORT(00278C30, 0)

// StyleImageInit
static void decomp_00278CA8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00278D20, 0x278CDC, self);
    i32(self) = 0x410B80;
    i32(self + 8) = b;
    i32(self + 4) = c;
    return ret(self);
}
DECOMP_PORT(00278CA8, 0)

// UiImageInit
static void decomp_00278D20(void) {
    const int32_t self = arg(0);
    i32(self) = 0x410BA8;
    return ret(self);
}
DECOMP_PORT(00278D20, kDiffNoResult)

// HotKeyInit
static void decomp_00278D60(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_002913C0, 0x278DC0, self, 0, 0, 0, 0, 0);
    widget::kind(self) = 0x410BC8;
    call(f_00278E28, 0x278DE4, self + 0x250, b, d);
    i16(self + 0x24C) = c & 0xFFFF;
    return ret(self);
}
DECOMP_PORT(00278D60, 0)

// HotKeyActionInit
static void decomp_00278E28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 4) = b;
    i32(self) = c;
    return ret(self);
}
DECOMP_PORT(00278E28, kDiffNoResult)

// WindowIsOverlay
static void decomp_00278E68(void) {
    const int32_t self = arg(0);
    return ret(window::is_overlay(self));
}
DECOMP_PORT(00278E68, 0)

// WindowGetWidth
static void decomp_00278EA0(void) {
    const int32_t self = arg(0);
    return ret(window::width(self));
}
DECOMP_PORT(00278EA0, 0)

// WindowSetFadeFunction
static void decomp_00278ED8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    window::fade_function(self) = b;
    return ret(self);
}
DECOMP_PORT(00278ED8, kDiffNoResult)

// WindowSetAnimation
static void decomp_00278F08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    window::fade(self) = b;
    return ret(self);
}
DECOMP_PORT(00278F08, kDiffNoResult)

// WindowSetCloseFunction
static void decomp_00278F38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    window::close_function(self) = b;
    return ret(self);
}
DECOMP_PORT(00278F38, kDiffNoResult)

// WindowSetOpenFunction
static void decomp_00278F68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    window::open_function(self) = b;
    return ret(self);
}
DECOMP_PORT(00278F68, kDiffNoResult)

// WindowSetPumpFunction
static void decomp_00278F98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    window::pump_function(self) = b;
    return ret(self);
}
DECOMP_PORT(00278F98, kDiffNoResult)

// WholeNumberSourceSetFraction
static void decomp_00278FC8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    i32(i32(self + 4)) = to_int(x0 * to_float(i32(self + 0xC) - i32(self + 8))) + i32(self + 8);
    return ret_f(x0, self);
}
DECOMP_PORT(00278FC8, kDiffFloatRet)

// WholeNumberSourceGetFraction
static void decomp_00279028(void) {
    const int32_t self = arg(0);
    return ret_f(to_float(i32(i32(self + 4)) - i32(self + 8)) / to_float(i32(self + 0xC) - i32(self + 8)), self);
}
DECOMP_PORT(00279028, kDiffFloatRet)

// WholeNumberSourceCanDecrease
static void decomp_00279090(void) {
    const int32_t self = arg(0);
    int32_t v9;
    if (i32(self + 8) != i32(i32(self + 4))) {
        v9 = 1;
    } else {
        v9 = 0;
    }
    return ret(v9);
}
DECOMP_PORT(00279090, 0)

// WholeNumberSourceCanIncrease
static void decomp_002790E8(void) {
    const int32_t self = arg(0);
    int32_t v9;
    if (i32(self + 0xC) != i32(i32(self + 4))) {
        v9 = 1;
    } else {
        v9 = 0;
    }
    return ret(v9);
}
DECOMP_PORT(002790E8, 0)

// WholeNumberSourceDecrease
static void decomp_00279140(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13 = call(f_0027A318, 0x279174, i32(i32(self + 4)) - 1, i32(self + 0xC));
    int32_t v18 = call(f_0027A360, 0x279184, i32(self + 8), v13);
    i32(i32(self + 4)) = v18;
    return ret(v18);
}
DECOMP_PORT(00279140, 0)

// WholeNumberSourceIncrease
static void decomp_002791A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13 = call(f_0027A318, 0x2791DC, i32(i32(self + 4)) + 1, i32(self + 0xC));
    int32_t v18 = call(f_0027A360, 0x2791EC, i32(self + 8), v13);
    i32(i32(self + 4)) = v18;
    return ret(v18);
}
DECOMP_PORT(002791A8, 0)

// WholeNumberSourceGetWatched
static void decomp_00279210(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(b) = i32(self + 4);
    i32(c) = 4;
    return ret(self);
}
DECOMP_PORT(00279210, 0)

// WholeNumberSourceInit
static void decomp_00279250(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_00279768, 0x279294, self);
    i32(self) = 0x410A38;
    i32(self + 0x10) = e;
    i32(self + 4) = b;
    i32(self + 8) = c;
    i32(self + 0xC) = d;
    return ret(self);
}
DECOMP_PORT(00279250, 0)

// WholeNumberSourceDestroy
static void decomp_002792E8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_002796F8, 0x279318, self, b));
}
DECOMP_PORT(002792E8, 0)

// RoundToStep
static void decomp_00279338(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    return ret_f(to_float(to_int(x0 / x1 + 0.5f)) * x1, self);
}
DECOMP_PORT(00279338, kDiffFloatRet | kDiffNoResult)

// DecimalNumberSourceCanDecrease
static void decomp_002793A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v14;
    if (call(f_0027A288, 0x2793CC, Num(f32(self + 0xC)), Num(f32(i32(self + 0x18)))) == 0) {
        v14 = 1;
    } else {
        v14 = 0;
    }
    return ret(v14);
}
DECOMP_PORT(002793A0, 0)

// DecimalNumberSourceCanIncrease
static void decomp_00279410(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v14;
    if (call(f_0027A288, 0x27943C, Num(f32(self + 0x10)), Num(f32(i32(self + 0x18)))) == 0) {
        v14 = 1;
    } else {
        v14 = 0;
    }
    return ret(v14);
}
DECOMP_PORT(00279410, 0)

// DecimalNumberSourceDecrease
static void decomp_00279480(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r17 = call_f(f_00279338, 0x2794BC, self, Num(f32(i32(self + 0x18)) - f32(self + 0x14)), Num(f32(self + 0x14)));
    Num r22 = call_f(f_0027A3E0, 0x2794CC, Num(f32(self + 0xC)), r17);
    int32_t v23 = i32(self + 0x18);
    f32(v23) = r22;
    return ret_f(r22, v23);
}
DECOMP_PORT(00279480, kDiffFloatRet)

// DecimalNumberSourceIncrease
static void decomp_002794F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r17 = call_f(f_00279338, 0x27952C, self, Num(f32(i32(self + 0x18)) + f32(self + 0x14)), Num(f32(self + 0x14)));
    Num r22 = call_f(f_0027A3A8, 0x27953C, Num(f32(self + 0x10)), r17);
    int32_t v23 = i32(self + 0x18);
    f32(v23) = r22;
    return ret_f(r22, v23);
}
DECOMP_PORT(002794F0, kDiffFloatRet)

// DecimalNumberSourceGetWatched
static void decomp_00279560(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(b) = i32(self + 0x18);
    i32(c) = 4;
    return ret(self);
}
DECOMP_PORT(00279560, 0)

// UITableRowsShown
static void decomp_002795A0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x10));
}
DECOMP_PORT(002795A0, 0)

// UITableRowSize
static void decomp_002795D8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(002795D8, 0)

// UITableRowCount
static void decomp_00279610(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(00279610, 0)

// ChoiceDestroy
static void decomp_00279648(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    int32_t v13 = b & 1;
    if (v13 != 0) v13 = call(f_0012DC30, 0x27968C, self);
    return ret(v13);
}
DECOMP_PORT(00279648, 0)

// ChoiceInit
static void decomp_002796B8(void) {
    const int32_t self = arg(0);
    i32(self) = 0x410C48;
    return ret(self);
}
DECOMP_PORT(002796B8, kDiffNoResult)

// NumberSourceDestroy
static void decomp_002796F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C60;
    int32_t v13 = b & 1;
    if (v13 != 0) v13 = call(f_0012DC30, 0x27973C, self);
    return ret(v13);
}
DECOMP_PORT(002796F8, 0)

// NumberSourceInit
static void decomp_00279768(void) {
    const int32_t self = arg(0);
    i32(self) = 0x410C60;
    return ret(self);
}
DECOMP_PORT(00279768, kDiffNoResult)

// RectangleHeight
static void decomp_002797A8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(002797A8, 0)

// RectangleWidth
static void decomp_002797E0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(002797E0, 0)

// RectangleTop
static void decomp_00279818(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(00279818, 0)

// RectangleLeft
static void decomp_00279850(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(00279850, 0)

// UiListsMoreUnusedZero1
static void decomp_00279888(void) {
    return ret(0);
}
DECOMP_PORT(00279888, 0)

// UiListsMoreUnusedZero2
static void decomp_002798B8(void) {
    return ret(0);
}
DECOMP_PORT(002798B8, 0)

// UiListsMoreUnusedZero3
static void decomp_002798F8(void) {
    return ret(0);
}
DECOMP_PORT(002798F8, 0)

// UiMoveKeep1
static void decomp_00279928(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279928, 0)

// UiMoveKeep2
static void decomp_00279950(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279950, 0)

// UiMoveKeep3
static void decomp_00279978(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279978, 0)

// UiMoveKeep4
static void decomp_002799A0(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(002799A0, 0)

// UiMoveKeep5
static void decomp_002799C8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(002799C8, 0)

// UiMoveKeep6
static void decomp_002799F8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(002799F8, 0)

// UiMoveKeep7
static void decomp_00279A28(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279A28, 0)

// UiMoveKeep8
static void decomp_00279A58(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279A58, 0)

// UiMoveKeep9
static void decomp_00279A88(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279A88, 0)

// UiMoveKeep10
static void decomp_00279AB8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279AB8, 0)

// UiMoveKeep11
static void decomp_00279AE0(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279AE0, 0)

// UiMoveKeep12
static void decomp_00279B08(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279B08, 0)

// PageMarkChanged
static void decomp_00279B30(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    return ret(call(f_0028D6E8, 0x279B64, self));
}
DECOMP_PORT(00279B30, 0)

// UiMoveKeep13
static void decomp_00279B88(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279B88, 0)

// UiMoveKeep14
static void decomp_00279BB0(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279BB0, 0)

// UiMoveKeep15
static void decomp_00279BD8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00279BD8, 0)

// PageDestroy
static void decomp_00279C00(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    int32_t v13 = b & 1;
    if (v13 != 0) v13 = call(f_0012DC30, 0x279C44, self);
    return ret(v13);
}
DECOMP_PORT(00279C00, 0)

// PageInit2
static void decomp_00279C70(void) {
    const int32_t self = arg(0);
    page::kind(self) = 0x3ED4F8;
    page::holder(self) = 0;
    return ret(self);
}
DECOMP_PORT(00279C70, kDiffNoResult)

// ThreeWordsSet
static void decomp_00279CB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self) = b;
    i32(self + 4) = c;
    i32(self + 8) = d;
    return ret(self);
}
DECOMP_PORT(00279CB0, 0)

// NamedCountsStep
static void decomp_00279CF8(void) {
    const int32_t self = arg(0);
    i32(self + 0x124) = i32(self + 0x124) + 1;
    return ret(self);
}
DECOMP_PORT(00279CF8, 0)

// CounterStep
static void decomp_00279D28(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = i32(self + 0xC) + 1;
    return ret(self);
}
DECOMP_PORT(00279D28, 0)

// CounterStart
static void decomp_00279D58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(self + 8) = 0;
    return ret(call(f_00279D28, 0x279D80, self));
}
DECOMP_PORT(00279D58, kDiffNoResult)

// ValueKind11
static void decomp_00279DA0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_0027A0C8, 0x279DE8, self, b, 0xB, c, 0, 0);
    return ret(self);
}
DECOMP_PORT(00279DA0, kDiffNoResult)

// ValueKind10
static void decomp_00279E18(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_0027A0C8, 0x279E60, self, b, 0xA, c, 0, 0);
    return ret(self);
}
DECOMP_PORT(00279E18, kDiffNoResult)

// ValueText
static void decomp_00279E90(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(frame.sp) = d;
    call(f_0027A0C8, 0x279EE0, self, b, 3, c, i32(frame.sp), 0);
    return ret(self);
}
DECOMP_PORT(00279E90, kDiffNoResult)

// ValueCheckBox
static void decomp_00279F10(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_0027A0C8, 0x279F68, self, b, 2, c, d, e);
    return ret(self);
}
DECOMP_PORT(00279F10, kDiffNoResult)

// ValueButton
static void decomp_00279FA0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_0027A0C8, 0x279FF0, self, b, 0, d, c, 0);
    return ret(self);
}
DECOMP_PORT(00279FA0, kDiffNoResult)

// ValueHotKey
static void decomp_0027A028(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_0027A0C8, 0x27A08C, self, 0x40F820, 6, d, c, b & 0xFFFF);
    return ret(self);
}
DECOMP_PORT(0027A028, kDiffNoResult)

// ValueSet
static void decomp_0027A0C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    i32(self + 4) = c;
    i32(self) = b;
    i32(self + 8) = d;
    i32(self + 0xC) = e;
    i32(self + 0x10) = f;
    return ret(self);
}
DECOMP_PORT(0027A0C8, kDiffNoResult)

// LayoutItemSet
static void decomp_0027A120(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v21 = i32(frame.sp + 0x20);
    int32_t v22 = i32(frame.sp + 0x28);
    int32_t v23 = i32(frame.sp + 0x30);
    int32_t v24 = i32(frame.sp + 0x38);
    int32_t v29 = i32(frame.sp + 0x40);
    int32_t v30 = i32(frame.sp + 0x48);
    i32(self) = b;
    i32(self + 4) = c;
    i32(self + 8) = d;
    i32(self + 0xC) = e;
    i32(self + 0x18) = f;
    i32(self + 0x10) = g;
    i32(self + 0x14) = h;
    i32(self + 0x1C) = v21;
    i32(self + 0x20) = v22;
    i32(self + 0x24) = v23;
    i32(self + 0x28) = v24;
    f32(self + 0x2C) = x0;
    f32(self + 0x30) = x1;
    i32(self + 0x34) = v29;
    i32(self + 0x38) = v30;
    i32(self + 0x3C) = 0;
    return ret(self);
}
DECOMP_PORT(0027A120, kDiffNoResult)

// PackColour
static void decomp_0027A1D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return ret(((self & 0xFF) << 0x18) | ((b & 0xFF) << 0x10) | ((c & 0xFF) * 0x100) | (d & 0xFF));
}
DECOMP_PORT(0027A1D8, 0)

// BlinkSet
static void decomp_0027A250(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self + 0xC) = 0;
    return ret(self);
}
DECOMP_PORT(0027A250, kDiffNoResult)

// NearlyEqual
static void decomp_0027A288(void) {
    Frame frame(0x30);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v19;
    if (!(call_f(f_0027A418, 0x27A2B8, Num(x0 - x1)) <= 1.1920929e-07f)) {
        v19 = 0;
    } else {
        v19 = 1;
    }
    return ret(v19);
}
DECOMP_PORT(0027A288, 0)

// MinInt
static void decomp_0027A318(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = self;
    if (b < v8) v8 = b;
    return ret(v8);
}
DECOMP_PORT(0027A318, 0)

// MaxInt
static void decomp_0027A360(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = self;
    if (v8 < b) v8 = b;
    return ret(v8);
}
DECOMP_PORT(0027A360, 0)

// MinFloat
static void decomp_0027A3A8(void) {
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v13
    return ret_f(min(x1, x0));
}
DECOMP_PORT(0027A3A8, kDiffFloatRet | kDiffNoResult)

// MaxFloat
static void decomp_0027A3E0(void) {
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v13
    return ret_f(max(x1, x0));
}
DECOMP_PORT(0027A3E0, kDiffFloatRet | kDiffNoResult)

// AbsFloat
static void decomp_0027A418(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v11
    return ret_f(abs(x0));
}
DECOMP_PORT(0027A418, kDiffFloatRet | kDiffNoResult)

// StaticInitAndReturn
static void decomp_0027A450(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00119290, 0x27A474, self);
    return ret(self);
}
DECOMP_PORT(0027A450, kDiffNoResult)

// TwoOptionChoiceNext
static void decomp_0027A4A0(void) {
    const int32_t self = arg(0);
    i32(self + 4) = i32(self + 4) ^ 1;
    return ret(self);
}
DECOMP_PORT(0027A4A0, 0)

// TwoOptionChoicePrevious
static void decomp_0027A4D0(void) {
    const int32_t self = arg(0);
    i32(self + 4) = i32(self + 4) ^ 1;
    return ret(self);
}
DECOMP_PORT(0027A4D0, 0)

// TwoOptionChoiceGetText
static void decomp_0027A500(void) {
    const int32_t self = arg(0);
    int32_t v8;
    if (i32(self + 4) == 0) {
        v8 = 0x40FFE8 /* "OPTION 1" */;
    } else {
        v8 = 0x40FFD8 /* "OPTION 2" */;
    }
    return ret(v8);
}
DECOMP_PORT(0027A500, 0)

// CustomMoveTo
static void decomp_0027A550(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00291290, 0x27A58C, self, b, c);
    i32(i32(self + 0x24C)) = b;
    int32_t v21 = i32(self + 0x24C);
    i32(v21 + 4) = c;
    return ret(v21);
}
DECOMP_PORT(0027A550, 0)

// CustomUpdate
static void decomp_0027A5C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x28), 0x27A600, i32(self + 0x24C), b));
}
DECOMP_PORT(0027A5C0, 0)

// CustomDraw
static void decomp_0027A620(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x24), 0x27A654, i32(self + 0x24C)));
}
DECOMP_PORT(0027A620, 0)

// CustomDrawOnCanvas
static void decomp_0027A670(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x20), 0x27A6B0, i32(self + 0x24C), b));
}
DECOMP_PORT(0027A670, 0)

// CustomCanFocus
static void decomp_0027A6D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x58), 0x27A704, i32(self + 0x24C)));
}
DECOMP_PORT(0027A6D0, 0)

// CustomKeyDown
static void decomp_0027A730(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    if (call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x54), 0x27A778, i32(self + 0x24C), b & 0xFFFF) == 0) {
        v23 = call(f_00291228, 0x27A79C);
    } else {
        v23 = 1;
    }
    return ret(v23);
}
DECOMP_PORT(0027A730, 0)

// CustomLostFocus
static void decomp_0027A7D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_002922F8, 0x27A7F4, self);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x4C), 0x27A810, i32(self + 0x24C)));
}
DECOMP_PORT(0027A7D0, 0)

// CustomGotFocus
static void decomp_0027A830(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00292308, 0x27A854, self);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x48), 0x27A870, i32(self + 0x24C)));
}
DECOMP_PORT(0027A830, 0)

// CustomMouseLeave
static void decomp_0027A890(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_002922A8, 0x27A8B4, self);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x44), 0x27A8D0, i32(self + 0x24C)));
}
DECOMP_PORT(0027A890, 0)

// CustomMouseEnter
static void decomp_0027A8F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_002922B0, 0x27A914, self);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x40), 0x27A930, i32(self + 0x24C)));
}
DECOMP_PORT(0027A8F0, 0)

// CustomMouseMove
static void decomp_0027A950(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002922D0, 0x27A98C);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x34), 0x27A9B0, i32(self + 0x24C), b, c));
}
DECOMP_PORT(0027A950, 0)

// CustomWatchedChanged
static void decomp_0027A9D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x18), 0x27AA24, i32(self + 0x24C), b, c));
}
DECOMP_PORT(0027A9D8, 0)

// CustomGetCursor
static void decomp_0027AA48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x50), 0x27AA7C, i32(self + 0x24C)));
}
DECOMP_PORT(0027AA48, 0)

// CustomRightUp
static void decomp_0027AAA8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002922D8, 0x27AAE4);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x3C), 0x27AB08, i32(self + 0x24C), b, c));
}
DECOMP_PORT(0027AAA8, 0)

// CustomRightDown
static void decomp_0027AB30(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002922E0, 0x27AB6C);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x38), 0x27AB90, i32(self + 0x24C), b, c));
}
DECOMP_PORT(0027AB30, 0)

// CustomLeftUp
static void decomp_0027ABB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002922E8, 0x27ABF4);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x30), 0x27AC18, i32(self + 0x24C), b, c));
}
DECOMP_PORT(0027ABB8, 0)

// CustomLeftDown
static void decomp_0027AC40(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002922F0, 0x27AC7C);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x2C), 0x27ACA0, i32(self + 0x24C), b, c));
}
DECOMP_PORT(0027AC40, 0)

// CustomCheckWatched
static void decomp_0027ACC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0027FD30, 0x27ACEC, self);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x1C), 0x27AD08, i32(self + 0x24C)));
}
DECOMP_PORT(0027ACC8, kDiffNoResult)

// CustomAdded
static void decomp_0027AD28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x14), 0x27AD5C, i32(self + 0x24C)));
}
DECOMP_PORT(0027AD28, kDiffNoResult)

// CustomClose
static void decomp_0027AD78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0x10), 0x27ADAC, i32(self + 0x24C)));
}
DECOMP_PORT(0027AD78, 0)

// CustomOpen
static void decomp_0027ADC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(i32(self + 0x24C) + 0x14) + 0xC), 0x27ADFC, i32(self + 0x24C)));
}
DECOMP_PORT(0027ADC8, 0)

// CustomDestroy
static void decomp_0027AE18(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_0027FC80, 0x27AE48, self, b));
}
DECOMP_PORT(0027AE18, 0)

// CanvasImageStillCount
static void decomp_0027AE68(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(0027AE68, 0)

// CanvasImageGetBounds
static void decomp_0027AEA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(d) = b;
    i32(e) = c;
    int32_t v19 = i32(d);
    if (i32(self + 4) != 0) v19 += i32(i32(self + 4) + 8);
    i32(f) = v19;
    i32(g) = i32(e) + i32(self + 8);
    return ret(b);
}
DECOMP_PORT(0027AEA0, 0)

// CanvasImageDrawOnCanvas
static void decomp_0027AF18(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(frame.sp) = (int32_t)((uint32_t)d % (uint32_t)i32(self + 0xC));
    int32_t v21 = i32(self + 4);
    if (v21 != 0) v21 = call(f_00342830, 0x27AF88, i32(self + 4), b, c - i32(self + 8) * i32(frame.sp));
    return ret(v21);
}
DECOMP_PORT(0027AF18, 0)

// CanvasImageDestroy
static void decomp_0027AFB0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410B30;
    if (i32(self + 4) != 0) call(f_0033F258, 0x27AFF4, i32(self + 4));
    return ret(call(f_0027B6A8, 0x27B004, self, b));
}
DECOMP_PORT(0027AFB0, 0)

// FileImageStillCount
static void decomp_0027B028(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    return ret(call(f_00348688, 0x27B04C, i32(self + 4)));
}
DECOMP_PORT(0027B028, 0)

// FileImageGetBounds
static void decomp_0027B078(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    call(f_00348660, 0x27B0E0, i32(self + 4), frame.sp, frame.sp + 4);
    i32(d) = b - i32(frame.sp);
    i32(e) = c - i32(frame.sp + 4);
    int32_t v38 = call(f_003486B8, 0x27B104, i32(self + 4));
    i32(f) = i32(d) + v38;
    int32_t v44 = call(f_003486A0, 0x27B11C, i32(self + 4));
    int32_t v48 = i32(e) + v44;
    i32(g) = v48;
    return ret(v48);
}
DECOMP_PORT(0027B078, 0)

// FileImageDrawOnCanvas
static void decomp_0027B160(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v18 = call(f_00348688, 0x27B19C, i32(self + 4));
    return ret(call(f_00347948, 0x27B1C4, i32(self + 4), b, c, modulo(d, v18), 0));
}
DECOMP_PORT(0027B160, 0)

// FileImageDestroy
static void decomp_0027B1F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410B58;
    call(f_00347930, 0x27B228, i32(self + 4));
    return ret(call(f_0027B6A8, 0x27B238, self, b));
}
DECOMP_PORT(0027B1F0, 0)

// StyleImageStillCount
static void decomp_0027B258(void) {
    return ret(4);
}
DECOMP_PORT(0027B258, 0)

// StyleImageGetBounds
static void decomp_0027B288(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    return ret(call(f_00292890, 0x27B2F8, i32(self + 8), i32(self + 4), b, c, d, e, f, g));
}
DECOMP_PORT(0027B288, 0)

// StyleImageDrawSized
static void decomp_0027B330(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(frame.sp) = 0;
    return ret(call(f_002934F0, 0x27B3AC, i32(self + 8), b, c, 0, e, f, i32(self + 4), g));
}
DECOMP_PORT(0027B330, 0)

// StyleImageDrawOnCanvas
static void decomp_0027B3E0(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0027B3E0, 0)

// StyleImageDestroy
static void decomp_0027B410(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410B80;
    return ret(call(f_0027B6A8, 0x27B44C, self, b));
}
DECOMP_PORT(0027B410, 0)

// UiImageStillCount
static void decomp_0027B470(void) {
    return ret(1);
}
DECOMP_PORT(0027B470, 0)

// UiImageContains
static void decomp_0027B4A0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v25 = i32(i32(self) + 0x14);
    call_at(v25, 0x27B510, self, b, c, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, v25);
    int32_t v36 = 0;
    if (d >= i32(frame.sp) && d < i32(frame.sp + 8) && e >= i32(frame.sp + 4) && e < i32(frame.sp + 0xC)) v36 = 1;
    return ret(v36);
}
DECOMP_PORT(0027B4A0, 0)

// UiImageDraw
static void decomp_0027B590(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0027B590, 0)

// UiImageDrawSized
static void decomp_0027B5C8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(frame.sp) = e;
    i32(frame.sp + 4) = f;
    call(f_0027B680, 0x27B61C, frame.sp);
    call(f_0027B680, 0x27B62C, frame.sp + 4);
    return ret(call_at(i32(i32(self) + 0x10), 0x27B654, self, b, c, d, g));
}
DECOMP_PORT(0027B5C8, 0)

// UiMoveKeep16
static void decomp_0027B680(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0027B680, kDiffNoResult)

// UiImageDestroy
static void decomp_0027B6A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410BA8;
    int32_t v13 = b & 1;
    if (v13 != 0) v13 = call(f_0012DC30, 0x27B6EC, self);
    return ret(v13);
}
DECOMP_PORT(0027B6A8, 0)

// HotKeyKeyDown
static void decomp_0027B718(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    if ((b & 0xFFFF) != u16(self + 0x24C)) {
        v20 = 0;
    } else {
        call(f_0027B7E8, 0x27B760, self + 0x250, 1);
        v20 = 1;
    }
    return ret(v20);
}
DECOMP_PORT(0027B718, 0)

// HotKeyDestroy
static void decomp_0027B798(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_0027FC80, 0x27B7C8, self, b));
}
DECOMP_PORT(0027B798, 0)

// HotKeyActionRun
static void decomp_0027B7E8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v19;
    if (i32(self) != 0) {
        int32_t v13 = call(f_0027B880, 0x27B828, self);
        v19 = call_at(i32(self), 0x27B838, v13);
        if (v19 == 0) return ret(v19);
    }
    int32_t v23 = call(f_0027B880, 0x27B854, self);
    v19 = call(f_0027F950, 0x27B860, v23);
    return ret(v19);
}
DECOMP_PORT(0027B7E8, 0)

// HotKeyActionValue
static void decomp_0027B880(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(0027B880, 0)

// UiMoveKeep17
static void decomp_0027B8B8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0027B8B8, 0)

// WindowReady
static void decomp_0027B8E0(void) {
    i32(0x4A1B28) = 0;
    return tail(f_0027ED98, window::active());
}
DECOMP_PORT(0027B8E0, 0)
