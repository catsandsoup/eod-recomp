// Spotter calls and setting things down on the ground.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_001120D8(void), f_00119290(void), f_0012A2D8(void), f_0012F3C8(void), f_0012F470(void), f_00138178(void), f_001385B0(void);
void f_00138728(void), f_00138938(void), f_00138C60(void), f_0013A950(void), f_0013ABF0(void), f_0013B7C0(void), f_0013D460(void);
void f_0013EA08(void), f_00174228(void), f_00174238(void), f_00176768(void), f_00176798(void), f_001767A8(void), f_00177368(void);
void f_001773B0(void), f_00178DB0(void), f_00179888(void), f_001BBED0(void), f_001BBEE8(void), f_001BC310(void), f_001BC348(void);
void f_001D6D08(void), f_001D6D58(void), f_001D86A8(void), f_001D8DE8(void), f_001D8F58(void), f_00212500(void), f_00212600(void);
void f_00212778(void), f_00213238(void), f_002277D8(void), f_00331E48(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001D6008(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    i8(frame.sp) = 1;
    int32_t v8 = i32(self + 8);
    u64(frame.sp + 4) = u64(self);
    i32(frame.sp + 0xC) = v8;
    int32_t v11 = i32(b + 8);
    u64(frame.sp + 0x10) = u64(b);
    i32(frame.sp + 0x18) = v11;
    f32(frame.sp + 0x1C) = x0;
    i32(frame.sp + 0x24) = c;
    i32(frame.sp + 0x20) = c;
    return ret(call(f_00177368, 0x1D6068, 4, frame.sp, 0x28));
}
DECOMP_PORT(001D6008, 0)

static void decomp_001D6078(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    i8(frame.sp) = 1;
    int32_t v8 = i32(self + 8);
    u64(frame.sp + 4) = u64(self);
    i32(frame.sp + 0xC) = v8;
    int32_t v11 = i32(b + 8);
    u64(frame.sp + 0x10) = u64(b);
    i32(frame.sp + 0x18) = v11;
    i32(frame.sp + 0x20) = c;
    f32(frame.sp + 0x1C) = x0;
    i32(frame.sp + 0x24) = d;
    return ret(call(f_00177368, 0x1D60D8, 4, frame.sp, 0x28));
}
DECOMP_PORT(001D6078, 0)

static void decomp_001D60E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    i8(frame.sp) = 4;
    int32_t v8 = i32(self + 8);
    u64(frame.sp + 4) = u64(self);
    i32(frame.sp + 0xC) = v8;
    i32(frame.sp + 0x14) = b;
    f32(frame.sp + 0x10) = x0;
    return ret(call(f_00177368, 0x1D612C, 4, frame.sp, 0x18));
}
DECOMP_PORT(001D60E8, 0)

static void decomp_001D6138(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    i8(frame.sp) = 2;
    int32_t v8 = i32(self + 8);
    u64(frame.sp + 4) = u64(self);
    i32(frame.sp + 0xC) = v8;
    i32(frame.sp + 0x14) = b;
    f32(frame.sp + 0x10) = x0;
    return ret(call(f_00177368, 0x1D617C, 4, frame.sp, 0x18));
}
DECOMP_PORT(001D6138, 0)

static void decomp_001D6188(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001D6188, kDiffNoResult)

static void decomp_001D6198(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001D6198, kDiffNoResult)

static void decomp_001D61A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001D61A8, 0)

static void decomp_001D61B0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001D61B0, 0)

static void decomp_001D61C0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001D61C0, 0)

static void decomp_001D61D0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001D61D0, kDiffNoResult)

static void decomp_001D61E0(void) {
    Frame frame(0x1A0);
    int32_t v15;
    int32_t v18;
    int32_t mode_state;
    int32_t v28;
    int32_t v31;
    Num r32;
    Num r33;
    Num r34;
    Num r35;
    Num r39;
    int32_t v43;
    int32_t v44;
    Num r45;
    uint64_t v50;
    uint64_t v51;
    uint64_t v52;
    uint64_t v54;
    int32_t v55;
    int32_t drivers;
    int32_t v73;
    int32_t v74;
    int32_t i;
    int32_t v76;
    int32_t v77;
    int32_t v82;
    int32_t v85;
    int32_t driver;
    int32_t v96;
    int32_t v102;
    int32_t v104;
    Num r109;
    Num r113;
    Num r115;
    Num r120;
    Num r133;
    Num r136;
    Num r141;
    Num r146;
    Num r147;
    int32_t v155;
    Num r156;
    int32_t v164;
    Num r169;
    Num r172;
    Num r175;
    int32_t v180;
    int32_t j;
    int32_t v182;
    int32_t v183;
    int32_t v184;
    int32_t v185;
    int32_t v189;
    int32_t v190;
    int32_t v196;
    int32_t v201;
    int32_t v203;
    int32_t v204;
    int32_t v207;
    int32_t v208;
    int32_t v211;
    int32_t v214;
    int32_t v215;
    int32_t v221;
    int32_t v223;
    int32_t v224;
    int32_t v226;
    int32_t v234;
    int32_t v241;
    int32_t k;
    int32_t v243;
    int32_t v244;
    int32_t v245;
    int32_t v249;
    int32_t v250;
    int32_t v253;
    int32_t v261;
    int32_t v263;
    int32_t v266;
    int32_t v267;
    int32_t v268;
    int32_t v272;
    Num r277;
    int32_t v283;
    int32_t v290;
    int32_t v293;
    int32_t v300;
    int32_t v303;
    Num r314;
    int32_t v316;
    int32_t v317;
    int32_t v318;
    int32_t v322;
    int32_t v331;
    int32_t v340;
    int32_t v341;
    int32_t v360;
    int32_t v361;
    int32_t v362;
    int32_t v372;
    int32_t v374;
    int32_t v375;
    int32_t v376;
    int32_t v377;
    int32_t v382;
    int32_t v384;
    int32_t v424;
    int32_t v426;
    int32_t v428;
    Num chance;
    int32_t v437;
    int32_t v438;
    int32_t v444;
    int32_t v449;
    int32_t v450;
    int32_t v456;
    if (i32(0x48E224) == 0) {
        v15 = call(f_00176768, 0x1D6224);
        v18 = i32(v15 + 0x18);
        mode_state = call(f_00176798, 0x1D622C);
        if (v18 != 0 && mode_state != 1) {
            v28 = i32(0x48E240);
            v31 = i32(v28 + 0x10C);
            u64(frame.sp) = u64(v28 + 0x104);
            i32(frame.sp + 8) = v31;
            r32 = f32(kRaceClock);
            r33 = f32(frame.sp);
            r34 = f32(frame.sp + 4);
            r35 = f32(frame.sp + 8);
            r39 = sqrt(r33 * r33 + r34 * r34 + r35 * r35);
            if (!(r39 < 1.0f)) {
                r45 = 1.0f / r39;
                f32(frame.sp + 8) = r35 * r45;
                f32(frame.sp) = r33 * r45;
                f32(frame.sp + 4) = r34 * r45;
                v44 = i32(0x48E240);
            } else {
                v43 = i32(v28 + 0x84);
                u64(frame.sp) = u64(v28 + 0x7C);
                i32(frame.sp + 8) = v43;
                v44 = i32(0x48E240);
            }
            v50 = u64(v44 + 0x3C);
            v51 = u64(v44 + 0x44);
            v52 = u64(v44 + 0x4C);
            u64(frame.sp + 0x10) = u64(v44 + 0x34);
            u64(frame.sp + 0x18) = v50;
            u64(frame.sp + 0x20) = v51;
            u64(frame.sp + 0x28) = v52;
            v54 = u64(v44 + 0x5C);
            u64(frame.sp + 0x30) = u64(v44 + 0x54);
            u64(frame.sp + 0x38) = v54;
            v55 = 0;
            drivers = call(f_001BC348, 0x1D6340);
            i32(frame.sp + 0xE8) = frame.sp + 0x50;
            i32(frame.sp + 0xE4) = frame.sp + 0x40;
            i32(frame.sp + 0xEC) = frame.sp + 0x70;
            i32(frame.sp + 0x40) = 0;
            i32(frame.sp + 0x50) = 0;
            i32(frame.sp + 0x60) = 0;
            i32(frame.sp + 0x70) = 0;
            i32(frame.sp + 0x44) = 0;
            i32(frame.sp + 0x54) = 0;
            i32(frame.sp + 0x64) = 0;
            i32(frame.sp + 0x74) = 0;
            u64(frame.sp + 0x80) = u64(0x3FFC88);
            u64(frame.sp + 0x90) = u64(0x3FFC88);
            if (drivers > 0) {
                v73 = i32(0x48E268);
                for (;;) {
                    i32(frame.sp + 0xE0) = 0;
                    v74 = i32(v73);
                    i = 0;
                    if (v74 <= 0) {
                        v77 = v55 + 1;
                        v85 = 0;
                    } else {
                        v76 = i32(v73 + 4);
                        v77 = v55 + 1;
                        for (;;) {
                            v82 = i * 0xC + v76;
                            ++i;
                            if (i32(v82) == v55) {
                                if (frame.sp != -224) i32(frame.sp + 0xE0) = v82 + 4;
                                v85 = 1;
                                break;
                            }
                            if (i >= v74) {
                                v85 = 0;
                                break;
                            }
                        }
                    }
                    driver = call(f_001BBEE8, 0x1D6434, v55);
                    v96 = call_at(i32(i32(driver) + 0x1C), 0x1D6448, driver);
                    v102 = 1;
                    if (i32(v96 + 0xC) != 0x53) {
                        v104 = i32(v96 + 0x60);
                        u64(frame.sp + 0xA0) = u64(v96 + 0x58);
                        i32(frame.sp + 0xA8) = v104;
                        r109 = f32(frame.sp + 0xA0) - f32(frame.sp + 0x34);
                        r113 = f32(frame.sp + 0xA4) - f32(frame.sp + 0x38);
                        r115 = f32(frame.sp + 0xA8) - f32(frame.sp + 0x3C);
                        r120 = r109 * f32(frame.sp + 0x10) + r113 * f32(frame.sp + 0x14) + r115 * f32(frame.sp + 0x18);
                        r133 = r109 * f32(frame.sp + 0x28) + r113 * f32(frame.sp + 0x2C) + r115 * f32(frame.sp + 0x30);
                        f32(frame.sp + 0xB4) = r109 * f32(frame.sp + 0x1C) + r113 * f32(frame.sp + 0x20) + r115 * f32(frame.sp + 0x24);
                        f32(frame.sp + 0xB0) = r120;
                        f32(frame.sp + 0xB8) = r133;
                        if (!(0.0f < r120)) v102 = 0;
                        r136 = 5.334f;
                        if (v85 == 0) {
                            r141 = 6.6666665f;
                        } else {
                            r136 = 5.639f;
                            r141 = 6.6666665f;
                            if (v85 == 0) {
                                r146 = 6.1000004f;
                                r147 = abs(r133);
                                goto L1D655C;
                            }
                            r141 = 35.555557f;
                        }
                        r146 = 6.1000004f;
                        r147 = abs(r133);
                        if (v85 != 0) r146 = 7.6250005f;
L1D655C:
                        v155 = 0;
                        if (r147 < r136) {
                            r156 = abs(r120);
                            if (1.143f < r156 && r156 < r146) {
                                v155 = 1;
                            } else if (v155 == 0) goto L1D6754;
                            v164 = i32(0x48E240);
                            r169 = f32(v96 + 0x104) - f32(v164 + 0x104);
                            f32(frame.sp + 0xC0) = r169;
                            r172 = f32(v96 + 0x108) - f32(v164 + 0x108);
                            f32(frame.sp + 0xC4) = r172;
                            r175 = f32(v96 + 0x10C) - f32(v164 + 0x10C);
                            f32(frame.sp + 0xC8) = r175;
                            if (r141 * r141 < r169 * r169 + r172 * r172 + r175 * r175) {
                                v155 = 0;
                                if (v85 != 0) {
                                    v180 = i32(0x48E268);
                                    v85 = 0;
                                    j = 0;
                                    v182 = i32(v180);
                                    v183 = v182;
                                    if (v182 > 0) {
                                        v184 = i32(v180 + 4);
                                        v185 = v102 * 4;
                                        v189 = j * 0xC;
                                        for (;;) {
                                            v190 = v189 + v184;
                                            ++j;
                                            if (i32(v190) == v55) {
                                                i32(v180) = v182 - 1;
                                                v201 = v182 * 0xC + v184 - 0xC;
                                                v203 = i32(v201 + 8);
                                                u64(v190) = u64(v201);
                                                i32(v190 + 8) = v203;
                                                goto L1D66B0;
                                            }
                                            v182 = v183;
                                            v189 = j * 0xC;
                                            if (j >= v182) {
                                                v196 = i32(frame.sp + 0xEC);
                                                goto L1D66B4;
                                            }
                                        }
                                    }
                                }
                                v185 = v102 * 4;
L1D66B0:
                                v196 = i32(frame.sp + 0xEC);
L1D66B4:
                                v204 = v196 + v185;
                                i32(v204) = i32(v204) + 1;
                            }
                            v207 = v102 * 4;
                            if (v155 != 0) {
                                v208 = frame.sp + v207 + 0x60;
                                i32(v208) = i32(v208) + 1;
                                if (v85 == 0) {
                                    v211 = i32(0x48E268);
                                    v214 = i32(v211);
                                    v215 = i32(v211 + 4);
                                    f32(frame.sp + 0xD4) = r32;
                                    i32(v211) = v214 + 1;
                                    i32(frame.sp + 0xD0) = v55;
                                    v221 = v214 * 0xC + v215;
                                    i32(frame.sp + 0xD8) = v102;
                                    v223 = i32(frame.sp + 0xD8);
                                    u64(v221) = u64(frame.sp + 0xD0);
                                    i32(v221 + 8) = v223;
                                    v224 = i32(frame.sp + 0xE4);
                                    if (r133 < 0.0f) {
                                        i32(frame.sp + v207 + 0x80) = v55;
                                        v226 = v224 + v207;
                                        i32(v226) = i32(v226) + 1;
                                    }
                                }
                                if (v155 != 0) goto L1D6820;
                            }
                        }
L1D6754:
                        if (v85 == 0) {
                            v55 = v77;
                            goto L1D6838;
                        }
                        v234 = 1;
                        if (!(6.554f < r147)) v234 = 0;
                        v241 = i32(0x48E268);
                        if (1.0f < r32 - f32(i32(frame.sp + 0xE0)) || v234 != 0) {
                            k = 0;
                            v243 = i32(v241);
                            v244 = v243;
                            if (v243 > 0) {
                                v245 = i32(v241 + 4);
                                v249 = k * 0xC;
                                for (;;) {
                                    v250 = v249 + v245;
                                    v253 = v243 - 1;
                                    if (i32(v250) == v55) {
                                        i32(v241) = v253;
                                        v261 = v253 * 0xC + v245;
                                        v263 = i32(v261 + 8);
                                        u64(v250) = u64(v261);
                                        i32(v250 + 8) = v263;
                                        break;
                                    }
                                    ++k;
                                    v243 = v244;
                                    v249 = k * 0xC;
                                    if (k >= v244) break;
                                }
                            }
                            v266 = i32(frame.sp + 0xE8);
                            if (r133 < 0.0f) {
                                v267 = v102 * 4;
                                v268 = v266 + v267;
                                i32(v268) = i32(v268) + 1;
                                i32(frame.sp + v267 + 0x90) = v55;
                            }
                        }
L1D6820:
                        v55 = v77;
                        if (v85 == 0) goto L1D6838;
                        v272 = i32(frame.sp + 0xE0);
                        if (v155 == 0) goto L1D6838;
                        f32(v272) = r32;
                    }
                    v55 = v77;
L1D6838:
                    v73 = i32(0x48E268);
                    if (v55 >= drivers) break;
                }
            }
            r277 = f32(0x48E1F8);
            v283 = i32(frame.sp + 0x80);
            if (v283 >= 0) {
                if (i32(frame.sp + 0x60) >= 2) {
                    i32(frame.sp + 0x80) = -1;
                } else if (!(r32 - r277 < 2.5f)) {
                    i32(frame.sp + 0x80) = v283 + 0x46;
                } else {
                    i32(frame.sp + 0x80) = -1;
                }
            }
            v290 = i32(frame.sp + 0x90);
            if (v290 >= 0) i32(frame.sp + 0x90) = v290 + 0x46;
            v293 = i32(frame.sp + 0x84);
            if (v293 >= 0) {
                if (i32(frame.sp + 0x64) >= 2) {
                    i32(frame.sp + 0x84) = -1;
                } else if (!(r32 - r277 < 2.5f)) {
                    i32(frame.sp + 0x84) = v293 + 0x46;
                } else {
                    i32(frame.sp + 0x84) = -1;
                }
            }
            v300 = i32(frame.sp + 0x94);
            if (v300 >= 0) i32(frame.sp + 0x94) = v300 + 0x46;
            v303 = i32(frame.sp + 0x60);
            if (v303 != 0 || i32(frame.sp + 0x64) != 0) f32(0x48E204) = f32(0x48E204) + 0.016683351f;
            r314 = f32(0x48E204);
            v316 = i32(frame.sp + 0x40);
            v317 = i32(frame.sp + 0x44);
            v318 = i32(frame.sp + 0xE4);
            i32(0x48E204) = 0;
            if (i32(v318) != 0) i32(0x48E228) = 0;
            if (i32(v318 + 4) != 0) i32(0x48E22C) = 0;
            if (v316 == 0) {
                if (v317 != 0) {
                    if (v303 != 0) {
                        v322 = 3;
                        if (call(f_0012F470, 0x1D69D0, 6, 0, 0x64) < 0x14) goto L1D6B14;
                    }
                    v331 = i32(frame.sp + 0x84);
                    v322 = 2;
                    goto L1D6B18;
                }
                v340 = i32(frame.sp + 0xE8);
                v341 = i32(frame.sp + 0xEC);
                if (i32(frame.sp + 0x60) == 0) {
                    if (i32(0x48E228) != 0 && r32 - f32(0x48E230) < 1.0f) i32(v340) = 1;
                    if (i32(frame.sp + 0x60) != 0) {
                        v361 = i32(v340);
                        goto L1D6A64;
                    }
                    if (i32(v341) == 0) {
                        v360 = i32(v340);
                        goto L1D6A7C;
                    }
                }
                v361 = i32(v340);
L1D6A64:
                if (v361 == 0) {
                    v362 = i32(frame.sp + 0x64);
                    goto L1D6A88;
                }
                f32(0x48E230) = r32;
                i32(v340) = 0;
                i32(0x48E228) = 1;
                v360 = i32(v340);
L1D6A7C:
                if (v360 != 0) i32(0x48E228) = 0;
                v362 = i32(frame.sp + 0x64);
L1D6A88:
                if (v362 == 0) {
                    if (i32(0x48E22C) == 0) {
                        v372 = i32(frame.sp + 0x64);
                    } else {
                        if (r32 - f32(0x48E234) < 1.0f) i32(v340 + 4) = 1;
                        v372 = i32(frame.sp + 0x64);
                    }
                    if (v372 != 0) {
                        v375 = i32(v340 + 4);
                        goto L1D6AE0;
                    }
                    if (i32(v341 + 4) == 0) {
                        v374 = i32(v340 + 4);
                        goto L1D6AF8;
                    }
                }
                v375 = i32(v340 + 4);
L1D6AE0:
                v376 = i32(frame.sp + 0x50);
                if (v375 == 0) goto L1D6B04;
                i32(0x48E22C) = 1;
                f32(0x48E234) = r32;
                i32(v340 + 4) = 0;
                v374 = i32(v340 + 4);
L1D6AF8:
                if (v374 != 0) i32(0x48E22C) = 0;
                v376 = i32(frame.sp + 0x50);
L1D6B04:
                v377 = i32(frame.sp + 0x54);
                if (v376 == 0) {
                    if (v377 == 0) {
                        f32(0x48E204) = r314;
                        if (!(f32(0x48E200) < r32 - f32(0x48E1F8))) goto L1D6CCC;
                        v424 = i32(frame.sp + 0x60);
                        if (!(2.0f < r314)) goto L1D6CCC;
                        v426 = i32(frame.sp + 0x64);
                        if (v424 == 0) {
                            v428 = 0;
                            if (v426 == 0) return ret(v428);
                        }
                        chance = call_f(f_0012F3C8, 0x1D6C44, 6, Num(5.0f), Num(12.0f));
                        v437 = i32(frame.sp + 0x60);
                        v438 = i32(frame.sp + 0x64);
                        f32(0x48E200) = chance;
                        if (v437 == 0 != (v438 == 0)) {
                            v444 = call(f_0012F470, 0x1D6C6C, 6, 0, 0x64);
                            v449 = i32(frame.sp + 0x60);
                            if (v444 < 0x1E) {
                                v450 = 0xC;
                                if (v449 == 0) v450 = 0xB;
                                call(f_001D6D58, 0x1D6CA0, v450, -1, -1);
                            }
                            v437 = i32(frame.sp + 0x60);
                        }
                        v456 = i32(frame.sp + 0x64);
                        if (v437 != 0) {
                            v322 = 0xD;
                            if (v456 != 0) goto L1D6B14;
                        }
                        call(f_001D6D58, 0x1D6CC4, 0xA, -1, -1);
                        v428 = 1;
                        return ret(v428);
                    }
                } else {
                    v322 = 7;
                    if (v377 != 0) goto L1D6B14;
                }
                v382 = i32(frame.sp + 0x64);
                if (i32(frame.sp + 0x60) == 0) {
                    v384 = i32(frame.sp + 0x70);
                    if (v382 == 0) {
                        if (v384 == 0 && i32(frame.sp + 0x74) == 0) {
                            if (call(f_0012F470, 0x1D6B60, 6, 0, 0x64) < 0x41) {
                                if (call(f_0012F470, 0x1D6B78, 6, 0, 0x64) >= 0x19) {
                                    call(f_001D6D58, 0x1D6BA8, 6, -1, -1);
                                } else {
                                    call(f_001D6D58, 0x1D6B90, 7, -1, -1);
                                }
                                i32(0x48E228) = 0;
                                i32(0x48E22C) = 0;
                                goto L1D6B20;
                            }
                            v376 = i32(frame.sp + 0x50);
                        }
                    }
                }
                v331 = i32(frame.sp + 0x90);
                if (v376 != 0) {
                    v322 = 4;
                    goto L1D6B18;
                }
                v331 = i32(frame.sp + 0x94);
                v322 = 5;
                goto L1D6B18;
            }
            v322 = 3;
            if (v317 == 0) {
                if (i32(frame.sp + 0x64) != 0) {
                    v322 = 3;
                    if (call(f_0012F470, 0x1D699C, 6, 0, 0x64) < 0x14) goto L1D6B14;
                }
                v331 = i32(frame.sp + 0x80);
                v322 = 1;
                goto L1D6B18;
            }
L1D6B14:
            v331 = -1;
L1D6B18:
            call(f_001D6D58, 0x1D6B20, v322, v331, -1);
L1D6B20:
            v428 = 1;
            return ret(v428);
        }
    }
L1D6CCC:
    v428 = 0;
    return ret(v428);
}
DECOMP_PORT(001D61E0, 0)

static void decomp_001D6D08(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x48E214);
    if (v1 != 0) {
        int32_t v5 = i32(0x48E2D4);
        if (v5 >= 0x10) return tail(f_00331E48, 0x3FFC90 /* "spotter: too many phrases" */, 0x490000, self);
        v1 = 0x48E2D8;
        i32(0x48E2D4) = v5 + 1;
        i32(v5 * 4 + 0x48E2D8) = self;
    }
    return ret(v1);
}
DECOMP_PORT(001D6D08, kDiffNoResult)

static void decomp_001D6D58(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v27;
    int32_t v31;
    int32_t v35;
    int32_t v36;
    Num r41;
    int32_t v47;
    int32_t v51;
    int32_t v54;
    int32_t v64;
    int32_t v88;
    int32_t v97;
    int32_t v98;
    v11 = b;
    if (v11 >= 0) {
        v15 = i32(0x48D3C0);
        v16 = 0x48D3C0;
        if (v15 != 0) {
            v17 = v15;
            for (;;) {
                if (v17 != v11) {
                    v16 += 0x1C;
                } else {
                    v18 = i32(v16 + 0x10);
                    v16 += 0x1C;
                    if (v18 != 0) {
                        if (v11 < 0) goto L1D6E14;
                        if (self != 2) {
                            if (self >= 3) {
                                if (self >= 6) goto L1D6E14;
                                v11 = self >= 4 ? -1 : v11;
                                goto L1D6E14;
                            }
                            v27 = i32(0x48D3C0);
                            if (self != 1) goto L1D6E18;
                        }
                        v11 = -1;
                        goto L1D6E14;
                    }
                }
                v31 = i32(v16);
                v17 = v31;
                if (v31 == 0) break;
            }
        }
        v11 = -1;
    }
L1D6E14:
    v27 = i32(0x48D3C0);
L1D6E18:
    v35 = 0x48D3C0;
    if (v27 != 0) {
        v36 = v27;
        for (;;) {
            if (v36 != self) {
                v35 += 0x1C;
            } else {
                if (i32(v35 + 0x10) != 0) {
                    r41 = f32(kRaceClock);
                    if (r41 - f32(v35 + 0x18) < f32(v35 + 0xC)) break;
                    v47 = i32(0x48E2D4);
                    v51 = i32(0x3FFCB8);
                    u64(frame.sp) = u64(0x3FFCB0);
                    i32(frame.sp + 8) = v51;
                    f32(v35 + 0x18) = r41;
                    v54 = i32(0x3FFCC8);
                    u64(frame.sp + 0x10) = u64(0x3FFCC0);
                    i32(frame.sp + 0x18) = v54;
                    if (v47 == 0 && 2.0f <= r41 - f32(0x48E2D0)) {
                        v64 = call(f_0012F470, 0x1D6ED8, 6, 0, 3);
                        call(f_001D6D08, 0x1D6EE8, i32(frame.sp + v64 * 4));
                        f32(0x48E2D0) = r41;
                    }
                    if (v11 >= 0) call(f_001D6D08, 0x1D6EFC, v11);
                    call(f_001D6D08, 0x1D6F04, self);
                    if (c >= 0) call(f_001D6D08, 0x1D6F14, c);
                    v88 = call(f_0012F470, 0x1D6F24, 6, 0, 3);
                    call(f_001D6D08, 0x1D6F34, i32(frame.sp + v88 * 4 + 0x10));
                    v97 = 1;
                    return ret(v97);
                }
                v35 += 0x1C;
            }
            v98 = i32(v35);
            v36 = v98;
            if (v98 == 0) break;
        }
    }
    v97 = 0;
    return ret(v97);
}
DECOMP_PORT(001D6D58, kDiffNoResult)

static void decomp_001D6F70(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    uint64_t b = arg_pair(1);
    int32_t v40;
    int32_t v21;
    int32_t v2 = 0x490000;
    int32_t v4 = i32(0x48D3C0);
    int32_t v5 = 0x48D3C0;
    if (v4 != 0) {
        int32_t v9 = v4;
        for (;;) {
            if (v9 == self) {
                int32_t v12 = i32(0x48E210);
                if (v12 == 0) {
                    v21 = i32(v5 + 0x10);
                } else {
                    int32_t v13 = i32(v12 + 8);
                    call_at(i32(i32(v13) + 0x20), 0x1D6FC4, v13, b);
                    v21 = i32(v5 + 0x10);
                }
                if (v21 != 0) i32(0x48E210) = v21;
                if (i32(0x48E218) != 0) {
                    int32_t v29 = v9 - 0x46;
                    if (v21 != 0) {
                        b = 0x3D0000;
                        i32(v21 + 0x54) = 1;
                        Num r35 = f32(v21 + 0x20) - 0.016683351f;
                        i32(v21 + 0x5C) = 0;
                        i32(v21 + 0x58) = 0;
                        f32(0x3CF144) = r35;
                        if ((uint32_t)v29 < (uint32_t)0x2B) f32(b - 0xEBC) = r35 - 0.05f;
                    }
                }
                if (i32(0x48E21C) != 0) {
                    v40 = i32(v5 + 0x14);
                } else {
                    v2 = i32(0x48E218);
                    if (v21 != 0 || v2 == 0) break;
                    v40 = i32(v5 + 0x14);
                }
                v2 = i8(v40);
                if (v2 == 0x2A) break;
                v2 = call(f_001773B0, 0x1D706C);
                break;
            }
            v5 += 0x1C;
            v2 = i32(v5);
            v9 = v2;
            if (v2 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(001D6F70, 0)

static void decomp_001D7098(void) {
    Frame frame(0xA0);
    call(f_00119290, 0x1D70D0, 0x48E1E8);
    i32(0x48D3C8) = 0x3FFCE8 /* "Car low" */;
    f32(0x48D3CC) = 3.0f;
    f32(0x48D3D8) = 1000.0f;
    i32(0x48D3C4) = 0x3FFCD0 /* "carlo.sfx carleft.sfx" */;
    i32(0x48D3D0) = 0;
    i32(0x48D3D4) = 0;
    i32(0x48D3C0) = 1;
    f32(0x48D3E8) = 3.0f;
    f32(0x48D3F4) = 1000.0f;
    i32(0x48D3DC) = 2;
    i32(0x48D3E0) = 0x3FFCF0 /* "carhi.sfx carrt.sfx" */;
    i32(0x48D3E4) = 0x3FFD08 /* "Car high" */;
    i32(0x48D3EC) = 0;
    i32(0x48D3F0) = 0;
    f32(0x48D410) = 1000.0f;
    i32(0x48D3F8) = 3;
    f32(0x48D404) = 1.5f;
    i32(0x48D3FC) = 0x3FFD18 /* "3wide.sfx" */;
    i32(0x48D400) = 0x3FFD28 /* "*Three wide" */;
    i32(0x48D408) = 0;
    i32(0x48D40C) = 0;
    Num r54 = f32(0x3F0FF4);
    f32(0x48D420) = 2.0f;
    i32(0x48D414) = 4;
    i32(0x48D418) = 0x3FFD38 /* "clrlo.sfx clrleft.sfx" */;
    f32(0x48D42C) = 1000.0f;
    i32(0x48D41C) = 0x3FFD50 /* "Clear low" */;
    i32(0x48D424) = 0;
    i32(0x48D428) = 0;
    f32(0x48E1DC) = r54;
    i32(0x48D430) = 5;
    i32(0x48D434) = 0x3FFD60 /* "clrhi.sfx clrrt.sfx" */;
    f32(0x48E1E0) = r54;
    i32(0x48D438) = 0x3FFD78 /* "Clear high" */;
    f32(0x48D43C) = 2.0f;
    f32(0x48D448) = 1000.0f;
    i32(0x48D440) = 0;
    i32(0x48D444) = 0;
    i32(0x48D44C) = 6;
    f32(0x48D458) = 1.2f;
    i32(0x48D450) = 0x3FFD88 /* "clrclr.sfx" */;
    i32(0x48D454) = 0x3FFD98 /* "Clear" */;
    f32(0x48D464) = 1000.0f;
    i32(0x48D45C) = 0;
    i32(0x48D460) = 0;
    i32(0x48D468) = 7;
    i32(0x48D46C) = 0x3FFDA0 /* "clrall.sfx" */;
    i32(0x48D470) = 0x3FFDB0 /* "All clear" */;
    f32(0x48D474) = 2.5f;
    f32(0x48D480) = 1000.0f;
    i32(0x48D478) = 0;
    i32(0x48D47C) = 0;
    i32(0x48D484) = 0xA;
    i32(0x48D488) = 0x3FFDC0 /* "stilther.sfx" */;
    i32(0x48D48C) = 0x3FFDD0 /* "Still there" */;
    f32(0x48D49C) = 1000.0f;
    i32(0x48D494) = 0;
    i32(0x48D498) = 0;
    i32(0x48D490) = 0;
    i32(0x48D4A0) = 0xB;
    i32(0x48D4A4) = 0x3FFDE0 /* "staylo.sfx stayleft.sfx" */;
    i32(0x48D4A8) = 0x3FFDF8 /* "Stay low" */;
    f32(0x48D4B8) = 1000.0f;
    i32(0x48D4B0) = 0;
    i32(0x48D4B4) = 0;
    i32(0x48D4AC) = 0;
    i32(0x48D4BC) = 0xC;
    i32(0x48D4C0) = 0x3FFE08 /* "stayhi.sfx stayrt.sfx" */;
    i32(0x48D4C4) = 0x3FFE20 /* "Stay high" */;
    f32(0x48D4D4) = 1000.0f;
    i32(0x48D4CC) = 0;
    i32(0x48D4D0) = 0;
    i32(0x48D4C8) = 0;
    i32(0x48D4D8) = 0xD;
    i32(0x48D4DC) = 0x3FFE30 /* "holdline.sfx" */;
    i32(0x48D4E0) = 0x3FFE40 /* "Hold your line" */;
    f32(0x48D4F0) = 1000.0f;
    i32(0x48D4E8) = 0;
    i32(0x48D4EC) = 0;
    i32(0x48D4E4) = 0;
    i32(0x48D4F4) = 0xE;
    i32(0x48D4F8) = 0x3FFE50 /* "watchit.sfx" */;
    i32(0x48D4FC) = 0x3FFE60 /* "*Watch it!" */;
    f32(0x48D50C) = 1000.0f;
    i32(0x48D504) = 0;
    i32(0x48D508) = 0;
    i32(0x48D500) = 0;
    i32(0x48D510) = 8;
    i32(0x48D514) = 0x3FFE70 /* "xcarlo.sfx" */;
    i32(0x48D518) = 0x3FFE80 /* "* is low" */;
    f32(0x48D528) = 1000.0f;
    i32(0x48D520) = 0;
    i32(0x48D524) = 0;
    i32(0x48D51C) = 0;
    i32(0x48D52C) = 9;
    i32(0x48D530) = 0x3FFE90 /* "xcarhi.sfx" */;
    i32(0x48D534) = 0x3FFEA0 /* "* is high" */;
    f32(0x48D544) = 1000.0f;
    i32(0x48D53C) = 0;
    i32(0x48D540) = 0;
    i32(0x48D538) = 0;
    i32(0x48D548) = 0xF;
    i32(0x48D54C) = 0x3FFEB0 /* "grnflag.sfx" */;
    i32(0x48D550) = 0x3FFEC0 /* "Green flag!" */;
    i32(0x48D558) = 0;
    i32(0x48D55C) = 0;
    i32(0x48D554) = 0;
    f32(0x48D560) = 1000.0f;
    i32(0x48D564) = 0x10;
    i32(0x48D568) = 0x3FFED0 /* "yelflag.sfx" */;
    i32(0x48D56C) = 0x3FFEE0 /* "Caution flag!" */;
    i32(0x48D574) = 0;
    i32(0x48D578) = 0;
    i32(0x48D570) = 0;
    f32(0x48D57C) = 1000.0f;
    i32(0x48D580) = 0x12;
    i32(0x48D584) = 0x3FFEF0 /* "clrpitln.sfx" */;
    i32(0x48D588) = 0x3FFF00 /* "Clear of pitlane" */;
    i32(0x48D590) = 0;
    i32(0x48D594) = 0;
    i32(0x48D58C) = 0;
    f32(0x48D598) = 1000.0f;
    i32(0x48D59C) = 0x13;
    i32(0x48D5A0) = 0x3FFF18 /* "wrongpit.sfx" */;
    i32(0x48D5A4) = 0x3FFF28 /* "*Wrong pitlane" */;
    f32(0x48D5A8) = 30.0f;
    i32(0x48D5AC) = 0;
    i32(0x48D5B0) = 0;
    f32(0x48D5B4) = 1000.0f;
    i32(0x48D5B8) = 0x14;
    i32(0x48D5BC) = 0x3FFF38 /* "slowdown.sfx" */;
    i32(0x48D5C0) = 0x3FFF48 /* "*Slow down!" */;
    i32(0x48D5C8) = 0;
    i32(0x48D5CC) = 0;
    i32(0x48D5C4) = 0;
    f32(0x48D5D0) = 1000.0f;
    i32(0x48D5D4) = 0x15;
    i32(0x48D5D8) = 0x3FFF58 /* "lowfuel.sfx" */;
    i32(0x48D5DC) = 0x3FFF68 /* "You're low on fuel!" */;
    f32(0x48D5E0) = 35.0f;
    i32(0x48D5E4) = 0;
    i32(0x48D5E8) = 0;
    f32(0x48D5EC) = 1000.0f;
    i32(0x48D5F0) = 0x16;
    i32(0x48D5F4) = 0x3FFF80 /* "wtchtirs.sfx" */;
    i32(0x48D5F8) = 0x3FFF90 /* "Watch your tires!" */;
    f32(0x48D5FC) = 40.0f;
    i32(0x48D600) = 0;
    i32(0x48D604) = 0;
    f32(0x48D608) = 1000.0f;
    i32(0x48D60C) = 0x19;
    i32(0x48D610) = 0x3FFFA8 /* "tireblwn.sfx" */;
    i32(0x48D614) = 0x3FFFB8 /* "You blew a tire!" */;
    i32(0x48D61C) = 0;
    i32(0x48D620) = 0;
    f32(0x48D618) = 10.0f;
    f32(0x48D624) = 1000.0f;
    i32(0x48D628) = 0x17;
    i32(0x48D62C) = 0x3FFFD0 /* "blewengn.sfx" */;
    i32(0x48D630) = 0x3FFFE0 /* "You've blown your engine!" */;
    i32(0x48D638) = 0;
    i32(0x48D63C) = 0;
    f32(0x48D640) = 1000.0f;
    i32(0x48D634) = 0;
    i32(0x48D644) = 0x18;
    i32(0x48D648) = 0x400000 /* "rdtrdmg.sfx" */;
    i32(0x48D64C) = 0x400010 /* "Radiator damaged" */;
    i32(0x48D654) = 0;
    i32(0x48D658) = 0;
    i32(0x48D650) = 0;
    f32(0x48D65C) = 1000.0f;
    i32(0x48D660) = 0x1A;
    i32(0x48D664) = 0x400028 /* "brkbrake.sfx" */;
    i32(0x48D668) = 0x400038 /* "Brake damage" */;
    i32(0x48D670) = 0;
    f32(0x48D678) = 1000.0f;
    i32(0x48D674) = 0;
    i32(0x48D66C) = 0;
    i32(0x48D67C) = 0x1B;
    i32(0x48D680) = 0x400048 /* "brkcltch.sfx" */;
    i32(0x48D684) = 0x3FFC00 /* "Clutch failure" */;
    i32(0x48D68C) = 0;
    f32(0x48D694) = 1000.0f;
    i32(0x48D690) = 0;
    i32(0x48D688) = 0;
    i32(0x48D698) = 0x1C;
    i32(0x48D69C) = 0x400058 /* "brkradtr.sfx" */;
    i32(0x48D6A0) = 0x3FFC20 /* "Debris on grille" */;
    i32(0x48D6A8) = 0;
    f32(0x48D6B0) = 1000.0f;
    i32(0x48D6AC) = 0;
    i32(0x48D6A4) = 0;
    i32(0x48D6B4) = 0x1D;
    i32(0x48D6B8) = 0x400068 /* "brksteer.sfx" */;
    i32(0x48D6BC) = 0x3FFC48 /* "Power steering failure" */;
    i32(0x48D6C4) = 0;
    f32(0x48D6CC) = 1000.0f;
    i32(0x48D6C8) = 0;
    i32(0x48D6C0) = 0;
    i32(0x48D6D0) = 0x1E;
    i32(0x48D6D4) = 0x400078 /* "recrdlap.sfx" */;
    i32(0x48D6D8) = 0x400088 /* "That was the best lap ever!" */;
    i32(0x48D6E0) = 0;
    i32(0x48D6E4) = 0;
    f32(0x48D6E8) = 1000.0f;
    i32(0x48D6DC) = 0;
    i32(0x48D6EC) = 0x1F;
    i32(0x48D6F0) = 0x4000A8 /* "bestlap.sfx" */;
    i32(0x48D6F4) = 0x4000B8 /* "That was your best lap!" */;
    f32(0x48D704) = 1000.0f;
    i32(0x48D6FC) = 0;
    i32(0x48D700) = 0;
    i32(0x48D6F8) = 0;
    i32(0x48D708) = 0x20;
    i32(0x48D70C) = 0x4000D0 /* "lastlap.sfx" */;
    i32(0x48D710) = 0x4000E0 /* "Last lap!" */;
    f32(0x48D720) = 1000.0f;
    i32(0x48D718) = 0;
    i32(0x48D71C) = 0;
    i32(0x48D714) = 0;
    i32(0x48D724) = 0x21;
    i32(0x48D728) = 0x4000F0 /* "2togo.sfx" */;
    i32(0x48D72C) = 0x400100 /* "Two to go!" */;
    f32(0x48D73C) = 1000.0f;
    i32(0x48D734) = 0;
    i32(0x48D738) = 0;
    i32(0x48D730) = 0;
    i32(0x48D740) = 0x22;
    i32(0x48D744) = 0x400110 /* "5togo.sfx" */;
    i32(0x48D748) = 0x400120 /* "Five to go!" */;
    f32(0x48D758) = 1000.0f;
    i32(0x48D750) = 0;
    i32(0x48D754) = 0;
    i32(0x48D74C) = 0;
    i32(0x48D75C) = 0x23;
    i32(0x48D760) = 0x400130 /* "10togo.sfx" */;
    i32(0x48D764) = 0x400140 /* "Ten to go!" */;
    i32(0x48D76C) = 0;
    f32(0x48D774) = 1000.0f;
    i32(0x48D770) = 0;
    i32(0x48D768) = 0;
    i32(0x48D778) = 0x24;
    i32(0x48D77C) = 0x400150 /* "20togo.sfx" */;
    i32(0x48D780) = 0x400160 /* "Twenty to go!" */;
    f32(0x48D790) = 1000.0f;
    i32(0x48D788) = 0;
    i32(0x48D78C) = 0;
    i32(0x48D784) = 0;
    i32(0x48D794) = 0x25;
    i32(0x48D798) = 0x400170 /* "halfway.sfx" */;
    i32(0x48D79C) = 0x400180 /* "Half way!" */;
    f32(0x48D7AC) = 1000.0f;
    i32(0x48D7A4) = 0;
    i32(0x48D7A8) = 0;
    i32(0x48D7A0) = 0;
    i32(0x48D7B0) = 0x26;
    i32(0x48D7B4) = 0x400190 /* "won.sfx" */;
    i32(0x48D7B8) = 0x400198 /* "You won" */;
    f32(0x48D7C8) = 1000.0f;
    i32(0x48D7C0) = 0;
    i32(0x48D7C4) = 0;
    i32(0x48D7BC) = 0;
    i32(0x48D7CC) = 0x27;
    i32(0x48D7D0) = 0x4001A0 /* "$top5.sfx" */;
    i32(0x48D7D4) = 0x4001B0 /* "Top five" */;
    f32(0x48D7E4) = 1000.0f;
    i32(0x48D7DC) = 0;
    i32(0x48D7E0) = 0;
    i32(0x48D7D8) = 0;
    i32(0x48D7E8) = 0x28;
    i32(0x48D7EC) = 0x4001C0 /* "$top10.sfx" */;
    i32(0x48D7F0) = 0x4001D0 /* "Top ten" */;
    f32(0x48D800) = 1000.0f;
    i32(0x48D7F8) = 0;
    i32(0x48D7FC) = 0;
    i32(0x48D7F4) = 0;
    i32(0x48D804) = 0x29;
    i32(0x48D808) = 0x4001D8 /* "$top20.sfx" */;
    i32(0x48D80C) = 0x4001E8 /* "Top twenty" */;
    f32(0x48D81C) = 1000.0f;
    i32(0x48D814) = 0;
    i32(0x48D818) = 0;
    i32(0x48D810) = 0;
    i32(0x48D820) = 0x2A;
    i32(0x48D824) = 0x4001F8 /* "top43.sfx" */;
    i32(0x48D828) = 0x400208 /* "Maybe next time" */;
    f32(0x48D838) = 1000.0f;
    i32(0x48D830) = 0;
    i32(0x48D834) = 0;
    i32(0x48D82C) = 0;
    i32(0x48D83C) = 0x2C;
    i32(0x48D840) = 0x400218 /* "quallap.sfx" */;
    i32(0x48D844) = 0x400228 /* "This is the one that counts" */;
    f32(0x48D854) = 1000.0f;
    i32(0x48D84C) = 0;
    i32(0x48D850) = 0;
    i32(0x48D848) = 0;
    i32(0x48D858) = 0x2B;
    i32(0x48D85C) = 0x400248 /* "donequal.sfx" */;
    i32(0x48D860) = 0x400258 /* "Let's see where we place on the grid!" */;
    f32(0x48D870) = 1000.0f;
    i32(0x48D868) = 0;
    i32(0x48D86C) = 0;
    i32(0x48D864) = 0;
    i32(0x48D874) = 0x2D;
    i32(0x48D878) = 0;
    i32(0x48D87C) = 0x3FFA58;
    f32(0x48D88C) = 1000.0f;
    i32(0x48D884) = 0;
    i32(0x48D888) = 0;
    i32(0x48D880) = 0;
    i32(0x48D890) = 0x2E;
    i32(0x48D898) = 0x3FFA58;
    f32(0x48D8A8) = 1000.0f;
    i32(0x48D894) = 0;
    i32(0x48D8A0) = 0;
    i32(0x48D8A4) = 0;
    i32(0x48D89C) = 0;
    i32(0x48D8AC) = 0x2F;
    f32(0x48D8B8) = 20.0f;
    f32(0x48D8C4) = 1000.0f;
    i32(0x48D8B0) = 0x400280 /* "pitcar.sfx" */;
    i32(0x48D8BC) = 0;
    i32(0x48D8C0) = 0;
    i32(0x48D8B4) = 0x400290 /* "Pitting car ahead!" */;
    i32(0x48D8C8) = 0x31;
    i32(0x48D8CC) = 0x4002A8 /* "xpitcar.sfx" */;
    f32(0x48D8D4) = 20.0f;
    i32(0x48D8D0) = 0x4002B8 /* " is pitting!" */;
    f32(0x48D8E0) = 1000.0f;
    i32(0x48D8D8) = 0;
    i32(0x48D8DC) = 0;
    i32(0x48D8E4) = 0x30;
    i32(0x48D8EC) = 0x4002D8 /* "Leader is pitting" */;
    i32(0x48D8E8) = 0x4002C8 /* "ldrpitng.sfx" */;
    f32(0x48D8F0) = 20.0f;
    f32(0x48D8FC) = 1000.0f;
    i32(0x48D8F4) = 0;
    i32(0x48D8F8) = 0;
    i32(0x48D900) = 0x32;
    i32(0x48D908) = 0x3FFA58;
    i32(0x48D904) = 0;
    i32(0x48D910) = 0;
    i32(0x48D914) = 0;
    i32(0x48D90C) = 0;
    f32(0x48D918) = 1000.0f;
    i32(0x48D91C) = 0x33;
    i32(0x48D924) = 0x3FFA58;
    i32(0x48D920) = 0;
    i32(0x48D92C) = 0;
    i32(0x48D930) = 0;
    i32(0x48D928) = 0;
    f32(0x48D934) = 1000.0f;
    i32(0x48D938) = 0x34;
    i32(0x48D940) = 0x3FFA58;
    i32(0x48D93C) = 0;
    i32(0x48D948) = 0;
    i32(0x48D94C) = 0;
    i32(0x48D944) = 0;
    f32(0x48D950) = 1000.0f;
    i32(0x48D954) = 0x35;
    i32(0x48D958) = 0x4002F0 /* "blackflg.sfx" */;
    i32(0x48D95C) = 0x3FFA58;
    i32(0x48D964) = 0;
    i32(0x48D968) = 0;
    i32(0x48D960) = 0;
    f32(0x48D96C) = 1000.0f;
    i32(0x48D970) = 0x36;
    i32(0x48D974) = 0x400300 /* "wrongway.sfx" */;
    f32(0x48D97C) = 100.0f;
    i32(0x48D978) = 0x400310 /* "Wrong way" */;
    i32(0x48D980) = 0;
    i32(0x48D984) = 0;
    f32(0x48D988) = 1000.0f;
    i32(0x48D98C) = 0x37;
    i32(0x48D990) = 0x400320 /* "gogo.sfx" */;
    i32(0x48D99C) = 0;
    i32(0x48D994) = 0x400330 /* "Go, go" */;
    i32(0x48D9A0) = 0;
    f32(0x48D9A4) = 1000.0f;
    i32(0x48D998) = 0;
    i32(0x48D9A8) = 0x38;
    i32(0x48D9AC) = 0x400338 /* "getset.sfx" */;
    i32(0x48D9B8) = 0;
    i32(0x48D9B0) = 0x400348 /* "*Get set" */;
    i32(0x48D9BC) = 0;
    f32(0x48D9B4) = 10.0f;
    f32(0x48D9C0) = 1000.0f;
    i32(0x48D9C4) = 0x39;
    i32(0x48D9C8) = 0x400358 /* "getready.sfx" */;
    i32(0x48D9D4) = 0;
    i32(0x48D9CC) = 0x400368 /* "*Get ready" */;
    i32(0x48D9D8) = 0;
    f32(0x48D9D0) = 10.0f;
    f32(0x48D9DC) = 1000.0f;
    i32(0x48D9E0) = 0x3A;
    i32(0x48D9E8) = 0x3FFA58;
    i32(0x48D9E4) = 0;
    i32(0x48D9F0) = 0;
    i32(0x48D9F4) = 0;
    f32(0x48D9F8) = 1000.0f;
    i32(0x48D9EC) = 0;
    i32(0x48D9FC) = 0x3B;
    i32(0x48DA00) = 0x400378 /* "pcleave.sfx" */;
    i32(0x48DA04) = 0x400388 /* "Pacecar leaving track" */;
    i32(0x48DA0C) = 0;
    i32(0x48DA10) = 0;
    i32(0x48DA08) = 0;
    f32(0x48DA14) = 1000.0f;
    i32(0x48DA1C) = 0x4003A0 /* "pcout.sfx" */;
    i32(0x48DA18) = 0x3C;
    i32(0x48DA20) = 0x4003B0 /* "Pacecar's out" */;
    i32(0x48DA28) = 0;
    f32(0x48DA30) = 1000.0f;
    i32(0x48DA2C) = 0;
    i32(0x48DA24) = 0;
    i32(0x48DA38) = 0x4003C0 /* "xhascrsh.sfx" */;
    i32(0x48DA34) = 0x3D;
    i32(0x48DA3C) = 0x4003D0 /* " has crashed" */;
    f32(0x48DA40) = 10.0f;
    i32(0x48DA44) = 0;
    f32(0x48DA4C) = 1000.0f;
    i32(0x48DA48) = 0;
    i32(0x48DA54) = 0x4003E0 /* "aspin.sfx" */;
    i32(0x48DA50) = 0x3F;
    i32(0x48DA58) = 0x4003F0 /* "There's a spin " */;
    i32(0x48DA60) = 0;
    f32(0x48DA5C) = 12.0f;
    f32(0x48DA68) = 1000.0f;
    i32(0x48DA64) = 0;
    i32(0x48DA6C) = 0x3E;
    i32(0x48DA70) = 0x400400 /* "awreck.sfx" */;
    i32(0x48DA74) = 0x400410 /* "There's a wreck " */;
    f32(0x48DA78) = 12.0f;
    i32(0x48DA7C) = 0;
    f32(0x48DA84) = 1000.0f;
    i32(0x48DA80) = 0;
    i32(0x48DA88) = 0x72;
    i32(0x48DA8C) = 0x400428 /* "turn1.sfx" */;
    i32(0x48DA90) = 0x400438 /* " in turn 1" */;
    i32(0x48DA98) = 0;
    i32(0x48DA9C) = 0;
    f32(0x48DAA0) = 1000.0f;
    i32(0x48DA94) = 0;
    i32(0x48DAA4) = 0x73;
    i32(0x48DAAC) = 0x400438 /* " in turn 1" */;
    i32(0x48DAA8) = 0x400448 /* "turn2.sfx" */;
    f32(0x48DABC) = 1000.0f;
    i32(0x48DAB4) = 0;
    i32(0x48DAB8) = 0;
    i32(0x48DAB0) = 0;
    i32(0x48DAC0) = 0x74;
    i32(0x48DAC4) = 0x400458 /* "turn3.sfx" */;
    i32(0x48DAC8) = 0x400438 /* " in turn 1" */;
    f32(0x48DAD8) = 1000.0f;
    i32(0x48DAD0) = 0;
    i32(0x48DAD4) = 0;
    i32(0x48DACC) = 0;
    i32(0x48DADC) = 0x75;
    i32(0x48DAE0) = 0x400468 /* "turn4.sfx" */;
    i32(0x48DAE4) = 0x400438 /* " in turn 1" */;
    f32(0x48DAF4) = 1000.0f;
    i32(0x48DAEC) = 0;
    i32(0x48DAF0) = 0;
    i32(0x48DAE8) = 0;
    i32(0x48DAF8) = 0x40;
    i32(0x48DAFC) = 0x400478 /* "prefuz1.sfx" */;
    i32(0x48DB00) = 0x400488 /* "*[Pre-spotter fuzz 1]" */;
    f32(0x48DB10) = 1000.0f;
    i32(0x48DB08) = 0;
    i32(0x48DB0C) = 0;
    i32(0x48DB04) = 0;
    i32(0x48DB1C) = 0x4004B0 /* "*[Pre-spotter fuzz 2]" */;
    i32(0x48DB14) = 0x41;
    i32(0x48DB18) = 0x4004A0 /* "prefuz2.sfx" */;
    i32(0x48DB24) = 0;
    f32(0x48DB2C) = 1000.0f;
    i32(0x48DB28) = 0;
    i32(0x48DB20) = 0;
    i32(0x48DB34) = 0x4004C8 /* "prefuz3.sfx" */;
    i32(0x48DB30) = 0x42;
    i32(0x48DB38) = 0x4004D8 /* "*[Pre-spotter fuzz 3]" */;
    f32(0x48DB48) = 1000.0f;
    i32(0x48DB40) = 0;
    i32(0x48DB44) = 0;
    i32(0x48DB3C) = 0;
    i32(0x48DB4C) = 0x43;
    i32(0x48DB50) = 0x4004F0 /* "postfuz1.sfx" */;
    i32(0x48DB54) = 0x400500 /* "*[Post-spotter fuzz 1]" */;
    f32(0x48DB64) = 1000.0f;
    i32(0x48DB5C) = 0;
    i32(0x48DB60) = 0;
    i32(0x48DB58) = 0;
    i32(0x48DB68) = 0x44;
    i32(0x48DB6C) = 0x400518 /* "postfuz2.sfx" */;
    i32(0x48DB70) = 0x400528 /* "*[Post-spotter fuzz 2]" */;
    f32(0x48DB80) = 1000.0f;
    i32(0x48DB78) = 0;
    i32(0x48DB7C) = 0;
    i32(0x48DB74) = 0;
    i32(0x48DB84) = 0x45;
    i32(0x48DB88) = 0x400540 /* "postfuz3.sfx" */;
    i32(0x48DB8C) = 0x400550 /* "*[Post-spotter fuzz 3]" */;
    f32(0x48DB9C) = 1000.0f;
    i32(0x48DB94) = 0;
    i32(0x48DB98) = 0;
    i32(0x48DB90) = 0;
    i32(0x48DBA0) = 0;
    i32(0x48DBA4) = 0;
    i32(0x48DBA8) = 0;
    f32(0x48DBB8) = 1000.0f;
    i32(0x48DBB0) = 0;
    i32(0x48DBB4) = 0;
    i32(0x48DBAC) = 0;
    call(f_003A5FD0, 0x1D7FD4, 0x48DBBC, 0, 0x1C);
    i32(0x48DBBC) = 0;
    call(f_003A5FD0, 0x1D7FEC, 0x48DBD8, 0, 0x1C);
    i32(0x48DBD8) = 0;
    call(f_003A5FD0, 0x1D8004, 0x48DBF4, 0, 0x1C);
    i32(0x48DBF4) = 0;
    call(f_003A5FD0, 0x1D801C, 0x48DC10, 0, 0x1C);
    i32(0x48DC10) = 0;
    call(f_003A5FD0, 0x1D8034, 0x48DC2C, 0, 0x1C);
    i32(0x48DC2C) = 0;
    call(f_003A5FD0, 0x1D804C, 0x48DC48, 0, 0x1C);
    i32(0x48DC48) = 0;
    call(f_003A5FD0, 0x1D8064, 0x48DC64, 0, 0x1C);
    i32(0x48DC64) = 0;
    call(f_003A5FD0, 0x1D807C, 0x48DC80, 0, 0x1C);
    i32(0x48DC80) = 0;
    call(f_003A5FD0, 0x1D8094, 0x48DC9C, 0, 0x1C);
    i32(0x48DC9C) = 0;
    call(f_003A5FD0, 0x1D80AC, 0x48DCB8, 0, 0x1C);
    i32(0x48DCB8) = 0;
    call(f_003A5FD0, 0x1D80C4, 0x48DCD4, 0, 0x1C);
    i32(0x48DCD4) = 0;
    call(f_003A5FD0, 0x1D80DC, 0x48DCF0, 0, 0x1C);
    i32(0x48DCF0) = 0;
    call(f_003A5FD0, 0x1D80F4, 0x48DD0C, 0, 0x1C);
    i32(0x48DD0C) = 0;
    call(f_003A5FD0, 0x1D810C, 0x48DD28, 0, 0x1C);
    i32(0x48DD28) = 0;
    call(f_003A5FD0, 0x1D8124, 0x48DD44, 0, 0x1C);
    i32(0x48DD44) = 0;
    call(f_003A5FD0, 0x1D813C, 0x48DD60, 0, 0x1C);
    i32(0x48DD60) = 0;
    call(f_003A5FD0, 0x1D8154, 0x48DD7C, 0, 0x1C);
    i32(0x48DD7C) = 0;
    call(f_003A5FD0, 0x1D816C, 0x48DD98, 0, 0x1C);
    i32(0x48DD98) = 0;
    call(f_003A5FD0, 0x1D8184, 0x48DDB4, 0, 0x1C);
    i32(0x48DDB4) = 0;
    call(f_003A5FD0, 0x1D819C, 0x48DDD0, 0, 0x1C);
    i32(0x48DDD0) = 0;
    call(f_003A5FD0, 0x1D81B4, 0x48DDEC, 0, 0x1C);
    i32(0x48DDEC) = 0;
    call(f_003A5FD0, 0x1D81CC, 0x48DE08, 0, 0x1C);
    i32(0x48DE08) = 0;
    call(f_003A5FD0, 0x1D81E4, 0x48DE24, 0, 0x1C);
    i32(0x48DE24) = 0;
    call(f_003A5FD0, 0x1D81FC, 0x48DE40, 0, 0x1C);
    i32(0x48DE40) = 0;
    call(f_003A5FD0, 0x1D8214, 0x48DE5C, 0, 0x1C);
    i32(0x48DE5C) = 0;
    call(f_003A5FD0, 0x1D822C, 0x48DE78, 0, 0x1C);
    i32(0x48DE78) = 0;
    call(f_003A5FD0, 0x1D8244, 0x48DE94, 0, 0x1C);
    i32(0x48DE94) = 0;
    call(f_003A5FD0, 0x1D825C, 0x48DEB0, 0, 0x1C);
    i32(0x48DEB0) = 0;
    call(f_003A5FD0, 0x1D8274, 0x48DECC, 0, 0x1C);
    i32(0x48DECC) = 0;
    call(f_003A5FD0, 0x1D828C, 0x48DEE8, 0, 0x1C);
    i32(0x48DEE8) = 0;
    call(f_003A5FD0, 0x1D82A4, 0x48DF04, 0, 0x1C);
    i32(0x48DF04) = 0;
    call(f_003A5FD0, 0x1D82BC, 0x48DF20, 0, 0x1C);
    i32(0x48DF20) = 0;
    call(f_003A5FD0, 0x1D82D4, 0x48DF3C, 0, 0x1C);
    i32(0x48DF3C) = 0;
    call(f_003A5FD0, 0x1D82EC, 0x48DF58, 0, 0x1C);
    i32(0x48DF58) = 0;
    call(f_003A5FD0, 0x1D8304, 0x48DF74, 0, 0x1C);
    i32(0x48DF74) = 0;
    call(f_003A5FD0, 0x1D831C, 0x48DF90, 0, 0x1C);
    i32(0x48DF90) = 0;
    call(f_003A5FD0, 0x1D8334, 0x48DFAC, 0, 0x1C);
    i32(0x48DFAC) = 0;
    call(f_003A5FD0, 0x1D834C, 0x48DFC8, 0, 0x1C);
    i32(0x48DFC8) = 0;
    call(f_003A5FD0, 0x1D8364, 0x48DFE4, 0, 0x1C);
    i32(0x48DFE4) = 0;
    call(f_003A5FD0, 0x1D837C, 0x48E000, 0, 0x1C);
    i32(0x48E000) = 0;
    call(f_003A5FD0, 0x1D8394, 0x48E01C, 0, 0x1C);
    i32(0x48E01C) = 0;
    call(f_003A5FD0, 0x1D83AC, 0x48E038, 0, 0x1C);
    i32(0x48E038) = 0;
    call(f_003A5FD0, 0x1D83C4, 0x48E054, 0, 0x1C);
    i32(0x48E054) = 0;
    call(f_003A5FD0, 0x1D83DC, 0x48E070, 0, 0x1C);
    i32(0x48E070) = 0;
    call(f_003A5FD0, 0x1D83F4, 0x48E08C, 0, 0x1C);
    i32(0x48E08C) = 0;
    call(f_003A5FD0, 0x1D840C, 0x48E0A8, 0, 0x1C);
    i32(0x48E0A8) = 0;
    call(f_003A5FD0, 0x1D8424, 0x48E0C4, 0, 0x1C);
    i32(0x48E0C4) = 0;
    call(f_003A5FD0, 0x1D843C, 0x48E0E0, 0, 0x1C);
    i32(0x48E0E0) = 0;
    call(f_003A5FD0, 0x1D8454, 0x48E0FC, 0, 0x1C);
    i32(0x48E0FC) = 0;
    call(f_003A5FD0, 0x1D846C, 0x48E118, 0, 0x1C);
    i32(0x48E118) = 0;
    call(f_003A5FD0, 0x1D8484, 0x48E134, 0, 0x1C);
    i32(0x48E134) = 0;
    call(f_003A5FD0, 0x1D849C, 0x48E150, 0, 0x1C);
    i32(0x48E150) = 0;
    call(f_003A5FD0, 0x1D84B4, 0x48E16C, 0, 0x1C);
    i32(0x48E16C) = 0;
    call(f_003A5FD0, 0x1D84CC, 0x48E188, 0, 0x1C);
    i32(0x48E188) = 0;
    call(f_003A5FD0, 0x1D84E4, 0x48E1A4, 0, 0x1C);
    i32(0x48E1A4) = 0;
    int32_t v848 = call(f_003A5FD0, 0x1D84FC, 0x48E1C0, 0, 0x1C);
    i32(0x48E1C0) = 0;
    return ret(v848);
}
DECOMP_PORT(001D7098, 0)

static void decomp_001D8530(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001D8530, 0)

static void decomp_001D8538(void) {
    return ret(0);
}
DECOMP_PORT(001D8538, 0)

static void decomp_001D8540(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001D8540, 0)

static void decomp_001D8548(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001D8548, kDiffNoResult)

static void decomp_001D8550(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001D8550, kDiffNoResult)

static void decomp_001D8558(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v36;
    int32_t v37;
    int32_t v41;
    int32_t v47;
    int32_t v18;
    int32_t v19;
    int32_t mode_state;
    int32_t v30;
    v18 = ((call(f_001767A8, 0x1D8588) >> 0xB) & 1) != 0 ? 2 : 1;
    v19 = call(f_00176768, 0x1D8598);
    if ((i32(v19 + 0x14) & 0x100) == 0) {
        v18 = 2;
    } else {
        mode_state = call(f_00176798, 0x1D85B4);
        v30 = mode_state == 0;
        v32 = i32(v19 + 0x24) == 4;
        v36 = call(f_00138938, 0x1D85CC) ^ 1;
        if (mode_state == 2) {
            v37 = self - 0x50;
            if (v32 == 0) goto L1D85E4;
        }
        v36 = 1;
        v37 = self - 0x50;
L1D85E4:
        if ((uint32_t)v37 < (uint32_t)7) {
            v41 = v37;
            if (v41 == 1) {
                if (v30 != 0) {
                    v18 = 0;
                    goto L1D8660;
                }
                if (mode_state != 1) goto L1D8660;
            } else {
                if (v41 == 3 || v41 == 6) {
                    v18 = 1;
                    goto L1D8660;
                }
                if (v41 == 4) {
                    v18 = v36 != 0 ? 0 : v18;
                    goto L1D8660;
                }
                if (v41 != 5) {
                    v47 = v30 != 0 ? 0 : v18;
                    if (mode_state == 1 || v32 != 0) v47 = 3;
                    v18 = (call(f_001767A8, 0x1D8654) & 0x400) != 0 ? 4 : v47;
                    goto L1D8660;
                }
            }
            v18 = 0;
        }
    }
L1D8660:
    if (call(f_00179888, 0x1D8668) != 0) v18 = (uint32_t)1 >= (uint32_t)(self - 0x50) ? 0 : v18;
    return ret(v18);
}
DECOMP_PORT(001D8558, 0)

static void decomp_001D86A8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r17 = f32(b + 4);
    int32_t v18 = i32(b);
    int32_t v19 = i32(v18 + 0x14);
    Num r20 = f32(v18);
    f32(frame.sp) = r20 + (f32(v19) - r20) * r17;
    Num r25 = f32(v18 + 4);
    f32(frame.sp + 4) = r25 + (f32(v19 + 4) - r25) * r17;
    Num r30 = f32(v18 + 8);
    Num r34 = r30 + (f32(v19 + 8) - r30) * r17;
    f32(frame.sp + 0x10) = r34;
    Num r35 = f32(v18 + 0xC);
    Num r43 = r35 + (f32(v19 + 0xC) - r35) * r17;
    Num r46 = rsqrt(1.0f, r34 * r34 + r43 * r43);
    f32(frame.sp + 0x14) = r43 * r46;
    f32(frame.sp + 0x10) = r34 * r46;
    u64(frame.sp + 0x20) = u64(frame.sp + 0x10);
    Num r51 = f32(frame.sp + 0x24);
    Num r52 = -f32(frame.sp + 0x20);
    Num r56 = f32(frame.sp + 0x10);
    f32(frame.sp + 0x20) = r51;
    f32(frame.sp + 0x24) = r52;
    f32(frame.sp) = f32(frame.sp) + r51 * x0;
    f32(frame.sp + 4) = f32(frame.sp + 4) + r52 * x0;
    Num r62 = call_f(f_0039BB28, 0x1D87B8, x1);
    Num r67 = call_f(f_0039BD68, 0x1D87C4, x1);
    Num r68 = f32(frame.sp + 0x14);
    f32(frame.sp + 0x14) = r56 * r67 + r68 * r62;
    f32(frame.sp + 0x10) = f32(frame.sp + 0x10) * r62 - r68 * r67;
    call(f_001D8F58, 0x1D87FC, self, frame.sp, frame.sp + 0x10);
    int32_t v82 = i32(b);
    i32(self + 0x3C) = v82;
    return ret(v82);
}
DECOMP_PORT(001D86A8, 0)

static void decomp_001D8828(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r64;
    Num r129;
    Num r66;
    int32_t v17;
    Num r82;
    int32_t v83;
    int32_t v20;
    int32_t v21;
    int32_t v84;
    int32_t v25;
    int32_t v89;
    int32_t i;
    int32_t v93;
    int32_t v94;
    Num r126;
    int32_t v102;
    Num r110;
    Num r52;
    Num r53;
    Num r54;
    Num r120;
    Num r57;
    Num r58;
    Num r60;
    Num r61;
    Num r62;
    Num r127;
    v17 = call(f_00178DB0, 0x1D8864);
    v20 = i32(v17 + 0x2C);
    v21 = i32(v20 + 0x24);
    if (v21 == 0) v21 = i32(v20 + 0x20);
    v25 = call(f_001120D8, 0x1D8884, 0x400590 /* "info" */, 0);
    if (call_at(i32(i32(v25) + 0xC), 0x1D88A4, v25, 0x400598 /* "house_car_frame64" */) == 0) {
        u64(frame.sp) = u64(v21);
    } else {
        call_at(i32(i32(v25) + 0x44), 0x1D88C4, frame.sp + 0x10, v25, 0x400598 /* "house_car_frame64" */);
        f32(frame.sp) = f32(frame.sp + 0x34);
        f32(frame.sp + 4) = f32(frame.sp + 0x3C);
    }
    r52 = 0.0f;
    r53 = f32(frame.sp + 4);
    r54 = f32(frame.sp);
    r57 = f32(v21);
    for (;;) {
        r58 = r54 - r57;
        f32(frame.sp + 0x10) = r58;
        r60 = r53 - f32(v21 + 4);
        f32(frame.sp + 0x14) = r60;
        r61 = f32(v21 + 8);
        r62 = f32(v21 + 0xC);
        r64 = r58 * r61 + r60 * r62;
        r66 = f32(v21 + 0x28);
        if (0.0f < r64) {
            if (!(r64 < f32(v21 + 0x18))) {
                v21 = i32(v21 + 0x14);
                goto L1D8978;
            }
            if (abs(r60 * r61 + -r58 * r62) < r66) {
                r52 = r64;
                i32(self + 0x3C) = v21;
                break;
            }
        }
        v21 = i32(v21 + 0x14);
L1D8978:
        if (u8(v21 + 0x34) == 0) break;
        r57 = f32(v21);
    }
    if (b != call(f_00174238, 0x1D898C)) {
        v83 = -1;
        v84 = call(f_0013D460, 0x1D89B4);
        v89 = call(f_00213238, 0x1D89C0, b);
        i = 0;
        v93 = i32(v89 + 0x11C);
        v94 = call(f_0013D460, 0x1D89CC);
        for (;;) {
            if (i >= v94) break;
            v102 = call(f_0012A2D8, 0x1D89F4, i);
            if (i32(v102 + 4) == v93) {
                v83 = i;
                break;
            }
            ++i;
        }
        r110 = f32(v21 + 0x28);
        r120 = -r110 * 0.5f;
        r82 = r120 + (r110 * 0.5f - r120) * max(0.0f, min((to_float(v83) - -1.0f) / (to_float(v84) - -1.0f), 1.0f));
    } else {
        r82 = -4.0f;
        r52 += call_f(f_00174228, 0x1D899C);
    }
    r126 = f32(v21 + 0x18);
    r127 = 0.0f;
    r129 = r126;
    if (r126 < r52) {
        for (;;) {
            r127 += r129;
            v21 = i32(v21 + 0x14);
            r126 = f32(v21 + 0x18);
            r129 = r126;
            if (!(r127 + r126 < r52)) break;
        }
    }
    i32(frame.sp + 0x10) = v21;
    i32(frame.sp + 0x18) = 0;
    f32(frame.sp + 0x14) = (r52 - r127) / r126;
    return ret(call(f_001D86A8, 0x1D8AC4, self, frame.sp + 0x10, r82, Num(0.0f)));
}
DECOMP_PORT(001D8828, kDiffNoResult)

static void decomp_001D8AF8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r139;
    int32_t v141;
    int32_t v21;
    int32_t v24;
    int32_t v27;
    int32_t contest_car;
    int32_t v35;
    int32_t v41;
    int32_t v42;
    Num r54;
    int32_t v55;
    int32_t v65;
    int32_t v66;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    Num r80;
    int32_t v81;
    int32_t v93;
    Num r99;
    Num r104;
    Num r111;
    int32_t v112;
    v21 = call(f_00176768, 0x1D8B40);
    v24 = i32(v21 + 0x14);
    v27 = (v24 >> 0x10) & 1;
    contest_car = call(f_001BBED0, 0x1D8B54, b);
    v35 = call_at(i32(i32(contest_car) + 0x18), 0x1D8B68, contest_car);
    v41 = c == 0x54;
    v42 = v41 != 0 ? -1 : b;
    r54 = call_f(f_0013EA08, 0x1D8B80) + 5.334f + 0.61f;
    v55 = call(f_0013ABF0, 0x1D8BAC, v35);
    if (v41 == 0 && c != 0x53) {
        v65 = v42;
        if (c != 0x56) {
            v66 = v24 >> 0x11;
            if (((v24 >> 8) & 1) == 0) goto L1D8BF0;
            v65 = call(f_001BC310, 0x1D8BE0, v42);
        }
    } else {
        v65 = v42;
    }
    v66 = v24 >> 0x11;
L1D8BF0:
    v71 = 1;
    v72 = v66 & 1;
    if (v41 == 0) {
        v71 = 2;
        if (v72 == 0) {
            v73 = v71 * 4;
            if (v27 != 0) goto L1D8C1C;
            v71 = ((v65 ^ 1) & 1) != 0 ? 0 : v71;
        }
    }
    v73 = v71 * 4;
L1D8C1C:
    r80 = f32(v73 + v55);
    v81 = 0;
    if (((call(f_001767A8, 0x1D8C38) >> 0xB) & 1) != 0 && i32(i32(v35 + 0x2C) + 0x24) != 0) {
        if (v27 == 0) {
            v81 = 1;
        } else if (call(f_00138728, 0x1D8C68, v42) == 0) v81 = 1;
    }
    if (v41 != 0) {
        r99 = -2.667f + (r54 + r54);
    } else {
        v93 = v65;
        if (v72 == 0) v93 = (v93 + (int32_t)((uint32_t)v93 >> 0x1F)) >> 1;
        r99 = -2.667f - to_float(v93) * r54;
    }
    if (v81 == 0) {
        r104 = call_f(f_00138178, 0x1D8CD0, Num(-1.0f)) + r99;
    } else {
        r104 = call_f(f_001385B0, 0x1D8CB8) + r99;
    }
    r111 = 0.0f;
    v112 = (v24 >> 0x15) & 1;
    if (v112 != 0) r111 = 3.1415927f;
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = 0x2710;
    i32(frame.sp + 4) = 0;
    if (v81 == 0) {
        call(f_0013A950, 0x1D8D24, frame.sp + 0x10, v35, r104);
    } else {
        call(f_0013B7C0, 0x1D8D10, frame.sp + 0x10, v35, r104);
    }
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    call(f_001D86A8, 0x1D8D50, self, frame.sp, r80, r111);
    if (i32(self + 0x44) != 1) {
        i32(self + 0x30) = 0;
    } else {
        if (v112 == 0) {
            r139 = call_f(f_00138C60, 0x1D8D70);
            v141 = self + 0x18;
            f32(self + 0x30) = f32(self + 0x18) * r139;
            f32(self + 0x34) = f32(v141 + 4) * r139;
            f32(self + 0x38) = f32(v141 + 8) * r139;
            return ret(v141);
        }
        i32(self + 0x30) = 0;
    }
    v141 = self + 0x30;
    i32(v141 + 8) = 0;
    i32(v141 + 4) = 0;
    return ret(v141);
}
DECOMP_PORT(001D8AF8, kDiffNoResult)

static void decomp_001D8DE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v4;
    Num r6 = f32(c + 4);
    Num r7 = f32(c);
    i32(frame.sp + 0x14) = 0;
    Num r8 = f32(frame.sp + 4);
    Num r9 = f32(frame.sp + 8);
    Num r10 = f32(frame.sp + 0x14);
    Num r11 = f32(frame.sp);
    f32(frame.sp + 0x10) = r7;
    f32(frame.sp + 0x20) = r8 * r6 - r9 * r10;
    f32(frame.sp + 0x24) = r9 * r7 - r11 * r6;
    f32(frame.sp + 0x28) = r11 * r10 - r8 * r7;
    Num r21 = f32(frame.sp + 0x24);
    Num r22 = f32(frame.sp + 0x28);
    Num r23 = f32(frame.sp + 0x20);
    f32(frame.sp + 0x10) = r21 * r9 - r22 * r8;
    f32(frame.sp + 0x14) = r22 * r11 - r23 * r9;
    f32(frame.sp + 0x18) = r6;
    f32(frame.sp + 0x18) = r23 * r8 - r21 * r11;
    Num r35 = rsqrt(1.0f, r23 * r23 + r21 * r21 + r22 * r22);
    Num r36 = f32(frame.sp + 0x10);
    Num r38 = f32(frame.sp + 0x18);
    Num r40 = f32(frame.sp + 0x14);
    f32(frame.sp + 0x28) = r22 * r35;
    Num r45 = rsqrt(1.0f, r36 * r36 + r40 * r40 + r38 * r38);
    f32(frame.sp + 0x20) = r23 * r35;
    Num r46 = rsqrt(1.0f, r11 * r11 + r8 * r8 + r9 * r9);
    f32(frame.sp + 0x24) = r21 * r35;
    f32(frame.sp + 0x18) = r38 * r45;
    f32(frame.sp + 8) = r9 * r46;
    f32(frame.sp) = r11 * r46;
    f32(frame.sp + 4) = r8 * r46;
    f32(frame.sp + 0x10) = r36 * r45;
    f32(frame.sp + 0x14) = r40 * r45;
    uint64_t v53 = u64(frame.sp + 0x20);
    int32_t v54 = i32(frame.sp + 0x28);
    u64(self) = v53;
    i32(self + 8) = v54;
    int32_t v57 = i32(frame.sp + 8);
    u64(self + 0xC) = u64(frame.sp);
    i32(self + 0x14) = v57;
    int32_t v59 = i32(frame.sp + 0x18);
    u64(self + 0x18) = u64(frame.sp + 0x10);
    i32(self + 0x20) = v59;
    return ret(v53);
}
DECOMP_PORT(001D8DE8, kDiffNoResult)

// TerrainSnapTransformToGround
static void decomp_001D8F58(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp + 0xB4) = self + 0x30;
    call(f_002277D8, 0x1D8FA4, 1);
    Num r24 = f32(b + 4);
    Num r26 = f32(b);
    f32(frame.sp + 0x24) = r26;
    f32(frame.sp + 0x2C) = r24;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x34) = 1.0f;
    Num r31 = f32(c);
    Num r32 = f32(c + 4);
    i32(frame.sp + 0x38) = 0;
    u64(frame.sp + 0x70) = u64(c);
    Num r37 = f32(frame.sp + 0x70);
    Num r40 = f32(frame.sp + 0x74);
    Num r41 = -r37;
    f32(frame.sp + 0x70) = r40;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x50) = 0;
    f32(frame.sp + 0x74) = r41;
    i32(frame.sp + 0x5C) = 0;
    int32_t i = 0;
    Num r51 = r24 + r32 * 0.5f + r41 * 0.5f;
    Num r52 = r26 + r31 * 0.5f + r40 * 0.5f;
    Num r54 = r51 + r37;
    f32(frame.sp + 0x54) = r51;
    Num r55 = r52 - r40;
    f32(frame.sp + 0x4C) = r52;
    f32(frame.sp + 0x60) = r54;
    f32(frame.sp + 0x58) = r55;
    f32(frame.sp + 0x40) = r26 + r31 * -0.5f;
    f32(frame.sp + 0x48) = r24 + r32 * -0.5f;
    f32(frame.sp + 0x80) = r55;
    f32(frame.sp + 0x84) = r54;
    call(f_00212778, 0x1D9088, self + 0x40);
    int32_t v61 = frame.sp + 0x40;
    int32_t v63 = self + 0x40;
    for (;;) {
        int32_t v65 = call(f_00212600, 0x1D90A8, v63, v61);
        v61 += 0xC;
        if (v65 == 0) {
            call(f_00212778, 0x1D9174, self + 0x40);
            call(f_00212500, 0x1D9188, self + 0x40, frame.sp + 0x24, frame.sp + 0x30, frame.sp + 0xB0);
            break;
        }
        ++i;
        v63 = self + 0x40;
        if (i >= 3) {
            call(f_00212500, 0x1D90CC, self + 0x40, frame.sp + 0x24, frame.sp + 0x30, frame.sp + 0xB0);
            Num r78 = f32(frame.sp + 0x40);
            Num r79 = f32(frame.sp + 0x44);
            Num r80 = f32(frame.sp + 0x48);
            Num r84 = f32(frame.sp + 0x4C) - r78;
            Num r86 = f32(frame.sp + 0x50) - r79;
            Num r88 = f32(frame.sp + 0x54) - r80;
            Num r90 = f32(frame.sp + 0x58) - r78;
            Num r91 = f32(frame.sp + 0x5C) - r79;
            Num r94 = f32(frame.sp + 0x60) - r80;
            Num r96 = r90 * r86 - r91 * r84;
            Num r98 = r94 * r84 - r90 * r88;
            Num r100 = r91 * r88 - r94 * r86;
            f32(frame.sp + 0x90) = r84;
            Num r104 = rsqrt(1.0f, r100 * r100 + r98 * r98 + r96 * r96);
            f32(frame.sp + 0x94) = r86;
            f32(frame.sp + 0x98) = r88;
            f32(frame.sp + 0xA0) = r90;
            f32(frame.sp + 0xA4) = r91;
            f32(frame.sp + 0x38) = r96 * r104;
            f32(frame.sp + 0x30) = r100 * r104;
            f32(frame.sp + 0x34) = r98 * r104;
            f32(frame.sp + 0xA8) = r94;
            break;
        }
    }
    call(f_001D8DE8, 0x1D9198, frame.sp, frame.sp + 0x30, c);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0xC) * 0.37780002f;
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x10) * 0.37780002f;
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x14) * 0.37780002f;
    uint64_t v142 = u64(frame.sp + 8);
    uint64_t v143 = u64(frame.sp + 0x10);
    uint64_t v144 = u64(frame.sp + 0x18);
    u64(self) = u64(frame.sp);
    u64(self + 8) = v142;
    u64(self + 0x10) = v143;
    u64(self + 0x18) = v144;
    uint64_t v146 = u64(frame.sp + 0x28);
    u64(self + 0x20) = u64(frame.sp + 0x20);
    u64(self + 0x28) = v146;
    i32(self + 0x30) = 0;
    int32_t v147 = i32(frame.sp + 0xB4);
    i32(self + 0x3C) = 0;
    i32(v147 + 8) = 0;
    i32(v147 + 4) = 0;
    return ret(call(f_002277D8, 0x1D925C, 0));
}
DECOMP_PORT(001D8F58, kDiffNoResult)
