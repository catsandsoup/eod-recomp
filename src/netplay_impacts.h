#pragma once
// Wave 3 Phase 2: 150-250ms bilateral momentum impact sync, impulse/boost/blast
// clamping (PHY-001, PHY-002, PHY-004, PHY-005), and human+AI damage/totaled parity.
// Pure C++17 core (zero graphics/audio/SDL/ImGui dependencies; NFR-5).

#include "netplay_protocol_v3.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace netplay::impacts {

struct ClampConfig {
    // Spawn / rolling-start window (ticks 0..60): prevent interpenetrating
    // trailer/grid colliders from launching cars vertically (PHY-001).
    uint32_t spawn_window_ticks = 60;
    float spawn_max_vertical_impulse = 6000.0f;
    float spawn_max_total_impulse = 22000.0f;
    float spawn_max_vertical_vel = 8.0f;
    float spawn_max_ang_vel = 1.8f;

    // Active play limits outside stunt/jump modes (PHY-002).
    float active_max_upward_impulse = 18000.0f;
    float active_max_downward_impulse = 24000.0f;
    float active_max_total_impulse = 55000.0f;
    float active_max_vertical_vel = 22.0f;

    // Online chicken blast & turbo caps (PHY-002).
    float max_chicken_force = 65000.0f;
    float max_chicken_radius = 28.0f;
    float max_turbo_speed_mps = 92.0f; // ~205 MPH hard ceiling
    float max_turbo_fwd_y = 0.12f;     // prevent vertical sky-launches on ramps

    // Low-gravity rollover lock damping (PHY-005).
    float low_grav_threshold = 0.75f;
    float low_grav_max_roll_rate = 3.2f;
};

struct CarKinematics {
    uint8_t slot = 0;
    bool is_human = false;
    float pos[3] = {};
    float vel[3] = {};
    float ang[3] = {};
    float mass = 1500.0f;
    float damage = 0.0f;
    uint32_t damage_stage = 0;
    bool totaled = false;
};

struct BilateralResolution {
    v3::BilateralImpactPacket packet{};
    float attacker_post_vel[3] = {};
    float victim_post_vel[3] = {};
    float attacker_damage_after = 0.0f;
    float victim_damage_after = 0.0f;
    bool victim_totaled = false;
    bool attacker_totaled = false;
};

// PHY-001 / PHY-002: Clamp solved contact impulse vector in place.
// Returns true if the impulse was clamped.
bool clamp_contact_impulse(float impulse[3], uint32_t race_tick,
                           bool is_trailer_or_tow, bool is_stunt_mode,
                           const ClampConfig &cfg = {});

// PHY-002: Clamp online chicken blast radius and force.
bool clamp_chicken_blast_force(float &radius, float &force, bool online,
                               const ClampConfig &cfg = {});

// PHY-002: Compute safe turbo boost velocity delta (prevents vertical launches).
void apply_clamped_turbo_boost(float vel[3], const float fwd[3],
                               float scale, float dt,
                               const ClampConfig &cfg = {});

// PHY-001 / PHY-002 / PHY-005: Clamp post-step body velocities and damp
// low-gravity perpetual rollover spins. Returns true if modified.
bool clamp_kinematics_step(float vel[3], float ang[3], uint32_t race_tick,
                           bool is_stunt_mode, float gravity_scale,
                           const ClampConfig &cfg = {});

// Bilateral momentum-preserving collision resolution for 150-250ms RTT.
// Never zeroes post-impact velocity; preserves total momentum p = m1*v1 + m2*v2
// with restitution and clamped vertical impulse, and computes synchronized
// damage + totaled parity for both human and AI slots.
BilateralResolution resolve_bilateral_collision(
    uint32_t event_id, uint32_t tick, uint8_t flags,
    const CarKinematics &attacker, const CarKinematics &victim,
    const float contact_point[3], const float contact_normal[3],
    float restitution = 0.35f, float damage_scale = 1.0f,
    bool is_stunt_mode = false, const ClampConfig &cfg = {});

// Bilateral chicken detonation shockwave impulse (momentum-preserving + clamped).
BilateralResolution resolve_chicken_shockwave(
    uint32_t event_id, uint32_t tick, uint8_t shooter_slot,
    const CarKinematics &victim, const float blast_pos[3],
    float radius, float force, float damage_scale = 1.0f,
    bool is_stunt_mode = false, const ClampConfig &cfg = {});

// Apply an authoritative BilateralImpactPacket to a local car's velocity/damage
// WITHOUT clobbering unrelated momentum (blend-preserve, never zero-overwrite).
void apply_bilateral_packet_to_kinematics(const v3::BilateralImpactPacket &pkt,
                                          CarKinematics &car, bool is_victim);

// Runtime EE-RAM helper: clamp a native car+body's linear/angular velocity
// in place during online play. Safe no-op if car address is invalid.
bool clamp_native_car_velocities(uint32_t car, uint32_t race_tick,
                                 bool is_stunt_mode, float gravity_scale);

} // namespace netplay::impacts
