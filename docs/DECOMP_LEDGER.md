# DECOMP_LEDGER: game modes, events and AI

**TLDR**
- **Who runs the rules:** almost every event with special rules is run by one "referee" object, built in one function. Plain lap races have no referee, so their rules are scattered through the lap code.
- **How native it is:** very little is truly native. Most "decompiled" modes are C++ copies that still work on the old console memory.
- **Gauntlet is broken online:** wrecking the hearse is scored as a hearse win. Extra hearses are also never hunted.
- **Derby ring:** it has no radius or spacing. It places cars on the points of the arena outline, so extra cars stack.
- **AI personality:** arena AI picks targets by dice roll. Race AI already has a real grudge system you can build on.
- **`.eodmode` and `AiTraits`:** neither exists in the source yet. The closest base is `GametypeConfig` in [mutator_schema.h](../src/mutator_schema.h).

Read-only audit of commit 0466295 (2026-12-29). Line numbers are of that commit. Corrections and slice status are at the end and win over the text above them.

**Key**
- `036:1275-1402` means `gen/rec_036.c`, lines 1275-1402.
- **M** = recompiled MIPS.
- **P** = C++ port that still runs on console memory, checked against the original by `EOD_DIFF`.
- **N** = native C++20.

---

## 1. Events and modes

### Shared control points

| Job | Address | Where | Status |
|---|---|---|---|
| Install referee (only if `type & 0x600`) | 0x1D99A8 | 036:1405-1514 | M |
| Pick referee by event type | 0x1D97B0 | 036:1275-1402, [game_patches.cpp:916](../src/game_patches.cpp#L916) | P |
| Referee update | 0x1DA720 | 036:2417-2430 | M |
| Green light | 0x1DA618 | 036:2337-2354 | M |
| Is this car still in? | 0x1DA528 | 036:2259-2283 | M |
| Damage multiplier per car | 0x1DA388 | 036:2132-2155 | M |
| Car contact / car impaired | 0x1DA4A0 / 0x1DA468 | 036:2217-2236 / 2199-2214 | M / P |
| Start position | 0x1D92A8 | 036:920-1058, [grid_spawn.cpp](../src/grid_spawn.cpp) | P + N |
| Respawn to track | 0x1B63E8 | 030:2283-2539 | M |
| Final / live results | 0x1D9B60 / 0x1D9C78 | 036:1517-1585 / 1588-1698 | M |
| Countdown state (`0x4472C0`) | 0x176798 | 019:4956, [decomp_race_lifecycle.cpp:133](../src/decomp_race_lifecycle.cpp#L133) | P |
| Announcer | 0x2563C0 / 0x257630 | 057:209 / 057:1371 | M / P |
| Crash camera | 0x1D3FB8 | 035:1328 | P |

Each referee has a method table. These offsets are the natural `.eodmode` hooks:

| Offset | Hook | Offset | Hook |
|---|---|---|---|
| +0C | update | +60 | on kill |
| +10 | reset | +64 | spawn |
| +18 | green light | +68 | battle respawn |
| +24 | still in | +70 | damage scale |
| +28 | is over | +74 / +78 | final / live results |
| +34 | closing delay (3 s) | +84 | map label |
| +40 / +44 | HUD draw / HUD flags | +88 | flashing light |
| +48 | result message | +90 | is hunter |
| +5C | on contact | +94 | is out |

### Lap races (no referee)

Types: No-Rules, Figure-8, Fig-8 Jump, Jump, Backward, Forward-Backward, Suicide, Shortcut, Flagpole, Reverse, Stop-and-Go, Last Man, Whip Around, School Bus, Eve Win.

| Lever | Function | Where | Status |
|---|---|---|---|
| Per-car race state, green light | 0x1B88E0 | 030:4643-5209 | M |
| Lap crossing, finish, Last Man | 0x1B9650 | 030:5480-6012 | M |
| Last Man survivors per lap | hook at 0x1B9A00 | [last_man.cpp](../src/last_man.cpp) | N |
| Race order | 0x1B7560 | 030:3416-3621 | P |
| Pass checks | 0x1BB680 | 031:1454-1489 | P |
| Recovery countdown | 0x1B8370 | 030:4320-4640 | P |
| Timed damage feat | 0x1B5840 | 030:1562-2058 | P |

These functions test the event bits directly, so they are the hidden rule sites:

| Rule | Bit | Functions that test it |
|---|---|---|
| Suicide | 0x10000 | 137A68, 138738, 138F70, 138FB0, 1B4CB8, 1B7A00 |
| Flagpole | 0x20000 | 128680, 13EA18, 1689E0, 1B7A00, 1B8370, 1BB2F8, 1BB3F0 |
| Whip Around / Forward-Backward | 0x40000 | 1285D8, 137A68, 187248, 192378, 1B9650 |
| Last Man | 0x80000 | 101510, 1B9650 |
| Shortcut | 0x100000 | 127DE8, 137A68, 1B4088, 1B88E0, 2E2FC0 |
| Stop-and-Go | 0x400000 | 127970 |
| Backward / Figure-8 | 0x2000000 / 0x1000000 | 13AD10 |

All of them are also listed in 0x3345B8. The scan catches only one code pattern, so treat it as a minimum.

### Referee events

| Event | Functions | Status | Hardcoded levers |
|---|---|---|---|
| **Demolition Derby, Push-Off, Knock-Out** (one shared referee) | create 13F780 (010:3812)<br>update 140860 (010:4985)<br>contact 140E18 (010:5380)<br>end 1443E8 (011:2261)<br>rank 144418 (011:2277) | create, update, contact: P<br>rest: M | Out if wrecked, idle or outside `ringout`. Idle limit is 30 s, or 60 s with 2 or fewer left. Kill credit needs a hit within 239 ticks (about 4 s). A knock-out gives +1, a wreck +2. Strong hit = impact² over 640,000. Ends at one car left **or no humans left**. |
| **Red Rover** | 13F3F0 (010:3575)<br>140358 (010:4629)<br>out check 140070 (010:4425) | create, update: P<br>out check: M | End zones, play area, optional death boundary, arena horn. |
| **Gauntlet** | 147920 (011:6045)<br>149F90 (012:2140)<br>14A0E8 (012:2259) | P; HUD, message, results: M | One hearse. Hunters start 80 m back in 3 lanes at half damage. |
| **Detention** | 165D20 (016:6345)<br>166708 (017:462) | P; HUD, results: M | The first human is the bus and takes no damage. Runners finish or get busted. |
| **Wrangling** | 1597E8 (014:5854)<br>update 159E60 (014:6327)<br>damage 15A3B0 (015:187) | create, roles, spawn: P<br>update, damage: M | 60 s, 45 s with 3 humans, 30 s with 4. Non-quarry cars get damage 0. Quarry gets **−10**. |
| **Survival (save ring)** | 1608F8 (016:592)<br>161CB0 (016:1916)<br>1617A8 (016:1565) | M | 60 s, at most 8 circles, 23 m radius, everyone at half damage. |
| **Capture the Flag** | 1645B0 (016:4729)<br>164E60 (016:5323)<br>contact 164D48 (016:5250) | create, update: P<br>contact: M | 240 s, 4 flags, damage 0. |
| **Battle** | 167F30 (017:2133)<br>167D58 (017:2002)<br>kill 166F48 (017:1056)<br>respawn 1671E8 (017:1229) | P except create | 5 net kills, suicide penalty, 2 s respawn, 16 respawn points. |
| **Soccer** | 14B1F0 (012:3384)<br>14EFD0 (013:219) | create: P<br>update: M | 180 s, 5 players per team stored inline, damage 0. |
| **Point-to-Point** | 1523B0 (013:3736)<br>153AF8 (013:5258) | M | At most 49 checkpoints, 3 m placement distance. |
| **King of the Ring** (unused) | 157AA8 (014:3810)<br>158368 (014:4422) | M | 60 s, 12 markers. **No spawn or damage hook.** |
| **Trailer, Chain** | 174710 (019:2573)<br>174DB8 (019:3052) | P | See the physics list below. |
| **Stuntman** (cut, restored) | 15C708 (015:2741)<br>15D438 (015:3637) | M | Time limit, score zones, invented AI times. Crashes on purpose if AI joins. |
| **Accuracy Jump, Jump for Dough** (cut) | 145EE8 (011:4238)<br>145B78 (011:4021) | M | Landing zones; at most 16 targets. |
| **Old derby** (cut) | 141930 (010:6179) | P | Its own scoring and out check. |
| **Career free roam** | 16EF58 (018:3206)<br>16FE48 (018:4275) | create: M<br>update: P | Career only. |

### Custom modes (all N)
- **Selectable:** Tips, Infection, DestructionWare, Fiesta Roulette and Custom rules ([mutator_presets.h](../src/mutator_presets.h)).
- **Editor test modes:** tag, cat and mouse, juggernaut ([battle_driver.cpp](../src/battle_driver.cpp)).
- **Retired:** Battle Royale. Its code is still in [battle_royale.h](../src/battle_royale.h) and [ui_mode_huds.cpp](../src/ui_mode_huds.cpp).
- **To be rebuilt:** Chain Gang, as a chain race with players chained together.
- **What `GametypeConfig` already has:** roles, zones, triggers, timed rounds, physics scales, sounds.
- **What it lacks:** spawn layout, scoring and tie-breaks, win conditions, target rules, AI traits.

### Physics and scoring hidden outside the mode code
- **Trailer hitch and chain:** 0x1DAE68 (036:3037) and 0x1AD7F8 (028:5292), both P. Stiffness is about 175,197. A trailer breaks at 3.05 m and a chain at 10 m. A broken chain rejoins after 5 s.
- **What makes a car a trailer:** driver kind `0x56` at car +0x1E0 (`P` human, `A` AI, `N` network); see "Trailer as a vehicle" below.
- **Global damage:** `0x3CF190` multiplies every mode's damage value.
- **Push-Off:** the shared referee has no fall height or gravity rule. "Fallen off" is a flat 2-D outline test.
- **Derby:** when the last human is out, 0x1440B8 (011:2050) **invents kills and places** for the remaining cars.
- **Gauntlet:** hunters' scores are random (0x14A170, 012:2297).

---

## 2. Spawn, grid and derby ring

**The retail ring** is 0x1511F0 (013:2577-2710), M:

```
vertex   = floor(car_index × outline_points / car_count)
position = outline[vertex] + inward_normal × inset     (2 m, or 5 m for the bus)
```

There is no arc-length step. Once cars outnumber outline points, some must share a point. If the outline is missing, it switches globally to a straight line between `arena_place_a` and `arena_place_b`.

**The current fix** in [grid_spawn.cpp](../src/grid_spawn.cpp) (N) finds cars within 2.5 m of each other and moves them into rows inside the arena. It does not grow a ring, and if no slot is free the car stays stacked.

**Replacement maths:** walk the outline by distance, and add inner rings only when needed.

```
ring k inset  = 2 m + k × 7 m
ring capacity = floor(perimeter_k / 3.2 m)
add rings until total capacity ≥ cars, then spread cars evenly by distance
```

A 40 m round arena holds about 74 cars on ring one and 60 on ring two, so 100 cars fit. Small arenas still need the ground check and a clear "too many cars" result.

| Cap that blocks growth | Value | Where |
|---|---|---|
| Cars overall (raised from 20) | 128 | [battle_layout.h:36](../src/battle_layout.h#L36) |
| Cars by human count (1/2/3/4) | 99 / 10 / 4 / 4 | table 0x3F0910, used by 0x12C158 |
| Outline points | 256 | 0x1511F0 |
| Battle respawn points | lifted (was 16) | [battle_bots.cpp](../src/battle_bots.cpp) |
| Bots with route finding | lifted (was 12) | [battle_navigation.h](../src/battle_navigation.h) |
| Soccer players per team | 64 (was 5; HUD still lists 5) | [soccer_teams.h](../src/soccer_teams.h) |
| Capture the Flag start line | lifted (was 20) | [battle_bots.cpp](../src/battle_bots.cpp) |
| Survival circles | 8 | 0x1608F8 |
| Awards list | 20 | [battle_layout.h:133](../src/battle_layout.h#L133) |
| Different car models loaded | 6 | [mutator_schema.h](../src/mutator_schema.h) |

---

## 3. AI

### Low-level driving (keep separate from intent)

| Job | Address | Status |
|---|---|---|
| Steer | 0x18AA80 (023:760) | M |
| Throttle / brake | 0x18AA70 / 0x18AA68 | P |
| Handbrake / gear | 0x18AA78 / 0x18AA58 | M |
| AI car update | 0x1A2D20 (027:895) | P |
| Arena stuck recovery | 0x144BC0 (011:2849) | M |
| Race driver | 0x193718, 0x194600, 0x195568 (024) | M |
| Battle bot driving | [battle_driver.cpp:63](../src/battle_driver.cpp#L63) | N |

### Who decides what

| Brain | Function | How it picks |
|---|---|---|
| Driver choice per event | 0x138288 (009:2306), M | By event type. Unknown types get a **driver that does nothing**. |
| Derby | 0x145498 (011:3504), M | 30% random outline point, 70% random living car |
| Push-Off, Knock-Out | 0x145718 (011:3696), M | 45 / 30 / 25% dice roll |
| Race grudge | 0x16BCD0 (017:6586), M | Adds impact² to the attacker's score |
| Race target | 0x16CB10 (018:813), M | Goes for the worst offender above 50,000 |
| Race chase length | 0x16C0B0 (018:50), M | Random times, scaled by a driver stat |
| Race tactic | 0x16CE58 (018:1004), M | Weighted random |
| Skill | 0x15EA98 (P), 0x15F310 (M) | Difficulty and driver strength |
| Battle | [battle_driver.cpp](../src/battle_driver.cpp), N | Nearest car, rechosen every 0.65 s |
| Other arena modes | 141C60, 1500D0, 154670, 1584F0, 15A7D0, 1620B8, M | One driver per mode |

### Why Gauntlet breaks

1. **The result is backwards online.** State 0 means *wrecked*: the game reads its `IsWrecked()` flag and shows "Your car is wrecked". The multi-target code treats 0 as a hearse win ([decomp_asymmetric_events.cpp:1488](../src/decomp_asymmetric_events.cpp#L1488)).
2. **It runs in every default online Gauntlet.** [match_rules.h:213](../src/match_rules.h#L213) always picks at least one target, which selects this path even with a single hearse.
3. **The test locks the bug in.** [decomp_asymmetric_events_test.cpp:386](../tests/decomp_asymmetric_events_test.cpp#L386) labels the wreck flag "finished".
4. **The first wrecked hearse ends the event**, even with others still driving.
5. **All hunters chase one car.** Eight AI functions read the single target `0x3CD584` directly: 147BF8, 147F10, 148178, 148540, 1485F0, 1486A8, 148838 and 149280.
6. **No human means no target.** The slot becomes −1, so all-AI games have no hearse to chase.
7. **Extra targets may not be in hearses.** Targets are the lowest slots, while car models are assigned elsewhere.
8. **Offline, more than one lap can misjudge.** A hearse wrecked after a completed lap appears to still rank first (0x14A1C8). I inferred this from the lap maths.

### Where `AiTraits` plugs in

| Trait | Arena modes | Races | Battle |
|---|---|---|---|
| `aggression` | Dice weights in 145498 and 145718 | Chase length 16C0B0, tactic weights 16CE58 | Speed and rechoose time |
| `risk_taking` (Kamikaze) | Allow hits near `ringout`; ignore own damage | Raise ram tactic weight | Full speed when badly damaged |
| `self_preservation` (Survivor) | Prefer open space; hit just often enough to avoid the 30 s idle limit | Raise the cautious tactic weight | Flee when damaged (reuse the Tips flee code) |
| `intelligence` | Score targets by angle, distance and damage | Skill 15F310, look-ahead settings | Route finding, **plus new obstacle avoidance: none exists** |
| `grudge_memory` | New per-car table fed by contact 140E18 | Scale 16BCD0, add fading | Same new table |

Keep one native `AiTraits` per car, seeded from the match seed and changeable by `.eodmode` during play. Each brain should return only an intent (target, goal, style), which the driving layer carries out. Online, the host must own every trait change.

---

## 4. Top 5 hidden traps

1. **Single-target globals** `0x3CD584` (22 functions) and `0x3CD8F4` (11 functions). The C++ target list sits beside them and most code ignores it.
2. **One global referee** (`0x3CF194`, started flag `0x3CF198`, damage `0x3CF190`). It is empty in lap races, so any new hook silently does nothing there.
3. **Shared arena state** `0x3CD650` and `0x3CD580`. Spawning, ring-outs and AI all read them, and a missing outline flips the spawn mode for good.
4. **`match_rules::active()`** ([match_rules.h:54](../src/match_rules.h#L54)). One setting switches Gauntlet and Detention to different code, and that path **skips `EOD_DIFF`**.
5. **Shared random numbers and "human" checks.** Arena AI choices and Gauntlet's invented scores draw from the same random stream, so changing AI changes results. Derby also ends when no *human* is left, which breaks all-AI games.

### Recommended order

Extend the existing tests rather than adding new ones. Each slice also needs a run in the real game.

| # | Slice | Test gate |
|---|---|---|
| 1 | **Gauntlet and Detention:** one native target list, correct result | `DecompAsymmetricEvents`, `MultiTargetAsymmetricEvents`: wreck = hunters win; finish = hearse wins; 1 of 3 wrecked = keep going; no humans still gives a target; every live hearse gets a hunter |
| 2 | **Event contract:** one native interface, including lap races | `DecompRaceTrailerChain`, `netplay_rules`: every event type gets a non-empty contract; same start, out and finish order as today |
| 3 | **Derby family and ring spawn** | `DecompRaceTrailerChain`: `EOD_DIFF=1` clean at retail counts; at 30, 64, 100 and 128 cars no overlaps and all inside; all-AI derby reaches one winner with no invented kills |
| 4 | **Arena AI and `AiTraits`** | `battle_driver_controls`: same seed gives same choices; Kamikaze gets more hits and dies sooner than Survivor over many seeds; a mid-match change applies on the next decision |
| 5 | **Wrangling, Survival, Red Rover** | `DecompAsymmetricEvents`: role counts, timers, ring-outs and ties |
| 6 | **Lap rules, Trailer, Chain** | `DecompRaceTrailerChain`: Last Man counts per lap; breaks at 3.05 m and 10 m; rejoin at 5 s |
| 7 | **Race AI traits** | `DecompRaceTrailerChain`: neutral traits match retail choices; grudge rises with hits and fades |
| 8 | **Battle, CTF, Soccer, Point-to-Point, cut events** | `battle_bot_construction`, `netplay_modes_sync`: more than 16 respawns, more than 12 routed bots, more than 5 per team |

Slice 1 is first because it is a live bug and small. Slice 2 comes before the rest so each mode is rebuilt only once.

---

## Not fully traced
- What Wrangling's −10 damage value does further down.
- The exact name of each race tactic.
- The announcer's per-event table at `0x3D22E0`, and mode-specific cameras beyond the crash camera.
- The full driving maths inside each arena driver.
- How many outline points each retail arena has, so I can't say at what car count each one starts stacking.

---

## Corrections
These replace what the text above says.

- **Inverted flag, what it hit.** `0x2018E0(slot, place)` writes the post-race awards record (only while `0x3D17FC == 4`), not the online result list. Online places come from method +74 through `race_results.cpp` `master_places`, so a single hearse was judged right there. The live online faults were: the first wrecked hearse ended the event, extra hearses and buses were listed as hunters, and every hunter chased one car.
- **Retail bug, Gauntlet.** `0x149F90` ranks by laps driven > 0, so a hearse wrecked after its first lap came out ahead. Now ranked by state (0 wrecked, 1 finished).
- **Retail bug, Detention.** `0x166708` gives the bus place 2 when `0x166A38` (percent of runner laps prevented) is above 0, against its own results screen. Now the bus side wins above 0.
- **All-AI Gauntlet.** The hearse's own part (state 5, `0x148C88`) just races, so an AI hearse works. Only the seat and the target were missing.
- **Awards record.** `0x2018E0` had no limit: slot 20 and up wrote over the next fields. Capped at `kAwardsEntries` (`tools/recomp.py`, `INJECT_BEFORE`). **Still open:** `0x201938` (whole order at once; Battle, Soccer, Point-to-Point) has the same missing limit, for its count and for the slots it writes.
- **Stunt Man has no referee.** Its type fails `type & 0x600`; it runs on its own object at `0x3CF1A0`, one person alone.

## How complete is a mode
`build/eod --agent decomp_score` (MCP tool `decomp_score`, [decomp_score.h](../src/decomp_score.h)) measures it from the sources. The compiler kept each mode in blocks of neighbouring functions, so a mode's own code is a list of address ranges. A function counts once `config/hle.txt` puts C++ in its place. With `mode` it lists what is left, largest first.

A mode is fully decompiled when:
1. its own percent and `percent_with_shared` are both 100,
2. every `wrap` has 0 mismatches in its test and in a live race with `EOD_DIFF=<its addresses>`,
3. every constant and state in it has a plain name.

The tool proves only the first. A live run with `EOD_DIFF` set turns the raised object limits off (`mmo_pools::lifted_enabled`), so use at most 24 cars: 48 end in "PhobList: out of nodes".

## Race AI map
Owner goal (2026-12-29): the top difficulty dodges traffic, wrecks and chickens, drives a clean line, hunts people with a vengeance, and can go for the leader in any mode. The race AI sits in five blocks; `decomp_score` with the block name lists every function still to do. CamelCase and lower_case names are the original developers' own, from the game's strings. Roles are read from those strings and the code around them; only what the last paragraph says was traced line by line.

| Block | What it does | For the goal |
|---|---|---|
| AI skill and catch-up | `0x15EA98` picks skill per contest, track and Eve; `0x15ED10` applies it; `0x160018` reads `catchup.val` (`compare_car_pct`, `begin_t`, `effect_t`, `speed_factor`) | Difficulty levels get their own numbers here |
| AI racing line | `0x13A3A0`, `0x1393D0` place a car on the line; `0x13C0B8`, `0x13C2E8`, `0x13C4E0` "Proxer" work out gaps between cars | Input for a clean line and for dodging |
| AI look-ahead | `0x163560` reads `lineinfo.val` (`min_lookahead`, `max_lookahead`, `exit_path`); `0x15DDE0` reads per-track exceptions (`moveout`, `rightwall`) | How early a driver reacts |
| AI driver | `0x192378` loads `moveout_factor`, `pushout_factor`, `min_temperance`, `pass_hys_*`; `0x193C48`, `0x193718`, `0x195998`, `0x197008` not traced yet | Passing and weaving. It never reads the wreck state (+0x1BE8) or the weapon list: a wreck is a slow car on the line, a chicken does not exist. Only the drivers of `ai_intent.h` dodge both |
| AI tactics and grudges | `0x1689E0` builds the "Director": per car a `VengeanceTG`, plus two weighted lists | Aggression, who is hunted, and how |

`0x1689E0` fills the lists by weight: attack = Spinner 6, RearEnder 10, Checker 10; position = Blocker 2 and 10, Checker 15. `0x1699B0` gives each driver one random starting rival (0 to 9984 per other car, highest wins) and reads `vengeance_idle_t`. "Hunt the leader" belongs in the target choice, `0x16CB10`.

## Slice status

### 1. Gauntlet and Detention: done
- [hunt_targets.h](../src/hunt_targets.h) `hunt::Targets` holds who is hunted, what became of each, and which hunter chases which. Globals `0x3CD584` / `0x3CD8F4` only mirror `lead()`.
- Targets: cars in the event's chassis ([special_chassis.h](../src/special_chassis.h)), people first, then the first person, then lowest slots. Online the guest keeps an ordinary car in seat 0 and the host has the hearse further back, so a person alone is not proof. `seat_hunted_drivers` in [battle_bots.cpp](../src/battle_bots.cpp) puts AI drivers in the missing hearses and buses.
- One human target takes the `diff_run` ports; everything else (`extended()`) takes the native rules in [decomp_asymmetric_events.cpp](../src/decomp_asymmetric_events.cpp).
- Detention's own code is all C++ (35 of 35 functions). The brain its runners get (`0x165CE8`) has no plans of its own; how they drive is the shared race AI.
- Gauntlet code below `0x147CD0` and its HUD still read the single global. `SeenTarget` sets it per call. Blockades (`0x148838`) follow the lead only.

### 2. Event contract: done
- [event_contract.h](../src/event_contract.h) `events::kContracts`: all 33 events of the retail list `0x3C3A70` and 6 cut ones, each with referee, start, out, finish, order and who closes it online.
- `events::over()` and `events::still_in(slot)` answer for the running event, lap races included. They are also the game's own entry points `0x1DA4E8` and `0x1DA528`.
- Read by `event_completion_mode`, `mode_kind_from_event_type`, `classify_mode`, `race_results.cpp`, `session_start.cpp`, `battle_bots.cpp`.
- Start, Out, Finish and Order are descriptions so far: placing, update and ranking still run in each referee. Slices 3 to 8 move them behind the contract.

### 3. Derby family and ring spawn: done
[grid_spawn.cpp](../src/grid_spawn.cpp) places by distance along the outline and adds inner rings. An all-AI derby runs to its last car. Tests: `RingSpawn`, `battle_bots_test`.

### 4. Orders and `AiTraits`: done for the native drivers
- [ai_intent.h](../src/ai_intent.h) `ai::Want`, `ai::Traits`, `ai::Brain`: pure, no event checks. [ai_ground.h](../src/ai_ground.h) gives them walls and holes.
- [match_control.h](../src/match_control.h) binds them to the game, [match_script.h](../src/match_script.h) holds the words of the JSON interface, [event_rules.h](../src/event_rules.h) the rules (zones, roles, weapons, damage, speed, health, who can be a target). Host decides, guests get the result.
- Limits: the retail referees except Battle and Derby keep running beside a match. Lap races have no referee end. A match countdown does not freeze cars and shows a second red count after the game's own, so it is 0 by default. Drivers do not weigh ground surface types.

### 5 to 8. Every mode: own code 100%
Wrangling, Survival, Red Rover, lap dares, Trailer, Chain, race AI, Battle, Capture the Flag, Soccer, Point-to-Point and the cut events. `Traits` do NOT reach the retail race AI; its tactics and grudges stay as the original has them. `Traits` reach it through [race_drivers.cpp](../src/race_drivers.cpp) only for Legend, hunt the leader and Capture the Flag.

### Cars and the race around them
- `src/decomp/*.cpp`, one file per block; `decomp_score` lists the blocks. Which functions a race runs at all: `config/race_census.txt` (4,080, from races of 23 events).
- Ports were drafted from the program by a tool and then proven, so many locals still carry numbers (`v34`) instead of names.
- Proof per port: `eod_decomp_parity_test [rounds] [address]`, original and port side by side in random worlds; then `EOD_DIFF` in live races.
- Traps the random worlds do not show: a port that forgets a float result (`kDiffFloatRet`), found by a race that hung while loading. `EOD_ORIG=<from>-<to>,...` runs the originals in a range, to halve the way to a faulty port.
- A port that returns a float but is not marked `kDiffFloatRet` leaves a stale number and compares equal. `0x210FA8` did: every race ran behind the grey LOADING screen while state, frame rate and `EOD_DIFF` all looked right. `eod_decomp_parity_test` now reads the callers in `gen/` and fails such a port. Always look at a picture before believing a frame rate; draws per frame says nothing (2 or 3 in a healthy race).
- Capture the Flag is on the disc in the split-screen lists only (12 tracks, own `start_point`, layout `c_capture.va0`; `c_battle` overruns its base table). Its referee: +4 bases, +8 their places, +0x8050 carrier, +0x8054 / +0x8058 base that has / wants the flag. It has no computer drivers of its own.
- King of the Ring has no ring data on the disc (`arena_ring_radius`, `arena_ring_center`) and Egg Trailer Race is a plain trailer race without eggs: neither is offered.
- Harmless in `EOD_DIFF`: upper half of `$v0` only; `$v0` after a void function (mark `kDiffNoResult`); allocating functions before 2026-12-30, when the memory pools under the stack were not put back between the two runs. A function that waits for the disc or a frame can never end inside a comparison: leave it and its callers out (`12EE40`, `132568`, `33BF98`, `33ACB8`).

## Trailer as a vehicle
A trailer is a full car object from the same setup `0x185470`: mass, engine, gears, tyres, wheelbase all come from its info. Different: driver kind `0x56`, hitch fields from +0x1C58, collision box 0.762 m shorter in front unless the event has the chain flag `0x8000`. An event record holds kind +0x00, driver +0x68, vehicle +0x6C, flags +0x70. `0x1116E0` appends one `0x56` record per driver. So a drivable trailer is a record of kind `P` or `A` with a trailer's vehicle id. Works offline for people and computers (vehicles 400-413; `car`, `other_car`). A person in one stopped the field picker `0x12A700` ("davmap: infinite loop"): `TrailersPassForCars` in [mod_cars.cpp](../src/mod_cars.cpp) lets it pass for an ordinary car while the field is drawn. Online still refuses trailers (`is_online_driver_choice`).

## Next, in this order (2026-12-30)
Owner rule: any wild setup must work whenever someone builds it, and the setup screen offers only what works. The owner's words for the goal: every function triggered in every type of race and race setup decompiled, so mods are flawless.
1. Done 2026-12-30: every function below `0x234000` is C++ or listed with its reason ("Everything below `0x234000`, part by part"). The rest of the game from `0x234000` up is the other decompile chat's work.
2. Done 2026-12-30: 14 ports stay hardly tested, listed with the reason in the same section.
3. Setups, each proven live offline and online: role, side and car model as free choices (50 attacking buses against 150 survivors in Detention, 127 Moth survivors against one human); chain race with 16 people in 8 pairs; a copied Trailer Race where every vehicle is a trailer; 200 cars or an honest limit.
4. Top difficulty for the retail race AI: dodge traffic, wrecks and chickens, clean line, vengeance, hunt the leader in any mode.
5. Burn the Hay, redesigned with the owner first.

## Still open
- **Chain with a person at both ends.** `netplay_towed::chain_drivers()` halves the seats in `netplay_session.cpp`; the second half becomes `towed_cars`. Each towing player's computer reports where the towed car hangs; only the host breaks hitches. Needs one owner per pair and a rule for wreck, finish and disconnect.
- **200 cars.** Fine already: slot ids on the wire (u8, up to 253), `ai::kMaxCars` and `match::kMaxCars` (256). Not fine: `battle_layout::kMaxCars` = 128 and the fixed tables behind it. `kRaceRecords` `0xA3000` (0x44 + N * 0x78, must end before `0xA7000`) holds about 136; also `kRaceStandings`, `kRacePairs`, `kLeadLapFlags`, `kAiCarInfoTable`, the weapon registry at `0xB4000` and the netplay masks.
- Two real machines online; look and feel (Awaiting Human Visual/Feel Sign-Off).

## Conditions and timed events in a match
- `Plot` in [match_script.h](../src/match_script.h): "when" lists (time, score, lit hay, cars left ...) that change rules, roles, zones and orders in mid-match. Built in: `kCrownRun`, `kEverythingRace`, `kBurnTheHay` in [match_events.h](../src/match_events.h). `Last Ring` and `Fiesta` in `tests/match_modded_events.h` are test events only: Battle Royale is retired and stays out of the menu.
- Red team: `match_red_team_test` (bad input, wrong hosts, impossible rules, both ways round).
- Fire: `ObjectFireMan` at `*(0x3DC094)`, records +8 stride 0x28, count +0x2808, state +0x24 (0 whole, 1 burning, 2 burnt), burns 12.5 s. [track_fire.h](../src/track_fire.h) counts, lights and regrows; 64 fires at once, 4 under `EOD_DIFF`. Hay: Gilroy 50, Ashland 41, Mankato 39, Hastings 25, other tracks none.

- `Match::rules()` reads, `Match::edit()` counts as a change and is sent to the guests. A guest drops pages older than the last it heard (`heard_`).
- Make what `mutator_hooks::hud` shows before taking `hud_mutex`: a call into original code may draw a frame on the same thread and take it again (froze online matches).

## Burn the Hay: parked
`PRESET_BURN_THE_HAY` is built but `preset_offered` hides it. The owner saw it on 2026-12-30: the other drivers circle and do nothing, and it feels thrown together. Cause: all farmers have `survive_passive` or `hunt_role`, no `ai::Want` knows about hay. Wanted: hay to set on fire with chickens and by touch, 3 minutes, builds keyboard control. Needs a design the owner agrees to, drivers with a real job (burn hay, guard hay), and play through the game MCP. Never proven: a chicken lighting hay, a run by keyboard that lights any (`game_key` holds keys while driving since this change; one unfinished script run scored 0).

## Everything below `0x234000`, part by part
All 5,709 functions of the game's own code are readable C++ (5,698) or listed here (11). One file per part in `src/decomp/`; 223 more stand in `src/decomp_*.cpp`, `src/car_damage.cpp`, `src/debris_pool.cpp`, `src/mmo_entity_pools.cpp`, `src/event_contract.cpp` (`grep "^<address>" config/hle.txt` names the file).

**Stay original, on purpose**
| Address | What | Why |
|---|---|---|
| `100000`, `100008`, `100178`, `100220` | first instructions of the program | clear registers and memory, console system calls; `kernel_run` starts there |
| `12D1B0`, `12D2C8`, `12D6D0` | the developers' stopwatch (`prof:`) | reads the console processor's counters; shows nothing in the game |
| `1DCFE0`, `1E0830` | wait for the drawing chip | goes away with the old drawing |
| `1DF0B0`, `1DF7A8` | developers' tests ("+collide_test", "v/vo") | nothing in the game calls them |

`116558` (original in-race menu) is replaced by the new Pause, not ported.

`eod_decomp_parity_test 200`: 5,614 functions, 957,632 comparisons, 0 differ.

**Hardly tested (14).** Random worlds cannot finish these; reason and other proof:
- Never end, by design: `100CE8` (bad disc picture), `100F40` (developers' paint screen).
- Developers' picture and falling-body tests with loops over whole pictures, never called: `209178`, `2096C0`, `20A170`, `20AE08`, `1E4610`.
- Wait for another function to change a state: `175470`, `175550`, `175758` (physics thread at race start and end; run in every live race).
- Need long real lists: `13D550` (racing line from `.val`), `13AF48` (gaps between cars), `1DF480` (heights of a ground grid), `1E3168` (panel shapes). A few worlds end and agree; the rest is proven only by live races.

**Parts.** "Keeps state in" are the globals a part writes most. "Called by" lists files with the most calls; "pointers only" means through method tables. Files are inside the archives of the disc (`common.res`, `race.res`, `<track>.trk`, `<car>.car`); a mod's folder is read the same way.

| File | Addresses | What | Data files it names | Keeps state in | Called by |
|---|---|---|---|---|---|
| `app` | 100218-101488 | Program start: archives, services and the order everything is set up and shut down in. | `genesis.res` `uibig.res` `uimem.res` `common.res` `race.res` `logos.pss` `badmedia.img` | 433088 3D9370 3D818C 3C3A57 | ai_racing_line race_loop race_session scene track_motion |
| `race_screens` | 101510-107E28 11B028-11F9C0 | What stands on the screen during a race: overlays, countdown, messages, places and boxes. | `finalpos2.art` `finalpos.art` `finalfnt.gtx` `impactol.gtx` `humanist.gtx` `ceventframe.art` `outerframe.art` | 3C41B8 433328 433338 3C4244 | soccer race_loop eves jump_events replay_screens |
| `event_list` | 107E38-109570 | The lists of tracks and events: tracks.val and events.val, and what an entry holds. | `events.val` `tracks.val` `*.trk` `c-%s%d%s.img` | 436CE0 436CEC 436CE8 436CE4 | event_names app replay_screens |
| `event_names` | 1095A0-10B830 | Names and records: which event type and which track a name stands for. | - | 3C39D4 434800 434804 434810 | replay_screens event_list game_files eves cameras |
| `replay_screens` | 10B858-110FF8 | Replays: buttons, the analysis page, loading, saving, and the map of a track (track.val). | `*.rpl` `replayps.art` `Replay2.lyt` `replay.rpl` `jwheel.stp` `jdetent.stp` `shift.img` | 437AA0 437AFC 3C3C60 3C3C5C | pointers only |
| `race_loop` | 111000-11ACC0 | The loop a race runs in: pause, finish, pit stalls and the ghost car. | `racesnd.res` `uibig.res` `race.res` `%s.trk` `track.val` `%s.car` `%sstate/%s.ste` | 437BA4 3C39D4 437BA0 437C00 | eves replay_screens race_screens ai_racing_line race_frame |
| `eves` | 11F9E8-127DE8 | Eves and their contests: what is on offer, in which order, and what comes next. | `flags-bl.art` `flags-ch.art` `flags-wh.art` `flags-gr.art` `flags-yl.art` `race_info.art` `stoplight.art` | 3C4BF8 3C4BEC 3C4BE8 4394F0 | race_screens ai_skill flyover race_loop awards |
| `roster` | 128090-12DF20 | Who takes part: drivers, their cars, points and prizes. | `ct.res` `*%s/%s.tex` `%s%d.tex` `dirt.val` `buycar.val` `car_stats.val` `common.res/unlock.val` | 439700 439704 3CBF40 439F58 | race_loop game_files ai_racing_line eves race_screens |
| `game_files` | 12E030-12EF30 12FD30-133B30 | The files of the game: archives, what is loaded from them, and the memory it is loaded into. | `%s.bnk` `uitrack.trk` | 3CCFB8 3CCFB4 3CC458 43A0DC | race_loop app interlude ai_tactics race_frame |
| `random` | 12EF50-12FD28 | Random numbers of the game and the pools small objects come from. | - | - | ai_tactics cameras race_frame arena game_files |
| `terrain` | 134048-1379C0 | The ground of a track: surfaces, heights and sections. | `*locale.res/usenglish_lang.lng` `res/usenglish_lang.lng` `*locale.res/usenglish_units.val` `res/usenglish_units.val` | 446C68 43A620 43A624 3CD00C | player_controls controllers event_list replay_screens car_setup |
| `ai_racing_line` | 137A68-13EDA0 | Race AI: centre and racing lines of a track, and the distances between cars along them. | `%s.val` `ModfySet.res` `TruckSet.res` `Paint256.res` `HobbySet.res` | 3CD100 3CD180 3CD1B4 446D48 | ai_tactics ai_driver lap_rules race_loop gauntlet |
| `line_table` | 13EEF0 | Numbers read off a racing line. | - | - | arena |
| `arena` | 13F1E8-145AD0 | Demolition Derby, Push-Off, Knock-Out and Red Rover: rules, ring-outs and the drivers of the arena. | - | 446D84 446D78 446D9C 446D8C | king_of_the_ring point_to_point soccer survival ai_racing_line |
| `jump_events` | 145B78-147648 | Jump for Dough and Accuracy Jump, two events that were cut from the menus. | - | 446DC4 446DA8 446DC8 446DB4 | referee |
| `gauntlet` | 1476C8-14A1C8 | Gauntlet: hunters, blockades, the hunted car and the screen texts. | - | 3CD588 446DE4 446DD8 446DFC | dares ai_tactics flagpole lap_rules point_to_point |
| `soccer` | 14A240-150FC8 | Soccer: ball, goals, teams and their drivers. | - | 3CD5B0 3CD5B8 3CD5B4 446E88 | referee ai_look_ahead ai_racing_line cameras |
| `referee` | 1511F0-151C50 1D9290-1DAE28 | The referee every event with rules of its own is built on, and the start positions. | `*%s.trk/%s.va0` | 3CF1A0 48E394 3CD650 48E390 | race_screens home_town jump_events king_of_the_ring arena |
| `point_to_point` | 151D08-157AA0 | Point-to-Point: checkpoints, routes and their drivers. | - | 3CD6C8 3CD6CC 3CD6D0 3CD6D4 | ai_racing_line lap_rules referee |
| `king_of_the_ring` | 157AA8-159578 | King of the Ring, an event the original game never offers. | - | 3CD728 3CD724 3CD720 3CD72C | ai_racing_line referee |
| `wrangling` | 159590-15B978 | Wrangling: the quarry, the wranglers and the rounds. | - | 446F2C 446F24 446F20 446F28 | ai_racing_line |
| `stunt_man` | 15BBE8-15D8C8 | Stunt Man, cut from the menus and restored. | - | 446F44 446F3C 446F38 446F40 | referee ai_racing_line jump_events |
| `ai_skill` | 15D9A0-160698 | Race AI: difficulty, speed factors, catch-up (catchup.val) and track exceptions. | `catchup.val` | 3CD75C 3CD750 3CD87C 3CD874 | ai_racing_line console ai_driver lap_rules ai_look_ahead |
| `survival` | 1606A0-163288 | Survival: the save circles, the timer and the drivers. | `p2ptarg.tex` | 3CD8A0 447024 447020 44701C | ai_racing_line referee |
| `ai_look_ahead` | 1633B0-164318 | Race AI: how far a driver looks along the line and where it leaves it (lineinfo.val). | `lineinfo.val` `carclass.val` | 3CD8CC 3CD8A8 3CD8D0 3CD8B0 | ai_racing_line eves roster |
| `capture_the_flag` | 164358-165C78 | Capture the Flag: flags, bases and the drivers. | - | 447050 44704C 447048 447054 | pointers only |
| `battle` | 166B00-167FE0 | Battle: kills, respawns and the ranking. | - | 3C4190 447084 44707C 447078 | referee |
| `ai_tactics` | 167FF0-16EF50 | Race AI: who a driver goes after and how. The Director, grudges (VengeanceTG), chase chains and the tactics | - | 3CD9F8 3CD954 3CD950 3CD9F4 | lap_rules |
| `home_town` | 16EF58-170FE0 | The town of the Career as a place to drive in: gates, entrances, cars for sale and other drivers. | - | 3CDA00 3CDA04 4470E0 4470DC | ai_racing_line referee |
| `dares` | 171030-172F80 | Stop-and-Go and Whip Around: the stops, the turns and their screen texts. | `interlude.art` `impactol.gtx` | 3CDA28 3CDA24 3CDA80 3CDA78 | home_town ai_tactics race_session challenges event_props |
| `challenges` | 173118-1746A8 175220 | Challenges on the road in Career. | - | 3CDA7C 3CDA24 3CDA28 3CDA34 | eves ai_driver race_screens ai_skill ground_contact |
| `hitches` | 174A80-174D88 1ADA40-1ADFD8 1DB158-1DB398 | Trailers and chains: what holds two cars together, and the races built on it. | - | 483E1C 483E18 483E20 48E39C | awards race_session world |
| `race_session` | 175468-177400 | A race from loading to the results: phases, the clock, messages and physics settings. | `track.sol` | 3CDA9C 3CDAC8 4472C8 4473FC | race_loop lap_rules flyover ground_contact race_frame |
| `world` | 178378-179F40 | The world of a race: its moving things, the physics steps and the participants. | - | 447444 4473C8 4473CC 4473D0 | race_session home_town referee lap_rules bodies |
| `bodies` | 17A490-17DD38 | Moving bodies: pose, forces, impulses and the contacts between them. | - | 3CE3EC 3CE3E8 3CE3F0 44AD08 | obstacles tyres collision_shapes hitches panels |
| `chicken_flight` | 17E968-17F530 | The chicken: its flight, its rain and what is left after it bursts. | - | - | pointers only |
| `player_controls` | 17F5D0-183FB0 | What a controller does to a car: dead spots, overshoot and speed of wheel and pedals. | - | 3CE4BC 44AD70 44AD50 44AD54 | race_session car_setup human_driver |
| `car_setup` | 184098-187BC8 | What a car is built from: engine, gears, driver aids, wheels and collision shapes. | - | 3CE548 3CE4F0 3CE4D8 44AD70 | net_car player_controls tyres collision_shapes race_session |
| `car_step` | 187BE8 | One physics step of every car: springs, tyres, drive, brakes and the forces of what it touches. | - | - | pointers only |
| `car` | 188FB0-18DBF8 | A car in a race: controls, damage, wreck state, panels and return to the track. | - | 3CE4E4 44AE58 44AE50 44AE4C | arena flyover king_of_the_ring point_to_point soccer |
| `human_driver` | 18E280-1919E0 | The human driver: controls, shifting and the switch between player, AI and replay. | - | 3CE698 3CE564 482560 3CE55C | car_step replay_screens |
| `ai_driver` | 1919E8-198D08 | Race AI: passing, moving out of the way, pedals and steering wheel. | - | 4826F8 48270C 3CE7A4 4826FC | arena ai_racing_line home_town king_of_the_ring point_to_point |
| `collision_shapes` | 198D10-1A2CA0 | Collision shapes and how they meet the ground, each other and a car. | - | 3CE7B4 482728 482724 482730 | obstacles track_objects car_setup cameras net_car |
| `net_car` | 1A2E10-1A63F8 | The original network car. | - | 3CE7C8 3CE7CC 4827E4 4827E0 | world controllers ai_driver ai_racing_line human_driver |
| `controllers` | 1A6558-1A9F60 | Controllers: buttons, sticks, rumble and which player holds which. | - | 483DE0 483DF0 483DE8 3CE7D0 | player_controls obstacles car_setup net_car world |
| `obstacles` | 1AA038-1AD4F0 1AE088-1AFEB0 | Things on the track that are not cars: posts, barrels, balls, horses, and what they do when hit. | - | 3CE8E4 3CE7D8 3CE8EC 48493C | player_controls car_setup race_session race_results bodies |
| `race_results` | 1B0018-1B0FD8 | Lap times, results and records of a race. | - | 48493C 484938 484948 483E88 | lap_rules tyres ai_skill obstacles race_frame |
| `tyres` | 1B11C8-1B3EC8 | Tyre grip, tyre wear and wheels that came off. | - | 484E50 483E8C 484940 3CE90C | ai_skill lap_rules obstacles race_results race_session |
| `lap_rules` | 1B4060-1BC3F8 | Lap races: race state of every car, lap crossings, finishing order, recovery. | - | 485284 4852A0 485080 485090 | feats ai_driver race_session ai_tactics gauntlet |
| `collisions` | 1BC488-1BDFE0 | Which pairs can meet, and the sound of it. | - | 3CE928 4853B4 4853B8 | lap_rules collision_shapes race_session |
| `track_tree` | 1BE050-1C0D60 | A track cut into boxes, to find quickly what is near a car. | - | 4853E4 3CE930 4853E0 4853CC | replay_screens lap_rules collisions race_session race_loop |
| `track_objects` | 1C1240-1C1F68 | Static objects of a track, sorted for a quick search. | - | 485630 485634 | event_objects track_tree |
| `cameras` | 1C2110-1D1E08 | Cameras: chase, trackside, replay and the ones a race opens with. | `camera2.val` `camera3.val` | 3CE9C4 3CE9D4 48D27C 48D28C | race_frame race_session race_screens track_tree |
| `race_frame` | 1D2BF0-1D5FA8 20E198-20F2D8 213120-213FE8 | What happens once a frame of a race, in order. | `qcamera3.qrs` `qcamera3.val` `damage.tex` | 495240 495244 495C90 495248 | replay_screens race_screens cameras race_loop car_looks |
| `ground_contact` | 1D6008-1D8F58 | Spotter calls and setting things down on the ground. | - | 48E22C 48E228 48E204 48E224 | referee human_driver arena point_to_point flyover |
| `flagpole` | 1DB428-1DCFD8 | Flagpole Race: the pole and who went round it. | - | 3CF208 3CF1F8 48E3B8 48E3B0 | ai_tactics hitches |
| `car_masses` | 1DD050-1DF480 | Masses, springs and constants the car solver works with. | - | 494D28 494D1C 494D2C 494D30 | car_setup collision_shapes |
| `panels` | 1E0558-1E3F88 | Doors, hoods and lids: hinges, tearing off and lying about. | - | 494D30 494D08 494D28 494D2C | car_masses collision_shapes car_step ragdoll_test car |
| `ragdoll_test` | 1E4610 | The developers' test of a driver's body falling. | `guy2.mod` | - | pointers only |
| `driver_body` | 1E6A70-1E6E40 205A58-206ED8 20C800-20D118 | Joints, loose particles and poses: hoods, doors and the body of a driver. | - | 495178 494DA8 | xray car_looks ragdoll_test car_setup animation |
| `flyover` | 1E6E90-1E9E78 | What is shown before a race: the script of pictures, words and camera places. | `intrlude.val` | 494F1C 494F30 494F28 494F24 | interlude_editor race_session awards car_step |
| `interlude_editor` | 1EA5E8-1EBDD8 | The developers' editor for the scenes before a race. | `qintrlud.qrs` `qintrlud.val` | 3CF2EC 3CF9DC 3CF308 3CF7C4 | pointers only |
| `interlude` | 1EBE78-1F0348 | The short scenes before a race. | `intrlude.txt` | 3CF234 3CF9DC 3CF2EC 3CF4B0 | interlude_editor awards |
| `awards` | 1F03F0-202FB0 | Awards after a race: what is counted for each of them, and who gets which. | `intrlude.val` `titles.val` `awards.val` | 3D17FC 3CF9DC 3CF2EC 3CF4B0 | arena interlude_editor race_screens eves feats |
| `feats` | 203150-205A50 | Style points during a race, feats and their prizes. | `popupfnt.gtx` `common.res/feats.val` | 3D18B0 3D1814 3D18C0 3D18C8 | race_session race_screens eves lap_rules human_driver |
| `car_shadows` | 206F90-2081F8 | Shadows under cars: the box around a body and its outline on the ground. | - | 495180 | race_frame interlude collision_shapes ragdoll_test app |
| `picture_tools` | 208230-20B078 | Tests of the developers, and pictures cut down to few colours. | `sphere.mod` | 3D1A60 3D1964 3D1A64 3D1960 | app |
| `fonts` | 20B198-20B870 | Letters: fonts and lines of text. | - | - | pointers only |
| `animation` | 20B8D0-20DE68 | Movement of figures from files (.an0): frames, buffers and poses. | - | 3D1A68 | event_objects |
| `car_passes` | 20F4A0 218E68 21C370 | The passes over every car that is drawn: level of detail and light, moving parts, and what goes to the draw list. | - | - | event_props race_frame |
| `event_props` | 20F508-20FA98 | What an event sets on a track: stop signs and the flagpole. | `flagpole.mod` | 495CAC 495CB0 | replay_screens scene race_loop |
| `scene` | 2100C0-212FE0 | The scene of a race: views of the players, options, and what the ground is made of. | `socball.mod` `socshad.mod` | 495CAC 495CB0 3D1AFC 3D1B0C | replay_screens fire race_loop eves race_screens |
| `display_lists` | 214060-214D20 | What is drawn, in which order: lists of models and the passes over them. | `cenvmap.tex` `envskyn.tex` `envsky.tex` `envroadn.tex` `envroad.tex` `envsky.mod` | 3D1BC0 3D1C18 3D1B2C 3D1B28 | scene event_objects race_frame |
| `space_tree` | 215658-2165D0 | A set of triangles cut by planes: finding what a line or a ball touches. | - | 496218 3C39D4 3D1C34 3D1C3C | display_lists track_space event_objects |
| `track_space` | 216A80-217A28 | A track cut into rooms: which part of it a point lies in. | - | 3D1C68 3D1C6C 3D1C50 496210 | scene event_objects space_tree |
| `car_looks` | 217A50-21CAD8 | How a car looks: gauges, damage, glass, smoke and its parts (VisualCar). | `%s.car/lod_hi.val` `%s.car/lod%s.val` `%s1.tex` `%s.car/%s%d.mod` `%sb.mod` `01c.tex` `template01c.tex` | 3D1C8C 3CE980 496270 49626C | car_passes scene weapon_models fire |
| `world_events` | 21CAE0-21CD90 21F140 | Who is told when something happens in the world of a race. | - | 3D1DFC | race_frame fire |
| `xray` | 21CDF8-21DF20 | The see-through view of a car: springs, shafts and shocks. | `spin_l.mod` `spin_r.mod` | - | car_looks |
| `console` | 21DF40-21F0E8 | The developers' console: typed commands and named values. | - | 49646C 3D1CE0 3D1DFC 496468 | race_frame |
| `wheel_looks` | 21F190-2219A0 | How wheels look: classes, sizes, dirt, and wheels that came off. | `%s%d.mod` `%s1.mod` `%s.val` | 3D1E0C 3D1E08 496470 496484 | car_looks console car_passes scene track_things |
| `object_kinds` | 2219E0-221FF8 | Kinds of objects a track can hold, by name. | `turn.tex` | - | track_motion |
| `track_things` | 222060-223F98 | Things a track file can hold besides solid objects: flares, effects, water, scoreboards, rotators, named points, sun, sky, fog and light. | - | - | drones cloth scoreboards track_motion |
| `scoreboards` | 224300-224558 | Scoreboards on a track: finding their digits and showing places on them. | - | - | track_things |
| `sun_shadow` | 224728-224878 | The direction of the sun, and the shadow it throws on the ground. | - | - | track_things |
| `wobble` | 224E10-2251D8 | Objects of a track that wobble when a car hits them (WobbleObject). | - | - | drones track_motion track_things cloth scoreboards |
| `track_motion` | 225330-227A18 | Parts of a track that wobble or move, and the light and height of its ground. | `health.mod` | 4964D0 4964D8 4964DC 3D2098 | scene race_frame car_looks chicken_flight event_objects |
| `weapon_models` | 227A90-228230 | The chicken a car carries and throws. | `sphere.mod` `boomchik.mod` | 3D2098 3D20F8 3D209C 4964E8 | track_motion event_objects |
| `cloth` | 228238-22C0F0 | Cloth: flags, banners and fabric that hang from anchors and move in the wind. | - | 3D2130 3D2134 3D211C 3D2120 | race_frame event_objects |
| `event_objects` | 22C0F8-230DC8 | Objects an event puts on a track (obstacle.val): what they are made of, weigh, sound like and burn like. | `def_objects.val` `c_career_win.val` `c_eve_win.va0` `race.res/obstacle.val` `%s.trk/obstacle.val` `track.bsc` `track.bsp` | 3D21A0 3D217C 3D2188 3D216C | race_frame event_props scene |
| `drones` | 230E20-234468 | Drones: things that travel along a path on a track. | - | 3D21B0 3D21AC 496530 | pointers only |

### Value files: which words each reader knows
`.val` files are text: named groups of `name value`. A word not listed here is ignored by the original. Vectors are three numbers.

| File | Read by | Words |
|---|---|---|
| `tracks.val` | `event_list` | `track name longname legal_string leagues`; at most 40 tracks |
| `events.val` | `event_list` | `event name event_type event_id max_cars league track time date miles laps name2 hardcore_enabled`; at most 80 events |
| `track.val` (in a `.trk`) | `replay_screens`, `race_loop`, `ai_racing_line`, `lap_rules` | map: `scale origin yaw`; pits and start: `greenflag_lon flag_offset rtt_greenflag_lon rtt_pack_lon pit_over pit_side pit_side_2 line_basename max_pack_size yellow_flags can_pit actual_length_miles`; rules: `shortcut_check_lon pitlane_penalty1 pitlane_penalty2` |
| `lineinfo.val` (track) | `ai_look_ahead` | `lineinfo default min_lookahead max_lookahead min_lookahead_m min_t max_t min_dist curv_dist curv_t exit_path exceptions lookahead` |
| track exceptions | `ai_skill` | `exception on_lon off_lon on_t moveout passout width push_sensitivity rightwall lookahead_f checks` |
| `catchup.val` | `ai_skill` | `compare_car_pct begin_t effect_t speed_factor rtt_speed_factor`; without the file there is no catch-up |
| skill | `ai_skill` | `easy_skill_range skill_range power_factor_hp_effect start_power_factor power_fade_interval pushpass_factor moveout_factor` |
| AI drivers | `ai_driver` | `moveout_timer_f yellow_moveout_f moveout_factor pushout_factor min_temperance pass_hys_min pass_hys_max min_hangout max_hangout push_lat_sens force_ytc_on` |
| `carclass.val` | `ai_look_ahead` | `chassis` and its lines |
| driver and vehicle lists | `roster` | `driver vehicle name number sample rank chassis texture_name body_style (chevy pontiac ford dodge) body_color is_trailer display_number is_demo_car`; name 63 letters, texture name and number have limits too and stop the game when broken |
| `car_stats.val`, `buycar.val`, `dirt.val`, `unlock.val` | `roster` | `car_stats speed handling durability`; `schedule type points track car` |
| car set-up | `car_setup`, `player_controls` | `steer_/throttle_/brake_` with `dead_spot`, `overshoot`, `speed`; `nonlinear_steering force_feedback speed_sens_steering` |
| tyres | `tyres` | `magic_b..e frict_load1/k1/load2/k2 stiff_load1/c1/load2/c2 camber_stiff camber_peak camber_grip long_stiff long_frict ref_width` |
| `lod*.val` (car) | `car_looks` | gauges `speedometer tachometer oil_pressure_gauge oil_temp_gauge water_temp_gauge volt_gauge fuel_gauge shift_light` with `offset axis min scale val1 val2`; parts `model tex shadow mirror neck butt wheel hood shifter siren xray_model wheel_class`; bones `first_bone last_bone group_mask` |
| wheel classes | `wheel_looks` | `base slow_remap fast_remap dimensions tire_diameter rim_diameter width lod dist` |
| `obstacle.val`, `def_objects.val` | `event_objects` | place: `frame64 origin local_frame drop_height shortcut_side`; look: `model shadow composite extend_dist cutoff_dist anim anim_model anim_stream looped`; body: `mass surf_type friction rad hit wid len phys_model inner_rad ring_rad bottom_rad top_rad rolling_linear_decel_g`; effect: `flammable fire_flags flashing fabric effect sound volume` |
| cloth (in a mesh table) | `cloth` | `offset color col_density row_density anchor flag career_win rigid gravity wind drag random_wind texture` |
| paths | `drones` | `pool start init finish loop interval_min interval_max` |
| `checkpnt` | `point_to_point` | `path start_mod end_mod speed min_radius max_radius min_lookahead max_lookahead finish_speed go_directly_dist repath_thresh curvature_dist curvature_scale laps placer_help placer_dist gate_race` |
| arenas | `referee`, `arena`, `survival`, `king_of_the_ring` | `arena_place_a arena_place_b arenabnd damage_factor ai_count`; `attacker_start points safe_bound`; `arena_ring_radius arena_ring_center` |
| jumps | `jump_events`, `stunt_man` | `jump_start jump_stop targets target circle value takeoff_1 takeoff_2 legal_landing good_landing stunt_dir time_limit ai_awesome_time ai_terrible_time bound_list car_start_loc car_start_dir` |
| home town | `home_town` | `home junkyard sold_car maltshop entrances gate_positions gate1_start gate2_start paintshop` |
| `camera2.val`, `camera3.val` | `cameras` | `camera_count cam location_x/y/z fov new_fov type ex_1..3 radius group event start_long end_long rumble region_sphere namedcam` |
| `intrlude.val` | `flyover` | `interlude_name duration action_list type origin fov dir accel sample speech text title who where spacing order speed overlap immediate` |
| `titles.val`, `awards.val`, `feats.val` | `awards`, `feats` | `title type name award desc`; `feat value prize name friendly_name desc` |

### Limits of the original
What happens past them: "stops" = the game ends with a message, "ignored" = the rest is left out. Values raised since stand in `src/battle_layout.h` and `src/mmo_entity_pools.cpp`; `EOD_DIFF` runs with the original ones.

| What | Most | Where |
|---|---|---|
| Tracks / events in the lists | 40 / 80, stops | `event_list` |
| Static objects on a track | 1,024, stops | `track_objects` |
| Moving parts of a track: kinds, objects in a group | 32 / 128, stops | `track_motion` |
| Effect sources / rotators / cross-faders / water on a track | 32 / 16 / 48 / 1, stops | `track_things` |
| Cloth: uniform / non-uniform / by hand | 32 / 8 / 4 | `cloth` |
| Paths for drones / curved paths / drones / pools / objects in a pool | 6 / 4 / 32 (64 on curved) / 8 / 8 (16 on curved) | `drones` |
| Jump targets / save circles / alarms | 16 / 8 / 64 | `jump_events`, `survival`, `referee` |
| Events in the scene before a race | 64 | `flyover` |
| Spotter phrases waiting | 16, ignored | `ground_contact` |
| Cars drawn from the original's slots | 20; more in `VisualCarTraversal` | `car_passes`, `src/visual_car_list.cpp` |
| Vehicles while drawing lots for a grid | 320 marks; the list grows with the roster | `roster` `12A700` |
| Special models asked for in one Eve | `kChassisCapacity` | `roster` `12A700` |

### Who gets which car and driver (for race setups)
- `12A700` makes the list of an Eve (`DAVMap`: count, drivers, count of cars, cars): special models of every contest first, then cars of the drivers, then random suitable ones, then the people's cars. With too few paints or vehicles they repeat.
- `12AEF0` picks one contest's grid from that list: special models at the front (hearse, bus), then the race-to-track driver, then the best-ranked drivers whose car is free, people last. In a chain race it turns the order round. When drivers or cars run out they are used again and any driver takes any free car, except one kept for people (`eod_davmap_human_special`).
- `11F9E8` starts an Eve and `120128` goes to its next contest: both copy the list to `0xA0000`, load the models (`0xBA000`), and make the results tracker for the kind of Eve (`0x4394F0`: 0 places, 1 unordered, 2 results do not count). A tracker holds 30 drivers.

- `0x114CE8`, `0x20E360`, `0x20EBE8` hold patched code inside the original; their ports are written by hand.
- A port must keep `setup_fix()` wherever the original calls `eod_setup_fix`: it moves the race setup above the original car limit. The parity test does not see it missing.

From `0x234000` on, everything that is the game's own is C++, except the functions listed here. `src/decomp_score.h` counts each part (`decomp_score` tool), and the head of each file in `src/decomp/` says what it does, which files and settings it reads, its memory, limits, state and callers.

| Part | Range | C++ of all | Fields named | Files in `src/decomp/` |
|---|---|---|---|---|
| Radar | `381D40-382380` | 5 of 5 | 36 % | radar |
| Driver's body | `234470-2377A8` | 16 of 16 | 1 % | driver_model |
| Sound, crowd, race music | `2377A8-23E7B8`, `267CB8-2694F0` | 288 of 288 | 28 % | sound, voices, crowd, race_music |
| Announcer | `23E7B8-267CB8` | 608 of 608 | 42 % | announcer, announcer_* |
| Text, widgets, pictures | `2694F0-2A0CF0` | 1004 of 1004 | 23 % | ui_*, widgets*, dialogs, fonts, pictures, backdrops, drawing_flat |
| Menus | `2A0CF0-2CDD08`, `2DAAD8-2DC000` | 1089 of 1089 | 12 % | menu_*, car_viewer, records, cheats, loading_screen, unlocks, credits |
| Paint shop | `2CDD08-2DAAD8` | 363 of 363 | 28 % | paint_shop, custom_cars |
| Career | `2DC000-2E7000`, `3694D0-381D40`, `382380-388800` | 878 of 878 | 9 % | career_*, town*, dealer, upgrades, bets, car_parts, tutorial, home_challenges, menu_video, effects_career |
| Effects | `2E7000-30AD28`, `311100-31C2C0`, `327588-32E7F8` | 953 of 955 | 14 % | effects, smoke, debris, skid_marks, particle*, flares, effect_*, flipbooks, car_shadows, texture_effects, fireworks, line_draw, track_effects, track_shadows, fences, car_flags, debug_shapes |
| Water | `31C2C0-327588` | 82 of 82 | 3 % | water. Never used: nothing calls `0x326188`, which would make it |
| Drawing | `33EB30-359F60` | 470 of 472 | 24 % | graphics_setup, canvas, images, model_render, view, textures, movie_images, mesh_strips, world_draw, texture_convert |
| **Not done: packets for the old graphics chip** | `359F60-367020` | 251 of 257 are C++ | 5 % | chip_video, chip_textures, chip_shapes, chip_packets. To be deleted with the chip, not kept; each head says what is drawn and from what data |

"C++ of all" is "matches the original"; "Fields named" is how much is understood, and both have to be told. It is the share of memory accesses (stack left out) in those files that go through a named accessor of `src/decomp/layout/`. Function names: every one from `0x234000` up has one that says what it does, in `config/symbols.txt` and above the port.

### Naming from `0x234000` up
- Finished: every file in the table above, function names and head of the file; the older ports `decomp_graphics_env`, `decomp_session_eve`, `career_upgrades`, `hle_career`, `native_*`, `render_*`, `hle_stream` were read against the code and need no new names.
- Field headers in `src/decomp/layout/`: radar, view, model, texture, canvas, draw_state, sound, music, announcer, widget, page, window, menus, car_view, paint, career_save, career_pages, particles, effects, track_effects, fireworks, water.
- Not named yet, largest first: pages that live on the stack of their menu function (dealer, results, podium, points, players, dares), the parts catalogue and car tables of the Career, particle drawers, flames and exhaust, skid marks, flags on cars, water cells, texture cache.
- Names that lied and were turned round: 55 "Init" that take an object apart (they put the method table back first, which looks like making one) and 4 "Destroy" that make one. A function that sets the table and tests bit 0 of its second argument is a destructor.
- Field names are not guesses: a field nobody could explain is `unknown_XX`. Read the writer before trusting a name; `accident_force` looked like seconds until its writer was read.

The score shows 25 more as open in "Text, widgets, pictures" and 1 in "Drawing" (`34656C`): they are second halves of functions the recompiler cut in two, and nothing calls them.

Left original, with the reason:
- `2EF6E0`: ribbon of a skid mark, runs on the second processor. The drawing is native (`src/native_effects_imm.cpp`).
- `2EFF68`, `359478`: wait for the chip to finish a transfer. `347364`: one empty word.
- `35A9A0`, `35AC20`, `35C3F8`, `35EA18`, `35EA70`, `35EA90`: interrupt handlers and switches.
- Console code, out of scope: `32E7F8-33EB30` (start, memory card, files), `367020-3694D0` (movies, streams), `388800` up (libraries).

Hardly tested by `decomp_parity_test` (a random world seldom reaches their end): announcer 257310, 267188; menus and Career 295370 2955B0 296508 274268 27AEA0 27B078 292890 28CDF0 28D008 28D180 294D68 29FFA8 2C84F0 2C8BB8 2BBDC0 2D3B98 2D6650 2D6748 2DAAD8 2E4560 37C250 37C300 37C8E8 387788 388220; drawing 33FFD8 345E40 3462D0 3465E8 34B818 34B968 34CA70 34CBE8 34CD10 34D088 350210 352D28 352E70 353140 353568 3539B8 353E00 354D90 354EE0 3557D8 355DA8 355E20 355E90 355ED0 356228 356558 356BF8 3591D0; effects 2E7BB8 2EC280 2ECF18 2EF128 2F0B50 2F3060 300728 300828 300B50 300C50 300F78 301078 3013A0 3014A0 3017C8 3018C8 305750 311510 32BF90 32C918; sound 239F18 23A3F8 23A5E0 23A948 23AAF0 23AD98 23B020 23B360 23D1F8 23D3A8 267CB8 267E00 268660; chip 359FC8 35A938 35B278 35C360 35E948 361C98 364A18 3656E0 365A00 365B70 366868.

Faults seen on the way, not fixed here:
- `src/career_upgrades.h:93` calls garage +0x14 `active_car_idx`; it is "has his first car" and stays 1. `Garage_GetActiveCarIndex()` (`src/play_stats_watch.cpp:182`, `src/hle_paintkit.cpp:334,372,1379`) therefore always means slot 1. The driven slot is `0x4AAFD4`.
- Copies nobody builds: `src/session_start 2.cpp`, `runtime/ui/dares_page 2.cpp`, `runtime/ui/play_ui 2.cpp`, `tests/session_start_test 2.cpp`.

What the parity test cannot see, and what found it:
- A callee missing from the argument table (`replace` lines have no original to analyse): `2F10D0` got one value of seven, so particles did not move. `EOD_DIFF` found it.
- Native hooks that read a caller's private registers or its saved return address. Ports set them with `Shown` / `show_return` (`lang.h`); without it the ground and the cars vanished. When a hook reads `g_ee.r[16]` to `r[23]`, check its callers.
- Loops that wait for an interrupt need `wait_turn()`; 64-bit writes to chip registers must stay one write.
- `EOD_DIFF` never ends on a function that waits for a file or runs a menu; leave those out.
- `EOD_DIFF` at 24 cars, 2026-12-31 (c47e5b5): `1DA418` differs only in `0x9A400` to `0x9A440` in a derby. That is the private scratch of `ring_spawn.cpp`: its plan is cached, so the second of the two runs does not write it again. Harmless.
- FIXED 2026-12-31: `22CE00` differed through `22FCA8`, `34CE78`, `34B720`, `35DF78`: the answer of the library's power function `39BFF8` is a double (64 bits) and was kept in an `int32_t`, so every model surface got a wrong word at `+0x20`. The turn between two directions (`133568`, `39BEE0`) had the same fault. A double needs `uint64_t` and `call_wide`. The parity test did not see it because its stand-ins answered 32 bits; both are now `WIDE` in `decomp_parity_callees.inc`. All other calls into `39B000` to `3A5000` checked.
- "unmapped read32", return address `218D34`: only with `EOD_DIFF` and more than 20 cars, never in a normal race. The longer list of drawn cars was switched off there, so car 24 was drawn before its level of detail was chosen (`+0x54C` still heap filler). The list is now used in comparisons too, and the three passes over it (`20F4A0`, `218E68`, `21C370`) are compared with it.
- Harmless under `EOD_DIFF`, looked into 2026-12-31: `107028` (first draw of the speed dial): `35F278` fills only the sizes a texture has, the words for the missing ones come from old stack contents and are never used (one size only). `111E10`: the one-time choice of the field in `battle_bots.cpp` (`pending_field`) happens in the first of the two runs only.
- Also harmless: `327878` leaves other upper bits in `$v0`, no caller reads it; `1B63E8` differs only above bit 64 of its answer 1; `1DA418` in Wrangling also skips the count of slow matrix sums at `0x3D1AFC` (planning runs once, see above). NOT TRACED: `1DA1B0` in Soccer, eight words in two texture packets, same shape as the unused sizes of `35F278`.
- `EOD_ORIG` with one wide range also turns off older native drawing and is no fair comparison; list only the ports in question.

## Original menus and Career, walked in the running game (from 2026-12-30)
Switch `EOD_ORIGINAL_MENUS=1` (`runtime/core/original_menus.h`; tests only, off in every normal start) runs the original screens and prints `[MENU_RUN] opens caller=...` / `result=...`. "Seen" = opened, used and left with a controller, new code.

| Screen | What it starts or saves | Seen |
|---|---|---|
| Title, main menu (Action, Career, Load, Options) | Load reads the profile | yes |
| Options: sound, display, screen, pad, vibration, MPH/KPH | settings | yes |
| Extras: unlocks, feats, videos, credits | plays a movie | lists yes, movies: see Films |
| Action: Race, Dare, Save | Save writes the profile | yes |
| One or more players, car, track, loading | race setup | one player yes |
| Eve board: Standings, Event, Exit (restart, replay) | next event | yes |
| Race, pause (Resume, Restart, Quit + "are you sure") | | yes |
| Result panel (points, reputation, Continue, View Replay) | reputation points | yes |
| Replay (cameras, focus car, restart, pause, exit) | back to the result panel's Continue | yes, ends well |
| Eve results (Exit, Restart Eve + "this will abandon the eve") | | yes |
| Dares: chapters, page, race | | started, finish no |
| Career home: Main Menu, Cars (switch, repairs), Stats (goal, rankings, last results) | | tabs yes |
| Town: drive, radar, pause with Jump To (8 places) | | yes |
| Out of Town: car choice, race to the track against a rival (Race / Give Up) | next Eve | yes |
| TJ's Diner: challenger list, bet, "bet you can beat ... and 2 friends?", race | money | yes, 4 cars |

- **Bet race at TJ's Diner with 0 cars: gone.** Starts with 4 cars from the original menus and from ours.
- An added Battle event is scored twice when its replay is watched before Continue: everybody ends 1st with 100 points. The original code does the same, so it is our added event, not a port.
- The view of bare wheels and axles is the original's camera "Chassis".

## Cut content and leftovers in the original
| What | Where | State |
|---|---|---|
| King of the Ring, Stuntman, Accuracy Jump, Jump for Dough, old derby | table "Referee events" | no Eve offers them; Stuntman restored |
| Water | `31C2C0-327588` | whole system, never made |
| Weather Sunny / Rainy / Snowy, time Morning / Noon / Night, race types Sprint ... GT, opponents "IROC", ghost types | names at `0x3EC7E0-0x3ECA00` | only names; no pointer to them. Probably an earlier game on this engine |
| Particle tuning menu | `ParticleDebugMenu*`, `Debug*Line` in `particles.cpp` | built, never opened |
| Demo race that drives itself | `AttractRaceSetup` | prints "Sorry this type of attract mode no longer functions" |
| Movie `dd_video.pss` | named in the program | not on the disc |
| Test Eve "Empty Track" | `eves.val` | hidden |
| Award code names | `AT_*`, `TT_*` | Boring Bob, Mr. Ineffective, Evil Driver, Lame Duck, Ostrich, Tomato Can, Glass Jaw |
| Messages to colleagues | program text | "Eve: Chris sucks", "Eve: Victor sucks", "please tell chris", "Rattner's magic place-changing bug HAS OCCURRED", "Soccer game is over, why are you drawing a dashboard? :'(" |

Movies on the disc: `ATTRACT`, `LOGOS`, 12 full ones (BACKWARD BLINDFLD BOAT BUS CAMPER CHAIN COMPACT DERBBA DERBST EXTREME FLAG SOCCER) and 11 short previews `*SIZ` (EXTREME has none); `.M2V`: one per track, MAINMENU, S_AND_M, ROLLCALL.

## What was checked live (2026-12-30, this Mac, picture seen unless said)
| Setup | Cars | Result |
|---|---|---|
| Shortcut Race, Hastings | 24 | shows, runs |
| Detention, Baxter, 50 buses, people hunt | 128 | 120 fps, full speed |
| Detention, Mankato, 127 Moths against one bus | 128 | 120 fps, played until the bus was wrecked |
| Gauntlet, Gilroy, 6 hunted Moths | 48 | 120 fps |
| No Rules Race, Ashland, Legend and hunt the leader | 32 | 120 fps, nobody stuck |
| No Rules Race, Hastings, everybody a trailer | 32 | 120 fps |
| Trailer Race, Eagan, trailers pulling trailers; Demolition Derby, Mankato, trailers | 24, 30 | run |
| Capture the Flag, Gilroy | 24 | computers fetch the flag; 112 fps, low 64 |
| All ports below `0x234000` in use (`EOD_DIFF`, Shortcut Race, Eagan) | 12 | 120 fps; 1,098 functions compared 5,116 times, 0 mismatched |
| Figure-8, Baxter; Hastings; Demolition Derby, Mankato | 48, 32, 30 | full speed; Baxter 120 fps |
| Split-screen, 4 players, Gilroy | 24 | runs |
| Career: Continue Career, Home base | - | opens, 120 fps, original menu and yard right; no Career race run |
| Shortcut Race, Eagan, online, host and guest on this Mac, good line | 32 | whole race; the same result on both sides; see below |
| Not yet: chain pairs, pause, quit, results of every mode, Windows, two computers | | |

## Films
All 29.97 pictures/s, interlaced, 4:3, 720x480 (ATTRACT, LOGOS 640x448). Player 0x367440, feeder 0x368068 and the end of a stalled film: `src/hle_movie.cpp`. Every film writes a log line at its end (pictures, times, reason if skipped).
Career trigger: `career_run.cpp` CareerDoEve 2DDC08, after an Eve, one film for each rank from old rank - 1 down to the new rank that has one in `vidrank.val`. With `CareerRank=1` (default) the rank is held at 1, so no Career film can come. No Career film has been seen started by its trigger.
"Whole" = ran from start to end in Extras, 1080p window, VSync off, on a loaded Mac (stutter not judged; over 50 ms: COMPACT 15, BOAT 29 pictures). "Skip" = started and skipped twice.

| File | Rank | Tested |
|---|---|---|
| COMPACT | 90 | whole, skip |
| CHAIN | 80 | skip; FAILED whole: no new picture for 5 s after picture 1906, then skipped by the game. Cause unknown |
| BOAT | 70 | whole, skip |
| DERBBA | 60 | skip |
| DERBST | 50 | skip |
| FLAG | 40 | skip |
| CAMPER | 30 | skip |
| BUS | 20 | skip |
| SOCCER | 10 | skip |
| EXTREME | 1 | skip |
| LOGOS, then one of BACKSIZ BOATSIZ BUSSIZ CAMPSIZ CHAINSIZ COMPSIZ DERBBASZ DERBSTSZ FLAGSIZ SOCCSIZ | start of the game, off with SkipIntros + FastBoot | not tested |
| ATTRACT | old menus only | not tested |
| BACKWARD, BLINDFLD | no trigger found | not tested |
