// What a controller does to a car: dead spots, overshoot and speed of wheel and pedals.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012E870(void), f_00137750(void), f_00137940(void), f_0013D3C8(void), f_001766E8(void), f_00184218(void);
void f_001845D8(void), f_001846C0(void), f_001A8900(void), f_001A8C30(void), f_001A9758(void), f_001A9EA8(void), f_001AA038(void);
void f_001AA100(void), f_001AA1D0(void), f_001AA408(void), f_001BFA30(void), f_002DE250(void), f_00331DF0(void), f_00331E48(void);
void f_00335030(void), f_003352C8(void), f_003353E8(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_0017F5D0(void) {
    Frame frame(0x290);
    const Num x0 = arg_f(0);
    int32_t v4;
    Num r1036;
    Num r1037;
    Num r1044;
    int32_t v41;
    Num r1067;
    int32_t v47;
    int32_t v49;
    Num r1073;
    Num r1082;
    int32_t v61;
    Num r1085;
    Num r1086;
    int32_t v1087;
    Num r1104;
    int32_t v1117;
    int32_t v1128;
    int32_t v1133;
    int32_t v1134;
    int32_t v1135;
    int32_t v1141;
    Num r177;
    Num r179;
    Num r182;
    Num r186;
    Num r188;
    int32_t v190;
    int32_t v195;
    int32_t v200;
    int32_t v205;
    uint64_t v219;
    uint64_t v226;
    int32_t v561;
    int32_t i;
    int32_t v624;
    int32_t v640;
    int32_t v641;
    int32_t v642;
    int32_t v663;
    int32_t v664;
    int32_t v665;
    int32_t v674;
    int32_t v677;
    Num r692;
    Num r694;
    Num r697;
    Num r704;
    Num r705;
    Num r715;
    Num r717;
    Num r718;
    Num r722;
    Num r734;
    Num r742;
    Num r756;
    Num r757;
    Num r761;
    Num r764;
    Num r783;
    Num r790;
    Num r795;
    Num r796;
    Num r800;
    Num r803;
    Num r822;
    int32_t v829;
    Num r844;
    Num r848;
    Num r849;
    Num r858;
    Num r864;
    Num r865;
    Num r882;
    Num r886;
    Num r887;
    Num r896;
    Num r902;
    Num r903;
    int32_t v915;
    Num r930;
    Num r934;
    Num r935;
    Num r944;
    Num r946;
    int32_t v958;
    Num r961;
    int32_t v967;
    Num r972;
    Num r976;
    Num r977;
    Num r986;
    Num r988;
    int32_t v1000;
    Num r1003;
    v4 = i32(0x44AD70);
    if (v4 == 0) {
        call(f_00331DF0, 0x17F640, 0x3F9A00 /* "I don't expect PhysDriverUpdate (fg) to be used" */, x0);
        call(f_001A8900, 0x17F660, 1);
        v41 = 0;
        i32(frame.sp + 0x1A8) = frame.sp + 0x10;
        for (;;) {
            v47 = i32(v41 * 4 + 0x44AD60);
            if (v47 == 0) {
                i32(frame.sp + 0x138) = v41 + 1;
                v41 = i32(frame.sp + 0x138);
            } else {
                v49 = call(f_0013D3C8, 0x17F690, i32(v47 + 4));
                if (i32(v47 + 8) == v49) {
                    v641 = i32(v47 + 0x308);
                    i32(frame.sp + 0x138) = v41 + 1;
                    v642 = i32(v47 + 0x30C);
                    i32(frame.sp + 0x144) = v47 + 0x78;
                    i32(frame.sp + 0x148) = v47 + 0x88;
                    i32(frame.sp + 0x18C) = v47 + 0x188;
                    i32(frame.sp + 0x190) = v47 + 0x198;
                    i32(frame.sp + 0x14C) = v47 + 0x98;
                    i32(frame.sp + 0x158) = v47 + 0xA8;
                    i32(frame.sp + 0x164) = v47 + 0xE8;
                    i32(frame.sp + 0x168) = v47 + 0xF8;
                    i32(frame.sp + 0x140) = v47 + 0x278;
                    i32(frame.sp + 0x160) = v47 + 0xB8;
                    i32(frame.sp + 0x180) = v47 + 0x158;
                    i32(frame.sp + 0x178) = v47 + 0x138;
                    i32(frame.sp + 0x17C) = v47 + 0x148;
                    i32(frame.sp + 0x184) = v47 + 0x168;
                    i32(frame.sp + 0x188) = v47 + 0x178;
                    i32(frame.sp + 0x174) = v47 + 0x128;
                    i32(frame.sp + 0x194) = v47 + 0x1A8;
                    i32(frame.sp + 0x198) = v47 + 0x1B8;
                    i32(frame.sp + 0x19C) = v47 + 0x1C8;
                } else {
                    call(f_00331E48, 0x17F6AC, 0x3F99D0 /* "driver: controller changed for player %d" */, i32(v47 + 4));
                    i32(frame.sp + 0x124) = v47 + 0x2FC;
                    v61 = call(f_0013D3C8, 0x17F6BC, i32(v47 + 4));
                    f32(v47 + 0x34) = 1.0f;
                    i32(v47 + 0x2F8) = 0;
                    i32(v47 + 0x2FC) = 0;
                    i32(v47 + 8) = v61;
                    f32(v47 + 0x38) = 0.05f;
                    f32(v47 + 0x44) = 0.15f;
                    f32(v47 + 0x4C) = 0.9f;
                    f32(v47 + 0x3C) = 0.5f;
                    f32(v47 + 0x48) = 0.1f;
                    f32(v47 + 0x2C) = 0.05f;
                    f32(v47 + 0x40) = 0.9f;
                    f32(v47 + 0x30) = 0.1f;
                    call(f_00137940, 0x17F738, i32(v47 + 0x314), 0x3F95C0 /* "steer_dead_spot" */, v47 + 0x2C);
                    call(f_00137940, 0x17F74C, i32(v47 + 0x314), 0x3F95D0 /* "throttle_dead_spot" */, v47 + 0x38);
                    call(f_00137940, 0x17F760, i32(v47 + 0x314), 0x3F95E8 /* "brake_dead_spot" */, v47 + 0x44);
                    call(f_00137940, 0x17F774, i32(v47 + 0x314), 0x3F95F8 /* "steer_overshoot" */, v47 + 0x30);
                    call(f_00137940, 0x17F788, i32(v47 + 0x314), 0x3F9608 /* "throttle_overshoot" */, v47 + 0x3C);
                    call(f_00137940, 0x17F79C, i32(v47 + 0x314), 0x3F9620 /* "brake_overshoot" */, v47 + 0x48);
                    call(f_00137940, 0x17F7B0, i32(v47 + 0x314), 0x3F9630 /* "steer_speed" */, v47 + 0x34);
                    call(f_00137940, 0x17F7C4, i32(v47 + 0x314), 0x3F9640 /* "throttle_speed" */, v47 + 0x40);
                    call(f_00137940, 0x17F7D8, i32(v47 + 0x314), 0x3F9650 /* "brake_speed" */, v47 + 0x4C);
                    call(f_00137940, 0x17F7EC, i32(v47 + 0x314), 0x3F9660 /* "nonlinear_steering" */, v47 + 0x6C);
                    call(f_00137750, 0x17F800, i32(v47 + 0x314), 0x3F9678 /* "force_feedback" */, v47 + 0x68);
                    call(f_00137750, 0x17F814, i32(v47 + 0x314), 0x3F9688 /* "game_pad" */, v47 + 0x2F8);
                    call(f_00137750, 0x17F828, i32(v47 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x124));
                    call(f_00137940, 0x17F840, i32(v47 + 0x314), 0x3F96A8 /* "speed_sens_steering" */, 0x3CE4BC);
                    r177 = f32(v47 + 0x6C);
                    r179 = f32(0x3CE4BC);
                    r182 = f32(v47 + 0x34);
                    r186 = f32(v47 + 0x40);
                    r188 = f32(v47 + 0x4C);
                    v190 = i32(v47);
                    f32(v47 + 0x70) = max(0.0f, min(r177 - 1.0f, 1.0f));
                    f32(v47 + 0x6C) = max(0.0f, min(r177, 1.0f));
                    f32(0x3CE4BC) = max(0.0f, min(r179, 1.0f));
                    v195 = i32(v190 + 0x54);
                    f32(v47 + 0x34) = max(0.02f, r182);
                    f32(v47 + 0x40) = max(0.02f, r186);
                    f32(v47 + 0x4C) = max(0.02f, r188);
                    if (call_at(v195, 0x17F8A8, v47) != 0) i32(v47 + 0x6C) = 0;
                    v200 = i32(v47 + 0x68);
                    i32(frame.sp + 0x138) = v41 + 1;
                    v205 = i32(v47 + 8);
                    i32(frame.sp + 0x144) = v47 + 0x78;
                    i32(frame.sp + 0x148) = v47 + 0x88;
                    i32(frame.sp + 0x18C) = v47 + 0x188;
                    call(f_003352C8, 0x17F8EC, v200, v205);
                    i32(frame.sp + 0x190) = v47 + 0x198;
                    v219 = u64(0x3F9700);
                    u64(frame.sp) = u64(0x3F96F8);
                    u64(frame.sp + 8) = v219;
                    i32(frame.sp + 0x14C) = v47 + 0x98;
                    v226 = u64(0x3F9750);
                    u64(frame.sp + 0x10) = u64(0x3F9748);
                    u64(frame.sp + 0x18) = v226;
                    i32(frame.sp + 0x158) = v47 + 0xA8;
                    i32(frame.sp + 0x164) = v47 + 0xE8;
                    i32(frame.sp + 0x168) = v47 + 0xF8;
                    i32(frame.sp + 0x13C) = v47 + 0x268;
                    i32(frame.sp + 0x140) = v47 + 0x278;
                    i32(frame.sp + 0x160) = v47 + 0xB8;
                    i32(frame.sp + 0x16C) = v47 + 0x108;
                    i32(frame.sp + 0x170) = v47 + 0x118;
                    i32(frame.sp + 0x180) = v47 + 0x158;
                    i32(frame.sp + 0x178) = v47 + 0x138;
                    i32(frame.sp + 0x17C) = v47 + 0x148;
                    i32(frame.sp + 0x184) = v47 + 0x168;
                    i32(frame.sp + 0x188) = v47 + 0x178;
                    i32(frame.sp + 0x174) = v47 + 0x128;
                    i32(frame.sp + 0x194) = v47 + 0x1A8;
                    i32(frame.sp + 0x198) = v47 + 0x1B8;
                    i32(frame.sp + 0x19C) = v47 + 0x1C8;
                    i32(frame.sp + 0x15C) = v47 + 0x30C;
                    i32(frame.sp + 0x154) = v47 + 0x308;
                    i32(frame.sp + 0x150) = frame.sp + 0x120;
                    i32(frame.sp + 0x1A0) = v47 + 0x1D8;
                    i32(frame.sp + 0x1A4) = v47 + 0x1E8;
                    i32(frame.sp + 0x128) = v47 + 0x1F8;
                    i32(frame.sp + 0x12C) = v47 + 0x208;
                    i32(frame.sp + 0x130) = v47 + 0x218;
                    i32(frame.sp + 0x134) = v47 + 0x228;
                    call(f_001AA1D0, 0x17FA40, i32(frame.sp), i32(i32(frame.sp + 0x1A8)), i32(v47 + 0x314));
                    call(f_001AA408, 0x17FA54, v47 + 0x288, i32(frame.sp), i32(v47 + 0x314));
                    call(f_001AA1D0, 0x17FA68, i32(frame.sp + 4), i32(i32(frame.sp + 0x1A8) + 4), i32(v47 + 0x314));
                    call(f_001AA408, 0x17FA7C, v47 + 0x298, i32(frame.sp + 4), i32(v47 + 0x314));
                    call(f_001AA1D0, 0x17FA90, i32(frame.sp + 8), i32(i32(frame.sp + 0x1A8) + 8), i32(v47 + 0x314));
                    call(f_001AA408, 0x17FAA4, v47 + 0x2A8, i32(frame.sp + 8), i32(v47 + 0x314));
                    call(f_001AA1D0, 0x17FAB8, i32(frame.sp + 0xC), i32(i32(frame.sp + 0x1A8) + 0xC), i32(v47 + 0x314));
                    call(f_001AA408, 0x17FAC8, v47 + 0x2B8, i32(frame.sp + 0xC), i32(v47 + 0x314));
                    call(f_001AA408, 0x17FAE0, i32(frame.sp + 0x144), 0x3F9758 /* "steer_left" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FAF4, i32(frame.sp + 0x148), 0x3F9768 /* "steer_right" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB08, i32(frame.sp + 0x18C), 0x3F9778 /* "steer2_left" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB1C, i32(frame.sp + 0x190), 0x3F9788 /* "steer2_right" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB30, i32(frame.sp + 0x14C), 0x3F9798 /* "throttle" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB44, i32(frame.sp + 0x158), 0x3F97A8 /* "braking" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB58, v47 + 0xC8, 0x3F97B0 /* "dig_throttle" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB6C, v47 + 0xD8, 0x3F97C0 /* "dig_braking" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB80, i32(frame.sp + 0x164), 0x3F97D0 /* "throttle2" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FB94, i32(frame.sp + 0x168), 0x3F97E0 /* "braking2" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FBA8, v47 + 0x248, 0x3F97F0 /* "view" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FBBC, v47 + 0x258, 0x3F97F8 /* "race_info" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FBD0, i32(frame.sp + 0x13C), 0x3F9808 /* "car_info" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FBE4, i32(frame.sp + 0x140), 0x3F9818 /* "mirror_control" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FBF8, i32(frame.sp + 0x160), 0x3F9828 /* "e_brake" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC0C, i32(frame.sp + 0x16C), 0x3F9830 /* "reverse" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC20, i32(frame.sp + 0x170), 0x3F9838 /* "alt_reverse" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC34, i32(frame.sp + 0x180), 0x3F9848 /* "clutch" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC48, i32(frame.sp + 0x178), 0x3F9850 /* "upshift" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC5C, i32(frame.sp + 0x17C), 0x3F9858 /* "downshift" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC70, i32(frame.sp + 0x184), 0x3F9868 /* "help" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC84, i32(frame.sp + 0x188), 0x3F9870 /* "airlift" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FC98, i32(frame.sp + 0x174), 0x3F9878 /* "horn" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FCAC, i32(frame.sp + 0x194), 0x3F9880 /* "look_left" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FCC0, i32(frame.sp + 0x198), 0x3F9890 /* "look_right" */, i32(v47 + 0x314));
                    call(f_001AA408, 0x17FCD4, i32(frame.sp + 0x19C), 0x3F98A0 /* "look_back" */, i32(v47 + 0x314));
                    call(f_00137940, 0x17FCEC, i32(v47 + 0x314), 0x3F98B0 /* "ff_deadband_width" */, 0x3CE4C0);
                    call(f_00137940, 0x17FD04, i32(v47 + 0x314), 0x3F98C8 /* "ff_torque_gain" */, 0x3CE4C4);
                    call(f_00137940, 0x17FD1C, i32(v47 + 0x314), 0x3F98D8 /* "ff_inband_damping" */, 0x3CE4C8);
                    call(f_00137940, 0x17FD34, i32(v47 + 0x314), 0x3F98F0 /* "ff_outband_damping" */, 0x3CE4CC);
                    call(f_00137940, 0x17FD4C, i32(v47 + 0x314), 0x3F9908 /* "ff_inband_spring" */, 0x3CE4D0);
                    call(f_00137940, 0x17FD64, i32(v47 + 0x314), 0x3F9920 /* "ff_outband_spring" */, 0x3CE4D4);
                    i32(v47 + 0x2FC) = 0;
                    call(f_00137750, 0x17FD7C, i32(v47 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x124));
                    i32(v47 + 0x30C) = 0;
                    i32(v47 + 0x308) = 1;
                    call(f_00137750, 0x17FD9C, i32(v47 + 0x314), 0x3F9938 /* "digital_braking" */, i32(frame.sp + 0x15C));
                    call(f_00137750, 0x17FDB0, i32(v47 + 0x314), 0x3F9948 /* "digital_throttle" */, i32(frame.sp + 0x154));
                    v561 = i32(v47 + 0x314);
                    i32(frame.sp + 0x120) = 0;
                    call(f_00137750, 0x17FDC4, v561, 0x3F9960 /* "has_pedals" */, i32(frame.sp + 0x150));
                    if (i32(frame.sp + 0x120) != 0) {
                        call(f_00331E48, 0x17FDD8, 0x3F9960 /* "has_pedals" */);
                        i32(v47 + 0x30C) = 0;
                        i32(v47 + 0x308) = 0;
                    }
                    i = 0;
                    call(f_001A9EA8, 0x17FDF8, i32(frame.sp + 0x1A0), 0x3F9970 /* "Button 6" */);
                    call(f_001A9EA8, 0x17FE08, i32(frame.sp + 0x1A4), 0x3F9980 /* "Button 7" */);
                    call(f_001A9EA8, 0x17FE18, i32(frame.sp + 0x128), 0x3F9990 /* "Button 1" */);
                    call(f_001A9EA8, 0x17FE28, i32(frame.sp + 0x12C), 0x3F99A0 /* "Button 2" */);
                    call(f_001A9EA8, 0x17FE38, i32(frame.sp + 0x130), 0x3F9708 /* "POV Front" */);
                    call(f_001A9EA8, 0x17FE48, i32(frame.sp + 0x134), 0x3F9728 /* "POV Left" */);
                    call(f_001A9EA8, 0x17FE58, v47 + 0x238, 0x3F9738 /* "POV Right" */);
                    for (;;) {
                        call(f_003A7068, 0x17FE74, frame.sp + 0x20, 0x3F99B0 /* "free_g%d" */, i + 1);
                        v624 = i * 0x10;
                        ++i;
                        call(f_001AA408, 0x17FE90, v47 + v624 + 0x1D8, frame.sp + 0x20, i32(v47 + 0x314));
                        if (i >= 6) {
                            call(f_001AA408, 0x17FEB0, v47 + 0x238, 0x3F99C0 /* "free_reverse" */, i32(v47 + 0x314));
                            v640 = i32(v47 + 8);
                            v641 = i32(v47 + 0x308);
                            v642 = i32(v47 + 0x30C);
                            i32(v47 + 0x7C) = v640;
                            i32(v47 + 0x8C) = v640;
                            i32(v47 + 0x18C) = v640;
                            i32(v47 + 0x19C) = v640;
                            i32(v47 + 0x9C) = v640;
                            i32(v47 + 0xAC) = v640;
                            i32(v47 + 0xBC) = v640;
                            i32(v47 + 0xEC) = v640;
                            i32(v47 + 0xFC) = v640;
                            i32(v47 + 0xCC) = v640;
                            i32(v47 + 0xDC) = v640;
                            i32(v47 + 0x10C) = v640;
                            i32(v47 + 0x11C) = v640;
                            i32(v47 + 0x13C) = v640;
                            i32(v47 + 0x14C) = v640;
                            i32(v47 + 0x15C) = v640;
                            i32(v47 + 0x12C) = v640;
                            i32(v47 + 0x17C) = v640;
                            i32(v47 + 0x24C) = v640;
                            i32(v47 + 0x25C) = v640;
                            i32(v47 + 0x26C) = v640;
                            i32(v47 + 0x27C) = v640;
                            i32(v47 + 0x16C) = v640;
                            i32(v47 + 0x1AC) = v640;
                            i32(v47 + 0x1BC) = v640;
                            i32(v47 + 0x1CC) = v640;
                            i32(v47 + 0x2BC) = v640;
                            i32(v47 + 0x28C) = v640;
                            i32(v47 + 0x2AC) = v640;
                            i32(v47 + 0x29C) = v640;
                            break;
                        }
                    }
                }
                v663 = i32(v47 + 0x9C);
                v664 = v641;
                i32(v47 + 0x300) = 0;
                v665 = v642;
                i32(v47 + 0x304) = 0;
                if (call(f_00335030, 0x17FFF8, v663) == 4) {
                    v664 = 0;
                    i32(v47 + 0x304) = 1;
                    v665 = 0;
                }
                v674 = call(f_003353E8, 0x18001C, frame.sp + 0x60, v663);
                v677 = i32(frame.sp + 0x110);
                if (v674 != 0) {
                    if ((v677 & 2) != 0) {
                        v664 = 0;
                        i32(v47 + 0x304) = 1;
                        v665 = 0;
                    }
                    if ((v677 & 8) != 0) {
                        i32(v47 + 0x300) = 1;
                        i32(v47 + 0x304) = 1;
                    }
                }
                if (i32(v47 + 0x2F8) != 0) {
                    r692 = f32(v47 + 0x34);
                } else {
                    if (call(f_001AA038, 0x180064, i32(frame.sp + 0x144)) != 0) {
                        r692 = f32(v47 + 0x34);
                    } else {
                        if (call(f_001AA038, 0x180074, i32(frame.sp + 0x148)) == 0) {
                            r694 = f32(v47 + 0xC);
                            r697 = call_f(f_001A8C30, 0x180178, i32(frame.sp + 0x144));
                            r704 = call_f(f_001A8C30, 0x180184, i32(frame.sp + 0x148)) - r697;
                            if (i32(v47 + 0x304) != 0) {
                                f32(v47 + 0xC) = r704;
                                if (i32(v47 + 0x300) != 0) f32(v47 + 0xC) = r704 * 1.5f;
                            } else {
                                r705 = f32(v47 + 0x2C);
                                r715 = max(0.0f, min(abs(r704) * (r705 + 1.0f + f32(v47 + 0x30)) - r705, 1.0f));
                                if (!(0.0f <= r704)) r715 = -r715;
                                r717 = f32(v47 + 0x6C);
                                r718 = f32(v47 + 0x70);
                                r722 = r715 * (r717 * abs(r715) + 1.0f - r717);
                                f32(v47 + 0xC) = r722 * (r718 * abs(r722) + 1.0f - r718);
                            }
                            if (i32(0x44AD74) != 0) {
                                r734 = f32(v47 + 0xC);
                                f32(v47 + 0xC) = r734 + (r694 - r734) * 0.4f;
                            }
                            r742 = x0 * 4.0f;
                            f32(v47 + 0xC) = max(max(r694 - r742, -3.0f), min(f32(v47 + 0xC), min(r694 + r742, 3.0f)));
                            goto L18027C;
                        }
                        r692 = f32(v47 + 0x34);
                    }
                }
                r756 = r692 * 4.75f;
                r757 = f32(v47 + 0xC);
                r761 = r692 * 2.5f + r756;
                if (0.0f < r757) {
                    r764 = max(0.0f, r757 - r756 * x0);
                    f32(v47 + 0xC) = r764;
                    r757 = r764;
                }
                if (r757 < 0.0f) f32(v47 + 0xC) = min(0.0f, r757 + r756 * x0);
                if (call(f_001AA100, 0x1800EC, i32(frame.sp + 0x144)) != 0) f32(v47 + 0xC) = f32(v47 + 0xC) - r761 * x0;
                if (call(f_001AA100, 0x18010C, i32(frame.sp + 0x148)) == 0) {
                    r783 = f32(v47 + 0xC);
                } else {
                    f32(v47 + 0xC) = f32(v47 + 0xC) + r761 * x0;
                    r783 = f32(v47 + 0xC);
                }
                if (1.0f < r783) {
                    f32(v47 + 0xC) = 1.0f;
                    r783 = 1.0f;
                }
                if (!(r783 < -1.0f)) {
                    r790 = f32(v47 + 0x34);
                    goto L180280;
                }
                f32(v47 + 0xC) = -1.0f;
L18027C:
                r790 = f32(v47 + 0x34);
L180280:
                r795 = r790 * 4.75f;
                r796 = f32(v47 + 0x10);
                r800 = r790 * 2.5f + r795;
                if (0.0f < r796) {
                    r803 = max(0.0f, r796 - r795 * x0);
                    f32(v47 + 0x10) = r803;
                    r796 = r803;
                }
                if (r796 < 0.0f) f32(v47 + 0x10) = min(0.0f, r796 + r795 * x0);
                if (call(f_001AA100, 0x1802EC, i32(frame.sp + 0x18C)) != 0) f32(v47 + 0x10) = f32(v47 + 0x10) - r800 * x0;
                if (call(f_001AA100, 0x18030C, i32(frame.sp + 0x190)) == 0) {
                    r822 = f32(v47 + 0x10);
                } else {
                    f32(v47 + 0x10) = f32(v47 + 0x10) + r800 * x0;
                    r822 = f32(v47 + 0x10);
                }
                if (1.0f < r822) {
                    f32(v47 + 0x10) = 1.0f;
                    r822 = 1.0f;
                }
                if (r822 < -1.0f) f32(v47 + 0x10) = -1.0f;
                v829 = i32(frame.sp + 0x14C);
                if (call(f_001A9758, 0x180374, v829) != 0) {
                    if (v664 != 0) v829 = call(f_001A9758, 0x180394, v47 + 0xC8) != 0 ? v47 + 0xC8 : v829;
                } else {
                    v829 = v47 + 0xC8;
                }
                if (i32(v47 + 0x2F8) != 0) {
                    r844 = f32(v47 + 0x40);
                } else {
                    if (v664 != 0) {
                        r844 = f32(v47 + 0x40);
                    } else {
                        if (call(f_001AA038, 0x1803B4, v829) == 0) {
                            r848 = call_f(f_001A8C30, 0x18041C, v829);
                            r849 = f32(v47 + 0x38);
                            r858 = max(0.0f, min(abs(r848) * (r849 + 1.0f + f32(v47 + 0x3C)) - r849, 1.0f));
                            if (!(0.0f <= r848)) r858 = -r858;
                            f32(v47 + 0x20) = r858;
                            goto L180450;
                        }
                        r844 = f32(v47 + 0x40);
                    }
                }
                r864 = r844 * 6.0f;
                r865 = r844 * 9.0f;
                if (call(f_001AA100, 0x1803E0, v829) == 0) {
                    f32(v47 + 0x20) = max(0.0f, f32(v47 + 0x20) - r865 * x0);
                } else {
                    f32(v47 + 0x20) = min(1.0f, f32(v47 + 0x20) + r864 * x0);
                }
L180450:
                if (i32(v47 + 0x2F8) != 0) {
                    r882 = f32(v47 + 0x40);
                } else {
                    if (call(f_001AA038, 0x180464, i32(frame.sp + 0x164)) == 0) {
                        r886 = call_f(f_001A8C30, 0x1804CC, i32(frame.sp + 0x164));
                        r887 = f32(v47 + 0x38);
                        r896 = max(0.0f, min(abs(r886) * (r887 + 1.0f + f32(v47 + 0x3C)) - r887, 1.0f));
                        if (!(0.0f <= r886)) r896 = -r896;
                        f32(v47 + 0x24) = r896;
                        goto L180500;
                    }
                    r882 = f32(v47 + 0x40);
                }
                r902 = r882 * 6.0f;
                r903 = r882 * 9.0f;
                if (call(f_001AA100, 0x180490, i32(frame.sp + 0x164)) == 0) {
                    f32(v47 + 0x24) = max(0.0f, f32(v47 + 0x24) - r903 * x0);
                } else {
                    f32(v47 + 0x24) = min(1.0f, f32(v47 + 0x24) + r902 * x0);
                }
L180500:
                v915 = i32(frame.sp + 0x158);
                if (call(f_001A9758, 0x18050C, v915) != 0) {
                    if (v665 != 0) v915 = call(f_001A9758, 0x18052C, v47 + 0xD8) != 0 ? v47 + 0xD8 : v915;
                } else {
                    v915 = v47 + 0xD8;
                }
                if (i32(v47 + 0x2F8) != 0) {
                    r930 = f32(v47 + 0x14);
                } else {
                    if (v665 != 0) {
                        r930 = f32(v47 + 0x14);
                    } else {
                        if (call(f_001AA038, 0x18054C, v915) == 0) {
                            r934 = call_f(f_001A8C30, 0x1805E0, v915);
                            r935 = f32(v47 + 0x44);
                            r944 = max(0.0f, min(abs(r934) * (r935 + 1.0f + f32(v47 + 0x48)) - r935, 1.0f));
                            if (!(0.0f <= r934)) r944 = -r944;
                            f32(v47 + 0x14) = r944;
                            goto L180614;
                        }
                        r930 = f32(v47 + 0x14);
                    }
                }
                r946 = f32(v47 + 0x4C);
                if (0.0f < r930) f32(v47 + 0x14) = max(0.0f, r930 - r946 * 6.0f * x0);
                v958 = call(f_001AA100, 0x18059C, v915);
                r961 = f32(v47 + 0x14);
                if (v958 != 0) {
                    f32(v47 + 0x14) = r961 + r946 * 12.0f * x0;
                    r961 = f32(v47 + 0x14);
                }
                if (!(1.0f < r961)) {
                    v967 = i32(v47 + 0x2F8);
                    goto L180618;
                }
                f32(v47 + 0x14) = 1.0f;
L180614:
                v967 = i32(v47 + 0x2F8);
L180618:
                if (v967 != 0) {
                    r972 = f32(v47 + 0x18);
                } else {
                    if (call(f_001AA038, 0x180628, i32(frame.sp + 0x168)) == 0) {
                        r976 = call_f(f_001A8C30, 0x1806BC, i32(frame.sp + 0x168));
                        r977 = f32(v47 + 0x44);
                        r986 = max(0.0f, min(abs(r976) * (r977 + 1.0f + f32(v47 + 0x48)) - r977, 1.0f));
                        if (!(0.0f <= r976)) r986 = -r986;
                        f32(v47 + 0x18) = r986;
                        goto L1806F0;
                    }
                    r972 = f32(v47 + 0x18);
                }
                r988 = f32(v47 + 0x4C);
                if (0.0f < r972) f32(v47 + 0x18) = max(0.0f, r972 - r988 * 6.0f * x0);
                v1000 = call(f_001AA100, 0x180678, i32(frame.sp + 0x168));
                r1003 = f32(v47 + 0x18);
                if (v1000 != 0) {
                    f32(v47 + 0x18) = r1003 + r988 * 12.0f * x0;
                    r1003 = f32(v47 + 0x18);
                }
                if (1.0f < r1003) f32(v47 + 0x18) = 1.0f;
L1806F0:
                f32(v47 + 0x28) = call_f(f_001A8C30, 0x1806F8, i32(frame.sp + 0x160));
                if (i32(v47 + 0x2FC) == 0) {
                    if (call(f_001AA100, 0x180710, v47 + 0x108) == 0 && call(f_001AA100, 0x180720, v47 + 0x118) == 0) {
                        i32(v47 + 0x60) = 0;
                    } else {
                        i32(v47 + 0x60) = 1;
                    }
                }
                if (call(f_001AA038, 0x180738, i32(frame.sp + 0x180)) == 0) {
                    f32(v47 + 0x1C) = call_f(f_001A8C30, 0x1807D4, i32(frame.sp + 0x180));
                } else {
                    if (call(f_001AA100, 0x180748, i32(frame.sp + 0x180)) == 0) {
                        r1037 = f32(v47 + 0x1C);
                        if (0.0f < r1037) {
                            r1044 = max(0.0f, r1037 - x0 * 5.0f);
                            f32(v47 + 0x1C) = r1044;
                            r1037 = r1044;
                        }
                    } else {
                        r1036 = f32(v47 + 0x1C) + x0 * 10.0f;
                        r1037 = r1036;
                        f32(v47 + 0x1C) = r1036;
                    }
                    if (1.0f < r1037) f32(v47 + 0x1C) = 1.0f;
                }
                i32(v47 + 0x64) = call(f_001AA100, 0x1807E0, i32(frame.sp + 0x184));
                i32(v47 + 0x58) = call(f_001AA100, 0x1807EC, i32(frame.sp + 0x174));
                i32(v47 + 0x74) = call(f_001AA100, 0x1807F8, i32(frame.sp + 0x188));
                r1067 = call_f(f_001A8C30, 0x180804, i32(frame.sp + 0x194));
                r1073 = call_f(f_001A8C30, 0x180810, i32(frame.sp + 0x198)) - r1067;
                r1082 = max(0.0f, min(abs(r1073) * 1.47f - 0.4f, 1.0f));
                if (!(0.0f <= r1073)) r1082 = -r1082;
                r1085 = f32(v47 + 0x2E8);
                r1086 = x0 * 4.0f;
                v1087 = i32(frame.sp + 0x19C);
                f32(v47 + 0x2E8) = r1085 + max(-r1086, min(r1082 - r1085, r1086));
                i32(v47 + 0x2F0) = call(f_001AA100, 0x180870, v1087);
                if (call(f_001AA100, 0x18087C, i32(frame.sp + 0x140)) != 0) i32(v47 + 0x2F0) = 1;
                r1104 = call_f(f_001A8C30, 0x180890, i32(frame.sp + 0x17C));
                f32(v47 + 0x2EC) = r1104 - call_f(f_001A8C30, 0x18089C, i32(frame.sp + 0x178));
                if (i32(v47 + 0x2FC) != 0) {
                    v1133 = 0;
                    i32(v47 + 0x5C) = 0;
                    i32(v47 + 0x50) = 0;
                    if (i32(v47 + 0x54) <= 0) {
                        v1134 = v47 + 0x238;
                    } else {
                        v1134 = v47 + 0x238;
                        v1135 = v1133 * 0x10;
                        for (;;) {
                            v1141 = v1133 + 1;
                            if (call(f_001AA100, 0x18094C, v47 + v1135 + 0x1D8) != 0) i32(v47 + 0x50) = v1141;
                            v1133 = v1141;
                            v1135 = v1133 * 0x10;
                            if (v1133 >= i32(v47 + 0x54)) break;
                        }
                    }
                    if (call(f_001AA100, 0x180980, v1134) != 0) i32(v47 + 0x50) = -1;
                } else {
                    if (call(f_001AA100, 0x1808B4, i32(frame.sp + 0x178)) == 0) {
                        if (call(f_001AA100, 0x1808F4, i32(frame.sp + 0x17C)) == 0) {
                            i32(v47 + 0x5C) = 0;
                        } else {
                            if (i32(v47 + 0x5C) == 0) {
                                v1128 = i32(v47 + 0x50);
                                if (v1128 >= 0) i32(v47 + 0x50) = v1128 - 1;
                                i32(v47 + 0x5C) = 1;
                            }
                        }
                    } else {
                        if (i32(v47 + 0x5C) == 0) {
                            v1117 = i32(v47 + 0x50);
                            if (v1117 < i32(v47 + 0x54)) i32(v47 + 0x50) = v1117 + 1;
                            i32(v47 + 0x5C) = 1;
                        }
                    }
                }
                call(f_001845D8, 0x180994, v47);
                v41 = i32(frame.sp + 0x138);
            }
            v4 = v41 < 4;
            if (v4 == 0) break;
        }
    }
    return ret(v4);
}
DECOMP_PORT(0017F5D0, kDiffNoResult)

static void decomp_00180A00(void) {
    Frame frame(0x290);
    const Num x0 = arg_f(0);
    int32_t v4;
    Num r1039;
    Num r1040;
    Num r1047;
    int32_t v42;
    Num r1070;
    int32_t v50;
    int32_t v52;
    Num r1076;
    Num r1085;
    int32_t v64;
    Num r1088;
    Num r1089;
    int32_t v1090;
    Num r1107;
    int32_t v1120;
    int32_t v1131;
    int32_t v1136;
    int32_t v1137;
    int32_t v1138;
    int32_t v1144;
    int32_t v1159;
    int32_t v1160;
    int32_t v1163;
    int32_t v1166;
    int32_t v1169;
    Num r180;
    Num r182;
    Num r185;
    Num r189;
    Num r191;
    int32_t v193;
    int32_t v198;
    int32_t v203;
    int32_t v208;
    uint64_t v222;
    uint64_t v229;
    int32_t v564;
    int32_t i;
    int32_t v627;
    int32_t v643;
    int32_t v644;
    int32_t v645;
    int32_t v666;
    int32_t v667;
    int32_t v668;
    int32_t v677;
    int32_t v680;
    Num r695;
    Num r697;
    Num r700;
    Num r707;
    Num r708;
    Num r718;
    Num r720;
    Num r721;
    Num r725;
    Num r737;
    Num r745;
    Num r759;
    Num r760;
    Num r764;
    Num r767;
    Num r786;
    Num r793;
    Num r798;
    Num r799;
    Num r803;
    Num r806;
    Num r825;
    int32_t v832;
    Num r847;
    Num r851;
    Num r852;
    Num r861;
    Num r867;
    Num r868;
    Num r885;
    Num r889;
    Num r890;
    Num r899;
    Num r905;
    Num r906;
    int32_t v918;
    Num r933;
    Num r937;
    Num r938;
    Num r947;
    Num r949;
    int32_t v961;
    Num r964;
    int32_t v970;
    Num r975;
    Num r979;
    Num r980;
    Num r989;
    Num r991;
    int32_t v1003;
    Num r1006;
    v4 = i32(0x44AD70);
    if (v4 != 0) {
        v4 = 0x450000;
        if (call(f_001766E8, 0x180A60) == 0) {
            v4 = 0x450000;
            if (call(f_001BFA30, 0x180A70) == 0) {
                call(f_001A8900, 0x180A88, 1);
                i32(frame.sp + 0x190) = frame.sp + 0x10;
                v42 = 0;
                for (;;) {
                    v50 = i32(v42 * 4 + 0x44AD60);
                    if (v50 == 0) {
                        i32(frame.sp + 0x1A0) = v42 + 1;
                        v42 = i32(frame.sp + 0x1A0);
                    } else {
                        v52 = call(f_0013D3C8, 0x180AD8, i32(v50 + 4));
                        if (i32(v50 + 8) == v52) {
                            v644 = i32(v50 + 0x308);
                            i32(frame.sp + 0x1A0) = v42 + 1;
                            v645 = i32(v50 + 0x30C);
                            i32(frame.sp + 0x128) = v50 + 0x78;
                            i32(frame.sp + 0x12C) = v50 + 0x88;
                            i32(frame.sp + 0x170) = v50 + 0x188;
                            i32(frame.sp + 0x174) = v50 + 0x198;
                            i32(frame.sp + 0x130) = v50 + 0x98;
                            i32(frame.sp + 0x140) = v50 + 0xA8;
                            i32(frame.sp + 0x148) = v50 + 0xE8;
                            i32(frame.sp + 0x14C) = v50 + 0xF8;
                            i32(frame.sp + 0x1A8) = v50 + 0x278;
                            i32(frame.sp + 0x144) = v50 + 0xB8;
                            i32(frame.sp + 0x164) = v50 + 0x158;
                            i32(frame.sp + 0x15C) = v50 + 0x138;
                            i32(frame.sp + 0x160) = v50 + 0x148;
                            i32(frame.sp + 0x168) = v50 + 0x168;
                            i32(frame.sp + 0x16C) = v50 + 0x178;
                            i32(frame.sp + 0x158) = v50 + 0x128;
                            i32(frame.sp + 0x178) = v50 + 0x1A8;
                            i32(frame.sp + 0x17C) = v50 + 0x1B8;
                            i32(frame.sp + 0x180) = v50 + 0x1C8;
                        } else {
                            call(f_00331E48, 0x180AF4, 0x3F99D0 /* "driver: controller changed for player %d" */, i32(v50 + 4));
                            i32(frame.sp + 0x124) = v50 + 0x2FC;
                            v64 = call(f_0013D3C8, 0x180B04, i32(v50 + 4));
                            f32(v50 + 0x34) = 1.0f;
                            i32(v50 + 0x2F8) = 0;
                            i32(v50 + 0x2FC) = 0;
                            i32(v50 + 8) = v64;
                            f32(v50 + 0x38) = 0.05f;
                            f32(v50 + 0x44) = 0.15f;
                            f32(v50 + 0x4C) = 0.9f;
                            f32(v50 + 0x3C) = 0.5f;
                            f32(v50 + 0x48) = 0.1f;
                            f32(v50 + 0x2C) = 0.05f;
                            f32(v50 + 0x40) = 0.9f;
                            f32(v50 + 0x30) = 0.1f;
                            call(f_00137940, 0x180B80, i32(v50 + 0x314), 0x3F95C0 /* "steer_dead_spot" */, v50 + 0x2C);
                            call(f_00137940, 0x180B94, i32(v50 + 0x314), 0x3F95D0 /* "throttle_dead_spot" */, v50 + 0x38);
                            call(f_00137940, 0x180BA8, i32(v50 + 0x314), 0x3F95E8 /* "brake_dead_spot" */, v50 + 0x44);
                            call(f_00137940, 0x180BBC, i32(v50 + 0x314), 0x3F95F8 /* "steer_overshoot" */, v50 + 0x30);
                            call(f_00137940, 0x180BD0, i32(v50 + 0x314), 0x3F9608 /* "throttle_overshoot" */, v50 + 0x3C);
                            call(f_00137940, 0x180BE4, i32(v50 + 0x314), 0x3F9620 /* "brake_overshoot" */, v50 + 0x48);
                            call(f_00137940, 0x180BF8, i32(v50 + 0x314), 0x3F9630 /* "steer_speed" */, v50 + 0x34);
                            call(f_00137940, 0x180C0C, i32(v50 + 0x314), 0x3F9640 /* "throttle_speed" */, v50 + 0x40);
                            call(f_00137940, 0x180C20, i32(v50 + 0x314), 0x3F9650 /* "brake_speed" */, v50 + 0x4C);
                            call(f_00137940, 0x180C34, i32(v50 + 0x314), 0x3F9660 /* "nonlinear_steering" */, v50 + 0x6C);
                            call(f_00137750, 0x180C48, i32(v50 + 0x314), 0x3F9678 /* "force_feedback" */, v50 + 0x68);
                            call(f_00137750, 0x180C5C, i32(v50 + 0x314), 0x3F9688 /* "game_pad" */, v50 + 0x2F8);
                            call(f_00137750, 0x180C70, i32(v50 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x124));
                            call(f_00137940, 0x180C88, i32(v50 + 0x314), 0x3F96A8 /* "speed_sens_steering" */, 0x3CE4BC);
                            r180 = f32(v50 + 0x6C);
                            r182 = f32(0x3CE4BC);
                            r185 = f32(v50 + 0x34);
                            r189 = f32(v50 + 0x40);
                            r191 = f32(v50 + 0x4C);
                            v193 = i32(v50);
                            f32(v50 + 0x70) = max(0.0f, min(r180 - 1.0f, 1.0f));
                            f32(v50 + 0x6C) = max(0.0f, min(r180, 1.0f));
                            f32(0x3CE4BC) = max(0.0f, min(r182, 1.0f));
                            v198 = i32(v193 + 0x54);
                            f32(v50 + 0x34) = max(0.02f, r185);
                            f32(v50 + 0x40) = max(0.02f, r189);
                            f32(v50 + 0x4C) = max(0.02f, r191);
                            if (call_at(v198, 0x180CF0, v50) != 0) i32(v50 + 0x6C) = 0;
                            v203 = i32(v50 + 0x68);
                            i32(frame.sp + 0x1A0) = v42 + 1;
                            v208 = i32(v50 + 8);
                            i32(frame.sp + 0x128) = v50 + 0x78;
                            i32(frame.sp + 0x12C) = v50 + 0x88;
                            i32(frame.sp + 0x170) = v50 + 0x188;
                            call(f_003352C8, 0x180D34, v203, v208);
                            i32(frame.sp + 0x174) = v50 + 0x198;
                            v222 = u64(0x3F9700);
                            u64(frame.sp) = u64(0x3F96F8);
                            u64(frame.sp + 8) = v222;
                            i32(frame.sp + 0x130) = v50 + 0x98;
                            v229 = u64(0x3F9750);
                            u64(frame.sp + 0x10) = u64(0x3F9748);
                            u64(frame.sp + 0x18) = v229;
                            i32(frame.sp + 0x140) = v50 + 0xA8;
                            i32(frame.sp + 0x148) = v50 + 0xE8;
                            i32(frame.sp + 0x14C) = v50 + 0xF8;
                            i32(frame.sp + 0x1A4) = v50 + 0x268;
                            i32(frame.sp + 0x1A8) = v50 + 0x278;
                            i32(frame.sp + 0x144) = v50 + 0xB8;
                            i32(frame.sp + 0x150) = v50 + 0x108;
                            i32(frame.sp + 0x154) = v50 + 0x118;
                            i32(frame.sp + 0x164) = v50 + 0x158;
                            i32(frame.sp + 0x15C) = v50 + 0x138;
                            i32(frame.sp + 0x160) = v50 + 0x148;
                            i32(frame.sp + 0x168) = v50 + 0x168;
                            i32(frame.sp + 0x16C) = v50 + 0x178;
                            i32(frame.sp + 0x158) = v50 + 0x128;
                            i32(frame.sp + 0x178) = v50 + 0x1A8;
                            i32(frame.sp + 0x17C) = v50 + 0x1B8;
                            i32(frame.sp + 0x180) = v50 + 0x1C8;
                            i32(frame.sp + 0x13C) = v50 + 0x30C;
                            i32(frame.sp + 0x134) = v50 + 0x308;
                            i32(frame.sp + 0x138) = frame.sp + 0x120;
                            i32(frame.sp + 0x184) = v50 + 0x1D8;
                            i32(frame.sp + 0x188) = v50 + 0x1E8;
                            i32(frame.sp + 0x18C) = v50 + 0x1F8;
                            i32(frame.sp + 0x194) = v50 + 0x208;
                            i32(frame.sp + 0x198) = v50 + 0x218;
                            i32(frame.sp + 0x19C) = v50 + 0x228;
                            call(f_001AA1D0, 0x180E88, i32(frame.sp), i32(i32(frame.sp + 0x190)), i32(v50 + 0x314));
                            call(f_001AA408, 0x180E9C, v50 + 0x288, i32(frame.sp), i32(v50 + 0x314));
                            call(f_001AA1D0, 0x180EB0, i32(frame.sp + 4), i32(i32(frame.sp + 0x190) + 4), i32(v50 + 0x314));
                            call(f_001AA408, 0x180EC4, v50 + 0x298, i32(frame.sp + 4), i32(v50 + 0x314));
                            call(f_001AA1D0, 0x180ED8, i32(frame.sp + 8), i32(i32(frame.sp + 0x190) + 8), i32(v50 + 0x314));
                            call(f_001AA408, 0x180EEC, v50 + 0x2A8, i32(frame.sp + 8), i32(v50 + 0x314));
                            call(f_001AA1D0, 0x180F00, i32(frame.sp + 0xC), i32(i32(frame.sp + 0x190) + 0xC), i32(v50 + 0x314));
                            call(f_001AA408, 0x180F10, v50 + 0x2B8, i32(frame.sp + 0xC), i32(v50 + 0x314));
                            call(f_001AA408, 0x180F28, i32(frame.sp + 0x128), 0x3F9758 /* "steer_left" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180F3C, i32(frame.sp + 0x12C), 0x3F9768 /* "steer_right" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180F50, i32(frame.sp + 0x170), 0x3F9778 /* "steer2_left" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180F64, i32(frame.sp + 0x174), 0x3F9788 /* "steer2_right" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180F78, i32(frame.sp + 0x130), 0x3F9798 /* "throttle" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180F8C, i32(frame.sp + 0x140), 0x3F97A8 /* "braking" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180FA0, v50 + 0xC8, 0x3F97B0 /* "dig_throttle" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180FB4, v50 + 0xD8, 0x3F97C0 /* "dig_braking" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180FC8, i32(frame.sp + 0x148), 0x3F97D0 /* "throttle2" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180FDC, i32(frame.sp + 0x14C), 0x3F97E0 /* "braking2" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x180FF0, v50 + 0x248, 0x3F97F0 /* "view" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181004, v50 + 0x258, 0x3F97F8 /* "race_info" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181018, i32(frame.sp + 0x1A4), 0x3F9808 /* "car_info" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x18102C, i32(frame.sp + 0x1A8), 0x3F9818 /* "mirror_control" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181040, i32(frame.sp + 0x144), 0x3F9828 /* "e_brake" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181054, i32(frame.sp + 0x150), 0x3F9830 /* "reverse" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181068, i32(frame.sp + 0x154), 0x3F9838 /* "alt_reverse" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x18107C, i32(frame.sp + 0x164), 0x3F9848 /* "clutch" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181090, i32(frame.sp + 0x15C), 0x3F9850 /* "upshift" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x1810A4, i32(frame.sp + 0x160), 0x3F9858 /* "downshift" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x1810B8, i32(frame.sp + 0x168), 0x3F9868 /* "help" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x1810CC, i32(frame.sp + 0x16C), 0x3F9870 /* "airlift" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x1810E0, i32(frame.sp + 0x158), 0x3F9878 /* "horn" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x1810F4, i32(frame.sp + 0x178), 0x3F9880 /* "look_left" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x181108, i32(frame.sp + 0x17C), 0x3F9890 /* "look_right" */, i32(v50 + 0x314));
                            call(f_001AA408, 0x18111C, i32(frame.sp + 0x180), 0x3F98A0 /* "look_back" */, i32(v50 + 0x314));
                            call(f_00137940, 0x181134, i32(v50 + 0x314), 0x3F98B0 /* "ff_deadband_width" */, 0x3CE4C0);
                            call(f_00137940, 0x18114C, i32(v50 + 0x314), 0x3F98C8 /* "ff_torque_gain" */, 0x3CE4C4);
                            call(f_00137940, 0x181164, i32(v50 + 0x314), 0x3F98D8 /* "ff_inband_damping" */, 0x3CE4C8);
                            call(f_00137940, 0x18117C, i32(v50 + 0x314), 0x3F98F0 /* "ff_outband_damping" */, 0x3CE4CC);
                            call(f_00137940, 0x181194, i32(v50 + 0x314), 0x3F9908 /* "ff_inband_spring" */, 0x3CE4D0);
                            call(f_00137940, 0x1811AC, i32(v50 + 0x314), 0x3F9920 /* "ff_outband_spring" */, 0x3CE4D4);
                            i32(v50 + 0x2FC) = 0;
                            call(f_00137750, 0x1811C4, i32(v50 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x124));
                            i32(v50 + 0x30C) = 0;
                            i32(v50 + 0x308) = 1;
                            call(f_00137750, 0x1811E4, i32(v50 + 0x314), 0x3F9938 /* "digital_braking" */, i32(frame.sp + 0x13C));
                            call(f_00137750, 0x1811F8, i32(v50 + 0x314), 0x3F9948 /* "digital_throttle" */, i32(frame.sp + 0x134));
                            v564 = i32(v50 + 0x314);
                            i32(frame.sp + 0x120) = 0;
                            call(f_00137750, 0x18120C, v564, 0x3F9960 /* "has_pedals" */, i32(frame.sp + 0x138));
                            if (i32(frame.sp + 0x120) != 0) {
                                call(f_00331E48, 0x181220, 0x3F9960 /* "has_pedals" */);
                                i32(v50 + 0x30C) = 0;
                                i32(v50 + 0x308) = 0;
                            }
                            i = 0;
                            call(f_001A9EA8, 0x181240, i32(frame.sp + 0x184), 0x3F9970 /* "Button 6" */);
                            call(f_001A9EA8, 0x181250, i32(frame.sp + 0x188), 0x3F9980 /* "Button 7" */);
                            call(f_001A9EA8, 0x181260, i32(frame.sp + 0x18C), 0x3F9990 /* "Button 1" */);
                            call(f_001A9EA8, 0x181270, i32(frame.sp + 0x194), 0x3F99A0 /* "Button 2" */);
                            call(f_001A9EA8, 0x181280, i32(frame.sp + 0x198), 0x3F9708 /* "POV Front" */);
                            call(f_001A9EA8, 0x181290, i32(frame.sp + 0x19C), 0x3F9728 /* "POV Left" */);
                            call(f_001A9EA8, 0x1812A0, v50 + 0x238, 0x3F9738 /* "POV Right" */);
                            for (;;) {
                                call(f_003A7068, 0x1812BC, frame.sp + 0x20, 0x3F99B0 /* "free_g%d" */, i + 1);
                                v627 = i * 0x10;
                                ++i;
                                call(f_001AA408, 0x1812D8, v50 + v627 + 0x1D8, frame.sp + 0x20, i32(v50 + 0x314));
                                if (i >= 6) {
                                    call(f_001AA408, 0x1812F8, v50 + 0x238, 0x3F99C0 /* "free_reverse" */, i32(v50 + 0x314));
                                    v643 = i32(v50 + 8);
                                    v644 = i32(v50 + 0x308);
                                    v645 = i32(v50 + 0x30C);
                                    i32(v50 + 0x7C) = v643;
                                    i32(v50 + 0x8C) = v643;
                                    i32(v50 + 0x18C) = v643;
                                    i32(v50 + 0x19C) = v643;
                                    i32(v50 + 0x9C) = v643;
                                    i32(v50 + 0xAC) = v643;
                                    i32(v50 + 0xBC) = v643;
                                    i32(v50 + 0xEC) = v643;
                                    i32(v50 + 0xFC) = v643;
                                    i32(v50 + 0xCC) = v643;
                                    i32(v50 + 0xDC) = v643;
                                    i32(v50 + 0x10C) = v643;
                                    i32(v50 + 0x11C) = v643;
                                    i32(v50 + 0x13C) = v643;
                                    i32(v50 + 0x14C) = v643;
                                    i32(v50 + 0x15C) = v643;
                                    i32(v50 + 0x12C) = v643;
                                    i32(v50 + 0x17C) = v643;
                                    i32(v50 + 0x24C) = v643;
                                    i32(v50 + 0x25C) = v643;
                                    i32(v50 + 0x26C) = v643;
                                    i32(v50 + 0x27C) = v643;
                                    i32(v50 + 0x16C) = v643;
                                    i32(v50 + 0x1AC) = v643;
                                    i32(v50 + 0x1BC) = v643;
                                    i32(v50 + 0x1CC) = v643;
                                    i32(v50 + 0x2BC) = v643;
                                    i32(v50 + 0x28C) = v643;
                                    i32(v50 + 0x2AC) = v643;
                                    i32(v50 + 0x29C) = v643;
                                    break;
                                }
                            }
                        }
                        v666 = i32(v50 + 0x9C);
                        v667 = v644;
                        i32(v50 + 0x300) = 0;
                        v668 = v645;
                        i32(v50 + 0x304) = 0;
                        if (call(f_00335030, 0x181440, v666) == 4) {
                            v667 = 0;
                            i32(v50 + 0x304) = 1;
                            v668 = 0;
                        }
                        v677 = call(f_003353E8, 0x181464, frame.sp + 0x60, v666);
                        v680 = i32(frame.sp + 0x110);
                        if (v677 != 0) {
                            if ((v680 & 2) != 0) {
                                v667 = 0;
                                i32(v50 + 0x304) = 1;
                                v668 = 0;
                            }
                            if ((v680 & 8) != 0) {
                                i32(v50 + 0x300) = 1;
                                i32(v50 + 0x304) = 1;
                            }
                        }
                        if (i32(v50 + 0x2F8) != 0) {
                            r695 = f32(v50 + 0x34);
                        } else {
                            if (call(f_001AA038, 0x1814AC, i32(frame.sp + 0x128)) != 0) {
                                r695 = f32(v50 + 0x34);
                            } else {
                                if (call(f_001AA038, 0x1814BC, i32(frame.sp + 0x12C)) == 0) {
                                    r697 = f32(v50 + 0xC);
                                    r700 = call_f(f_001A8C30, 0x1815C0, i32(frame.sp + 0x128));
                                    r707 = call_f(f_001A8C30, 0x1815CC, i32(frame.sp + 0x12C)) - r700;
                                    if (i32(v50 + 0x304) != 0) {
                                        f32(v50 + 0xC) = r707;
                                        if (i32(v50 + 0x300) != 0) f32(v50 + 0xC) = r707 * 1.5f;
                                    } else {
                                        r708 = f32(v50 + 0x2C);
                                        r718 = max(0.0f, min(abs(r707) * (r708 + 1.0f + f32(v50 + 0x30)) - r708, 1.0f));
                                        if (!(0.0f <= r707)) r718 = -r718;
                                        r720 = f32(v50 + 0x6C);
                                        r721 = f32(v50 + 0x70);
                                        r725 = r718 * (r720 * abs(r718) + 1.0f - r720);
                                        f32(v50 + 0xC) = r725 * (r721 * abs(r725) + 1.0f - r721);
                                    }
                                    if (i32(0x44AD74) != 0) {
                                        r737 = f32(v50 + 0xC);
                                        f32(v50 + 0xC) = r737 + (r697 - r737) * 0.4f;
                                    }
                                    r745 = x0 * 4.0f;
                                    f32(v50 + 0xC) = max(max(r697 - r745, -3.0f), min(f32(v50 + 0xC), min(r697 + r745, 3.0f)));
                                    goto L1816C4;
                                }
                                r695 = f32(v50 + 0x34);
                            }
                        }
                        r759 = r695 * 4.75f;
                        r760 = f32(v50 + 0xC);
                        r764 = r695 * 2.5f + r759;
                        if (0.0f < r760) {
                            r767 = max(0.0f, r760 - r759 * x0);
                            f32(v50 + 0xC) = r767;
                            r760 = r767;
                        }
                        if (r760 < 0.0f) f32(v50 + 0xC) = min(0.0f, r760 + r759 * x0);
                        if (call(f_001AA100, 0x181534, i32(frame.sp + 0x128)) != 0) f32(v50 + 0xC) = f32(v50 + 0xC) - r764 * x0;
                        if (call(f_001AA100, 0x181554, i32(frame.sp + 0x12C)) == 0) {
                            r786 = f32(v50 + 0xC);
                        } else {
                            f32(v50 + 0xC) = f32(v50 + 0xC) + r764 * x0;
                            r786 = f32(v50 + 0xC);
                        }
                        if (1.0f < r786) {
                            f32(v50 + 0xC) = 1.0f;
                            r786 = 1.0f;
                        }
                        if (!(r786 < -1.0f)) {
                            r793 = f32(v50 + 0x34);
                            goto L1816C8;
                        }
                        f32(v50 + 0xC) = -1.0f;
L1816C4:
                        r793 = f32(v50 + 0x34);
L1816C8:
                        r798 = r793 * 4.75f;
                        r799 = f32(v50 + 0x10);
                        r803 = r793 * 2.5f + r798;
                        if (0.0f < r799) {
                            r806 = max(0.0f, r799 - r798 * x0);
                            f32(v50 + 0x10) = r806;
                            r799 = r806;
                        }
                        if (r799 < 0.0f) f32(v50 + 0x10) = min(0.0f, r799 + r798 * x0);
                        if (call(f_001AA100, 0x181734, i32(frame.sp + 0x170)) != 0) f32(v50 + 0x10) = f32(v50 + 0x10) - r803 * x0;
                        if (call(f_001AA100, 0x181754, i32(frame.sp + 0x174)) == 0) {
                            r825 = f32(v50 + 0x10);
                        } else {
                            f32(v50 + 0x10) = f32(v50 + 0x10) + r803 * x0;
                            r825 = f32(v50 + 0x10);
                        }
                        if (1.0f < r825) {
                            f32(v50 + 0x10) = 1.0f;
                            r825 = 1.0f;
                        }
                        if (r825 < -1.0f) f32(v50 + 0x10) = -1.0f;
                        v832 = i32(frame.sp + 0x130);
                        if (call(f_001A9758, 0x1817BC, v832) != 0) {
                            if (v667 != 0) v832 = call(f_001A9758, 0x1817DC, v50 + 0xC8) != 0 ? v50 + 0xC8 : v832;
                        } else {
                            v832 = v50 + 0xC8;
                        }
                        if (i32(v50 + 0x2F8) != 0) {
                            r847 = f32(v50 + 0x40);
                        } else {
                            if (v667 != 0) {
                                r847 = f32(v50 + 0x40);
                            } else {
                                if (call(f_001AA038, 0x1817FC, v832) == 0) {
                                    r851 = call_f(f_001A8C30, 0x181864, v832);
                                    r852 = f32(v50 + 0x38);
                                    r861 = max(0.0f, min(abs(r851) * (r852 + 1.0f + f32(v50 + 0x3C)) - r852, 1.0f));
                                    if (!(0.0f <= r851)) r861 = -r861;
                                    f32(v50 + 0x20) = r861;
                                    goto L181898;
                                }
                                r847 = f32(v50 + 0x40);
                            }
                        }
                        r867 = r847 * 6.0f;
                        r868 = r847 * 9.0f;
                        if (call(f_001AA100, 0x181828, v832) == 0) {
                            f32(v50 + 0x20) = max(0.0f, f32(v50 + 0x20) - r868 * x0);
                        } else {
                            f32(v50 + 0x20) = min(1.0f, f32(v50 + 0x20) + r867 * x0);
                        }
L181898:
                        if (i32(v50 + 0x2F8) != 0) {
                            r885 = f32(v50 + 0x40);
                        } else {
                            if (call(f_001AA038, 0x1818AC, i32(frame.sp + 0x148)) == 0) {
                                r889 = call_f(f_001A8C30, 0x181914, i32(frame.sp + 0x148));
                                r890 = f32(v50 + 0x38);
                                r899 = max(0.0f, min(abs(r889) * (r890 + 1.0f + f32(v50 + 0x3C)) - r890, 1.0f));
                                if (!(0.0f <= r889)) r899 = -r899;
                                f32(v50 + 0x24) = r899;
                                goto L181948;
                            }
                            r885 = f32(v50 + 0x40);
                        }
                        r905 = r885 * 6.0f;
                        r906 = r885 * 9.0f;
                        if (call(f_001AA100, 0x1818D8, i32(frame.sp + 0x148)) == 0) {
                            f32(v50 + 0x24) = max(0.0f, f32(v50 + 0x24) - r906 * x0);
                        } else {
                            f32(v50 + 0x24) = min(1.0f, f32(v50 + 0x24) + r905 * x0);
                        }
L181948:
                        v918 = i32(frame.sp + 0x140);
                        if (call(f_001A9758, 0x181954, v918) != 0) {
                            if (v668 != 0) v918 = call(f_001A9758, 0x181974, v50 + 0xD8) != 0 ? v50 + 0xD8 : v918;
                        } else {
                            v918 = v50 + 0xD8;
                        }
                        if (i32(v50 + 0x2F8) != 0) {
                            r933 = f32(v50 + 0x14);
                        } else {
                            if (v668 != 0) {
                                r933 = f32(v50 + 0x14);
                            } else {
                                if (call(f_001AA038, 0x181994, v918) == 0) {
                                    r937 = call_f(f_001A8C30, 0x181A28, v918);
                                    r938 = f32(v50 + 0x44);
                                    r947 = max(0.0f, min(abs(r937) * (r938 + 1.0f + f32(v50 + 0x48)) - r938, 1.0f));
                                    if (!(0.0f <= r937)) r947 = -r947;
                                    f32(v50 + 0x14) = r947;
                                    goto L181A5C;
                                }
                                r933 = f32(v50 + 0x14);
                            }
                        }
                        r949 = f32(v50 + 0x4C);
                        if (0.0f < r933) f32(v50 + 0x14) = max(0.0f, r933 - r949 * 6.0f * x0);
                        v961 = call(f_001AA100, 0x1819E4, v918);
                        r964 = f32(v50 + 0x14);
                        if (v961 != 0) {
                            f32(v50 + 0x14) = r964 + r949 * 12.0f * x0;
                            r964 = f32(v50 + 0x14);
                        }
                        if (!(1.0f < r964)) {
                            v970 = i32(v50 + 0x2F8);
                            goto L181A60;
                        }
                        f32(v50 + 0x14) = 1.0f;
L181A5C:
                        v970 = i32(v50 + 0x2F8);
L181A60:
                        if (v970 != 0) {
                            r975 = f32(v50 + 0x18);
                        } else {
                            if (call(f_001AA038, 0x181A70, i32(frame.sp + 0x14C)) == 0) {
                                r979 = call_f(f_001A8C30, 0x181B04, i32(frame.sp + 0x14C));
                                r980 = f32(v50 + 0x44);
                                r989 = max(0.0f, min(abs(r979) * (r980 + 1.0f + f32(v50 + 0x48)) - r980, 1.0f));
                                if (!(0.0f <= r979)) r989 = -r989;
                                f32(v50 + 0x18) = r989;
                                goto L181B38;
                            }
                            r975 = f32(v50 + 0x18);
                        }
                        r991 = f32(v50 + 0x4C);
                        if (0.0f < r975) f32(v50 + 0x18) = max(0.0f, r975 - r991 * 6.0f * x0);
                        v1003 = call(f_001AA100, 0x181AC0, i32(frame.sp + 0x14C));
                        r1006 = f32(v50 + 0x18);
                        if (v1003 != 0) {
                            f32(v50 + 0x18) = r1006 + r991 * 12.0f * x0;
                            r1006 = f32(v50 + 0x18);
                        }
                        if (1.0f < r1006) f32(v50 + 0x18) = 1.0f;
L181B38:
                        f32(v50 + 0x28) = call_f(f_001A8C30, 0x181B40, i32(frame.sp + 0x144));
                        if (i32(v50 + 0x2FC) == 0) {
                            if (call(f_001AA100, 0x181B58, v50 + 0x108) == 0 && call(f_001AA100, 0x181B68, v50 + 0x118) == 0) {
                                i32(v50 + 0x60) = 0;
                            } else {
                                i32(v50 + 0x60) = 1;
                            }
                        }
                        if (call(f_001AA038, 0x181B80, i32(frame.sp + 0x164)) == 0) {
                            f32(v50 + 0x1C) = call_f(f_001A8C30, 0x181C1C, i32(frame.sp + 0x164));
                        } else {
                            if (call(f_001AA100, 0x181B90, i32(frame.sp + 0x164)) == 0) {
                                r1040 = f32(v50 + 0x1C);
                                if (0.0f < r1040) {
                                    r1047 = max(0.0f, r1040 - x0 * 5.0f);
                                    f32(v50 + 0x1C) = r1047;
                                    r1040 = r1047;
                                }
                            } else {
                                r1039 = f32(v50 + 0x1C) + x0 * 10.0f;
                                r1040 = r1039;
                                f32(v50 + 0x1C) = r1039;
                            }
                            if (1.0f < r1040) f32(v50 + 0x1C) = 1.0f;
                        }
                        i32(v50 + 0x64) = call(f_001AA100, 0x181C28, i32(frame.sp + 0x168));
                        i32(v50 + 0x58) = call(f_001AA100, 0x181C34, i32(frame.sp + 0x158));
                        i32(v50 + 0x74) = call(f_001AA100, 0x181C40, i32(frame.sp + 0x16C));
                        r1070 = call_f(f_001A8C30, 0x181C4C, i32(frame.sp + 0x178));
                        r1076 = call_f(f_001A8C30, 0x181C58, i32(frame.sp + 0x17C)) - r1070;
                        r1085 = max(0.0f, min(abs(r1076) * 1.47f - 0.4f, 1.0f));
                        if (!(0.0f <= r1076)) r1085 = -r1085;
                        r1088 = f32(v50 + 0x2E8);
                        r1089 = x0 * 4.0f;
                        v1090 = i32(frame.sp + 0x180);
                        f32(v50 + 0x2E8) = r1088 + max(-r1089, min(r1085 - r1088, r1089));
                        i32(v50 + 0x2F0) = call(f_001AA100, 0x181CB8, v1090);
                        if (call(f_001AA100, 0x181CC4, i32(frame.sp + 0x1A8)) != 0) i32(v50 + 0x2F0) = 1;
                        r1107 = call_f(f_001A8C30, 0x181CD8, i32(frame.sp + 0x160));
                        f32(v50 + 0x2EC) = r1107 - call_f(f_001A8C30, 0x181CE4, i32(frame.sp + 0x15C));
                        if (i32(v50 + 0x2FC) != 0) {
                            v1136 = 0;
                            i32(v50 + 0x5C) = 0;
                            i32(v50 + 0x50) = 0;
                            if (i32(v50 + 0x54) <= 0) {
                                v1137 = v50 + 0x238;
                            } else {
                                v1137 = v50 + 0x238;
                                v1138 = v1136 * 0x10;
                                for (;;) {
                                    v1144 = v1136 + 1;
                                    if (call(f_001AA100, 0x181D94, v50 + v1138 + 0x1D8) != 0) i32(v50 + 0x50) = v1144;
                                    v1136 = v1144;
                                    v1138 = v1136 * 0x10;
                                    if (v1136 >= i32(v50 + 0x54)) break;
                                }
                            }
                            if (call(f_001AA100, 0x181DC8, v1137) != 0) i32(v50 + 0x50) = -1;
                        } else {
                            if (call(f_001AA100, 0x181CFC, i32(frame.sp + 0x15C)) == 0) {
                                if (call(f_001AA100, 0x181D3C, i32(frame.sp + 0x160)) == 0) {
                                    i32(v50 + 0x5C) = 0;
                                } else {
                                    if (i32(v50 + 0x5C) == 0) {
                                        v1131 = i32(v50 + 0x50);
                                        if (v1131 >= 0) i32(v50 + 0x50) = v1131 - 1;
                                        i32(v50 + 0x5C) = 1;
                                    }
                                }
                            } else {
                                if (i32(v50 + 0x5C) == 0) {
                                    v1120 = i32(v50 + 0x50);
                                    if (v1120 < i32(v50 + 0x54)) i32(v50 + 0x50) = v1120 + 1;
                                    i32(v50 + 0x5C) = 1;
                                }
                            }
                        }
                        call(f_001845D8, 0x181DDC, v50);
                        v42 = i32(frame.sp + 0x1A0);
                    }
                    v4 = v42 < 4;
                    if (v4 == 0) return ret(v4);
                }
            }
        }
        v1159 = i32(v4 - 0x52A0);
        v1160 = v4 - 0x52A0;
        if (v1159 != 0) v4 = call(f_00184218, 0x181E14, v1159);
        v1163 = i32(v1160 + 4);
        if (v1163 == 0) {
            v1166 = i32(v1160 + 8);
        } else {
            v4 = call(f_00184218, 0x181E28, v1163);
            v1166 = i32(v1160 + 8);
        }
        if (v1166 == 0) {
            v1169 = i32(v1160 + 0xC);
        } else {
            v4 = call(f_00184218, 0x181E3C, v1166);
            v1169 = i32(v1160 + 0xC);
        }
        if (v1169 != 0) v4 = call(f_00184218, 0x181E50, v1169);
    }
    return ret(v4);
}
DECOMP_PORT(00180A00, kDiffNoResult)

static void decomp_00181EA0(void) {
    Frame frame(0x290);
    const Num x0 = arg_f(0);
    Num r1025;
    Num r1026;
    int32_t v8;
    Num r1033;
    Num r1056;
    Num r1062;
    int32_t v44;
    int32_t v46;
    Num r1071;
    Num r1074;
    Num r1075;
    int32_t v52;
    int32_t v1076;
    int32_t v59;
    Num r1093;
    int32_t v1106;
    int32_t v1117;
    int32_t v1122;
    int32_t v1123;
    int32_t v1124;
    int32_t v1130;
    int32_t v1144;
    Num r175;
    Num r177;
    Num r180;
    Num r182;
    Num r183;
    int32_t v186;
    int32_t v193;
    int32_t v199;
    int32_t v204;
    uint64_t v218;
    uint64_t v225;
    int32_t v544;
    int32_t v557;
    int32_t v573;
    int32_t v613;
    int32_t v621;
    int32_t v637;
    int32_t v638;
    int32_t v639;
    int32_t v660;
    int32_t v661;
    int32_t v662;
    int32_t v671;
    int32_t v674;
    Num r689;
    Num r691;
    Num r694;
    Num r701;
    Num r702;
    Num r712;
    Num r714;
    Num r715;
    Num r719;
    Num r731;
    Num r739;
    Num r753;
    Num r754;
    Num r758;
    Num r761;
    Num r780;
    Num r787;
    Num r792;
    Num r793;
    Num r797;
    Num r800;
    Num r819;
    int32_t v826;
    Num r841;
    Num r845;
    Num r846;
    Num r855;
    Num r859;
    Num r860;
    Num r877;
    Num r881;
    Num r882;
    Num r891;
    Num r895;
    Num r896;
    int32_t v908;
    Num r923;
    Num r927;
    Num r928;
    Num r937;
    Num r939;
    int32_t v949;
    Num r952;
    int32_t v958;
    Num r963;
    Num r967;
    Num r968;
    Num r977;
    Num r979;
    int32_t v989;
    Num r992;
    v8 = 0;
    call(f_001A8900, 0x181EFC, 1);
    i32(frame.sp + 0x13C) = frame.sp + 0x10;
    i32(frame.sp + 0x164) = frame.sp + 0x120;
    for (;;) {
        v44 = i32(v8 * 4 + 0x44AD60);
        if (v44 == 0) {
            i32(frame.sp + 0x150) = v8 + 1;
            v8 = i32(frame.sp + 0x150);
        } else {
            v46 = call(f_0013D3C8, 0x181F60, i32(v44 + 4));
            if (i32(v44 + 8) == v46) {
                v638 = i32(v44 + 0x308);
                i32(frame.sp + 0x150) = v8 + 1;
                v639 = i32(v44 + 0x30C);
                i32(frame.sp + 0x158) = v44 + 0x78;
                i32(frame.sp + 0x15C) = v44 + 0x88;
                i32(frame.sp + 0x1A0) = v44 + 0x188;
                i32(frame.sp + 0x1A4) = v44 + 0x198;
                i32(frame.sp + 0x160) = v44 + 0x98;
                i32(frame.sp + 0x168) = v44 + 0xA8;
                i32(frame.sp + 0x178) = v44 + 0xE8;
                i32(frame.sp + 0x17C) = v44 + 0xF8;
                i32(frame.sp + 0x154) = v44 + 0x278;
                i32(frame.sp + 0x174) = v44 + 0xB8;
                i32(frame.sp + 0x194) = v44 + 0x158;
                i32(frame.sp + 0x18C) = v44 + 0x138;
                i32(frame.sp + 0x190) = v44 + 0x148;
                i32(frame.sp + 0x198) = v44 + 0x168;
                i32(frame.sp + 0x19C) = v44 + 0x178;
                i32(frame.sp + 0x188) = v44 + 0x128;
                i32(frame.sp + 0x128) = v44 + 0x1A8;
                i32(frame.sp + 0x12C) = v44 + 0x1B8;
                i32(frame.sp + 0x130) = v44 + 0x1C8;
            } else {
                v52 = i32(v44 + 4);
                i32(frame.sp + 0x124) = v44 + 0x2FC;
                call(f_00331E48, 0x181F80, 0x3F99D0 /* "driver: controller changed for player %d" */, v52, 0x400000 /* "rdtrdmg.sfx" */);
                v59 = call(f_0013D3C8, 0x181F88, i32(v44 + 4));
                f32(v44 + 0x34) = 1.0f;
                i32(v44 + 0x2F8) = 0;
                i32(v44 + 0x2FC) = 0;
                i32(v44 + 8) = v59;
                f32(v44 + 0x38) = 0.05f;
                f32(v44 + 0x44) = 0.15f;
                f32(v44 + 0x4C) = 0.9f;
                f32(v44 + 0x3C) = 0.5f;
                f32(v44 + 0x48) = 0.1f;
                f32(v44 + 0x2C) = 0.05f;
                f32(v44 + 0x40) = 0.9f;
                f32(v44 + 0x30) = 0.1f;
                call(f_00137940, 0x182004, i32(v44 + 0x314), 0x3F95C0 /* "steer_dead_spot" */, v44 + 0x2C);
                call(f_00137940, 0x182018, i32(v44 + 0x314), 0x3F95D0 /* "throttle_dead_spot" */, v44 + 0x38);
                call(f_00137940, 0x18202C, i32(v44 + 0x314), 0x3F95E8 /* "brake_dead_spot" */, v44 + 0x44);
                call(f_00137940, 0x182040, i32(v44 + 0x314), 0x3F95F8 /* "steer_overshoot" */, v44 + 0x30);
                call(f_00137940, 0x182054, i32(v44 + 0x314), 0x3F9608 /* "throttle_overshoot" */, v44 + 0x3C);
                call(f_00137940, 0x182068, i32(v44 + 0x314), 0x3F9620 /* "brake_overshoot" */, v44 + 0x48);
                call(f_00137940, 0x18207C, i32(v44 + 0x314), 0x3F9630 /* "steer_speed" */, v44 + 0x34);
                call(f_00137940, 0x182090, i32(v44 + 0x314), 0x3F9640 /* "throttle_speed" */, v44 + 0x40);
                call(f_00137940, 0x1820A4, i32(v44 + 0x314), 0x3F9650 /* "brake_speed" */, v44 + 0x4C);
                call(f_00137940, 0x1820B8, i32(v44 + 0x314), 0x3F9660 /* "nonlinear_steering" */, v44 + 0x6C);
                call(f_00137750, 0x1820CC, i32(v44 + 0x314), 0x3F9678 /* "force_feedback" */, v44 + 0x68);
                call(f_00137750, 0x1820E0, i32(v44 + 0x314), 0x3F9688 /* "game_pad" */, v44 + 0x2F8);
                call(f_00137750, 0x1820F4, i32(v44 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x124));
                call(f_00137940, 0x18210C, i32(v44 + 0x314), 0x3F96A8 /* "speed_sens_steering" */, 0x3CE4BC);
                r175 = f32(v44 + 0x6C);
                r177 = f32(0x3CE4BC);
                r180 = f32(v44 + 0x34);
                r182 = f32(v44 + 0x40);
                r183 = f32(v44 + 0x4C);
                v186 = i32(v44);
                f32(v44 + 0x70) = max(0.0f, min(r175 - 1.0f, 1.0f));
                f32(v44 + 0x6C) = max(0.0f, min(r175, 1.0f));
                f32(0x3CE4BC) = max(0.0f, min(r177, 1.0f));
                v193 = i32(v186 + 0x54);
                f32(v44 + 0x34) = max(0.02f, r180);
                f32(v44 + 0x40) = max(0.02f, r182);
                f32(v44 + 0x4C) = max(0.02f, r183);
                if (call_at(v193, 0x182178, v44, 0x3D0000) != 0) i32(v44 + 0x6C) = 0;
                v199 = i32(v44 + 0x68);
                i32(frame.sp + 0x150) = v8 + 1;
                v204 = i32(v44 + 8);
                i32(frame.sp + 0x158) = v44 + 0x78;
                i32(frame.sp + 0x15C) = v44 + 0x88;
                i32(frame.sp + 0x1A0) = v44 + 0x188;
                call(f_003352C8, 0x1821BC, v199, v204);
                i32(frame.sp + 0x1A4) = v44 + 0x198;
                v218 = u64(0x3F9700);
                u64(frame.sp) = u64(0x3F96F8);
                u64(frame.sp + 8) = v218;
                i32(frame.sp + 0x160) = v44 + 0x98;
                v225 = u64(0x3F9750);
                u64(frame.sp + 0x10) = u64(0x3F9748);
                u64(frame.sp + 0x18) = v225;
                i32(frame.sp + 0x168) = v44 + 0xA8;
                i32(frame.sp + 0x178) = v44 + 0xE8;
                i32(frame.sp + 0x17C) = v44 + 0xF8;
                i32(frame.sp + 0x154) = v44 + 0x278;
                i32(frame.sp + 0x174) = v44 + 0xB8;
                i32(frame.sp + 0x180) = v44 + 0x108;
                i32(frame.sp + 0x184) = v44 + 0x118;
                i32(frame.sp + 0x194) = v44 + 0x158;
                i32(frame.sp + 0x18C) = v44 + 0x138;
                i32(frame.sp + 0x190) = v44 + 0x148;
                i32(frame.sp + 0x198) = v44 + 0x168;
                i32(frame.sp + 0x19C) = v44 + 0x178;
                i32(frame.sp + 0x188) = v44 + 0x128;
                i32(frame.sp + 0x128) = v44 + 0x1A8;
                i32(frame.sp + 0x12C) = v44 + 0x1B8;
                i32(frame.sp + 0x130) = v44 + 0x1C8;
                i32(frame.sp + 0x170) = v44 + 0x30C;
                i32(frame.sp + 0x16C) = v44 + 0x308;
                i32(frame.sp + 0x134) = v44 + 0x1D8;
                i32(frame.sp + 0x138) = v44 + 0x1E8;
                i32(frame.sp + 0x140) = v44 + 0x1F8;
                i32(frame.sp + 0x144) = v44 + 0x208;
                i32(frame.sp + 0x148) = v44 + 0x218;
                i32(frame.sp + 0x14C) = v44 + 0x228;
                call(f_001AA1D0, 0x182300, i32(frame.sp), i32(i32(frame.sp + 0x13C)), i32(v44 + 0x314));
                call(f_001AA408, 0x182314, v44 + 0x288, i32(frame.sp), i32(v44 + 0x314));
                call(f_001AA1D0, 0x182328, i32(frame.sp + 4), i32(i32(frame.sp + 0x13C) + 4), i32(v44 + 0x314));
                call(f_001AA408, 0x18233C, v44 + 0x298, i32(frame.sp + 4), i32(v44 + 0x314));
                call(f_001AA1D0, 0x182350, i32(frame.sp + 8), i32(i32(frame.sp + 0x13C) + 8), i32(v44 + 0x314));
                call(f_001AA408, 0x182364, v44 + 0x2A8, i32(frame.sp + 8), i32(v44 + 0x314));
                call(f_001AA1D0, 0x182378, i32(frame.sp + 0xC), i32(i32(frame.sp + 0x13C) + 0xC), i32(v44 + 0x314));
                call(f_001AA408, 0x182388, v44 + 0x2B8, i32(frame.sp + 0xC), i32(v44 + 0x314));
                call(f_001AA408, 0x18239C, i32(frame.sp + 0x158), 0x3F9758 /* "steer_left" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1823B0, i32(frame.sp + 0x15C), 0x3F9768 /* "steer_right" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1823C4, i32(frame.sp + 0x1A0), 0x3F9778 /* "steer2_left" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1823D8, i32(frame.sp + 0x1A4), 0x3F9788 /* "steer2_right" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1823EC, i32(frame.sp + 0x160), 0x3F9798 /* "throttle" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182400, i32(frame.sp + 0x168), 0x3F97A8 /* "braking" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182414, v44 + 0xC8, 0x3F97B0 /* "dig_throttle" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182428, v44 + 0xD8, 0x3F97C0 /* "dig_braking" */, i32(v44 + 0x314));
                call(f_001AA408, 0x18243C, i32(frame.sp + 0x178), 0x3F97D0 /* "throttle2" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182450, i32(frame.sp + 0x17C), 0x3F97E0 /* "braking2" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182464, v44 + 0x248, 0x3F97F0 /* "view" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182478, v44 + 0x258, 0x3F97F8 /* "race_info" */, i32(v44 + 0x314));
                call(f_001AA408, 0x18248C, v44 + 0x268, 0x3F9808 /* "car_info" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1824A0, i32(frame.sp + 0x154), 0x3F9818 /* "mirror_control" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1824B4, i32(frame.sp + 0x174), 0x3F9828 /* "e_brake" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1824C8, i32(frame.sp + 0x180), 0x3F9830 /* "reverse" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1824DC, i32(frame.sp + 0x184), 0x3F9838 /* "alt_reverse" */, i32(v44 + 0x314));
                call(f_001AA408, 0x1824F0, i32(frame.sp + 0x194), 0x3F9848 /* "clutch" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182504, i32(frame.sp + 0x18C), 0x3F9850 /* "upshift" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182518, i32(frame.sp + 0x190), 0x3F9858 /* "downshift" */, i32(v44 + 0x314));
                call(f_001AA408, 0x18252C, i32(frame.sp + 0x198), 0x3F9868 /* "help" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182540, i32(frame.sp + 0x19C), 0x3F9870 /* "airlift" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182554, i32(frame.sp + 0x188), 0x3F9878 /* "horn" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182568, i32(frame.sp + 0x128), 0x3F9880 /* "look_left" */, i32(v44 + 0x314));
                call(f_001AA408, 0x18257C, i32(frame.sp + 0x12C), 0x3F9890 /* "look_right" */, i32(v44 + 0x314));
                call(f_001AA408, 0x182590, i32(frame.sp + 0x130), 0x3F98A0 /* "look_back" */, i32(v44 + 0x314));
                call(f_00137940, 0x1825A8, i32(v44 + 0x314), 0x3F98B0 /* "ff_deadband_width" */, 0x3CE4C0);
                call(f_00137940, 0x1825C0, i32(v44 + 0x314), 0x3F98C8 /* "ff_torque_gain" */, 0x3CE4C4);
                call(f_00137940, 0x1825D8, i32(v44 + 0x314), 0x3F98D8 /* "ff_inband_damping" */, 0x3CE4C8);
                call(f_00137940, 0x1825F0, i32(v44 + 0x314), 0x3F98F0 /* "ff_outband_damping" */, 0x3CE4CC);
                call(f_00137940, 0x182608, i32(v44 + 0x314), 0x3F9908 /* "ff_inband_spring" */, 0x3CE4D0);
                call(f_00137940, 0x182620, i32(v44 + 0x314), 0x3F9920 /* "ff_outband_spring" */, 0x3CE4D4);
                i32(v44 + 0x2FC) = 0;
                call(f_00137750, 0x182638, i32(v44 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x124));
                i32(v44 + 0x30C) = 0;
                v544 = i32(frame.sp + 0x170);
                i32(v44 + 0x308) = 1;
                call(f_00137750, 0x182658, i32(v44 + 0x314), 0x3F9938 /* "digital_braking" */, v544);
                call(f_00137750, 0x18266C, i32(v44 + 0x314), 0x3F9948 /* "digital_throttle" */, i32(frame.sp + 0x16C));
                v557 = i32(v44 + 0x314);
                i32(frame.sp + 0x120) = 0;
                call(f_00137750, 0x182684, v557, 0x3F9960 /* "has_pedals" */, i32(frame.sp + 0x164));
                if (i32(frame.sp + 0x120) != 0) {
                    call(f_00331E48, 0x1826A0, 0x3F9960 /* "has_pedals" */);
                    i32(v44 + 0x30C) = 0;
                    i32(v44 + 0x308) = 0;
                }
                v573 = 0;
                call(f_001A9EA8, 0x1826C0, i32(frame.sp + 0x134), 0x3F9970 /* "Button 6" */);
                call(f_001A9EA8, 0x1826D0, i32(frame.sp + 0x138), 0x3F9980 /* "Button 7" */);
                call(f_001A9EA8, 0x1826E0, i32(frame.sp + 0x140), 0x3F9990 /* "Button 1" */);
                call(f_001A9EA8, 0x1826F0, i32(frame.sp + 0x144), 0x3F99A0 /* "Button 2" */);
                call(f_001A9EA8, 0x182700, i32(frame.sp + 0x148), 0x3F9708 /* "POV Front" */);
                call(f_001A9EA8, 0x182710, i32(frame.sp + 0x14C), 0x3F9728 /* "POV Left" */);
                call(f_001A9EA8, 0x182720, v44 + 0x238, 0x3F9738 /* "POV Right" */);
                v613 = 1;
                for (;;) {
                    call(f_003A7068, 0x18273C, frame.sp + 0x20, 0x3F99B0 /* "free_g%d" */, v613);
                    v621 = v573 * 0x10;
                    v573 = v613;
                    call(f_001AA408, 0x182758, v44 + v621 + 0x1D8, frame.sp + 0x20, i32(v44 + 0x314));
                    v613 = v573 + 1;
                    if (v573 >= 6) {
                        call(f_001AA408, 0x182778, v44 + 0x238, 0x3F99C0 /* "free_reverse" */, i32(v44 + 0x314));
                        v637 = i32(v44 + 8);
                        v638 = i32(v44 + 0x308);
                        v639 = i32(v44 + 0x30C);
                        i32(v44 + 0x7C) = v637;
                        i32(v44 + 0x8C) = v637;
                        i32(v44 + 0x18C) = v637;
                        i32(v44 + 0x19C) = v637;
                        i32(v44 + 0x9C) = v637;
                        i32(v44 + 0xAC) = v637;
                        i32(v44 + 0xBC) = v637;
                        i32(v44 + 0xEC) = v637;
                        i32(v44 + 0xFC) = v637;
                        i32(v44 + 0xCC) = v637;
                        i32(v44 + 0xDC) = v637;
                        i32(v44 + 0x10C) = v637;
                        i32(v44 + 0x11C) = v637;
                        i32(v44 + 0x13C) = v637;
                        i32(v44 + 0x14C) = v637;
                        i32(v44 + 0x15C) = v637;
                        i32(v44 + 0x12C) = v637;
                        i32(v44 + 0x17C) = v637;
                        i32(v44 + 0x24C) = v637;
                        i32(v44 + 0x25C) = v637;
                        i32(v44 + 0x26C) = v637;
                        i32(v44 + 0x27C) = v637;
                        i32(v44 + 0x16C) = v637;
                        i32(v44 + 0x1AC) = v637;
                        i32(v44 + 0x1BC) = v637;
                        i32(v44 + 0x1CC) = v637;
                        i32(v44 + 0x2BC) = v637;
                        i32(v44 + 0x28C) = v637;
                        i32(v44 + 0x2AC) = v637;
                        i32(v44 + 0x29C) = v637;
                        break;
                    }
                }
            }
            v660 = i32(v44 + 0x9C);
            v661 = v638;
            i32(v44 + 0x300) = 0;
            v662 = v639;
            i32(v44 + 0x304) = 0;
            if (call(f_00335030, 0x1828C4, v660) == 4) {
                v661 = 0;
                i32(v44 + 0x304) = 1;
                v662 = 0;
            }
            v671 = call(f_003353E8, 0x1828E8, frame.sp + 0x60, v660);
            v674 = i32(frame.sp + 0x110);
            if (v671 != 0) {
                if ((v674 & 2) != 0) {
                    v661 = 0;
                    i32(v44 + 0x304) = 1;
                    v662 = 0;
                }
                if ((v674 & 8) != 0) {
                    i32(v44 + 0x300) = 1;
                    i32(v44 + 0x304) = 1;
                }
            }
            if (i32(v44 + 0x2F8) != 0) {
                r689 = f32(v44 + 0x34);
            } else {
                if (call(f_001AA038, 0x182930, i32(frame.sp + 0x158)) != 0) {
                    r689 = f32(v44 + 0x34);
                } else {
                    if (call(f_001AA038, 0x182940, i32(frame.sp + 0x15C)) == 0) {
                        r691 = f32(v44 + 0xC);
                        r694 = call_f(f_001A8C30, 0x182A44, i32(frame.sp + 0x158));
                        r701 = call_f(f_001A8C30, 0x182A50, i32(frame.sp + 0x15C)) - r694;
                        if (i32(v44 + 0x304) != 0) {
                            f32(v44 + 0xC) = r701;
                            if (i32(v44 + 0x300) != 0) f32(v44 + 0xC) = r701 * 1.5f;
                        } else {
                            r702 = f32(v44 + 0x2C);
                            r712 = max(0.0f, min(abs(r701) * (r702 + 1.0f + f32(v44 + 0x30)) - r702, 1.0f));
                            if (!(0.0f <= r701)) r712 = -r712;
                            r714 = f32(v44 + 0x6C);
                            r715 = f32(v44 + 0x70);
                            r719 = r712 * (r714 * abs(r712) + 1.0f - r714);
                            f32(v44 + 0xC) = r719 * (r715 * abs(r719) + 1.0f - r715);
                        }
                        if (i32(0x44AD74) != 0) {
                            r731 = f32(v44 + 0xC);
                            f32(v44 + 0xC) = r731 + (r691 - r731) * 0.4f;
                        }
                        r739 = x0 * 4.0f;
                        f32(v44 + 0xC) = max(max(r691 - r739, -3.0f), min(f32(v44 + 0xC), min(r691 + r739, 3.0f)));
                        goto L182B48;
                    }
                    r689 = f32(v44 + 0x34);
                }
            }
            r753 = r689 * 4.75f;
            r754 = f32(v44 + 0xC);
            r758 = r689 * 2.5f + r753;
            if (0.0f < r754) {
                r761 = max(0.0f, r754 - r753 * x0);
                f32(v44 + 0xC) = r761;
                r754 = r761;
            }
            if (r754 < 0.0f) f32(v44 + 0xC) = min(0.0f, r754 + r753 * x0);
            if (call(f_001AA100, 0x1829B8, i32(frame.sp + 0x158)) != 0) f32(v44 + 0xC) = f32(v44 + 0xC) - r758 * x0;
            if (call(f_001AA100, 0x1829D8, i32(frame.sp + 0x15C)) == 0) {
                r780 = f32(v44 + 0xC);
            } else {
                f32(v44 + 0xC) = f32(v44 + 0xC) + r758 * x0;
                r780 = f32(v44 + 0xC);
            }
            if (1.0f < r780) {
                f32(v44 + 0xC) = 1.0f;
                r780 = 1.0f;
            }
            if (!(r780 < -1.0f)) {
                r787 = f32(v44 + 0x34);
                goto L182B4C;
            }
            f32(v44 + 0xC) = -1.0f;
L182B48:
            r787 = f32(v44 + 0x34);
L182B4C:
            r792 = r787 * 4.75f;
            r793 = f32(v44 + 0x10);
            r797 = r787 * 2.5f + r792;
            if (0.0f < r793) {
                r800 = max(0.0f, r793 - r792 * x0);
                f32(v44 + 0x10) = r800;
                r793 = r800;
            }
            if (r793 < 0.0f) f32(v44 + 0x10) = min(0.0f, r793 + r792 * x0);
            if (call(f_001AA100, 0x182BB8, i32(frame.sp + 0x1A0)) != 0) f32(v44 + 0x10) = f32(v44 + 0x10) - r797 * x0;
            if (call(f_001AA100, 0x182BD8, i32(frame.sp + 0x1A4)) == 0) {
                r819 = f32(v44 + 0x10);
            } else {
                f32(v44 + 0x10) = f32(v44 + 0x10) + r797 * x0;
                r819 = f32(v44 + 0x10);
            }
            if (1.0f < r819) {
                f32(v44 + 0x10) = 1.0f;
                r819 = 1.0f;
            }
            if (r819 < -1.0f) f32(v44 + 0x10) = -1.0f;
            v826 = i32(frame.sp + 0x160);
            if (call(f_001A9758, 0x182C40, v826) != 0) {
                if (v661 != 0) v826 = call(f_001A9758, 0x182C60, v44 + 0xC8) != 0 ? v44 + 0xC8 : v826;
            } else {
                v826 = v44 + 0xC8;
            }
            if (i32(v44 + 0x2F8) != 0) {
                r841 = f32(v44 + 0x40);
            } else {
                if (v661 != 0) {
                    r841 = f32(v44 + 0x40);
                } else {
                    if (call(f_001AA038, 0x182C80, v826) == 0) {
                        r845 = call_f(f_001A8C30, 0x182CE4, v826);
                        r846 = f32(v44 + 0x38);
                        r855 = max(0.0f, min(abs(r845) * (r846 + 1.0f + f32(v44 + 0x3C)) - r846, 1.0f));
                        if (!(0.0f <= r845)) r855 = -r855;
                        f32(v44 + 0x20) = r855;
                        goto L182D18;
                    }
                    r841 = f32(v44 + 0x40);
                }
            }
            r859 = r841 * 6.0f;
            r860 = r841 * 9.0f;
            if (call(f_001AA100, 0x182CA8, v826) == 0) {
                f32(v44 + 0x20) = max(0.0f, f32(v44 + 0x20) - r860 * x0);
            } else {
                f32(v44 + 0x20) = min(1.0f, f32(v44 + 0x20) + r859 * x0);
            }
L182D18:
            if (i32(v44 + 0x2F8) != 0) {
                r877 = f32(v44 + 0x40);
            } else {
                if (call(f_001AA038, 0x182D2C, i32(frame.sp + 0x178)) == 0) {
                    r881 = call_f(f_001A8C30, 0x182D8C, i32(frame.sp + 0x178));
                    r882 = f32(v44 + 0x38);
                    r891 = max(0.0f, min(abs(r881) * (r882 + 1.0f + f32(v44 + 0x3C)) - r882, 1.0f));
                    if (!(0.0f <= r881)) r891 = -r891;
                    f32(v44 + 0x24) = r891;
                    goto L182DC0;
                }
                r877 = f32(v44 + 0x40);
            }
            r895 = r877 * 6.0f;
            r896 = r877 * 9.0f;
            if (call(f_001AA100, 0x182D50, i32(frame.sp + 0x178)) == 0) {
                f32(v44 + 0x24) = max(0.0f, f32(v44 + 0x24) - r896 * x0);
            } else {
                f32(v44 + 0x24) = min(1.0f, f32(v44 + 0x24) + r895 * x0);
            }
L182DC0:
            v908 = i32(frame.sp + 0x168);
            if (call(f_001A9758, 0x182DCC, v908) != 0) {
                if (v662 != 0) v908 = call(f_001A9758, 0x182DEC, v44 + 0xD8) != 0 ? v44 + 0xD8 : v908;
            } else {
                v908 = v44 + 0xD8;
            }
            if (i32(v44 + 0x2F8) != 0) {
                r923 = f32(v44 + 0x14);
            } else {
                if (v662 != 0) {
                    r923 = f32(v44 + 0x14);
                } else {
                    if (call(f_001AA038, 0x182E0C, v908) == 0) {
                        r927 = call_f(f_001A8C30, 0x182E94, v908);
                        r928 = f32(v44 + 0x44);
                        r937 = max(0.0f, min(abs(r927) * (r928 + 1.0f + f32(v44 + 0x48)) - r928, 1.0f));
                        if (!(0.0f <= r927)) r937 = -r937;
                        f32(v44 + 0x14) = r937;
                        goto L182EC8;
                    }
                    r923 = f32(v44 + 0x14);
                }
            }
            r939 = f32(v44 + 0x4C);
            if (0.0f < r923) f32(v44 + 0x14) = max(0.0f, r923 - r939 * 6.0f * x0);
            v949 = call(f_001AA100, 0x182E50, v908);
            r952 = f32(v44 + 0x14);
            if (v949 != 0) {
                f32(v44 + 0x14) = r952 + r939 * 12.0f * x0;
                r952 = f32(v44 + 0x14);
            }
            if (!(1.0f < r952)) {
                v958 = i32(v44 + 0x2F8);
                goto L182ECC;
            }
            f32(v44 + 0x14) = 1.0f;
L182EC8:
            v958 = i32(v44 + 0x2F8);
L182ECC:
            if (v958 != 0) {
                r963 = f32(v44 + 0x18);
            } else {
                if (call(f_001AA038, 0x182EDC, i32(frame.sp + 0x17C)) == 0) {
                    r967 = call_f(f_001A8C30, 0x182F64, i32(frame.sp + 0x17C));
                    r968 = f32(v44 + 0x44);
                    r977 = max(0.0f, min(abs(r967) * (r968 + 1.0f + f32(v44 + 0x48)) - r968, 1.0f));
                    if (!(0.0f <= r967)) r977 = -r977;
                    f32(v44 + 0x18) = r977;
                    goto L182F98;
                }
                r963 = f32(v44 + 0x18);
            }
            r979 = f32(v44 + 0x4C);
            if (0.0f < r963) f32(v44 + 0x18) = max(0.0f, r963 - r979 * 6.0f * x0);
            v989 = call(f_001AA100, 0x182F20, i32(frame.sp + 0x17C));
            r992 = f32(v44 + 0x18);
            if (v989 != 0) {
                f32(v44 + 0x18) = r992 + r979 * 12.0f * x0;
                r992 = f32(v44 + 0x18);
            }
            if (1.0f < r992) f32(v44 + 0x18) = 1.0f;
L182F98:
            f32(v44 + 0x28) = call_f(f_001A8C30, 0x182FA0, i32(frame.sp + 0x174));
            if (i32(v44 + 0x2FC) == 0) {
                if (call(f_001AA100, 0x182FB8, v44 + 0x108) == 0 && call(f_001AA100, 0x182FC8, v44 + 0x118) == 0) {
                    i32(v44 + 0x60) = 0;
                } else {
                    i32(v44 + 0x60) = 1;
                }
            }
            if (call(f_001AA038, 0x182FE0, i32(frame.sp + 0x194)) == 0) {
                f32(v44 + 0x1C) = call_f(f_001A8C30, 0x18307C, i32(frame.sp + 0x194));
            } else {
                if (call(f_001AA100, 0x182FF0, i32(frame.sp + 0x194)) == 0) {
                    r1026 = f32(v44 + 0x1C);
                    if (0.0f < r1026) {
                        r1033 = max(0.0f, r1026 - x0 * 5.0f);
                        f32(v44 + 0x1C) = r1033;
                        r1026 = r1033;
                    }
                } else {
                    r1025 = f32(v44 + 0x1C) + x0 * 10.0f;
                    r1026 = r1025;
                    f32(v44 + 0x1C) = r1025;
                }
                if (1.0f < r1026) f32(v44 + 0x1C) = 1.0f;
            }
            i32(v44 + 0x64) = call(f_001AA100, 0x183088, i32(frame.sp + 0x198));
            i32(v44 + 0x58) = call(f_001AA100, 0x183094, i32(frame.sp + 0x188));
            i32(v44 + 0x74) = call(f_001AA100, 0x1830A0, i32(frame.sp + 0x19C));
            r1056 = call_f(f_001A8C30, 0x1830AC, i32(frame.sp + 0x128));
            r1062 = call_f(f_001A8C30, 0x1830B8, i32(frame.sp + 0x12C)) - r1056;
            r1071 = max(0.0f, min(abs(r1062) * 1.47f - 0.4f, 1.0f));
            if (!(0.0f <= r1062)) r1071 = -r1071;
            r1074 = f32(v44 + 0x2E8);
            r1075 = x0 * 4.0f;
            v1076 = i32(frame.sp + 0x130);
            f32(v44 + 0x2E8) = r1074 + max(-r1075, min(r1071 - r1074, r1075));
            i32(v44 + 0x2F0) = call(f_001AA100, 0x183118, v1076);
            if (call(f_001AA100, 0x183124, i32(frame.sp + 0x154)) != 0) i32(v44 + 0x2F0) = 1;
            r1093 = call_f(f_001A8C30, 0x183138, i32(frame.sp + 0x190));
            f32(v44 + 0x2EC) = r1093 - call_f(f_001A8C30, 0x183144, i32(frame.sp + 0x18C));
            if (i32(v44 + 0x2FC) != 0) {
                v1122 = 0;
                i32(v44 + 0x5C) = 0;
                i32(v44 + 0x50) = 0;
                if (i32(v44 + 0x54) <= 0) {
                    v1123 = v44 + 0x238;
                } else {
                    v1123 = v44 + 0x238;
                    v1124 = v1122 * 0x10;
                    for (;;) {
                        v1130 = v1122 + 1;
                        if (call(f_001AA100, 0x1831F4, v44 + v1124 + 0x1D8) != 0) i32(v44 + 0x50) = v1130;
                        v1122 = v1130;
                        v1124 = v1122 * 0x10;
                        if (v1122 >= i32(v44 + 0x54)) break;
                    }
                }
                if (call(f_001AA100, 0x183228, v1123) != 0) i32(v44 + 0x50) = -1;
            } else {
                if (call(f_001AA100, 0x18315C, i32(frame.sp + 0x18C)) == 0) {
                    if (call(f_001AA100, 0x18319C, i32(frame.sp + 0x190)) == 0) {
                        i32(v44 + 0x5C) = 0;
                    } else {
                        if (i32(v44 + 0x5C) == 0) {
                            v1117 = i32(v44 + 0x50);
                            if (v1117 >= 0) i32(v44 + 0x50) = v1117 - 1;
                            i32(v44 + 0x5C) = 1;
                        }
                    }
                } else {
                    if (i32(v44 + 0x5C) == 0) {
                        v1106 = i32(v44 + 0x50);
                        if (v1106 < i32(v44 + 0x54)) i32(v44 + 0x50) = v1106 + 1;
                        i32(v44 + 0x5C) = 1;
                    }
                }
            }
            call(f_001845D8, 0x18323C, v44);
            v8 = i32(frame.sp + 0x150);
        }
        v1144 = v8 < 4;
        if (v1144 == 0) return ret(v1144);
    }
}
DECOMP_PORT(00181EA0, kDiffNoResult)

static void decomp_001832A8(void) {
    Frame frame(0x1B0);
    int32_t v627;
    int32_t v12 = 0;
    call(f_00137750, 0x1832FC, 8, 0x3F9A30 /* "bg_update" */, 0x44AD70);
    call(f_00137750, 0x183320, 8, 0x3F9A40 /* "smoothing" */, 0x44AD74);
    i32(frame.sp + 0xA4) = frame.sp + 0x10;
    i32(frame.sp + 0xD4) = frame.sp + 0x60;
    i32(0x44AD70) = 1;
    for (;;) {
        int32_t v45 = i32(v12 * 4 + 0x44AD60);
        if (v45 == 0) {
            i32(frame.sp + 0x70) = v12 + 1;
        } else {
            int32_t v47 = i32(v45 + 4);
            i32(frame.sp + 0x64) = v45 + 0x2FC;
            int32_t v48 = call(f_0013D3C8, 0x18336C, v47);
            f32(v45 + 0x34) = 1.0f;
            i32(v45 + 0x2F8) = 0;
            i32(v45 + 0x2FC) = 0;
            i32(v45 + 8) = v48;
            f32(v45 + 0x38) = 0.05f;
            f32(v45 + 0x44) = 0.15f;
            f32(v45 + 0x4C) = 0.9f;
            f32(v45 + 0x3C) = 0.5f;
            f32(v45 + 0x48) = 0.1f;
            f32(v45 + 0x2C) = 0.05f;
            f32(v45 + 0x40) = 0.9f;
            f32(v45 + 0x30) = 0.1f;
            call(f_00137940, 0x1833E8, i32(v45 + 0x314), 0x3F95C0 /* "steer_dead_spot" */, v45 + 0x2C);
            call(f_00137940, 0x1833FC, i32(v45 + 0x314), 0x3F95D0 /* "throttle_dead_spot" */, v45 + 0x38);
            call(f_00137940, 0x183410, i32(v45 + 0x314), 0x3F95E8 /* "brake_dead_spot" */, v45 + 0x44);
            call(f_00137940, 0x183424, i32(v45 + 0x314), 0x3F95F8 /* "steer_overshoot" */, v45 + 0x30);
            call(f_00137940, 0x183438, i32(v45 + 0x314), 0x3F9608 /* "throttle_overshoot" */, v45 + 0x3C);
            call(f_00137940, 0x18344C, i32(v45 + 0x314), 0x3F9620 /* "brake_overshoot" */, v45 + 0x48);
            call(f_00137940, 0x183460, i32(v45 + 0x314), 0x3F9630 /* "steer_speed" */, v45 + 0x34);
            call(f_00137940, 0x183474, i32(v45 + 0x314), 0x3F9640 /* "throttle_speed" */, v45 + 0x40);
            call(f_00137940, 0x183488, i32(v45 + 0x314), 0x3F9650 /* "brake_speed" */, v45 + 0x4C);
            call(f_00137940, 0x18349C, i32(v45 + 0x314), 0x3F9660 /* "nonlinear_steering" */, v45 + 0x6C);
            call(f_00137750, 0x1834B0, i32(v45 + 0x314), 0x3F9678 /* "force_feedback" */, v45 + 0x68);
            call(f_00137750, 0x1834C4, i32(v45 + 0x314), 0x3F9688 /* "game_pad" */, v45 + 0x2F8);
            call(f_00137750, 0x1834D8, i32(v45 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x64));
            call(f_00137940, 0x1834F0, i32(v45 + 0x314), 0x3F96A8 /* "speed_sens_steering" */, 0x3CE4BC);
            Num r164 = f32(v45 + 0x6C);
            Num r166 = f32(0x3CE4BC);
            Num r169 = f32(v45 + 0x34);
            Num r171 = f32(v45 + 0x40);
            Num r172 = f32(v45 + 0x4C);
            int32_t v175 = i32(v45);
            f32(v45 + 0x70) = max(0.0f, min(r164 - 1.0f, 1.0f));
            f32(v45 + 0x6C) = max(0.0f, min(r164, 1.0f));
            f32(0x3CE4BC) = max(0.0f, min(r166, 1.0f));
            int32_t v182 = i32(v175 + 0x54);
            f32(v45 + 0x34) = max(0.02f, r169);
            f32(v45 + 0x40) = max(0.02f, r171);
            f32(v45 + 0x4C) = max(0.02f, r172);
            if (call_at(v182, 0x183558, v45, 0x3D0000) != 0) i32(v45 + 0x6C) = 0;
            int32_t v187 = i32(v45 + 0x68);
            i32(frame.sp + 0x70) = v12 + 1;
            call(f_003352C8, 0x18358C, v187, i32(v45 + 8));
            uint64_t v204 = u64(0x3F9700);
            u64(frame.sp) = u64(0x3F96F8);
            u64(frame.sp + 8) = v204;
            uint64_t v208 = u64(0x3F9750);
            u64(frame.sp + 0x10) = u64(0x3F9748);
            u64(frame.sp + 0x18) = v208;
            i32(frame.sp + 0xBC) = v45 + 0xC8;
            i32(frame.sp + 0xC8) = v45 + 0xD8;
            i32(frame.sp + 0xD0) = v45 + 0xE8;
            i32(frame.sp + 0xDC) = v45 + 0xF8;
            i32(frame.sp + 0x74) = v45 + 0x248;
            i32(frame.sp + 0x7C) = v45 + 0x258;
            i32(frame.sp + 0x84) = v45 + 0x268;
            i32(frame.sp + 0x8C) = v45 + 0x278;
            i32(frame.sp + 0xB0) = v45 + 0xB8;
            i32(frame.sp + 0xE4) = v45 + 0x108;
            i32(frame.sp + 0x6C) = v45 + 0x118;
            i32(frame.sp + 0x90) = v45 + 0x158;
            i32(frame.sp + 0x80) = v45 + 0x138;
            i32(frame.sp + 0x88) = v45 + 0x148;
            i32(frame.sp + 0x94) = v45 + 0x168;
            i32(frame.sp + 0x98) = v45 + 0x178;
            i32(frame.sp + 0x78) = v45 + 0x128;
            i32(frame.sp + 0x9C) = v45 + 0x1A8;
            i32(frame.sp + 0xA0) = v45 + 0x1B8;
            i32(frame.sp + 0xA8) = v45 + 0x1C8;
            i32(frame.sp + 0xC0) = v45 + 0x30C;
            i32(frame.sp + 0xB4) = v45 + 0x308;
            i32(frame.sp + 0xAC) = v45 + 0x1D8;
            i32(frame.sp + 0xB8) = v45 + 0x1E8;
            i32(frame.sp + 0xC4) = v45 + 0x1F8;
            i32(frame.sp + 0xCC) = v45 + 0x208;
            i32(frame.sp + 0xD8) = v45 + 0x218;
            i32(frame.sp + 0xE0) = v45 + 0x228;
            i32(frame.sp + 0x68) = v45 + 0x238;
            call(f_001AA1D0, 0x1836E0, i32(frame.sp), i32(i32(frame.sp + 0xA4)), i32(v45 + 0x314));
            call(f_001AA408, 0x1836F4, v45 + 0x288, i32(frame.sp), i32(v45 + 0x314));
            call(f_001AA1D0, 0x183708, i32(frame.sp + 4), i32(i32(frame.sp + 0xA4) + 4), i32(v45 + 0x314));
            call(f_001AA408, 0x18371C, v45 + 0x298, i32(frame.sp + 4), i32(v45 + 0x314));
            call(f_001AA1D0, 0x183730, i32(frame.sp + 8), i32(i32(frame.sp + 0xA4) + 8), i32(v45 + 0x314));
            call(f_001AA408, 0x183744, v45 + 0x2A8, i32(frame.sp + 8), i32(v45 + 0x314));
            call(f_001AA1D0, 0x183758, i32(frame.sp + 0xC), i32(i32(frame.sp + 0xA4) + 0xC), i32(v45 + 0x314));
            call(f_001AA408, 0x183768, v45 + 0x2B8, i32(frame.sp + 0xC), i32(v45 + 0x314));
            call(f_001AA408, 0x183784, v45 + 0x78, 0x3F9758 /* "steer_left" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183798, v45 + 0x88, 0x3F9768 /* "steer_right" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1837AC, v45 + 0x188, 0x3F9778 /* "steer2_left" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1837C0, v45 + 0x198, 0x3F9788 /* "steer2_right" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1837D4, v45 + 0x98, 0x3F9798 /* "throttle" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1837E8, v45 + 0xA8, 0x3F97A8 /* "braking" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1837FC, i32(frame.sp + 0xBC), 0x3F97B0 /* "dig_throttle" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183810, i32(frame.sp + 0xC8), 0x3F97C0 /* "dig_braking" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183824, i32(frame.sp + 0xD0), 0x3F97D0 /* "throttle2" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183838, i32(frame.sp + 0xDC), 0x3F97E0 /* "braking2" */, i32(v45 + 0x314));
            call(f_001AA408, 0x18384C, i32(frame.sp + 0x74), 0x3F97F0 /* "view" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183860, i32(frame.sp + 0x7C), 0x3F97F8 /* "race_info" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183874, i32(frame.sp + 0x84), 0x3F9808 /* "car_info" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183888, i32(frame.sp + 0x8C), 0x3F9818 /* "mirror_control" */, i32(v45 + 0x314));
            call(f_001AA408, 0x18389C, i32(frame.sp + 0xB0), 0x3F9828 /* "e_brake" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1838B0, i32(frame.sp + 0xE4), 0x3F9830 /* "reverse" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1838C4, i32(frame.sp + 0x6C), 0x3F9838 /* "alt_reverse" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1838D8, i32(frame.sp + 0x90), 0x3F9848 /* "clutch" */, i32(v45 + 0x314));
            call(f_001AA408, 0x1838EC, i32(frame.sp + 0x80), 0x3F9850 /* "upshift" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183900, i32(frame.sp + 0x88), 0x3F9858 /* "downshift" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183914, i32(frame.sp + 0x94), 0x3F9868 /* "help" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183928, i32(frame.sp + 0x98), 0x3F9870 /* "airlift" */, i32(v45 + 0x314));
            call(f_001AA408, 0x18393C, i32(frame.sp + 0x78), 0x3F9878 /* "horn" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183950, i32(frame.sp + 0x9C), 0x3F9880 /* "look_left" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183964, i32(frame.sp + 0xA0), 0x3F9890 /* "look_right" */, i32(v45 + 0x314));
            call(f_001AA408, 0x183978, i32(frame.sp + 0xA8), 0x3F98A0 /* "look_back" */, i32(v45 + 0x314));
            call(f_00137940, 0x183990, i32(v45 + 0x314), 0x3F98B0 /* "ff_deadband_width" */, 0x3CE4C0);
            call(f_00137940, 0x1839A8, i32(v45 + 0x314), 0x3F98C8 /* "ff_torque_gain" */, 0x3CE4C4);
            call(f_00137940, 0x1839C0, i32(v45 + 0x314), 0x3F98D8 /* "ff_inband_damping" */, 0x3CE4C8);
            call(f_00137940, 0x1839D8, i32(v45 + 0x314), 0x3F98F0 /* "ff_outband_damping" */, 0x3CE4CC);
            call(f_00137940, 0x1839F0, i32(v45 + 0x314), 0x3F9908 /* "ff_inband_spring" */, 0x3CE4D0);
            call(f_00137940, 0x183A08, i32(v45 + 0x314), 0x3F9920 /* "ff_outband_spring" */, 0x3CE4D4);
            i32(v45 + 0x2FC) = 0;
            call(f_00137750, 0x183A20, i32(v45 + 0x314), 0x3F9698 /* "free_shift" */, i32(frame.sp + 0x64));
            i32(v45 + 0x30C) = 0;
            int32_t v534 = i32(frame.sp + 0xC0);
            i32(v45 + 0x308) = 1;
            call(f_00137750, 0x183A40, i32(v45 + 0x314), 0x3F9938 /* "digital_braking" */, v534);
            call(f_00137750, 0x183A54, i32(v45 + 0x314), 0x3F9948 /* "digital_throttle" */, i32(frame.sp + 0xB4));
            int32_t v547 = i32(v45 + 0x314);
            i32(frame.sp + 0x60) = 0;
            call(f_00137750, 0x183A68, v547, 0x3F9960 /* "has_pedals" */, i32(frame.sp + 0xD4));
            if (i32(frame.sp + 0x60) != 0) {
                call(f_00331E48, 0x183A7C, 0x3F9960 /* "has_pedals" */);
                i32(v45 + 0x30C) = 0;
                i32(v45 + 0x308) = 0;
            }
            int32_t v561 = 0;
            call(f_001A9EA8, 0x183A98, i32(frame.sp + 0xAC), 0x3F9970 /* "Button 6" */);
            call(f_001A9EA8, 0x183AA8, i32(frame.sp + 0xB8), 0x3F9980 /* "Button 7" */);
            call(f_001A9EA8, 0x183AB8, i32(frame.sp + 0xC4), 0x3F9990 /* "Button 1" */);
            call(f_001A9EA8, 0x183AC8, i32(frame.sp + 0xCC), 0x3F99A0 /* "Button 2" */);
            call(f_001A9EA8, 0x183AD8, i32(frame.sp + 0xD8), 0x3F9708 /* "POV Front" */);
            call(f_001A9EA8, 0x183AE8, i32(frame.sp + 0xE0), 0x3F9728 /* "POV Left" */);
            call(f_001A9EA8, 0x183AF8, i32(frame.sp + 0x68), 0x3F9738 /* "POV Right" */);
            int32_t v601 = 1;
            for (;;) {
                call(f_003A7068, 0x183B14, frame.sp + 0x20, 0x3F99B0 /* "free_g%d" */, v601);
                int32_t v609 = v561 * 0x10;
                v561 = v601;
                call(f_001AA408, 0x183B30, v45 + v609 + 0x1D8, frame.sp + 0x20, i32(v45 + 0x314));
                v601 = v561 + 1;
                if (v561 >= 6) {
                    call(f_001AA408, 0x183B50, i32(frame.sp + 0x68), 0x3F99C0 /* "free_reverse" */, i32(v45 + 0x314));
                    int32_t v625 = i32(v45 + 8);
                    i32(v45 + 0x1CC) = v625;
                    i32(v45 + 0x7C) = v625;
                    i32(v45 + 0x8C) = v625;
                    i32(v45 + 0x18C) = v625;
                    i32(v45 + 0x19C) = v625;
                    i32(v45 + 0x9C) = v625;
                    i32(v45 + 0xAC) = v625;
                    i32(v45 + 0xBC) = v625;
                    i32(v45 + 0xEC) = v625;
                    i32(v45 + 0xFC) = v625;
                    i32(v45 + 0xCC) = v625;
                    i32(v45 + 0xDC) = v625;
                    i32(v45 + 0x10C) = v625;
                    i32(v45 + 0x11C) = v625;
                    i32(v45 + 0x13C) = v625;
                    i32(v45 + 0x14C) = v625;
                    i32(v45 + 0x15C) = v625;
                    i32(v45 + 0x12C) = v625;
                    i32(v45 + 0x17C) = v625;
                    i32(v45 + 0x24C) = v625;
                    i32(v45 + 0x25C) = v625;
                    i32(v45 + 0x26C) = v625;
                    i32(v45 + 0x27C) = v625;
                    i32(v45 + 0x16C) = v625;
                    i32(v45 + 0x1AC) = v625;
                    i32(v45 + 0x1BC) = v625;
                    i32(v45 + 0x2BC) = v625;
                    i32(v45 + 0x28C) = v625;
                    i32(v45 + 0x2AC) = v625;
                    i32(v45 + 0x29C) = v625;
                    break;
                }
            }
        }
        v12 = i32(frame.sp + 0x70);
        v627 = v12 < 4;
        if (v627 == 0) return ret(v627);
    }
}
DECOMP_PORT(001832A8, kDiffNoResult)

static void decomp_00183C28(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v9 = self * 4;
    if (i32(v9 + 0x44AD60) == 0) {
        int32_t v22 = call(f_0012E870, 0x183C7C, 0x31C, 0x3F9A50 /* "DriverInterface" */);
        i32(v22 + 0x84) = 0;
        i32(v22 + 0x7C) = 0;
        i32(v22 + 0x94) = 0;
        i32(v22 + 0x8C) = 0;
        i32(v22 + 0xA4) = 0;
        i32(v22 + 0x9C) = 0;
        i32(v22 + 0xB4) = 0;
        i32(v22 + 0xAC) = 0;
        i32(v22 + 0xC4) = 0;
        i32(v22 + 0xBC) = 0;
        i32(v22 + 0xD4) = 0;
        i32(v22 + 0xCC) = 0;
        i32(v22 + 0xE4) = 0;
        i32(v22 + 0xDC) = 0;
        i32(v22 + 0xF4) = 0;
        i32(v22 + 0xEC) = 0;
        i32(v22 + 0x104) = 0;
        i32(v22 + 0xFC) = 0;
        i32(v22 + 0x114) = 0;
        i32(v22 + 0x10C) = 0;
        i32(v22 + 0x124) = 0;
        i32(v22 + 0x11C) = 0;
        i32(v22 + 0x134) = 0;
        i32(v22 + 0x12C) = 0;
        i32(v22 + 0x144) = 0;
        i32(v22 + 0x13C) = 0;
        i32(v22 + 0x154) = 0;
        i32(v22 + 0x14C) = 0;
        i32(v22 + 0x164) = 0;
        i32(v22 + 0x15C) = 0;
        i32(v22) = 0x3F9A60;
        i32(v22 + 0x174) = 0;
        i32(v22 + 0x16C) = 0;
        i32(v22 + 0x17C) = 0;
        i32(v22 + 0x184) = 0;
        i32(v22 + 0x194) = 0;
        i32(v22 + 0x18C) = 0;
        i32(v22 + 0x1A4) = 0;
        i32(v22 + 0x19C) = 0;
        i32(v22 + 0x1B4) = 0;
        i32(v22 + 0x1AC) = 0;
        i32(v22 + 0x1C4) = 0;
        i32(v22 + 0x1BC) = 0;
        i32(v22 + 0x1D4) = 0;
        i32(v22 + 0x1CC) = 0;
        i32(v22 + 0x1DC) = 0;
        i32(v22 + 0x1E4) = 0;
        i32(v22 + 0x1F4) = 0;
        i32(v22 + 0x1EC) = 0;
        i32(v22 + 0x204) = 0;
        i32(v22 + 0x1FC) = 0;
        i32(v22 + 0x214) = 0;
        i32(v22 + 0x20C) = 0;
        i32(v22 + 0x224) = 0;
        i32(v22 + 0x21C) = 0;
        i32(v22 + 0x234) = 0;
        i32(v22 + 0x22C) = 0;
        i32(v22 + 0x23C) = 0;
        i32(v22 + 0x244) = 0;
        i32(v22 + 0x254) = 0;
        i32(v22 + 0x24C) = 0;
        i32(v22 + 0x264) = 0;
        i32(v22 + 0x25C) = 0;
        i32(v22 + 0x274) = 0;
        i32(v22 + 0x26C) = 0;
        i32(v22 + 0x284) = 0;
        i32(v22 + 0x27C) = 0;
        i32(v22 + 0x28C) = 0;
        i32(v22 + 0x294) = 0;
        i32(v22 + 0x2A4) = 0;
        i32(v22 + 0x29C) = 0;
        i32(v22 + 0x2B4) = 0;
        i32(v22 + 0x2AC) = 0;
        i32(v22 + 0x2C4) = 0;
        i32(v22 + 0x2BC) = 0;
        i32(v22 + 4) = self;
        i32(v22 + 8) = call(f_0013D3C8, 0x183E54, self);
        i32(v22 + 0x318) = 0;
        int32_t v73 = 0x11;
        if (call(f_002DE250, 0x183E60) == 0) v73 = self + 0xD;
        i32(v22 + 0x310) = v73;
        i32(v22 + 0x314) = i32(v22 + 8) + 8;
        f32(v22 + 0x4C) = 1.0f;
        f32(v22 + 0x48) = 0.1f;
        f32(v22 + 0x6C) = 1.0f;
        f32(v22 + 0x34) = 1.0f;
        f32(v22 + 0x30) = 0.1f;
        f32(v22 + 0x38) = 0.1f;
        f32(v22 + 0x40) = 1.0f;
        f32(v22 + 0x3C) = 0.1f;
        f32(v22 + 0x44) = 0.1f;
        i32(v22 + 0x2F4) = 0;
        i32(v22 + 0x64) = 0;
        i32(v22 + 0x68) = 0;
        i32(v22 + 0x2C) = 0;
        i32(v22 + 0x50) = 0;
        i32(v22 + 0x54) = 0;
        i32(v22 + 0xC) = 0;
        i32(v22 + 0x10) = 0;
        i32(v22 + 0x14) = 0;
        i32(v22 + 0x20) = 0;
        i32(v22 + 0x18) = 0;
        i32(v22 + 0x24) = 0;
        i32(v22 + 0x1C) = 0;
        i32(v22 + 0x28) = 0;
        i32(v22 + 0x58) = 0;
        i32(v22 + 0x74) = 0;
        i32(v22 + 0x5C) = 0;
        i32(v22 + 0x60) = 0;
        i32(v22 + 0x2D0) = 0;
        i32(v22 + 0x2CC) = 0;
        i32(v22 + 0x2C8) = 0;
        i32(v22 + 0x2DC) = 0;
        i32(v22 + 0x2D8) = 0;
        i32(v22 + 0x2D4) = 0;
        i32(v22 + 0x2E4) = 0;
        i32(v22 + 0x2E0) = 0;
        i32(v22 + 0x2E8) = 0;
        i32(v22 + 0x2F0) = 0;
        i32(v22 + 0x2F8) = 0;
        i32(v22 + 0x2FC) = 0;
        i32(v22 + 0x300) = 0;
        i32(v22 + 0x304) = 0;
        call(f_001846C0, 0x183F40, v22);
        i32(v9 + 0x44AD60) = v22;
    }
    return ret(i32(v9 + 0x44AD60));
}
DECOMP_PORT(00183C28, 0)

static void decomp_00183F78(void) {
    Frame frame(0x10);
    call(f_00119290, 0x183F8C, 0x44AD58);
    Num r10 = f32(0x3F0FF4);
    f32(0x44AD50) = r10;
    f32(0x44AD54) = r10;
    return ret_f(r10, 0x450000);
}
DECOMP_PORT(00183F78, kDiffFloatRet)

static void decomp_00183FB0(void) {
    Frame frame(0x30);
    call(f_003352C8, 0x183FD4, 0, 0);
    int32_t v12 = i32(0x44AD60);
    if (v12 != 0) {
        call_at(i32(i32(v12) + 0x70), 0x183FF0, v12, 3);
        i32(0x44AD60) = 0;
    }
    call(f_003352C8, 0x184000, 0, 1);
    int32_t v25 = i32(0x44AD64);
    if (v25 != 0) {
        call_at(i32(i32(v25) + 0x70), 0x18401C, v25, 3);
        i32(0x44AD64) = 0;
    }
    call(f_003352C8, 0x18402C, 0, 2);
    int32_t v38 = i32(0x44AD68);
    if (v38 != 0) {
        call_at(i32(i32(v38) + 0x70), 0x184048, v38, 3);
        i32(0x44AD68) = 0;
    }
    call(f_003352C8, 0x184058, 0, 3);
    int32_t v51 = i32(0x44AD6C);
    if (v51 != 0) {
        call_at(i32(i32(v51) + 0x70), 0x184074, v51, 3);
        i32(0x44AD6C) = 0;
    }
    i32(0x3CE4D8) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00183FB0, kDiffNoResult)
