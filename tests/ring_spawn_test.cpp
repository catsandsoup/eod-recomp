// Start rings: every arena shape, 1 to 200 cars. No overlap, nobody past the outline, everyone facing in; and an arena
// that is too small says so instead of stacking cars.
#include "ring_spawn.h"

#include <chrono>
#include <cstdio>
#include <random>

using namespace ring_spawn;
namespace {
int g_bad = 0;
void check(bool ok, const char *what, const char *arena, size_t cars) {
    if (!ok && g_bad++ < 20) std::printf("FAIL %s: %s, %zu cars\n", what, arena, cars);
}
std::vector<Point> round_arena(float rx, float rz, int points) {
    std::vector<Point> p;
    for (int i = 0; i < points; ++i) p.push_back({rx * std::cos(i * 6.2831853f / points), rz * std::sin(i * 6.2831853f / points)});
    return p;
}
size_t overlaps(const std::vector<Spot> &s, const std::vector<Size> &size) {
    size_t n = 0;
    for (size_t i = 0; i < s.size(); ++i) for (size_t k = i + 1; k < s.size(); ++k) n += s[i].given && s[k].given && overlap(s[i], size[i], s[k], size[k]);
    return n;
}
void sound(const char *name, const std::vector<Point> &arena, const Plan &p, size_t cars, const std::vector<Size> &size) {
    check(p.spots.size() == cars, "not every car has an answer", name, cars);
    check(overlaps(p.spots, size) == 0, "cars overlap", name, cars);
    size_t given = 0;
    for (size_t i = 0; i < p.spots.size(); ++i) {
        const Spot &s = p.spots[i];
        if (!s.given) continue;
        ++given;
        check(clear_of_outline(arena, s, size[i]), "a car sticks out of the arena", name, cars);
        Point at;
        nearest(arena, s.x, s.z, at);
        if (p.rings) check((s.x - at.x) * s.dx + (s.z - at.z) * s.dz > 0, "a car faces the wall", name, cars);
    }
    check(given == p.places && p.fits == (given == cars), "wrong number of places", name, cars);
}
}  // namespace

int main() {
    const std::vector<Point> l_shape = {{0, 0}, {90, 0}, {90, 40}, {45, 40}, {45, 90}, {0, 90}};
    struct Arena { const char *name; std::vector<Point> outline; } arenas[] = {
        {"round 40 m", round_arena(40, 40, 32)}, {"oval", round_arena(55, 32, 24)}, {"rectangle", {{-45, -28}, {45, -28}, {45, 28}, {-45, 28}}},
        {"L", l_shape}, {"L the other way round", {l_shape.rbegin(), l_shape.rend()}}, {"few points", round_arena(45, 45, 6)}};
    const auto began = std::chrono::steady_clock::now();
    size_t plans = 0;
    for (const Arena &a : arenas)
        for (size_t cars : {1, 2, 8, 12, 20, 30, 48, 64, 80, 100, 128, 200}) {
            const Plan p = plan(a.outline, cars);
            sound(a.name, a.outline, p, cars, std::vector<Size>(cars));
            if (cars <= 100) check(p.fits, "should fit", a.name, cars);
            for (size_t i = 1; i < p.spots.size() && cars <= 12; ++i) check(p.spots[i].ring == 0, "a small field stays on the first ring", a.name, cars);
            ++plans;
        }
    // Evenly spread: 12 cars on a round arena stand the same distance apart.
    {
        const std::vector<Spot> s = plan(arenas[0].outline, 12).spots;
        float low = 1e9f, high = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            const Spot &n = s[(i + 1) % s.size()];
            const float d = std::hypot(n.x - s[i].x, n.z - s[i].z);
            low = std::min(low, d), high = std::max(high, d);
        }
        check(high < low * 1.25f, "uneven", "round 40 m", 12);
    }
    // Any shape: random stars, random car sizes, random holes in the ground.
    for (uint32_t seed = 1; seed <= 60; ++seed) {
        std::mt19937 rng(seed);
        const auto between = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
        std::vector<Point> star;
        const int points = 5 + static_cast<int>(rng() % 40);
        for (int i = 0; i < points; ++i) {
            const float r = between(22, 60), t = i * 6.2831853f / points;
            star.push_back({r * std::cos(t), r * std::sin(t)});
        }
        const Size size{between(2.3f, 6.0f), between(1.0f, 1.8f)};
        const Point hole{between(-30, 30), between(-30, 30)};
        const size_t cars = 1 + rng() % 200;
        const Plan p = plan(star, cars, size, [&](const Spot &s) { return std::hypot(s.x - hole.x, s.z - hole.z) > 12; });
        sound("star", star, p, cars, std::vector<Size>(cars, size));
        for (const Spot &s : p.spots) if (s.given) check(std::hypot(s.x - hole.x, s.z - hole.z) > 12, "a car stands in the hole", "star", cars);
        ++plans;
    }
    // Buses, limousines and small cars together: each gets the room of its own length, the longest outside.
    for (uint32_t seed = 1; seed <= 40; ++seed) {
        std::mt19937 rng(seed);
        const Size kinds[] = {{5.8f, 1.6f}, {4.3f, 1.3f}, {3.5f, 1.4f}, {2.9f, 1.3f}};
        std::vector<Size> cars(2 + rng() % 127);
        for (Size &s : cars) s = kinds[rng() % 4];
        const auto &a = arenas[seed % std::size(arenas)];
        const Plan p = plan(a.outline, cars);
        sound(a.name, a.outline, p, cars.size(), cars);
        for (size_t i = 0; i < cars.size(); ++i) for (size_t k = 0; k < cars.size(); ++k)
            if (p.rings && cars[i].half_length > cars[k].half_length && p.spots[i].given && p.spots[k].given) check(p.spots[i].ring <= p.spots[k].ring, "a longer car stands further in", a.name, cars.size());
        ++plans;
    }
    // A car planned as a small one that turns out a bus would stand in its neighbours: the check has to see it.
    {
        const Plan p = plan(arenas[0].outline, 80);
        check(p.fits && overlaps(p.spots, std::vector<Size>(80, Size{5.8f, 1.6f})) > 0, "buses in small cars' places go unnoticed", "round 40 m", 80);
    }
    // Rows only where rings are not enough, and then they hold more than the rings did.
    check(plan(arenas[2].outline, 60).rings, "rows without need", "rectangle", 60);
    {
        const Plan p = plan(arenas[2].outline, 110, {5.8f, 1.6f});
        check(p.fits && !p.rings, "110 buses fit in rows", "rectangle", 110);
    }
    // Coming back: the place with the most room, also when a car stands on each of the first sixteen.
    {
        const Plan p = plan(arenas[0].outline, 80);
        std::vector<Point> places, cars;
        for (const Spot &s : p.spots) places.push_back({s.x, s.z});
        for (size_t i = 0; i < places.size(); ++i) if (i != 63) cars.push_back(places[i]);
        const std::vector<Point> first(places.begin(), places.begin() + 16);
        check(roomiest(first, cars).clear2 == 0, "sixteen places taken by sixteen cars", "round 40 m", 80);
        check(roomiest(places, cars).place == 63 && roomiest(places, cars).clear2 > 4, "the one free place of 80 is not found", "round 40 m", 80);
        check(roomiest(std::vector<Point>{}, cars).place == -1, "a place out of nothing", "-", 0);
    }
    // Too small, no arena, no ground: told, not stacked.
    check(!plan(round_arena(9, 9, 16), 100).fits, "100 cars cannot fit", "round 9 m", 100);
    check(!plan(std::vector<Point>{{0, 0}, {9, 0}}, 4).fits, "two points are no arena", "line", 4);
    check(plan(arenas[0].outline, 20, {}, [](const Spot &) { return false; }).places == 0, "no ground, no places", "round 40 m", 20);
    // The check itself must see an overlap.
    check(overlap({0, 0, 0, 1, 0}, {1, 1, 1, 0, 0}, {}) && !overlap({0, 0, 0, 1, 0}, {2.7f, 0, 0, 1, 0}, {}), "overlap test", "-", 2);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - began).count();
    std::printf("%zu plans, %.1f ms each, %d failures\n", plans, ms / static_cast<double>(plans), g_bad);
    return g_bad != 0;
}
