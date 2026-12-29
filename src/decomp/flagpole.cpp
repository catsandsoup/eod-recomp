// Flagpole Race: the pole and who went round it.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0013AE88(void), f_0013E7B8(void), f_00148E68(void), f_00178DB0(void);
void f_00179A08(void), f_0017AF80(void), f_0017B050(void), f_0017B470(void), f_0017B530(void), f_0017BBC0(void), f_0017D898(void);
void f_0017DA48(void), f_00187168(void), f_0019E200(void), f_001BB928(void), f_001D95D0(void), f_001DC890(void), f_001DCEA8(void);
void f_001DCEC0(void), f_00210F98(void), f_00211BA8(void), f_0039BB28(void), f_0039BD68(void);
}

using namespace decomp_lang;

static void decomp_001DB428(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x2C) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x28) = 0;
    return;
}
DECOMP_PORT(001DB428, kDiffNoResult)

static void decomp_001DBCA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(0x3CF1F8);
    int32_t v8 = i32(self + 0x1C08) * 4 + 0xB4800;
    i32(self + 0x98) = 0x4008B0;
    i32(0x3CF1F8) = v3 - 1;
    i32(v8) = 0;
    return tail(f_00187168, self, b, v8, v3 - 1, 0x3D0000);
}
DECOMP_PORT(001DBCA0, 0)

static void decomp_001DBFA8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1DBFBC, 0x48E3C0);
    Num r10 = f32(0x3F0FF4);
    i32(0x48E3B8) = (int32_t)0xFFFF0000u;
    f32(0x48E3B0) = r10;
    i32(0x48E3BC) = (int32_t)0xFFFF0000u;
    f32(0x48E3B4) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(001DBFA8, kDiffFloatRet)

static void decomp_001DBFF8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x1DC010, 4, setup_fix(0x400978 /* "FlagpoleMgr" */));
    i32(v6) = setup_fix(0x400988);
    return ret(v6);
}
DECOMP_PORT(001DBFF8, 0)

static void decomp_001DC030(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x1DC04C, 0x248, setup_fix(0x400968 /* "FlagPole" */));
    call(f_0017D898, 0x1DC058, v7);
    int32_t v19 = i32(0x3CF208);
    i32(v7 + 0x98) = setup_fix(0x4009C0);
    i32(v19 * 4 + 0x3CF200) = v7;
    i32(0x3CF208) = v19 + 1;
    return ret(v7);
}
DECOMP_PORT(001DC030, 0)

static void decomp_001DC098(void) {
    const int32_t c = arg(2);
    return ret((uint32_t)((c & 0xF) - 3) >= (uint32_t)4);
}
DECOMP_PORT(001DC098, 0)

static void decomp_001DC0B0(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r257;
    Num r261;
    int32_t v279;
    int32_t v283;
    int32_t v33;
    int32_t v34;
    int32_t v289;
    int32_t v296;
    int32_t v41;
    int32_t v299;
    int32_t v45;
    int32_t car;
    int32_t v304;
    int32_t v51;
    int32_t v55;
    int32_t v313;
    Num r58;
    int32_t v317;
    Num r66;
    int32_t v322;
    int32_t v323;
    Num r70;
    int32_t v327;
    uint64_t v85;
    int32_t v87;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    Num r95;
    int32_t v97;
    Num r105;
    Num r106;
    Num r113;
    Num r115;
    Num r119;
    Num r124;
    Num r129;
    Num r130;
    Num r137;
    Num r138;
    Num r140;
    Num r142;
    Num r150;
    Num r151;
    int32_t v155;
    Num r157;
    Num r159;
    Num r160;
    Num r165;
    Num r167;
    Num r172;
    Num r174;
    int32_t v178;
    uint64_t v187;
    int32_t v190;
    Num r197;
    Num r199;
    Num r201;
    Num r202;
    int32_t v213;
    Num r225;
    Num r245;
    Num r247;
    Num r251;
    Num r252;
    Num r254;
    Num r255;
    i32(frame.sp + 0x44) = self;
    i32(frame.sp + 0x48) = f;
    v33 = 0;
    if (call(f_00210F98, 0x1DC110) == 1) {
        v34 = i32(e);
        v41 = (int32_t)((uint32_t)v34 >> 0x10) & 0xF;
        i32(frame.sp + 0x40) = v34 & (int32_t)0xFFF0FFFFu;
        v45 = i32(v41 * 4 + 0x3CF200);
        car = call(f_00179A08, 0x1DC158, d);
        v51 = i32(car + 0x260);
        v55 = call_at(i32(i32(v51) + 0x18), 0x1DC170, v51);
        r58 = f32(v45 + 0x1F0);
        r66 = f32(v55 + 0x4C) - f32(v45 + 0x1F4);
        if (r66 < -r58 * 0.5f) r66 += r58;
        if (r58 * 0.5f < r66) r66 -= r58;
        r70 = f32(car + 0x490);
        f32(frame.sp + 0x20) = f32(car + 0x58) + f32(car + 0x7C) * r70;
        f32(frame.sp + 0x24) = f32(car + 0x5C) + f32(car + 0x80) * r70;
        f32(frame.sp + 0x28) = f32(car + 0x60) + f32(car + 0x84) * r70;
        v85 = u64(frame.sp + 0x20);
        u64(frame.sp + 0x10) = v85;
        i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
        v87 = i32(frame.sp + 0x40);
        v90 = v87 & 0xFF00;
        v91 = v87 & 0xF;
        f32(frame.sp) = f32(frame.sp + 0x10);
        i32(frame.sp + 0x4C) = v90;
        f32(frame.sp + 4) = f32(frame.sp + 0x18);
        v93 = (v87 & 0xF0) >> 4;
        r95 = f32(car + 0x1B64);
        if ((uint32_t)v91 < (uint32_t)9) {
            v97 = v91;
            if (v97 == 0) {
                v213 = v93 * 0x10;
                if (!(f32(v45 + 0x1E0) < r66)) goto L1DC66C;
                v279 = i32(car + 0x260);
                v283 = call_at(i32(i32(v279) + 0x10), 0x1DC290, v279);
                if (i32(v283) > 0) {
                    v289 = i32(v45 + 0x240);
                    ++v91;
                    i32(v45 + 0x240) = v289 + 1;
                    v93 = modulo(v289, 3);
                }
            } else {
                if (v97 == 1) {
                    r245 = to_float(v93) * 2.5f + 3.25f;
                    r247 = f32(v45 + 0x1F8) + f32(v45 + 0x208) * r245;
                    f32(frame.sp + 0x10) = r247;
                    r251 = f32(v45 + 0x1FC) + f32(v45 + 0x20C) * r245;
                    f32(frame.sp + 0x14) = r251;
                    r252 = f32(v45 + 0x1DC);
                    if (r66 < r252) {
                        r254 = f32(v45 + 0x1E0);
                        r255 = f32(b);
                        r257 = f32(b + 4);
                        r261 = (r66 - r254) / (r252 - r254);
                        f32(frame.sp + 0x34) = r257 + (r251 - r257) * r261;
                        f32(frame.sp + 0x30) = r255 + (r247 - r255) * r261;
                        u64(b) = u64(frame.sp + 0x30);
                        v213 = v93 * 0x10;
                        goto L1DC66C;
                    }
                    u64(b) = u64(frame.sp + 0x10);
                    v91 = call(f_0013E7B8, 0x1DC390, Num(-r66), r95, r95, Num(9.81f)) != 0 ? 2 : v91;
                } else {
                    if (v97 == 2) {
                        r225 = to_float(v93) * 2.5f + 3.25f;
                        f32(b) = f32(v45 + 0x1F8) + f32(v45 + 0x208) * r225;
                        f32(b + 4) = f32(v45 + 0x1FC) + f32(v45 + 0x20C) * r225;
                        if (-10.0f < r66) v91 = 3;
                        f32(c) = 11.111112f;
                    } else {
                        if (v97 == 7) {
                            r197 = f32(v45 + 0x1E8);
                            r199 = f32(v45 + 0x1EC);
                            r201 = f32(b + 4);
                            r202 = r66 / (f32(v45 + 0x1E4) * 0.5f);
                            f32(frame.sp + 0x10) = r197 + (f32(b) - r197) * r202;
                            f32(frame.sp + 0x14) = r199 + (r201 - r199) * r202;
                            u64(b) = u64(frame.sp + 0x10);
                            if (!(f32(v45 + 0x1E4) * 0.5f < r66)) {
                                v213 = v93 * 0x10;
                                goto L1DC66C;
                            }
                            ++v91;
                        } else {
                            if (v97 == 8) {
                                v93 = 0;
                            } else {
                                r105 = 0.7853982f;
                                r106 = f32(v45 + 0x1F8);
                                if (v91 == 3) r105 = 2.3561945f;
                                r113 = f32(frame.sp) - r106;
                                r115 = f32(i32(v55) + 0x28);
                                f32(frame.sp + 0x10) = r113;
                                r119 = r115 * 0.8f;
                                f32(frame.sp + 0x14) = f32(frame.sp + 4) - f32(v45 + 0x1FC);
                                r124 = call_f(f_0039BB28, 0x1DC478, r105);
                                r129 = call_f(f_0039BD68, 0x1DC484, r105);
                                r130 = f32(frame.sp + 0x14);
                                r137 = r113 * r129 + r130 * r124;
                                r138 = f32(frame.sp + 0x10) * r124 - r130 * r129;
                                r140 = r138 * r138 + r137 * r137;
                                f32(frame.sp + 0x14) = r137;
                                f32(frame.sp + 0x10) = r138;
                                if (r119 * r119 < r140) {
                                    r142 = sqrt(r140);
                                    if (abs(r142) <= 1.1920929e-07f) {
                                        r150 = f32(v45 + 0x1F8);
                                        goto L1DC50C;
                                    }
                                    r151 = r119 / r142;
                                    f32(frame.sp + 0x10) = r138 * r151;
                                    f32(frame.sp + 0x14) = f32(frame.sp + 0x14) * r151;
                                }
                                r150 = f32(v45 + 0x1F8);
L1DC50C:
                                v155 = 1;
                                r157 = f32(frame.sp + 0x14);
                                r159 = f32(frame.sp);
                                r160 = f32(frame.sp + 4);
                                f32(b) = r150 + f32(frame.sp + 0x10);
                                f32(b + 4) = f32(v45 + 0x1FC) + r157;
                                r165 = r159 - f32(v45 + 0x1F8);
                                f32(frame.sp + 0x10) = r165;
                                r167 = r160 - f32(v45 + 0x1FC);
                                f32(frame.sp + 0x14) = r167;
                                r172 = f32(v45 + 0x204);
                                r174 = f32(v45 + 0x200);
                                if (!(0.0f < r165 * f32(v45 + 0x208) + r167 * f32(v45 + 0x20C))) v155 = 0;
                                v178 = 0;
                                if (0.0f < r165 * r174 + r167 * r172) v178 = 2;
                                v187 = u64(0x400950);
                                u64(frame.sp + 0x20) = u64(0x400948);
                                u64(frame.sp + 0x28) = v187;
                                v190 = i32(frame.sp + (v155 | v178) * 4 + 0x20);
                                f32(c) = 11.111112f;
                                v91 = v190 == ((v91 - 2) & 3) ? v91 + 1 : v91;
                            }
                        }
                    }
                }
            }
        }
        v213 = v93 * 0x10;
L1DC66C:
        i32(frame.sp + 0x40) = v91 | v213;
        v296 = call(f_001DC890, 0x1DC67C, v91);
        v299 = i32(frame.sp + 0x40);
        if (v296 != 0) {
            v304 = i32(frame.sp + 0x4C);
            if (30.0f < abs(r66)) i32(frame.sp + 0x40) = i32(frame.sp + 0x40) + (0xFF00 >= v304 + 0x100 ? v304 + 0x100 : 0xFF00);
            v299 = i32(frame.sp + 0x40);
        }
        v313 = v41 << 0x10;
        if (v299 == 8) {
            v299 = 0;
            v317 = i32(0x3CF208);
            i32(frame.sp + 0x40) = 0;
            v313 = modulo(v41 + 1, v317) << 0x10;
        }
        v322 = v299 | v313;
        i32(e) = v322;
        v323 = call(f_001DCEA8, 0x1DC708, kKeep, v322);
        v327 = i32(frame.sp + 0x48);
        if (v323 != 0) i32(v327) = i32(v327) | 0x22F;
        v33 = v323;
    }
    return ret(v33);
}
DECOMP_PORT(001DC0B0, 0)

static void decomp_001DC768(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t v8;
    if ((b & 0xFF00) == 0) {
        v8 = call(f_001DC890, 0x1DC794, b & (int32_t)0xFFF0FFFFu) == 0 ? 0 : 2;
    } else {
        v8 = 1;
    }
    return ret(v8);
}
DECOMP_PORT(001DC768, 0)

static void decomp_001DC7B0(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v16 = i32(((int32_t)((uint32_t)d >> 0xE) & 0x3C) + 0x3CF200);
    int32_t v17 = call(f_001DC890, 0x1DC7EC, d);
    if (v17 != 0) {
        i32(v16 + 0x244) = modulo(i32(v16 + 0x244) + 1, 5);
        int32_t v27 = call(f_00178DB0, 0x1DC810);
        Num r34 = call_f(f_001BB928, 0x1DC81C);
        call(f_001D95D0, 0x1DC854, b, v27, r34, Num(f32(v16 + 0x1F4) - 10.0f - to_float(i32(v16 + 0x244)) * 6.0f));
    }
    return ret(v17);
}
DECOMP_PORT(001DC7B0, 0)

static void decomp_001DC878(void) {
    const int32_t b = arg(1);
    return ret(0xB300 < (b & 0xFF00));
}
DECOMP_PORT(001DC878, 0)

static void decomp_001DC888(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00148E68, self, b);
}
DECOMP_PORT(001DC888, 0)

static void decomp_001DC890(void) {
    const int32_t self = arg(0);
    return ret((uint32_t)((self & 0xF) - 3) < (uint32_t)4);
}
DECOMP_PORT(001DC890, 0)

static void decomp_001DC8A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017BBC0, 0x1DC8B4, self);
    call(f_0017AF80, 0x1DC8C0, self, self + 0x210);
    i32(self + 0x104) = 0;
    i32(self + 0x10C) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x110) = 0;
    i32(self + 0x20) = i32(self + 0x24);
    i32(self + 0x118) = 0;
    i32(self + 0x114) = 0;
    return ret(self + 0x104);
}
DECOMP_PORT(001DC8A0, 0)

static void decomp_001DC8F8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B470, 0x1DC930, self, b);
    call(f_001DCEC0, 0x1DC94C, self, b + 0x18, b + 0x20, Num(f32(b + 0x2C)));
    f32(self + 0x234) = f32(b + 0x18);
    i32(self + 0x238) = 0;
    f32(self + 0x23C) = f32(b + 0x1C);
    call(f_00211BA8, 0x1DC978, self + 0x234, frame.sp, frame.sp + 0x50);
    i32(frame.sp + 0x10) = 0;
    f32(frame.sp + 0x14) = 1.0f;
    u64(frame.sp + 0x20) = u64(frame.sp);
    i32(frame.sp + 0x28) = i32(frame.sp + 8);
    i32(frame.sp + 0x34) = 0;
    Num r42 = f32(frame.sp + 0x10);
    Num r43 = f32(frame.sp + 0x14);
    f32(frame.sp + 0x30) = r42;
    f32(frame.sp + 0x38) = r43;
    Num r44 = f32(frame.sp + 0x34);
    Num r48 = f32(frame.sp + 0x24) * r43 - f32(frame.sp + 0x28) * r44;
    Num r49 = f32(frame.sp + 0x20);
    f32(frame.sp + 0x40) = r48;
    Num r50 = f32(frame.sp + 0x24);
    Num r53 = f32(frame.sp + 0x28) * r42 - r49 * r43;
    Num r54 = f32(frame.sp + 0x28);
    f32(frame.sp + 0x44) = r53;
    Num r58 = rsqrt(1.0f, r49 * r49 + r50 * r50 + r54 * r54);
    Num r65 = r49 * r44 - f32(frame.sp + 0x24) * r42;
    f32(frame.sp + 0x48) = r65;
    Num r72 = rsqrt(1.0f, r48 * r48 + r53 * r53 + r65 * r65);
    Num r76 = r53 * f32(frame.sp + 0x28) - r65 * f32(frame.sp + 0x24);
    f32(frame.sp + 0x30) = r76;
    Num r81 = r65 * r49 - r48 * f32(frame.sp + 0x28);
    f32(frame.sp + 0x34) = r81;
    Num r84 = r48 * f32(frame.sp + 0x24) - r53 * r49;
    f32(frame.sp + 0x40) = r48 * r72;
    f32(frame.sp + 0x44) = r53 * r72;
    Num r88 = rsqrt(1.0f, r76 * r76 + r81 * r81 + r84 * r84);
    f32(frame.sp + 0x48) = r65 * r72;
    f32(frame.sp + 0x20) = r49 * r58;
    f32(frame.sp + 0x24) = r50 * r58;
    f32(frame.sp + 0x28) = r54 * r58;
    f32(frame.sp + 0x30) = r76 * r88;
    f32(frame.sp + 0x34) = r81 * r88;
    f32(frame.sp + 0x38) = r84 * r88;
    int32_t v93 = i32(frame.sp + 0x48);
    u64(self + 0x210) = u64(frame.sp + 0x40);
    i32(self + 0x218) = v93;
    int32_t v95 = i32(frame.sp + 0x28);
    u64(self + 0x21C) = u64(frame.sp + 0x20);
    i32(self + 0x224) = v95;
    int32_t v97 = i32(frame.sp + 0x38);
    u64(self + 0x228) = u64(frame.sp + 0x30);
    i32(self + 0x230) = v97;
    Num r100 = call_f(f_0039BB28, 0x1DCAFC, Num(-1.5707964f));
    Num r107 = call_f(f_0039BD68, 0x1DCB10, Num(-1.5707964f));
    f32(frame.sp + 0x28) = r44;
    f32(frame.sp + 0x30) = r100;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x14) = r44;
    f32(frame.sp + 0x18) = r44;
    f32(frame.sp + 0x1C) = r44;
    f32(frame.sp + 0x20) = r100;
    f32(frame.sp + 0x2C) = -r107;
    f32(frame.sp + 0x24) = r107;
    Num r111 = f32(frame.sp + 0x14);
    Num r112 = f32(frame.sp + 0x18);
    Num r113 = f32(frame.sp + 0x20);
    Num r114 = f32(frame.sp + 0x24);
    Num r115 = f32(self + 0x210);
    Num r116 = f32(frame.sp + 0x1C);
    Num r117 = f32(self + 0x21C);
    Num r118 = f32(self + 0x228);
    Num r119 = f32(frame.sp + 0x30);
    Num r123 = f32(frame.sp + 0x28);
    Num r127 = f32(frame.sp + 0x2C);
    Num r131 = f32(self + 0x220);
    Num r132 = f32(self + 0x22C);
    Num r133 = f32(self + 0x214);
    Num r134 = f32(self + 0x218);
    Num r138 = f32(self + 0x224);
    Num r142 = f32(self + 0x230);
    f32(self + 0x210) = r115 * 1.0f + r117 * r111 + r118 * r112;
    f32(self + 0x218) = r134 * 1.0f + r138 * r111 + r142 * r112;
    f32(self + 0x21C) = r115 * r116 + r117 * r113 + r118 * r114;
    f32(self + 0x228) = r115 * r123 + r117 * r127 + r118 * r119;
    f32(self + 0x214) = r133 * 1.0f + r131 * r111 + r132 * r112;
    f32(self + 0x220) = r133 * r116 + r131 * r113 + r132 * r114;
    f32(self + 0x22C) = r133 * r123 + r131 * r127 + r132 * r119;
    f32(self + 0x224) = r134 * r116 + r138 * r113 + r142 * r114;
    f32(self + 0x230) = r134 * r123 + r138 * r127 + r142 * r119;
    call(f_0017AF80, 0x1DCC18, self, self + 0x210);
    int32_t v161 = call(f_0012E870, 0x1DCC28, 0xC8, 0x400958 /* "flagpole-tube" */);
    int32_t v178 = call(f_0019E200, 0x1DCC64, v161, self + 0x64, self, Num(437992.1f), Num(0.8f), Num(0.3f), Num(10.0f));
    call_at(i32(i32(v178 + 0x1C) + 0x2C), 0x1DCC7C, v178, 0x6E);
    int32_t v192 = call(f_0017B050, 0x1DCC88, self, v178);
    i32(self + 0x1D4) = 1;
    i32(self + 0x1D8) = 0;
    return ret(v192);
}
DECOMP_PORT(001DC8F8, 0)

static void decomp_001DCCB8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v9 = call(f_0017B530, 0x1DCCD8, self);
    int32_t v12 = i32(self + 0x20);
    int32_t v13 = self + 0x10;
    if (v12 > 0) {
        for (;;) {
            int32_t v14 = 0;
            if (i >= 0 && i < v12) v14 = i32(v13);
            ++i;
            v13 += 4;
            call_at(i32(i32(v14 + 0x1C) + 0x24), 0x1DCD10, v14);
            v12 = i32(self + 0x20);
            v9 = i < v12;
            if (v9 == 0) break;
        }
    }
    i32(self + 0x244) = 0;
    i32(self + 0x240) = 0;
    return ret(v9);
}
DECOMP_PORT(001DCCB8, 0)

static void decomp_001DCD40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4;
    int32_t v5;
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v24;
    v4 = i32(0x3CF208);
    v5 = 0;
    i32(self + 0x98) = setup_fix(0x4009C0);
    if (v4 > 0) {
        v9 = v4 & 3;
        v10 = 0x3CF200;
        v11 = 0x3CF200;
        if (v4 > 0) {
            if (v9 == 0) {
                v18 = i32(v10);
                goto L1DCDEC;
            }
            if (v9 < 2) {
                v17 = i32(v10);
                goto L1DCDCC;
            }
            if (v9 < 3) {
                v16 = i32(v10);
            } else {
                v15 = 0x3CF200;
                if (i32(0x3CF200) == self) goto L1DCE34;
                v11 = v15 + 4;
                v5 = 1;
                v10 = v11;
                v16 = i32(v10);
            }
            v15 = v11;
            if (v16 == self) goto L1DCE34;
            v11 = v15 + 4;
            v10 += 4;
            ++v5;
        }
        v17 = i32(v10);
L1DCDCC:
        v15 = v11;
        if (v17 == self) goto L1DCE34;
        ++v5;
        v11 = v15 + 4;
        v10 += 4;
        if (v5 >= v4) return tail(f_0017DA48, self, b);
L1DCDE8:
        for (;;) {
            v18 = i32(v10);
            break;
        }
L1DCDEC:
        v15 = v11;
        if (v18 != self) {
            v15 += 4;
            if (i32(v10 + 4) != self) {
                v15 = v11 + 8;
                if (i32(v10 + 8) != self) {
                    v15 = v11 + 0xC;
                    if (i32(v10 + 0xC) != self) {
                        v5 += 4;
                        v10 += 0x10;
                        v11 += 0x10;
                        if (v5 < v4) goto L1DCDE8;
                        return tail(f_0017DA48, self, b);
                    }
                }
            }
        }
L1DCE34:
        v24 = i32(0x3CF208);
        i32(0x3CF208) = v24 - 1;
        i32(v15) = i32(v24 * 4 + 0x3CF1FC);
    }
    return tail(f_0017DA48, self, b);
}
DECOMP_PORT(001DCD40, 0)

static void decomp_001DCE58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DCE58, 0)

static void decomp_001DCE60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DCE60, 0)

static void decomp_001DCE68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DCE68, 0)

static void decomp_001DCE70(void) {
    return ret(2);
}
DECOMP_PORT(001DCE70, 0)

static void decomp_001DCE78(void) {
    return ret(0);
}
DECOMP_PORT(001DCE78, 0)

static void decomp_001DCE80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4BA8;
    if ((b & 1) == 0) return ret(0x3F4BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001DCE80, 0)

static void decomp_001DCEA8(void) {
    const int32_t b = arg(1);
    return ret((b & (int32_t)0xFFF0FFFFu) != 0);
}
DECOMP_PORT(001DCEA8, 0)

static void decomp_001DCEC0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    f32(self + 0x1F0) = call_f(f_0013AE88, 0x1DCEEC);
    f32(self + 0x1F4) = x0;
    u64(self + 0x1F8) = u64(b);
    u64(self + 0x200) = u64(c);
    u64(self + 0x208) = u64(self + 0x200);
    Num r24 = f32(self + 0x208);
    f32(self + 0x208) = f32(self + 0x20C);
    f32(self + 0x20C) = -r24;
    f32(self + 0x1E0) = -60.0f;
    f32(self + 0x1DC) = -40.0f;
    f32(self + 0x1E4) = 30.0f;
    Num r36 = f32(c);
    Num r37 = f32(self + 0x20C);
    Num r38 = f32(self + 0x1F8) + f32(self + 0x208) * 8.25f;
    Num r40 = f32(self + 0x1FC);
    f32(frame.sp) = r38;
    Num r45 = r40 + r37 * 8.25f;
    f32(self + 0x1E8) = r38 + r36 * 30.0f;
    f32(frame.sp + 4) = r45;
    f32(self + 0x1EC) = r45 + f32(c + 4) * 30.0f;
    return ret(self + 0x208);
}
DECOMP_PORT(001DCEC0, kDiffNoResult)

static void decomp_001DCFD0(void) {
    return ret(0);
}
DECOMP_PORT(001DCFD0, 0)

static void decomp_001DCFD8(void) {
    return ret(0);
}
DECOMP_PORT(001DCFD8, 0)
