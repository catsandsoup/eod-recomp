// The rules of an event as settings: who may do what, what counts, when somebody is out, what ends it and who has won.
// A match holds one set of permissions per car, copied from its role when it gets one, so a script can change a role, or
// one car alone, at any moment. Pure: src/match_control.cpp feeds it the game's cars and carries out what it answers.
// The host runs it; guests get write()/read(). With no match running the game's own referee judges as always.
#pragma once

#include "ai_intent.h"
#include "event_contract.h"
#include "netplay_wire.h"

#include <array>
#include <bitset>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace match {

inline constexpr int kMaxCars = 256, kMaxRoles = 16, kMaxZones = 32, kForever = -1, kNobody = -1;
inline constexpr uint8_t kNoZone = 255, kSame = 255;
inline constexpr float kMostPoints = 1e7f;
inline constexpr int kMaxHay = 256;

struct Permissions {
    uint8_t side = 0;             // cars of one side win together
    int16_t lives = 1;            // kForever: always comes back
    float respawn_after = 3;      // seconds
    float safe_after_respawn = 2; // seconds nobody can hurt it
    bool attacks = true;          // its ramming hurts others
    bool weapons = true;          // may fire
    bool hurt = true;             // can be damaged
    bool hurts_friends = true;    // its own side too
    bool targetable = true;       // AI may choose it
    bool scores = true;
    bool must_win = true;         // counts for "last side left"; a side of extras does not
    uint8_t after_wreck = kSame;  // role it takes when wrecked (tagged, turned)
    float gives = 1, takes = 1;   // damage factors
    float speed = 1, power = 1, grip = 1, mass = 1;
    float torch = 0;              // metres: hay this near catches fire, also from its chickens; 0: it lights nothing
    bool operator==(const Permissions &) const = default;
};
struct Role {
    std::string name;
    Permissions can;
    ai::Intent wants;             // for its AI cars; Want::Native leaves them to the event's driver
    bool own_traits = false;      // use `traits`, not the lobby's rolled characters
    ai::Traits traits;
};
struct Zone {
    std::string name;
    ai::Zone shape;
    uint32_t roles = ~0u;         // whose cars it is for
    float points_per_second = 0;  // to every car of those inside
    float hurts_per_second = 0;   // of a whole car, to those outside (or inside, with hurts_inside)
    bool hurts_inside = false;
    bool contested = false;       // pays nobody while two sides are in it
    bool on = true;
    bool shown = true;            // in the world and on the map
};

enum Ending : uint32_t { kLastCar = 1, kLastSide = 2, kScore = 4, kTime = 8, kAllHome = 16 };
enum class Key : uint8_t { Score, Home /* earlier is better */, Survived, Wrecks, FewestLost, DamageGiven, LeastDamage, ZoneTime, OnTrack /* laps and place in the race */ };

struct Rules {
    std::string name;
    float countdown = 0;              // seconds more after the green light: the game has counted down already
    uint32_t endings = kLastCar;      // whichever comes first
    float time_limit = 0;             // seconds, 0 none
    float score_target = 0;
    bool side_scores = false;         // the target and the winner are a side's sum
    float overtime = 0;               // seconds more, when time is up and the first place is shared; the next to lead wins
    uint8_t time_winner = kSame;      // side that has won when time runs out (survivors); kSame: the ranking decides
    float per_wreck = 1, per_loss = 0, per_home = 0, per_second_alive = 0, per_lit = 0;
    float hay_regrows = 0;            // seconds after it was lit, 0 never
    uint8_t people = kSame;           // role of everybody who is not a computer driver; kSame: as the others
    float credit_for = 4;             // seconds after a hit during which a wreck belongs to whoever hit it
    std::array<Key, 9> order{Key::Score, Key::Survived, Key::Wrecks, Key::FewestLost, Key::DamageGiven, Key::LeastDamage, Key::ZoneTime, Key::Home, Key::OnTrack};
    std::vector<Role> roles{Role{}};
    std::vector<Zone> zones;
    std::vector<uint8_t> deal;        // roles handed out by starting place, in turn; empty: everybody the first
    bool arena_units = false;         // zones are placed from -1 to 1 across the arena; fit() turns that into metres
    void clean();                     // everything into range; a broken script cannot break the game
};

// What the game's own events are, as rules: every contract of event_contract.h, lap races included. Where the game's
// referee keeps score in its own way (soccer goals, flags) this says what ends it and who may do what.
Rules retail(const events::Contract &contract);

enum class Phase : uint8_t { Off, Countdown, Running, Overtime, Over };
enum class What : uint8_t { Go, Wrecked, Out, Respawn, RoleChanged, ZoneEntered, ZoneLeft, ZoneContested, NewLeader, Overtime, Over, Text, Lap, Finished, TrailerLost, Lit };
struct Happening { What what; int16_t car = kNobody, other = kNobody; float value = 0; std::string text; uint8_t role = kSame, other_role = kSame; };   // roles: at that moment

struct CarNow {
    ai::Vec at;
    bool there = false, wrecked = false;
    // In a lap race:
    uint16_t lap = 0, on_track = 0;      // rounds completed; place on the road, 1 the first, 0 for none
    bool finished = false, trailer_lost = false;
};

struct CarState {
    bool in_field = false, out = false, home = false, wrecked = false;
    uint8_t role = 0;
    int16_t lives = 1;
    Permissions can;
    ai::Intent wants;
    ai::Traits traits;
    float score = 0, survived = 0, zone_time = 0, given = 0, taken = 0, home_at = 0;
    uint16_t wrecks = 0, lost = 0;
    uint16_t lap = 0, on_track = 0;
    bool trailer_lost = false;
    uint16_t place = 0;   // at a guest: what the host says
    uint8_t returns = 0;  // how often it was put back: whoever owns the car does it when this changes
    // The host's own:
    float back_at = 0, asked_at = 0, safe_until = 0, hit_at = -1e9f;
    int16_t hit_by = kNobody;
    uint32_t zones = 0;   // bit per zone it is in
};
struct Standing { int16_t car; uint16_t place; };   // equal in every key: the same place

class Match {
public:
    void start(const Rules &rules, std::span<const uint8_t> roles, uint32_t seed);   // role of car i; kSame: not in the field
    void stop() { phase_ = Phase::Off; }
    Phase phase() const { return phase_; }
    bool on() const { return phase_ != Phase::Off; }
    bool running() const { return phase_ == Phase::Running || phase_ == Phase::Overtime; }
    float clock() const { return clock_; }              // since Go
    float left() const;                                 // seconds until time is up, countdown included; -1 without a limit

    void step(float dt, std::span<const CarNow> cars);
    // What the game asks before it lets one car hurt another; by == kNobody: a wall, water, the ground.
    float damage(int by, int victim, float raw) const;
    void hit(int by, int victim, float damage);         // happened: for credit, grudges and tie-breaks
    float zone_hurts(int car) const;                    // damage per second its place in the zones costs it right now
    void home(int car);                                 // reached its goal or finished the race
    void hay(int things);                               // how much there is to burn on this track
    bool light(int thing, int car);                     // it caught fire, by a car or kNobody; false: it burns already
    int hay() const { return hay_; }
    bool lit(int thing) const { return thing >= 0 && thing < hay_ && lit_[static_cast<size_t>(thing)]; }
    int lit_now() const { return static_cast<int>(lit_.count()); }
    void leave(int car);                                // its player has gone
    bool may_fire(int car) const;
    bool may_target(int by, int victim) const;
    bool in(int car) const { return car >= 0 && car < cars_ && state_[car].in_field && !state_[car].out && !state_[car].home; }

    // For scripts. Everything takes effect at once, and at the guests with the next packet.
    Rules &edit() { touch(); return rules_; }      // to change them: every call counts as a change
    const Rules &rules() const { return rules_; }
    const CarState &car(int i) const { return state_[i]; }
    Permissions *permissions(int car);                  // null for no such car
    bool order(int car, const ai::Intent &wants);
    bool order_role(int role, const ai::Intent &wants);
    bool character(int car, const ai::Traits &traits);
    bool set_role(int car, uint8_t role);              // the lives it has lost stay lost
    void add_score(int car, float points);
    bool set_lives(int car, int lives);                 // from now on, not counting what it has lost
    void tidy();                                        // after a script had its hands in: everything back into range
    void end(int winner_side = kNobody);                // the script has decided
    void say(std::string text);
    int find_role(std::string_view name) const;
    int find_zone(std::string_view name) const;
    const std::string &text(uint8_t &serial) const { serial = said_; return text_; }   // the last thing said; the serial changes with it
    uint32_t cars_in(uint32_t roles = ~0u) const;       // how many are still in

    std::vector<Standing> ranking() const;
    float side_score(uint8_t side) const;
    int winner_side() const { return winner_side_; }    // kNobody until it is over, or when a single car has won
    int winner() const { return winner_; }              // the car in first place, kNobody when it is shared
    std::vector<Happening> take();                      // since the last call
    std::vector<int16_t> respawns();                    // cars to put back into the world now

    // Host to guests: the state in pages of at most kPageBytes; a guest that has them all has the match.
    static constexpr size_t kPageBytes = 1100;
    uint32_t revision() const { return revision_; }     // changes with everything but the clock
    std::vector<netplay::Writer> write() const;
    bool read(netplay::Reader &r);                      // one page; false: broken, nothing was changed

private:
    void touch() { ++revision_; }
    void give(int car, uint8_t role, bool first);
    void wrecked(int car);
    void tell(What what, int car = kNobody, int other = kNobody, float value = 0, std::string text = {});
    bool ahead(int a, int b, bool &same) const;
    void judge();

    Rules rules_;
    std::array<CarState, kMaxCars> state_{};
    std::vector<Happening> told_;
    std::vector<int16_t> back_;
    std::string text_;
    std::bitset<kMaxHay> lit_;
    std::array<float, kMaxHay> lit_at_{};
    int hay_ = 0;
    uint8_t said_ = 0;
    Phase phase_ = Phase::Off;
    float clock_ = 0, until_ = 0;
    uint32_t revision_ = 0, heard_ = 0, seed_ = 0, sides_ = 0;   // sides_: every side that has had to win, also when all its cars have changed since
    int cars_ = 0, winner_ = kNobody, winner_side_ = kNobody, leader_ = kNobody;
};

}  // namespace match
