// decomp_vehicle_interactions.h - Behaviorally exact, portable C++
// decompilation of SLUS_209.10 vehicle interaction, deformation, visual
// damage/smoke, and contest credit/impairment functions (Wave 3A FR-INT-1):
//
//   0x00189D08  CarSyncFromRigidBody          (sync Car pose/vel/sector/gear/children from RigidBody)
//   0x0018C148  CarCommitVisualDentsAndPanels (decay Bone.mvl dents, commit part_vis_mask, loose wobble)
//   0x0018C6B8  CarDentBone                   (deform Bone.mvl dents & propagate across spring links;
//                                              covers 0x0018C6B8..0x0018CA94 incl. 0x0018C990/0x0018C9E8)
//   0x0018D878  CarApplyDamageSnapshot        (unpack quantized damage/wreck/dent/panel snapshot to Car)
//   0x0018DA38  CarCaptureDamageSnapshot      (pack Car damage/wreck/dent/panel state to snapshot)
//   0x001DA468  ContestNotifyCarImpaired      (forward wreck/impair event to active contest vtable+0x60)
//   0x00202DA8  ContestAwardDamageCredit      (4-slot MRU damage credit accumulator per attacker)
//   0x002E8D20  EngineSmokeUpdate             (light/heavy/fire engine smoke emitter dispatch)
//
// Note on address boundaries in SLUS_209.10:
//   - 0x00189B00 / 0x00189CD0 (CarCollisionResponse) are internal blocks inside
//     CarApplySolvedContact (0x00189648..0x00189D08), already decompiled and
//     diff_run-wrapped in src/decomp_vehicle_control.cpp + src/netplay_trace.cpp.
//   - 0x0018C990 / 0x0018C9E8 are internal blocks inside CarDentBone (0x0018C6B8).
//     Actual panel visibility mask commit lives in CarCommitVisualDentsAndPanels
//     (0x0018C148), and totaled state transitions live in CarApplyCollisionDamage
//     (0x0018CA98, src/car_damage.cpp) + CarApplyDamageSnapshot (0x0018D878).
//   - 0x0017CF28 is an internal block inside RigidBodyIntegrate (0x0017CA38);
//     actual engine smoke stage emission lives in EngineSmokeUpdate (0x002E8D20).
//
// Also exposes clean, offline-inert Halo-style live mutator trait hooks
// (gravity, traction/ice, knockback scale, speed/turbo, damage scale) and
// documents mid-race car-swap teardown/respawn hooks (0x0020FD48 / 0x00189F50)
// without perturbing EOD_DIFF.
#pragma once

#include <array>
#include <cstdint>
#include "battle_layout.h"

#ifdef __cplusplus
extern "C" {
#endif

void f_00189D08(void);  // CarSyncFromRigidBody
void f_0018C148(void);  // CarCommitVisualDentsAndPanels
void f_0018C6B8(void);  // CarDentBone
void f_0018D878(void);  // CarApplyDamageSnapshot
void f_0018DA38(void);  // CarCaptureDamageSnapshot
void f_001DA468(void);  // ContestNotifyCarImpaired
void f_00202DA8(void);  // ContestAwardDamageCredit
void f_002E8D20(void);  // EngineSmokeUpdate

#ifdef __cplusplus
}

namespace vehicle_interactions {

constexpr uint32_t kMaxSlots = battle_layout::kMaxCars;  // one per grid car

// Real-time Halo-style trait multipliers (RT-16).
// Completely inert offline (active == false) so EOD_DIFF remains 100% bit-exact.
struct LiveTraitOverrides {
    bool active = false;
    float gravity_scale = 1.0f;    // Multiplies 9.81 m/s^2 via registered gravity callback
    float traction_scale = 1.0f;   // Scales tire grip in RigidBody tuning (+0xA0..+0xAC); <1.0 = ice
    float knockback_scale = 1.0f;  // Scales collision / blast impulse vectors
    float speed_scale = 1.0f;      // Scales top-speed cap / turbo drive boost
    float damage_scale = 1.0f;     // Scales collision damage multiplier (car + 0x4B0)
    bool infinite_turbo = false;   // Grants turbo boost without touching offline cheat bits
};

// Optional runtime callbacks installed by the full `eod` executable (null in unit tests).
struct RuntimeCallbacks {
    void (*set_body_gravity)(unsigned body_idx, float gravity_mps2) = nullptr;
    void (*on_car_impaired)(int32_t victim_slot, int32_t attacker_slot) = nullptr;
    void (*on_damage_credit)(int32_t victim_slot, int32_t attacker_slot, float amount) = nullptr;
};

RuntimeCallbacks &callbacks();

// Global & per-slot live trait state (header-backed inline storage for zero link friction).
inline bool &traits_enabled() {
    static bool enabled = false;
    return enabled;
}

inline std::array<LiveTraitOverrides, kMaxSlots> &slot_traits() {
    static std::array<LiveTraitOverrides, kMaxSlots> traits{};
    return traits;
}

void reset_traits();

void set_slot_traits(uint32_t slot, const LiveTraitOverrides &traits);
LiveTraitOverrides get_slot_traits(uint32_t slot);
bool any_traits_active();

// Apply live traits to a synced Car / RigidBody pair when active (no-op offline).
void post_sync_apply_traits(uint32_t car);

// Scale an impulse vector by the slot's knockback_scale when active (no-op offline).
void scale_knockback_impulse(uint32_t car, float impulse_xyz[3]);

// Resolve participant slot [0..15] from a guest Car pointer (returns -1 if unmapped).
int slot_for_car(uint32_t car);

// Mid-race car swap contract (RT-16 Fiesta):
//   1. Capture or preserve slot damage/wreck if desired via f_0018DA38 (0x0018DA38).
//   2. Repair & reset wheel/panel/smoke state via CarRepair (0x00189F50) + CarApplyDamageSnapshot (0x0018D878).
//   3. Recreate visual/weapon pods via SceneCreateCarAndWeapons (0x0020FD48, src/decomp_battle_roster.cpp).
//   4. Re-apply active slot LiveTraitOverrides via post_sync_apply_traits(car).

}  // namespace vehicle_interactions
#endif
