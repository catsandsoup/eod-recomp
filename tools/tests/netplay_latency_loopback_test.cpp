// Headless C++17 test for Phase 2 w3b-latency-impacts (200ms simulated-latency
// bilateral momentum collision, chicken blast clamping, turbo clamping, low-grav rollover).
#include "../../src/netplay_impacts.h"

#include <cassert>
#include <cmath>
#include <cstdio>

using namespace netplay::impacts;

int main() {
    // 1. PHY-001: Spawn window (ticks 0..60) clamps explosive trailer vertical impulse.
    {
        float imp[3] = {5000.0f, 95000.0f, -4000.0f};
        const bool clamped = clamp_contact_impulse(imp, 12, true, false);
        assert(clamped);
        assert(std::fabs(imp[1]) <= 3000.1f);
    }

    // 2. PHY-002: Chicken blast force & turbo boost clamped (no 200MPH vertical launch).
    {
        float radius = 80.0f, force = 200000.0f;
        assert(clamp_chicken_blast_force(radius, force, true));
        assert(radius <= 28.01f && force <= 65000.1f);

        float vel[3] = {0.0f, 0.0f, 40.0f};
        float fwd[3] = {0.0f, 0.85f, 0.52f}; // pitched nose-up on a ramp
        for (int i = 0; i < 120; ++i) apply_clamped_turbo_boost(vel, fwd, 4.0f, 1.0f / 60.0f);
        assert(vel[1] < 15.0f); // never rockets vertically into orbit
        const float spd = std::sqrt(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        assert(spd <= 95.0f);
    }

    // 3. 200ms simulated-latency bilateral collision preserves total momentum (no velocity zeroing).
    {
        CarKinematics attacker{};
        attacker.slot = 0; attacker.is_human = true; attacker.mass = 1800.0f;
        attacker.pos[2] = 0.0f; attacker.vel[2] = 32.0f; // ~71 MPH ram

        CarKinematics victim{};
        victim.slot = 1; victim.is_human = true; victim.mass = 1500.0f;
        victim.pos[2] = 4.0f; victim.vel[2] = 10.0f;

        const float pt[3] = {0.0f, 0.6f, 2.0f};
        const float n[3] = {0.0f, 0.0f, 1.0f};
        const auto res = resolve_bilateral_collision(1, 180, 0, attacker, victim, pt, n, 0.35f, 1.0f);

        // Momentum conservation along Z: m1*v1 + m2*v2 before == after (within float eps)
        const float p_before = attacker.mass * attacker.vel[2] + victim.mass * victim.vel[2];
        const float p_after = attacker.mass * res.attacker_post_vel[2] + victim.mass * res.victim_post_vel[2];
        assert(std::fabs(p_before - p_after) < 1.0f);
        // Neither car velocity is zeroed!
        assert(res.attacker_post_vel[2] > 10.0f);
        assert(res.victim_post_vel[2] > 22.0f);
        assert(res.packet.damage_delta > 0.0f);

        // Wire round-trip via frozen netplay_protocol_v3.h + apply on guest after 200ms RTT.
        netplay::Writer w;
        netplay::v3::put_bilateral_impact(w, res.packet);
        netplay::Reader r{w.b.data(), w.b.size()};
        netplay::v3::BilateralImpactPacket decoded{};
        assert(netplay::v3::get_bilateral_impact(r, decoded));

        CarKinematics guest_victim = victim;
        apply_bilateral_packet_to_kinematics(decoded, guest_victim, true);
        assert(std::fabs(guest_victim.vel[2] - res.victim_post_vel[2]) < 1e-3f);
        assert(std::fabs(guest_victim.damage - res.victim_damage_after) < 1e-3f);
    }

    // 4. PHY-005: Low-gravity rollover rate damping.
    {
        float vel[3] = {5.0f, 3.0f, 10.0f};
        float ang[3] = {9.5f, 0.2f, 8.0f};
        assert(clamp_kinematics_step(vel, ang, 200, false, 0.36f));
        const float roll = std::sqrt(ang[0] * ang[0] + ang[2] * ang[2]);
        assert(roll <= 3.25f);
    }

    std::puts("PASS netplay_latency_loopback_test");
    return 0;
}
