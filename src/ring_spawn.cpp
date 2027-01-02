// Where a car starts in an arena (0x1511F0: arena, pose out, car, cars, chassis name). The game gives car i the outline
// point floor(i * points / cars), two metres in: with more cars than points they share one. When any two would touch,
// all of them take the places of ring_spawn::plan instead; a field the outline holds starts exactly as before.
#include "ring_spawn.h"

#include "battle_bots.h"
#include "battle_layout.h"
#include "core/cpu.h"
#include "core/memory.h"

#include <array>
#include <cstdio>
#include <cstring>
#include <string_view>

extern "C" {
void port_001511F0(void);
void f_001D8F58(void);  // TerrainSnapTransformToGround(out_pose, pt_xz, dir_xz)
}

namespace {
constexpr uint32_t kSpawnMode = 0x003CD650u, kOutlineCount = 0x800u, kMaxPoints = 256u;
constexpr uint32_t kWork = battle_layout::kScratch + 0x400u;  // as grid_spawn.cpp: pose 0x50, point +0x60, heading +0x68
constexpr float kMaxStep = 2.5f;  // height difference to the edge of the arena

float rf(uint32_t a) { const uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; }
void wf(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); ee_w32(a, u); }

ring_spawn::Size size_of(uint32_t chassis_name) {
    if (!chassis_name) return {};
    char name[9] = {};
    for (uint32_t i = 0; i < 8; ++i) name[i] = static_cast<char>(ee_r8(chassis_name + i) | 0x20);
    const std::string_view s(name);
    if (s.starts_with("bus") || s.starts_with("rv")) return {5.8f, 1.6f};
    if (s.starts_with("limo")) return {4.3f, 1.3f};
    if (s.starts_with("hearse") || s.starts_with("ambul")) return {3.5f, 1.4f};
    return {};
}
void snap(uint32_t pose, float x, float z, float dx, float dz) {
    const EEState saved = g_ee;
    wf(kWork + 0x60, x); wf(kWork + 0x64, z); wf(kWork + 0x68, dx); wf(kWork + 0x6C, dz);
    g_ee.r[4].ud[0] = pose; g_ee.r[5].ud[0] = kWork + 0x60; g_ee.r[6].ud[0] = kWork + 0x68;
    f_001D8F58();
    g_ee = saved;
}

struct Field {
    std::vector<ring_spawn::Point> outline;
    std::vector<ring_spawn::Size> cars;
    bool operator==(const Field &o) const {
        return std::equal(cars.begin(), cars.end(), o.cars.begin(), o.cars.end(), [](auto a, auto b) { return a.half_length == b.half_length && a.half_width == b.half_width; }) &&
               std::equal(outline.begin(), outline.end(), o.outline.begin(), o.outline.end(), [](auto a, auto b) { return a.x == b.x && a.z == b.z; });
    }
};

// The game's own places, and whether any two cars on them touch or share an outline vertex.
bool crowded(const Field &f) {
    std::vector<ring_spawn::Spot> spots;
    const size_t n = f.outline.size();
    if (f.cars.size() > n) return true;  // more cars than outline vertices would stack cars on the same vertex
    const auto metal = [&](size_t i) { return ring_spawn::Size{f.cars[i].half_length - 0.5f, f.cars[i].half_width - 0.25f}; };   // no air
    for (size_t i = 0; i < f.cars.size(); ++i) {
        const size_t v = i * n / f.cars.size();
        const ring_spawn::Point a = f.outline[v], b = f.outline[(v + 1) % n];
        const float dx = b.z - a.z, dz = a.x - b.x, length = std::hypot(dx, dz);
        if (length < 1e-3f) return true;
        const ring_spawn::Spot s{a.x + dx / length * 2, a.z + dz / length * 2, dx / length, dz / length};
        for (size_t k = 0; k < spots.size(); ++k) if (ring_spawn::overlap(s, metal(i), spots[k], metal(k))) return true;
        spots.push_back(s);
    }
    return false;
}
const ring_spawn::Plan *plan_for(uint32_t arena, uint32_t cars) {
    static Field field;
    static ring_spawn::Plan plan;
    static bool rings = false;
    const uint32_t points = ee_r32(arena + kOutlineCount);
    if (points < 3 || points > kMaxPoints || cars < 2 || cars > battle_layout::kMaxCars) return nullptr;
    Field now;
    for (uint32_t i = 0; i < cars; ++i) now.cars.push_back(size_of(world_seat_chassis(i)));
    for (uint32_t i = 0; i < points; ++i) now.outline.push_back({rf(arena + i * 8), rf(arena + i * 8 + 4)});
    if (!(now == field)) {
        field = std::move(now);
        rings = crowded(field);
        plan = {};
        if (rings) {
            const auto stands = [](const ring_spawn::Spot &s) {
                ring_spawn::Point at;
                ring_spawn::nearest(field.outline, s.x, s.z, at);
                snap(kWork, at.x + s.dx * 2, at.z + s.dz * 2, s.dx, s.dz);
                const float edge = rf(kWork + 0x28);
                snap(kWork, s.x, s.z, s.dx, s.dz);
                return std::fabs(rf(kWork + 0x28) - edge) < kMaxStep && rf(kWork + 0x10) > 0.85f;
            };
            plan = ring_spawn::plan(field.outline, field.cars, stands);
            size_t overlaps = 0;
            int last = 0;
            float longest = 0;
            for (size_t i = 0; i < cars; ++i) {
                if (plan.spots[i].given) last = std::max(last, plan.spots[i].ring);
                longest = std::max(longest, field.cars[i].half_length);
                for (size_t k = 0; k < i; ++k) overlaps += plan.spots[i].given && plan.spots[k].given && ring_spawn::overlap(plan.spots[i], field.cars[i], plan.spots[k], field.cars[k]);
            }
            std::fprintf(stderr, "[grid] arena rings: %u cars up to %.1f m, %u outline points, %zu places %s %d, %zu overlaps%s\n", cars, longest * 2, points, plan.places,
                         plan.rings ? "on rings:" : "in rows, rings:", plan.rings ? last + 1 : 0, overlaps, plan.fits ? "" : ", THIS ARENA IS TOO SMALL FOR THEM");
        }
    }
    return rings ? &plan : nullptr;
}
std::vector<ring_spawn::Point> g_arena;
}  // namespace

std::span<const ring_spawn::Point> ring_spawn::arena() { return g_arena; }
void ring_spawn::forget_arena() { g_arena.clear(); }

extern "C" void f_001511F0(void) {
    const uint32_t arena = g_ee.r[4].uw[0], pose = g_ee.r[5].uw[0], car = g_ee.r[6].uw[0], cars = g_ee.r[7].uw[0];
    if (const uint32_t n = arena && !car ? ee_r32(arena + kOutlineCount) : 0; n >= 3 && n <= kMaxPoints) {
        g_arena.clear();
        for (uint32_t i = 0; i < n; ++i) g_arena.push_back({rf(arena + i * 8), rf(arena + i * 8 + 4)});
    }
    if (arena && ee_r32(kSpawnMode) == 2)
        if (const ring_spawn::Plan *p = plan_for(arena, cars); p && car < p->spots.size() && p->spots[car].given) {
            const ring_spawn::Spot &s = p->spots[car];
            snap(pose, s.x, s.z, s.dx, s.dz);
            ee_w32(pose + 0x44, 2);
            g_ee.r[2].sd[0] = 1;
            return;
        }
    port_001511F0();
}
