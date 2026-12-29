// Events the way a modder would write them, to try the match system with (match_red_team_test.cpp, and the running game
// through match.start). Not in the menu.
#pragma once
namespace modded {
// The ring closes in steps, outside it costs you; one life; the last one left. Weapons only once the ring is small.
inline constexpr char kLastRing[] = R"json({
"name": "Last Ring", "countdown": 3, "ends": ["last_car", "time"], "time_limit": 240, "arena_units": true, "per_wreck": 1,
"order": ["survived", "wrecks"],
"roles": [
  {"name": "driver", "lives": 1, "weapons": false, "order": "stay_in_zone", "zone": "ring", "traits": "survivor"},
  {"name": "armed",  "lives": 1, "gives": 1.5, "order": "hunt_role", "of": ["driver", "armed"], "zone": "ring"}],
"zones": [{"name": "ring", "x": 0, "z": 0, "radius": 90, "hurts": 0.04}],
"when": [
  {"every": 10, "do": [{"do": "zone", "zone": "ring", "grow": -9, "least": 14}]},
  {"at": 40, "do": [{"do": "zone", "zone": "ring", "hurts": 0.1}, {"do": "say", "text": "Outside now hurts more"}]},
  {"happens": "wrecked", "by": ["driver", "armed"], "do": [{"do": "role", "who": "by", "to": "armed"}]},
  {"if": {"cars_of": ["driver", "armed"], "at_most": 5}, "times": 1, "do": [{"do": "role", "who": {"role": "driver"}, "to": "armed"}, {"do": "say", "text": "Final five"}]},
  {"at": 150, "do": [{"do": "zone", "zone": "ring", "hurts": 0.5, "radius": 10}]}]
})json";
// Every 15 seconds the rules change for everybody, and never to what they were.
inline constexpr char kFiesta[] = R"json({
"name": "Fiesta", "countdown": 3, "ends": ["score", "time"], "time_limit": 150, "score_target": 15, "per_wreck": 1, "per_loss": -0.5,
"roles": [{"name": "guest", "lives": -1, "respawn_after": 3, "order": "hunt_role", "of": "guest"},
          {"name": "pinata", "lives": -1, "respawn_after": 3, "weapons": false, "takes": 0.4, "speed": 1.2, "power": 1.3, "order": "flee_from_role", "of": "guest"}],
"when": [
  {"every": 15, "do": [{"do": "may", "who": {"all": true}, "speed": 1, "power": 1, "grip": 1, "mass": 1, "gives": 1, "takes": 1, "weapons": true}], "pick": [
    [{"do": "say", "text": "Ice"}, {"do": "may", "who": {"all": true}, "grip": 0.4}],
    [{"do": "say", "text": "Heavy metal"}, {"do": "may", "who": {"all": true}, "mass": 2.5, "gives": 2}],
    [{"do": "say", "text": "Fists only"}, {"do": "may", "who": {"all": true}, "weapons": false, "takes": 2}],
    [{"do": "say", "text": "Rockets"}, {"do": "may", "who": {"all": true}, "speed": 1.4, "power": 1.8}],
    [{"do": "say", "text": "Glass"}, {"do": "may", "who": {"all": true}, "takes": 4}],
    [{"do": "say", "text": "Pinata"}, {"do": "role", "who": {"one_of": "guest"}, "to": "pinata"}]]},
  {"happens": "wrecked", "role": "pinata", "by": "guest", "do": [{"do": "score", "who": "by", "points": 4}, {"do": "role", "who": "it", "to": "guest"}]},
  {"happens": "wrecked", "role": "pinata", "by": "nobody", "do": [{"do": "role", "who": "it", "to": "guest"}]}]
})json";
// On the road, with a trailer: whip-around, jumps and the shortcut come from the race itself ("Everything Race").
// Points for laps by place, for wrecks, and less without the trailer; whoever trails badly is out; two lives.
inline constexpr char kEverything[] = R"json({
"name": "Everything", "countdown": 0, "ends": ["score", "time", "all_home", "last_car"], "time_limit": 240, "score_target": 40,
"per_wreck": 2, "per_loss": -3, "per_home": 10, "order": ["score", "home", "on_track", "survived"],
"roles": [{"name": "hauler", "lives": 2, "respawn_after": 4}, {"name": "loose", "lives": 1, "respawn_after": 4, "speed": 0.9, "gives": 1.5},
          {"name": "leader", "lives": 2, "respawn_after": 4, "takes": 1.3}],
"when": [
  {"happens": "lap", "role": ["hauler", "leader"], "do": [{"do": "score", "who": "it", "points": 2}]},
  {"happens": "lap", "role": ["hauler", "leader"], "if": {"it": "on_track", "at_least": 1, "at_most": 3}, "do": [{"do": "score", "who": "it", "points": 3}]},
  {"happens": "lap", "role": "loose", "do": [{"do": "score", "who": "it", "points": 1}]},
  {"happens": "lap", "if": [{"it": "on_track", "at_least": 1, "at_most": 1}, {"cars_of": "leader", "at_most": 0}], "role": "hauler", "do": [{"do": "role", "who": "it", "to": "leader"}, {"do": "say", "text": "A leader to catch"}]},
  {"happens": "trailer_lost", "do": [{"do": "role", "who": "it", "to": "loose"}, {"do": "score", "who": "it", "points": -2}]},
  {"happens": "wrecked", "role": "leader", "do": [{"do": "role", "who": "it", "to": "hauler"}, {"do": "score", "who": "by", "points": 5}]},
  {"happens": "finished", "if": {"it": "on_track", "at_least": 1, "at_most": 1}, "do": [{"do": "score", "who": "it", "points": 10}]},
  {"at": 180, "do": [{"do": "may", "who": {"role": "loose"}, "lives": 1, "takes": 3}, {"do": "say", "text": "One minute: loose cars are fragile"}]}]
})json";
}  // namespace modded
