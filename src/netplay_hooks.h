#pragma once
// Function-pointer registry the native hooks call into, so hook files (and their unit
// tests) need no link dependency on the netplay session. netplay_session.cpp fills it in.
#include <cstdint>
#include "netplay_slot_mask.h"
#include "match_rules.h"
#include <string>
namespace unified_results { struct RaceResults; }
namespace netplay_hooks {
enum RaceRule { Turbo = 1, Chickens = 2, Invincible = 4, Durability = 8, ManualRecovery = 16 };
inline int (*race_rules)() = nullptr; // -1 uses personal offline settings
inline bool rule(RaceRule flag, bool offline) {
    const int rules = race_rules ? race_rules() : -1;
    return rules < 0 ? offline : (rules & flag) != 0;
}
inline float race_scale(float personal, float shared) {
    return race_rules && race_rules() >= 0 ? shared : personal;
}
// Cheat tuning (turbo strength, chicken blast force and size as multipliers, chicken reload in seconds).
// During an online event every player uses the lobby's values, carried in quarter units so all machines
// compute with the same float; otherwise the player's own settings apply.
enum Tune { TurboStrength, ChickenForce, ChickenSize, ChickenReload, TuneCount };
struct TuneRange { uint8_t lo, hi, standard; };
inline constexpr TuneRange tune_ranges[TuneCount] = {{4, 16, 7}, {1, 32, 4}, {1, 16, 4}, {1, 40, 12}};
inline const uint8_t *(*race_tuning)() = nullptr;   // TuneCount quarter-unit values, or null when no online event runs
inline uint8_t tune_quarters(Tune t, float value) {
    const float q = value * 4.0f + 0.5f;
    const int v = q != q ? tune_ranges[t].standard : q < 0 ? 0 : q > 255 ? 255 : (int)q;
    return (uint8_t)(v < tune_ranges[t].lo ? tune_ranges[t].lo : v > tune_ranges[t].hi ? tune_ranges[t].hi : v);
}
inline float tuned(Tune t, float personal) {
    const uint8_t *shared = race_tuning ? race_tuning() : nullptr;
    return shared ? shared[t] * 0.25f : personal;
}
// Normalize the native cheat word online after applying the shared lobby rules.
// Offline combo remnants (rain, vengeance/hardcore, master) cannot survive room
// entry. Battle's native weapon remains available without the optional mod.
inline uint32_t online_cheats(uint32_t native, bool battle, bool turbo, bool chickens) {
    native &= ~0xA7u; // master, turbo, hardcore, AI vengeance, raining chickens
    if (!battle) native &= ~0x08u;
    if (turbo) native |= 0x03u;
    if (chickens) native = (native | 0x09u) & ~0x90u;
    if (battle && (native & 0x08u)) native |= 0x01u;
    return native;
}
struct StartInfo { std::string event, track; uint32_t event_id = 0, seed = 0, car = 0; bool host = false; match_rules::Rules rules{}; };   // track/car set: direct start
inline bool title_screen = false;
inline bool main_selection_active = false;
inline bool (*race_order)(uint32_t *order, uint32_t cars) = nullptr;            // online: the host's running order replaces the one given
inline void (*official_results)(unified_results::RaceResults &) = nullptr;      // online: the host's places, times and laps
inline bool (*player_seat)(uint32_t slot) = nullptr;                            // online: a person drives this car, here or elsewhere
inline int (*host_seat)() = nullptr;                                             // online: the seat of the host's own car, -1 none
inline int (*last_man_out)(uint32_t slot) = nullptr;                            // online guest: 1 out, 0 still in, by the host; -1 decide here
inline bool (*race_running)() = nullptr;                      // an online race is under way: nothing may pause it
inline double world_rate = 1.0;   // online guest: how much faster or slower the world runs to meet the host's clock
inline void (*menu_enter)() = nullptr;                        // the native main menu loop starts / ends
inline void (*menu_leave)() = nullptr;
inline void (*menu_held)() = nullptr;                         // each frame the open menu holds the game (game thread)
inline void (*arm)(const StartInfo &) = nullptr;              // session_start: the next GameDoSingle is an online event
inline bool (*take_start)(StartInfo &) = nullptr;
inline void (*car_chosen)(uint32_t) = nullptr;
inline void (*track_chosen)(const std::string &) = nullptr;
inline bool (*wait_track)(std::string &) = nullptr;
inline bool (*remote_driver_car)(uint32_t car) = nullptr;
inline netplay::SlotMask (*eligible_battle_slots)() = nullptr;  // all bits set = no restriction
// Native weapon callbacks use participant-table slots on every machine.
inline int (*chicken_authority)() = nullptr; // -1 offline, 0 guest visual simulation, 1 host simulation
inline bool (*chicken_player_slot)(uint32_t slot) = nullptr;
inline void (*chicken_launch)(uint32_t slot, const float position[3], const float velocity[3]) = nullptr;
inline void (*chicken_blast)(uint32_t slot, const float position[3]) = nullptr;
inline void (*chicken_prop_contact)(uint32_t shooter, uint32_t body, uint32_t point, uint32_t impulse) = nullptr;
inline void (*chicken_victim)(uint32_t slot) = nullptr;
// Native Detention assigns its bus to the host's grid seat on every machine.
inline int detention_bus_slot = -1;
inline bool (*car_contact)(uint32_t victim, int32_t other_index) = nullptr;
inline void (*damage_feedback)(uint32_t victim, float flash, float shake) = nullptr;
void apply_damage_feedback(uint32_t car, float flash, float shake);
inline void (*event_ended)() = nullptr;
inline bool (*event_active)() = nullptr;
inline bool (*active)() = nullptr;
inline bool (*is_host)() = nullptr;
inline uint32_t (*remote_humans)() = nullptr;
inline int (*online_ai_override)() = nullptr;
inline void (*roster_pre)(uint32_t) = nullptr;
inline void (*roster_post)(uint32_t) = nullptr;
}  // namespace netplay_hooks
