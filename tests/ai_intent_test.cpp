// AI orders and characters, driven in a small car simulation over many seeds. Every claim is paired with the case that
// must fail it: the same drivers without the order, or with the opposite character.
#include "ai_intent.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <future>
#include <random>
#include <vector>

using namespace ai;
namespace {
std::atomic<int> g_bad = 0;
#define CHECK(ok, ...) do { if (!(ok) && g_bad++ < 30) std::printf("FAIL line %d: %s  ", __LINE__, #ok), std::printf(__VA_ARGS__), std::printf("\n"); } while (0)

struct Body { float heading = 0, speed = 0; int hits_given = 0, hits_taken = 0, wall = 0, object = 0; float inside = 0; };
struct Sim {
    std::vector<Car> cars;
    std::vector<Body> bodies;
    std::vector<Intent> orders;
    std::vector<Traits> traits;
    std::vector<Brain> brains;
    std::vector<Obstacle> objects;
    std::vector<Zone> zones;
    std::vector<Vec> edge, line;
    std::vector<Route> routes;
    float now = 1;
    std::array<std::array<float, 32>, 32> met{};   // one collision is one hit, however many frames it lasts
    std::mt19937 rng;

    explicit Sim(uint32_t seed, float arena = 60) : rng(seed) {
        for (int i = 0; i < 24; ++i) edge.push_back({arena * std::cos(i * 0.2617994f), arena * std::sin(i * 0.2617994f)});
    }
    float between(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); }
    int add(Vec at, float heading, Intent order, Traits t, uint8_t role = 0) {
        Car c;
        c.at = at; c.forward = {std::sin(heading), std::cos(heading)}; c.role = role; c.in = true;
        cars.push_back(c); bodies.push_back({}); bodies.back().heading = heading;
        orders.push_back(order); traits.push_back(t); brains.emplace_back(); brains.back().reset(rng());
        return static_cast<int>(cars.size()) - 1;
    }
    int scatter(Intent order, Traits t, uint8_t role = 0, float reach = 45) {
        for (int tries = 0;; ++tries) {
            const Vec at{between(-reach, reach), between(-reach, reach)};
            if (std::hypot(at.x, at.z) > reach) continue;
            bool free = true;
            for (const Car &c : cars) free &= std::hypot(c.at.x - at.x, c.at.z - at.z) > 6;
            for (const Obstacle &o : objects) free &= std::hypot(o.at.x - at.x, o.at.z - at.z) > o.radius + 5;
            if (free || tries > 500) return add(at, between(-3.1f, 3.1f), order, t, role);
        }
    }
    World world() const { return {now, cars, objects, zones, routes, edge}; }
    void step(float dt = 1.0f / 60) {
        std::vector<Controls> c(cars.size());
        for (size_t i = 0; i < cars.size(); ++i) c[i] = brains[i].think(static_cast<int>(i), world(), orders[i], traits[i]);
        for (size_t i = 0; i < cars.size(); ++i) {
            if (!cars[i].in) continue;
            Body &b = bodies[i];
            const float v = std::fabs(b.speed), turn = c[i].steer * std::min(v / 9, 13 / std::max(v, 1.0f));
            b.heading += turn * dt * (b.speed < 0 ? -1.0f : 1.0f);
            if (c[i].reverse) b.speed = std::max(b.speed - 7 * dt, -7.0f);
            else b.speed += (c[i].gas * 8 * (1 - v / 42)) * dt;
            b.speed -= std::clamp(b.speed, -(c[i].brake * 14 + 0.6f) * dt, (c[i].brake * 14 + 0.6f) * dt);
            cars[i].forward = {std::sin(b.heading), std::cos(b.heading)};
            cars[i].velocity = {cars[i].forward.x * b.speed, cars[i].forward.z * b.speed};
            cars[i].at.x += cars[i].velocity.x * dt; cars[i].at.z += cars[i].velocity.z * dt;
        }
        const auto block = [&](size_t i, float nx, float nz, int &count) {   // hit something solid; n points away from it
            Body &b = bodies[i];
            const float into = -(cars[i].velocity.x * nx + cars[i].velocity.z * nz);
            if (into > 3) ++count;
            if (into > 0) b.speed *= 0.2f;
        };
        for (size_t i = 0; i < cars.size(); ++i) {
            if (!cars[i].in) continue;
            for (const Obstacle &o : objects) {
                const float dx = cars[i].at.x - o.at.x, dz = cars[i].at.z - o.at.z, d = std::max(std::hypot(dx, dz), 0.01f), gap = d - o.radius - 1.3f;
                if (gap < 0) cars[i].at.x -= dx / d * gap, cars[i].at.z -= dz / d * gap, block(i, dx / d, dz / d, bodies[i].object);
            }
            const float r = std::hypot(cars[i].at.x, cars[i].at.z), limit = edge.empty() ? 1e9f : edge[0].x - 1.5f;
            if (r > limit) { cars[i].at.x *= limit / r; cars[i].at.z *= limit / r; block(i, -cars[i].at.x / limit, -cars[i].at.z / limit, bodies[i].wall); }
            for (size_t k = i + 1; k < cars.size(); ++k) {
                if (!cars[k].in) continue;
                const float dx = cars[k].at.x - cars[i].at.x, dz = cars[k].at.z - cars[i].at.z, d = std::max(std::hypot(dx, dz), 0.01f);
                if (d > 3.2f) continue;
                const float nx = dx / d, nz = dz / d, a = cars[i].velocity.x * nx + cars[i].velocity.z * nz, e = -(cars[k].velocity.x * nx + cars[k].velocity.z * nz);
                const float push = (3.2f - d) / 2;
                cars[i].at.x -= nx * push; cars[i].at.z -= nz * push; cars[k].at.x += nx * push; cars[k].at.z += nz * push;
                if (a + e > 4 && i < 32 && k < 32 && now - met[i][k] > 0.5f) {
                    met[i][k] = now;
                    const size_t by = a > e ? i : k, to = a > e ? k : i;
                    ++bodies[by].hits_given; ++bodies[to].hits_taken;
                    brains[to].hit_by(static_cast<int>(by), (a + e) / 15, now, traits[to]);
                }
                if (a > 0) bodies[i].speed *= 0.5f;
                if (e > 0) bodies[k].speed *= 0.5f;
            }
        }
        now += dt;
    }
    template <class Each> void run(float seconds, Each &&each) { for (int s = 0; s < seconds * 60; ++s) { step(); each(); } }
    void run(float seconds) { run(seconds, [] {}); }
    float range(int a, int b) const { return std::hypot(cars[a].at.x - cars[b].at.x, cars[a].at.z - cars[b].at.z); }
};
Intent zone_order(Want w, uint8_t zone = 0, uint32_t roles = 0) { Intent i; i.want = w; i.zone = zone; i.roles = roles; return i; }
Intent role_order(Want w, uint32_t roles) { Intent i; i.want = w; i.roles = roles; return i; }
Intent car_order(Want w, int car) { Intent i; i.want = w; i.car = static_cast<int16_t>(car); return i; }

constexpr int kSeeds = 20;

// Four cars hold a zone while two others wander: they stay in. Without the order the same cars do not.
void stays_in_zone() {
    for (bool box : {false, true}) {
        double held = 0, control = 0;
        float worst = 1;
        for (uint32_t seed = 1; seed <= kSeeds; ++seed)
            for (bool ordered : {true, false}) {
                Sim s(seed);
                s.zones.push_back(box ? Zone{{10, -8}, 13, 20, 0.6f} : Zone{{-12, 9}, 16, 0, 0});
                for (int i = 0; i < 4; ++i) s.scatter(ordered ? zone_order(Want::StayInZone) : role_order(Want::SurvivePassive, 0), roll(seed, i));
                for (int i = 0; i < 2; ++i) s.scatter(role_order(Want::SurvivePassive, 0), kOrdinary);
                s.run(12);   // time to get there
                float in = 0, most = 0;
                std::array<float, 4> each{};
                s.run(30, [&] { for (int i = 0; i < 4; ++i) { each[i] += s.zones[0].holds(s.cars[i].at); most += 1; } });
                for (float e : each) in += e;
                (ordered ? held : control) += in / most;
                if (ordered) for (float e : each) worst = std::min(worst, e / (30 * 60));
            }
        CHECK(held / kSeeds > 0.97, "stay_in_zone held %.3f (%s)", held / kSeeds, box ? "box" : "round");
        CHECK(worst > 0.80f, "one car held only %.3f", worst);
        CHECK(control / kSeeds < 0.5, "cars without the order were inside %.3f of the time", control / kSeeds);
        std::printf("stay_in_zone (%s): %.1f%% inside, worst car %.1f%%; without the order %.1f%%\n", box ? "box" : "round", 100 * held / kSeeds, 100 * worst, 100 * control / kSeeds);
    }
}
// Pushed out, it comes straight back.
void comes_back() {
    int back = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed) {
        Sim s(seed);
        s.zones.push_back({{0, 0}, 15, 0, 0});
        s.add({0, 5}, 0, zone_order(Want::StayInZone), roll(seed, 0));
        s.run(5);
        s.cars[0].at = {s.between(-1, 1) > 0 ? 42.0f : -42.0f, s.between(-20, 20)};
        s.bodies[0].heading = s.between(-3, 3);
        s.run(12);
        back += s.zones[0].holds(s.cars[0].at);
    }
    CHECK(back == kSeeds, "%d of %d came back", back, kSeeds);
}
void seeks_zone() {
    int there = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed) {
        Sim s(seed);
        s.zones.push_back({{s.between(-35, 35), s.between(-35, 35)}, 8, 0, 0});
        s.scatter(zone_order(Want::SeekZone), kOrdinary);
        s.run(20);
        there += s.zones[0].holds(s.cars[0].at) && std::fabs(s.bodies[0].speed) < 1;
        Sim none(seed);   // no such zone: stand still, do not wander off
        none.scatter(zone_order(Want::SeekZone, 3), kOrdinary);
        const Vec was = none.cars[0].at;
        none.run(3);
        CHECK(std::hypot(none.cars[0].at.x - was.x, none.cars[0].at.z - was.z) < 0.5f, "a missing zone moved the car");
    }
    CHECK(there >= kSeeds - 1, "%d of %d stand in the zone", there, kSeeds);
}
// One hunter, six unarmed cars that only run. Against the same six told to do nothing special they are caught far less.
void flees_role() {
    double ran = 0, stayed = 0, near_ran = 0, near_stayed = 0, caught = 0, sitting = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed)
        for (bool ordered : {true, false}) {
            Sim s(seed);
            s.zones.push_back({{0, 0}, 30, 0, 0});
            for (int i = 0; i < 6; ++i) s.scatter(ordered ? role_order(Want::FleeRole, 1u << 2) : zone_order(Want::SeekZone), kSurvivor, 1);
            s.add({0, 0}, 0, role_order(Want::HuntRole, 1u << 1), kHunter, 2);
            double sum = 0; int n = 0;
            s.run(40, [&] { for (int i = 0; i < 6; ++i) sum += s.range(i, 6), ++n; });
            int hits = 0;
            for (int i = 0; i < 6; ++i) { hits += s.bodies[i].hits_taken; if (ordered) CHECK(!s.brains[i].think(i, s.world(), s.orders[i], s.traits[i]).fire, "a fleeing car fired"); }
            (ordered ? ran : stayed) += hits;
            (ordered ? caught : sitting) += s.bodies[6].hits_given;
            (ordered ? near_ran : near_stayed) += sum / n;
        }
    std::printf("flee_from_role: %.1f hits per match, %.0f m away; not fleeing %.1f hits, %.0f m\n", ran / kSeeds, near_ran / kSeeds, stayed / kSeeds, near_stayed / kSeeds);
    std::printf("  of those by the hunter: %.1f fleeing, %.1f not\n", caught / kSeeds, sitting / kSeeds);
    CHECK(caught * 4 < sitting, "the hunter caught %.1f, without fleeing %.1f", caught / kSeeds, sitting / kSeeds);
    CHECK(ran * 2 < stayed, "fleeing %.1f, not fleeing %.1f", ran / kSeeds, stayed / kSeeds);
}
// The hunted role is the only one attacked, and an untargetable car never is.
void hunts() {
    int right = 0, wrong = 0, idle = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed) {
        Sim s(seed);
        s.zones.push_back({{0, 0}, 25, 0, 0});
        for (int i = 0; i < 3; ++i) s.scatter(zone_order(Want::StayInZone), kOrdinary, 1);
        for (int i = 0; i < 3; ++i) s.scatter(zone_order(Want::StayInZone), kOrdinary, 3);
        s.scatter(role_order(Want::HuntRole, 1u << 1), kHunter, 2);
        s.cars[0].targetable = false;
        s.run(30, [&] { const int t = s.brains[6].target(); if (t >= 1 && t <= 2) ++right; else if (t == kNobody) ++idle; else ++wrong; });
        CHECK(s.bodies[6].hits_given > 0, "seed %u: the hunter never hit anybody", seed);
        // One named car.
        Sim one(seed);
        for (int i = 0; i < 4; ++i) one.scatter(role_order(Want::SurvivePassive, 0), kRookie, 1);
        one.scatter(car_order(Want::HuntCar, 2), kHunter, 2);
        one.run(10, [&] { CHECK(one.brains[4].target() == 2, "after car %d", one.brains[4].target()); });
        one.cars[2].in = false;   // wrecked: nothing left to hunt, so it stops
        one.run(4);
        CHECK(one.brains[4].target() == kNobody && std::fabs(one.bodies[4].speed) < 1, "still going after a wreck");
    }
    CHECK(wrong == 0, "%d moments on a car of another role or one that cannot be targeted", wrong);
    CHECK(right > idle * 20, "%d on target, %d idle", right, idle);
}
void defends_zone() {
    double with = 0, without = 0;
    float strayed = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed)
        for (bool ordered : {true, false}) {
            Sim s(seed);
            s.zones.push_back({{0, 0}, 14, 0, 0});
            for (int i = 0; i < 2; ++i) s.scatter(ordered ? zone_order(Want::DefendZone, 0, 1u << 2) : role_order(Want::SurvivePassive, 0), kHunter, 1);
            for (int i = 0; i < 2; ++i) s.scatter(zone_order(Want::StayInZone), kOrdinary, 2);
            s.run(10);
            s.run(30, [&] { if (ordered) for (int i = 0; i < 2; ++i) strayed = std::max(strayed, std::hypot(s.cars[i].at.x, s.cars[i].at.z)); });
            (ordered ? with : without) += s.bodies[2].hits_taken + s.bodies[3].hits_taken;
        }
    std::printf("defend_zone: intruders hit %.1f times a match, %.1f undefended; furthest from the zone %.0f m\n", with / kSeeds, without / kSeeds, strayed);
    CHECK(with > 3 * without + kSeeds, "defended %.1f, undefended %.1f", with / kSeeds, without / kSeeds);
    CHECK(strayed < 14 + 25, "a defender strayed %.0f m", strayed);
}
void escorts() {
    double near = 0, far = 0;
    int n = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed)
        for (bool ordered : {true, false}) {
            Sim s(seed);
            for (int i = 0; i < 16; ++i) s.line.push_back({38 * std::cos(i * 0.392699f), 26 * std::sin(i * 0.392699f)});
            s.routes.push_back({s.line, true});
            Intent lap; lap.want = Want::FollowRoute; lap.speed = 13;
            s.add({38, 0}, 0, lap, kOrdinary, 1);
            s.scatter(ordered ? car_order(Want::EscortCar, 0) : role_order(Want::SurvivePassive, 0), kOrdinary, 1);
            s.run(10);
            s.run(20, [&] { (ordered ? near : far) += s.range(0, 1); n += ordered; });
        }
    std::printf("escort_car: %.0f m from its ward, %.0f m without the order\n", near / n, far / n);
    CHECK(near / n < 14 && far / n > 25, "escort %.1f m, other %.1f m", near / n, far / n);
}
void follows_route() {
    for (uint32_t seed = 1; seed <= kSeeds; ++seed) {
        Sim s(seed);
        for (int i = 0; i < 20; ++i) s.line.push_back({44 * std::cos(i * 0.314159f), 30 * std::sin(i * 0.314159f)});
        s.routes.push_back({s.line, true});
        Intent lap; lap.want = Want::FollowRoute; lap.speed = 16;
        s.add({44, 0}, 0, lap, roll(seed, 1));
        float turned = 0, last = 0, off = 0;
        s.run(45, [&] {
            const float a = std::atan2(s.cars[0].at.z / 30, s.cars[0].at.x / 44);
            turned += std::remainder(a - last, 6.2831853f); last = a;
            off = std::max(off, std::fabs(std::hypot(s.cars[0].at.x / 44, s.cars[0].at.z / 30) - 1) * 30);
        });
        CHECK(turned > 2 * 6.28f, "seed %u: %.1f laps in 45 s", seed, turned / 6.28f);
        CHECK(off < 9, "seed %u: %.1f m off the route", seed, off);
        // An open route ends: stop at its end.
        s.routes[0] = {std::span<const Vec>(s.line).first(6), false};
        s.cars[0].at = s.line[0]; s.bodies[0] = {}; s.run(20);
        CHECK(std::hypot(s.cars[0].at.x - s.line[5].x, s.cars[0].at.z - s.line[5].z) < 9 && std::fabs(s.bodies[0].speed) < 1, "seed %u: did not stop at the end", seed);
    }
}
// The same order, opposite characters: Kamikazes make contact, Survivors avoid it.
void characters_differ() {
    double given[2] = {}, taken[2] = {}, apart[2] = {};
    for (uint32_t seed = 1; seed <= kSeeds; ++seed)
        for (int k = 0; k < 2; ++k) {
            Sim s(seed);
            s.zones.push_back({{0, 0}, 26, 0, 0});
            for (int i = 0; i < 8; ++i) s.scatter(zone_order(Want::StayInZone), k ? kSurvivor : kKamikaze, 0, 24);
            double gap = 0; int n = 0;
            s.run(40, [&] { for (int i = 0; i < 8; ++i) { float g = 1e9f; for (int j = 0; j < 8; ++j) if (i != j) g = std::min(g, s.range(i, j)); gap += g; ++n; } });
            for (Body &b : s.bodies) given[k] += b.hits_given, taken[k] += b.hits_taken;
            apart[k] += gap / n;
        }
    std::printf("eight in a zone: Kamikazes %.1f hits, nearest car %.1f m; Survivors %.1f hits, %.1f m\n", given[0] / kSeeds, apart[0] / kSeeds, given[1] / kSeeds, apart[1] / kSeeds);
    CHECK(given[0] > 4 * given[1] + kSeeds, "Kamikazes %.1f, Survivors %.1f", given[0] / kSeeds, given[1] / kSeeds);
}
// Looking further ahead means fewer wrecks and chickens hit.
void intelligence_dodges() {
    double hit[2] = {};
    for (uint32_t seed = 1; seed <= kSeeds; ++seed)
        for (int k = 0; k < 2; ++k) {
            Sim s(seed);
            for (int i = 0; i < 20; ++i) s.line.push_back({42 * std::cos(i * 0.314159f), 42 * std::sin(i * 0.314159f)});
            s.routes.push_back({s.line, true});
            for (int i = 0; i < 9; ++i) { const float a = 0.5f + i * 0.62f, r = 42 + s.between(-2, 2); s.objects.push_back({{r * std::cos(a), r * std::sin(a)}, 1.8f}); }
            Intent lap; lap.want = Want::FollowRoute; lap.speed = 18;
            s.add({42, 0}, 0, lap, {0.5f, 0.3f, 0.5f, k ? 1.0f : 0.0f, 0.5f});
            s.run(60);
            hit[k] += s.bodies[0].object;
        }
    std::printf("dodging: %.1f things hit a minute at intelligence 0, %.1f at 1\n", hit[0] / kSeeds, hit[1] / kSeeds);
    CHECK(hit[1] * 3 < hit[0] && hit[1] / kSeeds < 1, "clever %.1f, dull %.1f", hit[1] / kSeeds, hit[0] / kSeeds);
}
void grudges() {
    int back = 0, forgot = 0;
    for (uint32_t seed = 1; seed <= kSeeds; ++seed)
        for (bool remembers : {true, false}) {
            Sim s(seed);
            for (int i = 0; i < 5; ++i) s.add({-16.0f + 8 * i, 30}, 3.1f, role_order(Want::SurvivePassive, 0), kOrdinary, 1);
            Traits t = kHunter; t.grudge_memory = remembers ? 1.0f : 0.0f;
            const int me = s.add({0, -10}, 0, role_order(Want::HuntRole, 1u << 1), t, 2);
            const int offender = static_cast<int>(seed % 5);
            s.brains[me].hit_by(offender, 2, s.now, t);
            s.brains[me].hit_by(offender, 2, s.now, t);
            s.step();
            (remembers ? back : forgot) += s.brains[me].target() == offender;
            const float hot = s.brains[me].grudge(offender, s.now, t);
            CHECK(remembers ? hot > 3 : hot == 0, "heat %.2f", hot);
            CHECK(s.brains[me].grudge(offender, s.now + 300, t) < hot * 0.05f + 1e-6f, "never cools");
            CHECK(s.brains[me].grudge((offender + 1) % 5, s.now, t) == 0, "blames the wrong car");
        }
    CHECK(back == kSeeds && forgot < kSeeds / 2, "%d back at the offender, %d without memory", back, forgot);
}
// A new order or character takes effect at once, and the seed decides everything.
void changes_and_repeats() {
    Sim s(5);
    s.zones.push_back({{0, 0}, 12, 0, 0});
    s.add({5, 0}, 0, zone_order(Want::StayInZone), kOrdinary, 1);
    s.add({30, 0}, 0, zone_order(Want::StayInZone), kHunter, 2);
    s.run(8);
    s.orders[0] = role_order(Want::FleeRole, 1u << 2);
    s.orders[1] = role_order(Want::HuntRole, 1u << 1);
    s.run(4);
    CHECK(!s.zones[0].holds(s.cars[0].at) && s.brains[1].target() == 0, "the new orders did not take");
    s.orders[1] = {};
    const Controls c = s.brains[1].think(1, s.world(), s.orders[1], s.traits[1]);
    CHECK(c.gas == 0 && !c.fire, "a native car is not ours to drive");

    for (uint32_t slot = 0; slot < 64; ++slot) CHECK(roll(9, slot) == roll(9, slot), "not repeatable");
    int same = 0; bool bold = false, timid = false;
    for (uint32_t slot = 0; slot < 64; ++slot) { same += roll(9, slot) == roll(10, slot); bold |= roll(9, slot).risk_taking > 0.8f; timid |= roll(9, slot).self_preservation > 0.8f; }
    CHECK(same == 0 && bold && timid, "a lobby needs different characters (%d the same)", same);
    std::array<Vec, 2> at;
    for (Vec &v : at) { Sim r(77); r.zones.push_back({{0, 0}, 20, 0, 0}); for (int i = 0; i < 10; ++i) r.scatter(zone_order(Want::StayInZone), roll(3, i)); r.run(20); v = r.cars[4].at; }
    CHECK(at[0].x == at[1].x && at[0].z == at[1].z, "the same seed drove differently");

    const Traits t = clean({NAN, -3, 9, INFINITY, 0.25f});
    CHECK((t == Traits{0.5f, 0, 1, 0.5f, 0.25f}), "clean");
    Want w;
    for (int i = 0; i < kWants; ++i) CHECK(parse(name(static_cast<Want>(i)), w) && w == static_cast<Want>(i), "name %d", i);
    CHECK(!parse("king_of_the_hill", w) && !parse(nullptr, w), "an unknown order");
}
void broken_input() {
    Sim s(1);
    s.add({0, 0}, 0, car_order(Want::HuntCar, 999), kOrdinary);
    s.add({NAN, 0}, 0, car_order(Want::FleeCar, 0), kOrdinary);
    s.add({20, 0}, 0, car_order(Want::HuntCar, 2), kOrdinary);   // itself
    s.edge.clear();
    for (int i = 0; i < 60; ++i) for (int k = 0; k < 3; ++k) {
        const Controls c = s.brains[k].think(k, s.world(), s.orders[k], s.traits[k]);
        CHECK(std::isfinite(c.steer) && std::isfinite(c.gas) && c.gas == 0, "car %d moves on nonsense", k);
    }
    Brain b;
    CHECK(b.think(-1, s.world(), {}, {}).brake == 1 && b.think(50, s.world(), {}, {}).brake == 1, "no such car");
}
void fast_enough() {
    Sim s(3, 200);
    for (int i = 0; i < 128; ++i) s.scatter(role_order(i % 2 ? Want::HuntRole : Want::FleeRole, i % 2 ? 1u : 2u), roll(1, i), i % 2, 180);
    for (int i = 0; i < 40; ++i) s.objects.push_back({{s.between(-150, 150), s.between(-150, 150)}, 2});
    double think = 0;
    for (int f = 0; f < 300; ++f) {
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < 128; ++i) s.brains[i].think(i, s.world(), s.orders[i], s.traits[i]);
        think += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        s.now += 1.0f / 60;
    }
    std::printf("128 cars: %.2f ms a frame\n", think / 300);
    CHECK(think / 300 < 4, "%.2f ms", think / 300);
}
}  // namespace

int main() {
    std::vector<std::future<void>> all;
    for (auto *test : {stays_in_zone, comes_back, seeks_zone, flees_role, hunts, defends_zone, escorts, follows_route, characters_differ,
                       intelligence_dodges, grudges, changes_and_repeats, broken_input})
        all.push_back(std::async(std::launch::async, test));
    for (auto &t : all) t.get();
    fast_enough();   // alone, so that the time means something
    std::printf("%d failures\n", g_bad.load());
    return g_bad != 0;
}
