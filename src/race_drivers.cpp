// What a better computer driver does (Veteran, Champ, Legend) in every event, and drivers told to hunt whoever leads (match_rules::Rules).
// The event's own driver keeps the car: it knows the racing line and the job. This takes the wheel for a moment:
//   to miss a wreck, a chicken or a car that stands in the way, which the original drivers never look for;
//   to ram whoever hit this car, or the leader, as long as he is in reach.
// Rookie and Pro drive as the game made them. A Veteran sees trouble late and lets a hit go; a Champ sees it in time and pays
// back for a short while; a Legend looks furthest and forgets nothing.
// Capture the Flag was made for two people and has no drivers at all: there these play the whole match, at any level.
// Runs offline and on the host, like every computer driver.
#include "battle_driver.h"
#include "battle_layout.h"
#include "driver_eyes.h"
#include "match_control.h"
#include "event_rules.h"
#include "match_rules.h"
#include "netplay_car.h"
#include "netplay_hooks.h"
#include "core/cpu.h"
#include "core/memory.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace race_drivers {
namespace {
constexpr uint32_t kSimTime = 0x003CDACCu, kReferee = 0x003CF194u, kStarted = 0x003CF198u, kLaps = 0x0048501Cu, kGateA = 0x0044744Cu, kGateB = 0x00447454u;
constexpr size_t kCars = battle_layout::kMaxCars;
constexpr ai::Traits kLevel[] = {{0.6f, 0.5f, 0.5f, 0.4f, 0.0f}, {0.7f, 0.45f, 0.5f, 0.75f, 0.35f}, {0.85f, 0.45f, 0.55f, 1.0f, 1.0f}};
// Veteran 3, Champ 4, Legend 5; null: the event's own drivers do as they always did.
const ai::Traits *level() { const int d = match_rules::active().difficulty; return d >= 3 && d <= 5 ? &kLevel[d - 3] : nullptr; }
constexpr float kPatience = 7, kRest = 4;            // seconds after one enemy, and back in the race
constexpr float kNear = 45;                          // metres a race driver leaves his line for

struct State {
    bool on = false, known = false;
    int cars = 0, leader = ai::kNobody;
    float now = -1, chosen_at = -1e9f;
    std::vector<ai::Car> seen;
    std::vector<ai::Obstacle> obstacles;
    std::array<uint32_t, kCars> car{};
    std::array<ai::Brain, kCars> brains;
    std::array<int, kCars> enemy{};
    std::array<float, kCars> since{}, rest{};
    ai::Ground ground;
    uint32_t flag = 0;                               // Capture the Flag's referee, while that is the event
    std::vector<ai::Zone> bases;
};
State &S() { static State s; return s; }
float rf(uint32_t a) { const uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; }
bool in_ram(uint32_t a, uint32_t n) { return a && !(a & 3) && a <= EE_RAM_SIZE - n; }
bool guest() { return netplay_hooks::chicken_authority && netplay_hooks::chicken_authority() == 0; }
bool green() { return (ee_r32(kReferee) ? ee_r32(kStarted) != 0 : rf(kSimTime) > 0) && !ee_r32(kGateA) && !ee_r32(kGateB); }
uint32_t battle() {
    const uint32_t m = ee_r32(kReferee);
    return in_ram(m, battle_layout::kMasterSize) && ee_r32(m) == battle_layout::kMasterVtable ? m : 0;
}
// Capture the Flag: +4 number of bases, +8 where they are; which one has the flag, which one it goes to, and who has it.
constexpr uint32_t kCaptureVtable = 0x003F7238u, kFlagAt = 0x8054u, kFlagTo = 0x8058u, kFlagCarrier = 0x8050u;
constexpr float kBase = 6.5f;
void find_bases(State &s) {
    const uint32_t m = ee_r32(kReferee);
    s.flag = in_ram(m, 0x8860u) && ee_r32(m) == kCaptureVtable ? m : 0;
    s.bases.clear();
    for (uint32_t i = 0; s.flag && i < std::min(ee_r32(m + 4), 100u); ++i) s.bases.push_back({{rf(m + 8 + 8 * i), rf(m + 12 + 8 * i)}, kBase - 1.5f});
}
// Fetch the flag, bring it home, or take it from whoever has it by hitting them.
ai::Intent flag_order(size_t me) {
    const State &s = S();
    ai::Intent order;
    const int carrier = static_cast<int32_t>(ee_r32(s.flag + kFlagCarrier));
    if (carrier >= 0 && carrier != static_cast<int>(me)) {
        order.want = ai::Want::HuntCar;
        order.car = static_cast<int16_t>(carrier);
    } else if (const uint32_t base = ee_r32(s.flag + (carrier < 0 ? kFlagAt : kFlagTo)); base < s.bases.size()) {
        order.want = ai::Want::SeekZone;
        order.zone = static_cast<uint8_t>(base);
    }
    return order;
}
// In a race the first on the road who is not home yet, in a battle the one with the most kills, elsewhere the car in the best shape.
int find_leader() {
    const State &s = S();
    const bool laps = ee_r32(kLaps) != 0;
    const uint32_t master = battle();
    int best = ai::kNobody;
    float most = -1e9f;
    for (int i = 0; i < s.cars; ++i) {
        if (!s.seen[static_cast<size_t>(i)].in) continue;
        float worth = s.seen[static_cast<size_t>(i)].health + (i == s.leader ? 0.1f : 0.0f);
        if (master) worth += 10.0f * static_cast<float>(static_cast<int32_t>(ee_r32(master + 0x460u + static_cast<uint32_t>(i) * battle_layout::kParticipantStride)));
        else if (laps) {
            const uint32_t driver = ee_r32(battle_layout::kDriverTable + 4 * static_cast<uint32_t>(i));
            if (!in_ram(driver, 0x48) || ee_r32(driver + 0x34)) continue;
            worth = -static_cast<float>(static_cast<int32_t>(ee_r32(driver + 0x44)));
        }
        if (worth > most) most = worth, best = i;
    }
    return best;
}

void step() {
    State &s = S();
    const match_rules::Rules &rules = match_rules::active();
    find_bases(s);
    s.on = (level() || rules.hunt || s.flag) && !guest() && !match_control::match().on() && green();
    if (!s.on) return;
    const float now = rf(kSimTime);
    if (now < s.now) { s.known = false; s.chosen_at = -1e9f; }
    s.now = now;
    s.cars = static_cast<int>(std::min<uint32_t>(netplay_car::slot_count(), static_cast<uint32_t>(kCars)));
    s.seen.assign(static_cast<size_t>(s.cars), {});
    s.obstacles.clear();
    for (int i = 0; i < s.cars; ++i) {
        ai::Car &c = s.seen[static_cast<size_t>(i)];
        s.car[static_cast<size_t>(i)] = netplay_car::car_of_slot(static_cast<uint32_t>(i));
        if (driver_eyes::look(i, c) && !c.in) s.obstacles.push_back({c.at, 2.4f, c.velocity});
    }
    driver_eyes::chickens(s.obstacles);
    if (!s.known) {
        s.known = true;
        s.leader = ai::kNobody;
        s.ground.clear();
        driver_eyes::start(s.ground, s.cars);
        for (size_t i = 0; i < kCars; ++i) s.brains[i].reset(static_cast<uint32_t>(i) * 2654435761u + 1), s.enemy[i] = ai::kNobody, s.since[i] = s.rest[i] = -1e9f;
        std::fprintf(stderr, "[drivers] %s%s%s\n", rules.difficulty == 5 ? "Legend drivers look out for wrecks and pay back" : rules.difficulty == 4 ? "Champ drivers look out for wrecks and pay back for a while" : rules.difficulty == 3 ? "Veteran drivers look out for wrecks" : "", rules.hunt ? " everybody hunts the leader" : "", s.flag ? " they play for the flag" : "");
    }
    driver_eyes::survey(s.ground);
    if (rules.hunt && now - s.chosen_at > 1) { s.chosen_at = now; s.leader = find_leader(); }
}

void hit(int by, int victim, float damage) {
    State &s = S();
    const ai::Traits *t = level();
    if (!s.on || !t || t->grudge_memory <= 0 || by < 0 || by >= s.cars || victim < 0 || victim >= s.cars || by == victim) return;
    ai::Brain &b = s.brains[static_cast<size_t>(victim)];
    b.hit_by(by, std::min(damage * 8, 1.0f), s.now, *t);
    int &enemy = s.enemy[static_cast<size_t>(victim)];
    if (enemy == ai::kNobody || b.grudge(by, s.now, *t) >= b.grudge(enemy, s.now, *t)) enemy = by;
}

// Whom this car goes for right now.
int prey(size_t me) {
    State &s = S();
    const bool laps = ee_r32(kLaps) != 0;
    const auto in_reach = [&](int who, float reach) {
        if (who < 0 || who >= s.cars || who == static_cast<int>(me) || !s.seen[static_cast<size_t>(who)].in) return false;
        const ai::Vec there = s.seen[static_cast<size_t>(who)].at, here = s.seen[me].at, f = s.seen[me].forward, to{there.x - here.x, there.z - here.z};
        const float d = std::hypot(to.x, to.z);
        return !laps || (d < reach && to.x * f.x + to.z * f.z > -0.3f * d && (!s.ground.ready() || s.ground.straight(s.seen[me].at, s.seen[static_cast<size_t>(who)].at, 1.0f)));
    };
    if (match_rules::active().hunt && in_reach(s.leader, kNear * 1.4f)) return s.leader;
    const ai::Traits *t = level();
    if (!t || t->grudge_memory <= 0 || battle() || s.now < s.rest[me]) return ai::kNobody;
    const int enemy = s.enemy[me];
    if (enemy == ai::kNobody || s.brains[me].grudge(enemy, s.now, *t) < 0.15f || !in_reach(enemy, kNear)) { s.since[me] = -1e9f; return ai::kNobody; }
    if (s.since[me] < 0) s.since[me] = s.now;
    if (s.now - s.since[me] > kPatience * t->aggression / kLevel[2].aggression) { s.rest[me] = s.now + kRest; s.since[me] = -1e9f; return ai::kNobody; }
    return enemy;
}

void driven(uint32_t car) {
    State &s = S();
    if (!s.on || !in_ram(car, 0x1C34)) return;
    const uint32_t slot = ee_r32(car + 0x1DC);
    if (slot >= static_cast<uint32_t>(s.cars) || s.car[slot] != car || !s.seen[slot].in) return;
    const uint32_t driver = ee_r32(battle_layout::kDriverTable + 4 * slot);
    if (ee_r32(kLaps) && in_ram(driver, 0x48) && ee_r32(driver + 0x34)) return;      // home
    const ai::World world{s.now, s.seen, s.obstacles, s.bases, {}, {}, &s.ground};
    if (s.flag) {
        driver_eyes::steer(car, s.brains[slot].think(static_cast<int>(slot), world, flag_order(slot), level() ? *level() : ai::kHunter));
        return;
    }
    if (const int target = prey(slot); target >= 0) {
        ai::Intent hunt;
        hunt.want = ai::Want::HuntCar;
        hunt.car = static_cast<int16_t>(target);
        const ai::Controls c = s.brains[slot].think(static_cast<int>(slot), world, hunt, level() ? *level() : ai::kHunter);
        driver_eyes::steer(car, c);
        if (c.fire) battle_driver_fire(slot, car);
        return;
    }
    const ai::Traits *t = level();
    if (!t) return;
    const float wheel = driver_eyes::wheel(car);
    const ai::Dodge d = ai::dodge(static_cast<int>(slot), world, wheel, *t);
    if (d.steer != wheel) driver_eyes::set_wheel(car, d.steer);
    if (d.brake > 0) driver_eyes::brake(car, d.brake);
}
void reset() { S().known = false; S().on = false; S().now = -1; }

[[maybe_unused]] const bool installed = [] {
    match_hooks::drivers_step = step;
    match_hooks::drivers_driven = driven;
    match_hooks::drivers_hit = hit;
    match_hooks::drivers_new_world = reset;
    return true;
}();
}  // namespace
}  // namespace race_drivers
