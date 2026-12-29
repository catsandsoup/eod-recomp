// Collision shapes and how they meet the ground, each other and a car.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_00132548(void), f_00132638(void), f_00134D60(void), f_00134DD0(void);
void f_00138EC8(void), f_00139380(void), f_00139388(void), f_001741C0(void), f_0017B708(void), f_0017B918(void), f_0017D338(void);
void f_0017D770(void), f_0017D860(void), f_00187168(void), f_00187210(void), f_00187708(void), f_00189380(void), f_00189648(void);
void f_00189D08(void), f_0018A068(void), f_0018A608(void), f_0018A988(void), f_00198D10(void), f_001992C0(void), f_00199478(void);
void f_0019A030(void), f_0019A1C0(void), f_0019A5A0(void), f_0019AF60(void), f_0019B320(void), f_0019B790(void), f_0019B958(void);
void f_0019BB70(void), f_0019BEF0(void), f_0019C110(void), f_0019C458(void), f_0019E080(void), f_0019E368(void), f_0019EB60(void);
void f_001A03A0(void), f_001A0518(void), f_001A05B0(void), f_001A06D0(void), f_001A0BC8(void), f_001A15C8(void), f_001A15F0(void);
void f_001A1880(void), f_001A18E8(void), f_001A1A68(void), f_001A1B10(void), f_001A1C18(void), f_001A1CB0(void), f_001A1DA0(void);
void f_001A1EC8(void), f_001A1F58(void), f_001A1F88(void), f_001A2450(void), f_001A29A8(void), f_001BC968(void), f_001BDEB0(void);
void f_001DE580(void), f_001E06E8(void), f_001E3750(void), f_001E6AA0(void), f_00207FA0(void), f_002122F8(void), f_002126C0(void);
void f_002CE248(void), f_00331DF0(void), f_00331E48(void), f_0039BD68(void), f_0039C750(void), f_003A5FD0(void), f_003A7648(void);
}

using namespace decomp_lang;

static void decomp_00198D10(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    Num r257;
    int32_t v5;
    Num r7;
    Num r10;
    Num r11;
    Num r12;
    Num r14;
    Num r16;
    Num r23;
    Num r24;
    Num r25;
    Num r29;
    Num r30;
    Num r31;
    int32_t v36;
    int32_t v38;
    Num r40;
    int32_t v44;
    Num r46;
    Num r51;
    Num r54;
    Num r57;
    Num r64;
    Num r65;
    Num r69;
    Num r73;
    Num r74;
    Num r75;
    Num r79;
    Num r80;
    Num r84;
    Num r85;
    int32_t v104;
    int32_t v105;
    Num r106;
    int32_t i;
    int32_t v108;
    int32_t v113;
    int32_t v114;
    Num r115;
    Num r116;
    Num r117;
    Num r130;
    int32_t v134;
    int32_t v136;
    int32_t v141;
    int32_t v145;
    int32_t v148;
    Num r152;
    Num r156;
    Num r157;
    Num r158;
    Num r159;
    Num r160;
    Num r164;
    Num r165;
    Num r169;
    Num r170;
    Num r171;
    Num r175;
    Num r177;
    Num r179;
    Num r184;
    int32_t j;
    Num r191;
    int32_t v195;
    Num r197;
    Num r204;
    Num r217;
    Num r218;
    Num r219;
    Num r222;
    Num r229;
    Num r235;
    Num r237;
    Num r238;
    Num r240;
    Num r241;
    Num r242;
    Num r243;
    Num r244;
    Num r248;
    Num r249;
    int32_t v255;
    v5 = i32(b + 4);
    r7 = f32(self);
    r10 = f32(self + 8);
    r11 = r7 - f32(v5 + 0x24);
    r12 = f32(self + 4);
    f32(frame.sp) = r11;
    r14 = r12 - f32(v5 + 0x28);
    f32(frame.sp + 4) = r14;
    r16 = r10 - f32(v5 + 0x2C);
    f32(frame.sp + 8) = r16;
    r23 = f32(v5 + 0xC);
    r24 = f32(v5 + 0x14);
    r25 = f32(v5 + 0x10);
    r29 = f32(v5 + 0x18);
    r30 = f32(v5 + 0x20);
    r31 = f32(v5 + 0x1C);
    f32(frame.sp) = r11 * f32(v5) + r14 * f32(v5 + 4) + r16 * f32(v5 + 8);
    f32(frame.sp + 4) = r11 * r23 + r14 * r25 + r16 * r24;
    f32(frame.sp + 8) = r11 * r29 + r14 * r31 + r16 * r30;
    v36 = i32(b + 0x28);
    u64(frame.sp + 0x10) = u64(b + 0x20);
    i32(frame.sp + 0x18) = v36;
    v38 = i32(b + 0x34);
    u64(frame.sp + 0x20) = u64(b + 0x2C);
    i32(frame.sp + 0x28) = v38;
    r40 = f32(frame.sp);
    v44 = 0;
    if (!(f32(frame.sp + 0x20) + x0 < r40)) {
        r46 = f32(frame.sp + 4);
        if (!(f32(frame.sp + 0x24) + x0 < r46)) {
            r51 = f32(frame.sp + 8);
            r54 = f32(frame.sp + 0x10);
            if (!(f32(frame.sp + 0x28) + x0 < r51)) {
                r57 = f32(frame.sp + 0x14);
                if (!(r40 < r54 - x0)) {
                    if (!(r46 < r57 - x0) && !(r51 < f32(frame.sp + 0x18) - x0)) {
                        r64 = f32(f + 8);
                        if (frame.sp + 0x10 != f) {
                            r84 = f32(f);
                            r85 = f32(f + 4);
                            f32(frame.sp + 0x10) = r84 * f32(v5) + r85 * f32(v5 + 4) + r64 * f32(v5 + 8);
                            f32(frame.sp + 0x14) = r84 * f32(v5 + 0xC) + r85 * f32(v5 + 0x10) + r64 * f32(v5 + 0x14);
                            f32(frame.sp + 0x18) = r84 * f32(v5 + 0x18) + r85 * f32(v5 + 0x1C) + r64 * f32(v5 + 0x20);
                        } else {
                            r65 = f32(f + 4);
                            r69 = f32(v5 + 0xC);
                            r73 = f32(v5 + 0x10);
                            r74 = f32(v5 + 0x14);
                            r75 = f32(v5 + 0x18);
                            r79 = f32(v5 + 0x1C);
                            r80 = f32(v5 + 0x20);
                            f32(frame.sp + 0x10) = r54 * f32(v5) + r65 * f32(v5 + 4) + r64 * f32(v5 + 8);
                            f32(frame.sp + 0x14) = r54 * r69 + r65 * r73 + r64 * r74;
                            f32(frame.sp + 0x18) = r54 * r75 + r65 * r79 + r64 * r80;
                        }
                        v104 = i32(b + 0x98);
                        v105 = i32(b + 0xB8);
                        r106 = 0.0f;
                        i = 0;
                        v108 = 0;
                        if (v104 > 0) {
                            v113 = b + 0x38;
                            v114 = frame.sp + 0x30;
                            for (;;) {
                                r115 = f32(v113);
                                r116 = f32(v113 + 4);
                                r117 = f32(v113 + 8);
                                r130 = r40 * r115 + r46 * r116 + r51 * r117 - f32(v113 + 0xC) + abs(f32(frame.sp + 0x10) * r115 + f32(frame.sp + 0x14) * r116 + f32(frame.sp + 0x18) * r117);
                                ++i;
                                if (0.001f <= r130) {
                                    v114 += 0x10;
                                    v134 = i32(v113 + 8);
                                    u64(v114 - 0x10) = u64(v113);
                                    i32(v114 - 8) = v134;
                                    ++v108;
                                    f32(v114 - 4) = r130;
                                    r106 += r130 * r130;
                                }
                                v113 += 0x10;
                                if (i >= v104) break;
                                r40 = f32(frame.sp);
                                r46 = f32(frame.sp + 4);
                                r51 = f32(frame.sp + 8);
                            }
                        }
                        v136 = v108 * 0x10;
                        if (v105 > 0) {
                            v141 = frame.sp + v136 + 0x30;
                            v145 = b + 0xA8;
                            v148 = v105;
                            for (;;) {
                                r152 = f32(frame.sp) - f32(v145 - 0xC);
                                r156 = f32(frame.sp + 4) - f32(v145 - 8);
                                r157 = f32(v145);
                                r158 = f32(v145 + 4);
                                r159 = f32(frame.sp + 8) - f32(v145 - 4);
                                r160 = f32(v145 + 8);
                                r164 = f32(v145 + 0xC);
                                r165 = -(r152 * r157 + r156 * r158 + r159 * r160);
                                r169 = r159 + r160 * r165;
                                r170 = r152 + r157 * r165;
                                r171 = r156 + r158 * r165;
                                f32(frame.sp + 0xA8) = r169;
                                r175 = sqrt(r170 * r170 + r171 * r171 + r169 * r169);
                                f32(frame.sp + 0xA0) = r170;
                                f32(frame.sp + 0xA4) = r171;
                                r177 = r164 - r175;
                                if (0.01f < r175) {
                                    if (!(0.001f < r177)) {
                                        --v148;
                                        goto L199104;
                                    }
                                    r179 = -1.0f / r175;
                                    v141 += 0x10;
                                    ++v108;
                                    r106 += r177 * r177;
                                    f32(v141 - 0x10) = r170 * r179;
                                    f32(v141 - 0xC) = f32(frame.sp + 0xA4) * r179;
                                    r184 = f32(frame.sp + 0xA8);
                                    f32(v141 - 4) = r177;
                                    f32(v141 - 8) = r184 * r179;
                                }
                                --v148;
L199104:
                                v145 += 0x1C;
                                if (v148 == 0) break;
                            }
                        }
                        j = 0;
                        if (v108 != 0) {
                            u64(frame.sp + 0xA0) = u64(frame.sp);
                            i32(frame.sp + 0xA8) = i32(frame.sp + 8);
                            r191 = 1.0f / r106;
                            if (v108 > 0) {
                                for (;;) {
                                    v195 = frame.sp + j * 0x10 + 0x30;
                                    r197 = f32(v195 + 0xC);
                                    ++j;
                                    r204 = -r197 * (r197 * r197 * r191);
                                    f32(frame.sp + 0xA0) = f32(frame.sp + 0xA0) + f32(v195) * r204;
                                    f32(frame.sp + 0xA4) = f32(frame.sp + 0xA4) + f32(v195 + 4) * r204;
                                    f32(frame.sp + 0xA8) = f32(frame.sp + 0xA8) + f32(v195 + 8) * r204;
                                    if (j >= v108) break;
                                }
                            }
                            r217 = f32(frame.sp + 0xA8);
                            r218 = f32(frame.sp + 0xA0);
                            r219 = f32(frame.sp + 0xA4);
                            r222 = r218 * f32(v5) + r219 * f32(v5 + 0xC) + r217 * f32(v5 + 0x18);
                            f32(frame.sp + 0xB0) = r222;
                            r229 = r218 * f32(v5 + 4) + r219 * f32(v5 + 0x10) + r217 * f32(v5 + 0x1C);
                            f32(frame.sp + 0xB4) = r229;
                            r235 = r218 * f32(v5 + 8) + r219 * f32(v5 + 0x14) + r217 * f32(v5 + 0x20);
                            f32(frame.sp + 0xB8) = r235;
                            r237 = r222 + f32(v5 + 0x24);
                            f32(frame.sp + 0xB0) = r237;
                            r238 = r237 - r7;
                            r240 = r229 + f32(v5 + 0x28);
                            f32(frame.sp + 0xB4) = r240;
                            r241 = r240 - r12;
                            r242 = f32(v5 + 0x2C);
                            f32(frame.sp + 0xC0) = r238;
                            r243 = r235 + r242;
                            f32(frame.sp + 0xC4) = r241;
                            r244 = r243 - r10;
                            f32(frame.sp + 0xB8) = r243;
                            r248 = sqrt(r238 * r238 + r241 * r241 + r244 * r244);
                            f32(frame.sp + 0xC8) = r244;
                            r249 = x0 - r248;
                            f32(d) = r249;
                            if (0.0f < r249) {
                                v44 = 1;
                                v255 = i32(frame.sp + 0xB8);
                                u64(c) = u64(frame.sp + 0xB0);
                                i32(c + 8) = v255;
                                r257 = -1.0f / r248;
                                f32(e + 8) = r244 * r257;
                                f32(e) = r238 * r257;
                                f32(e + 4) = r241 * r257;
                                return ret(v44);
                            }
                        }
                        v44 = 0;
                    }
                }
            }
        }
    }
    return ret(v44);
}
DECOMP_PORT(00198D10, 0)

static void decomp_001992C0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r36;
    int32_t v22 = i32(d);
    int32_t v23 = i32(e);
    if (v22 == 0) {
        i32(frame.sp + 0x20) = 0;
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x28) = 0;
    } else {
        call(f_0017D770, 0x199318, v22, frame.sp + 0x20, b);
    }
    if (v23 == 0) {
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        r36 = f32(frame.sp + 0x30);
    } else {
        call(f_0017D770, 0x199340, v23, frame.sp + 0x30, b);
        r36 = f32(frame.sp + 0x30);
    }
    Num r39 = f32(frame.sp + 0x20) - r36;
    Num r43 = f32(frame.sp + 0x24) - f32(frame.sp + 0x34);
    Num r44 = f32(c + 8);
    Num r45 = f32(c);
    Num r46 = f32(frame.sp + 0x28) - f32(frame.sp + 0x38);
    Num r47 = f32(c + 4);
    Num r50 = r45 * r39 + r47 * r43 + r44 * r46;
    Num r51 = f32(d + 0xC);
    Num r52 = r44 * r50;
    Num r53 = f32(e + 0xC);
    Num r54 = r45 * r50;
    Num r57 = r47 * r50;
    Num r60 = r46 - r52;
    f32(frame.sp + 8) = r52;
    Num r61 = r39 - r54;
    f32(frame.sp) = r54;
    Num r62 = r43 - r57;
    f32(frame.sp + 4) = r57;
    f32(frame.sp + 0x18) = r60;
    Num r64 = r60 * -1000.0f;
    f32(frame.sp + 0x10) = r61;
    Num r65 = r61 * -1000.0f;
    f32(frame.sp + 0x14) = r62;
    Num r66 = r62 * -1000.0f;
    Num r71 = sqrt(r65 * r65 + r66 * r66 + r64 * r64);
    f32(frame.sp + 0x40) = r65;
    f32(frame.sp + 0x44) = r66;
    Num r72 = x0 * ((r51 + r53) * 0.5f);
    f32(frame.sp + 0x48) = r64;
    if (r72 < r71) {
        Num r74 = r72 / r71;
        f32(frame.sp + 0x48) = r64 * r74;
        f32(frame.sp + 0x40) = r65 * r74;
        f32(frame.sp + 0x44) = r66 * r74;
    }
    uint64_t v78 = u64(frame.sp + 0x40);
    int32_t v79 = i32(frame.sp + 0x48);
    u64(self) = v78;
    i32(self + 8) = v79;
    return ret(v78);
}
DECOMP_PORT(001992C0, kDiffNoResult)

static void decomp_00199478(void) {
    Frame frame(0x260);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v14;
    int32_t v528;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v37;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v558;
    int32_t v47;
    int32_t v559;
    int32_t v52;
    int32_t v55;
    Num r60;
    Num r62;
    Num r80;
    Num r83;
    Num r88;
    Num r90;
    Num r91;
    Num r92;
    Num r112;
    Num r115;
    Num r116;
    Num r117;
    Num r139;
    Num r142;
    Num r146;
    Num r147;
    Num r148;
    Num r149;
    Num r150;
    Num r154;
    Num r155;
    Num r156;
    Num r158;
    Num r162;
    Num r171;
    Num r194;
    Num r196;
    Num r198;
    Num r199;
    Num r201;
    Num r203;
    Num r211;
    Num r212;
    Num r213;
    Num r217;
    Num r220;
    Num r228;
    Num r229;
    Num r230;
    Num r231;
    Num r233;
    Num r247;
    Num r248;
    Num r249;
    Num r265;
    Num r266;
    Num r267;
    Num r268;
    Num r271;
    Num r272;
    Num r281;
    Num r282;
    Num r283;
    Num r299;
    Num r300;
    Num r302;
    Num r303;
    Num r306;
    Num r309;
    Num r317;
    Num r321;
    Num r322;
    Num r326;
    Num r332;
    Num r355;
    Num r356;
    Num r357;
    Num r358;
    Num r359;
    Num r363;
    Num r367;
    Num r377;
    Num r378;
    Num r379;
    Num r380;
    Num r382;
    Num r384;
    Num r386;
    Num r412;
    Num r413;
    Num r416;
    Num r425;
    Num r426;
    Num r427;
    Num r443;
    Num r445;
    Num r447;
    Num r448;
    Num r451;
    Num r454;
    Num r456;
    Num r457;
    Num r458;
    Num r459;
    Num r461;
    Num r465;
    Num r466;
    Num r480;
    Num r500;
    int32_t v506;
    v14 = c;
    v28 = i32(self + 4);
    v29 = i32(self);
    v30 = i32(self + 0x18);
    v32 = i32(b + 4);
    v33 = i32(b);
    v34 = i32(b + 0x18);
    i32(frame.sp + 0x190) = f;
    if (v29 != 0) {
        v37 = v33;
        if (v34 >= 0x3E8) {
            v39 = self;
            v40 = i32(i32(self + 0x1C) + 0x1C);
            v41 = frame.sp;
            i32(frame.sp) = 0;
            goto L199540;
        }
    }
    if (v33 != 0) {
        v34 = v30;
        if (v30 >= 0x3E8) {
            v39 = b;
            c = v14;
            v40 = i32(i32(b + 0x1C) + 0x1C);
            v37 = v29;
            i32(frame.sp) = 0;
            v41 = frame.sp;
            goto L199540;
        }
    }
    v52 = i32(v14 + 8);
    u64(frame.sp) = u64(v14);
    i32(frame.sp + 8) = v52;
    v55 = i32(v14 + 8);
    u64(frame.sp + 0x10) = u64(v14);
    i32(frame.sp + 0x18) = v55;
    r60 = f32(v14 + 4);
    r62 = f32(v32 + 0x28);
    r80 = r60 + max(-0.3048f, min(f32(v28 + 0x28) - r60, 0.3048f)) * 0.8f;
    f32(frame.sp + 4) = r80;
    f32(frame.sp + 0x14) = r60 + max(-0.3048f, min(r62 - r60, 0.3048f)) * 0.8f;
    if (!(abs(x1) <= 1.1920929e-07f)) {
        r88 = 1.0f - x1;
        r90 = f32(frame.sp) * r88;
        r91 = f32(frame.sp + 8) * r88;
        r92 = r80 * r88;
        f32(frame.sp) = r90;
        f32(frame.sp + 8) = r91;
        f32(frame.sp + 4) = r92;
        f32(frame.sp) = r90 + f32(v28 + 0x24) * x1;
        f32(frame.sp + 4) = r92 + f32(v28 + 0x28) * x1;
        f32(frame.sp + 8) = r91 + f32(v28 + 0x2C) * x1;
        r83 = abs(x2);
    } else {
        r83 = abs(x2);
    }
    if (!(r83 <= 1.1920929e-07f)) {
        r112 = 1.0f - x2;
        r115 = f32(frame.sp + 0x10) * r112;
        r116 = f32(frame.sp + 0x18) * r112;
        r117 = f32(frame.sp + 0x14) * r112;
        f32(frame.sp + 0x10) = r115;
        f32(frame.sp + 0x18) = r116;
        f32(frame.sp + 0x14) = r117;
        f32(frame.sp + 0x10) = r115 + f32(v32 + 0x24) * x2;
        f32(frame.sp + 0x14) = r117 + f32(v32 + 0x28) * x2;
        f32(frame.sp + 0x18) = r116 + f32(v32 + 0x2C) * x2;
    }
    if (v29 == 0) {
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
    } else {
        call(f_0017D770, 0x1996FC, v29, frame.sp + 0x30, v14);
    }
    if (v33 == 0) {
        i32(frame.sp + 0x40) = 0;
        i32(frame.sp + 0x44) = 0;
        i32(frame.sp + 0x48) = 0;
        r139 = f32(frame.sp + 0x40);
    } else {
        call(f_0017D770, 0x199724, v33, frame.sp + 0x40, v14);
        r139 = f32(frame.sp + 0x40);
    }
    r142 = f32(frame.sp + 0x30) - r139;
    r146 = f32(frame.sp + 0x34) - f32(frame.sp + 0x44);
    r147 = f32(d);
    r148 = f32(d + 4);
    r149 = f32(frame.sp + 0x38) - f32(frame.sp + 0x48);
    r150 = f32(d + 8);
    r154 = r142 * r147 + r146 * r148 + r149 * r150;
    r155 = f32(self + 8);
    r156 = f32(b + 8);
    f32(frame.sp + 0x50) = r142;
    r158 = max(r156, r155);
    f32(frame.sp + 0x54) = r146;
    f32(frame.sp + 0x58) = r149;
    if (0.0f < r154) r158 *= 0.8f;
    r162 = x0 * r158;
    if (22250.0f < r162) r162 = 22250.0f;
    f32(frame.sp + 0x60) = 0.0f;
    r171 = r162 * 0.5f;
    f32(frame.sp + 0x64) = 0.0f;
    f32(frame.sp + 0x68) = 0.0f;
    f32(frame.sp + 0x28) = r150 * r171;
    f32(frame.sp + 0x20) = r147 * r171;
    f32(frame.sp + 0x24) = r148 * r171;
    call(f_001992C0, 0x199820, frame.sp + 0x60, v14, d, self, b, r162);
    r194 = f32(v14);
    r196 = f32(v14 + 4);
    f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + f32(frame.sp + 0x60);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x64);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x68);
    r198 = f32(v14 + 8);
    r199 = r194 - f32(v28 + 0x24);
    f32(frame.sp + 0x70) = r199;
    r201 = r196 - f32(v28 + 0x28);
    f32(frame.sp + 0x74) = r201;
    r203 = r198 - f32(v28 + 0x2C);
    f32(frame.sp + 0x78) = r203;
    f32(frame.sp + 0x80) = r194 - f32(v32 + 0x24);
    f32(frame.sp + 0x84) = r196 - f32(v32 + 0x28);
    f32(frame.sp + 0x88) = r198 - f32(v32 + 0x2C);
    if (!(r154 < 0.0f)) {
        v506 = frame.sp + 0x10;
        v528 = i32(self + 0x1C);
    } else {
        r211 = f32(d + 8);
        if (frame.sp + 0xA0 != d) {
            r213 = f32(d + 4);
            r220 = f32(d);
            f32(frame.sp + 0xA0) = r201 * r211 - r203 * r213;
            f32(frame.sp + 0xA4) = r203 * r220 - r199 * r211;
            f32(frame.sp + 0xA8) = r199 * r213 - r201 * r220;
        } else {
            r212 = f32(frame.sp + 0xA0);
            r213 = f32(d + 4);
            r217 = r201 * r211 - r203 * r213;
            f32(frame.sp + 0xA4) = r203 * r212 - r199 * r211;
            r220 = r217;
            f32(frame.sp + 0xA8) = r199 * r213 - r201 * r212;
            f32(frame.sp + 0xA0) = r217;
        }
        r228 = f32(frame.sp + 0x84);
        if (frame.sp + 0xB0 != d) {
            r231 = f32(frame.sp + 0x88);
            r230 = f32(frame.sp + 0x80);
            r233 = r230 * r213 - r228 * r220;
            f32(frame.sp + 0xB0) = r228 * r211 - r231 * r213;
            f32(frame.sp + 0xB4) = r231 * r220 - r230 * r211;
        } else {
            r229 = f32(frame.sp + 0xB0);
            r230 = f32(frame.sp + 0x80);
            r231 = f32(frame.sp + 0x88);
            r233 = r230 * r213 - r228 * r229;
            f32(frame.sp + 0xB0) = r228 * r211 - r231 * r213;
            f32(frame.sp + 0xB4) = r231 * r229 - r230 * r211;
        }
        f32(frame.sp + 0xB8) = r233;
        if (v29 == 0) {
            i32(frame.sp + 0xC0) = 0;
            i32(frame.sp + 0xC4) = 0;
            i32(frame.sp + 0xC8) = 0;
        } else {
            r247 = f32(frame.sp + 0xA0);
            r248 = f32(frame.sp + 0xA4);
            r249 = f32(frame.sp + 0xA8);
            f32(frame.sp + 0xC0) = r247 * f32(v29 + 0x134) + r248 * f32(v29 + 0x140) + r249 * f32(v29 + 0x14C);
            f32(frame.sp + 0xC4) = r247 * f32(v29 + 0x138) + r248 * f32(v29 + 0x144) + r249 * f32(v29 + 0x150);
            f32(frame.sp + 0xC8) = r247 * f32(v29 + 0x13C) + r248 * f32(v29 + 0x148) + r249 * f32(v29 + 0x154);
        }
        r265 = f32(frame.sp + 0xC4);
        r266 = f32(frame.sp + 0x78);
        r267 = f32(frame.sp + 0xC8);
        r268 = f32(frame.sp + 0x74);
        r271 = f32(frame.sp + 0x70);
        r272 = f32(frame.sp + 0xC0);
        f32(frame.sp + 0xE0) = r265 * r266 - r267 * r268;
        f32(frame.sp + 0xE4) = r267 * r271 - r272 * r266;
        f32(frame.sp + 0xE8) = r272 * r268 - r265 * r271;
        if (v33 == 0) {
            i32(frame.sp + 0xD0) = 0;
            i32(frame.sp + 0xD4) = 0;
            i32(frame.sp + 0xD8) = 0;
        } else {
            r281 = f32(frame.sp + 0xB0);
            r282 = f32(frame.sp + 0xB4);
            r283 = f32(frame.sp + 0xB8);
            f32(frame.sp + 0xD0) = r281 * f32(v33 + 0x134) + r282 * f32(v33 + 0x140) + r283 * f32(v33 + 0x14C);
            f32(frame.sp + 0xD4) = r281 * f32(v33 + 0x138) + r282 * f32(v33 + 0x144) + r283 * f32(v33 + 0x150);
            f32(frame.sp + 0xD8) = r281 * f32(v33 + 0x13C) + r282 * f32(v33 + 0x148) + r283 * f32(v33 + 0x154);
        }
        r299 = f32(frame.sp + 0xD4);
        r300 = f32(frame.sp + 0xD8);
        r302 = r299 * r231 - r300 * r228;
        r303 = f32(frame.sp + 0xD0);
        r306 = r303 * r228 - r299 * r230;
        r309 = r300 * r230 - r303 * r231;
        f32(frame.sp + 0xF0) = r302;
        f32(frame.sp + 0xF4) = r309;
        f32(frame.sp + 0x90) = f32(frame.sp + 0xE0) + r302;
        f32(frame.sp + 0x94) = f32(frame.sp + 0xE4) + r309;
        f32(frame.sp + 0x98) = f32(frame.sp + 0xE8) + r306;
        f32(frame.sp + 0xF8) = r306;
        if (v29 == 0) {
            r317 = 0.0f;
        } else {
            r317 = 1.0f / f32(v29 + 0xC0);
        }
        if (v33 == 0) {
            r321 = 0.0f;
        } else {
            r321 = 1.0f / f32(v33 + 0xC0);
        }
        r322 = -r154;
        r326 = 0.0f;
        if (r322 < 8.888889f) r326 = 0.2f;
        r332 = r317 + r321;
        r355 = f32(frame.sp + 0x50) + r220 * r322;
        r356 = f32(b + 0xC);
        r357 = f32(frame.sp + 0x58) + r211 * r322;
        r358 = f32(self + 0xC);
        r359 = f32(frame.sp + 0x54) + r213 * r322;
        r363 = -(r326 + 1.0f) * (f32(frame.sp + 0x50) * r220 + f32(frame.sp + 0x54) * r213 + f32(frame.sp + 0x58) * r211) / (r332 + (r220 * f32(frame.sp + 0x90) + r213 * f32(frame.sp + 0x94) + r211 * f32(frame.sp + 0x98)));
        r367 = sqrt(r355 * r355 + r359 * r359 + r357 * r357);
        f32(frame.sp + 0x110) = r355;
        f32(frame.sp + 0x114) = r359;
        f32(frame.sp + 0x118) = r357;
        f32(frame.sp + 0x100) = r220 * r363;
        f32(frame.sp + 0x104) = r213 * r363;
        f32(frame.sp + 0x108) = r211 * r363;
        if (0.05f < r367) {
            r377 = 1.0f / max(0.05f, r367);
            r378 = r357 * r377;
            r379 = r355 * r377;
            r380 = r359 * r377;
            r382 = r266 * r379 - r271 * r378;
            r384 = r268 * r378 - r266 * r380;
            r386 = r271 * r380 - r268 * r379;
            f32(frame.sp + 0x144) = r231 * r379 - r230 * r378;
            f32(frame.sp + 0x140) = r228 * r378 - r231 * r380;
            f32(frame.sp + 0x148) = r230 * r380 - r228 * r379;
            f32(frame.sp + 0x110) = r379;
            f32(frame.sp + 0x114) = r380;
            f32(frame.sp + 0x118) = r378;
            f32(frame.sp + 0x130) = r384;
            f32(frame.sp + 0x134) = r382;
            f32(frame.sp + 0x138) = r386;
            if (v29 == 0) {
                i32(frame.sp + 0x150) = 0;
                i32(frame.sp + 0x154) = 0;
                i32(frame.sp + 0x158) = 0;
            } else {
                f32(frame.sp + 0x150) = r384 * f32(v29 + 0x134) + r382 * f32(v29 + 0x140) + r386 * f32(v29 + 0x14C);
                f32(frame.sp + 0x154) = r384 * f32(v29 + 0x138) + r382 * f32(v29 + 0x144) + r386 * f32(v29 + 0x150);
                f32(frame.sp + 0x158) = r384 * f32(v29 + 0x13C) + r382 * f32(v29 + 0x148) + r386 * f32(v29 + 0x154);
            }
            r412 = f32(frame.sp + 0x154);
            r413 = f32(frame.sp + 0x158);
            r416 = f32(frame.sp + 0x150);
            f32(frame.sp + 0x170) = r412 * r266 - r413 * r268;
            f32(frame.sp + 0x174) = r413 * r271 - r416 * r266;
            f32(frame.sp + 0x178) = r416 * r268 - r412 * r271;
            if (v33 == 0) {
                i32(frame.sp + 0x160) = 0;
                i32(frame.sp + 0x164) = 0;
                i32(frame.sp + 0x168) = 0;
            } else {
                r425 = f32(frame.sp + 0x140);
                r426 = f32(frame.sp + 0x144);
                r427 = f32(frame.sp + 0x148);
                f32(frame.sp + 0x160) = r425 * f32(v33 + 0x134) + r426 * f32(v33 + 0x140) + r427 * f32(v33 + 0x14C);
                f32(frame.sp + 0x164) = r425 * f32(v33 + 0x138) + r426 * f32(v33 + 0x144) + r427 * f32(v33 + 0x150);
                f32(frame.sp + 0x168) = r425 * f32(v33 + 0x13C) + r426 * f32(v33 + 0x148) + r427 * f32(v33 + 0x154);
            }
            r443 = f32(frame.sp + 0x164);
            r445 = f32(frame.sp + 0x168);
            r447 = r443 * r231 - r445 * r228;
            r448 = f32(frame.sp + 0x160);
            r451 = r448 * r228 - r443 * r230;
            r454 = r445 * r230 - r448 * r231;
            r456 = f32(frame.sp + 0x170) + r447;
            r457 = f32(frame.sp + 0x174) + r454;
            f32(frame.sp + 0x180) = r447;
            r458 = f32(frame.sp + 0x178) + r451;
            f32(frame.sp + 0x188) = r451;
            f32(frame.sp + 0x120) = r456;
            r459 = abs(r363 * ((r358 + r356) * 0.5f));
            f32(frame.sp + 0x124) = r457;
            f32(frame.sp + 0x128) = r458;
            f32(frame.sp + 0x184) = r454;
            r461 = f32(frame.sp + 0x110);
            r465 = f32(frame.sp + 0x114);
            r466 = f32(frame.sp + 0x118);
            r480 = max(-r459, min(-(f32(frame.sp + 0x50) * r461 + f32(frame.sp + 0x54) * r465 + f32(frame.sp + 0x58) * r466) / (r332 + (r461 * r456 + r465 * r457 + r466 * r458)), r459));
            f32(frame.sp + 0x108) = f32(frame.sp + 0x108) + r466 * r480;
            f32(frame.sp + 0x100) = f32(frame.sp + 0x100) + r461 * r480;
            f32(frame.sp + 0x104) = f32(frame.sp + 0x104) + r465 * r480;
        }
        if (v29 == 0) {
            r500 = f32(frame.sp + 0x100);
        } else {
            call(f_0017B918, 0x199ECC, v29, self, frame.sp + 0x100, frame.sp, i32(b + 0x18), v14, v33, Num(1.0f));
            r500 = f32(frame.sp + 0x100);
        }
        f32(frame.sp + 0x100) = -r500;
        f32(frame.sp + 0x104) = -f32(frame.sp + 0x104);
        f32(frame.sp + 0x108) = -f32(frame.sp + 0x108);
        if (v33 == 0) {
            v506 = frame.sp + 0x10;
        } else {
            v506 = frame.sp + 0x10;
            call(f_0017B918, 0x199F28, v33, b, frame.sp + 0x100, v506, i32(self + 0x18), v14, v29, Num(1.0f));
        }
        if (e == 0) {
            call(f_001BC968, 0x199F78, self, b, v14, frame.sp + 0x100, d, i32(b + 0x18));
            v528 = i32(self + 0x1C);
        } else {
            call(f_001BC968, 0x199F54, e, i32(frame.sp + 0x190), v14, frame.sp + 0x100, d, i32(b + 0x18));
            v528 = i32(self + 0x1C);
        }
    }
    call_at(i32(v528 + 0x1C), 0x199FA8, self, frame.sp + 0x20, frame.sp, i32(b + 0x18), v33);
    v558 = i32(self + 0x18);
    v559 = i32(i32(b + 0x1C) + 0x1C);
    f32(frame.sp + 0x20) = -f32(frame.sp + 0x20);
    f32(frame.sp + 0x24) = -f32(frame.sp + 0x24);
    f32(frame.sp + 0x28) = -f32(frame.sp + 0x28);
    v47 = call_at(v559, 0x199FEC, b, frame.sp + 0x20, v506, v558, v29);
    return ret(v47);
L199540:
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    v47 = call_at(v40, 0x19954C, v39, v41, c, v34, v37, f, x0, x1, x2);
    return ret(v47);
}
DECOMP_PORT(00199478, kDiffNoResult)

static void decomp_0019A1C0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v90;
    int32_t v6 = i32(self + 4);
    if (frame.sp + 0x10 != self + 0x24) {
        Num r28 = f32(self + 0x2C);
        Num r29 = f32(self + 0x24);
        Num r30 = f32(self + 0x28);
        f32(frame.sp + 0x10) = r29 * f32(v6) + r30 * f32(v6 + 0xC) + r28 * f32(v6 + 0x18);
        f32(frame.sp + 0x14) = r29 * f32(v6 + 4) + r30 * f32(v6 + 0x10) + r28 * f32(v6 + 0x1C);
        f32(frame.sp + 0x18) = r29 * f32(v6 + 8) + r30 * f32(v6 + 0x14) + r28 * f32(v6 + 0x20);
    } else {
        Num r7 = f32(self + 0x2C);
        Num r8 = f32(self + 0x24);
        Num r9 = f32(self + 0x28);
        Num r13 = f32(v6 + 8);
        Num r17 = f32(v6 + 0x14);
        Num r18 = f32(v6 + 0x20);
        Num r19 = f32(v6 + 4);
        Num r23 = f32(v6 + 0x10);
        Num r24 = f32(v6 + 0x1C);
        f32(frame.sp + 0x10) = r8 * f32(v6) + r9 * f32(v6 + 0xC) + r7 * f32(v6 + 0x18);
        f32(frame.sp + 0x14) = r8 * r19 + r9 * r23 + r7 * r24;
        f32(frame.sp + 0x18) = r8 * r13 + r9 * r17 + r7 * r18;
    }
    int32_t v53 = i32(b + 4);
    Num r54 = f32(frame.sp + 0x10) + f32(v6 + 0x24);
    Num r55 = f32(b + 0x24);
    f32(frame.sp + 0x10) = r54;
    Num r60 = f32(frame.sp + 0x14) + f32(v6 + 0x28);
    f32(frame.sp + 0x14) = r60;
    Num r62 = f32(frame.sp + 0x18) + f32(v6 + 0x2C);
    f32(frame.sp + 0x18) = r62;
    Num r64 = r54 - f32(v53 + 0x24);
    f32(frame.sp) = r64;
    Num r66 = r60 - f32(v53 + 0x28);
    f32(frame.sp + 4) = r66;
    Num r68 = r62 - f32(v53 + 0x2C);
    f32(frame.sp + 8) = r68;
    Num r74 = r64 * f32(v53 + 0x18) + r66 * f32(v53 + 0x1C) + r68 * f32(v53 + 0x20);
    Num r81 = r64 * f32(v53) + r66 * f32(v53 + 4) + r68 * f32(v53 + 8);
    Num r87 = r64 * f32(v53 + 0xC) + r66 * f32(v53 + 0x10) + r68 * f32(v53 + 0x14);
    f32(frame.sp) = r81;
    f32(frame.sp + 4) = r87;
    f32(frame.sp + 8) = r74;
    if (!(r74 < r55)) {
        v90 = 0;
    } else {
        v90 = 0;
        if (-r55 < r74) {
            Num r96 = sqrt(r81 * r81 + r87 * r87);
            if (abs(r96) <= 1.1920929e-07f) {
                v90 = 0;
            } else {
                int32_t v99 = v90 != 0;
                v90 = 0;
                if (v99 == 0) {
                    Num r100 = f32(b + 0x20);
                    Num r104 = r100 - r96 + f32(self + 0x20);
                    if (0.0f < r104) {
                        int32_t v109 = i32(self + 0x38);
                        u64(frame.sp + 0x20) = u64(self + 0x30);
                        i32(frame.sp + 0x28) = v109;
                        uint64_t v110 = u64(v53 + 0x24);
                        int32_t v111 = i32(v53 + 0x2C);
                        u64(frame.sp + 0x30) = v110;
                        i32(frame.sp + 0x38) = v111;
                        u64(frame.sp + 0x40) = u64(frame.sp);
                        i32(frame.sp + 0x48) = i32(frame.sp + 8);
                        Num r115 = (r100 - r104) / r96;
                        Num r122 = f32(frame.sp + 8);
                        f32(frame.sp + 0x48) = r122;
                        Num r125 = f32(frame.sp + 0x44) * r115;
                        Num r126 = f32(frame.sp + 0x40) * r115;
                        f32(frame.sp + 0x44) = r125;
                        f32(frame.sp + 0x40) = r126;
                        Num r132 = r126 * f32(v53) + r125 * f32(v53 + 0xC) + r122 * f32(v53 + 0x18);
                        f32(frame.sp + 0x50) = r132;
                        Num r138 = r126 * f32(v53 + 4) + r125 * f32(v53 + 0x10) + r122 * f32(v53 + 0x1C);
                        f32(frame.sp + 0x54) = r138;
                        Num r144 = r126 * f32(v53 + 8) + r125 * f32(v53 + 0x14) + r122 * f32(v53 + 0x20);
                        f32(frame.sp + 0x58) = r144;
                        f32(frame.sp + 0x50) = r132 + f32(v53 + 0x24);
                        f32(frame.sp + 0x54) = r138 + f32(v53 + 0x28);
                        f32(frame.sp + 0x58) = r144 + f32(v53 + 0x2C);
                        int32_t v152 = i32(frame.sp + 8);
                        u64(frame.sp + 0x70) = u64(frame.sp);
                        i32(frame.sp + 0x78) = v152;
                        Num r153 = f32(frame.sp + 0x70);
                        Num r154 = f32(frame.sp + 0x74);
                        Num r158 = rsqrt(1.0f, r153 * r153 + r154 * r154 + 0.0f * 0.0f);
                        Num r159 = r153 * r158;
                        Num r160 = r154 * r158;
                        f32(frame.sp + 0x70) = r159;
                        f32(frame.sp + 0x74) = r160;
                        f32(frame.sp + 0x78) = 0.0f;
                        f32(frame.sp + 0x60) = r159 * f32(v53) + r160 * f32(v53 + 0xC) + 0.0f * f32(v53 + 0x18);
                        f32(frame.sp + 0x64) = r159 * f32(v53 + 4) + r160 * f32(v53 + 0x10) + 0.0f * f32(v53 + 0x1C);
                        f32(frame.sp + 0x68) = r159 * f32(v53 + 8) + r160 * f32(v53 + 0x14) + 0.0f * f32(v53 + 0x20);
                        u64(frame.sp + 0x80) = u64(frame.sp + 0x60);
                        i32(frame.sp + 0x88) = i32(frame.sp + 0x68);
                        call(f_00199478, 0x19A584, self, b, frame.sp + 0x50, frame.sp + 0x80, 0, 0, v152, v110, r104, Num(0.0f), Num(0.0f));
                        v90 = 1;
                    }
                }
            }
        }
    }
    return ret(v90);
}
DECOMP_PORT(0019A1C0, 0)

static void decomp_0019A5A0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r258;
    Num r259;
    Num r260;
    Num r265;
    Num r267;
    Num r268;
    int32_t v13;
    Num r18;
    Num r19;
    Num r20;
    Num r22;
    Num r24;
    Num r27;
    int32_t v29;
    Num r285;
    Num r32;
    Num r288;
    Num r34;
    Num r35;
    Num r289;
    Num r290;
    Num r39;
    Num r40;
    Num r41;
    Num r45;
    Num r46;
    Num r47;
    Num r51;
    Num r52;
    Num r53;
    Num r320;
    Num r324;
    Num r325;
    Num r329;
    Num r76;
    Num r78;
    Num r337;
    Num r82;
    Num r339;
    Num r342;
    Num r343;
    Num r89;
    Num r90;
    Num r91;
    int32_t v347;
    int32_t v348;
    Num r96;
    uint64_t v353;
    int32_t v99;
    int32_t v356;
    uint64_t v101;
    uint64_t v102;
    uint64_t v103;
    int32_t v357;
    uint64_t v105;
    int32_t v359;
    Num r107;
    Num r108;
    Num r109;
    int32_t v370;
    int32_t v382;
    Num r127;
    Num r128;
    Num r129;
    Num r130;
    int32_t v158;
    int32_t v159;
    Num r165;
    Num r166;
    Num r167;
    Num r169;
    Num r171;
    Num r427;
    Num r174;
    Num r431;
    Num r432;
    int32_t v184;
    int32_t v188;
    Num r194;
    Num r198;
    Num r199;
    Num r200;
    Num r202;
    Num r205;
    int32_t v207;
    Num r209;
    Num r210;
    Num r217;
    Num r232;
    Num r237;
    Num r239;
    Num r243;
    Num r244;
    Num r246;
    Num r248;
    Num r250;
    Num r251;
    Num r252;
    Num r253;
    Num r254;
    if (c != 0) {
        v13 = i32(b + 4);
        v29 = v13;
        if (frame.sp != c) {
            r51 = f32(c);
            r52 = f32(c + 4);
            r53 = f32(c + 8);
            f32(frame.sp) = r51 * f32(v13) + r52 * f32(v13 + 0xC) + r53 * f32(v13 + 0x18);
            f32(frame.sp + 4) = r51 * f32(v13 + 4) + r52 * f32(v13 + 0x10) + r53 * f32(v13 + 0x1C);
            f32(frame.sp + 8) = r51 * f32(v13 + 8) + r52 * f32(v13 + 0x14) + r53 * f32(v13 + 0x20);
        } else {
            r32 = f32(frame.sp);
            r34 = f32(frame.sp + 4);
            r35 = f32(frame.sp + 8);
            r39 = f32(v13 + 4);
            r40 = f32(v13 + 0x1C);
            r41 = f32(v13 + 0x10);
            r45 = f32(v13 + 8);
            r46 = f32(v13 + 0x14);
            r47 = f32(v13 + 0x20);
            f32(frame.sp) = r32 * f32(v13) + r34 * f32(v13 + 0xC) + r35 * f32(v13 + 0x18);
            f32(frame.sp + 4) = r32 * r39 + r34 * r41 + r35 * r40;
            f32(frame.sp + 8) = r32 * r45 + r34 * r46 + r35 * r47;
        }
        r76 = f32(self + 0x38);
        r78 = f32(self + 0x30);
        f32(frame.sp) = f32(frame.sp) + f32(v29 + 0x24);
        r82 = f32(self + 0x34);
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v29 + 0x28);
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v29 + 0x2C);
        r89 = r76 - f32(frame.sp + 8);
        r90 = r78 - f32(frame.sp);
        r91 = r82 - f32(frame.sp + 4);
        f32(frame.sp + 0x18) = r89;
        r27 = r90 * r90 + r91 * r91 + r89 * r89;
        f32(frame.sp + 0x10) = r90;
        f32(frame.sp + 0x14) = r91;
    } else {
        v13 = i32(b + 4);
        r18 = f32(self + 0x34);
        r19 = f32(self + 0x30) - f32(v13 + 0x24);
        r20 = f32(self + 0x38);
        f32(frame.sp) = r19;
        r22 = r18 - f32(v13 + 0x28);
        f32(frame.sp + 4) = r22;
        r24 = r20 - f32(v13 + 0x2C);
        r27 = r19 * r19 + r22 * r22 + r24 * r24;
        f32(frame.sp + 8) = r24;
    }
    r96 = f32(b + 0x2C) + f32(self + 0x20);
    v99 = 0;
    if (!(r96 * r96 < r27)) {
        v101 = u64(v13 + 8);
        v102 = u64(v13 + 0x10);
        v103 = u64(v13 + 0x18);
        u64(frame.sp + 0x20) = u64(v13);
        u64(frame.sp + 0x28) = v101;
        u64(frame.sp + 0x30) = v102;
        u64(frame.sp + 0x38) = v103;
        v105 = u64(v13 + 0x28);
        u64(frame.sp + 0x40) = u64(v13 + 0x20);
        u64(frame.sp + 0x48) = v105;
        if (c != 0) {
            if (frame.sp != c) {
                r128 = f32(c + 8);
                r129 = f32(c);
                r130 = f32(c + 4);
                f32(frame.sp) = r129 * f32(frame.sp + 0x20) + r130 * f32(frame.sp + 0x2C) + r128 * f32(frame.sp + 0x38);
                f32(frame.sp + 4) = r129 * f32(frame.sp + 0x24) + r130 * f32(frame.sp + 0x30) + r128 * f32(frame.sp + 0x3C);
                r127 = r129 * f32(frame.sp + 0x28) + r130 * f32(frame.sp + 0x34) + r128 * f32(frame.sp + 0x40);
            } else {
                r107 = f32(frame.sp);
                r108 = f32(frame.sp + 4);
                r109 = f32(frame.sp + 8);
                r127 = r107 * f32(frame.sp + 0x28) + r108 * f32(frame.sp + 0x34) + r109 * f32(frame.sp + 0x40);
                f32(frame.sp) = r107 * f32(frame.sp + 0x20) + r108 * f32(frame.sp + 0x2C) + r109 * f32(frame.sp + 0x38);
                f32(frame.sp + 4) = r107 * f32(frame.sp + 0x24) + r108 * f32(frame.sp + 0x30) + r109 * f32(frame.sp + 0x3C);
            }
            f32(frame.sp + 8) = r127;
            f32(frame.sp + 0x44) = f32(frame.sp + 0x44) + f32(frame.sp);
            f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(frame.sp + 4);
            f32(frame.sp + 0x4C) = f32(frame.sp + 0x4C) + f32(frame.sp + 8);
        }
        v158 = i32(self + 0x38);
        u64(frame.sp + 0x50) = u64(self + 0x30);
        i32(frame.sp + 0x58) = v158;
        v159 = 0;
        r165 = f32(frame.sp + 0x54) - f32(frame.sp + 0x48);
        r166 = f32(frame.sp + 0x44);
        r167 = f32(frame.sp + 0x58) - f32(frame.sp + 0x4C);
        r169 = f32(frame.sp + 0x50) - r166;
        r171 = f32(frame.sp + 0x20);
        r174 = r169 * r171 + r165 * f32(frame.sp + 0x24) + r167 * f32(frame.sp + 0x28);
        v184 = i32(self);
        f32(frame.sp + 0x14) = r169 * f32(frame.sp + 0x2C) + r165 * f32(frame.sp + 0x30) + r167 * f32(frame.sp + 0x34);
        f32(frame.sp + 0x18) = r169 * f32(frame.sp + 0x38) + r165 * f32(frame.sp + 0x3C) + r167 * f32(frame.sp + 0x40);
        v188 = i32(b);
        f32(frame.sp + 0x10) = r174;
        if (d == 0) {
            r194 = f32(b + 0x24);
        } else {
            r194 = f32(b + 0x24);
            if (!(0.0f < r174 * f32(d))) {
                r198 = f32(frame.sp + 0x14);
                if (!(r194 < abs(f32(d + 4)))) goto L19A9F0;
                r199 = f32(b + 0x20);
                goto L19A9C0;
            }
        }
        r199 = f32(b + 0x20);
L19A9C0:
        r200 = f32(frame.sp + 0x10);
        if (r199 < r200) {
            f32(frame.sp + 0x10) = r199;
        } else {
            r202 = -r199;
            if (!(r200 < r202)) {
                v159 = 1;
            } else {
                f32(frame.sp + 0x10) = r202;
            }
        }
        r198 = f32(frame.sp + 0x14);
L19A9F0:
        if (!(r194 < r198)) {
            r205 = -r194;
            if (!(r198 < r205)) {
                v159 |= 2;
            } else {
                f32(frame.sp + 0x14) = r205;
            }
        } else {
            f32(frame.sp + 0x14) = r194;
        }
        v207 = i32(b + 0x30);
        r209 = f32(frame.sp + 0x18);
        if ((v207 & 1) == 0) {
            r210 = f32(b + 0x28);
        } else {
            r210 = f32(b + 0x28);
            v99 = 0;
            if (r210 < r209) return ret(v99);
        }
        if ((v207 & 2) != 0) {
            v99 = 0;
            if (r209 < -r210) return ret(v99);
        }
        if (!(r210 < r209)) {
            r217 = -r210;
            if (!(r209 < r217)) {
                v159 |= 4;
            } else {
                f32(frame.sp + 0x18) = r217;
            }
        } else {
            f32(frame.sp + 0x18) = r210;
        }
        if (v159 != 7) {
            r285 = f32(frame.sp + 0x38);
        } else {
            if (v184 == 0) {
                i32(frame.sp + 0x60) = 0;
                i32(frame.sp + 0x64) = 0;
                i32(frame.sp + 0x68) = 0;
            } else {
                call(f_0017D770, 0x19AAB8, v184, frame.sp + 0x60, frame.sp + 0x50);
            }
            if (v188 == 0) {
                i32(frame.sp + 0x70) = 0;
                i32(frame.sp + 0x74) = 0;
                i32(frame.sp + 0x78) = 0;
                r232 = f32(frame.sp + 0x70);
            } else {
                call(f_0017D770, 0x19AAE0, v188, frame.sp + 0x70, frame.sp + 0x50);
                r232 = f32(frame.sp + 0x70);
            }
            r237 = f32(frame.sp + 0x60) - r232;
            r239 = f32(frame.sp + 0x64) - f32(frame.sp + 0x74);
            r243 = f32(frame.sp + 0x68) - f32(frame.sp + 0x78);
            r244 = f32(frame.sp + 0x50);
            r246 = f32(frame.sp + 0x54);
            r248 = f32(frame.sp + 0x58);
            r166 = f32(frame.sp + 0x44);
            r250 = f32(frame.sp + 0x48);
            r251 = r244 + r237 * 0.0016683352f;
            r252 = f32(frame.sp + 0x4C);
            r253 = r246 + r239 * 0.0016683352f;
            r254 = r248 + r243 * 0.0016683352f;
            r258 = r166 - r244;
            f32(frame.sp + 0x80) = r237;
            r259 = r250 - r246;
            f32(frame.sp + 0x84) = r239;
            r260 = r252 - r248;
            f32(frame.sp + 0x88) = r243;
            f32(frame.sp + 0x90) = r251;
            f32(frame.sp + 0x94) = r253;
            f32(frame.sp + 0x98) = r254;
            f32(frame.sp + 0xA0) = r258;
            f32(frame.sp + 0xA4) = r259;
            f32(frame.sp + 0xA8) = r260;
            if (!(0.001f < r258 * r237 + r259 * r239 + r260 * r243)) {
                r171 = f32(frame.sp + 0x20);
            } else {
                r265 = r253 - r250;
                r267 = r254 - r252;
                r171 = f32(frame.sp + 0x20);
                r268 = r251 - r166;
                f32(frame.sp + 0x10) = r268 * r171 + r265 * f32(frame.sp + 0x24) + r267 * f32(frame.sp + 0x28);
                f32(frame.sp + 0x14) = r268 * f32(frame.sp + 0x2C) + r265 * f32(frame.sp + 0x30) + r267 * f32(frame.sp + 0x34);
                f32(frame.sp + 0x18) = r268 * f32(frame.sp + 0x38) + r265 * f32(frame.sp + 0x3C) + r267 * f32(frame.sp + 0x40);
            }
            r285 = f32(frame.sp + 0x38);
        }
        r288 = f32(frame.sp + 0x14);
        r289 = f32(frame.sp + 0x18);
        r290 = f32(frame.sp + 0x10);
        f32(frame.sp) = r290 * r171 + r288 * f32(frame.sp + 0x2C) + r289 * r285;
        f32(frame.sp + 4) = r290 * f32(frame.sp + 0x24) + r288 * f32(frame.sp + 0x30) + r289 * f32(frame.sp + 0x3C);
        f32(frame.sp + 8) = r290 * f32(frame.sp + 0x28) + r288 * f32(frame.sp + 0x34) + r289 * f32(frame.sp + 0x40);
        f32(frame.sp) = f32(frame.sp) + r166;
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(frame.sp + 0x48);
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(frame.sp + 0x4C);
        r320 = f32(frame.sp) - f32(frame.sp + 0x50);
        r324 = f32(frame.sp + 4) - f32(frame.sp + 0x54);
        f32(frame.sp + 0x60) = r320;
        r325 = f32(frame.sp + 8) - f32(frame.sp + 0x58);
        f32(frame.sp + 0x64) = r324;
        r329 = sqrt(r320 * r320 + r324 * r324 + r325 * r325);
        f32(frame.sp + 0x68) = r325;
        if (!(r329 < 0.05f)) {
            r337 = f32(self + 0x20) - r329 + 0.2f;
            r339 = 0.0f;
            if (0.0f < r337) {
                r342 = r339;
                r343 = -1.0f / r329;
                f32(frame.sp + 0x78) = r325 * r343;
                f32(frame.sp + 0x70) = r320 * r343;
                f32(frame.sp + 0x74) = r324 * r343;
                if (v188 != 0) {
                    if (v184 == 0) {
                        r431 = f32(frame.sp + 0x70);
                        goto L19AEF0;
                    }
                    v347 = i32(b + 0x14);
                    v348 = i32(self + 0x14);
                    v353 = (((uint64_t)(int64_t)~(v347 ^ v348) >> 1) & 2) | 1;
                    v356 = (v347 & v353) != 0;
                    v357 = (v348 & v353) != 0;
                    if (v356 != 0) {
                        v359 = i32(v184 + 0xC);
                        if (v359 != 0x41434152) {
                            if ((uint32_t)0x41434152 < (uint32_t)v359) {
                                if (v359 != 0x4E434152 && v359 != 0x50434152) goto L19ADDC;
                            } else if (v359 != 0x434152) goto L19ADDC;
                        }
                        v370 = v184 + 0x7C;
                        goto L19AE48;
                    }
L19ADDC:
                    if (v357 == 0 || v188 == 0) goto L19AEBC;
                    v382 = i32(v188 + 0xC);
                    if (v382 != 0x41434152) {
                        if ((uint32_t)0x41434152 < (uint32_t)v382) {
                            if (v382 != 0x4E434152 && v382 != 0x50434152) goto L19AEBC;
                        } else if (v382 != 0x434152) goto L19AEBC;
                    }
                    v370 = v184 + 0x7C;
L19AE48:
                    r427 = f32(0x3CE7B0) * max(0.0f, min((f32(v184 + 0x7C) * f32(v188 + 0x7C) + f32(v370 + 4) * f32(v188 + 0x80) + f32(v370 + 8) * f32(v188 + 0x84) - 0.5f) * 2.8f, 1.0f));
                    if (v357 != 0) r339 = r427;
                    if (v356 != 0) r342 = r427;
                }
L19AEBC:
                r432 = r339;
                if (v184 != 0) {
                    call(f_00199478, 0x19AEE4, self, b, frame.sp, frame.sp + 0x70, 0, 0, r337, r432, r342);
                    v99 = 1;
                    return ret(v99);
                }
                r431 = f32(frame.sp + 0x70);
L19AEF0:
                f32(frame.sp + 0x70) = -r431;
                f32(frame.sp + 0x74) = -f32(frame.sp + 0x74);
                f32(frame.sp + 0x78) = -f32(frame.sp + 0x78);
                call(f_00199478, 0x19AF30, b, self, frame.sp, frame.sp + 0x70, 0, 0, r337, r342, r339);
                v99 = 1;
                return ret(v99);
            }
        }
        v99 = 0;
    }
    return ret(v99);
}
DECOMP_PORT(0019A5A0, 0)

static void decomp_0019AF60(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r132;
    int32_t v6;
    Num r134;
    Num r135;
    Num r9;
    Num r136;
    Num r11;
    Num r12;
    Num r137;
    Num r16;
    Num r17;
    Num r18;
    Num r144;
    Num r22;
    Num r23;
    Num r24;
    Num r150;
    Num r28;
    Num r29;
    Num r30;
    Num r156;
    Num r52;
    int32_t v184;
    int32_t v57;
    Num r60;
    Num r62;
    Num r63;
    Num r69;
    Num r72;
    Num r74;
    Num r80;
    Num r87;
    Num r93;
    Num r100;
    Num r103;
    Num r107;
    Num r110;
    Num r116;
    Num r118;
    Num r124;
    Num r125;
    Num r126;
    v6 = i32(self + 4);
    if (frame.sp != self + 0x24) {
        r28 = f32(self + 0x2C);
        r29 = f32(self + 0x24);
        r30 = f32(self + 0x28);
        f32(frame.sp) = r29 * f32(v6) + r30 * f32(v6 + 0xC) + r28 * f32(v6 + 0x18);
        f32(frame.sp + 4) = r29 * f32(v6 + 4) + r30 * f32(v6 + 0x10) + r28 * f32(v6 + 0x1C);
        f32(frame.sp + 8) = r29 * f32(v6 + 8) + r30 * f32(v6 + 0x14) + r28 * f32(v6 + 0x20);
    } else {
        r9 = f32(frame.sp);
        r11 = f32(frame.sp + 4);
        r12 = f32(frame.sp + 8);
        r16 = f32(v6 + 4);
        r17 = f32(v6 + 0x1C);
        r18 = f32(v6 + 0x10);
        r22 = f32(v6 + 8);
        r23 = f32(v6 + 0x14);
        r24 = f32(v6 + 0x20);
        f32(frame.sp) = r9 * f32(v6) + r11 * f32(v6 + 0xC) + r12 * f32(v6 + 0x18);
        f32(frame.sp + 4) = r9 * r16 + r11 * r18 + r12 * r17;
        f32(frame.sp + 8) = r9 * r22 + r11 * r23 + r12 * r24;
    }
    r52 = f32(self + 0x20);
    v57 = i32(b + 4);
    f32(frame.sp) = f32(frame.sp) + f32(v6 + 0x24);
    r60 = f32(b + 0x24);
    r62 = f32(b + 0x20);
    r63 = r52 + r60;
    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v6 + 0x28);
    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v6 + 0x2C);
    r69 = f32(frame.sp) - f32(v57 + 0x24);
    f32(frame.sp + 0x10) = r69;
    r72 = f32(frame.sp + 4) - f32(v57 + 0x28);
    f32(frame.sp + 0x14) = r72;
    r74 = f32(frame.sp + 8) - f32(v57 + 0x2C);
    f32(frame.sp + 0x18) = r74;
    r80 = r69 * f32(v57 + 0x18) + r72 * f32(v57 + 0x1C) + r74 * f32(v57 + 0x20);
    r87 = r69 * f32(v57) + r72 * f32(v57 + 4) + r74 * f32(v57 + 8);
    r93 = r69 * f32(v57 + 0xC) + r72 * f32(v57 + 0x10) + r74 * f32(v57 + 0x14);
    f32(frame.sp + 0x10) = r87;
    f32(frame.sp + 0x14) = r93;
    f32(frame.sp + 0x18) = r80;
    if (!(r80 < r63)) {
        v184 = 0;
    } else {
        if (!(-r63 < r80)) {
            v184 = 0;
        } else {
            r100 = sqrt(r87 * r87 + r93 * r93);
            r103 = r63 - abs(r100 - r62);
            if (!(0.0f < r103)) {
                v184 = 0;
            } else {
                if (!(r62 + r60 < r100)) {
                    if (!(r100 < r62 - r60)) {
                        u64(frame.sp + 0x20) = u64(frame.sp + 0x10);
                        i32(frame.sp + 0x28) = i32(frame.sp + 0x18);
                        goto L19B1C0;
                    }
                    r107 = r100 + r52;
                } else {
                    r107 = r100 - r52;
                }
                r110 = r107 / r100;
                f32(frame.sp + 0x28) = r80 * r110;
                f32(frame.sp + 0x20) = r87 * r110;
                f32(frame.sp + 0x24) = r93 * r110;
L19B1C0:
                r116 = f32(frame.sp + 0x20);
                r118 = f32(frame.sp + 0x24);
                r124 = f32(frame.sp + 0x18);
                r125 = f32(frame.sp + 0x10) - r116;
                r126 = f32(frame.sp + 0x14) - r118;
                i32(frame.sp + 0x28) = 0;
                r132 = rsqrt(1.0f, r125 * r125 + r126 * r126 + r124 * r124);
                r134 = r125 * r132;
                r135 = f32(frame.sp + 0x28);
                r136 = r126 * r132;
                f32(frame.sp + 0x28) = r124;
                r137 = r124 * r132;
                f32(frame.sp + 0x30) = r134;
                f32(frame.sp + 0x34) = r136;
                f32(frame.sp + 0x38) = r137;
                r144 = r116 * f32(v57) + r118 * f32(v57 + 0xC) + r124 * f32(v57 + 0x18);
                f32(frame.sp + 0x40) = r144;
                r150 = r116 * f32(v57 + 4) + r118 * f32(v57 + 0x10) + r124 * f32(v57 + 0x1C);
                f32(frame.sp + 0x44) = r150;
                r156 = r116 * f32(v57 + 8) + r118 * f32(v57 + 0x14) + r124 * f32(v57 + 0x20);
                f32(frame.sp + 0x48) = r156;
                f32(frame.sp + 0x40) = r144 + f32(v57 + 0x24);
                f32(frame.sp + 0x44) = r150 + f32(v57 + 0x28);
                f32(frame.sp + 0x48) = r156 + f32(v57 + 0x2C);
                f32(frame.sp + 0x50) = r134 * f32(v57) + r136 * f32(v57 + 0xC) + r137 * f32(v57 + 0x18);
                f32(frame.sp + 0x54) = r134 * f32(v57 + 4) + r136 * f32(v57 + 0x10) + r137 * f32(v57 + 0x1C);
                f32(frame.sp + 0x58) = r134 * f32(v57 + 8) + r136 * f32(v57 + 0x14) + r137 * f32(v57 + 0x20);
                call(f_00199478, 0x19B304, self, b, frame.sp + 0x40, frame.sp + 0x50, 0, 0, v57, r103, r135, r135);
                v184 = 1;
            }
        }
    }
    return ret(v184);
}
DECOMP_PORT(0019AF60, 0)

static void decomp_0019B320(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r60;
    Num r65;
    int32_t v73;
    Num r8 = f32(b + 0x24);
    int32_t v10 = i32(self + 4);
    Num r11 = f32(self + 0x24);
    int32_t v12 = i32(b + 4);
    int32_t v14 = i32(v10 + 0x2C);
    u64(frame.sp) = u64(v10 + 0x24);
    i32(frame.sp + 8) = v14;
    int32_t v16 = i32(v12 + 0x2C);
    u64(frame.sp + 0x10) = u64(v12 + 0x24);
    i32(frame.sp + 0x18) = v16;
    int32_t v18 = i32(v10 + 0x20);
    u64(frame.sp + 0x40) = u64(v10 + 0x18);
    i32(frame.sp + 0x48) = v18;
    int32_t v20 = i32(v12 + 0x20);
    u64(frame.sp + 0x50) = u64(v12 + 0x18);
    i32(frame.sp + 0x58) = v20;
    Num r21 = f32(frame.sp + 0x44);
    Num r22 = f32(frame.sp + 0x58);
    Num r23 = f32(frame.sp + 0x48);
    Num r24 = f32(frame.sp + 0x54);
    Num r25 = f32(frame.sp + 0x50);
    Num r27 = r21 * r22 - r23 * r24;
    Num r28 = f32(frame.sp + 0x40);
    Num r30 = r23 * r25 - r28 * r22;
    Num r32 = r28 * r24 - r21 * r25;
    Num r33 = f32(frame.sp + 0x10);
    Num r36 = r27 * r27 + r30 * r30 + r32 * r32;
    Num r37 = f32(frame.sp);
    Num r39 = f32(frame.sp + 0x14);
    Num r40 = f32(frame.sp + 4);
    Num r41 = r33 - r37;
    Num r42 = f32(frame.sp + 0x18);
    Num r43 = f32(frame.sp + 8);
    f32(frame.sp + 0x60) = r41;
    f32(frame.sp + 0x70) = r27;
    f32(frame.sp + 0x64) = r39 - r40;
    f32(frame.sp + 0x74) = r30;
    f32(frame.sp + 0x68) = r42 - r43;
    f32(frame.sp + 0x78) = r32;
    if (!(r36 < 0.1f)) {
        if (abs(r36) <= 1.1920929e-07f) {
            v73 = 0;
            return ret(v73);
        }
        f32(frame.sp + 0xA0) = r41;
        f32(frame.sp + 0xA4) = r25;
        f32(frame.sp + 0xA8) = f32(frame.sp + 0x70);
        f32(frame.sp + 0xAC) = f32(frame.sp + 0x64);
        f32(frame.sp + 0xB0) = f32(frame.sp + 0x54);
        f32(frame.sp + 0xB4) = f32(frame.sp + 0x74);
        f32(frame.sp + 0xB8) = f32(frame.sp + 0x68);
        f32(frame.sp + 0xBC) = f32(frame.sp + 0x58);
        f32(frame.sp + 0xC0) = f32(frame.sp + 0x78);
        Num r84 = f32(frame.sp + 0xBC);
        Num r85 = f32(frame.sp + 0xB0);
        Num r86 = f32(frame.sp + 0xC0);
        Num r87 = f32(frame.sp + 0xB4);
        Num r88 = f32(frame.sp + 0xB8);
        Num r90 = f32(frame.sp + 0xAC);
        Num r96 = f32(frame.sp + 0xA4);
        f32(frame.sp + 0xA4) = f32(frame.sp + 0x40);
        f32(frame.sp + 0xB0) = f32(frame.sp + 0x44);
        f32(frame.sp + 0xBC) = f32(frame.sp + 0x48);
        Num r109 = f32(frame.sp + 0xBC);
        Num r111 = f32(frame.sp + 0xB0);
        Num r112 = f32(frame.sp + 0xC0);
        Num r113 = f32(frame.sp + 0xB4);
        r65 = (f32(frame.sp + 0xA0) * (r85 * r86 - r87 * r84) + r96 * (r87 * r88 - r90 * r86) + f32(frame.sp + 0xA8) * (r90 * r84 - r85 * r88)) / r36;
        Num r114 = f32(frame.sp + 0xB8);
        Num r116 = f32(frame.sp + 0xAC);
        r60 = (f32(frame.sp + 0xA0) * (r111 * r112 - r113 * r109) + f32(frame.sp + 0xA4) * (r113 * r114 - r116 * r112) + f32(frame.sp + 0xA8) * (r116 * r109 - r111 * r114)) / r36;
    } else {
        Num r51 = (r37 + r33) * 0.5f;
        Num r52 = (r43 + r42) * 0.5f;
        Num r53 = (r40 + r39) * 0.5f;
        Num r54 = r51 - r33;
        f32(frame.sp + 0x80) = r51;
        Num r55 = r52 - r42;
        f32(frame.sp + 0x88) = r52;
        Num r56 = r53 - r39;
        f32(frame.sp + 0x84) = r53;
        f32(frame.sp + 0x90) = r54;
        r60 = r25 * r54 + r24 * r56 + r22 * r55;
        f32(frame.sp + 0x94) = r56;
        r65 = r28 * (r51 - r37) + r21 * (r53 - r40) + r23 * (r52 - r43);
        f32(frame.sp + 0x98) = r55;
    }
    v73 = 0;
    if (!(r65 < -r11) && !(r11 < r65) && !(r60 < -r8)) {
        Num r140 = f32(frame.sp + 0x44);
        if (!(r8 < r60)) {
            Num r150 = f32(frame.sp + 4) + r140 * r65;
            Num r154 = f32(frame.sp) + f32(frame.sp + 0x40) * r65;
            Num r156 = f32(frame.sp + 8) + f32(frame.sp + 0x48) * r65;
            Num r162 = f32(frame.sp + 0x14) + f32(frame.sp + 0x54) * r60;
            Num r163 = f32(frame.sp + 0x10) + f32(frame.sp + 0x50) * r60;
            Num r166 = f32(frame.sp + 0x18) + f32(frame.sp + 0x58) * r60;
            f32(frame.sp + 0x20) = r154;
            Num r167 = r162 - r150;
            f32(frame.sp + 0x24) = r150;
            Num r168 = r163 - r154;
            f32(frame.sp + 0x28) = r156;
            Num r169 = r166 - r156;
            f32(frame.sp + 0x30) = r163;
            f32(frame.sp + 0x34) = r162;
            Num r173 = sqrt(r168 * r168 + r167 * r167 + r169 * r169);
            f32(frame.sp + 0x38) = r166;
            f32(frame.sp + 0x80) = r168;
            f32(frame.sp + 0x84) = r167;
            f32(frame.sp + 0x88) = r169;
            if (!(abs(r173) <= 1.1920929e-07f)) {
                v73 = 0;
                Num r183 = f32(self + 0x20) + f32(b + 0x20) - r173;
                if (!(r183 < 0.0f)) {
                    Num r192 = -1.0f / r173;
                    f32(frame.sp + 0xE0) = (r154 + r163) * 0.5f;
                    f32(frame.sp + 0xE4) = (r150 + r162) * 0.5f;
                    f32(frame.sp + 0xE8) = (r156 + r166) * 0.5f;
                    f32(frame.sp + 0xF8) = r169 * r192;
                    f32(frame.sp + 0xF0) = r168 * r192;
                    f32(frame.sp + 0xF4) = r167 * r192;
                    call(f_00199478, 0x19B77C, self, b, frame.sp + 0xE0, frame.sp + 0xF0, 0, 0, r183, Num(0.0f), Num(0.0f), r156, r21, r41, r36, r11);
                    v73 = 1;
                }
            } else {
                v73 = 0;
            }
        }
    }
    return ret(v73);
}
DECOMP_PORT(0019B320, 0)

static void decomp_0019B790(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v44;
    int32_t v60;
    int32_t v12 = i32(self + 4);
    int32_t v13 = i32(b + 4);
    Num r17 = f32(self + 0x24);
    Num r19 = f32(v12 + 0x24) - f32(v13 + 0x24);
    Num r20 = f32(self + 0x20);
    Num r21 = f32(b + 0x20);
    Num r22 = f32(b + 0x24);
    f32(frame.sp) = r19;
    Num r27 = r20 + r17 + (r21 + r22);
    Num r28 = f32(v12 + 0x28) - f32(v13 + 0x28);
    f32(frame.sp + 4) = r28;
    Num r32 = f32(v12 + 0x2C) - f32(v13 + 0x2C);
    f32(frame.sp + 8) = r32;
    if (!(r19 * r19 + r28 * r28 + r32 * r32 < r27 * r27)) {
        v60 = 0;
    } else {
        int32_t v42 = call(f_0019B320, 0x19B838, b, self) != 0;
        if (v42 == 0) {
            int32_t v47 = call(f_0019A1C0, 0x19B858, b + 0x28, self);
            v44 = ((v42 | (v47 != 0)) != 0) | (call(f_0019A1C0, 0x19B86C, b + 0x78, self) != 0);
        } else {
            v44 = 1;
        }
        int32_t v59 = v44;
        v60 = 1;
        if (v59 == 0) {
            int32_t v67 = 1;
            if (call(f_0019A1C0, 0x19B894, self + 0x28, b) == 0) {
                int32_t v72 = call(f_0019A030, 0x19B8B0, self + 0x28, b + 0x28, 0, 0);
                v67 = (v72 != 0) | (call(f_0019A030, 0x19B8C8, self + 0x28, b + 0x78, 0, 0) != 0);
            }
            int32_t v84 = v59 | v67;
            v60 = 1;
            if (v84 == 0) {
                int32_t v91 = 1;
                if (call(f_0019A1C0, 0x19B8EC, self + 0x78, b) == 0) {
                    int32_t v96 = call(f_0019A030, 0x19B908, self + 0x78, b + 0x28, 0, 0);
                    v91 = (v96 != 0) | (call(f_0019A030, 0x19B920, self + 0x78, b + 0x78, 0, 0) != 0);
                }
                v60 = v84 | v91;
            }
        }
    }
    return ret(v60);
}
DECOMP_PORT(0019B790, 0)

static void decomp_0019B958(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r103;
    Num r1 = f32(self + 8);
    Num r5 = f32(d + 8);
    Num r8 = f32(self);
    Num r9 = f32(d);
    Num r11 = f32(self + 4);
    Num r12 = f32(d + 4);
    int32_t v16 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v16;
    f32(frame.sp + 0x10) = r9 - r8;
    f32(frame.sp + 0x18) = r5 - r1;
    Num r19 = f32(e);
    Num r20 = f32(e + 8);
    f32(frame.sp + 0x14) = r12 - r11;
    uint64_t v21 = u64(e);
    int32_t v22 = i32(e + 8);
    u64(frame.sp + 0x20) = v21;
    i32(frame.sp + 0x28) = v22;
    if (f32(frame.sp) * r19 + f32(frame.sp + 4) * f32(e + 4) + f32(frame.sp + 8) * r20 < 0.0f) {
        v21 = i32(frame.sp + 0x28);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x20);
        i32(frame.sp + 0x38) = v21;
        Num r35 = f32(frame.sp + 0x30);
        Num r36 = f32(frame.sp + 0x34);
        Num r39 = f32(frame.sp + 0x38);
        Num r43 = f32(frame.sp + 0x14);
        Num r44 = rsqrt(1.0f, r35 * r35 + r36 * r36 + r39 * r39);
        Num r45 = f32(frame.sp + 0x18);
        Num r46 = r39 * r44;
        Num r47 = f32(frame.sp + 0x10);
        Num r48 = r35 * r44;
        Num r51 = r36 * r44;
        Num r53 = r45 * r48 - r47 * r46;
        Num r56 = r43 * r46 - r45 * r51;
        Num r58 = r47 * r51 - r43 * r48;
        Num r62 = r56 * f32(c) + r53 * f32(c + 0xC) + r58 * f32(c + 0x18);
        Num r69 = r56 * f32(c + 4) + r53 * f32(c + 0x10) + r58 * f32(c + 0x1C);
        Num r72 = r62 * r43 - r69 * r47;
        Num r76 = r56 * f32(c + 8) + r53 * f32(c + 0x14) + r58 * f32(c + 0x20);
        Num r81 = r76 * r47 - r62 * r45;
        f32(frame.sp + 0x30) = r48;
        Num r83 = r69 * r45 - r76 * r43;
        f32(frame.sp + 0x34) = r51;
        f32(frame.sp + 0x38) = r46;
        Num r87 = 1.0f / x0 + (r48 * r83 + r51 * r81 + r46 * r72);
        f32(frame.sp + 0x40) = r56;
        f32(frame.sp + 0x44) = r53;
        f32(frame.sp + 0x48) = r58;
        f32(frame.sp + 0x50) = r62;
        f32(frame.sp + 0x54) = r69;
        f32(frame.sp + 0x58) = r76;
        f32(frame.sp + 0x60) = r83;
        f32(frame.sp + 0x64) = r81;
        f32(frame.sp + 0x68) = r72;
        if (1e-07f < abs(r87)) {
            r103 = min(-(x1 + 1.0f) * (f32(frame.sp) * r48 + f32(frame.sp + 4) * r51 + f32(frame.sp + 8) * r46) / r87, 100000.0f);
            return ret_f(r103, v21);
        }
    }
    r103 = 0.0f;
    return ret_f(r103, v21);
}
DECOMP_PORT(0019B958, kDiffFloatRet)

static void decomp_0019BB70(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v120;
    int32_t v13 = i32(b + 4);
    int32_t v14 = i32(self + 4);
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    uint64_t v18 = u64(v13 + 0x18);
    u64(frame.sp) = u64(v13);
    u64(frame.sp + 8) = v16;
    u64(frame.sp + 0x10) = v17;
    u64(frame.sp + 0x18) = v18;
    uint64_t v20 = u64(v13 + 0x28);
    u64(frame.sp + 0x20) = u64(v13 + 0x20);
    u64(frame.sp + 0x28) = v20;
    uint64_t v22 = u64(v14 + 8);
    uint64_t v23 = u64(v14 + 0x10);
    uint64_t v24 = u64(v14 + 0x18);
    u64(frame.sp + 0x30) = u64(v14);
    u64(frame.sp + 0x38) = v22;
    u64(frame.sp + 0x40) = v23;
    u64(frame.sp + 0x48) = v24;
    uint64_t v26 = u64(v14 + 0x28);
    u64(frame.sp + 0x50) = u64(v14 + 0x20);
    u64(frame.sp + 0x58) = v26;
    uint64_t v27 = u64(frame.sp + 0x54);
    u64(frame.sp + 0x60) = v27;
    i32(frame.sp + 0x68) = i32(frame.sp + 0x5C);
    Num r29 = f32(frame.sp + 0x24);
    Num r30 = f32(frame.sp + 0x64);
    Num r31 = f32(frame.sp + 0x68);
    Num r32 = f32(frame.sp + 0x60);
    Num r35 = r32 - r29;
    Num r36 = r30 - f32(frame.sp + 0x28);
    Num r37 = f32(frame.sp + 0x48);
    Num r38 = r31 - f32(frame.sp + 0x2C);
    Num r39 = f32(frame.sp + 0x4C);
    Num r40 = f32(frame.sp + 0x50);
    Num r41 = f32(self + 0x24);
    f32(frame.sp + 0x80) = r35;
    f32(frame.sp + 0x84) = r36;
    f32(frame.sp + 0x88) = r38;
    Num r48 = f32(frame.sp);
    Num r49 = max(-r41, min(-(r37 * r35 + r39 * r36 + r40 * r38), r41));
    Num r50 = f32(b + 0x20);
    Num r52 = f32(frame.sp + 4);
    Num r54 = f32(frame.sp + 8);
    Num r56 = f32(frame.sp + 0xC);
    Num r57 = r32 + r37 * r49;
    Num r58 = f32(frame.sp + 0x10);
    Num r59 = r31 + r40 * r49;
    Num r60 = f32(frame.sp + 0x14);
    Num r61 = r30 + r39 * r49;
    Num r62 = f32(frame.sp + 0x18);
    Num r63 = r57 - r29;
    Num r64 = f32(frame.sp + 0x1C);
    f32(frame.sp + 0x60) = r57;
    f32(frame.sp + 0x68) = r59;
    f32(frame.sp + 0x70) = r63;
    f32(frame.sp + 0x64) = r61;
    Num r66 = f32(frame.sp + 0x20);
    Num r68 = r61 - f32(frame.sp + 0x28);
    f32(frame.sp + 0x74) = r68;
    Num r70 = r59 - f32(frame.sp + 0x2C);
    Num r81 = max(-r50, min(r63 * r48 + r68 * r52 + r70 * r54, r50));
    f32(frame.sp + 0x70) = r81;
    Num r82 = f32(b + 0x24);
    Num r83 = f32(b + 0x28);
    Num r88 = max(-r82, min(r63 * r56 + r68 * r58 + r70 * r60, r82));
    Num r89 = max(-r83, min(r63 * r62 + r68 * r64 + r70 * r66, r83));
    f32(frame.sp + 0x74) = r88;
    Num r95 = r81 * r54 + r88 * r60 + r89 * r66;
    Num r96 = r81 * r48 + r88 * r56 + r89 * r62 + r29;
    Num r99 = r81 * r52 + r88 * r58 + r89 * r64;
    f32(frame.sp + 0x94) = r99;
    f32(frame.sp + 0x98) = r95;
    f32(frame.sp + 0x78) = r89;
    Num r100 = r96 - r57;
    f32(frame.sp + 0x90) = r96;
    Num r102 = r99 + f32(frame.sp + 0x28);
    f32(frame.sp + 0x94) = r102;
    Num r103 = r102 - r61;
    f32(frame.sp + 0xA0) = r100;
    Num r105 = r95 + f32(frame.sp + 0x2C);
    f32(frame.sp + 0xA4) = r103;
    Num r106 = r105 - r59;
    f32(frame.sp + 0x98) = r105;
    Num r110 = sqrt(r100 * r100 + r103 * r103 + r106 * r106);
    f32(frame.sp + 0xA8) = r106;
    if (r110 < 0.05f) {
        v120 = 0;
    } else {
        Num r118 = f32(self + 0x20) - r110 + 0.2f;
        v120 = 0;
        if (0.0f < r118) {
            int32_t v123 = i32(self);
            Num r124 = -1.0f / r110;
            Num r125 = r106 * r124;
            Num r126 = r100 * r124;
            Num r127 = r103 * r124;
            f32(frame.sp + 0xB8) = r125;
            f32(frame.sp + 0xB0) = r126;
            f32(frame.sp + 0xB4) = r127;
            if (v123 == 0) {
                f32(frame.sp + 0xB0) = -r126;
                f32(frame.sp + 0xB4) = -r127;
                f32(frame.sp + 0xB8) = -r125;
                call(f_00199478, 0x19BED0, b, self, frame.sp + 0x90, frame.sp + 0xB0, 0, 0, v27, r118, Num(0.0f), Num(0.0f), r62, r64, r60, r56, r58);
                v120 = 1;
            } else {
                call(f_00199478, 0x19BE94, self, b, frame.sp + 0x90, frame.sp + 0xB0, 0, 0, v27, r118, Num(0.0f), Num(0.0f), r62, r64, r60, r56, r58);
                v120 = 1;
            }
        }
    }
    return ret(v120);
}
DECOMP_PORT(0019BB70, 0)

static void decomp_0019BEF0(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x19BF20, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 0x20;
    i32(frame.sp + 8) = 0x3FAAB0 /* "radius" */;
    call(f_003A5FD0, 0x19BF50, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 0xC;
    i32(frame.sp + 0xC) = self + 0x24;
    i32(frame.sp + 0x14) = 0x3FAAB8;
    call(f_003A5FD0, 0x19BF78, frame.sp + 0x18, 0, 0xC);
    i32(frame.sp + 0x1C) = 0xC;
    i32(frame.sp + 0x18) = self + 0x30;
    i32(frame.sp + 0x20) = 0x3FAAC0 /* "world_pt" */;
    call(f_003A5FD0, 0x19BFA0, frame.sp + 0x24, 0, 0xC);
    i32(frame.sp + 0x28) = 0xC;
    i32(frame.sp + 0x24) = self + 0x3C;
    i32(frame.sp + 0x2C) = 0x3FAAD0 /* "travel" */;
    call(f_003A5FD0, 0x19BFC8, frame.sp + 0x30, 0, 0xC);
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x30) = self + 0x48;
    i32(frame.sp + 0x38) = 0x3FAAD8 /* "in_water" */;
    call(f_003A5FD0, 0x19BFF0, frame.sp + 0x3C, 0, 0xC);
    i32(frame.sp + 0x40) = 4;
    i32(frame.sp + 0x3C) = self + 0x4C;
    i32(frame.sp + 0x44) = 0x3FAAE8 /* "water_height" */;
    call(f_003A5FD0, 0x19C018, frame.sp + 0x48, 0, 0xC);
    call_at(i32(i32(b) + 8), 0x19C02C, b, frame.sp);
    call(f_003A5FD0, 0x19C040, frame.sp + 0x60, 0, 0xC);
    i32(frame.sp + 0x60) = self + 8;
    i32(frame.sp + 0x64) = 4;
    i32(frame.sp + 0x68) = 0x3FAA80 /* "spring" */;
    call(f_003A5FD0, 0x19C068, frame.sp + 0x6C, 0, 0xC);
    i32(frame.sp + 0x6C) = self + 0xC;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0x3FAA88 /* "friction" */;
    call(f_003A5FD0, 0x19C090, frame.sp + 0x78, 0, 0xC);
    i32(frame.sp + 0x78) = self + 0x10;
    i32(frame.sp + 0x7C) = 4;
    i32(frame.sp + 0x80) = 0x3FAA98 /* "type" */;
    call(f_003A5FD0, 0x19C0B8, frame.sp + 0x84, 0, 0xC);
    i32(frame.sp + 0x84) = self + 0x18;
    i32(frame.sp + 0x88) = 4;
    i32(frame.sp + 0x8C) = 0x3FAAA0 /* "surface_type" */;
    call(f_003A5FD0, 0x19C0E0, frame.sp + 0x90, 0, 0xC);
    return ret(call_at(i32(i32(b) + 8), 0x19C0F4, b, frame.sp + 0x60));
}
DECOMP_PORT(0019BEF0, 0)

static void decomp_0019C458(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    Num r263;
    Num r266;
    Num r274;
    int32_t v20;
    Num r21;
    Num r276;
    int32_t v23;
    Num r278;
    int32_t v25;
    Num r280;
    int32_t v28;
    int32_t v29;
    Num r30;
    int32_t v31;
    Num r32;
    Num r285;
    Num r289;
    Num r305;
    Num r51;
    Num r56;
    Num r58;
    Num r59;
    Num r60;
    Num r61;
    Num r316;
    Num r65;
    Num r69;
    Num r71;
    Num r72;
    Num r73;
    Num r74;
    Num r75;
    Num r80;
    Num r84;
    Num r85;
    Num r92;
    Num r94;
    Num r103;
    Num r106;
    Num r107;
    Num r111;
    Num r113;
    Num r125;
    Num r126;
    Num r127;
    Num r128;
    Num r132;
    Num r134;
    Num r136;
    Num r139;
    Num r142;
    Num r146;
    Num r148;
    Num r163;
    Num r165;
    Num r166;
    Num r179;
    Num r205;
    Num r208;
    Num r238;
    Num r239;
    Num r241;
    v20 = i32(self);
    r21 = f32(self + 0x20);
    v23 = i32(self + 0x38);
    u64(frame.sp) = u64(self + 0x30);
    i32(frame.sp + 8) = v23;
    v25 = call(f_002122F8, 0x19C4C8, v20 + 0x94, frame.sp, frame.sp + 0x10, frame.sp + 0x20, frame.sp + 0xA0, r21);
    v28 = i32(frame.sp + 0xA0);
    if (v25 == 0) {
        v29 = self + 0x3C;
        i32(self + 0x3C) = 0;
        i32(v29 + 8) = 0;
        i32(v29 + 4) = 0;
    } else {
        v29 = 0xE;
        r30 = f32(frame.sp + 0x10);
        if (v28 == 0xE) {
            v31 = i32(self + 0x48);
            r32 = f32(frame.sp + 0x14);
            if (v31 == 0) {
                call(f_0017D770, 0x19C4FC, v20, frame.sp + 0x30, frame.sp + 0x10);
                call(f_001BDEB0, 0x19C50C);
                v29 = 1;
                v31 = 1;
                i32(self + 0x48) = 1;
                r32 = f32(frame.sp + 0x14);
            }
            f32(self + 0x4C) = r32;
            goto L19C8B8;
        }
        r51 = f32(frame.sp) - r30;
        r56 = f32(frame.sp + 4) - f32(frame.sp + 0x14);
        r58 = f32(frame.sp + 8) - f32(frame.sp + 0x18);
        r59 = f32(frame.sp + 0x20);
        r60 = f32(frame.sp + 0x24);
        r61 = f32(frame.sp + 0x28);
        i32(self + 0x48) = 0;
        r65 = f32(self + 0x20) - (r59 * r51 + r60 * r56 + r61 * r58);
        f32(frame.sp + 0x30) = r51;
        f32(frame.sp + 0x34) = r56;
        f32(frame.sp + 0x38) = r58;
        call(f_0017D770, 0x19C588, v20, frame.sp + 0x40, frame.sp + 0x10);
        r69 = f32(frame.sp + 0x20);
        r71 = f32(frame.sp + 0x24);
        r72 = f32(frame.sp + 0x28);
        r73 = f32(frame.sp + 0x40);
        r74 = f32(frame.sp + 0x44);
        r75 = f32(frame.sp + 0x48);
        r80 = -(r73 * r69 + r74 * r71 + r75 * r72);
        r84 = r65 * f32(self + 8);
        r85 = f32(self + 0x3C);
        r92 = r73 + r69 * r80;
        r94 = r74 + r71 * r80;
        f32(frame.sp + 0x60) = r92;
        f32(frame.sp + 0x50) = r69 * r84;
        f32(frame.sp + 0x64) = r94;
        f32(frame.sp + 0x68) = r75 + r72 * r80;
        f32(frame.sp + 0x54) = r71 * r84;
        f32(self + 0x3C) = r85 + r92 * 0.016683351f;
        f32(frame.sp + 0x58) = r72 * r84;
        r103 = f32(self + 0x40) + r94 * 0.016683351f;
        f32(self + 0x40) = r103;
        r106 = f32(self + 0x44) + f32(frame.sp + 0x68) * 0.016683351f;
        f32(self + 0x44) = r106;
        r107 = f32(self + 0x3C);
        r111 = sqrt(r107 * r107 + r103 * r103 + r106 * r106);
        if (0.02f < r111) {
            r113 = 0.02f / r111;
            f32(self + 0x3C) = r107 * r113;
            f32(self + 0x40) = f32(self + 0x40) * r113;
            f32(self + 0x44) = f32(self + 0x44) * r113;
            r107 = f32(self + 0x3C);
        }
        r125 = f32(frame.sp + 0x60) * -75000.0f;
        r126 = f32(frame.sp + 0x64) * -75000.0f;
        r127 = f32(self + 0xC);
        r128 = f32(frame.sp + 0x68) * -75000.0f;
        f32(frame.sp + 0x70) = r125;
        f32(frame.sp + 0x74) = r126;
        f32(frame.sp + 0x78) = r128;
        r132 = max(0.02f, r84 * r127);
        r134 = f32(v20 + 0xC0) * -2400.0f;
        r136 = r125 + r107 * r134;
        f32(frame.sp + 0x70) = r136;
        r139 = r126 + f32(self + 0x40) * r134;
        f32(frame.sp + 0x74) = r139;
        r142 = r128 + f32(self + 0x44) * r134;
        r146 = sqrt(r136 * r136 + r139 * r139 + r142 * r142);
        f32(frame.sp + 0x78) = r142;
        if (r132 < r146) {
            r148 = r132 / r146;
            f32(frame.sp + 0x78) = r142 * r148;
            f32(frame.sp + 0x70) = r136 * r148;
            f32(frame.sp + 0x74) = r139 * r148;
        }
        r163 = f32(frame.sp + 0x20);
        r165 = f32(frame.sp + 0x24);
        f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + f32(frame.sp + 0x70);
        f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + f32(frame.sp + 0x74);
        f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + f32(frame.sp + 0x78);
        r166 = f32(frame.sp + 0x28);
        r179 = -(f32(v20 + 0x110) * r163 + f32(v20 + 0x114) * r165 + f32(v20 + 0x118) * r166) * r84 * 0.1f;
        f32(frame.sp + 0x88) = r166 * r179;
        f32(frame.sp + 0x80) = r163 * r179;
        f32(frame.sp + 0x84) = r165 * r179;
        call(f_0017D860, 0x19C7D8, v20, frame.sp + 0x80);
        call_at(i32(i32(self + 0x1C) + 0x1C), 0x19C7F8, self, frame.sp + 0x50, frame.sp + 0x10, i32(frame.sp + 0xA0), 0);
        call(f_0019B958, 0x19C818, v20 + 0x88, frame.sp + 0x40, v20 + 0x134, frame.sp + 0x10, frame.sp + 0x20, Num(f32(v20 + 0xC0)), Num(0.0f));
        v29 = result();
        r205 = result_f();
        r208 = f32(frame.sp + 0x20);
        if (0.0f < r205) {
            f32(frame.sp + 0x90) = r208 * r205;
            f32(frame.sp + 0x94) = f32(frame.sp + 0x24) * r205;
            f32(frame.sp + 0x98) = f32(frame.sp + 0x28) * r205;
            call(f_0017B918, 0x19C880, v20, self, frame.sp + 0x90, frame.sp + 0x10, i32(frame.sp + 0xA0), 0, 0, Num(max(r65, 0.001f)));
            v29 = call(f_001BC968, 0x19C89C, self, 0, frame.sp + 0x10, frame.sp + 0x90, frame.sp + 0x20, i32(frame.sp + 0xA0));
            v31 = i32(self + 0x48);
            goto L19C8B8;
        }
    }
    v31 = i32(self + 0x48);
L19C8B8:
    if (v31 != 0) {
        r238 = f32(self + 0x4C);
        r239 = f32(self + 0x34);
        r241 = f32(self + 0x20);
        call(f_0017D770, 0x19C8F4, v20, frame.sp + 0x30, self + 0x30);
        r263 = call_f(f_0039C750, 0x19C91C, Num(f32(self + 0x30) + f32(kRaceClock) * 3.1415927f), Num(6.2831855f));
        call(f_0039BD68, 0x19C924, r263);
        v29 = result();
        r266 = result_f();
        r274 = r238 - r239 + r241 + (r266 + 1.0f) * 0.0254f;
        r276 = f32(frame.sp + 0x30);
        if (!(0.0f < r274)) {
            i32(self + 0x48) = 0;
        } else {
            r278 = f32(frame.sp + 0x34);
            r280 = f32(frame.sp + 0x38);
            r285 = f32(self + 0x20);
            r289 = r285 * r285;
            r305 = -(r289 * 3.1415927f) * (sqrt(r276 * r276 + r278 * r278 + r280 * r280) * 10.0f + 500.0f);
            f32(frame.sp + 0x48) = r280 * r305;
            f32(frame.sp + 0x40) = r276 * r305;
            f32(frame.sp + 0x44) = r278 * r305;
            call(f_0017B708, 0x19C9E4, v20, frame.sp + 0x40, self + 0x30);
            r316 = f32(self + 0x20);
            f32(frame.sp + 0x58) = 0.0f;
            f32(frame.sp + 0x50) = 0.0f;
            f32(frame.sp + 0x54) = min(r316 + r316, r274) * 9.81f * ((r274 * 0.1f + 1000.0f) * (r285 * 0.4f * (r289 * 4.1887903f)));
            v29 = call(f_0017B708, 0x19CA40, v20, frame.sp + 0x50, self + 0x30);
        }
    }
    return ret(v29);
}
DECOMP_PORT(0019C458, kDiffNoResult)

static void decomp_0019CA80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v72;
    int32_t v9;
    int32_t v55;
    int32_t v24;
    int32_t v56;
    v9 = i32(b + 0x10);
    if (v9 != 0x504F4C59) {
        if ((uint32_t)0x504F4C59 < (uint32_t)v9) {
            if (v9 == 0x52494E47) {
                f32(self + 0x20) = call_f(f_001A1CB0, 0x19CC48, self, i32(b + 4) + 0x24);
                v24 = call(f_0019AF60, 0x19CC58, self, b);
                return ret(v24);
            }
            if ((uint32_t)0x52494E47 < (uint32_t)v9) {
                if (v9 == 0x53504852) {
                    f32(self + 0x20) = call_f(f_001A1CB0, 0x19CB7C, self, b + 0x30);
                    v55 = b;
                    v56 = self;
                    goto L19CBD0;
                }
                v24 = 0x400000 /* "rdtrdmg.sfx" */;
                if (v9 == 0x54554245) {
                    f32(self + 0x20) = call_f(f_001A1CB0, 0x19CB9C, self, i32(b + 4) + 0x24);
                    v24 = call(f_0019A1C0, 0x19CBAC, self, b);
                    if (v24 != 0) return ret(v24);
                    call(f_0019A030, 0x19CBC8, self, b + 0x28, 0, 0);
                    v55 = self;
                    v56 = b + 0x78;
                    goto L19CBD0;
                }
            } else {
                v24 = 0x400000 /* "rdtrdmg.sfx" */;
                if (v9 == 0x52414744) return ret(v24);
            }
        } else {
            if (v9 == 0x464C5352) {
                f32(self + 0x20) = call_f(f_001A1CB0, 0x19CB50, self, b + 0x30);
                f32(b + 0x20) = call_f(f_001A1CB0, 0x19CB60, b, self + 0x30);
                v55 = self;
                v56 = b;
                goto L19CBD0;
            }
            if ((uint32_t)0x464C5352 < (uint32_t)v9) {
                v24 = 0x400000 /* "rdtrdmg.sfx" */;
                if (v9 == 0x47525550) goto L19CC1C;
            } else {
                v24 = 0x400000 /* "rdtrdmg.sfx" */;
                if (v9 == 0x424F5820) {
                    call(f_0019EB60, 0x19CBF0, frame.sp, b);
                    f32(self + 0x20) = call_f(f_001A1CB0, 0x19CBFC, self, frame.sp);
                    v24 = call(f_0019A5A0, 0x19CC14, self, b, 0, 0);
                    return ret(v24);
                }
            }
        }
        v72 = i8(v24 - 0x54DC);
        i32(frame.sp) = i32(v24 - 0x54E0);
        i8(frame.sp + 4) = v72;
        i32(frame.sp) = v9;
        v24 = call(f_00331E48, 0x19CC8C, 0x3FAB28 /* "flatsphere: Can't collide with type %s" */, frame.sp, v72);
        return ret(v24);
L19CBD0:
        v24 = call(f_0019A030, 0x19CBDC, v55, v56, 0, 0);
        return ret(v24);
    }
L19CC1C:
    v24 = call_at(i32(i32(b + 0x1C) + 0x14), 0x19CC30, b, self);
    return ret(v24);
}
DECOMP_PORT(0019CA80, kDiffNoResult)

static void decomp_0019CCA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0019BEF0, self, b);
}
DECOMP_PORT(0019CCA0, 0)

static void decomp_0019CCA8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    return ret(call(f_0019C458, 0x19CCB8, self));
}
DECOMP_PORT(0019CCA8, 0)

static void decomp_0019CCC8(void) {
    Frame frame(0x1D0);
    const int32_t self = arg(0);
    int32_t v257;
    Num r271;
    Num r274;
    Num r26;
    int32_t v27;
    int32_t v30;
    int32_t v33;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    Num r39;
    Num r302;
    Num r303;
    Num r305;
    Num r53;
    Num r55;
    Num r57;
    Num r58;
    Num r59;
    Num r60;
    int32_t v64;
    int32_t v65;
    int32_t v67;
    Num r327;
    int32_t v74;
    Num r75;
    Num r76;
    Num r330;
    Num r79;
    Num r338;
    Num r84;
    Num r85;
    Num r86;
    Num r340;
    Num r342;
    Num r344;
    Num r90;
    Num r91;
    Num r92;
    Num r349;
    Num r353;
    Num r369;
    Num r380;
    Num r128;
    Num r134;
    Num r135;
    Num r139;
    Num r144;
    Num r146;
    Num r148;
    Num r153;
    Num r162;
    Num r163;
    Num r164;
    Num r165;
    Num r166;
    Num r167;
    Num r170;
    Num r171;
    Num r172;
    Num r173;
    Num r174;
    Num r181;
    Num r182;
    Num r183;
    Num r187;
    Num r188;
    Num r189;
    Num r193;
    Num r195;
    Num r201;
    Num r215;
    Num r216;
    Num r217;
    Num r218;
    Num r219;
    Num r220;
    Num r223;
    Num r224;
    Num r226;
    Num r230;
    Num r231;
    Num r232;
    Num r236;
    Num r238;
    r26 = f32(self + 0x20);
    v27 = i32(self);
    v30 = i32(self + 0x38);
    u64(frame.sp) = u64(self + 0x30);
    i32(frame.sp + 8) = v30;
    v33 = call(f_002122F8, 0x19CD58, v27 + 0x94, frame.sp, frame.sp + 0x10, frame.sp + 0x20, frame.sp + 0x100, Num(r26 + 1.5f));
    v36 = i32(frame.sp + 0x100);
    if (v33 == 0) {
        v38 = i32(self + 0x48);
        i32(self + 0x60) = 0;
        i32(self + 0x68) = 0;
        i32(self + 0x64) = 0;
        i32(self + 0x6C) = 0;
        i32(self + 0x74) = 0;
        i32(self + 0x70) = 0;
        i32(self + 0x78) = 0;
        i32(self + 0x80) = 0;
        i32(self + 0x7C) = 0;
        i32(self + 0x84) = 0;
        i32(self + 0x8C) = 0;
        i32(self + 0x88) = 0;
        i32(self + 0x90) = 0;
        i32(self + 0x98) = 0;
        i32(self + 0x94) = 0;
        i32(self + 0x9C) = 0;
        i32(self + 0xA4) = 0;
        i32(self + 0xA0) = 0;
        i32(self + 0xA8) = 0;
        i32(self + 0xB0) = 0;
        i32(self + 0xAC) = 0;
        v37 = self + 0xB4;
        i32(self + 0xB4) = 0;
        i32(v37 + 8) = 0;
        i32(v37 + 4) = 0;
    } else {
        v37 = 0xE;
        if (v36 != 0xE) {
            r53 = f32(self + 0x54);
            r55 = f32(self + 0x58);
            r57 = f32(self + 0x5C);
            r58 = -r53;
            r59 = -r55;
            i32(self + 0x48) = 0;
            r60 = -r57;
            f32(frame.sp + 0x40) = r58;
            v64 = frame.sp + 0x40;
            f32(frame.sp + 0x44) = r59;
            v65 = 0;
            f32(frame.sp + 0x48) = r60;
            f32(frame.sp + 0x4C) = r53;
            v67 = self + 0x60;
            f32(frame.sp + 0x54) = r60;
            f32(frame.sp + 0x50) = r59;
            f32(frame.sp + 0x58) = r58;
            f32(frame.sp + 0x60) = r60;
            f32(frame.sp + 0x5C) = r55;
            f32(frame.sp + 0x64) = r53;
            f32(frame.sp + 0x6C) = r60;
            f32(frame.sp + 0x68) = r55;
            f32(frame.sp + 0x70) = r58;
            f32(frame.sp + 0x78) = r57;
            f32(frame.sp + 0x74) = r59;
            f32(frame.sp + 0x7C) = r53;
            f32(frame.sp + 0x80) = r59;
            f32(frame.sp + 0x84) = r57;
            f32(frame.sp + 0x88) = r58;
            f32(frame.sp + 0x90) = r57;
            f32(frame.sp + 0x8C) = r55;
            f32(frame.sp + 0x94) = r53;
            f32(frame.sp + 0x9C) = r57;
            f32(frame.sp + 0x98) = r55;
            for (;;) {
                v74 = i32(self + 4);
                if (frame.sp + 0x30 != v64) {
                    f32(frame.sp + 0x30) = f32(v64) * f32(v74) + f32(v64 + 4) * f32(v74 + 0xC) + f32(v64 + 8) * f32(v74 + 0x18);
                    f32(frame.sp + 0x34) = f32(v64) * f32(v74 + 4) + f32(v64 + 4) * f32(v74 + 0x10) + f32(v64 + 8) * f32(v74 + 0x1C);
                    f32(frame.sp + 0x38) = f32(v64) * f32(v74 + 8) + f32(v64 + 4) * f32(v74 + 0x14) + f32(v64 + 8) * f32(v74 + 0x20);
                } else {
                    r75 = f32(v64 + 4);
                    r76 = f32(v64 + 8);
                    r79 = f32(frame.sp + 0x30);
                    r84 = f32(v74 + 4);
                    r85 = f32(v74 + 0x1C);
                    r86 = f32(v74 + 0x10);
                    r90 = f32(v74 + 8);
                    r91 = f32(v74 + 0x14);
                    r92 = f32(v74 + 0x20);
                    f32(frame.sp + 0x30) = r79 * f32(v74) + r75 * f32(v74 + 0xC) + r76 * f32(v74 + 0x18);
                    f32(frame.sp + 0x34) = r79 * r84 + r75 * r86 + r76 * r85;
                    f32(frame.sp + 0x38) = r79 * r90 + r75 * r91 + r76 * r92;
                }
                r128 = f32(frame.sp + 0x30) + f32(v74 + 0x24);
                f32(frame.sp + 0x30) = r128;
                f32(frame.sp + 0x34) = f32(frame.sp + 0x34) + f32(v74 + 0x28);
                r134 = f32(v74 + 0x2C);
                f32(frame.sp + 0x10) = r128;
                r135 = f32(frame.sp + 0x38) + r134;
                f32(frame.sp + 0x38) = r135;
                f32(frame.sp + 0x18) = r135;
                r139 = call_f(f_002126C0, 0x19CF9C, v27 + 0x94, r128, r135);
                r144 = f32(frame.sp + 0x10) - f32(frame.sp + 0x30);
                r146 = r139 - f32(frame.sp + 0x34);
                r148 = f32(frame.sp + 0x18) - f32(frame.sp + 0x38);
                r153 = r144 * f32(frame.sp + 0x20) + r146 * f32(frame.sp + 0x24) + r148 * f32(frame.sp + 0x28);
                f32(frame.sp + 0x14) = r139;
                f32(frame.sp + 0xA0) = r144;
                f32(frame.sp + 0xA4) = r146;
                f32(frame.sp + 0xA8) = r148;
                if (!(0.0f < r153)) {
                    f32(v67 + 8) = 0.0f;
                    f32(v67) = 0.0f;
                    f32(v67 + 4) = 0.0f;
                } else {
                    call(f_0017D770, 0x19D000, v27, frame.sp + 0xB0, frame.sp + 0x30);
                    r162 = f32(frame.sp + 0x20);
                    r163 = f32(frame.sp + 0x24);
                    r164 = f32(frame.sp + 0x28);
                    r165 = f32(frame.sp + 0xB0);
                    r166 = f32(frame.sp + 0xB4);
                    r167 = f32(frame.sp + 0xB8);
                    r170 = r165 * r162 + r166 * r163 + r167 * r164;
                    r171 = f32(v67);
                    r172 = -r170;
                    r173 = f32(v67 + 4);
                    r174 = f32(v67 + 8);
                    r181 = r167 + r164 * r172;
                    r182 = r165 + r162 * r172;
                    r183 = r166 + r163 * r172;
                    f32(frame.sp + 0xC8) = r181;
                    f32(frame.sp + 0xC0) = r182;
                    f32(frame.sp + 0xC4) = r183;
                    r187 = r174 + r181 * 0.016683351f;
                    r188 = r171 + r182 * 0.016683351f;
                    r189 = r173 + r183 * 0.016683351f;
                    f32(v67 + 8) = r187;
                    r193 = sqrt(r188 * r188 + r189 * r189 + r187 * r187);
                    f32(v67) = r188;
                    f32(v67 + 4) = r189;
                    if (0.02f < r193) {
                        r195 = 0.02f / r193;
                        f32(v67 + 8) = r187 * r195;
                        f32(v67) = r188 * r195;
                        f32(v67 + 4) = r189 * r195;
                    }
                    r201 = r153 * f32(self + 8);
                    if (0.0f <= r170) r201 *= 0.2f;
                    f32(frame.sp + 0xD0) = r162 * r201;
                    f32(frame.sp + 0xD4) = r163 * r201;
                    f32(frame.sp + 0xD8) = r164 * r201;
                    r215 = f32(v27 + 0xC0) * -3.0f;
                    r216 = f32(v67);
                    r217 = f32(v67 + 4);
                    r218 = r201 * f32(self + 0x50);
                    r219 = f32(v67 + 8);
                    r220 = f32(frame.sp + 0xC8) * r215;
                    r223 = f32(frame.sp + 0xC0) * r215;
                    r224 = f32(frame.sp + 0xC4) * r215;
                    f32(frame.sp + 0xE8) = r220;
                    f32(frame.sp + 0xE0) = r223;
                    f32(frame.sp + 0xE4) = r224;
                    r226 = f32(v27 + 0xC0) * -30.0f;
                    r230 = r220 + r219 * r226;
                    r231 = r223 + r216 * r226;
                    r232 = r224 + r217 * r226;
                    f32(frame.sp + 0xE8) = r230;
                    r236 = sqrt(r231 * r231 + r232 * r232 + r230 * r230);
                    f32(frame.sp + 0xE0) = r231;
                    f32(frame.sp + 0xE4) = r232;
                    if (r218 < r236) {
                        r238 = r218 / r236;
                        f32(frame.sp + 0xE8) = r230 * r238;
                        f32(frame.sp + 0xE0) = r231 * r238;
                        f32(frame.sp + 0xE4) = r232 * r238;
                    }
                    v257 = i32(i32(self + 0x1C) + 0x1C);
                    f32(frame.sp + 0xD0) = f32(frame.sp + 0xD0) + f32(frame.sp + 0xE0);
                    f32(frame.sp + 0xD4) = f32(frame.sp + 0xD4) + f32(frame.sp + 0xE4);
                    f32(frame.sp + 0xD8) = f32(frame.sp + 0xD8) + f32(frame.sp + 0xE8);
                    call_at(v257, 0x19D204, self, frame.sp + 0xD0, frame.sp + 0x30, i32(frame.sp + 0x100), 0, r164, Num(0.02f));
                    r271 = call_f(f_0019B958, 0x19D224, v27 + 0x88, frame.sp + 0xB0, v27 + 0x134, frame.sp + 0x30, frame.sp + 0x20, Num(f32(v27 + 0xC0)), Num(0.0f));
                    r274 = f32(frame.sp + 0x20);
                    if (0.0f < r271) {
                        f32(frame.sp + 0xF0) = r274 * r271;
                        f32(frame.sp + 0xF4) = f32(frame.sp + 0x24) * r271;
                        f32(frame.sp + 0xF8) = f32(frame.sp + 0x28) * r271;
                        call(f_0017B918, 0x19D288, v27, self, frame.sp + 0xF0, frame.sp + 0x30, i32(frame.sp + 0x100), 0, 0, Num(max(r153, 0.001f)));
                        ++v65;
                        goto L19D2A0;
                    }
                }
                ++v65;
L19D2A0:
                v67 += 0xC;
                v37 = v65 < 8;
                v64 += 0xC;
                if (v37 == 0) {
                    v38 = i32(self + 0x48);
                    break;
                }
            }
        } else {
            v38 = i32(self + 0x48);
            r39 = f32(frame.sp + 0x14);
            if (v38 == 0) {
                call(f_0017D770, 0x19CD8C, v27, frame.sp + 0x30, frame.sp + 0x10);
                call(f_001BDEB0, 0x19CD9C);
                v37 = 1;
                v38 = 1;
                i32(self + 0x48) = 1;
                r39 = f32(frame.sp + 0x14);
            }
            f32(self + 0x4C) = r39;
        }
    }
    if (v38 != 0) {
        r302 = f32(self + 0x4C);
        r303 = f32(self + 0x34);
        r305 = f32(self + 0x20);
        call(f_0017D770, 0x19D37C, v27, frame.sp + 0x30, self + 0x30);
        r327 = call_f(f_0039C750, 0x19D3A4, Num(f32(self + 0x30) + f32(kRaceClock) * 3.1415927f), Num(6.2831855f));
        call(f_0039BD68, 0x19D3AC, r327);
        v37 = result();
        r330 = result_f();
        r338 = r302 - r303 + r305 + (r330 + 1.0f) * 0.0254f;
        r340 = f32(frame.sp + 0x30);
        if (!(0.0f < r338)) {
            i32(self + 0x48) = 0;
        } else {
            r342 = f32(frame.sp + 0x34);
            r344 = f32(frame.sp + 0x38);
            r349 = f32(self + 0x20);
            r353 = r349 * r349;
            r369 = -(r353 * 3.1415927f) * (sqrt(r340 * r340 + r342 * r342 + r344 * r344) * 10.0f + 500.0f);
            f32(frame.sp + 0x48) = r344 * r369;
            f32(frame.sp + 0x40) = r340 * r369;
            f32(frame.sp + 0x44) = r342 * r369;
            call(f_0017B708, 0x19D46C, v27, frame.sp + 0x40, self + 0x30);
            r380 = f32(self + 0x20);
            f32(frame.sp + 0x58) = 0.0f;
            f32(frame.sp + 0x50) = 0.0f;
            f32(frame.sp + 0x54) = min(r380 + r380, r338) * 9.81f * ((r338 * 0.1f + 1000.0f) * (r349 * 0.4f * (r353 * 4.1887903f)));
            v37 = call(f_0017B708, 0x19D4C8, v27, frame.sp + 0x50, self + 0x30);
        }
    }
    return ret(v37);
}
DECOMP_PORT(0019CCC8, 0)

static void decomp_0019D518(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x19D548, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 0xC;
    i32(frame.sp) = self + 0x50;
    i32(frame.sp + 8) = 0x3FAB78 /* "orig_pt" */;
    call(f_003A5FD0, 0x19D578, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 0xC;
    i32(frame.sp + 0xC) = self + 0x5C;
    i32(frame.sp + 0x14) = 0x3FAB80 /* "scale" */;
    call(f_003A5FD0, 0x19D5A0, frame.sp + 0x18, 0, 0xC);
    i32(frame.sp + 0x1C) = 4;
    i32(frame.sp + 0x18) = self + 0x68;
    i32(frame.sp + 0x20) = 0x3FAB88 /* "max_dist" */;
    call(f_003A5FD0, 0x19D5C8, frame.sp + 0x24, 0, 0xC);
    i32(frame.sp + 0x28) = 4;
    i32(frame.sp + 0x24) = self + 0x6C;
    i32(frame.sp + 0x2C) = 0x3FAB98 /* "min_force" */;
    call(f_003A5FD0, 0x19D5F0, frame.sp + 0x30, 0, 0xC);
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x30) = self + 0x70;
    i32(frame.sp + 0x38) = 0x3FABA8 /* "plasticity" */;
    call(f_003A5FD0, 0x19D618, frame.sp + 0x3C, 0, 0xC);
    i32(frame.sp + 0x40) = 4;
    i32(frame.sp + 0x3C) = self + 0x74;
    i32(frame.sp + 0x44) = 0x3FABB8 /* "moved" */;
    call(f_003A5FD0, 0x19D640, frame.sp + 0x48, 0, 0xC);
    call_at(i32(i32(b) + 8), 0x19D654, b, frame.sp);
    return ret(call(f_0019BEF0, 0x19D660, self, b));
}
DECOMP_PORT(0019D518, 0)

static void decomp_0019D680(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    i32(self + 0x1C) = 0x3FAE60;
    int32_t v13 = i32(self + 0x60);
    int32_t v14 = 0;
    if (v13 > 0) {
        int32_t v16 = v14 * 4;
        for (;;) {
            int32_t v18 = i32(self + v16 + 0x20);
            if (v18 == 0) {
                ++v14;
            } else {
                call_at(i32(i32(v18 + 0x1C) + 8), 0x19D6E0, v18, 3);
                v13 = i32(self + 0x60);
                ++v14;
            }
            v16 = v14 * 4;
            if (v14 >= v13) break;
        }
    }
    int32_t v28 = i32(self + 0x68);
    if (v28 == 0) {
        v36 = self;
    } else {
        call_at(i32(i32(v28 + 0x1C) + 8), 0x19D710, v28, 3);
        v36 = self;
    }
    return tail(frame, f_001A1F58, v36, b);
}
DECOMP_PORT(0019D680, 0)

static void decomp_0019D738(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v21 = call(f_0012E870, 0x19D778, 0x50, 0x3FABC0 /* "SphereGroupPart" */);
    int32_t v24 = i32(self + 4);
    int32_t v26 = i32(self);
    f32(v21 + 8) = x1;
    f32(v21 + 0xC) = x2;
    i32(v21 + 4) = v24;
    i32(v21) = v26;
    i32(v21 + 0x10) = 0x53504852;
    i32(v21 + 0x18) = 0x64;
    i32(v21 + 0x1C) = 0x3FAF78;
    i32(v21 + 0x14) = 0;
    int32_t v36 = i32(b + 8);
    u64(v21 + 0x24) = u64(b);
    i32(v21 + 0x2C) = v36;
    f32(v21 + 0x20) = x0;
    i32(v21 + 0x30) = 0;
    i32(v21 + 0x38) = 0;
    i32(v21 + 0x34) = 0;
    i32(v21 + 0x3C) = 0;
    i32(v21 + 0x44) = 0;
    i32(v21 + 0x40) = 0;
    i32(v21 + 0x48) = 0;
    i32(v21 + 0x4C) = 0;
    return tail(frame, f_001A0BC8, self, v21, kKeep, 0x64, v21 + 0x30, v21 + 0x3C);
}
DECOMP_PORT(0019D738, kDiffNoResult)

static void decomp_0019D820(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v271;
    int32_t v272;
    int32_t v273;
    int32_t v19;
    int32_t v275;
    int32_t v21;
    int32_t v22;
    int32_t v277;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v31;
    int32_t v287;
    int32_t v288;
    Num r34;
    Num r36;
    Num r40;
    Num r43;
    int32_t v299;
    int32_t v300;
    int32_t v302;
    int32_t v48;
    int32_t v49;
    int32_t v51;
    int32_t v311;
    int32_t v319;
    int32_t v64;
    int32_t v65;
    int32_t v68;
    int32_t v324;
    int32_t v328;
    int32_t v93;
    int32_t v103;
    Num r104;
    Num r105;
    Num r106;
    int32_t v358;
    Num r111;
    Num r113;
    int32_t v133;
    int32_t v391;
    int32_t v392;
    int32_t v137;
    Num r138;
    int32_t v139;
    int32_t v394;
    Num r395;
    Num r142;
    Num r145;
    int32_t v407;
    Num r152;
    Num r153;
    Num r154;
    Num r155;
    int32_t v408;
    Num r159;
    Num r160;
    int32_t v164;
    int32_t v165;
    int32_t v168;
    int32_t v197;
    int32_t v199;
    int32_t v201;
    int32_t v235;
    int32_t v236;
    int32_t v239;
    v19 = i32(b + 0x10);
    if (v19 != 0x47525550) {
        if (v19 != 0x424F5820) {
            if (v19 == 0x53504852 || v19 == 0x464C5352) {
                v391 = i32(self + 0x68);
                v392 = i32(self);
                v394 = i32(v391 + 0x3C);
                u64(frame.sp) = u64(v391 + 0x34);
                i32(frame.sp + 8) = v394;
                r395 = f32(frame.sp);
                if (v392 != 0) {
                    f32(frame.sp) = r395 + f32(v392 + 0x28);
                    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v392 + 0x2C);
                    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v392 + 0x30);
                }
                if (v19 != 0x53504852) {
                    call(f_0019EB60, 0x19DC8C, frame.sp + 0x10, v391);
                    f32(b + 0x20) = call_f(f_001A1CB0, 0x19DC98, b, frame.sp + 0x10);
                    v408 = b;
                    v407 = v391;
                } else {
                    v407 = i32(self + 0x68);
                    v408 = b;
                }
                v31 = call(f_0019A5A0, 0x19DCB0, v408, v407, frame.sp, 0);
                return ret(v31);
            }
            if (v19 == 0x54554245) {
                v197 = i32(self + 0x68);
                v199 = i32(b + 4);
                v201 = i32(v197 + 4);
                f32(frame.sp) = f32(v199 + 0x24) - f32(v201 + 0x24);
                f32(frame.sp + 4) = f32(v199 + 0x28) - f32(v201 + 0x28);
                f32(frame.sp + 8) = f32(v199 + 0x2C) - f32(v201 + 0x2C);
                call(f_0019A5A0, 0x19DD1C, b + 0x28, v197, 0, 0);
                call(f_0019A5A0, 0x19DD30, b + 0x78, v197, 0, 0);
                v31 = call(f_0019BB70, 0x19DD3C, b, v197);
                return ret(v31);
            }
            if (v19 != 0x52494E47) {
                if (v19 != 0x52414744) {
                    v31 = 0x504F4C59;
                    if (v19 != 0x504F4C59) return ret(v31);
                    v271 = i32(kRaceTick);
                    v272 = 0;
                    if (v271 == i32(self + 0x6C)) {
                        v273 = i32(self + 0x60);
                    } else {
                        v273 = i32(self + 0x60);
                        i32(self + 0x6C) = v271;
                        if (v273 > 0) {
                            v275 = v272 * 4;
                            for (;;) {
                                v277 = i32(self + v275 + 0x20);
                                ++v272;
                                call_at(i32(i32(v277 + 0x1C) + 0xC), 0x19DE60, v277);
                                v273 = i32(self + 0x60);
                                v275 = v272 * 4;
                                if (v272 >= v273) {
                                    v272 = 0;
                                    break;
                                }
                            }
                        }
                    }
                    if (v273 <= 0) {
                        v299 = i32(self);
                    } else {
                        v287 = i32(b + 0x1C);
                        for (;;) {
                            v288 = v272 * 4;
                            ++v272;
                            call_at(i32(v287 + 0x14), 0x19DEAC, b, i32(self + v288 + 0x20));
                            if (v272 >= i32(self + 0x60)) {
                                v299 = i32(self);
                                break;
                            }
                            v287 = i32(b + 0x1C);
                        }
                    }
                    v300 = v299;
                    if (v299 == 0) {
                        v31 = 0;
                        return ret(v31);
                    }
                    v302 = i32(v299 + 0xC);
                    if (v302 != 0x41434152) {
                        if ((uint32_t)0x41434152 < (uint32_t)v302) {
                            if (v302 != 0x4E434152) {
                                v31 = 0;
                                if (v302 != 0x50434152) return ret(v31);
                            }
                        } else {
                            v31 = 0;
                            if (v302 != 0x434152) {
                                v311 = frame.sp + 0x60;
                                if (v31 == 0) return ret(v31);
                                goto L19DF28;
                            }
                        }
                    }
                    v311 = frame.sp + 0x60;
L19DF28:
                    v319 = i32(v300 + 0x1DC);
                    i32(frame.sp + 0x64) = v311;
                    v324 = 0;
                    v328 = v319;
                    for (;;) {
                        call(f_001E06E8, 0x19DF64, v328, v324, frame.sp);
                        f32(frame.sp + 0x30) = f32(v299 + 0x64) * 0.3048f;
                        f32(frame.sp + 0x34) = f32(v300 + 0x68) * 0.3048f;
                        f32(frame.sp + 0x38) = f32(v300 + 0x6C) * 0.3048f;
                        if (call(f_00198D10, 0x19DFAC, frame.sp, b, frame.sp + 0x20, i32(frame.sp + 0x64), frame.sp + 0x10, frame.sp + 0x30, Num(1.0f)) != 0) call(f_001DE580, 0x19DFC4, v319, v324, frame.sp + 0x20, frame.sp + 0x10);
                        v358 = v324 + 1;
                        call(f_001E06E8, 0x19DFD8, v319, v358, frame.sp);
                        f32(frame.sp + 0x30) = f32(v299 + 0x64) * 0.3048f;
                        f32(frame.sp + 0x34) = f32(v300 + 0x68) * 0.3048f;
                        f32(frame.sp + 0x38) = f32(v300 + 0x6C) * 0.3048f;
                        if (call(f_00198D10, 0x19E020, frame.sp, b, frame.sp + 0x20, i32(frame.sp + 0x64), frame.sp + 0x10, frame.sp + 0x30, Num(1.0f)) != 0) call(f_001DE580, 0x19E038, v319, v358, frame.sp + 0x20, frame.sp + 0x10);
                        v324 += 2;
                        v31 = v324 < 4;
                        v328 = v319;
                        if (v31 == 0) return ret(v31);
                    }
                } else {
                    v27 = i32(b + 0x1C);
                }
            } else {
                v31 = i32(kRaceTick);
                v235 = 0;
                if (v31 == i32(self + 0x6C)) {
                    v236 = i32(self + 0x60);
                } else {
                    v236 = i32(self + 0x60);
                    i32(self + 0x6C) = v31;
                    if (v236 > 0) {
                        v31 = v235 * 4;
                        for (;;) {
                            v239 = i32(self + v31 + 0x20);
                            ++v235;
                            call_at(i32(i32(v239 + 0x1C) + 0xC), 0x19DD98, v239);
                            v236 = i32(self + 0x60);
                            v31 = v235 * 4;
                            if (v235 >= v236) {
                                v235 = 0;
                                break;
                            }
                        }
                    }
                }
                if (v236 <= 0) return ret(v31);
                v31 = v235 * 4;
                for (;;) {
                    ++v235;
                    call(f_0019AF60, 0x19DDD4, i32(self + v31 + 0x20), b);
                    v31 = v235 * 4;
                    if (v235 >= i32(self + 0x60)) return ret(v31);
                }
            }
        } else {
            v93 = i32(self + 4);
            call(f_0019EB60, 0x19DA28, frame.sp + 0x10, b);
            v103 = i32(b + 4);
            r104 = f32(v93 + 0x24) - f32(frame.sp + 0x10);
            r105 = f32(self + 0x64);
            r106 = f32(b + 0x20);
            f32(frame.sp) = r104;
            r111 = f32(v93 + 0x28) - f32(frame.sp + 0x14);
            f32(frame.sp + 4) = r111;
            r113 = f32(v93 + 0x2C) - f32(frame.sp + 0x18);
            f32(frame.sp + 8) = r113;
            v31 = v103 + 0x18;
            if (!(abs(r104 * f32(v103) + r111 * f32(v103 + 4) + r113 * f32(v103 + 8)) < r106 + r105) || !(abs(r104 * f32(v103 + 0x18) + r111 * f32(v31 + 4) + r113 * f32(v31 + 8)) < f32(b + 0x28) + r105)) return ret(v31);
            v133 = i32(self);
            v137 = i32(kRaceTick);
            v31 = v133 + 0x88;
            r138 = f32(v133 + 0x88) - f32(v103 + 0x24);
            v139 = i32(self + 0x6C);
            f32(frame.sp + 0x10) = r138;
            r142 = f32(v31 + 4) - f32(v103 + 0x28);
            f32(frame.sp + 0x14) = r142;
            r145 = f32(v31 + 8) - f32(v103 + 0x2C);
            f32(frame.sp + 0x18) = r145;
            r152 = f32(v103 + 0xC);
            r153 = f32(v103 + 0x10);
            r154 = f32(v103 + 0x14);
            r155 = f32(v103 + 0x20);
            r159 = f32(v103 + 0x18);
            r160 = f32(v103 + 0x1C);
            f32(frame.sp + 0x10) = r138 * f32(v103) + r142 * f32(v103 + 4) + r145 * f32(v103 + 8);
            f32(frame.sp + 0x14) = r138 * r152 + r142 * r153 + r145 * r154;
            f32(frame.sp + 0x18) = r138 * r159 + r142 * r160 + r145 * r155;
            if (v137 == v139) {
                v164 = i32(self + 0x60);
                v165 = 0;
            } else {
                v164 = i32(self + 0x60);
                v165 = 0;
                i32(self + 0x6C) = v137;
                if (v164 > 0) {
                    v31 = v165 * 4;
                    for (;;) {
                        v168 = i32(self + v31 + 0x20);
                        ++v165;
                        call_at(i32(i32(v168 + 0x1C) + 0xC), 0x19DB98, v168);
                        v164 = i32(self + 0x60);
                        v31 = v165 * 4;
                        if (v165 >= v164) {
                            v165 = 0;
                            break;
                        }
                    }
                }
            }
            if (v164 <= 0) return ret(v31);
            v31 = v165 * 4;
            for (;;) {
                ++v165;
                call(f_0019A5A0, 0x19DBE4, i32(self + v31 + 0x20), b, 0, frame.sp + 0x10);
                v31 = v165 * 4;
                if (v165 >= i32(self + 0x60)) return ret(v31);
            }
        }
    } else {
        v21 = i32(b);
        if (v21 == 0) {
            v26 = i32(self + 4);
        } else {
            v22 = i32(self);
            if (v22 == 0) {
                v26 = i32(self + 4);
            } else {
                if (f32(v22 + 0xC0) < f32(v21 + 0xC0)) {
                    v27 = i32(b + 0x1C);
                    goto L19DDFC;
                }
                v26 = i32(self + 4);
            }
        }
        v28 = i32(b + 4);
        v31 = v26 + 0x24;
        r34 = f32(v26 + 0x24) - f32(v28 + 0x24);
        r36 = f32(self + 0x64) + f32(b + 0x64);
        f32(frame.sp) = r34;
        r40 = f32(v31 + 4) - f32(v28 + 0x28);
        f32(frame.sp + 4) = r40;
        r43 = f32(v31 + 8) - f32(v28 + 0x2C);
        f32(frame.sp + 8) = r43;
        if (!(r34 * r34 + r40 * r40 + r43 * r43 < r36 * r36)) return ret(v31);
        v48 = i32(self + 0x68);
        v49 = i32(self);
        v51 = i32(v48 + 0x3C);
        u64(frame.sp) = u64(v48 + 0x34);
        i32(frame.sp + 8) = v51;
        if (v49 != 0) {
            f32(frame.sp) = f32(frame.sp) + f32(v49 + 0x28);
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v49 + 0x2C);
            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v49 + 0x30);
        }
        v31 = i32(kRaceTick);
        v64 = 0;
        if (v31 == i32(b + 0x6C)) {
            v65 = i32(b + 0x60);
        } else {
            v65 = i32(b + 0x60);
            i32(b + 0x6C) = v31;
            if (v65 > 0) {
                v31 = v64 * 4;
                for (;;) {
                    v68 = i32(b + v31 + 0x20);
                    ++v64;
                    call_at(i32(i32(v68 + 0x1C) + 0xC), 0x19D9A0, v68);
                    v65 = i32(b + 0x60);
                    v31 = v64 * 4;
                    if (v64 >= v65) {
                        v64 = 0;
                        break;
                    }
                }
            }
        }
        if (v65 <= 0) return ret(v31);
        v31 = v64 * 4;
        for (;;) {
            ++v64;
            call(f_0019A5A0, 0x19D9E4, i32(b + v31 + 0x20), i32(self + 0x68), frame.sp, 0);
            v31 = v64 * 4;
            if (v64 >= i32(b + 0x60)) return ret(v31);
        }
    }
L19DDFC:
    v31 = call_at(i32(v27 + 0x14), 0x19DE0C, b, self);
    return ret(v31);
}
DECOMP_PORT(0019D820, 0)

static void decomp_0019E080(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x19E0B0, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 0x20;
    i32(frame.sp + 8) = 0x3FAAB0 /* "radius" */;
    call(f_003A5FD0, 0x19E0DC, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 4;
    i32(frame.sp + 0xC) = self + 0x24;
    i32(frame.sp + 0x14) = 0x3FABD0 /* "delta_z" */;
    call(f_003A5FD0, 0x19E104, frame.sp + 0x18, 0, 0xC);
    call_at(i32(i32(b) + 8), 0x19E118, b, frame.sp);
    call(f_003A5FD0, 0x19E12C, frame.sp + 0x30, 0, 0xC);
    i32(frame.sp + 0x30) = self + 8;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x38) = 0x3FAA80 /* "spring" */;
    call(f_003A5FD0, 0x19E154, frame.sp + 0x3C, 0, 0xC);
    i32(frame.sp + 0x3C) = self + 0xC;
    i32(frame.sp + 0x40) = 4;
    i32(frame.sp + 0x44) = 0x3FAA88 /* "friction" */;
    call(f_003A5FD0, 0x19E17C, frame.sp + 0x48, 0, 0xC);
    i32(frame.sp + 0x48) = self + 0x10;
    i32(frame.sp + 0x4C) = 4;
    i32(frame.sp + 0x50) = 0x3FAA98 /* "type" */;
    call(f_003A5FD0, 0x19E1A4, frame.sp + 0x54, 0, 0xC);
    i32(frame.sp + 0x54) = self + 0x18;
    i32(frame.sp + 0x58) = 4;
    i32(frame.sp + 0x5C) = 0x3FAAA0 /* "surface_type" */;
    call(f_003A5FD0, 0x19E1CC, frame.sp + 0x60, 0, 0xC);
    return ret(call_at(i32(i32(b) + 8), 0x19E1E0, b, frame.sp + 0x30));
}
DECOMP_PORT(0019E080, 0)

static void decomp_0019E200(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    i32(self + 0x10) = 0x54554245;
    i32(self + 0x1C) = 0x3FADF0;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = x3;
    i32(self + 0x14) = 0;
    i32(self + 4) = b;
    i32(self + 0x18) = 0x64;
    f32(self + 0x30) = x0;
    f32(self + 0x34) = x1;
    i32(self) = c;
    i32(self + 0x2C) = b;
    i32(self + 0x28) = c;
    i32(self + 0x38) = 0x53504852;
    i32(self + 0x40) = 0x64;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0x3FAF78;
    int32_t v30 = i32(frame.sp + 8);
    u64(self + 0x4C) = u64(frame.sp);
    i32(self + 0x54) = v30;
    f32(self + 0x48) = x2;
    i32(self + 0x58) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x5C) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x68) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x70) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    f32(frame.sp + 0x18) = -x3;
    f32(self + 0x80) = x0;
    f32(self + 0x84) = x1;
    i32(self + 0x7C) = b;
    i32(self + 0x78) = c;
    i32(self + 0x88) = 0x53504852;
    i32(self + 0x90) = 0x64;
    i32(self + 0x94) = 0x3FAF78;
    i32(self + 0x8C) = 0;
    int32_t v32 = i32(frame.sp + 0x18);
    u64(self + 0x9C) = u64(frame.sp + 0x10);
    i32(self + 0xA4) = v32;
    f32(self + 0x98) = x2;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xAC) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xC4) = 0;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    i32(self + 0xC0) = 0;
    return ret(self);
}
DECOMP_PORT(0019E200, 0)

static void decomp_0019E368(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 0.6f;
    f32(self + 0x34) = 0.6f;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x58) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x5C) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x68) = 0;
    i32(self + 0x10) = 0x54554245;
    i32(self + 0x74) = 0;
    i32(self + 0x14) = 0;
    i32(self + 4) = b;
    i32(self + 0x1C) = 0x3FADF0;
    i32(self + 0x18) = 0x64;
    f32(self + 0x84) = 0.6f;
    i32(self + 0x38) = 0x53504852;
    i32(self + 0x3C) = 0;
    f32(self + 0x80) = 1.0f;
    i32(self + 0x2C) = b;
    i32(self + 0x40) = 0x64;
    i32(self + 0x44) = 0x3FAF78;
    i32(self + 0x7C) = b;
    i32(self + 0x88) = 0x53504852;
    i32(self + 0x90) = 0x64;
    i32(self + 0x94) = 0x3FAF78;
    i32(self + 0x70) = 0;
    i32(self + 0x8C) = 0;
    i32(self) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xAC) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xC4) = 0;
    i32(frame.sp) = 0;
    Num r25 = f32(self + 0x24);
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = r25;
    i32(self + 0xC0) = 0;
    int32_t v27 = i32(frame.sp + 8);
    u64(self + 0x4C) = u64(frame.sp);
    i32(self + 0x54) = v27;
    i32(frame.sp) = 0;
    Num r28 = f32(self + 0x24);
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = -r28;
    int32_t v31 = i32(frame.sp + 8);
    u64(self + 0x9C) = u64(frame.sp);
    i32(self + 0xA4) = v31;
    return ret(self);
}
DECOMP_PORT(0019E368, kDiffNoResult)

static void decomp_0019E4C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0019BEF0, 0x19E4E0, self + 0x28, b);
    call(f_0019BEF0, 0x19E4EC, self + 0x78, b);
    return tail(frame, f_0019E080, self, b);
}
DECOMP_PORT(0019E4C0, 0)

static void decomp_0019E508(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r1 = f32(self + 0x48);
    f32(frame.sp + 0x28) = r1;
    f32(frame.sp + 0x20) = r1;
    f32(frame.sp + 0x24) = r1;
    int32_t v5 = i32(self + 0x60);
    u64(frame.sp + 0x10) = u64(self + 0x58);
    i32(frame.sp + 0x18) = v5;
    Num r6 = f32(frame.sp + 0x10);
    Num r7 = f32(frame.sp + 0x14);
    Num r8 = f32(frame.sp + 0x18);
    Num r9 = f32(frame.sp + 0x20);
    Num r10 = f32(frame.sp + 0x24);
    Num r11 = f32(frame.sp + 0x28);
    f32(b) = r6 - r9;
    f32(b + 4) = r7 - r10;
    f32(b + 8) = r8 - r11;
    f32(frame.sp) = r6 + r9;
    Num r19 = f32(self + 0x98);
    f32(frame.sp + 4) = r7 + r10;
    f32(frame.sp + 0x48) = r19;
    f32(frame.sp + 0x40) = r19;
    f32(frame.sp + 0x44) = r19;
    f32(frame.sp + 8) = r8 + r11;
    uint64_t v20 = u64(self + 0xA8);
    int32_t v21 = i32(self + 0xB0);
    u64(frame.sp + 0x30) = v20;
    i32(frame.sp + 0x38) = v21;
    Num r22 = f32(frame.sp + 0x40);
    Num r23 = f32(frame.sp + 0x30);
    Num r24 = f32(frame.sp + 0x44);
    Num r25 = f32(frame.sp + 0x34);
    Num r27 = f32(frame.sp + 0x48);
    Num r29 = f32(frame.sp + 0x38);
    f32(frame.sp + 0x10) = r23 - r22;
    Num r33 = r29 + r27;
    f32(frame.sp + 0x14) = r25 - r24;
    f32(frame.sp + 0x18) = r29 - r27;
    f32(c) = r23 + r22;
    f32(c + 8) = r33;
    f32(c + 4) = r25 + r24;
    return ret_f(r33, v20);
}
DECOMP_PORT(0019E508, kDiffFloatRet)

static void decomp_0019E5F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4;
    int32_t v8;
    int32_t v9;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    Num r28;
    Num r30;
    int32_t v31;
    int32_t v32;
    int32_t v35;
    int32_t v36;
    v4 = 0x504F4C59;
    v8 = b;
    v9 = i32(v8 + 0x10);
    if (v9 != 0x504F4C59) {
        if ((uint32_t)v4 >= (uint32_t)v9) {
            if (v9 == 0x464C5352) {
                f32(v8 + 0x20) = call_f(f_001A1CB0, 0x19E6CC, v8, i32(self + 4) + 0x24);
                goto L19E6D0;
            }
            if ((uint32_t)0x464C5352 < (uint32_t)v9) {
                if (v9 != 0x47525550) goto L19E7D4;
                v8 = i32(v8 + 0x68);
                v25 = self + 0x28;
                v35 = i32(self + 4);
                v36 = i32(v8 + 4);
                v27 = v8;
                r28 = f32(v35 + 0x24);
                r30 = f32(v36 + 0x24);
                v31 = v35 + 0x24;
                v32 = v36 + 0x24;
            } else {
                if (v9 != 0x424F5820) goto L19E7D4;
                v24 = i32(self + 4);
                v25 = self + 0x28;
                v26 = i32(v8 + 4);
                v27 = v8;
                r28 = f32(v24 + 0x24);
                r30 = f32(v26 + 0x24);
                v31 = v24 + 0x24;
                v32 = v26 + 0x24;
            }
            f32(frame.sp) = r28 - r30;
            f32(frame.sp + 4) = f32(v31 + 4) - f32(v32 + 4);
            f32(frame.sp + 8) = f32(v31 + 8) - f32(v32 + 8);
            call(f_0019A5A0, 0x19E7AC, v25, v27, 0, 0);
            call(f_0019A5A0, 0x19E7C0, self + 0x78, v8, 0, 0);
            v4 = call(f_0019BB70, 0x19E7CC, self, v8);
            return ret(v4);
        }
        v4 = (uint32_t)0x52494E47 < (uint32_t)v9;
        if (v9 == 0x52494E47) return ret(v4);
        if (v4 != 0) {
            if (v9 == 0x53504852) goto L19E6D0;
            if (v9 == 0x54554245) {
                v4 = call(f_0019B790, 0x19E74C, self, v8);
                return ret(v4);
            }
        } else {
            v4 = 0x52414744;
            if (v9 == 0x52414744) return ret(v4);
        }
L19E7D4:
        v4 = call(f_00331E48, 0x19E7DC, 0x3FABD8 /* "Unsupported collision type: Tube-%x" */, v9);
        return ret(v4);
L19E6D0:
        v4 = call(f_0019A1C0, 0x19E6DC, v8, self);
        if (v4 == 0) {
            call(f_0019A030, 0x19E6F8, v8, self + 0x28, 0, 0);
            v4 = call(f_0019A030, 0x19E70C, v8, self + 0x78, 0, 0);
        }
    }
    return ret(v4);
}
DECOMP_PORT(0019E5F8, 0)

static void decomp_0019E7F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0019C458, 0x19E808, self + 0x28);
    return tail(frame, f_0019C458, self + 0x78);
}
DECOMP_PORT(0019E7F0, 0)

static void decomp_0019E820(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x19E850, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 0x20;
    i32(frame.sp + 8) = 0x3FAB50;
    call(f_003A5FD0, 0x19E87C, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 4;
    i32(frame.sp + 0xC) = self + 0x24;
    i32(frame.sp + 0x14) = 0x3FAB58;
    call(f_003A5FD0, 0x19E8A4, frame.sp + 0x18, 0, 0xC);
    i32(frame.sp + 0x1C) = 4;
    i32(frame.sp + 0x18) = self + 0x28;
    i32(frame.sp + 0x20) = 0x3FAB60;
    call(f_003A5FD0, 0x19E8CC, frame.sp + 0x24, 0, 0xC);
    i32(frame.sp + 0x28) = 4;
    i32(frame.sp + 0x24) = self + 0x2C;
    i32(frame.sp + 0x2C) = 0x3FAC00 /* "sphere_radius" */;
    call(f_003A5FD0, 0x19E8F4, frame.sp + 0x30, 0, 0xC);
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x30) = self + 0x30;
    i32(frame.sp + 0x38) = 0x3FAC10 /* "box_flags" */;
    call(f_003A5FD0, 0x19E91C, frame.sp + 0x3C, 0, 0xC);
    call_at(i32(i32(b) + 8), 0x19E930, b, frame.sp);
    call(f_003A5FD0, 0x19E944, frame.sp + 0x50, 0, 0xC);
    i32(frame.sp + 0x50) = self + 8;
    i32(frame.sp + 0x54) = 4;
    i32(frame.sp + 0x58) = 0x3FAA80 /* "spring" */;
    call(f_003A5FD0, 0x19E96C, frame.sp + 0x5C, 0, 0xC);
    i32(frame.sp + 0x5C) = self + 0xC;
    i32(frame.sp + 0x60) = 4;
    i32(frame.sp + 0x64) = 0x3FAA88 /* "friction" */;
    call(f_003A5FD0, 0x19E994, frame.sp + 0x68, 0, 0xC);
    i32(frame.sp + 0x68) = self + 0x10;
    i32(frame.sp + 0x6C) = 4;
    i32(frame.sp + 0x70) = 0x3FAA98 /* "type" */;
    call(f_003A5FD0, 0x19E9BC, frame.sp + 0x74, 0, 0xC);
    i32(frame.sp + 0x74) = self + 0x18;
    i32(frame.sp + 0x78) = 4;
    i32(frame.sp + 0x7C) = 0x3FAAA0 /* "surface_type" */;
    call(f_003A5FD0, 0x19E9E4, frame.sp + 0x80, 0, 0xC);
    return ret(call_at(i32(i32(b) + 8), 0x19E9F8, b, frame.sp + 0x50));
}
DECOMP_PORT(0019E820, 0)

static void decomp_0019EA18(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v9 = i32(b + 0x10);
    if (v9 == 0x47525550) {
        v16 = call_at(i32(i32(b + 0x1C) + 0x14), 0x19EB4C, b, self);
    } else {
        if ((uint32_t)0x47525550 < (uint32_t)v9) {
            if (v9 != 0x53504852) {
                v16 = 0x54554245;
                if (v9 != 0x54554245) return ret(v16);
                int32_t v34 = i32(b + 4);
                int32_t v36 = i32(self + 4);
                f32(frame.sp) = f32(v34 + 0x24) - f32(v36 + 0x24);
                f32(frame.sp + 4) = f32(v34 + 0x28) - f32(v36 + 0x28);
                f32(frame.sp + 8) = f32(v34 + 0x2C) - f32(v36 + 0x2C);
                call(f_0019A5A0, 0x19EB10, b + 0x28, self, 0, 0);
                call(f_0019A5A0, 0x19EB24, b + 0x78, self, 0, 0);
                v16 = call(f_0019BB70, 0x19EB30, b, self);
                return ret(v16);
            }
        } else {
            v16 = 0x464C5352;
            if (v9 != 0x464C5352) return ret(v16);
            call(f_0019EB60, 0x19EA90, frame.sp, self);
            f32(b + 0x20) = call_f(f_001A1CB0, 0x19EA9C, b, frame.sp);
        }
        v16 = call(f_0019A5A0, 0x19EAB4, b, self, 0, 0);
    }
    return ret(v16);
}
DECOMP_PORT(0019EA18, 0)

static void decomp_0019EB60(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b);
    if (v1 == 0) {
        int32_t v65 = i32(b + 4);
        int32_t v67 = i32(v65 + 0x2C);
        u64(frame.sp) = u64(v65 + 0x24);
        i32(frame.sp + 8) = v67;
    } else {
        int32_t v4 = i32(b + 4);
        if (frame.sp != v1 + 0x28) {
            f32(frame.sp) = f32(v1 + 0x28) * f32(v4) + f32(v1 + 0x2C) * f32(v4 + 0xC) + f32(v1 + 0x30) * f32(v4 + 0x18);
            f32(frame.sp + 4) = f32(v1 + 0x28) * f32(v4 + 4) + f32(v1 + 0x2C) * f32(v4 + 0x10) + f32(v1 + 0x30) * f32(v4 + 0x1C);
            f32(frame.sp + 8) = f32(v1 + 0x28) * f32(v4 + 8) + f32(v1 + 0x2C) * f32(v4 + 0x14) + f32(v1 + 0x30) * f32(v4 + 0x20);
        } else {
            Num r9 = f32(frame.sp);
            Num r11 = f32(frame.sp + 4);
            Num r12 = f32(frame.sp + 8);
            Num r16 = f32(v4 + 4);
            Num r17 = f32(v4 + 0x1C);
            Num r18 = f32(v4 + 0x10);
            Num r22 = f32(v4 + 8);
            Num r23 = f32(v4 + 0x14);
            Num r24 = f32(v4 + 0x20);
            f32(frame.sp) = r9 * f32(v4) + r11 * f32(v4 + 0xC) + r12 * f32(v4 + 0x18);
            f32(frame.sp + 4) = r9 * r16 + r11 * r18 + r12 * r17;
            f32(frame.sp + 8) = r9 * r22 + r11 * r23 + r12 * r24;
        }
        f32(frame.sp) = f32(frame.sp) + f32(v4 + 0x24);
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v4 + 0x28);
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v4 + 0x2C);
    }
    int32_t v69 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v69;
    return ret(self);
}
DECOMP_PORT(0019EB60, kDiffNoResult)

static void decomp_0019ECD0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v78;
    Num r92;
    Num r1 = f32(self + 0x20);
    Num r4 = f32(self + 0x24);
    Num r6 = -r1;
    Num r7 = f32(self + 0x28);
    f32(frame.sp) = r1;
    Num r8 = -r4;
    f32(frame.sp + 4) = r4;
    Num r9 = -r7;
    f32(frame.sp + 8) = r7;
    f32(frame.sp + 0xC) = r6;
    f32(frame.sp + 0x14) = r7;
    int32_t v12 = frame.sp;
    f32(frame.sp + 0x10) = r4;
    f32(frame.sp + 0x18) = r1;
    f32(frame.sp + 0x20) = r7;
    f32(frame.sp + 0x1C) = r8;
    f32(frame.sp + 0x24) = r6;
    f32(frame.sp + 0x2C) = r7;
    f32(frame.sp + 0x28) = r8;
    f32(frame.sp + 0x30) = r1;
    f32(frame.sp + 0x38) = r9;
    f32(frame.sp + 0x34) = r4;
    f32(frame.sp + 0x3C) = r6;
    f32(frame.sp + 0x40) = r4;
    f32(frame.sp + 0x44) = r9;
    f32(frame.sp + 0x48) = r1;
    f32(frame.sp + 0x50) = r9;
    f32(frame.sp + 0x4C) = r8;
    f32(frame.sp + 0x54) = r6;
    f32(frame.sp + 0x5C) = r9;
    int32_t v19 = i32(self + 4);
    f32(frame.sp + 0x58) = r8;
    int32_t v21 = i32(v19 + 0x2C);
    u64(b) = u64(v19 + 0x24);
    i32(b + 8) = v21;
    int32_t v23 = i32(self + 4);
    int32_t v25 = i32(v23 + 0x2C);
    u64(c) = u64(v23 + 0x24);
    i32(c + 8) = v25;
    int32_t v27 = i32(self + 4);
    for (;;) {
        Num r29 = f32(v27);
        if (frame.sp + 0x60 != v12) {
            f32(frame.sp + 0x60) = f32(v12) * r29 + f32(v12 + 4) * f32(v27 + 0xC) + f32(v12 + 8) * f32(v27 + 0x18);
            f32(frame.sp + 0x64) = f32(v12) * f32(v27 + 4) + f32(v12 + 4) * f32(v27 + 0x10) + f32(v12 + 8) * f32(v27 + 0x1C);
            f32(frame.sp + 0x68) = f32(v12) * f32(v27 + 8) + f32(v12 + 4) * f32(v27 + 0x14) + f32(v12 + 8) * f32(v27 + 0x20);
        } else {
            Num r30 = f32(v12 + 4);
            Num r31 = f32(v12 + 8);
            Num r34 = f32(frame.sp + 0x60);
            Num r38 = f32(v27 + 4);
            Num r39 = f32(v27 + 0x1C);
            Num r40 = f32(v27 + 0x10);
            Num r44 = f32(v27 + 8);
            Num r45 = f32(v27 + 0x14);
            Num r46 = f32(v27 + 0x20);
            f32(frame.sp + 0x60) = r34 * r29 + r30 * f32(v27 + 0xC) + r31 * f32(v27 + 0x18);
            f32(frame.sp + 0x64) = r34 * r38 + r30 * r40 + r31 * r39;
            f32(frame.sp + 0x68) = r34 * r44 + r30 * r45 + r31 * r46;
        }
        v12 += 0xC;
        v78 = v12 < frame.sp + 0x60;
        Num r79 = f32(b + 4);
        Num r80 = f32(frame.sp + 0x60) + f32(v27 + 0x24);
        Num r82 = f32(frame.sp + 0x68);
        Num r83 = f32(b);
        f32(frame.sp + 0x60) = r80;
        Num r86 = f32(b + 8);
        Num r87 = f32(frame.sp + 0x64) + f32(v27 + 0x28);
        f32(frame.sp + 0x64) = r87;
        Num r89 = f32(v27 + 0x2C);
        f32(b + 4) = min(r87, r79);
        Num r90 = r82 + r89;
        f32(b) = min(r80, r83);
        f32(frame.sp + 0x68) = r90;
        f32(b + 8) = min(r90, r86);
        r92 = f32(c);
        f32(c) = max(r80, r92);
        f32(c + 4) = max(r87, f32(c + 4));
        f32(c + 8) = max(r90, f32(c + 8));
        if (v78 == 0) return ret_f(r92, v78);
    }
}
DECOMP_PORT(0019ECD0, kDiffFloatRet)

static void decomp_0019EF20(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    int32_t v13 = i32(b + 0x10);
    if (v13 != 0x47525550) {
        if (v13 != 0x424F5820) {
            v20 = 0x504F4C59;
            if (v13 == 0x504F4C59) {
                int32_t v122 = i32(self + 0x2C);
                i32(frame.sp + 0x60) = 0;
                int32_t i = 0;
                call(f_001E6AA0, 0x19F1F8, v122, frame.sp + 0x60, frame.sp + 0x64, frame.sp + 0x68);
                v20 = i32(frame.sp + 0x60);
                if (v20 > 0) {
                    v20 = 0xC;
                    for (;;) {
                        int32_t v136 = i * v20;
                        i32(frame.sp + 0x30) = 0;
                        i32(frame.sp + 0x34) = 0;
                        i32(frame.sp + 0x38) = 0;
                        int32_t v145 = call(f_00198D10, 0x19F248, i32(frame.sp + 0x64) + v136, b, frame.sp + 0x10, frame.sp + 0x6C, frame.sp + 0x20, frame.sp + 0x30, Num(0.25f));
                        Num r148 = f32(frame.sp + 0x6C);
                        if (v145 != 0) {
                            int32_t v152 = v136 + i32(frame.sp + 0x64);
                            f32(v152) = f32(v152) + f32(frame.sp + 0x20) * r148;
                            f32(v152 + 4) = f32(v152 + 4) + f32(frame.sp + 0x24) * r148;
                            f32(v152 + 8) = f32(v152 + 8) + f32(frame.sp + 0x28) * r148;
                        }
                        ++i;
                        v20 = 0xC;
                        if (i >= i32(frame.sp + 0x60)) break;
                    }
                }
            }
        } else {
            int32_t v83 = i32(self + 4);
            int32_t v84 = i32(b + 4);
            v20 = v83 + 0x24;
            Num r89 = f32(v83 + 0x24) - f32(v84 + 0x24);
            Num r91 = f32(self + 0x20) + f32(b + 0x2C);
            f32(frame.sp + 0x10) = r89;
            Num r95 = f32(v20 + 4) - f32(v84 + 0x28);
            f32(frame.sp + 0x14) = r95;
            Num r98 = f32(v20 + 8) - f32(v84 + 0x2C);
            f32(frame.sp + 0x18) = r98;
            if (r89 * r89 + r95 * r95 + r98 * r98 < r91 * r91) {
                i32(frame.sp + 0x10) = 0;
                i32(frame.sp + 0x14) = 0;
                i32(frame.sp + 0x18) = 0;
                int32_t v104 = i32(b);
                i32(frame.sp + 0x20) = 0;
                i32(frame.sp + 0x24) = 0;
                i32(frame.sp + 0x28) = 0;
                if (v104 != 0) {
                    int32_t v106 = i32(v104 + 0x10C);
                    u64(frame.sp + 0x10) = u64(v104 + 0x104);
                    i32(frame.sp + 0x18) = v106;
                    int32_t v108 = i32(v104 + 0x118);
                    u64(frame.sp + 0x20) = u64(v104 + 0x110);
                    i32(frame.sp + 0x28) = v108;
                }
                Num r109 = f32(b + 0x28);
                Num r113 = f32(b + 0x24);
                int32_t v115 = i32(self + 0x2C);
                f32(frame.sp + 0x30) = f32(b + 0x20);
                f32(frame.sp + 0x34) = r113;
                f32(frame.sp + 0x38) = r109;
                i32(frame.sp) = 0;
                v20 = call(f_001E3750, 0x19F1C8, v115, v84, frame.sp + 0x30, frame.sp + 0x10, kKeep, 0, -1, 0);
            }
        }
    } else {
        int32_t v16 = i32(self + 4);
        int32_t v17 = i32(b + 4);
        v20 = v16 + 0x24;
        Num r23 = f32(v16 + 0x24) - f32(v17 + 0x24);
        Num r25 = f32(self + 0x20) + f32(b + 0x64);
        f32(frame.sp + 0x10) = r23;
        Num r29 = f32(v20 + 4) - f32(v17 + 0x28);
        f32(frame.sp + 0x14) = r29;
        Num r32 = f32(v20 + 8) - f32(v17 + 0x2C);
        f32(frame.sp + 0x18) = r32;
        if (r23 * r23 + r29 * r29 + r32 * r32 < r25 * r25) {
            i32(frame.sp + 0x10) = 0;
            i32(frame.sp + 0x14) = 0;
            i32(frame.sp + 0x18) = 0;
            int32_t v38 = i32(b);
            int32_t v39 = i32(b + 0x68);
            i32(frame.sp + 0x20) = 0;
            i32(frame.sp + 0x24) = 0;
            i32(frame.sp + 0x28) = 0;
            if (v38 != 0) {
                int32_t v41 = i32(v38 + 0x10C);
                u64(frame.sp + 0x10) = u64(v38 + 0x104);
                i32(frame.sp + 0x18) = v41;
                int32_t v43 = i32(v38 + 0x118);
                u64(frame.sp + 0x20) = u64(v38 + 0x110);
                i32(frame.sp + 0x28) = v43;
            }
            Num r44 = f32(v39 + 0x28);
            Num r48 = f32(v39 + 0x24);
            int32_t v50 = i32(self + 0x28);
            int32_t v52 = i32(self + 0x2C);
            int32_t v54 = i32(self + 0x24);
            int32_t v55 = i32(v39 + 4);
            f32(frame.sp + 0x50) = f32(v39 + 0x20);
            f32(frame.sp + 0x54) = r48;
            f32(frame.sp + 0x58) = r44;
            i32(frame.sp) = frame.sp + 0x40;
            v20 = call(f_001E3750, 0x19F060, v52, v55, frame.sp + 0x50, frame.sp + 0x10, kKeep, v54, v50, frame.sp + 0x30);
            Num r59 = f32(frame.sp + 0x40);
            Num r60 = f32(frame.sp + 0x44);
            Num r61 = f32(frame.sp + 0x48);
            if (10.0f < r59 * r59 + r60 * r60 + r61 * r61) {
                i32(frame.sp + 0x50) = 0;
                f32(frame.sp + 0x54) = 1.0f;
                i32(frame.sp + 0x58) = 0;
                v20 = call(f_001BC968, 0x19F0BC, b, 0, frame.sp + 0x30, frame.sp + 0x40, frame.sp + 0x50, 0x6E);
            }
        }
    }
    return ret(v20);
}
DECOMP_PORT(0019EF20, 0)

static void decomp_0019F2D0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x19F300, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 0x20;
    i32(frame.sp + 8) = 0x3FAC20 /* "inner_radius" */;
    call(f_003A5FD0, 0x19F32C, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 4;
    i32(frame.sp + 0xC) = self + 0x24;
    i32(frame.sp + 0x14) = 0x3FAC30 /* "ring_radius" */;
    call(f_003A5FD0, 0x19F354, frame.sp + 0x18, 0, 0xC);
    call_at(i32(i32(b) + 8), 0x19F368, b, frame.sp);
    call(f_003A5FD0, 0x19F37C, frame.sp + 0x30, 0, 0xC);
    i32(frame.sp + 0x30) = self + 8;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x38) = 0x3FAA80 /* "spring" */;
    call(f_003A5FD0, 0x19F3A4, frame.sp + 0x3C, 0, 0xC);
    i32(frame.sp + 0x3C) = self + 0xC;
    i32(frame.sp + 0x40) = 4;
    i32(frame.sp + 0x44) = 0x3FAA88 /* "friction" */;
    call(f_003A5FD0, 0x19F3CC, frame.sp + 0x48, 0, 0xC);
    i32(frame.sp + 0x48) = self + 0x10;
    i32(frame.sp + 0x4C) = 4;
    i32(frame.sp + 0x50) = 0x3FAA98 /* "type" */;
    call(f_003A5FD0, 0x19F3F4, frame.sp + 0x54, 0, 0xC);
    i32(frame.sp + 0x54) = self + 0x18;
    i32(frame.sp + 0x58) = 4;
    i32(frame.sp + 0x5C) = 0x3FAAA0 /* "surface_type" */;
    call(f_003A5FD0, 0x19F41C, frame.sp + 0x60, 0, 0xC);
    return ret(call_at(i32(i32(b) + 8), 0x19F430, b, frame.sp + 0x30));
}
DECOMP_PORT(0019F2D0, 0)

static void decomp_0019F450(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v11 = i32(b + 0x10);
    if (v11 != 0x47525550) {
        if ((uint32_t)0x47525550 < (uint32_t)v11) {
            if (v11 == 0x52414744) {
                v32 = 1;
                if (i32(0x482728) != 0) return ret(v32);
                i32(0x482728) = v32;
                v32 = call(f_00331E48, 0x19F5A8, 0x3FAC40, 0x3FAC70 /* "Unsupported collision type: Ring-Ragdoll" */);
                return ret(v32);
            }
            if ((uint32_t)0x52414744 < (uint32_t)v11) {
                if (v11 == 0x53504852) return tail(frame, f_0019AF60, b, self);
            } else {
                v32 = 0x504F4C59;
                if (v11 == 0x504F4C59) return ret(v32);
            }
        } else {
            if (v11 == 0x424F5820) {
                v32 = 1;
                if (i32(0x482724) != 0) return ret(v32);
                i32(0x482724) = v32;
                v32 = call(f_00331E48, 0x19F574, 0x3FAC40, 0x3FAC48 /* "Unsupported collision type: Ring-box" */);
                return ret(v32);
            }
            if (v11 == 0x464C5352) {
                f32(b + 0x20) = call_f(f_001A1CB0, 0x19F5C0, b, i32(self + 4) + 0x24);
                v32 = call(f_0019AF60, 0x19F5D0, b, self);
                return ret(v32);
            }
        }
        return tail(frame, f_00331DF0, 0x3FACA0 /* "Unsupported collision type: Ring-%x" */, v11);
    }
    v32 = i32(b + 0x60);
    int32_t i = 0;
    if (v32 > 0) {
        v32 = i * 4;
        for (;;) {
            ++i;
            call(f_0019AF60, 0x19F534, i32(b + v32 + 0x20), self);
            v32 = i * 4;
            if (i >= i32(b + 0x60)) break;
        }
    }
    return ret(v32);
}
DECOMP_PORT(0019F450, 0)

static void decomp_0019F618(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v77;
    Num r91;
    Num r1 = f32(self + 0x24);
    Num r6 = -r1;
    int32_t v7 = i32(self + 4);
    Num r8 = f32(self + 0x20) + r1;
    int32_t v11 = frame.sp;
    f32(frame.sp + 8) = r6;
    Num r12 = -r8;
    f32(frame.sp) = r12;
    f32(frame.sp + 4) = r12;
    f32(frame.sp + 0xC) = r12;
    f32(frame.sp + 0x14) = r1;
    f32(frame.sp + 0x10) = r12;
    f32(frame.sp + 0x18) = r12;
    f32(frame.sp + 0x20) = r6;
    f32(frame.sp + 0x1C) = r8;
    f32(frame.sp + 0x24) = r12;
    f32(frame.sp + 0x2C) = r1;
    f32(frame.sp + 0x28) = r8;
    f32(frame.sp + 0x30) = r8;
    f32(frame.sp + 0x38) = r6;
    f32(frame.sp + 0x34) = r12;
    f32(frame.sp + 0x3C) = r8;
    f32(frame.sp + 0x40) = r12;
    f32(frame.sp + 0x44) = r1;
    f32(frame.sp + 0x48) = r8;
    f32(frame.sp + 0x50) = r6;
    f32(frame.sp + 0x4C) = r8;
    f32(frame.sp + 0x54) = r8;
    f32(frame.sp + 0x5C) = r1;
    f32(frame.sp + 0x58) = r8;
    int32_t v20 = i32(v7 + 0x2C);
    u64(b) = u64(v7 + 0x24);
    i32(b + 8) = v20;
    int32_t v22 = i32(self + 4);
    int32_t v24 = i32(v22 + 0x2C);
    u64(c) = u64(v22 + 0x24);
    i32(c + 8) = v24;
    int32_t v26 = i32(self + 4);
    for (;;) {
        Num r28 = f32(v26);
        if (frame.sp + 0x60 != v11) {
            f32(frame.sp + 0x60) = f32(v11) * r28 + f32(v11 + 4) * f32(v26 + 0xC) + f32(v11 + 8) * f32(v26 + 0x18);
            f32(frame.sp + 0x64) = f32(v11) * f32(v26 + 4) + f32(v11 + 4) * f32(v26 + 0x10) + f32(v11 + 8) * f32(v26 + 0x1C);
            f32(frame.sp + 0x68) = f32(v11) * f32(v26 + 8) + f32(v11 + 4) * f32(v26 + 0x14) + f32(v11 + 8) * f32(v26 + 0x20);
        } else {
            Num r29 = f32(v11 + 4);
            Num r30 = f32(v11 + 8);
            Num r33 = f32(frame.sp + 0x60);
            Num r37 = f32(v26 + 4);
            Num r38 = f32(v26 + 0x1C);
            Num r39 = f32(v26 + 0x10);
            Num r43 = f32(v26 + 8);
            Num r44 = f32(v26 + 0x14);
            Num r45 = f32(v26 + 0x20);
            f32(frame.sp + 0x60) = r33 * r28 + r29 * f32(v26 + 0xC) + r30 * f32(v26 + 0x18);
            f32(frame.sp + 0x64) = r33 * r37 + r29 * r39 + r30 * r38;
            f32(frame.sp + 0x68) = r33 * r43 + r29 * r44 + r30 * r45;
        }
        v11 += 0xC;
        v77 = v11 < frame.sp + 0x60;
        Num r78 = f32(b + 4);
        Num r79 = f32(frame.sp + 0x60) + f32(v26 + 0x24);
        Num r81 = f32(frame.sp + 0x68);
        Num r82 = f32(b);
        f32(frame.sp + 0x60) = r79;
        Num r85 = f32(b + 8);
        Num r86 = f32(frame.sp + 0x64) + f32(v26 + 0x28);
        f32(frame.sp + 0x64) = r86;
        Num r88 = f32(v26 + 0x2C);
        f32(b + 4) = min(r86, r78);
        Num r89 = r81 + r88;
        f32(b) = min(r79, r82);
        f32(frame.sp + 0x68) = r89;
        f32(b + 8) = min(r89, r85);
        r91 = f32(c);
        f32(c) = max(r79, r91);
        f32(c + 4) = max(r86, f32(c + 4));
        f32(c + 8) = max(r89, f32(c + 8));
        if (v77 == 0) return ret_f(r91, v77);
    }
}
DECOMP_PORT(0019F618, kDiffFloatRet)

static void decomp_0019F860(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v134;
    int32_t v16;
    int32_t v147;
    int32_t v21;
    int32_t v152;
    int32_t v25;
    int32_t v31;
    int32_t v163;
    int32_t v46;
    int32_t v58;
    int32_t v59;
    int32_t v64;
    int32_t v87;
    int32_t v96;
    int32_t v107;
    int32_t v112;
    int32_t v126;
    v16 = 0;
    v21 = call(f_00134DD0, 0x19F8AC, b);
    i32(self + 0x98) = 0;
    v25 = i32(v21);
    i32(self + 0xB8) = 0;
    v31 = call_at(i32(v25 + 8), 0x19F8D0, v21, 0x3FACC8 /* "extents" */);
    call_at(i32(i32(v31) + 0x34), 0x19F8F0, frame.sp, v31, 0x3FACD0 /* "min" */);
    v46 = i32(frame.sp + 8);
    u64(self + 0x20) = u64(frame.sp);
    i32(self + 0x28) = v46;
    call_at(i32(i32(v31) + 0x34), 0x19F924, frame.sp, v31, 0x3FACD8 /* "max" */);
    v58 = i32(frame.sp + 8);
    u64(self + 0x2C) = u64(frame.sp);
    i32(self + 0x34) = v58;
    v59 = i32(v21);
    for (;;) {
        v64 = call_at(i32(v59 + 0xC), 0x19FAA4, v21, v16);
        if (v64 == 0) return ret(call(f_00134D60, 0x19FAB8, v21));
        v87 = call_at(i32(i32(v64) + 8), 0x19F954, v64);
        if (call(f_003A7648, 0x19F964, v87, 0x3FACE0 /* "plane" */) != 0) {
            v126 = call_at(i32(i32(v64) + 8), 0x19F9E4, v64);
            if (call(f_003A7648, 0x19F9F0, v126, 0x3FACF8 /* "curve" */) != 0) {
                ++v16;
                goto L19FA90;
            }
            v134 = i32(self + 0xB8);
            i32(self + 0xB8) = v134 + 1;
            v147 = self + v134 * 0x1C + 0x9C;
            call_at(i32(i32(v64) + 0x34), 0x19FA2C, frame.sp, v64, 0x3FAD00 /* "center" */);
            v152 = i32(frame.sp + 8);
            u64(v147) = u64(frame.sp);
            i32(v147 + 8) = v152;
            call_at(i32(i32(v64) + 0x34), 0x19FA5C, frame.sp, v64, 0x3FAD08 /* "axis" */);
            v163 = i32(frame.sp + 8);
            u64(v147 + 0xC) = u64(frame.sp);
            i32(v147 + 0x14) = v163;
            f32(v147 + 0x18) = call_f_at(i32(i32(v64) + 0x24), 0x19FA88, v64, 0x3FAAB0 /* "radius" */);
        } else {
            v96 = i32(self + 0x98);
            i32(self + 0x98) = v96 + 1;
            v107 = self + v96 * 0x10 + 0x38;
            call_at(i32(i32(v64) + 0x34), 0x19F9A0, frame.sp, v64, 0x3FACE8);
            v112 = i32(frame.sp + 8);
            u64(v107) = u64(frame.sp);
            i32(v107 + 8) = v112;
            f32(v107 + 0xC) = call_f_at(i32(i32(v64) + 0x24), 0x19F9D0, v64, 0x3FACF0);
        }
        ++v16;
L19FA90:
        v59 = i32(v21);
    }
}
DECOMP_PORT(0019F860, kDiffNoResult)

static void decomp_0019FAE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r31;
    int32_t v3 = i32(self + 4);
    Num r4 = f32(self + 0x2C);
    if (frame.sp != self + 0x20) {
        Num r32 = f32(self + 0x20);
        Num r33 = f32(self + 0x28);
        Num r34 = f32(self + 0x24);
        f32(frame.sp) = r32 * f32(v3) + r34 * f32(v3 + 0xC) + r33 * f32(v3 + 0x18);
        f32(frame.sp + 4) = r32 * f32(v3 + 4) + r34 * f32(v3 + 0x10) + r33 * f32(v3 + 0x1C);
        r31 = r32 * f32(v3 + 8) + r34 * f32(v3 + 0x14) + r33 * f32(v3 + 0x20);
    } else {
        Num r13 = f32(frame.sp);
        Num r15 = f32(frame.sp + 4);
        Num r16 = f32(frame.sp + 8);
        Num r20 = f32(v3 + 4);
        Num r21 = f32(v3 + 0x1C);
        Num r22 = f32(v3 + 0x10);
        r31 = r13 * f32(v3 + 8) + r15 * f32(v3 + 0x14) + r16 * f32(v3 + 0x20);
        f32(frame.sp) = r13 * f32(v3) + r15 * f32(v3 + 0xC) + r16 * f32(v3 + 0x18);
        f32(frame.sp + 4) = r13 * r20 + r15 * r22 + r16 * r21;
    }
    f32(frame.sp + 8) = r31;
    f32(frame.sp) = f32(frame.sp) + f32(v3 + 0x24);
    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v3 + 0x28);
    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v3 + 0x2C);
    if (frame.sp + 0xC != self + 0x2C) {
        Num r82 = f32(self + 0x34);
        Num r83 = f32(self + 0x30);
        f32(frame.sp + 0xC) = r4 * f32(v3) + r83 * f32(v3 + 0xC) + r82 * f32(v3 + 0x18);
        f32(frame.sp + 0x10) = r4 * f32(v3 + 4) + r83 * f32(v3 + 0x10) + r82 * f32(v3 + 0x1C);
        f32(frame.sp + 0x14) = r4 * f32(v3 + 8) + r83 * f32(v3 + 0x14) + r82 * f32(v3 + 0x20);
    } else {
        Num r62 = f32(self + 0x34);
        Num r63 = f32(self + 0x30);
        Num r67 = f32(v3 + 4);
        Num r71 = f32(v3 + 0x10);
        Num r72 = f32(v3 + 0x1C);
        Num r73 = f32(v3 + 8);
        Num r77 = f32(v3 + 0x14);
        Num r78 = f32(v3 + 0x20);
        f32(frame.sp + 0xC) = r4 * f32(v3) + r63 * f32(v3 + 0xC) + r62 * f32(v3 + 0x18);
        f32(frame.sp + 0x10) = r4 * r67 + r63 * r71 + r62 * r72;
        f32(frame.sp + 0x14) = r4 * r73 + r63 * r77 + r62 * r78;
    }
    Num r106 = f32(frame.sp + 0xC) + f32(v3 + 0x24);
    f32(frame.sp + 0xC) = r106;
    f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + f32(v3 + 0x28);
    f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(v3 + 0x2C);
    int32_t v113 = i32(frame.sp + 8);
    u64(c) = u64(frame.sp);
    i32(c + 8) = v113;
    uint64_t v115 = u64(c);
    int32_t v116 = i32(c + 8);
    u64(b) = v115;
    i32(b + 8) = v116;
    Num r119 = f32(frame.sp + 0x10);
    Num r121 = f32(frame.sp + 0x14);
    f32(b) = min(r106, f32(b));
    f32(b + 4) = min(r119, f32(b + 4));
    f32(b + 8) = min(r121, f32(b + 8));
    f32(c + 4) = max(r119, f32(c + 4));
    f32(c) = max(r106, f32(c)) + 1.5f;
    f32(c + 8) = max(r121, f32(c + 8)) + 1.5f;
    Num r138 = f32(b) - 1.5f;
    f32(b) = r138;
    f32(b + 8) = f32(b + 8) - 1.5f;
    return ret_f(r138, v115);
}
DECOMP_PORT(0019FAE8, kDiffFloatRet)

static void decomp_0019FDB0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r131;
    int32_t v16;
    int32_t v20;
    int32_t v22;
    int32_t v30;
    int32_t i;
    int32_t v35;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v43;
    Num r47;
    Num r49;
    Num r50;
    Num r54;
    Num r55;
    Num r56;
    Num r60;
    Num r61;
    Num r62;
    v16 = i32(b + 0x10);
    if (v16 == 0x464C5352) {
        i32(frame.sp) = 0;
        f32(frame.sp + 4) = -1.0f;
        i32(frame.sp + 8) = 0;
        f32(b + 0x20) = call_f(f_001A1DA0, 0x19FE2C, b, frame.sp);
        v22 = i32(b);
    } else {
        v20 = 0x53504852;
        if (v16 != 0x53504852) return ret(v20);
        v22 = i32(b);
    }
    v30 = frame.sp + 0x20;
    if (v22 != 0) {
        i = 0;
        if (i32(v22 + 0xBC) > 0) {
            i32(frame.sp + 0x48) = v22 + 0x9C;
            v35 = v22 + 0x64;
            i32(frame.sp + 0x50) = frame.sp + 0x40;
            i32(frame.sp + 0x4C) = frame.sp + 0x30;
            v30 = frame.sp + 0x20;
            v37 = frame.sp + 0x10;
            v38 = b + 0x30;
            v39 = frame.sp + 0x44;
            v40 = i32(frame.sp + 0x48);
            for (;;) {
                v43 = i32(v40 + i * 4);
                if (frame.sp != v43) {
                    f32(frame.sp) = f32(v43) * f32(v22 + 0x64) + f32(v43 + 4) * f32(v35 + 0xC) + f32(v43 + 8) * f32(v35 + 0x18);
                    f32(frame.sp + 4) = f32(v43) * f32(v35 + 4) + f32(v43 + 4) * f32(v35 + 0x10) + f32(v43 + 8) * f32(v35 + 0x1C);
                    f32(frame.sp + 8) = f32(v43) * f32(v35 + 8) + f32(v43 + 4) * f32(v35 + 0x14) + f32(v43 + 8) * f32(v35 + 0x20);
                } else {
                    r47 = f32(frame.sp);
                    r49 = f32(frame.sp + 4);
                    r50 = f32(frame.sp + 8);
                    r54 = f32(v35 + 4);
                    r55 = f32(v35 + 0x1C);
                    r56 = f32(v35 + 0x10);
                    r60 = f32(v35 + 8);
                    r61 = f32(v35 + 0x14);
                    r62 = f32(v35 + 0x20);
                    f32(frame.sp) = r47 * f32(v22 + 0x64) + r49 * f32(v35 + 0xC) + r50 * f32(v35 + 0x18);
                    f32(frame.sp + 4) = r47 * r54 + r49 * r56 + r50 * r55;
                    f32(frame.sp + 8) = r47 * r60 + r49 * r61 + r50 * r62;
                }
                f32(frame.sp) = f32(frame.sp) + f32(v35 + 0x24);
                f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v35 + 0x28);
                f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v35 + 0x2C);
                i32(frame.sp + 0x30) = 0;
                i32(frame.sp + 0x34) = 0;
                i32(frame.sp + 0x38) = 0;
                f32(frame.sp + 4) = f32(frame.sp + 4) + 0.25f;
                if (call(f_00198D10, 0x19FFDC, frame.sp, self, v30, i32(frame.sp + 0x50), v37, i32(frame.sp + 0x4C), Num(0.25f)) != 0) call(f_00199478, 0x1A0008, b, self, v30, v37, 0, 0, Num(f32(frame.sp + 0x40)), Num(0.0f), Num(0.0f));
                ++i;
                v40 = i32(frame.sp + 0x48);
                if (i >= i32(v22 + 0xBC)) {
                    r131 = f32(b + 0x20);
                    goto L1A0034;
                }
            }
        }
    }
    v37 = frame.sp + 0x10;
    v38 = b + 0x30;
    v39 = frame.sp + 0x44;
    r131 = f32(b + 0x20);
L1A0034:
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    v20 = call(f_00198D10, 0x1A005C, v38, self, v37, v39, frame.sp, v30, r131);
    if (v20 != 0) v20 = call(f_00199478, 0x1A0088, b, self, v37, frame.sp, 0, 0, Num(f32(frame.sp + 0x44)), Num(0.0f), Num(0.0f));
    return ret(v20);
}
DECOMP_PORT(0019FDB0, kDiffNoResult)

static void decomp_001A00B8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v35;
    int32_t v56;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    int32_t v15 = call(f_00132638, 0x1A00F8, self, 0x534F424C, frame.sp, 0, frame.sp + 4, frame.sp + 8);
    if (i32(frame.sp + 4) != 0) {
        int32_t v22 = i32(v15);
        int32_t v24 = i32(v15 + 4);
        i32(v15 + 8) = v15 + 0x14;
        int32_t v29 = v22 * 0x108 + v15 + 0x14;
        int32_t v30 = i32(frame.sp + 8);
        i32(v15 + 0xC) = v29;
        int32_t v31 = v29 + v24 * 2;
        i32(v15 + 0x10) = v31;
        if (v30 != 0) {
            int32_t i = 0;
            if (v24 <= 0) {
                v33 = v31;
                v35 = u16(v33 + 4);
            } else {
                v33 = v31;
                for (;;) {
                    ++i;
                    if (i >= v24) {
                        v35 = u16(v33 + 4);
                        break;
                    }
                }
            }
            int32_t j = 0;
            if (v35 != 0) {
                for (;;) {
                    call(f_001A1880, 0x1A018C, v33, v35 + j);
                    ++j;
                    if (j >= 4) {
                        v22 = i32(v15);
                        break;
                    }
                    v35 = u16(v33 + 4);
                }
            }
        }
        int32_t k = 0;
        if (v22 > 0) {
            int32_t v46 = 0;
            for (;;) {
                int32_t v48 = v46 + i32(v15 + 8);
                int32_t v49 = i32(v48 + 0x38);
                int32_t v50 = i32(frame.sp + 8);
                if (v49 == 0) {
                    i32(v48 + 0x34) = 0x3E8;
                    i32(v48 + 0x38) = 0;
                    i32(v48 + 0x3C) = 0;
                    i32(v48 + 0x30) = -1;
                    v56 = i32(v15);
                } else {
                    call(f_001A18E8, 0x1A01D8, v48, v49, i32(v48 + 0x30), i32(v48 + 0x34), v50);
                    v56 = i32(v15);
                }
                ++k;
                v46 += 0x108;
                if (k >= v56) break;
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001A00B8, 0)

static void decomp_001A0228(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x38);
    int32_t v5 = 0x52494E47 < v2;
    if (v2 != 0x52494E47) {
        if (v5 != 0) {
            v5 = 0x54550000;
            if (v2 != 0x53504852) {
                int32_t v21 = v5 | 0x4245;
                if (v2 != v21) return ret(v21);
                int32_t v22 = i32(self + 0x3C);
                Num r25 = f32(v22 + 0x20);
                return tail(f_00207FA0, i32(v22 + 4), -256, r25, r25, Num(f32(v22 + 0x24)));
            }
        } else {
            v5 = 0x424F5820;
            if (v2 == 0x424F5820) {
                int32_t v9 = i32(self + 0x3C);
                return tail(f_00207FA0, i32(v9 + 4), -1, Num(f32(v9 + 0x20)), Num(f32(v9 + 0x24)), Num(f32(v9 + 0x28)));
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(001A0228, kDiffNoResult)

static void decomp_001A02B8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1A02CC, 0x482740);
    Num r10 = f32(0x3F0FF4);
    f32(0x482730) = r10;
    i32(0x48272C) = (int32_t)0xFFFF0000u;
    i32(0x482738) = (int32_t)0xFFFF0000u;
    f32(0x482734) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001A02B8, kDiffFloatRet)

static void decomp_001A0308(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v10;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00132548, 0x1A031C, self);
    if (v6 != 0) {
        v6 = i32(self);
        if (v6 > 0) {
            v10 = v6;
            v6 = 0 - v10;
            v11 = v6 & 3;
            if (v11 == 0) {
                v16 = v10 - 4;
L1A0374:
                for (;;) {
                    if (v16 != 0) break;
                    return ret(v6);
                }
            } else {
                v6 = 1;
                if (v11 < 3) {
                    v6 = v6 < v11;
                    v10 = (v6 == 0 ? v10 - 1 : v10) - 1;
                }
                v16 = v10 - 1;
                if (v16 == 0) return ret(v6);
            }
            v16 -= 4;
            goto L1A0374;
        }
    }
    return ret(v6);
}
DECOMP_PORT(001A0308, kDiffNoResult)

static void decomp_001A03A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self + 0x10) = 0x504F4C59;
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 0.6f;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAD10;
    i32(self) = 0;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(001A03A0, kDiffNoResult)

static void decomp_001A0418(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    i32(self + 4) = b;
    i32(self + 0x10) = 0x504F4C59;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAD10;
    i32(self) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0xB8) = 0;
    int32_t i = 0;
    i32(self + 0x98) = d;
    if (d > 0) {
        int32_t v15 = self + 0x38;
        for (;;) {
            uint64_t v18 = u64(c + 8);
            u64(v15) = u64(c);
            u64(v15 + 8) = v18;
            ++i;
            v15 += 0x10;
            c += 0x10;
            if (i >= i32(self + 0x98)) break;
        }
    }
    int32_t v23 = i32(e + 8);
    u64(self + 0x20) = u64(e);
    i32(self + 0x28) = v23;
    int32_t v26 = i32(f + 8);
    u64(self + 0x2C) = u64(f);
    i32(self + 0x34) = v26;
    return ret(self);
}
DECOMP_PORT(001A0418, 0)

static void decomp_001A04F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A04F8, 0)

static void decomp_001A0500(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v5
    f32(self + 0x24) = x3;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    f32(self + 0x20) = x2;
    return;
}
DECOMP_PORT(001A0500, kDiffNoResult)

static void decomp_001A0518(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self + 0x10) = 0x52494E47;
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 0.6f;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAD48;
    i32(self) = 0;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(001A0518, kDiffNoResult)

static void decomp_001A0568(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    i32(self + 4) = b;
    i32(self) = c;
    i32(self + 0x10) = 0x52494E47;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAD48;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(001A0568, 0)

static void decomp_001A05B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v4
    i32(self + 0x28) = c;
    f32(self + 0x20) = x0;
    i32(self + 0x24) = b;
    return;
}
DECOMP_PORT(001A05B0, kDiffNoResult)

static void decomp_001A05C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    i32(self + 0x2C) = c;
    i32(self + 4) = b;
    i32(self + 0x18) = 0x64;
    i32(self + 0x14) = 0;
    i32(self) = d;
    i32(self + 0x10) = 0x52414744;
    f32(self + 0xC) = 1.0f;
    i32(self + 0x1C) = 0x3FAD80;
    f32(self + 8) = 1.0f;
    call(f_001A05B0, 0x1A061C, self, 0, -1, x0);
    return ret(self);
}
DECOMP_PORT(001A05C0, 0)

static void decomp_001A0630(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    Num r7 = x2 - 0.2f;
    Num r10 = x3 - 0.2f;
    Num r13 = x4 - 0.2f;
    i32(self + 0x10) = 0x424F5820;
    i32(self + 4) = b;
    i32(self) = d;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAFE8;
    i32(self + 0x14) = 0;
    f32(self + 0x20) = r7;
    f32(self + 0x24) = r10;
    f32(self + 0x28) = r13;
    i32(self + 0x30) = 0;
    f32(self + 0x2C) = sqrt(r7 * r7 + r10 * r10 + r13 * r13) + 0.2f;
    int32_t v28 = i32(c + 8);
    u64(self + 0x34) = u64(c);
    i32(self + 0x3C) = v28;
    return ret(self);
}
DECOMP_PORT(001A0630, 0)

static void decomp_001A06D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self + 0x10) = 0x424F5820;
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 0.6f;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FADB8;
    i32(self) = 0;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(001A06D0, kDiffNoResult)

static void decomp_001A0720(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    i32(self + 4) = b;
    i32(self) = c;
    i32(self + 0x10) = 0x424F5820;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FADB8;
    i32(self + 0x14) = 0;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    f32(self + 0x28) = x4;
    i32(self + 0x30) = 0;
    f32(self + 0x2C) = sqrt(x2 * x2 + x3 * x3 + x4 * x4) + 0.2f;
    return ret(self);
}
DECOMP_PORT(001A0720, 0)

static void decomp_001A0798(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = x3;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    f32(self + 0x48) = x2;
    f32(self + 0x30) = x0;
    f32(self + 0x34) = x1;
    int32_t v11 = i32(frame.sp + 8);
    u64(self + 0x4C) = u64(frame.sp);
    i32(self + 0x54) = v11;
    f32(frame.sp + 8) = -x3;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    f32(self + 0x98) = x2;
    f32(self + 0x80) = x0;
    f32(self + 0x84) = x1;
    uint64_t v12 = u64(frame.sp);
    int32_t v13 = i32(frame.sp + 8);
    u64(self + 0x9C) = v12;
    i32(self + 0xA4) = v13;
    return ret(v12);
}
DECOMP_PORT(001A0798, kDiffNoResult)

static void decomp_001A0820(void) {
    if (i32(0x3CE7B4) == 0) {
        f32(0x482720) = 0.0f;
        f32(0x482718) = 0.0f;
        i32(0x3CE7B4) = 1;
        f32(0x48271C) = 0.0f;
    }
    return ret(0x482718);
}
DECOMP_PORT(001A0820, 0)

static void decomp_001A0858(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self + 0x10) = 0x54554245;
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 0.6f;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAE28;
    i32(self) = 0;
    i32(self + 0x14) = 0;
    return ret_f(1.0f, self);
}
DECOMP_PORT(001A0858, kDiffFloatRet)

static void decomp_001A08A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    i32(self + 4) = b;
    i32(self) = d;
    i32(self + 0x10) = c;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAE28;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(001A08A8, 0)

static void decomp_001A08E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x18) = b;
    int32_t v11 = i32(self + 0x68);
    int32_t i = 0;
    int32_t v16 = call_at(i32(i32(v11 + 0x1C) + 0x2C), 0x1A0920, v11, b);
    if (i32(self + 0x60) > 0) {
        v16 = i * 4;
        for (;;) {
            int32_t v23 = i32(self + v16 + 0x20);
            int32_t v24 = i32(v23 + 0x1C);
            ++i;
            call_at(i32(v24 + 0x2C), 0x1A094C, v23, b, v24);
            v16 = i * 4;
            if (i >= i32(self + 0x60)) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(001A08E8, 0)

static void decomp_001A0978(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = b;
    int32_t v11 = i32(self + 0x68);
    int32_t i = 0;
    int32_t v16 = call_at(i32(i32(v11 + 0x1C) + 0x30), 0x1A09B0, v11, b);
    if (i32(self + 0x60) > 0) {
        v16 = i * 4;
        for (;;) {
            int32_t v23 = i32(self + v16 + 0x20);
            int32_t v24 = i32(v23 + 0x1C);
            ++i;
            call_at(i32(v24 + 0x30), 0x1A09DC, v23, b, v24);
            v16 = i * 4;
            if (i >= i32(self + 0x60)) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(001A0978, 0)

static void decomp_001A0A08(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(self + 0x60);
    int32_t i = 0;
    if (v11 > 0) {
        v11 = i * 4;
        for (;;) {
            int32_t v16 = i32(self + v11 + 0x20);
            int32_t v17 = i32(v16 + 0x1C);
            ++i;
            call_at(i32(v17 + 0x10), 0x1A0A5C, v16, b, v17);
            v11 = i * 4;
            if (i >= i32(self + 0x60)) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(001A0A08, 0)

static void decomp_001A0A88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i = 0;
    if (i32(self + 0x60) > 0) {
        int32_t v11 = i * 4;
        for (;;) {
            int32_t v13 = i32(self + v11 + 0x20);
            int32_t v14 = i32(v13 + 0x1C);
            ++i;
            call_at(i32(v14 + 0x24), 0x1A0AD0, v13, v14);
            v11 = i * 4;
            if (i >= i32(self + 0x60)) break;
        }
    }
    i32(self + 0x6C) = -1;
    return ret(-1);
}
DECOMP_PORT(001A0A88, 0)

static void decomp_001A0B00(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v9 = i32(kRaceTick);
    int32_t v11 = 0;
    if (v9 == i32(self + 0x6C)) {
        v12 = i32(self + 0x60);
    } else {
        v12 = i32(self + 0x60);
        i32(self + 0x6C) = v9;
        if (v12 > 0) {
            v9 = v11 * 4;
            for (;;) {
                int32_t v15 = i32(self + v9 + 0x20);
                ++v11;
                call_at(i32(i32(v15 + 0x1C) + 0xC), 0x1A0B58, v15);
                v12 = i32(self + 0x60);
                v9 = v11 * 4;
                if (v11 >= v12) {
                    v11 = 0;
                    break;
                }
            }
        }
    }
    if (v12 > 0) {
        v9 = v11 * 4;
        for (;;) {
            int32_t v26 = i32(self + v9 + 0x20);
            int32_t v27 = i32(v26 + 0x1C);
            ++v11;
            call_at(i32(v27 + 0x18), 0x1A0B98, v26, v27);
            v9 = v11 * 4;
            if (v11 >= i32(self + 0x60)) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT(001A0B00, 0)

static void decomp_001A0BC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A0BC0, 0)

static void decomp_001A0BC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(b + 0x1C);
    int32_t v13 = i32(self + 0x18);
    int32_t v15 = i32(v11 + 0x2C);
    i32(self + i32(self + 0x60) * 4 + 0x20) = b;
    call_at(v15, 0x1A0C04, b, v13, v11);
    Num r21 = f32(b + 0x24);
    Num r22 = f32(b + 0x2C);
    Num r23 = f32(b + 0x28);
    Num r33 = sqrt(r21 * r21 + r23 * r23 + r22 * r22) + f32(b + 0x20) + 0.5f;
    if (f32(self + 0x64) < r33) f32(self + 0x64) = r33;
    int32_t v35 = i32(self + 0x60);
    i32(self + 0x60) = v35 + 1;
    return ret_f(r33, v35 + 1);
}
DECOMP_PORT(001A0BC8, kDiffFloatRet | kDiffNoResult)

static void decomp_001A0C70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r1 = f32(self + 0x64);
    int32_t v4 = i32(self + 4);
    f32(frame.sp + 0x18) = r1;
    f32(frame.sp + 0x10) = r1;
    f32(frame.sp + 0x14) = r1;
    int32_t v6 = i32(v4 + 0x2C);
    u64(frame.sp) = u64(v4 + 0x24);
    i32(frame.sp + 8) = v6;
    Num r7 = f32(frame.sp + 0x10);
    Num r8 = f32(frame.sp);
    Num r9 = f32(frame.sp + 0x14);
    Num r10 = f32(frame.sp + 4);
    Num r12 = f32(frame.sp + 0x18);
    Num r14 = f32(frame.sp + 8);
    f32(b) = r8 - r7;
    Num r19 = r14 + r12;
    f32(b + 4) = r10 - r9;
    f32(b + 8) = r14 - r12;
    f32(c + 8) = r19;
    f32(c) = r8 + r7;
    f32(c + 4) = r10 + r9;
    return ret_f(r19, v4);
}
DECOMP_PORT(001A0C70, kDiffFloatRet)

static void decomp_001A0CF0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v2 = 0x3D0000;
    int32_t v9 = i32(kRaceTick);
    int32_t i = 0;
    if (v9 != i32(self + 0x6C)) {
        v2 = i32(self + 0x60);
        i32(self + 0x6C) = v9;
        if (v2 > 0) {
            v2 = i * 4;
            for (;;) {
                int32_t v14 = i32(self + v2 + 0x20);
                int32_t v15 = i32(v14 + 0x1C);
                ++i;
                call_at(i32(v15 + 0xC), 0x1A0D48, v14, v15);
                v2 = i * 4;
                if (i >= i32(self + 0x60)) break;
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(001A0CF0, 0)

static void decomp_001A0D70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A0D70, 0)

static void decomp_001A0D78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 4) = b;
    i32(self) = c;
    i32(self + 0x10) = 0x47525550;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAE60;
    i32(self + 0x6C) = -1;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x68) = 0;
    return ret(self);
}
DECOMP_PORT(001A0D78, 0)

static void decomp_001A0DC8(void) {
    const int32_t self = arg(0);
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x34) = 0;
    uint64_t v3 = u64(self + 0x50);
    u64(self + 0x24) = v3;
    i32(self + 0x2C) = i32(self + 0x58);
    i32(self + 0x74) = 0;
    return ret(v3);
}
DECOMP_PORT(001A0DC8, 0)

static void decomp_001A0E10(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v4 = i32(self);
    if (v4 != 0) v9 = call_at(i32(i32(v4 + 0x98) + 0x44), 0x1A0E34, v4);
    return ret(v9);
}
DECOMP_PORT(001A0E10, 0)

static void decomp_001A0E40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x1C) = 0x3FAF78;
    i32(self + 4) = b;
    i32(self) = e;
    i32(self + 0x10) = 0x53504852;
    i32(self + 0x18) = 0x64;
    i32(self + 0x14) = 0;
    int32_t v17 = i32(d + 8);
    u64(self + 0x24) = u64(d);
    i32(self + 0x2C) = v17;
    f32(self + 0x20) = x4;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x1C) = 0x3FAE98;
    f32(self + 0x6C) = x2;
    f32(self + 0x70) = x3;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    int32_t v22 = i32(d + 8);
    u64(self + 0x50) = u64(d);
    i32(self + 0x58) = v22;
    int32_t v25 = i32(c + 8);
    u64(self + 0x5C) = u64(c);
    i32(self + 0x64) = v25;
    i32(self + 0x74) = 0;
    return ret(self);
}
DECOMP_PORT(001A0E40, 0)

static void decomp_001A0F08(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x1A0F38, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 0x54;
    i32(frame.sp + 8) = 0x3FAB50;
    call(f_003A5FD0, 0x1A0F60, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 4;
    i32(frame.sp + 0xC) = self + 0x58;
    i32(frame.sp + 0x14) = 0x3FAB58;
    call(f_003A5FD0, 0x1A0F88, frame.sp + 0x18, 0, 0xC);
    i32(frame.sp + 0x1C) = 4;
    i32(frame.sp + 0x18) = self + 0x5C;
    i32(frame.sp + 0x20) = 0x3FAB60;
    call(f_003A5FD0, 0x1A0FB0, frame.sp + 0x24, 0, 0xC);
    i32(frame.sp + 0x28) = 0x60;
    i32(frame.sp + 0x24) = self + 0x60;
    i32(frame.sp + 0x2C) = 0x3FAB68 /* "vertex_travel" */;
    call(f_003A5FD0, 0x1A0FDC, frame.sp + 0x30, 0, 0xC);
    call_at(i32(i32(b) + 8), 0x1A0FF0, b, frame.sp);
    return ret(call(f_0019BEF0, 0x1A0FFC, self, b));
}
DECOMP_PORT(001A0F08, 0)

static void decomp_001A1018(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    // reads register 2 on entry: v11
    Num r3 = x2 * 0.5f;
    Num r5 = x1 * 0.5f;
    Num r7 = x0 * 0.5f;
    f32(self + 0x5C) = r3;
    f32(self + 0x58) = r5;
    f32(self + 0x54) = r7;
    f32(self + 0x20) = max(max(r3, r5), r7);
    return ret_f(0.5f);
}
DECOMP_PORT(001A1018, kDiffFloatRet)

static void decomp_001A1050(void) {
    const int32_t self = arg(0);
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x68) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x70) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x84) = 0;
    i32(self + 0x8C) = 0;
    i32(self + 0x88) = 0;
    i32(self + 0x90) = 0;
    i32(self + 0x98) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x9C) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA0) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xAC) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xB8) = 0;
    return ret(self + 0xB4);
}
DECOMP_PORT(001A1050, 0)

static void decomp_001A10F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    Num r14 = max(max(x5, x4), x3) * 0.5f;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x1C) = 0x3FAF78;
    i32(self + 4) = b;
    i32(self) = d;
    i32(self + 0x10) = 0x53504852;
    i32(self + 0x18) = 0x64;
    i32(self + 0x14) = 0;
    int32_t v25 = i32(c + 8);
    u64(self + 0x24) = u64(c);
    i32(self + 0x2C) = v25;
    f32(self + 0x20) = r14;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x1C) = 0x3FAED0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    f32(self + 0x50) = x2;
    f32(self + 0x5C) = x5 * 0.5f;
    f32(self + 0x54) = x3 * 0.5f;
    f32(self + 0x58) = x4 * 0.5f;
    i32(self + 0x60) = 0;
    i32(self + 0x68) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x70) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x84) = 0;
    i32(self + 0x8C) = 0;
    i32(self + 0x88) = 0;
    i32(self + 0x90) = 0;
    i32(self + 0x98) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x9C) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA0) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xAC) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xB8) = 0;
    return ret_f(r14, self);
}
DECOMP_PORT(001A10F8, kDiffFloatRet)

static void decomp_001A1238(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call_at(i32(i32(v7 + 0x98) + 0x48), 0x1A1268, v7, b);
    int32_t v16 = i32(self + 4);
    Num r17 = f32(b + 8);
    Num r19 = f32(b);
    Num r20 = f32(b + 4);
    Num r21 = f32(v16 + 0xC);
    Num r28 = -(r21 * r19 + f32(v16 + 0x10) * r20 + f32(v16 + 0x14) * r17);
    f32(frame.sp) = r19 + r21 * r28;
    f32(frame.sp + 4) = r20 + f32(v16 + 0x10) * r28;
    Num r37 = f32(v16 + 0x14) * r28;
    f32(frame.sp + 8) = r17 + r37;
    return ret_f(r37, v16);
}
DECOMP_PORT(001A1238, kDiffFloatRet)

static void decomp_001A1398(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r1 = f32(b + 0x38);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x1C) = 0x3FAF78;
    i32(self + 0x10) = 0x53504852;
    i32(self + 4) = d;
    i32(self) = e;
    i32(self + 0x18) = 0x64;
    i32(self + 0x14) = 0;
    int32_t v29 = i32(frame.sp + 8);
    u64(self + 0x24) = u64(frame.sp);
    i32(self + 0x2C) = v29;
    f32(self + 0x20) = r1 * 0.8f - 0.03f;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x1C) = 0x3FAF08;
    Num r34 = f32(self + 0x20) + -0.127f;
    i32(self + 0x50) = b;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    if (c != 1 && c != 3) {
        f32(self + 0x54) = r34;
    } else {
        r34 = -r34;
        f32(self + 0x54) = r34;
    }
    return ret_f(r34, self);
}
DECOMP_PORT(001A1398, kDiffFloatRet)

static void decomp_001A1498(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x10) = 0x53504852;
    i32(self + 0x1C) = 0x3FAF78;
    i32(self + 4) = b;
    i32(self) = d;
    i32(self + 0x18) = 0x64;
    i32(self + 0x14) = 0;
    int32_t v21 = i32(c + 8);
    u64(self + 0x24) = u64(c);
    i32(self + 0x2C) = v21;
    f32(self + 0x20) = max(x3, x2);
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x1C) = 0x3FAF40;
    f32(self + 0x50) = x2;
    f32(self + 0x54) = x3;
    i32(self + 0x10) = 0x464C5352;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    return ret(self);
}
DECOMP_PORT(001A1498, 0)

static void decomp_001A1540(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A1540, 0)

static void decomp_001A1548(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r1 = f32(self + 0x20);
    f32(frame.sp + 0x18) = r1;
    f32(frame.sp + 0x10) = r1;
    f32(frame.sp + 0x14) = r1;
    uint64_t v4 = u64(self + 0x30);
    int32_t v5 = i32(self + 0x38);
    u64(frame.sp) = v4;
    i32(frame.sp + 8) = v5;
    Num r6 = f32(frame.sp + 0x10);
    Num r7 = f32(frame.sp);
    Num r8 = f32(frame.sp + 0x14);
    Num r9 = f32(frame.sp + 4);
    Num r11 = f32(frame.sp + 0x18);
    Num r13 = f32(frame.sp + 8);
    f32(b) = r7 - r6;
    Num r18 = r13 + r11;
    f32(b + 4) = r9 - r8;
    f32(b + 8) = r13 - r11;
    f32(c + 8) = r18;
    f32(c) = r7 + r6;
    f32(c + 4) = r9 + r8;
    return ret_f(r18, v4);
}
DECOMP_PORT(001A1548, kDiffFloatRet)

static void decomp_001A15C8(void) {
    const int32_t self = arg(0);
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x34) = 0;
    return ret(self + 0x3C);
}
DECOMP_PORT(001A15C8, 0)

static void decomp_001A15F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 0.6f;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 4) = b;
    i32(self + 0x10) = 0x53504852;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAF78;
    i32(self) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    return ret(self);
}
DECOMP_PORT(001A15F0, kDiffNoResult)

static void decomp_001A1668(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 4) = b;
    i32(self) = d;
    i32(self + 0x10) = 0x53504852;
    i32(self + 0x18) = 0x64;
    i32(self + 0x1C) = 0x3FAF78;
    i32(self + 0x14) = 0;
    int32_t v15 = i32(c + 8);
    u64(self + 0x24) = u64(c);
    i32(self + 0x2C) = v15;
    f32(self + 0x20) = x2;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    return ret(self);
}
DECOMP_PORT(001A1668, 0)

static void decomp_001A16E8(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v4 = i32(self);
    if (v4 != 0) v9 = call_at(i32(i32(v4 + 0x98) + 0x48), 0x1A170C, v4);
    return ret(v9);
}
DECOMP_PORT(001A16E8, 0)

static void decomp_001A1718(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v4 = i32(self);
    if (v4 != 0) v9 = call_at(i32(i32(v4 + 0x98) + 0x44), 0x1A173C, v4);
    return ret(v9);
}
DECOMP_PORT(001A1718, 0)

static void decomp_001A1748(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x1A1778, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 8;
    i32(frame.sp + 8) = 0x3FAA80 /* "spring" */;
    call(f_003A5FD0, 0x1A17A0, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 4;
    i32(frame.sp + 0xC) = self + 0xC;
    i32(frame.sp + 0x14) = 0x3FAA88 /* "friction" */;
    call(f_003A5FD0, 0x1A17C8, frame.sp + 0x18, 0, 0xC);
    i32(frame.sp + 0x1C) = 4;
    i32(frame.sp + 0x18) = self + 0x10;
    i32(frame.sp + 0x20) = 0x3FAA98 /* "type" */;
    call(f_003A5FD0, 0x1A17F0, frame.sp + 0x24, 0, 0xC);
    i32(frame.sp + 0x24) = self + 0x18;
    i32(frame.sp + 0x28) = 4;
    i32(frame.sp + 0x2C) = 0x3FAAA0 /* "surface_type" */;
    call(f_003A5FD0, 0x1A1818, frame.sp + 0x30, 0, 0xC);
    return ret(call_at(i32(i32(b) + 8), 0x1A182C, b, frame.sp));
}
DECOMP_PORT(001A1748, 0)

static void decomp_001A1848(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    i32(self + 4) = b;
    i32(self + 0x1C) = 0x3FAFB0;
    i32(self) = d;
    i32(self + 0x10) = c;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x18) = 0x64;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(001A1848, 0)

static void decomp_001A1880(void) {
    Frame frame(0x40);
    int32_t v18 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = self + b * 8;
    int32_t v11 = u16(v9 + 4);
    int32_t i = 0;
    if (v11 != 0) {
        for (;;) {
            call(f_001A1880, 0x1A18BC, self, v11 + i);
            ++i;
            v18 = i < 4;
            if (v18 == 0) break;
            v11 = u16(v9 + 4);
        }
    }
    return ret(v18);
}
DECOMP_PORT(001A1880, kDiffNoResult)

static void decomp_001A18E8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v22;
    i32(self + 0x30) = c;
    i32(self + 0x34) = d;
    i32(self + 0x3C) = self + 0x40;
    i32(self + 0x38) = b;
    if (b == 0x52494E47) {
        call(f_001A0518, 0x1A19BC, self + 0x40, self);
        v22 = i32(self + 0x3C);
    } else if (0x52494E47 < b) {
        if (b == 0x53504852) {
            call(f_001A15F0, 0x1A1988, self + 0x40, self);
            v22 = i32(self + 0x3C);
        } else if (b == 0x54554245) {
            call(f_0019E368, 0x1A1998, self + 0x40, self);
            v22 = i32(self + 0x3C);
        } else {
            v22 = i32(self + 0x3C);
        }
    } else if (b == 0x424F5820) {
        call(f_001A06D0, 0x1A1974, self + 0x40, self);
        v22 = i32(self + 0x3C);
    } else if (b == 0x504F4C59) {
        call(f_001A03A0, 0x1A19A8, self + 0x40, self);
        v22 = i32(self + 0x3C);
    } else {
        v22 = i32(self + 0x3C);
    }
    call_at(i32(i32(v22 + 0x1C) + 0x2C), 0x1A19D0, v22, i32(self + 0x34));
    int32_t v58 = i32(self + 0x3C);
    return ret(call_at(i32(i32(v58 + 0x1C) + 0xC), 0x1A19E4, v58));
}
DECOMP_PORT(001A18E8, kDiffNoResult)

static void decomp_001A19F8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x2C);
}
DECOMP_PORT(001A19F8, 0)

static void decomp_001A1A00(void) {
    const int32_t self = arg(0);
    return ret(self + 0x20);
}
DECOMP_PORT(001A1A00, 0)

static void decomp_001A1A08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(self + b * 0x1C + 0x9C);
}
DECOMP_PORT(001A1A08, 0)

static void decomp_001A1A20(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB8));
}
DECOMP_PORT(001A1A20, 0)

static void decomp_001A1A28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(self + b * 0x10 + 0x38);
}
DECOMP_PORT(001A1A28, 0)

static void decomp_001A1A38(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x98));
}
DECOMP_PORT(001A1A38, 0)

static void decomp_001A1A40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1F58, self, b);
}
DECOMP_PORT(001A1A40, 0)

static void decomp_001A1A48(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x24));
}
DECOMP_PORT(001A1A48, kDiffFloatRet)

static void decomp_001A1A50(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x20));
}
DECOMP_PORT(001A1A50, kDiffFloatRet)

static void decomp_001A1A58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1F58, self, b);
}
DECOMP_PORT(001A1A58, 0)

static void decomp_001A1A60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1F58, self, b);
}
DECOMP_PORT(001A1A60, 0)

static void decomp_001A1A68(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v14
    Num r1 = f32(self + 0x20);
    Num r2 = f32(self + 0x24);
    Num r4 = f32(self + 0x28);
    return ret_f(sqrt(r1 * r1 + r2 * r2 + r4 * r4) + 0.2f);
}
DECOMP_PORT(001A1A68, kDiffFloatRet)

static void decomp_001A1AA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x30) = b;
    return;
}
DECOMP_PORT(001A1AA0, 0)

static void decomp_001A1AA8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x30));
}
DECOMP_PORT(001A1AA8, 0)

static void decomp_001A1AB0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x2C));
}
DECOMP_PORT(001A1AB0, kDiffFloatRet)

static void decomp_001A1AB8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x28));
}
DECOMP_PORT(001A1AB8, kDiffFloatRet)

static void decomp_001A1AC0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x24));
}
DECOMP_PORT(001A1AC0, kDiffFloatRet)

static void decomp_001A1AC8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x20));
}
DECOMP_PORT(001A1AC8, kDiffFloatRet)

static void decomp_001A1AD0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v12;
    Num r14;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    i32(self + 0x30) = b;
    f32(self + 0x20) = x2;
    f32(self + 0x24) = x3;
    f32(self + 0x28) = x4;
    call(f_001A1A68, 0x1A1AFC, self);
    v12 = result();
    r14 = result_f();
    f32(self + 0x2C) = r14;
    return ret_f(r14, v12);
}
DECOMP_PORT(001A1AD0, kDiffFloatRet)

static void decomp_001A1B10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1F58, self, b);
}
DECOMP_PORT(001A1B10, 0)

static void decomp_001A1B18(void) {
    const int32_t self = arg(0);
    return ret(self + 0x78);
}
DECOMP_PORT(001A1B18, 0)

static void decomp_001A1B20(void) {
    const int32_t self = arg(0);
    return ret(self + 0x28);
}
DECOMP_PORT(001A1B20, 0)

static void decomp_001A1B28(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x20));
}
DECOMP_PORT(001A1B28, kDiffFloatRet)

static void decomp_001A1B30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001A15C8, 0x1A1B48, self + 0x28);
    return tail(frame, f_001A15C8, self + 0x78);
}
DECOMP_PORT(001A1B30, 0)

static void decomp_001A1B60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0019C110, 0x1A1B78, self + 0x28);
    return tail(frame, f_0019C110, self + 0x78);
}
DECOMP_PORT(001A1B60, 0)

static void decomp_001A1B90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_001A1EC8, 0x1A1BB4, self + 0x78, 2);
    call(f_001A1EC8, 0x1A1BC0, self + 0x28, 2);
    return tail(frame, f_001A1C18, self, b);
}
DECOMP_PORT(001A1B90, 0)

static void decomp_001A1BE0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x24));
}
DECOMP_PORT(001A1BE0, kDiffFloatRet)

static void decomp_001A1BE8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    return ret_f(f32(self + 0x20) + f32(self + 0x24));
}
DECOMP_PORT(001A1BE8, kDiffFloatRet)

static void decomp_001A1BF8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x20));
}
DECOMP_PORT(001A1BF8, kDiffFloatRet)

static void decomp_001A1C00(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v5
    f32(self + 0x24) = x3;
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    f32(self + 0x20) = x2;
    return;
}
DECOMP_PORT(001A1C00, 0)

static void decomp_001A1C18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1F58, self, b);
}
DECOMP_PORT(001A1C18, 0)

static void decomp_001A1C20(void) {
    const int32_t self = arg(0);
    i32(self + 0x6C) = -1;
    return ret(-1);
}
DECOMP_PORT(001A1C20, 0)

static void decomp_001A1C30(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x64));
}
DECOMP_PORT(001A1C30, kDiffFloatRet)

static void decomp_001A1C38(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x68));
}
DECOMP_PORT(001A1C38, 0)

static void decomp_001A1C40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x20));
}
DECOMP_PORT(001A1C40, 0)

static void decomp_001A1C50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + b * 4 + 0x20);
    return ret_f(f32(v4 + 0x20), v4);
}
DECOMP_PORT(001A1C50, kDiffFloatRet)

static void decomp_001A1C68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x20) + 0x24);
}
DECOMP_PORT(001A1C68, 0)

static void decomp_001A1C80(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x60));
}
DECOMP_PORT(001A1C80, 0)

static void decomp_001A1C88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x68) = b;
    return;
}
DECOMP_PORT(001A1C88, 0)

static void decomp_001A1C90(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x74));
}
DECOMP_PORT(001A1C90, 0)

static void decomp_001A1C98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1EC8, self, b);
}
DECOMP_PORT(001A1C98, 0)

static void decomp_001A1CA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1EC8, self, b);
}
DECOMP_PORT(001A1CA0, 0)

static void decomp_001A1CA8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1EC8, self, b);
}
DECOMP_PORT(001A1CA8, 0)

static void decomp_001A1CB0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r43;
    int32_t v6 = self + 0x30;
    Num r7 = f32(b + 4);
    Num r8 = f32(b) - f32(self + 0x30);
    Num r9 = f32(b + 8);
    f32(frame.sp) = r8;
    Num r14 = r7 - f32(v6 + 4);
    f32(frame.sp + 4) = r14;
    Num r15 = f32(v6 + 8);
    f32(frame.sp + 0x10) = r8;
    Num r16 = r9 - r15;
    f32(frame.sp + 8) = r16;
    Num r18 = r7 - f32(v6 + 4);
    f32(frame.sp + 0x14) = r18;
    Num r20 = r9 - f32(v6 + 8);
    Num r23 = r8 * r8 + r18 * r18 + r20 * r20;
    f32(frame.sp + 0x18) = r20;
    if (!(0.1f < r23)) {
        r43 = max(f32(self + 0x54), f32(self + 0x50));
    } else {
        Num r27 = rsqrt(1.0f, r23);
        int32_t v28 = i32(self + 4);
        Num r29 = r8 * r27;
        Num r30 = f32(self + 0x50);
        Num r31 = r16 * r27;
        Num r32 = f32(self + 0x54);
        Num r33 = r14 * r27;
        v6 = v28 + 0xC;
        f32(frame.sp) = r29;
        f32(frame.sp + 8) = r31;
        f32(frame.sp + 4) = r33;
        r43 = r30 + (r32 - r30) * abs(r29 * f32(v28 + 0xC) + r33 * f32(v6 + 4) + r31 * f32(v6 + 8));
    }
    return ret_f(r43, v6);
}
DECOMP_PORT(001A1CB0, kDiffFloatRet)

static void decomp_001A1DA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 4);
    Num r2 = f32(self + 0x50);
    return ret_f(r2 + (f32(self + 0x54) - r2) * abs(f32(b) * f32(v1 + 0xC) + f32(b + 4) * f32(v1 + 0x10) + f32(b + 8) * f32(v1 + 0x14)), v1);
}
DECOMP_PORT(001A1DA0, kDiffFloatRet)

static void decomp_001A1DE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9;
    Num r11;
    i32(frame.sp) = 0;
    f32(frame.sp + 4) = -1.0f;
    i32(frame.sp + 8) = 0;
    call(f_001A1DA0, 0x1A1E14, self, frame.sp);
    v9 = result();
    r11 = result_f();
    f32(self + 0x20) = r11;
    return ret_f(r11, v9);
}
DECOMP_PORT(001A1DE8, kDiffFloatRet)

static void decomp_001A1E28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r9;
    int32_t v7;
    call(f_001A1CB0, 0x1A1E3C, self, b);
    v7 = result();
    r9 = result_f();
    f32(self + 0x20) = r9;
    return ret_f(r9, v7);
}
DECOMP_PORT(001A1E28, kDiffFloatRet)

static void decomp_001A1E50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1EC8, self, b);
}
DECOMP_PORT(001A1E50, 0)

static void decomp_001A1E58(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x20) = x0;
    return;
}
DECOMP_PORT(001A1E58, 0)

static void decomp_001A1E60(void) {
    const int32_t self = arg(0);
    return ret(self + 0x30);
}
DECOMP_PORT(001A1E60, 0)

static void decomp_001A1E68(void) {
    const int32_t self = arg(0);
    return ret(self + 0x24);
}
DECOMP_PORT(001A1E68, 0)

static void decomp_001A1E70(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x20));
}
DECOMP_PORT(001A1E70, kDiffFloatRet)

static void decomp_001A1E78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v1 = u64(b);
    int32_t v2 = i32(b + 8);
    u64(self + 0x24) = v1;
    i32(self + 0x2C) = v2;
    return ret(v1);
}
DECOMP_PORT(001A1E78, 0)

static void decomp_001A1E98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    f32(self + 8) = x0;
    f32(self + 0xC) = x1;
    f32(self + 0x20) = x2;
    uint64_t v5 = u64(b);
    int32_t v6 = i32(b + 8);
    u64(self + 0x24) = v5;
    i32(self + 0x2C) = v6;
    return ret(v5);
}
DECOMP_PORT(001A1E98, 0)

static void decomp_001A1EC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1F58, self, b);
}
DECOMP_PORT(001A1EC8, 0)

static void decomp_001A1ED0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A1ED0, 0)

static void decomp_001A1ED8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x14) = b;
    return;
}
DECOMP_PORT(001A1ED8, 0)

static void decomp_001A1EE0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(001A1EE0, 0)

static void decomp_001A1EE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x18) = b;
    return;
}
DECOMP_PORT(001A1EE8, 0)

static void decomp_001A1EF0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x18));
}
DECOMP_PORT(001A1EF0, 0)

static void decomp_001A1EF8(void) {
    return tail(f_00331DF0, 0x3FAA68 /* "GetExtents not defined" */);
}
DECOMP_PORT(001A1EF8, 0)

static void decomp_001A1F08(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(001A1F08, 0)

static void decomp_001A1F10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(001A1F10, 0)

static void decomp_001A1F18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self) = b;
    return;
}
DECOMP_PORT(001A1F18, 0)

static void decomp_001A1F20(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(001A1F20, 0)

static void decomp_001A1F28(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0xC));
}
DECOMP_PORT(001A1F28, kDiffFloatRet)

static void decomp_001A1F30(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 8));
}
DECOMP_PORT(001A1F30, kDiffFloatRet)

static void decomp_001A1F38(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x10));
}
DECOMP_PORT(001A1F38, 0)

static void decomp_001A1F40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A1F40, 0)

static void decomp_001A1F48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A1F48, 0)

static void decomp_001A1F50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001A1F50, 0)

static void decomp_001A1F58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1C) = 0x3FAFB0;
    if ((b & 1) == 0) return ret(0x3FAFB0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001A1F58, 0)

static void decomp_001A1F80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001A1B10, self, b);
}
DECOMP_PORT(001A1F80, 0)

static void decomp_001A1F88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x1C08) != 0) {
        int32_t v10 = i32(self + 0x1C14);
        if (v10 == b) return ret(v10);
    }
    int32_t v17 = call(f_00138EC8, 0x1A1FC0, i32(self + 0x1DC), b);
    int32_t v20 = i32(self + 0x260);
    i32(self + 0x1C08) = v17;
    int32_t v24 = call_at(i32(i32(v20) + 0x18), 0x1A1FD8, v20);
    i32(self + 0x1C14) = b;
    i32(i32(self + 0x1C08) + 0x30) = v24;
    return tail(frame, f_001A29A8, self);
}
DECOMP_PORT(001A1F88, kDiffNoResult)

static void decomp_001A2010(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x98) = 0x3FB058;
    call(f_002CE248, 0x1A2038);
    int32_t v14 = i32(self + 0x1C1C);
    call_at(i32(i32(v14) + 0x30), 0x1A204C, v14);
    int32_t v21 = i32(self + 0x1C1C);
    if (v21 == 0) {
        i32(self + 0x1C1C) = 0;
    } else {
        call_at(i32(i32(v21) + 8), 0x1A2068, v21, 3);
        i32(self + 0x1C1C) = 0;
    }
    return tail(frame, f_00187168, self, b);
}
DECOMP_PORT(001A2010, 0)

static void decomp_001A2088(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    Num r132;
    Num r134;
    int32_t v9;
    int32_t v10;
    int32_t v14;
    Num r16;
    int32_t v17;
    int32_t v19;
    Num r20;
    int32_t v147;
    int32_t v22;
    int32_t v151;
    Num r25;
    Num r26;
    Num r27;
    Num r28;
    Num r29;
    int32_t v157;
    Num r31;
    Num r32;
    int32_t v161;
    Num r37;
    Num r39;
    int32_t v170;
    Num r43;
    Num r44;
    Num r45;
    Num r46;
    Num r47;
    Num r48;
    Num r49;
    Num r50;
    int32_t v176;
    Num r52;
    Num r177;
    Num r54;
    int32_t v181;
    Num r56;
    Num r58;
    Num r60;
    Num r65;
    Num r67;
    int32_t v81;
    int32_t v82;
    int32_t v93;
    int32_t v104;
    int32_t v114;
    int32_t v119;
    int32_t v121;
    int32_t v124;
    v9 = b;
    v10 = i32(kRaceTick);
    v14 = i32(self + 0x1BA8);
    f32(v9 + 0x1C) = f32(self + 0x1B60);
    i32(v9 + 4) = v10;
    r16 = f32(self + 0x1B80);
    i32(v9 + 8) = v14 == 0;
    f32(v9 + 0x10) = r16;
    v17 = i32(self + 0x1B9C);
    v19 = i32(self + 0x1C10);
    f32(v9 + 0xC) = f32(self + 0x1B74);
    i32(v9 + 0x18) = v17;
    r20 = f32(self + 0x1B84);
    i32(v9 + 0x54) = v19;
    f32(v9 + 0x14) = r20;
    i32(v9 + 0x58) = 0;
    v22 = i32(self + 0x90);
    u64(v9 + 0x24) = u64(self + 0x88);
    i32(v9 + 0x2C) = v22;
    r25 = f32(self + 0x64);
    r26 = f32(self + 0x68);
    r27 = f32(self + 0x7C);
    r28 = f32(self + 0x80);
    r29 = f32(self + 0x6C);
    r31 = r27 * r26 - r28 * r25;
    r32 = f32(self + 0x84);
    r37 = r32 * r25 - r27 * r29;
    r39 = r28 * r29 - r32 * r26;
    r43 = rsqrt(1.0f, r25 * r25 + r26 * r26 + r29 * r29);
    r44 = rsqrt(1.0f, r39 * r39 + r37 * r37 + r31 * r31);
    r45 = r29 * r43;
    r46 = r37 * r44;
    r47 = r39 * r44;
    r48 = r25 * r43;
    f32(frame.sp + 8) = r45;
    r49 = r26 * r43;
    f32(frame.sp + 0x14) = r46;
    r50 = r31 * r44;
    f32(frame.sp + 0x10) = r47;
    f32(frame.sp) = r48;
    r52 = r45 * r47 - r48 * r50;
    f32(frame.sp + 4) = r49;
    r54 = r49 * r50 - r45 * r46;
    f32(frame.sp + 0x18) = r50;
    r56 = r48 * r46 - r49 * r47;
    f32(frame.sp + 0x24) = r52;
    f32(frame.sp + 0x20) = r54;
    f32(frame.sp + 0x28) = r56;
    f32(self + 0x64) = r48;
    f32(self + 0x70) = r47;
    f32(self + 0x80) = r52;
    f32(self + 0x68) = r49;
    f32(self + 0x6C) = r45;
    f32(self + 0x78) = r50;
    f32(self + 0x7C) = r54;
    f32(self + 0x74) = r46;
    f32(self + 0x84) = r56;
    r58 = f32(self + 0x64);
    r60 = r58 + r46 + r56;
    if (!(0.0f < r60)) {
        v81 = 0;
        if (r58 < r46) v81 = 1;
        v82 = v81 * 0x10;
        if (f32(v82 + self + 0x64) < r56) {
            v81 = 2;
            v82 = 0x20;
        }
        v93 = v81 * 4;
        v104 = v81 * 0xC + self + 0x64;
        v114 = modulo(v81 + 1, 3) * 4;
        b = v114 + v104;
        v119 = modulo(modulo(v81 + 1, 3) + 1, 3) * 4;
        v121 = modulo(v81 + 1, 3) * 0xC + self + 0x64;
        v124 = modulo(modulo(v81 + 1, 3) + 1, 3) * 0xC + self + 0x64;
        r132 = sqrt(f32(v82 + self + 0x64) - (f32(modulo(v81 + 1, 3) * 0x10 + self + 0x64) + f32(modulo(modulo(v81 + 1, 3) + 1, 3) * 0x10 + self + 0x64)) + 1.0f);
        r134 = 0.5f / r132;
        f32(v93 + v9 + 0x30) = r132 * 0.5f;
        f32(v9 + 0x3C) = (f32(v119 + v121) - f32(v114 + v124)) * r134;
        f32(v114 + v9 + 0x30) = (f32(b) + f32(v93 + v121)) * r134;
        f32(v119 + v9 + 0x30) = (f32(v119 + v104) + f32(v93 + v124)) * r134;
    } else {
        r65 = sqrt(r60 + 1.0f);
        r67 = 0.5f / r65;
        f32(v9 + 0x3C) = r65 * 0.5f;
        f32(v9 + 0x30) = (f32(self + 0x78) - f32(self + 0x80)) * r67;
        f32(v9 + 0x34) = (f32(self + 0x7C) - f32(self + 0x6C)) * r67;
        f32(v9 + 0x38) = (f32(self + 0x68) - f32(self + 0x70)) * r67;
    }
    v147 = i32(self + 0x260);
    v151 = call_at(i32(i32(v147) + 0x18), 0x1A2388, v147, b);
    if (i32(v151 + 0x24) != 0) {
        i32(v9 + 0x40) = 0;
    } else {
        v157 = i32(v151);
        i32(v9 + 0x40) = 1;
        if (v157 != 0) {
            if (u8(v157 + 0x34) == 0) {
                v161 = i32(self + 0x1C08);
                i32(v9 + 0x4C) = 3;
                v170 = i32(v161);
                f32(v9 + 0x44) = f32(v161 + 0x10) * f32(v161 + 0x14) + -f32(v161 + 0xC) * f32(v161 + 0x18);
                f32(v9 + 0x48) = f32(v170 + 0x1C) + f32(v170 + 0x18) * f32(v161 + 4);
                goto L1A2428;
            }
        }
        v176 = 3;
        if (v157 != 0) v176 = u8(v157 + 0x34);
        r177 = f32(v151 + 0x44);
        i32(v9 + 0x4C) = v176;
        f32(v9 + 0x44) = r177;
        f32(v9 + 0x48) = f32(v151 + 0x4C);
    }
L1A2428:
    v181 = i32(v9 + 0x40) ^ 1;
    i32(v9 + 0x50) = v181;
    i32(self + 0x1C10) = 0;
    return ret(v181);
}
DECOMP_PORT(001A2088, kDiffNoResult)

static void decomp_001A2450(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (!(0.26179942f < f32(b + 0x110))) {
        int32_t v33 = i32(b + 0x90);
        u64(frame.sp) = u64(b + 0x88);
        i32(frame.sp + 8) = v33;
    } else {
        Num r17 = -0.1f - f32(b + 0x80);
        Num r21 = max(r17 + r17, 0.0f);
        f32(frame.sp) = f32(b + 0x88) + f32(b + 0x7C) * r21;
        f32(frame.sp + 4) = f32(b + 0x8C) + f32(b + 0x80) * r21;
        f32(frame.sp + 8) = f32(b + 0x90) + f32(b + 0x84) * r21;
    }
    Num r35 = f32(self + 4);
    i32(frame.sp + 0x10) = 0;
    f32(frame.sp + 0x14) = r35;
    i32(frame.sp + 0x18) = 0;
    return ret(call(f_0017B708, 0x1A251C, b, frame.sp + 0x10, frame.sp));
}
DECOMP_PORT(001A2450, kDiffNoResult)

static void decomp_001A2528(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v11;
    if (i32(self) == 0) {
        call(f_001A2450, 0x1A2684, self, b);
        v11 = 0x3D0000;
        if (i32(b + 0x1BB8) > 0) {
            Num r57 = f32(v11 - 0x2534);
            v11 = 1;
            if (1.0f < r57 - f32(self + 8)) {
                i32(self + 4) = 0;
                i32(self) = v11;
                i32(self + 0xC) = 0;
                i32(self + 8) = 0;
            }
        }
    } else {
        v11 = i32(b + 0x1A1C);
        if (v11 == 0) {
            v11 = i32(b + 0x1A70);
            if (v11 == 0) {
                v11 = i32(b + 0x1AC4);
                if (v11 != 0) {
                    v11 = i32(b + 0x1B18);
                    if (v11 != 0) {
                        Num r13 = f32(b + 0x1B64);
                        Num r18 = r13 / x0;
                        if (0.6f < r18) {
                            Num r20 = f32(b + 0x108);
                            if (0.0f < r20 && r20 < r13 * 0.5f) {
                                int32_t v27 = i32(self + 0xC);
                                v11 = v27 + 1;
                                i32(self + 0xC) = v11;
                                if (v11 < 5) return ret(v11);
                                v11 = 0x3D0000;
                                f32(self + 8) = f32(kRaceClock);
                                i32(self) = 0;
                                Num r36 = f32(b + 0xC0);
                                i32(self + 0xC) = v27;
                                f32(self + 4) = max(0.0f, min(1.0f - r18, 1.0f)) * r36 * 9.81f;
                                if (v27 != 0) {
                                    for (;;) {
                                        call(f_001A2450, 0x1A264C, self, b);
                                        v11 = i32(self + 0xC) - 1;
                                        i32(self + 0xC) = v11;
                                        if (v11 == 0) break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        i32(self + 0xC) = 0;
    }
    return ret(v11);
}
DECOMP_PORT(001A2528, 0)

static void decomp_001A26E0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1A26F4, 0x482758);
    Num r10 = f32(0x3F0FF4);
    f32(0x48274C) = r10;
    i32(0x482748) = (int32_t)0xFFFF0000u;
    f32(0x482750) = r10;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(001A26E0, kDiffFloatRet)

static void decomp_001A2728(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x1C1C);
    int32_t v15 = 0;
    if ((call_at(i32(i32(v6) + 0x1C), 0x1A274C, v6) & 0xC) != 0) {
        int32_t v16 = i32(self + 0x260);
        int32_t v20 = call_at(i32(i32(v16) + 0x18), 0x1A276C, v16);
        int32_t v23 = i32(v20);
        int32_t v24 = 3;
        if (v23 != 0) {
            v24 = u8(v23 + 0x34);
            if (v24 == 1) {
                v15 = 0x1000;
                return ret(v15);
            }
        }
        v15 = 0;
        if (v24 == 2) v15 = 0x2000;
    }
    return ret(v15);
}
DECOMP_PORT(001A2728, 0)

static void decomp_001A27B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00189380, 0x1A27D4, self, b);
    int32_t v12 = i32(self + 0x1C1C);
    int32_t v13 = i32(self + 4);
    int32_t v18 = call_at(i32(i32(v12) + 0x1C), 0x1A27F0, v12);
    i32(b + v13 + 0x280) = v18;
    return ret(v18);
}
DECOMP_PORT(001A27B8, 0)

static void decomp_001A2808(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0018A608, 0x1A2828, self, b);
    int32_t v13 = i32(self + 0x1C1C);
    int32_t v14 = b + v10;
    return ret(v14 + call_at(i32(i32(v13) + 0x28), 0x1A2840, v13, v14) - b);
}
DECOMP_PORT(001A2808, 0)

static void decomp_001A2860(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    call(f_0018A068, 0x1A28A4, self, b, c, frame.sp, frame.sp + 4, x0);
    int32_t v26 = i32(self + 0x1C1C);
    call_at(i32(i32(v26) + 0x24), 0x1A28D0, v26, b + i32(frame.sp), c + i32(frame.sp + 4), frame.sp + 8, frame.sp + 0xC, x0);
    int32_t v42 = i32(frame.sp + 4);
    int32_t v43 = i32(frame.sp + 0xC);
    int32_t v44 = i32(frame.sp) + i32(frame.sp + 8);
    i32(d) = v44;
    i32(e) = v42 + v43;
    return ret(v44);
}
DECOMP_PORT(001A2860, 0)

static void decomp_001A2918(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 0x1C1C);
    return ret(call_at(i32(i32(v4) + 0x20), 0x1A2934, v4, b + 0x40) + 0x40);
}
DECOMP_PORT(001A2918, 0)

static void decomp_001A2948(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x260);
    int32_t v10 = call_at(i32(i32(v6) + 0x10), 0x1A296C, v6);
    call(f_001A1F88, 0x1A2978, self, i32(v10 + 0x74));
    Num r20 = f32(self + 0x60);
    int32_t v21 = i32(self + 0x1C08);
    f32(frame.sp) = f32(self + 0x58);
    f32(frame.sp + 4) = r20;
    return ret(call(f_00139380, 0x1A2994, v21, frame.sp));
}
DECOMP_PORT(001A2948, kDiffNoResult)

static void decomp_001A29A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r8 = f32(self + 0x490);
    Num r9 = f32(self + 0x7C);
    Num r12 = f32(self + 0x5C);
    Num r13 = f32(self + 0x60);
    f32(frame.sp + 0x20) = f32(self + 0x58) + r9 * r8;
    f32(frame.sp + 0x24) = r12 + f32(self + 0x80) * r8;
    f32(frame.sp + 0x28) = r13 + f32(self + 0x84) * r8;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    f32(frame.sp) = f32(frame.sp + 0x10);
    f32(frame.sp + 4) = f32(frame.sp + 0x18);
    f32(frame.sp + 0x10) = r9;
    f32(frame.sp + 0x14) = f32(self + 0x84);
    int32_t v29 = 0;
    if (call(f_001741C0, 0x1A2A38) != 0) v29 = i32(i32(i32(self + 0x1C08) + 0x2C) + 0x24);
    return ret(call(f_00139388, 0x1A2A5C, i32(self + 0x1C08), frame.sp, frame.sp + 0x10, v29));
}
DECOMP_PORT(001A29A8, kDiffNoResult)

static void decomp_001A2A70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00189D08, 0x1A2A84, self, b);
    if (i32(self + 0x1C08) != 0) call(f_001A29A8, 0x1A2A98, self);
    i32(self + 0x1C10) = 1;
    return ret(1);
}
DECOMP_PORT(001A2A70, kDiffNoResult)

static void decomp_001A2AB0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0018A988, 0x1A2AC4);
    int32_t v9 = i32(self + 0x1C1C);
    return ret(call_at(i32(i32(v9) + 0x4C), 0x1A2AD8, v9));
}
DECOMP_PORT(001A2AB0, 0)

static void decomp_001A2AE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x1C1C);
    return ret(call_at(i32(i32(v4) + 0x50), 0x1A2B04, v4));
}
DECOMP_PORT(001A2AE8, 0)

static void decomp_001A2B10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_00189648, 0x1A2B44, self, b, c, d, e);
    int32_t v21 = i32(self + 0x1C1C);
    int32_t v29 = call_at(i32(i32(v21) + 0x48), 0x1A2B64, v21, b, c, d, e);
    if (d == 0x6D) {
        v29 = 1;
        i32(self + 0x1C24) = 1;
        i32(self + 0x1C28) = 0;
        i32(self + 0x1C30) = 0;
        i32(self + 0x1C2C) = 0;
    }
    return ret(v29);
}
DECOMP_PORT(001A2B10, 0)

static void decomp_001A2BA8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_0017D338, 0x1A2BDC, self, b, c);
    int32_t v21 = i32(self + 0x1C1C);
    int32_t v29 = call_at(i32(i32(v21) + 0x44), 0x1A2BFC, v21, b, c, d, e);
    if (d == 0x6D) {
        v29 = 1;
        i32(self + 0x1C24) = 1;
        i32(self + 0x1C28) = 0;
        i32(self + 0x1C30) = 0;
        i32(self + 0x1C2C) = 0;
    }
    return ret(v29);
}
DECOMP_PORT(001A2BA8, 0)

static void decomp_001A2C40(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x1C1C);
    return ret(call_at(i32(i32(v4) + 0x3C), 0x1A2C5C, v4));
}
DECOMP_PORT(001A2C40, 0)

static void decomp_001A2C68(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00187708, 0x1A2C7C, self);
    int32_t v9 = i32(self + 0x1C1C);
    return ret(call_at(i32(i32(v9) + 0x40), 0x1A2C90, v9));
}
DECOMP_PORT(001A2C68, 0)

static void decomp_001A2CA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00187210, 0x1A2CB4, self);
    i32(self + 0x1C08) = 0;
    i32(self + 0x1C24) = 1;
    i32(self + 0x1C28) = 0;
    i32(self + 0x1C30) = 0;
    i32(self + 0x1C2C) = 0;
    call(f_001A1F88, 0x1A2CDC, self, 0);
    int32_t v16 = i32(self + 0x1C1C);
    call_at(i32(i32(v16) + 0x30), 0x1A2CF0, v16);
    int32_t v23 = i32(self + 0x1C1C);
    int32_t v27 = call_at(i32(i32(v23) + 0x2C), 0x1A2D04, v23);
    i32(self + 0x1C10) = 0;
    i32(self + 0x1C0C) = 0;
    return ret(v27);
}
DECOMP_PORT(001A2CA0, 0)
