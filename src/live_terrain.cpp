// live_terrain.cpp - see live_terrain.h.
#include "live_terrain.h"

#include <array>
#include <cfloat>
#include <cstring>
#include <fstream>

#include "live_models.h"

namespace eod::live_edit {
namespace {

using Json = nlohmann::json;
using terrain::Shape;
namespace A = eod::assets;
constexpr std::uint64_t kMostCells = 4096;   // along one side
constexpr float kFinest = .75f;       // shortest edge that is still split, metres
constexpr float kLift = .012f;        // painted layers lie this far above the ground

Json fail(const std::string &why) { return {{"ok", false}, {"error", why}}; }

std::shared_ptr<Shape> read_file(const std::string &path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    const auto size = in ? std::int64_t(in.tellg()) : 0;
    if (size < 16 || size > (std::int64_t(1) << 28)) return nullptr;
    std::vector<char> bytes(static_cast<std::size_t>(size));
    in.seekg(0);
    if (!in.read(bytes.data(), size) || std::memcmp(bytes.data(), "EODTDLT1", 8)) return nullptr;
    auto s = std::make_shared<Shape>();
    std::memcpy(&s->n, bytes.data() + 8, 4);
    std::memcpy(&s->extent, bytes.data() + 12, 4);
    if (!s->n || s->n > kMostCells || !std::isfinite(s->extent) || s->extent <= 0) return nullptr;
    const std::size_t corners = std::size_t(s->n + 1) * (s->n + 1), cells = std::size_t(s->n) * s->n;
    std::size_t at = 16;
    if (bytes.size() < at + corners * 4 + cells) return nullptr;
    s->height.resize(corners);
    std::memcpy(s->height.data(), bytes.data() + at, corners * 4);
    for (const float h : s->height) if (!std::isfinite(h)) return nullptr;
    at += corners * 4;
    s->surface.assign(bytes.begin() + std::ptrdiff_t(at), bytes.begin() + std::ptrdiff_t(at + cells));
    at += cells;
    // Newer files add a hole for each cell, one bit each, and then how strongly each cell is painted.
    s->hole.assign(cells, 0);
    s->strength.assign(cells, 255);
    if (bytes.size() >= at + (cells + 7) / 8) {
        for (std::size_t c = 0; c < cells; ++c) s->hole[c] = (std::uint8_t(bytes[at + c / 8]) >> (c % 8)) & 1;
        at += (cells + 7) / 8;
        if (bytes.size() >= at + cells) std::memcpy(s->strength.data(), bytes.data() + at, cells);
    }
    return s;
}

struct Corner {
    float p[3], uv[2], n[3], c[4];
    bool lit = true;        // false: the light is baked into the colour
};
Corner middle(const Corner &a, const Corner &b) {
    Corner m = a;
    for (int k = 0; k < 3; ++k) m.p[k] = (a.p[k] + b.p[k]) * .5f, m.n[k] = (a.n[k] + b.n[k]) * .5f;
    for (int k = 0; k < 2; ++k) m.uv[k] = (a.uv[k] + b.uv[k]) * .5f;
    for (int k = 0; k < 4; ++k) m.c[k] = (a.c[k] + b.c[k]) * .5f;
    return m;
}
Corner centre(const Corner &a, const Corner &b, const Corner &c) {
    Corner m = a;
    for (int k = 0; k < 3; ++k) m.p[k] = (a.p[k] + b.p[k] + c.p[k]) / 3, m.n[k] = (a.n[k] + b.n[k] + c.n[k]) / 3;
    for (int k = 0; k < 2; ++k) m.uv[k] = (a.uv[k] + b.uv[k] + c.uv[k]) / 3;
    for (int k = 0; k < 4; ++k) m.c[k] = (a.c[k] + b.c[k] + c.c[k]) / 3;
    return m;
}

// Where the editor changed anything, in blocks, so untouched ground costs next to nothing.
class Touched {
public:
    explicit Touched(const Shape &s) : s_(s), blocks_((s.n + kBlock - 1) / kBlock), on_(std::size_t(blocks_) * blocks_) {
        for (std::uint32_t z = 0; z < s.n; ++z)
            for (std::uint32_t x = 0; x < s.n; ++x) {
                const std::size_t c = std::size_t(z) * s.n + x, v = std::size_t(z) * (s.n + 1) + x;
                if (s.surface[c] != terrain::kUnpainted || s.hole[c] || s.height[v] != 0 || s.height[v + 1] != 0 ||
                    s.height[v + s.n + 1] != 0 || s.height[v + s.n + 2] != 0)
                    on_[std::size_t(z / kBlock) * blocks_ + x / kBlock] = true;
            }
    }
    bool any(float x0, float z0, float x1, float z1) const {
        // One cell more on each side: painted edges are soft.
        const float e = s_.extent, c = s_.cell();
        if (x1 + c < -e || z1 + c < -e || x0 - c > e || z0 - c > e) return false;
        const auto at = [&](float v) { return std::uint32_t(std::clamp((v + e) / c, 0.f, float(s_.n - 1))) / kBlock; };
        for (std::uint32_t z = at(z0 - c); z <= at(z1 + c); ++z)
            for (std::uint32_t x = at(x0 - c); x <= at(x1 + c); ++x)
                if (on_[std::size_t(z) * blocks_ + x]) return true;
        return false;
    }

private:
    static constexpr std::uint32_t kBlock = 8;
    const Shape &s_;
    std::uint32_t blocks_;
    std::vector<bool> on_;
};

// How much of each painted surface shows at a point, blended between the middles of the cells.
using Mix = std::array<float, 9>;
Mix mix_at(const Shape &s, const std::vector<std::uint8_t> &codes, float x, float z) {
    Mix out{};
    const float fx = (x + s.extent) / s.cell() - .5f, fz = (z + s.extent) / s.cell() - .5f;
    const auto ix = std::int64_t(std::floor(fx)), iz = std::int64_t(std::floor(fz));
    for (int k = 0; k < 4; ++k) {
        const std::int64_t cx = ix + (k & 1), cz = iz + (k >> 1);
        if (cx < 0 || cz < 0 || cx >= s.n || cz >= s.n) continue;
        const std::size_t c = std::size_t(cz) * s.n + std::size_t(cx);
        const float w = (k & 1 ? fx - float(ix) : 1 - fx + float(ix)) * (k >> 1 ? fz - float(iz) : 1 - fz + float(iz));
        for (std::size_t i = 0; i < codes.size() && i < out.size(); ++i)
            if (s.surface[c] == codes[i]) out[i] += w * float(s.strength[c]) / 255.f;
    }
    return out;
}

// Splits an edge while a straight line does not follow the ground, the paint or a hole along it. It
// looks at nothing but the edge itself, so neighbours always agree and no gaps open between them.
class Splitter {
public:
    Splitter(const Shape &s, const std::vector<std::uint8_t> &codes) : s_(s), codes_(codes), touched_(s) {}
    const Touched &touched() const { return touched_; }
    bool split(const Corner &a, const Corner &b) const {
        const float dx = b.p[0] - a.p[0], dz = b.p[2] - a.p[2], len = std::sqrt(dx * dx + dz * dz);
        if (len <= kFinest) return false;
        if (!touched_.any(std::min(a.p[0], b.p[0]), std::min(a.p[2], b.p[2]), std::max(a.p[0], b.p[0]), std::max(a.p[2], b.p[2]))) return false;
        const int steps = std::clamp(int(std::ceil(2 * len / s_.cell())), 2, 256);
        const float ha = s_.raised(a.p[0], a.p[2]), hb = s_.raised(b.p[0], b.p[2]);
        const Mix ma = mix_at(s_, codes_, a.p[0], a.p[2]), mb = mix_at(s_, codes_, b.p[0], b.p[2]);
        const bool open = s_.open(a.p[0], a.p[2]);
        if (open != s_.open(b.p[0], b.p[2])) return true;
        for (int i = 1; i < steps; ++i) {
            const float t = float(i) / float(steps), x = a.p[0] + dx * t, z = a.p[2] + dz * t;
            if (std::fabs(s_.raised(x, z) - (ha + (hb - ha) * t)) > .02f || s_.open(x, z) != open) return true;
            if (codes_.empty()) continue;
            const Mix m = mix_at(s_, codes_, x, z);
            for (std::size_t k = 0; k < m.size(); ++k)
                if (std::fabs(m[k] - (ma[k] + (mb[k] - ma[k]) * t)) > .12f) return true;
        }
        return false;
    }
    template <class Emit> void run(const Corner &a, const Corner &b, const Corner &c, Emit &&emit, int depth = 0) const {
        const bool ab = depth < 14 && split(a, b), bc = depth < 14 && split(b, c), ca = depth < 14 && split(c, a);
        const int d = depth + 1;
        if (ab && bc && ca) {
            const Corner x = middle(a, b), y = middle(b, c), z = middle(c, a);
            run(a, x, z, emit, d), run(x, b, y, emit, d), run(z, y, c, emit, d), run(x, y, z, emit, d);
        } else if (!ab && !bc && !ca) {
            // Paint or a bump may lie wholly inside, away from every edge.
            const Corner m = centre(a, b, c);
            if (depth < 14 && (split(a, m) || split(b, m) || split(c, m)))
                run(a, b, m, emit, d), run(b, c, m, emit, d), run(c, a, m, emit, d);
            else
                emit(a, b, c);
        } else if (ab && bc) {
            const Corner x = middle(a, b), y = middle(b, c);
            run(a, x, y, emit, d), run(x, b, y, emit, d), run(a, y, c, emit, d);
        } else if (ab && ca) {
            const Corner x = middle(a, b), z = middle(c, a);
            run(a, x, z, emit, d), run(x, b, c, emit, d), run(x, c, z, emit, d);
        } else if (bc && ca) {
            const Corner y = middle(b, c), z = middle(c, a);
            run(a, b, y, emit, d), run(a, y, z, emit, d), run(z, y, c, emit, d);
        } else if (ab) {
            const Corner x = middle(a, b);
            run(a, x, c, emit, d), run(x, b, c, emit, d);
        } else if (bc) {
            const Corner y = middle(b, c);
            run(a, b, y, emit, d), run(a, y, c, emit, d);
        } else {
            const Corner z = middle(c, a);
            run(a, b, z, emit, d), run(z, b, c, emit, d);
        }
    }

private:
    const Shape &s_;
    const std::vector<std::uint8_t> &codes_;
    Touched touched_;
};

// Baked light, brighter or darker by how a sculpted slope faces the sun. 1 on untouched ground.
float slope_light(const Shape &s, float x, float z) {
    float n[3] = {0, 1, 0};
    s.lean(x, z, n);
    constexpr float kSun[3] = {.25f, .94f, .25f};
    return .45f + .55f * std::max(0.f, n[0] * kSun[0] + n[1] * kSun[1] + n[2] * kSun[2]) / kSun[1];
}

std::uint32_t add_texture(Model &m, A::TextureDesc t, std::span<const std::byte> texels, std::string name) {
    m.mesh.texels.resize(A::align_up(m.mesh.texels.size()));
    const std::uint64_t from = t.texel_offset;
    t.texel_offset = m.mesh.texels.size();
    m.mesh.texels.insert(m.mesh.texels.end(), texels.begin() + std::ptrdiff_t(from), texels.begin() + std::ptrdiff_t(from + t.texel_bytes));
    m.mesh.textures.push_back(t);
    m.mesh.texture_names.push_back(std::move(name));
    return std::uint32_t(m.mesh.textures.size() - 1);
}
// One flat colour, for a surface whose texture is missing or a part that has none.
std::uint32_t add_colour(Model &m, std::uint8_t r, std::uint8_t g, std::uint8_t b, A::AlphaKind alpha) {
    const std::byte texel[4] = {std::byte(r), std::byte(g), std::byte(b), std::byte(255)};
    A::TextureDesc t{};
    t.width = t.height = t.mip_levels = 1;
    t.format = A::TexFormat::RGBA8;
    t.alpha = alpha;
    t.texel_bytes = 4;
    return add_texture(m, t, texel, "");
}
void add_vertex(Model &m, const Corner &c) {
    A::Vertex v{};
    for (int k = 0; k < 3; ++k) {
        v.p[k] = c.p[k];
        v.n[k] = std::int8_t(std::lround(std::clamp(c.n[k], -1.f, 1.f) * 127.f));
        m.bounds.min[k] = std::min(m.bounds.min[k], c.p[k]);
        m.bounds.max[k] = std::max(m.bounds.max[k], c.p[k]);
    }
    v.n[3] = c.lit ? 1 : 0;
    v.uv[0] = c.uv[0], v.uv[1] = c.uv[1];
    for (int k = 0; k < 4; ++k) v.c[k] = std::uint8_t(std::clamp(c.c[k] + .5f, 0.f, 255.f));
    m.mesh.vertices.push_back(v);
}
void add_part(Model &m, const std::vector<Corner> &corners, std::uint32_t texture, std::uint32_t covered) {
    if (corners.empty()) return;
    A::MeshPart p{};
    p.first_index = std::uint32_t(m.mesh.indices.size());
    p.index_count = p.vertex_count = std::uint32_t(corners.size());
    p.base_vertex = std::uint32_t(m.mesh.vertices.size());
    p.material = texture;
    p.reserved = covered;
    for (std::uint32_t i = 0; i < p.vertex_count; ++i) {
        add_vertex(m, corners[i]);
        m.mesh.indices.push_back(i);
    }
    m.mesh.parts.push_back(p);
    m.shadow.push_back(true);      // the wheels ask terrain::current(), not this mesh
}

struct Rgb { std::uint8_t r, g, b; };
Rgb plain_colour(std::uint8_t surface) {
    switch (surface) {
        case 0: return {70, 70, 74};
        case 3: return {70, 50, 34};
        case 5: return {74, 96, 44};
        case 6: return {190, 164, 112};
        case 7: return {128, 122, 114};
        case 14: return {112, 106, 98};
        case 15: return {200, 220, 232};
        case 16: return {120, 124, 130};
        default: return {124, 92, 62};
    }
}

// Fills one list of a patch: a number for every place, or one number for all of them.
template <class T, class Read, class Put>
bool put_list(const Json &list, std::uint64_t count, T, Read read, Put put) {
    if (list.is_array() && list.size() != count) return false;
    T v{};
    if (!list.is_array() && !read(list, v)) return false;
    for (std::uint64_t i = 0; i < count; ++i) {
        if (list.is_array() && !read(list[i], v)) return false;
        put(i, v);
    }
    return true;
}
// Changes `s` as one patch says. Returns what is wrong with it, or nothing.
std::string put_patch(Shape &s, const Json &p, std::array<float, 4> &area) {
    if (!p.is_object()) return "A changed piece of ground is not valid";
    const auto whole = [&](const char *key) { return p.contains(key) && p[key].is_number_unsigned() ? p[key].get<std::uint64_t>() : ~0ull; };
    const std::uint64_t x = whole("x"), z = whole("z"), w = whole("w"), h = whole("h");
    if (!w || !h || x >= s.n || z >= s.n || w > s.n - x || h > s.n - z) return "The changed ground lies outside the map";
    const auto number = [](const Json &j, float &v) { return j.is_number() && std::isfinite(v = j.get<float>()); };
    const auto byte = [](const Json &j, std::uint8_t &v) {
        if (!j.is_number_unsigned() || j.get<std::uint64_t>() > 255) return false;
        v = std::uint8_t(j.get<unsigned>());
        return true;
    };
    if (p.contains("heights") && !put_list(p["heights"], (w + 1) * (h + 1), 0.f, number, [&](std::uint64_t i, float v) {
            s.height[(z + i / (w + 1)) * (s.n + 1) + x + i % (w + 1)] = v;
        })) return "The heights of the changed ground are not valid";
    const std::pair<const char *, std::vector<std::uint8_t> *> cells[] = {{"surface", &s.surface}, {"strength", &s.strength}, {"holes", &s.hole}};
    for (const auto &[key, to] : cells) {
        auto &out = *to;
        if (p.contains(key) && !put_list(p[key], w * h, std::uint8_t(0), byte, [&](std::uint64_t i, std::uint8_t v) {
                out[(z + i / w) * s.n + x + i % w] = v;
            })) return "The cells of the changed ground are not valid";
    }
    const float c = s.cell(), e = s.extent;
    area = {-e + float(x) * c - c, -e + float(z) * c - c, -e + float(x + w) * c + c, -e + float(z + h) * c + c};
    return {};
}

}  // namespace

bool ground_ray(const core::TrackWorld &w, float x, float from_y, float z, float reach, core::RayHit &hit) {
    const auto s = terrain::current();
    if (!s) return core::raycast_collision(w, {x, from_y, z}, {0, -1, 0}, reach, hit);
    if (s->open(x, z) || !core::raycast_collision(w, {x, from_y - s->raised(x, z), z}, {0, -1, 0}, reach, hit)) return false;
    float n[3] = {hit.normal.x, hit.normal.y, hit.normal.z};
    s->lean(x, z, n);
    hit.normal = {n[0], n[1], n[2]};
    return true;
}

void LiveTerrain::touch(float x0, float z0, float x1, float z1) {
    if (!dirty_any_) dirty_[0] = x0, dirty_[1] = z0, dirty_[2] = x1, dirty_[3] = z1;
    dirty_[0] = std::min(dirty_[0], x0), dirty_[1] = std::min(dirty_[1], z0);
    dirty_[2] = std::max(dirty_[2], x1), dirty_[3] = std::max(dirty_[3], z1);
    dirty_any_ = true;
}

void LiveTerrain::track_changed() {
    pieces_.clear();
    ground_.clear();
    touch(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);
}

Json LiveTerrain::request(const std::string &cmd, const Json &req) {
    if (cmd == "terrain.clear") {
        if (terrain::current()) touch(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);
        terrain::publish(nullptr);
        return {{"ok", true}};
    }
    if (cmd == "terrain.load") {
        auto s = req.contains("path") && req["path"].is_string() ? read_file(req["path"].get<std::string>()) : nullptr;
        if (!s) return fail("The ground could not be read");
        terrain::publish(std::move(s));
        touch(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);
        return {{"ok", true}};
    }
    if (cmd == "terrain.layers") {
        if (!req.contains("layers") || !req["layers"].is_array()) return fail("layers is missing");
        std::vector<Layer> next;
        for (const auto &j : req["layers"]) {
            if (!j.is_object() || !j.contains("surface") || !j["surface"].is_number_unsigned() || next.size() == Mix{}.size()) continue;
            const float tile = j.contains("tile") && j["tile"].is_number() ? j["tile"].get<float>() : 8.f;
            next.push_back({std::uint8_t(j["surface"].get<unsigned>()), j.contains("key") && j["key"].is_string() ? j["key"].get<std::string>() : "",
                            std::isfinite(tile) ? std::clamp(tile, .25f, 1000.f) : 8.f});
        }
        layers_ = std::move(next);
        if (terrain::current()) touch(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);
        return {{"ok", true}};
    }
    if (cmd == "terrain.new") {
        auto s = std::make_shared<Shape>();
        const auto n = req.contains("n") && req["n"].is_number_unsigned() ? req["n"].get<std::uint64_t>() : 0;
        s->extent = req.contains("extent") && req["extent"].is_number() ? req["extent"].get<float>() : 0.f;
        if (!n || n > kMostCells || !std::isfinite(s->extent) || s->extent <= 0) return fail("The size of the ground is not valid");
        s->n = std::uint32_t(n);
        s->height.assign((n + 1) * (n + 1), 0.f);
        s->surface.assign(n * n, terrain::kUnpainted);
        s->strength.assign(n * n, 255);
        s->hole.assign(n * n, 0);
        terrain::publish(std::move(s));
        touch(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);
        return {{"ok", true}};
    }
    if (cmd != "terrain.patch") return fail("Unknown command " + cmd);
    const auto now = terrain::current();
    if (!now) return fail("There is no ground to change yet");
    // All of a request or nothing: the ground only changes once every patch in it is good.
    auto s = std::make_shared<Shape>(*now);
    std::vector<std::array<float, 4>> areas;
    const bool many = req.contains("patches");
    if (many && !req["patches"].is_array()) return fail("patches is not a list");
    for (std::size_t i = 0; i < (many ? req["patches"].size() : 1); ++i) {
        areas.push_back({});
        if (const auto why = put_patch(*s, many ? req["patches"][i] : req, areas.back()); !why.empty()) return fail(why);
    }
    for (const auto &a : areas) touch(a[0], a[1], a[2], a[3]);
    terrain::publish(std::move(s));
    return {{"ok", true}};
}

// Ground is what lies on the surface the wheels feel: roads, grass, and markings on them.
bool LiveTerrain::is_ground(const core::TrackWorld &w, const TrackObject &o) {
    const auto [it, added] = ground_.try_emplace(o.object, false);
    if (!added) return it->second;
    const auto &model = w.models[w.model_ids[o.object]];
    if (core::turns_to_camera(model.subtype) || (model.subtype != 0 && model.subtype != 20)) return false;
    const auto verts = w.file().get<A::Vertex>(A::Section::Vertices);
    const auto tris = w.file().get<std::uint32_t>(A::Section::Indices);
    const float *m = o.original.m;
    double level = 0, lying = 0;
    const std::uint32_t step = std::max(1u, model.tri_count / 200) * 3;
    for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
        const auto &p = w.mesh_parts[k];
        for (std::uint32_t i = 0; i + 2 < p.index_count; i += step) {
            float q[3][3], mid[3]{};
            for (int v = 0; v < 3; ++v) {
                const float *s = verts[p.base_vertex + tris[p.first_index + i + v]].p;
                for (int r = 0; r < 3; ++r) q[v][r] = m[r] * s[0] + m[4 + r] * s[1] + m[8 + r] * s[2] + m[12 + r], mid[r] += q[v][r] / 3;
            }
            const float a[3] = {q[1][0] - q[0][0], q[1][1] - q[0][1], q[1][2] - q[0][2]}, b[3] = {q[2][0] - q[0][0], q[2][1] - q[0][1], q[2][2] - q[0][2]};
            const float up = std::fabs(a[2] * b[0] - a[0] * b[2]), nx = a[1] * b[2] - a[2] * b[1], nz = a[0] * b[1] - a[1] * b[0];
            const double all = std::sqrt(double(up) * up + double(nx) * nx + double(nz) * nz);
            level += all;
            core::RayHit hit;
            if (up > .5 * all && core::raycast_collision(w, {mid[0], mid[1] + .25f, mid[2]}, {0, -1, 0}, .5f, hit)) lying += all;
        }
    }
    return it->second = level > 1 && lying > .5 * level;
}

GroundPiece LiveTerrain::redraw(const core::TrackWorld &w, const TrackObject &o, const Shape &s) const {
    std::vector<std::uint8_t> codes;
    for (const auto &l : layers_) codes.push_back(l.surface);
    const Splitter splitter(s, codes);
    const auto &box = w.world_aabbs[o.object];
    if (!splitter.touched().any(box.min[0], box.min[2], box.max[0], box.max[2])) return {};
    auto out = std::make_shared<Model>();
    out->bounds = {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
    const auto verts = w.file().get<A::Vertex>(A::Section::Vertices);
    const auto tris = w.file().get<std::uint32_t>(A::Section::Indices);
    const auto texels = w.file().raw(A::Section::TexelData);
    const float *m = o.original.m;
    const auto &model = w.models[w.model_ids[o.object]];
    std::vector<std::vector<Corner>> paint(layers_.size());
    std::unordered_map<std::uint64_t, std::uint32_t> slots;
    for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
        const auto &p = w.mesh_parts[k];
        const bool solid = k < model.first_blend_part;       // paint goes on the ground, not again on its markings
        std::vector<Corner> corners;
        const auto emit = [&](const Corner &a, const Corner &b, const Corner &c) {
            if (s.open((a.p[0] + b.p[0] + c.p[0]) / 3, (a.p[2] + b.p[2] + c.p[2]) / 3)) return;
            Corner t[3] = {a, b, c};
            Mix mix[3];
            bool level = true;
            const float ax = b.p[0] - a.p[0], az = b.p[2] - a.p[2], bx = c.p[0] - a.p[0], bz = c.p[2] - a.p[2];
            const float ay = b.p[1] - a.p[1], by = c.p[1] - a.p[1];
            const float nx = ay * bz - az * by, ny = az * bx - ax * bz, nz = ax * by - ay * bx;
            const bool up = !a.lit && std::fabs(ny) > .3f * std::sqrt(nx * nx + ny * ny + nz * nz);
            for (int v = 0; v < 3; ++v) {
                mix[v] = mix_at(s, codes, t[v].p[0], t[v].p[2]);
                level = level && (up || t[v].n[1] > .3f);
                s.lean(t[v].p[0], t[v].p[2], t[v].n);
                if (!t[v].lit) {
                    const float light = slope_light(s, t[v].p[0], t[v].p[2]);
                    for (int k = 0; k < 3; ++k) t[v].c[k] *= light;
                }
                t[v].p[1] += s.raised(t[v].p[0], t[v].p[2]);
                corners.push_back(t[v]);
            }
            for (std::size_t l = 0; solid && level && l < layers_.size(); ++l) {
                if (mix[0][l] + mix[1][l] + mix[2][l] < .01f) continue;
                for (int v = 0; v < 3; ++v) {
                    Corner q = t[v];
                    q.p[1] += kLift;
                    q.uv[0] = q.p[0] / layers_[l].tile, q.uv[1] = q.p[2] / layers_[l].tile;
                    q.c[3] = 128.f * std::min(mix[v][l], 1.f);
                    paint[l].push_back(q);
                }
            }
        };
        for (std::uint32_t i = 0; i + 2 < p.index_count; i += 3) {
            Corner t[3];
            for (int v = 0; v < 3; ++v) {
                const auto &src = verts[p.base_vertex + tris[p.first_index + i + v]];
                for (int r = 0; r < 3; ++r) {
                    t[v].p[r] = m[r] * src.p[0] + m[4 + r] * src.p[1] + m[8 + r] * src.p[2] + m[12 + r];
                    t[v].n[r] = (m[r] * float(src.n[0]) + m[4 + r] * float(src.n[1]) + m[8 + r] * float(src.n[2])) / 127.f;
                }
                for (int c = 0; c < 4; ++c) t[v].c[c] = src.c[c];
                t[v].lit = src.n[3] != 0;
                t[v].uv[0] = src.uv[0], t[v].uv[1] = src.uv[1];
            }
            splitter.run(t[0], t[1], t[2], emit);
        }
        const auto tex = p.material < w.materials.size() ? w.materials[p.material].texture : A::kInvalid;
        const bool has = tex < w.textures.size() && w.textures[tex].texel_offset + w.textures[tex].texel_bytes <= texels.size();
        const auto alpha = p.material < w.materials.size() ? w.materials[p.material].alpha : A::AlphaKind::Opaque;
        const auto [slot, added] = slots.try_emplace(has ? std::uint64_t(tex) << 8 | std::uint64_t(alpha) : ~0ull, 0u);
        if (added && has) {
            auto t = w.textures[tex];
            t.alpha = alpha;
            std::string name(w.str(t.name));
            for (char &c : name) c = char(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
            slot->second = add_texture(*out, t, texels, std::move(name));
        } else if (added) {
            slot->second = add_colour(*out, 128, 128, 128, A::AlphaKind::Opaque);
        }
        add_part(*out, corners, slot->second, p.reserved);
    }
    const auto finish = [](std::shared_ptr<Model> &m) {
        m->brief = true;
        m->serial = next_model_serial();
    };
    if (out->mesh.parts.empty()) out->bounds = box;          // all of it is a hole
    finish(out);
    std::shared_ptr<Model> over;
    for (std::size_t l = 0; l < paint.size(); ++l) {
        if (paint[l].empty()) continue;
        if (!over) {
            over = std::make_shared<Model>();
            over->bounds = {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
        }
        const auto look = layers_[l].key.empty() ? nullptr : model_for(layers_[l].key);
        std::uint32_t slot;
        if (look && !look->mesh.textures.empty()) {
            auto t = look->mesh.textures[0];
            t.alpha = A::AlphaKind::Blend;
            slot = add_texture(*over, t, look->mesh.texels, "");
        } else {
            const Rgb c = plain_colour(layers_[l].surface);
            slot = add_colour(*over, c.r, c.g, c.b, A::AlphaKind::Blend);
        }
        add_part(*over, paint[l], slot, 0);
    }
    if (over) finish(over);
    return {o.object, std::move(out), std::move(over)};
}

bool LiveTerrain::rebuild(const core::TrackWorld &w, const TrackObjects &track) {
    if (!dirty_any_) return false;
    dirty_any_ = false;
    const auto s = terrain::current();
    const auto hit = [&](std::uint32_t object) {
        const auto &b = w.world_aabbs[object];
        return b.min[0] <= dirty_[2] && b.max[0] >= dirty_[0] && b.min[2] <= dirty_[3] && b.max[2] >= dirty_[1];
    };
    const std::size_t dropped = std::erase_if(pieces_, [&](const GroundPiece &p) { return !s || hit(p.object); });
    bool changed = dropped > 0;
    if (!s) return changed;
    for (const auto &o : track.all()) {
        if (o.kind != TrackKind::Scenery || o.changed || o.gone || !hit(o.object) || !is_ground(w, o)) continue;
        if (auto piece = redraw(w, o, *s); piece.model) {
            pieces_.push_back(std::move(piece));
            changed = true;
        }
    }
    return changed;
}

}  // namespace eod::live_edit
