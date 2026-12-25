#pragma once
#include "paint_projection.h"

// The car's paint unfolded into one flat sheet seen from above: nose at the top,
// the car's right side to the right, both sides, the nose and the tail folded
// outwards. Every car fills the same part of the sheet, so artwork runs the same
// way at the same scale on all of them and crosses panel gaps without a break.
// The proportions are those Need for Speed Carbon's vinyls are drawn to.
namespace paint_studio::sheet {
using projection::V3;
constexpr float body_across = .45f, body_along = .77f, centre_y = .497f;
struct Point { float x = 0, y = 0; };
struct Layout {
    float centre_x = 0, centre_z = 0;
    float body_width = 0, body_length = 0;  // model units
    float belt = 0, floor = 0;              // the sides hang from the belt line
    bool tall = false;                      // a van: its sides also reach up past the belt
    float width = 0, height = 0;            // the whole sheet, model units
    static constexpr int slices = 48;
    std::array<float, slices> edge{};       // half the car's width at the belt line, tail to nose
    float edge_at(float z) const {
        const float at = std::clamp((z - centre_z) / body_length + .5f, 0.f, 1.f) * slices - .5f;
        const int i = std::clamp(int(std::floor(at)), 0, slices - 2);
        const float t = std::clamp(at - float(i), 0.f, 1.f);
        return edge[size_t(i)] * (1.f - t) + edge[size_t(i) + 1] * t;
    }
    bool valid() const { return width > 1e-4f && height > 1e-4f; }
};
inline Layout measure(const std::vector<MeshTriangle>& mesh) {
    Layout out;
    float low[3], high[3];
    std::fill_n(low, 3, 1e30f); std::fill_n(high, 3, -1e30f);
    for (const auto& t : mesh) if (t.paintable) for (const auto& p : t.v) for (int i = 0; i < 3; ++i) {
        low[i] = std::min(low[i], p[i]); high[i] = std::max(high[i], p[i]);
    }
    if (!(high[0] > low[0]) || !(high[1] > low[1]) || !(high[2] > low[2])) return out;
    out.centre_x = .5f * (low[0] + high[0]); out.centre_z = .5f * (low[2] + high[2]);
    out.body_width = high[0] - low[0]; out.body_length = high[2] - low[2];
    out.floor = low[1];
    const auto each = [&](const auto& visit) {
        for (const auto& t : mesh) if (t.paintable) for (int i = 0; i <= 8; ++i) for (int j = 0; i + j <= 8; ++j) {
            const V3 p = projection::interpolate(t.v, {i / 8.f, j / 8.f, (8 - i - j) / 8.f});
            visit(p, std::clamp(int((p[2] - low[2]) / out.body_length * Layout::slices), 0, Layout::slices - 1));
        }
    };
    // Hood and boot height, from the highest points along the centre line. A pickup's
    // bed is lower than both, so the hood has a say of its own.
    std::array<float, Layout::slices> top; top.fill(-1e30f);
    each([&](const V3& p, int n) { if (std::abs(p[0] - out.centre_x) <= .18f * out.body_width) top[size_t(n)] = std::max(top[size_t(n)], p[1]); });
    const auto rank = [&](int from, int to, size_t percent) {
        std::vector<float> found;
        for (int n = from; n < to; ++n) if (top[size_t(n)] > -1e29f) found.push_back(top[size_t(n)]);
        if (found.empty()) return low[1];
        std::sort(found.begin(), found.end());
        return found[found.size() * percent / 100];
    };
    const float tall = high[1] - low[1];
    out.belt = rank(0, Layout::slices, 35);
    if (out.belt > low[1] + .85f * tall) { out.belt = low[1] + .55f * tall; out.tall = true; }
    else out.belt = std::max(out.belt, std::min(rank(Layout::slices * 7 / 10, Layout::slices * 9 / 10, 50), low[1] + .75f * tall));
    out.belt = std::max(out.belt, low[1] + .35f * tall);
    const float drop = out.belt - out.floor;
    each([&](const V3& p, int n) { if (p[1] > out.belt - .4f * drop && p[1] < out.belt + .1f * drop) out.edge[size_t(n)] = std::max(out.edge[size_t(n)], std::abs(p[0] - out.centre_x)); });
    for (int n = 1; n < Layout::slices; ++n) if (out.edge[size_t(n)] <= 0) out.edge[size_t(n)] = out.edge[size_t(n) - 1];
    for (int n = Layout::slices - 2; n >= 0; --n) if (out.edge[size_t(n)] <= 0) out.edge[size_t(n)] = out.edge[size_t(n) + 1];
    for (int pass = 0; pass < 3; ++pass) {
        const auto was = out.edge;
        for (int n = 1; n + 1 < Layout::slices; ++n) out.edge[size_t(n)] = .25f * was[size_t(n) - 1] + .5f * was[size_t(n)] + .25f * was[size_t(n) + 1];
    }
    out.width = out.body_width / body_across;
    out.height = out.body_length / body_along;
    return out;
}
// face is the triangle's own direction, normal the smoothed one at p.
// False for the underside, which no vinyl reaches.
inline bool unfold(const Layout& s, V3 p, V3 normal, V3 face, Point& out) {
    if (!projection::unit(face)) return false;
    if (!projection::unit(normal)) normal = face;
    if (face[1] < -.6f) return false;
    const float drop = s.tall ? s.belt - p[1] : std::max(0.f, s.belt - p[1]);
    const auto ramp = [](float v, float from, float to) { const float k = std::clamp((v - from) / (to - from), 0.f, 1.f); return k * k * (3.f - 2.f * k); };
    // How far this spot has turned from facing up, and from facing sideways to facing
    // along the car. Both turn gradually, so artwork follows a rounded corner.
    const float upright = 1.f - ramp(normal[1], .6f, .9f), flat = std::hypot(normal[0], normal[2]);
    const float ahead = flat > 1e-4f ? ramp(std::abs(normal[2]) / flat, .5f, .87f) : 0.f;
    float across = p[0] - s.centre_x, along = s.centre_z - p[2];
    // Down a side artwork keeps its height however far the panel bulges or leans in.
    const float side = upright * (1.f - ahead), sign = across < 0 ? -1.f : 1.f;
    const float hang = side * (s.tall ? 1.f : ramp(drop, 0.f, .25f * (s.belt - s.floor)));
    across += hang * (sign * s.edge_at(p[2]) - across) + sign * side * drop;
    along += (normal[2] > 0 ? -1.f : 1.f) * upright * ahead * drop;
    out = {std::clamp(across / s.width + .5f, 0.f, 1.f), std::clamp(along / s.height + centre_y, 0.f, 1.f)};
    return true;
}
inline V3 face_direction(const MeshTriangle& t) {
    V3 n = projection::interpolate(t.n, {1 / 3.f, 1 / 3.f, 1 / 3.f});
    if (projection::unit(n)) return n;
    n = projection::cross(projection::sub(projection::vec(t.v[1]), projection::vec(t.v[0])),
                          projection::sub(projection::vec(t.v[2]), projection::vec(t.v[0])));
    projection::unit(n);
    return n;
}
constexpr uint32_t none = 0;
inline uint32_t pack(Point p) { return (uint32_t(p.x * 65534.f + .5f) + 1u) << 16 | uint32_t(p.y * 65535.f + .5f); }
inline Point unpack(uint32_t v) { return {float((v >> 16) - 1u) / 65534.f, float(v & 0xFFFFu) / 65535.f}; }
// Sheet position of every texel of one picture. Where two places on the car use
// the same texel (left and right doors on a few cars) `texels` holds the one on
// the car's right and `shared` the other.
struct Map {
    static constexpr int tile = projection::tile;
    uint32_t width = 0, height = 0;
    float texel = 1;  // width of a texel on the car, model units
    std::vector<uint32_t> texels;
    struct Row {
        std::vector<std::pair<uint32_t, uint32_t>> shared;  // texel, second position
        std::vector<std::array<float, 4>> bounds;           // of each tile: x0, y0, x1, y1
    };
    std::vector<Row> rows;
    Map() = default;
    Map(const std::vector<MeshTriangle>& mesh, const Layout& layout, uint32_t w, uint32_t h, PaintSurface surface,
        const projection::Parallel& parallel) : width(w), height(h), texels(size_t(w) * h), rows((h + tile - 1) / tile) {
        struct Entry { const MeshTriangle* t; projection::Texels texels; V3 face; float spread; };
        std::vector<Entry> all;
        double area = 0, used = 0;
        for (const auto& t : mesh) {
            if (!t.paintable || surface_of(t) != surface) continue;
            const projection::Texels at(t, w, h);
            if (!at.usable) continue;
            const auto cross = projection::cross(projection::sub(projection::vec(t.v[1]), projection::vec(t.v[0])),
                                                 projection::sub(projection::vec(t.v[2]), projection::vec(t.v[0])));
            const double size = std::sqrt(projection::dot(cross, cross)), covers = std::abs(double(at.area)) * w * h;
            area += size;
            used += covers;
            all.push_back({&t, at, face_direction(t), float(size / std::max(covers, 1e-6))});
        }
        // A few cars lay small bars over the texels of a hood or fender. The part that
        // makes most of its texels, the big panel, keeps them.
        std::stable_sort(all.begin(), all.end(), [](const Entry& a, const Entry& b) { return a.spread > b.spread; });
        if (used > 0) texel = std::max(1e-5f, float(std::sqrt(area / used)));
        const auto each = [&](const std::function<void(size_t)>& body) { if (parallel) parallel(rows.size(), body); else for (size_t n = 0; n < rows.size(); ++n) body(n); };
        each([&](size_t index) {
            const int y0 = int(index) * tile, y1 = std::min(int(h), y0 + tile);
            projection::Run r;
            std::vector<float> spread(size_t(y1 - y0) * w);
            for (const auto& e : all) for (int y = std::max(y0, e.texels.y0); y < std::min(y1, e.texels.y1); ++y) {
                int from, to;
                e.texels.span(y, from, to);
                for (int x = from, n; x < to; x += n) {
                    n = std::min(to - x, projection::Run::size);
                    if (!e.texels.run(x, y, n, r)) continue;
                    for (int i = 0; i < n; ++i) {
                        if (!r.inside[i]) continue;
                        const V3 b{r.b0[i], r.b1[i], r.b2[i]};
                        Point p;
                        if (!unfold(layout, projection::interpolate(e.t->v, b), projection::interpolate(e.t->n, b), e.face, p)) continue;
                        const uint32_t at = uint32_t(y) * w + uint32_t(x + i);
                        auto& kept = texels[at];
                        auto& holder = spread[size_t(y - y0) * w + uint32_t(x + i)];
                        if (kept == none) { kept = pack(p); holder = e.spread; continue; }
                        if (holder > 2.f * e.spread) continue;
                        const Point other = unpack(kept);
                        if (std::min({b[0], b[1], b[2]}) < 1e-3f || std::hypot((p.x - other.x) * layout.width, (p.y - other.y) * layout.height) < 4 * texel) continue;
                        uint32_t second = pack(p);
                        if (p.x >= .5f && other.x < .5f) std::swap(kept, second);
                        rows[index].shared.emplace_back(at, second);
                    }
                }
            }
        });
        // Two texels of margin, so filtering at a panel's edge finds the same artwork.
        for (int pass = 0; pass < 2; ++pass) {
            const auto before = texels;
            each([&](size_t index) {
                for (int y = int(index) * tile; y < std::min(int(h), (int(index) + 1) * tile); ++y) for (int x = 0; x < int(w); ++x) {
                    auto& kept = texels[size_t(y) * w + x];
                    if (kept != none) continue;
                    for (const auto& [dx, dy] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
                        const int nx = x + dx, ny = y + dy;
                        if (nx < 0 || ny < 0 || nx >= int(w) || ny >= int(h)) continue;
                        if (const auto close_by = before[size_t(ny) * w + nx]; close_by != none) { kept = close_by; break; }
                    }
                }
            });
        }
        each([&](size_t index) {
            auto& row = rows[index];
            row.bounds.assign((w + tile - 1) / tile, {2, 2, -1, -1});
            const auto grow = [&](uint32_t at, uint32_t value) {
                const Point p = unpack(value);
                auto& b = row.bounds[(at % w) / tile];
                b = {std::min(b[0], p.x), std::min(b[1], p.y), std::max(b[2], p.x), std::max(b[3], p.y)};
            };
            for (uint32_t at = uint32_t(index) * tile * w; at < std::min(h, (uint32_t(index) + 1) * tile) * w; ++at) if (texels[at] != none) grow(at, texels[at]);
            for (const auto& [at, second] : row.shared) grow(at, second);
        });
    }
};
// Where artwork sits on the sheet: centre 0..1, size in model units.
struct Placement { float x = .5f, y = centre_y, width = 1, height = 1, rotation = 0, skew = 0; bool flip = false; };
class Sampler {
    float cx, cy, sw, sh, iw, ih, skew, c, s; bool flip;
public:
    Sampler(const Layout& l, const Placement& p) : cx(p.x), cy(p.y), sw(l.width), sh(l.height),
        iw(1.f / std::max(1e-5f, p.width)), ih(1.f / std::max(1e-5f, p.height)), skew(p.skew),
        c(std::cos(-p.rotation * .017453292519943295f)), s(std::sin(-p.rotation * .017453292519943295f)), flip(p.flip) {}
    // Artwork coordinates, -.5...5 inside it.
    Point at(Point q) const {
        const float px = (q.x - cx) * sw, py = (q.y - cy) * sh;
        const float y = (px * s + py * c) * ih;
        const float x = (px * c - py * s) * iw - skew * y;
        return {flip ? -x : x, y};
    }
};
inline Point place(const Layout& l, const Placement& p, float x, float y) {
    if (p.flip) x = -x;
    x = (x + p.skew * y) * p.width; y *= p.height;
    const float c = std::cos(p.rotation * .017453292519943295f), s = std::sin(p.rotation * .017453292519943295f);
    return {p.x + (x * c - y * s) / l.width, p.y + (x * s + y * c) / l.height};
}
// Artwork position of every texel the placement reaches. `both_places` also lets
// artwork that misses a shared texel's first place on the car be drawn by its second.
inline projection::Coverage coverage(const Map& map, const Layout& layout, const Placement& p, bool both_places, const projection::Parallel& parallel) {
    constexpr int tile = Map::tile;
    projection::Coverage out;
    out.rows.resize(map.rows.size());
    float x0 = 2, y0 = 2, x1 = -2, y1 = -2;
    for (float x : {-.5f, .5f}) for (float y : {-.5f, .5f}) {
        const Point q = place(layout, p, x, y);
        x0 = std::min(x0, q.x); y0 = std::min(y0, q.y); x1 = std::max(x1, q.x); y1 = std::max(y1, q.y);
    }
    const Sampler sampler(layout, p);
    const int columns = (int(map.width) + tile - 1) / tile;
    const auto fill = [&](size_t index) {
        auto& row = out.rows[index];
        const auto& source = map.rows[index];
        const auto sample = [&](uint32_t value) -> uint32_t {
            const Point q = sampler.at(unpack(value));
            return std::abs(q.x) <= .5f && std::abs(q.y) <= .5f ? projection::encode({q.x, q.y, true}) : 0u;
        };
        for (int column = 0; column < columns; ++column) {
            const auto& b = source.bounds[size_t(column)];
            if (b[0] > x1 || b[2] < x0 || b[1] > y1 || b[3] < y0) continue;
            uint32_t block[tile * tile]{};
            bool any = false;
            for (int y = int(index) * tile; y < std::min(int(map.height), (int(index) + 1) * tile); ++y)
                for (int x = column * tile; x < std::min(int(map.width), (column + 1) * tile); ++x)
                    if (const auto value = map.texels[size_t(y) * map.width + x]; value != none)
                        any |= (block[(y % tile) * tile + x % tile] = sample(value)) != 0;
            if (both_places) for (const auto& [at, second] : source.shared) {
                const int x = int(at % map.width), y = int(at / map.width);
                if (x / tile != column) continue;
                auto& texel = block[(y % tile) * tile + x % tile];
                if (!texel) any |= (texel = sample(second)) != 0;
            }
            if (!any) continue;
            if (row.slots.empty()) row.slots.resize(size_t(columns));
            row.samples.insert(row.samples.end(), std::begin(block), std::end(block));
            row.slots[size_t(column)] = uint32_t(row.samples.size() / (tile * tile));
        }
    };
    if (parallel) parallel(out.rows.size(), fill); else for (size_t n = 0; n < out.rows.size(); ++n) fill(n);
    return out;
}
} // namespace paint_studio::sheet
