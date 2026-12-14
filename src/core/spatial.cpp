#include "core/spatial.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <string_view>

#include "core/track_world.h"
#include "trace.h"

namespace eod::core {

using namespace eod::assets;

// ------------------------------------------------------------------ grid build / view
void XzGrid::clamp_range(float x0, float z0, float x1, float z1, std::uint32_t& ix0, std::uint32_t& iz0,
                         std::uint32_t& ix1, std::uint32_t& iz1) const {
    auto cx = [&](float x) {
        const float f = std::floor((x - origin_x) * inv_cell);
        return !(f > 0.f) ? 0u : f >= float(cells_x - 1) ? cells_x - 1 : std::uint32_t(f);
    };
    auto cz = [&](float z) {
        const float f = std::floor((z - origin_z) * inv_cell);
        return !(f > 0.f) ? 0u : f >= float(cells_z - 1) ? cells_z - 1 : std::uint32_t(f);
    };
    ix0 = cx(x0);
    ix1 = cx(x1);
    iz0 = cz(z0);
    iz1 = cz(z1);
}

std::size_t XzGrid::candidate_bound(float x0, float z0, float x1, float z1) const {
    std::size_t n = always.size();
    if (empty()) return n;
    std::uint32_t ix0, iz0, ix1, iz1;
    clamp_range(x0, z0, x1, z1, ix0, iz0, ix1, iz1);
    for (std::uint32_t iz = iz0; iz <= iz1; ++iz) n += cell_start[iz * cells_x + ix1 + 1] - cell_start[iz * cells_x + ix0];
    return n;
}

bool build_xz_grid(XzGrid& g, std::span<const XzRect> rects, std::span<const GridItem> payload, float cell_size, Arena& arena) {
    EOD_ZONE("eod::core::build_xz_grid");
    g.cell_size = cell_size > 0.f ? cell_size : 16.f;
    float x0 = FLT_MAX, z0 = FLT_MAX, x1 = -FLT_MAX, z1 = -FLT_MAX;
    for (const XzRect& r : rects) {
        x0 = std::min(x0, r.x0);
        z0 = std::min(z0, r.z0);
        x1 = std::max(x1, r.x1);
        z1 = std::max(z1, r.z1);
    }
    if (rects.empty()) x0 = z0 = x1 = z1 = 0.f;
    // Keep the cell count sane (<= 1M) for huge or degenerate extents.
    for (;;) {
        const double cx = std::ceil((double(x1) - x0) / g.cell_size + 1e-6), cz = std::ceil((double(z1) - z0) / g.cell_size + 1e-6);
        if (cx * cz <= double(1u << 20)) {
            g.cells_x = std::max(1u, std::uint32_t(cx));
            g.cells_z = std::max(1u, std::uint32_t(cz));
            break;
        }
        g.cell_size *= 2.f;
    }
    g.origin_x = x0;
    g.origin_z = z0;
    g.inv_cell = 1.f / g.cell_size;
    const std::size_t cells = std::size_t(g.cells_x) * g.cells_z;

    if (g.cell_storage.size() < cells + 1) {
        auto s = arena.alloc<std::uint32_t>(std::max(cells + 1, g.cell_storage.size() * 2));
        if (s.empty()) return false;
        g.cell_storage = s;
    }
    auto start = g.cell_storage.first(cells + 1);
    std::fill(start.begin(), start.end(), 0u);
    g.cell_start = start;  // clamp_range only needs cells_x/z + origin

    std::size_t total = 0, n_always = 0;
    for (const XzRect& r : rects) {
        std::uint32_t ix0, iz0, ix1, iz1;
        g.clamp_range(r.x0, r.z0, r.x1, r.z1, ix0, iz0, ix1, iz1);
        const std::size_t span_cells = std::size_t(ix1 - ix0 + 1) * (iz1 - iz0 + 1);
        if (span_cells > XzGrid::kMaxCellsPerItem) {
            ++n_always;
            continue;
        }
        total += span_cells;
        for (std::uint32_t iz = iz0; iz <= iz1; ++iz)
            for (std::uint32_t ix = ix0; ix <= ix1; ++ix) ++start[std::size_t(iz) * g.cells_x + ix + 1];
    }
    if (g.item_storage.size() < total) {
        auto s = arena.alloc<GridItem>(std::max(total, g.item_storage.size() * 2));
        if (s.empty() && total) return false;
        g.item_storage = s;
    }
    if (g.always_storage.size() < n_always) {
        auto s = arena.alloc<GridItem>(std::max(n_always, g.always_storage.size() * 2));
        if (s.empty()) return false;
        g.always_storage = s;
    }
    for (std::size_t c = 0; c < cells; ++c) start[c + 1] += start[c];
    // start[c] is now the write cursor of cell c; fill, then shift back.
    std::size_t a = 0;
    for (std::size_t i = 0; i < rects.size(); ++i) {
        const XzRect& r = rects[i];
        std::uint32_t ix0, iz0, ix1, iz1;
        g.clamp_range(r.x0, r.z0, r.x1, r.z1, ix0, iz0, ix1, iz1);
        if (std::size_t(ix1 - ix0 + 1) * (iz1 - iz0 + 1) > XzGrid::kMaxCellsPerItem) {
            g.always_storage[a++] = payload[i];
            continue;
        }
        for (std::uint32_t iz = iz0; iz <= iz1; ++iz)
            for (std::uint32_t ix = ix0; ix <= ix1; ++ix) g.item_storage[start[std::size_t(iz) * g.cells_x + ix]++] = payload[i];
    }
    for (std::size_t c = cells; c > 0; --c) start[c] = start[c - 1];
    start[0] = 0;
    g.cell_start = start;
    g.items = g.item_storage.first(total);
    g.always = g.always_storage.first(n_always);
    return true;
}

bool view_cooked_grid(XzGrid& g, std::span<const std::byte> sec, std::span<const GridItem> items) {
    if (sec.size() < sizeof(GridHeader)) return false;
    GridHeader h;
    std::memcpy(&h, sec.data(), sizeof h);
    const std::size_t cells = std::size_t(h.cells_x) * h.cells_z;
    if (!(h.cell_size > 0.f) || cells == 0 || sec.size() < sizeof(GridHeader) + (cells + 1) * 4) return false;
    std::span<const std::uint32_t> start{reinterpret_cast<const std::uint32_t*>(sec.data() + sizeof(GridHeader)), cells + 1};
    if (start[0] != 0 || start[cells] > items.size()) return false;
    for (std::size_t c = 0; c < cells; ++c)
        if (start[c] > start[c + 1]) return false;
    g = {};
    g.origin_x = h.origin_x;
    g.origin_z = h.origin_z;
    g.cell_size = h.cell_size;
    g.inv_cell = 1.f / h.cell_size;
    g.cells_x = h.cells_x;
    g.cells_z = h.cells_z;
    g.cell_start = start;
    g.items = items;
    return true;
}

// ------------------------------------------------------------------ helpers
namespace {
struct Bits {
    std::span<std::uint64_t> w;
    bool test_set(std::uint32_t i) {
        std::uint64_t& x = w[i >> 6];
        const std::uint64_t m = 1ull << (i & 63);
        const bool was = (x & m) != 0;
        x |= m;
        return was;
    }
    bool test(std::uint32_t i) const { return (w[i >> 6] >> (i & 63)) & 1u; }
};
Bits make_bits(Arena& a, std::size_t n) { return {a.alloc_zeroed<std::uint64_t>((n + 63) / 64 + 1)}; }

bool overlap3(const Aabb& a, const Aabb& b) {
    return a.min[0] <= b.max[0] && a.max[0] >= b.min[0] && a.min[1] <= b.max[1] && a.max[1] >= b.min[1] &&
           a.min[2] <= b.max[2] && a.max[2] >= b.min[2];
}

Aabb tri_box(const CollisionTri& t) {
    Aabb b{{t.v[0][0], t.v[0][1], t.v[0][2]}, {t.v[0][0], t.v[0][1], t.v[0][2]}};
    for (int k = 1; k < 3; ++k)
        for (int a = 0; a < 3; ++a) {
            b.min[a] = std::min(b.min[a], t.v[k][a]);
            b.max[a] = std::max(b.max[a], t.v[k][a]);
        }
    return b;
}

Aabb barrier_box(const Barrier& b) {
    Aabb r;
    for (int a = 0; a < 3; ++a) {
        r.min[a] = std::min(b.a[a], b.b[a]);
        r.max[a] = std::max(b.a[a], b.b[a]);
    }
    r.max[1] += std::max(0.f, b.height);
    return r;
}

// Slab test; returns entry distance (clamped to 0) in tnear.
bool ray_box(Vec3 o, Vec3 d, const Aabb& b, float tmax, float& tnear) {
    float t0 = 0.f, t1 = tmax;
    const float oo[3] = {o.x, o.y, o.z}, dd[3] = {d.x, d.y, d.z};
    for (int a = 0; a < 3; ++a) {
        if (dd[a] == 0.f) {
            if (oo[a] < b.min[a] || oo[a] > b.max[a]) return false;
            continue;
        }
        const float inv = 1.f / dd[a];
        float ta = (b.min[a] - oo[a]) * inv, tb = (b.max[a] - oo[a]) * inv;
        if (ta > tb) std::swap(ta, tb);
        t0 = std::max(t0, ta);
        t1 = std::min(t1, tb);
        if (t0 > t1) return false;
    }
    tnear = t0;
    return true;
}

// Moller-Trumbore, double-sided.
bool ray_tri(Vec3 o, Vec3 d, const CollisionTri& t, float& out_t) {
    const float e1[3] = {t.v[1][0] - t.v[0][0], t.v[1][1] - t.v[0][1], t.v[1][2] - t.v[0][2]};
    const float e2[3] = {t.v[2][0] - t.v[0][0], t.v[2][1] - t.v[0][1], t.v[2][2] - t.v[0][2]};
    const float p[3] = {d.y * e2[2] - d.z * e2[1], d.z * e2[0] - d.x * e2[2], d.x * e2[1] - d.y * e2[0]};
    const float det = e1[0] * p[0] + e1[1] * p[1] + e1[2] * p[2];
    if (std::fabs(det) < 1e-12f) return false;
    const float inv = 1.f / det;
    const float s[3] = {o.x - t.v[0][0], o.y - t.v[0][1], o.z - t.v[0][2]};
    const float u = (s[0] * p[0] + s[1] * p[1] + s[2] * p[2]) * inv;
    if (u < 0.f || u > 1.f) return false;
    const float q[3] = {s[1] * e1[2] - s[2] * e1[1], s[2] * e1[0] - s[0] * e1[2], s[0] * e1[1] - s[1] * e1[0]};
    const float v = (d.x * q[0] + d.y * q[1] + d.z * q[2]) * inv;
    if (v < 0.f || u + v > 1.f) return false;
    out_t = (e2[0] * q[0] + e2[1] * q[1] + e2[2] * q[2]) * inv;
    return out_t >= 0.f;
}

// 2D DDA over grid cells along the ray's XZ projection, in increasing t. fn(ix, iz, t_enter) -> keep going.
template <class Fn>
void walk_cells(const XzGrid& g, Vec3 o, Vec3 d, float tmax, Fn&& fn) {
    if (g.empty()) return;
    const float gx0 = g.origin_x, gz0 = g.origin_z;
    const float gx1 = gx0 + g.cells_x * g.cell_size, gz1 = gz0 + g.cells_z * g.cell_size;
    float t0 = 0.f, t1 = tmax;
    const float oo[2] = {o.x, o.z}, dd[2] = {d.x, d.z}, lo[2] = {gx0, gz0}, hi[2] = {gx1, gz1};
    for (int a = 0; a < 2; ++a) {
        if (dd[a] == 0.f) {
            if (oo[a] < lo[a] || oo[a] > hi[a]) return;
            continue;
        }
        float ta = (lo[a] - oo[a]) / dd[a], tb = (hi[a] - oo[a]) / dd[a];
        if (ta > tb) std::swap(ta, tb);
        t0 = std::max(t0, ta);
        t1 = std::min(t1, tb);
        if (t0 > t1) return;
    }
    std::uint32_t ix, iz, jx, jz;
    g.clamp_range(o.x + d.x * t0, o.z + d.z * t0, o.x + d.x * t0, o.z + d.z * t0, ix, iz, jx, jz);
    const int sx = d.x > 0 ? 1 : d.x < 0 ? -1 : 0, sz = d.z > 0 ? 1 : d.z < 0 ? -1 : 0;
    float tnx = sx ? (gx0 + (ix + (sx > 0)) * g.cell_size - o.x) / d.x : FLT_MAX;
    float tnz = sz ? (gz0 + (iz + (sz > 0)) * g.cell_size - o.z) / d.z : FLT_MAX;
    const float dtx = sx ? g.cell_size / std::fabs(d.x) : FLT_MAX, dtz = sz ? g.cell_size / std::fabs(d.z) : FLT_MAX;
    float t = t0;
    for (;;) {
        if (!fn(ix, iz, t)) return;
        if (tnx < tnz) {
            if (tnx > t1) return;
            t = tnx;
            tnx += dtx;
            if ((sx < 0 && ix == 0) || (sx > 0 && ix + 1 >= g.cells_x)) return;
            ix += sx;
        } else {
            if (tnz > t1 || sz == 0) return;
            t = tnz;
            tnz += dtz;
            if ((sz < 0 && iz == 0) || (sz > 0 && iz + 1 >= g.cells_z)) return;
            iz += sz;
        }
    }
}

std::string_view prefix_family(std::string_view name) {
    // name.split("_")[0].split("(")[0].strip()  (lower-cased by the comparison)
    name = name.substr(0, name.find('_'));
    name = name.substr(0, name.find('('));
    auto ws = [](char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; };
    while (!name.empty() && ws(name.front())) name.remove_prefix(1);
    while (!name.empty() && ws(name.back())) name.remove_suffix(1);
    return name;
}

char lower(char c) { return (c >= 'A' && c <= 'Z') ? char(c - 'A' + 'a') : c; }
bool iequals(std::string_view a, std::string_view b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (lower(a[i]) != lower(b[i])) return false;
    return true;
}
bool istarts_with(std::string_view s, std::string_view p) { return s.size() >= p.size() && iequals(s.substr(0, p.size()), p); }

// Model::subtype codes of the camera-facing display classes ("Point-Facing", "Axis-Facing", "Multi-Facing").
bool is_facing_subtype(std::uint32_t st) { return st == 1 || st == 2 || st == 5; }
}  // namespace

// ------------------------------------------------------------------ object queries
std::span<std::uint32_t> query_objects_aabb(const TrackWorld& w, const Aabb& box, Arena& out) {
    EOD_ZONE("eod::core::query_objects_aabb");
    const XzGrid& g = w.object_grid();
    const std::size_t bound = std::min<std::size_t>(g.candidate_bound(box.min[0], box.min[2], box.max[0], box.max[2]), w.object_count());
    if (bound == 0) return {};
    Bits seen = make_bits(out, w.object_count());
    auto res = out.alloc<std::uint32_t>(bound);
    if (res.empty() || seen.w.empty()) return {};
    std::size_t k = 0;
    g.for_each_candidate(box.min[0], box.min[2], box.max[0], box.max[2], [&](const GridItem& it) {
        if (seen.test_set(it.index) || !w.object_alive(it.index)) return;
        if (overlap3(w.world_aabbs[it.index], box)) res[k++] = it.index;
    });
    return out.shrink_last(res, k);
}

std::span<std::uint32_t> query_objects_point(const TrackWorld& w, Vec3 p, Arena& out) {
    return query_objects_aabb(w, Aabb{{p.x, p.y, p.z}, {p.x, p.y, p.z}}, out);
}

std::span<std::uint32_t> query_objects_ray(const TrackWorld& w, Vec3 o, Vec3 d, float tmax, Arena& out) {
    EOD_ZONE("eod::core::query_objects_ray");
    const XzGrid& g = w.object_grid();
    const std::size_t n = w.object_count();
    if (n == 0) return {};
    Bits seen = make_bits(out, n);
    auto res = out.alloc<std::uint32_t>(n);
    if (res.empty() || seen.w.empty()) return {};
    std::size_t k = 0;
    auto test = [&](const GridItem& it) {
        if (seen.test_set(it.index) || !w.object_alive(it.index)) return;
        float tn;
        if (ray_box(o, d, w.world_aabbs[it.index], tmax, tn)) res[k++] = it.index;
    };
    for (const GridItem& it : g.always) test(it);
    walk_cells(g, o, d, tmax, [&](std::uint32_t ix, std::uint32_t iz, float) {
        const std::size_t c = std::size_t(iz) * g.cells_x + ix;
        for (std::uint32_t i = g.cell_start[c]; i < g.cell_start[c + 1]; ++i) test(g.items[i]);
        return true;
    });
    return out.shrink_last(res, k);
}

bool pick_object(const TrackWorld& w, Vec3 o, Vec3 d, float tmax, std::uint32_t event_bits, RayHit& hit) {
    EOD_ZONE("eod::core::pick_object");
    const XzGrid& g = w.object_grid();
    hit = RayHit{};
    hit.t = tmax;
    auto test = [&](const GridItem& it) {
        const std::uint32_t i = it.index;
        if (!w.object_alive(i) || (w.visibility_event_masks[i] & event_bits) == 0) return;
        float tn;
        if (ray_box(o, d, w.world_aabbs[i], hit.t, tn) && (tn < hit.t || hit.index == kInvalid)) {
            hit.t = tn;
            hit.index = i;
        }
    };
    for (const GridItem& it : g.always) test(it);
    walk_cells(g, o, d, tmax, [&](std::uint32_t ix, std::uint32_t iz, float t_enter) {
        // Items span cells, so a hit found earlier may lie beyond this cell; stop once the cell
        // starts past the best hit.
        if (hit.index != kInvalid && t_enter > hit.t) return false;
        const std::size_t c = std::size_t(iz) * g.cells_x + ix;
        for (std::uint32_t i = g.cell_start[c]; i < g.cell_start[c + 1]; ++i) test(g.items[i]);
        return true;
    });
    if (hit.index == kInvalid) return false;
    // Face normal of the AABB at the hit point (largest normalized offset from the centre).
    const Aabb& b = w.world_aabbs[hit.index];
    const float p[3] = {o.x + d.x * hit.t, o.y + d.y * hit.t, o.z + d.z * hit.t};
    int axis = 0;
    float best = -1.f, sign = 1.f;
    for (int a = 0; a < 3; ++a) {
        const float c = 0.5f * (b.min[a] + b.max[a]), h = 0.5f * (b.max[a] - b.min[a]);
        const float r = h > 0.f ? std::fabs(p[a] - c) / h : 0.f;
        if (r > best) {
            best = r;
            axis = a;
            sign = p[a] >= c ? 1.f : -1.f;
        }
    }
    float n[3] = {0, 0, 0};
    n[axis] = sign;
    hit.normal = {n[0], n[1], n[2]};
    return true;
}

// ------------------------------------------------------------------ collision queries
namespace {
template <class Test>
std::span<std::uint32_t> query_static(const TrackWorld& w, GridItemKind kind, std::size_t n, const Aabb& box, Arena& out, Test&& test) {
    const XzGrid& g = w.static_grid();
    if (n == 0) return {};
    const std::size_t bound = std::min(g.candidate_bound(box.min[0], box.min[2], box.max[0], box.max[2]), n);
    if (bound == 0) return {};
    Bits seen = make_bits(out, n);
    auto res = out.alloc<std::uint32_t>(bound);
    if (res.empty() || seen.w.empty()) return {};
    std::size_t k = 0;
    g.for_each_candidate(box.min[0], box.min[2], box.max[0], box.max[2], [&](const GridItem& it) {
        if (it.kind != kind || seen.test_set(it.index)) return;
        if (test(it.index)) res[k++] = it.index;
    });
    std::sort(res.begin(), res.begin() + std::ptrdiff_t(k));
    return out.shrink_last(res, k);
}
}  // namespace

std::span<std::uint32_t> query_collision_tris(const TrackWorld& w, const Aabb& box, Arena& out) {
    EOD_ZONE("eod::core::query_collision_tris");
    return query_static(w, GridItemKind::CollisionTri, w.collision_tris.size(), box, out,
                        [&](std::uint32_t i) { return overlap3(tri_box(w.collision_tris[i]), box); });
}

std::span<std::uint32_t> query_barriers(const TrackWorld& w, const Aabb& box, Arena& out) {
    EOD_ZONE("eod::core::query_barriers");
    return query_static(w, GridItemKind::Barrier, w.barriers.size(), box, out,
                        [&](std::uint32_t i) { return overlap3(barrier_box(w.barriers[i]), box); });
}

bool raycast_collision(const TrackWorld& w, Vec3 o, Vec3 d, float tmax, RayHit& hit) {
    EOD_ZONE("eod::core::raycast_collision");
    hit = RayHit{};
    hit.t = tmax;
    const auto nodes = w.bvh_nodes;
    if (nodes.empty()) return false;
    std::uint32_t stack[64];
    int sp = 0;
    stack[sp++] = 0;
    while (sp) {
        const BvhNode& nd = nodes[stack[--sp]];
        float tn;
        if (!ray_box(o, d, nd.bounds, hit.t, tn)) continue;
        if (nd.count) {
            for (std::uint32_t i = nd.left_or_first; i < nd.left_or_first + nd.count; ++i) {
                const std::uint32_t ti = w.bvh_tri_indices[i];
                float t;
                if (ray_tri(o, d, w.collision_tris[ti], t) && t <= hit.t) {
                    hit.t = t;
                    hit.index = ti;
                }
            }
        } else if (sp + 2 <= 64) {
            stack[sp++] = nd.left_or_first + 1;
            stack[sp++] = nd.left_or_first;
        }
    }
    if (hit.index == kInvalid) return false;
    const auto& n = w.collision_tris[hit.index].normal;
    hit.normal = {n[0], n[1], n[2]};
    return true;
}

std::optional<float> ground_height(const TrackWorld& w, float x, float z, float from_y) {
    if (w.bvh_nodes.empty()) return std::nullopt;
    const Aabb& root = w.bvh_nodes[0].bounds;
    if (from_y == FLT_MAX) from_y = root.max[1] + 1.f;
    const float span = from_y - root.min[1] + 1.f;
    if (!(span > 0.f)) return std::nullopt;
    RayHit h;
    if (!raycast_collision(w, Vec3{x, from_y, z}, Vec3{0.f, -1.f, 0.f}, span, h)) return std::nullopt;
    return from_y - h.t;
}

// ------------------------------------------------------------------ editor queries
// Mapping from world_loader.py object fields to cooked data:
//   obj.model_key -> model_ids; obj.category -> Models[].category string; obj.textures[0] ->
//   material name of the model's first mesh part; obj.subtype in {Point,Axis,Multi}-Facing ->
//   Model::subtype in {1,2,5}; obj.source == "Retail" -> every cooked object; obj.deleted ->
//   EDIT_DELETED; SOBL box footprint -> XZ bounds of Barrier a/b; above_ground -> Barrier::height.
std::span<std::uint32_t> find_similar_objects(const TrackWorld& w, std::uint32_t seed, std::uint32_t event_bits, Arena& out) {
    EOD_ZONE("eod::core::find_similar_objects");
    const std::uint32_t n = w.object_count();
    if (seed >= n || (w.edit_flags[seed] & EDIT_DELETED)) return {};
    const std::uint32_t seed_model = w.model_ids[seed];
    const std::string_view seed_tex = w.model_primary_texture(seed_model);
    const std::string_view seed_cat = w.model_category(seed_model);
    const std::string_view seed_prefix = prefix_family(w.object_name(seed));
    auto res = out.alloc<std::uint32_t>(n);
    if (res.empty()) return {};
    std::size_t k = 0;
    for (std::uint32_t i = 0; i < n; ++i) {
        if (!w.object_alive(i) || (w.visibility_event_masks[i] & event_bits) == 0) continue;
        const std::uint32_t m = w.model_ids[i];
        if (m == seed_model) {
            res[k++] = i;
            continue;
        }
        const std::string_view cat = w.model_category(m);
        if (!seed_tex.empty()) {
            const std::string_view tex = w.model_primary_texture(m);
            if (!tex.empty() && iequals(tex, seed_tex) && cat == seed_cat) res[k++] = i;
            continue;
        }
        if (seed_prefix.size() >= 3 && cat == seed_cat && iequals(prefix_family(w.object_name(i)), seed_prefix)) res[k++] = i;
    }
    return out.shrink_last(res, k);
}

TwinsAndBarriers find_overlapping_lod_twins_and_barriers(const TrackWorld& w, std::span<const std::uint32_t> targets, Arena& out) {
    EOD_ZONE("eod::core::find_overlapping_lod_twins_and_barriers");
    TwinsAndBarriers r;
    const std::uint32_t n = w.object_count();
    if (n == 0 || targets.empty()) return r;
    Bits is_target = make_bits(out, n);
    Bits cand = make_bits(out, n);
    Bits bcand = make_bits(out, w.barriers.size());
    auto tlist = out.alloc<std::uint32_t>(targets.size());
    if (is_target.w.empty() || cand.w.empty() || bcand.w.empty() || tlist.empty()) return r;
    std::size_t nt = 0;
    for (std::uint32_t t : targets) {
        if (t >= n) continue;
        is_target.test_set(t);
        if (w.model_ids[t] < w.models.size()) tlist[nt++] = t;  // target_boxes skips model-less targets
    }
    // Candidate superset via the grids: other.position within 4.5 m (XZ) of src.position, or other's
    // AABB within 1.2 m of src's AABB in XZ (object footprints include the pivot position).
    const XzGrid& og = w.object_grid();
    const XzGrid& sg = w.static_grid();
    for (std::size_t j = 0; j < nt; ++j) {
        const Aabb& b = w.world_aabbs[tlist[j]];
        const Vec3& p = w.positions[tlist[j]];
        const float x0 = std::min(b.min[0] - 1.2f, p.x - 4.5f), x1 = std::max(b.max[0] + 1.2f, p.x + 4.5f);
        const float z0 = std::min(b.min[2] - 1.2f, p.z - 4.5f), z1 = std::max(b.max[2] + 1.2f, p.z + 4.5f);
        og.for_each_candidate(x0, z0, x1, z1, [&](const GridItem& it) { cand.test_set(it.index); });
        sg.for_each_candidate(b.min[0] - 1.2f, b.min[2] - 1.2f, b.max[0] + 1.2f, b.max[2] + 1.2f, [&](const GridItem& it) {
            if (it.kind == GridItemKind::Barrier) bcand.test_set(it.index);
        });
    }

    auto twins = out.alloc<std::uint32_t>(n);
    if (twins.empty()) return r;
    std::size_t k = 0;
    for (std::size_t wi = 0; wi < cand.w.size(); ++wi) {
        for (std::uint64_t bits = cand.w[wi]; bits; bits &= bits - 1) {
            const std::uint32_t oi = std::uint32_t(wi * 64 + std::uint32_t(std::countr_zero(bits)));
            if (oi >= n || is_target.test(oi) || (w.edit_flags[oi] & EDIT_DELETED)) continue;
            const std::uint32_t om = w.model_ids[oi];
            if (om >= w.models.size()) continue;
            const std::string_view cat = w.model_category(om);
            if (cat != "billboard" && cat != "static" && cat != "optional-terrain") continue;
            const Aabb& ob = w.world_aabbs[oi];
            const Vec3& op = w.positions[oi];
            const bool is_lod_like = cat == "billboard" || istarts_with(w.object_name(oi), "lod") ||
                                     is_facing_subtype(w.models[om].subtype);
            const float other_span = std::max(ob.max[0] - ob.min[0], ob.max[2] - ob.min[2]);
            for (std::size_t j = 0; j < nt; ++j) {
                const std::uint32_t si = tlist[j];
                const Aabb& sb = w.world_aabbs[si];
                const Vec3& sp = w.positions[si];
                const float dx = std::max({0.f, ob.min[0] - sb.max[0], sb.min[0] - ob.max[0]});
                const float dy = std::max({0.f, ob.min[1] - sb.max[1], sb.min[1] - ob.max[1]});
                const float dz = std::max({0.f, ob.min[2] - sb.max[2], sb.min[2] - ob.max[2]});
                const double dist_p = std::hypot(double(op.x) - sp.x, double(op.z) - sp.z);
                if (is_lod_like && (dist_p <= 4.5 || (dx <= 1.2f && dz <= 1.2f && dy <= 2.5f))) {
                    const float src_span = std::max({sb.max[0] - sb.min[0], sb.max[2] - sb.min[2], 4.f});
                    if (other_span <= src_span * 2.5f + 4.f) {
                        twins[k++] = oi;
                        break;
                    }
                } else if ((istarts_with(w.object_name(si), "lod") || w.model_category(w.model_ids[si]) == "billboard") &&
                           dist_p <= 3.5 && std::fabs(double(op.y) - sp.y) <= 3.5) {
                    if (other_span <= 30.f) {
                        twins[k++] = oi;
                        break;
                    }
                }
            }
        }
    }
    r.twins = out.shrink_last(twins, k);

    auto recs = out.alloc<std::uint32_t>(w.barriers.size());
    std::size_t kb = 0;
    if (!recs.empty()) {
        for (std::uint32_t bi = 0; bi < w.barriers.size(); ++bi) {
            if (!bcand.test(bi)) continue;
            const Barrier& br = w.barriers[bi];
            if (br.height <= -0.4f) continue;
            if (std::find(recs.begin(), recs.begin() + std::ptrdiff_t(kb), br.record_index) != recs.begin() + std::ptrdiff_t(kb))
                continue;
            const float rlo_x = std::min(br.a[0], br.b[0]), rhi_x = std::max(br.a[0], br.b[0]);
            const float rlo_z = std::min(br.a[2], br.b[2]), rhi_z = std::max(br.a[2], br.b[2]);
            for (std::size_t j = 0; j < nt; ++j) {
                const Aabb& sb = w.world_aabbs[tlist[j]];
                if (rhi_x >= sb.min[0] - 1.2f && rlo_x <= sb.max[0] + 1.2f && rhi_z >= sb.min[2] - 1.2f && rlo_z <= sb.max[2] + 1.2f) {
                    recs[kb++] = br.record_index;
                    break;
                }
            }
        }
        r.barrier_records = out.shrink_last(recs, kb);
    }
    return r;
}

StaticOverlap static_overlap_counts(const TrackWorld& w, std::uint32_t obj, bool use_initial, Arena& out) {
    EOD_ZONE("eod::core::static_overlap_counts");
    StaticOverlap r;
    if (obj >= w.object_count() || w.model_ids[obj] >= w.models.size()) return r;
    double lo[3], hi[3];
    if (use_initial) {
        const Vec3 p = w.initial_positions[obj];
        const Aabb& lb = w.models[w.model_ids[obj]].local_bounds;
        const double pv[3] = {p.x, p.y, p.z};
        for (int a = 0; a < 3; ++a) {
            lo[a] = pv[a] + double(lb.min[a]);
            hi[a] = pv[a] + double(lb.max[a]);
        }
    } else {
        const Aabb& b = w.world_aabbs[obj];
        for (int a = 0; a < 3; ++a) {
            lo[a] = b.min[a];
            hi[a] = b.max[a];
        }
    }
    const double min_x = lo[0] - 0.5, max_x = hi[0] + 0.5;
    const double min_y = lo[1] - 6.0, max_y = hi[1] + 6.0;
    const double min_z = lo[2] - 0.5, max_z = hi[2] + 0.5;
    const XzGrid& g = w.static_grid();
    const float qx0 = float(min_x), qz0 = float(min_z), qx1 = float(max_x), qz1 = float(max_z);

    if (!w.collision_tris.empty()) {
        Bits seen = make_bits(out, w.collision_tris.size());
        if (!seen.w.empty())
            g.for_each_candidate(qx0, qz0, qx1, qz1, [&](const GridItem& it) {
                if (it.kind != GridItemKind::CollisionTri || seen.test_set(it.index)) return;
                const CollisionTri& t = w.collision_tris[it.index];
                const double cx = (double(t.v[0][0]) + t.v[1][0] + t.v[2][0]) / 3.0;
                const double cy = (double(t.v[0][1]) + t.v[1][1] + t.v[2][1]) / 3.0;
                const double cz = (double(t.v[0][2]) + t.v[1][2] + t.v[2][2]) / 3.0;
                if (min_x <= cx && cx <= max_x && min_z <= cz && cz <= max_z && min_y <= cy && cy <= max_y) ++r.collision_tri_count;
            });
    }
    if (!w.barriers.empty()) {
        Bits seen = make_bits(out, w.barriers.size());
        auto recs = out.alloc<std::uint32_t>(w.barriers.size());
        if (seen.w.empty() || recs.empty()) return r;
        g.for_each_candidate(qx0, qz0, qx1, qz1, [&](const GridItem& it) {
            if (it.kind == GridItemKind::Barrier) seen.test_set(it.index);
        });
        std::size_t k = 0;
        for (std::uint32_t bi = 0; bi < w.barriers.size(); ++bi) {  // barrier (record) order, like the Python
            if (!seen.test(bi)) continue;
            const Barrier& b = w.barriers[bi];
            const double rlo_x = std::min(b.a[0], b.b[0]), rhi_x = std::max(b.a[0], b.b[0]);
            const double rlo_z = std::min(b.a[2], b.b[2]), rhi_z = std::max(b.a[2], b.b[2]);
            if (rhi_x >= min_x && rlo_x <= max_x && rhi_z >= min_z && rlo_z <= max_z) recs[k++] = b.record_index;
        }
        r.barrier_records = out.shrink_last(recs, k);
    }
    return r;
}

}  // namespace eod::core
