# NASCAR: Dirt to Daytona tracks as EOD track mods — scope (2026-12-23)
Status: all 32 play; see the ledger for what is proven. The Acceptance section is the only definition of done. Measured on the USA discs (SLUS_204.41, SLUS_209.10).

## Goal (owner)
Each NASCAR track plays as a normal EOD track: EOD cars and race modes, AI on the NASCAR racing line. Installs by lobby download or by dropping in one mod file. No extra UI, no scripts, full controller play.

## Source
- 32 tracks: `DATA/TRACKS` (19) + `DATA/TRACKS2` (13). 0TSR v2 (EOD is v6). Members: GRAF 13, SCOL 1, ILIN 19, SOBL 3, TEX 9, VALT 6, SETU 2.
- Night skies (`nsky*`): BRISTOL, CHARLO_1, DAYTONA only.
- Loading art: `l-<track>.img` in NASCAR `UIBIG.RES`; night variants end in `n`.
- 10 file stems collide with EOD and would overwrite retail tracks: ANOKA BAXTER BEMIDJI DENNISON DUNDAS EAGAN HASTINGS KENYON MANKATO WELCH. Use unique stems. Mean oval-line distance to the EOD version: HASTINGS 0.0 m, BEMIDJI 0.3, ANOKA 1.3, DUNDAS 2.4, WELCH 3.5, DENNISON 5.0, KENYON 19.6, EAGAN 24.7, BAXTER 28.9, MANKATO 61.5. The other 22 are new to EOD.

## Implementation
- Converter: `src/cooker/nascar_track.cpp` (`convert_source_track`), run with `eod_kit_cli nascar-tracks <nascar disc> <eod disc> <out>`: all 32 in ~3 s. Donor tables: retail WELCH.TRK.
- Game side: `src/mod_tracks.cpp` (list, cook on first use, lobby package), `src/session_start.cpp` `publish` (hub names per event type), `src/netplay_mod_stream.*` (transfer).
- Test tools: `build/eod --mcp` / `--agent` (`src/agent_mcp.cpp`): `game_*`, `race_measure`, `track_check`, `mod_check`, `mod_pack`.
- Tracks wider than +-1000 m are recentred (car broadphase limit). Ten names collide with disc tracks, so every stem is `N<NAME>`.

## Arena events (Derby, Push-Off, Red Rover, Wrangling)
- `OpenGround` marks ground that is flat, wall-free and has nothing drawn 0.5-4 m above it; the arena is the largest circle (radius 23-50 m, inside the lap first), Red Rover the largest rectangle (90x32 to 154x44 m).
- No arena is listed when the track has no such ground. Bristol, Dover, Darlington, Martinsville and others have no drivable infield at all: it is scenery on the disc.
- Derby and Push-Off contests must carry `arena_place_a/b` (game panics without). Fences are `wall` props, 5.1 m along their own x axis.
- Detention uses the track itself; it reads `fig8.ild`; here it is the normal lap.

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
40 s race per row, real `build/eod`, AI in the player's seat, build 2026-12-23 17:14, other builds running (fps is a floor). No car fell through on any row. Stopped cars: only in head-on modes (Suicide, Gauntlet), where wrecks are the mode; not compared with a disc track yet. Rows missing here are not passed.
track | mode | cars | fps median/low | metres off racing line median/p95 | stopped cars
--- | --- | --- | --- | --- | ---
Atlanta | Suicide Race | 64 | 115.71/59.92 | 2.64/9.27 | 9
Anoka | No Rules Race | 32 | 119.87/87.91 | 2.27/7.92 | 0
Baxter | Chain Race | 8 | 119.88/107.87 | 1.77/8.37 | 0
California | Last Man Race | 64 | 59.92/55.84 | 3.71/10.43 | 0
Darlington | Gauntlet | 64 | 119.86/115.9 | 2.09/8.01 | 20
Daytona | No Rules Race | 8 | 119.87/83.87 | 2.01/5.91 | 0
Eagan | School Bus Race | 32 | 119.87/63.91 | 3.6/8.83 | 0
Hastings | Last Man Race | 32 | 119.9/115.86 | 2.5/7.53 | 0
Kansas | Stop-and-Go Race | 64 | 119.87/56.15 | 2.72/8.53 | 0
Las Vegas | Gauntlet | 32 | 179.82/119.87 | 2.35/6.45 | 0
Mankato | No Rules Race | 2 | 119.89/119.86 | 0.52/5.68 | 0
Martinsville | Suicide Race | 64 | 123.89/119.86 | 2.41/8.25 | 12
Homestead-Miami | Chain Race | 32 | 119.87/59.94 | 4.0/12.95 | 0
Michigan | Trailer Race | 64 | 119.88/115.89 | 2.4/9.33 | 0
New Hampshire | School Bus Race | 64 | 119.88/115.9 | 3.27/8.29 | 0
North Carolina | Last Man Race | 8 | 119.89/119.85 | 1.72/6.78 | 0
Phoenix | Stop-and-Go Race | 32 | 119.89/4.06 | 1.86/6.64 | 0
Richmond | Forward-Backward Race | 2 | 119.88/67.94 | 0.75/5.43 | 0
Infineon | Gauntlet | 64 | 119.88/115.86 | 2.46/8.74 | 26
Elk River | No Rules Race | 32 | 119.88/119.86 | 2.96/10.16 | 0
Talladega | Suicide Race | 32 | 119.88/115.89 | 3.21/10.55 | 4
Texas | Chain Race | 64 | 119.88/115.88 | 2.33/7.17 | 0
Watkins Glen | Trailer Race | 16 | 119.88/115.89 | 2.42/7.3 | 0
Bristol | School Bus Race | 2 | 120/64 | 0.67/3.99 | 0
Crystal Lake | Stop-and-Go Race | 32 | 120/60 | 1.59/5.06 | 0
Lowe's | Forward-Backward Race | 32 | 120/120 | 2.04/6.93 | 0
Dover | Chain Race | 2 | 104/60 | 0.32/5.64 | 0
Dundas | Trailer Race | 64 (128 vehicles) | 64/48 | 2.13/6.97 | 8
Welch Valley | School Bus Race | 32 | 64/56 | 2.09/6.27 | 0
Kenyon | Forward-Backward Race | 8 | 120/120 | 1.7/9.28 | 0
Dennison | Suicide Race | 32 | not kept | 2.89/11.6 | 2
Kingsfield | Trailer Race | 32 | not kept | 2.34/7.38 | 8 (disc: Anoka 2, Hastings 6)
Kingsfield | No Rules Race | 32 | not kept | 2.0/6.31 | 0

Other evidence (same day): 32/32 convert; `track_check` 32/32 no missing texture or broken vertex; all 32 listed with picture in Quick Race > Mod & Custom Maps, picked and launched by controller (Bristol, Dennison); a finished race launched from the menu ends in the Unified UI results; pause > Return to Play Hub works; Darlington 128 cars 1.0x speed, 68/51 fps, 0 stopped.
Lobby (two copies, one Mac): guest with no mods gets Phoenix 1.1 s after joining, no action; both race it, 14 cars, 1.0x, 120 fps, guest returns to the lobby. Second track (Michigan) arrives beside the first; switching back needs no download. Split-screen: Las Vegas 4 players and Watkins Glen Chain 2 players, 1.0x, 120 fps, quit returns to the hub. Keyboard only: Talladega picked and launched.

Big-grid sweep (2026-12-23, 9 s per row, four games at once, no car fell through; package names):
track | mode | asked | vehicles | game speed | fps median | metres off line
--- | --- | --- | --- | --- | --- | ---
Bemidji | Chain Race | 32 | 32 | 1.0 | 63.93 | 3.19
Bristol | Trailer Race | 64 | 128 | 1.0 | 71.65 | 3.27
Atlanta | No-Rules Race | 128 | 128 | 1.0 | 71.8 | 3.48
California | Stop-and-Go Race | 128 | 128 | 0.99 | 67.59 | 5.62
Charlotte | School Bus Race | 64 | 64 | 1.0 | 63.94 | 3.24
Darlington | Last Man Race | 32 | 32 | 1.0 | 63.92 | 1.88
Daytona | Forward-Backward Race | 128 | 128 | 0.99 | 67.75 | 2.68
Dover_Downs | Gauntlet | 64 | 64 | 1.0 | 79.92 | 4.12
Dundas | Suicide Race | 32 | 32 | 1.0 | 63.94 | 2.75
Hastings | No-Rules Race | 64 | 64 | 1.0 | 63.78 | 4.05
Kenyon | Trailer Race | 32 | 64 | 1.0 | 56.52 | 3.39
Las_Vegas | Chain Race | 128 | 128 | 1.0 | 68.04 | 4.26
Martinsville | Stop-and-Go Race | 64 | 64 | 1.0 | 67.83 | 3.57
Kansas_City | School Bus Race | 32 | 32 | 0.99 | 67.94 | 2.95
Miami | Last Man Race | 128 | 128 | 1.0 | 67.8 | 7.96
Michigan | Forward-Backward Race | 64 | 64 | 1.0 | 63.71 | 2.17
New_Hampshire | Gauntlet | 32 | 32 | 1.0 | 71.93 | 3.28
North_Carolina | Suicide Race | 128 | 128 | 1.0 | 71.82 | 3.31
Phoenix | No-Rules Race | 32 | 32 | 1.0 | 59.94 | 2.2
Richmond | Trailer Race | 128 | 128 | 1.0 | 64.0 | 3.5
Sears_Point | Chain Race | 64 | 64 | 1.0 | 71.93 | 2.84
Talladega | Stop-and-Go Race | 32 | 32 | 1.0 | 87.91 | 5.37
Watkins_Glen | Last Man Race | 64 | 64 | 1.0 | 67.59 | 3.87
Mankato | Forward-Backward Race | 32 | 32 | 1.0 | 63.95 | 5.1
Baxter | Suicide Race | 64 | 64 | 0.99 | 71.93 | 4.17
Anoka | Gauntlet | 128 | 128 | 1.0 | 63.9 | 3.52
Cedar | No-Rules Race | 128 | 128 | 1.0 | 75.54 | 3.53
Dennison | Trailer Race | 64 | 128 | 1.0 | 75.72 | 2.58
Eagan | Chain Race | 32 | 32 | 1.0 | 67.93 | 2.99
Shakopee | Stop-and-Go Race | 128 | 128 | 0.99 | 88.82 | 4.75
Welch | School Bus Race | 64 | 64 | 1.0 | 63.76 | 4.57
Texas | School Bus Race | 128 | not measured in that build: game hung in driver naming (`field_name`, disc tracks too, fixed in src/battle_bots.cpp); after the fix Atlanta and disc Hastings 128 buses 1.0x | | |

Arena modes: Derby 32/64/128, Push-Off 8/32, Red Rover 14/32, Wrangling 2, Detention 8 ran across 30 tracks at 0.98-1.0x, no falls. Not proven: each reaching its results screen, scoring compared with the disc.
Split-screen arenas: Las Vegas Derby 4 players 32 cars 1.0x 83 fps; Kenyon Push-Off 2 and Welch Valley Red Rover 3 loaded and ran (speed not measured on a quiet machine); Hastings and Michigan Wrangling 2 players 1.0x.
Online: Michigan Chain 31 cars and Derby 63 cars, guest had no mods (track arrived in 1.0-1.1 s), 1.0x, 120+ fps on both copies.
Mouse only: Home, Quick Race, Talladega, Derby, Start: runs. Installing a version 2 package over version 1 replaces it.
ctest 2026-12-24: 122/150. The 28 others do not cover these tracks: removed env overrides (observability, phase2_stability), stand-ins missing for garage/career/render functions (CareerUnlocks, ShowroomCamera, LODRuntime-*, RenderQueue-*, display_composition), GS renderer (VulkanGS*, Plume*), SymbolsDB, phase4a, phase4b, CustomMapPhysics; causes of the last three groups not investigated.
UNTESTED: download over a real internet connection or relay, corrupt download, 128 cars online, more than two copies online, rolling start, visual sign-off of every track.

## Facts
- Capture the Flag, Survival and Point-to-Point are not on these tracks: disc tracks do not offer Capture in Quick Race either; the other two need authored points.
- Wrangling start points must not be level with each other, or two-human loading never ends.
- Raise `m.version` in `eod_kit_cli.cpp` with every change to the converted tracks: same version with other contents is refused.
- Racing line: recorded NASCAR AI laps, not the .TRK centre route (that one grinds the wall). Record pointers need fixup; the lap join is resampled.
- Shadow surfaces (st 16): byte 0x2F is darkness; NASCAR stores 255, EOD needs 128.
- Coplanar surfaces: `src/cooker/surface_check.cpp` layers them (`MeshPart::reserved`), the renderer biases covered parts. Overlaps inside one part cannot be separated (Watkins Glen wg-jumb3, Infineon).
- Chase camera is kept on the car's side of tall `Barriers` on added tracks (`src/hle_camera.cpp`); a leaning wall's foot, not its middle, is the barrier (`cook.cpp`, asset schema v8).
- The hub holds the game thread in `hold_for_menu` (kernel.cpp): the mod list follows the library from `netplay_hooks::menu_held`, not from the pad poll.
- Lobby: the host repacks the picked track's package byte for byte (`mod_tracks::session_package`), `HostModStreamer` offers it, the guest installs it into its library only if it does nothing but add tracks (`install_session_package`).
- NASCAR's own start is a rolling start behind a pace car (program strings; pit_speed 30 in track.val). The speed is in code, not data; not ported.
- Missing: `<track>.sfx`, pit board texts, flip-book animation, saved lap records for added tracks.
