// Tests of the developers, and pictures cut down to few colours.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00115AD0(void), f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_001766E8(void), f_00178DB0(void), f_001D40C0(void);
void f_001D95D0(void), f_002082C0(void), f_002088B8(void), f_00208A50(void), f_002096C0(void), f_002A0F40(void), f_002A0F88(void);
void f_002A0FB0(void), f_002A1108(void), f_00331E48(void), f_0034CBE8(void), f_0034CE78(void), f_0034DEC0(void), f_00353920(void);
void f_00353948(void), f_00357B58(void), f_003A3CC8(void), f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003AB680(void);
}

using namespace decomp_lang;

static void decomp_00208230(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_0034CE78, 0x208244, 0x4059A0 /* "sphere.mod" */);
    i32(0x3D192C) = v5;
    call(f_0034CBE8, 0x20826C, v5, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
    f32(0x3D1930) = abs(f32(frame.sp + 0x10) - f32(frame.sp + 4)) * 0.5f;
    return ret(0x3D0000);
}
DECOMP_PORT(00208230, kDiffNoResult)

static void decomp_002082A0(void) {
    const int32_t self = arg(0);
    return ret(((int32_t)((uint32_t)self >> 1) & 0x7F7F7F) | (self & (int32_t)0xFF000000u));
}
DECOMP_PORT(002082A0, 0)

static void decomp_002082C0(void) {
    Frame frame(0xC0);
    int32_t v71;
    int32_t v11 = call(f_00178DB0, 0x2082EC);
    call(f_00115AD0, 0x2082FC, 0x13, -1);
    int32_t v20 = i32(0x3D1960);
    if (v20 >= 0x40) {
        v71 = 0x41;
    } else {
        Num r28 = f32(i32(v11 + 0x2C) + 0xC);
        Num r32 = to_float(v20) * r28 * 0.015625f;
        uint64_t v34 = call_wide(f_003A3CC8, 0x208340, r32);
        uint64_t v39 = call_wide(f_003A3CC8, 0x20834C, r28);
        call(f_00331E48, 0x208364, 0x405B00 /* "test %d of %d from lon %8.1f / %.1f" */, v20 + 1, 0x40, v34, v39);
        i16(frame.sp + 0x40) = -1;
        call(f_001D95D0, 0x208380, frame.sp, v11, Num(0.0f), r32);
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + 1.5f;
        call(f_001D40C0, 0x2083AC, frame.sp, 0, Num(1.4398968f));
        v71 = i32(0x3D1960) + 1;
    }
    i32(0x3D1960) = v71;
    return ret(v71);
}
DECOMP_PORT(002082C0, 0)

static void decomp_002083E8(void) {
    Frame frame(0x90);
    call(f_002A1108, 0x208408);
    call(f_002A0FB0, 0x208420, 0xA, 0xA, 0xE6, 0x54, (int32_t)0x80000000u);
    uint64_t v23 = call_wide(f_003A3CC8, 0x208434, Num(f32(0x3D1964)));
    call(f_003A7068, 0x208444, frame.sp, 0x405B28 /* "LOD Factor:  %4.1f" */, v23);
    call(f_002A0F88, 0x20845C, 0xF, 0xF, frame.sp, -1);
    call(f_002A0F88, 0x208478, 0xF, 0x1B, 0x405B40 /* "[=down ]=up '=1.0" */, -1);
    call(f_003A7068, 0x208498, frame.sp, 0x405B58 /* "Car:%2d:%s" */, i32(0x3D1968), i32(0x3D1970));
    call(f_002A0F88, 0x2084B0, 0xA, 0x27, frame.sp, -1);
    call(f_003A7068, 0x2084D0, frame.sp, 0x405B68 /* "Wheel:%2d:%s" */, i32(0x3D196C), i32(0x3D1974));
    call(f_002A0F88, 0x2084E8, 0xA, 0x33, frame.sp, -1);
    call(f_002A0F88, 0x208510, 0xA, 0x3F, 0x405B78 /* "WIRE" */, i32(0x3D1988) == 0 ? (int32_t)0xFF202020u : (int32_t)0xFF2DC82Du);
    if (call(f_00353948, 0x208518) != 0) {
        if (call(f_00353920, 0x208548) == 0) call(f_002A0F88, 0x20856C, 0x32, 0x3F, 0x405B90 /* "CACHING" */, (int32_t)0xFF2DC82Du);
    } else {
        call(f_002A0F88, 0x208538, 0x32, 0x3F, 0x405B80 /* "NO CACHE" */, (int32_t)0xFF2D2DC8u);
    }
    int32_t v123 = i32(0x3D19D0);
    if (v123 != 0) call(f_002A0F88, 0x20858C, 0x96, 0x3F, v123, (int32_t)0xFF2DC82Du);
    if (i32(0x3D1984) != 0) {
        int32_t v138 = 0x64;
        call(f_002A0FB0, 0x2085B4, 0x14, 0x64, 0x140, 0x70, 0x60000000);
        int32_t i = 0;
        if (i32(0x3D1A58) > 0) {
            for (;;) {
                ++i;
                call(f_002A0F88, 0x2085EC, 0x14, v138, 0x3D19D8, -1);
                v138 -= 0xC;
                if (i >= i32(0x3D1A58)) break;
            }
        }
    }
    return ret(call(f_002A0F40, 0x208604));
}
DECOMP_PORT(002083E8, 0)

static void decomp_00208620(void) {
    Frame frame(0x10);
    if (i32(0x3D1988) != 0) call(f_0034DEC0, 0x20863C, 0x20);
    if (i32(0x3D1960) == 0x41) return ret(0x3D0000);
    return tail(frame, f_002082C0);
}
DECOMP_PORT(00208620, 0)

static void decomp_00208660(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    if ((uint32_t)((self & 0xFFFF) - 9) < (uint32_t)0x6F) {
        if ((self & 0xFFFF) == 0x27) {
            f32(0x3D1964) = 1.0f;
        } else if ((self & 0xFFFF) == 0x45) {
            i32(0x3D1978) = i32(0x3D1978) ^ 1;
        } else if ((self & 0xFFFF) == 0x5B) {
            f32(0x3D1964) = f32(0x3D1964) - 0.2f;
        } else if ((self & 0xFFFF) == 0x5D) {
            f32(0x3D1964) = f32(0x3D1964) + 0.2f;
        } else if ((self & 0xFFFF) == 0x63) {
            i32(0x3D1980) = i32(0x3D1980) ^ 1;
        } else if ((self & 0xFFFF) == 0x64) {
            i32(0x3D197C) = 1;
        } else if ((self & 0xFFFF) == 0x6C) {
            i32(0x3D1984) = i32(0x3D1984) ^ 1;
        } else if ((self & 0xFFFF) == 0x6E) {
            i32(0x3D19D4) = i32(0x3D19D4) ^ 1;
        } else if ((self & 0xFFFF) == 0x74) {
            if (call(f_001766E8, 0x20869C) == 0) {
                call(f_00331E48, 0x2086C8, 0x405BA0 /* "physics must be paused to perform dma test." */);
            } else if (i32(0x3D1960) != 0x41) {
                i32(0x3D1960) = 0x41;
            } else {
                i32(0x3D1960) = 0;
            }
        } else if ((self & 0xFFFF) == 0x77) i32(0x3D1988) = i32(0x3D1988) ^ 1;
    }
    Num r54 = f32(0x3D1964);
    if (20.0f < r54) {
        f32(0x3D1964) = 20.0f;
        r54 = 20.0f;
    }
    if (r54 < 0.2f) f32(0x3D1964) = 0.2f;
    return ret_f(r54, 0);
}
DECOMP_PORT(00208660, kDiffFloatRet)

static void decomp_00208808(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    u64(frame.sp + 0x68) = b;
    u64(frame.sp + 0x70) = c;
    int32_t v11 = i32(0x3D1A5C);
    u64(frame.sp + 0x78) = d;
    u64(frame.sp + 0x80) = e;
    u64(frame.sp + 0x88) = f;
    u64(frame.sp + 0x90) = g;
    u64(frame.sp + 0x98) = h;
    call(f_003AB680, 0x208850, v11 * 0x80 + 0x3D19D8, self, frame.sp + 0x68);
    int32_t v22 = i32(0x3D1A58);
    i32(0x3D1A5C) = 0;
    int32_t v27 = 1 < v22 + 1;
    i32(0x3D1A58) = v27 == 0 ? v22 + 1 : 1;
    return ret(v27);
}
DECOMP_PORT(00208808, 0)

static void decomp_00208880(void) {
    Frame frame(0x10);
    call(f_00119290, 0x208894, 0x495198);
    i32(0x495194) = (int32_t)0xFFFF0000u;
    i32(0x495190) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(00208880, 0)

static void decomp_002088B8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v24;
    int32_t v48;
    int32_t i = 0;
    int32_t j = 0;
    int32_t k = 0;
    int32_t v22 = u8(self * 4 + b + d - 4);
    if (c <= 0) {
        v24 = 0;
        v48 = self - 1 < i;
    } else {
        v24 = 0;
        int32_t v25 = 0;
        for (;;) {
            int32_t v26 = v25 + b;
            int32_t v28 = u8(v26 + d);
            if (v22 >= v28) {
                if (v28 >= v22) {
                    ++j;
                } else {
                    int32_t v39 = i * 4;
                    if (j != 0) {
                        i32(frame.sp) = i32(v26);
                        int32_t v41 = v39 + b;
                        i32(v26) = i32(v41);
                        i32(v41) = i32(frame.sp);
                    }
                    ++i;
                }
                v24 = i + j;
            } else {
                int32_t v32 = c - 1 - k;
                ++k;
                int32_t v34 = v32 * 4 + b;
                i32(frame.sp) = i32(v34);
                i32(v34) = i32(v26);
                i32(v26) = i32(frame.sp);
            }
            v25 = v24 * 4;
            if (i + k + j >= c) {
                v48 = self - 1 < i;
                break;
            }
        }
    }
    if (v48 != 0) call(f_002088B8, 0x2089F8, self, b, i, d);
    int32_t v56 = self - 1 < v24;
    if (v56 == 0) v56 = call(f_002088B8, 0x208A28, self - v24, b + i * 4 + j * 4, k, d);
    return ret(v56);
}
DECOMP_PORT(002088B8, kDiffNoResult)

static void decomp_00208A50(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v256;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v32;
    int32_t v36;
    int32_t v42;
    int32_t v45;
    int32_t v46;
    int32_t v51;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v63;
    int32_t v67;
    int32_t v68;
    int32_t v69;
    int32_t v74;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v83;
    int32_t v89;
    int32_t v90;
    int32_t v97;
    int32_t v98;
    int32_t v105;
    int32_t v106;
    int32_t v108;
    int32_t v110;
    int32_t v111;
    int32_t v112;
    int32_t i;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v117;
    int32_t v118;
    int32_t v120;
    int32_t v125;
    int32_t v126;
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v132;
    int32_t v133;
    int32_t v138;
    int32_t v151;
    int32_t v154;
    int32_t v155;
    int32_t v156;
    int32_t v169;
    int32_t v171;
    int32_t v175;
    int32_t j;
    int32_t v177;
    int32_t v178;
    int32_t v179;
    int32_t v180;
    int32_t v182;
    int32_t v187;
    int32_t v188;
    int32_t v189;
    int32_t v190;
    int32_t v191;
    int32_t v193;
    int32_t v194;
    int32_t v199;
    int32_t v213;
    int32_t v214;
    int32_t v218;
    int32_t v220;
    int32_t v224;
    int32_t v226;
    int32_t v238;
    int32_t v243;
    int32_t v248;
    if (b != 0xFF) {
        v19 = 0;
        v20 = 0;
        v21 = 0;
        v22 = 0;
        if (b > 0) {
            v24 = v21 * 0x20;
            for (;;) {
                v25 = v21 + 1;
                v26 = v24 + self;
                v27 = u8(v26 + 0x14);
                if (v19 < v27) {
                    if (i32(v26 + 4) < 3) {
                        v32 = u8(v26 + 0x15);
                        goto L208AF4;
                    }
                    v19 = v27;
                    v22 = 0;
                    v20 = v21;
                }
                v32 = u8(v26 + 0x15);
L208AF4:
                if (v19 >= v32) {
                    v36 = u8(v26 + 0x16);
                } else if (i32(v26 + 4) < 3) {
                    v36 = u8(v26 + 0x16);
                } else {
                    v19 = v32;
                    v22 = 1;
                    v20 = v21;
                    v36 = u8(v26 + 0x16);
                }
                if (v19 >= v36) {
                    v21 = v25;
                } else if (i32(v26 + 4) < 3) {
                    v21 = v25;
                } else {
                    v20 = v21;
                    v19 = v36;
                    v22 = 2;
                    v21 = v25;
                }
                v24 = v21 * 0x20;
                if (v21 >= b) break;
            }
        }
        v42 = v20 * 0x20;
        if (v19 != 0) {
            v45 = v42 + self;
            v46 = i32(v45 + 4);
            v51 = (v46 + (int32_t)((uint32_t)(v46 + 1) >> 0x1F) + 1) >> 1;
            call(f_002088B8, 0x208BA4, v51, i32(v45), v46, v22);
            v56 = i32(v45 + 4);
            v57 = v51 * 4;
            v58 = i32(v45);
            v63 = v57 + v58;
            v67 = u8(v63 + v22 - 4);
            v68 = ((v56 + (int32_t)((uint32_t)v56 >> 0x1F)) >> 1) * 4 + v58;
            v69 = u8(v45 + v22 + 8);
            i8(frame.sp) = u8(v68);
            v74 = v67 == v69 ? v67 + 1 : v67;
            i8(frame.sp + 1) = u8(v68 + 1);
            i8(frame.sp + 2) = u8(v68 + 2);
            i8(frame.sp + v22) = v74;
            v79 = b * 0x20;
            if (u8(v63 + v22) >= v74) {
                v80 = v74 - 1;
                if (v51 > 0) {
                    v82 = b + 1;
                    v83 = v42 + self;
                    for (;;) {
                        --v51;
                        v57 = v51 * 4;
                        v89 = v42 + self;
                        if (u8(v57 + i32(v83) + v22) < v74) goto L208C74;
                        v83 = v42 + self;
                        if (v51 <= 0) {
                            v90 = i32(v89 + 4);
                            goto L208C78;
                        }
                    }
                }
            }
            v80 = v74 - 1;
            v82 = b + 1;
            v89 = v42 + self;
L208C74:
            v90 = i32(v89 + 4);
L208C78:
            if (v51 >= v90) {
                v105 = v42 + self;
            } else {
                v97 = v90;
                if (u8(v57 + i32(v89) + v22) < v74) {
                    v98 = v57;
                    ++v51;
                    for (;;) {
                        v98 += 4;
                        if (v51 >= v97) {
                            v57 = v51 * 4;
                            break;
                        }
                        v57 = v98;
                        if (u8(v57 + i32(v89) + v22) >= v74) {
                            v105 = v42 + self;
                            goto L208CE4;
                        }
                        ++v51;
                    }
                }
                v105 = v42 + self;
            }
L208CE4:
            v106 = v79 + self;
            v108 = 0;
            v110 = i32(v105 + 4) - v51;
            v111 = i32(v105) + v57;
            i32(v106 + 4) = v110;
            i32(v106) = v111;
            if (v110 != 0) {
                v112 = v79 + self;
                for (;;) {
                    i = 0;
                    v114 = i32(v112 + 4);
                    v115 = 0;
                    v116 = i32(v112);
                    if (v114 <= 0) {
                        v117 = v108 + 1;
                        v125 = v79 + self;
                    } else {
                        v117 = v108 + 1;
                        v118 = i * 4;
                        for (;;) {
                            v120 = v118 + v116 + v108;
                            if ((uint32_t)v115 < (uint32_t)u8(v120)) v115 = u8(v120);
                            ++i;
                            v118 = i * 4;
                            if (i >= v114) {
                                v125 = v79 + self;
                                break;
                            }
                        }
                    }
                    v126 = 0xFF;
                    i8(v125 + v108 + 0xB) = v115;
                    v128 = i32(v125 + 4);
                    v129 = i32(v125);
                    if (v128 > 0) {
                        v130 = v128;
                        v132 = (0 - v130) & 3;
                        v133 = v129 + v108;
                        if (v132 != 0) {
                            if (v132 < 3) {
                                v138 = u8(v133);
                                if (v132 < 2) {
                                    if ((uint32_t)v138 < (uint32_t)0xFF) v126 = u8(v133);
                                    v133 += 4;
                                    --v130;
                                    v138 = u8(v133);
                                }
                                if ((uint32_t)v138 < (uint32_t)v126) v126 = u8(v133);
                                v133 += 4;
                                --v130;
                            }
                            if ((uint32_t)u8(v133) < (uint32_t)v126) v126 = u8(v133);
                            --v130;
                            v133 += 4;
                            if (v130 == 0) goto L208E44;
                        }
                        for (;;) {
                            if ((uint32_t)u8(v133) < (uint32_t)v126) v126 = u8(v133);
                            if ((uint32_t)u8(v133 + 4) < (uint32_t)v126) v126 = u8(v133 + 4);
                            if ((uint32_t)u8(v133 + 8) < (uint32_t)v126) v126 = u8(v133 + 8);
                            if ((uint32_t)u8(v133 + 0xC) < (uint32_t)v126) v126 = u8(v133 + 0xC);
                            v130 -= 4;
                            v133 += 0x10;
                            if (v130 == 0) break;
                        }
                    }
L208E44:
                    v151 = v79 + self;
                    v154 = v42 + self + v108;
                    v155 = v151 + v108 + 8;
                    v156 = v151 + v108;
                    i8(v155) = v126;
                    v108 = v117;
                    i8(v156 + 0x11) = u8(v154 + 0x11);
                    i8(v156 + 0xE) = u8(v154 + 0xE);
                    i8(v156 + 0x14) = u8(v156 + 0xB) - u8(v155);
                    if (v108 >= 3) break;
                    v112 = v79 + self;
                    if (i32(v151 + 4) == 0) {
                        i8(v151 + 0x16) = 0;
                        i8(v151 + 0x14) = 0;
                        i8(v151 + 0x15) = 0;
                        break;
                    }
                }
            } else {
                i8(v106 + 0x16) = 0;
                i8(v106 + 0x14) = 0;
                i8(v106 + 0x15) = 0;
            }
            v169 = v42 + self;
            i32(v169 + 4) = v51;
            if (v51 <= 0) {
                i8(v169 + v22 + 0x14) = 0;
                v218 = v42 + self;
            } else {
                v171 = 0;
                for (;;) {
                    v175 = i32(v169 + 4);
                    j = 0;
                    v177 = i32(v169);
                    v178 = 0;
                    if (v175 <= 0) {
                        v179 = v171 + 1;
                        v187 = v169 + v171 + 0xB;
                    } else {
                        v179 = v171 + 1;
                        v180 = j * 4;
                        for (;;) {
                            v182 = v180 + v177 + v171;
                            if ((uint32_t)v178 < (uint32_t)u8(v182)) v178 = u8(v182);
                            ++j;
                            v180 = j * 4;
                            if (j >= v175) {
                                v187 = v169 + v171 + 0xB;
                                break;
                            }
                        }
                    }
                    v188 = 0xFF;
                    i8(v187) = v178;
                    v189 = i32(v169 + 4);
                    v190 = i32(v169);
                    if (v189 > 0) {
                        v191 = v189;
                        v193 = (0 - v191) & 3;
                        v194 = v190 + v171;
                        if (v193 != 0) {
                            if (v193 < 3) {
                                v199 = u8(v194);
                                if (v193 < 2) {
                                    if ((uint32_t)v199 < (uint32_t)0xFF) v188 = u8(v194);
                                    v194 += 4;
                                    --v191;
                                    v199 = u8(v194);
                                }
                                if ((uint32_t)v199 < (uint32_t)v188) v188 = u8(v194);
                                v194 += 4;
                                --v191;
                            }
                            if ((uint32_t)u8(v194) < (uint32_t)v188) v188 = u8(v194);
                            --v191;
                            v194 += 4;
                            if (v191 == 0) goto L209004;
                        }
                        for (;;) {
                            if ((uint32_t)u8(v194) < (uint32_t)v188) v188 = u8(v194);
                            if ((uint32_t)u8(v194 + 4) < (uint32_t)v188) v188 = u8(v194 + 4);
                            if ((uint32_t)u8(v194 + 8) < (uint32_t)v188) v188 = u8(v194 + 8);
                            if ((uint32_t)u8(v194 + 0xC) < (uint32_t)v188) v188 = u8(v194 + 0xC);
                            v191 -= 4;
                            v194 += 0x10;
                            if (v191 == 0) break;
                        }
                    }
L209004:
                    v213 = v169 + v171 + 0xB;
                    i8(v169 + v171 + 8) = v188;
                    v214 = v169 + v171 + 0x14;
                    v171 = v179;
                    i8(v214) = u8(v213) - v188;
                    if (v171 >= 3) {
                        v218 = v42 + self;
                        break;
                    }
                }
            }
            v220 = v79 + self;
            i8(v218 + v22 + 0x11) = v80;
            i8(v220 + v22 + 0xE) = v74;
            v224 = c;
            if (i32(0x3D1A64) != 0) {
                for (;;) {
                    if ((uint32_t)u8(v220 + i32(v224 + 8) + 8) >= (uint32_t)u8(v224 + 0xC)) {
                        if (i32(v224 + 0x14) != 0) {
                            v248 = i32(0x3D1A64);
                            i32(v224 + 0x14) = 0;
                            v243 = v248 * 0x18 + c;
                            i32(v224 + 4) = v243;
                            break;
                        }
                        v224 = i32(v224 + 4);
                    } else {
                        if (i32(v224 + 0x10) != 0) {
                            v238 = i32(0x3D1A64);
                            i32(v224 + 0x10) = 0;
                            v243 = v238 * 0x18 + c;
                            i32(v224) = v243;
                            break;
                        }
                        v224 = i32(v224);
                    }
                }
                i8(v243 + 0xC) = v74;
                i32(v243 + 8) = v22;
                v256 = i32(0x3D1A64);
                i32(v243 + 0x10) = 1;
                i32(v243) = self + v42;
                i32(0x3D1A64) = v256 + 1;
                i32(v243 + 4) = self + v79;
                i32(v243 + 0x14) = 1;
            } else {
                i8(c + 0xC) = v74;
                i32(c + 8) = v22;
                v226 = i32(0x3D1A64);
                i32(c + 0x10) = 1;
                i32(c) = v218;
                i32(0x3D1A64) = v226 + 1;
                i32(c + 4) = v220;
                i32(c + 0x14) = 1;
            }
            i32(0x3D1A60) = b;
            v18 = call(f_00208A50, 0x20914C, self, v82, c);
        } else {
            v18 = i32(0x3D1A60) + 1;
            i32(0x3D1A60) = v18;
        }
    } else {
        v18 = 0x3D0000;
        i32(0x3D1A60) = b;
    }
    return ret(v18);
}
DECOMP_PORT(00208A50, kDiffNoResult)

static void decomp_00209178(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v152;
    int32_t v159;
    int32_t v166;
    int32_t v223;
    int32_t v105;
    int32_t v113;
    int32_t v114;
    int32_t v115;
    int32_t v122;
    int32_t v16 = call(f_0012E7D0, 0x2091AC, 0x200000, 0x405D90 /* "errormap" */);
    call(f_003A5FD0, 0x2091C0, v16, 0, 0x80000);
    int32_t v28 = 0;
    int32_t v30 = v16;
    for (;;) {
        int32_t v32 = v28 + self;
        f32(v30) = to_float(u8(self + v28));
        v28 += 8;
        f32(v30 + 4) = to_float(u8(v32 + 1));
        f32(v30 + 8) = to_float(u8(v32 + 2));
        f32(v30 + 0xC) = to_float(u8(v32 + 3));
        f32(v30 + 0x10) = to_float(u8(v32 + 4));
        f32(v30 + 0x14) = to_float(u8(v32 + 5));
        f32(v30 + 0x18) = to_float(u8(v32 + 6));
        f32(v30 + 0x1C) = to_float(u8(v32 + 7));
        v30 += 0x20;
        if (0x7FFFF < v28) {
            int32_t v66 = 0;
            int32_t v78 = 0;
            for (;;) {
                int32_t v79 = 0;
                int32_t v80 = v66 < 0xFF;
                int32_t v81 = v66 + 1;
                int32_t v82 = v78;
                for (;;) {
                    int32_t v83 = v82 * 4;
                    Num r87 = f32(v82 * 0x10 + v16) + 0.5f;
                    int32_t v89 = 0xFF;
                    if (!(255.0f < r87)) {
                        v89 = 0;
                        if (!(r87 < 0.0f)) v89 = to_int(r87);
                    }
                    int32_t v92 = v83 * 4;
                    int32_t v93 = v89 & 0xFF;
                    int32_t v94 = v92 + v16;
                    Num r96 = f32(v94 + 4) + 0.5f;
                    int32_t v98 = 0xFF;
                    if (!(255.0f < r96)) {
                        v98 = 0;
                        if (!(r96 < 0.0f)) {
                            v98 = to_int(r96);
                            v94 = v92 + v16;
                        }
                    }
                    Num r102 = f32(v94 + 8) + 0.5f;
                    int32_t v104 = v98 & 0xFF;
                    if (!(255.0f < r102)) {
                        v105 = 0;
                        if (!(r102 < 0.0f)) v105 = to_int(r102);
                    } else {
                        v105 = 0xFF;
                    }
                    i8(frame.sp) = v93;
                    i8(frame.sp + 1) = v104;
                    int32_t v110 = i32(0x3D1A60);
                    int32_t v111 = b;
                    i8(frame.sp + 2) = v105 & 0xFF;
                    if (v110 != 1) {
                        v114 = v79 < 0x1FF;
                        v115 = v79 + 1;
                        for (;;) {
                            if ((uint32_t)u8(frame.sp + i32(v111 + 8)) < (uint32_t)u8(v111 + 0xC)) {
                                if (i32(v111 + 0x10) != 0) {
                                    v122 = i32(v111);
                                    break;
                                }
                                v111 = i32(v111);
                            } else {
                                if (i32(v111 + 0x14) != 0) {
                                    v122 = i32(v111 + 4);
                                    break;
                                }
                                v111 = i32(v111 + 4);
                            }
                        }
                        v113 = u8(v122 + 0x1C);
                    } else {
                        v113 = 0;
                        v114 = v79 < 0x1FF;
                        v115 = v79 + 1;
                    }
                    int32_t v126 = v113 * 4 + c;
                    int32_t v128 = u8(v126 + 2);
                    int32_t v129 = v83 * 4 + v16;
                    int32_t v130 = u8(v126);
                    int32_t v132 = u8(v126 + 1);
                    int32_t v146 = v83 + self;
                    Num r149 = f32(v129) + 0.5f;
                    if (!(255.0f < r149)) {
                        v152 = 0;
                        if (!(r149 < 0.0f)) v152 = to_int(r149);
                    } else {
                        v152 = 0xFF;
                    }
                    i8(v146) = v152;
                    Num r156 = f32(v129 + 4) + 0.5f;
                    if (!(255.0f < r156)) {
                        v159 = 0;
                        if (!(r156 < 0.0f)) v159 = to_int(r156);
                    } else {
                        v159 = 0xFF;
                    }
                    i8(v146 + 1) = v159;
                    Num r163 = f32(v129 + 8) + 0.5f;
                    if (!(255.0f < r163)) {
                        v166 = 0;
                        if (!(r163 < 0.0f)) v166 = to_int(r163);
                    } else {
                        v166 = 0xFF;
                    }
                    i8(v146 + 2) = v166;
                    int32_t v169 = v92 + v16;
                    Num r173 = f32(v169 + 8) - to_float(v128 & 0xF8);
                    Num r174 = f32(v169) - to_float(v130 & 0xF8);
                    Num r175 = f32(v169 + 4) - to_float(v132 & 0xF8);
                    if (v114 != 0) {
                        int32_t v180 = (v78 + v79) * 0x10 + v16;
                        f32(v180 + 0x10) = f32(v180 + 0x10) + r174 * 0.4375f;
                        f32(v180 + 0x14) = f32(v180 + 0x14) + r175 * 0.4375f;
                        f32(v180 + 0x18) = f32(v180 + 0x18) + r173 * 0.4375f;
                    }
                    if (v80 == 0) {
                        v79 = v115;
                    } else {
                        int32_t v188 = v78 + v79;
                        if (v79 > 0) {
                            int32_t v192 = v188 * 0x10 + v16;
                            f32(v192 + 0x1FF0) = f32(v192 + 0x1FF0) + r174 * 0.1875f;
                            f32(v192 + 0x1FF4) = f32(v192 + 0x1FF4) + r175 * 0.1875f;
                            f32(v192 + 0x1FF8) = f32(v192 + 0x1FF8) + r173 * 0.1875f;
                        }
                        int32_t v204 = (v78 + v79) * 0x10 + v16;
                        f32(v204 + 0x2000) = f32(v204 + 0x2000) + r174 * 0.3125f;
                        f32(v204 + 0x2004) = f32(v204 + 0x2004) + r175 * 0.3125f;
                        f32(v204 + 0x2008) = f32(v204 + 0x2008) + r173 * 0.3125f;
                        if (v114 != 0) {
                            f32(v204 + 0x2010) = f32(v204 + 0x2010) + r174 * 0.0625f;
                            f32(v204 + 0x2014) = f32(v204 + 0x2014) + r175 * 0.0625f;
                            f32(v204 + 0x2018) = f32(v204 + 0x2018) + r173 * 0.0625f;
                        }
                        v79 = v115;
                    }
                    v82 = v78 + v79;
                    if (v79 >= 0x200) {
                        v66 = v81;
                        v223 = v66 < 0x100;
                        if (v223 != 0) {
                            v78 = v66 * 0x200;
                            break;
                        }
                        if (v16 != 0) v223 = call(f_0012DC38, 0x2096A4, v16);
                        return ret(v223);
                    }
                }
            }
        }
    }
}
DECOMP_PORT(00209178, 0)

static void decomp_002096C0(void) {
    Frame frame(0x38E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v26;
    int32_t v29;
    int32_t v32;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    uint64_t v45;
    uint64_t v46;
    uint64_t v47;
    int32_t v48;
    uint64_t v54;
    uint64_t v55;
    uint64_t v56;
    int32_t v59;
    int32_t v60;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v69;
    int32_t v70;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t i;
    int32_t v89;
    int32_t v90;
    int32_t v92;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v103;
    int32_t v104;
    int32_t v109;
    int32_t v124;
    int32_t v125;
    int32_t v126;
    int32_t v127;
    int32_t v130;
    int32_t v131;
    int32_t v140;
    int32_t v141;
    int32_t j;
    int32_t v151;
    int32_t v153;
    int32_t v154;
    int32_t v155;
    int32_t v160;
    int32_t v162;
    int32_t v166;
    int32_t v175;
    int32_t v188;
    int32_t v192;
    int32_t k;
    int32_t v197;
    int32_t v198;
    int32_t v206;
    int32_t v208;
    int32_t v211;
    int32_t v214;
    int32_t v220;
    int32_t v226;
    int32_t v228;
    int32_t v232;
    int32_t v233;
    int32_t v236;
    int32_t v237;
    int32_t v239;
    int32_t v240;
    int32_t v242;
    int32_t v243;
    int32_t v244;
    int32_t v251;
    int32_t v259;
    int32_t v260;
    int32_t v263;
    int32_t v264;
    int32_t v265;
    int32_t v269;
    int32_t v270;
    int32_t v271;
    int32_t v272;
    int32_t v273;
    int32_t v281;
    int32_t v282;
    int32_t v283;
    int32_t v284;
    int32_t v285;
    int32_t v286;
    int32_t v288;
    int32_t v291;
    int32_t v298;
    int32_t v304;
    int32_t v311;
    int32_t v312;
    int32_t v319;
    int32_t v347;
    int32_t v348;
    int32_t v360;
    int32_t v361;
    int32_t v374;
    int32_t v379;
    int32_t v380;
    int32_t v387;
    int32_t v389;
    int32_t v390;
    int32_t v399;
    int32_t v402;
    int32_t v403;
    int32_t v405;
    int32_t v409;
    int32_t v410;
    int32_t v411;
    int32_t v413;
    int32_t v414;
    i32(frame.sp + 0x3810) = b;
    i32(frame.sp + 0x3814) = c;
    i32(frame.sp + 0x3818) = d;
    i32(frame.sp + 0x381C) = call(f_0012E7D0, 0x20970C, 0x400, 0x405DA0 /* "palette" */);
    v26 = call(f_0012E7D0, 0x209720, 0x80000, 0x405DA8 /* "input3" */);
    i32(frame.sp + 0x3820) = v26;
    v29 = self;
    v32 = i32(frame.sp + 0x3820);
    if (((self | v26) & 7) == 0) {
        i32(frame.sp + 0x382C) = frame.sp + 0x2000;
        i32(frame.sp + 0x3830) = frame.sp + 0x17;
        v37 = frame.sp + 0x1C;
        v38 = frame.sp + 8;
        v39 = frame.sp + 0xB;
        v40 = frame.sp + 0x14;
        v41 = frame.sp + 0xE;
        v42 = frame.sp + 0x11;
        for (;;) {
            v54 = u64(v29 + 8);
            v55 = u64(v29 + 0x10);
            v56 = u64(v29 + 0x18);
            u64(v32) = u64(v29);
            u64(v32 + 8) = v54;
            u64(v32 + 0x10) = v55;
            u64(v32 + 0x18) = v56;
            v29 += 0x20;
            v32 += 0x20;
            if (v29 == self + 0x80000) {
                v48 = 0xFF;
                break;
            }
        }
    } else {
        i32(frame.sp + 0x382C) = frame.sp + 0x2000;
        i32(frame.sp + 0x3830) = frame.sp + 0x17;
        v37 = frame.sp + 0x1C;
        v38 = frame.sp + 8;
        v39 = frame.sp + 0xB;
        v40 = frame.sp + 0x14;
        v41 = frame.sp + 0xE;
        v42 = frame.sp + 0x11;
        for (;;) {
            v45 = u64(v29 + 8);
            v46 = u64(v29 + 0x10);
            v47 = u64(v29 + 0x18);
            u64(v32) = u64(v29);
            u64(v32 + 8) = v45;
            u64(v32 + 0x10) = v46;
            u64(v32 + 0x18) = v47;
            v29 += 0x20;
            v32 += 0x20;
            if (v29 == self + 0x80000) {
                v48 = 0xFF;
                break;
            }
        }
    }
    for (;;) {
        v48 -= 0x20;
        if (v48 == -1) {
            v59 = v37 + 0x1FE0;
            i32(0x3D1A60) = 0;
            v60 = 0xFF;
            for (;;) {
                v62 = v60 - 2;
                v63 = v60 - 3;
                v64 = v60 - 4;
                v65 = v60 - 5;
                v66 = v60 - 6;
                v67 = v60 - 7;
                v68 = v60 - 8;
                v69 = v60 - 9;
                v70 = v60 - 0xA;
                v71 = v60 - 0xB;
                v72 = v60 - 0xC;
                v73 = v60 - 0xD;
                v74 = v60 - 0xE;
                v75 = v60 - 0xF;
                i32(v59) = v60;
                i32(v59 - 0x20) = v60 - 1;
                v60 -= 0x10;
                i32(v59 - 0x40) = v62;
                i32(v59 - 0x60) = v63;
                i32(v59 - 0x80) = v64;
                i32(v59 - 0xA0) = v65;
                i32(v59 - 0xC0) = v66;
                i32(v59 - 0xE0) = v67;
                i32(v59 - 0x100) = v68;
                i32(v59 - 0x120) = v69;
                i32(v59 - 0x140) = v70;
                i32(v59 - 0x160) = v71;
                i32(v59 - 0x180) = v72;
                i32(v59 - 0x1A0) = v73;
                i32(v59 - 0x1C0) = v74;
                i32(v59 - 0x1E0) = v75;
                v59 -= 0x200;
                if (v60 < 0) {
                    i32(frame.sp + 4) = 0x20000;
                    v78 = v38;
                    i32(frame.sp) = i32(frame.sp + 0x3820);
                    v79 = v39;
                    v80 = v40;
                    v81 = v41;
                    v82 = v42;
                    v83 = 0;
                    for (;;) {
                        v85 = i32(frame.sp + 4);
                        v86 = 0xFF;
                        v87 = i32(frame.sp);
                        i = 0;
                        if (v85 <= 0) {
                            v89 = v83 + 1;
                            v97 = v78 + v83;
                        } else {
                            v89 = v83 + 1;
                            v90 = i * 4;
                            for (;;) {
                                v92 = v90 + v87 + v83;
                                if ((uint32_t)u8(v92) < (uint32_t)v86) v86 = u8(v92);
                                ++i;
                                v90 = i * 4;
                                if (i >= v85) {
                                    v97 = v78 + v83;
                                    break;
                                }
                            }
                        }
                        v98 = 0;
                        i8(v97) = v86;
                        v99 = i32(frame.sp + 4);
                        v100 = i32(frame.sp);
                        if (v99 > 0) {
                            v101 = v99;
                            v103 = (0 - v101) & 3;
                            v104 = v100 + v83;
                            if (v103 != 0) {
                                if (v103 < 3) {
                                    v109 = u8(v104);
                                    if (v103 < 2) {
                                        if ((uint32_t)v98 < (uint32_t)v109) v98 = u8(v104);
                                        v104 += 4;
                                        --v101;
                                        v109 = u8(v104);
                                    }
                                    if ((uint32_t)v98 < (uint32_t)v109) v98 = u8(v104);
                                    v104 += 4;
                                    --v101;
                                }
                                if ((uint32_t)v98 < (uint32_t)u8(v104)) v98 = u8(v104);
                                --v101;
                                v104 += 4;
                                if (v101 == 0) goto L209A4C;
                            }
                            for (;;) {
                                if ((uint32_t)v98 < (uint32_t)u8(v104)) v98 = u8(v104);
                                if ((uint32_t)v98 < (uint32_t)u8(v104 + 4)) v98 = u8(v104 + 4);
                                if ((uint32_t)v98 < (uint32_t)u8(v104 + 8)) v98 = u8(v104 + 8);
                                if ((uint32_t)v98 < (uint32_t)u8(v104 + 0xC)) v98 = u8(v104 + 0xC);
                                v101 -= 4;
                                v104 += 0x10;
                                if (v101 == 0) break;
                            }
                        }
L209A4C:
                        i8(v79 + v83) = v98;
                        v124 = v80 + v83;
                        v125 = v82 + v83;
                        v126 = v81 + v83;
                        v127 = u8(v78 + v83);
                        v83 = v89;
                        i8(v124) = v98 - v127;
                        i8(v126) = 0;
                        i8(v125) = 0xFF;
                        if (v83 >= 3) {
                            v130 = i32(frame.sp + 0x382C);
                            v131 = 0xFF;
                            for (;;) {
                                i8(v130 + 0xC) = 0;
                                i32(v130 + 0x10) = 1;
                                i32(v130 + 0x14) = 1;
                                i32(v130) = 0;
                                i32(v130 + 4) = 0;
                                i32(v130 + 8) = -1;
                                i32(v130 + 0x18) = 0;
                                v140 = v130 + 0xA8;
                                i8(v130 + 0x24) = 0;
                                v131 -= 8;
                                i32(v130 + 0x1C) = 0;
                                i32(v130 + 0x2C) = 1;
                                i32(v130 + 0x28) = 1;
                                i32(v130 + 0x30) = 0;
                                i32(v130 + 0x20) = -1;
                                i8(v130 + 0x3C) = 0;
                                i32(v130 + 0x34) = 0;
                                i32(v130 + 0x44) = 1;
                                i32(v130 + 0x40) = 1;
                                i32(v130 + 0x48) = 0;
                                i32(v130 + 0x38) = -1;
                                i8(v130 + 0x54) = 0;
                                i32(v130 + 0x4C) = 0;
                                i32(v130 + 0x60) = 0;
                                i32(v130 + 0x5C) = 1;
                                i32(v130 + 0x50) = -1;
                                i32(v130 + 0x58) = 1;
                                i8(v130 + 0x6C) = 0;
                                i32(v130 + 0x64) = 0;
                                i32(v130 + 0x78) = 0;
                                i32(v130 + 0x68) = -1;
                                i32(v130 + 0x74) = 1;
                                i32(v130 + 0x70) = 1;
                                i32(v130 + 0x7C) = 0;
                                i32(v130 + 0x80) = -1;
                                i8(v130 + 0x84) = 0;
                                i32(v130 + 0x8C) = 1;
                                i32(v130 + 0x88) = 1;
                                i32(v130 + 0x90) = 0;
                                i8(v130 + 0x9C) = 0;
                                i32(v130 + 0x94) = 0;
                                i32(v130 + 0xA4) = 1;
                                i32(v130 + 0xA0) = 1;
                                i32(v130 + 0xA8) = 0;
                                i32(v130 + 0x98) = -1;
                                v130 += 0xC0;
                                i32(v140 + 0x14) = 1;
                                i32(v140 + 4) = 0;
                                i32(v140 + 8) = -1;
                                i8(v140 + 0xC) = 0;
                                i32(v140 + 0x10) = 1;
                                if (v131 == -1) {
                                    v141 = i32(frame.sp + 0x382C);
                                    i32(0x3D1A64) = 0;
                                    call(f_00208A50, 0x209B94, frame.sp, 1, v141);
                                    j = 0;
                                    if (i32(0x3D1A60) > 0) {
                                        v151 = j * 0x20;
                                        for (;;) {
                                            v153 = frame.sp + v151 + 4;
                                            v154 = frame.sp + v151;
                                            v155 = i32(v153);
                                            ++j;
                                            v160 = (v155 + (int32_t)((uint32_t)(v155 + 1) >> 0x1F) + 1) >> 1;
                                            v162 = v160 * 4;
                                            call(f_002088B8, 0x209BE4, v160, i32(v154), v155, 0);
                                            v166 = i32(v154);
                                            i8(v154 + 0x17) = u8(v162 + v166 - 4);
                                            call(f_002088B8, 0x209C04, v160, v166, i32(v153), 1);
                                            v175 = i32(v154);
                                            i8(v154 + 0x18) = u8(v162 + v175 - 3);
                                            call(f_002088B8, 0x209C24, v160, v175, i32(v153), 2);
                                            v188 = u8(v162 + i32(v154) - 2);
                                            i8(v154 + 0x1A) = 0x80;
                                            i8(v154 + 0x19) = v188;
                                            v151 = j * 0x20;
                                            if (j >= i32(0x3D1A60)) break;
                                        }
                                    }
                                    v192 = i32(frame.sp + 0x3830);
                                    k = 0;
                                    for (;;) {
                                        v197 = k * 0x20 + v192;
                                        v198 = k * 4 + i32(frame.sp + 0x381C);
                                        i8(v198) = u8(v197);
                                        i8(v198 + 1) = u8(v197 + 1);
                                        i8(v198 + 2) = u8(v197 + 2);
                                        ++k;
                                        i8(v198 + 3) = u8(v197 + 3);
                                        if (k >= 0xFF) {
                                            v206 = i32(frame.sp + 0x381C);
                                            i8(v206 + 0x3FF) = 0;
                                            i8(v206 + 0x3FE) = 0;
                                            i8(v206 + 0x3FD) = 0;
                                            i8(v206 + 0x3FC) = 0;
                                            v208 = 0;
                                            if (i32(frame.sp + 0x3814) > 0) {
                                                for (;;) {
                                                    v211 = 1 << (v208 & 0x1F);
                                                    v214 = v211 * v211;
                                                    v220 = call(f_0012E7D0, 0x209CE8, quotient(0x20000, v214), 0x405DB0 /* "tmp_image_data" */);
                                                    if (v208 != 0) {
                                                        i32(frame.sp + 0x3824) = v208 + 1;
                                                        i32(frame.sp + 0x3828) = v208 * 4;
                                                        v259 = 0;
                                                        v260 = i32(frame.sp + 0x382C);
                                                        v263 = 0;
                                                        for (;;) {
                                                            v264 = v259 + v211;
                                                            v265 = quotient(v259, v211);
                                                            for (;;) {
                                                                v269 = v263 + v211;
                                                                v270 = 0;
                                                                v271 = 0;
                                                                v272 = 0;
                                                                v273 = v263;
                                                                v281 = quotient(v265 * 0x200, v211) + quotient(v263, v211);
                                                                if (v263 >= v269) {
                                                                    v282 = v220 + v281;
                                                                    v263 += v211;
                                                                    v298 = quotient(v270, v214);
                                                                } else {
                                                                    v282 = v220 + v281;
                                                                    v263 += v211;
                                                                    v283 = v259 + v211;
                                                                    v284 = v259 < v283;
                                                                    for (;;) {
                                                                        v285 = v259;
                                                                        if (v284 == 0) {
                                                                            ++v273;
                                                                        } else {
                                                                            v286 = v273 + 1;
                                                                            for (;;) {
                                                                                v288 = v285 * 0x200 + v273;
                                                                                ++v285;
                                                                                v291 = v288 * 4 + self;
                                                                                v272 += u8(v291 + 2);
                                                                                v270 += u8(v291);
                                                                                v271 += u8(v291 + 1);
                                                                                if (v285 >= v283) {
                                                                                    v273 = v286;
                                                                                    break;
                                                                                }
                                                                            }
                                                                        }
                                                                        v284 = v259 < v283;
                                                                        if (v273 >= v269) {
                                                                            v298 = quotient(v270, v214);
                                                                            break;
                                                                        }
                                                                    }
                                                                }
                                                                v304 = i32(0x3D1A60);
                                                                i8(frame.sp + 0x3800) = v298;
                                                                i8(frame.sp + 0x3801) = quotient(v271, v214);
                                                                i8(frame.sp + 0x3802) = quotient(v272, v214);
                                                                v311 = v260;
                                                                if (v304 != 1) {
                                                                    for (;;) {
                                                                        if ((uint32_t)u8(frame.sp + i32(v311 + 8) + 0x3800) < (uint32_t)u8(v311 + 0xC)) {
                                                                            if (i32(v311 + 0x10) != 0) {
                                                                                v319 = i32(v311);
                                                                                break;
                                                                            }
                                                                            v311 = i32(v311);
                                                                        } else {
                                                                            if (i32(v311 + 0x14) != 0) {
                                                                                v319 = i32(v311 + 4);
                                                                                break;
                                                                            }
                                                                            v311 = i32(v311 + 4);
                                                                        }
                                                                    }
                                                                    v312 = u8(v319 + 0x1C);
                                                                } else {
                                                                    v312 = 0;
                                                                }
                                                                i8(v282) = v312;
                                                                if (v263 >= 0x200) {
                                                                    v259 = v264;
                                                                    v263 = 0;
                                                                    if (v259 < 0x100) break;
                                                                    goto L209F6C;
                                                                }
                                                                v265 = quotient(v259, v211);
                                                            }
                                                        }
                                                    } else {
                                                        i32(frame.sp + 0x3828) = 0;
                                                        v226 = 0;
                                                        i32(frame.sp + 0x3824) = 1;
                                                        v228 = i32(frame.sp + 0x382C);
                                                        v232 = 0;
                                                        for (;;) {
                                                            v233 = v232 + self;
                                                            if (u8(v233 + 3) != 0) {
                                                                v237 = u8(v233 + 2);
                                                                v239 = u8(v233 + 1);
                                                                v240 = v228;
                                                                v242 = i32(0x3D1A60);
                                                                i8(frame.sp + 0x3800) = u8(v233);
                                                                i8(frame.sp + 0x3801) = v239;
                                                                i8(frame.sp + 0x3802) = v237;
                                                                if (v242 != 1) {
                                                                    v243 = v220 + v226;
                                                                    v236 = v226 + 1;
                                                                    for (;;) {
                                                                        if ((uint32_t)u8(frame.sp + i32(v240 + 8) + 0x3800) < (uint32_t)u8(v240 + 0xC)) {
                                                                            if (i32(v240 + 0x10) != 0) {
                                                                                v251 = i32(v240);
                                                                                break;
                                                                            }
                                                                            v240 = i32(v240);
                                                                        } else {
                                                                            if (i32(v240 + 0x14) != 0) {
                                                                                v251 = i32(v240 + 4);
                                                                                break;
                                                                            }
                                                                            v240 = i32(v240 + 4);
                                                                        }
                                                                    }
                                                                    v244 = u8(v251 + 0x1C);
                                                                } else {
                                                                    v243 = v220 + v226;
                                                                    v244 = 0;
                                                                    v236 = v226 + 1;
                                                                }
                                                                i8(v243) = v244;
                                                            } else {
                                                                v236 = v226 + 1;
                                                                i8(v220 + v226) = 0xFF;
                                                            }
                                                            v226 = v236;
                                                            v232 = v226 * 4;
                                                            if (0x1FFFF < v226) break;
                                                        }
                                                    }
L209F6C:
                                                    call(f_00357B58, 0x209F9C, 8, quotient(0x200, v211), quotient(0x100, v211), v220, i32(i32(frame.sp + 0x3828) + i32(frame.sp + 0x3810)));
                                                    v208 = i32(frame.sp + 0x3824);
                                                    if (v220 != 0) {
                                                        call(f_0012DC38, 0x209FAC, v220);
                                                        v208 = i32(frame.sp + 0x3824);
                                                    }
                                                    if (v208 >= i32(frame.sp + 0x3814)) break;
                                                }
                                            }
                                            v347 = i32(frame.sp + 0x381C);
                                            v348 = 0;
                                            for (;;) {
                                                v360 = u8(v347);
                                                v361 = (((v348 & 8) * 2) | ((v348 & 0x10) >> 1) | (v348 & -25)) * 4 + i32(frame.sp + 0x3818);
                                                i8(v361 + 1) = u8(v347 + 1);
                                                i8(v361 + 2) = u8(v347 + 2);
                                                v374 = i32(frame.sp + 0x3818);
                                                i8(v361 + 3) = u8(v347 + 3);
                                                i8(v361) = v360;
                                                v379 = ((((v348 + 1) & 8) * 2) | (((v348 + 1) & 0x10) >> 1) | ((v348 + 1) & -25)) * 4 + v374;
                                                v380 = u8(v347 + 4);
                                                i8(v379 + 1) = u8(v347 + 5);
                                                v387 = u8(v347 + 6);
                                                i8(v379) = v380;
                                                v389 = i32(frame.sp + 0x3818);
                                                i8(v379 + 2) = v387;
                                                v390 = ((((v348 + 2) & 8) * 2) | (((v348 + 2) & 0x10) >> 1) | ((v348 + 2) & -25)) * 4 + v389;
                                                i8(v379 + 3) = u8(v347 + 7);
                                                v399 = i32(frame.sp + 0x3818);
                                                v402 = u8(v347 + 9);
                                                v403 = v347 + 0xC;
                                                i8(v390) = u8(v347 + 8);
                                                i8(v390 + 1) = v402;
                                                v405 = ((((v348 + 3) & 8) * 2) | (((v348 + 3) & 0x10) >> 1) | ((v348 + 3) & -25)) * 4 + v399;
                                                v348 += 4;
                                                i8(v390 + 2) = u8(v347 + 0xA);
                                                i8(v390 + 3) = u8(v347 + 0xB);
                                                v409 = u8(v347 + 0xC);
                                                v410 = u8(v403 + 1);
                                                v347 += 0x10;
                                                i8(v405) = v409;
                                                i8(v405 + 1) = v410;
                                                v411 = u8(v403 + 2);
                                                i8(v405 + 2) = v411;
                                                i8(v405 + 3) = u8(v403 + 3);
                                                if (v348 >= 0x100) {
                                                    v413 = i32(frame.sp + 0x3820);
                                                    v414 = i32(frame.sp + 0x381C);
                                                    if (v413 != 0) {
                                                        v411 = call(f_0012DC38, 0x20A12C, v413);
                                                        v414 = i32(frame.sp + 0x381C);
                                                    }
                                                    if (v414 != 0) v411 = call(f_0012DC38, 0x20A140, v414);
                                                    return ret(v411);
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
        }
    }
}
DECOMP_PORT(002096C0, kDiffNoResult)

static void decomp_0020A170(void) {
    Frame frame(0x38C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v20;
    int32_t v23;
    int32_t v26;
    int32_t v31;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    uint64_t v38;
    uint64_t v39;
    uint64_t v40;
    int32_t v41;
    uint64_t v47;
    uint64_t v48;
    uint64_t v49;
    int32_t v52;
    int32_t v53;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t i;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v87;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    int32_t v94;
    int32_t v99;
    int32_t v113;
    int32_t v114;
    int32_t v118;
    int32_t v119;
    int32_t v128;
    int32_t j;
    int32_t v139;
    int32_t v141;
    int32_t v142;
    int32_t v143;
    int32_t v148;
    int32_t v150;
    int32_t v154;
    int32_t v163;
    int32_t v180;
    int32_t v181;
    int32_t v185;
    int32_t v186;
    int32_t v187;
    int32_t v188;
    int32_t v189;
    int32_t v191;
    int32_t v192;
    int32_t v193;
    int32_t v194;
    int32_t v202;
    int32_t v206;
    int32_t k;
    int32_t v208;
    int32_t v212;
    int32_t v213;
    int32_t v219;
    int32_t v220;
    i32(frame.sp + 0x3810) = c;
    v20 = call(f_0012E7D0, 0x20A1B8, 0x80000, 0x405DA8 /* "input3" */);
    i32(frame.sp + 0x3814) = v20;
    v23 = self;
    v26 = i32(frame.sp + 0x3814);
    if (((self | v20) & 7) == 0) {
        i32(frame.sp + 0x381C) = frame.sp + 0x3800;
        i32(frame.sp + 0x3818) = frame.sp + 0x17;
        v31 = frame.sp + 0x1C;
        v32 = frame.sp + 8;
        v33 = frame.sp + 0xB;
        v34 = frame.sp + 0x14;
        v35 = frame.sp + 0x2000;
        for (;;) {
            v47 = u64(v23 + 8);
            v48 = u64(v23 + 0x10);
            v49 = u64(v23 + 0x18);
            u64(v26) = u64(v23);
            u64(v26 + 8) = v47;
            u64(v26 + 0x10) = v48;
            u64(v26 + 0x18) = v49;
            v23 += 0x20;
            v26 += 0x20;
            if (v23 == self + 0x80000) {
                v41 = 0xFF;
                break;
            }
        }
    } else {
        i32(frame.sp + 0x381C) = frame.sp + 0x3800;
        i32(frame.sp + 0x3818) = frame.sp + 0x17;
        v31 = frame.sp + 0x1C;
        v32 = frame.sp + 8;
        v33 = frame.sp + 0xB;
        v34 = frame.sp + 0x14;
        v35 = frame.sp + 0x2000;
        for (;;) {
            v38 = u64(v23 + 8);
            v39 = u64(v23 + 0x10);
            v40 = u64(v23 + 0x18);
            u64(v26) = u64(v23);
            u64(v26 + 8) = v38;
            u64(v26 + 0x10) = v39;
            u64(v26 + 0x18) = v40;
            v23 += 0x20;
            v26 += 0x20;
            if (v23 == self + 0x80000) {
                v41 = 0xFF;
                break;
            }
        }
    }
    for (;;) {
        v41 -= 0x20;
        if (v41 == -1) {
            v52 = v31 + 0x1FE0;
            i32(0x3D1A60) = 0;
            v53 = 0xFF;
            for (;;) {
                v55 = v53 - 2;
                v56 = v53 - 3;
                v57 = v53 - 4;
                v58 = v53 - 5;
                v59 = v53 - 6;
                v60 = v53 - 7;
                v61 = v53 - 8;
                v62 = v53 - 9;
                v63 = v53 - 0xA;
                v64 = v53 - 0xB;
                v65 = v53 - 0xC;
                v66 = v53 - 0xD;
                v67 = v53 - 0xE;
                v68 = v53 - 0xF;
                i32(v52) = v53;
                i32(v52 - 0x20) = v53 - 1;
                v53 -= 0x10;
                i32(v52 - 0x40) = v55;
                i32(v52 - 0x60) = v56;
                i32(v52 - 0x80) = v57;
                i32(v52 - 0xA0) = v58;
                i32(v52 - 0xC0) = v59;
                i32(v52 - 0xE0) = v60;
                i32(v52 - 0x100) = v61;
                i32(v52 - 0x120) = v62;
                i32(v52 - 0x140) = v63;
                i32(v52 - 0x160) = v64;
                i32(v52 - 0x180) = v65;
                i32(v52 - 0x1A0) = v66;
                i32(v52 - 0x1C0) = v67;
                i32(v52 - 0x1E0) = v68;
                v52 -= 0x200;
                if (v53 < 0) {
                    i32(frame.sp + 4) = 0x20000;
                    v71 = v32;
                    i32(frame.sp) = i32(frame.sp + 0x3814);
                    v72 = v33;
                    v73 = v34;
                    v74 = 0;
                    for (;;) {
                        v75 = i32(frame.sp + 4);
                        v76 = 0xFF;
                        v77 = i32(frame.sp);
                        i = 0;
                        if (v75 <= 0) {
                            v79 = v74 + 1;
                            v87 = v71 + v74;
                        } else {
                            v79 = v74 + 1;
                            v80 = i * 4;
                            for (;;) {
                                v82 = v80 + v77 + v74;
                                if ((uint32_t)u8(v82) < (uint32_t)v76) v76 = u8(v82);
                                ++i;
                                v80 = i * 4;
                                if (i >= v75) {
                                    v87 = v71 + v74;
                                    break;
                                }
                            }
                        }
                        v88 = 0;
                        i8(v87) = v76;
                        v89 = i32(frame.sp + 4);
                        v90 = i32(frame.sp);
                        if (v89 > 0) {
                            v91 = v89;
                            v93 = (0 - v91) & 3;
                            v94 = v90 + v74;
                            if (v93 != 0) {
                                if (v93 < 3) {
                                    v99 = u8(v94);
                                    if (v93 < 2) {
                                        if ((uint32_t)v88 < (uint32_t)v99) v88 = u8(v94);
                                        v94 += 4;
                                        --v91;
                                        v99 = u8(v94);
                                    }
                                    if ((uint32_t)v88 < (uint32_t)v99) v88 = u8(v94);
                                    v94 += 4;
                                    --v91;
                                }
                                if ((uint32_t)v88 < (uint32_t)u8(v94)) v88 = u8(v94);
                                --v91;
                                v94 += 4;
                                if (v91 == 0) goto L20A4CC;
                            }
                            for (;;) {
                                if ((uint32_t)v88 < (uint32_t)u8(v94)) v88 = u8(v94);
                                if ((uint32_t)v88 < (uint32_t)u8(v94 + 4)) v88 = u8(v94 + 4);
                                if ((uint32_t)v88 < (uint32_t)u8(v94 + 8)) v88 = u8(v94 + 8);
                                if ((uint32_t)v88 < (uint32_t)u8(v94 + 0xC)) v88 = u8(v94 + 0xC);
                                v91 -= 4;
                                v94 += 0x10;
                                if (v91 == 0) break;
                            }
                        }
L20A4CC:
                        v113 = v71 + v74;
                        i8(v72 + v74) = v88;
                        v114 = v73 + v74;
                        v74 = v79;
                        i8(v114) = v88 - u8(v113);
                        if (v74 >= 3) {
                            v118 = v35;
                            v119 = 0xFF;
                            for (;;) {
                                i8(v118 + 0xC) = 0;
                                i32(v118 + 0x10) = 1;
                                i32(v118 + 0x14) = 1;
                                i32(v118) = 0;
                                i32(v118 + 4) = 0;
                                i32(v118 + 8) = -1;
                                i32(v118 + 0x18) = 0;
                                v128 = v118 + 0xA8;
                                i8(v118 + 0x24) = 0;
                                v119 -= 8;
                                i32(v118 + 0x1C) = 0;
                                i32(v118 + 0x2C) = 1;
                                i32(v118 + 0x28) = 1;
                                i32(v118 + 0x30) = 0;
                                i32(v118 + 0x20) = -1;
                                i8(v118 + 0x3C) = 0;
                                i32(v118 + 0x34) = 0;
                                i32(v118 + 0x44) = 1;
                                i32(v118 + 0x40) = 1;
                                i32(v118 + 0x48) = 0;
                                i32(v118 + 0x38) = -1;
                                i8(v118 + 0x54) = 0;
                                i32(v118 + 0x4C) = 0;
                                i32(v118 + 0x60) = 0;
                                i32(v118 + 0x5C) = 1;
                                i32(v118 + 0x50) = -1;
                                i32(v118 + 0x58) = 1;
                                i8(v118 + 0x6C) = 0;
                                i32(v118 + 0x64) = 0;
                                i32(v118 + 0x78) = 0;
                                i32(v118 + 0x68) = -1;
                                i32(v118 + 0x74) = 1;
                                i32(v118 + 0x70) = 1;
                                i32(v118 + 0x7C) = 0;
                                i32(v118 + 0x80) = -1;
                                i8(v118 + 0x84) = 0;
                                i32(v118 + 0x8C) = 1;
                                i32(v118 + 0x88) = 1;
                                i32(v118 + 0x90) = 0;
                                i8(v118 + 0x9C) = 0;
                                i32(v118 + 0x94) = 0;
                                i32(v118 + 0xA4) = 1;
                                i32(v118 + 0xA0) = 1;
                                i32(v118 + 0xA8) = 0;
                                i32(v118 + 0x98) = -1;
                                v118 += 0xC0;
                                i32(v128 + 0x14) = 1;
                                i32(v128 + 4) = 0;
                                i32(v128 + 8) = -1;
                                i8(v128 + 0xC) = 0;
                                i32(v128 + 0x10) = 1;
                                if (v119 == -1) {
                                    i32(0x3D1A64) = 0;
                                    call(f_00208A50, 0x20A604, frame.sp, 1, v35);
                                    j = 0;
                                    if (i32(0x3D1A60) > 0) {
                                        v139 = j * 0x20;
                                        for (;;) {
                                            v141 = frame.sp + v139 + 4;
                                            v142 = frame.sp + v139;
                                            v143 = i32(v141);
                                            ++j;
                                            v148 = (v143 + (int32_t)((uint32_t)(v143 + 1) >> 0x1F) + 1) >> 1;
                                            v150 = v148 * 4;
                                            call(f_002088B8, 0x20A654, v148, i32(v142), v143, 0);
                                            v154 = i32(v142);
                                            i8(v142 + 0x17) = u8(v150 + v154 + 4);
                                            call(f_002088B8, 0x20A674, v148, v154, i32(v141), 1);
                                            v163 = i32(v142);
                                            i8(v142 + 0x18) = u8(v150 + v163 + 5);
                                            call(f_002088B8, 0x20A694, v148, v163, i32(v141), 2);
                                            i8(v142 + 0x19) = u8(v150 + i32(v142) + 6);
                                            v139 = j * 0x20;
                                            if (j >= i32(0x3D1A60)) break;
                                        }
                                    }
                                    v180 = v35;
                                    v181 = 0;
                                    v185 = 0;
                                    for (;;) {
                                        v186 = i32(0x3D1A60);
                                        v187 = v185 + self;
                                        v188 = v180;
                                        v189 = u8(v187 + 2);
                                        v191 = u8(v187 + 1);
                                        i8(frame.sp + 0x3800) = u8(v187);
                                        i8(frame.sp + 0x3801) = v191;
                                        i8(frame.sp + 0x3802) = v189;
                                        if (v186 != 1) {
                                            v192 = b + v181;
                                            v194 = v181 + 1;
                                            for (;;) {
                                                if ((uint32_t)u8(i32(frame.sp + 0x381C) + i32(v188 + 8)) < (uint32_t)u8(v188 + 0xC)) {
                                                    if (i32(v188 + 0x10) != 0) {
                                                        v202 = i32(v188);
                                                        break;
                                                    }
                                                    v188 = i32(v188);
                                                } else {
                                                    if (i32(v188 + 0x14) != 0) {
                                                        v202 = i32(v188 + 4);
                                                        break;
                                                    }
                                                    v188 = i32(v188 + 4);
                                                }
                                            }
                                            v193 = u8(v202 + 0x1C);
                                        } else {
                                            v192 = b + v181;
                                            v193 = 0;
                                            v194 = v181 + 1;
                                        }
                                        v181 = v194;
                                        i8(v192) = v193;
                                        v185 = v181 * 4;
                                        if (0x1FFFF < v181) {
                                            v206 = i32(frame.sp + 0x3818);
                                            k = 0;
                                            v208 = i32(frame.sp + 0x3810);
                                            for (;;) {
                                                v212 = k * 3 + v208;
                                                v213 = k * 0x20 + v206;
                                                i8(v212) = u8(v213);
                                                i8(v212 + 1) = u8(v213 + 1);
                                                i8(v212 + 2) = u8(v213 + 2);
                                                ++k;
                                                v219 = k < 0x100;
                                                v208 = i32(frame.sp + 0x3810);
                                                if (v219 == 0) {
                                                    v220 = i32(frame.sp + 0x3814);
                                                    if (v220 != 0) v219 = call(f_0012DC38, 0x20A7D8, v220);
                                                    return ret(v219);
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
        }
    }
}
DECOMP_PORT(0020A170, 0)

static void decomp_0020A810(void) {
    Frame frame(0x38D0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v23;
    int32_t v45;
    int32_t v47;
    int32_t v48;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v73;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t i;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v87;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    int32_t v94;
    int32_t v99;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v117;
    int32_t v120;
    int32_t v121;
    int32_t v130;
    int32_t v132;
    int32_t j;
    int32_t v141;
    int32_t v143;
    int32_t v145;
    int32_t v146;
    int32_t v147;
    int32_t v152;
    int32_t v154;
    int32_t v158;
    int32_t v167;
    int32_t v181;
    int32_t v182;
    int32_t k;
    int32_t v187;
    int32_t v188;
    int32_t v192;
    int32_t v198;
    int32_t v199;
    int32_t v204;
    int32_t v205;
    int32_t v206;
    int32_t v207;
    int32_t v210;
    int32_t v211;
    int32_t v212;
    int32_t v213;
    int32_t v220;
    int32_t v225;
    i32(frame.sp + 0x3810) = self;
    i32(frame.sp + 0x3814) = c;
    v23 = call(f_0012E7D0, 0x20A860, 0x80000, 0x405DA8 /* "input3" */);
    i32(frame.sp + 0x3818) = v23;
    call(f_003A5E1C, 0x20A878, v23, i32(frame.sp + 0x3810), d * e * 4);
    i32(frame.sp + 0x3820) = frame.sp + 0x2000;
    i32(frame.sp + 0x381C) = frame.sp + 0x17;
    v45 = 0xDF;
    for (;;) {
        v45 -= 0x20;
        if (v45 == -1) {
            v47 = frame.sp + 0x1FFC;
            i32(0x3D1A60) = 0;
            v48 = 0xFF;
            for (;;) {
                v50 = v48 - 2;
                v51 = v48 - 3;
                v52 = v48 - 4;
                v53 = v48 - 5;
                v54 = v48 - 6;
                v55 = v48 - 7;
                v56 = v48 - 8;
                v57 = v48 - 9;
                v58 = v48 - 0xA;
                v59 = v48 - 0xB;
                v60 = v48 - 0xC;
                v61 = v48 - 0xD;
                v62 = v48 - 0xE;
                v63 = v48 - 0xF;
                i32(v47) = v48;
                i32(v47 - 0x20) = v48 - 1;
                v48 -= 0x10;
                i32(v47 - 0x40) = v50;
                i32(v47 - 0x60) = v51;
                i32(v47 - 0x80) = v52;
                i32(v47 - 0xA0) = v53;
                i32(v47 - 0xC0) = v54;
                i32(v47 - 0xE0) = v55;
                i32(v47 - 0x100) = v56;
                i32(v47 - 0x120) = v57;
                i32(v47 - 0x140) = v58;
                i32(v47 - 0x160) = v59;
                i32(v47 - 0x180) = v60;
                i32(v47 - 0x1A0) = v61;
                i32(v47 - 0x1C0) = v62;
                i32(v47 - 0x1E0) = v63;
                v47 -= 0x200;
                if (v48 < 0) {
                    i32(frame.sp) = i32(frame.sp + 0x3818);
                    i32(frame.sp + 4) = d * e;
                    v73 = 0;
                    for (;;) {
                        v75 = i32(frame.sp + 4);
                        v76 = 0xFF;
                        v77 = i32(frame.sp);
                        i = 0;
                        if (v75 <= 0) {
                            v79 = v73 + 1;
                            v87 = frame.sp + v73 + 8;
                        } else {
                            v79 = v73 + 1;
                            v80 = i * 4;
                            for (;;) {
                                v82 = v80 + v77 + v73;
                                if ((uint32_t)u8(v82) < (uint32_t)v76) v76 = u8(v82);
                                ++i;
                                v80 = i * 4;
                                if (i >= v75) {
                                    v87 = frame.sp + v73 + 8;
                                    break;
                                }
                            }
                        }
                        v88 = 0;
                        i8(v87) = v76;
                        v89 = i32(frame.sp + 4);
                        v90 = i32(frame.sp);
                        if (v89 > 0) {
                            v91 = v89;
                            v93 = (0 - v91) & 3;
                            v94 = v90 + v73;
                            if (v93 != 0) {
                                if (v93 < 3) {
                                    v99 = u8(v94);
                                    if (v93 < 2) {
                                        if ((uint32_t)v88 < (uint32_t)v99) v88 = u8(v94);
                                        v94 += 4;
                                        --v91;
                                        v99 = u8(v94);
                                    }
                                    if ((uint32_t)v88 < (uint32_t)v99) v88 = u8(v94);
                                    v94 += 4;
                                    --v91;
                                }
                                if ((uint32_t)v88 < (uint32_t)u8(v94)) v88 = u8(v94);
                                --v91;
                                v94 += 4;
                                if (v91 == 0) goto L20AABC;
                            }
                            for (;;) {
                                if ((uint32_t)v88 < (uint32_t)u8(v94)) v88 = u8(v94);
                                if ((uint32_t)v88 < (uint32_t)u8(v94 + 4)) v88 = u8(v94 + 4);
                                if ((uint32_t)v88 < (uint32_t)u8(v94 + 8)) v88 = u8(v94 + 8);
                                if ((uint32_t)v88 < (uint32_t)u8(v94 + 0xC)) v88 = u8(v94 + 0xC);
                                v91 -= 4;
                                v94 += 0x10;
                                if (v91 == 0) break;
                            }
                        }
L20AABC:
                        i8(frame.sp + v73 + 0xB) = v88;
                        v114 = frame.sp + v73 + 0x14;
                        v115 = frame.sp + v73 + 0x11;
                        v116 = frame.sp + v73 + 0xE;
                        v117 = u8(frame.sp + v73 + 8);
                        v73 = v79;
                        i8(v114) = v88 - v117;
                        i8(v116) = 0;
                        i8(v115) = 0xFF;
                        if (v73 >= 3) {
                            v120 = i32(frame.sp + 0x3820);
                            v121 = 0xFF;
                            for (;;) {
                                i8(v120 + 0xC) = 0;
                                i32(v120 + 0x10) = 1;
                                i32(v120 + 0x14) = 1;
                                i32(v120) = 0;
                                i32(v120 + 4) = 0;
                                i32(v120 + 8) = -1;
                                i32(v120 + 0x18) = 0;
                                v130 = v120 + 0xA8;
                                i8(v120 + 0x24) = 0;
                                v121 -= 8;
                                i32(v120 + 0x1C) = 0;
                                i32(v120 + 0x2C) = 1;
                                i32(v120 + 0x28) = 1;
                                i32(v120 + 0x30) = 0;
                                i32(v120 + 0x20) = -1;
                                i8(v120 + 0x3C) = 0;
                                i32(v120 + 0x34) = 0;
                                i32(v120 + 0x44) = 1;
                                i32(v120 + 0x40) = 1;
                                i32(v120 + 0x48) = 0;
                                i32(v120 + 0x38) = -1;
                                i8(v120 + 0x54) = 0;
                                i32(v120 + 0x4C) = 0;
                                i32(v120 + 0x60) = 0;
                                i32(v120 + 0x5C) = 1;
                                i32(v120 + 0x50) = -1;
                                i32(v120 + 0x58) = 1;
                                i8(v120 + 0x6C) = 0;
                                i32(v120 + 0x64) = 0;
                                i32(v120 + 0x78) = 0;
                                i32(v120 + 0x68) = -1;
                                i32(v120 + 0x74) = 1;
                                i32(v120 + 0x70) = 1;
                                i32(v120 + 0x7C) = 0;
                                i32(v120 + 0x80) = -1;
                                i8(v120 + 0x84) = 0;
                                i32(v120 + 0x8C) = 1;
                                i32(v120 + 0x88) = 1;
                                i32(v120 + 0x90) = 0;
                                i8(v120 + 0x9C) = 0;
                                i32(v120 + 0x94) = 0;
                                i32(v120 + 0xA4) = 1;
                                i32(v120 + 0xA0) = 1;
                                i32(v120 + 0xA8) = 0;
                                i32(v120 + 0x98) = -1;
                                v120 += 0xC0;
                                i32(v130 + 0x14) = 1;
                                i32(v130 + 4) = 0;
                                i32(v130 + 8) = -1;
                                i8(v130 + 0xC) = 0;
                                i32(v130 + 0x10) = 1;
                                if (v121 == -1) {
                                    v132 = i32(frame.sp + 0x3820);
                                    i32(0x3D1A64) = 0;
                                    j = 0;
                                    call(f_00208A50, 0x20AC0C, frame.sp, 1, v132);
                                    v141 = i32(frame.sp + 0x381C);
                                    if (i32(0x3D1A60) > 0) {
                                        for (;;) {
                                            v143 = j * 0x20;
                                            v145 = frame.sp + v143 + 4;
                                            v146 = frame.sp + v143;
                                            v147 = i32(v145);
                                            ++j;
                                            v152 = (v147 + (int32_t)((uint32_t)(v147 + 1) >> 0x1F) + 1) >> 1;
                                            v154 = v152 * 4;
                                            call(f_002088B8, 0x20AC58, v152, i32(v146), v147, 0);
                                            v158 = i32(v146);
                                            i8(v146 + 0x17) = u8(v154 + v158 - 4);
                                            call(f_002088B8, 0x20AC78, v152, v158, i32(v145), 1);
                                            v167 = i32(v146);
                                            i8(v146 + 0x18) = u8(v154 + v167 - 3);
                                            call(f_002088B8, 0x20AC98, v152, v167, i32(v145), 2);
                                            v181 = u8(v154 + i32(v146) - 2);
                                            v182 = j < i32(0x3D1A60);
                                            i8(v146 + 0x1A) = 0xFF;
                                            i8(v146 + 0x19) = v181;
                                            if (v182 == 0) {
                                                v141 = i32(frame.sp + 0x381C);
                                                break;
                                            }
                                        }
                                    }
                                    k = 0;
                                    for (;;) {
                                        v187 = k * 0x20 + v141;
                                        v188 = k * 4 + i32(frame.sp + 0x3814);
                                        v192 = u8(v187 + 1);
                                        i8(v188) = u8(v187);
                                        i8(v188 + 1) = v192;
                                        i8(v188 + 2) = u8(v187 + 2);
                                        ++k;
                                        i8(v188 + 3) = u8(v187 + 3);
                                        if (k >= 0x100) {
                                            v198 = d * e;
                                            v199 = 0;
                                            if (v198 > 0) {
                                                for (;;) {
                                                    v204 = i32(0x3D1A60);
                                                    v205 = v199 * 4 + i32(frame.sp + 0x3810);
                                                    v206 = i32(frame.sp + 0x3820);
                                                    v207 = u8(v205 + 2);
                                                    v210 = u8(v205 + 1);
                                                    i8(frame.sp + 0x3800) = u8(v205);
                                                    i8(frame.sp + 0x3801) = v210;
                                                    i8(frame.sp + 0x3802) = v207;
                                                    if (v204 != 1) {
                                                        v211 = b + v199;
                                                        v213 = v199 + 1;
                                                        for (;;) {
                                                            if ((uint32_t)u8(frame.sp + i32(v206 + 8) + 0x3800) < (uint32_t)u8(v206 + 0xC)) {
                                                                if (i32(v206 + 0x10) != 0) {
                                                                    v220 = i32(v206);
                                                                    break;
                                                                }
                                                                v206 = i32(v206);
                                                            } else {
                                                                if (i32(v206 + 0x14) != 0) {
                                                                    v220 = i32(v206 + 4);
                                                                    break;
                                                                }
                                                                v206 = i32(v206 + 4);
                                                            }
                                                        }
                                                        v212 = u8(v220 + 0x1C);
                                                    } else {
                                                        v211 = b + v199;
                                                        v212 = 0;
                                                        v213 = v199 + 1;
                                                    }
                                                    v199 = v213;
                                                    v198 = v199 < d * e;
                                                    i8(v211) = v212;
                                                    if (v198 == 0) break;
                                                }
                                            }
                                            v225 = i32(frame.sp + 0x3818);
                                            if (v225 != 0) v198 = call(f_0012DC38, 0x20ADD8, v225);
                                            return ret(v198);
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
}
DECOMP_PORT(0020A810, kDiffNoResult)

static void decomp_0020AE08(void) {
    Frame frame(0xB0);
    int32_t v15 = call(f_0012E7D0, 0x20AE44, 0x80000, 0x405DC0 /* "input" */);
    i32(frame.sp) = call(f_0012E7D0, 0x20AE58, 0x80000, 0x405DC8 /* "output" */);
    int32_t v28 = call(f_0012E7D0, 0x20AE6C, 0xC, 0x405DD0);
    i32(frame.sp + 4) = v28;
    i32(v28) = i32(frame.sp);
    i32(frame.sp + 8) = call(f_0012E7D0, 0x20AE88, 0x300, 0x405DA0 /* "palette" */);
    int32_t v42 = 0;
    int32_t v44 = v15;
    for (;;) {
        int32_t v49 = v42 + 1;
        int32_t v50 = v42 + 2;
        int32_t v51 = v42 + 3;
        i8(v44 + 3) = 0xFF;
        int32_t v54 = v44 + 0xC;
        i8(v44 + 2) = modulo(modulo(v42, 0x1B1), 0xFF);
        i8(v44 + 1) = modulo(modulo(v42, 0x159), 0xFF);
        int32_t v82 = modulo(v42, 0xFF);
        v42 += 4;
        i8(v44) = v82;
        i8(v44 + 4) = modulo(v49, 0xFF);
        i8(v44 + 7) = 0xFF;
        i8(v44 + 5) = modulo(modulo(v49, 0x159), 0xFF);
        i8(v44 + 6) = modulo(modulo(v49, 0x1B1), 0xFF);
        i8(v44 + 8) = modulo(v50, 0xFF);
        i8(v44 + 9) = modulo(modulo(v50, 0x159), 0xFF);
        i8(v44 + 0xB) = 0xFF;
        i8(v44 + 0xA) = modulo(modulo(v50, 0x1B1), 0xFF);
        i8(v44 + 0xC) = modulo(v51, 0xFF);
        i8(v54 + 3) = 0xFF;
        v44 += 0x10;
        i8(v54 + 1) = modulo(modulo(v51, 0x159), 0xFF);
        i8(v54 + 2) = modulo(modulo(v51, 0x1B1), 0xFF);
        if (0x1FFFF < v42) {
            call(f_002096C0, 0x20AFC4, v15, i32(frame.sp + 4), 1, i32(frame.sp + 8));
            call(f_0012DC38, 0x20AFCC, i32(frame.sp + 4));
            int32_t v123 = i32(frame.sp);
            if (v15 != 0) {
                call(f_0012DC38, 0x20AFDC, v15);
                v123 = i32(frame.sp);
            }
            int32_t v128 = i32(frame.sp + 8);
            if (v123 != 0) {
                v123 = call(f_0012DC38, 0x20AFF0, v123);
                v128 = i32(frame.sp + 8);
            }
            if (v128 == 0) return ret(v123);
            return tail(frame, f_0012DC38, v128);
        }
    }
}
DECOMP_PORT(0020AE08, 0)

static void decomp_0020B058(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x20B06C, 0x4951A0));
}
DECOMP_PORT(0020B058, 0)

static void decomp_0020B078(void) {
    int32_t v32 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v33;
    int32_t v4;
    int32_t v9;
    int32_t v11;
    int32_t v12;
    int32_t v15;
    int32_t v18;
    int32_t v27;
    v4 = d * e;
    v9 = 0;
    if (v4 > 0) {
        v11 = self;
        v12 = v4 & 3;
        if (v4 > 0) {
            if (v12 == 0) {
                v27 = b + v9;
                goto L20B124;
            }
            v15 = b + v9;
            if (v12 < 2) goto L20B0F8;
            v18 = b + v9;
            if (v12 >= 3) {
                v9 = 1;
                i32(v11) = i32(u8(b) * 4 + c);
                v11 += 4;
                v18 = b + 1;
            }
            ++v9;
            i32(v11) = i32(u8(v18) * 4 + c);
            v11 += 4;
        }
        v15 = b + v9;
L20B0F8:
        ++v9;
        v32 = i32(u8(v15) * 4 + c);
        i32(v11) = v32;
        v11 += 4;
        if (v9 >= v4) return ret(v32);
L20B120:
        for (;;) {
            v27 = b + v9;
            break;
        }
L20B124:
        v33 = v9 + b;
        v9 += 4;
        i32(v11) = i32(u8(v27) * 4 + c);
        i32(v11 + 4) = i32(u8(v33 + 1) * 4 + c);
        i32(v11 + 8) = i32(u8(v33 + 2) * 4 + c);
        v32 = u8(v33 + 3) * 4 + c;
        i32(v11 + 0xC) = i32(v32);
        v11 += 0x10;
        if (v9 < v4) goto L20B120;
    }
    return ret(v32);
}
DECOMP_PORT(0020B078, kDiffNoResult)
