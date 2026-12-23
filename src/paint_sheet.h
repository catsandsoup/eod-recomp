#pragma once
#include "paint_projection.h"

// The car's paint unfolded into one flat sheet seen from above: nose at the top,
// the car's right side to the right, both sides, the nose and the tail folded
// outwards. Vinyls placed on it run across panel gaps without a break.
namespace paint_studio::sheet {
using projection::V3;
struct Point { float x = 0, y = 0; };
struct Layout {
    float centre_x = 0, centre_z = 0;
    float body_width = 0, body_length = 0;  // model units
    float belt = 0, floor = 0;              // the sides hang from the belt line
    float width = 0, height = 0;            // the whole sheet, model units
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
    // Hood and boot height: a low percentile of the height along the centre
    // line. A van or bus has no hood, so its sides hang from the roof.
    constexpr int bins = 48;
    std::array<float, bins> top; top.fill(-1e30f);
    for (const auto& t : mesh) {
        if (!t.paintable) continue;
        for (int i = 0; i <= 8; ++i) for (int j = 0; i + j <= 8; ++j) {
            const V3 p = projection::interpolate(t.v, {i / 8.f, j / 8.f, (8 - i - j) / 8.f});
            if (std::abs(p[0] - out.centre_x) > .18f * out.body_width) continue;
            auto& bin = top[std::clamp(int((p[2] - low[2]) / out.body_length * bins), 0, bins - 1)];
            bin = std::max(bin, p[1]);
        }
    }
    std::vector<float> profile;
    for (float y : top) if (y > -1e29f) profile.push_back(y);
    out.belt = high[1];
    if (!profile.empty()) {
        std::sort(profile.begin(), profile.end());
        out.belt = profile[profile.size() * 35 / 100];
    }
    out.belt = std::max(out.belt, low[1] + .35f * (high[1] - low[1]));
    const float drop = out.belt - out.floor;
    out.width = out.body_width + 2 * drop;
    out.height = out.body_length + 2 * drop;
    return out;
}
// face is the triangle's own direction, normal the smoothed one at p.
// False for the underside, which no vinyl reaches.
inline bool unfold(const Layout& s, V3 p, V3 normal, V3 face, Point& out) {
    if (!projection::unit(face)) return false;
    if (!projection::unit(normal)) normal = face;
    if (face[1] < -.6f) return false;
    const float drop = std::max(0.f, s.belt - p[1]);
    float across = p[0] - s.centre_x, along = s.centre_z - p[2];
    if (std::abs(face[2]) > .7f) {
        along += face[2] > 0 ? -drop : drop;
    } else {
        const float t = std::clamp((normal[1] - .6f) / .3f, 0.f, 1.f);
        const float side = 1.f - t * t * (3.f - 2.f * t);
        across += (across < 0 ? -1.f : 1.f) * side * drop;
    }
    out = {std::clamp(across / s.width + .5f, 0.f, 1.f), std::clamp(along / s.height + .5f, 0.f, 1.f)};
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
// Sheet position of every texel of one canvas. A texel shared by two places on
// the car (left and right doors often are) keeps the second one in `shared`.
constexpr uint32_t none = 0;
inline uint32_t pack(Point p) { return (uint32_t(p.x * 65534.f + .5f) + 1u) << 16 | uint32_t(p.y * 65535.f + .5f); }
inline Point unpack(uint32_t v) { return {float((v >> 16) - 1u) / 65534.f, float(v & 0xFFFFu) / 65535.f}; }
struct Map {
    uint32_t width = 0, height = 0, mesh = 0;
    std::vector<uint32_t> texels;
    std::vector<std::pair<uint32_t, uint32_t>> shared;  // texel, second position
    float texel_size = 0;                               // model units
};
// Where artwork sits on the sheet: centre 0..1, size in model units.
struct Placement { float x = .5f, y = .5f, width = 1, height = 1, rotation = 0, skew = 0; bool flip = false; };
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
} // namespace paint_studio::sheet
