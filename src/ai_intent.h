// What an AI car wants and how it drives there. Nothing here knows which event is running: an event, a mode script or
// a tester gives each car an order (hold this zone, flee that role, hunt this car) and a character; think() turns
// them into pedals and steering. Pure: src/match_control.cpp reads the cars from the game and writes the controls.
//
// Both can change at any moment of a match. The same seed and the same world give the same driving.
#pragma once

#include "ai_ground.h"

#include <array>
#include <cstdint>
#include <span>

namespace ai {

inline constexpr int kMaxCars = 256, kNobody = -1;

// 0 to 1 each; the middle is an ordinary driver.
struct Traits {
    float aggression = 0.5f;         // looks for contact: rams what is in reach, at speed
    float risk_taking = 0.5f;        // takes the gap, the wall and the head-on; 1 is a Kamikaze
    float self_preservation = 0.5f;  // stays clear of cars and wrecks, breaks off when hurt
    float intelligence = 0.5f;       // how far ahead it looks, how early it dodges, how well it leads a target
    float grudge_memory = 0.5f;      // how long and how strongly it wants back at whoever hit it
    bool operator==(const Traits &) const = default;
};
inline constexpr Traits kOrdinary{}, kKamikaze{1.0f, 1.0f, 0.0f, 0.5f, 0.6f}, kSurvivor{0.05f, 0.05f, 1.0f, 0.9f, 0.1f},
    kHunter{0.9f, 0.6f, 0.4f, 0.9f, 0.4f}, kAvenger{0.7f, 0.6f, 0.4f, 0.7f, 1.0f}, kRookie{0.4f, 0.5f, 0.4f, 0.05f, 0.3f};
Traits clean(Traits t);                       // into range; anything that is not a number becomes the middle
Traits roll(uint32_t seed, uint32_t slot);    // a lobby of characters: the same for everybody who knows the seed

enum class Want : uint8_t {
    Native,          // the event's own driver keeps the car
    SeekZone,        // go there and stop inside
    StayInZone,      // never leave it: circle inside, make room for others, come straight back when pushed out
    DefendZone,      // stay near it and attack whoever comes in
    FleeCar, FleeRole,
    HuntCar, HuntRole,
    EscortCar,       // beside that car; attacks whoever comes close to it
    FollowRoute,
    SurvivePassive,  // keep away from everybody, touch nobody
};
inline constexpr int kWants = 11;

struct Intent {
    Want want = Want::Native;
    uint8_t zone = 0;        // into World::zones
    uint8_t route = 0;       // into World::routes
    int16_t car = kNobody;   // for the orders that name one
    uint32_t roles = 0;      // bit per role, for the orders that name roles
    float speed = 0;         // m/s at most; 0 leaves it to the driver
    bool weapons = true;     // may fire while it carries this out
    bool operator==(const Intent &) const = default;
};

struct Zone {
    Vec at;
    float radius = 20;                 // round, unless half_z is set: then a box, radius wide, half_z long, turned by yaw
    float half_z = 0, yaw = 0;
    bool holds(Vec p, float margin = 0) const;   // margin: this much inside the edge
    Vec inside(Vec p, float margin) const;       // the nearest place that is `margin` inside
};
struct Route { std::span<const Vec> points; bool closed = true; };

struct Car {
    Vec at, velocity, forward{0, 1};
    uint8_t role = 0;
    bool in = false;             // takes part right now: not wrecked, not waiting for a respawn, not out
    bool targetable = true;      // may be chosen as a target
    float health = 1;            // 1 as new, 0 wrecked
};
// Something to go round: a wreck, a chicken, a post.
struct Obstacle { Vec at; float radius = 2; Vec velocity; };

struct World {
    float now = 0;                       // seconds; what the last step was is worked out from it
    std::span<const Car> cars;
    std::span<const Obstacle> obstacles;
    std::span<const Zone> zones;
    std::span<const Route> routes;
    std::span<const Vec> edge;           // outline of the arena; empty: no edge
    const Ground *ground = nullptr;      // its walls and holes; while this is there and surveyed the edge is not needed
};

struct Controls {
    float steer = 0, gas = 0, brake = 0, handbrake = 0;  // steer: 1 is full right
    bool reverse = false, fire = false;
};

class Brain {
public:
    void reset(uint32_t seed = 0);
    Controls think(int self, const World &world, const Intent &intent, const Traits &traits);
    // `by` hit this car; strength 1 is a hard hit. Remembered as long as the character bears a grudge.
    void hit_by(int by, float strength, float now, const Traits &traits);
    float grudge(int car, float now, const Traits &traits) const;
    int target() const { return target_; }   // whom it is after or running from, kNobody if nobody
    bool recovering(float now) const { return now < escape_until_; }

private:
    struct Goal { Vec at; float speed = 25; bool contact = false, stop = false; bool back = false, hurry = false; const Zone *fence = nullptr; float margin = 0; };
    // fence: stay inside it. back: reverse to a goal that lies close behind.
    // hurry: do not slow down for what is in the way, go round it
    Goal goal_for(int self, const World &w, const Intent &intent, const Traits &t);
    int choose(int self, const World &w, const Traits &t, uint32_t roles, const Zone *near, float reach);
    Vec away(int self, const World &w, const Traits &t, uint32_t roles, int only, float &nearest) const;
    float heading(int self, const World &w, const Traits &t, const Goal &g, float &clear) const;

    struct Grudge { int16_t car = kNobody; float heat = 0, at = 0; };
    std::array<Grudge, 6> grudges_{};
    int target_ = kNobody;
    uint32_t rng_ = 1;
    float last_ = 0, choose_at_ = 0, plan_at_ = 0, wanted_ = 0, clear_ = 1e9f;
    float run_on_until_ = 0, still_ = 0, reverse_until_ = 0, escape_until_ = 0, turn_ = 1, side_ = 1;
    Goal goal_{};
    Vec route_{};            // where the way round the walls leads next
    float route_at_ = 0;
    bool started_ = false;
};

// For a car somebody else drives, the game's own race driver for one: the wheel it needs to miss the wrecks, chickens and
// slow cars it is about to hit, as close to `steer` as will do; `brake` when there is no way past.
struct Dodge { float steer = 0, brake = 0; };
Dodge dodge(int self, const World &world, float steer, const Traits &traits);

const char *name(Want w);
bool parse(const char *text, Want &out);

}  // namespace ai
