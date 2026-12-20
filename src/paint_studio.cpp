// paint_studio.cpp - Native C++20 3D Paint Studio core engine, BVH raycaster,
// 2K/4K/8K non-destructive layer compositor, self-contained PNG codec & SHA-256,
// and cross-platform 2026 livery store.
#include "paint_studio.h"

#include "cooker/retail_formats.h"
#include "core/host_file.h"
#include "render/native_renderer.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <numeric>
#include <sstream>

namespace paint_studio {

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;

// ============================================================================
// Small math helpers
// ============================================================================

inline float clampf(float v, float lo, float hi) {
    return std::max(lo, std::min(hi, v));
}

inline uint8_t clamp_u8(float v) {
    if (v <= 0.0f) return 0;
    if (v >= 255.0f) return 255;
    return static_cast<uint8_t>(v + 0.5f);
}

inline void v3_sub(const float a[3], const float b[3], float out[3]) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

inline float v3_dot(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

inline void v3_cross(const float a[3], const float b[3], float out[3]) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

inline float v3_len(const float a[3]) {
    return std::sqrt(v3_dot(a, a));
}

inline void v3_norm(float a[3]) {
    const float l = v3_len(a);
    if (l > 1e-8f) {
        const float inv = 1.0f / l;
        a[0] *= inv;
        a[1] *= inv;
        a[2] *= inv;
    }
}

inline std::string to_lower_ascii(std::string_view sv) {
    std::string out;
    out.reserve(sv.size());
    for (char c : sv) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return out;
}

inline std::string sanitize_stem(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (std::isalnum(uc) || c == '_' || c == '-') {
            out.push_back(static_cast<char>(std::tolower(uc)));
        }
    }
    return out.empty() ? "unknown_car" : out;
}

inline std::string archive_name_83(const std::string &stem) {
    if (stem.size() <= 8) return stem;
    return stem.substr(0, 6) + "_1";
}

// Deterministic 2D hash noise for Metallic/Matte/Rust procedural finishes.
inline uint32_t hash_u32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return x;
}

inline float hash2f(int x, int y, uint32_t seed = 0) {
    const uint32_t h = hash_u32(static_cast<uint32_t>(x) * 374761393u +
                                static_cast<uint32_t>(y) * 668265263u + seed * 1442695041u);
    return static_cast<float>(h & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
}

inline float value_noise_2d(float x, float y, uint32_t seed = 0) {
    const int xi = static_cast<int>(std::floor(x));
    const int yi = static_cast<int>(std::floor(y));
    const float fx = x - static_cast<float>(xi);
    const float fy = y - static_cast<float>(yi);
    const float ux = fx * fx * (3.0f - 2.0f * fx);
    const float uy = fy * fy * (3.0f - 2.0f * fy);
    const float a = hash2f(xi, yi, seed);
    const float b = hash2f(xi + 1, yi, seed);
    const float c = hash2f(xi, yi + 1, seed);
    const float d = hash2f(xi + 1, yi + 1, seed);
    return (a * (1.0f - ux) + b * ux) * (1.0f - uy) + (c * (1.0f - ux) + d * ux) * uy;
}

inline float fbm_2d(float x, float y) {
    float sum = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    for (int i = 0; i < 4; ++i) {
        sum += amp * value_noise_2d(x * freq, y * freq, static_cast<uint32_t>(i * 17 + 3));
        freq *= 2.03f;
        amp *= 0.5f;
    }
    return sum;
}

// ============================================================================
// Self-contained FIPS 180-4 SHA-256
// ============================================================================

std::string sha256_hex(const uint8_t *data, size_t len) {
    static constexpr uint32_t K[64] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
    };
    uint32_t H[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
    };
    auto rotr = [](uint32_t x, uint32_t n) -> uint32_t { return (x >> n) | (x << (32u - n)); };
    auto process_block = [&](const uint8_t block[64]) {
        uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
                   (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
                   (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
                   static_cast<uint32_t>(block[i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = H[0], b = H[1], c = H[2], d = H[3];
        uint32_t e = H[4], f = H[5], g = H[6], h = H[7];
        for (int i = 0; i < 64; ++i) {
            const uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            const uint32_t ch = (e & f) ^ ((~e) & g);
            const uint32_t temp1 = h + S1 + ch + K[i] + w[i];
            const uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t temp2 = S0 + maj;
            h = g; g = f; f = e; e = d + temp1;
            d = c; c = b; b = a; a = temp1 + temp2;
        }
        H[0] += a; H[1] += b; H[2] += c; H[3] += d;
        H[4] += e; H[5] += f; H[6] += g; H[7] += h;
    };

    size_t off = 0;
    while (off + 64 <= len) {
        process_block(data + off);
        off += 64;
    }
    uint8_t tail[128] = {};
    const size_t rem = len - off;
    if (rem > 0) std::memcpy(tail, data + off, rem);
    tail[rem] = 0x80u;
    const size_t total_tail = (rem < 56) ? 64 : 128;
    const uint64_t bit_len = static_cast<uint64_t>(len) * 8u;
    for (int i = 0; i < 8; ++i) {
        tail[total_tail - 1 - i] = static_cast<uint8_t>((bit_len >> (i * 8)) & 0xFFu);
    }
    process_block(tail);
    if (total_tail == 128) process_block(tail + 64);

    static constexpr char kHex[] = "0123456789abcdef";
    std::string out(64, '0');
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            out[i * 8 + j] = kHex[(H[i] >> ((7 - j) * 4)) & 0xFu];
        }
    }
    return out;
}

// ============================================================================
// Self-contained RGBA32 PNG Codec (RFC 1950/1951 inflate + stored-block writer)
// Supports up to 8192x8192 images with zero external library dependencies.
// ============================================================================

uint32_t png_crc32(const uint8_t *data, size_t len) {
    static uint32_t table[256];
    static bool init = false;
    if (!init) {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) {
                c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            }
            table[i] = c;
        }
        init = true;
    }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        c = table[(c ^ data[i]) & 0xFFu] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

bool write_png_rgba(const std::string &path_utf8, uint32_t w, uint32_t h, const uint8_t *rgba) {
    if (w == 0 || h == 0 || !rgba) return false;
    FILE *f = host_fopen(path_utf8.c_str(), "wb");
    if (!f) return false;

    auto write_be32 = [&](uint32_t v) {
        const uint8_t b[4] = {
            static_cast<uint8_t>((v >> 24) & 0xFFu),
            static_cast<uint8_t>((v >> 16) & 0xFFu),
            static_cast<uint8_t>((v >> 8) & 0xFFu),
            static_cast<uint8_t>(v & 0xFFu)
        };
        std::fwrite(b, 1, 4, f);
    };
    auto write_chunk = [&](const char type[4], const uint8_t *payload, size_t len) {
        write_be32(static_cast<uint32_t>(len));
        std::vector<uint8_t> crc_buf(4 + len);
        std::memcpy(crc_buf.data(), type, 4);
        if (len > 0) std::memcpy(crc_buf.data() + 4, payload, len);
        std::fwrite(crc_buf.data(), 1, crc_buf.size(), f);
        write_be32(png_crc32(crc_buf.data(), crc_buf.size()));
    };

    static constexpr uint8_t kSig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    std::fwrite(kSig, 1, 8, f);

    uint8_t ihdr[13] = {
        static_cast<uint8_t>((w >> 24) & 0xFFu), static_cast<uint8_t>((w >> 16) & 0xFFu),
        static_cast<uint8_t>((w >> 8) & 0xFFu),  static_cast<uint8_t>(w & 0xFFu),
        static_cast<uint8_t>((h >> 24) & 0xFFu), static_cast<uint8_t>((h >> 16) & 0xFFu),
        static_cast<uint8_t>((h >> 8) & 0xFFu),  static_cast<uint8_t>(h & 0xFFu),
        8,  // bit depth
        6,  // color type: RGBA
        0, 0, 0
    };
    write_chunk("IHDR", ihdr, 13);

    // Build raw scanlines (filter byte 0 + RGBA row) and wrap in zlib stored blocks.
    const size_t row_bytes = static_cast<size_t>(w) * 4u;
    const size_t raw_size = (row_bytes + 1u) * static_cast<size_t>(h);
    const size_t max_block = 65535u;
    const size_t num_blocks = (raw_size + max_block - 1u) / max_block;

    std::vector<uint8_t> zlib;
    zlib.reserve(2u + raw_size + num_blocks * 5u + 4u);
    zlib.push_back(0x78u);  // CMF: deflate, 32K window
    zlib.push_back(0x01u);  // FLG: no dict, check bits

    uint32_t adler_a = 1u, adler_b = 0u;
    auto update_adler = [&](const uint8_t *p, size_t n) {
        for (size_t i = 0; i < n; ++i) {
            adler_a += p[i];
            if (adler_a >= 65521u) adler_a -= 65521u;
            adler_b += adler_a;
            if (adler_b >= 65521u) adler_b -= 65521u;
        }
    };

    // Flatten raw scanlines into temporary buffer for clean block slicing.
    std::vector<uint8_t> raw;
    raw.resize(raw_size);
    for (uint32_t y = 0; y < h; ++y) {
        uint8_t *dst = raw.data() + static_cast<size_t>(y) * (row_bytes + 1u);
        dst[0] = 0;  // filter None
        std::memcpy(dst + 1, rgba + static_cast<size_t>(y) * row_bytes, row_bytes);
    }
    update_adler(raw.data(), raw.size());

    size_t offset = 0;
    while (offset < raw.size()) {
        const size_t chunk_len = std::min(max_block, raw.size() - offset);
        const bool is_last = (offset + chunk_len == raw.size());
        zlib.push_back(is_last ? 0x01u : 0x00u);
        const uint16_t len16 = static_cast<uint16_t>(chunk_len);
        const uint16_t nlen16 = static_cast<uint16_t>(~len16);
        zlib.push_back(static_cast<uint8_t>(len16 & 0xFFu));
        zlib.push_back(static_cast<uint8_t>((len16 >> 8) & 0xFFu));
        zlib.push_back(static_cast<uint8_t>(nlen16 & 0xFFu));
        zlib.push_back(static_cast<uint8_t>((nlen16 >> 8) & 0xFFu));
        zlib.insert(zlib.end(), raw.begin() + static_cast<std::ptrdiff_t>(offset),
                    raw.begin() + static_cast<std::ptrdiff_t>(offset + chunk_len));
        offset += chunk_len;
    }

    const uint32_t adler = (adler_b << 16) | adler_a;
    zlib.push_back(static_cast<uint8_t>((adler >> 24) & 0xFFu));
    zlib.push_back(static_cast<uint8_t>((adler >> 16) & 0xFFu));
    zlib.push_back(static_cast<uint8_t>((adler >> 8) & 0xFFu));
    zlib.push_back(static_cast<uint8_t>(adler & 0xFFu));

    write_chunk("IDAT", zlib.data(), zlib.size());
    write_chunk("IEND", nullptr, 0);

    const bool ok = std::ferror(f) == 0;
    std::fclose(f);
    return ok;
}

struct ZlibInflate {
    const uint8_t *p = nullptr;
    size_t n = 0;
    size_t pos = 0;
    uint32_t bitbuf = 0;
    int bitcnt = 0;
    std::vector<uint8_t> &out;
    bool bad = false;

    ZlibInflate(const uint8_t *d, size_t len, std::vector<uint8_t> &o) : p(d), n(len), out(o) {}

    int bits(int need) {
        while (bitcnt < need) {
            if (pos >= n) { bad = true; return 0; }
            bitbuf |= static_cast<uint32_t>(p[pos++]) << bitcnt;
            bitcnt += 8;
        }
        const int v = static_cast<int>(bitbuf & ((1u << need) - 1u));
        bitbuf >>= need;
        bitcnt -= need;
        return v;
    }

    struct Huff {
        int16_t count[16] = {};
        int16_t sym[288] = {};
    };

    static void build(Huff &h, const uint8_t *len, int nsym) {
        std::memset(&h, 0, sizeof(h));
        int offs[16] = {};
        for (int i = 0; i < nsym; ++i) h.count[len[i]]++;
        h.count[0] = 0;
        for (int i = 1; i < 16; ++i) offs[i] = offs[i - 1] + h.count[i - 1];
        for (int i = 0; i < nsym; ++i) {
            if (len[i]) h.sym[offs[len[i]]++] = static_cast<int16_t>(i);
        }
    }

    int decode(const Huff &h) {
        int code = 0, first = 0, index = 0;
        for (int len = 1; len < 16; ++len) {
            code |= bits(1);
            const int count = h.count[len];
            if (code - count < first) return h.sym[index + (code - first)];
            index += count;
            first += count;
            first <<= 1;
            code <<= 1;
            if (bad) return -1;
        }
        bad = true;
        return -1;
    }

    bool codes(const Huff &lit, const Huff &dist) {
        static constexpr uint16_t lbase[29] = {
            3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258
        };
        static constexpr uint8_t lext[29] = {
            0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0
        };
        static constexpr uint16_t dbase[30] = {
            1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,
            1025,1537,2049,3073,4097,6145,8193,12289,16385,24577
        };
        static constexpr uint8_t dext[30] = {
            0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13
        };
        constexpr size_t kMaxOut = 256u << 20;  // 256 MB (supports 8192x4096 RGBA32)
        for (;;) {
            int sym = decode(lit);
            if (bad || sym < 0) return false;
            if (sym < 256) {
                if (out.size() >= kMaxOut) return false;
                out.push_back(static_cast<uint8_t>(sym));
                continue;
            }
            if (sym == 256) return true;
            sym -= 257;
            if (sym >= 29) return false;
            const int len = lbase[sym] + bits(lext[sym]);
            const int ds = decode(dist);
            if (bad || ds < 0 || ds >= 30) return false;
            const size_t d = dbase[ds] + bits(dext[ds]);
            if (bad || d == 0 || d > out.size() || out.size() + static_cast<size_t>(len) > kMaxOut) return false;
            for (int i = 0; i < len; ++i) {
                out.push_back(out[out.size() - d]);
            }
        }
    }

    bool run() {
        if (n < 2 || (p[0] & 0x0Fu) != 8 || (((p[0] << 8) | p[1]) % 31) != 0 || (p[1] & 0x20u)) {
            return false;
        }
        pos = 2;
        int last = 0;
        do {
            last = bits(1);
            const int type = bits(2);
            if (bad) return false;
            if (type == 0) {
                bitbuf = 0;
                bitcnt = 0;
                if (pos + 4 > n) return false;
                const unsigned len = p[pos] | (static_cast<unsigned>(p[pos + 1]) << 8);
                pos += 4;
                if (pos + len > n) return false;
                out.insert(out.end(), p + pos, p + pos + len);
                pos += len;
            } else if (type == 1) {
                static Huff lit, dist;
                static bool built = false;
                if (!built) {
                    uint8_t l[288];
                    for (int i = 0; i < 144; ++i) l[i] = 8;
                    for (int i = 144; i < 256; ++i) l[i] = 9;
                    for (int i = 256; i < 280; ++i) l[i] = 7;
                    for (int i = 280; i < 288; ++i) l[i] = 8;
                    build(lit, l, 288);
                    uint8_t dl[30];
                    for (uint8_t &x : dl) x = 5;
                    build(dist, dl, 30);
                    built = true;
                }
                if (!codes(lit, dist)) return false;
            } else if (type == 2) {
                const int nlen = bits(5) + 257;
                const int ndist = bits(5) + 1;
                const int ncode = bits(4) + 4;
                static constexpr uint8_t order[19] = {
                    16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15
                };
                uint8_t lens[320] = {};
                for (int i = 0; i < ncode; ++i) lens[order[i]] = static_cast<uint8_t>(bits(3));
                Huff lencode;
                build(lencode, lens, 19);
                uint8_t all[320] = {};
                int i = 0;
                while (i < nlen + ndist) {
                    const int sym = decode(lencode);
                    if (bad || sym < 0) return false;
                    if (sym < 16) {
                        all[i++] = static_cast<uint8_t>(sym);
                        continue;
                    }
                    int rep = 0;
                    uint8_t val = 0;
                    if (sym == 16) {
                        if (i == 0) return false;
                        val = all[i - 1];
                        rep = 3 + bits(2);
                    } else if (sym == 17) {
                        rep = 3 + bits(3);
                    } else {
                        rep = 11 + bits(7);
                    }
                    if (i + rep > nlen + ndist) return false;
                    while (rep--) all[i++] = val;
                }
                Huff lit, dist;
                build(lit, all, nlen);
                build(dist, all + nlen, ndist);
                if (!codes(lit, dist)) return false;
            } else {
                return false;
            }
        } while (!last);
        return !bad;
    }
};

uint8_t paeth_predictor(int a, int b, int c) {
    const int p = a + b - c;
    const int pa = std::abs(p - a);
    const int pb = std::abs(p - b);
    const int pc = std::abs(p - c);
    if (pa <= pb && pa <= pc) return static_cast<uint8_t>(a);
    if (pb <= pc) return static_cast<uint8_t>(b);
    return static_cast<uint8_t>(c);
}

bool read_png_rgba(const std::string &path_utf8, uint32_t &out_w, uint32_t &out_h,
                   std::vector<uint8_t> &out_rgba) {
    FILE *f = host_fopen(path_utf8.c_str(), "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    const long sz = std::ftell(f);
    if (sz < 33) { std::fclose(f); return false; }
    std::fseek(f, 0, SEEK_SET);
    std::vector<uint8_t> png(static_cast<size_t>(sz));
    const bool read_ok = std::fread(png.data(), 1, png.size(), f) == png.size();
    std::fclose(f);
    if (!read_ok) return false;

    static constexpr uint8_t kSig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    if (std::memcmp(png.data(), kSig, 8) != 0) return false;

    auto be32 = [&](size_t at) -> uint32_t {
        return (static_cast<uint32_t>(png[at]) << 24) |
               (static_cast<uint32_t>(png[at + 1]) << 16) |
               (static_cast<uint32_t>(png[at + 2]) << 8) |
               static_cast<uint32_t>(png[at + 3]);
    };

    uint32_t w = 0, h = 0;
    int depth = 0, color = 0;
    std::vector<uint8_t> idat;
    uint8_t pal[256][4];
    for (int i = 0; i < 256; ++i) {
        pal[i][0] = pal[i][1] = pal[i][2] = 0;
        pal[i][3] = 255;
    }

    for (size_t at = 8; at + 12 <= png.size();) {
        const uint32_t len = be32(at);
        if (len > png.size() - at - 12) return false;
        const char *type = reinterpret_cast<const char *>(&png[at + 4]);
        const uint8_t *data = &png[at + 8];
        if (std::memcmp(type, "IHDR", 4) == 0 && len >= 13) {
            w = be32(at + 8);
            h = be32(at + 12);
            depth = data[8];
            color = data[9];
            if (data[10] != 0 || data[11] != 0 || data[12] != 0) return false;  // non-interlaced only
        } else if (std::memcmp(type, "PLTE", 4) == 0) {
            for (uint32_t i = 0; i < len / 3 && i < 256; ++i) {
                pal[i][0] = data[i * 3];
                pal[i][1] = data[i * 3 + 1];
                pal[i][2] = data[i * 3 + 2];
            }
        } else if (std::memcmp(type, "tRNS", 4) == 0 && color == 3) {
            for (uint32_t i = 0; i < len && i < 256; ++i) {
                pal[i][3] = data[i];
            }
        } else if (std::memcmp(type, "IDAT", 4) == 0) {
            idat.insert(idat.end(), data, data + len);
        } else if (std::memcmp(type, "IEND", 4) == 0) {
            break;
        }
        at += 12 + len;
    }

    if (w == 0 || h == 0 || w > 8192 || h > 8192) return false;
    int channels = 0;
    switch (color) {
        case 0: channels = 1; break;
        case 2: channels = 3; break;
        case 3: channels = 1; break;
        case 4: channels = 2; break;
        case 6: channels = 4; break;
        default: return false;
    }
    if (depth != 8 && depth != 16 && !(color == 3 && (depth == 1 || depth == 2 || depth == 4))) {
        return false;
    }

    const size_t bpp_bits = static_cast<size_t>(channels) * static_cast<size_t>(depth);
    const size_t stride = (static_cast<size_t>(w) * bpp_bits + 7u) / 8u;
    const size_t bpp = std::max<size_t>(1, bpp_bits / 8u);

    std::vector<uint8_t> raw;
    raw.reserve((stride + 1u) * static_cast<size_t>(h));
    ZlibInflate z(idat.data(), idat.size(), raw);
    if (!z.run() || raw.size() < (stride + 1u) * static_cast<size_t>(h)) return false;

    out_w = w;
    out_h = h;
    out_rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4u, 255);

    std::vector<uint8_t> prev(stride, 0), cur(stride, 0);
    for (uint32_t y = 0; y < h; ++y) {
        const uint8_t *src = &raw[static_cast<size_t>(y) * (stride + 1u)];
        const uint8_t filter = src[0];
        const uint8_t *row = src + 1;
        for (size_t i = 0; i < stride; ++i) {
            const uint8_t a = (i >= bpp) ? cur[i - bpp] : 0;
            const uint8_t b = prev[i];
            const uint8_t c = (i >= bpp) ? prev[i - bpp] : 0;
            uint8_t v = row[i];
            switch (filter) {
                case 0: break;
                case 1: v = static_cast<uint8_t>(v + a); break;
                case 2: v = static_cast<uint8_t>(v + b); break;
                case 3: v = static_cast<uint8_t>(v + ((static_cast<int>(a) + static_cast<int>(b)) >> 1)); break;
                case 4: v = static_cast<uint8_t>(v + paeth_predictor(a, b, c)); break;
                default: return false;
            }
            cur[i] = v;
        }
        uint8_t *dst = &out_rgba[static_cast<size_t>(y) * static_cast<size_t>(w) * 4u];
        const size_t step = (depth == 16) ? 2u : 1u;
        for (uint32_t x = 0; x < w; ++x) {
            uint8_t *px = dst + static_cast<size_t>(x) * 4u;
            if (color == 6) {
                px[0] = cur[x * 4 * step];
                px[1] = cur[(x * 4 + 1) * step];
                px[2] = cur[(x * 4 + 2) * step];
                px[3] = cur[(x * 4 + 3) * step];
            } else if (color == 2) {
                px[0] = cur[x * 3 * step];
                px[1] = cur[(x * 3 + 1) * step];
                px[2] = cur[(x * 3 + 2) * step];
                px[3] = 255;
            } else if (color == 4) {
                const uint8_t g = cur[x * 2 * step];
                px[0] = px[1] = px[2] = g;
                px[3] = cur[(x * 2 + 1) * step];
            } else if (color == 0) {
                const uint8_t g = cur[x * step];
                px[0] = px[1] = px[2] = g;
                px[3] = 255;
            } else if (color == 3) {
                uint8_t idx = 0;
                if (depth == 8) {
                    idx = cur[x];
                } else {
                    const uint32_t bit_pos = x * static_cast<uint32_t>(depth);
                    const uint8_t byte = cur[bit_pos >> 3];
                    const uint32_t shift = 8u - static_cast<uint32_t>(depth) - (bit_pos & 7u);
                    idx = static_cast<uint8_t>((byte >> shift) & ((1u << depth) - 1u));
                }
                std::memcpy(px, pal[idx], 4);
            }
        }
        prev.swap(cur);
    }
    return true;
}

// Bilinear RGBA8 resample
std::vector<uint8_t> resample_rgba_bilinear(const uint8_t *src, uint32_t sw, uint32_t sh,
                                            uint32_t dw, uint32_t dh) {
    std::vector<uint8_t> dst(static_cast<size_t>(dw) * static_cast<size_t>(dh) * 4u, 0);
    if (!src || sw == 0 || sh == 0 || dw == 0 || dh == 0) return dst;
    if (sw == dw && sh == dh) {
        std::memcpy(dst.data(), src, dst.size());
        return dst;
    }
    const float sx_scale = static_cast<float>(sw) / static_cast<float>(dw);
    const float sy_scale = static_cast<float>(sh) / static_cast<float>(dh);
    for (uint32_t y = 0; y < dh; ++y) {
        const float fy = (static_cast<float>(y) + 0.5f) * sy_scale - 0.5f;
        const int y0 = std::clamp(static_cast<int>(std::floor(fy)), 0, static_cast<int>(sh) - 1);
        const int y1 = std::min(y0 + 1, static_cast<int>(sh) - 1);
        const float wy = clampf(fy - static_cast<float>(y0), 0.0f, 1.0f);
        for (uint32_t x = 0; x < dw; ++x) {
            const float fx = (static_cast<float>(x) + 0.5f) * sx_scale - 0.5f;
            const int x0 = std::clamp(static_cast<int>(std::floor(fx)), 0, static_cast<int>(sw) - 1);
            const int x1 = std::min(x0 + 1, static_cast<int>(sw) - 1);
            const float wx = clampf(fx - static_cast<float>(x0), 0.0f, 1.0f);

            const uint8_t *p00 = src + (static_cast<size_t>(y0) * sw + static_cast<size_t>(x0)) * 4u;
            const uint8_t *p10 = src + (static_cast<size_t>(y0) * sw + static_cast<size_t>(x1)) * 4u;
            const uint8_t *p01 = src + (static_cast<size_t>(y1) * sw + static_cast<size_t>(x0)) * 4u;
            const uint8_t *p11 = src + (static_cast<size_t>(y1) * sw + static_cast<size_t>(x1)) * 4u;

            uint8_t *out = dst.data() + (static_cast<size_t>(y) * dw + static_cast<size_t>(x)) * 4u;
            for (int c = 0; c < 4; ++c) {
                const float top = static_cast<float>(p00[c]) * (1.0f - wx) + static_cast<float>(p10[c]) * wx;
                const float bot = static_cast<float>(p01[c]) * (1.0f - wx) + static_cast<float>(p11[c]) * wx;
                out[c] = clamp_u8(top * (1.0f - wy) + bot * wy);
            }
        }
    }
    return dst;
}

// ============================================================================
// Minimal JSON escaper & recursive-descent parser (for design.json & bindings)
// ============================================================================

std::string json_escape(std::string_view s) {
    std::string out;
    out.reserve(s.size() + 2);
    out.push_back('"');
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20u) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned char>(c));
                    out += buf;
                } else {
                    out.push_back(c);
                }
                break;
        }
    }
    out.push_back('"');
    return out;
}

struct JsonVal {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    bool b = false;
    double num = 0.0;
    std::string str;
    std::vector<JsonVal> arr;
    std::vector<std::pair<std::string, JsonVal>> obj;

    const JsonVal *find(std::string_view key) const {
        if (type != Object) return nullptr;
        for (const auto &kv : obj) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }
    std::string as_str(const std::string &def = {}) const { return type == String ? str : def; }
    double as_num(double def = 0.0) const { return type == Number ? num : def; }
    bool as_bool(bool def = false) const { return type == Bool ? b : def; }
};

struct JsonParser {
    const char *p = nullptr;
    const char *end = nullptr;

    void skip_ws() {
        while (p < end && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) ++p;
    }

    bool parse_string(std::string &out) {
        skip_ws();
        if (p >= end || *p != '"') return false;
        ++p;
        out.clear();
        while (p < end && *p != '"') {
            if (*p == '\\') {
                ++p;
                if (p >= end) return false;
                switch (*p) {
                    case '"':  out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/':  out.push_back('/'); break;
                    case 'n':  out.push_back('\n'); break;
                    case 'r':  out.push_back('\r'); break;
                    case 't':  out.push_back('\t'); break;
                    case 'u':
                        if (p + 4 < end) {
                            unsigned code = 0;
                            for (int i = 1; i <= 4; ++i) {
                                code <<= 4;
                                const char h = p[i];
                                if (h >= '0' && h <= '9') code |= static_cast<unsigned>(h - '0');
                                else if (h >= 'a' && h <= 'f') code |= static_cast<unsigned>(h - 'a' + 10);
                                else if (h >= 'A' && h <= 'F') code |= static_cast<unsigned>(h - 'A' + 10);
                            }
                            out.push_back(static_cast<char>(code & 0xFFu));
                            p += 4;
                        }
                        break;
                    default: out.push_back(*p); break;
                }
                ++p;
            } else {
                out.push_back(*p++);
            }
        }
        if (p >= end || *p != '"') return false;
        ++p;
        return true;
    }

    bool parse_value(JsonVal &v) {
        skip_ws();
        if (p >= end) return false;
        if (*p == '"') {
            v.type = JsonVal::String;
            return parse_string(v.str);
        }
        if (*p == '{') {
            v.type = JsonVal::Object;
            ++p;
            skip_ws();
            if (p < end && *p == '}') { ++p; return true; }
            for (;;) {
                std::string k;
                if (!parse_string(k)) return false;
                skip_ws();
                if (p >= end || *p != ':') return false;
                ++p;
                JsonVal child;
                if (!parse_value(child)) return false;
                v.obj.emplace_back(std::move(k), std::move(child));
                skip_ws();
                if (p < end && *p == ',') { ++p; continue; }
                if (p < end && *p == '}') { ++p; return true; }
                return false;
            }
        }
        if (*p == '[') {
            v.type = JsonVal::Array;
            ++p;
            skip_ws();
            if (p < end && *p == ']') { ++p; return true; }
            for (;;) {
                JsonVal child;
                if (!parse_value(child)) return false;
                v.arr.push_back(std::move(child));
                skip_ws();
                if (p < end && *p == ',') { ++p; continue; }
                if (p < end && *p == ']') { ++p; return true; }
                return false;
            }
        }
        if (end - p >= 4 && std::memcmp(p, "true", 4) == 0) {
            v.type = JsonVal::Bool; v.b = true; p += 4; return true;
        }
        if (end - p >= 5 && std::memcmp(p, "false", 5) == 0) {
            v.type = JsonVal::Bool; v.b = false; p += 5; return true;
        }
        if (end - p >= 4 && std::memcmp(p, "null", 4) == 0) {
            v.type = JsonVal::Null; p += 4; return true;
        }
        char *num_end = nullptr;
        const double val = std::strtod(p, &num_end);
        if (num_end == p) return false;
        v.type = JsonVal::Number;
        v.num = val;
        p = num_end;
        return true;
    }
};

bool parse_json(std::string_view text, JsonVal &out) {
    JsonParser parser{text.data(), text.data() + text.size()};
    return parser.parse_value(out);
}

bool read_text_file(const std::filesystem::path &p, std::string &out) {
    std::ifstream in(p, std::ios::binary);
    if (!in) return false;
    std::ostringstream ss;
    ss << in.rdbuf();
    out = ss.str();
    return true;
}

bool write_text_file(const std::filesystem::path &p, const std::string &text) {
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    return static_cast<bool>(out);
}

// Case-insensitive path lookup under root for retail DATA/CAR/... and DATA/RES/...
bool find_case_insensitive_file(const std::filesystem::path &root,
                                std::initializer_list<std::string_view> components,
                                std::filesystem::path &out) {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path cur = root;
    if (!fs::exists(cur, ec)) return false;

    for (std::string_view comp : components) {
        const fs::path exact = cur / host_path(comp);
        if (fs::exists(exact, ec)) {
            cur = exact;
            continue;
        }
        const std::string want = to_lower_ascii(comp);
        bool matched = false;
        for (fs::directory_iterator it(cur, ec), end; !ec && it != end; it.increment(ec)) {
            if (to_lower_ascii(host_path_utf8(it->path().filename())) == want) {
                cur = it->path();
                matched = true;
                break;
            }
        }
        if (!matched) return false;
    }
    if (!fs::is_regular_file(cur, ec)) return false;
    out = cur;
    return true;
}

// Filter out wheels, tires, shadow proxies, and collision shells; keep 100% of body panels.
bool is_excluded_car_part(std::string_view name) {
    const std::string low = to_lower_ascii(name);
    static constexpr std::string_view kExcluded[] = {
        "wheel", "tire", "tyre", "rim", "hubcap",
        "shadow", "shad", "shdw", "proxy", "coll", "bbox"
    };
    for (std::string_view tok : kExcluded) {
        if (low.find(tok) != std::string::npos) return true;
    }
    return false;
}

// Procedural finish color evaluator at pixel (x, y) with UV (u, v).
void eval_finish_pixel(FinishKind finish, uint32_t base_rgba,
                       uint32_t x, uint32_t y, float u, float v,
                       uint8_t out[4]) {
    const float br = static_cast<float>(rgba_r(base_rgba));
    const float bg = static_cast<float>(rgba_g(base_rgba));
    const float bb = static_cast<float>(rgba_b(base_rgba));
    const uint8_t ba = rgba_a(base_rgba);

    switch (finish) {
        case FinishKind::Solid:
        default:
            out[0] = rgba_r(base_rgba);
            out[1] = rgba_g(base_rgba);
            out[2] = rgba_b(base_rgba);
            out[3] = ba;
            return;

        case FinishKind::Metallic: {
            const float flake = (hash2f(static_cast<int>(x), static_cast<int>(y), 11u) - 0.5f) * 28.0f;
            const float sheen = 0.90f + 0.22f * std::sin((u * 2.0f + v) * kPi);
            out[0] = clamp_u8(br * sheen + flake + 8.0f);
            out[1] = clamp_u8(bg * sheen + flake + 8.0f);
            out[2] = clamp_u8(bb * sheen + flake + 10.0f);
            out[3] = ba;
            return;
        }

        case FinishKind::Matte: {
            const float lum = 0.299f * br + 0.587f * bg + 0.114f * bb;
            const float grain = (hash2f(static_cast<int>(x), static_cast<int>(y), 23u) - 0.5f) * 8.0f;
            const float sat = 0.82f;
            const float dim = 0.90f;
            out[0] = clamp_u8((lum + (br - lum) * sat) * dim + grain);
            out[1] = clamp_u8((lum + (bg - lum) * sat) * dim + grain);
            out[2] = clamp_u8((lum + (bb - lum) * sat) * dim + grain);
            out[3] = ba;
            return;
        }

        case FinishKind::Pearl: {
            const float phase = (u * 1.4f + v * 0.9f) * kPi * 2.0f;
            const float ir = 26.0f * std::sin(phase);
            const float ig = 26.0f * std::sin(phase + 2.0943951f);
            const float ib = 26.0f * std::sin(phase + 4.1887902f);
            const float flake = (hash2f(static_cast<int>(x), static_cast<int>(y), 37u) - 0.5f) * 14.0f;
            out[0] = clamp_u8(br * 0.92f + ir + flake + 14.0f);
            out[1] = clamp_u8(bg * 0.92f + ig + flake + 14.0f);
            out[2] = clamp_u8(bb * 0.92f + ib + flake + 16.0f);
            out[3] = ba;
            return;
        }

        case FinishKind::Chrome: {
            const float band = std::sin(v * kPi * 4.0f + std::sin(u * kPi * 2.0f) * 0.5f);
            const float env = clampf(0.55f + 0.45f * band, 0.15f, 1.0f);
            const float mirror = env * 255.0f;
            out[0] = clamp_u8(mirror * 0.72f + br * 0.28f);
            out[1] = clamp_u8(mirror * 0.74f + bg * 0.26f);
            out[2] = clamp_u8(mirror * 0.78f + bb * 0.22f);
            out[3] = ba;
            return;
        }

        case FinishKind::Rust: {
            const float n = fbm_2d(u * 14.0f, v * 14.0f);
            const float edge_bias = clampf(v * 0.35f, 0.0f, 0.35f);
            const float rust_t = clampf((n + edge_bias - 0.52f) * 3.2f, 0.0f, 1.0f);
            const float dark_n = fbm_2d(u * 32.0f + 7.1f, v * 32.0f + 3.4f);
            const float rr = 112.0f + dark_n * 54.0f;
            const float rg = 50.0f + dark_n * 26.0f;
            const float rb = 24.0f + dark_n * 14.0f;
            out[0] = clamp_u8(br * (1.0f - rust_t) + rr * rust_t);
            out[1] = clamp_u8(bg * (1.0f - rust_t) + rg * rust_t);
            out[2] = clamp_u8(bb * (1.0f - rust_t) + rb * rust_t);
            out[3] = ba;
            return;
        }
    }
}

// Procedural decal/shape coverage in local normalized coordinates lx, ly in [-0.5, 0.5].
// Returns alpha coverage in [0, 1].
float eval_procedural_shape(std::string_view shape, float lx, float ly) {
    if (lx < -0.5f || lx > 0.5f || ly < -0.5f || ly > 0.5f) return 0.0f;

    if (shape == "rect" || shape == "stripe") {
        return 1.0f;
    }
    if (shape == "slant_stripe") {
        const float sx = lx + ly * 0.45f;
        return (std::fabs(sx) <= 0.32f) ? 1.0f : 0.0f;
    }
    if (shape == "circle") {
        const float r2 = lx * lx + ly * ly;
        if (r2 >= 0.25f) return 0.0f;
        const float r = std::sqrt(r2);
        return clampf((0.5f - r) * 40.0f, 0.0f, 1.0f);
    }
    if (shape == "chevron") {
        const float v_shift = std::fabs(lx) * 0.75f - 0.18f;
        const float d = std::fabs(ly - v_shift);
        return (d <= 0.16f) ? 1.0f : 0.0f;
    }
    if (shape == "hood_vent") {
        // 4 angled louver slats inside a rounded frame
        if (std::fabs(lx) > 0.46f || std::fabs(ly) > 0.46f) return 0.0f;
        const bool border = (std::fabs(lx) > 0.41f || std::fabs(ly) > 0.41f);
        if (border) return 1.0f;
        const float slot = std::fmod((ly + 0.40f) * 5.0f, 1.0f);
        return (slot < 0.45f) ? 0.92f : 0.18f;
    }
    if (shape == "number_plate") {
        // Racing roundel / square plate with crisp double border
        if (std::fabs(lx) > 0.48f || std::fabs(ly) > 0.48f) return 0.0f;
        const bool outer = (std::fabs(lx) > 0.43f || std::fabs(ly) > 0.43f);
        const bool inner_gap = (std::fabs(lx) > 0.39f || std::fabs(ly) > 0.39f);
        if (outer) return 1.0f;
        if (inner_gap) return 0.2f;
        return 0.95f;
    }
    return 1.0f;
}

inline void alpha_blend_over(uint8_t dst[4], uint8_t sr, uint8_t sg, uint8_t sb, float sa) {
    if (sa <= 0.0f) return;
    if (sa >= 0.999f) {
        dst[0] = sr;
        dst[1] = sg;
        dst[2] = sb;
        dst[3] = 255;
        return;
    }
    const float inv = 1.0f - sa;
    dst[0] = clamp_u8(static_cast<float>(sr) * sa + static_cast<float>(dst[0]) * inv);
    dst[1] = clamp_u8(static_cast<float>(sg) * sa + static_cast<float>(dst[1]) * inv);
    dst[2] = clamp_u8(static_cast<float>(sb) * sa + static_cast<float>(dst[2]) * inv);
    dst[3] = 255;
}

void draw_line_rgba(std::vector<uint8_t> &rgba, uint32_t w, uint32_t h,
                    int x0, int y0, int x1, int y1, uint32_t color) {
    const uint8_t cr = rgba_r(color), cg = rgba_g(color), cb = rgba_b(color);
    const float ca = static_cast<float>(rgba_a(color)) / 255.0f;
    int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        if (x0 >= 0 && x0 < static_cast<int>(w) && y0 >= 0 && y0 < static_cast<int>(h)) {
            uint8_t *px = rgba.data() + (static_cast<size_t>(y0) * w + static_cast<size_t>(x0)) * 4u;
            alpha_blend_over(px, cr, cg, cb, ca);
        }
        if (x0 == x1 && y0 == y1) break;
        const int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

uint32_t fnv1a_32(std::string_view s, uint32_t seed = 2166136261u) {
    uint32_t h = seed;
    for (unsigned char c : s) {
        h ^= c;
        h *= 16777619u;
    }
    return h ? h : 1u;
}

bool ray_aabb_intersect(const float orig[3], const float inv_dir[3],
                        const float bmin[3], const float bmax[3],
                        float t_max, float &out_tmin) {
    float tmin = 0.0f;
    float tmax = t_max;
    for (int i = 0; i < 3; ++i) {
        float t0 = (bmin[i] - orig[i]) * inv_dir[i];
        float t1 = (bmax[i] - orig[i]) * inv_dir[i];
        if (t0 > t1) std::swap(t0, t1);
        tmin = std::max(tmin, t0);
        tmax = std::min(tmax, t1);
        if (tmax < tmin) return false;
    }
    out_tmin = tmin;
    return true;
}

bool ray_triangle_mt(const float orig[3], const float dir[3],
                     const MeshTriangle &tri, float t_max,
                     float &out_t, float &out_b1, float &out_b2) {
    float e1[3], e2[3];
    v3_sub(tri.v[1], tri.v[0], e1);
    v3_sub(tri.v[2], tri.v[0], e2);
    float pvec[3];
    v3_cross(dir, e2, pvec);
    const float det = v3_dot(e1, pvec);
    if (std::fabs(det) < 1e-8f) return false;
    const float inv_det = 1.0f / det;

    float tvec[3];
    v3_sub(orig, tri.v[0], tvec);
    const float u = v3_dot(tvec, pvec) * inv_det;
    if (u < -1e-5f || u > 1.0f + 1e-5f) return false;

    float qvec[3];
    v3_cross(tvec, e1, qvec);
    const float v = v3_dot(dir, qvec) * inv_det;
    if (v < -1e-5f || u + v > 1.0f + 1e-5f) return false;

    const float t = v3_dot(e2, qvec) * inv_det;
    if (t <= 1e-4f || t >= t_max) return false;

    out_t = t;
    out_b1 = clampf(u, 0.0f, 1.0f);
    out_b2 = clampf(v, 0.0f, 1.0f);
    return true;
}

}  // namespace

// ============================================================================
// Enum string conversions
// ============================================================================

const char *camera_preset_name(CameraPreset preset) {
    switch (preset) {
        case CameraPreset::Hero34:      return "Hero34";
        case CameraPreset::Left:        return "Left";
        case CameraPreset::Right:       return "Right";
        case CameraPreset::FrontBumper: return "FrontBumper";
        case CameraPreset::RearBumper:  return "RearBumper";
        case CameraPreset::TopRoof:     return "TopRoof";
        case CameraPreset::Hood:        return "Hood";
        default:                        return "Hero34";
    }
}

const char *finish_kind_name(FinishKind finish) {
    switch (finish) {
        case FinishKind::Solid:    return "Solid";
        case FinishKind::Metallic: return "Metallic";
        case FinishKind::Matte:    return "Matte";
        case FinishKind::Pearl:    return "Pearl";
        case FinishKind::Chrome:   return "Chrome";
        case FinishKind::Rust:     return "Rust";
        default:                   return "Solid";
    }
}

const char *tool_kind_name(ToolKind tool) {
    switch (tool) {
        case ToolKind::Brush:      return "Brush";
        case ToolKind::Fill:       return "Fill";
        case ToolKind::Decal:      return "Decal";
        case ToolKind::Eyedropper: return "Eyedropper";
        default:                   return "Brush";
    }
}

FinishKind finish_kind_from_name(std::string_view name) {
    const std::string low = to_lower_ascii(name);
    if (low == "metallic") return FinishKind::Metallic;
    if (low == "matte")    return FinishKind::Matte;
    if (low == "pearl")    return FinishKind::Pearl;
    if (low == "chrome")   return FinishKind::Chrome;
    if (low == "rust")     return FinishKind::Rust;
    return FinishKind::Solid;
}

ToolKind tool_kind_from_name(std::string_view name) {
    const std::string low = to_lower_ascii(name);
    if (low == "fill")       return ToolKind::Fill;
    if (low == "decal")      return ToolKind::Decal;
    if (low == "eyedropper") return ToolKind::Eyedropper;
    return ToolKind::Brush;
}

// ============================================================================
// Studio Singleton & Lifecycle
// ============================================================================

Studio &Studio::instance() {
    static Studio s;
    return s;
}

void Studio::set_user_data_root(const std::string &utf8_root) {
    user_data_root_override_ = utf8_root;
}

void Studio::set_game_data_root(const std::string &utf8_root) {
    game_data_root_override_ = utf8_root;
}

std::string Studio::user_data_root() const {
    if (!user_data_root_override_.empty()) return user_data_root_override_;
    if (const char *env = std::getenv("EOD_USER_DATA_DIR"); env && *env) return env;
#if defined(_WIN32)
    if (const char *local_app = std::getenv("LOCALAPPDATA"); local_app && *local_app) {
        return host_path_utf8(host_path(local_app) / "EveOfDestruction");
    }
#elif defined(__APPLE__)
    if (const char *home = std::getenv("HOME"); home && *home) {
        return host_path_utf8(host_path(home) / "Library" / "Application Support" / "TDEODRecomp");
    }
#else
    if (const char *xdg = std::getenv("XDG_DATA_HOME"); xdg && *xdg) {
        return host_path_utf8(host_path(xdg) / "eod-recomp");
    }
    if (const char *home = std::getenv("HOME"); home && *home) {
        return host_path_utf8(host_path(home) / ".local" / "share" / "eod-recomp");
    }
#endif
    std::error_code ec;
    return host_path_utf8(std::filesystem::current_path(ec));
}

std::string Studio::game_data_root() const {
    if (!game_data_root_override_.empty()) return game_data_root_override_;
    if (const char *env = std::getenv("EOD_DATA_DIR"); env && *env) return env;
    std::error_code ec;
    return host_path_utf8(std::filesystem::current_path(ec));
}

bool Studio::open(uint32_t vehicle_id, int garage_slot, const std::string &car_stem, uint32_t model_handle) {
    open_ = true;
    vehicle_id_ = vehicle_id;
    garage_slot_ = garage_slot;
    car_stem_ = sanitize_stem(car_stem);
    model_handle_ = model_handle;
    livery_id_ = fnv1a_32(car_stem_ + "#" + std::to_string(vehicle_id_) + "#" + std::to_string(garage_slot_));
    design_id_ = "slot_" + std::to_string(garage_slot_ >= 0 ? garage_slot_ : 0) + "_v" + std::to_string(vehicle_id_);

    if (width_ == 0 || height_ == 0) {
        width_ = kDefaultWidth;
        height_ = kDefaultHeight;
    }
    canvas_.assign(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u, 255);
    layers_.clear();
    layer_rasters_.clear();
    next_layer_id_ = 1;
    reset_history();
    last_hit_ = {};
    dirty_ = false;
    preview_override_active_ = false;

    populate_stock_paints();
    load_car_mesh_from_archive(car_stem_);
    set_camera_preset(CameraPreset::Hero34, true);

    // Attempt to load an existing bound design; otherwise initialize with a clean solid base coat.
    bool loaded_existing = false;
    {
        const std::filesystem::path bindings_path = host_path(user_data_root()) / "liveries" / "garage_bindings.json";
        std::string txt;
        JsonVal root;
        if (read_text_file(bindings_path, txt) && parse_json(txt, root)) {
            const std::string key = std::to_string(vehicle_id_) + ":" + std::to_string(garage_slot_);
            if (const JsonVal *bindings = root.find("bindings")) {
                if (const JsonVal *entry = bindings->find(key)) {
                    const std::string saved_stem = entry->find("car_stem") ? entry->find("car_stem")->as_str(car_stem_) : car_stem_;
                    const std::string saved_id = entry->find("design_id") ? entry->find("design_id")->as_str() : std::string();
                    if (!saved_id.empty() && load_design(saved_stem, saved_id)) {
                        loaded_existing = true;
                    }
                }
            }
        }
    }

    if (!loaded_existing) {
        Layer base;
        base.id = next_layer_id_++;
        base.name = "Base Coat";
        base.kind = "fill";
        base.visible = true;
        base.color_rgba = 0x2B2D42FFu;
        base.finish = FinishKind::Solid;
        base.opacity = 1.0f;
        layers_.push_back(std::move(base));
        composite_and_upload();
    }

    if (model_handle_ != UINT32_MAX && livery_id_ != 0) {
        native::bind_model_livery(model_handle_, livery_id_);
    }
    return true;
}

void Studio::close(bool save_changes) {
    if (!open_) return;
    if (preview_override_active_) {
        preview_override_active_ = false;
        composite_and_upload();
    }
    if (save_changes) {
        save_current();
    } else if (livery_id_ != 0) {
        native::clear_livery_texture(livery_id_);
    }
    open_ = false;
}

// ============================================================================
// Mesh Loading & CPU BVH
// ============================================================================

bool Studio::load_car_mesh_from_archive(const std::string &car_stem) {
    const std::string clean = sanitize_stem(car_stem);
    const std::filesystem::path root = host_path(game_data_root());
    std::filesystem::path archive_path;

    const std::string cand1 = clean + ".CAR";
    const std::string cand2 = archive_name_83(clean) + ".CAR";
    bool found = find_case_insensitive_file(root, {"DATA", "CAR", cand1}, archive_path);
    if (!found && cand2 != cand1) {
        found = find_case_insensitive_file(root, {"DATA", "CAR", cand2}, archive_path);
    }
    if (!found) {
        return false;
    }

    eod::cooker::Archive arch;
    std::string err;
    if (!arch.open(archive_path, err, false)) {
        return false;
    }

    // Prefer the single highest-detail body LOD (low1.mod -> low0.mod -> lowest lowN.mod) so
    // wireframe & raycast BVH aren't polluted by overlapping LODs; fall back to all body .mods.
    std::vector<const eod::cooker::ArchiveEntry *> targets;
    const eod::cooker::ArchiveEntry *best_low = nullptr;
    int best_low_rank = 1000;
    std::vector<const eod::cooker::ArchiveEntry *> fallback_mods;
    for (const auto &entry : arch.entries()) {
        const std::string low_name = to_lower_ascii(entry.name);
        if (low_name.size() < 4 || low_name.substr(low_name.size() - 4) != ".mod") continue;
        if (is_excluded_car_part(low_name)) continue;
        fallback_mods.push_back(&entry);
        if (low_name == "low1.mod") {
            best_low = &entry;
            best_low_rank = -1;
        } else if (low_name == "low0.mod" && best_low_rank > 0) {
            best_low = &entry;
            best_low_rank = 0;
        } else if (low_name.size() == 8 && low_name.compare(0, 3, "low") == 0 &&
                   low_name[3] >= '0' && low_name[3] <= '9') {
            const int rank = 1 + (low_name[3] - '0');
            if (rank < best_low_rank) {
                best_low = &entry;
                best_low_rank = rank;
            }
        }
    }
    if (best_low) {
        targets.push_back(best_low);
    } else {
        targets = std::move(fallback_mods);
    }

    std::vector<MeshTriangle> loaded;
    for (const auto *entry_ptr : targets) {
        const auto &entry = *entry_ptr;
        const uint8_t *ptr = arch.member_ptr(entry);
        if (!ptr || entry.size == 0) continue;

        eod::cooker::DecodedModel model;
        std::string merr;
        if (!eod::cooker::decode_model_file(ptr, entry.size, model, merr)) continue;

        for (const auto &part : model.parts) {
            if (is_excluded_car_part(part.texture)) continue;
            const std::string pname = part.texture.empty() ? entry.name : (entry.name + ":" + part.texture);
            for (size_t i = 0; i + 2 < part.indices.size(); i += 3) {
                const uint32_t i0 = part.indices[i];
                const uint32_t i1 = part.indices[i + 1];
                const uint32_t i2 = part.indices[i + 2];
                if (i0 >= part.vertices.size() || i1 >= part.vertices.size() || i2 >= part.vertices.size()) continue;
                MeshTriangle mt;
                mt.part_name = pname;
                const uint32_t idx[3] = {i0, i1, i2};
                for (int k = 0; k < 3; ++k) {
                    const auto &mv = part.vertices[idx[k]];
                    std::memcpy(mt.v[k], mv.pos, sizeof(float) * 3);
                    std::memcpy(mt.n[k], mv.normal, sizeof(float) * 3);
                    std::memcpy(mt.uv[k], mv.uv, sizeof(float) * 2);
                }
                loaded.push_back(std::move(mt));
            }
        }
    }

    if (loaded.empty()) return false;
    load_mesh_triangles(loaded);
    return true;
}

void Studio::load_mesh_triangles(const std::vector<MeshTriangle> &tris) {
    triangles_ = tris;
    rebuild_bvh();
    set_camera_preset(active_preset_, true);
}

void Studio::rebuild_bvh() {
    bvh_nodes_.clear();
    bvh_tri_indices_.clear();
    if (triangles_.empty()) {
        model_center_[0] = 0.0f;
        model_center_[1] = 0.5f;
        model_center_[2] = 0.0f;
        model_radius_ = 2.0f;
        return;
    }

    float bmin[3] = {
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max()
    };
    float bmax[3] = {
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest()
    };
    for (const auto &t : triangles_) {
        for (int k = 0; k < 3; ++k) {
            for (int a = 0; a < 3; ++a) {
                bmin[a] = std::min(bmin[a], t.v[k][a]);
                bmax[a] = std::max(bmax[a], t.v[k][a]);
            }
        }
    }
    for (int a = 0; a < 3; ++a) {
        model_center_[a] = 0.5f * (bmin[a] + bmax[a]);
    }
    const float dx = bmax[0] - bmin[0];
    const float dy = bmax[1] - bmin[1];
    const float dz = bmax[2] - bmin[2];
    model_radius_ = std::max(0.25f, 0.5f * std::sqrt(dx * dx + dy * dy + dz * dz));

    bvh_tri_indices_.resize(triangles_.size());
    std::iota(bvh_tri_indices_.begin(), bvh_tri_indices_.end(), 0u);
    bvh_nodes_.reserve(triangles_.size() * 2);
    build_bvh_recursive(0, static_cast<uint32_t>(triangles_.size()));
}

uint32_t Studio::build_bvh_recursive(uint32_t start, uint32_t count) {
    const uint32_t node_idx = static_cast<uint32_t>(bvh_nodes_.size());
    bvh_nodes_.push_back({});

    float bmin[3] = {
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max()
    };
    float bmax[3] = {
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::lowest()
    };
    float cmin[3] = {bmin[0], bmin[1], bmin[2]};
    float cmax[3] = {bmax[0], bmax[1], bmax[2]};

    for (uint32_t i = start; i < start + count; ++i) {
        const auto &t = triangles_[bvh_tri_indices_[i]];
        for (int a = 0; a < 3; ++a) {
            const float c = (t.v[0][a] + t.v[1][a] + t.v[2][a]) * (1.0f / 3.0f);
            cmin[a] = std::min(cmin[a], c);
            cmax[a] = std::max(cmax[a], c);
            for (int k = 0; k < 3; ++k) {
                bmin[a] = std::min(bmin[a], t.v[k][a]);
                bmax[a] = std::max(bmax[a], t.v[k][a]);
            }
        }
    }

    for (int a = 0; a < 3; ++a) {
        bvh_nodes_[node_idx].bmin[a] = bmin[a] - 1e-4f;
        bvh_nodes_[node_idx].bmax[a] = bmax[a] + 1e-4f;
    }

    if (count <= 4) {
        bvh_nodes_[node_idx].first_tri = start;
        bvh_nodes_[node_idx].tri_count = count;
        return node_idx;
    }

    int axis = 0;
    float best_extent = cmax[0] - cmin[0];
    for (int a = 1; a < 3; ++a) {
        const float ext = cmax[a] - cmin[a];
        if (ext > best_extent) {
            best_extent = ext;
            axis = a;
        }
    }

    const uint32_t mid = start + count / 2;
    std::nth_element(
        bvh_tri_indices_.begin() + start,
        bvh_tri_indices_.begin() + mid,
        bvh_tri_indices_.begin() + start + count,
        [&](uint32_t a, uint32_t b) {
            const auto &ta = triangles_[a];
            const auto &tb = triangles_[b];
            const float ca = ta.v[0][axis] + ta.v[1][axis] + ta.v[2][axis];
            const float cb = tb.v[0][axis] + tb.v[1][axis] + tb.v[2][axis];
            return ca < cb;
        });

    const uint32_t left = build_bvh_recursive(start, mid - start);
    const uint32_t right = build_bvh_recursive(mid, start + count - mid);
    bvh_nodes_[node_idx].left = left;
    bvh_nodes_[node_idx].right = right;
    bvh_nodes_[node_idx].tri_count = 0;
    return node_idx;
}

void Studio::populate_stock_paints() {
    stock_paints_.clear();
    const std::filesystem::path root = host_path(game_data_root());
    std::filesystem::path ct_path;
    if (find_case_insensitive_file(root, {"DATA", "RES", "CT.RES"}, ct_path)) {
        eod::cooker::Archive ct;
        std::string err;
        if (ct.open(ct_path, err, false)) {
            for (const auto &entry : ct.entries()) {
                const std::string low = to_lower_ascii(entry.name);
                if (low.size() < 5) continue;
                const std::string ext = low.substr(low.size() - 4);
                if (ext != ".tex" && ext != ".tm0") continue;
                const std::string stem = low.substr(0, low.size() - 4);
                if (stem.empty() || !std::all_of(stem.begin(), stem.end(), [](unsigned char c) { return std::isdigit(c); })) {
                    continue;
                }
                StockPaintInfo info;
                info.vehicle_id = static_cast<uint32_t>(std::strtoul(stem.c_str(), nullptr, 10));
                info.label = "Stock #" + stem;
                info.tex_name = entry.name;
                stock_paints_.push_back(std::move(info));
            }
            std::sort(stock_paints_.begin(), stock_paints_.end(),
                      [](const StockPaintInfo &a, const StockPaintInfo &b) {
                          return a.vehicle_id < b.vehicle_id;
                      });
        }
    }
    if (stock_paints_.empty() && vehicle_id_ != 0) {
        StockPaintInfo fallback;
        fallback.vehicle_id = vehicle_id_;
        fallback.label = "Stock #" + std::to_string(vehicle_id_);
        fallback.tex_name = std::to_string(vehicle_id_) + ".tex";
        stock_paints_.push_back(std::move(fallback));
    }
}

// ============================================================================
// Spherical Orbit Camera + 7 Preset Pivots + BVH Raycast
// ============================================================================

void Studio::set_camera_preset(CameraPreset preset, bool snap) {
    active_preset_ = preset;
    const float R = std::max(0.5f, model_radius_);
    switch (preset) {
        case CameraPreset::Hero34:
            cam_target_yaw_ = 0.62f;
            cam_target_pitch_ = 0.18f;
            cam_target_dist_ = 1.95f * R;
            break;
        case CameraPreset::Left:
            cam_target_yaw_ = -kPi * 0.5f;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.85f * R;
            break;
        case CameraPreset::Right:
            cam_target_yaw_ = kPi * 0.5f;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.85f * R;
            break;
        case CameraPreset::FrontBumper:
            cam_target_yaw_ = 0.0f;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.75f * R;
            break;
        case CameraPreset::RearBumper:
            cam_target_yaw_ = kPi;
            cam_target_pitch_ = 0.10f;
            cam_target_dist_ = 1.75f * R;
            break;
        case CameraPreset::TopRoof:
            cam_target_yaw_ = 0.0f;
            cam_target_pitch_ = 0.70f;
            cam_target_dist_ = 2.05f * R;
            break;
        case CameraPreset::Hood:
            cam_target_yaw_ = 0.0f;
            cam_target_pitch_ = 0.42f;
            cam_target_dist_ = 1.65f * R;
            break;
        default:
            break;
    }
    cam_target_pan_x_ = 0.0f;
    cam_target_pan_y_ = 0.0f;
    if (snap) {
        cam_yaw_ = cam_target_yaw_;
        cam_pitch_ = cam_target_pitch_;
        cam_dist_ = cam_target_dist_;
        cam_pan_x_ = cam_target_pan_x_;
        cam_pan_y_ = cam_target_pan_y_;
    }
}

void Studio::orbit_camera(float delta_yaw_rad, float delta_pitch_rad) {
    cam_target_yaw_ += delta_yaw_rad;
    cam_target_pitch_ = clampf(cam_target_pitch_ + delta_pitch_rad, -0.35f, 1.48f);
}

void Studio::pan_camera(float delta_right, float delta_up) {
    const float limit = model_radius_ * 1.25f;
    cam_target_pan_x_ = clampf(cam_target_pan_x_ + delta_right, -limit, limit);
    cam_target_pan_y_ = clampf(cam_target_pan_y_ + delta_up, -limit, limit);
}

void Studio::zoom_camera(float delta_dist) {
    cam_target_dist_ = clampf(cam_target_dist_ + delta_dist, model_radius_ * 0.9f, model_radius_ * 6.0f);
}

void Studio::tick_camera(float dt_sec) {
    const float dt = clampf(dt_sec, 0.0f, 0.25f);
    const float alpha = 1.0f - std::exp(-12.0f * dt);
    cam_yaw_ += (cam_target_yaw_ - cam_yaw_) * alpha;
    cam_pitch_ += (cam_target_pitch_ - cam_pitch_) * alpha;
    cam_dist_ += (cam_target_dist_ - cam_dist_) * alpha;
    cam_pan_x_ += (cam_target_pan_x_ - cam_pan_x_) * alpha;
    cam_pan_y_ += (cam_target_pan_y_ - cam_pan_y_) * alpha;
}

CameraBasis Studio::get_camera_basis() const {
    CameraBasis cb;
    cb.fov_deg = cam_fov_deg_;

    const float cp = std::cos(cam_pitch_);
    const float sp = std::sin(cam_pitch_);
    const float cy = std::cos(cam_yaw_);
    const float sy = std::sin(cam_yaw_);

    // Unpanned offset vector from center to eye
    const float offset[3] = {
        cam_dist_ * sy * cp,
        cam_dist_ * sp,
        cam_dist_ * cy * cp
    };

    float fwd[3] = {-offset[0], -offset[1], -offset[2]};
    v3_norm(fwd);

    float world_up[3] = {0.0f, 1.0f, 0.0f};
    if (std::fabs(v3_dot(fwd, world_up)) > 0.995f) {
        world_up[0] = 0.0f; world_up[1] = 0.0f; world_up[2] = -1.0f;
    }
    float right[3];
    v3_cross(fwd, world_up, right);
    v3_norm(right);

    float up[3];
    v3_cross(right, fwd, up);
    v3_norm(up);

    for (int i = 0; i < 3; ++i) {
        cb.target[i] = model_center_[i] + right[i] * cam_pan_x_ + up[i] * cam_pan_y_;
        cb.eye[i] = cb.target[i] + offset[i];
        cb.forward[i] = fwd[i];
        cb.right[i] = right[i];
        cb.up[i] = up[i];
    }
    return cb;
}

RayHit Studio::raycast_screen(float norm_x, float norm_y, float aspect) const {
    RayHit result;
    if (bvh_nodes_.empty() || triangles_.empty()) return result;
    const float safe_aspect = (aspect > 0.05f) ? aspect : (16.0f / 9.0f);

    const CameraBasis cb = get_camera_basis();
    const float ndc_x = norm_x * 2.0f - 1.0f;
    const float ndc_y = 1.0f - norm_y * 2.0f;
    const float half_h = std::tan(cb.fov_deg * 0.5f * kDegToRad);
    const float half_w = half_h * safe_aspect;

    float ray_dir[3] = {
        cb.forward[0] + cb.right[0] * (ndc_x * half_w) + cb.up[0] * (ndc_y * half_h),
        cb.forward[1] + cb.right[1] * (ndc_x * half_w) + cb.up[1] * (ndc_y * half_h),
        cb.forward[2] + cb.right[2] * (ndc_x * half_w) + cb.up[2] * (ndc_y * half_h)
    };
    v3_norm(ray_dir);

    float inv_dir[3] = {
        std::fabs(ray_dir[0]) > 1e-12f ? (1.0f / ray_dir[0]) : 1e12f,
        std::fabs(ray_dir[1]) > 1e-12f ? (1.0f / ray_dir[1]) : 1e12f,
        std::fabs(ray_dir[2]) > 1e-12f ? (1.0f / ray_dir[2]) : 1e12f
    };

    float best_t = std::numeric_limits<float>::max();
    float best_b1 = 0.0f, best_b2 = 0.0f;
    uint32_t best_tri = 0;

    uint32_t stack[64];
    int sp = 0;
    float root_tmin = 0.0f;
    if (ray_aabb_intersect(cb.eye, inv_dir, bvh_nodes_[0].bmin, bvh_nodes_[0].bmax, best_t, root_tmin)) {
        stack[sp++] = 0;
    }

    while (sp > 0) {
        const BvhNode &node = bvh_nodes_[stack[--sp]];
        if (node.tri_count > 0) {
            for (uint32_t i = 0; i < node.tri_count; ++i) {
                const uint32_t ti = bvh_tri_indices_[node.first_tri + i];
                float t = 0.0f, b1 = 0.0f, b2 = 0.0f;
                if (ray_triangle_mt(cb.eye, ray_dir, triangles_[ti], best_t, t, b1, b2)) {
                    best_t = t;
                    best_b1 = b1;
                    best_b2 = b2;
                    best_tri = ti;
                    result.hit = true;
                }
            }
        } else {
            float tl = 0.0f, tr = 0.0f;
            const bool hl = ray_aabb_intersect(cb.eye, inv_dir,
                                               bvh_nodes_[node.left].bmin, bvh_nodes_[node.left].bmax, best_t, tl);
            const bool hr = ray_aabb_intersect(cb.eye, inv_dir,
                                               bvh_nodes_[node.right].bmin, bvh_nodes_[node.right].bmax, best_t, tr);
            if (hl && hr) {
                if (tl < tr) {
                    if (sp < 62) { stack[sp++] = node.right; stack[sp++] = node.left; }
                } else {
                    if (sp < 62) { stack[sp++] = node.left; stack[sp++] = node.right; }
                }
            } else if (hl) {
                if (sp < 63) stack[sp++] = node.left;
            } else if (hr) {
                if (sp < 63) stack[sp++] = node.right;
            }
        }
    }

    if (result.hit) {
        const MeshTriangle &tri = triangles_[best_tri];
        const float b0 = 1.0f - best_b1 - best_b2;
        result.tri_idx = best_tri;
        result.part_name = tri.part_name;
        for (int a = 0; a < 3; ++a) {
            result.pos[a] = cb.eye[a] + ray_dir[a] * best_t;
            result.normal[a] = b0 * tri.n[0][a] + best_b1 * tri.n[1][a] + best_b2 * tri.n[2][a];
        }
        if (v3_len(result.normal) < 1e-5f) {
            float e1[3], e2[3];
            v3_sub(tri.v[1], tri.v[0], e1);
            v3_sub(tri.v[2], tri.v[0], e2);
            v3_cross(e1, e2, result.normal);
        }
        v3_norm(result.normal);
        result.uv[0] = b0 * tri.uv[0][0] + best_b1 * tri.uv[1][0] + best_b2 * tri.uv[2][0];
        result.uv[1] = b0 * tri.uv[0][1] + best_b1 * tri.uv[1][1] + best_b2 * tri.uv[2][1];
    }
    return result;
}

RayHit Studio::update_pointer(float norm_x, float norm_y, float aspect) {
    pointer_x_ = clampf(norm_x, 0.0f, 1.0f);
    pointer_y_ = clampf(norm_y, 0.0f, 1.0f);
    last_hit_ = raycast_screen(pointer_x_, pointer_y_, aspect);
    return last_hit_;
}

// ============================================================================
// Canvas Resolution & 20-Step Undo/Redo Ring Buffer
// ============================================================================

void Studio::set_resolution(uint32_t width, uint32_t height) {
    if (width == 0 || height == 0 || width > 8192 || height > 8192) return;
    if (width == width_ && height == height_ && canvas_.size() == static_cast<size_t>(width) * height * 4u) {
        return;
    }
    width_ = width;
    height_ = height;
    canvas_.assign(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u, 255);

    // Resample existing raster paint layers cleanly to the new resolution.
    for (auto &[id, img_ptr] : layer_rasters_) {
        if (!img_ptr || img_ptr->rgba.empty()) continue;
        if (img_ptr->width == width_ && img_ptr->height == height_) continue;
        auto resampled = std::make_shared<RasterImage>();
        resampled->width = width_;
        resampled->height = height_;
        resampled->rgba = resample_rgba_bilinear(img_ptr->rgba.data(), img_ptr->width, img_ptr->height, width_, height_);
        img_ptr = std::move(resampled);
    }

    reset_history();
    composite_and_upload();
}

void Studio::push_undo_snapshot() {
    UndoSnapshot snap;
    snap.layers = layers_;
    snap.rasters = layer_rasters_;  // O(1) copy-on-write shared_ptr copy
    snap.next_layer_id = next_layer_id_;

    undo_ring_[undo_head_] = std::move(snap);
    undo_head_ = (undo_head_ + 1) % kMaxUndoSteps;
    if (undo_count_ < kMaxUndoSteps) ++undo_count_;

    // New edit invalidates redo stack.
    redo_count_ = 0;
    redo_head_ = 0;
}

void Studio::apply_snapshot(const UndoSnapshot &snap) {
    preview_override_active_ = false;
    layers_ = snap.layers;
    layer_rasters_ = snap.rasters;
    next_layer_id_ = snap.next_layer_id;
    dirty_ = true;
    composite_and_upload();
}

void Studio::reset_history() {
    undo_head_ = 0;
    undo_count_ = 0;
    redo_head_ = 0;
    redo_count_ = 0;
    for (auto &s : undo_ring_) s = {};
    for (auto &s : redo_ring_) s = {};
}

bool Studio::can_undo() const { return undo_count_ > 0; }
bool Studio::can_redo() const { return redo_count_ > 0; }

bool Studio::undo() {
    if (undo_count_ == 0) return false;

    // Push current state onto redo ring.
    UndoSnapshot cur;
    cur.layers = layers_;
    cur.rasters = layer_rasters_;
    cur.next_layer_id = next_layer_id_;
    redo_ring_[redo_head_] = std::move(cur);
    redo_head_ = (redo_head_ + 1) % kMaxUndoSteps;
    if (redo_count_ < kMaxUndoSteps) ++redo_count_;

    // Pop from undo ring.
    undo_head_ = (undo_head_ + kMaxUndoSteps - 1) % kMaxUndoSteps;
    --undo_count_;
    apply_snapshot(undo_ring_[undo_head_]);
    return true;
}

bool Studio::redo() {
    if (redo_count_ == 0) return false;

    // Push current state onto undo ring.
    UndoSnapshot cur;
    cur.layers = layers_;
    cur.rasters = layer_rasters_;
    cur.next_layer_id = next_layer_id_;
    undo_ring_[undo_head_] = std::move(cur);
    undo_head_ = (undo_head_ + 1) % kMaxUndoSteps;
    if (undo_count_ < kMaxUndoSteps) ++undo_count_;

    // Pop from redo ring.
    redo_head_ = (redo_head_ + kMaxUndoSteps - 1) % kMaxUndoSteps;
    --redo_count_;
    apply_snapshot(redo_ring_[redo_head_]);
    return true;
}

// ============================================================================
// Painting & Livery Tools
// ============================================================================

void Studio::fill_whole_car(uint32_t rgba, FinishKind finish) {
    preview_override_active_ = false;
    push_undo_snapshot();
    active_finish_ = finish;
    color_rgba_ = rgba;
    dirty_ = true;

    // Update bottom fill layer if present, else insert one at the bottom.
    if (!layers_.empty() && layers_.front().kind == "fill") {
        layers_.front().color_rgba = rgba;
        layers_.front().finish = finish;
        layers_.front().visible = true;
        layers_.front().opacity = 1.0f;
    } else {
        Layer fill;
        fill.id = next_layer_id_++;
        fill.name = std::string("Base ") + finish_kind_name(finish);
        fill.kind = "fill";
        fill.visible = true;
        fill.color_rgba = rgba;
        fill.finish = finish;
        fill.opacity = 1.0f;
        layers_.insert(layers_.begin(), std::move(fill));
    }
    composite_and_upload();
}

void Studio::set_preview_override(bool active, uint32_t rgba, FinishKind finish) {
    if (!active) {
        if (!preview_override_active_) return;
        preview_override_active_ = false;
        composite_and_upload();
        return;
    }
    if (preview_override_active_ &&
        preview_override_rgba_ == rgba &&
        preview_override_finish_ == finish) {
        return;
    }
    preview_override_active_ = true;
    preview_override_rgba_ = rgba;
    preview_override_finish_ = finish;
    composite_and_upload();
}

std::vector<std::string> Studio::stock_liveries() const {
    std::vector<std::string> out;
    out.reserve(stock_paints_.size());
    for (const auto &info : stock_paints_) {
        out.push_back(info.tex_name.empty() ? info.label : info.tex_name);
    }
    return out;
}

bool Studio::apply_stock_livery(const std::string &paint_name) {
    if (paint_name.empty()) return false;
    const std::string want = to_lower_ascii(paint_name);
    for (const auto &info : stock_paints_) {
        if (to_lower_ascii(info.tex_name) == want ||
            to_lower_ascii(info.label) == want ||
            std::to_string(info.vehicle_id) == paint_name) {
            return apply_stock_livery(info.vehicle_id);
        }
    }
    char *endp = nullptr;
    const unsigned long parsed = std::strtoul(paint_name.c_str(), &endp, 10);
    if (endp && endp != paint_name.c_str()) {
        return apply_stock_livery(static_cast<uint32_t>(parsed));
    }
    return false;
}

bool Studio::apply_racing_preset(const std::string &preset_id) {
    const std::string id = to_lower_ascii(preset_id);
    if (id != "racing_stripes" && id != "two_tone" && id != "side_stripes" &&
        id != "m3_gtr" && id != "reset_stock") {
        return false;
    }

    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;

    auto ensure_base = [&](uint32_t rgba, FinishKind finish, const char *name) {
        if (!layers_.empty() && layers_.front().kind == "fill") {
            layers_.front().name = name;
            layers_.front().color_rgba = rgba;
            layers_.front().finish = finish;
            layers_.front().visible = true;
            layers_.front().opacity = 1.0f;
        } else {
            Layer base;
            base.id = next_layer_id_++;
            base.name = name;
            base.kind = "fill";
            base.visible = true;
            base.color_rgba = rgba;
            base.finish = finish;
            base.opacity = 1.0f;
            layers_.insert(layers_.begin(), std::move(base));
        }
    };

    auto push_decal = [&](const char *name, const char *shape,
                          float u, float v, float w, float h,
                          float rot_deg, uint32_t rgba, bool flip_x = false) {
        Layer l;
        l.id = next_layer_id_++;
        l.name = name;
        l.kind = "decal";
        l.visible = true;
        l.color_rgba = rgba;
        l.opacity = 1.0f;
        l.uv_x = u;
        l.uv_y = v;
        l.uv_w = w;
        l.uv_h = h;
        l.rot_deg = rot_deg;
        l.flip_x = flip_x;
        l.asset_key = shape;
        layers_.push_back(std::move(l));
    };

    if (id == "reset_stock") {
        layers_.clear();
        layer_rasters_.clear();
        color_rgba_ = 0x2B2D42FFu;
        active_finish_ = FinishKind::Solid;
        ensure_base(color_rgba_, active_finish_, "Base Coat");
    } else if (id == "racing_stripes") {
        const uint32_t stripe_col = make_rgba(248, 249, 250, 255);
        push_decal("Racing Stripe L", "stripe", 0.455f, 0.50f, 0.055f, 1.00f, 0.0f, stripe_col);
        push_decal("Racing Stripe R", "stripe", 0.545f, 0.50f, 0.055f, 1.00f, 0.0f, stripe_col);
        push_decal("Stripe Pinstripe L", "stripe", 0.415f, 0.50f, 0.010f, 1.00f, 0.0f, stripe_col);
        push_decal("Stripe Pinstripe R", "stripe", 0.585f, 0.50f, 0.010f, 1.00f, 0.0f, stripe_col);
    } else if (id == "two_tone") {
        const uint32_t lower_col = make_rgba(22, 26, 32, 255);
        const uint32_t divider_col = make_rgba(240, 244, 248, 255);
        push_decal("Two-Tone Lower", "rect", 0.50f, 0.78f, 1.00f, 0.44f, 0.0f, lower_col);
        push_decal("Two-Tone Pinstripe", "stripe", 0.50f, 0.555f, 1.00f, 0.018f, 0.0f, divider_col);
    } else if (id == "side_stripes") {
        const uint32_t main_col = make_rgba(245, 194, 46, 255);
        const uint32_t accent_col = make_rgba(24, 24, 28, 255);
        push_decal("Side Rocker L", "stripe", 0.25f, 0.74f, 0.46f, 0.065f, 0.0f, accent_col);
        push_decal("Side Rocker R", "stripe", 0.75f, 0.74f, 0.46f, 0.065f, 0.0f, accent_col);
        push_decal("Side Slash L", "slant_stripe", 0.24f, 0.54f, 0.16f, 0.42f, 18.0f, main_col);
        push_decal("Side Slash R", "slant_stripe", 0.76f, 0.54f, 0.16f, 0.42f, -18.0f, main_col, true);
    } else if (id == "m3_gtr") {
        // Iconic silver metallic base + royal blue twin hood/roof stripes + side sweeps + A-pillar accents.
        layers_.clear();
        layer_rasters_.clear();
        const uint32_t silver = make_rgba(200, 205, 212, 255);
        const uint32_t royal_blue = make_rgba(29, 78, 216, 255);
        const uint32_t navy_trim = make_rgba(15, 41, 112, 255);
        color_rgba_ = silver;
        active_finish_ = FinishKind::Metallic;
        ensure_base(silver, FinishKind::Metallic, "GTR Silver Metallic");

        // Twin hood/roof racing stripes + outer navy pinstripes
        push_decal("GTR Center Stripe L", "stripe", 0.462f, 0.50f, 0.048f, 1.00f, 0.0f, royal_blue);
        push_decal("GTR Center Stripe R", "stripe", 0.538f, 0.50f, 0.048f, 1.00f, 0.0f, royal_blue);
        push_decal("GTR Hood Trim L", "stripe", 0.428f, 0.50f, 0.012f, 1.00f, 0.0f, navy_trim);
        push_decal("GTR Hood Trim R", "stripe", 0.572f, 0.50f, 0.012f, 1.00f, 0.0f, navy_trim);

        // Side sweeps
        push_decal("GTR Side Sweep L", "slant_stripe", 0.23f, 0.56f, 0.22f, 0.52f, 22.0f, royal_blue);
        push_decal("GTR Side Sweep R", "slant_stripe", 0.77f, 0.56f, 0.22f, 0.52f, -22.0f, royal_blue, true);
        push_decal("GTR Side Trim L", "slant_stripe", 0.19f, 0.62f, 0.07f, 0.46f, 22.0f, navy_trim);
        push_decal("GTR Side Trim R", "slant_stripe", 0.81f, 0.62f, 0.07f, 0.46f, -22.0f, navy_trim, true);

        // A-pillar accents
        push_decal("GTR A-Pillar L", "slant_stripe", 0.36f, 0.34f, 0.045f, 0.28f, -28.0f, navy_trim);
        push_decal("GTR A-Pillar R", "slant_stripe", 0.64f, 0.34f, 0.045f, 0.28f, 28.0f, navy_trim, true);
    }

    composite_and_upload();
    return true;
}

bool Studio::apply_stock_livery(uint32_t paint_vehicle_id) {
    const std::filesystem::path root = host_path(game_data_root());
    std::filesystem::path ct_path;
    if (!find_case_insensitive_file(root, {"DATA", "RES", "CT.RES"}, ct_path)) {
        return false;
    }

    eod::cooker::Archive ct;
    std::string err;
    if (!ct.open(ct_path, err, false)) return false;

    const std::string stem = std::to_string(paint_vehicle_id);
    std::string tex_name = stem + ".tex";
    std::vector<uint8_t> raw_tex;
    if (!ct.read_member(tex_name, raw_tex)) {
        tex_name = stem + ".tm0";
        if (!ct.read_member(tex_name, raw_tex)) return false;
    }

    eod::cooker::DecodedTexture decoded;
    if (!eod::cooker::decode_texture(raw_tex.data(), raw_tex.size(), decoded, err, true)) {
        return false;
    }
    if (decoded.width == 0 || decoded.height == 0 || decoded.rgba.empty()) return false;

    preview_override_active_ = false;
    push_undo_snapshot();

    auto img = std::make_shared<RasterImage>();
    img->width = width_;
    img->height = height_;
    img->rgba = resample_rgba_bilinear(decoded.rgba.data(), decoded.width, decoded.height, width_, height_);

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = "Stock #" + stem;
    layer.kind = "stock";
    layer.visible = true;
    layer.opacity = 1.0f;
    layer.asset_key = tex_name;

    layer_rasters_[layer.id] = std::move(img);
    layers_.push_back(std::move(layer));
    dirty_ = true;
    composite_and_upload();
    return true;
}

std::shared_ptr<Studio::RasterImage> Studio::ensure_mutable_paint_layer(uint32_t &out_layer_id) {
    if (!layers_.empty() && layers_.back().kind == "paint" && layers_.back().visible) {
        out_layer_id = layers_.back().id;
        auto it = layer_rasters_.find(out_layer_id);
        if (it != layer_rasters_.end() && it->second &&
            it->second->width == width_ && it->second->height == height_) {
            // Copy-on-write clone so undo snapshots sharing the previous buffer stay immutable.
            auto clone = std::make_shared<RasterImage>(*it->second);
            layer_rasters_[out_layer_id] = clone;
            return clone;
        }
    }

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = "Paint Layer " + std::to_string(layer.id);
    layer.kind = "paint";
    layer.visible = true;
    layer.opacity = 1.0f;
    out_layer_id = layer.id;

    auto img = std::make_shared<RasterImage>();
    img->width = width_;
    img->height = height_;
    img->rgba.assign(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u, 0);

    layers_.push_back(std::move(layer));
    layer_rasters_[out_layer_id] = img;
    return img;
}

void Studio::paint_dab_into(RasterImage &img, float cx, float cy, uint32_t rgba,
                            float radius_px, float hardness, float opacity,
                            int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1) {
    const float r = std::max(1.0f, radius_px);
    const float hard = clampf(hardness, 0.0f, 1.0f);
    const float op = clampf(opacity, 0.0f, 1.0f) * (static_cast<float>(rgba_a(rgba)) / 255.0f);
    if (op <= 0.0f) return;

    const int x0 = std::max(0, static_cast<int>(std::floor(cx - r)));
    const int y0 = std::max(0, static_cast<int>(std::floor(cy - r)));
    const int x1 = std::min(static_cast<int>(img.width), static_cast<int>(std::ceil(cx + r)) + 1);
    const int y1 = std::min(static_cast<int>(img.height), static_cast<int>(std::ceil(cy + r)) + 1);
    if (x0 >= x1 || y0 >= y1) return;

    dirty_x0 = std::min(dirty_x0, x0);
    dirty_y0 = std::min(dirty_y0, y0);
    dirty_x1 = std::max(dirty_x1, x1);
    dirty_y1 = std::max(dirty_y1, y1);

    const float sr = static_cast<float>(rgba_r(rgba));
    const float sg = static_cast<float>(rgba_g(rgba));
    const float sb = static_cast<float>(rgba_b(rgba));
    const float r_sq = r * r;
    const float inner_r = r * hard;
    const float inv_fade = (r - inner_r > 1e-4f) ? (1.0f / (r - inner_r)) : 0.0f;

    for (int y = y0; y < y1; ++y) {
        const float dy = (static_cast<float>(y) + 0.5f) - cy;
        uint8_t *row = img.rgba.data() + static_cast<size_t>(y) * static_cast<size_t>(img.width) * 4u;
        for (int x = x0; x < x1; ++x) {
            const float dx = (static_cast<float>(x) + 0.5f) - cx;
            const float d2 = dx * dx + dy * dy;
            if (d2 > r_sq) continue;

            float falloff = 1.0f;
            if (inv_fade > 0.0f) {
                const float d = std::sqrt(d2);
                if (d > inner_r) {
                    const float t = clampf((d - inner_r) * inv_fade, 0.0f, 1.0f);
                    // Smoothstep falloff
                    falloff = 1.0f - t * t * (3.0f - 2.0f * t);
                }
            }
            const float sa = op * falloff;
            if (sa <= 1e-4f) continue;

            uint8_t *dst = row + static_cast<size_t>(x) * 4u;
            const float da = static_cast<float>(dst[3]) / 255.0f;
            const float out_a = sa + da * (1.0f - sa);
            if (out_a > 1e-5f) {
                const float inv_out = 1.0f / out_a;
                dst[0] = clamp_u8((sr * sa + static_cast<float>(dst[0]) * da * (1.0f - sa)) * inv_out);
                dst[1] = clamp_u8((sg * sa + static_cast<float>(dst[1]) * da * (1.0f - sa)) * inv_out);
                dst[2] = clamp_u8((sb * sa + static_cast<float>(dst[2]) * da * (1.0f - sa)) * inv_out);
                dst[3] = clamp_u8(out_a * 255.0f);
            }
        }
    }
}

void Studio::paint_uv_stroke_internal(RasterImage &img, float u0, float v0, float u1, float v1,
                                      uint32_t rgba, float radius_px, float hardness,
                                      float opacity, bool symmetry,
                                      int &dirty_x0, int &dirty_y0, int &dirty_x1, int &dirty_y1) {
    auto stamp_seg = [&](float su0, float sv0, float su1, float sv1) {
        const float px0 = clampf(su0, 0.0f, 1.0f) * static_cast<float>(img.width - 1);
        const float py0 = clampf(sv0, 0.0f, 1.0f) * static_cast<float>(img.height - 1);
        const float px1 = clampf(su1, 0.0f, 1.0f) * static_cast<float>(img.width - 1);
        const float py1 = clampf(sv1, 0.0f, 1.0f) * static_cast<float>(img.height - 1);
        const float dist = std::hypot(px1 - px0, py1 - py0);
        const float spacing = std::max(1.0f, radius_px * 0.25f);
        const int steps = std::max(1, static_cast<int>(std::ceil(dist / spacing)));
        for (int s = 0; s <= steps; ++s) {
            const float t = static_cast<float>(s) / static_cast<float>(steps);
            const float cx = px0 + (px1 - px0) * t;
            const float cy = py0 + (py1 - py0) * t;
            paint_dab_into(img, cx, cy, rgba, radius_px, hardness, opacity,
                           dirty_x0, dirty_y0, dirty_x1, dirty_y1);
        }
    };

    stamp_seg(u0, v0, u1, v1);
    if (symmetry) {
        stamp_seg(1.0f - u0, v0, 1.0f - u1, v1);
    }
}

void Studio::paint_uv_stroke(float u0, float v0, float u1, float v1,
                             uint32_t rgba, float radius_px, float hardness,
                             float opacity, bool symmetry) {
    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;
    uint32_t layer_id = 0;
    auto img = ensure_mutable_paint_layer(layer_id);

    int dx0 = static_cast<int>(width_), dy0 = static_cast<int>(height_);
    int dx1 = 0, dy1 = 0;
    paint_uv_stroke_internal(*img, u0, v0, u1, v1, rgba, radius_px, hardness, opacity, symmetry,
                             dx0, dy0, dx1, dy1);
    if (dx0 < dx1 && dy0 < dy1) {
        composite_and_upload(dx0, dy0, dx1, dy1);
    }
}

bool Studio::paint_screen_stroke(float nx0, float ny0, float nx1, float ny1, float aspect,
                                 uint32_t rgba, float radius_px, float hardness,
                                 float opacity, bool symmetry) {
    const float screen_dist = std::hypot(nx1 - nx0, ny1 - ny0);
    const int samples = std::clamp(static_cast<int>(std::ceil(screen_dist * 48.0f)), 1, 64);

    const CameraBasis cb = get_camera_basis();
    const float max_depth_jump = model_radius_ * 0.35f;

    struct StrokeSample {
        bool valid = false;
        RayHit hit;
        float depth = 0.0f;
    };
    std::vector<StrokeSample> pts(static_cast<size_t>(samples) + 1u);
    bool any_hit = false;

    for (int i = 0; i <= samples; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(samples);
        const float nx = nx0 + (nx1 - nx0) * t;
        const float ny = ny0 + (ny1 - ny0) * t;
        RayHit h = raycast_screen(nx, ny, aspect);
        if (!h.hit) continue;

        // Normal facing cutoff: reject grazing/backfacing hits so paint does not bleed around edges.
        float to_eye[3];
        v3_sub(cb.eye, h.pos, to_eye);
        const float depth = v3_len(to_eye);
        if (depth <= 1e-5f) continue;
        const float inv_d = 1.0f / depth;
        to_eye[0] *= inv_d; to_eye[1] *= inv_d; to_eye[2] *= inv_d;
        if (v3_dot(h.normal, to_eye) <= 0.05f) continue;

        pts[static_cast<size_t>(i)] = {true, h, depth};
        any_hit = true;
    }

    if (!any_hit) return false;

    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;
    uint32_t layer_id = 0;
    auto img = ensure_mutable_paint_layer(layer_id);

    int dx0 = static_cast<int>(width_), dy0 = static_cast<int>(height_);
    int dx1 = 0, dy1 = 0;

    bool have_prev = false;
    StrokeSample prev{};
    for (const auto &cur : pts) {
        if (!cur.valid) {
            have_prev = false;
            continue;
        }
        pointer_x_ = nx1;
        pointer_y_ = ny1;
        last_hit_ = cur.hit;

        if (have_prev) {
            const float depth_diff = std::fabs(cur.depth - prev.depth);
            const float norm_dot = v3_dot(cur.hit.normal, prev.hit.normal);
            const float uv_jump = std::hypot(cur.hit.uv[0] - prev.hit.uv[0], cur.hit.uv[1] - prev.hit.uv[1]);
            // Depth, normal, and UV-seam cutoffs prevent strokes from streaking across disconnected panels.
            if (depth_diff <= max_depth_jump && norm_dot >= 0.5f && uv_jump <= 0.25f) {
                paint_uv_stroke_internal(*img, prev.hit.uv[0], prev.hit.uv[1],
                                         cur.hit.uv[0], cur.hit.uv[1],
                                         rgba, radius_px, hardness, opacity, symmetry,
                                         dx0, dy0, dx1, dy1);
            } else {
                paint_uv_stroke_internal(*img, cur.hit.uv[0], cur.hit.uv[1],
                                         cur.hit.uv[0], cur.hit.uv[1],
                                         rgba, radius_px, hardness, opacity, symmetry,
                                         dx0, dy0, dx1, dy1);
            }
        } else {
            paint_uv_stroke_internal(*img, cur.hit.uv[0], cur.hit.uv[1],
                                     cur.hit.uv[0], cur.hit.uv[1],
                                     rgba, radius_px, hardness, opacity, symmetry,
                                     dx0, dy0, dx1, dy1);
        }
        prev = cur;
        have_prev = true;
    }

    if (dx0 < dx1 && dy0 < dy1) {
        composite_and_upload(dx0, dy0, dx1, dy1);
    }
    return true;
}

uint32_t Studio::add_stripe_or_decal(const std::string &shape_or_asset,
                                     float u, float v, float w, float h,
                                     float rot_deg, uint32_t rgba, bool symmetry) {
    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = shape_or_asset.empty() ? "Decal" : shape_or_asset;
    layer.kind = "decal";
    layer.visible = true;
    layer.color_rgba = rgba;
    layer.opacity = 1.0f;
    layer.uv_x = clampf(u, 0.0f, 1.0f);
    layer.uv_y = clampf(v, 0.0f, 1.0f);
    layer.uv_w = clampf(w, 0.005f, 2.0f);
    layer.uv_h = clampf(h, 0.005f, 2.0f);
    layer.rot_deg = rot_deg;
    layer.flip_x = false;
    layer.asset_key = shape_or_asset;
    const uint32_t primary_id = layer.id;
    layers_.push_back(layer);

    if (symmetry) {
        Layer mirror = layer;
        mirror.id = next_layer_id_++;
        mirror.name = layer.name + " (Mirror)";
        mirror.uv_x = clampf(1.0f - layer.uv_x, 0.0f, 1.0f);
        mirror.rot_deg = -layer.rot_deg;
        mirror.flip_x = !layer.flip_x;
        layers_.push_back(std::move(mirror));
    }

    composite_and_upload();
    return primary_id;
}

uint32_t Studio::eyedropper_at_uv(float u, float v) const {
    if (canvas_.empty() || width_ == 0 || height_ == 0) return 0xFFFFFFFFu;
    const uint32_t x = std::min(width_ - 1, static_cast<uint32_t>(clampf(u, 0.0f, 1.0f) * static_cast<float>(width_ - 1) + 0.5f));
    const uint32_t y = std::min(height_ - 1, static_cast<uint32_t>(clampf(v, 0.0f, 1.0f) * static_cast<float>(height_ - 1) + 0.5f));
    const uint8_t *px = canvas_.data() + (static_cast<size_t>(y) * width_ + static_cast<size_t>(x)) * 4u;
    return make_rgba(px[0], px[1], px[2], px[3]);
}

bool Studio::eyedropper_at_screen(float nx, float ny, float aspect, uint32_t &out_rgba) {
    const RayHit h = update_pointer(nx, ny, aspect);
    if (!h.hit) return false;
    out_rgba = eyedropper_at_uv(h.uv[0], h.uv[1]);
    color_rgba_ = out_rgba;
    return true;
}

// ============================================================================
// Layer Operations
// ============================================================================

bool Studio::toggle_layer(uint32_t layer_id) {
    for (auto &l : layers_) {
        if (l.id == layer_id) {
            preview_override_active_ = false;
            push_undo_snapshot();
            l.visible = !l.visible;
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

bool Studio::delete_layer(uint32_t layer_id) {
    for (size_t i = 0; i < layers_.size(); ++i) {
        if (layers_[i].id == layer_id) {
            preview_override_active_ = false;
            push_undo_snapshot();
            layers_.erase(layers_.begin() + static_cast<std::ptrdiff_t>(i));
            layer_rasters_.erase(layer_id);
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

bool Studio::move_layer(uint32_t layer_id, int delta) {
    if (delta == 0) return false;
    for (size_t i = 0; i < layers_.size(); ++i) {
        if (layers_[i].id == layer_id) {
            const int target = std::clamp(static_cast<int>(i) + delta, 0, static_cast<int>(layers_.size()) - 1);
            if (target == static_cast<int>(i)) return false;
            preview_override_active_ = false;
            push_undo_snapshot();
            Layer moved = std::move(layers_[i]);
            layers_.erase(layers_.begin() + static_cast<std::ptrdiff_t>(i));
            layers_.insert(layers_.begin() + target, std::move(moved));
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

uint32_t Studio::duplicate_layer(uint32_t layer_id) {
    for (size_t i = 0; i < layers_.size(); ++i) {
        if (layers_[i].id == layer_id) {
            preview_override_active_ = false;
            push_undo_snapshot();
            Layer copy = layers_[i];
            copy.id = next_layer_id_++;
            copy.name += " Copy";
            const uint32_t new_id = copy.id;
            if (auto it = layer_rasters_.find(layer_id); it != layer_rasters_.end() && it->second) {
                layer_rasters_[new_id] = it->second;  // copy-on-write shared_ptr
            }
            layers_.insert(layers_.begin() + static_cast<std::ptrdiff_t>(i + 1), std::move(copy));
            dirty_ = true;
            composite_and_upload();
            return new_id;
        }
    }
    return 0;
}

bool Studio::set_layer_opacity(uint32_t layer_id, float opacity) {
    for (auto &l : layers_) {
        if (l.id == layer_id) {
            preview_override_active_ = false;
            push_undo_snapshot();
            l.opacity = clampf(opacity, 0.0f, 1.0f);
            dirty_ = true;
            composite_and_upload();
            return true;
        }
    }
    return false;
}

// ============================================================================
// Fast Dirty-Rect Compositor & GPU Upload
// ============================================================================

std::shared_ptr<const Studio::RasterImage> Studio::load_decal_png_cached(const std::string &path_utf8) {
    auto it = decal_cache_.find(path_utf8);
    if (it != decal_cache_.end()) return it->second;

    uint32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    if (!read_png_rgba(path_utf8, w, h, rgba)) {
        return nullptr;
    }
    auto img = std::make_shared<RasterImage>();
    img->width = w;
    img->height = h;
    img->rgba = std::move(rgba);
    decal_cache_[path_utf8] = img;
    return img;
}

void Studio::composite_and_upload(int x0, int y0, int x1, int y1) {
    if (width_ == 0 || height_ == 0) return;
    const size_t expected = static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4u;
    if (canvas_.size() != expected) canvas_.assign(expected, 255);

    if (x1 < 0 || y1 < 0) {
        x0 = 0;
        y0 = 0;
        x1 = static_cast<int>(width_);
        y1 = static_cast<int>(height_);
    } else {
        x0 = std::clamp(x0, 0, static_cast<int>(width_));
        y0 = std::clamp(y0, 0, static_cast<int>(height_));
        x1 = std::clamp(x1, x0, static_cast<int>(width_));
        y1 = std::clamp(y1, y0, static_cast<int>(height_));
    }
    if (x0 >= x1 || y0 >= y1) return;

    // Clear dirty rect to neutral dark primer.
    for (int y = y0; y < y1; ++y) {
        uint8_t *row = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
        for (int x = x0; x < x1; ++x) {
            uint8_t *px = row + static_cast<size_t>(x) * 4u;
            px[0] = 32; px[1] = 34; px[2] = 38; px[3] = 255;
        }
    }

    const float inv_w = 1.0f / static_cast<float>(std::max(1u, width_ - 1));
    const float inv_h = 1.0f / static_cast<float>(std::max(1u, height_ - 1));

    bool preview_applied = false;
    bool has_fill_layer = false;
    if (preview_override_active_) {
        for (const auto &l : layers_) {
            if (l.kind == "fill") { has_fill_layer = true; break; }
        }
        if (!has_fill_layer) {
            const bool opaque_solid = (preview_override_finish_ == FinishKind::Solid &&
                                       rgba_a(preview_override_rgba_) == 255);
            const uint8_t sr = rgba_r(preview_override_rgba_);
            const uint8_t sg = rgba_g(preview_override_rgba_);
            const uint8_t sb = rgba_b(preview_override_rgba_);
            for (int y = y0; y < y1; ++y) {
                uint8_t *row = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                const float v = static_cast<float>(y) * inv_h;
                for (int x = x0; x < x1; ++x) {
                    uint8_t *dst = row + static_cast<size_t>(x) * 4u;
                    if (opaque_solid) {
                        dst[0] = sr; dst[1] = sg; dst[2] = sb; dst[3] = 255;
                    } else {
                        uint8_t c[4];
                        eval_finish_pixel(preview_override_finish_, preview_override_rgba_,
                                          static_cast<uint32_t>(x), static_cast<uint32_t>(y),
                                          static_cast<float>(x) * inv_w, v, c);
                        alpha_blend_over(dst, c[0], c[1], c[2], static_cast<float>(c[3]) / 255.0f);
                    }
                }
            }
            preview_applied = true;
        }
    }

    for (const auto &layer : layers_) {
        if (!layer.visible || layer.opacity <= 0.0f) continue;
        const float layer_op = clampf(layer.opacity, 0.0f, 1.0f);

        if (layer.kind == "fill") {
            const bool use_preview = (preview_override_active_ && !preview_applied);
            if (use_preview) preview_applied = true;
            const uint32_t fill_rgba = use_preview ? preview_override_rgba_ : layer.color_rgba;
            const FinishKind fill_finish = use_preview ? preview_override_finish_ : layer.finish;
            const bool opaque_solid = (fill_finish == FinishKind::Solid &&
                                       layer_op >= 0.999f && rgba_a(fill_rgba) == 255);
            const uint8_t sr = rgba_r(fill_rgba);
            const uint8_t sg = rgba_g(fill_rgba);
            const uint8_t sb = rgba_b(fill_rgba);
            for (int y = y0; y < y1; ++y) {
                uint8_t *row = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                const float v = static_cast<float>(y) * inv_h;
                for (int x = x0; x < x1; ++x) {
                    uint8_t *dst = row + static_cast<size_t>(x) * 4u;
                    if (opaque_solid) {
                        dst[0] = sr; dst[1] = sg; dst[2] = sb; dst[3] = 255;
                    } else {
                        uint8_t c[4];
                        eval_finish_pixel(fill_finish, fill_rgba,
                                          static_cast<uint32_t>(x), static_cast<uint32_t>(y),
                                          static_cast<float>(x) * inv_w, v, c);
                        alpha_blend_over(dst, c[0], c[1], c[2], (static_cast<float>(c[3]) / 255.0f) * layer_op);
                    }
                }
            }
        } else if (layer.kind == "paint" || layer.kind == "stock" || layer.kind == "import") {
            auto it = layer_rasters_.find(layer.id);
            if (it == layer_rasters_.end() || !it->second || it->second->rgba.empty()) continue;
            const RasterImage &img = *it->second;
            if (img.width == width_ && img.height == height_) {
                for (int y = y0; y < y1; ++y) {
                    const uint8_t *srow = img.rgba.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                    uint8_t *drow = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                    for (int x = x0; x < x1; ++x) {
                        const uint8_t *sp = srow + static_cast<size_t>(x) * 4u;
                        if (sp[3] == 0) continue;
                        alpha_blend_over(drow + static_cast<size_t>(x) * 4u,
                                         sp[0], sp[1], sp[2],
                                         (static_cast<float>(sp[3]) / 255.0f) * layer_op);
                    }
                }
            }
        } else if (layer.kind == "decal") {
            const bool is_png = (layer.asset_key.size() >= 4 &&
                                 to_lower_ascii(layer.asset_key.substr(layer.asset_key.size() - 4)) == ".png");
            std::shared_ptr<const RasterImage> decal_img;
            if (is_png) {
                decal_img = load_decal_png_cached(layer.asset_key);
                if (!decal_img) continue;
            }

            const float rad = -layer.rot_deg * kDegToRad;
            const float cos_r = std::cos(rad);
            const float sin_r = std::sin(rad);
            const float inv_lw = 1.0f / std::max(1e-4f, layer.uv_w);
            const float inv_lh = 1.0f / std::max(1e-4f, layer.uv_h);

            // Tight conservative AABB in pixel coordinates for this rotated decal.
            const float half_diag = 0.5f * std::hypot(layer.uv_w, layer.uv_h);
            const int bx0 = std::max(x0, static_cast<int>(std::floor((layer.uv_x - half_diag) * static_cast<float>(width_))) - 1);
            const int by0 = std::max(y0, static_cast<int>(std::floor((layer.uv_y - half_diag) * static_cast<float>(height_))) - 1);
            const int bx1 = std::min(x1, static_cast<int>(std::ceil((layer.uv_x + half_diag) * static_cast<float>(width_))) + 1);
            const int by1 = std::min(y1, static_cast<int>(std::ceil((layer.uv_y + half_diag) * static_cast<float>(height_))) + 1);
            if (bx0 >= bx1 || by0 >= by1) continue;

            const uint8_t tr = rgba_r(layer.color_rgba);
            const uint8_t tg = rgba_g(layer.color_rgba);
            const uint8_t tb = rgba_b(layer.color_rgba);
            const float ta = (static_cast<float>(rgba_a(layer.color_rgba)) / 255.0f) * layer_op;

            for (int y = by0; y < by1; ++y) {
                const float v = static_cast<float>(y) * inv_h;
                const float dv = v - layer.uv_y;
                uint8_t *drow = canvas_.data() + static_cast<size_t>(y) * static_cast<size_t>(width_) * 4u;
                for (int x = bx0; x < bx1; ++x) {
                    const float u = static_cast<float>(x) * inv_w;
                    const float du = u - layer.uv_x;
                    float lx = (du * cos_r - dv * sin_r) * inv_lw;
                    const float ly = (du * sin_r + dv * cos_r) * inv_lh;
                    if (layer.flip_x) lx = -lx;
                    if (lx < -0.5f || lx > 0.5f || ly < -0.5f || ly > 0.5f) continue;

                    if (decal_img) {
                        const uint32_t sx = std::min(decal_img->width - 1,
                            static_cast<uint32_t>((lx + 0.5f) * static_cast<float>(decal_img->width - 1) + 0.5f));
                        const uint32_t sy = std::min(decal_img->height - 1,
                            static_cast<uint32_t>((ly + 0.5f) * static_cast<float>(decal_img->height - 1) + 0.5f));
                        const uint8_t *sp = decal_img->rgba.data() +
                            (static_cast<size_t>(sy) * decal_img->width + static_cast<size_t>(sx)) * 4u;
                        const float sa = (static_cast<float>(sp[3]) / 255.0f) * ta;
                        if (sa <= 1e-4f) continue;
                        const uint8_t mr = static_cast<uint8_t>((static_cast<uint32_t>(sp[0]) * tr) / 255u);
                        const uint8_t mg = static_cast<uint8_t>((static_cast<uint32_t>(sp[1]) * tg) / 255u);
                        const uint8_t mb = static_cast<uint8_t>((static_cast<uint32_t>(sp[2]) * tb) / 255u);
                        alpha_blend_over(drow + static_cast<size_t>(x) * 4u, mr, mg, mb, sa);
                    } else {
                        const float cov = eval_procedural_shape(layer.asset_key, lx, ly);
                        if (cov <= 1e-4f) continue;
                        alpha_blend_over(drow + static_cast<size_t>(x) * 4u, tr, tg, tb, cov * ta);
                    }
                }
            }
        }
    }

    sha256_dirty_ = true;
    if (livery_id_ != 0) {
        native::upload_livery_texture(livery_id_, width_, height_, canvas_.data());
    }
}

// ============================================================================
// Cross-Platform 2026 Livery Store (<user_data_root>/liveries/)
// ============================================================================

bool Studio::save_current(std::string *out_design_id) {
    namespace fs = std::filesystem;
    if (preview_override_active_) {
        preview_override_active_ = false;
        composite_and_upload();
    }
    const std::string stem = car_stem_.empty() ? "unknown_car" : car_stem_;
    if (design_id_.empty()) {
        design_id_ = "slot_" + std::to_string(garage_slot_ >= 0 ? garage_slot_ : 0) +
                     "_v" + std::to_string(vehicle_id_);
    }

    const fs::path store_root = host_path(user_data_root()) / "liveries";
    const fs::path design_dir = store_root / host_path(stem) / host_path(design_id_);
    std::error_code ec;
    fs::create_directories(design_dir, ec);
    if (ec) return false;

    // 1. Write albedo.png
    const fs::path albedo_path = design_dir / "albedo.png";
    if (!write_png_rgba(host_path_utf8(albedo_path), width_, height_, canvas_.data())) {
        return false;
    }

    // 2. Write preview.png (512x256 thumbnail)
    const uint32_t pw = std::min(512u, width_);
    const uint32_t ph = std::min(256u, height_);
    const std::vector<uint8_t> preview = resample_rgba_bilinear(canvas_.data(), width_, height_, pw, ph);
    const fs::path preview_path = design_dir / "preview.png";
    if (!write_png_rgba(host_path_utf8(preview_path), pw, ph, preview.data())) {
        return false;
    }

    // 3. Write per-layer raster PNGs so non-destructive edits reload losslessly
    for (const auto &l : layers_) {
        if (l.kind == "paint" || l.kind == "stock" || l.kind == "import") {
            auto it = layer_rasters_.find(l.id);
            if (it != layer_rasters_.end() && it->second && !it->second->rgba.empty()) {
                const fs::path lp = design_dir / ("layer_" + std::to_string(l.id) + ".png");
                write_png_rgba(host_path_utf8(lp), it->second->width, it->second->height, it->second->rgba.data());
            }
        }
    }

    // 4. Write design.json
    std::ostringstream dj;
    dj << "{\n"
       << "  \"schema_version\": 1,\n"
       << "  \"car_stem\": " << json_escape(stem) << ",\n"
       << "  \"design_id\": " << json_escape(design_id_) << ",\n"
       << "  \"vehicle_id\": " << vehicle_id_ << ",\n"
       << "  \"garage_slot\": " << garage_slot_ << ",\n"
       << "  \"width\": " << width_ << ",\n"
       << "  \"height\": " << height_ << ",\n"
       << "  \"canvas_sha256\": " << json_escape(canvas_sha256()) << ",\n"
       << "  \"layers\": [\n";
    for (size_t i = 0; i < layers_.size(); ++i) {
        const auto &l = layers_[i];
        dj << "    {\n"
           << "      \"id\": " << l.id << ",\n"
           << "      \"name\": " << json_escape(l.name) << ",\n"
           << "      \"kind\": " << json_escape(l.kind) << ",\n"
           << "      \"visible\": " << (l.visible ? "true" : "false") << ",\n"
           << "      \"color_rgba\": " << l.color_rgba << ",\n"
           << "      \"finish\": " << json_escape(finish_kind_name(l.finish)) << ",\n"
           << "      \"opacity\": " << l.opacity << ",\n"
           << "      \"uv_x\": " << l.uv_x << ",\n"
           << "      \"uv_y\": " << l.uv_y << ",\n"
           << "      \"uv_w\": " << l.uv_w << ",\n"
           << "      \"uv_h\": " << l.uv_h << ",\n"
           << "      \"rot_deg\": " << l.rot_deg << ",\n"
           << "      \"flip_x\": " << (l.flip_x ? "true" : "false") << ",\n"
           << "      \"asset_key\": " << json_escape(l.asset_key) << "\n"
           << "    }" << (i + 1 < layers_.size() ? "," : "") << "\n";
    }
    dj << "  ]\n}\n";
    if (!write_text_file(design_dir / "design.json", dj.str())) {
        return false;
    }

    // 5. Update garage_bindings.json (preserving existing entries)
    const fs::path bindings_path = store_root / "garage_bindings.json";
    std::unordered_map<std::string, std::pair<std::string, std::string>> bindings_map;
    {
        std::string existing;
        JsonVal root;
        if (read_text_file(bindings_path, existing) && parse_json(existing, root)) {
            if (const JsonVal *b = root.find("bindings"); b && b->type == JsonVal::Object) {
                for (const auto &[k, val] : b->obj) {
                    const std::string cs = val.find("car_stem") ? val.find("car_stem")->as_str() : "";
                    const std::string did = val.find("design_id") ? val.find("design_id")->as_str() : "";
                    if (!cs.empty() && !did.empty()) {
                        bindings_map[k] = {cs, did};
                    }
                }
            }
        }
    }
    const std::string bkey = std::to_string(vehicle_id_) + ":" + std::to_string(garage_slot_);
    bindings_map[bkey] = {stem, design_id_};

    std::ostringstream bj;
    bj << "{\n  \"schema_version\": 1,\n  \"bindings\": {\n";
    size_t idx = 0;
    for (const auto &[k, val] : bindings_map) {
        bj << "    " << json_escape(k) << ": { \"car_stem\": " << json_escape(val.first)
           << ", \"design_id\": " << json_escape(val.second) << " }"
           << (++idx < bindings_map.size() ? "," : "") << "\n";
    }
    bj << "  }\n}\n";
    if (!write_text_file(bindings_path, bj.str())) {
        return false;
    }

    dirty_ = false;
    if (out_design_id) *out_design_id = design_id_;
    return true;
}

bool Studio::load_design(const std::string &car_stem, const std::string &design_id) {
    namespace fs = std::filesystem;
    const std::string stem = sanitize_stem(car_stem);
    const fs::path design_dir = host_path(user_data_root()) / "liveries" / host_path(stem) / host_path(design_id);

    std::string txt;
    JsonVal root;
    if (!read_text_file(design_dir / "design.json", txt) || !parse_json(txt, root)) {
        return false;
    }

    const uint32_t w = static_cast<uint32_t>(root.find("width") ? root.find("width")->as_num(kDefaultWidth) : kDefaultWidth);
    const uint32_t h = static_cast<uint32_t>(root.find("height") ? root.find("height")->as_num(kDefaultHeight) : kDefaultHeight);
    if (w == 0 || h == 0 || w > 8192 || h > 8192) return false;

    width_ = w;
    height_ = h;
    design_id_ = design_id;
    layers_.clear();
    layer_rasters_.clear();
    next_layer_id_ = 1;

    if (const JsonVal *arr = root.find("layers"); arr && arr->type == JsonVal::Array) {
        for (const auto &item : arr->arr) {
            if (item.type != JsonVal::Object) continue;
            Layer l;
            l.id = static_cast<uint32_t>(item.find("id") ? item.find("id")->as_num(next_layer_id_) : next_layer_id_);
            next_layer_id_ = std::max(next_layer_id_, l.id + 1);
            l.name = item.find("name") ? item.find("name")->as_str("Layer") : "Layer";
            l.kind = item.find("kind") ? item.find("kind")->as_str("fill") : "fill";
            l.visible = item.find("visible") ? item.find("visible")->as_bool(true) : true;
            l.color_rgba = static_cast<uint32_t>(item.find("color_rgba") ? item.find("color_rgba")->as_num(0xFFFFFFFFu) : 0xFFFFFFFFu);
            l.finish = finish_kind_from_name(item.find("finish") ? item.find("finish")->as_str("Solid") : "Solid");
            l.opacity = static_cast<float>(item.find("opacity") ? item.find("opacity")->as_num(1.0) : 1.0);
            l.uv_x = static_cast<float>(item.find("uv_x") ? item.find("uv_x")->as_num(0.5) : 0.5);
            l.uv_y = static_cast<float>(item.find("uv_y") ? item.find("uv_y")->as_num(0.5) : 0.5);
            l.uv_w = static_cast<float>(item.find("uv_w") ? item.find("uv_w")->as_num(0.25) : 0.25);
            l.uv_h = static_cast<float>(item.find("uv_h") ? item.find("uv_h")->as_num(0.25) : 0.25);
            l.rot_deg = static_cast<float>(item.find("rot_deg") ? item.find("rot_deg")->as_num(0.0) : 0.0);
            l.flip_x = item.find("flip_x") ? item.find("flip_x")->as_bool(false) : false;
            l.asset_key = item.find("asset_key") ? item.find("asset_key")->as_str() : "";

            if (l.kind == "paint" || l.kind == "stock" || l.kind == "import") {
                const fs::path lp = design_dir / ("layer_" + std::to_string(l.id) + ".png");
                uint32_t lw = 0, lh = 0;
                std::vector<uint8_t> lrgba;
                if (read_png_rgba(host_path_utf8(lp), lw, lh, lrgba)) {
                    auto img = std::make_shared<RasterImage>();
                    img->width = width_;
                    img->height = height_;
                    img->rgba = (lw == width_ && lh == height_)
                                    ? std::move(lrgba)
                                    : resample_rgba_bilinear(lrgba.data(), lw, lh, width_, height_);
                    layer_rasters_[l.id] = std::move(img);
                }
            }
            layers_.push_back(std::move(l));
        }
    }

    // Fallback: if no layers or missing per-layer rasters, load flattened albedo.png.
    if (layers_.empty()) {
        uint32_t aw = 0, ah = 0;
        std::vector<uint8_t> argba;
        if (!read_png_rgba(host_path_utf8(design_dir / "albedo.png"), aw, ah, argba)) {
            return false;
        }
        Layer imp;
        imp.id = next_layer_id_++;
        imp.name = "Saved Albedo";
        imp.kind = "import";
        imp.visible = true;
        imp.opacity = 1.0f;
        auto img = std::make_shared<RasterImage>();
        img->width = width_;
        img->height = height_;
        img->rgba = (aw == width_ && ah == height_)
                        ? std::move(argba)
                        : resample_rgba_bilinear(argba.data(), aw, ah, width_, height_);
        layer_rasters_[imp.id] = std::move(img);
        layers_.push_back(std::move(imp));
    }

    reset_history();
    dirty_ = false;
    preview_override_active_ = false;
    composite_and_upload();
    return true;
}

bool Studio::export_png(const std::string &path_utf8, bool with_uv_wireframe) const {
    if (canvas_.empty() || width_ == 0 || height_ == 0) return false;
    if (!with_uv_wireframe || triangles_.empty()) {
        return write_png_rgba(path_utf8, width_, height_, canvas_.data());
    }

    std::vector<uint8_t> copy = canvas_;
    const uint32_t wire_col = make_rgba(255, 255, 255, 192);
    for (const auto &tri : triangles_) {
        int px[3], py[3];
        for (int k = 0; k < 3; ++k) {
            px[k] = static_cast<int>(clampf(tri.uv[k][0], 0.0f, 1.0f) * static_cast<float>(width_ - 1) + 0.5f);
            py[k] = static_cast<int>(clampf(tri.uv[k][1], 0.0f, 1.0f) * static_cast<float>(height_ - 1) + 0.5f);
        }
        draw_line_rgba(copy, width_, height_, px[0], py[0], px[1], py[1], wire_col);
        draw_line_rgba(copy, width_, height_, px[1], py[1], px[2], py[2], wire_col);
        draw_line_rgba(copy, width_, height_, px[2], py[2], px[0], py[0], wire_col);
    }
    return write_png_rgba(path_utf8, width_, height_, copy.data());
}

bool Studio::import_png(const std::string &path_utf8) {
    uint32_t iw = 0, ih = 0;
    std::vector<uint8_t> rgba;
    if (!read_png_rgba(path_utf8, iw, ih, rgba)) return false;

    preview_override_active_ = false;
    push_undo_snapshot();
    dirty_ = true;

    auto img = std::make_shared<RasterImage>();
    img->width = width_;
    img->height = height_;
    img->rgba = (iw == width_ && ih == height_)
                    ? std::move(rgba)
                    : resample_rgba_bilinear(rgba.data(), iw, ih, width_, height_);

    Layer layer;
    layer.id = next_layer_id_++;
    layer.name = "Imported PNG";
    layer.kind = "import";
    layer.visible = true;
    layer.opacity = 1.0f;
    layer.asset_key = path_utf8;

    layer_rasters_[layer.id] = std::move(img);
    layers_.push_back(std::move(layer));
    composite_and_upload();
    return true;
}

bool Studio::bind_saved_livery_for_car(uint32_t vehicle_id, int garage_slot,
                                       const std::string &car_stem, uint32_t model_handle) {
    namespace fs = std::filesystem;
    const fs::path store_root = host_path(user_data_root()) / "liveries";
    const fs::path bindings_path = store_root / "garage_bindings.json";

    std::string txt;
    JsonVal root;
    if (!read_text_file(bindings_path, txt) || !parse_json(txt, root)) {
        return false;
    }
    const JsonVal *bindings = root.find("bindings");
    if (!bindings || bindings->type != JsonVal::Object) return false;

    const std::string key_exact = std::to_string(vehicle_id) + ":" + std::to_string(garage_slot);
    const JsonVal *entry = bindings->find(key_exact);
    if (!entry) {
        const std::string key_any = std::to_string(vehicle_id) + ":-1";
        entry = bindings->find(key_any);
    }
    if (!entry) return false;

    const std::string stem = sanitize_stem(entry->find("car_stem") ? entry->find("car_stem")->as_str(car_stem) : car_stem);
    const std::string did = entry->find("design_id") ? entry->find("design_id")->as_str() : "";
    if (did.empty()) return false;

    const fs::path albedo_path = store_root / host_path(stem) / host_path(did) / "albedo.png";
    uint32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    if (!read_png_rgba(host_path_utf8(albedo_path), w, h, rgba)) {
        return false;
    }

    const uint32_t lid = fnv1a_32(stem + "#" + std::to_string(vehicle_id) + "#" + std::to_string(garage_slot));
    native::upload_livery_texture(lid, w, h, rgba.data());
    if (model_handle == UINT32_MAX) {
        return false;
    }
    native::bind_model_livery(model_handle, lid);
    return true;
}

// ============================================================================
// Audit JSON & UI Mutators
// ============================================================================

void Studio::update_sha256_cache() const {
    if (!sha256_dirty_) return;
    cached_sha256_ = sha256_hex(canvas_.data(), canvas_.size());
    sha256_dirty_ = false;
}

std::string Studio::canvas_sha256() const {
    update_sha256_cache();
    return cached_sha256_;
}

std::string Studio::audit_json() const {
    update_sha256_cache();
    std::ostringstream os;
    os << std::fixed << std::setprecision(4);
    os << "{"
       << "\"car_id\":" << vehicle_id_ << ","
       << "\"car_stem\":" << json_escape(car_stem_) << ","
       << "\"garage_slot\":" << garage_slot_ << ","
       << "\"resolution\":\"" << width_ << "x" << height_ << "\","
       << "\"active_tool\":" << json_escape(tool_kind_name(active_tool_)) << ","
       << "\"color_rgba\":" << color_rgba_ << ","
       << "\"brush_size_px\":" << brush_size_px_ << ","
       << "\"brush_hardness\":" << brush_hardness_ << ","
       << "\"brush_opacity\":" << brush_opacity_ << ","
       << "\"symmetry\":" << (symmetry_ ? "true" : "false") << ","
       << "\"camera_preset\":" << json_escape(camera_preset_name(active_preset_)) << ","
       << "\"camera_yaw\":" << cam_yaw_ << ","
       << "\"camera_pitch\":" << cam_pitch_ << ","
       << "\"camera_dist\":" << cam_dist_ << ","
       << "\"pointer_x\":" << pointer_x_ << ","
       << "\"pointer_y\":" << pointer_y_ << ","
       << "\"raycast_hit\":" << (last_hit_.hit ? "true" : "false") << ","
       << "\"hit_uv\":[" << last_hit_.uv[0] << "," << last_hit_.uv[1] << "],"
       << "\"hit_part\":" << json_escape(last_hit_.part_name) << ","
       << "\"layer_count\":" << layers_.size() << ","
       << "\"layers\":[";
    for (size_t i = 0; i < layers_.size(); ++i) {
        const auto &l = layers_[i];
        os << "{"
           << "\"id\":" << l.id << ","
           << "\"name\":" << json_escape(l.name) << ","
           << "\"kind\":" << json_escape(l.kind) << ","
           << "\"visible\":" << (l.visible ? "true" : "false") << ","
           << "\"color_rgba\":" << l.color_rgba << ","
           << "\"finish\":" << json_escape(finish_kind_name(l.finish)) << ","
           << "\"opacity\":" << l.opacity << ","
           << "\"uv_x\":" << l.uv_x << ","
           << "\"uv_y\":" << l.uv_y << ","
           << "\"uv_w\":" << l.uv_w << ","
           << "\"uv_h\":" << l.uv_h << ","
           << "\"rot_deg\":" << l.rot_deg << ","
           << "\"flip_x\":" << (l.flip_x ? "true" : "false") << ","
           << "\"asset_key\":" << json_escape(l.asset_key)
           << "}";
        if (i + 1 < layers_.size()) os << ",";
    }
    os << "],"
       << "\"canvas_sha256\":" << json_escape(cached_sha256_) << ","
       << "\"livery_id\":" << livery_id_
       << "}";
    return os.str();
}

void Studio::set_brush_size_px(float px) {
    brush_size_px_ = clampf(px, 1.0f, 512.0f);
}

void Studio::set_brush_hardness(float hardness) {
    brush_hardness_ = clampf(hardness, 0.0f, 1.0f);
}

void Studio::set_brush_opacity(float opacity) {
    brush_opacity_ = clampf(opacity, 0.0f, 1.0f);
}

}  // namespace paint_studio
