// live_marks.cpp - see live_marks.h.
#include "live_marks.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "live_edit.h"

namespace eod::live_edit {
namespace {

using V = std::array<double, 3>;
V sub(const V &a, const V &b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
V cross(const V &a, const V &b) { return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]}; }
double dot(const V &a, const V &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
double length(const V &a) { return std::sqrt(dot(a, a)); }
V wide(const Point &p) { return {p[0], p[1], p[2]}; }

constexpr double kNear = .3;          // metres in front of the camera
constexpr double kTowardsEye = .003;  // lifts a line off the surface it lies on
constexpr double kPictureLines = 720;

// The shape filled in on a small copy of the picture, to tell its rim from its inner creases.
struct Mask {
    static constexpr int kWide = 640, kHigh = 360;
    int x0 = kWide, y0 = kHigh, x1 = -1, y1 = -1;
    std::vector<std::uint8_t> on;

    Mask(const std::vector<std::array<double, 2>> &at, const Edges &mesh) {
        for (const auto &p : at) {
            x0 = std::min(x0, int(std::clamp(std::floor(p[0]), 0., double(kWide))));
            y0 = std::min(y0, int(std::clamp(std::floor(p[1]), 0., double(kHigh))));
            x1 = std::max(x1, int(std::clamp(std::ceil(p[0]), -1., kWide - 1.)));
            y1 = std::max(y1, int(std::clamp(std::ceil(p[1]), -1., kHigh - 1.)));
        }
        if (x1 < x0 || y1 < y0) return;
        on.assign(std::size_t(x1 - x0 + 1) * std::size_t(y1 - y0 + 1), 0);
        for (const auto &f : mesh.faces) fill(at[f[0]], at[f[1]], at[f[2]]);
    }
    void fill(const std::array<double, 2> &a, const std::array<double, 2> &b, const std::array<double, 2> &c) {
        const double top = std::min({a[1], b[1], c[1]}), bottom = std::max({a[1], b[1], c[1]});
        for (int y = std::max(y0, int(std::max(top - .5, -1.))); y <= y1 && y + .5 <= bottom; ++y) {
            double l = 1e30, r = -1e30;
            for (const auto &[p, q] : {std::pair{&a, &b}, std::pair{&b, &c}, std::pair{&c, &a}}) {
                const double lo = std::min((*p)[1], (*q)[1]), hi = std::max((*p)[1], (*q)[1]), row = y + .5;
                if (row < lo || row > hi || hi - lo < 1e-9) continue;
                const double x = (*p)[0] + ((*q)[0] - (*p)[0]) * (row - (*p)[1]) / ((*q)[1] - (*p)[1]);
                l = std::min(l, x), r = std::max(r, x);
            }
            if (l > r) continue;
            const int from = int(std::clamp(std::floor(l), double(x0), x1 + 1.)), to = int(std::clamp(std::floor(r), x0 - 1., double(x1)));
            for (int x = from; x <= to; ++x) on[std::size_t(y - y0) * std::size_t(x1 - x0 + 1) + std::size_t(x - x0)] = 1;
        }
    }
    bool covered(double x, double y) const {
        const int cx = int(std::floor(x)), cy = int(std::floor(y));
        return cx >= x0 && cx <= x1 && cy >= y0 && cy <= y1 && on[std::size_t(cy - y0) * std::size_t(x1 - x0 + 1) + std::size_t(cx - x0)];
    }
};

} // namespace

void EdgeBuilder::add(std::span<const assets::Vertex> vertices, std::span<const std::uint32_t> triangles) {
    const auto first = std::uint32_t(points_.size());
    for (const auto &v : vertices) points_.push_back({v.p[0], v.p[1], v.p[2]});
    for (std::size_t i = 0; i + 2 < triangles.size(); i += 3) {
        const std::array<std::uint32_t, 3> f{triangles[i], triangles[i + 1], triangles[i + 2]};
        if (std::ranges::all_of(f, [&](auto k) { return k < vertices.size(); })) faces_.push_back({first + f[0], first + f[1], first + f[2]});
    }
}

std::shared_ptr<const Edges> EdgeBuilder::finish() {
    auto out = std::make_shared<Edges>();
    // Neighbouring strips repeat their corners, so join points that sit in the same place.
    std::map<Point, std::uint32_t> joined;
    std::vector<std::uint32_t> id(points_.size());
    for (std::size_t i = 0; i < points_.size(); ++i) {
        const auto [it, added] = joined.try_emplace(points_[i], std::uint32_t(out->points.size()));
        if (added) out->points.push_back(points_[i]);
        id[i] = it->second;
    }
    std::set<std::array<std::uint32_t, 3>> seen;   // two-sided cards repeat each triangle
    std::map<std::pair<std::uint32_t, std::uint32_t>, std::size_t> edge_of;
    for (const auto &face : faces_) {
        const std::array<std::uint32_t, 3> f{id[face[0]], id[face[1]], id[face[2]]};
        if (f[0] == f[1] || f[1] == f[2] || f[0] == f[2]) continue;
        auto key = f;
        std::ranges::sort(key);
        if (!seen.insert(key).second) continue;
        out->faces.push_back(f);
        for (int k = 0; k < 3; ++k) {
            const auto a = f[k], b = f[(k + 1) % 3], c = f[(k + 2) % 3];
            const auto [it, added] = edge_of.try_emplace(std::minmax(a, b), out->edges.size());
            if (added) out->edges.push_back({a, b, {}, 0});
            auto &e = out->edges[it->second];
            if (e.corners < 4) e.corner[e.corners++] = c;
        }
    }
    points_.clear();
    faces_.clear();
    return out;
}

void Strokes::line(const View &view, const Point &from, const Point &to, const Paint &paint) {
    const V w{view.w[0], view.w[1], view.w[2]}, eye = wide({view.eye[0], view.eye[1], view.eye[2]});
    const double per_metre = length(w);
    if (!(per_metre > 0)) return;
    auto depth = [&](const V &p) { return (dot(w, p) + view.w[3]) / per_metre; };
    V a = wide(from), b = wide(to);
    double da = depth(a), db = depth(b);
    if (da < kNear && db < kNear) return;
    auto cut = [&](V &p, double &d, const V &q, double dq) {
        if (d >= kNear) return;
        const double t = (kNear - d) / (dq - d);
        for (int k = 0; k < 3; ++k) p[k] += (q[k] - p[k]) * t;
        d = kNear;
    };
    cut(a, da, b, db), cut(b, db, a, da);
    for (int k = 0; k < 3; ++k) a[k] += (eye[k] - a[k]) * kTowardsEye, b[k] += (eye[k] - b[k]) * kTowardsEye;

    // Metres on screen that half the line width covers, one metre from the camera.
    const V down{view.v[0] - .5 * view.w[0], view.v[1] - .5 * view.w[1], view.v[2] - .5 * view.w[2]};
    const double half = .5 * paint.width / kPictureLines * per_metre / length(down);
    V side = cross(sub(b, a), sub(eye, a)), along = sub(b, a);
    const double ls = length(side), ll = length(along);
    if (!(ls > 1e-9) || !(ll > 1e-9)) return;
    for (int k = 0; k < 3; ++k) side[k] /= ls, along[k] /= ll;

    assets::Vertex v{};
    for (int k = 0; k < 3; ++k) v.c[k] = std::uint8_t(std::lround(std::clamp(paint.color[k], 0.f, 1.f) * 255));
    v.c[3] = 255;
    auto corner = [&](const V &p, double d, double s, double l) {
        const double r = half * d;
        for (int k = 0; k < 3; ++k) v.p[k] = float(p[k] + side[k] * r * s + along[k] * r * l);
        vertices.push_back(v);
    };
    if (runs.empty() || runs.back().alpha != paint.color[3]) runs.push_back({std::uint32_t(vertices.size()), 0, paint.color[3]});
    corner(a, da, -1, -1), corner(a, da, 1, -1), corner(b, db, 1, 1);
    corner(a, da, -1, -1), corner(b, db, 1, 1), corner(b, db, -1, 1);
    runs.back().count += 6;
}

void Strokes::outline(const View &view, const Edges &mesh, const core::Mat4 &m, const Paint &paint) {
    std::vector<Point> at(mesh.points.size());
    for (std::size_t i = 0; i < at.size(); ++i)
        for (int r = 0; r < 3; ++r) {
            const auto &p = mesh.points[i];
            at[i][r] = m.m[r] * p[0] + m.m[4 + r] * p[1] + m.m[8 + r] * p[2] + m.m[12 + r];
        }
    std::vector<std::array<double, 2>> on_picture(at.size());
    bool whole = true;   // all of it in front of the camera
    for (std::size_t i = 0; i < at.size() && whole; ++i) {
        const V p = wide(at[i]);
        auto row = [&](const double r[4]) { return r[0] * p[0] + r[1] * p[1] + r[2] * p[2] + r[3]; };
        const double w = row(view.w);
        whole = w > 1e-6;
        on_picture[i] = {row(view.u) / w * Mask::kWide, row(view.v) / w * Mask::kHigh};
    }
    const Mask mask(whole ? on_picture : std::vector<std::array<double, 2>>{}, whole ? mesh : Edges{});
    const V eye = wide({view.eye[0], view.eye[1], view.eye[2]});
    for (const auto &e : mesh.edges) {
        // The surface turns away here when every triangle on this edge lies to the same side of it.
        // That holds whichever way they are wound, which the disc's models do not keep consistent.
        const V side = cross(sub(wide(at[e.a]), eye), sub(wide(at[e.b]), eye));
        bool left = false, right = false;
        for (std::uint32_t k = 0; k < e.corners; ++k) (dot(side, sub(wide(at[e.corner[k]]), eye)) < 0 ? left : right) = true;
        if (left == right) continue;
        if (!whole) {
            line(view, at[e.a], at[e.b], paint);
            continue;
        }
        // Keep the pieces with nothing of the shape just outside them.
        const auto &a = on_picture[e.a], &b = on_picture[e.b], &c = on_picture[e.corner[0]];
        const double dx = b[0] - a[0], dy = b[1] - a[1], len = std::hypot(dx, dy);
        if (len < 1e-3) continue;
        double ox = -dy / len, oy = dx / len;
        if ((c[0] - a[0]) * ox + (c[1] - a[1]) * oy > 0) ox = -ox, oy = -oy;
        const int pieces = std::clamp(int(len / 4), 1, 64);
        int start = -1;
        auto point = [&](int k) {
            Point p;
            for (int r = 0; r < 3; ++r) p[r] = at[e.a][r] + (at[e.b][r] - at[e.a][r]) * float(k) / float(pieces);
            return p;
        };
        for (int k = 0; k <= pieces; ++k) {
            const double t = (k + .5) / pieces;
            const bool rim = k < pieces && !mask.covered(a[0] + dx * t + ox * 1.6, a[1] + dy * t + oy * 1.6);
            if (rim && start < 0) start = k;
            if (!rim && start >= 0) line(view, point(start), point(k), paint), start = -1;
        }
    }
}

} // namespace eod::live_edit
