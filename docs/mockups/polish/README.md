# Polish pass mock-up
Status: BUILT, signed off by the owner 2026-12-25. In the game: `code`, `load`, `home`, `dares`, `won`, `prizes`, `who`, `cars`, `list` (`Online::browser()`, drawn by `Screen::Kind::Rooms` in `runtime/ui/board.cpp`; no lap or players' cars, the lobby data has none). `lobby` is `Online::race()` as `Screen::Kind::Grid` with `starting_grid()` (up to 8 cars; large text or a narrow window keeps the list of names; while others race, "Racing now" and the chat take the place of the cars; three red lamps in the last 3 s of a countdown); the start lights are on the start picture (`online_screens::race_begins`). Buttons and labels are short plain words; descriptions stay sentences. Asked for 2026-12-24. Look and feel: Awaiting Human Visual/Feel Sign-Off. Style, type and controls as `../unified_ui/to-build/`.
Open `to-build/index.html` in Chrome or Safari. Arrows, Enter, Esc, mouse or a controller; the blue strip jumps to any page. `Less motion` = the game's own setting.

| Page | What is new | Data the game already has |
|---|---|---|
| `list` | Server browser: rows with track picture, players, connection bars and live race progress; the chosen lobby's cars drive in on the right. Loading, empty and not loading states | `Snapshot.public_lobbies`, `lobby_list`. Each player's car and the lap of a race: NOT sent yet, needs the online side |
| `code` | Letters drop into plates, a garage door closes and opens on the lobby | `JoinCode` |
| `lobby` | Players stand on the grid in their own cars, headlights on = ready, chat in a bubble over the car, start lights | `Snapshot.players`, `chat` |
| `load` | Driving tips over the start picture, which stays until the race runs (`page_kit::cover_up`), so the original loading screen never shows | tips: `page_kit::tip` |
| `home`, `dares`, `won` | Dares on Home with changing pictures; WON stamp; a proper moment when a dare is won | `dares` |
| `prizes` | Points as a road with the 16 prizes | names and points: read `unlock.val` (opener 2C3088). Order, names and points here are samples |
| `who` | Every split-screen player gets a name | new: names for players 2 to 4 |
| `cars` | Career cars big, on a lit floor | the real 3D car (`menu_car`), turning with the right stick |

Motion: focus ring glides about 0.12 s; cars drive in 0.95 s, 0.055 s apart; joining grows the picture to full screen 0.62 s; garage door 0.5 s; WON stamp lands at 0.85 s and the picture shakes once. Only position, size and opacity move. Players, names, points and money on the pages are samples.
