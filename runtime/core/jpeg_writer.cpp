#include "jpeg_writer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace {
constexpr uint8_t kZigzag[64] = {0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48,
                                 41, 34, 27, 20, 13, 6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23,
                                 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};
constexpr uint8_t kLuma[64] = {16, 11, 10, 16, 24,  40,  51,  61,  12, 12, 14, 19, 26,  58,  60,  55, 14, 13, 16, 24, 40,  57,
                               69, 56, 14, 17, 22,  29,  51,  87,  80, 62, 18, 22, 37,  56,  68,  109, 103, 77, 24, 35, 55, 64,
                               81, 104, 113, 92, 49, 64,  78,  87,  103, 121, 120, 101, 72, 92, 95, 98, 112, 100, 103, 99};
constexpr uint8_t kChroma[64] = {17, 18, 24, 47, 99, 99, 99, 99, 18, 21, 26, 66, 99, 99, 99, 99, 24, 26, 56, 99, 99, 99,
                                 99, 99, 47, 66, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99,
                                 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99};
// The standard code tables (ITU T.81 annex K): how many codes of each length, then their symbols. One table pair serves
// brightness and colour alike.
constexpr uint8_t kDcCount[16] = {0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0};
constexpr uint8_t kDcSymbol[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
constexpr uint8_t kAcCount[16] = {0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7d};
constexpr uint8_t kAcSymbol[162] = {
    0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81,
    0x91, 0xa1, 0x08, 0x23, 0x42, 0xb1, 0xc1, 0x15, 0x52, 0xd1, 0xf0, 0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0a, 0x16, 0x17, 0x18,
    0x19, 0x1a, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
    0x49, 0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x73, 0x74, 0x75,
    0x76, 0x77, 0x78, 0x79, 0x7a, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99,
    0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3,
    0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5,
    0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa};

struct Code { uint16_t bits = 0; uint8_t length = 0; };
std::array<Code, 256> codes(const uint8_t *count, const uint8_t *symbol) {
    std::array<Code, 256> out{};
    uint16_t next = 0;
    for (int length = 1; length <= 16; ++length, next <<= 1)
        for (int i = 0; i < count[length - 1]; ++i) out[*symbol++] = {next++, uint8_t(length)};
    return out;
}

struct Writer {
    std::string out;
    uint32_t held = 0;
    int bits = 0;
    void byte(int v) { out += char(v); }
    void word(int v) { byte(v >> 8); byte(v & 255); }
    void put(uint32_t value, int length) {
        for (int i = length - 1; i >= 0; --i) {
            held = held << 1 | (value >> i & 1);
            if (++bits < 8) continue;
            byte(int(held & 255));
            if ((held & 255) == 255) byte(0);
            held = 0;
            bits = 0;
        }
    }
};
}  // namespace

std::string write_jpeg(const uint32_t *rgba, int width, int height, int quality) {
    if (!rgba || width <= 0 || height <= 0 || width > 65500 || height > 65500) return {};
    static const auto dc = codes(kDcCount, kDcSymbol), ac = codes(kAcCount, kAcSymbol);
    static const auto wave = [] {
        std::array<std::array<float, 8>, 8> t{};
        for (int k = 0; k < 8; ++k)
            for (int n = 0; n < 8; ++n) t[k][n] = float((k ? 0.5 : 0.35355339059327) * std::cos((2 * n + 1) * k * 3.14159265358979 / 16));
        return t;
    }();
    quality = std::clamp(quality, 1, 100);
    const int scale = quality < 50 ? 5000 / quality : 200 - quality * 2;
    uint8_t table[2][64];
    for (int i = 0; i < 64; ++i) {
        table[0][i] = uint8_t(std::clamp((kLuma[i] * scale + 50) / 100, 1, 255));
        table[1][i] = uint8_t(std::clamp((kChroma[i] * scale + 50) / 100, 1, 255));
    }
    Writer w;
    w.out.reserve(size_t(width) * size_t(height) / 4);
    w.word(0xFFD8);
    for (int t = 0; t < 2; ++t) {
        w.word(0xFFDB); w.word(67); w.byte(t);
        for (int i = 0; i < 64; ++i) w.byte(table[t][kZigzag[i]]);
    }
    w.word(0xFFC0); w.word(17); w.byte(8); w.word(height); w.word(width); w.byte(3);
    for (int c = 0; c < 3; ++c) { w.byte(c + 1); w.byte(0x11); w.byte(c > 0); }
    w.word(0xFFC4); w.word(31); w.byte(0x00);
    for (int v : kDcCount) w.byte(v);
    for (int v : kDcSymbol) w.byte(v);
    w.word(0xFFC4); w.word(181); w.byte(0x10);
    for (int v : kAcCount) w.byte(v);
    for (int v : kAcSymbol) w.byte(v);
    w.word(0xFFDA); w.word(12); w.byte(3);
    for (int c = 0; c < 3; ++c) { w.byte(c + 1); w.byte(0); }
    w.byte(0); w.byte(63); w.byte(0);

    int last[3] = {};
    for (int by = 0; by < height; by += 8)
        for (int bx = 0; bx < width; bx += 8) {
            float part[3][64];
            for (int i = 0; i < 64; ++i) {
                const uint32_t p = rgba[size_t(std::min(by + i / 8, height - 1)) * size_t(width) + size_t(std::min(bx + i % 8, width - 1))];
                const float r = float(p & 255), g = float(p >> 8 & 255), b = float(p >> 16 & 255);
                part[0][i] = 0.299f * r + 0.587f * g + 0.114f * b - 128;
                part[1][i] = -0.168736f * r - 0.331264f * g + 0.5f * b;
                part[2][i] = 0.5f * r - 0.418688f * g - 0.081312f * b;
            }
            for (int c = 0; c < 3; ++c) {
                float half[64] = {}, full[64] = {};
                for (int y = 0; y < 8; ++y) for (int u = 0; u < 8; ++u) for (int x = 0; x < 8; ++x) half[y * 8 + u] += part[c][y * 8 + x] * wave[u][x];
                for (int v = 0; v < 8; ++v) for (int y = 0; y < 8; ++y) for (int u = 0; u < 8; ++u) full[v * 8 + u] += half[y * 8 + u] * wave[v][y];
                int q[64];
                for (int i = 0; i < 64; ++i) q[i] = int(std::lround(full[kZigzag[i]] / float(table[c > 0][kZigzag[i]])));
                const auto value = [&](int v, int n) { w.put(uint32_t(v < 0 ? v + (1 << n) - 1 : v), n); };
                const auto size = [](int v) { int n = 0; for (v = std::abs(v); v; v >>= 1) ++n; return n; };
                const int step = q[0] - last[c], n = size(step);
                last[c] = q[0];
                w.put(dc[size_t(n)].bits, dc[size_t(n)].length);
                value(step, n);
                int zeros = 0;
                for (int i = 1; i < 64; ++i) {
                    if (!q[i]) { ++zeros; continue; }
                    for (; zeros > 15; zeros -= 16) w.put(ac[0xF0].bits, ac[0xF0].length);
                    const int m = std::min(size(q[i]), 10);
                    const Code &code = ac[size_t(zeros << 4 | m)];
                    w.put(code.bits, code.length);
                    value(q[i], m);
                    zeros = 0;
                }
                if (zeros) w.put(ac[0].bits, ac[0].length);
            }
        }
    w.put(127, 7);
    w.word(0xFFD9);
    return std::move(w.out);
}
