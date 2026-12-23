# Paint Shop vinyl placement mock-up
Status: CURRENT. Not signed off. New look of J05 (`remaster/24` to `27`) in the style of `../workshop/to-build/` and `../main_menu/current/`. The rest of `remaster/` still holds until it is redesigned.

## Use
Double-click `current/index.html`. Controller, mouse (drag the vinyl, a corner, the round handle; right-drag looks, wheel zooms) or: arrows, Enter = A, Esc = B, X, Y, Q/E = LB/RB, Z/C = LT/RT, [ ] = turn, Shift = big nudge. The blue strip is a test aid; keys 1-6 do the same.

## Rules of the design
- The car is the screen. Vinyl settings never cover it: five values along the bottom, everything else one step away with the car moved aside.
- LB/RB means the tabs you can see: Paint Shop pages when choosing, sides of the car when placing. Looking around moves from LB to holding Y (tap-or-hold on LB would clash).
- On the car: left stick moves, D-pad nudges, right stick turns, LT/RT resize, X settings, A places, B cancels. Values light up as they change.
- Settings: LT/RT change (ten times as fast as the D-pad), A types or picks an exact number, Y puts one value back, X or B returns.
- A vinyl starts on the car and its middle never leaves the bodywork (owner, 2026-12-23): pushed past the edge it slides along it, over a window it jumps to the nearest paint. Parts that hang over an edge show faintly. Place is never off.
- Text on screen never under 26 units of 1080.

## Nothing lost: today's panel (`runtime/ui/overlay_core.cpp`, Placement and LayerEdit)
| Today | Here |
|---|---|
| Position X, Y | Across, Up and down |
| Rotation, Flip, Mirror (4 kinds) | Turn, Flip, Mirror on the bottom row |
| Width, Height, Lock aspect | Size on the bottom row; Width, Height, Keep its shape in All settings |
| Skew | Slant |
| Paint on: car or flat sheet; Wrap depth, Wrap angle | Paint on; Wrap reach, Wrap bend |
| Camera button, LB + right stick, 7 presets | Side tabs, hold Y. Three-quarter view: hold Y |
| Place artwork, Commit, Cancel | Place it, Save it, B |
| Type a number (X in a slider), reset (Y) | A, Y |
| 8 vinyls, 12 colours | Tiles; LT/RT changes the colour on the tile |

NOT shown, must keep when building: Unlink pair, bumper that mirrors itself (message), named panel under the vinyl, Brush and UV tools, Text and numbers, My groups, import, layer order/lock/opacity/multi-select, undo during Browse with redo on R3, Save & Apply, Exit question, B leaving with unsaved work.

## Real and pretend
- Real: the car, garage and light are captures of the game (Rocket, 2026-12-23), painted white and black to find exactly where paint can go; vinyl names, colours, limits and stick speeds are from the code.
- Pretend: vinyls are flat, they do not bend over the body; looking around slides the picture; Wrap and Paint on change only their value; the other tabs.

## Code map (`current/index.html`, one file, no libraries)
`MASK`, `BODY` where paint goes (inside the page: browsers refuse mask files on a double-clicked page); `V` vinyl being placed; `SET` settings; `car()` full redraw, `frame()`/`touch()` cheap update while moving; `begin()`, `done()`; `key()` buttons; `padStep()` sticks; `fit()` screen shape.

## Checked
2,500 random presses at each of 4 shapes (4:3, 16:10, 16:9, 21:9): no script errors, cut text or overlaps. Mouse drags, and sticks and buttons through a simulated controller. NOT checked: a physical controller, a TV from a sofa, Windows fonts.

## Faults seen in today's game while capturing
- Opening the Paint Shop the moment Career starts gives a black room with no car. A few seconds later it is fine.
- Left and Right views zoomed out put the camera behind the garage wall.
- The new Home has no `nav:1`, so the MCP `paint_open` route by menus needs its first step changed.
