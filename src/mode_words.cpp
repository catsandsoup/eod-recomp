#include "mode_words.h"

#include "match_script.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace mode_words {
namespace {
using Json = nlohmann::json;

// A number of the rules or of a role. `none`: how zero reads, if it means "off".
struct Number { const char *id, *key, *name, *about; float by, low, high, usual; const char *unit, *none; int part; };
constexpr Number kOfRules[] = {
    {"m_wreck", "per_wreck", "Points for a wreck", "What you get for wrecking another car.", 1, 0, 20, 1, "", nullptr, 0},
    {"m_loss", "per_loss", "Points when wrecked", "What it costs to be wrecked.", 1, -20, 20, 0, "", nullptr, 0},
    {"m_alive", "per_second_alive", "Points per second", "For every second a car is still driving.", 0.5f, 0, 10, 0, "", "None", 0}};
constexpr Number kOfDrivers[] = {
    {"m_back", "respawn_after", "Back after", "How long a wrecked car waits before it returns.", 1, 0, 30, 3, " s", "At once", 1},
    {"m_safe", "safe_after_respawn", "Safe after return", "Nobody can hurt a car that has just come back.", 1, 0, 15, 2, " s", "None", 1},
    {"m_speed", "speed", "Top speed", "How fast cars can go.", 0.1f, 0.3f, 3, 1, "x", nullptr, 2},
    {"m_power", "power", "Engine power", "How hard cars pull away.", 0.1f, 0.3f, 3, 1, "x", nullptr, 2},
    {"m_grip", "grip", "Tyre grip", "Low slides like ice, high sticks like a slot car.", 0.1f, 0.2f, 3, 1, "x", nullptr, 2},
    {"m_mass", "mass", "Car weight", "Heavier cars hit harder.", 0.1f, 0.3f, 4, 1, "x", nullptr, 2},
    {"m_gives", "gives", "Damage given", "How much its hits hurt others.", 0.25f, 0, 5, 1, "x", "None", 2},
    {"m_takes", "takes", "Damage taken", "How much each hit hurts.", 0.25f, 0, 5, 1, "x", "None", 2}};
struct Switch { const char *id, *key, *name, *about; bool usual; int part; };
constexpr Switch kSwitches[] = {
    {"m_weapons", "weapons", "Chicken launcher", "May fire exploding chickens.", true, 1},
    {"m_hurt", "hurt", "Can be damaged", "Off: nothing can wreck it.", true, 1}};
constexpr Number kOfZone[] = {
    {"m_zone_r", "radius", "Zone size", "Metres from the middle to the edge.", 5, 5, 250, 20, " m", nullptr, 3},
    {"m_zone_p", "points", "Points in the zone", "Every second, for each car inside.", 1, 0, 20, 0, " a second", "None", 3},
    {"m_zone_h", "hurts", "Damage outside", "Every second, for each car outside the zone.", 0.01f, 0, 0.5f, 0, "", "None", 3}};
constexpr struct { const char *word, *reads; } kCharacters[] = {{"", "As the skill level"}, {"rookie", "Beginner"}, {"ordinary", "Steady"}, {"survivor", "Careful"},
                                                                {"hunter", "Hunter"}, {"avenger", "Pays you back"}, {"kamikaze", "Reckless"}};
constexpr struct { const char *word, *reads; } kOrders[] = {{"native", "Their usual way"}, {"hunt_role", "Attack"}, {"survive_passive", "Stay out of trouble"}, {"stay_in_zone", "Hold the zone"}};

Json parse(const std::string &s) { Json j = Json::parse(s, nullptr, false); return j.is_object() ? j : Json(); }
std::string reads(float v, const char *unit, const char *none) {
    if (none && std::fabs(v) < 0.0005f) return none;
    char b[40];
    std::snprintf(b, sizeof b, "%.2f", static_cast<double>(v));
    std::string s = b;
    while (s.back() == '0') s.pop_back();
    if (s.back() == '.') s.pop_back();
    return s + unit;
}
std::string clock(float s) {
    if (s <= 0) return "None";
    char b[24];
    std::snprintf(b, sizeof b, "%d:%02d", static_cast<int>(s) / 60, static_cast<int>(s) % 60);
    return b;
}
bool has(const Json &rules, const char *ending) {
    const auto it = rules.find("ends");
    if (it == rules.end()) return !std::strcmp(ending, "last_car");
    return std::find(it->begin(), it->end(), ending) != it->end();
}
void ends(Json &rules, const char *ending, bool on) {
    Json list = Json::array();
    for (const char *e : {"last_car", "last_side", "score", "time", "all_home"}) if (std::strcmp(e, ending) ? has(rules, e) : on) list.push_back(e);
    if (list.empty()) {   // something has to end it
        list.push_back("time");
        rules["time_limit"] = 180;
    }
    rules["ends"] = std::move(list);
}
std::vector<Json *> roles(Json &rules, int who) {
    std::vector<Json *> out;
    if (!rules.contains("roles") || rules["roles"].empty()) rules["roles"] = Json::array({{{"name", "driver"}}});
    for (size_t i = 0; i < rules["roles"].size(); ++i) if (who < 0 || static_cast<size_t>(who) >= rules["roles"].size() || i == static_cast<size_t>(who)) out.push_back(&rules["roles"][i]);
    return out;
}
int sides(const Json &rules) {
    std::vector<int> seen;
    for (const Json &r : rules.value("roles", Json::array())) if (const int s = r.value("side", 0); std::find(seen.begin(), seen.end(), s) == seen.end()) seen.push_back(s);
    return static_cast<int>(seen.size());
}
// A script of its own moves roles and zones about: taking those away under it would break it.
bool scripted(const Json &rules) { return rules.contains("when") && !rules["when"].empty(); }
template <class F> auto same(const std::vector<Json *> &of, F &&get, bool &mixed) {
    const auto first = get(*of[0]);
    mixed = std::any_of(of.begin(), of.end(), [&](const Json *r) { return get(*r) != first; });
    return first;
}
std::string character(const Json &role) {
    const auto it = role.find("traits");
    return it == role.end() ? "" : it->is_string() ? it->get<std::string>() : "own";
}
void step(Json &at, const Number &n, int by) {
    const float now = at.value(n.key, n.usual);
    at[n.key] = std::round(std::clamp(now + static_cast<float>(by) * n.by, n.low, n.high) * 1000) / 1000;
}
template <class T, size_t N> size_t find(const T (&list)[N], const std::string &word) {
    size_t i = 0;
    while (i < N && word != list[i].word) ++i;
    return i;
}
void give_order(Json &role, const std::string &word, const Json &rules) {
    for (const char *k : {"order", "of", "car", "zone", "route"}) role.erase(k);
    if (word == "native") return;
    role["order"] = word;
    if (word == "stay_in_zone") role["zone"] = rules["zones"][0]["name"];
    if (word == "hunt_role") {   // the other sides, or everybody
        Json of = Json::array();
        for (const Json &r : rules["roles"]) if (sides(rules) < 2 || r.value("side", 0) != role.value("side", 0)) of.push_back(r["name"]);
        role["of"] = std::move(of);
    }
}
}  // namespace

const char *const kParts[4] = {"Points and time", "Drivers", "Cars", "Zone"};

std::string from(std::string_view event) {
    if (event.substr(0, 6) == "Battle")
        return R"({"name":"Battle","ends":["score"],"score_target":10,"overtime":0,"roles":[{"name":"driver","lives":-1}]})";
    if (event == "Demolition Derby" || event == "Push-Off" || event == "Knock-Out")
        return R"({"name":")" + std::string(event) + R"(","ends":["last_car"],"order":["survived","score"],"roles":[{"name":"driver","lives":1}]})";
    return {};
}
std::string check(const std::string &rules) {
    const Json j = Json::parse(rules, nullptr, false);
    if (!j.is_object()) return "that is no JSON object";
    match::Rules r;
    match::Plot plot;
    std::string why;
    return match::read_rules(j, r, why) && plot.read(j, why) ? "" : why;
}

std::vector<Setting> settings(const std::string &text, int who) {
    Json j = parse(text);
    std::vector<Setting> out;
    if (!j.is_object()) return out;
    const auto add = [&](const char *id, const char *name, const char *about, std::string value, int part, float meter = -1, bool toggle = false) { out.push_back({id, name, about, std::move(value), part, toggle, meter}); };
    const auto number = [&](const Number &n, float v, bool mixed) { add(n.id, n.name, n.about, mixed ? "Mixed" : reads(v, n.unit, n.none), n.part, mixed ? -1.0f : std::clamp((v - n.low) / (n.high - n.low), 0.0f, 1.0f)); };
    const float limit = has(j, "time") ? j.value("time_limit", 0.0f) : 0, target = has(j, "score") ? j.value("score_target", 0.0f) : 0;
    add("m_time", "Time limit", "Whoever leads when it runs out wins.", clock(limit), 0, std::min(limit / 1800, 1.0f));
    add("m_target", "Points to win", "The first to get there wins.", reads(target, "", "None"), 0, std::min(target / 200, 1.0f));
    const bool teams = sides(j) > 1;
    add("m_last", teams ? "Last team wins" : "Last car wins", "It ends when nobody else is left.", has(j, "last_car") || has(j, "last_side") ? "On" : "Off", 0, -1, true);
    for (const Number &n : kOfRules) number(n, j.value(n.key, n.usual), false);

    if (!scripted(j)) add("m_teams", "Teams", "Two teams, red and blue.", teams ? "On" : "Off", 1, -1, true);
    const std::vector<Json *> of = roles(j, who);
    if (j["roles"].size() > 1) add("m_who", "Settings for", "Whose settings these are.", who < 0 || static_cast<size_t>(who) >= j["roles"].size() ? "Everybody" : j["roles"][static_cast<size_t>(who)].value("name", ""), 1);
    bool mixed = false;
    const int lives = same(of, [](const Json &r) { return r.value("lives", 1); }, mixed);
    add("m_lives", "Lives", "How often a car can be wrecked.", mixed ? "Mixed" : lives < 0 ? "Endless" : std::to_string(lives), 1, mixed ? -1.0f : lives < 0 ? 1.0f : std::min(static_cast<float>(lives) / 20, 1.0f));
    for (const Number &n : kOfDrivers) if (n.part == 1) { const float v = same(of, [&](const Json &r) { return r.value(n.key, n.usual); }, mixed); number(n, v, mixed); }
    for (const Switch &s : kSwitches) { const bool on = same(of, [&](const Json &r) { return r.value(s.key, s.usual); }, mixed); add(s.id, s.name, s.about, mixed ? "Mixed" : on ? "On" : "Off", s.part, -1, !mixed); }
    if (teams) { const bool on = same(of, [](const Json &r) { return r.value("hurts_friends", true); }, mixed); add("m_friends", "Hurt team mates", "Hits on your own team do damage.", mixed ? "Mixed" : on ? "On" : "Off", 1, -1, !mixed); }
    if (!scripted(j)) {
        const std::string order = same(of, [](const Json &r) { return r.value("order", "native"); }, mixed);
        const size_t k = find(kOrders, order);
        add("m_order", "Computer drivers", "What they try to do.", mixed ? "Mixed" : k < std::size(kOrders) ? kOrders[k].reads : "As made", 1);
    }
    const std::string temper = same(of, character, mixed);
    const size_t k = find(kCharacters, temper);
    add("m_temper", "Their temper", "How the computer drivers behave.", mixed ? "Mixed" : k < std::size(kCharacters) ? kCharacters[k].reads : "As made", 1);
    for (const Number &n : kOfDrivers) if (n.part == 2) { const float v = same(of, [&](const Json &r) { return r.value(n.key, n.usual); }, mixed); number(n, v, mixed); }

    const bool zone = j.contains("zones") && !j["zones"].empty();
    if (!scripted(j)) add("m_zone", "Zone", "A ring in the middle of the arena.", zone ? "On" : "Off", 3, -1, true);
    if (zone) {
        const Json &z = j["zones"][0];
        for (const Number &n : kOfZone) number(n, z.value(n.key, n.usual), false);
        if (teams) add("m_zone_c", "Must be alone", "No points while both teams are in the zone.", z.value("contested", false) ? "On" : "Off", 3, -1, true);
    }
    return out;
}

bool change(std::string &text, int &who, std::string_view id, int by) {
    Json j = parse(text);
    if (!j.is_object() || !by) return false;
    const int dir = by > 0 ? 1 : -1;
    const std::vector<Json *> of = roles(j, who);
    const auto round_trip = [&](const auto &list, size_t now) { const int n = static_cast<int>(std::size(list)); return static_cast<size_t>(((now < std::size(list) ? static_cast<int>(now) : -1) + dir + n) % n); };
    bool known = true;
    if (id == "m_who") {   // everybody, then one after the other
        const int n = static_cast<int>(j["roles"].size());
        who = (std::clamp(who, -1, n - 1) + 1 + dir + n + 1) % (n + 1) - 1;
        return true;
    } else if (id == "m_time") {
        const float now = has(j, "time") ? j.value("time_limit", 0.0f) : 0, next = std::clamp(now + static_cast<float>(by) * 30, 0.0f, 3600.0f);
        j["time_limit"] = next;
        ends(j, "time", next > 0);
    } else if (id == "m_target") {
        const float now = has(j, "score") ? j.value("score_target", 0.0f) : 0, one = now + static_cast<float>(dir) * 0.5f < 20 ? 1 : now + static_cast<float>(dir) * 0.5f < 100 ? 5 : 10;
        const float next = std::clamp(now + static_cast<float>(by) * one, 0.0f, 5000.0f);
        j["score_target"] = next;
        ends(j, "score", next > 0);
    } else if (id == "m_last") {
        const bool on = !(has(j, "last_car") || has(j, "last_side"));
        const bool teams = sides(j) > 1;
        ends(j, "last_car", on && !teams);
        ends(j, "last_side", on && teams);
        if (on && std::all_of(j["roles"].begin(), j["roles"].end(), [](const Json &r) { return r.value("lives", 1) < 0; }))
            for (Json &r : j["roles"]) r["lives"] = 1;      // with endless lives nobody is ever the last
    } else if (id == "m_teams" && !scripted(j)) {
        const bool last = has(j, "last_car") || has(j, "last_side");
        if (sides(j) > 1) {
            Json one = j["roles"][0];
            one["name"] = "driver";
            one["side"] = 0;
            one.erase("hurts_friends");
            if (one.value("order", "") == "hunt_role") one["of"] = Json::array({"driver"});
            j["roles"] = Json::array({one});
            for (const char *k : {"deal", "side_scores", "people"}) j.erase(k);
        } else {
            Json red = j["roles"][0], blue;
            give_order(red, "native", j);
            red["name"] = "red"; red["side"] = 0; red["hurts_friends"] = false; red["order"] = "hunt_role"; red["of"] = Json::array({"blue"});
            blue = red;
            blue["name"] = "blue"; blue["side"] = 1; blue["of"] = Json::array({"red"});
            j["roles"] = Json::array({red, blue});
            j["deal"] = Json::array({"red", "blue"});
            j["side_scores"] = true;
            j.erase("people");
        }
        for (Json &z : j.contains("zones") ? j["zones"] : j["roles"]) if (z.contains("radius")) z.erase("for"), z.erase("contested");
        ends(j, "last_car", last && sides(j) < 2);
        ends(j, "last_side", last && sides(j) > 1);
        who = -1;
    } else if (id == "m_lives") {   // endless, 1, 2 ..
        const int now = of[0]->value("lives", 1);
        int next = now < 0 ? (dir > 0 ? 1 : 50) : now + by;
        if (next < 1 || next > 50) next = match::kForever;
        for (Json *r : of) (*r)["lives"] = next;
        if (next < 0 && std::all_of(j["roles"].begin(), j["roles"].end(), [](const Json &r) { return r.value("lives", 1) < 0; })) ends(j, "last_car", false), ends(j, "last_side", false);
    } else if (id == "m_friends") {
        const bool on = !of[0]->value("hurts_friends", true);
        for (Json *r : of) (*r)["hurts_friends"] = on;
    } else if (id == "m_order" && !scripted(j)) {
        size_t next = round_trip(kOrders, find(kOrders, of[0]->value("order", "native")));
        if (!std::strcmp(kOrders[next].word, "stay_in_zone") && (!j.contains("zones") || j["zones"].empty())) next = dir > 0 ? 0 : next - 1;
        const Json before = j;
        for (Json *r : of) give_order(*r, kOrders[next].word, before);
    } else if (id == "m_temper") {
        const std::string next = kCharacters[round_trip(kCharacters, find(kCharacters, character(*of[0])))].word;
        for (Json *r : of) if (next.empty()) r->erase("traits"); else (*r)["traits"] = next;
    } else if (id == "m_zone" && !scripted(j)) {
        if (j.contains("zones") && !j["zones"].empty()) {
            j.erase("zones"); j.erase("arena_units");
            for (Json &r : j["roles"]) if (r.contains("zone")) give_order(r, "native", j);
        } else {
            j["zones"] = Json::array({{{"name", "ring"}, {"x", 0}, {"z", 0}, {"radius", 20}, {"points", 1}}});
            j["arena_units"] = true;
        }
    } else if (id == "m_zone_c") {
        if (!j.contains("zones") || j["zones"].empty()) return false;
        j["zones"][0]["contested"] = !j["zones"][0].value("contested", false);
    } else {
        known = false;
        for (const Number &n : kOfRules) if (id == n.id) step(j, n, by), known = true;
        for (const Number &n : kOfDrivers) if (id == n.id) {
            Json next = *of[0];
            step(next, n, by);
            for (Json *r : of) (*r)[n.key] = next[n.key];
            known = true;
        }
        for (const Switch &s : kSwitches) if (id == s.id) { const bool on = !of[0]->value(s.key, s.usual); for (Json *r : of) (*r)[s.key] = on; known = true; }
        for (const Number &n : kOfZone) if (id == n.id && j.contains("zones") && !j["zones"].empty()) step(j["zones"][0], n, by), known = true;
    }
    if (!known) return false;
    const std::string next = j.dump();
    if (!check(next).empty()) return false;
    text = next;
    return true;
}

int changed(const std::string &a, const std::string &b) {
    const Json x = parse(a), y = parse(b);
    return x == y ? 0 : static_cast<int>(Json::diff(x, y).size());
}
}  // namespace mode_words
