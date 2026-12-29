// One physics step of every car: springs, tyres, drive, brakes and the forces of what it touches.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0017AF80(void), f_0017CA38(void), f_0018B728(void), f_00190DD8(void), f_001951F0(void), f_001AE940(void), f_001DE7B0(void);
void f_001E0660(void), f_001E0668(void), f_001E9938(void), f_001F0D78(void), f_0039C528(void), f_0039C750(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_00187BE8(void) {
    Frame frame(0x270);
    int32_t v514;
    Num r516;
    int32_t v517;
    int32_t v27;
    Num r546;
    Num r547;
    Num r548;
    Num r549;
    Num r551;
    Num r554;
    Num r557;
    int32_t v50;
    int32_t v52;
    int32_t v564;
    int32_t v55;
    int32_t i;
    int32_t v569;
    int32_t v571;
    int32_t v60;
    Num r572;
    Num r578;
    int32_t v579;
    Num r581;
    int32_t v70;
    Num r587;
    R128 v78;
    Num r591;
    Num r81;
    Num r82;
    Num r83;
    Num r84;
    Num r85;
    Num r594;
    Num r88;
    int32_t v600;
    Num r94;
    Num r607;
    Num r96;
    Num r98;
    Num r610;
    Num r617;
    int32_t v107;
    int32_t v621;
    int32_t v110;
    int32_t v623;
    Num r629;
    int32_t v635;
    Num r637;
    Num r639;
    Num r641;
    Num r642;
    int32_t v643;
    int32_t v136;
    Num r648;
    int32_t v138;
    Num r649;
    Num r659;
    Num r662;
    Num r151;
    Num r152;
    int32_t v153;
    Num r154;
    Num r155;
    Num r663;
    Num r664;
    int32_t v158;
    Num r667;
    Num r669;
    Num r671;
    int32_t v673;
    Num r163;
    Num r164;
    Num r165;
    Num r678;
    int32_t v167;
    Num r680;
    Num r685;
    int32_t v181;
    Num r695;
    Num r698;
    Num r189;
    Num r702;
    Num r704;
    Num r708;
    Num r214;
    Num r227;
    Num r229;
    Num r230;
    Num r231;
    Num r744;
    Num r747;
    int32_t v238;
    int32_t v241;
    int32_t v242;
    R128 v251;
    Num r770;
    int32_t v262;
    int32_t v271;
    int32_t v273;
    int32_t v274;
    Num r788;
    Num r277;
    int32_t v280;
    Num r286;
    Num r804;
    Num r805;
    Num r811;
    Num r816;
    R128 v306;
    Num r307;
    Num r818;
    int32_t v827;
    int32_t v834;
    int32_t v350;
    int32_t v352;
    Num r354;
    Num r355;
    Num r356;
    Num r359;
    Num r360;
    Num r361;
    Num r364;
    Num r365;
    Num r366;
    Num r369;
    Num r370;
    Num r371;
    Num r374;
    Num r375;
    Num r376;
    Num r379;
    Num r380;
    Num r381;
    Num r384;
    Num r385;
    Num r386;
    Num r389;
    Num r390;
    Num r391;
    Num r392;
    Num r394;
    Num r396;
    Num r397;
    Num r399;
    Num r400;
    Num r401;
    Num r402;
    Num r408;
    int32_t v417;
    int32_t v418;
    Num r420;
    int32_t v428;
    int32_t v431;
    Num r433;
    int32_t v456;
    Num r459;
    Num r460;
    Num r468;
    Num r469;
    int32_t v474;
    int32_t v475;
    Num r478;
    Num r479;
    Num r480;
    Num r485;
    Num r486;
    Num r487;
    int32_t v493;
    Num r499;
    R128 v501;
    int32_t v504;
    int32_t v505;
    call(f_00190DD8, 0x187C30);
    if (call(f_001F0D78, 0x187C38) == 0) call(f_001951F0, 0x187C48);
    v27 = 0;
    call(f_001E9938, 0x187C50);
    i32(frame.sp + 0x120) = 0;
    call(f_001E0668, 0x187C6C, frame.sp + 0x110, frame.sp + 0x114, frame.sp + 0x118, frame.sp + 0x11C, frame.sp + 0x120);
    if (i32(frame.sp + 0x120) > 0) {
        for (;;) {
            v50 = i32(v27 * 4 + 0xA7000);
            v52 = i32(frame.sp + 0x110);
            i32(v50 + 0x1D8) = 1;
            v55 = v52 + v27 * 0xB0;
            if (f32(v50 + 0x74) < 0.0f) {
                i = 0;
                if (i32(v50 + 0xBC) > 0) {
                    i32(frame.sp + 0x154) = v27 + 1;
                    v60 = i * 4;
                    for (;;) {
                        ++i;
                        call(f_001AE940, 0x187CEC, i32(v50 + v60 + 0x9C), v50);
                        v60 = i * 4;
                        if (i >= i32(v50 + 0xBC)) {
                            v70 = v50;
                            goto L187D10;
                        }
                    }
                }
            }
            i32(frame.sp + 0x154) = v27 + 1;
            v70 = v50;
L187D10:
            call(f_0017CA38, 0x187D1C, v70, frame.sp, frame.sp + 0x10);
            if (i32(v50 + 0x1C00) == 0) {
                v78 = q128(v55 + 0x90);
            } else {
                i32(frame.sp) = 0;
                i32(frame.sp + 4) = 0;
                i32(frame.sp + 8) = 0;
                i32(frame.sp + 0x10) = 0;
                i32(frame.sp + 0x14) = 0;
                i32(frame.sp + 0x18) = 0;
                v78 = q128(v55 + 0x90);
            }
            q128(frame.sp + 0x40) = v78;
            r81 = f32(frame.sp + 0x40);
            r82 = f32(frame.sp + 0x44);
            r83 = f32(frame.sp + 0x48);
            r84 = r81 + f32(frame.sp);
            f32(frame.sp + 0x20) = r81;
            r85 = r82 + f32(frame.sp + 4);
            f32(frame.sp + 0x24) = r82;
            f32(frame.sp + 0x28) = r83;
            r88 = r83 + f32(frame.sp + 8);
            q128(frame.sp + 0x40) = q128(v55 + 0xA0);
            r94 = f32(frame.sp + 0x40) + f32(frame.sp + 0x10);
            r96 = f32(frame.sp + 0x44) + f32(frame.sp + 0x14);
            r98 = f32(frame.sp + 0x48) + f32(frame.sp + 0x18);
            v27 = i32(frame.sp + 0x154);
            v107 = i32(frame.sp + 0x120);
            q128(v55 + 0x90) = low_halves(bits_of(r88), low_words(bits_of(r85), bits_of(r84)));
            q128(v55 + 0xA0) = low_halves(bits_of(r98), low_words(bits_of(r96), bits_of(r94)));
            f32(frame.sp + 0x20) = r84;
            f32(frame.sp + 0x24) = r85;
            f32(frame.sp + 0x28) = r88;
            f32(frame.sp + 0x30) = r94;
            f32(frame.sp + 0x34) = r96;
            f32(frame.sp + 0x38) = r98;
            if (v27 >= v107) break;
        }
    }
    v110 = 0;
    call(f_001DE7B0, 0x187E10);
    if (i32(frame.sp + 0x120) > 0) {
        i32(frame.sp + 0x138) = frame.sp + 0xC;
        i32(frame.sp + 0x13C) = frame.sp + 0x18;
        i32(frame.sp + 0x140) = frame.sp + 0x30;
        i32(frame.sp + 0x144) = frame.sp + 0x40;
        i32(frame.sp + 0x148) = frame.sp + 0x50;
        i32(frame.sp + 0x150) = frame.sp + 0x70;
        i32(frame.sp + 0x14C) = frame.sp + 0x60;
        i32(frame.sp + 0x158) = frame.sp + 0x80;
        i32(frame.sp + 0x15C) = frame.sp + 0xD0;
        for (;;) {
            v136 = i32(v110 * 4 + 0xA7000);
            v138 = i32(frame.sp + 0x118) + v110 * 0x180;
            q128(frame.sp + 0x20) = q128(v138 + 0xB0);
            r151 = f32(frame.sp + 0x28);
            r152 = f32(frame.sp + 0x20);
            v153 = i32(frame.sp + 0x110) + v110 * 0xB0;
            r154 = f32(frame.sp + 0x24);
            r155 = f32(frame.sp + 0x2C);
            f32(frame.sp + 0x18) = r151;
            f32(frame.sp + 8) = r151;
            f32(frame.sp + 0xC) = r155;
            f32(frame.sp + 0x10) = r152;
            f32(frame.sp + 0x14) = r154;
            f32(frame.sp) = r152;
            f32(frame.sp + 4) = r154;
            v158 = i32(frame.sp + 0x114) + v110 * 0x1F0;
            r163 = max(0.0f, min(1.0f - f32(v136 + 0x1B64), 1.0f)) * 3.0f + 1.0f;
            r164 = r155 * r163;
            r165 = r151 * r163;
            f32(frame.sp + 0x1C) = r164;
            f32(frame.sp + 0x18) = r165;
            f32(frame.sp + 8) = r165;
            v167 = i32(v136 + 0x1C04);
            f32(frame.sp + 0xC) = r164;
            q128(v138 + 0xA0) = q128(frame.sp + 0x10);
            if (v167 >= 0) {
                v181 = v167 * 4;
                r189 = f32(v167 * 0x54 + v136 + 0x1A08);
                call(f_003A5FD0, 0x187F84, frame.sp, 0, 0x10);
                call(f_003A5FD0, 0x187F98, frame.sp + 0x10, 0, 0x10);
                f32(frame.sp + v181) = r189 * (r189 - 6.2831855f) * ((r189 - 3.1415927f) * 0.09829f) * 0.087266475f;
                r214 = call_f(f_0039C750, 0x187FD0, Num(r189 + 1.5707964f), Num(6.2831855f));
                f32(frame.sp + v181 + 0x10) = -(r214 * (r214 - 6.2831855f) * ((r214 - 3.1415927f) * 0.09829f)) * 0.087266475f;
                f32(frame.sp + 0x20) = f32(frame.sp);
                f32(frame.sp + 0x24) = f32(frame.sp + 4);
                f32(frame.sp + 0x28) = f32(frame.sp + 8);
                f32(frame.sp + 0x2C) = f32(frame.sp + 0xC);
                r227 = f32(frame.sp + 0x10);
                r229 = f32(frame.sp + 0x14);
                r230 = f32(frame.sp + 0x18);
                r231 = f32(frame.sp + 0x1C);
                q128(v138 + 0x110) = q128(frame.sp + 0x20);
                f32(frame.sp + 0x20) = r227;
                f32(frame.sp + 0x24) = r229;
                f32(frame.sp + 0x28) = r230;
                f32(frame.sp + 0x2C) = r231;
                q128(v138 + 0x120) = q128(frame.sp + 0x20);
            }
            v238 = i32(v136 + 0xC);
            i32(frame.sp + 0x128) = 0;
            v241 = i32(frame.sp + 0x11C) + v110 * 0x14;
            i32(frame.sp + 0x124) = v241;
            if (v238 == 0x50434152) {
                v242 = i32(v136 + 0x1C1C);
                i32(frame.sp + 0x128) = (call_at(i32(i32(v242) + 0x1C), 0x188080, v242, v241) & 0x20) != 0;
            }
            v251 = q128(v153);
            i32(frame.sp + 0x130) = v136 + 0x64;
            q128(frame.sp + 0x30) = v251;
            v262 = v158;
            f32(frame.sp + 0x24) = f32(frame.sp + 0x30);
            f32(frame.sp + 0x28) = f32(frame.sp + 0x34);
            f32(frame.sp + 0x2C) = f32(frame.sp + 0x38);
            i32(frame.sp + 0x154) = v110 + 1;
            i32(frame.sp + 0x168) = i32(frame.sp + 0x158);
            i32(frame.sp + 0x16C) = i32(frame.sp + 0x14C);
            i32(frame.sp + 0x164) = v138;
            i32(frame.sp + 0x12C) = 0;
            i32(frame.sp + 0x160) = i32(frame.sp + 0x15C);
            q128(frame.sp + 0x30) = q128(v153 + 0x10);
            f32(frame.sp) = f32(frame.sp + 0x30);
            f32(frame.sp + 4) = f32(frame.sp + 0x34);
            f32(frame.sp + 8) = f32(frame.sp + 0x38);
            i32(frame.sp + 0x170) = i32(frame.sp + 0x150);
            i32(frame.sp + 0x174) = i32(frame.sp + 0x148);
            v271 = i32(frame.sp + 0x144);
            v273 = i32(frame.sp + 0x140);
            q128(frame.sp + 0x30) = q128(v153 + 0x20);
            v274 = i32(frame.sp + 0x138);
            r277 = f32(frame.sp + 0x38);
            f32(frame.sp + 0xC) = f32(frame.sp + 0x30);
            f32(v274 + 4) = f32(frame.sp + 0x34);
            f32(v274 + 8) = r277;
            v280 = i32(frame.sp + 0x13C);
            q128(frame.sp + 0x30) = q128(v153 + 0x30);
            r286 = f32(frame.sp + 0x38);
            f32(frame.sp + 0x18) = f32(frame.sp + 0x30);
            f32(v280 + 4) = f32(frame.sp + 0x34);
            f32(v280 + 8) = r286;
            i32(frame.sp + 0x180) = 0;
            i32(frame.sp + 0x190) = 0;
            call(f_0017AF80, 0x18818C, v136, frame.sp);
            i16(v136 + 0x94) = u16(i32(frame.sp + 0x124));
            v306 = q128(v153 + 0x50);
            i32(frame.sp + 0x134) = v136 + 0x7C;
            q128(frame.sp + 0x60) = v306;
            r307 = f32(frame.sp + 0x60);
            f32(frame.sp + 0x34) = f32(frame.sp + 0x64);
            f32(frame.sp + 0x38) = f32(frame.sp + 0x68);
            f32(frame.sp + 0x30) = r307;
            q128(frame.sp + 0x60) = q128(v153 + 0x60);
            f32(frame.sp + 0x50) = f32(frame.sp + 0x60);
            f32(frame.sp + 0x54) = f32(frame.sp + 0x64);
            f32(frame.sp + 0x58) = f32(frame.sp + 0x68);
            f32(v136 + 0x158) = r307 * 59.94f;
            f32(v136 + 0x15C) = f32(frame.sp + 0x34) * 59.94f;
            f32(v136 + 0x160) = f32(frame.sp + 0x38) * 59.94f;
            f32(v136 + 0x164) = f32(frame.sp + 0x50) * 59.94f;
            f32(v136 + 0x168) = f32(frame.sp + 0x54) * 59.94f;
            f32(v136 + 0x16C) = f32(frame.sp + 0x58) * 59.94f;
            f32(v136 + 0x158) = f32(v136 + 0x158) + f32(v136 + 0x104) * -59.94f;
            f32(v136 + 0x15C) = f32(v136 + 0x15C) + f32(v136 + 0x108) * -59.94f;
            f32(v136 + 0x160) = f32(v136 + 0x160) + f32(v136 + 0x10C) * -59.94f;
            f32(v136 + 0x164) = f32(v136 + 0x164) + f32(v136 + 0x110) * -59.94f;
            f32(v136 + 0x168) = f32(v136 + 0x168) + f32(v136 + 0x114) * -59.94f;
            f32(v136 + 0x16C) = f32(v136 + 0x16C) + f32(v136 + 0x118) * -59.94f;
            v350 = i32(frame.sp + 0x38);
            u64(v136 + 0x104) = u64(frame.sp + 0x30);
            i32(v136 + 0x10C) = v350;
            v352 = i32(frame.sp + 0x58);
            u64(v136 + 0x110) = u64(frame.sp + 0x50);
            i32(v136 + 0x118) = v352;
            q128(frame.sp + 0x80) = q128(v158 + 0x30);
            r354 = f32(frame.sp + 0x80);
            r355 = f32(frame.sp + 0x84);
            r356 = f32(frame.sp + 0x88);
            f32(frame.sp + 0x30) = r354;
            f32(frame.sp + 0x34) = r355;
            f32(frame.sp + 0x38) = r356;
            f32(frame.sp + 0x3C) = f32(frame.sp + 0x8C);
            f32(frame.sp + 0x70) = r354;
            f32(frame.sp + 0x74) = r355;
            f32(frame.sp + 0x78) = r356;
            q128(frame.sp + 0x60) = q128(v158 + 0x10);
            r359 = f32(frame.sp + 0x60);
            r360 = f32(frame.sp + 0x64);
            r361 = f32(frame.sp + 0x68);
            f32(frame.sp + 0x50) = r359;
            f32(frame.sp + 0x54) = r360;
            f32(frame.sp + 0x58) = r361;
            f32(frame.sp + 0x40) = r359;
            f32(frame.sp + 0x44) = r360;
            f32(frame.sp + 0x48) = r361;
            f32(frame.sp + 0x4C) = f32(frame.sp + 0x6C);
            q128(frame.sp + 0xA0) = q128(v158);
            r364 = f32(frame.sp + 0xA0);
            r365 = f32(frame.sp + 0xA4);
            r366 = f32(frame.sp + 0xA8);
            f32(frame.sp + 0x50) = r364;
            f32(frame.sp + 0x54) = r365;
            f32(frame.sp + 0x58) = r366;
            f32(frame.sp + 0x5C) = f32(frame.sp + 0xAC);
            f32(frame.sp + 0x90) = r364;
            f32(frame.sp + 0x94) = r365;
            f32(frame.sp + 0x98) = r366;
            q128(frame.sp + 0xC0) = q128(v138 + 0x100);
            r369 = f32(frame.sp + 0xC0);
            r370 = f32(frame.sp + 0xC8);
            r371 = f32(frame.sp + 0xC4);
            f32(frame.sp + 0x70) = r369;
            f32(frame.sp + 0x74) = r371;
            f32(frame.sp + 0x78) = r370;
            f32(frame.sp + 0xB0) = r369;
            f32(frame.sp + 0xB4) = r371;
            f32(frame.sp + 0xB8) = r370;
            f32(frame.sp + 0x7C) = f32(frame.sp + 0xCC);
            q128(frame.sp + 0xC0) = q128(v138 + 0x110);
            r374 = f32(frame.sp + 0xC0);
            r375 = f32(frame.sp + 0xC4);
            r376 = f32(frame.sp + 0xC8);
            f32(frame.sp + 0xB0) = r374;
            f32(frame.sp + 0xB4) = r375;
            f32(frame.sp + 0xB8) = r376;
            f32(frame.sp + 0x60) = r374;
            f32(frame.sp + 0x64) = r375;
            f32(frame.sp + 0x68) = r376;
            f32(frame.sp + 0x6C) = f32(frame.sp + 0xCC);
            q128(frame.sp + 0xC0) = q128(v138 + 0x120);
            r379 = f32(frame.sp + 0xC0);
            r380 = f32(frame.sp + 0xC4);
            r381 = f32(frame.sp + 0xC8);
            f32(frame.sp + 0x80) = r379;
            f32(frame.sp + 0x84) = r380;
            f32(frame.sp + 0x88) = r381;
            f32(frame.sp + 0x8C) = f32(frame.sp + 0xCC);
            f32(frame.sp + 0xB0) = r379;
            f32(frame.sp + 0xB4) = r380;
            f32(frame.sp + 0xB8) = r381;
            q128(frame.sp + 0xE0) = q128(v158 + 0x190);
            r384 = f32(frame.sp + 0xE0);
            r385 = f32(frame.sp + 0xE4);
            r386 = f32(frame.sp + 0xE8);
            f32(frame.sp + 0xD0) = r384;
            f32(frame.sp + 0xD4) = r385;
            f32(frame.sp + 0xD8) = r386;
            f32(frame.sp + 0xB0) = r384;
            f32(frame.sp + 0xB4) = r385;
            f32(frame.sp + 0xB8) = r386;
            f32(frame.sp + 0xBC) = f32(frame.sp + 0xEC);
            q128(frame.sp + 0xE0) = q128(v158 + 0x80);
            r389 = f32(frame.sp + 0xE0);
            r390 = f32(frame.sp + 0xE4);
            r391 = f32(frame.sp + 0xE8);
            r392 = r389 * 9.549295f;
            f32(frame.sp + 0xD0) = r389;
            f32(frame.sp + 0xD4) = r390;
            r394 = r392 * r392;
            f32(frame.sp + 0xD8) = r391;
            f32(frame.sp + 0xC4) = r390;
            f32(frame.sp + 0xC8) = r391;
            f32(frame.sp + 0xCC) = f32(frame.sp + 0xEC);
            f32(frame.sp + 0xC0) = r389;
            q128(frame.sp + 0x100) = q128(v138 + 0x70);
            r396 = f32(frame.sp + 0x100);
            r397 = f32(frame.sp + 0x104);
            f32(frame.sp + 0xD0) = r396;
            f32(frame.sp + 0xF0) = r396;
            r399 = f32(frame.sp + 0x108);
            f32(frame.sp + 0xDC) = f32(frame.sp + 0x10C);
            f32(frame.sp + 0xD4) = r397;
            f32(frame.sp + 0xD8) = r399;
            f32(frame.sp + 0xF4) = r397;
            f32(frame.sp + 0xF8) = r399;
            f32(v136 + 0x1B60) = r392;
            r400 = f32(v136 + 0x104);
            r401 = f32(v136 + 0x10C);
            r402 = f32(v136 + 0x108);
            r408 = f32(v136 + 0x1B80);
            f32(v136 + 0x1B64) = sqrt(r400 * r400 + r402 * r402 + r401 * r401);
            f32(v136 + 0x1B68) = r400 * f32(v136 + 0x7C) + f32(v136 + 0x108) * f32(v136 + 0x80) + f32(v136 + 0x10C) * f32(v136 + 0x84);
            f32(v136 + 0x1B5C) = f32(frame.sp + 0xC4);
            v417 = i32(frame.sp + 0x190);
            v418 = i32(frame.sp + 0x180);
            for (;;) {
                r420 = f32(v273);
                v428 = v418 * 4;
                v431 = v136 + v418 * 0x54 + 0x1A00;
                f32(v431 + 4) = r420 * 9.549295f;
                f32(v431) = r420;
                f32(v431 + 8) = f32(v271);
                r433 = f32(v271);
                i32(frame.sp + 0x180) = v418;
                i32(frame.sp + 0x190) = v417;
                f32(v271) = call_f(f_0039C750, 0x188588, Num(r433 + 6.2831855f), Num(6.2831855f));
                f32(v431 + 0xC) = f32(i32(frame.sp + 0x174));
                f32(v431 + 0x14) = call_f(f_0039C528, 0x1885B4, Num(f32(i32(frame.sp + 0x170)) * r408 + f32(i32(frame.sp + 0x16C))));
                v456 = 1;
                f32(v431 + 0x18) = f32(i32(frame.sp + 0x168));
                q128(frame.sp + 0xE0) = q128(v262 + 0x40);
                r459 = f32(frame.sp + 0xE4);
                r460 = f32(frame.sp + 0xE8);
                f32(v431 + 0x20) = f32(frame.sp + 0xE0);
                f32(v431 + 0x28) = r460;
                f32(v431 + 0x24) = r459;
                q128(frame.sp + 0xF0) = q128(v262 + 0xD0);
                f32(frame.sp + 0xE0) = f32(frame.sp + 0xF0);
                f32(frame.sp + 0xE4) = f32(frame.sp + 0xF4);
                f32(frame.sp + 0xE8) = f32(frame.sp + 0xF8);
                q128(frame.sp + 0xF0) = q128(i32(frame.sp + 0x164));
                r468 = f32(frame.sp + 0xF4);
                r469 = f32(frame.sp + 0xF8);
                f32(v431 + 0x2C) = f32(frame.sp + 0xF0);
                f32(v431 + 0x34) = r469;
                f32(v431 + 0x30) = r468;
                f32(v431 + 0x30) = f32(v431 + 0x30) - f32(i32(frame.sp + 0x160));
                v474 = i32(frame.sp + 0x130);
                v475 = i32(frame.sp + 0x134);
                r478 = f32(frame.sp + 0xE0);
                r479 = f32(frame.sp + 0xE4);
                r480 = f32(frame.sp + 0xE8);
                r485 = f32(v136 + 0x7C);
                r486 = f32(v475 + 8);
                r487 = f32(v475 + 4);
                f32(frame.sp + 0xF0) = r478 * f32(v136 + 0x64) + r479 * f32(v474 + 4) + r480 * f32(v474 + 8);
                f32(frame.sp + 0xF4) = r478 * r485 + r479 * r487 + r480 * r486;
                u64(v431 + 0x3C) = u64(frame.sp + 0xF0);
                v493 = i32(frame.sp + 0x180);
                v417 = i32(frame.sp + 0x190);
                if (!(0.01f < f32(frame.sp + 0xE4))) v456 = 0;
                i32(v431 + 0x1C) = v456;
                q128(frame.sp + 0xF0) = q128(v262 + 0x90);
                r499 = f32(frame.sp + 0xFC);
                if (!(10000.0f < r499)) {
                    v504 = i32(v431 + 0x50);
                } else {
                    v501 = q128(v262 + 0x90);
                    i32(frame.sp + 0xF0) = 0;
                    q128(frame.sp + 0x100) = v501;
                    q128(v262 + 0x90) = low_halves(v417, low_words(v417, v417));
                    i32(frame.sp + 0xF4) = 0;
                    i32(frame.sp + 0xF8) = 0;
                    v504 = i32(v431 + 0x50);
                }
                v505 = v504 & 0xD0;
                if (v456 == 0) {
                    i32(v431 + 0x48) = 0;
                } else {
                    v514 = i32(i32(frame.sp + 0x124) + v428 + 4);
                    i32(frame.sp + 0x12C) = i32(frame.sp + 0x12C) + 1;
                    r516 = max(bits(v417), r499 - 1.4f);
                    v517 = 1;
                    i32(v431 + 0x44) = v514;
                    f32(v431 + 0x48) = r516;
                    if (v514 != 0 && v514 != 5) {
                        if (v514 != 0x10) {
                            if (1.0f < r516) v505 |= 4;
                        } else {
                            v517 = 8;
                        }
                    } else {
                        v517 = 0;
                        if (2.5f < r516) {
                            if (!(1335.0f < f32(frame.sp + 0xE4))) {
                                i8(v431 + 0x4C) = v517;
                                goto L1887F0;
                            }
                            v505 |= 3;
                        }
                    }
                    i8(v431 + 0x4C) = v517;
                }
L1887F0:
                i32(v431 + 0x50) = v505;
                v418 = v493 + 1;
                v262 += 0x10;
                v271 += 4;
                i32(frame.sp + 0x160) = i32(frame.sp + 0x160) + 4;
                v273 += 4;
                i32(frame.sp + 0x164) = i32(frame.sp + 0x164) + 0x10;
                i32(frame.sp + 0x174) = i32(frame.sp + 0x174) + 4;
                i32(frame.sp + 0x168) = i32(frame.sp + 0x168) + 4;
                i32(frame.sp + 0x16C) = i32(frame.sp + 0x16C) + 4;
                i32(frame.sp + 0x170) = i32(frame.sp + 0x170) + 4;
                if (v418 >= 4) {
                    r546 = f32(frame.sp + 0x40);
                    r547 = f32(frame.sp + 0x44);
                    r548 = f32(frame.sp + 0x48);
                    r549 = f32(frame.sp + 0x4C);
                    i32(v136 + 0x1BB8) = i32(frame.sp + 0x12C);
                    f32(frame.sp + 0xE4) = r547;
                    f32(frame.sp + 0xE8) = r548;
                    f32(frame.sp + 0xEC) = r549;
                    f32(frame.sp + 0xE0) = r546;
                    r551 = f32(v136 + 0x1B80);
                    r554 = f32(v136 + 0x1B6C) - r551;
                    r557 = 0.25025028f;
                    q128(v158 + 0x10) = q128(frame.sp + 0xE0);
                    if (0.0f < r554 * r551) r557 = 0.12512514f;
                    v564 = i32(v136 + 0x1B90);
                    f32(v136 + 0x1B80) = r551 + max(-r557, min(r554, r557));
                    if (v564 != -10) {
                        i32(v136 + 0x1B9C) = v564;
                        v569 = v564;
                    } else {
                        v569 = i32(v136 + 0x1B9C);
                        if (v569 <= 0) {
                            v569 = 1;
                            i32(v136 + 0x1B94) = 1;
                            i32(v136 + 0x1B9C) = 1;
                        }
                    }
                    v571 = i32(v136 + 0x1B94);
                    if (v564 == -10) {
                        if (v571 == v569) {
                            if (v571 > 0) {
                                r572 = f32(v136 + 0x1B68);
                            } else {
                                v571 = 1;
                                v569 = 1;
                                i32(v136 + 0x1B9C) = 1;
                                r572 = f32(v136 + 0x1B68);
                            }
                            r578 = f32(v136 + 0x1B5C);
                            v579 = v136 + v571 * 0x10 + 0x404;
                            r581 = f32(v579 + 0xC);
                            r587 = f32(v136 + 0x1B70);
                            r591 = (f32(v579 + 8) - r581) * r587;
                            r594 = (r578 + (r572 * 1.12f - r578) * 0.15f) / f32(v136 + 0x40C);
                            if (v571 > 0) {
                                if (!(f32(v579 + 4) < r594)) {
                                    v600 = v571 < 2;
                                    if (r594 < r581 + r591) v571 = v600 == 0 ? v571 - 1 : v571;
                                } else {
                                    v571 += v571 < i32(v136 + 0x410);
                                }
                            }
                            i32(v136 + 0x1B94) = v571;
                            goto L1889F4;
                        }
                        r572 = f32(v136 + 0x1B68);
                    } else {
                        v571 = v564;
                        i32(v136 + 0x1B94) = v564;
                        r572 = f32(v136 + 0x1B68);
                    }
                    r578 = f32(v136 + 0x1B5C);
                    r587 = f32(v136 + 0x1B70);
L1889F4:
                    if (v571 == v569) {
                        r610 = f32(v136 + 0x1BB0);
                    } else {
                        if (v571 != i32(v136 + 0x1B98)) {
                            r607 = 0.5f;
                        } else {
                            r607 = 0.5f;
                            if (v571 < v569) r607 = 2.5f;
                        }
                        r610 = f32(v136 + 0x1BB0);
                        if (v571 > 0 && v569 > 0 && !(r607 < r610)) {
                            v571 = v569;
                            i32(v136 + 0x1B94) = v571;
                        }
                    }
                    f32(v136 + 0x1BB0) = r610 + 0.016683351f;
                    if (v569 == v571) {
                        i32(v136 + 0x1BAC) = 0;
                    } else {
                        r617 = f32(v136 + 0x1BAC) + 0.016683351f;
                        f32(v136 + 0x1BAC) = r617;
                        if (v571 > 0) {
                            if (v569 <= 0) {
                                i32(v136 + 0x1B98) = v569;
                                goto L188AA4;
                            }
                            v621 = v571 < 2;
                            if (!(0.25f < r617)) {
                                v623 = v569 < v571;
                                if (v621 == 0) {
                                    v623 = v569 < v571;
                                    if (v571 < v569) {
                                        r629 = r587 + 0.8f;
                                        goto L188B04;
                                    }
                                }
                                if (v623 == 0) {
                                    r629 = r587 + 0.0f;
                                    goto L188B04;
                                }
                                if (v569 == 0) {
                                    r629 = r587 + 0.0f;
                                    goto L188B04;
                                }
                                r629 = r587 + -1.0f;
                                goto L188B04;
                            }
                        }
                        i32(v136 + 0x1B98) = v569;
L188AA4:
                        i32(v136 + 0x1B9C) = v571;
                        i32(v136 + 0x1BAC) = 0;
                        i32(v136 + 0x1BB0) = 0;
                    }
                    r629 = r587 + 0.0f;
L188B04:
                    v635 = i32(v136 + 0x1BB8);
                    r637 = max(0.0f, min(r629, 1.0f));
                    r639 = f32(v136 + 0x404);
                    r641 = r637;
                    r642 = r637;
                    if (v571 == 0) {
                        r648 = 0.0f;
                    } else {
                        v643 = v571;
                        if (v571 < 0) v643 = 0 - v643;
                        r648 = f32(v136 + v643 * 0x10 + 0x404) * r639;
                    }
                    r649 = abs(r572);
                    if (v571 < 0) r648 *= -0.67f;
                    r659 = 0.0f;
                    r662 = 0.0f;
                    r663 = f32(v136 + 0x1B80);
                    r664 = 0.0f;
                    r667 = 0.0f;
                    r669 = 1.0f;
                    r671 = max(abs(r578) - r649 * 1.3f - 3.0f, 0.0f);
                    if (i32(frame.sp + 0x128) == 0) {
                        r678 = f32(v136 + 0x1B7C);
                        if (i32(v136 + 0x1BE4) != 0) r663 = max(-1.0f, min(r663 * 4.0f - f32(v136 + 0x114) * 0.4f, r669));
                    } else {
                        v673 = i32(0x3C4190);
                        if ((v673 & 1) != 0 && (v673 & 4) != 0) {
                            r669 = r662;
                            r678 = f32(v136 + 0x1B7C);
                        } else {
                            r680 = r669;
                            r685 = f32(v136 + 0x114);
                            r678 = f32(v136 + 0x1B7C);
                            r695 = r663 * f32(v136 + 0x484) * r572 * 0.33333334f - r685;
                            r698 = (r695 + r695) * max(r662, min(r572 * 0.022222223f, r680)) * (r680 - r678);
                            r669 = 0.0f;
                            if (!(r698 * r685 < r662)) {
                                r702 = -r698;
                                r669 = r659;
                                r667 = max(r702, r662);
                                r662 = max(r698, r662);
                            } else {
                                r702 = -r698;
                                r704 = min(r680, r671 + r671);
                                r659 = max(r698 + r698, r662);
                                r667 = max(r702 * r704, r662);
                                r664 = max(r702 + r702, r662);
                                r662 = max(r698 * r704, r662);
                            }
                            r708 = r702 * r685;
                            r663 += r698 * (max(0.0f, min(r708 + r708, 1.0f)) * 0.5f);
                        }
                    }
                    if (0.0f < r671 && v635 >= 3) r637 = min(1.0f - r669, r641);
                    r744 = f32(v136 + 0x1B78);
                    r747 = max((1800.0f - r392) * 0.0016666667f, r637);
                    if (f32(v136 + 0x408) < r392) r747 = 0.0f;
                    r770 = min(r744, max(0.0f, min((r392 - 1000.0f - r747 * 2000.0f) * 0.0005f, 1.0f)));
                    if (!(abs(f32(v136 + 0x1BAC)) <= 1.1920929e-07f)) r770 = 0.0f;
                    f32(v136 + 0x1B84) = r642;
                    f32(v136 + 0x1B88) = r770;
                    if (!(f32(v136 + 0x400) < r392)) {
                        r788 = f32(v136 + 0x3E4) * r394 + f32(v136 + 0x3E8) * r392 + f32(v136 + 0x3EC);
                    } else {
                        r788 = max(f32(v136 + 0x3D8) * r394 + f32(v136 + 0x3DC) * r392 + f32(v136 + 0x3E0) - max(r392 - f32(v136 + 0x3F4), 0.0f) * f32(v136 + 0x3F8), f32(v136 + 0x3FC));
                    }
                    r804 = max(52.359882f, f32(frame.sp + 0xC0));
                    r805 = r788 * r747 - f32(v136 + 0x3F0) * r392;
                    f32(frame.sp + 0xE0) = r804;
                    f32(frame.sp + 0xE4) = f32(frame.sp + 0xC4);
                    f32(frame.sp + 0xE8) = f32(frame.sp + 0xC8);
                    f32(frame.sp + 0xEC) = r805;
                    f32(frame.sp + 0xC0) = r804;
                    q128(v158 + 0x80) = q128(frame.sp + 0xE0);
                    r811 = 0.0f;
                    f32(frame.sp + 0xCC) = r805;
                    if (r392 < 9500.0f) r811 = r747;
                    f32(frame.sp + 0xE0) = r663;
                    f32(frame.sp + 0xE4) = r811;
                    f32(frame.sp + 0xE8) = r770;
                    f32(frame.sp + 0xEC) = r648;
                    v110 = i32(frame.sp + 0x154);
                    r816 = f32(v136 + 0x1B74);
                    r818 = max(r678 * 8.0f, r816);
                    q128(v158 + 0x190) = q128(frame.sp + 0xE0);
                    f32(frame.sp + 0xE0) = max(r816, r664);
                    f32(frame.sp + 0xE4) = max(r816, r659);
                    f32(frame.sp + 0xE8) = max(r818, r667);
                    f32(frame.sp + 0xEC) = max(r818, r662);
                    q128(v158 + 0x1A0) = q128(frame.sp + 0xE0);
                    call(f_0018B728, 0x188F28, v136);
                    v827 = i32(v136 + 0x260);
                    call_at(i32(i32(v827) + 0xC), 0x188F3C, v827);
                    v834 = i32(v136 + 0x98);
                    call_at(i32(v834 + 0x5C), 0x188F4C, v136, v834);
                    if (v110 < i32(frame.sp + 0x120)) break;
                    return ret(call(f_001E0660, 0x188F64));
                }
            }
        }
    }
    return ret(call(f_001E0660, 0x188F64));
}
DECOMP_PORT(00187BE8, kDiffNoResult)
