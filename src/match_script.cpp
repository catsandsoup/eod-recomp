#include "match_script.h"

#include "../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>

namespace match {
namespace {
using Json = nlohmann::json;
struct Wrong { std::string what; };

constexpr const char *kEnds[] = {"last_car", "last_side", "score", "time", "all_home"};
constexpr const char *kOrder[] = {"score", "home", "survived", "wrecks", "fewest_lost", "damage_given", "least_damage", "zone_time"};
constexpr struct { const char *name; ai::Traits traits; } kCharacters[] = {
    {"ordinary", ai::kOrdinary}, {"kamikaze", ai::kKamikaze}, {"survivor", ai::kSurvivor}, {"hunter", ai::kHunter}, {"avenger", ai::kAvenger}, {"rookie", ai::kRookie}};

// Every word of an object has to be understood: a misspelt rule is an error, not a rule that silently does nothing.
class Words {
public:
    explicit Words(const Json &j) : j_(j) { if (!j.is_object()) throw Wrong{"expected an object, got " + j.dump().substr(0, 60)}; }
    const Json *find(const char *key) {
        known_.push_back(key);
        const auto it = j_.find(key);
        return it == j_.end() ? nullptr : &*it;
    }
    void number(const char *key, float &out) {
        if (const Json *v = find(key)) {
            if (!v->is_number() || !std::isfinite(v->get<float>())) throw Wrong{std::string(key) + " has to be a number"};
            out = v->get<float>();
        }
    }
    template <class T> void whole(const char *key, T &out, int low, int high) {
        if (const Json *v = find(key)) {
            if (!v->is_number_integer() || v->get<int64_t>() < low || v->get<int64_t>() > high)
                throw Wrong{std::string(key) + " has to be a whole number from " + std::to_string(low) + " to " + std::to_string(high)};
            out = static_cast<T>(v->get<int64_t>());
        }
    }
    void yes(const char *key, bool &out) {
        if (const Json *v = find(key)) {
            if (!v->is_boolean()) throw Wrong{std::string(key) + " has to be true or false"};
            out = v->get<bool>();
        }
    }
    void text(const char *key, std::string &out, size_t most) {
        if (const Json *v = find(key)) {
            if (!v->is_string() || v->get<std::string>().size() > most) throw Wrong{std::string(key) + " has to be a text of at most " + std::to_string(most) + " letters"};
            out = v->get<std::string>();
        }
    }
    void done() const {
        for (const auto &[key, value] : j_.items()) {
            bool ok = false;
            for (const char *k : known_) ok |= key == k;
            if (!ok) throw Wrong{"nobody knows the word \"" + key + "\""};
        }
    }
private:
    const Json &j_;
    std::vector<const char *> known_;
};
template <size_t N> int one_of(const Json &v, const char *const (&names)[N], const char *what) {
    for (size_t i = 0; i < N; ++i) if (v.is_string() && v.get<std::string>() == names[i]) return static_cast<int>(i);
    throw Wrong{v.dump() + " is no " + what};
}
int role_of(const Json &v, const Rules &r) {
    for (size_t i = 0; i < r.roles.size(); ++i) if (v.is_string() && v.get<std::string>() == r.roles[i].name) return static_cast<int>(i);
    throw Wrong{"there is no role " + v.dump()};
}
int zone_of(const Json &v, const Rules &r) {
    for (size_t i = 0; i < r.zones.size(); ++i) if (v.is_string() && v.get<std::string>() == r.zones[i].name) return static_cast<int>(i);
    throw Wrong{"there is no zone " + v.dump()};
}
uint32_t roles_of(const Json &v, const Rules &r) {
    if (!v.is_array()) return 1u << role_of(v, r);
    uint32_t bits = 0;
    for (const Json &one : v) bits |= 1u << role_of(one, r);
    return bits;
}

void read_may(Words &w, Permissions &p, const Rules &r) {
    w.whole("side", p.side, 0, 31);
    w.whole("lives", p.lives, kForever, 1000);
    if (p.lives == 0) throw Wrong{"lives has to be -1 for endless ones, or 1 or more"};
    w.number("respawn_after", p.respawn_after); w.number("safe_after_respawn", p.safe_after_respawn);
    w.yes("attacks", p.attacks); w.yes("weapons", p.weapons); w.yes("hurt", p.hurt); w.yes("hurts_friends", p.hurts_friends);
    w.yes("targetable", p.targetable); w.yes("scores", p.scores); w.yes("must_win", p.must_win);
    if (const Json *v = w.find("after_wreck")) p.after_wreck = *v == "same" ? kSame : static_cast<uint8_t>(role_of(*v, r));
    w.number("gives", p.gives); w.number("takes", p.takes);
    w.number("speed", p.speed); w.number("power", p.power); w.number("grip", p.grip); w.number("mass", p.mass);
}
bool read_order(Words &w, ai::Intent &out, const Rules &r) {
    const Json *order = w.find("order");
    const Json *zone = w.find("zone"), *of = w.find("of"), *car = w.find("car");
    if (!order) {
        if (zone || of || car) throw Wrong{"zone, of and car belong to an order"};
        w.find("route"); w.find("top_speed"); w.find("fire");
        return false;
    }
    ai::Intent i;
    if (!order->is_string() || !ai::parse(order->get<std::string>().c_str(), i.want)) throw Wrong{order->dump() + " is no order"};
    if (zone) i.zone = static_cast<uint8_t>(zone_of(*zone, r));
    if (of) i.roles = roles_of(*of, r);
    w.whole("car", i.car, 0, kMaxCars - 1); w.whole("route", i.route, 0, 7);
    w.number("top_speed", i.speed); w.yes("fire", i.weapons);
    if (i.speed < 0) throw Wrong{"top_speed cannot be below zero"};
    using ai::Want;
    if ((i.want == Want::SeekZone || i.want == Want::StayInZone || i.want == Want::DefendZone) && !zone) throw Wrong{order->get<std::string>() + " needs a zone"};
    if ((i.want == Want::FleeRole || i.want == Want::HuntRole) && !i.roles) throw Wrong{order->get<std::string>() + " needs \"of\": a role"};
    if ((i.want == Want::FleeCar || i.want == Want::HuntCar || i.want == Want::EscortCar) && i.car == ai::kNobody) throw Wrong{order->get<std::string>() + " needs a car"};
    out = i;
    return true;
}
ai::Traits read_traits(const Json &v, ai::Traits t) {
    if (v.is_string()) {
        for (const auto &c : kCharacters) if (v.get<std::string>() == c.name) return c.traits;
        throw Wrong{v.dump() + " is no character"};
    }
    Words w(v);
    w.number("aggression", t.aggression); w.number("risk_taking", t.risk_taking); w.number("self_preservation", t.self_preservation);
    w.number("intelligence", t.intelligence); w.number("grudge_memory", t.grudge_memory);
    w.done();
    for (float f : {t.aggression, t.risk_taking, t.self_preservation, t.intelligence, t.grudge_memory}) if (f < 0 || f > 1) throw Wrong{"a trait goes from 0 to 1"};
    return t;
}
void read_zone(Words &w, Zone &z, const Rules &r) {
    w.number("x", z.shape.at.x); w.number("z", z.shape.at.z); w.number("radius", z.shape.radius); w.number("length", z.shape.half_z); w.number("yaw", z.shape.yaw);
    if (z.shape.radius <= 0) throw Wrong{"a zone needs a radius"};
    if (const Json *v = w.find("for")) z.roles = roles_of(*v, r);
    w.number("points", z.points_per_second); w.number("hurts", z.hurts_per_second);
    w.yes("hurts_inside", z.hurts_inside); w.yes("contested", z.contested); w.yes("on", z.on); w.yes("shown", z.shown);
}
void read_plain(Words &w, Rules &r) {
    w.text("name", r.name, 40);
    w.number("countdown", r.countdown); w.number("time_limit", r.time_limit); w.number("score_target", r.score_target);
    w.number("overtime", r.overtime); w.number("credit_for", r.credit_for);
    w.number("per_wreck", r.per_wreck); w.number("per_loss", r.per_loss); w.number("per_home", r.per_home); w.number("per_second_alive", r.per_second_alive);
    w.yes("side_scores", r.side_scores); w.whole("time_winner", r.time_winner, 0, 31);
    if (const Json *v = w.find("ends")) {
        if (!v->is_array() || v->empty()) throw Wrong{"ends has to be a list"};
        r.endings = 0;
        for (const Json &one : *v) r.endings |= 1u << one_of(one, kEnds, "ending");
    }
    if (const Json *v = w.find("order")) {
        if (!v->is_array() || v->empty()) throw Wrong{"order has to be a list"};
        std::vector<Key> keys;
        for (const Json &one : *v) keys.push_back(static_cast<Key>(one_of(one, kOrder, "way to rank")));
        for (Key k : std::exchange(r.order, {})) keys.push_back(k);   // what is not named follows in its usual order
        size_t n = 0;
        for (Key k : keys) if (n < r.order.size() && std::find(r.order.begin(), r.order.begin() + static_cast<long>(n), k) == r.order.begin() + static_cast<long>(n)) r.order[n++] = k;
    }
    if ((r.endings & kScore) && r.score_target <= 0) throw Wrong{"an end by score needs a score_target"};
    if ((r.endings & kTime) && r.time_limit <= 0) throw Wrong{"an end by time needs a time_limit"};
}

std::vector<int> who_of(Words &w, const Match &m) {
    const Json *v = w.find("who");
    if (!v) throw Wrong{"who?"};
    Words who(*v);
    std::vector<int> cars;
    int car = -1; bool all = false;
    who.whole("car", car, 0, kMaxCars - 1); who.yes("all", all);
    const Json *role = who.find("role");
    who.done();
    if ((car >= 0) + all + (role != nullptr) != 1) throw Wrong{"who has to be one of car, role and all"};
    const int r = role ? role_of(*role, m.rules()) : -1;
    for (int i = 0; i < kMaxCars; ++i)
        if (m.car(i).in_field && (all || i == car || (role && m.car(i).role == r))) cars.push_back(i);
    if (car >= 0 && cars.empty()) throw Wrong{"car " + std::to_string(car) + " is not in the match"};
    return cars;
}
void one(Match &m, const Json &j) {
    Words w(j);
    std::string verb;
    w.text("do", verb, 20);
    if (verb == "order") {
        const std::vector<int> cars = who_of(w, m);
        ai::Intent i;
        if (!read_order(w, i, m.rules())) throw Wrong{"which order?"};
        w.done();
        const Json &who = j["who"];
        if (who.contains("role")) m.order_role(role_of(who["role"], m.rules()), i);   // also whoever gets the role later
        else for (int car : cars) m.order(car, i);
    } else if (verb == "may") {
        for (int car : who_of(w, m)) {
            Permissions p = m.car(car).can;
            read_may(w, p, m.rules());
            *m.permissions(car) = p;
        }
        Permissions none;
        const Json &who = j["who"];
        // also whoever gets the role later
        read_may(w, who.contains("role") ? m.rules().roles[static_cast<size_t>(role_of(who["role"], m.rules()))].can : none, m.rules());
        w.done();
    } else if (verb == "traits") {
        const std::vector<int> cars = who_of(w, m);
        const Json *t = w.find("traits");
        if (!t) throw Wrong{"which traits?"};
        w.done();
        for (int car : cars) m.character(car, read_traits(*t, m.car(car).traits));
    } else if (verb == "role") {
        const std::vector<int> cars = who_of(w, m);
        const Json *to = w.find("to");
        if (!to) throw Wrong{"to which role?"};
        const int r = role_of(*to, m.rules());
        w.done();
        for (int car : cars) m.set_role(car, static_cast<uint8_t>(r));
    } else if (verb == "zone") {
        const Json *z = w.find("zone");
        if (!z) throw Wrong{"which zone?"};
        const int k = zone_of(*z, m.rules());
        read_zone(w, m.rules().zones[static_cast<size_t>(k)], m.rules());
        w.done();
    } else if (verb == "score") {
        const std::vector<int> cars = who_of(w, m);
        float points = 0;
        w.number("points", points);
        w.done();
        for (int car : cars) m.add_score(car, points);
    } else if (verb == "rules") {
        read_plain(w, m.rules());
        w.done();
    } else if (verb == "say") {
        std::string text;
        w.text("text", text, 80);
        w.done();
        if (text.empty()) throw Wrong{"say what?"};
        m.say(std::move(text));
    } else if (verb == "end") {
        int side = kNobody;
        w.whole("side", side, 0, 31);
        w.done();
        m.end(side);
    } else {
        throw Wrong{"nobody knows how to do \"" + verb + "\""};
    }
}
}  // namespace

bool read_rules(const Json &j, Rules &out, std::string &error) try {
    Rules r = out;
    Words w(j);
    // Names first: roles and zones refer to each other.
    const Json *roles = w.find("roles"), *zones = w.find("zones");
    const auto names = [](const Json &list, const char *what, size_t most, auto &into) {
        if (!list.is_array() || list.empty() || list.size() > most) throw Wrong{std::string(what) + " has to be a list of 1 to " + std::to_string(most)};
        into.clear();
        for (const Json &one : list) {
            if (!one.is_object() || !one.contains("name") || !one["name"].is_string() || one["name"].get<std::string>().empty()) throw Wrong{std::string("each of the ") + what + " needs a name"};
            for (const auto &o : into) if (o.name == one["name"].template get<std::string>()) throw Wrong{"two " + std::string(what) + " are called " + one["name"].dump()};
            into.emplace_back().name = one["name"].template get<std::string>();
        }
    };
    if (roles) names(*roles, "roles", kMaxRoles, r.roles);
    if (zones && !zones->empty()) names(*zones, "zones", kMaxZones, r.zones);
    else if (zones) r.zones.clear();
    for (size_t i = 0; roles && i < roles->size(); ++i) {
        Words one((*roles)[i]);
        one.find("name");
        read_may(one, r.roles[i].can, r);
        read_order(one, r.roles[i].wants, r);
        if (const Json *t = one.find("traits")) r.roles[i].traits = read_traits(*t, {}), r.roles[i].own_traits = true;
        one.done();
    }
    for (size_t i = 0; zones && i < zones->size(); ++i) {
        Words one((*zones)[i]);
        one.find("name");
        read_zone(one, r.zones[i], r);
        one.done();
    }
    read_plain(w, r);
    w.done();
    r.clean();
    out = std::move(r);
    return true;
} catch (const Wrong &e) {
    error = e.what;
    return false;
}

bool carry_out(Match &m, const Json &j, std::string &error) try {
    if (!m.on()) throw Wrong{"no match is running"};
    Match next = m;   // all of it or none of it
    if (j.is_array()) for (const Json &o : j) one(next, o);
    else one(next, j);
    m = std::move(next);
    return true;
} catch (const Wrong &e) {
    error = e.what;
    return false;
}

const char *name(Phase p) { constexpr const char *k[] = {"off", "countdown", "running", "overtime", "over"}; return k[static_cast<int>(p)]; }
const char *name(What w) {
    constexpr const char *k[] = {"go", "wrecked", "out", "respawn", "role_changed", "zone_entered", "zone_left", "zone_contested", "new_leader", "overtime", "over", "text"};
    return k[static_cast<int>(w)];
}
Json describe(const Match &m) {
    Json r = {{"phase", name(m.phase())}, {"name", m.rules().name}, {"clock", m.clock()}, {"left", m.left()}, {"winner", m.winner()}, {"winner_side", m.winner_side()}};
    Json cars = Json::array();
    for (const Standing s : m.ranking()) {
        const CarState &c = m.car(s.car);
        cars.push_back({{"car", s.car}, {"place", s.place}, {"role", c.role < m.rules().roles.size() ? m.rules().roles[c.role].name : ""}, {"side", c.can.side}, {"in", m.in(s.car)},
                        {"wrecked", c.wrecked}, {"lives", c.lives}, {"score", c.score}, {"wrecks", c.wrecks}, {"lost", c.lost}, {"zone_time", c.zone_time}, {"order", ai::name(c.wants.want)},
                        {"weapons", c.can.weapons}, {"speed", c.can.speed}});
    }
    r["cars"] = std::move(cars);
    Json zones = Json::array();
    for (const Zone &z : m.rules().zones) zones.push_back({{"name", z.name}, {"x", z.shape.at.x}, {"z", z.shape.at.z}, {"radius", z.shape.radius}, {"on", z.on}});
    r["zones"] = std::move(zones);
    return r;
}
}  // namespace match
