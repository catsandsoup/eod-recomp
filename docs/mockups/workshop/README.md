# Workshop mock-up
Status: TO BUILD. Signed off by the owner 2026-12-23. When it is live in the game, move it to `archive/` and update `../README.md`. Behaviour, wording, layout values, motion timings and acceptance: `docs/WORKSHOP_SPEC.md` section 4.

## Use
Double-click `to-build/index.html`. No server or install. Plug in a controller, or: arrows, Enter = A, Esc = B, X, Y, Q/E = LB/RB; mouse works. The blue strip under the screen is a test aid, not part of the design; keys 1-7 do the same.

| Strip button | Shows |
|---|---|
| 1 Workshop | Tabs: Discover, Tracks, Cars, Paint, Textures, My Mods. Install, race when ready, Details (X), sort or Manage (Y) |
| 2 Join a lobby | Lobby list, download on joining, leave question |
| 3 Host a lobby | Player states, start when everyone is ready, hidden Garage Code |
| 4 Hero shot | Capture screen for the mod maker |
| 5 Offline, 6 Motion, 7 Sound | Paused downloads; reduced motion (also follows the system setting); interface sounds |

My Mods > X on "My Hurricane #65": rename with the on-screen keyboard, copy, share, version history, delete. My Mods > Y: select several, Recently deleted.

## Real and pretend
- Real: track names, sizes and pictures from the 32 converted track packages; Bristol picture is an in-game frame; car and paint pictures are game captures.
- Pretend: car, paint and texture sizes, version notes, players, lobbies, download speeds. "Opens ..." notes stand in for screens that exist elsewhere.
- Track pictures other than Bristol are 512x380 and look soft. Final art comes from hero shots (spec 4.13).

## Code map (`to-build/index.html`, one file, no libraries)
`M` item list; `rows()` shelves; `build()` tiles; `focus()` ring and scroll; `hero()` top panel; `act()` A; `more()` Details; `vers()` history; `dosk()`/`okey()` on-screen keyboard; `manage()`; `lob()` lobby screens; `shot()` hero shot; `key()` all input; `fit()` screen shape. Stage is always 1080 high; width follows the screen.

## Checked
By simulated key presses: install, armed race, bulk install, every tab, rename, copy, history, delete and restore, multi-remove, lobby, host, hero shot. Layout at 4:3, 16:10, 16:9 and 21:9: no clipped tiles, no tab overlap. NOT checked: a physical controller, a TV from a sofa, Windows fonts (Bahnschrift replaces DIN Condensed).
