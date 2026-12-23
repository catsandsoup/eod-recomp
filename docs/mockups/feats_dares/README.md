# Dares and Feats mock-up
Status: TO BUILD. Signed off by the owner 2026-12-24. Same look as `../main_menu/current/` (tokens, tiles, ring, motion copied from it). Nothing is in the game yet.

## Use
Double-click `to-build/index.html`. Controller, mouse, or: arrows, Enter = A, Esc = B, X, Y, Q/E = LB/RB, Z/C = LT/RT, Space = Start. The blue strip is a test aid; keys 1-9 do the same (4 win, 5 lose, 6 win the last dare, 7 switches everything open / original order). Three more buttons: Host online, Join online, Lost Events.

## Rules of the design
- One new Home tile, "Dares and Feats". The top bar keeps its 7 tabs: it is full at 4:3. LB/RB inside switches Dares, Feats, Lost Events.
- Dares: one shelf per circuit, opens on the next dare to win. A starts with the original settings, X sets it up.
- Setup: players 1-4, car, opponents up to 128 cars, laps, driver skill. The page always says whether a win counts. It stops counting only when made easier (own car, fewer cars, fewer laps, easier drivers); the row that causes it says "Win won't count". Everything is open by default (Unlock All on), so that is how the page starts; ticks come only from wins.
- Online: Y on a dare or its setup opens a lobby with that dare. Only what a dare adds to a lobby is drawn; chat, invite code, voice, max players and the rest stay as they are. Everyone gets the dare's car. A win counts only for the player who finishes first, judged by that player's own car. The host picks what is next.
- Split-screen: any player finishing first counts for all.
- Lost Events: events cut before release. Set up through Quick Race or a lobby, and also listed under Mode there. An event is shown only once it has been proven in the running game.
- Lost Prize: Precious Cars, never given out by the original. Available from the start.
- Feats: goal, progress, prize. A on a done feat turns its prize on or off: the same setting as the Cheats page, never a second copy.
- Every ending goes to the result page here, never a legacy screen.
- Text on screen never under 26 units of 1080.

## Retail facts (decoded 2026-12-24 from COMMON.RES and SLUS_209.10)
- Dares = `mode = challenge` Eves in `<track>_eves.val`: 30, ordered by `display_order`, grouped by `champion_page` 0-5. `champion.val` `[categories]` names only pages 0-4, so retail shows 26. Page 5 (Gauntlet 2, Detention, Soccer, Wrangling) is never shown; "Lost Dares" is our name.
- Car: `player_driver` -> `dirt.val` Driver `chassis`. Cars and laps: the contest's `max_cars`, `laps`, with `[x] : parent` inheritance; 0 in `D` = not set in the file.
- Progress: `g_PrizeUnlockBytes` 0x4A8AF8: +0 finished circuits, +1 open circuits, +2+page open dares. Init 0x2CBB78: circuit 0 and the first dare of each. A win opens the next dare; circuit 0 opens 1-3; 1-3 all finished open 4; circuit 4 finished = "You have won Dare mode!" (0x2C9DD8). Win test: 0x2C9A60 runs the Eve and returns `standings[local player].place == 1` (0x2C9C24-30). First place only.
- Feats: `feats.val`, 8 goals mapped to 8 prizes; check table 0x405908; done mask 0x3D18E0 (bit order: win_dare, disable_all_in_p2p, max_out_excitement, suicide, wrangle_in_time, fig8_no_damage, disable_count, win_career), prize mask 0x3D18E4. A ninth prize, Precious Cars (one-hit wrecks), has no feat; it is already a custom rule.
- Feat tests: `fig8_no_damage` = first place with damage <= 0.1 (10%, `feats.val` value), not zero. `suicide` = wrecked within 55 s, never in Career, refused while Precious Cars is on. `max_out_excitement`, `disable_count`, `win_career` = Career only.
- Fast Forward (hack 10, bit 0x400): `WorldStepCount` 0x178670 returns 3 steps when mask & 1 and mask & 0x600. So Olde Tyme Racyng (0x200) runs fast as well as brown.
- Track files: bemidji = Hampton, afton = Woodly, springfield = Ashland.

## Must fix when building
- `src/game_patches.cpp` `unlock_all` (on by default) sets both feat masks and all dare bytes every frame, so real progress is never tested or recorded, and saves may already hold all-done masks. Split "open to play" from "really won".
- `career_cheats` and Cheats write the same cheat mask 0x3C4190 as the prizes. Buh-Kwawk and Chicken Fight clear each other.
- `EOD_World_Editor.exe`: no change expected.

## UX review, 2026-12-24
| Problem found | Fix |
|---|---|
| Next dare opened setup while Take the dare started at once | Both start at once |
| Warning did not say which setting broke the count | Marked on the row |
| Feats that need one race sent you to an empty Quick Race | Opens with that race picked |
| Buh-Kwawk and Chicken Fight turn each other off in silence | Says so |
| DARE WON shown for a win that does not count | FIRST PLACE, then why |
| A prize that is off had a green value | Grey; green tick only means done |
| Page opened in the locked order, the game ships with all open | Opens as the game does |
| 40 and 50 lap dares: nothing says how long that takes | Owner: show laps only, never minutes |
| Hampton's picture is nearly empty | OPEN: needs a better capture |

Must hold when building: quitting a dare or a force reset returns to Dares on the same tile; host leaving or a dropped connection returns to Multiplayer, never a legacy screen; a lost controller pauses as today; the Car row shows the real 3D car.
Unknown until tested online: who is ranked first in Detention and Gauntlet when several people play.

## Real and pretend
- Real: dare names, order, tracks, cars, laps, car counts, circuit names, feat goals, prizes and prize words (button names removed; "Action mode" reads Quick Race), unlock order.
- Pretend: progress shown, short feat names, "Lost Dares", one-line dare descriptions, driver skill steps, lobby players, Lost Events words. Lost Event track counts are layouts found in the track files, not yet proven to play.

## Checked
2,500 random presses at each of 4 shapes (1440, 1728, 1920, 2560 by 1080), lobby and result pages included: no script errors, cut text or overlaps. Looked at 4:3 and 16:9. NOT checked: a physical controller, a TV from a sofa, Windows fonts.

## Code map (`to-build/index.html`, one file, no libraries)
`D` dares; `F` feats; `openC()`/`isOpen()` unlock order; `LOST` cut events; `R()` setup rows; `lobby()` lobby rows; `easier()` counting rule; `finish()` result; `key()` all input; `fit()` screen shape.
