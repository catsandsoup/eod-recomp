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
constexpr const char *kOrder[] = {"score", "home", "survived", "wrecks", "fewest_lost", "damage_given", "least_damage", "zone_time", "on_track"};
constexpr const char *kOfIt[] = {"on_track", "place", "lap", "score", "lives", "wrecks"};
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
            if (!v->is_number_integer() || (v->is_number_unsigned() && v->get<uint64_t>() > INT32_MAX) || v->get<int64_t>() < low || v->get<int64_t>() > high)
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
    w.number("speed", p.speed); w.number("power", p.power); w.number("grip", p.grip); w.number("mass", p.mass); w.number("torch", p.torch);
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
    w.number("per_lit", r.per_lit); w.number("hay_regrows", r.hay_regrows);
    if (const Json *v = w.find("people")) r.people = static_cast<uint8_t>(role_of(*v, r));
    w.yes("side_scores", r.side_scores); w.whole("time_winner", r.time_winner, 0, 31);
    if (r.time_winner != kSame && std::none_of(r.roles.begin(), r.roles.end(), [&](const Role &o) { return o.can.side == r.time_winner; }))
        throw Wrong{"nobody plays for side " + std::to_string(r.time_winner)};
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
        if (i.car != ai::kNobody && !m.car(i.car).in_field) throw Wrong{"car " + std::to_string(i.car) + " is not in the match"};
        if (who.contains("car") && cars[0] == i.car) throw Wrong{"a car cannot be ordered after itself"};
        if (who.contains("role")) m.order_role(role_of(who["role"], m.rules()), i);   // also whoever gets the role later
        else for (int car : cars) m.order(car, i);
    } else if (verb == "may") {
        for (int car : who_of(w, m)) {
            Permissions p = m.car(car).can;
            read_may(w, p, m.rules());
            *m.permissions(car) = p;
            if (j.contains("lives")) m.set_lives(car, p.lives);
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
        Zone &zone = m.rules().zones[static_cast<size_t>(k)];
        read_zone(w, zone, m.rules());
        float grow = 0, least = 1;
        w.number("grow", grow); w.number("least", least);
        if (grow > 0) zone.shape.radius += grow;
        else if (grow < 0) zone.shape.radius = std::max(zone.shape.radius + grow, std::min(zone.shape.radius, std::max(least, 1.0f)));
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
        bool plays = side == kNobody;
        for (int i = 0; i < kMaxCars; ++i) plays |= m.car(i).in_field && m.car(i).can.side == side;
        if (!plays) throw Wrong{"nobody plays for side " + std::to_string(side)};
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
            if (!one.is_object() || !one.contains("name") || !one["name"].is_string() || one["name"].get<std::string>().empty() || one["name"].get<std::string>().size() > 20) throw Wrong{std::string("each of the ") + what + " needs a name of at most 20 letters"};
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
    if (const Json *v = w.find("deal")) {
        if (!v->is_array() || v->empty() || v->size() > kMaxCars) throw Wrong{"deal has to be a list of roles"};
        r.deal.clear();
        for (const Json &one : *v) r.deal.push_back(static_cast<uint8_t>(role_of(one, r)));
    }
    w.yes("arena_units", r.arena_units);
    if (r.arena_units) for (const Zone &z : r.zones) if (std::fabs(z.shape.at.x) > 1 || std::fabs(z.shape.at.z) > 1) throw Wrong{"with arena_units x and z go from -1 to 1"};
    w.find("when");   // Plot reads those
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
    next.tidy();
    m = std::move(next);
    return true;
} catch (const Wrong &e) {
    error = e.what;
    return false;
}

// ---- What an event does by itself ----
bool Plot::read(const Json &rules, std::string &error) try {
    std::vector<When> list;
    Rules r;
    if (!read_rules(rules, r, error)) return false;
    const auto it = rules.find("when");
    if (it == rules.end()) { when_.clear(); return true; }
    if (!it->is_array() || it->size() > 64) throw Wrong{"when has to be a list of at most 64"};
    for (const Json &one : *it) try {
        Words w(one);
        When n;
        if (const Json *v = w.find("happens")) {
            for (int k = 0; k <= static_cast<int>(What::Lit); ++k) if (k != static_cast<int>(What::Over) && k != static_cast<int>(What::Text) && *v == name(static_cast<What>(k))) n.what = k;
            if (n.what == kNobody) throw Wrong{v->dump() + " never happens"};
        }
        const Json *role = w.find("role"), *by = w.find("by"), *zone = w.find("zone"), *ifs = w.find("if"), *act = w.find("do"), *pick = w.find("pick");
        if (role) n.roles = roles_of(*role, r);
        if (by && *by == "nobody") n.by_nobody = true;
        else if (by) n.by = roles_of(*by, r);
        if (zone) n.zone = zone_of(*zone, r);
        if ((role || by || zone) && n.what == kNobody) throw Wrong{"role, by and zone belong to something that happens"};
        if (zone && n.what != static_cast<int>(What::ZoneEntered) && n.what != static_cast<int>(What::ZoneLeft)) throw Wrong{"zone goes with zone_entered and zone_left"};
        w.number("at", n.at); w.number("every", n.every); w.whole("times", n.times, 1, 100000);
        if ((n.at >= 0 || n.every > 0) && n.what != kNobody) throw Wrong{"a time and something that happens are two different whens"};
        if (one.contains("at") && n.at < 0) throw Wrong{"at cannot be below zero"};
        if (one.contains("every") && n.every < 0.5f) throw Wrong{"every has to be at least half a second"};
        for (const Json &c : !ifs ? Json::array() : ifs->is_array() ? *ifs : Json::array({*ifs})) {
            Words cw(c);
            If f;
            const Json *cars = cw.find("cars_of"), *inside = cw.find("inside"), *of_it = cw.find("it");
            if (of_it) {
                for (int k = 0; k < static_cast<int>(std::size(kOfIt)); ++k) if (*of_it == kOfIt[k]) f.of_it = k;
                if (f.of_it == kNobody) throw Wrong{"no car has a " + of_it->dump()};
                if (n.what == kNobody || n.what == static_cast<int>(What::Go) || n.what == static_cast<int>(What::Overtime)) throw Wrong{"it goes with something that happens to a car"};
            }
            if (cars) f.roles = roles_of(*cars, r);
            if (inside) f.zone = zone_of(*inside, r);
            cw.whole("points_of", f.side, 0, 31); cw.whole("ahead_of", f.against, 0, 31);
            cw.number("at_least", f.least); cw.number("at_most", f.most);
            cw.done();
            if ((cars != nullptr) + (f.side != kNobody) + (of_it != nullptr) != 1) throw Wrong{"an if counts one of cars_of, points_of and it"};
            if ((inside && !cars) || (f.against != kNobody && f.side == kNobody)) throw Wrong{"inside goes with cars_of, ahead_of with points_of"};
            if (!c.contains("at_least") && !c.contains("at_most")) throw Wrong{"an if needs at_least or at_most"};
            n.ifs.push_back(f);
        }
        if (n.what == kNobody && n.at < 0 && n.every <= 0 && n.ifs.empty()) throw Wrong{"when what?"};
        const auto actions = [](const Json &v) { if (!v.is_object() && !(v.is_array() && !v.empty())) throw Wrong{"do what?"}; return v.is_array() ? v : Json::array({v}); };
        if (!act && !pick) throw Wrong{"do what?"};
        n.act = act ? actions(*act) : Json::array();
        n.pick = Json::array();
        if (pick) {
            if (!pick->is_array() || pick->size() < 2 || pick->size() > 32) throw Wrong{"pick needs 2 to 32 lists to choose from"};
            for (const Json &one_of : *pick) n.pick.push_back(actions(one_of));
        }
        std::vector<Json> all{n.act};
        for (const Json &one_of : n.pick) all.push_back(one_of);
        w.done();
        if (r.arena_units) for (const Json &some : all) for (const Json &a : some) for (const char *k : {"x", "z"})
            if (a.is_object() && a.contains(k) && a[k].is_number() && std::fabs(a[k].get<double>()) > 1) throw Wrong{"with arena_units x and z go from -1 to 1"};
        // The rehearsal: three cars of every role, "it" and "by" two of them.
        std::vector<uint8_t> cast;
        for (int k = 0; k < 3; ++k) for (size_t i = 0; i < r.roles.size(); ++i) cast.push_back(static_cast<uint8_t>(i));
        Rules stage = r;
        stage.countdown = 0;
        for (const Json &some : all) {
            Match m;
            m.start(stage, cast, 1);
            m.add_score(2 * static_cast<int>(r.roles.size()), 1);
            Plot alone;
            alone.act(m, some, 0, static_cast<int>(r.roles.size()));
            if (!alone.troubles_.empty()) throw Wrong{alone.troubles_[0]};
        }
        list.push_back(std::move(n));
    } catch (const Wrong &e) { throw Wrong{"when " + std::to_string(list.size() + 1) + ": " + e.what}; }
    when_ = std::move(list);
    return true;
} catch (const Wrong &e) {
    error = e.what;
    return false;
}
void Plot::start(uint32_t seed) {
    rng_ = seed * 2654435761u | 1;
    news_.clear();
    troubles_.clear();
    for (When &w : when_) w.fired = 0, w.picked = kNobody, w.held = false, w.next = w.at >= 0 ? w.at : w.every > 0 ? w.every : -1;
}
void Plot::fit(Rules &r, const Arena &a) {
    if (!r.arena_units) return;
    r.arena_units = false;
    for (Zone &z : r.zones) z.shape.at = {a.x + z.shape.at.x * a.half_x, a.z + z.shape.at.z * a.half_z};
    const auto metres = [&](Json &list) { for (Json &j : list) if (j.value("do", "") == "zone") {
        if (j.contains("x")) j["x"] = a.x + j["x"].get<float>() * a.half_x;
        if (j.contains("z")) j["z"] = a.z + j["z"].get<float>() * a.half_z;
    } };
    for (When &w : when_) { metres(w.act); for (Json &list : w.pick) metres(list); }
    r.clean();
}
std::vector<std::string> Plot::take_troubles() { return std::exchange(troubles_, {}); }
bool Plot::holds(const Match &m, const When &w, int it) const {
    for (const If &f : w.ifs) {
        float n = 0;
        if (f.of_it != kNobody) {
            if (it < 0) return false;
            const CarState &c = m.car(it);
            uint16_t place = 0;
            if (f.of_it == 1) for (const Standing s : m.ranking()) if (s.car == it) place = s.place;
            const float of[] = {static_cast<float>(c.on_track), static_cast<float>(place), static_cast<float>(c.lap), c.score, static_cast<float>(c.lives), static_cast<float>(c.wrecks)};
            n = of[f.of_it];
        } else if (f.roles) {
            for (int i = 0; i < kMaxCars; ++i) n += m.in(i) && (f.roles >> m.car(i).role & 1) && (f.zone == kNobody || (m.car(i).zones >> f.zone & 1));
        } else {
            n = m.side_score(static_cast<uint8_t>(f.side)) - (f.against == kNobody ? 0 : m.side_score(static_cast<uint8_t>(f.against)));
        }
        if (n < f.least || n > f.most) return false;
    }
    return true;
}
uint32_t Plot::dice(uint32_t n) {
    rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5;
    return rng_ % n;
}
void Plot::act(Match &m, const Json &list, int it, int by) {
    // Everybody named in it is found before the first action changes who is what.
    std::vector<Json> all;
    for (const Json &one : list) {
        Json j = one;
        bool there = true;
        const auto car = [&](const Json &v) -> int {
            if (v == "it") return it;
            if (v == "by") return by;
            if (v == "leader") { const auto r = m.ranking(); return r.empty() ? kNobody : r[0].car; }
            throw Wrong{v.dump() + " is nobody"};
        };
        if (j.is_object()) try {
            if (j.contains("who")) {
                const Json who = j["who"];
                int c = kNobody;
                if (who.is_string()) c = car(who);
                else if (who.is_object() && who.contains("one_of")) {
                    if (who.size() != 1) throw Wrong{"one_of stands alone"};
                    const uint32_t roles = roles_of(who["one_of"], m.rules());
                    std::vector<int> some;
                    for (int i = 0; i < kMaxCars; ++i) if (i != it && m.in(i) && !m.car(i).wrecked && (roles >> m.car(i).role & 1)) some.push_back(i);
                    if (!some.empty()) c = some[dice(static_cast<uint32_t>(some.size()))];
                } else c = -2;
                if (c == kNobody) there = false;
                else if (c >= 0) j["who"] = {{"car", c}};
            }
            if (j.contains("car") && j["car"].is_string()) { const int c = car(j["car"]); if (c == kNobody) there = false; else j["car"] = c; }
        } catch (const Wrong &e) { troubles_.push_back(e.what); continue; }
        if (there) all.push_back(std::move(j));
    }
    for (const Json &j : all) if (std::string why; !carry_out(m, j, why)) troubles_.push_back(why);
}
void Plot::step(Match &m, std::span<const Happening> happened) {
    if (!m.running()) return;
    if (troubles_.size() > 64) troubles_.clear();
    int fired = 0;
    const auto fire = [&](When &w, int it, int by) { 
        if (!m.running()) return;
        ++fired, ++w.fired;
        act(m, w.act, it, by);
        if (w.pick.empty()) return;
        const int n = static_cast<int>(w.pick.size());
        w.picked = w.picked == kNobody ? static_cast<int>(dice(static_cast<uint32_t>(n))) : (w.picked + 1 + static_cast<int>(dice(static_cast<uint32_t>(n - 1)))) % n;
        act(m, w.pick[static_cast<size_t>(w.picked)], it, by);
    };
    const auto spent = [](const When &w) { return w.times && w.fired >= w.times; };
    // So much a step: whens that set each other off for ever take turns with the game, and the rest waits its turn.
    news_.insert(news_.end(), happened.begin(), happened.end());
    if (news_.size() > 1024) news_.resize(1024);
    size_t done = 0;
    for (; done < news_.size() && fired < 32; ++done) for (When &w : when_) {
        const Happening h = news_[done];
        if (w.what != static_cast<int>(h.what) || spent(w)) continue;
        const bool zone = h.what == What::ZoneEntered || h.what == What::ZoneLeft;
        if (w.roles != ~0u && (h.role == kSame || !(w.roles >> h.role & 1))) continue;
        if (w.by_nobody ? h.other != kNobody : w.by != ~0u && (h.other_role == kSame || !(w.by >> h.other_role & 1))) continue;
        if (w.zone != kNobody && h.other != w.zone) continue;
        if (holds(m, w, h.car)) fire(w, h.car, zone ? kNobody : h.other);
    }
    news_.erase(news_.begin(), news_.begin() + static_cast<long>(done));
    for (When &w : when_) {
        if (w.what != kNobody || spent(w)) continue;
        if (w.next >= 0) {
            if (m.clock() < w.next) continue;
            w.next = w.every > 0 ? std::max(w.next + w.every, m.clock()) : 1e9f;
            if (holds(m, w, kNobody)) fire(w, kNobody, kNobody);
        } else if (w.at < 0 && w.every <= 0) {
            const bool now = holds(m, w, kNobody);
            if (now && !w.held) fire(w, kNobody, kNobody);
            w.held = now;
        }
    }
}

const char *name(Phase p) { constexpr const char *k[] = {"off", "countdown", "running", "overtime", "over"}; return k[static_cast<int>(p)]; }
const char *name(What w) {
    constexpr const char *k[] = {"go", "wrecked", "out", "respawn", "role_changed", "zone_entered", "zone_left", "zone_contested", "new_leader", "overtime", "over", "text", "lap", "finished", "trailer_lost", "lit"};
    return k[static_cast<int>(w)];
}
Json describe(const Match &m) {
    Json r = {{"phase", name(m.phase())}, {"name", m.rules().name}, {"clock", m.clock()}, {"left", m.left()}, {"winner", m.winner()}, {"winner_side", m.winner_side()}, {"hay", m.hay()}, {"hay_lit", m.lit_now()}};
    Json cars = Json::array();
    for (const Standing s : m.ranking()) {
        const CarState &c = m.car(s.car);
        cars.push_back({{"car", s.car}, {"place", s.place}, {"role", c.role < m.rules().roles.size() ? m.rules().roles[c.role].name : ""}, {"side", c.can.side}, {"in", m.in(s.car)},
                        {"wrecked", c.wrecked}, {"lives", c.lives}, {"score", c.score}, {"wrecks", c.wrecks}, {"lap", c.lap}, {"on_track", c.on_track}, {"home", c.home}, {"trailer_lost", c.trailer_lost}, {"lost", c.lost}, {"zone_time", c.zone_time}, {"order", ai::name(c.wants.want)},
                        {"weapons", c.can.weapons}, {"speed", c.can.speed}});
    }
    r["cars"] = std::move(cars);
    Json zones = Json::array();
    for (const Zone &z : m.rules().zones) zones.push_back({{"name", z.name}, {"x", z.shape.at.x}, {"z", z.shape.at.z}, {"radius", z.shape.radius}, {"on", z.on}});
    r["zones"] = std::move(zones);
    return r;
}
}  // namespace match
