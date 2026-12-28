// Open World stitcher (pure C++20):
//   world_layout.json + cooked retail tracks + retail disc (for AFTON sky dome)
//   -> EOD_OPEN_WORLD.eodmap (32-bit BVH collision + spawns)
//   -> OPEN_WORLD-world-9.eodtrack (100% retail textures, 3D highway kit, AFTON sky dome)
//
// Features:
//  - Rigid yaw-only placement (Ry(yaw) + translation) of all 14 retail tracks
//  - Non-destructive CutoutVolume barrier/wall stripping at all 4 Homebase exits + 13 portals
//  - Widened 28 m Central Ring Highway + 24 m S-curve Hermite connectors
//  - Watertight 2.2 m double-sided collision barrier walls with automatic T-junction & portal cutouts
//  - Retail concrete parapets, 1.8 m bridge fascia/girders, and bridge undersides
//  - Dynamically discovered & canonicalized retail 3D W-beam guardrails, overpass pillars,
//    highway light poles, and lit highway exit signs
//  - Scaled retail AFTON.TRK sky dome (100% retail sky textures, zero custom textures)
#include "open_world.h"

#include "../../src/cooker/retail_formats.h"
#include "../../src/core/track_world.h"
#include "../../src/custom_map_collision.h"
#include "../../src/open_world_road_graph.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"
#include "eodmap_compiler.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace nk {
namespace {
using Json = nlohmann::json;
namespace fs = std::filesystem;
namespace A = eod::assets;
using V3 = std::array<float, 3>;

constexpr double kPi = 3.14159265358979323846;
constexpr float kRingWidthM = 28.0f;
constexpr float kConnectorWidthM = 24.0f;
constexpr float kWallHeightM = 2.2f;
constexpr float kParapetHeightM = 1.15f;
constexpr float kParapetWidthM = 0.55f;
constexpr float kFasciaDepthM = 1.8f;
constexpr float kPillarSpacingM = 70.0f;
constexpr float kLampSpacingM = 65.0f;
constexpr float kSkyScale = 36.0f;
constexpr float kSkyYOffset = -400.0f;

std::string lower_str(std::string_view s) {
    std::string out(s);
    for (char& c : out) c = char(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

bool contains_ci(std::string_view hay, std::string_view needle) {
    return lower_str(hay).find(lower_str(needle)) != std::string::npos;
}

V3 sub(const V3& a, const V3& b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
V3 add(const V3& a, const V3& b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2]}; }
V3 mul(const V3& a, float s) { return {a[0] * s, a[1] * s, a[2] * s}; }
V3 cross(const V3& a, const V3& b) {
    return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}
float dot(const V3& a, const V3& b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
V3 norm(const V3& a) {
    const float l = std::sqrt(dot(a, a));
    return l > 1e-8f ? mul(a, 1.0f / l) : V3{0, 1, 0};
}
int8_t pack_n(float v) { return int8_t(std::clamp(int(std::lround(v * 127.0f)), -127, 127)); }

uint64_t fnv1a64(const void* data, size_t n) {
    uint64_t h = 14695981039346656037ULL;
    const auto* p = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

struct Mesh {
    std::vector<float> pos, col;
    std::vector<uint32_t> idx;
    std::vector<uint8_t> surf;  // 1 retail SCOL surface ID per triangle
    void tri(const V3& a, const V3& b, const V3& c, const V3& color, uint8_t surface = 6) {
        const uint32_t base = uint32_t(pos.size() / 3);
        for (const V3* p : {&a, &b, &c}) {
            pos.insert(pos.end(), p->begin(), p->end());
            col.insert(col.end(), color.begin(), color.end());
        }
        idx.insert(idx.end(), {base, base + 1, base + 2});
        surf.push_back(surface);
    }
    void quad(const V3& a, const V3& b, const V3& c, const V3& d, const V3& color, uint8_t surface = 6) {
        tri(a, b, c, color, surface);
        tri(a, c, d, color, surface);
    }
    void double_quad(const V3& a, const V3& b, const V3& c, const V3& d, const V3& color, uint8_t surface = 6) {
        quad(a, b, c, d, color, surface);
        quad(a, d, c, b, color, surface);
    }
};

struct Place {
    double c = 1, s = 0;
    V3 t{};
    V3 point(const float* p) const {
        return {float(c * p[0] + s * p[2] + t[0]), float(p[1] + t[1]), float(-s * p[0] + c * p[2] + t[2])};
    }
    V3 dir(const float* p) const { return {float(c * p[0] + s * p[2]), p[1], float(-s * p[0] + c * p[2])}; }
};

Place make_place(double yaw_deg, const Json& t) {
    Place p;
    p.c = std::cos(yaw_deg * kPi / 180.0);
    p.s = std::sin(yaw_deg * kPi / 180.0);
    p.t = {t[0].get<float>(), t[1].get<float>(), t[2].get<float>()};
    return p;
}

struct Cutout {
    double cx, cy, cz, hx, hy, hz, c, s;
    bool contains(const V3& p, double lateral_limit = 1e9) const {
        const double dx = p[0] - cx, dy = p[1] - cy, dz = p[2] - cz;
        const double lx = c * dx - s * dz, lz = s * dx + c * dz;
        return std::abs(lx) <= std::min(hx, lateral_limit) && std::abs(dy) <= hy && std::abs(lz) <= hz;
    }
};

V3 surface_color(uint32_t surface, const V3& n) {
    static const V3 palette[] = {{.42f, .42f, .44f}, {.30f, .48f, .22f}, {.55f, .42f, .27f}, {.60f, .58f, .50f},
                                 {.26f, .26f, .28f}, {.36f, .36f, .22f}, {.36f, .40f, .22f}, {.40f, .44f, .52f}};
    V3 c = palette[surface % 8];
    const float shade = 0.62f + 0.38f * std::abs(n[1]);
    return {c[0] * shade, c[1] * shade, c[2] * shade};
}

// Column-major 4x4 (m[c*4+r]) = P * M, P = Ry(yaw) then translate.
void place_matrix(const Place& p, const float* m, float* out) {
    for (int c = 0; c < 4; ++c) {
        const float x = m[c * 4], y = m[c * 4 + 1], z = m[c * 4 + 2];
        out[c * 4] = float(p.c * x + p.s * z);
        out[c * 4 + 1] = y;
        out[c * 4 + 2] = float(-p.s * x + p.c * z);
        out[c * 4 + 3] = m[c * 4 + 3];
    }
    out[12] += p.t[0], out[13] += p.t[1], out[14] += p.t[2];
}

void compose_col_major(const V3& pos, float yaw_deg, const V3& scale, float out[16]) {
    const double h = yaw_deg * kPi / 180.0;
    const float ch = float(std::cos(h)), sh = float(std::sin(h));
    // Matches eod::core::compose_transform(pos, {yaw_deg, 0, 0}, scale)
    std::memset(out, 0, 16 * sizeof(float));
    out[0] = ch * scale[0];   out[2] = -sh * scale[0];
    out[5] = scale[1];
    out[8] = sh * scale[2];   out[10] = ch * scale[2];
    out[12] = pos[0]; out[13] = pos[1]; out[14] = pos[2]; out[15] = 1.0f;
}

A::Aabb world_aabb(const A::Aabb& local, const float* m) {
    A::Aabb o{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};
    for (int k = 0; k < 8; ++k) {
        const float c[3] = {(k & 1) ? local.max[0] : local.min[0], (k & 2) ? local.max[1] : local.min[1],
                            (k & 4) ? local.max[2] : local.min[2]};
        for (int i = 0; i < 3; ++i) {
            const float w = c[0] * m[i] + c[1] * m[4 + i] + c[2] * m[8 + i] + m[12 + i];
            o.min[i] = std::min(o.min[i], w), o.max[i] = std::max(o.max[i], w);
        }
    }
    return o;
}

struct Station {
    V3 pos, tan, right;
    float arc = 0.0f;
    float width = 24.0f;
    float bank_deg = 0.0f;
};

struct HighwayRibbon {
    std::string name;
    std::string material = "tarmac_hwy";  // tarmac_hwy | tarmac_rural | dirt | concrete
    std::string guardrail = "auto";       // none | w_beam | jersey | auto
    float shoulder_width = 5.0f;
    bool is_ring = false;
    bool is_highway = false;
    float width = 24.0f;
    std::vector<Station> stations;
};

struct Opening {
    float x, z, radius;
};

bool in_opening(const V3& p, const std::vector<Opening>& openings) {
    for (const auto& op : openings) {
        const float dx = p[0] - op.x, dz = p[2] - op.z;
        if (dx * dx + dz * dz <= op.radius * op.radius) return true;
    }
    return false;
}

HighwayRibbon build_catmull_rom_ribbon(const Json& h) {
    HighwayRibbon r;
    r.name = h.value("name", "highway");
    r.material = h.value("material", "tarmac_hwy");
    r.guardrail = h.value("guardrail", "auto");
    r.shoulder_width = h.value("shoulder_width", 5.0f);
    r.is_ring = h.value("closed", false);
    r.is_highway = true;
    struct CP { V3 pos; float w; float bank; };
    std::vector<CP> cps;
    for (const Json& pt : h["points"]) {
        cps.push_back({{pt["pos"][0].get<float>(), pt["pos"][1].get<float>(), pt["pos"][2].get<float>()},
                       pt.value("width", 28.0f), pt.value("bank_deg", 0.0f)});
    }
    if (cps.size() < 2) return r;
    r.width = cps[0].w;

    auto cr = [](float p0, float p1, float p2, float p3, float t) {
        const float t2 = t * t, t3 = t2 * t;
        return 0.5f * ((2.0f * p1) + (-p0 + p2) * t + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 +
                       (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
    };

    std::vector<CP> dense;
    if (r.is_ring) {
        const size_t n = cps.size();
        for (size_t i = 0; i < n; ++i) {
            const CP &p0 = cps[(i + n - 1) % n], &p1 = cps[i], &p2 = cps[(i + 1) % n], &p3 = cps[(i + 2) % n];
            const float seg_len = std::hypot(p2.pos[0] - p1.pos[0], p2.pos[2] - p1.pos[2]);
            const int sub = std::max(8, int(seg_len / 5.0f));
            for (int k = 0; k < sub; ++k) {
                const float t = float(k) / float(sub);
                dense.push_back({{cr(p0.pos[0], p1.pos[0], p2.pos[0], p3.pos[0], t),
                                  cr(p0.pos[1], p1.pos[1], p2.pos[1], p3.pos[1], t),
                                  cr(p0.pos[2], p1.pos[2], p2.pos[2], p3.pos[2], t)},
                                 p1.w + (p2.w - p1.w) * t,
                                 p1.bank + (p2.bank - p1.bank) * t});
            }
        }
        dense.push_back(dense.front());
    } else {
        std::vector<CP> ext;
        ext.reserve(cps.size() + 2);
        ext.push_back(cps.front());
        ext.insert(ext.end(), cps.begin(), cps.end());
        ext.push_back(cps.back());
        for (size_t i = 1; i + 2 < ext.size(); ++i) {
            const CP &p0 = ext[i - 1], &p1 = ext[i], &p2 = ext[i + 1], &p3 = ext[i + 2];
            const float seg_len = std::hypot(p2.pos[0] - p1.pos[0], p2.pos[2] - p1.pos[2]);
            const int sub = std::max(8, int(seg_len / 5.0f));
            for (int k = 0; k < sub; ++k) {
                const float t = float(k) / float(sub);
                dense.push_back({{cr(p0.pos[0], p1.pos[0], p2.pos[0], p3.pos[0], t),
                                  cr(p0.pos[1], p1.pos[1], p2.pos[1], p3.pos[1], t),
                                  cr(p0.pos[2], p1.pos[2], p2.pos[2], p3.pos[2], t)},
                                 p1.w + (p2.w - p1.w) * t,
                                 p1.bank + (p2.bank - p1.bank) * t});
            }
        }
        dense.push_back(cps.back());
        // Add 4 m overlap skirts at both ends so portal/interchange seams never gap
        if (dense.size() >= 2) {
            const V3 t0 = norm({dense[1].pos[0] - dense[0].pos[0], 0.0f, dense[1].pos[2] - dense[0].pos[2]});
            const V3 t1 = norm({dense.back().pos[0] - dense[dense.size() - 2].pos[0], 0.0f,
                                dense.back().pos[2] - dense[dense.size() - 2].pos[2]});
            CP pre{{dense.front().pos[0] - t0[0] * 4.0f, dense.front().pos[1], dense.front().pos[2] - t0[2] * 4.0f},
                   dense.front().w, dense.front().bank};
            CP post{{dense.back().pos[0] + t1[0] * 4.0f, dense.back().pos[1], dense.back().pos[2] + t1[2] * 4.0f},
                    dense.back().w, dense.back().bank};
            dense.insert(dense.begin(), pre);
            dense.push_back(post);
        }
    }

    float arc = 0.0f;
    r.stations.reserve(dense.size());
    for (size_t i = 0; i < dense.size(); ++i) {
        if (i > 0) arc += std::hypot(dense[i].pos[0] - dense[i - 1].pos[0], dense[i].pos[2] - dense[i - 1].pos[2]);
        V3 tan;
        if (i == 0) tan = norm({dense[1].pos[0] - dense[0].pos[0], 0.0f, dense[1].pos[2] - dense[0].pos[2]});
        else if (i + 1 == dense.size())
            tan = norm({dense[i].pos[0] - dense[i - 1].pos[0], 0.0f, dense[i].pos[2] - dense[i - 1].pos[2]});
        else
            tan = norm({dense[i + 1].pos[0] - dense[i - 1].pos[0], 0.0f, dense[i + 1].pos[2] - dense[i - 1].pos[2]});
        const V3 right{tan[2], 0.0f, -tan[0]};
        r.stations.push_back({dense[i].pos, tan, right, arc, dense[i].w, dense[i].bank});
    }
    return r;
}

HighwayRibbon build_connector_ribbon(const Json& c) {
    HighwayRibbon r;
    r.name = c.value("name", "connector");
    r.material = c.value("material", "tarmac_rural");
    r.guardrail = c.value("guardrail", "auto");
    r.shoulder_width = c.value("shoulder_width", 5.0f);
    r.is_ring = false;
    r.width = c.value("width", kConnectorWidthM);
    const V3 p0{c["start_pos"][0].get<float>(), c["start_pos"][1].get<float>(), c["start_pos"][2].get<float>()};
    const V3 p1{c["end_pos"][0].get<float>(), c["end_pos"][1].get<float>(), c["end_pos"][2].get<float>()};
    const V3 t0 = norm({c["start_tangent"][0].get<float>(), 0.0f, c["start_tangent"][2].get<float>()});
    const V3 t1 = norm({c["end_tangent"][0].get<float>(), 0.0f, c["end_tangent"][2].get<float>()});
    const float skirt = c.value("overlap_skirt_m", 3.0f);
    const float s_lat = c.value("s_curve_lateral_m", 0.0f);
    const float len = std::hypot(p1[0] - p0[0], p1[2] - p0[2]);
    const int steps = std::max(16, int(len / 5.0f));
    const V3 chord_right = norm({t0[2], 0.0f, -t0[0]});

    auto eval_pt = [&](float u) -> V3 {
        const float u2 = u * u, u3 = u2 * u;
        const float h00 = 2 * u3 - 3 * u2 + 1, h10 = u3 - 2 * u2 + u, h01 = -2 * u3 + 3 * u2, h11 = u3 - u2;
        V3 p;
        for (int k = 0; k < 3; ++k) p[k] = h00 * p0[k] + h10 * len * t0[k] + h01 * p1[k] + h11 * len * t1[k];
        if (std::abs(s_lat) > 1e-4f) {
            // Smooth zero-endpoint-slope S-curve lateral displacement: sin(2*pi*u) * sin(pi*u)^2
            const float env = std::sin(float(kPi) * u);
            const float lat = s_lat * std::sin(float(2.0 * kPi) * u) * env * env;
            p[0] += chord_right[0] * lat;
            p[2] += chord_right[2] * lat;
        }
        return p;
    };

    std::vector<V3> pts;
    pts.reserve(steps + 3);
    pts.push_back({p0[0] - t0[0] * skirt, p0[1], p0[2] - t0[2] * skirt});
    for (int i = 0; i <= steps; ++i) pts.push_back(eval_pt(float(i) / float(steps)));
    pts.push_back({p1[0] + t1[0] * skirt, p1[1], p1[2] + t1[2] * skirt});

    float arc = 0.0f;
    r.stations.reserve(pts.size());
    for (size_t i = 0; i < pts.size(); ++i) {
        if (i > 0) arc += std::hypot(pts[i][0] - pts[i - 1][0], pts[i][2] - pts[i - 1][2]);
        V3 tan;
        if (i == 0) tan = t0;
        else if (i + 1 == pts.size()) tan = t1;
        else tan = norm({pts[i + 1][0] - pts[i - 1][0], 0.0f, pts[i + 1][2] - pts[i - 1][2]});
        const V3 right{tan[2], 0.0f, -tan[0]};
        r.stations.push_back({pts[i], tan, right, arc, r.width});
    }
    return r;
}

HighwayRibbon build_ring_ribbon(double radius, float y) {
    HighwayRibbon r;
    r.name = "CENTRAL_RING_HIGHWAY";
    r.is_ring = true;
    r.is_highway = true;
    r.width = kRingWidthM;
    const int segs = 720;
    float arc = 0.0f;
    r.stations.reserve(segs + 1);
    for (int i = 0; i <= segs; ++i) {
        const double a = 2.0 * kPi * i / segs;
        const V3 pos{float(radius * std::sin(a)), y, float(radius * std::cos(a))};
        const V3 tan{float(std::cos(a)), 0.0f, float(-std::sin(a))};
        const V3 right{tan[2], 0.0f, -tan[0]};
        if (i > 0) arc += float(2.0 * kPi * radius / segs);
        r.stations.push_back({pos, tan, right, arc, r.width});
    }
    return r;
}

// ---- Textured world builder -----------------------------------------------------------------------
struct Out {
    std::vector<char> strings{'\0'};
    std::unordered_map<std::string, uint32_t> str_map;
    std::vector<A::Vertex> vertices;
    std::vector<uint32_t> indices;
    std::vector<A::MeshPart> parts;
    std::vector<A::Model> models;
    std::vector<A::Material> materials;
    std::vector<A::TextureDesc> textures;
    std::vector<uint8_t> texels;
    std::vector<float> matrices, positions, rot, scales;
    std::vector<A::Aabb> aabbs;
    std::vector<uint32_t> model_ids, masks, group_ids;
    std::vector<A::ObjectCold> cold;
    std::vector<A::CompoundGroup> groups;
    std::vector<uint32_t> group_members;
    std::vector<A::RouteLine> route_lines;
    std::vector<A::RouteNode> route_nodes;
    std::vector<std::vector<uint32_t>> route_adj;  // adjacency list per node, flattened into RouteLinks at write time

    uint32_t add_string(std::string_view s) {
        if (s.empty()) return 0;
        auto it = str_map.find(std::string(s));
        if (it != str_map.end()) return it->second;
        const uint32_t at = uint32_t(strings.size());
        strings.insert(strings.end(), s.begin(), s.end());
        strings.push_back('\0');
        str_map.emplace(std::string(s), at);
        return at;
    }

    std::string_view str_at(uint32_t off) const {
        if (off >= strings.size()) return {};
        return std::string_view(strings.data() + off);
    }

    void add_instance(uint32_t model_id, const std::string& name, const V3& pos, float yaw_deg, const V3& scale) {
        float m[16];
        compose_col_major(pos, yaw_deg, scale, m);
        matrices.insert(matrices.end(), m, m + 16);
        positions.insert(positions.end(), pos.begin(), pos.end());
        rot.insert(rot.end(), {yaw_deg, 0.0f, 0.0f});
        scales.insert(scales.end(), scale.begin(), scale.end());
        model_ids.push_back(model_id);
        aabbs.push_back(world_aabb(models[model_id].local_bounds, m));
        masks.push_back(0xFFFFFFFFu);
        group_ids.push_back(A::kInvalid);
        A::ObjectCold c{};
        c.name = add_string(name);
        c.obj_id = add_string(name);
        c.record_offset = c.model_offset = A::kInvalid;
        c.lod_level = -1;
        c.cond_mode = -1;
        cold.push_back(c);
    }
};

struct Builder {
    struct Sec { A::Section id; uint32_t stride; uint64_t count; const void* data; };
    std::vector<Sec> secs;
    template <class T> void add(A::Section id, const std::vector<T>& v) { secs.push_back({id, sizeof(T), v.size(), v.data()}); }
    bool write(const fs::path& path, std::string_view name) const {
        const uint64_t header_bytes = A::align_up(sizeof(A::FileHeader) + secs.size() * sizeof(A::SectionEntry));
        uint64_t cursor = header_bytes;
        std::vector<A::SectionEntry> table;
        for (const auto& s : secs) {
            table.push_back({s.id, s.stride, cursor, s.count});
            cursor = A::align_up(cursor + s.count * s.stride);
        }
        std::vector<uint8_t> out(cursor, 0);
        A::FileHeader h{};
        std::memcpy(h.magic, A::kFileMagic, 8);
        h.schema_version = A::kAssetSchemaVersion;
        h.kind = A::FileKind::Track;
        h.section_count = uint32_t(secs.size());
        h.header_bytes = uint32_t(header_bytes);
        h.file_bytes = cursor;
        std::memcpy(h.name, name.data(), std::min(name.size(), sizeof(h.name) - 1));
        std::memcpy(out.data(), &h, sizeof h);
        std::memcpy(out.data() + sizeof h, table.data(), table.size() * sizeof(A::SectionEntry));
        for (size_t i = 0; i < secs.size(); ++i)
            if (secs[i].count) std::memcpy(out.data() + table[i].offset, secs[i].data, secs[i].count * secs[i].stride);
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
        const fs::path tmp = path.string() + ".part";
        {
            std::ofstream f(tmp, std::ios::binary);
            f.write(reinterpret_cast<const char*>(out.data()), std::streamsize(out.size()));
            if (!f) return false;
        }
        fs::rename(tmp, path, ec);
        return !ec;
    }
};

struct MeshPartBuilder {
    std::vector<A::Vertex> verts;
    std::vector<uint32_t> idxs;
    A::Aabb bounds{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};

    void add_quad(const V3& a, const V3& b, const V3& c, const V3& d,
                  const std::array<float, 2>& uva, const std::array<float, 2>& uvb,
                  const std::array<float, 2>& uvc, const std::array<float, 2>& uvd,
                  uint8_t shade = 0x80) {
        const V3 n = norm(cross(sub(b, a), sub(c, a)));
        const int8_t nx = pack_n(n[0]), ny = pack_n(n[1]), nz = pack_n(n[2]);
        const uint32_t base = uint32_t(verts.size());
        const V3 pts[4] = {a, b, c, d};
        const std::array<float, 2> uvs[4] = {uva, uvb, uvc, uvd};
        for (int i = 0; i < 4; ++i) {
            A::Vertex v{};
            v.p[0] = pts[i][0]; v.p[1] = pts[i][1]; v.p[2] = pts[i][2];
            v.uv[0] = uvs[i][0]; v.uv[1] = uvs[i][1];
            v.n[0] = nx; v.n[1] = ny; v.n[2] = nz; v.n[3] = 1;
            v.c[0] = v.c[1] = v.c[2] = shade; v.c[3] = 0x80;
            verts.push_back(v);
            for (int k = 0; k < 3; ++k) {
                bounds.min[k] = std::min(bounds.min[k], pts[i][k]);
                bounds.max[k] = std::max(bounds.max[k], pts[i][k]);
            }
        }
        idxs.insert(idxs.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
    }
};

uint32_t commit_static_model(Out& o, const std::string& name, const std::string& category,
                             const std::vector<std::pair<uint32_t, MeshPartBuilder>>& parts_in) {
    A::Model m{};
    m.name = o.add_string(name);
    m.category = o.add_string(category);
    m.first_part = uint32_t(o.parts.size());
    A::Aabb all{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};
    uint32_t tris = 0;
    for (const auto& [mat_id, pb] : parts_in) {
        if (pb.idxs.empty()) continue;
        const uint32_t vbase = uint32_t(o.vertices.size());
        const uint32_t ibase = uint32_t(o.indices.size());
        o.vertices.insert(o.vertices.end(), pb.verts.begin(), pb.verts.end());
        o.indices.insert(o.indices.end(), pb.idxs.begin(), pb.idxs.end());
        A::MeshPart p{};
        p.first_index = ibase;
        p.index_count = uint32_t(pb.idxs.size());
        p.base_vertex = vbase;
        p.vertex_count = uint32_t(pb.verts.size());
        p.material = mat_id;
        p.reserved = 1;
        o.parts.push_back(p);
        tris += p.index_count / 3;
        for (int k = 0; k < 3; ++k) {
            all.min[k] = std::min(all.min[k], pb.bounds.min[k]);
            all.max[k] = std::max(all.max[k], pb.bounds.max[k]);
        }
    }
    m.part_count = uint32_t(o.parts.size()) - m.first_part;
    m.first_blend_part = m.first_part + m.part_count;
    m.tri_count = tris;
    m.local_bounds = all;
    m.radius = 20000.0f;
    const uint32_t mid = uint32_t(o.models.size());
    o.models.push_back(m);
    return mid;
}

uint32_t pick_material(const Out& o, const std::vector<std::string>& patterns, uint32_t fallback = 0) {
    for (const std::string& pat : patterns) {
        for (uint32_t i = 0; i < o.materials.size(); ++i) {
            if (o.materials[i].alpha == A::AlphaKind::Opaque && contains_ci(o.str_at(o.materials[i].name), pat))
                return i;
        }
    }
    for (const std::string& pat : patterns) {
        for (uint32_t i = 0; i < o.materials.size(); ++i) {
            if (contains_ci(o.str_at(o.materials[i].name), pat)) return i;
        }
    }
    return fallback;
}

// Canonicalize a retail 3D model: shift bottom-center to (0,0,0), align long XZ axis to +Z (or +X if align_x).
struct KitAsset {
    uint32_t model_id = A::kInvalid;
    float sx = 0, sy = 0, sz = 0;
    std::string source_name;
};

KitAsset canonicalize_retail_model(Out& o, uint32_t src_mid, const std::string& new_name, bool align_x) {
    KitAsset ka;
    const A::Model src = o.models[src_mid];
    if (src.part_count == 0) return ka;

    // Collect all vertices to compute bounding box and horizontal principal axis.
    std::vector<V3> all_pts;
    for (uint32_t pi = 0; pi < src.part_count; ++pi) {
        const A::MeshPart& p = o.parts[src.first_part + pi];
        for (uint32_t vi = 0; vi < p.vertex_count; ++vi) {
            const auto& v = o.vertices[p.base_vertex + vi];
            all_pts.push_back({v.p[0], v.p[1], v.p[2]});
        }
    }
    if (all_pts.empty()) return ka;

    // Mean XZ for 2D PCA
    double mx = 0, mz = 0, miny = 1e30;
    for (const auto& p : all_pts) { mx += p[0]; mz += p[2]; miny = std::min<double>(miny, p[1]); }
    mx /= all_pts.size(); mz /= all_pts.size();
    double cxx = 0, cxz = 0, czz = 0;
    for (const auto& p : all_pts) {
        const double dx = p[0] - mx, dz = p[2] - mz;
        cxx += dx * dx; cxz += dx * dz; czz += dz * dz;
    }
    // Angle of principal eigenvector in XZ plane
    const double theta = 0.5 * std::atan2(2.0 * cxz, cxx - czz);
    // Rotate so principal axis aligns to +Z (pi/2) or +X (0)
    const double target = align_x ? 0.0 : (kPi * 0.5);
    const double rot = target - theta;
    const float cr = float(std::cos(rot)), sr = float(std::sin(rot));

    auto rot_xz = [&](float x, float z) -> std::pair<float, float> {
        return {cr * x - sr * z, sr * x + cr * z};
    };

    A::Aabb bb{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};
    for (const auto& p : all_pts) {
        auto [rx, rz] = rot_xz(float(p[0] - mx), float(p[2] - mz));
        const float ry = float(p[1] - miny);
        bb.min[0] = std::min(bb.min[0], rx); bb.max[0] = std::max(bb.max[0], rx);
        bb.min[1] = std::min(bb.min[1], ry); bb.max[1] = std::max(bb.max[1], ry);
        bb.min[2] = std::min(bb.min[2], rz); bb.max[2] = std::max(bb.max[2], rz);
    }
    const float cx = 0.5f * (bb.min[0] + bb.max[0]);
    const float cz = 0.5f * (bb.min[2] + bb.max[2]);
    bb.min[0] -= cx; bb.max[0] -= cx;
    bb.min[2] -= cz; bb.max[2] -= cz;

    A::Model nm{};
    nm.name = o.add_string(new_name);
    nm.category = o.add_string("OpenWorldHighwayKit");
    nm.first_part = uint32_t(o.parts.size());
    uint32_t opaque_count = 0;

    // Copy opaque/cutout parts first, then blend parts
    std::vector<uint32_t> part_order;
    for (uint32_t pi = 0; pi < src.part_count; ++pi) {
        const auto& p = o.parts[src.first_part + pi];
        if (o.materials[p.material].alpha != A::AlphaKind::Blend) part_order.push_back(pi);
    }
    opaque_count = uint32_t(part_order.size());
    for (uint32_t pi = 0; pi < src.part_count; ++pi) {
        const auto& p = o.parts[src.first_part + pi];
        if (o.materials[p.material].alpha == A::AlphaKind::Blend) part_order.push_back(pi);
    }

    uint32_t tris = 0;
    for (uint32_t pi : part_order) {
        const A::MeshPart sp = o.parts[src.first_part + pi];
        const uint32_t vbase = uint32_t(o.vertices.size());
        const uint32_t ibase = uint32_t(o.indices.size());
        for (uint32_t vi = 0; vi < sp.vertex_count; ++vi) {
            A::Vertex v = o.vertices[sp.base_vertex + vi];
            auto [rx, rz] = rot_xz(float(v.p[0] - mx), float(v.p[2] - mz));
            v.p[0] = rx - cx;
            v.p[1] = float(v.p[1] - miny);
            v.p[2] = rz - cz;
            auto [nx, nz] = rot_xz(v.n[0] / 127.0f, v.n[2] / 127.0f);
            v.n[0] = pack_n(nx); v.n[2] = pack_n(nz);
            o.vertices.push_back(v);
        }
        for (uint32_t ii = 0; ii < sp.index_count; ++ii) o.indices.push_back(o.indices[sp.first_index + ii]);
        A::MeshPart np = sp;
        np.first_index = ibase;
        np.base_vertex = vbase;
        o.parts.push_back(np);
        tris += np.index_count / 3;
    }
    nm.part_count = uint32_t(o.parts.size()) - nm.first_part;
    nm.first_blend_part = nm.first_part + opaque_count;
    nm.tri_count = tris;
    nm.local_bounds = bb;
    nm.radius = std::sqrt(bb.max[0]*bb.max[0] + bb.max[1]*bb.max[1] + bb.max[2]*bb.max[2]);
    ka.model_id = uint32_t(o.models.size());
    ka.sx = bb.max[0] - bb.min[0];
    ka.sy = bb.max[1] - bb.min[1];
    ka.sz = bb.max[2] - bb.min[2];
    ka.source_name = std::string(o.str_at(src.name));
    o.models.push_back(nm);
    return ka;
}

uint32_t find_retail_model(const Out& o, const std::vector<std::string>& tex_pats,
                           float min_h, float max_h, float min_span, float max_span, uint32_t max_tris,
                           float min_thickness = 0.0f) {
    uint32_t best = A::kInvalid;
    float best_score = -1e30f;
    for (uint32_t mi = 0; mi < o.models.size(); ++mi) {
        const A::Model& m = o.models[mi];
        if (m.part_count == 0 || m.tri_count == 0 || m.tri_count > max_tris) continue;
        const float dx = m.local_bounds.max[0] - m.local_bounds.min[0];
        const float dy = m.local_bounds.max[1] - m.local_bounds.min[1];
        const float dz = m.local_bounds.max[2] - m.local_bounds.min[2];
        const float span = std::max(dx, dz);
        const float thick = std::min(dx, dz);
        if (dy < min_h || dy > max_h || span < min_span || span > max_span || thick < min_thickness) continue;
        int match_rank = -1;
        for (uint32_t pi = 0; pi < m.part_count; ++pi) {
            const std::string_view mname = o.str_at(o.materials[o.parts[m.first_part + pi].material].name);
            for (size_t r = 0; r < tex_pats.size(); ++r) {
                if (contains_ci(mname, tex_pats[r])) {
                    if (match_rank < 0 || int(r) < match_rank) match_rank = int(r);
                }
            }
        }
        if (match_rank < 0) continue;
        const float score = -float(match_rank) * 100.0f - float(m.part_count) * 2.0f + std::min(float(m.tri_count), 120.0f) * 0.1f;
        if (score > best_score) { best_score = score; best = mi; }
    }
    return best;
}

// Decode AFTON.TRK's retail Sky leaf + its retail .tex textures directly into `o`.
uint32_t append_afton_sky_dome(Out& o, const fs::path& disc_root) {
    const fs::path afton_trk = disc_root / "DATA" / "TRACKS" / "AFTON.TRK";
    std::error_code ec;
    if (!fs::is_regular_file(afton_trk, ec)) {
        std::fprintf(stderr, "[open-world] WARNING: AFTON.TRK not found at %s; skipping sky dome\n",
                     afton_trk.string().c_str());
        return 0;
    }
    eod::cooker::Archive arc;
    std::string err;
    if (!arc.open(afton_trk, err, false)) {
        std::fprintf(stderr, "[open-world] WARNING: cannot open AFTON.TRK: %s\n", err.c_str());
        return 0;
    }
    const auto* graf = arc.find("track.grf");
    if (!graf) return 0;
    eod::cooker::DecodedScene scene;
    if (!eod::cooker::parse_scene_graph(arc.member_ptr(*graf), graf->size, scene, err, false)) {
        std::fprintf(stderr, "[open-world] WARNING: parse AFTON track.grf failed: %s\n", err.c_str());
        return 0;
    }
    const eod::cooker::DecodedModel* sky_model = nullptr;
    for (const auto& leaf : scene.leaves) {
        if (leaf.subtype_name == "Sky" && leaf.model_offset) {
            for (const auto& um : scene.unique_models) {
                if (um.model_offset == leaf.model_offset) { sky_model = &um; break; }
            }
            if (sky_model) break;
        }
    }
    if (!sky_model || sky_model->parts.empty()) {
        std::fprintf(stderr, "[open-world] WARNING: no Sky leaf found in AFTON.TRK\n");
        return 0;
    }

    // Decode each referenced retail sky texture from AFTON.TRK and append to `o`.
    std::unordered_map<std::string, uint32_t> sky_mat_map;
    auto get_sky_mat = [&](const std::string& tex_name) -> uint32_t {
        const std::string key = lower_str(tex_name);
        if (auto it = sky_mat_map.find(key); it != sky_mat_map.end()) return it->second;
        const auto* te = arc.find(tex_name);
        uint32_t tex_idx = A::kInvalid;
        A::AlphaKind alpha = A::AlphaKind::Opaque;
        if (te) {
            eod::cooker::DecodedTexture dt;
            std::string terr;
            if (eod::cooker::decode_texture(arc.member_ptr(*te), te->size, dt, terr, true)) {
                if (dt.alpha_kind == "cutout") alpha = A::AlphaKind::Cutout;
                else if (dt.alpha_kind == "blend") alpha = A::AlphaKind::Blend;

                const uint64_t off0 = A::align_up(o.texels.size());
                o.texels.resize(off0, 0);
                uint32_t w = dt.width, h = dt.height, mips = 0;
                std::vector<uint8_t> cur = std::move(dt.rgba);
                while (true) {
                    const uint64_t moff = A::align_up(o.texels.size());
                    o.texels.resize(moff, 0);
                    o.texels.insert(o.texels.end(), cur.begin(), cur.end());
                    ++mips;
                    if (w <= 1 && h <= 1) break;
                    const uint32_t nw = std::max(1u, w / 2), nh = std::max(1u, h / 2);
                    cur = eod::cooker::downsample_rgba_box(cur.data(), w, h, nw, nh);
                    w = nw; h = nh;
                }
                A::TextureDesc td{};
                td.name = o.add_string("afton_sky_" + tex_name);
                td.width = dt.width;
                td.height = dt.height;
                td.mip_levels = mips;
                td.format = A::TexFormat::RGBA8;
                td.alpha = alpha;
                td.average_rgb[0] = dt.average_rgb[0];
                td.average_rgb[1] = dt.average_rgb[1];
                td.average_rgb[2] = dt.average_rgb[2];
                td.texel_offset = off0;
                td.texel_bytes = o.texels.size() - off0;
                td.index_key = fnv1a64(td.name ? o.str_at(td.name).data() : "", o.str_at(td.name).size());
                tex_idx = uint32_t(o.textures.size());
                o.textures.push_back(td);
            }
        }
        A::Material mat{};
        mat.texture = tex_idx;
        mat.alpha = alpha;
        mat.flags = A::MAT_DOUBLE_SIDED;
        mat.name = o.add_string(tex_name);  // keep retail name (e.g. sky*.tex) so native_renderer tags it as sky!
        const uint32_t mid = uint32_t(o.materials.size());
        o.materials.push_back(mat);
        sky_mat_map[key] = mid;
        return mid;
    };

    A::Model sm{};
    sm.name = o.add_string("afton_retail_sky_dome");
    sm.category = o.add_string("static");
    sm.first_part = uint32_t(o.parts.size());
    A::Aabb all{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};
    uint32_t total_tris = 0;

    for (const auto& part : sky_model->parts) {
        if (part.indices.empty() || part.vertices.empty()) continue;
        const uint32_t mat_id = get_sky_mat(part.texture);
        const uint32_t vbase = uint32_t(o.vertices.size());
        const uint32_t ibase = uint32_t(o.indices.size());
        for (const auto& mv : part.vertices) {
            A::Vertex v{};
            v.p[0] = mv.pos[0] * kSkyScale;
            v.p[1] = mv.pos[1] * kSkyScale + kSkyYOffset;
            v.p[2] = mv.pos[2] * kSkyScale;
            v.uv[0] = mv.uv[0];
            v.uv[1] = mv.uv[1];
            v.n[0] = pack_n(mv.normal[0]);
            v.n[1] = pack_n(mv.normal[1]);
            v.n[2] = pack_n(mv.normal[2]);
            v.n[3] = 1;
            v.c[0] = mv.color[0]; v.c[1] = mv.color[1]; v.c[2] = mv.color[2]; v.c[3] = mv.color[3];
            o.vertices.push_back(v);
            for (int k = 0; k < 3; ++k) {
                all.min[k] = std::min(all.min[k], v.p[k]);
                all.max[k] = std::max(all.max[k], v.p[k]);
            }
        }
        for (uint32_t idx : part.indices) o.indices.push_back(idx);
        A::MeshPart mp{};
        mp.first_index = ibase;
        mp.index_count = uint32_t(part.indices.size());
        mp.base_vertex = vbase;
        mp.vertex_count = uint32_t(part.vertices.size());
        mp.material = mat_id;
        mp.reserved = 1;
        o.parts.push_back(mp);
        total_tris += mp.index_count / 3;
    }
    sm.part_count = uint32_t(o.parts.size()) - sm.first_part;
    sm.first_blend_part = sm.first_part + sm.part_count;
    sm.tri_count = total_tris;
    sm.local_bounds = all;
    sm.radius = 25000.0f;
    const uint32_t sky_mid = uint32_t(o.models.size());
    o.models.push_back(sm);
    o.add_instance(sky_mid, "afton_retail_sky_dome", {0, 0, 0}, 0.0f, {1, 1, 1});
    std::fprintf(stderr, "[open-world] AFTON sky dome installed: %u parts, %u tris, %zu sky textures\n",
                 sm.part_count, total_tris, sky_mat_map.size());
    return total_tris;
}

}  // namespace

OpenWorldResult build_open_world(const fs::path& cooked_tracks, const fs::path& layout_json,
                                 const fs::path& out_eodmap, const fs::path& out_world_track,
                                 const fs::path& disc_root_in) {
    OpenWorldResult res;
    Json layout;
    try {
        std::ifstream in(layout_json);
        if (!in) throw std::runtime_error("cannot read " + layout_json.string());
        layout = Json::parse(in);
    } catch (const std::exception& e) {
        res.error = e.what();
        return res;
    }

    fs::path disc_root = disc_root_in;
    if (disc_root.empty()) {
        const fs::path guess = cooked_tracks.parent_path().parent_path() / "disc";
        std::error_code ec;
        if (fs::is_directory(guess / "DATA" / "TRACKS", ec)) disc_root = guess;
    }

    // 1. Collect all 14 tracks' collision geometry + build visual Out in parallel.
    // Also record a 25 m spatial grid of retail track interior occupancy & boundary elevations
    // so the sculpted county terrain heightfield feathers seamlessly to every track edge and
    // automatically masks holes inside track interiors (zero poking through stadium floors!).
    Mesh col_mesh;
    Out o;
    const bool want_visual = !out_world_track.empty();
    std::unordered_map<uint64_t, uint32_t> tex_dedup;  // content hash -> existing texture index in `o.textures`
    uint32_t tex_dedup_hits = 0;
    double minx = 1e30, maxx = -1e30, minz = 1e30, maxz = -1e30;
    struct TrackCell { float min_y = 1e9f, sum_y = 0.0f; uint32_t cnt = 0; };
    std::map<std::pair<int, int>, TrackCell> global_track_cells;
    auto global_cell_key = [](float x, float z) -> std::pair<int, int> {
        return {int(std::floor(x / 25.0f)), int(std::floor(z / 25.0f))};
    };
    struct PortalSnap {
        V3 pos{};
        float sum_y = 0.0f;
        uint32_t count = 0;
        float radius = 22.0f;
        bool is_cutout = false;
        float road_y() const { return count > 0 ? (sum_y / float(count)) : pos[1]; }
    };
    std::vector<PortalSnap> portal_snaps;

    for (const Json& r : layout["regions"]) {
        const std::string name = r["name"];
        const Place place = make_place(r["yaw_deg"].get<double>(), r["translation"]);
        std::vector<Cutout> cutouts;
        for (const Json& c : r.value("cutout_volumes", Json::array())) {
            const double yaw = c["yaw_deg"].get<double>() * kPi / 180.0;
            cutouts.push_back({c["center"][0], c["center"][1], c["center"][2], c["half_extents"][0],
                               c["half_extents"][1], c["half_extents"][2], std::cos(yaw), std::sin(yaw)});
        }
        const double lane = std::max(r["portal"].value("road_width", 20.0), double(kConnectorWidthM)) * 0.5 + 6.0;

        eod::core::CookedFile f;
        std::string err;
        const fs::path path = cooked_tracks / (name + ".eodtrack");
        if (!f.open(path.string().c_str(), A::FileKind::Track, err)) {
            res.error = name + ": " + err;
            return res;
        }

        // Collision tris + SOBL barriers -> col_mesh
        const bool relight_daytime = r.value("relight_daytime", false);
        const float trim_pad = r.value("trim_padding_m", 0.0f);
        std::set<std::pair<int, int>> scol_cells;
        auto cell_key = [](float x, float z) -> std::pair<int, int> {
            return {int(std::floor(x / 25.0f)), int(std::floor(z / 25.0f))};
        };

        uint32_t kept = 0, stripped = 0;
        const size_t snap_start = portal_snaps.size();
        if (r.contains("portal") && r["portal"].contains("world_pos")) {
            portal_snaps.push_back({{r["portal"]["world_pos"][0].get<float>(),
                                     r["portal"]["world_pos"][1].get<float>(),
                                     r["portal"]["world_pos"][2].get<float>()},
                                    0.0f, 0, 24.0f, false});
        }
        for (const Json& c : r.value("cutout_volumes", Json::array())) {
            portal_snaps.push_back({{c["center"][0].get<float>(),
                                     c["center"][1].get<float>(),
                                     c["center"][2].get<float>()},
                                    0.0f, 0, 26.0f, true});
        }
        for (const auto& t : f.get<A::CollisionTri>(A::Section::CollisionTris)) {
            V3 a = place.point(t.v[0]), b = place.point(t.v[1]), c = place.point(t.v[2]);
            const V3 n = place.dir(t.normal);
            if (dot(cross(sub(b, a), sub(c, a)), n) < 0) std::swap(b, c);
            const V3 mid{(a[0] + b[0] + c[0]) / 3, (a[1] + b[1] + c[1]) / 3, (a[2] + b[2] + c[2]) / 3};
            if (std::abs(n[1]) < 0.5f) {
                bool cut = false;
                for (const Cutout& cv : cutouts) cut |= cv.contains(mid, lane);
                if (cut) { ++stripped; continue; }
            }
            col_mesh.tri(a, b, c, surface_color(t.surface, n), uint8_t(t.surface & 0xFFu));
            ++kept;
            if (trim_pad > 0.0f) scol_cells.insert(cell_key(mid[0], mid[2]));
            if (std::abs(n[1]) > 0.35f) {
                auto& tc = global_track_cells[global_cell_key(mid[0], mid[2])];
                tc.min_y = std::min(tc.min_y, mid[1]);
                tc.sum_y += mid[1];
                ++tc.cnt;
            }
            // Capture real retail drivable road elevation near portals & cutout volumes for <2 cm snapping
            if (n[1] > 0.85f) {
                for (size_t si = snap_start; si < portal_snaps.size(); ++si) {
                    const float dx = mid[0] - portal_snaps[si].pos[0];
                    const float dz = mid[2] - portal_snaps[si].pos[2];
                    if (dx * dx + dz * dz <= 22.0f * 22.0f && std::abs(mid[1] - portal_snaps[si].pos[1]) < 12.0f) {
                        portal_snaps[si].sum_y += mid[1];
                        ++portal_snaps[si].count;
                    }
                }
            }
            for (const V3* p : {&a, &b, &c}) {
                minx = std::min<double>(minx, (*p)[0]); maxx = std::max<double>(maxx, (*p)[0]);
                minz = std::min<double>(minz, (*p)[2]); maxz = std::max<double>(maxz, (*p)[2]);
            }
        }
        // Emit solid collision apron safety pads beneath stripped SOBL cutout volumes so exposed
        // decorative retail aprons/bridges can NEVER be fallen through!
        for (size_t si = snap_start; si < portal_snaps.size(); ++si) {
            if (!portal_snaps[si].is_cutout) continue;
            const float ay = portal_snaps[si].road_y() - 0.03f;
            const float cx = portal_snaps[si].pos[0], cz = portal_snaps[si].pos[2];
            const float hw = 14.0f;
            col_mesh.quad({cx - hw, ay, cz - hw}, {cx - hw, ay, cz + hw},
                          {cx + hw, ay, cz + hw}, {cx + hw, ay, cz - hw}, {.27f, .27f, .29f}, 0);
        }
        // Dilate SCOL 25m cell hull by trim_pad for visual farmland trimming
        std::set<std::pair<int, int>> trim_hull;
        if (trim_pad > 0.0f && !scol_cells.empty()) {
            const int rad = std::max(1, int(std::ceil(trim_pad / 25.0f)));
            for (const auto& [cx, cz] : scol_cells) {
                for (int dz = -rad; dz <= rad; ++dz)
                    for (int dx = -rad; dx <= rad; ++dx)
                        if (dx * dx + dz * dz <= rad * rad) trim_hull.insert({cx + dx, cz + dz});
            }
        }
        uint32_t walls = 0, barrier_cut = 0;
        for (const auto& b : f.get<A::Barrier>(A::Section::Barriers)) {
            const V3 a = place.point(b.a), e = place.point(b.b);
            const V3 mid{(a[0] + e[0]) / 2, (a[1] + e[1]) / 2, (a[2] + e[2]) / 2};
            bool cut = false;
            for (const Cutout& cv : cutouts) cut |= cv.contains(a) || cv.contains(e) || cv.contains(mid);
            if (cut) { ++barrier_cut; continue; }
            const V3 top_a{a[0], a[1] + b.height, a[2]}, top_e{e[0], e[1] + b.height, e[2]};
            col_mesh.double_quad(a, e, top_e, top_a, {.45f, .30f, .28f});
            ++walls;
        }
        res.stripped_walls += stripped + barrier_cut;
        std::fprintf(stderr, "[open-world] %-9s tris %6u (opened %u) barriers %4u (stripped %u)%s%s\n",
                     name.c_str(), kept, stripped, walls, barrier_cut,
                     relight_daytime ? " [RELIT-DAY]" : "", trim_pad > 0.0f ? " [TRIMMED]" : "");

        // Visual scene -> Out
        if (want_visual) {
            auto str = [&](uint32_t off) { return off ? o.add_string(f.str(off)) : 0u; };
            const uint32_t vbase = uint32_t(o.vertices.size()), ibase = uint32_t(o.indices.size()),
                           pbase = uint32_t(o.parts.size()), mbase = uint32_t(o.models.size()),
                           matbase = uint32_t(o.materials.size()),
                           gbase = uint32_t(o.groups.size()), gmbase = uint32_t(o.group_members.size()),
                           obase = uint32_t(o.model_ids.size());
            const auto texel = f.raw(A::Section::TexelData);
            const auto src_texs = f.get<A::TextureDesc>(A::Section::Textures);
            // Precompute strong daytime relight LUT so night-baked tracks (BAXTER, BEMIDJI, ANOKA,
            // GILROY, HASTINGS, KENYON) glow naturally in sunlit Midwest daylight under the AFTON sky.
            static const std::array<uint8_t, 256> kDayLut = [] {
                std::array<uint8_t, 256> lut{};
                for (int i = 0; i < 256; ++i) {
                    const float n = float(i) / 255.0f;
                    const float lifted = std::min(1.0f, std::pow(n, 0.48f) * 1.12f + 0.10f);
                    lut[i] = uint8_t(std::clamp(int(std::lround(lifted * 255.0f)), 0, 255));
                }
                return lut;
            }();
            std::vector<uint32_t> tex_remap(src_texs.size(), A::kInvalid);
            for (size_t ti = 0; ti < src_texs.size(); ++ti) {
                A::TextureDesc t = src_texs[ti];
                const uint8_t* ptr = reinterpret_cast<const uint8_t*>(texel.data()) + t.texel_offset;
                uint64_t h = fnv1a64(ptr, size_t(t.texel_bytes));
                h ^= (uint64_t(t.width) << 32) ^ (uint64_t(t.height) << 16) ^ uint64_t(t.mip_levels) ^ (uint64_t(t.alpha) << 8);
                if (relight_daytime) h ^= 0xD4711647ULL;  // separate hash bucket so daytime tracks stay untouched
                if (auto it = tex_dedup.find(h); it != tex_dedup.end()) {
                    tex_remap[ti] = it->second;
                    ++tex_dedup_hits;
                } else {
                    const uint64_t off = A::align_up(o.texels.size());
                    o.texels.resize(off, 0);
                    if (relight_daytime && t.format == A::TexFormat::RGBA8) {
                        const size_t base_off = o.texels.size();
                        o.texels.insert(o.texels.end(), ptr, ptr + t.texel_bytes);
                        for (size_t b = 0; b + 3 < t.texel_bytes; b += 4) {
                            o.texels[base_off + b + 0] = kDayLut[o.texels[base_off + b + 0]];
                            o.texels[base_off + b + 1] = kDayLut[o.texels[base_off + b + 1]];
                            o.texels[base_off + b + 2] = kDayLut[o.texels[base_off + b + 2]];
                        }
                    } else {
                        o.texels.insert(o.texels.end(), ptr, ptr + t.texel_bytes);
                    }
                    t.name = str(t.name);
                    t.texel_offset = off;
                    const uint32_t new_ti = uint32_t(o.textures.size());
                    o.textures.push_back(t);
                    tex_dedup.emplace(h, new_ti);
                    tex_remap[ti] = new_ti;
                }
            }

            for (A::Vertex v : f.get<A::Vertex>(A::Section::Vertices)) {
                if (relight_daytime) {
                    // Lift night-baked vertex colors strongly toward sunlit daytime ambient (0x84..0x9C)
                    for (int k = 0; k < 3; ++k) {
                        const float vn = std::clamp(float(v.c[k]) / 128.0f, 0.0f, 1.5f);
                        const float dl = std::pow(vn, 0.48f) * 124.0f + 34.0f;
                        v.c[k] = uint8_t(std::clamp(int(std::lround(dl)), 0, 156));
                    }
                }
                o.vertices.push_back(v);
            }
            for (uint32_t i : f.get<uint32_t>(A::Section::Indices)) o.indices.push_back(i);
            for (A::MeshPart p : f.get<A::MeshPart>(A::Section::MeshParts)) {
                p.first_index += ibase; p.base_vertex += vbase; p.material += matbase;
                o.parts.push_back(p);
            }
            for (A::Model m : f.get<A::Model>(A::Section::Models)) {
                m.name = str(m.name); m.category = str(m.category);
                m.first_part += pbase; m.first_blend_part += pbase;
                o.models.push_back(m);
            }
            for (A::Material m : f.get<A::Material>(A::Section::Materials)) {
                if (m.texture != A::kInvalid && m.texture < tex_remap.size()) m.texture = tex_remap[m.texture];
                m.name = str(m.name);
                o.materials.push_back(m);
            }
            const auto mats = f.get<float>(A::Section::ObjWorldMatrices);
            const auto pos = f.get<float>(A::Section::ObjPositions);
            const auto rot = f.get<float>(A::Section::ObjRotHpr);
            const auto scl = f.get<float>(A::Section::ObjScales);
            const auto mids = f.get<uint32_t>(A::Section::ObjModelIds);
            const auto masks = f.get<uint32_t>(A::Section::ObjVisibilityMasks);
            const auto gids = f.get<uint32_t>(A::Section::ObjGroupIds);
            const auto cold = f.get<A::ObjectCold>(A::Section::ObjCold);
            std::vector<uint32_t> obj_remap(mids.size(), A::kInvalid);
            for (size_t i = 0; i < mids.size(); ++i) {
                if ((masks[i] & 1u) == 0u) continue;  // strip dead non-Free-Roam event-props (~55% savings!)
                float m[16];
                place_matrix(place, &mats[i * 16], m);
                const uint32_t model = mids[i] + mbase;
                const A::Aabb wa = world_aabb(o.models[model].local_bounds, m);
                // Strip 2D distant mountain/skyline backdrop rings that cut across connector highways
                bool is_backdrop = false;
                const float dy = wa.max[1] - wa.min[1];
                const float span = std::max(wa.max[0] - wa.min[0], wa.max[2] - wa.min[2]);
                if (dy > 18.0f && span > 120.0f) {
                    const auto& mdl = o.models[model];
                    for (uint32_t pi = 0; pi < mdl.part_count; ++pi) {
                        const std::string_view mnm = o.str_at(o.materials[o.parts[mdl.first_part + pi].material].name);
                        if (contains_ci(mnm, "s-hill") || contains_ci(mnm, "skylin") ||
                            contains_ci(mnm, "skylblur") || contains_ci(mnm, "treelin") ||
                            contains_ci(mnm, "horiz") || contains_ci(mnm, "bg_")) {
                            is_backdrop = true;
                            break;
                        }
                    }
                }
                if (is_backdrop) continue;
                // Per-region visual farmland trimming: cull purely decorative outer apron meshes outside dilated SCOL hull
                if (!trim_hull.empty()) {
                    const float cx = 0.5f * (wa.min[0] + wa.max[0]);
                    const float cz = 0.5f * (wa.min[2] + wa.max[2]);
                    if (trim_hull.find(cell_key(cx, cz)) == trim_hull.end()) continue;
                }
                obj_remap[i] = uint32_t(o.model_ids.size());
                o.matrices.insert(o.matrices.end(), m, m + 16);
                const V3 p = place.point(&pos[i * 3]);
                o.positions.insert(o.positions.end(), p.begin(), p.end());
                o.rot.insert(o.rot.end(), {rot[i * 3] + float(r["yaw_deg"].get<double>()), rot[i * 3 + 1], rot[i * 3 + 2]});
                o.scales.insert(o.scales.end(), {scl[i * 3], scl[i * 3 + 1], scl[i * 3 + 2]});
                o.model_ids.push_back(model);
                o.aabbs.push_back(wa);
                o.masks.push_back(0xFFFFFFFFu);
                o.group_ids.push_back(A::kInvalid);
                A::ObjectCold c = cold[i];
                c.name = str(c.name); c.obj_id = str(c.obj_id);
                c.section_mlist = str(c.section_mlist); c.event_section = str(c.event_section);
                o.cold.push_back(c);
            }
            (void)gids; (void)gbase; (void)gmbase; (void)obase;

            // Lift & transform retail track RouteLines / RouteNodes / RouteLinks (track.ild) into unified graph!
            const auto src_rlines = f.get<A::RouteLine>(A::Section::RouteLines);
            const auto src_rnodes = f.get<A::RouteNode>(A::Section::RouteNodes);
            const auto src_rlinks = f.get<uint32_t>(A::Section::RouteLinks);
            if (!src_rnodes.empty()) {
                using namespace eod::open_world_graph;
                const uint32_t rn_base = uint32_t(o.route_nodes.size());
                const uint8_t reg_id = uint8_t(r.value("region_id", 0));
                const bool is_anoka = (name == "ANOKA");
                const uint32_t base_flags = RN_PAVED | RN_VENUE_LOOP | (is_anoka ? RN_SUICIDE_REV : 0u);
                for (size_t ni = 0; ni < src_rnodes.size(); ++ni) {
                    A::RouteNode rn = src_rnodes[ni];
                    const V3 wp = place.point(rn.pos);
                    const V3 wt = norm(place.dir(rn.tangent));
                    rn.pos[0] = wp[0]; rn.pos[1] = wp[1]; rn.pos[2] = wp[2];
                    rn.tangent[0] = wt[0]; rn.tangent[1] = wt[1]; rn.tangent[2] = wt[2];
                    rn.width = std::max(rn.width, 10.0f);
                    rn.lanes = pack_node_meta(2, reg_id, 30.0f);
                    rn.flags = base_flags | (rn.flags & 1u);
                    rn.first_link = 0;
                    rn.link_count = 0;
                    o.route_nodes.push_back(rn);
                    std::vector<uint32_t> adj;
                    for (uint32_t li = 0; li < src_rnodes[ni].link_count; ++li) {
                        const uint32_t lidx = src_rnodes[ni].first_link + li;
                        if (lidx < src_rlinks.size() && src_rlinks[lidx] < src_rnodes.size()) {
                            adj.push_back(rn_base + src_rlinks[lidx]);
                        }
                    }
                    o.route_adj.push_back(std::move(adj));
                }
                for (A::RouteLine rl : src_rlines) {
                    const std::string lnm = name + "_" + std::string(f.str(rl.name));
                    rl.name = o.add_string(lnm);
                    rl.first_node += rn_base;
                    // Ensure sequential loop continuity if retail links were empty
                    if (rl.node_count >= 3) {
                        for (uint32_t k = 0; k < rl.node_count; ++k) {
                            const uint32_t u = rl.first_node + k;
                            const uint32_t v = rl.first_node + ((k + 1) % rl.node_count);
                            if (u < o.route_adj.size() && v < o.route_nodes.size() && o.route_adj[u].empty()) {
                                if (k + 1 < rl.node_count || (rl.flags & 4u)) o.route_adj[u].push_back(v);
                            }
                        }
                    }
                    o.route_lines.push_back(rl);
                }
            }
        }
    }

    // 2. Build Highway Ribbons (Multi-Highway Network OR legacy Ring + Connectors) and Automatic Junction/Portal Openings
    std::vector<HighwayRibbon> ribbons;
    std::vector<Opening> global_openings;
    const double ring_r = layout.value("ring_radius_m", 1250.0);
    (void)layout.value("valley_floor_y", -114.0f);

    if (layout.contains("highways") && layout["highways"].is_array() && !layout["highways"].empty()) {
        for (const Json& h : layout["highways"]) {
            HighwayRibbon rb = build_catmull_rom_ribbon(h);
            if (rb.stations.size() >= 2) ribbons.push_back(std::move(rb));
        }
    } else {
        ribbons.push_back(build_ring_ribbon(ring_r, 0.0f));
    }
    for (const Json& c : layout["connectors"]) {
        ribbons.push_back(build_connector_ribbon(c));
    }

    // 2b. Portal Vertex Elevation Snap: smoothly weld non-ring ribbon endpoints onto real retail road
    //     elevations (< 2 cm seam delta) so Homebase exits & all 13 portals have zero vertical steps.
    auto snap_ribbon_end = [&](HighwayRibbon& rb, bool at_start) {
        if (rb.is_ring || rb.stations.size() < 4) return;
        const size_t end_idx = at_start ? 0 : (rb.stations.size() - 1);
        const V3 ep = rb.stations[end_idx].pos;
        float best_d2 = 26.0f * 26.0f;
        const PortalSnap* best_snap = nullptr;
        for (const auto& ps : portal_snaps) {
            if (ps.count == 0) continue;
            const float dx = ep[0] - ps.pos[0], dz = ep[2] - ps.pos[2];
            const float d2 = dx * dx + dz * dz;
            if (d2 < best_d2 && std::abs(ep[1] - ps.road_y()) < 8.0f) {
                best_d2 = d2;
                best_snap = &ps;
            }
        }
        if (!best_snap) return;
        const float dy = best_snap->road_y() - ep[1];
        if (std::abs(dy) < 0.005f) return;
        const float blend_len = 35.0f;
        const float end_arc = rb.stations[end_idx].arc;
        for (auto& st : rb.stations) {
            const float dist = std::abs(st.arc - end_arc);
            if (dist < blend_len) {
                const float t = 1.0f - (dist / blend_len);
                const float w = t * t * (3.0f - 2.0f * t);
                st.pos[1] += dy * w;
            }
        }
        ++res.portal_snaps;
    };
    for (HighwayRibbon& rb : ribbons) {
        snap_ribbon_end(rb, true);
        snap_ribbon_end(rb, false);
    }

    // Punch automatic wall/parapet openings at:
    //  (a) Every track portal (4 Homebase exits + 13 track portals)
    //  (b) Every connector start & end
    //  (c) Every open highway start & end
    //  (d) Every highway-to-highway intersection/crossing!
    for (const Json& r : layout["regions"]) {
        if (r.contains("portal") && r["portal"].contains("world_pos")) {
            global_openings.push_back({r["portal"]["world_pos"][0].get<float>(),
                                       r["portal"]["world_pos"][2].get<float>(), 24.0f});
        }
        for (const Json& cv : r.value("cutout_volumes", Json::array())) {
            global_openings.push_back({cv["center"][0].get<float>(), cv["center"][2].get<float>(), 26.0f});
        }
    }
    for (const Json& c : layout["connectors"]) {
        global_openings.push_back({c["start_pos"][0].get<float>(), c["start_pos"][2].get<float>(), 22.0f});
        global_openings.push_back({c["end_pos"][0].get<float>(), c["end_pos"][2].get<float>(), 26.0f});
    }
    for (size_t a = 0; a < ribbons.size(); ++a) {
        if (!ribbons[a].is_ring && ribbons[a].stations.size() >= 2) {
            const auto& f = ribbons[a].stations.front().pos;
            const auto& b = ribbons[a].stations.back().pos;
            global_openings.push_back({f[0], f[2], ribbons[a].width * 0.5f + 12.0f});
            global_openings.push_back({b[0], b[2], ribbons[a].width * 0.5f + 12.0f});
        }
        // Pairwise crossing/junction detection between different ribbons
        for (size_t b = a + 1; b < ribbons.size(); ++b) {
            for (size_t i = 0; i < ribbons[a].stations.size(); i += 2) {
                const auto& pa = ribbons[a].stations[i].pos;
                for (size_t j = 0; j < ribbons[b].stations.size(); j += 2) {
                    const auto& pb = ribbons[b].stations[j].pos;
                    const float dx = pa[0] - pb[0], dz = pa[2] - pb[2];
                    if (dx * dx + dz * dz < 28.0f * 28.0f) {
                        const float rad = std::max(ribbons[a].stations[i].width, ribbons[b].stations[j].width) * 0.5f + 14.0f;
                        global_openings.push_back({0.5f * (pa[0] + pb[0]), 0.5f * (pa[2] + pb[2]), rad});
                    }
                }
            }
        }
    }

    // 3. Continuous Sculpted, Drivable County Terrain Heightfield (ZERO hole-masking, ZERO void slits, ZERO road clips!)
    //    - 240 x 240 continuous heightfield (NEVER deletes quads near tracks; strictly clamps vertices inside
    //      retail tracks to <= track_min_y - 0.50 m and vertices inside road corridors to <= road_y - 0.45 m).
    //    - Mode C Bridge/Viaduct aware: road anchors > 14 m above base terrain do NOT pull terrain up into a dirt wall.
    //    - Supports optional World Editor `terrain_delta.bin` (sculpted height deltas + 4-layer surface paint).
    const float extent = std::ceil(float(std::max({std::abs(minx), std::abs(maxx), std::abs(minz), std::abs(maxz)}) + 600.0) / 500.0f) * 500.0f;
    constexpr int kGridN = 240;
    const float g_step = (2.0f * extent) / float(kGridN);
    std::vector<float> height_grid((kGridN + 1) * (kGridN + 1), 0.0f);
    std::vector<uint8_t> surf_override(kGridN * kGridN, 0xFFu);
    MeshPartBuilder vis_asphalt, vis_concrete, vis_skirt, vis_dirt, vis_rock;
    const V3 road_col{.27f, .27f, .29f}, wall_col{.55f, .52f, .48f};

    auto smoothstep = [](float e0, float e1, float x) -> float {
        const float t = std::clamp((x - e0) / (e1 - e0), 0.0f, 1.0f);
        return t * t * (3.0f - 2.0f * t);
    };

    // Procedural Midwest county elevation + mountain peaks + sunken bowls + dustbowls
    const bool is_blank_template = layout.value("layout_mode", "") == "blank_template";
    auto base_terrain_y = [&](float x, float z) -> float {
        if (is_blank_template) {
            return 0.0f;
        }
        // Gentle multi-octave rolling Midwest farmland hills (5..16 m)
        float h = 4.0f + 5.5f * std::sin(x * 0.0014f + 0.4f) * std::cos(z * 0.0013f - 0.3f)
                       + 3.2f * std::sin(x * 0.0037f - z * 0.0029f)
                       + 1.8f * std::cos(x * 0.0071f + z * 0.0063f);

        // Regional elevation gradient: rises gently toward the West/SW Mountain Shelf (+45..+65 m)
        const float sw_shelf = smoothstep(-200.0f, -2400.0f, x) * smoothstep(600.0f, -1800.0f, z);
        h += 52.0f * sw_shelf;

        // Dramatic Mountain Ridge Peaks (+95..+135 m) for sightline blocking & skyline framing!
        struct Peak { float px, pz, rad, height; };
        static const Peak kPeaks[] = {
            {-3800.0f, -2900.0f, 1100.0f, 125.0f},  // Far SW Summit behind Hastings
            {-4100.0f,  -400.0f,  950.0f, 112.0f},  // West Ridge Peak behind Kenyon/Mankato
            {-1200.0f, -3400.0f,  900.0f,  98.0f},  // South Canyon Peak between Hastings & Gilroy
            {  850.0f,  3650.0f, 1050.0f, 108.0f},  // North Quarry Mountain behind Afton/Anoka
            {-2200.0f,  3450.0f,  950.0f,  92.0f},  // NW Timberline Peak behind Ashland/Welch
            { 3900.0f,  2600.0f, 1000.0f,  95.0f},  // NE Fairground Ridge behind Baxter
            { 2800.0f,  -450.0f,  460.0f,  42.0f},  // East Canyon Overlook Ridge above NTEXAS
            { 3700.0f, -2800.0f,  950.0f,  88.0f},  // SE Industrial Mountain behind Dundas
            { -650.0f,  1350.0f,  340.0f,  36.0f},  // Mid-North Sightline Hillock
            {  280.0f, -1480.0f,  300.0f,  28.0f},  // South Valley Sightline Ridge
        };
        for (const auto& pk : kPeaks) {
            const float d = std::hypot(x - pk.px, z - pk.pz);
            if (d < pk.rad) {
                const float f = 1.0f - smoothstep(0.0f, pk.rad, d);
                h += pk.height * f * f;
            }
        }

        // Sunken East Canyon Valley Bowl (-18 m) for Texas Motor Speedway at (3550, -1050)
        const float d_tx = std::hypot(x - 3550.0f, z + 1050.0f);
        if (d_tx < 720.0f) {
            const float f = 1.0f - smoothstep(320.0f, 720.0f, d_tx);
            h = h * (1.0f - f) + (-18.5f) * f;
        }

        // Flat Paved Drag Strip & Car Meet Plaza pad in Pocket 2 (NE: x in [620..1680], z in [1150..1520], Y = +14 m)
        const float dx_drag = std::max({0.0f, 620.0f - x, x - 1680.0f});
        const float dz_drag = std::max({0.0f, 1150.0f - z, z - 1520.0f});
        const float d_drag = std::hypot(dx_drag, dz_drag);
        if (d_drag < 180.0f) {
            const float f = 1.0f - smoothstep(0.0f, 180.0f, d_drag);
            h = h * (1.0f - f) + 14.0f * f;
        }

        // Carved Stunt Quarry Dirt Bowl in Pocket 1 (NW: center (-1350, 1220), R = 280 m)
        const float d_sq = std::hypot(x + 1350.0f, z - 1220.0f);
        if (d_sq < 320.0f) {
            const float rim = 1.0f - smoothstep(160.0f, 320.0f, d_sq);
            const float bowl = 1.0f - smoothstep(0.0f, 200.0f, d_sq);
            h = h * (1.0f - rim) + (9.0f - 6.0f * bowl) * rim;
        }

        // Carved Wrecking Yard Chaos Bowl in Pocket 3 (SE: center (1380, -420), R = 260 m)
        const float d_wy = std::hypot(x - 1380.0f, z + 420.0f);
        if (d_wy < 300.0f) {
            const float f = 1.0f - smoothstep(120.0f, 300.0f, d_wy);
            h = h * (1.0f - f) + 7.0f * f;
        }
        return h;
    };

    // Collect downsampled highway anchor points (every 15 m) for fast smooth terrain conformance.
    // Skip elevated bridges (> 14 m above base terrain) and I-94 overpass above US-169 so Mode C bridges
    // stay true viaducts instead of pulling up giant earthen walls.
    struct RoadAnchor { float x, y, z, hw; bool is_bridge; };
    std::vector<RoadAnchor> road_anchors;
    for (const HighwayRibbon& rb : ribbons) {
        const bool is_i94 = contains_ci(rb.name, "I-94");
        const bool is_spiral = contains_ci(rb.name, "SPIRAL");
        for (size_t i = 0; i < rb.stations.size(); i += 3) {
            const auto& st = rb.stations[i];
            const bool overpass = (is_i94 && std::hypot(st.pos[0] - 480.0f, st.pos[2] - 780.0f) < 165.0f) || is_spiral;
            const float dh = st.pos[1] - base_terrain_y(st.pos[0], st.pos[2]);
            road_anchors.push_back({st.pos[0], st.pos[1], st.pos[2], st.width * 0.5f, overpass || (dh > 14.0f)});
        }
    }

    // Optional World Editor terrain_delta.bin overlay (sculpted height deltas + painted EODCOL2 surfaces)
    std::vector<float> editor_height_delta;
    uint32_t editor_delta_n = 0;
    float editor_delta_extent = 0.0f;
    std::vector<uint8_t> editor_surf_paint;
    {
        const fs::path delta_path = layout_json.parent_path() / "terrain_delta.bin";
        std::ifstream df(delta_path, std::ios::binary);
        if (df) {
            TerrainDeltaHeader hdr{};
            df.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
            if (df && std::memcmp(hdr.magic, "EODTDLT1", 8) == 0 && hdr.grid_n >= 16 && hdr.grid_n <= 1024 && hdr.extent_m > 100.0f) {
                const size_t vcnt = size_t(hdr.grid_n + 1) * size_t(hdr.grid_n + 1);
                const size_t ccnt = size_t(hdr.grid_n) * size_t(hdr.grid_n);
                editor_height_delta.resize(vcnt);
                editor_surf_paint.resize(ccnt, 0xFFu);
                df.read(reinterpret_cast<char*>(editor_height_delta.data()), std::streamsize(vcnt * sizeof(float)));
                df.read(reinterpret_cast<char*>(editor_surf_paint.data()), std::streamsize(ccnt));
                if (df) {
                    editor_delta_n = hdr.grid_n;
                    editor_delta_extent = hdr.extent_m;
                    std::fprintf(stderr, "[open-world] loaded terrain_delta.bin (%ux%u, extent=%.0fm)\n",
                                 editor_delta_n, editor_delta_n, editor_delta_extent);
                } else {
                    editor_height_delta.clear();
                    editor_surf_paint.clear();
                }
            }
        }
    }
    auto sample_editor_delta = [&](float x, float z) -> float {
        if (editor_delta_n == 0 || editor_height_delta.empty()) return 0.0f;
        const float step = (2.0f * editor_delta_extent) / float(editor_delta_n);
        const float fx = std::clamp((x + editor_delta_extent) / step, 0.0f, float(editor_delta_n) - 1e-3f);
        const float fz = std::clamp((z + editor_delta_extent) / step, 0.0f, float(editor_delta_n) - 1e-3f);
        const uint32_t ix = uint32_t(fx), iz = uint32_t(fz);
        const float tx = fx - ix, tz = fz - iz;
        const size_t stride = size_t(editor_delta_n) + 1;
        const float h00 = editor_height_delta[iz * stride + ix];
        const float h10 = editor_height_delta[iz * stride + ix + 1];
        const float h01 = editor_height_delta[(iz + 1) * stride + ix];
        const float h11 = editor_height_delta[(iz + 1) * stride + ix + 1];
        return (h00 * (1 - tx) + h10 * tx) * (1 - tz) + (h01 * (1 - tx) + h11 * tx) * tz;
    };
    auto sample_editor_surf = [&](float x, float z) -> uint8_t {
        if (editor_delta_n == 0 || editor_surf_paint.empty()) return 0xFFu;
        const float step = (2.0f * editor_delta_extent) / float(editor_delta_n);
        const int ix = std::clamp(int((x + editor_delta_extent) / step), 0, int(editor_delta_n) - 1);
        const int iz = std::clamp(int((z + editor_delta_extent) / step), 0, int(editor_delta_n) - 1);
        return editor_surf_paint[size_t(iz) * editor_delta_n + size_t(ix)];
    };

    // Build continuous height grid conforming smoothly to highways AND retail track perimeters
    for (int gz = 0; gz <= kGridN; ++gz) {
        const float z = -extent + gz * g_step;
        for (int gx = 0; gx <= kGridN; ++gx) {
            const float x = -extent + gx * g_step;
            float h = base_terrain_y(x, z) + sample_editor_delta(x, z);

            // Conform smoothly to nearby retail track perimeter cells (within 150 m)
            // AND strictly clamp interior track vertices below track_min_y - 0.50 m (zero poking through, ZERO void holes!)
            float trk_w = 0.0f, trk_y = 0.0f;
            float inside_track_cap = 1e9f;
            const auto [cx0, cz0] = global_cell_key(x, z);
            for (int dz = -6; dz <= 6; ++dz) {
                for (int dx = -6; dx <= 6; ++dx) {
                    auto it = global_track_cells.find({cx0 + dx, cz0 + dz});
                    if (it == global_track_cells.end()) continue;
                    const float tx = (cx0 + dx + 0.5f) * 25.0f, tz = (cz0 + dz + 0.5f) * 25.0f;
                    const float d = std::hypot(x - tx, z - tz);
                    if (d < 36.0f) {
                        inside_track_cap = std::min(inside_track_cap, it->second.min_y - 0.50f);
                    }
                    if (d < 150.0f) {
                        const float w = (1.0f - smoothstep(15.0f, 150.0f, d));
                        const float w2 = w * w;
                        trk_y += (it->second.min_y - 0.45f) * w2;
                        trk_w += w2;
                    }
                }
            }
            if (trk_w > 1e-4f) {
                const float blend = std::min(1.0f, trk_w * 0.85f);
                h = h * (1.0f - blend) + (trk_y / trk_w) * blend;
            }

            // Conform smoothly to nearby non-bridge highways (Mode A & Mode B cut-and-fill within 120 m).
            // Inside ra.hw + g_step * 1.05 m of ANY road deck, strictly cap terrain <= min_road_y - 0.45 m so
            // NO diagonal terrain triangle (even across a full grid cell) can ever slice above asphalt!
            const float clamp_pad = std::max(28.0f, g_step * 1.05f);
            float best_d = 120.0f, best_hy = h;
            float min_close_y = 1e9f;
            for (const auto& ra : road_anchors) {
                const float dx = x - ra.x, dz = z - ra.z;
                if (std::abs(dx) > 120.0f || std::abs(dz) > 120.0f) continue;
                const float d = std::hypot(dx, dz);
                if (!ra.is_bridge && d < best_d) { best_d = d; best_hy = ra.y - 0.40f; }
                if (d < ra.hw + clamp_pad) min_close_y = std::min(min_close_y, ra.y - 0.45f);
            }
            if (best_d < 120.0f) {
                const float w = 1.0f - smoothstep(16.0f, 120.0f, best_d);
                h = h * (1.0f - w) + best_hy * w;
            }
            if (min_close_y < 1e8f) h = std::min(h, min_close_y);
            if (inside_track_cap < 1e8f) h = std::min(h, inside_track_cap);
            height_grid[gz * (kGridN + 1) + gx] = h;
        }
    }

    auto sample_terrain_y = [&](float x, float z) -> float {
        const float fx = std::clamp((x + extent) / g_step, 0.0f, float(kGridN) - 1e-3f);
        const float fz = std::clamp((z + extent) / g_step, 0.0f, float(kGridN) - 1e-3f);
        const int ix = int(fx), iz = int(fz);
        const float tx = fx - ix, tz = fz - iz;
        const float h00 = height_grid[iz * (kGridN + 1) + ix];
        const float h10 = height_grid[iz * (kGridN + 1) + ix + 1];
        const float h01 = height_grid[(iz + 1) * (kGridN + 1) + ix];
        const float h11 = height_grid[(iz + 1) * (kGridN + 1) + ix + 1];
        return (h00 * (1 - tx) + h10 * tx) * (1 - tz) + (h01 * (1 - tx) + h11 * tx) * tz;
    };

    // 4. Emit Highway Collision (decks + 2-band shoulder skirts + watertight 2.6 m barrier walls)
    //    & Visual Highway Geometry with banking, per-ribbon material (tarmac/dirt/concrete), and U: 0->1 lane lines!
    for (const HighwayRibbon& rb : ribbons) {
        const bool is_dirt_road = (rb.material == "dirt");
        const bool is_concrete_road = (rb.material == "concrete");
        const uint8_t road_surf = is_dirt_road ? 2 : 0;
        const bool want_guardrail = (rb.guardrail != "none");
        const float sh_w = std::clamp(rb.shoulder_width, 3.0f, 12.0f);

        for (size_t i = 0; i + 1 < rb.stations.size(); ++i) {
            const Station& s0 = rb.stations[i];
            const Station& s1 = rb.stations[i + 1];
            const float hw0 = s0.width * 0.5f, hw1 = s1.width * 0.5f;
            // Apply road banking around tangent
            const float b0 = s0.bank_deg * float(kPi / 180.0);
            const float b1 = s1.bank_deg * float(kPi / 180.0);
            const V3 rvec0{s0.right[0] * std::cos(b0), std::sin(b0), s0.right[2] * std::cos(b0)};
            const V3 rvec1{s1.right[0] * std::cos(b1), std::sin(b1), s1.right[2] * std::cos(b1)};
            const V3 l0 = sub(s0.pos, mul(rvec0, hw0)), r0 = add(s0.pos, mul(rvec0, hw0));
            const V3 l1 = sub(s1.pos, mul(rvec1, hw1)), r1 = add(s1.pos, mul(rvec1, hw1));

            // Collision road deck (surface 0 = retail asphalt, surface 2 = retail dirt)
            col_mesh.quad(l0, l1, r1, r0, is_dirt_road ? V3{.52f, .41f, .28f} : road_col, road_surf);

            // Visual road deck: U in [0.0..1.0] across road width so white edge lines & yellow centerlines align!
            const float v0 = s0.arc * 0.1f, v1 = s1.arc * 0.1f;
            if (is_dirt_road) {
                const float u_span = s0.width * 0.08f;
                vis_dirt.add_quad(l0, l1, r1, r0, {0.0f, v0}, {0.0f, v1}, {u_span, v1}, {u_span, v0}, 0x90);
            } else if (is_concrete_road) {
                const float u_span = s0.width * 0.1f;
                vis_concrete.add_quad(l0, l1, r1, r0, {0.0f, v0}, {0.0f, v1}, {u_span, v1}, {u_span, v0}, 0x90);
            } else {
                vis_asphalt.add_quad(l0, l1, r1, r0, {0.0f, v0}, {0.0f, v1}, {1.0f, v1}, {1.0f, v0}, 0x92);
            }

            // Visual bridge underside (so looking up from below shows solid concrete, never invisible backface)
            const V3 bl0{l0[0], l0[1] - kFasciaDepthM, l0[2]}, br0{r0[0], r0[1] - kFasciaDepthM, r0[2]};
            const V3 bl1{l1[0], l1[1] - kFasciaDepthM, l1[2]}, br1{r1[0], r1[1] - kFasciaDepthM, r1[2]};
            vis_concrete.add_quad(bl0, br0, br1, bl1, {0, v0}, {1.0f, v0}, {1.0f, v1}, {0, v1}, 0x50);

            const float mid_x = 0.5f * (s0.pos[0] + s1.pos[0]);
            const float mid_z = 0.5f * (s0.pos[2] + s1.pos[2]);
            const float terr_y = sample_terrain_y(mid_x, mid_z);
            const float dh = 0.5f * (s0.pos[1] + s1.pos[1]) - terr_y;
            const bool is_bridge_mode = (dh > 14.0f);

            // Both sides: concrete fascia + 2-band road shoulder skirt (Mode A/B) + parapet & collision barrier
            for (int side : {-1, 1}) {
                const V3 e0 = side < 0 ? l0 : r0;
                const V3 e1 = side < 0 ? l1 : r1;
                const V3 out0 = mul(s0.right, float(side));
                const V3 out1 = mul(s1.right, float(side));
                const V3 mid{(e0[0] + e1[0]) * 0.5f, (e0[1] + e1[1]) * 0.5f, (e0[2] + e1[2]) * 0.5f};

                // Bridge side fascia (always present below deck)
                const V3 f0{e0[0], e0[1] - kFasciaDepthM, e0[2]}, f1{e1[0], e1[1] - kFasciaDepthM, e1[2]};
                if (side > 0) vis_concrete.add_quad(f0, e0, e1, f1, {0, v0}, {0.4f, v0}, {0.4f, v1}, {0, v1}, 0x60);
                else          vis_concrete.add_quad(e0, f0, f1, e1, {0.4f, v0}, {0, v0}, {0, v1}, {0.4f, v1}, 0x60);

                if (in_opening(mid, global_openings)) continue;

                // 2-Band Road Shoulder Skirt for Mode A (0-6m Hug/Grade) & Mode B (6-14m Tall Embankment):
                // Seals the road edge seamlessly into the continuous heightfield with ZERO blue void gaps!
                if (!is_bridge_mode) {
                    const V3 sh0 = add({e0[0], e0[1] - 0.32f, e0[2]}, mul(out0, sh_w));
                    const V3 sh1 = add({e1[0], e1[1] - 0.32f, e1[2]}, mul(out1, sh_w));
                    const float berm_w = sh_w + std::clamp(8.0f + std::max(0.0f, dh) * 1.6f, 10.0f, 26.0f);
                    const V3 bm0_xz = add(e0, mul(out0, berm_w));
                    const V3 bm1_xz = add(e1, mul(out1, berm_w));
                    const V3 bm0{bm0_xz[0], std::min(sh0[1] - 0.35f, sample_terrain_y(bm0_xz[0], bm0_xz[2]) - 0.55f), bm0_xz[2]};
                    const V3 bm1{bm1_xz[0], std::min(sh1[1] - 0.35f, sample_terrain_y(bm1_xz[0], bm1_xz[2]) - 0.55f), bm1_xz[2]};
                    if (side > 0) {
                        // Band 1: Gravel/dirt shoulder (visual + collision surface=2)
                        col_mesh.quad(e0, e1, sh1, sh0, {.50f, .41f, .29f}, 2);
                        vis_dirt.add_quad(e0, e1, sh1, sh0, {0, v0}, {0, v1}, {0.5f, v1}, {0.5f, v0}, 0x82);
                        // Band 2: Sloped grassy earthen berm into terrain (visual + collision surface=5)
                        col_mesh.quad(sh0, sh1, bm1, bm0, {.26f, .38f, .20f}, 5);
                        vis_skirt.add_quad(sh0, sh1, bm1, bm0, {0, v0 * 0.25f}, {0, v1 * 0.25f}, {0.6f, v1 * 0.25f}, {0.6f, v0 * 0.25f}, 0x7A);
                    } else {
                        col_mesh.quad(sh0, sh1, e1, e0, {.50f, .41f, .29f}, 2);
                        vis_dirt.add_quad(sh0, sh1, e1, e0, {0.5f, v0}, {0.5f, v1}, {0, v1}, {0, v0}, 0x82);
                        col_mesh.quad(bm0, bm1, sh1, sh0, {.26f, .38f, .20f}, 5);
                        vis_skirt.add_quad(bm0, bm1, sh1, sh0, {0.6f, v0 * 0.25f}, {0.6f, v1 * 0.25f}, {0, v1 * 0.25f}, {0, v0 * 0.25f}, 0x7A);
                    }
                }

                if (!want_guardrail && !is_bridge_mode) continue;

                // Watertight 2.6 m tall, 1.0 m thick solid concrete barrier wall in collision:
                // inner face normal points strictly INWARD toward the road centerline so sweep_box
                // always pushes cars back onto the road (never outward off the edge!).
                const V3 wb0{e0[0], e0[1] - 0.4f, e0[2]}, wb1{e1[0], e1[1] - 0.4f, e1[2]};
                const V3 wt0{e0[0], e0[1] + 2.6f, e0[2]}, wt1{e1[0], e1[1] + 2.6f, e1[2]};
                const V3 wo0 = add(wt0, mul(out0, 1.0f)), wo1 = add(wt1, mul(out1, 1.0f));
                const V3 wob0 = add(wb0, mul(out0, 1.0f)), wob1 = add(wb1, mul(out1, 1.0f));
                if (side > 0) {
                    col_mesh.quad(wb0, wb1, wt1, wt0, wall_col);
                    col_mesh.quad(wt0, wt1, wo1, wo0, wall_col);
                    col_mesh.quad(wo0, wo1, wob1, wob0, wall_col);
                } else {
                    col_mesh.quad(wb0, wt0, wt1, wb1, wall_col);
                    col_mesh.quad(wt0, wo0, wo1, wt1, wall_col);
                    col_mesh.quad(wo0, wob0, wob1, wo1, wall_col);
                }
                ++res.highway_walls;

                // Visual 1.15 m concrete Jersey parapet (inner face, top cap, outer face)
                const V3 i0{e0[0], e0[1] + kParapetHeightM, e0[2]};
                const V3 i1{e1[0], e1[1] + kParapetHeightM, e1[2]};
                const V3 o0 = add(i0, mul(out0, kParapetWidthM));
                const V3 o1 = add(i1, mul(out1, kParapetWidthM));
                const V3 ob0 = add(e0, mul(out0, kParapetWidthM));
                const V3 ob1 = add(e1, mul(out1, kParapetWidthM));
                if (side > 0) {
                    vis_concrete.add_quad(e0, i0, i1, e1, {0, v0}, {0.3f, v0}, {0.3f, v1}, {0, v1}, 0x80);
                    vis_concrete.add_quad(i0, o0, o1, i1, {0, v0}, {0.2f, v0}, {0.2f, v1}, {0, v1}, 0x88);
                    vis_concrete.add_quad(o0, ob0, ob1, o1, {0.3f, v0}, {0, v0}, {0, v1}, {0.3f, v1}, 0x68);
                } else {
                    vis_concrete.add_quad(i0, e0, e1, i1, {0.3f, v0}, {0, v0}, {0, v1}, {0.3f, v1}, 0x80);
                    vis_concrete.add_quad(o0, i0, i1, o1, {0.2f, v0}, {0, v0}, {0, v1}, {0.2f, v1}, 0x88);
                    vis_concrete.add_quad(ob0, o0, o1, ob1, {0, v0}, {0.3f, v0}, {0.3f, v1}, {0, v1}, 0x68);
                }
            }
        }
    }

    // Emit continuous sculpted terrain triangles (ZERO hole-masking -> ZERO blue void gaps!)
    uint32_t terrain_tris = 0;
    for (int gz = 0; gz < kGridN; ++gz) {
        const float z0 = -extent + gz * g_step, z1 = z0 + g_step;
        for (int gx = 0; gx < kGridN; ++gx) {
            const float x0 = -extent + gx * g_step, x1 = x0 + g_step;
            const float mx = 0.5f * (x0 + x1), mz = 0.5f * (z0 + z1);

            const V3 a{x0, height_grid[gz * (kGridN + 1) + gx], z0};
            const V3 b{x0, height_grid[(gz + 1) * (kGridN + 1) + gx], z1};
            const V3 c{x1, height_grid[(gz + 1) * (kGridN + 1) + gx + 1], z1};
            const V3 d{x1, height_grid[gz * (kGridN + 1) + gx + 1], z0};
            const V3 n = norm(cross(sub(b, a), sub(c, a)));

            // Respect World Editor 4-layer surface paint override if present; otherwise classify by biome/slope
            const uint8_t painted = sample_editor_surf(mx, mz);
            bool is_rock = false, is_dirt = false;
            if (painted != 0xFFu) {
                is_rock = (painted == 14u);
                is_dirt = (painted == 2u);
            } else if (!is_blank_template) {
                is_rock = (std::abs(n[1]) < 0.89f) || (a[1] > 58.0f);
                is_dirt = !is_rock && (
                    std::hypot(mx + 1350.0f, mz - 1220.0f) < 310.0f ||   // Pocket 1: Stunt Quarry Dustbowl
                    std::hypot(mx - 1380.0f, mz + 420.0f)  < 280.0f ||   // Pocket 3: Wrecking Yard Bowl
                    std::hypot(mx + 1550.0f, mz + 450.0f)  < 340.0f ||   // Pocket 5: SW Dirt Dunes & Mud Bowls
                    (std::abs(mx - 150.0f) < 60.0f && mz < -1180.0f && mz > -1720.0f)  // Pocket 4: Dirt Shortcut Trail
                );
            }
            const uint8_t surf_id = (painted != 0xFFu) ? painted : (is_rock ? 14 : (is_dirt ? 2 : 5));
            const V3 col = is_rock ? V3{.46f, .44f, .40f} : (is_dirt ? V3{.52f, .41f, .28f} : V3{.26f, .38f, .20f});
            col_mesh.quad(a, b, c, d, col, surf_id);
            terrain_tris += 2;

            // Sunlit directional vertex shading (sun from SE sky) so rolling hills & mountains pop in 3D!
            const float sun = std::clamp(0.58f + 0.42f * (n[1] * 0.82f + n[0] * 0.35f + n[2] * 0.25f), 0.38f, 1.05f);
            const uint8_t shade = uint8_t(std::clamp(int(std::lround(sun * 136.0f)), 48, 148));
            const float uv_s = is_rock ? 0.0075f : 0.022f;
            const std::array<float, 2> uva{x0 * uv_s, z0 * uv_s}, uvb{x0 * uv_s, z1 * uv_s},
                                       uvc{x1 * uv_s, z1 * uv_s}, uvd{x1 * uv_s, z0 * uv_s};
            if (is_rock) vis_rock.add_quad(a, b, c, d, uva, uvb, uvc, uvd, shade);
            else if (is_dirt) vis_dirt.add_quad(a, b, c, d, uva, uvb, uvc, uvd, shade);
            else vis_skirt.add_quad(a, b, c, d, uva, uvb, uvc, uvd, shade);
        }
    }
    std::fprintf(stderr, "[open-world] continuous county terrain: %u drivable tris (0 hole-mask voids, %u portal snaps)\n",
                 terrain_tris, res.portal_snaps);

    // 4b. Authored Solid Play-Zone Structures (skipped on blank_template worlds):
    //     - Pocket 2 (NE): Ashland 1.0 km Paved Drag Strip + 120m Concrete Donut Skidpad (Y = +14.2 m)
    //     - Pocket 1 (NW): 4 Solid Parabolic Stunt Mega-Ramps (including one aimed over I-94!)
    if (!is_blank_template) {
        // 1.0 km Paved Drag Strip (x = 660..1660, z = 1310..1350, Y = 14.25m) + paved access ramp from US-169 North!
        const float dy = 14.25f;
        for (int i = 0; i < 40; ++i) {
            const float x0 = 660.0f + i * 25.0f, x1 = x0 + 25.0f;
            const V3 a{x0, dy, 1310.0f}, b{x0, dy, 1350.0f}, c{x1, dy, 1350.0f}, d{x1, dy, 1310.0f};
            col_mesh.quad(a, b, c, d, road_col, 0);
            vis_asphalt.add_quad(a, b, c, d, {0, float(i) * 2.5f}, {4.0f, float(i) * 2.5f},
                                 {4.0f, float(i + 1) * 2.5f}, {0, float(i + 1) * 2.5f}, 0x94);
        }
        // Paved entry road connecting US-169 North (320, 10.0, 1360) directly to Drag Strip west start (665, 14.25, 1330)
        for (int i = 0; i < 16; ++i) {
            const float u0 = float(i) / 16.0f, u1 = float(i + 1) / 16.0f;
            const float x0 = 320.0f + (665.0f - 320.0f) * u0, x1 = 320.0f + (665.0f - 320.0f) * u1;
            const float y0 = 10.0f + (dy - 10.0f) * u0, y1 = 10.0f + (dy - 10.0f) * u1;
            const float z0 = 1360.0f + (1330.0f - 1360.0f) * u0, z1 = 1360.0f + (1330.0f - 1360.0f) * u1;
            const V3 a{x0, y0, z0 - 11.0f}, b{x0, y0, z0 + 11.0f}, c{x1, y1, z1 + 11.0f}, d{x1, y1, z1 - 11.0f};
            col_mesh.quad(a, b, c, d, road_col, 0);
            vis_asphalt.add_quad(a, b, c, d, {0, u0 * 25.0f}, {2.2f, u0 * 25.0f}, {2.2f, u1 * 25.0f}, {0, u1 * 25.0f}, 0x92);
        }
        // Smooth Asphalt/Concrete Donut Skidpad & 32-Car Meet Plaza beside the Drag Strip
        for (int gz = 0; gz < 4; ++gz) {
            for (int gx = 0; gx < 6; ++gx) {
                const float x0 = 1040.0f + gx * 36.0f, x1 = x0 + 36.0f;
                const float z0 = 1180.0f + gz * 32.0f, z1 = z0 + 32.0f;
                const V3 a{x0, dy, z0}, b{x0, dy, z1}, c{x1, dy, z1}, d{x1, dy, z0};
                col_mesh.quad(a, b, c, d, wall_col, 0);
                vis_asphalt.add_quad(a, b, c, d, {0, 0}, {0, 2.0f}, {2.0f, 2.0f}, {2.0f, 0}, 0x86);
            }
        }
        // Solid Parabolic Mega-Ramps (Stunt Quarry NW + Wrecking Yard SE)
        auto add_mega_ramp = [&](float cx, float cz, float yaw_deg, float width, float length, float height) {
            const float gy = sample_terrain_y(cx, cz) - 0.3f;
            const double rad = yaw_deg * kPi / 180.0;
            const V3 fwd{float(std::sin(rad)), 0.0f, float(std::cos(rad))};
            const V3 right{fwd[2], 0.0f, -fwd[0]};
            const int segs = 8;
            for (int i = 0; i < segs; ++i) {
                const float u0 = float(i) / segs, u1 = float(i + 1) / segs;
                const float y0 = gy + height * u0 * u0, y1 = gy + height * u1 * u1;
                const V3 p0 = add({cx, y0, cz}, mul(fwd, (u0 - 0.5f) * length));
                const V3 p1 = add({cx, y1, cz}, mul(fwd, (u1 - 0.5f) * length));
                const V3 l0 = sub(p0, mul(right, width * 0.5f)), r0 = add(p0, mul(right, width * 0.5f));
                const V3 l1 = sub(p1, mul(right, width * 0.5f)), r1 = add(p1, mul(right, width * 0.5f));
                col_mesh.quad(l0, l1, r1, r0, {.65f, .52f, .28f}, 0);
                vis_concrete.add_quad(l0, l1, r1, r0, {0, u0 * 3}, {0, u1 * 3}, {2, u1 * 3}, {2, u0 * 3}, 0x94);
                // Side skirts down to ground
                const V3 bl0{l0[0], gy, l0[2]}, bl1{l1[0], gy, l1[2]};
                const V3 br0{r0[0], gy, r0[2]}, br1{r1[0], gy, r1[2]};
                vis_concrete.add_quad(l0, bl0, bl1, l1, {0, 0}, {0, 1}, {1, 1}, {1, 0}, 0x70);
                vis_concrete.add_quad(br0, r0, r1, br1, {0, 0}, {0, 1}, {1, 1}, {1, 0}, 0x70);
            }
        };
        add_mega_ramp(-1350.0f, 1180.0f,  15.0f, 16.0f, 44.0f, 9.5f);   // Stunt Quarry Center Mega-Ramp
        add_mega_ramp(-1240.0f, 1260.0f, 195.0f, 14.0f, 38.0f, 8.0f);   // Opposing Return Ramp
        add_mega_ramp(-1190.0f,  685.0f, 172.0f, 14.0f, 42.0f, 10.5f);  // Highway-Vault Ramp aimed OVER I-94!
        add_mega_ramp( 1380.0f, -420.0f,  45.0f, 14.0f, 34.0f, 7.0f);   // Wrecking Yard Chaos Jump
    }

    // 5. Commit Visual Highways, Sculpted Terrain, Retail Asset Harvester, 6 Play Pockets & AFTON Sky Dome
    if (want_visual) {
        std::fprintf(stderr, "[open-world] textures: %zu unique (%u duplicates eliminated)\n",
                     o.textures.size(), tex_dedup_hits);
        const uint32_t asphalt_mat  = pick_material(o, {"anoka_highway", "hwyrd1", "h-road1", "w-road1", "road2", "gp-road", "highway"});
        const uint32_t concrete_mat = pick_material(o, {"barrier2", "barrier", "conc", "c-conc1"});
        const uint32_t grass_mat    = pick_material(o, {"w-grass1", "outgrs", "grass2", "grass"});
        const uint32_t dirt_mat     = pick_material(o, {"dirt", "mud", "sand", "gravel", "track"}, grass_mat);
        const uint32_t rock_mat     = pick_material(o, {"f-rock", "cliff", "dirt01", "stone", "quarry"}, dirt_mat);

        std::fprintf(stderr, "[open-world] mats: asphalt=%s concrete=%s grass=%s dirt=%s rock=%s\n",
                     std::string(o.str_at(o.materials[asphalt_mat].name)).c_str(),
                     std::string(o.str_at(o.materials[concrete_mat].name)).c_str(),
                     std::string(o.str_at(o.materials[grass_mat].name)).c_str(),
                     std::string(o.str_at(o.materials[dirt_mat].name)).c_str(),
                     std::string(o.str_at(o.materials[rock_mat].name)).c_str());

        // Short grounded concrete bridge piers ONLY on true bridges/overpasses (4.5 m < clearance < 24 m)
        // ZERO 114 m stilt pillars!
        auto add_pier = [&](const V3& base_center, float top_y, const V3& tan, const V3& right) {
            const float r = 1.1f;
            const float y0 = base_center[1] - 1.5f, y1 = top_y;
            const float vh = std::max(0.5f, (y1 - y0) / 8.0f);
            const V3 c0 = add(sub(base_center, mul(right, r)), mul(tan, -r));
            const V3 c1 = add(add(base_center, mul(right, r)), mul(tan, -r));
            const V3 c2 = add(add(base_center, mul(right, r)), mul(tan, r));
            const V3 c3 = add(sub(base_center, mul(right, r)), mul(tan, r));
            const V3 b0{c0[0], y0, c0[2]}, b1{c1[0], y0, c1[2]}, b2{c2[0], y0, c2[2]}, b3{c3[0], y0, c3[2]};
            const V3 t0{c0[0], y1, c0[2]}, t1{c1[0], y1, c1[2]}, t2{c2[0], y1, c2[2]}, t3{c3[0], y1, c3[2]};
            vis_concrete.add_quad(b0, b1, t1, t0, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x74);
            vis_concrete.add_quad(b1, b2, t2, t1, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x68);
            vis_concrete.add_quad(b2, b3, t3, t2, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x74);
            vis_concrete.add_quad(b3, b0, t0, t3, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x68);
        };
        for (const HighwayRibbon& rb : ribbons) {
            const float total_arc = rb.stations.back().arc;
            for (float s = 45.0f; s < total_arc - 25.0f; s += 55.0f) {
                Station st = rb.stations.back();
                for (size_t i = 0; i + 1 < rb.stations.size(); ++i) {
                    if (rb.stations[i + 1].arc >= s) { st = rb.stations[i]; break; }
                }
                const float gy = sample_terrain_y(st.pos[0], st.pos[2]);
                const float top_y = st.pos[1] - kFasciaDepthM;
                const float clearance = top_y - gy;
                if (clearance < 4.5f || clearance > 24.0f) continue;
                const float hw = st.width * 0.5f;
                for (int side : {-1, 1}) {
                    const V3 p = add(st.pos, mul(st.right, float(side) * (hw - 2.2f)));
                    add_pier({p[0], gy, p[2]}, top_y, st.tan, st.right);
                    ++res.pillars;
                }
            }
        }

        const uint32_t road_mid = commit_static_model(o, "open_world_highways", "OpenWorldRoad",
                                                      {{asphalt_mat, vis_asphalt}, {concrete_mat, vis_concrete}});
        o.add_instance(road_mid, "open_world_highways", {0, 0, 0}, 0.0f, {1, 1, 1});

        const uint32_t terrain_mid = commit_static_model(o, "redwood_county_terrain", "static",
                                                         {{grass_mat, vis_skirt}, {dirt_mat, vis_dirt}, {rock_mat, vis_rock}});
        o.add_instance(terrain_mid, "redwood_county_terrain", {0, 0, 0}, 0.0f, {1, 1, 1});

        // ---- Retail Asset Harvester: discover & canonicalize props from all 14 .TRK files ----
        const uint32_t gr_src      = find_retail_model(o, {"guardral", "grail1", "grail2", "w-rail", "gmrail"}, 0.4f, 2.5f, 2.0f, 12.0f, 400);
        const uint32_t lmp_src     = find_retail_model(o, {"lpole1", "lpole5", "lpole", "light"}, 5.0f, 25.0f, 0.2f, 8.0f, 400);
        const uint32_t sgn_src     = find_retail_model(o, {"hwysign3", "hwysign1", "hwysign"}, 2.0f, 15.0f, 2.0f, 15.0f, 400);
        const uint32_t chev_src    = find_retail_model(o, {"arosign", "arrow", "signwarn", "sign"}, 1.0f, 6.0f, 0.5f, 5.0f, 250);
        const uint32_t tree_src    = find_retail_model(o, {"gtree1", "tree", "pine", "oak"}, 4.0f, 28.0f, 2.0f, 18.0f, 600);
        const uint32_t barn_src    = find_retail_model(o, {"barn-1", "barn", "diner", "silo", "garag", "shed", "house"}, 5.0f, 24.0f, 7.0f, 38.0f, 1500, 4.5f);
        const uint32_t trail_src   = find_retail_model(o, {"5-cab", "4-trail", "trail", "truck", "semi", "rv"}, 2.4f, 7.5f, 4.5f, 22.0f, 1000, 1.8f);
        const uint32_t barrel_src  = find_retail_model(o, {"h-barel1", "barel", "j-drum1", "drum", "bale"}, 0.6f, 3.0f, 0.4f, 4.0f, 250);
        const uint32_t tire_src    = find_retail_model(o, {"b-tire", "h-tire1", "tire"}, 0.6f, 3.0f, 0.6f, 6.0f, 300);
        const uint32_t billb_src   = find_retail_model(o, {"billb1", "billb2", "billb3", "billb"}, 3.0f, 18.0f, 4.0f, 22.0f, 500);

        KitAsset gr_kit, lmp_kit, sgn_kit, chev_kit, tree_kit, barn_kit, trail_kit, barrel_kit, tire_kit, billb_kit;
        if (gr_src     != A::kInvalid) gr_kit     = canonicalize_retail_model(o, gr_src,     "kit_guardrail", false);
        if (lmp_src    != A::kInvalid) lmp_kit    = canonicalize_retail_model(o, lmp_src,    "kit_lamp",      false);
        if (sgn_src    != A::kInvalid) sgn_kit    = canonicalize_retail_model(o, sgn_src,    "kit_sign",      true);
        if (chev_src   != A::kInvalid) chev_kit   = canonicalize_retail_model(o, chev_src,   "kit_chevron",   true);
        if (tree_src   != A::kInvalid) tree_kit   = canonicalize_retail_model(o, tree_src,   "kit_tree",      false);
        if (barn_src   != A::kInvalid) barn_kit   = canonicalize_retail_model(o, barn_src,   "kit_barn",      false);
        if (trail_src  != A::kInvalid) trail_kit  = canonicalize_retail_model(o, trail_src,  "kit_trailer",   false);
        if (barrel_src != A::kInvalid) barrel_kit = canonicalize_retail_model(o, barrel_src, "kit_barrel",    false);
        if (tire_src   != A::kInvalid) tire_kit   = canonicalize_retail_model(o, tire_src,   "kit_tire",      false);
        if (billb_src  != A::kInvalid) billb_kit  = canonicalize_retail_model(o, billb_src,  "kit_billboard", true);

        std::fprintf(stderr, "[open-world] harvested kit: tree=%s barn=%s trailer=%s barrel=%s tire=%s billb=%s chev=%s\n",
                     tree_kit.source_name.c_str(), barn_kit.source_name.c_str(), trail_kit.source_name.c_str(),
                     barrel_kit.source_name.c_str(), tire_kit.source_name.c_str(), billb_kit.source_name.c_str(),
                     chev_kit.source_name.c_str());

        // Fast deterministic PRNG for natural prop scatter
        uint64_t rng_state = 0x524544574F4F4431ULL;
        auto rng_u32 = [&]() -> uint32_t {
            rng_state = rng_state * 6364136223846793005ULL + 1442695040888963407ULL;
            return uint32_t(rng_state >> 32);
        };
        auto rng_f = [&](float lo, float hi) -> float {
            return lo + (float(rng_u32() & 0xFFFFu) / 65535.0f) * (hi - lo);
        };

        auto is_clear_of_roads = [&](float x, float z, float margin) -> bool {
            if (global_track_cells.find(global_cell_key(x, z)) != global_track_cells.end()) return false;
            for (const auto& ra : road_anchors) {
                const float d = std::hypot(x - ra.x, z - ra.z);
                if (d < ra.hw + margin) return false;
            }
            return true;
        };

        uint32_t pocket_props = 0;
        auto place_grounded = [&](const KitAsset& kit, const char* tag, float x, float z, float yaw, float scl = 1.0f) {
            if (kit.model_id == A::kInvalid) return;
            const float y = sample_terrain_y(x, z) - 0.15f;
            o.add_instance(kit.model_id, tag, {x, y, z}, yaw, {scl, scl, scl});
            ++pocket_props;
        };

        // ---- Place 3D Retail Highway Kit + 30 m Roadside Transition Strip along every ribbon ----
        for (const HighwayRibbon& rb : ribbons) {
            const float total_arc = rb.stations.back().arc;

            auto sample_at = [&](float target_arc) -> Station {
                for (size_t i = 0; i + 1 < rb.stations.size(); ++i) {
                    if (rb.stations[i + 1].arc >= target_arc) {
                        const float span = std::max(1e-4f, rb.stations[i + 1].arc - rb.stations[i].arc);
                        const float f = std::clamp((target_arc - rb.stations[i].arc) / span, 0.0f, 1.0f);
                        Station s;
                        for (int k = 0; k < 3; ++k) {
                            s.pos[k] = rb.stations[i].pos[k] + f * (rb.stations[i + 1].pos[k] - rb.stations[i].pos[k]);
                            s.tan[k] = rb.stations[i].tan[k] + f * (rb.stations[i + 1].tan[k] - rb.stations[i].tan[k]);
                        }
                        s.tan = norm(s.tan);
                        s.right = {s.tan[2], 0.0f, -s.tan[0]};
                        s.arc = target_arc;
                        s.width = rb.stations[i].width + f * (rb.stations[i + 1].width - rb.stations[i].width);
                        return s;
                    }
                }
                return rb.stations.back();
            };

            // Guardrails along both shoulders
            if (gr_kit.model_id != A::kInvalid && gr_kit.sz > 1.0f) {
                const float step = std::max(3.5f, gr_kit.sz * 0.96f);
                for (float s = step * 0.5f; s < total_arc - step * 0.5f; s += step) {
                    const Station st = sample_at(s);
                    const float hw = st.width * 0.5f;
                    const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                    for (int side : {-1, 1}) {
                        const V3 p = add(st.pos, mul(st.right, float(side) * (hw + 0.15f)));
                        if (in_opening(p, global_openings)) continue;
                        o.add_instance(gr_kit.model_id, "hwy_gr", {p[0], p[1] + 0.1f, p[2]}, yaw, {1, 1, 1});
                        ++res.guardrails;
                    }
                }
            }

            // Highway light poles
            if (lmp_kit.model_id != A::kInvalid) {
                for (float s = kLampSpacingM * 0.5f; s < total_arc - 20.0f; s += kLampSpacingM) {
                    const Station st = sample_at(s);
                    const float hw = st.width * 0.5f;
                    const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                    const int side = (int(s / kLampSpacingM) & 1) ? 1 : -1;
                    const V3 p = add(st.pos, mul(st.right, float(side) * (hw + kParapetWidthM + 0.6f)));
                    if (in_opening(p, global_openings)) continue;
                    o.add_instance(lmp_kit.model_id, "hwy_lamp", p, yaw + (side > 0 ? -90.0f : 90.0f), {1, 1, 1});
                    ++res.lamps;
                }
            }

            // 2-Stage Exit Signs (150 m + 45 m ahead of ends)
            if (!rb.is_ring && sgn_kit.model_id != A::kInvalid && total_arc > 180.0f) {
                for (float back : {150.0f, 45.0f}) {
                    const Station st = sample_at(total_arc - back);
                    const float hw = st.width * 0.5f;
                    const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                    const V3 p = add(st.pos, mul(st.right, hw + 2.8f));
                    o.add_instance(sgn_kit.model_id, "hwy_sign_" + rb.name, p, yaw, {1, 1, 1});
                    ++res.signs;
                }
            }

            // Curvature-driven Corner Chevrons & Tire Stacks + 30 m Roadside Framing (trees/billboards/barrels)
            for (float s = 40.0f; s < total_arc - 40.0f; s += 55.0f) {
                const Station st = sample_at(s);
                const Station st_prev = sample_at(std::max(0.0f, s - 22.0f));
                const Station st_next = sample_at(std::min(total_arc, s + 22.0f));
                const float turn = st_prev.tan[0] * st_next.tan[2] - st_prev.tan[2] * st_next.tan[0];
                const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                const float hw = st.width * 0.5f;
                if (std::abs(turn) > 0.14f) {
                    const int out_side = (turn > 0.0f) ? -1 : 1;
                    const V3 cp = add(st.pos, mul(st.right, float(out_side) * (hw + 2.2f)));
                    if (!in_opening(cp, global_openings)) {
                        if (chev_kit.model_id != A::kInvalid)
                            o.add_instance(chev_kit.model_id, "hwy_chev", cp, yaw + (out_side > 0 ? -90.0f : 90.0f), {1, 1, 1});
                        if (tire_kit.model_id != A::kInvalid)
                            o.add_instance(tire_kit.model_id, "hwy_tire", add(st.pos, mul(st.right, float(out_side) * (hw + 1.4f))), yaw, {1, 1, 1});
                        ++pocket_props;
                    }
                }
                // 15-30 m Roadside Tree & Billboard Framing (optical speed sense at 140 mph!)
                for (int side : {-1, 1}) {
                    const float dist = rng_f(14.0f, 34.0f);
                    const V3 tp = add(st.pos, mul(st.right, float(side) * (hw + dist)));
                    if (!is_clear_of_roads(tp[0], tp[2], 8.0f)) continue;
                    const uint32_t roll = rng_u32() % 10;
                    if (roll < 7) {
                        place_grounded(tree_kit, "road_tree", tp[0], tp[2], rng_f(0, 360), rng_f(0.85f, 1.35f));
                    } else if (roll == 7 && billb_kit.model_id != A::kInvalid) {
                        place_grounded(billb_kit, "road_billb", tp[0], tp[2], yaw + (side > 0 ? -75.0f : 75.0f), 1.0f);
                    } else if (roll == 8 && barrel_kit.model_id != A::kInvalid) {
                        place_grounded(barrel_kit, "road_barrel", tp[0], tp[2], rng_f(0, 360), 1.0f);
                    }
                }
            }
        }

        // ---- Populate ALL 6 Enclosed Play-Zone Pockets (Zero Dead Space — Forza / BeamNG Sandbox!) ----
        if (!is_blank_template) {
        // Pocket 1 (NW Stunt Quarry & Mega-Ramp Park): rows of jump trailers, tire stacks, barrels, billboards
        for (int i = 0; i < 6; ++i) {
            place_grounded(trail_kit, "stunt_jump_trailer", -1335.0f + i * 7.5f, 1225.0f + i * 2.0f, 105.0f, 1.0f);
        }
        for (int i = 0; i < 18; ++i) {
            const float ang = float(i) * 0.35f;
            place_grounded(tire_kit, "quarry_tire", -1350.0f + std::cos(ang) * 140.0f, 1220.0f + std::sin(ang) * 140.0f, ang * 57.3f, 1.1f);
            place_grounded(barrel_kit, "quarry_barrel", -1350.0f + std::cos(ang + 0.15f) * 95.0f, 1220.0f + std::sin(ang + 0.15f) * 95.0f, rng_f(0, 360), 1.0f);
        }
        place_grounded(billb_kit, "quarry_billb", -1420.0f, 1340.0f, 15.0f, 1.15f);

        // Pocket 2 (NE 1.0 km Drag Strip & Car Meet Plaza): light towers, meet barns, parked rigs, billboards
        for (int i = 0; i < 12; ++i) {
            const float lx = 700.0f + i * 85.0f;
            o.add_instance(lmp_kit.model_id, "drag_lamp", {lx, 14.2f, 1306.0f}, 0.0f, {1, 1, 1});
            o.add_instance(lmp_kit.model_id, "drag_lamp", {lx, 14.2f, 1354.0f}, 180.0f, {1, 1, 1});
            pocket_props += 2;
        }
        place_grounded(barn_kit, "meet_diner_barn", 1150.0f, 1145.0f, 0.0f, 1.0f);
        for (int i = 0; i < 5; ++i) {
            place_grounded(trail_kit, "meet_parked_rig", 980.0f + i * 22.0f, 1158.0f, 25.0f, 1.0f);
        }
        place_grounded(billb_kit, "drag_start_billb", 650.0f, 1360.0f, 90.0f, 1.15f);

        // Pocket 3 (SE Wrecking Yard & Figure-8 Chaos Bowl): wrecked trailer stacks, tire chicanes, barrel pyramids
        for (int i = 0; i < 12; ++i) {
            const float ang = float(i) * (2.0f * float(kPi) / 12.0f);
            place_grounded(trail_kit, "wreck_trailer", 1380.0f + std::cos(ang) * 165.0f, -420.0f + std::sin(ang) * 165.0f, rng_f(0, 360), 1.0f);
            place_grounded(tire_kit, "wreck_tire", 1380.0f + std::cos(ang) * 85.0f, -420.0f + std::sin(ang) * 85.0f, rng_f(0, 360), 1.15f);
            place_grounded(barrel_kit, "wreck_barrel", 1380.0f + std::cos(ang + 0.2f) * 55.0f, -420.0f + std::sin(ang + 0.2f) * 55.0f, rng_f(0, 360), 1.0f);
        }
        place_grounded(barn_kit, "wreck_shed", 1560.0f, -290.0f, 210.0f, 1.0f);

        // Pocket 4 (S Pine Forest Shortcut Trails & Midwest Farmstead): dense tree groves + red barns + barrels
        for (int i = 0; i < 240; ++i) {
            const float tx = rng_f(-220.0f, 760.0f), tz = rng_f(-1820.0f, -1180.0f);
            // Keep 26 m wide dirt shortcut trail clear down x = 150!
            if (std::abs(tx - 150.0f) < 26.0f) continue;
            if (!is_clear_of_roads(tx, tz, 12.0f)) continue;
            place_grounded(tree_kit, "forest_pine", tx, tz, rng_f(0, 360), rng_f(0.85f, 1.45f));
        }
        place_grounded(barn_kit, "south_farm_barn", 420.0f, -1520.0f, 40.0f, 1.0f);
        for (int i = 0; i < 12; ++i)
            place_grounded(barrel_kit, "south_farm_bale", 410.0f + rng_f(-35, 35), -1480.0f + rng_f(-25, 25), rng_f(0, 360), 1.0f);

        // Pocket 5 (SW Rolling Dirt Dunes & Mud Bowls) & Pocket 6 (W I-94 Truck Stop & Farm Machinery Run)
        for (int i = 0; i < 180; ++i) {
            const float tx = rng_f(-2150.0f, -1080.0f), tz = rng_f(-1250.0f, 450.0f);
            if (!is_clear_of_roads(tx, tz, 14.0f)) continue;
            if (i % 25 == 0) place_grounded(barn_kit, "west_farm_barn", tx, tz, rng_f(0, 360), 1.0f);
            else if (i % 18 == 0) place_grounded(trail_kit, "west_truck_stop", tx, tz, rng_f(0, 360), 1.0f);
            else if (i % 9 == 0) place_grounded(barrel_kit, "west_hay_barrel", tx, tz, rng_f(0, 360), 1.0f);
            else place_grounded(tree_kit, "west_ridge_tree", tx, tz, rng_f(0, 360), rng_f(0.85f, 1.4f));
        }

        // County-Wide Clustered Pine Forest Groves (120 groves x 12-22 trees = ~2,000 lush clustered pines!)
        for (int g = 0; g < 120; ++g) {
            const float gx = rng_f(-3500.0f, 3300.0f), gz = rng_f(-3100.0f, 3300.0f);
            if (!is_clear_of_roads(gx, gz, 38.0f)) continue;
            if (gx > 540.0f && gx < 1780.0f && gz > 1060.0f && gz < 1600.0f) continue;  // Drag Strip & Meet Plaza
            if (std::hypot(gx - 3550.0f, gz + 1050.0f) < 620.0f) continue;              // Sunken NTEXAS bowl
            const int n_trees = 12 + int(rng_u32() % 11);
            for (int t = 0; t < n_trees; ++t) {
                const float ang = rng_f(0.0f, 6.28318f);
                const float rad = rng_f(4.0f, 78.0f);
                const float tx = gx + std::cos(ang) * rad, tz = gz + std::sin(ang) * rad;
                if (!is_clear_of_roads(tx, tz, 18.0f)) continue;
                place_grounded(tree_kit, "county_grove_tree", tx, tz, rng_f(0, 360), rng_f(0.85f, 1.65f));
            }
        }
        }  // !is_blank_template

        // ---- World Editor Custom Placed & Scattered Retail Props ----
        if (layout.contains("custom_props") && layout["custom_props"].is_array()) {
            auto kit_for_cat = [&](const std::string& cat) -> const KitAsset* {
                if (cat == "barriers")   return &gr_kit;
                if (cat == "trees")      return &tree_kit;
                if (cat == "barns")      return &barn_kit;
                if (cat == "trailers")   return &trail_kit;
                if (cat == "tires")      return &tire_kit;
                if (cat == "barrels" || cat == "haybales") return &barrel_kit;
                if (cat == "billboards") return &billb_kit;
                if (cat == "lamps")      return &lmp_kit;
                if (cat == "signs")      return &sgn_kit;
                return &barrel_kit;
            };
            for (const Json& cp : layout["custom_props"]) {
                const std::string cat = cp.value("category", "barrels");
                const std::string col_cls = cp.value("collision_class", "smashable");
                const float px = cp["pos"][0].get<float>();
                const float pz = cp["pos"][2].get<float>();
                const float py = cp.value("ground_snap", true) ? (sample_terrain_y(px, pz) - 0.15f) : cp["pos"][1].get<float>();
                const float yaw = cp.value("yaw_deg", 0.0f);
                const float scl = cp.value("scale", 1.0f);
                if (cat == "ramps") {
                    // Solid parabolic jump ramp placed from the editor
                    const double rad = yaw * kPi / 180.0;
                    const V3 fwd{float(std::sin(rad)), 0.0f, float(std::cos(rad))};
                    const V3 right{fwd[2], 0.0f, -fwd[0]};
                    const float rw = 12.0f * scl, rl = 28.0f * scl, rh = 5.5f * scl;
                    for (int si = 0; si < 6; ++si) {
                        const float u0 = float(si) / 6.0f, u1 = float(si + 1) / 6.0f;
                        const V3 p0 = add({px, py + rh * u0 * u0, pz}, mul(fwd, (u0 - 0.5f) * rl));
                        const V3 p1 = add({px, py + rh * u1 * u1, pz}, mul(fwd, (u1 - 0.5f) * rl));
                        const V3 l0 = sub(p0, mul(right, rw * 0.5f)), r0 = add(p0, mul(right, rw * 0.5f));
                        const V3 l1 = sub(p1, mul(right, rw * 0.5f)), r1 = add(p1, mul(right, rw * 0.5f));
                        if (col_cls == "solid") col_mesh.quad(l0, l1, r1, r0, {.65f, .52f, .28f}, 0);
                        vis_concrete.add_quad(l0, l1, r1, r0, {0, u0 * 2}, {0, u1 * 2}, {2, u1 * 2}, {2, u0 * 2}, 0x94);
                    }
                    ++pocket_props;
                } else {
                    const KitAsset* kit = kit_for_cat(cat);
                    if (kit && kit->model_id != A::kInvalid) {
                        o.add_instance(kit->model_id, "ed_" + cat, {px, py, pz}, yaw, {scl, scl, scl});
                        ++pocket_props;
                        if (col_cls == "solid") {
                            // Emit a matching solid AABB collision block for SOLID-tagged props
                            const float hx = std::max(1.2f, kit->sx * 0.5f * scl);
                            const float hy = std::max(1.5f, kit->sy * scl);
                            const float hz = std::max(1.2f, kit->sz * 0.5f * scl);
                            const V3 b0{px - hx, py, pz - hz}, b1{px + hx, py, pz - hz},
                                     b2{px + hx, py, pz + hz}, b3{px - hx, py, pz + hz};
                            const V3 t0{px - hx, py + hy, pz - hz}, t1{px + hx, py + hy, pz - hz},
                                     t2{px + hx, py + hy, pz + hz}, t3{px - hx, py + hy, pz + hz};
                            col_mesh.quad(b0, b1, t1, t0, wall_col);
                            col_mesh.quad(b1, b2, t2, t1, wall_col);
                            col_mesh.quad(b2, b3, t3, t2, wall_col);
                            col_mesh.quad(b3, b0, t0, t3, wall_col);
                            col_mesh.quad(t0, t1, t2, t3, wall_col);
                        }
                    }
                }
            }
        }
        std::fprintf(stderr, "[open-world] placed %u authored pocket + roadside + forest + editor retail props\n", pocket_props);

        // Install scaled retail AFTON.TRK sky dome
        if (!disc_root.empty()) res.sky_tris = append_afton_sky_dome(o, disc_root);
    }

    // 6. Build 32-bit BVH Collision FIRST so we can ground-snap ALL unified road nodes & spawns!
    CompileInput in;
    if (want_visual) in.visual_track = "OPEN_WORLD";
    in.title = layout.value("world_name", "EOD_OPEN_WORLD");
    in.author = "Open World stitcher";
    in.base_arena = "EMPTYT_1";
    in.replace_retail_spawns = true;
    in.positions_xyz = col_mesh.pos.data();
    in.colors_rgb = col_mesh.col.data();
    in.vertex_count = uint32_t(col_mesh.pos.size() / 3);
    in.indices = col_mesh.idx.data();
    in.index_count = uint32_t(col_mesh.idx.size());
    in.tri_surfaces = col_mesh.surf.data();

    eod::physics::CustomMapCollision ground;
    std::vector<eod::physics::MapPoint> verts(in.vertex_count);
    for (uint32_t i = 0; i < in.vertex_count; ++i)
        verts[i] = {col_mesh.pos[i * 3], col_mesh.pos[i * 3 + 1], col_mesh.pos[i * 3 + 2]};
    if (!ground.build(verts, col_mesh.idx, col_mesh.surf)) {
        res.error = "collision build failed";
        return res;
    }

    // Quick built-in QA seam/void/clip audit along every constructed ribbon
    for (const HighwayRibbon& rb : ribbons) {
        float prev_hy = 0.0f;
        bool has_prev = false;
        for (const Station& st : rb.stations) {
            eod::physics::MapContact hit{};
            if (ground.ground({st.pos[0], st.pos[1] + 1.5f, st.pos[2]}, st.pos[1] - 4.0f, hit)) {
                if ((hit.surface == 5u || hit.surface == 14u) && hit.point[1] > st.pos[1] + 0.15f) {
                    ++res.terrain_clips;
                }
                if (has_prev) {
                    res.worst_seam_step_m = std::max(res.worst_seam_step_m, std::abs(hit.point[1] - prev_hy));
                }
                prev_hy = hit.point[1];
                has_prev = true;
            } else {
                ++res.void_gaps;
                has_prev = false;
            }
        }
    }

    // 6b. Build Unified Dual-Lane Highway Road Node Graph + Stitch Interchanges & Track Portals -> OPEN_WORLD-world-9.eodtrack
    if (want_visual) {
        using namespace eod::open_world_graph;
        const uint32_t hwy_node_start = uint32_t(o.route_nodes.size());

        // Trace ALL constructed highways, ramps, and connectors with directional dual-lane RouteNodes
        for (const HighwayRibbon& rb : ribbons) {
            if (rb.stations.size() < 2) continue;
            const bool is_interstate = contains_ci(rb.name, "I-94");
            const bool is_ramp = contains_ci(rb.name, "RAMP") || contains_ci(rb.name, "CLOVERLEAF") || contains_ci(rb.name, "SPIRAL");
            const bool is_touge = contains_ci(rb.name, "TOUGE") || contains_ci(rb.name, "CREST");
            const uint32_t base_flags = RN_PAVED | (is_interstate ? RN_INTERSTATE : 0u) |
                                        (is_ramp ? RN_RAMP : 0u) | (is_touge ? RN_TOUGE : 0u);
            const float total_arc = rb.stations.back().arc;

            auto sample_at = [&](float target_arc) -> Station {
                for (size_t i = 0; i + 1 < rb.stations.size(); ++i) {
                    if (rb.stations[i + 1].arc >= target_arc) {
                        const float span = std::max(1e-4f, rb.stations[i + 1].arc - rb.stations[i].arc);
                        const float f = std::clamp((target_arc - rb.stations[i].arc) / span, 0.0f, 1.0f);
                        Station s;
                        for (int k = 0; k < 3; ++k) {
                            s.pos[k] = rb.stations[i].pos[k] + f * (rb.stations[i + 1].pos[k] - rb.stations[i].pos[k]);
                            s.tan[k] = rb.stations[i].tan[k] + f * (rb.stations[i + 1].tan[k] - rb.stations[i].tan[k]);
                        }
                        s.tan = norm(s.tan);
                        s.right = {s.tan[2], 0.0f, -s.tan[0]};
                        s.arc = target_arc;
                        s.width = rb.stations[i].width + f * (rb.stations[i + 1].width - rb.stations[i].width);
                        return s;
                    }
                }
                return rb.stations.back();
            };

            // Adaptive sampling: 16 m on straights, 9 m in hairpins/ramps
            std::vector<float> arcs;
            for (float s = 4.0f; s < total_arc - 4.0f; ) {
                arcs.push_back(s);
                const Station sp = sample_at(std::max(0.0f, s - 12.0f));
                const Station sn = sample_at(std::min(total_arc, s + 12.0f));
                const float turn = std::abs(sp.tan[0] * sn.tan[2] - sp.tan[2] * sn.tan[0]);
                const float step = (is_ramp || is_touge || turn > 0.08f) ? 9.5f : 16.5f;
                s += step;
            }
            if (arcs.size() < 2) continue;

            // Emit Forward (+0.26 * width) and Reverse (-0.26 * width) directional lanes
            for (int dir : {1, -1}) {
                const uint32_t first_node = uint32_t(o.route_nodes.size());
                float cum_len = 0.0f;
                V3 prev_p{};
                for (size_t k = 0; k < arcs.size(); ++k) {
                    const size_t idx = (dir > 0) ? k : (arcs.size() - 1 - k);
                    const float s = arcs[idx];
                    const Station st = sample_at(s);
                    const Station sp = sample_at(std::max(0.0f, s - 16.0f));
                    const Station sn = sample_at(std::min(total_arc, s + 16.0f));
                    // Estimate local curvature kappa = |delta_tan| / 32m
                    const float dtx = sn.tan[0] - sp.tan[0], dtz = sn.tan[2] - sp.tan[2];
                    const float kappa = std::hypot(dtx, dtz) / 32.0f;
                    // Curvature-derived speed limit: v = sqrt(a_lat / kappa), a_lat ~ 8.5 m/s^2
                    const float base_max = is_interstate ? 50.0f : (is_ramp ? 22.0f : (is_touge ? 28.0f : 38.0f));
                    const float curv_v = (kappa > 1e-4f) ? std::sqrt(8.5f / kappa) : base_max;
                    const float speed_mps = std::clamp(curv_v, 12.0f, base_max);

                    // Right-hand drive lane offset (+/-0.26 * road_width)
                    const float lat = float(dir) * 0.26f * st.width;
                    V3 p = add(st.pos, mul(st.right, lat));
                    // Ground-snap onto exact BVH road surface
                    eod::physics::MapContact hit{};
                    if (ground.ground({p[0], p[1] + 2.5f, p[2]}, p[1] - 6.0f, hit)) p[1] = hit.point[1];

                    const float seg_l = (k > 0) ? std::hypot(p[0] - prev_p[0], p[2] - prev_p[2]) : 0.0f;
                    cum_len += seg_l;
                    prev_p = p;

                    A::RouteNode rn{};
                    rn.pos[0] = p[0]; rn.pos[1] = p[1]; rn.pos[2] = p[2];
                    rn.tangent[0] = st.tan[0] * float(dir);
                    rn.tangent[1] = 0.0f;
                    rn.tangent[2] = st.tan[2] * float(dir);
                    rn.segment_length = seg_l;
                    rn.cumulative_length = cum_len;
                    rn.width = st.width * 0.48f;  // generous lane + shoulder half-width for passing
                    rn.lanes = pack_node_meta(is_interstate ? 4 : 2, 0, speed_mps);
                    rn.retail_index = uint32_t(k);
                    rn.flags = base_flags | (dir < 0 ? RN_REVERSE_LN : 0u);
                    o.route_nodes.push_back(rn);
                    o.route_adj.emplace_back();
                }
                const uint32_t n_added = uint32_t(o.route_nodes.size()) - first_node;
                for (uint32_t k = 0; k + 1 < n_added; ++k) {
                    o.route_adj[first_node + k].push_back(first_node + k + 1);
                }
                if (rb.is_ring && n_added >= 3) {
                    o.route_adj[first_node + n_added - 1].push_back(first_node);
                }
                A::RouteLine rl{};
                rl.name = o.add_string(rb.name + (dir > 0 ? "_FWD" : "_REV"));
                rl.first_node = first_node;
                rl.node_count = n_added;
                rl.flags = rb.is_ring ? 4u : 0u;
                rl.lap_length = cum_len;
                o.route_lines.push_back(rl);
            }
        }

        // Ground-snap all lifted retail track nodes too
        for (uint32_t i = 0; i < hwy_node_start; ++i) {
            auto& rn = o.route_nodes[i];
            eod::physics::MapContact hit{};
            if (ground.ground({rn.pos[0], rn.pos[1] + 3.0f, rn.pos[2]}, rn.pos[1] - 8.0f, hit)) {
                rn.pos[1] = hit.point[1];
            }
        }

        // Stitch interchanges & track portals using spatial hash (50 m cells), filtering >115 deg turns!
        // Build 50 m spatial grid over all nodes
        std::map<std::pair<int, int>, std::vector<uint32_t>> node_grid;
        auto ncell = [](float x, float z) -> std::pair<int, int> {
            return {int(std::floor(x / 50.0f)), int(std::floor(z / 50.0f))};
        };
        // Track which RouteLine owns each node so we only cross-stitch DIFFERENT lines
        std::vector<uint32_t> node_line(o.route_nodes.size(), 0);
        for (uint32_t li = 0; li < o.route_lines.size(); ++li) {
            const auto& rl = o.route_lines[li];
            for (uint32_t k = 0; k < rl.node_count; ++k) {
                if (rl.first_node + k < node_line.size()) node_line[rl.first_node + k] = li;
            }
        }
        for (uint32_t i = 0; i < o.route_nodes.size(); ++i) {
            node_grid[ncell(o.route_nodes[i].pos[0], o.route_nodes[i].pos[2])].push_back(i);
        }

        uint32_t junction_links = 0;
        for (uint32_t i = 0; i < o.route_nodes.size(); ++i) {
            const auto& a = o.route_nodes[i];
            const bool a_is_hwy = (i >= hwy_node_start);
            const bool a_is_end = o.route_adj[i].empty();
            const float search_r = a_is_end ? 85.0f : 42.0f;
            const auto [cx0, cz0] = ncell(a.pos[0], a.pos[2]);
            const int rad = a_is_end ? 2 : 1;
            std::unordered_map<uint32_t, std::pair<float, uint32_t>> best_per_line;  // line -> (dist2, target_node)
            for (int dz = -rad; dz <= rad; ++dz) {
                for (int dx = -rad; dx <= rad; ++dx) {
                    auto it = node_grid.find({cx0 + dx, cz0 + dz});
                    if (it == node_grid.end()) continue;
                    for (uint32_t j : it->second) {
                        if (j == i || node_line[j] == node_line[i]) continue;
                        const auto& b = o.route_nodes[j];
                        const bool b_is_hwy = (j >= hwy_node_start);
                        // Don't cross-stitch two different tracks directly (only hwy<->hwy or hwy<->track)
                        if (!a_is_hwy && !b_is_hwy) continue;
                        const float dy = std::abs(b.pos[1] - a.pos[1]);
                        if (dy > 6.5f) continue;  // respect stacked overpasses (I-94 +12m vs US-169 0m)!
                        const float ddx = b.pos[0] - a.pos[0], ddz = b.pos[2] - a.pos[2];
                        const float d2 = ddx * ddx + ddz * ddz;
                        if (d2 < 9.0f || d2 > search_r * search_r) continue;
                        const float d = std::sqrt(d2);
                        const float dirx = ddx / d, dirz = ddz / d;
                        const float dot_a = a.tangent[0] * dirx + a.tangent[2] * dirz;
                        const float dot_b = dirx * b.tangent[0] + dirz * b.tangent[2];
                        // Filter turns > 115 deg (cos(115 deg) = -0.4226)
                        if (dot_a < -0.42f || dot_b < -0.42f) continue;
                        const uint32_t bl = node_line[j];
                        auto bit = best_per_line.find(bl);
                        if (bit == best_per_line.end() || d2 < bit->second.first) {
                            best_per_line[bl] = {d2, j};
                        }
                    }
                }
            }
            for (const auto& [bl, pair] : best_per_line) {
                const uint32_t target = pair.second;
                auto& adj = o.route_adj[i];
                if (std::find(adj.begin(), adj.end(), target) == adj.end() && adj.size() < 4) {
                    adj.push_back(target);
                    ++junction_links;
                }
            }
            if (o.route_adj[i].size() >= 2) o.route_nodes[i].flags |= RN_JUNCTION;
        }

        // Explicitly stitch every region (HOMEBASE + all 13 outer tracks) bidirectionally to its nearest
        // highway/connector node so A*/BFS can route seamlessly between HOMEBASE and all 13 outer tracks!
        for (const Json& r : layout["regions"]) {
            const uint8_t reg_id = uint8_t(r.value("region_id", 0));
            if (reg_id == 0) continue;
            // Collect all anchor points for this region (portal + cutout volumes, e.g. all 4 Homebase exits)
            std::vector<V3> anchors;
            if (r.contains("portal") && r["portal"].contains("world_pos")) {
                anchors.push_back({r["portal"]["world_pos"][0].get<float>(),
                                   r["portal"]["world_pos"][1].get<float>(),
                                   r["portal"]["world_pos"][2].get<float>()});
            }
            for (const Json& cv : r.value("cutout_volumes", Json::array())) {
                anchors.push_back({cv["center"][0].get<float>(), cv["center"][1].get<float>(), cv["center"][2].get<float>()});
            }
            for (const V3& anc : anchors) {
                uint32_t best_reg = A::kInvalid, best_hwy_out = A::kInvalid, best_hwy_in = A::kInvalid;
                float d_reg = 1e18f, d_hout = 1e18f, d_hin = 1e18f;
                for (uint32_t i = 0; i < hwy_node_start; ++i) {
                    if (unpack_region_id(o.route_nodes[i].lanes) != reg_id) continue;
                    const float d2 = std::pow(o.route_nodes[i].pos[0] - anc[0], 2.0f) +
                                     std::pow(o.route_nodes[i].pos[2] - anc[2], 2.0f);
                    if (d2 < d_reg) { d_reg = d2; best_reg = i; }
                }
                for (uint32_t i = hwy_node_start; i < o.route_nodes.size(); ++i) {
                    const float d2 = std::pow(o.route_nodes[i].pos[0] - anc[0], 2.0f) +
                                     std::pow(o.route_nodes[i].pos[2] - anc[2], 2.0f);
                    if ((o.route_nodes[i].flags & RN_REVERSE_LN) == 0u) {
                        if (d2 < d_hout) { d_hout = d2; best_hwy_out = i; }
                    } else {
                        if (d2 < d_hin) { d_hin = d2; best_hwy_in = i; }
                    }
                }
                auto link_if = [&](uint32_t u, uint32_t v) {
                    if (u == A::kInvalid || v == A::kInvalid || u == v) return;
                    auto& adj = o.route_adj[u];
                    if (std::find(adj.begin(), adj.end(), v) == adj.end()) {
                        adj.push_back(v);
                        o.route_nodes[u].flags |= RN_JUNCTION;
                        ++junction_links;
                    }
                };
                link_if(best_reg, best_hwy_out);
                link_if(best_reg, best_hwy_in);
                link_if(best_hwy_out, best_reg);
                link_if(best_hwy_in, best_reg);
            }
        }

        // Guarantee ZERO dead-end traps: any node still with 0 outgoing links connects to nearest valid node
        uint32_t rescued = 0;
        for (uint32_t i = 0; i < o.route_nodes.size(); ++i) {
            if (!o.route_adj[i].empty()) continue;
            const auto& a = o.route_nodes[i];
            float best_d2 = 1e18f;
            uint32_t best_j = A::kInvalid;
            const auto [cx0, cz0] = ncell(a.pos[0], a.pos[2]);
            for (int dz = -3; dz <= 3; ++dz) {
                for (int dx = -3; dx <= 3; ++dx) {
                    auto it = node_grid.find({cx0 + dx, cz0 + dz});
                    if (it == node_grid.end()) continue;
                    for (uint32_t j : it->second) {
                        if (j == i || o.route_adj[j].empty()) continue;
                        const auto& b = o.route_nodes[j];
                        if (std::abs(b.pos[1] - a.pos[1]) > 8.0f) continue;
                        const float ddx = b.pos[0] - a.pos[0], ddz = b.pos[2] - a.pos[2];
                        const float d2 = ddx * ddx + ddz * ddz;
                        if (d2 > 4.0f && d2 < best_d2) { best_d2 = d2; best_j = j; }
                    }
                }
            }
            if (best_j != A::kInvalid) { o.route_adj[i].push_back(best_j); ++rescued; }
        }

        // Emit World Editor placeable Ambient Venue Arenas (Figure-8 Jump, Suicide Race, Oval, Demolition, Cruise)
        if (layout.contains("ambient_arenas") && layout["ambient_arenas"].is_array()) {
            uint8_t next_reg = 40;
            for (const Json& ar : layout["ambient_arenas"]) {
                const std::string aname = ar.value("name", "CUSTOM_ARENA");
                const std::string kind = ar.value("event_kind", "figure8_jump");
                const float cx = ar["center"][0].get<float>();
                const float cy = ar["center"][1].get<float>();
                const float cz = ar["center"][2].get<float>();
                const float rad = std::clamp(ar.value("radius_m", 95.0f), 35.0f, 350.0f);
                const bool is_fig8 = (kind == "figure8_jump");
                const bool is_suicide = (kind == "suicide_race");
                const uint32_t first_node = uint32_t(o.route_nodes.size());
                const int n_pts = 32;
                float cum_len = 0.0f;
                V3 prev_p{};
                for (int k = 0; k < n_pts; ++k) {
                    const float t = float(k) / float(n_pts) * 2.0f * float(kPi);
                    float px = cx + rad * std::cos(t);
                    float pz = cz + (is_fig8 ? (rad * 0.55f * std::sin(2.0f * t)) : (rad * 0.65f * std::sin(t)));
                    const float t_next = float((k + 1) % n_pts) / float(n_pts) * 2.0f * float(kPi);
                    float nx = cx + rad * std::cos(t_next);
                    float nz = cz + (is_fig8 ? (rad * 0.55f * std::sin(2.0f * t_next)) : (rad * 0.65f * std::sin(t_next)));
                    float py = cy;
                    eod::physics::MapContact hit{};
                    if (ground.ground({px, py + 15.0f, pz}, py - 40.0f, hit)) py = hit.point[1];
                    const V3 tan = norm({nx - px, 0.0f, nz - pz});
                    const float seg_l = (k > 0) ? std::hypot(px - prev_p[0], pz - prev_p[2]) : 0.0f;
                    cum_len += seg_l;
                    prev_p = {px, py, pz};
                    A::RouteNode rn{};
                    rn.pos[0] = px; rn.pos[1] = py; rn.pos[2] = pz;
                    rn.tangent[0] = tan[0]; rn.tangent[1] = 0.0f; rn.tangent[2] = tan[2];
                    rn.segment_length = seg_l;
                    rn.cumulative_length = cum_len;
                    rn.width = 14.0f;
                    rn.lanes = pack_node_meta(2, next_reg, 30.0f);
                    rn.flags = RN_PAVED | RN_VENUE_LOOP | (is_suicide ? RN_SUICIDE_REV : 0u);
                    o.route_nodes.push_back(rn);
                    o.route_adj.push_back({first_node + uint32_t((k + 1) % n_pts)});
                }
                A::RouteLine rl{};
                rl.name = o.add_string("ARENA_" + aname);
                rl.first_node = first_node;
                rl.node_count = uint32_t(n_pts);
                rl.flags = 4u;
                rl.lap_length = cum_len;
                o.route_lines.push_back(rl);
                ++next_reg;
            }
        }

        // Flatten adjacency into RouteLinks
        std::vector<uint32_t> route_links;
        for (uint32_t i = 0; i < o.route_nodes.size(); ++i) {
            o.route_nodes[i].first_link = uint32_t(route_links.size());
            o.route_nodes[i].link_count = uint32_t(o.route_adj[i].size());
            route_links.insert(route_links.end(), o.route_adj[i].begin(), o.route_adj[i].end());
        }
        std::fprintf(stderr, "[open-world] unified road graph: %zu lines, %zu nodes (%u venue + %zu dual-lane hwy), %zu links (%u junction, %u rescued)\n",
                     o.route_lines.size(), o.route_nodes.size(), hwy_node_start, o.route_nodes.size() - hwy_node_start,
                     route_links.size(), junction_links, rescued);

        std::vector<A::EventTemplate> events{{o.add_string("Battle (Free Roam)"), 0, A::kInvalid, 0}};
        Builder b;
        b.add(A::Section::Strings, o.strings);
        b.add(A::Section::Vertices, o.vertices);
        b.add(A::Section::Indices, o.indices);
        b.add(A::Section::MeshParts, o.parts);
        b.add(A::Section::Models, o.models);
        b.add(A::Section::Materials, o.materials);
        b.add(A::Section::Textures, o.textures);
        b.add(A::Section::TexelData, o.texels);
        b.secs.push_back({A::Section::ObjWorldMatrices, 64, o.model_ids.size(), o.matrices.data()});
        b.secs.push_back({A::Section::ObjPositions, 12, o.model_ids.size(), o.positions.data()});
        b.secs.push_back({A::Section::ObjRotHpr, 12, o.model_ids.size(), o.rot.data()});
        b.secs.push_back({A::Section::ObjScales, 12, o.model_ids.size(), o.scales.data()});
        b.add(A::Section::ObjWorldAabbs, o.aabbs);
        b.add(A::Section::ObjModelIds, o.model_ids);
        b.add(A::Section::ObjVisibilityMasks, o.masks);
        b.add(A::Section::ObjGroupIds, o.group_ids);
        b.add(A::Section::ObjCold, o.cold);
        b.add(A::Section::CompoundGroups, o.groups);
        b.add(A::Section::GroupMembers, o.group_members);
        b.add(A::Section::EventTemplates, events);
        b.add(A::Section::RouteLines, o.route_lines);
        b.add(A::Section::RouteNodes, o.route_nodes);
        b.add(A::Section::RouteLinks, route_links);
        res.objects = uint32_t(o.model_ids.size());
        if (!b.write(out_world_track, "OPEN_WORLD")) {
            res.error = "cannot write " + out_world_track.string();
            return res;
        }
    }

    auto add_slots = [&](const Json& cluster, const char* role) {
        for (const Json& s : cluster["slots"]) {
            eod::physics::MapContact hit;
            const eod::physics::MapPoint top{s["pos"][0].get<float>(), s["pos"][1].get<float>() + 6.0f, s["pos"][2].get<float>()};
            if (!ground.ground(top, top[1] - 60.0f, hit)) { ++res.spawns_missed; continue; }
            CompileSpawn sp;
            sp.role = role;
            sp.position = {top[0], hit.point[1] + 0.15, top[2]};
            sp.heading_deg = s["yaw_deg"].get<double>();
            in.spawns.push_back(sp);
            ++res.spawns;
        }
    };
    for (const Json& r : layout["regions"])
        if (r["region_id"] == 1) add_slots(r["spawn_cluster"], "grid_starts");
    for (const Json& r : layout["regions"]) add_slots(r["spawn_cluster"], "battle_respawns");
    add_slots(layout["hub_spawn_cluster"], "battle_respawns");

    const CompileResult out = compile_eodmap(in, out_eodmap);
    if (!out.ok) {
        res.error = out.error;
        return res;
    }
    res.ok = true;
    res.triangles = out.triangle_count;
    res.sha256 = out.sha256;
    res.min_x = minx; res.max_x = maxx; res.min_z = minz; res.max_z = maxz;
    return res;
}

}  // namespace nk
