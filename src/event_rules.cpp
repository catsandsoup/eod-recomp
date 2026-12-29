#include "event_rules.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <string_view>
#include <utility>

namespace match {
namespace {
float in_range(float v, float low, float high, float otherwise) { return std::isfinite(v) ? std::clamp(v, low, high) : otherwise; }
void clean(Permissions &p) {
    p.lives = std::max<int16_t>(p.lives, kForever);
    if (p.lives == 0) p.lives = 1;
    p.respawn_after = in_range(p.respawn_after, 0, 60, 3);
    p.safe_after_respawn = in_range(p.safe_after_respawn, 0, 30, 2);
    p.gives = in_range(p.gives, 0, 20, 1); p.takes = in_range(p.takes, 0, 20, 1);
    p.speed = in_range(p.speed, 0.1f, 4, 1); p.power = in_range(p.power, 0.1f, 5, 1);
    p.grip = in_range(p.grip, 0.1f, 4, 1); p.mass = in_range(p.mass, 0.1f, 10, 1);
    p.torch = in_range(p.torch, 0, 30, 0);
}
void clean(ai::Zone &z) {
    z.at.x = in_range(z.at.x, -1e5f, 1e5f, 0); z.at.z = in_range(z.at.z, -1e5f, 1e5f, 0);
    z.radius = in_range(z.radius, 1, 1e4f, 20); z.half_z = in_range(z.half_z, 0, 1e4f, 0); z.yaw = in_range(z.yaw, -100, 100, 0);
}
void put(netplay::Writer &w, const Permissions &p) {
    w.u8(p.side); w.u16(static_cast<uint16_t>(p.lives)); w.u8(p.after_wreck);
    w.u8(p.attacks | p.weapons << 1 | p.hurt << 2 | p.hurts_friends << 3 | p.targetable << 4 | p.scores << 5 | p.must_win << 6);
    for (float v : {p.respawn_after, p.safe_after_respawn, p.gives, p.takes, p.speed, p.power, p.grip, p.mass, p.torch}) w.u16(static_cast<uint32_t>(std::lround(v * 1000 > 65535 ? 65535 : v * 1000)));
}
Permissions get(netplay::Reader &r) {
    Permissions p;
    p.side = static_cast<uint8_t>(r.u8()); p.lives = static_cast<int16_t>(r.u16()); p.after_wreck = static_cast<uint8_t>(r.u8());
    const uint32_t f = r.u8();
    p.attacks = f & 1; p.weapons = f & 2; p.hurt = f & 4; p.hurts_friends = f & 8; p.targetable = f & 16; p.scores = f & 32; p.must_win = f & 64;
    for (float *v : {&p.respawn_after, &p.safe_after_respawn, &p.gives, &p.takes, &p.speed, &p.power, &p.grip, &p.mass, &p.torch}) *v = static_cast<float>(r.u16()) / 1000;
    clean(p);
    return p;
}
}  // namespace

void Rules::clean() {
    countdown = in_range(countdown, 0, 60, 0);
    time_limit = in_range(time_limit, 0, 7200, 0);
    score_target = in_range(score_target, 0, 1e6f, 0);
    overtime = in_range(overtime, 0, 600, 0);
    credit_for = in_range(credit_for, 0, 60, 4);
    for (float *v : {&per_wreck, &per_loss, &per_home, &per_second_alive, &per_lit}) *v = in_range(*v, -1e4f, 1e4f, 0);
    hay_regrows = in_range(hay_regrows, 0, 3600, 0);
    if (hay_regrows > 0) hay_regrows = std::max(hay_regrows, 15.0f);   // it burns for 12.5
    if (roles.empty()) roles.emplace_back();
    if (roles.size() > kMaxRoles) roles.resize(kMaxRoles);
    for (Role &r : roles) {
        match::clean(r.can);
        r.traits = ai::clean(r.traits);
        r.wants.speed = in_range(r.wants.speed, 0, 200, 0);
        if (r.can.after_wreck != kSame && r.can.after_wreck >= roles.size()) r.can.after_wreck = kSame;
    }
    if (zones.size() > kMaxZones) zones.resize(kMaxZones);
    for (Zone &z : zones) {
        match::clean(z.shape);
        z.points_per_second = in_range(z.points_per_second, -1000, 1000, 0);
        z.hurts_per_second = in_range(z.hurts_per_second, 0, 10, 0);
    }
    std::erase_if(deal, [&](uint8_t r) { return r >= roles.size(); });
    if (people >= roles.size()) people = kSame;
    if (!(endings & 31u)) endings = kTime;
    if ((endings & kTime) && time_limit == 0) time_limit = 180;
}

Rules retail(const events::Contract &c) {
    using namespace events;
    Rules r;
    r.name = c.name;
    r.roles.reserve(2);   // `all` and what second() returns stay where they are
    Permissions &all = r.roles[0].can;
    r.roles[0].name = "driver";
    const auto second = [&](const char *first, const char *name) -> Role & {
        r.roles[0].name = first;
        r.roles.push_back({name, all, {}, false, {}});
        r.roles[1].can.side = 1;
        return r.roles[1];
    };
    all.lives = c.out == Out::Never || c.out == Out::Home || c.out == Out::Scored ? kForever : 1;
    switch (c.finish) {
    case Finish::Laps: r.endings = kAllHome | kLastCar; r.per_wreck = 0; r.per_home = 0; break;
    case Finish::LastCar: r.endings = kLastCar; break;
    case Finish::Hunted: r.endings = kLastSide | kAllHome; break;
    case Finish::AllHome: r.endings = kAllHome; break;
    case Finish::Clock: r.endings = kTime; r.time_limit = 120; break;
    case Finish::Score: r.endings = kScore; r.score_target = 10; break;
    case Finish::Player: r.endings = kTime; r.time_limit = 7200; break;
    }
    if (c.order == Order::Track) r.order = {Key::Home, Key::Survived, Key::Score, Key::Wrecks, Key::FewestLost, Key::DamageGiven, Key::LeastDamage, Key::ZoneTime, Key::OnTrack};
    switch (c.referee) {
    case Referee::RedRover: r.order[0] = Key::Survived; r.per_wreck = 0; break;
    case Referee::Gauntlet: case Referee::Detention: {   // the hunted get home, the others stop them
        Role &hunters = second("hunted", "hunter");
        all.lives = 1; hunters.can.lives = kForever; hunters.can.must_win = false;
        r.roles[0].wants.want = ai::Want::Native;
        break;
    }
    case Referee::Wrangling: {                           // the runner lasts until the clock runs out
        Role &wranglers = second("runner", "wrangler");
        all.lives = 1; wranglers.can.lives = kForever; wranglers.can.must_win = false;
        r.endings = kTime | kLastSide; r.time_winner = 0;
        break;
    }
    case Referee::Survival: {
        Role &others = second("survivor", "attacker");
        all.lives = 1; others.can.lives = kForever; others.can.must_win = false;
        r.endings = kTime | kLastSide; r.time_winner = 0;
        break;
    }
    case Referee::Soccer: case Referee::Capture:         // two teams, points by goals or flags
        second("home", "visitors").can.lives = kForever;
        r.side_scores = true; r.per_wreck = 0;
        if (c.referee == Referee::Capture) r.score_target = 5;
        r.overtime = 60;
        break;
    case Referee::King:
        r.per_wreck = 0;
        r.zones.push_back({"ring", {{0, 0}, 20, 0, 0}, ~0u, 1, 0, false, false, true, true});
        break;
    default: break;
    }
    r.clean();
    return r;
}

// ---- The match ----
void Match::tell(What what, int car, int other, float value, std::string text) {
    if (told_.size() >= 1024) return;
    const auto role = [&](int i) { return i >= 0 && i < cars_ ? state_[i].role : kSame; };
    const bool zone = what == What::ZoneEntered || what == What::ZoneLeft;   // `other` is the zone there
    told_.push_back({what, static_cast<int16_t>(car), static_cast<int16_t>(other), value, std::move(text), role(car), zone ? kSame : role(other)});
}
void Match::say(std::string text) {
    text_ = text.substr(0, 80);
    ++said_;
    touch();
    tell(What::Text, kNobody, kNobody, 0, std::move(text));
}
std::vector<Happening> Match::take() { return std::exchange(told_, {}); }
std::vector<int16_t> Match::respawns() { return std::exchange(back_, {}); }
float Match::left() const { return phase_ == Phase::Countdown ? until_ : phase_ == Phase::Overtime ? until_ - clock_ : rules_.time_limit > 0 ? std::max(rules_.time_limit - clock_, 0.0f) : -1; }

void Match::start(const Rules &rules, std::span<const uint8_t> roles, uint32_t seed) {
    const uint32_t was = revision_;
    *this = Match{};
    revision_ = was;
    rules_ = rules;
    rules_.clean();
    seed_ = seed;
    cars_ = static_cast<int>(std::min<size_t>(roles.size(), kMaxCars));
    for (int i = 0; i < cars_; ++i) {
        if (roles[i] == kSame) continue;
        state_[i].in_field = true;
        give(i, roles[i] < rules_.roles.size() ? roles[i] : 0, true);
    }
    phase_ = rules_.countdown > 0 ? Phase::Countdown : Phase::Running;
    until_ = rules_.countdown;
    if (phase_ == Phase::Running) tell(What::Go);
    touch();
}
void Match::give(int car, uint8_t role, bool first) {
    const Role &r = rules_.roles[role];
    CarState &s = state_[car];
    s.role = role;
    s.can = r.can;
    s.wants = r.wants;
    if (s.wants.car == car) s.wants = {.want = ai::Want::SurvivePassive};   // the one everybody is after does not hunt itself
    if (first || r.own_traits) s.traits = r.own_traits ? r.traits : ai::roll(seed_, static_cast<uint32_t>(car));
    s.lives = r.can.lives;
    touch();
}
bool Match::set_role(int car, uint8_t role) {
    if (car < 0 || car >= cars_ || !state_[car].in_field || role >= rules_.roles.size()) return false;
    if (state_[car].role == role) return true;
    CarState &s = state_[car];
    const uint8_t was = s.role;
    const int spent = s.can.lives == kForever ? 0 : s.can.lives - s.lives;
    give(car, role, false);
    // What it has lost it has lost: no new lives by changing sides, and no death by it either.
    if (s.out) s.lives = 0;
    else if (s.lives != kForever) s.lives = static_cast<int16_t>(std::max(1, s.lives - spent));
    tell(What::RoleChanged, car, kNobody, was);
    return true;
}
Permissions *Match::permissions(int car) {
    if (car < 0 || car >= cars_ || !state_[car].in_field) return nullptr;
    touch();
    return &state_[car].can;
}
bool Match::order(int car, const ai::Intent &wants) {
    if (car < 0 || car >= cars_ || !state_[car].in_field || wants.car == car) return false;
    state_[car].wants = wants;
    touch();
    return true;
}
bool Match::order_role(int role, const ai::Intent &wants) {
    if (role < 0 || role >= static_cast<int>(rules_.roles.size())) return false;
    rules_.roles[role].wants = wants;
    for (int i = 0; i < cars_; ++i) if (state_[i].in_field && state_[i].role == role && wants.car != i) state_[i].wants = wants;
    touch();
    return true;
}
bool Match::character(int car, const ai::Traits &traits) {
    if (car < 0 || car >= cars_ || !state_[car].in_field) return false;
    state_[car].traits = ai::clean(traits);
    touch();
    return true;
}
void Match::add_score(int car, float points) {
    if (car < 0 || car >= cars_ || !state_[car].in_field || !std::isfinite(points) || points == 0) return;
    state_[car].score = std::clamp(state_[car].score + std::clamp(points, -kMostPoints, kMostPoints), -kMostPoints, kMostPoints);
    touch();
}
bool Match::set_lives(int car, int lives) {
    if (car < 0 || car >= cars_ || !state_[car].in_field || lives == 0) return false;
    state_[car].can.lives = state_[car].lives = static_cast<int16_t>(std::clamp(lives, kForever, 1000));
    touch();
    return true;
}
void Match::tidy() {
    rules_.clean();
    for (int i = 0; i < cars_; ++i) clean(state_[i].can);
    touch();
}
int Match::find_role(std::string_view name) const {
    for (size_t i = 0; i < rules_.roles.size(); ++i) if (rules_.roles[i].name == name) return static_cast<int>(i);
    return kNobody;
}
int Match::find_zone(std::string_view name) const {
    for (size_t i = 0; i < rules_.zones.size(); ++i) if (rules_.zones[i].name == name) return static_cast<int>(i);
    return kNobody;
}
uint32_t Match::cars_in(uint32_t roles) const {
    uint32_t n = 0;
    for (int i = 0; i < cars_; ++i) n += in(i) && (roles >> state_[i].role & 1);
    return n;
}

float Match::damage(int by, int victim, float raw) const {
    if (!on()) return raw;
    if (victim < 0 || victim >= cars_ || !state_[victim].in_field) return raw;
    const CarState &v = state_[victim];
    if (!running() || !v.can.hurt || clock_ < v.safe_until) return 0;
    float d = raw * v.can.takes;
    if (by >= 0 && by < cars_ && by != victim && state_[by].in_field) {
        const CarState &a = state_[by];
        if (!a.can.attacks || (!a.can.hurts_friends && a.can.side == v.can.side)) return 0;
        d *= a.can.gives;
    }
    return d;
}
void Match::hit(int by, int victim, float damage) {
    if (!running() || victim < 0 || victim >= cars_ || !std::isfinite(damage) || damage <= 0) return;
    state_[victim].taken += damage;
    if (by < 0 || by >= cars_ || by == victim || !state_[by].in_field) return;
    state_[by].given += damage;
    state_[victim].hit_by = static_cast<int16_t>(by);
    state_[victim].hit_at = clock_;
}
float Match::zone_hurts(int car) const {
    if (!running() || !in(car) || state_[car].wrecked || !state_[car].can.hurt || clock_ < state_[car].safe_until) return 0;
    float d = 0;
    for (size_t k = 0; k < rules_.zones.size(); ++k) {
        const Zone &z = rules_.zones[k];
        if (z.on && (z.roles >> state_[car].role & 1) && static_cast<bool>(state_[car].zones >> k & 1) == z.hurts_inside) d += z.hurts_per_second;
    }
    return d * state_[car].can.takes;
}
bool Match::may_fire(int car) const { return !on() || car < 0 || car >= cars_ || !state_[car].in_field || (running() && in(car) && state_[car].can.weapons); }
bool Match::may_target(int by, int victim) const {
    if (!on()) return true;
    if (!in(victim) || !state_[victim].can.targetable || clock_ < state_[victim].safe_until) return false;
    return by < 0 || by >= cars_ || by == victim ? by != victim : state_[by].can.hurts_friends || state_[by].can.side != state_[victim].can.side;
}

void Match::wrecked(int i) {
    CarState &s = state_[i];
    s.wrecked = true;
    ++s.lost;
    const int by = clock_ - s.hit_at <= rules_.credit_for ? s.hit_by : kNobody;
    if (s.can.scores) s.score += rules_.per_loss;
    if (by != kNobody && by != i) {
        const bool friendly = !state_[by].can.hurts_friends && state_[by].can.side == s.can.side;
        if (!friendly) { ++state_[by].wrecks; if (state_[by].can.scores) state_[by].score += rules_.per_wreck; }
    }
    s.hit_by = kNobody;
    s.hit_at = -1e9f;
    tell(What::Wrecked, i, by);
    if (s.can.after_wreck != kSame && s.can.after_wreck < rules_.roles.size() && s.can.after_wreck != s.role) {
        const uint8_t was = s.role;
        give(i, s.can.after_wreck, false);   // with that role's lives: it comes back as one of them
        tell(What::RoleChanged, i, by, was);
    } else if (s.lives > 0) {
        --s.lives;
    }
    if (s.lives == 0) {
        s.out = true;
        tell(What::Out, i, by);
    } else {
        s.back_at = clock_ + s.can.respawn_after;
        s.asked_at = 0;
    }
    touch();
}
void Match::home(int i) {
    if (!running() || !in(i)) return;
    state_[i].home = true;
    state_[i].home_at = clock_;
    if (state_[i].can.scores) state_[i].score += rules_.per_home;
    touch();
}
void Match::hay(int things) {
    hay_ = std::clamp(things, 0, kMaxHay);
    lit_.reset();
    touch();
}
bool Match::light(int thing, int i) {
    if (!running() || thing < 0 || thing >= hay_ || lit(thing)) return false;
    lit_.set(static_cast<size_t>(thing));
    lit_at_[static_cast<size_t>(thing)] = clock_;
    if (in(i)) {
        if (state_[i].can.scores) state_[i].score += rules_.per_lit;
    } else {
        i = kNobody;
    }
    tell(What::Lit, i, kNobody, static_cast<float>(thing));
    touch();
    return true;
}
void Match::leave(int i) {
    if (i < 0 || i >= cars_ || !state_[i].in_field || state_[i].out) return;
    state_[i].out = true;
    tell(What::Out, i);
    touch();
}

void Match::step(float dt, std::span<const CarNow> cars) {
    if (!on() || phase_ == Phase::Over || !std::isfinite(dt) || dt <= 0) return;
    dt = std::min(dt, 0.25f);
    if (phase_ == Phase::Countdown) {
        until_ -= dt;
        if (until_ > 0) return;
        phase_ = Phase::Running;
        until_ = 0;
        tell(What::Go);
        touch();
        return;
    }
    clock_ += dt;
    const int n = std::min(cars_, static_cast<int>(cars.size()));
    // Everybody of this step is looked at before anybody is judged: two that wreck each other both count.
    for (int i = 0; i < n; ++i) {
        CarState &s = state_[i];
        if (!s.in_field || s.out || s.home) continue;
        if (!cars[i].there) { leave(i); continue; }
        if (s.wrecked) {
            if (clock_ >= s.back_at && !(s.asked_at > 0 && !cars[i].wrecked)) {
                s.back_at = clock_ + 5;   // asked again if the game could not do it
                s.asked_at = clock_;
                back_.push_back(static_cast<int16_t>(i));
                ++s.returns;
                touch();
            } else if (s.asked_at > 0 && !cars[i].wrecked) {   // it stands on its wheels again
                s.wrecked = false;
                s.asked_at = 0;
                s.safe_until = clock_ + s.can.safe_after_respawn;
                tell(What::Respawn, i);
                touch();
            }
        } else if (cars[i].wrecked) {
            wrecked(i);
        }
        s.on_track = cars[i].on_track;
        for (; s.lap < cars[i].lap; ++s.lap) tell(What::Lap, i, kNobody, static_cast<float>(s.lap + 1));
        if (cars[i].trailer_lost && !s.trailer_lost) tell(What::TrailerLost, i);
        s.trailer_lost = cars[i].trailer_lost;
        if (cars[i].finished) { tell(What::Finished, i); home(i); continue; }
        if (!s.out && !s.wrecked) {
            s.survived += dt;
            if (s.can.scores) s.score += rules_.per_second_alive * dt;
        }
    }
    if (rules_.hay_regrows > 0 && lit_.any())
        for (int k = 0; k < hay_; ++k) if (lit(k) && clock_ >= lit_at_[static_cast<size_t>(k)] + rules_.hay_regrows) lit_.reset(static_cast<size_t>(k)), touch();
    for (size_t k = 0; k < rules_.zones.size(); ++k) {
        const Zone &z = rules_.zones[k];
        uint32_t sides = 0;
        bool quarrel = false;
        for (int i = 0; i < n; ++i) {
            CarState &s = state_[i];
            const bool inside = z.on && in(i) && !s.wrecked && (z.roles >> s.role & 1) && z.shape.holds(cars[i].at), was = s.zones >> k & 1;
            if (inside != was) {
                s.zones ^= 1u << k;
                tell(inside ? What::ZoneEntered : What::ZoneLeft, i, static_cast<int>(k));
                touch();
            }
            if (inside) quarrel |= sides && !(sides & 1u << (s.can.side & 31)), sides |= 1u << (s.can.side & 31);
        }
        if (!z.on) continue;
        for (int i = 0; i < n; ++i) {
            CarState &s = state_[i];
            if (!(s.zones >> k & 1)) continue;
            s.zone_time += dt;
            if (s.can.scores && !(z.contested && quarrel)) s.score += z.points_per_second * dt;
        }
    }
    judge();
}

bool Match::ahead(int a, int b, bool &same) const {
    const CarState &x = state_[a], &y = state_[b];
    same = false;
    for (Key k : rules_.order) {
        float p = 0, q = 0;
        switch (k) {
        case Key::Score: p = rules_.side_scores ? side_score(x.can.side) : x.score; q = rules_.side_scores ? side_score(y.can.side) : y.score; break;
        case Key::Home: p = x.home ? -x.home_at : -1e9f; q = y.home ? -y.home_at : -1e9f; break;
        case Key::Survived: p = x.survived + (x.out ? 0.0f : 1e6f); q = y.survived + (y.out ? 0.0f : 1e6f); break;
        case Key::Wrecks: p = x.wrecks; q = y.wrecks; break;
        case Key::FewestLost: p = -static_cast<float>(x.lost); q = -static_cast<float>(y.lost); break;
        case Key::DamageGiven: p = x.given; q = y.given; break;
        case Key::LeastDamage: p = -x.taken; q = -y.taken; break;
        case Key::ZoneTime: p = x.zone_time; q = y.zone_time; break;
        case Key::OnTrack: p = x.on_track ? -x.on_track : -1e6f; q = y.on_track ? -y.on_track : -1e6f; break;   // the game's own place knows the laps
        }
        // Rounded, not compared with a margin: a is level with b and b with c, so a is level with c.
        const int64_t whole = std::llround(static_cast<double>(p) * 1000), other = std::llround(static_cast<double>(q) * 1000);
        if (whole != other) return whole > other;
    }
    same = true;
    return a < b;
}
std::vector<Standing> Match::ranking() const {
    std::vector<Standing> r;
    for (int i = 0; i < cars_; ++i) if (state_[i].in_field) r.push_back({static_cast<int16_t>(i), 0});
    // A guest does not know all that counts: it takes the host's word.
    if (std::any_of(r.begin(), r.end(), [&](Standing s) { return state_[s.car].place != 0; })) {
        for (Standing &s : r) s.place = state_[s.car].place;
        std::stable_sort(r.begin(), r.end(), [](Standing a, Standing b) { return a.place < b.place; });
        return r;
    }
    bool same;
    // The side that has won stands first, whatever its cars scored.
    std::sort(r.begin(), r.end(), [&](Standing a, Standing b) {
        if (winner_side_ != kNobody) {
            const bool p = state_[a.car].can.side == winner_side_, q = state_[b.car].can.side == winner_side_;
            if (p != q) return p;
        }
        return ahead(a.car, b.car, same);
    });
    for (size_t i = 0; i < r.size(); ++i) {
        same = false;
        if (i) ahead(r[i - 1].car, r[i].car, same);
        r[i].place = same ? r[i - 1].place : static_cast<uint16_t>(i + 1);
    }
    return r;
}
float Match::side_score(uint8_t side) const {
    float sum = 0;
    for (int i = 0; i < cars_; ++i) if (state_[i].in_field && state_[i].can.side == side) sum += state_[i].score;
    return sum;
}

void Match::judge() {
    // Who is left, and on which sides.
    int left = 0, field = 0;
    uint32_t sides_left = 0;
    bool all_home = true, any_home = false;
    for (int i = 0; i < cars_; ++i) {
        const CarState &s = state_[i];
        if (!s.in_field) continue;
        ++field;
        if (s.can.must_win) sides_ |= 1u << (s.can.side & 31);
        if (s.home) any_home = true;
        if (s.out || s.home) continue;
        ++left;
        if (s.can.must_win) all_home = false, sides_left |= 1u << (s.can.side & 31);
    }
    const auto best = [&](bool &shared) {
        int first = kNobody;
        shared = false;
        for (int i = 0; i < cars_; ++i) {
            const CarState &s = state_[i];
            if (!s.in_field || !s.can.scores) continue;
            if (first == kNobody) { first = i; continue; }
            const float a = rules_.side_scores ? side_score(s.can.side) : s.score, b = rules_.side_scores ? side_score(state_[first].can.side) : state_[first].score;
            if (std::fabs(a - b) <= 1e-3f) { if (!rules_.side_scores || s.can.side != state_[first].can.side) shared = true; }
            else if (a > b) first = i, shared = false;
        }
        return first;
    };
    bool shared = false;
    const int first = best(shared);
    if (!shared && first != leader_ && first != kNobody && (leader_ == kNobody ? state_[first].score > 0 : true)) {
        leader_ = first;
        tell(What::NewLeader, first);
    }
    if (rules_.endings & kLastCar && field > 1 && left <= 1) return end();
    if (rules_.endings & kLastSide) {
        if (std::popcount(sides_) > 1 ? std::popcount(sides_left) <= 1 : sides_ && !sides_left && !any_home) {
            int winner = kNobody;
            if (sides_left) winner = std::countr_zero(sides_left);
            else for (int i = 0; i < cars_ && winner == kNobody; ++i) if (state_[i].in_field && !state_[i].can.must_win) winner = state_[i].can.side;   // the hunters
            return end(winner);
        }
    }
    if (rules_.endings & kAllHome && all_home && sides_) return end(kNobody);
    if (rules_.endings & kScore && rules_.score_target > 0 && first != kNobody && !shared) {
        const float most = rules_.side_scores ? side_score(state_[first].can.side) : state_[first].score;
        if (most >= rules_.score_target - 1e-3f) return end(rules_.side_scores ? state_[first].can.side : kNobody);
    }
    if (phase_ == Phase::Overtime) {
        if (!shared || clock_ >= until_) return end(rules_.side_scores && !shared && first != kNobody ? state_[first].can.side : kNobody);
        return;
    }
    if (rules_.endings & kTime && rules_.time_limit > 0 && clock_ >= rules_.time_limit) {
        if (rules_.time_winner != kSame) return end(rules_.time_winner);
        if (shared && rules_.overtime > 0) {
            phase_ = Phase::Overtime;
            until_ = clock_ + rules_.overtime;
            tell(What::Overtime);
            touch();
            return;
        }
        end(rules_.side_scores && !shared && first != kNobody ? state_[first].can.side : kNobody);
    }
}
void Match::end(int side) {
    if (!on() || phase_ == Phase::Over) return;
    phase_ = Phase::Over;
    winner_side_ = side;
    const std::vector<Standing> r = ranking();
    winner_ = !r.empty() && (r.size() < 2 || r[1].place != 1) ? r[0].car : kNobody;
    if (side != kNobody && r.size() > 1 && state_[r[0].car].can.side == state_[r[1].car].can.side) winner_ = kNobody;   // the side has won
    tell(What::Over, winner_, side);
    touch();
}

// ---- Host to guests ----
// Page: revision u32, page u8, pages u8. Page 0: the match and its zones; the others: cars, each with its number.
std::vector<netplay::Writer> Match::write() const {
    std::vector<netplay::Writer> pages(1);
    netplay::Writer &w = pages[0];
    const auto head = [&](netplay::Writer &p) { p.u32(revision_); p.u8(static_cast<uint32_t>(&p == &pages[0] ? 0 : pages.size() - 1)); p.u8(0); };
    std::array<uint16_t, kMaxCars> place{};
    for (const Standing s : ranking()) place[static_cast<size_t>(s.car)] = s.place;
    head(w);
    w.u8(static_cast<uint32_t>(phase_)); w.f32(clock_); w.f32(until_); w.f32(rules_.time_limit); w.f32(rules_.score_target);
    w.u8(rules_.side_scores); w.u16(static_cast<uint32_t>(cars_)); w.u16(static_cast<uint16_t>(winner_)); w.u16(static_cast<uint16_t>(winner_side_));
    w.str(rules_.name, 40); w.u8(said_); w.str(text_, 80);
    w.u16(static_cast<uint32_t>(hay_));
    for (int k = 0; k < hay_; k += 8) {
        uint32_t eight = 0;
        for (int b = 0; b < 8; ++b) eight |= static_cast<uint32_t>(lit(k + b)) << b;
        w.u8(eight);
    }
    w.u8(static_cast<uint32_t>(rules_.zones.size()));
    for (const Zone &z : rules_.zones) {
        w.f32(z.shape.at.x); w.f32(z.shape.at.z); w.f32(z.shape.radius); w.f32(z.shape.half_z); w.f32(z.shape.yaw);
        w.u8(z.on | z.shown << 1 | z.hurts_inside << 2); w.f32(z.hurts_per_second);
    }
    // The second page: what the roles and zones are called.
    pages.emplace_back();
    head(pages.back());
    pages.back().u8(static_cast<uint32_t>(rules_.roles.size()));
    for (const Role &o : rules_.roles) pages.back().str(o.name, 20);
    for (const Zone &z : rules_.zones) pages.back().str(z.name, 20);
    for (int i = 0; i < cars_; ++i) {
        const CarState &s = state_[i];
        if (!s.in_field) continue;
        if (pages.size() == 2 || pages.back().b.size() + 50 > kPageBytes) { pages.emplace_back(); head(pages.back()); }
        netplay::Writer &p = pages.back();
        p.u8(static_cast<uint32_t>(i)); p.u8(s.role); p.u16(static_cast<uint16_t>(s.lives)); p.f32(s.score); p.u16(s.wrecks); p.u16(s.lost);
        p.u8(s.out | s.home << 1 | s.wrecked << 2); p.f32(s.safe_until); p.u8(s.returns); p.u16(place[static_cast<size_t>(i)]);
        put(p, s.can);
    }
    for (netplay::Writer &p : pages) p.b[5] = static_cast<uint8_t>(pages.size());
    return pages;
}
bool Match::read(netplay::Reader &r) {
    const uint32_t revision = r.u32(), page = r.u8(), pages = r.u8();
    if (!r.ok || !pages || page >= pages || pages > 32) return false;
    if (const uint32_t late = heard_ - revision; late && late < 4096) return true;   // overtaken on the way
    if (page == 0) {
        Match m = *this;
        const uint32_t phase = r.u8();
        m.clock_ = r.f32(); m.until_ = r.f32(); m.rules_.time_limit = r.f32(); m.rules_.score_target = r.f32();
        m.rules_.side_scores = r.u8(); m.cars_ = static_cast<int>(r.u16()); m.winner_ = static_cast<int16_t>(r.u16()); m.winner_side_ = static_cast<int16_t>(r.u16());
        m.rules_.name = r.str(); m.said_ = static_cast<uint8_t>(r.u8()); m.text_ = r.str();
        const uint32_t hay = r.u16();
        if (!r.ok || hay > kMaxHay) return false;
        m.hay_ = static_cast<int>(hay);
        m.lit_.reset();
        for (uint32_t k = 0; k < hay; k += 8) for (uint32_t b = 0, eight = r.u8(); b < 8 && k + b < hay; ++b) m.lit_.set(k + b, eight >> b & 1);
        const uint32_t zones = r.u8();
        if (!r.ok || phase > static_cast<uint32_t>(Phase::Over) || m.cars_ > kMaxCars || zones > kMaxZones || !std::isfinite(m.clock_) || !std::isfinite(m.until_)) return false;
        m.rules_.zones.resize(zones);
        for (Zone &z : m.rules_.zones) {
            z.shape = {{r.f32(), r.f32()}, r.f32(), r.f32(), r.f32()};
            const uint32_t f = r.u8();
            z.on = f & 1; z.shown = f & 2; z.hurts_inside = f & 4; z.hurts_per_second = in_range(r.f32(), 0, 10, 0);
            clean(z.shape);
        }
        if (!r.ok || r.p != r.e) return false;
        m.phase_ = static_cast<Phase>(phase);
        m.revision_ = m.heard_ = revision;
        *this = std::move(m);
        return true;
    }
    if (page == 1) {
        const uint32_t roles = r.u8();
        if (!r.ok || roles > kMaxRoles) return false;
        std::vector<Role> named(roles);
        std::vector<std::string> zones;
        for (Role &o : named) o.name = r.str();
        while (r.ok && r.p < r.e) zones.push_back(r.str());
        if (!r.ok || zones.size() > kMaxZones) return false;
        rules_.roles = std::move(named);
        for (size_t i = 0; i < std::min(zones.size(), rules_.zones.size()); ++i) rules_.zones[i].name = zones[i];
        return true;
    }
    std::vector<std::pair<int, CarState>> got;
    while (r.ok && r.p < r.e) {
        const int i = static_cast<int>(r.u8());
        CarState s = state_[i];
        s.in_field = true;
        s.role = static_cast<uint8_t>(r.u8()); s.lives = static_cast<int16_t>(r.u16()); s.score = r.f32();
        s.wrecks = static_cast<uint16_t>(r.u16()); s.lost = static_cast<uint16_t>(r.u16());
        const uint32_t f = r.u8();
        s.out = f & 1; s.home = f & 2; s.wrecked = f & 4; s.safe_until = r.f32(); s.returns = static_cast<uint8_t>(r.u8()); s.place = static_cast<uint16_t>(r.u16());
        s.can = get(r);
        if (!r.ok || s.role >= kMaxRoles || !std::isfinite(s.score) || !std::isfinite(s.safe_until)) return false;
        got.emplace_back(i, s);
    }
    if (!r.ok) return false;
    for (auto &[i, s] : got) state_[i] = s;
    return true;
}

}  // namespace match
