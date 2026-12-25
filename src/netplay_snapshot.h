#pragma once
// Race snapshots: a fixed 32-byte car record and the per-player send schedule.
// A record is encoded once per tick and copied to every player that needs it.
// GRID and IMPACT_STATE keep the full-precision put_car() record (netplay_wire.h).
#include "netplay_car.h"
#include "netplay_wire.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
namespace netplay::snapshot {
constexpr size_t kCarBytes = 32;
constexpr uint32_t kMaxAge = 63;            // ticks a record may lag its packet's tick
constexpr size_t kHostHeaderBytes = 9;      // event u32, tick u32, count u8
constexpr size_t kMaxCars = (kMaxDatagramBytes - kOuterHeaderBytes - kHostHeaderBytes) / kCarBytes;
using Record = std::array<uint8_t, kCarBytes>;

namespace detail {
struct Bits {
    uint8_t *p; unsigned at = 0;
    void put(uint32_t v, unsigned n) { for (unsigned i = n; i--; ++at) if (v >> i & 1u) p[at >> 3] |= uint8_t(0x80u >> (at & 7)); }
    uint32_t get(unsigned n) { uint32_t v = 0; for (; n--; ++at) v = v << 1 | (p[at >> 3] >> (7 - (at & 7)) & 1u); return v; }
};
inline void put_signed(Bits &b, float v, float scale, unsigned n) {
    const float top = float((1 << (n - 1)) - 1);
    b.put(uint32_t(int32_t(std::lround(std::clamp(v * scale, -top, top)))) & ((1u << n) - 1), n);
}
inline float get_signed(Bits &b, float scale, unsigned n) {
    return float(int32_t(b.get(n) << (32 - n)) >> (32 - n)) / scale;
}
}  // namespace detail

constexpr int32_t kAutomatic = -10;   // the gear of a car that changes gear by itself: every driver but one on manual

inline Record encode(uint8_t slot, uint32_t age, const netplay_car::State &s) {
    using namespace detail;
    Record out{};
    Bits b{out.data()};
    b.put(slot, 7); b.put(std::min(age, kMaxAge), 6);
    for (int i = 9; i < 12; ++i) put_signed(b, s.pose[i], 512.f, 24);   // 2 mm, +-16 km
    for (float v : s.vel) put_signed(b, v, 64.f, 16);
    for (float v : s.ang) put_signed(b, v, 32.f, 11);
    float q[4]; netplay_car::matrix_to_quat(s.pose, q);
    unsigned big = 0;
    for (unsigned i = 1; i < 4; ++i) if (std::fabs(q[i]) > std::fabs(q[big])) big = i;
    b.put(big, 2);
    for (unsigned i = 0; i < 4; ++i) if (i != big) put_signed(b, q[big] < 0 ? -q[i] : q[i], 2047.f * 1.41421356f, 12);
    put_signed(b, s.steer, 255.f, 9); put_signed(b, s.gas, 63.f, 7); put_signed(b, s.brake, 63.f, 7);
    b.put(s.handbrake > .5f, 1); b.put(uint32_t(std::clamp(s.gear, -8, 7)) & 15u, 4);
    b.put(s.warp_gen, 8);
    // Round down: a car just short of a wreck must not arrive wrecked.
    b.put(uint32_t(std::clamp(s.damage, 0.f, 4.f) * 1023.f), 12); b.put(std::min(s.damage_stage, 15u), 4);
    return out;
}
inline bool decode(const uint8_t *data, uint8_t &slot, uint32_t &age, netplay_car::State &s) {
    using namespace detail;
    Record in; std::memcpy(in.data(), data, in.size());
    Bits b{in.data()};
    slot = uint8_t(b.get(7)); age = b.get(6);
    for (int i = 9; i < 12; ++i) s.pose[i] = get_signed(b, 512.f, 24);
    for (float &v : s.vel) v = get_signed(b, 64.f, 16);
    for (float &v : s.ang) v = get_signed(b, 32.f, 11);
    float q[4]; const unsigned big = b.get(2); float sum = 0;
    for (unsigned i = 0; i < 4; ++i) if (i != big) { q[i] = get_signed(b, 2047.f * 1.41421356f, 12); sum += q[i] * q[i]; }
    q[big] = std::sqrt(std::max(0.f, 1.f - sum));
    netplay_car::quat_to_matrix(q, s.pose);
    s.steer = get_signed(b, 255.f, 9); s.gas = get_signed(b, 63.f, 7); s.brake = get_signed(b, 63.f, 7);
    s.handbrake = b.get(1) ? 1.f : 0.f; s.gear = int32_t(b.get(4) << 28) >> 28;
    if (s.gear == -8) s.gear = kAutomatic;   // it left as the lowest number four bits hold; as a real gear it reads past the ratios and the car explodes
    s.warp_gen = uint8_t(b.get(8)); s.damage = float(b.get(12)) / 1023.f; s.damage_stage = b.get(4);
    return s.damage <= 4.f && s.damage_stage <= 12 && netplay_car::valid_state(s);
}

// Which cars one player is sent this tick. Close cars go first and most often; every car
// keeps gaining priority until it is sent, so none is starved when the budget is short.
class Schedule {
public:
    static constexpr float kNear = 35.f, kMid = 120.f, kFar = 300.f;   // metres
    // Cars per player per tick that keep the host's whole upload near 12 Mbit/s,
    // and never below ten (20 Mbit/s with 127 guests).
    static size_t budget(size_t players) {
        return std::clamp<size_t>(25000 / std::max<size_t>(players, 1) / kCarBytes, 10, kMaxCars);
    }
    static float rate(float distance_squared, size_t players) {
        if (distance_squared < kNear * kNear) return players <= 16 ? 1.f : .5f;
        if (distance_squared < kMid * kMid) return .5f;
        return distance_squared < kFar * kFar ? .25f : .125f;
    }
    void reset() { due_.fill(0); }
    void add(uint8_t slot, float rate) { due_[slot] = due_[slot] == 0 ? rate * (1 + slot % 4) * .25f + 1e-4f : due_[slot] + rate; }
    template <class Send> size_t send(size_t cars, size_t budget, Send &&send) {
        std::array<uint8_t, kMaxSlotBits> order; size_t n = 0;
        for (size_t i = 0; i < std::min(cars, due_.size()); ++i) if (due_[i] >= 1.f) order[n++] = uint8_t(i);
        budget = std::min(budget, n);
        std::partial_sort(order.begin(), order.begin() + budget, order.begin() + n,
                          [&](uint8_t a, uint8_t b) { return due_[a] != due_[b] ? due_[a] > due_[b] : a < b; });
        for (size_t i = 0; i < budget; ++i) { due_[order[i]] = 1e-4f; send(order[i]); }
        return budget;
    }
private:
    std::array<float, kMaxSlotBits> due_{};
};
}  // namespace netplay::snapshot
