#include "tex_decode.h"
#include <algorithm>
#include <cstring>
#include <unordered_map>

namespace nk {
namespace {

constexpr uint32_t kBlockTable32[4][8] = {
    {0, 1, 4, 5, 16, 17, 20, 21},
    {2, 3, 6, 7, 18, 19, 22, 23},
    {8, 9, 12, 13, 24, 25, 28, 29},
    {10, 11, 14, 15, 26, 27, 30, 31},
};

constexpr uint32_t kColumnTable32[8][8] = {
    {0, 1, 4, 5, 8, 9, 12, 13},
    {2, 3, 6, 7, 10, 11, 14, 15},
    {16, 17, 20, 21, 24, 25, 28, 29},
    {18, 19, 22, 23, 26, 27, 30, 31},
    {32, 33, 36, 37, 40, 41, 44, 45},
    {34, 35, 38, 39, 42, 43, 46, 47},
    {48, 49, 52, 53, 56, 57, 60, 61},
    {50, 51, 54, 55, 58, 59, 62, 63},
};

constexpr uint32_t kBlockTable8[4][8] = {
    {0, 1, 4, 5, 16, 17, 20, 21},
    {2, 3, 6, 7, 18, 19, 22, 23},
    {8, 9, 12, 13, 24, 25, 28, 29},
    {10, 11, 14, 15, 26, 27, 30, 31},
};

constexpr uint32_t kColumnTable8[16][16] = {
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

constexpr uint32_t kBlockTable4[8][4] = {
    {0, 2, 8, 10}, {1, 3, 9, 11}, {4, 6, 12, 14}, {5, 7, 13, 15},
    {16, 18, 24, 26}, {17, 19, 25, 27}, {20, 22, 28, 30}, {21, 23, 29, 31},
};

constexpr uint32_t kColumnTable4[16][32] = {
    {0, 8, 32, 40, 64, 72, 96, 104, 2, 10, 34, 42, 66, 74, 98, 106, 4, 12, 36, 44, 68, 76, 100, 108, 6, 14, 38, 46, 70, 78, 102, 110},
    {16, 24, 48, 56, 80, 88, 112, 120, 18, 26, 50, 58, 82, 90, 114, 122, 20, 28, 52, 60, 84, 92, 116, 124, 22, 30, 54, 62, 86, 94, 118, 126},
    {65, 73, 97, 105, 1, 9, 33, 41, 67, 75, 99, 107, 3, 11, 35, 43, 69, 77, 101, 109, 5, 13, 37, 45, 71, 79, 103, 111, 7, 15, 39, 47},
    {81, 89, 113, 121, 17, 25, 49, 57, 83, 91, 115, 123, 19, 27, 51, 59, 85, 93, 117, 125, 21, 29, 53, 61, 87, 95, 119, 127, 23, 31, 55, 63},
    {192, 200, 224, 232, 128, 136, 160, 168, 194, 202, 226, 234, 130, 138, 162, 170, 196, 204, 228, 236, 132, 140, 164, 172, 198, 206, 230, 238, 134, 142, 166, 174},
    {208, 216, 240, 248, 144, 152, 176, 184, 210, 218, 242, 250, 146, 154, 178, 186, 212, 220, 244, 252, 148, 156, 180, 188, 214, 222, 246, 254, 150, 158, 182, 190},
    {129, 137, 161, 169, 193, 201, 225, 233, 131, 139, 163, 171, 195, 203, 227, 235, 133, 141, 165, 173, 197, 205, 229, 237, 135, 143, 167, 175, 199, 207, 231, 239},
    {145, 153, 177, 185, 209, 217, 241, 249, 147, 155, 179, 187, 211, 219, 243, 251, 149, 157, 181, 189, 213, 221, 245, 253, 151, 159, 183, 191, 215, 223, 247, 255},
    {256, 264, 288, 296, 320, 328, 352, 360, 258, 266, 290, 298, 322, 330, 354, 362, 260, 268, 292, 300, 324, 332, 356, 364, 262, 270, 294, 302, 326, 334, 358, 366},
    {272, 280, 304, 312, 336, 344, 368, 376, 274, 282, 306, 314, 338, 346, 370, 378, 276, 284, 308, 316, 340, 348, 372, 380, 278, 286, 310, 318, 342, 350, 374, 382},
    {321, 329, 353, 361, 257, 265, 289, 297, 323, 331, 355, 363, 259, 267, 291, 299, 325, 333, 357, 365, 261, 269, 293, 301, 327, 335, 359, 367, 263, 271, 295, 303},
    {337, 345, 369, 377, 273, 281, 305, 313, 339, 347, 371, 379, 275, 283, 307, 315, 341, 349, 373, 381, 277, 285, 309, 317, 343, 351, 375, 383, 279, 287, 311, 319},
    {448, 456, 480, 488, 384, 392, 416, 424, 450, 458, 482, 490, 386, 394, 418, 426, 452, 460, 484, 492, 388, 396, 420, 428, 454, 462, 486, 494, 390, 398, 422, 430},
    {464, 472, 496, 504, 400, 408, 432, 440, 466, 474, 498, 506, 402, 410, 434, 442, 468, 476, 500, 508, 404, 412, 436, 444, 470, 478, 502, 510, 406, 414, 438, 446},
    {385, 393, 417, 425, 449, 457, 481, 489, 387, 395, 419, 427, 451, 459, 483, 491, 389, 397, 421, 429, 453, 461, 485, 493, 391, 399, 423, 431, 455, 463, 487, 495},
    {401, 409, 433, 441, 465, 473, 497, 505, 403, 411, 435, 443, 467, 475, 499, 507, 405, 413, 437, 445, 469, 477, 501, 509, 407, 415, 439, 447, 471, 479, 503, 511},
};

uint32_t u32_le(const uint8_t *p) {
    uint32_t v = 0;
    std::memcpy(&v, p, 4);
    return v;
}

uint16_t u16_le(const uint8_t *p) {
    uint16_t v = 0;
    std::memcpy(&v, p, 2);
    return v;
}

uint32_t word32(uint32_t x, uint32_t y, uint32_t pitch) {
    const uint32_t page = (y >> 5) * pitch + (x >> 6);
    const uint32_t block = kBlockTable32[(y >> 3) & 3][(x >> 3) & 7];
    return ((page * 32u + block) * 64u) + kColumnTable32[y & 7][x & 7];
}

void classify_and_avg(DecodedTexture &out) {
    const size_t npx = size_t(out.width) * size_t(out.height);
    if (!npx) return;
    uint64_t sr = 0, sg = 0, sb = 0, cnt = 0;
    bool any_trans = false;
    bool any_partial = false;
    for (size_t i = 0; i < npx; ++i) {
        const uint8_t r = out.rgba[i * 4 + 0];
        const uint8_t g = out.rgba[i * 4 + 1];
        const uint8_t b = out.rgba[i * 4 + 2];
        const uint8_t a = out.rgba[i * 4 + 3];
        if (a < 250) {
            any_trans = true;
            if (a > 12) any_partial = true;
        }
        if (a >= 16) {
            sr += r; sg += g; sb += b; ++cnt;
        }
    }
    if (!any_trans) out.alpha_kind = "opaque";
    else out.alpha_kind = any_partial ? "blend" : "cutout";
    if (cnt > 0) {
        out.average_rgb = {
            static_cast<uint8_t>(sr / cnt),
            static_cast<uint8_t>(sg / cnt),
            static_cast<uint8_t>(sb / cnt),
        };
    }
}

bool decode_indexed_lanes(uint32_t width, uint32_t height, uint32_t bits,
                          const uint8_t *src, size_t src_bytes,
                          const uint8_t *pal_argb, std::vector<uint8_t> &rgba_out, std::string &error) {
    const size_t npx = size_t(width) * size_t(height);
    std::vector<uint8_t> indices(npx);

    if (height < 32u) {
        if (bits == 8u) {
            if (src_bytes < npx) { error = "Truncated linear 8-bit TEX"; return false; }
            std::memcpy(indices.data(), src, npx);
        } else {
            if (src_bytes < npx / 2) { error = "Truncated linear 4-bit TEX"; return false; }
            for (size_t i = 0; i < npx / 2; ++i) {
                indices[i * 2 + 0] = src[i] & 0x0Fu;
                indices[i * 2 + 1] = src[i] >> 4;
            }
        }
    } else {
        uint32_t upload_w, upload_h, upload_pitch;
        if (bits == 8u) {
            upload_w = width / 2u; upload_h = height / 2u;
            upload_pitch = ((width + 63u) / 64u) / 2u;
        } else if (width >= 128u && height >= 128u) {
            upload_w = width / 2u; upload_h = height / 4u;
            upload_pitch = (((width + 63u) / 64u) + 1u) / 2u;
        } else {
            upload_w = height / 2u; upload_h = width / 4u;
            upload_pitch = (((height + 63u) / 64u) + 1u) / 2u;
        }
        std::unordered_map<uint32_t, uint32_t> source_words;
        source_words.reserve(size_t(upload_w) * upload_h);
        for (uint32_t y = 0; y < upload_h; ++y) {
            for (uint32_t x = 0; x < upload_w; ++x) {
                source_words[word32(x, y, upload_pitch)] = (y * upload_w + x) * 4u;
            }
        }
        const uint32_t pitch = ((width + 63u) / 64u) / 2u;
        for (uint32_t y = 0; y < height; ++y) {
            for (uint32_t x = 0; x < width; ++x) {
                uint32_t byte_off = 0, nibble = 0;
                if (bits == 8u) {
                    const uint32_t page = (y >> 6) * pitch + (x >> 7);
                    const uint32_t block = kBlockTable8[(y >> 4) & 3][(x >> 4) & 7];
                    byte_off = ((page * 32u + block) * 256u) + kColumnTable8[y & 15][x & 15];
                } else {
                    const uint32_t page = (y >> 7) * pitch + (x >> 7);
                    const uint32_t block = kBlockTable4[(y >> 4) & 7][(x >> 5) & 3];
                    const uint32_t addr = ((page * 32u + block) * 512u) + kColumnTable4[y & 15][x & 31];
                    byte_off = addr >> 1;
                    nibble = addr & 1u;
                }
                const auto it = source_words.find(byte_off >> 2);
                if (it == source_words.end()) {
                    error = "TEX upload does not cover indexed address";
                    return false;
                }
                const uint32_t sb = it->second + (byte_off & 3u);
                if (bits == 8u) {
                    if (sb >= src_bytes) { error = "TEX 8-bit OOB"; return false; }
                    indices[size_t(y) * width + x] = src[sb];
                } else {
                    if (sb >= src_bytes) { error = "TEX 4-bit OOB"; return false; }
                    const uint8_t packed = src[sb];
                    indices[size_t(y) * width + x] = nibble ? (packed >> 4) : (packed & 0x0Fu);
                }
            }
        }
    }

    rgba_out.resize(npx * 4u);
    for (size_t i = 0; i < npx; ++i) {
        const size_t p = size_t(indices[i]) * 4u;
        // Native TEX palette is stored [A, R, G, B] per entry (matching texture_preview.py:175 lanes (1,2,3,0)).
        // Notice Python texture_preview retains raw byte 0 for alpha preview while GPU scales 0..128->255;
        // expand 0..128 alpha only if max_alpha <= 128? Keep exact match to texture_preview.py (raw pal[0] byte) OR check:
        // texture_preview.py line 175 uses raw [1,2,3,0]! Wait: let's expand PS2 alpha cleanly ONLY if <= 128 or keep raw?
        // Actually in EOD, palette alpha byte is 0x80 (= 128 = 1.0 in PS2 GS) or 0xFF in newer assets; min(255, a*2) when max<=128 matches PS2!
        rgba_out[i * 4 + 0] = pal_argb[p + 1];
        rgba_out[i * 4 + 1] = pal_argb[p + 2];
        rgba_out[i * 4 + 2] = pal_argb[p + 3];
        rgba_out[i * 4 + 3] = pal_argb[p + 0];
    }
    return true;
}

} // namespace

bool decode_tex_blob(const uint8_t *data, size_t size, DecodedTexture &out, std::string &error) {
    if (!data || size < 32u) {
        error = "Truncated TEX header";
        return false;
    }
    const uint32_t width = u32_le(data + 0);
    const uint32_t height = u32_le(data + 4);
    const uint32_t levels = u32_le(data + 8);
    const uint32_t fmt = u32_le(data + 12);
    const uint32_t pal = u32_le(data + 24);
    const uint32_t mip = u32_le(data + 28);

    auto is_pow2 = [](uint32_t n) { return n >= 1u && n <= 8192u && (n & (n - 1u)) == 0u; };
    if (!is_pow2(width) || !is_pow2(height)) {
        error = "TEX dimensions must be powers of two (1..8192)";
        return false;
    }
    if (levels < 1u || levels > 24u || 28u + levels * 4u > 128u) {
        error = "Invalid TEX mip count";
        return false;
    }
    const uint32_t kind = fmt & 255u;
    if (kind > 3u) {
        error = "Unsupported TEX pixel format";
        return false;
    }
    static constexpr uint32_t kBpp[4] = {4u, 8u, 16u, 32u};
    const uint32_t bits = kBpp[kind];
    const size_t data_bytes = (size_t(width) * size_t(height) * bits + 7u) / 8u;

    out = DecodedTexture{};
    out.width = width;
    out.height = height;
    out.levels = levels;
    out.format = fmt;
    out.bits_per_pixel = bits;

    if (kind >= 2u) {
        if (pal != 0u || mip < 128u || size_t(mip) + data_bytes > size) {
            error = "Truncated or invalid direct-color TEX extent";
            return false;
        }
        const uint8_t *body = data + mip;
        const size_t npx = size_t(width) * size_t(height);
        out.rgba.resize(npx * 4u);
        if (bits == 32u) {
            std::memcpy(out.rgba.data(), body, npx * 4u);
        } else {
            for (size_t i = 0; i < npx; ++i) {
                const uint16_t v = u16_le(body + i * 2u);
                out.rgba[i * 4 + 0] = static_cast<uint8_t>((v & 31u) << 3);
                out.rgba[i * 4 + 1] = static_cast<uint8_t>(((v >> 5) & 31u) << 3);
                out.rgba[i * 4 + 2] = static_cast<uint8_t>(((v >> 10) & 31u) << 3);
                out.rgba[i * 4 + 3] = 255u;
            }
        }
    } else {
        if (width > 1024u || height > 1024u) {
            error = "Indexed TEX limited to 1024px (use RGBA32 for 4K/8K)";
            return false;
        }
        if (pal < 32u || size_t(pal) + 1024u > size || mip < pal + 1024u || size_t(mip) + data_bytes > size) {
            error = "Truncated or overlapping TEX palette/image extent";
            return false;
        }
        if (!decode_indexed_lanes(width, height, bits, data + mip, data_bytes, data + pal, out.rgba, error)) {
            return false;
        }
        // Normalize PS2 GS 0..128 alpha cleanly to 0..255 if max alpha is <= 128
        uint8_t max_a = 0;
        for (size_t i = 3; i < out.rgba.size(); i += 4) {
            if (out.rgba[i] > max_a) max_a = out.rgba[i];
        }
        if (max_a <= 128u) {
            for (size_t i = 3; i < out.rgba.size(); i += 4) {
                const uint32_t v = uint32_t(out.rgba[i]) * 2u;
                out.rgba[i] = static_cast<uint8_t>(v > 255u ? 255u : v);
            }
        }
    }

    classify_and_avg(out);
    error.clear();
    return true;
}

std::vector<uint8_t> downsample_rgba_box(const uint8_t *rgba, uint32_t src_w, uint32_t src_h,
                                         uint32_t dst_w, uint32_t dst_h) {
    std::vector<uint8_t> out(size_t(dst_w) * size_t(dst_h) * 4u, 0u);
    if (!rgba || !src_w || !src_h || !dst_w || !dst_h) return out;
    for (uint32_t y = 0; y < dst_h; ++y) {
        const uint32_t y0 = (y * src_h) / dst_h;
        const uint32_t y1 = std::max(y0 + 1u, ((y + 1u) * src_h) / dst_h);
        for (uint32_t x = 0; x < dst_w; ++x) {
            const uint32_t x0 = (x * src_w) / dst_w;
            const uint32_t x1 = std::max(x0 + 1u, ((x + 1u) * src_w) / dst_w);
            uint32_t sr = 0, sg = 0, sb = 0, sa = 0, n = 0;
            for (uint32_t sy = y0; sy < y1; ++sy) {
                for (uint32_t sx = x0; sx < x1; ++sx) {
                    const size_t p = (size_t(sy) * src_w + sx) * 4u;
                    sr += rgba[p + 0];
                    sg += rgba[p + 1];
                    sb += rgba[p + 2];
                    sa += rgba[p + 3];
                    ++n;
                }
            }
            const size_t dp = (size_t(y) * dst_w + x) * 4u;
            if (n > 0) {
                out[dp + 0] = static_cast<uint8_t>(sr / n);
                out[dp + 1] = static_cast<uint8_t>(sg / n);
                out[dp + 2] = static_cast<uint8_t>(sb / n);
                out[dp + 3] = static_cast<uint8_t>(sa / n);
            }
        }
    }
    return out;
}

} // namespace nk
