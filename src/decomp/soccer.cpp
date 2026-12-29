// Soccer: ball, goals, teams and their drivers.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00115AD0(void), f_00119290(void), f_0011B2E8(void), f_0011B960(void), f_0011BB98(void), f_0011C278(void), f_0011C490(void);
void f_0011DB60(void), f_0011DB88(void), f_0011DBB0(void), f_0011DBC0(void), f_0011DBD0(void), f_0011DBE0(void), f_0011E860(void);
void f_0011E880(void), f_0011E8C0(void), f_0011E960(void), f_0012A270(void), f_0012DC30(void), f_0012E870(void), f_0013E7B8(void);
void f_00144B60(void), f_00144BB0(void), f_00144BC0(void), f_0014A240(void), f_0014A2D8(void), f_0014C258(void), f_0014C268(void);
void f_0014C388(void), f_0014C6B8(void), f_0014C7F8(void), f_0014C818(void), f_0014F828(void), f_0014F8C0(void), f_0014FB00(void);
void f_0014FD80(void), f_0014FE00(void), f_0014FE78(void), f_0014FF68(void), f_0014FF98(void), f_0014FFF0(void), f_00150008(void);
void f_00150040(void), f_00150068(void), f_00150078(void), f_001500A8(void), f_00150DF0(void), f_00150E70(void), f_00151878(void);
void f_00151930(void), f_00175750(void), f_00179888(void), f_00179920(void), f_00179A08(void), f_00179AC0(void), f_0017B050(void);
void f_0017B470(void), f_0017B530(void), f_0017D898(void), f_0017DA48(void), f_0018A970(void), f_0018AA28(void), f_0018AA30(void);
void f_0018AA50(void), f_0018AA58(void), f_0018AA60(void), f_0018AA68(void), f_0018AA70(void), f_0018AA78(void), f_0018AA80(void);
void f_00197758(void), f_00197890(void), f_001A1668(void), f_001BBED0(void), f_001DA580(void), f_001DA9C8(void), f_00201368(void);
void f_00201938(void), f_00210FB8(void), f_002112E8(void), f_00211CB8(void), f_002979A8(void), f_00327610(void), f_00327878(void);
void f_003278D8(void), f_00331DF0(void), f_00331E48(void), f_0034DB70(void), f_0034DB80(void), f_0034DFE0(void), f_0034F710(void);
void f_0034F760(void), f_0034F888(void), f_0034F928(void), f_00354D08(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
void f_003A7068(void), f_003A70E0(void);
}

using namespace decomp_lang;

static void decomp_0014A240(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003278D8, 0x14A26C);
    int32_t i = 0;
    if (b > 0) {
        int32_t v21 = i * 0xC;
        for (;;) {
            call(f_00327610, 0x14A2A0, v21 + self, modulo(i + 1, b) * 0xC + self, c);
            ++i;
            v21 = i * 0xC;
            if (i >= b) break;
        }
    }
    return tail(frame, f_00327878);
}
DECOMP_PORT(0014A240, kDiffNoResult)

static void decomp_0014A2D0(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0014A2D0, 0)

static void decomp_0014A2D8(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r512;
    Num r514;
    Num r516;
    Num r517;
    Num r521;
    int32_t k;
    int32_t v525;
    Num r528;
    Num r533;
    Num r536;
    Num r539;
    Num r540;
    Num r541;
    Num r30;
    int32_t v546;
    Num r556;
    Num r47;
    Num r50;
    Num r57;
    Num r60;
    int32_t v71;
    Num r81;
    Num r84;
    Num r85;
    Num r86;
    Num r87;
    Num r91;
    Num r95;
    Num r111;
    Num r112;
    Num r113;
    Num r114;
    Num r117;
    Num r122;
    Num r129;
    Num r130;
    Num r139;
    Num r140;
    Num r141;
    Num r144;
    Num r145;
    int32_t v152;
    Num r167;
    Num r170;
    Num r171;
    Num r175;
    Num r186;
    Num r187;
    Num r195;
    Num r196;
    Num r197;
    Num r198;
    Num r201;
    Num r207;
    Num r221;
    Num r222;
    Num r223;
    Num r224;
    Num r225;
    Num r240;
    Num r245;
    Num r246;
    Num r250;
    Num r251;
    Num r252;
    Num r253;
    Num r254;
    Num r258;
    Num r262;
    Num r272;
    Num r276;
    Num r277;
    int32_t v287;
    int32_t v291;
    int32_t v293;
    int32_t v299;
    int32_t slot;
    int32_t car;
    Num r308;
    Num r309;
    Num r310;
    Num r317;
    Num r318;
    Num r319;
    Num r323;
    Num r324;
    Num r325;
    Num r338;
    Num r347;
    int32_t v356;
    int32_t v357;
    int32_t v360;
    int32_t v365;
    Num r367;
    Num r368;
    Num r369;
    Num r376;
    Num r377;
    Num r378;
    Num r382;
    Num r383;
    Num r384;
    Num r397;
    Num r406;
    int32_t i;
    Num r422;
    Num r429;
    int32_t v430;
    Num r431;
    Num r432;
    Num r434;
    Num r436;
    Num r437;
    Num r440;
    Num r441;
    int32_t v446;
    Num r448;
    Num r450;
    Num r452;
    Num r454;
    Num r455;
    int32_t j;
    Num r467;
    Num r472;
    Num r475;
    Num r482;
    Num r489;
    Num r490;
    Num r491;
    int32_t v492;
    Num r493;
    Num r494;
    Num r497;
    Num r500;
    Num r501;
    Num r502;
    int32_t v508;
    Num r510;
    f32(b) = 1.0471977f;
    r30 = call_f(f_0039BD68, 0x14A340, Num(0.52359885f));
    r47 = 0.075f / (r30 / call_f(f_0039BB28, 0x14A370, Num(f32(b) * 0.5f)));
    r50 = call_f(f_0039BD68, 0x14A384, Num(f32(b) * 0.375f));
    r57 = r50 / call_f(f_0039BB28, 0x14A394, Num(f32(b) * 0.375f));
    r60 = to_float(i32(0x3DC97C));
    if (c == 0) {
        v152 = i32(0x3CD5BC);
        f32(self + 0xC) = f32(v152 + 0xE8C) - f32(v152 + 0x79C);
        r167 = f32(v152 + 0xE90) - f32(v152 + 0x7A0);
        f32(self + 0x10) = r167;
        r170 = f32(v152 + 0xE94) - f32(v152 + 0x7A4);
        f32(self + 0x14) = r170;
        r171 = f32(self + 0xC);
        r175 = rsqrt(1.0f, r171 * r171 + r167 * r167 + r170 * r170);
        f32(self + 0xC) = r171 * r175;
        f32(self + 0x10) = f32(self + 0x10) * r175;
        f32(self + 0x14) = f32(self + 0x14) * r175;
        i32(self + 0x18) = 0;
        f32(self + 0x1C) = -1.0f;
        i32(self + 0x20) = 0;
        if (self != self + 0xC && self != self + 0x18) {
            r186 = f32(self + 0x18);
            f32(self) = f32(self + 0x10) * f32(self + 0x20) - f32(self + 0x14) * -1.0f;
            r187 = f32(self + 0xC);
            f32(self + 4) = f32(self + 0x14) * r186 - r187 * f32(self + 0x20);
            r195 = r187 * f32(self + 0x1C) - f32(self + 0x10) * r186;
        } else {
            r196 = f32(self + 0x10);
            r197 = f32(self + 0x20);
            r198 = f32(self + 0x14);
            r186 = f32(self + 0x18);
            r201 = f32(self + 0xC);
            r195 = r201 * -1.0f - r196 * r186;
            f32(self) = r196 * r197 - r198 * -1.0f;
            f32(self + 4) = r198 * r186 - r201 * r197;
        }
        f32(self + 8) = r195;
        if (self + 0xC != self + 0x18 && self + 0xC != self) {
            r207 = f32(self + 8);
            f32(self + 0xC) = f32(self + 0x1C) * r207 - f32(self + 0x20) * f32(self + 4);
            f32(self + 0x10) = f32(self + 0x20) * f32(self) - r186 * r207;
            f32(self + 0x14) = f32(self + 0x18) * f32(self + 4) - f32(self + 0x1C) * f32(self);
        } else {
            r221 = f32(self + 0x20);
            r222 = f32(self + 0x1C);
            r223 = f32(self + 8);
            r224 = f32(self + 4);
            r225 = f32(self);
            f32(self + 0xC) = r222 * r223 - r221 * r224;
            f32(self + 0x14) = r186 * r224 - r222 * r225;
            f32(self + 0x10) = r221 * r225 - r186 * r223;
        }
    } else {
        v71 = i32(0x3CD5BC);
        r81 = f32(v71 + 0xE8C) - f32(v71 + 0x79C);
        f32(self) = r81;
        r84 = f32(v71 + 0xE90) - f32(v71 + 0x7A0);
        f32(self + 4) = r84;
        r85 = f32(v71 + 0xE94);
        r86 = f32(v71 + 0x7A4);
        i32(self + 0x18) = 0;
        r87 = r85 - r86;
        r91 = rsqrt(1.0f, r81 * r81 + r84 * r84 + r87 * r87);
        f32(self + 8) = r87 * r91;
        f32(self) = r81 * r91;
        f32(self + 4) = r84 * r91;
        f32(self + 0x1C) = -1.0f;
        i32(self + 0x20) = 0;
        if (self + 0xC != self + 0x18 && self + 0xC != self) {
            r95 = f32(self + 8);
            f32(self + 0xC) = -1.0f * r95 - f32(self + 0x20) * f32(self + 4);
            f32(self + 0x10) = f32(self + 0x20) * f32(self) - f32(self + 0x18) * r95;
            f32(self + 0x14) = f32(self + 0x18) * f32(self + 4) - f32(self + 0x1C) * f32(self);
        } else {
            r111 = f32(self + 0x20);
            r112 = f32(self + 8);
            r113 = f32(self + 4);
            r114 = f32(self);
            r117 = f32(self + 0x18);
            f32(self + 0xC) = -1.0f * r112 - r111 * r113;
            f32(self + 0x14) = r117 * r113 - -1.0f * r114;
            f32(self + 0x10) = r111 * r114 - r117 * r112;
        }
        if (self == self + 0xC) {
            r122 = f32(self + 0x14);
        } else {
            if (self != self + 0x18) {
                r129 = f32(self + 0x18);
                f32(self) = f32(self + 0x10) * f32(self + 0x20) - f32(self + 0x14) * f32(self + 0x1C);
                r130 = f32(self + 0xC);
                f32(self + 4) = f32(self + 0x14) * r129 - r130 * f32(self + 0x20);
                f32(self + 8) = r130 * f32(self + 0x1C) - f32(self + 0x10) * r129;
                goto L14A738;
            }
            r122 = f32(self + 0x14);
        }
        r139 = f32(self + 0x1C);
        r140 = f32(self + 0x10);
        r141 = f32(self + 0x20);
        r144 = f32(self + 0x18);
        r145 = f32(self + 0xC);
        f32(self) = r140 * r141 - r122 * r139;
        f32(self + 4) = r122 * r144 - r145 * r141;
        f32(self + 8) = r145 * r139 - r140 * r144;
    }
L14A738:
    r240 = call_f(f_0039BB28, 0x14A754, Num(-0.78539824f));
    r245 = call_f(f_0039BD68, 0x14A760, Num(-0.78539824f));
    i32(frame.sp + 4) = 0;
    r246 = -r245;
    r250 = f32(frame.sp + 4);
    r251 = f32(self + 0xC);
    r252 = f32(self + 0x18);
    r253 = f32(self);
    r254 = f32(self + 0x1C);
    r258 = f32(self + 4);
    r262 = f32(self + 0x10);
    r272 = f32(self + 8);
    r276 = f32(self + 0x14);
    r277 = f32(self + 0x20);
    f32(self) = r253 * 1.0f + r251 * r250 + r252 * r250;
    f32(self + 0xC) = r253 * r250 + r251 * r240 + r252 * r245;
    f32(self + 0x18) = r253 * r250 + r251 * r246 + r252 * r240;
    f32(self + 4) = r258 * 1.0f + r262 * r250 + r254 * r250;
    f32(self + 0x10) = r258 * r250 + r262 * r240 + r254 * r245;
    f32(self + 0x1C) = r258 * r250 + r262 * r246 + r254 * r240;
    f32(self + 8) = r272 * 1.0f + r276 * r250 + r277 * r250;
    f32(self + 0x14) = r272 * r250 + r276 * r240 + r277 * r245;
    f32(self + 0x20) = r272 * r250 + r276 * r246 + r277 * r240;
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x14) = r245;
    f32(frame.sp + 0x1C) = r246;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = r240;
    i32(frame.sp + 0x18) = 0;
    f32(frame.sp + 0x20) = r240;
    i32(frame.sp + 0x6C) = 0;
    v287 = call(f_0012A270, 0x14A854);
    v291 = v287 - 1;
    if (v287 > 0) {
        for (;;) {
            v293 = i32(frame.sp + 0x6C);
            i32(frame.sp + 0x6C) = v293 + 1;
            v299 = v293 * 0xC + frame.sp + 0x30;
            slot = call(f_00179920, 0x14A884, v291);
            car = call(f_00179A08, 0x14A88C, slot);
            if (v299 != car + 0x88) {
                r338 = f32(self + 0xC);
                f32(v299) = f32(car + 0x88) * f32(self) + f32(car + 0x8C) * f32(self + 4) + f32(car + 0x90) * f32(self + 8);
                r347 = f32(self + 0x18);
                f32(v299 + 4) = f32(car + 0x88) * r338 + f32(car + 0x8C) * f32(self + 0x10) + f32(car + 0x90) * f32(self + 0x14);
                f32(v299 + 8) = f32(car + 0x88) * r347 + f32(car + 0x8C) * f32(self + 0x1C) + f32(car + 0x90) * f32(self + 0x20);
            } else {
                r308 = f32(car + 0x88);
                r309 = f32(v299 + 4);
                r310 = f32(v299 + 8);
                r317 = f32(self + 0xC);
                r318 = f32(self + 0x14);
                r319 = f32(self + 0x10);
                r323 = f32(self + 0x18);
                r324 = f32(self + 0x1C);
                r325 = f32(self + 0x20);
                f32(car + 0x88) = r308 * f32(self) + r309 * f32(self + 4) + r310 * f32(self + 8);
                f32(v299 + 8) = r308 * r323 + r309 * r324 + r310 * r325;
                f32(v299 + 4) = r308 * r317 + r309 * r319 + r310 * r318;
            }
            v356 = v291;
            --v291;
            if (v356 <= 0) break;
        }
    }
    v357 = i32(frame.sp + 0x6C);
    v360 = i32(0x3CD5B0);
    v365 = v357 * 0xC + frame.sp + 0x30;
    i32(frame.sp + 0x6C) = v357 + 1;
    if (v365 != v360 + 0x88) {
        r397 = f32(self + 0xC);
        f32(v365) = f32(v360 + 0x88) * f32(self) + f32(v360 + 0x8C) * f32(self + 4) + f32(v360 + 0x90) * f32(self + 8);
        r406 = f32(self + 0x18);
        f32(v365 + 4) = f32(v360 + 0x88) * r397 + f32(v360 + 0x8C) * f32(self + 0x10) + f32(v360 + 0x90) * f32(self + 0x14);
        f32(v365 + 8) = f32(v360 + 0x88) * r406 + f32(v360 + 0x8C) * f32(self + 0x1C) + f32(v360 + 0x90) * f32(self + 0x20);
    } else {
        r367 = f32(v360 + 0x88);
        r368 = f32(v365 + 4);
        r369 = f32(v365 + 8);
        r376 = f32(self + 0xC);
        r377 = f32(self + 0x14);
        r378 = f32(self + 0x10);
        r382 = f32(self + 0x18);
        r383 = f32(self + 0x1C);
        r384 = f32(self + 0x20);
        f32(v360 + 0x88) = r367 * f32(self) + r368 * f32(self + 4) + r369 * f32(self + 8);
        f32(v365 + 8) = r367 * r382 + r368 * r383 + r369 * r384;
        f32(v365 + 4) = r367 * r376 + r368 * r378 + r369 * r377;
    }
    i = 1;
    r422 = call_f(f_0039BD68, 0x14AA98, Num(f32(b) * 0.5f));
    r429 = r422 / call_f(f_0039BB28, 0x14AAA8, Num(f32(b) * 0.5f));
    v430 = i32(frame.sp + 0x6C);
    r431 = f32(frame.sp + 0x38);
    r432 = f32(frame.sp + 0x30);
    r434 = r431;
    r436 = r434;
    r437 = -r429;
    r440 = r432 - r431 * r429;
    r441 = r432 - r431 * r437;
    if (1 < v430) {
        for (;;) {
            v446 = i * 0xC;
            r448 = f32(frame.sp + v446 + 0x38);
            r450 = f32(frame.sp + v446 + 0x30);
            r452 = r450 - r448 * r437;
            if (!(r452 < r441)) {
                r454 = r448 * r429;
            } else {
                r441 = r452;
                r436 = r448;
                r454 = r448 * r429;
            }
            r455 = r450 - r454;
            ++i;
            if (r440 < r455) {
                r440 = r455;
                r434 = r448;
            }
            if (i >= v430) break;
        }
    }
    j = 1;
    r467 = ((r441 + r440) * 0.5f - r440) / r429;
    r472 = r440 + (r434 - r467) * r47;
    r475 = (r441 - (r436 - r467) * r47 + r472) * 0.5f;
    f32(self + 0x24) = r475;
    r482 = call_f(f_0039BD68, 0x14ABA4, Num(f32(b) * 0.375f));
    r489 = r482 / call_f(f_0039BB28, 0x14ABB4, Num(f32(b) * 0.375f));
    r490 = f32(frame.sp + 0x38);
    r491 = f32(frame.sp + 0x34);
    v492 = i32(frame.sp + 0x6C);
    r493 = r490;
    r494 = r490;
    r497 = -r489;
    r500 = r491 - r490 * r489;
    r501 = r491 - r490 * r497;
    if (1 >= v492) {
        r502 = f32(self + 0x24);
        r521 = r501 + r500;
    } else {
        r502 = f32(self + 0x24);
        for (;;) {
            v508 = j * 0xC;
            r510 = f32(frame.sp + v508 + 0x38);
            r512 = f32(frame.sp + v508 + 0x34);
            r514 = r512 - r510 * r497;
            if (!(r514 < r501)) {
                r516 = r510 * r489;
            } else {
                r501 = r514;
                r494 = r510;
                r516 = r510 * r489;
            }
            r517 = r512 - r516;
            ++j;
            if (r500 < r517) {
                r500 = r517;
                r493 = r510;
            }
            if (j >= v492) {
                r521 = r501 + r500;
                break;
            }
        }
    }
    k = 1;
    v525 = 1 < v492;
    r528 = (r521 * 0.5f - r500) / r489;
    r533 = r500 + (r493 - r528) * (max(100.0f, r60 * 0.075f) / (r60 * r57));
    r536 = (r501 - (r494 - r528) * (0.075f / r57) + r533) * 0.5f;
    f32(self + 0x28) = r536;
    r539 = min((r536 - r533) / r489, (r475 - r472) / r429);
    f32(self + 0x2C) = r539;
    if (v525 == 0) {
        r540 = r539;
        r541 = r536;
    } else {
        r540 = r539;
        r541 = r536;
        for (;;) {
            v546 = k * 0xC;
            ++k;
            v525 = v546 + frame.sp + 0x38;
            r490 = min(f32(v525), r490);
            if (k >= v492) break;
        }
    }
    r556 = min(r490 - 20.0f, r540);
    f32(self + 0x2C) = r556;
    f32(self + 0x24) = r502 * f32(self) + r541 * f32(self + 0xC) + r556 * f32(self + 0x18);
    f32(self + 0x2C) = r502 * f32(self + 8) + r541 * f32(self + 0x14) + r556 * f32(self + 0x20);
    f32(self + 0x28) = r502 * f32(self + 4) + r541 * f32(self + 0x10) + r556 * f32(self + 0x1C);
    return ret_f(r556, v525);
}
DECOMP_PORT(0014A2D8, kDiffFloatRet | kDiffNoResult)

static void decomp_0014ADA8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r57;
    int32_t v187;
    Num r189;
    Num r65;
    int32_t v20 = i32(0x3CD5BC);
    int32_t v21 = i32(0x3CD5B0);
    f32(b) = 1.0471977f;
    f32(self + 0xC) = f32(v20 + 0xE8C) - f32(v20 + 0x79C);
    Num r37 = f32(v20 + 0xE90) - f32(v20 + 0x7A0);
    f32(self + 0x10) = r37;
    Num r40 = f32(v20 + 0xE94) - f32(v20 + 0x7A4);
    f32(self + 0x14) = r40;
    Num r41 = f32(self + 0xC);
    Num r45 = rsqrt(1.0f, r41 * r41 + r37 * r37 + r40 * r40);
    f32(self + 0xC) = r41 * r45;
    f32(self + 0x10) = f32(self + 0x10) * r45;
    f32(self + 0x14) = f32(self + 0x14) * r45;
    i32(self + 0x18) = 0;
    f32(self + 0x1C) = -1.0f;
    i32(self + 0x20) = 0;
    if (self != self + 0xC && self != self + 0x18) {
        Num r56 = f32(self + 0x18);
        f32(self) = f32(self + 0x10) * f32(self + 0x20) - f32(self + 0x14) * -1.0f;
        r57 = f32(self + 0xC);
        f32(self + 4) = f32(self + 0x14) * r56 - r57 * f32(self + 0x20);
        r65 = r57 * f32(self + 0x1C) - f32(self + 0x10) * r56;
    } else {
        Num r66 = f32(self + 0x20);
        Num r67 = f32(self + 0x14);
        Num r68 = f32(self + 0x10);
        Num r71 = f32(self + 0x18);
        r57 = f32(self + 0xC);
        r65 = r57 * -1.0f - r68 * r71;
        f32(self) = r68 * r66 - r67 * -1.0f;
        f32(self + 4) = r67 * r71 - r57 * r66;
    }
    f32(self + 8) = r65;
    if (self + 0x18 != self && self + 0x18 != self + 0xC) {
        Num r79 = f32(self + 8);
        f32(self + 0x18) = f32(self + 4) * f32(self + 0x14) - r79 * f32(self + 0x10);
        f32(self + 0x1C) = r79 * r57 - f32(self) * f32(self + 0x14);
        f32(self + 0x20) = f32(self) * f32(self + 0x10) - f32(self + 4) * f32(self + 0xC);
    } else {
        Num r93 = f32(self + 0x10);
        Num r94 = f32(self + 0x14);
        Num r95 = f32(self + 4);
        Num r96 = f32(self + 8);
        Num r97 = f32(self);
        f32(self + 0x18) = r95 * r94 - r96 * r93;
        f32(self + 0x20) = r97 * r93 - r95 * r57;
        f32(self + 0x1C) = r96 * r57 - r97 * r94;
    }
    Num r111 = 1.0471977f * 0.5f;
    Num r115 = call_f(f_0039BB28, 0x14AFD8, Num(-0.52359885f));
    Num r120 = call_f(f_0039BD68, 0x14AFE4, Num(-0.52359885f));
    i32(frame.sp + 4) = 0;
    Num r121 = -r120;
    Num r125 = f32(frame.sp + 4);
    Num r127 = f32(self + 0xC);
    Num r128 = f32(self + 0x18);
    Num r129 = f32(self + 0x10);
    Num r130 = f32(self + 0x1C);
    Num r131 = f32(self + 0x14);
    Num r132 = f32(self + 0x20);
    Num r133 = f32(self);
    Num r134 = f32(self + 4);
    Num r138 = f32(self + 8);
    f32(self + 0xC) = r133 * r125 + r127 * r115 + r128 * r120;
    f32(self) = r133 * 1.0f + r127 * r125 + r128 * r125;
    f32(self + 0x18) = r133 * r125 + r127 * r121 + r128 * r115;
    f32(self + 4) = r134 * 1.0f + r129 * r125 + r130 * r125;
    f32(self + 0x10) = r134 * r125 + r129 * r115 + r130 * r120;
    f32(self + 0x1C) = r134 * r125 + r129 * r121 + r130 * r115;
    f32(self + 8) = r138 * 1.0f + r131 * r125 + r132 * r125;
    f32(self + 0x14) = r138 * r125 + r131 * r115 + r132 * r120;
    f32(self + 0x20) = r138 * r125 + r131 * r121 + r132 * r115;
    f32(frame.sp + 0x10) = r115;
    f32(frame.sp + 0x20) = r115;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x14) = r120;
    i32(frame.sp + 0x18) = 0;
    f32(frame.sp + 0x1C) = r121;
    Num r163 = f32(v21 + 0x88);
    f32(frame.sp + 0x30) = r163;
    Num r164 = f32(v21 + 0x90);
    f32(frame.sp + 0x34) = r164;
    Num r166 = r163 - f32(v20 + 0x24);
    f32(frame.sp + 0x40) = r166;
    Num r168 = r164 - f32(v20 + 0x28);
    f32(frame.sp + 0x44) = r168;
    Num r169 = f32(v20 + 0xB0);
    Num r172 = r169 * r166 + f32(v20 + 0xB4) * r168;
    Num r175 = f32(v20 + 0x24) + r169 * r172;
    f32(frame.sp + 0x50) = r175;
    Num r176 = f32(v20 + 0xB4);
    Num r177 = f32(v20 + 0x28);
    f32(self + 0x24) = r175;
    f32(frame.sp + 0x54) = r177 + r176 * r172;
    f32(self + 0x28) = r125;
    f32(self + 0x2C) = f32(frame.sp + 0x54);
    f32(self + 0x28) = f32(v21 + 0x8C);
    Num r184 = call_f(f_0039BB28, 0x14B14C, r111);
    call(f_0039BD68, 0x14B158, r111);
    v187 = result();
    r189 = result_f();
    Num r206 = -((f32(v20 + 0xC0) * 0.5f + 10.0f) * (r184 / r189));
    f32(self + 0x24) = f32(self + 0x24) + f32(self + 0x18) * r206;
    f32(self + 0x28) = f32(self + 0x28) + f32(self + 0x1C) * r206;
    Num r217 = f32(self + 0x20) * r206;
    f32(self + 0x2C) = f32(self + 0x2C) + r217;
    return ret_f(r217, v187);
}
DECOMP_PORT(0014ADA8, kDiffFloatRet)

static void decomp_0014B1E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0014A2D8, self, b, 1);
}
DECOMP_PORT(0014B1E8, kDiffNoResult)

static void decomp_0014C0F0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x14C104, 0x446EB8);
    Num r10 = f32(0x3F0FF4);
    i32(0x446E88) = (int32_t)0xFF2020A0u;
    i32(0x446E9C) = 0x7F000000;
    i32(0x446E90) = (int32_t)0xFFFF0000u;
    i32(0x446E8C) = (int32_t)0xFFA02020u;
    i32(0x446EB4) = (int32_t)0xFFFF0000u;
    f32(0x446E94) = r10;
    i32(0x446EA4) = 0x7B;
    i32(0x446EA0) = 0;
    i32(0x446EB0) = 0;
    f32(0x446E98) = r10;
    i32(0x446EA8) = 0;
    i32(0x446EAC) = 0;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(0014C0F0, kDiffFloatRet)

static void decomp_0014C188(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x14C1A4, 0x1E0, 0x3F5228 /* "SoccerBall" */);
    call(f_0017D898, 0x14C1B0, v7);
    i32(0x3CD5B0) = v7;
    i32(v7 + 0x98) = 0x3F5380;
    i32(v7 + 0x1DC) = 0;
    return ret(v7);
}
DECOMP_PORT(0014C188, 0)

static void decomp_0014C1E0(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x14C1FC, 0x30, 0x3F5210 /* "Soccer" */);
    call(f_00197890, 0x14C208, v7);
    i32(v7 + 0x10) = -1;
    i32(v7) = 0x3F5320;
    i32(v7 + 0x18) = 0;
    i32(v7 + 0x1C) = 0;
    i32(v7 + 0xC) = 0;
    i32(v7 + 4) = -1;
    i32(v7 + 8) = -1;
    i32(v7 + 0x14) = -1;
    i32(v7 + 0x2C) = 0;
    call(f_0014FE00, 0x14C240, v7);
    return ret(v7);
}
DECOMP_PORT(0014C1E0, 0)

static void decomp_0014C258(void) {
    return ret(i32(0x3CD5BC) + 0x24);
}
DECOMP_PORT(0014C258, 0)

static void decomp_0014C268(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v3;
    int32_t i;
    int32_t v9;
    int32_t v10;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v19;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    v3 = i32(0x3CD5BC);
    i = 0;
    v9 = 0;
    v10 = i32(v3 + 4);
    for (;;) {
        v12 = 0;
        if (v10 > 0) {
            v13 = i32(v3 + 4);
            v14 = v9 + v3 + 0xC4;
            v15 = v13 & 3;
            if (v13 > 0) {
                if (v15 == 0) {
                    v23 = i32(v14);
                    goto L14C30C;
                }
                if (v15 < 2) {
                    v22 = i32(v14);
                    goto L14C2F0;
                }
                v19 = i32(v14);
                if (v15 >= 3) {
                    v12 = 1;
                    if (i32(v19 + 0x68) == self) goto L14C348;
                    v14 += 0x15C;
                    v19 = i32(v14);
                }
                ++v12;
                if (i32(v19 + 0x68) == self) goto L14C348;
                v14 += 0x15C;
            }
            v22 = i32(v14);
L14C2F0:
            ++v12;
            if (i32(v22 + 0x68) == self) goto L14C348;
            v14 += 0x15C;
            if (v12 >= v13) goto L14C35C;
L14C308:
            for (;;) {
                v23 = i32(v14);
                break;
            }
L14C30C:
            v27 = i;
            if (i32(v23 + 0x68) == self) break;
            v27 = i;
            if (i32(i32(v14 + 0x15C) + 0x68) == self) break;
            v27 = i;
            if (i32(i32(v14 + 0x2B8) + 0x68) == self) break;
            v12 += 4;
            if (i32(i32(v14 + 0x414) + 0x68) != self) {
                v14 += 0x570;
                if (v12 < v13) goto L14C308;
                goto L14C35C;
            }
L14C348:
            v27 = i;
            break;
        }
L14C35C:
        ++i;
        v9 += 0x6F0;
        if (i >= 2) {
            call(f_00331DF0, 0x14C378, 0x3F4EA8 /* "SoccerMaster::GetDriverTeam: driver %d not found!" */, self, v12, i);
            v27 = -1;
            break;
        }
    }
    return ret(v27);
}
DECOMP_PORT(0014C268, 0)

static void decomp_0014C388(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v3;
    int32_t i;
    int32_t v9;
    int32_t v10;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v19;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v30;
    v3 = i32(0x3CD5BC);
    i = 0;
    v9 = 0;
    v10 = i32(v3 + 4);
    for (;;) {
        v12 = 0;
        if (v10 > 0) {
            v13 = i32(v3 + 4);
            v14 = v9 + v3 + 0xC4;
            v15 = v13 & 3;
            if (v13 > 0) {
                if (v15 == 0) {
                    v24 = i32(v14);
                    goto L14C434;
                }
                if (v15 < 2) {
                    v23 = i32(v14);
                    goto L14C414;
                }
                v19 = i32(v14);
                if (v15 >= 3) {
                    v12 = 1;
                    if (i32(v19 + 0x68) == self) break;
                    v14 += 0x15C;
                    v19 = i32(v14);
                }
                v22 = v12;
                if (i32(v19 + 0x68) == self) return ret(v22);
                v14 += 0x15C;
                ++v12;
            }
            v23 = i32(v14);
L14C414:
            v22 = v12;
            if (i32(v23 + 0x68) == self) return ret(v22);
            ++v12;
            v14 += 0x15C;
            if (v12 >= v13) goto L14C48C;
L14C430:
            for (;;) {
                v24 = i32(v14);
                break;
            }
L14C434:
            if (i32(v24 + 0x68) == self) {
                v22 = v12;
                return ret(v22);
            }
            v30 = v12 + 1;
            if (i32(i32(v14 + 0x15C) + 0x68) != self) {
                v30 = v12 + 2;
                if (i32(i32(v14 + 0x2B8) + 0x68) != self) {
                    v30 = v12 + 3;
                    if (i32(i32(v14 + 0x414) + 0x68) != self) {
                        v12 += 4;
                        v14 += 0x570;
                        if (v12 < v13) goto L14C430;
                        goto L14C48C;
                    }
                }
            }
            v22 = v30;
            return ret(v22);
        }
L14C48C:
        ++i;
        v9 += 0x6F0;
        if (i >= 2) {
            call(f_00331DF0, 0x14C4A8, 0x3F4E70 /* "SoccerMaster::GetDriverPosition: driver %d not found!" */, self, v12);
            break;
        }
    }
    v22 = 0;
    return ret(v22);
}
DECOMP_PORT(0014C388, 0)

static void decomp_0014C4B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v34;
    int32_t i;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t j;
    int32_t v26;
    int32_t v31;
    i = 0;
    if (i32(i32(0x3CD5BC) + 4) > 0) {
        v13 = 0x6F0;
        v14 = 0;
        v15 = i32(0x3CD5BC);
        for (;;) {
            ++i;
            if (i32(i32(v15 + v14 + 0xC4) + 0x68) == b) goto L14C558;
            v14 += 0x15C;
            if (i >= i32(v15 + 4)) break;
        }
    }
    j = 0;
    if (i32(i32(0x3CD5BC) + 4) > 0) {
        v13 = 0;
        v26 = 0x6F0;
        for (;;) {
            v15 = i32(0x3CD5BC);
            if (i32(i32(v15 + v26 + 0xC4) + 0x68) == b) goto L14C558;
            ++j;
            v26 += 0x15C;
            if (j >= i32(v15 + 4)) break;
        }
    }
    call(f_00331DF0, 0x14C598, 0x3F4E38 /* "SoccerMaster::FindGoalForDriver: driver %d not found!" */, b);
    i32(self) = 0;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    v34 = self;
    return ret(v34);
L14C558:
    v31 = v13 + v15;
    v33 = i32(v31 + 0x7A4);
    u64(self) = u64(v31 + 0x79C);
    i32(self + 8) = v33;
    v34 = self;
    return ret(v34);
}
DECOMP_PORT(0014C4B8, 0)

static void decomp_0014C5B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v34;
    int32_t i;
    int32_t v10;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t j;
    int32_t v26;
    int32_t v31;
    i = 0;
    v10 = i32(0x3CD5BC);
    if (i32(v10 + 4) > 0) {
        v13 = 0;
        v15 = 0;
        v16 = i32(0x3CD5BC);
        for (;;) {
            ++i;
            if (i32(i32(v16 + v15 + 0xC4) + 0x68) == b) goto L14C658;
            v15 += 0x15C;
            if (i >= i32(v16 + 4)) {
                v10 = i32(0x3CD5BC);
                break;
            }
        }
    }
    j = 0;
    if (i32(v10 + 4) > 0) {
        v13 = 0x6F0;
        v26 = 0x6F0;
        for (;;) {
            v16 = i32(0x3CD5BC);
            if (i32(i32(v16 + v26 + 0xC4) + 0x68) == b) goto L14C658;
            ++j;
            v26 += 0x15C;
            if (j >= i32(v16 + 4)) break;
        }
    }
    call(f_00331DF0, 0x14C698, 0x3F4E38 /* "SoccerMaster::FindGoalForDriver: driver %d not found!" */, b);
    i32(self) = 0;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    v34 = self;
    return ret(v34);
L14C658:
    v31 = v13 + v16;
    v33 = i32(v31 + 0x7A4);
    u64(self) = u64(v31 + 0x79C);
    i32(self + 8) = v33;
    v34 = self;
    return ret(v34);
}
DECOMP_PORT(0014C5B8, 0)

static void decomp_0014C6B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v3;
    int32_t i;
    int32_t v9;
    int32_t v10;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v21;
    int32_t v23;
    int32_t v25;
    int32_t v26;
    v3 = i32(0x3CD5BC);
    i = 0;
    v9 = 0;
    v10 = i32(v3 + 4);
    v12 = v3 + 0x7AC;
    for (;;) {
        v13 = 0;
        if (v10 > 0) {
            v14 = i32(v3 + 4);
            v15 = v12;
            v16 = v9 + v3 + 0xC4;
            v17 = v14 & 3;
            if (v14 > 0) {
                if (v17 == 0) {
                    v26 = i32(v16);
                    goto L14C774;
                }
                if (v17 < 2) {
                    v25 = i32(v16);
                    goto L14C754;
                }
                v21 = i32(v16);
                if (v17 >= 3) {
                    if (i32(v21 + 0x68) == self) {
                        v23 = i32(v12);
                        break;
                    }
                    v16 += 0x15C;
                    v13 = 1;
                    v21 = i32(v16);
                }
                ++v13;
                if (i32(v21 + 0x68) == self) goto L14C7B0;
                v16 += 0x15C;
            }
            v25 = i32(v16);
L14C754:
            ++v13;
            if (i32(v25 + 0x68) == self) goto L14C7B0;
            v16 += 0x15C;
            if (v13 >= v14) goto L14C7C4;
L14C770:
            for (;;) {
                v26 = i32(v16);
                break;
            }
L14C774:
            if (i32(v26 + 0x68) == self) {
                v23 = i32(v15);
                break;
            }
            if (i32(i32(v16 + 0x15C) + 0x68) == self) {
                v23 = i32(v15);
                break;
            }
            if (i32(i32(v16 + 0x2B8) + 0x68) == self) {
                v23 = i32(v15);
                break;
            }
            v13 += 4;
            if (i32(i32(v16 + 0x414) + 0x68) != self) {
                v16 += 0x570;
                if (v13 < v14) goto L14C770;
                goto L14C7C4;
            }
L14C7B0:
            v23 = i32(v15);
            break;
        }
L14C7C4:
        ++i;
        v9 += 0x6F0;
        v12 += 0x6F0;
        if (i >= 2) {
            call(f_00331DF0, 0x14C7E4, 0x3F4DF8 /* "SoccerMaster::MustDriverGoOverAndBack: driver %d not found!" */, self, v13);
            v23 = 0;
            break;
        }
    }
    return ret(v23);
}
DECOMP_PORT(0014C6B8, 0)

static void decomp_0014C7F8(void) {
    return ret(i32(i32(0x3CD5B0) + 0x1DC));
}
DECOMP_PORT(0014C7F8, 0)

static void decomp_0014C808(void) {
    return ret(i32(0x3CD5B0) + 0x104);
}
DECOMP_PORT(0014C808, 0)

static void decomp_0014C818(void) {
    return ret(i32(0x3CD5B0) + 0x88);
}
DECOMP_PORT(0014C818, 0)

static void decomp_0014C828(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0014C828, 0)

static void decomp_0014C830(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0014C830, 0)

static void decomp_0014C838(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x14C860, b, 0, 0x620);
    i8(b + 8) = 0;
    i32(b) = i32(self + 4) * 2;
    int32_t i = 0;
    if (i32(self + 4) * 2 > 0) {
        int32_t v23 = (int32_t)((uint32_t)i >> 0x1F);
        for (;;) {
            int32_t v27 = (i + v23) >> 1;
            int32_t v30 = i - v27 * 2;
            ++i;
            int32_t v39 = i32(self + (v27 * 0x15C + v30 * 0x6F0) + 0xC8);
            i32(v39 * 0xC + b + 0x10) = i32(self + v39 * 4 + 0xEB4) + 1;
            v23 = (int32_t)((uint32_t)i >> 0x1F);
            if (i >= i32(self + 4) * 2) break;
        }
    }
    int32_t v51 = i32(self + 8);
    i32(b + 4) = v51;
    return ret(v51);
}
DECOMP_PORT(0014C838, 0)

static void decomp_0014C910(void) {
    const int32_t c = arg(2);
    // reads register 2 on entry: v1
    i32(c + 0x38) = 0;
    return;
}
DECOMP_PORT(0014C910, 0)

static void decomp_0014C918(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    int32_t v4 = i32(self + 4);
    int32_t v7 = 0;
    if (v4 * 2 > 0) {
        int32_t i = 1;
        if (i32(self + 0xC8) != c) {
            for (;;) {
                int32_t v14 = (int32_t)((uint32_t)i >> 0x1F);
                if (i >= v4 * 2) break;
                int32_t v18 = (i + v14) >> 1;
                v29 = self + (i - v18 * 2) * 0x6F0 + v18 * 0x15C + 0xC4;
                ++i;
                if (i32(v29 + 4) == c) {
                    v7 = v29;
                    break;
                }
            }
        } else {
            v7 = self + 0xC4;
        }
    }
    int32_t v31 = v7 + 8;
    int32_t v34 = b;
    if (((v31 | b) & 7) == 0) {
        int32_t v40 = v7 + 0x48;
        for (;;) {
            uint64_t v42 = u64(v31 + 8);
            uint64_t v43 = u64(v31 + 0x10);
            uint64_t v44 = u64(v31 + 0x18);
            u64(v34) = u64(v31);
            u64(v34 + 8) = v42;
            u64(v34 + 0x10) = v43;
            u64(v34 + 0x18) = v44;
            v31 += 0x20;
            v34 += 0x20;
            if (v31 == v40) break;
        }
    } else {
        int32_t v35 = v7 + 0x48;
        for (;;) {
            uint64_t v37 = u64(v31 + 8);
            uint64_t v38 = u64(v31 + 0x10);
            uint64_t v39 = u64(v31 + 0x18);
            u64(v34) = u64(v31);
            u64(v34 + 8) = v37;
            u64(v34 + 0x10) = v38;
            u64(v34 + 0x18) = v39;
            v31 += 0x20;
            v34 += 0x20;
            if (v31 == v35) break;
        }
    }
    i32(v34) = i32(v31);
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT(0014C918, 0)

static void decomp_0014CA60(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    int32_t v121;
    call(f_0034F760, 0x14CA94);
    call(f_0034DFE0, 0x14CA9C, 4);
    call(f_0034DFE0, 0x14CAA4, 8);
    if (i32(self + 8) < 2) {
        i32(frame.sp + 0xA4) = self + 0x794;
        i32(frame.sp + 0xA8) = self + 0x798;
        i32(frame.sp + 0x8C) = self + 0x24;
        i32(frame.sp + 0x94) = self + 0x34;
        i32(frame.sp + 0x98) = self + 0x40;
        i32(frame.sp + 0xA0) = self + 0x50;
        i32(frame.sp + 0xAC) = self + 0x5C;
        i32(frame.sp + 0xB4) = self + 0x6C;
        i32(frame.sp + 0xB8) = self + 0x78;
        i32(frame.sp + 0xBC) = self + 0x88;
        i32(frame.sp + 0xC0) = self + 0x94;
        i32(frame.sp + 0x80) = self + 0xA4;
    } else {
        if (i32(0x3CD5B8) == 0) {
            i32(frame.sp + 0x90) = frame.sp + 0x10;
            i32(frame.sp + 0x84) = self + 0xEA4;
            i32(frame.sp + 0x88) = self + 0xEA8;
            i32(frame.sp + 0xA4) = self + 0x794;
            i32(frame.sp + 0xA8) = self + 0x798;
            i32(frame.sp + 0x8C) = self + 0x24;
            i32(frame.sp + 0x94) = self + 0x34;
            i32(frame.sp + 0x98) = self + 0x40;
            i32(frame.sp + 0xA0) = self + 0x50;
            i32(frame.sp + 0xAC) = self + 0x5C;
            i32(frame.sp + 0xB4) = self + 0x6C;
            i32(frame.sp + 0xB8) = self + 0x78;
            i32(frame.sp + 0xBC) = self + 0x88;
            i32(frame.sp + 0xC0) = self + 0x94;
            i32(frame.sp + 0x80) = self + 0xA4;
        } else {
            i32(frame.sp + 0x90) = frame.sp + 0x10;
            i32(frame.sp + 0x84) = self + 0xEA4;
            i32(frame.sp + 0x88) = self + 0xEA8;
            i32(frame.sp + 0xA4) = self + 0x794;
            i32(frame.sp + 0xA8) = self + 0x798;
            i32(frame.sp + 0x8C) = self + 0x24;
            i32(frame.sp + 0x94) = self + 0x34;
            i32(frame.sp + 0x98) = self + 0x40;
            i32(frame.sp + 0xA0) = self + 0x50;
            i32(frame.sp + 0xAC) = self + 0x5C;
            i32(frame.sp + 0xB4) = self + 0x6C;
            i32(frame.sp + 0xB8) = self + 0x78;
            i32(frame.sp + 0xBC) = self + 0x88;
            i32(frame.sp + 0xC0) = self + 0x94;
            i32(frame.sp + 0x80) = self + 0xA4;
            f32(0x446E08) = -2.5f;
            f32(0x446E0C) = 0.0f;
            f32(0x446E10) = -2.5f;
            i32(0x446E1C) = (int32_t)0xFF000000u;
            i32(0x446E14) = 0;
            f32(0x446E20) = 0.0f;
            f32(0x446E24) = 0.0f;
            f32(0x446E28) = 2.5f;
            f32(0x446E44) = 0.0f;
            f32(0x446E2C) = 0.0f;
            f32(0x446E30) = -2.5f;
            i32(0x446E3C) = (int32_t)0xFF000000u;
            i32(0x446E34) = 0;
            f32(0x446E40) = 1.0f;
            f32(0x446E48) = -2.5f;
            f32(0x446E64) = 1.0f;
            f32(0x446E4C) = 0.0f;
            f32(0x446E50) = 2.5f;
            i32(0x446E5C) = (int32_t)0xFF000000u;
            i32(0x446E54) = 0;
            f32(0x446E60) = 0.0f;
            f32(0x446E68) = 2.5f;
            f32(0x446E84) = 1.0f;
            f32(0x446E6C) = 0.0f;
            f32(0x446E70) = 2.5f;
            i32(0x446E7C) = (int32_t)0xFF000000u;
            i32(0x446E74) = 0;
            f32(0x446E80) = 1.0f;
            i32(0x3CD5B8) = 0;
        }
        int32_t v78 = i32(0x3F5140);
        u64(frame.sp) = u64(0x3F5138);
        i32(frame.sp + 8) = v78;
        int32_t v83 = i32(frame.sp + 0x90);
        int32_t v84 = 0;
        f32(frame.sp + 0x10) = 1.0f;
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
        i32(frame.sp + 0x1C) = 0;
        f32(v83 + 0x10) = 1.0f;
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        f32(v83 + 0x20) = 1.0f;
        int32_t v85 = i32(self + 4);
        for (;;) {
            int32_t i = 0;
            if (v85 <= 0) {
                i32(frame.sp + 0xB0) = v84 + 1;
                v84 = i32(frame.sp + 0xB0);
            } else {
                i32(frame.sp + 0x9C) = frame.sp + 0x34;
                int32_t v89 = v84 * 4;
                i32(frame.sp + 0xB0) = v84 + 1;
                for (;;) {
                    int32_t v101 = self + v84 * 0x6F0 + i * 0x15C + 0xC4;
                    if (i32(i32(v101)) != 0x51) {
                        v121 = i32(v89 + 0x446E88);
                    } else {
                        int32_t v110 = i32(v89 + 0x446E88);
                        v121 = (int32_t)((uint32_t)(v110 & 0xFF) >> 1) | (v110 & (int32_t)0xFF000000u) | (((int32_t)((uint32_t)(v110 & 0xFF0000) >> 1) & 0xFF0000) | ((int32_t)((uint32_t)v110 >> 1) & 0x7F00));
                    }
                    ++i;
                    int32_t car = call(f_00179A08, 0x14CD84, i32(v101 + 4));
                    int32_t v132 = i32(0x3CD5C0);
                    int32_t v134 = i32(car + 0x90);
                    u64(frame.sp + 0x34) = u64(car + 0x88);
                    i32(frame.sp + 0x3C) = v134;
                    call(f_0034F928, 0x14CDB0, v132, i32(frame.sp + 0x90));
                    i32(0x446E78) = v121;
                    i32(0x446E18) = v121;
                    i32(0x446E58) = v121;
                    i32(0x446E38) = v121;
                    call(f_0034DB70, 0x14CDD8, 0x446E08, kKeep, frame.sp, 6);
                    call(f_0034F888, 0x14CDE0);
                    call(f_0034DB80, 0x14CDEC, i32(frame.sp + 0x9C), v101 + 0x150);
                    call(f_002979A8, 0x14CE10, v101 + 0x150, v101 + 0x154, to_int(f32(v101 + 0x150)), to_int(f32(v101 + 0x154)));
                    v85 = i32(self + 4);
                    if (i >= v85) {
                        v84 = i32(frame.sp + 0xB0);
                        break;
                    }
                }
            }
            if (v84 >= 2) {
                int32_t v169 = call(f_0014C818, 0x14CE50);
                call(f_0034DB80, 0x14CE5C, v169, i32(frame.sp + 0x84));
                int32_t v177 = i32(frame.sp + 0x84);
                call(f_002979A8, 0x14CE80, v177, i32(frame.sp + 0x88), to_int(f32(self + 0xEA4)), to_int(f32(v177 + 4)));
                break;
            }
        }
    }
    int32_t v203 = i32(0x446E88);
    call(f_0014A240, 0x14CF38, i32(i32(frame.sp + 0xA4)), i32(i32(frame.sp + 0xA8)), (int32_t)((uint32_t)(v203 & 0xFF) >> 1) | (v203 & (int32_t)0xFF000000u) | (((int32_t)((uint32_t)(v203 & 0xFF0000) >> 1) & 0xFF0000) | ((int32_t)((uint32_t)v203 >> 1) & 0x7F00)));
    int32_t v223 = i32(0x446E8C);
    call(f_0014A240, 0x14CF7C, i32(i32(frame.sp + 0xA4) + 0x6F0), i32(i32(frame.sp + 0xA8) + 0x6F0), (int32_t)((uint32_t)(v223 & 0xFF) >> 1) | (v223 & (int32_t)0xFF000000u) | (((int32_t)((uint32_t)(v223 & 0xFF0000) >> 1) & 0xFF0000) | ((int32_t)((uint32_t)v223 >> 1) & 0x7F00)));
    call(f_003278D8, 0x14CF84);
    int32_t v245 = i32(self + 0x3C);
    u64(frame.sp + 0x40) = u64(self + 0x34);
    i32(frame.sp + 0x48) = v245;
    int32_t v248 = i32(frame.sp + 0x8C);
    f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v248 + 8);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(v248 + 0xC);
    call(f_00327610, 0x14CFD4, i32(frame.sp + 0x94), frame.sp + 0x40, -1);
    int32_t v261 = i32(self + 0x58);
    u64(frame.sp + 0x40) = u64(self + 0x50);
    i32(frame.sp + 0x48) = v261;
    int32_t v265 = i32(frame.sp + 0x98);
    f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v265 + 8);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(v265 + 0xC);
    call(f_00327610, 0x14D024, i32(frame.sp + 0xA0), frame.sp + 0x40, -1);
    int32_t v277 = i32(self + 0x74);
    u64(frame.sp + 0x40) = u64(self + 0x6C);
    i32(frame.sp + 0x48) = v277;
    int32_t v281 = i32(frame.sp + 0xAC);
    f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v281 + 8);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(v281 + 0xC);
    call(f_00327610, 0x14D074, i32(frame.sp + 0xB4), frame.sp + 0x40, -1);
    int32_t v293 = i32(self + 0x90);
    u64(frame.sp + 0x40) = u64(self + 0x88);
    i32(frame.sp + 0x48) = v293;
    int32_t v297 = i32(frame.sp + 0xB8);
    f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v297 + 8);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(v297 + 0xC);
    call(f_00327610, 0x14D0C4, i32(frame.sp + 0xBC), frame.sp + 0x40, -1);
    int32_t v309 = i32(self + 0xAC);
    u64(frame.sp + 0x40) = u64(self + 0xA4);
    i32(frame.sp + 0x48) = v309;
    int32_t v313 = i32(frame.sp + 0xC0);
    f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v313 + 8);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(v313 + 0xC);
    call(f_00327610, 0x14D114, i32(frame.sp + 0x80), frame.sp + 0x40, -1);
    call(f_00327878, 0x14D11C);
    return ret(call(f_0034F710, 0x14D124));
}
DECOMP_PORT(0014CA60, 0)

static void decomp_0014D158(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v46;
    int32_t v10 = call(f_002112E8, 0x14D178, b);
    int32_t v13 = i32(self + 4);
    int32_t v15 = -1;
    int32_t i = 0;
    if (v13 * 2 > 0) {
        for (;;) {
            int32_t v24 = (i + (int32_t)((uint32_t)i >> 0x1F)) >> 1;
            int32_t v33 = v24 * 0x15C + (i - v24 * 2) * 0x6F0;
            ++i;
            if (i32(self + v33 + 0xC8) == v10) v15 = i32(self + v33 + 0x210);
            if (i >= v13 * 2 || v15 != -1) break;
        }
    }
    if (v15 != 1) {
        v46 = 0x3F5130;
    } else {
        v46 = 0x3F4BE0;
    }
    call(f_003A7068, 0x14D224, frame.sp, 0x3F5118 /* "You scored %d goal%s" */, v15, v46);
    call(f_0011E960, 0x14D230, frame.sp);
    return ret(1);
}
DECOMP_PORT(0014D158, 0)

static void decomp_0014D248(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call_at(i32(i32(self) + 0x40), 0x14D260, self);
    return ret(1);
}
DECOMP_PORT(0014D248, 0)

static void decomp_0014D270(void) {
    Frame frame(0x140);
    int32_t v337 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1037;
    int32_t v23;
    int32_t v51;
    int32_t v1097;
    int32_t i;
    Num r82;
    Num r88;
    Num r92;
    Num r96;
    int32_t m;
    Num r100;
    Num r101;
    Num r1127;
    Num r109;
    Num r1134;
    Num r1138;
    Num r115;
    Num r116;
    Num r1142;
    Num r1146;
    Num r1147;
    Num r1155;
    Num r1161;
    Num r1162;
    Num r165;
    Num r1211;
    int32_t v206;
    int32_t v208;
    int32_t v1252;
    int32_t v1254;
    Num r267;
    int32_t v274;
    int32_t v281;
    Num r1313;
    int32_t v1320;
    int32_t v1327;
    int32_t v328;
    int32_t v1374;
    Num r365;
    Num r368;
    Num r370;
    Num r371;
    int32_t v396;
    int32_t v1427;
    int32_t j;
    Num r426;
    int32_t v1451;
    Num r433;
    Num r437;
    Num r441;
    Num r445;
    Num r446;
    Num r454;
    int32_t n;
    Num r1481;
    Num r460;
    Num r461;
    Num r1488;
    Num r1492;
    Num r1496;
    Num r1500;
    Num r1501;
    Num r1509;
    Num r1515;
    Num r1516;
    Num r510;
    Num r1566;
    int32_t v551;
    int32_t v553;
    int32_t v1607;
    int32_t v1609;
    Num r612;
    int32_t v619;
    int32_t v626;
    Num r1668;
    int32_t v1675;
    int32_t v1682;
    int32_t v673;
    int32_t v1729;
    Num r741;
    int32_t v761;
    int32_t v1782;
    Num r1788;
    int32_t k;
    Num r797;
    Num r801;
    Num r805;
    Num r809;
    Num r810;
    Num r818;
    Num r824;
    Num r825;
    Num r874;
    int32_t v915;
    int32_t v917;
    Num r976;
    int32_t v983;
    int32_t v990;
    if (b == 0) {
        v23 = i32(self + 0xF04);
        if ((uint32_t)v23 >= (uint32_t)8) {
            v337 = call(f_00331DF0, 0x14EC98, 0x3F50E0 /* "Soccer game state is UNKNOWN (%d), not at all rad" */, v23);
        } else {
            if (v23 != 0) {
                if (v23 == 3 || v23 == 4) {
                    f32(frame.sp + 0x38) = call_f(f_0011DBC0, 0x14DD34) + 10.0f;
                    f32(frame.sp + 0x3C) = call_f(f_0011DBE0, 0x14DD40) + 10.0f;
                    f32(frame.sp + 0x40) = call_f(f_0011DBD0, 0x14DD4C) - 10.0f;
                    call(f_0011DBB0, 0x14DD58);
                    if (i32(self + 8) == 1) {
                        v1097 = call(f_0014C818, 0x14DD70);
                        f32(frame.sp) = f32(v1097);
                        f32(frame.sp + 4) = f32(v1097 + 8);
                        call(f_0011C490, 0x14DD8C, frame.sp, 0);
                    }
                    f32(frame.sp + 0x44) = call_f(f_0011E860, 0x14DD9C, 0x28);
                    m = 0;
                    f32(frame.sp + 0x48) = to_float(call(f_0011E880, 0x14DDB0, 0x11));
                    r1127 = call_f(f_0011E860, 0x14DDD4, 0x11);
                    r1134 = to_float(call(f_0011E880, 0x14DDE0, 0x16));
                    r1138 = call_f(f_0011E860, 0x14DDF4, 0x16);
                    r1142 = call_f(f_0011DBC0, 0x14DDFC);
                    r1146 = call_f(f_0011DBE0, 0x14DE04);
                    r1147 = r1142 + 3.0f;
                    r1155 = call_f(f_0011DBD0, 0x14DE10) - r1146;
                    r1161 = r1146 + r1155;
                    r1162 = f32(frame.sp + 0x48) * to_float(i32(self + 4)) + 6.0f;
                    call(f_0011C278, 0x14DE44, 0x7F000000, r1146, r1147, Num(206.0f), r1162);
                    call(f_0011C278, 0x14DE5C, 0x7F000000, Num(r1161 - 206.0f), r1147, Num(206.0f), r1162);
                    call(f_0011C278, 0x14DE84, 0x7F000000, Num(r1146 + 206.0f + 3.0f), r1147, Num(r1155 - 412.0f - 6.0f), r1162);
                    call(f_0014FD80, 0x14DEA0, self, Num(f32(frame.sp + 0x44)), Num(r1142 - r1162 * 0.5f));
                    if (i32(self + 4) <= 0) {
                        v1254 = i32(0x446E88);
                    } else {
                        for (;;) {
                            r1211 = r1142 - f32(frame.sp + 0x48) * to_float(m) - 3.0f;
                            call(f_0014FB00, 0x14DEF0, self, 0, m, Num(r1146 + 3.0f), r1211, r1127);
                            call(f_0014FB00, 0x14DF18, self, 1, m, Num(r1161 - 3.0f - 150.0f), r1211, r1127);
                            if (i32(self + 8) < 2) {
                                v1252 = i32(self + 4);
                            } else {
                                call(f_0014F8C0, 0x14DF40, self, 0, m, r1134, r1138);
                                call(f_0014F8C0, 0x14DF58, self, 1, m, r1134, r1138);
                                v1252 = i32(self + 4);
                            }
                            ++m;
                            v1254 = i32(0x446E88);
                            if (m >= v1252) break;
                        }
                    }
                    r1313 = r1142 - r1162 * 0.5f;
                    v1320 = ((int32_t)((uint32_t)v1254 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v1254 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                    call(f_0011B960, 0x14E0A0, v1320 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1254 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1254 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x12, 0x3F4D38, i32(self + 0x7B0), v1320, Num(f32(frame.sp + 0x44)), Num(r1146 + 206.0f - 3.0f), r1313);
                    v1327 = i32(0x446E8C);
                    v1374 = ((int32_t)((uint32_t)v1327 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v1327 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                    call(f_0011B960, 0x14E178, v1374 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1327 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1327 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x11, 0x3F4D38, i32(self + 0xEA0), v1374, Num(f32(frame.sp + 0x44)), Num(r1161 - 206.0f + 3.0f), r1313);
                    if (i32(self + 0xC) == 0) {
                        v1427 = self;
                    } else {
                        if (i32(self + 0x7AC) != 0) call(f_0011B960, 0x14E1D0, -256, 9, 0x3F4D58 /* "Take it over and back!" */, r1127, Num(f32(frame.sp + 0x3C)), Num(f32(frame.sp + 0x38) - f32(frame.sp + 0x48) * to_float(i32(self + 4) + 1)));
                        if (i32(self + 0xE9C) != 0) call(f_0011B960, 0x14E21C, -256, 0xA, 0x3F4D58 /* "Take it over and back!" */, r1127, Num(f32(frame.sp + 0x40)), Num(f32(frame.sp + 0x38) - f32(frame.sp + 0x48) * to_float(i32(self + 4) + 1)));
                        v1427 = self;
                    }
                    v337 = call(f_0014F828, 0x14E228, v1427, 0x28);
                    return ret(v337);
                }
                if (v23 == 5) {
                    f32(frame.sp + 0x4C) = call_f(f_0011DBC0, 0x14E240) + 10.0f;
                    f32(frame.sp + 0x50) = call_f(f_0011DBE0, 0x14E24C) + 10.0f;
                    f32(frame.sp + 0x54) = call_f(f_0011DBD0, 0x14E258) - 10.0f;
                    call(f_0011DBB0, 0x14E264);
                    if (i32(self + 8) == 1) {
                        v761 = call(f_0014C818, 0x14E27C);
                        f32(frame.sp) = f32(v761);
                        f32(frame.sp + 4) = f32(v761 + 8);
                        call(f_0011C490, 0x14E298, frame.sp, 0);
                    }
                    f32(frame.sp + 0x58) = call_f(f_0011E860, 0x14E2A8, 0x28);
                    k = 0;
                    f32(frame.sp + 0x5C) = to_float(call(f_0011E880, 0x14E2BC, 0x11));
                    r82 = call_f(f_0011E860, 0x14E2E0, 0x11);
                    r797 = to_float(call(f_0011E880, 0x14E2EC, 0x16));
                    r801 = call_f(f_0011E860, 0x14E300, 0x16);
                    r805 = call_f(f_0011DBC0, 0x14E308);
                    r809 = call_f(f_0011DBE0, 0x14E310);
                    r810 = r805 + 3.0f;
                    r818 = call_f(f_0011DBD0, 0x14E31C) - r809;
                    r824 = r809 + r818;
                    r825 = f32(frame.sp + 0x5C) * to_float(i32(self + 4)) + 6.0f;
                    call(f_0011C278, 0x14E350, 0x7F000000, r809, r810, Num(206.0f), r825);
                    call(f_0011C278, 0x14E368, 0x7F000000, Num(r824 - 206.0f), r810, Num(206.0f), r825);
                    call(f_0011C278, 0x14E390, 0x7F000000, Num(r809 + 206.0f + 3.0f), r810, Num(r818 - 412.0f - 6.0f), r825);
                    call(f_0014FD80, 0x14E3AC, self, Num(f32(frame.sp + 0x58)), Num(r805 - r825 * 0.5f));
                    if (i32(self + 4) <= 0) {
                        v917 = i32(0x446E88);
                    } else {
                        for (;;) {
                            r874 = r805 - f32(frame.sp + 0x5C) * to_float(k) - 3.0f;
                            call(f_0014FB00, 0x14E400, self, 0, k, Num(r809 + 3.0f), r874, r82);
                            call(f_0014FB00, 0x14E428, self, 1, k, Num(r824 - 3.0f - 150.0f), r874, r82);
                            if (i32(self + 8) < 2) {
                                v915 = i32(self + 4);
                            } else {
                                call(f_0014F8C0, 0x14E450, self, 0, k, r797, r801);
                                call(f_0014F8C0, 0x14E468, self, 1, k, r797, r801);
                                v915 = i32(self + 4);
                            }
                            ++k;
                            v917 = i32(0x446E88);
                            if (k >= v915) break;
                        }
                    }
                    r976 = r805 - r825 * 0.5f;
                    v983 = ((int32_t)((uint32_t)v917 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v917 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                    call(f_0011B960, 0x14E5B0, v983 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v917 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v917 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x12, 0x3F4D38, i32(self + 0x7B0), v983, Num(f32(frame.sp + 0x58)), Num(r809 + 206.0f - 3.0f), r976);
                    v990 = i32(0x446E8C);
                    v1037 = ((int32_t)((uint32_t)v990 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v990 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                    call(f_0011B960, 0x14E688, v1037 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v990 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v990 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x11, 0x3F4D38, i32(self + 0xEA0), v1037, Num(f32(frame.sp + 0x58)), Num(r824 - 206.0f + 3.0f), r976);
                    v337 = i32(self + 0xC);
                    if (v337 == 0) return ret(v337);
                    if (i32(self + 0x7AC) != 0) call(f_0011B960, 0x14E6E0, -256, 9, 0x3F4D58 /* "Take it over and back!" */, r82, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x4C) - f32(frame.sp + 0x5C) * to_float(i32(self + 4) + 1)));
                    v337 = i32(self + 0xE9C);
                    if (v337 == 0) return ret(v337);
                    r365 = f32(frame.sp + 0x5C);
                    r368 = f32(frame.sp + 0x4C);
                    r370 = to_float(i32(self + 4) + 1);
                    r371 = f32(frame.sp + 0x54);
                } else {
                    if (v23 == 6) {
                        f32(frame.sp + 0x60) = call_f(f_0011DBC0, 0x14E744) + 10.0f;
                        f32(frame.sp + 0x64) = call_f(f_0011DBE0, 0x14E750) + 10.0f;
                        f32(frame.sp + 0x68) = call_f(f_0011DBD0, 0x14E75C) - 10.0f;
                        call(f_0011DBB0, 0x14E768);
                        if (i32(self + 8) == 1) {
                            v396 = call(f_0014C818, 0x14E780);
                            f32(frame.sp) = f32(v396);
                            f32(frame.sp + 4) = f32(v396 + 8);
                            call(f_0011C490, 0x14E79C, frame.sp, 0);
                        }
                        f32(frame.sp + 0x6C) = call_f(f_0011E860, 0x14E7AC, 0x28);
                        j = 0;
                        f32(frame.sp + 0x70) = to_float(call(f_0011E880, 0x14E7C0, 0x11));
                        r426 = call_f(f_0011E860, 0x14E7E4, 0x11);
                        r433 = to_float(call(f_0011E880, 0x14E7F0, 0x16));
                        r437 = call_f(f_0011E860, 0x14E804, 0x16);
                        r441 = call_f(f_0011DBC0, 0x14E80C);
                        r445 = call_f(f_0011DBE0, 0x14E814);
                        r446 = r441 + 3.0f;
                        r454 = call_f(f_0011DBD0, 0x14E820) - r445;
                        r460 = r445 + r454;
                        r461 = f32(frame.sp + 0x70) * to_float(i32(self + 4)) + 6.0f;
                        call(f_0011C278, 0x14E854, 0x7F000000, r445, r446, Num(206.0f), r461);
                        call(f_0011C278, 0x14E86C, 0x7F000000, Num(r460 - 206.0f), r446, Num(206.0f), r461);
                        call(f_0011C278, 0x14E894, 0x7F000000, Num(r445 + 206.0f + 3.0f), r446, Num(r454 - 412.0f - 6.0f), r461);
                        call(f_0014FD80, 0x14E8B0, self, Num(f32(frame.sp + 0x6C)), Num(r441 - r461 * 0.5f));
                        if (i32(self + 4) <= 0) {
                            v553 = i32(0x446E88);
                        } else {
                            for (;;) {
                                r510 = r441 - f32(frame.sp + 0x70) * to_float(j) - 3.0f;
                                call(f_0014FB00, 0x14E900, self, 0, j, Num(r445 + 3.0f), r510, r426);
                                call(f_0014FB00, 0x14E928, self, 1, j, Num(r460 - 3.0f - 150.0f), r510, r426);
                                if (i32(self + 8) < 2) {
                                    v551 = i32(self + 4);
                                } else {
                                    call(f_0014F8C0, 0x14E950, self, 0, j, r433, r437);
                                    call(f_0014F8C0, 0x14E968, self, 1, j, r433, r437);
                                    v551 = i32(self + 4);
                                }
                                ++j;
                                v553 = i32(0x446E88);
                                if (j >= v551) break;
                            }
                        }
                        r612 = r441 - r461 * 0.5f;
                        v619 = ((int32_t)((uint32_t)v553 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v553 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                        call(f_0011B960, 0x14EAB0, v619 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v553 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v553 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x12, 0x3F4D38, i32(self + 0x7B0), v619, Num(f32(frame.sp + 0x6C)), Num(r445 + 206.0f - 3.0f), r612);
                        v626 = i32(0x446E8C);
                        v673 = ((int32_t)((uint32_t)v626 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v626 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                        call(f_0011B960, 0x14EB88, v673 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v626 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v626 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x11, 0x3F4D38, i32(self + 0xEA0), v673, Num(f32(frame.sp + 0x6C)), Num(r460 - 206.0f + 3.0f), r612);
                        if (i32(self + 0xC) != 0) {
                            if (i32(self + 0x7AC) != 0) call(f_0011B960, 0x14EBE0, -256, 9, 0x3F4D58 /* "Take it over and back!" */, r426, Num(f32(frame.sp + 0x64)), Num(f32(frame.sp + 0x60) - f32(frame.sp + 0x70) * to_float(i32(self + 4) + 1)));
                            if (i32(self + 0xE9C) != 0) call(f_0011B960, 0x14EC2C, -256, 0xA, 0x3F4D58 /* "Take it over and back!" */, r426, Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x60) - f32(frame.sp + 0x70) * to_float(i32(self + 4) + 1)));
                        }
                        r741 = to_float(0xB3 - call(f_0014FFF0, 0x14EC34, self)) * 0.016683351f;
                        goto L14EC68;
                    }
                    if (v23 == 7) {
                        v337 = call(f_00331DF0, 0x14EC84, 0x3F50A0 /* "Soccer game is over, why are you drawing a dashboard? :'(" */, v23);
                        return ret(v337);
                    }
                    f32(frame.sp + 0x24) = call_f(f_0011DBC0, 0x14D850) + 10.0f;
                    f32(frame.sp + 0x28) = call_f(f_0011DBE0, 0x14D85C) + 10.0f;
                    f32(frame.sp + 0x2C) = call_f(f_0011DBD0, 0x14D868) - 10.0f;
                    call(f_0011DBB0, 0x14D874);
                    if (i32(self + 8) == 1) {
                        v51 = call(f_0014C818, 0x14D88C);
                        f32(frame.sp) = f32(v51);
                        f32(frame.sp + 4) = f32(v51 + 8);
                        call(f_0011C490, 0x14D8A8, frame.sp, 0);
                    }
                    f32(frame.sp + 0x30) = call_f(f_0011E860, 0x14D8B8, 0x28);
                    i = 0;
                    f32(frame.sp + 0x34) = to_float(call(f_0011E880, 0x14D8CC, 0x11));
                    r82 = call_f(f_0011E860, 0x14D8F0, 0x11);
                    r88 = to_float(call(f_0011E880, 0x14D8FC, 0x16));
                    r92 = call_f(f_0011E860, 0x14D910, 0x16);
                    r96 = call_f(f_0011DBC0, 0x14D918);
                    r100 = call_f(f_0011DBE0, 0x14D920);
                    r101 = r96 + 3.0f;
                    r109 = call_f(f_0011DBD0, 0x14D92C) - r100;
                    r115 = r100 + r109;
                    r116 = f32(frame.sp + 0x34) * to_float(i32(self + 4)) + 6.0f;
                    call(f_0011C278, 0x14D960, 0x7F000000, r100, r101, Num(206.0f), r116);
                    call(f_0011C278, 0x14D978, 0x7F000000, Num(r115 - 206.0f), r101, Num(206.0f), r116);
                    call(f_0011C278, 0x14D9A0, 0x7F000000, Num(r100 + 206.0f + 3.0f), r101, Num(r109 - 412.0f - 6.0f), r116);
                    call(f_0014FD80, 0x14D9BC, self, Num(f32(frame.sp + 0x30)), Num(r96 - r116 * 0.5f));
                    if (i32(self + 4) <= 0) {
                        v208 = i32(0x446E88);
                    } else {
                        for (;;) {
                            r165 = r96 - f32(frame.sp + 0x34) * to_float(i) - 3.0f;
                            call(f_0014FB00, 0x14DA10, self, 0, i, Num(r100 + 3.0f), r165, r82);
                            call(f_0014FB00, 0x14DA38, self, 1, i, Num(r115 - 3.0f - 150.0f), r165, r82);
                            if (i32(self + 8) < 2) {
                                v206 = i32(self + 4);
                            } else {
                                call(f_0014F8C0, 0x14DA60, self, 0, i, r88, r92);
                                call(f_0014F8C0, 0x14DA78, self, 1, i, r88, r92);
                                v206 = i32(self + 4);
                            }
                            ++i;
                            v208 = i32(0x446E88);
                            if (i >= v206) break;
                        }
                    }
                    r267 = r96 - r116 * 0.5f;
                    v274 = ((int32_t)((uint32_t)v208 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v208 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                    call(f_0011B960, 0x14DBC0, v274 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v208 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v208 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x12, 0x3F4D38, i32(self + 0x7B0), v274, Num(f32(frame.sp + 0x30)), Num(r100 + 206.0f - 3.0f), r267);
                    v281 = i32(0x446E8C);
                    v328 = ((int32_t)((uint32_t)v281 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v281 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
                    call(f_0011B960, 0x14DC98, v328 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v281 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v281 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x11, 0x3F4D38, i32(self + 0xEA0), v328, Num(f32(frame.sp + 0x30)), Num(r115 - 206.0f + 3.0f), r267);
                    v337 = i32(self + 0xC);
                    if (v337 == 0) return ret(v337);
                    if (i32(self + 0x7AC) != 0) call(f_0011B960, 0x14DCF0, -256, 9, 0x3F4D58 /* "Take it over and back!" */, r82, Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x24) - f32(frame.sp + 0x34) * to_float(i32(self + 4) + 1)));
                    v337 = i32(self + 0xE9C);
                    if (v337 == 0) return ret(v337);
                    r365 = f32(frame.sp + 0x34);
                    r368 = f32(frame.sp + 0x24);
                    r370 = to_float(i32(self + 4) + 1);
                    r371 = f32(frame.sp + 0x2C);
                }
                v337 = call(f_0011B960, 0x14E72C, -256, 0xA, 0x3F4D58 /* "Take it over and back!" */, r82, r371, Num(r368 - r365 * r370));
                return ret(v337);
            }
            f32(frame.sp + 0x10) = call_f(f_0011DBC0, 0x14D2FC) + 10.0f;
            f32(frame.sp + 0x14) = call_f(f_0011DBE0, 0x14D308) + 10.0f;
            f32(frame.sp + 0x18) = call_f(f_0011DBD0, 0x14D314) - 10.0f;
            call(f_0011DBB0, 0x14D320);
            if (i32(self + 8) == 1) {
                v1451 = call(f_0014C818, 0x14D338);
                f32(frame.sp) = f32(v1451);
                f32(frame.sp + 4) = f32(v1451 + 8);
                call(f_0011C490, 0x14D354, frame.sp, 0);
            }
            f32(frame.sp + 0x1C) = call_f(f_0011E860, 0x14D364, 0x28);
            n = 0;
            f32(frame.sp + 0x20) = to_float(call(f_0011E880, 0x14D378, 0x11));
            r1481 = call_f(f_0011E860, 0x14D39C, 0x11);
            r1488 = to_float(call(f_0011E880, 0x14D3A8, 0x16));
            r1492 = call_f(f_0011E860, 0x14D3BC, 0x16);
            r1496 = call_f(f_0011DBC0, 0x14D3C4);
            r1500 = call_f(f_0011DBE0, 0x14D3CC);
            r1501 = r1496 + 3.0f;
            r1509 = call_f(f_0011DBD0, 0x14D3D8) - r1500;
            r1515 = r1500 + r1509;
            r1516 = f32(frame.sp + 0x20) * to_float(i32(self + 4)) + 6.0f;
            call(f_0011C278, 0x14D40C, 0x7F000000, r1500, r1501, Num(206.0f), r1516);
            call(f_0011C278, 0x14D424, 0x7F000000, Num(r1515 - 206.0f), r1501, Num(206.0f), r1516);
            call(f_0011C278, 0x14D44C, 0x7F000000, Num(r1500 + 206.0f + 3.0f), r1501, Num(r1509 - 412.0f - 6.0f), r1516);
            call(f_0014FD80, 0x14D468, self, Num(f32(frame.sp + 0x1C)), Num(r1496 - r1516 * 0.5f));
            if (i32(self + 4) <= 0) {
                v1609 = i32(0x446E88);
            } else {
                for (;;) {
                    r1566 = r1496 - f32(frame.sp + 0x20) * to_float(n) - 3.0f;
                    call(f_0014FB00, 0x14D4C0, self, 0, n, Num(r1500 + 3.0f), r1566, r1481);
                    call(f_0014FB00, 0x14D4E8, self, 1, n, Num(r1515 - 3.0f - 150.0f), r1566, r1481);
                    if (i32(self + 8) < 2) {
                        v1607 = i32(self + 4);
                    } else {
                        call(f_0014F8C0, 0x14D510, self, 0, n, r1488, r1492);
                        call(f_0014F8C0, 0x14D528, self, 1, n, r1488, r1492);
                        v1607 = i32(self + 4);
                    }
                    ++n;
                    v1609 = i32(0x446E88);
                    if (n >= v1607) break;
                }
            }
            r1668 = r1496 - r1516 * 0.5f;
            v1675 = ((int32_t)((uint32_t)v1609 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v1609 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
            call(f_0011B960, 0x14D674, v1675 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1609 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1609 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x12, 0x3F4D38, i32(self + 0x7B0), v1675, Num(f32(frame.sp + 0x1C)), Num(r1500 + 206.0f - 3.0f), r1668);
            v1682 = i32(0x446E8C);
            v1729 = ((int32_t)((uint32_t)v1682 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v1682 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
            call(f_0011B960, 0x14D74C, v1729 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1682 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v1682 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0x11, 0x3F4D38, i32(self + 0xEA0), v1729, Num(f32(frame.sp + 0x1C)), Num(r1515 - 206.0f + 3.0f), r1668);
            if (i32(self + 0xC) == 0) {
                v1782 = i32(self);
            } else {
                if (i32(self + 0x7AC) != 0) call(f_0011B960, 0x14D7A4, -256, 9, 0x3F4D58 /* "Take it over and back!" */, r1481, Num(f32(frame.sp + 0x14)), Num(f32(frame.sp + 0x10) - f32(frame.sp + 0x20) * to_float(i32(self + 4) + 1)));
                if (i32(self + 0xE9C) != 0) call(f_0011B960, 0x14D7F0, -256, 0xA, 0x3F4D58 /* "Take it over and back!" */, r1481, Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x10) - f32(frame.sp + 0x20) * to_float(i32(self + 4) + 1)));
                v1782 = i32(self);
            }
            r1788 = call_f_at(i32(v1782 + 0x34), 0x14D800, self);
            r741 = r1788 - to_float(i32(kRaceTick) - i32(self + 0xF08)) * 0.016683351f;
L14EC68:
            v337 = call(f_0011B2E8, 0x14EC70, -1, Num(max(0.1f, r741)));
        }
    }
    return ret(v337);
}
DECOMP_PORT(0014D270, 0)

static void decomp_0014ECE8(void) {
    return ret(0);
}
DECOMP_PORT(0014ECE8, 0)

static void decomp_0014ECF0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xF04) == 7);
}
DECOMP_PORT(0014ECF0, 0)

static void decomp_0014ED00(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xF04) == 2);
}
DECOMP_PORT(0014ED00, 0)

static void decomp_0014ED10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x28), 0x14ED28, self) ^ 1);
}
DECOMP_PORT(0014ED10, 0)

static void decomp_0014ED38(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v19;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v35;
    int32_t v39;
    int32_t v43;
    int32_t j;
    int32_t v57;
    int32_t v66;
    int32_t v68;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v77;
    int32_t v81;
    int32_t v85;
    int32_t k;
    int32_t v99;
    i = 0;
    for (;;) {
        v19 = i * 0x6F0;
        i32(v19 + self + 0x7A8) = -1;
        i32(v19 + self + 0x7AC) = 0;
        i32(v19 + self + 0x7B0) = 0;
        i32(v19 + self + 0x210) = 0;
        i32(v19 + self + 0x780) = 0;
        i32(v19 + self + 0x36C) = 0;
        i32(v19 + self + 0x4C8) = 0;
        i32(v19 + self + 0x624) = 0;
        ++i;
        if (i >= 2) {
            v24 = i32(self + 4);
            v25 = 0;
            i32(self + 0xEA4) = 0;
            i32(self + 0xEB0) = -1;
            v26 = v24 * 2;
            i32(self + 0xEAC) = 0;
            i32(self + 0xF04) = 0;
            i32(self + 0xF08) = -1;
            i32(self + 0xF14) = 0;
            i32(self + 0xEA8) = 0;
            if (v26 > 0) {
                v28 = self + 0x210;
                for (;;) {
                    v29 = v25 * 4;
                    v30 = v28;
                    v31 = v25 + 1;
                    v32 = v24;
                    v35 = 0;
                    if (v24 > 0) {
                        v39 = v35 * 0x15C;
                        for (;;) {
                            ++v35;
                            if (i32(self + v39 + 0xC8) == v25) {
                                v43 = v28 + v39;
                                goto L14EE68;
                            }
                            if (v35 >= v32) break;
                            v39 = v35 * 0x15C;
                        }
                    }
                    v28 = v30 + 0x6F0;
                    j = 0;
                    if (v32 > 0) {
                        v35 = j * 0x15C;
                        for (;;) {
                            ++j;
                            if (i32(self + v35 + 0x7B8) == v25) {
                                v43 = v28 + v35;
                                goto L14EE68;
                            }
                            v35 = j * 0x15C;
                            if (j >= v32) break;
                        }
                    }
                    v57 = -1;
                    call(f_00331DF0, 0x14EE94, 0x3F4DA0 /* "get_score_by_car: car %d not found!" */, v25, v35);
                    goto L14EE94;
L14EE68:
                    v57 = i32(v28 + 0x5A0) + i32(v43);
L14EE94:
                    v66 = self + v29 + 0xEB4;
                    i32(v66) = 0;
                    v24 = i32(self + 4);
                    v68 = 0;
                    if (v24 * 2 > 0) {
                        v72 = self + 0x210;
                        for (;;) {
                            v73 = v68 + 1;
                            v74 = v72;
                            v75 = v24;
                            v77 = 0;
                            if (v24 > 0) {
                                v81 = v77 * 0x15C;
                                for (;;) {
                                    ++v77;
                                    if (i32(self + v81 + 0xC8) == v68) {
                                        v85 = v72 + v81;
                                        goto L14EF38;
                                    }
                                    v81 = v77 * 0x15C;
                                    if (v77 >= v75) break;
                                }
                            }
                            v72 = v74 + 0x6F0;
                            k = 0;
                            if (v75 > 0) {
                                v77 = k * 0x15C;
                                for (;;) {
                                    ++k;
                                    if (i32(self + v77 + 0x7B8) == v68) {
                                        v85 = v72 + v77;
                                        goto L14EF38;
                                    }
                                    v77 = k * 0x15C;
                                    if (k >= v75) break;
                                }
                            }
                            call(f_00331DF0, 0x14EF5C, 0x3F4DA0 /* "get_score_by_car: car %d not found!" */, v68, v77);
                            v99 = -1;
                            goto L14EF60;
L14EF38:
                            v99 = i32(v72 + 0x5A0) + i32(v85);
L14EF60:
                            if (v57 >= v99) {
                                v24 = i32(self + 4);
                            } else {
                                i32(v66) = i32(v66) + 1;
                                v24 = i32(self + 4);
                            }
                            v68 = v73;
                            v72 = self + 0x210;
                            if (v68 >= v24 * 2) break;
                        }
                    }
                    v25 = v31;
                    v26 = v25 < v24 * 2;
                    v28 = self + 0x210;
                    if (v26 == 0) break;
                }
            }
            return ret(v26);
        }
    }
}
DECOMP_PORT(0014ED38, 0)

static void decomp_0014EFD0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    Num r256;
    Num r257;
    Num r268;
    int32_t v269;
    int32_t v14;
    Num r270;
    int32_t v20;
    Num r277;
    Num r278;
    int32_t v26;
    int32_t v297;
    int32_t v299;
    int32_t v301;
    int32_t v302;
    int32_t v303;
    int32_t v304;
    int32_t v305;
    int32_t v308;
    int32_t v312;
    int32_t v316;
    int32_t j;
    int32_t v330;
    int32_t v340;
    int32_t v342;
    int32_t v346;
    int32_t v347;
    int32_t v348;
    int32_t v349;
    int32_t v351;
    int32_t v355;
    int32_t v359;
    int32_t k;
    int32_t v373;
    int32_t v127;
    int32_t v132;
    int32_t i;
    int32_t v135;
    int32_t v140;
    int32_t v143;
    int32_t v146;
    int32_t contest_car;
    int32_t v155;
    int32_t car;
    int32_t v193;
    int32_t v196;
    int32_t v210;
    int32_t v212;
    int32_t v218;
    int32_t v222;
    int32_t v229;
    int32_t v231;
    int32_t v237;
    Num r247;
    Num r249;
    Num r251;
    v14 = i32(self + 0xF04);
    if ((uint32_t)v14 >= (uint32_t)8) {
        v20 = call(f_00331DF0, 0x14F734, 0x3F5080 /* "SoccerMaster: invalid state %d!" */, v14);
    } else {
        v20 = 0x3F5300;
        if (v14 == 1) {
            call(f_0014FF68, 0x14F070, self);
            i32(self + 0xF04) = 2;
        } else {
            if (v14 != 2) {
                if (v14 == 3) {
                    if (i32(self + 8) >= 2) call(f_00115AD0, 0x14F620, 0x1D, -1);
                    call(f_00150040, 0x14F628, self);
                    v20 = call(f_0014FFF0, 0x14F630, self) < 0xB3;
                    if (v20 != 0) return ret(v20);
                    i32(0x3CD5B4) = call(f_00179AC0, 0x14F644);
                    call(f_00175750, 0x14F650);
                    v20 = 4;
                    i32(self + 0xF04) = 4;
                    return ret(v20);
                }
                if (v14 == 4) {
                    if (i32(self + 8) >= 2) call(f_00115AD0, 0x14F674, 0x1D, -1);
                    v20 = call(f_00179AC0, 0x14F67C);
                    if (i32(0x3CD5B4) == v20) return ret(v20);
                    call(f_0014FF68, 0x14F690, self);
                    call(f_0014FE78, 0x14F698, self);
                    v20 = 5;
                    i32(self + 0xF04) = 5;
                    return ret(v20);
                }
                if (v14 == 5) {
                    if (i32(self + 8) >= 2) call(f_00115AD0, 0x14F6BC, 0x1D, -1);
                    v20 = call(f_00210FB8, 0x14F6C4);
                    if (v20 != 0) return ret(v20);
                    call(f_00150008, 0x14F6D4, self);
                    call(f_00150040, 0x14F6DC, self);
                    v20 = 6;
                    i32(self + 0xF04) = 6;
                    return ret(v20);
                }
                if (v14 == 6) {
                    if (i32(self + 8) >= 2) call(f_00115AD0, 0x14F700, 0x1D, -1);
                    v20 = call(f_0014FFF0, 0x14F708, self) < 0xB3;
                    if (v20 != 0) return ret(v20);
                    call(f_00150008, 0x14F71C, self);
                    v20 = 2;
                    i32(self + 0xF04) = 2;
                    return ret(v20);
                }
                if (v14 == 7) return ret(v20);
                if (i32(self + 0xF08) >= 0) {
                    v26 = i32(self + 8);
                } else {
                    i32(self + 0xF08) = i32(kRaceTick);
                    v26 = i32(self + 8);
                }
                if (v26 >= 2) call(f_00115AD0, 0x14F058, 0x1D, -1);
                v20 = call(f_0014FF68, 0x14F060, self);
                return ret(v20);
            }
        }
        if (i32(self + 8) >= 2) call(f_00115AD0, 0x14F090, 0x1D, -1);
        v127 = 0;
        i32(frame.sp + 0x30) = call(f_0014C7F8, 0x14F098);
        v132 = i32(self + 4);
        for (;;) {
            i = 0;
            if (v132 <= 0) {
                ++v127;
            } else {
                v135 = v127 + 1;
                for (;;) {
                    v140 = v127 * 0x6F0;
                    v143 = i * 0x15C;
                    v146 = i32(self + (v143 + v140) + 0xC8);
                    contest_car = call(f_001BBED0, 0x14F0E0, v146);
                    v155 = call_at(i32(i32(contest_car) + 0x10), 0x14F0F4, contest_car);
                    if (i32(v155 + 0x8C) == 0) {
                        car = call(f_00179A08, 0x14F11C, v146);
                        if (call(f_001500A8, 0x14F12C, self, car) != 0) call_at(i32(i32(car + 0x98) + 0x50), 0x14F150, car, self + v140 + v143 + 0xCC);
                        if (car != i32(frame.sp + 0x30)) {
                            v132 = i32(self + 4);
                        } else {
                            i32(self + v140 + 0x7A8) = i;
                            v132 = i32(self + 4);
                        }
                    } else {
                        call(f_00201368, 0x14F10C, v146, -1, 2);
                        v132 = i32(self + 4);
                    }
                    ++i;
                    if (i >= v132) {
                        v127 = v135;
                        break;
                    }
                }
            }
            if (v127 >= 2) {
                v193 = call(f_0014C818, 0x14F19C);
                v196 = i32(self + 0xC);
                if (v196 == 0 || i32(self + 0xE9C) == 0) {
                    if (call(f_00151878, 0x14F1D8, i32(self + 0x790), Num(f32(v193)), Num(f32(v193 + 8))) == 0) {
                        v196 = i32(self + 0xC);
                    } else {
                        v210 = i32(self + 0xC);
                        v212 = i32(self + 0xE98);
                        i32(self + 0xEA0) = i32(self + 0xEA0) + 1;
                        if (v212 >= 0) {
                            v218 = self + v212 * 0x15C + 0x900;
                            i32(v218) = i32(v218) + 1;
                        }
                        i32(self + 0xE9C) = v210;
                        i32(self + 0xEB0) = 1;
                        v196 = i32(self + 0xC);
                        if (v196 == 0) i32(self + 0xF04) = 3;
                    }
                }
                if (v196 == 0) {
                    v222 = i32(self + 0xE80);
                } else {
                    if (i32(self + 0x7AC) != 0) goto L14F2AC;
                    v222 = i32(self + 0xE80);
                }
                if (call(f_00151878, 0x14F254, v222, Num(f32(v193)), Num(f32(v193 + 8))) == 0) {
                    v196 = i32(self + 0xC);
                } else {
                    v229 = i32(self + 0xC);
                    v231 = i32(self + 0x7A8);
                    i32(self + 0x7B0) = i32(self + 0x7B0) + 1;
                    if (v231 >= 0) {
                        v237 = self + v231 * 0x15C + 0x210;
                        i32(v237) = i32(v237) + 1;
                    }
                    i32(self + 0x7AC) = v229;
                    i32(self + 0xEB0) = 0;
                    v196 = i32(self + 0xC);
                    if (v196 == 0) i32(self + 0xF04) = 3;
                }
L14F2AC:
                if (v196 != 0) {
                    if (i32(self + 0x7AC) != 0) {
                        r247 = f32(v193);
                        r249 = f32(self + 0x94);
                        f32(frame.sp) = r247;
                        r251 = f32(v193 + 8);
                        f32(frame.sp + 0x10) = r247 - r249;
                        f32(frame.sp + 4) = r251;
                        f32(frame.sp + 0x14) = r251 - f32(self + 0x98);
                        u64(frame.sp + 0x20) = u64(self + 0x9C);
                        r256 = f32(frame.sp + 0x24);
                        r257 = -f32(frame.sp + 0x20);
                        f32(frame.sp + 0x20) = r256;
                        f32(frame.sp + 0x24) = r257;
                        if (!(r256 * f32(frame.sp + 0x10) + r257 * f32(frame.sp + 0x14) < 0.0f)) i32(self + 0x7AC) = 0;
                    }
                    if (i32(self + 0xE9C) != 0) {
                        r268 = f32(v193);
                        v269 = 1;
                        f32(frame.sp) = r268;
                        r270 = f32(v193 + 8);
                        f32(frame.sp + 4) = r270;
                        f32(frame.sp + 0x10) = r268 - f32(self + 0x78);
                        f32(frame.sp + 0x14) = r270 - f32(self + 0x7C);
                        u64(frame.sp + 0x20) = u64(self + 0x80);
                        r277 = f32(frame.sp + 0x24);
                        r278 = -f32(frame.sp + 0x20);
                        f32(frame.sp + 0x20) = r277;
                        f32(frame.sp + 0x24) = r278;
                        if (!(r277 * f32(frame.sp + 0x10) + r278 * f32(frame.sp + 0x14) < 0.0f)) v269 = 0;
                        if (v269 == 1) i32(self + 0xE9C) = 0;
                    }
                }
                if (call(f_00151878, 0x14F3E4, i32(self + 0x20), Num(f32(v193)), Num(f32(v193 + 8))) == 0) {
                    i32(self + 0xE98) = -1;
                    i32(self + 0x7A8) = -1;
                    i32(self + 0xF04) = 1;
                }
                call(f_00150078, 0x14F408, self);
                v297 = i32(self + 4);
                v299 = 0;
                if (v297 * 2 > 0) {
                    v301 = self + 0x210;
                    for (;;) {
                        v302 = v299 * 4;
                        v303 = v301;
                        v304 = v299 + 1;
                        v305 = v297;
                        v308 = 0;
                        if (v297 > 0) {
                            v312 = v308 * 0x15C;
                            for (;;) {
                                ++v308;
                                if (i32(self + v312 + 0xC8) == v299) {
                                    v316 = v301 + v312;
                                    goto L14F4A0;
                                }
                                v312 = v308 * 0x15C;
                                if (v308 >= v305) break;
                            }
                        }
                        v301 = v303 + 0x6F0;
                        j = 0;
                        if (v305 > 0) {
                            v308 = j * 0x15C;
                            for (;;) {
                                ++j;
                                if (i32(self + v308 + 0x7B8) == v299) {
                                    v316 = v301 + v308;
                                    goto L14F4A0;
                                }
                                v308 = j * 0x15C;
                                if (j >= v305) break;
                            }
                        }
                        v330 = -1;
                        call(f_00331DF0, 0x14F4D0, 0x3F4DA0 /* "get_score_by_car: car %d not found!" */, v299, v308, v301, v299, v305, 0x6F0, v303);
                        goto L14F4D0;
L14F4A0:
                        v330 = i32(v301 + 0x5A0) + i32(v316);
L14F4D0:
                        v340 = self + v302 + 0xEB4;
                        i32(v340) = 0;
                        v297 = i32(self + 4);
                        v342 = 0;
                        if (v297 * 2 > 0) {
                            v346 = self + 0x210;
                            for (;;) {
                                v347 = v342 + 1;
                                v348 = v346;
                                v349 = v297;
                                v351 = 0;
                                if (v297 > 0) {
                                    v355 = v351 * 0x15C;
                                    for (;;) {
                                        ++v351;
                                        if (i32(self + v355 + 0xC8) == v342) {
                                            v359 = v346 + v355;
                                            goto L14F570;
                                        }
                                        v355 = v351 * 0x15C;
                                        if (v351 >= v349) break;
                                    }
                                }
                                v346 = v348 + 0x6F0;
                                k = 0;
                                if (v349 > 0) {
                                    v351 = k * 0x15C;
                                    for (;;) {
                                        ++k;
                                        if (i32(self + v351 + 0x7B8) == v342) {
                                            v359 = v346 + v351;
                                            goto L14F570;
                                        }
                                        v351 = k * 0x15C;
                                        if (k >= v349) break;
                                    }
                                }
                                call(f_00331DF0, 0x14F598, 0x3F4DA0 /* "get_score_by_car: car %d not found!" */, v342, v351, v346, v349, v342, 0x6F0, v348);
                                v373 = -1;
                                goto L14F59C;
L14F570:
                                v373 = i32(v346 + 0x5A0) + i32(v359);
L14F59C:
                                if (v330 >= v373) {
                                    v297 = i32(self + 4);
                                } else {
                                    i32(v340) = i32(v340) + 1;
                                    v297 = i32(self + 4);
                                }
                                v342 = v347;
                                v346 = self + 0x210;
                                if (v342 >= v297 * 2) break;
                            }
                        }
                        v299 = v304;
                        v301 = self + 0x210;
                        if (v299 >= v297 * 2) break;
                    }
                }
                v20 = 7;
                if (i32(self + 0xF04) != 7) break;
                v20 = call(f_00201938, 0x14F600, self + 0xEB4, v297 * 2, 1);
                break;
            }
        }
    }
    return ret(v20);
}
DECOMP_PORT(0014EFD0, 0)

static void decomp_0014F768(void) {
    const int32_t self = arg(0);
    i32(self + 0xF04) = 7;
    return ret(7);
}
DECOMP_PORT(0014F768, 0)

static void decomp_0014F778(void) {
    const int32_t self = arg(0);
    i32(self + 0xF04) = 1;
    return tail(f_00150068, self);
}
DECOMP_PORT(0014F778, 0)

static void decomp_0014F788(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = i32(0x3CD5C0);
    i32(self) = 0x3F5238;
    i32(0x3CD5BC) = 0;
    call(f_00354D08, 0x14F7C4, v10);
    int32_t v19 = i32(self + 0x20);
    i32(0x3CD5C0) = -1;
    call(f_0012DC30, 0x14F7D4, v19);
    call(f_0012DC30, 0x14F7DC, i32(self + 0x790));
    call(f_0012DC30, 0x14F7E4, i32(self + 0x794));
    call(f_0012DC30, 0x14F7EC, i32(self + 0xE80));
    call(f_0012DC30, 0x14F7F4, i32(self + 0xE84));
    i32(self + 0x20) = 0;
    i32(self + 0x790) = 0;
    i32(self + 0x794) = 0;
    i32(self + 0xE80) = 0;
    i32(self + 0xE84) = 0;
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(0014F788, 0)

static void decomp_0014F828(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r13 = call_f(f_0011E860, 0x14F84C, b);
    int32_t v14 = i32(self + 0xEB0);
    Num r22 = call_f(f_0011DB88, 0x14F868);
    Num r26 = call_f(f_0011DB60, 0x14F870);
    return tail(frame, f_0011B960, i32(v14 * 4 + 0x446E88), 0x14, 0x3F4D48 /* "%s Scores!" */, i32(i32(self + 0xEB0) * 4 + 0x3CD5A8), r13, r22, r26);
}
DECOMP_PORT(0014F828, 0)

static void decomp_0014F8C0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v83;
    int32_t v27 = self + b * 0x6F0 + c * 0x15C + 0xC4;
    int32_t v32 = i32(v27);
    int32_t v33 = i32(v32);
    if (v33 == 0x51) return ret(v33);
    Num r44 = call_f(f_0011E8C0, 0x14F938, v32 + 4, x1) * 0.5f;
    Num r47 = call_f(f_0011DBE0, 0x14F94C);
    Num r48 = x0 * 0.5f;
    Num r52 = call_f(f_0011DBD0, 0x14F958);
    Num r55 = f32(v27 + 0x154);
    Num r58 = max(r47 + r44, min(f32(v27 + 0x150), r52 - r44));
    Num r61 = call_f(f_0011DBB0, 0x14F974);
    Num r65 = call_f(f_0011DBC0, 0x14F97C);
    Num r70 = f32(self + 0xEA4) - r58;
    int32_t v71 = i32(v27);
    int32_t v73 = i32(self + 4);
    Num r74 = max(r61 + r48, min(r55 - x0, r65 - r48));
    Num r76 = f32(self + 0xEA8) - r74;
    int32_t v79 = 0;
    Num r81 = r70 * r70 + r76 * r76;
    for (;;) {
        int32_t v82 = 0;
        if (v73 <= 0) {
            v83 = v79 + 1;
            v79 = v83;
        } else {
            v83 = v79 + 1;
            int32_t v86 = v79 * 0x6F0;
            for (;;) {
                int32_t v92 = self + v86 + v82 * 0x15C + 0xC4;
                if (v79 == b && v82 == c) {
                    ++v82;
                } else {
                    ++v82;
                    if (i32(i32(v92)) != 0x51) {
                        Num r97 = f32(v92 + 0x154) - r74;
                        Num r98 = f32(v92 + 0x150) - r58;
                        r81 = min(r98 * r98 + r97 * r97, r81);
                    }
                }
                v86 = v79 * 0x6F0;
                if (v82 >= v73) {
                    v79 = v83;
                    break;
                }
            }
        }
        if (v79 >= 2) return tail(frame, f_0011B960, (to_int(max(0.0f, min((sqrt(r81) - 50.0f) / 50.0f, 1.0f)) * 255.0f) << 0x18) | 0xFFFFFF, 0x14, v71 + 4, v79, v83, v73, 0x51, 0x15C, x1, r58, r74);
    }
}
DECOMP_PORT(0014F8C0, kDiffNoResult)

static void decomp_0014FB00(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v9 = b * 4 + 0x446E88;
    int32_t v35 = i32(v9);
    int32_t v68 = self + b * 0x6F0 + c * 0x15C + 0xC4;
    int32_t v95 = ((int32_t)((uint32_t)v35 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v35 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
    call(f_0011B960, 0x14FC74, v95 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v35 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v35 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 9, 0x3F4D40, v68 + 0x4C, v95, f, g, h, x2, x0, x1);
    int32_t v105 = i32(v9);
    int32_t v163 = ((int32_t)((uint32_t)v105 >> 0x18) << 0x18) | (to_int(max(0.0f, min(to_float(v105 & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF);
    return tail(frame, f_0011B960, v163 | (((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v105 >> 8) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) * 0x100) | ((to_int(max(0.0f, min(to_float((int32_t)((uint32_t)v105 >> 0x10) & 0xFF) / 255.0f, 1.0f)) * 191.0f + 64.0f) & 0xFF) << 0x10)), 0xA, 0x3F4D38, i32(v68 + 0x14C), v163, x2, Num(x0 + 150.0f), x1);
}
DECOMP_PORT(0014FB00, kDiffNoResult)

static void decomp_0014FD80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v12 = call(f_0014FF98, 0x14FDA4, self);
    Num r22 = call_f(f_0011DB88, 0x14FDBC);
    return tail(frame, f_0011BB98, -256, 0x14, 0x3F4D28 /* "%1.1d:%02d" */, quotient(v12, 0x3C), modulo(v12, 0x3C), x0, r22, x1);
}
DECOMP_PORT(0014FD80, kDiffNoResult)

static void decomp_0014FE00(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00144BB0, 0x14FE20, self + 0x18);
    i32(self + 0x2C) = 0;
    i32(self + 0x28) = 1;
    return ret(1);
}
DECOMP_PORT(0014FE00, 0)

static void decomp_0014FE40(void) {
    const int32_t self = arg(0);
    f32(self + 0x10) = f32(self);
    i32(self + 0x14) = 0;
    f32(self + 0x18) = f32(self + 4);
    return tail(f_00211CB8, self + 0x10);
}
DECOMP_PORT(0014FE40, kDiffNoResult)

static void decomp_0014FE68(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(0014FE68, 0)

static void decomp_0014FE78(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v49;
    int32_t v9 = 0;
    int32_t v18 = i32(self + 4);
    for (;;) {
        int32_t i = 0;
        if (v18 <= 0) {
            ++v9;
        } else {
            int32_t v20 = v9 + 1;
            int32_t v23 = i * 0x15C;
            for (;;) {
                int32_t v26 = v9 * 0x6F0;
                ++i;
                int32_t car = call(f_00179A08, 0x14FEE8, i32(self + (v23 + v26) + 0xC8));
                call_at(i32(i32(car + 0x98) + 0x50), 0x14FF08, car, self + v26 + v23 + 0xCC);
                v18 = i32(self + 4);
                v23 = i * 0x15C;
                if (i >= v18) {
                    v9 = v20;
                    break;
                }
            }
        }
        v49 = v9 < 2;
        if (v49 == 0) return ret(v49);
    }
}
DECOMP_PORT(0014FE78, kDiffNoResult)

static void decomp_0014FF68(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3CD5B0);
    return ret(call_at(i32(i32(v6 + 0x98) + 0x50), 0x14FF8C, v6, self + 0x14));
}
DECOMP_PORT(0014FF68, 0)

static void decomp_0014FF98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r7;
    if (i32(self + 0xF04) != 0) {
        int32_t v9 = call(f_00150DF0, 0x14FFC4, self);
        r7 = f32(self + 0x10) - to_float(v9);
    } else {
        r7 = f32(self + 0x10);
    }
    return ret(to_int(r7));
}
DECOMP_PORT(0014FF98, 0)

static void decomp_0014FFF0(void) {
    const int32_t self = arg(0);
    return ret(i32(kRaceTick) - i32(self + 0xF10));
}
DECOMP_PORT(0014FFF0, 0)

static void decomp_00150008(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0xF14);
    if (v2 != 0) {
        int32_t v6 = i32(kRaceTick);
        v2 = i32(self + 0xF10) - i32(self + 0xF0C);
        i32(self + 0xF14) = 0;
        i32(self + 0xF0C) = v6 - v2;
    }
    return ret(v2);
}
DECOMP_PORT(00150008, kDiffNoResult)

static void decomp_00150040(void) {
    const int32_t self = arg(0);
    if (i32(self + 0xF14) == 0) {
        int32_t v6 = i32(kRaceTick);
        i32(self + 0xF14) = 1;
        i32(self + 0xF10) = v6;
    }
    return ret(0x3D0000);
}
DECOMP_PORT(00150040, kDiffNoResult)

static void decomp_00150068(void) {
    const int32_t self = arg(0);
    i32(self + 0xF0C) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(00150068, 0)

static void decomp_00150078(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0014FF98, 0x15008C, self);
    if (v6 <= 0) {
        v6 = 7;
        i32(self + 0xF04) = 7;
    }
    return ret(v6);
}
DECOMP_PORT(00150078, kDiffNoResult)

static void decomp_001500A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00151930, 0x1500C0, b, i32(self + 0x20)) ^ 1);
}
DECOMP_PORT(001500A8, 0)

static void decomp_001500D0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v257;
    Num r261;
    int32_t v262;
    Num r269;
    Num r270;
    Num r272;
    Num r21;
    int32_t v22;
    Num r274;
    Num r280;
    int32_t v26;
    Num r28;
    Num r286;
    Num r287;
    Num r32;
    Num r289;
    Num r290;
    Num r291;
    int32_t v38;
    Num r298;
    int32_t v43;
    Num r302;
    int32_t v303;
    Num r304;
    Num r305;
    Num r306;
    Num r307;
    Num r308;
    int32_t v54;
    int32_t v55;
    int32_t v312;
    Num r58;
    Num r59;
    int32_t v60;
    int32_t v321;
    Num r70;
    Num r326;
    Num r328;
    Num r74;
    Num r75;
    Num r76;
    Num r77;
    Num r81;
    Num r339;
    Num r341;
    Num r86;
    Num r89;
    int32_t v90;
    Num r91;
    Num r92;
    int32_t v347;
    int32_t v111;
    Num r368;
    Num r117;
    Num r377;
    Num r141;
    Num r142;
    int32_t v143;
    Num r144;
    int32_t v145;
    Num r153;
    Num r154;
    Num r161;
    Num r162;
    Num r163;
    Num r164;
    Num r165;
    Num r168;
    Num r169;
    Num r172;
    Num r175;
    Num r181;
    Num r182;
    Num r186;
    Num r187;
    Num r198;
    Num r199;
    Num r201;
    Num r202;
    Num r205;
    Num r211;
    Num r227;
    Num r238;
    Num r239;
    Num r240;
    Num r251;
    int32_t v252;
    Num r255;
    call(f_00144BC0, 0x150114, self + 0x18);
    r21 = 0.0f;
    v22 = i32(self + 0xC);
    v26 = i32(self + 4);
    r28 = f32(v22 + 0x84);
    r32 = f32(v22 + 0x90);
    f32(frame.sp) = f32(v22 + 0x88) + f32(v22 + 0x7C) * 5.0f;
    f32(frame.sp + 4) = r32 + r28 * 5.0f;
    if (call(f_001DA580, 0x150158, v26) != 0) {
        v38 = i32(self + 0x2C);
        if (v38 <= 0) {
            v43 = call(f_0014C258, 0x150194);
            if (call(f_0014C6B8, 0x1501A0, i32(self + 8)) == 0) {
                v54 = i32(self + 0x14);
            } else {
                v54 = 1 - i32(self + 0x14);
            }
            v55 = v54 * 8;
            r58 = f32(v55 + v43 + 0x8C);
            i32(frame.sp + 0x14) = 0;
            f32(frame.sp + 0x10) = r58;
            r59 = f32(v55 + v43 + 0x90);
            i32(frame.sp + 0x14) = 0;
            f32(frame.sp + 0x18) = r59;
            v60 = call(f_0014C818, 0x1501E0);
            r70 = f32(v60) - f32(v22 + 0x88);
            f32(frame.sp + 0x20) = r70;
            f32(frame.sp + 0x24) = f32(v60 + 4) - f32(v22 + 0x8C);
            r74 = f32(v22 + 0x90);
            r75 = f32(v60 + 8);
            i32(frame.sp + 0x24) = 0;
            r76 = r75 - r74;
            r77 = f32(frame.sp + 0x24);
            r81 = sqrt(r70 * r70 + r77 * r77 + r76 * r76);
            f32(frame.sp + 0x28) = r76;
            if (0.01f < r81) {
                r86 = 1.0f / r81;
                f32(frame.sp + 0x28) = r76 * r86;
                f32(frame.sp + 0x20) = r70 * r86;
            }
            r89 = f32(frame.sp + 0x10);
            v90 = 0;
            r91 = f32(frame.sp + 0x14);
            r92 = f32(frame.sp + 0x18);
            v111 = i32(self + 0x10);
            r117 = -(max(r77, min((f32(frame.sp + 0x20) * r89 + r77 * r91 + f32(frame.sp + 0x28) * r92 - -1.0f) / 2.0f, 1.0f)) * -5.0f + 5.0f);
            f32(frame.sp + 0x30) = f32(v60) + r89 * r117;
            f32(frame.sp + 0x34) = f32(v60 + 4) + r91 * r117;
            f32(frame.sp + 0x38) = f32(v60 + 8) + r92 * r117;
            if ((uint32_t)v111 >= (uint32_t)5) {
                r141 = 1.0f;
            } else {
                if (v111 == 2) {
                    v90 = v43;
                } else if (v111 == 3 || v111 == 4) v90 = v43 + (1 - i32(self + 0x14)) * 0x1C + 0x54;
                r141 = 1.0f;
                r142 = f32(frame.sp + 0x30);
                if (v90 != 0) {
                    v143 = v90 + 8;
                    r144 = f32(frame.sp + 0x38);
                    v145 = 1;
                    f32(frame.sp + 0x40) = r142;
                    f32(frame.sp + 0x44) = r144;
                    f32(frame.sp + 0x50) = r142 - f32(v90);
                    f32(frame.sp + 0x54) = r144 - f32(v90 + 4);
                    u64(frame.sp + 0x60) = u64(v90 + 8);
                    r153 = f32(frame.sp + 0x64);
                    r154 = -f32(frame.sp + 0x60);
                    f32(frame.sp + 0x60) = r153;
                    f32(frame.sp + 0x64) = r154;
                    if (!(r153 * f32(frame.sp + 0x50) + r154 * f32(frame.sp + 0x54) < 0.0f)) v145 = 0;
                    r161 = r141;
                    if (v145 != i32(self + 0x14)) {
                        r162 = f32(v90);
                        f32(frame.sp + 0x44) = 0.0f;
                        f32(frame.sp + 0x40) = r162;
                        r163 = f32(frame.sp + 0x30);
                        r164 = f32(v90 + 4);
                        r165 = f32(frame.sp + 0x38);
                        f32(frame.sp + 0x48) = r164;
                        r168 = f32(frame.sp + 0x34);
                        r169 = f32(v90 + 8);
                        f32(frame.sp + 0x54) = 0.0f;
                        f32(frame.sp + 0x50) = r169;
                        r172 = f32(v143 + 4);
                        r175 = r169 * (r163 - r162) + 0.0f * r168 + r172 * (r165 - r164);
                        f32(frame.sp + 0x74) = r168;
                        f32(frame.sp + 0x58) = r172;
                        f32(frame.sp + 0x64) = 0.0f;
                        r181 = r164 + r172 * r175;
                        r182 = r162 + r169 * r175;
                        r186 = r165 - r181;
                        f32(frame.sp + 0x68) = r181;
                        r187 = r163 - r182;
                        f32(frame.sp + 0x60) = r182;
                        f32(frame.sp + 0x78) = r186;
                        f32(frame.sp + 0x70) = r187;
                        u64(frame.sp + 0x30) = u64(frame.sp + 0x60);
                        i32(frame.sp + 0x38) = i32(frame.sp + 0x68);
                        r198 = f32(frame.sp + 0x30);
                        r199 = f32(frame.sp + 0x34);
                        r201 = r198 - f32(v22 + 0x88);
                        r202 = f32(frame.sp + 0x38);
                        f32(frame.sp + 0x70) = r201;
                        r205 = r199 - f32(v22 + 0x8C);
                        f32(frame.sp + 0x74) = r205;
                        r211 = r202 - f32(v22 + 0x90);
                        f32(frame.sp + 0x78) = r211;
                        r141 = (max(0.0f, min((sqrt(r187 * r187 + r168 * r168 + r186 * r186) - r141) / 19.0f, r141)) * -0.8f + r141) * (max(0.0f, min((sqrt(r201 * r201 + r205 * r205 + r211 * r211) - r161) / 19.0f, r161)) * 0.9f + 0.1f);
                        goto L150538;
                    }
                }
            }
            r198 = f32(frame.sp + 0x30);
            r202 = f32(frame.sp + 0x38);
            r199 = f32(frame.sp + 0x34);
L150538:
            r227 = r198 - f32(v22 + 0x88);
            f32(frame.sp + 0x40) = r227;
            r238 = r199 - f32(v22 + 0x8C);
            f32(frame.sp + 0x44) = r238;
            r239 = f32(v22 + 0x90);
            f32(frame.sp) = r198;
            r240 = r202 - r239;
            f32(frame.sp + 4) = r202;
            f32(frame.sp + 0x48) = r240;
            r21 = (max(0.0f, min((sqrt(r227 * r227 + r238 * r238 + r240 * r240) - 40.0f) / -40.0f, 1.0f)) * -100.0f + 100.0f) * r141;
        } else {
            i32(self + 0x2C) = v38 - 1;
            if (v38 == 1) i32(self + 0x2C) = -100;
            r21 = -20.0f;
        }
    }
    r251 = r21;
    v252 = call(f_00179888, 0x1505C4);
    r255 = f32(frame.sp);
    if (v252 == 0) {
        r261 = f32(frame.sp + 4);
        v262 = i32(self + 0x18);
        i32(frame.sp + 0x14) = 0;
        f32(frame.sp + 0x10) = r255;
        f32(frame.sp + 0x18) = r261;
        r269 = f32(frame.sp + 0x14);
        r270 = r255 - f32(v262 + 0x88);
        f32(frame.sp + 0x20) = r270;
        r272 = -f32(v262 + 0x8C);
        f32(frame.sp + 0x24) = r272;
        r274 = r261 - f32(v262 + 0x90);
        f32(frame.sp + 0x28) = r274;
        r280 = r270 * f32(v262 + 0x64) + r272 * f32(v262 + 0x68) + r274 * f32(v262 + 0x6C);
        r286 = r270 * f32(v262 + 0x7C) + r272 * f32(v262 + 0x80) + r274 * f32(v262 + 0x84);
        r287 = f32(v262 + 0x70);
        r289 = r280 * r280 + r286 * r286;
        r290 = f32(v262 + 0x74);
        r291 = f32(v262 + 0x78);
        f32(frame.sp + 0x20) = r280;
        f32(frame.sp + 0x24) = r270 * r287 + r272 * r290 + r274 * r291;
        f32(frame.sp + 0x28) = r286;
        f32(frame.sp + 0x30) = r280;
        f32(frame.sp + 0x34) = r286;
        if (0.001f < r289) {
            r289 = sqrt(r289);
            r298 = 1.0f / r289;
            f32(frame.sp + 0x34) = r286 * r298;
            f32(frame.sp + 0x30) = r280 * r298;
        }
        r302 = f32(v262 + 0x1B64);
        v303 = 1;
        if (!(r251 < r269)) v303 = 0;
        r304 = abs(r251);
        r305 = r269;
        r306 = r305;
        r307 = r306;
        r308 = r304;
        if (v303 == 0) {
            v312 = 1.0f < f32(frame.sp + 0x28);
        } else {
            v312 = f32(frame.sp + 0x28) < -1.0f;
        }
        if (!v312) {
            r339 = max(-1.0f, min(f32(frame.sp + 0x20), 1.0f));
            if (!(r302 < 13.333333f)) r307 = 0.7f;
            v321 = i32(self + 0x18);
        } else {
            i32(frame.sp + 0x40) = 0;
            f32(frame.sp + 0x44) = 1.0f;
            v321 = i32(self + 0x18);
            r326 = f32(v321 + 0x484);
            r328 = 1.0f * f32(frame.sp + 0x30) + -f32(frame.sp + 0x40) * f32(frame.sp + 0x34);
            if (v303 == 0) {
                r339 = r328 / r326;
            } else {
                r339 = max(-1.0f, min((r328 + f32(v321 + 0x114) * 0.9f) / r326, 1.0f));
            }
            r341 = r289;
            if (i32(self + 0x1C) != 0) {
                v347 = call(f_0013E7B8, 0x1507BC, r341, Num(r302 - r308), r302, Num(9.81f));
                v321 = i32(self + 0x18);
                if (v347 != 0) r304 = 4.4444447f;
            }
        }
        r368 = f32(v321 + 0x1B80);
        r377 = r368 + (max(-1.0f, min(r339, 1.0f)) - r368) * 0.5f;
        if (!(r304 == 0.0f)) {
            if (!(r304 < r302)) {
                r305 = max(max(0.0f, min((r304 - r302) / 2.2222223f, 1.0f)), r269);
            } else {
                r307 = max(max(0.0f, min((r302 - r304 - 2.2222223f) / 4.444444f, 1.0f)), r307);
            }
        } else {
            r307 = 1.0f;
        }
        if (0.01f < r307) r305 = 0.0f;
        if (v303 == 0) {
            call(f_0018AA78, 0x150950, i32(self + 0x18), r377);
            call(f_0018AA70, 0x150968, i32(self + 0x18), Num(max(0.0f, min(r305, 1.0f))));
            call(f_0018AA68, 0x15097C, i32(self + 0x18), Num(max(0.0f, min(r307, 1.0f))));
            call(f_0018AA58, 0x150988, i32(self + 0x18), r306);
            call(f_0018AA30, 0x150990, i32(self + 0x18));
        } else {
            call(f_0018AA50, 0x150904, i32(self + 0x18), -1);
            call(f_0018AA70, 0x150910, i32(self + 0x18), r305);
            call(f_0018AA68, 0x15091C, i32(self + 0x18), r307);
            call(f_0018AA78, 0x150928, i32(self + 0x18), r377);
            call(f_0018AA60, 0x150938, i32(self + 0x18), Num(1.0f));
        }
        v257 = call(f_0018AA28, 0x15099C);
    } else {
        v257 = call(f_00144B60, 0x1505D4, self + 0x18);
    }
    return ret(v257);
}
DECOMP_PORT(001500D0, 0)

static void decomp_001509D8(void) {
    const int32_t self = arg(0);
    const int32_t e = arg(4);
    int32_t v1 = i32(0x3CD5B0);
    if (e != v1) {
        int32_t v4 = i32(self + 0x2C);
        if (v4 < 0) {
            i32(self + 0x2C) = v4 + 1;
            return ret(v4 + 1);
        }
        v1 = 0x3C;
        if (v4 == 0) i32(self + 0x2C) = v1;
    }
    return ret(v1);
}
DECOMP_PORT(001509D8, 0)

static void decomp_00150A18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150A18, 0)

static void decomp_00150A20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150A20, 0)

static void decomp_00150A28(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x150A40, self));
}
DECOMP_PORT(00150A28, 0)

static void decomp_00150A50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150A50, 0)

static void decomp_00150A58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(b + 0x1BE4) = 1;
    int32_t v8 = i32(b + 0x1DC);
    i32(self + 0x18) = b;
    i32(self + 4) = v8;
    i32(self + 0xC) = b;
    int32_t v10 = i32(c + 0xD0);
    i32(self + 8) = v10;
    i32(self + 0x10) = call(f_0014C388, 0x150A90, v10);
    int32_t v16 = call(f_0014C268, 0x150A9C, i32(self + 8));
    int32_t v19 = i32(self);
    i32(self + 0x2C) = 0;
    int32_t v21 = i32(v19 + 0x38);
    i32(self + 0x14) = v16;
    return ret(call_at(v21, 0x150AB4, self, v19));
}
DECOMP_PORT(00150A58, 0)

static void decomp_00150AC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F5320;
    i32(self + 0xC) = 0;
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00150AC8, 0)

static void decomp_00150AE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B530, 0x150AFC, self);
    int32_t v16 = i32(b + 8);
    u64(self + 0x88) = u64(b);
    i32(self + 0x90) = v16;
    f32(self + 0x64) = 1.0f;
    i32(self + 0x1DC) = 0;
    f32(self + 0x84) = 1.0f;
    i32(self + 0x68) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x70) = 0;
    f32(self + 0x74) = 1.0f;
    i32(self + 0x78) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x80) = 0;
    return ret_f(1.0f, self + 0x64);
}
DECOMP_PORT(00150AE0, kDiffFloatRet)

static void decomp_00150B60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(frame.sp) = 0;
    int32_t v5 = i32(self + 0x98);
    i32(frame.sp + 4) = 0;
    int32_t v6 = i32(v5 + 0x50);
    i32(frame.sp + 8) = 0;
    return ret(call_at(v6, 0x150B84, self, frame.sp));
}
DECOMP_PORT(00150B60, 0)

static void decomp_00150B90(void) {
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    if (d == 0x6D) i32(self + 0x1DC) = e;
    return ret(0x6D);
}
DECOMP_PORT(00150B90, 0)

static void decomp_00150BA8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B470, 0x150BD8, self, b);
    Num r17 = f32(b + 0x1C);
    Num r19 = f32(b + 0x20);
    Num r26 = f32(b + 0x18);
    Num r31 = f32(b + 0x24);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    int32_t v34 = call(f_0012E870, 0x150C2C, 0x50, 0x3F4D18 /* "ball-volume" */);
    int32_t v44 = call(f_001A1668, 0x150C4C, v34, self + 0x64, frame.sp, self, Num(r19 * r19 * (r17 * 175.19684f)), r31, Num(r26 * 0.0254f));
    call_at(i32(i32(v44 + 0x1C) + 0x2C), 0x150C64, v44, 0x6E);
    int32_t v58 = call(f_0017B050, 0x150C70, self, v44);
    i32(self + 0x1D8) = 1;
    i32(self + 0x1D4) = 1;
    return ret(v58);
}
DECOMP_PORT(00150BA8, 0)

static void decomp_00150CA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x98) = 0x3F5380;
    i32(0x3CD5B0) = 0;
    i32(self + 0x1DC) = 0;
    return tail(f_0017DA48, self, b);
}
DECOMP_PORT(00150CA0, 0)

static void decomp_00150CC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x150CE4, i32(self), Num(0.0f));
    call(f_0018AA68, 0x150CF4, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(00150CC0, 0)

static void decomp_00150D10(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x150D5C);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(00150D10, 0)

static void decomp_00150D80(void) {
    return ret(0);
}
DECOMP_PORT(00150D80, 0)

static void decomp_00150D88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150D88, 0)

static void decomp_00150D90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150D90, 0)

static void decomp_00150D98(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150D98, 0)

static void decomp_00150DA0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150DA0, 0)

static void decomp_00150DA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00150DA8, 0)

static void decomp_00150DB0(void) {
    return ret(0);
}
DECOMP_PORT(00150DB0, 0)

static void decomp_00150DB8(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(00150DB8, 0)

static void decomp_00150DC8(void) {
    return ret(0);
}
DECOMP_PORT(00150DC8, 0)

static void decomp_00150DD0(void) {
    return ret(0);
}
DECOMP_PORT(00150DD0, 0)

static void decomp_00150DD8(void) {
    return ret(0);
}
DECOMP_PORT(00150DD8, 0)

static void decomp_00150DE0(void) {
    return tail(f_00331DF0, 0x3F4BE8 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(00150DE0, 0)

static void decomp_00150DF0(void) {
    const int32_t self = arg(0);
    if (i32(self + 0xF14) == 0) return ret(to_int(to_float(i32(kRaceTick) - i32(self + 0xF0C)) * 0.016683351f));
    return ret(to_int(to_float(i32(self + 0xF10) - i32(self + 0xF0C)) * 0.016683351f));
}
DECOMP_PORT(00150DF0, 0)

static void decomp_00150E70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x800);
    Num r3 = 0.0f;
    if (v2 > 0) {
        int32_t v12 = 0;
        int32_t v13 = v2;
        for (;;) {
            int32_t v14 = quotient(v12, v2);
            int32_t v25 = modulo(v14 + 1, v2) * 8 + self;
            int32_t v29 = modulo(modulo(v14 + 1, v2) + 1, v2) * 8 + self;
            Num r31 = f32(v29) - f32(v25);
            f32(frame.sp) = r31;
            Num r34 = f32(v29 + 4) - f32(v25 + 4);
            Num r36 = r31 * r31 + r34 * r34;
            f32(frame.sp + 4) = r34;
            if (0.01f < r36) {
                Num r38 = rsqrt(1.0f, r36);
                f32(frame.sp + 4) = r34 * r38;
                f32(frame.sp) = r31 * r38;
            }
            int32_t v43 = v14 * 8 + self;
            Num r45 = f32(v25) - f32(v43);
            f32(frame.sp + 0x10) = r45;
            Num r46 = -r45;
            Num r47 = f32(v43 + 4);
            Num r48 = f32(v25 + 4);
            f32(frame.sp + 0x14) = r46;
            Num r49 = r48 - r47;
            Num r51 = r49 * r49 + r46 * r46;
            f32(frame.sp + 0x10) = r49;
            if (0.01f < r51) {
                Num r53 = rsqrt(1.0f, r51);
                f32(frame.sp + 0x14) = r46 * r53;
                f32(frame.sp + 0x10) = r49 * r53;
            }
            v12 += v2;
            --v13;
            r3 += f32(frame.sp) * f32(frame.sp + 0x10) + f32(frame.sp + 4) * f32(frame.sp + 0x14);
            if (v13 == 0) break;
        }
    }
    int32_t v64 = 1;
    if (!(0.0f < r3)) v64 = 0;
    return ret(v64);
}
DECOMP_PORT(00150E70, 0)

static void decomp_00150FC8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v38;
    int32_t v16 = call(f_0012E870, 0x151004, 0x804, 0x3F5440 /* "arena bound1" */);
    int32_t v22 = 0xDF;
    for (;;) {
        v22 -= 0x20;
        if (v22 == -1) {
            i32(v16 + 0x800) = 0;
            for (;;) {
                call(f_003A7068, 0x151050, frame.sp, 0x3F5450 /* "bound%d" */, i32(v16 + 0x800));
                v38 = call_at(i32(i32(self) + 0x18), 0x151068, self, frame.sp, 0);
                if (v38 == 0) {
                    v68 = i32(v16 + 0x800);
                    break;
                }
                int32_t v46 = v16 + i32(v16 + 0x800) * 8;
                if (call(f_003A70E0, 0x15108C, v38, 0x3F5458 /* "%f, %f" */, v46, v46 + 4) != 2) {
                    int32_t v59 = call_at(i32(i32(self) + 8), 0x1510A4, self);
                    call(f_00331E48, 0x1510B4, 0x3F5460 /* "arenabnd: table "%s": bad scan on "%s"" */, v59, v38);
                    v68 = i32(v16 + 0x800);
                    break;
                }
                i32(v16 + 0x800) = i32(v16 + 0x800) + 1;
            }
            if (v68 < 3) {
                int32_t v78 = call_at(i32(i32(self) + 8), 0x1510EC, self);
                call(f_00331E48, 0x1510FC, 0x3F5488 /* "arenabnd: table "%s": emptying bound, only had %d verts" */, v78, i32(v16 + 0x800));
                i32(v16 + 0x800) = 0;
            }
            int32_t v98 = v16;
            if (call_at(i32(i32(self) + 0x30), 0x15111C, self, 0x3F54C0 /* "winding_ok" */, 0) == 0) {
                v98 = v16;
                if (i32(v16 + 0x800) > 0) {
                    v98 = v16;
                    if (call(f_00150E70, 0x151138, v16) == 0) {
                        int32_t v106 = i32(v16 + 0x800);
                        int32_t i = 0;
                        if ((v106 + (int32_t)((uint32_t)v106 >> 0x1F)) >> 1 > 0) {
                            int32_t v111 = v16;
                            for (;;) {
                                int32_t v112 = v106 - i;
                                u64(frame.sp + 0x10) = u64(v111);
                                ++i;
                                u64(v111) = u64(v112 * 8 + v16 - 8);
                                u64(v112 * 8 + v16 - 8) = u64(frame.sp + 0x10);
                                v106 = i32(v16 + 0x800);
                                v111 += 8;
                                if (i >= (v106 + (int32_t)((uint32_t)v106 >> 0x1F)) >> 1) break;
                            }
                        }
                        v98 = v16;
                    }
                }
            }
            return ret(v98);
        }
    }
}
DECOMP_PORT(00150FC8, 0)
