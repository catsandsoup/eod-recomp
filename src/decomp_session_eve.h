#pragma once

#include <cstdint>

// Session / Eve lifecycle, 2P split-screen entry, 7-unique-chassis cap,
// heavy-hit slow-mo/pause audit, and exact menu entry-point ABI documentation
// for Wave 3 online racing (SLUS_209.10).
//
// Menu Screen Entry Points (for Phase 2 zero-flash RT-12 integration):
//   0x002A75E0  SinglePlayerCarSelectUpdate(uint32_t *out_car_idx, uint32_t a1_zero) -> int32_t
//                 Called by GameDoSingle (0x002A2C98). Returns nonzero to advance to event setup,
//                 0 to back out of GameDoSingle. (Already wrapped in config/hle.txt & session_start.cpp.)
//   0x002C7340  SinglePlayerTrackSelectUpdate(uint32_t *out_track_idx, uint32_t *out_event_idx, void *ui_ctx) -> int32_t
//                 Called by GameDoSingle (0x002A2C98). Writes selected track/event indices, returns
//                 nonzero to advance to car select, 0 to cancel. (Already wrapped in config/hle.txt & session_start.cpp.)
//   0x002C0BB8  ArcadeSingleOrMultiPromptScreen(void) -> void
//                 Action/Arcade menu screen. Runs MenuRun (0x00270C10) with prompt "single"/"multi":
//                 choice 1 calls GameDoSingle (0x002A2C98), choice 4 calls GameDoHeadToHead (0x002A3220)
//                 (requires >=2 pads via 0x00335518), choice -1 exits. Uses cleanup guard DAT_003d7c24
//                 (calls 0x002A0B10 when nonzero before next prompt) and sets/restores DAT_003c4190 bit 0.
//   0x002B7710  HeadToHeadJoinScreen(int32_t *out_player_count, int32_t *out_car_ids) -> int32_t
//                 Called by GameDoHeadToHead (0x002A3220) in a loop. Runs "rollcall_lyt" MenuRun:
//                 returns 0 to start split-screen session (writes *out_player_count = DAT_003d7ba8
//                 and out_car_ids[0..n-1], updates controller bindings & HUD slots 0..n-1, sets
//                 DAT_003d7afc / DAT_003d7b00 / DAT_003d7b04), or returns 1 to cancel back to menu.
//                 Uses DAT_003d7b0c (clears 0x3D7B18[0x94] on entry) and DAT_003d7b10 (calls 0x002A0B10).

#ifdef __cplusplus
extern "C" {
#endif

// ---- Session, Contest, Event & Split-Screen Entry Points ----
extern int g_contest_run_depth;  // > 0 inside ContestRun 0x114860 (an Eve's contest loop)
void eod_eve_0011F640(void);  // RaceDayDo
void eod_eve_00114860(void);  // ContestRun (contest race loop)
void eod_eve_00120650(void);  // EventSetupSelectInitial (companion to session_start.cpp wrap)
void eod_eve_00120BE8(void);  // SelectEvent
void eod_eve_002A2C98(void);  // GameDoSingle
void eod_eve_002A3220(void);  // GameDoHeadToHead (2P/4P split-screen entry, RT-13)
void eod_eve_00123B98(void);  // EveLoadContest (contains 0x00123EE0 7-unique-chassis cap)

// ---- Audited Heavy-Hit Slow-Mo / Time-Scale / Crash-Orbit / Physics-Pause Triggers ----
// (Companion to eod_race_001D3FB8 / StartCrashOrbitPause in decomp_race_lifecycle.cpp)
void eod_eve_00176710(void);  // RequestPhysicsPause (g_PauseRequest 0x003CDAC8 = 1)
void eod_eve_001766F8(void);  // RequestPhysicsUnpause (g_PauseRequest 0x003CDAC8 = 2)
void eod_eve_001D5420(void);  // CamMotionBlurRequest (g_CamMotionBlur 0x0048D288 = max(cur, f12))
void eod_eve_001D5438(void);  // CamMotionBlurStep (single-viewport chase/follow blur blend >= 0.25f)
void eod_eve_001D4078(void);  // CamSuppressCrashOrbitSet (DAT_003CE9C4 = 1)
void eod_eve_00190B00(void);  // CarCollisionHeavyHitTrigger (high-impulse -> 001D5420(0.8f) + audio)
void eod_eve_001C6A50(void);  // CrashOrbitCameraUpdate (3s wreck orbit cam + audio duck + unpause)
void eod_eve_00267310(void);  // IncidentIsHumanCar (local human car handle check)
void eod_eve_00266AD8(void);  // IncidentEvaluateAndTriggerCrashCam (arms 0x004A0CD8=1, +0.125s delay)
void eod_eve_00257630(void);  // IncidentMonitorTick (fires 001D3FB8 StartCrashOrbitPause when armed)

// ---- Wave 3 Phase 2 Runtime Control Hooks (Inert by Default Offline) ----
// When enable != 0, suppresses heavy-hit crash-cam triggers (00266AD8 / 00257630),
// crash-orbit camera/unpause updates (001C6A50), and heavy-hit camera blur spikes
// (00190B00 / 001D5420 / 001D5438) without blocking normal menu pause (00176710).
void eod_eve_set_online_slowmo_bypass(int enable);
int eod_eve_get_online_slowmo_bypass(void);

// Sets the unique chassis limit enforced at 0x00123EE0 inside EveLoadContest (00123B98).
// Default is 7 (PS2 EE `slti $v0, $s0, 8`, identical to original behavior offline).
void eod_eve_set_unique_chassis_limit(int32_t max_unique_chassis);
int32_t eod_eve_get_unique_chassis_limit(void);

#ifdef __cplusplus
}
#endif
