// live_track_game.cpp - the running game's side of live_track.h: display objects as they are drawn,
// the 'OBST' physical objects, and the disc's own collision.
#include <algorithm>
#include <bit>
#include <cfloat>
#include <cmath>
#include <cstring>

#include "core/cpu.h"
#include "core/engine.h"
#include "core/memory.h"
#include "live_track.h"
#include "live_track_hooks.h"

extern "C" {
void f_001AE680(void);  // ObstacleReset(phob): pose at +0x1DC, broadphase, joints
void f_0034BDA8(void);  // RenderQueueSubmitModel(model, matrix, material, layer mask)
}

namespace eod::live_edit {
namespace {
using core::Mat4;

constexpr std::uint32_t kGraf = 0x3D1C18;                                // loaded track.grf
constexpr std::uint32_t kModelTable = 0x4C96C0;                          // 0x14 bytes each, header at +8
constexpr std::uint32_t kPhobCount = 0x447408, kPhobBase = 0x447404;
constexpr std::uint32_t kObstacle = 0x4F425354;                          // 'OBST' at phob +0x0C
constexpr std::uint32_t kRecordPose = 0x18, kPose = 0x34, kRest = 0x1DC, kAwake = 0x210;
constexpr std::uint32_t kScol = 0x3D2098, kSolids[2] = {0x4473FC, 0x447400};
// Walls, trailers and tanks: two lists of {model, pose, how to draw, next}; their shadows in a table.
constexpr std::uint32_t kFixed[2] = {0x3D2138, 0x3D213C}, kFixedPose = 4, kFixedNext = 0x38, kFixedSize = 0x3C;
constexpr std::uint32_t kShadowCount = 0x3DC060, kShadows = 0x3DC05C, kShadowSize = 0x40, kShadowPose = 8;
constexpr std::uint32_t kBox = 0x424F5820, kTube = 0x54554245, kSolidSize = 0x108;

bool ram(std::uint32_t a, std::uint32_t size) { return g_ram && a && !(a & 3) && a < EE_RAM_SIZE && size <= EE_RAM_SIZE - a; }
std::uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
float ee_float(std::uint32_t a) { return std::bit_cast<float>(ee_r32(a)); }

// The game stores three rows and a position; as columns of a matrix they are the same twelve numbers.
Mat4 read_pose(std::uint32_t a) {
    float f[12];
    ee_read_block(a, f, sizeof f);
    return {{f[0], f[1], f[2], 0, f[3], f[4], f[5], 0, f[6], f[7], f[8], 0, f[9], f[10], f[11], 1}};
}
void write_pose(std::uint32_t a, const Mat4 &m) {
    const float f[12] = {m.m[0], m.m[1], m.m[2], m.m[4], m.m[5], m.m[6], m.m[8], m.m[9], m.m[10], m.m[12], m.m[13], m.m[14]};
    ee_write_block(a, f, sizeof f);
}

std::unordered_map<std::uint32_t, DisplayEdit> g_edits;
// The game draws a display object when its bounding sphere is in view. A moved object takes its sphere along.
struct Sphere {
    std::uint32_t at = 0;
    std::array<std::uint32_t, 5> before{}, after{};   // centre, radius, condition
};
std::unordered_map<std::uint32_t, Sphere> g_spheres;
std::unordered_map<std::uint32_t, Drawn> g_drawn;
std::unordered_map<std::uint32_t, Mat4> g_place;                         // phob -> new resting pose
struct FixedPlace { Mat4 spawn{}, now{}; };
std::unordered_map<std::uint32_t, FixedPlace> g_fixed;                   // by the drawn object
std::uint32_t g_frame = 0;
bool g_displaying = false, g_submitting = false;

// Which track object a display object's submit is about.
std::uint32_t number_of(std::int32_t model, std::uint32_t matrix) {
    const std::uint32_t graf = ee_r32(kGraf), table = ee_r32(kModelTable);
    if (model < 0 || !ram(graf, 12) || !ram(table + std::uint32_t(model) * 0x14, 0x14)) return 0;
    const std::uint32_t header = ee_r32(table + std::uint32_t(model) * 0x14 + 8);
    if (header <= graf) return 0;
    // A placed sign draws with the matrix inside its own scene record (+0x38).
    if (matrix > graf + 0x38 && matrix < header) return kByRecord | (matrix - graf - 0x38);
    return header - graf;
}

std::array<std::uint32_t, 5> read_sphere(std::uint32_t at) {
    std::array<std::uint32_t, 5> s;
    ee_read_block(at, s.data(), sizeof s);
    return s;
}
void restore_sphere(std::uint32_t number) {
    if (!g_ram) return;
    const auto it = g_spheres.find(number);
    if (it == g_spheres.end()) return;
    if (read_sphere(it->second.at) == it->second.after) ee_write_block(it->second.at, it->second.before.data(), 20);
    g_spheres.erase(it);
}
void move_sphere(std::uint32_t number, const Mat4 &change, const float centre[3]) {
    if (!g_ram) return;
    const std::uint32_t graf = ee_r32(kGraf), list = ram(graf, 12) ? ee_r32(graf + 4) : 0;
    if (!ram(list, 0x98)) return;
    const std::uint32_t count = ee_r32(list + 0x20), first = ee_r32(list + 0x24);
    if (count >= 0x2000 || !ram(first, count * 32)) return;
    Sphere s;
    float nearest = .15f * .15f;
    for (std::uint32_t i = 0; i < count; ++i) {
        float d = 0;
        for (int k = 0; k < 3; ++k) { const float e = ee_float(first + i * 32 + std::uint32_t(k) * 4) - centre[k]; d += e * e; }
        if (d < nearest) nearest = d, s.at = first + i * 32;
    }
    if (!s.at) return;
    s.before = read_sphere(s.at);
    float scale = 0;
    for (int c = 0; c < 3; ++c) scale += change.m[c * 4] * change.m[c * 4] + change.m[c * 4 + 1] * change.m[c * 4 + 1] + change.m[c * 4 + 2] * change.m[c * 4 + 2];
    for (int k = 0; k < 3; ++k)
        s.after[std::size_t(k)] = std::bit_cast<std::uint32_t>(change.m[k] * centre[0] + change.m[4 + k] * centre[1] + change.m[8 + k] * centre[2] + change.m[12 + k]);
    s.after[3] = std::bit_cast<std::uint32_t>(std::bit_cast<float>(s.before[3]) * std::max(1.f, std::sqrt(scale)));
    s.after[4] = 1u << 16;             // on its own, not part of a group somewhere else
    ee_write_block(s.at, s.after.data(), 20);
    g_spheres[number] = s;
}

float point_triangle2(const float p[3], const float *t) {
    float ab[3], ac[3], ap[3];
    for (int k = 0; k < 3; ++k) ab[k] = t[3 + k] - t[k], ac[k] = t[6 + k] - t[k], ap[k] = p[k] - t[k];
    auto dot = [](const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
    auto to = [&](float v, float w) {
        float d = 0;
        for (int k = 0; k < 3; ++k) { const float q = ap[k] - ab[k] * v - ac[k] * w; d += q * q; }
        return d;
    };
    const float d1 = dot(ab, ap), d2 = dot(ac, ap), aa = dot(ab, ab), bb = dot(ac, ac), c = dot(ab, ac);
    const float den = aa * bb - c * c;
    if (den > 1e-12f) {
        const float v = (bb * d1 - c * d2) / den, w = (aa * d2 - c * d1) / den;
        if (v >= 0 && w >= 0 && v + w <= 1) return to(v, w);
    }
    const float v = aa > 0 ? std::clamp(d1 / aa, 0.f, 1.f) : 0, w = bb > 0 ? std::clamp(d2 / bb, 0.f, 1.f) : 0;
    const float ee = aa + bb - 2 * c;
    const float s = ee > 0 ? std::clamp((aa - c - d1 + d2) / ee, 0.f, 1.f) : 0;
    return std::min({to(v, 0), to(0, w), to(1 - s, s)});
}
bool near_mesh(const float p[3], const std::vector<float> &mesh, float reach) {
    for (std::size_t i = 0; i + 9 <= mesh.size(); i += 9) {
        const float *t = mesh.data() + i;
        bool far = false;
        for (int k = 0; k < 3; ++k)
            far |= p[k] < std::min({t[k], t[3 + k], t[6 + k]}) - reach || p[k] > std::max({t[k], t[3 + k], t[6 + k]}) + reach;
        if (!far && point_triangle2(p, t) <= reach * reach) return true;
    }
    return false;
}

struct Patch {                       // one changed word of the game's collision
    std::uint32_t at, before, after;
};
std::vector<Patch> g_patches;
game::RemovedCollision g_removed;
void patch(std::uint32_t at, float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    g_patches.push_back({at, ee_r32(at), bits});
    ee_w32(at, bits);
}

// Walls. The disc's walls are thin boxes, most of them far taller than what one sees, standing along
// a fence, a barrier or a building. What runs along a removed object goes, unless something that is
// `staying` is there too (the fence on top of a barrier). A wall that goes on past it keeps the rest,
// returned as boxes (unit cube -> world).
// `places` are fixed objects: each brought a solid of its own that stands exactly where it does.
bool stands_at(const Mat4 &a, const Mat4 &b) {
    for (int k = 0; k < 15; ++k)
        if (std::fabs(a.m[k] - b.m[k]) > (k < 12 ? .002f : .05f)) return false;
    return true;
}
void remove_walls(const std::vector<std::vector<float>> &meshes, const std::vector<std::vector<float>> &staying, const std::vector<Mat4> &places, std::vector<Mat4> &rest) {
    struct Box { float low[3], high[3]; };
    const auto boxes = [](const std::vector<std::vector<float>> &list) {
        std::vector<Box> out;
        for (const auto &mesh : list) {
        Box b{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
        for (std::size_t i = 0; i < mesh.size(); ++i) b.low[i % 3] = std::min(b.low[i % 3], mesh[i]), b.high[i % 3] = std::max(b.high[i % 3], mesh[i]);
        out.push_back(b);
        }
        return out;
    };
    const std::vector<Box> bounds = boxes(meshes), staying_bounds = boxes(staying);
    std::vector<float> column;           // the triangles above and below the point being looked at
    // Does the upright line through `p`, from `low` to `high` above it, run along one of the objects?
    // Merely crossing one is not enough: a wall also crosses the road it stands on.
    // Returns which one, or -1.
    const auto runs_along = [&](const std::vector<std::vector<float>> &meshes, const std::vector<Box> &bounds, const float p[3], float low, float high, float reach) {
        const float enough = std::min(2 * reach + .25f, (high - low) * .95f);
        for (std::size_t i = 0; i < meshes.size(); ++i) {
            const Box &b = bounds[i];
            if (p[0] < b.low[0] - reach || p[0] > b.high[0] + reach || p[2] < b.low[2] - reach || p[2] > b.high[2] + reach) continue;
            const float from = std::max(low, b.low[1] - reach - p[1]), to = std::min(high, b.high[1] + reach - p[1]);
            if (to - from < enough) continue;
            column.clear();
            for (std::size_t t = 0; t + 9 <= meshes[i].size(); t += 9) {
                const float *v = meshes[i].data() + t;
                bool out = false;
                for (int k = 0; k < 3; k += 2)
                    out |= p[k] < std::min({v[k], v[3 + k], v[6 + k]}) - reach || p[k] > std::max({v[k], v[3 + k], v[6 + k]}) + reach;
                if (!out) column.insert(column.end(), v, v + 9);
            }
            if (column.empty()) continue;
            const int steps = std::max(1, int(std::ceil((to - from) / .2f)));
            int start = -1;
            for (int s = 0; s <= steps; ++s) {
                const float q[3] = {p[0], p[1] + from + (to - from) * float(s) / float(steps), p[2]};
                if (!near_mesh(q, column, reach)) { start = -1; continue; }
                if (start < 0) start = s;
                if ((to - from) * float(s - start) / float(steps) >= enough - 1e-3f) return int(i);
            }
        }
        return -1;
    };
    for (const std::uint32_t table : kSolids) {
        const std::uint32_t solid = ee_r32(table);
        if (!ram(solid, 20)) continue;
        const std::uint32_t count = ee_r32(solid), first = ee_r32(solid + 8);
        if (count > 32768 || !ram(first, count * kSolidSize)) continue;
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t at = first + i * kSolidSize, shape = ee_r32(at + 0x38);
            if (shape != kBox && shape != kTube) continue;
            const Mat4 m = read_pose(at);
            if (std::any_of(places.begin(), places.end(), [&](const Mat4 &p) { return stands_at(m, p); })) {
                patch(at + 0x28, m.m[13] - 10000.f);
                ++g_removed.walls;
                continue;
            }
            float half[3] = {ee_float(at + 0x60), ee_float(at + 0x64), ee_float(at + 0x68)};
            if (shape == kTube) half[2] = half[1], half[1] = half[0];
            int up = 0;
            for (int k = 1; k < 3; ++k) if (std::fabs(m.m[k * 4 + 1]) > std::fabs(m.m[up * 4 + 1])) up = k;
            const int side = half[(up + 1) % 3] > half[(up + 2) % 3] ? (up + 1) % 3 : (up + 2) % 3, thin = 3 - up - side;
            const float reach = std::min(half[thin], .5f) + .35f;
            const int parts = std::clamp(int(half[side] * 2 / .5f), 1, 64);
            std::vector<bool> gone(std::size_t(parts), false);
            int removed = 0;
            for (int s = 0; s < parts; ++s) {
                const float along = half[side] * (2.f * (float(s) + .5f) / float(parts) - 1.f);
                float p[3];
                for (int k = 0; k < 3; ++k) p[k] = m.m[12 + k] + m.m[side * 4 + k] * along;
                const int owner = runs_along(meshes, bounds, p, -half[up], half[up], reach);
                if (owner < 0) continue;
                // Only what a car could reach from there counts as still standing, not a banner overhead.
                const float foot = bounds[std::size_t(owner)].low[1] - p[1];
                gone[std::size_t(s)] = runs_along(staying, staying_bounds, p, std::max(-half[up], foot - 2), std::min(half[up], foot + 4), reach) < 0;
                removed += gone[std::size_t(s)];
            }
            if (!removed || (removed < parts && float(removed) * half[side] * 2 / float(parts) < 1.f)) continue;
            patch(at + 0x28, m.m[13] - 10000.f);
            ++g_removed.walls;
            for (int s = 0; s < parts;) {
                int e = s;
                while (e < parts && !gone[std::size_t(e)]) ++e;
                if (e > s) {
                    const float from = half[side] * (2.f * float(s) / float(parts) - 1.f), to = half[side] * (2.f * float(e) / float(parts) - 1.f);
                    Mat4 b = m;
                    for (int k = 0; k < 3; ++k) {
                        b.m[12 + k] += m.m[side * 4 + k] * (from + to) * .5f;
                        for (int c = 0; c < 3; ++c) b.m[c * 4 + k] = m.m[c * 4 + k] * (c == side ? to - from : 2 * half[c]);
                    }
                    rest.push_back(b);
                }
                s = e + 1;
            }
        }
    }
}

// Ground: the disc has one height per spot, so a ramp or deck standing on the ground is part of it.
// The pieces that lie on the object go down to where the object stands.
void lower_ground(const std::vector<float> &mesh) {
    const auto *w = engine::active_track();
    const std::uint32_t scol = ee_r32(kScol);
    if (!w || mesh.empty() || !ram(scol, 12)) return;
    const std::uint32_t count = ee_r32(scol), planes = ee_r32(scol + 8);
    if (count != w->collision_tris.size() || !ram(planes, count * 20)) return;
    float low[3] = {FLT_MAX, FLT_MAX, FLT_MAX}, high[3] = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
    for (std::size_t i = 0; i < mesh.size(); ++i) low[i % 3] = std::min(low[i % 3], mesh[i]), high[i % 3] = std::max(high[i % 3], mesh[i]);
    std::vector<std::uint32_t> on;
    float bottom = FLT_MAX, top = -FLT_MAX;
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto &t = w->collision_tris[i];
        bool all = true;
        for (int v = 0; v < 3 && all; ++v) {
            for (int k = 0; k < 3; ++k) all = all && t.v[v][k] >= low[k] - .15f && t.v[v][k] <= high[k] + .15f;
            all = all && near_mesh(t.v[v], mesh, .12f);
        }
        const float middle[3] = {(t.v[0][0] + t.v[1][0] + t.v[2][0]) / 3, (t.v[0][1] + t.v[1][1] + t.v[2][1]) / 3,
                                 (t.v[0][2] + t.v[1][2] + t.v[2][2]) / 3};
        if (!all || !near_mesh(middle, mesh, .12f)) continue;
        on.push_back(i);
        for (const auto &v : t.v) bottom = std::min(bottom, v[1]), top = std::max(top, v[1]);
    }
    if (on.empty() || top - bottom < .25f || std::fabs(bottom - low[1]) > .5f) return;   // flat ground stays
    for (const std::uint32_t i : on) {
        const std::uint32_t plane = planes + i * 20;
        patch(plane, 0), patch(plane + 4, 1), patch(plane + 8, 0), patch(plane + 12, -bottom);
        ++g_removed.ground;
    }
}
}  // namespace

namespace game {
void set_display_edit(std::uint32_t number, const DisplayEdit *edit, const float centre[3]) {
    restore_sphere(number);
    // Out of sight is how the game itself leaves an object undrawn.
    static constexpr Mat4 kAway{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, -1e6f, 0, 1}};
    if (edit) move_sphere(number, edit->gone ? kAway : edit->change, centre);
    if (edit) g_edits[number] = *edit;
    else g_edits.erase(number);
}
void clear_display_edits() {
    while (!g_spheres.empty()) restore_sphere(g_spheres.begin()->first);
    g_edits.clear();
    g_drawn.clear();
    g_place.clear();
}
const Drawn *last_drawn(std::uint32_t number) {
    const auto it = g_drawn.find(number);
    return it == g_drawn.end() ? nullptr : &it->second;
}
std::uint32_t frame() { return g_frame; }

std::vector<Breakable> breakables() {
    if (!g_ram) return {};
    std::vector<Breakable> out;
    const std::uint32_t count = ee_r32(kPhobCount), base = ee_r32(kPhobBase);
    if (count > 8192 || !ram(base, count * 4)) return out;
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t phob = ee_r32(base + i * 4);
        if (!ram(phob, 0x224) || ee_r32(phob + 0x0C) != kObstacle) continue;
        const std::uint32_t record = ee_r32(phob + 8);
        if (!ram(record, 0x48)) continue;
        out.push_back({phob, read_pose(record + kRecordPose), read_pose(phob + kRest), read_pose(phob + kPose)});
    }
    std::unordered_map<std::uint32_t, FixedPlace> seen;
    for (const std::uint32_t list : kFixed)
        for (std::uint32_t at = ee_r32(list); ram(at, kFixedSize) && seen.size() < 8192 && !seen.contains(at); at = ee_r32(at + kFixedNext)) {
            const Mat4 now = read_pose(at + kFixedPose);
            const auto known = g_fixed.find(at);
            // A place this editor did not write: the game has just loaded the object.
            const bool fresh = known == g_fixed.end() || std::memcmp(&known->second.now, &now, sizeof now) != 0;
            const auto &p = seen[at] = fresh ? FixedPlace{now, now} : known->second;
            out.push_back({at, p.spawn, p.now, p.now, true});
        }
    g_fixed = std::move(seen);
    return out;
}
void place_fixed(std::uint32_t object, const Mat4 &pose) {
    const auto it = g_fixed.find(object);
    if (it == g_fixed.end() || !ram(object, kFixedSize)) return;
    const std::uint32_t count = ee_r32(kShadowCount), first = ee_r32(kShadows);
    if (count <= 512 && ram(first, count * kShadowSize))
        for (std::uint32_t at = first + kShadowPose, i = 0; i < count; ++i, at += kShadowSize)
            if (const Mat4 m = read_pose(at); !std::memcmp(&m, &it->second.now, sizeof m)) write_pose(at, pose);
    write_pose(object + kFixedPose, pose);
    it->second.now = read_pose(object + kFixedPose);
}
void place_breakable(std::uint32_t phob, const Mat4 &pose) { g_place[phob] = pose; }

std::vector<Mat4> remove_disc_collision(const std::vector<std::vector<float>> &meshes, const std::vector<std::vector<float>> &staying,
                                        const std::vector<Mat4> &places) {
    if (!g_ram) return {};     // still on the setup screen: no track yet
    // Newest first, and only where the game has not loaded something else since.
    for (auto p = g_patches.rbegin(); p != g_patches.rend(); ++p)
        if (ee_r32(p->at) == p->after) ee_w32(p->at, p->before);
    g_patches.clear();
    g_removed = {};
    std::vector<Mat4> rest;
    remove_walls(meshes, staying, places, rest);
    for (const auto &mesh : meshes) lower_ground(mesh);
    return rest;
}
RemovedCollision removed_disc_collision() { return g_removed; }
bool disc_collision_intact() {
    return std::all_of(g_patches.begin(), g_patches.end(), [](const Patch &p) { return ee_r32(p.at) == p.after; });
}
}  // namespace game

// ---- called by the game's drawing code
void hook_world_frame() {
    ++g_frame;
    if (g_place.empty()) return;
    const EEState saved = g_ee;
    for (const auto &[phob, pose] : g_place) {
        if (!ram(phob, 0x224) || ee_r32(phob + 0x0C) != kObstacle) continue;
        write_pose(phob + kRest, pose);
        g_ee.r[4].sd[0] = std::int32_t(phob);
        g_ee.r[31].ud[0] = 0x214B80;
        f_001AE680();
        for (std::uint32_t k = 0x104; k < 0x11C; k += 4) ee_w32(phob + k, 0);   // no speed, no spin
        ee_w32(phob + kAwake, 0);      // stays exactly where it was put until something hits it
    }
    g_place.clear();
    g_ee = saved;
}
void hook_display_pass(bool on) { g_displaying = on; }

bool hook_submit(bool world_space) {
    if (!g_displaying || g_submitting) return false;
    const auto model = std::int32_t(reg(4));
    const std::uint32_t matrix = world_space ? 0 : reg(5);
    const std::uint32_t number = number_of(model, matrix);
    if (!number) return false;
    static constexpr Mat4 kIdentity{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
    const Mat4 own = ram(matrix, 48) ? read_pose(matrix) : kIdentity;
    g_drawn[number] = {own, g_frame};
    const auto it = g_edits.find(number);
    if (it == g_edits.end()) return false;
    if (it->second.gone) {
        g_ee.r[2].sd[0] = -1;
        return true;
    }
    const EEState saved = g_ee;
    const std::uint32_t sp = reg(29) - 0x40;
    write_pose(sp, multiply(it->second.change, own));
    g_ee.r[29].sd[0] = std::int32_t(sp);
    g_ee.r[5].sd[0] = std::int32_t(sp);
    if (world_space) g_ee.r[6].sd[0] = g_ee.r[7].sd[0] = -1;
    g_submitting = true;
    f_0034BDA8();
    g_submitting = false;
    const auto result = g_ee.r[2];
    g_ee = saved;
    g_ee.r[2] = result;
    return true;
}

}  // namespace eod::live_edit
