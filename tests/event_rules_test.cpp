// The rules of a match: each one shown to work, and shown to do nothing where it must not.
#include "event_rules.h"
#include "match_events.h"
#include "mode_words.h"
#include "match_script.h"

#include <nlohmann/json.hpp>

#include <cmath>
#include <cstdio>
#include <random>

using namespace match;
namespace {
int g_bad = 0;
#define CHECK(ok, ...) do { if (!(ok) && g_bad++ < 30) std::printf("FAIL line %d: %s  ", __LINE__, #ok), std::printf(__VA_ARGS__), std::printf("\n"); } while (0)

struct Game {
    Match m;
    std::vector<CarNow> cars;
    std::vector<Happening> all;
    Game(const Rules &r, std::vector<uint8_t> roles, uint32_t seed = 1) : cars(roles.size()) {
        for (CarNow &c : cars) c.there = true;
        m.start(r, roles, seed);
    }
    void run(float seconds) {
        for (float t = 0; t < seconds - 1e-4f; t += 0.05f) {
            m.step(0.05f, cars);
            for (int16_t car : m.respawns()) cars[car].wrecked = false;
            for (Happening &h : m.take()) all.push_back(std::move(h));
        }
    }
    void wreck(int car, int by = kNobody) { if (by != kNobody) m.hit(by, car, 1); cars[car].wrecked = true; run(0.05f); }
    int count(What w, int car = kNobody) const { int n = 0; for (const Happening &h : all) n += h.what == w && (car == kNobody || h.car == car); return n; }
};
Rules plain(uint32_t endings = kLastCar) { Rules r; r.countdown = 0; r.endings = endings; return r; }

void contracts() {
    for (const events::Contract &c : events::kContracts) {
        const Rules r = retail(c);
        CHECK(r.name == c.name && r.endings && !r.roles.empty(), "%s", c.name);
        CHECK((c.finish == events::Finish::Clock) == bool(r.endings & kTime) || c.finish == events::Finish::Player, "%s: the clock", c.name);
        CHECK((c.finish == events::Finish::LastCar) == (r.endings == kLastCar), "%s: last car", c.name);
        CHECK((c.order == events::Order::Track) == (r.order[0] == Key::Home), "%s: lap races go by who is home first", c.name);
        CHECK((c.order == events::Order::Sides) == (r.roles.size() == 2 && !r.side_scores), "%s: two sides", c.name);
        CHECK((c.out == events::Out::Wrecked || c.out == events::Out::LastOfLap || c.out == events::Out::NoHits || c.out == events::Out::Detached) <= (r.roles[0].can.lives == 1), "%s: lives", c.name);
        // Each of them plays to an end with ten cars, and names an order without holes.
        std::vector<uint8_t> roles(10, 0);
        if (r.roles.size() > 1) for (size_t i = 5; i < 10; ++i) roles[i] = 1;
        Rules quick = r; quick.countdown = 1; if (quick.time_limit > 0) quick.time_limit = 20;
        Game g(quick, roles);
        CHECK(!g.m.running(), "%s: runs during the countdown", c.name);
        g.run(1.2f);
        CHECK(g.m.running() && g.count(What::Go) == 1, "%s: go", c.name);
        for (int i = 0; i < 9 && g.m.phase() != Phase::Over; ++i) {
            if (r.endings & kAllHome) g.m.home(i);
            if (r.endings & kScore) for (int k = 0; k < 10; ++k) g.m.add_score(0, 1);
            if (r.endings & kLastCar && !(r.endings & kAllHome)) g.wreck(i, 9);
            g.run(0.2f);
        }
        if (g.m.phase() != Phase::Over && r.endings & kAllHome) g.m.home(9);
        g.run(90);
        CHECK(g.m.phase() == Phase::Over && g.count(What::Over) == 1, "%s never ends", c.name);
        const auto order = g.m.ranking();
        CHECK(order.size() == 10 && order[0].place == 1, "%s: order", c.name);
    }
}
void lives_and_respawns() {
    Rules r = plain(kTime);
    r.time_limit = 100;
    r.roles[0].can.lives = 3; r.roles[0].can.respawn_after = 2; r.roles[0].can.safe_after_respawn = 1.5f;
    Game g(r, {0, 0});
    g.wreck(0, 1);
    CHECK(g.m.car(0).lives == 2 && g.m.in(0) && !g.m.may_target(1, 1), "a life");
    g.run(1.5f);
    CHECK(g.cars[0].wrecked, "back too early");
    g.run(0.8f);
    CHECK(!g.cars[0].wrecked && g.count(What::Respawn, 0) == 1, "not back");
    CHECK(g.m.damage(1, 0, 1) == 0 && !g.m.may_target(1, 0), "hurt right after its respawn");
    g.run(2);
    CHECK(g.m.damage(1, 0, 1) == 1 && g.m.may_target(1, 0), "safe forever");
    for (int k = 0; k < 2; ++k) { g.wreck(0); g.run(5); }
    CHECK(!g.m.in(0) && g.m.car(0).out && g.count(What::Out, 0) == 1 && g.cars[0].wrecked, "a third life lost is the last");
    CHECK(g.m.car(0).lost == 3 && g.m.phase() == Phase::Running, "still running");
    r.roles[0].can.lives = kForever;
    Game f(r, {0, 0});
    for (int k = 0; k < 20; ++k) { f.wreck(0, 1); f.run(4); }
    CHECK(f.m.in(0) && f.m.car(0).lost == 20 && f.m.car(1).wrecks == 20, "endless lives");
}
void who_may_hurt_whom() {
    Rules r = plain(kTime);
    r.time_limit = 100;
    r.roles.resize(3);
    r.roles[0].name = "hunted"; r.roles[0].can.attacks = false; r.roles[0].can.weapons = false;
    r.roles[1].name = "hunter"; r.roles[1].can.side = 1; r.roles[1].can.gives = 2; r.roles[1].can.hurts_friends = false;
    r.roles[2].name = "ghost"; r.roles[2].can.side = 2; r.roles[2].can.hurt = false; r.roles[2].can.targetable = false; r.roles[2].can.takes = 0.5f;
    Game g(r, {0, 0, 1, 1, 2});
    g.run(0.1f);
    CHECK(g.m.damage(0, 2, 1) == 0 && g.m.damage(0, 1, 1) == 0, "the unarmed hurt somebody");
    CHECK(g.m.damage(2, 0, 1) == 2, "a hunter hurts double");
    CHECK(g.m.damage(2, 3, 1) == 0 && !g.m.may_target(2, 3), "friendly fire");
    CHECK(g.m.damage(2, 4, 1) == 0 && !g.m.may_target(2, 4), "the ghost");
    CHECK(g.m.damage(kNobody, 0, 1) == 1 && g.m.damage(kNobody, 4, 1) == 0, "walls");
    CHECK(!g.m.may_fire(0) && g.m.may_fire(2), "weapons");
    CHECK(g.m.may_target(2, 0) && !g.m.may_target(0, 0), "targets");
    // One car alone, in the middle of the match; the others keep theirs.
    g.m.permissions(0)->weapons = true;
    g.m.permissions(0)->attacks = true;
    CHECK(g.m.may_fire(0) && !g.m.may_fire(1) && g.m.damage(0, 2, 1) == 1 && g.m.damage(1, 2, 1) == 0, "one car alone");
    CHECK(!g.m.permissions(99) && !g.m.permissions(-1), "no such car");
    // Changed role: that role's permissions and order at once.
    CHECK(g.m.set_role(0, 1) && g.m.car(0).can.gives == 2 && g.m.car(0).can.side == 1, "role");
    CHECK(!g.m.set_role(0, 9) && !g.m.set_role(77, 0), "nonsense roles");
    g.m.stop();
    CHECK(g.m.damage(1, 2, 7) == 7 && g.m.may_fire(1) && g.m.may_target(1, 4), "without a match the game keeps its own rules");
}
void credit_and_scores() {
    Rules r = plain(kScore);
    r.score_target = 3; r.per_wreck = 1; r.per_loss = -1; r.credit_for = 4;
    r.roles[0].can.lives = kForever; r.roles[0].can.respawn_after = 1;
    Game g(r, {0, 0, 0});
    g.m.hit(1, 0, 1); g.run(2); g.wreck(0);
    CHECK(g.m.car(1).wrecks == 1 && g.m.car(1).score == 1 && g.m.car(0).score == -1, "credited");
    g.run(3);
    g.m.hit(1, 2, 1); g.run(6); g.wreck(2);
    CHECK(g.m.car(1).wrecks == 1 && g.count(What::Wrecked) == 2, "an old hit counts for nobody");
    CHECK(g.m.phase() == Phase::Running, "nobody has three");
    g.run(3); g.wreck(0, 1); g.run(3); g.wreck(0, 1);
    CHECK(g.m.phase() == Phase::Over && g.m.winner() == 1, "three");
    const float before = g.m.car(1).score;
    g.wreck(2, 1);
    CHECK(g.m.car(1).score == before, "nothing counts after the end");
    r.roles[0].can.scores = false;
    Game s(r, {0, 0}); s.wreck(0, 1);
    CHECK(s.m.car(1).score == 0 && s.m.car(1).wrecks == 1, "a car that does not score");
}
void zones() {
    Rules r = plain(kTime | kScore);
    r.time_limit = 60; r.score_target = 10;
    r.roles.resize(2); r.roles[1].can.side = 1;
    r.zones.push_back({"hill", {{0, 0}, 10, 0, 0}, ~0u, 1, 0, false, true, true, true});
    Game g(r, {0, 1});
    g.cars[0].at = {3, 0}; g.cars[1].at = {30, 0};
    g.run(4);
    CHECK(std::fabs(g.m.car(0).score - 4) < 0.1f && g.m.car(1).score == 0 && g.count(What::ZoneEntered, 0) == 1, "%.2f", g.m.car(0).score);
    g.cars[1].at = {-3, 0};
    g.run(4);
    CHECK(std::fabs(g.m.car(0).score - 4) < 0.1f && g.m.car(1).score == 0, "a contested zone pays");
    g.cars[0].at = {50, 0};
    g.run(5);
    CHECK(std::fabs(g.m.car(1).score - 5) < 0.1f && g.count(What::ZoneLeft, 0) == 1, "%.2f", g.m.car(1).score);
    g.m.edit().zones[0].on = false;    // switched off, moved and back on, in the middle of the match
    g.run(2);
    CHECK(std::fabs(g.m.car(1).score - 5) < 0.1f, "a zone that is off pays");
    g.m.edit().zones[0] = {"hill", {{50, 0}, 5, 0, 0}, ~0u, 1, 0.25f, false, true, true, true};
    g.run(1);
    CHECK(g.m.car(0).score > 4.8f && g.m.zone_hurts(0) == 0 && g.m.zone_hurts(1) == 0.25f, "moved; outside it hurts");
    g.run(6);
    CHECK(g.m.phase() == Phase::Over && g.m.winner() == 0, "ten points");
    CHECK(g.m.zone_hurts(1) == 0, "hurts after the end");
}
// Many against one: whoever is wrecked joins the hunters, with no lives lost.
void turning() {
    Rules r = plain(kLastSide | kTime);
    r.time_limit = 60; r.time_winner = 0;
    r.roles.resize(2);
    r.roles[0].name = "runner"; r.roles[0].can.after_wreck = 1; r.roles[0].wants.want = ai::Want::FleeRole; r.roles[0].wants.roles = 2;
    r.roles[1].name = "hunter"; r.roles[1].can.side = 1; r.roles[1].can.lives = kForever; r.roles[1].can.must_win = false; r.roles[1].wants.want = ai::Want::HuntRole; r.roles[1].wants.roles = 1;
    r.roles[1].can.respawn_after = 1;
    Game g(r, {0, 0, 0, 1});
    CHECK(g.m.car(0).wants.want == ai::Want::FleeRole, "order of the role");
    g.wreck(0, 3);
    CHECK(g.m.car(0).role == 1 && g.m.car(0).wants.want == ai::Want::HuntRole && g.m.in(0) && g.count(What::RoleChanged, 0) == 1, "turned");
    g.run(2);
    CHECK(!g.cars[0].wrecked && g.m.cars_in(1) == 2 && g.m.cars_in(2) == 2, "comes back as a hunter");
    Game late = g;                       // two runners hold out until the clock runs down: they win
    late.run(60);
    CHECK(late.m.phase() == Phase::Over && late.m.winner_side() == 0, "the runners lasted, side %d won", late.m.winner_side());
    g.wreck(1, 3); g.run(2); g.wreck(2, 0);
    CHECK(g.m.phase() == Phase::Over && g.m.winner_side() == 1, "all turned, side %d won", g.m.winner_side());
    // The same between two sides that both have to win.
    r.roles[1].can.must_win = true; r.endings = kLastSide;
    Game both(r, {0, 0, 1});
    both.wreck(0, 2); both.run(2);
    CHECK(both.m.running(), "one runner is left");
    both.wreck(1, 2);
    CHECK(both.m.phase() == Phase::Over && both.m.winner_side() == 1, "both turned, side %d won", both.m.winner_side());
    CHECK(g.m.order(3, {}) && !g.m.order(44, {}), "order");
}
void ends() {
    // Two wreck each other as the last two: a shared first place, not one invented.
    Rules r = plain(kLastCar);
    r.per_wreck = 0;
    Game g(r, {0, 0, 0});
    g.wreck(2);
    g.run(1);
    g.cars[0].wrecked = g.cars[1].wrecked = true;
    g.run(0.05f);
    CHECK(g.m.phase() == Phase::Over && g.m.winner() == kNobody, "a dead heat has winner %d", g.m.winner());
    const auto order = g.m.ranking();
    CHECK(order[0].place == 1 && order[1].place == 1 && order[2].place == 3 && order[2].car == 2, "places %d %d %d", order[0].place, order[1].place, order[2].place);
    // Everybody AI: the last one running wins and no wreck is made up.
    Game a(plain(kLastCar), std::vector<uint8_t>(40, 0));
    int real = 0;
    for (int i = 0; i < 39; ++i) { const bool credited = i % 3 == 0; real += credited; a.wreck(i, credited ? 39 : kNobody); CHECK(i < 38 ? a.m.running() : !a.m.running(), "after %d wrecks", i + 1); }
    int counted = 0;
    for (int i = 0; i < 40; ++i) counted += a.m.car(i).wrecks;
    CHECK(a.m.winner() == 39 && counted == real, "winner %d, %d wrecks counted of %d", a.m.winner(), counted, real);
    // Time up with a shared lead: overtime until somebody leads, or until that runs out too.
    Rules t = plain(kTime);
    t.time_limit = 5; t.overtime = 10;
    Game o(t, {0, 0});
    o.run(6);
    CHECK(o.m.phase() == Phase::Overtime && o.count(What::Overtime) == 1, "overtime");
    Game level = o;
    o.m.add_score(1, 1); o.run(0.1f);
    CHECK(o.m.phase() == Phase::Over && o.m.winner() == 1, "sudden death");
    level.run(11);
    CHECK(level.m.phase() == Phase::Over && level.m.winner() == kNobody, "still level: shared, winner %d", level.m.winner());
    Game lead(t, {0, 0}); lead.m.add_score(0, 1); lead.run(6);
    CHECK(lead.m.phase() == Phase::Over && lead.count(What::Overtime) == 0, "a clear lead needs no overtime");
    // Sides add up their points.
    Rules s = plain(kScore); s.side_scores = true; s.score_target = 4; s.roles.resize(2); s.roles[1].can.side = 1;
    Game sum(s, {0, 0, 1, 1});
    sum.m.add_score(0, 2); sum.m.add_score(2, 3); sum.run(0.1f);
    CHECK(sum.m.running(), "nobody has four");
    sum.m.add_score(1, 2); sum.run(0.1f);
    CHECK(sum.m.phase() == Phase::Over && sum.m.winner_side() == 0 && sum.m.ranking()[1].car == 1, "the side with four");
    // A script ends it, once. A player who leaves is out. One car alone does not win by being alone.
    Game e(plain(kTime), {0, 0}); e.m.end(0); e.m.end(1);
    CHECK(e.m.phase() == Phase::Over && e.m.winner_side() == 0, "ended by the script");
    Game l(plain(kLastCar), {0, 0, kSame}); l.cars[0].there = false; l.run(0.1f);
    CHECK(l.m.winner() == 1 && l.m.ranking().size() == 2, "left");
    Game one(plain(kLastCar), {0}); one.run(1);
    CHECK(one.m.running(), "a test drive alone goes on");
}
void a_broken_script() {
    Rules r;
    r.countdown = NAN; r.time_limit = -5; r.endings = 0; r.roles.resize(99); r.zones.resize(99);
    r.roles[0].can.lives = 0; r.roles[0].can.gives = INFINITY; r.roles[0].can.after_wreck = 200; r.roles[0].traits.aggression = 90;
    r.zones[0].shape.radius = -4;
    r.clean();
    CHECK(r.countdown == 0 && r.time_limit == 180 && r.endings == kTime && r.roles.size() == kMaxRoles && r.zones.size() == kMaxZones, "clean");
    CHECK(r.roles[0].can.lives == 1 && r.roles[0].can.gives == 1 && r.roles[0].can.after_wreck == kSame && r.roles[0].traits.aggression == 1 && r.zones[0].shape.radius >= 1, "clean role");
    Match m;
    m.start(Rules{}, {}, 1); m.step(NAN, {}); m.step(1, {}); m.hit(5, 5, 1); m.home(3); m.leave(-3); m.add_score(500, 1);
    CHECK(m.ranking().empty(), "nobody there");
}
// Guests end up with exactly the host's match, whatever is changed; a damaged packet changes nothing.
void sync() {
    for (uint32_t seed = 1; seed <= 30; ++seed) {
        std::mt19937 rng(seed);
        const auto pick = [&](int n) { return static_cast<int>(rng() % static_cast<uint32_t>(n)); };
        Rules r = retail(events::kContracts[pick(static_cast<int>(std::size(events::kContracts)))]);
        r.countdown = 0; r.endings = kTime; r.time_limit = 300;
        while (r.roles.size() < 4) { r.roles.push_back({}); r.roles.back().can.side = static_cast<uint8_t>(r.roles.size() - 1); }
        r.zones.push_back({"z", {{5, 6}, 14, 20, 0.5f}, ~0u, 1, 0.1f, false, false, true, true});
        const int cars = 2 + pick(199);
        std::vector<uint8_t> roles;
        for (int i = 0; i < cars; ++i) roles.push_back(static_cast<uint8_t>(pick(10) ? pick(4) : kSame));
        Game g(r, roles, seed);
        Match guest;
        for (int round = 0; round < 6; ++round) {
            for (int k = 0; k < 10; ++k) {
                const int car = pick(cars);
                if (!g.m.car(car).in_field) continue;
                if (pick(3) == 0) g.wreck(car, pick(cars));
                if (Permissions *p = g.m.permissions(car)) p->speed = 0.5f + static_cast<float>(pick(20)) / 10, p->weapons = pick(2), p->takes = static_cast<float>(pick(30)) / 10;
                g.m.set_role(pick(cars), static_cast<uint8_t>(pick(4)));
                g.m.add_score(car, static_cast<float>(pick(9)) + 0.5f);
            }
            if (Rules &live = g.m.edit(); !live.zones.empty()) live.zones[0].shape.at.x += 3;
            g.run(0.5f);
            const auto pages = g.m.write();
            CHECK(pages.size() < 32, "%zu pages", pages.size());
            for (const netplay::Writer &p : pages) {
                CHECK(p.b.size() <= Match::kPageBytes, "a page of %zu bytes", p.b.size());
                for (int cut = 0; cut < 3; ++cut) {   // cut short: refused, unchanged
                    Match same = guest;
                    netplay::Reader broken(p.b.data(), static_cast<size_t>(pick(static_cast<int>(p.b.size()))));
                    const std::vector<netplay::Writer> was = guest.write();
                    if (same.read(broken)) CHECK((p.b[4] != 0), "half a first page was taken");
                    else CHECK(same.write().size() == was.size() && same.write()[0].b == was[0].b, "a refused page changed something");
                }
                netplay::Reader in(p.b.data(), p.b.size());
                CHECK(guest.read(in), "seed %u: refused", seed);
            }
            // Looking is no change, and what a guest changes by itself must not make it deaf to the host.
            const uint32_t looked = g.m.revision();
            for (const Zone &z : g.m.rules().zones) CHECK(z.shape.radius > 0, "radius");
            CHECK(g.m.revision() == looked, "reading the rules counted as a change");
            for (int k = 0; k < 50; ++k) guest.edit();
            for (const netplay::Writer &p : g.m.write()) { netplay::Reader in(p.b.data(), p.b.size()); CHECK(guest.read(in), "again"); }
            CHECK(guest.phase() == g.m.phase() && guest.revision() == g.m.revision() && std::fabs(guest.clock() - g.m.clock()) < 1e-3f, "match");
            for (int i = 0; i < cars; ++i) {
                const CarState &a = g.m.car(i), &b = guest.car(i);
                if (!a.in_field) { CHECK(!b.in_field, "car %d", i); continue; }
                CHECK(a.role == b.role && a.lives == b.lives && a.score == b.score && a.out == b.out && a.wrecks == b.wrecks && a.returns == b.returns, "seed %u car %d", seed, i);
                CHECK(a.can.weapons == b.can.weapons && a.can.side == b.can.side && std::fabs(a.can.speed - b.can.speed) < 0.002f && std::fabs(a.can.takes - b.can.takes) < 0.002f, "seed %u car %d may do other things", seed, i);
                CHECK(g.m.may_fire(i) == guest.may_fire(i) && std::fabs(g.m.damage(0, i, 1) - guest.damage(0, i, 1)) < 0.03f, "car %d: other answers", i);
            }
            CHECK(guest.rules().roles.size() == g.m.rules().roles.size() && guest.rules().roles[0].name == g.m.rules().roles[0].name && guest.rules().zones[0].name == g.m.rules().zones[0].name, "names");
            CHECK(guest.rules().zones[0].shape.at.x == g.m.rules().zones[0].shape.at.x, "zone");
        }
    }
    // Rubbish of every length.
    std::mt19937 rng(9);
    Match m;
    for (int i = 0; i < 20000; ++i) {
        std::vector<uint8_t> b(rng() % 200);
        for (uint8_t &v : b) v = static_cast<uint8_t>(rng());
        if (b.size() > 6) b[4] = static_cast<uint8_t>(rng() % 3), b[5] = 3;
        netplay::Reader r(b.data(), b.size());
        m.read(r);
        m.step(0.05f, {});
        (void)m.ranking();
    }
}
// The same in the words of a script. What is misspelt or impossible is refused, by name, and changes nothing.
void script() {
    using Json = nlohmann::json;
    const Json good = Json::parse(R"({"name":"Test","countdown":0,"ends":["last_side","time"],"time_limit":90,"time_winner":0,"order":["survived","score"],
        "roles":[{"name":"runner","weapons":false,"attacks":false,"after_wreck":"hunter","order":"flee_from_role","of":"hunter","traits":"survivor"},
                 {"name":"hunter","side":1,"lives":-1,"must_win":false,"speed":1.5,"order":"hunt_role","of":["runner"],"traits":{"aggression":0.9}}],
        "zones":[{"name":"hill","x":5,"z":-3,"radius":12,"points":2,"for":["runner"]}]})");
    Rules r;
    std::string why;
    CHECK(read_rules(good, r, why), "%s", why.c_str());
    CHECK(r.endings == (kLastSide | kTime) && r.time_winner == 0 && r.order[0] == Key::Survived && r.order[1] == Key::Score && r.zones[0].roles == 1u, "rules");
    CHECK(!r.roles[0].can.weapons && r.roles[0].can.after_wreck == 1 && r.roles[0].wants.want == ai::Want::FleeRole && r.roles[0].wants.roles == 2u, "runner");
    CHECK(r.roles[0].traits == ai::kSurvivor && r.roles[1].traits.aggression == 0.9f && r.roles[1].traits.intelligence == 0.5f && r.roles[1].can.lives == kForever, "hunter");
    const auto refused = [&](const char *change, const char *word) {
        Json bad = good;
        bad.merge_patch(Json::parse(change));
        Rules same = r;
        std::string e;
        CHECK(!read_rules(bad, same, e) && e.find(word) != std::string::npos, "%s: \"%s\"", change, e.c_str());
        CHECK(same.name == r.name && same.roles.size() == r.roles.size() && same.time_limit == r.time_limit, "%s changed the rules", change);
    };
    refused(R"({"time_limt":3})", "time_limt");
    refused(R"({"time_limit":"long"})", "time_limit");
    refused(R"({"ends":["never"]})", "never");
    refused(R"({"ends":["score"]})", "score_target");
    refused(R"({"roles":[]})", "roles");
    refused(R"({"roles":[{"name":"a"},{"name":"a"}]})", "two roles");
    refused(R"({"roles":[{"name":"a","lives":0}]})", "lives");
    refused(R"({"roles":[{"name":"a","order":"flee_from_role","of":"ghost"}]})", "ghost");
    refused(R"({"roles":[{"name":"a","order":"stay_in_zone"}]})", "zone");
    refused(R"({"roles":[{"name":"a","order":"dance"}]})", "dance");
    refused(R"({"roles":[{"name":"a","traits":{"aggression":7}}]})", "0 to 1");
    refused(R"({"zones":[{"name":"z","radius":-1}]})", "radius");

    Game g(r, {0, 0, 1, kSame});
    const auto does = [&](const char *text) { why.clear(); return carry_out(g.m, Json::parse(text), why); };
    CHECK(does(R"([{"do":"may","who":{"car":0},"weapons":true},{"do":"score","who":{"role":"runner"},"points":3},{"do":"say","text":"hello"}])"), "%s", why.c_str());
    CHECK(g.m.may_fire(0) && !g.m.may_fire(1) && g.m.car(1).score == 3 && g.m.car(2).score == 0, "one car, one role");
    CHECK(does(R"({"do":"order","who":{"role":"runner"},"order":"stay_in_zone","zone":"hill","top_speed":9})") && g.m.car(1).wants.want == ai::Want::StayInZone && g.m.car(2).wants.want == ai::Want::HuntRole, "%s", why.c_str());
    CHECK(does(R"({"do":"traits","who":{"all":true},"traits":"kamikaze"})") && g.m.car(2).traits == ai::kKamikaze, "%s", why.c_str());
    CHECK(does(R"({"do":"zone","zone":"hill","x":40,"on":false})") && g.m.rules().zones[0].shape.at.x == 40 && !g.m.rules().zones[0].on, "%s", why.c_str());
    CHECK(does(R"({"do":"may","who":{"role":"hunter"},"speed":2})") && g.m.car(2).can.speed == 2 && g.m.car(0).can.speed == 1, "%s", why.c_str());
    CHECK(does(R"({"do":"role","who":{"car":0},"to":"hunter"})") && g.m.car(0).can.speed == 2 && g.m.car(0).can.side == 1, "a later hunter is as fast: %s", why.c_str());
    const auto before = g.m.write();
    for (const char *bad : {R"({"do":"fly"})", R"({"do":"may","who":{"car":3},"speed":1})", R"({"do":"may","who":{"car":0},"sped":1})", R"({"do":"may","who":{"car":0,"all":true}})", R"({"do":"zone","zone":"lake"})",
                            R"({"do":"order","who":{"all":true},"order":"hunt_car"})", R"([{"do":"score","who":{"all":true},"points":9},{"do":"score","who":{"role":"ghost"},"points":9}])", R"(7)"})
        CHECK(!does(bad) && !why.empty(), "%s", bad);
    const auto after = g.m.write();
    CHECK(before.size() == after.size() && std::equal(before.begin(), before.end(), after.begin(), [](auto &a, auto &b) { return a.b == b.b; }), "a refused order changed the match");
    CHECK(does(R"({"do":"end","side":1})") && g.m.phase() == Phase::Over && describe(g.m)["winner_side"] == 1 && describe(g.m)["cars"].size() == 3, "%s", why.c_str());
    g.m.stop();
    CHECK(!does(R"({"do":"say","text":"x"})"), "no match");
}
// The settings page: every step up or down leaves rules that a match accepts, and every setting can be moved.
void the_page() {
    std::mt19937 rng(7);
    std::vector<std::string> starts{mode_words::from("Battle (8 AI)"), mode_words::from("Demolition Derby")};
    for (const auto *e : match_events::kAll) starts.emplace_back(e->rules);
    CHECK(mode_words::from("Suicide Race").empty(), "a race has its own judge");
    for (const std::string &start : starts) {
        std::string rules = start;
        CHECK(mode_words::check(rules).empty(), "%s", mode_words::check(rules).c_str());
        int who = -1;
        for (const auto &s : mode_words::settings(rules, who)) {   // one step each way, from the start
            std::string up = start, down = start;
            int a = -1, b = -1;
            const bool moved = mode_words::change(up, a, s.id, 1) | mode_words::change(down, b, s.id, -1);
            CHECK(moved && (s.id == "m_who" || mode_words::changed(start, up) || mode_words::changed(start, down)), "%s cannot be changed", s.id.c_str());
        }
        for (int i = 0; i < 4000; ++i) {
            const auto page = mode_words::settings(rules, who);
            const std::string id = page[rng() % page.size()].id, before = rules;
            const bool ok = mode_words::change(rules, who, id, rng() % 2 ? 1 : -1);
            CHECK(ok && mode_words::check(rules).empty(), "%s from %s: %s", id.c_str(), before.c_str(), mode_words::check(rules).c_str());
            if (i % 200 == 199) rules = start, who = -1;
        }
    }
}
}  // namespace

int main() {
    the_page();
    script();
    contracts(); lives_and_respawns(); who_may_hurt_whom(); credit_and_scores(); zones(); turning(); ends(); a_broken_script(); sync();
    std::printf("%zu events, %d failures\n", std::size(events::kContracts), g_bad);
    return g_bad != 0;
}
