# NASCAR: Dirt to Daytona cars as EOD car mods (2026-12-24)
The Acceptance table is the only definition of done. Results: PASS / FAIL / UNTESTED / SIGN-OFF (owner must look, listen or drive).

## Owner decisions
- AI field: same series as the player's car. An event that assigns its own cars keeps them.
- Grip: full original grip on the car's own surface, x0.75 on the other. Retail cars unchanged.
- Not in Career. Pace car in. Unfinished DIRTCAR.CAR out.

## Packages (`eod_kit_cli nascar-cars <nascar disc> <eod disc> <out>`, `src/cooker/nascar_car.cpp`)
| Pack | Archive | Series id | Chassis | Best surface |
|---|---|---|---|---|
| NASCAR Cup | NC.RES | cup | CupChevy CupFord CupPontiac CupDodge | tarmac |
| NASCAR Trucks | NT.RES | truck | RaceTruck DodgeTruck | tarmac |
| NASCAR Modifieds | NM.RES | mod | Modified | tarmac |
| NASCAR Hobby Stocks | NH.RES | hobby | HobbyStock | dirt |
| NASCAR Pace Car | NP.RES | pace | PaceCar | tarmac |
- Vehicle and driver numbers 650-774, equal on every machine (online identity). Each pack = `DATA/CAR/<CHASSIS>.CAR` + `DATA/RES/<XX>.RES` with `mod_cars.val`.

## Game side
- `src/mod_cars.*`: follows the mod library, appends to the guest vehicle/driver/stats tables (`battle_layout.h` kModCar*), field assignment. `src/added_car_files.h`: hooks for body, paint, wheels, names; `title()` is EMPTY for disc cars, so always fall back to the stem.
- Grip: `src/hle_nascar_audio.cpp` hook 0x1DD760 (`track_surface()`; added tracks declare `dirt_track`, editor maps have none = no penalty).
- Streaming: host -> guest only, by series in use (`src/netplay_session.cpp` cars_in_use, missing_car). A guest whose car the host lacks is told to pick another.
- Chassis request capacity is 2 x 128 + 16 (`kChassisCapacity`): split-screen requests every car twice.
- Pads while a menu is open: never report a pad on an empty port (`platform_sdl3.cpp` platform_get_pad). Pads on ports 3/4 mean a multitap, which moves player 2 and stops a 2-player race in the retail pause menu.

## Acceptance
| ID | Facet | PASS | FAIL if | Result |
|---|---|---|---|---|
| C1 | Conversion | five packs built, `mod_check` ok, 32 track packs byte-identical after the shared writer change | any difference or rejected pack | PASS |
| N1 | Car picker, Quick Race, lobby | all 9 bodies listed by name, picture and paints; click picks the card under the pointer | wrong card, blank, internal name shown | PASS |
| N2 | Pack switched off while picked | seat returns to a disc car, menu says so | menu and race disagree | PASS |
| G1 | Grip | own surface 1.44, other 1.08 (Cup, Hobby, Trucks, Modified); Outlaw stays 1.728 | retail value moves; no difference | PASS |
| A1 | AI field | same series as the player; no added car in a retail field or Career | mixed without cause | PASS |
| R1 | Race to the finish | 32 of 32 finish, results name the cars, Continue returns to the hub | hang, wrong name, old menu | PASS (Mankato, Eagan) |
| M1 | Modes | about 20 disc modes and all 6 party modes start and run | crash, stuck field | PASS |
| S1 | Split-screen 2/3/4 | 32 to 128 cars, >= 60 fps, pause and resume | crash, old pause menu | PASS (128 cars: 2P and 4P) |
| S2 | Solo 128 cars | >= 60 fps, speed >= 0.98 | otherwise | PASS |
| P1 | Paint Shop | `paint_check` ok with mouse and with controller; repaint leaves no rust marks | otherwise | PASS |
| E1 | Engine sound | each series audible, 0 clipped samples, 0 clicks | silent, clipped | PASS, sound itself SIGN-OFF |
| O1 | Streaming | a guest with no mods gets the pack before the pick, after the pick and during a race; then races it | manual step | PASS (local two-copy test) |
| O2 | Bad download | cut or altered pack refused | mounted | PASS (`mod_check`) |
| O3 | Rounds | three online rounds in a row race | old controller box | PASS |
| O4 | Over the internet, two machines | as O1 | otherwise | UNTESTED |
| S3 | Start on any controller | pauses and resumes from every pad, 1-4 players, also when the menu was never opened | nothing happens, old pause menu | PASS (virtual pads) |
| W1 | Windows build | as above on `eod.exe` | otherwise | UNTESTED |
| V1 | Look, damage, feel | owner sign-off | - | SIGN-OFF |
| W2 | Wheels and pace car look | every wheel drawn at level 0 at any distance (`lod` table 100000+ m); pace car wears STOCK.CAR `detail.tex` (RACE.RES has track grass under that name) | square or flat wheels, grass in the arches | PASS (screenshots, 128 cars Michigan 124 fps median) |
| O1 | Online | version 2 of all five in catsandsoup/eod-mods, release files match the listed sha256, installed version 1 updates itself (can take over 30 s) | otherwise | PASS 2026-12-24 (a13430f) |
| H1 | Repo | converter in C++; no scratch; ctests no worse than the last commit | otherwise | PASS: Python importers deleted 2026-12-24 with the World Editor NASCAR Import tab; editor modules load with stand-in Qt, real window UNTESTED (no PySide6 on this Mac) |

Converting: unpack the whole NASCAR disc except DATA/VIDEO. Without DATA/TRACKS* the converter still succeeds but silently loses every per-track gearing.
