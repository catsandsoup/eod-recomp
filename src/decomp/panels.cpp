// Doors, hoods and lids: hinges, tearing off and lying about.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E870(void), f_0017AF80(void), f_0017AFF8(void), f_0017B020(void);
void f_0017B050(void), f_0017B470(void), f_0017B530(void), f_0017B708(void), f_0017B818(void), f_0017CA38(void), f_0017D770(void);
void f_001A05C0(void), f_001DF7A8(void), f_001E2A70(void), f_001E2B90(void), f_001E3168(void), f_001E35F0(void), f_001E3E88(void);
void f_001E3F08(void), f_001E6AC0(void), f_001E6D58(void), f_00207CC8(void), f_00212500(void), f_00212778(void), f_00331E48(void);
void f_0039BB28(void), f_0039BD68(void), f_003A3CC8(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001E0558(void) {
    Frame frame(0x170);
    return ret(call(f_001DF7A8, 0x1E0568));
}
DECOMP_PORT(001E0558, 0)

static void decomp_001E0578(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1E058C, 0x494D10);
    i32(0x494D08) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(001E0578, 0)

static void decomp_001E05A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    int32_t v3 = i32(0x494D40);
    int32_t v8 = i32(b);
    q128(frame.sp + 0x20) = q128(i32(self) * 0x10 + v3);
    Num r14 = f32(frame.sp + 0x20);
    f32(frame.sp + 4) = f32(frame.sp + 0x24);
    f32(frame.sp + 8) = f32(frame.sp + 0x28);
    f32(frame.sp) = r14;
    q128(frame.sp + 0x20) = q128(v8 * 0x10 + v3);
    Num r18 = f32(frame.sp + 0x20);
    Num r20 = r14 - r18;
    Num r21 = f32(frame.sp + 0x28);
    f32(frame.sp + 0x14) = f32(frame.sp + 0x24);
    f32(frame.sp + 0x18) = r21;
    f32(frame.sp + 0x10) = r18;
    if (!(0.0f < r20)) {
        v23 = 0;
        if (r20 < 0.0f) v23 = -1;
    } else {
        v23 = 1;
    }
    return ret_f(r21, v23);
}
DECOMP_PORT(001E05A8, kDiffFloatRet)

static void decomp_001E0648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self * 4 + i32(0x494D3C)) = b;
    return ret(0x490000);
}
DECOMP_PORT(001E0648, 0)

static void decomp_001E0660(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001E0660, 0)

static void decomp_001E0668(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(self) = i32(0x494D30);
    i32(b) = i32(0x494D34);
    i32(c) = i32(0x494D38);
    int32_t v11 = i32(0x494D18);
    i32(d) = v11;
    i32(e) = i32(0x494D28);
    return ret(v11);
}
DECOMP_PORT(001E0668, kDiffNoResult)

static void decomp_001E06A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(0x494D38) + self * 0x180;
    i32(b) = v7;
    return ret(v7);
}
DECOMP_PORT(001E06A8, kDiffNoResult)

static void decomp_001E06C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(0x494D34) + self * 0x1F0;
    i32(b) = v7;
    return ret(v7);
}
DECOMP_PORT(001E06C8, 0)

static void decomp_001E06E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    R128 v13 = q128(b * 0x10 + (i32(0x494D34) + self * 0x1F0) + 0x40);
    q128(frame.sp) = v13;
    Num r15 = f32(frame.sp + 4);
    Num r16 = f32(frame.sp + 8);
    f32(c) = f32(frame.sp);
    f32(c + 8) = r16;
    f32(c + 4) = r15;
    return ret(v13);
}
DECOMP_PORT(001E06E8, kDiffNoResult)

static void decomp_001E0730(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    R128 v20 = low_halves(i32(b + 0x2C), low_words(bits_of(f32(b + 0x28) + 0.2f), i32(b + 0x24)));
    q128(i32(0x494D30) + self * 0xB0) = v20;
    return ret(v20);
}
DECOMP_PORT(001E0730, kDiffNoResult)

static void decomp_001E0788(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x494D30);
    if (v5 != 0) call(f_0012DC38, 0x1E07AC, v5);
    int32_t v10 = i32(0x494D34);
    if (v10 != 0) call(f_0012DC38, 0x1E07C4, v10);
    int32_t v15 = i32(0x494D38);
    if (v15 != 0) call(f_0012DC38, 0x1E07DC, v15);
    int32_t v20 = i32(0x494D18);
    if (v20 != 0) call(f_0012DC38, 0x1E07F4, v20);
    int32_t v25 = i32(0x494D3C);
    if (v25 == 0) {
        i32(0x494D30) = 0;
    } else {
        call(f_0012DC38, 0x1E080C, v25);
        i32(0x494D30) = 0;
    }
    i32(0x494D28) = 0;
    i32(0x494D2C) = 0;
    return ret(0x490000);
}
DECOMP_PORT(001E0788, kDiffNoResult)

static void decomp_001E08A0(void) {
    const int32_t self = arg(0);
    int32_t v1 = 2;
    for (;;) {
        --v1;
        if (v1 == -1) {
            int32_t v5 = 2;
            for (;;) {
                --v5;
                if (v5 == -1) {
                    int32_t v9 = 2;
                    for (;;) {
                        --v9;
                        if (v9 == -1) {
                            int32_t v13 = 2;
                            for (;;) {
                                --v13;
                                if (v13 == -1) {
                                    int32_t v17 = 2;
                                    for (;;) {
                                        --v17;
                                        if (v17 == -1) return ret(self);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(001E08A0, kDiffNoResult)

static void decomp_001E0950(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(001E0950, kDiffNoResult)

static void decomp_001E0958(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    Num r38;
    Num r167;
    Num r107;
    Num r108;
    Num r110;
    int32_t v21 = i32(self + 8);
    u64(frame.sp) = u64(self);
    i32(frame.sp + 8) = v21;
    int32_t v23 = i32(self + 8);
    u64(frame.sp + 0x10) = u64(self);
    i32(frame.sp + 0x18) = v23;
    if (c == 0) {
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
    } else {
        call(f_0017D770, 0x1E09DC, c, frame.sp + 0x30, self);
    }
    if (d == 0) {
        i32(frame.sp + 0x40) = 0;
        i32(frame.sp + 0x44) = 0;
        i32(frame.sp + 0x48) = 0;
        r38 = f32(frame.sp + 0x40);
    } else {
        call(f_0017D770, 0x1E0A04, d, frame.sp + 0x40, self);
        r38 = f32(frame.sp + 0x40);
    }
    Num r41 = f32(frame.sp + 0x30) - r38;
    Num r45 = f32(frame.sp + 0x38) - f32(frame.sp + 0x48);
    Num r46 = f32(b);
    Num r47 = f32(b + 4);
    Num r48 = f32(frame.sp + 0x34) - f32(frame.sp + 0x44);
    Num r49 = f32(b + 8);
    Num r53 = r41 * r46 + r48 * r47 + r45 * r49;
    f32(frame.sp + 0x58) = r45;
    f32(frame.sp + 0x50) = r41;
    Num r57 = 52559.055f;
    f32(frame.sp + 0x54) = r48;
    if (0.0f < r53) r57 = 42047.246f;
    Num r60 = x0 * r57;
    if (22250.0f < r60) r60 = 22250.0f;
    Num r68 = f32(c + 0x88);
    Num r70 = f32(self);
    Num r71 = r60 * 0.5f;
    f32(frame.sp + 0x60) = 0.0f;
    Num r73 = r70 - r68;
    f32(frame.sp + 0x64) = 0.0f;
    f32(frame.sp + 0x68) = 0.0f;
    Num r76 = f32(self + 4);
    f32(frame.sp + 0x70) = r73;
    f32(frame.sp + 0x28) = r49 * r71;
    f32(frame.sp + 0x20) = r46 * r71;
    f32(frame.sp + 0x24) = r47 * r71;
    Num r80 = f32(d + 0x88);
    Num r81 = r76 - f32(c + 0x8C);
    Num r82 = f32(self + 8);
    f32(frame.sp + 0x74) = r81;
    Num r84 = f32(c + 0x90);
    f32(frame.sp + 0x80) = r70 - r80;
    Num r85 = r82 - r84;
    f32(frame.sp + 0x78) = r85;
    f32(frame.sp + 0x84) = r76 - f32(d + 0x8C);
    f32(frame.sp + 0x88) = r82 - f32(d + 0x90);
    if (r53 < 0.0f) {
        Num r91 = f32(frame.sp + 0xA0);
        if (frame.sp + 0xA0 != b) {
            f32(frame.sp + 0xA4) = r85 * r46 - r73 * r49;
            f32(frame.sp + 0xA0) = r81 * r49 - r85 * r47;
            f32(frame.sp + 0xA8) = r73 * r47 - r81 * r46;
        } else {
            f32(frame.sp + 0xA0) = r81 * r49 - r85 * r47;
            f32(frame.sp + 0xA8) = r73 * r47 - r81 * r91;
            f32(frame.sp + 0xA4) = r85 * r91 - r73 * r49;
        }
        Num r105 = f32(frame.sp + 0x84);
        if (frame.sp + 0xB0 != b) {
            r108 = f32(frame.sp + 0x88);
            r107 = f32(frame.sp + 0x80);
            r110 = r107 * r47 - r105 * r46;
            f32(frame.sp + 0xB0) = r105 * r49 - r108 * r47;
            f32(frame.sp + 0xB4) = r108 * r46 - r107 * r49;
        } else {
            Num r106 = f32(frame.sp + 0xB0);
            r107 = f32(frame.sp + 0x80);
            r108 = f32(frame.sp + 0x88);
            r110 = r107 * r47 - r105 * r106;
            f32(frame.sp + 0xB0) = r105 * r49 - r108 * r47;
            f32(frame.sp + 0xB4) = r108 * r106 - r107 * r49;
        }
        f32(frame.sp + 0xB8) = r110;
        if (c == 0) {
            i32(frame.sp + 0xC0) = 0;
            i32(frame.sp + 0xC4) = 0;
            i32(frame.sp + 0xC8) = 0;
        } else {
            Num r124 = f32(frame.sp + 0xA0);
            Num r125 = f32(frame.sp + 0xA4);
            Num r126 = f32(frame.sp + 0xA8);
            Num r130 = f32(c + 0x138);
            Num r131 = f32(c + 0x144);
            Num r132 = f32(c + 0x150);
            Num r133 = f32(c + 0x154);
            Num r137 = f32(c + 0x13C);
            Num r138 = f32(c + 0x148);
            f32(frame.sp + 0xC0) = r124 * f32(c + 0x134) + r125 * f32(c + 0x140) + r126 * f32(c + 0x14C);
            f32(frame.sp + 0xC4) = r124 * r130 + r125 * r131 + r126 * r132;
            f32(frame.sp + 0xC8) = r124 * r137 + r125 * r138 + r126 * r133;
        }
        i32(frame.sp + 0xD0) = 0;
        Num r142 = f32(frame.sp + 0xC4);
        Num r143 = f32(frame.sp + 0x78);
        Num r144 = f32(frame.sp + 0xC8);
        Num r145 = f32(frame.sp + 0x74);
        Num r147 = r142 * r143 - r144 * r145;
        Num r148 = f32(frame.sp + 0xD0);
        Num r149 = f32(frame.sp + 0xC0);
        Num r151 = r148 * r105 - r148 * r107;
        Num r152 = f32(frame.sp + 0x70);
        Num r154 = r148 * r107 - r148 * r108;
        Num r156 = r149 * r145 - r142 * r152;
        Num r158 = r144 * r152 - r149 * r143;
        Num r160 = r148 * r108 - r148 * r105;
        f32(frame.sp + 0xE0) = r147;
        f32(frame.sp + 0xE4) = r158;
        f32(frame.sp + 0x94) = r158 + r154;
        f32(frame.sp + 0x90) = r147 + r160;
        f32(frame.sp + 0x98) = r156 + r151;
        f32(frame.sp + 0xE8) = r156;
        i32(frame.sp + 0xD4) = 0;
        i32(frame.sp + 0xD8) = 0;
        f32(frame.sp + 0xF0) = r160;
        f32(frame.sp + 0xF4) = r154;
        f32(frame.sp + 0xF8) = r151;
        if (c == 0) {
            r167 = r148;
        } else {
            r167 = 1.0f / f32(c + 0xC0);
        }
        Num r182 = -(f32(frame.sp + 0x50) * r46 + f32(frame.sp + 0x54) * r47 + f32(frame.sp + 0x58) * r49) / (r167 + (r46 * f32(frame.sp + 0x90) + r47 * f32(frame.sp + 0x94) + r49 * f32(frame.sp + 0x98)));
        f32(frame.sp + 0x108) = r49 * r182;
        f32(frame.sp + 0x100) = r46 * r182;
        f32(frame.sp + 0x104) = r47 * r182;
        if (c != 0) call(f_0017B818, 0x1E0D90, c, frame.sp + 0x100, frame.sp, Num(1.0f));
    }
    return ret(call(f_0017B708, 0x1E0DA0, c, frame.sp + 0x20, frame.sp));
}
DECOMP_PORT(001E0958, 0)

// DetachedPanelPoolInit
static void decomp_001E0DC8(void) {
    Frame frame(0x290);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    Num r512;
    Num r513;
    Num r514;
    Num r515;
    Num r516;
    Num r517;
    Num r518;
    Num r522;
    Num r523;
    Num r524;
    Num r528;
    Num r529;
    Num r533;
    Num r534;
    Num r535;
    Num r536;
    Num r540;
    Num r544;
    int32_t v50;
    Num r564;
    int32_t i;
    Num r566;
    int32_t v56;
    Num r567;
    int32_t v58;
    Num r569;
    int32_t v61;
    int32_t v70;
    Num r71;
    int32_t v72;
    int32_t v73;
    int32_t v75;
    int32_t v79;
    Num r80;
    int32_t v82;
    Num r83;
    int32_t v85;
    Num r86;
    int32_t v88;
    Num r89;
    int32_t v91;
    Num r92;
    int32_t v94;
    Num r95;
    int32_t v97;
    Num r98;
    Num r106;
    Num r107;
    int32_t v110;
    int32_t v112;
    int32_t v117;
    uint64_t v120;
    uint64_t v121;
    uint64_t v122;
    uint64_t v124;
    Num r132;
    Num r134;
    Num r136;
    Num r650;
    Num r651;
    Num r652;
    Num r653;
    Num r654;
    Num r655;
    Num r656;
    Num r660;
    Num r661;
    Num r662;
    Num r666;
    Num r667;
    Num r671;
    Num r672;
    Num r673;
    Num r674;
    Num r678;
    Num r682;
    Num r174;
    Num r176;
    int32_t v177;
    Num r178;
    int32_t v179;
    Num r180;
    Num r182;
    Num r184;
    Num r186;
    int32_t k;
    Num r188;
    Num r190;
    Num r702;
    int32_t v193;
    Num r705;
    int32_t v195;
    Num r706;
    Num r713;
    Num r714;
    Num r715;
    uint64_t v204;
    uint64_t v205;
    uint64_t v206;
    Num r719;
    Num r720;
    Num r721;
    int32_t v727;
    int32_t v216;
    int32_t v217;
    Num r218;
    Num r219;
    Num r220;
    Num r221;
    int32_t v730;
    int32_t v732;
    int32_t v733;
    int32_t v225;
    int32_t v229;
    int32_t j;
    int32_t v235;
    Num r237;
    Num r239;
    Num r241;
    int32_t v242;
    Num r260;
    int32_t v310;
    int32_t v312;
    int32_t v322;
    int32_t v327;
    int32_t v328;
    int32_t v330;
    Num r331;
    int32_t v336;
    Num r338;
    Num r341;
    Num r345;
    Num r346;
    Num r347;
    Num r349;
    Num r351;
    Num r354;
    Num r356;
    Num r357;
    Num r358;
    Num r359;
    Num r361;
    Num r363;
    Num r365;
    Num r367;
    Num r369;
    Num r373;
    Num r374;
    Num r375;
    Num r376;
    Num r378;
    Num r380;
    Num r382;
    Num r383;
    Num r384;
    Num r385;
    if (abs(f32(d) - f32(e)) <= 1.1920929e-07f && abs(f32(d + 4) - f32(e + 4)) <= 1.1920929e-07f && abs(f32(d + 8) - f32(e + 8)) <= 1.1920929e-07f) {
        v50 = 0;
    } else {
        i = 0;
        v56 = 0;
        if (i32(0x494DA0) > 0) {
            v58 = i32(0x494D60);
            for (;;) {
                v61 = i32(0x494DA0);
                if (i32(v58 + 0x1DC) == 0) {
                    v56 = v58;
                    break;
                }
                ++i;
                if (i >= v61) break;
                v58 = i32(i * 4 + 0x494D60);
            }
            if (v56 != 0) goto L1E1018;
        }
        v70 = i32(0x494DA0);
        v56 = i32(0x494D60);
        r71 = f32(v56 + 0x204);
        if (v70 > 0) {
            v72 = v70;
            v73 = 0x494D60;
            v75 = (0 - v72) & 3;
            if (v75 == 0) {
                v85 = i32(v73);
L1E0F8C:
                for (;;) {
                    r86 = f32(v85 + 0x204);
                    if (!(r86 <= r71)) {
                        v88 = i32(v73 + 4);
                    } else {
                        r71 = r86;
                        v56 = v85;
                        v88 = i32(v73 + 4);
                    }
                    r89 = f32(v88 + 0x204);
                    if (!(r89 <= r71)) {
                        v91 = i32(v73 + 8);
                    } else {
                        r71 = r89;
                        v56 = v88;
                        v91 = i32(v73 + 8);
                    }
                    r92 = f32(v91 + 0x204);
                    if (!(r92 <= r71)) {
                        v94 = i32(v73 + 0xC);
                    } else {
                        r71 = r92;
                        v56 = v91;
                        v94 = i32(v73 + 0xC);
                    }
                    r95 = f32(v94 + 0x204);
                    v72 -= 4;
                    if (r95 <= r71) {
                        r71 = r95;
                        v56 = v94;
                    }
                    v73 += 0x10;
                    if (v72 != 0) break;
                    goto L1E1010;
                }
            } else {
                if (v75 < 3) {
                    if (v75 >= 2) {
                        v79 = i32(v73);
                    } else {
                        v73 += 4;
                        --v72;
                        v79 = i32(v73);
                    }
                    r80 = f32(v79 + 0x204);
                    v73 += 4;
                    if (r80 <= r71) {
                        r71 = r80;
                        v56 = v79;
                    }
                    --v72;
                }
                v82 = i32(v73);
                r83 = f32(v82 + 0x204);
                --v72;
                if (r83 <= r71) {
                    r71 = r83;
                    v56 = v82;
                }
                v73 += 4;
                if (v72 == 0) goto L1E1010;
            }
            v85 = i32(v73);
            goto L1E0F8C;
        }
L1E1010:
        if (v56 == 0) {
            v50 = 0;
            return ret(v50);
        }
L1E1018:
        v97 = i32(self + 0x3D0);
        r98 = f32(kRaceClock);
        i32(v56 + 0x1DC) = self;
        f32(v56 + 0x204) = r98;
        i32(v56 + 0x1E0) = v97;
        i32(v56 + 0x1E4) = b;
        call(f_0017AFF8, 0x1E103C, v56, c);
        r106 = f32(c + 4);
        r107 = f32(c + 8);
        v110 = i32(v56 + 0x20);
        f32(frame.sp) = -f32(c);
        f32(frame.sp + 4) = -r106;
        f32(frame.sp + 8) = -r107;
        if (v110 > 0) {
            v112 = i32(v56 + 0x10);
            if (v112 != 0 && i32(v112 + 0x10) == 0x53504852) {
                v117 = i32(frame.sp + 8);
                u64(v112 + 0x24) = u64(frame.sp);
                i32(v112 + 0x2C) = v117;
            }
        }
        v120 = u64(self + 0x3C);
        v121 = u64(self + 0x44);
        v122 = u64(self + 0x4C);
        u64(frame.sp + 0x10) = u64(self + 0x34);
        u64(frame.sp + 0x18) = v120;
        u64(frame.sp + 0x20) = v121;
        u64(frame.sp + 0x28) = v122;
        v124 = u64(self + 0x5C);
        u64(frame.sp + 0x30) = u64(self + 0x54);
        u64(frame.sp + 0x38) = v124;
        r132 = f32(frame.sp + 4);
        r134 = f32(frame.sp + 8);
        r136 = f32(frame.sp);
        i32(frame.sp + 0x1E0) = self + 0x104;
        f32(frame.sp + 0x40) = r136 * f32(frame.sp + 0x10) + r132 * f32(frame.sp + 0x1C) + r134 * f32(frame.sp + 0x28);
        i32(frame.sp + 0x1E4) = self + 0x110;
        f32(frame.sp + 0x44) = r136 * f32(frame.sp + 0x14) + r132 * f32(frame.sp + 0x20) + r134 * f32(frame.sp + 0x2C);
        f32(frame.sp + 0x48) = f32(frame.sp) * f32(frame.sp + 0x18) + f32(frame.sp + 4) * f32(frame.sp + 0x24) + f32(frame.sp + 8) * f32(frame.sp + 0x30);
        f32(frame.sp + 0x34) = f32(frame.sp + 0x34) + f32(frame.sp + 0x40);
        f32(frame.sp + 0x38) = f32(frame.sp + 0x38) + f32(frame.sp + 0x44);
        f32(frame.sp + 0x3C) = f32(frame.sp + 0x3C) + f32(frame.sp + 0x48);
        call(f_0017AF80, 0x1E11C4, v56, frame.sp + 0x10);
        i32(v56 + 0x104) = 0;
        i32(v56 + 0x10C) = 0;
        i32(v56 + 0x108) = 0;
        i32(v56 + 0x110) = 0;
        i32(v56 + 0x118) = 0;
        i32(v56 + 0x114) = 0;
        call(f_00212778, 0x1E11EC, v56 + 0x94);
        r174 = f32(d + 8);
        r176 = f32(d);
        v177 = v56 + 0x21C;
        r178 = f32(d + 4);
        v179 = v56 + 0x240;
        r180 = f32(e + 8);
        r182 = f32(c + 8);
        r184 = f32(e);
        r186 = f32(e + 4);
        r188 = f32(c);
        r190 = f32(c + 4);
        v193 = 0x400E78;
        v195 = frame.sp + 0xA0;
        for (;;) {
            v204 = u64(v193 + 8);
            v205 = u64(v193 + 0x10);
            v206 = u64(v193 + 0x18);
            u64(v195) = u64(v193);
            u64(v195 + 8) = v204;
            u64(v195 + 0x10) = v205;
            u64(v195 + 0x18) = v206;
            v193 += 0x20;
            v195 += 0x20;
            if (v193 == 0x400ED8 /* "panel" */) {
                f32(frame.sp + 0x100) = r184 + r188;
                f32(frame.sp + 0x104) = r186 + r190;
                f32(frame.sp + 0x40) = r176 + r188;
                f32(frame.sp + 0x44) = r178 + r190;
                v216 = 1;
                f32(frame.sp + 0x48) = r174 + r182;
                v217 = 4;
                f32(frame.sp + 0x108) = r180 + r182;
                f32(v56 + 0x21C) = 1.0f;
                f32(v177 + 0x20) = 1.0f;
                i32(v177 + 4) = 0;
                i32(v177 + 8) = 0;
                i32(v177 + 0xC) = 0;
                f32(v177 + 0x10) = 1.0f;
                i32(v177 + 0x14) = 0;
                i32(v177 + 0x18) = 0;
                i32(v177 + 0x1C) = 0;
                i32(v56 + 0x240) = 0;
                i32(v179 + 4) = 0;
                i32(v179 + 8) = 0;
                i32(v56 + 0x210) = 1;
                r218 = f32(frame.sp + 0x104);
                r219 = f32(frame.sp + 0x44);
                r220 = f32(frame.sp + 0x100);
                r221 = f32(frame.sp + 0x40);
                i32(v56 + 0x218) = 2;
                i32(v56 + 0x208) = 0;
                i32(v56 + 0x20C) = 0;
                i32(v56 + 0x214) = 0;
                if (r220 - r221 < r218 - r219) {
                    v217 = 1;
                    v216 = 4;
                }
                v225 = frame.sp + 0x60;
                v229 = frame.sp + 0x5C;
                j = 0;
                v235 = frame.sp + 0x50;
                for (;;) {
                    r237 = f32(frame.sp + 0x40);
                    if ((j & v216) == 0) r237 = f32(frame.sp + 0x100);
                    r239 = f32(frame.sp + 0x44);
                    if ((j & v217) == 0) r239 = f32(frame.sp + 0x104);
                    r241 = f32(frame.sp + 0x48);
                    if ((j & 2) == 0) r241 = f32(frame.sp + 0x108);
                    f32(frame.sp + 0x110) = r237;
                    v242 = v235;
                    f32(frame.sp + 0x114) = r239;
                    f32(frame.sp + 0x118) = r241;
                    if (v235 != frame.sp + 0x110) {
                        f32(v235) = r237 * f32(frame.sp + 0x10) + r239 * f32(frame.sp + 0x1C) + r241 * f32(frame.sp + 0x28);
                        f32(v235 + 4) = f32(frame.sp + 0x110) * f32(frame.sp + 0x14) + f32(frame.sp + 0x114) * f32(frame.sp + 0x20) + f32(frame.sp + 0x118) * f32(frame.sp + 0x2C);
                        f32(v235 + 8) = f32(frame.sp + 0x110) * f32(frame.sp + 0x18) + f32(frame.sp + 0x114) * f32(frame.sp + 0x24) + f32(frame.sp + 0x118) * f32(frame.sp + 0x30);
                    } else {
                        f32(frame.sp + 0x110) = r237 * f32(frame.sp + 0x10) + r239 * f32(frame.sp + 0x1C) + r241 * f32(frame.sp + 0x28);
                        r260 = r237 * f32(frame.sp + 0x18) + r239 * f32(frame.sp + 0x24) + r241 * f32(frame.sp + 0x30);
                        f32(v235 + 4) = r237 * f32(frame.sp + 0x14) + r239 * f32(frame.sp + 0x20) + r241 * f32(frame.sp + 0x2C);
                        f32(v235 + 8) = r260;
                    }
                    ++j;
                    v235 += 0x14;
                    f32(v242) = f32(v242) + f32(frame.sp + 0x34);
                    f32(v242 + 4) = f32(v242 + 4) + f32(frame.sp + 0x38);
                    f32(v242 + 8) = f32(v242 + 8) + f32(frame.sp + 0x3C);
                    f32(v229) = 4.545f;
                    f32(v225) = 0.127f;
                    v229 += 0x14;
                    v225 += 0x14;
                    if (j >= 4) {
                        u64(frame.sp + 0x120) = u64(frame.sp + 0x50);
                        i32(frame.sp + 0x128) = i32(frame.sp + 0x58);
                        u64(frame.sp + 0x12C) = u64(frame.sp + 0x64);
                        i32(frame.sp + 0x134) = i32(frame.sp + 0x6C);
                        u64(frame.sp + 0x138) = u64(frame.sp + 0x78);
                        i32(frame.sp + 0x140) = i32(frame.sp + 0x80);
                        u64(frame.sp + 0x144) = u64(frame.sp + 0x8C);
                        i32(frame.sp + 0x14C) = i32(frame.sp + 0x94);
                        v310 = i32(v56 + 0x208) * 0xC + frame.sp + 0x120;
                        v312 = i32(v310 + 8);
                        u64(frame.sp + 0x1A4) = u64(v310);
                        i32(frame.sp + 0x1AC) = v312;
                        v322 = i32(v56 + 0x210) * 0xC + frame.sp + 0x120;
                        v327 = i32(v56 + 0x218) * 0xC + frame.sp + 0x120;
                        v328 = i32(v56 + 0x20C) * 0xC + frame.sp + 0x120;
                        v330 = i32(v56 + 0x214);
                        r331 = f32(v322) - f32(v328);
                        f32(frame.sp + 0x180) = r331;
                        v336 = v330 * 0xC + frame.sp + 0x120;
                        r338 = f32(v322 + 4) - f32(v328 + 4);
                        f32(frame.sp + 0x184) = r338;
                        r341 = f32(v322 + 8) - f32(v328 + 8);
                        r345 = rsqrt(1.0f, r331 * r331 + r338 * r338 + r341 * r341);
                        f32(frame.sp + 0x188) = r341;
                        r346 = r341 * r345;
                        r347 = r331 * r345;
                        r349 = r338 * r345;
                        r351 = f32(v327) - f32(v336);
                        f32(frame.sp + 0x18C) = r351;
                        r354 = f32(v327 + 4) - f32(v336 + 4);
                        r356 = r331 * r354 - r338 * r351;
                        f32(frame.sp + 0x190) = r354;
                        r357 = f32(v336 + 8);
                        r358 = f32(v327 + 8);
                        f32(frame.sp + 0x1B0) = r347;
                        r359 = r358 - r357;
                        f32(frame.sp + 0x1B4) = r349;
                        r361 = r341 * r351 - r331 * r359;
                        f32(frame.sp + 0x1B8) = r346;
                        r363 = r338 * r359 - r341 * r354;
                        f32(frame.sp + 0x180) = r347;
                        r365 = r363 * r338 - r361 * r331;
                        r367 = r356 * r331 - r363 * r341;
                        r369 = r361 * r341 - r356 * r338;
                        r373 = rsqrt(1.0f, r369 * r369 + r367 * r367 + r365 * r365);
                        r374 = r367 * r373;
                        r375 = r365 * r373;
                        r376 = r369 * r373;
                        r378 = r349 * r375 - r346 * r374;
                        r380 = r346 * r376 - r347 * r375;
                        r382 = r347 * r374 - r349 * r376;
                        f32(frame.sp + 0x1C4) = r374;
                        f32(frame.sp + 0x1C0) = r376;
                        f32(frame.sp + 0x1C8) = r375;
                        f32(frame.sp + 0x1D0) = r378;
                        f32(frame.sp + 0x1D4) = r380;
                        f32(frame.sp + 0x1D8) = r382;
                        f32(frame.sp + 0x184) = r349;
                        f32(frame.sp + 0x188) = r346;
                        f32(frame.sp + 0x18C) = r376;
                        f32(frame.sp + 0x190) = r374;
                        f32(frame.sp + 0x194) = r375;
                        f32(frame.sp + 0x198) = r378;
                        f32(frame.sp + 0x19C) = r380;
                        f32(frame.sp + 0x1A0) = r382;
                        if (frame.sp + 0x174 != v179) {
                            f32(frame.sp + 0x174) = f32(v56 + 0x240) * r347 + f32(v179 + 4) * f32(frame.sp + 0x18C) + f32(v179 + 8) * f32(frame.sp + 0x198);
                            f32(frame.sp + 0x178) = f32(v56 + 0x240) * f32(frame.sp + 0x184) + f32(v179 + 4) * f32(frame.sp + 0x190) + f32(v179 + 8) * f32(frame.sp + 0x19C);
                            f32(frame.sp + 0x17C) = f32(v56 + 0x240) * f32(frame.sp + 0x188) + f32(v179 + 4) * f32(frame.sp + 0x194) + f32(v179 + 8) * f32(frame.sp + 0x1A0);
                        } else {
                            r383 = f32(v56 + 0x240);
                            r384 = f32(frame.sp + 0x178);
                            r385 = f32(frame.sp + 0x17C);
                            f32(frame.sp + 0x174) = r383 * r347 + r384 * r376 + r385 * r378;
                            f32(frame.sp + 0x178) = r383 * r349 + r384 * r374 + r385 * r380;
                            f32(frame.sp + 0x17C) = r383 * r346 + r384 * r375 + r385 * r382;
                        }
                        f32(frame.sp + 0x174) = f32(frame.sp + 0x174) + f32(frame.sp + 0x1A4);
                        f32(frame.sp + 0x178) = f32(frame.sp + 0x178) + f32(frame.sp + 0x1A8);
                        f32(frame.sp + 0x17C) = f32(frame.sp + 0x17C) + f32(frame.sp + 0x1AC);
                        if (frame.sp + 0x150 != v177 && frame.sp + 0x150 != frame.sp + 0x180) {
                            f32(frame.sp + 0x150) = f32(frame.sp + 0x180) * f32(v177) + f32(frame.sp + 0x18C) * f32(v177 + 4) + f32(frame.sp + 0x198) * f32(v177 + 8);
                            f32(frame.sp + 0x15C) = f32(frame.sp + 0x180) * f32(v177 + 0xC) + f32(frame.sp + 0x18C) * f32(v177 + 0x10) + f32(frame.sp + 0x198) * f32(v177 + 0x14);
                            f32(frame.sp + 0x168) = f32(frame.sp + 0x180) * f32(v177 + 0x18) + f32(frame.sp + 0x18C) * f32(v177 + 0x1C) + f32(frame.sp + 0x198) * f32(v177 + 0x20);
                            f32(frame.sp + 0x154) = f32(frame.sp + 0x184) * f32(v177) + f32(frame.sp + 0x190) * f32(v177 + 4) + f32(frame.sp + 0x19C) * f32(v177 + 8);
                            f32(frame.sp + 0x160) = f32(frame.sp + 0x184) * f32(v177 + 0xC) + f32(frame.sp + 0x190) * f32(v177 + 0x10) + f32(frame.sp + 0x19C) * f32(v177 + 0x14);
                            f32(frame.sp + 0x16C) = f32(frame.sp + 0x184) * f32(v177 + 0x18) + f32(frame.sp + 0x190) * f32(v177 + 0x1C) + f32(frame.sp + 0x19C) * f32(v177 + 0x20);
                            f32(frame.sp + 0x158) = f32(frame.sp + 0x188) * f32(v177) + f32(frame.sp + 0x194) * f32(v177 + 4) + f32(frame.sp + 0x1A0) * f32(v177 + 8);
                            f32(frame.sp + 0x164) = f32(frame.sp + 0x188) * f32(v177 + 0xC) + f32(frame.sp + 0x194) * f32(v177 + 0x10) + f32(frame.sp + 0x1A0) * f32(v177 + 0x14);
                            f32(frame.sp + 0x170) = f32(frame.sp + 0x188) * f32(v177 + 0x18) + f32(frame.sp + 0x194) * f32(v177 + 0x1C) + f32(frame.sp + 0x1A0) * f32(v177 + 0x20);
                        } else {
                            r512 = f32(frame.sp + 0x18C);
                            r513 = f32(frame.sp + 0x198);
                            r514 = f32(frame.sp + 0x180);
                            r515 = f32(v177);
                            r516 = f32(v177 + 4);
                            r517 = f32(v177 + 8);
                            r518 = f32(v177 + 0xC);
                            r522 = f32(v177 + 0x10);
                            r523 = f32(v177 + 0x14);
                            r524 = f32(v177 + 0x18);
                            r528 = f32(v177 + 0x1C);
                            r529 = f32(v177 + 0x20);
                            r533 = f32(frame.sp + 0x184);
                            r534 = f32(frame.sp + 0x190);
                            r535 = f32(frame.sp + 0x19C);
                            r536 = f32(frame.sp + 0x188);
                            r540 = f32(frame.sp + 0x194);
                            r544 = f32(frame.sp + 0x1A0);
                            f32(frame.sp + 0x150) = r514 * r515 + r512 * r516 + r513 * r517;
                            f32(frame.sp + 0x170) = r536 * r524 + r540 * r528 + r544 * r529;
                            f32(frame.sp + 0x15C) = r514 * r518 + r512 * r522 + r513 * r523;
                            f32(frame.sp + 0x168) = r514 * r524 + r512 * r528 + r513 * r529;
                            f32(frame.sp + 0x154) = r533 * r515 + r534 * r516 + r535 * r517;
                            f32(frame.sp + 0x160) = r533 * r518 + r534 * r522 + r535 * r523;
                            f32(frame.sp + 0x16C) = r533 * r524 + r534 * r528 + r535 * r529;
                            f32(frame.sp + 0x158) = r536 * r515 + r540 * r516 + r544 * r517;
                            f32(frame.sp + 0x164) = r536 * r518 + r540 * r522 + r544 * r523;
                        }
                        u64(frame.sp + 0x180) = u64(frame.sp + 0x150);
                        u64(frame.sp + 0x188) = u64(frame.sp + 0x158);
                        u64(frame.sp + 0x190) = u64(frame.sp + 0x160);
                        u64(frame.sp + 0x198) = u64(frame.sp + 0x168);
                        i32(frame.sp + 0x1A0) = i32(frame.sp + 0x170);
                        r564 = f32(frame.sp + 0x18C);
                        f32(frame.sp + 0x18C) = f32(frame.sp + 0x184);
                        r566 = f32(frame.sp + 0x198);
                        f32(frame.sp + 0x198) = f32(frame.sp + 0x188);
                        r567 = f32(frame.sp + 0x194);
                        f32(frame.sp + 0x184) = r564;
                        f32(frame.sp + 0x188) = r566;
                        f32(frame.sp + 0x194) = f32(frame.sp + 0x19C);
                        f32(frame.sp + 0x19C) = r567;
                        if (v177 != frame.sp + 0x10) {
                            r569 = f32(frame.sp + 0x10);
                            if (v177 != frame.sp + 0x180) {
                                f32(v56 + 0x21C) = f32(frame.sp + 0x180) * r569 + f32(frame.sp + 0x18C) * f32(frame.sp + 0x14) + f32(frame.sp + 0x198) * f32(frame.sp + 0x18);
                                f32(v177 + 0xC) = f32(frame.sp + 0x180) * f32(frame.sp + 0x1C) + f32(frame.sp + 0x18C) * f32(frame.sp + 0x20) + f32(frame.sp + 0x198) * f32(frame.sp + 0x24);
                                f32(v177 + 0x18) = f32(frame.sp + 0x180) * f32(frame.sp + 0x28) + f32(frame.sp + 0x18C) * f32(frame.sp + 0x2C) + f32(frame.sp + 0x198) * f32(frame.sp + 0x30);
                                f32(v177 + 4) = f32(frame.sp + 0x184) * f32(frame.sp + 0x10) + f32(frame.sp + 0x190) * f32(frame.sp + 0x14) + f32(frame.sp + 0x19C) * f32(frame.sp + 0x18);
                                f32(v177 + 0x10) = f32(frame.sp + 0x184) * f32(frame.sp + 0x1C) + f32(frame.sp + 0x190) * f32(frame.sp + 0x20) + f32(frame.sp + 0x19C) * f32(frame.sp + 0x24);
                                f32(v177 + 0x1C) = f32(frame.sp + 0x184) * f32(frame.sp + 0x28) + f32(frame.sp + 0x190) * f32(frame.sp + 0x2C) + f32(frame.sp + 0x19C) * f32(frame.sp + 0x30);
                                f32(v177 + 8) = f32(frame.sp + 0x188) * f32(frame.sp + 0x10) + f32(frame.sp + 0x194) * f32(frame.sp + 0x14) + f32(frame.sp + 0x1A0) * f32(frame.sp + 0x18);
                                f32(v177 + 0x14) = f32(frame.sp + 0x188) * f32(frame.sp + 0x1C) + f32(frame.sp + 0x194) * f32(frame.sp + 0x20) + f32(frame.sp + 0x1A0) * f32(frame.sp + 0x24);
                                f32(v177 + 0x20) = f32(frame.sp + 0x188) * f32(frame.sp + 0x28) + f32(frame.sp + 0x194) * f32(frame.sp + 0x2C) + f32(frame.sp + 0x1A0) * f32(frame.sp + 0x30);
                                goto L1E1D04;
                            }
                        }
                        r650 = f32(frame.sp + 0x18C);
                        r651 = f32(frame.sp + 0x198);
                        r652 = f32(frame.sp + 0x180);
                        r653 = f32(frame.sp + 0x10);
                        r654 = f32(frame.sp + 0x14);
                        r655 = f32(frame.sp + 0x18);
                        r656 = f32(frame.sp + 0x1C);
                        r660 = f32(frame.sp + 0x20);
                        r661 = f32(frame.sp + 0x24);
                        r662 = f32(frame.sp + 0x30);
                        r666 = f32(frame.sp + 0x28);
                        r667 = f32(frame.sp + 0x2C);
                        r671 = f32(frame.sp + 0x184);
                        r672 = f32(frame.sp + 0x190);
                        r673 = f32(frame.sp + 0x19C);
                        r674 = f32(frame.sp + 0x1A0);
                        r678 = f32(frame.sp + 0x188);
                        r682 = f32(frame.sp + 0x194);
                        f32(v56 + 0x21C) = r652 * r653 + r650 * r654 + r651 * r655;
                        f32(v177 + 0xC) = r652 * r656 + r650 * r660 + r651 * r661;
                        f32(v177 + 0x18) = r652 * r666 + r650 * r667 + r651 * r662;
                        f32(v177 + 4) = r671 * r653 + r672 * r654 + r673 * r655;
                        f32(v177 + 0x10) = r671 * r656 + r672 * r660 + r673 * r661;
                        f32(v177 + 0x1C) = r671 * r666 + r672 * r667 + r673 * r662;
                        f32(v177 + 8) = r678 * r653 + r682 * r654 + r674 * r655;
                        f32(v177 + 0x14) = r678 * r656 + r682 * r660 + r674 * r661;
                        f32(v177 + 0x20) = r678 * r666 + r682 * r667 + r674 * r662;
L1E1D04:
                        k = 0;
                        f32(v177 + 0x24) = f32(frame.sp + 0x34) - f32(frame.sp + 0x174);
                        r702 = f32(frame.sp + 0x38) - f32(frame.sp + 0x178);
                        f32(v177 + 0x28) = r702;
                        r705 = f32(frame.sp + 0x3C) - f32(frame.sp + 0x17C);
                        f32(v177 + 0x2C) = r705;
                        r706 = f32(v177 + 0x24);
                        r713 = f32(frame.sp + 0x15C);
                        r714 = f32(frame.sp + 0x164);
                        r715 = f32(frame.sp + 0x160);
                        r719 = f32(frame.sp + 0x168);
                        r720 = f32(frame.sp + 0x16C);
                        r721 = f32(frame.sp + 0x170);
                        f32(v177 + 0x24) = r706 * f32(frame.sp + 0x150) + r702 * f32(frame.sp + 0x154) + r705 * f32(frame.sp + 0x158);
                        f32(v177 + 0x2C) = r706 * r719 + r702 * r720 + r705 * r721;
                        f32(v177 + 0x28) = r706 * r713 + r702 * r715 + r705 * r714;
                        if (f > 0) {
                            for (;;) {
                                v727 = k * 4;
                                v730 = k * 0xC;
                                ++k;
                                v732 = v730 + frame.sp + 0x110;
                                v733 = i32(v727 + g);
                                i32(v732 + 8) = 0;
                                i32(v732) = v733;
                                i32(v732 + 4) = self + 0x64;
                                if (k >= f) break;
                            }
                        }
                        call(f_001E3168, 0x1E1DF0, i32(v56 + 0x200), 4, frame.sp + 0x50, 6, frame.sp + 0xA0, f, frame.sp + 0x110);
                        call(f_001E35F0, 0x1E1E04, i32(v56 + 0x200), i32(frame.sp + 0x1E0), self + 0x88, i32(frame.sp + 0x1E4));
                        v50 = 1;
                        return ret(v50);
                    }
                }
            }
        }
    }
    return ret(v50);
}
DECOMP_PORT_INSIDE(001E0DC8, kDiffNoResult)

static void decomp_001E1E40(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1E1E54, 0x494D58);
    Num r10 = f32(0x3F0FF4);
    f32(0x494D4C) = r10;
    i32(0x494D48) = (int32_t)0xFFFF0000u;
    f32(0x494D50) = r10;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(001E1E40, kDiffFloatRet)

static void decomp_001E1F18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0017B020, 0x1E1F34, self, b);
    uint64_t v13 = u64(self + 0x3C);
    uint64_t v14 = u64(self + 0x44);
    uint64_t v15 = u64(self + 0x4C);
    u64(v9) = u64(self + 0x34);
    u64(v9 + 8) = v13;
    u64(v9 + 0x10) = v14;
    u64(v9 + 0x18) = v15;
    uint64_t v17 = u64(self + 0x5C);
    u64(v9 + 0x20) = u64(self + 0x54);
    u64(v9 + 0x28) = v17;
    int32_t v21 = b + i32(self + 4);
    int32_t v22 = u16(self + 0x94);
    i32(v21 + 0x34) = i32(self + 0x1E0);
    i16(v9 + 0x30) = v22;
    int32_t v23 = i32(self + 0x1E4);
    i32(v21 + 0x38) = v23;
    return ret(v23);
}
DECOMP_PORT(001E1F18, 0)

static void decomp_001E1FC8(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    Num r99;
    int32_t v10 = i32(self + 0x1DC);
    if (v10 != 0) {
        v10 = i32(self + 0x200);
        if (v10 != 0) {
            call(f_0017CA38, 0x1E200C, self, frame.sp, frame.sp + 0x10);
            i32(frame.sp + 0x154) = 8;
            int32_t v25 = i32(self + 0x90);
            u64(frame.sp + 0x80) = u64(self + 0x88);
            i32(frame.sp + 0x88) = v25;
            v10 = call(f_00212500, 0x1E2048, self + 0x94, frame.sp + 0x80, frame.sp + 0x90, frame.sp + 0x150);
            Num r29 = f32(frame.sp + 0x90);
            if (v10 != 0) {
                Num r35 = f32(frame.sp + 0x98);
                Num r43 = f32(frame.sp + 0x94);
                Num r54 = r35 * 0.100000024f;
                Num r58 = r29 * 0.100000024f + f32(self + 0x258) * 0.9f;
                f32(frame.sp + 0x98) = r54;
                Num r61 = r43 * 0.100000024f;
                f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + r43 * 0.127f;
                f32(frame.sp + 0x90) = r58;
                f32(frame.sp + 0x88) = f32(frame.sp + 0x88) + r35 * 0.127f;
                f32(frame.sp + 0x94) = r61;
                f32(frame.sp + 0x80) = f32(frame.sp + 0x80) + r29 * 0.127f;
                Num r68 = r61 + f32(self + 0x25C) * 0.9f;
                f32(frame.sp + 0x94) = r68;
                Num r71 = r54 + f32(self + 0x260) * 0.9f;
                Num r75 = rsqrt(1.0f, r58 * r58 + r68 * r68 + r71 * r71);
                f32(frame.sp + 0x98) = r71 * r75;
                f32(frame.sp + 0x90) = r58 * r75;
                f32(frame.sp + 0x94) = r68 * r75;
                int32_t v80 = i32(frame.sp + 0x88);
                u64(self + 0x24C) = u64(frame.sp + 0x80);
                i32(self + 0x254) = v80;
                int32_t v82 = i32(frame.sp + 0x98);
                u64(self + 0x258) = u64(frame.sp + 0x90);
                i32(self + 0x260) = v82;
                call(f_001E6AC0, 0x1E2174, i32(self + 0x200), frame.sp + 0x20, frame.sp + 0x154, frame.sp + 0x80, frame.sp + 0x90, frame.sp);
                int32_t i = 0;
                if (i32(frame.sp + 0x154) <= 0) {
                    v89 = i32(self + 0x208);
                    v90 = frame.sp + 0xF0;
                    v91 = i32(self + 0x210);
                    v92 = self + 0x21C;
                    v93 = i32(self + 0x20C);
                    v94 = frame.sp + 0xE4;
                    v95 = i32(self + 0x218);
                    v96 = self + 0x240;
                    v97 = i32(self + 0x214);
                    v98 = frame.sp + 0xC0;
                    r99 = f32(self + 0x240);
                } else {
                    v89 = i32(self + 0x208);
                    v90 = frame.sp + 0xF0;
                    v91 = i32(self + 0x210);
                    v92 = self + 0x21C;
                    v93 = i32(self + 0x20C);
                    v94 = frame.sp + 0xE4;
                    v95 = i32(self + 0x218);
                    v96 = self + 0x240;
                    v97 = i32(self + 0x214);
                    v98 = frame.sp + 0xC0;
                    r99 = f32(self + 0x240);
                    for (;;) {
                        int32_t v106 = i * 0xC;
                        ++i;
                        int32_t v107 = v106 + frame.sp;
                        int32_t v109 = i32(v107 + 0x28);
                        u64(frame.sp + 0xA0) = u64(v107 + 0x20);
                        i32(frame.sp + 0xA8) = v109;
                        u64(frame.sp + 0xB0) = u64(frame.sp + 0xA0);
                        i32(frame.sp + 0xB8) = i32(frame.sp + 0xA8);
                        f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + 0.2f;
                        if (i >= i32(frame.sp + 0x154)) break;
                    }
                }
                int32_t v125 = v90;
                int32_t v129 = v89 * 0xC + frame.sp + 0x20;
                int32_t v133 = v97 * 0xC + frame.sp + 0x20;
                int32_t v134 = v91 * 0xC + frame.sp + 0x20;
                int32_t v135 = v93 * 0xC + frame.sp + 0x20;
                int32_t v137 = i32(v129 + 8);
                u64(frame.sp + 0x114) = u64(v129);
                i32(frame.sp + 0x11C) = v137;
                Num r143 = f32(v134) - f32(v135);
                int32_t v144 = v95 * 0xC + frame.sp + 0x20;
                f32(frame.sp + 0xF0) = r143;
                Num r147 = f32(v134 + 4) - f32(v135 + 4);
                f32(frame.sp + 0xF4) = r147;
                Num r150 = f32(v134 + 8) - f32(v135 + 8);
                Num r154 = rsqrt(1.0f, r143 * r143 + r147 * r147 + r150 * r150);
                f32(frame.sp + 0xF8) = r150;
                Num r155 = r143 * r154;
                Num r156 = r150 * r154;
                Num r158 = r147 * r154;
                Num r160 = f32(v144) - f32(v133);
                f32(frame.sp + 0xFC) = r160;
                Num r163 = f32(v144 + 4) - f32(v133 + 4);
                f32(frame.sp + 0x100) = r163;
                Num r166 = f32(v144 + 8) - f32(v133 + 8);
                f32(frame.sp + 0x104) = r166;
                Num r170 = f32(v90 + 4) * r166 - f32(v90 + 8) * r163;
                f32(frame.sp + 0x108) = r170;
                Num r173 = f32(v90 + 8) * r160 - r143 * r166;
                f32(frame.sp + 0x10C) = r173;
                Num r175 = r170 * r147 - r173 * r143;
                Num r178 = r143 * r163 - f32(v90 + 4) * r160;
                f32(frame.sp + 0x120) = r155;
                Num r180 = r178 * r143 - r170 * r150;
                Num r182 = r173 * r150 - r178 * r147;
                f32(frame.sp + 0x124) = r158;
                Num r186 = rsqrt(1.0f, r182 * r182 + r180 * r180 + r175 * r175);
                f32(frame.sp + 0x128) = r156;
                Num r187 = r175 * r186;
                Num r188 = r182 * r186;
                Num r189 = r180 * r186;
                Num r191 = r156 * r188 - r155 * r187;
                Num r193 = r158 * r187 - r156 * r189;
                f32(frame.sp + 0x138) = r187;
                f32(frame.sp + 0x130) = r188;
                Num r195 = r155 * r189 - r158 * r188;
                f32(frame.sp + 0x134) = r189;
                f32(frame.sp + 0x140) = r193;
                f32(frame.sp + 0x144) = r191;
                f32(frame.sp + 0x148) = r195;
                f32(frame.sp + 0xF0) = r155;
                f32(frame.sp + 0xF4) = r158;
                f32(frame.sp + 0xF8) = r156;
                f32(frame.sp + 0xFC) = r188;
                f32(frame.sp + 0x100) = r189;
                f32(frame.sp + 0x104) = r187;
                f32(frame.sp + 0x108) = r193;
                f32(frame.sp + 0x10C) = r191;
                f32(frame.sp + 0x110) = r195;
                if (v94 != v96) {
                    f32(frame.sp + 0xE4) = r99 * r155 + f32(v96 + 4) * f32(v90 + 0xC) + f32(v96 + 8) * f32(v90 + 0x18);
                    f32(v94 + 4) = r99 * f32(v90 + 4) + f32(v96 + 4) * f32(v90 + 0x10) + f32(v96 + 8) * f32(v90 + 0x1C);
                    f32(v94 + 8) = r99 * f32(v90 + 8) + f32(v96 + 4) * f32(v90 + 0x14) + f32(v96 + 8) * f32(v90 + 0x20);
                } else {
                    Num r196 = f32(v94 + 4);
                    Num r197 = f32(v94 + 8);
                    f32(frame.sp + 0xE4) = r99 * r155 + r196 * r188 + r197 * r193;
                    f32(frame.sp + 0xE8) = r99 * r158 + r196 * r189 + r197 * r191;
                    f32(frame.sp + 0xEC) = r99 * r156 + r196 * r187 + r197 * r195;
                }
                f32(v94) = f32(v94) + f32(v90 + 0x24);
                f32(v94 + 4) = f32(v94 + 4) + f32(v90 + 0x28);
                f32(v94 + 8) = f32(v94 + 8) + f32(v90 + 0x2C);
                if (v98 != v92 && v98 != v125) {
                    Num r240 = f32(v92);
                    f32(frame.sp + 0xC0) = f32(v90) * r240 + f32(v90 + 0xC) * f32(v92 + 4) + f32(v90 + 0x18) * f32(v92 + 8);
                    f32(v98 + 0xC) = f32(v90) * f32(v92 + 0xC) + f32(v90 + 0xC) * f32(v92 + 0x10) + f32(v90 + 0x18) * f32(v92 + 0x14);
                    f32(v98 + 0x18) = f32(v90) * f32(v92 + 0x18) + f32(v90 + 0xC) * f32(v92 + 0x1C) + f32(v90 + 0x18) * f32(v92 + 0x20);
                    f32(v98 + 4) = f32(v90 + 4) * r240 + f32(v90 + 0x10) * f32(v92 + 4) + f32(v90 + 0x1C) * f32(v92 + 8);
                    f32(v98 + 0x10) = f32(v90 + 4) * f32(v92 + 0xC) + f32(v90 + 0x10) * f32(v92 + 0x10) + f32(v90 + 0x1C) * f32(v92 + 0x14);
                    f32(v98 + 0x1C) = f32(v90 + 4) * f32(v92 + 0x18) + f32(v90 + 0x10) * f32(v92 + 0x1C) + f32(v90 + 0x1C) * f32(v92 + 0x20);
                    f32(v98 + 8) = f32(v90 + 8) * r240 + f32(v90 + 0x14) * f32(v92 + 4) + f32(v90 + 0x20) * f32(v92 + 8);
                    f32(v98 + 0x14) = f32(v90 + 8) * f32(v92 + 0xC) + f32(v90 + 0x14) * f32(v92 + 0x10) + f32(v90 + 0x20) * f32(v92 + 0x14);
                    f32(v98 + 0x20) = f32(v90 + 8) * f32(v92 + 0x18) + f32(v90 + 0x14) * f32(v92 + 0x1C) + f32(v90 + 0x20) * f32(v92 + 0x20);
                } else {
                    Num r319 = f32(v125 + 0xC);
                    Num r320 = f32(v125 + 0x18);
                    Num r321 = f32(v125);
                    Num r322 = f32(v92);
                    Num r323 = f32(v92 + 4);
                    Num r324 = f32(v92 + 8);
                    Num r325 = f32(v92 + 0xC);
                    Num r329 = f32(v92 + 0x10);
                    Num r330 = f32(v92 + 0x14);
                    Num r331 = f32(v92 + 0x20);
                    Num r335 = f32(v92 + 0x18);
                    Num r336 = f32(v92 + 0x1C);
                    Num r340 = f32(v125 + 4);
                    Num r341 = f32(v125 + 0x10);
                    Num r342 = f32(v125 + 0x1C);
                    Num r343 = f32(v125 + 0x20);
                    Num r347 = f32(v125 + 8);
                    Num r351 = f32(v125 + 0x14);
                    f32(frame.sp + 0xC0) = r321 * r322 + r319 * r323 + r320 * r324;
                    f32(v98 + 0xC) = r321 * r325 + r319 * r329 + r320 * r330;
                    f32(v98 + 0x18) = r321 * r335 + r319 * r336 + r320 * r331;
                    f32(v98 + 4) = r340 * r322 + r341 * r323 + r342 * r324;
                    f32(v98 + 0x10) = r340 * r325 + r341 * r329 + r342 * r330;
                    f32(v98 + 0x1C) = r340 * r335 + r341 * r336 + r342 * r331;
                    f32(v98 + 8) = r347 * r322 + r351 * r323 + r343 * r324;
                    f32(v98 + 0x14) = r347 * r325 + r351 * r329 + r343 * r330;
                    f32(v98 + 0x20) = r347 * r335 + r351 * r336 + r343 * r331;
                }
                v10 = call(f_0017AF80, 0x1E2704, self, v98);
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(001E1FC8, 0)

static void decomp_001E2728(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1DC) != 0);
}
DECOMP_PORT(001E2728, 0)

static void decomp_001E2738(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v28;
    int32_t v30;
    int32_t v46;
    i = 0;
    i32(self + 0x1DC) = 0;
    f32(self + 0x204) = -1000.0f;
    i32(self + 0x1E0) = -1;
    call(f_0017B530, 0x1E2784, self);
    v20 = i32(self + 0x20);
    if (v20 <= 0) {
        v22 = self + 0x104;
        v23 = self + 0x110;
        v24 = self + 0x24C;
        v25 = self + 0x258;
    } else {
        v22 = self + 0x104;
        v23 = self + 0x110;
        v24 = self + 0x24C;
        v25 = self + 0x258;
        for (;;) {
            v26 = i < v20;
            if (i >= 0) {
                v28 = i * 4;
                if (v26 != 0) {
                    v30 = i32(self + v28 + 0x10);
                    goto L1E27C0;
                }
            }
            v30 = 0;
L1E27C0:
            ++i;
            call_at(i32(i32(v30 + 0x1C) + 0x24), 0x1E27D0, v30);
            v20 = i32(self + 0x20);
            if (i >= v20) break;
        }
    }
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(self + 0x1E4) = -1;
    f32(frame.sp + 0x28) = -500.0f;
    v46 = call(f_0017AF80, 0x1E2854, self, frame.sp);
    i32(self + 0x104) = 0;
    i32(v22 + 8) = 0;
    i32(v22 + 4) = 0;
    i32(self + 0x110) = 0;
    i32(v23 + 8) = 0;
    i32(v23 + 4) = 0;
    i32(self + 0x24C) = 0;
    f32(v24 + 4) = -1000.0f;
    i32(v24 + 8) = 0;
    i32(self + 0x258) = 0;
    f32(v25 + 4) = 1.0f;
    i32(v25 + 8) = 0;
    return ret_f(-1000.0f, v46);
}
DECOMP_PORT(001E2738, kDiffFloatRet)

static void decomp_001E28B8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x1E28E0, frame.sp, 0, 0x18);
    int32_t v15 = i32(b);
    i32(frame.sp + 4) = 0x18;
    i32(frame.sp) = v15;
    f32(frame.sp + 8) = 45.45f;
    f32(frame.sp + 0x14) = 4.227987f;
    f32(frame.sp + 0xC) = 4.227987f;
    f32(frame.sp + 0x10) = 4.227987f;
    call(f_0017B470, 0x1E2924, self, frame.sp);
    i32(self + 0x1E8) = 0;
    f32(self + 0x1F0) = 2.0f;
    i32(self + 0x1EC) = 0;
    i32(self + 0x1F4) = 0;
    f32(self + 0x1FC) = -0.2f;
    f32(self + 0x1F8) = 3.0f;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    int32_t v40 = call(f_0012E870, 0x1E297C, 0x30, 0x400E68 /* "panelvol" */);
    int32_t v49 = call(f_001A05C0, 0x1E2998, v40, self + 0x64, i32(self + 0x200), self, Num(0.25f));
    int32_t v54 = call(f_0017B050, 0x1E29A4, self, v49);
    i32(self + 0x1D4) = 0;
    return ret(v54);
}
DECOMP_PORT(001E28B8, 0)

static void decomp_001E2A18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x1E2A40, v7);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001E2A18, kDiffNoResult)

static void decomp_001E2A70(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x10);
    int32_t i = 0;
    if (v4 > 0) {
        int32_t v9 = 0;
        for (;;) {
            ++i;
            int32_t v14 = i32(self + 0x20);
            int32_t v15 = i32(self + 0x1C) + v9;
            int32_t v16 = i32(self + 0x24);
            int32_t v18 = i32(v15 + 8);
            u64(frame.sp) = u64(v15);
            int32_t v19 = v14 + v9;
            i32(frame.sp + 8) = v18;
            int32_t v20 = v16 + v9;
            Num r24 = f32(v15) * 1.995f;
            Num r25 = f32(v15 + 4) * 1.995f;
            Num r26 = f32(v15 + 8) * 1.995f;
            f32(v15) = r24;
            f32(v15 + 4) = r25;
            f32(v15 + 8) = r26;
            Num r29 = r24 + f32(v19) * -0.995f;
            f32(v15) = r29;
            Num r32 = r25 + f32(v19 + 4) * -0.995f;
            f32(v15 + 4) = r32;
            Num r35 = r26 + f32(v19 + 8) * -0.995f;
            f32(v15 + 8) = r35;
            Num r36 = f32(self + 0x40);
            Num r38 = r36 * r36;
            f32(v15) = r29 + f32(v20) * r38;
            f32(v15 + 4) = r32 + f32(v20 + 4) * r38;
            f32(v15 + 8) = r35 + f32(v20 + 8) * r38;
            int32_t v48 = i32(frame.sp + 8);
            u64(v19) = u64(frame.sp);
            i32(v19 + 8) = v48;
            v4 = i < i32(self + 0x10);
            v9 += 0xC;
            if (v4 == 0) break;
        }
    }
    return ret(v4);
}
DECOMP_PORT(001E2A70, kDiffNoResult)

static void decomp_001E2B90(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v269;
    int32_t v23;
    Num r57;
    int32_t v2 = 0;
    int32_t v13 = i32(self + 0x1C);
    int32_t v14 = i32(self + 0x3C);
    int32_t v15 = i32(self + 0x14);
    int32_t v17 = i32(self + 0x28);
    int32_t v18 = i32(self + 0x10);
    int32_t v19 = i32(self + 0x18);
    int32_t v20 = i32(self + 0x38);
    int32_t v21 = i32(self + 0x20);
    for (;;) {
        int32_t i = 0;
        if (v19 <= 0) {
            v23 = v2 + 1;
        } else {
            v23 = v2 + 1;
            for (;;) {
                int32_t v29 = i * 0x14 + v14;
                int32_t v35 = i32(v29) * 0xC + v13;
                int32_t v36 = i32(v29 + 4);
                if (v35 != v29 + 8) {
                    f32(v35) = f32(v29 + 8) * f32(v36) + f32(v29 + 0xC) * f32(v36 + 0xC) + f32(v29 + 0x10) * f32(v36 + 0x18);
                    f32(v35 + 4) = f32(v29 + 8) * f32(v36 + 4) + f32(v29 + 0xC) * f32(v36 + 0x10) + f32(v29 + 0x10) * f32(v36 + 0x1C);
                    r57 = f32(v29 + 8) * f32(v36 + 8) + f32(v29 + 0xC) * f32(v36 + 0x14) + f32(v29 + 0x10) * f32(v36 + 0x20);
                } else {
                    Num r37 = f32(v29 + 8);
                    Num r38 = f32(v35 + 4);
                    Num r39 = f32(v35 + 8);
                    Num r46 = f32(v36 + 4);
                    Num r47 = f32(v36 + 0x1C);
                    Num r48 = f32(v36 + 0x10);
                    Num r52 = f32(v36 + 8);
                    Num r53 = f32(v36 + 0x14);
                    Num r54 = f32(v36 + 0x20);
                    f32(v29 + 8) = r37 * f32(v36) + r38 * f32(v36 + 0xC) + r39 * f32(v36 + 0x18);
                    r57 = r37 * r52 + r38 * r53 + r39 * r54;
                    f32(v35 + 4) = r37 * r46 + r38 * r48 + r39 * r47;
                }
                f32(v35 + 8) = r57;
                ++i;
                f32(v35) = f32(v35) + f32(v36 + 0x24);
                f32(v35 + 4) = f32(v35 + 4) + f32(v36 + 0x28);
                f32(v35 + 8) = f32(v35 + 8) + f32(v36 + 0x2C);
                if (i >= v19) break;
            }
        }
        if (v15 > 0) {
            int32_t v102 = v20;
            int32_t v103 = v15;
            for (;;) {
                int32_t v104 = i32(v102);
                int32_t v105 = i32(v102 + 4);
                Num r110 = 1.0f;
                int32_t v113 = v104 * 0xC + v13;
                int32_t v117 = v105 * 0xC + v13;
                Num r119 = 1.0f;
                if (i32(v104 * 4 + v17) == 0) r119 = 0.01f;
                Num r125 = f32(v117);
                if (i32(v105 * 4 + v17) == 0) r110 = 0.01f;
                int32_t v130 = i32(v102 + 0xC);
                Num r131 = r125 - f32(v113);
                f32(frame.sp) = r131;
                Num r134 = f32(v117 + 4) - f32(v113 + 4);
                f32(frame.sp + 4) = r134;
                Num r137 = f32(v117 + 8) - f32(v113 + 8);
                Num r141 = sqrt(r131 * r131 + r134 * r134 + r137 * r137);
                f32(frame.sp + 8) = r137;
                Num r148 = f32(v102 + 0x10) * (r141 - f32(v102 + 8)) / max(0.0001f, r141 * (r119 + r110));
                if (v130 != 0 && !(0.0f < r148)) {
                    --v103;
                } else {
                    Num r150 = r119 * r148;
                    Num r156 = -r110 * r148;
                    f32(v113) = f32(v113) + r131 * r150;
                    f32(v113 + 4) = f32(v113 + 4) + f32(frame.sp + 4) * r150;
                    f32(v113 + 8) = f32(v113 + 8) + f32(frame.sp + 8) * r150;
                    f32(v117) = f32(v117) + f32(frame.sp) * r156;
                    f32(v117 + 4) = f32(v117 + 4) + f32(frame.sp + 4) * r156;
                    f32(v117 + 8) = f32(v117 + 8) + f32(frame.sp + 8) * r156;
                    --v103;
                }
                v102 += 0x14;
                if (v103 == 0) break;
            }
        }
        int32_t v176 = v21;
        if (v18 > 0) {
            int32_t v188 = v13;
            int32_t v189 = v18;
            for (;;) {
                Num r192 = f32(self + 0x44);
                Num r194 = f32(self + 0x50);
                f32(frame.sp) = f32(v188) - f32(v176);
                f32(frame.sp + 4) = f32(v188 + 4) - f32(v176 + 4);
                f32(frame.sp + 8) = f32(v188 + 8) - f32(v176 + 8);
                Num r202 = f32(v188) - r192;
                f32(frame.sp + 0x10) = r202;
                Num r205 = f32(v188 + 4) - f32(self + 0x48);
                f32(frame.sp + 0x14) = r205;
                Num r208 = f32(v188 + 8) - f32(self + 0x4C);
                f32(frame.sp + 0x18) = r208;
                Num r213 = r202 * r194 + r205 * f32(self + 0x54) + r208 * f32(self + 0x58);
                if (!(r213 < 0.0f)) {
                    v176 += 0xC;
                } else {
                    Num r215 = -r213;
                    f32(v188) = f32(v188) + r194 * r215;
                    f32(v188 + 4) = f32(v188 + 4) + f32(self + 0x54) * r215;
                    f32(v188 + 8) = f32(v188 + 8) + f32(self + 0x58) * r215;
                    Num r227 = f32(self + 0x50);
                    Num r228 = f32(self + 0x54);
                    Num r229 = f32(self + 0x58);
                    Num r230 = f32(frame.sp);
                    Num r231 = f32(frame.sp + 4);
                    Num r232 = f32(frame.sp + 8);
                    Num r236 = -(r227 * r230 + r228 * r231 + r229 * r232);
                    Num r240 = r232 + r229 * r236;
                    Num r241 = r231 + r228 * r236;
                    Num r242 = r230 + r227 * r236;
                    Num r245 = r242 * r242 + r241 * r241 + r240 * r240;
                    f32(frame.sp + 8) = r240;
                    f32(frame.sp + 4) = r241;
                    f32(frame.sp) = r242;
                    if (!(9.9999994e-11f < r245)) {
                        f32(v188) = f32(v188) - r242;
                        f32(v188 + 4) = f32(v188 + 4) - f32(frame.sp + 4);
                        f32(v188 + 8) = f32(v188 + 8) - f32(frame.sp + 8);
                    } else {
                        Num r252 = -min(rsqrt(0.0050000004f, r245), 1.0f);
                        f32(v188) = f32(v188) + r242 * r252;
                        f32(v188 + 4) = f32(v188 + 4) + f32(frame.sp + 4) * r252;
                        f32(v188 + 8) = f32(v188 + 8) + f32(frame.sp + 8) * r252;
                    }
                    v176 += 0xC;
                }
                --v189;
                v188 += 0xC;
                if (v189 == 0) break;
            }
        }
        v2 = v23;
        v269 = v2 < 2;
        if (v269 == 0) return ret(v269);
    }
}
DECOMP_PORT(001E2B90, kDiffNoResult)

static void decomp_001E30E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t i = 0;
    if (i32(self + 0x10) > 0) {
        int32_t v8 = 0;
        for (;;) {
            ++i;
            int32_t v10 = v8 + i32(self + 0x24);
            int32_t v12 = i32(self + 0x34);
            u64(v10) = u64(self + 0x2C);
            i32(v10 + 8) = v12;
            v8 += 0xC;
            if (i >= i32(self + 0x10)) break;
        }
    }
    call(f_001E2A70, 0x1E313C, self);
    return tail(frame, f_001E2B90, self);
}
DECOMP_PORT(001E30E0, kDiffNoResult)

static void decomp_001E3150(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    if (self == 0) return;
    return tail(f_001E6D58, self, 3);
}
DECOMP_PORT(001E3150, kDiffNoResult)

static void decomp_001E3168(void) {
    Frame frame(0x30);
    int32_t v20 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v9;
    int32_t v13;
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v21;
    int32_t v22;
    int32_t v26;
    int32_t v29;
    int32_t v31;
    int32_t v33;
    int32_t v35;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v41;
    int32_t v44;
    int32_t v47;
    int32_t v49;
    int32_t v51;
    int32_t v53;
    int32_t i;
    int32_t v57;
    int32_t v58;
    int32_t v62;
    Num r63;
    Num r64;
    int32_t v68;
    int32_t v71;
    int32_t v73;
    Num r77;
    int32_t v85;
    int32_t v89;
    int32_t v90;
    Num r91;
    Num r92;
    int32_t v94;
    Num r95;
    Num r98;
    Num r101;
    int32_t v112;
    int32_t v113;
    int32_t v116;
    int32_t v117;
    int32_t v121;
    Num r122;
    int32_t v123;
    int32_t v124;
    int32_t v131;
    Num r133;
    Num r136;
    Num r137;
    Num r138;
    Num r139;
    Num r143;
    Num r144;
    Num r145;
    Num r149;
    Num r150;
    Num r151;
    int32_t v156;
    int32_t v158;
    int32_t v163;
    int32_t v164;
    int32_t v172;
    Num r175;
    int32_t v176;
    Num r179;
    Num r182;
    Num r183;
    Num r184;
    Num r185;
    Num r189;
    Num r190;
    Num r191;
    Num r195;
    Num r196;
    Num r197;
    int32_t v202;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    if (b > 0) {
        v9 = b;
        if ((v9 & 1) == 0) {
L1E31F0:
            for (;;) {
                v22 = i32(self + 0x10);
                v9 -= 2;
                v26 = v22 * 0xC;
                i32(self + 0x10) = v22 + 1;
                v29 = v26 + i32(self + 0x1C);
                v31 = i32(c + 8);
                u64(v29) = u64(c);
                i32(v29 + 8) = v31;
                v33 = v26 + i32(self + 0x20);
                v35 = i32(c + 8);
                u64(v33) = u64(c);
                i32(v33 + 8) = v35;
                v37 = i32(self + 0x28);
                v38 = v26 + i32(self + 0x24);
                v39 = i32(self + 0x1C);
                i32(v38 + 8) = 0;
                i32(v38) = 0;
                i32(v38 + 4) = 0;
                i32(v22 * 4 + v37) = 1;
                v41 = i32(self + 0x10);
                v44 = v41 * 0xC;
                i32(self + 0x10) = v41 + 1;
                v47 = v44 + v39;
                v49 = i32(c + 0x1C);
                u64(v47) = u64(c + 0x14);
                i32(v47 + 8) = v49;
                v51 = v44 + i32(self + 0x20);
                v53 = i32(c + 0x1C);
                u64(v51) = u64(c + 0x14);
                i32(v51 + 8) = v53;
                c += 0x28;
                v20 = v44 + i32(self + 0x24);
                v21 = v41 * 4 + i32(self + 0x28);
                break;
            }
        } else {
            v13 = i32(self + 0x1C);
            --v9;
            i32(self + 0x10) = 1;
            v16 = i32(c + 8);
            u64(v13) = u64(c);
            i32(v13 + 8) = v16;
            v17 = i32(self + 0x20);
            v19 = i32(c + 8);
            u64(v17) = u64(c);
            i32(v17 + 8) = v19;
            v20 = i32(self + 0x24);
            c += 0x14;
            v21 = i32(self + 0x28);
        }
        i32(v20 + 8) = 0;
        i32(v21) = 1;
        i32(v20) = 0;
        i32(v20 + 4) = 0;
        if (v9 != 0) goto L1E31F0;
    }
    i = 0;
    if (d > 0) {
        v57 = i32(self + 0x1C);
        v58 = i32(self + 0x38);
        v20 = i * 0x10;
        for (;;) {
            v62 = v20 + e;
            r63 = f32(v62 + 0xC);
            r64 = abs(r63);
            if (!(r64 <= 1.1920929e-07f)) {
                v68 = i32(self + 0x14);
            } else {
                v68 = i32(self + 0x14);
                r63 = 1.0f;
                r64 = 1.0f;
            }
            v71 = i32(v62);
            v73 = i32(v62 + 4);
            r77 = f32(v62 + 8);
            i32(self + 0x14) = v68 + 1;
            v85 = v68 * 0x14 + v58;
            v89 = v71 * 0xC + v57;
            i32(v85) = v71;
            v90 = v73 * 0xC + v57;
            r91 = f32(v89);
            r92 = f32(v90);
            i32(v85 + 4) = v73;
            v94 = 1;
            r95 = r91 - r92;
            f32(frame.sp) = r95;
            r98 = f32(v89 + 4) - f32(v90 + 4);
            f32(frame.sp + 4) = r98;
            r101 = f32(v89 + 8) - f32(v90 + 8);
            f32(frame.sp + 8) = r101;
            f32(v85 + 0x10) = r64;
            f32(v85 + 8) = sqrt(r95 * r95 + r98 * r98 + r101 * r101) + r77;
            if (!(r63 < -0.001f)) v94 = 0;
            ++i;
            i32(v85 + 0xC) = v94;
            v20 = i * 0x10;
            if (i >= d) break;
        }
    }
    if (f > 0) {
        v112 = g;
        v113 = f;
        for (;;) {
            v116 = i32(v112 + 8);
            if (v116 == 0) {
                v158 = i32(v112);
                v163 = i32(v112 + 4);
                v164 = i32(self + 0x18);
                v172 = v158 * 0xC + i32(self + 0x1C);
                r175 = f32(v172) - f32(v163 + 0x24);
                v176 = i32(self + 0x3C) + v164 * 0x14;
                f32(frame.sp) = r175;
                r179 = f32(v172 + 4) - f32(v163 + 0x28);
                f32(frame.sp + 4) = r179;
                r182 = f32(v172 + 8) - f32(v163 + 0x2C);
                f32(frame.sp + 8) = r182;
                r183 = f32(v163 + 4);
                r184 = f32(v163 + 8);
                r185 = f32(v163);
                r189 = f32(v163 + 0xC);
                r190 = f32(v163 + 0x14);
                r191 = f32(v163 + 0x10);
                r195 = f32(v163 + 0x18);
                r196 = f32(v163 + 0x1C);
                r197 = f32(v163 + 0x20);
                i32(self + 0x18) = v164 + 1;
                f32(frame.sp) = r175 * r185 + r179 * r183 + r182 * r184;
                f32(frame.sp + 4) = r175 * r189 + r179 * r191 + r182 * r190;
                f32(frame.sp + 8) = r175 * r195 + r179 * r196 + r182 * r197;
                i32(v176 + 4) = v163;
                i32(v176) = v158;
                v202 = i32(frame.sp + 8);
                u64(v176 + 8) = u64(frame.sp);
                i32(v176 + 0x10) = v202;
                v20 = i32(self + 0x28);
                i32(v158 * 4 + v20) = 0;
            } else {
                v117 = i32(v112 + 4);
                v121 = i32(self + 0x18);
                r122 = f32(v116) - f32(v117 + 0x24);
                v123 = i32(v112);
                v124 = i32(self + 0x3C);
                f32(frame.sp) = r122;
                v131 = v124 + v121 * 0x14;
                r133 = f32(v116 + 4) - f32(v117 + 0x28);
                f32(frame.sp + 4) = r133;
                r136 = f32(v116 + 8) - f32(v117 + 0x2C);
                f32(frame.sp + 8) = r136;
                r137 = f32(v117 + 4);
                r138 = f32(v117 + 8);
                r139 = f32(v117);
                r143 = f32(v117 + 0xC);
                r144 = f32(v117 + 0x14);
                r145 = f32(v117 + 0x10);
                r149 = f32(v117 + 0x18);
                r150 = f32(v117 + 0x1C);
                r151 = f32(v117 + 0x20);
                i32(self + 0x18) = v121 + 1;
                f32(frame.sp) = r122 * r139 + r133 * r137 + r136 * r138;
                f32(frame.sp + 4) = r122 * r143 + r133 * r145 + r136 * r144;
                f32(frame.sp + 8) = r122 * r149 + r133 * r150 + r136 * r151;
                i32(v131 + 4) = v117;
                i32(v131) = v123;
                v156 = i32(frame.sp + 8);
                u64(v131 + 8) = u64(frame.sp);
                i32(v131 + 0x10) = v156;
                v20 = i32(self + 0x28);
                i32(v123 * 4 + v20) = 0;
            }
            --v113;
            v112 += 0xC;
            if (v113 == 0) break;
        }
    }
    return ret(v20);
}
DECOMP_PORT(001E3168, 0)

static void decomp_001E35F0(void) {
    Frame frame(0x20);
    int32_t v58 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v1 = i32(self + 0x10);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v5 = i32(self + 0x20);
        int32_t v7 = i32(self + 0x1C);
        for (;;) {
            Num r14 = f32(c + 4);
            Num r15 = f32(c + 8);
            int32_t v16 = i * 0xC + v7;
            Num r18 = f32(v16) - f32(c);
            f32(frame.sp) = r18;
            Num r20 = f32(v16 + 4) - r14;
            f32(frame.sp + 4) = r20;
            Num r22 = f32(v16 + 8) - r15;
            f32(frame.sp + 8) = r22;
            if (frame.sp + 0x10 != d) {
                Num r33 = f32(d + 4);
                Num r34 = f32(d + 8);
                Num r37 = f32(d);
                f32(frame.sp + 0x10) = r33 * r22 - r34 * r20;
                f32(frame.sp + 0x14) = r34 * r18 - r37 * r22;
                f32(frame.sp + 0x18) = r37 * r20 - r33 * r18;
            } else {
                Num r24 = f32(d + 4);
                Num r25 = f32(frame.sp + 0x10);
                Num r26 = f32(d + 8);
                f32(frame.sp + 0x10) = r24 * r22 - r26 * r20;
                f32(frame.sp + 0x14) = r26 * r18 - r25 * r22;
                f32(frame.sp + 0x18) = r25 * r20 - r24 * r18;
            }
            Num r45 = f32(b + 8);
            int32_t v48 = i * 0xC;
            ++i;
            int32_t v56 = v48 + v7;
            Num r57 = f32(frame.sp + 0x10) + f32(b);
            v58 = v48 + v5;
            f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(b + 4);
            f32(frame.sp + 0x10) = r57;
            f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r45;
            f32(v58) = f32(v56) + r57 * -0.016666668f;
            f32(v58 + 4) = f32(v56 + 4) + f32(frame.sp + 0x14) * -0.016666668f;
            f32(v58 + 8) = f32(v56 + 8) + f32(frame.sp + 0x18) * -0.016666668f;
            if (i >= v1) break;
        }
    }
    return ret(v58);
}
DECOMP_PORT(001E35F0, kDiffNoResult)

static void decomp_001E3750(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t f = arg(5);
    int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v5 = i32(frame.sp + 0xA0);
    if (g < 0) g = i32(self + 0x10);
    Num r9 = f32(c + 8);
    int32_t v11 = f < g;
    Num r12 = f32(c);
    Num r13 = f32(c + 4);
    i32(frame.sp) = 0;
    Num r17 = r9 + 0.254f;
    i32(frame.sp + 4) = 0;
    Num r18 = r12 + 0.254f;
    i32(frame.sp + 8) = 0;
    Num r19 = r13 + 0.254f;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    Num r20 = f32(frame.sp);
    if (v11 != 0) {
        int32_t v21 = i32(self + 0x28);
        v11 = f * 4;
        for (;;) {
            if (i32(v11 + v21) != 0) {
                int32_t v26 = i32(self + 0x1C);
                int32_t v29 = f * 0xC;
                Num r31 = f32(b + 0x24);
                Num r32 = f32(b);
                Num r34 = f32(b + 4);
                Num r35 = f32(b + 8);
                Num r36 = f32(b + 0xC);
                int32_t v37 = v29 + v26;
                int32_t v39 = i32(v37 + 8);
                u64(frame.sp + 0x20) = u64(v37);
                i32(frame.sp + 0x28) = v39;
                Num r44 = f32(b + 0x10);
                Num r45 = f32(frame.sp + 0x20) - r31;
                Num r46 = f32(b + 0x14);
                Num r47 = f32(b + 0x18);
                f32(frame.sp + 0x30) = r45;
                Num r51 = f32(b + 0x1C);
                Num r52 = f32(frame.sp + 0x24) - f32(b + 0x28);
                Num r53 = f32(b + 0x20);
                int32_t v54 = i32(self + 0x20);
                f32(frame.sp + 0x34) = r52;
                int32_t v55 = v29 + v54;
                Num r57 = f32(frame.sp + 0x28) - f32(b + 0x2C);
                f32(frame.sp + 0x30) = r45 * r32 + r52 * r34 + r57 * r35;
                f32(frame.sp + 0x34) = r45 * r36 + r52 * r44 + r57 * r46;
                f32(frame.sp + 0x38) = r45 * r47 + r52 * r51 + r57 * r53;
                int32_t v69 = i32(d + 8);
                u64(frame.sp + 0x60) = u64(d);
                i32(frame.sp + 0x68) = v69;
                Num r76 = f32(v55) + f32(frame.sp + 0x60) * 0.016666668f;
                f32(frame.sp + 0x50) = r76;
                Num r78 = r76 - r31;
                Num r80 = f32(v55 + 4) + f32(frame.sp + 0x64) * 0.016666668f;
                f32(frame.sp + 0x54) = r80;
                Num r82 = f32(v55 + 8) + f32(frame.sp + 0x68) * 0.016666668f;
                f32(frame.sp + 0x58) = r82;
                f32(frame.sp + 0x40) = r78;
                Num r83 = f32(frame.sp + 0x30);
                Num r86 = r80 - f32(b + 0x28);
                f32(frame.sp + 0x44) = r86;
                Num r89 = r82 - f32(b + 0x2C);
                Num r92 = r78 * r32 + r86 * r34 + r89 * r35;
                f32(frame.sp + 0x48) = r78 * r47 + r86 * r51 + r89 * r53;
                f32(frame.sp + 0x44) = r78 * r36 + r86 * r44 + r89 * r46;
                f32(frame.sp + 0x40) = r92;
                if (abs(r83) < r18) {
                    Num r99 = f32(frame.sp + 0x34);
                    Num r102 = r99;
                    if (abs(r99) < r19) {
                        Num r103 = f32(frame.sp + 0x38);
                        Num r106 = r103;
                        if (abs(r103) < r17) {
                            Num r113 = f32(frame.sp + 0x44);
                            if (r18 + -0.05f < abs(r92)) {
                                int32_t v115 = 0.0f <= r83;
                                r83 = r18;
                                if (!v115) {
                                    Num r116 = -r18;
                                    f32(frame.sp + 0x30) = r116;
                                    r83 = r116;
                                } else {
                                    f32(frame.sp + 0x30) = r18;
                                }
                                r113 = f32(frame.sp + 0x44);
                            }
                            Num r123 = f32(frame.sp + 0x48);
                            if (r19 + -0.05f <= abs(r113)) {
                                r99 = r19;
                                if (!(0.0f < r102)) {
                                    Num r126 = -r19;
                                    f32(frame.sp + 0x34) = r126;
                                    r99 = r126;
                                } else {
                                    f32(frame.sp + 0x34) = r19;
                                }
                                r123 = f32(frame.sp + 0x48);
                            }
                            if (r17 + -0.05f <= abs(r123)) {
                                r103 = r17;
                                if (!(0.0f < r106)) {
                                    Num r136 = -r17;
                                    f32(frame.sp + 0x38) = r136;
                                    r103 = r136;
                                } else {
                                    f32(frame.sp + 0x38) = r17;
                                }
                            }
                            int32_t v141 = f * 0xC + v26;
                            if (v141 != frame.sp + 0x30) {
                                f32(v141) = r83 * r32 + r99 * r36 + r103 * r47;
                                f32(v141 + 4) = f32(frame.sp + 0x30) * f32(b + 4) + f32(frame.sp + 0x34) * f32(b + 0x10) + f32(frame.sp + 0x38) * f32(b + 0x1C);
                                f32(v141 + 8) = f32(frame.sp + 0x30) * f32(b + 8) + f32(frame.sp + 0x34) * f32(b + 0x14) + f32(frame.sp + 0x38) * f32(b + 0x20);
                            } else {
                                f32(frame.sp + 0x30) = r83 * r32 + r99 * r36 + r103 * r47;
                                f32(v141 + 4) = r83 * r34 + r99 * r44 + r103 * r51;
                                f32(v141 + 8) = r83 * r35 + r99 * r46 + r103 * r53;
                            }
                            int32_t v184 = f * 0xC + v26;
                            f32(v141) = f32(v141) + f32(b + 0x24);
                            f32(v141 + 4) = f32(v141 + 4) + f32(b + 0x28);
                            f32(v141 + 8) = f32(v141 + 8) + f32(b + 0x2C);
                            Num r195 = f32(v184) - f32(frame.sp + 0x20);
                            f32(frame.sp + 0x50) = r195;
                            Num r204 = f32(v184 + 4) - f32(frame.sp + 0x24);
                            f32(frame.sp + 0x54) = r204;
                            Num r208 = f32(v184 + 8);
                            f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r195 * 5000.0f;
                            Num r210 = r208 - f32(frame.sp + 0x28);
                            f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + r204 * 5000.0f;
                            Num r214 = max(1e-05f, r195 * r195 + r204 * r204 + r210 * r210);
                            f32(frame.sp + 0x58) = r210;
                            r20 += r214;
                            f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r210 * 5000.0f;
                            f32(frame.sp) = f32(frame.sp) + f32(v184) * r214;
                            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v184 + 4) * r214;
                            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v184 + 8) * r214;
                        }
                    }
                }
            }
            ++f;
            v11 = f * 4;
            if (f >= g) break;
        }
    }
    Num r228 = f32(frame.sp);
    if (h != 0) {
        Num r236 = 1.0f / max(1e-06f, r20);
        Num r237 = f32(frame.sp + 4);
        Num r238 = f32(frame.sp + 8);
        f32(h) = r228 * r236;
        f32(h + 8) = r238 * r236;
        f32(h + 4) = r237 * r236;
    }
    if (v5 != 0) {
        int32_t v244 = i32(frame.sp + 0x18);
        u64(v5) = u64(frame.sp + 0x10);
        i32(v5 + 8) = v244;
    }
    return ret(v11);
}
DECOMP_PORT(001E3750, 0)

static void decomp_001E3CA8(void) {
    Frame frame(0xD0);
    int32_t v21 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    int32_t v14 = i32(self + 0x14);
    if (v14 > 0) {
        v21 = 0x14;
        for (;;) {
            int32_t v27 = i32(self + 0x1C);
            int32_t v28 = i * v21 + i32(self + 0x38);
            int32_t v37 = i32(v28 + 4) * 0xC + v27;
            int32_t v38 = v27 + i32(v28) * 0xC;
            int32_t v40 = i32(v38 + 8);
            u64(frame.sp) = u64(v38);
            i32(frame.sp + 8) = v40;
            int32_t v42 = i32(v37 + 8);
            u64(frame.sp + 0x10) = u64(v37);
            i32(frame.sp + 0x18) = v42;
            Num r43 = f32(b);
            Num r44 = f32(b + 0xC);
            Num r45 = f32(b + 0x18);
            Num r46 = f32(b + 4);
            Num r47 = f32(b + 0x10);
            Num r48 = f32(b + 0x1C);
            Num r49 = f32(frame.sp);
            Num r50 = f32(frame.sp + 4);
            Num r51 = f32(frame.sp + 8);
            Num r52 = f32(b + 8);
            Num r56 = f32(b + 0x14);
            Num r60 = f32(b + 0x20);
            f32(frame.sp + 0x20) = r49 * r43 + r50 * r44 + r51 * r45;
            f32(frame.sp + 0x24) = r49 * r46 + r50 * r47 + r51 * r48;
            f32(frame.sp + 0x28) = r49 * r52 + r50 * r56 + r51 * r60;
            Num r64 = f32(frame.sp + 0x14);
            Num r66 = f32(frame.sp + 0x18);
            Num r68 = f32(frame.sp + 0x10);
            ++i;
            Num r72 = f32(b + 0x24);
            Num r76 = f32(b + 0x28);
            Num r81 = f32(b + 0x2C);
            int32_t v92 = i32(0x494DA8);
            f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r72;
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + r76;
            f32(frame.sp + 0x30) = r68 * r43 + r64 * r44 + r66 * r45 + r72;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + r81;
            f32(frame.sp + 0x34) = r68 * r46 + r64 * r47 + r66 * r48 + r76;
            f32(frame.sp + 0x38) = r68 * r52 + r64 * r56 + r66 * r60 + r81;
            call(f_00207CC8, 0x1E3E4C, frame.sp + 0x20, frame.sp + 0x30, v92, Num(0.04f));
            v21 = 0x14;
            if (i >= v14) break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(001E3CA8, 0)

static void decomp_001E3E88(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v15 = call_wide(f_003A3CC8, 0x1E3EBC, Num(f32(b)));
    uint64_t v20 = call_wide(f_003A3CC8, 0x1E3EC8, Num(f32(b + 4)));
    uint64_t v25 = call_wide(f_003A3CC8, 0x1E3ED4, Num(f32(b + 8)));
    return tail(frame, f_00331E48, 0x400F78 /* "%s: %1.2f,%1.2f,%1.2f" */, self, v15, v20, v25);
}
DECOMP_PORT(001E3E88, 0)

static void decomp_001E3F08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001E3E88, 0x1E3F28, 0x400F90 /* "rot_x" */, self);
    call(f_001E3E88, 0x1E3F38, 0x400F98 /* "rot_y" */, self + 0xC);
    return tail(frame, f_001E3E88, 0x400FA0 /* "rot_z" */, self + 0x18);
}
DECOMP_PORT(001E3F08, 0)

static void decomp_001E3F58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_001E3E88, 0x1E3F70, self, b + 0x24);
    return tail(frame, f_001E3F08, b);
}
DECOMP_PORT(001E3F58, 0)

static void decomp_001E3F88(void) {
    Frame frame(0x180);
    uint64_t v21 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v134;
    if (e > 0) {
        v21 = frame.sp + 0x60;
        i32(frame.sp + 0xA0) = v21;
        int32_t v25 = d;
        int32_t v27 = c;
        int32_t v29 = b;
        int32_t v30 = e;
        for (;;) {
            int32_t v34 = i32(v29 + 4);
            if (v34 >= 0) {
                int32_t v41 = i32(v29 + 8);
                if (v41 >= 0) {
                    int32_t v59 = i32(self + 0x1C);
                    int32_t v63 = v41 * 0xC + v59;
                    int32_t v64 = v59 + v34 * 0xC;
                    int32_t v66 = i32(v64 + 8);
                    u64(frame.sp) = u64(v64);
                    i32(frame.sp + 8) = v66;
                    int32_t v68 = i32(v63 + 8);
                    u64(frame.sp + 0x10) = u64(v63);
                    i32(frame.sp + 0x18) = v68;
                    Num r72 = f32(frame.sp + 0x10) - f32(frame.sp);
                    Num r76 = f32(frame.sp + 0x14) - f32(frame.sp + 4);
                    f32(frame.sp + 0x20) = r72;
                    Num r77 = f32(frame.sp + 0x18) - f32(frame.sp + 8);
                    f32(frame.sp + 0x24) = r76;
                    Num r81 = sqrt(r72 * r72 + r76 * r76 + r77 * r77);
                    f32(frame.sp + 0x28) = r77;
                    if (!(0.001f < r81)) {
                        f32(frame.sp + 0x30) = 1.0f;
                        i32(frame.sp + 0x34) = 0;
                        i32(frame.sp + 0x38) = 0;
                        i32(frame.sp + 0x3C) = 0;
                        f32(frame.sp + 0x40) = 1.0f;
                        i32(frame.sp + 0x44) = 0;
                        i32(frame.sp + 0x48) = 0;
                        i32(frame.sp + 0x4C) = 0;
                        f32(frame.sp + 0x50) = 1.0f;
                    } else {
                        int32_t v84 = v27;
                        Num r87 = -f32(v29 + 0xC) / r81;
                        Num r88 = r77 * r87;
                        Num r89 = r72 * r87;
                        Num r90 = r76 * r87;
                        f32(frame.sp + 0x38) = r88;
                        f32(frame.sp + 0x30) = r89;
                        f32(frame.sp + 0x34) = r90;
                        if (i32(frame.sp + 0xA0) != v27) {
                            Num r100 = f32(v27 + 4);
                            Num r101 = f32(v27 + 8);
                            Num r102 = f32(v27);
                            f32(frame.sp + 0x60) = r100 * r88 - r101 * r90;
                            f32(frame.sp + 0x64) = r101 * r89 - r102 * r88;
                            f32(frame.sp + 0x68) = r102 * r90 - r100 * r89;
                        } else {
                            Num r91 = f32(v27 + 4);
                            Num r92 = f32(frame.sp + 0x60);
                            Num r93 = f32(v27 + 8);
                            f32(frame.sp + 0x60) = r91 * r88 - r93 * r90;
                            f32(frame.sp + 0x64) = r93 * r89 - r92 * r88;
                            f32(frame.sp + 0x68) = r92 * r90 - r91 * r89;
                        }
                        Num r109 = f32(frame.sp + 0x60);
                        Num r110 = f32(frame.sp + 0x64);
                        Num r111 = f32(frame.sp + 0x68);
                        Num r118 = sqrt(r109 * r109 + r110 * r110 + r111 * r111);
                        if (!(0.0001f < r118)) {
                            v134 = frame.sp + 0x70;
                            f32(frame.sp + 0x70) = 1.0f;
                            i32(frame.sp + 0x74) = 0;
                            i32(frame.sp + 0x78) = 0;
                            i32(frame.sp + 0x7C) = 0;
                            f32(v134 + 0x10) = 1.0f;
                            i32(frame.sp + 0x84) = 0;
                            i32(frame.sp + 0x88) = 0;
                            i32(frame.sp + 0x8C) = 0;
                            f32(v134 + 0x20) = 1.0f;
                        } else {
                            Num r121 = 1.0f / r118;
                            Num r122 = r121 * r111;
                            Num r123 = r121 * r110;
                            Num r124 = r121 * r109;
                            Num r127 = call_f(f_0039BD68, 0x1E4264, r118);
                            Num r132 = call_f(f_0039BB28, 0x1E4270, r118);
                            Num r133 = 1.0f - r132;
                            v134 = frame.sp + 0x70;
                            Num r137 = r133 * r124;
                            Num r140 = r137 * r122;
                            Num r141 = r133 * r123 * r122;
                            Num r142 = r127 * r124;
                            Num r143 = r127 * r122;
                            Num r146 = r137 * r123;
                            Num r147 = r127 * r123;
                            f32(frame.sp + 0x8C) = r141 - r142;
                            f32(frame.sp + 0x7C) = r146 - r143;
                            f32(frame.sp + 0x88) = r140 + r147;
                            f32(frame.sp + 0x90) = r133 * (r122 * r122) + r132;
                            f32(frame.sp + 0x70) = r133 * (r124 * r124) + r132;
                            f32(frame.sp + 0x80) = r133 * (r123 * r123) + r132;
                            f32(frame.sp + 0x74) = r146 + r143;
                            f32(frame.sp + 0x78) = r140 - r147;
                            f32(frame.sp + 0x84) = r141 + r142;
                        }
                        if (frame.sp + 0x30 != v84) {
                            Num r204 = f32(v84 + 0x18);
                            Num r205 = f32(v84);
                            Num r206 = f32(v84 + 0xC);
                            Num r210 = f32(v84 + 4);
                            f32(frame.sp + 0x30) = r205 * f32(frame.sp + 0x70) + r206 * f32(v134 + 4) + r204 * f32(v134 + 8);
                            Num r217 = f32(v84 + 0x10);
                            Num r221 = f32(v84 + 0x1C);
                            f32(frame.sp + 0x3C) = r205 * f32(v134 + 0xC) + r206 * f32(v134 + 0x10) + r204 * f32(v134 + 0x14);
                            Num r225 = f32(v84 + 0x20);
                            Num r229 = f32(v84 + 8);
                            f32(frame.sp + 0x48) = r205 * f32(v134 + 0x18) + r206 * f32(v134 + 0x1C) + r204 * f32(v134 + 0x20);
                            Num r233 = f32(v84 + 0x14);
                            f32(frame.sp + 0x34) = r210 * f32(frame.sp + 0x70) + r217 * f32(v134 + 4) + r221 * f32(v134 + 8);
                            f32(frame.sp + 0x40) = r210 * f32(v134 + 0xC) + r217 * f32(v134 + 0x10) + r221 * f32(v134 + 0x14);
                            f32(frame.sp + 0x4C) = r210 * f32(v134 + 0x18) + r217 * f32(v134 + 0x1C) + r221 * f32(v134 + 0x20);
                            f32(frame.sp + 0x38) = r229 * f32(frame.sp + 0x70) + r233 * f32(v134 + 4) + r225 * f32(v134 + 8);
                            f32(frame.sp + 0x44) = r229 * f32(v134 + 0xC) + r233 * f32(v134 + 0x10) + r225 * f32(v134 + 0x14);
                            f32(frame.sp + 0x50) = r229 * f32(v134 + 0x18) + r233 * f32(v134 + 0x1C) + r225 * f32(v134 + 0x20);
                        } else {
                            Num r159 = f32(frame.sp + 0x30);
                            Num r160 = f32(v134 + 4);
                            Num r161 = f32(v134 + 8);
                            Num r162 = f32(v134 + 0xC);
                            Num r163 = f32(v134 + 0x10);
                            Num r164 = f32(v134 + 0x14);
                            Num r165 = f32(frame.sp + 0x70);
                            Num r166 = f32(frame.sp + 0x3C);
                            Num r167 = f32(frame.sp + 0x48);
                            Num r168 = f32(v134 + 0x20);
                            Num r172 = f32(v134 + 0x18);
                            Num r176 = f32(v134 + 0x1C);
                            Num r180 = f32(frame.sp + 0x34);
                            Num r181 = f32(frame.sp + 0x40);
                            Num r182 = f32(frame.sp + 0x4C);
                            Num r183 = f32(frame.sp + 0x38);
                            Num r187 = f32(frame.sp + 0x44);
                            Num r191 = f32(frame.sp + 0x50);
                            f32(frame.sp + 0x30) = r159 * r165 + r166 * r160 + r167 * r161;
                            f32(frame.sp + 0x50) = r183 * r172 + r187 * r176 + r191 * r168;
                            f32(frame.sp + 0x3C) = r159 * r162 + r166 * r163 + r167 * r164;
                            f32(frame.sp + 0x48) = r159 * r172 + r166 * r176 + r167 * r168;
                            f32(frame.sp + 0x34) = r180 * r165 + r181 * r160 + r182 * r161;
                            f32(frame.sp + 0x40) = r180 * r162 + r181 * r163 + r182 * r164;
                            f32(frame.sp + 0x4C) = r180 * r172 + r181 * r176 + r182 * r168;
                            f32(frame.sp + 0x38) = r183 * r165 + r187 * r160 + r191 * r161;
                            f32(frame.sp + 0x44) = r183 * r162 + r187 * r163 + r191 * r164;
                        }
                    }
                    v21 = u64(frame.sp + 0x38);
                    uint64_t v268 = u64(frame.sp + 0x40);
                    uint64_t v269 = u64(frame.sp + 0x48);
                    u64(v25) = u64(frame.sp + 0x30);
                    u64(v25 + 8) = v21;
                    u64(v25 + 0x10) = v268;
                    u64(v25 + 0x18) = v269;
                    i32(v25 + 0x20) = i32(frame.sp + 0x50);
                    int32_t v272 = i32(frame.sp + 8);
                    u64(v25 + 0x24) = u64(frame.sp);
                    i32(v25 + 0x2C) = v272;
                } else {
                    int32_t v49 = i32(self + 0x1C) + v34 * 0xC;
                    int32_t v51 = i32(v49 + 8);
                    u64(v25 + 0x24) = u64(v49);
                    i32(v25 + 0x2C) = v51;
                    uint64_t v53 = u64(v27 + 8);
                    v21 = u64(v27 + 0x10);
                    uint64_t v54 = u64(v27 + 0x18);
                    u64(v25) = u64(v27);
                    u64(v25 + 8) = v53;
                    u64(v25 + 0x10) = v21;
                    u64(v25 + 0x18) = v54;
                    i32(v25 + 0x20) = i32(v27 + 0x20);
                }
            } else {
                uint64_t v36 = u64(v27 + 8);
                uint64_t v37 = u64(v27 + 0x10);
                uint64_t v38 = u64(v27 + 0x18);
                u64(v25) = u64(v27);
                u64(v25 + 8) = v36;
                u64(v25 + 0x10) = v37;
                u64(v25 + 0x18) = v38;
                uint64_t v40 = u64(v27 + 0x28);
                u64(v25 + 0x20) = u64(v27 + 0x20);
                u64(v25 + 0x28) = v40;
            }
            v25 += 0x30;
            v27 += 0x38;
            --v30;
            v29 += 0x10;
            if (v30 == 0) break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(001E3F88, kDiffNoResult)
