// What every file of src/decomp/ starts from: the words the ports are written in (lang.h), names for the places all
// modes share, and the entry of a port.
#pragma once

#include "../battle_layout.h"
#include "core/diff_harness.h"
#include "lang.h"

namespace decomp_lang {

constexpr int32_t kRaceClock = 0x3CDACC;       // seconds
constexpr int32_t kRaceTick = 0x3CDA8C;        // steps of the race so far
constexpr int32_t kRaceModeState = 0x4472C0;   // 2 = racing
constexpr int32_t kEventBits = 0x4472C4;       // which rules are on
constexpr int32_t kEventType = 0x3CF19C;
constexpr int32_t kReferee = 0x3CF194;         // 0 in lap races
constexpr int32_t kRefereeStarted = 0x3CF198;
constexpr int32_t kDamageScale = 0x3CF190;
constexpr int32_t kArena = 0x3CD580;
constexpr int32_t kHuntedCar = 0x3CD584;       // Gauntlet; mirrors hunt::Targets::lead()
constexpr int32_t kDetentionBus = 0x3CD8F4;    // mirrors hunt::Targets::lead()
constexpr int32_t kRaceLaps = 0x48501C;
constexpr int32_t kEventDeadline = 0x485394;
constexpr int32_t kPlayerSlot = 0x3C4194;
constexpr int32_t kDriverCount = 0x48522C;
// Tables that grew with the grid and moved.
constexpr int32_t kParticipantTable = battle_layout::kParticipantTable;
constexpr int32_t kDriverTable = battle_layout::kDriverTable;
constexpr int32_t kAiChaseTable = battle_layout::kAiChaseTable;
constexpr int32_t kContestOrder = battle_layout::kContestOrder;
constexpr int32_t kContestRankA = battle_layout::kContestRankA;
constexpr int32_t kContestRankB = battle_layout::kContestRankB;
constexpr int32_t kContestObjs = battle_layout::kContestObjs;

}  // namespace decomp_lang

// The game enters a port here: EOD_DIFF can run the original beside it.
#define DECOMP_PORT(address, flags) \
    extern "C" void f_##address##_orig(void); \
    extern "C" void f_##address(void) { EE_FUNC_CENSUS_ENTRY(0x##address##u); diff_run(0x##address##u, decomp_##address, f_##address##_orig, flags); }
// The same for a function whose f_ entry is native code around it, which calls port_ where the original stood.
#define DECOMP_PORT_INSIDE(address, flags) \
    extern "C" void f_##address##_orig(void); \
    extern "C" void port_##address(void) { EE_FUNC_CENSUS_ENTRY(0x##address##u); diff_run(0x##address##u, decomp_##address, f_##address##_orig, flags); }
// decomp_parity_test asks for a port by one name, whichever of the two it is.
#ifdef DECOMP_PARITY_TEST
#undef DECOMP_PORT
#undef DECOMP_PORT_INSIDE
#define DECOMP_PORT(address, flags) \
    extern "C" void f_##address##_orig(void); \
    extern "C" void f_##address(void) { diff_run(0x##address##u, decomp_##address, f_##address##_orig, flags); } \
    extern "C" void entry_##address(void) { f_##address(); }
#define DECOMP_PORT_INSIDE(address, flags) DECOMP_PORT(address, flags)
#endif
