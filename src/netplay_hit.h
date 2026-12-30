#pragma once
// A crash between a guest's car and another one. Every game shows the other cars a little differently, so a near miss in
// one is a hit in another. One rule: a hit that any player drove counts, and the host works it out once. It nearly always
// meets the same crash by itself within a few steps; a guest tells it about his own hits all the same, and one the host
// did not meet it gives to both cars there. Its answer goes to their drivers like that of any other crash.
#include "netplay_wire.h"
#include <cmath>
#include <cstdint>
#include <vector>
namespace netplay::hit {
constexpr uint32_t kTellSteps = 14;    // a claim is repeated this long: longer than a hiccup of 200 ms
constexpr uint32_t kGrowSteps = 3;     // a crash lasts some steps: its hardest one within these is told
constexpr uint32_t kPairSteps = 30;    // the same two cars: one crash
constexpr uint32_t kWaitSteps = 5;     // the host gives its own world this long to meet the crash
constexpr uint32_t kSameSteps = 40;    // two games see one crash this far apart at most
constexpr float kHard = 1000.f;        // about .7 m/s for one car; each game works out softer touches by itself
constexpr float kReach = 12.f;         // metres; no hit between cars further apart than this on the host
struct Claim {
    uint32_t tick = 0, own_tick = 0;   // of the crash; of `own`
    uint8_t slot = 0, partner = 0;
    netplay_car::State own;            // the teller's car after it
    float own_impulse[3] = {}, partner_impulse[3] = {}, point[3] = {};   // point: from the teller's car
    float speed[3] = {}, spin[3] = {}; // what it added to the partner
    float strength = 0;                // not sent
};
inline float length(const float v[3]) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
inline void put(Writer &w, const Claim &c) {
    w.u32(c.tick); w.u8(c.partner);
    put_car(w, c.slot, c.own_tick, c.own);
    for (const auto *v : {c.own_impulse, c.partner_impulse, c.point, c.speed, c.spin}) for (int i = 0; i < 3; ++i) w.f32(v[i]);
}
inline bool get(Reader &r, Claim &c) {
    c.tick = r.u32(); c.partner = uint8_t(r.u8());
    if (!get_car(r, c.slot, c.own_tick, c.own)) return false;
    for (auto *v : {c.own_impulse, c.partner_impulse, c.point, c.speed, c.spin}) for (int i = 0; i < 3; ++i) { v[i] = r.f32(); if (!std::isfinite(v[i])) return false; }
    return r.ok && r.p == r.e && c.slot != c.partner && c.own_tick >= c.tick && c.own_tick - c.tick <= kTellSteps + 1 &&
           length(c.own_impulse) < 1e5f && length(c.partner_impulse) < 1e5f && length(c.point) < kReach && length(c.speed) < 45.f && length(c.spin) < 20.f;
}
// What the host was told and has not judged yet, for one guest.
class Desk {
public:
    void met(uint8_t partner, uint32_t tick) { note(met_, partner, tick); }
    void told(const Claim &c, uint32_t now) {
        for (const auto &j : judged_) if (j.partner == c.partner && c.tick <= j.tick) return;
        for (auto &w : waiting_) if (w.claim.partner == c.partner && w.claim.tick == c.tick) { w.claim = c; return; }
        if (waiting_.size() < 8) waiting_.push_back({c, now});
    }
    // Calls apply(claim) for each crash this computer had time to meet and did not.
    template <class Apply> void judge(uint32_t now, Apply &&apply) {
        for (size_t i = 0; i < waiting_.size();) {
            const auto w = waiting_[i];
            bool seen = false;
            for (const auto &m : met_) seen |= m.partner == w.claim.partner && m.tick + kSameSteps >= w.claim.tick && m.tick <= w.claim.tick + kSameSteps;
            if (!seen && now < w.since + kWaitSteps) { ++i; continue; }
            waiting_.erase(waiting_.begin() + long(i));
            note(judged_, w.claim.partner, w.claim.tick);
            if (!seen) apply(w.claim);
        }
    }
private:
    struct Mark { uint8_t partner; uint32_t tick; };
    struct Waiting { Claim claim; uint32_t since; };
    static void note(std::vector<Mark> &list, uint8_t partner, uint32_t tick) {
        for (auto &m : list) if (m.partner == partner) { m.tick = tick; return; }
        list.push_back({partner, tick});
    }
    std::vector<Mark> met_, judged_;
    std::vector<Waiting> waiting_;
};
}  // namespace netplay::hit
