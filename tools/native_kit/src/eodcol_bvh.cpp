#include "native_kit/eodcol_bvh.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <map>
#include <sstream>

namespace eod::native_kit {
namespace {

constexpr uint32_t kSha256K[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u,
    0xab1c5ed5u, 0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu,
    0x9bdc06a7u, 0xc19bf174u, 0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu,
    0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau, 0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u, 0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu,
    0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u, 0xa2bfe8a1u, 0xa81a664bu,
    0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u, 0x19a4c116u,
    0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u,
    0xc67178f2u,
};

inline uint32_t rotr32(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }

inline Vec3 vec_sub(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 vec_cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float vec_dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 vec_min(const Vec3& a, const Vec3& b) {
    return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
}
inline Vec3 vec_max(const Vec3& a, const Vec3& b) {
    return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
}
inline Vec3 vec_normalize(const Vec3& v) {
    const float len = std::sqrt(vec_dot(v, v));
    if (len <= 1e-12f) return {0.0f, 1.0f, 0.0f};
    const float inv = 1.0f / len;
    return {v.x * inv, v.y * inv, v.z * inv};
}

inline float axis_val(const Vec3& v, int axis) {
    return axis == 0 ? v.x : (axis == 1 ? v.y : v.z);
}

void write_u32_le(std::vector<uint8_t>& out, uint32_t v) {
    out.push_back(static_cast<uint8_t>(v & 0xFFu));
    out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
    out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
    out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
}

void write_u64_le(uint8_t out[8], uint64_t v) {
    for (int i = 0; i < 8; ++i) {
        out[i] = static_cast<uint8_t>((v >> (i * 8)) & 0xFFu);
    }
}

uint32_t read_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

float read_f32_le(const uint8_t* p) {
    uint32_t bits = read_u32_le(p);
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(float));
    return f;
}

void write_f32_le(std::vector<uint8_t>& out, float f) {
    uint32_t bits = 0;
    std::memcpy(&bits, &f, sizeof(uint32_t));
    write_u32_le(out, bits);
}

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char hex[8];
                    std::snprintf(hex, sizeof(hex), "\\u%04x", static_cast<unsigned>(c));
                    out += hex;
                } else {
                    out.push_back(static_cast<char>(c));
                }
                break;
        }
    }
    return out;
}

bool ray_aabb_hit(const Vec3& origin, const Vec3& dir, const Vec3& bmin, const Vec3& bmax,
                  float t_min, float t_max) {
    const float o[3] = {origin.x, origin.y, origin.z};
    const float d[3] = {dir.x, dir.y, dir.z};
    const float mn[3] = {bmin.x, bmin.y, bmin.z};
    const float mx[3] = {bmax.x, bmax.y, bmax.z};
    for (int i = 0; i < 3; ++i) {
        if (std::fabs(d[i]) < 1e-12f) {
            if (o[i] < mn[i] || o[i] > mx[i]) return false;
        } else {
            const float inv = 1.0f / d[i];
            float t0 = (mn[i] - o[i]) * inv;
            float t1 = (mx[i] - o[i]) * inv;
            if (t0 > t1) std::swap(t0, t1);
            t_min = std::max(t_min, t0);
            t_max = std::min(t_max, t1);
            if (t_max < t_min) return false;
        }
    }
    return true;
}

bool ray_triangle_hit(const Vec3& origin, const Vec3& dir, const Vec3& v0, const Vec3& v1,
                      const Vec3& v2, float t_min, float t_max, float& out_t) {
    const Vec3 e1 = vec_sub(v1, v0);
    const Vec3 e2 = vec_sub(v2, v0);
    const Vec3 pvec = vec_cross(dir, e2);
    const float det = vec_dot(e1, pvec);
    if (std::fabs(det) < 1e-8f) return false;
    const float inv_det = 1.0f / det;
    const Vec3 tvec = vec_sub(origin, v0);
    const float u = vec_dot(tvec, pvec) * inv_det;
    if (u < -1e-6f || u > 1.0f + 1e-6f) return false;
    const Vec3 qvec = vec_cross(tvec, e1);
    const float v = vec_dot(dir, qvec) * inv_det;
    if (v < -1e-6f || (u + v) > 1.0f + 1e-6f) return false;
    const float t = vec_dot(e2, qvec) * inv_det;
    if (t < t_min || t > t_max) return false;
    out_t = t;
    return true;
}

void append_ustar_entry(std::vector<uint8_t>& out, const std::string& name,
                        const uint8_t* data, size_t size) {
    uint8_t hdr[512]{};
    std::memcpy(hdr, name.data(), std::min<size_t>(name.size(), 100));
    std::snprintf(reinterpret_cast<char*>(hdr + 100), 8, "%07o", 0644u);
    std::snprintf(reinterpret_cast<char*>(hdr + 108), 8, "%07o", 0u);
    std::snprintf(reinterpret_cast<char*>(hdr + 116), 8, "%07o", 0u);
    std::snprintf(reinterpret_cast<char*>(hdr + 124), 12, "%011llo",
                  static_cast<unsigned long long>(size));
    std::snprintf(reinterpret_cast<char*>(hdr + 136), 12, "%011o", 0u);
    std::memset(hdr + 148, ' ', 8);
    hdr[156] = '0';
    std::memcpy(hdr + 257, "ustar\0", 6);
    std::memcpy(hdr + 263, "00", 2);

    unsigned int chksum = 0;
    for (size_t i = 0; i < 512; ++i) chksum += hdr[i];
    std::snprintf(reinterpret_cast<char*>(hdr + 148), 7, "%06o", chksum);
    hdr[154] = '\0';
    hdr[155] = ' ';

    out.insert(out.end(), hdr, hdr + 512);
    if (size > 0) {
        out.insert(out.end(), data, data + size);
        const size_t pad = (512 - (size % 512)) % 512;
        out.insert(out.end(), pad, 0u);
    }
}

bool parse_octal(const uint8_t* field, size_t len, uint64_t& out) {
    size_t i = 0;
    while (i < len && (field[i] == ' ' || field[i] == '\0')) ++i;
    uint64_t val = 0;
    bool any = false;
    while (i < len && field[i] >= '0' && field[i] <= '7') {
        val = (val << 3) | static_cast<uint64_t>(field[i] - '0');
        any = true;
        ++i;
    }
    out = val;
    return any || len > 0;
}

bool read_ustar_members(const uint8_t* data, size_t len,
                        std::vector<std::pair<std::string, std::vector<uint8_t>>>& members,
                        std::string& error) {
    members.clear();
    size_t pos = 0;
    while (pos + 512 <= len) {
        const uint8_t* hdr = data + pos;
        bool all_zero = true;
        for (size_t i = 0; i < 512; ++i) {
            if (hdr[i] != 0) {
                all_zero = false;
                break;
            }
        }
        if (all_zero) break;

        uint64_t stored_ck = 0;
        if (!parse_octal(hdr + 148, 8, stored_ck)) {
            error = "Invalid USTAR header checksum field";
            return false;
        }
        uint64_t computed_ck = 0;
        for (size_t i = 0; i < 512; ++i) {
            computed_ck += (i >= 148 && i < 156) ? static_cast<uint8_t>(' ') : hdr[i];
        }
        if (computed_ck != stored_ck) {
            error = "USTAR header checksum mismatch";
            return false;
        }

        size_t name_len = 0;
        while (name_len < 100 && hdr[name_len] != 0) ++name_len;
        std::string name(reinterpret_cast<const char*>(hdr), name_len);

        uint64_t size = 0;
        if ((hdr[124] & 0x80u) != 0) {
            size = hdr[124] & 0x7Fu;
            for (int i = 1; i < 12; ++i) size = (size << 8) | hdr[124 + i];
        } else if (!parse_octal(hdr + 124, 12, size)) {
            error = "Invalid USTAR member size for: " + name;
            return false;
        }

        pos += 512;
        if (pos + size > len) {
            error = "Truncated USTAR member payload: " + name;
            return false;
        }
        std::vector<uint8_t> payload(data + pos, data + pos + size);
        members.emplace_back(std::move(name), std::move(payload));

        const size_t padded = static_cast<size_t>((size + 511u) & ~511ull);
        pos += padded;
    }
    return true;
}

// Lightweight parser for flat manifest.json object.
bool parse_manifest_json(const std::string& json, EodMapManifest& out, std::string& error) {
    size_t i = 0;
    auto skip_ws = [&]() {
        while (i < json.size() && (json[i] == ' ' || json[i] == '\t' || json[i] == '\r' ||
                                   json[i] == '\n')) {
            ++i;
        }
    };
    auto parse_string = [&](std::string& s) -> bool {
        skip_ws();
        if (i >= json.size() || json[i] != '"') return false;
        ++i;
        s.clear();
        while (i < json.size()) {
            char c = json[i++];
            if (c == '"') return true;
            if (c == '\\') {
                if (i >= json.size()) return false;
                char e = json[i++];
                switch (e) {
                    case '"': s.push_back('"'); break;
                    case '\\': s.push_back('\\'); break;
                    case '/': s.push_back('/'); break;
                    case 'b': s.push_back('\b'); break;
                    case 'f': s.push_back('\f'); break;
                    case 'n': s.push_back('\n'); break;
                    case 'r': s.push_back('\r'); break;
                    case 't': s.push_back('\t'); break;
                    case 'u': {
                        if (i + 4 > json.size()) return false;
                        unsigned int code = 0;
                        for (int k = 0; k < 4; ++k) {
                            char h = json[i++];
                            code <<= 4;
                            if (h >= '0' && h <= '9') code |= static_cast<unsigned>(h - '0');
                            else if (h >= 'a' && h <= 'f') code |= static_cast<unsigned>(10 + h - 'a');
                            else if (h >= 'A' && h <= 'F') code |= static_cast<unsigned>(10 + h - 'A');
                            else return false;
                        }
                        s.push_back(static_cast<char>(code & 0xFFu));
                        break;
                    }
                    default: return false;
                }
            } else {
                s.push_back(c);
            }
        }
        return false;
    };

    out = EodMapManifest{};
    skip_ws();
    if (i >= json.size() || json[i] != '{') {
        error = "manifest.json must start with '{'";
        return false;
    }
    ++i;
    skip_ws();
    if (i < json.size() && json[i] == '}') return true;

    while (i < json.size()) {
        std::string key;
        if (!parse_string(key)) {
            error = "Expected string key in manifest.json";
            return false;
        }
        skip_ws();
        if (i >= json.size() || json[i] != ':') {
            error = "Expected ':' after key in manifest.json";
            return false;
        }
        ++i;
        skip_ws();
        if (i >= json.size()) {
            error = "Unexpected EOF in manifest.json";
            return false;
        }

        if (json[i] == '"') {
            std::string val;
            if (!parse_string(val)) {
                error = "Invalid string value for key: " + key;
                return false;
            }
            if (key == "title") out.title = val;
            else if (key == "author") out.author = val;
            else if (key == "base_arena") out.base_arena = val;
            else if (key == "sha256") out.sha256 = val;
        } else if (json.compare(i, 4, "true") == 0) {
            i += 4;
            if (key == "replace_retail_spawns") out.replace_retail_spawns = true;
            else if (key == "validated") out.validated = true;
        } else if (json.compare(i, 5, "false") == 0) {
            i += 5;
            if (key == "replace_retail_spawns") out.replace_retail_spawns = false;
            else if (key == "validated") out.validated = false;
        } else {
            size_t start = i;
            if (json[i] == '-') ++i;
            while (i < json.size() && json[i] >= '0' && json[i] <= '9') ++i;
            if (i == start) {
                error = "Unsupported value in manifest.json for key: " + key;
                return false;
            }
            int num = std::stoi(json.substr(start, i - start));
            if (key == "version") out.version = num;
        }

        skip_ws();
        if (i < json.size() && json[i] == ',') {
            ++i;
            continue;
        }
        if (i < json.size() && json[i] == '}') {
            ++i;
            return true;
        }
        error = "Expected ',' or '}' in manifest.json";
        return false;
    }
    error = "Unterminated manifest.json object";
    return false;
}

}  // namespace

// --- SHA-256 ---

Sha256::Sha256() {
    state_[0] = 0x6a09e667u;
    state_[1] = 0xbb67ae85u;
    state_[2] = 0x3c6ef372u;
    state_[3] = 0xa54ff53au;
    state_[4] = 0x510e527fu;
    state_[5] = 0x9b05688cu;
    state_[6] = 0x1f83d9abu;
    state_[7] = 0x5be0cd19u;
}

void Sha256::transform(const uint8_t block[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; ++i) {
        w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
               (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
               (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
               static_cast<uint32_t>(block[i * 4 + 3]);
    }
    for (int i = 16; i < 64; ++i) {
        const uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        const uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }

    uint32_t a = state_[0], b = state_[1], c = state_[2], d = state_[3];
    uint32_t e = state_[4], f = state_[5], g = state_[6], h = state_[7];
    for (int i = 0; i < 64; ++i) {
        const uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        const uint32_t ch = (e & f) ^ ((~e) & g);
        const uint32_t temp1 = h + S1 + ch + kSha256K[i] + w[i];
        const uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        const uint32_t temp2 = S0 + maj;

        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
    }

    state_[0] += a;
    state_[1] += b;
    state_[2] += c;
    state_[3] += d;
    state_[4] += e;
    state_[5] += f;
    state_[6] += g;
    state_[7] += h;
}

void Sha256::update(const void* data, size_t len) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    bit_count_ += static_cast<uint64_t>(len) * 8ull;
    size_t i = 0;
    if (buffer_len_ > 0) {
        const size_t take = std::min(len, 64 - buffer_len_);
        std::memcpy(buffer_ + buffer_len_, bytes, take);
        buffer_len_ += take;
        i += take;
        if (buffer_len_ == 64) {
            transform(buffer_);
            buffer_len_ = 0;
        }
    }
    while (i + 64 <= len) {
        transform(bytes + i);
        i += 64;
    }
    if (i < len) {
        buffer_len_ = len - i;
        std::memcpy(buffer_, bytes + i, buffer_len_);
    }
}

void Sha256::update(const std::string& s) { update(s.data(), s.size()); }
void Sha256::update(const std::vector<uint8_t>& bytes) { update(bytes.data(), bytes.size()); }

std::array<uint8_t, 32> Sha256::digest() {
    uint8_t pad_block[64];
    std::memcpy(pad_block, buffer_, buffer_len_);
    size_t pos = buffer_len_;
    pad_block[pos++] = 0x80u;
    if (pos > 56) {
        std::memset(pad_block + pos, 0, 64 - pos);
        transform(pad_block);
        pos = 0;
    }
    std::memset(pad_block + pos, 0, 56 - pos);
    for (int i = 0; i < 8; ++i) {
        pad_block[56 + i] = static_cast<uint8_t>((bit_count_ >> ((7 - i) * 8)) & 0xFFu);
    }
    transform(pad_block);

    std::array<uint8_t, 32> out{};
    for (int i = 0; i < 8; ++i) {
        out[i * 4] = static_cast<uint8_t>((state_[i] >> 24) & 0xFFu);
        out[i * 4 + 1] = static_cast<uint8_t>((state_[i] >> 16) & 0xFFu);
        out[i * 4 + 2] = static_cast<uint8_t>((state_[i] >> 8) & 0xFFu);
        out[i * 4 + 3] = static_cast<uint8_t>(state_[i] & 0xFFu);
    }
    return out;
}

std::string Sha256::hexdigest() {
    const auto d = digest();
    static constexpr char kHex[] = "0123456789abcdef";
    std::string out(64, '0');
    for (size_t i = 0; i < 32; ++i) {
        out[i * 2] = kHex[(d[i] >> 4) & 0xFu];
        out[i * 2 + 1] = kHex[d[i] & 0xFu];
    }
    return out;
}

std::string sha256_hex(const void* data, size_t len) {
    Sha256 h;
    h.update(data, len);
    return h.hexdigest();
}

std::string sha256_hex(const std::string& s) { return sha256_hex(s.data(), s.size()); }

// --- Triangle BVH ---

bool TriangleBvh::build(const std::vector<Vec3>& vertices, const std::vector<uint32_t>& indices) {
    triangles_.clear();
    nodes_.clear();
    if (indices.size() % 3 != 0) return false;
    const size_t tri_count = indices.size() / 3;
    triangles_.reserve(tri_count);

    for (size_t i = 0; i < tri_count; ++i) {
        const uint32_t i0 = indices[i * 3];
        const uint32_t i1 = indices[i * 3 + 1];
        const uint32_t i2 = indices[i * 3 + 2];
        if (i0 >= vertices.size() || i1 >= vertices.size() || i2 >= vertices.size()) {
            triangles_.clear();
            return false;
        }
        Triangle t;
        t.v0 = vertices[i0];
        t.v1 = vertices[i1];
        t.v2 = vertices[i2];
        t.normal = vec_normalize(vec_cross(vec_sub(t.v1, t.v0), vec_sub(t.v2, t.v0)));
        t.bmin = vec_min(t.v0, vec_min(t.v1, t.v2));
        t.bmax = vec_max(t.v0, vec_max(t.v1, t.v2));
        t.centroid = {(t.v0.x + t.v1.x + t.v2.x) / 3.0f, (t.v0.y + t.v1.y + t.v2.y) / 3.0f,
                      (t.v0.z + t.v1.z + t.v2.z) / 3.0f};
        t.ordinal = static_cast<uint32_t>(i);
        triangles_.push_back(t);
    }

    if (!triangles_.empty()) {
        nodes_.reserve(triangles_.size() * 2);
        build_node(0, static_cast<uint32_t>(triangles_.size()));
    }
    return true;
}

bool TriangleBvh::build(const EodColMesh& mesh) { return build(mesh.vertices, mesh.indices); }

uint32_t TriangleBvh::build_node(uint32_t first, uint32_t count) {
    const uint32_t node_idx = static_cast<uint32_t>(nodes_.size());
    nodes_.push_back(Node{});

    Vec3 bmin = triangles_[first].bmin;
    Vec3 bmax = triangles_[first].bmax;
    Vec3 cmin = triangles_[first].centroid;
    Vec3 cmax = triangles_[first].centroid;
    for (uint32_t i = 1; i < count; ++i) {
        const auto& t = triangles_[first + i];
        bmin = vec_min(bmin, t.bmin);
        bmax = vec_max(bmax, t.bmax);
        cmin = vec_min(cmin, t.centroid);
        cmax = vec_max(cmax, t.centroid);
    }

    nodes_[node_idx].bmin = bmin;
    nodes_[node_idx].bmax = bmax;

    if (count <= 4) {
        nodes_[node_idx].first = first;
        nodes_[node_idx].count = count;
        nodes_[node_idx].right = 0;
        return node_idx;
    }

    const Vec3 extent = vec_sub(cmax, cmin);
    int axis = 0;
    if (extent.y > extent.x) axis = 1;
    if (extent.z > axis_val(extent, axis)) axis = 2;

    const uint32_t mid = count / 2;
    std::nth_element(triangles_.begin() + first, triangles_.begin() + first + mid,
                     triangles_.begin() + first + count,
                     [axis](const Triangle& a, const Triangle& b) {
                         return axis_val(a.centroid, axis) < axis_val(b.centroid, axis);
                     });

    build_node(first, mid);
    const uint32_t right_idx = build_node(first + mid, count - mid);
    nodes_[node_idx].first = 0;
    nodes_[node_idx].count = 0;
    nodes_[node_idx].right = right_idx;
    return node_idx;
}

bool TriangleBvh::raycast(const Vec3& origin, const Vec3& dir, float t_max, RayHit& hit,
                          float t_min) const {
    if (nodes_.empty() || t_max < t_min) return false;
    bool found = false;
    float best_t = t_max;
    uint32_t stack[128];
    int sp = 0;
    stack[sp++] = 0;

    while (sp > 0) {
        const Node& node = nodes_[stack[--sp]];
        if (!ray_aabb_hit(origin, dir, node.bmin, node.bmax, t_min, best_t)) continue;
        if (node.count > 0) {
            for (uint32_t i = 0; i < node.count; ++i) {
                const Triangle& tri = triangles_[node.first + i];
                float t = 0.0f;
                if (ray_triangle_hit(origin, dir, tri.v0, tri.v1, tri.v2, t_min, best_t, t)) {
                    best_t = t;
                    found = true;
                    hit.t = t;
                    hit.point = {origin.x + dir.x * t, origin.y + dir.y * t, origin.z + dir.z * t};
                    hit.normal = tri.normal;
                    hit.triangle_index = tri.ordinal;
                }
            }
        } else {
            if (sp + 2 <= 128) {
                stack[sp++] = node.right;
                stack[sp++] = static_cast<uint32_t>(&node - nodes_.data()) + 1u;
            }
        }
    }
    return found;
}

bool TriangleBvh::ground(const Vec3& top, float bottom, GroundHit& hit) const {
    if (nodes_.empty() || top.y < bottom) return false;
    const Vec3 dir{0.0f, -1.0f, 0.0f};
    const float max_dist = top.y - bottom;
    bool found = false;
    float best_t = max_dist;
    uint32_t stack[128];
    int sp = 0;
    stack[sp++] = 0;

    while (sp > 0) {
        const uint32_t idx = stack[--sp];
        const Node& node = nodes_[idx];
        if (top.x < node.bmin.x - 1e-5f || top.x > node.bmax.x + 1e-5f ||
            top.z < node.bmin.z - 1e-5f || top.z > node.bmax.z + 1e-5f ||
            node.bmax.y < bottom - 1e-5f || node.bmin.y > top.y + 1e-5f) {
            continue;
        }
        if (node.count > 0) {
            for (uint32_t i = 0; i < node.count; ++i) {
                const Triangle& tri = triangles_[node.first + i];
                if (std::fabs(tri.normal.y) <= 1e-6f) continue;
                float t = 0.0f;
                if (ray_triangle_hit(top, dir, tri.v0, tri.v1, tri.v2, 0.0f, best_t, t)) {
                    best_t = t;
                    found = true;
                    hit.y = top.y - t;
                    hit.point = {top.x, hit.y, top.z};
                    hit.normal = tri.normal.y < 0.0f
                                     ? Vec3{-tri.normal.x, -tri.normal.y, -tri.normal.z}
                                     : tri.normal;
                    hit.triangle_index = tri.ordinal;
                }
            }
        } else {
            if (sp + 2 <= 128) {
                stack[sp++] = node.right;
                stack[sp++] = idx + 1u;
            }
        }
    }
    return found;
}

// --- .eodcol Binary I/O ---

std::vector<uint8_t> write_eodcol(const EodColMesh& mesh) {
    std::vector<uint8_t> out;
    out.reserve(16 + mesh.vertices.size() * 12 + mesh.indices.size() * 4);
    static constexpr char kMagic[8] = {'E', 'O', 'D', 'C', 'O', 'L', '1', '\0'};
    out.insert(out.end(), kMagic, kMagic + 8);
    write_u32_le(out, static_cast<uint32_t>(mesh.vertices.size()));
    write_u32_le(out, static_cast<uint32_t>(mesh.indices.size()));
    for (const auto& v : mesh.vertices) {
        write_f32_le(out, v.x);
        write_f32_le(out, v.y);
        write_f32_le(out, v.z);
    }
    for (uint32_t idx : mesh.indices) {
        write_u32_le(out, idx);
    }
    return out;
}

bool read_eodcol(const uint8_t* data, size_t len, EodColMesh& out, std::string& error) {
    if (!data || len < 16) {
        error = "Truncated .eodcol header";
        return false;
    }
    if (std::memcmp(data, "EODCOL1\0", 8) != 0) {
        error = "Invalid .eodcol magic (expected EODCOL1\\0)";
        return false;
    }
    const uint32_t vcount = read_u32_le(data + 8);
    const uint32_t icount = read_u32_le(data + 12);
    if (icount % 3 != 0) {
        error = "Invalid .eodcol index count (not divisible by 3)";
        return false;
    }
    const size_t expected_len =
        16 + static_cast<size_t>(vcount) * 12 + static_cast<size_t>(icount) * 4;
    if (len != expected_len) {
        error = "Unexpected .eodcol size: got " + std::to_string(len) + ", expected " +
                std::to_string(expected_len);
        return false;
    }

    out.vertices.resize(vcount);
    const uint8_t* vp = data + 16;
    for (uint32_t i = 0; i < vcount; ++i) {
        const float x = read_f32_le(vp + i * 12);
        const float y = read_f32_le(vp + i * 12 + 4);
        const float z = read_f32_le(vp + i * 12 + 8);
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
            error = "Non-finite vertex coordinate in .eodcol";
            return false;
        }
        out.vertices[i] = {x, y, z};
    }

    out.indices.resize(icount);
    const uint8_t* ip = vp + static_cast<size_t>(vcount) * 12;
    for (uint32_t i = 0; i < icount; ++i) {
        const uint32_t idx = read_u32_le(ip + i * 4);
        if (idx >= vcount) {
            error = "Out-of-range vertex index in .eodcol";
            return false;
        }
        out.indices[i] = idx;
    }
    return true;
}

bool write_eodcol_file(const std::filesystem::path& path, const EodColMesh& mesh,
                       std::string& error) {
    const auto bytes = write_eodcol(mesh);
    std::ofstream f(path, std::ios::binary);
    if (!f) {
        error = "Failed to open output .eodcol: " + path.string();
        return false;
    }
    f.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    if (!f) {
        error = "Failed to write .eodcol: " + path.string();
        return false;
    }
    return true;
}

bool read_eodcol_file(const std::filesystem::path& path, EodColMesh& out, std::string& error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        error = "Failed to open .eodcol: " + path.string();
        return false;
    }
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                               std::istreambuf_iterator<char>());
    return read_eodcol(bytes.data(), bytes.size(), out, error);
}

// --- .eodmap Manifest & USTAR Packer/Verifier ---

std::string serialize_manifest_json(const EodMapManifest& m, bool include_sha256) {
    // Keys strictly sorted alphabetically to match Python json.dumps(..., sort_keys=True, separators=(",",":"))
    std::ostringstream oss;
    oss << "{\"author\":\"" << json_escape(m.author) << "\""
        << ",\"base_arena\":\"" << json_escape(m.base_arena) << "\""
        << ",\"replace_retail_spawns\":" << (m.replace_retail_spawns ? "true" : "false");
    if (include_sha256) {
        oss << ",\"sha256\":\"" << json_escape(m.sha256) << "\"";
    }
    oss << ",\"title\":\"" << json_escape(m.title) << "\""
        << ",\"validated\":" << (m.validated ? "true" : "false")
        << ",\"version\":" << m.version << "}";
    return oss.str();
}

std::string compute_eodmap_sha256(const EodMapManifest& manifest,
                                  const std::vector<uint8_t>& spawns_json,
                                  const std::vector<uint8_t>& scene_glb,
                                  const std::vector<uint8_t>& collision_eodcol) {
    Sha256 digest;
    auto feed = [&](const void* ptr, size_t n) {
        uint8_t len_buf[8];
        write_u64_le(len_buf, static_cast<uint64_t>(n));
        digest.update(len_buf, 8);
        if (n > 0) digest.update(ptr, n);
    };

    const std::string meta = serialize_manifest_json(manifest, false);
    feed(meta.data(), meta.size());
    feed(spawns_json.data(), spawns_json.size());
    feed(scene_glb.data(), scene_glb.size());
    feed(collision_eodcol.data(), collision_eodcol.size());
    return digest.hexdigest();
}

bool pack_eodmap(const EodMapPackage& pkg, std::vector<uint8_t>& out_tar, std::string& out_sha256,
                 std::string& error) {
    EodColMesh mesh;
    if (!read_eodcol(pkg.collision_eodcol.data(), pkg.collision_eodcol.size(), mesh, error)) {
        return false;
    }

    EodMapManifest manifest = pkg.manifest;
    out_sha256 = compute_eodmap_sha256(manifest, pkg.spawns_json, pkg.scene_glb,
                                       pkg.collision_eodcol);
    manifest.sha256 = out_sha256;
    const std::string manifest_bytes = serialize_manifest_json(manifest, true);

    out_tar.clear();
    append_ustar_entry(out_tar, "manifest.json",
                       reinterpret_cast<const uint8_t*>(manifest_bytes.data()),
                       manifest_bytes.size());
    append_ustar_entry(out_tar, "spawns.json", pkg.spawns_json.data(), pkg.spawns_json.size());
    append_ustar_entry(out_tar, "scene.glb", pkg.scene_glb.data(), pkg.scene_glb.size());
    append_ustar_entry(out_tar, "collision.eodcol", pkg.collision_eodcol.data(),
                       pkg.collision_eodcol.size());
    // End-of-archive: two 512-byte zero blocks.
    out_tar.insert(out_tar.end(), 1024, 0u);
    return true;
}

bool pack_eodmap_file(const std::filesystem::path& path, const EodMapPackage& pkg,
                      std::string& out_sha256, std::string& error) {
    std::vector<uint8_t> tar_bytes;
    if (!pack_eodmap(pkg, tar_bytes, out_sha256, error)) return false;
    std::ofstream f(path, std::ios::binary);
    if (!f) {
        error = "Failed to open output .eodmap: " + path.string();
        return false;
    }
    f.write(reinterpret_cast<const char*>(tar_bytes.data()),
            static_cast<std::streamsize>(tar_bytes.size()));
    if (!f) {
        error = "Failed to write .eodmap: " + path.string();
        return false;
    }
    return true;
}

bool verify_eodmap(const uint8_t* data, size_t len, EodMapPackage& out_pkg, std::string& error) {
    std::vector<std::pair<std::string, std::vector<uint8_t>>> members;
    if (!read_ustar_members(data, len, members, error)) return false;

    std::map<std::string, std::vector<uint8_t>> by_name;
    for (auto& [name, payload] : members) {
        by_name[name] = std::move(payload);
    }

    for (const char* req : {"manifest.json", "spawns.json", "scene.glb", "collision.eodcol"}) {
        if (by_name.find(req) == by_name.end()) {
            error = std::string("Missing required .eodmap member: ") + req;
            return false;
        }
    }

    const auto& manifest_raw = by_name["manifest.json"];
    std::string manifest_str(reinterpret_cast<const char*>(manifest_raw.data()),
                             manifest_raw.size());
    EodMapManifest manifest;
    if (!parse_manifest_json(manifest_str, manifest, error)) return false;
    if (manifest.version != 1) {
        error = "Unsupported .eodmap version: " + std::to_string(manifest.version);
        return false;
    }
    if (manifest.sha256.size() != 64) {
        error = "Missing or invalid sha256 in manifest.json";
        return false;
    }

    const std::string computed = compute_eodmap_sha256(
        manifest, by_name["spawns.json"], by_name["scene.glb"], by_name["collision.eodcol"]);
    if (computed != manifest.sha256) {
        error = "SHA-256 mismatch: manifest=" + manifest.sha256 + " computed=" + computed;
        return false;
    }

    EodColMesh mesh;
    if (!read_eodcol(by_name["collision.eodcol"].data(), by_name["collision.eodcol"].size(), mesh,
                     error)) {
        return false;
    }

    out_pkg.manifest = std::move(manifest);
    out_pkg.spawns_json = std::move(by_name["spawns.json"]);
    out_pkg.scene_glb = std::move(by_name["scene.glb"]);
    out_pkg.collision_eodcol = std::move(by_name["collision.eodcol"]);
    return true;
}

bool verify_eodmap_file(const std::filesystem::path& path, EodMapPackage& out_pkg,
                        std::string& error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        error = "Failed to open .eodmap: " + path.string();
        return false;
    }
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                               std::istreambuf_iterator<char>());
    return verify_eodmap(bytes.data(), bytes.size(), out_pkg, error);
}

}  // namespace eod::native_kit
