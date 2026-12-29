// Events of our own, written in the words of match_script.h alone: what a modder can write too.
#pragma once
#include <string_view>

namespace match_events {
struct Event { std::string_view name, rules; };

// Two teams, one crown. The first wreck takes it; whoever wrecks the king takes it from them, for their own team. The
// king earns points only inside the castle, and the castle moves. A team far behind gets faster, and at the end the
// king is as fragile as anybody and worth twice as much.
inline constexpr Event kCrownRun{"Crown Run", R"json({
"name": "Crown Run", "countdown": 3, "ends": ["score", "time"], "score_target": 120, "side_scores": true,
"time_limit": 180, "overtime": 30, "per_wreck": 1, "arena_units": true, "deal": ["red", "blue"],
"roles": [
  {"name": "red",       "side": 0, "lives": -1, "respawn_after": 4, "hurts_friends": false, "order": "hunt_role", "of": ["blue", "blue king"]},
  {"name": "blue",      "side": 1, "lives": -1, "respawn_after": 4, "hurts_friends": false, "order": "hunt_role", "of": ["red", "red king"]},
  {"name": "red king",  "side": 0, "lives": -1, "respawn_after": 4, "hurts_friends": false, "weapons": false, "takes": 0.5, "mass": 1.4,
   "order": "stay_in_zone", "zone": "castle", "traits": "survivor"},
  {"name": "blue king", "side": 1, "lives": -1, "respawn_after": 4, "hurts_friends": false, "weapons": false, "takes": 0.5, "mass": 1.4,
   "order": "stay_in_zone", "zone": "castle", "traits": "survivor"}],
"zones": [{"name": "castle", "x": 0, "z": 0, "radius": 22, "points": 1, "for": ["red king", "blue king"]}],
"when": [
  {"happens": "go", "do": {"do": "say", "text": "The first wreck takes the crown"}},

  {"happens": "wrecked", "role": "red king", "by": ["blue", "blue king"], "do": [
    {"do": "role", "who": "it", "to": "red"}, {"do": "role", "who": "by", "to": "blue king"},
    {"do": "order", "who": {"role": "blue"}, "order": "escort_car", "car": "by"},
    {"do": "order", "who": {"role": "red"}, "order": "hunt_role", "of": "blue king"},
    {"do": "score", "who": "by", "points": 5}, {"do": "say", "text": "Blue has the crown"}]},
  {"happens": "wrecked", "role": "blue king", "by": ["red", "red king"], "do": [
    {"do": "role", "who": "it", "to": "blue"}, {"do": "role", "who": "by", "to": "red king"},
    {"do": "order", "who": {"role": "red"}, "order": "escort_car", "car": "by"},
    {"do": "order", "who": {"role": "blue"}, "order": "hunt_role", "of": "red king"},
    {"do": "score", "who": "by", "points": 5}, {"do": "say", "text": "Red has the crown"}]},

  {"happens": "wrecked", "by": "red", "if": {"cars_of": ["red king", "blue king"], "at_most": 0}, "do": [
    {"do": "role", "who": "by", "to": "red king"},
    {"do": "order", "who": {"role": "red"}, "order": "escort_car", "car": "by"},
    {"do": "order", "who": {"role": "blue"}, "order": "hunt_role", "of": "red king"}, {"do": "say", "text": "Red has the crown"}]},
  {"happens": "wrecked", "by": "blue", "if": {"cars_of": ["red king", "blue king"], "at_most": 0}, "do": [
    {"do": "role", "who": "by", "to": "blue king"},
    {"do": "order", "who": {"role": "blue"}, "order": "escort_car", "car": "by"},
    {"do": "order", "who": {"role": "red"}, "order": "hunt_role", "of": "blue king"}, {"do": "say", "text": "Blue has the crown"}]},

  {"happens": "wrecked", "role": "red king", "by": "nobody", "do": [
    {"do": "role", "who": "it", "to": "red"}, {"do": "order", "who": {"role": "red"}, "order": "hunt_role", "of": "blue"},
    {"do": "order", "who": {"role": "blue"}, "order": "hunt_role", "of": "red"}, {"do": "say", "text": "The crown is free"}]},
  {"happens": "wrecked", "role": "blue king", "by": "nobody", "do": [
    {"do": "role", "who": "it", "to": "blue"}, {"do": "order", "who": {"role": "blue"}, "order": "hunt_role", "of": "red"},
    {"do": "order", "who": {"role": "red"}, "order": "hunt_role", "of": "blue"}, {"do": "say", "text": "The crown is free"}]},

  {"at": 30, "every": 90, "do": [{"do": "zone", "zone": "castle", "x": 0.45, "z": 0}, {"do": "say", "text": "The castle has moved"}]},
  {"at": 60, "every": 90, "do": [{"do": "zone", "zone": "castle", "x": -0.45, "z": 0}, {"do": "say", "text": "The castle has moved"}]},
  {"at": 90, "every": 90, "do": [{"do": "zone", "zone": "castle", "x": 0, "z": 0}, {"do": "say", "text": "The castle has moved"}]},

  {"if": {"points_of": 0, "ahead_of": 1, "at_least": 25}, "do": {"do": "may", "who": {"role": "blue"}, "speed": 1.2, "power": 1.3}},
  {"if": {"points_of": 0, "ahead_of": 1, "at_most": 10}, "do": {"do": "may", "who": {"role": "blue"}, "speed": 1, "power": 1}},
  {"if": {"points_of": 1, "ahead_of": 0, "at_least": 25}, "do": {"do": "may", "who": {"role": "red"}, "speed": 1.2, "power": 1.3}},
  {"if": {"points_of": 1, "ahead_of": 0, "at_most": 10}, "do": {"do": "may", "who": {"role": "red"}, "speed": 1, "power": 1}},

  {"at": 140, "do": [
    {"do": "zone", "zone": "castle", "radius": 16, "points": 2},
    {"do": "may", "who": {"role": "red king"}, "takes": 1}, {"do": "may", "who": {"role": "blue king"}, "takes": 1},
    {"do": "traits", "who": {"role": "red"}, "traits": "hunter"}, {"do": "traits", "who": {"role": "blue"}, "traits": "hunter"},
    {"do": "say", "text": "Last stand: double points"}]}]
})json"};
inline constexpr const Event *kAll[] = {&kCrownRun};
inline const Event *find(std::string_view name) { for (const Event *e : kAll) if (e->name == name) return e; return nullptr; }
}  // namespace match_events
