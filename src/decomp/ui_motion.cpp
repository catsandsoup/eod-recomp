// Clocks and moving parts of the menus.
// State: 0x3D745C, 0x4A7E88, 0x4A7E90, 0x3D7450, 0x3D7458, 0x4A7EC8, 0x3D7468, 0x3D7464, 0x3D7454, 0x4A7E6C.
// Called by: unlocks, widgets_scroll, ui_windows, menu_champion, menu_movies, menu_extras, menu_save_names, menu_settings, car_viewer.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_00119290(void), f_00271790(void), f_002947A8(void), f_00294BC8(void), f_00294C28(void), f_0029E560(void), f_0029E5B0(void);
void f_0029E688(void), f_0029F8F8(void), f_0029FA20(void), f_0029FA78(void), f_0029FB98(void), f_0029FFA8(void), f_002A0D48(void);
void f_002A0D68(void), f_00331E48(void), f_00337718(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// UiTimeStartOver
static void decomp_0029E560(void) {
    Frame frame(0x10);
    int32_t v9 = 0x989680 < i32(0x4A7E90) - i32(0x4A7E88);
    if (v9 == 0) return ret(v9);
    call(f_00331E48, 0x29E598, 0x413D98 /* "gTime: auto-reset, running out of float precision" */, 0x4A0000);
    return tail(frame, f_0029E5B0);
}
DECOMP_PORT(0029E560, kDiffNoResult)

// UiTimeReset
static void decomp_0029E5B0(void) {
    Frame frame(0x10);
    i32(0x4A7E88) = call(f_00337718, 0x29E5C0);
    return tail(frame, f_0029E688);
}
DECOMP_PORT(0029E5B0, kDiffNoResult)

// UiTimeResume
static void decomp_0029E5D8(void) {
    Frame frame(0x20);
    i32(0x3D7454) = 0;
    if (i32(0x3D7450) != 0) {
        int32_t v7 = call(f_00337718, 0x29E600);
        i32(0x3D7450) = 0;
        i32(0x4A7E88) = i32(0x4A7E88) + (v7 - i32(0x4A7E90)) - 0x10;
    }
    return tail(frame, f_0029E688);
}
DECOMP_PORT(0029E5D8, kDiffNoResult)

// UiTimeStaticInit
static void decomp_0029E638(void) {
    Frame frame(0x10);
    call(f_00119290, 0x29E64C, 0x4A7E80);
    i32(0x4A7E6C) = 0x7B;
    i32(0x4A7E60) = 0x7F000000;
    i32(0x4A7E68) = 0;
    i32(0x4A7E78) = 0;
    i32(0x4A7E70) = 0;
    i32(0x4A7E74) = 0;
    return ret(0x4A7E68);
}
DECOMP_PORT(0029E638, 0)

// UiTimeUpdate
static void decomp_0029E688(void) {
    Frame frame(0x20);
    int32_t v0 = 0x3D0000;
    if (i32(0x3D7450) == 0) {
        call(f_0029E560, 0x29E6A8);
        v0 = call(f_00337718, 0x29E6B0);
        i32(0x4A7E90) = v0;
        i32(0x4A7E8C) = v0;
    }
    return ret(v0);
}
DECOMP_PORT(0029E688, kDiffNoResult)

// UiTimePause
static void decomp_0029E6D0(void) {
    i32(0x3D7450) = 1;
    return ret(1);
}
DECOMP_PORT(0029E6D0, kDiffNoResult)

// UiTimeSeconds
static void decomp_0029E6E0(void) {
    int32_t v7 = i32(0x4A7E90) - i32(0x4A7E88);
    return ret_f(to_float(v7) * 0.001f, v7);
}
DECOMP_PORT(0029E6E0, kDiffFloatRet)

// MotionTurnIn
static void decomp_0029E718(void) {
    Frame frame(0x130);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x34) = 0;
    Num r24 = f32(frame.sp + 0x34);
    f32(frame.sp + 0x40) = x0 * f32(frame.sp) + r24 * f32(frame.sp + 0xC) + r24 * f32(frame.sp + 0x18);
    f32(frame.sp + 0x30) = x0;
    i32(frame.sp + 0x38) = 0;
    f32(frame.sp + 0x44) = x0 * f32(frame.sp + 4) + r24 * f32(frame.sp + 0x10) + r24 * f32(frame.sp + 0x1C);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    f32(frame.sp + 0x30) = r24;
    f32(frame.sp + 0x34) = x1;
    f32(frame.sp + 0x38) = r24;
    Num r56 = call_f(f_0039BB28, 0x29E848, x1);
    Num r61 = call_f(f_0039BD68, 0x29E854, x1);
    f32(frame.sp + 0x50) = r56;
    f32(frame.sp + 0x54) = r24;
    f32(frame.sp + 0x5C) = r24;
    f32(frame.sp + 0x58) = -r61;
    f32(frame.sp + 0x60) = 1.0f;
    f32(frame.sp + 0x70) = r56;
    f32(frame.sp + 0x64) = r24;
    f32(frame.sp + 0x6C) = r24;
    f32(frame.sp + 0x68) = r61;
    Num r66 = call_f(f_0039BB28, 0x29E884, r24);
    Num r71 = call_f(f_0039BD68, 0x29E890, r24);
    f32(frame.sp + 0xA0) = r66;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x84) = r24;
    f32(frame.sp + 0x88) = r24;
    f32(frame.sp + 0x8C) = r24;
    f32(frame.sp + 0x90) = r66;
    f32(frame.sp + 0x98) = r24;
    f32(frame.sp + 0x9C) = -r71;
    f32(frame.sp + 0x94) = r71;
    Num r74 = f32(frame.sp + 0x50);
    Num r75 = f32(frame.sp + 0x88);
    Num r76 = f32(frame.sp + 0x90);
    Num r77 = f32(frame.sp + 0x94);
    Num r78 = f32(frame.sp + 0x84);
    Num r79 = f32(frame.sp + 0x8C);
    Num r80 = f32(frame.sp + 0x5C);
    Num r81 = f32(frame.sp + 0x68);
    Num r82 = f32(frame.sp + 0x98);
    Num r86 = f32(frame.sp + 0x9C);
    Num r90 = f32(frame.sp + 0xA0);
    Num r94 = f32(frame.sp + 0x60);
    Num r95 = f32(frame.sp + 0x6C);
    Num r96 = f32(frame.sp + 0x54);
    Num r97 = f32(frame.sp + 0x58);
    Num r101 = f32(frame.sp + 0x64);
    Num r105 = f32(frame.sp + 0x70);
    f32(frame.sp + 0x50) = r74 * 1.0f + r80 * r78 + r81 * r75;
    f32(frame.sp + 0x5C) = r74 * r79 + r80 * r76 + r81 * r77;
    f32(frame.sp + 0x68) = r74 * r82 + r80 * r86 + r81 * r90;
    f32(frame.sp + 0x54) = r96 * 1.0f + r94 * r78 + r95 * r75;
    f32(frame.sp + 0x60) = r96 * r79 + r94 * r76 + r95 * r77;
    f32(frame.sp + 0x6C) = r96 * r82 + r94 * r86 + r95 * r90;
    f32(frame.sp + 0x58) = r97 * 1.0f + r101 * r78 + r105 * r75;
    f32(frame.sp + 0x64) = r97 * r79 + r101 * r76 + r105 * r77;
    f32(frame.sp + 0x70) = r97 * r82 + r101 * r86 + r105 * r90;
    Num r120 = call_f(f_0039BB28, 0x29E994, r24);
    Num r125 = call_f(f_0039BD68, 0x29E9A0, r24);
    f32(frame.sp + 0x80) = r120;
    f32(frame.sp + 0x90) = r120;
    f32(frame.sp + 0x88) = r24;
    Num r128 = -x0;
    f32(frame.sp + 0x94) = r24;
    f32(frame.sp + 0x98) = r24;
    f32(frame.sp + 0x9C) = r24;
    f32(frame.sp + 0x84) = r125;
    f32(frame.sp + 0x8C) = -r125;
    f32(frame.sp + 0xA0) = 1.0f;
    Num r130 = f32(frame.sp + 0x84);
    Num r131 = f32(frame.sp + 0x88);
    Num r132 = f32(frame.sp + 0x90);
    Num r133 = f32(frame.sp + 0x94);
    Num r134 = f32(frame.sp + 0x50);
    Num r135 = f32(frame.sp + 0x8C);
    Num r136 = f32(frame.sp + 0x80);
    Num r137 = f32(frame.sp + 0x5C);
    Num r138 = f32(frame.sp + 0x68);
    Num r139 = f32(frame.sp + 0x9C);
    Num r142 = r134 * r135 + r137 * r132 + r138 * r133;
    Num r143 = f32(frame.sp + 0x98);
    Num r149 = r134 * r143 + r137 * r139 + r138 * 1.0f;
    Num r150 = f32(frame.sp + 0x60);
    Num r151 = f32(frame.sp + 0x6C);
    Num r152 = f32(frame.sp + 0x54);
    Num r155 = r152 * r136 + r150 * r130 + r151 * r131;
    Num r158 = r152 * r143 + r150 * r139 + r151 * 1.0f;
    Num r159 = f32(frame.sp + 0x58);
    Num r162 = r152 * r135 + r150 * r132 + r151 * r133;
    Num r163 = f32(frame.sp + 0x64);
    Num r164 = f32(frame.sp + 0x70);
    Num r167 = r159 * r136 + r163 * r130 + r164 * r131;
    f32(frame.sp + 0x50) = r134 * r136 + r137 * r130 + r138 * r131;
    Num r170 = r159 * r135 + r163 * r132 + r164 * r133;
    f32(frame.sp + 0x68) = r149;
    f32(frame.sp + 0x5C) = r142;
    Num r173 = r159 * r143 + r163 * r139 + r164 * 1.0f;
    f32(frame.sp + 0x54) = r155;
    f32(frame.sp + 0x60) = r162;
    f32(frame.sp + 0x6C) = r158;
    f32(frame.sp + 0x58) = r167;
    f32(frame.sp + 0x64) = r170;
    f32(frame.sp + 0x70) = r173;
    f32(frame.sp + 0x30) = r128;
    Num r174 = f32(frame.sp + 0xC);
    Num r175 = f32(frame.sp + 0x18);
    Num r176 = f32(frame.sp);
    Num r177 = f32(frame.sp + 0x50);
    Num r180 = r176 * r149 + r174 * r158 + r175 * r173;
    Num r183 = r176 * r177 + r174 * r155 + r175 * r167;
    Num r184 = f32(frame.sp + 0x10);
    Num r185 = f32(frame.sp + 0x1C);
    Num r188 = r176 * r142 + r174 * r162 + r175 * r170;
    Num r189 = f32(frame.sp + 4);
    Num r193 = f32(frame.sp + 0x14);
    Num r196 = r189 * r149 + r184 * r158 + r185 * r173;
    Num r197 = f32(frame.sp + 0x20);
    Num r200 = r189 * r177 + r184 * r155 + r185 * r167;
    Num r201 = f32(frame.sp + 8);
    Num r204 = r189 * r142 + r184 * r162 + r185 * r170;
    f32(frame.sp + 0x40) = r128 * r183 + r24 * r188 + r24 * r180;
    f32(frame.sp + 0x34) = r24;
    f32(frame.sp + 0x38) = r24;
    f32(frame.sp + 8) = r201 * r177 + r193 * r155 + r197 * r167;
    f32(frame.sp + 0x14) = r201 * r142 + r193 * r162 + r197 * r170;
    f32(frame.sp + 0x20) = r201 * r149 + r193 * r158 + r197 * r173;
    f32(frame.sp + 0x18) = r180;
    f32(frame.sp) = r183;
    f32(frame.sp + 0xC) = r188;
    f32(frame.sp + 4) = r200;
    f32(frame.sp + 0x10) = r204;
    f32(frame.sp + 0x1C) = r196;
    f32(frame.sp + 0x44) = r128 * r200 + r24 * r204 + r24 * r196;
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    return ret(call(f_00294C28, 0x29EBE8, frame.sp, Num(1.0f)));
}
DECOMP_PORT(0029E718, 0)

// MotionTurnOut
static void decomp_0029EC18(void) {
    Frame frame(0x130);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    Num r23 = f32(frame.sp + 0x30);
    f32(frame.sp + 0x40) = r23 * f32(frame.sp) + x0 * f32(frame.sp + 0xC) + r23 * f32(frame.sp + 0x18);
    f32(frame.sp + 0x34) = x0;
    i32(frame.sp + 0x38) = 0;
    f32(frame.sp + 0x44) = r23 * f32(frame.sp + 4) + x0 * f32(frame.sp + 0x10) + r23 * f32(frame.sp + 0x1C);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    f32(frame.sp + 0x30) = x1;
    f32(frame.sp + 0x34) = r23;
    f32(frame.sp + 0x38) = r23;
    Num r56 = call_f(f_0039BB28, 0x29ED48, r23);
    Num r61 = call_f(f_0039BD68, 0x29ED54, r23);
    f32(frame.sp + 0x50) = r56;
    f32(frame.sp + 0x54) = r23;
    f32(frame.sp + 0x5C) = r23;
    f32(frame.sp + 0x58) = -r61;
    f32(frame.sp + 0x60) = 1.0f;
    f32(frame.sp + 0x70) = r56;
    f32(frame.sp + 0x64) = r23;
    f32(frame.sp + 0x6C) = r23;
    f32(frame.sp + 0x68) = r61;
    Num r66 = call_f(f_0039BB28, 0x29ED84, x1);
    Num r71 = call_f(f_0039BD68, 0x29ED90, x1);
    f32(frame.sp + 0xA0) = r66;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x84) = r23;
    f32(frame.sp + 0x88) = r23;
    f32(frame.sp + 0x8C) = r23;
    f32(frame.sp + 0x90) = r66;
    f32(frame.sp + 0x98) = r23;
    f32(frame.sp + 0x9C) = -r71;
    f32(frame.sp + 0x94) = r71;
    Num r74 = f32(frame.sp + 0x50);
    Num r75 = f32(frame.sp + 0x88);
    Num r76 = f32(frame.sp + 0x90);
    Num r77 = f32(frame.sp + 0x94);
    Num r78 = f32(frame.sp + 0x84);
    Num r79 = f32(frame.sp + 0x8C);
    Num r80 = f32(frame.sp + 0x5C);
    Num r81 = f32(frame.sp + 0x68);
    Num r82 = f32(frame.sp + 0x98);
    Num r86 = f32(frame.sp + 0x9C);
    Num r90 = f32(frame.sp + 0xA0);
    Num r94 = f32(frame.sp + 0x60);
    Num r95 = f32(frame.sp + 0x6C);
    Num r96 = f32(frame.sp + 0x54);
    Num r97 = f32(frame.sp + 0x58);
    Num r101 = f32(frame.sp + 0x64);
    Num r105 = f32(frame.sp + 0x70);
    f32(frame.sp + 0x50) = r74 * 1.0f + r80 * r78 + r81 * r75;
    f32(frame.sp + 0x5C) = r74 * r79 + r80 * r76 + r81 * r77;
    f32(frame.sp + 0x68) = r74 * r82 + r80 * r86 + r81 * r90;
    f32(frame.sp + 0x54) = r96 * 1.0f + r94 * r78 + r95 * r75;
    f32(frame.sp + 0x60) = r96 * r79 + r94 * r76 + r95 * r77;
    f32(frame.sp + 0x6C) = r96 * r82 + r94 * r86 + r95 * r90;
    f32(frame.sp + 0x58) = r97 * 1.0f + r101 * r78 + r105 * r75;
    f32(frame.sp + 0x64) = r97 * r79 + r101 * r76 + r105 * r77;
    f32(frame.sp + 0x70) = r97 * r82 + r101 * r86 + r105 * r90;
    Num r120 = call_f(f_0039BB28, 0x29EE94, r23);
    Num r125 = call_f(f_0039BD68, 0x29EEA0, r23);
    f32(frame.sp + 0x80) = r120;
    f32(frame.sp + 0x90) = r120;
    f32(frame.sp + 0x88) = r23;
    Num r128 = -x0;
    f32(frame.sp + 0x94) = r23;
    f32(frame.sp + 0x98) = r23;
    f32(frame.sp + 0x9C) = r23;
    f32(frame.sp + 0x84) = r125;
    f32(frame.sp + 0x8C) = -r125;
    f32(frame.sp + 0xA0) = 1.0f;
    Num r130 = f32(frame.sp + 0x84);
    Num r131 = f32(frame.sp + 0x88);
    Num r132 = f32(frame.sp + 0x90);
    Num r133 = f32(frame.sp + 0x94);
    Num r134 = f32(frame.sp + 0x50);
    Num r135 = f32(frame.sp + 0x8C);
    Num r136 = f32(frame.sp + 0x80);
    Num r137 = f32(frame.sp + 0x5C);
    Num r138 = f32(frame.sp + 0x68);
    Num r139 = f32(frame.sp + 0x9C);
    Num r142 = r134 * r135 + r137 * r132 + r138 * r133;
    Num r143 = f32(frame.sp + 0x98);
    Num r149 = r134 * r143 + r137 * r139 + r138 * 1.0f;
    Num r150 = f32(frame.sp + 0x60);
    Num r151 = f32(frame.sp + 0x6C);
    Num r152 = f32(frame.sp + 0x54);
    Num r155 = r152 * r136 + r150 * r130 + r151 * r131;
    Num r158 = r152 * r143 + r150 * r139 + r151 * 1.0f;
    Num r159 = f32(frame.sp + 0x58);
    Num r162 = r152 * r135 + r150 * r132 + r151 * r133;
    Num r163 = f32(frame.sp + 0x64);
    Num r164 = f32(frame.sp + 0x70);
    Num r167 = r159 * r136 + r163 * r130 + r164 * r131;
    f32(frame.sp + 0x50) = r134 * r136 + r137 * r130 + r138 * r131;
    Num r170 = r159 * r135 + r163 * r132 + r164 * r133;
    f32(frame.sp + 0x68) = r149;
    f32(frame.sp + 0x5C) = r142;
    Num r173 = r159 * r143 + r163 * r139 + r164 * 1.0f;
    f32(frame.sp + 0x54) = r155;
    f32(frame.sp + 0x60) = r162;
    f32(frame.sp + 0x6C) = r158;
    f32(frame.sp + 0x58) = r167;
    f32(frame.sp + 0x64) = r170;
    f32(frame.sp + 0x70) = r173;
    f32(frame.sp + 0x30) = r23;
    Num r174 = f32(frame.sp + 0xC);
    Num r175 = f32(frame.sp + 0x18);
    Num r176 = f32(frame.sp);
    Num r177 = f32(frame.sp + 0x50);
    Num r180 = r176 * r149 + r174 * r158 + r175 * r173;
    Num r183 = r176 * r177 + r174 * r155 + r175 * r167;
    Num r184 = f32(frame.sp + 0x10);
    Num r185 = f32(frame.sp + 0x1C);
    Num r188 = r176 * r142 + r174 * r162 + r175 * r170;
    Num r189 = f32(frame.sp + 4);
    Num r193 = f32(frame.sp + 0x14);
    Num r196 = r189 * r149 + r184 * r158 + r185 * r173;
    Num r197 = f32(frame.sp + 0x20);
    Num r200 = r189 * r177 + r184 * r155 + r185 * r167;
    Num r201 = f32(frame.sp + 8);
    Num r204 = r189 * r142 + r184 * r162 + r185 * r170;
    f32(frame.sp + 0x40) = r23 * r183 + r128 * r188 + r23 * r180;
    f32(frame.sp + 0x34) = r128;
    f32(frame.sp + 0x38) = r23;
    f32(frame.sp + 8) = r201 * r177 + r193 * r155 + r197 * r167;
    f32(frame.sp + 0x14) = r201 * r142 + r193 * r162 + r197 * r170;
    f32(frame.sp + 0x20) = r201 * r149 + r193 * r158 + r197 * r173;
    f32(frame.sp + 0x18) = r180;
    f32(frame.sp) = r183;
    f32(frame.sp + 0xC) = r188;
    f32(frame.sp + 4) = r200;
    f32(frame.sp + 0x10) = r204;
    f32(frame.sp + 0x1C) = r196;
    f32(frame.sp + 0x44) = r23 * r200 + r128 * r204 + r23 * r196;
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    return ret(call(f_00294C28, 0x29F0E8, frame.sp, Num(1.0f)));
}
DECOMP_PORT(0029EC18, 0)

// MotionTurnAround
static void decomp_0029F118(void) {
    Frame frame(0x140);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x38) = 0;
    Num r29 = f32(frame.sp + 0x38);
    f32(frame.sp + 0x40) = x0 * f32(frame.sp) + x2 * f32(frame.sp + 0xC) + r29 * f32(frame.sp + 0x18);
    f32(frame.sp + 0x30) = x0;
    f32(frame.sp + 0x34) = x2;
    f32(frame.sp + 0x44) = x0 * f32(frame.sp + 4) + x2 * f32(frame.sp + 0x10) + r29 * f32(frame.sp + 0x1C);
    Num r44 = -x1 * 0.24f;
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    f32(frame.sp + 0x30) = r29;
    f32(frame.sp + 0x34) = x1;
    f32(frame.sp + 0x38) = r44;
    Num r65 = call_f(f_0039BB28, 0x29F26C, x1);
    Num r70 = call_f(f_0039BD68, 0x29F278, x1);
    f32(frame.sp + 0x50) = r65;
    f32(frame.sp + 0x54) = r29;
    f32(frame.sp + 0x5C) = r29;
    f32(frame.sp + 0x58) = -r70;
    f32(frame.sp + 0x60) = 1.0f;
    f32(frame.sp + 0x70) = r65;
    f32(frame.sp + 0x64) = r29;
    f32(frame.sp + 0x6C) = r29;
    f32(frame.sp + 0x68) = r70;
    Num r75 = call_f(f_0039BB28, 0x29F2A8, r29);
    Num r80 = call_f(f_0039BD68, 0x29F2B4, r29);
    f32(frame.sp + 0xA0) = r75;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x84) = r29;
    f32(frame.sp + 0x88) = r29;
    f32(frame.sp + 0x8C) = r29;
    f32(frame.sp + 0x90) = r75;
    f32(frame.sp + 0x98) = r29;
    f32(frame.sp + 0x9C) = -r80;
    f32(frame.sp + 0x94) = r80;
    Num r83 = f32(frame.sp + 0x50);
    Num r84 = f32(frame.sp + 0x88);
    Num r85 = f32(frame.sp + 0x90);
    Num r86 = f32(frame.sp + 0x94);
    Num r87 = f32(frame.sp + 0x84);
    Num r88 = f32(frame.sp + 0x8C);
    Num r89 = f32(frame.sp + 0x5C);
    Num r90 = f32(frame.sp + 0x68);
    Num r91 = f32(frame.sp + 0x98);
    Num r95 = f32(frame.sp + 0x9C);
    Num r99 = f32(frame.sp + 0xA0);
    Num r103 = f32(frame.sp + 0x60);
    Num r104 = f32(frame.sp + 0x6C);
    Num r105 = f32(frame.sp + 0x54);
    Num r106 = f32(frame.sp + 0x58);
    Num r110 = f32(frame.sp + 0x64);
    Num r114 = f32(frame.sp + 0x70);
    f32(frame.sp + 0x50) = r83 * 1.0f + r89 * r87 + r90 * r84;
    f32(frame.sp + 0x5C) = r83 * r88 + r89 * r85 + r90 * r86;
    f32(frame.sp + 0x68) = r83 * r91 + r89 * r95 + r90 * r99;
    f32(frame.sp + 0x54) = r105 * 1.0f + r103 * r87 + r104 * r84;
    f32(frame.sp + 0x60) = r105 * r88 + r103 * r85 + r104 * r86;
    f32(frame.sp + 0x6C) = r105 * r91 + r103 * r95 + r104 * r99;
    f32(frame.sp + 0x58) = r106 * 1.0f + r110 * r87 + r114 * r84;
    f32(frame.sp + 0x64) = r106 * r88 + r110 * r85 + r114 * r86;
    f32(frame.sp + 0x70) = r106 * r91 + r110 * r95 + r114 * r99;
    Num r129 = call_f(f_0039BB28, 0x29F3B8, r44);
    Num r134 = call_f(f_0039BD68, 0x29F3C4, r44);
    f32(frame.sp + 0x80) = r129;
    f32(frame.sp + 0x90) = r129;
    f32(frame.sp + 0x88) = r29;
    Num r137 = -x0;
    f32(frame.sp + 0x94) = r29;
    Num r138 = -x2;
    f32(frame.sp + 0x98) = r29;
    f32(frame.sp + 0x9C) = r29;
    f32(frame.sp + 0x84) = r134;
    f32(frame.sp + 0x8C) = -r134;
    f32(frame.sp + 0xA0) = 1.0f;
    Num r140 = f32(frame.sp + 0x84);
    Num r141 = f32(frame.sp + 0x88);
    Num r142 = f32(frame.sp + 0x90);
    Num r143 = f32(frame.sp + 0x94);
    Num r144 = f32(frame.sp + 0x50);
    Num r145 = f32(frame.sp + 0x8C);
    Num r146 = f32(frame.sp + 0x80);
    Num r147 = f32(frame.sp + 0x5C);
    Num r148 = f32(frame.sp + 0x68);
    Num r149 = f32(frame.sp + 0x9C);
    Num r152 = r144 * r145 + r147 * r142 + r148 * r143;
    Num r153 = f32(frame.sp + 0x98);
    Num r159 = r144 * r153 + r147 * r149 + r148 * 1.0f;
    Num r160 = f32(frame.sp + 0x60);
    Num r161 = f32(frame.sp + 0x6C);
    Num r162 = f32(frame.sp + 0x54);
    Num r165 = r162 * r146 + r160 * r140 + r161 * r141;
    Num r168 = r162 * r153 + r160 * r149 + r161 * 1.0f;
    Num r169 = f32(frame.sp + 0x58);
    Num r172 = r162 * r145 + r160 * r142 + r161 * r143;
    Num r173 = f32(frame.sp + 0x64);
    Num r174 = f32(frame.sp + 0x70);
    Num r177 = r169 * r146 + r173 * r140 + r174 * r141;
    f32(frame.sp + 0x50) = r144 * r146 + r147 * r140 + r148 * r141;
    Num r180 = r169 * r145 + r173 * r142 + r174 * r143;
    f32(frame.sp + 0x68) = r159;
    f32(frame.sp + 0x5C) = r152;
    Num r183 = r169 * r153 + r173 * r149 + r174 * 1.0f;
    f32(frame.sp + 0x54) = r165;
    f32(frame.sp + 0x60) = r172;
    f32(frame.sp + 0x6C) = r168;
    f32(frame.sp + 0x58) = r177;
    f32(frame.sp + 0x64) = r180;
    f32(frame.sp + 0x70) = r183;
    f32(frame.sp + 0x30) = r137;
    Num r184 = f32(frame.sp + 0xC);
    Num r185 = f32(frame.sp + 0x18);
    Num r186 = f32(frame.sp);
    Num r187 = f32(frame.sp + 0x50);
    Num r190 = r186 * r159 + r184 * r168 + r185 * r183;
    Num r193 = r186 * r187 + r184 * r165 + r185 * r177;
    Num r194 = f32(frame.sp + 0x10);
    Num r195 = f32(frame.sp + 0x1C);
    Num r198 = r186 * r152 + r184 * r172 + r185 * r180;
    Num r199 = f32(frame.sp + 4);
    Num r203 = f32(frame.sp + 0x14);
    Num r206 = r199 * r159 + r194 * r168 + r195 * r183;
    Num r207 = f32(frame.sp + 0x20);
    Num r210 = r199 * r187 + r194 * r165 + r195 * r177;
    Num r211 = f32(frame.sp + 8);
    Num r214 = r199 * r152 + r194 * r172 + r195 * r180;
    f32(frame.sp + 0x40) = r137 * r193 + r138 * r198 + r29 * r190;
    f32(frame.sp + 0x34) = r138;
    f32(frame.sp + 0x38) = r29;
    f32(frame.sp + 8) = r211 * r187 + r203 * r165 + r207 * r177;
    f32(frame.sp + 0x14) = r211 * r152 + r203 * r172 + r207 * r180;
    f32(frame.sp + 0x20) = r211 * r159 + r203 * r168 + r207 * r183;
    f32(frame.sp + 0x18) = r190;
    f32(frame.sp) = r193;
    f32(frame.sp + 0xC) = r198;
    f32(frame.sp + 4) = r210;
    f32(frame.sp + 0x10) = r214;
    f32(frame.sp + 0x1C) = r206;
    f32(frame.sp + 0x44) = r137 * r210 + r138 * r214 + r29 * r206;
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    return ret(call(f_00294C28, 0x29F610, frame.sp, Num(1.0f)));
}
DECOMP_PORT(0029F118, 0)

// MotionScaleIn
static void decomp_0029F648(void) {
    Frame frame(0x60);
    const Num x0 = arg_f(0);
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
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x2C) = 0;
    int32_t v13 = i32(0x413DD8);
    u64(frame.sp + 0x30) = u64(0x413DD0);
    i32(frame.sp + 0x38) = v13;
    Num r16 = f32(frame.sp + 0x38);
    Num r17 = f32(frame.sp + 0x30);
    Num r19 = f32(frame.sp + 0x34);
    f32(frame.sp + 0x40) = r17 * f32(frame.sp) + r19 * f32(frame.sp + 0xC) + r16 * f32(frame.sp + 0x18);
    f32(frame.sp + 0x44) = r17 * f32(frame.sp + 4) + r19 * f32(frame.sp + 0x10) + r16 * f32(frame.sp + 0x1C);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    i32(frame.sp + 4) = 0;
    Num r56 = f32(frame.sp + 4);
    Num r57 = -f32(frame.sp + 0x30);
    Num r58 = f32(frame.sp + 0x34);
    Num r59 = f32(frame.sp + 0x38);
    i32(frame.sp + 8) = 0;
    f32(frame.sp + 0x40) = r57 * x0 + r58 * r56 + r59 * r56;
    f32(frame.sp + 0x30) = r57;
    i32(frame.sp + 0x14) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = x0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = x0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    f32(frame.sp + 0x44) = r57 * r56 + r58 * x0 + r59 * r56;
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    return ret(call(f_00294C28, 0x29F834, frame.sp, Num(1.0f - max(r56, min((x0 - 0.25f) / -0.2f, 1.0f)))));
}
DECOMP_PORT(0029F648, 0)

// MotionStaticInit
static void decomp_0029F840(void) {
    Frame frame(0x10);
    call(f_00119290, 0x29F854, 0x4A7EA0);
    i32(0x4A7E98) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0029F840, 0)

// EaseFirstHalf
static void decomp_0029F870(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v13
    return ret_f(1.0f - max(0.0f, min((x0 - 0.5f) / -0.5f, 1.0f)));
}
DECOMP_PORT(0029F870, kDiffFloatRet)

// EaseSecondHalf
static void decomp_0029F8A8(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v11
    return ret_f(1.0f - max(0.0f, min((x0 - 1.0f) / -0.5f, 1.0f)));
}
DECOMP_PORT(0029F8A8, kDiffFloatRet)

// EaseOneMinus
static void decomp_0029F8D8(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v7
    return ret_f(max(0.0f, min(1.0f - x0, 1.0f)));
}
DECOMP_PORT(0029F8D8, kDiffFloatRet)

// EaseFourthPower
static void decomp_0029F8F8(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v9
    Num r6 = max(0.0f, min(1.0f - x0, 1.0f));
    Num r7 = r6 * r6;
    return ret_f(r7 * r7);
}
DECOMP_PORT(0029F8F8, kDiffFloatRet | kDiffNoResult)

// EaseSlowStart
static void decomp_0029F920(void) {
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v9
    Num r1 = x0 * x0;
    return ret_f(max(0.0f, min(1.0f - r1 * r1, 1.0f)));
}
DECOMP_PORT(0029F920, kDiffFloatRet)

// MotionScale
static void decomp_0029F948(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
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
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = x0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = x0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    return ret(call(f_00294C28, 0x29F9E8, frame.sp, Num(1.0f - max(f32(frame.sp + 4), min((x0 - 0.25f) / -0.2f, 1.0f)))));
}
DECOMP_PORT(0029F948, 0)

// MotionFade
static void decomp_0029F9F8(void) {
    Frame frame(0x20);
    const Num x0 = arg_f(0);
    int32_t v6 = call(f_002947A8, 0x29FA0C);
    f32(v6 + 0x34) = x0;
    return ret(v6);
}
DECOMP_PORT(0029F9F8, 0)

// MotionFadeScale
static void decomp_0029FA20(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    return ret(call(f_00294C28, 0x29FA6C, frame.sp, x0));
}
DECOMP_PORT(0029FA20, 0)

// MotionMoveScale
static void decomp_0029FA78(void) {
    Frame frame(0x60);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    i32(frame.sp + 0x24) = 0;
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x2C) = 0;
    f32(frame.sp + 0x30) = x0;
    f32(frame.sp + 0x40) = x0 * f32(frame.sp) + x1 * f32(frame.sp + 0xC) + x2 * f32(frame.sp + 0x18);
    f32(frame.sp + 0x34) = x1;
    f32(frame.sp + 0x38) = x2;
    f32(frame.sp + 0x44) = x0 * f32(frame.sp + 4) + x1 * f32(frame.sp + 0x10) + x2 * f32(frame.sp + 0x1C);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
    return ret(call(f_00294C28, 0x29FB6C, frame.sp, Num(1.0f)));
}
DECOMP_PORT(0029FA78, 0)

// MotionOfGroup
static void decomp_0029FB78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    if (i32(0x4A7EC8) == 0) return tail(f_0029FFA8, self, b, x0);
    return tail(f_0029FB98, self, b, x0);
}
DECOMP_PORT(0029FB78, 0)

// MotionOfGroupSlide
static void decomp_0029FB98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v9;
    if (self != 0) {
        int32_t v17 = motion_sets::current();
        v9 = 1;
        if (i32(v17 + 0x70) == 0 || self != 1) {
            v9 = 3;
            if (i32(v17 + 0x74) == 0 || self != 3) {
                int32_t v30 = 0;
                Num r34 = call_f(f_0029F8F8, 0x29FC2C, Num(1.0f - x0));
                int32_t v36 = call(f_0029FA20, 0x29FC34, r34);
                int32_t v40 = motion_sets::current();
                for (;;) {
                    int32_t v45 = v30;
                    if (i32(v40 + v30 * 4) != 0) call(f_00271790, 0x29FC5C, v45, v36);
                    int32_t v50 = v30 + 1;
                    if (i32(motion_sets::current() + v50 * 4) != 0) call(f_00271790, 0x29FC80, v50, v36);
                    int32_t v61 = v30 + 2;
                    if (i32(motion_sets::current() + v61 * 4) != 0) call(f_00271790, 0x29FCA4, v61, v36);
                    int32_t v72 = v30 + 3;
                    if (i32(motion_sets::current() + v72 * 4) != 0) call(f_00271790, 0x29FCC8, v72, v36);
                    int32_t v83 = v30 + 4;
                    if (i32(motion_sets::current() + v83 * 4) != 0) call(f_00271790, 0x29FCEC, v83, v36);
                    int32_t v94 = v30 + 5;
                    if (i32(motion_sets::current() + v94 * 4) != 0) call(f_00271790, 0x29FD10, v94, v36);
                    int32_t v105 = v30 + 6;
                    if (i32(motion_sets::current() + v105 * 4) != 0) call(f_00271790, 0x29FD34, v105, v36);
                    v30 += 7;
                    v40 = motion_sets::current();
                    if (v30 >= 0x1C) return tail(frame, f_00294BC8, v36);
                }
            }
        }
    } else {
        v9 = 0x3D0000;
        if (i32(motion_sets::current() + 0x70) == 0) {
            f32(b) = 0.75f;
        } else {
            i32(b) = 0;
        }
        i32(b + 4) = 0;
    }
    return ret(v9);
}
DECOMP_PORT(0029FB98, 0)

// MotionPathX
static void decomp_0029FD78(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v19
    Num r1 = f32(self);
    Num r3 = to_float(i32(self + 8));
    return ret_f(r3 + (to_float(i32(self + 0x10)) - r3) * max(0.0f, min((x0 - r1) / (f32(self + 4) - r1), 1.0f)));
}
DECOMP_PORT(0029FD78, kDiffFloatRet)

// MotionPathY
static void decomp_0029FDC8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v19
    Num r1 = f32(self);
    Num r3 = to_float(i32(self + 0xC));
    return ret_f(r3 + (to_float(i32(self + 0x14)) - r3) * max(0.0f, min((x0 - r1) / (f32(self + 4) - r1), 1.0f)));
}
DECOMP_PORT(0029FDC8, kDiffFloatRet)

// MotionPathScale
static void decomp_0029FE18(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v17
    Num r1 = f32(self + 0x18);
    Num r5 = f32(self + 0x20);
    return ret_f(r5 + (f32(self + 0x24) - r5) * max(0.0f, min((x0 - r1) / (f32(self + 0x1C) - r1), 1.0f)));
}
DECOMP_PORT(0029FE18, kDiffFloatRet)

// MotionPathFade
static void decomp_0029FE58(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v17
    Num r1 = f32(self + 0x28);
    Num r5 = f32(self + 0x30);
    return ret_f(r5 + (f32(self + 0x34) - r5) * max(0.0f, min((x0 - r1) / (f32(self + 0x2C) - r1), 1.0f)));
}
DECOMP_PORT(0029FE58, kDiffFloatRet)

// MotionPathPush
static void decomp_0029FE98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r13 = f32(self);
    Num r15 = to_float(i32(self + 8));
    Num r18 = to_float(i32(self + 0xC));
    Num r31 = max(0.0f, min((x0 - r13) / (f32(self + 4) - r13), 1.0f));
    int32_t v36 = call(f_0029FA78, 0x29FF20, Num(r15 + (to_float(i32(self + 0x10)) - r15) * r31), Num(r18 + (to_float(i32(self + 0x14)) - r18) * r31), Num(0.0f));
    Num r39 = f32(self + 0x18);
    Num r43 = f32(self + 0x20);
    f32(v36 + 0x34) = r43 + (f32(self + 0x24) - r43) * max(0.0f, min((x0 - r39) / (f32(self + 0x1C) - r39), 1.0f));
    Num r53 = f32(self + 0x28);
    Num r56 = f32(self + 0x30);
    Num r65 = (f32(self + 0x34) - r56) * max(0.0f, min((x0 - r53) / (f32(self + 0x2C) - r53), 1.0f));
    f32(v36 + 0x30) = r56 + r65;
    return ret_f(r65, v36);
}
DECOMP_PORT(0029FE98, kDiffFloatRet)

// MotionOfGroupTrain
static void decomp_0029FFA8(void) {
    Frame frame(0xC40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v20;
    int32_t v276;
    int32_t v277;
    Num r23;
    uint64_t v279;
    int32_t v25;
    uint64_t v280;
    uint64_t v281;
    uint64_t v283;
    Num r29;
    uint64_t v284;
    int32_t v285;
    int32_t v32;
    int32_t v287;
    int32_t v290;
    int32_t v35;
    int32_t v36;
    int32_t v294;
    Num r39;
    int32_t v295;
    int32_t v297;
    int32_t v52;
    int32_t i;
    int32_t v54;
    int32_t v310;
    int32_t v311;
    int32_t v316;
    Num r320;
    Num r322;
    Num r69;
    Num r325;
    Num r80;
    Num r337;
    Num r84;
    int32_t v342;
    Num r345;
    Num r348;
    Num r357;
    Num r360;
    int32_t v369;
    Num r382;
    int32_t v165;
    uint64_t v176;
    uint64_t v177;
    uint64_t v178;
    int32_t v179;
    uint64_t v181;
    int32_t v182;
    uint64_t v191;
    uint64_t v192;
    uint64_t v193;
    Num r209;
    Num r213;
    Num r229;
    i32(frame.sp + 0xB50) = self;
    v20 = motion_sets::current();
    r23 = 0.8f;
    v25 = i32(frame.sp + 0xB50);
    if (i32(v20 + 0x7C) != 0) r23 = 0.24f;
    r29 = x0;
    if (v25 != 0) {
        if (i32(v20 + 0x70) == 0 || i32(frame.sp + 0xB50) != 1) {
            v52 = i32(frame.sp + 0xB50);
            if (i32(motion_sets::current() + 0x74) == 0) goto L2A00F0;
            v54 = frame.sp + 0x2D0;
            if (v52 != 3) goto L2A00F4;
        }
        r29 = 1.0f;
L2A00F0:
        v54 = frame.sp + 0x2D0;
L2A00F4:
        call(f_003A5FD0, 0x2A0104, v54, 0, 0x3C);
        r69 = 0.5f / r23;
        i32(frame.sp + 0x308) = 1;
        i32(frame.sp + 0x2D8) = 0x146;
        f32(frame.sp + 0x2EC) = 1.0f;
        f32(frame.sp + 0x2F0) = 1.0f;
        f32(frame.sp + 0x2F4) = 1.0f;
        f32(frame.sp + 0x2FC) = 1.0f;
        f32(frame.sp + 0x300) = 1.0f;
        f32(frame.sp + 0x2D4) = r69;
        f32(frame.sp + 0x304) = 1.0f;
        call(f_003A5FD0, 0x2A0154, frame.sp + 0x30C, 0, 0x3C);
        i32(frame.sp + 0x318) = -67;
        r80 = 0.2f / r23;
        i32(frame.sp + 0x344) = 2;
        f32(frame.sp + 0x310) = 1.0f;
        f32(frame.sp + 0x328) = 1.0f;
        f32(frame.sp + 0x32C) = 1.0f;
        f32(frame.sp + 0x330) = 1.0f;
        f32(frame.sp + 0x338) = 1.0f;
        r84 = 1.0f - r80;
        f32(frame.sp + 0x33C) = 1.0f;
        f32(frame.sp + 0x340) = 1.0f;
        f32(frame.sp + 0x30C) = r84;
        call(f_003A5FD0, 0x2A01A8, frame.sp + 0x348, 0, 0x3C);
        i32(frame.sp + 0x380) = 3;
        i32(frame.sp + 0x354) = 0x28;
        i32(frame.sp + 0x35C) = -27;
        f32(frame.sp + 0x34C) = r80;
        f32(frame.sp + 0x364) = 1.0f;
        f32(frame.sp + 0x368) = 1.0f;
        f32(frame.sp + 0x36C) = 1.0f;
        f32(frame.sp + 0x374) = 1.0f;
        f32(frame.sp + 0x378) = 1.0f;
        f32(frame.sp + 0x37C) = 1.0f;
        call(f_003A5FD0, 0x2A01EC, frame.sp + 0x384, 0, 0x3C);
        f32(frame.sp + 0x388) = r69;
        i32(frame.sp + 0x3BC) = 4;
        i32(frame.sp + 0x38C) = 0x146;
        f32(frame.sp + 0x3A0) = 1.0f;
        f32(frame.sp + 0x3A4) = 1.0f;
        f32(frame.sp + 0x3A8) = 1.0f;
        f32(frame.sp + 0x3B0) = 1.0f;
        f32(frame.sp + 0x3B4) = 1.0f;
        f32(frame.sp + 0x3B8) = 1.0f;
        call(f_003A5FD0, 0x2A0224, frame.sp + 0x3C0, 0, 0x3C);
        f32(frame.sp + 0x3C4) = r69;
        i32(frame.sp + 0x3C8) = 0x146;
        i32(frame.sp + 0x3F8) = 7;
        f32(frame.sp + 0x3D8) = r84;
        f32(frame.sp + 0x3DC) = 1.0f;
        f32(frame.sp + 0x3E4) = 1.0f;
        f32(frame.sp + 0x3EC) = 1.0f;
        f32(frame.sp + 0x3F0) = 1.0f;
        f32(frame.sp + 0x3F4) = 1.0f;
        call(f_003A5FD0, 0x2A025C, frame.sp + 0x3FC, 0, 0x3C);
        i32(frame.sp + 0x404) = 0x130;
        i32(frame.sp + 0x434) = 5;
        f32(frame.sp + 0x3FC) = r84;
        f32(frame.sp + 0x400) = 1.0f;
        f32(frame.sp + 0x418) = 1.0f;
        f32(frame.sp + 0x41C) = 1.0f;
        f32(frame.sp + 0x420) = 1.0f;
        f32(frame.sp + 0x428) = 1.0f;
        f32(frame.sp + 0x42C) = 1.0f;
        f32(frame.sp + 0x430) = 1.0f;
        call(f_003A5FD0, 0x2A029C, frame.sp + 0x438, 0, 0x3C);
        i32(frame.sp + 0x440) = -283;
        i32(frame.sp + 0x470) = 6;
        f32(frame.sp + 0x438) = r84;
        f32(frame.sp + 0x43C) = 1.0f;
        f32(frame.sp + 0x454) = 1.0f;
        f32(frame.sp + 0x458) = 1.0f;
        f32(frame.sp + 0x45C) = 1.0f;
        f32(frame.sp + 0x464) = 1.0f;
        f32(frame.sp + 0x468) = 1.0f;
        f32(frame.sp + 0x46C) = 1.0f;
        call(f_003A5FD0, 0x2A02DC, frame.sp + 0x474, 0, 0x3C);
        i32(frame.sp + 0x47C) = 0x80;
        i32(frame.sp + 0x4AC) = 8;
        f32(frame.sp + 0x474) = r84;
        f32(frame.sp + 0x478) = 1.0f;
        f32(frame.sp + 0x490) = 1.0f;
        f32(frame.sp + 0x494) = 1.0f;
        f32(frame.sp + 0x498) = 1.0f;
        f32(frame.sp + 0x4A0) = 1.0f;
        f32(frame.sp + 0x4A4) = 1.0f;
        f32(frame.sp + 0x4A8) = 1.0f;
        call(f_003A5FD0, 0x2A031C, frame.sp + 0x4B0, 0, 0x3C);
        f32(frame.sp + 0x4B4) = r80;
        i32(frame.sp + 0x4B8) = -128;
        i32(frame.sp + 0x4E8) = 9;
        f32(frame.sp + 0x4CC) = 1.0f;
        f32(frame.sp + 0x4D0) = 1.0f;
        f32(frame.sp + 0x4D4) = 1.0f;
        f32(frame.sp + 0x4DC) = 1.0f;
        f32(frame.sp + 0x4E0) = 1.0f;
        f32(frame.sp + 0x4E4) = 1.0f;
        call(f_003A5FD0, 0x2A0358, frame.sp + 0x4EC, 0, 0x3C);
        i32(frame.sp + 0x4F4) = 0xA7;
        i32(frame.sp + 0x524) = 0x19;
        f32(frame.sp + 0x4EC) = r84;
        f32(frame.sp + 0x4F0) = 1.0f;
        f32(frame.sp + 0x508) = 1.0f;
        f32(frame.sp + 0x50C) = 1.0f;
        f32(frame.sp + 0x510) = 1.0f;
        f32(frame.sp + 0x518) = 1.0f;
        f32(frame.sp + 0x51C) = 1.0f;
        f32(frame.sp + 0x520) = 1.0f;
        call(f_003A5FD0, 0x2A0398, frame.sp + 0x528, 0, 0x3C);
        i32(frame.sp + 0x530) = -161;
        i32(frame.sp + 0x560) = 0x1A;
        f32(frame.sp + 0x528) = r84;
        f32(frame.sp + 0x52C) = 1.0f;
        f32(frame.sp + 0x544) = 1.0f;
        f32(frame.sp + 0x548) = 1.0f;
        f32(frame.sp + 0x54C) = 1.0f;
        f32(frame.sp + 0x554) = 1.0f;
        f32(frame.sp + 0x558) = 1.0f;
        f32(frame.sp + 0x55C) = 1.0f;
        call(f_003A5FD0, 0x2A03D8, frame.sp + 0x564, 0, 0x3C);
        i32(frame.sp + 0x59C) = 0x1B;
        v165 = frame.sp;
        f32(frame.sp + 0x57C) = r84;
        f32(frame.sp + 0x598) = 1.0f;
        f32(frame.sp + 0x568) = 1.0f;
        f32(frame.sp + 0x580) = 1.0f;
        f32(frame.sp + 0x588) = 1.0f;
        f32(frame.sp + 0x590) = 1.0f;
        f32(frame.sp + 0x594) = 1.0f;
        i32(frame.sp + 0xB58) = frame.sp + 0xA20;
        i32(frame.sp + 0xB5C) = frame.sp + 0xA5C;
        i32(frame.sp + 0xB60) = frame.sp + 0xA98;
        i32(frame.sp + 0xB64) = frame.sp + 0xAD4;
        i32(frame.sp + 0xB54) = frame.sp + 0xB10;
        for (;;) {
            v176 = u64(v54 + 8);
            v177 = u64(v54 + 0x10);
            v178 = u64(v54 + 0x18);
            u64(v165) = u64(v54);
            u64(v165 + 8) = v176;
            u64(v165 + 0x10) = v177;
            u64(v165 + 0x18) = v178;
            v54 += 0x20;
            v165 += 0x20;
            if (v54 == frame.sp + 0x590) {
                v179 = 0x413E18;
                v181 = u64(v54 + 8);
                u64(v165) = u64(v54);
                u64(v165 + 8) = v181;
                v182 = frame.sp + 0x5A0;
                for (;;) {
                    v191 = u64(v179 + 8);
                    v192 = u64(v179 + 0x10);
                    v193 = u64(v179 + 0x18);
                    u64(v182) = u64(v179);
                    u64(v182 + 8) = v191;
                    u64(v182 + 0x10) = v192;
                    u64(v182 + 0x18) = v193;
                    v179 += 0x20;
                    v182 += 0x20;
                    if (v179 == 0x413F78) {
                        u64(v182) = u64(v179);
                        call(f_003A5FD0, 0x2A056C, frame.sp + 0x930, 0, 0x3C);
                        i32(frame.sp + 0x93C) = -67;
                        r209 = 0.2f / r23;
                        i32(frame.sp + 0x968) = 2;
                        f32(frame.sp + 0x934) = 1.0f;
                        f32(frame.sp + 0x94C) = 1.0f;
                        f32(frame.sp + 0x950) = 1.0f;
                        f32(frame.sp + 0x954) = 1.0f;
                        f32(frame.sp + 0x95C) = 1.0f;
                        r213 = 1.0f - r209;
                        f32(frame.sp + 0x960) = 1.0f;
                        f32(frame.sp + 0x964) = 1.0f;
                        f32(frame.sp + 0x930) = r213;
                        call(f_003A5FD0, 0x2A05C8, frame.sp + 0x96C, 0, 0x3C);
                        f32(frame.sp + 0x970) = r209;
                        i32(frame.sp + 0x980) = -27;
                        i32(frame.sp + 0x9A4) = 3;
                        i32(frame.sp + 0x978) = -27;
                        f32(frame.sp + 0x988) = 1.0f;
                        f32(frame.sp + 0x98C) = 1.0f;
                        f32(frame.sp + 0x990) = 1.0f;
                        f32(frame.sp + 0x998) = 1.0f;
                        f32(frame.sp + 0x99C) = 1.0f;
                        f32(frame.sp + 0x9A0) = 1.0f;
                        call(f_003A5FD0, 0x2A0608, frame.sp + 0x9A8, 0, 0x3C);
                        i32(frame.sp + 0x9E0) = 4;
                        r229 = 0.5f / r23;
                        i32(frame.sp + 0x9B0) = -326;
                        f32(frame.sp + 0x9C0) = r213;
                        f32(frame.sp + 0x9C4) = 1.0f;
                        f32(frame.sp + 0x9CC) = 1.0f;
                        f32(frame.sp + 0x9D4) = 1.0f;
                        f32(frame.sp + 0x9D8) = 1.0f;
                        f32(frame.sp + 0x9AC) = r229;
                        f32(frame.sp + 0x9DC) = 1.0f;
                        call(f_003A5FD0, 0x2A064C, frame.sp + 0x9E4, 0, 0x3C);
                        i32(frame.sp + 0x9EC) = 0x130;
                        i32(frame.sp + 0xA1C) = 5;
                        f32(frame.sp + 0x9E4) = r213;
                        f32(frame.sp + 0x9E8) = 1.0f;
                        f32(frame.sp + 0xA00) = 1.0f;
                        f32(frame.sp + 0xA04) = 1.0f;
                        f32(frame.sp + 0xA08) = 1.0f;
                        f32(frame.sp + 0xA10) = 1.0f;
                        f32(frame.sp + 0xA14) = 1.0f;
                        f32(frame.sp + 0xA18) = 1.0f;
                        call(f_003A5FD0, 0x2A068C, i32(frame.sp + 0xB58), 0, 0x3C);
                        i32(frame.sp + 0xA28) = -283;
                        i32(frame.sp + 0xA58) = 6;
                        f32(frame.sp + 0xA20) = r213;
                        f32(frame.sp + 0xA24) = 1.0f;
                        f32(frame.sp + 0xA3C) = 1.0f;
                        f32(frame.sp + 0xA40) = 1.0f;
                        f32(frame.sp + 0xA44) = 1.0f;
                        f32(frame.sp + 0xA4C) = 1.0f;
                        f32(frame.sp + 0xA50) = 1.0f;
                        f32(frame.sp + 0xA54) = 1.0f;
                        call(f_003A5FD0, 0x2A06CC, i32(frame.sp + 0xB5C), 0, 0x3C);
                        f32(frame.sp + 0xA60) = r229;
                        i32(frame.sp + 0xA64) = -326;
                        i32(frame.sp + 0xA94) = 1;
                        f32(frame.sp + 0xA78) = 1.0f;
                        f32(frame.sp + 0xA7C) = 1.0f;
                        f32(frame.sp + 0xA80) = 1.0f;
                        f32(frame.sp + 0xA88) = 1.0f;
                        f32(frame.sp + 0xA8C) = 1.0f;
                        f32(frame.sp + 0xA90) = 1.0f;
                        call(f_003A5FD0, 0x2A0704, i32(frame.sp + 0xB60), 0, 0x3C);
                        i32(frame.sp + 0xAA0) = 0x80;
                        i32(frame.sp + 0xAD0) = 8;
                        f32(frame.sp + 0xA98) = r213;
                        f32(frame.sp + 0xA9C) = 1.0f;
                        f32(frame.sp + 0xAB4) = 1.0f;
                        f32(frame.sp + 0xAB8) = 1.0f;
                        f32(frame.sp + 0xABC) = 1.0f;
                        f32(frame.sp + 0xAC4) = 1.0f;
                        f32(frame.sp + 0xAC8) = 1.0f;
                        f32(frame.sp + 0xACC) = 1.0f;
                        call(f_003A5FD0, 0x2A0744, i32(frame.sp + 0xB64), 0, 0x3C);
                        i32(frame.sp + 0xADC) = 0xA7;
                        i32(frame.sp + 0xB0C) = 0x19;
                        f32(frame.sp + 0xAD4) = r213;
                        f32(frame.sp + 0xAD8) = 1.0f;
                        f32(frame.sp + 0xAF0) = 1.0f;
                        f32(frame.sp + 0xAF4) = 1.0f;
                        f32(frame.sp + 0xAF8) = 1.0f;
                        f32(frame.sp + 0xB00) = 1.0f;
                        f32(frame.sp + 0xB04) = 1.0f;
                        f32(frame.sp + 0xB08) = 1.0f;
                        call(f_003A5FD0, 0x2A0784, i32(frame.sp + 0xB54), 0, 0x3C);
                        i32(frame.sp + 0xB18) = -161;
                        v276 = frame.sp + 0x930;
                        f32(frame.sp + 0xB10) = r213;
                        v277 = frame.sp + 0x710;
                        f32(frame.sp + 0xB44) = 1.0f;
                        i32(frame.sp + 0xB48) = 0x1A;
                        f32(frame.sp + 0xB14) = 1.0f;
                        f32(frame.sp + 0xB2C) = 1.0f;
                        f32(frame.sp + 0xB30) = 1.0f;
                        f32(frame.sp + 0xB34) = 1.0f;
                        f32(frame.sp + 0xB3C) = 1.0f;
                        f32(frame.sp + 0xB40) = 1.0f;
                        for (;;) {
                            v279 = u64(v276 + 8);
                            v280 = u64(v276 + 0x10);
                            v281 = u64(v276 + 0x18);
                            u64(v277) = u64(v276);
                            u64(v277 + 8) = v279;
                            u64(v277 + 0x10) = v280;
                            u64(v277 + 0x18) = v281;
                            v276 += 0x20;
                            v277 += 0x20;
                            if (v276 == frame.sp + 0xB30) {
                                v283 = u64(v276 + 8);
                                v284 = u64(v276 + 0x10);
                                v285 = i32(v276 + 0x18);
                                u64(v277) = u64(v276);
                                u64(v277 + 8) = v283;
                                u64(v277 + 0x10) = v284;
                                i32(v277 + 0x18) = v285;
                                v287 = i32(frame.sp + 0xB50);
                                if (v287 != 2) {
                                    v290 = motion_sets::current();
                                    if (i32(v290 + 0x78) != (v287 == 1)) {
                                        v294 = frame.sp + 0x710;
                                        if (i32(v290 + 0x80) != 0) {
                                            v295 = 9;
                                            goto L2A0874;
                                        }
                                        v294 = frame.sp + 0x5A0;
                                        v295 = 6;
                                        goto L2A0874;
                                    }
                                }
                                v294 = frame.sp;
                                v295 = 0xC;
L2A0874:
                                v297 = 0;
                                for (;;) {
                                    i = 0;
                                    if (i32(motion_sets::current() + v297 * 4) == 0) {
                                        ++v297;
                                    } else {
                                        v310 = 0;
                                        if (v295 == 0) {
                                            v311 = v297 + 1;
                                        } else {
                                            v311 = v297 + 1;
                                            for (;;) {
                                                v316 = i * 0x3C + v294;
                                                ++i;
                                                if (i32(v316 + 0x38) == v297) {
                                                    r320 = f32(v316);
                                                    r322 = to_float(i32(v316 + 8));
                                                    r325 = to_float(i32(v316 + 0xC));
                                                    r337 = max(0.0f, min((r29 - r320) / (f32(v316 + 4) - r320), 1.0f));
                                                    v342 = call(f_0029FA78, 0x2A0944, Num(r322 + (to_float(i32(v316 + 0x10)) - r322) * r337), Num(r325 + (to_float(i32(v316 + 0x14)) - r325) * r337), Num(0.0f));
                                                    r345 = f32(v316 + 0x18);
                                                    v310 = v342;
                                                    r348 = f32(v316 + 0x20);
                                                    f32(v342 + 0x34) = r348 + (f32(v316 + 0x24) - r348) * max(0.0f, min((r29 - r345) / (f32(v316 + 0x1C) - r345), 1.0f));
                                                    r357 = f32(v316 + 0x28);
                                                    r360 = f32(v316 + 0x30);
                                                    f32(v342 + 0x30) = r360 + (f32(v316 + 0x34) - r360) * max(0.0f, min((r29 - r357) / (f32(v316 + 0x2C) - r357), 1.0f));
                                                    break;
                                                }
                                                if (i >= v295) break;
                                            }
                                        }
                                        v369 = v297;
                                        if (v310 == 0) {
                                            if (v297 >= 0 && v297 >= 7 && v297 == 0xA) {
                                                v310 = call(f_002947A8, 0x2A09E0);
                                                r382 = max(0.0f, min((r29 - 0.2f) / 0.8f, 1.0f));
                                                f32(v310 + 0x30) = r382 * r382;
                                            } else {
                                                v310 = call(f_002947A8, 0x2A0A14);
                                            }
                                            v369 = v297;
                                        }
                                        call(f_00271790, 0x2A0A24, v369, v310);
                                        call(f_00294BC8, 0x2A0A2C, v310);
                                        v297 = v311;
                                    }
                                    v36 = v297 < 0x1C;
                                    if (v36 == 0) return ret(v36);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        v32 = i32(v20 + 0x70);
        if (i32(v20 + 0x78) == 0) {
            if (v32 == 0) {
                f32(b) = 0.24f;
            } else {
                i32(b) = 0;
            }
            v36 = motion_sets::current();
            if (i32(v36 + 0x74) == 0) {
                f32(b + 4) = r23;
            } else {
                i32(b + 4) = 0;
            }
        } else {
            if (v32 == 0) {
                f32(b) = r23;
            } else {
                i32(b) = 0;
            }
            v35 = motion_sets::current();
            v36 = i32(v35 + 0x74);
            if (v36 != 0) {
                i32(b + 4) = 0;
            } else {
                v36 = i32(v35 + 0x80);
                r39 = 0.24f;
                if (v36 != 0) r39 = r23;
                f32(b + 4) = r39;
            }
        }
    }
    return ret(v36);
}
DECOMP_PORT(0029FFA8, 0)

// UiMotionStaticInit
static void decomp_002A0A90(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A0AA4, 0x4A7EC0);
    i32(0x4A7EA8) = 0;
    i32(0x4A7EAC) = 0x7B;
    i32(0x4A7EB8) = 0;
    i32(0x4A7EB0) = 0;
    i32(0x4A7EB4) = 0;
    return ret(0x4A7EA8);
}
DECOMP_PORT(002A0A90, 0)

// MotionOff
static void decomp_002A0AD0(void) {
    i32(0x4A7EC8) = 0;
    return ret(0x4A0000);
}
DECOMP_PORT(002A0AD0, kDiffNoResult)

// MotionOn
static void decomp_002A0AE0(void) {
    i32(0x4A7EC8) = 1;
    return ret(1);
}
DECOMP_PORT(002A0AE0, kDiffNoResult)

// MotionNextIsQuick
static void decomp_002A0AF0(void) {
    i32(0x3D7468) = 1;
    return ret(1);
}
DECOMP_PORT(002A0AF0, kDiffNoResult)

// MotionAllowIn
static void decomp_002A0B00(void) {
    i32(motion_sets::current() + 0x78) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B00, kDiffNoResult)

// MotionNextStartsStill
static void decomp_002A0B10(void) {
    i32(0x3D7464) = 1;
    return ret(1);
}
DECOMP_PORT(002A0B10, kDiffNoResult)

// MotionGoBackwards
static void decomp_002A0B20(void) {
    i32(motion_sets::current() + 0x80) = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B20, kDiffNoResult)

// MotionLeave
static void decomp_002A0B38(void) {
    i32(motion_sets::current() + 0x78) = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B38, kDiffNoResult)

// MotionHoldOutOff
static void decomp_002A0B50(void) {
    i32(motion_sets::current() + 0x74) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B50, 0)

// MotionHoldInOff
static void decomp_002A0B60(void) {
    i32(motion_sets::current() + 0x70) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B60, 0)

// MotionHoldOut
static void decomp_002A0B70(void) {
    i32(motion_sets::current() + 0x74) = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B70, 0)

// MotionHoldIn
static void decomp_002A0B88(void) {
    i32(motion_sets::current() + 0x70) = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0B88, 0)

// MotionUseGroup
static void decomp_002A0BA0(void) {
    const int32_t self = arg(0);
    int32_t v4 = motion_sets::current() + self * 4;
    if (i32(v4) == 0) i32(v4) = 1;
    return ret(1);
}
DECOMP_PORT(002A0BA0, kDiffNoResult)

// MotionPop
static void decomp_002A0BC8(void) {
    Frame frame(0x30);
    int32_t v9;
    int32_t v6 = motion_sets::current();
    int32_t v7 = motion_sets::first();
    if (v7 != v6) {
        int32_t v12 = v7;
        int32_t v13 = i32(v12 + 0x84);
        if (v13 != v6) {
            for (;;) {
                v12 = v13;
                int32_t v14 = i32(v12 + 0x84);
                v13 = v14;
                if (v14 == v6) break;
            }
        }
        v9 = call(f_002A0D48, 0x2A0C34, motion_sets::current());
        motion_sets::current() = v12;
        i32(v12 + 0x84) = 0;
    } else {
        v9 = call(f_002A0D48, 0x2A0BF4, v6);
        motion_sets::first() = 0;
        motion_sets::current() = 0;
    }
    return ret(v9);
}
DECOMP_PORT(002A0BC8, kDiffNoResult)

// MotionPush
static void decomp_002A0C50(void) {
    Frame frame(0x20);
    int32_t v6;
    if (motion_sets::first() != 0) {
        v6 = call(f_002A0D68, 0x2A0C88);
        i32(motion_sets::current() + 0x84) = v6;
    } else {
        v6 = call(f_002A0D68, 0x2A0C74);
        motion_sets::first() = v6;
    }
    motion_sets::current() = v6;
    int32_t v14 = motion_sets::current();
    int32_t v17 = i32(0x3D7468);
    int32_t v18 = i32(0x3D7464) ^ 1;
    i32(v14 + 0x80) = 0;
    i32(v14 + 0x78) = v18;
    i32(v14 + 0x7C) = v17;
    i32(v14 + 0x70) = 0;
    i32(v14 + 0x74) = 0;
    i32(0x3D7464) = 0;
    i32(0x3D7468) = 0;
    return ret(v18);
}
DECOMP_PORT(002A0C50, kDiffNoResult)

// MotionEnd
static void decomp_002A0CE0(void) {
    i32(0x3D7460) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002A0CE0, kDiffNoResult)
