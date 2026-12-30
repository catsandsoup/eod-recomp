// Attacks on the match system (event_rules.h, match_script.h): what a broken, clumsy or hostile script may send, and
// what a bad connection does to a guest. Every attack has both sides: the harmful thing is refused or made harmless,
// and the honest thing next to it still works.
#include "match_events.h"
#include "match_modded_events.h"
#include "match_script.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

using namespace match;
using Json = nlohmann::json;
namespace {
int failed = 0, checks = 0;
void check(bool ok, const std::string &what) { ++checks; if (!ok) ++failed, std::printf("FAIL %s\n", what.c_str()); }

struct Game {
    Match m;
    std::vector<CarNow> cars;
    std::string why;
    Game(const Json &rules, int n, uint8_t role = 0) : cars(static_cast<size_t>(n)) {
        Rules r;
        check(read_rules(rules, r, why), "rules: " + why);
        std::vector<uint8_t> roles(static_cast<size_t>(n), role);
        m.start(r, roles, 7);
        for (int i = 0; i < n; ++i) cars[static_cast<size_t>(i)] = {{static_cast<float>(i) * 10, 0}, true, false};
    }
    bool act(const Json &j) { why.clear(); return carry_out(m, j, why); }
    void run(float seconds) { for (float t = 0; t < seconds; t += 1 / 60.0f) m.step(1 / 60.0f, cars); }
};
const Json kPlain = {{"countdown", 0}, {"ends", {"time"}}, {"time_limit", 600}, {"roles", {{{"name", "a"}, {"lives", -1}}, {{"name", "b"}, {"side", 1}, {"lives", -1}}}},
                     {"zones", {{{"name", "hill"}, {"radius", 15}, {"points", 1}}}}};

bool sane(const Permissions &p) {
    for (float v : {p.respawn_after, p.safe_after_respawn, p.gives, p.takes}) if (!(v >= 0 && v <= 60)) return false;
    for (float v : {p.speed, p.power, p.grip, p.mass}) if (!(v >= 0.05f && v <= 10)) return false;
    return p.lives == kForever || p.lives > 0;
}
bool sane(const Match &m) {
    const std::vector<Standing> r = m.ranking();
    std::vector<int> seen(kMaxCars);
    for (size_t i = 0; i < r.size(); ++i) {
        if (r[i].car < 0 || r[i].car >= kMaxCars || seen[static_cast<size_t>(r[i].car)]++) return false;
        if (r[i].place < 1 || r[i].place > i + 1 || (i && r[i].place < r[i - 1].place)) return false;
    }
    for (int i = 0; i < kMaxCars; ++i) if (const CarState &s = m.car(i); s.in_field && (!std::isfinite(s.score) || !sane(s.can))) return false;
    for (const Zone &z : m.rules().zones) if (!(z.shape.radius >= 1 && z.shape.radius <= 1e4f) || !std::isfinite(z.shape.at.x + z.shape.at.z)) return false;
    return std::isfinite(m.rules().time_limit) && m.rules().time_limit >= 0;
}

// Numbers no car survives. They end up in range, and honest ones arrive as they are.
void impossible_numbers() {
    Game g(kPlain, 4);
    for (const char *key : {"speed", "power", "grip", "mass", "gives", "takes", "respawn_after", "safe_after_respawn"})
        for (double v : {1e30, -1e30, -5.0, 0.0, 1e-30}) {
            g.act({{"do", "may"}, {"who", {{"car", 1}}}, {key, v}});
            check(sane(g.m), std::string("may ") + key + " " + std::to_string(v) + " stays drivable");
            g.act({{"do", "may"}, {"who", {{"role", "a"}}}, {key, v}});
            check(sane(g.m.rules().roles[0].can), std::string("role a ") + key + " " + std::to_string(v) + " stays drivable");
        }
    check(g.act({{"do", "may"}, {"who", {{"car", 2}}}, {"speed", 1.5}, {"mass", 3}}) && g.m.car(2).can.speed == 1.5f && g.m.car(2).can.mass == 3, "honest numbers arrive as they are");
    for (double v : {1e30, -1.0, -1e30}) if (g.act({{"do", "zone"}, {"zone", "hill"}, {"x", v}, {"radius", 20}})) check(sane(g.m), "a zone at " + std::to_string(v) + " is brought back");
    check(g.act({{"do", "zone"}, {"zone", "hill"}, {"x", 25}, {"radius", 30}}) && g.m.rules().zones[0].shape.at.x == 25, "an honest zone moves where it is told");
    g.act({{"do", "rules"}, {"time_limit", -50}});
    check(sane(g.m), "a time limit below zero");
    for (int i = 0; i < 50; ++i) g.act({{"do", "score"}, {"who", {{"car", 0}}}, {"points", 3e38}});
    check(sane(g.m), "endless points stay a number");
    for (int i = 0; i < 50; ++i) g.act({{"do", "score"}, {"who", {{"car", 1}}}, {"points", -3e38}});
    check(sane(g.m), "endless points below zero stay a number");
    g.act({{"do", "score"}, {"who", {{"car", 3}}}, {"points", 5}});
    check(g.m.car(3).score == 5, "five points are five points");
}
// Things that are no rules at all: refused with a reason, and nothing has changed.
void nonsense() {
    Game g(kPlain, 4);
    const uint32_t before = g.m.revision();
    const std::string was = describe(g.m).dump();
    const std::string longest(5000, 'x');
    for (const Json &j : std::vector<Json>{
             nullptr, 5, "stop", Json::object(), {{"do", 5}}, {{"do", "explode"}}, {{"do", "order"}, {"who", {{"car", 1}}}},
             {{"do", "order"}, {"who", {{"car", 1}}}, {"order", "hunt_car"}, {"car", 99}},            // nobody there
             {{"do", "order"}, {"who", {{"car", 1}}}, {"order", "hunt_car"}, {"car", 1}},             // itself
             {{"do", "order"}, {"who", {{"car", 99}}}, {"order", "survive_passive"}},
             {{"do", "order"}, {"who", {{"car", 1}}}, {"order", "stay_in_zone"}, {"zone", "moon"}},
             {{"do", "role"}, {"who", {{"car", 1}, {"all", true}}}, {"to", "b"}},
             {{"do", "may"}, {"who", {{"car", 1}}}, {"lives", 18446744073709551615ull}},              // wraps round to -1, endless
             {{"do", "may"}, {"who", {{"car", 1}}}, {"lives", 0}}, {{"do", "may"}, {"who", {{"car", 1}}}, {"wepons", false}},
             {{"do", "say"}, {"text", longest}}, {{"do", "score"}, {"who", {{"car", 1}}}, {"points", "many"}}, {{"do", "end"}, {"side", 32}},
             {{"do", "end"}, {"side", 9}},                                                              // nobody plays for side 9
             Json::array({{{"do", "say"}, {"text", "half"}}, {{"do", "explode"}}})}) {
        check(!g.act(j) && !g.why.empty(), "refused: " + j.dump().substr(0, 90));
    }
    check(g.m.revision() == before && describe(g.m).dump() == was, "refused scripts leave no trace");
    check(g.act({{"do", "order"}, {"who", {{"car", 1}}}, {"order", "hunt_car"}, {"car", 2}}) && g.m.car(1).wants.car == 2, "the honest order works");
    check(g.act({{"do", "end"}, {"side", 0}}) && g.m.phase() == Phase::Over, "the honest end works");
    Rules r;
    std::string why;
    Json bad = kPlain;
    bad["roles"][0]["name"] = longest;
    check(!read_rules(bad, r, why), "a role name guests cannot be sent is refused");
    bad = kPlain; bad["roles"][0]["name"] = "guards of the crown";
    check(read_rules(bad, r, why), "a long but honest name is kept: " + why);
}
// More lives, fewer lives, no more lives: in the middle of the match.
void lives_in_the_middle() {
    Json rules = kPlain;
    rules["roles"][0]["lives"] = 1;
    Game g(rules, 3);
    g.act({{"do", "may"}, {"who", {{"car", 0}}}, {"lives", 3}});
    check(g.m.car(0).lives == 3, "two lives more");
    g.act({{"do", "may"}, {"who", {{"car", 1}}}, {"speed", 1.2}});
    check(g.m.car(1).lives == 1, "a change of speed gives no lives");
    g.cars[0].wrecked = g.cars[1].wrecked = true;
    g.run(1);
    check(!g.m.car(0).out && g.m.car(0).lives == 2 && g.m.car(1).out, "one has lives left, the other is out");
}
// The game may fail to put a car back. It is asked again, and one that never comes does not hold up the others.
void a_return_that_fails() {
    Json rules = kPlain;
    rules["roles"][0]["respawn_after"] = 1;
    Game g(rules, 2);
    g.cars[0].wrecked = true;
    int asked = 0;
    for (int i = 0; i < 60 * 20; ++i) { g.m.step(1 / 60.0f, g.cars); asked += static_cast<int>(g.m.respawns().size()); }
    check(asked >= 2 && asked <= 8, "asked again, not without end: " + std::to_string(asked));
    g.cars[0].wrecked = false;
    g.run(0.1f);
    check(!g.m.car(0).wrecked, "and then it drives again");
    asked = 0;
    for (int i = 0; i < 600; ++i) { g.m.step(1 / 60.0f, g.cars); asked += static_cast<int>(g.m.respawns().size()); }
    check(asked == 0, "a car that drives is left alone");
}
// Scores a hair apart: the order has to be an order, also for 256 cars, or sorting them runs off the end.
void hair_apart() {
    Game g(kPlain, 256);
    for (int i = 0; i < 256; ++i) g.m.add_score(i, 0.0007f * static_cast<float>(i * 37 % 256));
    check(sane(g.m), "256 cars a hair apart");
    const std::vector<Standing> r = g.m.ranking();
    bool falls = true;
    for (size_t i = 1; i < r.size(); ++i) falls &= g.m.car(r[i].car).score <= g.m.car(r[i - 1].car).score + 1e-3f;
    check(falls && g.m.car(r[0].car).score > 0.17f, "best first");
}
// A guest: late, doubled, shuffled and torn packets.
void bad_connection() {
    Game g(kPlain, 60);
    Match guest;
    const auto send = [&](const std::vector<netplay::Writer> &pages, bool backwards = false) {
        for (size_t i = 0; i < pages.size(); ++i) { const auto &p = pages[backwards ? pages.size() - 1 - i : i]; netplay::Reader r(p.b.data(), p.b.size()); guest.read(r); }
    };
    const std::vector<netplay::Writer> old = g.m.write();
    send(old);
    g.act({{"do", "role"}, {"who", {{"car", 4}}}, {"to", "b"}});
    g.act({{"do", "score"}, {"who", {{"car", 4}}}, {"points", 9}});
    send(g.m.write());
    check(guest.car(4).role == 1 && guest.car(4).score == 9, "news arrives");
    send(old);
    check(guest.car(4).role == 1 && guest.car(4).score == 9, "a late packet does not turn back time");
    g.act({{"do", "score"}, {"who", {{"car", 5}}}, {"points", 2}});
    send(g.m.write(), true);
    check(guest.car(5).score == 2, "in any order");
    g.m.stop();
    g.m.start(g.m.rules(), std::vector<uint8_t>(60, 0), 3);
    send(g.m.write());
    check(guest.car(4).score == 0, "a new match starts afresh");
    std::mt19937 dice(5);
    const std::string was = describe(guest).dump();
    for (int i = 0; i < 20000; ++i) {
        netplay::Writer p = old[dice() % old.size()];
        for (int k = 0; k < 3; ++k) p.b[dice() % p.b.size()] = static_cast<uint8_t>(dice());
        Match victim = guest;
        netplay::Reader r(p.b.data(), dice() % p.b.size());
        victim.read(r);
        if (!sane(victim)) { check(false, "a torn packet breaks the guest"); return; }
    }
    check(describe(guest).dump() == was, "copies are copies");
}
// Everything at once: random scripts full of poison, cars wrecked and gone at random. Nothing breaks, all of it ends.
void storm() {
    std::mt19937 dice(11);
    const auto pick = [&](auto... v) { const std::vector<Json> all{Json(v)...}; return all[dice() % all.size()]; };
    int obeyed = 0, refused = 0;
    for (int round = 0; round < 40; ++round) {
        Json rules = kPlain;
        rules["time_limit"] = 20;
        rules["overtime"] = 5;
        if (round % 3 == 1) rules["roles"][0]["after_wreck"] = "b", rules["roles"][1]["after_wreck"] = "a";
        if (round % 3 == 2) rules["side_scores"] = true;
        const int n = 2 + static_cast<int>(dice() % 255);
        Game g(rules, n);
        for (int tick = 0; tick < 60 * 40 && g.m.phase() != Phase::Over; ++tick) {
            for (int k = 0; k < 3; ++k) { CarNow &c = g.cars[dice() % g.cars.size()]; c.wrecked = dice() % 3 == 0; c.there = dice() % 400 != 0; c.at = {static_cast<float>(dice() % 100) - 50, static_cast<float>(dice() % 100) - 50}; }
            if (tick % 4 == 0) {
                const Json number = pick(1e30, -1e30, 0, 1, 2.5, -7, 1e-9, "x", nullptr, 65536);
                const Json who = pick(Json{{"car", static_cast<int>(dice() % 260)}}, Json{{"role", "a"}}, Json{{"role", "b"}}, Json{{"all", true}}, Json{{"role", "c"}}, 5);
                Json act = pick(Json{{"do", "may"}, {"speed", number}}, Json{{"do", "may"}, {"lives", number}}, Json{{"do", "score"}, {"points", number}}, Json{{"do", "role"}, {"to", dice() % 2 ? "a" : "b"}},
                                Json{{"do", "order"}, {"order", "stay_in_zone"}, {"zone", "hill"}}, Json{{"do", "order"}, {"order", "hunt_car"}, {"car", static_cast<int>(dice() % 260)}},
                                Json{{"do", "traits"}, {"traits", "kamikaze"}}, Json{{"do", "may"}, {"after_wreck", "b"}, {"takes", number}});
                act["who"] = who;
                if (dice() % 5 == 0) act = pick(Json{{"do", "zone"}, {"zone", "hill"}, {"radius", number}}, Json{{"do", "zone"}, {"zone", "hill"}, {"on", dice() % 2 == 0}, {"x", number}}, Json{{"do", "say"}, {"text", "now"}});
                (g.act(act) ? obeyed : refused)++;
                if (!sane(g.m)) { check(false, "broken by " + act.dump()); return; }
            }
            g.m.step(1 / 60.0f, g.cars);
            g.m.respawns();
            g.m.take();
        }
        check(g.m.phase() == Phase::Over && sane(g.m), "round " + std::to_string(round) + " ends in order");
    }
    check(obeyed > 1000 && refused > 1000, "both kinds came up: " + std::to_string(obeyed) + " obeyed, " + std::to_string(refused) + " refused");
}
// Lists of "when": broken ones are refused before the match starts, chains of them cannot hang the game.
void plots() {
    const auto reads = [](const Json &when, std::string *why = nullptr) {
        Json rules = kPlain;
        rules["when"] = when;
        Plot p;
        std::string w;
        const bool ok = p.read(rules, w);
        if (why) *why = w;
        return ok;
    };
    const Json say = {{"do", "say"}, {"text", "hello"}};
    for (const Json &bad : std::vector<Json>{
             5, Json::array({5}), Json::array({Json::object()}), {{{"do", say}}}, {{{"at", 5}}}, {{{"at", -1}, {"do", say}}}, {{{"every", 0.01}, {"do", say}}},
             {{{"happens", "earthquake"}, {"do", say}}}, {{{"happens", "wrecked"}, {"role", "c"}, {"do", say}}}, {{{"happens", "wrecked"}, {"zone", "hill"}, {"do", say}}},
             {{{"at", 5}, {"role", "a"}, {"do", say}}}, {{{"if", {{"cars_of", "a"}}}, {"do", say}}}, {{{"if", {{"at_most", 1}}}, {"do", say}}},
             {{{"happens", "wrecked"}, {"do", {{"do", "role"}, {"who", "it"}, {"to", "king"}}}}}, {{{"happens", "wrecked"}, {"do", {{"do", "role"}, {"who", "them"}, {"to", "b"}}}}},
             {{{"happens", "wrecked"}, {"do", {{"do", "order"}, {"who", "it"}, {"order", "hunt_car"}, {"car", "it"}}}}}, {{{"happens", "wrecked"}, {"od", say}, {"do", say}}},
             {{{"at", 5}, {"do", Json::array({say, {{"do", "explode"}}})}}}})
        check(!reads(bad), "refused before it starts: " + bad.dump().substr(0, 90));
    std::string why;
    check(reads({{{"happens", "wrecked"}, {"role", "a"}, {"by", "nobody"}, {"do", {say, {{"do", "role"}, {"who", {{"one_of", "b"}}}, {"to", "a"}}}}}}, &why), "an honest one is taken: " + why);
    check(!reads({{{"at", 5}, {"do", say}}, {{"at", 6}, {"do", {{"do", "explode"}}}}}, &why) && why.rfind("when 2:", 0) == 0, "and it says which one is wrong: " + why);

    // Two that set each other off for ever: the match goes on and ends.
    Json rules = kPlain;
    rules["time_limit"] = 10;
    rules["when"] = {{{"happens", "role_changed"}, {"role", "a"}, {"do", {{"do", "role"}, {"who", {{"role", "a"}}}, {"to", "b"}}}},
                     {{"happens", "role_changed"}, {"role", "b"}, {"do", {{"do", "role"}, {"who", {{"role", "b"}}}, {"to", "a"}}}},
                     {{"at", 1}, {"do", {{"do", "role"}, {"who", {{"all", true}}}, {"to", "b"}}}},
                     {{"every", 2}, {"times", 3}, {"do", {{"do", "score"}, {"who", {{"car", 0}}}, {"points", 1}}}}};
    Game g(rules, 128);
    g.cars[0].at = {500, 0};   // out of the hill, which pays too
    Plot p;
    check(p.read(rules, why), "reads: " + why);
    p.start(1);
    for (int i = 0; i < 60 * 20 && g.m.phase() != Phase::Over; ++i) { g.m.step(1 / 60.0f, g.cars); p.step(g.m, g.m.take()); }
    check(g.m.phase() == Phase::Over && sane(g.m), "a circle of whens does not hang");
    check(g.m.car(0).score == 3, "three times is three times, whatever else goes on");
}
// Crown Run, by its own rules: every way the crown can go, and the ways it must not.
struct Crown {
    Match m;
    Plot plot;
    std::vector<CarNow> cars;
    std::string why, said;
    std::vector<int> back;
    explicit Crown(int n) : cars(static_cast<size_t>(n)) {
        const Json j = Json::parse(match_events::kCrownRun.rules);
        Rules r;
        check(read_rules(j, r, why) && plot.read(j, why), "Crown Run reads: " + why);
        plot.fit(r, {100, -50, 80, 60});
        std::vector<uint8_t> roles;
        for (int i = 0; i < n; ++i) roles.push_back(r.deal[static_cast<size_t>(i) % r.deal.size()]);
        plot.start(9);
        m.start(r, roles, 9);
        for (int i = 0; i < n; ++i) cars[static_cast<size_t>(i)] = {{static_cast<float>(i * 9), 400}, true, false};
        run(3.1f);
    }
    void run(float seconds) {
        for (float t = 0; t < seconds; t += 1 / 30.0f) {
            m.step(1 / 30.0f, cars);
            plot.step(m, m.take());
            for (const std::string &t2 : plot.take_troubles()) check(false, "Crown Run: " + t2);
            for (int16_t c : m.respawns()) cars[static_cast<size_t>(c)].wrecked = false;
            uint8_t n; said = m.text(n);
        }
    }
    void wreck(int car, int by = kNobody) { if (by != kNobody) m.hit(by, car, 1); cars[static_cast<size_t>(car)].wrecked = true; run(0.1f); }
    std::string role(int car) const { return m.rules().roles[m.car(car).role].name; }
    int king() const { int k = kNobody, n = 0; for (int i = 0; i < static_cast<int>(cars.size()); ++i) if (role(i).find("king") != std::string::npos) k = i, ++n; check(n <= 1, "never two kings"); return k; }
    void at_castle(int car) { cars[static_cast<size_t>(car)].at = m.rules().zones[0].shape.at; }
};
void crown_run() {
    Crown g(8);   // even: red, odd: blue
    check(g.king() == kNobody, "nobody starts with it");
    g.wreck(3);
    check(g.king() == kNobody && g.role(3) == "blue", "wrecking oneself wins no crown");
    g.run(10);
    g.wreck(3, 2);
    check(g.king() == 2 && g.role(2) == "red king" && g.said == "Red has the crown", "the first wreck takes it");
    check(!g.m.may_fire(2) && g.m.may_fire(0), "the king has no weapon, the others have");
    check(g.m.car(4).wants.want == ai::Want::EscortCar && g.m.car(4).wants.car == 2 && g.m.car(5).wants.want == ai::Want::HuntRole, "its team guards it, the other hunts it");
    check(g.m.damage(0, 2, 1) == 0 && g.m.damage(1, 2, 1) == 0.5f && g.m.damage(1, 0, 1) == 1, "friends do no harm, the crown halves the rest");
    const float before = g.m.side_score(0);
    g.run(2);
    check(g.m.side_score(0) == before, "outside the castle it earns nothing");
    g.at_castle(2); g.at_castle(1);
    g.run(5);
    check(std::fabs(g.m.side_score(0) - before - 5) < 0.3f && g.m.car(1).score == 0, "inside a point a second, and none for a visitor");
    g.wreck(4, 5);
    check(g.king() == 2, "another wreck does not move it");
    g.wreck(2, 7);
    check(g.king() == 7 && g.role(7) == "blue king" && g.role(2) == "red" && g.said == "Blue has the crown", "who wrecks the king is king");
    check(g.m.car(2).wants.want == ai::Want::HuntRole && g.m.car(1).wants.car == 7 && g.m.car(7).wants.want == ai::Want::StayInZone, "and the orders turn round");
    g.wreck(7);
    check(g.king() == kNobody && g.said == "The crown is free", "a king that wrecks alone loses it to nobody");
    // The king and its hunter wreck each other in the same step.
    g.run(8);
    g.wreck(0, 1);
    check(g.king() == 1, "blue again");
    g.m.hit(6, 1, 1); g.m.hit(1, 6, 1);
    g.cars[1].wrecked = g.cars[6].wrecked = true;
    g.run(0.1f);
    check(g.king() == 6 && !g.m.in(kNobody), "both wrecked: the crown changes hands once");
    g.run(8);
    check(!g.m.car(6).wrecked && !g.m.car(6).out, "and its new owner comes back with it");
    const ai::Vec was = g.m.rules().zones[0].shape.at;
    check(was.x > 100 && was.x < 180 && was.z == -50, "the castle has moved, inside the arena");
    g.at_castle(6);
    while (g.m.side_score(0) - g.m.side_score(1) < 25 && g.m.clock() < 139) g.at_castle(6), g.run(0.5f);
    g.run(0.1f);
    check(g.m.car(3).can.speed == 1.2f && g.m.car(0).can.speed == 1, "a team far behind gets faster, the one ahead does not");
    g.m.add_score(3, 30);
    g.run(0.1f);
    check(g.m.car(3).can.speed == 1, "and no longer once it has caught up");
    while (g.m.running() && g.m.clock() < 141) g.run(0.5f);
    check(g.m.car(6).can.takes == 1 && g.m.rules().zones[0].points_per_second == 2 && g.m.rules().zones[0].shape.radius == 16, "the last stand");
    // The player with the crown leaves: the next wreck takes it.
    g.cars[6].there = false;
    g.run(0.2f);
    g.run(8);
    if (g.m.running()) { g.wreck(5, 4); check(!g.m.in(6) && g.role(4) == "red king", "a crown whose owner has left can be won again"); }
    while (g.m.phase() != Phase::Over && g.m.clock() < 400) g.run(1);
    check(g.m.phase() == Phase::Over && g.m.winner_side() == 0 && g.m.clock() <= 211, "red has won, in time");
    const std::string end = describe(g.m).dump();
    g.wreck(1, 0);
    check(describe(g.m)["cars"].dump() == Json::parse(end)["cars"].dump(), "after the end nothing counts");

    // 128 cars at random for the whole match: one king at most, never a trouble, always an end; and the same twice.
    std::string twice[2];
    for (std::string &t : twice) {
        Crown big(128);
        std::mt19937 dice(3);
        int kings = 0, last = kNobody;
        while (big.m.phase() != Phase::Over && big.m.clock() < 300) {
            const int a = static_cast<int>(dice() % 128), b = static_cast<int>(dice() % 128);
            const int k = big.king();
            const int victim = k != kNobody && dice() % 6 == 0 ? k : a;
            if (!big.m.car(victim).wrecked && !big.m.car(b).wrecked && big.m.damage(b, victim, 1) > 0) big.wreck(victim, b);
            if (k != kNobody) big.at_castle(k);
            big.run(0.3f);
            if (k != last) ++kings, last = k;
        }
        check(big.m.phase() == Phase::Over && kings > 10, "128 cars: " + std::to_string(kings) + " kings, then over");
        t = describe(big.m).dump();
    }
    check(twice[0] == twice[1], "the same match twice is the same match");
}
// Events as a modder writes them, on made-up cars.
struct Modded {
    Match m;
    Plot plot;
    std::vector<CarNow> cars;
    std::vector<std::string> said;
    uint8_t serial = 0;
    Modded(const char *text, int n, uint32_t seed = 5) : cars(static_cast<size_t>(n)) {
        const Json j = Json::parse(text);
        Rules r;
        std::string why;
        check(read_rules(j, r, why) && plot.read(j, why), j["name"].get<std::string>() + " reads: " + why);
        plot.fit(r, {0, 0, 100, 100});
        plot.start(seed);
        m.start(r, std::vector<uint8_t>(static_cast<size_t>(n), 0), seed);
        for (CarNow &c : cars) c.there = true;
        run(3.2f);
    }
    void run(float seconds) {
        for (float t = 0; t < seconds; t += 1 / 30.0f) {
            m.step(1 / 30.0f, cars);
            plot.step(m, m.take());
            for (const std::string &t2 : plot.take_troubles()) check(false, "left out: " + t2);
            for (int16_t c : m.respawns()) cars[static_cast<size_t>(c)].wrecked = false;
            const uint8_t was = serial;
            const std::string text = m.text(serial);
            if (serial != was) said.push_back(text);
        }
    }
    void wreck(int car, int by) { if (by >= 0) m.hit(by, car, 1); cars[static_cast<size_t>(car)].wrecked = true; run(0.1f); }
    std::string role(int car) const { return m.rules().roles[m.car(car).role].name; }
};
void last_ring() {
    Modded g(modded::kLastRing, 32);
    check(!g.m.may_fire(4), "no weapon at the start");
    g.cars[31].at = {95, 0};
    g.run(0.2f);
    check(g.m.zone_hurts(31) > 0 && g.m.zone_hurts(0) == 0, "outside the ring costs, inside does not");
    g.wreck(1, 0);
    check(g.m.may_fire(0) && !g.m.may_fire(2) && !g.m.in(1), "a wreck arms you, and there is one life");
    g.run(35);
    check(g.m.rules().zones[0].shape.radius == 63 && g.m.cars_in() == 31, "the ring closes in steps");
    g.cars[1].wrecked = false;
    g.run(5);
    check(!g.m.in(1), "who is out stays out");
    for (int i = 31; i > 4; --i) g.wreck(i, i % 3 ? i - 1 : -1);
    check(g.m.running() && g.said.back() == "Final five" && g.m.may_fire(4), "the last five are all armed");
    g.wreck(4, 0); g.wreck(3, 0); g.wreck(2, 0);
    check(g.m.phase() == Phase::Running || g.m.cars_in() < 2, "two are left");
    if (g.m.running()) g.wreck(1 + (g.m.in(1) ? 0 : 1), 0);
    check(g.m.phase() == Phase::Over && g.m.winner() == 0, "and the last one has won");
    Modded slow(modded::kLastRing, 128);
    slow.run(236);
    check(slow.m.rules().zones[0].shape.radius == 10 && slow.m.running(), "never smaller than its least by itself");
    slow.run(10);
    check(slow.m.phase() == Phase::Over, "nobody wrecked anybody: time ends it");
}
void fiesta() {
    std::string twice[2];
    for (std::string &all : twice) {
        Modded g(modded::kFiesta, 64, 77);
        std::vector<std::string> rules;
        while (g.m.running()) {
            const size_t was = g.said.size();
            g.run(1);
            if (g.said.size() > was) {
                rules.push_back(g.said.back());
                const Permissions &p = g.m.car(9).can;
                const std::string &now = rules.back();
                check((p.grip == 0.4f) == (now == "Ice") && (p.mass == 2.5f) == (now == "Heavy metal") && (p.takes == 4) == (now == "Glass") && p.weapons == (now != "Fists only"),
                      "one surprise at a time, the last one gone: " + now);
            }
        }
        std::string joined;
        for (size_t i = 0; i < rules.size(); ++i) { check(!i || rules[i] != rules[i - 1], "never the same twice running"); joined += rules[i] + ","; }
        check(rules.size() == 9, "every 15 seconds: " + std::to_string(rules.size()));
        all = joined + describe(g.m).dump();
    }
    check(twice[0] == twice[1], "the same dice, the same fiesta");
    std::string other;
    Modded h(modded::kFiesta, 64, 78);
    h.run(100);
    for (const std::string &t : h.said) other += t + ",";
    check(twice[0].rfind(other, 0) != 0, "other dice, another one");
}
void everything() {
    Modded g(modded::kEverything, 24);
    const auto order = [&](std::initializer_list<int> first) { uint16_t k = 0; for (int c : first) g.cars[static_cast<size_t>(c)].on_track = ++k; };
    for (int i = 0; i < 24; ++i) g.cars[static_cast<size_t>(i)].on_track = static_cast<uint16_t>(i + 1);
    g.run(0.1f);
    g.cars[0].lap = 1; g.run(0.1f);
    check(g.role(0) == "leader" && g.m.car(0).score == 5, "first over the line: five points and the lead");
    g.cars[1].lap = 1; g.cars[7].lap = 1; g.run(0.1f);
    check(g.role(1) == "hauler" && g.m.car(1).score == 5 && g.m.car(7).score == 2, "third or better five, the others two, one leader");
    g.cars[7].trailer_lost = true; g.run(0.1f);
    check(g.role(7) == "loose" && g.m.car(7).score == 0, "without the trailer: two points less");
    g.run(1);
    check(g.m.car(7).score == 0, "and only once");
    g.cars[7].lap = 2; g.run(0.1f);
    check(g.m.car(7).score == 1, "a lap without it is worth one");
    g.wreck(0, 3);
    check(g.role(0) == "hauler" && g.m.car(0).score == 2 && g.m.car(3).score == 7 && g.m.in(0), "wreck the leader: seven points; it has a life left");
    g.run(8);
    check(!g.m.car(0).wrecked, "and is back");
    g.wreck(0, 3);
    check(!g.m.in(0), "until the second time");
    g.wreck(7, 5);
    check(!g.m.in(7), "a loose car has one life");
    order({5, 1});
    g.cars[5].finished = true; g.run(0.1f);
    check(g.m.car(5).home && g.m.car(5).score == 22 && g.m.running(), "home first: wreck 2, finish 10 and first 10: " + std::to_string(g.m.car(5).score));
    g.run(2);
    check(g.m.car(5).score == 22, "a finish counts once");
    // The guest sees the same places, although only the host knows what they go by.
    Match guest;
    for (const netplay::Writer &w : g.m.write()) { netplay::Reader r(w.b.data(), w.b.size()); check(guest.read(r), "page"); }
    const auto a = g.m.ranking(), b = guest.ranking();
    bool same = a.size() == b.size();
    for (size_t i = 0; same && i < a.size(); ++i) same = a[i].place == b[i].place;
    check(same && a[0].car == b[0].car, "places at the guest");
    for (CarNow &c : g.cars) if (!c.wrecked) c.finished = true;
    g.run(0.2f);
    check(g.m.phase() == Phase::Over && g.m.winner() == 5, "all home: over");
    // Numbers from a broken game.
    Modded h(modded::kEverything, 24);
    h.cars[2].lap = 65535; h.cars[3].on_track = 65535; h.cars[4].at = {NAN, NAN};
    h.run(1);
    check(sane(h.m), "a mad lap counter");
}
// Burn the Hay: one driver, farmers in the way, a field of hay.
void hay() {
    Rules r;
    std::string why;
    const Json rules = Json::parse(match_events::kBurnTheHay.rules);
    check(read_rules(rules, r, why), "Burn the Hay reads: " + why);
    Plot plot;
    check(plot.read(rules, why), "and so does what it does by itself: " + why);
    const uint8_t burner = r.people;
    check(burner != kSame && r.roles[burner].name == "burner" && r.roles[burner].can.torch > 0 && r.roles[0].can.torch == 0, "people carry the torch, farmers do not");
    r.countdown = 0;
    Match m;
    std::vector<uint8_t> roles(6, 0);
    roles[2] = burner;
    m.start(r, roles, 1);
    plot.start(1);
    std::vector<CarNow> cars(6);
    for (size_t i = 0; i < cars.size(); ++i) cars[i] = {{static_cast<float>(i) * 20, 0}, true, false};
    const auto run = [&](float seconds) { for (float t = 0; t < seconds; t += 1 / 60.0f) { m.step(1 / 60.0f, cars); const auto news = m.take(); plot.step(m, news); } };
    check(!m.light(0, 2), "no hay, no fire");
    m.hay(60);
    run(0.1f);
    for (int bad : {-1, 60, 255, 256, 1 << 30}) check(!m.light(bad, 2), "no such bale: " + std::to_string(bad));
    check(m.car(2).score == 0 && m.lit_now() == 0, "and no points for it");
    const float slow = m.car(2).can.speed;
    check(m.light(0, 2) && !m.light(0, 2) && m.car(2).score == 1, "a bale counts once while it burns");
    check(m.light(1, kNobody) && m.light(2, 999) && m.car(2).score == 1, "what others light is no point");
    check(m.light(3, 0) && m.car(0).score == 0, "a farmer earns nothing");
    run(0.1f);
    check(m.car(2).can.speed == slow, "one bale: still slow");
    float speed = slow;
    for (int k = 0; k < 45; ++k) {
        m.light(4 + k, 2);
        run(0.1f);
        check(m.car(2).can.speed >= speed, "it never gets slower for doing well");
        speed = m.car(2).can.speed;
        const bool awake = m.car(0).wants.want == ai::Want::HuntRole;
        check(awake == (m.car(2).score >= 28), "the farmers wake up at twenty-eight, not before: " + std::to_string(m.car(2).score));
    }
    check(speed > 1 && plot.take_troubles().empty(), "in the end faster than ever");
    // At a guest.
    Match guest;
    for (const netplay::Writer &w : m.write()) { netplay::Reader g(w.b.data(), w.b.size()); check(guest.read(g), "page"); }
    bool same = guest.hay() == 60 && guest.lit_now() == m.lit_now();
    for (int k = -1; k < 80; ++k) same &= guest.lit(k) == m.lit(k);
    check(same, "a guest sees the same bales burn");
    run(31);
    check(m.lit_now() == 0 && m.light(0, 2) && m.car(2).score == 47, "it grows back and counts again");
    run(180);
    check(m.phase() == Phase::Over && m.winner() == 2 && m.clock() < 181, "three minutes, and the burner has won");
    check(!m.light(5, 2), "after the end nothing counts");
    // Two at once can jump a step: the pace follows all the same.
    m.start(r, roles, 1); m.hay(40); plot.start(1); run(0.1f);
    for (int k = 0; k < 16; ++k) m.light(k, 2);
    run(0.1f);
    check(m.car(2).can.speed == 0.8f, "sixteen with one chicken");
    // Settings nobody can play.
    for (const auto &[key, v] : std::vector<std::pair<const char *, Json>>{{"per_lit", "many"}, {"hay_regrows", nullptr}, {"people", "ghost"}, {"people", 3}}) {
        Json bad = rules; bad[key] = v;
        check(!read_rules(bad, r, why), std::string("refused: ") + key + " " + v.dump());
    }
    Json odd = rules; odd["hay_regrows"] = 1; odd["roles"][1]["torch"] = 1e9;
    check(read_rules(odd, r, why) && r.hay_regrows >= 13 && r.roles[1].can.torch <= 30, "hay does not grow back while it burns, and no torch lights the whole track");
}
}  // namespace

int main() {
    impossible_numbers(); nonsense(); lives_in_the_middle(); a_return_that_fails(); hair_apart(); bad_connection(); storm(); plots(); crown_run(); last_ring(); fiesta(); everything(); hay();
    std::printf("%d checks, %d failed\n", checks, failed);
    return failed != 0;
}
