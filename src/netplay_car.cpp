#include "netplay_car.h"
#include "mutator_hooks.h"
#include "../runtime/core/memory.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace netplay_car {
namespace {
bool valid(uint32_t a, uint32_t n) { return a && !(a & 3) && a <= EE_RAM_SIZE - n; }
float rf(uint32_t a) { uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; }
void wf(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); ee_w32(a, u); }
}  // namespace

uint32_t slot_count() { uint32_t n = ee_r32(0x48522C); return n > battle_layout::kMaxCars ? 0 : n; }
uint32_t car_of_slot(uint32_t slot) {
    if (slot >= slot_count()) return 0;
    uint32_t c = ee_r32(kParticipantTable + 4 * slot);
    return valid(c, 0x1C34) ? c : 0;
}
bool is_human(uint32_t car) { return valid(car, 0x1C34) && ee_r32(car + kType) == 0x50; }

uint32_t attached_trailer(uint32_t tow_car) {
    const uint32_t entities = ee_r32(0x3CE548);
    if (!valid(tow_car, 0x1C34) || entities > battle_layout::kMaxCars * 2) return 0;
    uint32_t found = 0;
    for (uint32_t i = 0; i < entities; ++i) {
        const uint32_t entity = ee_r32(battle_layout::kCarObjList + 4 * i);
        // The native TRLR entity stores its tow-car pointer at +0x1C18.
        if (valid(entity, 0x1C34) && ee_r32(entity + kType) == 0x56 &&
            ee_r32(entity + 0x1C18) == tow_car) {
            if (found) return 0;
            found = entity;
        }
    }
    return found;
}

uint32_t body_of(uint32_t car) {
    if (!valid(car, 0x1C34)) return 0;
    // CarBase constructor 185390 allocates a body (1DD2F8), then appends
    // the car to 3CE4F8. Bodies are contiguous 0xB0-byte records, NOT a
    // pointer table. The old address scan could find only body zero.
    const uint32_t count = ee_r32(0x3CE548), body_count = ee_r32(0x494D28);
    const uint32_t base = ee_r32(0x494D30);
    if (!count || count > battle_layout::kMaxCars * 2 || body_count != count || !valid(base, count * 0xB0)) return 0;
    for (uint32_t i = 0; i < count; ++i)
        if (ee_r32(battle_layout::kCarObjList + 4 * i) == car) return base + i * 0xB0;
    return 0;
}
uint32_t human_controller_of(uint32_t car) {
    if (!is_human(car)) return 0;
    const uint32_t driver = ee_r32(car + 0x1C1C);
    if (!valid(driver, 0x38) || ee_r32(driver) != 0x3FA4B0) return 0;
    const uint32_t human = ee_r32(driver + 0x10);
    if (!valid(human, 0x44) || ee_r32(human) != 0x3FA450 || ee_r32(human + 0x38) != car) return 0;
    const uint32_t input = ee_r32(human + 0x3C);
    return valid(input, 0x38) && ee_r32(input + 0x34) == 0 ? human : 0;
}
bool valid_state(const State &s) {
    for (int i = 0; i < 12; ++i)
        if (!std::isfinite(s.pose[i]) || std::fabs(s.pose[i]) > (i < 9 ? 1.01f : 100000.f)) return false;
    for (int i = 0; i < 3; ++i)
        if (!std::isfinite(s.vel[i]) || std::fabs(s.vel[i]) > 10000.f ||
            !std::isfinite(s.ang[i]) || std::fabs(s.ang[i]) > 10000.f) return false;
    return std::isfinite(s.steer) && std::isfinite(s.gas) && std::isfinite(s.brake) &&
           std::isfinite(s.handbrake) && std::isfinite(s.damage);
}
bool read(uint32_t car, State &s) {
    if (!valid(car, 0x1C34)) return false;
    for (int i = 0; i < 12; ++i) s.pose[i] = rf(car + kPose + 4 * i);
    for (int i = 0; i < 3; ++i) { s.vel[i] = rf(car + kVel + 4 * i); s.ang[i] = rf(car + kAngVel + 4 * i); }
    s.steer = rf(car + kSteer); s.gas = rf(car + kGas); s.brake = rf(car + kBrake); s.handbrake = rf(car + kHandbrake);
    s.gear = (int32_t)ee_r32(car + kGear); s.damage = rf(car + kDamage);
    s.damage_stage = ee_r32(car + 0x1BE8);
    s.warp_gen = mutator_hooks::warp_gen_for_car(car);
    return valid_state(s);
}
void matrix_to_quat(const float m[9], float q[4]) {
    float w = std::sqrt(std::fmax(0.f, 1.f + m[0] + m[4] + m[8])) * 0.5f, x, y, z;
    if (w > 0.2f) { float k = 0.25f / w; x = (m[7] - m[5]) * k; y = (m[2] - m[6]) * k; z = (m[3] - m[1]) * k; }
    else if (m[0] >= m[4] && m[0] >= m[8]) { float t = 2.f * std::sqrt(std::fmax(1e-6f, 1.f + m[0] - m[4] - m[8])); x = 0.25f * t; y = (m[1] + m[3]) / t; z = (m[2] + m[6]) / t; w = (m[7] - m[5]) / t; }
    else if (m[4] >= m[8]) { float t = 2.f * std::sqrt(std::fmax(1e-6f, 1.f + m[4] - m[0] - m[8])); y = 0.25f * t; x = (m[1] + m[3]) / t; z = (m[5] + m[7]) / t; w = (m[2] - m[6]) / t; }
    else { float t = 2.f * std::sqrt(std::fmax(1e-6f, 1.f + m[8] - m[0] - m[4])); z = 0.25f * t; x = (m[2] + m[6]) / t; y = (m[5] + m[7]) / t; w = (m[3] - m[1]) / t; }
    q[0] = x; q[1] = y; q[2] = z; q[3] = w;
}
void quat_to_matrix(const float q[4], float m[9]) {
    float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    float x = q[0], y = q[1], z = q[2], w = q[3];
    if (n > 1e-6f) { x /= n; y /= n; z /= n; w /= n; } else { x = y = z = 0; w = 1; }
    m[0] = 1 - 2 * (y * y + z * z); m[1] = 2 * (x * y - z * w); m[2] = 2 * (x * z + y * w);
    m[3] = 2 * (x * y + z * w); m[4] = 1 - 2 * (x * x + z * z); m[5] = 2 * (y * z - x * w);
    m[6] = 2 * (x * z - y * w); m[7] = 2 * (y * z + x * w); m[8] = 1 - 2 * (x * x + y * y);
}
// The turn from one pose to another, and a pose turned by it: a small rotation vector in world space. The game's angular
// velocity is one per second. matrix_to_quat reads the rows as columns, so its quaternion is that of the opposite
// rotation: a turn goes in on the right and negated. The other way round, cars drove bends sideways.
static void turn_between(const float from_pose[9], const float to_pose[9], float turn[3]) {
    float a[4], b[4]; matrix_to_quat(from_pose, a); matrix_to_quat(to_pose, b);
    const float s = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3] < 0 ? -2.f : 2.f;
    turn[0] = s * (b[3] * a[0] - b[0] * a[3] - b[1] * a[2] + b[2] * a[1]);
    turn[1] = s * (b[3] * a[1] - b[1] * a[3] - b[2] * a[0] + b[0] * a[2]);
    turn[2] = s * (b[3] * a[2] - b[2] * a[3] - b[0] * a[1] + b[1] * a[0]);
}
static void turn_by(float pose[9], const float turn[3]) {
    float q[4]; matrix_to_quat(pose, q);
    const float x = -.5f * turn[0], y = -.5f * turn[1], z = -.5f * turn[2];
    const float r[4] = {q[0] + q[3] * x + q[1] * z - q[2] * y, q[1] + q[3] * y + q[2] * x - q[0] * z,
                        q[2] + q[3] * z + q[0] * y - q[1] * x, q[3] - q[0] * x - q[1] * y - q[2] * z};
    quat_to_matrix(r, pose);
}
static void write_body(uint32_t B, const State &s) {
    for (int i = 0; i < 3; ++i) wf(B + 4 * i, s.pose[9 + i]);
    for (int r = 0; r < 3; ++r) for (int i = 0; i < 3; ++i) wf(B + 0x10 + 0x10 * r + 4 * i, s.pose[3 * r + i]);
    float q[4]; matrix_to_quat(s.pose, q);
    for (int i = 0; i < 4; ++i) wf(B + 0x40 + 4 * i, q[i]);
    for (int i = 0; i < 3; ++i) { wf(B + 0x50 + 4 * i, s.vel[i]); wf(B + 0x60 + 4 * i, s.ang[i]); }
}
void write_controls(uint32_t car, const State &s) {
    if (!valid(car, 0x1C34)) return;
    wf(car + kSteer, s.steer); wf(car + kGas, s.gas); wf(car + kBrake, s.brake); wf(car + kHandbrake, s.handbrake);
    ee_w32(car + kGear, (uint32_t)s.gear);
}

void release_controls(uint32_t car) {
    if (!valid(car, 0x1C34)) return;
    State neutral;
    neutral.gear = static_cast<int32_t>(ee_r32(car + kGear));
    write_controls(car, neutral);
}

void write_condition(uint32_t car, const State &s) {
    if (!valid(car, 0x1C34) || !std::isfinite(s.damage) || s.damage < 0 || s.damage > 4 || s.damage_stage > 12) return;
    wf(car + kDamage, s.damage);
    ee_w32(car + 0x1BE8, s.damage_stage);
}

void write(uint32_t car, const State &s) {
    if (!valid(car, 0x1C34) || !valid_state(s)) return;
    // Resolve against the current world on every write. Native car addresses are
    // reused after a rematch; a process-lifetime car -> body cache can therefore
    // write the previous world's unrelated allocation.
    const uint32_t B = body_of(car);
    if (B) write_body(B, s);
    for (int i = 0; i < 12; ++i) wf(car + kPose + 4 * i, s.pose[i]);
    for (int i = 0; i < 3; ++i) { wf(car + kVel + 4 * i, s.vel[i]); wf(car + kAngVel + 4 * i, s.ang[i]); }
    write_controls(car, s);
}

void lift_wheels(uint32_t B) {
    if (!B) return;
    for (uint32_t off : {0x90u, 0xA0u}) for (uint32_t i = 0; i < 3; ++i) wf(B + off + 4 * i, 0.f);   // force, torque
    const uint32_t wheels = ee_r32(0x494D34) + (B - ee_r32(0x494D30)) / 0xB0 * 0x1F0;                // WheelSet, vehicle_dynamics.cpp
    if (!valid(wheels, 0x1F0)) return;
    for (uint32_t i = 0; i < 4; ++i) {
        for (uint32_t off : {0x00u, 0x20u, 0x30u, 0x90u, 0xA0u, 0xB0u, 0xC0u}) wf(wheels + off + 4 * i, 0.f);   // travel, its rate, spin, slip
        for (uint32_t axis = 0; axis < 3; ++axis) {
            wf(wheels + 0x110 + 0x10 * i + 4 * axis, axis == 1 ? 1.f : 0.f);                                       // ground normal
            wf(wheels + 0x150 + 0x10 * i + 4 * axis, rf(B + 4 * axis) - (axis == 1 ? 100.f : 0.f));                // ground point
        }
    }
}
void set_down(uint32_t car, const State &s) {
    write(car, s);
    lift_wheels(body_of(car));
    if (mutator_hooks::native_set_car_pose) mutator_hooks::native_set_car_pose(car, s.pose);
}

State lerp(const State &a, const State &b, float t) {
    State o = a;
    auto L = [&](float x, float y) { return x + (y - x) * t; };
    for (int i = 9; i < 12; ++i) o.pose[i] = L(a.pose[i], b.pose[i]);
    float qa[4], qb[4], q[4];
    matrix_to_quat(a.pose, qa); matrix_to_quat(b.pose, qb);
    float d = qa[0] * qb[0] + qa[1] * qb[1] + qa[2] * qb[2] + qa[3] * qb[3];
    if (d < 0) { for (float &v : qb) v = -v; d = -d; }
    for (int i = 0; i < 4; ++i) q[i] = qa[i] + (qb[i] - qa[i]) * t;   // nlerp: ample at 1/30 s spacing
    quat_to_matrix(q, o.pose);
    for (int i = 0; i < 3; ++i) { o.vel[i] = L(a.vel[i], b.vel[i]); o.ang[i] = L(a.ang[i], b.ang[i]); }
    o.steer = L(a.steer, b.steer); o.gas = L(a.gas, b.gas); o.brake = L(a.brake, b.brake);
    o.handbrake = t < .5f ? a.handbrake : b.handbrake; o.gear = t < .5f ? a.gear : b.gear; o.damage = L(a.damage, b.damage);
    return o;
}
State extrapolate(const State &s, float seconds) {
    State o = s;
    // PHY-003: Dampen vertical dead-reckoning velocity so small bumps at 167-483ms RTT
    // never extrapolate remote cars several feet into the air.
    const auto turned = [&](float dt, float rows[9]) {
        const float turn[3] = {s.ang[0] * dt, s.ang[1] * dt, s.ang[2] * dt};
        std::copy(s.pose, s.pose + 9, rows);
        turn_by(rows, turn);
    };
    turned(seconds, o.pose);
    float vx = s.vel[0], vz = s.vel[2];
    // A gripping car follows an arc: use its velocity halfway through the turn. A spinning or
    // sliding car keeps its straight-line momentum.
    const float speed = std::hypot(vx, vz), along = std::fabs(vx * s.pose[6] + vz * s.pose[8]);
    if (speed > 3.f && along > .9f * speed && std::fabs(s.ang[1]) < 1.5f) {
        float mid[9]; turned(seconds * .5f, mid);
        vx = vz = 0;
        for (int r = 0; r < 3; ++r) {
            const float part = s.vel[0] * s.pose[3 * r] + s.vel[1] * s.pose[3 * r + 1] + s.vel[2] * s.pose[3 * r + 2];
            vx += part * mid[3 * r]; vz += part * mid[3 * r + 2];
        }
    }
    o.pose[9] += vx * seconds;
    const float vy_clamped = std::clamp(s.vel[1], -12.0f, 12.0f) * 0.35f;
    o.pose[10] += vy_clamped * seconds;
    o.pose[11] += vz * seconds;
    return o;
}

void take_back_step(State &body, const State &placed, const State &before) {
    float turn[3]; turn_between(placed.pose, before.pose, turn);
    for (int k = 0; k < 3; ++k) body.pose[9 + k] += before.pose[9 + k] - placed.pose[9 + k];
    turn_by(body.pose, turn);
}
bool same_outcome(const State &now, const State &settled) {
    const float speed = std::hypot(now.vel[0], now.vel[2]);
    const float dx = settled.pose[9] - now.pose[9], dy = settled.pose[10] - now.pose[10], dz = settled.pose[11] - now.pose[11];
    const float fx = speed > 1.f ? now.vel[0] / speed : 0.f, fz = speed > 1.f ? now.vel[2] / speed : 0.f;
    const float along = dx * fx + dz * fz, across = std::hypot(dx - along * fx, dz - along * fz);
    float turn[3]; turn_between(now.pose, settled.pose, turn);
    // Along the way the car goes, three steps of timing error between the two computers are no disagreement.
    return std::fabs(along) < .35f + .05f * speed && across < .35f && std::fabs(dy) < .5f &&
           std::hypot(turn[0], turn[1], turn[2]) < .12f &&
           std::hypot(settled.vel[0] - now.vel[0], settled.vel[1] - now.vel[1], settled.vel[2] - now.vel[2]) < 1.5f;
}
State Easing::begin(const State &now, const State &settled) {
    for (int i = 0; i < 3; ++i) left_[i] = settled.pose[9 + i] - now.pose[9 + i];
    turn_between(now.pose, settled.pose, left_ + 3);
    const float gap = std::hypot(left_[0], left_[1], left_[2]), chord = std::hypot(left_[3], left_[4], left_[5]);
    const float twist = 2.f * std::asin(std::min(1.f, .5f * chord));   // turn_between is right for small turns only
    if (chord > 1e-4f) for (int i = 3; i < 6; ++i) left_[i] *= twist / chord;
    if (gap > kFar) { stop(); return settled; }
    // The fastest moment of a critically damped pull over x metres is x * pull / e.
    pull_ = std::clamp(2.718f * std::min(kStride / std::max(gap, .01f), kTwist / std::max(twist, .01f)), 2.5f, 8.f);
    active_ = true;
    State out = settled;
    std::copy(now.pose, now.pose + 12, out.pose);
    return out;
}
State Easing::settled(State car) const {
    for (int i = 0; i < 3; ++i) car.pose[9 + i] += left_[i];
    turn_by(car.pose, left_ + 3);
    return car;
}
State Easing::short_of(State settled) const {
    const float back[3] = {-left_[3], -left_[4], -left_[5]};
    for (int i = 0; i < 3; ++i) settled.pose[9 + i] -= left_[i];
    turn_by(settled.pose, back);
    return settled;
}
void Easing::settle() { std::fill(left_, left_ + 6, 0.f); }
void Easing::step(State &car) {
    constexpr float dt = 1.f / 60.f;
    const float fade = std::exp(-pull_ * dt);
    float moved[6], rest = 0;
    for (int i = 0; i < 6; ++i) {
        const float c = (speed_[i] - pull_ * left_[i]) * dt;   // of the exact solution; -left_ is the offset
        const float after = (-left_[i] + c) * fade;
        speed_[i] = (speed_[i] - pull_ * c) * fade;
        moved[i] = after + left_[i];
        left_[i] = -after;
        rest = std::max(rest, std::fabs(left_[i]) + std::fabs(speed_[i]) * .1f);
    }
    for (int i = 0; i < 3; ++i) car.pose[9 + i] += moved[i];
    turn_by(car.pose, moved + 3);
    if (rest < .002f) stop();
}

// No car drives from one to the other in that time.
static bool put_elsewhere(const State &from, const State &to, float seconds) {
    float off = 0;
    for (int i = 0; i < 3; ++i) { const float d = to.pose[9 + i] - from.pose[9 + i] - .5f * (from.vel[i] + to.vel[i]) * seconds; off += d * d; }
    // Back on its wheels some metres off, facing another way: that is a put-back too. The rest is a correction and glides:
    // its owner already spreads one over many steps (Easing), so it never shows up as metres between two updates.
    float same = 0;
    for (int i = 0; i < 9; ++i) same += from.pose[i] * to.pose[i];
    const float spin = std::max(std::hypot(from.ang[0], from.ang[1], from.ang[2]), std::hypot(to.ang[0], to.ang[1], to.ang[2]));
    const float turned = std::acos(std::clamp(.5f * (same - 1.f), -1.f, 1.f));
    const float reach = (turned > .8f + 1.5f * spin * seconds ? 3.f : 8.f) + 12.f * seconds;
    return off > reach * reach;
}
void Remote::push(uint32_t tick, const State &s) {
    if (!valid_state(s)) return;
    // Event changes reset this timeline explicitly. A very late UDP packet in
    // the same event must never masquerade as a restarted sender clock.
    if (!ring_.empty() && tick <= ring_.back().tick) return;
    if (warp_gen_init_ && s.warp_gen != warp_gen_) {
        // Atomic coordinate warp: flush interpolation history so the remote
        // puppet snaps cleanly to its new position instead of streaking across the arena.
        restart_timeline();
        shown_init_ = false;
    } else if (!ring_.empty() && put_elsewhere(ring_.back().s, s, float(tick - ring_.back().tick) / 60.f)) {
        // Back on the track after a fall: one clean placement, not a streak across the map.
        restart_timeline();
        shown_init_ = false;
    } else if (stalled()) {
        // The native body has moved during the gap. Resume from that body
        // without interpolating through poses from before the outage. The sender's clock ran on meanwhile:
        // learnt again from the first late packet it was half a second wrong, and close cars jumped.
        ring_.clear();
    }
    warp_gen_init_ = true;
    warp_gen_ = s.warp_gen;
    steps_since_sample_ = 0;
    // The least delayed packets show the sender's true clock; the rest show the jitter. The slow
    // fall follows a sender whose clock runs behind ours, or a route that became longer.
    const float arrival = float(int64_t(tick) - int64_t(steps_));
    if (!clock_) { offset_ = arrival; clock_ = true; }
    else {
        const float gap = ring_.empty() ? spacing_ : float(tick - ring_.back().tick);
        spacing_ = std::max(std::min(gap, 20.f), spacing_ + (gap - spacing_) * .1f);
        const float late = offset_ - arrival;
        offset_ -= late * (late < 0 ? 1.f : .03f);
        jitter_ = std::max(std::max(late, 0.f), jitter_ * .998f);
    }
    ring_.push_back({tick, s});
    if (ring_.size() > 90) ring_.erase(ring_.begin(), ring_.begin() + 30);
}
State Remote::sample(float tick) const {
    const Entry *prev = nullptr;
    for (const Entry &e : ring_) {
        if ((float)e.tick >= tick) {
            if (!prev) return e.s;
            const float span = (float)(e.tick - prev->tick);
            const float t = span > 0 ? (tick - (float)prev->tick) / span : 1.f;
            State o = lerp(prev->s, e.s, t);
            // Distant cars arrive several ticks apart: follow the curve their velocities describe.
            if (span > 3) {
                const float h = span / 60.f, t2 = t * t, t3 = t2 * t;
                for (int i = 0; i < 3; ++i) {
                    const float a = prev->s.pose[9 + i], b = e.s.pose[9 + i];
                    // The speed is always that of the way shown. Halfway between two reports it would otherwise belong to a hit
                    // that has not happened yet: a standing car had speed, and the spring in advance() fought it.
                    // Straight on through a gap the velocities do not explain, such as a hard hit in between.
                    if (std::fabs(b - a - .5f * h * (prev->s.vel[i] + e.s.vel[i])) > .5f) { o.vel[i] = (b - a) / h; continue; }
                    o.pose[9 + i] = a + (b - a) * (3 * t2 - 2 * t3) + h * (prev->s.vel[i] * (t3 - 2 * t2 + t) + e.s.vel[i] * (t3 - t2));
                    o.vel[i] = (b - a) * 6 * (t - t2) / h + prev->s.vel[i] * (3 * t2 - 4 * t + 1) + e.s.vel[i] * (3 * t2 - 2 * t);
                    if (i == 1 && std::fabs(b - a) < 0.15f) {
                        // Prevent suspension vertical-velocity chatter from synthesizing 3-7 cm vertical hops on flat ground.
                        o.pose[10] = std::clamp(o.pose[10], std::min(a, b), std::max(a, b));
                    }
                }
            }
            return o;
        }
        prev = &e;
    }
    const Entry &last = ring_.back();   // late: dead reckon from the newest snapshot, then hold
    float ahead = std::min(tick - (float)last.tick, kExtrapolateMax);
    return extrapolate(last.s, ahead / 60.f);
}
float Remote::proximity_to(const State &car) const {
    const auto &other = ring_.back().s;
    const float dx = other.pose[9] - car.pose[9], dy = other.pose[10] - car.pose[10];
    const float dz = other.pose[11] - car.pose[11];
    const float squared = dx * dx + dy * dy + dz * dz;
    // Guessed ahead, a car is .2 to .3 m from where its owner has it; held back by the buffer it is 3 m behind or more.
    if (squared >= 120.f * 120.f) return 0.f;
    if (squared <= 40.f * 40.f) return 1.f;
    return (120.f - std::sqrt(squared)) / 80.f;
}
float Remote::delay_ticks(int buffer_ms) const {
    return std::min(std::max(buffer_ms * .06f, spacing_ + jitter_ + 1.f), 30.f);
}
uint32_t Remote::local_tick(uint32_t sender_tick, uint32_t local_now) const {
    const float behind = float(int64_t(sender_tick) - int64_t(steps_)) - offset_;   // against its best arrivals
    return local_now - std::min(uint32_t(std::lround(std::clamp(-behind, 0.f, 30.f))), local_now);
}
State Remote::advance(int buffer_ms, float proximity, unsigned rtt_ms) {
    if (!stalled()) ++steps_since_sample_;
    const float sender_now = float(steps_++) + offset_;
    // A delayed bumper acts like an obstacle behind its owner's car.
    // Bring nearby cars toward their current positions for contact;
    // distant cars keep the configured jitter buffer.
    const float one_way_ms = .5f * std::min(rtt_ms, 500u);
    const float delay = delay_ticks(buffer_ms);
    const float target_tick = sender_now - delay + proximity * (one_way_ms * .06f + delay);
    if (!head_init_) { head_ = target_tick; head_init_ = true; }
    if (!stalled()) {   // nothing heard for half a second: hold
        head_ += 1.f;
        // keep the play-head near newest - delay: speed up / slow down gently, jump only after a long gap
        const float err = target_tick - head_;
        if (std::fabs(err) > 40.f) head_ = target_tick; else head_ += err * 0.03f;
    }
    State target = sample(head_);
    // Damage and native impairment state belong to the latest accepted simulation
    // result. Interpolation is for the rendered trajectory only.
    target.damage = ring_.back().s.damage;
    target.damage_stage = ring_.back().s.damage_stage;
    if (!shown_init_) {
        shown_ = target; shown_init_ = true;
        rest_springs();
        return shown_;
    }
    // Follow the target: ride its velocity and turn rate, and let a critically damped spring close what is left. One
    // spring at every size of error: a gain that changed with the distance made cars shake by a centimetre and a degree.
    constexpr float kDt = 1.f / 60.f;
    const bool held = stalled() || head_ - float(ring_.back().tick) >= kExtrapolateMax;   // the target stands still from here on
    // Between two reports the way is known: a sudden change of speed there is a hit, and it shows as one. Only past the
    // newest report is it a guess, and what the next report corrects is smoothed.
    const bool known = !held && head_ <= float(ring_.back().tick), hit = known && known_;
    known_ = known;
    State moved = shown_;
    for (int i = 0; i < 3; ++i) {
        // A corrected guess: hand the jump to the spring, so the car changes speed smoothly.
        const float vel = held ? 0.f : target.vel[i], ang = held ? 0.f : target.ang[i];
        if (!hit) { fix_vel_[i] += path_vel_[i] - vel; fix_turn_[i] += path_turn_[i] - ang; }
        moved.vel[i] = path_vel_[i] = vel; moved.ang[i] = path_turn_[i] = ang;
    }
    State out = extrapolate(moved, kDt);
    const float gap = std::hypot(target.pose[9] - out.pose[9], target.pose[11] - out.pose[11]);
    const float w = kSpring + (kSpringFar - kSpring) * std::clamp((gap - 2.f) / 6.f, 0.f, 1.f);
    const auto pull = [&](float error, float &rate, float stiffness) {
        // implicit step: stable at any stiffness
        rate = (rate + stiffness * stiffness * kDt * error) / (1.f + 2.f * stiffness * kDt + stiffness * stiffness * kDt * kDt);
        return rate * kDt;
    };
    for (int i = 0; i < 3; ++i) out.pose[9 + i] += pull(target.pose[9 + i] - out.pose[9 + i], fix_vel_[i], i == 1 ? kSpringUp : w);
    // The same for the turn left over.
    float turn[3], step[3]; turn_between(out.pose, target.pose, turn);
    for (int i = 0; i < 3; ++i) step[i] = pull(turn[i], fix_turn_[i], w);
    turn_by(out.pose, step);
    for (int i = 0; i < 3; ++i) { out.vel[i] = target.vel[i]; out.ang[i] = target.ang[i]; }
    out.steer = target.steer; out.gas = target.gas; out.brake = target.brake;
    out.handbrake = target.handbrake; out.gear = target.gear;
    out.damage = target.damage;
    out.damage_stage = target.damage_stage;
    shown_ = out;
    return shown_;
}

// Developer proof harness (N1): EOD_NETPLAY_REC=<file> records the human car each race
// tick; EOD_NETPLAY_PLAY=<file> replays it onto the first AI car as a puppet.
namespace {
// Raw developer recordings predate damage-stage replication. Preserve the
// original record width so existing playback files keep their frame boundaries.
constexpr size_t kRecordingBytes = offsetof(State, damage_stage);
std::vector<State> g_rec;
bool g_init = false;
FILE *g_rec_file = nullptr;
uint32_t g_puppet = 0;
double g_sum = 0, g_max = 0; uint64_t g_n = 0;
uint32_t race_tick() { return ee_r32(0x3CDA8C); }
uint32_t first_car(bool human) {
    for (uint32_t s = 0; s < slot_count(); ++s) { uint32_t c = car_of_slot(s); if (c && is_human(c) == human) return c; }
    return 0;
}
void init_harness() {
    if (g_init) return;
    g_init = true;
    if (const char *p = std::getenv("EOD_NETPLAY_REC")) g_rec_file = std::fopen(p, "wb");
    if (const char *p = std::getenv("EOD_NETPLAY_PLAY"))
        if (FILE *f = std::fopen(p, "rb")) { State s; while (std::fread(&s, kRecordingBytes, 1, f) == 1) g_rec.push_back(s); std::fclose(f); }
}
}  // namespace
void before_step() {
    init_harness();
    if (!g_rec_file && g_rec.empty()) return;
    uint32_t t = race_tick();
    if (g_rec_file) { State s; if (uint32_t c = first_car(true)) if (read(c, s)) { std::fwrite(&s, kRecordingBytes, 1, g_rec_file); if ((t & 255) == 0) std::fflush(g_rec_file); } }
    if (!g_rec.empty()) {
        if (!g_puppet) { g_puppet = first_car(false); if (g_puppet) set_puppet(g_puppet, true); }
        if (g_puppet && t < g_rec.size()) write(g_puppet, g_rec[t]);
    }
}
void after_step() {
    if (g_rec.empty() || !g_puppet) return;
    uint32_t t = race_tick();
    if (t >= g_rec.size()) return;
    State s;
    if (read(g_puppet, s)) {
        double d = 0;
        for (int i = 9; i < 12; ++i) { double e = s.pose[i] - g_rec[t].pose[i]; d += e * e; }
        d = std::sqrt(d); g_sum += d; ++g_n; g_max = std::max(g_max, d);
        if (g_n % 600 == 0) std::fprintf(stderr, "[netplay] puppet native drift per step: mean %.4f max %.4f m over %llu steps\n", g_sum / g_n, g_max, (unsigned long long)g_n);
    }
    write(g_puppet, g_rec[t]);
}
}  // namespace netplay_car
