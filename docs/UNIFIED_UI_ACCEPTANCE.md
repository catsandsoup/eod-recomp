# Unified UI: acceptance criteria for the remaining work
Owner asked for these 2026-12-24. What good looks and feels like, and how to judge it: `UNIFIED_UI_QUALITY.md`. Scope: UI only, every screen outside Career. Read with `UNIFIED_UI_HANDOFF.md` (0a ship gate, 2 design, 3 interaction) and the "Nothing lost" inventory in `mockups/unified_ui/README.md`. Delete this file once everything is met.

**Levels.** FAIL: any one line makes the task not done. PASS: all lines needed to call the task done. SUCCESS: needed before the menus may ship. PERFECTION: the target; a miss is reported, never hidden, and does not block.
**Evidence.** A line counts only when it was run in a `build/eod` newer than the last source edit, through player input (real keys, mouse, pad), with the screenshot looked at or the output read. "Compiles", an old run, or a shortcut command is not evidence. Not checkable here = write NOT CHECKED and why.
**Report per task:** each line PASS / FAIL / NOT CHECKED with its evidence. Look and feel: "Awaiting Human Visual/Feel Sign-Off".

## All tasks
- FAIL: an old menu is seen for even one frame; a crash, freeze or dead end caused by a menu; a control that does nothing; a function from the inventory missing; cut-off or overlapping text; a check weakened to pass; work done outside the menus.
- PASS: works with mouse alone, keyboard alone and controller alone; something is focused on opening; Back returns to the same tile; button prompts match the last device used and remapped buttons; destructive dialogs open on the safe choice; plain-English words.
- SUCCESS: matches the approved mock-up (`mockups/unified_ui/to-build/index.html`) side by side; no menu below 60 FPS at 1080p; no choice lost after restarting the game.
- PERFECTION: motion times in handoff section 2 kept; no press ever waits for an animation; no blank or half-drawn frame when moving quickly.

## 0. Build
- PASS: `ninja -k0 all` links every menu target. `frontend_menu_test` needs `career_saves::rank()` beside its stand-in `money()`; then it passes 6 runs in a row.
- FAIL: `build/eod` older than the source it is said to test.

## 1. Screens built but not yet seen
Which Car pictures, track names, Career rank; Settings from the left; points after a skipped event; end of an Eve, My night, drive again; replay; race label; KPH dial; first start; lost controller; error pages; Mod settings; film brightness.
- PASS: each item opened by its normal route, used, and left again. Which Car: every garage car has its own picture. Names read Ashland and Hampton, never Springfield or Bemidji. Page rank and money equal the game's own dial. Settings entered from the left opens on Picture. After skipping event 1 of 3, the other drivers have points and the player has 0 for it. My night's places, points and best laps equal the results shown earlier. Dial shows KPH = MPH x 1.609, within 1. A pad unplugged in a race pauses it, names the player, and goes on after reconnecting. Each error page offers a way back that works.
- FAIL: an empty tile, a wrong number, or a film darker than the same film's source.
- SUCCESS: whole 3, 5 and 7 event Eves driven to the last page, on different tracks.
- PERFECTION: all of it also at 200 % text and in high contrast, with no clipped word.

## 2. Old menus gone
- PASS: `grep -rn "frontend_draw" runtime src tests CMakeLists.txt` is empty; no setting, key or file brings an old menu back; launch, race end, quit, Career exit, online leave and force reset all land in the new UI; Tab, Q, E, Escape and Start on every page open only new pages.
- FAIL: the original main menu draws, runs behind the new UI, or can be reached with a fresh, damaged or old settings file.
- SUCCESS: 3 random-input runs of at least 60 s from the menus and 3 from a race, different seeds, 0 old screens, 0 menu faults, and the UI still answers at the end. A fault outside the menus is noted, not traced.
- PERFECTION: 10 runs clean, and leftovers named in the notes (`ClassicPS2Menus`, old parts of `results_screen`, `event_results` box) deleted or listed with owner and reason.

## 3. Lobby and online screens (two copies of the game)
- PASS: host and join by list, code and address; ready, start, finish, back in the same lobby; leave; kick (the kicked player is told why); connection lost by closing the host (told, then back in the menus within 15 s); lock, late join, hand over host; chat both ways in the lobby and from Pause; every lobby setting changed by the host appears on the guest, difficulty included; guest cannot change host settings. S on Ready/Start does what a click does.
- FAIL: a player is stuck on a joining page, Cancel does not cancel, or a setting shows different values on the two copies.
- SUCCESS: 128 player rows scroll without overlap; the three empty states and "Show all" work; a tile never moves while it has focus.
- Waiting on the online chat's data, NOT CHECKED until it lands: mute one player, and the race ending (leader finished and countdown, own place, results 10-20 s, cover, lobby).
- PERFECTION: the race ending has no abrupt cut: every stage fades or slides, and no unexplained wait over 1 s.

## 4. AI difficulty
- PASS: the choice in Quick Race and online reaches the race and is kept after a restart. In one mode per family (lap race, figure-8, derby, battle), same track, car, field and laps, Rookie, Pro and Legend run 3 times each: mean AI lap time falls from Rookie to Pro to Legend, or in derby and battle the AI's damage or kills rise. Numbers are in the report.
- FAIL: two levels cannot be told apart from run-to-run spread in any mode where the setting is shown.
- SUCCESS: every mode that shows the setting is measured, on at least 3 maps, with 32, 64 and 128 cars rotated.
- PERFECTION: all five levels in order in every mode. Where the setting cannot work, it is not shown.

## 5. Ship gate
- PASS: every main screen looked at in 1280x720, 1280x800, 1024x768, 1920x1080, 2560x1440, 3440x1440, 3840x2160 and 5120x2880, plus 200 % text and high contrast at 1280x720 and 1080p; sizes this Mac cannot really show are NOT CHECKED. All transitions in handoff 0a.5 done, stuck load and force reset included. Every inventory line used with mouse, keyboard and controller. Full ctest run, each failure with a proven cause. Windows exe under Wine: start, every screen, one race, quit, reported as "Wine only".
- FAIL: a failure called "old" without proof, or an unseen size counted as checked.
- SUCCESS: 0 failing tests caused by the menus; text 100, 125, 150, 175 and 200 % without a clipped or hidden control.
- PERFECTION: ctest has 0 failures, and every screen is seen at every size and text size.

## 6. Notes and cleanup
- PASS: build notes in `mockups/unified_ui/README.md` match what was built; `git status --short` shows no scratch file, picture or log from this work.
- FAIL: anyone else's file deleted or undone; a commit, push or release without the owner asking.

## Whole job
- DONE = every PASS line met, no FAIL line, and all NOT CHECKED lines named to the owner. READY TO SHIP = every SUCCESS line as well. The owner decides look, feel and release.
