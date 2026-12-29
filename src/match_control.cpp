#include "match_control.h"

#include "match_script.h"   // before cpu.h, whose names get into the way of the JSON library
#include "battle_layout.h"
#include "netplay_towed.h"
#include "track_fire.h"
#include "battle_driver.h"
#include "chicken_weapon.h"
#include "event_rules.h"
#include "match_events.h"
#include "mutator_hooks.h"
#include "mutator_warp.h"
#include "netplay_car.h"
#include "netplay_hooks.h"
#include "ring_spawn.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "platform/platform.h"


#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

extern "C" void f_00212500(void);          // the ground under a point: triangle found last in $a0, point in and out, normal, surface
extern "C" void f_001675C0(void);          // BattleMaster::respawn(master, slot)
extern "C" void car_wreck_now(void);       // src/car_damage.cpp: car in $a0, by whom in $a1

namespace match_control {
namespace {
using Json = nlohmann::json;
constexpr uint32_t kSimTime = 0x003CDACCu, kStarted = 0x003CF198u, kReferee = 0x003CF194u, kGateA = 0x0044744Cu, kGateB = 0x00447454u;
constexpr uint32_t kWreck = 0x1BE8u, kDamage = 0x1BECu, kBodies = 0x00494D30u, kTunings = 0x00494D38u, kCourses = 0x003CD1B4u, kCourseRows = 0x003CD190u;
constexpr uint8_t kDealt = 254;                 // for the event to hand out
constexpr int kSlots = static_cast<int>(std::min<uint32_t>(battle_layout::kMaxCars, match::kMaxCars));

struct Handling { uint32_t car = 0, body = 0, tuning = 0; std::array<float, 4> inertia{}, soft{}, air{}; std::array<std::array<float, 4>, 7> spring{}; std::array<float, 4> grip{}; std::array<float, 11> engine{}; std::array<std::array<float, 4>, 6> gears{}; };
constexpr std::array<uint32_t, 7> kSprings{0x80, 0x90, 0xC0, 0xD0, 0xE0, 0xF0, 0x120};   // stiffness and damping of tyres, springs, dampers, anti-roll

// CarBuildTransmission (0x186DC8) fills these: two torque curves over the revs, then per gear its ratio and shift points.
constexpr uint32_t kEngine = 0x3D8u, kGearCount = 0x410u, kGears = 0x414u;

struct State {
    match::Match match;
    match::Rules waiting;                       // to start with the green light
    match::Plot waiting_plot, plot;             // what the event does by itself
    std::vector<uint8_t> waiting_roles;
    uint32_t waiting_seed = 0;
    bool waits = false, of_menu = false;        // of_menu: goes with the race it was chosen for, if that never starts
    float now = 0, last = -1;
    std::array<ai::Brain, match::kMaxCars> brains;
    std::array<Handling, match::kMaxCars> handling{};
    std::array<mutator::WarpPose, match::kMaxCars> grid{};
    std::array<uint8_t, match::kMaxCars> returns{};
    std::array<uint32_t, match::kMaxCars> towed{};
    bool settle = false;                        // the zones were placed by the arena's outline, not by somebody who knows the ground
    std::vector<ai::Vec> settled;               // where they were put
    int cars = 0;
    std::vector<ai::Car> seen;
    std::vector<ai::Obstacle> obstacles;
    std::vector<ai::Zone> zones;
    std::vector<ai::Vec> edge;
    std::vector<std::vector<ai::Vec>> lines;
    std::vector<ai::Route> routes;
    ai::Ground ground;
    uint8_t said = 0;
    bool returning = false, drew = false;
    uint64_t sent_at = 0;
    uint32_t sent = ~0u;
    int goodbye = 0;                            // packets that still tell the guests it is off
    std::vector<match::Happening> diary;        // the last happenings, for match.state
};
State &S() { static State s; return s; }

float rf(uint32_t a) { const uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; }
void wf(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); ee_w32(a, u); }
bool in_ram(uint32_t a, uint32_t n) { return a && !(a & 3) && a <= EE_RAM_SIZE - n; }
bool guest() { return netplay_hooks::chicken_authority && netplay_hooks::chicken_authority() == 0; }
// A lap race has no referee to start it: there the clock runs.
bool green() { return (ee_r32(kReferee) ? ee_r32(kStarted) != 0 : rf(kSimTime) > 0) && !ee_r32(kGateA) && !ee_r32(kGateB); }
int count() { return static_cast<int>(std::min<uint32_t>(netplay_car::slot_count(), static_cast<uint32_t>(kSlots))); }
bool wrecked(uint32_t car) { return ee_r32(car + kWreck) >= 10; }
uint32_t battle() {
    const uint32_t m = ee_r32(kReferee);
    return in_ram(m, battle_layout::kMasterSize) && ee_r32(m) == battle_layout::kMasterVtable ? m : 0;
}

// ---- What the game asks ----
float asks_damage(int by, int victim, float raw) { return S().match.damage(by, victim, raw); }
void tells_hit(int by, int victim, float damage) {
    State &s = S();
    if (guest()) return;
    s.match.hit(by, victim, damage);
    if (by >= 0 && by < s.cars && victim >= 0 && victim < s.cars && by != victim)
        s.brains[static_cast<size_t>(victim)].hit_by(by, std::min(damage * 8, 1.0f), s.now, s.match.car(victim).traits);
}
bool asks_fire(int slot) { return S().match.may_fire(slot); }
bool asks_return(int slot) { return S().returning || !S().match.on() || slot < 0 || slot >= S().cars || !S().match.car(slot).in_field; }
bool asks_over() { return S().match.phase() == match::Phase::Over; }
bool asks_still_in(uint32_t slot) { return S().match.running() && S().match.in(static_cast<int>(slot)); }
std::vector<uint32_t> asks_places() {
    std::vector<uint32_t> r;
    for (const match::Standing p : S().match.ranking()) r.push_back(static_cast<uint32_t>(p.car));
    for (uint32_t i = 0; i < static_cast<uint32_t>(S().cars); ++i) if (std::find(r.begin(), r.end(), i) == r.end()) r.push_back(i);
    return r;
}
void install(bool on) {
    using namespace match_hooks;
    damage = on ? asks_damage : nullptr;
    hit = on ? tells_hit : nullptr;
    may_fire = on ? asks_fire : nullptr;
    may_return = on ? asks_return : nullptr;
    over = on ? asks_over : nullptr;
    still_in = on ? asks_still_in : nullptr;
    places = on ? asks_places : nullptr;
}

// ---- Handling: a car's own numbers, times its permissions ----
void keep_handling(int slot, uint32_t car) {
    Handling &h = S().handling[static_cast<size_t>(slot)];
    const uint32_t body = netplay_car::body_of(car), bodies = ee_r32(kBodies), tunings = ee_r32(kTunings);
    if (h.car == car && h.body == body) return;
    h = {};
    if (!in_ram(body, 0xB0) || body < bodies || (body - bodies) % 0xB0) return;
    const uint32_t tuning = tunings + (body - bodies) / 0xB0 * 0x180;
    if (!in_ram(tuning, 0x180)) return;
    h.car = car; h.body = body; h.tuning = tuning;
    for (uint32_t i = 0; i < h.engine.size(); ++i) h.engine[i] = rf(car + kEngine + i * 4);
    for (uint32_t g = 0; g < h.gears.size(); ++g) for (uint32_t k = 0; k < 4; ++k) h.gears[g][k] = rf(car + kGears + g * 16 + k * 4);
    for (uint32_t i = 0; i < 4; ++i) {
        h.inertia[i] = rf(body + 0x80 + i * 4);
        h.soft[i] = rf(tuning + 0x40 + i * 4);
        h.air[i] = rf(tuning + 0x60 + i * 4);
        h.grip[i] = rf(tuning + 0xA0 + i * 4);
        for (size_t k = 0; k < kSprings.size(); ++k) h.spring[k][i] = rf(tuning + kSprings[k] + i * 4);
    }
}
void set_handling(int slot, float mass, float grip, float speed, float power) {
    const Handling &h = S().handling[static_cast<size_t>(slot)];
    if (!h.car || netplay_car::body_of(h.car) != h.body) return;
    // Longer gears for more speed, with the torque to pull as hard as before in them.
    for (uint32_t i : {0u, 1u, 2u, 3u, 4u, 5u, 9u}) wf(h.car + kEngine + i * 4, h.engine[i] * power * speed);
    const uint32_t gears = std::min<uint32_t>(ee_r32(h.car + kGearCount), static_cast<uint32_t>(h.gears.size()));
    for (uint32_t g = 0; g < gears; ++g) {
        wf(h.car + kGears + g * 16, h.gears[g][0] / speed);
        for (uint32_t k = 1; k < 4; ++k) wf(h.car + kGears + g * 16 + k * 4, h.gears[g][k] * speed);
    }
    for (uint32_t i = 0; i < 4; ++i) {
        wf(h.body + 0x80 + i * 4, h.inertia[i] / mass);
        wf(h.tuning + 0x40 + i * 4, h.soft[i] / mass);
        wf(h.tuning + 0x60 + i * 4, h.air[i] / (speed * speed));
        // friction = load * (g0 + g1 * load), stiffness g2 + g3 * load: a heavier car grips like a light one, per kilogram
        const float of_mass[4] = {1, 1 / mass, mass, 1};
        wf(h.tuning + 0xA0 + i * 4, h.grip[i] * grip * of_mass[i]);
        for (size_t k = 0; k < kSprings.size(); ++k) wf(h.tuning + kSprings[k] + i * 4, h.spring[k][i] * mass);
    }
}
void release() {   // the game's own handling back, when a match stops in a running race
    State &s = S();
    for (int i = 0; i < s.cars; ++i) if (s.handling[static_cast<size_t>(i)].car == netplay_car::car_of_slot(static_cast<uint32_t>(i))) set_handling(i, 1, 1, 1, 1);
    s.handling = {};
}

// ---- The world, as its drivers see it ----
// The ground is asked a few thousand times a step until every place a car can reach is known: a second or two.
void survey() {
    State &s = S();
    if (s.ground.ready()) return;
    constexpr uint32_t kCache = battle_layout::kScratch + 0x500u, kPoint = kCache + 0x10, kNormal = kCache + 0x20, kSurface = kCache + 0x30;
    const EEState saved = g_ee;
    ee_w32(kCache, 0xFFFFFFFFu);
    const bool done = s.ground.survey([](float x, float z, float near_y) {
        wf(kPoint, x); wf(kPoint + 4, near_y + 1); wf(kPoint + 8, z);
        g_ee.r[4].ud[0] = kCache; g_ee.r[5].ud[0] = kPoint; g_ee.r[6].ud[0] = kNormal; g_ee.r[7].ud[0] = kSurface;
        f_00212500();
        return ai::Ground::Probe{g_ee.r[2].uw[0] != 0, rf(kPoint + 4), rf(kNormal + 4)};
    }, 6000);
    g_ee = saved;
    if (done) std::fprintf(stderr, "[match] the drivers know the ground: %zu m2 to drive on\n", s.ground.cells() * 4);
}
void look_at_places() {
    State &s = S();
    s.edge.clear();
    for (const ring_spawn::Point p : ring_spawn::arena()) s.edge.push_back({p.x, p.z});
    s.lines.clear();
    const uint32_t rows = ee_r32(kCourses);
    for (uint32_t i = 0; rows <= 8 && i < rows; ++i) {
        const uint32_t line = ee_r32(kCourseRows + i * 12);
        if (!in_ram(line, 48) || ee_r32(line) != 0x104F128Bu || ee_r32(line + 8) != 60) continue;
        std::vector<ai::Vec> at;
        const uint32_t root = ee_r32(line + 32);
        for (uint32_t node = root, k = 0; k < 4096 && in_ram(node, 60); ++k) {
            at.push_back({rf(node), rf(node + 4)});
            node = ee_r32(node + 20);
            if (node == root) break;
        }
        if (at.size() > 2) s.lines.push_back(std::move(at));
    }
    s.routes.clear();
    for (const auto &l : s.lines) s.routes.push_back({l, true});
}
void look() {
    State &s = S();
    s.seen.assign(static_cast<size_t>(s.cars), {});
    s.obstacles.clear();
    for (int i = 0; i < s.cars; ++i) {
        const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i));
        if (!car) continue;
        ai::Car &c = s.seen[static_cast<size_t>(i)];
        c.at = {rf(car + 0x88), rf(car + 0x90)};
        c.velocity = {rf(car + 0x104), rf(car + 0x10C)};
        c.forward = {rf(car + 0x7C), rf(car + 0x84)};
        if (!std::isfinite(c.at.x + c.at.z + c.velocity.x + c.velocity.z + c.forward.x + c.forward.z)) { c = {}; continue; }
        const match::CarState &m = s.match.car(i);
        const bool wreck = wrecked(car);
        c.role = m.role;
        c.in = s.match.in(i) && !wreck;
        c.targetable = s.match.may_target(match::kNobody, i);
        c.health = std::clamp(1 - rf(car + kDamage), 0.0f, 1.0f);
        if (!c.in) s.obstacles.push_back({c.at, 2.4f});
    }
    // Chickens on their way: the original drivers never look for them (no use of the weapon list in src/decomp/ai_*.cpp).
    const uint32_t weapons = std::min(ee_r32(battle_layout::kWeaponRegistryCount), battle_layout::kMaxCars);
    for (uint32_t i = 0; i < weapons; ++i) {
        const uint32_t weapon = ee_r32(battle_layout::kWeaponRegistry + i * 12 + 8), body = weapon - chicken_weapon::kInterface;
        if (weapon <= chicken_weapon::kInterface || !chicken_weapon::valid(body, 0x228) || ee_r32(weapon) != 0x3F9528u || !ee_r32(body + 0x1F4)) continue;
        const ai::Obstacle chicken{{rf(body + 0x88), rf(body + 0x90)}, 3, {rf(body + 0x104), rf(body + 0x10C)}};
        if (std::isfinite(chicken.at.x + chicken.at.z + chicken.velocity.x + chicken.velocity.z)) s.obstacles.push_back(chicken);
    }
    s.zones.clear();
    for (const match::Zone &z : s.match.rules().zones) s.zones.push_back(z.shape);
}
void show(const std::string &text) { mutator_hooks::queue_banner(text.c_str(), 3000); }
// Hay: a car with a torch lights what it comes near, and so does its chicken. What burns for another reason (a burning
// car, a gas tank) counts as lit by nobody.
void burn_hay() {
    State &s = S();
    if (!s.match.hay()) return;
    track_fire::Thing t;
    if (guest()) {                              // here only what the host says is made to look so
        for (int n = 0; n < s.match.hay(); ++n) if (track_fire::look(n, t)) {
            if (s.match.lit(n)) track_fire::light(n);
            else track_fire::regrow(n);
        }
        return;
    }
    struct Torch { float x, y, z, reach; int car; };
    std::vector<Torch> torches;
    for (int i = 0; i < s.cars; ++i) {
        const float reach = s.match.car(i).can.torch;
        const uint32_t car = reach > 0 && s.match.in(i) ? netplay_car::car_of_slot(static_cast<uint32_t>(i)) : 0;
        if (!car || wrecked(car)) continue;
        torches.push_back({rf(car + 0x88), rf(car + 0x8C), rf(car + 0x90), reach, i});
        if (const uint32_t weapon = chicken_weapon::interface_for(static_cast<uint32_t>(i))) {
            const uint32_t body = weapon - chicken_weapon::kInterface;
            if (ee_r32(body + 0x1F4)) torches.push_back({rf(body + 0x88), rf(body + 0x8C), rf(body + 0x90), std::max(reach, 3.0f), i});
        }
    }
    for (int n = 0; n < s.match.hay(); ++n) {
        if (!track_fire::look(n, t)) continue;
        if (s.match.lit(n)) continue;
        if (t.state == track_fire::State::Burnt) { track_fire::regrow(n); continue; }
        if (t.state == track_fire::State::Burning) { s.match.light(n, match::kNobody); continue; }
        const Torch *nearest = nullptr;
        float best = 0;
        for (const Torch &o : torches) {
            const float d = std::hypot(o.x - t.x, o.z - t.z);
            if (d <= o.reach && std::fabs(o.y - t.y) < 5 && (!nearest || d < best)) nearest = &o, best = d;
        }
        if (nearest && s.match.running() && track_fire::light(n)) s.match.light(n, nearest->car);
    }
}

void begin(match::Rules rules, const match::Plot &plot, std::vector<uint8_t> roles, uint32_t seed) {
    State &s = S();
    s.cars = count();
    s.last = -1;
    look_at_places();
    s.plot = plot;
    s.settle = rules.arena_units;
    s.settled.clear();
    for (int i = 0; i < s.cars; ++i) s.towed[static_cast<size_t>(i)] = netplay_towed::towed_by(netplay_car::car_of_slot(static_cast<uint32_t>(i)));
    if (rules.arena_units) {                    // without an outline: the field the cars start on, and room around it
        std::vector<ai::Vec> field = s.edge;
        if (field.empty()) for (int i = 0; i < s.cars; ++i) if (const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i))) field.push_back({rf(car + 0x88), rf(car + 0x90)});
        float x0 = 1e9f, x1 = -1e9f, z0 = 1e9f, z1 = -1e9f;
        for (const ai::Vec p : field) x0 = std::min(x0, p.x), x1 = std::max(x1, p.x), z0 = std::min(z0, p.z), z1 = std::max(z1, p.z);
        if (!field.empty()) s.plot.fit(rules, {(x0 + x1) / 2, (z0 + z1) / 2, std::max((x1 - x0) / 2, 30.0f), std::max((z1 - z0) / 2, 30.0f)});
    }
    s.plot.start(seed);
    // The deal: one starting place after the other.
    if (!rules.deal.empty()) for (size_t i = 0; i < roles.size(); ++i) if (roles[i] == kDealt) roles[i] = rules.deal[i % rules.deal.size()];
    std::vector<uint8_t> field(roles.begin(), roles.begin() + std::min<long>(static_cast<long>(roles.size()), s.cars));
    if (rules.people != match::kSame) for (int i = 0; i < static_cast<int>(field.size()); ++i)
        if (field[static_cast<size_t>(i)] != match::kSame && netplay_car::is_human(netplay_car::car_of_slot(static_cast<uint32_t>(i)))) field[static_cast<size_t>(i)] = rules.people;
    s.match.start(rules, field, seed);
    s.match.hay(track_fire::count());
    if (rules.per_lit > 0 && !s.match.hay()) show("There is no hay on this track. Try Mankato or Gilroy.");
    for (int i = 0; i < s.cars; ++i) {
        s.brains[static_cast<size_t>(i)].reset(seed * 31u + static_cast<uint32_t>(i) + 1);
        if (const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i)))
            s.grid[static_cast<size_t>(i)] = mutator::make_yaw_pose(rf(car + 0x88), rf(car + 0x8C), rf(car + 0x90), std::atan2(rf(car + 0x7C), rf(car + 0x84)));
    }
    std::vector<ai::Ground::Seed> stand;
    for (int i = 0; i < s.cars; ++i) if (const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i))) stand.push_back({{rf(car + 0x88), rf(car + 0x90)}, rf(car + 0x8C)});
    s.ground.begin(stand);
    install(true);
    std::fprintf(stderr, "[match] \"%s\": %d cars, %zu roles, %zu zones\n", rules.name.c_str(), s.cars, rules.roles.size(), rules.zones.size());
}

// Back into the world, at the starting place that is furthest from everybody.
void put_back(int slot) {
    State &s = S();
    if (slot < 0 || slot >= s.cars) return;
    if (const uint32_t m = battle(); m && !guest()) {
        const EEState saved = g_ee;
        s.returning = true;
        g_ee.r[4].ud[0] = m; g_ee.r[5].ud[0] = static_cast<uint32_t>(slot);
        f_001675C0();
        s.returning = false;
        g_ee = saved;
        return;
    }
    std::vector<ring_spawn::Point> places, cars;
    std::vector<int> whose;
    for (int k = 0; k < s.cars; ++k) {
        const float *p = s.grid[static_cast<size_t>(k)].pose;
        if (p[9] != 0 || p[10] != 0 || p[11] != 0) places.push_back({p[9], p[11]}), whose.push_back(k);
        const uint32_t car = k == slot ? 0 : netplay_car::car_of_slot(static_cast<uint32_t>(k));
        if (car) cars.push_back({rf(car + 0x88), rf(car + 0x90)});
    }
    const int best = ring_spawn::roomiest(places, cars).place;
    if (best >= 0) mutator::warp_slot(static_cast<uint32_t>(slot), s.grid[static_cast<size_t>(whose[static_cast<size_t>(best)])], true);
}

void draw() {   // the clock, the name and the zones, by the overlay that shows them for the party modes
    State &s = S();
    if (mutator_hooks::active) return;
    const bool on = s.match.on();
    if (!on && !s.drew) return;
    s.drew = on;
    // The ground's height is asked of the game, which may draw a frame meanwhile and take hud_mutex on this very thread.
    // So the zones are made before the lock.
    std::vector<mutator::ActiveTriggerState> zones;
    uint16_t id = 0;
    if (on) for (const match::Zone &z : s.match.rules().zones) {
        ++id;
        if (!z.on || !z.shown) continue;
        mutator::ActiveTriggerState t;
        t.id = id;
        t.kind = z.shape.half_z > 0 ? mutator::TriggerKind::OBB : mutator::TriggerKind::Cylinder;
        t.center[0] = z.shape.at.x; t.center[2] = z.shape.at.z;
        if (mutator_hooks::ground_snap_y) mutator_hooks::ground_snap_y(t.center[0], t.center[2], t.center[1]);
        t.radius = z.shape.radius; t.extents[0] = z.shape.radius; t.extents[2] = z.shape.half_z > 0 ? z.shape.half_z : z.shape.radius;
        t.yaw_rad = z.shape.yaw;
        zones.push_back(t);
    }
    std::string title = s.match.rules().name;
    if (s.match.hay() && s.match.lit_now()) title += "  " + std::to_string(s.match.lit_now()) + " burning";
    std::lock_guard<std::mutex> lock(mutator_hooks::hud_mutex);
    auto &hud = mutator_hooks::hud;
    hud.visible = on;
    hud.gametype_name = std::move(title);
    hud.remaining_sec = std::max(s.match.left(), 0.0f);
    mutator_hooks::active_triggers.assign(zones.begin(), zones.end());
}
void stop() {
    State &s = S();
    if (!s.match.on() && !s.waits) return;
    release();
    s.match.stop();
    s.waits = false;
    s.goodbye = 10;
    install(false);
    draw();
}
}  // namespace

const match::Match &match() { return S().match; }

static void reset() {
    State &s = S();
    const bool waits = s.waits;             // a match asked for before the race is loaded stays asked for
    s.match = {};                           // the numbering of its pages too: the next host starts from its own
    install(false);
    s.handling = {};
    s.ground.clear();
    s.cars = 0;
    s.last = -1;
    s.waits = waits;
    ring_spawn::forget_arena();
    if (s.drew) draw();
}

static void tick() {
    State &s = S();
    if (guest()) s.waits = false;           // asked for before this game became somebody's guest
    if (!s.match.on() && !s.waits) return;
    if (s.waits && !guest() && green() && count() > 0) { s.waits = false; begin(s.waiting, s.waiting_plot, s.waiting_roles, s.waiting_seed); }
    if (!s.match.on()) return;
    s.now = rf(kSimTime);
    const float dt = s.last < 0 || s.now < s.last ? 0 : s.now - s.last;
    s.last = s.now;
    s.cars = std::min(s.cars, count());
    if (!guest()) {
        std::array<match::CarNow, match::kMaxCars> cars{};
        for (int i = 0; i < s.cars; ++i) {
            const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i));
            if (!car) continue;
            // Zones that hurt; in small bites, so that the last one wrecks the car the way a crash does.
            if (const float hurts = s.match.zone_hurts(i) * dt; hurts > 0 && !wrecked(car)) {
                const float d = rf(car + kDamage) + hurts;
                wf(car + kDamage, std::min(d, 1.0f));
                if (d >= 1) {
                    const EEState saved = g_ee;
                    g_ee.r[4].ud[0] = car; g_ee.r[5].sd[0] = -1;
                    car_wreck_now();
                    g_ee = saved;
                }
            }
            match::CarNow &now = cars[static_cast<size_t>(i)];
            now = {{rf(car + 0x88), rf(car + 0x90)}, true, wrecked(car)};
            // The race: driver +0x40 the lap it is on, +0x44 its place, +0x34 its race is over.
            const uint32_t driver = ee_r32(battle_layout::kDriverTable + 4 * static_cast<uint32_t>(i)), laps = ee_r32(0x0048501C);
            if (!laps || !in_ram(driver, 0x48) || ee_r32(driver + 4) != car) continue;
            const int lap = static_cast<int>(ee_r32(driver + 0x40));
            now.lap = static_cast<uint16_t>(std::clamp(lap - 1, 0, static_cast<int>(std::min(laps, 999u))));
            now.on_track = static_cast<uint16_t>(std::clamp(static_cast<int>(ee_r32(driver + 0x44)), 0, match::kMaxCars));
            now.finished = !now.wrecked && ee_r32(driver + 0x34) && lap >= static_cast<int>(laps);
            if (const uint32_t towed = s.towed[static_cast<size_t>(i)]; towed && in_ram(towed, 0x1C68)) now.trailer_lost = ee_r32(towed + 0x1C64) != 0;
        }
        s.match.step(dt, std::span(cars).first(static_cast<size_t>(s.cars)));
        for (const int16_t car : s.match.respawns()) put_back(car);
        std::vector<match::Happening> news = s.match.take();
        s.plot.step(s.match, news);             // what it does is news of the next step
        // An outline knows nothing of the pond in the middle: a zone goes to the nearest ground with room for a few cars.
        if (s.settle && s.ground.ready()) {
            const auto &zones = s.match.rules().zones;
            s.settled.resize(zones.size(), {1e9f, 1e9f});
            for (size_t k = 0; k < zones.size(); ++k) {
                const ai::Vec at = zones[k].shape.at;
                if (at.x == s.settled[k].x && at.z == s.settled[k].z) continue;
                const ai::Vec to = s.settled[k] = s.ground.open_near(at, std::min(8.0f, zones[k].shape.radius / 2), 200);
                if (to.x != at.x || to.z != at.z) s.match.edit().zones[k].shape.at = to;
            }
        }
        for (const std::string &t : s.plot.take_troubles()) std::fprintf(stderr, "[match] left out: %s\n", t.c_str());
        for (match::Happening &h : news) {
            std::fprintf(stderr, "[match] %.1f %s car %d other %d %s\n", s.match.clock(), match::name(h.what), h.car, h.other, h.text.c_str());
            if (s.diary.size() >= 200) s.diary.erase(s.diary.begin(), s.diary.begin() + 100);
            s.diary.push_back(std::move(h));
        }
    } else {
        for (int i = 0; i < s.cars; ++i) {
            const uint8_t r = s.match.car(i).returns;
            const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i));
            if (r != s.returns[static_cast<size_t>(i)] && car && !netplay_car::is_puppet(car) && !battle()) put_back(i);
            s.returns[static_cast<size_t>(i)] = r;
        }
    }
    uint8_t said = 0;
    if (const std::string &text = s.match.text(said); said != s.said) { s.said = said; show(text); }
    for (int i = 0; i < s.cars; ++i) {
        const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i));
        if (!car || !s.match.car(i).in_field) continue;
        const match::Permissions &p = s.match.car(i).can;
        keep_handling(i, car);
        set_handling(i, p.mass, p.grip, p.speed, p.power);
    }
    burn_hay();
    if (!guest()) survey();
    look();
    draw();
}

static void driven(uint32_t car, bool computer) {
    State &s = S();
    if (!s.match.on() || !in_ram(car, 0x1C34)) return;
    const int slot = static_cast<int>(ee_r32(car + 0x1DC));
    if (slot < 0 || slot >= s.cars || slot >= static_cast<int>(s.seen.size()) || netplay_car::car_of_slot(static_cast<uint32_t>(slot)) != car) return;
    const match::CarState &m = s.match.car(slot);
    if (!m.in_field) return;
    if (computer && !guest() && m.wants.want != ai::Want::Native) {
        if (!s.match.running() || !s.match.in(slot) || wrecked(car)) {
            battle_driver_controls(car, 0, 0, 1, 0, -10);
        } else {
            // This driver may only aim at whom the rules let it hit.
            std::array<bool, match::kMaxCars> keep{};
            for (int i = 0; i < s.cars; ++i) { auto &c = s.seen[static_cast<size_t>(i)]; keep[static_cast<size_t>(i)] = c.targetable; c.targetable = s.match.may_target(slot, i); }
            const ai::World world{s.now, s.seen, s.obstacles, s.zones, s.routes, s.edge, &s.ground};
            const ai::Controls c = s.brains[static_cast<size_t>(slot)].think(slot, world, m.wants, m.traits);
            for (int i = 0; i < s.cars; ++i) s.seen[static_cast<size_t>(i)].targetable = keep[static_cast<size_t>(i)];
            // The brain's right is (fz, -fx); the game steers to its own right vector.
            const float same = rf(car + 0x64) * rf(car + 0x84) - rf(car + 0x6C) * rf(car + 0x7C) >= 0 ? 1.0f : -1.0f;
            battle_driver_controls(car, c.steer * same, c.gas, c.brake, c.handbrake, c.reverse ? -1 : -10);
            if (c.fire && s.match.may_fire(slot)) battle_driver_fire(static_cast<uint32_t>(slot), car);
        }
    }
}

std::vector<netplay::Writer> due(uint64_t now_us) {
    State &s = S();
    if (!s.match.on() && !s.goodbye) return {};
    const uint64_t since = now_us - s.sent_at;
    if (since < 200000 || (s.match.on() && s.match.revision() == s.sent && since < 1000000)) return {};
    s.sent_at = now_us;
    s.sent = s.match.revision();
    std::vector<netplay::Writer> pages = s.match.write();
    if (!s.match.on()) { --s.goodbye; pages.resize(1); }
    return pages;
}
bool receive(netplay::Reader &r) {
    State &s = S();
    const bool was = s.match.on();
    if (!s.match.read(r)) return false;
    if (s.match.on() && !was) {
        s.cars = count();
        s.last = -1;
        for (int i = 0; i < s.cars; ++i) {
            s.returns[static_cast<size_t>(i)] = s.match.car(i).returns;
            if (const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i)))
                s.grid[static_cast<size_t>(i)] = mutator::make_yaw_pose(rf(car + 0x88), rf(car + 0x8C), rf(car + 0x90), std::atan2(rf(car + 0x7C), rf(car + 0x84)));
        }
        install(true);
    } else if (!s.match.on() && was) {
        release();
        install(false);
        draw();
    }
    return true;
}

namespace {
void start(const match::Rules &rules, const match::Plot &plot, std::vector<uint8_t> roles, uint32_t seed, bool of_menu) {
    State &s = S();
    stop();
    s.diary.clear();
    s.of_menu = of_menu;
    if (!of_menu && green() && count() > 0) begin(rules, plot, std::move(roles), seed);
    else { s.waiting = rules; s.waiting_plot = plot; s.waiting_roles = std::move(roles); s.waiting_seed = seed; s.waits = true; }
}
Json answer(Json request, bool of_menu = false) {
    State &s = S();
    const std::string cmd = request.value("cmd", "");
    const auto wrong = [](const std::string &why) { return Json{{"ok", false}, {"error", why}}; };
    if (cmd == "match.fire") {                  // what can burn here; "light": its number
        if (request.contains("light")) track_fire::light(request["light"].get<int>());
        Json all = Json::array();
        track_fire::Thing t;
        for (int i = 0; i < track_fire::count(); ++i) if (track_fire::look(i, t)) all.push_back({t.x, t.y, t.z, static_cast<int>(t.state)});
        return {{"ok", true}, {"things", all}};
    }
    if (cmd == "match.state") {
        Json r = match::describe(s.match);
        r["ok"] = true;
        r["waits"] = s.waits;
        r["guest"] = guest();
        Json diary = Json::array();
        for (size_t i = s.diary.size() > 40 ? s.diary.size() - 40 : 0; i < s.diary.size(); ++i) diary.push_back({match::name(s.diary[i].what), s.diary[i].car, s.diary[i].other, s.diary[i].text});
        r["diary"] = std::move(diary);
        return r;
    }
    if (guest() && !of_menu) return wrong("the host decides");
    std::string why;
    if (cmd == "match.start") {
        if (mutator_hooks::active) return wrong("a party mode is running");
        match::Rules rules;
        if (request.contains("event")) {
            const match_events::Event *e = match_events::find(request["event"].get<std::string>());
            if (!e) return wrong("there is no event " + request["event"].dump());
            request["rules"] = Json::parse(e->rules);
        }
        if (!request.contains("rules")) return wrong("which rules?");
        match::Plot plot;
        if (!match::read_rules(request["rules"], rules, why) || !plot.read(request["rules"], why)) return wrong(why);
        std::vector<uint8_t> roles(static_cast<size_t>(kSlots), rules.deal.empty() ? 0 : kDealt);
        if (request.contains("cars")) {
            if (!request["cars"].is_object()) return wrong("cars has to be an object");
            const auto role = [&](const Json &name, uint8_t &out) {
                if (name.is_null()) { out = match::kSame; return true; }        // not in the match
                for (size_t i = 0; i < rules.roles.size(); ++i) if (name.is_string() && name.get<std::string>() == rules.roles[i].name) { out = static_cast<uint8_t>(i); return true; }
                why = "there is no role " + name.dump();
                return false;
            };
            if (uint8_t r = 0; request["cars"].contains("all")) { if (!role(request["cars"]["all"], r)) return wrong(why); std::fill(roles.begin(), roles.end(), r); }
            for (const auto &[key, value] : request["cars"].items()) {
                if (key == "all") continue;
                char *end = nullptr;
                const long slot = std::strtol(key.c_str(), &end, 10);
                if (key.empty() || *end || slot < 0 || slot >= kSlots) return wrong("\"" + key + "\" is no car");
                if (!role(value, roles[static_cast<size_t>(slot)])) return wrong(why);
            }
        }
        const uint32_t seed = request.value("seed", 1u);
        start(rules, plot, std::move(roles), seed, of_menu);
        return {{"ok", true}, {"waits", s.waits}};
    }
    if (cmd == "match.do") {
        if (!request.contains("do")) return wrong("do what?");
        return match::carry_out(s.match, request["do"], why) ? Json{{"ok", true}} : wrong(why);
    }
    if (cmd == "match.stop") { stop(); return {{"ok", true}}; }
    if (cmd == "match.retail") {
        const match::Rules r = match::retail(events::running());
        Json roles = Json::array();
        for (const match::Role &o : r.roles) roles.push_back({{"name", o.name}, {"side", o.can.side}, {"lives", o.can.lives}, {"must_win", o.can.must_win}});
        return {{"ok", true}, {"name", r.name}, {"time_limit", r.time_limit}, {"score_target", r.score_target}, {"endings", r.endings}, {"roles", roles}};
    }
    return wrong("no such command");
}
}  // namespace
std::string command(const std::string &request) {
    const Json j = Json::parse(request, nullptr, false);
    Json r{{"ok", false}, {"error", "not a JSON object"}};
    try { if (j.is_object()) r = answer(j); }
    catch (const Json::exception &e) { r["error"] = e.what(); }      // a word of the wrong kind
    return r.dump(-1, ' ', false, Json::error_handler_t::replace);   // a name from the net may be anything
}
bool start_event(std::string_view name) {
    State &s = S();
    if (name.empty()) { if (s.of_menu) s.waits = s.of_menu = false; return true; }
    const Json r = !match_events::find(name) ? Json{{"error", "there is no such event"}} : answer(Json{{"cmd", "match.start"}, {"event", name}, {"seed", static_cast<uint32_t>(platform_time_us()) | 1}}, true);
    if (!r.value("ok", false)) std::fprintf(stderr, "[match] \"%.*s\" does not start: %s\n", static_cast<int>(name.size()), name.data(), r.value("error", "").c_str());
    return r.value("ok", false);
}
[[maybe_unused]] static const bool installed = [] {
    match_hooks::step = tick;
    match_hooks::driven = driven;
    match_hooks::new_world = reset;
    return true;
}();
}  // namespace match_control
