// Survival: the save circles, the timer and the drivers.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011C4A0(void), f_0011DF78(void), f_0011E960(void), f_00125388(void), f_0012DC30(void), f_0012DC38(void);
void f_0012E7D0(void), f_0012E870(void), f_0012F2A8(void), f_0012F470(void), f_0013D460(void), f_0013E7B8(void), f_0013F8B8(void);
void f_00144B60(void), f_00144BB0(void), f_00144BC0(void), f_00151700(void), f_00151768(void), f_00151930(void), f_001519E8(void);
void f_00151BA0(void), f_001606A0(void), f_001612D0(void), f_00161EE8(void), f_00162938(void), f_00162968(void), f_001629A0(void);
void f_00162A28(void), f_00162A50(void), f_00162CD0(void), f_00162D08(void), f_00162D88(void), f_00162E00(void), f_00162F48(void);
void f_00162FF8(void), f_001631C0(void), f_00163200(void), f_00163288(void), f_00179888(void), f_00179A08(void), f_0018A970(void);
void f_0018AA28(void), f_0018AA30(void), f_0018AA50(void), f_0018AA58(void), f_0018AA60(void), f_0018AA68(void), f_0018AA70(void);
void f_0018AA78(void), f_0018AA80(void), f_00197758(void), f_00197890(void), f_001D8F58(void), f_001DA528(void), f_001DA9C8(void);
void f_002018E0(void), f_002112E8(void), f_00211CB8(void), f_00331DF0(void), f_00337718(void), f_0034DB70(void), f_0034DFE0(void);
void f_0034E4D8(void), f_0034E518(void), f_0034F4A8(void), f_0034F630(void), f_0034F710(void), f_0034F760(void), f_0034F888(void);
void f_0034F8D0(void), f_00351320(void), f_00355290(void), f_0039C890(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void);
void f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_001606A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r5;
    int32_t v7;
    Num r16;
    Num r31;
    int32_t v32;
    Num r42;
    Num r56;
    int32_t v57;
    Num r67;
    Num r80;
    int32_t v81;
    Num r89;
    int32_t v1 = (int32_t)((uint32_t)self >> 0x18);
    int32_t v2 = v1 & 0xFF;
    if (v2 < 0) {
        Num r11 = to_float((v1 & 1) | (int32_t)((uint32_t)v2 >> 1));
        r5 = r11 + r11;
        v7 = (int32_t)((uint32_t)b >> 0x18);
    } else {
        r5 = to_float(v2);
        v7 = (int32_t)((uint32_t)b >> 0x18);
    }
    int32_t v12 = v7 & 0xFF;
    int32_t v13 = v7 & 1;
    if (v12 < 0) {
        Num r20 = to_float(v13 | (int32_t)((uint32_t)v12 >> 1));
        r16 = r20 + r20 - r5;
    } else {
        r16 = to_float(v12) - r5;
    }
    int32_t v22 = (int32_t)((uint32_t)self >> 0x10);
    int32_t v23 = v22 & 0xFF;
    Num r26 = r5 + r16 * x0;
    if (v23 < 0) {
        Num r37 = to_float((v22 & 1) | (int32_t)((uint32_t)v23 >> 1));
        r31 = r37 + r37;
        v32 = (int32_t)((uint32_t)b >> 0x10);
    } else {
        r31 = to_float(v23);
        v32 = (int32_t)((uint32_t)b >> 0x10);
    }
    int32_t v38 = v32 & 0xFF;
    int32_t v39 = v32 & 1;
    if (v38 < 0) {
        Num r46 = to_float(v39 | (int32_t)((uint32_t)v38 >> 1));
        r42 = r46 + r46 - r31;
    } else {
        r42 = to_float(v38) - r31;
    }
    int32_t v48 = (int32_t)((uint32_t)self >> 8);
    int32_t v49 = v48 & 0xFF;
    Num r51 = r31 + r42 * x0;
    if (v49 < 0) {
        Num r62 = to_float((v48 & 1) | (int32_t)((uint32_t)v49 >> 1));
        r56 = r62 + r62;
        v57 = (int32_t)((uint32_t)b >> 8);
    } else {
        r56 = to_float(v49);
        v57 = (int32_t)((uint32_t)b >> 8);
    }
    int32_t v63 = v57 & 0xFF;
    int32_t v64 = v57 & 1;
    if (v63 < 0) {
        Num r71 = to_float(v64 | (int32_t)((uint32_t)v63 >> 1));
        r67 = r71 + r71 - r56;
    } else {
        r67 = to_float(v63) - r56;
    }
    int32_t v73 = self & 0xFF;
    Num r75 = r56 + r67 * x0;
    if (v73 < 0) {
        Num r86 = to_float((self & 1) | (int32_t)((uint32_t)v73 >> 1));
        r80 = r86 + r86;
        v81 = b & 0xFF;
    } else {
        r80 = to_float(v73);
        v81 = b & 0xFF;
    }
    if (v81 < 0) {
        Num r94 = to_float((b & 1) | (int32_t)((uint32_t)v81 >> 1));
        r89 = r94 + r94 - r80;
    } else {
        r89 = to_float(v81) - r80;
    }
    return ret(((to_int(r26) & 0xFF) << 0x18) | (to_int(r80 + r89 * x0) & 0xFF) | (((to_int(r75) & 0xFF) * 0x100) | ((to_int(r51) & 0xFF) << 0x10)));
}
DECOMP_PORT(001606A0, 0)

static void decomp_001608F8(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    int32_t v21;
    int32_t v29;
    int32_t v36;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    int32_t v43;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v55;
    int32_t i;
    int32_t v64;
    int32_t v67;
    int32_t v71;
    int32_t v78;
    int32_t v82;
    int32_t v102;
    int32_t v108;
    int32_t v109;
    int32_t v115;
    int32_t v123;
    int32_t v124;
    int32_t v126;
    int32_t v136;
    int32_t v140;
    Num r148;
    Num r149;
    Num r152;
    Num r156;
    Num r159;
    Num r161;
    Num r163;
    Num r167;
    Num r169;
    Num r171;
    Num r172;
    Num r174;
    Num r175;
    Num r179;
    Num r182;
    int32_t v188;
    int32_t j;
    int32_t v191;
    int32_t v200;
    Num r204;
    Num r206;
    int32_t v207;
    Num r208;
    Num r213;
    Num r216;
    Num r217;
    Num r218;
    Num r219;
    Num r221;
    Num r222;
    Num r223;
    int32_t v245;
    int32_t v247;
    int32_t v248;
    int32_t v249;
    int32_t v251;
    int32_t v252;
    int32_t v255;
    int32_t v257;
    int32_t v259;
    int32_t v261;
    int32_t v263;
    int32_t v265;
    int32_t v267;
    int32_t v270;
    int32_t v271;
    int32_t v272;
    int32_t v273;
    int32_t v274;
    int32_t v276;
    int32_t v277;
    int32_t v279;
    int32_t v292;
    int32_t v297;
    int32_t v298;
    int32_t v299;
    int32_t v300;
    int32_t v301;
    int32_t v307;
    int32_t v324;
    int32_t v327;
    int32_t v332;
    int32_t v349;
    int32_t v352;
    int32_t v355;
    int32_t v396;
    Num r406;
    Num r410;
    int32_t v417;
    int32_t v429;
    int32_t v432;
    int32_t v439;
    v21 = call(f_0012E870, 0x160948, 0x1294, 0x3F6D68 /* "SaveRingMaster" */);
    i32(frame.sp + 0xC4) = v21 + 0x10FC;
    v29 = i32(setup_fix(self + 0x98C));
    i32(v21) = 0x3F6D88;
    i32(v21 + 8) = v29;
    v36 = call(f_0012E7D0, 0x160984, v29 * 0xC, 0x3F6B38 /* "saveringmr::tab" */);
    v39 = i32(setup_fix(self + 0x98C));
    v40 = 0;
    i32(v21 + 4) = v36;
    if (v39 > 0) {
        v42 = self + 0x2C;
        v43 = v39 & 3;
        if (v39 > 0) {
            if (v43 == 0) {
                v51 = i32(v42);
                goto L160A14;
            }
            if (v43 < 2) {
                v50 = i32(v42);
                goto L1609F8;
            }
            if (v43 < 3) {
                v49 = i32(v42);
            } else {
                v42 = self + 0xA4;
                if (i32(self + 0x2C) == 0x50) {
                    v48 = 0;
                    goto L160A60;
                }
                v40 = 1;
                v49 = i32(v42);
            }
            v42 += 0x78;
            if (v49 == 0x50) goto L160A1C;
            ++v40;
        }
        v50 = i32(v42);
L1609F8:
        v48 = v40;
        if (v50 == 0x50) goto L160A60;
        ++v40;
        v42 += 0x78;
        if (v40 >= v39) goto L160A5C;
L160A10:
        for (;;) {
            v51 = i32(v42);
            break;
        }
L160A14:
        if (v51 != 0x50) {
            v55 = v40 + 1;
            if (i32(v42 + 0x78) != 0x50) {
                v55 = v40 + 2;
                if (i32(v42 + 0xF0) != 0x50) {
                    v55 = v40 + 3;
                    if (i32(v42 + 0x168) != 0x50) {
                        v40 += 4;
                        v42 += 0x1E0;
                        if (v40 < v39) goto L160A10;
                        goto L160A5C;
                    }
                }
            }
            v48 = v55;
            goto L160A60;
        }
L160A1C:
        v48 = v40;
        goto L160A60;
    }
L160A5C:
    v48 = -1;
L160A60:
    i32(v21 + 0x1290) = v48;
    i = 0;
    i32(v21 + 0xC) = call(f_0013D460, 0x160A6C);
    if (i32(v21 + 8) > 0) {
        v64 = 0;
        for (;;) {
            v67 = call(f_001612D0, 0x160A8C, v21, i);
            ++i;
            v71 = i32(v21 + 8);
            i32(v64 + i32(v21 + 4)) = v67;
            v64 += 0xC;
            if (i >= v71) break;
        }
    }
    v78 = call(f_00125388, 0x160AC0, i32(setup_fix(self + 0x9D0)));
    v82 = i32(v78 + 0x20);
    i32(frame.sp + 0xC0) = v82;
    call_at(i32(i32(v82) + 0x3C), 0x160AE8, frame.sp, v82, 0x3F6B48 /* "attacker_start" */);
    u64(v21 + 0x10) = u64(frame.sp);
    call(f_00151768, 0x160B10, frame.sp + 0x10, 0x3F6B58 /* "Save Ring" */, 0x3F6B68 /* "points" */);
    v102 = i32(frame.sp + 0x10);
    i32(v21 + 0x10D8) = 0;
    v108 = i8(0x3F6B74);
    v109 = i8(0x3F6B75);
    i32(frame.sp + 0x20) = i32(0x3F6B70 /* "point0" */);
    i8(frame.sp + 0x24) = v108;
    i8(frame.sp + 0x25) = v109;
    i8(frame.sp + 0x26) = i8(0x3F6B76);
    call(f_003A5FD0, 0x160B58, frame.sp + 0x27, 0, 9);
    v115 = i32(v102);
    for (;;) {
        if (call_at(i32(v115 + 0xC), 0x160C3C, v102, frame.sp + 0x20) != 0) {
            if (i32(v21 + 0x10D8) < 8) {
                v396 = i32(v102);
            } else {
                call(f_00331DF0, 0x160B78, 0x3F6B78 /* "SaveRing (aka survival): Too many circles, can only handle %" */, 8);
                v396 = i32(v102);
            }
            call_at(i32(v396 + 0x3C), 0x160B90, frame.sp, v102, frame.sp + 0x20);
            r406 = f32(frame.sp);
            r410 = f32(frame.sp + 4);
            u64(i32(v21 + 0x10D8) * 0x218 + v21 + 0x18) = u64(frame.sp);
            v417 = i32(v21 + 0x10D8) * 0x218 + v21;
            f32(v417 + 0x28) = r410;
            f32(v417 + 0x20) = r406;
            i32(v417 + 0x24) = 0;
            call(f_00211CB8, 0x160BDC, v417 + 0x20);
            u64(frame.sp + 0x30) = u64(frame.sp);
            v429 = call(f_001519E8, 0x160C00, frame.sp + 0x30, 0xC, Num(23.0f));
            v432 = i32(v21 + 0x10D8);
            i32(v21 + 0x10D8) = v432 + 1;
            v439 = v432 * 0x218 + v21 + 0x2C;
            i32(v439) = v429;
            call(f_003A7068, 0x160C28, frame.sp + 0x20, 0x3F6BC0 /* "point%d" */, v432 + 1, v439);
            v115 = i32(v102);
        } else {
            v123 = i32(v21 + 0x10D8);
            v124 = 0;
            if (v123 > 0) {
                i32(frame.sp + 0xC8) = frame.sp + 0x80;
                v126 = v124 + 1;
L160C60:
                for (;;) {
                    v136 = v124 * 0x218;
                    v140 = v136 + v21;
                    u64(frame.sp + 0x30) = u64(v140 + 0x18);
                    u64(frame.sp) = u64(modulo(v126, v123) * 0x218 + v21 + 0x18);
                    r148 = f32(frame.sp) - f32(frame.sp + 0x30);
                    r149 = f32(frame.sp + 4) - f32(frame.sp + 0x34);
                    f32(frame.sp + 0x40) = r148;
                    r152 = sqrt(r148 * r148 + r149 * r149);
                    f32(frame.sp + 0x44) = r149;
                    if (0.001f < r152) {
                        r156 = 1.0f / r152;
                        f32(frame.sp + 0x44) = r149 * r156;
                        f32(frame.sp + 0x40) = r148 * r156;
                    }
                    r159 = f32(frame.sp + 0x40);
                    r161 = f32(frame.sp + 0x44);
                    i32(frame.sp + 0x54) = 0;
                    r163 = -r159;
                    r167 = f32(frame.sp + 0x54);
                    r169 = r161 * -3.0f;
                    r171 = r167 * -3.0f;
                    r172 = f32(v140 + 0x28);
                    r174 = f32(v140 + 0x24);
                    r175 = f32(v140 + 0x20) + r169;
                    f32(frame.sp + 0x50) = r159;
                    r179 = r174 + r171;
                    f32(frame.sp + 0x58) = r161;
                    f32(frame.sp + 0x70) = r175;
                    f32(frame.sp + 0x60) = r161;
                    r182 = r161 * 6.0f;
                    f32(frame.sp + 0x68) = r163;
                    i32(frame.sp + 0x64) = 0;
                    f32(frame.sp + 0x74) = r179;
                    f32(frame.sp + 0x70) = r175 + r159 * -3.0f;
                    f32(frame.sp + 0x50) = r159 * 6.0f;
                    f32(frame.sp + 0x74) = r179 + r171;
                    f32(frame.sp + 0x78) = r172 + r163 * -3.0f + r169;
                    v188 = 0x10;
                    f32(frame.sp + 0x68) = r163 * 6.0f;
                    j = 0;
                    f32(frame.sp + 0x58) = r182;
                    v191 = i32(frame.sp + 0xC8);
                    f32(frame.sp + 0x40) = r161;
                    f32(frame.sp + 0x44) = r163;
                    f32(frame.sp + 0x60) = r182;
                    f32(frame.sp + 0x64) = r167;
                    call(f_003A5FD0, 0x160DD4, frame.sp + 0x80, 0, 0x40);
                    v200 = v21 + v136 + 0x30;
                    for (;;) {
                        r204 = f32(frame.sp + 0x60);
                        r206 = f32(frame.sp + 0x64);
                        v207 = (-1 < j ? j : j + 3) >> 2;
                        r208 = f32(frame.sp + 0x68);
                        r213 = f32(frame.sp + 0x70);
                        r216 = f32(frame.sp + 0x74);
                        r217 = to_float(v207) * 0.33333334f;
                        r218 = f32(frame.sp + 0x78);
                        r219 = f32(frame.sp + 0x50);
                        r221 = to_float(j - v207 * 4) * 0.33333334f;
                        r222 = f32(frame.sp + 0x54);
                        r223 = f32(frame.sp + 0x58);
                        i32(v200 + 0x10) = -1;
                        i32(v200 + 0x14) = (int32_t)0xFF000000u;
                        i32(v200 + 0xC) = 0;
                        f32(v200) = r213 + r204 * r221 + r219 * r217;
                        f32(v200 + 4) = r216 + r206 * r221 + r222 * r217;
                        f32(v200 + 8) = r218 + r208 * r221 + r223 * r217;
                        if (call(f_00211CB8, 0x160E9C, v200) == 0) {
                            f32(v200 + 0x18) = r221;
                        } else {
                            i32(v191) = 1;
                            v188 = j;
                            f32(v200 + 0x18) = r221;
                        }
                        ++j;
                        f32(v200 + 0x1C) = r217;
                        v191 += 4;
                        v200 += 0x20;
                        if (j >= 0x10) {
                            v245 = v124 * 0x218;
                            v247 = i32(v21 + 0x10D8);
                            v248 = 0xF;
                            v249 = i32(frame.sp + 0xC8);
                            v251 = v245 + v21 + 0x34;
                            v252 = v21 + (v188 * 0x20 + v245) + 0x34;
                            for (;;) {
                                if (i32(v249) != 0) {
                                    v255 = i32(v249 + 4);
                                } else {
                                    f32(v251) = f32(v252);
                                    v255 = i32(v249 + 4);
                                }
                                if (v255 != 0) {
                                    v257 = i32(v249 + 8);
                                } else {
                                    f32(v251 + 0x20) = f32(v252);
                                    v257 = i32(v249 + 8);
                                }
                                if (v257 != 0) {
                                    v259 = i32(v249 + 0xC);
                                } else {
                                    f32(v251 + 0x40) = f32(v252);
                                    v259 = i32(v249 + 0xC);
                                }
                                if (v259 != 0) {
                                    v261 = i32(v249 + 0x10);
                                } else {
                                    f32(v251 + 0x60) = f32(v252);
                                    v261 = i32(v249 + 0x10);
                                }
                                if (v261 != 0) {
                                    v263 = i32(v249 + 0x14);
                                } else {
                                    f32(v251 + 0x80) = f32(v252);
                                    v263 = i32(v249 + 0x14);
                                }
                                if (v263 != 0) {
                                    v265 = i32(v249 + 0x18);
                                } else {
                                    f32(v251 + 0xA0) = f32(v252);
                                    v265 = i32(v249 + 0x18);
                                }
                                if (v265 != 0) {
                                    v267 = i32(v249 + 0x1C);
                                } else {
                                    f32(v251 + 0xC0) = f32(v252);
                                    v267 = i32(v249 + 0x1C);
                                }
                                if (v267 != 0) {
                                    v251 += 0x100;
                                } else {
                                    f32(v251 + 0xE0) = f32(v252);
                                    v251 += 0x100;
                                }
                                v248 -= 8;
                                v249 += 0x20;
                                if (v248 < 0) {
                                    v124 = v126;
                                    v123 = v247;
                                    v126 = v124 + 1;
                                    if (v124 < v123) goto L160C60;
                                    goto L160FB4;
                                }
                            }
                        }
                    }
                }
            }
L160FB4:
            v270 = i32(frame.sp + 0xC4);
            v271 = 0;
            v272 = 1;
            v273 = 0;
            v274 = 1;
            for (;;) {
                v276 = v273 * 4;
                v277 = v271 * 2 + v270;
                v279 = v272 * 4;
                i16(v277) = v276;
                i16(v270 + v274 * 2) = v279;
                i16(v270 + v271 * 2 + 4) = v276 + 1;
                v292 = v271 + 5;
                i16(v270 + v271 * 2 + 6) = v279;
                i16(v270 + v271 * 2 + 8) = v276 + 1;
                v271 += 6;
                i16(v270 + v292 * 2) = v279 + 1;
                v297 = v279 + 1;
                v298 = v276 + 1;
                v299 = v272 + 1;
                v300 = v277 + 0xC;
                v274 = v271 + 1;
                v301 = 2;
                for (;;) {
                    i16(v300) = v298;
                    i16(v270 + v274 * 2) = v297;
                    v307 = v276 + v301;
                    i16(v270 + v274 * 2 + 2) = v307;
                    i16(v270 + v274 * 2 + 4) = v297;
                    i16(v270 + v274 * 2 + 6) = v307;
                    i16(v270 + v274 * 2 + 8) = v279 + v301;
                    i16(v300 + 0xC) = v298 + 1;
                    v324 = v301 + 1;
                    i16(v270 + v271 * 2 + 0xE) = v297 + 1;
                    v327 = v276 + v324;
                    i16(v270 + v271 * 2 + 0x10) = v327;
                    v332 = v271 + 0xB;
                    i16(v270 + v271 * 2 + 0x12) = v297 + 1;
                    i16(v270 + v271 * 2 + 0x14) = v327;
                    v271 += 0xC;
                    v301 += 2;
                    i16(v270 + v332 * 2) = v279 + v324;
                    v300 += 0x18;
                    v274 = v271 + 1;
                    v297 += 2;
                    v298 += 2;
                    if (v301 >= 4) {
                        v272 = v299;
                        v273 = v272 - 1;
                        if (v272 < 4) break;
                        i32(v21 + 0x1168) = call(f_00355290, 0x161158, 0x3F6BC8 /* "p2ptarg.tex" */, 0);
                        v349 = call(f_00151BA0, 0x161168, 0x3F6BD8 /* "safe_bound" */);
                        v352 = i32(frame.sp + 0xC0);
                        i32(v21 + 0x10F4) = v349;
                        v355 = i32(v352);
                        i32(v21 + 0x116C) = call_at(i32(v355 + 0x20), 0x161190, v352, 0x3F6BE8 /* "num_switches" */, i32(v21 + 0x10D8) - 1, v355);
                        i32(v21 + 0x1170) = 0;
                        i32(0x3CD8A0) = v21;
                        call(f_00161EE8, 0x1611A8, v21);
                        call(f_00151700, 0x1611B4, frame.sp + 0x10, 2);
                        return ret(v21);
                    }
                }
            }
        }
    }
}
DECOMP_PORT(001608F8, 0)

static void decomp_001611F8(void) {
    Frame frame(0x20);
    int32_t v21;
    Num r23;
    call(f_00119290, 0x161214, 0x447030);
    Num r12 = f32(0x3F0FF4);
    f32(0x447024) = r12;
    i32(0x447020) = (int32_t)0xFFFF0000u;
    i32(0x44701C) = 0x7F000000;
    i32(0x44702C) = (int32_t)0xFFFF0000u;
    f32(0x447028) = r12;
    call(f_0039C890, 0x161258, Num(6.0f));
    v21 = result();
    r23 = result_f();
    Num r29 = -(r23 * 1.442695f);
    f32(0x447018) = r29;
    return ret_f(r29, v21);
}
DECOMP_PORT(001611F8, kDiffFloatRet)

static void decomp_00161280(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x16129C, 0x38, 0x3F6D78 /* "SaveRingDriver" */);
    call(f_00197890, 0x1612A8, v7);
    i32(v7 + 4) = 0;
    i32(v7) = 0x3F6E28;
    i32(v7 + 8) = 0;
    return ret(v7);
}
DECOMP_PORT(00161280, 0)

static void decomp_001612D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b != i32(self + 0x1290));
}
DECOMP_PORT(001612D0, 0)

static void decomp_001612E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b == i32(self + 0x1290));
}
DECOMP_PORT(001612E0, 0)

static void decomp_001612F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v31;
    int32_t v37;
    int32_t v39;
    int32_t v49;
    int32_t v62;
    int32_t v75;
    int32_t v88;
    int32_t v97;
    int32_t v111;
    int32_t v125;
    call(f_0034F760, 0x161310);
    call(f_0034E4D8, 0x161324, Num(1.1f));
    call(f_0034DFE0, 0x16132C, 8);
    call(f_0034F4A8, 0x161338, Num(f32(0x447018)));
    call(f_0034F8D0, 0x161340, i32(self + 0x1168));
    v31 = i32(self + 0x10D8);
    if (v31 >= 0) {
        v37 = ~v31 & 3;
        v39 = v31 * 0x218 + self + 0x20;
        if (v37 != 0) {
            if (v37 < 3) {
                if (v37 < 2) {
                    v49 = v39 + 0x10;
                    if (call(f_0034F630, 0x161388, v39, Num(3.0f)) != 0) call(f_0034DB70, 0x1613A0, v49, kKeep, self + 0x10FC, 0x36);
                    v39 -= 0x218;
                    --v31;
                }
                v62 = v39 + 0x10;
                if (call(f_0034F630, 0x1613B8, v39, Num(3.0f)) != 0) call(f_0034DB70, 0x1613D0, v62, kKeep, self + 0x10FC, 0x36);
                v39 -= 0x218;
                --v31;
            }
            v75 = v39 + 0x10;
            if (call(f_0034F630, 0x1613E8, v39, Num(3.0f)) != 0) call(f_0034DB70, 0x161400, v75, kKeep, self + 0x10FC, 0x36);
            --v31;
            v39 -= 0x218;
            if (v31 < 0) goto L1614C8;
        }
        for (;;) {
            v88 = v39 + 0x10;
            if (call(f_0034F630, 0x161420, v39, Num(3.0f)) != 0) call(f_0034DB70, 0x161438, v88, kKeep, self + 0x10FC, 0x36);
            v97 = v39 - 0x208;
            if (call(f_0034F630, 0x16144C, v39 - 0x218, Num(3.0f)) != 0) call(f_0034DB70, 0x161464, v97, kKeep, self + 0x10FC, 0x36);
            v111 = v39 - 0x420;
            if (call(f_0034F630, 0x161478, v39 - 0x430, Num(3.0f)) != 0) call(f_0034DB70, 0x161490, v111, kKeep, self + 0x10FC, 0x36);
            v125 = v39 - 0x638;
            if (call(f_0034F630, 0x1614A4, v39 - 0x648, Num(3.0f)) != 0) call(f_0034DB70, 0x1614BC, v125, kKeep, self + 0x10FC, 0x36);
            v31 -= 4;
            v39 -= 0x860;
            if (v31 < 0) break;
        }
    }
L1614C8:
    call(f_0034F888, 0x1614D0);
    call(f_0034E518, 0x1614D8);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(001612F0, 0)

static void decomp_001614F8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x1170) = 0;
    return;
}
DECOMP_PORT(001614F8, 0)

static void decomp_00161500(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v23;
    int32_t v19 = call(f_002112E8, 0x161538, e);
    if (v19 != i32(self + 0x1290)) {
        if (b == 0) {
            int32_t v38 = call(f_002112E8, 0x1615A0, e);
            int32_t v41 = i32(self + 0x1290);
            if (v38 != v41) {
                int32_t car = call(f_00179A08, 0x1615B4, v41);
                int32_t v48 = i32(car + 0x90);
                u64(c) = u64(car + 0x88);
                i32(c + 8) = v48;
                v23 = 1;
                i32(d) = -12225;
                return ret(v23);
            }
        }
        if (b != 1) {
            v23 = 0;
            return ret(v23);
        }
        int32_t v52 = i32(self + 0x10EC);
        u64(c) = u64(self + 0x10E4);
        i32(c + 8) = v52;
        i32(d) = (int32_t)0xFFFF0000u;
    } else {
        v23 = 0;
        if (b != 0) return ret(v23);
        v23 = 0;
        if (modulo(call(f_00337718, 0x161554), 0x1F4) >= 0xFA) return ret(v23);
        int32_t v35 = i32(self + 0x10EC);
        u64(c) = u64(self + 0x10E4);
        i32(c + 8) = v35;
        i32(d) = (int32_t)0xFFFF0000u;
    }
    v23 = 1;
    return ret(v23);
}
DECOMP_PORT(00161500, 0)

static void decomp_00161630(void) {
    const int32_t self = arg(0);
    i32(self + 0x1170) = 1;
    return ret(1);
}
DECOMP_PORT(00161630, 0)

static void decomp_00161640(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A5FD0, 0x161674, b, 0, 0x620);
    i32(b) = c;
    i8(b + 8) = 1;
    int32_t i = 0;
    if (i32(self + 8) > 0) {
        for (;;) {
            int32_t v30 = i * 0xC;
            ++i;
            i32(v30 + b + 0x14) = call(f_00162CD0, 0x161698);
            if (i >= i32(self + 8)) break;
        }
    }
    return ret(1);
}
DECOMP_PORT(00161640, 0)

static void decomp_001616E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v29;
    call(f_003A5FD0, 0x16170C, b, 0, 0x620);
    i8(b + 8) = 1;
    int32_t v20 = i32(self + 0x117C);
    i32(b) = i32(self + 8);
    int32_t v21 = i32(self + 0x1290);
    int32_t v25 = b + v21 * 0xC + 0x14;
    if (v20 == 0) {
        v29 = 0;
        i32(v25) = 0;
    } else {
        v29 = call(f_00162D08, 0x161748, self, v21, Num(f32(self + 0x1180)));
        i32(v25) = v29;
    }
    int32_t v32 = i32(self + 8);
    int32_t i = 0;
    if (v32 > 0) {
        int32_t v34 = i32(self + 0x1290);
        for (;;) {
            if (i != v34) i32(i * 0xC + b + 0x18) = 1;
            ++i;
            v29 = i < v32;
            if (v29 == 0) break;
        }
    }
    return ret(v29);
}
DECOMP_PORT(001616E0, 0)

static void decomp_001617A8(void) {
    const int32_t c = arg(2);
    // reads register 2 on entry: v5
    Num r4 = f32(c + 0x38) * 0.5f;
    f32(c + 0x38) = r4;
    return ret_f(r4);
}
DECOMP_PORT(001617A8, kDiffFloatRet)

static void decomp_001617C8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    Num r85;
    if (i32(c * 0xC + i32(self + 4)) == 0) {
        call(f_0013D460, 0x1619A0);
        u64(frame.sp) = u64(self + 0x10);
        r85 = f32(self + 0x10E0) - f32(frame.sp + 4);
        f32(frame.sp + 0x10) = f32(self + 0x10DC) - f32(frame.sp);
    } else {
        Num r17 = f32(self + 0x10);
        if (c != 0) {
            Num r21 = f32(self + 0x10DC);
            v19 = self + 0x10;
            Num r22 = f32(v19 + 4);
            Num r32 = r17 + (r21 - r17) * 0.33f;
            Num r33 = r22 + (f32(self + 0x10E0) - r22) * 0.33f;
            Num r34 = r32 - r21;
            f32(frame.sp + 0x20) = r32;
            f32(frame.sp + 0x24) = r33;
            f32(frame.sp + 0x30) = r34;
            Num r35 = f32(self + 0x10E0);
            f32(frame.sp + 0x34) = r34;
            Num r36 = r33 - r35;
            f32(frame.sp + 0x30) = r36;
            if ((c & 1) == 0) {
                f32(frame.sp + 0x34) = -r34;
            } else {
                f32(frame.sp + 0x30) = -r36;
            }
            Num r39 = f32(frame.sp + 0x30);
            Num r40 = f32(frame.sp + 0x34);
            Num r45 = r39 * r39 + r40 * r40;
            if (0.01f < r45) {
                Num r49 = rsqrt(1.0f, r45);
                Num r50 = r40 * r49;
                Num r51 = r39 * r49;
                f32(frame.sp + 0x34) = r50;
                r40 = r50;
                f32(frame.sp + 0x30) = r51;
                r39 = r51;
            }
            int32_t v55 = i32(self + 8);
            Num r64 = f32(frame.sp + 0x20);
            Num r65 = r21 + r39 * 35.0f;
            Num r67 = f32(frame.sp + 0x24);
            f32(frame.sp + 0x40) = r65;
            Num r73 = to_float((c + (int32_t)((uint32_t)c >> 0x1F)) >> 1) / (to_float(v55 - 2) * 0.5f);
            Num r74 = f32(self + 0x10E0) + r40 * 35.0f;
            f32(frame.sp + 0x44) = r74;
            f32(frame.sp + 0x50) = r64 + (r65 - r64) * r73;
            f32(frame.sp + 0x54) = r67 + (r74 - r67) * r73;
            u64(frame.sp) = u64(frame.sp + 0x50);
        } else {
            u64(frame.sp) = u64(self + 0x10DC);
            v19 = self + 0x10;
        }
        f32(frame.sp + 0x10) = r17 - f32(frame.sp);
        r85 = f32(v19 + 4) - f32(frame.sp + 4);
    }
    f32(frame.sp + 0x14) = r85;
    Num r95 = f32(frame.sp + 0x10);
    Num r96 = f32(frame.sp + 0x14);
    Num r101 = r95 * r95 + r96 * r96;
    int32_t v103 = b;
    if (0.01f < r101) {
        Num r106 = rsqrt(1.0f, r101);
        f32(frame.sp + 0x14) = r96 * r106;
        f32(frame.sp + 0x10) = r95 * r106;
        v103 = b;
    }
    call(f_001D8F58, 0x161A2C, v103, frame.sp, frame.sp + 0x10);
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT(001617C8, 0)

static void decomp_00161A50(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v24;
    uint64_t v36;
    v11 = call(f_002112E8, 0x161A74, b);
    if (call_at(i32(i32(self) + 0x28), 0x161A88, self) == 0) {
        if (call(f_00162938, 0x161B44, kKeep, v11) == 0) {
            call(f_00331DF0, 0x161B6C, 0x3F6C70 /* "SaveRingMaster::DrawCustomClosure with game not over and car" */);
            call(f_003A7068, 0x161B7C, frame.sp, 0x3F6CD0 /* "Wait for end of event" */);
            goto L161B80;
        }
    } else {
        v24 = i32(self + 0x1290);
        if (i32(v24 * 0xC + i32(self + 4) + 4) != 0) {
            if (v11 != v24) {
                call(f_003A7068, 0x161AE8, frame.sp, 0x3F6C18 /* "Couldn't stop the car" */);
                goto L161B80;
            }
            v36 = call_wide(f_003A3CC8, 0x161AC4, Num(f32(self + 0x1180)));
            call(f_003A7068, 0x161AD4, frame.sp, 0x3F6BF8 /* "Completed in %1.1f seconds" */, v36);
            goto L161B80;
        }
        if (v11 != v24) {
            call(f_003A7068, 0x161B30, frame.sp, 0x3F6C58 /* "You stopped the car!" */);
            goto L161B80;
        }
        if (call(f_00162938, 0x161B04, kKeep, v11) == 0) {
            call(f_003A7068, 0x161B1C, frame.sp, 0x3F6C48 /* "Out of Time" */);
            goto L161B80;
        }
    }
    call(f_003A7068, 0x161B5C, frame.sp, 0x3F6C30 /* "Your car is wrecked" */);
L161B80:
    call(f_0011E960, 0x161B88, frame.sp);
    return ret(1);
}
DECOMP_PORT(00161A50, 0)

static void decomp_00161BA8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_002112E8, 0x161BCC, b);
    if (call(f_00162938, 0x161BDC, kKeep, v11) != 0) {
        int32_t v35 = i32(self);
        return ret(call_at(i32(v35 + 0x48), 0x161C20, self, b));
    }
    call(f_00162A50, 0x161BF0, self, b);
    return tail(frame, f_0013F8B8, b, v11);
}
DECOMP_PORT(00161BA8, 0)

static void decomp_00161C38(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v8 = call(f_002112E8, 0x161C50, b);
    return ret(call(f_00162938, 0x161C5C, kKeep, v8) != 0 ? 0 : 0x4B0);
}
DECOMP_PORT(00161C38, 0)

static void decomp_00161C78(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x117C));
}
DECOMP_PORT(00161C78, 0)

static void decomp_00161C80(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x117C) ^ 1);
}
DECOMP_PORT(00161C80, 0)

static void decomp_00161C90(void) {
    const int32_t self = arg(0);
    Num r2 = f32(kRaceClock);
    i32(self + 0x1188) = 1;
    f32(self + 0x1174) = r2;
    i32(self + 0x1178) = 0;
    return ret_f(r2, 1);
}
DECOMP_PORT(00161C90, kDiffFloatRet)

static void decomp_00161CB0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    Num r70;
    int32_t v12;
    Num r16;
    int32_t i;
    int32_t v35;
    int32_t v36;
    int32_t v38;
    int32_t v39;
    int32_t v44;
    int32_t v48;
    Num r63;
    v12 = 0x3D0000;
    if (i32(self + 0x1188) != 0) {
        r16 = f32(v12 - 0x2534) - f32(self + 0x1174);
        f32(self + 0x1178) = r16;
        if (i32(self + 0x117C) == 0) {
            if (60.0f <= r16 || call(f_00162938, 0x161D18, kKeep, i32(self + 0x1290)) != 0) {
                i32(self + 0x117C) = 1;
                if (i32(self + 0x1170) == 0) f32(self + 0x1180) = -1.0f;
            }
            v12 = i32(self + 0x117C);
            if (v12 != 0) {
                i = 0;
                v12 = call(f_00162D08, 0x161D58, self, i32(self + 0x1290), Num(f32(self + 0x1180)));
                v35 = i32(self + 8);
                v36 = 0 < v12;
                if (v35 <= 0) goto L161DBC;
                v38 = i32(self + 0x1290);
                for (;;) {
                    if (i != v38) {
                        v39 = 2;
                        if (v36 == 0) v39 = 1;
                    } else {
                        v39 = 2;
                        if (v36 == 1) v39 = 1;
                    }
                    call(f_002018E0, 0x161D9C, i, v39);
                    ++i;
                    v35 = i32(self + 8);
                    v12 = i < v35;
                    if (v12 == 0) {
                        v44 = 0;
                        goto L161DC0;
                    }
                    v38 = i32(self + 0x1290);
                }
            }
        }
        v35 = i32(self + 8);
L161DBC:
        v44 = 0;
L161DC0:
        if (v35 > 0) {
            v48 = 0;
            for (;;) {
                if (i32(v48 + i32(self + 4)) != 0) {
                    ++v44;
                } else {
                    if (call(f_00162D88, 0x161DF8, self, v44) == 0) {
                        v35 = i32(self + 8);
                    } else {
                        if (i32(self + 0x1184) < i32(self + 0x116C)) {
                            call(f_001629A0, 0x161EA8, self, modulo(i32(self + 0x10F8) + 1, i32(self + 0x10D8)));
                            v35 = i32(self + 8);
                            i32(self + 0x1184) = i32(self + 0x1184) + 1;
                        } else {
                            i32(self + 0x117C) = 1;
                            i32(v48 + i32(self + 4) + 4) = 1;
                            if (i32(self + 0x1170) != 0) {
                                v35 = i32(self + 8);
                            } else {
                                r63 = f32(self + 0x1180);
                                if (!(abs(r63) <= 1.1920929e-07f)) {
                                    if (!(abs(-1.0f - r63) <= 1.1920929e-07f)) {
                                        v35 = i32(self + 8);
                                        goto L161EB8;
                                    }
                                    r70 = f32(self + 0x1178);
                                } else {
                                    r70 = f32(self + 0x1178);
                                }
                                v35 = i32(self + 8);
                                f32(self + 0x1180) = r70;
                            }
                        }
                    }
L161EB8:
                    ++v44;
                }
                v12 = v44 < v35;
                v48 += 0xC;
                if (v12 == 0) break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(00161CB0, 0)

static void decomp_00161EE8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i = 0;
    if (i32(self + 8) > 0) {
        int32_t v10 = 0;
        for (;;) {
            ++i;
            call(f_00162E00, 0x161F24, i32(self + 4) + v10, i32(self + 0x1170));
            v10 += 0xC;
            if (i >= i32(self + 8)) break;
        }
    }
    f32(self + 0x1174) = 0.0f;
    f32(self + 0x1178) = 0.0f;
    i32(self + 0x117C) = 0;
    if (i32(self + 0x1170) == 0) f32(self + 0x1180) = 0.0f;
    i32(self + 0x1184) = 0;
    i32(self + 0x1188) = 0;
    f32(self + 0x128C) = 0.0f;
    return tail(frame, f_001629A0, self, 0);
}
DECOMP_PORT(00161EE8, 0)

static void decomp_00161F80(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    i32(self) = 0x3F6D88;
    int32_t v16 = i32(self + 0x10F4);
    i32(0x3CD8A0) = 0;
    call(f_0012DC30, 0x161FC4, v16);
    i32(self + 0x10F4) = 0;
    call(f_00351320, 0x161FD0, i32(self + 0x1168));
    i32(self + 0x1168) = -2;
    if (i32(self + 0x10D8) > 0) {
        for (;;) {
            int32_t v30 = i * 0x218;
            ++i;
            int32_t v31 = v30 + self + 0x2C;
            call(f_0012DC30, 0x162000, i32(v31));
            int32_t v37 = i < i32(self + 0x10D8);
            i32(v31) = 0;
            if (v37 == 0) break;
        }
    }
    int32_t v38 = i32(self + 4);
    if (v38 == 0) {
        i32(self + 4) = 0;
    } else {
        call(f_0012DC38, 0x162024, v38);
        i32(self + 4) = 0;
    }
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(00161F80, 0)

static void decomp_00162050(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(0x3CD8A0);
    i32(self + 0x34) = i32(self + 0x34) - 1;
    int32_t v11 = call(f_00162A28, 0x16207C, v7, i32(self + 0x18));
    int32_t v15 = i32(self + 0x34);
    if (v11 != 0) v15 += 0xEF;
    if (v15 <= 0) {
        v15 = 0x3B;
        if (i32(self + 0x20) != 4) {
            i32(self + 0x20) = 4;
            i32(self + 0x2C) = v15;
        }
    }
    return ret(v15);
}
DECOMP_PORT(00162050, 0)

static void decomp_001620B8(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    Num r264;
    Num r266;
    Num r19;
    int32_t v20;
    int32_t v272;
    int32_t v24;
    int32_t v25;
    int32_t car;
    Num r293;
    int32_t v42;
    Num r302;
    Num r49;
    Num r50;
    Num r51;
    Num r52;
    Num r54;
    Num r56;
    Num r62;
    Num r63;
    int32_t v66;
    Num r67;
    Num r68;
    Num r71;
    Num r77;
    Num r93;
    Num r94;
    Num r97;
    int32_t v105;
    Num r119;
    Num r120;
    int32_t v125;
    int32_t car2;
    Num r147;
    Num r151;
    Num r152;
    Num r155;
    int32_t v160;
    int32_t v162;
    Num r176;
    int32_t v177;
    Num r180;
    int32_t v182;
    Num r186;
    int32_t v187;
    Num r194;
    Num r195;
    Num r197;
    Num r199;
    Num r205;
    Num r211;
    Num r212;
    Num r214;
    Num r215;
    Num r216;
    Num r223;
    Num r227;
    int32_t v228;
    Num r229;
    Num r230;
    Num r231;
    Num r232;
    Num r233;
    int32_t v237;
    int32_t v246;
    Num r251;
    Num r253;
    call(f_00144BC0, 0x1620F4, self + 4);
    r19 = 0.0f;
    v20 = i32(self + 0x1C);
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    if (call(f_001DA528, 0x162108, v20) != 0) {
        v24 = i32(self + 0x18);
        v25 = i32(self + 0x20);
        f32(frame.sp + 0x10) = f32(v24 + 0x88);
        f32(frame.sp + 0x14) = f32(v24 + 0x90);
        if ((uint32_t)v25 >= (uint32_t)6) {
            call(f_00331DF0, 0x16247C, 0x3F6D20 /* "SaveRingDriver: invalid state %d" */, v25, v24 + 0x64);
        } else {
            if (v25 != 1) {
                if (v25 == 2) {
                    v105 = i32(self + 0x24);
                    r19 = 35.0f;
                    u64(frame.sp + 0x20) = u64(v105 * 8 + i32(i32(0x3CD8A0) + 0x10F0));
                    u64(frame.sp) = u64(frame.sp + 0x20);
                    r119 = f32(frame.sp + 0x10) - f32(frame.sp);
                    r120 = f32(frame.sp + 0x14) - f32(frame.sp + 4);
                    f32(frame.sp + 0x20) = r119;
                    f32(frame.sp + 0x24) = r120;
                    if (r119 * r119 + r120 * r120 < 49.0f) {
                        v125 = v105 + i32(self + 0x30);
                        i32(self + 0x24) = v125;
                        if (v125 >= 0) {
                            if (v125 >= 0xC) i32(self + 0x24) = 0;
                        } else {
                            i32(self + 0x24) = 0xB;
                        }
                        u64(frame.sp + 0x20) = u64(i32(self + 0x24) * 8 + i32(i32(0x3CD8A0) + 0x10F0));
                        u64(frame.sp) = u64(frame.sp + 0x20);
                    }
                    if (call(f_00162F48, 0x1622C4) == 0) {
                        v66 = i32(self + 0x2C);
                        goto L162480;
                    }
                } else {
                    if (v25 == 3) {
                        u64(frame.sp + 0x20) = u64(i32(0x3CD8A0) + 0x10DC);
                        u64(frame.sp) = u64(frame.sp + 0x20);
                        r93 = f32(frame.sp + 0x10) - f32(frame.sp);
                        r94 = f32(frame.sp + 0x14) - f32(frame.sp + 4);
                        f32(frame.sp + 0x30) = r93;
                        r97 = sqrt(r93 * r93 + r94 * r94);
                        f32(frame.sp + 0x34) = r94;
                        if (!(r97 < 3.0f)) {
                            r19 = r97 * 0.5f + 10.0f;
                            goto L16247C;
                        }
                        r19 = 0.0f;
                        v66 = i32(self + 0x2C);
                        goto L162480;
                    }
                    if (v25 == 4) {
                        r71 = f32(v24 + 0x7C);
                        r77 = f32(v24 + 0x88);
                        r19 = -20.0f;
                        f32(frame.sp + 0x24) = f32(v24 + 0x90) + f32(v24 + 0x84) * -5.0f;
                        f32(frame.sp + 0x20) = r77 + r71 * -5.0f;
                        u64(frame.sp) = u64(frame.sp + 0x20);
                        v66 = i32(self + 0x2C);
                        goto L162480;
                    }
                    if (v25 == 5) {
                        car = call(f_00179A08, 0x1623A8, i32(self + 0x28));
                        v42 = i32(0x3CD8A0);
                        f32(frame.sp + 0x20) = f32(car + 0x88);
                        f32(frame.sp + 0x24) = f32(car + 0x90);
                        u64(frame.sp + 0x40) = u64(v42 + 0x10DC);
                        r49 = f32(frame.sp + 0x20);
                        r50 = f32(frame.sp + 0x24);
                        r51 = f32(frame.sp + 0x10);
                        r52 = f32(frame.sp + 0x14);
                        r54 = r51 - r49;
                        r56 = r52 - r50;
                        f32(frame.sp + 0x50) = r54;
                        f32(frame.sp + 0x54) = r56;
                        r62 = (r49 + f32(frame.sp + 0x40)) * 0.5f;
                        r63 = (r50 + f32(frame.sp + 0x44)) * 0.5f;
                        f32(frame.sp) = r62;
                        f32(frame.sp + 4) = r63;
                        if (r54 * r54 + r56 * r56 < 200.0f) {
                            r19 = 25.0f;
                            u64(frame.sp) = u64(frame.sp + 0x20);
                            v66 = i32(self + 0x2C);
                            goto L162480;
                        }
                        r67 = r51 - r62;
                        r68 = r52 - r63;
                        r19 = sqrt(r67 * r67 + r68 * r68);
                        f32(frame.sp + 0x50) = r67;
                        f32(frame.sp + 0x54) = r68;
                        goto L16247C;
                    }
                }
                call(f_00162FF8, 0x1622D4, self);
                v66 = i32(self + 0x2C);
                goto L162480;
            }
            car2 = call(f_00179A08, 0x1622E4, i32(self + 0x28));
            r147 = f32(car2 + 0x88);
            f32(frame.sp) = r147;
            r151 = f32(frame.sp + 0x10) - r147;
            r152 = f32(car2 + 0x90);
            r155 = f32(frame.sp + 0x14) - r152;
            v160 = i32(self + 0x28);
            v162 = i32(0x3CD8A0);
            f32(frame.sp + 4) = r152;
            f32(frame.sp + 0x20) = r151;
            f32(frame.sp + 0x24) = r155;
            r19 = (sqrt(r151 * r151 + r155 * r155) + 16.0f) * 0.5f;
            if (call(f_00162968, 0x162340, v162, v160) == 0) {
                v66 = i32(self + 0x2C);
                goto L162480;
            }
            i32(self + 0x20) = 0;
        }
L16247C:
        v66 = i32(self + 0x2C);
L162480:
        i32(self + 0x2C) = v66 - 1;
        if (v66 - 1 <= 0) {
            if (i32(self + 0x20) != 4) {
                i32(self + 0x20) = 0;
            } else {
                i32(self + 0x34) = 0x77;
                i32(self + 0x20) = 0;
            }
        }
    }
    r176 = r19;
    v177 = call(f_00179888, 0x1624B0);
    r180 = f32(frame.sp);
    if (v177 == 0) {
        r186 = f32(frame.sp + 4);
        v187 = i32(self + 4);
        i32(frame.sp + 0x64) = 0;
        f32(frame.sp + 0x60) = r180;
        f32(frame.sp + 0x68) = r186;
        r194 = f32(frame.sp + 0x64);
        r195 = r180 - f32(v187 + 0x88);
        f32(frame.sp + 0x70) = r195;
        r197 = -f32(v187 + 0x8C);
        f32(frame.sp + 0x74) = r197;
        r199 = r186 - f32(v187 + 0x90);
        f32(frame.sp + 0x78) = r199;
        r205 = r195 * f32(v187 + 0x64) + r197 * f32(v187 + 0x68) + r199 * f32(v187 + 0x6C);
        r211 = r195 * f32(v187 + 0x7C) + r197 * f32(v187 + 0x80) + r199 * f32(v187 + 0x84);
        r212 = f32(v187 + 0x70);
        r214 = r205 * r205 + r211 * r211;
        r215 = f32(v187 + 0x74);
        r216 = f32(v187 + 0x78);
        f32(frame.sp + 0x70) = r205;
        f32(frame.sp + 0x74) = r195 * r212 + r197 * r215 + r199 * r216;
        f32(frame.sp + 0x78) = r211;
        f32(frame.sp + 0x80) = r205;
        f32(frame.sp + 0x84) = r211;
        if (0.001f < r214) {
            r214 = sqrt(r214);
            r223 = 1.0f / r214;
            f32(frame.sp + 0x84) = r211 * r223;
            f32(frame.sp + 0x80) = r205 * r223;
        }
        r227 = f32(v187 + 0x1B64);
        v228 = 1;
        if (!(r176 < r194)) v228 = 0;
        r229 = abs(r176);
        r230 = r194;
        r231 = r230;
        r232 = r231;
        r233 = r229;
        if (v228 == 0) {
            v237 = 1.0f < f32(frame.sp + 0x78);
        } else {
            v237 = f32(frame.sp + 0x78) < -1.0f;
        }
        if (!v237) {
            r264 = max(-1.0f, min(f32(frame.sp + 0x70), 1.0f));
            if (!(r227 < 13.333333f)) r232 = 0.7f;
            v246 = i32(self + 4);
        } else {
            i32(frame.sp + 0x90) = 0;
            f32(frame.sp + 0x94) = 1.0f;
            v246 = i32(self + 4);
            r251 = f32(v246 + 0x484);
            r253 = 1.0f * f32(frame.sp + 0x80) + -f32(frame.sp + 0x90) * f32(frame.sp + 0x84);
            if (v228 == 0) {
                r264 = r253 / r251;
            } else {
                r264 = max(-1.0f, min((r253 + f32(v246 + 0x114) * 0.9f) / r251, 1.0f));
            }
            r266 = r214;
            if (i32(self + 8) != 0) {
                v272 = call(f_0013E7B8, 0x1626A8, r266, Num(r227 - r233), r227, Num(9.81f));
                v246 = i32(self + 4);
                if (v272 != 0) r229 = 4.4444447f;
            }
        }
        r293 = f32(v246 + 0x1B80);
        r302 = r293 + (max(-1.0f, min(r264, 1.0f)) - r293) * 0.5f;
        if (!(r229 == 0.0f)) {
            if (!(r229 < r227)) {
                r230 = max(max(0.0f, min((r229 - r227) / 2.2222223f, 1.0f)), r194);
            } else {
                r232 = max(max(0.0f, min((r227 - r229 - 2.2222223f) / 4.444444f, 1.0f)), r232);
            }
        } else {
            r232 = 1.0f;
        }
        if (0.01f < r232) r230 = 0.0f;
        if (v228 == 0) {
            call(f_0018AA78, 0x16283C, i32(self + 4), r302);
            call(f_0018AA70, 0x162854, i32(self + 4), Num(max(0.0f, min(r230, 1.0f))));
            call(f_0018AA68, 0x162868, i32(self + 4), Num(max(0.0f, min(r232, 1.0f))));
            call(f_0018AA58, 0x162874, i32(self + 4), r231);
            call(f_0018AA30, 0x16287C, i32(self + 4));
        } else {
            call(f_0018AA50, 0x1627F0, i32(self + 4), -1);
            call(f_0018AA70, 0x1627FC, i32(self + 4), r230);
            call(f_0018AA68, 0x162808, i32(self + 4), r232);
            call(f_0018AA78, 0x162814, i32(self + 4), r302);
            call(f_0018AA60, 0x162824, i32(self + 4), Num(1.0f));
        }
        v182 = call(f_0018AA28, 0x162888);
    } else {
        v182 = call(f_00144B60, 0x1624C0, self + 4);
    }
    return ret(v182);
}
DECOMP_PORT(001620B8, 0)

static void decomp_001628B8(void) {
    const int32_t self = arg(0);
    i32(self + 0x30) = 1;
    i32(self + 0x34) = 0x77;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x2C) = 0;
    return ret(1);
}
DECOMP_PORT(001628B8, 0)

static void decomp_001628D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001628D8, 0)

static void decomp_001628E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x1628F8, self));
}
DECOMP_PORT(001628E0, 0)

static void decomp_00162908(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162908, 0)

static void decomp_00162910(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b + 0x1BE4) = 1;
    i32(self + 0x1C) = i32(b + 0x1DC);
    i32(self + 4) = b;
    i32(self + 0x18) = b;
    return ret(1);
}
DECOMP_PORT(00162910, 0)

static void decomp_00162930(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00162930, 0)

static void decomp_00162938(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t car = call(f_00179A08, 0x162948, b);
    int32_t v8 = i32(car + 0x260);
    return ret(call_at(i32(i32(v8) + 0x3C), 0x16295C, v8));
}
DECOMP_PORT(00162938, 0)

static void decomp_00162968(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t car = call(f_00179A08, 0x162980, b);
    return ret(call(f_00151930, 0x16298C, car, i32(self + 0x10F4)) ^ 1);
}
DECOMP_PORT(00162968, 0)

static void decomp_001629A0(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = b * 0x218;
    int32_t v15 = v5 + self;
    u64(self + 0x10DC) = u64(v15 + 0x18);
    uint64_t v19 = u64(v15 + 0x20);
    int32_t v20 = i32(v15 + 0x28);
    u64(self + 0x10E4) = v19;
    i32(self + 0x10EC) = v20;
    i32(self + 0x10F8) = b;
    i32(self + 0x10F0) = i32(self + v5 + 0x2C);
    call(f_003A7068, 0x162A0C, frame.sp, 0x3F6D10 /* "Get to Ring %d" */, b + 1, b, v19, v20);
    return ret(call(f_001631C0, 0x162A18, self, frame.sp));
}
DECOMP_PORT(001629A0, 0)

static void decomp_00162A28(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00151930, 0x162A40, b, i32(self + 0x10F0)));
}
DECOMP_PORT(00162A28, 0)

static void decomp_00162A50(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v88;
    Num r107;
    int32_t v60;
    int32_t v14 = call(f_002112E8, 0x162A80, b);
    int32_t v18 = i32(self + 0x117C);
    if (v18 == 0) {
        Num r25 = 60.0f - f32(self + 0x1178);
        uint64_t v27 = call_wide(f_003A3CC8, 0x162AB0, r25);
        call(f_003A7068, 0x162AC0, frame.sp, 0x3F6CE8 /* "TIME %2.1f" */, v27);
        int32_t v39 = 1;
        if (!(r25 <= 10.0f)) v39 = 0;
        call(f_0011DF78, 0x162AFC, frame.sp, v39, 0, 1, Num(1.0f));
        if (i32(self + 0xC) != 1) {
            v88 = i32(self + 0x116C);
        } else {
            Num r56 = f32(self + 0x1178);
            if (v14 != i32(self + 0x1290)) {
                v60 = 0;
            } else {
                v60 = 0;
                if (!(r56 == -1.0f)) v60 = to_int(max(0.0f, min((r56 - 30.0f) / 30.0f, 1.0f)) * -90.0f + 100.0f);
            }
            call(f_003A7068, 0x162B94, frame.sp + 0x40, 0x3F6CF8 /* "SCORE %d" */, v60);
            call(f_0011DF78, 0x162BB0, frame.sp + 0x40, 0, 0, 1, Num(1.0f));
            v88 = i32(self + 0x116C);
        }
        call(f_0011DF78, 0x162BDC, 0x3F6D08 /* "POINT" */, i32(self + 0x1184), v88 + 1, 4, Num(1.0f));
        int32_t car = call(f_00179A08, 0x162BE4, v14);
        int32_t v104 = i32(self + 0x1290);
        f32(frame.sp + 0x50) = f32(car + 0x88);
        f32(frame.sp + 0x54) = f32(car + 0x90);
        if (v14 != v104) {
            int32_t car2 = call(f_00179A08, 0x162C1C, v104);
            f32(frame.sp + 0x40) = f32(car2 + 0x88);
            f32(frame.sp + 0x44) = f32(car2 + 0x90);
            r107 = f32(frame.sp + 0x40);
        } else {
            u64(frame.sp + 0x40) = u64(self + 0x10DC);
            r107 = f32(frame.sp + 0x40);
        }
        Num r120 = f32(frame.sp + 0x50) - r107;
        Num r123 = f32(frame.sp + 0x54) - f32(frame.sp + 0x44);
        f32(frame.sp + 0x60) = r120;
        f32(frame.sp + 0x64) = r123;
        int32_t v136 = call(f_001606A0, 0x162C98, (int32_t)0xFF3F3FDFu, (int32_t)0xFFDF3F3Fu, Num(max(0.0f, min((sqrt(r120 * r120 + r123 * r123) - 50.0f) / -47.0f, 1.0f))));
        v18 = call(f_0011C4A0, 0x162CA8, frame.sp + 0x40, b, v136);
    }
    return ret(v18);
}
DECOMP_PORT(00162A50, kDiffNoResult)

static void decomp_00162CD0(void) {
    Frame frame(0x10);
    return ret(to_int(call_f(f_0012F2A8, 0x162CF4, 4, 3, Num(10.0f), Num(100.0f))));
}
DECOMP_PORT(00162CD0, 0)

static void decomp_00162D08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    if (b == i32(self + 0x1290) && !(x0 == -1.0f)) return ret(to_int(max(0.0f, min((x0 - 30.0f) / 30.0f, 1.0f)) * -90.0f + 100.0f));
    return ret(0);
}
DECOMP_PORT(00162D08, 0)

static void decomp_00162D88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t car = call(f_00179A08, 0x162DA0, b);
    Num r12 = f32(self + 0x10DC);
    Num r13 = f32(car + 0x88);
    int32_t v14 = 0;
    Num r15 = f32(self + 0x10E0);
    f32(frame.sp) = r13;
    Num r16 = r13 - r12;
    Num r19 = f32(car + 0x90);
    f32(frame.sp + 0x10) = r16;
    Num r20 = r19 - r15;
    f32(frame.sp + 4) = r19;
    f32(frame.sp + 0x14) = r20;
    if (r16 * r16 + r20 * r20 <= 16.0f) v14 = 1;
    return ret(v14);
}
DECOMP_PORT(00162D88, 0)

static void decomp_00162E00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    if (b == 0) i32(self + 4) = 0;
    return;
}
DECOMP_PORT(00162E00, kDiffNoResult)

static void decomp_00162E10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x162E34, i32(self), Num(0.0f));
    call(f_0018AA68, 0x162E44, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(00162E10, 0)

static void decomp_00162E60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x162EAC);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(00162E60, 0)

static void decomp_00162ED0(void) {
    return ret(0);
}
DECOMP_PORT(00162ED0, 0)

static void decomp_00162ED8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162ED8, 0)

static void decomp_00162EE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162EE0, 0)

static void decomp_00162EE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162EE8, 0)

static void decomp_00162EF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162EF0, 0)

static void decomp_00162EF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162EF8, 0)

static void decomp_00162F00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00162F00, 0)

static void decomp_00162F08(void) {
    return ret(0);
}
DECOMP_PORT(00162F08, 0)

static void decomp_00162F10(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(00162F10, 0)

static void decomp_00162F20(void) {
    return ret(0);
}
DECOMP_PORT(00162F20, 0)

static void decomp_00162F28(void) {
    return ret(0);
}
DECOMP_PORT(00162F28, 0)

static void decomp_00162F30(void) {
    return ret(0);
}
DECOMP_PORT(00162F30, 0)

static void decomp_00162F38(void) {
    return tail(f_00331DF0, 0x3F6B00 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(00162F38, 0)

static void decomp_00162F48(void) {
    Frame frame(0x50);
    int32_t v8 = call(f_00163200, 0x162F6C, i32(0x3CD8A0));
    Num r17 = call_f(f_00163288, 0x162F80, i32(0x3CD8A0), 1, frame.sp);
    Num r24 = call_f(f_00163288, 0x162F94, i32(0x3CD8A0), 0, frame.sp);
    int32_t v29 = 1;
    if (!(36.0f < r17) && v8 == 0 && !(r24 + 10.0f < r17)) v29 = 0;
    return ret(v29);
}
DECOMP_PORT(00162F48, 0)

static void decomp_00162FF8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v64;
    Num r35;
    int32_t v40;
    int32_t v73;
    int32_t v43;
    int32_t v14;
    int32_t v78;
    int32_t v19;
    Num r28;
    v14 = call(f_0012F470, 0x16302C, 4, 0, 0x64);
    v19 = call(f_00163200, 0x163038, i32(0x3CD8A0));
    r28 = call_f(f_00163288, 0x16304C, i32(0x3CD8A0), 1, frame.sp);
    r35 = call_f(f_00163288, 0x163060, i32(0x3CD8A0), 0, frame.sp + 4);
    v40 = i32(frame.sp);
    if (36.0f < r28) {
        v43 = 3;
        if (v40 == i32(self + 0x1C)) goto L1630D0;
    }
    if (v19 == 0 && !(r35 + 10.0f < r28)) {
        v43 = 1;
        if (v14 >= 0x32) v43 = 5;
    } else {
        v43 = 3;
        if (v14 >= 0x19) v43 = 1;
    }
L1630D0:
    i32(self + 0x20) = v43;
    v64 = i32(self + 0x20);
    f32(self + 0x2C) = bits(to_int((to_float(v14) * 0.02f + 1.5f) * 59.94f));
    if (v64 == 2) {
        v78 = (v14 & 1) != 0 ? -1 : 1;
        i32(self + 0x30) = v78;
        i32(self + 0x24) = modulo(v14, 0xC);
    } else {
        if (v64 >= 3) {
            if (v64 == 3) {
                v78 = 0x12B;
                i32(self + 0x2C) = 0x12B;
                return ret(v78);
            }
            if (v64 == 5) goto L163164;
            v73 = i32(self + 0x20);
        } else {
            if (v64 == 1) goto L163164;
            v73 = i32(self + 0x20);
        }
        v78 = call(f_00331DF0, 0x1631A0, 0x3F6D48 /* "Motivated to invalid state %d" */, v73);
        return ret(v78);
L163164:
        v78 = i32(frame.sp + 4);
        i32(self + 0x28) = v78;
    }
    return ret(v78);
}
DECOMP_PORT(00162FF8, kDiffNoResult)

static void decomp_001631C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_003A778C, 0x1631D8, self + 0x118C, b);
    f32(self + 0x128C) = f32(self + 0x1178) + 5.0f;
    return ret(v8);
}
DECOMP_PORT(001631C0, 0)

static void decomp_00163200(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v8 = i32(self + 8);
    int32_t v9 = 0;
    if (v8 > 0) {
        int32_t v10 = 0;
        for (;;) {
            if (i32(v10 + i32(self + 4)) != 0) {
                ++v9;
            } else {
                int32_t car = call(f_00179A08, 0x163244, v9);
                v24 = 1;
                if (call(f_00151930, 0x163250, car, i32(self + 0x10F0)) != 0) return ret(v24);
                v8 = i32(self + 8);
                ++v9;
            }
            v10 += 0xC;
            if (v9 >= v8) break;
        }
    }
    v24 = 0;
    return ret(v24);
}
DECOMP_PORT(00163200, 0)

static void decomp_00163288(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2;
    Num r34;
    Num r35;
    Num r36;
    Num r37;
    Num r38;
    Num r39;
    Num r41;
    Num r20;
    int32_t v21;
    int32_t v22;
    int32_t v25;
    int32_t v28;
    int32_t v29;
    int32_t car;
    v2 = -1;
    i32(c) = -1;
    r20 = 1000000.0f;
    v21 = i32(self + 8);
    v22 = 0;
    if (v21 > 0) {
        v25 = 0;
        for (;;) {
            v28 = i32(v25 + i32(self + 4));
            if (v28 != 0) {
                if (b != 0) {
                    v29 = i32(c);
                    goto L163318;
                }
                if (v28 != 0) {
                    ++v22;
                    goto L163374;
                }
            }
            if (b != 0) {
                ++v22;
                goto L163374;
            }
            v29 = i32(c);
L163318:
            if (v29 == -1) i32(c) = v22;
            car = call(f_00179A08, 0x163328, v22);
            r34 = f32(car + 0x88);
            r35 = f32(self + 0x10DC);
            f32(frame.sp) = r34;
            r36 = r34 - r35;
            r37 = f32(car + 0x90);
            f32(frame.sp + 4) = r37;
            r38 = f32(self + 0x10E0);
            f32(frame.sp + 0x10) = r36;
            r39 = r37 - r38;
            r41 = r36 * r36 + r39 * r39;
            f32(frame.sp + 0x14) = r39;
            if (r41 < r20) {
                i32(c) = v22;
                r20 = r41;
            }
            v21 = i32(self + 8);
            ++v22;
L163374:
            v2 = v22 < v21;
            v25 += 0xC;
            if (v2 == 0) break;
        }
    }
    return ret_f(r20, v2);
}
DECOMP_PORT(00163288, kDiffFloatRet | kDiffNoResult)
