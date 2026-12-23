# NASCAR: Dirt to Daytona tracks as EOD track mods — scope (2026-12-23)
Status: converter in progress, nothing accepted. The Acceptance section below is the only definition of done. Measured on the USA discs (SLUS_204.41, SLUS_209.10). No converted track has been run in `eod` yet; every "works" below means offline conversion, C++ cook, or a scratch software render.

## Goal (owner)
Each NASCAR track plays as a normal EOD track: EOD cars and race modes, AI on the NASCAR racing line. Installs by lobby download or by dropping in one mod file. No extra UI, no scripts, full controller play.

## Source
- 32 tracks: `DATA/TRACKS` (19) + `DATA/TRACKS2` (13). 0TSR v2 (EOD is v6). Members: GRAF 13, SCOL 1, ILIN 19, SOBL 3, TEX 9, VALT 6, SETU 2.
- Night skies (`nsky*`): BRISTOL, CHARLO_1, DAYTONA only.
- Loading art: `l-<track>.img` in NASCAR `UIBIG.RES`; night variants end in `n`.
- 10 file stems collide with EOD and would overwrite retail tracks: ANOKA BAXTER BEMIDJI DENNISON DUNDAS EAGAN HASTINGS KENYON MANKATO WELCH. Use unique stems. Mean oval-line distance to the EOD version: HASTINGS 0.0 m, BEMIDJI 0.3, ANOKA 1.3, DUNDAS 2.4, WELCH 3.5, DENNISON 5.0, KENYON 19.6, EAGAN 24.7, BAXTER 28.9, MANKATO 61.5. The other 22 are new to EOD.

## Existing prototype: `tools/nascar_track_importer.py` (1278 lines, commit e70189d)
Converts all 32 (~1 s each); all 32 then pass `eod::cooker::cook_disc` unmodified. Python is frozen: port to C++20 in `src/cooker/`, delete the Python in the same change.

| Part | Result | Fix |
|---|---|---|
| Racing line | Correct positions. EOD `WELCH.TRK/track.ild` vs NASCAR Welch: 427/427 nodes, mean 2.8 mm, max 1.0 m | Copy tangents (importer recomputes them). Curvature is a constant 0.005. Speeds are copied raw: 13.33 where retail EOD Welch has 35.56 |
| Mesh, textures, scenery | Renders recognisably | GRAF v13 walker (`_extract_graf_v13_models`) misreads node tags and drops parts: BRISTOL 582 of 4509 headers, WATKIN_1 426/5734, TALLAD_1 300/4695, DAYTONA 235/4800, WELCH 49/4382, ANOKA 10/2465. Some are lower LODs, but Bristol has real holes in the racing surface |
| Textures | Mostly resolved | `#pitN.tex` names are not members (probably the `pitN.tex` member; unverified). 28-160 parts per checked track have an empty texture name |
| Record kinds | All flattened to kind 0 / Sky | v13 leaves are kind 3 and kind 4 (262-515 kind 4 per checked track); decode kind 4 before assuming static |
| Ground material | Wrong | Retail EOD dirt racing surface = id 6 (all EOD tracks). Importer writes 0 for dirt and 2 for asphalt; 2 occurs in retail only on MANKATO. NASCAR ids seen: 0, 5, 10, 13, 16, 20. Establish asphalt/grass ids from the tyre code before mapping |
| Terrain planes | Wrong | `track.bpp`/`track.bsp` copied from AFTON (2295 planes on every track). Retail WELCH and EMPTYT_1 ship an empty 132-byte `track.bpp`; use that |
| Event tables | Placeholder | `c_*.va0` hold only a camera; obstacle/camera/intro tables are Afton's |
| Package | Not installable | Writes `manifest.json` + `operations` + `blobs/`; game requires `mod.json` as first member and `content/<path>` (`runtime/mods/mod_package.cpp:244`) |

## Runtime gaps in `eod`
1. **Mod tracks are never cooked.** `src/core/engine.cpp` `expected_track_path` only looks in `<app_data>/cooked/tracks`. On a miss `request_track` logs and returns with `active` unchanged, and `src/native_world.cpp` `world_frame_render` draws `active_track()`: a stale previous track can be drawn over the new one. Ship or cook an `.eodtrack` per mod track, and clear `active` on a miss.
2. **No registration for new tracks.** The picker reads the Eve table (`session_catalog`, `src/session_start.cpp`), filled from `COMMON.RES` `tracks.val` + `<track>_eves.val`. Shipping a replacement `COMMON.RES` per mod makes mods overwrite each other. Add track metadata to the mod and inject at runtime (`add_multiplayer_eve`, `src/battle_events.cpp`, is the pattern).
3. **Table caps.** Eves 40 (`src/battle_events.cpp:44`), VAL roots 32, contests 512 (`src/battle_layout.h:69`). 32 extra tracks do not fit beside retail. List them natively in the hub; inject only the selected track's Eve.
4. **Online.** Library mods are unmounted online (`eod::mods::set_online_session_active`). `HostModStreamer::set_active_session` takes a map, cars and a preset, never a track package. `TransferKind::ModPackage` exists but `validate_asset_bytes` returns true unchecked: validate through `mod_package.cpp` before mounting. Caps: relay 16 MB, direct 64 MB (`src/netplay_map_transfer.h`). Prototype packages: max 4.85 MB per track, 107 MB for all 32, so per-track streaming fits both; re-measure once `.eodtrack` is included.
5. **`.eodmap` is not a route.** Vertex colours only, no textures, always over a base arena (`runtime/vfs/custom_map.cpp`).
6. **World size.** Car broadphase covers -1000..+1000 m and clamps outside (`src/decomp_mmo_broadphase_scol.cpp`). Racing line exceeds it on MIAMI CHARLO_1 DARLIN_1 ATLANTA SEARS__1 MICHIGAN TALLAD_1 CALIFO_1 WATKIN_1. Recentre every member by the same offset; the widest collision extent is 1743 m (TALLAD_1), so all fit.

## Modes
- Follow the main line, no new layout: No-Rules, School Bus, Stop-and-Go, Suicide, Trailer, Chain, Gauntlet. Precedent: retail EOD WELCH offers exactly these in Quick Race with one table (`c_normal_race.va0`); Gauntlet reads its `blockades`. Last Man and Forward-Backward are likely the same (unverified).
- Need authored turn points, props, bounds or spawns: Whip-Around, Flagpole, Point-to-Point, Battle, Demolition Derby, Knock-Out, Push-Off, Red Rover, Survival, Soccer, Capture, Wrangling, Detention.
- Need a second route or ramps NASCAR never had: Figure-8, Figure-8 Jump, Jump, Shortcut.
- Laps must scale: lap length runs 483 m (ANOKA) to 4260 m (TALLAD_1).

## Order
1. C++ converter in `src/cooker/`; correctness reference = retail EOD WELCH/HASTINGS/BEMIDJI against their NASCAR twins.
2. One track end to end in `build/` `eod` (short asphalt, no recentring), then one recentred superspeedway and one road course.
3. Registration, hub listing, loading art, per-track mode list, laps.
4. Lobby streaming, validation, mount, unmount on leave.
5. All tracks; 32/64/128 cars, split-screen, online, controller-only.

## Owner decisions (2026-12-23)
- Mod files include the NASCAR content (owner accepted the distribution risk). Overrides the CLAUDE.md "bundle only custom assets" line for these mods.
- Acceptance criteria required for every facet; untested must be reported as untested.

## GRAF v13 (from SLUS_204.41: fixup 0x1CFD08, draw 0x1CFF38, model fixup 0x1CFB18)
- Header +0 = root. Node byte0 = type | 0x80 (last sibling), byte1 = child count, s16 +2 = condition.
- 0 LOD: centre +4, table +0x10 = {f32 dist, node} x count, next +0x14. 1 condition: child inline +8, next +4. 2 sphere: centre +4, radius +0x10, next +0x14, child inline +0x18. 3 = 1+2 (sphere layout). 4 leaf: record +4, next inline +8.
- Condition: day shows -500 and >= 0; night shows everything except -500.
- Record: +0 kind (3 simple, 4 display object), +0x10 model offset (record-relative), +0x18 subtype (same ids as v18), +0x20 anchor, +0x2C subtype data. All 32 tracks walk with zero bad nodes.

## Acceptance
Rules: evidence = a run of `build/eod` with its log, screenshot or trace named in the ledger. Code reading, offline renders, cooks and unit tests are never evidence for a row marked GAME. Results: PASS / FAIL / UNTESTED only. Any FAIL condition fails the row even if the PASS text is met. Look, sound and feel rows end at "Awaiting Human Visual/Feel Sign-Off". Baseline = the same measurement on retail EOD WELCH (races) or ANOKA (arena modes), taken first in the same build; no threshold may be loosened after seeing a result.

Matrix. Tier 1 = BRISTOL (short, banked), TALLAD_1 (recentred superspeedway), WATKIN_1 (road course). Tier 2 = the other 29. Car counts 2, 8, 32, 64, 128. Tier 1 runs every row; tier 2 runs rows marked T2.

| ID | Facet | PASS | FAIL if |
|---|---|---|---|
| C1 T2 | Conversion | Every reachable day-visible LOD 0 part in the source is present in the output, count for count; every texture name resolves | any part or texture missing without a listed reason |
| C2 T2 | Ground | Every source collision triangle present; ground height matches source within 5 mm at 1000 line points; surface ids only from those retail EOD tracks use | a hole under the racing line; an invented id |
| C3 T2 | Racing line | Node count equal to source; positions within 5 mm after recentring; tangents within 0.5 deg; closed loop | reversed, open or resampled line |
| C4 T2 | World size | All collision inside -1000..+1000 m on x and z | anything outside |
| N1 GAME | Controller, Quick Race | Pad only, from launch: open Quick Race, reach the track, pick car, mode, AI count, launch. Every step screenshotted | any step needs keyboard or mouse; focus lost; track missing or misnamed |
| N2 GAME | Controller, Online | Pad only: host a lobby, pick the track, start | as N1 |
| N3 GAME T2 | Preview | Selecting the track shows its own picture and name, for every installed track, scrolling both ways | another track's picture, a default picture, blank, stale |
| N4 GAME | List | Retail tracks unchanged and all still listed; shared-name tracks read "(NASCAR)" and load NASCAR's version; retail one loads EOD's | any retail track replaced or lost |
| N5 GAME | Exit | Pause and quit mid-race, finish a race, and a failed load each return to the hub; then a retail track loads correctly | legacy menu seen; hang; previous track drawn |
| L1 GAME T2 | Load | Race reached; log shows this track active with its object and collision counts; no error lines; load time <= 2x baseline | crash, stale world, load error |
| L2 GAME | Look | Screenshots at start line, each quarter lap and chase cam show road, walls, stands, sky, no missing-texture or see-through road; no pop-in | holes, z-fighting on road, wrong sky; final: owner sign-off |
| G1 GAME | Grid, every count (2/8/32/64/128) | Spawned cars = requested; at first control frame no two car footprints overlap; all upright, wheels within 0.3 m of ground, facing within 15 deg of the line, inside walls | any missing, stacked, airborne, buried, backwards or outside car |
| G2 GAME | Start type | For each mode record which start the game uses (rolling or standing; no selector was found in the hub). Rolling: field moves under autopilot, then every human gets control. Standing: speeds < 0.5 m/s until the start | human stuck on autopilot; collisions before the start; claiming a start type not observed |
| A1 GAME | AI follows the line | Trace all cars 3 laps at 8/32/128: median distance to line <= 1.25x baseline; >= 95% of unwrecked cars complete every lap; no car leaves the ground mesh | cars stuck, circling, cutting the infield or driving backwards |
| A2 GAME T2 | AI completes | 32 cars, 1 lap: >= 90% of unwrecked cars finish | otherwise |
| P1 GAME | Physics | Car stays on the banking at speed; no falls through ground; walls stop cars all the way round; asphalt and grass grip differ as on retail tracks | tunnelling, invisible walls, wall gaps |
| R1 GAME | Laps and finish | Lap counter, positions and results correct for 1 and 3 laps; wrong-way shown only when reversed | miscounted lap, no finish |
| M1 GAME | Modes: No-Rules, Suicide, School Bus, Trailer, Chain, Stop-and-Go, Gauntlet | Each launches, its own rule visibly works, reaches its results screen, returns to hub | mode listed but not finishing |
| M2 GAME | Modes: Last Man, Forward-Backward, Battle, Derby | As M1. Listed in game only after passing here | listed before passing |
| M3 GAME | Unsupported modes | Figure-8, jump and other unpassed modes are not offered on these tracks | offered |
| S1 GAME | Split-screen 2, 3, 4 players | Loads, correct views, race finishes with AI on human slots | otherwise |
| O1 GAME | Lobby download | Host has the mod, guest does not: guest joins, receives it with no action, both race the same track to the finish | any manual step; mismatch; desync |
| O2 GAME | Bad data | Corrupt or truncated download is rejected, guest returns to hub with a plain message | mounted, crash or hang |
| O3 GAME | After leaving | Guest's own mods and tracks are back as before | leftovers |
| O4 GAME | Online scale | 32, 64 and 128 cars online, one race each | otherwise |
| I1 GAME | Paste install | One file dropped in the mods folder appears after launch with no other step; removing it removes the track; two track mods coexist | extra step, conflict |
| F1 GAME | Performance | 1080p, 128 cars: average fps and 1% low >= 0.9x baseline; game speed >= 0.98x | otherwise |
| H1 | Repo | Python importer and its test deleted; editor still opens; ctests no worse than before; no scratch files | otherwise |

### Result ledger
Nothing has been run. Every row above is UNTESTED for every track. Add a line only with evidence: `ID | track | cars | mode | result | evidence | build time`.

## Resume state (2026-12-23) — all acceptance rows still UNTESTED; never run in `eod`
- Supersedes "Ground material", "Record kinds" and old "Fix" notes above: ground ids pass through raw; surface ids >=1000 (pit gates) are dropped.
- Compiles: `src/cooker/nascar_track.cpp` (converter), `cook_added_track` (`cook.cpp`), `eod_kit_cli nascar-tracks <nascar_root> <disc_root> <out>` (32/32 convert + cook, 1.6 s), `engine::request_added_track`, `src/mod_tracks.cpp` (list/select/Eve load via `battle_events_after_native_eves`), `Library::revision`, `adds_only_tracks` (kept mounted online), `Worker::install_dropped` (mods/ and mods/import/). `build/eod` NOT relinked with these: another `eod` was running.
- NOT wired: nothing calls `mod_tracks::sync()/select()`. In `src/session_start.cpp`: call `sync()` from the menu tick (`Session::menu_buttons`), append added tracks to `session_catalog::tracks()` (publish immutable vectors; names from `canonical_contest_alias(event_type)`, type codes and Battle variants copied from disc tracks), before each `find_eve` do `select(track)` and reload via `f_00123958` when it changed, and route `request_track` -> `request_added_track`. `track_for_arena` must compare names, not Eve indices (-1 == -1 for added tracks).
- Then: `ui_preview::track` use `Track::picture`; map browser note instead of "RETAIL ARENA"; lobby streaming of track packages with validation; all acceptance rows; delete `tools/nascar_track_importer.py`, its test and the `main_window.py` reference.
- Unknown: native lap records are per track row, and added tracks share the unused "Cedar" row.
