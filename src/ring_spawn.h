// Start places round an arena for any number of cars: rings inside the outline, cars evenly spread by distance and
// facing in; or in rows, where rings do not hold them all. The first ring runs one car length inside; each further ring opens only when the ones outside are full.
// The longest cars stand outside, each has the room its own size needs. No two overlap and none reaches past the outline. An arena too small says how many cars it holds.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <span>
#include <vector>

namespace ring_spawn {

struct Point { float x = 0, z = 0; };
std::span<const Point> arena();   // the outline of the arena the cars stand in; empty on a race track (src/ring_spawn.cpp)
void forget_arena();
struct Size { float half_length = 2.9f, half_width = 1.3f; };  // of a car, with the air it needs around it
struct Spot { float x = 0, z = 0, dx = 0, dz = 1; int ring = 0; bool given = true; };  // place and heading; given: there was room
struct Plan {
    std::vector<Spot> spots;  // spots[i] for car i
    size_t places = 0;        // how many of them were given one
    bool fits = false;        // everybody was
    bool rings = true;        // false: rings would not hold them, they stand in rows
};
// Which of these places has the most room round it, where cars stand; clear2: the square of that room.
struct Roomiest { int place = -1; float clear2 = -1; };
template <class Places, class Cars>
Roomiest roomiest(const Places &places, const Cars &cars) {
    Roomiest best;
    int i = 0;
    for (const Point &p : places) {
        float nearest = 1e18f;
        for (const Point &c : cars) nearest = std::min(nearest, (c.x - p.x) * (c.x - p.x) + (c.z - p.z) * (c.z - p.z));
        if (nearest > best.clear2) best = {i, nearest};
        ++i;
    }
    return best;
}
using Stands = std::function<bool(const Spot &)>;  // can a car stand here? (level ground, no wall)

// Two cars overlap unless one of their four sides separates them.
inline bool overlap(const Spot &a, Size of_a, const Spot &b, Size of_b) {
    const float dx = b.x - a.x, dz = b.z - a.z, reach = std::hypot(of_a.half_length, of_a.half_width) + std::hypot(of_b.half_length, of_b.half_width);
    if (dx * dx + dz * dz >= reach * reach) return false;
    const float axes[4][2] = {{a.dx, a.dz}, {-a.dz, a.dx}, {b.dx, b.dz}, {-b.dz, b.dx}};
    for (const auto &n : axes) {
        const auto extent = [&](const Spot &s, Size size) { return size.half_length * std::fabs(s.dx * n[0] + s.dz * n[1]) + size.half_width * std::fabs(-s.dz * n[0] + s.dx * n[1]); };
        if (std::fabs(dx * n[0] + dz * n[1]) >= extent(a, of_a) + extent(b, of_b)) return false;
    }
    return true;
}
inline bool overlap(const Spot &a, const Spot &b, Size size) { return overlap(a, size, b, size); }
inline bool inside(std::span<const Point> outline, float x, float z) {
    bool in = false;
    for (size_t i = 0, k = outline.size() - 1; i < outline.size(); k = i++)
        if ((outline[i].z > z) != (outline[k].z > z) && x < (outline[k].x - outline[i].x) * (z - outline[i].z) / (outline[k].z - outline[i].z) + outline[i].x) in = !in;
    return in;
}
// The nearest place on the outline, and how far it is.
inline float nearest(std::span<const Point> outline, float x, float z, Point &at) {
    float best = INFINITY;
    for (size_t i = 0, k = outline.size() - 1; i < outline.size(); k = i++) {
        const float ex = outline[i].x - outline[k].x, ez = outline[i].z - outline[k].z, length = ex * ex + ez * ez;
        const float t = length > 0 ? std::clamp(((x - outline[k].x) * ex + (z - outline[k].z) * ez) / length, 0.0f, 1.0f) : 0.0f;
        const float px = outline[k].x + ex * t, pz = outline[k].z + ez * t, d = std::hypot(x - px, z - pz);
        if (d < best) best = d, at = {px, pz};
    }
    return best;
}
// Does a car standing here keep all four corners inside?
inline bool clear_of_outline(std::span<const Point> outline, const Spot &s, Size size) {
    for (int along : {-1, 1}) for (int across : {-1, 1}) {
        const float x = s.x + s.dx * size.half_length * along - s.dz * size.half_width * across, z = s.z + s.dz * size.half_length * along + s.dx * size.half_width * across;
        if (!inside(outline, x, z)) return false;
    }
    return true;
}

namespace detail {
inline constexpr float kStep = 0.25f;  // along the outline

// Every place `inset` inside the outline, in the order of the outline.
inline std::vector<Spot> line(std::span<const Point> outline, float inset, int ring, Size size, const Stands &stands) {
    std::vector<Spot> out;
    float area = 0;
    for (size_t i = 0, k = outline.size() - 1; i < outline.size(); k = i++) area += outline[k].x * outline[i].z - outline[i].x * outline[k].z;
    const float side = area > 0 ? 1.0f : -1.0f;  // which side of an edge is in
    const auto add = [&](float x, float z) {
        if (!inside(outline, x, z)) return;
        Point at;
        const float d = nearest(outline, x, z, at);
        if (d < inset - 0.02f || d <= 0) return;
        const Spot s{x, z, (x - at.x) / d, (z - at.z) / d, ring};
        if (clear_of_outline(outline, s, size) && (!stands || stands(s))) out.push_back(s);
    };
    const size_t n = outline.size();
    for (size_t i = 0; i < n; ++i) {
        const Point a = outline[i], b = outline[(i + 1) % n], c = outline[(i + 2) % n];
        const float length = std::hypot(b.x - a.x, b.z - a.z);
        if (length < 1e-4f) continue;
        const float tx = (b.x - a.x) / length, tz = (b.z - a.z) / length, nx = -tz * side, nz = tx * side;
        for (float t = 0; t < length; t += kStep) add(a.x + tx * t + nx * inset, a.z + tz * t + nz * inset);
        // A corner that points into the arena: go round it.
        const float next = std::hypot(c.x - b.x, c.z - b.z);
        if (next < 1e-4f) continue;
        const float ux = (c.x - b.x) / next, uz = (c.z - b.z) / next, turn = std::atan2(tx * uz - tz * ux, tx * ux + tz * uz);
        if (turn * side >= 0) continue;
        const int steps = std::max(1, static_cast<int>(std::fabs(turn) * inset / kStep));
        for (int s = 0; s <= steps; ++s) {
            const float angle = turn * s / steps, co = std::cos(angle), si = std::sin(angle);
            add(b.x + (nx * co - nz * si) * inset, b.z + (nx * si + nz * co) * inset);
        }
    }
    return out;
}
struct Placed { Spot at; Size size; };
// Walk the line and place the cars of `sizes` in turn, `air` metres between neighbours, each clear of all in `taken`.
inline std::vector<Placed> take(const std::vector<Spot> &line, std::span<const Size> sizes, float air, const std::vector<Placed> &taken) {
    std::vector<Placed> out;
    float gone = 1e9f;
    for (size_t i = 0; i < line.size() && out.size() < sizes.size(); ++i) {
        if (i) gone += std::hypot(line[i].x - line[i - 1].x, line[i].z - line[i - 1].z);
        const Size size = sizes[out.size()];
        if (!out.empty() && gone < out.back().size.half_width + size.half_width + air) continue;
        const auto hit = [&](const Placed &o) { return overlap(line[i], size, o.at, o.size); };
        if (std::any_of(out.rbegin(), out.rend(), hit) || std::any_of(taken.begin(), taken.end(), hit)) continue;
        out.push_back({line[i], size});
        gone = 0;
    }
    return out;
}
// Side by side in rows across the arena, the rows turned by `angle`: the tightest way to stand.
inline std::vector<Placed> rows(std::span<const Point> outline, std::span<const Size> sizes, float angle, float air, float gap, const Stands &stands) {
    std::vector<Placed> out;
    const float ux = std::cos(angle), uz = std::sin(angle), vx = -uz, vz = ux;   // along a row; the way the cars face
    float u0 = INFINITY, u1 = -INFINITY, v0 = INFINITY, v1 = -INFINITY;
    for (const Point &p : outline) {
        const float u = p.x * ux + p.z * uz, v = p.x * vx + p.z * vz;
        u0 = std::min(u0, u), u1 = std::max(u1, u), v0 = std::min(v0, v), v1 = std::max(v1, v);
    }
    const float middle = (v0 + v1) / 2;
    for (float v = v0 + air; v < v1 && out.size() < sizes.size();) {
        const Size longest = sizes[out.size()];
        const size_t before = out.size();
        const float mid = v + longest.half_length, face = mid < middle ? 1.0f : -1.0f;
        float u = u0;
        while (u < u1 && out.size() < sizes.size()) {
            const Size size = sizes[out.size()];
            const Spot s{(u + size.half_width) * ux + mid * vx, (u + size.half_width) * uz + mid * vz, vx * face, vz * face, 0};
            if (clear_of_outline(outline, s, size) && (!stands || stands(s))) out.push_back({s, size}), u += 2 * size.half_width + air;
            else u += 0.25f;
        }
        v += out.size() > before ? 2 * longest.half_length + gap : 0.5f;
    }
    return out;
}
}  // namespace detail

inline Plan plan(std::span<const Point> outline, std::span<const Size> cars, const Stands &stands = {}) {
    using detail::Placed;
    constexpr float kAir = 0.1f, kGap = 0.6f;   // side by side; nose to tail
    Plan out;
    out.spots.resize(cars.size());
    out.fits = cars.empty();
    for (Spot &s : out.spots) s.given = false;
    if (outline.size() < 3 || cars.empty()) return out;
    std::vector<size_t> order(cars.size());
    for (size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return cars[a].half_length > cars[b].half_length; });
    std::vector<Size> sizes;
    for (size_t i : order) sizes.push_back(cars[i]);

    // As tight as it goes, ring by ring; the last ring counts what it could hold.
    struct Ring { std::vector<Spot> line; size_t room; };
    std::vector<Ring> rings;
    std::vector<Placed> full;
    size_t total = 0;
    float depth = kAir;
    for (int ring = 0; full.size() < sizes.size() && ring < 64; ++ring) {
        const std::span<const Size> left = std::span(sizes).subspan(full.size());
        const Size longest = left[0];
        std::vector<Spot> line = detail::line(outline, depth + longest.half_length, ring, longest, stands);
        // Bad ground can take a whole ring away; a ring with no place inside the arena at all is the end.
        if (line.empty() && detail::line(outline, depth + longest.half_length, ring, longest, {}).empty()) break;
        depth += 2 * longest.half_length + kGap;
        std::vector<Placed> most = detail::take(line, left, kAir, full);
        if (most.empty()) continue;
        size_t room = most.size();
        if (room == left.size()) {   // it holds them all: how many more like the last one?
            std::vector<Size> more(left.begin(), left.end());
            more.resize(std::max<size_t>(more.size(), 512), left.back());
            room = detail::take(line, more, kAir, full).size();
        }
        full.insert(full.end(), most.begin(), most.end());
        total += room;
        rings.push_back({std::move(line), room});
    }
    std::vector<Placed> placed;
    if (full.size() == sizes.size() && total > full.size()) {
        // There is room to spare: every ring takes its share, evenly spread.
        size_t want_left = sizes.size(), room_left = total;
        for (size_t r = 0; r < rings.size() && want_left; ++r) {
            const size_t want = std::min(want_left, (want_left * rings[r].room + room_left - 1) / room_left);
            const std::span<const Size> mine = std::span(sizes).subspan(placed.size(), want);
            room_left -= rings[r].room;
            std::vector<Placed> best = detail::take(rings[r].line, mine, kAir, placed);
            if (best.size() < want) break;
            // The most air that still leaves room for all, and the gap from the last car round to the first counts too.
            float length = 0, wide = 0;
            for (size_t i = 0; i < rings[r].line.size(); ++i) {
                const Spot &from = rings[r].line[i ? i - 1 : rings[r].line.size() - 1];
                length += std::hypot(rings[r].line[i].x - from.x, rings[r].line[i].z - from.z);
            }
            for (const Size &s : mine) wide += 2 * s.half_width;
            float low = kAir, high = std::max(kAir, (length - wide) / static_cast<float>(want));
            if (std::vector<Placed> found = detail::take(rings[r].line, mine, high, placed); found.size() == want) best = std::move(found);
            else
                for (int k = 0; k < 12; ++k) {
                    const float middle = (low + high) / 2;
                    found = detail::take(rings[r].line, mine, middle, placed);
                    if (found.size() == want) low = middle, best = std::move(found);
                    else high = middle;
                }
            placed.insert(placed.end(), best.begin(), best.end());
            want_left -= want;
        }
    }
    // Spreading a ring out can cost the next one a place: the tightest filling is known to hold them all.
    if (placed.size() < full.size()) placed = std::move(full);
    // More than the rings hold: in rows, turned whichever way takes the most.
    for (int k = 0; k < 12 && placed.size() < sizes.size(); ++k)
        if (std::vector<Placed> more = detail::rows(outline, sizes, static_cast<float>(k) * 0.2617994f, kAir, kGap, stands); more.size() > placed.size()) placed = std::move(more), out.rings = false;
    for (size_t i = 0; i < placed.size(); ++i) out.spots[order[i]] = placed[i].at, out.spots[order[i]].given = true;
    out.places = placed.size();
    out.fits = out.places == cars.size();
    return out;
}
inline Plan plan(std::span<const Point> outline, size_t cars, Size size = {}, const Stands &stands = {}) {
    return plan(outline, std::vector<Size>(cars, size), stands);
}

}  // namespace ring_spawn
