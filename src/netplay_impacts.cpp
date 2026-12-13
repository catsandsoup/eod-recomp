#include "netplay_impacts.h"
#include "battle_layout.h"
#ifndef EOD_IMPACTS_PURE_TEST
#include "netplay_car.h"
#include "../runtime/core/memory.h"
#endif

#include <algorithm>
#include <cmath>
#include <cstring>

namespace netplay::impacts {

namespace {
inline float len3(const float v[3]) {
    return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
inline float dot3(const float a[3], const float b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
inline bool finite3(const float v[3]) {
    return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}
} // namespace

bool clamp_contact_impulse(float impulse[3], uint32_t race_tick,
                           bool is_trailer_or_tow, bool is_stunt_mode,
                           const ClampConfig &cfg) {
    if (!finite3(impulse)) {
        impulse[0] = impulse[1] = impulse[2] = 0.0f;
        return true;
    }
    bool clamped = false;
    const bool in_spawn = race_tick <= cfg.spawn_window_ticks;

    // 1. Vertical impulse clamp (PHY-001 spawn explosions, PHY-002 sky launches).
    if (in_spawn) {
        const float vlim = is_trailer_or_tow
            ? cfg.spawn_max_vertical_impulse * 0.5f
            : cfg.spawn_max_vertical_impulse;
        if (impulse[1] > vlim) { impulse[1] = vlim; clamped = true; }
        if (impulse[1] < -vlim) { impulse[1] = -vlim; clamped = true; }
    } else if (!is_stunt_mode) {
        if (impulse[1] > cfg.active_max_upward_impulse) {
            impulse[1] = cfg.active_max_upward_impulse;
            clamped = true;
        }
        if (impulse[1] < -cfg.active_max_downward_impulse) {
            impulse[1] = -cfg.active_max_downward_impulse;
            clamped = true;
        }
    }

    // 2. Total impulse magnitude clamp.
    const float max_mag = in_spawn
        ? (is_trailer_or_tow ? cfg.spawn_max_total_impulse * 0.65f : cfg.spawn_max_total_impulse)
        : (is_stunt_mode ? cfg.active_max_total_impulse * 1.5f : cfg.active_max_total_impulse);
    const float mag = len3(impulse);
    if (mag > max_mag && mag > 1e-5f) {
        const float s = max_mag / mag;
        impulse[0] *= s;
        impulse[1] *= s;
        impulse[2] *= s;
        clamped = true;
    }
    return clamped;
}

bool clamp_chicken_blast_force(float &radius, float &force, bool online,
                               const ClampConfig &cfg) {
    if (!online) return false;
    bool clamped = false;
    if (!std::isfinite(radius) || radius < 0.0f) { radius = 0.0f; clamped = true; }
    if (!std::isfinite(force) || force < 0.0f) { force = 0.0f; clamped = true; }
    if (radius > cfg.max_chicken_radius) { radius = cfg.max_chicken_radius; clamped = true; }
    if (force > cfg.max_chicken_force) { force = cfg.max_chicken_force; clamped = true; }
    return clamped;
}

void apply_clamped_turbo_boost(float vel[3], const float fwd[3],
                               float scale, float dt,
                               const ClampConfig &cfg) {
    if (!finite3(vel) || !finite3(fwd) || !std::isfinite(scale) || scale <= 1.0f || dt <= 0.0f)
        return;

    // Project forward direction so nose-up ramps don't turn turbo into a rocket.
    float fx = fwd[0];
    float fy = std::clamp(fwd[1], -cfg.max_turbo_fwd_y, cfg.max_turbo_fwd_y);
    float fz = fwd[2];
    const float flen = std::sqrt(fx * fx + fy * fy + fz * fz);
    if (flen < 1e-4f) return;
    fx /= flen; fy /= flen; fz /= flen;

    const float forward_speed = vel[0] * fx + vel[1] * fy + vel[2] * fz;
    const float speed_cap = std::min(44.444447f * scale, cfg.max_turbo_speed_mps);
    if (forward_speed < speed_cap) {
        const float extra_accel = std::min((scale - 1.0f) * 20.0f, 55.0f);
        const float dv = std::min(extra_accel * dt, speed_cap - forward_speed);
        vel[0] += fx * dv;
        vel[1] += fy * dv;
        vel[2] += fz * dv;
    }
}

bool clamp_kinematics_step(float vel[3], float ang[3], uint32_t race_tick,
                           bool is_stunt_mode, float gravity_scale,
                           const ClampConfig &cfg) {
    bool modified = false;
    if (!finite3(vel)) { vel[0] = vel[1] = vel[2] = 0.0f; modified = true; }
    if (!finite3(ang)) { ang[0] = ang[1] = ang[2] = 0.0f; modified = true; }

    const bool in_spawn = race_tick <= cfg.spawn_window_ticks;
    if (in_spawn) {
        if (vel[1] > cfg.spawn_max_vertical_vel) { vel[1] = cfg.spawn_max_vertical_vel; modified = true; }
        if (vel[1] < -cfg.spawn_max_vertical_vel) { vel[1] = -cfg.spawn_max_vertical_vel; modified = true; }
        const float amag = len3(ang);
        if (amag > cfg.spawn_max_ang_vel && amag > 1e-5f) {
            const float s = cfg.spawn_max_ang_vel / amag;
            ang[0] *= s; ang[1] *= s; ang[2] *= s;
            modified = true;
        }
    } else if (!is_stunt_mode) {
        if (vel[1] > cfg.active_max_vertical_vel) {
            vel[1] = cfg.active_max_vertical_vel;
            modified = true;
        }
    }

    // Hard horizontal speed sanity ceiling (~240 MPH = 107 m/s) to prevent NaN/launch drift.
    const float hspd = std::sqrt(vel[0] * vel[0] + vel[2] * vel[2]);
    if (hspd > 107.0f) {
        const float s = 107.0f / hspd;
        vel[0] *= s;
        vel[2] *= s;
        modified = true;
    }

    // PHY-005: Low-gravity perpetual rollover lock damping.
    if (std::isfinite(gravity_scale) && gravity_scale > 0.05f && gravity_scale < cfg.low_grav_threshold) {
        const float roll_mag = std::sqrt(ang[0] * ang[0] + ang[2] * ang[2]);
        if (roll_mag > cfg.low_grav_max_roll_rate) {
            const float s = cfg.low_grav_max_roll_rate / roll_mag;
            ang[0] *= s;
            ang[2] *= s;
            modified = true;
        } else if (roll_mag > 0.8f) {
            // Gentle angular damping so low-grav cars settle upright instead of rolling forever.
            ang[0] *= 0.96f;
            ang[2] *= 0.96f;
            modified = true;
        }
    }

    return modified;
}

BilateralResolution resolve_bilateral_collision(
    uint32_t event_id, uint32_t tick, uint8_t flags,
    const CarKinematics &attacker, const CarKinematics &victim,
    const float contact_point[3], const float contact_normal[3],
    float restitution, float damage_scale,
    bool is_stunt_mode, const ClampConfig &cfg) {

    BilateralResolution res{};
    res.packet.event_id = event_id;
    res.packet.tick = tick;
    res.packet.attacker_slot = attacker.slot;
    res.packet.victim_slot = victim.slot;
    res.packet.credit_flags = flags;
    for (int i = 0; i < 3; ++i) {
        res.packet.contact_point[i] = contact_point[i];
        res.attacker_post_vel[i] = attacker.vel[i];
        res.victim_post_vel[i] = victim.vel[i];
        res.packet.attacker_vel[i] = attacker.vel[i];
        res.packet.victim_vel[i] = victim.vel[i];
    }

    // Normalize contact normal (points from attacker -> victim).
    float n[3] = {contact_normal[0], contact_normal[1], contact_normal[2]};
    float nlen = len3(n);
    if (nlen < 1e-5f) {
        n[0] = victim.pos[0] - attacker.pos[0];
        n[1] = 0.0f;
        n[2] = victim.pos[2] - attacker.pos[2];
        nlen = len3(n);
    }
    if (nlen < 1e-5f) {
        n[0] = 0.0f; n[1] = 0.0f; n[2] = 1.0f;
    } else {
        n[0] /= nlen; n[1] /= nlen; n[2] /= nlen;
    }

    const float m_a = std::clamp(attacker.mass, 400.0f, 12000.0f);
    const float m_v = std::clamp(victim.mass, 400.0f, 12000.0f);
    const float inv_ma = 1.0f / m_a;
    const float inv_mv = 1.0f / m_v;

    // Relative velocity along normal: positive means closing (attacker approaching victim).
    const float rvel[3] = {
        attacker.vel[0] - victim.vel[0],
        attacker.vel[1] - victim.vel[1],
        attacker.vel[2] - victim.vel[2]
    };
    const float closing = dot3(rvel, n);
    if (closing <= 0.05f) {
        res.attacker_damage_after = attacker.damage;
        res.victim_damage_after = victim.damage;
        res.attacker_totaled = attacker.totaled;
        res.victim_totaled = victim.totaled;
        return res;
    }

    const float e = std::clamp(restitution, 0.05f, 0.85f);
    const float j = (1.0f + e) * closing / (inv_ma + inv_mv);
    float impulse[3] = {n[0] * j, n[1] * j, n[2] * j};
    clamp_contact_impulse(impulse, tick, false, is_stunt_mode, cfg);

    // Preserve bilateral momentum: attacker gets -impulse/m_a, victim gets +impulse/m_v.
    for (int i = 0; i < 3; ++i) {
        res.attacker_post_vel[i] = attacker.vel[i] - impulse[i] * inv_ma;
        res.victim_post_vel[i] = victim.vel[i] + impulse[i] * inv_mv;
        res.packet.impulse[i] = impulse[i];
        res.packet.attacker_vel[i] = res.attacker_post_vel[i];
        res.packet.victim_vel[i] = res.victim_post_vel[i];
    }

    // Damage scales with closing speed above 4 m/s (~9 MPH), shared for human & AI.
    const float eff_speed = std::max(0.0f, closing - 4.0f);
    const float dscale = std::clamp(damage_scale, 0.0f, 5.0f);
    const float victim_dmg_delta = std::clamp(eff_speed * 0.018f * (m_a / m_v) * dscale, 0.0f, 1.0f);
    const float attacker_dmg_delta = std::clamp(eff_speed * 0.008f * (m_v / m_a) * dscale, 0.0f, 0.6f);

    res.victim_damage_after = std::min(1.0f, victim.damage + victim_dmg_delta);
    res.attacker_damage_after = std::min(1.0f, attacker.damage + attacker_dmg_delta);
    res.victim_totaled = victim.totaled || res.victim_damage_after >= 1.0f;
    res.attacker_totaled = attacker.totaled || res.attacker_damage_after >= 1.0f;
    res.packet.damage_delta = victim_dmg_delta;
    return res;
}

BilateralResolution resolve_chicken_shockwave(
    uint32_t event_id, uint32_t tick, uint8_t shooter_slot,
    const CarKinematics &victim, const float blast_pos[3],
    float radius, float force, float damage_scale,
    bool is_stunt_mode, const ClampConfig &cfg) {

    BilateralResolution res{};
    res.packet.event_id = event_id;
    res.packet.tick = tick;
    res.packet.attacker_slot = shooter_slot;
    res.packet.victim_slot = victim.slot;
    res.packet.credit_flags = static_cast<uint32_t>(v3::ImpactCause::Chicken);
    for (int i = 0; i < 3; ++i) {
        res.packet.contact_point[i] = blast_pos[i];
        res.victim_post_vel[i] = victim.vel[i];
        res.packet.victim_vel[i] = victim.vel[i];
    }

    clamp_chicken_blast_force(radius, force, true, cfg);
    float d[3] = {
        victim.pos[0] - blast_pos[0],
        victim.pos[1] - blast_pos[1],
        victim.pos[2] - blast_pos[2]
    };
    const float dist = len3(d);
    if (radius <= 0.1f || dist >= radius) {
        res.victim_damage_after = victim.damage;
        res.victim_totaled = victim.totaled;
        return res;
    }

    const float falloff = 1.0f - (dist / radius);
    float dir[3];
    if (dist > 1e-4f) {
        dir[0] = d[0] / dist;
        dir[1] = std::clamp((d[1] / dist) + 0.25f, 0.10f, 0.45f); // bounded lift, never sky-launch
        dir[2] = d[2] / dist;
    } else {
        dir[0] = 0.0f; dir[1] = 0.35f; dir[2] = 1.0f;
    }
    const float dn = len3(dir);
    dir[0] /= dn; dir[1] /= dn; dir[2] /= dn;

    // Impulse = force * falloff * 0.28s effective blast duration.
    const float j = force * falloff * 0.28f;
    float impulse[3] = {dir[0] * j, dir[1] * j, dir[2] * j};
    clamp_contact_impulse(impulse, tick, false, is_stunt_mode, cfg);

    const float m_v = std::clamp(victim.mass, 400.0f, 12000.0f);
    for (int i = 0; i < 3; ++i) {
        res.victim_post_vel[i] = victim.vel[i] + impulse[i] / m_v;
        res.packet.impulse[i] = impulse[i];
        res.packet.victim_vel[i] = res.victim_post_vel[i];
    }
    float dummy_ang[3] = {};
    clamp_kinematics_step(res.victim_post_vel, dummy_ang, tick, is_stunt_mode, 1.0f, cfg);
    for (int i = 0; i < 3; ++i) res.packet.victim_vel[i] = res.victim_post_vel[i];

    const float dmg_delta = std::clamp(0.32f * falloff * std::clamp(damage_scale, 0.0f, 5.0f), 0.0f, 1.0f);
    res.victim_damage_after = std::min(1.0f, victim.damage + dmg_delta);
    res.victim_totaled = victim.totaled || res.victim_damage_after >= 1.0f;
    res.packet.damage_delta = dmg_delta;
    return res;
}

void apply_bilateral_packet_to_kinematics(const v3::BilateralImpactPacket &pkt,
                                          CarKinematics &car, bool is_victim) {
    const float m = std::clamp(car.mass, 400.0f, 12000.0f);
    if (is_victim) {
        // Use authoritative post-velocity directly if finite and non-zero,
        // never zeroing out existing momentum.
        if (finite3(pkt.victim_vel) && len3(pkt.victim_vel) > 0.01f) {
            for (int i = 0; i < 3; ++i) car.vel[i] = pkt.victim_vel[i];
        } else if (finite3(pkt.impulse)) {
            for (int i = 0; i < 3; ++i) car.vel[i] += pkt.impulse[i] / m;
        }
        car.damage = std::min(1.0f, car.damage + std::max(0.0f, pkt.damage_delta));
        if (car.damage >= 1.0f) {
            car.totaled = true;
            if (car.damage_stage < 10) car.damage_stage = 10;
        }
    } else if (finite3(pkt.impulse)) {
        for (int i = 0; i < 3; ++i) car.vel[i] -= pkt.impulse[i] / m;
    }
}

#ifndef EOD_IMPACTS_PURE_TEST
bool clamp_native_car_velocities(uint32_t car, uint32_t race_tick,
                                 bool is_stunt_mode, float gravity_scale) {
    netplay_car::State s;
    if (!netplay_car::read(car, s)) return false;
    bool modified = clamp_kinematics_step(s.vel, s.ang, race_tick, is_stunt_mode, gravity_scale);
    // ASSERT-SPAWN-STABLE: During ticks 0..60 (rolling start / trailer grid settlement),
    // cap per-tick velocity delta so hitch/grid constraint impulses never spike >= 8G.
    static uint32_t s_prev_car[battle_layout::kMaxCars] = {};
    static float s_prev_vel[battle_layout::kMaxCars][3] = {};
    static uint32_t s_prev_tick[battle_layout::kMaxCars] = {};
    const uint32_t sc = netplay_car::slot_count();
    for (uint32_t slot = 0; slot < sc && slot < battle_layout::kMaxCars; ++slot) {
        if (netplay_car::car_of_slot(slot) != car) continue;
        if (race_tick > 0 && race_tick <= 60 && s_prev_car[slot] == car &&
            race_tick > s_prev_tick[slot] && (race_tick - s_prev_tick[slot]) <= 4) {
            const float dt = static_cast<float>(race_tick - s_prev_tick[slot]) / 60.0f;
            const float max_dv = 6.5f * 9.81f * dt; // <= 6.5G ceiling (< 8G ASSERT-SPAWN-STABLE)
            const float dvx = s.vel[0] - s_prev_vel[slot][0];
            const float dvy = s.vel[1] - s_prev_vel[slot][1];
            const float dvz = s.vel[2] - s_prev_vel[slot][2];
            const float dv = std::sqrt(dvx * dvx + dvy * dvy + dvz * dvz);
            if (dv > max_dv && dv > 1e-4f) {
                const float scale = max_dv / dv;
                s.vel[0] = s_prev_vel[slot][0] + dvx * scale;
                s.vel[1] = s_prev_vel[slot][1] + dvy * scale;
                s.vel[2] = s_prev_vel[slot][2] + dvz * scale;
                modified = true;
            }
        }
        s_prev_car[slot] = car;
        s_prev_tick[slot] = race_tick;
        s_prev_vel[slot][0] = s.vel[0];
        s_prev_vel[slot][1] = s.vel[1];
        s_prev_vel[slot][2] = s.vel[2];
        break;
    }
    if (!modified) return false;
    netplay_car::write(car, s);
    return true;
}
#endif

} // namespace netplay::impacts
