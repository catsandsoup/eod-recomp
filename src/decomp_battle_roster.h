// decomp_battle_roster.h - Behaviorally exact C++ decompilation of SLUS_209.10's
// battle roster, event table loader, kill feed, and scene vehicle/weapon factory:
//
//   0x001244A8  EveLoadContests               (wrapped in src/battle_events.cpp)
//   0x0012C158  RosterBuildEventParticipants  (wrapped in src/battle_bots.cpp)
//   0x001116E0  RosterResolveCarDescriptions  (wrapped in src/battle_bots.cpp)
//   0x00119428  HudGetParticipantDisplayName  (wrapped in src/battle_bots.cpp)
//   0x00166B50  BattleDrawKillMessages        (wrapped in src/battle_bots.cpp)
//   0x0020FD48  SceneCreateCarAndWeapons      (wrapped in src/battle_bots.cpp)
//
// Each entry point runs through diff_run() against its recompiled f_XXXXXXXX_orig()
// counterpart so EOD_DIFF proves bit-exact equivalence while preserving all
// Battle (4 AI / 8 AI), custom-map, mutator, and online netplay hooks.
#pragma once

#include "battle_layout.h"
#include <cstdint>

namespace decomp_battle {

// ---- Global guest addresses (SLUS_209.10) ----
inline constexpr uint32_t kCurrentGameModeAddr   = 0x003C4C04u; // int32_t active game mode ID
inline constexpr uint32_t kGameModeTableAddr     = 0x003C4C08u; // 5 x 20-byte mode descriptor rows
inline constexpr uint32_t kGameModeTableCount    = 5u;
inline constexpr uint32_t kGameModeRowStride     = 0x14u;       // {mode_id, name_ptr, ..., default_enable}

inline constexpr uint32_t kEveTableCountAddr     = 0x003C4CF4u; // int32_t loaded Eve count (max 40)
inline constexpr uint32_t kEveTableAddr          = 0x003C4D08u; // Eve entries, stride 0x84
inline constexpr uint32_t kEveEntryStride        = 0x84u;

inline constexpr uint32_t kMyoEveTableCountAddr  = 0x003C93A8u; // int32_t loaded MYO Eve count (max 40)
inline constexpr uint32_t kMyoEveTableAddr       = 0x003C93B0u; // MYO Eve entries, stride 0x88
inline constexpr uint32_t kMyoEveEntryStride     = 0x88u;
inline constexpr uint32_t kMyoEveTailFlagOffset  = 0x84u;       // cleared to 0 after parse
inline constexpr int32_t  kMaxEves               = 40;

inline constexpr uint32_t kRosterHumanCapTable   = 0x003F0910u; // int32_t[4] max cars by human count (1..4)
inline constexpr uint32_t kProfileNameTableAddr  = 0x00437F9Cu; // 4 x 18-byte human profile names
inline constexpr uint32_t kProfileNameStride     = 0x12u;

inline constexpr uint32_t kCarTypeFactoryTable   = 0x003D1A98u; // {factory_a, car_type, factory_b}[], 0-term
inline constexpr uint32_t kCarTypeFactoryStride  = 0x0Cu;

inline constexpr uint32_t kSceneCarScratchBuf    = 0x00495200u; // "Create car %i" progress string buffer
inline constexpr uint32_t kSceneCarList1Count    = 0x00495CACu; // int32_t primary visual car list count
inline constexpr uint32_t kSceneCarList2Count    = 0x00495CB0u; // int32_t secondary visual car list count
inline constexpr uint32_t kSceneCarList1Ptr      = 0x00495CB4u; // uint32_t* primary visual car array
inline constexpr uint32_t kSceneCarList2Ptr      = 0x00495CB8u; // uint32_t* secondary visual car array

// ---- Session description & participant record layout ----
inline constexpr uint32_t kDescOffHeader         = 0x00Cu; // passed to finalize f_00112408
inline constexpr uint32_t kDescOffRecords        = 0x02Cu; // CarDescription[] base
inline constexpr uint32_t kDescOffCarCount       = battle_layout::setup_off(0x98Cu); // int32_t participant count (records + 2400)
inline constexpr uint32_t kDescOffEventType      = battle_layout::setup_off(0x9A4u); // int32_t event type bitmask / ID
inline constexpr uint32_t kDescOffGhostOrder     = battle_layout::setup_off(0x9A8u); // int32_t 0 = ghost before trailers, nonzero = after
inline constexpr uint32_t kDescOffHasGhost       = battle_layout::setup_off(0x9B4u); // int32_t nonzero to append GhostCar

inline constexpr uint32_t kCarRecordStride       = 0x78u;  // 120 bytes per CarDescription
inline constexpr uint32_t kCarOffType            = 0x00u;  // CarType (0x50=Human, 0x51=AI, 0x53=Ghost, ...)
inline constexpr uint32_t kCarOffDriverName      = 0x04u;  // char[64] driver display name
inline constexpr uint32_t kCarOffVehicleName     = 0x44u;  // char[32] vehicle name
inline constexpr uint32_t kCarOffReserved64      = 0x64u;  // cleared to 0
inline constexpr uint32_t kCarOffDriverId        = 0x68u;  // int32_t driver ID
inline constexpr uint32_t kCarOffVehicleId       = 0x6Cu;  // int32_t vehicle ID
inline constexpr uint32_t kCarOffPadFlags        = 0x70u;  // bits[1:0] pad slot, bit 2 = special flag
inline constexpr uint32_t kCarOffVehicleClass    = 0x71u;  // byte copied from vehicle info +0x38
inline constexpr uint32_t kCarOffFlags72         = 0x72u;  // cleared to 0
inline constexpr uint32_t kCarOffFlags73         = 0x73u;  // cleared to 0
inline constexpr uint32_t kCarOffVehicleParam    = 0x74u;  // word copied from vehicle info +0x48

// CarType constants
inline constexpr uint32_t kCarTypeHuman          = 0x50u;
inline constexpr uint32_t kCarTypeAi             = 0x51u;
inline constexpr uint32_t kCarTypeGhost          = 0x53u;
inline constexpr uint32_t kCarTypePaceCar        = 0x54u;
inline constexpr uint32_t kCarTypeWrecker        = 0x55u;
inline constexpr uint32_t kCarTypeTrailer        = 0x56u;

// Kill-message queue layout (0x00166B50)
inline constexpr uint32_t kKillQueueEntryStride  = 0x0Cu;  // {const char* fmt, int32_t other_slot, ...}
inline constexpr uint32_t kKillQueueOffHead      = 0x30u;  // int32_t head index
inline constexpr uint32_t kKillQueueOffTail      = 0x34u;  // int32_t tail index

}  // namespace decomp_battle

#ifdef __cplusplus
extern "C" {
#endif

void eod_battle_001244A8(void);  // EveLoadContests (0x001244A8)
void eod_battle_0012C158(void);  // RosterBuildEventParticipants (0x0012C158)
void eod_battle_001116E0(void);  // RosterResolveCarDescriptions (0x001116E0)
void eod_battle_00119428(void);  // HudGetParticipantDisplayName (0x00119428)
void eod_battle_00166B50(void);  // BattleDrawKillMessages (0x00166B50)
void eod_battle_0020FD48(void);  // SceneCreateCarAndWeapons (0x0020FD48)

#ifdef __cplusplus
}
#endif
