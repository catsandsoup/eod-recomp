// The words a mode script, a tester or the setup screen uses for event_rules.h, as JSON. Pure. A script is refused as a
// whole, with the word it got wrong, or carried out as a whole; it never half happens.
//
// Rules:  {"name":"..", "countdown":3, "ends":["last_car","last_side","score","time","all_home"], "time_limit":120,
//          "score_target":10, "side_scores":false, "overtime":30, "time_winner":SIDE, "per_wreck":1, "per_loss":0,
//          "per_home":0, "per_second_alive":0, "credit_for":4, "order":["score","home","survived","wrecks","fewest_lost",
//          "damage_given","least_damage","zone_time"], "roles":[ROLE..], "zones":[ZONE..]}
// ROLE:   {"name":"runner", MAY.., ORDER.., "traits":TRAITS}
// MAY:    "side","lives" (-1 endless),"respawn_after","safe_after_respawn","attacks","weapons","hurt","hurts_friends",
//         "targetable","scores","must_win","after_wreck" (a role's name or "same"),"gives","takes","speed","power","grip","mass"
// ORDER:  "order":"native|seek_zone|stay_in_zone|defend_zone|flee_from_car|flee_from_role|hunt_car|hunt_role|escort_car|
//         follow_route|survive_passive", "zone":NAME, "car":SLOT, "of":ROLE or [ROLE..], "route":0, "top_speed":m/s, "fire":bool
// TRAITS: "ordinary|kamikaze|survivor|hunter|avenger|rookie" or {"aggression":0..1,"risk_taking","self_preservation",
//         "intelligence","grudge_memory"}
// ZONE:   {"name":"hill","x":0,"z":0,"radius":20,"length":0,"yaw":0,"for":[ROLE..],"points":1,"hurts":0,
//          "hurts_inside":false,"contested":false,"on":true,"shown":true}
// During a match, one of these or a list of them; WHO is "car":SLOT, "role":NAME or "all":true:
//   {"do":"order", "who":WHO, ORDER..}   {"do":"may", "who":WHO, MAY..}   {"do":"traits", "who":WHO, "traits":TRAITS}
//   {"do":"role", "who":WHO, "to":ROLE}  {"do":"zone", "zone":NAME, ZONE..}   {"do":"score", "who":WHO, "points":1}
//   {"do":"rules", any of the plain rules above}   {"do":"say", "text":".."}   {"do":"end", "side":SIDE}
#pragma once
#include "event_rules.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"
#include <string>

namespace match {
bool read_rules(const nlohmann::json &j, Rules &out, std::string &error);      // `out` is what the missing words mean
bool carry_out(Match &m, const nlohmann::json &j, std::string &error);
nlohmann::json describe(const Match &m);
const char *name(Phase p);
const char *name(What w);
}  // namespace match
