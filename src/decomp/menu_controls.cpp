// Settings of the controller.
// Files: owheel.img, opdrive2.lyt, controller2.lyt, opcontrl.lyt, controller.lyt.
// Names it looks up (settings, widgets, parts): digital_braking, digital_throttle, force_feedback, nonlinear_steering, steer_dead_spot,
// steer_dampening, throttle_overshoot, brake_overshoot, Digital, Soft, Hard, testing_prompt, instr, wheel, throttle_mode, brake_mode, rumble,
// circle_list, player, steer_sens, steer_deadspot, default, units, button8, #c_lyt, #vib, #units, button1_1, button3, button4, button5, button6,
// button7, button1_2, button2, button9, button10, controller, line1, line2, without, with, controller_layout, airlift, throttle2, braking2,
// look_left, look_right, steer_left, steer_right, steer2_left, steer2_right, reverse, alt_reverse, help, throttle, dig_throttle, braking,
// dig_braking, e_brake and 4 more.
// State: 0x3D7534, 0x3D7544, 0x3D7538, 0x3D7530, 0x4A8168, 0x4A8170, 0x4A8160, 0x4A81AC, 0x3D753C, 0x4A8190.
// Called by: menu_race, car_viewer, menu_extras.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_00119290(void), f_00119428(void), f_00137568(void), f_001376A8(void), f_00137750(void), f_001377C0(void), f_00137838(void);
void f_001378A8(void), f_00137940(void), f_0013D2B8(void), f_0013D3A0(void), f_0013D3C8(void), f_0013D448(void), f_0013D460(void);
void f_00183C28(void), f_00183FB0(void), f_00184098(void), f_00270C10(void), f_00271420(void), f_00271490(void), f_00271878(void);
void f_00273790(void), f_00273890(void), f_00273988(void), f_00273D80(void), f_002A0AF0(void), f_002A0B00(void), f_002A8FB0(void);
void f_002A9080(void), f_002A9148(void), f_002A99B0(void), f_002AA408(void), f_002AA478(void), f_002AA490(void), f_002AA9C0(void);
void f_002AA9D8(void), f_002AAA58(void), f_002AADE8(void), f_002AB4E8(void), f_002AB540(void), f_002AB850(void), f_002AB8D0(void);
void f_00331DF0(void), f_00331E48(void), f_00333C18(void), f_00335278(void), f_00335288(void), f_0033C2C8(void), f_00349078(void);
void f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// PadSettingsRead
static void decomp_002A8FB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_002AADE8, 0x2A8FCC, self);
    call(f_00137750, 0x2A8FE0, menu_state::save_file(), 0x415860 /* "digital_braking" */, self + 4);
    call(f_00137750, 0x2A8FF4, menu_state::save_file(), 0x415870 /* "digital_throttle" */, self);
    call(f_00137750, 0x2A9008, menu_state::save_file(), 0x415888 /* "force_feedback" */, self + 8);
    call(f_00137940, 0x2A901C, menu_state::save_file(), 0x415898 /* "nonlinear_steering" */, self + 0x10);
    call(f_00137940, 0x2A9030, menu_state::save_file(), 0x4158B0 /* "steer_dead_spot" */, self + 0xC);
    call(f_00137940, 0x2A9044, menu_state::save_file(), 0x4158C0 /* "steer_dampening" */, self + 0x14);
    call(f_00137940, 0x2A9058, menu_state::save_file(), 0x4158D0 /* "throttle_overshoot" */, self + 0x1C);
    return tail(frame, f_00137940, menu_state::save_file(), 0x4158E8 /* "brake_overshoot" */, self + 0x18);
}
DECOMP_PORT(002A8FB0, kDiffNoResult)

// PadSettingsWrite
static void decomp_002A9080(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_001376A8, 0x2A90AC, menu_state::save_file(), 0x415860 /* "digital_braking" */, i32(self + 4));
    call(f_001376A8, 0x2A90C0, menu_state::save_file(), 0x415870 /* "digital_throttle" */, i32(self));
    call(f_001376A8, 0x2A90D4, menu_state::save_file(), 0x415888 /* "force_feedback" */, i32(self + 8));
    call(f_001378A8, 0x2A90E8, menu_state::save_file(), 0x415898 /* "nonlinear_steering" */, Num(f32(self + 0x10)));
    call(f_001378A8, 0x2A90FC, menu_state::save_file(), 0x4158B0 /* "steer_dead_spot" */, Num(f32(self + 0xC)));
    call(f_001378A8, 0x2A9110, menu_state::save_file(), 0x4158C0 /* "steer_dampening" */, Num(f32(self + 0x14)));
    call(f_001378A8, 0x2A9124, menu_state::save_file(), 0x4158D0 /* "throttle_overshoot" */, Num(f32(self + 0x1C)));
    return tail(frame, f_001378A8, menu_state::save_file(), 0x4158E8 /* "brake_overshoot" */, Num(f32(self + 0x18)));
}
DECOMP_PORT(002A9080, kDiffNoResult)

// MenuDoDrivingControls
static void decomp_002A9148(void) {
    Frame frame(0x7B0);
    const int32_t self = arg(0);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    i32(frame.sp + 0x6A0) = self;
    call(f_00273D80, 0x2A91A4, frame.sp, 0x4158F8 /* "Digital" */, 0x415900 /* "Soft" */, 0x415908 /* "Hard" */, 0, f, g, h);
    i32(frame.sp + 0x6A4) = frame.sp + 0x100;
    call(f_00273D80, 0x2A91D0, frame.sp + 0x100, 0x415910 /* "Digital Braking" */, 0x415920 /* "Analog Braking" */, 0);
    i32(frame.sp + 0x6A8) = frame.sp + 0x200;
    call(f_00273D80, 0x2A91F4, frame.sp + 0x200, 0x415930 /* "Digital Throttle" */, 0x415948 /* "Analog Throttle" */, 0);
    i32(frame.sp + 0x6AC) = frame.sp + 0x300;
    call(f_00273D80, 0x2A9214, frame.sp + 0x300, 0x415958 /* "Vibration Disabled" */, 0x415970 /* "Vibration Enabled" */, 0);
    i32(frame.sp + 0x6B0) = frame.sp + 0x400;
    i32(0x4A81AC) = frame.sp + 0x400;
    call(f_002A8FB0, 0x2A922C, frame.sp + 0x400);
    Num r85 = f32(frame.sp + 0x414);
    i32(frame.sp + 0x424) = i32(frame.sp + 0x400) == 0;
    i32(frame.sp + 0x428) = i32(frame.sp + 0x404) == 0;
    i32(frame.sp + 0x42C) = i32(frame.sp + 0x408) != 0;
    f32(frame.sp + 0x420) = (1.0f - f32(frame.sp + 0x410)) * 0.5f + 0.5f;
    if (0.01f < r85) f32(frame.sp + 0x420) = max(0.0f, 0.5f - r85 * 0.5f);
    i32(frame.sp + 0x6B4) = frame.sp + 0x430;
    int32_t v107 = i32(0x415990 /* "a bug" */);
    int32_t v108 = i8(0x415994);
    u64(frame.sp + 0x430) = u64(0x415988 /* "This is a bug" */);
    i32(frame.sp + 0x438) = v107;
    i8(frame.sp + 0x43C) = v108;
    i8(frame.sp + 0x43D) = i8(0x415995);
    call(f_003A5FD0, 0x2A92FC, frame.sp + 0x43E, 0, 0x72);
    i32(frame.sp + 0x4C4) = 0x416010;
    i32(frame.sp + 0x4E0) = 0;
    i32(frame.sp + 0x4DC) = 0;
    i32(frame.sp + 0x4D8) = 0;
    i32(frame.sp + 0x4D4) = 0;
    i32(frame.sp + 0x6B8) = frame.sp + 0x4B0;
    f32(frame.sp + 0x4E4) = 10000.0f;
    i32(frame.sp + 0x4C8) = i32(frame.sp + 0x6B4);
    i32(frame.sp + 0x4D0) = 1;
    i32(frame.sp + 0x4CC) = i32(frame.sp + 0x6B0);
    i32(frame.sp + 0x4C0) = 0;
    i32(frame.sp + 0x4E8) = call(f_00349078, 0x2A9358, 0x415828 /* "owheel.img" */);
    i32(frame.sp + 0x4EC) = 0;
    int32_t v134 = i32(0x415840 /* " Setup" */);
    int32_t v135 = i8(0x415844);
    u64(frame.sp + 0x430) = u64(0x415838 /* "X - Test Setup" */);
    i32(frame.sp + 0x438) = v134;
    i8(frame.sp + 0x43C) = v135;
    int32_t v137 = i8(0x415846);
    i8(frame.sp + 0x43D) = i8(0x415845);
    i8(frame.sp + 0x43E) = v137;
    i32(frame.sp + 0x4F0) = 0;
    i32(frame.sp + 0x4F4) = 0;
    i32(0x3D753C) = i32(frame.sp + 0x6B8);
    i32(frame.sp + 0x4F8) = 0;
    call(f_00273790, 0x2A93CC, frame.sp + 0x500, 8, 0x20);
    i32(frame.sp + 0x6F4) = frame.sp + 0x520;
    i32(frame.sp + 0x6D8) = frame.sp + 0x424;
    i32(frame.sp + 0x6DC) = frame.sp + 0x428;
    i32(frame.sp + 0x6E0) = frame.sp + 0x42C;
    i32(frame.sp + 0x6E8) = frame.sp + 0x5C0;
    i32(frame.sp + 0x6F0) = frame.sp + 0x5D4;
    i32(frame.sp + 0x6D4) = frame.sp + 0x420;
    i32(frame.sp + 0x6BC) = frame.sp + 0x5E8;
    i32(frame.sp + 0x6CC) = frame.sp + 0x40C;
    i32(frame.sp + 0x6C0) = frame.sp + 0x5FC;
    i32(frame.sp + 0x6C4) = frame.sp + 0x610;
    i32(frame.sp + 0x6C8) = frame.sp + 0x624;
    i32(frame.sp + 0x6D0) = frame.sp + 0x638;
    i32(frame.sp + 0x6E4) = frame.sp + 0x660;
    i32(frame.sp + 0x6EC) = frame.sp + 0x680;
    call(f_00273988, 0x2A9470, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A9480, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A9490, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A94A0, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A94B0, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A94C0, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A94D0, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    call(f_00273988, 0x2A94E0, frame.sp + 0x500, 0x4159C8 /* "ADVANCED AIDS" */, 0);
    int32_t v217 = i32(frame.sp + 0x6F4);
    i32(v217 + 8) = 0x2AA3B8;
    i32(v217 + 4) = 8;
    i32(v217 + 0xC) = 0;
    i32(v217 + 0x10) = 0;
    i32(frame.sp + 0x538) = 5;
    i32(frame.sp + 0x544) = 0;
    i32(frame.sp + 0x540) = 0;
    i32(frame.sp + 0x53C) = i32(frame.sp + 0x6B8);
    i32(frame.sp + 0x558) = 0;
    i32(frame.sp + 0x554) = i32(frame.sp + 0x6A8);
    i32(frame.sp + 0x54C) = 7;
    i32(frame.sp + 0x550) = i32(frame.sp + 0x6D8);
    i32(frame.sp + 0x56C) = 0;
    i32(frame.sp + 0x568) = i32(frame.sp + 0x6A4);
    i32(frame.sp + 0x560) = 7;
    i32(frame.sp + 0x574) = 7;
    i32(frame.sp + 0x564) = i32(frame.sp + 0x6DC);
    i32(frame.sp + 0x580) = 0;
    i32(frame.sp + 0x57C) = i32(frame.sp + 0x6AC);
    i32(frame.sp + 0x588) = 0xA;
    i32(frame.sp + 0x578) = i32(frame.sp + 0x6E0);
    i32(frame.sp + 0x594) = 0;
    i32(frame.sp + 0x5AC) = 0x415A20 /* "testing_prompt" */;
    i32(frame.sp + 0x58C) = frame.sp + 0x500;
    i32(frame.sp + 0x5C0) = 0x415A30 /* "instr" */;
    i32(frame.sp + 0x590) = 0;
    i32(frame.sp + 0x534) = 0x4159D8 /* "wheel" */;
    i32(frame.sp + 0x548) = 0x4159E0 /* "throttle_mode" */;
    i32(frame.sp + 0x55C) = 0x4159F0 /* "brake_mode" */;
    i32(frame.sp + 0x570) = 0x415A00 /* "rumble" */;
    i32(frame.sp + 0x584) = 0x415A08 /* "circle_list" */;
    i32(frame.sp + 0x598) = 0x415A18 /* "player" */;
    i32(frame.sp + 0x5A0) = 0x4A8198;
    i32(frame.sp + 0x520) = 0x415730;
    int32_t v269 = i32(frame.sp + 0x6EC);
    i32(frame.sp + 0x59C) = 3;
    i32(frame.sp + 0x5A4) = 0x12;
    i32(frame.sp + 0x5A8) = 0;
    i32(frame.sp + 0x5B8) = 0x80;
    i32(frame.sp + 0x5B0) = 3;
    i32(frame.sp + 0x5BC) = 0;
    int32_t v277 = i32(frame.sp + 0x6E8);
    i32(v277 + 0xC) = 4;
    i32(v277 + 0x10) = 0;
    i32(v277 + 4) = 3;
    i32(frame.sp + 0x5B4) = i32(frame.sp + 0x6B4);
    i32(i32(frame.sp + 0x6F0) + 0x10) = 0x3F800000;
    i32(i32(frame.sp + 0x6E8) + 8) = 0x415998 /* "(Press the X button)" */;
    int32_t v283 = i32(frame.sp + 0x6F0);
    i32(v283 + 4) = 9;
    i32(v283 + 0xC) = 0;
    int32_t v284 = i32(frame.sp + 0x6BC);
    i32(v284 + 0x10) = 0x3F800000;
    i32(v284 + 4) = 9;
    i32(v284 + 0xC) = 0;
    i32(v283 + 8) = i32(frame.sp + 0x6D4);
    int32_t v286 = i32(frame.sp + 0x6C0);
    i32(v286 + 0x10) = 0x1B;
    i32(v286 + 4) = 6;
    i32(v286 + 0xC) = -1;
    i32(v284 + 8) = i32(frame.sp + 0x6CC);
    i32(v286 + 8) = 0x2AAC58;
    int32_t v293 = i32(frame.sp + 0x6C4);
    i32(v293 + 0x10) = 0;
    i32(v293 + 4) = 0;
    i32(v293 + 0xC) = 0;
    i32(frame.sp + 0x5D4) = 0x415A38 /* "steer_sens" */;
    i32(frame.sp + 0x5E8) = 0x415A48 /* "steer_deadspot" */;
    i32(frame.sp + 0x610) = 0x415A58 /* "default" */;
    i32(v293 + 8) = 0x2AAD48;
    i32(frame.sp + 0x5FC) = 0x415730;
    int32_t v294 = i32(frame.sp + 0x6C8);
    i32(v294 + 4) = 8;
    i32(frame.sp + 0x624) = 0x415730;
    i32(v294 + 8) = 0x29FB78;
    i32(v294 + 0x10) = 0;
    i32(v294 + 0xC) = 2;
    int32_t v295 = i32(frame.sp + 0x6D0);
    i32(v295 + 4) = 8;
    i32(frame.sp + 0x638) = 0x415730;
    i32(v295 + 8) = 0x2AAAD0;
    i32(v295 + 0xC) = 1;
    i32(v295 + 0x10) = 0;
    uint64_t v298 = u64(0x4A8168);
    int32_t v299 = i32(0x4A8170);
    u64(frame.sp + 0x64C) = u64(0x4A8160);
    u64(frame.sp + 0x654) = v298;
    i32(frame.sp + 0x65C) = v299;
    call(f_003A5FD0, 0x2A9780, v269, 0, 0x14);
    i32(frame.sp + 0x684) = i32(frame.sp + 0x6F4);
    i32(frame.sp + 0x680) = i32(frame.sp + 0x6A0);
    i32(frame.sp + 0x688) = 0x2AAC10;
    u64(frame.sp + 0x660) = u64(frame.sp + 0x680);
    u64(frame.sp + 0x668) = u64(frame.sp + 0x688);
    i32(frame.sp + 0x670) = i32(frame.sp + 0x690);
    call(f_00270C10, 0x2A97D8, i32(frame.sp + 0x6E4), -999, -999, 1);
    Num r318 = f32(frame.sp + 0x420);
    Num r322 = 1.0f - r318;
    i32(frame.sp + 0x404) = i32(frame.sp + 0x428) == 0;
    i32(frame.sp + 0x400) = i32(frame.sp + 0x424) == 0;
    f32(frame.sp + 0x410) = max(r322 + r322, 0.0f);
    f32(frame.sp + 0x414) = max(0.0f, min(1.0f - (r318 + r318), 1.0f));
    i32(frame.sp + 0x408) = i32(frame.sp + 0x42C) == 1;
    call(f_002A9080, 0x2A9830, i32(frame.sp + 0x6B0));
    i32(0x4A81AC) = 0;
    i32(0x3D753C) = 0;
    call(f_00273890, 0x2A984C, frame.sp + 0x500, 2);
    return ret(call(f_002AB4E8, 0x2A9858, i32(frame.sp + 0x6B8), 2));
}
DECOMP_PORT(002A9148, kDiffNoResult)

// MenuDoDrivingControlsOptions
static void decomp_002A9890(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    int32_t v8 = call(f_0033C2C8, 0x2A98AC);
    call(f_00335288, 0x2A98B4, v8);
    call(f_002AAA58, 0x2A98BC);
    call(f_0013D2B8, 0x2A98C4, 1);
    int32_t v22 = call(f_00335278, 0x2A98CC);
    call(f_0013D448, 0x2A98D8, v22, 0);
    call(f_002AA408, 0x2A98E0, b);
    menu_state::controls_page_kind() = 1;
    call(f_002A9148, 0x2A98F4, 0x415A60 /* "opdrive2.lyt" */);
    menu_state::controls_page_kind() = 2;
    call(f_002AA490, 0x2A9900);
    call(f_002AA9C0, 0x2A9908);
    call(f_00335288, 0x2A9910, -1);
    return tail(frame, f_002AA9D8);
}
DECOMP_PORT(002A9890, kDiffNoResult)

// MenuDoDrivingControlsRace
static void decomp_002A9928(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335288, 0x2A9940, self);
    call(f_002AAA58, 0x2A9948);
    call(f_0013D2B8, 0x2A9950, 1);
    call(f_0013D448, 0x2A995C, self, 0);
    int32_t v24 = call(f_00183C28, 0x2A9964, 0);
    call(f_002AA408, 0x2A996C, v24);
    menu_state::controls_page_kind() = 0;
    call(f_002A9148, 0x2A997C, 0x415A70 /* "controller2.lyt" */);
    menu_state::controls_page_kind() = 2;
    call(f_002AA490, 0x2A9988);
    call(f_002AA9C0, 0x2A9990);
    call(f_00335288, 0x2A9998, -1);
    return tail(frame, f_002AA9D8);
}
DECOMP_PORT(002A9928, kDiffNoResult)

// MenuDoControlUnits
static void decomp_002A99B0(void) {
    Frame frame(0x6A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v348;
    i32(frame.sp + 0x54C) = b;
    call(f_00335288, 0x2A99E8, self);
    i32(frame.sp + 0x550) = frame.sp + 0x20;
    int32_t v24 = u8(0x415B74);
    int32_t v25 = i32(0x415B70 /* "ing:" */);
    u64(frame.sp) = u64(0x415B68 /* "Configuring:" */);
    i32(frame.sp + 8) = v25;
    i8(frame.sp + 0xC) = v24;
    int32_t v27 = call(f_00333C18, 0x2A9A20, self);
    call(f_003A7068, 0x2A9A30, i32(frame.sp + 0x550), 0x415B78, v27);
    i32(frame.sp + 0x554) = frame.sp + 0x40;
    int32_t v40 = call(f_00333C18, 0x2A9A48, self);
    call(f_003A7068, 0x2A9A58, i32(frame.sp + 0x554), 0x415B80 /* "Configuring %s:" */, v40);
    call(f_002AAA58, 0x2A9A60);
    call(f_0013D2B8, 0x2A9A68, 1);
    call(f_0013D448, 0x2A9A74, self, 0);
    call(f_00184098, 0x2A9A7C);
    int32_t v65 = call(f_00183C28, 0x2A9A84, 0);
    call(f_002AA408, 0x2A9A8C, v65);
    i32(frame.sp + 0x558) = frame.sp + 0x1E0;
    call(f_002A8FB0, 0x2A9A98, frame.sp + 0x1E0);
    Num r84 = f32(frame.sp + 0x1F4);
    i32(frame.sp + 0x204) = i32(frame.sp + 0x1E0) == 0;
    i32(frame.sp + 0x208) = i32(frame.sp + 0x1E4) == 0;
    i32(frame.sp + 0x20C) = i32(frame.sp + 0x1E8) != 0;
    f32(frame.sp + 0x200) = (1.0f - f32(frame.sp + 0x1F0)) * 0.5f + 0.5f;
    if (0.01f < r84) f32(frame.sp + 0x200) = max(0.0f, 0.5f - r84 * 0.5f);
    i32(frame.sp + 0x580) = frame.sp + 0x1C0;
    i32(frame.sp + 0x584) = frame.sp + 0x1A0;
    i32(frame.sp + 0x224) = 0x416070;
    i32(frame.sp + 0x55C) = frame.sp + 0x80;
    i32(frame.sp + 0x560) = frame.sp + 0xA0;
    i32(frame.sp + 0x564) = frame.sp + 0xC0;
    i32(frame.sp + 0x568) = frame.sp + 0xE0;
    i32(frame.sp + 0x56C) = frame.sp + 0x100;
    i32(frame.sp + 0x570) = frame.sp + 0x120;
    i32(frame.sp + 0x574) = frame.sp + 0x140;
    i32(frame.sp + 0x578) = frame.sp + 0x160;
    i32(frame.sp + 0x57C) = frame.sp + 0x180;
    i32(frame.sp + 0x250) = frame.sp + 0x1C0;
    i32(frame.sp + 0x254) = frame.sp + 0x1A0;
    i32(frame.sp + 0x228) = 0x3D7538;
    i32(frame.sp + 0x22C) = frame.sp + 0x80;
    i32(frame.sp + 0x230) = frame.sp + 0xA0;
    i32(frame.sp + 0x234) = frame.sp + 0xC0;
    i32(frame.sp + 0x238) = frame.sp + 0xE0;
    i32(frame.sp + 0x23C) = frame.sp + 0x100;
    i32(frame.sp + 0x240) = frame.sp + 0x120;
    i32(frame.sp + 0x244) = frame.sp + 0x140;
    i32(frame.sp + 0x248) = frame.sp + 0x160;
    i32(frame.sp + 0x24C) = frame.sp + 0x180;
    i32(frame.sp + 0x220) = 0;
    call(f_002AB540, 0x2A9BC4, frame.sp + 0x210);
    i32(frame.sp + 0x588) = frame.sp + 0x280;
    int32_t v124 = i32(0x3D7538);
    i32(frame.sp + 0x594) = frame.sp + 0x3C0;
    i32(frame.sp + 0x5A0) = frame.sp + 0x2C0;
    i32(frame.sp + 0x5B0) = frame.sp + 0x2E0;
    i32(frame.sp + 0x5B8) = frame.sp + 0x2F0;
    i32(frame.sp + 0x5C0) = frame.sp + 0x300;
    i32(frame.sp + 0x598) = frame.sp + 0x3D4;
    i32(frame.sp + 0x5A4) = frame.sp + 0x3E8;
    i32(frame.sp + 0x5CC) = frame.sp + 0x44C;
    i32(frame.sp + 0x5AC) = frame.sp + 0x3FC;
    i32(frame.sp + 0x5B4) = frame.sp + 0x410;
    i32(frame.sp + 0x5BC) = frame.sp + 0x424;
    i32(frame.sp + 0x5C4) = frame.sp + 0x438;
    i32(frame.sp + 0x5D0) = frame.sp + 0x460;
    i32(frame.sp + 0x5D4) = frame.sp + 0x474;
    i32(frame.sp + 0x590) = frame.sp + 0x4D8;
    i32(frame.sp + 0x5C8) = frame.sp + 0x320;
    i32(frame.sp + 0x5D8) = frame.sp + 0x488;
    i32(frame.sp + 0x5DC) = frame.sp + 0x49C;
    i32(frame.sp + 0x59C) = frame.sp + 0x500;
    i32(frame.sp + 0x5A8) = frame.sp + 0x520;
    i32(frame.sp + 0x5E0) = frame.sp + 0x4B0;
    i32(frame.sp + 0x58C) = frame.sp + 0x4C4;
    int32_t v156 = i32(0x415B98);
    u64(frame.sp + 0x260) = u64(0x415B90);
    i32(frame.sp + 0x268) = v156;
    int32_t v160 = i32(0x415BC0);
    u64(frame.sp + 0x270) = u64(0x415BB8);
    i32(frame.sp + 0x278) = v160;
    int32_t v162 = i32(frame.sp + 0x588);
    i32(frame.sp + 0x284) = 0;
    i32(v162 + 0x10) = 3;
    i32(v162 + 8) = frame.sp + 0x260;
    int32_t v169 = i32(frame.sp + 0x20C);
    i32(v162 + 0xC) = frame.sp + 0x270;
    i32(v162 + 0x14) = 0x3D7538;
    i32(frame.sp + 0x280) = 0x4160D0;
    if (i32(frame.sp + 0x260) == v124) i32(frame.sp + 0x284) = 0;
    if (i32(frame.sp + 0x264) == v124) i32(frame.sp + 0x284) = 1;
    if (i32(frame.sp + 0x268) == v124) i32(frame.sp + 0x284) = 2;
    i32(frame.sp + 0x540) = v169;
    u64(frame.sp + 0x2A0) = u64(0x415BC8);
    u64(frame.sp + 0x2B0) = u64(0x415BF0);
    i32(frame.sp + 0x2C4) = 0;
    int32_t v186 = i32(frame.sp + 0x5A0);
    i32(v186 + 0x10) = 2;
    i32(frame.sp + 0x2C0) = 0x4160D0;
    i32(v186 + 8) = frame.sp + 0x2A0;
    i32(v186 + 0xC) = frame.sp + 0x2B0;
    i32(frame.sp + 0x2D4) = frame.sp + 0x540;
    if (i32(frame.sp + 0x2A0) == i32(frame.sp + 0x540)) i32(frame.sp + 0x2C4) = 0;
    if (i32(frame.sp + 0x2A4) == i32(frame.sp + 0x540)) i32(frame.sp + 0x2C4) = 1;
    i32(frame.sp + 0x544) = 0;
    i32(frame.sp + 0x5F0) = frame.sp + 0x384;
    call(f_00137750, 0x2A9DEC, 5, 0x415BF8 /* "units" */, frame.sp + 0x544);
    int32_t v199 = i32(frame.sp + 0x5F0);
    if (i32(frame.sp + 0x544) == 0) {
        i32(frame.sp + 0x548) = 0;
    } else {
        i32(frame.sp + 0x548) = 1;
    }
    u64(frame.sp + 0x2E0) = u64(0x415C00);
    u64(frame.sp + 0x2F0) = u64(0x415C18);
    i32(frame.sp + 0x304) = 0;
    int32_t v210 = i32(frame.sp + 0x5C0);
    i32(v210 + 0x10) = 2;
    i32(frame.sp + 0x300) = 0x4160D0;
    i32(v210 + 8) = i32(frame.sp + 0x5B0);
    i32(v210 + 0xC) = i32(frame.sp + 0x5B8);
    i32(frame.sp + 0x314) = frame.sp + 0x548;
    if (i32(frame.sp + 0x2E0) == i32(frame.sp + 0x548)) i32(frame.sp + 0x304) = 0;
    if (i32(frame.sp + 0x2E4) == i32(frame.sp + 0x548)) i32(frame.sp + 0x304) = 1;
    int32_t v218 = i32(frame.sp + 0x5C8);
    i32(v218 + 8) = 0x2AA3E8;
    i32(v218 + 4) = 8;
    i32(v218 + 0xC) = 0;
    i32(v218 + 0x10) = 0;
    i32(frame.sp + 0x340) = 0x12;
    i32(frame.sp + 0x338) = 3;
    i32(frame.sp + 0x344) = 0;
    i32(frame.sp + 0x34C) = 5;
    i32(frame.sp + 0x358) = 0;
    i32(frame.sp + 0x354) = 0;
    i32(frame.sp + 0x33C) = 0x4A8198;
    i32(frame.sp + 0x360) = 0x10;
    i32(frame.sp + 0x36C) = 0;
    i32(frame.sp + 0x350) = frame.sp + 0x210;
    i32(frame.sp + 0x364) = 0;
    i32(frame.sp + 0x368) = i32(frame.sp + 0x588);
    i32(frame.sp + 0x374) = 0x10;
    i32(frame.sp + 0x380) = 0;
    i32(frame.sp + 0x378) = 0;
    i32(frame.sp + 0x37C) = i32(frame.sp + 0x5A0);
    i32(v199 + 4) = 0x10;
    i32(frame.sp + 0x438) = 0x415C88 /* "button8" */;
    i32(v199 + 0x10) = 0;
    i32(v199 + 8) = 0;
    i32(v199 + 0xC) = i32(frame.sp + 0x5C0);
    i32(frame.sp + 0x334) = 0x415A18 /* "player" */;
    i32(frame.sp + 0x35C) = 0x415C20 /* "#c_lyt" */;
    i32(frame.sp + 0x370) = 0x415C28 /* "#vib" */;
    i32(frame.sp + 0x384) = 0x415C30 /* "#units" */;
    i32(frame.sp + 0x398) = 0x415C38 /* "button1_1" */;
    i32(frame.sp + 0x3A0) = i32(frame.sp + 0x55C);
    i32(frame.sp + 0x320) = 0x415730;
    i32(frame.sp + 0x348) = 0;
    i32(frame.sp + 0x39C) = 3;
    i32(frame.sp + 0x3A4) = 0x20;
    int32_t v280 = i32(frame.sp + 0x5A8);
    i32(frame.sp + 0x3A8) = 0;
    i32(frame.sp + 0x3B0) = 3;
    i32(frame.sp + 0x3B8) = 0x20;
    i32(frame.sp + 0x3BC) = 0;
    i32(i32(frame.sp + 0x594) + 0x10) = 0;
    i32(frame.sp + 0x3B4) = i32(frame.sp + 0x560);
    int32_t v283 = i32(frame.sp + 0x594);
    i32(v283 + 4) = 3;
    i32(v283 + 0xC) = 0x20;
    i32(i32(frame.sp + 0x598) + 0x10) = 0;
    i32(v283 + 8) = i32(frame.sp + 0x564);
    int32_t v286 = i32(frame.sp + 0x598);
    i32(v286 + 4) = 3;
    i32(v286 + 0xC) = 0x20;
    i32(i32(frame.sp + 0x5A4) + 0x10) = 0;
    i32(v286 + 8) = i32(frame.sp + 0x568);
    int32_t v289 = i32(frame.sp + 0x5A4);
    i32(v289 + 4) = 3;
    i32(v289 + 0xC) = 0x20;
    i32(i32(frame.sp + 0x5AC) + 0x10) = 0;
    i32(v289 + 8) = i32(frame.sp + 0x56C);
    int32_t v292 = i32(frame.sp + 0x5AC);
    i32(v292 + 4) = 3;
    i32(v292 + 0xC) = 0x20;
    i32(v292 + 8) = i32(frame.sp + 0x570);
    int32_t v294 = i32(frame.sp + 0x5B4);
    i32(v294 + 4) = 3;
    i32(v294 + 0xC) = 0x20;
    i32(v294 + 0x10) = 0;
    i32(frame.sp + 0x3D4) = 0x415C60 /* "button3" */;
    i32(frame.sp + 0x3E8) = 0x415C68 /* "button4" */;
    i32(frame.sp + 0x3FC) = 0x415C70 /* "button5" */;
    i32(frame.sp + 0x410) = 0x415C78 /* "button6" */;
    i32(frame.sp + 0x424) = 0x415C80 /* "button7" */;
    i32(frame.sp + 0x3AC) = 0x415C48 /* "button1_2" */;
    i32(frame.sp + 0x3C0) = 0x415C58 /* "button2" */;
    i32(v294 + 8) = i32(frame.sp + 0x574);
    int32_t v296 = i32(frame.sp + 0x5BC);
    i32(v296 + 4) = 3;
    i32(v296 + 8) = i32(frame.sp + 0x578);
    i32(v296 + 0xC) = 0x20;
    i32(v296 + 0x10) = 0;
    int32_t v299 = i32(frame.sp + 0x5C4);
    i32(v299 + 4) = 3;
    i32(v299 + 0xC) = 0x20;
    i32(v299 + 0x10) = 0;
    int32_t v300 = i32(frame.sp + 0x5CC);
    i32(v300 + 0x10) = 0;
    i32(v299 + 8) = i32(frame.sp + 0x57C);
    i32(v300 + 0xC) = 0x20;
    i32(v300 + 4) = 3;
    int32_t v302 = i32(frame.sp + 0x5D0);
    i32(v302 + 0x10) = 0;
    int32_t v303 = i32(frame.sp + 0x580);
    i32(v302 + 0xC) = 0x20;
    i32(v302 + 4) = 3;
    i32(v300 + 8) = v303;
    int32_t v304 = i32(frame.sp + 0x5D4);
    i32(v304 + 0xC) = 0x40;
    i32(v304 + 0x10) = 0;
    int32_t v305 = i32(frame.sp + 0x584);
    i32(v304 + 4) = 3;
    i32(v302 + 8) = v305;
    int32_t v307 = i32(frame.sp + 0x5D8);
    i32(v307 + 0x10) = 0;
    int32_t v308 = i32(frame.sp + 0x554);
    i32(v307 + 0xC) = 0x20;
    i32(v307 + 4) = 3;
    i32(v304 + 8) = v308;
    int32_t v310 = i32(frame.sp + 0x5DC);
    i32(v307 + 8) = frame.sp;
    i32(v310 + 0xC) = 0x20;
    i32(v310 + 4) = 3;
    i32(v310 + 0x10) = 0;
    i32(frame.sp + 0x44C) = 0x415C90 /* "button9" */;
    int32_t v313 = i32(frame.sp + 0x5E0);
    i32(frame.sp + 0x460) = 0x415C98 /* "button10" */;
    i32(frame.sp + 0x474) = 0x415CA8 /* "controller" */;
    i32(frame.sp + 0x488) = 0x415CB8 /* "line1" */;
    i32(frame.sp + 0x49C) = 0x415CC0 /* "line2" */;
    i32(v313 + 4) = 6;
    i32(v310 + 8) = i32(frame.sp + 0x550);
    i32(frame.sp + 0x4B0) = 0x415730;
    i32(v313 + 0x10) = 0x1B;
    i32(v313 + 0xC) = -1;
    i32(v313 + 8) = 0x2AAB70;
    int32_t v317 = i32(frame.sp + 0x58C);
    i32(v317 + 0xC) = 2;
    i32(v317 + 0x10) = 0;
    i32(v317 + 4) = 8;
    i32(v317 + 8) = 0x29FB78;
    int32_t v318 = i32(frame.sp + 0x590);
    i32(v318 + 4) = 8;
    i32(frame.sp + 0x4D8) = 0x415730;
    i32(v318 + 0xC) = 1;
    i32(v318 + 8) = 0x2AAAC8;
    i32(v318 + 0x10) = 0;
    i32(frame.sp + 0x4C4) = 0x415730;
    uint64_t v321 = u64(0x4A8168);
    int32_t v322 = i32(0x4A8170);
    u64(frame.sp + 0x4EC) = u64(0x4A8160);
    u64(frame.sp + 0x4F4) = v321;
    i32(frame.sp + 0x4FC) = v322;
    call(f_003A5FD0, 0x2AA220, v280, 0, 0x14);
    i32(frame.sp + 0x520) = i32(frame.sp + 0x54C);
    i32(frame.sp + 0x524) = i32(frame.sp + 0x5C8);
    u64(frame.sp + 0x500) = u64(frame.sp + 0x520);
    u64(frame.sp + 0x508) = u64(frame.sp + 0x528);
    i32(frame.sp + 0x510) = i32(frame.sp + 0x530);
    call(f_002A0AF0, 0x2AA260);
    call(f_00270C10, 0x2AA274, i32(frame.sp + 0x59C), -999, -999, 1);
    int32_t v343 = i32(frame.sp + 0x540);
    i32(frame.sp + 0x20C) = v343;
    if (v343 != 1) {
        v348 = 0x415D10 /* "without" */;
    } else {
        v348 = 0x415D08 /* "with" */;
    }
    call(f_00331E48, 0x2AA2A8, 0x415CC8 /* "mcontroller: Setting controller to layout type %d, %s vibrat" */, i32(0x3D7538), v348);
    int32_t v359 = i32(frame.sp + 0x548) == 1;
    i32(frame.sp + 0x544) = v359;
    call(f_001376A8, 0x2AA2CC, 5, 0x415BF8 /* "units" */, v359);
    Num r364 = f32(frame.sp + 0x200);
    Num r369 = 1.0f - r364;
    i32(frame.sp + 0x1E4) = i32(frame.sp + 0x208) == 0;
    f32(frame.sp + 0x1F0) = max(r369 + r369, 0.0f);
    f32(frame.sp + 0x1F4) = max(0.0f, min(1.0f - (r364 + r364), 1.0f));
    i32(frame.sp + 0x1E0) = i32(frame.sp + 0x204) == 0;
    i32(frame.sp + 0x1E8) = i32(frame.sp + 0x20C) == 1;
    call(f_002A9080, 0x2AA330, i32(frame.sp + 0x558));
    call(f_002AA490, 0x2AA338);
    call(f_002AA9C0, 0x2AA340);
    call(f_00183FB0, 0x2AA348);
    call(f_00335288, 0x2AA350, -1);
    call(f_002AA9D8, 0x2AA358);
    call(f_002AB8D0, 0x2AA364, i32(frame.sp + 0x5C0), 2);
    call(f_002AB8D0, 0x2AA370, i32(frame.sp + 0x5A0), 2);
    call(f_002AB8D0, 0x2AA37C, i32(frame.sp + 0x588), 2);
    return ret(call(f_002AB850, 0x2AA388, frame.sp + 0x210, 2));
}
DECOMP_PORT(002A99B0, kDiffNoResult)

// ControlsEveryFrame
static void decomp_002AA3B8(void) {
    Frame frame(0x10);
    if (menu_state::controls_page_kind() == 0) call(f_00271420, 0x2AA3D4, 0x1F);
    return tail(frame, f_00271490, 1);
}
DECOMP_PORT(002AA3B8, 0)

// ControlsHideWarning
static void decomp_002AA3E8(void) {
    if (menu_state::controls_page_kind() != 0) return ret(0x3D0000);
    return tail(f_00271420, 0x1F);
}
DECOMP_PORT(002AA3E8, 0)

// ControlsUseProfile
static void decomp_002AA408(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(0x4A8190) = self;
    int32_t v7 = i32(self);
    int32_t v11 = call_at(i32(v7 + 0x64), 0x2AA430, self, v7);
    menu_state::save_file() = v11;
    call(f_00137838, 0x2AA450, v11, 0x415D18 /* "controller_layout" */, 0x3D7538);
    int32_t v25 = call(f_00119428, 0x2AA45C, 0);
    return tail(frame, f_003A778C, 0x4A8198, v25);
}
DECOMP_PORT(002AA408, kDiffNoResult)

// ControlsSetAirlift
static void decomp_002AA478(void) {
    const int32_t self = arg(0);
    return tail(f_00137568, self, 0x415D30 /* "airlift" */, 0x415D38 /* "Button 10" */);
}
DECOMP_PORT(002AA478, kDiffNoResult)

// ControlsWriteLayout
static void decomp_002AA490(void) {
    Frame frame(0x70);
    int32_t v119;
    int32_t v7 = menu_state::save_file();
    call(f_001377C0, 0x2AA4D0, v7, 0x415D18 /* "controller_layout" */, i32(0x3D7538));
    call(f_00137568, 0x2AA4E8, v7, 0x415D58 /* "throttle2" */, 0x415D68 /* "JB Up" */);
    call(f_00137568, 0x2AA500, v7, 0x415D70 /* "braking2" */, 0x415D80 /* "JB Down" */);
    call(f_00137568, 0x2AA51C, v7, 0x415D88 /* "look_left" */, 0x415730);
    call(f_00137568, 0x2AA530, v7, 0x415D98 /* "look_right" */, 0x415730);
    call(f_00137568, 0x2AA548, v7, 0x415DA8 /* "steer_left" */, 0x415DB8 /* "Joy Left" */);
    call(f_00137568, 0x2AA560, v7, 0x415DC8 /* "steer_right" */, 0x415DD8 /* "Joy Right" */);
    call(f_00137568, 0x2AA578, v7, 0x415DE8 /* "steer2_left" */, 0x415DF8 /* "POV Left" */);
    call(f_00137568, 0x2AA590, v7, 0x415E08 /* "steer2_right" */, 0x415E18 /* "POV Right" */);
    call(f_00137568, 0x2AA5A8, v7, 0x415E28 /* "reverse" */, 0x415730);
    call(f_00137568, 0x2AA5C0, v7, 0x415E30 /* "alt_reverse" */, 0x415730);
    call(f_002AA478, 0x2AA5C8, v7);
    call(f_00137568, 0x2AA5E4, v7, 0x415E40 /* "help" */, 0x415E48 /* "Button 1" */);
    int32_t v112 = i32(0x3D7538);
    if (v112 == 1) {
        call(f_00137568, 0x2AA748, v7, 0x415E58 /* "throttle" */, 0x415E68 /* "Joy CX-" */);
        call(f_00137568, 0x2AA75C, v7, 0x415E70 /* "dig_throttle" */, 0x415E48 /* "Button 1" */);
        call(f_00137568, 0x2AA774, v7, 0x415E80 /* "braking" */, 0x415E88 /* "Joy CY-" */);
        call(f_00137568, 0x2AA78C, v7, 0x415E90 /* "dig_braking" */, 0x415EA0 /* "Button 2" */);
        call(f_00137568, 0x2AA7A4, v7, 0x415EF8 /* "e_brake" */, 0x415EB8 /* "Button 4" */);
        call(f_00137568, 0x2AA7B8, v7, 0x415E28 /* "reverse" */, 0x415EC8 /* "Button 3" */);
        call(f_00137568, 0x2AA7D0, v7, 0x415ED8 /* "mirror_control" */, 0x415D48 /* "Button 5" */);
        call(f_00137568, 0x2AA7E4, v7, 0x415E30 /* "alt_reverse" */, 0x415EE8 /* "Button 6" */);
        call(f_00137568, 0x2AA7FC, v7, 0x415EB0 /* "view" */, 0x415F00 /* "Button 8" */);
        call(f_00137568, 0x2AA810, v7, 0x415F10 /* "car_info" */, 0x415730);
        return tail(frame, f_00137568, v7, 0x415F20 /* "horn" */, 0x415F28 /* "Button 7" */);
    }
    if (v112 >= 2) {
        if (v112 == 2) {
            call(f_00137568, 0x2AA858, v7, 0x415E58 /* "throttle" */, 0x415730);
            call(f_00137568, 0x2AA86C, v7, 0x415E80 /* "braking" */, 0x415730);
            call(f_00137568, 0x2AA880, v7, 0x415ED8 /* "mirror_control" */, 0x415E48 /* "Button 1" */);
            call(f_00137568, 0x2AA894, v7, 0x415E28 /* "reverse" */, 0x415EA0 /* "Button 2" */);
            call(f_00137568, 0x2AA8AC, v7, 0x415EF8 /* "e_brake" */, 0x415EB8 /* "Button 4" */);
            call(f_00137568, 0x2AA8C0, v7, 0x415E30 /* "alt_reverse" */, 0x415EC8 /* "Button 3" */);
            call(f_00137568, 0x2AA8D8, v7, 0x415E90 /* "dig_braking" */, 0x415D48 /* "Button 5" */);
            call(f_00137568, 0x2AA8F0, v7, 0x415E70 /* "dig_throttle" */, 0x415EE8 /* "Button 6" */);
            call(f_00137568, 0x2AA908, v7, 0x415EB0 /* "view" */, 0x415F00 /* "Button 8" */);
            return tail(frame, f_00137568, v7, 0x415F20 /* "horn" */, 0x415F28 /* "Button 7" */);
        }
        v119 = i32(0x3D7538);
    } else {
        if (v112 == 0) {
            call(f_00137568, 0x2AA630, v7, 0x415E58 /* "throttle" */, 0x415E68 /* "Joy CX-" */);
            call(f_00137568, 0x2AA644, v7, 0x415E70 /* "dig_throttle" */, 0x415E48 /* "Button 1" */);
            call(f_00137568, 0x2AA65C, v7, 0x415E80 /* "braking" */, 0x415E88 /* "Joy CY-" */);
            call(f_00137568, 0x2AA674, v7, 0x415E90 /* "dig_braking" */, 0x415EA0 /* "Button 2" */);
            call(f_00137568, 0x2AA68C, v7, 0x415EB0 /* "view" */, 0x415EB8 /* "Button 4" */);
            call(f_00137568, 0x2AA6A0, v7, 0x415E28 /* "reverse" */, 0x415EC8 /* "Button 3" */);
            call(f_00137568, 0x2AA6B8, v7, 0x415ED8 /* "mirror_control" */, 0x415D48 /* "Button 5" */);
            call(f_00137568, 0x2AA6CC, v7, 0x415E30 /* "alt_reverse" */, 0x415EE8 /* "Button 6" */);
            call(f_00137568, 0x2AA6E4, v7, 0x415EF8 /* "e_brake" */, 0x415F00 /* "Button 8" */);
            call(f_00137568, 0x2AA6F8, v7, 0x415F10 /* "car_info" */, 0x415730);
            return tail(frame, f_00137568, v7, 0x415F20 /* "horn" */, 0x415F28 /* "Button 7" */);
        }
        v119 = i32(0x3D7538);
    }
    return tail(frame, f_00331DF0, 0x415808 /* "Invalid controller layout: %d" */, v119);
}
DECOMP_PORT(002AA490, kDiffNoResult)

// MenuControlsStaticInit
static void decomp_002AA970(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2AA984, 0x4A8178);
    i32(0x4A8164) = 0x7B;
    i32(0x4A8158) = 0x7F000000;
    i32(0x4A8160) = 0;
    i32(0x4A8170) = 0;
    i32(0x4A8168) = 0;
    i32(0x4A816C) = 0;
    return ret(0x4A8160);
}
DECOMP_PORT(002AA970, 0)

// ControlsForget
static void decomp_002AA9C0(void) {
    i32(0x4A8190) = 0;
    menu_state::save_file() = 0x13;
    return ret(0x4B0000);
}
DECOMP_PORT(002AA9C0, kDiffNoResult)

// PlayersPutPadsBack
static void decomp_002AA9D8(void) {
    Frame frame(0x40);
    int32_t i = 0;
    call(f_0013D2B8, 0x2AA9FC, i32(0x3D7530));
    if (i32(0x3D7530) > 0) {
        int32_t v14 = i * 4;
        for (;;) {
            int32_t v17 = i;
            ++i;
            call(f_0013D448, 0x2AAA28, i32(v14 + 0x4A8180), v17);
            v14 = i * 4;
            if (i >= i32(0x3D7530)) break;
        }
    }
    i32(0x3D7530) = -1;
    return ret(-1);
}
DECOMP_PORT(002AA9D8, kDiffNoResult)

// PlayersKeepPads
static void decomp_002AAA58(void) {
    Frame frame(0x40);
    int32_t i = 0;
    int32_t v8 = call(f_0013D460, 0x2AAA78);
    i32(0x3D7530) = v8;
    if (v8 > 0) {
        for (;;) {
            v8 = call(f_0013D3C8, 0x2AAA90, i);
            int32_t v15 = i * 4;
            ++i;
            int32_t v19 = i < i32(0x3D7530);
            i32(v15 + 0x4A8180) = v8;
            if (v19 == 0) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(002AAA58, kDiffNoResult)

// ControlsNothing1
static void decomp_002AAAC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AAAC8, 0)

// ControlsNothing2
static void decomp_002AAAD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AAAD0, 0)

// ControlsWriteAllProfiles
static void decomp_002AAAD8(void) {
    Frame frame(0x60);
    call(f_0013D3A0, 0x2AAAF4);
    menu_state::save_file() = 8;
    call(f_002AA490, 0x2AAB00);
    call(f_002A8FB0, 0x2AAB08, frame.sp);
    menu_state::save_file() = 9;
    call(f_002AA490, 0x2AAB14);
    call(f_002A8FB0, 0x2AAB1C, frame.sp);
    menu_state::save_file() = 0xA;
    call(f_002AA490, 0x2AAB28);
    call(f_002A8FB0, 0x2AAB30, frame.sp);
    menu_state::save_file() = 0xB;
    call(f_002AA490, 0x2AAB3C);
    call(f_002A8FB0, 0x2AAB44, frame.sp);
    menu_state::save_file() = 0xC;
    call(f_002AA490, 0x2AAB50);
    int32_t v47 = call(f_002A8FB0, 0x2AAB58, frame.sp);
    menu_state::save_file() = 0x13;
    return ret(v47);
}
DECOMP_PORT(002AAAD8, kDiffNoResult)

// ControlsFadeIn
static void decomp_002AAB70(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2AAB80);
    return ret(1);
}
DECOMP_PORT(002AAB70, 0)

// MenuDoUnitsInOptions
static void decomp_002AAB90(void) {
    Frame frame(0x20);
    menu_state::controls_page_kind() = 1;
    int32_t v6 = call(f_0033C2C8, 0x2AABAC);
    call(f_002A99B0, 0x2AABBC, v6, 0x415AD0 /* "opcontrl.lyt" */);
    menu_state::controls_page_kind() = 2;
    return ret(2);
}
DECOMP_PORT(002AAB90, 0)

// MenuDoUnitsInRace
static void decomp_002AABD8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    menu_state::controls_page_kind() = 0;
    call(f_002A99B0, 0x2AABF8, self, 0x415AB0 /* "controller.lyt" */);
    menu_state::controls_page_kind() = 2;
    return ret(2);
}
DECOMP_PORT(002AABD8, kDiffNoResult)

// UnitsEveryFrame
static void decomp_002AAC10(void) {
    Frame frame(0x10);
    if (call(f_00271878, 0x2AAC20) != 4) {
        call(f_00271420, 0x2AAC44, 3);
    } else {
        call(f_00271490, 0x2AAC34, 3);
    }
    return ret(0);
}
DECOMP_PORT(002AAC10, 0)
