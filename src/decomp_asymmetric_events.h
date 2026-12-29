// decomp_asymmetric_events.h - Behaviorally exact, portable C++ decompilation
// of SLUS_209.10's asymmetric event controllers and remaining BattleMaster
// lifecycle callees (Wave 3A: w3a-asymmetric-events):
//
//   0x00147920  GauntletMaster::GauntletMaster      (event 20)
//   0x00165D20  DetentionMaster::DetentionMaster    (event 35; complements 0x00165E10)
//   0x0013F780  KillDerbyMaster::KillDerbyMaster    (events 1, 7, 17, 30, 32, 33)
//   0x0014B1F0  SoccerMaster::SoccerMaster          (event 21)
//   0x001645B0  CaptureMaster::CaptureMaster        (event 34)
//   0x001597E8  WrangleMaster::WrangleMaster        (event 26)
//   0x00166F48  BattleMaster::participantKilled     (event 36)
//   0x001675C0  BattleMaster::respawn               (event 36)
//
// Each entry point is registered as `wrap` in config/hle.txt and runs through
// diff_run() against its recompiled f_XXXXXXXX_orig() counterpart so EOD_DIFF
// proves bit-exact equivalence while keeping pure controller layouts free of
// graphics/audio/UI dependencies (NFR-5).
#pragma once

#include "battle_layout.h"
#include "hunt_targets.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace decomp_asymmetric {

// ---- Shared session/contest description layout (SLUS_209.10) ----
inline constexpr uint32_t kDescOffRecords          = 0x02Cu;  // CarDescription[16], stride 0x78
inline constexpr uint32_t kDescOffCarCount         = battle_layout::setup_off(0x98Cu);  // int32_t participant count (records + 2400)
inline constexpr uint32_t kDescOffTrackHandle      = battle_layout::setup_off(0x9B8u);  // int32_t passed to WrangleMaster setup (2488)
inline constexpr uint32_t kDescOffValHandle        = battle_layout::setup_off(0x9D0u);  // int32_t VAL/event config handle (2512)
inline constexpr uint32_t kCarRecordStride         = 0x78u;   // 120 bytes per CarDescription
inline constexpr uint32_t kCarTypeHuman            = 0x50u;   // Human driver CarType
inline constexpr uint32_t kCarTypeAi               = 0x51u;   // AI driver CarType

// ---- GauntletMaster (0x00147920, size 0x18, vtable 0x003F4B08) ----
inline constexpr uint32_t kGauntletMasterSize      = 0x18u;
inline constexpr uint32_t kGauntletVtableAddr      = 0x003F4B08u;
inline constexpr uint32_t kGauntletSlotAddr        = 0x003CD584u; // int32_t Hearse/target slot (-1 if none)
inline constexpr uint32_t kGauntletDefaultLapsAddr = 0x003CDA8Cu; // int32_t copied to master + 0x10
inline constexpr uint32_t kGauntletOffState        = 0x04u;       // initialized to 3
inline constexpr uint32_t kGauntletOffCount        = 0x08u;       // participant count
inline constexpr uint32_t kGauntletOffParam10      = 0x10u;       // copied from kGauntletDefaultLapsAddr
inline constexpr uint32_t kGauntletOffParam14      = 0x14u;       // cleared to 0

// ---- DetentionMaster (0x00165D20, size 0x24, vtable 0x003F7448) ----
inline constexpr uint32_t kDetentionMasterSize     = 0x24u;
inline constexpr uint32_t kDetentionVtableAddr     = 0x003F7448u;
inline constexpr uint32_t kDetentionBusSlotAddr    = 0x003CD8F4u; // int32_t Bus slot (-1 if none)
inline constexpr uint32_t kDetentionOffTablePtr    = 0x04u;       // participant array (count * 16 bytes)
inline constexpr uint32_t kDetentionOffCount       = 0x08u;       // participant count
inline constexpr uint32_t kDetentionOffState0C     = 0x0Cu;       // cleared to 0 before 0x00165E10
inline constexpr uint32_t kDetentionOffState20     = 0x20u;       // cleared to 0 before 0x00165E10

// ---- KillDerbyMaster (0x0013F780, grown from native 0x5C4, vtable 0x003F3DF0) ----
inline constexpr uint32_t kKillDerbyMasterSize     = battle_layout::kKillDerbySize;
inline constexpr uint32_t kKillDerbyVtableAddr     = 0x003F3DF0u;
inline constexpr uint32_t kKillDerbyMasterPtrAddr  = 0x003CD57Cu; // KillDerbyMaster*
inline constexpr uint32_t kKillDerbyBoundIdAddr    = 0x003CD580u; // int32_t "bound" handle
inline constexpr uint32_t kKillDerbyBoundCenterAddr= 0x003CD208u; // 8-byte XZ center from "bound"
inline constexpr uint32_t kKillDerbyOffRingoutId   = 0x004u;      // "ringout" handle
inline constexpr uint32_t kKillDerbyOffRecords     = 0x038u;      // per-car records, stride 0x48
inline constexpr uint32_t kKillDerbyRecordStride   = 0x48u;
inline constexpr uint32_t kKillDerbyOffCount       = battle_layout::kKillDerbyTail + 0x00u; // participant count (native 0x5A8)
inline constexpr uint32_t kKillDerbyOffState5B0    = battle_layout::kKillDerbyTail + 0x08u; // cleared to 0 (native 0x5B0)
inline constexpr uint32_t kKillDerbyOffHumanCount  = battle_layout::kKillDerbyTail + 0x10u; // human participant count (native 0x5B8)

// ---- SoccerMaster (0x0014B1F0, size 0xF18, vtable 0x003F5238) ----
inline constexpr uint32_t kSoccerMasterSize        = 0xF18u;
inline constexpr uint32_t kSoccerVtableAddr        = 0x003F5238u;
inline constexpr uint32_t kSoccerMasterPtrAddr     = 0x003CD5BCu; // SoccerMaster*
inline constexpr uint32_t kSoccerBallEntityAddr    = 0x003CD5C0u; // active soccer ball object
inline constexpr uint32_t kSoccerBallHandleAddr    = 0x003CD5C4u; // ball spawn config handle
inline constexpr uint32_t kSoccerOffCarsPerTeam    = 0x004u;
inline constexpr uint32_t kSoccerOffAssignedHumans = 0x008u;
inline constexpr uint32_t kSoccerOffOverAndBack    = 0x00Cu;
inline constexpr uint32_t kSoccerOffTimeLimit      = 0x010u;      // float seconds (default 180.0f)
inline constexpr uint32_t kSoccerOffBallSpawnPos   = 0x014u;      // Vec3
inline constexpr uint32_t kSoccerOffFieldCenter    = 0x024u;      // Vec2
inline constexpr uint32_t kSoccerOffBoundId        = 0x020u;      // "bound" handle (32)
inline constexpr uint32_t kSoccerOffFieldWidth     = 0x0C0u;      // field width (0x24 + 156)
inline constexpr uint32_t kSoccerOffTeam0          = 0x0C4u;      // Team struct, stride 0x6F0
inline constexpr uint32_t kSoccerTeamStride        = 0x6F0u;
inline constexpr uint32_t kSoccerSpawnSlotStride   = 0x15Cu;
inline constexpr uint32_t kSoccerOffFinalFlag      = 0xF04u;      // cleared to 0 (3844)

// ---- CaptureMaster (0x001645B0, size 0x8860, vtable 0x003F7238) ----
inline constexpr uint32_t kCaptureMasterSize       = 0x8860u;
inline constexpr uint32_t kCaptureVtableAddr       = 0x003F7238u;
inline constexpr uint32_t kCaptureOffBoundCount    = 0x0004u;
inline constexpr uint32_t kCaptureOffBoundCenters  = 0x0008u;     // Vec2[N]
inline constexpr uint32_t kCaptureOffTailBase      = 0x8000u;
inline constexpr uint32_t kCaptureOffTabPtr        = 0x802Cu;     // count * 12 bytes
inline constexpr uint32_t kCaptureOffTabCount      = 0x8030u;
inline constexpr uint32_t kCaptureOffStartPoint    = 0x8048u;     // 8-byte XZ start point
inline constexpr uint32_t kCaptureOffState885C     = 0x885Cu;     // set to 0x10 at end of ctor

// ---- WrangleMaster (0x001597E8, native size 0x60, grown: battle_layout kWrangleTargets, vtable 0x003F5E28) ----
inline constexpr uint32_t kWrangleMasterSize       = battle_layout::kWrangleMasterSize;  // native 0x60
inline constexpr uint32_t kWrangleVtableAddr       = 0x003F5E28u;
inline constexpr uint32_t kWrangleMasterPtrAddr    = 0x003CD738u; // WrangleMaster*
inline constexpr uint32_t kWrangleBoundCenterAddr  = 0x003CD730u; // 8-byte XZ center from "bound"
inline constexpr uint32_t kWrangleBoundIdAddr      = 0x003CD73Cu; // "bound" handle
inline constexpr uint32_t kWrangleOffTabPtr        = 0x1Cu;       // count * 12 bytes (28)
inline constexpr uint32_t kWrangleOffCount         = 0x20u;       // participant count (32)
inline constexpr uint32_t kWrangleOffState24       = 0x24u;       // cleared to 0 (36)
inline constexpr uint32_t kWrangleOffGizmoStart    = 0x28u;       // 8-byte XZ (40)
inline constexpr uint32_t kWrangleOffWranglerStart = 0x30u;       // 8-byte XZ (48)
inline constexpr uint32_t kWrangleOffDirXZ         = 0x38u;       // normalized XZ dir (56, 60)
inline constexpr uint32_t kWrangleOffAiFlag        = 0x50u;       // difficulty >= 2 (80)
inline constexpr uint32_t kWrangleOffState54       = 0x54u;       // cleared to 0 (84)
inline constexpr uint32_t kWrangleOffTimeLimit     = 0x58u;       // float: 60 / 45 / 30s (88)
inline constexpr uint32_t kWrangleOffRingoutId     = 0x5Cu;       // "ringout" handle or 0 (92)

// ---- BattleMaster kill/respawn offsets (0x00166F48, 0x001675C0) ----
inline constexpr uint32_t kBattleSimTimeAddr       = 0x003CDACCu; // float current race time
inline constexpr uint32_t kBattleVictimFmtTblAddr  = 0x003CD900u; // 2 victim kill-feed format ptrs
inline constexpr uint32_t kBattleKillFmtTblAddr    = 0x003CD908u; // 3 killer kill-feed format ptrs
inline constexpr uint32_t kBattleSuicideFmtTblAddr = 0x003CD918u; // 1 suicide kill-feed format ptr
inline constexpr uint32_t kBattlePartStride        = 0x50u;
inline constexpr uint32_t kBattlePartDeadOff       = 0x458u;      // 1112
inline constexpr uint32_t kBattlePartDeathTimeOff  = 0x45Cu;      // 1116
inline constexpr uint32_t kBattlePartKillsOff      = 0x460u;      // 1120
inline constexpr uint32_t kBattlePartDeathsOff     = 0x464u;      // 1124
inline constexpr uint32_t kBattlePartPenaltiesOff  = 0x468u;      // 1128
inline constexpr uint32_t kBattlePartMsgQueueOff   = 0x46Cu;      // 1132

// ---- Shared EventMaster pointer (SLUS_209.10) ----
inline constexpr uint32_t kEventMasterPtrAddr      = 0x003CF194u; // g_EventMaster*

// ---- Soccer inline slot capacity ----
inline constexpr uint32_t kSoccerInlineSlotsPerTeam = 5u;

// ---- Who is hunted (header-only inline so hle_lod.cpp / tests have zero extra link deps) ----
inline hunt::Targets &gauntlet_hunt() { static hunt::Targets t; return t; }
inline hunt::Targets &detention_hunt() { static hunt::Targets t; return t; }
struct SoccerExtraSlot {
    int32_t participant_slot = -1;
    uint32_t team = 0;
    uint32_t desc_rec = 0;
};
inline std::vector<SoccerExtraSlot> &soccer_extra_slots() {
    static std::vector<SoccerExtraSlot> v;
    return v;
}
inline int32_t &soccer_ball_count() {
    static int32_t n = 1;
    return n;
}
inline void clear_multitarget_state() {
    gauntlet_hunt().clear();
    detention_hunt().clear();
    soccer_extra_slots().clear();
    soccer_ball_count() = 1;
}
inline int32_t gauntlet_target_count() { return gauntlet_hunt().count(); }
inline int32_t detention_target_count() { return detention_hunt().count(); }
inline bool is_gauntlet_target(int32_t slot) { return gauntlet_hunt().has(slot); }
inline bool is_detention_target(int32_t slot) { return detention_hunt().has(slot); }

}  // namespace decomp_asymmetric

#ifdef __cplusplus
extern "C" {
#endif

void f_00147920(void);  // GauntletMaster::GauntletMaster
void f_00147AF0(void);  // GauntletAI::isTargetSlot
void f_00147BF8(void);  // GauntletAI::reset
void f_00147CD0(void);  // GauntletAI::driveCar
void f_00149AD8(void);  // GauntletMaster::finalResults
void f_00149D38(void);  // GauntletMaster::drawHud
void f_00149E20(void);  // GauntletMaster::hudFlags
void f_00149E58(void);  // GauntletMaster::resultMessage
void f_00165F58(void);  // DetentionMaster::drawHud
void f_001660A0(void);  // DetentionMaster::resultMessage
void f_001662B8(void);  // DetentionMaster::finalResults
void f_00166918(void);  // DetentionMaster::hudFlags
void f_00166A38(void);  // DetentionMaster::score
void f_00149A10(void);  // GauntletMaster::HasFlashingLight
void f_00149BF8(void);  // GauntletMaster::dmgScale
void f_00149C20(void);  // GauntletMaster::spawnPose
void f_00149F08(void);  // GauntletMaster::canFinish
void f_00149F90(void);  // GauntletMaster::update
void f_0014A0E8(void);  // GauntletMaster::checkState
void f_00165D20(void);  // DetentionMaster::DetentionMaster
void f_00165E88(void);  // DetentionMaster::spawnOrRole
void f_00165F08(void);  // DetentionMaster::isHunter
void f_00166468(void);  // DetentionMaster::dmgScale
void f_00166480(void);  // DetentionMaster::spawnPose
void f_00166708(void);  // DetentionMaster::update
void f_0013F780(void);  // KillDerbyMaster::KillDerbyMaster
void f_0014B1F0(void);  // SoccerMaster::SoccerMaster
void f_001645B0(void);  // CaptureMaster::CaptureMaster
void f_001597E8(void);  // WrangleMaster::WrangleMaster
void f_00159B60(void);  // WrangleComputeSlotRole
void f_00164E60(void);  // CaptureMaster::update (match clock / flags to win)
void f_00166F48(void);  // BattleMaster::participantKilled
void f_001675C0(void);  // BattleMaster::respawn
void f_001DA018(void);  // EventMaster::HasFlashingLight dispatch

#ifdef __cplusplus
}
#endif
