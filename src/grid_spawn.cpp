// Start-grid expansion for every mode. All initial car placement goes through 0x1D92A8
// (StartPose(out_pose, grid_index, arg); caller 0x187248 car init / 0x187210 car reset), which asks the
// event master's spawnPose (vtable +0x64 via 0x1DA418, master at 0x3CF194) or falls back to the track grid.
// Event masters own short fixed lists (Derby ~30 records via 0x141110 -> 0x1511F0, Battle 5-8, creator maps
// poses[i % n]), so larger grids stacked cars on one record. Track grids (race modes) give nearly every
// car its own pose; only the cars they stack move.
//
// Invariants:
// - A car whose native pose is not within kStacked of an earlier kept native pose keeps it (retail grids,
//   and every car within the native list, are unchanged). Comparing against kept poses only matters for
//   masters that interpolate a line (Red Rover 0x1DA418 spreads n cars 0.47 m apart at 128): every
//   kStacked-th pose stays a record and the rest fill in behind the line.
// - The native list is only complete after the init pass (index 0..n-1; spawnPose reads the car itself, so
//   it cannot be asked ahead). On the init pass a stacked car takes a provisional slot from the records seen
//   so far; the first re-asked index (the reset pass 0x187210, before the first world step) plans every
//   stacked car once against the full record set, and every later call returns that plan.
// - Layout: arenas (most records face their centroid; Derby) fill the records' outline with a grid facing
//   across the arena; then (lines of starts, or an arena full) ranks along each record's heading: behind a
//   grid column (race grids), ahead of a line abreast (Red Rover, Survival).
//   A slot's oriented footprint (kHalfLen x kHalfWid) clears every other car's, it is re-grounded by the
//   native pose builder 0x1D8F58 and must sit on level ground within kMaxStep of the nearest record's height.
#include "grid_spawn.h"
#include "battle_layout.h"

#include "core/cpu.h"
#include "core/memory.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <vector>

extern "C" {
void port_001D92A8(void);
void f_001D8F58(void);  // TerrainSnapTransformToGround(out_pose, pt_xz, dir_xz)
}

namespace {
constexpr uint32_t kPoseBytes = 0x50;      // 0x1D92A8 clears 0x50 bytes: right, up, fwd (3 floats each), pos
constexpr uint32_t kFrameBytes = 0x30;     // rotation + position written by 0x1D8F58
constexpr uint32_t kPos = 0x24, kFwd = 0x18, kUpY = 0x10;
constexpr float kStacked = 2.5f;           // a native pose this close to an earlier car is a stacked record
constexpr float kSpacing = 6.5f;           // row spacing behind line-of-start records
constexpr float kSideStep = 3.2f;          // arena grid step along its long axis (cars side by side)
constexpr float kWallGap = 2.5f;           // arena slots stay this far inside the records' outline
constexpr float kHalfLen = 2.9f, kHalfWid = 1.3f;  // car footprint half extents incl. clearance
constexpr float kMaxStep = 2.5f;           // ground height tolerance against the nearest native record
constexpr float kPathStep = 1.0f;          // ground samples along the path from that record
constexpr uint32_t kTemp = battle_layout::kScratch + 0x400;  // pose 0x50, pt +0x60, dir +0x68

using Pose = std::array<uint32_t, kPoseBytes / 4>;

struct Slot {
    bool set = false;
    bool stacked = false;   // native pose lands on an earlier car's native pose
    bool placed = false;    // `pose` holds a moved slot (else the native pose)
    float native[3]{};
    Pose pose{};
};
struct Candidate {
    float x, z, dx, dz;
    int8_t grounded = -1;   // -1 unknown, 0 rejected, 1 `frame` valid
    std::array<uint32_t, kFrameBytes / 4> frame{};
};
struct Record { float p[3], fx, fz; };

std::array<Slot, battle_layout::kMaxCars> g_slots;
std::vector<Candidate> g_layout;
size_t g_layout_records = 0;  // record count the layout was built from
bool g_final = false;

float rf(uint32_t a) { const uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; }
void wf(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); ee_w32(a, u); }
float word_f(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
float dist2(float ax, float az, float bx, float bz) { return (ax - bx) * (ax - bx) + (az - bz) * (az - bz); }

std::vector<Record> native_records() {
    std::vector<Record> out;
    for (const Slot &s : g_slots) {
        if (!s.set || s.stacked) continue;
        bool dup = false;
        for (const Record &r : out) dup |= dist2(r.p[0], r.p[2], s.native[0], s.native[2]) < kStacked * kStacked;
        if (!dup) out.push_back({{s.native[0], s.native[1], s.native[2]}, word_f(s.pose[kFwd / 4]), word_f(s.pose[kFwd / 4 + 2])});
    }
    return out;
}

void build_layout(const std::vector<Record> &recs) {
    g_layout.clear();
    g_layout_records = recs.size();
    if (recs.empty()) return;
    float cx = 0, cz = 0;
    for (const Record &r : recs) cx += r.p[0], cz += r.p[2];
    cx /= recs.size(), cz /= recs.size();
    float rmax = 0;
    int inward = 0;
    for (const Record &r : recs) {
        const float vx = cx - r.p[0], vz = cz - r.p[2], d = std::sqrt(vx * vx + vz * vz);
        rmax = std::max(rmax, d);
        const float fl = std::sqrt(r.fx * r.fx + r.fz * r.fz);
        if (d > 1.0f && fl > 0.1f && (vx * r.fx + vz * r.fz) > 0.3f * d * fl) ++inward;
    }
    const bool arena = recs.size() >= 3 && inward * 10 >= int(recs.size()) * 6 && rmax > 2 * kSpacing;
    if (arena) {
        // Grid inside the records' outline (sorted by angle about the centroid), at least kWallGap inside it,
        // aligned to the records' principal axis: kSideStep apart along the long axis, a car length across it.
        // Cars face across the arena toward its long centre line; outer rows fill first.
        std::vector<Record> ring = recs;
        std::sort(ring.begin(), ring.end(), [&](const Record &a, const Record &b) {
            return std::atan2(a.p[2] - cz, a.p[0] - cx) < std::atan2(b.p[2] - cz, b.p[0] - cx);
        });
        float sxx = 0, sxz = 0, szz = 0;
        for (const Record &r : recs) {
            const float x = r.p[0] - cx, z = r.p[2] - cz;
            sxx += x * x, sxz += x * z, szz += z * z;
        }
        const float th = 0.5f * std::atan2(2 * sxz, sxx - szz);
        const float ux = std::cos(th), uz = std::sin(th), vx = -uz, vz = ux;  // long axis u, short axis v
        auto inside = [&](float x, float z) {
            bool in = false;
            for (size_t i = 0, k = ring.size() - 1; i < ring.size(); k = i++) {
                const float xi = ring[i].p[0], zi = ring[i].p[2], xk = ring[k].p[0], zk = ring[k].p[2];
                if ((zi > z) != (zk > z) && x < (xk - xi) * (z - zi) / (zk - zi) + xi) in = !in;
                const float ex = xk - xi, ez = zk - zi, l2 = ex * ex + ez * ez;
                const float t = l2 > 0 ? std::clamp(((x - xi) * ex + (z - zi) * ez) / l2, 0.0f, 1.0f) : 0.0f;
                if (dist2(x, z, xi + ex * t, zi + ez * t) < kWallGap * kWallGap) return false;
            }
            return in;
        };
        const float across = kHalfLen * 2 + 0.4f;  // row pitch across the arena
        const int nu = int(rmax / kSideStep) + 1, nv = int(rmax / across) + 1;
        std::vector<std::pair<float, Candidate>> cells;
        for (int a = -nu; a <= nu; ++a)
            for (int b = -nv; b <= nv; ++b) {
                const float u = a * kSideStep + ((b & 1) ? kSideStep * 0.5f : 0.0f), v = (b + 0.5f) * across;
                const float x = cx + ux * u + vx * v, z = cz + uz * u + vz * v;
                if (!inside(x, z)) continue;
                const float dir = v > 0 ? -1.0f : 1.0f;
                cells.push_back({-(std::fabs(v) * 4 + std::fabs(u)), {x, z, vx * dir, vz * dir}});
            }
        std::stable_sort(cells.begin(), cells.end(), [](const auto &l, const auto &r) { return l.first < r.first; });
        for (const auto &c : cells) g_layout.push_back(c.second);
    }
    // Then (and for lines of starts only) a grid of ranks along every record's heading: rows kSpacing apart,
    // centre column first, kColumns side by side; rows interleave across records so each start grows evenly.
    // A grid column (records spread along their heading: race grids) grows backwards; a line abreast
    // (records spread across their heading: Red Rover, Survival) grows forwards, into the play area it
    // faces, since the ground probe cannot see the barriers behind it.
    float hx = 0, hz = 0, sxx = 0, sxz = 0, szz = 0;
    for (const Record &r : recs) {
        const float l = std::sqrt(r.fx * r.fx + r.fz * r.fz);
        if (l > 0.1f) hx += r.fx / l, hz += r.fz / l;
        const float x = r.p[0] - cx, z = r.p[2] - cz;
        sxx += x * x, sxz += x * z, szz += z * z;
    }
    const float th = 0.5f * std::atan2(2 * sxz, sxx - szz), hl = std::sqrt(hx * hx + hz * hz);
    const bool abreast = recs.size() >= 2 && hl > 0.1f && std::fabs(std::cos(th) * hx + std::sin(th) * hz) < 0.5f * hl;
    const float dir = abreast ? 1.0f : -1.0f;
    constexpr int kColumns = 5;
    for (int row = 1; row <= 64; ++row)
        for (int col = 0; col < kColumns; ++col) {
            const float side = ((col + 1) / 2) * kSideStep * ((col & 1) ? 1.0f : -1.0f), ahead = dir * row * kSpacing;
            for (const Record &r : recs) {
                const float l = std::sqrt(r.fx * r.fx + r.fz * r.fz);
                if (l < 0.1f) continue;
                const float fx = r.fx / l, fz = r.fz / l;
                g_layout.push_back({r.p[0] + fx * ahead - fz * side, r.p[2] + fz * ahead + fx * side, fx, fz});
            }
        }
}

// Oriented footprints (centre, unit-ish heading) overlap unless one of the four box axes separates them.
bool footprints_overlap(float ax, float az, float afx, float afz, float bx, float bz, float bfx, float bfz) {
    auto norm = [](float &x, float &z) { const float l = std::sqrt(x * x + z * z); if (l > 1e-3f) x /= l, z /= l; else x = 0, z = 1; };
    norm(afx, afz); norm(bfx, bfz);
    const float dx = bx - ax, dz = bz - az;
    const float axes[4][2] = {{afx, afz}, {-afz, afx}, {bfx, bfz}, {-bfz, bfx}};
    for (const auto &n : axes) {
        auto extent = [&](float fx, float fz) {
            return kHalfLen * std::fabs(fx * n[0] + fz * n[1]) + kHalfWid * std::fabs(-fz * n[0] + fx * n[1]);
        };
        if (std::fabs(dx * n[0] + dz * n[1]) > extent(afx, afz) + extent(bfx, bfz)) return false;
    }
    return true;
}

// Does a candidate's footprint hit any car's effective start pose (moved pose, else native)? Stacked
// slots not yet (re)planned are ignored so they never block a slot meant to replace them.
bool occupied(const Candidate &c, uint32_t self) {
    for (uint32_t i = 0; i < g_slots.size(); ++i) {
        const Slot &s = g_slots[i];
        if (i == self || !s.set || (s.stacked && !s.placed)) continue;
        if (footprints_overlap(c.x, c.z, c.dx, c.dz, word_f(s.pose[kPos / 4]), word_f(s.pose[kPos / 4 + 2]),
                               word_f(s.pose[kFwd / 4]), word_f(s.pose[kFwd / 4 + 2])))
            return true;
    }
    return false;
}

// Native ground under (x, z) facing (dx, dz) into kTemp (pose builder 0x1D8F58); returns the height.
float snap(float x, float z, float dx, float dz) {
    const EEState saved = g_ee;
    wf(kTemp + 0x60, x); wf(kTemp + 0x64, z);
    wf(kTemp + 0x68, dx); wf(kTemp + 0x6C, dz);
    g_ee.r[4].ud[0] = kTemp;
    g_ee.r[5].ud[0] = kTemp + 0x60;
    g_ee.r[6].ud[0] = kTemp + 0x68;
    f_001D8F58();
    g_ee = saved;
    return rf(kTemp + kPos + 4);
}

// Re-ground a candidate once; true when it lands on level ground near the nearest record's height and
// the straight path from that record stays at that height (no wall, ledge or drop on the way: a slot
// never lands outside an arena or across a barrier).
bool ground(Candidate &c, const std::vector<Record> &recs) {
    if (c.grounded >= 0) return c.grounded;
    const Record *near = nullptr;
    float best = 1e30f;
    for (const Record &r : recs) {
        const float d = dist2(r.p[0], r.p[2], c.x, c.z);
        if (d < best) best = d, near = &r;
    }
    c.grounded = 0;
    if (!near) return false;
    const int steps = int(std::sqrt(best) / kPathStep);
    for (int k = 1; k <= steps; ++k) {
        const float t = float(k) / (steps + 1);
        const float y = snap(near->p[0] + (c.x - near->p[0]) * t, near->p[2] + (c.z - near->p[2]) * t, c.dx, c.dz);
        if (!(std::fabs(y - near->p[1]) < kMaxStep)) return false;
    }
    const float y = snap(c.x, c.z, c.dx, c.dz), up = rf(kTemp + kUpY);
    c.grounded = std::isfinite(y) && up > 0.85f && std::fabs(y - near->p[1]) < kMaxStep;
    for (uint32_t i = 0; i < kFrameBytes / 4; ++i) c.frame[i] = ee_r32(kTemp + i * 4);
    return c.grounded;
}

// Move a stacked slot to the first free, grounded layout candidate; false keeps its current pose.
bool place(uint32_t index, const std::vector<Record> &recs) {
    Slot &slot = g_slots[index];
    for (Candidate &c : g_layout) {
        if (occupied(c, index) || !ground(c, recs)) continue;
        std::copy(c.frame.begin(), c.frame.end(), slot.pose.begin());
        slot.placed = true;
        return true;
    }
    return false;
}

// The full native list is known: plan every stacked slot against it, in grid order.
void finalize() {
    g_final = true;
    const std::vector<Record> recs = native_records();
    build_layout(recs);
    std::array<Pose, battle_layout::kMaxCars> provisional{};
    for (uint32_t i = 0; i < g_slots.size(); ++i)
        if (g_slots[i].stacked) provisional[i] = g_slots[i].pose, g_slots[i].placed = false;
    for (uint32_t i = 0; i < g_slots.size(); ++i) {
        Slot &s = g_slots[i];
        if (!s.set || !s.stacked || place(i, recs)) continue;
        s.pose = provisional[i];  // no free slot left: keep the init-pass pose
        s.placed = true;
    }
}
} // namespace

void grid_spawn_reset() {
    g_slots = {};
    g_layout.clear();
    g_layout_records = 0;
    g_final = false;
}

bool grid_spawn_pose(uint32_t slot, float (&pose)[12]) {
    if (slot >= g_slots.size() || !g_slots[slot].set) return false;
    std::memcpy(pose, g_slots[slot].pose.data(), sizeof pose);
    return true;
}

extern "C" void f_001D92A8(void) {
    const uint32_t out = g_ee.r[4].uw[0], index = g_ee.r[5].uw[0];
    port_001D92A8();
    if (index >= g_slots.size() || !out || (out & 3) || out > EE_RAM_SIZE - kPoseBytes) return;
    const float p[3] = {rf(out + kPos), rf(out + kPos + 4), rf(out + kPos + 8)};
    if (!std::isfinite(p[0]) || !std::isfinite(p[1]) || !std::isfinite(p[2])) return;
    Slot &slot = g_slots[index];
    if (slot.set) {
        if (dist2(slot.native[0], slot.native[2], p[0], p[2]) < 0.01f && std::fabs(slot.native[1] - p[1]) < 0.1f) {
            if (!g_final) finalize();  // first re-asked car: the init pass is complete
            for (uint32_t i = 0; i < kFrameBytes / 4; ++i) ee_w32(out + i * 4, slot.pose[i]);
            return;
        }
        if (index == 0) grid_spawn_reset();  // grid 0 moved: a new world reuses the table
    }
    slot = {};
    slot.set = true;
    std::memcpy(slot.native, p, sizeof p);
    for (uint32_t i = 0; i < kPoseBytes / 4; ++i) slot.pose[i] = ee_r32(out + i * 4);
    for (uint32_t i = 0; i < index && !slot.stacked; ++i) {
        const Slot &e = g_slots[i];
        slot.stacked = e.set && !e.stacked && dist2(e.native[0], e.native[2], p[0], p[2]) < kStacked * kStacked;
    }
    if (!slot.stacked) return;
    // Init pass: provisional slot from the records seen so far (rebuilt as new records appear).
    const std::vector<Record> recs = native_records();
    if (recs.size() != g_layout_records) build_layout(recs);
    if (!place(index, recs)) { slot.placed = true; return; }  // stays on its native record
    for (uint32_t i = 0; i < kFrameBytes / 4; ++i) ee_w32(out + i * 4, slot.pose[i]);
}
