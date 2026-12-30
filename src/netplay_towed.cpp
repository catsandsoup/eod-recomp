#include "netplay_towed.h"

#include "battle_layout.h"
#include "../runtime/core/memory.h"
#include "netplay_car.h"
#include "netplay_hooks.h"
#include "netplay_wire.h"

#include <algorithm>
#include <cmath>

namespace netplay_towed {
namespace {
constexpr uint32_t kPartner = 0x1C5C, kStretched = 0x1C60, kLoose = 0x1C64, kTrailerType = 0x56;
constexpr int kSpread = 12;         // steps over which a difference closes
bool g_allowed = false;

void call(uint32_t function, uint32_t car) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = car; g_ee.r[31].ud[0] = 0;
    ee_call(function);
    g_ee = saved;
}
// Rows are right, up, forward: v seen from the pose, and back.
void to_local(const float pose[12], const float v[3], float out[3]) {
    for (int r = 0; r < 3; ++r) out[r] = v[0] * pose[3 * r] + v[1] * pose[3 * r + 1] + v[2] * pose[3 * r + 2];
}
void to_world(const float pose[12], const float v[3], float out[3]) {
    for (int k = 0; k < 3; ++k) out[k] = v[0] * pose[k] + v[1] * pose[3 + k] + v[2] * pose[6 + k];
}
}  // namespace

uint32_t towed_by(uint32_t car) {
    const uint32_t entities = std::min(ee_r32(0x3CE548), battle_layout::kMaxCars * 2);
    for (uint32_t i = 0; car && i < entities; ++i) {
        const uint32_t entity = ee_r32(battle_layout::kCarObjList + 4 * i);
        if (entity && !(entity & 3) && entity < EE_RAM_SIZE - 0x1C6C && ee_r32(entity + netplay_car::kType) == kTrailerType &&
            ee_r32(entity + kPartner) == car) return entity;
    }
    return 0;
}

bool read(const Link &link, Row &row) {
    netplay_car::State tow, towed;
    const uint32_t car = netplay_car::car_of_slot(link.slot);
    if (!car || !link.car || !netplay_car::read(car, tow) || !netplay_car::read(link.car, towed)) return false;
    row.slot = static_cast<uint8_t>(link.slot);
    row.stage = static_cast<uint8_t>(std::min(towed.damage_stage, 12u));
    row.damage = towed.damage;
    row.loose = ee_r32(link.car + kLoose) != 0;
    std::copy(towed.pose, towed.pose + 12, row.pose);
    std::copy(towed.vel, towed.vel + 3, row.vel);
    if (row.loose) return true;
    float off[3], speed[3];
    for (int k = 0; k < 3; ++k) { off[k] = towed.pose[9 + k] - tow.pose[9 + k]; speed[k] = towed.vel[k] - tow.vel[k]; }
    for (int r = 0; r < 3; ++r) to_local(tow.pose, towed.pose + 3 * r, row.pose + 3 * r);
    to_local(tow.pose, off, row.pose + 9);
    to_local(tow.pose, speed, row.vel);
    return true;
}

void put(netplay::Writer &w, const Row &row) {
    float q[4];
    netplay_car::matrix_to_quat(row.pose, q);
    w.u8(row.slot); w.u8(row.stage | (row.loose ? 0x80u : 0u)); w.u16(static_cast<uint32_t>(std::clamp(row.damage, 0.f, 4.f) * 16000.f));
    const float metre = row.loose ? 24.f : 400.f;
    for (int k = 0; k < 3; ++k) w.i16(row.pose[9 + k], metre);
    for (float v : q) w.i16(v, 32000.f);
    for (float v : row.vel) w.i16(v, 200.f);
}

bool get(netplay::Reader &r, Row &row) {
    row.slot = static_cast<uint8_t>(r.u8());
    const uint32_t flags = r.u8();
    row.stage = flags & 0x7F; row.loose = flags & 0x80;
    row.damage = float(r.u16()) / 16000.f;
    const float metre = row.loose ? 24.f : 400.f;
    for (int k = 0; k < 3; ++k) row.pose[9 + k] = r.i16(metre);
    float q[4], length = 0;
    for (float &v : q) { v = r.i16(32000.f); length += v * v; }
    for (float &v : row.vel) v = r.i16(200.f);
    if (!r.ok || row.stage > 12 || length < .8f || length > 1.2f) return false;
    for (float &v : q) v /= std::sqrt(length);
    netplay_car::quat_to_matrix(q, row.pose);
    return true;
}

void put(netplay::Writer &w, const Pedals &p) {
    w.i16(std::clamp(p.steer, -1.f, 1.f), 32000.f);
    for (float v : {p.gas, p.brake, p.handbrake}) w.u8(static_cast<uint32_t>(std::clamp(v, 0.f, 1.f) * 255.f));
    w.u8(p.reverse);
}
bool get(netplay::Reader &r, Pedals &p) {
    p.steer = std::clamp(r.i16(32000.f), -1.f, 1.f);
    for (float *v : {&p.gas, &p.brake, &p.handbrake}) *v = float(r.u8()) / 255.f;
    const uint32_t reverse = r.u8();
    p.reverse = reverse;
    return r.ok && reverse <= 1;
}

bool may_break(uint32_t) {
    return g_allowed || !netplay_hooks::event_active || !netplay_hooks::event_active() || !netplay_hooks::is_host || netplay_hooks::is_host();
}

void Follower::hear(uint32_t tick, const Row &row) {
    Entry &e = rows_[row.slot];
    if (e.tick && tick <= e.tick) return;
    e.row = row; e.tick = tick; e.fresh = true;
}

void Follower::step(const Link &link, bool place, bool condition) {
    const auto it = rows_.find(static_cast<uint8_t>(link.slot));
    if (it == rows_.end()) return;
    Entry &e = it->second;
    const uint32_t car = netplay_car::car_of_slot(link.slot);
    netplay_car::State tow, now;
    if (!car || !netplay_car::read(car, tow) || !netplay_car::read(link.car, now)) return;
    if (condition) {
        const bool loose = ee_r32(link.car + kLoose) != 0;
        if (e.row.loose && !loose) { g_allowed = true; call(0x001DB360, link.car); g_allowed = false; }
        if (!e.row.loose && loose) { ee_w32(link.car + kLoose, 0); ee_w32(link.car + kStretched, 0); }
        now.damage = e.row.damage; now.damage_stage = e.row.stage;
        netplay_car::write_condition(link.car, now);
    }
    if (!place) { e.fresh = false; return; }
    netplay_car::State want = now;
    if (e.row.loose) {
        std::copy(e.row.pose, e.row.pose + 12, want.pose);
        std::copy(e.row.vel, e.row.vel + 3, want.vel);
    } else {
        float off[3], speed[3];
        for (int r = 0; r < 3; ++r) to_world(tow.pose, e.row.pose + 3 * r, want.pose + 3 * r);
        to_world(tow.pose, e.row.pose + 9, off);
        to_world(tow.pose, e.row.vel, speed);
        for (int k = 0; k < 3; ++k) { want.pose[9 + k] = tow.pose[9 + k] + off[k]; want.vel[k] = tow.vel[k] + speed[k]; }
    }
    float away = 0;
    for (int k = 0; k < 3; ++k) { const float d = want.pose[9 + k] - now.pose[9 + k]; away += d * d; }
    if (e.fresh || !e.row.loose) if (away > 25.f) {   // left behind, or its car was put back on the track
        e.fresh = false; e.left = 0;
        if (!e.row.loose) std::copy(tow.ang, tow.ang + 3, want.ang);
        netplay_car::write(link.car, want);
        return;
    }
    const float share = e.row.loose ? .5f : .35f;
    if (e.fresh) {
        e.fresh = false; e.left = kSpread;
        for (int k = 0; k < 3; ++k) {
            e.move[k] = (want.pose[9 + k] - now.pose[9 + k]) * share / kSpread;
            e.speed[k] = (want.vel[k] - now.vel[k]) * share / kSpread;
        }
    }
    if (e.left <= 0) return;
    --e.left;
    netplay_car::State next = netplay_car::lerp(now, want, share / kSpread);   // its turn; the rest is set here
    for (int k = 0; k < 3; ++k) { next.pose[9 + k] = now.pose[9 + k] + e.move[k]; next.vel[k] = now.vel[k] + e.speed[k]; next.ang[k] = now.ang[k]; }
    netplay_car::write(link.car, next);
}
}  // namespace netplay_towed
