// decomp_race_trailer_chain.h - Decompiled RaceMaster (FootballMaster / DemoDerbyMaster),
// TrailerMaster, Chain Race & Trailer Spring-Damper Tether, Hitch Detach/Reglue, and
// 002149E8 (TrackRenderTeardown / legacy DetachTrailer hook) from SLUS_209.10.
//
// Each wrapped entry point runs through diff_run() against its recompiled
// f_XXXXXXXX_orig() counterpart so EOD_DIFF proves bit-exact equivalence while
// keeping existing config/hle.txt ABIs and mutator bridges working untouched.
//
// Portable C++ only (no graphics, audio, UI, or OS dependencies; FR-INT-2/3, NFR-5).
#pragma once

#include "battle_layout.h"
#include <cstdint>

namespace eod::race_trailer_chain {

// Retail SLUS_209.10 global pointers / vtables / session flags referenced by these subsystems.
inline constexpr uint32_t kFlagRedRoverEventType   = 0x08882213u; // Session+0x9A4 for FootballMaster (Red Rover)
inline constexpr uint32_t kFlagChainRaceBit        = 0x00008000u; // Session+0x014 bit 15 (Chain Race)
inline constexpr uint32_t kFlagTrailerEventMask    = 0x00008800u; // Trailer Race / Chain Race tether mask

// Vtable addresses in SLUS_209.10
inline constexpr uint32_t kVtableRaceMasterBase    = 0x003F3F30u;
inline constexpr uint32_t kVtableFootballMaster    = 0x003F3D50u;
inline constexpr uint32_t kVtableDemoDerbyMaster   = 0x003F3E90u;
inline constexpr uint32_t kVtableTrailerMaster     = 0x003F8A60u;
inline constexpr uint32_t kVtableTrailerCar        = 0x004008B0u;

// Allocation sizes
inline constexpr uint32_t kSizeFootballMaster      = battle_layout::kFootballMasterSize;  // native 0x94
inline constexpr uint32_t kOffDemoDerbyNumCars     = 0x002Cu + battle_layout::kRaceMasterSlots * 8u; // native 0xCC
inline constexpr uint32_t kSizeDemoDerbyMaster     = kOffDemoDerbyNumCars + 4u;                    // native 0xD0
inline constexpr uint32_t kSizeTrailerMaster       = battle_layout::kTrailerMasterSize;
inline constexpr uint32_t kSizeTrailerCar          = 0x1C6Cu;

// Spring-damper tether parameters (IEEE-754 bit patterns matching SLUS_209.10)
inline constexpr uint32_t kTetherStiffnessBits     = 0x482B1737u; // ~175196.86f
inline constexpr uint32_t kChainBreakMarginBits    = 0x41200000u; // 10.0f
inline constexpr uint32_t kTrailerBreakMarginBits  = 0x40433334u; // ~3.05f
inline constexpr uint32_t kChainReglueDelayBits    = 0x40A00000u; // 5.0f seconds
inline constexpr uint32_t kChainReglueMinSpeedBits = 0x400E38E4u; // ~2.22222f m/s

// Key struct offsets in guest RAM
// FootballMaster / DemoDerbyMaster:
//   +0x000: vtable ptr
//   +0x004: state / active flag (FootballMaster: 1 after init)
//   +0x008: SlotEntry* array (16 bytes per car)
//   +0x00C: num_cars (int32)
//   +0x010: eliminated/completed counter (int32)
//   +0x014: event_finished flag (int32)
//   +0x018: remaining_survivors (int32)
//   +0x01C: initial_active_count (int32)
//   +0x020: is_all_eliminated / wave flag (int32)
//   +0x02C: FootballMaster Team/Bound table (20 entries * 0x50? / play bounds)
//   +0x030: FootballMaster horn sfx ptr / DemoDerbyMaster bound handle
//   +0x03C: FootballMaster num_cars? Wait: DemoDerbyMaster+0xCC = num_cars, +0x28 = bound handle
//
// TrailerMaster (0x250 bytes, stride 0x1C per car at +0x0C):
//   +0x000: vtable (0x003F8A60)
//   +0x004: num_cars (int32)
//   +0x008: total_slots (int32, session+0x98C)
//   +0x00C + slot*0x1C + 0x00: active_flag (1 at reset)
//   +0x00C + slot*0x1C + 0x04: progress / egg_score (int32)
//   +0x00C + slot*0x1C + 0x08: finish_order / rank_time (int32, -1 initial)
//   +0x00C + slot*0x1C + 0x0C: attacker_slot (int32, -1 initial)
//   +0x00C + slot*0x1C + 0x10: hit_cooldown_tick (int32, -1 initial)
//   +0x00C + slot*0x1C + 0x14: lap_hits (int32, 0 initial)
//   +0x23C (572): egg_type / variant (int32, -1 or parsed)
//   +0x240 (576): active_finish_counter (int32, 1 at reset)
//   +0x244 (580): running (int32, 0 at reset -> set 1 when started?)
//   +0x248 (584): finished (int32, 0 at reset)
//   +0x24C (588): mode_flag (int32, 0 in TrailerMasterCtor)
//
// SpringDamperTether (0x40 bytes, embedded at TrailerCar+0x1C0C):
//   +0x00..0x0B: body_b local anchor (float[3])
//   +0x0C:       body_b RigidBody* (nullptr for trailer self/world hitch anchor)
//   +0x10..0x1B: body_a local anchor (float[3])
//   +0x1C:       stiffness (float, kTetherStiffnessBits)
//   +0x20:       damping (float, 0.002f * stiffness)
//   +0x24:       break_margin (float, 10.0f Chain Race / ~3.05f Trailer)
//   +0x28:       rest_length (float)
//   +0x2C:       last_stretch (float = dist - rest_length)
//   +0x30:       last_planar_dist (float)
//   +0x34:       body_a RigidBody* (owning Car/TrailerCar*)
//
// TrailerCar extensions beyond base Car (0x1C6C bytes):
//   +0x1C08 (7176): trailer_slot (int32)
//   +0x1C0C (7180): tether SpringDamperTether (0x40 bytes)
//   +0x1C44 (7236): rear/hitch local anchor A (float[3])
//   +0x1C50 (7248): front/partner local anchor B (float[3])
//   +0x1C5C (7260): partner_car Car* (towing / chained partner)
//   +0x1C60 (7264): stretch_timer (float, seconds stretched beyond break_margin)
//   +0x1C64 (7268): is_hitch_broken (int32, 1 when detached/broken)
//   +0x1C68 (7272): is_chain_race (int32, 1 in Chain Race else 0)

} // namespace eod::race_trailer_chain

#ifdef __cplusplus
extern "C" {
#endif

// Group A: RaceMaster / FootballMaster (Red Rover) / DemoDerbyMaster
void f_0013F3F0(void);
void f_0013FB08(void);
void f_001402D0(void);
void f_00140358(void);
void f_00140608(void);
void f_00140718(void);
void f_00140860(void);
void f_00140D38(void);
void f_00140E18(void);
void f_00141310(void);
void f_00141430(void);
void f_001415E8(void);
void f_001418C0(void);
void f_00141930(void);
void f_00141AA8(void);
void f_00141B08(void);

// Group B: TrailerMaster
void f_00174710(void);
void f_001747D8(void);
void f_00174860(void);
void f_00174A98(void);
void f_00174B20(void);
void f_00174BC0(void);
void f_00174C40(void);
void f_00174D28(void);
void f_00174DB8(void);
void f_00174FC0(void);
void f_00174FD8(void);
void f_00175150(void);
void f_00175190(void);

// Group C: Spring-Damper Tether & TrailerCar Chain/Hitch Detach/Reglue
void f_001AD7F8(void);
void f_001AE188(void);
void f_001AE2C8(void);
void f_001DAE68(void);
void f_001DB2B0(void);
void f_001DB2D8(void);
void f_001DB300(void);
void f_001DB360(void);
void f_001DB438(void);
void f_001DB9B0(void);
void f_001DB9E0(void);
void f_001DBCD8(void);

// Group D: 0x002149E8 (TrackRenderTeardown; legacy DetachTrailer hook symbol)
void f_002149E8(void);

#ifdef __cplusplus
}
#endif
