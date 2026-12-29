// Cook orchestration: retail disc -> cooked/{tracks,cars}/*, shared.eodpak, manifest.bin.
// One job per track archive and per car archive (each job also cooks its own texture batch);
// jobs fill private buffers and hand finished files to a single writer thread.
#include "cooker/cooker.h"
#include "cooker/surface_check.h"
#include "cooker/retail_formats.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <thread>
#include <unordered_map>

#if defined(__APPLE__)
#include <CommonCrypto/CommonDigest.h>
#include <fcntl.h>
#include <unistd.h>
#elif defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <io.h>
#else
#include <fcntl.h>
#include <openssl/evp.h>
#include <unistd.h>
#endif

namespace eod::cooker {
namespace A = eod::assets;
namespace fs = std::filesystem;

namespace {

constexpr const char *kSharedRes[] = {"HOBBYSET.RES", "RACE.RES", "PART.RES", "COMMON.RES", "GENESIS.RES"};

// ------------------------------------------------------------------ hashing
class Sha256 {
public:
    Sha256() {
#if defined(__APPLE__)
        CC_SHA256_Init(&ctx_);
#elif defined(_WIN32)
        BCryptOpenAlgorithmProvider(&alg_, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
        BCryptCreateHash(alg_, &hash_, nullptr, 0, nullptr, 0, 0);
#else
        ctx_ = EVP_MD_CTX_new();
        EVP_DigestInit_ex(ctx_, EVP_sha256(), nullptr);
#endif
    }
    ~Sha256() {
#if defined(_WIN32)
        if (hash_) BCryptDestroyHash(hash_);
        if (alg_) BCryptCloseAlgorithmProvider(alg_, 0);
#elif !defined(__APPLE__)
        EVP_MD_CTX_free(ctx_);
#endif
    }
    Sha256(const Sha256 &) = delete;
    Sha256 &operator=(const Sha256 &) = delete;
    void update(const void *p, size_t n) {
        const auto *b = static_cast<const uint8_t *>(p);
        while (n) {  // chunk: platform length types are 32-bit
            const size_t k = std::min<size_t>(n, 1u << 30);
#if defined(__APPLE__)
            CC_SHA256_Update(&ctx_, b, CC_LONG(k));
#elif defined(_WIN32)
            BCryptHashData(hash_, const_cast<PUCHAR>(b), ULONG(k), 0);
#else
            EVP_DigestUpdate(ctx_, b, k);
#endif
            b += k;
            n -= k;
        }
    }
    void finish(uint8_t out[32]) {
#if defined(__APPLE__)
        CC_SHA256_Final(out, &ctx_);
#elif defined(_WIN32)
        BCryptFinishHash(hash_, out, 32, 0);
#else
        unsigned len = 32;
        EVP_DigestFinal_ex(ctx_, out, &len);
#endif
    }

private:
#if defined(__APPLE__)
    CC_SHA256_CTX ctx_{};
#elif defined(_WIN32)
    BCRYPT_ALG_HANDLE alg_ = nullptr;
    BCRYPT_HASH_HANDLE hash_ = nullptr;
#else
    EVP_MD_CTX *ctx_ = nullptr;
#endif
};

uint64_t fnv1a64(const void *p, size_t n, uint64_t h = 0xCBF29CE484222325ull) {
    const auto *b = static_cast<const uint8_t *>(p);
    for (size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 0x100000001B3ull;
    return h;
}

// ------------------------------------------------------------------ strings
std::string lower(std::string_view s) {
    std::string r(s);
    for (auto &c : r) c = char(std::tolower(uint8_t(c)));
    return r;
}
std::string upper(std::string_view s) {
    std::string r(s);
    for (auto &c : r) c = char(std::toupper(uint8_t(c)));
    return r;
}
bool has(std::string_view hay, std::string_view needle) { return hay.find(needle) != std::string_view::npos; }
bool starts(std::string_view s, std::string_view p) { return s.substr(0, p.size()) == p; }
bool ends(std::string_view s, std::string_view p) { return s.size() >= p.size() && s.substr(s.size() - p.size()) == p; }
std::string stem_of(std::string_view name) {
    const size_t dot = name.rfind('.');
    return std::string(dot == std::string_view::npos ? name : name.substr(0, dot));
}
std::string trim(std::string_view s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(uint8_t(s[a]))) ++a;
    while (b > a && std::isspace(uint8_t(s[b - 1]))) --b;
    return std::string(s.substr(a, b - a));
}
std::vector<float> parse_floats(std::string_view s) {
    std::vector<float> out;
    std::string tok;
    for (size_t i = 0; i <= s.size(); ++i) {
        if (i == s.size() || s[i] == ',') {
            const std::string t = trim(tok);
            if (!t.empty()) {
                char *end = nullptr;
                const float v = std::strtof(t.c_str(), &end);
                if (end == t.c_str() || *end) return {};
                out.push_back(v);
            }
            tok.clear();
        } else {
            tok += s[i];
        }
    }
    return out;
}
std::optional<long> parse_int(std::string_view s) {
    const std::string t = trim(s);
    if (t.empty()) return std::nullopt;
    char *end = nullptr;
    const long v = std::strtol(t.c_str(), &end, 0);
    if (*end) return std::nullopt;
    return v;
}

struct StringTable {
    std::vector<char> bytes{'\0'};
    std::unordered_map<std::string, uint32_t> index;
    uint32_t add(std::string_view s) {
        if (s.empty()) return 0;
        auto [it, inserted] = index.try_emplace(std::string(s), uint32_t(bytes.size()));
        if (inserted) {
            bytes.insert(bytes.end(), s.begin(), s.end());
            bytes.push_back('\0');
        }
        return it->second;
    }
};

// ------------------------------------------------------------- file builder
struct FileBuilder {
    struct Sec {
        A::Section id;
        uint32_t stride;
        uint64_t count;
        std::vector<uint8_t> bytes;
    };
    std::vector<Sec> secs;

    template <class T>
    void add(A::Section id, const std::vector<T> &v) {
        add_raw(id, sizeof(T), v.data(), v.size());
    }
    void add_raw(A::Section id, uint32_t stride, const void *p, uint64_t count) {
        Sec s{id, stride, count, {}};
        s.bytes.assign(static_cast<const uint8_t *>(p), static_cast<const uint8_t *>(p) + stride * count);
        secs.push_back(std::move(s));
    }
    std::vector<uint8_t> build(A::FileKind kind, std::string_view name, const uint8_t sha[32]) const {
        const uint64_t header_bytes = A::align_up(sizeof(A::FileHeader) + secs.size() * sizeof(A::SectionEntry));
        uint64_t cursor = header_bytes;
        std::vector<A::SectionEntry> table;
        for (const auto &s : secs) {
            table.push_back({s.id, s.stride, cursor, s.count});
            cursor = A::align_up(cursor + s.bytes.size());
        }
        std::vector<uint8_t> out(cursor, 0);
        A::FileHeader h{};
        std::memcpy(h.magic, A::kFileMagic, 8);
        h.schema_version = A::kAssetSchemaVersion;
        h.kind = kind;
        h.section_count = uint32_t(secs.size());
        h.header_bytes = uint32_t(header_bytes);
        h.file_bytes = cursor;
        std::memcpy(h.source_sha256, sha, 32);
        std::memcpy(h.name, name.data(), std::min<size_t>(name.size(), sizeof(h.name) - 1));
        std::memcpy(out.data(), &h, sizeof h);
        std::memcpy(out.data() + sizeof h, table.data(), table.size() * sizeof(A::SectionEntry));
        for (size_t i = 0; i < secs.size(); ++i)
            if (!secs[i].bytes.empty()) std::memcpy(out.data() + table[i].offset, secs[i].bytes.data(), secs[i].bytes.size());
        return out;
    }
};

// ------------------------------------------------------------- transforms
struct M4 {
    float m[16];  // row-major, p_world = M * p_local
};
M4 identity() { return {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}}; }
M4 mul(const M4 &a, const M4 &b) {
    M4 r{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            float s = 0;
            for (int k = 0; k < 4; ++k) s += a.m[i * 4 + k] * b.m[k * 4 + j];
            r.m[i * 4 + j] = s;
        }
    return r;
}
// Native rows (r0, r1, r2 basis, row 3 position; world = x*r0 + y*r1 + z*r2 + p).
M4 from_rows(const float *r) {
    return {{r[0], r[3], r[6], r[9], r[1], r[4], r[7], r[10], r[2], r[5], r[8], r[11], 0, 0, 0, 1}};
}
// Heading = yaw about +Y, pitch about +X, roll about +Z; M = T * Ry(h) Rx(p) Rz(r) * S.
M4 compose(const float pos[3], const float hpr[3], const float scl[3]) {
    const double d2r = 3.14159265358979323846 / 180.0;
    const double ch = std::cos(hpr[0] * d2r), sh = std::sin(hpr[0] * d2r);
    const double cp = std::cos(hpr[1] * d2r), sp = std::sin(hpr[1] * d2r);
    const double cr = std::cos(hpr[2] * d2r), sr = std::sin(hpr[2] * d2r);
    const double ry[3][3] = {{ch, 0, sh}, {0, 1, 0}, {-sh, 0, ch}};
    const double rx[3][3] = {{1, 0, 0}, {0, cp, -sp}, {0, sp, cp}};
    const double rz[3][3] = {{cr, -sr, 0}, {sr, cr, 0}, {0, 0, 1}};
    double t[3][3], r[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            t[i][j] = 0;
            for (int k = 0; k < 3; ++k) t[i][j] += ry[i][k] * rx[k][j];
        }
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            r[i][j] = 0;
            for (int k = 0; k < 3; ++k) r[i][j] += t[i][k] * rz[k][j];
        }
    M4 m = identity();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) m.m[i * 4 + j] = float(r[i][j] * scl[j]);
        m.m[i * 4 + 3] = pos[i];
    }
    return m;
}
void decompose(const M4 &m, float pos[3], float hpr[3], float scl[3]) {
    for (int i = 0; i < 3; ++i) pos[i] = m.m[i * 4 + 3];
    double r[3][3];
    for (int c = 0; c < 3; ++c) {
        const double n = std::sqrt(double(m.m[c]) * m.m[c] + double(m.m[4 + c]) * m.m[4 + c] + double(m.m[8 + c]) * m.m[8 + c]);
        const double s = n == 0.0 ? 1.0 : n;
        for (int i = 0; i < 3; ++i) r[i][c] = m.m[i * 4 + c] / s;
        scl[c] = std::fabs(s - 1.0) < 1e-4 ? 1.0f : float(s);
    }
    const double sp = std::clamp(-r[1][2], -1.0, 1.0);
    const double pitch = std::asin(sp);
    double heading, roll;
    if (std::fabs(std::cos(pitch)) > 1e-5) {
        heading = std::atan2(r[0][2], r[2][2]);
        roll = std::atan2(r[1][0], r[1][1]);
    } else {
        heading = std::atan2(-r[2][0], r[0][0]);
        roll = 0.0;
    }
    const double r2d = 180.0 / 3.14159265358979323846;
    hpr[0] = float(heading * r2d);
    hpr[1] = float(pitch * r2d);
    hpr[2] = float(roll * r2d);
}

// ---------------------------------------------------------------- textures
const char *const kWaterTokens[] = {"sween", "water", "h2o", "pond", "puddle", "river", "lake"};
const char *const kDecalTokens[] = {"rdwr", "wear", "skid", "decal", "tire", "shadow", "shad", "shd", "dirtov", "ovl", "grsov"};

struct CookedTexture {
    std::string name;
    uint32_t width = 0, height = 0, levels = 0;
    A::AlphaKind alpha = A::AlphaKind::Opaque;
    uint32_t flags = 0;  // MaterialFlags
    uint8_t avg[3] = {140, 140, 140};
    uint64_t index_key = 0, palette_key = 0;
    std::vector<uint8_t> texels;  // all levels, each kSectionAlign-aligned
    bool from_shared = false;
};

// Full mip chain, box filter, each level padded to kSectionAlign.
void build_mips(CookedTexture &t, std::vector<uint8_t> level) {
    uint32_t w = t.width, h = t.height;
    t.levels = 0;
    for (;;) {
        const size_t at = t.texels.size();
        t.texels.resize(A::align_up(at + level.size()));
        std::memcpy(t.texels.data() + at, level.data(), level.size());
        ++t.levels;
        if (w == 1 && h == 1) break;
        const uint32_t nw = std::max(1u, w / 2), nh = std::max(1u, h / 2);
        std::vector<uint8_t> next(size_t(nw) * nh * 4);
        for (uint32_t y = 0; y < nh; ++y)
            for (uint32_t x = 0; x < nw; ++x)
                for (int c = 0; c < 4; ++c) {
                    const uint32_t x0 = std::min(w - 1, x * 2), x1 = std::min(w - 1, x * 2 + 1);
                    const uint32_t y0 = std::min(h - 1, y * 2), y1 = std::min(h - 1, y * 2 + 1);
                    const uint32_t s = level[(size_t(y0) * w + x0) * 4 + c] + level[(size_t(y0) * w + x1) * 4 + c] +
                                       level[(size_t(y1) * w + x0) * 4 + c] + level[(size_t(y1) * w + x1) * 4 + c];
                    next[(size_t(y) * nw + x) * 4 + c] = uint8_t((s + 2) / 4);
                }
        level.swap(next);
        w = nw;
        h = nh;
    }
}

// Decode + bake alpha treatment. Track textures: water / road-wear blend overlays get baked
// translucency; everything else is cutout (>=1% zero-alpha texels, binarised) or opaque.
bool cook_texture(const std::string &name, const uint8_t *raw, size_t size, bool track_rules, CookedTexture &out) {
    DecodedTexture d;
    std::string err;
    if (!decode_texture(raw, size, d, err, /*expand_half_alpha=*/false)) return false;
    out.name = name;
    out.width = d.width;
    out.height = d.height;
    std::vector<uint8_t> px = std::move(d.rgba);
    const size_t n = size_t(d.width) * d.height;
    uint8_t max_a = 0, min_a = 255;
    uint64_t sum_a = 0, zeros = 0;
    for (size_t i = 0; i < n; ++i) {
        const uint8_t a = px[i * 4 + 3];
        max_a = std::max(max_a, a);
        min_a = std::min(min_a, a);
        sum_a += a;
        zeros += a == 0;
    }
    const double avg_a = n ? double(sum_a) / double(n) : 255.0;
    const uint8_t semi_hi = max_a > 128 ? 239 : 112;
    bool has_semi_alpha = false;
    for (size_t i = 0; i < n; ++i) {
        const uint8_t a = px[i * 4 + 3];
        if (a > 16 && a < semi_hi) {
            has_semi_alpha = true;
            break;
        }
    }
    const std::string low = lower(name);
    bool water = false, decal_name = false;
    for (const char *t : kWaterTokens) water |= has(low, t);
    for (const char *t : kDecalTokens) decal_name |= has(low, t);
    if (!track_rules) water = decal_name = false;
    const bool decal_blend = min_a < 120 && avg_a < 170.0 && decal_name;
    const bool blend = track_rules && (water || decal_blend || (has_semi_alpha && min_a < 120));
    if (blend) {
        out.alpha = A::AlphaKind::Blend;
        if (water) {
            out.flags |= A::MAT_WATER;
            double chroma = 0;
            for (size_t i = 0; i < n; ++i) chroma += std::abs(int(px[i * 4]) - int(px[i * 4 + 2]));
            chroma = n ? chroma / double(n) : 0.0;
            for (size_t i = 0; i < n; ++i) {
                uint8_t *p = &px[i * 4];
                if (chroma < 14.0) {  // monochrome ripple overlay -> translucent blue-teal water
                    const double l = std::clamp((p[0] + p[1] + p[2]) / 3.0 / 255.0, 0.0, 1.0);
                    p[0] = uint8_t(std::clamp(38.0 + l * 135.0, 0.0, 255.0));
                    p[1] = uint8_t(std::clamp(78.0 + l * 145.0, 0.0, 255.0));
                    p[2] = uint8_t(std::clamp(112.0 + l * 135.0, 0.0, 255.0));
                }
                p[3] = uint8_t(std::clamp(float(p[3]) * 2.1f, 45.0f, 185.0f));
            }
        } else if (max_a <= 132) {
            for (size_t i = 0; i < n; ++i) px[i * 4 + 3] = uint8_t(std::clamp(float(px[i * 4 + 3]) * 2.0f, 0.0f, 225.0f));
        }
        if (decal_name) out.flags |= A::MAT_ROAD_WEAR;
    } else if (n && double(zeros) / double(n) >= 0.01) {
        out.alpha = A::AlphaKind::Cutout;
        const uint8_t cut_thresh = max_a <= 128 ? 64 : 128;
        for (size_t i = 0; i < n; ++i) px[i * 4 + 3] = px[i * 4 + 3] >= cut_thresh ? 255 : 0;
    } else {
        out.alpha = A::AlphaKind::Opaque;
        for (size_t i = 0; i < n; ++i) px[i * 4 + 3] = 255;
    }
    uint64_t s[3] = {0, 0, 0}, cnt = 0;
    for (size_t i = 0; i < n; ++i)
        if (px[i * 4 + 3] > 0) {
            for (int c = 0; c < 3; ++c) s[c] += px[i * 4 + c];
            ++cnt;
        }
    const uint8_t fallback = track_rules ? 140 : 150;
    for (int c = 0; c < 3; ++c) out.avg[c] = cnt ? uint8_t(s[c] / cnt) : fallback;
    // Runtime identity of indexed textures (replacement-texture binding).
    if ((d.bits_per_pixel == 4 || d.bits_per_pixel == 8) && d.indices.size() == n) {
        uint8_t head[16];
        std::memcpy(head, "EODTEX1", 7);
        head[7] = uint8_t(d.bits_per_pixel);
        std::memcpy(head + 8, &d.width, 4);
        std::memcpy(head + 12, &d.height, 4);
        out.index_key = fnv1a64(d.indices.data(), n, fnv1a64(head, 16));
        uint32_t pal;
        std::memcpy(&pal, raw + 24, 4);
        const uint32_t entries = d.bits_per_pixel == 4 ? 16 : 256;
        uint64_t h = 0xCBF29CE484222325ull;
        for (uint32_t i = 0; i < entries; ++i) h = fnv1a64(raw + pal + i * 4 + 1, 3, h);
        out.palette_key = h;
    }
    build_mips(out, std::move(px));
    return true;
}

// ------------------------------------------------------------ disc sources
struct ArchiveRef {
    const Archive *arc = nullptr;
    const ArchiveEntry *entry = nullptr;
    bool shared = false;
    explicit operator bool() const { return entry != nullptr; }
    const uint8_t *data() const { return arc->member_ptr(*entry); }
    size_t size() const { return entry->size; }
};

struct Disc {
    fs::path root;
    std::vector<std::unique_ptr<Archive>> shared;  // kSharedRes order (missing ones skipped)
    const Archive *race = nullptr, *common = nullptr;
};

std::string fourcc_of(const ArchiveEntry &e) { return trim(e.fourcc); }

const ArchiveEntry *find_entry(const Archive &a, std::string_view name, std::string_view kind = {}) {
    const std::string l = lower(name);
    for (const auto &e : a.entries())
        if (lower(e.name) == l && (kind.empty() || fourcc_of(e) == kind)) return &e;
    return nullptr;
}

// Track archive first, then the shared resource archives.
ArchiveRef find_member(const Disc &disc, const Archive *own, std::string_view name, std::string_view kind = {}) {
    if (own)
        if (auto *e = find_entry(*own, name, kind)) return {own, e, false};
    for (const auto &s : disc.shared)
        if (auto *e = find_entry(*s, name, kind)) return {s.get(), e, true};
    return {};
}

// Texture lookup: per archive, `name` then `<stem>.tm0`.
ArchiveRef find_texture(const Disc &disc, const Archive *own, const std::string &name) {
    const std::string l = lower(name);
    if (l.empty() || l == "-" || l == ".tex") return {};
    auto in = [&](const Archive &a, bool shared) -> ArchiveRef {
        if (auto *e = find_entry(a, name)) return {&a, e, shared};
        if (auto *e = find_entry(a, stem_of(name) + ".tm0")) return {&a, e, shared};
        return {};
    };
    if (own)
        if (auto r = in(*own, false)) return r;
    for (const auto &s : disc.shared)
        if (auto r = in(*s, true)) return r;
    return {};
}

std::vector<KeyValueSection> read_table(const ArchiveRef &r) {
    std::vector<KeyValueSection> secs;
    std::string err;
    if (r) parse_key_value_table(r.data(), r.size(), secs, err);
    return secs;
}
// dict(pairs) semantics: the last occurrence of a key wins.
const std::string *get(const KeyValueSection &s, std::string_view key) {
    for (auto it = s.pairs.rbegin(); it != s.pairs.rend(); ++it)
        if (it->first == key) return &it->second;
    return nullptr;
}

// --------------------------------------------------------- mesh packing
struct PendingPart {
    std::string texture;
    std::vector<A::Vertex> verts;
    std::vector<uint32_t> idx;
};
struct PendingModel {
    std::string key, name, category, subtype;
    uint32_t source_offset = 0;
    std::vector<PendingPart> parts;
    std::vector<std::string> textures;  // sorted unique
    uint32_t tris = 0;
    float lo[3], hi[3], pivot[3] = {0, 0, 0};
    uint64_t hash = 0;
};

// Smooth normals: area-weighted face normals (flipped to +Y when facing down; retail strips mix
// winding), accumulated on shared indices; degenerate -> +Y.
void smooth_normals(const std::vector<std::array<float, 3>> &p, const std::vector<uint32_t> &idx,
                    std::vector<std::array<float, 3>> &n) {
    n.assign(p.size(), {0, 0, 0});
    for (size_t t = 0; t + 2 < idx.size(); t += 3) {
        const auto &a = p[idx[t]], &b = p[idx[t + 1]], &c = p[idx[t + 2]];
        const float e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
        float f[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]};
        if (f[1] < -1e-4f)
            for (float &v : f) v = -v;
        for (int k = 0; k < 3; ++k)
            for (int j = 0; j < 3; ++j) n[idx[t + k]][j] += f[j];
    }
    for (auto &v : n) {
        const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (!std::isfinite(l) || l < 1e-6f) v = {0, 1, 0};
        else for (float &c : v) c /= l;
    }
}

// Pack decoded parts (vertices minus `pivot`); false when the model has no triangles.
bool pack_model(const DecodedModel &dm, const float pivot[3], PendingModel &out, bool prelit = false) {
    std::set<std::string> texs;
    for (int k = 0; k < 3; ++k) { out.lo[k] = INFINITY; out.hi[k] = -INFINITY; }
    out.hash = 0xCBF29CE484222325ull;
    for (const auto &part : dm.parts) {
        if (part.vertices.empty() || part.indices.size() < 3) continue;
        PendingPart pp;
        pp.texture = part.texture;
        std::vector<std::array<float, 3>> pos(part.vertices.size()), nrm;
        for (size_t i = 0; i < pos.size(); ++i)
            for (int k = 0; k < 3; ++k) pos[i][k] = part.vertices[i].pos[k] - pivot[k];
        pp.idx.assign(part.indices.begin(), part.indices.end() - part.indices.size() % 3);
        smooth_normals(pos, pp.idx, nrm);
        pp.verts.resize(pos.size());
        for (size_t i = 0; i < pos.size(); ++i) {
            A::Vertex &v = pp.verts[i];
            for (int k = 0; k < 3; ++k) {
                v.p[k] = pos[i][k];
                v.n[k] = int8_t(std::lround(std::clamp(nrm[i][k], -1.0f, 1.0f) * 127.0f));
                out.lo[k] = std::min(out.lo[k], pos[i][k]);
                out.hi[k] = std::max(out.hi[k], pos[i][k]);
            }
            const bool use_color = prelit && part.vertices[i].has_color;
            v.n[3] = use_color ? 0 : 1;
            v.uv[0] = part.vertices[i].uv[0];
            v.uv[1] = part.vertices[i].uv[1];
            if (use_color) {
                v.c[0] = part.vertices[i].color[0];
                v.c[1] = part.vertices[i].color[1];
                v.c[2] = part.vertices[i].color[2];
                v.c[3] = part.vertices[i].color[3];
            } else {
                v.c[0] = v.c[1] = v.c[2] = v.c[3] = 0x80;
            }
        }
        out.tris += uint32_t(pp.idx.size() / 3);
        out.hash = fnv1a64(&part.geometry_hash, 8, out.hash);
        if (!part.texture.empty()) texs.insert(part.texture);
        out.parts.push_back(std::move(pp));
    }
    if (!out.tris) {
        for (int k = 0; k < 3; ++k) { out.lo[k] = -0.5f; out.hi[k] = 0.5f; }
        return false;
    }
    out.textures.assign(texs.begin(), texs.end());
    for (int k = 0; k < 3; ++k) out.pivot[k] = pivot[k];
    return true;
}

// Camera-facing sprites store each quad corner pair at one point; spread them along the
// widest horizontal header-bbox axis by U (and vertically by V when fully collapsed), then
// re-triangulate the strips keeping non-degenerate triangles.
void rebuild_facing_sprite(DecodedModel &m) {
    const auto &bmin = m.header_bbox_min, &bmax = m.header_bbox_max;
    const float wx = bmax[0] - bmin[0], wz = bmax[2] - bmin[2];
    const int axis = wx >= wz ? 0 : 2;
    const float width = wx >= wz ? wx : wz;
    for (auto &part : m.parts) {
        auto &vs = part.vertices;
        std::vector<uint32_t> starts = part.batch_starts;
        starts.push_back(uint32_t(vs.size()));
        for (size_t b = 0; b + 1 < starts.size(); ++b) {
            float ylo = INFINITY, yhi = -INFINITY;
            for (uint32_t i = starts[b]; i < starts[b + 1]; ++i) {
                ylo = std::min(ylo, vs[i].pos[1]);
                yhi = std::max(yhi, vs[i].pos[1]);
            }
            const bool flat_y = starts[b + 1] > starts[b] && yhi - ylo < 1e-4f;
            for (uint32_t i = starts[b]; i < starts[b + 1]; ++i) {
                vs[i].pos[axis] = (bmin[axis] + bmax[axis]) / 2 + (vs[i].uv[0] - 0.5f) * width;
                if (flat_y) vs[i].pos[1] = (bmin[1] + bmax[1]) / 2 + (0.5f - vs[i].uv[1]) * (bmax[1] - bmin[1]);
            }
        }
        part.indices.clear();
        auto same = [&](uint32_t a, uint32_t b) {
            return vs[a].pos[0] == vs[b].pos[0] && vs[a].pos[1] == vs[b].pos[1] && vs[a].pos[2] == vs[b].pos[2];
        };
        for (size_t t = 0; t + 2 < part.strip_indices.size(); t += 3) {
            const uint32_t a = part.strip_indices[t], b = part.strip_indices[t + 1], c = part.strip_indices[t + 2];
            if (same(a, b) || same(b, c) || same(a, c)) continue;
            part.indices.insert(part.indices.end(), {a, b, c});
        }
    }
}

// ------------------------------------------------------------ cooked scene
struct SceneObject {
    uint32_t model;
    std::string name, obj_id, section, event_member, event_section, category;
    float pos[3], hpr[3], scl[3];
    uint32_t record_offset = 0, model_offset = 0, flags = 0;
    int32_t lod = -1, opt_mode = -1;
    float lo[3], hi[3];  // world AABB
};

struct SceneMarker {
    A::MarkerKind kind;
    std::string name, event_member;
    uint32_t index;
    float pos[3], hpr[3];
};

struct Template {
    std::string name, contest_key, va0, ild;
    std::vector<int> modes;
};

// Shared texture/material/model emitter for track and car files.
struct Emitter {
    StringTable strings;
    std::vector<A::Vertex> verts;
    std::vector<uint32_t> idx;
    std::vector<A::MeshPart> parts;
    std::vector<A::Model> models;
    std::vector<A::Material> materials;
    std::vector<A::TextureDesc> textures;
    std::vector<uint8_t> texels;
    std::unordered_map<std::string, uint32_t> tex_by_name, mat_by_name;
    std::vector<CookedTexture> shared_out;  // textures that came from shared resource archives

    uint32_t texture(const Disc &disc, const Archive *own, const std::string &name, bool track_rules,
                     const std::string &alias = {}) {
        const std::string key = alias.empty() ? name : alias;
        if (auto it = tex_by_name.find(key); it != tex_by_name.end()) return it->second;
        uint32_t id = A::kInvalid;
        if (auto ref = find_texture(disc, own, name)) {
            CookedTexture t;
            if (cook_texture(key, ref.data(), ref.size(), track_rules, t)) {
                id = uint32_t(textures.size());
                A::TextureDesc d{};
                d.name = strings.add(key);
                d.width = t.width;
                d.height = t.height;
                d.mip_levels = t.levels;
                d.format = A::TexFormat::RGBA8;
                d.alpha = t.alpha;
                std::memcpy(d.average_rgb, t.avg, 3);
                d.texel_offset = texels.size();
                d.texel_bytes = t.texels.size();
                d.index_key = t.index_key;
                d.palette_key = t.palette_key;
                texels.insert(texels.end(), t.texels.begin(), t.texels.end());
                textures.push_back(d);
                tex_flags.push_back(t.flags);
                if (ref.shared) {
                    t.from_shared = true;
                    t.name = name;
                    shared_out.push_back(std::move(t));
                }
            }
        }
        tex_by_name[key] = id;
        return id;
    }
    std::vector<uint32_t> tex_flags;

    uint32_t material(const Disc &disc, const Archive *own, const std::string &tex, bool track_rules,
                      const std::string &alias = {}) {
        const std::string key = alias.empty() ? tex : alias;
        if (auto it = mat_by_name.find(key); it != mat_by_name.end()) return it->second;
        A::Material m{};
        m.texture = tex.empty() ? A::kInvalid : texture(disc, own, tex, track_rules, alias);
        m.alpha = m.texture == A::kInvalid ? A::AlphaKind::Opaque : textures[m.texture].alpha;
        m.flags = m.texture == A::kInvalid ? 0 : tex_flags[m.texture];
        m.name = strings.add(key);
        const uint32_t id = uint32_t(materials.size());
        materials.push_back(m);
        mat_by_name[key] = id;
        return id;
    }

    // Emits the model; parts with blend materials go last.
    uint32_t model(const Disc &disc, const Archive *own, const PendingModel &pm, bool track_rules,
                   const std::string &tex_prefix = {}) {
        A::Model m{};
        m.name = strings.add(pm.name);
        m.category = strings.add(pm.category);
        m.first_part = uint32_t(parts.size());
        m.subtype = 0;
        m.source_offset = pm.source_offset;
        std::vector<std::pair<uint32_t, const PendingPart *>> order;
        for (const auto &p : pm.parts)
            order.emplace_back(material(disc, own, p.texture, track_rules, p.texture.empty() ? "" : tex_prefix + p.texture), &p);
        std::stable_sort(order.begin(), order.end(), [&](const auto &a, const auto &b) {
            return (materials[a.first].alpha == A::AlphaKind::Blend) < (materials[b.first].alpha == A::AlphaKind::Blend);
        });
        m.first_blend_part = m.first_part + uint32_t(order.size());
        for (size_t i = 0; i < order.size(); ++i) {
            const PendingPart &p = *order[i].second;
            if (materials[order[i].first].alpha == A::AlphaKind::Blend && m.first_blend_part == m.first_part + order.size())
                m.first_blend_part = m.first_part + uint32_t(i);
            A::MeshPart mp{};
            mp.first_index = uint32_t(idx.size());
            mp.index_count = uint32_t(p.idx.size());
            mp.base_vertex = uint32_t(verts.size());
            mp.vertex_count = uint32_t(p.verts.size());
            mp.material = order[i].first;
            verts.insert(verts.end(), p.verts.begin(), p.verts.end());
            idx.insert(idx.end(), p.idx.begin(), p.idx.end());
            parts.push_back(mp);
        }
        m.part_count = uint32_t(order.size());
        m.tri_count = pm.tris;
        for (int k = 0; k < 3; ++k) {
            m.local_bounds.min[k] = pm.lo[k];
            m.local_bounds.max[k] = pm.hi[k];
            m.pivot[k] = pm.pivot[k];
        }
        float r2 = 0;
        for (const auto &p : pm.parts)
            for (const auto &v : p.verts) {
                float d = 0;
                for (int k = 0; k < 3; ++k) {
                    const float c = v.p[k] - 0.5f * (pm.lo[k] + pm.hi[k]);
                    d += c * c;
                }
                r2 = std::max(r2, d);
            }
        m.radius = std::sqrt(r2);
        m.geometry_hash = pm.hash;
        models.push_back(m);
        return uint32_t(models.size() - 1);
    }

    void add_to(FileBuilder &fb) {
        fb.add(A::Section::Vertices, verts);
        fb.add(A::Section::Indices, idx);
        fb.add(A::Section::MeshParts, parts);
        fb.add(A::Section::Models, models);
        fb.add(A::Section::Materials, materials);
        fb.add(A::Section::Textures, textures);
        fb.add(A::Section::TexelData, texels);
    }
};

// ------------------------------------------------------------ spatial
struct GridBuild {
    A::GridHeader header{};
    std::vector<uint32_t> cell_start;
    std::vector<A::GridItem> items;
};

GridBuild build_grid(const std::vector<std::pair<A::GridItem, std::array<float, 4>>> &boxes) {  // xmin,zmin,xmax,zmax
    GridBuild g;
    if (boxes.empty()) {
        g.header.cell_size = 32.0f;
        g.cell_start = {0};
        return g;
    }
    float x0 = INFINITY, z0 = INFINITY, x1 = -INFINITY, z1 = -INFINITY;
    for (const auto &[it, b] : boxes) {
        x0 = std::min(x0, b[0]); z0 = std::min(z0, b[1]);
        x1 = std::max(x1, b[2]); z1 = std::max(z1, b[3]);
    }
    float cell = 32.0f;
    while ((x1 - x0) / cell > 512.0f || (z1 - z0) / cell > 512.0f) cell *= 2.0f;
    const uint32_t nx = uint32_t(std::floor((x1 - x0) / cell)) + 1, nz = uint32_t(std::floor((z1 - z0) / cell)) + 1;
    g.header = {x0, z0, cell, nx, nz, {0, 0, 0}};
    auto range = [&](const std::array<float, 4> &b, auto &&fn) {
        const uint32_t ax = std::min(nx - 1, uint32_t(std::max(0.0f, (b[0] - x0) / cell)));
        const uint32_t bx = std::min(nx - 1, uint32_t(std::max(0.0f, (b[2] - x0) / cell)));
        const uint32_t az = std::min(nz - 1, uint32_t(std::max(0.0f, (b[1] - z0) / cell)));
        const uint32_t bz = std::min(nz - 1, uint32_t(std::max(0.0f, (b[3] - z0) / cell)));
        for (uint32_t z = az; z <= bz; ++z)
            for (uint32_t x = ax; x <= bx; ++x) fn(size_t(z) * nx + x);
    };
    std::vector<uint32_t> counts(size_t(nx) * nz + 1, 0);
    for (const auto &[it, b] : boxes) range(b, [&](size_t c) { ++counts[c]; });
    g.cell_start.assign(counts.size(), 0);
    for (size_t c = 1; c < counts.size(); ++c) g.cell_start[c] = g.cell_start[c - 1] + counts[c - 1];
    g.items.resize(g.cell_start.back());
    std::vector<uint32_t> fill(g.cell_start.begin(), g.cell_start.end() - 1);
    for (const auto &[it, b] : boxes) range(b, [&](size_t c) { g.items[fill[c]++] = it; });
    return g;
}

// Median-split BVH, leaves <= 4 tris, siblings adjacent (right = left + 1).
void build_bvh(const std::vector<A::CollisionTri> &tris, std::vector<A::BvhNode> &nodes, std::vector<uint32_t> &order) {
    nodes.clear();
    order.resize(tris.size());
    if (tris.empty()) return;
    std::vector<std::array<float, 3>> cen(tris.size());
    for (size_t i = 0; i < tris.size(); ++i) {
        order[i] = uint32_t(i);
        for (int k = 0; k < 3; ++k) cen[i][k] = (tris[i].v[0][k] + tris[i].v[1][k] + tris[i].v[2][k]) / 3.0f;
    }
    struct Job { uint32_t node, first, count; };
    nodes.push_back({});
    std::vector<Job> stack{{0, 0, uint32_t(tris.size())}};
    while (!stack.empty()) {
        const Job j = stack.back();
        stack.pop_back();
        A::Aabb b{{INFINITY, INFINITY, INFINITY}, {-INFINITY, -INFINITY, -INFINITY}};
        float cmin[3] = {INFINITY, INFINITY, INFINITY}, cmax[3] = {-INFINITY, -INFINITY, -INFINITY};
        for (uint32_t i = j.first; i < j.first + j.count; ++i) {
            const auto &t = tris[order[i]];
            for (int k = 0; k < 3; ++k) {
                for (int v = 0; v < 3; ++v) {
                    b.min[k] = std::min(b.min[k], t.v[v][k]);
                    b.max[k] = std::max(b.max[k], t.v[v][k]);
                }
                cmin[k] = std::min(cmin[k], cen[order[i]][k]);
                cmax[k] = std::max(cmax[k], cen[order[i]][k]);
            }
        }
        nodes[j.node].bounds = b;
        if (j.count <= 4) {
            nodes[j.node].left_or_first = j.first;
            nodes[j.node].count = j.count;
            continue;
        }
        int axis = 0;
        for (int k = 1; k < 3; ++k)
            if (cmax[k] - cmin[k] > cmax[axis] - cmin[axis]) axis = k;
        const uint32_t mid = j.count / 2;
        std::nth_element(order.begin() + j.first, order.begin() + j.first + mid, order.begin() + j.first + j.count,
                         [&](uint32_t a, uint32_t c) { return cen[a][axis] < cen[c][axis]; });
        const uint32_t left = uint32_t(nodes.size());
        nodes.push_back({});
        nodes.push_back({});
        nodes[j.node].left_or_first = left;
        nodes[j.node].count = 0;
        stack.push_back({left + 1, j.first + mid, j.count - mid});
        stack.push_back({left, j.first, mid});
    }
}

// ------------------------------------------------------- event templates
const std::map<std::string, std::string> &event_display_names() {
    static const std::map<std::string, std::string> m = {
        {"battle", "Battle (Free Roam)"}, {"c_battle", "Battle (Free Roam)"},
        {"normal", "No-Rules Race"}, {"normal_race", "No-Rules Race"}, {"c_normal_race", "No-Rules Race"},
        {"fig8jump", "Figure-8 Jump Race"}, {"figure8_jump_race", "Figure-8 Jump Race"}, {"c_figure8_jump_race", "Figure-8 Jump Race"},
        {"fig8", "Figure-8"}, {"figure8_race", "Figure-8"}, {"c_figure8_race", "Figure-8"},
        {"road_race", "Jump Race"}, {"jump_race", "Jump Race"}, {"c_road_race", "Jump Race"}, {"c_jump_race", "Jump Race"},
        {"demo_derby_contest", "Demolition Derby"}, {"kill_derby", "Demolition Derby"}, {"c_kill_derby", "Demolition Derby"},
        {"knockout_contest", "Knockout"}, {"kill_knock", "Knockout"}, {"c_kill_knock", "Knockout"},
        {"pushoff_contest", "Push-Off"}, {"kill_push", "Push-Off"}, {"c_pushoff", "Push-Off"},
        {"save_ring", "Suicide Race"}, {"c_save_ring", "Suicide Race"}, {"suicide", "Suicide Race"},
        {"suicide_race", "Suicide Race"}, {"c_suicide_race", "Suicide Race"},
        {"stop_and_go", "Stop-and-Go"}, {"stop_and_go_race", "Stop-and-Go"}, {"c_stop_and_go_race", "Stop-and-Go"},
        {"shortcut", "Shortcut Race"}, {"shortcut_race", "Shortcut Race"}, {"c_shortcut_race", "Shortcut Race"},
        {"flag_pole", "Flagpole Race"}, {"flagpole_race", "Flagpole Race"}, {"c_flagpole_race", "Flagpole Race"},
        {"whip", "Whip-Around"}, {"whip_around_race", "Whip-Around"}, {"c_whip_around_race", "Whip-Around"},
        {"chain_race", "Chain Race"}, {"fwd_bwd_race", "Forward-Backward"}, {"c_fwd_bwd_race", "Forward-Backward"},
        {"last_man_race", "Last Man"}, {"c_last_man_race", "Last Man"},
        {"school_bus", "School Bus"}, {"c_school_bus", "School Bus"},
        {"trailer_race", "Trailer Race"}, {"c_trailer_race", "Trailer Race"},
        {"pointtopoint", "Point-to-Point"}, {"c_pointtopoint", "Point-to-Point"},
        {"detention", "Detention"}, {"c_detention", "Detention"},
        {"gauntlet", "Gauntlet"}, {"c_gauntlet", "Gauntlet"},
        {"red_rover", "Red Rover"}, {"c_red_rover", "Red Rover"},
        {"wrangle", "Wrangler"}, {"c_wrangle", "Wrangler"},
        {"capture", "Downtown"}, {"c_capture", "Downtown"},
        {"stuntman", "Daredevil"}, {"c_stuntman", "Daredevil"},
    };
    return m;
}

std::string track_display_name(const std::string &stem_upper) {
    static const char *names[] = {"Afton", "Anoka", "Baxter", "Bemidji", "Dennison", "Dundas", "Eagan", "Gilroy",
                                  "Hastings", "HomeBase", "Kenyon", "Mankato", "Springfield", "Welch", "EmptyTrack"};
    for (const char *n : names) {
        const std::string s = n;
        const std::string disc = s.size() <= 8 ? upper(s) : upper(s.substr(0, 6)) + "_1";
        if (disc == stem_upper) return s;
    }
    return stem_upper;
}

std::string pick_route_for_event(const std::string &event_type, const std::string &line_base,
                                 const std::vector<std::string> &ilds) {
    if (ilds.empty()) return {};
    const std::string et = lower(event_type), lb = lower(line_base);
    std::vector<std::string> cands;
    if (!lb.empty())
        for (const char *s : {"oval.ild", "track.ild", "fig8.ild", ".ild"}) cands.push_back(lb + s);
    if (has(et, "fig8") || has(et, "figure8")) cands.insert(cands.end(), {"fig8.ild", "bw_fig8.ild"});
    else if (has(et, "oval") || has(et, "suicide") || has(et, "whip")) cands.insert(cands.end(), {"oval.ild", "track.ild"});
    cands.insert(cands.end(), {"track.ild", "oval.ild", "fig8.ild"});
    for (const auto &c : cands)
        for (const auto &n : ilds)
            if (lower(n) == c) return n;
    return ilds[0];
}

std::vector<Template> discover_templates(const Disc &disc, const std::string &display, const Archive &trk) {
    std::map<std::string, std::string> va0_by_l;  // sorted like Python sorted(dict.items())
    std::vector<std::string> ilds;
    for (const auto &e : trk.entries()) {
        const std::string nl = lower(e.name);
        if (fourcc_of(e) == "VALT" && starts(nl, "c_") && ends(nl, ".va0")) va0_by_l[nl] = e.name;
        else if (fourcc_of(e) == "ILIN" && ends(nl, ".ild") && e.size >= 48) ilds.push_back(e.name);
    }
    std::vector<Template> out;
    auto find_t = [&](const std::string &n) {
        for (auto &t : out)
            if (t.name == n) return &t;
        return static_cast<Template *>(nullptr);
    };
    {
        Template b{"Battle (Free Roam)", "battle", {}, pick_route_for_event("battle", "", ilds), {}};
        if (auto it = va0_by_l.find("c_battle.va0"); it != va0_by_l.end()) b.va0 = it->second;
        out.push_back(b);
    }
    std::set<int> default_modes;
    const auto &names = event_display_names();
    if (disc.common) {
        if (auto *e = find_entry(*disc.common, lower(display) + "_eves.val")) {
            const auto secs = read_table({disc.common, e, true});
            for (const auto &s : secs)
                if (auto *tm = get(s, "terrain_mask"); tm && !tm->empty())
                    if (auto v = parse_int(*tm))
                        for (int bit = 0; bit < 16; ++bit)
                            if (*v & (1L << bit)) default_modes.insert(bit + 1);
            if (!default_modes.empty()) out[0].modes.assign(default_modes.begin(), default_modes.end());
            for (const auto &s : secs) {
                if (s.name.empty() || s.name[0] == '$') continue;
                const std::string sl = lower(s.name);
                if (sl == "contest_defaults" || sl == "eve" || sl == "header" || ends(sl, "_eve_defaults")) continue;
                const std::string et = get(s, "event_type") ? trim(*get(s, "event_type")) : std::string();
                if (et.empty() && !names.count(sl)) continue;
                std::string canon;
                if (auto it = names.find(sl); it != names.end()) canon = it->second;
                else if (auto it2 = names.find(lower(et)); it2 != names.end()) canon = it2->second;
                else if (auto *dn = get(s, "display_name"); dn && !dn->empty()) canon = *dn;
                else if (auto *nm = get(s, "name"); nm && !nm->empty()) canon = *nm;
                else canon = s.name;
                const std::string ext = get(s, "external_table") ? lower(trim(*get(s, "external_table"))) : std::string();
                std::string va0;
                for (const std::string &cand : {ext.empty() ? std::string() : ext + ".va0",
                                                et.empty() ? std::string() : "c_" + lower(et) + ".va0", "c_" + sl + ".va0"})
                    if (!cand.empty())
                        if (auto it = va0_by_l.find(cand); it != va0_by_l.end()) { va0 = it->second; break; }
                std::set<int> modes = default_modes;
                if (auto *ot = get(s, "opt_terrain"); ot && !ot->empty()) {
                    std::string t = *ot;
                    std::replace(t.begin(), t.end(), ',', ' ');
                    size_t p = 0;
                    while (p < t.size()) {
                        while (p < t.size() && t[p] == ' ') ++p;
                        size_t q = p;
                        while (q < t.size() && t[q] != ' ') ++q;
                        if (q > p)
                            if (auto v = parse_int(t.substr(p, q - p)); v && *v >= 1 && *v <= 16) modes.insert(int(*v));
                        p = q;
                    }
                }
                const std::string lb = get(s, "line_basename") ? *get(s, "line_basename") : std::string();
                if (!find_t(canon))
                    out.push_back({canon, s.name, va0, pick_route_for_event(et.empty() ? sl : et, lb, ilds),
                                   std::vector<int>(modes.begin(), modes.end())});
            }
        }
    }
    for (const auto &[vl, vname] : va0_by_l) {
        const std::string stem = vl.substr(0, vl.size() - 4);
        if (auto it = names.find(stem); it != names.end() && !find_t(it->second))
            out.push_back({it->second, stem, vname, pick_route_for_event(stem, "", ilds),
                           std::vector<int>(default_modes.begin(), default_modes.end())});
    }
    if (out.size() > 32) out.resize(32);  // one visibility bit each
    return out;
}

// ------------------------------------------------------- obstacle table
// The game rests an obstacle one inch clear of the ground unless its table says otherwise.
constexpr float kRestGap = 0.0254f;
void raise(M4 &m, float height) {
    for (int r = 0; r < 3; ++r) m.m[r * 4 + 3] += m.m[r * 4 + 1] * height;
}

struct Obstacle {
    std::string model, type;
    std::optional<std::array<float, 12>> local_frame;
    std::optional<float> drop;     // how far above its marker the object rests; none: on its lowest point
    struct Part { std::string model, type; std::array<float, 12> frame; };
    std::vector<Part> parts;       // a group (tyre stack, bale wall) is made of other obstacles
};

std::optional<std::array<float, 12>> local_frame(const std::map<std::string, const KeyValueSection *> &by_name,
                                                 const std::string *ref) {
    if (!ref) return std::nullopt;
    auto it = by_name.find(*ref);
    if (it == by_name.end()) return std::nullopt;
    const KeyValueSection &s = *it->second;
    std::array<float, 12> f{};
    if (auto *f64 = get(s, "frame64")) {
        if (decode_frame64(*f64, f)) return f;
        return std::nullopt;
    }
    size_t k = 0;
    for (const char *key : {"basis_x", "basis_y", "basis_z"}) {
        auto *v = get(s, key);
        if (!v) return std::nullopt;
        const auto fl = parse_floats(*v);
        if (fl.empty()) return std::nullopt;
        for (float x : fl) if (k < 12) f[k++] = x;
    }
    auto *o = get(s, "origin");
    const auto ol = parse_floats(o ? *o : std::string("0,0,0"));
    for (float x : ol) if (k < 12) f[k++] = x;
    if (k != 12) return std::nullopt;
    return f;
}

// A value of the section or of what it is derived from. The tables are loose about capitals.
std::string inherited(const std::map<std::string, const KeyValueSection *> &by_name, const KeyValueSection &from, const char *key) {
    const KeyValueSection *s = &from;
    for (int depth = 0; s && depth < 8; ++depth) {
        if (auto *v = get(*s, key)) return *v;
        const std::string parent = lower(s->parent);
        s = nullptr;
        if (parent.empty()) break;
        for (const auto &[name, section] : by_name) if (lower(name) == parent) s = section;
    }
    return {};
}

std::unordered_map<std::string, Obstacle> obstacle_table(const Disc &disc, const Archive &trk) {
    std::unordered_map<std::string, Obstacle> table;
    for (const Archive *src : {disc.race, &trk}) {
        if (!src) continue;
        auto *e = find_entry(*src, "obstacle.val");
        if (!e) continue;
        const auto secs = read_table({src, e, false});
        std::map<std::string, const KeyValueSection *> by_name;
        for (const auto &s : secs) by_name[s.name] = &s;
        const KeyValueSection *prev = nullptr;
        std::string phys_name;
        std::optional<std::array<float, 12>> phys_frame;
        bool have_phys = false;
        for (const auto &s : secs) {
            const bool is_dyno = s.name == "dyno" || starts(s.name, "dyno_");
            if (!is_dyno && !starts(s.name, "$")) {
                have_phys = true;
                phys_name = s.name;
                phys_frame = local_frame(by_name, get(s, "@local_frame"));
            }
            auto *nm = get(s, "name");
            if (is_dyno && nm) {
                Obstacle o;
                if (auto *m = get(s, "model")) o.model = *m;
                if (auto *t = get(s, "type")) o.type = *t;
                if (o.model.empty() && prev && get(*prev, "model")) {
                    o.model = *get(*prev, "model");
                    if (o.type.empty() && get(*prev, "type")) o.type = *get(*prev, "type");
                }
                if (auto own = local_frame(by_name, get(s, "@local_frame"))) o.local_frame = own;
                else if (have_phys && phys_frame && lower(phys_name) == lower(*nm)) o.local_frame = phys_frame;
                else if (have_phys && phys_frame && o.type == "wall" && !get(s, "dx") && starts(phys_name, "conc_wall_phys"))
                    o.local_frame = phys_frame;
                if (auto *d = get(s, "drop_height"))
                    if (const auto f = parse_floats(*d); !f.empty()) o.drop = f[0];
                if (o.type == "composite")
                    for (const auto &[key, ref] : s.pairs) {
                        if (key != "@object") continue;
                        const auto part = by_name.find(ref);
                        if (part == by_name.end()) continue;
                        const auto frame = local_frame(by_name, get(*part->second, "@local_frame"));
                        const std::string model = inherited(by_name, *part->second, "model");
                        if (frame && !model.empty()) o.parts.push_back({model, inherited(by_name, *part->second, "type"), *frame});
                    }
                table[lower(*nm)] = o;
            }
            prev = is_dyno ? nullptr : &s;
        }
    }
    return table;
}

// ------------------------------------------------------------- track job
struct JobResult {
    bool ok = false;
    std::string error;
    std::string rel_path;  // tracks/NAME.eodtrack
    std::vector<uint8_t> bytes;
    std::vector<CookedTexture> shared_textures;
    std::string summary;
    uint32_t textures = 0;
};

void world_aabb(const PendingModel &pm, SceneObject &o) {
    const M4 m = compose(o.pos, o.hpr, o.scl);
    for (int k = 0; k < 3; ++k) { o.lo[k] = INFINITY; o.hi[k] = -INFINITY; }
    for (int c = 0; c < 8; ++c) {
        const float p[3] = {(c & 1) ? pm.hi[0] : pm.lo[0], (c & 2) ? pm.hi[1] : pm.lo[1], (c & 4) ? pm.hi[2] : pm.lo[2]};
        for (int r = 0; r < 3; ++r) {
            const float w = m.m[r * 4] * p[0] + m.m[r * 4 + 1] * p[1] + m.m[r * 4 + 2] * p[2] + m.m[r * 4 + 3];
            o.lo[r] = std::min(o.lo[r], w);
            o.hi[r] = std::max(o.hi[r], w);
        }
    }
}

struct Group {
    A::GroupKind kind;
    std::string label;
    std::vector<uint32_t> members;
};

// Auto compounds: ramp + cap assemblies, fence/LOD twins, building + shadow quad.
std::vector<Group> auto_group(const std::vector<SceneObject> &objs, const std::vector<PendingModel> &models) {
    const float cell = 16.0f;
    std::unordered_map<uint32_t, std::array<float, 6>> boxes;
    std::map<std::pair<int, int>, std::vector<uint32_t>> grid;
    std::vector<uint32_t> ramps, shadows, lods;
    auto cat_in = [](const std::string &c, std::initializer_list<const char *> l) {
        for (const char *x : l) if (c == x) return true;
        return false;
    };
    for (uint32_t i = 0; i < objs.size(); ++i) {
        const auto &o = objs[i];
        if (!cat_in(o.category, {"static", "optional-terrain", "billboard", "dyno", "event-prop"})) continue;
        if (std::max(o.hi[0] - o.lo[0], o.hi[2] - o.lo[2]) > 85.0f) continue;
        boxes[i] = {o.lo[0], o.lo[1], o.lo[2], o.hi[0], o.hi[1], o.hi[2]};
        for (int gx = int(std::floor(o.lo[0] / cell)); gx <= int(std::floor(o.hi[0] / cell)); ++gx)
            for (int gz = int(std::floor(o.lo[2] / cell)); gz <= int(std::floor(o.hi[2] / cell)); ++gz) grid[{gx, gz}].push_back(i);
        const std::string nl = lower(o.name);
        std::string blob;
        bool tex_shad = false;
        for (const auto &t : models[o.model].textures) {
            blob += lower(t) + " ";
            tex_shad |= has(lower(t), "shad");
        }
        if (has(nl, "ramp") || has(nl, "jump") || has(nl, "stunt") || has(blob, "ramp") || has(blob, "jump") ||
            o.category == "optional-terrain")
            ramps.push_back(i);
        if (ends(nl, "-sh") || ends(nl, "_sh") || has(nl, "-sh_") || has(nl, "_sh_") || has(nl, "shadow") || tex_shad)
            shadows.push_back(i);
        if (o.category == "billboard" || starts(nl, "lod-f") || starts(nl, "lod_f") || starts(nl, "lod-")) lods.push_back(i);
    }
    auto neighbors = [&](uint32_t idx, float pad) {
        const auto &b = boxes[idx];
        std::vector<uint32_t> res;
        std::set<uint32_t> seen;
        for (int gx = int(std::floor((b[0] - pad) / cell)); gx <= int(std::floor((b[3] + pad) / cell)); ++gx)
            for (int gz = int(std::floor((b[2] - pad) / cell)); gz <= int(std::floor((b[5] + pad) / cell)); ++gz)
                if (auto it = grid.find({gx, gz}); it != grid.end())
                    for (uint32_t j : it->second)
                        if (j != idx && seen.insert(j).second) res.push_back(j);
        return res;
    };
    auto overlaps = [](const std::array<float, 6> &a, const std::array<float, 6> &b, float pxz, float py) {
        return a[3] + pxz >= b[0] && a[0] - pxz <= b[3] && a[5] + pxz >= b[2] && a[2] - pxz <= b[5] && a[4] + py >= b[1] &&
               a[1] - py <= b[4];
    };
    auto shares_texture = [&](const SceneObject &a, const SceneObject &b) {
        for (const auto &t : models[a.model].textures)
            for (const auto &u : models[b.model].textures)
                if (t == u) return true;
        return false;
    };
    std::set<uint32_t> assigned;
    std::vector<Group> out;
    for (uint32_t seed : ramps) {
        if (assigned.count(seed)) continue;
        const auto &so = objs[seed];
        const auto sb = boxes[seed];
        const float scx = 0.5f * (sb[0] + sb[3]), scz = 0.5f * (sb[2] + sb[5]);
        std::vector<uint32_t> comp{seed}, queue{seed};
        std::set<uint32_t> visited{seed};
        while (!queue.empty() && comp.size() < 8) {
            const uint32_t cur = queue.back();
            queue.pop_back();
            const auto cb = boxes[cur];
            const auto &co = objs[cur];
            for (uint32_t nb : neighbors(cur, 1.5f)) {
                if (visited.count(nb) || assigned.count(nb) || comp.size() >= 8) continue;
                const auto &no = objs[nb];
                if (!cat_in(no.category, {"optional-terrain", "static"})) continue;
                if (co.opt_mode >= 0 && no.opt_mode >= 0 && co.opt_mode != no.opt_mode) continue;
                const auto nbb = boxes[nb];
                if (std::hypot(0.5f * (nbb[0] + nbb[3]) - scx, 0.5f * (nbb[2] + nbb[5]) - scz) > 24.0f) continue;
                const float ns = std::max(nbb[3] - nbb[0], nbb[5] - nbb[2]);
                const float cs = std::max({cb[3] - cb[0], cb[5] - cb[2], 4.0f});
                if (ns <= std::max(cs * 1.85f, 28.0f) && overlaps(sb, nbb, 1.2f, 2.5f)) {
                    const std::string nl = lower(no.name);
                    const bool same_mode = co.opt_mode >= 0 && no.opt_mode == co.opt_mode;
                    bool kw = false;
                    for (const char *k : {"ramp", "jump", "stunt", "top", "cap", "rdwr", "wear"}) kw |= has(nl, k);
                    if (same_mode || kw || (so.opt_mode >= 0 && shares_texture(no, so))) {
                        visited.insert(nb);
                        comp.push_back(nb);
                        queue.push_back(nb);
                    }
                }
            }
        }
        if (comp.size() >= 2) {
            for (uint32_t m : comp) assigned.insert(m);
            out.push_back({A::GroupKind::RampCap, "Ramp Assembly (" + std::to_string(comp.size()) + " parts)", comp});
        }
    }
    for (uint32_t l : lods) {
        if (assigned.count(l)) continue;
        const auto &lo = objs[l];
        const auto lb = boxes[l];
        const float ls = std::max({lb[3] - lb[0], lb[5] - lb[2], 3.0f});
        std::vector<uint32_t> partners{l};
        for (uint32_t nb : neighbors(l, 1.8f)) {
            if (assigned.count(nb)) continue;
            const auto &no = objs[nb];
            if (!cat_in(no.category, {"static", "billboard", "optional-terrain"})) continue;
            const auto nbb = boxes[nb];
            if (std::max(nbb[3] - nbb[0], nbb[5] - nbb[2]) > ls * 2.5f + 4.0f) continue;
            const float d = std::hypot(no.pos[0] - lo.pos[0], no.pos[2] - lo.pos[2]);
            if ((d <= 3.5f || overlaps(lb, nbb, 1.0f, 2.2f)) && std::fabs(no.pos[1] - lo.pos[1]) <= 3.5f) partners.push_back(nb);
        }
        if (partners.size() >= 2) {
            for (uint32_t m : partners) assigned.insert(m);
            out.push_back({A::GroupKind::FenceTwin, "Fence/LOD Assembly (" + std::to_string(partners.size()) + " parts)", partners});
        }
    }
    for (uint32_t s : shadows) {
        if (assigned.count(s)) continue;
        const auto &so = objs[s];
        const auto sb = boxes[s];
        std::string base = lower(so.name);
        for (const char *cut : {"-sh", "_sh"})
            for (size_t p; (p = base.find(cut)) != std::string::npos;) base.erase(p, 3);
        base = base.substr(0, base.find('_'));
        int best = -1;
        float best_d = 1e9f;
        for (uint32_t nb : neighbors(s, 2.0f)) {
            if (assigned.count(nb) || nb == s) continue;
            const auto &no = objs[nb];
            if (!cat_in(no.category, {"static", "dyno", "event-prop"})) continue;
            const auto nbb = boxes[nb];
            if (!overlaps(sb, nbb, 1.8f, 3.0f)) continue;
            if (std::max(nbb[3] - nbb[0], nbb[5] - nbb[2]) > 55.0f) continue;
            float d = std::hypot(no.pos[0] - so.pos[0], no.pos[2] - so.pos[2]);
            if (base.size() >= 3 && has(lower(no.name), base)) d *= 0.25f;
            if (d < best_d) { best_d = d; best = int(nb); }
        }
        if (best >= 0) {
            assigned.insert(uint32_t(best));
            assigned.insert(s);
            out.push_back({A::GroupKind::BuildingShadow, "Building + Shadow (2 parts)", {uint32_t(best), s}});
        }
    }
    return out;
}

JobResult cook_track(const Disc &disc, const fs::path &trk_path, const uint8_t sha[32]) {
    JobResult r;
    const std::string stem = upper(trk_path.stem().string());
    r.rel_path = "tracks/" + stem + ".eodtrack";
    Archive trk;
    if (!trk.open(trk_path, r.error)) return r;
    const ArchiveEntry *graf = nullptr;
    for (const auto &e : trk.entries())
        if (fourcc_of(e) == "GRAF") {
            if (graf) { r.error = "more than one scene graph in " + stem; return r; }
            graf = &e;
        }
    if (!graf) { r.error = "no scene graph in " + stem; return r; }
    const uint8_t *gd = trk.member_ptr(*graf);
    DecodedScene scene;
    if (!parse_scene_graph(gd, graf->size, scene, r.error, true)) return r;

    // Collision
    GroundMesh ground;
    std::vector<SolidRecord> solids;
    std::vector<TerrainBspPlane> bsp;
    if (auto *e = find_entry(trk, "track.bsc"); e && fourcc_of(*e) == "SCOL" && e->version == 4) {
        std::string err;
        if (!parse_ground_mesh(trk.member_ptr(*e), e->size, ground, err)) ground = GroundMesh{};
    }
    if (auto *e = find_entry(trk, "track.bpp"); e && fourcc_of(*e) == "BPPT") bsp = parse_terrain_bsp_planes(trk.member_ptr(*e), e->size);
    if (auto *e = find_entry(trk, "track.sol"); e && fourcc_of(*e) == "SOBL" && e->version == 3) {
        std::string err;
        if (!parse_solids(trk.member_ptr(*e), e->size, solids, err)) solids.clear();
    }

    std::vector<PendingModel> models;
    std::unordered_map<std::string, uint32_t> model_by_key;
    std::vector<SceneObject> objects;
    std::vector<SceneMarker> markers;

    // 1. Scene graph leaves (LOD 0, no sky, no never-spawned dynos).
    std::unordered_map<uint32_t, size_t> decoded_by_off;
    for (size_t i = 0; i < scene.unique_models.size(); ++i) decoded_by_off[scene.unique_models[i].model_offset] = i;
    static const std::set<std::string> kFacing = {"Point-Facing", "Axis-Facing", "Multi-Facing"};
    for (size_t li = 0; li < scene.leaves.size(); ++li) {
        const SceneLeaf &leaf = scene.leaves[li];
        if (!leaf.lod_primary || !leaf.model_offset) continue;
        std::string category;
        if (leaf.kind == 0) category = "static";
        else if (leaf.subtype_name == "Sky") continue;
        else if (kFacing.count(leaf.subtype_name)) category = "billboard";
        else if (leaf.subtype_name == "Optional Terrain") category = "optional-terrain";
        else if (leaf.subtype_name == "Dyno") {
            if (leaf.dyno_mode == -1) continue;
            category = "dyno";
        } else category = "display-object";
        auto dit = decoded_by_off.find(leaf.model_offset);
        if (dit == decoded_by_off.end()) continue;
        const DecodedModel &hdr = scene.unique_models[dit->second];
        if (leaf.subtype_name == "NamedPoint")
            markers.push_back({A::MarkerKind::EventStart, "NamedPoint_" + std::to_string(li), {}, uint32_t(li),
                               {hdr.header_center[0], hdr.header_center[1], hdr.header_center[2]}, {0, 0, 0}});
        const bool dyno = category == "dyno";
        const bool facing_test = (leaf.kind == 1u && leaf.subtype == 33u);
        const std::string key = facing_test
            ? ("graf@" + std::to_string(leaf.model_offset) + "@" + std::to_string(leaf.record_offset))
            : ("graf@" + std::to_string(leaf.model_offset));
        auto mit = model_by_key.find(key);
        if (mit == model_by_key.end()) {
            PendingModel pm;
            const float zero[3] = {0, 0, 0};
            const float *pivot = dyno ? zero : hdr.header_center.data();
            bool ok;
            if (category == "billboard") {
                DecodedModel bb;
                std::string err;
                ok = decode_scene_model(gd, graf->size, leaf.model_offset, leaf.subtype, leaf.subtype_name, bb, err, true);
                if (ok) {
                    rebuild_facing_sprite(bb);
                    ok = pack_model(bb, pivot, pm, true);
                }
            } else {
                ok = pack_model(hdr, pivot, pm, true);
            }
            if (!ok) continue;
            if (facing_test && size_t(leaf.record_offset) + 0x50u <= graf->size) {
                // PS2 Facing Test (f_00223D28): GRAF record +0x20=pos, +0x2C..+0x4F=3x3 basis (row 2 at +0x44 is facing normal).
                for (int k = 0; k < 3; ++k) {
                    uint32_t u = 0;
                    std::memcpy(&u, gd + leaf.record_offset + 0x44u + size_t(k) * 4u, 4);
                    std::memcpy(&pm.pivot[k], &u, 4);
                }
            } else {
                for (int k = 0; k < 3; ++k) pm.pivot[k] = hdr.header_center[k];
            }
            char buf[16];
            std::snprintf(buf, sizeof buf, "_%05x", leaf.model_offset);
            std::string base = pm.textures.empty() ? lower(leaf.subtype_name) : stem_of(pm.textures[0]);
            if (pm.textures.empty()) std::replace(base.begin(), base.end(), ' ', '_');
            pm.name = base + buf;
            pm.key = key;
            pm.category = category;
            pm.subtype = leaf.subtype_name;
            pm.source_offset = leaf.model_offset;
            mit = model_by_key.emplace(key, uint32_t(models.size())).first;
            models.push_back(std::move(pm));
        }
        SceneObject o{};
        o.model = mit->second;
        const PendingModel &pm = models[o.model];
        o.name = pm.name;
        o.category = category;
        char id[16];
        std::snprintf(id, sizeof id, "i%04zu", li);
        o.obj_id = id;
        o.record_offset = leaf.record_offset;
        o.model_offset = leaf.model_offset;
        o.lod = leaf.lod_level;
        if (dyno) {
            decompose(from_rows(leaf.dyno_matrix.data()), o.pos, o.hpr, o.scl);
            o.flags |= A::OBJ_DYNO;
        } else {
            for (int k = 0; k < 3; ++k) { o.pos[k] = hdr.header_center[k]; o.hpr[k] = 0; o.scl[k] = 1; }
        }
        o.section = "mlist_0";
        if (leaf.subtype_name == "Optional Terrain") {
            o.opt_mode = leaf.cond_mode;
            o.section = "opt_terrain (mode " + std::to_string(leaf.cond_mode) + ")";
        } else if (leaf.last_sphere_node) {
            char b[32];
            std::snprintf(b, sizeof b, " / cull_0x%x", leaf.last_sphere_node);
            o.section += b;
        }
        world_aabb(pm, o);
        objects.push_back(std::move(o));
    }

    // 2. Event props from every c_*.va0 table (c_battle.va0 first).
    std::vector<const ArchiveEntry *> va0s;
    for (const auto &e : trk.entries()) {
        const std::string nl = lower(e.name);
        // def_objects.val stands on the track in every event.
        if ((starts(nl, "c_") || nl == "def_objects.val") && fourcc_of(e) == "VALT") va0s.push_back(&e);
    }
    std::sort(va0s.begin(), va0s.end(), [](const ArchiveEntry *a, const ArchiveEntry *b) {
        const std::string la = lower(a->name), lb = lower(b->name);
        return std::make_pair(la != "c_battle.va0", la) < std::make_pair(lb != "c_battle.va0", lb);
    });
    const auto obstacles = va0s.empty() ? std::unordered_map<std::string, Obstacle>{} : obstacle_table(disc, trk);
    uint32_t ev_index = 0;
    std::set<std::tuple<std::string, long, long>> seen_ev;
    for (const ArchiveEntry *ev : va0s) {
        const uint8_t *vd = trk.member_ptr(*ev);
        const std::string_view vs(reinterpret_cast<const char *>(vd), ev->size);
        const auto secs = read_table({&trk, ev, false});
        struct Prop { std::string section, dyno; std::array<float, 12> frame; std::optional<Obstacle> part; };
        std::vector<Prop> props;
        bool bad = false;
        for (const auto &s : secs) {
            auto *f = get(s, "unfloat_frame64");
            auto *d = get(s, "dyno");
            if (!f || !d) continue;
            size_t count = 0;
            for (size_t p = vs.find(*f); p != std::string_view::npos; p = vs.find(*f, p + 1)) ++count;
            Prop pr{s.name, *d, {}, {}};
            if (count != 1 || !decode_frame64(*f, pr.frame)) { bad = true; break; }
            props.push_back(std::move(pr));
        }
        if (bad) continue;  // the table is rejected as a whole
        std::vector<Prop> single;
        for (const auto &pr : props) {
            const auto group = obstacles.find(lower(pr.dyno));
            if (group == obstacles.end() || group->second.parts.empty()) {
                single.push_back(pr);
                continue;
            }
            M4 whole = from_rows(pr.frame.data());
            raise(whole, group->second.drop.value_or(0.f));
            for (const auto &part : group->second.parts) {
                const M4 at = mul(whole, from_rows(part.frame.data()));
                Prop one{pr.section, pr.dyno, {}, Obstacle{part.model, part.type, {}, 0.f, {}}};
                for (int c = 0; c < 4; ++c)
                    for (int r = 0; r < 3; ++r) one.frame[size_t(c * 3 + r)] = at.m[r * 4 + c];
                single.push_back(std::move(one));
            }
        }
        for (const auto &pr : single) {
            auto oit = obstacles.find(lower(pr.dyno));
            const Obstacle *ob = pr.part ? &*pr.part : oit == obstacles.end() ? nullptr : &oit->second;
            M4 m = from_rows(pr.frame.data());
            if (ob && ob->local_frame) m = mul(m, from_rows(ob->local_frame->data()));
            float pos[3], hpr[3], scl[3];
            decompose(m, pos, hpr, scl);
            if (!ob || ob->model.empty()) {
                const auto k = std::make_tuple(lower(pr.dyno), std::lround(pos[0]), std::lround(pos[2]));
                if (lower(ev->name) != "def_objects.val" && seen_ev.insert(k).second)
                    markers.push_back({A::MarkerKind::EventStart, pr.dyno, ev->name, ev_index, {pos[0], pos[1], pos[2]}, {hpr[0], 0, 0}});
                ++ev_index;
                continue;
            }
            const std::string key = "mod:" + lower(ob->model);
            auto mit = model_by_key.find(key);
            if (mit == model_by_key.end()) {
                if (auto ref = find_member(disc, &trk, ob->model, "MODL")) {
                    DecodedModel dm;
                    std::string err;
                    PendingModel pm;
                    const float zero[3] = {0, 0, 0};
                    if (decode_scene_model(ref.data(), ref.size(), 0, 0, "Simple Model", dm, err) && pack_model(dm, zero, pm)) {
                        pm.key = key;
                        pm.name = stem_of(ob->model);
                        pm.category = "event-prop";
                        pm.subtype = ob->type.empty() ? "event-prop" : ob->type;
                        mit = model_by_key.emplace(key, uint32_t(models.size())).first;
                        models.push_back(std::move(pm));
                    }
                }
            }
            if (mit != model_by_key.end()) {
                    const bool standing = ob->type != "wall" && ob->type != "animation" && ob->type != "sound" && ob->type != "gfx";
                    raise(m, ob->drop ? *ob->drop : !standing ? 0.f : kRestGap - models[mit->second].lo[1]);
                    for (int k = 0; k < 3; ++k) pos[k] = m.m[k * 4 + 3];
                SceneObject o{};
                o.model = mit->second;
                o.name = pr.dyno + " (" + models[o.model].name + ")";
                o.category = "event-prop";
                char id[16];
                std::snprintf(id, sizeof id, "e%04u", ev_index);
                o.obj_id = id;
                o.section = ev->name;
                o.event_member = ev->name;
                o.event_section = pr.section;
                o.flags |= A::OBJ_EVENT_MEMBER;
                for (int k = 0; k < 3; ++k) { o.pos[k] = pos[k]; o.hpr[k] = hpr[k]; o.scl[k] = scl[k]; }
                world_aabb(models[o.model], o);
                objects.push_back(std::move(o));
                ++ev_index;
            }
        }
    }

    // 3. Unplaced model members (catalog only).
    for (const auto &e : trk.entries()) {
        if (fourcc_of(e) != "MODL" || !ends(lower(e.name), ".mod")) continue;
        const std::string key = "mod:" + lower(e.name);
        if (model_by_key.count(key)) continue;
        DecodedModel dm;
        std::string err;
        PendingModel pm;
        const float zero[3] = {0, 0, 0};
        if (!decode_scene_model(trk.member_ptr(e), e.size, 0, 0, "Simple Model", dm, err) || !pack_model(dm, zero, pm)) continue;
        pm.key = key;
        pm.name = stem_of(e.name);
        pm.category = "prop-catalog";
        pm.subtype = "Standalone MODL";
        model_by_key.emplace(key, uint32_t(models.size()));
        models.push_back(std::move(pm));
    }

    // 4. Event templates + visibility masks.
    const std::string display = track_display_name(stem);
    const auto templates = discover_templates(disc, display, trk);
    std::vector<uint32_t> masks(objects.size(), 0xFFFFFFFFu);
    for (size_t i = 0; i < objects.size(); ++i) {
        const auto &o = objects[i];
        if ((o.category != "event-prop" && o.category != "optional-terrain") || lower(o.event_member) == "def_objects.val") continue;
        uint32_t m = 0;
        for (size_t t = 0; t < templates.size(); ++t) {
            const auto &tp = templates[t];
            bool vis;
            if (o.category == "event-prop") vis = !tp.va0.empty() && lower(o.event_member) == lower(tp.va0);
            else vis = o.opt_mode < 0 || std::find(tp.modes.begin(), tp.modes.end(), o.opt_mode) != tp.modes.end();
            if (vis) m |= 1u << t;
        }
        masks[i] = m;
    }

    // 5. Route lines.
    std::vector<const ArchiveEntry *> ilds;
    for (const auto &e : trk.entries())
        if (fourcc_of(e) == "ILIN" && ends(lower(e.name), ".ild") && e.size >= 48) ilds.push_back(&e);
    std::sort(ilds.begin(), ilds.end(), [](const ArchiveEntry *a, const ArchiveEntry *b) {
        return std::make_tuple(lower(a->name) != "track.ild", -int64_t(a->size), lower(a->name)) <
               std::make_tuple(lower(b->name) != "track.ild", -int64_t(b->size), lower(b->name));
    });
    Emitter em;
    std::vector<A::RouteLine> lines;
    std::vector<A::RouteNode> rnodes;
    std::vector<uint32_t> links;
    std::vector<std::string> line_names;
    for (const ArchiveEntry *e : ilds) {
        RouteLineRaw rl;
        std::string err;
        if (!parse_route_line(trk.member_ptr(*e), e->size, rl, err)) continue;
        A::RouteLine L{};
        L.name = em.strings.add(e->name);
        L.first_node = uint32_t(rnodes.size());
        L.node_count = uint32_t(rl.nodes.size());
        L.flags = (rl.primary < rl.nodes.size() ? 1u : 0u) | (starts(lower(e->name), "bw_") ? 2u : 0u) | (rl.closed ? 4u : 0u);
        L.lap_length = rl.lap_length;
        std::vector<std::vector<uint32_t>> adj(rl.nodes.size());
        for (size_t k = 0; k + 1 < rl.main_order.size(); ++k) adj[rl.main_order[k]].push_back(rl.main_order[k + 1]);
        if (rl.closed && rl.main_order.size() > 2) adj[rl.main_order.back()].push_back(rl.main_order.front());
        for (size_t i = rl.primary; i < rl.nodes.size(); ++i)
            if (rl.nodes[i].next >= 0) adj[i].push_back(uint32_t(rl.nodes[i].next));
        for (size_t i = 0; i < rl.nodes.size(); ++i) {
            const auto &n = rl.nodes[i];
            const bool side = i >= rl.primary;
            A::RouteNode N{};
            N.pos[0] = n.x;
            N.pos[1] = ground.ground_height(n.x, n.z) + 0.35f;
            N.pos[2] = n.z;
            N.tangent[0] = n.dir_x;
            N.tangent[2] = n.dir_z;
            N.segment_length = n.segment_length;
            N.cumulative_length = n.cumulative;
            N.width = side ? 9.0f : 14.0f;
            N.lanes = side ? 1 : 2;
            N.retail_index = uint32_t(i);
            N.first_link = uint32_t(links.size());
            for (uint32_t t : adj[i]) links.push_back(L.first_node + t);
            N.link_count = uint32_t(adj[i].size());
            rnodes.push_back(N);
        }
        lines.push_back(L);
        line_names.push_back(e->name);
        // Start grid along the primary line's node 0.
        if (lines.size() == 1 && !rl.nodes.empty()) {
            const A::RouteNode &n0 = rnodes[L.first_node];
            float d[3] = {0, 0, 0};
            if (!adj[0].empty()) {
                const auto &nb = rnodes[L.first_node + adj[0][0]];
                for (int k = 0; k < 3; ++k) d[k] += nb.pos[k] - n0.pos[k];
            }
            for (size_t i = 0; i < adj.size(); ++i)
                if (std::find(adj[i].begin(), adj[i].end(), 0u) != adj[i].end()) {
                    const auto &pa = rnodes[L.first_node + i];
                    for (int k = 0; k < 3; ++k) d[k] += n0.pos[k] - pa.pos[k];
                    break;
                }
            const float len = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            if (len < 1e-5f) { d[0] = d[1] = 0; d[2] = 1; }
            else for (float &c : d) c /= len;
            const float hdg = float(std::atan2(d[0], d[2]) * 180.0 / 3.14159265358979323846);
            const float rx = d[2], rz = -d[0];
            for (uint32_t slot = 0; slot < 4; ++slot) {
                const float back = slot * 5.2f, lat = slot % 2 == 0 ? -2.2f : 2.2f;
                const float gx = n0.pos[0] - d[0] * back + rx * lat, gz = n0.pos[2] - d[2] * back + rz * lat;
                markers.push_back({A::MarkerKind::RaceGrid, slot == 0 ? "Start / Finish Grid P1" : "Start Grid P" + std::to_string(slot + 1),
                                   {}, slot, {gx, ground.ground_height(gx, gz) + 0.25f, gz}, {hdg, 0, 0}});
            }
        }
    }

    // 6. Battle respawns.
    if (auto *e = find_entry(trk, "c_battle.va0", "VALT")) {
        const auto secs = read_table({&trk, e, false});
        std::map<std::string, const KeyValueSection *> by_l;
        for (const auto &s : secs) by_l[lower(s.name)] = &s;
        if (auto it = by_l.find("respawn"); it != by_l.end()) {
            uint32_t slot = 0;
            for (const auto &[k, ref] : it->second->pairs) {
                if (!starts(k, "@")) continue;
                auto t = by_l.find(lower(ref));
                if (t == by_l.end()) continue;
                auto *pt = get(*t->second, "pt");
                if (!pt) continue;
                const auto p = parse_floats(*pt);
                if (p.size() < 2) continue;
                float hdg = 0;
                if (auto *dir = get(*t->second, "dir")) {
                    const auto dv = parse_floats(*dir);
                    if (dv.size() >= 2) hdg = float(std::atan2(dv[0], dv[1]) * 180.0 / 3.14159265358979323846);
                }
                markers.push_back({A::MarkerKind::BattleRespawn, "Battle Spawn " + upper(k.substr(1)), e->name, slot++,
                                   {p[0], ground.ground_height(p[0], p[1]) + 0.25f, p[1]}, {hdg, 0, 0}});
            }
        }
    }

    // 7. Compound groups.
    const auto groups = auto_group(objects, models);
    std::vector<uint32_t> group_ids(objects.size(), A::kInvalid);
    for (size_t g = 0; g < groups.size(); ++g)
        for (uint32_t m : groups[g].members) {
            group_ids[m] = uint32_t(g);
            if (groups[g].kind == A::GroupKind::FenceTwin) objects[m].flags |= A::OBJ_LOD_TWIN;
        }

    // ---- emit
    std::vector<uint32_t> model_index(models.size());
    for (size_t i = 0; i < models.size(); ++i) {
        model_index[i] = em.model(disc, &trk, models[i], true);
        em.models.back().subtype = 0;
        for (const auto &leaf : scene.leaves)
            if (leaf.model_offset == models[i].source_offset && models[i].source_offset) { em.models.back().subtype = leaf.subtype; break; }
    }
    const size_t no = objects.size();
    std::vector<std::array<float, 16>> mats(no);
    std::vector<std::array<float, 3>> pos(no), rot(no), scl(no);
    std::vector<A::Aabb> aabbs(no);
    std::vector<uint32_t> mids(no);
    std::vector<A::ObjectCold> cold(no);
    for (size_t i = 0; i < no; ++i) {
        const auto &o = objects[i];
        const M4 m = compose(o.pos, o.hpr, o.scl);
        for (int c = 0; c < 4; ++c)
            for (int rr = 0; rr < 4; ++rr) mats[i][c * 4 + rr] = m.m[rr * 4 + c];  // column-major
        for (int k = 0; k < 3; ++k) {
            pos[i][k] = o.pos[k];
            rot[i][k] = o.hpr[k];
            scl[i][k] = o.scl[k];
            aabbs[i].min[k] = o.lo[k];
            aabbs[i].max[k] = o.hi[k];
        }
        mids[i] = model_index[o.model];
        A::ObjectCold &c = cold[i];
        c.name = em.strings.add(o.name);
        c.obj_id = em.strings.add(o.obj_id);
        c.section_mlist = em.strings.add(o.section);
        c.event_section = em.strings.add(o.event_section);
        c.record_offset = o.record_offset;
        c.model_offset = o.model_offset;
        c.flags = o.flags;
        c.lod_level = o.lod;
        c.cond_mode = o.opt_mode;
        c.physics_mode = 0;
    }
    std::vector<A::CompoundGroup> cgroups;
    std::vector<uint32_t> members;
    for (const auto &g : groups) {
        cgroups.push_back({g.kind, em.strings.add(g.label), uint32_t(members.size()), uint32_t(g.members.size())});
        members.insert(members.end(), g.members.begin(), g.members.end());
    }
    std::vector<A::EventTemplate> etpl;
    for (size_t t = 0; t < templates.size(); ++t) {
        uint32_t line = A::kInvalid;
        for (size_t l = 0; l < line_names.size(); ++l)
            if (line_names[l] == templates[t].ild) line = uint32_t(l);
        etpl.push_back({em.strings.add(templates[t].name), em.strings.add(templates[t].ild), line, uint32_t(t)});
    }
    std::vector<A::CollisionTri> ctris(ground.tris.size());
    for (size_t i = 0; i < ground.tris.size(); ++i) {
        const auto &t = ground.tris[i];
        std::memcpy(ctris[i].v, t.v, sizeof t.v);
        const float l = std::sqrt(t.plane[0] * t.plane[0] + t.plane[1] * t.plane[1] + t.plane[2] * t.plane[2]);
        for (int k = 0; k < 3; ++k) ctris[i].normal[k] = l > 0 ? t.plane[k] / l : (k == 1 ? 1.0f : 0.0f);
        ctris[i].surface = uint32_t(uint16_t(t.surface));
    }
    std::vector<A::Barrier> barriers;
    for (uint32_t i = 0; i < solids.size(); ++i) {
        const auto &s = solids[i];
        A::Barrier b{};
        float axis[3] = {0, 0, 0}, half = 0, centre[3] = {s.centre[0], s.centre[1], s.centre[2]};
        if (s.kind == SolidRecord::Box) {
            // The upright axis is never the wall's length: on banking a tall wall leans, and its height can reach
            // further sideways than a short wall is long.
            int best = 0, up = 0;
            float bl = -1;
            for (int k = 1; k < 3; ++k) if (std::fabs(s.rows[k][1]) > std::fabs(s.rows[up][1])) up = k;
            for (int k = 0; k < 3; ++k) {
                if (k == up) continue;
                const float hl = std::hypot(s.rows[k][0], s.rows[k][2]) * s.half_extents[k];
                if (hl > bl) { bl = hl; best = k; }
            }
            for (int k = 0; k < 3; ++k) axis[k] = s.rows[best][k];
            half = s.half_extents[best];
            // A leaning wall stands where it meets the ground, not under its middle.
            for (int pass = 0; pass < 2 && std::fabs(s.rows[up][1]) > 0.3f && !ground.tris.empty(); ++pass) {
                const float foot = ground.ground_height(centre[0], centre[2], &s.centre[1]);
                const float along = std::clamp((foot + 1.0f - s.centre[1]) / s.rows[up][1], -s.half_extents[up], s.half_extents[up]);
                for (int k = 0; k < 3; k += 2) centre[k] = s.centre[k] + s.rows[up][k] * along;
            }
        } else if (s.kind == SolidRecord::Tube) {
            for (int k = 0; k < 3; ++k) axis[k] = s.rows[2][k];
            half = s.half_length;
        }
        const float cy = s.centre[1];
        const float gy = ground.tris.empty() ? 0.0f : ground.ground_height(centre[0], centre[2], &cy);
        for (int k = 0; k < 3; ++k) {
            b.a[k] = centre[k] - axis[k] * half;
            b.b[k] = centre[k] + axis[k] * half;
        }
        b.a[1] = b.b[1] = gy;
        b.height = s.top_y - gy;
        b.record_index = i;
        barriers.push_back(b);
    }
    std::vector<A::BpptPlane> planes;
    for (const auto &p : bsp) planes.push_back({{p.plane[0], p.plane[1], p.plane[2]}, p.plane[3], p.slot, 0});

    std::vector<std::pair<A::GridItem, std::array<float, 4>>> boxes;
    for (uint32_t i = 0; i < no; ++i) boxes.push_back({{A::GridItemKind::Object, i}, {aabbs[i].min[0], aabbs[i].min[2], aabbs[i].max[0], aabbs[i].max[2]}});
    for (uint32_t i = 0; i < ctris.size(); ++i) {
        const auto &t = ctris[i].v;
        boxes.push_back({{A::GridItemKind::CollisionTri, i},
                         {std::min({t[0][0], t[1][0], t[2][0]}), std::min({t[0][2], t[1][2], t[2][2]}),
                          std::max({t[0][0], t[1][0], t[2][0]}), std::max({t[0][2], t[1][2], t[2][2]})}});
    }
    for (uint32_t i = 0; i < barriers.size(); ++i) {
        const auto &b = barriers[i];
        boxes.push_back({{A::GridItemKind::Barrier, i},
                         {std::min(b.a[0], b.b[0]), std::min(b.a[2], b.b[2]), std::max(b.a[0], b.b[0]), std::max(b.a[2], b.b[2])}});
    }
    const GridBuild grid = build_grid(boxes);
    std::vector<uint8_t> grid_bytes(sizeof(A::GridHeader) + grid.cell_start.size() * 4);
    std::memcpy(grid_bytes.data(), &grid.header, sizeof grid.header);
    std::memcpy(grid_bytes.data() + sizeof grid.header, grid.cell_start.data(), grid.cell_start.size() * 4);
    std::vector<A::BvhNode> bvh;
    std::vector<uint32_t> bvh_tris;
    build_bvh(ctris, bvh, bvh_tris);

    std::vector<A::Marker> mk;
    for (const auto &m : markers) {
        A::Marker M{};
        M.kind = m.kind;
        M.name = em.strings.add(m.name);
        M.event_template = A::kInvalid;
        if (!m.event_member.empty())
            for (size_t t = 0; t < templates.size(); ++t)
                if (lower(templates[t].va0) == lower(m.event_member)) { M.event_template = uint32_t(t); break; }
        M.index = m.index;
        std::memcpy(M.pos, m.pos, 12);
        std::memcpy(M.rot_hpr, m.hpr, 12);
        mk.push_back(M);
    }

    assign_layers({em.verts, em.idx, em.parts, em.models, em.materials, em.textures,
                   {reinterpret_cast<const float *>(mats.data()), mats.size() * sizeof(mats[0]) / sizeof(float)}, mids, masks, em.strings.bytes},
                  em.parts);
    FileBuilder fb;
    em.add_to(fb);
    fb.add(A::Section::ObjWorldMatrices, mats);
    fb.add(A::Section::ObjPositions, pos);
    fb.add(A::Section::ObjRotHpr, rot);
    fb.add(A::Section::ObjScales, scl);
    fb.add(A::Section::ObjWorldAabbs, aabbs);
    fb.add(A::Section::ObjModelIds, mids);
    fb.add(A::Section::ObjVisibilityMasks, masks);
    fb.add(A::Section::ObjGroupIds, group_ids);
    fb.add(A::Section::ObjCold, cold);
    fb.add(A::Section::CompoundGroups, cgroups);
    fb.add(A::Section::GroupMembers, members);
    fb.add(A::Section::EventTemplates, etpl);
    fb.add(A::Section::CollisionTris, ctris);
    fb.add(A::Section::Barriers, barriers);
    fb.add(A::Section::BpptPlanes, planes);
    fb.add_raw(A::Section::SpatialGrid, 1, grid_bytes.data(), grid_bytes.size());
    fb.add(A::Section::GridItems, grid.items);
    fb.add(A::Section::BvhNodes, bvh);
    fb.add(A::Section::BvhTriIndices, bvh_tris);
    fb.add(A::Section::RouteLines, lines);
    fb.add(A::Section::RouteNodes, rnodes);
    fb.add(A::Section::RouteLinks, links);
    fb.add(A::Section::Markers, mk);
    fb.add(A::Section::Strings, em.strings.bytes);  // last: every string has been interned
    r.bytes = fb.build(A::FileKind::Track, stem, sha);
    r.shared_textures = std::move(em.shared_out);
    r.textures = uint32_t(em.textures.size());

    uint64_t tris = 0;
    for (const auto &m : em.models) tris += m.tri_count;
    char sum[512];
    std::snprintf(sum, sizeof sum,
                  "%-9s objects=%zu models=%zu tris=%llu textures=%zu materials=%zu ground_tris=%zu barriers=%zu "
                  "bsp_planes=%zu routes=%zu route_nodes=%zu markers=%zu groups=%zu templates=%zu",
                  stem.c_str(), no, em.models.size(), (unsigned long long)tris, em.textures.size(), em.materials.size(),
                  ctris.size(), barriers.size(), planes.size(), lines.size(), rnodes.size(), mk.size(), cgroups.size(),
                  etpl.size());
    r.summary = sum;
    r.ok = true;
    return r;
}

// --------------------------------------------------------------- car job
JobResult cook_car(const Disc &disc, const fs::path &car_path, const uint8_t sha[32]) {
    JobResult r;
    const std::string stem = upper(car_path.stem().string());
    r.rel_path = "cars/" + stem + ".eodcar";
    Archive car;
    if (!car.open(car_path, r.error)) return r;
    Emitter em;
    std::vector<A::Marker> mk;
    std::vector<uint8_t> params;
    const std::string prefix = "car/" + stem + "/";
    for (const auto &e : car.entries()) {
        const std::string fc = fourcc_of(e);
        if (fc == "MODL") {
            DecodedModel dm;
            std::string err;
            PendingModel pm;
            const float zero[3] = {0, 0, 0};
            if (!decode_model_file(car.member_ptr(e), e.size, dm, err) || !pack_model(dm, zero, pm)) continue;
            pm.name = e.name;
            pm.category = "car";
            pm.subtype = starts(stem, "TRAILER") ? "Trailer / Wreck" : "Car / Wreck";
            em.model(disc, &car, pm, false, prefix);
            for (const auto &m : dm.markers) {
                A::Marker M{};
                M.kind = A::MarkerKind::EventStart;
                M.name = em.strings.add(e.name + ":" + m.name);
                M.event_template = A::kInvalid;
                M.index = uint32_t(em.models.size() - 1);
                std::memcpy(M.pos, m.pos.data(), 12);
                M4 rm = identity();
                for (int k = 0; k < 9; ++k) rm.m[(k % 3) * 4 + k / 3] = m.rot[k];
                float p[3], s[3];
                decompose(rm, p, M.rot_hpr, s);
                mk.push_back(M);
            }
        } else if (fc == "VALT") {  // tuning / physics tables, verbatim
            uint32_t hdr[2] = {em.strings.add(e.name), e.size};
            const size_t at = params.size();
            params.resize(at + 8 + e.size);
            std::memcpy(params.data() + at, hdr, 8);
            std::memcpy(params.data() + at + 8, car.member_ptr(e), e.size);
            params.resize(A::align_up(params.size(), 8));
        }
    }
    FileBuilder fb;
    em.add_to(fb);
    fb.add(A::Section::Markers, mk);
    fb.add(A::Section::CarParams, params);
    fb.add(A::Section::Strings, em.strings.bytes);
    r.bytes = fb.build(A::FileKind::Car, stem, sha);
    r.shared_textures = std::move(em.shared_out);
    r.textures = uint32_t(em.textures.size());
    uint64_t tris = 0;
    for (const auto &m : em.models) tris += m.tri_count;
    char sum[256];
    std::snprintf(sum, sizeof sum, "%-9s models=%zu tris=%llu textures=%zu params=%zuB", stem.c_str(), em.models.size(),
                  (unsigned long long)tris, em.textures.size(), params.size());
    r.summary = sum;
    r.ok = true;
    return r;
}

// ---------------------------------------------------------------- I/O
bool read_file(const fs::path &p, std::vector<uint8_t> &out) {
    FILE *f = std::fopen(p.string().c_str(), "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    const long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    out.resize(size_t(std::max(0L, n)));
    const bool ok = n >= 0 && std::fread(out.data(), 1, out.size(), f) == out.size();
    std::fclose(f);
    return ok;
}

bool write_file_synced(const fs::path &p, const std::vector<uint8_t> &bytes) {
    FILE *f = std::fopen(p.string().c_str(), "wb");
    if (!f) return false;
    bool ok = std::fwrite(bytes.data(), 1, bytes.size(), f) == bytes.size() && std::fflush(f) == 0;
#if defined(_WIN32)
    ok = ok && _commit(_fileno(f)) == 0;
#elif defined(__APPLE__)
    ok = ok && ::fcntl(fileno(f), F_FULLFSYNC) != -1;
#else
    ok = ok && ::fsync(fileno(f)) == 0;
#endif
    return std::fclose(f) == 0 && ok;
}

void sync_dir(const fs::path &p) {
#if !defined(_WIN32)
    const int fd = ::open(p.string().c_str(), O_RDONLY);
    if (fd >= 0) {
        ::fsync(fd);
        ::close(fd);
    }
#else
    (void)p;
#endif
}

// Single writer: jobs enqueue finished files; one thread writes and syncs them.
class Writer {
public:
    explicit Writer(fs::path root) : root_(std::move(root)), thread_([this] { run(); }) {}
    ~Writer() { finish(); }
    void push(std::string rel, std::vector<uint8_t> bytes) {
        {
            std::lock_guard lock(mu_);
            queue_.emplace_back(std::move(rel), std::move(bytes));
        }
        cv_.notify_one();
    }
    void finish() {
        {
            std::lock_guard lock(mu_);
            done_ = true;
        }
        cv_.notify_one();
        if (thread_.joinable()) thread_.join();
    }
    uint64_t bytes() const { return bytes_; }
    const std::string &error() const { return error_; }

private:
    void run() {
        for (;;) {
            std::pair<std::string, std::vector<uint8_t>> item;
            {
                std::unique_lock lock(mu_);
                cv_.wait(lock, [&] { return done_ || !queue_.empty(); });
                if (queue_.empty()) return;
                item = std::move(queue_.front());
                queue_.pop_front();
            }
            if (!write_file_synced(root_ / item.first, item.second) && error_.empty()) error_ = "write failed: " + item.first;
            bytes_ += item.second.size();
        }
    }
    fs::path root_;
    std::mutex mu_;
    std::condition_variable cv_;
    std::deque<std::pair<std::string, std::vector<uint8_t>>> queue_;
    bool done_ = false;
    uint64_t bytes_ = 0;
    std::string error_;
    std::thread thread_;
};

std::vector<fs::path> list_dir(const fs::path &dir, std::string_view ext_upper) {
    std::vector<fs::path> out;
    std::error_code ec;
    for (const auto &e : fs::directory_iterator(dir, ec))
        if (e.is_regular_file() && upper(e.path().extension().string()) == ext_upper) out.push_back(e.path());
    std::sort(out.begin(), out.end(), [](const fs::path &a, const fs::path &b) {
        return upper(a.filename().string()) < upper(b.filename().string());
    });
    return out;
}

void open_shared(Disc &disc, const fs::path &disc_root) {
    disc.root = disc_root;
    for (const char *r : kSharedRes) {
        auto a = std::make_unique<Archive>();
        std::string err;
        if (!a->open(disc_root / "DATA" / "RES" / r, err)) continue;
        if (std::string_view(r) == "RACE.RES") disc.race = a.get();
        if (std::string_view(r) == "COMMON.RES") disc.common = a.get();
        disc.shared.push_back(std::move(a));
    }
}

}  // namespace

// =================================================================== API
bool cook_added_track(const fs::path &disc_root, const fs::path &trk, const fs::path &out, std::string &error) {
    Disc disc;
    open_shared(disc, disc_root);
    std::vector<uint8_t> bytes;
    uint8_t sha[32];
    if (!read_file(trk, bytes)) { error = "cannot read " + trk.string(); return false; }
    Sha256 h;
    h.update(bytes.data(), bytes.size());
    h.finish(sha);
    JobResult r = cook_track(disc, trk, sha);
    if (!r.ok) { error = r.error; return false; }
    std::error_code ec;
    fs::create_directories(out.parent_path(), ec);
    const fs::path part = out.string() + ".part";
    if (!write_file_synced(part, r.bytes)) { error = "cannot write " + part.string(); return false; }
    fs::rename(part, out, ec);
    if (ec) { error = ec.message(); return false; }
    std::fprintf(stderr, "[cook] %s\n", r.summary.c_str());
    return true;
}

CookReport cook_disc(const CookOptions &opt) {
    const auto t0 = std::chrono::steady_clock::now();
    CookReport rep;
    auto progress = [&, mu = std::make_shared<std::mutex>()](float f, std::string_view what) {
        if (!opt.progress) return;
        std::lock_guard lock(*mu);
        opt.progress(f, what);
    };
    if (!opt.parallel_for) {
        rep.error = "no parallel_for injected (the engine job system drives the cook)";
        return rep;
    }
    const ParallelFor &pfor = opt.parallel_for;
    auto cancelled = [&] { return opt.cancel && opt.cancel->load(std::memory_order_acquire); };

    std::error_code ec;
    const fs::path disc_root = fs::absolute(opt.disc_root, ec);
    const fs::path cooked = fs::absolute(opt.cooked_dir, ec).lexically_normal();
    const fs::path data = disc_root / "DATA";
    if (!fs::is_directory(data / "TRACKS")) {
        rep.error = "no DATA/TRACKS under " + disc_root.string();
        return rep;
    }
    const fs::path cooked_clean = cooked.filename().empty() ? cooked.parent_path() : cooked;
    const fs::path staging = cooked_clean.string() + ".staging";
    const fs::path old = cooked_clean.string() + ".old";

    // Inputs (sorted by relative path): tracks, cars, shared resource archives.
    const auto tracks = list_dir(data / "TRACKS", ".TRK");
    const auto cars = list_dir(data / "CAR", ".CAR");
    std::vector<fs::path> inputs(tracks);
    inputs.insert(inputs.end(), cars.begin(), cars.end());
    for (const char *r : kSharedRes)
        if (fs::is_regular_file(data / "RES" / r)) inputs.push_back(data / "RES" / r);
    std::vector<std::string> rel(inputs.size());
    for (size_t i = 0; i < inputs.size(); ++i) rel[i] = fs::relative(inputs[i], disc_root, ec).generic_string();

    Disc disc;
    open_shared(disc, disc_root);

    // Per-input SHA-256 (parallel), then disc hash over sorted (path, NUL, u64 size, sha).
    progress(0.0f, "Hashing disc");
    std::vector<std::array<uint8_t, 32>> shas(inputs.size());
    std::vector<uint64_t> sizes(inputs.size());
    pfor(inputs.size(), [&](std::size_t i) {
        if (cancelled()) return;
        std::vector<uint8_t> bytes;
        read_file(inputs[i], bytes);
        sizes[i] = bytes.size();
        Sha256 h;
        h.update(bytes.data(), bytes.size());
        h.finish(shas[i].data());
    });
    if (cancelled()) {
        rep.error = "cancelled";
        return rep;
    }
    std::vector<size_t> order(inputs.size());
    for (size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return rel[a] < rel[b]; });
    A::Manifest man{};
    {
        Sha256 h;
        for (size_t i : order) {
            h.update(rel[i].data(), rel[i].size() + 0);
            const uint8_t nul = 0;
            h.update(&nul, 1);
            h.update(&sizes[i], 8);
            h.update(shas[i].data(), 32);
        }
        h.finish(man.disc_sha256);
    }

    fs::remove_all(staging, ec);
    fs::create_directories(staging / "tracks", ec);
    fs::create_directories(staging / "cars", ec);
    if (ec) {
        rep.error = "cannot create " + staging.string() + ": " + ec.message();
        return rep;
    }

    // Cook: one job per track and per car.
    const size_t jobs = tracks.size() + cars.size();
    std::vector<JobResult> results(jobs);
    std::atomic<size_t> finished{0};
    {
        Writer writer(staging);
        pfor(jobs, [&](std::size_t j) {
            if (cancelled()) return;
            JobResult r = j < tracks.size() ? cook_track(disc, tracks[j], shas[j].data())
                                            : cook_car(disc, cars[j - tracks.size()], shas[j].data());
            if (r.ok) writer.push(r.rel_path, std::move(r.bytes));
            r.bytes = {};
            const size_t f = ++finished;
            progress(0.05f + 0.9f * float(f) / float(std::max<size_t>(1, jobs)), r.rel_path);
            results[j] = std::move(r);
        });
        writer.finish();
        if (!writer.error().empty()) {
            rep.error = writer.error();
            return rep;
        }
        rep.bytes_written = writer.bytes();
    }
    if (cancelled()) {
        rep.error = "cancelled";
        fs::remove_all(staging, ec);
        return rep;
    }
    for (const auto &r : results) {
        if (!r.ok) {
            rep.error = r.rel_path + ": " + r.error;
            fs::remove_all(staging, ec);
            return rep;
        }
        std::fprintf(stderr, "[cook] %s\n", r.summary.c_str());
    }
    rep.tracks = uint32_t(tracks.size());
    rep.cars = uint32_t(cars.size());

    // shared.eodpak: every texture that came from the shared resource archives (deduped).
    {
        Emitter em;
        std::set<std::string> seen;
        for (auto &r : results)
            for (auto &t : r.shared_textures) {
                if (!seen.insert(lower(t.name)).second) continue;
                A::TextureDesc d{};
                d.name = em.strings.add(t.name);
                d.width = t.width;
                d.height = t.height;
                d.mip_levels = t.levels;
                d.format = A::TexFormat::RGBA8;
                d.alpha = t.alpha;
                std::memcpy(d.average_rgb, t.avg, 3);
                d.texel_offset = em.texels.size();
                d.texel_bytes = t.texels.size();
                d.index_key = t.index_key;
                d.palette_key = t.palette_key;
                em.texels.insert(em.texels.end(), t.texels.begin(), t.texels.end());
                em.textures.push_back(d);
            }
        for (const auto &r : results) rep.textures += r.textures;
        FileBuilder fb;
        fb.add(A::Section::Textures, em.textures);
        fb.add(A::Section::TexelData, em.texels);
        fb.add(A::Section::Strings, em.strings.bytes);
        Sha256 h;
        for (size_t i : order)
            if (starts(rel[i], "DATA/RES/")) h.update(shas[i].data(), 32);
        uint8_t sha[32];
        h.finish(sha);
        const auto bytes = fb.build(A::FileKind::SharedPak, "shared", sha);
        if (!write_file_synced(staging / "shared.eodpak", bytes)) {
            rep.error = "write failed: shared.eodpak";
            return rep;
        }
        rep.bytes_written += bytes.size();
    }

    std::memcpy(man.magic, A::kManifestMagic, 8);
    man.asset_schema_version = A::kAssetSchemaVersion;
    man.texture_format = A::TexFormat::RGBA8;
    man.cooked_unix_time = uint64_t(std::time(nullptr));
    man.track_count = rep.tracks;
    man.car_count = rep.cars;
    const std::string dp = disc_root.generic_u8string().empty() ? std::string() : disc_root.generic_string();
    std::memcpy(man.disc_path, dp.data(), std::min(dp.size(), sizeof(man.disc_path) - 1));
    {
        std::vector<uint8_t> mb(sizeof man);
        std::memcpy(mb.data(), &man, sizeof man);
        if (!write_file_synced(staging / "manifest.bin", mb)) {
            rep.error = "write failed: manifest.bin";
            return rep;
        }
        rep.bytes_written += mb.size();
    }
    sync_dir(staging / "tracks");
    sync_dir(staging / "cars");
    sync_dir(staging);

    if (cancelled()) {
        rep.error = "cancelled";
        fs::remove_all(staging, ec);
        return rep;
    }
    // Atomic swap: cooked -> cooked.old, staging -> cooked, drop cooked.old.
    progress(0.97f, "Swapping cooked assets");
    fs::remove_all(old, ec);
    if (fs::exists(cooked_clean)) {
        fs::rename(cooked_clean, old, ec);
        if (ec) {
            rep.error = "cannot move old cooked dir aside: " + ec.message();
            return rep;
        }
    }
    fs::rename(staging, cooked_clean, ec);
    if (ec) {
        rep.error = "cannot move staging into place: " + ec.message();
        std::error_code ec2;
        if (fs::exists(old)) fs::rename(old, cooked_clean, ec2);
        return rep;
    }
    sync_dir(cooked_clean.parent_path());
    fs::remove_all(old, ec);

    rep.ok = true;
    rep.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    progress(1.0f, "Done");
    return rep;
}

bool manifest_is_current(const fs::path &cooked_dir, A::Manifest *out) {
    std::vector<uint8_t> b;
    if (!read_file(cooked_dir / "manifest.bin", b) || b.size() != sizeof(A::Manifest)) return false;
    A::Manifest m;
    std::memcpy(&m, b.data(), sizeof m);
    if (std::memcmp(m.magic, A::kManifestMagic, 8) != 0 || m.asset_schema_version != A::kAssetSchemaVersion) return false;
    if (out) *out = m;
    if (!fs::is_regular_file(cooked_dir / "shared.eodpak")) return false;
    return list_dir(cooked_dir / "tracks", ".EODTRACK").size() == m.track_count &&
           list_dir(cooked_dir / "cars", ".EODCAR").size() == m.car_count;
}

}  // namespace eod::cooker
