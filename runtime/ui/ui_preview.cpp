// ui_preview.cpp - see ui_preview.h.
#include "../core/host_file.h"
#include "ui_preview.h"

#include "added_car_files.h"
#include "cooker/retail_formats.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>

#include "../platform/platform.h"

namespace ui_preview {
namespace {
std::string g_root;
ui_art::AddTexture g_add = nullptr;
std::map<std::string, Pic> g_cache;

uint32_t rd32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

// One 0TSR v6 archive, indexed once; entries are read with fseek (CT.RES is 60 MB).
struct Index {
    std::string path;
    bool tried = false;
    struct E { uint32_t off, size; };
    std::map<std::string, E> entries;
    bool open(const char *rel, bool allow_mods = true) {
        if (tried) return !entries.empty();
        tried = true;
        char found[1024];
        const char *mods = getenv("EOD_MOD_DIR");
        if (allow_mods && mods && *mods && platform_find_file(mods, rel, found, sizeof found)) path = found;
        if (allow_mods && path.empty() && !g_root.empty()) {
            // Also probe <game_root>/../mods/combined and <game_root>/mods/combined for integrated mod packs
            const std::string candidates[] = {
                g_root + "/mods/combined",
                g_root + "/../mods/combined",
            };
            for (const auto &cand : candidates) {
                if (platform_find_file(cand.c_str(), rel, found, sizeof found)) { path = found; break; }
            }
        }
        if (path.empty()) {
            if (g_root.empty() || !platform_find_file(g_root.c_str(), rel, found, sizeof found)) return false;
            path = found;
        }
        FILE *f = host_fopen(found, "rb");
        if (!f) return false;
        uint8_t head[0x28];
        if (fread(head, 1, sizeof head, f) != sizeof head || memcmp(head, "0TSR", 4) != 0 || rd32(head + 8) != 6) { fclose(f); return false; }
        const uint32_t dir = rd32(head + 20), count = rd32(head + 24);
        if (count > 4096) { fclose(f); return false; }
        std::vector<uint8_t> d((size_t)count * 0x44);
        if (fseek(f, (long)dir, SEEK_SET) != 0 || fread(d.data(), 1, d.size(), f) != d.size()) { fclose(f); return false; }
        fclose(f);
        for (uint32_t i = 0; i < count; i++) {
            const uint8_t *e = &d[(size_t)i * 0x44];
            entries[std::string((const char *)e, strnlen((const char *)e, 32))] = {dir + rd32(e + 0x2C), rd32(e + 0x28)};
        }
        return true;
    }
    bool read(const std::string &name, std::vector<uint8_t> &out) {
        auto it = entries.find(name);
        if (it == entries.end() || it->second.size > (4u << 20)) return false;
        FILE *f = host_fopen(path.c_str(), "rb");
        if (!f) return false;
        out.resize(it->second.size);
        const bool ok = fseek(f, (long)it->second.off, SEEK_SET) == 0 && fread(out.data(), 1, out.size(), f) == out.size();
        fclose(f);
        return ok;
    }
} g_big, g_uicar, g_retail_uicar;

std::string slug(const std::string &name) {
    std::string s;
    for (char c : name) if (std::isalnum((unsigned char)c)) s.push_back((char)std::tolower((unsigned char)c));
    if (s.size() > 2 && s.substr(s.size() - 2) == "mp") s.resize(s.size() - 2);
    if (s == "home" || s == "homeba1") return "homebase";
    if (s == "woodly" || s == "afton") return "afton";
    if (s == "spring1") return "springfield";
    if (s == "dennis1") return "dennison";
    if (s == "hastin1") return "hastings";
    if (s == "mankat1") return "mankato";
    if (s == "bemidj1") return "bemidji";
    return s;
}
// ---- zlib inflate (RFC 1950/1951), enough for PNG IDAT: stored, fixed and dynamic Huffman blocks.
struct Inflate {
    const uint8_t *p;
    size_t n, pos = 0;
    uint32_t bitbuf = 0;
    int bitcnt = 0;
    std::vector<uint8_t> &out;
    bool bad = false;
    Inflate(const uint8_t *d, size_t len, std::vector<uint8_t> &o) : p(d), n(len), out(o) {}
    int bits(int need) {
        while (bitcnt < need) {
            if (pos >= n) { bad = true; return 0; }
            bitbuf |= (uint32_t)p[pos++] << bitcnt;
            bitcnt += 8;
        }
        const int v = (int)(bitbuf & ((1u << need) - 1));
        bitbuf >>= need;
        bitcnt -= need;
        return v;
    }
    struct Huff { int16_t count[16] = {}, sym[288] = {}; };
    static void build(Huff &h, const uint8_t *len, int nsym) {
        int offs[16] = {};
        for (int i = 0; i < nsym; i++) h.count[len[i]]++;
        h.count[0] = 0;
        for (int i = 1; i < 16; i++) offs[i] = offs[i - 1] + h.count[i - 1];
        for (int i = 0; i < nsym; i++) if (len[i]) h.sym[offs[len[i]]++] = (int16_t)i;
    }
    int decode(const Huff &h) {
        int code = 0, first = 0, index = 0;
        for (int len = 1; len < 16; len++) {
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
        static const uint16_t lbase[29] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
        static const uint8_t lext[29] = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
        static const uint16_t dbase[30] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
        static const uint8_t dext[30] = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};
        for (;;) {
            int sym = decode(lit);
            if (bad || sym < 0) return false;
            if (sym < 256) { out.push_back((uint8_t)sym); continue; }
            if (sym == 256) return true;
            sym -= 257;
            if (sym >= 29) return false;
            const int len = lbase[sym] + bits(lext[sym]);
            const int ds = decode(dist);
            if (bad || ds < 0 || ds >= 30) return false;
            const size_t d = dbase[ds] + bits(dext[ds]);
            if (bad || d > out.size() || out.size() + len > (64u << 20)) return false;
            for (int i = 0; i < len; i++) out.push_back(out[out.size() - d]);
        }
    }
    bool run() {
        if (n < 2 || (p[0] & 0x0F) != 8 || ((p[0] << 8) | p[1]) % 31 != 0 || (p[1] & 0x20)) return false;
        pos = 2;
        int last;
        do {
            last = bits(1);
            const int type = bits(2);
            if (bad) return false;
            if (type == 0) {
                bitbuf = 0; bitcnt = 0;
                if (pos + 4 > n) return false;
                const unsigned len = p[pos] | (p[pos + 1] << 8);
                pos += 4;
                if (pos + len > n) return false;
                out.insert(out.end(), p + pos, p + pos + len);
                pos += len;
            } else if (type == 1) {
                static Huff lit, dist;
                static bool built = false;
                if (!built) {
                    uint8_t l[288];
                    for (int i = 0; i < 144; i++) l[i] = 8;
                    for (int i = 144; i < 256; i++) l[i] = 9;
                    for (int i = 256; i < 280; i++) l[i] = 7;
                    for (int i = 280; i < 288; i++) l[i] = 8;
                    build(lit, l, 288);
                    uint8_t dl[30];
                    for (uint8_t &x : dl) x = 5;
                    build(dist, dl, 30);
                    built = true;
                }
                if (!codes(lit, dist)) return false;
            } else if (type == 2) {
                const int nlen = bits(5) + 257, ndist = bits(5) + 1, ncode = bits(4) + 4;
                static const uint8_t order[19] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
                uint8_t lens[320] = {};
                for (int i = 0; i < ncode; i++) lens[order[i]] = (uint8_t)bits(3);
                Huff lencode;
                build(lencode, lens, 19);
                uint8_t all[320] = {};
                int i = 0;
                while (i < nlen + ndist) {
                    const int sym = decode(lencode);
                    if (bad || sym < 0) return false;
                    if (sym < 16) { all[i++] = (uint8_t)sym; continue; }
                    int rep = 0;
                    uint8_t val = 0;
                    if (sym == 16) { if (!i) return false; val = all[i - 1]; rep = 3 + bits(2); }
                    else if (sym == 17) rep = 3 + bits(3);
                    else rep = 11 + bits(7);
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
}  // namespace

bool decode_png(const std::vector<uint8_t> &png, int &w, int &h, std::vector<uint32_t> &rgba) {
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    if (png.size() < 33 || memcmp(png.data(), sig, 8) != 0) return false;
    auto be32 = [&](size_t at) { return (uint32_t)png[at] << 24 | (uint32_t)png[at + 1] << 16 | (uint32_t)png[at + 2] << 8 | png[at + 3]; };
    int depth = 0, color = 0;
    std::vector<uint8_t> idat;
    uint32_t pal[256];
    for (uint32_t &c : pal) c = 0xFF000000u;
    bool have_trns_key = false;
    uint16_t trns_key[3] = {};
    for (size_t at = 8; at + 12 <= png.size();) {
        const uint32_t len = be32(at);
        if (len > png.size() - at - 12) return false;
        const char *type = (const char *)&png[at + 4];
        const uint8_t *data = &png[at + 8];
        if (!memcmp(type, "IHDR", 4) && len >= 13) {
            w = (int)be32(at + 8); h = (int)be32(at + 12);
            depth = data[8]; color = data[9];
            if (data[10] || data[11] || data[12]) return false;  // interlaced: placeholder art instead
        } else if (!memcmp(type, "PLTE", 4)) {
            for (uint32_t i = 0; i < len / 3 && i < 256; i++) pal[i] = data[i * 3] | data[i * 3 + 1] << 8 | data[i * 3 + 2] << 16 | 0xFF000000u;
        } else if (!memcmp(type, "tRNS", 4)) {
            if (color == 3) for (uint32_t i = 0; i < len && i < 256; i++) pal[i] = (pal[i] & 0x00FFFFFFu) | (uint32_t)data[i] << 24;
            else if (color == 0 && len >= 2) { have_trns_key = true; trns_key[0] = (uint16_t)(data[0] << 8 | data[1]); }
            else if (color == 2 && len >= 6) { have_trns_key = true; for (int c = 0; c < 3; c++) trns_key[c] = (uint16_t)(data[c * 2] << 8 | data[c * 2 + 1]); }
        } else if (!memcmp(type, "IDAT", 4)) {
            idat.insert(idat.end(), data, data + len);
        } else if (!memcmp(type, "IEND", 4)) {
            break;
        }
        at += 12 + len;
    }
    if (w <= 0 || h <= 0 || w > 2048 || h > 2048) return false;
    int channels = 0;
    switch (color) { case 0: channels = 1; break; case 2: channels = 3; break; case 3: channels = 1; break; case 4: channels = 2; break; case 6: channels = 4; break; default: return false; }
    if (!(depth == 8 || depth == 16 || (color == 3 && (depth == 1 || depth == 2 || depth == 4)) || (color == 0 && depth < 8 && depth >= 1)))
        return false;
    const size_t bpp_bits = (size_t)channels * depth;
    const size_t stride = ((size_t)w * bpp_bits + 7) / 8, bpp = std::max<size_t>(1, bpp_bits / 8);
    std::vector<uint8_t> raw;
    raw.reserve((stride + 1) * h);
    Inflate z(idat.data(), idat.size(), raw);
    if (!z.run() || raw.size() < (stride + 1) * (size_t)h) return false;
    std::vector<uint8_t> prev(stride, 0), cur(stride);
    rgba.assign((size_t)w * h, 0);
    for (int y = 0; y < h; y++) {
        const uint8_t *line = &raw[(stride + 1) * y];
        const int filter = line[0];
        for (size_t x = 0; x < stride; x++) {
            const int a = x >= bpp ? cur[x - bpp] : 0, b = prev[x], c = x >= bpp ? prev[x - bpp] : 0;
            int v = line[1 + x];
            switch (filter) {
            case 0: break;
            case 1: v += a; break;
            case 2: v += b; break;
            case 3: v += (a + b) / 2; break;
            case 4: { const int pp = a + b - c, pa = std::abs(pp - a), pb = std::abs(pp - b), pc = std::abs(pp - c);
                      v += (pa <= pb && pa <= pc) ? a : (pb <= pc ? b : c); break; }
            default: return false;
            }
            cur[x] = (uint8_t)v;
        }
        for (int x = 0; x < w; x++) {
            uint32_t px;
            auto sample = [&](int ch) -> uint16_t {  // channel ch of pixel x at full depth
                if (depth == 16) return (uint16_t)(cur[(x * channels + ch) * 2] << 8 | cur[(x * channels + ch) * 2 + 1]);
                if (depth == 8) return cur[x * channels + ch];
                const int per = 8 / depth, shift = 8 - depth * (x % per + 1);
                return (uint16_t)((cur[x / per] >> shift) & ((1 << depth) - 1));
            };
            auto to8 = [&](uint16_t v) -> uint32_t { return depth == 16 ? v >> 8 : depth == 8 ? v : (uint32_t)(v * 255 / ((1 << depth) - 1)); };
            switch (color) {
            case 3: px = pal[sample(0) & 0xFF]; break;
            case 0: { const uint32_t g = to8(sample(0)); px = g | g << 8 | g << 16 | (have_trns_key && sample(0) == trns_key[0] ? 0u : 0xFF000000u); break; }
            case 4: { const uint32_t g = to8(sample(0)); px = g | g << 8 | g << 16 | to8(sample(1)) << 24; break; }
            case 2: { const bool key = have_trns_key && sample(0) == trns_key[0] && sample(1) == trns_key[1] && sample(2) == trns_key[2];
                      px = to8(sample(0)) | to8(sample(1)) << 8 | to8(sample(2)) << 16 | (key ? 0u : 0xFF000000u); break; }
            default: px = to8(sample(0)) | to8(sample(1)) << 8 | to8(sample(2)) << 16 | to8(sample(3)) << 24; break;
            }
            rgba[(size_t)y * w + x] = px;
        }
        std::swap(prev, cur);
    }
    return true;
}

void init(const std::string &game_root, ui_art::AddTexture add) { g_root = game_root; g_add = add; }

Pic file(const std::string &path) {
    if (path.empty()) return {};
    const std::string key = "f:" + path;
    auto it = g_cache.find(key);
    if (it != g_cache.end()) return it->second;
    Pic p;
    if (g_add) {
        std::vector<uint8_t> bytes;
        if (FILE *f = host_fopen(path.c_str(), "rb")) {
            if (fseek(f, 0, SEEK_END) == 0) {
                const long n = ftell(f);
                if (n > 0 && n <= (16l << 20) && fseek(f, 0, SEEK_SET) == 0) {
                    bytes.resize((size_t)n);
                    if (fread(bytes.data(), 1, bytes.size(), f) != bytes.size()) bytes.clear();
                }
            }
            fclose(f);
        }
        int w = 0, h = 0;
        std::vector<uint32_t> rgba;
        if (!bytes.empty() && decode_png(bytes, w, h, rgba)) {
            p.tex = g_add(w, h, rgba.data());
            p.aspect = (float)w / (float)h;
        }
    }
    g_cache[key] = p;  // decoded once per path, also when it failed
    return p;
}

static std::string (*g_added_picture)(const std::string &) = nullptr;
void set_added_track_pictures(std::string (*path_of)(const std::string &)) { g_added_picture = path_of; }
std::string added_track_picture(const std::string &name) { return g_added_picture ? g_added_picture(name) : std::string(); }

Pic track(const std::string &name) {
    if (g_added_picture)
        if (const std::string path = g_added_picture(name); !path.empty())
            if (const Pic p = file(path); p.ok()) return p;
    const std::string key = "t:" + name;
    auto it = g_cache.find(key);
    if (it != g_cache.end()) return it->second;
    Pic p;
    std::vector<uint8_t> t;
    if (g_add && g_big.open("DATA/RES/UIBIG.RES") && (g_big.read("l-" + slug(name) + ".img", t) || g_big.read("l-default.img", t)) && t.size() >= 64 + 1024 + 512 * 512) {
        const uint32_t w = rd32(&t[0]), h = rd32(&t[4]);
        if (w == 512 && h == 512) {
            std::vector<uint32_t> rgba((size_t)w * h);
            uint32_t pal[256];
            for (int i = 0; i < 256; i++) { const uint8_t *c = &t[64 + 4 * i]; pal[i] = c[0] | (c[1] << 8) | (c[2] << 16) | 0xFF000000u; }
            for (size_t i = 0; i < rgba.size(); i++) rgba[i] = pal[t[64 + 1024 + i]];
            p.tex = g_add((int)w, (int)h, rgba.data());
            p.v0 = 132.0f / 512; p.v1 = 1;          // the map with the photo and the name label (the top band is a hint text)
            p.aspect = 512.0f / (512 - 132);
        }
    }
    g_cache[key] = p;
    return p;
}

Pic car(uint32_t number) {
    if (!number) return {};
    const std::string key = "c:" + std::to_string(number);
    auto it = g_cache.find(key);
    if (it != g_cache.end()) return it->second;
    Pic p;
    std::vector<uint8_t> t;
    ui_art::Image img;
    const std::string tm0_entry = "uicar_" + std::to_string(number) + ".tm0";
    const std::string tex_entry = "uicar_" + std::to_string(number) + ".tex";
    // Check modded UICAR.RES first (Phantom, NASCAR Cup Cars, custom cars), then retail UICAR.RES.
    bool loaded = false;
    if (const auto added = added_car::paint(number); g_add && !added.empty()) {
        // "PIC8", width, height, 256 RGBA colours, then one byte per pixel.
        eod::cooker::Archive a;
        std::string error;
        if (a.open(added, error, false) && a.read_member(std::to_string(number) + ".pic", t) && t.size() > 1032 && !memcmp(t.data(), "PIC8", 4)) {
            const int w = t[4] | t[5] << 8, h = t[6] | t[7] << 8;
            if (w && h && t.size() == 1032 + size_t(w) * h) {
                std::vector<uint32_t> rgba(size_t(w) * h);
                for (size_t i = 0; i < size_t(w) * h; ++i) memcpy(&rgba[i], &t[8 + t[1032 + i] * 4], 4);
                p.tex = g_add(w, h, rgba.data());
                p.aspect = float(w) / float(h);
            }
        }
    } else if (g_add) {
        if (g_uicar.open("DATA/RES/UICAR.RES", true)) {
            loaded = (g_uicar.read(tm0_entry, t) || g_uicar.read(tex_entry, t)) && ui_art::decode_tex(t, img);
        }
        if (!loaded && g_retail_uicar.open("DATA/RES/UICAR.RES", false)) {
            loaded = (g_retail_uicar.read(tm0_entry, t) || g_retail_uicar.read(tex_entry, t)) && ui_art::decode_tex(t, img);
        }
        // A car stands on nothing: solid corners are a developer's test card left on the disc (296, a Hurricane).
        // Without a picture the menu draws the car from its model.
        if (loaded && img.w > 4 && img.h > 4) {
            const auto solid = [&](int x, int y) { return (img.rgba[size_t(y) * size_t(img.w) + size_t(x)] >> 24) > 200; };
            loaded = !(solid(1, 1) && solid(img.w - 2, 1));
            if (!loaded) std::fprintf(stderr, "[ui] car %u has only a test card for a picture\n", number);
        }
        if (loaded) {
            p.tex = g_add(img.w, img.h, img.rgba.data());
            p.aspect = (float)img.w / (float)img.h;
        }
    }
    g_cache[key] = p;
    return p;
}
}  // namespace ui_preview
