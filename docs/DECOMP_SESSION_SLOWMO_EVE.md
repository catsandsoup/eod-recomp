# Wave 3 Phase 1 Handoff: Session / Eve / Slow-Mo / Split-Screen & Menu Entry Points

Target branch: `decomp/w3a-session-slowmo-eve`
Source module: `src/decomp_session_eve.h`, `src/decomp_session_eve.cpp`
Unit test: `tools/tests/decomp_session_eve_test.cpp` (`CTest: DecompSessionEve`)

---

## 1. Decompiled & `EOD_DIFF`-Wrapped Functions (`config/hle.txt`)

### A. Session / Contest / Event / 2P Split-Screen / Chassis Cap
| Address | Symbol | HLE Status | Notes |
| --- | --- | --- | --- |
| `0x0011F640` | `eod_eve_0011F640` (`RaceDayDo`) | `wrap` | Audio snapshot/duck, race/playback transition, scene setup (`0x0036E6F0`), cleanup. |
| `0x00114860` | `eod_eve_00114860` (`ContestRun`) | `wrap` | HUD slot string save/restore, `RaceDayDo` (`0011F640`) -> `RunRaceContest` (`00114358`) loop. |
| `0x00120650` | `eod_eve_00120650` (`EventSetupSelectInitial`) | `wrap` (`session_start.cpp`) | Companion `diff_run` decomp in `decomp_session_eve.cpp`; Phase 2 calls `eod_eve_00120650()` from `session_start.cpp`. |
| `0x00120BE8` | `eod_eve_00120BE8` (`SelectEvent`) | `wrap` | Invokes `(*0x003C4BF8)->vtable[5](arg)` and sets `0x003C4BE8 = 1`. |
| `0x002A2C98` | `eod_eve_002A2C98` (`GameDoSingle`) | `wrap` | Car select (`002A75E0`) -> Track select (`002C7340`) -> Career/Contest (`00114860`) or Quick Race state machine. |
| `0x002A3220` | `eod_eve_002A3220` (`GameDoHeadToHead`) | `wrap` | Local 2P/4P split-screen entry (`RT-13`): `002B7710` join screen -> per-player car/garage/HUD setup -> `002A30B0` split-screen session loop. |
| `0x00123B98` | `eod_eve_00123B98` (`EveLoadContest`) | `wrap` | Houses `0x00123EE0` (`slti $v0, $s0, 8`) 7-unique-chassis cap. Runtime override via `eod_eve_set_unique_chassis_limit()` (default `7`, inert offline). |

### B. Heavy-Hit Slow-Mo / Time-Scale / Crash-Orbit / Physics-Pause Audit (`FR-SP-1`)
EoD does **not** use a global `WorldStepTick` `dt` multiplier for heavy-hit interruptions; single-player heavy-hit interruptions operate through three coupled mechanisms (paired with existing `0x001D3FB8` `StartCrashOrbitPause` in `src/decomp_race_lifecycle.cpp`):

| Address | Symbol | HLE Status | Mechanism |
| --- | --- | --- | --- |
| `0x00267310` | `eod_eve_00267310` (`IncidentIsHumanCar`) | `wrap` | Checks `0x004A0CE8[0 .. 0x004A0CEC)` local human car handles. |
| `0x00266AD8` | `eod_eve_00266AD8` (`IncidentEvaluateAndTriggerCrashCam`) | `wrap` | Collision severity/dot-product/10s-cooldown check -> sets `0x004A0CD8 = 1` and `0x004A0CD4 = clock + 0.125s`. |
| `0x00257630` | `eod_eve_00257630` (`IncidentMonitorTick`) | `wrap` | Polls `0x004A0CD8` and fires `0x001D3FB8` (`StartCrashOrbitPause`) once `clock >= 0x004A0CD4`. |
| `0x00176710` | `eod_eve_00176710` (`RequestPhysicsPause`) | `wrap` | Sets `g_PauseRequest` (`0x003CDAC8`) = `1`. Shared with pause menu; NOT suppressed directly when online. |
| `0x001766F8` | `eod_eve_001766F8` (`RequestPhysicsUnpause`) | `wrap` | Sets `g_PauseRequest` (`0x003CDAC8`) = `2`. |
| `0x001C6A50` | `eod_eve_001C6A50` (`CrashOrbitCameraUpdate`) | `wrap` | Runs 3.0s orbit camera & `0023BD58` audio duck while `0x0048D280 >= 0.0f`, then clears `0x0048D280 = -999.0f` and calls `001766F8`. |
| `0x001D4078` | `eod_eve_001D4078` (`CamSuppressCrashOrbitSet`) | `wrap` | Sets `DAT_003CE9C4` (`0x003CE9C4`) = `1` to block `CrashOrbitCameraUpdate`. |
| `0x00190B00` | `eod_eve_00190B00` (`CarCollisionHeavyHitTrigger`) | `wrap` | Computes `|impulse|^2 > (0x6D ? 3000^2 : 4000^2)` -> calls `001D5420(0.8f)`. |
| `0x001D5420` | `eod_eve_001D5420` (`CamMotionBlurRequest`) | `wrap` | Latches `g_CamMotionBlur` (`0x0048D288`) = `fmax_ps2(cur, f12)`. |
| `0x001D5438` | `eod_eve_001D5438` (`CamMotionBlurStep`) | `wrap` | Returns `fmax_ps2(0.25f, 0x0048D288)` for single-viewport chase/follow cameras (consumed by `0x00177400`). |

Phase 2 calls `eod_eve_set_online_slowmo_bypass(1)` while an online race is active. This cleanly suppresses crash-cam arming (`00266AD8`/`00257630`), crash-orbit camera/unpause (`001C6A50`), and heavy-hit camera motion-blur (`00190B00`/`001D5420`/`001D5438`) without interfering with pause-menu `00176710`, and remains `0` offline (`NFR-5`).

---

## 2. Menu Screen Entry Points (`RT-12` Zero-Flash Contract for Phase 2)

To eliminate PS2 screen flashes (`RT-12`), Phase 2 must short-circuit or pre-answer menu drivers **before** `MenuRun (0x00270C10)` submits a frame of geometry or swaps screens:

1. **`0x002A75E0` — `SinglePlayerCarSelectUpdate`** (`config/hle.txt`: already `wrap`; `src/session_start.cpp`)
   - **Signature**: `int32_t SinglePlayerCarSelectUpdate(uint32_t *out_car_idx, uint32_t a1_zero)`
   - **Caller**: `GameDoSingle (0x002A2C98)` (`$a0 = sp + 0x1888`, `$a1 = 0`).
   - **Behavior**: Calls `0x002A4FC8(0, out_car_idx, 0)`. Returns nonzero (`$v0 != 0`) to advance to track select, `0` to exit `GameDoSingle`.

2. **`0x002C7340` — `SinglePlayerTrackSelectUpdate`** (`config/hle.txt`: already `wrap`; `src/session_start.cpp`)
   - **Signature**: `int32_t SinglePlayerTrackSelectUpdate(uint32_t *out_track_idx, uint32_t *out_event_idx, void *event_setup_ctx)`
   - **Caller**: `GameDoSingle (0x002A2C98)` (`$a0 = sp + 0x1880`, `$a1 = sp + 0x1884`, `$a2 = event_setup`).
   - **Behavior**: Populates track/event selection state; returns nonzero (`$v0 != 0`) to proceed into event launch/contest loop, `0` to return to car select.
   - **Note for Phase 2**: Returning `0` cleanly exits back to the previous menu; pre-answering cleanly before `0x00270C10` inside `0x002C7340` and `0x002A75E0` prevents a single rendered menu frame.

3. **`0x002C0BB8` — `ArcadeSingleOrMultiPromptScreen`** (`void ArcadeSingleOrMultiPromptScreen(void)`)
   - **Caller**: `0x002C1150` (`[0x002C0EB0]`).
   - **Internal State Guards**:
     - `DAT_003d7c24`: when nonzero at loop top, invokes `0x002A0B10(&dialog)` to tear down prior prompt geometry before calling `MenuRun (0x00270C10, &dialog, -999, -999, 1)`.
     - `DAT_003c4190`: bit `0` saved/forced `|= 1` while active, restored via `0x002C1870(saved, 2)`.
   - **Choice Dispatch (`MenuRun` return in `lVar1`)**:
     - `1` ("single"): calls `0x002C1338()` -> `GameDoSingle (0x002A2C98)` -> `0x002C1870`.
     - `4` ("multi"): requires `0x00335518() >= 2` pads (else error modal `0x00271D08`), then calls `GameDoHeadToHead (0x002A3220)` -> `0x002C1870`.
     - `-1`: exits back to main menu (`DAT_003d7c24 = 0`).
   - **Zero-flash bypass**: Dispatching directly to `GameDoSingle (0x002A2C98)` or `GameDoHeadToHead (0x002A3220)` (or skipping `0x00270C10` while keeping `DAT_003d7c24 = 0` so `0x002A0B10` never fires) avoids drawing `s_and_m_lyt` / `s_and_m_m2v`.

4. **`0x002B7710` — `HeadToHeadJoinScreen`** (`int32_t HeadToHeadJoinScreen(int32_t *out_player_count, int32_t *out_car_ids)`)
   - **Caller**: `GameDoHeadToHead (0x002A3220)` (`$a0 = &n_players` at `sp + 0x20`, `$a1 = car_ids[4]` at `sp + 0x10`).
   - **Internal State Guards & Outputs**:
     - `DAT_003d7b0c`: when nonzero on entry, clears `0x003D7B18` (`0x94` bytes) and resets `DAT_003d7b0c = 0`.
     - `DAT_003d7b10`: cleanup guard calling `0x002A0B10` before `MenuRun (0x00270C10, ..., -999, -999, 1)`; updated to `(lVar2 != 1)`.
     - On confirm (`MenuRun == 0`): calls `0x002B76F0()`, iterates `i = 0 .. DAT_003d7ba8 - 1` (stride `0x24` at `0x003D7B18`) calling `0x0013D448`, `0x001193B0`, `0x00119410` and writing `out_car_ids[i]`, writes `*out_player_count = DAT_003d7ba8`, sets `DAT_003d7afc` (based on `0x0013D460() == 1 && DAT_003c39d4 == 0`), `DAT_003d7b00 = 0x00335110()`, `DAT_003d7b04 = 1`.
     - **Return value (`$v0`)**: `0` = proceed to launch split-screen session (`GameDoHeadToHead` configures HUD/cars and enters `0x002A30B0`); `1` = cancel back out of `GameDoHeadToHead`.
   - **Zero-flash bypass (`RT-13` 2P split-screen online)**: Bypassing `MenuRun` inside `0x002B7710`, populating `DAT_003d7b18[0..n-1]`, `DAT_003d7ba8 = n` (`n = 2`), calling `0x002B76F0()` / `0x0012A260(n)` / `0x0013D448` / `0x001193B0` / `0x00119410` and setting `out_car_ids[]`, `*out_player_count`, `DAT_003d7afc/b00/b04`, then returning `0` launches local 2P split-screen with zero PS2 `rollcall_lyt` flash.
