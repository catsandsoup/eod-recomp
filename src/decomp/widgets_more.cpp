// Backgrounds, tabs, circles and sliders.
// Files: tabs.gtx, top_tab.art, tab_box.art, slider1.img, slider2.img, slider.img, ibeam.img.
// Memory it takes, bytes: "WidgetNotify::old_data" 4, "WidgetNotify::old_data" 16.
// State: 0x3DC984, 0x3DC980, 0x4A1B80, 0x4A1B4C, 0x4A1B44, 0x4A1B48, 0x4A1B58, 0x4A1B50, 0x4A1B54, 0x411440.
// Called by: ui_layout, car_viewer, paint_shop, widgets_scroll, ui_loading, widgets, widgets_events, menu_race, menu_players.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/widget.h"
#include "layout/page.h"

extern "C" {
void f_00119290(void), f_0012E7D0(void), f_001A8900(void), f_001A8AD0(void), f_001AA160(void), f_002718F8(void), f_00273758(void);
void f_00274938(void), f_00275548(void), f_00275580(void), f_002755B8(void), f_0027B7E8(void), f_0027E798(void), f_0027E888(void);
void f_0027EE68(void), f_0027EF38(void), f_0027F010(void), f_0027F950(void), f_0027FB88(void), f_0027FC80(void), f_0027FD30(void);
void f_002800C0(void), f_00282CD0(void), f_00286320(void), f_0028AEB0(void), f_0028AF30(void), f_0028B3D8(void), f_0028BA68(void);
void f_0028CA38(void), f_0028DD40(void), f_002912F8(void), f_00293F68(void), f_00294798(void), f_002947A8(void), f_002948E8(void);
void f_00294BC8(void), f_00294D40(void), f_00294D68(void), f_002972C0(void), f_00297610(void), f_002979A8(void), f_00297BD0(void);
void f_00298900(void), f_00298B00(void), f_002991B0(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void), f_0029C778(void);
void f_0029C968(void), f_0029CA40(void), f_0029DC50(void), f_0029DD80(void), f_0029E138(void), f_0029E6E0(void), f_00331DF0(void);
void f_00331E48(void), f_00335298(void), f_00337718(void), f_0033C150(void), f_00345E40(void), f_00348598(void), f_00348C40(void);
void f_00349078(void), f_0034A080(void), f_0034A098(void), f_0034A0B0(void), f_0034A0C8(void), f_0034DEC0(void), f_0034DFE0(void);
void f_0034F710(void), f_0034F760(void), f_00351320(void), f_00355290(void), f_003886B8(void), f_00388718(void), f_0039BB28(void);
void f_0039BD68(void), f_003A5E1C(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void);
}

using namespace decomp_lang;

// ColorBackgroundInit
static void decomp_0028A460(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r59;
    widget::kind(self) = 0x413380;
    int32_t v11 = i32(b + 8);
    int32_t v12 = i32(b + 0xC);
    call(f_002912F8, 0x28A4A4, self, v11, v12, v11 + i32(b + 0x14), v12 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    widget::kind(self) = 0x411A00;
    call(f_002979A8, 0x28A4CC, self + 0x24C, self + 0x250, widget::left(self), widget::top(self));
    i32(self + 0x25C) = -1;
    f32(self + 0x258) = to_float(widget::bottom(self) - widget::top(self));
    f32(self + 0x254) = to_float(widget::right(self) - widget::left(self));
    if (b != -64) i32(self + 0x25C) = call(f_00355290, 0x28A520, b + 0x40, 0);
    if ((uint32_t)(i32(self + 0x25C) + 2) < (uint32_t)2) call(f_00331E48, 0x28A540, 0x411820 /* "Widget: ColorBackground can't find texture" */);
    int32_t v56 = i32(b + 0x9C);
    if (v56 < 0) {
        Num r63 = to_float((v56 & 1) | (int32_t)((uint32_t)v56 >> 1));
        r59 = r63 + r63;
    } else {
        r59 = to_float(v56);
    }
    f32(self + 0x260) = r59 * 0.1f;
    f32(self + 0x264) = call_f(f_0029E6E0, 0x28A594);
    int32_t v71 = call(f_002947A8, 0x28A59C);
    int32_t v76 = i32(b + 0xB0);
    i32(self + 0x268) = v71;
    f32(self + 0x274) = 0.0f;
    i32(self + 0x26C) = 1;
    f32(self + 0x270) = 0.0f;
    if (v76 == 0) {
        i32(self + 0x278) = 0;
    } else {
        i32(self + 0x278) = 1;
    }
    return ret(self);
}
DECOMP_PORT(0028A460, 0)

// ColorBackgroundDestroy
static void decomp_0028A5E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411A00;
    call(f_00294BC8, 0x28A60C, i32(self + 0x268));
    int32_t v15 = i32(self + 0x25C);
    if ((uint32_t)(v15 + 2) >= (uint32_t)2) call(f_00351320, 0x28A628, v15);
    i32(self + 0x25C) = -1;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(0028A5E0, 0)

// ColorBackgroundDraw
static void decomp_0028A650(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    Num r118;
    Num r20 = call_f(f_0029E6E0, 0x28A694);
    int32_t v23 = (uint32_t)(i32(self + 0x25C) + 2) < (uint32_t)2;
    if (v23 == 0) {
        Num r29 = (r20 - f32(self + 0x264)) / f32(self + 0x260);
        if (i32(self + 0x26C) == 0) {
            Num r37 = f32(self + 0x270) - r29;
            f32(self + 0x270) = r37;
            if (r37 < 0.0f) {
                f32(self + 0x270) = 0.0f;
                i32(self + 0x26C) = 1;
            }
        } else {
            Num r33 = f32(self + 0x270) + r29;
            f32(self + 0x270) = r33;
            if (1.0f < r33) {
                f32(self + 0x270) = 1.0f;
                i32(self + 0x26C) = 0;
            }
        }
        int32_t v44 = draw_state::screen_height();
        int32_t v54 = i32(self + 0x268);
        Num r57 = to_float(0 - draw_state::screen_width()) * 0.5f;
        i32(v54 + 4) = 0;
        Num r58 = to_float(0 - v44) * 0.5f;
        f32(v54 + 0x20) = 1.0f;
        f32(v54) = 1.0f;
        i32(v54 + 8) = 0;
        i32(v54 + 0xC) = 0;
        f32(v54 + 0x10) = 1.0f;
        i32(v54 + 0x14) = 0;
        i32(v54 + 0x18) = 0;
        i32(v54 + 0x1C) = 0;
        i32(v54 + 0x24) = 0;
        i32(v54 + 0x28) = 0;
        i32(v54 + 0x2C) = 0;
        f32(frame.sp) = r57;
        f32(frame.sp + 4) = r58;
        i32(frame.sp + 8) = 0;
        if (frame.sp + 0x10 != frame.sp) {
            Num r80 = f32(frame.sp + 8);
            f32(frame.sp + 0x10) = r57 * f32(v54) + r58 * f32(v54 + 0xC) + r80 * f32(v54 + 0x18);
            f32(frame.sp + 0x14) = r57 * f32(v54 + 4) + r58 * f32(v54 + 0x10) + r80 * f32(v54 + 0x1C);
            f32(frame.sp + 0x18) = f32(frame.sp) * f32(v54 + 8) + f32(frame.sp + 4) * f32(v54 + 0x14) + f32(frame.sp + 8) * f32(v54 + 0x20);
        } else {
            Num r63 = f32(v54 + 4);
            Num r64 = f32(v54 + 0x10);
            Num r65 = f32(v54 + 0x1C);
            Num r66 = f32(v54 + 8);
            Num r67 = f32(v54 + 0x14);
            Num r68 = f32(v54 + 0x20);
            Num r69 = f32(frame.sp + 8);
            f32(frame.sp + 0x10) = r57 * f32(v54) + r58 * f32(v54 + 0xC) + r69 * f32(v54 + 0x18);
            f32(frame.sp + 0x14) = r57 * r63 + r58 * r64 + r69 * r65;
            f32(frame.sp + 0x18) = r57 * r66 + r58 * r67 + r69 * r68;
        }
        int32_t v103 = i32(self + 0x278);
        f32(v54 + 0x24) = f32(v54 + 0x24) + f32(frame.sp + 0x10);
        f32(v54 + 0x28) = f32(v54 + 0x28) + f32(frame.sp + 0x14);
        f32(v54 + 0x2C) = f32(v54 + 0x2C) + f32(frame.sp + 0x18);
        if (v103 == 0) {
            r118 = f32(self + 0x274) + (r20 - f32(self + 0x264)) * 0.04f;
        } else {
            r118 = f32(self + 0x274) - (r20 - f32(self + 0x264)) * 0.033333335f;
        }
        f32(self + 0x274) = r118;
        i32(frame.sp) = 0;
        Num r130 = f32(frame.sp);
        Num r131 = f32(self + 0x274);
        i32(frame.sp + 4) = 0;
        f32(frame.sp + 8) = r131;
        Num r135 = call_f(f_0039BB28, 0x28A91C, r130);
        Num r140 = call_f(f_0039BD68, 0x28A928, r130);
        f32(frame.sp + 0x20) = r135;
        f32(frame.sp + 0x24) = r130;
        f32(frame.sp + 0x2C) = r130;
        f32(frame.sp + 0x28) = -r140;
        f32(frame.sp + 0x30) = 1.0f;
        f32(frame.sp + 0x40) = r135;
        f32(frame.sp + 0x38) = r140;
        f32(frame.sp + 0x34) = r130;
        f32(frame.sp + 0x3C) = r130;
        Num r145 = call_f(f_0039BB28, 0x28A958, r130);
        Num r150 = call_f(f_0039BD68, 0x28A964, r130);
        f32(frame.sp + 0x70) = r145;
        f32(frame.sp + 0x50) = 1.0f;
        f32(frame.sp + 0x60) = r145;
        f32(frame.sp + 0x54) = r130;
        f32(frame.sp + 0x58) = r130;
        f32(frame.sp + 0x6C) = -r150;
        f32(frame.sp + 0x5C) = r130;
        f32(frame.sp + 0x64) = r150;
        f32(frame.sp + 0x68) = r130;
        Num r153 = f32(frame.sp + 0x20);
        Num r154 = f32(frame.sp + 0x58);
        Num r155 = f32(frame.sp + 0x60);
        Num r156 = f32(frame.sp + 0x64);
        Num r157 = f32(frame.sp + 0x54);
        Num r158 = f32(frame.sp + 0x5C);
        Num r159 = f32(frame.sp + 0x2C);
        Num r160 = f32(frame.sp + 0x38);
        Num r161 = f32(frame.sp + 0x68);
        Num r165 = f32(frame.sp + 0x6C);
        Num r169 = f32(frame.sp + 0x70);
        Num r173 = f32(frame.sp + 0x30);
        Num r174 = f32(frame.sp + 0x3C);
        Num r175 = f32(frame.sp + 0x24);
        Num r176 = f32(frame.sp + 0x28);
        Num r180 = f32(frame.sp + 0x34);
        Num r184 = f32(frame.sp + 0x40);
        f32(frame.sp + 0x20) = r153 * 1.0f + r159 * r157 + r160 * r154;
        f32(frame.sp + 0x2C) = r153 * r158 + r159 * r155 + r160 * r156;
        f32(frame.sp + 0x38) = r153 * r161 + r159 * r165 + r160 * r169;
        f32(frame.sp + 0x24) = r175 * 1.0f + r173 * r157 + r174 * r154;
        f32(frame.sp + 0x30) = r175 * r158 + r173 * r155 + r174 * r156;
        f32(frame.sp + 0x3C) = r175 * r161 + r173 * r165 + r174 * r169;
        f32(frame.sp + 0x28) = r176 * 1.0f + r180 * r157 + r184 * r154;
        f32(frame.sp + 0x34) = r176 * r158 + r180 * r155 + r184 * r156;
        f32(frame.sp + 0x40) = r176 * r161 + r180 * r165 + r184 * r169;
        Num r199 = call_f(f_0039BB28, 0x28AA68, r131);
        Num r204 = call_f(f_0039BD68, 0x28AA74, r131);
        f32(frame.sp + 0x50) = r199;
        f32(frame.sp + 0x60) = r199;
        f32(frame.sp + 0x54) = r204;
        f32(frame.sp + 0x58) = r130;
        f32(frame.sp + 0x5C) = -r204;
        f32(frame.sp + 0x64) = r130;
        f32(frame.sp + 0x68) = r130;
        f32(frame.sp + 0x6C) = r130;
        f32(frame.sp + 0x70) = 1.0f;
        Num r206 = f32(frame.sp + 0x54);
        Num r207 = f32(frame.sp + 0x58);
        Num r208 = f32(frame.sp + 0x60);
        Num r209 = f32(frame.sp + 0x64);
        Num r210 = f32(frame.sp + 0x20);
        Num r211 = f32(frame.sp + 0x5C);
        Num r212 = f32(frame.sp + 0x50);
        Num r213 = f32(frame.sp + 0x2C);
        Num r214 = f32(frame.sp + 0x38);
        Num r215 = f32(frame.sp + 0x6C);
        Num r218 = r210 * r211 + r213 * r208 + r214 * r209;
        Num r219 = f32(frame.sp + 0x68);
        Num r225 = r210 * r219 + r213 * r215 + r214 * 1.0f;
        Num r226 = f32(frame.sp + 0x30);
        Num r227 = f32(frame.sp + 0x3C);
        Num r228 = f32(frame.sp + 0x24);
        Num r231 = r228 * r219 + r226 * r215 + r227 * 1.0f;
        Num r234 = r228 * r212 + r226 * r206 + r227 * r207;
        Num r235 = f32(frame.sp + 0x28);
        Num r238 = r228 * r211 + r226 * r208 + r227 * r209;
        Num r239 = f32(frame.sp + 0x34);
        Num r240 = f32(frame.sp + 0x40);
        Num r243 = r235 * r212 + r239 * r206 + r240 * r207;
        f32(frame.sp + 0x20) = r210 * r212 + r213 * r206 + r214 * r207;
        Num r246 = r235 * r211 + r239 * r208 + r240 * r209;
        f32(frame.sp + 0x38) = r225;
        f32(frame.sp + 0x2C) = r218;
        Num r249 = r235 * r219 + r239 * r215 + r240 * 1.0f;
        f32(frame.sp + 0x24) = r234;
        f32(frame.sp + 0x30) = r238;
        f32(frame.sp + 0x3C) = r231;
        f32(frame.sp + 0x28) = r243;
        f32(frame.sp + 0x34) = r246;
        Num r250 = f32(0x3DC980);
        Num r254 = f32(0x3DC984);
        int32_t v256 = i32(self + 0x268);
        f32(frame.sp + 0x40) = r249;
        Num r257 = to_float(bits_of(r250)) * 0.5f;
        Num r258 = to_float(bits_of(r254)) * 0.5f;
        Num r259 = f32(frame.sp + 0x20);
        Num r260 = f32(v54 + 0xC);
        Num r261 = f32(v54 + 0x18);
        Num r262 = f32(v54);
        Num r269 = f32(v54 + 4);
        Num r273 = f32(v54 + 0x10);
        Num r274 = f32(v54 + 0x1C);
        Num r275 = f32(v54 + 8);
        Num r279 = f32(v54 + 0x14);
        Num r283 = f32(v54 + 0x20);
        f32(v54 + 0x20) = r275 * r225 + r279 * r231 + r283 * r249;
        f32(v54) = r262 * r259 + r260 * r234 + r261 * r243;
        f32(v54 + 0xC) = r262 * r218 + r260 * r238 + r261 * r246;
        f32(v54 + 0x18) = r262 * r225 + r260 * r231 + r261 * r249;
        f32(v54 + 4) = r269 * r259 + r273 * r234 + r274 * r243;
        f32(v54 + 0x10) = r269 * r218 + r273 * r238 + r274 * r246;
        f32(v54 + 0x1C) = r269 * r225 + r273 * r231 + r274 * r249;
        f32(v54 + 8) = r275 * r259 + r279 * r234 + r283 * r243;
        f32(v54 + 0x14) = r275 * r218 + r279 * r238 + r283 * r246;
        f32(frame.sp) = r257;
        f32(frame.sp + 4) = r258;
        f32(frame.sp + 8) = r130;
        if (frame.sp + 0x10 != frame.sp) {
            f32(frame.sp + 0x10) = r257 * f32(v256) + r258 * f32(v256 + 0xC) + r130 * f32(v256 + 0x18);
            f32(frame.sp + 0x14) = r257 * f32(v256 + 4) + r258 * f32(v256 + 0x10) + r130 * f32(v256 + 0x1C);
            f32(frame.sp + 0x18) = f32(frame.sp) * f32(v256 + 8) + f32(frame.sp + 4) * f32(v256 + 0x14) + f32(frame.sp + 8) * f32(v256 + 0x20);
        } else {
            Num r302 = f32(v256 + 4);
            Num r303 = f32(v256 + 0x1C);
            Num r304 = f32(v256 + 0x10);
            Num r308 = f32(v256 + 8);
            Num r309 = f32(v256 + 0x14);
            Num r310 = f32(v256 + 0x20);
            f32(frame.sp + 0x10) = r257 * f32(v256) + r258 * f32(v256 + 0xC) + r130 * f32(v256 + 0x18);
            f32(frame.sp + 0x14) = r257 * r302 + r258 * r304 + r130 * r303;
            f32(frame.sp + 0x18) = r257 * r308 + r258 * r309 + r130 * r310;
        }
        f32(v256 + 0x24) = f32(v256 + 0x24) + f32(frame.sp + 0x10);
        f32(v256 + 0x28) = f32(v256 + 0x28) + f32(frame.sp + 0x14);
        f32(v256 + 0x2C) = f32(v256 + 0x2C) + f32(frame.sp + 0x18);
        f32(v256 + 0x30) = f32(self + 0x270) * 0.7f + 0.3f;
        call(f_00294D68, 0x28AD8C, v256);
        call(f_002972C0, 0x28ADB4, i32(self + 0x25C), Num(f32(self + 0x24C)), Num(f32(self + 0x250)), Num(f32(self + 0x254)), Num(f32(self + 0x258)), Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        call(f_002972C0, 0x28ADE8, i32(self + 0x25C), Num(f32(self + 0x24C) - to_float(draw_state::screen_width())), Num(f32(self + 0x250)), Num(f32(self + 0x254)), Num(f32(self + 0x258)), Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        call(f_002972C0, 0x28AE20, i32(self + 0x25C), Num(f32(self + 0x24C)), Num(f32(self + 0x250) - (to_float(draw_state::screen_height()) + 30.0f)), Num(f32(self + 0x254)), Num(f32(self + 0x258)), Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        call(f_002972C0, 0x28AE64, i32(self + 0x25C), Num(f32(self + 0x24C) - to_float(draw_state::screen_width())), Num(f32(self + 0x250) - (to_float(draw_state::screen_height()) + 30.0f)), Num(f32(self + 0x254)), Num(f32(self + 0x258)), Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v23 = call(f_00294798, 0x28AE6C);
    }
    f32(self + 0x264) = r20;
    return ret(v23);
}
DECOMP_PORT(0028A650, 0)

// FillShadedRect
static void decomp_0028AEB0(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r13 = x0 + x2;
    Num r15 = x1 - x3;
    call(f_00297BD0, 0x28AEF8, 0x40FFFFFF, x0, x1, r13, r15, Num(0.0f));
    return tail(frame, f_00297BD0, (int32_t)0x99000000u, x0, x1, r13, r15, Num(0.0f));
}
DECOMP_PORT(0028AEB0, kDiffNoResult)

// DrawFrameLines
static void decomp_0028AF30(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v304
    Num r30;
    Num r31;
    Num r105;
    Num r142;
    Num r191;
    if (self == 0) return;
    Num r27 = 0.0f;
    int32_t v29 = 8;
    if (!(0.0f < x2)) {
        r30 = x1 - x3;
        r31 = x0 + x2;
    } else {
        r30 = x1 - x3;
        r31 = x0 + x2;
        for (;;) {
            Num r36 = call_f(f_0029DD80, 0x28AFB4, self, v29);
            Num r37 = x2 - r27;
            if (!(r36 - 1.0f < r37)) {
                Num r55 = call_f(f_0029DC50, 0x28B004, self, v29);
                call(f_0029E138, 0x28B02C, self, v29, -1, Num(x0 + r27), x1, Num(0.0f), r37, r55);
            } else {
                call(f_0029CA40, 0x28AFF0, self, v29, Num(x0 + r27), x1, Num(0.0f));
            }
            r27 += r36 - 1.0f;
            v29 = v29 + 1 >= 0xA ? 8 : v29 + 1;
            if (!(r27 < x2)) break;
        }
    }
    Num r75 = 0.0f;
    int32_t v78 = 0xA;
    Num r81 = call_f(f_0029DC50, 0x28B07C, self, 0xA);
    Num r84 = r30 + r81;
    if (0.0f < x2) {
        for (;;) {
            Num r92 = call_f(f_0029DD80, 0x28B0A4, self, v78);
            Num r94 = x2 - r75;
            if (!(r92 - 1.0f < r94)) {
                call(f_0029E138, 0x28B0FC, self, v78, -1, Num(x0 + r75), r84, Num(0.0f), r94, r81);
                r105 = r92 - 1.0f;
            } else {
                call(f_0029CA40, 0x28B0D4, self, v78, Num(x0 + r75), r84, Num(0.0f));
                r105 = r92 - 1.0f;
            }
            r75 += r105;
            v78 = v78 + 1 >= 0xC ? 0xA : v78 + 1;
            if (!(r75 < x2)) break;
        }
    }
    Num r119 = 0.0f;
    int32_t v121 = 4;
    if (0.0f < x3) {
        for (;;) {
            Num r129 = call_f(f_0029DC50, 0x28B14C, self, v121);
            Num r130 = x3 - r119;
            if (!(r129 - 1.0f < r130)) {
                Num r147 = call_f(f_0029DD80, 0x28B190, self, v121);
                call(f_0029E138, 0x28B1B8, self, v121, -1, x0, Num(x1 - r119), Num(0.0f), r147, r130);
                r142 = r129 - 1.0f;
            } else {
                call(f_0029CA40, 0x28B17C, self, v121, x0, Num(x1 - r119), Num(0.0f));
                r142 = r129 - 1.0f;
            }
            r119 += r142;
            v121 = v121 + 1 >= 6 ? 4 : v121 + 1;
            if (!(r119 < x3)) {
                r119 = 0.0f;
                break;
            }
        }
    }
    int32_t v165 = 4;
    Num r170 = r31 - call_f(f_0029DD80, 0x28B1EC, self, 4);
    if (r119 < x3) {
        for (;;) {
            Num r178 = call_f(f_0029DC50, 0x28B214, self, v165);
            Num r179 = x3 - r119;
            if (!(r178 - 1.0f < r179)) {
                Num r196 = call_f(f_0029DD80, 0x28B258, self, v165);
                call(f_0029E138, 0x28B280, self, v165, -1, r170, Num(x1 - r119), Num(0.0f), r196, r179);
                r191 = r178 - 1.0f;
            } else {
                call(f_0029CA40, 0x28B244, self, v165, r170, Num(x1 - r119), Num(0.0f));
                r191 = r178 - 1.0f;
            }
            r119 += r191;
            v165 = v165 + 1 >= 8 ? 6 : v165 + 1;
            if (!(r119 < x3)) break;
        }
    }
    Num r217 = x0 - 2.0f;
    Num r218 = x1 + 2.0f;
    Num r220 = r31 + 2.0f;
    Num r222 = r30 - 2.0f;
    call(f_0029CA40, 0x28B2D4, self, 0, r217, r218, Num(0.0f));
    Num r231 = call_f(f_0029DD80, 0x28B2E0, self, 1);
    call(f_0029CA40, 0x28B2F8, self, 1, Num(r220 - r231), r218, Num(0.0f));
    Num r244 = call_f(f_0029DC50, 0x28B304, self, 2);
    call(f_0029CA40, 0x28B31C, self, 2, r217, Num(r222 + r244), Num(0.0f));
    Num r257 = call_f(f_0029DD80, 0x28B328, self, 3);
    Num r263 = call_f(f_0029DC50, 0x28B338, self, 3);
    return tail(frame, f_0029CA40, self, 3, Num(r220 - r257), Num(r222 + r263), Num(0.0f));
}
DECOMP_PORT(0028AF30, 0)

// DrawShadedFrame
static void decomp_0028B3D8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    call(f_0028AEB0, 0x28B40C, x0, x1, x2, x3);
    return tail(frame, f_0028AF30, self, x0, x1, x2, x3);
}
DECOMP_PORT(0028B3D8, 0)

// TabBoxDestroy
static void decomp_0028B440(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411900;
    int32_t v9 = i32(self + 0x24C);
    if (v9 != 0) call(f_0029C968, 0x28B474, v9);
    i32(self + 0x24C) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(0028B440, 0)

// TopTabDisplayDestroy
static void decomp_0028B498(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411980;
    int32_t v9 = i32(self + 0x258);
    if (v9 != 0) call(f_00298B00, 0x28B4CC, v9);
    int32_t v15 = i32(self + 0x25C);
    i32(self + 0x258) = 0;
    if (v15 != 0) call(f_0029C968, 0x28B4E0, v15);
    int32_t v19 = i32(self + 0x260);
    i32(self + 0x25C) = 0;
    if (v19 != 0) call(f_0029C968, 0x28B4F4, v19);
    i32(self + 0x260) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(0028B498, 0)

// TopTabDisplayDraw
static void decomp_0028B518(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v25 = i32(self + 0x258);
    if (v25 != 0) {
        int32_t v27 = i32(self + 0x25C);
        if (v27 != 0) {
            v25 = i32(self + 0x260);
            if (v25 != 0) {
                Num r33 = call_f(f_0029DD80, 0x28B5A0, v27, 0);
                Num r39 = call_f(f_0029DD80, 0x28B5B0, i32(self + 0x25C), 2);
                Num r45 = call_f(f_0029DC50, 0x28B5C0, i32(self + 0x25C), 1);
                Num r48 = -r45;
                int32_t v49 = call(f_00275580, 0x28B5D0, i32(self + 0x250));
                int32_t v58 = i32(self + 0x24C);
                f32(frame.sp) = -259.0f;
                f32(frame.sp + 4) = 207.0f;
                if (v58 == 0) {
                    call(f_002979A8, 0x28B60C, frame.sp, frame.sp + 4, widget::left(self), widget::top(self));
                    f32(frame.sp + 4) = f32(frame.sp + 4) - r48;
                    f32(frame.sp) = f32(frame.sp) - -32.0f;
                }
                int32_t v76 = call(f_00275548, 0x28B640, i32(self + 0x250));
                Num r81 = f32(frame.sp);
                int32_t v85 = v76 >= 2;
                Num r86 = r81 + 2.0f;
                if (v85 != 0) {
                    int32_t i = 0;
                    if (v76 > 0) {
                        for (;;) {
                            int32_t v95 = i ^ v49;
                            int32_t v99 = call(f_002755B8, 0x28B69C, i32(self + 0x250), i);
                            ++i;
                            Num r108 = call_f(f_0029B2D0, 0x28B6B4, i32(self + 0x258), v99, Num(1.0f));
                            Num r109 = f32(frame.sp + 4);
                            Num r113 = max(r108, 0.0f);
                            Num r114 = r86 + r33;
                            call(f_0029CA40, 0x28B6DC, i32(self + 0x25C), 0, r86, r109, Num(0.0f));
                            call(f_0029E138, 0x28B704, i32(self + 0x25C), 1, -1, r114, r109, Num(0.0f), r113, r45);
                            Num r143 = r114 + r113;
                            call(f_0029B0E8, 0x28B73C, v99, i32(self + 0x258), v95 != 0 ? (int32_t)0xFF707070u : -1, 0x14, Num(r114 + r113 * 0.5f), Num(r109 - r45 * 0.5f), Num(1.0f), Num(0.0f), Num(1.0f));
                            call(f_0029CA40, 0x28B754, i32(self + 0x25C), 2, r143, r109, Num(0.0f));
                            r86 = r143 + (r39 + 9.0f);
                            if (i >= v76) {
                                r81 = f32(frame.sp);
                                break;
                            }
                        }
                    }
                }
                Num r161 = f32(frame.sp + 4);
                Num r167 = r81 + -32.0f;
                Num r173 = to_float(call_at(i32(widget::kind(self) + 0x74), 0x28B78C, self, r81));
                Num r179 = r173;
                Num r180 = f32(frame.sp + 4) - r45 - 7.0f;
                Num r183 = call_f(f_0029DD80, 0x28B7BC, i32(self + 0x25C), 3);
                Num r189 = call_f(f_0029DD80, 0x28B7CC, i32(self + 0x25C), 4);
                int32_t v190 = i32(self + 0x25C);
                if (v85 != 0) r179 = r173 - (r183 + r189);
                Num r193 = r167;
                Num r196 = call_f(f_0029DC50, 0x28B7E8, v190, 5);
                call(f_0028AEB0, 0x28B818, r167, Num(f32(frame.sp + 4) - r45), r173, Num(to_float(widget::bottom(self) - widget::top(self))));
                if (v85 != 0) {
                    r193 = r167 + r183;
                    call(f_0029CA40, 0x28B838, i32(self + 0x25C), 3, r167, r180, Num(0.0f));
                }
                call(f_0029E138, 0x28B86C, i32(self + 0x25C), 5, -1, r193, r180, Num(0.0f), r179, r196);
                int32_t v233 = i32(self + 0x254);
                Num r235 = r193 + r179 * 0.5f;
                if (v233 == 0) v233 = call(f_002755B8, 0x28B888, i32(self + 0x250), v49);
                call(f_0029B0E8, 0x28B8D0, v233, i32(self + 0x258), -1, 0x14, r235, Num(r180 + 5.0f - r196 * 0.5f), Num(1.2f), Num(0.0f), Num(1.0f));
                if (v85 != 0) call(f_0029CA40, 0x28B8EC, i32(self + 0x25C), 4, Num(r193 + r179), r180, Num(0.0f));
                v25 = call(f_0028AF30, 0x28B918, i32(self + 0x260), r167, Num(r161 + r48), r173, Num(to_float(widget::bottom(self) - widget::top(self))));
            }
        }
    }
    return ret(v25);
}
DECOMP_PORT(0028B518, 0)

// CanvasDrawFrame
static void decomp_0028B978(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_00345E40, 0x28B9B0, self, b, c, b, e);
    call(f_00345E40, 0x28B9C8, self, b, self, d, e);
    call(f_00345E40, 0x28B9E0, c - 1, b, c - 1, d, e);
    return tail(frame, f_00345E40, self, d - 1, c, d - 1, e);
}
DECOMP_PORT(0028B978, 0)

// WidgetsStaticInit
static void decomp_0028BA18(void) {
    Frame frame(0x10);
    call(f_00119290, 0x28BA2C, 0x4A1B60);
    i32(0x4A1B4C) = 0x7B;
    i32(0x4A1B44) = 0x7F000000;
    i32(0x4A1B48) = 0;
    i32(0x4A1B58) = 0;
    i32(0x4A1B50) = 0;
    i32(0x4A1B54) = 0;
    return ret(0x4A1B48);
}
DECOMP_PORT(0028BA18, 0)

// PagePoint
static void decomp_0028BA68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b * 0x3E8 + self);
}
DECOMP_PORT(0028BA68, 0)

// CanvasFillAll
static void decomp_0028BA78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x28BA94, self);
    int32_t v14 = i32(self + 0x18);
    int32_t v15 = i32(self + 0x1C);
    int32_t v16 = i32(self + 0x20);
    i32(frame.sp) = i32(self + 0x14);
    i32(frame.sp + 4) = v14;
    i32(frame.sp + 8) = v15;
    i32(frame.sp + 0xC) = v16;
    call(f_0034A098, 0x28BABC, b);
    call(f_0034A080, 0x28BAC4, b);
    int32_t v25 = i32(frame.sp + 4);
    int32_t v26 = i32(frame.sp + 8);
    int32_t v27 = i32(frame.sp + 0xC);
    i32(self + 0x14) = i32(frame.sp);
    i32(self + 0x20) = v27;
    i32(self + 0x18) = v25;
    i32(self + 0x1C) = v26;
    return ret(v27);
}
DECOMP_PORT(0028BA78, 0)

// CanvasClearAll
static void decomp_0028BAF8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x28BB14, self);
    int32_t v14 = i32(self + 0x18);
    int32_t v15 = i32(self + 0x1C);
    int32_t v16 = i32(self + 0x20);
    i32(frame.sp) = i32(self + 0x14);
    i32(frame.sp + 4) = v14;
    i32(frame.sp + 8) = v15;
    i32(frame.sp + 0xC) = v16;
    call(f_0034A098, 0x28BB3C, b);
    call(f_0034A080, 0x28BB44, b);
    int32_t v25 = i32(frame.sp + 4);
    int32_t v26 = i32(frame.sp + 8);
    int32_t v27 = i32(frame.sp + 0xC);
    i32(self + 0x14) = i32(frame.sp);
    i32(self + 0x20) = v27;
    i32(self + 0x18) = v25;
    i32(self + 0x1C) = v26;
    return ret(v27);
}
DECOMP_PORT(0028BAF8, 0)

// TopTabDisplayInit
static void decomp_0028BB78(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    widget::kind(self) = 0x413380;
    int32_t v17 = i32(c + 8);
    int32_t v18 = i32(c + 0xC);
    call(f_002912F8, 0x28BBCC, self, v17, v18, v17 + i32(c + 0x14), v18 + i32(c + 0x18), i32(c + 0x10));
    int32_t v27 = i32(c + 0x8C);
    i32(self + 0x250) = b;
    widget::animation(self) = v27;
    i32(self + 0x254) = d;
    int32_t v32 = i32(c + 0xB0);
    widget::kind(self) = 0x411980;
    i32(self + 0x24C) = v32 == 1;
    int32_t v35 = call(f_00298900, 0x28BC04, 0x411888 /* "tabs.gtx" */);
    i32(self + 0x258) = v35;
    if (v35 == 0) call(f_00331E48, 0x28BC18, 0x411898 /* "TopTabDisplay: unable to load font" */);
    int32_t v45 = call(f_0029C778, 0x28BC24, 0x4118C0 /* "top_tab.art" */);
    i32(self + 0x25C) = v45;
    if (v45 == 0) call(f_00331E48, 0x28BC38, 0x4118D0 /* "TopTabDisplay: unable to load tab artwork" */);
    int32_t v55 = call(f_0029C778, 0x28BC44, 0x411850 /* "tab_box.art" */);
    i32(self + 0x260) = v55;
    if (v55 == 0) call(f_00331E48, 0x28BC58, 0x411860 /* "TabItemBox: unable to load box artwork" */);
    return ret(self);
}
DECOMP_PORT(0028BB78, 0)

// TabBoxDraw
static void decomp_0028BC78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_002979A8, 0x28BCA4, frame.sp, frame.sp + 4, widget::left(self), widget::top(self));
    Num r17 = f32(frame.sp);
    Num r20 = f32(frame.sp + 4);
    int32_t v21 = call_at(i32(widget::kind(self) + 0x74), 0x28BCBC, self);
    return ret(call(f_0028B3D8, 0x28BCF0, i32(self + 0x24C), r17, r20, Num(to_float(v21)), Num(to_float(widget::bottom(self) - widget::top(self)))));
}
DECOMP_PORT(0028BC78, 0)

// TabBoxInit
static void decomp_0028BD08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x413380;
    int32_t v11 = i32(b + 8);
    int32_t v12 = i32(b + 0xC);
    call(f_002912F8, 0x28BD4C, self, v11, v12, v11 + i32(b + 0x14), v12 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    widget::kind(self) = 0x411900;
    int32_t v26 = call(f_0029C778, 0x28BD6C, 0x411850 /* "tab_box.art" */);
    i32(self + 0x24C) = v26;
    if (v26 == 0) call(f_00331E48, 0x28BD80, 0x411860 /* "TabItemBox: unable to load box artwork" */);
    return ret(self);
}
DECOMP_PORT(0028BD08, 0)

// MenuBtnGetStill
static void decomp_0028BD98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v8;
    int32_t v27;
    int32_t v7 = i32(self + 0x278);
    if (v7 != 0) {
        int32_t v13 = i32(self + 0x274) == i32(v7);
        if (widget::is_hovered(self) == 0) {
            v16 = v13;
        } else {
            v16 = v13 != 0 ? 3 : 2;
        }
        int32_t v17 = i32(self + 0x24C);
        if (call_at(i32(i32(v17) + 0x1C), 0x28BDFC, v17) != 3) {
            v27 = widget::is_enabled(self);
        } else {
            v16 = v16 == 3 ? 1 : v16;
            v27 = widget::is_enabled(self);
        }
        v8 = v27 != 0 ? v16 : 2;
    } else {
        v8 = 0;
    }
    return ret(v8);
}
DECOMP_PORT(0028BD98, 0)

// MenuBtnHotKey
static void decomp_0028BE38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x278);
    int32_t v3 = b & 0xFFFF;
    if (v1 != 0 && i32(self + 0x274) != i32(v1)) return ret(0);
    int32_t v9 = 0;
    if (v3 == 0xD || v3 == 0x126 || v3 == 0x128) v9 = 1;
    return ret(v9);
}
DECOMP_PORT(0028BE38, 0)

// MenuBtnKeyDown
static void decomp_0028BE88(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v4 = i32(self + 0x278);
    int32_t v6 = b & 0xFFFF;
    if (v4 == 0) {
        v10 = 0;
    } else {
        v10 = 0;
        if (i32(self + 0x274) == i32(v4)) {
            if (v6 == 0x126) {
                call(f_0027EE68, 0x28BF00, widget::window(self));
            } else {
                if (v6 < 0x127) {
                    v10 = 0;
                    if (v6 != 0xD) return ret(v10);
                    call(f_0027B7E8, 0x28BEF0, self + 0x26C, 1);
                    v10 = 1;
                    return ret(v10);
                }
                v10 = 0;
                if (v6 != 0x128) return ret(v10);
                call(f_0027EF38, 0x28BF10, widget::window(self));
            }
            call(f_00297610, 0x28BF18, 0);
            v10 = 1;
        }
    }
    return ret(v10);
}
DECOMP_PORT(0028BE88, 0)

// MenuBtnLeftDown
static void decomp_0028BF30(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x278);
    i32(v2) = i32(self + 0x274);
    return ret(v2);
}
DECOMP_PORT(0028BF30, 0)

// MenuBtnAdded
static void decomp_0028BF40(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v14 = call(f_0027F010, 0x28BF74, widget::window(self), i32(self + 0x274), self);
    i32(self + 0x278) = v14;
    int32_t v21 = call(f_0012E7D0, 0x28BF8C, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
    int32_t v32 = self + widget::watched_count(self) * 0x10;
    i32(v32 + 0x40) = 4;
    i32(v32 + 0x38) = v14;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v21;
    int32_t v37 = call(f_003A5E1C, 0x28BFD4, v21, v14, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(v37);
}
DECOMP_PORT(0028BF40, 0)

// MenuBtnInit
static void decomp_0028C000(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28C060, self, c, d, c + e, d + f, 0);
    int32_t v35 = call(f_00273758, 0x28C068);
    i32(self + 0x24C) = g;
    i32(self + 0x250) = c;
    i32(self + 0x254) = d;
    i32(self + 0x258) = 0;
    widget::animation(self) = v35;
    widget::kind(self) = 0x4131F8;
    call(f_00286320, 0x28C090, self);
    i32(self + 0x270) = b;
    i32(self + 0x26C) = h;
    i32(self + 0x264) = 1;
    i32(self + 0x268) = 0;
    i32(self + 0x260) = 0;
    i32(self + 0x25C) = 0;
    widget::kind(self) = 0x413170;
    i32(self + 0x274) = call(f_0028BA68, 0x28C0C0, c, d);
    i32(self + 0x278) = 0;
    return ret(self);
}
DECOMP_PORT(0028C000, 0)

// FadeButtonStep
static void decomp_0028C0F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r21;
    int32_t v26;
    int32_t v1 = button_list::lines(self);
    int32_t v2 = i32(v1 + 8);
    int32_t i = 0;
    if (v2 > 0) {
        int32_t v7 = i32(self + 0x280);
        v2 = 0xC;
        for (;;) {
            int32_t v11 = i * v2 + v7;
            f32(v11 + 4) = f32(v11);
            Num r16 = f32(v11 + 8) - button_list::line_height(self) * to_float(b);
            f32(v11 + 8) = r16;
            if (!(f32(self + 0x26C) < r16)) {
                r21 = f32(v11 + 8);
            } else {
                f32(v11 + 8) = r16 - button_list::list_height(self);
                r21 = f32(v11 + 8);
            }
            if (!(r21 < f32(self + 0x270))) {
                v26 = i32(v1 + 8);
            } else {
                f32(v11 + 8) = r21 + button_list::list_height(self);
                v26 = i32(v1 + 8);
            }
            ++i;
            v2 = 0xC;
            if (i >= v26) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0028C0F8, kDiffNoResult)

// ButtonListHotKey
static void decomp_0028C1A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x284);
    int32_t v3 = b & 0xFFFF;
    if (v1 != 0 && i32(self + 0x288) != i32(v1)) return ret(0);
    int32_t v9 = 0;
    if (v3 == 0xD || v3 == 0x126 || v3 == 0x128) v9 = 1;
    return ret(v9);
}
DECOMP_PORT(0028C1A8, 0)

// ButtonListAdded
static void decomp_0028C1F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v14 = call(f_0027F010, 0x28C22C, widget::window(self), i32(self + 0x288), self);
    i32(self + 0x284) = v14;
    int32_t v21 = call(f_0012E7D0, 0x28C244, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
    int32_t v32 = self + widget::watched_count(self) * 0x10;
    i32(v32 + 0x40) = 4;
    i32(v32 + 0x38) = v14;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v21;
    int32_t v37 = call(f_003A5E1C, 0x28C28C, v21, v14, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(v37);
}
DECOMP_PORT(0028C1F8, 0)

// FadeButtonHotKey
static void decomp_0028C2B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x260);
    int32_t v3 = b & 0xFFFF;
    if (v1 != 0 && i32(self + 0x25C) != i32(v1)) return ret(0);
    int32_t v9 = 0;
    if (v3 == 0xD || v3 == 0x126 || v3 == 0x128) v9 = 1;
    return ret(v9);
}
DECOMP_PORT(0028C2B8, 0)

// FadeButtonKeyDown
static void decomp_0028C308(void) {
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
        if (i32(self + 0x25C) == i32(v6)) {
            if (v8 == 0x126) {
                call(f_0027EE68, 0x28C3A0, widget::window(self));
                v12 = 1;
            } else {
                if (v8 >= 0x127) {
                    v12 = 0;
                    if (v8 == 0x128) {
                        call(f_0027EF38, 0x28C3B0, widget::window(self));
                        v12 = 1;
                    }
                } else {
                    v12 = 0;
                    if (v8 == 0xD) {
                        int32_t v20 = i32(self + 0x264);
                        if (v20 != 0) {
                            v12 = 1;
                            if (call_at(v20, 0x28C380, i32(self + 0x258), v8) == 0) return ret(v12);
                        }
                        call(f_0027F950, 0x28C390, i32(self + 0x258));
                        v12 = 1;
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(0028C308, 0)

// FadeButtonWatchedChanged
static void decomp_0028C3D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r17;
    int32_t v15;
    int32_t v8 = i32(self + 0x260);
    if (i32(self + 0x268) != 0) {
        if (i32(self + 0x25C) != i32(v8)) {
            i32(self + 0x268) = 0;
            i32(self + 0x26C) = 1;
        }
    } else if (i32(self + 0x25C) == i32(v8)) {
        i32(self + 0x26C) = 0;
        i32(self + 0x268) = 1;
    }
    call(f_0029E6E0, 0x28C428);
    v15 = result();
    r17 = result_f();
    f32(self + 0x254) = r17;
    f32(self + 0x278) = f32(self + 0x274);
    return ret_f(r17, v15);
}
DECOMP_PORT(0028C3D0, kDiffFloatRet)

// FadeButtonAdded
static void decomp_0028C448(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v12 = call(f_0027F010, 0x28C474, widget::window(self), i32(self + 0x25C), self);
    i32(self + 0x260) = v12;
    int32_t v19 = call(f_0012E7D0, 0x28C48C, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v30 = self + widget::watched_count(self) * 0x10;
    i32(v30 + 0x40) = 4;
    i32(v30 + 0x38) = v12;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v19;
    call(f_003A5E1C, 0x28C4D4, v19, v12, 4);
    int32_t v40 = widget::kind(self);
    int32_t v44 = i32(v40 + 0x70);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(call_at(v44, 0x28C4F8, self, 0, 0, v40));
}
DECOMP_PORT(0028C448, 0)

// DynamicLoadBackgroundInit
static void decomp_0028C510(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x413380;
    int32_t v11 = i32(b + 8);
    int32_t v12 = i32(b + 0xC);
    call(f_002912F8, 0x28C554, self, v11, v12, v11 + i32(b + 0x14), v12 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    widget::kind(self) = 0x411D00;
    call(f_002979A8, 0x28C57C, self + 0x24C, self + 0x250, i32(b + 8), i32(b + 0xC));
    Num r34 = f32(b + 0x18);
    f32(self + 0x254) = to_float(i32(b + 0x14));
    f32(self + 0x258) = to_float(bits_of(r34));
    call(f_003A7068, 0x28C5A8, frame.sp, 0x411630 /* "*uibig.res/%s" */, b + 0x40);
    int32_t v43 = call(f_00349078, 0x28C5B0, frame.sp);
    i32(self + 0x25C) = v43;
    if (v43 == 0) call(f_00331E48, 0x28C5C8, 0x411640 /* "Couldn't load the image %s" */, frame.sp);
    return ret(self);
}
DECOMP_PORT(0028C510, 0)

// MovieWidgetDraw
static void decomp_0028C5E0(void) {
    Frame frame(0x40);
    int32_t v13 = result();
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x25C);
    if (v7 != 0) {
        int32_t v9 = call(f_00388718, 0x28C608, v7);
        v13 = -1;
        if (v9 != -1) {
            int32_t v19 = i32(self + 0x25C);
            f32(frame.sp + 4) = 0.0f;
            f32(frame.sp + 0xC) = 1.0f;
            f32(frame.sp) = 0.0f;
            f32(frame.sp + 8) = 1.0f;
            call(f_003886B8, 0x28C648, v19, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
            v13 = call(f_002972C0, 0x28C670, v9, Num(f32(self + 0x24C)), Num(f32(self + 0x250)), Num(f32(self + 0x254)), Num(f32(self + 0x258)), Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0xC)));
        }
    }
    return ret(v13);
}
DECOMP_PORT(0028C5E0, 0)

// MovieWidgetInit
static void decomp_0028C688(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    widget::kind(self) = 0x413380;
    int32_t v14 = i32(b + 8);
    int32_t v15 = i32(b + 0xC);
    call(f_002912F8, 0x28C6D4, self, v14, v15, v14 + i32(b + 0x14), v15 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    widget::kind(self) = 0x411D80;
    call(f_002979A8, 0x28C6FC, self + 0x24C, self + 0x250, i32(b + 8), i32(b + 0xC));
    Num r36 = f32(b + 0x18);
    f32(self + 0x254) = to_float(i32(b + 0x14));
    f32(self + 0x258) = to_float(bits_of(r36));
    if (c == 0) {
        i32(self + 0x260) = b + 0x40;
    } else {
        i32(self + 0x260) = c;
    }
    i32(self + 0x25C) = 0;
    return ret(self);
}
DECOMP_PORT(0028C688, 0)

// MenuImageDraw
static void decomp_0028C748(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x268);
    Num r12 = 1.0f - f32(self + 0x264);
    f32(v11 + 0x30) = r12;
    if (0.0f < r12) {
        v11 = i32(self + 0x258);
        if (v11 != 0) {
            int32_t v15 = call(f_00294D40, 0x28C798);
            call(f_002948E8, 0x28C7A8, frame.sp, i32(self + 0x268), v15);
            call(f_00294D68, 0x28C7B0, frame.sp);
            call(f_0034F760, 0x28C7B8);
            call(f_0034DFE0, 0x28C7C0, 8);
            call(f_0034DFE0, 0x28C7C8, 4);
            call(f_0034A0C8, 0x28C7E8, i32(self + 0x258), 0, Num(f32(self + 0x24C)), Num(f32(self + 0x250)), Num(0.0f), Num(f32(self + 0x25C)), Num(f32(self + 0x260)));
            call(f_0034F710, 0x28C7F0);
            v11 = call(f_00294798, 0x28C7F8);
        }
    }
    return ret(v11);
}
DECOMP_PORT(0028C748, 0)

// MenuImageInit
static void decomp_0028C810(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    widget::kind(self) = 0x413380;
    int32_t v14 = i32(b + 8);
    int32_t v15 = i32(b + 0xC);
    call(f_002912F8, 0x28C85C, self, v14, v15, v14 + i32(b + 0x14), v15 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    widget::kind(self) = 0x411E00;
    call(f_002979A8, 0x28C884, self + 0x24C, self + 0x250, i32(b + 8), i32(b + 0xC));
    i32(self + 0x254) = i32(b + 0x9C);
    if (b == -64) {
        i32(self + 0x258) = 0;
    } else {
        i32(self + 0x258) = call(f_00349078, 0x28C89C, b + 0x40);
    }
    Num r40 = to_float(i32(b + 0x14));
    f32(self + 0x264) = 1.0f;
    f32(self + 0x260) = r40;
    f32(self + 0x25C) = r40;
    i32(self + 0x268) = call(f_002947A8, 0x28C8CC);
    i32(self + 0x26C) = c;
    return ret(self);
}
DECOMP_PORT(0028C810, 0)

// BarTabCanFocus
static void decomp_0028C8F0(void) {
    return ret(1);
}
DECOMP_PORT(0028C8F0, 0)

// MouseOnlyFocusKind
static void decomp_0028C8F8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_0027FB88, 0x28C908);
    return ret(i32(v3) == 0 ? 0 : 2);
}
DECOMP_PORT(0028C8F8, 0)

// BarTabWatchedChanged
static void decomp_0028C920(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v27;
    int32_t i = 0;
    if (i32(self + 0x2D0) > 0) {
        int32_t v14 = i32(self + 0x488);
        for (;;) {
            int32_t v16 = i * 4;
            if (i != i32(v14)) {
                int32_t v28 = widget::window(self);
                Num r33 = 0.3f;
                int32_t v34 = i32(self + v16 + 0x3E0);
                if (b == 2) r33 = 0.0f;
                call(f_0027E888, 0x28C9C4, v28, v34, r33);
                v27 = i32(self + 0x2D0);
            } else {
                int32_t v17 = widget::window(self);
                Num r22 = 0.3f;
                int32_t v23 = i32(self + v16 + 0x3E0);
                if (b == 2) r22 = 0.0f;
                call(f_0027E798, 0x28C990, v17, v23, r22);
                v27 = i32(self + 0x2D0);
            }
            ++i;
            if (i >= v27) break;
            v14 = i32(self + 0x488);
        }
    }
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028C920, 0)

// BottomBarValueAt
static void decomp_0028CA08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x3E0));
}
DECOMP_PORT(0028CA08, 0)

// BottomBarCount
static void decomp_0028CA18(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x2D0));
}
DECOMP_PORT(0028CA18, 0)

// BottomBarSetOn
static void decomp_0028CA20(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x484) = 0;
    return;
}
DECOMP_PORT(0028CA20, 0)

// BottomBarSetOff
static void decomp_0028CA28(void) {
    const int32_t self = arg(0);
    i32(self + 0x484) = 1;
    return ret(1);
}
DECOMP_PORT(0028CA28, 0)

// BottomBarNothing
static void decomp_0028CA38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0028CA38, 0)

// BottomBarCheckWatched
static void decomp_0028CA40(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0027FD30, 0x28CA54, self);
    f32(self + 0x47C) = 1.0f;
    return ret_f(1.0f, v6);
}
DECOMP_PORT(0028CA40, kDiffFloatRet)

// BottomBarColour
static void decomp_0028CA70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x484) != 0) return ret((int32_t)0xE6969696u);
    int32_t v16 = i32(self + b * 4 + 0x2D8) != 0 ? -1 : (int32_t)0xFF9F9F9Fu;
    if (b == i32(i32(self + 0x2D4)) && f32(self + 0x47C) == 1.0f) v16 = -12225;
    return ret(v16);
}
DECOMP_PORT(0028CA70, 0)

// BottomBarPrevious
static void decomp_0028CAE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v18;
    int32_t v19;
    int32_t v5;
    int32_t v22;
    int32_t v10;
    int32_t v11;
    i = 1;
    v5 = i32(self + 0x2D4);
    if (i32(v5) - 1 >= 0) {
        v10 = i32(v5);
        v11 = v10 - i;
        for (;;) {
            ++i;
            if (i32(self + v11 * 4 + 0x2D8) != 0) goto L28CB70;
            if (v10 - i < 0) break;
            v11 = v10 - i;
        }
    }
    v18 = i32(self + 0x2D0) - i32(v5);
    v19 = v18 - 1;
    if (v19 <= 0) return ret(v18);
    v22 = i32(v5);
    for (;;) {
        v11 = v22 + v19;
        v18 = i32(self + v11 * 4 + 0x2D8);
        --v19;
        if (v18 != 0) break;
        if (v19 <= 0) return ret(v18);
        v22 = i32(v5);
    }
L28CB70:
    i32(v5) = v11;
    v18 = call(f_0028CA38, 0x28CB78);
    return ret(v18);
}
DECOMP_PORT(0028CAE8, 0)

// BottomBarNext
static void decomp_0028CB98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v5;
    int32_t v6;
    int32_t v9;
    int32_t v12;
    int32_t v13;
    int32_t v18;
    int32_t v21;
    i = 1;
    v5 = i32(self + 0x2D4);
    v6 = i32(self + 0x2D0);
    v9 = i32(v5) + 1 < v6;
    if (v9 != 0) {
        v12 = i32(v5);
        v13 = v12 + i;
        for (;;) {
            ++i;
            if (i32(self + v13 * 4 + 0x2D8) != 0) goto L28CC20;
            v9 = v12 + i < v6;
            if (v9 == 0) break;
            v13 = v12 + i;
        }
    }
    v18 = i32(v5);
    if (v18 <= 0) return ret(v9);
    v21 = i32(v5);
    for (;;) {
        v13 = v21 - v18;
        v9 = i32(self + v13 * 4 + 0x2D8);
        --v18;
        if (v9 != 0) break;
        if (v18 <= 0) return ret(v9);
        v21 = i32(v5);
    }
L28CC20:
    i32(v5) = v13;
    v9 = call(f_0028CA38, 0x28CC28);
    return ret(v9);
}
DECOMP_PORT(0028CB98, 0)

// CircleListInit
static void decomp_0028CC48(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r43;
    widget::kind(self) = 0x413380;
    int32_t v15 = i32(b + 8);
    int32_t v17 = i32(b + 0xC);
    call(f_002912F8, 0x28CC9C, self, v15, v17, v15 + i32(b + 0x14), v17 + i32(b + 0x18), i32(b + 0x10));
    int32_t v26 = i32(b + 0x8C);
    i32(self + 0x24C) = c;
    widget::animation(self) = v26;
    widget::kind(self) = 0x411F80;
    int32_t v30 = call(f_00298900, 0x28CCBC, b + 0x40);
    i32(self + 0x250) = v30;
    if (v30 == 0) call(f_00331DF0, 0x28CCD4, 0x4115C0 /* "Widget CircleList: Invalid font %s" */, b + 0x40);
    i32(self + 0x254) = i32(b + 0xA0);
    int32_t v40 = i32(b + 0x9C);
    if (v40 < 0) {
        Num r47 = to_float((v40 & 1) | (int32_t)((uint32_t)v40 >> 1));
        r43 = r47 + r47;
    } else {
        r43 = to_float(v40);
    }
    f32(self + 0x258) = r43;
    f32(self + 0x25C) = 0.2094f;
    return ret(self);
}
DECOMP_PORT(0028CC48, 0)

// PictureImageStillCount
static void decomp_0028CD48(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0034A0B0, 0x28CD58, i32(self + 4)));
}
DECOMP_PORT(0028CD48, 0)

// PictureImageContains
static void decomp_0028CD68(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v29;
    call_at(i32(i32(self) + 0x14), 0x28CD9C, self, kKeep, kKeep, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v22 = 0;
    if (d >= i32(frame.sp)) {
        int32_t v26 = i32(frame.sp + 4);
        if (d < i32(frame.sp + 8)) {
            v29 = v22;
            if (e < v26) return ret(v29);
            v22 = e < i32(frame.sp + 0xC);
        }
    }
    v29 = v22;
    return ret(v29);
}
DECOMP_PORT(0028CD68, 0)

// PictureImageGetBounds
static void decomp_0028CDF0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(d) = b;
    Num r3 = f32(self + 8);
    i32(e) = c;
    Num r9 = f32(self + 0xC);
    i32(f) = i32(d) + to_int(r3);
    Num r12 = bits(to_int(r9));
    int32_t v15 = i32(e) + bits_of(r12);
    i32(g) = v15;
    return ret_f(r12, v15);
}
DECOMP_PORT(0028CDF0, kDiffFloatRet)

// PictureImageDraw
static void decomp_0028CE30(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    int32_t v19 = call(f_0034A0B0, 0x28CE6C, i32(self + 4));
    if (v19 != 0) {
        f32(frame.sp) = 0.0f;
        f32(frame.sp + 4) = 0.0f;
        call(f_002979A8, 0x28CE90, frame.sp, frame.sp + 4, b, c);
        call(f_0034DFE0, 0x28CE98, 8);
        call(f_0034DFE0, 0x28CEA0, 4);
        Num r40 = f32(frame.sp);
        if (e != -1) {
            Num r42 = f32(frame.sp + 4);
            int32_t v43 = call(f_0034A0B0, 0x28CEBC, i32(self + 4));
            call(f_0034A0C8, 0x28CEE0, i32(self + 4), modulo(e, v43), r40, r42, Num(0.0f), Num(f32(self + 8)), Num(f32(self + 0xC)));
        }
        call(f_0034DEC0, 0x28CEE8, 4);
        v19 = call(f_0034DEC0, 0x28CEF0, 8);
    }
    return ret(v19);
}
DECOMP_PORT(0028CE30, 0)

// PictureImageDrawOnCanvas
static void decomp_0028CF18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_0034A0B0, 0x28CF30, i32(self + 4));
    if (v7 != 0) v7 = call(f_0034A0B0, 0x28CF40, i32(self + 4));
    return ret(v7);
}
DECOMP_PORT(0028CF18, 0)

// PictureImageInit
static void decomp_0028CF50(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self) = 0x413280;
    i32(self + 4) = call(f_00349078, 0x28CF84, b);
    if (c > 0 && d > 0) {
        f32(self + 8) = to_float(c);
        f32(self + 0xC) = to_float(d);
    } else {
        f32(self + 8) = to_float(call(f_0034A098, 0x28CFC0, i32(self + 4)));
        f32(self + 0xC) = to_float(call(f_0034A080, 0x28CFD8, i32(self + 4)));
    }
    return ret(self);
}
DECOMP_PORT(0028CF50, 0)

// ArtImageGetBounds
static void decomp_0028D008(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v19;
    i32(d) = b;
    int32_t v16 = i32(self + 4);
    i32(e) = c;
    if (v16 != 0) {
        Num r24 = call_f(f_0029DD80, 0x28D05C, v16, 0);
        int32_t v27 = i32(self + 4);
        i32(f) = b + to_int(r24);
        v19 = b + to_int(call_f(f_0029DC50, 0x28D078, v27, 0));
        i32(g) = v19;
    } else {
        v19 = b + 0xA;
        i32(f) = v19;
        i32(g) = c + 0xA;
    }
    return ret(v19);
}
DECOMP_PORT(0028D008, 0)

// ArtImageDraw
static void decomp_0028D0A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    int32_t v13 = i32(self + 4);
    if (v13 != 0) {
        call(f_0034DFE0, 0x28D0E0, 8);
        call(f_0034DFE0, 0x28D0E8, 4);
        call(f_002979A8, 0x28D0FC, frame.sp, frame.sp + 4, b, c);
        call(f_0029CA40, 0x28D114, i32(self + 4), e, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(0.0f));
        call(f_0034DEC0, 0x28D11C, 8);
        v13 = call(f_0034DEC0, 0x28D124, 4);
    }
    return ret(v13);
}
DECOMP_PORT(0028D0A8, 0)

// ArtImageInit
static void decomp_0028D140(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4132A8;
    i32(self + 4) = call(f_0029C778, 0x28D164, b);
    return ret(self);
}
DECOMP_PORT(0028D140, 0)

// TextImageGetBounds
static void decomp_0028D180(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(d) = b;
    int32_t v18 = i32(self + 8);
    int32_t v19 = i32(self + 4);
    i32(e) = c;
    Num r24 = call_f(f_0029B2D0, 0x28D1C4, v19, v18, Num(1.0f));
    int32_t v27 = i32(self + 4);
    i32(f) = b + to_int(r24);
    int32_t v29 = call(f_0029B2C8, 0x28D1DC, v27);
    i32(g) = b + v29;
    return ret(v29);
}
DECOMP_PORT(0028D180, 0)

// TextImageDraw
static void decomp_0028D200(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_0034DFE0, 0x28D228, 8);
    call(f_0034DFE0, 0x28D230, 4);
    call(f_002979A8, 0x28D244, frame.sp, frame.sp + 4, b, c);
    call(f_002991B0, 0x28D270, i32(self + 4), -1, 9, 0x4115B8, i32(self + 8), Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(0.0f));
    call(f_0034DEC0, 0x28D278, 8);
    return ret(call(f_0034DEC0, 0x28D280, 4));
}
DECOMP_PORT(0028D200, 0)

// TextImageInit
static void decomp_0028D298(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self) = 0x4132D0;
    i32(self + 4) = call(f_00298900, 0x28D2C4, b);
    i32(self + 8) = c;
    return ret(self);
}
DECOMP_PORT(0028D298, 0)

// ImageButtonInit
static void decomp_0028D2E8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    widget::kind(self) = 0x413380;
    int32_t v31 = i32(frame.sp + 0x90);
    int32_t v33 = i32(frame.sp + 0x98);
    call(f_002912F8, 0x28D354, self, c, d, c + e, d + f, 0);
    int32_t v37 = call(f_00273758, 0x28D35C);
    i32(self + 0x250) = c;
    i32(self + 0x254) = d;
    i32(self + 0x24C) = g;
    i32(self + 0x258) = 0;
    widget::animation(self) = v37;
    widget::kind(self) = 0x4131F8;
    call(f_00286320, 0x28D384, self);
    i32(self + 0x270) = b;
    i32(self + 0x26C) = h;
    widget::kind(self) = 0x413400;
    i32(self + 0x264) = v31;
    i32(self + 0x268) = v33;
    i32(self + 0x260) = 0;
    i32(self + 0x25C) = 0;
    return ret(self);
}
DECOMP_PORT(0028D2E8, 0)

// ImageWidgetInit
static void decomp_0028D3D8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28D424, self, b, c, b + e, c + f, d);
    int32_t v28 = call(f_00273758, 0x28D42C);
    i32(self + 0x250) = b;
    i32(self + 0x254) = c;
    i32(self + 0x258) = d;
    i32(self + 0x24C) = g;
    widget::animation(self) = v28;
    widget::kind(self) = 0x4131F8;
    call(f_00286320, 0x28D454, self);
    return ret(self);
}
DECOMP_PORT(0028D3D8, kDiffNoResult)

// MenuLeftUp
static void decomp_0028D478(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v13;
    int32_t v14;
    int32_t v22;
    int32_t v26;
    call_at(i32(widget::kind(self) + 0x48), 0x28D49C, self);
    v13 = i32(self + 0x254);
    i32(self + 0x250) = 0;
    if (v13 >= 0) {
        v14 = i32(self + 0x258);
        if (v14 >= 0) {
            v22 = call(f_00274938, 0x28D4C8, i32(i32(self + 0x24C) + v13 * 0x24), v14);
            v26 = i32(v22 + 0x24);
            if (v26 != 0) {
                v33 = -1;
                if (call_at(v26, 0x28D4E0, i32(v22 + 0x20)) == 0) goto L28D4F4;
            }
            call(f_0027F950, 0x28D4F0, i32(v22 + 0x20));
        }
    }
    v33 = -1;
L28D4F4:
    i32(self + 0x258) = v33;
    i32(self + 0x254) = v33;
    if (widget::is_shown(self) != 0) {
        v33 = 1;
        widget::needs_draw(self) = 1;
    }
    return ret(v33);
}
DECOMP_PORT(0028D478, 0)

// MenuLeftDown
static void decomp_0028D520(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(self + 0x250) = 1;
    call_at(i32(widget::kind(self) + 0x48), 0x28D54C, self);
    int32_t v14 = widget::is_shown(self);
    if (v14 != 0) widget::needs_draw(self) = 1;
    return ret(v14);
}
DECOMP_PORT(0028D520, 0)

// PageGetGroup
static void decomp_0028D570(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v28;
    int32_t v6 = 0;
    int32_t v7 = widget::groups(page::holder(self));
    int32_t v8 = 1;
    for (;;) {
        int32_t v9 = v6 + 1;
        if (v7 == v8) {
            v10 = v6;
            break;
        }
        v10 = v9;
        if (v7 == 1 << (v9 & 0x1F)) break;
        v10 = v6 + 2;
        if (v7 == 1 << ((v6 + 2) & 0x1F)) break;
        v10 = v6 + 3;
        if (v7 == 1 << ((v6 + 3) & 0x1F)) break;
        v10 = v6 + 4;
        if (v7 == 1 << ((v6 + 4) & 0x1F)) break;
        v10 = v6 + 5;
        if (v7 == 1 << ((v6 + 5) & 0x1F)) break;
        v10 = v6 + 6;
        if (v7 == 1 << ((v6 + 6) & 0x1F)) break;
        v28 = v6 + 7;
        if (v7 == 1 << (v28 & 0x1F)) {
            v10 = v28;
            break;
        }
        v6 += 8;
        v8 = 1 << (v6 & 0x1F);
        if (v6 >= 0x20) {
            call(f_00331DF0, 0x28D62C, 0x411580 /* "UICustomControl::GetGroup can't find group for %x!" */, v7, 1);
            v10 = 0;
            break;
        }
    }
    return ret(v10);
}
DECOMP_PORT(0028D570, 0)

// PageWatch
static void decomp_0028D640(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v15 = page::holder(self);
    int32_t v18 = call(f_0012E7D0, 0x28D678, d, 0x411328 /* "WidgetNotify::old_data" */);
    i32(v15 + widget::watched_count(v15) * 0x10 + 0x3C) = b;
    int32_t v29 = v15 + widget::watched_count(v15) * 0x10;
    i32(v29 + 0x40) = d;
    i32(v29 + 0x38) = c;
    i32(v15 + widget::watched_count(v15) * 0x10 + 0x44) = v18;
    int32_t v34 = call(f_003A5E1C, 0x28D6C0, v18, c, d);
    widget::watched_count(v15) = widget::watched_count(v15) + 1;
    return ret(v34);
}
DECOMP_PORT(0028D640, 0)

// PageRedraw
static void decomp_0028D6E8(void) {
    int32_t v4 = result();
    const int32_t self = arg(0);
    int32_t v1 = page::holder(self);
    if (v1 != 0) {
        v4 = 1;
        if (widget::is_shown(v1) != 0) widget::needs_draw(v1) = v4;
    }
    return ret(v4);
}
DECOMP_PORT(0028D6E8, 0)

// ScrollBarLeftUp
static void decomp_0028D710(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x258) = 0;
    return;
}
DECOMP_PORT(0028D710, 0)

// ScrollBarMouseMove
static void decomp_0028D718(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v8 = i32(self + 0x258);
    if (v8 != 0) {
        if (scroll_bar::is_level(self) != 0) {
            int32_t v34 = widget::kind(self);
            int32_t v39 = i32(scroll_bar::scroll(self));
            int32_t v40 = call_at(i32(v34 + 0x74), 0x28D7DC, self, v34, c);
            int32_t v45 = scroll_bar::scroll(self);
            int32_t v55 = i32(v45) - i32(v45 + 4);
            int32_t v58 = to_int(to_float(v39) / to_float(v40) * to_float(b + i32(self + 0x260)));
            i32(v45 + 8) = v58;
            if (v55 < v58) i32(v45 + 8) = v55;
            v8 = i32(v45 + 8);
            if (v8 < 0) i32(v45 + 8) = 0;
        } else {
            int32_t v12 = scroll_bar::scroll(self);
            int32_t v15 = i32(v12);
            int32_t v27 = v15 - i32(v12 + 4);
            int32_t v31 = to_int(to_float(v15) / to_float(widget::bottom(self) - widget::top(self)) * to_float(c + i32(self + 0x264)));
            i32(v12 + 8) = v31;
            if (v27 < v31) i32(v12 + 8) = v27;
            v8 = i32(v12 + 8);
            if (v8 < 0) i32(v12 + 8) = 0;
        }
    }
    return ret(v8);
}
DECOMP_PORT(0028D718, 0)

// IntSliderMouseMove
static void decomp_0028D860(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x260);
    if (v4 != 0) v4 = call_at(i32(widget::kind(self) + 0x38), 0x28D884, self);
    return ret(v4);
}
DECOMP_PORT(0028D860, 0)

// IntSliderLeftUp
static void decomp_0028D890(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(widget::kind(self) + 0x48), 0x28D8B0, self);
    i32(self + 0x260) = 0;
    return ret(v9);
}
DECOMP_PORT(0028D890, 0)

// IntSliderLeftDown
static void decomp_0028D8C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x260) = 1;
    int32_t v14 = widget::left(self);
    int32_t v15 = call_at(i32(widget::kind(self) + 0x74), 0x28D8FC, self, b);
    int32_t v18 = i32(self + 0x258);
    int32_t v20 = i32(self + 0x25C);
    int32_t v35 = quotient((b - v14 - 5) * (v20 - v18), v15 - 0xA) + v18;
    int32_t v36 = v35 < v18;
    int32_t v37 = v36 != 0 ? v18 : v35;
    i32(i32(self + 0x24C)) = v37 >= v20 - 1 ? v20 - 1 : v37;
    return ret(v36);
}
DECOMP_PORT(0028D8C8, 0)

// IntSliderAdded
static void decomp_0028D958(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28D978);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28D994, widget::window(self), i32(self + 0x268), self);
        i32(self + 0x264) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28D9AC, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28D9F4, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028D958, 0)

// IntSliderInit
static void decomp_0028DA20(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28DA78, self, b, c, b + d, c + e, 0);
    int32_t v33 = call(f_00273758, 0x28DA80);
    i32(self + 0x258) = g;
    i32(self + 0x25C) = h;
    i32(self + 0x24C) = f;
    widget::animation(self) = v33;
    widget::kind(self) = 0x412080;
    int32_t v41 = call(f_0012E7D0, 0x28DAAC, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v52 = self + widget::watched_count(self) * 0x10;
    i32(v52 + 0x40) = 4;
    i32(v52 + 0x38) = f;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v41;
    call(f_003A5E1C, 0x28DAF4, v41, f, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    i32(self + 0x250) = call(f_00349078, 0x28DB0C, 0x4114E8 /* "slider1.img" */);
    int32_t v69 = call(f_00349078, 0x28DB1C, 0x4114F8 /* "slider2.img" */);
    int32_t v72 = i32(self + 0x250);
    i32(self + 0x254) = v69;
    if (v72 != 0) {
        int32_t v73 = widget::right(self);
        int32_t v74 = widget::left(self);
        int32_t v76 = call(f_0034A080, 0x28DB38, v72);
        widget::right(self) = widget::left(self) + (v73 - v74);
        widget::bottom(self) = widget::top(self) + v76;
    }
    i32(self + 0x260) = 0;
    i32(self + 0x264) = 0;
    i32(self + 0x268) = call(f_0028BA68, 0x28DB64, b, c);
    return ret(self);
}
DECOMP_PORT(0028DA20, 0)

// SimpleSliderAdded
static void decomp_0028DB98(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28DBB8);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28DBD4, widget::window(self), i32(self + 0x25C), self);
        i32(self + 0x258) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28DBEC, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28DC34, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028DB98, 0)

// SimpleSliderInit
static void decomp_0028DC60(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    widget::kind(self) = 0x413380;
    int32_t v17 = i32(b + 8);
    int32_t v19 = i32(b + 0xC);
    call(f_002912F8, 0x28DCB4, self, v17, v19, v17 + i32(b + 0x14), v19 + i32(b + 0x18), 0);
    int32_t v27 = call(f_00273758, 0x28DCBC);
    i32(self + 0x24C) = c;
    widget::animation(self) = v27;
    widget::kind(self) = 0x412200;
    f32(self + 0x250) = 1.0f / to_float(d);
    int32_t v39 = call(f_00349078, 0x28DCF8, 0x4114F8 /* "slider2.img" */);
    int32_t v42 = i32(b + 0xC);
    i32(self + 0x258) = 0;
    int32_t v43 = i32(b + 8);
    i32(self + 0x254) = v39;
    i32(self + 0x25C) = call(f_0028BA68, 0x28DD0C, v43, v42);
    int32_t v47 = call(f_00337718, 0x28DD14);
    i32(self + 0x260) = v47 - 0xFA;
    i32(self + 0x264) = v47 - 0xFA;
    return ret(self);
}
DECOMP_PORT(0028DC60, 0)

// ScrollBarThumbAt
static void decomp_0028DD40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = slider::bar_left(self);
    int32_t v5 = 0;
    if (b >= v1 - 0x14 && b < v1 + slider::bar_width(self) + 0x14) {
        int32_t v10 = slider::bar_top(self);
        if (c >= v10 - 0x14) v5 = c < v10 + slider::bar_height(self) + 0x14;
    }
    return ret(v5);
}
DECOMP_PORT(0028DD40, 0)

// SliderMouseMove
static void decomp_0028DD98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v7 = slider::is_held(self);
    if (v7 != 0) {
        v7 = call(f_0028DD40, 0x28DDC0, self, b, c);
        if (v7 != 0) {
            int32_t v14 = slider::bar_width(self);
            int32_t v15 = slider::steps(self);
            Num r19 = slider::lowest(self);
            Num r20 = slider::highest(self);
            Num r25 = r20 - r19;
            Num r30 = to_float(v15 - 1);
            Num r48 = r19 + to_float(to_int((r19 + to_float(b - slider::bar_left(self)) * r25 / to_float(v14 - quotient(v14, v15)) - r19) * r30 / r25 + 0.005f)) * r25 / r30;
            if (r48 < r19) r48 = r19;
            if (r20 < r48) r48 = r20;
            v7 = slider::value(self);
            f32(v7) = r48;
        }
    }
    return ret(v7);
}
DECOMP_PORT(0028DD98, 0)

// SliderAdded
static void decomp_0028DEA0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28DEC0);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28DEDC, widget::window(self), i32(self + 0x280), self);
        i32(self + 0x27C) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28DEF4, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28DF3C, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028DEA0, 0)

// MovieWidgetNextPicture
static void decomp_0028DF68(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v27;
    call(f_001A8900, 0x28DF84, 1);
    if (call(f_001A8AD0, 0x28DF94, i32(0x4A1B80)) == 0) {
        v27 = 0;
    } else {
        call(f_001AA160, 0x28DFA8, 0x4A1B68, 0x18, i32(0x4A1B80));
        call(f_0033C150, 0x28DFB0);
        v27 = 1;
        i32(self) = -2;
    }
    return ret(v27);
}
DECOMP_PORT(0028DF68, 0)

// CDetectWatchedChanged
static void decomp_0028DFD8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001AA160, 0x28DFF8, self + 0x25C, 0x18, i32(self + 0x278));
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028DFD8, 0)

// CDetectInit
static void decomp_0028E018(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28E060, self, b, c, b, c, 0);
    int32_t v27 = call(f_00273758, 0x28E068);
    i32(self + 0x258) = f;
    i32(self + 0x274) = d;
    i32(self + 0x278) = e;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    widget::animation(self) = v27;
    widget::kind(self) = 0x412300;
    call(f_001AA160, 0x28E0A0, self + 0x25C, 0x18, e);
    int32_t v41 = call(f_0012E7D0, 0x28E0B0, 0x10, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v52 = self + widget::watched_count(self) * 0x10;
    i32(v52 + 0x40) = 0x10;
    i32(v52 + 0x38) = e;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v41;
    call(f_003A5E1C, 0x28E0F8, v41, e, 0x10);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    call(f_002800C0, 0x28E10C, self);
    return ret(self);
}
DECOMP_PORT(0028E018, 0)

// WidgetRedrawAndKey
static void decomp_0028E130(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    if (i32(self + 0x1C) != 0) i32(self + 0x23C) = 1;
    return ret(call_at(i32(i32(self + 0x248) + 0x60), 0x28E158, self, 0));
}
DECOMP_PORT(0028E130, 0)

// InputPlaceCaret
static void decomp_0028E168(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call(f_00293F68, 0x28E198, i32(self + 0xA60), i32(self + 0xA5C), b - i32(self), c - i32(self + 4));
    i32(self + 0x258) = v15;
    if (i32(self + 0x1C) != 0) {
        v15 = 1;
        i32(self + 0x23C) = 1;
    }
    return ret(v15);
}
DECOMP_PORT(0028E168, 0)

// InputInit
static void decomp_0028E1C0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    i32(self + 0x248) = 0x413380;
    int32_t v26 = i32(frame.sp + 0x68);
    call(f_002912F8, 0x28E210, self, b, c, b + d, c + e + 3, 0);
    i32(self + 0x244) = call(f_00273758, 0x28E218);
    i32(self + 0x248) = 0x412388;
    if (v26 != 0) i8(f) = 0;
    int32_t v35 = i32(frame.sp + 0x60);
    int32_t v36 = g;
    if (g < 0) v36 = 0 - v36;
    i32(self + 0x250) = v36;
    i32(self + 0xA60) = v35;
    i32(self + 0xA5C) = f;
    i32(self + 0x254) = h;
    if (h != 1) {
        i32(self + 0xA68) = 0;
    } else if (g <= 0) {
        i32(self + 0xA68) = 0;
    } else {
        i32(self + 0xA68) = call(f_00349078, 0x28E26C, 0x411478 /* "slider.img" */);
    }
    i32(self + 0x24C) = 0;
    i32(self + 0xA64) = call(f_00349078, 0x28E288, 0x411488 /* "ibeam.img" */);
    i32(self + 0x258) = call(f_003A78A0, 0x28E294, f);
    int32_t v58 = i32(self + 0x250) * i32(self + 0x254);
    int32_t v60 = call(f_0012E7D0, 0x28E2B4, v58, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + i32(self + 0x238) * 0x10 + 0x3C) = 0;
    int32_t v71 = self + i32(self + 0x238) * 0x10;
    i32(v71 + 0x40) = v58;
    i32(v71 + 0x38) = f;
    i32(self + i32(self + 0x238) * 0x10 + 0x44) = v60;
    call(f_003A5E1C, 0x28E2FC, v60, f, v58);
    int32_t v80 = i32(self + 0xA68);
    i32(self + 0x238) = i32(self + 0x238) + 1;
    if (v80 != 0) {
        int32_t v82 = i32(self + 8);
        int32_t v83 = i32(self);
        int32_t v85 = call(f_0034A080, 0x28E320, v80);
        i32(self + 8) = i32(self) + (v82 - v83);
        i32(self + 0xC) = i32(self + 4) + v85;
    }
    return ret(self);
}
DECOMP_PORT(0028E1C0, 0)

// DropListInit
static void decomp_0028E360(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    call(f_00282CD0, 0x28E384, self, b, c, d * 8, e * 8, f, g, 0);
    int32_t v25 = widget::right(self) - widget::left(self);
    i32(self + 0x280) = v25;
    widget::kind(self) = 0x412408;
    i32(self + 0x284) = widget::bottom(self) - widget::top(self);
    int32_t v27 = call(f_00348598, 0x28E3B4);
    widget::right(self) = widget::left(self) + v25 + 0x12;
    widget::bottom(self) = widget::top(self) + v27 + 2;
    return ret(self);
}
DECOMP_PORT(0028E360, 0)

// ListBoxShowRow
static void decomp_0028E3F0(void) {
    int32_t v19 = result();
    const int32_t self = arg(0);
    int32_t v1 = list_box::scroll(self);
    if (v1 != 0) {
        int32_t v3 = list_box::chosen(self);
        int32_t v5 = i32(v1 + 4);
        int32_t v6 = i32(v3);
        if (i32(v1 + 8) + v5 - 1 < v6) {
            int32_t v14 = i32(v1) - v5;
            i32(v1 + 8) = v6 - v5 + 1;
            if (v14 < v6 - v5 + 1) i32(v1 + 8) = v14;
            if (i32(v1 + 8) < 0) i32(v1 + 8) = 0;
        }
        int32_t v18 = i32(v3);
        v19 = v18 < i32(v1 + 8);
        if (v19 != 0) {
            int32_t v22 = i32(v1) - i32(v1 + 4);
            i32(v1 + 8) = v18;
            if (v22 < v18) i32(v1 + 8) = v22;
            v19 = i32(v1 + 8);
            if (v19 < 0) i32(v1 + 8) = 0;
        }
    }
    return ret(v19);
}
DECOMP_PORT(0028E3F0, kDiffNoResult)

// ListBoxCheckWatched
static void decomp_0028E490(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r11;
    call(f_0027FD30, 0x28E4A4, self);
    int32_t v9 = list_box::scroll(self);
    if (v9 == 0) {
        i32(self + 0x274) = 0;
    } else {
        v9 = list_box::mouse_is_outside(self);
        if (v9 == 0) {
            i32(self + 0x274) = 0;
        } else {
            call(f_002718F8, 0x28E4C4);
            v9 = result();
            r11 = result_f();
            Num r14 = f32(self + 0x274) + r11;
            f32(self + 0x274) = r14;
            if (r14 < 0.0f || 0.15f <= r14) {
                int32_t v21 = list_box::scroll(self);
                int32_t v32 = i32(v21 + 8) + list_box::mouse_is_outside(self);
                i32(v21 + 8) = v32;
                int32_t v35 = i32(v21) - i32(v21 + 4);
                f32(self + 0x274) = max(r14 - 0.15f, -0.15f);
                if (v35 < v32) i32(v21 + 8) = v35;
                if (i32(v21 + 8) < 0) i32(v21 + 8) = 0;
                if (list_box::mouse_is_outside(self) >= 0) {
                    v9 = i32(v21 + 4);
                    i32(list_box::chosen(self)) = i32(v21 + 8) + v9 - 1;
                } else {
                    v9 = list_box::chosen(self);
                    i32(v9) = i32(v21 + 8);
                }
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(0028E490, 0)

// MutableMultiGetTextState
static void decomp_0028E5A0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x260);
    if (v1 == 0) return ret(0);
    if (widget::is_enabled(self) == 0) return ret(4);
    return ret(i32(v1) == i32(self + 0x264));
}
DECOMP_PORT(0028E5A0, 0)

// MutableMultiAdded
static void decomp_0028E5D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28E5F8);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28E614, widget::window(self), i32(self + 0x264), self);
        i32(self + 0x260) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28E62C, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28E674, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028E5D8, 0)

// MutableMultiGetText
static void decomp_0028E6A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x25C);
    return ret(call_at(i32(i32(v4) + 0xC), 0x28E6BC, v4));
}
DECOMP_PORT(0028E6A0, 0)

// MutableMultiInit
static void decomp_0028E6C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x28E714, self, b, c, b + d, c + e, 0);
    int32_t v28 = call(f_00273758, 0x28E71C);
    i32(self + 0x258) = f;
    text_widget::width(self) = 0;
    text_widget::height(self) = 0;
    i32(self + 0x254) = 0;
    widget::animation(self) = v28;
    widget::kind(self) = 0x412618;
    int32_t v33 = call(f_00337718, 0x28E740);
    i32(self + 0x25C) = g;
    i32(self + 0x260) = 0;
    i32(self + 0x268) = v33 - 0xFA;
    i32(self + 0x26C) = v33 - 0xFA;
    i32(self + 0x264) = call(f_0028BA68, 0x28E760, b, c);
    return ret(self);
}
DECOMP_PORT(0028E6C8, 0)

// MultiTakeText
static void decomp_0028E788(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(i32(self + 0x25C));
    if (v7 >= 0 && v7 < i32(self + 0x260)) {
        call(f_003A778C, 0x28E7CC, self + 0x270, i32(v7 * 4 + i32(self + 0x2C0)));
    } else {
        i32(self + 0x270) = i32(0x411440);
    }
    call(f_002800C0, 0x28E7F4, self);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(0028E788, 0)

// MultiLeftDown
static void decomp_0028E818(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0028E818, 0)

// MultiGetTextState
static void decomp_0028E820(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x2C4);
    if (v1 == 0) return ret(0);
    if (widget::is_enabled(self) == 0) return ret(4);
    return ret(i32(v1) == i32(self + 0x2C8));
}
DECOMP_PORT(0028E820, 0)

// MultiAdded
static void decomp_0028E858(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00335298, 0x28E878);
    if (v9 != 0) {
        int32_t v17 = call(f_0027F010, 0x28E894, widget::window(self), i32(self + 0x2C8), self);
        i32(self + 0x2C4) = v17;
        int32_t v24 = call(f_0012E7D0, 0x28E8AC, 4, 0x411328 /* "WidgetNotify::old_data" */);
        i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
        int32_t v35 = self + widget::watched_count(self) * 0x10;
        i32(v35 + 0x40) = 4;
        i32(v35 + 0x38) = v17;
        i32(self + widget::watched_count(self) * 0x10 + 0x44) = v24;
        v9 = call(f_003A5E1C, 0x28E8F4, v24, v17, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    return ret(v9);
}
DECOMP_PORT(0028E858, 0)
