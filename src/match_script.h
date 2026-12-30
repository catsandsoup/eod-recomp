// The words a mode script, a tester or the setup screen uses for event_rules.h, as JSON. Pure. A script is refused as a
// whole, with the word it got wrong, or carried out as a whole; it never half happens.
//
// Rules:  {"name":"..", "countdown":3, "ends":["last_car","last_side","score","time","all_home"], "time_limit":120,
//          "score_target":10, "side_scores":false, "overtime":30, "time_winner":SIDE, "per_wreck":1, "per_loss":0,
//          "per_home":0, "per_second_alive":0, "credit_for":4, "order":["score","home","survived","wrecks","fewest_lost",
//          "damage_given","least_damage","zone_time","on_track"], "roles":[ROLE..], "zones":[ZONE..], "when":[WHEN..],
//          "deal":[ROLE..]  (handed out in turn by starting place), "arena_units":true  (x and z of zones from -1 to 1 across the arena)}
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
//   {"do":"role", "who":WHO, "to":ROLE}  {"do":"zone", "zone":NAME, ZONE.., "grow":metres (or less than 0), "least":radius}   {"do":"score", "who":WHO, "points":1}
//   {"do":"rules", any of the plain rules above}   {"do":"say", "text":".."}   {"do":"end", "side":SIDE}
// WHEN: what an event does by itself. All that is named has to be true; without "happens", "at" and "every" it fires when
//       the "if" becomes true, and again only after it has been false.
//       {"happens":"go|wrecked|out|respawn|role_changed|zone_entered|zone_left|new_leader|overtime|lap|finished|trailer_lost", "role":ROLE or [..] (whose car,
//        at that moment), "by":ROLE or [..] or "nobody" (who did it), "zone":NAME, "at":seconds, "every":seconds, "times":N,
//        "if":IF or [IF..], "do":[..], "pick":[[..],[..]]}   ("pick": one of these lists by chance, never the same twice running)
// IF:   {"cars_of":ROLE or [..], "inside":ZONE, "at_least":N, "at_most":N}   {"points_of":SIDE, "ahead_of":SIDE, "at_least":P, "at_most":P}
//       {"it":"on_track|place|lap|score|lives|wrecks", "at_least":N, "at_most":N}: of the car it happened to
//       Its actions may also say "who":"it" (the car it happened to), "by" (who did it), "leader" or {"one_of":ROLE or [..]}
//       (any that drives, never "it"), and "car":"it", "by" or "leader". An action whose car does not exist is left out.
#pragma once
#include "event_rules.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"
#include <string>

namespace match {

class Plot {
public:
    struct If { uint32_t roles = 0; int zone = kNobody, side = kNobody, against = kNobody, of_it = kNobody; float least = -1e9f, most = 1e9f; };
    struct When {
        int what = kNobody;                 // a What, or none
        uint32_t roles = ~0u, by = ~0u;
        bool by_nobody = false;
        int zone = kNobody;
        float at = -1, every = 0;
        int times = 0;                      // 0: as often as it comes up
        std::vector<If> ifs;
        nlohmann::json act, pick;
        int fired = 0, picked = kNobody;
        float next = -1;
        bool held = false;
    };
    // All of it is tried out on a rehearsal match first: a plot that could fail half way is refused before it starts.
    bool read(const nlohmann::json &rules, std::string &error);
    void start(uint32_t seed);
    void step(Match &m, std::span<const Happening> happened);
    struct Arena { float x = 0, z = 0, half_x = 1, half_z = 1; };
    void fit(Rules &rules, const Arena &arena);     // "arena_units" into metres
    size_t size() const { return when_.size(); }
    std::vector<std::string> take_troubles();       // actions that could not be carried out
private:
    bool holds(const Match &m, const When &w, int it) const;
    void act(Match &m, const nlohmann::json &list, int it, int by);
    uint32_t dice(uint32_t n);
    std::vector<When> when_;
    std::vector<Happening> news_;                   // not dealt with yet
    std::vector<std::string> troubles_;
    uint32_t rng_ = 1;
};
bool read_rules(const nlohmann::json &j, Rules &out, std::string &error);      // `out` is what the missing words mean
bool carry_out(Match &m, const nlohmann::json &j, std::string &error);
nlohmann::json describe(const Match &m);
const char *name(Phase p);
const char *name(What w);
}  // namespace match
