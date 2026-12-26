#include "cooker/surface_check.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <map>
#include <tuple>
#include <unordered_map>

namespace eod::cooker {
namespace A = eod::assets;
namespace {

constexpr double kGap = 0.004;       // surfaces closer than this flicker at racing distances
constexpr double kMinOverlap = 0.05; // square metres
constexpr double kCell = 12.0;

struct Tri {
    double v[3][3], n[3], area;
    float uv[3][2];
    float shade;  // mean vertex colour
    uint32_t part, object, model;
};
struct Overlap {
    double area = 0, height = 0, biggest = 0, at[3] = {};
    double differing = 0;  // area where the two show something different
    uint32_t triangles = 0;
};
using PartPair = std::pair<uint32_t, uint32_t>;  // first < second

// The cooked world pass draws these; everything else (sky, lights, movers) has its own path.
bool in_world_pass(const A::Model &m) { return m.subtype == 0 || m.subtype == 20 || m.subtype == 33; }

std::string name_of(const TrackSurfaces &s, uint32_t material) {
    if (material >= s.materials.size() || s.materials[material].name >= s.strings.size()) return {};
    const char *p = s.strings.data() + s.materials[material].name;
    return std::string(p, strnlen(p, s.strings.size() - s.materials[material].name));
}

template <class Fn> void each_triangle(const TrackSurfaces &s, bool with_blend, Fn &&fn) {
    for (uint32_t o = 0; o < s.model_ids.size(); ++o) {
        if (s.model_ids[o] >= s.models.size()) continue;
        const A::Model &m = s.models[s.model_ids[o]];
        if (!in_world_pass(m)) continue;
        const float *w = &s.matrices[size_t(o) * 16];
        for (uint32_t p = m.first_part; p < m.first_part + m.part_count; ++p) {
            const A::MeshPart &part = s.parts[p];
            if (!with_blend && part.material < s.materials.size() && s.materials[part.material].alpha == A::AlphaKind::Blend) continue;
            for (uint32_t k = 0; k + 2 < part.index_count; k += 3) {
                Tri t;
                t.part = p; t.object = o; t.model = s.model_ids[o]; t.shade = 0;
                for (int j = 0; j < 3; ++j) {
                    const A::Vertex &v = s.vertices[part.base_vertex + s.indices[part.first_index + k + uint32_t(j)]];
                    for (int r = 0; r < 3; ++r) t.v[j][r] = double(w[r]) * v.p[0] + double(w[4 + r]) * v.p[1] + double(w[8 + r]) * v.p[2] + w[12 + r];
                    t.uv[j][0] = v.uv[0]; t.uv[j][1] = v.uv[1];
                    t.shade += float(v.c[0] + v.c[1] + v.c[2]) / 9.0f;
                }
                double a[3], b[3];
                for (int r = 0; r < 3; ++r) { a[r] = t.v[1][r] - t.v[0][r]; b[r] = t.v[2][r] - t.v[0][r]; }
                t.n[0] = a[1] * b[2] - a[2] * b[1]; t.n[1] = a[2] * b[0] - a[0] * b[2]; t.n[2] = a[0] * b[1] - a[1] * b[0];
                const double l = std::sqrt(t.n[0] * t.n[0] + t.n[1] * t.n[1] + t.n[2] * t.n[2]);
                t.area = l / 2;
                if (l > 0) for (double &x : t.n) x /= l;
                fn(t);
            }
        }
    }
}

struct P2 { double x, y; };

// Area shared by two triangles on one plane, and a point inside it on a's plane.
double shared_area(const Tri &a, const Tri &b, double at[3]) {
    int k = 0;
    for (int i = 1; i < 3; ++i) if (std::fabs(a.n[i]) > std::fabs(a.n[k])) k = i;
    const int u = (k + 1) % 3, w = (k + 2) % 3;
    P2 poly[2][12], clip[3];
    int count = 3;
    for (int i = 0; i < 3; ++i) { poly[0][i] = {a.v[i][u], a.v[i][w]}; clip[i] = {b.v[i][u], b.v[i][w]}; }
    if ((clip[1].x - clip[0].x) * (clip[2].y - clip[0].y) < (clip[2].x - clip[0].x) * (clip[1].y - clip[0].y)) std::swap(clip[1], clip[2]);
    for (int i = 0; i < 3 && count; ++i) {
        const P2 A0 = clip[i], B0 = clip[(i + 1) % 3], *in = poly[i & 1];
        P2 *out = poly[(i + 1) & 1];
        int n = 0;
        auto side = [&](P2 q) { return (B0.x - A0.x) * (q.y - A0.y) - (B0.y - A0.y) * (q.x - A0.x); };
        for (int j = 0; j < count; ++j) {
            const P2 c = in[j], d = in[(j + 1) % count];
            const double e = side(c), f = side(d);
            if (e >= 0) out[n++] = c;
            if ((e >= 0) != (f >= 0)) { const double r = e / (e - f); out[n++] = {c.x + (d.x - c.x) * r, c.y + (d.y - c.y) * r}; }
        }
        count = n;
    }
    if (count < 3) return 0;
    const P2 *p = poly[1];
    double area = 0, cx = 0, cy = 0;
    for (int j = 0; j < count; ++j) {
        const P2 c = p[j], d = p[(j + 1) % count];
        area += c.x * d.y - d.x * c.y; cx += c.x; cy += c.y;
    }
    at[u] = cx / count; at[w] = cy / count;
    at[k] = a.v[0][k] - (a.n[u] * (at[u] - a.v[0][u]) + a.n[w] * (at[w] - a.v[0][w])) / a.n[k];
    return std::fabs(area) / 2 / std::fabs(a.n[k]);
}

void uv_at(const Tri &t, const double at[3], double uv[2]) {
    double e0[3], e1[3], e2[3], d00 = 0, d01 = 0, d11 = 0, d20 = 0, d21 = 0;
    for (int r = 0; r < 3; ++r) {
        e0[r] = t.v[1][r] - t.v[0][r]; e1[r] = t.v[2][r] - t.v[0][r]; e2[r] = at[r] - t.v[0][r];
        d00 += e0[r] * e0[r]; d01 += e0[r] * e1[r]; d11 += e1[r] * e1[r]; d20 += e2[r] * e0[r]; d21 += e2[r] * e1[r];
    }
    const double d = d00 * d11 - d01 * d01, b = d ? (d11 * d20 - d01 * d21) / d : 0, c = d ? (d00 * d21 - d01 * d20) / d : 0;
    for (int k = 0; k < 2; ++k) uv[k] = t.uv[0][k] + b * (t.uv[1][k] - t.uv[0][k]) + c * (t.uv[2][k] - t.uv[0][k]);
}

// Overlaps of depth-writing surfaces, by part pair. height > 0: the second part of the pair is higher.
std::map<PartPair, Overlap> find_overlaps(const TrackSurfaces &s) {
    std::vector<Tri> t;
    each_triangle(s, false, [&](const Tri &x) { if (x.area > 0.01) t.push_back(x); });
    std::map<PartPair, Overlap> out;
    std::unordered_map<uint64_t, std::vector<uint32_t>> grid;
    std::vector<uint32_t> tested(t.size(), std::numeric_limits<uint32_t>::max());
    for (uint32_t i = 0; i < t.size(); ++i) {
        const Tri &a = t[i];
        const auto [x0, x1] = std::minmax({a.v[0][0], a.v[1][0], a.v[2][0]});
        const auto [z0, z1] = std::minmax({a.v[0][2], a.v[1][2], a.v[2][2]});
        if (!(std::fabs(x0) < 1e5 && std::fabs(x1) < 1e5 && std::fabs(z0) < 1e5 && std::fabs(z1) < 1e5)) continue;
        for (int x = int(std::floor(x0 / kCell)); x <= int(std::floor(x1 / kCell)); ++x)
            for (int z = int(std::floor(z0 / kCell)); z <= int(std::floor(z1 / kCell)); ++z) {
                auto &cell = grid[(uint64_t(uint32_t(x)) << 32) | uint32_t(z)];
                for (uint32_t j : cell) {
                    if (tested[j] == i) continue;
                    tested[j] = i;
                    const Tri &b = t[j];
                    if (!s.visibility.empty() && !(s.visibility[a.object] & s.visibility[b.object])) continue;
                    if (std::fabs(a.n[0] * b.n[0] + a.n[1] * b.n[1] + a.n[2] * b.n[2]) < 0.9995) continue;
                    double near = 0;
                    for (int k = 0; k < 3; ++k) near += b.n[k] * (a.v[0][k] - b.v[0][k]);
                    if (std::fabs(near) > 1.0) continue;
                    double at[3];
                    const double area = shared_area(a, b, at);
                    if (area < kMinOverlap) continue;
                    double h = 0;
                    for (int k = 0; k < 3; ++k) h += b.n[k] * (at[k] - b.v[0][k]);
                    if (std::fabs(h) > kGap) continue;
                    // Only level ground has a meaningful "higher".
                    h = std::fabs(b.n[1]) > 0.5 ? (b.n[1] < 0 ? -h : h) : 0;
                    double ua[2], ub[2];
                    uv_at(a, at, ua); uv_at(b, at, ub);
                    double du = 0;
                    for (int k = 0; k < 2; ++k) { const double d = ua[k] - ub[k]; du = std::max(du, std::fabs(d - std::round(d))); }
                    const bool same = s.parts[a.part].material == s.parts[b.part].material && du < 0.02 && std::fabs(a.shade - b.shade) < 6;
                    const bool swap = a.part < b.part;
                    Overlap &o = out[swap ? PartPair{a.part, b.part} : PartPair{b.part, a.part}];
                    o.area += area; o.height += (swap ? -h : h) * area; ++o.triangles;
                    if (!same) o.differing += area;
                    if (area > o.biggest) { o.biggest = area; std::copy(at, at + 3, o.at); }
                }
                cell.push_back(i);
            }
    }
    for (auto &[k, o] : out) o.height /= o.area;
    return out;
}

template <class T> bool section(std::span<const uint8_t> f, A::Section id, std::span<const T> &out) {
    const auto *h = reinterpret_cast<const A::FileHeader *>(f.data());
    const auto *e = reinterpret_cast<const A::SectionEntry *>(f.data() + sizeof *h);
    for (uint32_t i = 0; i < h->section_count; ++i) {
        if (e[i].id != id) continue;
        const uint64_t bytes = e[i].count * e[i].stride;
        if (e[i].offset > f.size() || bytes > f.size() - e[i].offset || bytes % sizeof(T)) return false;
        out = {reinterpret_cast<const T *>(f.data() + e[i].offset), size_t(bytes / sizeof(T))};
        return true;
    }
    return false;
}

}  // namespace

void assign_layers(const TrackSurfaces &s, std::span<A::MeshPart> parts) {
    for (auto &p : parts) p.reserved = 0;
    const auto overlaps = find_overlaps(s);
    std::vector<uint32_t> model_of(parts.size(), A::kInvalid);
    for (uint32_t m = 0; m < s.models.size(); ++m)
        for (uint32_t p = 0; p < s.models[m].part_count; ++p) model_of[s.models[m].first_part + p] = m;
    std::vector<double> material_area(s.materials.size() + 1, 0.0);
    each_triangle(s, false, [&](const Tri &t) { material_area[std::min<size_t>(parts[t.part].material, s.materials.size())] += t.area; });

    // Inside one model the artist's order is the paint order. It also settles the same two textures elsewhere.
    auto key = [&](uint32_t a, uint32_t b) { return PartPair{parts[a].material, parts[b].material}; };
    std::map<PartPair, double> order;  // > 0: second material is painted over the first
    for (const auto &[pp, o] : overlaps)
        if (model_of[pp.first] == model_of[pp.second] && parts[pp.first].material != parts[pp.second].material) {
            const auto k = key(pp.first, pp.second);
            if (k.first < k.second) order[k] += o.area; else order[{k.second, k.first}] -= o.area;
        }
    struct Edge { uint32_t under, over; double area; };
    std::vector<Edge> edges;
    for (const auto &[pp, o] : overlaps) {
        if (pp.first == pp.second) continue;
        bool second_over = true;
        const auto k = key(pp.first, pp.second);
        const auto vote = order.find({std::min(k.first, k.second), std::max(k.first, k.second)});
        const double a = material_area[std::min<size_t>(k.first, s.materials.size())], b = material_area[std::min<size_t>(k.second, s.materials.size())];
        if (std::fabs(o.height) > 0.002) second_over = o.height > 0;
        else if (k.first != k.second && vote != order.end() && vote->second != 0) second_over = (vote->second > 0) == (k.first < k.second);
        else if (k.first != k.second && a != b) second_over = b < a;  // detail goes over the base
        edges.push_back(second_over ? Edge{pp.first, pp.second, o.area} : Edge{pp.second, pp.first, o.area});
    }
    // Largest overlaps decide first; an edge that would contradict them is dropped.
    std::stable_sort(edges.begin(), edges.end(), [](const Edge &x, const Edge &y) { return x.area > y.area; });
    std::vector<std::vector<uint32_t>> over(parts.size());
    std::vector<uint32_t> mark(parts.size(), 0), stack;
    uint32_t stamp = 0;
    for (const Edge &e : edges) {
        ++stamp;
        bool cycle = false;
        stack.assign(1, e.over);
        while (!stack.empty() && !cycle) {
            const uint32_t p = stack.back();
            stack.pop_back();
            if (p == e.under) cycle = true;
            if (mark[p] == stamp) continue;
            mark[p] = stamp;
            stack.insert(stack.end(), over[p].begin(), over[p].end());
        }
        if (!cycle) over[e.under].push_back(e.over);
    }
    for (uint32_t pass = 0; pass < kMaxSurfaceLayers; ++pass) {
        bool changed = false;
        for (uint32_t p = 0; p < parts.size(); ++p)
            for (uint32_t q : over[p])
                if (const uint32_t want = std::min(parts[q].reserved + 1, kMaxSurfaceLayers); parts[p].reserved < want) { parts[p].reserved = want; changed = true; }
        if (!changed) break;
    }
}

bool check_track_file(std::span<const uint8_t> f, SurfaceReport &rep, std::string &error) {
    rep = {};
    TrackSurfaces s;
    if (f.size() < sizeof(A::FileHeader) || reinterpret_cast<const A::FileHeader *>(f.data())->schema_version != A::kAssetSchemaVersion ||
        !section(f, A::Section::Vertices, s.vertices) || !section(f, A::Section::Indices, s.indices) || !section(f, A::Section::MeshParts, s.parts) ||
        !section(f, A::Section::Models, s.models) || !section(f, A::Section::Materials, s.materials) || !section(f, A::Section::Textures, s.textures) ||
        !section(f, A::Section::ObjWorldMatrices, s.matrices) || !section(f, A::Section::ObjModelIds, s.model_ids) ||
        !section(f, A::Section::ObjVisibilityMasks, s.visibility) || !section(f, A::Section::Strings, s.strings) ||
        s.matrices.size() != s.model_ids.size() * 16) { error = "not a cooked track"; return false; }

    std::map<std::tuple<std::string, std::string, std::string>, SurfaceIssue> found;
    std::map<std::tuple<std::string, std::string, std::string>, double> worst;
    auto add = [&](const char *kind, std::string a, std::string b, double area, uint32_t tris, double spot, const double at[3], double gap) {
        if (!b.empty() && b < a) std::swap(a, b);
        const auto k = std::make_tuple(std::string(kind), a, b);
        SurfaceIssue &i = found[k];
        i.kind = kind; i.surface = a; i.against = b; i.area += area; i.triangles += tris;
        if (spot >= worst[k]) { worst[k] = spot; for (int r = 0; r < 3; ++r) i.at[r] = float(at[r]); i.height_gap = float(std::fabs(gap)); }
    };
    for (const auto &p : s.parts) rep.layered_parts += p.reserved != 0;
    for (const auto &[pp, o] : find_overlaps(s)) {
        if (s.parts[pp.first].reserved != s.parts[pp.second].reserved) rep.layered_area += o.area;
        else if (o.differing > 0.5) add("fighting", name_of(s, s.parts[pp.first].material), name_of(s, s.parts[pp.second].material), o.differing, o.triangles, o.biggest, o.at, o.height);
    }
    each_triangle(s, true, [&](const Tri &t) {
        ++rep.triangles;
        double at[3];
        bool finite = true;
        for (int r = 0; r < 3; ++r) { at[r] = (t.v[0][r] + t.v[1][r] + t.v[2][r]) / 3; finite &= std::isfinite(at[r]) && std::fabs(at[r]) < 1e5; }
        for (const auto &uv : t.uv) finite &= std::isfinite(uv[0]) && std::isfinite(uv[1]);
        const uint32_t mat = s.parts[t.part].material;
        const std::string name = name_of(s, mat);
        if (!finite) { const double zero[3] = {}; add("broken_vertices", name, "", 0, 1, 0, zero, 0); return; }
        if (t.area < 0.25) return;
        if (mat >= s.materials.size() || s.materials[mat].texture >= s.textures.size()) {
            if (!name.empty() && name != ".tex") add("missing_texture", name, "", t.area, 1, t.area, at, 0);
            return;
        }
        // Texels per metre along the best and worst direction of the mapping.
        const auto &tx = s.textures[s.materials[mat].texture];
        double e1[3], e2[3], l1 = 0, proj = 0, l2 = 0;
        for (int r = 0; r < 3; ++r) { e1[r] = t.v[1][r] - t.v[0][r]; e2[r] = t.v[2][r] - t.v[0][r]; l1 += e1[r] * e1[r]; }
        l1 = std::sqrt(l1);
        for (int r = 0; r < 3; ++r) proj += e2[r] * e1[r] / l1;
        l2 = 2 * t.area / l1;
        double j[2][2];
        for (int k = 0; k < 2; ++k) {
            const double size = k ? tx.height : tx.width, d1 = (t.uv[1][k] - t.uv[0][k]) * size, d2 = (t.uv[2][k] - t.uv[0][k]) * size;
            j[k][0] = d1 / l1; j[k][1] = (d2 - j[k][0] * proj) / l2;
        }
        const double sum = j[0][0] * j[0][0] + j[0][1] * j[0][1] + j[1][0] * j[1][0] + j[1][1] * j[1][1], det = std::fabs(j[0][0] * j[1][1] - j[0][1] * j[1][0]);
        const double root = std::sqrt(std::max(0.0, sum * sum - 4 * det * det)), hi = std::sqrt((sum + root) / 2), lo = std::sqrt(std::max(0.0, (sum - root) / 2));
        if (tx.width * tx.height <= 64) return;  // flat colour swatches have no mapping to get wrong
        if (lo * 32 < hi) add("smeared", name, "", t.area, 1, t.area, at, 0);
        else if (hi < 1.0) add("coarse", name, "", t.area, 1, t.area, at, 0);
    });
    for (auto &[k, i] : found) rep.issues.push_back(std::move(i));
    std::stable_sort(rep.issues.begin(), rep.issues.end(), [](const auto &a, const auto &b) { return a.kind != b.kind ? a.kind < b.kind : a.area > b.area; });
    return true;
}

}  // namespace eod::cooker
