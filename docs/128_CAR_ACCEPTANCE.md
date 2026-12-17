# 128-car grids: acceptance criteria (agent doc)
Owner rule (2026-12-15): every map × every mode × every career event runs 1–128 cars (any human/AI mix, local 1–4 humans, online remote humans) with no crash, no stall, full detail. Any cap < 128 anywhere = FAIL. UI unchanged.

## Matrix
- Maps (disc `DATA/TRACKS`): AFTON(Woodly) ANOKA BAXTER BEMIDJI DENNISON DUNDAS EAGAN GILROY HASTINGS HOMEBASE KENYON MANKATO SPRING_1 WELCH (+EMPTYT_1 only with creator spawns, `src/session_start.cpp:192`). Custom: `mods/maps/*.eodmap`.
- Modes: every contest the runtime catalog lists per track (`session_catalog::refresh`, `src/session_start.cpp:476`; dump `EOD_CATALOG_DUMP=1` → `[CATALOG] track`). Classes by `event_type & 0xFF` (`src/match_rules.h:113`): Race, Derby group (1,3,7,17,19,22,27–30,32,33), Gauntlet 20, Soccer 21, Wrangling 26, Capture/Downtown 34, Detention 35, Battle 36; trailer flag `&0x800`; Chain 37; party presets `src/mutator_presets.h:14`.
- Career: every Eve/contest via `EOD_CAREER_EVE` / direct start `eve=`.
- Grid sizes per cell: 1, 2, 20, 21, 64, 127 AI + 1 human; 2–4 local humans + fill; online 2-instance loopback with fill.

## Per-cell PASS criteria (all measured, from the run log)
1. Spawn: `[grid] start` (src/battle_driver.cpp `race_census`) shows `bodies == 1 + ai` requested (or 128 for fill), `live == bodies`, `nan == 0`, `spawn_overlaps == 0`. No car spawned under ground / in a wall (live lines: no car NaN, no mass wreck in first 5 s).
2. Run: ≥ 60 s sim (or event end) with no `FATAL`, no `game panic`, no crash dump, process exit 0.
3. Motion: by 20 s, `moving >= 0.8 * bodies` in race classes (AI actually drives); derby/battle: damage events occur.
4. Pace: `fps:` game frames/s ≥ 59 at 60 Hz pacing; EE busy < 100%; uncapped target 120+ (`EOD_TARGET_FPS`) on windowed run.
5. Limits: no `[limit]` line reporting high-water > capacity for any pool.
6. Rules: mode logic covers every slot (results/awards list all cars; scoring/teams/targets for slots ≥ 20).
7. Transitions (owner 2026-12-15): Unified UI hub → race start via the real menu path (not only `EOD_DIRECT_START`, use `EOD_MENU_SCRIPT`/`EOD_PAD_SCRIPT`), race finish → hub, quit mid-race → hub, career start/exit, restart, split-screen; all at 128 cars, no legacy menu, no hang/leak across 3 consecutive races.
8. Evidence (owner 2026-12-15): one rendered screenshot per track × mode during the race (windowed render, `EOD_SCREENSHOT_AT`/`EOD_SCREENSHOT_DIR`, HUD on) showing the minimap with all 128 car markers and the pack on screen in front of the player. Keep in scratch, not git; list paths in the report.
9. Online: host + client loopback reach race with identical `bodies`; snapshots for all slots; no desync log.

## Known caps to remove (from inventory, file:line)
- Capture the Flag 20 `src/battle_bots.cpp:106`; Soccer 10 (two 5-car team arrays) `:107`, `src/decomp_asymmetric_events.h:69-84`.
- Awards/results 20 `src/battle_layout.h:130`, `tools/recomp.py:323`.
- Trailer races halve to 64 `src/netplay_invariants.h:39`; trailer/special-chassis events clamp to native count `src/battle_bots.cpp:141,156`.
- Battle respawn records 16 `src/decomp_battle_ai.cpp:144`. Initial grids past a master's start list (Derby, Battle, Red Rover, Survival, creator maps) expand in `src/grid_spawn.cpp` (StartPose 0x1D92A8).
- Hazard: a car whose wheel contacts read ±FLT_MAX (physics blow-up, e.g. a car started outside an arena fence) feeds skid emitter 0x2EB9F8 -> spawn 0x2FE8D0; the particle update 0x2F10D0 then spins forever in its `while (a >= 2pi) a -= 2pi` angle wrap (0 frames, EE 100%).
- Per-car gravity mutators 32 `runtime/include/vehicle_dynamics.h:5`, `mutator_engine.cpp:71`.
- Visual car list 20 + host overflow off under EOD_DIFF `src/visual_car_list.cpp:16`.
- SPU2 48 voices `runtime/iop/spu2.cpp:142`; contact slots 16/car `src/car_damage.cpp:158`.
- Lifted originals not grown for 128 (EOD_DIFF mismatch): slot loops 0x140718/0x140D38/0x141310/0x141430 loop 20; TrailerMaster 0x174710 family keeps 0x250 layout (no recomp.py growth). ctest DecompRaceTrailerChain.
- Retail race > 20 cars: `strm: too many stream requests in one tick` panic at load (lifted f_0033D350, cap 1024).

## Map × mode cells (runtime catalog dump 2026-12-15, 332 cells; Capture/Downtown and Soccer outside these via career/flags)
- Anoka: [Jump Race] [Knock-Out] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Whip Around Race] [Wrangling] [Trailer Race] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Ashland: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Baxter: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Soccer Match] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Dennison: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Dundas: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Eagan: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Soccer Match] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Gilroy: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Hampton: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Soccer Match] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Hastings: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Home: [Jump Race] [Jump Race] [Jump Race] [Jump Race] [Jump Race] [Jump Race] [Point-To-Point Race] [Red Rover] [Suicide Race] [Suicide Race] [School Bus Race] [Survival] [Trailer Race] [Whip Around Race] [Demolition Derby] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Kenyon: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Soccer Match] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Mankato: [Jump Race] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]
- Welch: [No-Rules Race] [School Bus Race] [Stop-and-Go Race] [Suicide Race] [Trailer Race] [Chain Race] [Gauntlet]
- Woodly: [Jump Race] [Knock-Out] [Last Man Race] [No-Rules Race] [Point-To-Point Race] [Push-Off] [Red Rover] [School Bus Race] [Shortcut Race] [Stop-and-Go Race] [Suicide Race] [Survival] [Trailer Race] [Whip Around Race] [Wrangling] [Chain Race] [Demolition Derby] [Detention] [Figure-8] [Figure-8 Jump Race] [Flagpole Race] [Forward-Backward Race] [Gauntlet] [Battle (1v1, humans only)] [Battle (4 AI)] [Battle (8 AI)]

## Mode-specific PASS (on top of per-cell 1–9)
- Lap races (No-Rules, Shortcut, Stop-and-Go, Suicide, Whip Around, Forward-Backward, Figure-8/Jump, Flagpole, Jump, Point-To-Point, School Bus, Chain, Last Man, Knock-Out): every car has a grid slot on the drivable surface facing track direction, staggered rows behind the line (no stacking past retail 20-slot grid), lap/checkpoint counter advances for slots ≥ 20, finishing order + results list all cars, Last Man/Knock-Out eliminations reach 1 survivor.
- Trailer Race: 128 tractors each with trailer attached (no halving to 64), trailer table `kTrailerCars` covers all slots, results via TrailerMaster cover all slots.
- Derby group (Demolition Derby, Survival, Push-Off, Red Rover, King/Survival Ring): spawn ring/arena places all cars without overlap, wreck → elimination → winner; Red Rover team sides cover all slots.
- Gauntlet / Detention (special chassis: hearse / bus): special vehicle(s) + 127 others; not clamped to native count when started from UI.
- Wrangling: target/herd logic covers slots ≥ 20.
- Soccer: two teams of up to 64; scoring, kickoff positions, ball reset for all slots.
- Capture the Flag: teams up to 64 each; flag carry/score for all slots.
- Battle (1v1 / 4 AI / 8 AI and fill): respawn points beyond 16 records offset, weapons registry, kill feed, awards for all slots.
- Party presets (Battle Royale shrink circle, Infection, Fiesta, Chain Gang, Tips Tag, Destructionware): per-car mutators for all 128 (no 32-body gravity cap).

## Chassis / loading
- Every car gets a valid catalog vehicle; AI mix may use > 6 distinct models (6-model per-event load cap `src/battle_bots.cpp:378`, `mutator_schema.h:27` removed or proven non-limiting); no shared-instance visual glitches when a model's instance pool fills (`tools/recomp.py:338`).
- Load time to green light at 128 ≤ 2× the 20-car load; no `[limit]` overflow during load; memory high-water logged.
- Restart race (pause → restart) 3× at 128: same `bodies`, no growth in RAM/handles, no stale cars.

## Online
- Lobby: 1 host + N clients (loopback multi-instance) with AI fill to 128; lobby list, ready, start.
- Packets: snapshots/grid/results/lobby/battle seat split across packets for all 128 slots (`src/netplay_wire.h:21-24`); slot ids 0–127; every client sees `bodies` = host.
- Join/leave mid-race: AI takes over or car removed, no crash; disconnect → client returns to hub.
- Mod packs: custom map grid with < 128 spawns still spawns 128 without overlap.

## Owner playtest findings 2026-12-16 (must pass)
- Restart from Unified UI froze the race (no motion, no Battle Royale circle) in every non-retail mode and in every retail mode with a custom car count; afterwards the game fell into the native Eve event selector ("Standings/Event/Exit, Event 1 of 5"). Unified UI launches must never reach a legacy menu: restart, finish, quit and next race go to the Unified UI or restart the match directly.
- Detention: player 1 must be in the bus. Gauntlet: player 1 must be in the hearse. Applies offline and online at every car count.
- Visual: no green/magenta placeholder car textures, no wrongly black cars, minimap shows every car, no `vu1: dma shortage` overlay drops.
- HUD for every mode: variable laps, racer/player counts and positions (1–128) render correctly; results screen lists all cars (custom results screen where retail cannot hold 128).
- Matrix: retail through 128 car counts spawn, play, finish and restart cleanly in every mode.
- Test method (owner 2026-12-16): menu/transition/results checks drive the game only through keyboard, mouse or controller input in the real Unified UI; EOD_DIRECT_START and other shortcuts are allowed only for non-UI soak/perf runs.
- Event availability (owner 2026-12-16): events offered per track in the Unified UI (Quick Race, local MP, online MP, custom games/dares) must match retail per-track availability exactly; modded maps and mod game types override. Matrix cells outside retail availability are out of scope until a mod enables them.
- Last Man Race / Knock-Out (owner 2026-12-16): eliminations scale per lap, k = ceil((remaining-1)/laps_remaining), so one survivor remains at the chosen lap count (1–50); retail counts keep retail behaviour.
- Retail per-track availability decoded in docs/RETAIL_EVENTS.md (source: `<track>_eves.val` in DATA/RES/COMMON.RES; delete that doc once encoded in code). Default rule chosen: a track allows an event type if retail offers it on that track in any Quick Race, split-screen (`mode=multi`) or Career Eve; the rule applies to every session type (solo, split-screen, online, custom/dares). Battle/Capture the Flag therefore stay on every track except Welch (Home: no Capture the Flag); Welch keeps only its 7 retail races. Party presets run only on tracks whose retail list contains the preset's base event. Relabel `save_ring` "Survival" (session_start.cpp:291, cooker/cook.cpp:870 currently say "Suicide Race").
- Dare Mode (owner 2026-12-16) = the retail Challenge Eves (`mode = challenge` in <track>_eves.val); the Unified UI Dares list shows exactly those per track, with any car count up to 128.
- Defaults (owner 2026-12-16): custom games (offline, split-screen, online, dares) default to the retail car count and settings of that track+event (cars, laps, time, kills); never default fill-to-128; 128 only by explicit player choice.

## Owner hard requirements (2026-12-16, source of truth; audit every pass)
- 128 everywhere: zero car caps in any compatible map/mode/career event; remove limits at root (mods inherit). Any AI/human mix 1..128 offline + online.
- 120+ FPS macOS (headless+rendered) and Windows/Wine at 128 cars, full LOD, zero crash/freeze/lag. No "known issue" endings; no loosened tests.
- Retail per-track mode filter in every menu (solo custom, Dares, local MP, online); mod maps/types override. Split-screen menu and single-player Arcade menu are separate and must never conflict.
- Dare Mode = retail Challenge Eves per track, up to 128 cars, in single player AND split-screen.
- Defaults = retail car count + settings for that track/event; never 128.
- Last Man Standing: custom laps, eliminations scaled so 1 survivor on final lap.
- Detention P1 = bus, Gauntlet P1 = hearse, offline AND online.
- UI unchanged visually. Never reach retail Eve wheel or retail results screen, even momentarily. Restart/quit tear down all mode logic (BR circle/banner). Cmd+Q/window close never hang.
- HUD + results: variable laps, counts and positions up to 128, every mode.
- Spawns: clean non-overlapping track-appropriate formations at 128.
- Smooth motion at 120+ Hz without bounce: stable-ID interpolation (current state: interpolation removed → 60 Hz car motion; NOT acceptable as final).
- No collision/spark/debris micro-stutter. Cars full LOD, no flicker/black/missing textures; fix Mankato/Afton square patches, pixelation, blending. Restore powerlines/street/stadium light geometry+sprites. No `vu1: dma shortage` spam.
- Testing: 32/64/128 cars only (never 20). Rotate maps, modes and car counts every run (never repeat Anoka). Every mode on multiple tracks. UI/flow tests via real keyboard/mouse/pad only; repeated ESC→Exit mid-race → new race. Screenshot per compatible track × mode with 128 on minimap AND on screen. Online 128 mixes verified (incl. bus/hearse). Wine run (blocked until owner installs Wine).
- Open owner question: party modes (Battle Royale etc.) on tracks lacking their base mode — currently restricted.
- Owner 2026-12-16 later: (a) Unified results screen (Mankato No-Rules, 32 cars, 1 lap) hard-locked the game; no mod menu reachable. (b) Z-fighting/flashing on the road surface decals (Mankato; most maps). (c) Night tracks: 2D distant skyline cards flash in and out the same way (most maps). (d) Unified results screen should use the EOD theme of the other Unified menus, with a smooth finish→results transition (lowest priority).
- Owner 2026-12-16: stadium light head draws floating with no pole/truss below it (missing geometry or sprite; screenshot scratchpad 15.png). Required: root-cause analysis + enumerate EVERY affected object class/instance on every track (powerlines, street lights, stadium lights, others) and fix all; prove with before/after per track.
- Owner HARD requirement 2026-12-16 (Detail = Maximum): nothing on screen is ever culled, hidden, faded, LOD-dropped or distance-gated. Every asset, shadow, vehicle LOD (always highest), texture/mip (player car included), sprite and world object renders if it is inside the view frustum, at any distance, in every camera mode (incl. cockpit), at every resolution and aspect ratio, and in every split-screen viewport. Performance cost is accepted. Only frustum rejection of fully off-screen objects is allowed.
- Decision 2026-12-16 (lead, owner unavailable): career/Eve points past 20th = 0 (retail 20th already = 0), but all 128 drivers are recorded, ranked by place and shown in standings; no 20-row tables anywhere. Places 1–20 keep retail values.
- Decision 2026-12-17 (lead): a career Eve draws its field once (fixed 1..128 named entrants for the whole Eve, unique names, no "#2" duplicates); standings track that field across events.
- Owner 2026-12-17: OFFLINE CAREER runs retail UI natively as shipped (main menu, Choose Eve, Eve wheel, finish/post-race/after-Eve screens, dealer, garage, malt shop over the live world) plus owner hacks (Q/E dealer cycling, Cheats unlocks). This overrides the no-legacy-menu rule for offline career only. Then ship v1.2 full release (macOS + Windows x64) once tests pass and no crashes; README + complete release notes.
- Owner 2026-12-17 career queue (after dealer chain):
  (a) Unified ESC menu is static in career: needs mode/area-aware actions — exit/abandon the current career event, infield race, Troy's challenge, malt-shop event, Eve — routed through the game's own exit paths.
  (b) Career infield point-to-point / checkpoint races: the navigation arrow points nowhere (scratch owner/22.webp).
  (c) Semi-trailer model renders wrong: nested rectangles on its side, broken geometry/texture (owner/22.webp).
  (d) Unified menu jump to malt shop → start a race with Troy → black screen → "Something went wrong". Log eod_20261217_105108_98062.log 10:58:56: repeated "IPU: command 3f800000 interrupted" (intro movie / IPU decode) then empty "game panic" at ra=0x12E818, a0=0x3F0B28, a1=0x41F9E0.
