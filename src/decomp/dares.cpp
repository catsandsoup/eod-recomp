// Stop-and-Go and Whip Around: the stops, the turns and their screen texts.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011C730(void), f_00125388(void), f_00125558(void), f_0012DC30(void), f_0012E870(void), f_0012F3C8(void);
void f_0012F470(void), f_001385B0(void), f_00138D58(void), f_00139E10(void), f_0013A2B0(void), f_0013A950(void), f_0013AE88(void);
void f_0013B7C0(void), f_0013BBD8(void), f_0013CEC8(void), f_0013D460(void), f_0013E7B8(void), f_00144BB0(void), f_00148E68(void);
void f_00171A68(void), f_00172268(void), f_001722F8(void), f_00172930(void), f_001741C0(void), f_00176768(void), f_001767A8(void);
void f_00178DB0(void), f_00179A08(void), f_0018A970(void), f_0018AA88(void), f_001BBED0(void), f_001BC2B0(void), f_001D92A0(void);
void f_001D94D8(void), f_00210F98(void), f_00211CB8(void), f_00213238(void), f_00213260(void), f_00298900(void), f_0029B0E8(void);
void f_0029B2C8(void), f_0029C778(void), f_0029DC50(void), f_0029DD80(void), f_002E2D28(void), f_00327828(void), f_00327878(void);
void f_003278D8(void), f_00331DF0(void), f_00331E48(void);
}

using namespace decomp_lang;

static void decomp_00171030(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x17107C);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(00171030, 0)

static void decomp_001710A0(void) {
    return ret(0);
}
DECOMP_PORT(001710A0, 0)

static void decomp_001710A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710A8, 0)

static void decomp_001710B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710B0, 0)

static void decomp_001710B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710B8, 0)

static void decomp_001710C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710C0, 0)

static void decomp_001710C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710C8, 0)

static void decomp_001710D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710D0, 0)

static void decomp_001710D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001710D8, 0)

static void decomp_001710E0(void) {
    return ret(0);
}
DECOMP_PORT(001710E0, 0)

static void decomp_001710E8(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(001710E8, 0)

static void decomp_001710F8(void) {
    return ret(0);
}
DECOMP_PORT(001710F8, 0)

static void decomp_00171100(void) {
    return ret(0);
}
DECOMP_PORT(00171100, 0)

static void decomp_00171108(void) {
    return ret(0);
}
DECOMP_PORT(00171108, 0)

static void decomp_00171110(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i16(frame.sp + 0x40) = -1;
    call(f_001D94D8, 0x171134, frame.sp, c);
    int32_t car = call(f_00179A08, 0x17113C, b);
    return ret(call_at(i32(i32(car + 0x98) + 0x50), 0x171150, car, frame.sp));
}
DECOMP_PORT(00171110, kDiffNoResult)

static void decomp_00171160(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x48C) == b) i32(self + 0x48C) = -1;
    if (i32(self + 0x490) == b) i32(self + 0x490) = -1;
    if (i32(self + 0x494) == b) i32(self + 0x494) = -1;
    int32_t v6 = i32(self + 0x498);
    if (v6 == b) i32(self + 0x498) = -1;
    return ret(v6);
}
DECOMP_PORT(00171160, kDiffNoResult)

static void decomp_001711A0(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(001711A0, 0)

static void decomp_001711B0(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    Num r142;
    call(f_0013A2B0, 0x1711E8, frame.sp, 0, 4);
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x78) = 0x2710;
    i32(frame.sp + 0x70) = 0;
    Num r31 = f32(i32(frame.sp + 0x2C) + 0xC) * 0.8f + 20.0f;
    f32(frame.sp + 0x7C) = r31;
    call(f_0013A950, 0x171238, frame.sp + 0xC0, frame.sp, r31);
    u64(frame.sp + 0x70) = u64(frame.sp + 0xC0);
    i32(frame.sp + 0x78) = i32(frame.sp + 0xC8);
    Num r38 = f32(frame.sp + 0x74);
    int32_t v39 = i32(frame.sp + 0x70);
    int32_t v40 = i32(v39 + 0x14);
    Num r41 = f32(v39);
    f32(frame.sp + 0x80) = r41 + (f32(v40) - r41) * r38;
    Num r46 = f32(v39 + 4);
    f32(frame.sp + 0x84) = r46 + (f32(v40 + 4) - r46) * r38;
    Num r51 = f32(frame.sp + 0x74);
    Num r52 = f32(v39 + 8);
    f32(frame.sp + 0xC0) = r52 + (f32(v40 + 8) - r52) * r51;
    Num r57 = f32(v39 + 0xC);
    int32_t v60 = 0;
    int32_t v62 = frame.sp + 0x90;
    Num r74 = r57 + (f32(v40 + 0xC) - r57) * r51;
    f32(frame.sp + 0xC4) = r74;
    Num r75 = f32(frame.sp + 0xC0);
    Num r78 = rsqrt(1.0f, r75 * r75 + r74 * r74);
    f32(frame.sp + 0xC0) = r75 * r78;
    f32(frame.sp + 0xC4) = r74 * r78;
    Num r81 = f32(frame.sp + 0xC0);
    f32(frame.sp + 0xC0) = f32(frame.sp + 0xC4);
    f32(frame.sp + 0xC4) = -r81;
    u64(frame.sp + 0x88) = u64(frame.sp + 0xC0);
    int32_t v85 = i32(frame.sp + 0x70);
    Num r86 = f32(frame.sp + 0x8C);
    Num r88 = f32(frame.sp + 0x88);
    Num r90 = f32(frame.sp + 0x80);
    Num r91 = f32(frame.sp + 0x84);
    Num r92 = -f32(v85 + 0x28) * 0.475f;
    f32(frame.sp + 0xC4) = r91 + r86 * r92;
    f32(frame.sp + 0xC0) = r90 + r88 * r92;
    Num r98 = f32(v85 + 0x28) * 0.425f;
    f32(frame.sp + 0xD4) = r91 + r86 * r98;
    f32(frame.sp + 0xD0) = r90 + r88 * r98;
    for (;;) {
        Num r105 = f32(frame.sp + 0xC0);
        Num r106 = f32(frame.sp + 0xC4);
        Num r110 = to_float(v60) * 0.33333334f;
        Num r115 = r105 + (f32(frame.sp + 0xD0) - r105) * r110;
        f32(frame.sp + 0xE0) = r115;
        f32(frame.sp + 0xE4) = r106 + (f32(frame.sp + 0xD4) - r106) * r110;
        f32(v62) = r115;
        i32(v62 + 4) = 0;
        f32(v62 + 8) = f32(frame.sp + 0xE4);
        call(f_00211CB8, 0x1713E8, v62);
        Num r122 = f32(frame.sp + 0xC0);
        Num r125 = f32(frame.sp + 0xC4);
        int32_t v127 = v62 + 0xC;
        Num r130 = to_float(v60 + 1) * 0.33333334f;
        v60 += 2;
        Num r135 = r122 + (f32(frame.sp + 0xD0) - r122) * r130;
        f32(frame.sp + 0xE0) = r135;
        f32(frame.sp + 0xE4) = r125 + (f32(frame.sp + 0xD4) - r125) * r130;
        f32(v62 + 0xC) = r135;
        i32(v127 + 4) = 0;
        v62 += 0x18;
        f32(v127 + 8) = f32(frame.sp + 0xE4);
        call(f_00211CB8, 0x171450, v127);
        r142 = f32(frame.sp + 0x90);
        if ((uint32_t)v60 >= (uint32_t)4) {
            Num r144 = f32(frame.sp + 0x98);
            Num r147 = f32(frame.sp + 0xBC);
            f32(self + 8) = f32(frame.sp + 0xB4);
            f32(self) = r142;
            f32(self + 4) = r144;
            f32(self + 0xC) = r147;
            return ret(call(f_0013BBD8, 0x171484, frame.sp, 2));
        }
    }
}
DECOMP_PORT(001711B0, kDiffNoResult)

static void decomp_001714A8(void) {
    return tail(f_00171A68);
}
DECOMP_PORT(001714A8, kDiffNoResult)

static void decomp_001714B0(void) {
    Frame frame(0xC0);
    int32_t v15 = call(f_0012E870, 0x1714EC, 0x10DC, 0x3F8508 /* "StopAndGoMgr" */);
    i32(v15) = 0x3F8518;
    i32(v15 + 4) = 0;
    i32(v15 + 0xC) = 0x2710;
    i32(v15 + 8) = 0;
    i32(v15 + 0x54) = 0;
    i32(v15 + 0x5C) = 0x2710;
    i32(v15 + 0x58) = 0;
    int32_t v29 = 0x12;
    for (;;) {
        --v29;
        if (v29 == -1) {
            int32_t v32 = 0;
            Num r35 = call_f(f_0013AE88, 0x17155C);
            int32_t v37 = call(f_00178DB0, 0x171564);
            Num r45 = r35 * 0.8f;
            f32(v15 + 0x10) = r45;
            call(f_0013A950, 0x171588, frame.sp, v37, r45);
            int32_t v51 = i32(frame.sp + 8);
            u64(v15 + 4) = u64(frame.sp);
            i32(v15 + 0xC) = v51;
            Num r52 = f32(v15 + 8);
            int32_t v53 = i32(v15 + 4);
            int32_t v54 = i32(v53 + 0x14);
            Num r55 = f32(v53);
            f32(v15 + 0x14) = r55 + (f32(v54) - r55) * r52;
            Num r60 = f32(v53 + 4);
            int32_t v62 = i32(v15 + 4);
            f32(v15 + 0x18) = r60 + (f32(v54 + 4) - r60) * r52;
            Num r66 = f32(v15 + 8);
            int32_t v67 = i32(v62 + 0x14);
            Num r68 = f32(v62 + 8);
            Num r72 = r68 + (f32(v67 + 8) - r68) * r66;
            f32(frame.sp) = r72;
            Num r73 = f32(v62 + 0xC);
            int32_t v77 = v15 + 0x24;
            Num r89 = r73 + (f32(v67 + 0xC) - r73) * r66;
            Num r92 = rsqrt(1.0f, r72 * r72 + r89 * r89);
            f32(frame.sp) = r89 * r92;
            f32(frame.sp + 4) = -(r72 * r92);
            u64(v15 + 0x1C) = u64(frame.sp);
            int32_t v97 = i32(v15 + 4);
            Num r98 = f32(v15 + 0x20);
            Num r100 = f32(v15 + 0x1C);
            Num r102 = f32(v15 + 0x14);
            Num r103 = f32(v15 + 0x18);
            Num r104 = -f32(v97 + 0x28) * 0.475f;
            f32(frame.sp + 4) = r103 + r98 * r104;
            f32(frame.sp) = r102 + r100 * r104;
            Num r110 = f32(v97 + 0x28) * 0.425f;
            f32(frame.sp + 0x14) = r103 + r98 * r110;
            f32(frame.sp + 0x10) = r102 + r100 * r110;
            for (;;) {
                Num r117 = f32(frame.sp);
                Num r118 = f32(frame.sp + 4);
                Num r120 = f32(frame.sp + 0x10);
                Num r121 = f32(frame.sp + 0x14);
                Num r122 = to_float(v32) * 0.33333334f;
                i32(v77 + 4) = 0;
                Num r127 = r117 + (r120 - r117) * r122;
                Num r128 = r118 + (r121 - r118) * r122;
                f32(v77) = r127;
                f32(v77 + 8) = r128;
                f32(frame.sp + 0x20) = r127;
                f32(frame.sp + 0x24) = r128;
                call(f_00211CB8, 0x171724, v77);
                Num r133 = f32(frame.sp);
                Num r137 = f32(frame.sp + 4);
                int32_t v138 = v77 + 0xC;
                Num r141 = to_float(v32 + 1) * 0.33333334f;
                v32 += 2;
                Num r146 = r133 + (f32(frame.sp + 0x10) - r133) * r141;
                Num r147 = r137 + (f32(frame.sp + 0x14) - r137) * r141;
                f32(v77 + 0xC) = r146;
                f32(v138 + 8) = r147;
                v77 += 0x18;
                f32(frame.sp + 0x20) = r146;
                f32(frame.sp + 0x24) = r147;
                i32(v138 + 4) = 0;
                call(f_00211CB8, 0x171788, v138);
                if ((uint32_t)v32 >= (uint32_t)4) {
                    int32_t v152 = 0;
                    int32_t v153 = call(f_00178DB0, 0x17179C);
                    Num r164 = r35 * 0.8f + 20.0f;
                    f32(v15 + 0x60) = r164;
                    call(f_0013A950, 0x1717CC, frame.sp, v153, r164);
                    int32_t v170 = i32(frame.sp + 8);
                    u64(v15 + 0x54) = u64(frame.sp);
                    i32(v15 + 0x5C) = v170;
                    Num r171 = f32(v15 + 0x58);
                    int32_t v172 = i32(v15 + 0x54);
                    int32_t v173 = i32(v172 + 0x14);
                    Num r174 = f32(v172);
                    f32(v15 + 0x64) = r174 + (f32(v173) - r174) * r171;
                    Num r179 = f32(v172 + 4);
                    int32_t v181 = i32(v15 + 0x54);
                    f32(v15 + 0x68) = r179 + (f32(v173 + 4) - r179) * r171;
                    Num r185 = f32(v15 + 0x58);
                    int32_t v186 = i32(v181 + 0x14);
                    Num r187 = f32(v181 + 8);
                    Num r191 = r187 + (f32(v186 + 8) - r187) * r185;
                    f32(frame.sp) = r191;
                    Num r192 = f32(v181 + 0xC);
                    int32_t v196 = v15 + 0x74;
                    Num r208 = r192 + (f32(v186 + 0xC) - r192) * r185;
                    Num r211 = rsqrt(1.0f, r191 * r191 + r208 * r208);
                    f32(frame.sp) = r208 * r211;
                    f32(frame.sp + 4) = -(r191 * r211);
                    u64(v15 + 0x6C) = u64(frame.sp);
                    int32_t v216 = i32(v15 + 0x54);
                    Num r217 = f32(v15 + 0x70);
                    Num r219 = f32(v15 + 0x6C);
                    Num r221 = f32(v15 + 0x64);
                    Num r222 = f32(v15 + 0x68);
                    Num r223 = -f32(v216 + 0x28) * 0.475f;
                    f32(frame.sp + 4) = r222 + r217 * r223;
                    f32(frame.sp) = r221 + r219 * r223;
                    Num r229 = f32(v216 + 0x28) * 0.425f;
                    f32(frame.sp + 0x14) = r222 + r217 * r229;
                    f32(frame.sp + 0x10) = r221 + r219 * r229;
                    for (;;) {
                        Num r236 = f32(frame.sp);
                        Num r237 = f32(frame.sp + 4);
                        Num r239 = f32(frame.sp + 0x10);
                        Num r240 = f32(frame.sp + 0x14);
                        Num r241 = to_float(v152) * 0.33333334f;
                        i32(v196 + 4) = 0;
                        Num r246 = r236 + (r239 - r236) * r241;
                        Num r247 = r237 + (r240 - r237) * r241;
                        f32(v196) = r246;
                        f32(v196 + 8) = r247;
                        f32(frame.sp + 0x20) = r246;
                        f32(frame.sp + 0x24) = r247;
                        call(f_00211CB8, 0x171964, v196);
                        Num r252 = f32(frame.sp);
                        Num r256 = f32(frame.sp + 4);
                        int32_t v257 = v196 + 0xC;
                        Num r260 = to_float(v152 + 1) * 0.33333334f;
                        v152 += 2;
                        Num r265 = r252 + (f32(frame.sp + 0x10) - r252) * r260;
                        Num r266 = r256 + (f32(frame.sp + 0x14) - r256) * r260;
                        f32(v196 + 0xC) = r265;
                        f32(v257 + 8) = r266;
                        v196 += 0x18;
                        f32(frame.sp + 0x20) = r265;
                        f32(frame.sp + 0x24) = r266;
                        i32(v257 + 4) = 0;
                        call(f_00211CB8, 0x1719C8, v257);
                        if ((uint32_t)v152 >= (uint32_t)4) {
                            call(f_00172268, 0x1719DC, v15);
                            i32(0x3CDA08) = v15;
                            return ret(v15);
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(001714B0, 0)

static void decomp_00171A18(void) {
    Frame frame(0x10);
    call(f_00119290, 0x171A2C, 0x447108);
    Num r10 = f32(0x3F0FF4);
    i32(0x447100) = (int32_t)0xFFFF0000u;
    f32(0x4470F8) = r10;
    i32(0x447104) = (int32_t)0xFFFF0000u;
    f32(0x4470FC) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(00171A18, kDiffFloatRet)

static void decomp_00171A68(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x3CDA08);
    if (v5 == 0) return ret(v5);
    call(f_003278D8, 0x171A8C);
    int32_t v10 = i32(0x3CDA08);
    call(f_00327828, 0x171A9C, v10 + 0x24, v10 + 0x30);
    int32_t v16 = i32(0x3CDA08);
    call(f_00327828, 0x171AAC, v16 + 0x74, v16 + 0x80);
    int32_t v22 = i32(0x3CDA08);
    call(f_00327828, 0x171ABC, v22 + 0x30, v22 + 0x3C);
    int32_t v28 = i32(0x3CDA08);
    call(f_00327828, 0x171ACC, v28 + 0x80, v28 + 0x8C);
    int32_t v34 = i32(0x3CDA08);
    call(f_00327828, 0x171ADC, v34 + 0x3C, v34 + 0x48);
    int32_t v40 = i32(0x3CDA08);
    call(f_00327828, 0x171AEC, v40 + 0x8C, v40 + 0x98);
    return tail(frame, f_00327878);
}
DECOMP_PORT(00171A68, kDiffNoResult)

static void decomp_00171B10(void) {
    const int32_t c = arg(2);
    return ret(c != 4);
}
DECOMP_PORT(00171B10, 0)

static void decomp_00171B20(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r130;
    Num r259;
    Num r147;
    Num r148;
    Num r149;
    Num r150;
    Num r151;
    Num r152;
    Num r153;
    Num r154;
    Num chance;
    Num r283;
    int32_t v32;
    Num r160;
    int32_t car;
    int32_t v38;
    Num r294;
    int32_t v42;
    Num r46;
    Num r48;
    int32_t v308;
    int32_t v53;
    Num r56;
    Num r185;
    Num r190;
    Num r63;
    Num r191;
    int32_t v65;
    int32_t v66;
    Num r192;
    int32_t v71;
    Num r201;
    Num r99;
    Num r101;
    Num r102;
    int32_t i;
    Num r112;
    int32_t v240;
    int32_t v243;
    int32_t v121;
    int32_t v251;
    int32_t v252;
    int32_t v254;
    int32_t v255;
    v32 = 0;
    if (call(f_00210F98, 0x171B74) == 1) {
        car = call(f_00179A08, 0x171B88, d);
        v38 = i32(car + 0x260);
        v42 = call_at(i32(i32(v38) + 0x18), 0x171BA0, v38);
        r46 = f32(car + 0x1B64);
        r48 = f32(v42 + 0x4C);
        v53 = self + d * 0x1C + 0x2DC;
        r56 = call_f(f_0013AE88, 0x171BC0);
        r63 = f32(kRaceClock);
        v65 = 1;
        if (!(f32(v42 + 0x50) < 0.8888889f)) v65 = 0;
        v66 = i32(e);
        if ((uint32_t)(v66 - 6) >= (uint32_t)0xF) {
            if ((uint32_t)v66 < (uint32_t)0x17) {
                if (v66 == 0) {
                    r294 = r56 * 0.25f;
                    if (!(r294 < r48)) {
                        v121 = i32(e);
                        goto L17219C;
                    }
                    if (!(r48 < r294 + 10.0f)) goto L172198;
                    i32(self + 0x2D8) = 1;
                    i32(e) = 1;
                    goto L172198;
                }
                if (v66 == 1) {
                    if (!(f32(self + 0x10) < r48 + max(8.888889f, r46) * 2.5f)) goto L172198;
                    i = 0;
                    if (i32(i32(0x3CD170)) - 1 > 0) {
                        v240 = i32(0x3CD170);
                        for (;;) {
                            v243 = call(f_0013CEC8, 0x171D14, v240, d);
                            v251 = i32(v243 + (i32(v240) * 2 + i) * 4 + 0x20);
                            v252 = i32(v251);
                            if (v252 != 0) {
                                r259 = f32(v42 + 0x44);
                                break;
                            }
                            if (d != i32(v251 + 0xC)) {
                                v254 = i32(v251 + 0x10);
                            } else {
                                v254 = i32(v251 + 8);
                            }
                            v255 = i32(0x3CD170);
                            if (v254 != 0) {
                                ++i;
                                v240 = i32(0x3CD170);
                                if (i < i32(v255) - 1) continue;
                            }
                            if (v252 == 0) goto L171D70;
                            r259 = f32(v42 + 0x44);
                            break;
                        }
                        i32(v53 + 8) = 0;
                        goto L171DA4;
                    }
L171D70:
                    r259 = call_f(f_0012F3C8, 0x171D90, 3, Num(0.0f), Num(f32(i32(self + 4) + 0x28) * 0.5f));
                    i32(v53 + 8) = 1;
L171DA4:
                    chance = call_f(f_0012F3C8, 0x171DBC, 3, Num(1.0f), Num(10.0f));
                    r283 = f32(self + 0x10) + chance;
                    call(f_00139E10, 0x171DE4, v42, v53, frame.sp, 0, i32(self + 4), r259, r283);
                    f32(v53 + 0x14) = r63;
                    f32(v53 + 0xC) = r283;
                    f32(v53 + 0x10) = r259;
                    i32(e) = 2;
                    goto L172198;
                }
                if (v66 == 2) {
                    if (!(f32(self + 0x10) < r48)) {
                        if (call(f_0013E7B8, 0x171E3C, Num(f32(v53 + 0xC) - r48), r46, r46, Num(8.829f)) == 0) {
                            r185 = f32(v53 + 0x14);
                            goto L171E5C;
                        }
                        f32(c) = 4.4444447f;
                    } else {
                        i32(c) = 0;
                        i32(e) = 5;
                    }
                    r185 = f32(v53 + 0x14);
L171E5C:
                    r190 = f32(b);
                    r191 = f32(b + 4);
                    r192 = f32(v53);
                    r201 = max(0.0f, min((r63 - r185) * 0.8f, 1.0f));
                    f32(frame.sp + 4) = r191 + (f32(v53 + 4) - r191) * r201;
                    f32(frame.sp) = r190 + (r192 - r190) * r201;
                    u64(b) = u64(frame.sp);
                    if (i32(v53 + 8) == 0) {
                        v121 = i32(e);
                        goto L17219C;
                    }
                    if (!(1.5f < r63 - f32(v53 + 0x14))) {
                        v121 = i32(e);
                        goto L17219C;
                    }
                    f32(b) = f32(v53) + f32(self + 0x1C) * -5.4900002f;
                    f32(b + 4) = f32(v53 + 4) + f32(self + 0x20) * -5.4900002f;
                    goto L172198;
                }
                if (v66 == 3) {
                    f32(c) = 8.888889f;
                    r147 = f32(car + 0x88);
                    r148 = f32(v53);
                    f32(frame.sp) = r147;
                    r149 = r148 - r147;
                    r150 = f32(car + 0x90);
                    r151 = f32(v53 + 4);
                    f32(frame.sp + 4) = r150;
                    r152 = r151 - r150;
                    r153 = f32(car + 0x7C);
                    f32(frame.sp + 0x10) = r153;
                    r154 = f32(car + 0x84);
                    f32(frame.sp + 0x20) = r149;
                    f32(frame.sp + 0x14) = r154;
                    f32(frame.sp + 0x24) = r152;
                    if (r149 * r153 + r152 * r154 < 0.0f) f32(c) = -8.888889f;
                    u64(b) = u64(v53);
                    r160 = f32(self + 0x60);
                    if (!(r48 < r160)) {
                        if (!(r160 + 13.0f < r48)) goto L172198;
                        i32(e) = 4;
                        goto L172198;
                    }
                    if (v65 == 0) {
                        i32(e) = 5;
                        goto L172198;
                    }
                    f32(v53 + 0x18) = r63;
                    i32(e) = 0x16;
                    goto L172198;
                }
                if (v66 == 4) {
                    r130 = f32(self + 0x10);
                    f32(frame.sp) = f32(car + 0x88);
                    f32(frame.sp + 4) = f32(car + 0x90);
                    if (r130 < r48 && r48 < f32(self + 0x60) + 13.0f) i32(e) = 3;
                    f32(c) = -8.888889f;
                    u64(b) = u64(self + 0x14);
                    v121 = i32(e);
                    goto L17219C;
                }
                if (v66 == 5) {
                    if (f32(self + 0x60) < r48) {
                        i32(e) = 3;
                        goto L172198;
                    }
                    if (r48 < f32(self + 0x10)) {
                        i32(e) = 1;
                        goto L172198;
                    }
                    i32(c) = 0;
                    if (v65 == 0) goto L172198;
                    i32(e) = 6;
                    goto L172198;
                }
                if (v66 == 0x16) {
                    call(f_00139E10, 0x1720EC, v42, frame.sp, frame.sp + 0x30, 0, i32(self + 4), Num(f32(v53 + 0x10)), Num(f32(v42 + 0x4C) + 20.0f));
                    r99 = f32(b);
                    r101 = f32(frame.sp);
                    r102 = f32(frame.sp + 4);
                    r112 = max(0.0f, min((r63 - f32(v53 + 0x18)) * 0.14285715f, 1.0f));
                    f32(frame.sp + 0x44) = r102 + (f32(b + 4) - r102) * r112;
                    f32(frame.sp + 0x40) = r101 + (r99 - r101) * r112;
                    u64(b) = u64(frame.sp + 0x40);
                    if (7.0f <= r63 - f32(v53 + 0x18)) {
                        i32(e) = 0;
                        goto L172198;
                    }
                    v121 = i32(e);
                    goto L17219C;
                }
            }
            call(f_00331DF0, 0x172198, 0x3F84E8 /* "SAGSubtaskManager: bad state %d" */, i32(e));
        } else {
            if (v65 == 0) {
                v71 = 5;
            } else {
                i32(e) = v66 + 1;
                if (v66 != 0x14) goto L171C2C;
                v71 = 0x16;
                f32(v53 + 0x18) = r63;
            }
            i32(e) = v71;
L171C2C:
            i32(c) = 0;
            u64(b) = u64(v53);
        }
L172198:
        v121 = i32(e);
L17219C:
        v308 = call(f_001722F8, 0x1721A4, kKeep, v121);
        v32 = v308;
        if (v308 != 0) {
            i32(f) = i32(f) | 0x202;
            v32 = v308;
        }
    }
    return ret(v32);
}
DECOMP_PORT(00171B20, 0)

static void decomp_00172200(void) {
    const int32_t b = arg(1);
    if ((uint32_t)(b - 6) >= (uint32_t)0xF) {
        if ((uint32_t)(b - 2) < (uint32_t)0x15) {
            if (b == 2) return ret(1);
            if (b == 3) return ret(3);
            if (b == 4) return ret(4);
            if (b == 5) return ret(2);
            if (b == 0x16) return ret(5);
        }
        return ret(0);
    }
    return ret(2);
}
DECOMP_PORT(00172200, 0)

static void decomp_00172268(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x2D8) = 0;
    return;
}
DECOMP_PORT(00172268, 0)

static void decomp_00172270(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3CDA08) = 0;
    i32(self) = 0x3F8518;
    return tail(f_00148E68, self, b);
}
DECOMP_PORT(00172270, 0)

static void decomp_00172288(void) {
    return ret(0);
}
DECOMP_PORT(00172288, 0)

static void decomp_00172290(void) {
    return ret(0);
}
DECOMP_PORT(00172290, 0)

static void decomp_00172298(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00172298, 0)

static void decomp_001722A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001722A0, 0)

static void decomp_001722A8(void) {
    return ret(2);
}
DECOMP_PORT(001722A8, 0)

static void decomp_001722B0(void) {
    return ret(0);
}
DECOMP_PORT(001722B0, 0)

static void decomp_001722B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4BA8;
    if ((b & 1) == 0) return ret(0x3F4BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001722B8, 0)

static void decomp_001722E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x10) + b * i32(self + 0xC));
}
DECOMP_PORT(001722E0, 0)

static void decomp_001722F8(void) {
    const int32_t b = arg(1);
    return ret((uint32_t)b >= (uint32_t)2);
}
DECOMP_PORT(001722F8, 0)

static void decomp_00172308(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00172308, 0)

static void decomp_00172310(void) {
    Frame frame(0x10);
    call(f_00119290, 0x172324, 0x447120);
    Num r10 = f32(0x3F0FF4);
    i32(0x447118) = (int32_t)0xFFFF0000u;
    f32(0x447110) = r10;
    i32(0x44711C) = (int32_t)0xFFFF0000u;
    f32(0x447114) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(00172310, kDiffFloatRet)

static void decomp_00172360(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x17237C, 8, 0x3F8690 /* "WhipAroundSubtaskManager" */);
    i32(v7) = 0x3F86B0;
    int32_t v13 = call(f_00176768, 0x172390);
    int32_t v17 = call(f_00125388, 0x172398, i32(v13 + 0x40));
    int32_t v20 = i32(v17 + 0x20);
    f32(v7 + 4) = call_f_at(i32(i32(v20) + 0x28), 0x1723B8, v20, 0x3F8678 /* "whip_around_start_t" */, Num(4.0f));
    return ret(v7);
}
DECOMP_PORT(00172360, 0)

static void decomp_001723D0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r129;
    int32_t v131;
    Num r135;
    int32_t v139;
    int32_t v142;
    Num r143;
    Num r145;
    int32_t contest_car;
    Num r150;
    Num r153;
    int32_t v29;
    Num r159;
    int32_t v37;
    int32_t v42;
    int32_t v46;
    int32_t v174;
    int32_t v48;
    Num r176;
    int32_t v50;
    Num r179;
    int32_t v52;
    Num r185;
    Num r58;
    Num r187;
    int32_t v57;
    Num r61;
    Num r191;
    Num r66;
    int32_t v70;
    int32_t v199;
    Num r202;
    Num r206;
    Num r207;
    int32_t v85;
    Num r89;
    int32_t v220;
    Num r93;
    Num r97;
    int32_t v225;
    Num r103;
    Num r105;
    Num r109;
    Num r113;
    Num r114;
    Num r119;
    contest_car = call(f_001BBED0, 0x172410, d);
    v29 = call_at(i32(i32(contest_car) + 0x10), 0x172424, contest_car);
    v37 = 0;
    if (call(f_001741C0, 0x17242C) == 0) {
        v42 = call_at(i32(i32(contest_car) + 0x18), 0x172444, contest_car);
        v46 = i32(e);
        v48 = v46 & 0xF;
        v50 = (v46 & 0xF0) >> 4;
        if ((uint32_t)v48 < (uint32_t)5) {
            v52 = v48;
            if (v52 != 2 && v52 != 3) {
                if (v52 == 4) {
                    r135 = f32(v42 + 0x4C);
                    v139 = i32(v42 + 0x2C);
                    if (100.0f < r135) r135 = 0.0f;
                    v142 = i32(v139 + 0x20);
                    r143 = f32(b);
                    r145 = f32(b + 4);
                    r150 = r143 + f32(v142 + 8) * 40.0f;
                    f32(frame.sp) = r150;
                    r153 = r145 + f32(v142 + 0xC) * 40.0f;
                    f32(frame.sp + 4) = r153;
                    if (r135 < 20.0f) {
                        r159 = r135 * 0.05f;
                        f32(frame.sp + 0x24) = r153 + (r145 - r153) * r159;
                        f32(frame.sp + 0x20) = r150 + (r143 - r150) * r159;
                        u64(b) = u64(frame.sp + 0x20);
                        r58 = f32(v42 + 0x4C);
                        goto L17282C;
                    }
                    v48 = 0;
                } else {
                    v57 = i32(v42 + 0x2C);
                    r58 = f32(v42 + 0x4C);
                    r61 = f32(v57 + 0xC) - r58;
                    r66 = r61 / max(0.1f, f32(v42 + 0x50));
                    if (v48 != 0) {
                        v85 = i32(i32(v57 + 0x20) + 0x14);
                        u64(frame.sp + 0x10) = u64(v85 + 8);
                        r89 = f32(frame.sp + 0x10);
                        r93 = f32(self + 4) - r66;
                        f32(frame.sp + 0x10) = f32(frame.sp + 0x14);
                        f32(frame.sp + 0x14) = -r89;
                        r97 = f32(v85 + 0x28);
                        r103 = r97 * 0.5f + r97 * to_float(v50) / 8.0f;
                        r105 = f32(v85) + f32(v85 + 8) * r103;
                        f32(frame.sp) = r105;
                        r109 = f32(v85 + 4) + f32(v85 + 0xC) * r103;
                        f32(frame.sp + 4) = r109;
                        if (!(r93 < 1.5f)) {
                            u64(b) = u64(frame.sp);
                            r129 = f32(v42 + 0x50);
                            v131 = call(f_0013E7B8, 0x172618, r61, r129, r129, Num(12.262501f));
                            r58 = f32(v42 + 0x4C);
                            v48 = v131 != 0 ? 2 : v48;
                            goto L17282C;
                        }
                        r113 = f32(b);
                        r114 = f32(b + 4);
                        r119 = max(r93 * 0.6666667f, 0.0f);
                        f32(frame.sp + 0x10) = r113 + (r105 - r113) * r119;
                        f32(frame.sp + 0x14) = r114 + (r109 - r114) * r119;
                        u64(b) = u64(frame.sp + 0x10);
                        r58 = f32(v42 + 0x4C);
                        goto L17282C;
                    }
                    if (!(r66 < f32(self + 4)) || i32(v29) == 0) goto L17282C;
                    v70 = call(f_001BC2B0, 0x1724D4);
                    if (i32(v29) != v70) {
                        v48 = 1;
                        v50 = call(f_0012F470, 0x1724F0, 3, 0, 8);
                    }
                }
            } else {
                v174 = i32(i32(i32(v42 + 0x2C) + 0x20) + 0x14);
                u64(frame.sp) = u64(v174 + 8);
                r176 = f32(frame.sp);
                f32(frame.sp) = f32(frame.sp + 4);
                f32(frame.sp + 4) = -r176;
                r179 = f32(v174 + 0x28);
                r185 = r179 * 0.5f + r179 * to_float(v50) / 8.0f;
                r187 = f32(v174) + f32(v174 + 8) * r185;
                f32(b) = r187;
                r191 = f32(v174 + 4) + f32(v174 + 0xC) * r185;
                f32(b + 4) = r191;
                if (v48 == 2) {
                    if (f32(v42 + 0x50) < 2.2222223f) v48 = 3;
                    v199 = i32(v42 + 0x2C);
                    r202 = 20.0f;
                    i32(f) = i32(f) | 0x140;
                    u64(frame.sp) = u64(i32(v199 + 0x20) + 8);
                    r206 = f32(frame.sp + 4);
                    r207 = -f32(frame.sp);
                    f32(frame.sp) = r206;
                    f32(frame.sp + 4) = r207;
                    if ((v50 & 1) != 0) r202 = -20.0f;
                    f32(b + 4) = r191 + r207 * r202;
                    f32(b) = r187 + r206 * r202;
                }
                if (!(f32(v29 + 8) < 10.0f)) {
                    r58 = f32(v42 + 0x4C);
                    goto L17282C;
                }
                v48 = 4;
            }
        }
        r58 = f32(v42 + 0x4C);
L17282C:
        v220 = 0;
        if (!(r58 < 35.0f)) {
            v225 = v50 * 0x10;
            if (!(f32(i32(v42 + 0x2C) + 0xC) - r58 < 35.0f)) goto L17286C;
        }
        v220 = 1;
        v225 = v50 * 0x10;
L17286C:
        v37 = v48 != 0;
        i32(e) = v48 | v225 | (v220 * 0x100);
    }
    return ret(v37);
}
DECOMP_PORT(001723D0, 0)

static void decomp_001728B0(void) {
    return ret(1);
}
DECOMP_PORT(001728B0, 0)

static void decomp_001728B8(void) {
    const int32_t b = arg(1);
    return ret(((b >> 8) ^ 1) & 1);
}
DECOMP_PORT(001728B8, 0)

static void decomp_001728C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00148E68, self, b);
}
DECOMP_PORT(001728C8, 0)

static void decomp_001728D0(void) {
    return ret(0);
}
DECOMP_PORT(001728D0, 0)

static void decomp_001728D8(void) {
    return ret(0);
}
DECOMP_PORT(001728D8, 0)

static void decomp_001728E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001728E0, 0)

static void decomp_001728E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001728E8, 0)

static void decomp_001728F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001728F0, 0)

static void decomp_001728F8(void) {
    return ret(2);
}
DECOMP_PORT(001728F8, 0)

static void decomp_00172900(void) {
    return ret(0);
}
DECOMP_PORT(00172900, 0)

static void decomp_00172908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4BA8;
    if ((b & 1) == 0) return ret(0x3F4BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00172908, 0)

static void decomp_00172930(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r10 = f32(b + 0x88) - f32(self + 0x24);
    int32_t v12 = 0;
    f32(frame.sp) = r10;
    Num r15 = f32(b + 0x8C) - f32(self + 0x28);
    f32(frame.sp + 4) = r15;
    Num r18 = f32(b + 0x90) - f32(self + 0x2C);
    f32(frame.sp + 8) = r18;
    if (r10 * r10 + r15 * r15 + r18 * r18 < 9.0f && 0.8f < f32(self + 0x18) * f32(b + 0x7C) + f32(self + 0x1C) * f32(b + 0x80) + f32(self + 0x20) * f32(b + 0x84) && 0.8f < f32(self + 0xC) * f32(b + 0x70) + f32(self + 0x10) * f32(b + 0x74) + f32(self + 0x14) * f32(b + 0x78)) {
        int32_t v52 = 1;
        if (!(0.8f < f32(self) * f32(b + 0x64) + f32(self + 4) * f32(b + 0x68) + f32(self + 8) * f32(b + 0x6C))) v52 = 0;
        v12 = v52;
    }
    return ret(v12);
}
DECOMP_PORT(00172930, 0)

static void decomp_00172A70(void) {
    Frame frame(0xE0);
    int32_t v69;
    int32_t v14 = i32(0x3CDA80);
    int32_t i = 0;
    if (v14 > 0) {
        int32_t v23 = 0x3CDA48;
        int32_t v24 = 0x3CDA50;
        for (;;) {
            int32_t v25 = i32(v24);
            int32_t car = call(f_00179A08, 0x172AE4, v25);
            i16(frame.sp + 0x40) = -1;
            call(f_001D92A0, 0x172AF8, frame.sp, v25);
            if (call(f_00172930, 0x172B04, frame.sp, car) != 0) {
                v69 = i32(0x3CDA80);
            } else {
                if (i32(0x3CDA78) != v23) {
                    i32(frame.sp + 0x30) = 0;
                    i32(frame.sp + 0x34) = 0;
                    i32(frame.sp + 0x38) = 0;
                } else {
                    Num r42 = f32(frame.sp + 0x18);
                    Num r43 = f32(frame.sp + 0x1C);
                    Num r44 = f32(frame.sp + 0x20);
                    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + r42 * -3.0f;
                    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + r43 * -3.0f;
                    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + r44 * -3.0f;
                    f32(frame.sp + 0x30) = r42 * 2.2222223f;
                    f32(frame.sp + 0x34) = r43 * 2.2222223f;
                    f32(frame.sp + 0x38) = r44 * 2.2222223f;
                }
                call_at(i32(i32(car + 0x98) + 0x50), 0x172B8C, car, frame.sp);
                call(f_0018AA88, 0x172B94);
                v69 = i32(0x3CDA80);
            }
            ++i;
            v23 += 0xC;
            v14 = i < v69;
            v24 += 0xC;
            if (v14 == 0) break;
        }
    }
    return ret(v14);
}
DECOMP_PORT(00172A70, 0)

static void decomp_00172BE0(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0029C778, 0x172BFC, 0x3F8778 /* "interlude.art" */);
    i32(0x3CDA1C) = v7;
    if (v7 == 0) call(f_00331E48, 0x172C18, 0x3F8788 /* "RTT: Couldn't load msg box art %s" */, 0x3F8778 /* "interlude.art" */);
    int32_t v20 = call(f_00298900, 0x172C28, 0x3F87B0 /* "impactol.gtx" */);
    i32(0x3CDA20) = v20;
    if (v20 != 0) return ret(v20);
    return tail(frame, f_00331E48, 0x3F87C0 /* "RTT: Couldn't load msg font %s" */, 0x3F87B0 /* "impactol.gtx" */);
}
DECOMP_PORT(00172BE0, kDiffNoResult)

static void decomp_00172C60(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(0x3CDA20) == 0) return tail(frame, f_00331E48, 0x3F87E0 /* "RTT: Didn't load msg font!!!!!" */, b);
    Num r47 = call_f(f_0029DC50, 0x172D08, i32(0x3CDA1C), 5);
    Num r57 = call_f(f_0029DD80, 0x172D28, i32(0x3CDA1C), 5);
    Num r63 = call_f(f_0029DD80, 0x172D38, i32(0x3CDA1C), 4);
    Num r70 = -(r57 + r63) * 0.5f;
    int32_t v73 = call(f_0029B2C8, 0x172D60, i32(0x3CDA20));
    call(f_0011C730, 0x172D90, i32(0x3CDA1C), 5, r70, Num(-67.0f), r57, r47);
    int32_t v95 = call(f_0011C730, 0x172DAC, i32(0x3CDA1C), 4, Num(r70 + r57 - 1.0f), Num(-67.0f), r63, r47);
    int32_t v98 = i32(0x3CDA20);
    if (self != 0) v95 = call(f_0029B0E8, 0x172DE4, self, v98, -1, 0xC, Num(0.0f), Num(-73.0f), Num(1.0f), Num(0.0f), Num(0.9f));
    int32_t v112 = i32(0x3CDA20);
    if (b != 0) v95 = call(f_0029B0E8, 0x172E1C, b, v112, -1, 0xC, Num(0.0f), Num(-73.0f - to_float(v73) - 1.0f), Num(1.0f), Num(0.0f), Num(0.9f));
    return ret(v95);
}
DECOMP_PORT(00172C60, 0)

static void decomp_00172E58(void) {
    Frame frame(0x50);
    f32(0x3CDA28) = f32(kRaceClock);
    i32(0x3CDA24) = 4;
    i32(0x3CDA80) = 0;
    i32(0x3CDA40) = 0;
    i32(0x3CDA2C) = 0;
    i32(0x3CDA7C) = 0;
    i32(0x3CDA78) = 0;
    Num r21 = call_f(f_001385B0, 0x172EC0, kKeep, kKeep, 0x3D0000, 0x3D0000);
    Num r28 = call_f(f_00138D58, 0x172ED4, 0x3F8800 /* "rtt_finish_lon" */, Num(r21 - 200.0f));
    f32(0x3CDA38) = r28;
    f32(0x3CDA3C) = call_f(f_00138D58, 0x172EF4, 0x3F8810 /* "rtt_reset_lon" */, Num(r28 - 50.0f));
    int32_t v38 = call(f_00178DB0, 0x172EFC);
    call(f_0013B7C0, 0x172F0C, frame.sp, v38, Num(f32(0x3CDA3C)));
    int32_t v49 = i32(frame.sp + 8);
    u64(0x3CDA10) = u64(frame.sp);
    i32(0x3CDA18) = v49;
    int32_t v50 = call(f_00176768, 0x172F30);
    int32_t v54 = call(f_00125388, 0x172F38, i32(v50 + 0x40));
    int32_t v58 = call(f_00125558, 0x172F40, i32(v54 + 4));
    int32_t v61 = i32(v58 + 0x80);
    int32_t v68 = call_at(i32(i32(v61) + 0x20), 0x172F5C, v61, 0x3F8820 /* "rtt_points" */, 0xA);
    i32(0x3CDA30) = v68;
    return ret(v68);
}
DECOMP_PORT(00172E58, kDiffNoResult)

static void decomp_00172F80(void) {
    Frame frame(0x80);
    int32_t v45;
    int32_t v5 = 0;
    int32_t v15 = (call(f_001767A8, 0x172FAC) >> 0xA) & 1;
    int32_t v20 = call(f_0013D460, 0x172FB8) >= 2;
    if (call(f_002E2D28, 0x172FC4) == 0 && v20 == 0) v5 = v15;
    i32(0x3CDA2C) = 0;
    i32(0x3CDA40) = 0;
    int32_t v30 = v5 != 0 ? 0 : -1;
    i32(0x3CDA7C) = 0;
    i32(0x3CDA78) = 0;
    i32(0x3CDA80) = 0;
    if (v15 == 0) {
        v45 = 0x3D0000;
        f32(0x3CDA28) = f32(kRaceClock);
        i32(0x3CDA24) = 6;
    } else {
        if (v30 != -1) {
            i32(0x3CDA80) = 1;
            f32(0x3CDA4C) = -1.0f;
            i32(0x3CDA78) = 0x3CDA48;
            i32(0x3CDA50) = v30;
            i32(0x3CDA48) = 0;
        }
        int32_t i = 0;
        for (;;) {
            if (i >= call(f_00213260, 0x17308C)) {
                Num r44 = f32(kRaceClock);
                if (v20 == 0) {
                    v45 = -1;
                    if (v30 != -1) {
                        i32(0x3CDA24) = 0;
                        f32(0x3CDA28) = r44;
                        break;
                    }
                    r44 = f32(kRaceClock);
                    v45 = 4;
                } else {
                    v45 = 2;
                }
                i32(0x3CDA24) = v45;
                f32(0x3CDA28) = r44;
                break;
            }
            int32_t v47 = call(f_00213238, 0x173048, i);
            if (i32(v47) != 0) {
                int32_t v53 = i32(0x3CDA80);
                i32(0x3CDA80) = v53 + 1;
                int32_t v60 = v53 * 0xC + 0x3CDA48;
                f32(v60 + 4) = -1.0f;
                i32(v60 + 8) = i;
                i32(v60) = 0;
            }
            ++i;
        }
    }
    return ret(v45);
}
DECOMP_PORT(00172F80, kDiffNoResult)
