// Textures from the order of the graphics memory to rows and back.
// Called by: texture_effects, canvas.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_00331DF0(void), f_00359540(void), f_00359998(void), f_00359B98(void), f_00359DA8(void), f_00359E48(void);
void f_00359F00(void);
}

using namespace decomp_lang;

// ImageReadTurnedColour
static void decomp_003594E8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v9 = call(f_00359540, 0x3594FC, self, b, c, d);
    return ret(call(f_00359F00, 0x359530, i32((((v9 & 8) * 2) | ((v9 & 0x10) >> 1) | (v9 & -25)) * 4 + i32(self + 0x18))));
}
DECOMP_PORT(003594E8, 0)

// ImageReadPoint8
static void decomp_00359540(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v85;
    int32_t v31;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v62;
    int32_t v16 = i32(self) >> (d & 0x1F);
    int32_t v17 = u8(self + 0xC) & 0xF7;
    int32_t v19 = i32(self + 4) >> (d & 0x1F);
    int32_t v21 = 0;
    if (v16 >= 0x20) v21 = v19 >= 0x20;
    if (v17 != 0) {
        if (v17 != 1) {
            call(f_00331DF0, 0x3596BC, 0x4296D0 /* "Unsupported texture format: %d" */, v17, v16, v19, b, c, v16);
            v85 = 0;
            return ret(v85);
        }
        if (v21 == 0) {
            int32_t v68 = c * v16 + b;
            i32(frame.sp + 8) = (-1 < v68 ? v68 : v68 + 3) >> 2;
            i32(frame.sp + 0xC) = b - ((-1 < b ? b : b + 3) >> 2) * 4;
            v62 = d * 4;
        } else {
            call(f_00359DA8, 0x359638, b, c, v16, kKeep, frame.sp + 8, frame.sp + 0xC);
            v62 = d * 4;
        }
        v50 = i32(self + v62 + 0x1C);
        v51 = i32(frame.sp + 8) * 4;
        v52 = i32(frame.sp + 0xC) * 8;
        v53 = 0xFF;
    } else {
        if (v21 == 0) {
            int32_t v37 = c * v16 + b;
            i32(frame.sp) = (-1 < v37 ? v37 : v37 + 7) >> 3;
            i32(frame.sp + 4) = b - ((-1 < b ? b : b + 7) >> 3) * 8;
            v31 = d * 4;
        } else {
            call(f_00359E48, 0x3595B0, b, c, v16, v19, frame.sp, frame.sp + 4);
            v31 = d * 4;
        }
        v50 = i32(self + v31 + 0x1C);
        v51 = i32(frame.sp) * 4;
        v52 = i32(frame.sp + 4) * 4;
        v53 = 0xF;
    }
    v85 = (int32_t)((uint32_t)(i32(v50 + v51) & (v53 << (v52 & 0x1F))) >> (v52 & 0x1F));
    return ret(v85);
}
DECOMP_PORT(00359540, 0)

// ImageFormatMissing
static void decomp_003596D8(void) {
    const int32_t self = arg(0);
    return tail(f_00331DF0, 0x4296D0 /* "Unsupported texture format: %d" */, u8(self + 0xC) & 0xF7);
}
DECOMP_PORT(003596D8, 0)

// ImageReadPointColour
static void decomp_003596F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v65;
    int32_t v90;
    int32_t v34;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v19 = i32(self) >> (d & 0x1F);
    int32_t v20 = u8(self + 0xC) & 0xF7;
    int32_t v22 = i32(self + 4) >> (d & 0x1F);
    int32_t v24 = 0;
    if (v19 >= 0x20) v24 = v22 >= 0x20;
    if (v20 != 0) {
        if (v20 != 1) {
            v90 = call(f_00331DF0, 0x359880, 0x4296D0 /* "Unsupported texture format: %d" */, v20, v19, v22, e, b, c, v19);
            return ret(v90);
        }
        if (v24 == 0) {
            int32_t v71 = c * v19 + b;
            i32(frame.sp + 8) = (-1 < v71 ? v71 : v71 + 3) >> 2;
            i32(frame.sp + 0xC) = b - ((-1 < b ? b : b + 3) >> 2) * 4;
            v65 = d * 4;
        } else {
            call(f_00359DA8, 0x3597F0, b, c, v19, kKeep, frame.sp + 8, frame.sp + 0xC);
            v65 = d * 4;
        }
        v53 = i32(self + v65 + 0x1C);
        v54 = i32(frame.sp + 8) * 4;
        v55 = i32(frame.sp + 0xC) * 8;
        v56 = 0xFF;
    } else {
        if (v24 == 0) {
            int32_t v40 = c * v19 + b;
            i32(frame.sp) = (-1 < v40 ? v40 : v40 + 7) >> 3;
            i32(frame.sp + 4) = b - ((-1 < b ? b : b + 7) >> 3) * 8;
            v34 = d * 4;
        } else {
            call(f_00359E48, 0x359768, b, c, v19, v22, frame.sp, frame.sp + 4);
            v34 = d * 4;
        }
        v53 = i32(self + v34 + 0x1C);
        v54 = i32(frame.sp) * 4;
        v55 = i32(frame.sp + 4) * 4;
        v56 = 0xF;
    }
    int32_t v84 = v53 + v54;
    v90 = (i32(v84) & ~(v56 << (v55 & 0x1F))) | (e << (v55 & 0x1F));
    i32(v84) = v90;
    return ret(v90);
}
DECOMP_PORT(003596F0, kDiffNoResult)

// ImageUnswizzleOnly8
static void decomp_00359898(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v3 = c & 0xFF;
    if (v3 != 1) call(f_00331DF0, 0x3598D8, 0x4296F0 /* "deswiz: can only deswizzle 8-bit PS2 textures" */, b, v3, d, e);
    return tail(frame, f_00359998, self, b, d, e);
}
DECOMP_PORT(00359898, kDiffNoResult)

// ImageSwizzleOnly8
static void decomp_00359908(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v3 = c & 0xFF;
    if (v3 != 1) call(f_00331DF0, 0x359948, 0x429720 /* "deswiz: can only swizzle 8-bit PS2 textures" */, b, v3, d, e);
    return tail(frame, f_00359B98, self, b, d, e);
}
DECOMP_PORT(00359908, kDiffNoResult)

// ImageDecode16Missing
static void decomp_00359978(void) {
    return tail(f_00331DF0, 0x429750 /* "PSMCT16 decoding is not implemented" */);
}
DECOMP_PORT(00359978, 0)

// ImageDecode32Missing
static void decomp_00359988(void) {
    return tail(f_00331DF0, 0x429778 /* "PSMCT32 decoding is not implemented" */);
}
DECOMP_PORT(00359988, 0)

// Eight bits a pixel, as the graphics memory keeps them: 4 rows of 16 pixels lie in two lines of 32 bytes, every other
// such block with its halves swapped. Where pixel (x, y) of a block is: line y & 1, this byte of it.
static int32_t place_in_line(int32_t x, int32_t y, int32_t block) {
    const int32_t odd_column = x >> 3, half = (y >> 1) ^ (block & 1);
    return ((x & 7) * 4 + odd_column * 2 + (y >> 1) + half * 16) & 31;
}
// In or out of that order: (to, from, width, height). First every even block of rows, then the odd ones.
static void reorder(bool into_memory) {
    const int32_t to = arg(0), from = arg(1), width = arg(2), height = arg(3);
    const int32_t columns = width / 16, blocks = height / 4, block_size = columns * 64;
    for (int32_t parity = 0; parity < 2; ++parity)
        for (int32_t block = parity; block < blocks; block += 2)
            for (int32_t column = 0; column < columns; ++column) {
                const int32_t lines = (into_memory ? to : from) + block * block_size + column * 32;
                const int32_t rows = (into_memory ? from : to) + block * block_size + column * 16;
                R128 line[4], row[4];
                for (int32_t i = 0; i < 4; ++i) {
                    if (into_memory) row[i] = q128(rows + i * width);
                    else line[i] = q128(lines + (i >> 1) * width * 2 + (i & 1) * 16);
                }
                for (int32_t y = 0; y < 4; ++y)
                    for (int32_t x = 0; x < 16; ++x) {
                        const int32_t at = place_in_line(x, y, block);
                        uint8_t &there = line[(y & 1) * 2 + (at >> 4)].ub[at & 15], &here = row[y].ub[x];
                        if (into_memory) there = here;
                        else here = there;
                    }
                for (int32_t i = 0; i < 4; ++i) {
                    if (into_memory) q128(lines + (i >> 1) * width * 2 + (i & 1) * 16) = line[i];
                    else q128(rows + i * width) = row[i];
                }
            }
}
// TextureRowsFromMemory
static void decomp_00359998(void) {
    reorder(false);
    return ret(0);
}
DECOMP_PORT(00359998, kDiffNoResult)

// TextureRowsIntoMemory
static void decomp_00359B98(void) {
    reorder(true);
    return ret(0);
}
DECOMP_PORT(00359B98, kDiffNoResult)

// TextureConvertStaticInit
static void decomp_00359D88(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x359D9C, 0x4D6F18));
}
DECOMP_PORT(00359D88, 0)

// SwizzlePlace8
static void decomp_00359DA8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v4 = b & 2;
    int32_t v10 = c >> 4;
    int32_t v42 = ((self & 0x70) >> 1) + (b & 0x30) * 4 * v10 + (b & 1) * 8 * v10;
    i32(e) = (b & 0x1C0) * 0x20 * ((c + 0x7F) >> 7) + ((self & 3) | ((self & 4) ^ (b & 4) ^ (v4 * 2))) + (((self & 0x180) >> 1) + (b & 0xC) * 4 * v10) + v42;
    i32(f) = (v4 >> 1) | ((self & 8) >> 2);
    return ret(v42);
}
DECOMP_PORT(00359DA8, kDiffNoResult)

// SwizzlePlace4
static void decomp_00359E48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v1 = d >> 4;
    int32_t v7 = (c + 0x7F) >> 7;
    int32_t v13 = (7 >= v1 ? v1 : 8) * v7;
    int32_t v21 = b & 2;
    int32_t v47 = ((self & 0x180) >> 1) + (b & 0xC) * 4 * v13;
    i32(e) = (b & 0x180) * 0x10 * v7 + ((self & 3) | ((self & 4) ^ (b & 4) ^ (v21 * 2))) + v47 + (((b & 0x70) >> 1) + (self & 0x60) * 2 * v13 + (b & 1) * 8 * v13);
    i32(f) = (v21 >> 1) | ((self & 0x18) >> 2);
    return ret(v47);
}
DECOMP_PORT(00359E48, kDiffNoResult)

// ColourFullAlpha
static void decomp_00359F00(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    i32(frame.sp) = self;
    if ((uint32_t)u8(frame.sp + 3) < (uint32_t)0x41) {
        v8 = u8(frame.sp + 3) * 2;
    } else {
        v8 = u8(frame.sp + 3) * 2 - 1;
    }
    return ret(((v8 & 0xFF) << 0x18) | u8(frame.sp + 2) | ((u8(frame.sp + 1) * 0x100) | (u8(frame.sp) << 0x10)));
}
DECOMP_PORT(00359F00, 0)
