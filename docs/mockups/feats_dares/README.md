# Dares and Feats mock-up
Status: CURRENT. Not signed off. Same look as `../main_menu/current/` (tokens, tiles, ring, motion copied from it). Nothing is in the game yet.

## Use
Double-click `current/index.html`. Controller, mouse, or: arrows, Enter = A, Esc = B, X, Q/E = LB/RB, Z/C = LT/RT, Space = Start. The blue strip is a test aid; keys 1-9 do the same (4 win, 5 lose, 6 win the last dare, 7 everything open).

## Rules of the design
- One new Home tile, "Dares and Feats". The top bar keeps its 7 tabs: it is full at 4:3. LB/RB inside switches Dares and Feats.
- Dares: one shelf per circuit, opens on the next dare to win. A starts with the original settings, X sets it up.
- Setup: players 1-4, car, opponents up to 128 cars, laps, driver skill. The page always says whether a win counts. Proposed: it stops counting only when made easier (own car, fewer cars, fewer laps, Easy).
- Feats: goal, progress, prize. A on a done feat turns its prize on or off: the same setting as the Cheats page, never a second copy.
- Every ending goes to the result page here, never a legacy screen.
- Text on screen never under 26 units of 1080.

## Retail facts (decoded 2026-12-24 from COMMON.RES and SLUS_209.10)
- Dares = `mode = challenge` Eves in `<track>_eves.val`: 30, ordered by `display_order`, grouped by `champion_page` 0-5. `champion.val` `[categories]` names only pages 0-4, so retail shows 26. Page 5 (Gauntlet 2, Detention, Soccer, Wrangling) is never shown; "Lost Dares" is our name.
- Car: `player_driver` -> `dirt.val` Driver `chassis`. Cars and laps: the contest's `max_cars`, `laps`, with `[x] : parent` inheritance; 0 in `D` = not set in the file.
- Progress: `g_PrizeUnlockBytes` 0x4A8AF8: +0 finished circuits, +1 open circuits, +2+page open dares. Init 0x2CBB78: circuit 0 and the first dare of each. A win opens the next dare; circuit 0 opens 1-3; 1-3 all finished open 4; circuit 4 finished = "You have won Dare mode!" (0x2C9DD8). Win test: 0x2C9A60 returns 1 (read as first place; confirm when building).
- Feats: `feats.val`, 8 goals mapped to 8 prizes; check table 0x405908; done mask 0x3D18E0 (bit order: win_dare, disable_all_in_p2p, max_out_excitement, suicide, wrangle_in_time, fig8_no_damage, disable_count, win_career), prize mask 0x3D18E4. A ninth prize, Precious Cars (one-hit wrecks), has no feat; it is already a custom rule.
- Track files: bemidji = Hampton, afton = Woodly, springfield = Ashland.

## Must fix when building
- `src/game_patches.cpp` `unlock_all` (on by default) sets both feat masks and all dare bytes every frame, so real progress is never tested or recorded, and saves may already hold all-done masks. Split "open to play" from "really won".
- `career_cheats` and Cheats write the same cheat mask 0x3C4190 as the prizes. Buh-Kwawk and Chicken Fight clear each other.
- `EOD_World_Editor.exe`: no change expected.

## Real and pretend
- Real: dare names, order, tracks, cars, laps, car counts, circuit names, feat goals, prizes and prize words (button names removed; "Action mode" reads Quick Race), unlock order.
- Pretend: progress shown, short feat names, "Lost Dares", one-line dare descriptions, driver skill steps, the counting rule.

## Checked
2,500 random presses at each of 4 shapes (4:3 to 21:9): no script errors, cut text or overlaps. NOT checked: a physical controller, a TV from a sofa, Windows fonts.

## Code map (`current/index.html`, one file, no libraries)
`D` dares; `F` feats; `openC()`/`isOpen()` unlock order; `R()` setup rows; `easier()` counting rule; `finish()` result; `key()` all input; `fit()` screen shape.
