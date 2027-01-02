// Gauntlet: hunters, blockades, the hunted car and the screen texts.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#ifndef DECOMP_PARITY_TEST
#include "../netplay_hooks.h"
#endif

extern "C" {
void f_00119290(void), f_0011B8C8(void), f_0011C490(void), f_0011DC10(void), f_0011DC90(void), f_0011E960(void), f_00125388(void);
void f_0012DC30(void), f_0012E870(void), f_0012F4F0(void), f_00139E10(void), f_0013A950(void), f_0013CD00(void), f_0013CEC8(void);
void f_001479F0(void), f_00147A00(void), f_00148830(void), f_00148E68(void), f_00148E90(void), f_00148EC0(void), f_00148ED8(void);
void f_00148FB0(void), f_00148FD0(void), f_00149128(void), f_00149218(void), f_00149280(void), f_00149458(void), f_001494C0(void);
void f_001494E0(void), f_001495F0(void), f_001496F8(void), f_00149770(void), f_001499D0(void), f_0014A090(void), f_0014A0A0(void);
void f_0014A170(void), f_0014A1C8(void), f_00151700(void), f_00151758(void), f_00151768(void), f_00176768(void), f_00178DB0(void);
void f_00179A08(void), f_001BBED0(void), f_001BBEE8(void), f_001BC2B0(void), f_001BC348(void), f_001DA580(void), f_001DA9C8(void);
void f_002112E8(void), f_0039C750(void), f_003A5FD0(void), f_003A72D8(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001476C8(void) {
    Frame frame(0xC0);
    int32_t v67;
    int32_t v69;
    int32_t v71;
    int32_t v74;
    int32_t v75;
    int32_t v21;
    int32_t v87;
    v21 = call(f_0012E870, 0x14771C, 0xFBC, 0x3F49D8 /* "GauntletSubtaskMgr" */);
    i32(frame.sp) = v21 + 0xC40;
    i32(frame.sp + 4) = v21 + 0xC44;
    i32(frame.sp + 8) = v21 + 0xC48;
    i32(frame.sp + 0xC) = v21 + 0xC4C;
    i32(frame.sp + 0x10) = v21 + 0xC50;
    i32(v21 + 4) = 0x3F49F0;
    i32(v21) = 0x3F4A00;
    call(f_001479F0, 0x147770, v21 + 0xC10);
    call(f_001479F0, 0x147778, v21 + 0xC18);
    call(f_001479F0, 0x147780, v21 + 0xC20);
    call(f_001479F0, 0x147788, v21 + 0xC28);
    call(f_001479F0, 0x147790, v21 + 0xC30);
    call(f_001479F0, 0x147798, v21 + 0xC38);
    i32(v21 + 0xC40) = 0x3F4AE8;
    i32(v21 + 0xC44) = 0x3F4AA0;
    i32(v21 + 0xC48) = 0x3F4A78;
    i32(v21 + 0xC4C) = 0x3F4A58;
    i32(v21 + 0xC50) = 0x3F4A38;
    i32(v21 + 0xC54) = 0x3F4AC8;
    v67 = 2;
L1477D0:
    for (;;) {
        v69 = 2;
        for (;;) {
            v71 = 0;
            for (;;) {
                --v71;
                if (v71 == -1) {
                    v74 = v69;
                    v69 = v74 - 1;
                    if (v74 != v71) break;
                    v75 = v67;
                    v67 = v75 - 1;
                    if (v75 != v74) goto L1477D0;
                    call(f_00148830, 0x147820, v21 + 0xC54, 0);
                    i32(0x3CD588) = v21 + 4;
                    i32(v21 + 0xC38) = i32(frame.sp);
                    i32(v21 + 0xC10) = i32(frame.sp + 4);
                    i32(v21 + 0xC18) = i32(frame.sp + 8);
                    i32(v21 + 0xC20) = i32(frame.sp + 0xC);
                    v87 = i32(frame.sp + 0x10);
                    i32(v21 + 0xC30) = v21 + 0xC54;
                    i32(v21 + 0xC28) = v87;
                    i32(v21 + 0xC08) = 0;
                    call(f_00147A00, 0x147860, v21);
                    return ret(v21);
                }
            }
        }
    }
}
DECOMP_PORT(001476C8, 0)

static void decomp_00147898(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1478AC, 0x446E00);
    Num r10 = f32(0x3F0FF4);
    i32(0x446DE4) = 0x7F000000;
    i32(0x446DD8) = (int32_t)0xFFFF0000u;
    i32(0x446DFC) = (int32_t)0xFFFF0000u;
    f32(0x446DDC) = r10;
    i32(0x446DEC) = 0x7B;
    i32(0x446DE8) = 0;
    i32(0x446DF8) = 0;
    f32(0x446DE0) = r10;
    i32(0x446DF0) = 0;
    i32(0x446DF4) = 0;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(00147898, kDiffFloatRet)

static void decomp_00147910(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00147910, 0)

static void decomp_001479F0(void) {
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    i32(self) = 0;
    return ret(self);
}
DECOMP_PORT(001479F0, kDiffNoResult)

static void decomp_00147A00(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v37;
    int32_t v41;
    call(f_00151768, 0x147A38, frame.sp, 0x3F4930 /* "gauntlet" */, 0x3F4940 /* "blockades" */);
    int32_t v19 = call(f_00151758, 0x147A40);
    int32_t v22 = i32(frame.sp);
    if (v19 == 0) {
        int32_t v23 = call(f_00176768, 0x147A50);
        int32_t v27 = call(f_00125388, 0x147A58, i32(v23 + 0x40));
        v22 = i32(v27 + 0x20);
    }
    int32_t i = 0;
    if (v22 != 0) {
        for (;;) {
            v37 = call_at(i32(i32(v22) + 0x58), 0x147A7C, v22, i);
            v41 = frame.sp;
            if (v37 == 0) return ret(call(f_00151700, 0x147AC4, v41, 2));
            int32_t v46 = call_at(i32(i32(v37) + 8), 0x147A98, v37);
            ++i;
            if (call(f_003A72D8, 0x147AA4, v46, 0x3F4950 /* "blockade" */) == 0) {
                call(f_00148830, 0x147AB8, self + 0xC54, v37);
                break;
            }
        }
    }
    v41 = frame.sp;
    return ret(call(f_00151700, 0x147AC4, v41, 2));
}
DECOMP_PORT(00147A00, kDiffNoResult)

static void decomp_00147AE8(void) {
    const int32_t b = arg(1);
    return ret(b);
}
DECOMP_PORT(00147AE8, 0)

static void decomp_00147B08(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v6 = b * 0x18;
    int32_t v11 = i32(v6 + self + 8);
    if (v11 != 7) {
        int32_t v16 = i32(self + v11 * 8 + 0xC10);
        v14 = call_at(i32(i32(v16) + 0x14), 0x147B4C, v16, b, v6);
    } else {
        v14 = 2;
    }
    return ret(v14);
}
DECOMP_PORT(00147B08, 0)

static void decomp_00147B58(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0xC10);
    call_at(i32(i32(v6) + 0xC), 0x147B7C, v6);
    int32_t v13 = i32(self + 0xC18);
    call_at(i32(i32(v13) + 0xC), 0x147B90, v13);
    int32_t v20 = i32(self + 0xC20);
    call_at(i32(i32(v20) + 0xC), 0x147BA4, v20);
    int32_t v27 = i32(self + 0xC28);
    call_at(i32(i32(v27) + 0xC), 0x147BB8, v27);
    int32_t v34 = i32(self + 0xC30);
    call_at(i32(i32(v34) + 0xC), 0x147BCC, v34);
    int32_t v41 = i32(self + 0xC38);
    call_at(i32(i32(v41) + 0xC), 0x147BE0, v41);
    return ret(call(f_00148FD0, 0x147BE8, self));
}
DECOMP_PORT(00147B58, 0)

static void decomp_00147BF8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v26;
    int32_t i = 0;
    int32_t drivers = call(f_001BC348, 0x147C1C);
    i32(self + 0xC08) = drivers;
    if (drivers <= 0) {
        v14 = self + 8;
        v26 = i32(kHuntedCar);
    } else {
        v14 = self + 8;
        for (;;) {
            int32_t v18 = i * 0x18;
            ++i;
            call(f_00148EC0, 0x147C44, self + v18 + 8);
            if (i >= i32(self + 0xC08)) {
                v26 = i32(kHuntedCar);
                break;
            }
        }
    }
    i32(v26 * 0x18 + v14) = 5;
    call(f_00148E90, 0x147C84, self + 0xC10);
    call(f_00148E90, 0x147C8C, self + 0xC18);
    call(f_00148E90, 0x147C94, self + 0xC20);
    call(f_00148E90, 0x147C9C, self + 0xC28);
    call(f_00148E90, 0x147CA4, self + 0xC30);
    int32_t v55 = call(f_00148E90, 0x147CAC, self + 0xC38);
    i32(self + 0xC0C) = 0;
    return ret(v55);
}
DECOMP_PORT_INSIDE(00147BF8, 0)

static void decomp_00147CD0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v69;
    int32_t v76;
    int32_t v81;
    int32_t car;
    int32_t v34;
    int32_t v35;
    int32_t v39;
    int32_t v44;
    int32_t v54;
    int32_t v58;
    if (call(f_001DA580, 0x147D18, d) == 0) {
        i32(c) = 0;
        car = call(f_00179A08, 0x147E28, d);
        v81 = 1;
        f32(b) = f32(car + 0x88);
        f32(b + 4) = f32(car + 0x90);
    } else {
        v34 = self + d * 0x18 + 8;
        v35 = i32(v34);
        if (v35 != 7) {
            v39 = self + v35 * 8 + 0xC14;
            if (i32(v39) == 0) goto L147D84;
            i32(v39) = 0;
        }
        i32(e) = 0;
        v44 = call(f_00148ED8, 0x147D70, self, d);
        call(f_00148FB0, 0x147D80, self, d, v44);
        v35 = i32(v34);
L147D84:
        v54 = 0;
        if (v35 != 7) {
            i32(frame.sp) = v35;
            v58 = i32(self + v35 * 8 + 0xC10);
            v54 = call_at(i32(i32(v58) + 0x10), 0x147DC0, v58, b, c, d, e, frame.sp);
            v69 = i32(frame.sp);
            if (v69 != i32(v34)) {
                i32(e) = 0;
                call(f_00148FB0, 0x147DE0, self, d, v69);
            }
        }
        v76 = i32(e);
        i32(v34 + 0x10) = v54;
        i32(v34 + 4) = v76;
        u64(v34 + 8) = u64(b);
        i32(v34 + 0x14) = i32(kRaceTick);
        if (v54 != 0) i32(f) = 0x17;
        v81 = v54;
    }
    return ret(v81);
}
DECOMP_PORT_INSIDE(00147CD0, 0)

static void decomp_00147E70(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(c) = 0;
    int32_t car = call(f_00179A08, 0x147E8C, d);
    f32(b) = f32(car + 0x88);
    Num r16 = f32(car + 0x90);
    f32(b + 4) = r16;
    return ret_f(r16, 1);
}
DECOMP_PORT(00147E70, kDiffFloatRet)

static void decomp_00147EB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = 0x3F49F0;
    i32(self) = 0x3F4A00;
    i32(0x3CD588) = 0;
    return tail(f_00148E68, self, b);
}
DECOMP_PORT(00147EB8, 0)

static void decomp_00147EE0(void) {
    Frame frame(0x10);
    return ret(quotient(call(f_001BC348, 0x147EF0), 5));
}
DECOMP_PORT(00147EE0, 0)

static void decomp_00147F08(void) {
    return ret(1);
}
DECOMP_PORT(00147F08, 0)

static void decomp_00147F10(void) {
    Frame frame(0xD0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r65;
    Num r72;
    int32_t v74;
    int32_t v19;
    int32_t v22;
    int32_t v25;
    int32_t car;
    int32_t v29;
    int32_t v36;
    Num r100;
    Num r41;
    int32_t contest_car;
    Num r111;
    int32_t v54;
    int32_t v121;
    int32_t v127;
    v19 = i32(0x3CD170);
    v22 = i32(kHuntedCar);
    v25 = 0;
    i32(frame.sp + 0x10) = e;
    v29 = call(f_0013CEC8, 0x147F70, v19, v22);
    v36 = i32(v29 + d * 4 + 0x20);
    call(f_0013CD00, 0x147F8C, v36, d, frame.sp);
    r41 = f32(frame.sp + 4);
    if (!(5.0f < r41)) {
        contest_car = call(f_001BBED0, 0x147FBC, d);
        v54 = call_at(i32(i32(contest_car) + 0x18), 0x147FD0, contest_car);
        if (r41 < -9.150001f) {
            r65 = 0.1f;
            if (i32(v36) == 0) r65 = f32(v36 + 4);
            if (6.0f < r65) {
                r72 = -1.0f;
                v74 = i32(v54);
                if (0.0f < f32(v54 + 0x44)) r72 = 1.0f;
                call(f_00149128, 0x148074, kKeep, v54, b, Num(r72 * (f32(v74 + 0x28) - 1.22f)));
                f32(c) = 3.1111112f;
                goto L14813C;
            }
        }
        car = call(f_00179A08, 0x148090, i32(kHuntedCar));
        r100 = f32(car + 0x1B64);
        r111 = r100 - 2.2222223f;
        f32(c) = max(r111 + (r100 + 2.2222223f - r111) * max(0.0f, min(abs(f32(v36 + 0x1C)) / 1.83f, 1.0f)), 4.4444447f);
        v121 = call(f_0013CEC8, 0x148104, i32(0x3CD170), i32(kHuntedCar));
        v127 = call(f_0013CEC8, 0x148114, i32(0x3CD170), i32(kHuntedCar));
        call(f_00149128, 0x148130, kKeep, v54, b, Num(f32(v121) + f32(v127 + 8)));
        i32(i32(frame.sp + 0x10)) = 0x1E;
L14813C:
        v25 = 1;
    } else {
        i32(f) = 7;
    }
    return ret(v25);
}
DECOMP_PORT(00147F10, 0)

static void decomp_00148178(void) {
    Frame frame(0xF0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v130;
    Num r71;
    int32_t v137;
    int32_t v74;
    int32_t driver;
    int32_t v140;
    int32_t v141;
    int32_t v145;
    int32_t v82;
    int32_t v147;
    Num r85;
    int32_t car2;
    int32_t car;
    Num r90;
    Num r156;
    int32_t v158;
    Num r159;
    int32_t v34;
    Num r100;
    Num r101;
    int32_t v38;
    int32_t v164;
    int32_t v40;
    Num r44;
    Num r108;
    Num r172;
    int32_t v175;
    Num r114;
    Num r120;
    Num r126;
    Num r127;
    i32(frame.sp + 0x30) = f;
    car = call(f_00179A08, 0x1481C8, d);
    v34 = call(f_0013CEC8, 0x1481E4, i32(0x3CD170), i32(kHuntedCar));
    v38 = i32(e);
    v40 = i32(v34 + d * 4 + 0x20);
    if (v38 != 0) {
        v74 = 1;
        driver = call(f_001BBEE8, 0x1482C8, d);
        v82 = call_at(i32(i32(driver) + 0x18), 0x1482DC, driver);
        r85 = f32(car + 0x7C);
        f32(frame.sp + 0x10) = r85;
        i32(frame.sp + 0x34) = v82 + 0x3C;
        r90 = f32(car + 0x84);
        f32(frame.sp + 0x14) = r90;
        if (!(0.0f < r85 * f32(v82 + 0x3C) + r90 * f32(v82 + 0x40))) v74 = 0;
        r100 = 0.1f;
        r101 = f32(i32(v82) + 0x28);
        if (i32(v40) == 0) r100 = f32(v40 + 4);
        r108 = call_f(f_00149218, 0x148354, kKeep, i32(kHuntedCar), r100);
        r114 = 0.1f;
        if (i32(v40) == 0) r114 = f32(v40 + 4);
        r120 = call_f(f_00149218, 0x148384, kKeep, d, r114);
        if (v74 == 0) {
            r126 = r120 + 3.0f;
        } else {
            r126 = r120 + -3.0f;
        }
        r127 = max(-r101, min(r108, r101)) - r126;
        v130 = 1;
        if (!(r127 < 0.0f)) v130 = 0;
        v137 = v74 != 0;
        f32(c) = max(6.6666665f, abs(r127) * 10.0f);
        v140 = v137 != 0;
        if (v130 != 0) v140 = v137 ^ 1;
        v141 = i32(e);
        v145 = (v141 >> 1) & 1;
        if ((v141 & -4) != 0) {
            v147 = v141 - 4;
        } else {
            if (v140 == v145) goto L148438;
            v145 = v140;
            i32(e) = 0x15;
            if (v145 == 0) goto L148440;
            v147 = 0x17;
        }
        i32(e) = v147;
L148438:
        if (v145 != 0) goto L14844C;
L148440:
        f32(c) = -f32(c);
L14844C:
        if (v140 != v145) i32(c) = 0;
        car2 = call(f_00179A08, 0x14845C, d);
        r156 = 4.0f;
        f32(b) = f32(car2 + 0x88);
        f32(b + 4) = f32(car2 + 0x90);
        if (v145 == 0) {
            v158 = v137 != 0;
        } else {
            v158 = v137 ^ 1;
        }
        if (v158 != 0) r156 = -r156;
        r159 = r127 + r156;
        v164 = i32(v40);
        f32(b) = f32(b) + f32(v82 + 0x3C) * r159;
        r172 = 0.1f;
        f32(b + 4) = f32(b + 4) + f32(i32(frame.sp + 0x34) + 4) * r159;
        if (v164 == 0) r172 = f32(v40 + 4);
        r71 = 4.0f;
        v175 = i32(frame.sp + 0x30);
        if (4.0f < r172) i32(v175) = 7;
    } else {
        r44 = 0.1f;
        if (i32(v40) == 0) r44 = f32(v40 + 4);
        if (!(r44 < 3.0f) && !(abs(f32(v40 + 0x20)) < 12.200001f)) {
            i32(c) = 0;
        } else {
            i32(e) = v38 + 1;
            i32(c) = 0;
        }
        f32(frame.sp + 0x10) = f32(car + 0x88) + f32(car + 0x7C) * 10.0f;
        f32(frame.sp + 0x14) = f32(car + 0x8C) + f32(car + 0x80) * 10.0f;
        r71 = f32(car + 0x90) + f32(car + 0x84) * 10.0f;
        f32(frame.sp + 0x18) = r71;
        f32(b + 4) = r71;
        f32(b) = f32(frame.sp + 0x10);
    }
    return ret_f(r71, 1);
}
DECOMP_PORT(00148178, kDiffFloatRet)

static void decomp_00148530(void) {
    return ret(1);
}
DECOMP_PORT(00148530, 0)

static void decomp_00148538(void) {
    return ret(0);
}
DECOMP_PORT(00148538, 0)

static void decomp_00148540(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v17 = call_at(i32(i32(self) + 0x20), 0x148570, self);
    int32_t v24 = v17;
    if (i32(e) >= 0x259) {
        int32_t v29 = call(f_0013CEC8, 0x148598, i32(0x3CD170), i32(kHuntedCar));
        if (abs(f32(i32(v29 + d * 4 + 0x20) + 0x20)) < 2.0f) i32(f) = 7;
        v24 = v17;
    }
    return ret(v24);
}
DECOMP_PORT(00148540, 0)

static void decomp_001485E8(void) {
    return ret(1);
}
DECOMP_PORT(001485E8, 0)

static void decomp_001485F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v17 = call_at(i32(i32(self) + 0x20), 0x148620, self);
    int32_t v24 = v17;
    if (i32(e) >= 0x259) {
        int32_t v29 = call(f_0013CEC8, 0x148648, i32(0x3CD170), i32(kHuntedCar));
        int32_t v35 = i32(v29 + d * 4 + 0x20);
        if (0.0f < f32(v35 + 0x20) * f32(v35 + 0x28)) i32(f) = 7;
        v24 = v17;
    }
    return ret(v24);
}
DECOMP_PORT(001485F0, 0)

static void decomp_001486A8(void) {
    Frame frame(0x80);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r38;
    int32_t v40;
    int32_t v20 = call(f_0013CEC8, 0x1486EC, i32(0x3CD170), i32(kHuntedCar));
    int32_t v26 = i32(v20 + d * 4 + 0x20);
    i32(e) = i32(e) + 1;
    Num r32 = 0.1f;
    Num r33 = abs(f32(v26 + 0x20));
    if (i32(v26) == 0) r32 = f32(v26 + 4);
    if (!(r32 < 2.5f)) {
        r38 = 7.625f;
        v40 = 0;
        if (!(r33 < 7.625f)) return ret_f(r38, v40);
    }
    int32_t car = call(f_00179A08, 0x148764, i32(kHuntedCar));
    Num r50 = r33 - 5.0f;
    Num r54 = min(f32(car + 0x1B5C), r50);
    f32(frame.sp) = f32(car + 0x88) + f32(car + 0x7C) * r54;
    f32(frame.sp + 4) = f32(car + 0x8C) + f32(car + 0x80) * r54;
    f32(frame.sp + 8) = f32(car + 0x90) + f32(car + 0x84) * r54;
    Num r67 = f32(frame.sp);
    if (r50 < f32(car + 0x1B5C)) {
        int32_t v69 = i32(car + 0x90);
        u64(frame.sp) = u64(car + 0x88);
        i32(frame.sp + 8) = v69;
        r67 = f32(frame.sp);
    }
    r38 = f32(frame.sp + 8);
    i32(e) = 0x4B0;
    f32(b + 4) = r38;
    f32(b) = r67;
    v40 = 1;
    return ret_f(r38, v40);
}
DECOMP_PORT(001486A8, kDiffFloatRet)

static void decomp_00148830(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00149770, self + 8, b);
}
DECOMP_PORT(00148830, kDiffNoResult)

static void decomp_00148838(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 4);
    int32_t v11 = v7 + 1;
    if ((uint32_t)(v7 - 2) >= (uint32_t)0x1E0) {
        v11 = v7 < 2;
        if (v7 == 1) {
            int32_t v32 = call(f_0013CEC8, 0x1488C8, i32(0x3CD170), i32(kHuntedCar));
            if (abs(call_f(f_00149458, 0x1488D4, self, Num(f32(v32 + 4)))) < 4.0f) i32(self + 4) = 2;
            return tail(frame, f_001496F8, self + 8);
        }
        if (v11 == 0) {
            v11 = 0x1E2;
            if (v7 == 0x1E2) i32(self + 4) = 0;
        } else if (v7 == 0) {
            call(f_00149280, 0x1488A4, self);
            v11 = call(f_001499D0, 0x1488AC, self + 8);
            i32(self + 4) = 1;
        }
    } else {
        i32(self + 4) = v11;
    }
    return ret(v11);
}
DECOMP_PORT(00148838, 0)

static void decomp_00148928(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v67;
    int32_t v5;
    Num r72;
    Num r73;
    int32_t v78;
    int32_t v80;
    int32_t v25;
    int32_t v89;
    int32_t v29;
    int32_t v95;
    int32_t v40;
    int32_t v41;
    Num r49;
    int32_t v52;
    int32_t v55;
    int32_t v57;
    int32_t v59;
    Num r60;
    Num r62;
    v5 = 0;
    if (i32(self + 4) == 1) {
        v25 = i32(e);
        if (v25 == 0) {
            v29 = call(f_001494E0, 0x14898C, self, d);
            i32(e) = v29 + 1;
            if (v29 == -1) goto L148AA8;
            v25 = v29 + 1;
        }
        v40 = self + v25 * 0xCC - 0xA0;
        v41 = call(f_0013CEC8, 0x1489BC, i32(0x3CD170), d);
        u64(frame.sp) = u64(v41);
        r49 = call_f(f_00149458, 0x1489D8, self, Num(f32(frame.sp + 4)));
        f32(frame.sp + 4) = r49;
        v52 = call(f_001494C0, 0x1489E8, self, r49);
        v55 = i32(v40 + 0xC4);
        v57 = i32(v40 + 0xC0);
        v59 = v55;
        if (v55 < v57) {
            r60 = f32(frame.sp);
            r62 = f32(frame.sp + 4);
            for (;;) {
                v67 = v59 * 0x30 + v40;
                r72 = r62 - f32(v52 * 0x10 + v67 + 0xC);
                r73 = r60 - f32(v52 * 0x10 + v67 + 8);
                f32(frame.sp + 0x14) = r72;
                f32(frame.sp + 0x10) = r73;
                v78 = v59 + 1;
                if (r73 * r73 + r72 * r72 < f32(v67 + 0x2C)) i32(v40 + 0xC4) = v78;
                v59 = v78;
                if (v59 >= v57) {
                    v80 = i32(v40 + 0xC4);
                    if (v80 >= v57) break;
                    v89 = v80 * 0x30 + v40;
                    f32(c) = f32(v89 + 0x28);
                    v5 = call(f_001495F0, 0x148A98, self, b, v89, d);
                    return ret(v5);
                }
            }
        }
        v95 = 2;
        goto L148AAC;
    }
L148AA8:
    v95 = 7;
L148AAC:
    i32(f) = v95;
    return ret(v5);
}
DECOMP_PORT(00148928, 0)

static void decomp_00148AE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0013CEC8, 0x148AFC, i32(0x3CD170), b);
    Num r16 = call_f(f_00149458, 0x148B08, self, Num(f32(v9 + 4)));
    return ret(call(f_001494C0, 0x148B14, self, r16) != 0);
}
DECOMP_PORT(00148AE0, 0)

static void decomp_00148B28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_001499D0, 0x148B40, self + 8);
    i32(self + 4) = 0;
    return ret(v7);
}
DECOMP_PORT(00148B28, 0)

static void decomp_00148B58(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    int32_t i = 0;
    if (v1 == 1) {
        int32_t v4 = i32(self + 0x35C);
        if (v4 > 0) {
            for (;;) {
                if (i32(i * 0xCC + self + 0xF4) == -1) return ret(1);
                ++i;
                if (v1 != 1 || i >= v4) break;
            }
        }
    }
    return ret(0);
}
DECOMP_PORT(00148B58, 0)

static void decomp_00148BB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r23;
    int32_t car = call(f_00179A08, 0x148BD0, b);
    Num r11 = f32(car + 0x88);
    f32(frame.sp) = r11;
    Num r15 = 2.135f;
    Num r16 = f32(car + 0x90);
    f32(frame.sp + 4) = r16;
    Num r17 = f32(car + 0x7C);
    f32(frame.sp + 0x10) = r17;
    Num r18 = f32(car + 0x84);
    f32(frame.sp + 0x14) = r18;
    if (!(0.0f < f32(car + 0x1B5C))) {
        r23 = r18 * r15;
    } else {
        r15 = -2.135f;
        r23 = r18 * -2.135f;
    }
    Num r26 = f32(self);
    int32_t v27 = 1;
    Num r28 = r16 + r23;
    Num r29 = r11 + r17 * r15;
    Num r30 = f32(self + 4) - r28;
    f32(frame.sp + 4) = r28;
    Num r31 = r26 - r29;
    f32(frame.sp) = r29;
    Num r33 = r31 * r17 + r30 * r18;
    f32(frame.sp + 0x24) = r30;
    f32(frame.sp + 0x20) = r31;
    if (!(r33 < 0.0f)) v27 = 0;
    return ret_f(r33, v27);
}
DECOMP_PORT(00148BB8, kDiffFloatRet)

static void decomp_00148C80(void) {
    return ret(2);
}
DECOMP_PORT(00148C80, 0)

static void decomp_00148C88(void) {
    return ret(0);
}
DECOMP_PORT(00148C88, 0)

static void decomp_00148C90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    uint64_t v7 = u64(0x3F4728);
    uint64_t v8 = u64(0x3F4730);
    u64(frame.sp) = u64(0x3F4720);
    u64(frame.sp + 8) = v7;
    u64(frame.sp + 0x10) = v8;
    i32(frame.sp + 0x18) = i32(0x3F4738);
    if ((uint32_t)self >= (uint32_t)7) {
        v12 = (int32_t)0xFF000000u;
    } else {
        v12 = i32(frame.sp + self * 4);
    }
    return ret(v12);
}
DECOMP_PORT(00148C90, 0)

static void decomp_00148CF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    uint64_t v7 = u64(0x3F4700);
    uint64_t v8 = u64(0x3F4708);
    u64(frame.sp) = u64(0x3F46F8);
    u64(frame.sp + 8) = v7;
    u64(frame.sp + 0x10) = v8;
    u64(frame.sp + 0x18) = u64(0x3F4710);
    if ((uint32_t)self >= (uint32_t)8) {
        v12 = 0x3F4718 /* "unk" */;
    } else {
        v12 = i32(frame.sp + self * 4);
    }
    return ret(v12);
}
DECOMP_PORT(00148CF8, 0)

static void decomp_00148D70(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    if (v1 == 0) return ret_f(f32(self + 4), v1);
    return ret_f(0.1f, v1);
}
DECOMP_PORT(00148D70, kDiffFloatRet)

static void decomp_00148D98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t contest_car = call(f_001BBED0, 0x148DA8, self);
    return ret(call_at(i32(i32(contest_car) + 0x18), 0x148DBC, contest_car));
}
DECOMP_PORT(00148D98, 0)

static void decomp_00148DC8(void) {
    int32_t self = arg(0);
    int32_t v1 = i32(setup_fix(self + 0x960));
    int32_t v2 = 0;
    if (v1 > 0 && i32(self) != 0x50) {
        ++v2;
        for (;;) {
            self += 0x78;
            if (v2 >= v1 || i32(self) == 0x50) break;
            ++v2;
        }
    }
    return ret(v2 != v1 ? v2 : -1);
}
DECOMP_PORT(00148DC8, 0)

static void decomp_00148E18(void) {
    return ret(0x64);
}
DECOMP_PORT(00148E18, 0)

static void decomp_00148E20(void) {
    return ret(0);
}
DECOMP_PORT(00148E20, 0)

static void decomp_00148E28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00148E28, 0)

static void decomp_00148E30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00148E30, 0)

static void decomp_00148E38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x10) + b * i32(self + 0xC));
}
DECOMP_PORT(00148E38, 0)

static void decomp_00148E50(void) {
    return ret(0);
}
DECOMP_PORT(00148E50, 0)

static void decomp_00148E58(void) {
    return ret(0);
}
DECOMP_PORT(00148E58, 0)

static void decomp_00148E60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00148E60, 0)

static void decomp_00148E68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4BA8;
    if ((b & 1) == 0) return ret(0x3F4BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00148E68, 0)

static void decomp_00148E90(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    int32_t v4 = i32(self);
    int32_t v5 = i32(v4);
    return ret(call_at(i32(v5 + 8), 0x148EB0, v4, v5));
}
DECOMP_PORT(00148E90, 0)

static void decomp_00148EC0(void) {
    const int32_t self = arg(0);
    i32(self) = 7;
    i32(self + 4) = -1;
    i32(self + 0x10) = 0;
    return ret(7);
}
DECOMP_PORT(00148EC0, kDiffNoResult)

static void decomp_00148ED8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v21 = 7;
    if (i32(kRaceTick) >= (i32(self + 0xC08) - b) * 0x14 + 0x12C) {
        int32_t i = 0;
        i32(self + 0xC0C) = modulo(i32(self + 0xC0C) + 1, 5);
        v21 = i32(self + 0xC0C);
        for (;;) {
            v33 = v21 + i;
            int32_t v39 = i32(self + modulo(v33, 5) * 8 + 0xC10);
            int32_t v40 = i32(v39);
            ++i;
            if (call_at(i32(v40 + 0x18), 0x148F7C, v39, v40) != 0) {
                i32(self + 0xC0C) = modulo(v33, 5);
                v21 = i32(self + 0xC0C);
                break;
            }
            v21 = i32(self + 0xC0C);
            if (i >= 5) break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(00148ED8, 0)

static void decomp_00148FB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0014A090, self + b * 0x18 + 8, c);
}
DECOMP_PORT(00148FB0, kDiffNoResult)

static void decomp_00148FD0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v20;
    int32_t v34;
    int32_t i = 0;
    call(f_003A5FD0, 0x149004, frame.sp, 0, 0x18);
    int32_t v17 = i32(self + 0xC08);
    if (v17 <= 0) {
        v20 = self + 0xC10;
        v34 = self + 0xC14;
    } else {
        v20 = self + 0xC10;
        for (;;) {
            int32_t v26 = i32(i * 0x18 + self + 8);
            if ((uint32_t)v26 < (uint32_t)6) {
                int32_t v29 = frame.sp + v26 * 4;
                i32(v29) = i32(v29) + 1;
            }
            ++i;
            if (i >= v17) {
                v34 = self + 0xC14;
                break;
            }
        }
    }
    int32_t v35 = v20;
    int32_t v37 = frame.sp;
    int32_t v38 = 5;
    for (;;) {
        int32_t v39 = i32(v35);
        int32_t v43 = call_at(i32(i32(v39) + 0x1C), 0x14908C, v39);
        if (v43 >= i32(v37)) {
            i32(v34) = 0;
        } else {
            i32(v34) = 1;
        }
        int32_t v48 = i32(v35 + 8);
        int32_t v52 = call_at(i32(i32(v48) + 0x1C), 0x1490B4, v48);
        if (v52 >= i32(v37 + 4)) {
            i32(v34 + 8) = 0;
        } else {
            i32(v34 + 8) = 1;
        }
        int32_t v57 = i32(v35 + 0x10);
        int32_t v61 = call_at(i32(i32(v57) + 0x1C), 0x1490DC, v57);
        v65 = v61 < i32(v37 + 8);
        if (v65 == 0) {
            i32(v34 + 0x10) = 0;
        } else {
            i32(v34 + 0x10) = 1;
        }
        v34 += 0x18;
        v37 += 0xC;
        v38 -= 3;
        v35 += 0x18;
        if (v38 < 0) return ret(v65);
    }
}
DECOMP_PORT(00148FD0, 0)

static void decomp_00149128(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v4 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v4;
    int32_t v5 = i32(frame.sp);
    Num r6 = f32(frame.sp + 4);
    int32_t v7 = i32(v5 + 0x14);
    Num r8 = f32(v5);
    Num r12 = r8 + (f32(v7) - r8) * r6;
    f32(frame.sp + 0x10) = r12;
    Num r13 = f32(v5 + 4);
    Num r17 = r13 + (f32(v7 + 4) - r13) * r6;
    f32(frame.sp + 0x14) = r17;
    Num r18 = f32(v5 + 8);
    Num r22 = r18 + (f32(v7 + 8) - r18) * r6;
    f32(frame.sp + 0x20) = r22;
    Num r23 = f32(v5 + 0xC);
    Num r31 = r23 + (f32(v7 + 0xC) - r23) * r6;
    Num r34 = rsqrt(1.0f, r22 * r22 + r31 * r31);
    Num r35 = r22 * r34;
    Num r36 = r31 * r34;
    Num r37 = -r35;
    f32(frame.sp + 0x20) = r36;
    f32(frame.sp + 0x24) = r37;
    Num r42 = r17 + r36 * 10.0f;
    Num r43 = r12 + r35 * 10.0f;
    f32(frame.sp + 0x14) = r42;
    f32(frame.sp + 0x10) = r43;
    f32(c + 4) = r42 + r37 * x0;
    f32(c) = r43 + r36 * x0;
    return ret(v5);
}
DECOMP_PORT(00149128, kDiffNoResult)

static void decomp_00149218(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v13 = call(f_0013CEC8, 0x149244, i32(0x3CD170), b);
    int32_t v19 = call(f_0013CEC8, 0x149254, i32(0x3CD170), b);
    return ret_f(f32(v13) + x0 * f32(v19 + 8), v19);
}
DECOMP_PORT(00149218, kDiffFloatRet | kDiffNoResult)

static void decomp_00149280(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v62;
    int32_t contest_car = call(f_001BBED0, 0x1492C4, i32(kHuntedCar));
    int32_t v25 = call_at(i32(i32(contest_car) + 0x18), 0x1492D8, contest_car);
    int32_t v29 = i32(kHuntedCar);
    int32_t v32 = i32(0x3CD170);
    f32(self + 0x364) = f32(i32(v25 + 0x2C) + 0xC);
    int32_t v34 = call(f_0013CEC8, 0x1492F8, v32, v29);
    Num r45 = f32(v34 + 4) - f32(self + 0x364) * 0.1f;
    f32(self + 0x360) = r45;
    int32_t v47 = call(f_0013A950, 0x149328, frame.sp, v25, r45);
    int32_t v50 = i32(self + 0x35C);
    int32_t v51 = 0;
    Num r52 = f32(self + 0x360);
    int32_t v53 = i32(frame.sp);
    if (v50 > 0) {
        v47 = 0xCC;
        for (;;) {
            int32_t v57 = v51 * v47;
            int32_t v60 = i32(v57 + self + 0xEC);
            int32_t i = 0;
            if (v60 <= 0) {
                v62 = v51 + 1;
            } else {
                v62 = v51 + 1;
                int32_t v64 = v60 - 1;
                for (;;) {
                    int32_t v67 = i * 0x30;
                    ++i;
                    int32_t v68 = v67 + (v57 + self) + 0x2C;
                    Num r72 = f32(v68 + 4);
                    Num r73 = f32(v68);
                    Num r75 = f32(v64 * 0x30 + (v57 + self) + 0x30);
                    f32(v68 + 0xC) = r72;
                    f32(v68 + 0x18) = r73;
                    f32(v68 + 8) = r73;
                    f32(v68 + 0x1C) = r75 + r75 - r72;
                    int32_t v78 = call(f_00178DB0, 0x1493AC);
                    call(f_00139E10, 0x1493D4, v78, v68 + 0x10, frame.sp + 0x10, 0, v53, Num(f32(v68 + 8)), Num(r52 + f32(v68 + 0xC)));
                    call(f_00139E10, 0x1493F8, v78, v68 + 0x20, frame.sp + 0x10, 0, v53, Num(f32(v68 + 0x18)), Num(r52 + f32(v68 + 0x1C)));
                    int32_t v104 = i32(v57 + self + 0xEC);
                    v64 = v104 - 1;
                    if (i >= v104) {
                        v50 = i32(self + 0x35C);
                        break;
                    }
                }
            }
            v51 = v62;
            v47 = 0xCC;
            if (v51 >= v50) break;
        }
    }
    return ret(v47);
}
DECOMP_PORT(00149280, kDiffNoResult)

static void decomp_00149458(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v12;
    Num r14;
    Num r7 = f32(self + 0x364);
    call(f_0039C750, 0x149480, Num(x0 - f32(self + 0x360) + r7), r7);
    v12 = result();
    r14 = result_f();
    Num r15 = r14;
    Num r16 = f32(self + 0x364);
    if (r16 * 0.5f < r15) r15 -= r16;
    return ret_f(r15, v12);
}
DECOMP_PORT(00149458, kDiffFloatRet | kDiffNoResult)

static void decomp_001494C0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v4 = 1;
    if (!(x0 < f32(self + 0x28))) v4 = 0;
    return ret(v4);
}
DECOMP_PORT(001494C0, 0)

static void decomp_001494E0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = -1;
    int32_t v14 = 0;
    int32_t v18 = call(f_0013CEC8, 0x149520, i32(0x3CD170), b);
    Num r23 = 1000000.0f;
    Num r28 = call_f(f_00149458, 0x149538, self, Num(f32(v18 + 4)));
    int32_t v29 = i32(self + 0x35C);
    if (v29 > 0) {
        for (;;) {
            int32_t v36 = v14 * 0xCC;
            if (i32(self + v36 + 0xF4) != -1) {
                ++v14;
            } else {
                Num r45 = call_f(f_0014A0A0, 0x14957C, self, self + v36 + 0x2C, r28);
                v29 = i32(self + 0x35C);
                if (r45 < r23) {
                    r23 = r45;
                    v12 = v14;
                }
                ++v14;
            }
            if (v14 >= v29) {
                if (v12 == -1) break;
                int32_t v53 = v12 * 0xCC;
                i32(v53 + self + 0xF4) = b;
                i32(v53 + self + 0xF0) = 0;
                break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001494E0, 0)

static void decomp_001495F0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v21 = call(f_0013CEC8, 0x149634, i32(0x3CD170), d);
    int32_t v27 = call(f_0013CEC8, 0x149644, i32(0x3CD170), d);
    Num r35 = call_f(f_00149458, 0x149654, self, Num(f32(v21 + 4)));
    int32_t v42 = call(f_001494C0, 0x149664, self, r35) * 0x10;
    int32_t v56 = 1;
    if (abs((r35 - f32(c + v42 + 0xC)) / max(10.0f, abs(f32(v27 + 0xC)))) < 4.0f) {
        u64(b) = u64(v42 + c + 0x10);
    } else {
        v56 = 0;
    }
    return ret(v56);
}
DECOMP_PORT(001495F0, 0)

static void decomp_001496F8(void) {
    const int32_t self = arg(0);
    int32_t v1;
    int32_t v10;
    int32_t v4;
    int32_t v5;
    v1 = i32(self + 0x354);
    if (v1 > 0) {
        v4 = v1;
        v1 = 0 - v4;
        v5 = v1 & 3;
        if (v5 == 0) {
            v10 = v4 - 4;
L149750:
            for (;;) {
                if (v10 != 0) break;
                return ret(v1);
            }
        } else {
            v1 = 1;
            if (v5 < 3) {
                v1 = v1 < v5;
                v4 = (v1 == 0 ? v4 - 1 : v4) - 1;
            }
            v10 = v4 - 1;
            if (v10 == 0) return ret(v1);
        }
        v10 -= 4;
        goto L149750;
    }
    return ret(v1);
}
DECOMP_PORT(001496F8, 0)

static void decomp_00149770(void) {
    Frame frame(0xC0);
    int32_t v47 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v130;
    int32_t v69;
    int32_t v70;
    Num r134;
    Num r72;
    int32_t v73;
    int32_t v144;
    Num r148;
    int32_t v87;
    int32_t v25;
    int32_t v26;
    int32_t v95;
    int32_t v104;
    int32_t v111;
    int32_t v55;
    int32_t v60;
    i32(self + 0x354) = 0;
    i8(self) = 0;
    if (b != 0) {
        v25 = 0;
        v26 = call_at(i32(i32(b) + 0x18), 0x1497D8, b, 0x3F47C8 /* "name" */, 0x3F47D0 /* "<unnamed>" */);
        call(f_003A7C70, 0x1497EC, self, v26, 0x20);
        i8(self + 0x1F) = 0;
        f32(self + 0x20) = call_f_at(i32(i32(b) + 0x28), 0x14980C, b, 0x3F47E0 /* "base_lon" */, Num(0.0f));
L149970:
        for (;;) {
            v47 = (uint32_t)i32(self + 0x354) < (uint32_t)4;
            if (v47 == 0) break;
            v47 = call_at(i32(i32(b) + 0x58), 0x149990, b, v25);
            v55 = v47;
            if (v55 == 0) break;
            v60 = call_at(i32(i32(v55) + 8), 0x149824, v55);
            v69 = v25 + 1;
            if (call(f_003A72D8, 0x149834, v60, 0x3F47F0 /* "way" */) == 0) {
                v70 = i32(self + 0x354);
                r72 = f32(self + 0x20);
                v73 = 0;
                i32(self + 0x354) = v70 + 1;
                i32(v70 * 0xCC + self + 0xE4) = 0;
                for (;;) {
                    if ((uint32_t)i32(v70 * 0xCC + self + 0xE4) >= (uint32_t)4) break;
                    v87 = call_at(i32(i32(v55) + 0x58), 0x149958, v55, v73);
                    if (v87 == 0) {
                        v25 = v69;
                        goto L149970;
                    }
                    v95 = call_at(i32(i32(v87) + 8), 0x149874, v87);
                    if (call(f_003A72D8, 0x149884, v95, 0x3F47B8 /* "waypoint" */) != 0) {
                        ++v73;
                    } else {
                        v104 = i32(v70 * 0xCC + self + 0xE4);
                        i32(v70 * 0xCC + self + 0xE4) = v104 + 1;
                        v111 = v104 * 0x30 + (v70 * 0xCC + self) + 0x24;
                        call_at(i32(i32(v87) + 0x3C), 0x1498C0, frame.sp, v87, 0x3F47A0);
                        u64(v111) = u64(frame.sp);
                        v130 = i32(i32(v87) + 0x28);
                        f32(v111 + 4) = f32(v111 + 4) + r72;
                        r134 = call_f_at(v130, 0x1498FC, v87, 0x3F47A8 /* "speed" */, Num(50.0f));
                        v144 = i32(i32(v87) + 0x28);
                        f32(v111 + 0x28) = r134 * 0.44444445f;
                        r148 = call_f_at(v144, 0x14992C, v87, 0x3F47B0 /* "rad" */, Num(5.0f));
                        f32(v111 + 0x2C) = r148 * r148;
                        ++v73;
                    }
                }
            }
            v25 = v69;
        }
    }
    return ret(v47);
}
DECOMP_PORT(00149770, kDiffNoResult)

static void decomp_001499D0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x354);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v4 = self + 0x24;
        for (;;) {
            i32(v4 + 0xC4) = 0;
            ++i;
            i32(v4 + 0xC8) = -1;
            v4 += 0xCC;
            v1 = i < i32(self + 0x354);
            if (v1 == 0) break;
        }
    }
    return ret(v1);
}
DECOMP_PORT(001499D0, 0)

static void decomp_00149A28(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x14) = 0;
    return;
}
DECOMP_PORT(00149A28, 0)

static void decomp_00149A30(void) {
    const int32_t self = arg(0);
    i32(self + 0x14) = 1;
    return ret(1);
}
DECOMP_PORT(00149A30, 0)

static void decomp_00149A40(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A5FD0, 0x149A74, b, 0, 0x620);
    int32_t i = 0;
    i32(b) = c;
    i8(b + 8) = 1;
    if (c > 0) {
        for (;;) {
            int32_t v29 = i * 0xC;
            ++i;
            i32(v29 + b + 0x14) = call(f_0014A170, 0x149A98);
            if (i >= c) break;
        }
    }
    return ret(1);
}
DECOMP_PORT(00149A40, 0)

static void decomp_00149AD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v34;
    int32_t v15;
    int32_t v18;
    int32_t v23;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    call(f_003A5FD0, 0x149B00, b, 0, 0x620);
    v15 = i32(self + 8);
    i8(b + 8) = 1;
    i32(b) = v15;
    v18 = call(f_0014A1C8, 0x149B18);
    v23 = i32(kHuntedCar);
    i32(v23 * 0xC + b + 0x14) = v18;
    v28 = i32(self + 8);
    v29 = 0;
    if (v28 > 0) {
        v30 = v28;
        v32 = v30 & 3;
        v34 = b + 0x18;
        if (v30 > 0) {
            if (v32 == 0) goto L149BA8;
            if (v32 >= 2) {
                if (v32 >= 3) {
                    if (v23 != 0) i32(b + 0x18) = 1;
                    v34 = b + 0x24;
                    v29 = 1;
                }
                if (v29 != v23) i32(v34) = 1;
                v34 += 0xC;
                ++v29;
            }
        }
        if (v29 != v23) i32(v34) = 1;
        ++v29;
        v28 = v29 < v30;
        v34 += 0xC;
        if (v28 == 0) return ret(v28);
L149BA8:
        for (;;) {
            if (v29 != v23) i32(v34) = 1;
            if (v29 + 1 != v23) i32(v34 + 0xC) = 1;
            if (v29 + 2 != v23) i32(v34 + 0x18) = 1;
            if (v29 + 3 != v23) i32(v34 + 0x24) = 1;
            v29 += 4;
            v28 = v29 < v30;
            v34 += 0x30;
            if (v28 == 0) break;
        }
    }
    return ret(v28);
}
DECOMP_PORT_INSIDE(00149AD8, 0)

static void decomp_00149D38(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(0x3CD588);
    call_at(i32(i32(v11) + 8), 0x149D70, v11, b);
    int32_t v21 = call(f_002112E8, 0x149D78, b);
    int32_t v26 = 0x3D0000;
    if (v21 != i32(kHuntedCar)) {
        if (i32(v26 - 0x2574) - i32(self + 0x10) < 0xB3) {
            Num r34 = call_f(f_0011DC10, 0x149DA4, b);
            Num r39 = call_f(f_0011DC90, 0x149DB0, b);
            call(f_0011B8C8, 0x149DE0, -1, 0x44, 0x3F4780 /* "Get that car!" */, Num(1.0f), r34, Num(r39 - 30.0f));
        }
        int32_t car = call(f_00179A08, 0x149DE8, i32(kHuntedCar));
        f32(frame.sp) = f32(car + 0x88);
        f32(frame.sp + 4) = f32(car + 0x90);
        v26 = call(f_0011C490, 0x149E04, frame.sp, b);
    }
    return ret(v26);
}
DECOMP_PORT_INSIDE(00149D38, 0)

static void decomp_00149E20(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t v5 = call(f_002112E8, 0x149E30, b);
    return ret(v5 != i32(kHuntedCar) ? 0x10 : 0x4F1);
}
DECOMP_PORT_INSIDE(00149E20, 0)

static void decomp_00149E58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t v8;
    int32_t v9;
    int32_t v11;
    v8 = i32(self + 4);
    v9 = 0;
    if (v8 != 0) {
        if (v8 != 1) goto L149ED0;
        v22 = call(f_002112E8, 0x149EB0, b);
        if (v22 != i32(kHuntedCar)) {
            v9 = 0x3F4768 /* "You can't stop it!" */;
            goto L149ED0;
        }
    } else {
        v11 = call(f_002112E8, 0x149E80, b);
        if (v11 == i32(kHuntedCar)) {
            v9 = 0x3F4740 /* "Your car is wrecked" */;
            goto L149ED8;
        }
    }
    v9 = 0x3F4758 /* "Awesome!" */;
L149ED0:
    if (v9 == 0) return ret(v9 != 0);
L149ED8:
    call(f_0011E960, 0x149EE0, v9);
    return ret(v9 != 0);
}
DECOMP_PORT_INSIDE(00149E58, 0)

static void decomp_00149EF8(void) {
    const int32_t self = arg(0);
    return ret((uint32_t)i32(self + 4) < (uint32_t)2);
}
DECOMP_PORT(00149EF8, 0)

static void decomp_00149F28(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) == 2);
}
DECOMP_PORT(00149F28, 0)

static void decomp_00149F38(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x28), 0x149F50, self) ^ 1);
}
DECOMP_PORT(00149F38, 0)

static void decomp_00149F60(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(kRaceTick);
    i32(self + 4) = 2;
    i32(self + 0x10) = v2;
    return ret(2);
}
DECOMP_PORT(00149F60, 0)

static void decomp_00149F78(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(kRaceTick);
    i32(self + 4) = 3;
    i32(self + 0x10) = v2;
    return ret(3);
}
DECOMP_PORT(00149F78, 0)

static void decomp_0014A050(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4B08;
    i32(kHuntedCar) = -1;
    return tail(f_001DA9C8, self, b);
}
DECOMP_PORT(0014A050, 0)

static void decomp_0014A070(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0014A070, 0)

static void decomp_0014A078(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0014A078, 0)

static void decomp_0014A080(void) {
    return ret(2);
}
DECOMP_PORT(0014A080, 0)

static void decomp_0014A088(void) {
    return ret(0);
}
DECOMP_PORT(0014A088, 0)

static void decomp_0014A090(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v5
    i32(self) = b;
    return;
}
DECOMP_PORT(0014A090, kDiffNoResult)

static void decomp_0014A0A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v13 = call(f_001494C0, 0x14A0BC, self, x0) * 0x10;
    return ret_f(abs(f32(b + v13 + 0xC) - x0), v13);
}
DECOMP_PORT(0014A0A0, kDiffFloatRet | kDiffNoResult)

static void decomp_0014A170(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_001BC2B0, 0x14A184);
#ifndef DECOMP_PARITY_TEST
    if (netplay_hooks::event_active && netplay_hooks::event_active()) {
        // Online/co-op: deterministic hunter score (zero divergent RNG across peers).
        const int32_t laps = v4 > 0 ? v4 : 1;
        const int32_t det = quotient(((laps + 1) / 2) * 0x64, laps);
        const int32_t clamped = det < 0 ? 0 : (det > 0x64 ? 0x64 : det);
        return ret(clamped);
    }
#endif
    int32_t roll = call(f_0012F4F0, 0x14A194, 4, v4 + 1);
    int32_t v24 = 0 >= quotient(roll * 0x64, v4) ? 0 : quotient(roll * 0x64, v4);
    return ret(0x63 < v24 ? 0x64 : v24);
}
DECOMP_PORT(0014A170, 0)

static void decomp_0014A1C8(void) {
    Frame frame(0x20);
    int32_t contest_car = call(f_001BBED0, 0x14A1E4, i32(kHuntedCar));
    int32_t v13 = call_at(i32(i32(contest_car) + 0x10), 0x14A1F8, contest_car);
    int32_t v16 = i32(v13);
    int32_t v18 = call(f_001BC2B0, 0x14A204);
    int32_t v31 = 0 >= quotient(v16 * 0x64 - 0x64, v18) ? 0 : quotient(v16 * 0x64 - 0x64, v18);
    return ret(0x63 >= v31 ? v31 : 0x64);
}
DECOMP_PORT(0014A1C8, 0)
