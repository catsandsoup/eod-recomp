// Old graphics chip: where textures lie in its memory and how they get there.
// Builds packets for the old graphics chip, so it is not counted as done: it decides which page of the picture memory a texture lies in, sends the
// pixels and the palette there, and sets the texture registers. Its data: the texture list (textures) and the page tables at 0x3E5820-0x3E5838.
// Native uploads keep every texture instead.
// Memory it takes, bytes: "drTexture::pool" 36.
// State: 0x3E5834, 0x3E5838, 0x3E5820, 0x3E5828, 0x4D7D80, 0x4D7D88, 0x3E5824, 0x4D7D44, 0x4D8490, 0x3E582C.
// Called by: textures, chip_video, chip_shapes.
// Native code around it: native_material_state.cpp, native_texture_upload.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/texture.h"

extern "C" {
void f_00112E30(void), f_00119290(void), f_0012E870(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void), f_00331DF0(void);
void f_00331E48(void), f_0035E6D0(void), f_0035ED08(void), f_0035EE38(void), f_0035EEA8(void), f_0035F278(void), f_0035F9A0(void);
void f_0035FC40(void), f_0035FF20(void), f_003606C8(void), f_00360870(void), f_00360A80(void), f_00360BD8(void), f_00360C78(void);
void f_00360DD0(void), f_00361F80(void), f_003647B0(void), f_003652A8(void), f_003653C8(void), f_00365868(void), f_00366CD0(void);
void f_00366D30(void), f_00366D78(void), f_00366DD8(void), f_003A5FD0(void), f_003A7068(void), f_003AFE60(void);
}

using namespace decomp_lang;

// TextureRecordNew
static void decomp_0035EAE0(void) {
    Frame frame(0x40);
    if (texture_pool::in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x35EB18, 0x24, 0x429C70 /* "drTexture::pool" */);
        texture_pool::pool() = call(f_0012FCF0, 0x35EB2C, v13, 0x429C70 /* "drTexture::pool" */, 0x190, 0xD00);
    }
    int32_t v24 = call(f_0012FBE0, 0x35EB40, texture_pool::pool());
    int32_t v28 = texture_pool::in_use();
    if (v24 != 0) texture_pool::in_use() = v28 + 1;
    return tail(frame, f_0012FBC0, texture_pool::pool(), v24);
}
DECOMP_PORT(0035EAE0, 0)

// texBegin
static void decomp_0035EB70(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00331E48, 0x35EBA0, 0x429CB0 /* "texBegin(tex_base = %d, zbp = %d, mem_max_pages = %d" */, self, b, i32(0x4D7D44));
    call(f_0035FF20, 0x35EBA8);
    i32(0x4D7D58) = self;
    i32(0x4D7D80) = i32(0x4D7D44);
    i32(0x4D8490) = 0;
    i32(0x3E582C) = 0;
    i32(0x3E5830) = 0;
    call(f_0035ED08, 0x35EBDC);
    return tail(frame, f_00360C78);
}
DECOMP_PORT(0035EB70, kDiffNoResult)

// TexturePoolEnd
static void decomp_0035EBF0(void) {
    Frame frame(0x60);
    int32_t v29;
    call(f_0035ED08, 0x35EC14);
    call(f_00360C78, 0x35EC1C);
    call(f_00365868, 0x35EC24);
    int32_t v21 = i32(0x4D8490);
    i32(0x3E5820) = -1;
    if (v21 == 0) {
        v29 = i32(0x3E5828);
    } else {
        int32_t v24 = i32(v21);
        for (;;) {
            call(f_00331DF0, 0x35EC50, 0x429CE8 /* "tex: texture %s still in use!" */, v24);
            v21 = i32(v21 + 4);
            if (v21 == 0) {
                v29 = i32(0x3E5828);
                break;
            }
            v24 = i32(v21);
        }
    }
    if (v29 == 0) return ret(v29);
    int32_t i = 0;
    if (v29 > 0) {
        for (;;) {
            int32_t v39 = i * 0x34;
            int32_t v40 = i;
            ++i;
            call(f_00331E48, 0x35ECAC, 0x429D08 /* "%d: %s" */, v40, v39 + 0x4D8498);
            if (i >= i32(0x3E5828)) break;
        }
    }
    return tail(frame, f_00331DF0, 0x429D10 /* "tex: rendertargets still in use!" */);
}
DECOMP_PORT(0035EBF0, kDiffNoResult)

// TexturePagesReset
static void decomp_0035ED08(void) {
    Frame frame(0x50);
    call(f_00360C78, 0x35ED28);
    i32(0x4D7D78) = 9;
    int32_t v16 = (int32_t)((uint32_t)(i32(0x4D7D58) + 0x3F) >> 6);
    int32_t v20 = i32(0x4D7D48);
    i32(0x4D7D60) = v16;
    int32_t v21 = v16 + v20;
    i32(0x4D7D64) = v21;
    i32(0x4D7D6C) = v21 + 0x400;
    i32(0x4D7D68) = v21 + 0x400;
    int32_t v24 = v21 + v20 + 0x400;
    i32(0x4D7D70) = v24;
    i32(0x4D7D74) = v24 + 0x400;
    int32_t i = 0;
    if (i32(0x3E5824) != 0) {
        int32_t v29 = i * 0x20;
        for (;;) {
            ++i;
            call(f_003A5FD0, 0x35EDB0, v29 + 0x4D7D90, 0, 0x20);
            v29 = i * 0x20;
            if ((uint32_t)i >= (uint32_t)i32(0x3E5824)) break;
        }
    }
    int32_t v40 = i32(0x4D8490);
    if (v40 != 0) {
        int32_t v42 = u8(v40 + 0xD);
        for (;;) {
            if (v42 == 0) i32(v40 + 0x20) = 0;
            v40 = i32(v40 + 4);
            if (v40 == 0) break;
            v42 = u8(v40 + 0xD);
        }
    }
    i32(0x3E5824) = 0;
    i32(0x4D7D84) = v24 + 0x400;
    int32_t v47 = i32(0x4D7D80) - (v24 + 0x400);
    i32(0x4D7D88) = v24 + 0x400;
    return tail(frame, f_00331E48, 0x429D38 /* "tex: %d pages (%d K) of static textures" */, v47, (int32_t)((uint32_t)v47 >> 2));
}
DECOMP_PORT(0035ED08, kDiffNoResult)

// TextureSendSmall
static void decomp_0035EE38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00366D30, 0x35EE50, 0xA);
    if (v7 == 0) return ret(v7);
    i32(v7 + 4) = self + 0xBF0;
    i32(v7) = 0x30000007;
    i32(v7 + 0xC) = 0;
    i32(v7 + 8) = 0;
    call(f_00366CD0, 0x35EE80, 1);
    return tail(frame, f_003652A8, u16(self + 0x1A), u8(self + 0x1C) - 1);
}
DECOMP_PORT(0035EE38, kDiffNoResult)

// TexturePacketsBuild
static void decomp_0035EEA8(void) {
    Frame frame(0xE0);
    int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v6;
    int32_t v135;
    int32_t v11;
    int32_t v144;
    int32_t v18;
    int32_t v21;
    int32_t v25;
    int32_t v27;
    int32_t v30;
    int32_t v164;
    int32_t v166;
    int32_t v43;
    int32_t v47;
    int32_t i;
    int32_t v54;
    int32_t v57;
    int32_t v61;
    int32_t v62;
    int32_t v64;
    int32_t v66;
    int32_t v72;
    int32_t v73;
    int32_t v75;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v99;
    v6 = self;
    v11 = 0;
    v18 = i32(b + 0x14);
    i32(frame.sp + 0x30) = c;
    i32(frame.sp + 0x34) = e;
    if (v18 != 0xFFFF) {
        v21 = i32(b + 0x10);
        if (v21 != 4) {
            if (v21 != 8) {
                call(f_00331DF0, 0x35EF64, 0x429D60 /* "drps2/tex(2): invalid palettized texture format %d" */, v21, c, d, e);
                goto L35EF64;
            }
            v25 = i32(b + 0x40);
            v27 = d;
            i32(frame.sp) = 0;
            self = v6;
            i32(frame.sp + 8) = 0;
            v30 = 2;
        } else {
            v25 = i32(b + 0x40);
            v27 = d;
            i32(frame.sp) = 0;
            i32(frame.sp + 8) = 0;
            v30 = 0x10;
        }
        v11 = call(f_0035FC40, 0x35EF54, self, v27, v25, 0x10, 1, v30, 0, v18);
    }
L35EF64:
    v43 = 0;
    call(f_003A5FD0, 0x35EF78, frame.sp + 0x10, 0, 0x1C);
    v47 = u8(b + 0x1C);
    i = 0;
    if (v47 != 0) {
        for (;;) {
            v54 = i * 4;
            v57 = 1 << ((u16(b + 0x1A) - i) & 0x1F);
            v61 = i32(b + v54 + 0x24);
            v62 = i == v47 - 1;
            v64 = 1 << ((u16(b + 0x18) - i) & 0x1F);
            v66 = i32(frame.sp + 0x30) + v43;
            i32(frame.sp + v54 + 0x10) = v66;
            if (v57 < 0x20) {
                v73 = i32(b + 0x10);
                i32(frame.sp + 8) = v62;
                v91 = v6 + v11 * 0x10;
                v93 = ((-1 < v64 + 0x3F ? v64 + 0x3F : v64 + 0x7E) >> 6) & 0xFFFF;
            } else {
                v72 = -1 >= v64 + 0x3F ? v64 + 0x7E : v64 + 0x3F;
                v73 = i32(b + 0x10);
                v75 = v72 >> 6;
                if (v73 == 4) {
                    i32(frame.sp + 8) = v62;
                    v91 = v6 + v11 * 0x10;
                    v92 = ((v64 + (int32_t)((uint32_t)v64 >> 0x1F)) >> 1) & 0xFFFF;
                    v93 = ((v75 + (int32_t)((uint32_t)v72 >> 0x1F)) >> 1) & 0xFFFF;
                    v94 = ((v57 + (int32_t)((uint32_t)v57 >> 0x1F)) >> 1) & 0xFFFF;
                    i32(frame.sp) = 0;
                    v73 = 0;
                    goto L35F17C;
                }
                if (v73 == 8) {
                    if (v64 < 0x80) {
                        v96 = v57 + 0x3F;
                    } else {
                        if (v57 >= 0x80) {
                            i32(frame.sp + 8) = v62;
                            v91 = v6 + v11 * 0x10;
                            v92 = ((v64 + (int32_t)((uint32_t)v64 >> 0x1F)) >> 1) & 0xFFFF;
                            v93 = ((v75 + (int32_t)((uint32_t)(v75 + 1) >> 0x1F) + 1) >> 1) & 0xFFFF;
                            v94 = ((-1 < v57 ? v57 : v57 + 3) >> 2) & 0xFFFF;
                            i32(frame.sp) = 0;
                            v73 = 0;
                            goto L35F17C;
                        }
                        v96 = v57 + 0x3F;
                    }
                    v99 = -1 < v96 ? v96 : v57 + 0x7E;
                    v66 = i32(frame.sp + v54 + 0x10);
                    i32(frame.sp + 8) = v62;
                    v91 = v6 + v11 * 0x10;
                    v92 = ((v57 + (int32_t)((uint32_t)v57 >> 0x1F)) >> 1) & 0xFFFF;
                    v93 = (((v99 >> 6) + (int32_t)((uint32_t)((v99 >> 6) + 1) >> 0x1F) + 1) >> 1) & 0xFFFF;
                    v94 = ((-1 < v64 ? v64 : v64 + 3) >> 2) & 0xFFFF;
                    i32(frame.sp) = 0;
                    v73 = 0;
                    goto L35F17C;
                }
                i32(frame.sp + 8) = v62;
                v91 = v6 + v11 * 0x10;
                v93 = v75 & 0xFFFF;
            }
            i32(frame.sp) = 0;
            v92 = v64 & 0xFFFF;
            v94 = v57 & 0xFFFF;
L35F17C:
            v11 += call(f_0035FC40, 0x35F184, v91, v66, v61, v92, v93, v94, 0, v73);
            v135 = i32(b + 0x10);
            if ((uint32_t)v135 < (uint32_t)9) {
                if (v135 == 0 || v135 == 1) {
                    v144 = 0x20;
                    goto L35F1E0;
                }
                if (v135 == 2) {
                    v144 = 0x10;
                    goto L35F1E0;
                }
                if (v135 == 4) {
                    v144 = 8;
                    goto L35F1E0;
                }
                if (v135 == 8) {
                    v144 = 4;
                    goto L35F1E0;
                }
            }
            call(f_00331DF0, 0x35F1DC, 0x429C88 /* "get_bits_per_texel: unhandled format %d" */, v135);
            v144 = 0;
L35F1E0:
            v47 = u8(b + 0x1C);
            ++i;
            v43 += (int32_t)((uint32_t)((int32_t)((uint32_t)((int32_t)((uint32_t)(v64 * v57 * v144) >> 3) + 3) >> 2) + 0x3F) >> 6);
            if (i >= v47) break;
        }
    }
    v164 = v11 * 0x10;
    if (i32(frame.sp + 0x34) != 0) {
        v166 = v164 + v6;
        ++v11;
        i32(v166) = 0x60000000;
        i32(v166 + 0xC) = 0;
        i32(v166 + 4) = 0;
        i32(v166 + 8) = 0;
        call(f_003AFE60, 0x35F240, 0);
    }
    return ret(v11);
}
DECOMP_PORT(0035EEA8, 0)

// texSetDT
static void decomp_0035F278(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v257;
    int32_t v269;
    int32_t v16;
    int32_t v17;
    int32_t v272;
    int32_t v19;
    int32_t v273;
    int32_t v279;
    int32_t v28;
    int32_t v35;
    int32_t v37;
    int32_t i;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v43;
    int32_t n;
    int32_t v46;
    int32_t v52;
    int32_t v308;
    int32_t v309;
    int32_t v313;
    int32_t v314;
    int32_t v63;
    int32_t v321;
    int32_t v67;
    int32_t v72;
    int32_t v74;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v336;
    int32_t v105;
    int32_t v107;
    int32_t v108;
    int32_t v119;
    int32_t j;
    int32_t v124;
    int32_t v135;
    int32_t v141;
    int32_t v171;
    int32_t v174;
    int32_t k;
    int32_t v189;
    int32_t v190;
    int32_t v191;
    int32_t v193;
    int32_t v194;
    int32_t v200;
    int32_t v202;
    int32_t v205;
    int32_t v206;
    int32_t v217;
    int32_t v221;
    int32_t v228;
    int32_t v245;
    int32_t m;
    int32_t v252;
    int32_t v253;
    int32_t v254;
    int32_t v255;
    v16 = u16(self + 0x1A);
    v17 = i32(self + 0x10);
    v19 = u8(self + 0x1C);
    i32(frame.sp + 0x50) = 1 << (u16(self + 0x18) & 0x1F);
    i32(frame.sp + 0x54) = 1 << (v16 & 0x1F);
    if ((uint32_t)v17 < (uint32_t)9) {
        if (v17 == 0 || v17 == 1) {
            v28 = 0x20;
            goto L35F324;
        }
        if (v17 == 2) {
            v28 = 0x10;
            goto L35F324;
        }
        if (v17 == 4) {
            v28 = 8;
            goto L35F324;
        }
        if (v17 == 8) {
            v28 = 4;
            goto L35F324;
        }
    }
    call(f_00331DF0, 0x35F320, 0x429C88 /* "get_bits_per_texel: unhandled format %d" */, v17, v17);
    v28 = 0;
L35F324:
    v35 = v28;
    v37 = i32(frame.sp + 0x50);
    i = 0;
    v39 = i32(frame.sp + 0x54);
    v40 = 0;
    if (v19 == 0) {
        v41 = i32(self + 0x14);
        v43 = u8(self + 0xC);
        v63 = 0;
    } else {
        v41 = i32(self + 0x14);
        v43 = u8(self + 0xC);
        for (;;) {
            v46 = v37 * v39;
            i32(i * 4 + frame.sp + 0x10) = v40;
            ++i;
            v37 = v37 >> 1;
            v39 = v39 >> 1;
            v52 = v46 * v35;
            v40 += (int32_t)((uint32_t)((int32_t)((uint32_t)(((-1 < v52 + 7 ? v52 + 7 : v52 + 0xE) >> 3) + 3) >> 2) + 0x3F) >> 6);
            if (i >= v19) {
                v63 = 0;
                break;
            }
        }
    }
    if (v41 != 0xFFFF) {
        v67 = i32(self + 0x10);
        if (v67 != 4) {
            v72 = i32(0x3E5820);
            if (v67 != 8) goto L35F3F4;
            v63 = i32(0x4D7D4C);
        } else {
            v63 = i32(0x4D7D48);
        }
    }
    v72 = i32(0x3E5820);
L35F3F4:
    i32(frame.sp + 0x5C) = v72;
    v74 = v72;
    if (v43 == 0) {
        v135 = i32(frame.sp + 0x5C) * 0xC;
        v108 = i32(v135 + 0x4D7D64);
        v141 = i32(v135 + 0x4D7D68);
        i32(frame.sp + 0x58) = i32(v135 + 0x4D7D60);
        if ((uint32_t)v141 < (uint32_t)(v108 + v40)) {
            call(f_00331E48, 0x35F550, 0x429E68 /* "tex: can't fit %s in dynamic texture page (%dx%dx%d-bit, %d " */, i32(self), i32(frame.sp + 0x50), i32(frame.sp + 0x54), v28, v19, v41, v43);
            call(f_00331DF0, 0x35F578, 0x429EB0 /* "texSetDT: %d + %d > %d (%s)" */, v108, v40, i32(i32(0x3E5820) * 0xC + 0x4D7D68), i32(self));
            v74 = i32(0x3E5820);
        }
        i32(0x3E5820) = v74 + 1;
        if (v74 + 1 >= 2) i32(0x3E5820) = 0;
    } else {
        v77 = i32(0x4D7D88);
        v78 = v40 + v63;
        v79 = i32(0x4D7D80);
        if ((uint32_t)v79 < (uint32_t)(v77 + v78)) {
            call(f_00331E48, 0x35F430, 0x429DC8 /* "static heap: %d to %d pages" */, v77, v79, i, v28, v37, v41, v43);
            call(f_00331E48, 0x35F448, 0x429DE8 /* " tried to get %d+%d = %d pages" */, v63, v40, v78);
            call(f_00331DF0, 0x35F45C, 0x429E08 /* "tex: out of VRAM for static texture %s (%d bytes)" */, i32(self), v78 * 0x100);
            v77 = i32(0x4D7D88);
        }
        i32(frame.sp + 0x58) = v77;
        v105 = i32(0x3E5824);
        v107 = v77 + v63;
        v108 = v107;
        i32(0x4D7D88) = v108 + v40;
        if ((uint32_t)v105 >= (uint32_t)0x38) {
            call(f_00331DF0, 0x35F49C, 0x429E40 /* "tex: out of static texture slots for %s" */, i32(self), 0x4D0000);
            v105 = i32(0x3E5824);
        }
        v119 = v105 * 0x20;
        i32(0x3E5824) = v105 + 1;
        i32(self + 0x20) = v119 + 0x4D7D90;
        j = 0;
        if (v19 != 0) {
            for (;;) {
                v124 = j * 4;
                ++j;
                i32(v119 + v124 + 0x4D7D94) = v107 + i32(frame.sp + v124 + 0x10);
                if (j >= v19) break;
            }
        }
        i32(v119 + 0x4D7D90) = v77;
    }
    v171 = call(f_00366DD8, 0x35F598, 1);
    v174 = v171;
    if (v174 != 0) {
        if (u8(self + 0xC) == 0) {
            v221 = 0;
            if (i32(self + 0x44) != 0x54785570) {
                i32(frame.sp + 0x60) = self + 0xBE0;
                v228 = v221 * 0xC;
                for (;;) {
                    v245 = call(f_0035EEA8, 0x35F714, self + v221 * 0x5B0 + 0x80, self, i32(v228 + 0x4D7D64), i32(v228 + 0x4D7D60), 1);
                    m = 0;
                    i32(i32(frame.sp + 0x60) + v221 * 4) = v245;
                    if (v19 == 0) {
                        v252 = u16(self + 0x18);
                        v253 = v221 + 1;
                        v254 = u16(self + 0x1A);
                        v255 = i32(self + 8);
                    } else {
                        v252 = u16(self + 0x18);
                        v253 = v221 + 1;
                        v254 = u16(self + 0x1A);
                        v255 = i32(self + 8);
                        for (;;) {
                            v257 = m * 4;
                            ++m;
                            i32(frame.sp + v257 + 0x30) = i32(frame.sp + v257 + 0x10) + i32(v221 * 0xC + 0x4D7D64);
                            if (m >= v19) break;
                        }
                    }
                    v269 = i32(self + 0x10);
                    v272 = v221 * 0x70;
                    v273 = i32(self + 0x14);
                    i32(frame.sp) = v255;
                    v279 = v221 * 0xC + 0x4D7D60;
                    v221 = v253;
                    call(f_0035F9A0, 0x35F7D0, self + v272 + 0xBF0, frame.sp + 0x30, i32(v279), v252, v254, v269, v273);
                    v228 = v221 * 0xC;
                    if (v221 >= 2) {
                        i32(self + 0x44) = 0x54785570;
                        break;
                    }
                }
            }
            v217 = i32(frame.sp + 0x5C);
            i32(v174 + 0xC) = 0;
            i32(v174) = 0x50000000;
            i32(v174 + 8) = 0;
            i32(v174 + 4) = self + v217 * 0x5B0 + 0x80;
        } else {
            i32(self + 0xBE0) = call(f_0035EEA8, 0x35F5CC, self + 0x80, self, v108, i32(frame.sp + 0x58), 1);
            i32(self + 0x44) = 0x54785570;
            k = 0;
            i32(v174) = 0x50000000;
            i32(v174 + 4) = self + 0x80;
            i32(v174 + 0xC) = 0;
            i32(v174 + 8) = 0;
            if (v19 == 0) {
                v189 = u16(self + 0x18);
                v191 = u16(self + 0x1A);
                v190 = frame.sp + 0x30;
                v193 = i32(self + 8);
                v200 = 0;
            } else {
                v189 = u16(self + 0x18);
                v190 = frame.sp + 0x30;
                v191 = u16(self + 0x1A);
                v193 = i32(self + 8);
                for (;;) {
                    v194 = k * 4;
                    ++k;
                    i32(v190 + v194) = i32(frame.sp + v194 + 0x10) + v108;
                    if (k >= v19) {
                        v200 = 0;
                        break;
                    }
                }
            }
            for (;;) {
                v202 = i32(self + 0x10);
                v205 = v200 * 0x70;
                v206 = i32(self + 0x14);
                i32(frame.sp) = v193;
                ++v200;
                call(f_0035F9A0, 0x35F690, self + v205 + 0xBF0, v190, i32(frame.sp + 0x58), v189, v191, v202, v206);
                if (v200 >= 2) {
                    v217 = 0;
                    break;
                }
                v189 = u16(self + 0x18);
                v191 = u16(self + 0x1A);
                v193 = i32(self + 8);
            }
        }
        n = 0;
        call(f_00366D78, 0x35F81C, 1);
        v171 = call(f_00366D30, 0x35F824, 0xC);
        v308 = v171;
        v309 = 0;
        if (v308 != 0) {
            for (;;) {
                v313 = v309 < 2;
                if (i32(0x4D7D7C) == 0) {
                    if (v309 > 0) break;
                    v314 = n * 0x10;
                } else {
                    v314 = n * 0x10;
                    if (v313 == 0) break;
                }
                v336 = v314 + v308;
                i32(v336) = 0x3000001A;
                i32(v336 + 4) = 0x4D8580;
                ++n;
                i32(v336 + 8) = 0x11000000;
                ++v309;
                i32(v336 + 0xC) = 0;
            }
            v321 = n * 0x10 + v308;
            i32(0x4D7D7C) = 0;
            i32(v321 + 0xC) = 0;
            i32(v321) = 0x30000007;
            i32(v321 + 8) = 0;
            i32(v321 + 4) = self + v217 * 0x70 + 0xBF0;
            call(f_00366CD0, 0x35F8C8, n + 1);
            v171 = call(f_003652A8, 0x35F8D8, u16(self + 0x1A), u8(self + 0x1C) - 1);
        }
    } else {
        i32(self + 0x20) = 0;
    }
    return ret(v171);
}
DECOMP_PORT(0035F278, kDiffNoResult)

// TextureRegistersFor
static void decomp_0035F908(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0xBE0) = call(f_0035EEA8, 0x35F950, self + 0x80, self, (int32_t)((uint32_t)((int32_t)((uint32_t)(b + 3) >> 2) + 0x3F) >> 6), (int32_t)((uint32_t)((int32_t)((uint32_t)(c + 3) >> 2) + 0x3F) >> 6), 1);
    i32(self + 0x44) = 0x54785570;
    int32_t v27 = call(f_00366DD8, 0x35F968, 1);
    i32(v27) = 0x50000000;
    i32(v27 + 4) = self + 0x80;
    i32(v27 + 0xC) = 0;
    i32(v27 + 8) = 0;
    i32(self + 0x44) = 0x496E766C;
    return tail(frame, f_00366D78, 1);
}
DECOMP_PORT(0035F908, kDiffNoResult)

// TextureBindBuild
static void decomp_0035F9A0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v14 = d & 0xFFFF;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = g;
    int32_t v25 = call(f_003647B0, 0x35F9F0, self, 1);
    int32_t v30 = 1 << (v14 & 0x1F);
    uint64_t v31 = u32(b + 8);
    uint64_t v43 = u32(b + 0xC);
    uint64_t v46 = u32(b + 4);
    u64(v25 + 8) = 0x34;
    u64(v25) = (v46 & 0x3FFF) | (uint64_t)((int64_t)(((-1 < v30 + 0x1FF ? v30 + 0x1FF : v30 + 0x3FE) >> 9) & 0x3F) << 0x36) | ((uint64_t)((int64_t)(((-1 < v30 + 0xFF ? v30 + 0xFF : v30 + 0x1FE) >> 8) & 0x3F) << 0x22) | (uint64_t)((int64_t)(v31 & 0x3FFF) << 0x14)) | ((uint64_t)((int64_t)(((-1 < v30 + 0x7F ? v30 + 0x7F : v30 + 0xFE) >> 7) & 0x3F) << 0xE) | (uint64_t)((int64_t)(v43 & 0x3FFF) << 0x28));
    u64(v25 + 0x10) = (u32(b + 0x10) & 0x3FFF) | (uint64_t)((int64_t)(((-1 < v30 + 0xFFF ? v30 + 0xFFF : v30 + 0x1FFE) >> 0xC) & 0x3F) << 0x36) | ((uint64_t)((int64_t)(((-1 < v30 + 0x7FF ? v30 + 0x7FF : v30 + 0xFFE) >> 0xB) & 0x3F) << 0x22) | (uint64_t)((int64_t)(u32(b + 0x14) & 0x3FFF) << 0x14)) | ((uint64_t)((int64_t)(((-1 < v30 + 0x3FF ? v30 + 0x3FF : v30 + 0x7FE) >> 0xA) & 0x3F) << 0xE) | (uint64_t)((int64_t)(u32(b + 0x18) & 0x3FFF) << 0x28));
    u64(v25 + 0x18) = 0x36;
    u64(v25 + 0x28) = 0x3F;
    u64(v25 + 0x20) = 0x3F;
    uint64_t v112 = u32(b);
    int32_t v120 = call(f_00360BD8, 0x35FB7C, f);
    int32_t v126 = i32(frame.sp + 0xB0);
    u64(v25 + 0x30) = (v112 & 0x3FFF) | (uint64_t)((int64_t)(c & 0x3FFF) << 0x25) | ((uint64_t)((int64_t)(v14 & 0xF) << 0x1A) | (uint64_t)((int64_t)0x8000 << 0x13)) | ((uint64_t)((int64_t)(((-1 < v30 + 0x3F ? v30 + 0x3F : v30 + 0x7E) >> 6) & 0x3F) << 0xE) | (uint64_t)((int64_t)(v120 & 0x3F) << 0x14) | ((uint64_t)((int64_t)(e & 0xF) << 0x1E) | (uint64_t)((int64_t)(v126 == 0 ? 0 : 3) << 0x23))) | (uint64_t)((int64_t)(call(f_00360BD8, 0x35FBA8, i32(frame.sp + 4)) & 0xF) << 0x33) | (uint64_t)((int64_t)0x8000 << 0x2E);
    u64(v25 + 0x38) = 6;
    return ret(call(f_00361F80, 0x35FC0C, i32(frame.sp), (v25 + 0x40 - v25) >> 4, 0, 1));
}
DECOMP_PORT_INSIDE(0035F9A0, kDiffNoResult)

// TextureUploadBuild
static void decomp_0035FC40(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v3;
    int32_t v69;
    int32_t v72;
    int32_t v13;
    int32_t v16;
    int32_t v80;
    int32_t v35;
    int32_t v100;
    int32_t v110;
    int32_t v116;
    int32_t v120;
    int32_t v58;
    int32_t v123;
    int32_t v60;
    v3 = g & 0xFFFF;
    v13 = d & 0xFFFF;
    v16 = f & 0xFFFF;
    i32(frame.sp) = c;
    i32(frame.sp + 0x10) = v3;
    if ((uint32_t)h < (uint32_t)9) {
        if (h == 0 || h == 1) {
            v35 = 0x20;
            goto L35FCEC;
        }
        if (h == 2) {
            v35 = 0x10;
            goto L35FCEC;
        }
        if (h == 4) {
            v35 = 8;
            goto L35FCEC;
        }
        if (h == 8) {
            v35 = 4;
            goto L35FCEC;
        }
    }
    call(f_00331DF0, 0x35FCE8, 0x429C88 /* "get_bits_per_texel: unhandled format %d" */, h, c, d, e, f, v3, h);
    v35 = 0;
L35FCEC:
    i32(self + 0xC) = 0;
    i32(self) = 0x10000005;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    i32(self + 0x10) = 4;
    i32(self + 0x14) = 0x10000000;
    i32(self + 0x18) = 0xE;
    i32(self + 0x1C) = 0;
    v58 = (int32_t)((uint32_t)((int32_t)((uint32_t)(v13 * v16 * v35) >> 3) + 0xF) >> 4);
    v60 = call(f_00360BD8, 0x35FD48, h);
    v69 = call(f_00360BD8, 0x35FD64, h);
    v72 = e & 0x3F;
    v80 = i32(frame.sp + 0x10);
    u64(self + 0x28) = 0x50;
    u64(self + 0x30) = (v13 & 0xFFF) | (uint64_t)((int64_t)(v16 & 0xFFF) << 0x20);
    u64(self + 0x38) = 0x52;
    u64(self + 0x20) = (uint64_t)((int64_t)(v60 & 0x3F) << 0x38) | ((uint64_t)((int64_t)(b & 0x3FFF) << 0x20) | (uint64_t)((int64_t)(v69 & 0x3F) << 0x18)) | ((uint64_t)((int64_t)v72 << 0x10) | (uint64_t)((int64_t)v72 << 0x30));
    u64(self + 0x40) = (uint64_t)((int64_t)(v80 & 0x7FF) << 0x30);
    u64(self + 0x48) = 0x51;
    u64(self + 0x58) = 0x53;
    u64(self + 0x50) = 0;
    i32(self + 0x60) = 0x10000001;
    i32(self + 0x6C) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x68) = 0;
    i32(self + 0x70) = v58;
    i32(self + 0x74) = 0x8000000;
    i32(self + 0x7C) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0x80) = v58 | 0x30000000;
    v100 = i32(frame.sp);
    i32(self + 0x8C) = 0;
    i32(self + 0x84) = v100;
    i32(self + 0x88) = 0;
    if (i32(frame.sp + 0xC0) == 0) {
        i32(self + 0x90) = 0x10000001;
    } else {
        i32(self + 0x90) = 0x70000001;
    }
    i32(self + 0x9C) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    if (i32(frame.sp + 0xC8) == 0) {
        i32(self + 0xA0) = 0;
        v110 = self + 0xA0;
    } else {
        v110 = self + 0xA0;
        i32(v110) = 0x8000;
    }
    i32(v110 + 0xC) = 0;
    i32(v110 + 4) = 0x10000000;
    i32(v110 + 8) = 0xE;
    v116 = 0xB;
    if (i32(frame.sp + 0xC8) != 0) {
        v120 = v116 * 0x10 + self;
        v123 = v116 * 0x10 + self + 0x10;
        i32(v120) = 0x10000001;
        i32(v120 + 0xC) = 0;
        v116 += 2;
        i32(v120 + 4) = 0;
        i32(v120 + 8) = 0;
        i32(v123 + 4) = 0x10000000;
        i32(v123 + 8) = 0xE;
        i32(v123 + 0xC) = 0;
        i32(v123) = 0;
    }
    return ret(v116);
}
DECOMP_PORT_INSIDE(0035FC40, 0)

// TextureTransferInit
static void decomp_0035FF20(void) {
    i32(0x4D8580) = 0x13000000;
    i32(0x4D8584) = 0;
    i32(0x4D858C) = 0x6000000;
    int32_t v4 = 0x17;
    i32(0x4D8588) = 0;
    int32_t v5 = 0x4D8590;
    for (;;) {
        i32(v5) = 0;
        i32(v5 + 4) = 0;
        i32(v5 + 8) = 0;
        i32(v5 + 0xC) = 0;
        i32(v5 + 0x10) = 0;
        i32(v5 + 0x1C) = 0;
        i32(v5 + 0x14) = 0;
        i32(v5 + 0x18) = 0;
        i32(v5 + 0x20) = 0;
        i32(v5 + 0x2C) = 0;
        i32(v5 + 0x24) = 0;
        int32_t v16 = v5 + 0xB0;
        i32(v5 + 0x28) = 0;
        v4 -= 0xC;
        i32(v5 + 0x30) = 0;
        i32(v5 + 0x3C) = 0;
        i32(v5 + 0x34) = 0;
        i32(v5 + 0x38) = 0;
        i32(v5 + 0x40) = 0;
        i32(v5 + 0x4C) = 0;
        i32(v5 + 0x44) = 0;
        i32(v5 + 0x48) = 0;
        i32(v5 + 0x50) = 0;
        i32(v5 + 0x5C) = 0;
        i32(v5 + 0x54) = 0;
        i32(v5 + 0x58) = 0;
        i32(v5 + 0x60) = 0;
        i32(v5 + 0x6C) = 0;
        i32(v5 + 0x64) = 0;
        i32(v5 + 0x68) = 0;
        i32(v5 + 0x70) = 0;
        i32(v5 + 0x7C) = 0;
        i32(v5 + 0x74) = 0;
        i32(v5 + 0x78) = 0;
        i32(v5 + 0x80) = 0;
        i32(v5 + 0x84) = 0;
        i32(v5 + 0x8C) = 0;
        i32(v5 + 0x88) = 0;
        i32(v5 + 0x90) = 0;
        i32(v5 + 0x9C) = 0;
        i32(v5 + 0x94) = 0;
        i32(v5 + 0x98) = 0;
        i32(v5 + 0xA0) = 0;
        i32(v5 + 0xAC) = 0;
        i32(v5 + 0xA4) = 0;
        i32(v5 + 0xA8) = 0;
        i32(v5 + 0xB0) = 0;
        i32(v16 + 0xC) = 0;
        v5 += 0xC0;
        i32(v16 + 4) = 0;
        i32(v16 + 8) = 0;
        if (v4 < 0) {
            i32(0x4D8710) = 0;
            i32(0x4D8714) = 0x6008000;
            i32(0x4D871C) = 0;
            i32(0x4D8718) = 0;
            return ret(0x6008000);
        }
    }
}
DECOMP_PORT(0035FF20, kDiffNoResult)

// TextureCheckAll
static void decomp_00360060(void) {
    Frame frame(0x480);
    int32_t v21 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v130;
    int32_t v11;
    int32_t v12;
    int32_t v14;
    int32_t v22;
    int32_t v23;
    int32_t v147;
    int32_t v25;
    int32_t v155;
    int32_t v156;
    int32_t v30;
    int32_t v35;
    int32_t i;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v56;
    int32_t v59;
    Num r80;
    int32_t v88;
    int32_t v90;
    int32_t v96;
    int32_t v98;
    int32_t v104;
    int32_t v106;
    int32_t v112;
    int32_t v113;
    int32_t v117;
    int32_t v118;
    int32_t v122;
    int32_t v123;
    int32_t v126;
    v11 = i32(self + 0xC);
    v12 = 0;
    if (v11 >= 0) {
        v14 = i32(self);
        for (;;) {
            if ((uint32_t)v14 < (uint32_t)4) {
                ++v12;
            } else {
                call(f_00331DF0, 0x3600B0, 0x429FC8 /* "%s has bad tex_type: %d" */, b, v14);
                v11 = i32(self + 0xC);
                ++v12;
            }
            v21 = v11 < v12;
            if (v21 != 0) break;
            v14 = i32(self);
        }
    }
    v22 = i32(self + 0x1C);
    v23 = v22;
    if (v22 != 0) {
        v25 = i32(0x3C4190);
        if ((v25 & 1) == 0) {
            v30 = v23;
        } else {
            v30 = v23;
            if ((v25 & 0x200) != 0) {
                if (call(f_00112E30, 0x3600FC) != 0) {
                    v35 = i32(self + 0x1C);
                    i = 0;
                    for (;;) {
                        v50 = i & 8;
                        v51 = i * 4 + v23;
                        v52 = i & 0x10;
                        v56 = i & -25;
                        i32(frame.sp + 0x424) = i32(v51);
                        v59 = u8(v51);
                        i8(frame.sp + 0x427) = (int32_t)((uint32_t)v59 >> 1) + (int32_t)((uint32_t)v59 >> 7);
                        f32(frame.sp + 0x410) = to_float(u8(v51 + 1));
                        f32(frame.sp + 0x414) = to_float(u8(v51 + 2));
                        f32(frame.sp + 0x418) = to_float(u8(v51 + 3));
                        u64(frame.sp + 0x400) = u64(frame.sp + 0x410);
                        i32(frame.sp + 0x408) = i32(frame.sp + 0x418);
                        r80 = (f32(frame.sp + 0x400) + f32(frame.sp + 0x404) + f32(frame.sp + 0x408)) * 0.3333f;
                        f32(frame.sp + 0x400) = r80;
                        f32(frame.sp + 0x404) = r80;
                        f32(frame.sp + 0x408) = r80 * 0.7f;
                        v88 = to_int(f32(frame.sp + 0x400) + 0.5f);
                        v90 = 0 >= v88 ? 0 : v88;
                        i8(frame.sp + 0x424) = 0xFE >= v90 ? v90 : 0xFF;
                        v96 = to_int(f32(frame.sp + 0x404) + 0.5f);
                        v98 = 0 >= v96 ? 0 : v96;
                        i8(frame.sp + 0x425) = 0xFE >= v98 ? v98 : 0xFF;
                        v104 = to_int(f32(frame.sp + 0x408) + 0.5f);
                        v106 = 0 >= v104 ? 0 : v104;
                        i8(frame.sp + 0x426) = 0xFE >= v106 ? v106 : 0xFF;
                        ++i;
                        i32(frame.sp + ((v50 * 2) | (v52 >> 1) | v56) * 4) = i32(frame.sp + 0x424);
                        if (i >= 0x100) {
                            v112 = v35;
                            goto L360390;
                        }
                    }
                } else {
                    v22 = i32(self + 0x1C);
                    v30 = v23;
                }
            }
        }
        v113 = 0;
        for (;;) {
            v117 = v113 & 8;
            v118 = v113 & 0x10;
            i32(frame.sp + 0x420) = i32(v30);
            v122 = v113 & -25;
            v123 = u8(v30);
            v126 = v30 + 4;
            v130 = v113 + 1;
            v113 += 2;
            i8(frame.sp + 0x423) = (int32_t)((uint32_t)v123 >> 1) + (int32_t)((uint32_t)v123 >> 7);
            i8(frame.sp + 0x420) = u8(v30 + 1);
            i8(frame.sp + 0x421) = u8(v30 + 2);
            i8(frame.sp + 0x422) = u8(v30 + 3);
            i32(frame.sp + ((v117 * 2) | (v118 >> 1) | v122) * 4) = i32(frame.sp + 0x420);
            i32(frame.sp + 0x420) = i32(v30 + 4);
            v147 = u8(v30 + 4);
            v30 += 8;
            i8(frame.sp + 0x423) = (int32_t)((uint32_t)v147 >> 1) + (int32_t)((uint32_t)v147 >> 7);
            i8(frame.sp + 0x420) = u8(v126 + 1);
            i8(frame.sp + 0x421) = u8(v126 + 2);
            i8(frame.sp + 0x422) = u8(v126 + 3);
            i32(frame.sp + (((v130 & 8) * 2) | ((v130 & 0x10) >> 1) | (v130 & -25)) * 4) = i32(frame.sp + 0x420);
            if (v113 >= 0x100) {
                v112 = v22;
                break;
            }
        }
L360390:
        v155 = frame.sp;
        v156 = 0xFF;
        for (;;) {
            v156 -= 8;
            i32(v112) = i32(v155);
            i32(v112 + 4) = i32(v155 + 4);
            i32(v112 + 8) = i32(v155 + 8);
            i32(v112 + 0xC) = i32(v155 + 0xC);
            i32(v112 + 0x10) = i32(v155 + 0x10);
            i32(v112 + 0x14) = i32(v155 + 0x14);
            i32(v112 + 0x18) = i32(v155 + 0x18);
            v21 = i32(v155 + 0x1C);
            v155 += 0x20;
            i32(v112 + 0x1C) = v21;
            v112 += 0x20;
            if (v156 < 0) break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(00360060, kDiffNoResult)

// drCreateTexture
static void decomp_00360408(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = i32(self + 0x20);
    if (v10 == 0) {
        if (texture_pool::in_use() == 0) {
            int32_t v20 = call(f_0012E870, 0x360458, 0x24, 0x429C70 /* "drTexture::pool" */);
            texture_pool::pool() = call(f_0012FCF0, 0x36046C, v20, 0x429C70 /* "drTexture::pool" */, 0x190, 0xD00);
        }
        int32_t v31 = call(f_0012FBE0, 0x360478, texture_pool::pool());
        int32_t v35 = texture_pool::in_use();
        if (v31 != 0) texture_pool::in_use() = v35 + 1;
        v10 = v31;
        call(f_003A5FD0, 0x3604A0, v31, 0, 0xD00);
        call(f_00360870, 0x3604B0, 0x4D8490, v31);
        i32(v31) = 0x429FB8 /* "<unknown>" */;
    }
    i16(v10 + 0x18) = u16(self + 0x10);
    int32_t i = 0;
    int32_t v56 = u16(self + 0x14);
    i32(v10 + 0x44) = 0x496E766C;
    i16(v10 + 0x1A) = v56;
    int32_t v57 = i32(self + 0xC);
    int32_t v59 = 7 < v57 ? 7 : v57;
    i8(v10 + 0x1C) = v59;
    if (v59 > 0) {
        int32_t v60 = i32(self + 0x18);
        int32_t v61 = v10 + 0x24;
        for (;;) {
            int32_t v62 = i * 4;
            ++i;
            i32(v61 + v62) = i32(v62 + v60);
            if (i >= v59) break;
        }
    }
    int32_t v67 = u8(self);
    int32_t v68 = 0;
    int32_t v70 = 0xFFFF;
    if ((uint32_t)v67 >= (uint32_t)2) {
        if ((uint32_t)(v67 - 2) >= (uint32_t)2) {
            call(f_00331DF0, 0x360574, 0x429FE0 /* "drCreateTexture: unknown tex_type: %d (%s)" */, v67, b);
        } else {
            v70 = v67 != 2 ? 0 : 2;
            v68 = 0xFFFF;
        }
    } else {
        v70 = v67 == 0 ? 8 : 4;
    }
    int32_t v84 = i32(self + 0x1C);
    i32(v10 + 0x10) = v70;
    i32(v10 + 0x14) = v68;
    if (v84 == 0) {
        i32(v10 + 0x40) = 0;
    } else if (v68 == 0xFFFF) {
        i32(v10 + 0x40) = 0;
    } else {
        i32(v10 + 0x40) = v84;
    }
    i8(v10 + 0xC) = i32(self + 4) != 1;
    int32_t v91 = i32(self + 4) == 3;
    i8(v10 + 0xD) = v91;
    i32(v10 + 8) = i32(self + 8) & 1;
    if (v91 != 0) {
        int32_t v99 = call(f_003606C8, 0x3605EC, 1 << (u16(v10 + 0x18) & 0x1F), 1 << (u16(v10 + 0x1A) & 0x1F));
        i32(v10 + 0x20) = v99;
        int32_t v102 = u16(v10 + 0x18);
        int32_t v105 = u16(v10 + 0x1A);
        i32(frame.sp) = i32(v10 + 8);
        call(f_0035F9A0, 0x36061C, v10 + 0xBF0, v99 + 4, i32(v99), v102, v105, i32(v10 + 0x10), i32(v10 + 0x14));
        int32_t v116 = i32(v10 + 0x20);
        int32_t v117 = u16(v10 + 0x18);
        int32_t v118 = u16(v10 + 0x1A);
        i32(frame.sp) = i32(v10 + 8);
        call(f_0035F9A0, 0x36064C, v10 + 0xC60, v116 + 4, i32(v116), v117, v118, i32(v10 + 0x10), i32(v10 + 0x14));
        i32(v10 + 0x44) = 0x54785570;
    } else {
        i32(v10 + 0x20) = 0;
    }
    return ret(v10);
}
DECOMP_PORT(00360408, 0)

// TextureSend
static void decomp_00360680(void) {
    const int32_t self = arg(0);
    if (u8(self + 0xC) == 0) return tail(f_0035F278, self);
    if (i32(self + 0x20) != 0) return tail(f_0035EE38, self);
    return tail(f_0035F278, self);
}
DECOMP_PORT(00360680, kDiffNoResult)

// RenderTargetNew
static void decomp_003606C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(0x3E5828);
    if (v5 >= 4) {
        call(f_00331DF0, 0x360710, 0x42A050 /* "tex: rendertarget stack is full! (%d x %d)" */, self, b);
        v5 = i32(0x3E5828);
    }
    int32_t v26 = v5 * 0x34;
    i32(0x3E5828) = v5 + 1;
    call(f_003A5FD0, 0x360748, v26 + 0x4D8498, 0, 0x34);
    call(f_003A7068, 0x360760, v26 + 0x4D8498, 0x42A080 /* "rt(%dx%d)" */, self, b);
    int32_t v46 = i32(0x4D7D80);
    i32(v26 + 0x4D84A8) = v46;
    int32_t v52 = self * b * 0x10;
    int32_t v61 = (int32_t)((uint32_t)((int32_t)((uint32_t)(((-1 < v52 + 7 ? v52 + 7 : v52 + 0xE) >> 3) + 3) >> 2) + 0x3F) >> 6);
    int32_t v62 = v46 - v61;
    if ((uint32_t)v62 < (uint32_t)i32(0x4D7D88)) call(f_00331DF0, 0x3607C4, 0x42A090 /* "tex: can't allocate %d pages for render target %s" */, v61, 0x429FB8 /* "<unknown>" */, v61);
    i32(0x4D7D80) = v62;
    call(f_003A5FD0, 0x3607DC, v26 + 0x4D84AC, 0, 0x20);
    i32(v26 + 0x4D84B0) = v62;
    return ret(v26 + 0x4D84AC);
}
DECOMP_PORT(003606C8, 0)

// TextureWrapSet
static void decomp_00360808(void) {
    const int32_t self = arg(0);
    return tail(f_003653C8, (int32_t)((uint32_t)i32(i32(self + 0x20) + 4) >> 5), 2, 1 << (u16(self + 0x18) & 0x1F));
}
DECOMP_PORT(00360808, kDiffNoResult)

// ChipTexturesStaticInit
static void decomp_00360828(void) {
    Frame frame(0x10);
    call(f_00119290, 0x36083C, 0x4D7D50);
    i32(0x4D7D4C) = 1;
    i32(0x4D7D48) = 4;
    i32(0x4D7D44) = 0x3FE0;
    return ret(0x3FE0);
}
DECOMP_PORT(00360828, 0)

// TextureRecordLink
static void decomp_00360870(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    i32(b + 4) = v1;
    i32(self) = b;
    return ret(v1);
}
DECOMP_PORT(00360870, kDiffNoResult)

// TextureRecordDelete
static void decomp_00360880(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00360DD0, 0x3608A4, 0x4D8490, self);
    call(f_0012FBC0, 0x3608B4, texture_pool::pool(), self);
    int32_t v21 = texture_pool::in_use() - 1;
    texture_pool::in_use() = v21;
    if (v21 == 0) {
        int32_t v22 = texture_pool::pool();
        if (v22 == 0) {
            texture_pool::pool() = 0;
        } else {
            v21 = call_at(i32(i32(v22 + 0x20) + 8), 0x3608E4, v22, 3);
            texture_pool::pool() = 0;
        }
    }
    return ret(v21);
}
DECOMP_PORT(00360880, kDiffNoResult)

// TextureRecordMake
static void decomp_00360900(void) {
    Frame frame(0x40);
    if (texture_pool::in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x360938, 0x24, 0x429C70 /* "drTexture::pool" */);
        texture_pool::pool() = call(f_0012FCF0, 0x36094C, v13, 0x429C70 /* "drTexture::pool" */, 0x190, 0xD00);
    }
    int32_t v24 = call(f_0012FBE0, 0x360960, texture_pool::pool());
    int32_t v28 = texture_pool::in_use();
    if (v24 != 0) texture_pool::in_use() = v28 + 1;
    call(f_003A5FD0, 0x360984, v24, 0, 0xD00);
    call(f_00360870, 0x360994, 0x4D8490, v24);
    i32(v24) = 0x429FB8 /* "<unknown>" */;
    return ret(v24);
}
DECOMP_PORT(00360900, 0)

// TextureRecordsAreUsed
static void decomp_003609C0(void) {
    int32_t v1 = texture_pool::pool();
    return ret(i32(v1 + 0x1C) != i32(v1 + 0x18));
}
DECOMP_PORT(003609C0, 0)

// StaticPagesClose
static void decomp_003609E0(void) {
    i32(0x3E582C) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(003609E0, kDiffNoResult)

// StaticPagesOpen
static void decomp_003609F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(0x4D7D60);
    int32_t v4 = i32(0x4D7D74);
    i32(0x3E582C) = 1;
    i32(self) = v3 * 0x100;
    int32_t v9 = (v4 - v3) * 0x100;
    i32(b) = v9;
    return ret(v9);
}
DECOMP_PORT(003609F0, kDiffNoResult)

// TargetPagesClose
static void decomp_00360A28(void) {
    i32(0x3E5830) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(00360A28, kDiffNoResult)

// TargetPagesOpen
static void decomp_00360A38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3E5830) = 1;
    i32(self) = i32(0x4D7D88) * 0x100;
    int32_t v10 = (i32(0x4D7D80) - i32(0x4D7D88)) * 0x100;
    i32(b) = v10;
    return ret(v10);
}
DECOMP_PORT(00360A38, kDiffNoResult)

// TexturePagesUsed
static void decomp_00360A70(void) {
    return ret((int32_t)((uint32_t)i32(0x4D7D44) >> 5));
}
DECOMP_PORT(00360A70, 0)

// RenderTargetPop
static void decomp_00360A80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v2 = i32(0x3E5828);
    i32(0x3E5828) = v2 - 1;
    int32_t v14 = v2 * 0x34 + 0x4D8464;
    if (self != v14 + 0x14) call(f_00331DF0, 0x360ACC, 0x42A0C8 /* "tex: stack order mismatch when freeing rendertarget (%p != %" */, self, v14 + 0x14, self);
    i32(0x4D7D80) = i32(v14 + 0x10);
    return ret(0x4D0000);
}
DECOMP_PORT(00360A80, kDiffNoResult)

// drDirtyTexture
static void decomp_00360AE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003AFE60, 0x360B00, 0);
    int32_t v10 = u8(self + 0xC);
    if (v10 != 0) {
        v10 = 1;
        if (i32(0x4D7D40) == 0) {
            i32(0x4D7D40) = v10;
            v10 = call(f_00331E48, 0x360B30, 0x42A010, 0x42A018 /* "drDirtyTexture: not supported for static textures!" */);
        }
    }
    return ret(v10);
}
DECOMP_PORT(00360AE8, kDiffNoResult)

// TextureRecordFree
static void decomp_00360B40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0035E6D0, 0x360B58);
    if (u8(self + 0xD) != 0) call(f_00360A80, 0x360B6C, i32(self + 0x20));
    call(f_00360DD0, 0x360B80, 0x4D8490, self);
    call(f_0012FBC0, 0x360B8C, texture_pool::pool(), self);
    int32_t v29 = texture_pool::in_use() - 1;
    texture_pool::in_use() = v29;
    if (v29 == 0) {
        int32_t v30 = texture_pool::pool();
        if (v30 == 0) {
            texture_pool::pool() = 0;
        } else {
            v29 = call_at(i32(i32(v30 + 0x20) + 8), 0x360BBC, v30, 3);
            texture_pool::pool() = 0;
        }
    }
    return ret(v29);
}
DECOMP_PORT(00360B40, 0)

// TextureBitsPerTexel
static void decomp_00360BD8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4;
    v4 = 2;
    if (self != 2) {
        if (self >= 3) {
            if (self == 8) {
                v4 = 0x14;
                return ret(v4);
            }
            if (self >= 9) {
                if (self == 0xFFFF) {
                    v4 = 0xFF;
                    return ret(v4);
                }
            } else if (self == 4) {
                v4 = 0x13;
                return ret(v4);
            }
        } else {
            if (self == 0) goto L360C64;
            v4 = 0;
            if (self == 1) return ret(v4);
        }
        call(f_00331DF0, 0x360C64, 0x429F58 /* "ps2_texel_format called with invalid format %d" */, self);
L360C64:
        v4 = 0;
    }
    return ret(v4);
}
DECOMP_PORT(00360BD8, 0)

// TexturePagesForget
static void decomp_00360C78(void) {
    i32(0x3E5820) = 0;
    i32(0x4D7D7C) = 1;
    return ret(0x3E0000);
}
DECOMP_PORT(00360C78, kDiffNoResult)

// ChipTexturesUnusedNothing1
static void decomp_00360C90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00360C90, 0)

// TextureRecordPoolEnd
static void decomp_00360C98(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3E0000;
    int32_t v6 = texture_pool::pool();
    texture_pool::in_use() = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x360CC8, v6, 3);
    texture_pool::pool() = 0;
    return ret(v2);
}
DECOMP_PORT(00360C98, 0)

// TextureRecordPoolFree
static void decomp_00360CE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x360CFC, texture_pool::pool(), self);
    int32_t v13 = texture_pool::in_use() - 1;
    texture_pool::in_use() = v13;
    if (v13 == 0) {
        int32_t v14 = texture_pool::pool();
        if (v14 == 0) {
            texture_pool::pool() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x360D2C, v14, 3);
            texture_pool::pool() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00360CE0, 0)

// TextureRecordPoolNew
static void decomp_00360D40(void) {
    Frame frame(0x40);
    if (texture_pool::in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x360D78, 0x24, 0x429C70 /* "drTexture::pool" */);
        texture_pool::pool() = call(f_0012FCF0, 0x360D8C, v13, 0x429C70 /* "drTexture::pool" */, 0x190, 0xD00);
    }
    int32_t v24 = call(f_0012FBE0, 0x360DA0, texture_pool::pool());
    int32_t v28 = texture_pool::in_use();
    if (v24 != 0) texture_pool::in_use() = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(00360D40, 0)

// TextureRecordUnlink
static void decomp_00360DD0(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    if (v1 != 0) {
        v2 = i32(v1 + 4);
        if (v1 == b) {
            i32(self) = v2;
            return ret(v2);
        }
        for (;;) {
            if (v2 == 0) break;
            if (v2 == b) {
                v2 = i32(b + 4);
                i32(v1 + 4) = v2;
                break;
            }
            v1 = v2;
            v2 = i32(v1 + 4);
        }
    }
    return ret(v2);
}
DECOMP_PORT(00360DD0, kDiffNoResult)
