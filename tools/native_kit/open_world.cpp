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
    void tri(const V3& a, const V3& b, const V3& c, const V3& color) {
        const uint32_t base = uint32_t(pos.size() / 3);
        for (const V3* p : {&a, &b, &c}) {
            pos.insert(pos.end(), p->begin(), p->end());
            col.insert(col.end(), color.begin(), color.end());
        }
        idx.insert(idx.end(), {base, base + 1, base + 2});
    }
    void quad(const V3& a, const V3& b, const V3& c, const V3& d, const V3& color) {
        tri(a, b, c, color);
        tri(a, c, d, color);
    }
    void double_quad(const V3& a, const V3& b, const V3& c, const V3& d, const V3& color) {
        quad(a, b, c, d, color);
        quad(a, d, c, b, color);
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
};

struct HighwayRibbon {
    std::string name;
    bool is_ring = false;
    float width = 24.0f;
    std::vector<Station> stations;
    // Openings along the ribbon where walls/guardrails are omitted (junctions/portals).
    // Each opening is (center_xz, radius_m) or side mask (1=left, 2=right, 3=both).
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

HighwayRibbon build_connector_ribbon(const Json& c) {
    HighwayRibbon r;
    r.name = c.value("name", "connector");
    r.is_ring = false;
    r.width = kConnectorWidthM;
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
        r.stations.push_back({pts[i], tan, right, arc});
    }
    return r;
}

HighwayRibbon build_ring_ribbon(double radius, float y) {
    HighwayRibbon r;
    r.name = "CENTRAL_RING_HIGHWAY";
    r.is_ring = true;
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
        r.stations.push_back({pos, tan, right, arc});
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
                           float min_h, float max_h, float min_span, float max_span, uint32_t max_tris) {
    uint32_t best = A::kInvalid;
    float best_score = -1e30f;
    for (uint32_t mi = 0; mi < o.models.size(); ++mi) {
        const A::Model& m = o.models[mi];
        if (m.part_count == 0 || m.tri_count == 0 || m.tri_count > max_tris) continue;
        const float dx = m.local_bounds.max[0] - m.local_bounds.min[0];
        const float dy = m.local_bounds.max[1] - m.local_bounds.min[1];
        const float dz = m.local_bounds.max[2] - m.local_bounds.min[2];
        const float span = std::max(dx, dz);
        if (dy < min_h || dy > max_h || span < min_span || span > max_span) continue;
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
    Mesh col_mesh;
    Out o;
    const bool want_visual = !out_world_track.empty();
    std::unordered_map<uint64_t, uint32_t> tex_dedup;  // content hash -> existing texture index in `o.textures`
    uint32_t tex_dedup_hits = 0;
    double minx = 1e30, maxx = -1e30, minz = 1e30, maxz = -1e30;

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
        uint32_t kept = 0, stripped = 0;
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
            col_mesh.tri(a, b, c, surface_color(t.surface, n));
            ++kept;
            for (const V3* p : {&a, &b, &c}) {
                minx = std::min<double>(minx, (*p)[0]); maxx = std::max<double>(maxx, (*p)[0]);
                minz = std::min<double>(minz, (*p)[2]); maxz = std::max<double>(maxz, (*p)[2]);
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
        std::fprintf(stderr, "[open-world] %-9s tris %6u (opened %u) barriers %4u (stripped %u)\n",
                     name.c_str(), kept, stripped, walls, barrier_cut);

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
            std::vector<uint32_t> tex_remap(src_texs.size(), A::kInvalid);
            for (size_t ti = 0; ti < src_texs.size(); ++ti) {
                A::TextureDesc t = src_texs[ti];
                const uint8_t* ptr = reinterpret_cast<const uint8_t*>(texel.data()) + t.texel_offset;
                uint64_t h = fnv1a64(ptr, size_t(t.texel_bytes));
                h ^= (uint64_t(t.width) << 32) ^ (uint64_t(t.height) << 16) ^ uint64_t(t.mip_levels) ^ (uint64_t(t.alpha) << 8);
                if (auto it = tex_dedup.find(h); it != tex_dedup.end()) {
                    tex_remap[ti] = it->second;
                    ++tex_dedup_hits;
                } else {
                    const uint64_t off = A::align_up(o.texels.size());
                    o.texels.resize(off, 0);
                    o.texels.insert(o.texels.end(), ptr, ptr + t.texel_bytes);
                    t.name = str(t.name);
                    t.texel_offset = off;
                    const uint32_t new_ti = uint32_t(o.textures.size());
                    o.textures.push_back(t);
                    tex_dedup.emplace(h, new_ti);
                    tex_remap[ti] = new_ti;
                }
            }

            for (const auto& v : f.get<A::Vertex>(A::Section::Vertices)) o.vertices.push_back(v);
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
            for (A::CompoundGroup g : f.get<A::CompoundGroup>(A::Section::CompoundGroups)) {
                g.label = str(g.label); g.first_member += gmbase;
                o.groups.push_back(g);
            }
            for (uint32_t m : f.get<uint32_t>(A::Section::GroupMembers)) o.group_members.push_back(m + obase);

            const auto mats = f.get<float>(A::Section::ObjWorldMatrices);
            const auto pos = f.get<float>(A::Section::ObjPositions);
            const auto rot = f.get<float>(A::Section::ObjRotHpr);
            const auto scl = f.get<float>(A::Section::ObjScales);
            const auto mids = f.get<uint32_t>(A::Section::ObjModelIds);
            const auto masks = f.get<uint32_t>(A::Section::ObjVisibilityMasks);
            const auto gids = f.get<uint32_t>(A::Section::ObjGroupIds);
            const auto cold = f.get<A::ObjectCold>(A::Section::ObjCold);
            for (size_t i = 0; i < mids.size(); ++i) {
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
                o.matrices.insert(o.matrices.end(), m, m + 16);
                const V3 p = place.point(&pos[i * 3]);
                o.positions.insert(o.positions.end(), p.begin(), p.end());
                o.rot.insert(o.rot.end(), {rot[i * 3] + float(r["yaw_deg"].get<double>()), rot[i * 3 + 1], rot[i * 3 + 2]});
                o.scales.insert(o.scales.end(), {scl[i * 3], scl[i * 3 + 1], scl[i * 3 + 2]});
                o.model_ids.push_back(model);
                o.aabbs.push_back(wa);
                o.masks.push_back((!is_backdrop && (masks[i] & 1u)) ? 0xFFFFFFFFu : 0u);
                o.group_ids.push_back(gids[i] == A::kInvalid ? A::kInvalid : gids[i] + gbase);
                A::ObjectCold c = cold[i];
                c.name = str(c.name); c.obj_id = str(c.obj_id);
                c.section_mlist = str(c.section_mlist); c.event_section = str(c.event_section);
                o.cold.push_back(c);
            }
        }
    }

    // 2. Build Highway Ribbons (Ring + 17 Connectors) and Junction/Portal Openings
    std::vector<HighwayRibbon> ribbons;
    std::vector<Opening> ring_openings;
    std::vector<Opening> conn_openings;
    const double ring_r = layout.value("ring_radius_m", 1250.0);
    const float valley_y = layout.value("valley_floor_y", -114.0f);

    ribbons.push_back(build_ring_ribbon(ring_r, 0.0f));
    for (const Json& c : layout["connectors"]) {
        ribbons.push_back(build_connector_ribbon(c));
        const float ex = c["end_pos"][0].get<float>(), ez = c["end_pos"][2].get<float>();
        const float sx = c["start_pos"][0].get<float>(), sz = c["start_pos"][2].get<float>();
        // Opening on the Ring where this connector meets it, and at the connector's own ends
        ring_openings.push_back({ex, ez, kConnectorWidthM * 0.5f + 10.0f});
        conn_openings.push_back({ex, ez, kRingWidthM * 0.5f + 4.0f});
        conn_openings.push_back({sx, sz, 14.0f});
    }

    // 3. Emit Highway Collision (decks + watertight 2.2 m barrier walls) & Visual Highway Geometry
    MeshPartBuilder vis_asphalt, vis_concrete, vis_skirt;
    const V3 road_col{.27f, .27f, .29f}, wall_col{.55f, .52f, .48f};

    for (const HighwayRibbon& rb : ribbons) {
        const float hw = rb.width * 0.5f;
        const auto& ops = rb.is_ring ? ring_openings : conn_openings;
        for (size_t i = 0; i + 1 < rb.stations.size(); ++i) {
            const Station& s0 = rb.stations[i];
            const Station& s1 = rb.stations[i + 1];
            const V3 l0 = sub(s0.pos, mul(s0.right, hw)), r0 = add(s0.pos, mul(s0.right, hw));
            const V3 l1 = sub(s1.pos, mul(s1.right, hw)), r1 = add(s1.pos, mul(s1.right, hw));

            // Collision road deck
            col_mesh.quad(l0, l1, r1, r0, road_col);

            // Visual road deck (along-road UVs: 1 tile per 10 m, daytime brightness)
            const float v0 = s0.arc * 0.1f, v1 = s1.arc * 0.1f;
            const float u_span = rb.width * 0.1f;
            vis_asphalt.add_quad(l0, l1, r1, r0, {0.0f, v0}, {0.0f, v1}, {u_span, v1}, {u_span, v0}, 0x90);

            // Visual bridge underside (so looking up from below shows solid concrete, never invisible backface)
            const V3 bl0{l0[0], l0[1] - kFasciaDepthM, l0[2]}, br0{r0[0], r0[1] - kFasciaDepthM, r0[2]};
            const V3 bl1{l1[0], l1[1] - kFasciaDepthM, l1[2]}, br1{r1[0], r1[1] - kFasciaDepthM, r1[2]};
            vis_concrete.add_quad(bl0, br0, br1, bl1, {0, v0}, {u_span, v0}, {u_span, v1}, {0, v1}, 0x50);

            // Both sides: concrete fascia + concrete parapet + solid 2.2 m collision barrier wall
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

                if (in_opening(mid, ops)) continue;

                // Watertight 2.6 m tall, 1.0 m thick solid concrete barrier wall in collision:
                // inner face normal points strictly INWARD toward the road centerline so sweep_box
                // always pushes cars back onto the road (never outward off the edge!).
                const V3 wb0{e0[0], e0[1] - 0.4f, e0[2]}, wb1{e1[0], e1[1] - 0.4f, e1[2]};
                const V3 wt0{e0[0], e0[1] + 2.6f, e0[2]}, wt1{e1[0], e1[1] + 2.6f, e1[2]};
                const V3 wo0 = add(wt0, mul(out0, 1.0f)), wo1 = add(wt1, mul(out1, 1.0f));
                const V3 wob0 = add(wb0, mul(out0, 1.0f)), wob1 = add(wb1, mul(out1, 1.0f));
                if (side > 0) {
                    // side == +1 (right edge): right = cross(up, tan), so inward is -right = cross(tan, up).
                    // Winding (wb0, wb1, wt1, wt0) gives normal = cross(+tan, +up) = -right (strictly INWARD!)
                    col_mesh.quad(wb0, wb1, wt1, wt0, wall_col);
                    col_mesh.quad(wt0, wt1, wo1, wo0, wall_col);
                    col_mesh.quad(wo0, wo1, wob1, wob0, wall_col);
                } else {
                    // side == -1 (left edge): inward is +right = cross(up, tan).
                    // Winding (wb0, wt0, wt1, wb1) gives normal = cross(+up, +tan) = +right (strictly INWARD!)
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

    // 4. Valley Base Skirt (collision + visual)
    const float extent = std::ceil(float(std::max({std::abs(minx), std::abs(maxx), std::abs(minz), std::abs(maxz)}) + 500.0) / 500.0f) * 500.0f;
    {
        const int cells = 24;
        const float step = 2.0f * extent / cells;
        for (int z = 0; z < cells; ++z) {
            for (int x = 0; x < cells; ++x) {
                const float x0 = -extent + x * step, z0 = -extent + z * step;
                const V3 a{x0, valley_y, z0}, b{x0, valley_y, z0 + step}, c{x0 + step, valley_y, z0 + step}, d{x0 + step, valley_y, z0};
                col_mesh.quad(a, b, c, d, {.16f, .22f, .13f});
                vis_skirt.add_quad(a, b, c, d, {x0 * 0.02f, z0 * 0.02f}, {x0 * 0.02f, (z0 + step) * 0.02f},
                                   {(x0 + step) * 0.02f, (z0 + step) * 0.02f}, {(x0 + step) * 0.02f, z0 * 0.02f}, 0x70);
            }
        }
    }

    // 5. Commit Visual Highways, Retail 3D Highway Asset Kit, Valley Skirt, and AFTON Sky Dome
    if (want_visual) {
        std::fprintf(stderr, "[open-world] textures: %zu unique (%u duplicates eliminated)\n",
                     o.textures.size(), tex_dedup_hits);
        const uint32_t asphalt_mat = pick_material(o, {"w-road1", "h-road1", "road2", "hwyrd1", "gp-road", "highway"});
        const uint32_t concrete_mat = pick_material(o, {"barrier2", "barrier", "conc", "c-conc1"});
        const uint32_t grass_mat = pick_material(o, {"w-grass1", "outgrs", "grass2", "grass"});

        std::fprintf(stderr, "[open-world] highway mats: asphalt=%s concrete=%s grass=%s\n",
                     std::string(o.str_at(o.materials[asphalt_mat].name)).c_str(),
                     std::string(o.str_at(o.materials[concrete_mat].name)).c_str(),
                     std::string(o.str_at(o.materials[grass_mat].name)).c_str());

        // Solid concrete bridge piers (2.4m x 2.4m) in paired bents down to valley_y every 70m
        auto add_pier = [&](const V3& base_center, float top_y, const V3& tan, const V3& right) {
            const float r = 1.2f;
            const float y0 = base_center[1], y1 = top_y;
            const float vh = (y1 - y0) / 12.0f;
            const V3 c0 = add(sub(base_center, mul(right, r)), mul(tan, -r));
            const V3 c1 = add(add(base_center, mul(right, r)), mul(tan, -r));
            const V3 c2 = add(add(base_center, mul(right, r)), mul(tan, r));
            const V3 c3 = add(sub(base_center, mul(right, r)), mul(tan, r));
            const V3 t0{c0[0], y1, c0[2]}, t1{c1[0], y1, c1[2]}, t2{c2[0], y1, c2[2]}, t3{c3[0], y1, c3[2]};
            vis_concrete.add_quad(c0, c1, t1, t0, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x74);
            vis_concrete.add_quad(c1, c2, t2, t1, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x68);
            vis_concrete.add_quad(c2, c3, t3, t2, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x74);
            vis_concrete.add_quad(c3, c0, t0, t3, {0, 0}, {1, 0}, {1, vh}, {0, vh}, 0x68);
        };
        for (const HighwayRibbon& rb : ribbons) {
            const float hw = rb.width * 0.5f;
            const float total_arc = rb.stations.back().arc;
            for (float s = kPillarSpacingM * 0.5f; s < total_arc - 25.0f; s += kPillarSpacingM) {
                // Find station
                Station st = rb.stations.back();
                for (size_t i = 0; i + 1 < rb.stations.size(); ++i) {
                    if (rb.stations[i + 1].arc >= s) { st = rb.stations[i]; break; }
                }
                const float top_y = st.pos[1] - kFasciaDepthM;
                if (top_y - valley_y < 4.0f) continue;
                for (int side : {-1, 1}) {
                    const V3 p = add(st.pos, mul(st.right, float(side) * (hw - 2.5f)));
                    add_pier({p[0], valley_y, p[2]}, top_y, st.tan, st.right);
                    ++res.pillars;
                }
            }
        }

        const uint32_t road_mid = commit_static_model(o, "open_world_highways", "OpenWorldRoad",
                                                      {{asphalt_mat, vis_asphalt}, {concrete_mat, vis_concrete}});
        o.add_instance(road_mid, "open_world_highways", {0, 0, 0}, 0.0f, {1, 1, 1});

        const uint32_t skirt_mid = commit_static_model(o, "shared_valley_base_skirt", "static", {{grass_mat, vis_skirt}});
        o.add_instance(skirt_mid, "shared_valley_base_skirt", {0, 0, 0}, 0.0f, {1, 1, 1});

        // Discover & canonicalize retail 3D highway props
        const uint32_t gr_src = find_retail_model(o, {"guardral", "grail1", "grail2", "w-rail", "gmrail"}, 0.4f, 2.5f, 2.0f, 12.0f, 400);
        const uint32_t lmp_src = find_retail_model(o, {"lpole1", "lpole5", "lpole", "light"}, 5.0f, 25.0f, 0.2f, 8.0f, 400);
        const uint32_t sgn_src = find_retail_model(o, {"hwysign3", "hwysign1", "hwysign"}, 2.0f, 15.0f, 2.0f, 15.0f, 400);

        KitAsset gr_kit, lmp_kit, sgn_kit;
        if (gr_src != A::kInvalid) gr_kit = canonicalize_retail_model(o, gr_src, "kit_guardrail", false);
        if (lmp_src != A::kInvalid) lmp_kit = canonicalize_retail_model(o, lmp_src, "kit_lamp", false);
        if (sgn_src != A::kInvalid) sgn_kit = canonicalize_retail_model(o, sgn_src, "kit_sign", true);

        // Place 3D retail props along every ribbon
        for (const HighwayRibbon& rb : ribbons) {
            const float hw = rb.width * 0.5f;
            const auto& ops = rb.is_ring ? ring_openings : conn_openings;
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
                    const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                    for (int side : {-1, 1}) {
                        const V3 p = add(st.pos, mul(st.right, float(side) * (hw + 0.15f)));
                        if (in_opening(p, ops)) continue;
                        o.add_instance(gr_kit.model_id, "hwy_gr", {p[0], p[1] + 0.1f, p[2]}, yaw, {1, 1, 1});
                        ++res.guardrails;
                    }
                }
            }

            // Highway light poles
            if (lmp_kit.model_id != A::kInvalid) {
                for (float s = kLampSpacingM * 0.5f; s < total_arc - 20.0f; s += kLampSpacingM) {
                    const Station st = sample_at(s);
                    const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                    const int side = (int(s / kLampSpacingM) & 1) ? 1 : -1;
                    const V3 p = add(st.pos, mul(st.right, float(side) * (hw + kParapetWidthM + 0.6f)));
                    if (in_opening(p, ops)) continue;
                    o.add_instance(lmp_kit.model_id, "hwy_lamp", p, yaw + (side > 0 ? -90.0f : 90.0f), {1, 1, 1});
                    ++res.lamps;
                }
            }

            // Lit highway exit signs 45 m ahead of each connector's ring junction
            if (!rb.is_ring && sgn_kit.model_id != A::kInvalid && total_arc > 60.0f) {
                const Station st = sample_at(total_arc - 45.0f);
                const float yaw = float(std::atan2(st.tan[0], st.tan[2]) * 180.0 / kPi);
                const V3 p = add(st.pos, mul(st.right, hw + 2.5f));
                o.add_instance(sgn_kit.model_id, "hwy_sign_" + rb.name, p, yaw, {1, 1, 1});
                ++res.signs;
            }
        }

        // Install scaled retail AFTON.TRK sky dome
        if (!disc_root.empty()) res.sky_tris = append_afton_sky_dome(o, disc_root);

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
        res.objects = uint32_t(o.model_ids.size());
        if (!b.write(out_world_track, "OPEN_WORLD")) {
            res.error = "cannot write " + out_world_track.string();
            return res;
        }
    }

    // 6. Compile EOD_OPEN_WORLD.eodmap (32-bit BVH + spawns)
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

    eod::physics::CustomMapCollision ground;
    std::vector<eod::physics::MapPoint> verts(in.vertex_count);
    for (uint32_t i = 0; i < in.vertex_count; ++i)
        verts[i] = {col_mesh.pos[i * 3], col_mesh.pos[i * 3 + 1], col_mesh.pos[i * 3 + 2]};
    if (!ground.build(verts, col_mesh.idx)) {
        res.error = "collision build failed";
        return res;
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
