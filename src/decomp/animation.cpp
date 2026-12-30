// Movement of figures from files (.an0): frames, buffers and poses.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012DC30(void), f_0012E870(void), f_00131BE0(void), f_00131E88(void), f_00132110(void), f_00132200(void), f_00132548(void);
void f_00132638(void), f_0020B8D0(void), f_0020C6F8(void), f_0020C778(void), f_0020D108(void), f_0020D110(void), f_0020D118(void);
void f_0020D190(void), f_0020D658(void), f_00331DF0(void), f_00331E48(void), f_0034B968(void), f_0034BDA8(void), f_0034C9F8(void);
void f_0034CEF0(void), f_003A3CC8(void), f_003A5FD0(void), f_003A738C(void), f_003A778C(void), f_003A7E30(void);
}

using namespace decomp_lang;

static void decomp_0020B8D0(void) {
    Frame frame(0xD70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v513;
    int32_t v514;
    int32_t v515;
    int32_t v516;
    uint64_t v570;
    int32_t i;
    int32_t v520;
    int32_t v524;
    uint64_t v526;
    uint64_t v527;
    uint64_t v528;
    uint64_t v530;
    int32_t v531;
    uint64_t v572;
    int32_t v534;
    int32_t v535;
    int32_t v24;
    int32_t v25;
    uint64_t v537;
    uint64_t v27;
    uint64_t v28;
    uint64_t v29;
    uint64_t v538;
    uint64_t v31;
    uint64_t v539;
    uint64_t v541;
    int32_t v542;
    int32_t v546;
    uint64_t v548;
    uint64_t v549;
    int32_t v38;
    Num r313;
    uint64_t v40;
    uint64_t v41;
    uint64_t v42;
    uint64_t v550;
    uint64_t v44;
    int32_t v45;
    Num r314;
    uint64_t v552;
    int32_t v553;
    int32_t v557;
    uint64_t v559;
    uint64_t v560;
    uint64_t v561;
    uint64_t v563;
    int32_t v564;
    Num r55;
    Num r56;
    Num r57;
    Num r58;
    Num r59;
    Num r60;
    Num r61;
    int32_t v62;
    Num r63;
    Num r312;
    Num r65;
    Num r66;
    Num r67;
    Num r68;
    Num r69;
    Num r321;
    Num r71;
    Num r72;
    Num r73;
    Num r322;
    Num r323;
    Num r327;
    Num r328;
    Num r329;
    uint64_t v574;
    int32_t v575;
    uint64_t v585;
    int32_t v586;
    int32_t v590;
    uint64_t v592;
    uint64_t v593;
    uint64_t v594;
    uint64_t v596;
    Num r91;
    Num r93;
    Num r94;
    Num r96;
    int32_t v579;
    uint64_t v581;
    Num r112;
    Num r369;
    uint64_t v582;
    uint64_t v583;
    Num r121;
    uint64_t v571;
    Num r176;
    Num r177;
    Num r178;
    Num r182;
    Num r183;
    Num r189;
    Num r450;
    Num r451;
    Num r452;
    Num r453;
    Num r454;
    Num r455;
    Num r456;
    Num r460;
    Num r461;
    Num r462;
    Num r466;
    Num r467;
    int32_t v568;
    Num r471;
    Num r472;
    Num r473;
    Num r474;
    Num r478;
    Num r482;
    Num r232;
    int32_t v498;
    uint64_t v501;
    uint64_t v502;
    uint64_t v503;
    uint64_t v505;
    int32_t v506;
    int32_t v508;
    i = 0;
    if (c > 0) {
        for (;;) {
            v24 = self + i * 0x38 + 0x10;
            v25 = i32(v24 + 0x30);
            v27 = u64(v24 + 8);
            v28 = u64(v24 + 0x10);
            v29 = u64(v24 + 0x18);
            u64(frame.sp + 0x600) = u64(v24);
            u64(frame.sp + 0x608) = v27;
            u64(frame.sp + 0x610) = v28;
            u64(frame.sp + 0x618) = v29;
            v31 = u64(v24 + 0x28);
            u64(frame.sp + 0x620) = u64(v24 + 0x20);
            u64(frame.sp + 0x628) = v31;
            if (v25 > 0) {
                v38 = v25 * 0x30 + frame.sp;
                v40 = u64(v38 + 8);
                v41 = u64(v38 + 0x10);
                v42 = u64(v38 + 0x18);
                u64(frame.sp + 0x630) = u64(v38);
                u64(frame.sp + 0x638) = v40;
                u64(frame.sp + 0x640) = v41;
                u64(frame.sp + 0x648) = v42;
                v44 = u64(v38 + 0x28);
                u64(frame.sp + 0x650) = u64(v38 + 0x20);
                u64(frame.sp + 0x658) = v44;
            } else {
                i32(frame.sp + 0x634) = 0;
                f32(frame.sp + 0x630) = 1.0f;
                i32(frame.sp + 0x638) = 0;
                i32(frame.sp + 0x63C) = 0;
                f32(frame.sp + 0x640) = 1.0f;
                i32(frame.sp + 0x644) = 0;
                i32(frame.sp + 0x648) = 0;
                i32(frame.sp + 0x64C) = 0;
                f32(frame.sp + 0x650) = 1.0f;
                i32(frame.sp + 0x654) = 0;
                i32(frame.sp + 0x658) = 0;
                i32(frame.sp + 0x65C) = 0;
            }
            v45 = i * 0x10;
            r55 = f32(v45 + b + 0x10);
            r56 = f32(v45 + b + 0x14);
            r57 = f32(v45 + b + 0x18);
            r58 = r55 + r55;
            r59 = r56 + r56;
            r60 = f32(v45 + b + 0x1C);
            r61 = r57 + r57;
            v62 = i * 0x30 + frame.sp;
            r63 = r55 * r58;
            r65 = r56 * r59;
            r66 = r57 * r61;
            r67 = r60 * r61;
            r68 = r60 * r58;
            r69 = r55 * r61;
            r71 = r60 * r59;
            r72 = r56 * r61;
            r73 = r55 * r59;
            f32(frame.sp + 0x668) = r69 - r71;
            f32(frame.sp + 0x674) = r72 + r68;
            f32(frame.sp + 0x664) = r73 + r67;
            f32(frame.sp + 0x680) = 1.0f - (r63 + r65);
            f32(frame.sp + 0x660) = 1.0f - (r65 + r66);
            f32(frame.sp + 0x67C) = r72 - r68;
            f32(frame.sp + 0x670) = 1.0f - (r63 + r66);
            f32(frame.sp + 0x66C) = r73 - r67;
            f32(frame.sp + 0x678) = r69 + r71;
            u64(frame.sp + 0x6C0) = u64(frame.sp + 0x600);
            u64(frame.sp + 0x6C8) = u64(frame.sp + 0x608);
            u64(frame.sp + 0x6D0) = u64(frame.sp + 0x610);
            u64(frame.sp + 0x6D8) = u64(frame.sp + 0x618);
            i32(frame.sp + 0x6E0) = i32(frame.sp + 0x620);
            r91 = f32(frame.sp + 0x6CC);
            f32(frame.sp + 0x6CC) = f32(frame.sp + 0x6C4);
            r93 = f32(frame.sp + 0x6D8);
            f32(frame.sp + 0x6D8) = f32(frame.sp + 0x6C8);
            r94 = f32(frame.sp + 0x6D4);
            f32(frame.sp + 0x6C8) = r93;
            f32(frame.sp + 0x6C4) = r91;
            f32(frame.sp + 0x6D4) = f32(frame.sp + 0x6DC);
            f32(frame.sp + 0x6DC) = r94;
            r96 = f32(frame.sp + 0x660);
            f32(frame.sp + 0x690) = r96 * f32(frame.sp + 0x6C0) + f32(frame.sp + 0x66C) * f32(frame.sp + 0x6C4) + f32(frame.sp + 0x678) * f32(frame.sp + 0x6C8);
            r112 = r96 * f32(frame.sp + 0x6CC) + f32(frame.sp + 0x66C) * f32(frame.sp + 0x6D0) + f32(frame.sp + 0x678) * f32(frame.sp + 0x6D4);
            f32(frame.sp + 0x69C) = r112;
            r121 = f32(frame.sp + 0x660) * f32(frame.sp + 0x6D8) + f32(frame.sp + 0x66C) * f32(frame.sp + 0x6DC) + f32(frame.sp + 0x678) * f32(frame.sp + 0x6E0);
            f32(frame.sp + 0x6A8) = r121;
            f32(frame.sp + 0x694) = f32(frame.sp + 0x664) * f32(frame.sp + 0x6C0) + f32(frame.sp + 0x670) * f32(frame.sp + 0x6C4) + f32(frame.sp + 0x67C) * f32(frame.sp + 0x6C8);
            f32(frame.sp + 0x6A0) = f32(frame.sp + 0x664) * f32(frame.sp + 0x6CC) + f32(frame.sp + 0x670) * f32(frame.sp + 0x6D0) + f32(frame.sp + 0x67C) * f32(frame.sp + 0x6D4);
            f32(frame.sp + 0x6AC) = f32(frame.sp + 0x664) * f32(frame.sp + 0x6D8) + f32(frame.sp + 0x670) * f32(frame.sp + 0x6DC) + f32(frame.sp + 0x67C) * f32(frame.sp + 0x6E0);
            f32(frame.sp + 0x698) = f32(frame.sp + 0x668) * f32(frame.sp + 0x6C0) + f32(frame.sp + 0x674) * f32(frame.sp + 0x6C4) + f32(frame.sp + 0x680) * f32(frame.sp + 0x6C8);
            f32(frame.sp + 0x6A4) = f32(frame.sp + 0x668) * f32(frame.sp + 0x6CC) + f32(frame.sp + 0x674) * f32(frame.sp + 0x6D0) + f32(frame.sp + 0x680) * f32(frame.sp + 0x6D4);
            f32(frame.sp + 0x6B0) = f32(frame.sp + 0x668) * f32(frame.sp + 0x6D8) + f32(frame.sp + 0x674) * f32(frame.sp + 0x6DC) + f32(frame.sp + 0x680) * f32(frame.sp + 0x6E0);
            r176 = f32(frame.sp + 0x62C);
            r177 = f32(frame.sp + 0x624);
            r178 = f32(frame.sp + 0x628);
            r182 = r177 * f32(frame.sp + 0x690) + r178 * r112 + r176 * r121;
            f32(frame.sp + 0x6B4) = r182;
            r183 = -r182;
            r189 = r177 * f32(frame.sp + 0x694) + r178 * f32(frame.sp + 0x6A0) + r176 * f32(frame.sp + 0x6AC);
            f32(frame.sp + 0x6B8) = r189;
            f32(frame.sp + 0x6B4) = r183;
            f32(frame.sp + 0x6B8) = -r189;
            f32(frame.sp + 0x6BC) = -(r177 * f32(frame.sp + 0x698) + r178 * f32(frame.sp + 0x6A4) + r176 * f32(frame.sp + 0x6B0));
            f32(frame.sp + 0x714) = r183 * f32(frame.sp + 0x600) + f32(frame.sp + 0x6B8) * f32(frame.sp + 0x60C) + f32(frame.sp + 0x6BC) * f32(frame.sp + 0x618);
            f32(frame.sp + 0x718) = r183 * f32(frame.sp + 0x604) + f32(frame.sp + 0x6B8) * f32(frame.sp + 0x610) + f32(frame.sp + 0x6BC) * f32(frame.sp + 0x61C);
            f32(frame.sp + 0x71C) = f32(frame.sp + 0x6B4) * f32(frame.sp + 0x608) + f32(frame.sp + 0x6B8) * f32(frame.sp + 0x614) + f32(frame.sp + 0x6BC) * f32(frame.sp + 0x620);
            f32(frame.sp + 0x714) = f32(frame.sp + 0x714) + f32(frame.sp + 0x624);
            f32(frame.sp + 0x718) = f32(frame.sp + 0x718) + f32(frame.sp + 0x628);
            f32(frame.sp + 0x71C) = f32(frame.sp + 0x71C) + f32(frame.sp + 0x62C);
            r232 = f32(frame.sp + 0x600);
            f32(frame.sp + 0x6F0) = r232 * f32(frame.sp + 0x690) + f32(frame.sp + 0x60C) * f32(frame.sp + 0x694) + f32(frame.sp + 0x618) * f32(frame.sp + 0x698);
            f32(frame.sp + 0x6FC) = r232 * f32(frame.sp + 0x69C) + f32(frame.sp + 0x60C) * f32(frame.sp + 0x6A0) + f32(frame.sp + 0x618) * f32(frame.sp + 0x6A4);
            f32(frame.sp + 0x708) = f32(frame.sp + 0x600) * f32(frame.sp + 0x6A8) + f32(frame.sp + 0x60C) * f32(frame.sp + 0x6AC) + f32(frame.sp + 0x618) * f32(frame.sp + 0x6B0);
            f32(frame.sp + 0x6F4) = f32(frame.sp + 0x604) * f32(frame.sp + 0x690) + f32(frame.sp + 0x610) * f32(frame.sp + 0x694) + f32(frame.sp + 0x61C) * f32(frame.sp + 0x698);
            f32(frame.sp + 0x700) = f32(frame.sp + 0x604) * f32(frame.sp + 0x69C) + f32(frame.sp + 0x610) * f32(frame.sp + 0x6A0) + f32(frame.sp + 0x61C) * f32(frame.sp + 0x6A4);
            f32(frame.sp + 0x70C) = f32(frame.sp + 0x604) * f32(frame.sp + 0x6A8) + f32(frame.sp + 0x610) * f32(frame.sp + 0x6AC) + f32(frame.sp + 0x61C) * f32(frame.sp + 0x6B0);
            f32(frame.sp + 0x6F8) = f32(frame.sp + 0x608) * f32(frame.sp + 0x690) + f32(frame.sp + 0x614) * f32(frame.sp + 0x694) + f32(frame.sp + 0x620) * f32(frame.sp + 0x698);
            f32(frame.sp + 0x704) = f32(frame.sp + 0x608) * f32(frame.sp + 0x69C) + f32(frame.sp + 0x614) * f32(frame.sp + 0x6A0) + f32(frame.sp + 0x620) * f32(frame.sp + 0x6A4);
            f32(frame.sp + 0x710) = f32(frame.sp + 0x608) * f32(frame.sp + 0x6A8) + f32(frame.sp + 0x614) * f32(frame.sp + 0x6AC) + f32(frame.sp + 0x620) * f32(frame.sp + 0x6B0);
            if (v62 + 0x24 != frame.sp + 0x714) {
                f32(v62 + 0x24) = f32(frame.sp + 0x714) * f32(frame.sp + 0x630) + f32(frame.sp + 0x718) * f32(frame.sp + 0x63C) + f32(frame.sp + 0x71C) * f32(frame.sp + 0x648);
                f32(v62 + 0x28) = f32(frame.sp + 0x714) * f32(frame.sp + 0x634) + f32(frame.sp + 0x718) * f32(frame.sp + 0x640) + f32(frame.sp + 0x71C) * f32(frame.sp + 0x64C);
                f32(v62 + 0x2C) = f32(frame.sp + 0x714) * f32(frame.sp + 0x638) + f32(frame.sp + 0x718) * f32(frame.sp + 0x644) + f32(frame.sp + 0x71C) * f32(frame.sp + 0x650);
            } else {
                r312 = f32(frame.sp + 0x714);
                r313 = f32(frame.sp + 0x718);
                r314 = f32(frame.sp + 0x71C);
                r321 = f32(frame.sp + 0x634);
                r322 = f32(frame.sp + 0x64C);
                r323 = f32(frame.sp + 0x640);
                r327 = f32(frame.sp + 0x638);
                r328 = f32(frame.sp + 0x644);
                r329 = f32(frame.sp + 0x650);
                f32(v62 + 0x24) = r312 * f32(frame.sp + 0x630) + r313 * f32(frame.sp + 0x63C) + r314 * f32(frame.sp + 0x648);
                f32(v62 + 0x28) = r312 * r321 + r313 * r323 + r314 * r322;
                f32(v62 + 0x2C) = r312 * r327 + r313 * r328 + r314 * r329;
            }
            f32(v62 + 0x24) = f32(v62 + 0x24) + f32(frame.sp + 0x654);
            f32(v62 + 0x28) = f32(v62 + 0x28) + f32(frame.sp + 0x658);
            f32(v62 + 0x2C) = f32(v62 + 0x2C) + f32(frame.sp + 0x65C);
            if (v62 != frame.sp + 0x6F0) {
                r369 = f32(frame.sp + 0x6F0);
                if (v62 != frame.sp + 0x630) {
                    f32(v62) = f32(frame.sp + 0x630) * r369 + f32(frame.sp + 0x63C) * f32(frame.sp + 0x6F4) + f32(frame.sp + 0x648) * f32(frame.sp + 0x6F8);
                    f32(v62 + 0xC) = f32(frame.sp + 0x630) * f32(frame.sp + 0x6FC) + f32(frame.sp + 0x63C) * f32(frame.sp + 0x700) + f32(frame.sp + 0x648) * f32(frame.sp + 0x704);
                    f32(v62 + 0x18) = f32(frame.sp + 0x630) * f32(frame.sp + 0x708) + f32(frame.sp + 0x63C) * f32(frame.sp + 0x70C) + f32(frame.sp + 0x648) * f32(frame.sp + 0x710);
                    f32(v62 + 4) = f32(frame.sp + 0x634) * f32(frame.sp + 0x6F0) + f32(frame.sp + 0x640) * f32(frame.sp + 0x6F4) + f32(frame.sp + 0x64C) * f32(frame.sp + 0x6F8);
                    f32(v62 + 0x10) = f32(frame.sp + 0x634) * f32(frame.sp + 0x6FC) + f32(frame.sp + 0x640) * f32(frame.sp + 0x700) + f32(frame.sp + 0x64C) * f32(frame.sp + 0x704);
                    f32(v62 + 0x1C) = f32(frame.sp + 0x634) * f32(frame.sp + 0x708) + f32(frame.sp + 0x640) * f32(frame.sp + 0x70C) + f32(frame.sp + 0x64C) * f32(frame.sp + 0x710);
                    f32(v62 + 8) = f32(frame.sp + 0x638) * f32(frame.sp + 0x6F0) + f32(frame.sp + 0x644) * f32(frame.sp + 0x6F4) + f32(frame.sp + 0x650) * f32(frame.sp + 0x6F8);
                    f32(v62 + 0x14) = f32(frame.sp + 0x638) * f32(frame.sp + 0x6FC) + f32(frame.sp + 0x644) * f32(frame.sp + 0x700) + f32(frame.sp + 0x650) * f32(frame.sp + 0x704);
                    f32(v62 + 0x20) = f32(frame.sp + 0x638) * f32(frame.sp + 0x708) + f32(frame.sp + 0x644) * f32(frame.sp + 0x70C) + f32(frame.sp + 0x650) * f32(frame.sp + 0x710);
                    goto L20C294;
                }
            }
            r450 = f32(frame.sp + 0x63C);
            r451 = f32(frame.sp + 0x648);
            r452 = f32(frame.sp + 0x630);
            r453 = f32(frame.sp + 0x6F0);
            r454 = f32(frame.sp + 0x6F4);
            r455 = f32(frame.sp + 0x6F8);
            r456 = f32(frame.sp + 0x6FC);
            r460 = f32(frame.sp + 0x700);
            r461 = f32(frame.sp + 0x704);
            r462 = f32(frame.sp + 0x708);
            r466 = f32(frame.sp + 0x70C);
            r467 = f32(frame.sp + 0x710);
            r471 = f32(frame.sp + 0x634);
            r472 = f32(frame.sp + 0x640);
            r473 = f32(frame.sp + 0x64C);
            r474 = f32(frame.sp + 0x638);
            r478 = f32(frame.sp + 0x644);
            r482 = f32(frame.sp + 0x650);
            f32(v62 + 0x20) = r474 * r462 + r478 * r466 + r482 * r467;
            f32(v62) = r452 * r453 + r450 * r454 + r451 * r455;
            f32(v62 + 0xC) = r452 * r456 + r450 * r460 + r451 * r461;
            f32(v62 + 0x18) = r452 * r462 + r450 * r466 + r451 * r467;
            f32(v62 + 4) = r471 * r453 + r472 * r454 + r473 * r455;
            f32(v62 + 0x10) = r471 * r456 + r472 * r460 + r473 * r461;
            f32(v62 + 0x1C) = r471 * r462 + r472 * r466 + r473 * r467;
            f32(v62 + 8) = r474 * r453 + r478 * r454 + r482 * r455;
            f32(v62 + 0x14) = r474 * r456 + r478 * r460 + r482 * r461;
L20C294:
            ++i;
            if (i >= c) break;
        }
    }
    v498 = i32(b + 8);
    u64(frame.sp + 0x24) = u64(b);
    i32(frame.sp + 0x2C) = v498;
    if (d == 0) {
        v506 = i32(self + 0xC);
    } else {
        v501 = u64(frame.sp + 8);
        v502 = u64(frame.sp + 0x10);
        v503 = u64(frame.sp + 0x18);
        u64(d) = u64(frame.sp);
        u64(d + 8) = v501;
        u64(d + 0x10) = v502;
        u64(d + 0x18) = v503;
        v505 = u64(frame.sp + 0x28);
        u64(d + 0x20) = u64(frame.sp + 0x20);
        u64(d + 0x28) = v505;
        v506 = i32(self + 0xC);
    }
    v508 = 0x1E;
    for (;;) {
        --v508;
        if (v508 == -1) {
            if (c > 0) {
                v513 = (0 - c) & 3;
                v514 = frame.sp;
                v515 = self + 0x44;
                v516 = c;
                if (v513 != 0) {
                    if (v513 < 3) {
                        if (v513 >= 2) {
                            v531 = i32(v515);
                        } else {
                            v520 = i32(self + 0x44);
                            if (v520 >= 0) {
                                v524 = v520 * 0x30 + frame.sp;
                                v526 = u64(frame.sp + 8);
                                v527 = u64(frame.sp + 0x10);
                                v528 = u64(frame.sp + 0x18);
                                u64(v524 + 0x720) = u64(frame.sp);
                                u64(v524 + 0x728) = v526;
                                u64(v524 + 0x730) = v527;
                                u64(v524 + 0x738) = v528;
                                v530 = u64(frame.sp + 0x28);
                                u64(v524 + 0x740) = u64(frame.sp + 0x20);
                                u64(v524 + 0x748) = v530;
                            }
                            v515 = self + 0x7C;
                            v516 = c - 1;
                            v514 = frame.sp + 0x30;
                            v531 = i32(v515);
                        }
                        v534 = v531 * 0x30;
                        if (v531 >= 0) {
                            v535 = v534 + frame.sp;
                            v537 = u64(v514 + 8);
                            v538 = u64(v514 + 0x10);
                            v539 = u64(v514 + 0x18);
                            u64(v535 + 0x720) = u64(v514);
                            u64(v535 + 0x728) = v537;
                            u64(v535 + 0x730) = v538;
                            u64(v535 + 0x738) = v539;
                            v541 = u64(v514 + 0x28);
                            u64(v535 + 0x740) = u64(v514 + 0x20);
                            u64(v535 + 0x748) = v541;
                        }
                        v514 += 0x30;
                        v515 += 0x38;
                        --v516;
                    }
                    v542 = i32(v515);
                    if (v542 >= 0) {
                        v546 = v542 * 0x30 + frame.sp;
                        v548 = u64(v514 + 8);
                        v549 = u64(v514 + 0x10);
                        v550 = u64(v514 + 0x18);
                        u64(v546 + 0x720) = u64(v514);
                        u64(v546 + 0x728) = v548;
                        u64(v546 + 0x730) = v549;
                        u64(v546 + 0x738) = v550;
                        v552 = u64(v514 + 0x28);
                        u64(v546 + 0x740) = u64(v514 + 0x20);
                        u64(v546 + 0x748) = v552;
                    }
                    v514 += 0x30;
                    --v516;
                    v515 += 0x38;
                    if (v516 == 0) return ret(call(f_0034C9F8, 0x20C6D8, 0, frame.sp + 0x720, v506));
                }
                for (;;) {
                    v553 = i32(v515);
                    if (v553 >= 0) {
                        v557 = v553 * 0x30 + frame.sp;
                        v559 = u64(v514 + 8);
                        v560 = u64(v514 + 0x10);
                        v561 = u64(v514 + 0x18);
                        u64(v557 + 0x720) = u64(v514);
                        u64(v557 + 0x728) = v559;
                        u64(v557 + 0x730) = v560;
                        u64(v557 + 0x738) = v561;
                        v563 = u64(v514 + 0x28);
                        u64(v557 + 0x740) = u64(v514 + 0x20);
                        u64(v557 + 0x748) = v563;
                    }
                    v564 = i32(v515 + 0x38);
                    if (v564 >= 0) {
                        v568 = v564 * 0x30 + frame.sp;
                        v570 = u64(v514 + 0x38);
                        v571 = u64(v514 + 0x40);
                        v572 = u64(v514 + 0x48);
                        u64(v568 + 0x720) = u64(v514 + 0x30);
                        u64(v568 + 0x728) = v570;
                        u64(v568 + 0x730) = v571;
                        u64(v568 + 0x738) = v572;
                        v574 = u64(v514 + 0x58);
                        u64(v568 + 0x740) = u64(v514 + 0x50);
                        u64(v568 + 0x748) = v574;
                    }
                    v575 = i32(v515 + 0x70);
                    if (v575 >= 0) {
                        v579 = v575 * 0x30 + frame.sp;
                        v581 = u64(v514 + 0x68);
                        v582 = u64(v514 + 0x70);
                        v583 = u64(v514 + 0x78);
                        u64(v579 + 0x720) = u64(v514 + 0x60);
                        u64(v579 + 0x728) = v581;
                        u64(v579 + 0x730) = v582;
                        u64(v579 + 0x738) = v583;
                        v585 = u64(v514 + 0x88);
                        u64(v579 + 0x740) = u64(v514 + 0x80);
                        u64(v579 + 0x748) = v585;
                    }
                    v586 = i32(v515 + 0xA8);
                    if (v586 >= 0) {
                        v590 = v586 * 0x30 + frame.sp;
                        v592 = u64(v514 + 0x98);
                        v593 = u64(v514 + 0xA0);
                        v594 = u64(v514 + 0xA8);
                        u64(v590 + 0x720) = u64(v514 + 0x90);
                        u64(v590 + 0x728) = v592;
                        u64(v590 + 0x730) = v593;
                        u64(v590 + 0x738) = v594;
                        v596 = u64(v514 + 0xB8);
                        u64(v590 + 0x740) = u64(v514 + 0xB0);
                        u64(v590 + 0x748) = v596;
                    }
                    v514 += 0xC0;
                    v516 -= 4;
                    v515 += 0xE0;
                    if (v516 == 0) break;
                }
            }
            return ret(call(f_0034C9F8, 0x20C6D8, 0, frame.sp + 0x720, v506));
        }
    }
}
DECOMP_PORT(0020B8D0, 0)

static void decomp_0020C6F8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v15 = call_wide(f_003A3CC8, 0x20C72C, Num(f32(b)));
    uint64_t v20 = call_wide(f_003A3CC8, 0x20C738, Num(f32(b + 4)));
    uint64_t v25 = call_wide(f_003A3CC8, 0x20C744, Num(f32(b + 8)));
    return tail(frame, f_00331E48, 0x405E50 /* "%s%g,%g,%g" */, self, v15, v20, v25);
}
DECOMP_PORT(0020C6F8, 0)

static void decomp_0020C778(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0020C6F8, 0x20C798, 0x405E60 /* "rot_x " */, self);
    call(f_0020C6F8, 0x20C7A8, 0x405E68 /* "rot_y " */, self + 0xC);
    return tail(frame, f_0020C6F8, 0x405E70 /* "rot_z " */, self + 0x18);
}
DECOMP_PORT(0020C778, 0)

static void decomp_0020C7C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0020C6F8, 0x20C7E8, 0x405E78 /* "origin " */, self + 0x24);
    return tail(frame, f_0020C778, self);
}
DECOMP_PORT(0020C7C8, 0)

static void decomp_0020D108(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(0020D108, 0)

static void decomp_0020D180(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0020D180, 0)

static void decomp_0020D188(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0020D188, 0)

static void decomp_0020D190(void) {
    const int32_t self = arg(0);
    int32_t v5 = 0;
    if (i32(0x4951C0) != self) {
        v5 = 4;
        if (i32(0x4951C4) != self) {
            v5 = 8;
            if (i32(0x4951C8) != self) {
                v5 = 0xC;
                if (i32(0x4951CC) != self) {
                    v5 = 0x10;
                    if (i32(0x4951D0) != self) {
                        v5 = 0x14;
                        if (i32(0x4951D4) != self) {
                            v5 = 0x18;
                            if (i32(0x4951D8) != self) {
                                v5 = 0x1C;
                                if (i32(0x4951DC) != self) return tail(f_00331DF0, 0x405E80 /* "anim: release_buffer: unknown buffer %p" */, self, 0x4951C0);
                            }
                        }
                    }
                }
            }
        }
    }
    i32(v5 + 0x4951E0) = 0;
    return ret(v5 + 0x4951E0);
}
DECOMP_PORT(0020D190, kDiffNoResult)

// MRAnimCreate
static void decomp_0020D220(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v14 = call(f_0034CEF0, 0x20D24C, self, c);
    int32_t v19 = call(f_0020D118, 0x20D258, v14);
    if (v19 == 0) call(f_00331DF0, 0x20D274, 0x405EA8 /* "anim: %s has no bone set" */, self);
    int32_t v32 = call(f_0012E870, 0x20D284, 0x740, 0x405EC8 /* "mranm" */);
    int32_t v37 = 0x1E;
    for (;;) {
        --v37;
        if (v37 == -1) {
            call(f_003A5FD0, 0x20D2BC, v32, 0, 0x740);
            i32(v32 + 8) = call(f_0020D108, 0x20D2C4, v19);
            i32(v32 + 4) = v19;
            i32(v32) = v14;
            i32(v32 + 0x20) = v37;
            i32(v32 + 0x3C) = 0;
            i32(v32 + 0x14) = 0;
            i32(v32 + 0x1C) = 0;
            i32(v32 + 0x10) = 0;
            if (b == 1) i32(v32 + 0x10) = b;
            int32_t v51 = i32(v32 + 8);
            i32(v32 + 0x18) = 0;
            i32(v32 + 0xC) = 0;
            if (v51 + 1 > 0) {
                int32_t v53 = v51 + 1;
                int32_t v58 = (0 - v53) & 3;
                int32_t v59 = v32 + 0x540;
                int32_t v60 = v32 + 0x50;
                if (v58 != 0) {
                    if (v58 < 3) {
                        f32(v60 - 0x10) = 0.0f;
                        if (v58 < 2) {
                            v53 = v51;
                            f32(v60 - 0xC) = 0.0f;
                            f32(v60 - 8) = 0.0f;
                            f32(v60 - 4) = 1.0f;
                            f32(v32 + 0x50) = 0.0f;
                            f32(v60 + 0x10) = 0.0f;
                            f32(v60 + 4) = 0.0f;
                            f32(v60 + 8) = 0.0f;
                            f32(v60 + 0xC) = 1.0f;
                            f32(v60 + 0x14) = 0.0f;
                            f32(v32 + 0x540) = 0.0f;
                            v60 = v32 + 0x78;
                            f32(v59 + 0xC) = 1.0f;
                            f32(v59 + 4) = 0.0f;
                            f32(v59 + 8) = 0.0f;
                            v59 = v32 + 0x550;
                            f32(v60 - 0x10) = 0.0f;
                        }
                        --v53;
                        f32(v60 - 0xC) = 0.0f;
                        f32(v60 - 8) = 0.0f;
                        f32(v60 - 4) = 1.0f;
                        f32(v60) = 0.0f;
                        f32(v60 + 4) = 0.0f;
                        f32(v60 + 8) = 0.0f;
                        f32(v60 + 0xC) = 1.0f;
                        f32(v60 + 0x14) = 0.0f;
                        f32(v60 + 0x10) = 0.0f;
                        f32(v59) = 0.0f;
                        v60 += 0x28;
                        f32(v59 + 4) = 0.0f;
                        f32(v59 + 8) = 0.0f;
                        f32(v59 + 0xC) = 1.0f;
                        v59 += 0x10;
                    }
                    i32(v60 - 0x10) = 0;
                    --v53;
                    i32(v60 - 0xC) = 0;
                    i32(v60 - 8) = 0;
                    f32(v60 - 4) = 1.0f;
                    i32(v60) = 0;
                    i32(v60 + 4) = 0;
                    i32(v60 + 8) = 0;
                    f32(v60 + 0xC) = 1.0f;
                    f32(v60 + 0x14) = 0.0f;
                    f32(v60 + 0x10) = 0.0f;
                    f32(v59) = 0.0f;
                    v60 += 0x28;
                    f32(v59 + 4) = 0.0f;
                    f32(v59 + 8) = 0.0f;
                    f32(v59 + 0xC) = 1.0f;
                    v59 += 0x10;
                    if (v53 == 0) return ret(v32);
                }
                for (;;) {
                    i32(v60 - 0x10) = 0;
                    i32(v60 - 0xC) = 0;
                    i32(v60 - 8) = 0;
                    f32(v60 - 4) = 1.0f;
                    i32(v60) = 0;
                    int32_t v68 = v60 + 0x78;
                    i32(v60 + 4) = 0;
                    int32_t v69 = v59 + 0x30;
                    i32(v60 + 8) = 0;
                    v53 -= 4;
                    f32(v60 + 0xC) = 1.0f;
                    f32(v60 + 0x14) = 0.0f;
                    f32(v60 + 0x10) = 0.0f;
                    f32(v59) = 0.0f;
                    f32(v59 + 4) = 0.0f;
                    f32(v59 + 8) = 0.0f;
                    f32(v59 + 0xC) = 1.0f;
                    i32(v60 + 0x18) = 0;
                    i32(v60 + 0x1C) = 0;
                    i32(v60 + 0x20) = 0;
                    f32(v60 + 0x24) = 1.0f;
                    i32(v60 + 0x28) = 0;
                    f32(v60 + 0x38) = 0.0f;
                    i32(v60 + 0x2C) = 0;
                    i32(v60 + 0x30) = 0;
                    f32(v60 + 0x34) = 1.0f;
                    f32(v60 + 0x3C) = 0.0f;
                    f32(v59 + 0x10) = 0.0f;
                    f32(v59 + 0x1C) = 1.0f;
                    f32(v59 + 0x14) = 0.0f;
                    f32(v59 + 0x18) = 0.0f;
                    i32(v60 + 0x40) = 0;
                    i32(v60 + 0x44) = 0;
                    i32(v60 + 0x48) = 0;
                    f32(v60 + 0x4C) = 1.0f;
                    i32(v60 + 0x50) = 0;
                    i32(v60 + 0x54) = 0;
                    f32(v60 + 0x60) = 0.0f;
                    i32(v60 + 0x58) = 0;
                    f32(v60 + 0x5C) = 1.0f;
                    f32(v60 + 0x64) = 0.0f;
                    f32(v59 + 0x20) = 0.0f;
                    f32(v59 + 0x2C) = 1.0f;
                    f32(v59 + 0x24) = 0.0f;
                    f32(v59 + 0x28) = 0.0f;
                    i32(v68 - 0x10) = 0;
                    i32(v68 - 0xC) = 0;
                    i32(v68 - 8) = 0;
                    f32(v68 - 4) = 1.0f;
                    i32(v60 + 0x78) = 0;
                    f32(v68 + 0x10) = 0.0f;
                    v60 += 0xA0;
                    i32(v68 + 4) = 0;
                    i32(v68 + 8) = 0;
                    f32(v68 + 0xC) = 1.0f;
                    f32(v68 + 0x14) = 0.0f;
                    f32(v59 + 0x30) = 0.0f;
                    f32(v69 + 0xC) = 1.0f;
                    v59 += 0x40;
                    f32(v69 + 4) = 0.0f;
                    f32(v69 + 8) = 0.0f;
                    if (v53 == 0) break;
                }
            }
            return ret(v32);
        }
    }
}
DECOMP_PORT_INSIDE(0020D220, 0)

static void decomp_0020D538(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x18);
    if (v6 != 0) call(f_0020D190, 0x20D55C, v6);
    call(f_0020D110, 0x20D564);
    call(f_0034B968, 0x20D56C, i32(self));
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0020D538, kDiffNoResult)

static void decomp_0020D580(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    int32_t v14 = call(f_00132638, 0x20D5C0, self, 0x416E696D, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v18 = i32(frame.sp);
    if (v14 == 0) {
        call(f_00331DF0, 0x20D5DC, 0x405ED0 /* "anim: can't get %s" */, self, v18);
        v18 = i32(frame.sp);
    }
    if (v18 != 2) call(f_00331DF0, 0x20D5FC, 0x405EE8 /* "anim: %s is wrong version (%x != %x)" */, self, v18, 2);
    call(f_003A778C, 0x20D60C, v14 + 0x10, self);
    int32_t v41 = call(f_003A7E30, 0x20D618, v14 + 0x10, 0x2E);
    if (v41 != 0) i8(v41) = 0;
    call(f_003A738C, 0x20D630, v14 + 0x10, 0x405F10 /* ".an0" */);
    return ret(v14);
}
DECOMP_PORT(0020D580, 0)

static void decomp_0020D650(void) {
    const int32_t self = arg(0);
    return tail(f_00132548, self);
}
DECOMP_PORT(0020D650, kDiffNoResult)

static void decomp_0020D658(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v65;
    Num r5;
    uint64_t v13;
    int32_t v14;
    int32_t v79;
    uint64_t v21;
    int32_t i;
    int32_t v24;
    int32_t v25;
    uint64_t v27;
    int32_t v29;
    int32_t v39;
    int32_t v42;
    int32_t v44;
    int32_t v56;
    int32_t v62;
    r5 = -x0;
    i32(self + 0x20) = -1;
    i32(self + 0x14) = b;
    i32(self + 0x1C) = 0;
    f32(self + 0x3C) = r5;
    if (b == 0) {
        v13 = i32(self + 8);
    } else {
        v13 = i32(self + 8);
        v14 = i32(b + 8);
        if ((int64_t)v13 < (int64_t)v14) {
            call(f_00331DF0, 0x20D6AC, 0x405F18 /* "anim: bone-count mismatch:  %d (model) != %d (stream)" */, v13, v14, x0);
            v13 = i32(self + 8);
        }
    }
    v21 = v13 + 1;
    i = 0;
    if ((int64_t)v21 > (int64_t)0) {
        v24 = self + 0x540;
        v25 = self + 0x40;
        for (;;) {
            v27 = u64(v24 + 8);
            u64(v25 + 0x10) = u64(v24);
            u64(v25 + 0x18) = v27;
            ++i;
            v13 = u64(v25 + 0x18);
            u64(v25) = u64(v25 + 0x10);
            u64(v25 + 8) = v13;
            v24 += 0x10;
            f32(v25 + 0x24) = r5;
            v29 = i32(self + 8);
            f32(v25 + 0x20) = r5;
            v21 = i < v29 + 1;
            v25 += 0x28;
            if (v21 == 0) break;
        }
    }
    if (b == 0) {
        v79 = i32(self + 0x18);
    } else {
        v21 = i32(b + 4) < i32(b);
        if (v21 != 0) {
            if (i32(self + 0x10) != 0) {
                v39 = i32(self + 0x18);
            } else {
                call(f_00331DF0, 0x20D788, 0x405F50 /* "anim: tried to play nonresident anim stream with non-streami" */, v13, i);
                v39 = i32(self + 0x18);
            }
            if (v39 != 0) {
                v56 = b + 0x10;
            } else {
                v42 = 0;
                v44 = 0x4951E0;
                if (i32(0x4951E0) != 0) {
                    v42 = 4;
                    v44 = 0x4951E4;
                    if (i32(0x4951E4) != 0) {
                        v42 = 8;
                        v44 = 0x4951E8;
                        if (i32(0x4951E8) != 0) {
                            v42 = 0xC;
                            v44 = 0x4951EC;
                            if (i32(0x4951EC) != 0) {
                                v42 = 0x10;
                                v44 = 0x4951F0;
                                if (i32(0x4951F0) != 0) {
                                    v42 = 0x14;
                                    v44 = 0x4951F4;
                                    if (i32(0x4951F4) != 0) {
                                        v42 = 0x18;
                                        v44 = 0x4951F8;
                                        if (i32(0x4951F8) != 0) {
                                            v42 = 0x1C;
                                            v44 = 0x4951FC;
                                            if (i32(0x4951FC) != 0) {
                                                v21 = 0;
                                                goto L20D820;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                i32(v44) = 1;
                v21 = i32(v42 + 0x4951C0);
L20D820:
                i32(self + 0x18) = v21;
                if (v21 == 0) {
                    i32(self + 0x14) = 0;
                    return ret(v21);
                }
                v56 = b + 0x10;
            }
            v62 = call(f_00131BE0, 0x20D84C, i32(self + 0x18), v56, 0x416E6D30, frame.sp);
            v65 = i32(frame.sp);
            if (v62 == 0) {
                call(f_00331DF0, 0x20D864, 0x405F98 /* "anim: can't get nonresident stream %s" */, v56);
                v65 = i32(frame.sp);
            }
            v21 = 2;
            if (v65 == 2) return ret(v21);
            v21 = call(f_00331DF0, 0x20D884, 0x405EE8 /* "anim: %s is wrong version (%x != %x)" */, v56, 2);
            return ret(v21);
        }
        v79 = i32(self + 0x18);
    }
    if (v79 != 0) {
        v21 = call(f_0020D190, 0x20D89C, v79);
        i32(self + 0x18) = 0;
    }
    return ret(v21);
}
DECOMP_PORT(0020D658, kDiffNoResult)

static void decomp_0020D8B8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r261;
    Num r262;
    int32_t v13;
    Num r14;
    int32_t v15;
    int32_t v19;
    Num r143;
    Num r145;
    Num r22;
    Num r146;
    int32_t v27;
    uint64_t v157;
    uint64_t v30;
    uint64_t v158;
    uint64_t v161;
    int32_t v34;
    uint64_t v162;
    int32_t v38;
    int32_t v40;
    int32_t v169;
    int32_t v44;
    uint64_t v175;
    Num r178;
    Num r179;
    int32_t v183;
    int32_t v184;
    int32_t v196;
    int32_t v197;
    int32_t i;
    uint64_t v71;
    int32_t v202;
    int32_t v204;
    int32_t v207;
    Num r208;
    Num r211;
    Num r216;
    Num r217;
    Num r222;
    Num r228;
    Num r234;
    Num r108;
    Num r110;
    Num r112;
    Num r113;
    Num r240;
    Num r245;
    Num r250;
    v13 = i32(self + 0x14);
    r14 = f32(self + 0x3C);
    if (v13 != 0) {
        v15 = i32(self + 0x18);
        if (v15 == 0) {
            v19 = i32(self + 0x1C);
        } else {
            call(f_00131E88, 0x20D900, v15);
            v19 = i32(self + 0x1C);
        }
        r22 = r14 + x0;
        if (v19 < i32(v13)) {
            for (;;) {
                if (i32(self + 0x20) == v19) {
                    v161 = u64(self + 0x2C);
                    v162 = u64(self + 0x34);
                    u64(frame.sp) = u64(self + 0x24);
                    u64(frame.sp + 8) = v161;
                    u64(frame.sp + 0x10) = v162;
                } else {
                    v27 = v19 * 8;
                    if (v19 >= i32(v13 + 4)) {
                        v34 = call(f_00132110, 0x20D954, i32(self + 0x18), frame.sp + 0x30, 8);
                        v30 = u64(frame.sp + 0x30);
                        if (v34 == 0) {
                            v38 = i32(0x3D1A68);
                            v40 = v38 + 1;
                            if (v38 == 0) {
                                v44 = call(f_00132200, 0x20D97C, i32(self + 0x18));
                                call(f_00331E48, 0x20D98C, 0x405FC0 /* "anim: failed loading frame %d @ 0x%x" */, i32(self + 0x1C), v44);
                                v40 = i32(0x3D1A68) + 1;
                            }
                            i32(0x3D1A68) = v40;
                            if (v40 < 0xC9) break;
                            i32(0x3D1A68) = 0;
                            break;
                        }
                    } else {
                        u64(frame.sp + 0x30) = u64(v27 + v13 + 0x20);
                        v30 = u64(frame.sp + 0x30);
                    }
                    v71 = v30 & 0x3F;
                    i32(frame.sp) = v71 - 1;
                    f32(frame.sp + 4) = max(0.0f, min(to_float(((((uint64_t)(int64_t)v30 >> 6) & 0xFFFF) * 0x40) & 0xFFFF) / 65535.0f, 1.0f)) * 17.05f;
                    if (v71 == 0) {
                        r143 = max(0.0f, min(to_float(((uint64_t)(int64_t)v30 >> 0x10) & 0xFFFF) / 65535.0f, 1.0f));
                        r145 = max(0.0f, min(to_float(((uint64_t)(int64_t)v30 >> 0x20) & 0xFFFF) / 65535.0f, 1.0f));
                        r146 = max(0.0f, min(to_float(((uint64_t)(int64_t)v30 >> 0x30) & 0xFFFF) / 65535.0f, 1.0f));
                        f32(frame.sp + 8) = (r143 + r143 + -1.0f) * 20.0f;
                        f32(frame.sp + 0xC) = (r145 + r145 + -1.0f) * 20.0f;
                        f32(frame.sp + 0x10) = (r146 + r146 + -1.0f) * 20.0f;
                    } else {
                        r108 = max(0.0f, min(to_float(((((uint64_t)(int64_t)v30 >> 0x10) & 0xFFFF) * 0x10) & 0xFFFF) / 65535.0f, 1.0f));
                        r110 = max(0.0f, min(to_float(((((uint64_t)(int64_t)v30 >> 0x1C) & 0xFFFF) * 0x10) & 0xFFFF) / 65535.0f, 1.0f));
                        r112 = max(0.0f, min(to_float((((uint64_t)(int64_t)v30 >> 0x34) & 0xFFFF) * 0x10) / 65535.0f, 1.0f));
                        r113 = max(0.0f, min(to_float(((((uint64_t)(int64_t)v30 >> 0x28) & 0xFFFF) * 0x10) & 0xFFFF) / 65535.0f, 1.0f));
                        f32(frame.sp + 8) = r108 + r108 + -1.0f;
                        f32(frame.sp + 0xC) = r110 + r110 + -1.0f;
                        f32(frame.sp + 0x14) = r112 + r112 + -1.0f;
                        f32(frame.sp + 0x10) = r113 + r113 + -1.0f;
                    }
                    v157 = u64(frame.sp + 8);
                    v158 = u64(frame.sp + 0x10);
                    u64(self + 0x24) = u64(frame.sp);
                    u64(self + 0x2C) = v157;
                    u64(self + 0x34) = v158;
                    i32(self + 0x20) = i32(self + 0x1C);
                }
                v169 = self + i32(frame.sp) * 0x28 + 0x68;
                if (!(f32(v169 + 0x24) <= r14)) {
                    v184 = i32(self + 0xC);
                    goto L20DCA0;
                }
                u64(v169) = u64(v169 + 0x10);
                u64(v169 + 8) = u64(v169 + 0x18);
                v175 = u64(frame.sp + 0x10);
                u64(v169 + 0x10) = u64(frame.sp + 8);
                u64(v169 + 0x18) = v175;
                r178 = f32(v169 + 0x24);
                r179 = f32(frame.sp + 4);
                v19 = i32(self + 0x1C) + 1;
                i32(self + 0x1C) = v19;
                f32(v169 + 0x20) = r178;
                v183 = v19 < i32(v13);
                f32(v169 + 0x24) = max(0.0f, r178) + r179;
                if (v183 == 0) {
                    v184 = i32(self + 0xC);
                    goto L20DCA0;
                }
            }
        }
        v184 = i32(self + 0xC);
L20DCA0:
        f32(self + 0x3C) = r22;
        if (v184 != 0) {
            if (i32(self + 0x1C) < i32(v13)) {
                v196 = i32(self + 8);
                goto L20DCE0;
            }
            if (f32(v13 + 0xC) <= r22) call(f_0020D658, 0x20DCDC, self, v13, Num(0.0f));
        }
    }
    v196 = i32(self + 8);
L20DCE0:
    v197 = v196 + 1;
    i = 0;
    if (v197 > 0) {
        v202 = v197;
        v204 = self + 0x540;
        v207 = self + 0x50;
        for (;;) {
            r208 = f32(v207 + 0x14);
            r211 = min(r208 - 0.001f, f32(v207 + 0x10));
            r216 = max(0.0f, min((r14 - r211) / (r208 - r211), 1.0f));
            if (i <= 0) {
                r250 = 1.0f - r216;
                f32(v204) = f32(v207 - 0x10) * r250 + f32(v207) * r216;
                f32(v204 + 4) = f32(v207 - 0xC) * r250 + f32(v207 + 4) * r216;
                r261 = f32(v207 - 8);
                r262 = f32(v207 + 8);
                i32(v204 + 0xC) = 0;
                f32(v204 + 8) = r261 * r250 + r262 * r216;
            } else {
                r217 = 1.0f - r216;
                r222 = f32(v207 - 0x10) * r217 + f32(v207) * r216;
                f32(v204) = r222;
                r228 = f32(v207 - 0xC) * r217 + f32(v207 + 4) * r216;
                f32(v204 + 4) = r228;
                r234 = f32(v207 - 8) * r217 + f32(v207 + 8) * r216;
                f32(v204 + 8) = r234;
                r240 = f32(v207 - 4) * r217 + f32(v207 + 0xC) * r216;
                r245 = rsqrt(1.0f, r240 * r240 + r234 * r234 + r228 * r228 + r222 * r222);
                f32(v204 + 0xC) = r240 * r245;
                f32(v204) = r222 * r245;
                f32(v204 + 4) = r228 * r245;
                f32(v204 + 8) = r234 * r245;
            }
            ++i;
            v207 += 0x28;
            v197 = i < v202;
            v204 += 0x10;
            if (v197 == 0) break;
        }
    }
    return ret(v197);
}
DECOMP_PORT(0020D8B8, kDiffNoResult)

static void decomp_0020DE68(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r22;
    Num r23;
    Num r24;
    Num r25;
    Num r26;
    Num r27;
    Num r29;
    Num r33;
    Num r37;
    int32_t v13 = call(f_0020B8D0, 0x20DE94, i32(self + 4), self + 0x540, i32(self + 8), frame.sp);
    if (frame.sp + 0x54 != frame.sp + 0x24) {
        Num r42 = f32(frame.sp + 0x24);
        r22 = f32(b);
        r23 = f32(b + 0xC);
        r24 = f32(b + 0x18);
        r25 = f32(b + 4);
        f32(frame.sp + 0x54) = r42 * r22 + f32(frame.sp + 0x28) * r23 + f32(frame.sp + 0x2C) * r24;
        r26 = f32(b + 0x10);
        r27 = f32(b + 0x1C);
        r29 = f32(b + 8);
        f32(frame.sp + 0x58) = r42 * r25 + f32(frame.sp + 0x28) * r26 + f32(frame.sp + 0x2C) * r27;
        r33 = f32(b + 0x14);
        r37 = f32(b + 0x20);
        f32(frame.sp + 0x5C) = f32(frame.sp + 0x24) * r29 + f32(frame.sp + 0x28) * r33 + f32(frame.sp + 0x2C) * r37;
    } else {
        Num r20 = f32(frame.sp + 0x58);
        Num r21 = f32(frame.sp + 0x5C);
        r22 = f32(b);
        r23 = f32(b + 0xC);
        r24 = f32(b + 0x18);
        r25 = f32(b + 4);
        r26 = f32(b + 0x10);
        r27 = f32(b + 0x1C);
        Num r28 = f32(frame.sp + 0x24);
        r29 = f32(b + 8);
        r33 = f32(b + 0x14);
        r37 = f32(b + 0x20);
        f32(frame.sp + 0x54) = r28 * r22 + r20 * r23 + r21 * r24;
        f32(frame.sp + 0x58) = r28 * r25 + r20 * r26 + r21 * r27;
        f32(frame.sp + 0x5C) = r28 * r29 + r20 * r33 + r21 * r37;
    }
    f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + f32(b + 0x24);
    f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + f32(b + 0x28);
    f32(frame.sp + 0x5C) = f32(frame.sp + 0x5C) + f32(b + 0x2C);
    if (frame.sp + 0x30 != frame.sp && frame.sp + 0x30 != b) {
        f32(frame.sp + 0x30) = r22 * f32(frame.sp) + r23 * f32(frame.sp + 4) + r24 * f32(frame.sp + 8);
        f32(frame.sp + 0x3C) = r22 * f32(frame.sp + 0xC) + r23 * f32(frame.sp + 0x10) + r24 * f32(frame.sp + 0x14);
        f32(frame.sp + 0x48) = r22 * f32(frame.sp + 0x18) + r23 * f32(frame.sp + 0x1C) + r24 * f32(frame.sp + 0x20);
        f32(frame.sp + 0x34) = r25 * f32(frame.sp) + r26 * f32(frame.sp + 4) + r27 * f32(frame.sp + 8);
        f32(frame.sp + 0x40) = r25 * f32(frame.sp + 0xC) + r26 * f32(frame.sp + 0x10) + r27 * f32(frame.sp + 0x14);
        f32(frame.sp + 0x4C) = r25 * f32(frame.sp + 0x18) + r26 * f32(frame.sp + 0x1C) + r27 * f32(frame.sp + 0x20);
        f32(frame.sp + 0x38) = r29 * f32(frame.sp) + r33 * f32(frame.sp + 4) + r37 * f32(frame.sp + 8);
        f32(frame.sp + 0x44) = r29 * f32(frame.sp + 0xC) + r33 * f32(frame.sp + 0x10) + r37 * f32(frame.sp + 0x14);
        f32(frame.sp + 0x50) = r29 * f32(frame.sp + 0x18) + r33 * f32(frame.sp + 0x1C) + r37 * f32(frame.sp + 0x20);
    } else {
        Num r123 = f32(frame.sp + 4);
        Num r124 = f32(frame.sp + 8);
        Num r125 = f32(frame.sp);
        Num r132 = f32(frame.sp + 0xC);
        Num r136 = f32(frame.sp + 0x10);
        Num r137 = f32(frame.sp + 0x14);
        Num r138 = f32(frame.sp + 0x20);
        Num r142 = f32(frame.sp + 0x18);
        Num r146 = f32(frame.sp + 0x1C);
        f32(frame.sp + 0x30) = r22 * r125 + r23 * r123 + r24 * r124;
        f32(frame.sp + 0x3C) = r22 * r132 + r23 * r136 + r24 * r137;
        f32(frame.sp + 0x48) = r22 * r142 + r23 * r146 + r24 * r138;
        f32(frame.sp + 0x34) = r25 * r125 + r26 * r123 + r27 * r124;
        f32(frame.sp + 0x40) = r25 * r132 + r26 * r136 + r27 * r137;
        f32(frame.sp + 0x4C) = r25 * r142 + r26 * r146 + r27 * r138;
        f32(frame.sp + 0x38) = r29 * r125 + r33 * r123 + r37 * r124;
        f32(frame.sp + 0x44) = r29 * r132 + r33 * r136 + r37 * r137;
        f32(frame.sp + 0x50) = r29 * r142 + r33 * r146 + r37 * r138;
    }
    return ret(call(f_0034BDA8, 0x20E184, i32(self), frame.sp + 0x30, v13, -1));
}
DECOMP_PORT(0020DE68, kDiffNoResult)
