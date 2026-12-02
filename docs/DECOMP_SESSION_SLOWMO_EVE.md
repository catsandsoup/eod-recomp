# DECOMP_SESSION_SLOWMO_EVE (`decomp/w3a-session-slowmo-eve`)
FILES: `src/decomp_session_eve.{h,cpp}`, `tools/tests/decomp_session_eve_test.cpp` (CTest `DecompSessionEve`, `DecompSessionEve-hooks`)

## 1. EOD_DIFF-Wrapped (`config/hle.txt` `wrap`)
### Session / Eve / 2P Split / 7-Chassis Cap
- `0011F640` `eod_eve_0011F640` (`RaceDayDo`): audio snapshot/duck, race/playback transition, `0036E6F0` scene setup, cleanup.
- `00114860` `eod_eve_00114860` (`ContestRun`): HUD slot string save/restore, `0011F640` -> `00114358` (`RunRaceContest`) loop.
- `00120650` `eod_eve_00120650` (`EventSetupSelectInitial`): companion `diff_run` (wrapped in `session_start.cpp`; Phase 2 calls `eod_eve_00120650()`).
- `00120BE8` `eod_eve_00120BE8` (`SelectEvent`): `(*003C4BF8)->vtable[5](arg)`, `003C4BE8=1`.
- `002A2C98` `eod_eve_002A2C98` (`GameDoSingle`): `002A75E0` -> `002C7340` -> `00114860` / Quick Race.
- `002A3220` `eod_eve_002A3220` (`GameDoHeadToHead`, `RT-13`): `002B7710` -> car/garage/HUD setup -> `002A30B0` split loop.
- `00123B98` `eod_eve_00123B98` (`EveLoadContest`): houses `00123EE0` (`slti $v0,$s0,8`) 7-chassis cap; override via `eod_eve_set_unique_chassis_limit()` (def `7`, inert offline).

### Slow-Mo / Crash-Orbit / Blur / Pause (`FR-SP-1`, paired w/ `001D3FB8` in `decomp_race_lifecycle.cpp`)
No global `WorldStepTick` `dt` multiplier; 3 mechanisms:
- `00267310` `eod_eve_00267310` (`IncidentIsHumanCar`): checks `004A0CE8[0..004A0CEC)`.
- `00266AD8` `eod_eve_00266AD8` (`IncidentEvaluateAndTriggerCrashCam`): severity/dot/10s cooldown -> `004A0CD8=1`, `004A0CD4=clk+0.125s`.
- `00257630` `eod_eve_00257630` (`IncidentMonitorTick`): polls `004A0CD8`, fires `001D3FB8` when `clk>=004A0CD4`.
- `00176710` `eod_eve_00176710` (`RequestPhysicsPause`): `003CDAC8=1` (shared w/ pause menu; keep unblocked).
- `001766F8` `eod_eve_001766F8` (`RequestPhysicsUnpause`): `003CDAC8=2`.
- `001C6A50` `eod_eve_001C6A50` (`CrashOrbitCameraUpdate`): 3.0s orbit + `0023BD58` audio duck while `0048D280>=0`, then `0048D280=-999`, `001766F8`.
- `001D4078` `eod_eve_001D4078` (`CamSuppressCrashOrbitSet`): `003CE9C4=1`.
- `00190B00` `eod_eve_00190B00` (`CarCollisionHeavyHitTrigger`): `|impulse|^2>(0x6D?3000^2:4000^2)` -> `001D5420(0.8f)`.
- `001D5420` `eod_eve_001D5420` (`CamMotionBlurRequest`): `0048D288=fmax(cur,f12)`.
- `001D5438` `eod_eve_001D5438` (`CamMotionBlurStep`): `fmax(0.25f,0048D288)` for `00177400`.
ONLINE: `eod_eve_set_online_slowmo_bypass(1)` suppresses `00266AD8`/`00257630`/`001C6A50`/`00190B00`/`001D5420`/`001D5438` (leaves `00176710` intact; `0` offline).

## 2. Menu Entry Points (`RT-12` Zero-Flash)
Pre-answer/short-circuit before `MenuRun(00270C10)` submits geometry:
- `002A75E0` `int32 SinglePlayerCarSelectUpdate(u32 *out_car_idx, u32 a1_zero)` (`GameDoSingle`: `$a0=sp+0x1888,$a1=0`): calls `002A4FC8(0,out_car_idx,0)`; `!=0`->track select, `0`->exit.
- `002C7340` `int32 SinglePlayerTrackSelectUpdate(u32 *out_trk, u32 *out_evt, void *setup)` (`GameDoSingle`: `$a0=sp+0x1880,$a1=sp+0x1884,$a2=setup`): `!=0`->launch/contest, `0`->car select.
- `002C0BB8` `void ArcadeSingleOrMultiPromptScreen()` (caller `002C1150` `[002C0EB0]`): `003D7C24!=0` -> `002A0B10(&dlg)` before `00270C10(&dlg,-999,-999,1)`; `003C4190|=1` restored via `002C1870(saved,2)`. `MenuRun` ret: `1`->`002C1338()`->`002A2C98`; `4`->req `00335518()>=2` (else `00271D08`)->`002A3220`; `-1`->exit (`003D7C24=0`). Bypass `00270C10` w/ `003D7C24=0` to skip `s_and_m_lyt`/`s_and_m_m2v`.
- `002B7710` `int32 HeadToHeadJoinScreen(i32 *out_n, i32 *out_cars)` (`GameDoHeadToHead`: `$a0=sp+0x20,$a1=sp+0x10`): `003D7B0C!=0` clears `003D7B18[0x94]` & resets `0`; `003D7B10` -> `002A0B10` before `00270C10`; on `MenuRun==0`: `002B76F0()`, loop `i=0..003D7BA8-1` (stride `0x24` @ `003D7B18`) calling `0013D448`,`001193B0`,`00119410` -> `out_cars[i]`, `*out_n=003D7BA8`, `003D7AFC=(0013D460()==1 && 003C39D4==0)`, `003D7B00=00335110()`, `003D7B04=1`; ret `0`->`002A30B0`, `1`->cancel. `RT-13` bypass: populate `003D7B18[0..n-1]`, `003D7BA8=2`, call `002B76F0()`,`0012A260(2)`,`0013D448`,`001193B0`,`00119410`, set `out_cars`/`out_n`/`003D7AFC/B00/B04`, ret `0` (skips `rollcall_lyt`).
