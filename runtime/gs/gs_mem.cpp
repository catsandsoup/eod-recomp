// gs_mem.cpp - GS local memory layouts (block/column tables as documented
// for the GS; identical to those used by other GS implementations).
#include "gs_mem.h"
#include "gs_swizzle.h"

#include <cstring>

#include <cstdlib>

namespace gs {

uint8_t *vram;

namespace {

const uint8_t blockTable32[4][8] = {
    {0, 1, 4, 5, 16, 17, 20, 21},
    {2, 3, 6, 7, 18, 19, 22, 23},
    {8, 9, 12, 13, 24, 25, 28, 29},
    {10, 11, 14, 15, 26, 27, 30, 31},
};

const uint8_t blockTable32Z[4][8] = {
    {24, 25, 28, 29, 8, 9, 12, 13},
    {26, 27, 30, 31, 10, 11, 14, 15},
    {16, 17, 20, 21, 0, 1, 4, 5},
    {18, 19, 22, 23, 2, 3, 6, 7},
};

const uint8_t blockTable16[8][4] = {
    {0, 2, 8, 10},   {1, 3, 9, 11},   {4, 6, 12, 14},  {5, 7, 13, 15},
    {16, 18, 24, 26}, {17, 19, 25, 27}, {20, 22, 28, 30}, {21, 23, 29, 31},
};

const uint8_t blockTable16S[8][4] = {
    {0, 2, 16, 18},  {1, 3, 17, 19},  {8, 10, 24, 26}, {9, 11, 25, 27},
    {4, 6, 20, 22},  {5, 7, 21, 23},  {12, 14, 28, 30}, {13, 15, 29, 31},
};

const uint8_t blockTable16Z[8][4] = {
    {24, 26, 16, 18}, {25, 27, 17, 19}, {28, 30, 20, 22}, {29, 31, 21, 23},
    {8, 10, 0, 2},    {9, 11, 1, 3},    {12, 14, 4, 6},   {13, 15, 5, 7},
};

const uint8_t blockTable16SZ[8][4] = {
    {24, 26, 8, 10}, {25, 27, 9, 11}, {16, 18, 0, 2},  {17, 19, 1, 3},
    {28, 30, 12, 14}, {29, 31, 13, 15}, {20, 22, 4, 6}, {21, 23, 5, 7},
};

const uint8_t blockTable8[4][8] = {
    {0, 1, 4, 5, 16, 17, 20, 21},
    {2, 3, 6, 7, 18, 19, 22, 23},
    {8, 9, 12, 13, 24, 25, 28, 29},
    {10, 11, 14, 15, 26, 27, 30, 31},
};

const uint8_t blockTable4[8][4] = {
    {0, 2, 8, 10},   {1, 3, 9, 11},   {4, 6, 12, 14},  {5, 7, 13, 15},
    {16, 18, 24, 26}, {17, 19, 25, 27}, {20, 22, 28, 30}, {21, 23, 29, 31},
};

const uint8_t columnTable32[8][8] = {
    {0, 1, 4, 5, 8, 9, 12, 13},       {2, 3, 6, 7, 10, 11, 14, 15},
    {16, 17, 20, 21, 24, 25, 28, 29}, {18, 19, 22, 23, 26, 27, 30, 31},
    {32, 33, 36, 37, 40, 41, 44, 45}, {34, 35, 38, 39, 42, 43, 46, 47},
    {48, 49, 52, 53, 56, 57, 60, 61}, {50, 51, 54, 55, 58, 59, 62, 63},
};

const uint8_t columnTable16[8][16] = {
    {0, 2, 8, 10, 16, 18, 24, 26, 1, 3, 9, 11, 17, 19, 25, 27},
    {4, 6, 12, 14, 20, 22, 28, 30, 5, 7, 13, 15, 21, 23, 29, 31},
    {32, 34, 40, 42, 48, 50, 56, 58, 33, 35, 41, 43, 49, 51, 57, 59},
    {36, 38, 44, 46, 52, 54, 60, 62, 37, 39, 45, 47, 53, 55, 61, 63},
    {64, 66, 72, 74, 80, 82, 88, 90, 65, 67, 73, 75, 81, 83, 89, 91},
    {68, 70, 76, 78, 84, 86, 92, 94, 69, 71, 77, 79, 85, 87, 93, 95},
    {96, 98, 104, 106, 112, 114, 120, 122, 97, 99, 105, 107, 113, 115, 121, 123},
    {100, 102, 108, 110, 116, 118, 124, 126, 101, 103, 109, 111, 117, 119, 125, 127},
};

const uint8_t columnTable8[16][16] = {
    {0, 4, 16, 20, 32, 36, 48, 52, 2, 6, 18, 22, 34, 38, 50, 54},
    {8, 12, 24, 28, 40, 44, 56, 60, 10, 14, 26, 30, 42, 46, 58, 62},
    {33, 37, 49, 53, 1, 5, 17, 21, 35, 39, 51, 55, 3, 7, 19, 23},
    {41, 45, 57, 61, 9, 13, 25, 29, 43, 47, 59, 63, 11, 15, 27, 31},
    {96, 100, 112, 116, 64, 68, 80, 84, 98, 102, 114, 118, 66, 70, 82, 86},
    {104, 108, 120, 124, 72, 76, 88, 92, 106, 110, 122, 126, 74, 78, 90, 94},
    {65, 69, 81, 85, 97, 101, 113, 117, 67, 71, 83, 87, 99, 103, 115, 119},
    {73, 77, 89, 93, 105, 109, 121, 125, 75, 79, 91, 95, 107, 111, 123, 127},
    {128, 132, 144, 148, 160, 164, 176, 180, 130, 134, 146, 150, 162, 166, 178, 182},
    {136, 140, 152, 156, 168, 172, 184, 188, 138, 142, 154, 158, 170, 174, 186, 190},
    {161, 165, 177, 181, 129, 133, 145, 149, 163, 167, 179, 183, 131, 135, 147, 151},
    {169, 173, 185, 189, 137, 141, 153, 157, 171, 175, 187, 191, 139, 143, 155, 159},
    {224, 228, 240, 244, 192, 196, 208, 212, 226, 230, 242, 246, 194, 198, 210, 214},
    {232, 236, 248, 252, 200, 204, 216, 220, 234, 238, 250, 254, 202, 206, 218, 222},
    {193, 197, 209, 213, 225, 229, 241, 245, 195, 199, 211, 215, 227, 231, 243, 247},
    {201, 205, 217, 221, 233, 237, 249, 253, 203, 207, 219, 223, 235, 239, 251, 255},
};

const uint16_t columnTable4[16][32] = {
    {0, 8, 32, 40, 64, 72, 96, 104, 2, 10, 34, 42, 66, 74, 98, 106,
     4, 12, 36, 44, 68, 76, 100, 108, 6, 14, 38, 46, 70, 78, 102, 110},
    {16, 24, 48, 56, 80, 88, 112, 120, 18, 26, 50, 58, 82, 90, 114, 122,
     20, 28, 52, 60, 84, 92, 116, 124, 22, 30, 54, 62, 86, 94, 118, 126},
    {65, 73, 97, 105, 1, 9, 33, 41, 67, 75, 99, 107, 3, 11, 35, 43,
     69, 77, 101, 109, 5, 13, 37, 45, 71, 79, 103, 111, 7, 15, 39, 47},
    {81, 89, 113, 121, 17, 25, 49, 57, 83, 91, 115, 123, 19, 27, 51, 59,
     85, 93, 117, 125, 21, 29, 53, 61, 87, 95, 119, 127, 23, 31, 55, 63},
    {192, 200, 224, 232, 128, 136, 160, 168, 194, 202, 226, 234, 130, 138, 162, 170,
     196, 204, 228, 236, 132, 140, 164, 172, 198, 206, 230, 238, 134, 142, 166, 174},
    {208, 216, 240, 248, 144, 152, 176, 184, 210, 218, 242, 250, 146, 154, 178, 186,
     212, 220, 244, 252, 148, 156, 180, 188, 214, 222, 246, 254, 150, 158, 182, 190},
    {129, 137, 161, 169, 193, 201, 225, 233, 131, 139, 163, 171, 195, 203, 227, 235,
     133, 141, 165, 173, 197, 205, 229, 237, 135, 143, 167, 175, 199, 207, 231, 239},
    {145, 153, 177, 185, 209, 217, 241, 249, 147, 155, 179, 187, 211, 219, 243, 251,
     149, 157, 181, 189, 213, 221, 245, 253, 151, 159, 183, 191, 215, 223, 247, 255},
    {256, 264, 288, 296, 320, 328, 352, 360, 258, 266, 290, 298, 322, 330, 354, 362,
     260, 268, 292, 300, 324, 332, 356, 364, 262, 270, 294, 302, 326, 334, 358, 366},
    {272, 280, 304, 312, 336, 344, 368, 376, 274, 282, 306, 314, 338, 346, 370, 378,
     276, 284, 308, 316, 340, 348, 372, 380, 278, 286, 310, 318, 342, 350, 374, 382},
    {321, 329, 353, 361, 257, 265, 289, 297, 323, 331, 355, 363, 259, 267, 291, 299,
     325, 333, 357, 365, 261, 269, 293, 301, 327, 335, 359, 367, 263, 271, 295, 303},
    {337, 345, 369, 377, 273, 281, 305, 313, 339, 347, 371, 379, 275, 283, 307, 315,
     341, 349, 373, 381, 277, 285, 309, 317, 343, 351, 375, 383, 279, 287, 311, 319},
    {448, 456, 480, 488, 384, 392, 416, 424, 450, 458, 482, 490, 386, 394, 418, 426,
     452, 460, 484, 492, 388, 396, 420, 428, 454, 462, 486, 494, 390, 398, 422, 430},
    {464, 472, 496, 504, 400, 408, 432, 440, 466, 474, 498, 506, 402, 410, 434, 442,
     468, 476, 500, 508, 404, 412, 436, 444, 470, 478, 502, 510, 406, 414, 438, 446},
    {385, 393, 417, 425, 449, 457, 481, 489, 387, 395, 419, 427, 451, 459, 483, 491,
     389, 397, 421, 429, 453, 461, 485, 493, 391, 399, 423, 431, 455, 463, 487, 495},
    {401, 409, 433, 441, 465, 473, 497, 505, 403, 411, 435, 443, 467, 475, 499, 507,
     405, 413, 437, 445, 469, 477, 501, 509, 407, 415, 439, 447, 471, 479, 503, 511},
};

}  // namespace

void mem_init() { vram = static_cast<uint8_t *>(calloc(kVramSize, 1)); }

uint32_t g_page_gen[kPages];
uint32_t g_vram_clock = 1;

void page_range(uint32_t bp, uint32_t bw, uint32_t psm, int x, int y, int w, int h, uint32_t &first, uint32_t &count) {
    int pw = 64, ph = 32;
    uint32_t ppr = bw ? bw : 1;
    switch (bits_per_pixel(psm)) {
    case 16: ph = 64; break;
    case 8: pw = 128; ph = 64; ppr = (bw + 1) / 2; break;
    case 4: pw = 128; ph = 128; ppr = (bw + 1) / 2; break;
    default: break;
    }
    if (!ppr) ppr = 1;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    uint32_t p0 = (bp >> 5) + (uint32_t)(y / ph) * ppr + (uint32_t)(x / pw);
    uint32_t p1 = (bp >> 5) + (uint32_t)((y + h - 1) / ph) * ppr + (uint32_t)((x + w - 1) / pw) + ((bp & 31) ? 1 : 0);
    first = p0 % kPages;
    count = p1 - p0 + 1;
    if (count > kPages) count = kPages;
}

void vram_mark(uint32_t bp, uint32_t bw, uint32_t psm, int x, int y, int w, int h) {
    uint32_t first, count;
    page_range(bp, bw, psm, x, y, w, h, first, count);
    uint32_t c = ++g_vram_clock;
    for (uint32_t i = 0; i < count; i++) g_page_gen[(first + i) % kPages] = c;
}

uint32_t addr32(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 5) * bw + (x >> 6);
    uint32_t block = (bp & 31) + blockTable32[(y >> 3) & 3][(x >> 3) & 7];
    return (((page << 5) + block) << 6) + columnTable32[y & 7][x & 7];
}

uint32_t addr32z(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 5) * bw + (x >> 6);
    uint32_t block = (bp & 31) + blockTable32Z[(y >> 3) & 3][(x >> 3) & 7];
    return (((page << 5) + block) << 6) + columnTable32[y & 7][x & 7];
}

uint32_t addr16(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 6) * bw + (x >> 6);
    uint32_t block = (bp & 31) + blockTable16[(y >> 3) & 7][(x >> 4) & 3];
    return (((page << 5) + block) << 7) + columnTable16[y & 7][x & 15];
}

uint32_t addr16s(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 6) * bw + (x >> 6);
    uint32_t block = (bp & 31) + blockTable16S[(y >> 3) & 7][(x >> 4) & 3];
    return (((page << 5) + block) << 7) + columnTable16[y & 7][x & 15];
}

uint32_t addr16z(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 6) * bw + (x >> 6);
    uint32_t block = (bp & 31) + blockTable16Z[(y >> 3) & 7][(x >> 4) & 3];
    return (((page << 5) + block) << 7) + columnTable16[y & 7][x & 15];
}

uint32_t addr16sz(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 6) * bw + (x >> 6);
    uint32_t block = (bp & 31) + blockTable16SZ[(y >> 3) & 7][(x >> 4) & 3];
    return (((page << 5) + block) << 7) + columnTable16[y & 7][x & 15];
}

uint32_t addr8(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 6) * (bw >> 1) + (x >> 7);
    uint32_t block = (bp & 31) + blockTable8[(y >> 4) & 3][(x >> 4) & 7];
    return (((page << 5) + block) << 8) + columnTable8[y & 15][x & 15];
}

uint32_t addr4(int x, int y, uint32_t bp, uint32_t bw) {
    uint32_t page = (bp >> 5) + (y >> 7) * (bw >> 1) + (x >> 7);
    uint32_t block = (bp & 31) + blockTable4[(y >> 4) & 7][(x >> 5) & 3];
    return (((page << 5) + block) << 9) + columnTable4[y & 15][x & 31];
}

uint32_t read_pixel(uint32_t psm, int x, int y, uint32_t bp, uint32_t bw) {
    switch (psm) {
    case PSMCT32: return word(addr32(x, y, bp, bw));
    case PSMCT24: return word(addr32(x, y, bp, bw)) & 0xFFFFFF;
    case PSMCT16: return half(addr16(x, y, bp, bw));
    case PSMCT16S: return half(addr16s(x, y, bp, bw));
    case PSMT8: return byte(addr8(x, y, bp, bw));
    case PSMT4: return nibble(addr4(x, y, bp, bw));
    case PSMT8H: return word(addr32(x, y, bp, bw)) >> 24;
    case PSMT4HL: return (word(addr32(x, y, bp, bw)) >> 24) & 0xF;
    case PSMT4HH: return word(addr32(x, y, bp, bw)) >> 28;
    case PSMZ32: return word(addr32z(x, y, bp, bw));
    case PSMZ24: return word(addr32z(x, y, bp, bw)) & 0xFFFFFF;
    case PSMZ16: return half(addr16z(x, y, bp, bw));
    case PSMZ16S: return half(addr16sz(x, y, bp, bw));
    }
    return word(addr32(x, y, bp, bw));
}

void write_pixel(uint32_t psm, int x, int y, uint32_t bp, uint32_t bw, uint32_t v) {
    switch (psm) {
    case PSMCT32: word(addr32(x, y, bp, bw)) = v; return;
    case PSMCT24: {
        uint32_t &w = word(addr32(x, y, bp, bw));
        w = (w & 0xFF000000u) | (v & 0xFFFFFF);
        return;
    }
    case PSMCT16: half(addr16(x, y, bp, bw)) = (uint16_t)v; return;
    case PSMCT16S: half(addr16s(x, y, bp, bw)) = (uint16_t)v; return;
    case PSMT8: byte(addr8(x, y, bp, bw)) = (uint8_t)v; return;
    case PSMT4: set_nibble(addr4(x, y, bp, bw), v); return;
    case PSMT8H: {
        uint32_t &w = word(addr32(x, y, bp, bw));
        w = (w & 0x00FFFFFFu) | (v << 24);
        return;
    }
    case PSMT4HL: {
        uint32_t &w = word(addr32(x, y, bp, bw));
        w = (w & 0xF0FFFFFFu) | ((v & 0xF) << 24);
        return;
    }
    case PSMT4HH: {
        uint32_t &w = word(addr32(x, y, bp, bw));
        w = (w & 0x0FFFFFFFu) | ((v & 0xF) << 28);
        return;
    }
    case PSMZ32: word(addr32z(x, y, bp, bw)) = v; return;
    case PSMZ24: {
        uint32_t &w = word(addr32z(x, y, bp, bw));
        w = (w & 0xFF000000u) | (v & 0xFFFFFF);
        return;
    }
    case PSMZ16: half(addr16z(x, y, bp, bw)) = (uint16_t)v; return;
    case PSMZ16S: half(addr16sz(x, y, bp, bw)) = (uint16_t)v; return;
    }
    word(addr32(x, y, bp, bw)) = v;
}

// ------------------------------------------------------------ swizzle tables
namespace {

uint16_t g_colT32[64], g_colT16[128], g_colT8[256], g_colT4[512];

struct Layout {
    int pw, ph;       // page size in pixels
    int bw, bh;       // block size in pixels
    int shift;        // block -> unit
    int brows, bcols; // block table dimensions
    const uint8_t *bt;
    const uint16_t *colT;
    bool half_stride;  // page stride is bw/2 (8 and 4 bit formats)
};

Layout layout_for(uint32_t psm) {
    switch (psm) {
    case PSMCT16: return {64, 64, 16, 8, 7, 8, 4, &blockTable16[0][0], g_colT16, false};
    case PSMCT16S: return {64, 64, 16, 8, 7, 8, 4, &blockTable16S[0][0], g_colT16, false};
    case PSMZ16: return {64, 64, 16, 8, 7, 8, 4, &blockTable16Z[0][0], g_colT16, false};
    case PSMZ16S: return {64, 64, 16, 8, 7, 8, 4, &blockTable16SZ[0][0], g_colT16, false};
    case PSMT8: return {128, 64, 16, 16, 8, 4, 8, &blockTable8[0][0], g_colT8, true};
    case PSMT4: return {128, 128, 32, 16, 9, 8, 4, &blockTable4[0][0], g_colT4, true};
    case PSMZ32: case PSMZ24: return {64, 32, 8, 8, 6, 4, 8, &blockTable32Z[0][0], g_colT32, false};
    default: return {64, 32, 8, 8, 6, 4, 8, &blockTable32[0][0], g_colT32, false};
    }
}

// tables live for the whole run so callers may keep the pointers
SwizzleTab *g_tabs[8][64];

int layout_index(uint32_t psm) {
    switch (psm) {
    case PSMCT16: return 1;
    case PSMCT16S: return 2;
    case PSMT8: return 3;
    case PSMT4: return 4;
    case PSMZ32: case PSMZ24: return 5;
    case PSMZ16: return 6;
    case PSMZ16S: return 7;
    default: return 0;  // CT32, CT24, T8H, T4HL, T4HH
    }
}

}  // namespace

const SwizzleTab *swizzle_table(uint32_t psm, uint32_t bw) {
    bw &= 63;
    int li = layout_index(psm);
    if (g_tabs[li][bw]) return g_tabs[li][bw];
    static const uint32_t keys[8] = {PSMCT32, PSMCT16, PSMCT16S, PSMT8, PSMT4, PSMZ32, PSMZ16, PSMZ16S};
    uint32_t key = keys[li];
    if (!g_colT32[1]) {
        for (int i = 0; i < 64; i++) g_colT32[i] = columnTable32[i / 8][i % 8];
        for (int i = 0; i < 128; i++) g_colT16[i] = columnTable16[i / 16][i % 16];
        for (int i = 0; i < 256; i++) g_colT8[i] = columnTable8[i / 16][i % 16];
        for (int i = 0; i < 512; i++) g_colT4[i] = columnTable4[i / 32][i % 32];
    }
    SwizzleTab &t = *(g_tabs[li][bw] = new SwizzleTab());
    Layout L = layout_for(key);
    t.psm = key;
    t.bw = bw;
    t.shift = L.shift;
    t.colT = L.colT;
    uint32_t stride = L.half_stride ? (bw >> 1) : bw;
    int base0 = L.bt[0];
    for (int y = 0; y < 2048; y++) {
        int r = (y / L.bh) % L.brows;
        t.rowB[y] = (int32_t)((uint32_t)(y / L.ph) * stride * 32) + (L.bt[r * L.bcols] - base0);
        t.rowC[y] = (uint16_t)((y % L.bh) * L.bw);
    }
    for (int x = 0; x < 2048; x++) {
        int c = (x / L.bw) % L.bcols;
        t.colB[x] = (x / L.pw) * 32 + L.bt[c];
        t.colC[x] = (uint16_t)(x % L.bw);
    }
    // Precompute xfer_layout fast-path predicates once per (psm, bw) instead of per transfer.
    if (bits_per_pixel(key) == 32 && key != PSMCT24 && key != PSMZ24) {
        bool ok = t.colB[0] == t.colB[7];
        for (int r = 0; r < 8 && ok; r++)
            for (int m = 0; m < 8; m += 2) {
                uint32_t a = t.colT[t.rowC[r] + t.colC[m]], b = t.colT[t.rowC[r] + t.colC[m + 1]];
                if ((a & 1) || b != a + 1 || t.colC[m] != (uint16_t)m || t.colC[m + 1] != (uint16_t)(m + 1)) ok = false;
            }
        t.xfer_pairs = ok;
        for (int y = 0; y < 64 && ok; y += 2) {
            ok = t.rowB[y] == t.rowB[y + 1];
            for (int m = 0; m < 8 && ok; m += 2) {
                uint32_t a = t.colT[t.rowC[y] + t.colC[m]], b = t.colT[t.rowC[y + 1] + t.colC[m]];
                ok = (a & 3) == 0 && b == a + 2;
            }
        }
        t.xfer_quads = ok;
    } else if (key == PSMCT16 || key == PSMCT16S || key == PSMZ16 || key == PSMZ16S || key == PSMT8 ||
               key == PSMT4) {
        bool ok = true;
        for (int y = 0; y < 64 && ok; y++)
            for (int x = 0; x < 128 && ok; x += 2) {
                uint32_t a = t.addr(0, x, y);
                ok = (a & 1) == 0 && t.addr(0, x + 1, y) == a + 1;
            }
        t.xfer_pairs = ok;
    }
    return &t;
}

}  // namespace gs
