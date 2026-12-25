// Shared native bounded PNG decoder and writer for Paint Shop, imported livery packages and gallery service.
#pragma once
#include "core/host_file.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
namespace paint_png {
inline uint32_t png_crc32(const uint8_t *data, size_t len) {
    static const auto table = [] {
        std::array<uint32_t,256> values{};
        for (uint32_t i=0;i<256;++i) {
            uint32_t c=i;
            for (int k=0;k<8;++k) c=(c&1u)?(0xEDB88320u^(c>>1)):(c>>1);
            values[i]=c;
        }
        return values;
    }();
    uint32_t c=0xFFFFFFFFu;
    for(size_t i=0;i<len;++i)c=table[(c^data[i])&0xFFu]^(c>>8);
    return c^0xFFFFFFFFu;
}

struct ZlibInflate {
    const uint8_t *p = nullptr;
    size_t n = 0;
    size_t pos = 0;
    size_t max_output = 0;
    uint32_t bitbuf = 0;
    int bitcnt = 0;
    std::vector<uint8_t> &out;
    bool bad = false;

    ZlibInflate(const uint8_t *d, size_t len, std::vector<uint8_t> &o, size_t max)
        : p(d), n(len), max_output(max), out(o) {}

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
            if (code >= first && code - count < first) {
                const int symbol = index + code - first;
                if (symbol < 0 || symbol >= 288) break;
                return h.sym[symbol];
            }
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
        for (;;) {
            int sym = decode(lit);
            if (bad || sym < 0) return false;
            if (sym < 256) {
                if (out.size() >= max_output) return false;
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
            if (bad || d == 0 || d > out.size() || out.size() + static_cast<size_t>(len) > max_output) return false;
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
                const unsigned complement = p[pos + 2] | (static_cast<unsigned>(p[pos + 3]) << 8);
                pos += 4;
                if ((len ^ complement) != 0xFFFFu || pos + len > n ||
                    len > max_output - out.size()) return false;
                out.insert(out.end(), p + pos, p + pos + len);
                pos += len;
            } else if (type == 1) {
                Huff lit, dist;
                {
                    uint8_t l[288];
                    for (int i = 0; i < 144; ++i) l[i] = 8;
                    for (int i = 144; i < 256; ++i) l[i] = 9;
                    for (int i = 256; i < 280; ++i) l[i] = 7;
                    for (int i = 280; i < 288; ++i) l[i] = 8;
                    build(lit, l, 288);
                    uint8_t dl[30];
                    for (uint8_t &x : dl) x = 5;
                    build(dist, dl, 30);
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

inline uint8_t paeth_predictor(int a, int b, int c) {
    const int p = a + b - c;
    const int pa = std::abs(p - a);
    const int pb = std::abs(p - b);
    const int pc = std::abs(p - c);
    if (pa <= pb && pa <= pc) return static_cast<uint8_t>(a);
    if (pb <= pc) return static_cast<uint8_t>(b);
    return static_cast<uint8_t>(c);
}

inline bool read_png_rgba(const std::string &path_utf8, uint32_t &out_w, uint32_t &out_h,
                   std::vector<uint8_t> &out_rgba) {
    FILE *f = host_fopen(path_utf8.c_str(), "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    const long sz = std::ftell(f);
    if (sz < 33 || static_cast<uint64_t>(sz) > (768ull << 20)) { std::fclose(f); return false; }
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
    uint32_t palette_size = 0;
    bool transparent_key = false;
    uint16_t transparent[3]{};
    for (int i = 0; i < 256; ++i) {
        pal[i][0] = pal[i][1] = pal[i][2] = 0;
        pal[i][3] = 255;
    }

    bool end_seen = false, header_seen = false;
    for (size_t at = 8; at + 12 <= png.size();) {
        const uint32_t len = be32(at);
        if (len > png.size() - at - 12) return false;
        const char *type = reinterpret_cast<const char *>(&png[at + 4]);
        const uint8_t *data = &png[at + 8];
        if (png_crc32(&png[at + 4], static_cast<size_t>(len) + 4) != be32(at + 8 + len)) return false;
        if (std::memcmp(type, "IHDR", 4) == 0) {
            if (header_seen || at != 8 || len != 13) return false;
            header_seen=true;
            w = be32(at + 8);
            h = be32(at + 12);
            depth = data[8];
            color = data[9];
            if (data[10] != 0 || data[11] != 0 || data[12] != 0) return false;  // non-interlaced only
        } else if (std::memcmp(type, "PLTE", 4) == 0) {
            if (!header_seen || len==0 || len%3!=0 || len/3>256) return false;
            palette_size=len/3;
            for (uint32_t i = 0; i < palette_size; ++i) {
                pal[i][0] = data[i * 3];
                pal[i][1] = data[i * 3 + 1];
                pal[i][2] = data[i * 3 + 2];
            }
        } else if (std::memcmp(type, "tRNS", 4) == 0) {
            if (!header_seen) return false;
            if (color==3) {
                if (!palette_size || len>palette_size) return false;
                for (uint32_t i=0;i<len;++i) pal[i][3]=data[i];
            } else if ((color==0 && len==2) || (color==2 && len==6)) {
                transparent_key=true;
                for (uint32_t i=0;i<len/2;++i) transparent[i]=uint16_t(data[i*2]<<8|data[i*2+1]);
            } else return false;
        } else if (std::memcmp(type, "IDAT", 4) == 0) {
            idat.insert(idat.end(), data, data + len);
        } else if (std::memcmp(type, "IEND", 4) == 0) {
            if (len != 0 || at + 12 != png.size()) return false;
            end_seen = true;
            break;
        }
        at += 12 + len;
    }

    if (!header_seen || !end_seen || w == 0 || h == 0 || w > 8192 || h > 8192 || idat.size() < 6) return false;
    int channels = 0;
    switch (color) {
        case 0: channels = 1; break;
        case 2: channels = 3; break;
        case 3: channels = 1; break;
        case 4: channels = 2; break;
        case 6: channels = 4; break;
        default: return false;
    }
    const bool low_depth=depth==1||depth==2||depth==4;
    if ((depth != 8 && depth != 16 && !((color == 3 || color == 0) && low_depth)) ||
        (color==3 && (depth==16 || !palette_size || palette_size>(1u<<depth)))) {
        return false;
    }

    const size_t bpp_bits = static_cast<size_t>(channels) * static_cast<size_t>(depth);
    const size_t stride = (static_cast<size_t>(w) * bpp_bits + 7u) / 8u;
    const size_t bpp = std::max<size_t>(1, bpp_bits / 8u);

    std::vector<uint8_t> raw;
    const size_t expected = (stride + 1u) * static_cast<size_t>(h);
    raw.reserve(expected);
    ZlibInflate z(idat.data(), idat.size() - 4u, raw, expected);
    if (!z.run() || raw.size() != expected) return false;
    uint32_t a = 1, b = 0;
    for (uint8_t byte : raw) {
        a = (a + byte) % 65521u;
        b = (b + a) % 65521u;
    }
    const size_t last = idat.size() - 4;
    const uint32_t adler = (static_cast<uint32_t>(idat[last]) << 24) |
                           (static_cast<uint32_t>(idat[last + 1]) << 16) |
                           (static_cast<uint32_t>(idat[last + 2]) << 8) | idat[last + 3];
    if (((b << 16) | a) != adler) return false;

    out_w = w;
    out_h = h;
    out_rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4u, 255);

    std::vector<uint8_t> prev(stride, 0), cur(stride, 0);
    for (uint32_t y = 0; y < h; ++y) {
        const uint8_t *src = &raw[static_cast<size_t>(y) * (stride + 1u)];
        const uint8_t filter = src[0];
        if (filter > 4) return false;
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
        auto sample16 = [&](size_t index) {
            return depth==16?uint16_t(cur[index*2]<<8|cur[index*2+1]):uint16_t(cur[index]);
        };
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
                px[3] = transparent_key && sample16(x*3)==transparent[0] && sample16(x*3+1)==transparent[1] && sample16(x*3+2)==transparent[2] ? 0 : 255;
            } else if (color == 4) {
                const uint8_t g = cur[x * 2 * step];
                px[0] = px[1] = px[2] = g;
                px[3] = cur[(x * 2 + 1) * step];
            } else if (color == 0) {
                uint16_t value=0;
                if (low_depth) {
                    const uint32_t bit=x*static_cast<uint32_t>(depth);
                    value=uint16_t((cur[bit>>3]>>(8u-static_cast<uint32_t>(depth)-(bit&7u)))&((1u<<depth)-1u));
                } else value=sample16(x);
                const uint8_t g=low_depth?static_cast<uint8_t>(value*255u/((1u<<depth)-1u)):depth==16?static_cast<uint8_t>(value>>8):static_cast<uint8_t>(value);
                px[0] = px[1] = px[2] = g;
                px[3] = transparent_key && value==transparent[0] ? 0 : 255;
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
                if (idx>=palette_size) return false;
                std::memcpy(px, pal[idx], 4);
            }
        }
        prev.swap(cur);
    }
    return true;
}

// Deflate with the format's fixed codes: one pass, most of the gain on flat paint and empty artwork.
inline std::vector<uint8_t> zlib_pack(const std::vector<uint8_t> &raw) {
    std::vector<uint8_t> out{0x78, 0x01};
    out.reserve(raw.size() / 8 + 64);
    uint64_t held = 0;
    int have = 0;
    const auto bits = [&](uint32_t value, int count) {
        held |= uint64_t(value) << have;
        for (have += count; have >= 8; have -= 8, held >>= 8) out.push_back(uint8_t(held));
    };
    struct Code { uint16_t value; uint8_t length; };
    static const auto symbols = [] {
        std::array<Code, 288> table{};
        for (int s = 0; s < 288; ++s) {
            const int length = s < 144 ? 8 : s < 256 ? 9 : s < 280 ? 7 : 8;
            const int code = s < 144 ? 0x30 + s : s < 256 ? 0x190 + s - 144 : s < 280 ? s - 256 : 0xC0 + s - 280;
            uint16_t turned = 0;
            for (int i = 0; i < length; ++i) turned = uint16_t(turned | ((code >> i & 1) << (length - 1 - i)));
            table[size_t(s)] = {turned, uint8_t(length)};
        }
        return table;
    }();
    const auto symbol = [&](int s) { bits(symbols[size_t(s)].value, symbols[size_t(s)].length); };
    const auto copy = [&](uint32_t length, uint32_t distance) {
        if (length == 258) symbol(285);
        else {
            uint32_t v = length - 3, extra = 0;
            if (v >= 8) { extra = 0; for (uint32_t k = v; k >= 8; k >>= 1) ++extra; }
            symbol(int(257 + (extra ? 4 * extra + (v >> extra) : v)));
            if (extra) bits(v & ((1u << extra) - 1), int(extra));
        }
        const uint32_t v = distance - 1;
        uint32_t extra = 0;
        for (uint32_t k = v; k >= 4; k >>= 1) ++extra;
        const uint32_t code = extra ? 2 * extra + (v >> extra) : v;
        uint32_t turned = 0;
        for (int i = 0; i < 5; ++i) turned |= (code >> i & 1) << (4 - i);
        bits(turned, 5);
        if (extra) bits(v & ((1u << extra) - 1), int(extra));
    };
    bits(1, 1); bits(1, 2);
    std::vector<uint32_t> last(1u << 15, 0);  // position + 1
    const size_t n = raw.size();
    for (size_t at = 0; at < n;) {
        size_t length = 0, distance = 0;
        if (at + 4 <= n) {
            uint32_t word;
            std::memcpy(&word, raw.data() + at, 4);
            auto &slot = last[(word * 2654435761u) >> 17];
            if (slot && at + 1 - slot <= 32768) {
                const size_t from = slot - 1, most = std::min<size_t>(258, n - at);
                while (length < most && raw[from + length] == raw[at + length]) ++length;
                distance = at - from;
            }
            slot = uint32_t(at + 1);
        }
        if (length >= 4) { copy(uint32_t(length), uint32_t(distance)); at += length; }
        else symbol(raw[at++]);
    }
    symbol(256);
    if (have) bits(0, 8 - have);
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < n;) {
        for (const size_t stop = std::min(n, i + 3800); i < stop; ++i) { a += raw[i]; b += a; }
        a %= 65521; b %= 65521;
    }
    for (const uint32_t v : {b >> 8, b, a >> 8, a}) out.push_back(uint8_t(v));
    return out;
}

inline bool write_png_rgba(const std::string &path_utf8, uint32_t w, uint32_t h, const uint8_t *rgba) {
    if (w == 0 || h == 0 || !rgba) return false;
    const size_t row = size_t(w) * 4;
    std::vector<uint8_t> raw((row + 1) * h);
    for (uint32_t y = 0; y < h; ++y) {
        uint8_t *dst = &raw[y * (row + 1)];
        const uint8_t *src = rgba + y * row;
        dst[0] = 1;  // each pixel less the one before it
        for (size_t i = 0; i < row; ++i) dst[1 + i] = uint8_t(src[i] - (i < 4 ? 0 : src[i - 4]));
    }
    std::vector<uint8_t> file{137, 80, 78, 71, 13, 10, 26, 10};
    const auto be32 = [&](uint32_t v) { for (int s = 24; s >= 0; s -= 8) file.push_back(uint8_t(v >> s)); };
    const auto chunk = [&](const char *type, const std::vector<uint8_t> &data) {
        be32(uint32_t(data.size()));
        const size_t from = file.size();
        file.insert(file.end(), type, type + 4);
        file.insert(file.end(), data.begin(), data.end());
        be32(png_crc32(file.data() + from, file.size() - from));
    };
    std::vector<uint8_t> header;
    for (const uint32_t v : {w, h}) for (int s = 24; s >= 0; s -= 8) header.push_back(uint8_t(v >> s));
    header.insert(header.end(), {8, 6, 0, 0, 0});
    chunk("IHDR", header);
    chunk("IDAT", zlib_pack(raw));
    chunk("IEND", {});
    FILE *f = host_fopen(path_utf8.c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(file.data(), 1, file.size(), f) == file.size();
    return std::fclose(f) == 0 && ok;
}

} // namespace paint_png
