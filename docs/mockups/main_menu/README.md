# Home and Quick Race mock-up
Status: BUILT, live in `runtime/ui/play_ui.cpp`. `built/*.jpg` are captures of the finished screens (2026-12-24) and win over the page below, which is the first design: Quick Race is now one screen of two rows, and shows only the settings the chosen race has. Same look as `../workshop/to-build/`. Remaining screens: `docs/UNIFIED_UI_HANDOFF.md`.

## Use
Double-click `current/index.html`. No server or install. Controller, or: arrows, Enter = A, Esc = B, X, Q/E = LB/RB, Z/C = LT/RT, Space = Start; mouse works. The blue strip is a test aid; keys 1-6 do the same (4 = another player joins).

## Rules of the design
- One top bar everywhere: LB/RB. A picker or Custom rules replaces it with its own tabs, so LB/RB always means "the tabs you can see".
- Start always starts the race on Quick Race, from any tile. A changes the focused tile. B goes one step back.
- LT/RT change a number or the paint on the tile without opening it. A opens the big version with quick picks; B there undoes.
- A tile for a race setting appears only when the mode uses it (`match_rules::mode_uses_*`).
- Text on screen never under 26 units of 1080.

## Nothing lost: every function of today's screens
| Today (`runtime/ui/frontend.cpp`) | Here |
|---|---|
| Home: 5 cards (`activate_home_card`) | 5 tiles, same targets |
| Top bar: 7 tabs (`select_home_nav`), version, P1-P4 seats | Top bar and bottom right. "Mods" is named Workshop |
| Back on Home closes the menu over a running race, else does nothing | Same (not shown) |
| SESSION: Solo, Split-screen | Players tile |
| SESSION: Career, Online | Top bar tabs. The row is no longer needed |
| BROWSE MODES: All, Retail, Party, Custom; save current as new mode | Mode tile: All, Party, Original, My modes; Save these rules |
| BROWSE MAPS: All, Retail, Mod and custom | Track tile: All, Original, Workshop |
| BROWSE CARS: 7 classes | Car tile: same 7 |
| Mode not on this track moves the track; track without this mode goes to Battle (`activate_browser_item`) | Same, and says so |
| PAINT, GARAGE | Solo: own tiles. Split-screen: X on that player's car |
| Split-screen: per-player car and garage | Cars shelf, one tile per player |
| Seat screen: A joins, B leaves, Start with 2 or more (`SeatJoin`) | Who is playing |
| LAPS, KILLS, TIME, FLAGS, TARGETS, AI BOTS: same limits and steps (`match_rules::step_*`) | Number tiles |
| Roster panel | X on Opponents: See the grid |
| Rules summary panel | Line under the track name; Custom rules tile shows how many changed |
| CUSTOMIZE RULES: 4 pages, all rows, shown per mode (`rows_rules_drawer`) | Custom rules: Mode, Weapons, Physics, Drivers |
| Launch solo, launch split-screen | Start race |

New per-player paint choice in split-screen: today only player 1 in solo has it.

NOT shown, must keep when building: first-run notice, status messages, controller-lost pause, legacy `play_mode`/`play_track` left/right cycling, returning here after a race, force reset from the pause menu, live downloads chip from the Workshop.

## Real and pretend
- Real: track, car, class and mode names read from the running game 2026-12-23; limits and steps from the code; pictures are captures from the game (score panels cropped away) or from `../workshop`.
- Pretend: starting values of custom rules; the paint count of special cars; which modes each track has (the game knows: `retail_track_events`); grid names.
- Trailers have no picture in the game, so their tiles show a word. Car pictures are the game's own previews, enlarged: soft at full size. Final art should be rendered large.
- Ashland and Hampton have no picture in the game. Home uses a Career picture.

## Code map (`current/index.html`, one file, no libraries)
`G` race being set up; `NUM` number settings; `rows()` shelves; `list()` pickers; `rl()` custom rules; `build()`, `focus()`, `hero()`/`info()`, `foot()` drawing; `join()` seats; `open()` dialogs; `key()` all input; `fit()` screen shape. Stage is always 1080 high; width follows the screen.

## Checked
4,000 random button presses at each of 4 widths (1440, 1649, 1832, 2442): no script errors, cut text, overlaps or dialogs past the hints. Looked at 4:3, 16:10 and 21:9. NOT checked: a physical controller, a TV from a sofa, Windows fonts.

## Faults seen in today's game while capturing (build of 2026-12-23, macOS, Battle, solo). Not caused or fixed here
- Quick Race on Welch opens the original main menu instead of the race. 2 of 2 tries, one from a fresh start.
- About the 7th Quick Race in one sitting stops with "Something went wrong": `MemAlloc(overlays.res, 612736): exceeded stack`. Seen once; the same track loads after a restart.
- Home and Ashland race with no ground drawn.
- Garage opened from Quick Race shows the flat paint sheet, not the car.
