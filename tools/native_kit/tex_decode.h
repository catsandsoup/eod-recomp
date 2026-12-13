#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nk {

struct DecodedTexture {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t levels = 0;
    uint32_t format = 0;
    uint32_t bits_per_pixel = 0;
    std::string alpha_kind = "opaque"; // "opaque" | "cutout" | "blend"
    std::array<uint8_t, 3> average_rgb{176, 181, 184};
    std::vector<uint8_t> rgba; // width * height * 4 bytes (expanded alpha 0..255 for indexed)
};

// Decode a native EOD .tex blob (PSMT4, PSMT8, RGB555, RGBA32; also permits >1024 direct RGBA32 up to 8K 8192x8192).
bool decode_tex_blob(const uint8_t *data, size_t size, DecodedTexture &out, std::string &error);

// Downsample RGBA8 texture cleanly using box filter (e.g. for fast Asset Library 64x64 thumbnails).
std::vector<uint8_t> downsample_rgba_box(const uint8_t *rgba, uint32_t src_w, uint32_t src_h,
                                         uint32_t dst_w, uint32_t dst_h);

} // namespace nk
