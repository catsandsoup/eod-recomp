# Wave 3 Contract (`SLUS_209.10` / `eod-recomp`)
BASE: `main@08886b3` (`197/11960` game fns, `src/mmo_entity_pools.cpp` lifted pools, Xbox `D:\eod-xbox\ghidra_out` in `tools/decomp_scaffold.py`).
LOCKED: Hybrid seq (3A+`w3b-mod-join-stream` -> 1.5 lock -> 3B) | Mod streaming=Download&Keep (offline-safe, no unrelated-mod join block) | Single events + 3-5 event Eves (SP slowmo/crash-orbit OFF online) | High-ping=momentum-preserving | Special roles=vanilla defaults + host options (pick/random/rotate/multi-Hearse/multi-Bus/friend-Chains) | Private lobbies (5-char room code + Sydney Oracle relay; clean core for 24/7 server).

## FR: Vehicle Interactions
- **FR-INT-1 Vehicle<->Vehicle**
  - Done: `CarApplySolvedContact(00189648)`, `CarApplyCollisionDamage(0018CA98)`, `CarSetDamage(0018AD20)`, `0019C110..0017B708`, `src/netplay_damage_detail.cpp`.
  - Targets: `CarCollisionResponse(00189B00/00189CD0)`, `CarSyncFromRigidBody(00189D08)`, `CarUpdateSmokeLevel(0017CF28)`, `CarTriggerTotaledState(0018C9E8)`, `CarDentBone(0018C6B8)`, `0018C990`(dirty panel vis commit), `ContestAwardDamageCredit(00202DA8)`, `ContestNotifyCarImpaired(001DA468)`.
  - Online: preserve momentum (no puppet vel clobber in `step_end`), bilateral impulse sync, parity for smoke `1..4`, totaled `10..12`, 157-bone `Bone.mvl` dents, 8 panels, 4 wheels, hit/kill credit.
- **FR-INT-2 Vehicle<->Trailer**
  - Done: `attached_trailer` (`src/netplay_car.cpp#L25-L39`), `DetachTrailer(002149E8)` decl (`src/mutator_native_bridge.cpp#L24`).
  - Targets: `TrailerMaster(00174710)`, `DetachTrailer(002149E8)`.
  - Online: sync `TRLR` (`rb_index=N+slot`) pose(`pos,rot_quat,lin_vel,ang_vel`), hitch intact/broken, detach, egg integrity.
- **FR-INT-3 Vehicle<->Chained**
  - Done: `WorldStepTick(00177718)`, broadphase/pools.
  - Targets: `RaceMaster(0013F3F0)` (`chain_race` ID `37`, flags `0x00008125`, pairs `(2k,2k+1)`, `6.5m` spring-damper).
  - Online: sync pairs, rest len, tension, break state; allow 2 humans paired without rubber-band spikes.
- **FR-INT-4 Vehicle<->Chicken/Explosives**
  - Done: `0017DA58..0017E8C0` (`src/decomp_chicken_weapon.cpp`), `src/netplay_chicken.h`.
  - Targets (3B): lift `g_WeaponRegistry(003CE3F8)` `16->64` & `SceneCreateCarAndWeapons(0020FD48)` remote attachment.

## FR: 26 Vanilla Events + Custom Modes (`ContestControllerFactory 0x001D97B0`)
- **Races** (`16,5,8,9,10,11,12,13,14,15,18,24,25,31` | `RaceMaster 0x0013F3F0`): host-sync lap, ckpt, dir-flip, flagpole bit, stop-box dwell, last-man mask.
- **Chain Race** (`37` | `RaceMaster 0x0013F3F0` flags `0x00008125`): LOCKED: host-sync pairs+tension+break; friend-pairable; if either car wrecks, BOTH immediately eliminated.
- **Trailer/Egg/Fig-8** (`2,4,6` | `TrailerMaster 0x00174710`): LOCKED: sync pose+hitch+egg; losing trailer immediately DNFs car.
- **Gauntlet** (`20` | `GauntletMaster 0x00147920`): LOCKED: default 1 Hearse + host pick/random/rotate/multi-Hearse (`N`); Hearses win if ANY finishes laps; runners win iff ALL Hearses wrecked; sync health/laps/credit.
- **Detention** (`35` | `DetentionMaster 0x00165D20`; `00165E10` done): LOCKED: default 1 Bus + host pick/random/rotate/multi-Bus (`netplay_hooks::detention_bus_slot`); sync timers/zones; Bus wreck/drop ends round immediately w/ points (no mid-round role TP).
- **Derbies/Push-Off/KO** (`30,32,33,1,7,17` | `KillDerbyMaster 0x0013F780`): host-sync alive/ring-out masks, kill/hit credit (`00202DA8`/`001DA468`), `60s` AFK wreck; no SP slow-mo.
- **Battle** (`36` | `BattleMaster 0x00167F30`; `decomp_battle_ai.cpp`/`decomp_battle_roster.cpp`): `kCapacity` `12->16`, `2s` SELECT respawn, host-confirmed `00166F48`/`001675C0`, chicken sync.
- **Soccer** (`21` | `SoccerMaster 0x0014B1F0`): host-sync ball pose/vel, last-touch slot, team A/B score, goal reset.
- **CTF/Downtown** (`34` | `CaptureMaster 0x001645B0`): host-sync carrier (`-1` loose), flag pos, `1.5s` immunity, score.
- **Wrangling** (`26` | `WrangleMaster 0x001597E8`): LOCKED: host-assign quarry (pick/random/rotate/AI) + capture timers/scores; Quarry wreck/drop ends round immediately w/ points (no mid-round role TP).
- **Red Rover** (`19` | `RaceMaster 0x0013F3F0` `'FootballMaster'`): sync wave, blocker/runner masks, crossing scores.
- **KingOfRing/Survival/P2P** (`22,28,23` | `0x00157AA8`, `0x001608F8`, `0x001523B0`): sync ring center/radius/timers, survival elim order, next-beacon index/coords.
- **Stunt/AccJump/Jump4Dough** (`27,29,3` | `0x0015C708`, `0x00145EE8`, `0x00145B78`): sync turn/simultaneous stunt telemetry & score table.
- **Free-Roam Hub** (`38` | `HomeMaster 0x0016EF58`): Stage-2 64p MMO AOI foundation.
- **Custom Modes** (BR, Infected, Fiesta | `src/battle_events.cpp`/`netplay_session.cpp`): LOCKED: host-authoritative rules streamed to guests (Download&Keep).

## FR: Lobby, Mod Streaming & SP Strip-Out
- **FR-LOB-1**: Drop `R_CONTENT` (`why==4`) block in `src/netplay_session.cpp#L1011-L1017`; allow join on matching exe/protocol version regardless of local `mods/`.
- **FR-LOB-2**: Extend `src/netplay_map_transfer.h` + `src/netplay_content.h` to stream host active custom maps/cars/gametypes/mods to guests in lobby; save to guest library for offline reuse (**Download&Keep**) without mutating personal offline config; never overwrite same-name local mod (tag version/source); lobby progress bar + host kick/skip.
- **FR-SP-1**: Bypass all SP time-scale/heavy-hit slow-mo, crash-orbit (`0x001D3FB8` + `kGlobalCrashOrbitSec 0x0048D280` in `src/decomp_hud_audio_cam.cpp#L174`), and cam lockouts online.
- **FR-SP-2**: Decompile `RaceDayDo(0x0011F640)`, contest loop `0x00114860`, `EventSetupSelectInitial(0x00120650)`, `SelectEvent(0x00120BE8)`, `GameDoSingle(0x002A2C98)`, 7-unique-chassis (`0x00123EE0`). Replace `MenuRun` spoofing & held-black fader (`0x003CDAB4`) in `src/session_start.cpp` with deterministic C++ state machine supporting single events & lockstep Career Eves (`EveHasMoreEvents 0x00120FB8`).

## Red-Team Rules (RT-1..RT-21, Locked)
- **RT-1**: Disconnect -> AI takes car until round end; reconnect/late-join -> spectate until next round.
- **RT-2**: Host disconnect/crash -> clean exit to main menu w/ `"Host disconnected"` (0 freezes/black screens).
- **RT-3**: Mod name clash -> keep both (version/source tag); lobby progress bar; host kick/skip stuck downloader.
- **RT-4**: Wrecked players spectate living cars (cycle); Battle respawns & stuck resets get `2.5s` ghosting.
- **RT-5**: Guests bring own Career garage & upgrades (read-only from save).
- **RT-6**: Multi-event Eve (3-5 rounds): auto-repair 100% between rounds, free car swap, never mutate SP Career save.
- **RT-7**: Finish countdown default `30s` (host: `15s`/`30s`/`60s`/Wait-for-All), `60s` Derby AFK wreck, host Kick in pause/lobby.
- **RT-8**: Multi-Hearse Gauntlet: Hearses win if ANY finishes, runners iff ALL wrecked. Detention/Wrangling: Bus/Quarry wreck/drop ends round immediately w/ points.
- **RT-9**: Chain: either car wrecked -> BOTH eliminated. Trailer: losing trailer -> immediate DNF.
- **RT-10**: Name tags occluded behind walls/hills (`src/netplay_names.cpp`); non-freezing live Pause overlay; proximity/lobby voice + quick text chat.
- **RT-11**: Shuffle full soundtrack in menus/lobbies; separate sliders (Music/SFX/Announcer/Voice); duck music during voice chat.
- **RT-12**: Modern UI handles all car/track/mode/mod/split-screen/lobby screens -> ZERO PS2 menu flashes (`0x002A75E0` Car, `0x002C7340` Track, `0x002C0BB8` Single/Multi, `0x0011F640` Eve Switcher, `0x002B7710` H2H Join), optional `"Classic PS2 Menus"` toggle.
- **RT-13**: Up to 2P local split-screen per PC online (`GameDoHeadToHead 0x002A3220` + dual local slots in `netplay_session.cpp`, replacing 1-human assumption in `src/session_start.cpp`).
- **RT-14**: BR: glowing shrinking danger ring + minimap + `"Players Left"` HUD + outside-ring DPS + optional pickups + last car wins.
- **RT-15**: Infected: `1`/N alpha w/ green aura/tag + speed boost; tag/wreck converts Survivor (`2s` flash); Survivors win on timer `0`, Infected win if all converted.
- **RT-16**: Halo-style saveable/shareable Custom Game presets (gravity%, speed%, knockback%, dmg%, weapons, reload, ring shrink, infection boost); Fiesta = between-round randomizer + `30s` HUD countdown popping synced modifiers (LowG/MoonBounce/TurboOverload/MegaChickens/SlipperyIce/GiantKnockback) + optional mid-race car swaps.
- **RT-17**: Unified Controller+KBM Online Hub: 5-char Room Codes, Recent/Saved Friends (1-click join), optional Public Lobby Browser toggle, Ready-Up + host `"Start Now"` / `5s` countdown.
- **RT-18**: Modern Post-Race Scoreboard (finish order, wrecks/kills, biggest hit, cumulative Eve pts), `15s` auto-continue in Eves or `"Back to Lobby"`/`"Rematch"` for single events.
- **RT-19**: Custom maps & presets integrated in normal lobby picker (thumbnail/name/author); auto-download&keep on join; single-file Discord export/import.
- **RT-20**: P1 KBM/Pad1 + P2 Pad2 `"Press A / Start to Join as P2"` in online lobby; 16:9 widescreen dual HUD + shared P1/P2 engine mix.
- **RT-21**: Never crash on bad packet or missing/corrupt mod -> clean fallback to lobby w/ plain-English reason, 1-click `"Copy Bug Report / Log"`, optional lightweight replays.

## NFR-1..NFR-7
- **NFR-1**: `EOD_DIFF` 0 mismatches & `EOD_HEAP_CHECK=1` 0 heap errors offline before merge.
- **NFR-2**: Keep `g_ram`/`config/hle.txt` (`diff_run`) ABI intact (Career, `mutator_native_bridge.cpp`, Battle Bots unbroken).
- **NFR-3**: `150-250ms` RTT momentum preservation, no brick-wall stops or teleport snaps.
- **NFR-4**: Lift `16`-car/`32`-entity caps (`src/netplay_car.cpp#L17-L48`), `BattleMaster::kCapacity` `12->16`, `g_WeaponRegistry(0x003CE3F8)` `16->64`.
- **NFR-5**: Pure rules/physics/protocol free of graphics/audio/UI deps -> linkable into `eod_headless_server_core`.
- **NFR-6**: Zero CLI flags, zero INI/JSON edits, zero port-forwarding; 100% native Controller+KBM GUI.
- **NFR-7**: Poka-Yoke frozen `src/netplay_protocol_v3.h`, strict single-owner files, automated headless verifier gates.

## Swarm Ownership & Execution Blueprint
### Strict File Ownership
- `src/netplay_protocol_v3.h`: `integrator` only (frozen Phase 1.5; read-only for Phase 2).
- `src/netplay_session.cpp`: `w3b-mod-join-stream` (Phase 1 surgical handshake/transfer hook) -> `integrator`/`w3b-sp-strip-events` (Phase 2). Other workers expose hooks in own files (`src/netplay_mod_stream.{h,cpp}`, `src/netplay_impacts.{h,cpp}`, `src/netplay_modes_sync.{h,cpp}`, `src/ui_online_hub.{h,cpp}`, `src/ui_mode_huds.{h,cpp}`, `src/audio_lobby_mix.{h,cpp}`, `src/netplay_safety.{h,cpp}`) and NEVER edit `src/netplay_session.cpp`.
- `src/session_start.cpp`: `w3b-sp-strip-events` (Phase 2) only.

### Phases
- **Phase 1**:
  1. `w3a-vehicle-interactions`: `00189B00`/`00189CD0`, `00189D08`, `0017CF28`, `0018C9E8`, `0018C6B8`, `0018C990`, `00202DA8`, `001DA468` + Halo live-trait hooks & `0020FD48` car-swap teardown.
  2. `w3a-session-slowmo-eve`: `0011F640`, `00114860`, `00120650`, `00120BE8`, `002A2C98`, `002A3220`, `002A75E0`, `002C7340`, `002C0BB8`, `002B7710`, `00123EE0`, heavy-hit slow-mo audit.
  3. `w3a-race-trailer-chain`: `RaceMaster(0013F3F0)` (incl. Chain/Red Rover), `TrailerMaster(00174710)`, `DetachTrailer(002149E8)`.
  4. `w3a-asymmetric-events`: `GauntletMaster(00147920)`, `DetentionMaster(00165D20)`, `KillDerbyMaster(0013F780)`, `SoccerMaster(0014B1F0)`, `CaptureMaster(001645B0)`, `WrangleMaster(001597E8)`, `00166F48`, `001675C0`.
  5. `w3b-mod-join-stream`: drop `R_CONTENT`, `src/netplay_mod_stream.{h,cpp}`, `netplay_map_transfer.h`/`netplay_content.h`, surgical `netplay_session.cpp` hooks (`0x40..0x47`).
- **Phase 1.5 (Protocol Lock)**: `integrator` freezes `src/netplay_protocol_v3.h` (`0x40+` non-overlapping) + `tools/tests/netplay_protocol_v3_test.cpp`.
- **Phase 2**:
  1. `w3b-latency-impacts` (`src/netplay_impacts.{h,cpp}`): 150-250ms interp, bilateral impacts, chicken blasts, damage/smoke/dent/panel/wheel parity.
  2. `w3b-sp-strip-events` (`src/session_start.cpp` + `src/netplay_session.cpp`): strip SP slowmo/pauses, deterministic single+Eve state machine, crash-proof lobby fallback.
  3. `w3b-modes-trailers-chains` (`src/netplay_modes_sync.{h,cpp}`): Trailer/Chain/Gauntlet/Detention/Derby/Soccer/CTF/Wrangling + BR/Infected/Fiesta + car swaps.
  4. `w3b-ui-hub-split` (`src/ui_online_hub.{h,cpp}`): Online Hub (`RT-17`), Modern UI Takeover + Classic toggle (`RT-12`), Scoreboard (`RT-18`), 2P split-screen join+HUD (`RT-13`,`RT-20`).
  5. `w3b-mode-huds-presets` (`src/ui_mode_huds.{h,cpp}`): BR/Infected/Fiesta HUDs, Halo preset editor, unified map/preset picker, Discord export/import (`RT-14..16`,`RT-19`).
  6. `w3b-audio-replays-safe` (`src/audio_lobby_mix.{h,cpp}`, `src/netplay_safety.{h,cpp}`): music shuffle + 4 volume sliders + voice ducking (`RT-11`), plain-English fallback + 1-click bug report + lightweight replays (`RT-21`).

### Phase 2 Mandatory Headless Verifier Gate
1. `netplay_protocol_v3_test`: `static_assert` ID uniqueness, struct sizes/offsets, binary round-trip.
2. `netplay_latency_loopback_test`: 200ms loopback collision & chicken-blast momentum preservation.
3. `netplay_fuzz_safety_test`: malformed/truncated/oversized packets & corrupt mod fuzz -> 0 crashes, clean fallback.
4. `ui_hub_zero_cli_test`: headless gamepad+KBM nav state-machine (host/join/P2/preset/post-race, 0 CLI flags).
