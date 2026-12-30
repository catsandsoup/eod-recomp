#include "ai_intent.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace ai {
namespace {
constexpr float kPi = 3.14159265f, kCar = 2.6f;   // kCar: half a length, with some air
constexpr float kTurning = 9.0f, kGrip = 12.0f;   // m, the tightest circle a car drives; m/s2 sideways

Vec operator+(Vec a, Vec b) { return {a.x + b.x, a.z + b.z}; }
Vec operator-(Vec a, Vec b) { return {a.x - b.x, a.z - b.z}; }
Vec operator*(Vec a, float k) { return {a.x * k, a.z * k}; }
float dot(Vec a, Vec b) { return a.x * b.x + a.z * b.z; }
float size(Vec a) { return std::sqrt(dot(a, a)); }
Vec unit(Vec a, Vec otherwise = {0, 1}) { const float l = size(a); return l > 1e-4f ? a * (1 / l) : otherwise; }
Vec right_of(Vec f) { return {f.z, -f.x}; }       // forward (0,1) has its right at (1,0)
float mix(float a, float b, float t) { return a + (b - a) * t; }
bool known(float v) { return std::isfinite(v); }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float unit_random(uint32_t &s) { return static_cast<float>(next(s) >> 8) * (1.0f / 16777216.0f); }
uint32_t scramble(uint32_t a, uint32_t b) {
    uint32_t h = a * 0x9E3779B1u ^ (b + 1) * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15;
    return h ? h : 1;
}
// Metres from p to the edge; negative outside.
float to_edge(std::span<const Vec> edge, Vec p) {
    if (edge.size() < 3) return 1e9f;
    float best = 1e18f;
    bool in = false;
    for (size_t i = 0, k = edge.size() - 1; i < edge.size(); k = i++) {
        const Vec a = edge[k], e = edge[i] - a, v = p - a;
        const float t = std::clamp(dot(v, e) / std::max(dot(e, e), 1e-6f), 0.0f, 1.0f);
        const Vec d = v - e * t;
        best = std::min(best, dot(d, d));
        if ((edge[i].z > p.z) != (a.z > p.z) && p.x < (a.x - edge[i].x) * (p.z - edge[i].z) / (a.z - edge[i].z) + edge[i].x) in = !in;
    }
    return in ? std::sqrt(best) : -std::sqrt(best);
}
Vec middle(std::span<const Vec> edge) {
    Vec m;
    for (Vec p : edge) m = m + p;
    return edge.empty() ? m : m * (1.0f / static_cast<float>(edge.size()));
}
const Ground *walls(const World &w) { return w.ground && w.ground->ready() ? w.ground : nullptr; }
bool usable(const World &w, int car) { return car >= 0 && car < static_cast<int>(w.cars.size()) && w.cars[car].in; }
constexpr const char *kNames[kWants] = {"native", "seek_zone", "stay_in_zone", "defend_zone", "flee_from_car", "flee_from_role",
                                        "hunt_car", "hunt_role", "escort_car", "follow_route", "survive_passive"};
}  // namespace

const char *name(Want w) { return static_cast<int>(w) < kWants ? kNames[static_cast<int>(w)] : "?"; }
bool parse(const char *text, Want &out) {
    for (int i = 0; i < kWants; ++i) if (text && !std::strcmp(text, kNames[i])) return out = static_cast<Want>(i), true;
    return false;
}

Traits clean(Traits t) {
    for (float *v : {&t.aggression, &t.risk_taking, &t.self_preservation, &t.intelligence, &t.grudge_memory}) *v = known(*v) ? std::clamp(*v, 0.0f, 1.0f) : 0.5f;
    return t;
}
Traits roll(uint32_t seed, uint32_t slot) {
    uint32_t s = scramble(seed, slot);
    constexpr Traits kinds[] = {kOrdinary, kKamikaze, kSurvivor, kHunter, kAvenger, kRookie};
    Traits t = kinds[next(s) % std::size(kinds)];
    for (float *v : {&t.aggression, &t.risk_taking, &t.self_preservation, &t.intelligence, &t.grudge_memory}) *v += (unit_random(s) - 0.5f) * 0.3f;
    return clean(t);
}

bool Zone::holds(Vec p, float margin) const {
    const Vec d = p - at;
    if (half_z <= 0) return size(d) <= radius - margin;
    const Vec f{std::sin(yaw), std::cos(yaw)};
    return std::fabs(dot(d, right_of(f))) <= radius - margin && std::fabs(dot(d, f)) <= half_z - margin;
}
Vec Zone::inside(Vec p, float margin) const {
    const Vec d = p - at;
    if (half_z <= 0) {
        const float r = std::max(radius - margin, 0.0f), l = size(d);
        return l <= r ? p : at + d * (r / l);
    }
    const Vec f{std::sin(yaw), std::cos(yaw)}, r = right_of(f);
    const float a = std::max(radius - margin, 0.0f), b = std::max(half_z - margin, 0.0f);
    return at + r * std::clamp(dot(d, r), -a, a) + f * std::clamp(dot(d, f), -b, b);
}

void Brain::reset(uint32_t seed) { *this = Brain{}; rng_ = scramble(seed, 77); side_ = rng_ & 1 ? 1.0f : -1.0f; }

float Brain::grudge(int car, float now, const Traits &t) const {
    const float lasts = 4 + 56 * t.grudge_memory * t.grudge_memory;   // seconds until it is down to a third
    for (const Grudge &g : grudges_) if (g.car == car && car != kNobody) return g.heat * std::exp(-std::max(now - g.at, 0.0f) / lasts) * 2 * t.grudge_memory;
    return 0;
}
void Brain::hit_by(int by, float strength, float now, const Traits &t) {
    if (by < 0 || !known(strength) || strength <= 0) return;
    Grudge *slot = &grudges_[0];
    for (Grudge &g : grudges_) {
        if (g.car == by) { slot = &g; break; }
        if (g.car == kNobody) { slot = &g; continue; }
        if (slot->car != kNobody && grudge(g.car, now, t) < grudge(slot->car, now, t)) slot = &g;
    }
    const float kept = slot->car == by ? slot->heat * std::exp(-std::max(now - slot->at, 0.0f) / (4 + 56 * t.grudge_memory * t.grudge_memory)) : 0;
    *slot = {static_cast<int16_t>(by), std::min(kept + strength, 5.0f), now};
    choose_at_ = std::min(choose_at_, now);
}

// Whom to go for: near, in reach, hurt, and above all whoever has it coming.
int Brain::choose(int self, const World &w, const Traits &t, uint32_t roles, const Zone *near, float reach) {
    if (w.now < choose_at_ && usable(w, target_) && w.cars[target_].targetable && (!roles || roles >> (w.cars[target_].role & 31) & 1)
        && (!near || near->holds(w.cars[target_].at, -reach))) return target_;
    const Car &me = w.cars[self];
    int best = kNobody;
    float best_cost = 1e30f;
    for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
        const Car &c = w.cars[i];
        if (i == self || !c.in || !c.targetable || (roles && !(roles >> (c.role & 31) & 1))) continue;
        if (near && !near->holds(c.at, -reach)) continue;
        const Vec d = c.at - me.at;
        const float range = size(d), ahead = dot(unit(d, me.forward), me.forward);
        float cost = range + (1 - ahead) * 10 + c.health * 15 * t.intelligence;
        cost /= 1 + 2.5f * grudge(i, w.now, t);
        if (i == target_) cost *= 0.75f;
        if (cost < best_cost) best_cost = cost, best = i;
    }
    choose_at_ = w.now + 0.7f;
    return best;
}

// The way out: from every threat, the near ones most, seen where they will be.
Vec Brain::away(int self, const World &w, const Traits &t, uint32_t roles, int only, float &nearest) const {
    const Car &me = w.cars[self];
    const float ahead = mix(0.1f, 1.2f, t.intelligence);
    Vec out;
    nearest = 1e9f;
    for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
        const Car &c = w.cars[i];
        if (i == self || !c.in || (only != kNobody ? i != only : roles && !(roles >> (c.role & 31) & 1))) continue;
        const Vec d = me.at - (c.at + c.velocity * ahead);
        const float now_far = size(me.at - c.at), l = std::max(size(d), 1.0f);
        nearest = std::min(nearest, now_far);
        out = out + d * (1 / (l * l));
    }
    // Those running too: spread out instead of bunching up.
    if (only != kNobody || roles)
        for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
            const Vec d = me.at - w.cars[i].at;
            const float l = std::max(size(d), 2.0f);
            if (i != self && w.cars[i].in && l < 18) out = out + d * ((nearest > 14 ? 0.8f : 0.3f) * t.self_preservation / (l * l));
        }
    return out;
}

Brain::Goal Brain::goal_for(int self, const World &w, const Intent &in, const Traits &t) {
    const Car &me = w.cars[self];
    const Zone *zone = in.zone < w.zones.size() ? &w.zones[in.zone] : nullptr;
    const float caution = std::clamp(t.self_preservation - t.risk_taking * 0.5f, 0.0f, 1.0f);
    Goal g;
    g.at = me.at + me.forward * 20;

    const auto run = [&](uint32_t roles, int only, float cares) {
        float nearest = 0;
        const Vec out = away(self, w, t, roles, only, nearest);
        if (const Ground *ground = walls(w)) {
            // Of all the ways that lead somewhere: the one that ends furthest from them and leaves a way on from there.
            const float forward = std::atan2(me.forward.x, me.forward.z), far = nearest < cares ? 34.0f : 20.0f;
            float best = -1e9f;
            for (int k = 0; k < 24; ++k) {
                const float a = forward + static_cast<float>(k) * kPi / 12;
                const Vec d{std::sin(a), std::cos(a)};
                const float free = ground->free_way(me.at, me.at + d * far);
                const Vec end = me.at + d * std::max(free - 2, 0.0f);
                float score = dot(d, unit(out, me.forward)) * 6 - (1 - dot(d, me.forward)) * 3 + std::min(ground->room(end), 8.0f) * 0.8f + std::min(free, 12.0f);
                for (int j = 0; j < 8; ++j) score += ground->free_way(end, end + Vec{std::sin(a + j * kPi / 4), std::cos(a + j * kPi / 4)} * 16) * 0.12f;
                float closest = 60, passing = 60;
                for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
                    const Car &c = w.cars[i];
                    if (i == self || !c.in || (only != kNobody ? i != only : roles && !(roles >> (c.role & 31) & 1))) continue;
                    const Vec them = c.at + c.velocity * mix(0.2f, 1.0f, t.intelligence);
                    closest = std::min(closest, size(end - them));
                    passing = std::min(passing, size(me.at + d * std::clamp(dot(them - me.at, d), 0.0f, free) - them));
                }
                score += closest * 0.6f - std::max(9 - passing, 0.0f) * 2.5f;
                if (score > best) best = score, g.at = end;
            }
            if (size(g.at - me.at) < 6) g.at = me.at + unit(g.at - me.at, me.forward) * 6;
            g.speed = nearest < cares ? 40 : nearest < cares * 2 ? 18 : 8;
            g.stop = nearest > cares * 3;
            g.hurry = nearest < 25;
            return;
        }
        // Along the wall rather than into it, and never into the corner.
        const Vec m = middle(w.edge);
        const float room = to_edge(w.edge, me.at);
        Vec d = unit(out, me.forward);
        if (!w.edge.empty()) {
            const Vec in_dir = unit(m - me.at, me.forward);
            const float pull = std::clamp(1 - room / 22.0f, 0.0f, 1.0f);
            const Vec along = right_of(in_dir) * (dot(right_of(in_dir), me.forward + d * 0.5f) >= 0 ? 1.0f : -1.0f);
            d = unit(d * (1 - pull) + along * pull + in_dir * (pull * 0.55f), me.forward);
        }
        g.at = me.at + d * 25;
        g.speed = nearest < cares ? 40 : nearest < cares * 2 ? 18 : 8;
        g.stop = nearest > cares * 3;
        g.hurry = nearest < 25;
    };
    const auto attack = [&](int car) {
        const Car &c = w.cars[car];
        const Vec d = c.at - me.at;
        const float range = size(d), closing = std::max(size(me.velocity), 12.0f);
        const float lead = std::min(range / closing, 2.0f) * mix(0.2f, 1.0f, t.intelligence);
        g.at = c.at + c.velocity * lead;
        g.speed = mix(16, 40, std::max(t.aggression, t.risk_taking));
        g.contact = true;
        if (const Ground *ground = walls(w); ground && !ground->straight(me.at, c.at)) { run_on_until_ = 0; g.at = c.at; return; }   // first get to where it can be seen
        // A circle through here and there: too fast for it, slow down; tighter than the car turns, drive on and come back
        // round. Otherwise it would circle its target forever.
        const Vec to = range < 15 ? d : g.at - me.at;
        const float circle = dot(to, to) / (2 * std::max(std::fabs(dot(to, right_of(me.forward))), 0.1f));
        if (w.now >= run_on_until_ && w.now >= reverse_until_ && circle < kTurning * 1.05f && size(c.at - me.at) > kCar) {
            if (size(me.velocity) < 5 && range < 10) {   // slow and close: backing round is quicker
                turn_ = dot(to, right_of(me.forward)) >= 0 ? -1.0f : 1.0f;
                reverse_until_ = escape_until_ = w.now + 1.1f;
            } else {
                run_on_until_ = w.now + 0.9f;
            }
        }
        if (w.now < run_on_until_) {
            const Vec on = me.at + me.forward * 18;
            const Ground *ground = walls(w);
            g.at = ground ? (ground->straight(me.at, on) ? on : c.at) : to_edge(w.edge, on) > 4 ? on : middle(w.edge);
            g.contact = false;
            g.speed = 13;
        } else if (circle < 60) {
            g.speed = std::min(g.speed, std::max(std::sqrt(kGrip * circle), 9.0f));
        }
    };

    switch (in.want) {
    case Want::Native: g.stop = true; break;
    case Want::SeekZone:
        target_ = kNobody;
        if (!zone) { g.stop = true; break; }
        g.at = zone->at;
        g.stop = zone->holds(me.at, std::min(kCar, zone->radius * 0.5f));
        g.speed = std::clamp(size(zone->at - me.at) * 0.8f, 5.0f, 35.0f);
        break;
    case Want::StayInZone: {
        target_ = kNobody;
        if (!zone) { g.stop = true; break; }
        const float small = zone->half_z > 0 ? std::min(zone->radius, zone->half_z) : zone->radius, margin = std::min(kCar, small * 0.4f);
        if (!zone->holds(me.at, margin)) {
            g.at = zone->inside(zone->at + (me.at - zone->at) * 0.35f, margin);
            g.speed = std::clamp(size(g.at - me.at) * 0.9f, 5.0f, 32.0f);
            g.back = true;
            if (zone->holds(me.at)) g.fence = zone;
            break;
        }
        g.fence = zone;
        g.margin = margin * 0.6f;
        // Inside: keep moving, slowly enough for the circle there is room for. A brawler shoves whoever is in here too.
        const int guest = t.aggression > 0.65f ? choose(self, w, t, 0, zone, 0) : kNobody;
        if (guest != kNobody && zone->holds(w.cars[guest].at, margin)) {
            target_ = guest;
            attack(guest);
            g.at = zone->inside(g.at, margin);
            g.speed = std::min(g.speed, std::max(5.0f, 0.55f * zone->radius));
            break;
        }
        // Somebody is about to hit it: out of the way, sideways, without leaving.
        const float notice = mix(0.4f, 1.8f, t.intelligence) * mix(1.0f, 0.5f, t.risk_taking);
        for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
            const Car &c = w.cars[i];
            const Vec d = me.at - c.at, v = c.velocity - me.velocity;
            const float closing = dot(v, unit(d));
            if (i == self || !c.in || closing < 4 || size(d) > closing * notice + kCar || size(d - unit(v) * dot(d, unit(v))) > 2 * kCar) continue;
            const Vec side = right_of(unit(v)) * (dot(right_of(unit(v)), zone->at - me.at + me.forward * 4) >= 0 ? 1.0f : -1.0f);
            g.at = zone->inside(me.at + side * 14, margin);
            g.speed = 12;
            return g;
        }
        // Room to circle: keep moving. Otherwise wait in the middle, off the nearest car.
        const float ring = small * 0.55f;
        const Vec d = unit(me.at - zone->at, me.forward);
        if (ring > kTurning * 1.2f) {
            g.at = zone->at + unit(d + right_of(d) * (side_ * 0.9f)) * ring;
            g.speed = std::clamp(ring * 0.6f, 5.0f, 9.0f);
        } else {
            g.stop = true;
        }
        break;
    }
    case Want::DefendZone: {
        if (!zone) { g.stop = true; break; }
        target_ = choose(self, w, t, in.roles, zone, 12 + 15 * t.aggression);
        if (target_ != kNobody) {
            attack(target_);
            g.fence = zone;
            g.margin = -(6 + 10 * t.aggression);
            g.at = zone->inside(g.at, g.margin);
        } else {
            const Vec d = unit(me.at - zone->at, me.forward);
            const float ring = zone->radius * 0.8f + 2;
            g.at = zone->at + unit(d + right_of(d) * (side_ * 0.9f)) * ring;
            g.speed = std::clamp(ring * 0.6f, 4.0f, 14.0f);
        }
        break;
    }
    case Want::FleeCar:
        target_ = usable(w, in.car) ? in.car : kNobody;
        if (target_ == kNobody) g.stop = true; else run(0, in.car, 60);
        break;
    case Want::FleeRole: {
        target_ = kNobody;
        float best = 1e9f;
        for (int i = 0; i < static_cast<int>(w.cars.size()); ++i)
            if (i != self && w.cars[i].in && in.roles >> (w.cars[i].role & 31) & 1)
                if (const float d = size(w.cars[i].at - me.at); d < best) best = d, target_ = i;
        if (target_ == kNobody) g.stop = true; else run(in.roles, kNobody, 60);
        break;
    }
    case Want::HuntCar: case Want::HuntRole:
        target_ = in.want == Want::HuntRole ? (in.roles ? choose(self, w, t, in.roles, nullptr, 0) : kNobody) : usable(w, in.car) && in.car != self ? in.car : kNobody;
        if (target_ == kNobody) { g.stop = true; break; }
        // Badly hurt and fond of living: break off until there is some room, then come back.
        if (me.health < 0.45f * caution && size(w.cars[target_].at - me.at) < 25) run(0, target_, 25); else attack(target_);
        break;
    case Want::EscortCar: {
        target_ = kNobody;
        if (!usable(w, in.car) || in.car == self) { g.stop = true; break; }
        const Car &ward = w.cars[in.car];
        const Zone about{ward.at, 14 + 10 * t.aggression, 0, 0};
        float best = 1e9f;
        for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
            const Car &c = w.cars[i];
            if (i == self || i == in.car || !c.in || !c.targetable || c.role == me.role || (in.roles && !(in.roles >> (c.role & 31) & 1)) || !about.holds(c.at)) continue;
            if (const float d = size(c.at - ward.at); d < best) best = d, target_ = i;
        }
        if (target_ != kNobody) { attack(target_); break; }
        g.at = ward.at + ward.velocity * 0.6f + right_of(ward.forward) * (side_ * 6.0f) - ward.forward * 2.0f;
        g.speed = size(ward.velocity) + std::clamp((size(g.at - me.at) - 4) * 0.6f, -4.0f, 14.0f);
        g.stop = size(ward.velocity) < 1 && size(g.at - me.at) < 5;
        break;
    }
    case Want::FollowRoute: {
        target_ = kNobody;
        if (in.route >= w.routes.size() || w.routes[in.route].points.size() < 2) { g.stop = true; break; }
        const Route &r = w.routes[in.route];
        const size_t n = r.points.size(), parts = r.closed ? n : n - 1;
        size_t part = 0;
        float along = 0, best = 1e18f;
        for (size_t i = 0; i < parts; ++i) {
            const Vec a = r.points[i], e = r.points[(i + 1) % n] - a;
            const float u = std::clamp(dot(me.at - a, e) / std::max(dot(e, e), 1e-6f), 0.0f, 1.0f);
            const Vec off = me.at - (a + e * u);
            const float cost = dot(off, off) + 16 * (1 - dot(unit(e), me.forward));
            if (cost < best) best = cost, part = i, along = u;
        }
        float ahead = std::clamp(6 + size(me.velocity) * mix(0.35f, 0.7f, t.intelligence), 6.0f, 35.0f);
        for (size_t k = 0; k <= parts; ++k) {
            const Vec a = r.points[part], e = r.points[(part + 1) % n] - a;
            const float l = size(e), left = l * (1 - along);
            g.at = a + e * std::min(1.0f, along + ahead / std::max(l, 1e-3f));
            if (ahead <= left) break;
            ahead -= left, along = 0;
            if (++part >= parts) { if (!r.closed) break; part = 0; }
        }
        g.speed = 34;
        if (!r.closed) {   // it ends: slow down for the end and stop there
            const float left = size(r.points[n - 1] - me.at);
            if (part >= n - 2) g.speed = std::clamp(left * 0.7f, 3.0f, 34.0f);
            g.stop = part >= n - 2 && left < 5;
        }
        break;
    }
    case Want::SurvivePassive: target_ = kNobody; run(0, kNobody, mix(18, 45, t.self_preservation)); break;
    }
    if (in.speed > 0) g.speed = std::min(g.speed, in.speed);
    // Something solid in between: round it, by the way there really is. Asking for that is dear, so not every time.
    if (const Ground *ground = walls(w); ground && !g.stop && !ground->straight(me.at, g.at)) {
        if (w.now >= route_at_ || size(route_ - me.at) < 8) route_ = ground->toward(me.at, g.at, me.forward), route_at_ = w.now + 0.5f + 0.3f * unit_random(rng_);
        g.at = route_;
        g.contact = g.back = false;
        g.speed = std::min(g.speed, std::max(9.0f, size(g.at - me.at) * 0.9f));
    }
    return g;
}

// The heading to steer for: the goal's, unless something is in the way and this driver minds.
float Brain::heading(int self, const World &w, const Traits &t, const Goal &g, float &clear) const {
    const Car &me = w.cars[self];
    const Vec to = g.at - me.at;
    const float want = std::atan2(to.x, to.z), speed = std::max(size(me.velocity), 5.0f);
    const float look = mix(0.35f, 1.9f, t.intelligence);                              // seconds
    const float minds = std::clamp(0.15f + 1.3f * t.self_preservation - 0.9f * t.risk_taking + 0.35f * t.intelligence, 0.0f, 1.6f);
    const float minds_wall = std::clamp(0.7f + 0.8f * t.intelligence - 0.5f * t.risk_taking, 0.15f, 1.5f);
    const float reach = speed * look + 6;
    // Only what can matter within the look-ahead.
    struct Thing { Vec at, velocity; float radius, weight; };
    std::array<Thing, 24> things;
    size_t count = 0;
    const auto add = [&](Vec at, Vec velocity, float radius, float weight) {
        const Vec d = at - me.at;
        if (weight <= 0 || size(d) > reach + size(velocity) * look + radius) return;
        if (count < things.size()) { things[count++] = {at, velocity, radius, weight}; return; }
        size_t far = 0;
        for (size_t i = 1; i < count; ++i) if (size(things[i].at - me.at) > size(things[far].at - me.at)) far = i;
        if (size(d) < size(things[far].at - me.at)) things[far] = {at, velocity, radius, weight};
    };
    for (int i = 0; i < static_cast<int>(w.cars.size()); ++i)
        if (i != self && !(g.contact && i == target_) && w.cars[i].in) add(w.cars[i].at, w.cars[i].velocity * mix(0.2f, 1.0f, t.intelligence), 2 * kCar, g.contact ? minds * (1 - 0.85f * t.aggression) : minds);
    for (const Obstacle &o : w.obstacles) add(o.at, o.velocity, o.radius + kCar * 0.8f, std::max(minds, t.intelligence * 0.8f));

    const Ground *ground = walls(w);
    const float target_range = g.contact && target_ != kNobody ? size(w.cars[target_].at - me.at) : size(to);
    const float forward = std::atan2(me.forward.x, me.forward.z);
    float best = want, best_cost = 1e30f;
    clear = 1e9f;
    constexpr int kWays = 16, kSteps = 7;
    for (int k = 0; k <= 2 * kWays; ++k) {
        const int step = (k + 1) / 2 * (k & 1 ? 1 : -1);
        const float a = want + step * (kPi / kWays);
        float cost = 1 - std::cos(a - want);
        cost += 0.12f * (1 - std::cos(a - forward));
        float first = 1e9f;
        // The arc it can really drive: turning as hard as the speed allows, then straight.
        const float off = std::remainder(a - forward, 2 * kPi), circle = std::max(kTurning, speed * speed / kGrip);
        Vec p = me.at;
        for (int s = 1; s <= kSteps; ++s) {
            const float travelled = speed * look * s / kSteps, turned = std::min(travelled / circle, std::fabs(off));
            const float h = forward + std::copysign(turned, off);
            const Vec from = p;
            p = p + Vec{std::sin(h), std::cos(h)} * (speed * look / kSteps);
            if (g.contact && travelled > target_range + kCar) break;    // it stops at the target
            const float nearer = 1.4f - 0.8f * s / kSteps;
            for (size_t i = 0; i < count; ++i) {
                // Closest the two come during this step, both moving.
                const Vec apart = from - (things[i].at + things[i].velocity * (look * (s - 1) / kSteps)), move = p - from - things[i].velocity * (look / kSteps);
                const float when = std::clamp(-dot(apart, move) / std::max(dot(move, move), 1e-4f), 0.0f, 1.0f);
                const float gap = size(apart + move * when) - things[i].radius;
                if (gap < 0) cost += things[i].weight * nearer * (0.4f + 0.4f * std::min(-gap, 2.0f)), first = std::min(first, travelled);
                else if (gap < 2) cost += things[i].weight * nearer * 0.15f * (1 - gap / 2);
            }
            if (ground) {
                // The nose of a car that turns sweeps wider than its middle.
                const float whole = size(p - from), free = ground->free_way(from, p, 1.4f);
                if (free < whole - 0.01f) { cost += minds_wall * (0.9f * nearer + 0.5f * (kSteps - s)); first = std::min(first, travelled - whole + free); break; }
                if (const float room = ground->room(p) - 1.4f; room < 3) cost += minds_wall * nearer * 0.12f * (1 - room / 3);
            } else if (!w.edge.empty()) {
                const float room = to_edge(w.edge, p) - kCar;
                if (room < 0) cost += minds_wall * nearer * 0.9f, first = std::min(first, travelled);
                else if (room < 4) cost += minds_wall * nearer * 0.15f * (1 - room / 4);
            }
            if (g.fence && travelled < 14 && !g.fence->holds(p, g.margin)) cost += 0.8f * nearer;
        }
        if (cost < best_cost - 1e-4f) best_cost = cost, best = a, clear = first;
    }
    return best;
}

Controls Brain::think(int self, const World &world, const Intent &intent, const Traits &raw) {
    Controls out;
    World w = world;
    // Whoever stands where the map says nobody can be must not believe it.
    if (w.ground && self >= 0 && self < static_cast<int>(w.cars.size()) && w.ground->room(w.cars[self].at) <= 0) w.ground = nullptr;
    if (self < 0 || self >= static_cast<int>(w.cars.size()) || !w.cars[self].in || intent.want == Want::Native) { started_ = false; return out.brake = 1, out; }
    const Traits t = clean(raw);
    const Car &me = w.cars[self];
    if (!known(me.at.x + me.at.z + me.velocity.x + me.velocity.z + me.forward.x + me.forward.z)) return out.brake = 1, out;
    if (!started_ || w.now < last_) { started_ = true; last_ = w.now; plan_at_ = choose_at_ = w.now; run_on_until_ = still_ = route_at_ = 0; reverse_until_ = escape_until_ = 0; }
    const float dt = std::clamp(w.now - last_, 0.0f, 0.1f);
    last_ = w.now;

    if (w.now >= plan_at_) {   // ten times a second is enough to decide
        goal_ = goal_for(self, w, intent, t);
        wanted_ = heading(self, w, t, goal_, clear_);
        plan_at_ = w.now + 0.1f;
    }
    const float speed = size(me.velocity), rolling = dot(me.velocity, me.forward);
    if (goal_.stop) {
        still_ = 0;
        out.brake = speed > 0.5f ? 1.0f : 0.3f;
        return out;
    }

    // Stuck: back off with the wheel turned, then carry on.
    if (w.now >= escape_until_) {
        still_ = speed < 1.2f ? still_ + dt : 0;
        if (still_ > 1.2f) {
            const Vec way{std::sin(wanted_), std::cos(wanted_)};
            turn_ = dot(way, right_of(me.forward)) >= 0 ? -1.0f : 1.0f;
            if (unit_random(rng_) < (walls(w) ? 0.05f : 0.2f)) turn_ = -turn_;
            reverse_until_ = w.now + (walls(w) ? 2.0f : 1.0f) + 0.6f * unit_random(rng_);
            escape_until_ = reverse_until_ + 1.0f;
            still_ = 0;
        }
    }
    if (w.now < reverse_until_ && goal_.fence && goal_.fence->holds(me.at, goal_.margin) && !goal_.fence->holds(me.at - me.forward * (2 - std::min(rolling, 0.0f) * 0.5f), goal_.margin))
        reverse_until_ = escape_until_ = w.now;
    // Backing off a wall: until the nose points where it wants to go, or there is no more room behind.
    if (const Ground *ground = walls(w); ground && w.now < reverse_until_) {
        const float free = ground->free_way(me.at, me.at - me.forward * 8, 0.8f), off = std::fabs(std::remainder(wanted_ - std::atan2(me.forward.x, me.forward.z), 2 * kPi));
        if (free < 1.5f - std::min(rolling, 0.0f) * 0.4f || (off < 0.35f && ground->free_way(me.at, me.at + me.forward * 12, 1.4f) > 9 && w.now > reverse_until_ - 0.9f)) reverse_until_ = w.now, escape_until_ = w.now + 0.6f;
    }
    if (w.now < reverse_until_) { out.reverse = true; out.gas = 0.9f; out.steer = turn_; return out; }

    if (goal_.back) {
        const Vec to = goal_.at - me.at, behind = me.forward * -1;
        if (dot(unit(to), behind) > 0.35f && size(to) < 22) {
            if (rolling > 2) return out.brake = 1, out;
            out.reverse = true;
            out.gas = rolling > -std::max(3.0f, size(to) * 0.6f) ? 0.8f : 0.0f;
            out.steer = std::clamp(-1.4f * std::atan2(dot(to, right_of(behind)), dot(to, behind)), -1.0f, 1.0f);
            still_ = 0;
            return out;
        }
    }

    const Vec way{std::sin(wanted_), std::cos(wanted_)};
    const float lateral = dot(way, right_of(me.forward)), ahead = dot(way, me.forward), angle = std::atan2(lateral, ahead);
    out.steer = std::clamp(angle * 1.4f, -1.0f, 1.0f);
    if (std::fabs(lateral) < 0.02f && ahead < 0) out.steer = side_;

    // The last metres to a target: the very curve that meets it, every frame, unless something solid is in between.
    bool striking = false;
    if (goal_.contact && usable(w, target_)) {
        const Car &c = w.cars[target_];
        const float range = size(c.at - me.at);
        const Vec to = c.at + c.velocity * std::min(range / std::max(speed, 8.0f), mix(0.15f, 0.8f, t.intelligence)) - me.at;
        striking = range < 20 && dot(to, me.forward) > 0 && (!walls(w) || w.ground->straight(me.at, c.at, 0.8f));
        for (const Obstacle &o : w.obstacles) {
            const Vec d = o.at - me.at;
            const float along = dot(d, unit(to));
            striking &= !(along > 0 && along < size(to) && size(d - unit(to) * along) < o.radius + kCar * 0.6f);
        }
        if (striking) {
            const float side = dot(to, right_of(me.forward)), circle = dot(to, to) / (2 * std::max(std::fabs(side), 0.05f));
            out.steer = std::clamp(std::copysign(std::max(kTurning, speed * speed / kGrip) / circle, side) * 1.15f, -1.0f, 1.0f);
        }
    }

    // As fast as the turn, the way ahead and the character allow.
    float allowed = goal_.speed;
    const float turning = mix(7, 11, t.risk_taking);
    if (!striking) allowed = std::min(allowed, ahead > 0.92f ? 60.0f : ahead > 0.6f ? turning * 1.8f : turning);
    if (clear_ < 1e8f && !striking) allowed = std::min(allowed, std::max(4.0f, clear_ * mix(1.0f, 2.5f, t.risk_taking)));
    if (goal_.hurry) allowed = std::max(allowed, 11.0f);
    // It has to be able to stop before the wall its curve ends at.
    if (const Ground *ground = walls(w); ground && !striking) {
        const float forward = std::atan2(me.forward.x, me.forward.z), off = std::remainder(wanted_ - forward, 2 * kPi), circle = std::max(kTurning, speed * speed / kGrip), far = 3 + speed * speed / 14;
        Vec p = me.at;
        float free = 0;
        for (int s = 1; s <= 10; ++s) {
            const float h = forward + std::copysign(std::min(far * s / 10 / circle, std::fabs(off)), off);
            const Vec next = p + Vec{std::sin(h), std::cos(h)} * (far / 10);
            const float part = ground->free_way(p, next, 0.5f);
            free += part;
            if (part < far / 10 - 0.01f) { allowed = std::min(allowed, std::max(std::sqrt(2 * mix(8, 11, t.risk_taking) * std::max(free - 1.5f, 0.0f)), 5.0f)); break; }
            p = next;
        }
    }
    if (rolling < allowed) out.gas = std::clamp((allowed - rolling) * 0.35f, rolling < 2.5f ? 0.8f : 0.25f, 1.0f);   // out of mud and up a slope it takes all of it
    else if (rolling > allowed + 1.5f) out.brake = std::clamp((rolling - allowed) * 0.12f, 0.15f, 1.0f);
    if (!striking && ahead < 0.1f && speed > 9) out.handbrake = 0.35f;

    // Inside a fence it must always be able to stop before the line; nose to the line, it backs round.
    if (goal_.fence && goal_.margin < 0 && !goal_.fence->holds(me.at, goal_.margin * 0.5f) && dot(goal_.fence->at - me.at, me.forward) < 0) out.gas = 0, out.brake = std::max(out.brake, rolling > 8 ? 0.8f : 0.0f);
    if (goal_.fence && goal_.fence->holds(me.at, goal_.margin)) {
        const auto room = [&](float sign) {
            float m = 0;
            while (m < 40 && goal_.fence->holds(me.at + me.forward * (sign * (m + 1)), goal_.margin)) m += 1;
            return m;
        };
        const float most = std::sqrt(2 * 9.0f * room(1)) + 1;
        if (rolling > most) out.gas = 0, out.brake = 1;
        else out.gas = std::min(out.gas, std::clamp((most - rolling) * 0.35f, 0.0f, 1.0f));
        if (most < 7 && ahead < 0.8f && rolling < 3 && room(-1) > 2) {
            out = {.steer = lateral >= 0 ? -1.0f : 1.0f, .gas = rolling > -4 ? 0.7f : 0.0f, .reverse = true};
            still_ = 0;
        }
    }

    // Fire along a clear line at where the target will be.
    if (intent.weapons && goal_.contact && usable(w, target_) && w.cars[target_].targetable) {
        const Car &c = w.cars[target_];
        const float range = size(c.at - me.at), flight = range / (28 + speed);
        const Vec aim = c.at + c.velocity * flight - me.at;
        out.fire = range > 11 + speed * 0.15f && range < 85 && dot(unit(aim), me.forward) > 0.97f && std::fabs(dot(aim, right_of(me.forward))) < 2.0f;
    }
    return out;
}

Dodge dodge(int self, const World &w, float steer, const Traits &raw) {
    if (self < 0 || self >= static_cast<int>(w.cars.size()) || !w.cars[self].in || !known(steer)) return {steer, 0};
    const Traits t = clean(raw);
    const Car &me = w.cars[self];
    const float speed = size(me.velocity);
    if (speed < 5 || dot(me.velocity, me.forward) < 0) return {steer, 0};
    const float look = mix(0.4f, 1.7f, t.intelligence), reach = speed * look + 6;
    struct Thing { Vec at, velocity; float radius; };
    std::array<Thing, 16> things;
    size_t count = 0;
    const auto add = [&](Vec at, Vec velocity, float radius) {
        const Vec d = at - me.at;
        if (count < things.size() && dot(d, me.forward) > 0 && size(d) < reach + radius) things[count++] = {at, velocity, radius};
    };
    for (const Obstacle &o : w.obstacles) add(o.at, o.velocity, o.radius + kCar * 0.55f);
    for (int i = 0; i < static_cast<int>(w.cars.size()); ++i) {
        const Car &c = w.cars[i];
        // Racing side by side is not a hazard; a car that stands, or comes the other way, is.
        if (i != self && c.in && dot(me.velocity - c.velocity, unit(me.velocity)) > std::max(6.0f, speed * 0.4f)) add(c.at, c.velocity, kCar);
    }
    if (!count) return {steer, 0};
    const Ground *ground = w.ground && w.ground->ready() && w.ground->room(me.at) > 0 ? w.ground : nullptr;
    const float tight = std::max(kTurning, speed * speed / kGrip), forward = std::atan2(me.forward.x, me.forward.z);
    constexpr int kSteps = 8;
    Dodge best{steer, 0};
    float least = 1e30f, first = 1e9f;
    for (int k = 0; k <= 16; ++k) {
        const float turn = std::clamp(steer + (k + 1) / 2 * (k & 1 ? 0.125f : -0.125f), -1.0f, 1.0f);
        float cost = std::fabs(turn - steer) * 0.6f, hits = 1e9f;
        Vec p = me.at;
        for (int s = 1; s <= kSteps; ++s) {
            const float part = speed * look / kSteps;
            // Hold the wheel for the first half and straighten it again after.
            const float h = forward + turn * std::min(static_cast<float>(s), kSteps * 0.5f) * part / tight;
            const Vec from = p;
            p = p + Vec{std::sin(h), std::cos(h)} * part;
            for (size_t i = 0; i < count; ++i) {
                const Vec apart = from - (things[i].at + things[i].velocity * (look * (s - 1) / kSteps)), move = p - from - things[i].velocity * (look / kSteps);
                const float when = std::clamp(-dot(apart, move) / std::max(dot(move, move), 1e-4f), 0.0f, 1.0f), gap = size(apart + move * when) - things[i].radius;
                if (gap < 0) cost += 0.5f + std::min(-gap, 2.0f) * 0.5f, hits = std::min(hits, part * s);
                else if (gap < 0.8f) cost += 0.1f * (1 - gap / 0.8f);
            }
            if (ground && ground->free_way(from, p, 1.0f) < part - 0.01f) { cost += 1.2f; hits = std::min(hits, part * s); break; }
        }
        if (cost < least - 1e-4f) least = cost, best.steer = turn, first = hits;
        if (!k && hits > 1e8f) return {steer, 0};      // nothing in the way
    }
    if (first < speed * 1.1f) best.brake = std::clamp(1.2f - first / (speed * 1.1f), 0.2f, 1.0f) * mix(1.0f, 0.4f, t.risk_taking);
    return best;
}

}  // namespace ai
