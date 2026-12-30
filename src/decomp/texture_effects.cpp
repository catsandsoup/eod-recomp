// Textures changed while the game runs: blended, recoloured, turned into another format.
// Names it looks up (settings, widgets, parts): texfx, DXT3, unsupported.
// State: 0x3DC0C0, 0x3DC0C4, 0x4222B0, 0x3DC0A8, 0x3DC114, 0x3DC118.
// Called by: effects, fire.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/fireworks.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_001326F8(void), f_00134DD0(void), f_002F00B8(void), f_003110D0(void);
void f_00311480(void), f_00311510(void), f_00311E18(void), f_003120A0(void), f_00312218(void), f_003125B0(void), f_00312860(void);
void f_00312868(void), f_00312A48(void), f_00312F38(void), f_00312F88(void), f_00313180(void), f_00313898(void), f_00313C78(void);
void f_00313C88(void), f_00314370(void), f_00314380(void), f_00314640(void), f_00314650(void), f_00314660(void), f_003146C0(void);
void f_00314790(void), f_003147A0(void), f_003147C0(void), f_00319280(void), f_00319470(void), f_00319578(void), f_00319938(void);
void f_00319E00(void), f_0031A100(void), f_0031A1F0(void), f_0031A398(void), f_0031A4F0(void), f_0031A5E8(void), f_0031A790(void);
void f_00331DF0(void), f_00331E48(void), f_0033C6C8(void), f_0033C6F8(void), f_0033C868(void), f_0033C898(void), f_0033C968(void);
void f_0033CA08(void), f_0033CA18(void), f_0034DFE0(void), f_0034F710(void), f_0034F760(void), f_00354E28(void), f_00354E78(void);
void f_00359540(void), f_003596F0(void), f_00359898(void), f_00359908(void), f_003A5D88(void), f_003A5E1C(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// TextureEffectCopyPalette
static void decomp_00311178(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self) != 3) return ret(3);
    return tail(f_00311E18, self, b);
}
DECOMP_PORT(00311178, 0)

// TextureEffectSetUp
static void decomp_00311198(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v26;
    if (call(f_003147A0, 0x3111B4, self) == 0) {
        v16 = i32(b + 8);
    } else {
        call(f_003110D0, 0x3111C4, self);
        v16 = i32(b + 8);
    }
    int32_t v18 = i32(b);
    i32(self + 8) = v16;
    i32(self) = v18;
    int32_t v20 = i32(b + 0xC);
    int32_t v21 = i32(b);
    i32(self + 4) = i32(b + 4);
    i32(self + 0xC) = v20;
    if (v21 == 2) return tail(frame, f_00313C78);
    if (v21 >= 3) {
        if (v21 < 5) return tail(frame, f_003120A0, self, b);
        v26 = i32(b);
    } else {
        if (v21 == 1) return tail(frame, f_003146C0, self, b);
        v26 = i32(b);
    }
    return tail(frame, f_00331DF0, 0x422058 /* "texfx: Unknown canvas type %d (line %d)" */, v26, 0x13F);
}
DECOMP_PORT(00311198, 0)

// TextureEffectBlend
static void decomp_00311288(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v67;
    if (i32(self) == 4 && i32(self + 0x3C) != f) call(f_00331DF0, 0x3112F8, 0x4220B0 /* "texfx: can't blend an xlat canvas onto a non-matching textur" */, b, c, d, e, f, x0, x1);
    int32_t v38 = call(f_00354E78, 0x311300, f);
    int32_t v53 = to_int(x0 * to_float(i32(v38)) + 0.5f);
    int32_t v55 = to_int(x1 * to_float(i32(v38 + 4)) + 0.5f);
    int32_t v57 = call(f_003147C0, 0x311344, u8(v38 + 0xC));
    if (v57 == 1) {
        call(f_00312F38, 0x311424, self, b, c, d, e, v38, v53, v55);
    } else {
        if (v57 >= 2) {
            if (v57 == 0x10) {
                call(f_00314380, 0x3113A8, self, b, c, d, e, v38, v53, v55);
                return tail(frame, f_00354E28);
            }
            if (v57 == 0x11) {
                call(f_00314660, 0x3113D0, self);
                return tail(frame, f_00354E28);
            }
            v67 = u8(v38 + 0xC);
        } else {
            if (v57 == 0) {
                call(f_003125B0, 0x3113F8, self, b, c, d, e, v38, v53, v55);
                return tail(frame, f_00354E28);
            }
            v67 = u8(v38 + 0xC);
        }
        int32_t v84 = call(f_003147C0, 0x311438, v67);
        call(f_00331DF0, 0x311448, 0x421FC0 /* "texfx: Unsupported texture type 0x%x (line %d)" */, v84, 0x174);
    }
    return tail(frame, f_00354E28);
}
DECOMP_PORT(00311288, 0)

// PaletteUnpack
static void decomp_00311480(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = u8(self + 0xC) & 0xF7;
    int32_t v4 = 0x10;
    if (v3 != 0) {
        v3 ^= 1;
        v4 = v3 != 0 ? 0 : 0x100;
    }
    i32(c) = v4;
    if (v4 > 0) {
        int32_t i = 0;
        if (v4 != 0) {
            for (;;) {
                int32_t v9 = i & 8;
                int32_t v10 = i & 0x10;
                int32_t v13 = i & -25;
                ++i;
                i32(b) = i32(((v9 * 2) | (v10 >> 1) | v13) * 4 + i32(self + 0x18));
                v3 = i < i32(c);
                b += 4;
                if (v3 == 0) break;
            }
        }
    }
    return ret(v3);
}
DECOMP_PORT(00311480, kDiffNoResult)

// TextureEffectPutBack
static void decomp_00311510(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v2;
    int32_t v4;
    int32_t v135;
    int32_t v137;
    int32_t v144;
    int32_t v151;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v159;
    int32_t v36;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v167;
    int32_t v169;
    int32_t v45;
    int32_t i;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v176;
    int32_t v52;
    int32_t v183;
    int32_t v191;
    int32_t v64;
    int32_t v193;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v89;
    int32_t v91;
    int32_t v92;
    int32_t v94;
    int32_t v103;
    int32_t v105;
    int32_t v112;
    int32_t v119;
    int32_t v127;
    v2 = 0;
    v4 = 0;
    v29 = i32(self + 8);
    v30 = 0;
    v31 = i32(self + 0x14);
    v32 = 0;
    v36 = 0;
    if (f <= 0) {
        v39 = i32(self + 0x48);
        v40 = b * 4;
        v41 = i32(self + 0x40);
        v42 = self + 0x14;
        v64 = e * f;
    } else {
        v39 = i32(self + 0x48);
        v40 = b * 4;
        v41 = i32(self + 0x40);
        v42 = self + 0x14;
        v45 = v32 * v29;
        for (;;) {
            i = 0;
            v47 = v45 + (v31 + c * e + d * f * v29);
            if (e <= 0) {
                ++v32;
            } else {
                v48 = v32 + 1;
                for (;;) {
                    v49 = u8(v47);
                    ++i;
                    ++v47;
                    v52 = v41 + v49 * 4;
                    v36 += u8(v52 + 3);
                    v2 += u8(v52 + 2);
                    v4 += u8(v52 + 1);
                    v30 += u8(v52);
                    if (i >= e) {
                        v32 = v48;
                        break;
                    }
                }
            }
            v45 = v32 * v29;
            if (v32 >= f) {
                v64 = e * f;
                break;
            }
        }
    }
    v73 = 1;
    v74 = 0xF4240;
    v75 = 0;
    i8(frame.sp + 2) = quotient(v2, v64);
    i8(frame.sp + 3) = quotient(v36, v64);
    i8(frame.sp + 1) = quotient(v4, v64);
    i8(frame.sp) = quotient(v30, v64);
    v89 = i32(v42 + v40);
    i32(frame.sp + 0x10) = i32(frame.sp);
    v91 = v89 + c;
    v92 = v91 + d * (v29 >> (b & 0x1F));
    if (1 < v39) {
        v94 = v41 + 4;
        if (v39 < 2 || ((v39 - 1) & 1) != 0) {
            i32(frame.sp + 0x20) = i32(frame.sp + 0x10);
            i32(frame.sp + 0x30) = i32(v41 + 4);
            v103 = u8(frame.sp + 0x23) - u8(frame.sp + 0x33);
            v105 = u8(frame.sp + 0x22) - u8(frame.sp + 0x32);
            v112 = u8(frame.sp + 0x20) - u8(frame.sp + 0x30);
            v119 = u8(frame.sp + 0x21) - u8(frame.sp + 0x31);
            v127 = v105 * v105 + v103 * v103 * 3 + (v112 * v112 + v119 * v119);
            v73 = 2;
            if (v127 < v74) {
                v74 = v127;
                v75 = 1;
            }
            v91 = v73 < v39;
            v94 = v41 + 8;
            if (v91 == 0) goto L311858;
        }
        for (;;) {
            i32(frame.sp + 0x20) = i32(frame.sp + 0x10);
            i32(frame.sp + 0x30) = i32(v94);
            v135 = u8(frame.sp + 0x23) - u8(frame.sp + 0x33);
            v137 = u8(frame.sp + 0x22) - u8(frame.sp + 0x32);
            v144 = u8(frame.sp + 0x20) - u8(frame.sp + 0x30);
            v151 = u8(frame.sp + 0x21) - u8(frame.sp + 0x31);
            v159 = v137 * v137 + v135 * v135 * 3 + (v144 * v144 + v151 * v151);
            if (v159 < v74) {
                v74 = v159;
                v75 = v73;
            }
            i32(frame.sp + 0x20) = i32(frame.sp + 0x10);
            i32(frame.sp + 0x30) = i32(v94 + 4);
            v167 = u8(frame.sp + 0x23) - u8(frame.sp + 0x33);
            v169 = u8(frame.sp + 0x22) - u8(frame.sp + 0x32);
            v176 = u8(frame.sp + 0x20) - u8(frame.sp + 0x30);
            v183 = u8(frame.sp + 0x21) - u8(frame.sp + 0x31);
            v191 = v169 * v169 + v167 * v167 * 3 + (v176 * v176 + v183 * v183);
            v193 = v73 + 1;
            if (v191 < v74) {
                v74 = v191;
                v75 = v193;
            }
            v73 += 2;
            v91 = v73 < v39;
            v94 += 8;
            if (v91 == 0) break;
        }
    }
L311858:
    i8(v92) = v75;
    return ret(v91);
}
DECOMP_PORT(00311510, kDiffNoResult)

// TextureHalve
static void decomp_00311888(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v65;
    int32_t v67;
    int32_t v5;
    int32_t v70;
    int32_t v71;
    int32_t v16;
    int32_t v18;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v29;
    int32_t i;
    int32_t v31;
    int32_t v36;
    int32_t v43;
    int32_t v44;
    int32_t v49;
    int32_t v50;
    int32_t j;
    int32_t v57;
    int32_t v60;
    int32_t v62;
    v5 = 0;
    v16 = 0;
    v18 = c;
    v20 = 0;
    v24 = i32(e);
    v25 = i32(d);
    v26 = v24;
    v27 = v25;
    if (v24 > 0) {
        v29 = v24;
        for (;;) {
            i = 0;
            if (v25 <= 0) {
                ++v20;
            } else {
                v31 = v20 + 1;
                for (;;) {
                    v36 = i < v27;
                    if (u8(u8(v18) * 4 + self + 3) != 0) {
                        v27 = v36 != 0 ? i : v27;
                        v5 = v5 < i ? i : v5;
                        v24 = v20 < v24 ? v20 : v24;
                        v16 = v16 < v20 ? v20 : v16;
                    }
                    ++i;
                    ++v18;
                    if (i >= v25) {
                        v20 = v31;
                        break;
                    }
                }
            }
            if (v20 >= v29) break;
        }
    }
    v43 = v5 - v27;
    if (v27 == 0) {
        v44 = v16 - v24;
        if (v24 != 0) goto L31198C;
        v43 = v5 - v27;
        if (v5 != v25 - 1) goto L31198C;
        v43 = v5 - v27;
        if (v16 == v26 - 1) return ret(v43);
    }
    v44 = v16 - v24;
L31198C:
    v49 = v43 + 1;
    v50 = v44 + 1;
    j = 0;
    v57 = call(f_0012E7D0, 0x3119AC, v49 * v50, 0x4221D8 /* "reduced mip" */);
    v60 = i32(d);
    v62 = c + v27;
    v65 = v24 * v60;
    if (v50 > 0) {
        v67 = v57;
        for (;;) {
            v70 = j * v60;
            v71 = v67;
            ++j;
            v67 += v49;
            call(f_003A5E1C, 0x3119E4, v71, v70 + (v62 + v65), v49);
            if (j >= v50) break;
            v60 = i32(d);
        }
    }
    v43 = call(f_003A5E1C, 0x311A04, c, v57, v49 * v50);
    if (v57 == 0) {
        i32(d) = v49;
    } else {
        v43 = call(f_0012DC38, 0x311A14, v57);
        i32(d) = v49;
    }
    i32(e) = v50;
    return ret(v43);
}
DECOMP_PORT(00311888, 0)

// PaletteEffectInit
static void decomp_00311A50(void) {
    Frame frame(0x4C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v147;
    int32_t v29;
    int32_t v162;
    int32_t v52;
    int32_t v106;
    i32(frame.sp + 0x400) = 0;
    call(f_00311480, 0x311A98, b, frame.sp, frame.sp + 0x400);
    int32_t v22 = i32(b);
    i32(self + 4) = 0x20;
    i32(self + 8) = v22;
    i32(self) = 3;
    i32(self + 0xC) = i32(b + 4);
    int32_t v27 = i32(b);
    if (v27 != 1) {
        if (v27 != 2) {
            if (v27 != 4) {
                if (v27 != 8) {
                    v29 = 4;
                    if (v27 != 0x10) {
                        if (v27 != 0x20) {
                            if (v27 != 0x40) {
                                if (v27 != 0x80) {
                                    if (v27 != 0x100) {
                                        if (v27 != 0x200) {
                                            v29 = -1;
                                            call(f_00331DF0, 0x311B64, 0x422198 /* "texfx: %d is not a valid power of 2" */, v27, 0x20);
                                        } else {
                                            v29 = 9;
                                        }
                                    } else {
                                        v29 = 8;
                                    }
                                } else {
                                    v29 = 7;
                                }
                            } else {
                                v29 = 6;
                            }
                        } else {
                            v29 = 5;
                        }
                    }
                } else {
                    v29 = 3;
                }
            } else {
                v29 = 2;
            }
        } else {
            v29 = 1;
        }
    } else {
        v29 = 0;
    }
    int32_t v48 = i32(b + 4);
    if (v48 != 1) {
        if (v48 != 2) {
            if (v48 != 4) {
                if (v48 != 8) {
                    if (v48 != 0x10) {
                        if (v48 != 0x20) {
                            if (v48 != 0x40) {
                                if (v48 != 0x80) {
                                    if (v48 != 0x100) {
                                        if (v48 != 0x200) {
                                            call(f_00331DF0, 0x311C18, 0x422198 /* "texfx: %d is not a valid power of 2" */, v48);
                                            v52 = -1;
                                        } else {
                                            v52 = 9;
                                        }
                                    } else {
                                        v52 = 8;
                                    }
                                } else {
                                    v52 = 7;
                                }
                            } else {
                                v52 = 6;
                            }
                        } else {
                            v52 = 5;
                        }
                    } else {
                        v52 = 4;
                    }
                } else {
                    v52 = 3;
                }
            } else {
                v52 = 2;
            }
        } else {
            v52 = 1;
        }
    } else {
        v52 = 0;
    }
    int32_t v74 = i32(frame.sp + 0x400);
    i32(self + 0x10) = v52 >= v29 ? v29 : v52;
    int32_t v80 = 0;
    int32_t v81 = call(f_0012E7D0, 0x311C40, v74 * 4, 0x422228 /* "texfx palette" */);
    int32_t v84 = i32(frame.sp + 0x400);
    i32(self + 0x40) = v81;
    call(f_003A5E1C, 0x311C58, v81, frame.sp, v84 * 4);
    i32(self + 0x48) = i32(frame.sp + 0x400);
    int32_t v99 = call(f_0012E7D0, 0x311C7C, i32(self + 8) * i32(self + 0xC), 0x422238 /* "texfx pal mip" */);
    int32_t v102 = i32(b + 4);
    int32_t v103 = v99;
    i32(self + 0x14) = v99;
    if (v102 > 0) {
        int32_t v104 = i32(b);
        for (;;) {
            int32_t i = 0;
            if (v104 <= 0) {
                v106 = v80 + 1;
            } else {
                v106 = v80 + 1;
                for (;;) {
                    int32_t v111 = call(f_00359540, 0x311CB4, b, i, v80, 0);
                    ++i;
                    v104 = i32(b);
                    i8(v103) = v111;
                    ++v103;
                    if (i >= v104) {
                        v102 = i32(b + 4);
                        break;
                    }
                }
            }
            v80 = v106;
            if (v80 >= v102) break;
        }
    }
    int32_t v117 = 1;
    int32_t v120 = self + 0x14;
    if (1 < i32(self + 0x10)) {
        i32(frame.sp + 0x404) = v120;
        int32_t v121 = i32(self + 8);
        for (;;) {
            int32_t v124 = 0;
            int32_t v126 = i32(frame.sp + 0x404);
            int32_t v134 = call(f_0012E7D0, 0x311D38, (v121 >> (v117 & 0x1F)) * (i32(self + 0xC) >> (v117 & 0x1F)), 0x422238 /* "texfx pal mip" */);
            int32_t v137 = i32(self + 8);
            int32_t v138 = i32(self + 0xC);
            int32_t v139 = v137 >> (v117 & 0x1F);
            int32_t v140 = v138 >> (v117 & 0x1F);
            int32_t v145 = quotient(v137, v139);
            i32(v126 + v117 * 4) = v134;
            if (v140 <= 0) {
                v147 = v117 + 1;
                v162 = i32(self + 0x10);
            } else {
                v147 = v117 + 1;
                for (;;) {
                    int32_t j = 0;
                    if (v139 <= 0) {
                        ++v124;
                    } else {
                        int32_t v149 = v124 + 1;
                        for (;;) {
                            int32_t v150 = j;
                            i32(frame.sp + 0x410) = v145;
                            ++j;
                            call(f_00311510, 0x311D9C, self, v117, v150, v124, v145, quotient(v138, v140));
                            v145 = i32(frame.sp + 0x410);
                            if (j >= v139) {
                                v124 = v149;
                                break;
                            }
                        }
                    }
                    if (v124 >= v140) {
                        v162 = i32(self + 0x10);
                        break;
                    }
                }
            }
            v117 = v147;
            v120 = v117 < v162;
            if (v120 == 0) break;
            v121 = i32(self + 8);
        }
    }
    return ret(v120);
}
DECOMP_PORT(00311A50, kDiffNoResult)

// IndexEffectInit
static void decomp_00311E18(void) {
    Frame frame(0x4E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v88;
    int32_t v39;
    int32_t v14 = call(f_00354E78, 0x311E48, b);
    i32(frame.sp + 0x460) = 0;
    call(f_00311480, 0x311E5C, v14, frame.sp, frame.sp + 0x460);
    i32(self + 0x3C) = b;
    i32(self) = 4;
    int32_t v28 = call(f_0012E7D0, 0x311E7C, i32(self + 0x48) * 0x100, 0x422248 /* "texfx xlat tab" */);
    int32_t v31 = i32(self + 0x48);
    int32_t v32 = v28;
    i32(self + 0x44) = v28;
    int32_t v33 = 0;
    if (v31 > 0) {
        int32_t v34 = i32(frame.sp + 0x460);
        for (;;) {
            int32_t v35 = 0;
            if (v34 <= 0) {
                v39 = v32 + 0x100;
                ++v33;
            } else {
                int32_t v36 = i32(self + 0x40);
                int32_t v37 = v33 + 1;
                int32_t v38 = v33 * 4;
                v39 = v32 + 0x100;
                int32_t v40 = v38 + v36;
                for (;;) {
                    i32(frame.sp + 0x410) = i32(v40);
                    i32(frame.sp + 0x420) = i32(v35 * 4 + frame.sp);
                    int32_t v47 = 1;
                    int32_t v48 = u8(frame.sp + 0x413);
                    int32_t v51 = 0xF4240;
                    int32_t v55 = (0x80 - v48) & 0xFF;
                    int32_t v75 = i32(frame.sp + 0x460);
                    i8(frame.sp + 0x403) = u8(frame.sp + 0x423);
                    i8(frame.sp + 0x402) = (u8(frame.sp + 0x412) * v48 + u8(frame.sp + 0x422) * v55) >> 7;
                    i8(frame.sp + 0x400) = (u8(frame.sp + 0x410) * v48 + u8(frame.sp + 0x420) * v55) >> 7;
                    i8(frame.sp + 0x401) = (u8(frame.sp + 0x411) * v48 + u8(frame.sp + 0x421) * v55) >> 7;
                    i32(frame.sp + 0x430) = i32(frame.sp + 0x400);
                    int32_t v87 = 0;
                    if (1 >= v75) {
                        v88 = v35 + 1;
                        i8(v32 + v35) = v87;
                    } else {
                        v88 = v35 + 1;
                        int32_t v89 = v32 + v35;
                        int32_t v90 = v47 * 4;
                        for (;;) {
                            i32(frame.sp + 0x440) = i32(frame.sp + 0x430);
                            i32(frame.sp + 0x450) = i32(v90 + frame.sp);
                            int32_t v98 = u8(frame.sp + 0x443) - u8(frame.sp + 0x453);
                            int32_t v100 = u8(frame.sp + 0x442) - u8(frame.sp + 0x452);
                            int32_t v107 = u8(frame.sp + 0x440) - u8(frame.sp + 0x450);
                            int32_t v114 = u8(frame.sp + 0x441) - u8(frame.sp + 0x451);
                            int32_t v122 = v100 * v100 + v98 * v98 * 3 + (v107 * v107 + v114 * v114);
                            if (v122 >= v51) {
                                ++v47;
                            } else {
                                v51 = v122;
                                v87 = v47;
                                ++v47;
                            }
                            v90 = v47 * 4;
                            if (v47 >= v75) {
                                i8(v89) = v87;
                                break;
                            }
                        }
                    }
                    v35 = v88;
                    v34 = i32(frame.sp + 0x460);
                    v40 = v38 + v36;
                    if (v35 >= v34) {
                        v33 = v37;
                        break;
                    }
                }
            }
            v32 = v39;
            if (v33 >= v31) break;
        }
    }
    return ret(call(f_00354E28, 0x312078));
}
DECOMP_PORT(00311E18, 0)

// TextureEffectCopyLevels
static void decomp_003120A0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x10) = i32(b + 0x10);
    int32_t i = 0;
    if (i32(b + 0x10) > 0) {
        int32_t v22 = i32(b + 8);
        for (;;) {
            int32_t v23 = i * 4;
            int32_t v31 = (v22 >> (i & 0x1F)) * (i32(b + 0xC) >> (i & 0x1F));
            ++i;
            int32_t v33 = call(f_0012E7D0, 0x312120, v31, 0x422238 /* "texfx pal mip" */);
            i32(self + v23 + 0x14) = v33;
            call(f_003A5E1C, 0x312138, v33, i32(b + v23 + 0x14), v31);
            if (i >= i32(b + 0x10)) break;
            v22 = i32(b + 8);
        }
    }
    i32(self + 0x3C) = i32(b + 0x3C);
    i32(self + 0x48) = i32(b + 0x48);
    int32_t v51 = call(f_0012E7D0, 0x31216C, i32(b + 0x48) * 4, 0x422228 /* "texfx palette" */);
    i32(self + 0x40) = v51;
    int32_t v58 = call(f_003A5E1C, 0x312184, v51, i32(b + 0x40), i32(b + 0x48) * 4);
    if (i32(b + 0x44) == 0) {
        i32(self + 0x44) = 0;
        return ret(v58);
    }
    int32_t v66 = call(f_0012E7D0, 0x3121A4, i32(b + 0x48) * 0x100, 0x422258 /* "texfx xlat tax" */);
    i32(self + 0x44) = v66;
    return tail(frame, f_003A5E1C, v66, i32(b + 0x44), i32(b + 0x48) * 0x100);
}
DECOMP_PORT(003120A0, 0)

// PaletteEffectBlend
static void decomp_00312218(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v128;
    int32_t v2;
    int32_t v130;
    int32_t v132;
    int32_t v135;
    int32_t v136;
    int32_t v138;
    int32_t v141;
    int32_t v15;
    int32_t v144;
    int32_t v145;
    int32_t v18;
    int32_t v146;
    int32_t v149;
    int32_t v150;
    int32_t v151;
    int32_t v25;
    int32_t v153;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v155;
    int32_t v160;
    int32_t i;
    int32_t v36;
    int32_t v39;
    int32_t v170;
    int32_t v55;
    int32_t j;
    int32_t v58;
    int32_t v61;
    int32_t v78;
    int32_t k;
    int32_t v82;
    int32_t v85;
    int32_t v102;
    int32_t v103;
    int32_t v105;
    int32_t v106;
    int32_t v107;
    int32_t v110;
    int32_t v113;
    int32_t v116;
    int32_t v122;
    v2 = 0x10;
    i32(frame.sp + 0x14) = f;
    i32(frame.sp) = self;
    v15 = u8(f + 0xC);
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    v18 = v15 & 0xF7;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = e;
    i32(frame.sp + 0x18) = g;
    i32(frame.sp + 0x1C) = h;
    if (v18 != 0) v2 = v18 != 1 ? 0 : 0x100;
    v25 = i32(frame.sp);
    v27 = i32(v25 + 0x48);
    v28 = i32(i32(frame.sp + 0x14) + 0x18);
    v29 = v2 - v27;
    v30 = i32(v25 + 0x40);
    if (v29 >= 0) {
        if ((~v29 & 1) != 0) {
            i = 0;
            v36 = v30;
            for (;;) {
                v39 = v29 + i;
                if (i >= v27) {
                    v55 = v29;
                    goto L312408;
                }
                if (call(f_003A5D88, 0x312300, v28 + (((v39 & 8) * 2) | ((v39 & 0x10) >> 1) | (v39 & -25)) * 4, v36, 4) != 0) {
                    --v29;
                    if (v29 >= 0) break;
                    v55 = -1;
                    goto L312408;
                }
                v36 += 4;
                ++i;
            }
        }
L312324:
        for (;;) {
            j = 0;
            v58 = v30;
            for (;;) {
                v61 = v29 + j;
                if (j >= v27) {
                    v55 = v29;
                    goto L312408;
                }
                if (call(f_003A5D88, 0x312370, v28 + (((v61 & 8) * 2) | ((v61 & 0x10) >> 1) | (v61 & -25)) * 4, v58, 4) == 0) {
                    v58 += 4;
                    ++j;
                } else {
                    v78 = v29 - 1;
                    k = 0;
                    v82 = v30;
                    for (;;) {
                        v85 = v78 + k;
                        if (k >= v27) {
                            v55 = v78;
                            goto L312408;
                        }
                        if (call(f_003A5D88, 0x3123E0, v28 + (((v85 & 8) * 2) | ((v85 & 0x10) >> 1) | (v85 & -25)) * 4, v82, 4) != 0) {
                            v29 -= 2;
                            if (v29 >= 0) goto L312324;
                            goto L312404;
                        }
                        v82 += 4;
                        ++k;
                    }
                }
            }
        }
    }
L312404:
    v55 = -1;
L312408:
    v102 = 0;
    v103 = i32(i32(frame.sp) + 0x10);
    v105 = i32(i32(frame.sp + 0x14) + 8);
    v106 = v105 < v103;
    v107 = v106 == 0 ? v103 : v105;
    i32(frame.sp + 0x20) = v107;
    if (v107 > 0) {
        i32(frame.sp + 0x24) = i32(frame.sp) + 0x14;
        v110 = i32(frame.sp);
        for (;;) {
            v113 = i32(frame.sp + 0x14);
            v116 = i32(v110 + 8) >> (v102 & 0x1F);
            v122 = i32(frame.sp + 0x1C) >> (v102 & 0x1F);
            v128 = (i32(v113 + 4) >> (v102 & 0x1F)) - v122;
            v130 = v122;
            v132 = i32(frame.sp + 0x18) >> (v102 & 0x1F);
            v135 = (i32(v113) >> (v102 & 0x1F)) - v132;
            v136 = i32(frame.sp + 0xC) >> (v102 & 0x1F);
            v138 = i32(frame.sp + 0x10) >> (v102 & 0x1F);
            v141 = v135 < v136 ? v135 : v136;
            v144 = v122 + (v128 >= v138 ? v138 : v128);
            v145 = v116 - v141;
            v146 = v132 + v141;
            v149 = i32(i32(frame.sp + 0x24) + v102 * 4) + (i32(frame.sp + 8) >> (v102 & 0x1F)) * v116 + (i32(frame.sp + 4) >> (v102 & 0x1F));
            if (v130 >= v144) {
                v150 = v102 + 1;
                v170 = i32(frame.sp + 0x20);
            } else {
                v150 = v102 + 1;
                for (;;) {
                    v151 = v132;
                    v153 = v130 + 1;
                    if (v151 >= v146) {
                        v130 = v153;
                    } else {
                        for (;;) {
                            v155 = u8(v149);
                            v160 = v55 + v155;
                            if (u8(v155 * 4 + i32(i32(frame.sp) + 0x40) + 3) != 0) {
                                i32(frame.sp + 0x30) = v145;
                                i32(frame.sp + 0x40) = v144;
                                call(f_003596F0, 0x31252C, i32(frame.sp + 0x14), v132, v130, v102, v160);
                                v144 = i32(frame.sp + 0x40);
                                v145 = i32(frame.sp + 0x30);
                            }
                            ++v151;
                            ++v149;
                            if (v151 >= v146) {
                                v130 = v153;
                                break;
                            }
                        }
                    }
                    v149 += v145;
                    if (v130 >= v144) {
                        v170 = i32(frame.sp + 0x20);
                        break;
                    }
                }
            }
            v102 = v150;
            v106 = v102 < v170;
            v110 = i32(frame.sp);
            if (v106 == 0) break;
        }
    }
    return ret(v106);
}
DECOMP_PORT(00312218, kDiffNoResult)

// PaletteEffectPaste
static void decomp_003125B0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v116;
    int32_t v3 = self;
    i32(frame.sp) = b;
    int32_t v18 = i32(v3);
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    i32(frame.sp + 0xC) = e;
    i32(frame.sp + 0x10) = g;
    i32(frame.sp + 0x14) = h;
    if (v18 == 3) return tail(frame, f_00312218, v3, i32(frame.sp), i32(frame.sp + 4), i32(frame.sp + 8), i32(frame.sp + 0xC), f, i32(frame.sp + 0x10), i32(frame.sp + 0x14));
    if (v18 != 4) return tail(frame, f_00331DF0, 0x422268 /* "texfx: fxFormat %d is incompatible with tex_type 0x%x (line " */, v18, u8(f + 0xC) & 0xF7, 0x3BB, e, f, g, h);
    int32_t v44 = i32(v3 + 0x10);
    int32_t v45 = 0;
    int32_t v46 = i32(f + 8);
    i32(frame.sp + 0x18) = v44;
    int32_t v47 = v46 < v44;
    int32_t v49 = v47 != 0 ? v46 : (int32_t)i32(frame.sp + 0x18);
    i32(frame.sp + 0x18) = v49;
    if (v49 > 0) {
        i32(frame.sp + 0x28) = v3 + 0x14;
        int32_t v51 = i32(frame.sp + 4);
        for (;;) {
            int32_t v56 = i32(frame.sp + 0x14) >> (v45 & 0x1F);
            int32_t v57 = i32(frame.sp + 0x10) >> (v45 & 0x1F);
            int32_t v59 = i32(frame.sp + 8) >> (v45 & 0x1F);
            int32_t v62 = v56;
            int32_t v68 = (i32(f + 4) >> (v45 & 0x1F)) - v56;
            int32_t v69 = i32(i32(frame.sp + 0x28) + v45 * 4);
            int32_t v70 = i32(v3 + 8) >> (v45 & 0x1F);
            int32_t v71 = i32(frame.sp + 0xC) >> (v45 & 0x1F);
            int32_t v74 = (i32(f) >> (v45 & 0x1F)) - v57;
            i32(frame.sp + 0x1C) = v56 + (v68 >= v71 ? v71 : v68);
            int32_t v83 = v57 + (v74 >= v59 ? v59 : v74);
            int32_t v88 = v69 + (v51 >> (v45 & 0x1F)) * v70 + (i32(frame.sp) >> (v45 & 0x1F));
            i32(frame.sp + 0x20) = v70 - (v83 - v56);
            if (v62 >= i32(frame.sp + 0x1C)) {
                i32(frame.sp + 0x24) = v45 + 1;
                v45 = i32(frame.sp + 0x24);
            } else {
                i32(frame.sp + 0x24) = v45 + 1;
                for (;;) {
                    int32_t v92 = v57;
                    int32_t v94 = v62 + 1;
                    if (v92 >= v83) {
                        v116 = i32(frame.sp + 0x20);
                    } else {
                        for (;;) {
                            int32_t v95 = u8(v88);
                            int32_t v97 = i32(v3 + 0x44);
                            i32(frame.sp + 0x30) = v3;
                            ++v88;
                            int32_t v103 = call(f_00359540, 0x3127BC, f, v92, v62, v45);
                            call(f_003596F0, 0x3127D8, f, v92, v62, v45, u8(v97 + v95 * 0x100 + v103));
                            ++v92;
                            v3 = i32(frame.sp + 0x30);
                            if (v92 >= v83) {
                                v116 = i32(frame.sp + 0x20);
                                break;
                            }
                        }
                    }
                    v62 = v94;
                    v88 += v116;
                    if (v62 >= i32(frame.sp + 0x1C)) {
                        v45 = i32(frame.sp + 0x24);
                        break;
                    }
                }
            }
            v47 = v45 < i32(frame.sp + 0x18);
            v51 = i32(frame.sp + 4);
            if (v47 == 0) break;
        }
    }
    return ret(v47);
}
DECOMP_PORT(003125B0, kDiffNoResult)

// PaletteEffectBlendJump
static void decomp_00312860(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    return tail(f_00312218, self, b, c, d, e, f, g, h);
}
DECOMP_PORT(00312860, kDiffNoResult)

// IndexEffectPaste
static void decomp_00312868(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v32;
    int32_t i = 0;
    int32_t j = 0;
    int32_t v19 = i32(f + 8);
    int32_t v21 = i32(c + 0x10);
    i32(frame.sp) = d;
    int32_t v25 = v19 >= v21 ? v21 : v19;
    i32(frame.sp + 4) = e;
    if (v25 > 0) {
        int32_t v27 = i32(f);
        int32_t v29 = i32(f + 4);
        if (v27 >= 0x20) {
            v32 = j;
            if (v29 < 0x20) return ret(v32);
            int32_t v34 = self;
            int32_t v36 = f + 0x1C;
            int32_t v37 = h >> (i & 0x1F);
            for (;;) {
                int32_t v38 = g >> (i & 0x1F);
                int32_t v41 = -1 < v37 ? v37 : v37 + 0xF;
                int32_t v47 = v27 - v38;
                int32_t v49 = i32(frame.sp) >> (i & 0x1F);
                int32_t v50 = v29 - v37;
                int32_t v55 = i32(frame.sp + 4) >> (i & 0x1F);
                int32_t v59 = v47 >= v49 ? v49 : v47;
                int32_t v60 = v50 >= v55 ? v55 : v50;
                int32_t v62 = v37 - (v41 >> 4) * 0x10;
                int32_t v63 = v38 - ((-1 < v38 ? v38 : v38 + 0xF) >> 4) * 0x10;
                int32_t v66 = v59 + v63;
                int32_t v68 = v60 + v62;
                int32_t v71 = (-1 < v27 ? v27 : v27 + 0xF) >> 4;
                int32_t v79 = (-1 < v66 + 0xF ? v66 + 0xF : v66 + 0x1E) >> 4;
                int32_t v80 = (-1 < v68 + 0xF ? v68 + 0xF : v68 + 0x1E) >> 4;
                if (v79 <= 0 || v80 <= 0) break;
                int32_t v83 = i32(v36);
                i32(v34 + 4) = v71 * 0x20;
                ++i;
                i32(v34 + 8) = v79;
                ++j;
                i32(v34 + 0xC) = v80;
                v36 += 4;
                i32(v34 + 0x10) = v63;
                i32(v34 + 0x14) = v62;
                i32(v34) = v83 + (v41 >> 4) * 0x100 * v71 + ((-1 < v38 ? v38 : v38 + 0xF) >> 4) * 0x20;
                i32(v34 + 0x18) = v59;
                i32(v34 + 0x1C) = v60;
                v34 += 0x20;
                if (i >= v25) break;
                v27 = i32(f) >> (i & 0x1F);
                v29 = i32(f + 4) >> (i & 0x1F);
                if (v27 < 0x20) break;
                v37 = h >> (i & 0x1F);
                if (v29 < 0x20) break;
            }
        }
    }
    v32 = j;
    return ret(v32);
}
DECOMP_PORT(00312868, 0)

// IndexEffectBlend
static void decomp_00312A48(void) {
    Frame frame(0x250);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v142;
    int32_t v171;
    int32_t v172;
    int32_t v191;
    int32_t v192;
    int32_t v193;
    int32_t v206;
    int32_t v210;
    i32(frame.sp + 0x150) = self;
    i32(frame.sp + 0x154) = b;
    i32(frame.sp + 0x158) = c;
    call(f_0033CA18, 0x312AA0, 0x4222A8 /* "texfx" */);
    int32_t v32 = i32(i32(frame.sp + 0x150) + 0x48);
    u64(frame.sp) = u64(0x4222B0);
    int32_t v37 = i32(frame.sp + 4);
    int32_t v38 = i32(i32(frame.sp + 0x150) + 0x44);
    i32(frame.sp + 0x160) = v37 + 0xE00;
    i32(frame.sp + 0x15C) = v37 + 0x900;
    call(f_0033C968, 0x312AE8, v38, v37 + 0xE00, v32 * 0x100);
    i32(frame.sp + 0x168) = frame.sp + 0x10;
    i32(frame.sp + 0x164) = call(f_00312868, 0x312B14, frame.sp + 0x10, kKeep, i32(frame.sp + 0x150), d, e, f, g, h);
    call(f_0033C868, 0x312B1C);
    int32_t v61 = i32(frame.sp + 0x18);
    if (i32(frame.sp + 0x164) > 0) {
        int32_t v62 = 0;
        call(f_0033C898, 0x312B48, i32(frame.sp + 0x10), i32(frame.sp), i32(frame.sp + 0x14), v61 * 0x20, i32(frame.sp + 0x1C) * 8);
        if (i32(frame.sp + 0x164) > 0) {
            i32(frame.sp + 0x180) = frame.sp + 0x14;
            i32(frame.sp + 0x184) = frame.sp + 0x18;
            i32(frame.sp + 0x188) = frame.sp + 0x1C;
            i32(frame.sp + 0x198) = frame.sp + 0x2C;
            i32(frame.sp + 0x190) = frame.sp + 0x24;
            i32(frame.sp + 0x17C) = i32(frame.sp + 0x150) + 0x14;
            for (;;) {
                call(f_0033C868, 0x312B90);
                int32_t v84 = v62 + 1;
                i32(frame.sp + 0x16C) = v84;
                if (v84 < i32(frame.sp + 0x164)) {
                    int32_t v86 = v84 * 0x20;
                    call(f_0033C898, 0x312BF4, i32(i32(frame.sp + 0x168) + v86), i32(frame.sp + (v84 & 1) * 4), i32(i32(frame.sp + 0x180) + v86), i32(i32(frame.sp + 0x184) + v86) * 0x20, i32(i32(frame.sp + 0x188) + v86) * 8);
                }
                int32_t v111 = v62 * 0x20;
                int32_t v113 = 0;
                i32(frame.sp + 0x174) = i32(i32(frame.sp + 0x150) + 8) >> (v62 & 0x1F);
                int32_t v124 = i32(i32(frame.sp + 0x184) + v111);
                int32_t v126 = i32(i32(frame.sp + 0x17C) + v62 * 4);
                int32_t v127 = v124 * 0x10;
                i32(frame.sp + 0x170) = v124 * 0x100;
                int32_t v134 = i32(i32(frame.sp + 0x188) + v111);
                i32(frame.sp + 0x178) = v126 + (i32(frame.sp + 0x158) >> (v62 & 0x1F)) * i32(frame.sp + 0x174);
                int32_t v136 = i32(i32(frame.sp + 0x198) + v111);
                int32_t v137 = i32(i32(frame.sp + 0x190) + v111);
                if (v134 <= 0) {
                    v142 = v62 & 1;
                } else {
                    i32(frame.sp + 0x194) = frame.sp + 0x28;
                    i32(frame.sp + 0x18C) = frame.sp + 0x20;
                    i32(frame.sp + 0x19C) = i32(frame.sp + 0x154) >> (v62 & 0x1F);
                    v142 = v62 & 1;
                    for (;;) {
                        int32_t v153 = i32(frame.sp + v142 * 4);
                        i32(frame.sp + 0x1A0) = v142;
                        call(f_00359898, 0x312CC8, i32(frame.sp + 0x15C), v153 + v113 * i32(frame.sp + 0x170), 1, v127, 0x10);
                        int32_t v159 = 0;
                        int32_t v164 = i32(frame.sp + 0x19C);
                        int32_t v167 = i32(i32(frame.sp + 0x194) + v111);
                        int32_t v168 = i32(i32(frame.sp + 0x18C) + v111);
                        int32_t v169 = i32(frame.sp + 0x15C);
                        int32_t v170 = i32(frame.sp + 0x1A0);
                        if (i32(i32(frame.sp + 0x184) + v111) <= 0) {
                            v171 = v136 - 0x10;
                            v172 = v113 + 1;
                            v210 = v170 * 4;
                        } else {
                            v171 = v136 - 0x10;
                            v172 = v113 + 1;
                            for (;;) {
                                int32_t v177 = 0x10 - v168;
                                int32_t v178 = 0x10 - v137;
                                int32_t v180 = i32(frame.sp + 0x174);
                                int32_t v181 = v136 < v178 ? v136 : v178;
                                int32_t v185 = v137 * v127 + v169 + v168;
                                int32_t v186 = v167 < v177 ? v167 : v177;
                                int32_t v187 = i32(frame.sp + 0x178) + v164;
                                int32_t v190 = 0;
                                if (v181 <= 0) {
                                    v191 = v167 - 0x10;
                                    v192 = v164 + 0x10;
                                    v193 = v169 + 0x10;
                                    ++v159;
                                    v206 = i32(frame.sp + 0x184);
                                } else {
                                    v191 = v167 - 0x10;
                                    v192 = v164 + 0x10;
                                    v193 = v169 + 0x10;
                                    ++v159;
                                    for (;;) {
                                        int32_t i = 0;
                                        if (v186 <= 0) {
                                            ++v190;
                                        } else {
                                            int32_t v195 = v190 + 1;
                                            for (;;) {
                                                int32_t v196 = u8(v187);
                                                ++i;
                                                ++v187;
                                                i8(v185) = u8(v196 * 0x100 + i32(frame.sp + 0x160) + u8(v185));
                                                ++v185;
                                                if (i >= v186) {
                                                    v190 = v195;
                                                    break;
                                                }
                                            }
                                        }
                                        v187 += v180 - v186;
                                        v185 += v127 - v186;
                                        if (v190 >= v181) {
                                            v206 = i32(frame.sp + 0x184);
                                            break;
                                        }
                                    }
                                }
                                v164 = v192 - v168;
                                v167 = v191 + v168;
                                v169 = v193;
                                v168 = 0;
                                if (v159 >= i32(v206 + v111)) {
                                    v210 = v170 * 4;
                                    break;
                                }
                            }
                        }
                        int32_t v217 = v113 * i32(frame.sp + 0x170);
                        int32_t v218 = 0x10 - v137;
                        int32_t v219 = i32(frame.sp + v210);
                        v136 = v171 + v137;
                        i32(frame.sp + 0x1A0) = v170;
                        v113 = v172;
                        v137 = 0;
                        i32(frame.sp + 0x178) = i32(frame.sp + 0x178) + v218 * i32(frame.sp + 0x174);
                        call(f_00359908, 0x312E6C, v219 + v217, i32(frame.sp + 0x15C), 1, v127, 0x10);
                        v142 = i32(frame.sp + 0x1A0);
                        if (v113 >= i32(i32(frame.sp + 0x188) + v111)) break;
                    }
                }
                i32(frame.sp + 0x1A0) = v142;
                call(f_0033C6C8, 0x312E98);
                v62 = i32(frame.sp + 0x16C);
                call(f_0033C6F8, 0x312EE8, i32(i32(frame.sp + 0x168) + v111), i32(frame.sp + i32(frame.sp + 0x1A0) * 4), i32(i32(frame.sp + 0x180) + v111), i32(i32(frame.sp + 0x184) + v111) * 0x20, i32(i32(frame.sp + 0x188) + v111) * 8);
                if (v62 >= i32(frame.sp + 0x164)) break;
            }
        }
        call(f_0033C6C8, 0x312F00);
    }
    return ret(call(f_0033CA08, 0x312F08));
}
DECOMP_PORT(00312A48, kDiffNoResult)

// PaletteEffectBlendAny
static void decomp_00312F38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v3 = i32(self);
    if (v3 == 3) return tail(f_00312860, self, b, c, d, e, f, g, h);
    if (v3 == 4) return tail(f_00312A48, self, b, c, d, e, f, g, h);
    return tail(f_00331DF0, 0x422268 /* "texfx: fxFormat %d is incompatible with tex_type 0x%x (line " */, i32(self), u8(f + 0xC) & 0xF7, 0x4A9, e, f, g, h);
}
DECOMP_PORT(00312F38, kDiffNoResult)

// BlockUnpack
static void decomp_00312F88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i16(self) = u16(b);
    i16(self + 2) = u16(b + 2);
    if ((uint32_t)u16(b + 2) >= (uint32_t)u16(b)) {
        int32_t v91 = i32(b);
        int32_t v100 = (u16(self + 4) & 0x7FF) | (((((int32_t)((uint32_t)v91 >> 0xB) & 0x1F) + (int32_t)((uint32_t)v91 >> 0x1B)) >> 1) * 0x800);
        i16(self + 4) = v100;
        int32_t v102 = i32(b);
        int32_t v110 = (v100 & 0xF81F) | ((int32_t)((uint32_t)(((int32_t)((uint32_t)v102 >> 5) & 0x3F) + ((int32_t)((uint32_t)v102 >> 0x15) & 0x3F)) >> 1) * 0x20);
        i16(self + 4) = v110;
        int32_t v117 = (int32_t)((uint32_t)((u16(b) & 0x1F) + (u16(b + 2) & 0x1F)) >> 1);
        i16(self + 4) = (v110 & 0xFFE0) | v117;
        return ret(v117);
    }
    int32_t v9 = i32(b);
    int32_t v24 = (u16(self + 4) & 0x7FF) | (quotient(((int32_t)((uint32_t)v9 >> 0xA) & 0x3E) + (int32_t)((uint32_t)v9 >> 0x1B) + 1, 3) * 0x800);
    i16(self + 4) = v24;
    int32_t v26 = i32(b);
    int32_t v38 = (v24 & 0xF81F) | ((quotient(((int32_t)((uint32_t)v26 >> 4) & 0x7E) + ((int32_t)((uint32_t)v26 >> 0x15) & 0x3F) + 1, 3) & 0x3F) * 0x20);
    i16(self + 4) = v38;
    i16(self + 4) = (v38 & 0xFFE0) | (quotient((u16(b) & 0x1F) * 2 + (u16(b + 2) & 0x1F) + 1, 3) & 0x1F);
    int32_t v52 = i32(b);
    int32_t v63 = (u16(self + 6) & 0x7FF) | (quotient(((int32_t)((uint32_t)v52 >> 0xB) & 0x1F) + (int32_t)((uint32_t)v52 >> 0x1B) * 2 + 1, 3) * 0x800);
    i16(self + 6) = v63;
    int32_t v65 = i32(b);
    int32_t v77 = (v63 & 0xF81F) | ((quotient(((int32_t)((uint32_t)v65 >> 5) & 0x3F) + ((int32_t)((uint32_t)v65 >> 0x14) & 0x7E) + 1, 3) & 0x3F) * 0x20);
    i16(self + 6) = v77;
    int32_t v89 = quotient((u16(b) & 0x1F) + (u16(b + 2) & 0x1F) * 2 + 1, 3) & 0x1F;
    i16(self + 6) = (v77 & 0xFFE0) | v89;
    return ret(v89);
}
DECOMP_PORT(00312F88, kDiffNoResult)

// BlockPickColours
static void decomp_00313180(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v2 = 0xFF;
    int32_t v14 = 0xFF;
    i16(frame.sp + 0xA0) = u16(frame.sp + 0x60);
    i32(frame.sp + 0x68) = frame.sp + 0x60;
    i32(frame.sp + 0x6C) = frame.sp + 0x62;
    i32(frame.sp + 0x70) = frame.sp + 0x64;
    int32_t i = 0;
    int32_t v29 = 0;
    int32_t v31 = 0;
    int32_t v33 = 0xFF;
    int32_t v35 = 0;
    i32(frame.sp + 0x74) = frame.sp + 0x10;
    i32(frame.sp + 0x78) = frame.sp + 0x20;
    i32(frame.sp + 0x7C) = frame.sp + 0x30;
    i32(frame.sp + 0x80) = frame.sp + 0x40;
    i32(frame.sp + 0x84) = frame.sp + 0x50;
    for (;;) {
        int32_t v40 = self + i * b * 2;
        int32_t v42 = u16(v40);
        int32_t v43 = u16(v40 + 2);
        int32_t v44 = v42 & 0xFFFF;
        int32_t v46 = v42 & 0x1F;
        int32_t v47 = (int32_t)((uint32_t)v44 >> 5) & 0x3F;
        int32_t v48 = (int32_t)((uint32_t)v44 >> 0xB);
        int32_t v49 = v43 & 0xFFFF;
        int32_t v54 = u16(v40 + 4);
        int32_t v56 = v48 >= v31 ? v48 : v31;
        int32_t v57 = (int32_t)((uint32_t)v49 >> 0xB);
        int32_t v58 = v2 >= v48 ? v48 : v2;
        int32_t v59 = v14 >= v47 ? v47 : v14;
        int32_t v62 = v46 >= v29 ? v46 : v29;
        int32_t v63 = (int32_t)((uint32_t)v49 >> 5) & 0x3F;
        int32_t v64 = v43 & 0x1F;
        int32_t v65 = v47 >= v35 ? v47 : v35;
        int32_t v66 = v33 >= v46 ? v46 : v33;
        int32_t v67 = v54 & 0xFFFF;
        int32_t v69 = u16(v40 + 6);
        int32_t v70 = v58 >= v57 ? v57 : v58;
        int32_t v77 = (int32_t)((uint32_t)v67 >> 5) & 0x3F;
        int32_t v78 = (int32_t)((uint32_t)v67 >> 0xB);
        int32_t v79 = v54 & 0x1F;
        int32_t v80 = v59 >= v63 ? v63 : v59;
        int32_t v81 = v57 >= v56 ? v57 : v56;
        int32_t v82 = v63 >= v65 ? v63 : v65;
        int32_t v83 = v64 >= v62 ? v64 : v62;
        int32_t v84 = v66 >= v64 ? v64 : v66;
        int32_t v85 = v69 & 0xFFFF;
        int32_t v93 = (int32_t)((uint32_t)v85 >> 5) & 0x3F;
        int32_t v94 = v69 & 0x1F;
        int32_t v95 = (int32_t)((uint32_t)v85 >> 0xB);
        int32_t v96 = v78 >= v81 ? v78 : v81;
        int32_t v97 = v77 >= v82 ? v77 : v82;
        int32_t v98 = v80 >= v77 ? v77 : v80;
        int32_t v99 = v79 >= v83 ? v79 : v83;
        int32_t v100 = v70 >= v78 ? v78 : v70;
        int32_t v101 = v84 >= v79 ? v79 : v84;
        v31 = v95 >= v96 ? v95 : v96;
        v35 = v93 >= v97 ? v93 : v97;
        v29 = v94 >= v99 ? v94 : v99;
        v2 = v100 >= v95 ? v95 : v100;
        v14 = v98 >= v93 ? v93 : v98;
        ++i;
        v33 = v101 >= v94 ? v94 : v101;
        if (i >= 4) {
            int32_t v110 = v2 + v31;
            int32_t v111 = v14 + v35;
            int32_t v114 = v33 + v29;
            i16(i32(frame.sp + 0x68)) = ((v2 * 0x800) & 0xF800) | ((v14 & 0x3F) * 0x20) | (v33 & 0x1F);
            i16(i32(frame.sp + 0x6C)) = (((v110 + (int32_t)((uint32_t)v110 >> 0x1F)) * 0x400) & 0xF800) | (((v111 + (int32_t)((uint32_t)v111 >> 0x1F)) * 0x10) & 0x7E0) | (((v114 + (int32_t)((uint32_t)v114 >> 0x1F)) >> 1) & 0x1F);
            i16(i32(frame.sp + 0x70)) = ((v31 * 0x800) & 0xF800) | ((v35 & 0x3F) * 0x20) | (v29 & 0x1F);
            call(f_003A5FD0, 0x313400, frame.sp, 0, 0xC);
            call(f_003A5FD0, 0x313410, i32(frame.sp + 0x74), 0, 0xC);
            call(f_003A5FD0, 0x313420, i32(frame.sp + 0x78), 0, 0xC);
            call(f_003A5FD0, 0x313430, i32(frame.sp + 0x7C), 0, 0xC);
            call(f_003A5FD0, 0x313440, i32(frame.sp + 0x80), 0, 0xC);
            call(f_003A5FD0, 0x313450, i32(frame.sp + 0x84), 0, 0xC);
            int32_t v180 = 0;
            int32_t v181 = u16(frame.sp + 0x62);
            i16(frame.sp + 0x90) = u16(c);
            int32_t v182 = v181 & 0xFFFF;
            int32_t v183 = u16(frame.sp + 0x60);
            int32_t v185 = u16(frame.sp + 0x64);
            int32_t v187 = i32(frame.sp + 4);
            int32_t v188 = i32(frame.sp + 0x14);
            int32_t v190 = i32(frame.sp + 0x24);
            int32_t v192 = i32(frame.sp + 0x34);
            int32_t v193 = i32(frame.sp + 0x44);
            int32_t v194 = i32(frame.sp + 0x54);
            int32_t v197 = b * 0;
            for (;;) {
                int32_t v198 = v180 + 1;
                int32_t v199 = 3;
                int32_t v202 = u16(self + v197 * 2);
                int32_t v204 = v202 & 0xFFFF;
                int32_t v205 = (int32_t)((uint32_t)v204 >> 0xB);
                for (;;) {
                    int32_t v209 = i32(frame.sp);
                    if ((uint32_t)v205 >= (uint32_t)(int32_t)((uint32_t)v182 >> 0xB)) {
                        i32(frame.sp + 0x14) = v188 + 1;
                        ++v188;
                        i32(frame.sp + 0x10) = i32(frame.sp + 0x10) + v205;
                    } else {
                        int32_t v210 = v187 + 1;
                        v187 = v210;
                        i32(frame.sp + 4) = v210;
                        i32(frame.sp) = v209 + v205;
                    }
                    int32_t v215 = (int32_t)((uint32_t)v204 >> 5) & 0x3F;
                    int32_t v217 = i32(frame.sp + 0x20);
                    if ((uint32_t)v215 >= (uint32_t)((int32_t)((uint32_t)v182 >> 5) & 0x3F)) {
                        i32(frame.sp + 0x34) = v192 + 1;
                        ++v192;
                        i32(frame.sp + 0x30) = i32(frame.sp + 0x30) + v215;
                    } else {
                        int32_t v218 = v190 + 1;
                        v190 = v218;
                        i32(frame.sp + 0x24) = v218;
                        i32(frame.sp + 0x20) = v217 + v215;
                    }
                    int32_t v223 = v202 & 0x1F;
                    int32_t v225 = i32(frame.sp + 0x40);
                    if ((uint32_t)v223 >= (uint32_t)(v181 & 0x1F)) {
                        i32(frame.sp + 0x54) = v194 + 1;
                        ++v194;
                        i32(frame.sp + 0x50) = i32(frame.sp + 0x50) + v223;
                    } else {
                        int32_t v226 = v193 + 1;
                        v193 = v226;
                        i32(frame.sp + 0x44) = v226;
                        i32(frame.sp + 0x40) = v225 + v223;
                    }
                    --v199;
                    v180 = v198;
                    if (v199 < 0) {
                        v197 = v180 * b;
                        if (v180 < 4) break;
                        int32_t v234 = i32(frame.sp);
                        if (v187 <= 0) {
                            i32(frame.sp + 8) = ((int32_t)((uint32_t)(v181 & 0xFFFF) >> 0xB) + (int32_t)((uint32_t)(v183 & 0xFFFF) >> 0xB)) >> 1;
                        } else {
                            i32(frame.sp + 8) = quotient(v234, v187);
                        }
                        int32_t v244 = i32(frame.sp + 0x10);
                        if (v188 <= 0) {
                            i32(frame.sp + 0x18) = ((int32_t)((uint32_t)(v181 & 0xFFFF) >> 0xB) + (int32_t)((uint32_t)(v185 & 0xFFFF) >> 0xB)) >> 1;
                        } else {
                            i32(frame.sp + 0x18) = quotient(v244, v188);
                        }
                        int32_t v254 = i32(frame.sp + 0x20);
                        if (v190 <= 0) {
                            i32(frame.sp + 0x28) = (((int32_t)((uint32_t)v181 >> 5) & 0x3F) + ((int32_t)((uint32_t)v183 >> 5) & 0x3F)) >> 1;
                        } else {
                            i32(frame.sp + 0x28) = quotient(v254, v190);
                        }
                        int32_t v264 = i32(frame.sp + 0x30);
                        if (v192 <= 0) {
                            i32(frame.sp + 0x38) = (((int32_t)((uint32_t)v181 >> 5) & 0x3F) + ((int32_t)((uint32_t)v185 >> 5) & 0x3F)) >> 1;
                        } else {
                            i32(frame.sp + 0x38) = quotient(v264, v192);
                        }
                        int32_t v274 = i32(frame.sp + 0x40);
                        if (v193 <= 0) {
                            i32(frame.sp + 0x48) = ((v181 & 0x1F) + (v183 & 0x1F)) >> 1;
                        } else {
                            i32(frame.sp + 0x48) = quotient(v274, v193);
                        }
                        int32_t v282 = i32(frame.sp + 0x50);
                        if (v194 <= 0) {
                            i32(frame.sp + 0x58) = ((v181 & 0x1F) + (v185 & 0x1F)) >> 1;
                        } else {
                            i32(frame.sp + 0x58) = quotient(v282, v194);
                        }
                        int32_t v296 = i32(frame.sp + 8);
                        int32_t v302 = u16(frame.sp + 0x64);
                        int32_t v308 = i32(frame.sp + 0x38);
                        int32_t v316 = u16(frame.sp + 0x60);
                        int32_t v317 = u16(frame.sp + 8);
                        i16(c) = (u16(frame.sp + 0x90) & 0x7FF) | ((u16(frame.sp + 0x18) + to_int(to_float((int32_t)((uint32_t)(v185 & 0xFFFF) >> 0xB) - i32(frame.sp + 0x18)) * 0.25f)) * 0x800);
                        int32_t v330 = i32(frame.sp + 0x28);
                        int32_t v342 = u16(frame.sp + 0x38);
                        i16(d) = (u16(d) & 0x7FF) | ((v317 - to_int(to_float(v296 - (int32_t)((uint32_t)(v183 & 0xFFFF) >> 0xB)) * 0.25f)) * 0x800);
                        int32_t v348 = i32(frame.sp + 0x58);
                        i16(c) = (u16(c) & 0xF81F) | (((v342 + to_int(to_float(((int32_t)((uint32_t)v302 >> 5) & 0x3F) - v308) * 0.25f)) & 0x3F) * 0x20);
                        int32_t v361 = i32(frame.sp + 0x48);
                        i16(d) = (u16(d) & 0xF81F) | (((u16(frame.sp + 0x28) - to_int(to_float(v330 - ((int32_t)((uint32_t)v316 >> 5) & 0x3F)) * 0.25f)) & 0x3F) * 0x20);
                        int32_t v376 = u16(frame.sp + 0x48);
                        i16(c) = (u16(c) & 0xFFE0) | ((u16(frame.sp + 0x58) + to_int(to_float((v302 & 0x1F) - v348) * 0.25f)) & 0x1F);
                        int32_t v389 = (u16(d) & 0xFFE0) | ((v376 - to_int(to_float(v361 - (v316 & 0x1F)) * 0.25f)) & 0x1F);
                        i16(d) = v389;
                        return ret(v389);
                    }
                }
            }
        }
    }
}
DECOMP_PORT(00313180, kDiffNoResult)

// BlockPack
static void decomp_00313898(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v71;
    call(f_00313180, 0x3138CC, b, c, self, self + 2);
    call(f_00312F88, 0x3138D8, frame.sp, self);
    int32_t v26 = 0;
    for (;;) {
        int32_t v30 = 0;
        int32_t v31 = 0;
        int32_t i = 0;
        int32_t v33 = v26 + 1;
        int32_t v35 = b + v26 * c * 2;
        for (;;) {
            int32_t v36 = u16(v35);
            ++i;
            int32_t v39 = v36 & 0xFFFF;
            v35 += 2;
            int32_t v44 = 0;
            int32_t v45 = v30 + 2;
            int32_t v46 = u16(frame.sp + 2);
            int32_t v47 = v46 & 0xFFFF;
            int32_t v52 = ((int32_t)((uint32_t)v39 >> 5) & 0x3F) - ((int32_t)((uint32_t)v47 >> 5) & 0x3F);
            int32_t v53 = (int32_t)((uint32_t)v39 >> 0xB) - (int32_t)((uint32_t)v47 >> 0xB);
            int32_t v54 = (v36 & 0x1F) - (v46 & 0x1F);
            int32_t v67 = i < 4;
            if (v53 * v53 + v52 * v52 + v54 * v54 < 0x186A0) v44 = 1;
            int32_t v69 = v31 | (v44 << (v30 & 0x1F));
            v30 = v45;
            v31 = v69 & 0xFF;
            if (v67 == 0) {
                int32_t v70 = self + v26 + 4;
                v26 = v33;
                v71 = v26 < 4;
                i8(v70) = v31;
                if (v71 != 0) break;
                return ret(v71);
            }
        }
    }
}
DECOMP_PORT(00313898, kDiffNoResult)

// ColourEffectInit
static void decomp_003139C0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v75;
    int32_t v76;
    int32_t i;
    int32_t v17;
    int32_t v18;
    int32_t v82;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v84;
    int32_t v37;
    int32_t v43;
    int32_t v108;
    int32_t v110;
    int32_t v47;
    int32_t v48;
    int32_t v50;
    int32_t v117;
    int32_t v54;
    int32_t v57;
    int32_t v61;
    i32(frame.sp + 0x20) = self;
    v17 = i32(frame.sp + 0x20);
    v18 = i32(b);
    i32(v17) = 1;
    i32(v17 + 8) = v18;
    i32(v17 + 4) = 0x20;
    i32(v17 + 0xC) = i32(b + 4);
    v20 = i32(b + 8);
    v21 = 0;
    if (v20 > 0) {
        v22 = i32(b);
        v20 = v22 < 4;
        v23 = i32(b + 4);
        if (v20 == 0) {
            v20 = v23 < 4;
            if (v20 != 0) {
                v117 = i32(frame.sp + 0x20);
                goto L313C34;
            }
            i32(frame.sp + 0x30) = v17 + 0x14;
            for (;;) {
                i32(frame.sp + 0x24) = (-1 < v23 ? v23 : v23 + 3) >> 2;
                v37 = (-1 < v22 ? v22 : v22 + 3) >> 2;
                v43 = 0;
                i32(frame.sp + 0x28) = call(f_0012E7D0, 0x313A88, v22 * v23 * 2, 0x4222B8 /* "texfx color buf" */);
                if (i32(frame.sp + 0x24) <= 0) {
                    v47 = v21 * 4;
                    i32(frame.sp + 0x2C) = v21 + 1;
                    v110 = i32(frame.sp + 0x30);
                } else {
                    i32(frame.sp + 0x2C) = v21 + 1;
                    v47 = v21 * 4;
                    i32(frame.sp + 0x34) = v22 * 4;
                    v48 = i32(frame.sp + 0x28);
                    for (;;) {
                        v50 = 0;
                        v54 = v48 + v43 * 2 * i32(frame.sp + 0x34);
                        if (v37 <= 0) {
                            v57 = v43 + 1;
                            v108 = i32(frame.sp + 0x24);
                        } else {
                            i32(frame.sp + 0x38) = b + 0x1C;
                            v57 = v43 + 1;
                            for (;;) {
                                v61 = call(f_00314790, 0x313AE8, v50, v43, v37);
                                u64(frame.sp) = u64(i32(i32(frame.sp + 0x38) + v47) + v61 * 8);
                                call(f_00312F88, 0x313B18, frame.sp + 0x10, frame.sp);
                                v75 = v50 + 1;
                                v76 = v54 + 8;
                                i = 0;
                                for (;;) {
                                    v82 = frame.sp + i + 4;
                                    v84 = v54 + i * v22 * 2;
                                    i16(v84) = u16((u8(v82) & 3) * 2 + frame.sp + 0x10);
                                    i16(v84 + 2) = u16((int32_t)((uint32_t)(u8(v82) & 0xC) >> 1) + frame.sp + 0x10);
                                    i16(v84 + 4) = u16((int32_t)((uint32_t)(u8(v82) & 0x30) >> 3) + frame.sp + 0x10);
                                    ++i;
                                    i16(v84 + 6) = u16((int32_t)((uint32_t)u8(v82) >> 6) * 2 + frame.sp + 0x10);
                                    if (i >= 4) {
                                        v50 = v75;
                                        v54 = v76;
                                        if (v50 < v37) break;
                                        v108 = i32(frame.sp + 0x24);
                                        goto L313BC8;
                                    }
                                }
                            }
                        }
L313BC8:
                        v43 = v57;
                        v48 = i32(frame.sp + 0x28);
                        if (v43 >= v108) {
                            v110 = i32(frame.sp + 0x30);
                            break;
                        }
                    }
                }
                v21 = i32(frame.sp + 0x2C);
                v20 = v21 < i32(b + 8);
                i32(v110 + v47) = i32(frame.sp + 0x28);
                if (v20 == 0) break;
                v22 = i32(b) >> (v21 & 0x1F);
                v20 = v22 < 4;
                v23 = i32(b + 4) >> (v21 & 0x1F);
                if (v20 != 0) break;
                v20 = v23 < 4;
                if (v20 != 0) break;
            }
        }
    }
    v117 = i32(frame.sp + 0x20);
L313C34:
    i32(v117 + 0x10) = v21;
    return ret(v20);
}
DECOMP_PORT(003139C0, kDiffNoResult)

// ColourEffectNoDxt3
static void decomp_00313C68(void) {
    return tail(f_00331DF0, 0x4222C8 /* "DXT3" */);
}
DECOMP_PORT(00313C68, kDiffNoResult)

// ColourEffectNoDxt3Again
static void decomp_00313C78(void) {
    return tail(f_00331DF0, 0x4222C8 /* "DXT3" */);
}
DECOMP_PORT(00313C78, 0)

// ColourEffectPaste
static void decomp_00313C88(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v259;
    int32_t v261;
    int32_t v10;
    int32_t v11;
    int32_t v16;
    int32_t v17;
    int32_t v25;
    int32_t v26;
    int32_t v289;
    int32_t v35;
    int32_t v301;
    int32_t v49;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t m;
    int32_t v59;
    int32_t v315;
    int32_t v317;
    int32_t v62;
    int32_t v64;
    int32_t v79;
    int32_t v83;
    int32_t n;
    int32_t v341;
    int32_t v86;
    int32_t v342;
    int32_t v90;
    int32_t v347;
    int32_t v93;
    int32_t v97;
    int32_t v353;
    int32_t v100;
    int32_t v106;
    int32_t v109;
    int32_t v367;
    int32_t v369;
    int32_t v371;
    int32_t v374;
    int32_t v120;
    int32_t v121;
    int32_t v376;
    int32_t v377;
    int32_t v126;
    int32_t v383;
    int32_t i;
    int32_t v135;
    int32_t v137;
    int32_t v397;
    int32_t v164;
    int32_t v175;
    int32_t v176;
    int32_t v178;
    int32_t j;
    int32_t v192;
    int32_t v194;
    int32_t v222;
    int32_t v223;
    int32_t v226;
    int32_t v228;
    int32_t v231;
    int32_t v233;
    int32_t v236;
    int32_t v245;
    int32_t v251;
    int32_t v252;
    int32_t k;
    v10 = -1 < h;
    v11 = -1 < g;
    v16 = (v11 != 0 ? g : g + 3) >> 2;
    v17 = (v10 != 0 ? h : h + 3) >> 2;
    i32(frame.sp + 0x34) = v16;
    i32(frame.sp + 0x3C) = v17;
    v25 = g - v16 * 4;
    v26 = h - v17 * 4;
    v35 = i32(frame.sp + 0x110);
    i32(frame.sp + 0x30) = f;
    i32(frame.sp + 0x38) = v25;
    i32(frame.sp + 0x40) = v26;
    call(f_00331E48, 0x313D30, 0x4222E0 /* "OFF: (%d, %d)" */, v25, v26, d, e, f, v11, v10);
    v49 = i32(frame.sp + 0x30);
    i32(frame.sp + 0x60) = v35 * 4;
    v55 = i32(self + 8);
    v56 = (i32(v49 + 4) >> (v35 & 0x1F)) - h;
    v57 = i32(v49) >> (v35 & 0x1F);
    v59 = v57 - g;
    i32(frame.sp + 0x50) = v56 >= e ? e : v56;
    v62 = v59 >= d ? d : v59;
    v64 = v55 >> (v35 & 0x1F);
    i32(frame.sp + 0x4C) = v62;
    i32(frame.sp + 0x48) = v64;
    v79 = i32(self + i32(frame.sp + 0x60) + 0x14);
    v83 = (-1 < v57 ? v57 : v57 + 3) >> 2;
    i32(frame.sp + 0x58) = i32(0x3DC0A8);
    i32(frame.sp + 0x44) = v83;
    v86 = quotient(v62 + i32(frame.sp + 0x38) + 3, 4) * 4;
    v90 = v86 >> 2;
    v93 = (quotient(i32(frame.sp + 0x50) + i32(frame.sp + 0x40) + 3, 4) * 4) >> 2;
    i32(frame.sp + 0x54) = v93;
    i32(frame.sp + 0x5C) = v79 + c * v64 * 2 + b * 2;
    if (i32(frame.sp + 0x38) != 0) {
        v97 = 0;
        if (v93 > 0) {
            v100 = i32(frame.sp + 0x30);
            i32(frame.sp + 0x6C) = v90 * 8;
            i32(frame.sp + 0x64) = i32(frame.sp + 0x34) - 1;
            v83 = i32(frame.sp + 0x3C);
L313E38:
            for (;;) {
                v106 = v83 + v97;
                v109 = call(f_00314790, 0x313E4C, i32(frame.sp + 0x34), v106, i32(frame.sp + 0x44));
                u64(frame.sp) = u64(i32(v100 + i32(frame.sp + 0x60) + 0x1C) + v109 * 8);
                v120 = v97 * v86;
                v121 = i32(frame.sp + 0x58);
                v126 = v97 + 1;
                call(f_00312F88, 0x313E90, frame.sp + 0x10, frame.sp);
                i = 0;
                for (;;) {
                    v135 = frame.sp + i + 4;
                    v137 = v120 * 8 + v121 + i * v86 * 2;
                    i16(v137) = u16((u8(v135) & 3) * 2 + frame.sp + 0x10);
                    i16(v137 + 2) = u16((int32_t)((uint32_t)(u8(v135) & 0xC) >> 1) + frame.sp + 0x10);
                    i16(v137 + 4) = u16((int32_t)((uint32_t)(u8(v135) & 0x30) >> 3) + frame.sp + 0x10);
                    ++i;
                    i16(v137 + 6) = u16((int32_t)((uint32_t)u8(v135) >> 6) * 2 + frame.sp + 0x10);
                    if (i >= 4) {
                        v164 = call(f_00314790, 0x313F2C, i32(frame.sp + 0x64) + v90, v106, i32(frame.sp + 0x44));
                        u64(frame.sp) = u64(i32(v100 + i32(frame.sp + 0x60) + 0x1C) + v164 * 8);
                        v175 = v97 * v86;
                        v176 = i32(frame.sp + 0x58);
                        v178 = i32(frame.sp + 0x6C);
                        call(f_00312F88, 0x313F74, frame.sp + 0x20, frame.sp);
                        j = 0;
                        for (;;) {
                            v192 = frame.sp + j + 4;
                            v194 = v178 + (v175 * 8 + v176) + j * v86 * 2 - 8;
                            i16(v194) = u16((u8(v192) & 3) * 2 + frame.sp + 0x20);
                            i16(v194 + 2) = u16((int32_t)((uint32_t)(u8(v192) & 0xC) >> 1) + frame.sp + 0x20);
                            i16(v194 + 4) = u16((int32_t)((uint32_t)(u8(v192) & 0x30) >> 3) + frame.sp + 0x20);
                            ++j;
                            i16(v194 + 6) = u16((int32_t)((uint32_t)u8(v192) >> 6) * 2 + frame.sp + 0x20);
                            if (j >= 4) {
                                v97 = v126;
                                v83 = i32(frame.sp + 0x3C);
                                if (v97 < i32(frame.sp + 0x54)) goto L313E38;
                                goto L314018;
                            }
                        }
                    }
                }
            }
        }
    }
L314018:
    v222 = i32(frame.sp + 0x50);
    if (i32(frame.sp + 0x40) != 0) {
        v223 = 0;
        if (v90 > 0) {
            v226 = i32(frame.sp + 0x30);
            v228 = i32(frame.sp + 0x54);
            i32(frame.sp + 0x68) = i32(frame.sp + 0x3C) - 1;
            v231 = i32(frame.sp + 0x34);
L314050:
            for (;;) {
                v233 = v231 + v223;
                v236 = call(f_00314790, 0x314064, v233, i32(frame.sp + 0x3C), i32(frame.sp + 0x44));
                u64(frame.sp) = u64(i32(v226 + i32(frame.sp + 0x60) + 0x1C) + v236 * 8);
                v245 = v223 * 8;
                call(f_00312F88, 0x314098, frame.sp + 0x10, frame.sp);
                v251 = v223 + 1;
                v252 = i32(frame.sp + 0x58);
                k = 0;
                for (;;) {
                    v259 = frame.sp + k + 4;
                    v261 = v245 + v252 + k * v86 * 2;
                    i16(v261) = u16((u8(v259) & 3) * 2 + frame.sp + 0x10);
                    i16(v261 + 2) = u16((int32_t)((uint32_t)(u8(v259) & 0xC) >> 1) + frame.sp + 0x10);
                    i16(v261 + 4) = u16((int32_t)((uint32_t)(u8(v259) & 0x30) >> 3) + frame.sp + 0x10);
                    ++k;
                    i16(v261 + 6) = u16((int32_t)((uint32_t)u8(v259) >> 6) * 2 + frame.sp + 0x10);
                    if (k >= 4) {
                        v289 = call(f_00314790, 0x314148, v233, i32(frame.sp + 0x68) + i32(frame.sp + 0x54), i32(frame.sp + 0x44));
                        u64(frame.sp) = u64(i32(v226 + i32(frame.sp + 0x60) + 0x1C) + v289 * 8);
                        v301 = i32(frame.sp + 0x58);
                        call(f_00312F88, 0x31418C, frame.sp + 0x10, frame.sp);
                        m = 0;
                        for (;;) {
                            v315 = frame.sp + m + 4;
                            v317 = v245 + ((v228 - 1) * v86 * 8 + v301) + m * v86 * 2;
                            i16(v317) = u16((u8(v315) & 3) * 2 + frame.sp + 0x10);
                            i16(v317 + 2) = u16((int32_t)((uint32_t)(u8(v315) & 0xC) >> 1) + frame.sp + 0x10);
                            i16(v317 + 4) = u16((int32_t)((uint32_t)(u8(v315) & 0x30) >> 3) + frame.sp + 0x10);
                            ++m;
                            i16(v317 + 6) = u16((int32_t)((uint32_t)u8(v315) >> 6) * 2 + frame.sp + 0x10);
                            if (m >= 4) {
                                v223 = v251;
                                v83 = v223 < v90;
                                if (v83 != 0) {
                                    v231 = i32(frame.sp + 0x34);
                                    goto L314050;
                                }
                                v222 = i32(frame.sp + 0x50);
                                goto L314230;
                            }
                        }
                    }
                }
            }
        }
    }
L314230:
    n = 0;
    if (v222 > 0) {
        v341 = i32(frame.sp + 0x38);
        v342 = i32(frame.sp + 0x4C);
        v83 = i32(frame.sp + 0x40);
        for (;;) {
            v347 = n + v83;
            v353 = n * i32(frame.sp + 0x48);
            ++n;
            call(f_003A5E1C, 0x314288, v341 * 2 + (v347 * v86 * 2 + i32(frame.sp + 0x58)), v353 * 2 + i32(frame.sp + 0x5C), v342 * 2);
            v83 = i32(frame.sp + 0x40);
            if (n >= i32(frame.sp + 0x50)) break;
        }
    }
    v367 = 0;
    if (i32(frame.sp + 0x54) > 0) {
        v369 = i32(frame.sp + 0x58);
        for (;;) {
            v371 = 0;
            v374 = v369 + v367 * 2 * (v86 * 4);
            if (v90 <= 0) {
                ++v367;
                v397 = i32(frame.sp + 0x54);
            } else {
                v376 = i32(frame.sp + 0x30);
                v377 = i32(frame.sp + 0x3C) + v367;
                ++v367;
                for (;;) {
                    v383 = call(f_00314790, 0x3142EC, i32(frame.sp + 0x34) + v371, v377, i32(frame.sp + 0x44));
                    call(f_00313898, 0x31430C, i32(v376 + i32(frame.sp + 0x60) + 0x1C) + v383 * 8, v374, v86);
                    ++v371;
                    v374 += 8;
                    if (v371 >= v90) {
                        v397 = i32(frame.sp + 0x54);
                        break;
                    }
                }
            }
            v83 = v367 < v397;
            v369 = i32(frame.sp + 0x58);
            if (v83 == 0) break;
        }
    }
    return ret(v83);
}
DECOMP_PORT(00313C88, kDiffNoResult)

// ColourEffectNotSupported1
static void decomp_00314370(void) {
    return tail(f_00331DF0, 0x4222F0 /* "unsupported" */);
}
DECOMP_PORT(00314370, kDiffNoResult)

// ColourEffectPasteAny
static void decomp_00314380(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v27;
    int32_t v70;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v76;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v95;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    v27 = i32(self);
    if (v27 != 1) {
        if (v27 == 2) return tail(frame, f_00314370);
        return tail(frame, f_00331DF0, 0x422300 /* "texfx: fxFormat %d is incompatible with DXT1 (line %d)" */, v27, 0x6A1, d, e, f, g, h);
    }
    v70 = i32(self + 0x10);
    v71 = 0;
    v72 = i32(f + 8);
    v73 = v72 < v70;
    v74 = v73 == 0 ? v70 : v72;
    i32(frame.sp + 0x10) = v74;
    if (v74 > 0) {
        v76 = v74 & 3;
        if (i32(frame.sp + 0x10) > 0) {
            if (v76 == 0) {
                i32(frame.sp) = v71;
                goto L314500;
            }
            if (v76 < 2) {
                i32(frame.sp) = v71;
                goto L3144C4;
            }
            if (v76 < 3) {
                i32(frame.sp) = v71;
            } else {
                i32(frame.sp) = 0;
                v71 = 1;
                call(f_00313C88, 0x314494, self, b, c, d, e, f, g, h);
                i32(frame.sp) = 1;
            }
            v90 = b >> (v71 & 0x1F);
            v91 = c >> (v71 & 0x1F);
            v92 = d >> (v71 & 0x1F);
            v93 = e >> (v71 & 0x1F);
            v94 = g >> (v71 & 0x1F);
            v95 = h >> (v71 & 0x1F);
            ++v71;
            call(f_00313C88, 0x3144C0, self, v90, v91, v92, v93, f, v94, v95);
        }
        i32(frame.sp) = v71;
L3144C4:
        v101 = b >> (v71 & 0x1F);
        v102 = c >> (v71 & 0x1F);
        v103 = d >> (v71 & 0x1F);
        v104 = e >> (v71 & 0x1F);
        v105 = g >> (v71 & 0x1F);
        v106 = h >> (v71 & 0x1F);
        ++v71;
        call(f_00313C88, 0x3144EC, self, v101, v102, v103, v104, f, v105, v106);
        v73 = v71 < i32(frame.sp + 0x10);
        if (v73 == 0) return ret(v73);
        i32(frame.sp) = v71;
L314500:
        for (;;) {
            call(f_00313C88, 0x314524, self, b >> (v71 & 0x1F), c >> (v71 & 0x1F), d >> (v71 & 0x1F), e >> (v71 & 0x1F), f, g >> (v71 & 0x1F), h >> (v71 & 0x1F));
            i32(frame.sp) = v71 + 1;
            call(f_00313C88, 0x314550, self, b >> ((v71 + 1) & 0x1F), c >> ((v71 + 1) & 0x1F), d >> ((v71 + 1) & 0x1F), e >> ((v71 + 1) & 0x1F), f, g >> ((v71 + 1) & 0x1F), h >> ((v71 + 1) & 0x1F));
            i32(frame.sp) = v71 + 2;
            call(f_00313C88, 0x31457C, self, b >> ((v71 + 2) & 0x1F), c >> ((v71 + 2) & 0x1F), d >> ((v71 + 2) & 0x1F), e >> ((v71 + 2) & 0x1F), f, g >> ((v71 + 2) & 0x1F), h >> ((v71 + 2) & 0x1F));
            i32(frame.sp) = v71 + 3;
            call(f_00313C88, 0x3145A8, self, b >> ((v71 + 3) & 0x1F), c >> ((v71 + 3) & 0x1F), d >> ((v71 + 3) & 0x1F), e >> ((v71 + 3) & 0x1F), f, g >> ((v71 + 3) & 0x1F), h >> ((v71 + 3) & 0x1F));
            v71 += 4;
            v73 = v71 < i32(frame.sp + 0x10);
            if (v73 == 0) break;
            i32(frame.sp) = v71;
        }
    }
    return ret(v73);
}
DECOMP_PORT(00314380, kDiffNoResult)

// ColourEffectNotSupported2
static void decomp_00314640(void) {
    return tail(f_00331DF0, 0x4222F0 /* "unsupported" */);
}
DECOMP_PORT(00314640, kDiffNoResult)

// ColourEffectNotSupported3
static void decomp_00314650(void) {
    return tail(f_00331DF0, 0x4222F0 /* "unsupported" */);
}
DECOMP_PORT(00314650, kDiffNoResult)

// ColourEffectBlendAny
static void decomp_00314660(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    if (v1 == 1) return tail(f_00314640);
    if (v1 == 2) return tail(f_00314650);
    return tail(f_00331DF0, 0x422338 /* "texfx: fxFormat %d is incompatible with DXT3 (line %d)" */, i32(self), 0x6C4);
}
DECOMP_PORT(00314660, kDiffNoResult)

// TextureEffectsStaticInit
static void decomp_003146A0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x3146B4, 0x4AEF98));
}
DECOMP_PORT(003146A0, 0)

// ColourEffectCopyLevels
static void decomp_003146C0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x10) = i32(b + 0x10);
    int32_t v15 = i32(b + 0x10);
    int32_t i = 0;
    if (v15 > 0) {
        int32_t v20 = i32(b + 8);
        for (;;) {
            int32_t v21 = i * 4;
            int32_t v24 = v20 >> (i & 0x1F);
            int32_t v26 = i32(b + 0xC) >> (i & 0x1F);
            ++i;
            int32_t v30 = v24 * v26 * 2;
            int32_t v32 = call(f_0012E7D0, 0x31473C, v30, 0x4222D0 /* "texfx dxt1 mip" */);
            i32(self + v21 + 0x14) = v32;
            v15 = call(f_003A5E1C, 0x314754, v32, i32(b + v21 + 0x14), v30);
            if (i >= i32(b + 0x10)) break;
            v20 = i32(b + 8);
        }
    }
    return ret(v15);
}
DECOMP_PORT(003146C0, 0)

// RowColumnIndex
static void decomp_00314790(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(b * c + self);
}
DECOMP_PORT(00314790, 0)

// TextureEffectIsReady
static void decomp_003147A0(void) {
    const int32_t self = arg(0);
    int32_t v0 = 0;
    if (self != 0) v0 = i32(self + 4) == 0x20;
    return ret(v0);
}
DECOMP_PORT(003147A0, 0)

// TextureKindOf
static void decomp_003147C0(void) {
    const int32_t self = arg(0);
    return ret(self & 0xF7);
}
DECOMP_PORT(003147C0, 0)

// TextureEffectsNothing1
static void decomp_003147C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003147C8, kDiffNoResult)

// TextureEffectsNothing2
static void decomp_003147D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003147D0, kDiffNoResult)

// FireworksReadFiles
static void decomp_003147D8(void) {
    Frame frame(0x20);
    if (call(f_001326F8, 0x3147F0, i32(0x3DC0C0)) != 0) firework_files::shared() = call(f_00134DD0, 0x314800, i32(0x3DC0C0));
    if (call(f_001326F8, 0x314814, i32(0x3DC0C4)) != 0) firework_files::of_track() = call(f_00134DD0, 0x314824, i32(0x3DC0C4));
    call(f_0031A790, 0x314834);
    call(f_0031A398, 0x31483C);
    call(f_00319E00, 0x314844);
    call(f_00319938, 0x31484C);
    return tail(frame, f_00319578);
}
DECOMP_PORT(003147D8, kDiffNoResult)

// FireworksDraw
static void decomp_00314860(void) {
    Frame frame(0x10);
    call(f_0034F760, 0x314870);
    call(f_0034DFE0, 0x314878, 8);
    call(f_0031A4F0, 0x314880);
    call(f_0031A100, 0x314888);
    call(f_002F00B8, 0x314890);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(00314860, kDiffNoResult)

// FireworksReset
static void decomp_003148A0(void) {
    Frame frame(0x10);
    call(f_0031A5E8, 0x3148B0);
    call(f_0031A1F0, 0x3148B8);
    call(f_00319470, 0x3148C0);
    return tail(frame, f_00319280);
}
DECOMP_PORT(003148A0, kDiffNoResult)
