// Pictures packed like movie frames.
// Files: IpuImage.tex.
// Names it looks up (settings, widgets, parts): stex.
// Memory it takes, bytes: "IPU Buffer Set" 1512256.
// State: 0x4D2D48.
// Called by: images.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E7D0(void), f_0012E870(void), f_0034A1D0(void), f_00355270(void), f_00355A68(void);
void f_00355DA8(void), f_00355E20(void), f_00355E90(void), f_00355ED0(void), f_00355F60(void), f_00355FA0(void), f_00356268(void);
void f_00356290(void), f_003562C8(void), f_003562F8(void), f_00356328(void), f_00356378(void), f_0039B490(void), f_0039B570(void);
void f_003A5E1C(void), f_003A5FD0(void), f_003AFE60(void);
}

using namespace decomp_lang;

// MoviePictureStart
static void decomp_003557D8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v133;
    int32_t v31;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t v48;
    int32_t v75;
    int32_t v110;
    int32_t v125;
    int32_t v127;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = d;
    i32(frame.sp + 0xC) = e + 0x10;
    i32(frame.sp + 8) = f;
    v31 = call(f_0012E7D0, 0x35584C, e + 0x10, 0x4294A0 /* "IPU Image Temporary Data" */);
    i32(frame.sp + 0x10) = v31;
    call(f_003A5E1C, 0x355864, v31 + 0x10, b, e);
    v41 = i32(frame.sp + 4);
    v43 = i32(frame.sp + 4);
    v44 = 0x2D0 - c;
    v48 = 0x1E0 - v41;
    i32(0x4D2D48) = call(f_0012E870, 0x3558CC, 0x171340, 0x4294C0 /* "IPU Buffer Set" */);
    call(f_0039B570, 0x3558D8);
    v75 = i32(0x4D2D48);
    call(f_00355F60, 0x3558FC, v75, v75 + 0x1FB40, (v44 + (int32_t)((uint32_t)v44 >> 0x1F)) >> 1, (v48 + (int32_t)((uint32_t)v48 >> 0x1F)) >> 1, c, i32(frame.sp + 4));
    call(f_00355ED0, 0x355918, i32(0x4D2D48) + 0x1FB00, v31 + 0x10, i32(frame.sp + 0xC));
    i32(0x10002010) = 0x40000000;
    call(f_0039B490, 0x35592C, 0);
    i32(0x10002000) = 0;
    call(f_0039B490, 0x35593C, 0);
    call(f_00355E90, 0x35594C, i32(0x4D2D48) + 0x1FB00);
    v110 = call(f_00355DA8, 0x355954);
    i32(0x10002010) = (v110 & -5) << 0x10;
    i32(0x10002000) = (((int32_t)((uint32_t)v110 >> 2) & 1) << 0x18) | 0x10010000;
    v125 = ((-1 < c ? c : c + 0xF) >> 4) * ((-1 < v41 ? v43 : v43 + 0xF) >> 4);
    v127 = i32(0x4D2D48) + 0x1FB40;
    if (v125 != 0) {
        for (;;) {
            v133 = (uint32_t)v125 < (uint32_t)0x400 ? v125 : 0x3FF;
            call(f_00355E20, 0x3559B8, v127, v133);
            v125 -= v133;
            for (;;) {
                if (((int32_t)((uint32_t)i32(0x1000B000) >> 8) & 1) == 0) {
                    v127 += v133 * 0x400;
                    if (v125 != 0) break;
                    goto L3559E4;
                }
            }
        }
    }
L3559E4:
    call(f_0039B490, 0x3559F0, 0);
    call(f_0012DC30, 0x3559F8, i32(frame.sp + 0x10));
    call(f_00355A68, 0x355A20, i32(frame.sp), i32(0x4D2D48) + 0x1FB40, c, i32(frame.sp + 4), i32(frame.sp + 8));
    call(f_0012DC30, 0x355A2C, i32(0x4D2D48));
    i32(0x4D2D48) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(003557D8, kDiffNoResult)

// MoviePictureMakeTextures
static void decomp_00355A68(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t j;
    int32_t v65;
    int32_t v66;
    int32_t v70;
    int32_t v73;
    int32_t v79;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t v24;
    int32_t i;
    int32_t v26;
    int32_t v96;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v166;
    int32_t v169;
    int32_t v109;
    int32_t v111;
    int32_t v48;
    int32_t v50;
    int32_t v116;
    int32_t v124;
    i32(frame.sp) = self;
    if (d < c) {
        v24 = c;
    } else {
        v24 = quotient(d, e);
    }
    i = 0;
    v26 = call(f_0034A1D0, 0x355ACC, v24);
    v35 = 0;
    v36 = -1 < c ? c : c + 0xF;
    v37 = v36 >> 4;
    i32(frame.sp + 4) = (-1 < quotient(d, e) ? quotient(d, e) : quotient(d, e) + 0xF) >> 4;
    if (e > 0) {
        for (;;) {
            v48 = v26 * v26 * 4;
            v50 = call(f_0012E7D0, 0x355B20, v48 + 0x80, 0x4294D0 /* "stex" */);
            call(f_003A5FD0, 0x355B34, v50, 0, 0x80);
            i32(v50 + 0xC) = 1;
            j = 0;
            i8(v50 + 0x10) = 0xB;
            i8(v50 + 0x12) = 3;
            i32(v50 + 4) = v26;
            i32(v50 + 8) = v26;
            i8(v50 + 0x11) = 0;
            i8(v50 + 0x13) = 0;
            i8(v50 + 0x15) = 0;
            i32(v50 + 0x20) = v50 + 0x80;
            if (v48 <= 0) {
                v65 = v35 * 4;
                v66 = v50 + 4;
                ++v35;
                v73 = i32(frame.sp + 4);
            } else {
                v65 = v35 * 4;
                v66 = v50 + 4;
                ++v35;
                for (;;) {
                    v70 = v50 + j + 0x80;
                    ++j;
                    i8(v70) = 0;
                    if (j >= v26 * v26 * 4) {
                        v73 = i32(frame.sp + 4);
                        break;
                    }
                }
            }
            v79 = v73 * v37 * v35;
            i32(v50 + 0x20) = v50 + 0x80;
            if (i < v79) {
                v83 = quotient(i, v37);
                v84 = modulo(i, v37);
                for (;;) {
                    v85 = i * 0x400;
                    ++i;
                    v86 = b + v85;
                    v87 = 0;
                    v96 = (v26 * (v83 * 0x10) + v84 * 0x10) * 4;
                    for (;;) {
                        v109 = (-1 < v87 ? v87 : v87 + 0xF) >> 4;
                        v111 = (-1 < v87 + 1 ? v87 + 1 : v87 + 0x10) >> 4;
                        v116 = (-1 < v87 + 2 ? v87 + 2 : v87 + 0x11) >> 4;
                        v124 = (-1 < v87 + 3 ? v87 + 3 : v87 + 0x12) >> 4;
                        i32(v96 + (v87 - v109 * 0x10 + v109 * v26) * 4 + v50 + 0x80) = i32(v86);
                        i32(v96 + (v87 + 1 - v111 * 0x10 + v111 * v26) * 4 + v50 + 0x80) = i32(v86 + 4);
                        i32(v96 + (v87 + 2 - v116 * 0x10 + v116 * v26) * 4 + v50 + 0x80) = i32(v86 + 8);
                        i32(v96 + (v87 + 3 - v124 * 0x10 + v124 * v26) * 4 + v50 + 0x80) = i32(v86 + 0xC);
                        v87 += 4;
                        v86 += 0x10;
                        if (v87 >= 0x100) {
                            if (i >= v79) goto L355D20;
                            v83 = quotient(i, v37);
                            v84 = modulo(i, v37);
                            break;
                        }
                    }
                }
            }
L355D20:
            v166 = call(f_00355270, 0x355D3C, 0x429538 /* "IpuImage.tex" */, v66);
            v169 = i32(frame.sp);
            i32(v50) = v166;
            v36 = v35 < e;
            i32(v65 + v169) = v50;
            if (v36 == 0) break;
        }
    }
    return ret(v36);
}
DECOMP_PORT(00355A68, kDiffNoResult)

// MovieImagesStaticInit
static void decomp_00355D88(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x355D9C, 0x4D2D50));
}
DECOMP_PORT(00355D88, 0)

// MovieUnitReset
static void decomp_00355DA8(void) {
    Frame frame(0x30);
    i32(0x10002000) = 0x40000000;
    call(f_0039B490, 0x355DD4, 0);
    int32_t v13 = i32(0x10002000);
    call(f_0039B490, 0x355DE4, 0);
    i32(0x10002000) = 0x40000008;
    call(f_0039B490, 0x355E04, 0);
    return ret((int32_t)((uint32_t)v13 >> 0x18));
}
DECOMP_PORT(00355DA8, 0)

// MovieUnitReceive
static void decomp_00355E20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003AFE60, 0x355E40, 0);
    i32(0x1000B010) = self & 0xFFFFFFF;
    i32(0x1000B020) = b * 0x40;
    i32(0x1000B000) = 0x100;
    return ret(0x1000B000);
}
DECOMP_PORT(00355E20, kDiffNoResult)

// MovieUnitSend
static void decomp_00355E90(void) {
    const int32_t self = arg(0);
    i32(0x1000B430) = self & 0xFFFFFFF;
    i32(0x1000B420) = 0;
    i32(0x1000B400) = 0x105;
    return ret(0x1000B400);
}
DECOMP_PORT(00355E90, kDiffNoResult)

// ChainTagWrite
static void decomp_00355ED0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v2 = 0xFFFFFFF;
    int32_t v4 = c;
    int32_t v8 = b & 0xFFFFFFF;
    int32_t v9 = (self & 0xFFFFFFF) | 0x20000000;
    if (v4 > 0) {
        for (;;) {
            int32_t v16 = 0xFFFF0 >= v4 ? v4 : 0xFFFF0;
            v4 -= v16;
            v2 = ((uint64_t)(int64_t)(uint64_t)((int64_t)((-1 < v16 + 0xF ? v16 + 0xF : v16 + 0x1E) >> 4) << 0x20) >> 0x20);
            uint64_t v28 = (uint64_t)((int64_t)v8 << 0x20) | (uint64_t)((int64_t)(v4 != 0 ? 3 : 0) << 0x1C) | v2;
            v8 += v16;
            u64(v9) = v28;
            v9 += 0x10;
            if (v4 <= 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(00355ED0, kDiffNoResult)

// PictureUploadWait
static void decomp_00355F60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    return tail(f_00355FA0, self, b, 0x400, c, d, e, f);
}
DECOMP_PORT(00355F60, kDiffNoResult)

// PictureUploadPlain
static void decomp_00355F80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    return tail(f_00355FA0, self, b, 0, c, d, e, f);
}
DECOMP_PORT(00355F80, 0)

// PictureUpload
static void decomp_00355FA0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v138;
    int32_t v71;
    int32_t v12 = (self & 0xFFFFFFF) | 0x20000000;
    i32(frame.sp) = c;
    int32_t v15 = b;
    i32(frame.sp + 4) = d;
    int32_t v18 = f >> 4;
    i32(frame.sp + 8) = e;
    i32(frame.sp + 0xC) = g >> 4;
    int32_t v35 = 0;
    call(f_00356378, 0x356024, v12, 0, 0, 0, 1, 0, 3);
    call(f_00356328, 0x356048, v12 + 0x10, 0xE, 1, 0, 0, 0, 0, 2);
    call(f_003562F8, 0x356060, v12 + 0x20, 0, 0xC, 0);
    int32_t v62 = v12 + 0x40;
    call(f_00356290, 0x356078, v12 + 0x30, 0x10, 0x10);
    int32_t v67 = v62 + 0x10;
    if (i32(frame.sp + 0xC) > 0) {
        for (;;) {
            int32_t i = 0;
            if (v18 <= 0) {
                v71 = v35 + 1;
                v138 = i32(frame.sp + 0xC);
            } else {
                int32_t v70 = v35 * 0x10;
                v71 = v35 + 1;
                i32(frame.sp + 0x10) = i32(frame.sp + 0xC) - 1;
                for (;;) {
                    int32_t v74 = 0;
                    if (v35 == i32(frame.sp + 0x10)) v74 = i == v18 - 1;
                    int32_t v77 = v62;
                    v62 = v67 + 0x50;
                    call(f_00356378, 0x3560E4, v77, 0, 0, 0, 1, 0, 4);
                    call(f_00356328, 0x356108, v67, 0xE, 1, 0, 0, 0, 0, 2);
                    int32_t v99 = i * 0x10;
                    ++i;
                    call(f_003562C8, 0x35612C, v67 + 0x10, 0, i32(frame.sp + 4) + v99, i32(frame.sp + 8) + v70);
                    call(f_00356268, 0x356138, v67 + 0x20, 0);
                    call(f_00356328, 0x35615C, v67 + 0x30, 0, 0, 2, 0, 0, v74, 0x40);
                    int32_t v128 = v15 & 0xFFFFFFF;
                    v15 += i32(frame.sp);
                    call(f_00356378, 0x35618C, v67 + 0x40, 0, v128, 0, 3, 0, 0x40);
                    v67 += 0x60;
                    if (i >= v18) {
                        v138 = i32(frame.sp + 0xC);
                        break;
                    }
                }
            }
            v35 = v71;
            if (v35 >= v138) break;
        }
    }
    return ret(call(f_00356378, 0x3561D8, v62, 0, 0, 0, 7, 0, 0));
}
DECOMP_PORT(00355FA0, 0)

// MovieImagesStaticInit2
static void decomp_00356208(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x35621C, 0x4D2D58));
}
DECOMP_PORT(00356208, 0)

// PictureUploadChain
static void decomp_00356228(void) {
    const int32_t self = arg(0);
    i32(0x1000A030) = self & 0xFFFFFFF;
    i32(0x1000A020) = 0;
    i32(0x1000A000) = 0x105;
    return ret(0x1000A000);
}
DECOMP_PORT(00356228, 0)

// ChipUploadEnd
static void decomp_00356268(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 8) = 0x53;
    i32(self + 0xC) = 0;
    i32(self) = (int32_t)((uint64_t)(int64_t)(uint64_t)((int64_t)b << 0x20) >> 0x20);
    i32(self + 4) = 0;
    return ret(0x53);
}
DECOMP_PORT(00356268, kDiffNoResult)

// ChipUploadDirection
static void decomp_00356290(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v4 = ((uint64_t)(int64_t)(uint64_t)((int64_t)b << 0x20) >> 0x20);
    i32(self + 8) = 0x52;
    i32(self) = (int32_t)v4;
    i32(self + 4) = (uint64_t)((int64_t)((uint64_t)((int64_t)c << 0x20) | v4) >> 0x20);
    i32(self + 0xC) = 0;
    return ret(0x52);
}
DECOMP_PORT(00356290, kDiffNoResult)

// ChipUploadPlace
static void decomp_003562C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self + 8) = 0x51;
    i32(self + 4) = (uint64_t)((int64_t)((uint64_t)((int64_t)b << 0x3B) | (uint64_t)((int64_t)d << 0x30) | (uint64_t)((int64_t)c << 0x20)) >> 0x20);
    i32(self + 0xC) = 0;
    i32(self) = 0;
    return ret(0x51);
}
DECOMP_PORT(003562C8, kDiffNoResult)

// ChipUploadTarget
static void decomp_003562F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self + 8) = 0x50;
    i32(self + 4) = (uint64_t)((int64_t)((uint64_t)((int64_t)d << 0x38) | (uint64_t)((int64_t)c << 0x30) | (uint64_t)((int64_t)b << 0x20)) >> 0x20);
    i32(self + 0xC) = 0;
    i32(self) = 0;
    return ret(0x50);
}
DECOMP_PORT(003562F8, kDiffNoResult)

// ChipUploadTag
static void decomp_00356328(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v20 = (int32_t)(b & ((uint64_t)(int64_t)(int32_t)0xFFFF0000u >> 0x20));
    i32(self) = (g << 0xF) | h;
    i32(self + 0xC) = (uint64_t)((int64_t)b >> 0x20);
    i32(self + 4) = (f << 0xE) | (c << 0x1C) | ((d << 0x1A) | (e << 0xF));
    i32(self + 8) = v20;
    return ret(v20);
}
DECOMP_PORT(00356328, kDiffNoResult)

// ChipTagWrite
static void decomp_00356378(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    u64(self) = (uint64_t)((int64_t)b << 0x3F) | ((uint64_t)(int64_t)(uint64_t)((int64_t)g << 0x20) >> 0x20) | (((uint64_t)(int64_t)(uint64_t)((int64_t)e << 0x20) >> 4) | ((uint64_t)(int64_t)(uint64_t)((int64_t)d << 0x20) >> 1)) | ((uint64_t)((int64_t)(c & -16) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)f << 0x20) >> 6));
    return ret(-16);
}
DECOMP_PORT(00356378, 0)
