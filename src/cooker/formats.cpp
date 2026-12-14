// Collision (ground mesh, solids, optional-terrain BSP), route lines and key/value tables.
#include "cooker/retail_formats.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace eod::cooker {
namespace {

template <class T>
T rd(const uint8_t *p, size_t o) {
    T v;
    std::memcpy(&v, p + o, sizeof(T));
    return v;
}

constexpr float kEdgeScale = 1.0f / 32767.0f;
constexpr size_t kSolidHeader = 0x14, kSolidRecord = 0x108;
constexpr size_t kGroundTri = 32, kGroundPlane = 20;
constexpr size_t kRouteHeader = 48, kRouteNode = 60;

float tri_inside(const GroundTri &t, float x, float z) {
    float m = std::numeric_limits<float>::max();
    for (const auto &e : t.edges) m = std::min(m, e[0] * x + e[1] * z + e[2]);
    return m;
}
float tri_height(const GroundTri &t, float x, float z) {
    return -(t.plane[0] * x + t.plane[2] * z + t.plane[3]) / t.plane[1];
}

}  // namespace

// ------------------------------------------------------------- ground mesh
bool parse_ground_mesh(const uint8_t *data, size_t size, GroundMesh &out, std::string &error) {
    out = GroundMesh{};
    if (size < 12) { error = "ground mesh too short"; return false; }
    const uint32_t count = rd<uint32_t>(data, 0), t1 = rd<uint32_t>(data, 4), t2 = rd<uint32_t>(data, 8);
    if (t1 != 12 || t2 != t1 + count * kGroundTri || size != t2 + size_t(count) * kGroundPlane) {
        error = "ground mesh table sizes do not match the member length";
        return false;
    }
    out.tris.resize(count);
    for (uint32_t i = 0; i < count; ++i) {
        const size_t r = t1 + size_t(i) * kGroundTri, p = t2 + size_t(i) * kGroundPlane;
        GroundTri &t = out.tris[i];
        float raw[3][3];
        for (int k = 0; k < 3; ++k) {
            raw[k][0] = float(rd<int16_t>(data, r + 8 * k)) * kEdgeScale;
            raw[k][1] = float(rd<int16_t>(data, r + 8 * k + 2)) * kEdgeScale;
            raw[k][2] = rd<float>(data, r + 8 * k + 4);
            for (int c = 0; c < 3; ++c) t.edges[k][c] = raw[k][c];
        }
        t.flags = rd<uint16_t>(data, r + 30);
        for (int k = 0; k < 4; ++k) t.plane[k] = rd<float>(data, p + 4 * k);
        t.surface = rd<int16_t>(data, p + 16);
        static constexpr int kPairs[3][2] = {{0, 1}, {1, 2}, {2, 0}};
        for (int k = 0; k < 3; ++k) {
            const float *a = raw[kPairs[k][0]], *b = raw[kPairs[k][1]];
            const double det = double(a[0]) * b[1] - double(b[0]) * a[1];
            if (std::fabs(det) < 1e-12) { error = "ground triangle has parallel edges"; return false; }
            const double x = (-double(a[2]) * b[1] + double(b[2]) * a[1]) / det;
            const double z = (-double(a[0]) * b[2] + double(b[0]) * a[2]) / det;
            t.v[k][0] = float(x);
            t.v[k][2] = float(z);
            t.v[k][1] = float(-(t.plane[0] * x + t.plane[2] * z + t.plane[3]) / t.plane[1]);
        }
    }
    out.build_lookup();
    return true;
}

void GroundMesh::build_lookup(float cell) {
    cell_ = cell;
    cell_start_.clear();
    cell_items_.clear();
    if (tris.empty()) return;
    float lo[2] = {std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};
    float hi[2] = {-lo[0], -lo[1]};
    for (const auto &t : tris)
        for (const auto &v : t.v) {
            lo[0] = std::min(lo[0], v[0]); hi[0] = std::max(hi[0], v[0]);
            lo[1] = std::min(lo[1], v[2]); hi[1] = std::max(hi[1], v[2]);
        }
    gx0_ = int32_t(std::floor(lo[0] / cell));
    gz0_ = int32_t(std::floor(lo[1] / cell));
    nx_ = int32_t(std::floor(hi[0] / cell)) - gx0_ + 1;
    nz_ = int32_t(std::floor(hi[1] / cell)) - gz0_ + 1;
    std::vector<uint32_t> counts(size_t(nx_) * nz_ + 1, 0);
    auto each_cell = [&](const GroundTri &t, auto &&fn) {
        float x0 = t.v[0][0], x1 = x0, z0 = t.v[0][2], z1 = z0;
        for (const auto &v : t.v) { x0 = std::min(x0, v[0]); x1 = std::max(x1, v[0]); z0 = std::min(z0, v[2]); z1 = std::max(z1, v[2]); }
        for (int32_t gx = int32_t(std::floor(x0 / cell)); gx <= int32_t(std::floor(x1 / cell)); ++gx)
            for (int32_t gz = int32_t(std::floor(z0 / cell)); gz <= int32_t(std::floor(z1 / cell)); ++gz)
                fn(size_t(gx - gx0_) * nz_ + size_t(gz - gz0_));
    };
    for (const auto &t : tris) each_cell(t, [&](size_t c) { ++counts[c]; });
    cell_start_.assign(counts.size(), 0);
    for (size_t c = 1; c < counts.size(); ++c) cell_start_[c] = cell_start_[c - 1] + counts[c - 1];
    cell_items_.resize(cell_start_.back());
    std::vector<uint32_t> fill(cell_start_.begin(), cell_start_.end() - 1);
    for (uint32_t i = 0; i < tris.size(); ++i) each_cell(tris[i], [&](size_t c) { cell_items_[fill[c]++] = i; });
}

float GroundMesh::ground_height(float x, float z, const float *below) const {
    if (tris.empty()) return 0.0f;
    const int32_t gx = int32_t(std::floor(x / cell_)) - gx0_, gz = int32_t(std::floor(z / cell_)) - gz0_;
    bool found = false;
    float best = 0.0f;
    if (gx >= 0 && gz >= 0 && gx < nx_ && gz < nz_) {
        const size_t c = size_t(gx) * nz_ + size_t(gz);
        for (uint32_t k = cell_start_[c]; k < cell_start_[c + 1]; ++k) {
            const GroundTri &t = tris[cell_items_[k]];
            if (tri_inside(t, x, z) < -1e-3f) continue;
            const float y = tri_height(t, x, z);
            if (below && y > *below + 0.5f) continue;
            if (!found || y > best) { best = y; found = true; }
        }
    }
    if (found) return best;
    size_t arg = 0;
    float bi = -std::numeric_limits<float>::max();
    for (size_t i = 0; i < tris.size(); ++i) {
        const float v = tri_inside(tris[i], x, z);
        if (v > bi) { bi = v; arg = i; }
    }
    return tri_height(tris[arg], x, z);
}

// ------------------------------------------------------------------ solids
bool parse_solids(const uint8_t *data, size_t size, std::vector<SolidRecord> &out, std::string &error) {
    out.clear();
    if (size < kSolidHeader) { error = "solids member too short"; return false; }
    const uint32_t count = rd<uint32_t>(data, 0), list_len = rd<uint32_t>(data, 4);
    const size_t list_off = kSolidHeader + size_t(count) * kSolidRecord;
    const size_t tree_off = list_off + size_t(list_len) * 2;
    if (tree_off > size || (size - tree_off) % 8) { error = "solids section sizes do not match the member length"; return false; }
    out.resize(count);
    for (uint32_t i = 0; i < count; ++i) {
        const size_t o = kSolidHeader + size_t(i) * kSolidRecord;
        SolidRecord &r = out[i];
        for (int k = 0; k < 9; ++k) r.rows[k / 3][k % 3] = rd<float>(data, o + 4 * k);
        for (int k = 0; k < 3; ++k) r.centre[k] = rd<float>(data, o + 0x24 + 4 * k);
        r.surface_type = rd<uint32_t>(data, o + 0x34);
        const uint32_t tag = rd<uint32_t>(data, o + 0x38);
        const char t4[4] = {char(tag >> 24), char(tag >> 16), char(tag >> 8), char(tag)};
        float h = 0.0f;
        if (std::memcmp(t4, "BOX ", 4) == 0) {
            r.kind = SolidRecord::Box;
            for (int k = 0; k < 3; ++k) r.half_extents[k] = rd<float>(data, o + 0x60 + 4 * k);
            for (int k = 0; k < 3; ++k) h += std::fabs(r.rows[k][1]) * r.half_extents[k];
        } else if (std::memcmp(t4, "TUBE", 4) == 0) {
            r.kind = SolidRecord::Tube;
            r.radius = rd<float>(data, o + 0x60);
            r.half_length = rd<float>(data, o + 0x64);
            h = std::fabs(r.rows[2][1]) * r.half_length + r.radius;
        }
        r.bottom_y = r.centre[1] - h;
        r.top_y = r.centre[1] + h;
    }
    return true;
}

// ------------------------------------------------- optional-terrain BSP
std::vector<TerrainBspPlane> parse_terrain_bsp_planes(const uint8_t *data, size_t size) {
    std::vector<TerrainBspPlane> out;
    if (!data || size < 68) return out;
    for (uint32_t k = 0; k < 16; ++k) {
        const uint32_t tree = rd<uint32_t>(data, 4 + 4 * k);
        if (tree == 0 || size_t(tree) + 32 > size) continue;
        const uint32_t n_planes = rd<uint32_t>(data, tree + 4), n_nodes = rd<uint32_t>(data, tree + 8);
        const size_t planes = size_t(tree) + rd<uint32_t>(data, tree + 16);
        const size_t nodes = size_t(tree) + rd<uint32_t>(data, tree + 20);
        const uint32_t root = rd<uint32_t>(data, tree + 28);
        if (!n_planes || !n_nodes || planes + size_t(n_planes) * 20 > size || nodes + size_t(n_nodes) * 20 > size ||
            root >= n_nodes)
            continue;
        for (uint32_t i = 0; i < n_planes; ++i) {
            TerrainBspPlane p{};
            for (int c = 0; c < 4; ++c) p.plane[c] = rd<float>(data, planes + size_t(i) * 20 + 4 * c);
            p.slot = k + 1;
            out.push_back(p);
        }
    }
    return out;
}

// ------------------------------------------------------------ route lines
bool parse_route_line(const uint8_t *data, size_t size, RouteLineRaw &out, std::string &error) {
    out = RouteLineRaw{};
    if (size < kRouteHeader) { error = "route line shorter than its header"; return false; }
    if (rd<uint32_t>(data, 4) != kRouteHeader || rd<uint32_t>(data, 8) != kRouteNode) {
        error = "unexpected route line header/node size";
        return false;
    }
    out.lap_length = rd<float>(data, 12);
    out.primary = rd<uint32_t>(data, 28) >> 16;
    const uint32_t nodes_off = rd<uint32_t>(data, 32), record_off = rd<uint32_t>(data, 40), fixups = rd<uint32_t>(data, 44);
    if (nodes_off < kRouteHeader || (nodes_off - kRouteHeader) % 4 || nodes_off > size ||
        (nodes_off - kRouteHeader) / 4 != fixups) {
        error = "route line pointer table malformed";
        return false;
    }
    size_t node_end;
    if (record_off) {
        if (record_off < nodes_off || (record_off - nodes_off) % kRouteNode || size_t(record_off) + 20 > size) {
            error = "route line record offset malformed";
            return false;
        }
        node_end = record_off;
    } else {
        node_end = nodes_off + (size - nodes_off) / kRouteNode * kRouteNode;
        if (size - node_end != 0 && size - node_end != 16) { error = "unexpected bytes after route nodes"; return false; }
    }
    const size_t count = (node_end - nodes_off) / kRouteNode;
    out.nodes.resize(count);
    for (size_t i = 0; i < count; ++i) {
        const size_t o = nodes_off + i * kRouteNode;
        RouteNodeRaw &n = out.nodes[i];
        n.x = rd<float>(data, o);
        n.z = rd<float>(data, o + 4);
        n.dir_x = rd<float>(data, o + 8);
        n.dir_z = rd<float>(data, o + 12);
        n.segment_length = rd<float>(data, o + 24);
        n.cumulative = rd<float>(data, o + 28);
        const uint32_t nxt = rd<uint32_t>(data, o + 20);
        if (nxt >= nodes_off && nxt < node_end && (nxt - nodes_off) % kRouteNode == 0)
            n.next = int32_t((nxt - nodes_off) / kRouteNode);
    }
    std::vector<uint8_t> seen(count, 0);
    for (int32_t cur = count ? 0 : -1; cur >= 0 && !seen[size_t(cur)];) {
        seen[size_t(cur)] = 1;
        out.main_order.push_back(uint32_t(cur));
        const int32_t nxt = out.nodes[size_t(cur)].next;
        if (nxt == 0) { out.closed = true; break; }
        cur = nxt;
    }
    return true;
}

// -------------------------------------------------------- key/value tables
const std::string *KeyValueSection::find(std::string_view key) const {
    for (const auto &kv : pairs)
        if (kv.first == key) return &kv.second;
    return nullptr;
}

bool parse_key_value_table(const uint8_t *data, size_t size, std::vector<KeyValueSection> &out,
                           std::string &error) {
    out.clear();
    if (size < 16) { error = "key/value table too short"; return false; }
    const bool v6 = rd<uint32_t>(data, 12) == 0x40A0E4u || (data[16] >= 32 && data[16] < 127);
    auto str = [&](uint32_t off, bool obfuscated) {
        if (off == 0 || off >= size) return std::string();
        size_t end = off;
        while (end < size && data[end]) ++end;
        std::string s(reinterpret_cast<const char *>(data + off), end - off);
        if (obfuscated && !s.empty() && (uint8_t(s[0]) & 0x80))
            for (auto &c : s) c = char(uint8_t(c) ^ 0xA5);
        return s;
    };
    const uint32_t count = rd<uint32_t>(data, 4);
    const size_t base = v6 ? 12 : 16, stride = v6 ? 0x50 : 28;
    if (base + size_t(count) * stride > size) { error = "truncated key/value section table"; return false; }
    out.resize(count);
    for (uint32_t i = 0; i < count; ++i) {
        const size_t so = base + size_t(i) * stride;
        KeyValueSection &sec = out[i];
        uint32_t npairs, pairs_off;
        if (v6) {
            sec.name = str(uint32_t(so + 4), true);
            npairs = rd<uint32_t>(data, so + 0x24);
            pairs_off = rd<uint32_t>(data, so + 0x28);
        } else {
            sec.name = str(rd<uint32_t>(data, so + 4), false);
            sec.parent = str(rd<uint32_t>(data, so + 8), false);
            npairs = rd<uint32_t>(data, so + 12);
            pairs_off = rd<uint32_t>(data, so + 16);
        }
        if (size_t(pairs_off) + size_t(npairs) * 8 > size) { error = "truncated key/value pair table"; return false; }
        sec.pairs.reserve(npairs);
        for (uint32_t p = 0; p < npairs; ++p) {
            const size_t po = pairs_off + size_t(p) * 8;
            sec.pairs.emplace_back(str(rd<uint32_t>(data, po), v6), str(rd<uint32_t>(data, po + 4), v6));
        }
    }
    return true;
}

bool decode_frame64(std::string_view text, std::array<float, 12> &out) {
    static constexpr std::string_view kAlphabet =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,.";
    if (text.size() != 64) return false;
    uint8_t bytes[48] = {};
    // 64 symbols x 6 bits = 384 bits, most-significant first.
    for (size_t i = 0; i < 64; ++i) {
        const size_t v = kAlphabet.find(text[i]);
        if (v == std::string_view::npos) return false;
        for (int b = 5; b >= 0; --b) {
            const size_t bit = i * 6 + size_t(5 - b);
            if ((v >> b) & 1u) bytes[bit / 8] |= uint8_t(0x80u >> (bit % 8));
        }
    }
    std::memcpy(out.data(), bytes, 48);
    return true;
}

}  // namespace eod::cooker
