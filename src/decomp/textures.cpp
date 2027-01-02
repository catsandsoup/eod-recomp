// Textures: loading, the lists they live in, copies, and the cache of their sharpest level.
// .tex and .tm0 files: format, size, palette, smaller copies (mips). A texture belongs to the scene that loaded it.
// Limits: 512 textures in the list, 68 bytes each; one more stops the game.
// Files: PBMPImage.tex, badtex.tex.
// Names it looks up (settings, widgets, parts): stex, tmp_image_data, team, envmap, rtarg, sky, am_tex_dat, TEXTURE_NULL, mip0.
// Memory it takes, bytes: "texlist" 34816, "mem_tex" 72, "texcache" 10316, "mip0-ic[]" 48, "og[]" 200, "mip0-allocator" 16.
// State: 0x4D2D30, 0x3DD6C8, 0x4CD4B0, 0x3DD6B8, 0x4D2CE8, 0x4D2D38, 0x4D2CE0, 0x3DD678, 0x4CD4A8, 0x4D2D40.
// Called by: particles, paint_shop, view, race_loop, fireworks, pictures, images, fire, flipbooks.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/texture.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012EAB8(void), f_00131928(void);
void f_00131AA8(void), f_00132298(void), f_001322E0(void), f_001323B0(void), f_001323E8(void), f_00132548(void), f_00132638(void);
void f_00303570(void), f_003035E8(void), f_00303650(void), f_00303690(void), f_003036A0(void), f_003036B0(void), f_00303788(void);
void f_00331DF0(void), f_00331E48(void), f_00337718(void), f_0034A1D0(void), f_0034DFE0(void), f_0034E8C8(void), f_0034F700(void);
void f_0034F7C8(void), f_0034F878(void), f_00350C80(void), f_00350D78(void), f_00350F58(void), f_00351320(void), f_00351410(void);
void f_003521E8(void), f_00352400(void), f_00352520(void), f_003528A0(void), f_003529F8(void), f_00352D20(void), f_00352D28(void);
void f_00352E70(void), f_00353470(void), f_003537F0(void), f_00353888(void), f_00353A40(void), f_00353A78(void), f_00353D30(void);
void f_00353E00(void), f_00354108(void), f_003541B8(void), f_00354208(void), f_003542E8(void), f_00354368(void), f_00354378(void);
void f_003543D0(void), f_00354470(void), f_00354498(void), f_00354568(void), f_003545B8(void), f_003546A8(void), f_00354808(void);
void f_00354838(void), f_00354908(void), f_00354980(void), f_003549B8(void), f_00354A98(void), f_00355208(void), f_00355270(void);
void f_003555C0(void), f_003555E0(void), f_00355648(void), f_00355690(void), f_003556C8(void), f_003556D8(void), f_00357B58(void);
void f_0035C870(void), f_0035CF10(void), f_0035CF20(void), f_0035CF40(void), f_0035DAD0(void), f_0035DBD0(void), f_00360060(void);
void f_00360408(void), f_00360680(void), f_00360880(void), f_00360900(void), f_003609C0(void), f_00360AE8(void), f_00360B40(void);
void f_003A5E1C(void), f_003A5FD0(void), f_003A6130(void), f_003A72D8(void), f_003A778C(void), f_003A78A0(void), f_003A79D8(void);
void f_003A7E30(void), f_003A7E80(void);
}

using namespace decomp_lang;

// ImageRowsConvert
static void decomp_0034FD40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v65;
    int32_t v67;
    int32_t v6;
    int32_t v7;
    int32_t v71;
    int32_t v9;
    int32_t v73;
    int32_t v11;
    int32_t v12;
    int32_t v15;
    int32_t v17;
    int32_t v82;
    int32_t v85;
    int32_t v22;
    int32_t v88;
    int32_t i;
    int32_t v26;
    int32_t k;
    int32_t v92;
    int32_t v93;
    int32_t v34;
    int32_t v99;
    int32_t v36;
    int32_t v102;
    int32_t v40;
    int32_t v104;
    int32_t v42;
    int32_t v49;
    int32_t v52;
    int32_t j;
    int32_t v56;
    v6 = c;
    v7 = i32(self + 4);
    v9 = i8(self);
    v11 = i32(b + 0x18);
    v12 = v7;
    if (v9 == 3) {
        v85 = 0;
        if (e > 0) {
            for (;;) {
                v88 = (int32_t)((uint32_t)(d >> 0x1F) >> 0x1F);
                k = 0;
                if ((d + v88) >> 1 <= 0) {
                    v92 = v85 + 1;
                    v102 = i32(self + 0x10);
                } else {
                    v92 = v85 + 1;
                    for (;;) {
                        v93 = u8(v6);
                        ++k;
                        v6 += 2;
                        v99 = u16(v93 * 4 + v11);
                        i32(v12) = v99 | (v99 << 0x10);
                        v12 += 4;
                        if (k >= (d + v88) >> 1) {
                            v102 = i32(self + 0x10);
                            break;
                        }
                    }
                }
                v85 = v92;
                v104 = v102 - d * 2;
                v12 += ((-1 < v104 ? v104 : v104 + 3) >> 2) * 4;
                if (v85 >= e) {
                    v15 = 1;
                    goto L34FFB8;
                }
            }
        }
    } else {
        v15 = 1;
        if (v9 >= 4) {
            v15 = 4;
            if (v9 != 4) return ret(v15);
            v49 = 0;
            if (e > 0) {
                for (;;) {
                    v52 = (int32_t)((uint32_t)(d >> 0x1F) >> 0x1F);
                    j = 0;
                    if ((d + v52) >> 1 <= 0) {
                        v56 = v49 + 1;
                        v71 = i32(self + 0x10);
                    } else {
                        v56 = v49 + 1;
                        for (;;) {
                            v65 = i32(u8(v6 + 1) * 4 + v11);
                            v67 = u16(u8(v6) * 4 + v11 + 2);
                            ++j;
                            v6 += 2;
                            i32(v12) = v67 | (v65 & (int32_t)0xFFFF0000u);
                            v12 += 4;
                            if (j >= (d + v52) >> 1) {
                                v71 = i32(self + 0x10);
                                break;
                            }
                        }
                    }
                    v49 = v56;
                    v73 = v71 - d * 2;
                    v12 += ((-1 < v73 ? v73 : v73 + 3) >> 2) * 4;
                    if (v49 >= e) break;
                }
            }
            v15 = 1;
            if (d != 1) return ret(v15);
            v15 = u8(v6) * 4 + v11;
            v82 = u16(v15 + 2);
            goto L34FFD0;
        }
        if (v9 != v15) return ret(v15);
        v17 = 0;
        if (e > 0) {
            for (;;) {
                v22 = (int32_t)((uint32_t)(d >> 0x1F) >> 0x1F);
                i = 0;
                if ((d + v22) >> 1 <= 0) {
                    v26 = v17 + 1;
                    v40 = i32(self + 0x10);
                } else {
                    v26 = v17 + 1;
                    for (;;) {
                        ++i;
                        v34 = u16(u8(v6 + 1) * 4 + v11);
                        v36 = u16(u8(v6) * 4 + v11);
                        v6 += 2;
                        i32(v12) = v36 | (v34 << 0x10);
                        v12 += 4;
                        if (i >= (d + v22) >> 1) {
                            v40 = i32(self + 0x10);
                            break;
                        }
                    }
                }
                v17 = v26;
                v42 = v40 - d * 2;
                v12 += ((-1 < v42 ? v42 : v42 + 3) >> 2) * 4;
                if (v17 >= e) break;
            }
        }
    }
    v15 = 1;
L34FFB8:
    if (d != v15) return ret(v15);
    v15 = u8(v6) * 4 + v11;
    v82 = u16(v15);
L34FFD0:
    i16(v7) = v82;
    return ret(v15);
}
DECOMP_PORT(0034FD40, 0)

// TextureFromPalette
static void decomp_0034FFE0(void) {
    Frame frame(0x4B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v67;
    uint64_t v25;
    int32_t v29;
    int32_t v52;
    int32_t v3 = b;
    int32_t v8 = self;
    int32_t v19 = b + 0x400;
    int32_t v21 = frame.sp;
    if ((v3 & 7) == 0) {
        for (;;) {
            v25 = u64(v3);
            uint64_t v30 = u64(v3 + 8);
            uint64_t v31 = u64(v3 + 0x10);
            uint64_t v32 = u64(v3 + 0x18);
            u64(v21) = v25;
            u64(v21 + 8) = v30;
            u64(v21 + 0x10) = v31;
            u64(v21 + 0x18) = v32;
            v3 += 0x20;
            v21 += 0x20;
            if (v3 == v19) {
                v29 = frame.sp;
                break;
            }
        }
    } else {
        for (;;) {
            v25 = u64(v3);
            uint64_t v26 = u64(v3 + 8);
            uint64_t v27 = u64(v3 + 0x10);
            uint64_t v28 = u64(v3 + 0x18);
            u64(v21) = v25;
            u64(v21 + 8) = v26;
            u64(v21 + 0x10) = v27;
            u64(v21 + 0x18) = v28;
            v3 += 0x20;
            v21 += 0x20;
            if (v3 == v19) {
                v29 = frame.sp;
                break;
            }
        }
    }
    int32_t v33 = 0;
    if (d > 0) {
        for (;;) {
            int32_t i = 0;
            if (c <= 0) {
                ++v33;
            } else {
                int32_t v36 = v33 + 1;
                for (;;) {
                    int32_t v41 = i32(u8(v19) * 4 + v29);
                    i32(frame.sp + 0x400) = v41;
                    if (e != 5) {
                        if (e != 4) {
                            v67 = ((int32_t)((uint32_t)u8(frame.sp + 0x402) >> 3) * 0x400) | ((int32_t)((uint32_t)u8(frame.sp + 0x401) >> 3) * 0x20) | (int32_t)((uint32_t)u8(frame.sp + 0x400) >> 3);
                        } else {
                            call(f_00331DF0, 0x350154, 0x428788 /* "565 format not supported for ps2" */);
                            int32_t v59 = i32(frame.sp + 0x400);
                            v67 = ((int32_t)((uint32_t)v59 >> 0xB) & 0x1F) | (((int32_t)((uint32_t)v59 >> 0x1B) * 0x800) | ((int32_t)((uint32_t)v59 >> 0xD) & 0x7E0));
                        }
                        i8(v8) = v67;
                        v52 = v8 + 1;
                        i8(v52) = (int32_t)((uint32_t)v67 >> 8);
                    } else {
                        i8(v8) = u8(frame.sp + 0x400);
                        i8(v8 + 1) = (int32_t)((uint32_t)v41 >> 8);
                        i8(v8 + 2) = (int32_t)((uint32_t)(v41 & 0xFF0000) >> 0x10);
                        v52 = v8 + 3;
                        i8(v52) = (int32_t)((uint32_t)(v41 & (int32_t)0xFF000000u) >> 0x18);
                    }
                    v8 = v52 + 1;
                    ++i;
                    ++v19;
                    if (i >= c) {
                        v33 = v36;
                        break;
                    }
                }
            }
            v25 = v33 < d;
            if (v25 == 0) break;
        }
    }
    return ret(v25);
}
DECOMP_PORT(0034FFE0, 0)

// TextureFromPicture
static void decomp_00350210(void) {
    Frame frame(0x4C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v15;
    int32_t v22;
    int32_t v36;
    int32_t v54;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    uint64_t v62;
    uint64_t v63;
    uint64_t v64;
    int32_t v65;
    int32_t v67;
    uint64_t v69;
    uint64_t v70;
    uint64_t v71;
    int32_t i;
    int32_t v75;
    int32_t v80;
    int32_t v84;
    int32_t v88;
    int32_t v91;
    int32_t v92;
    int32_t v95;
    int32_t v98;
    int32_t v101;
    int32_t v106;
    int32_t j;
    int32_t v108;
    int32_t v117;
    int32_t v118;
    int32_t v135;
    int32_t v138;
    int32_t v139;
    int32_t v140;
    int32_t v142;
    int32_t v143;
    int32_t v146;
    int32_t v149;
    int32_t v152;
    int32_t v157;
    int32_t v158;
    int32_t k;
    int32_t v160;
    int32_t v169;
    int32_t v170;
    int32_t v175;
    int32_t v176;
    int32_t v178;
    int32_t v179;
    int32_t v181;
    int32_t v182;
    int32_t v186;
    int32_t v187;
    int32_t v189;
    int32_t v190;
    int32_t v212;
    int32_t v213;
    int32_t v214;
    int32_t v215;
    int32_t v220;
    int32_t v221;
    int32_t v222;
    int32_t v230;
    int32_t v238;
    int32_t v241;
    i32(frame.sp + 0x414) = self;
    v15 = b;
    v22 = call(f_0034A1D0, 0x35025C, d >= c ? d : c);
    call(f_0012EAB8, 0x350268, 0x80);
    v36 = call(f_0012E7D0, 0x35027C, v22 * v22 + 0x480, 0x4287B0 /* "stex" */);
    i32(frame.sp + 0x418) = v36 + 4;
    call(f_003A5FD0, 0x350298, v36 + 4, 0, 0x44);
    i32(v36 + 0xC) = 1;
    i8(v36 + 0x10) = 9;
    v54 = v36 + 0x50;
    i8(v36 + 0x11) = 2;
    i8(v36 + 0x12) = 3;
    i32(v36 + 4) = v22;
    i32(v36 + 8) = v22;
    i8(v36 + 0x13) = 0;
    i8(v36 + 0x15) = 0;
    i32(v36 + 0x1C) = v36 + 0x50;
    if (((v15 | (v36 + 0x50)) & 7) == 0) {
        v56 = v15 + 0x400;
        i32(frame.sp + 0x41C) = frame.sp + 0x410;
        v57 = v36 + 0x480;
        v67 = v56;
        v59 = v22 < 0x20;
        v60 = frame.sp + 0x10;
        for (;;) {
            v69 = u64(v15 + 8);
            v70 = u64(v15 + 0x10);
            v71 = u64(v15 + 0x18);
            u64(v54) = u64(v15);
            u64(v54 + 8) = v69;
            u64(v54 + 0x10) = v70;
            u64(v54 + 0x18) = v71;
            v15 += 0x20;
            v54 += 0x20;
            if (v15 == v67) {
                v65 = i32(v36 + 0xC);
                break;
            }
        }
    } else {
        v56 = v15 + 0x400;
        i32(frame.sp + 0x41C) = frame.sp + 0x410;
        v57 = v36 + 0x480;
        v58 = v56;
        v59 = v22 < 0x20;
        v60 = frame.sp + 0x10;
        for (;;) {
            v62 = u64(v15 + 8);
            v63 = u64(v15 + 0x10);
            v64 = u64(v15 + 0x18);
            u64(v54) = u64(v15);
            u64(v54 + 8) = v62;
            u64(v54 + 0x10) = v63;
            u64(v54 + 0x18) = v64;
            v15 += 0x20;
            v54 += 0x20;
            if (v15 == v58) {
                v65 = i32(v36 + 0xC);
                break;
            }
        }
    }
    i32(frame.sp + 8) = 4;
    i = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 4) = v22;
    i32(frame.sp) = v22;
    if (v65 > 0) {
        for (;;) {
            v75 = i * 4;
            ++i;
            i32(v36 + v75 + 0x20) = frame.sp;
            if (i >= v65) break;
        }
    }
    i32(v36 + 0x1C) = v36 + 0x50;
    i32(v36 + 0x20) = v57;
    if (v59 != 0) {
        v138 = v22 * v22;
        v139 = 0;
        if (v138 > 0) {
            v140 = v57;
            v142 = v138 & 3;
            if (v138 > 0) {
                v143 = v140 + v139;
                if (v142 == 0) goto L3505A0;
                v146 = v140 + v139;
                if (v142 < 2) goto L35058C;
                v149 = v57 + v139;
                if (v142 >= 3) {
                    i8(v57) = 0xFF;
                    v139 = 1;
                    v149 = v57 + 1;
                }
                i8(v149) = 0xFF;
                ++v139;
            }
            v146 = v140 + v139;
L35058C:
            ++v139;
            i8(v146) = 0xFF;
            v143 = v140 + v139;
            if (v139 >= v138) goto L3505CC;
L3505A0:
            for (;;) {
                v152 = v139 + v140;
                i8(v143) = 0xFF;
                i8(v152 + 1) = 0xFF;
                i8(v152 + 2) = 0xFF;
                v139 += 4;
                i8(v152 + 3) = 0xFF;
                v143 = v140 + v139;
                if (v139 >= v138) break;
            }
        }
L3505CC:
        v157 = 0;
        if (d > 0) {
            v158 = v57;
            for (;;) {
                k = 0;
                if (c <= 0) {
                    ++v157;
                } else {
                    v160 = v157 + 1;
                    for (;;) {
                        v169 = v157 * v22 + k;
                        v170 = u8(v56 + (v157 * c + k));
                        ++k;
                        i8(v158 + v169) = v170;
                        if (k >= c) {
                            v157 = v160;
                            break;
                        }
                    }
                }
                if (v157 >= d) break;
            }
        }
        v135 = i32(v36 + 0x1C);
    } else {
        v80 = v22 * v22;
        v84 = call(f_0012E7D0, 0x35040C, v80, 0x4287B8 /* "tmp_image_data" */);
        v88 = 0;
        if (v80 > 0) {
            v91 = v80 & 3;
            if (v80 > 0) {
                v92 = v84 + v88;
                if (v91 == 0) goto L350478;
                v95 = v84 + v88;
                if (v91 < 2) goto L350460;
                v98 = v84 + v88;
                if (v91 >= 3) {
                    i8(v84) = 0xFF;
                    v88 = 1;
                    v98 = v84 + 1;
                }
                i8(v98) = 0xFF;
                ++v88;
            }
            v95 = v84 + v88;
L350460:
            ++v88;
            i8(v95) = 0xFF;
            v92 = v84 + v88;
            if (v88 >= v80) goto L3504A4;
L350478:
            for (;;) {
                v101 = v88 + v84;
                i8(v92) = 0xFF;
                i8(v101 + 1) = 0xFF;
                i8(v101 + 2) = 0xFF;
                v88 += 4;
                i8(v101 + 3) = 0xFF;
                v92 = v84 + v88;
                if (v88 >= v80) break;
            }
        }
L3504A4:
        v106 = 0;
        if (d > 0) {
            for (;;) {
                j = 0;
                if (c <= 0) {
                    ++v106;
                } else {
                    v108 = v106 + 1;
                    for (;;) {
                        v117 = v106 * v22 + j;
                        v118 = u8(v56 + (v106 * c + j));
                        ++j;
                        i8(v84 + v117) = v118;
                        if (j >= c) {
                            v106 = v108;
                            break;
                        }
                    }
                }
                if (v106 >= d) break;
            }
        }
        call(f_00357B58, 0x350520, 8, v22, v22, v84, v57);
        if (v84 == 0) {
            v135 = i32(v36 + 0x1C);
        } else {
            call(f_0012DC38, 0x350530, v84);
            v135 = i32(v36 + 0x1C);
        }
    }
    v175 = 0;
    v176 = i32(frame.sp + 0x41C);
    v178 = v60;
    v179 = v135;
    for (;;) {
        v181 = v175 & 8;
        v182 = v175 & 0x10;
        i32(frame.sp + 0x410) = i32(v179);
        v186 = i8(v179 + 1);
        v187 = i8(v179 + 2);
        i8(frame.sp + 0x410) = i8(v179);
        i8(frame.sp + 0x411) = v186;
        i8(frame.sp + 0x412) = v187;
        v189 = v175 & -25;
        v190 = v175 + 1;
        i8(v176 + 3) = (int32_t)((uint32_t)u8(v179 + 3) >> 1) + (int32_t)((uint32_t)u8(v179) >> 7);
        v175 += 2;
        i32(v178 + ((v181 * 2) | (v182 >> 1) | v189) * 4) = i32(frame.sp + 0x410);
        i32(frame.sp + 0x410) = i32(v179 + 4);
        v212 = i8(v179 + 5);
        v213 = i8(v179 + 6);
        i8(frame.sp + 0x410) = i8(v179 + 4);
        i8(frame.sp + 0x411) = v212;
        i8(frame.sp + 0x412) = v213;
        v214 = u8(v179 + 7);
        v215 = u8(v179 + 4);
        v179 += 8;
        i8(v176 + 3) = (int32_t)((uint32_t)v214 >> 1) + (int32_t)((uint32_t)v215 >> 7);
        i32(v178 + (((v190 & 8) * 2) | ((v190 & 0x10) >> 1) | (v190 & -25)) * 4) = i32(frame.sp + 0x410);
        if (v175 >= 0x100) {
            v220 = v135;
            v221 = v60;
            v222 = 0xFF;
            for (;;) {
                v222 -= 8;
                i32(v220) = i32(v221);
                i32(v220 + 4) = i32(v221 + 4);
                i32(v220 + 8) = i32(v221 + 8);
                i32(v220 + 0xC) = i32(v221 + 0xC);
                i32(v220 + 0x10) = i32(v221 + 0x10);
                i32(v220 + 0x14) = i32(v221 + 0x14);
                i32(v220 + 0x18) = i32(v221 + 0x18);
                v230 = i32(v221 + 0x1C);
                v221 += 0x20;
                i32(v220 + 0x1C) = v230;
                v220 += 0x20;
                if (v222 < 0) {
                    v238 = call(f_00355270, 0x350798, 0x4287C8 /* "PBMPImage.tex" */, i32(frame.sp + 0x418));
                    v241 = i32(frame.sp + 0x414);
                    i32(v36) = v238;
                    i32(v241) = v36;
                    return ret(v238);
                }
            }
        }
    }
}
DECOMP_PORT(00350210, kDiffNoResult)

// TexturesStaticInit
static void decomp_003507D8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x3507EC, 0x4CD490));
}
DECOMP_PORT(003507D8, 0)

// TexturesBegin
static void decomp_003507F8(void) {
    Frame frame(0x50);
    i32(0x4CD4AC) = 0;
    int32_t v15 = 0;
    texture::order_is_old() = 1;
    int32_t v16 = texture::kCount - 1;
    texture::list() = call(f_0012E7D0, 0x350844, texture::kCount * texture::kSize, 0x4288E0 /* "texlist" */);
    call(f_00352D28, 0x35084C);
    int32_t v23 = texture::list();
    for (;;) {
        v16 -= 8;
        call(f_003A5FD0, 0x350864, v23 + v15, 0, 0x44);
        call(f_003A5FD0, 0x35087C, texture::list() + v15 + 0x44, 0, 0x44);
        call(f_003A5FD0, 0x350894, texture::list() + v15 + 0x88, 0, 0x44);
        call(f_003A5FD0, 0x3508AC, texture::list() + v15 + 0xCC, 0, 0x44);
        call(f_003A5FD0, 0x3508C4, texture::list() + v15 + 0x110, 0, 0x44);
        call(f_003A5FD0, 0x3508DC, texture::list() + v15 + 0x154, 0, 0x44);
        call(f_003A5FD0, 0x3508F4, texture::list() + v15 + 0x198, 0, 0x44);
        int32_t v79 = v15 + 0x1DC;
        v15 += 0x220;
        call(f_003A5FD0, 0x350910, texture::list() + v79, 0, 0x44);
        v23 = texture::list();
        if (v16 < 0) {
            texture::bound() = -2;
            call(f_00352520, 0x350944, 0x4D2CE8, 5, 5, 1, 2, 0);
            int32_t v101 = 0xFF;
            int32_t v102 = i32(0x4D2D04) + 0x3FC;
            for (;;) {
                i32(v102) = (int32_t)0x80FFFFFFu;
                v101 -= 0x10;
                i32(v102 - 4) = (int32_t)0x80FFFFFFu;
                i32(v102 - 8) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0xC) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x10) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x14) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x18) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x1C) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x20) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x24) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x28) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x2C) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x30) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x34) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x38) = (int32_t)0x80FFFFFFu;
                i32(v102 - 0x3C) = (int32_t)0x80FFFFFFu;
                v102 -= 0x40;
                if (v101 < 0) {
                    int32_t v103 = 0;
                    int32_t v106 = 0;
                    for (;;) {
                        int32_t v107 = v103 + 1;
                        int32_t v108 = 0x3F;
                        for (;;) {
                            v108 -= 8;
                            i8(i32(0x4D2CE8) + v106) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0x20) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0x40) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0x60) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0x80) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0xA0) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0xC0) = 0xFF;
                            i8(v106 + i32(0x4D2CE8) + 0xE0) = 0xFF;
                            v106 += 0x100;
                            if (v108 < 0) {
                                v103 = v107;
                                v106 = v103;
                                if (v103 < 0x40) break;
                                texture::none_on_chip() = call(f_003549B8, 0x350A48, 0x4D2CE8, 0);
                                i32(0x3DD678) = -1;
                                return ret(0x3E0000);
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(003507F8, kDiffNoResult)

// TexturesEnd
static void decomp_00350A78(void) {
    Frame frame(0x60);
    int32_t v74;
    int32_t v5 = i32(0x3DD67C);
    if (v5 != -1) {
        call(f_00351320, 0x350AAC, v5);
        i32(0x3DD67C) = -1;
    }
    int32_t v15 = 0;
    call(f_00360B40, 0x350ACC, texture::none_on_chip());
    int32_t v23 = 0;
    for (;;) {
        int32_t v25 = v23 + texture::list();
        if (i32(v25) != 0) call(f_00331DF0, 0x350AF0, 0x4288E8 /* "gxTexture: texture %d (%s) still in use" */, v15, v25 + 4);
        int32_t v33 = texture::list();
        int32_t v35 = v23 + v33 + 0x44;
        int32_t v37 = v15 + 1;
        if (i32(v35) != 0) {
            call(f_00331DF0, 0x350B14, 0x4288E8 /* "gxTexture: texture %d (%s) still in use" */, v37, v35 + 4);
            v33 = texture::list();
        }
        int32_t v44 = v23 + v33 + 0x88;
        int32_t v46 = v15 + 2;
        if (i32(v44) != 0) call(f_00331DF0, 0x350B38, 0x4288E8 /* "gxTexture: texture %d (%s) still in use" */, v46, v44 + 4);
        int32_t v54 = v23 + texture::list() + 0xCC;
        int32_t v56 = v15 + 3;
        if (i32(v54) != 0) call(f_00331DF0, 0x350B5C, 0x4288E8 /* "gxTexture: texture %d (%s) still in use" */, v56, v54 + 4);
        v15 += 4;
        v23 += 0x110;
        if (v15 >= texture::kCount) {
            call(f_00354980, 0x350B78, 0x4D2CE8);
            int32_t v68 = call(f_00353A40, 0x350B80);
            int32_t v71 = texture::list();
            if (v71 == 0) {
                v74 = i32(0x3DD678);
            } else {
                v68 = call(f_0012DC38, 0x350B94, v71);
                v74 = i32(0x3DD678);
            }
            texture::list() = 0;
            if (v74 != -1) {
                v68 = call(f_00351320, 0x350BAC, v74);
                i32(0x3DD678) = -1;
            }
            return ret(v68);
        }
    }
}
DECOMP_PORT(00350A78, kDiffNoResult)

// RenderTargetSet
static void decomp_00350BD0(void) {
    const int32_t self = arg(0);
    if ((uint32_t)(self + 2) < (uint32_t)2) {
        i32(0x3DD678) = -1;
        return ret(-1);
    }
    i32(0x3DD678) = self;
    return tail(f_0035DAD0, i32(self * 0x44 + texture::list() + 0x18));
}
DECOMP_PORT(00350BD0, kDiffNoResult)

// RenderTargetSetCopy
static void decomp_00350C18(void) {
    const int32_t self = arg(0);
    return tail(f_0035CF40, i32(self * 0x44 + texture::list() + 0x18));
}
DECOMP_PORT(00350C18, kDiffNoResult)

// RenderTargetUnset
static void decomp_00350C38(void) {
    const int32_t self = arg(0);
    if ((uint32_t)(self + 2) < (uint32_t)2) {
        i32(0x3DD680) = -1;
        return ret(-1);
    }
    i32(0x3DD680) = self;
    return tail(f_0035DBD0);
}
DECOMP_PORT(00350C38, kDiffNoResult)

// TextureIsForTeam
static void decomp_00350C80(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v9 = 0;
    if (call(f_003A79D8, 0x350CB8, self, 0x4289E8 /* "team" */, 3) == 0) {
        int32_t v19 = i8(self + 4);
        if (v19 >= 0x30) v9 = v19 < 0x3A;
    }
    int32_t i = 0;
    if (i32(0x3DD688) == 0) {
        v35 = i32(0x4D2D3C);
    } else {
        int32_t v23 = 0;
        for (;;) {
            ++i;
            int32_t v29 = call(f_003A72D8, 0x350D04, self, i32(v23 + 0x3DD688));
            v23 = i * 4;
            v9 = v29 == 0 ? 1 : v9;
            if (i32(v23 + 0x3DD688) == 0) {
                v35 = i32(0x4D2D3C);
                break;
            }
        }
    }
    int32_t v38 = v9;
    if (v35 == 0) v38 = call(f_003A7E80, 0x350D48, self, 0x4289F8 /* "envmap" */) == 0 ? 0 : v9;
    return ret(v38);
}
DECOMP_PORT(00350C80, 0)

// TextureCreateRecord
static void decomp_00350D78(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v30;
    if (call(f_0034F878, 0x350DB4) != 0) {
        v30 = i32(self);
    } else {
        if (c != i32(0x3DD6B4)) call(f_00331E48, 0x350DD8, 0x428A08 /* "texture: create %s in scene" */, c);
        v30 = i32(self);
    }
    int32_t i = 0;
    int32_t v32 = i32(self + 4);
    int32_t v34 = i32(self + 8);
    for (;;) {
        v30 = v30 >> 1;
        if (v30 == 0) {
            int32_t v35 = v32;
            int32_t j = 0;
            int32_t v37 = i - 2;
            for (;;) {
                v35 = v35 >> 1;
                if (v35 == 0) {
                    int32_t v41 = 7 >= v34 ? v34 : 7;
                    int32_t v44 = v37 < v41 ? v37 : v41;
                    int32_t v45 = frame.sp;
                    if (v44 <= 0) {
                        call(f_00331DF0, 0x350E60, 0x428A28 /* "texture: %s has %d mips! iMin(%d, %d - %d)" */, c, v44, v41, i, 3);
                        v45 = frame.sp;
                    }
                    call(f_003A5FD0, 0x350E70, v45, 0, 0x24);
                    int32_t v62 = u8(self + 0xC);
                    int32_t v64 = i32(self + 0x18);
                    i32(frame.sp + 8) = u8(self + 0x15) == 1;
                    i32(frame.sp) = v62 & 0xF7;
                    i32(frame.sp + 4) = b != 0 ? 2 : 1;
                    i32(frame.sp + 0xC) = v44;
                    i32(frame.sp + 0x18) = self + 0x1C;
                    i32(frame.sp + 0x1C) = v64;
                    i32(frame.sp + 0x20) = d;
                    i32(frame.sp + 0x10) = i;
                    i32(frame.sp + 0x14) = j;
                    if (b != 0) {
                        int32_t v73 = (1 << (i & 0x1F)) << (j & 0x1F);
                        int32_t v84 = i32(0x4CD4AC) + quotient(v73 * 4, 3) + 0x400;
                        int32_t v85 = -1 < quotient(v73 * 4, 3) + 0x400;
                        int32_t v87 = -1 < v84;
                        i32(0x4CD4AC) = v84;
                        call(f_00331E48, 0x350F20, 0x428A58 /* "static: %16s  (%8dK, %8dK)" */, c, (v85 != 0 ? quotient(v73 * 4, 3) + 0x400 : quotient(v73 * 4, 3) + 0x7FF) >> 0xA, (v87 != 0 ? v84 : v84 + 0x3FF) >> 0xA, v87, v85, 0x4D0000);
                    }
                    return ret(call(f_00360408, 0x350F2C, frame.sp, c));
                }
                ++j;
            }
        } else {
            ++i;
        }
    }
}
DECOMP_PORT(00350D78, 0)

// TextureLoadNamed
static void decomp_00350F58(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v136;
    int32_t v145;
    int32_t v20;
    int32_t v23;
    int32_t v154;
    int32_t v156;
    int32_t v30;
    int32_t v32;
    int32_t v161;
    int32_t v34;
    int32_t v35;
    int32_t v37;
    int32_t v40;
    int32_t v42;
    int32_t v171;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v55;
    int32_t v63;
    int32_t v64;
    int32_t v74;
    int32_t v75;
    int32_t v84;
    int32_t v93;
    int32_t entry;
    int32_t v118;
    int32_t length;
    i32(frame.sp + 0x14) = c;
    texture::order_is_old() = 1;
    v20 = c != 0;
    if (i8(self) != 0) {
        if (v20 == 0) {
            v23 = call(f_00354A98, 0x350FB8, self);
            if (v23 >= 0) {
                v30 = v23 * 0x20 + 0x3DD6E0;
                goto L350FD8;
            }
        }
        v30 = self;
L350FD8:
        v32 = i8(v30);
        if (v32 != 0) {
            v34 = -1;
            if (v32 != 0x23) {
                v35 = 0;
                v37 = 0;
                for (;;) {
                    v40 = texture::list() + v37;
                    v42 = v40 + 4;
                    if (i32(v40) <= 0) {
                        v34 = -1 >= v34 ? v35 : v34;
                    } else if (call(f_003A72D8, 0x351018, v42, v30) == 0) {
                        v49 = v37 + 0x44;
                        if (i32(v40 + 0x14) != b) goto L351050;
                        v50 = texture::list();
                        if (v20 != 0) goto L351054;
                        v51 = i32(v40);
                        v52 = v35;
                        break;
                    }
                    v49 = v37 + 0x44;
L351050:
                    v50 = texture::list();
L351054:
                    v40 = v50 + v49;
                    v55 = v35 + 1;
                    if (i32(v40) <= 0) {
                        v34 = -1 >= v34 ? v55 : v34;
                    } else if (call(f_003A72D8, 0x351070, v40 + 4, v30) == 0) {
                        v63 = v37 + 0x88;
                        if (i32(v40 + 0x14) != b) goto L3510A4;
                        v64 = texture::list();
                        if (v20 != 0) goto L3510A8;
                        v51 = i32(v40);
                        goto L351138;
                    }
                    v63 = v37 + 0x88;
L3510A4:
                    v64 = texture::list();
L3510A8:
                    v40 = v64 + v63;
                    v55 = v35 + 2;
                    if (i32(v40) <= 0) {
                        v34 = -1 >= v34 ? v55 : v34;
                    } else if (call(f_003A72D8, 0x3510C4, v40 + 4, v30) == 0) {
                        v74 = v37 + 0xCC;
                        if (i32(v40 + 0x14) != b) goto L3510F8;
                        v75 = texture::list();
                        if (v20 != 0) goto L3510FC;
                        v51 = i32(v40);
                        goto L351138;
                    }
                    v74 = v37 + 0xCC;
L3510F8:
                    v75 = texture::list();
L3510FC:
                    v40 = v75 + v74;
                    v55 = v35 + 3;
                    if (i32(v40) <= 0) {
                        v34 = -1 >= v34 ? v55 : v34;
                        v35 += 4;
                    } else {
                        v35 += 4;
                        if (call(f_003A72D8, 0x351118, v40 + 4, v30) == 0 && i32(v40 + 0x14) == b) {
                            v84 = v35 < texture::kCount;
                            if (v20 != 0) goto L351158;
                            v51 = i32(v40);
                            goto L351138;
                        }
                    }
                    v84 = v35 < texture::kCount;
L351158:
                    v37 += 0x110;
                    if (v84 != 0) continue;
                    if (v34 < 0) call(f_00331DF0, 0x351174, 0x428A78 /* "Out of textures (%s)" */, v30);
                    v93 = i32(frame.sp + 0x14);
                    if (v20 != 0) {
                        call(f_003521E8, 0x351198, v93, v30);
                    } else {
                        v93 = call(f_00352400, 0x351184, v30);
                    }
                    if (v93 == 0) goto L3511A0;
                    entry = texture::list() + v34 * 0x44;
                    texture::shares(entry) = 1;
                    texture::is_made(entry) = v20;
                    i32(entry + 0x2C) = 0;
                    texture::uses(entry) = 0;
                    texture::needs_blending(entry) = u8(v93 + 0xD) != 0;
                    v118 = entry + 4;
                    if ((uint32_t)call(f_003A78A0, 0x3511E0, v30) >= (uint32_t)0x10) {
                        length = call(f_003A78A0, 0x3511FC, v30);
                        call(f_00331DF0, 0x351210, 0x428A90 /* "texture: "%s" is too long (%d >= %d)" */, v30, length, 0x10);
                        v118 = entry + 4;
                    }
                    call(f_003A778C, 0x35121C, v118, v30);
                    i32(entry + 0x14) = b;
                    if (v20 == 0) {
                        call(f_003A778C, 0x351238, frame.sp, v30);
                        v145 = call(f_003A7E30, 0x351248, frame.sp, 0x2E);
                        v154 = i8(0x4289DC);
                        i32(v145) = i32(0x4289D8 /* ".tm0" */);
                        i8(v145 + 4) = v154;
                        v156 = call(f_001323E8, 0x35127C, frame.sp, 0x54455820, frame.sp + 0x10);
                        v136 = 0;
                        if (v156 != 0) {
                            v161 = call(f_001323B0, 0x351290, v156);
                            call(f_00131AA8, 0x35129C, v156);
                            v136 = v161;
                        }
                    } else {
                        v136 = 0;
                    }
                    texture::large_file(entry) = v136;
                    if (v136 < 0x3E80) texture::large_file(entry) = 0;
                    texture::large_on_chip(entry) = 0;
                    texture::large_memory(entry) = 0;
                    texture::file(entry) = v93;
                    v171 = call(f_00350C80, 0x3512C4, v30);
                    i32(entry + 0x24) = v171;
                    texture::on_chip(entry) = call(f_00350D78, 0x3512DC, v93, v171, v30, 0);
                    texture::bound() = -2;
                    v52 = v34;
                    return ret(v52);
L351138:
                    v52 = v55;
                    break;
                }
                i32(v40) = v51 + 1;
                return ret(v52);
            }
        }
    }
L3511A0:
    v52 = -1;
    return ret(v52);
}
DECOMP_PORT(00350F58, 0)

// TextureForget
static void decomp_00351320(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v26;
    texture::order_is_old() = 1;
    int32_t v8 = -1;
    if (self != -1) {
        int32_t v15 = self * 0x44;
        int32_t v16 = texture::list();
        int32_t v17 = v15 + v16;
        int32_t v18 = i32(v17);
        if (v18 > 0) {
            v26 = v16 + v15;
        } else {
            call(f_00331DF0, 0x35137C, 0x428AB8 /* "gxForgetTexture: "%s" refcount = %d" */, v17 + 4, v18);
            v26 = texture::list() + v15;
        }
        if (i32(v26 + 0x20) != 0) {
            call(f_00331E48, 0x3513A4, 0x428AE0 /* "hey: gxForgetTexture: %s is in_place!" */, v26 + 4);
            return tail(frame, f_00355208, self);
        }
        v8 = i32(v26) - 1;
        i32(v26) = v8;
        if (v8 == 0) {
            v8 = i32(v26 + 0x1C);
            if (v8 != 0) {
                call(f_00352E70, 0x3513E0, self);
                call(f_00132548, 0x3513E8, i32(v26 + 0x1C));
                i32(v26 + 0x1C) = 0;
                v8 = call(f_00360B40, 0x3513F4, i32(v26 + 0x18));
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(00351320, 0)

// TextureBlendAndDepth
static void decomp_00351410(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t entry;
    int32_t v24;
    int32_t v27;
    int32_t v37;
    int32_t v39;
    int32_t v45;
    if (self == -1) return tail(frame, f_0034F700, 0);
    entry = texture::list() + self * 0x44;
    call(f_0034F700, 0x351454, u8(texture::file(entry) + 0xD) == 4);
    v24 = u8(texture::file(entry) + 0x14);
    if (v24 != 1) {
        v27 = v24 - 2;
        if (v24 != 3) goto L35147C;
    }
    call(f_0034DFE0, 0x351478, 8);
    v27 = v24 - 2;
L35147C:
    if ((uint32_t)v27 >= (uint32_t)2) {
        v37 = texture::file(entry);
    } else {
        call(f_0034DFE0, 0x351490, 4);
        v37 = texture::file(entry);
    }
    v39 = u8(v37 + 0xE);
    call(f_0034F7C8, 0x3514A4, 0x10, (uint32_t)v39 < (uint32_t)2);
    v45 = 0;
    if (v39 == 2 || v39 == 0) v45 = 1;
    return tail(frame, f_0034F7C8, 0x20, v45);
}
DECOMP_PORT(00351410, kDiffNoResult)

// TextureBind
static void decomp_003514F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v48;
    if (self == texture::bound()) {
        call(f_00351410, 0x351514, self);
        return tail(frame, f_0034E8C8);
    }
    texture::bound() = self;
    call(f_00351410, 0x351530, self);
    if (self == -1) {
        call(f_0034E8C8, 0x351544);
        return tail(frame, f_00360680, texture::none_on_chip(), 0);
    }
    int32_t entry = texture::list() + self * 0x44;
    texture::uses(entry) = texture::uses(entry) + 1;
    call(f_0034E8C8, 0x351580);
    int32_t v46 = texture::large_on_chip(entry);
    if (v46 == 0) {
        v48 = call(f_00360680, 0x3515A8, texture::on_chip(entry), 0);
    } else {
        v48 = call(f_00360680, 0x351594, v46, 0);
    }
    return ret(v48);
}
DECOMP_PORT(003514F0, kDiffNoResult)

// TextureSwapEverywhere
static void decomp_003515B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14 = call(f_00354A98, 0x3515DC, self);
    if (v14 < 0) {
        v14 = texture_swap_all::count();
        texture_swap_all::count() = v14 + 1;
    }
    int32_t v18 = v14 * 0x20;
    call(f_003A778C, 0x35160C, v18 + 0x3DD6D0, self);
    return tail(frame, f_003A778C, v18 + 0x3DD6E0, b);
}
DECOMP_PORT(003515B8, 0)

// gxTextureSummary
// TexturesPrintUse
static void decomp_00351638(void) {
    Frame frame(texture::kCount * 4 + 0x50);
    int32_t v13;
    int32_t v55;
    int32_t v3 = frame.sp;
    int32_t v7 = 0;
    int32_t v9 = 0;
    int32_t v11 = texture::list();
    for (;;) {
        if (i32(v11) <= 0) {
            v13 = i32(v11 + 0x44);
        } else {
            i32(v3) = v7;
            ++v9;
            v3 += 4;
            v13 = i32(v11 + 0x44);
        }
        int32_t v14 = v7 + 1;
        if (v13 > 0) {
            i32(v3) = v14;
            ++v9;
            v3 += 4;
        }
        int32_t v16 = v7 + 2;
        if (i32(v11 + 0x88) > 0) {
            i32(v3) = v16;
            ++v9;
            v3 += 4;
        }
        int32_t v18 = v7 + 3;
        if (i32(v11 + 0xCC) > 0) {
            i32(v3) = v18;
            ++v9;
            v3 += 4;
        }
        int32_t v20 = v7 + 4;
        if (i32(v11 + 0x110) > 0) {
            i32(v3) = v20;
            ++v9;
            v3 += 4;
        }
        int32_t v22 = v7 + 5;
        if (i32(v11 + 0x154) > 0) {
            i32(v3) = v22;
            ++v9;
            v3 += 4;
        }
        int32_t v24 = v7 + 6;
        if (i32(v11 + 0x198) > 0) {
            i32(v3) = v24;
            ++v9;
            v3 += 4;
        }
        int32_t v26 = v7 + 7;
        if (i32(v11 + 0x1DC) > 0) {
            i32(v3) = v26;
            ++v9;
            v3 += 4;
        }
        v7 += 8;
        v11 += 0x220;
        if (v7 >= texture::kCount) {
            int32_t v33 = call(f_003A6130, 0x351750, frame.sp, v9, 4, 0x354F38);
            if (v9 != 0) {
                v33 = call(f_00331E48, 0x351764, 0x428B28 /* "gxTextureSummary:" */);
                int32_t i = 0;
                if (v9 > 0) {
                    v33 = i * 4;
                    for (;;) {
                        int32_t v51 = texture::list() + i32(frame.sp + v33) * 0x44;
                        if (i32(v51 + 0x24) == 0) {
                            v55 = 0x428B60;
                        } else {
                            v55 = 0x428B50 /* "(static)" */;
                        }
                        ++i;
                        call(f_00331E48, 0x3517C4, 0x428B40 /* "%16s : %4d %s" */, v51 + 4, i32(v51 + 0x40), v55);
                        v33 = i * 4;
                        if (i >= v9) break;
                    }
                }
            }
            return ret(v33);
        }
    }
}
DECOMP_PORT(00351638, 0)

// gxCreateTexture
// TextureCreateFromPixels
static void decomp_003517F0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v32;
    int32_t v34;
    int32_t v36;
    int32_t v43;
    texture::order_is_old() = 1;
    int32_t v6 = e & 1;
    int32_t v8 = (e >> 1) & 1;
    int32_t v10 = 0;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    if (v6 != 0) v10 = (e & 8) == 0;
    int32_t v25 = v10 == 0 ? 2 : 3;
    int32_t v26 = v6 * 2;
    int32_t i = 0;
    if (c < 2) {
        v32 = e & 0x10;
        v34 = v26 != 0;
        v36 = 0;
    } else {
        v32 = e & 0x10;
        v34 = v26 != 0;
        for (;;) {
            c = c >> 1;
            ++i;
            if (c < 2) {
                v36 = 0;
                break;
            }
        }
    }
    if (d >= 2) {
        for (;;) {
            d = d >> 1;
            ++v36;
            if (d < 2) break;
        }
    }
    if (v8 == 0) {
        v43 = 1;
    } else {
        v43 = 7 >= v36 ? v36 : 7;
    }
    int32_t v45 = -1;
    if (i32(texture::list() + 0x44) != 0) {
        int32_t j = 2;
        for (;;) {
            if (j >= texture::kCount) break;
            if (i32(j * 0x44 + texture::list()) == 0) {
                v45 = j;
                break;
            }
            ++j;
        }
        if (v45 < 0) call(f_00331DF0, 0x35195C, 0x428B68 /* "gxCreateTexture: Out of textures (%s)" */, i32(frame.sp), c, d, e, v6, 1, v8);
    } else {
        v45 = 1;
    }
    int32_t entry = texture::list() + v45 * 0x44;
    call(f_003A5FD0, 0x35197C, entry, 0, 0x44);
    texture::shares(entry) = 1;
    int32_t v80 = call(f_0012E870, 0x351994, 0x48, 0x428B90 /* "mem_tex" */);
    i32(entry + 0x14) = i32(frame.sp + 4);
    int32_t v85 = i32(frame.sp);
    texture::needs_blending(entry) = v34;
    texture::large_file(entry) = 0;
    texture::large_on_chip(entry) = 0;
    texture::large_memory(entry) = 0;
    i32(entry + 0x2C) = v80;
    call(f_003A778C, 0x3519BC, entry + 4, v85);
    call(f_00352520, 0x3519D8, i32(entry + 0x2C), i, v36, v43, (e & 4) != 0 ? 1 : v25, v26);
    if (v32 != 0) i8(i32(entry + 0x2C) + 0x19) = 1;
    int32_t v100 = i32(entry + 0x2C);
    texture::file(entry) = v100 + 4;
    texture::on_chip(entry) = call(f_003549B8, 0x3519FC, v100, 0);
    return ret(v45);
}
DECOMP_PORT(003517F0, 0)

// TextureCreateRenderTarget
static void decomp_00351A38(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v24;
    int32_t v18 = -1;
    int32_t v20 = texture::list();
    texture::order_is_old() = 1;
    if (i32(v20 + 0x44) != 0) {
        v24 = self < 2;
        int32_t i = 2;
        for (;;) {
            if (i >= texture::kCount) break;
            if (i32(i * 0x44 + texture::list()) == 0) {
                v18 = i;
                break;
            }
            ++i;
        }
        if (v18 < 0) call(f_00331DF0, 0x351AEC, 0x428BA0 /* "TextureCreateRenderTarget: Out of textures (%s)" */, 0x428B98 /* "rtarg" */, 0x4D0000, v20);
    } else {
        v18 = 1;
        v24 = self < 2;
    }
    int32_t entry = texture::list() + v18 * 0x44;
    call(f_003A5FD0, 0x351B0C, entry, 0, 0x44);
    texture::shares(entry) = 1;
    int32_t v56 = call(f_0012E870, 0x351B20, 0x48, 0x428B90 /* "mem_tex" */);
    i32(entry + 0x14) = 0;
    texture::large_file(entry) = 0;
    texture::large_on_chip(entry) = 0;
    texture::large_memory(entry) = 0;
    i32(entry + 0x2C) = v56;
    call(f_003A778C, 0x351B40, entry + 4, 0x428B98 /* "rtarg" */);
    int32_t v64 = self;
    int32_t j = 0;
    if (v24 == 0) {
        for (;;) {
            v64 = v64 >> 1;
            ++j;
            if (v64 < 2) {
                v64 = self;
                break;
            }
        }
    }
    int32_t k = 0;
    if (v24 == 0) {
        for (;;) {
            v64 = v64 >> 1;
            ++k;
            if (v64 < 2) break;
        }
    }
    call(f_00352520, 0x351BA8, i32(entry + 0x2C), j, k, 1, 2, 0);
    int32_t v76 = i32(entry + 0x2C);
    i32(v76 + 4) = self;
    int32_t v80 = i32(v76);
    texture::file(entry) = v76 + 4;
    i8(v76 + 0x10) = 2;
    i32(v76 + 8) = b;
    int32_t v82 = i32(entry + 0x2C);
    i32(v76 + 0xC) = 1;
    i32(v76 + 0x20) = v80;
    texture::on_chip(entry) = call(f_003549B8, 0x351BE0, v82, 1);
    return ret(v18);
}
DECOMP_PORT(00351A38, 0)

// gxGrabTexture
static void decomp_00351C10(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v65;
    int32_t v66;
    int32_t v70;
    int32_t v21;
    int32_t v28;
    int32_t v31;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v59;
    int32_t v61;
    if (self != -1) {
        v28 = 6;
        v31 = i32(texture::list() + self * 0x44 + 0x1C);
        v32 = u8(v31 + 0xC);
        v33 = v32 & 0xF7;
        v34 = 0;
        if (v33 == 1) {
            v34 = 8;
        } else {
            if (v33 >= 2) {
                if (v33 == 2) {
                    v28 = 3;
                    v34 = 0x10;
                    goto L351CE8;
                }
                if (v33 == 3) {
                    v28 = 5;
                    v34 = 0x20;
                    goto L351CE8;
                }
            } else if (v33 == 0) {
                v34 = 4;
                goto L351CE8;
            }
            call(f_00331DF0, 0x351CE8, 0x428BF8 /* "gxGrabTexture: bad tex_type 0x%x" */, v32, c);
        }
L351CE8:
        if (c < i32(v31 + 8)) {
            call(f_003A5FD0, 0x351D0C, b, 0, 0x24);
            i8(b) = v28;
            i8(b + 1) = 0x80;
            v59 = i32(v31 + c * 4 + 0x1C);
            v61 = i32(v31) >> (c & 0x1F);
            i32(b + 8) = v61;
            v65 = v61 * v34;
            i32(b + 4) = v59;
            v21 = 1;
            v66 = i32(v31 + 4);
            i32(b + 0x1C) = v61;
            v70 = v66 >> (c & 0x1F);
            i32(b + 0x20) = v70;
            i32(b + 0x10) = (-1 < v65 ? v65 : v65 + 7) >> 3;
            i32(b + 0xC) = v70;
            i32(b + 0x18) = 0;
            i32(b + 0x14) = 0;
            i32(0x3DD6B8) = self;
            i32(0x3DD6BC) = c;
            i32(0x4D2D40) = 0;
        } else {
            v21 = 0;
        }
    } else {
        call(f_00331DF0, 0x351C50, 0x428BD0 /* "gxGrabTexture: grabbing NULL texture!" */, b, c);
        v21 = 0;
    }
    return ret(v21);
}
DECOMP_PORT(00351C10, 0)

// TextureOfScreenMakeOpaque
static void decomp_00351DB0(void) {
    Frame frame(0x30);
    int32_t v32;
    int32_t v37;
    int32_t v44;
    int32_t entry;
    int32_t v15;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v20;
    int32_t v52;
    int32_t v28;
    int32_t v30;
    entry = texture::list() + i32(0x3DD6B8) * 0x44;
    v15 = texture::file(entry);
    if ((u8(v15 + 0xC) & 0xF7) == 3) {
        v20 = i32(0x3DD6BC);
        v28 = (i32(v15) >> (v20 & 0x1F)) * (i32(v15 + 4) >> (v20 & 0x1F));
        v30 = i32(v15 + v20 * 4 + 0x1C) + 3;
        if (v28 > 0) {
            v32 = (0 - v28) & 3;
            if (v32 == 0) {
                v48 = u8(v30);
L351E9C:
                for (;;) {
                    v28 -= 4;
                    v49 = u8(v30 + 4);
                    v50 = u8(v30 + 8);
                    v52 = u8(v30 + 0xC);
                    i8(v30) = (int32_t)((uint32_t)v48 >> 1) + (int32_t)((uint32_t)v48 >> 7);
                    i8(v30 + 4) = (int32_t)((uint32_t)v49 >> 1) + (int32_t)((uint32_t)v49 >> 7);
                    i8(v30 + 8) = (int32_t)((uint32_t)v50 >> 1) + (int32_t)((uint32_t)v50 >> 7);
                    i8(v30 + 0xC) = (int32_t)((uint32_t)v52 >> 1) + (int32_t)((uint32_t)v52 >> 7);
                    v30 += 0x10;
                    if (v28 > 0) break;
                    goto L351EF4;
                }
            } else {
                if (v32 < 3) {
                    v37 = u8(v30);
                    if (v32 < 2) {
                        --v28;
                        i8(v30) = (int32_t)((uint32_t)v37 >> 1) + (int32_t)((uint32_t)v37 >> 7);
                        v30 += 4;
                        v37 = u8(v30);
                    }
                    --v28;
                    i8(v30) = (int32_t)((uint32_t)v37 >> 1) + (int32_t)((uint32_t)v37 >> 7);
                    v30 += 4;
                }
                v44 = u8(v30);
                --v28;
                i8(v30) = (int32_t)((uint32_t)v44 >> 1) + (int32_t)((uint32_t)v44 >> 7);
                v30 += 4;
                if (v28 <= 0) goto L351EF4;
            }
            v48 = u8(v30);
            goto L351E9C;
        }
    }
L351EF4:
    call(f_00360AE8, 0x351EFC, texture::on_chip(entry));
    i32(0x3DD6BC) = -1;
    i32(0x3DD6B8) = -1;
    return ret(-1);
}
DECOMP_PORT(00351DB0, 0)

// gxCopyTexture
// TextureOfScreenCopy
static void decomp_00351F20(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v53;
    int32_t v81;
    int32_t i;
    int32_t v88;
    int32_t v89;
    int32_t v93;
    int32_t v108;
    if (self != -1) {
        i32(0x3DD6B8) = self;
        i32(0x4D2D40) = 1;
        v17 = i32(texture::list() + self * 0x44 + 0x1C);
    } else {
        v17 = 0;
        call(f_00331DF0, 0x351F6C, 0x428C20 /* "gxGrabOpaqueTexture: grabbing NULL texture" */, b, self);
    }
    v39 = i32(texture::list() + b * 0x44 + 0x1C);
    v40 = i32(v39);
    v41 = 0;
    if (v40 == i32(v17)) {
        if (i32(v39 + 4) == i32(v17 + 4) && i32(v39 + 8) == i32(v17 + 8)) v41 = u16(v39 + 0xC) == u16(v17 + 0xC);
        if (v41 != 0) {
            v49 = i32(v39 + 4);
            v50 = 0;
            v51 = u8(v39 + 0xC);
            v53 = v51 & 0xF7;
            if (v53 == 1) {
                v50 = 8;
            } else {
                if (v53 >= 2) {
                    if (v53 == 2) {
                        v50 = 0x10;
                        goto L3520E0;
                    }
                    if (v53 == 3) {
                        v50 = 0x20;
                        goto L3520E0;
                    }
                } else if (v53 == 0) {
                    v50 = 4;
                    goto L3520E0;
                }
                call(f_00331DF0, 0x3520E0, 0x428CF0 /* "gxCopyTexture: bad tex_type 0x%x" */, v51, v40);
            }
L3520E0:
            if ((uint32_t)v53 < (uint32_t)2) call(f_003A5E1C, 0x352108, i32(v17 + 0x18), i32(v39 + 0x18), (v53 == 1 ? 0x100 : 0x10) * 4);
            v81 = v40 * v49 * v50;
            i = 0;
            v88 = (-1 < v81 ? v81 : v81 + 7) >> 3;
            if (i32(v39 + 8) <= 0) {
                v108 = i32(0x3DD6B8);
            } else {
                v89 = v17 + 0x1C;
                for (;;) {
                    v93 = i * 4;
                    ++i;
                    call(f_003A5E1C, 0x352160, i32(v89 + v93), i32(v39 + v93 + 0x1C), v88);
                    v88 = (-1 < v88 ? v88 : v88 + 3) >> 2;
                    if (i >= i32(v39 + 8)) {
                        v108 = i32(0x3DD6B8);
                        break;
                    }
                }
            }
            call(f_00360AE8, 0x3521B0, i32(texture::list() + v108 * 0x44 + 0x18));
            i32(0x4D2D40) = 0;
            i32(0x3DD6B8) = -1;
            return ret(-1);
        }
    }
    call(f_00331E48, 0x35200C, 0x428C50 /* "gxCopyTexture: Can't copy textures with different formats." */, v41, v40);
    call(f_00331E48, 0x35202C, 0x428C90 /* "src %d x %d, mips %d, tex_type %d, alpha %d" */, i32(v39), i32(v39 + 4), i32(v39 + 8), u8(v39 + 0xC), u8(v39 + 0xD));
    return tail(frame, f_00331E48, 0x428CC0 /* "dest %d x %d, mips %d, tex_type %d, alpha %d" */, i32(v17), i32(v17 + 4), i32(v17 + 8), u8(v17 + 0xC), u8(v17 + 0xD));
}
DECOMP_PORT(00351F20, kDiffNoResult)

// TextureFileLink
static void decomp_003521E8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v13;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v25;
    int32_t v28;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    int32_t v37;
    int32_t v40;
    int32_t v43;
    int32_t v52;
    int32_t i;
    int32_t v55;
    int32_t v57;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t j;
    v10 = (int32_t)((uint32_t)u8(self + 0xC) >> 3) & 1;
    if (v10 == 0) {
        v13 = i32(self + 0x18);
        v15 = i32(self + 8);
        if (v13 != 0) i32(self + 0x18) = self + v13;
        v17 = v15 + 1;
        if (v15 >= 0) {
            v18 = self + 0x1C;
            v20 = (0 - v17) & 3;
            v21 = self + 0x1C;
            if (v20 != 0) {
                if (v20 < 3) {
                    if (v20 >= 2) {
                        v28 = i32(v18);
                    } else {
                        v25 = i32(self + 0x1C);
                        if (v25 == 0) {
                            i32(self + 0x1C) = 0;
                        } else {
                            i32(self + 0x1C) = self + v25;
                        }
                        v21 += 4;
                        v18 += 4;
                        --v17;
                        v28 = i32(v18);
                    }
                    v30 = self + v28;
                    if (v28 == 0) {
                        i32(v21) = 0;
                    } else {
                        i32(v21) = v30;
                    }
                    v21 += 4;
                    v18 += 4;
                    --v17;
                }
                v31 = i32(v18);
                if (v31 == 0) {
                    i32(v21) = 0;
                } else {
                    i32(v21) = self + v31;
                }
                v21 += 4;
                --v17;
                v18 += 4;
                if (v17 == 0) goto L352348;
            }
            for (;;) {
                v34 = i32(v18);
                if (v34 == 0) {
                    i32(v21) = 0;
                } else {
                    i32(v21) = self + v34;
                }
                v37 = i32(v18 + 4);
                if (v37 == 0) {
                    i32(v21 + 4) = 0;
                } else {
                    i32(v21 + 4) = self + v37;
                }
                v40 = i32(v18 + 8);
                if (v40 == 0) {
                    i32(v21 + 8) = 0;
                } else {
                    i32(v21 + 8) = self + v40;
                }
                v43 = i32(v18 + 0xC);
                if (v43 == 0) {
                    i32(v21 + 0xC) = 0;
                } else {
                    i32(v21 + 0xC) = self + v43;
                }
                v21 += 0x10;
                v17 -= 4;
                v18 += 0x10;
                if (v17 == 0) break;
            }
        }
L352348:
        call(f_003A5FD0, 0x352358, frame.sp, 0, 0x24);
        v52 = u8(self + 0x15);
        i = 0;
        v55 = i32(self + 8);
        v57 = i32(self + 4);
        i32(frame.sp) = u8(self + 0xC);
        i32(frame.sp + 8) = v52 == 1;
        i32(frame.sp + 0xC) = v55;
        i32(frame.sp + 4) = 0;
        v59 = i32(self);
        v60 = i32(self + 0x18);
        for (;;) {
            v59 = v59 >> 1;
            if (v59 == 0) {
                i32(frame.sp + 0x10) = i;
                v61 = v57;
                j = 0;
                for (;;) {
                    v61 = v61 >> 1;
                    if (v61 == 0) {
                        i32(frame.sp + 0x14) = j;
                        i32(frame.sp + 0x18) = self + 0x1C;
                        i32(frame.sp + 0x1C) = v60;
                        call(f_00360060, 0x3523D8, frame.sp, b);
                        v10 = u8(self + 0xC) | 8;
                        i8(self + 0xC) = v10;
                        return ret(v10);
                    }
                    ++j;
                }
            } else {
                ++i;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(003521E8, kDiffNoResult)

// TextureFileLoad
static void decomp_00352400(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v28;
    int32_t v11 = self;
    for (;;) {
        i32(frame.sp + 8) = 0;
        i32(frame.sp + 0xC) = 0;
        v20 = call(f_00132638, 0x352454, v11, 0x54455820, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
        if (v20 != 0) {
            if ((v20 & 0x7F) != 0) call(f_00331DF0, 0x352490, 0x428D28 /* "tt_texture(%s) misaligned (0x%x)" */, v11, v20);
            int32_t v36 = i32(frame.sp);
            if (v36 != 0xA) call(f_00331DF0, 0x3524AC, 0x428D50 /* "tt_texture(%s) bad version (%d)" */, v11, v36);
            if (i32(frame.sp + 0xC) != 0) call(f_003521E8, 0x3524C0, v20, v11);
            if (call(f_003A79D8, 0x3524D4, v11, 0x4289F0 /* "sky" */, 3) != 0) {
                v28 = v20;
                if (call(f_003A79D8, 0x3524EC, v11, 0x428D70 /* "n-sky" */, 5) != 0) break;
            }
            i8(v20 + 0xE) = 3;
            v28 = v20;
            break;
        }
        int32_t v27 = v11 != 0x428D18 /* "badtex.tex" */;
        v11 = 0x428D18 /* "badtex.tex" */;
        if (v27 == 0) {
            v28 = 0;
            break;
        }
    }
    return ret(v28);
}
DECOMP_PORT(00352400, 0)

// TextureMemoryCreate
static void decomp_00352520(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v66;
    int32_t v6;
    int32_t v70;
    int32_t v9;
    int32_t v15;
    int32_t v82;
    int32_t v83;
    int32_t v22;
    int32_t v91;
    int32_t v92;
    int32_t v100;
    int32_t v40;
    int32_t v47;
    int32_t i;
    v6 = 1 << (b & 0x1F);
    v9 = 1 << (c & 0x1F);
    v15 = e & 0xFF;
    v22 = v6 * v9;
    if (v15 != 0) {
        if (v15 != 1) {
            if (v15 != 3) {
                if (v15 != 2) {
                    call(f_00331DF0, 0x3525B0, 0x428D78 /* "alloc_mem_texture: unsupported tex_type 0x%x" */, v15, c, d, e, f);
                } else {
                    v22 *= 2;
                }
            } else {
                v22 *= 4;
            }
        }
    } else {
        v22 = (v22 + (int32_t)((uint32_t)v22 >> 0x1F)) >> 1;
    }
    v40 = v22 + 0xF;
    if (d >= 2) v40 = quotient(v22 * 4, 3) + 0xF;
    v47 = v40 & -16;
    call(f_003A5FD0, 0x3525E8, self + 4, 0, 0x44);
    i8(self + 0x11) = f & 0xFF;
    i32(self + 4) = v6;
    i32(self + 8) = v9;
    i = 0;
    i32(self + 0xC) = d;
    i8(self + 0x10) = v15;
    i8(self + 0x19) = 0;
    i8(self + 0x13) = 0;
    i8(self + 0x14) = 0;
    i8(self + 0x17) = 0;
    i8(self + 0x12) = 3;
    i8(self + 0x15) = 5;
    i8(self + 0x16) = 0x32;
    call(f_0012EAB8, 0x352634, 0x80);
    v66 = call(f_0012E7D0, 0x352644, v47 + 0x400, 0x428DA8 /* "am_tex_dat" */);
    v70 = v66;
    i32(self + 0x1C) = v66 + v47;
    i32(self) = v66;
    if (d > 0) {
        for (;;) {
            i32(self + i * 4 + 0x20) = v70;
            if ((v15 & 0xF7) == 1) {
                v83 = 8;
            } else {
                if ((v15 & 0xF7) >= 2) {
                    if ((v15 & 0xF7) == 2) {
                        v83 = 0x10;
                        goto L3526D4;
                    }
                    if ((v15 & 0xF7) == 3) {
                        v83 = 0x20;
                        goto L3526D4;
                    }
                    v82 = v15;
                } else {
                    if ((v15 & 0xF7) == 0) {
                        v83 = 4;
                        goto L3526D4;
                    }
                    v82 = v15;
                }
                call(f_00331DF0, 0x3526D0, 0x4288A8 /* "texture: get_bits_per_texel: unknown tex type %d" */, v82);
                v83 = 0;
            }
L3526D4:
            v91 = v9 >> (i & 0x1F);
            v92 = v6 >> (i & 0x1F);
            ++i;
            v100 = v92 * v91 * v83;
            v66 = (-1 < v100 ? v100 : v100 + 7) >> 3;
            v70 += v66;
            if (i >= d) break;
        }
    }
    return ret(v66);
}
DECOMP_PORT(00352520, kDiffNoResult)

// TextureDrawOrderCompare
static void decomp_00352738(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v11;
    int32_t v42;
    int32_t v21;
    int32_t v8 = i32(self);
    int32_t v10 = i32(b);
    if (v8 != -1) {
        v11 = u8(i32(texture::list() + v8 * 0x44 + 0x1C) + 0x11);
    } else {
        v11 = 5;
    }
    if (v10 != -1) {
        v21 = u8(i32(texture::list() + v10 * 0x44 + 0x1C) + 0x11);
    } else {
        v21 = 5;
    }
    int32_t v30 = v11 - v21;
    if (v11 == v21) {
        if (v8 != -1) {
            v33 = u8(i32(texture::list() + v8 * 0x44 + 0x1C) + 0x12);
        } else {
            v33 = 0x32;
        }
        if (v10 != -1) {
            v42 = u8(i32(texture::list() + v10 * 0x44 + 0x1C) + 0x12);
        } else {
            v42 = 0x32;
        }
        if (v33 == v42) {
            v30 = 1;
            if (v8 != -1) {
                v30 = -1;
                if (v10 != -1) {
                    int32_t v53 = texture::list();
                    int32_t v60 = v53 + v8 * 0x44;
                    int32_t v61 = v10 * 0x44 + v53;
                    v30 = call(f_003A72D8, 0x352858, v60 + 4, v61 + 4);
                    if (v30 == 0) {
                        int32_t v67 = i32(v60 + 0x14);
                        int32_t v68 = i32(v61 + 0x14);
                        v30 = v67 - v68;
                        if (v67 == v68) v30 = (uint32_t)i32(v61 + 0x1C) < (uint32_t)i32(v60 + 0x1C) ? -1 : 1;
                    }
                }
            }
        } else {
            v30 = v33 - v42;
        }
    }
    return ret(v30);
}
DECOMP_PORT(00352738, 0)

// TextureListSort
static void decomp_003528A0(void) {
    const int32_t self = arg(0);
    return tail(f_003A6130, self, i32(self + 0x800), 4, 0x352738);
}
DECOMP_PORT(003528A0, kDiffNoResult)

// TextureListPrint
static void decomp_003528B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v15;
    int32_t v47;
    int32_t v19;
    int32_t v22;
    int32_t v56;
    i = 0;
    call(f_00331E48, 0x3528E4, 0x428DC0 /* "index_list(%s, %d)" */);
    v15 = i32(self + 0x800);
    if (v15 > 0) {
        v15 = i * 4;
        for (;;) {
            v19 = i32(self + v15);
            if (v19 != -1) {
                if ((uint32_t)v19 < (uint32_t)texture::kCount) {
                    if (0 < i32(v19 * 0x44 + texture::list())) {
                        v22 = texture::list() + v19 * 0x44 + 4;
                        goto L352968;
                    }
                }
                v22 = 0x428B18 /* "(INVALID)" */;
            } else {
                v22 = 0x428B08 /* "TEXTURE_NULL" */;
            }
L352968:
            if (v19 != -1) {
                v47 = u8(i32(texture::list() + v19 * 0x44 + 0x1C) + 0x11);
            } else {
                v47 = 5;
            }
            if (v19 != -1) {
                v56 = u8(i32(texture::list() + v19 * 0x44 + 0x1C) + 0x12);
            } else {
                v56 = 0x32;
            }
            ++i;
            call(f_00331E48, 0x3529CC, 0x428DD8 /* "  %3d : %-16s, P: %2d.%02d" */, v19, v22, v47, v56, 0x428DD8 /* "  %3d : %-16s, P: %2d.%02d" */);
            v15 = i * 4;
            if (i >= i32(self + 0x800)) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(003528B8, 0)

// TexturesSort
static void decomp_003529F8(void) {
    Frame frame(0x90);
    int32_t v3;
    int32_t v137;
    int32_t v15;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v32;
    int32_t v38;
    int32_t v40;
    int32_t v41;
    int32_t v46;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v61;
    int32_t v69;
    int32_t v70;
    int32_t v91;
    int32_t v92;
    int32_t v96;
    int32_t v100;
    int32_t v101;
    int32_t v107;
    int32_t v108;
    int32_t v112;
    int32_t v118;
    v3 = texture::order_is_old();
    if (v3 == 0) return ret(v3);
    texture::order_is_old() = 0;
    v15 = 0;
    v24 = 0;
    for (;;) {
        v26 = -1;
        v27 = v15 + 1;
        v28 = texture::list() - 0x44;
        v29 = v24;
        v30 = v24 + 0x4CDCB8;
        i32(v30) = 0;
        for (;;) {
            v32 = (uint32_t)v26 < (uint32_t)texture::kCount;
            if (v26 == -1) {
                v40 = 5;
            } else {
                if (v32 == 0) {
                    v38 = v26 + 1;
                    goto L352AD4;
                }
                v38 = v26 + 1;
                if (i32(v28) < 1) goto L352AD4;
                v40 = u8(i32(v28 + 0x1C) + 0x11);
            }
            v38 = v26 + 1;
            if (v40 == v15) {
                v41 = i32(v30);
                if (v41 < 0x200) {
                    i32(v41 * 4 + v29 + 0x4CD4B8) = v26;
                    i32(v30) = v41 + 1;
                }
            }
L352AD4:
            v46 = v28 + 0x44;
            if (v38 != -1) {
                if ((uint32_t)v38 < (uint32_t)texture::kCount) {
                    if (i32(v28 + 0x44) >= 1) {
                        v54 = u8(i32(v46 + 0x1C) + 0x11);
                        goto L352B10;
                    }
                }
                v55 = v26 + 2;
                goto L352B38;
            }
            v54 = 5;
L352B10:
            if (v54 != v15) {
                v55 = v26 + 2;
            } else {
                v56 = i32(v30);
                if (v56 < 0x200) {
                    i32(v56 * 4 + v29 + 0x4CD4B8) = v38;
                    i32(v30) = v56 + 1;
                }
                v55 = v26 + 2;
            }
L352B38:
            v61 = v28 + 0x88;
            if (v55 != -1) {
                if ((uint32_t)v55 < (uint32_t)texture::kCount) {
                    if (i32(v28 + 0x88) >= 1) {
                        v69 = u8(i32(v61 + 0x1C) + 0x11);
                        goto L352B78;
                    }
                }
                v26 += 3;
                goto L352B9C;
            }
            v69 = 5;
L352B78:
            v26 += 3;
            if (v69 == v15) {
                v70 = i32(v30);
                if (v70 < 0x200) {
                    i32(v70 * 4 + v29 + 0x4CD4B8) = v55;
                    i32(v30) = v70 + 1;
                }
            }
L352B9C:
            v28 += 0xCC;
            if (v26 >= texture::kCount) {
                call(f_003528A0, 0x352BB4, v15 * 0x804 + 0x4CD4B8);
                v15 = v27;
                v24 = v15 * 0x804;
                if (v15 < 0xA) break;
                i32(0x4D2CE0) = 0;
                v91 = -1;
                v92 = texture::list() - 0x44;
                for (;;) {
                    v96 = i32(0x4D2CE0);
                    if (v96 < 0x200) {
                        i32(v96 * 4 + 0x4D24E0) = v91;
                        i32(0x4D2CE0) = v96 + 1;
                    }
                    v100 = v91 + 1;
                    for (;;) {
                        v101 = (uint32_t)v100 < (uint32_t)texture::kCount;
                        if (v100 != -1) {
                            if (v101 != 0) if (i32(v92 + 0x44) >= 1) goto L352C54;
                            v107 = v91 + 2;
                            goto L352C70;
                        }
L352C54:
                        v108 = i32(0x4D2CE0);
                        if (v108 < 0x200) {
                            i32(v108 * 4 + 0x4D24E0) = v100;
                            i32(0x4D2CE0) = v108 + 1;
                        }
                        v107 = v91 + 2;
L352C70:
                        v112 = (uint32_t)v107 < (uint32_t)texture::kCount;
                        if (v107 != -1) {
                            if (v112 != 0) if (i32(v92 + 0x88) >= 1) goto L352C98;
                            v91 += 3;
                            goto L352CB4;
                        }
L352C98:
                        v118 = i32(0x4D2CE0);
                        if (v118 < 0x200) {
                            i32(v118 * 4 + 0x4D24E0) = v107;
                            i32(0x4D2CE0) = v118 + 1;
                        }
                        v91 += 3;
L352CB4:
                        v92 += 0xCC;
                        if (v91 >= texture::kCount) {
#ifndef DECOMP_PARITY_TEST
                            texture::rebuild_host_sorted_lists();
#endif
                            return tail(frame, f_003528A0, 0x4D24E0);
                        }
                        v137 = (uint32_t)v91 < (uint32_t)texture::kCount;
                        if (v91 == -1) break;
                        if (v137 == 0) {
                            v100 = v91 + 1;
                        } else {
                            v100 = v91 + 1;
                            if (i32(v92) >= 1) break;
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(003529F8, kDiffNoResult)

// ChipTextureFree
static void decomp_00352D20(void) {
    const int32_t self = arg(0);
    return tail(f_00360B40, self);
}
DECOMP_PORT(00352D20, kDiffNoResult)

// TextureSubsystemInit
// TextureCacheBegin
static void decomp_00352D28(void) {
    Frame frame(0x50);
    int32_t v11 = call(f_0012E870, 0x352D54, 0x284C, 0x4293D0 /* "texcache" */);
    call(f_00354470, 0x352D68, v11 + 0x20);
    call(f_00354470, 0x352D70, v11 + 0x2C);
    call(f_003543D0, 0x352D80, v11 + 0x20, 0x64000);
    i32(v11 + 0x38) = v11 + 0x20;
    int32_t v34 = call(f_0012E7D0, 0x352D94, 0x30, 0x428E98 /* "mip0-ic[]" */);
    i32(v11 + 8) = v34;
    i32(v11 + 4) = v34;
    i32(v11) = 0;
    i32(v34 + 0x14) = v34 + 0x18;
    i32(v34 + 0x2C) = 0;
    int32_t v41 = call(f_0012E7D0, 0x352DBC, 0xC8, 0x428EA8 /* "og[]" */);
    i32(v11 + 0x14) = v41;
    i32(v11 + 0x10) = v41;
    i32(v11 + 0xC) = 0;
    i32(v41 + 0x10) = v41 + 0x14;
    i32(v41 + 0x24) = v41 + 0x28;
    i32(v41 + 0x38) = v41 + 0x3C;
    int32_t v48 = i32(v11 + 0x14);
    i32(v48 + 0x4C) = v48 + 0x50;
    int32_t v50 = i32(v11 + 0x14);
    i32(v50 + 0x60) = v50 + 0x64;
    int32_t v52 = i32(v11 + 0x14);
    i32(v52 + 0x74) = v52 + 0x78;
    int32_t v54 = i32(v11 + 0x14);
    i32(v54 + 0x88) = v54 + 0x8C;
    int32_t v56 = i32(v11 + 0x14);
    i32(v56 + 0x9C) = v56 + 0xA0;
    int32_t v58 = i32(v11 + 0x14);
    i32(v58 + 0xB0) = v58 + 0xB4;
    i32(i32(v11 + 0x14) + 0xC4) = 0;
    call(f_003A5FD0, 0x352E44, v11 + 0x18, 0, 8);
    int32_t v68 = call(f_00354208, 0x352E4C, v11);
    texture_cache::cache() = v11;
    return ret(v68);
}
DECOMP_PORT(00352D28, kDiffNoResult)

// TextureCacheSlotReady
static void decomp_00352E70(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v16;
    int32_t v23;
    int32_t v24;
    int32_t entry;
    int32_t v37;
    int32_t v44;
    int32_t v48;
    int32_t v49;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v55;
    int32_t v57;
    int32_t v58;
    int32_t v64;
    int32_t v72;
    int32_t v93;
    int32_t v100;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v113;
    int32_t v115;
    int32_t v116;
    int32_t v122;
    v10 = texture_cache::cache();
    v16 = v10 + self * 0x14 + 0x3C;
    v23 = i32(v16 + 4);
    v24 = 1;
    if (v23 != 2) {
        if (v23 != v24) {
            i32(v16 + 4) = 0;
            return ret(v24);
        }
        v72 = i32(v10);
        if (v72 != 0) {
            v24 = i32(v72 + 4);
            for (;;) {
                if (v24 != self) {
                    v72 = i32(v72 + 0x14);
                    if (v72 == 0) break;
                    v24 = i32(v72 + 4);
                } else {
                    call(f_00354808, 0x352FE4, v10, v72);
                    if (i32(v72 + 0x10) == -1) call(f_00132298, 0x352FF8, i32(v72));
                    call(f_00131AA8, 0x353000, i32(v72));
                    i32(v72) = 0;
                    call(f_00360880, 0x35300C, i32(v72 + 0xC));
                    i32(v72 + 0xC) = 0;
                    v93 = call(f_00354368, 0x353018, v10);
                    v100 = call(f_00303690, 0x35302C, v93, i32(v72 + 8));
                    v104 = i32(v93 + 0xC);
                    v105 = v93 + 8;
                    if (v104 == 0) {
                        v106 = v10 + 4;
                    } else {
                        v106 = v10 + 4;
                        if (v104 != v100) {
                            v108 = i32(v93 + 0xC);
                            for (;;) {
                                v109 = i32(v108 + 8);
                                v110 = v108 + 8;
                                if (v109 == 0) break;
                                if (v109 == v100) {
                                    i32(v108 + 8) = i32(v100 + 8);
                                    break;
                                }
                                v108 = i32(v110);
                            }
                        } else {
                            v105 = v93 + 8;
                            i32(v93 + 0xC) = i32(v100 + 8);
                        }
                    }
                    v113 = v105;
                    i32(v100 + 8) = i32(v93 + 8);
                    i32(v93 + 8) = v100;
                    for (;;) {
                        v115 = v105;
                        for (;;) {
                            v116 = i32(v115);
                            if (v116 == 0) {
                                i32(v72 + 8) = 0;
                                v24 = call(f_003537F0, 0x3530F8, v106, v10, v72);
                                i32(v16 + 4) = 0;
                                return ret(v24);
                            }
                            v122 = v113;
                            if (call(f_00303650, 0x3530C0, v93, i32(v113), v116) != 0) {
                                v113 = call(f_003035E8, 0x3530D8, v93, v122, v115);
                                break;
                            }
                            v115 = i32(v115) + 8;
                        }
                    }
                }
            }
        }
    } else {
        entry = texture::list() + self * 0x44;
        call(f_00352D20, 0x352EE4, texture::large_on_chip(entry));
        texture::large_on_chip(entry) = 0;
        v37 = call(f_00354368, 0x352EF0, v10);
        v44 = call(f_00303690, 0x352F04, v37, texture::large_memory(entry));
        v48 = i32(v37 + 0xC);
        v49 = v37 + 8;
        if (v48 != 0) {
            if (v48 != v44) {
                v51 = i32(v37 + 0xC);
                for (;;) {
                    v52 = i32(v51 + 8);
                    v53 = v51 + 8;
                    if (v52 == 0) break;
                    if (v52 == v44) {
                        i32(v51 + 8) = i32(v44 + 8);
                        break;
                    }
                    v51 = i32(v53);
                }
            } else {
                v49 = v37 + 8;
                i32(v37 + 0xC) = i32(v44 + 8);
            }
        }
        v24 = i32(v37 + 8);
        v55 = v49;
        i32(v44 + 8) = v24;
        i32(v37 + 8) = v44;
        for (;;) {
            v57 = v49;
            for (;;) {
                v58 = i32(v57);
                if (v58 == 0) {
                    texture::large_memory(entry) = 0;
                    goto L353108;
                }
                v64 = v55;
                if (call(f_00303650, 0x352F88, v37, i32(v55), v58) != 0) {
                    v24 = call(f_003035E8, 0x352FA0, v37, v64, v57);
                    v55 = v24;
                    break;
                }
                v24 = i32(v57);
                v57 = v24 + 8;
            }
        }
    }
L353108:
    i32(v16 + 4) = 0;
    return ret(v24);
}
DECOMP_PORT(00352E70, kDiffNoResult)

// TextureCacheDraw
static void decomp_00353140(void) {
    Frame frame(0xB0);
    int32_t v129;
    int32_t v4;
    int32_t v9;
    int32_t v148;
    int32_t v23;
    int32_t v24;
    int32_t entry;
    int32_t v38;
    int32_t v45;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v58;
    int32_t v60;
    int32_t v61;
    int32_t v67;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v100;
    int32_t v107;
    int32_t v111;
    int32_t v112;
    int32_t v113;
    int32_t v115;
    int32_t v116;
    int32_t v117;
    int32_t v120;
    int32_t v122;
    int32_t v123;
    v4 = texture_cache::cache();
    v9 = 0;
    i32(frame.sp + 8) = v4 + 0x2C;
    i32(frame.sp + 4) = v4 + 0x20;
    for (;;) {
        v23 = v4 + v9 * 0x14 + 0x3C;
        i32(frame.sp) = v23;
        v24 = i32(v23 + 4);
        if (v24 != 2) {
            v50 = v9 + 1;
            if (v24 == 1) {
                v77 = i32(v4);
                v78 = i32(frame.sp);
                if (v77 == 0) goto L35340C;
                v79 = i32(v77 + 4);
                for (;;) {
                    if (v79 != v9) {
                        v77 = i32(v77 + 0x14);
                        if (v77 == 0) {
                            v78 = i32(frame.sp);
                            goto L35340C;
                        }
                        v79 = i32(v77 + 4);
                    } else {
                        call(f_00354808, 0x3532DC, v4, v77);
                        if (i32(v77 + 0x10) == -1) call(f_00132298, 0x3532F4, i32(v77));
                        call(f_00131AA8, 0x3532FC, i32(v77));
                        i32(v77) = 0;
                        call(f_00360880, 0x353308, i32(v77 + 0xC));
                        i32(v77 + 0xC) = 0;
                        v100 = call(f_00354368, 0x353314, v4);
                        v107 = call(f_00303690, 0x353328, v100, i32(v77 + 8));
                        v111 = i32(v100 + 0xC);
                        v112 = v100 + 8;
                        if (v111 == 0) {
                            v113 = v4 + 4;
                        } else {
                            v113 = v4 + 4;
                            if (v111 != v107) {
                                v115 = i32(v100 + 0xC);
                                for (;;) {
                                    v116 = i32(v115 + 8);
                                    v117 = v115 + 8;
                                    if (v116 == 0) break;
                                    if (v116 == v107) {
                                        i32(v115 + 8) = i32(v107 + 8);
                                        break;
                                    }
                                    v115 = i32(v117);
                                }
                            } else {
                                v112 = v100 + 8;
                                i32(v100 + 0xC) = i32(v107 + 8);
                            }
                        }
                        v120 = v112;
                        i32(v107 + 8) = i32(v100 + 8);
                        i32(v100 + 8) = v107;
                        for (;;) {
                            v122 = v112;
                            for (;;) {
                                v123 = i32(v122);
                                if (v123 == 0) {
                                    i32(v77 + 8) = 0;
                                    call(f_003537F0, 0x3533F0, v113, v4, v77);
                                    v78 = i32(frame.sp);
                                    goto L35340C;
                                }
                                v129 = v120;
                                if (call(f_00303650, 0x3533B8, v100, i32(v120), v123) != 0) {
                                    v120 = call(f_003035E8, 0x3533D0, v100, v129, v122);
                                    break;
                                }
                                v122 = i32(v122) + 8;
                            }
                        }
                    }
                }
            }
        } else {
            entry = texture::list() + v9 * 0x44;
            call(f_00352D20, 0x3531CC, texture::large_on_chip(entry));
            texture::large_on_chip(entry) = 0;
            v38 = call(f_00354368, 0x3531D8, v4);
            v45 = call(f_00303690, 0x3531EC, v38, texture::large_memory(entry));
            v49 = i32(v38 + 0xC);
            v50 = v9 + 1;
            if (v49 == 0) {
                v51 = v38 + 8;
            } else {
                v51 = v38 + 8;
                if (v49 != v45) {
                    v53 = i32(v38 + 0xC);
                    for (;;) {
                        v54 = i32(v53 + 8);
                        v55 = v53 + 8;
                        if (v54 == 0) break;
                        if (v54 == v45) {
                            i32(v53 + 8) = i32(v45 + 8);
                            break;
                        }
                        v53 = i32(v55);
                    }
                } else {
                    v50 = v9 + 1;
                    i32(v38 + 0xC) = i32(v45 + 8);
                }
            }
            v58 = v51;
            i32(v45 + 8) = i32(v38 + 8);
            i32(v38 + 8) = v45;
            for (;;) {
                v60 = v51;
                for (;;) {
                    v61 = i32(v60);
                    if (v61 == 0) {
                        texture::large_memory(entry) = 0;
                        goto L353408;
                    }
                    v67 = v58;
                    if (call(f_00303650, 0x353280, v38, i32(v58), v61) != 0) {
                        v58 = call(f_003035E8, 0x353298, v38, v67, v60);
                        break;
                    }
                    v60 = i32(v60) + 8;
                }
            }
        }
L353408:
        v78 = i32(frame.sp);
L35340C:
        v9 = v50;
        i32(v78 + 4) = 0;
        if (v9 >= 0x200) {
            v148 = call(f_00354378, 0x353428, i32(frame.sp + 8));
            i32(v4 + 0x38) = i32(frame.sp + 4);
            return ret(v148);
        }
    }
}
DECOMP_PORT(00353140, kDiffNoResult)

// TextureCacheRemove
static void decomp_00353460(void) {
    const int32_t self = arg(0);
    return tail(f_00353E00, texture_cache::cache(), self);
}
DECOMP_PORT(00353460, kDiffNoResult)

// TexturesPictureBegin
static void decomp_003534D8(void) {
    int32_t v4 = texture::list();
    int32_t v5 = texture::kCount - 1;
    for (;;) {
        f32(v4 + 0x30) = 1e+12f;
        i32(v4 + 0x40) = 0;
        i32(v4 + 0x84) = 0;
        f32(v4 + 0x74) = 1e+12f;
        int32_t v9 = v4 + 0x110;
        i32(v4 + 0xC8) = 0;
        int32_t v10 = v4 + 0x154;
        f32(v4 + 0xB8) = 1e+12f;
        int32_t v11 = v4 + 0x198;
        i32(v4 + 0x10C) = 0;
        int32_t v12 = v4 + 0x1DC;
        f32(v4 + 0xFC) = 1e+12f;
        v4 += 0x220;
        i32(v9 + 0x40) = 0;
        v5 -= 8;
        f32(v9 + 0x30) = 1e+12f;
        i32(v10 + 0x40) = 0;
        f32(v10 + 0x30) = 1e+12f;
        i32(v11 + 0x40) = 0;
        f32(v11 + 0x30) = 1e+12f;
        i32(v12 + 0x40) = 0;
        f32(v12 + 0x30) = 1e+12f;
        if (v5 < 0) return tail(f_003541B8, texture_cache::cache(), kKeep, kKeep, v4);
    }
}
DECOMP_PORT(003534D8, kDiffNoResult)

// TexturesPictureEnd
static void decomp_00353568(void) {
    Frame frame(0x460);
    int32_t v9;
    int32_t v11;
    int32_t v15;
    int32_t v16;
    int32_t v19;
    int32_t v21;
    int32_t v22;
    int32_t v25;
    int32_t v26;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v53;
    int32_t v55;
    int32_t v58;
    int32_t v59;
    int32_t v80;
    int32_t v81;
    int32_t v83;
    int32_t v100;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v115;
    int32_t v116;
    v9 = 0;
    v11 = 0;
    for (;;) {
        v15 = texture::list() + v9;
        v16 = i32(v15 + 0x34);
        if (i32(v15) > 0) {
            v19 = texture::list();
            if (v16 == 0) goto L353628;
            v21 = v11;
            if (i32(v15 + 0x40) > 0) {
                v22 = i32(v15 + 0x1C);
                v25 = i32(v22 + 4);
                v26 = i32(v22);
                call(f_00354108, 0x353608, texture_cache::cache(), v21, 1, Num(to_float((v26 >= v25 ? v26 : v25) * 2) * f32(v15 + 0x30) - 1.0f));
                v19 = texture::list();
                goto L353628;
            }
            call(f_00354108, 0x353624, texture_cache::cache(), v21, 0, Num(4.0f));
        }
        v19 = texture::list();
L353628:
        v45 = v9 + 0x44;
        v46 = v11 + 1;
        v47 = v19 + v45;
        v48 = i32(v47 + 0x34);
        if (i32(v47) > 0) {
            if (v48 == 0) {
                v11 += 2;
                goto L3536B8;
            }
            v53 = v45 + v19;
            if (i32(v47 + 0x40) > 0) {
                v55 = i32(v53 + 0x1C);
                v58 = i32(v55 + 4);
                v59 = i32(v55);
                call(f_00354108, 0x353694, texture_cache::cache(), v46, 1, Num(to_float((v59 >= v58 ? v59 : v58) * 2) * f32(v47 + 0x30) - 1.0f));
                v11 += 2;
                goto L3536B8;
            }
            call(f_00354108, 0x3536B4, texture_cache::cache(), v46, 0, Num(4.0f));
        }
        v11 += 2;
L3536B8:
        v9 += 0x88;
        if (v11 >= 0x200) {
            v80 = texture_cache::cache();
            if (i32(0x3DD6C4) == 0) {
                v81 = texture_cache::cache();
                v83 = i32(v81 + 0x283C);
                for (;;) {
                    v80 = texture_cache::cache();
                    if (v83 == 0) break;
                    if (i32(v83 + 4) == 2) {
                        if (call(f_003546A8, 0x353708, v81, i32(v83), i32(v83 + 0xC) + 2, 0) != 0) i32(v83 + 4) = 0;
                        v80 = texture_cache::cache();
                        break;
                    }
                    v83 = i32(v83 + 0x10);
                }
            }
            call(f_00353D30, 0x35371C, v80);
            call(f_00353A78, 0x353724, v80);
            v100 = i32(v80 + 0x2848);
            v101 = i32(v80 + 0xC);
            v102 = v100;
            if (v101 != 0) {
                v103 = i32(v101 + 8);
                for (;;) {
                    if (v102 < v103) {
                        v101 = i32(v101 + 0x10);
                    } else {
                        call(f_00352D20, 0x35374C, i32(v101 + 4));
                        i32(v101 + 4) = 0;
                        call(f_00353888, 0x353760, v80 + 0x10, v80 + 0xC, v101);
                        v115 = i32(v101 + 0xC);
                        if (v115 == 0) {
                            v101 = i32(v80 + 0xC);
                        } else {
                            v116 = i32(v115 + 0x10);
                            i32(v115 + 0x10) = v116 - 1;
                            if (v116 == 1) call(f_00354568, 0x353784, kKeep, v115);
                            i32(v101 + 0xC) = 0;
                            v101 = i32(v80 + 0xC);
                        }
                    }
                    if (v101 == 0) {
                        v100 = i32(v80 + 0x2848);
                        break;
                    }
                    v103 = i32(v101 + 8);
                }
            }
            i32(v80 + 0x2848) = v100 + 1;
            texture::bound() = -2;
            return ret(0x4D0000);
        }
    }
}
DECOMP_PORT(00353568, kDiffNoResult)

// TexturesStaticInit2
static void decomp_003537D0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x3537E4, 0x4CD4A0));
}
DECOMP_PORT(003537D0, 0)

// TextureRegisterHiResMip0
static void decomp_003537F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3;
    int32_t v11;
    int32_t v13;
    int32_t v15;
    v3 = i32(b);
    v11 = 0;
    if (v3 != 0) {
        if (v3 != c) {
            v13 = i32(v3 + 0x14);
            for (;;) {
                if (v13 == 0) goto L353854;
                if (v13 == c) {
                    v11 = 1;
                    i32(v3 + 0x14) = i32(c + 0x14);
                    break;
                }
                v3 = v13;
                v13 = i32(v3 + 0x14);
            }
        } else {
            v11 = 1;
            i32(b) = i32(c + 0x14);
        }
        i32(c + 0x14) = 0;
L353854:
        if (v11 != 0) {
            v15 = i32(self);
            goto L35386C;
        }
    }
    call(f_00331DF0, 0x353868, 0x429478 /* "tex:unlink_node: can't find node!" */, b, c);
    v15 = i32(self);
L35386C:
    i32(c + 0x14) = v15;
    i32(self) = c;
    return ret(v15);
}
DECOMP_PORT(003537F0, kDiffNoResult)

// HeapNodeUnlink
static void decomp_00353888(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3;
    int32_t v11;
    int32_t v13;
    int32_t v15;
    v3 = i32(b);
    v11 = 0;
    if (v3 != 0) {
        if (v3 != c) {
            v13 = i32(v3 + 0x10);
            for (;;) {
                if (v13 == 0) goto L3538EC;
                if (v13 == c) {
                    v11 = 1;
                    i32(v3 + 0x10) = i32(c + 0x10);
                    break;
                }
                v3 = v13;
                v13 = i32(v3 + 0x10);
            }
        } else {
            v11 = 1;
            i32(b) = i32(c + 0x10);
        }
        i32(c + 0x10) = 0;
L3538EC:
        if (v11 != 0) {
            v15 = i32(self);
            goto L353904;
        }
    }
    call(f_00331DF0, 0x353900, 0x429478 /* "tex:unlink_node: can't find node!" */, b, c);
    v15 = i32(self);
L353904:
    i32(c + 0x10) = v15;
    i32(self) = c;
    return ret(v15);
}
DECOMP_PORT(00353888, kDiffNoResult)

// TextureCacheIsIdle
static void decomp_00353920(void) {
    int32_t v1 = texture_cache::cache();
    int32_t v2 = 0;
    if (v1 == 0 || i32(v1 + 4) != 0) v2 = 1;
    return ret(v2);
}
DECOMP_PORT(00353920, 0)

// TextureLoadFlagGet
static void decomp_00353948(void) {
    return ret(i32(0x3DD6C4));
}
DECOMP_PORT(00353948, 0)

// TextureLoadFlagSet
static void decomp_00353958(void) {
    const int32_t self = arg(0);
    i32(0x3DD6C4) = self;
    return ret(0x3E0000);
}
DECOMP_PORT(00353958, kDiffNoResult)

// TextureIsComplete
static void decomp_00353968(void) {
    const int32_t self = arg(0);
    if (self == -1) return ret(1);
    int32_t entry = texture::list() + self * 0x44;
    int32_t v11 = 0;
    if (texture::large_file(entry) == 0 || texture::large_on_chip(entry) != 0) v11 = 1;
    return ret(v11);
}
DECOMP_PORT(00353968, 0)

// TextureNeedNow
static void decomp_003539B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v2 = -1;
    if (self != -1) {
        call(f_00353470, 0x3539EC, self, Num(1.0f), Num(1e-05f));
        v2 = 0xF4240;
        i32(self * 0x44 + texture::list() + 0x40) = 0xF4240;
    }
    return ret(v2);
}
DECOMP_PORT(003539B8, kDiffNoResult)

// SetDetailPerPixel
static void decomp_00353A20(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    texture_cache::detail_per_pixel() = (x0 + x0) / to_float(self);
    return ret(0x3E0000);
}
DECOMP_PORT(00353A20, 0)

// TextureCacheEnd
static void decomp_00353A40(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    int32_t v5 = texture_cache::cache();
    if (v5 == 0) {
        texture_cache::cache() = 0;
    } else {
        v7 = call(f_003542E8, 0x353A64, v5, 3);
        texture_cache::cache() = 0;
    }
    return ret(v7);
}
DECOMP_PORT(00353A40, kDiffNoResult)

// HeapNew
static void decomp_00353A78(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v26;
    int32_t v41;
    int32_t v62;
    int32_t v96;
    int32_t v14 = i32(self + 0x2844);
    if (v14 != 0) {
        int32_t v16 = i32(self + 4);
        if (v16 != 0) {
            int32_t v18 = self + 0x283C;
            int32_t v19 = v14;
            for (;;) {
                v20 = i32(v18);
                if (v20 == 0) {
                    v26 = i32(self + 0x283C);
                    break;
                }
                if (f32(v20 + 8) < f32(v19 + 8)) {
                    i32(self + 0x2840) = v20;
                    i32(v18) = 0;
                    v14 = i32(self + 0x2844);
                    v26 = i32(self + 0x283C);
                    break;
                }
                v18 = v20 + 0x10;
            }
            i32(frame.sp + 4) = 0;
            int32_t v27 = v26;
            i32(frame.sp) = i32(v14);
            if (v16 != 0) {
                int32_t v29 = call(f_003609C0, 0x353B24);
                int32_t v32 = i32(frame.sp);
                if (v29 == 0) {
                    if (v26 != 0) {
                        int32_t v116 = i32(v26);
                        if (i32(v116 * 0x44 + texture::list() + 0x3C) != 0 && call(f_003546A8, 0x353CE4, self, v116, i32(v26 + 0xC) + 2, 0) != 0) i32(v26 + 4) = 0;
                    }
                } else {
                    int32_t v38 = texture::list();
                    i32(v16 + 0x10) = 0;
                    for (;;) {
                        v41 = 0;
                        int32_t v42 = call(f_00354368, 0x353B54, self);
                        int32_t v45 = 0;
                        int32_t v49 = call(f_003036B0, 0x353B68, v42, i32(v38 + v32 * 0x44 + 0x34));
                        int32_t v55 = 0x7FFFFFFF;
                        int32_t v56 = v42 + 8;
                        if (i32(v42 + 8) != 0) {
                            for (;;) {
                                int32_t v57 = i32(v56);
                                int32_t v58 = i32(v57 + 4);
                                if (v58 < v49) {
                                    v62 = i32(v57 + 8);
                                } else {
                                    v62 = i32(v57 + 8);
                                    if (v58 < v55) {
                                        v45 = v56;
                                        v55 = v58;
                                    }
                                }
                                v56 = v57 + 8;
                                if (v62 == 0) {
                                    if (v45 == 0) break;
                                    int32_t v64 = i32(v45);
                                    int32_t v66 = i32(v64 + 8);
                                    int32_t v68 = call(f_00303570, 0x353BCC, v42, v64, v49);
                                    if (v68 == 0) {
                                        i32(v45) = v66;
                                    } else {
                                        i32(v68 + 8) = v66;
                                        i32(v45) = v68;
                                    }
                                    i32(v64 + 8) = i32(v42 + 0xC);
                                    i32(v42 + 0xC) = v64;
                                    v41 = call(f_003036A0, 0x353BF4, v42, v64);
                                    break;
                                }
                            }
                        }
                        if (v41 != 0) {
                            i32(v16 + 8) = v41;
                        } else {
                            if (i32(v42) != 0) call(f_00331DF0, 0x353C18, 0x428818 /* "SimpleHeap: out of memory for %d byte allocation." */, v49);
                            i32(v16 + 8) = v41;
                            if (v41 == 0) {
                                if (v27 == 0) {
                                    v96 = i32(v16 + 8);
                                } else {
                                    if (call(f_003546A8, 0x353C3C, self, i32(v27), i32(v27 + 0xC) + 2, v16) != 0) {
                                        i32(v27 + 4) = 0;
                                        v27 = i32(v27 + 0x10);
                                        i32(v16 + 0x10) = i32(v16 + 0x10) + 1;
                                        continue;
                                    }
                                    v96 = i32(v16 + 8);
                                }
                                if (v96 == 0) {
                                    call(f_00354808, 0x353CA4, self, v16);
                                    i32(v16 + 0x10) = 0;
                                    break;
                                }
                            }
                        }
                        call(f_003545B8, 0x353C78, self, v16, i32(frame.sp));
                        if (i32(v16 + 0x10) == 0) call(f_00354568, 0x353C90, kKeep, v16);
                        i32(frame.sp + 4) = 1;
                        break;
                    }
                }
            }
            v14 = 1;
            if (i32(frame.sp + 4) != 0) i32(i32(self + 0x2844) + 4) = v14;
        }
    }
    return ret(v14);
}
DECOMP_PORT(00353A78, kDiffNoResult)

// TextureCacheRequest
static void decomp_00353D30(void) {
    Frame frame(0xA0);
    int32_t v20 = result();
    const int32_t self = arg(0);
    int32_t v25;
    for (;;) {
        int32_t v18 = i32(self);
        int32_t v19 = -2;
        for (;;) {
            if (v18 == 0) break;
            v20 = i32(v18 + 0x10);
            if (v20 != -1) {
                v18 = i32(v18 + 0x14);
            } else {
                v20 = call(f_00131928, 0x353DA4, i32(v18), frame.sp);
                v25 = v18;
                if (v20 != 0) {
                    v20 = call(f_00354498, 0x353DB8, self, v25, v20);
                    v19 = v20;
                    break;
                }
                v18 = i32(v18 + 0x14);
            }
        }
        int32_t v32 = v19 * 0x14;
        if (v19 == -2) return ret(v20);
        v20 = v32 + self + 0x40;
        i32(v20) = 2;
    }
}
DECOMP_PORT(00353D30, kDiffNoResult)

// TextureCacheFindSlot
static void decomp_00353E00(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v7;
    int32_t v22;
    int32_t v23;
    int32_t entry;
    int32_t v37;
    int32_t v44;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v57;
    int32_t v59;
    int32_t v60;
    int32_t v66;
    int32_t v76;
    int32_t v77;
    int32_t v78;
    int32_t v99;
    int32_t v106;
    int32_t v110;
    int32_t v111;
    int32_t v112;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v119;
    int32_t v121;
    int32_t v122;
    v7 = 0;
    i32(frame.sp) = b;
    for (;;) {
        v22 = self + v7 * 0x14 + 0x3C;
        i32(frame.sp + 4) = v22;
        v23 = i32(v22 + 4);
        if (v23 != 2) {
            v49 = v7 + 1;
            if (v23 == 1) {
                v76 = i32(self);
                v77 = i32(frame.sp + 4);
                if (v76 == 0) goto L3540BC;
                v78 = i32(v76 + 4);
                for (;;) {
                    if (v78 != v7) {
                        v76 = i32(v76 + 0x14);
                        if (v76 == 0) {
                            v77 = i32(frame.sp + 4);
                            goto L3540BC;
                        }
                        v78 = i32(v76 + 4);
                    } else {
                        call(f_00354808, 0x353F8C, self, v76);
                        if (i32(v76 + 0x10) == -1) call(f_00132298, 0x353FA4, i32(v76));
                        call(f_00131AA8, 0x353FAC, i32(v76));
                        i32(v76) = 0;
                        call(f_00360880, 0x353FB8, i32(v76 + 0xC));
                        i32(v76 + 0xC) = 0;
                        v99 = call(f_00354368, 0x353FC4, self);
                        v106 = call(f_00303690, 0x353FD8, v99, i32(v76 + 8));
                        v110 = i32(v99 + 0xC);
                        v111 = v99 + 8;
                        if (v110 == 0) {
                            v112 = self + 4;
                        } else {
                            v112 = self + 4;
                            if (v110 != v106) {
                                v114 = i32(v99 + 0xC);
                                for (;;) {
                                    v115 = i32(v114 + 8);
                                    v116 = v114 + 8;
                                    if (v115 == 0) break;
                                    if (v115 == v106) {
                                        i32(v114 + 8) = i32(v106 + 8);
                                        break;
                                    }
                                    v114 = i32(v116);
                                }
                            } else {
                                v111 = v99 + 8;
                                i32(v99 + 0xC) = i32(v106 + 8);
                            }
                        }
                        v119 = v111;
                        i32(v106 + 8) = i32(v99 + 8);
                        i32(v99 + 8) = v106;
                        for (;;) {
                            v121 = v111;
                            for (;;) {
                                v122 = i32(v121);
                                if (v122 == 0) {
                                    i32(v76 + 8) = 0;
                                    call(f_003537F0, 0x3540A0, v112, self, v76);
                                    v77 = i32(frame.sp + 4);
                                    goto L3540BC;
                                }
                                v128 = v119;
                                if (call(f_00303650, 0x354068, v99, i32(v119), v122) != 0) {
                                    v119 = call(f_003035E8, 0x354080, v99, v128, v121);
                                    break;
                                }
                                v121 = i32(v121) + 8;
                            }
                        }
                    }
                }
            }
        } else {
            entry = texture::list() + v7 * 0x44;
            call(f_00352D20, 0x353E7C, texture::large_on_chip(entry));
            texture::large_on_chip(entry) = 0;
            v37 = call(f_00354368, 0x353E88, self);
            v44 = call(f_00303690, 0x353E9C, v37, texture::large_memory(entry));
            v48 = i32(v37 + 0xC);
            v49 = v7 + 1;
            if (v48 == 0) {
                v50 = v37 + 8;
            } else {
                v50 = v37 + 8;
                if (v48 != v44) {
                    v52 = i32(v37 + 0xC);
                    for (;;) {
                        v53 = i32(v52 + 8);
                        v54 = v52 + 8;
                        if (v53 == 0) break;
                        if (v53 == v44) {
                            i32(v52 + 8) = i32(v44 + 8);
                            break;
                        }
                        v52 = i32(v54);
                    }
                } else {
                    v49 = v7 + 1;
                    i32(v37 + 0xC) = i32(v44 + 8);
                }
            }
            v57 = v50;
            i32(v44 + 8) = i32(v37 + 8);
            i32(v37 + 8) = v44;
            for (;;) {
                v59 = v50;
                for (;;) {
                    v60 = i32(v59);
                    if (v60 == 0) {
                        texture::large_memory(entry) = 0;
                        goto L3540B8;
                    }
                    v66 = v57;
                    if (call(f_00303650, 0x353F30, v37, i32(v57), v60) != 0) {
                        v57 = call(f_003035E8, 0x353F48, v37, v66, v59);
                        break;
                    }
                    v59 = i32(v59) + 8;
                }
            }
        }
L3540B8:
        v77 = i32(frame.sp + 4);
L3540BC:
        v7 = v49;
        i32(v77 + 4) = 0;
        if (v7 >= 0x200) return tail(frame, f_00354838, self, i32(frame.sp));
    }
}
DECOMP_PORT(00353E00, kDiffNoResult)

// TextureCacheTouch
static void decomp_00354108(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
#ifndef DECOMP_PARITY_TEST
    if ((uint32_t)b >= 0x200u) return ret(2);  // legacy texcache has 512 slots; native textures stay resident
#endif
    int32_t v16;
    int32_t v13 = self + b * 0x14 + 0x3C;
    f32(v13 + 8) = x0;
    if (c == 0) {
        v16 = i32(v13 + 4);
    } else {
        v16 = i32(v13 + 4);
        if (v16 == 2) i32(v13 + 0xC) = i32(self + 0x2848);
    }
    if (v16 == 0 && x0 < 0.75f) {
        call(f_00355690, 0x354180, self, v13);
        v16 = i32(v13 + 4);
    }
    if (v16 != 2) return ret(2);
    return tail(frame, f_00355648, self, v13);
}
DECOMP_PORT(00354108, kDiffNoResult)

// TextureCacheListInit
static void decomp_003541B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v2 = 0x4D0000;
    int32_t v3 = i32(0x4CD498);
    i32(self + 0x2844) = 0;
    i32(self + 0x283C) = 0;
    i32(self + 0x2840) = 0;
    i32(0x4CD498) = v3 + 1;
    if ((v3 & 0xFF) == 0) {
        v2 = call(f_00337718, 0x3541F4, kKeep, kKeep, kKeep, d);
        i32(self + 0x1C) = v2;
    }
    return ret(v2);
}
DECOMP_PORT(003541B8, kDiffNoResult)

// TextureCacheInit
static void decomp_00354208(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v31;
    i32(self + 0x2844) = 0;
    call(f_003A5FD0, 0x354234, self + 0x3C, 0, 0x2800);
    int32_t v14 = self + 0x3C;
    int32_t v15 = 0;
    for (;;) {
        i32(v14) = v15;
        int32_t v17 = v15 + 2;
        int32_t v18 = v15 + 3;
        int32_t v19 = v15 + 4;
        int32_t v20 = v15 + 5;
        int32_t v21 = v15 + 6;
        int32_t v22 = v15 + 7;
        int32_t v23 = v15 + 8;
        int32_t v24 = v15 + 9;
        int32_t v25 = v15 + 0xA;
        int32_t v26 = v15 + 0xB;
        int32_t v27 = v15 + 0xC;
        int32_t v28 = v15 + 0xD;
        int32_t v29 = v15 + 0xE;
        int32_t v30 = v15 + 0xF;
        i32(v14 + 0x14) = v15 + 1;
        v15 += 0x10;
        i32(v14 + 0x28) = v17;
        v31 = (uint32_t)v15 < (uint32_t)0x200;
        i32(v14 + 0x3C) = v18;
        i32(v14 + 0x50) = v19;
        i32(v14 + 0x64) = v20;
        i32(v14 + 0x78) = v21;
        i32(v14 + 0x8C) = v22;
        i32(v14 + 0xA0) = v23;
        i32(v14 + 0xB4) = v24;
        i32(v14 + 0xC8) = v25;
        i32(v14 + 0xDC) = v26;
        i32(v14 + 0xF0) = v27;
        i32(v14 + 0x104) = v28;
        i32(v14 + 0x118) = v29;
        i32(v14 + 0x12C) = v30;
        v14 += 0x140;
        if (v31 == 0) {
            i32(self + 0x2848) = 0;
            return ret(v31);
        }
    }
}
DECOMP_PORT(00354208, kDiffNoResult)

// TextureCacheDestroy
static void decomp_003542E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00354908, 0x354308, self, 2);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(003542E8, kDiffNoResult)

// TextureLargerSide
static void decomp_00354338(void) {
    const int32_t self = arg(0);
    int32_t v8 = i32(self * 0x44 + texture::list() + 0x1C);
    int32_t v9 = i32(v8 + 4);
    int32_t v10 = i32(v8);
    return ret(v10 < v9 ? v9 : v10);
}
DECOMP_PORT(00354338, 0)

// TextureCacheFirstTexture
static void decomp_00354368(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x38) + 4));
}
DECOMP_PORT(00354368, 0)

// TextureCacheFree
static void decomp_00354378(void) {
    Frame frame(0x20);
    int32_t v8 = result();
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v6 = i32(self + 4);
    if (v6 == 0) {
        v11 = i32(self);
    } else {
        v8 = call(f_003555E0, 0x35439C, v6, 3);
        v11 = i32(self);
    }
    if (v11 == 0) {
        i32(self + 8) = 0;
    } else {
        v8 = call(f_0012DC38, 0x3543B0, v11);
        i32(self + 8) = 0;
    }
    i32(self) = 0;
    i32(self + 4) = 0;
    return ret(v8);
}
DECOMP_PORT(00354378, kDiffNoResult)

// TextureMip0PoolInit
static void decomp_003543D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 8) = b;
    call(f_0012EAB8, 0x3543FC, 0x80);
    i32(self) = call(f_0012E7D0, 0x35440C, b, 0x4292A0 /* "mip0-memory" */);
    int32_t v24 = call(f_0012E870, 0x354420, 0x10, 0x4292B0 /* "mip0-allocator" */);
    int32_t v28 = i32(self);
    i32(v24 + 0xC) = 0;
    call(f_003555C0, 0x354438, v24, 0x80);
    int32_t v37 = call(f_00303788, 0x354448, v24, v28, b);
    i32(self + 4) = v24;
    i32(v24 + 8) = v37;
    i32(v24) = 0;
    return ret(v37);
}
DECOMP_PORT(003543D0, kDiffNoResult)

// TextureCacheInitHeap
static void decomp_00354470(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003556C8, 0x354484, self);
    return ret(self);
}
DECOMP_PORT(00354470, kDiffNoResult)

// TextureLargeArrived
static void decomp_00354498(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23 = i32(b + 0xC);
    int32_t entry = texture::list() + i32(b + 4) * 0x44;
    texture::large_memory(entry) = i32(b + 8);
    call(f_003521E8, 0x3544F4, c, 0x428DF8 /* "mip0" */);
    texture::large_on_chip(entry) = call(f_00350D78, 0x35450C, c, 0, i32(0x3DD6B4), v23);
    i32(b + 0xC) = 0;
    call(f_00131AA8, 0x35451C, i32(b));
    i32(b) = 0;
    i32(b + 8) = 0;
    call(f_003537F0, 0x354534, self + 4, self, b);
    i32(self + 0x18) = i32(self + 0x18) + texture::large_file(entry);
    return ret(i32(b + 4));
}
DECOMP_PORT(00354498, 0)

// TextureLargeRead
static void decomp_00354568(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t v10 = texture::list();
    i32(b + 0x10) = -1;
    return ret(call(f_001322E0, 0x3545A8, i32(b), i32(b + 8), i32(i32(b + 4) * 0x44 + v10 + 0x34), 0));
}
DECOMP_PORT(00354568, kDiffNoResult)

// TextureLoadHiResTm0
// TextureLargeAsk
static void decomp_003545B8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A778C, 0x3545F8, frame.sp, texture::list() + c * 0x44 + 4);
    int32_t v26 = call(f_003A7E30, 0x354604, frame.sp, 0x2E);
    int32_t v35 = i8(0x4289DC);
    i32(v26) = i32(0x4289D8 /* ".tm0" */);
    i8(v26 + 4) = v35;
    int32_t v37 = call(f_001323E8, 0x354638, frame.sp, 0x54455820, frame.sp + 0x10);
    i32(b + 4) = c;
    i32(b) = v37;
    i32(b + 0xC) = call(f_00360900, 0x354644);
    if (i32(b) == 0) call(f_00331DF0, 0x354660, 0x4291B0 /* "tex: Can't load %s...how did tm0_bytes get set to nonzero?" */, frame.sp);
    int32_t v50 = i32(frame.sp + 0x10);
    if (v50 != 0xA) call(f_00331DF0, 0x354680, 0x4291F0 /* "tex: bad tex version on %s (%d != %d)" */, frame.sp, v50, 0xA);
    return ret(call(f_003537F0, 0x354690, self, self + 4, b));
}
DECOMP_PORT(003545B8, kDiffNoResult)

// TextureUserAdd
static void decomp_003546A8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v60;
    int32_t v11 = i32(self + 0x10);
    int32_t v12 = 0;
    if (v11 != 0) {
        int32_t v19 = texture::list();
        i32(v11 + 0xC) = d;
        i32(v11 + 8) = c;
        int32_t v25 = v19 + b * 0x44;
        int32_t v26 = i32(v25 + 0x38);
        i32(v11) = v25 + 4;
        i32(v11 + 4) = v26;
        call(f_00353888, 0x354714, self + 0xC, self + 0x10, v11);
        i32(v25 + 0x38) = 0;
        int32_t v32 = call(f_00354368, 0x354720, self);
        int32_t v39 = call(f_00303690, 0x354734, v32, i32(v25 + 0x3C));
        int32_t v43 = i32(v32 + 0xC);
        int32_t v44 = v32 + 8;
        if (v43 != 0) {
            if (v43 != v39) {
                int32_t v46 = i32(v32 + 0xC);
                for (;;) {
                    int32_t v47 = i32(v46 + 8);
                    int32_t v48 = v46 + 8;
                    if (v47 == 0) break;
                    if (v47 == v39) {
                        i32(v46 + 8) = i32(v39 + 8);
                        break;
                    }
                    v46 = i32(v48);
                }
            } else {
                v44 = v32 + 8;
                i32(v32 + 0xC) = i32(v39 + 8);
            }
        }
        int32_t v51 = v44;
        i32(v39 + 8) = i32(v32 + 8);
        i32(v32 + 8) = v39;
        for (;;) {
            int32_t v53 = v44;
            for (;;) {
                int32_t v54 = i32(v53);
                if (v54 == 0) {
                    i32(v25 + 0x3C) = 0;
                    v12 = 1;
                    return ret(v12);
                }
                v60 = v51;
                if (call(f_00303650, 0x3547B8, v32, i32(v51), v54) != 0) {
                    v51 = call(f_003035E8, 0x3547D0, v32, v60, v53);
                    break;
                }
                v53 = i32(v53) + 8;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(003546A8, 0)

// TextureUserRemove
static void decomp_00354808(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0xC);
    if (v1 != 0) {
        v2 = i32(v1 + 0xC);
        for (;;) {
            if (v2 == b) i32(v1 + 0xC) = 0;
            v1 = i32(v1 + 0x10);
            if (v1 == 0) break;
            v2 = i32(v1 + 0xC);
        }
    }
    return ret(v2);
}
DECOMP_PORT(00354808, kDiffNoResult)

// TextureMip0PoolResize
// TextureCacheResize
static void decomp_00354838(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = i32(self + 0x28) * 3;
    int32_t v16 = (v13 + (int32_t)((uint32_t)v13 >> 0x1F)) >> 1;
    if ((0x400 < v16 ? v16 : 0x400) >= b) {
        call(f_003543D0, 0x3548D0, self + 0x2C, 0x400);
        return tail(frame, f_00331E48, 0x428F88 /* "texcache: won't inflate cache to %dK" */, (-1 < b ? b : b + 0x3FF) >> 0xA);
    }
    call(f_003543D0, 0x354890, self + 0x2C, b);
    i32(self + 0x38) = self + 0x2C;
    return tail(frame, f_00331E48, 0x428F60 /* "texcache: inflating cache to %dK" */, (-1 < b ? b : b + 0x3FF) >> 0xA);
}
DECOMP_PORT(00354838, kDiffNoResult)

// TextureCacheDestroyWhole
static void decomp_00354908(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 8);
    if (v7 != 0) call(f_0012DC38, 0x354930, v7);
    int32_t v13 = i32(self + 0x14);
    if (v13 == 0) {
        i32(self + 0x38) = 0;
    } else {
        call(f_0012DC38, 0x354944, v13);
        i32(self + 0x38) = 0;
    }
    call(f_00354378, 0x354950, self + 0x20);
    int32_t v21 = b & 1;
    if (v21 == 0) return ret(v21);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00354908, kDiffNoResult)

// TextureListFree
static void decomp_00354980(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self);
    if (v6 == 0) {
        i32(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x3549A4, v6);
        i32(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(00354980, kDiffNoResult)

// TextureFromMemory
static void decomp_003549B8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    texture::bound() = -2;
    call(f_003A5FD0, 0x3549EC, frame.sp, 0, 0x24);
    int32_t v19 = u8(self + 0x19);
    int32_t v23 = i32(self + 0xC);
    int32_t v25 = i32(self + 0x1C);
    int32_t v27 = i32(self + 8);
    i32(frame.sp) = u8(self + 0x10);
    i32(frame.sp + 4) = b != 1 ? 1 : 3;
    int32_t i = 0;
    i32(frame.sp + 0xC) = v23;
    i32(frame.sp + 8) = v19 == 1;
    int32_t v31 = i32(self + 4);
    for (;;) {
        v31 = v31 >> 1;
        if (v31 == 0) {
            i32(frame.sp + 0x10) = i;
            int32_t v32 = v27;
            int32_t j = 0;
            for (;;) {
                v32 = v32 >> 1;
                if (v32 == 0) {
                    i32(frame.sp + 0x14) = j;
                    i32(frame.sp + 0x18) = self + 0x20;
                    i32(frame.sp + 0x1C) = v25;
                    return ret(call(f_00360408, 0x354A84, frame.sp, 0x428DB8 /* "<mem>" */));
                }
                ++j;
            }
        } else {
            ++i;
        }
    }
}
DECOMP_PORT(003549B8, 0)

// TextureSwapFind
static void decomp_00354A98(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t i = 0;
    if (texture_swap_all::count() > 0) {
        int32_t v13 = i * 0x20;
        for (;;) {
            int32_t v17 = call(f_003A72D8, 0x354AE0, self, v13 + 0x3DD6D0);
            int32_t v21 = texture_swap_all::count();
            if (v17 == 0) {
                v22 = i;
                return ret(v22);
            }
            ++i;
            v13 = i * 0x20;
            if (i >= v21) break;
        }
    }
    v22 = -1;
    return ret(v22);
}
DECOMP_PORT(00354A98, 0)

// TextureNone
static void decomp_00354B20(void) {
    return ret(-1);
}
DECOMP_PORT(00354B20, 0)

// TexturesUnusedNothing1
static void decomp_00354B28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00354B28, 0)

// TexturesUnusedNothing2
static void decomp_00354B30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00354B30, 0)

// TexturesUnusedNothing3
static void decomp_00354B38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00354B38, 0)

// TexturesUnusedNothing4
static void decomp_00354B40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00354B40, 0)

// TextureFillChecks
static void decomp_00354B48(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x4D2CE8);
    int32_t v5 = self != 0 ? 0xC3FF : 0xFFFF;
    int32_t v6 = 0x3FF;
    for (;;) {
        i16(v3) = v5;
        v6 -= 0x10;
        i16(v3 + 2) = v5;
        i16(v3 + 4) = v5;
        i16(v3 + 6) = v5;
        i16(v3 + 8) = v5;
        i16(v3 + 0xA) = v5;
        i16(v3 + 0xC) = v5;
        i16(v3 + 0xE) = v5;
        i16(v3 + 0x10) = v5;
        i16(v3 + 0x12) = v5;
        i16(v3 + 0x14) = v5;
        i16(v3 + 0x16) = v5;
        i16(v3 + 0x18) = v5;
        i16(v3 + 0x1A) = v5;
        i16(v3 + 0x1C) = v5;
        i16(v3 + 0x1E) = v5;
        v3 += 0x20;
        if (v6 < 0) return ret(v6);
    }
}
DECOMP_PORT(00354B48, kDiffNoResult)

// TextureOrderGet
static void decomp_00354BB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003529F8, 0x354BD4);
    int32_t v15 = i32(0x4D2CE0);
    i32(self) = 0x4D24E0;
    i32(b) = v15;
    return ret(0x4D24E0);
}
DECOMP_PORT(00354BB8, kDiffNoResult)

// TextureListOfOrder
static void decomp_00354C00(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003529F8, 0x354C24);
    int32_t v19 = self * 0x804;
    int32_t v23 = i32(v19 + 0x4CDCB8);
    i32(b) = v19 + 0x4CD4B8;
    i32(c) = v23;
    return ret(0x4CD4B8);
}
DECOMP_PORT(00354C00, kDiffNoResult)

// TextureSetWrap
static void decomp_00354C60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v19;
    if ((uint32_t)(self + 2) < (uint32_t)2) {
        call(f_0035CF20, 0x354CB0);
        v19 = -2;
        i32(0x3DD6C0) = -2;
    } else {
        call(f_0035CF10, 0x354C98, i32(texture::list() + self * 0x44 + 0x18));
        v19 = 0x3E0000;
        i32(0x3DD6C0) = self;
    }
    return ret(v19);
}
DECOMP_PORT(00354C60, kDiffNoResult)

// TextureDrawOrder
static void decomp_00354CD0(void) {
    const int32_t self = arg(0);
    if (self != -1) return ret(u8(i32(texture::list() + self * 0x44 + 0x1C) + 0x11));
    return ret(5);
}
DECOMP_PORT(00354CD0, 0)

// TextureRelease
static void decomp_00354D08(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = -1;
    if (self != -1) {
        int32_t entry = texture::list() + self * 0x44;
        if (texture::is_made(entry) == 0) {
            v4 = call(f_00351320, 0x354D80, self);
        } else {
            texture::order_is_old() = 1;
            v4 = texture::shares(entry) - 1;
            texture::shares(entry) = v4;
            if (v4 == 0) {
                v4 = texture::file(entry);
                if (v4 != 0) {
                    texture::file(entry) = 0;
                    v4 = call(f_00360B40, 0x354D6C, texture::on_chip(entry));
                }
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(00354D08, kDiffNoResult)

// TextureFree
static void decomp_00354D90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    texture::order_is_old() = 1;
    int32_t entry = texture::list() + self * 0x44;
    call(f_00360B40, 0x354DC4, texture::on_chip(entry));
    call(f_00354980, 0x354DCC, i32(entry + 0x2C));
    int32_t v23 = call(f_0012DC30, 0x354DD4, i32(entry + 0x2C));
    texture::shares(entry) = 0;
    return ret(v23);
}
DECOMP_PORT(00354D90, 0)

// TextureLoadB
static void decomp_00354DE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00350F58, 0x354DFC, self, 0, b));
}
DECOMP_PORT(00354DE8, 0)

// TextureLoadC
static void decomp_00354E08(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00350F58, 0x354E18, self, b, 0));
}
DECOMP_PORT(00354E08, 0)

// TextureOfScreenEnd
static void decomp_00354E28(void) {
    Frame frame(0x20);
    call(f_00360AE8, 0x354E58, i32(texture::list() + i32(0x3DD6B8) * 0x44 + 0x18));
    i32(0x3DD6B8) = -1;
    i32(0x4D2D40) = 0;
    return ret(-1);
}
DECOMP_PORT(00354E28, 0)

// TextureOfScreenBegin
static void decomp_00354E78(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v11;
    if (self != -1) {
        i32(0x4D2D40) = 1;
        i32(0x3DD6B8) = self;
        v11 = i32(texture::list() + self * 0x44 + 0x1C);
    } else {
        call(f_00331DF0, 0x354E98, 0x428C20 /* "gxGrabOpaqueTexture: grabbing NULL texture" */);
        v11 = 0;
    }
    return ret(v11);
}
DECOMP_PORT(00354E78, 0)

// TextureFreeMade
static void decomp_00354EE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    texture::order_is_old() = 1;
    int32_t entry = texture::list() + self * 0x44;
    call(f_00360B40, 0x354F14, texture::on_chip(entry));
    call(f_00354980, 0x354F1C, i32(entry + 0x2C));
    int32_t v23 = call(f_0012DC30, 0x354F24, i32(entry + 0x2C));
    texture::shares(entry) = 0;
    return ret(v23);
}
DECOMP_PORT(00354EE0, kDiffNoResult)

// TextureUsesCompare
static void decomp_00354F38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = texture::list();
    return ret(i32(i32(self) * 0x44 + v6 + 0x40) - i32(i32(b) * 0x44 + v6 + 0x40));
}
DECOMP_PORT(00354F38, 0)

// TextureIsThere
static void decomp_00354F70(void) {
    const int32_t self = arg(0);
    Num r2 = 1.0f;
    if (self == -1) r2 = 0.0f;
    return ret_f(r2, -1);
}
DECOMP_PORT(00354F70, kDiffFloatRet)

// TextureLayerWithin
static void decomp_00354F90(void) {
    const int32_t self = arg(0);
    if (self != -1) return ret(u8(i32(texture::list() + self * 0x44 + 0x1C) + 0x12));
    return ret(0x32);
}
DECOMP_PORT(00354F90, 0)

// TextureLayer
static void decomp_00354FC8(void) {
    const int32_t self = arg(0);
    if (self != -1) return ret(u8(i32(texture::list() + self * 0x44 + 0x1C) + 0x11));
    return ret(5);
}
DECOMP_PORT(00354FC8, 0)

// TextureRepeats
static void decomp_00355000(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (self == -1) {
        i32(b) = 1;
        i32(c) = 1;
        return ret(1);
    }
    int32_t v13 = 0;
    int32_t v17 = u8(i32(texture::list() + self * 0x44 + 0x1C) + 0xE);
    int32_t v18 = (uint32_t)v17 < (uint32_t)2;
    i32(b) = v18;
    if (v17 == 2 || v17 == 0) v13 = 1;
    i32(c) = v13;
    return ret(v18);
}
DECOMP_PORT(00355000, 0)

// TextureNeedsBlending
static void decomp_00355068(void) {
    const int32_t self = arg(0);
    if (self != -1) return ret(i32(texture::list() + self * 0x44 + 0x28));
    return ret(1);
}
DECOMP_PORT(00355068, 0)

// TextureBoundName
static void decomp_00355098(void) {
    int32_t v2 = texture::bound();
    if (v2 == -1) return ret(0x428B08 /* "TEXTURE_NULL" */);
    if ((uint32_t)v2 < (uint32_t)texture::kCount) if (0 < i32(v2 * 0x44 + texture::list())) return ret(texture::list() + v2 * 0x44 + 4);
    return ret(0x428B18 /* "(INVALID)" */);
}
DECOMP_PORT(00355098, 0)

// TextureName
static void decomp_00355108(void) {
    const int32_t self = arg(0);
    if (self == -1) return ret(0x428B08 /* "TEXTURE_NULL" */);
    if ((uint32_t)self < (uint32_t)texture::kCount) if (0 < i32(self * 0x44 + texture::list())) return ret(texture::list() + self * 0x44 + 4);
    return ret(0x428B18 /* "(INVALID)" */);
}
DECOMP_PORT(00355108, 0)

// TextureIsValid
static void decomp_00355178(void) {
    const int32_t self = arg(0);
    int32_t v3 = 0;
    if ((uint32_t)self < (uint32_t)texture::kCount) v3 = 0 < i32(self * 0x44 + texture::list());
    return ret(v3);
}
DECOMP_PORT(00355178, 0)

// TextureSwapsClear
static void decomp_003551B0(void) {
    texture_swap_all::count() = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(003551B0, kDiffNoResult)

// TextureStateForget
static void decomp_003551C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351410, 0x3551D8, -1);
    call(f_0034E8C8, 0x3551E0);
    call(f_00360680, 0x3551EC, self, 0);
    texture::bound() = -2;
    return ret(-2);
}
DECOMP_PORT(003551C0, 0)

// TextureShareAgain
static void decomp_00355208(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    texture::order_is_old() = 1;
    int32_t v4 = -1;
    if (self != -1) {
        int32_t entry = texture::list() + self * 0x44;
        v4 = texture::shares(entry) - 1;
        texture::shares(entry) = v4;
        if (v4 == 0) {
            v4 = texture::file(entry);
            if (v4 != 0) {
                texture::file(entry) = 0;
                v4 = call(f_00360B40, 0x355260, texture::on_chip(entry));
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(00355208, 0)

// TextureLoadPlain
static void decomp_00355270(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00350F58, 0x355284, self, 0, b));
}
DECOMP_PORT(00355270, 0)

// TextureLoad
static void decomp_00355290(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00350F58, 0x3552A0, self, b, 0));
}
DECOMP_PORT(00355290, 0)

// gxTextureClearStaticTextures
static void decomp_003552B0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v14 = 0;
    int32_t v16 = texture::kCount - 1;
    i32(0x4D2D3C) = self < 9;
    i32(0x4CD4AC) = 0;
    for (;;) {
        int32_t v17 = texture::list();
        int32_t v18 = v17 + v14;
        int32_t v21 = v14 + 0x44;
        if (i32(v18) != 0) {
            if (i32(v18 + 0x24) != 0) call(f_00331DF0, 0x355320, 0x428910 /* "gxTextureClearStaticTextures: %s still resident" */, v18 + 4);
            v17 = texture::list();
            v21 = v14 + 0x44;
        }
        int32_t v28 = v17 + v21;
        int32_t v30 = texture::list();
        if (i32(v28) != 0) {
            if (i32(v28 + 0x24) != 0) call(f_00331DF0, 0x35534C, 0x428910 /* "gxTextureClearStaticTextures: %s still resident" */, v28 + 4);
            v30 = texture::list();
        }
        int32_t v38 = v30 + v14 + 0x88;
        int32_t v40 = texture::list();
        if (i32(v38) != 0) {
            if (i32(v38 + 0x24) != 0) call(f_00331DF0, 0x355378, 0x428910 /* "gxTextureClearStaticTextures: %s still resident" */, v38 + 4);
            v40 = texture::list();
        }
        int32_t v48 = v40 + v14 + 0xCC;
        if (i32(v48) == 0) {
            v16 -= 4;
        } else {
            if (i32(v48 + 0x24) != 0) call(f_00331DF0, 0x3553A4, 0x428910 /* "gxTextureClearStaticTextures: %s still resident" */, v48 + 4);
            v16 -= 4;
        }
        v14 += 0x110;
        if (v16 < 0) {
            int32_t v58 = call(f_0035C870, 0x3553BC);
            int32_t v61 = 0x1DF;
            for (;;) {
                v61 -= 0x20;
                if (v61 < 0) return ret(v58);
            }
        }
    }
}
DECOMP_PORT(003552B0, kDiffNoResult)

// TextureChipRecord
static void decomp_00355400(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 0x44 + texture::list() + 0x18));
}
DECOMP_PORT(00355400, 0)

// RenderTargetGet
static void decomp_00355420(void) {
    return ret(i32(0x3DD678));
}
DECOMP_PORT(00355420, kDiffNoResult)

// CacheHeapBlockInit
static void decomp_00355430(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(b + 0xC) = self;
    i32(b + 8) = 0;
    i32(b) = (int32_t)0xABCFEED0u;
    int32_t v5 = i32(self + 4);
    i32(b + 4) = c - ((v5 + 0x10) & ~v5);
    return ret(b);
}
DECOMP_PORT(00355430, 0)

// CacheHeapSplit
static void decomp_00355468(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = i32(self + 4);
    int32_t v16 = i32(b + 4) - c;
    int32_t v19 = 0;
    if (((v11 + 0x10) & ~v11) + 0x20 < v16) {
        int32_t v24 = call(f_00303788, 0x3554C0, self, b + v11 + c + 1, v16);
        i32(b + 4) = c;
        v19 = v24;
    }
    return ret(v19);
}
DECOMP_PORT(00355468, 0)

// CacheHeapJoin
static void decomp_003554E0(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = c;
    int32_t v2 = i32(v1);
    int32_t v4 = i32(self + 4);
    int32_t v11 = b;
    if (v2 + v4 + i32(v2 + 4) + 1 == i32(b)) {
        b = v1;
        v1 = v11;
    }
    int32_t v12 = i32(v1);
    int32_t v14 = i32(b);
    int32_t v21 = i32(v12 + 8);
    i32(v14 + 4) = i32(v14 + 4) + (((v4 + 0x10) & ~v4) + i32(v12 + 4));
    i32(v1) = v21;
    return ret(b);
}
DECOMP_PORT(003554E0, 0)

// CacheHeapAreNeighbours
static void decomp_00355548(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self + 4);
    int32_t v7 = 0;
    if (b + v1 + i32(b + 4) + 1 == c || c + v1 + i32(c + 4) + 1 == b) v7 = 1;
    return ret(v7);
}
DECOMP_PORT(00355548, 0)

// CacheHeapHeaderOf
static void decomp_00355588(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b - (i32(self + 4) + 1));
}
DECOMP_PORT(00355588, 0)

// CacheHeapDataOf
static void decomp_00355598(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b + i32(self + 4) + 1);
}
DECOMP_PORT(00355598, 0)

// CacheHeapAlign
static void decomp_003555A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 4);
    return ret((b + v1) & ~v1);
}
DECOMP_PORT(003555A8, 0)

// CacheHeapSetAlignment
static void decomp_003555C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = (0x1F < b ? b : 0x20) - 1;
    return ret((0x1F < b ? b : 0x20) - 1);
}
DECOMP_PORT(003555C0, kDiffNoResult)

// CacheHeapDestroy
static void decomp_003555E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0xC) != 0) {
        call(f_003556D8, 0x35560C, self);
        call(f_00331DF0, 0x355618, 0x4287E8 /* "SimpleHeap Destroyed with pending allocations" */);
    }
    int32_t v20 = b & 1;
    if (v20 == 0) return ret(v20);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(003555E0, kDiffNoResult)

// TextureWaitListInsert
static void decomp_00355648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v1 = self + 0x283C;
    for (;;) {
        v2 = i32(v1);
        if (v2 == 0) {
            i32(b + 0x10) = v2;
            break;
        }
        if (f32(v2 + 8) < f32(b + 8)) {
            i32(b + 0x10) = v2;
            break;
        }
        v1 = v2 + 0x10;
    }
    i32(v1) = b;
    return ret(v2);
}
DECOMP_PORT(00355648, kDiffNoResult)

// TextureWaitListAdd
static void decomp_00355690(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x2844);
    if (v1 == 0) {
        i32(self + 0x2844) = b;
    } else {
        Num r2 = f32(v1 + 8);
        v1 = 1;
        if (f32(b + 8) < r2) {
            i32(self + 0x2844) = b;
        } else {
            v1 = 0;
        }
    }
    return ret(v1);
}
DECOMP_PORT(00355690, kDiffNoResult)

// HeapInit
static void decomp_003556C8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 8) = 0;
    i32(self) = 0;
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(003556C8, kDiffNoResult)

// HeapDump
static void decomp_003556D8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v11 = 0;
    call(f_00331E48, 0x35570C, 0x428850 /* "SimpleHeap dump: %s" */);
    call(f_00331E48, 0x355718, 0x428868 /* "Allocated:" */);
    int32_t v22 = i32(self + 0xC);
    if (v22 == 0) {
        v33 = (int32_t)((uint32_t)v11 >> 0xA);
    } else {
        for (;;) {
            call(f_00331E48, 0x355740, 0x428878, v22 + 0x10, i32(v22 + 4));
            int32_t v32 = i32(v22 + 4);
            v22 = i32(v22 + 8);
            v11 += v32;
            if (v22 == 0) {
                v33 = (int32_t)((uint32_t)v11 >> 0xA);
                break;
            }
        }
    }
    call(f_00331E48, 0x35576C, 0x428890, v33);
    int32_t v38 = 0;
    call(f_00331E48, 0x355778, 0x4288A0 /* "Free:" */);
    int32_t v43 = i32(self + 8);
    if (v43 != 0) {
        for (;;) {
            call(f_00331E48, 0x355798, 0x428878, v43 + 0x10, i32(v43 + 4));
            int32_t v51 = i32(v43 + 4);
            v43 = i32(v43 + 8);
            v38 += v51;
            if (v43 == 0) break;
        }
    }
    return tail(frame, f_00331E48, 0x428890, (int32_t)((uint32_t)v38 >> 0xA));
}
DECOMP_PORT(003556D8, kDiffNoResult)
