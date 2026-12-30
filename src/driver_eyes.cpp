#include "driver_eyes.h"

#include "battle_driver.h"
#include "battle_layout.h"
#include "chicken_weapon.h"
#include "netplay_car.h"
#include "core/cpu.h"
#include "core/memory.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

extern "C" void f_00212500(void);          // the ground under a point: triangle found last in $a0, point in and out, normal, surface

namespace driver_eyes {
namespace {
constexpr uint32_t kWreck = 0x1BE8u, kDamage = 0x1BECu, kWheel = 0x1B6Cu;
float rf(uint32_t a) { const uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; }
void wf(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); ee_w32(a, u); }
float same(uint32_t car) { return rf(car + 0x64) * rf(car + 0x84) - rf(car + 0x6C) * rf(car + 0x7C) >= 0 ? 1.0f : -1.0f; }
}  // namespace

bool look(int slot, ai::Car &c) {
    c = {};
    const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(slot));
    if (!car) return false;
    c.at = {rf(car + 0x88), rf(car + 0x90)};
    c.velocity = {rf(car + 0x104), rf(car + 0x10C)};
    c.forward = {rf(car + 0x7C), rf(car + 0x84)};
    if (!std::isfinite(c.at.x + c.at.z + c.velocity.x + c.velocity.z + c.forward.x + c.forward.z)) { c = {}; return false; }
    c.in = ee_r32(car + kWreck) < 10;
    c.health = std::clamp(1 - rf(car + kDamage), 0.0f, 1.0f);
    return true;
}
// The original drivers never look for them (no use of the weapon list in src/decomp/ai_*.cpp).
void chickens(std::vector<ai::Obstacle> &out) {
    const uint32_t weapons = std::min(ee_r32(battle_layout::kWeaponRegistryCount), battle_layout::kMaxCars);
    for (uint32_t i = 0; i < weapons; ++i) {
        const uint32_t weapon = ee_r32(battle_layout::kWeaponRegistry + i * 12 + 8), body = weapon - chicken_weapon::kInterface;
        if (weapon <= chicken_weapon::kInterface || !chicken_weapon::valid(body, 0x228) || ee_r32(weapon) != 0x3F9528u || !ee_r32(body + 0x1F4)) continue;
        const ai::Obstacle chicken{{rf(body + 0x88), rf(body + 0x90)}, 3, {rf(body + 0x104), rf(body + 0x10C)}};
        if (std::isfinite(chicken.at.x + chicken.at.z + chicken.velocity.x + chicken.velocity.z)) out.push_back(chicken);
    }
}
void start(ai::Ground &ground, int cars) {
    std::vector<ai::Ground::Seed> stand;
    for (int i = 0; i < cars; ++i)
        if (const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i))) stand.push_back({{rf(car + 0x88), rf(car + 0x90)}, rf(car + 0x8C)});
    ground.begin(stand);
}
void survey(ai::Ground &ground) {
    if (ground.ready()) return;
    constexpr uint32_t kCache = battle_layout::kScratch + 0x500u, kPoint = kCache + 0x10, kNormal = kCache + 0x20, kSurface = kCache + 0x30;
    const EEState saved = g_ee;
    ee_w32(kCache, 0xFFFFFFFFu);
    const bool done = ground.survey([](float x, float z, float near_y) {
        wf(kPoint, x); wf(kPoint + 4, near_y + 1); wf(kPoint + 8, z);
        g_ee.r[4].ud[0] = kCache; g_ee.r[5].ud[0] = kPoint; g_ee.r[6].ud[0] = kNormal; g_ee.r[7].ud[0] = kSurface;
        f_00212500();
        return ai::Ground::Probe{g_ee.r[2].uw[0] != 0, rf(kPoint + 4), rf(kNormal + 4)};
    }, 6000);
    g_ee = saved;
    if (done) std::fprintf(stderr, "[drivers] the ground is known: %zu m2 to drive on\n", ground.cells() * 4);
}
void steer(uint32_t car, const ai::Controls &c) { battle_driver_controls(car, c.steer * same(car), c.gas, c.brake, c.handbrake, c.reverse ? -1 : -10); }
float wheel(uint32_t car) { return rf(car + kWheel) * same(car); }
void set_wheel(uint32_t car, float s) { wf(car + kWheel, s * same(car)); }
void brake(uint32_t car, float b) { wf(car + 0x1B70, 0); wf(car + 0x1B74, std::max(b, rf(car + 0x1B74))); }
}  // namespace driver_eyes
