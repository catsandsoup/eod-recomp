// decomp_battle_ai.h - Decompiled EE Battle Mode spawn table, respawn pose
// lookup, SELECT respawn delay gate, initial car grid placement, per-frame
// BattleMaster update, and AICar per-frame update from SLUS_209.10.
//
// Each entry point runs through diff_run() against its recompiled f_XXXXXXXX_orig()
// counterpart so EOD_DIFF can prove bit-exact equivalence while preserving all
// Battle bot, creator map spawn, online host respawn, and developer hooks in
// src/battle_bots.cpp, src/battle_driver.cpp, src/hle_dev_career.cpp, and
// src/netplay_session.cpp.
//
// Full instruction-level ledger & struct maps: docs/DECOMP_BATTLE_AI.md.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void eod_battle_001671E8(void);  // BattleCheckSelectRespawn (0x001671E8)
void eod_battle_001673B8(void);  // BattleLookupRespawnPose (0x001673B8)
void eod_battle_00167A88(void);  // BattleBuildSpawnTable (0x00167A88)
void eod_battle_00167C70(void);  // BattlePlaceInitialCars (0x00167C70)
void eod_battle_00167D58(void);  // BattleUpdate (0x00167D58)
void eod_battle_001A2D20(void);  // AICarUpdate (0x001A2D20)

#ifdef __cplusplus
}
#endif
