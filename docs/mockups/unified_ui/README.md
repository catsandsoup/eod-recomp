# Remaining unified UI screens mock-up
Status: TO BUILD, signed off 2026-12-24; the screens are in the game. Same tokens, type and motion as `../main_menu/built/` and `../workshop/to-build/`. Covers: Multiplayer, lobby, chat, Career tab, Choose Eve, Settings, Controls, Cheats, mod settings, pause, results, notices, first launch.

## Use
Double-click `to-build/index.html`. Controller, mouse, or: arrows, Enter = A, Esc = B, X, Y, Q/E = LB/RB, Z/C = LT/RT, Space = Start. The blue strip jumps to any screen and state; it is a test aid.

## Rules of the design
- Settings, Cheats and the lobby are full-screen places like the Workshop: own title, own tabs on LB/RB. LB on the first tab or RB on the last steps to the neighbouring hub tab; B goes Home.
- Every setting page is the Custom rules page already in the game: focused name and value in large type, one sentence saying what it does, lines in two columns. A page fits without scrolling at 100% text.
- Lobby Race tab is the Quick Race page with the player list and last chat lines at the upper right. A guest gets the same page without the host's tiles: the race is shown as words.
- Rows appear only when they act: cheat strength when that cheat is on, room controls for the host, frame limit when screen matching is off.
- Anything that loses something asks first and opens on the safe answer. No hold-to-confirm.
- Force reset is in the pause menu of every mode. It is run by the overlay and never waits for the race.
- Text on screen never under 26 units of 1080.

## Research, 2026-12-24 (what was read -> what it decided)
| Finding | Decision | Source |
|---|---|---|
| Players must be able to remap every control in the game itself, by action, with sensitivity per stick and trigger; prompts must follow | Driving buttons page (NEW), stick and pedal fine-tuning kept, actions named by what they do | learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/107 |
| Accessibility first on first launch; LB/RB tabs, A select, B back everywhere; focus order predictable | First launch opens on text size and contrast; one set of buttons on all pages | .../xbox-accessibility-guidelines/112 |
| Review, confirm and undo anything destructive; never a hold; errors say what happened and how to fix it, background dimmed | Dialogs open on the safe answer; each online error has its own sentence and its own next step | .../xbox-accessibility-guidelines/115 |
| Time limits only when essential, announced, extendable | Only the new-resolution question counts down (an unreadable screen cannot be answered); results never time out offline | .../xbox-accessibility-guidelines/116 |
| Chat must be reachable and configurable the same way as everything else | Chat on Y from every lobby tab, same keyboard page as every text field | .../xbox-accessibility-guidelines/120 |
| Apply first, then ask, and go back by itself after about 15 s | Resolution flow | blueprints.launchpad.net/linuxmint/+spec/display-settings-change-revert-timer, bugnet.io/blog/how-to-fix-a-game-with-broken-resolution-options |
| Resume, settings and quit must be instant and obvious; the game must really stop | Pause opens on Keep driving; online says the race goes on | bugnet.io/blog/how-to-design-a-pause-menu-that-players-appreciate |
| Letter grids are slow but need no learning; fast schemes need practice | Grid for 5-letter codes and short messages; a real keyboard types straight in; paste works | gamedeveloper.com/design/towards-better-gamepad-text-input |
| Gran Turismo 7 rooms cannot be edited after creation and players dislike it | Everything about the lobby changes while it is open | diamondlobby.com/gran-turismo-7/how-to-play-with-friends-gt7, traxion.gg/gran-turismo-7s-biggest-problem-endures |
| Individual volumes, key rebinding, easy reset, switching device on the fly | Kept; reset per page on Y | gamedeveloper.com/design/create-better-game-settings-options-handy-checklist- |
Not found: published guidance on results screens and on remap clashes. Those two follow our own rules (own place always in view; a clash swaps the two and says so, as `menu_pad_assign` does).

## Nothing lost: every row, button, state, entry and exit
Read from the code 2026-12-24. Ids are the row ids the new page must press. NEW = does not exist today.

### Multiplayer hub and browser (`rows_online`, `activate_multi_card`, `update_online`)
| Today | Here |
|---|---|
| Cards Quick Match, Server Browser, Create Server | One page: Host a lobby, Join with a code, Join by address, then the lobbies themselves |
| `host` | Host a lobby |
| `code`, pad letters, typing, Backspace, paste, 5 letters | Join with a code: letter grid, typing, paste, X deletes, Start joins. Alphabet `23456789ABCDEFGHJKMNPQRSTUVWXYZ` |
| `addr` | Join by address: number grid, typing, paste |
| `browse_tab` Friends / Local network, `crew:`, `lan:` | Two shelves, both always on screen |
| `browse_empty` (two texts) | One tile per empty shelf saying the same |
| L2/R2 switches list, X opens rules | Not needed |
| Back to Home, Start/F1 closes over a running race | Same |

### Connecting and errors (`online_modal_title`, `classify_online_error`)
| Today | Here |
|---|---|
| SETTING UP LOBBY / CONNECTING TO LOBBY + `status` + `leave` (only when `can_cancel`) | Full-screen "Joining" with the step in words, Cancel |
| LOBBY NOT FOUND, FULL OR LOCKED, VERSION MISMATCH, CONTENT MISMATCH, REMOVED BY HOST, HOST LEFT, CONNECTION LOST, TIMED OUT, RACE IN PROGRESS, SESSION ENDED, COULD NOT CONNECT | One dialog each, plain title, sentence, next step |
| `join_retry` RETRY / REJOIN (not after removed or version; in-lobby only when `retryable_error`) | Try again / Rejoin, same conditions |
| `profile_search`, `profile_match` | "Checking what you have installed", Restart and rejoin |
| `join_back`, B | Back to Multiplayer |

### Lobby (`rows_online`, `netplay_session.cpp` options)
| Today | Here |
|---|---|
| `start`: START EVENT, ALONE, REMATCH, WAITING + reason | Main button on Start: Start race, Start alone, Race again; when it can't, the reason in words |
| START - NOT ALL READY, confirm | Dialog "2 players aren't ready": Wait (safe), Start without them |
| `ready`, blocked without a car, DOWNLOADING MAP n% | Main button on Start: Ready / Not ready; picks a car first; download bar on the button |
| `lobby_tab` | Tabs Race, Players, Rules, Room |
| `opt:track`, `custom_map`, `map:`, `empty_maps`, `map_back`, `change_map` | Track tile: Choose a Track, as Quick Race (All, Original, Workshop) |
| `opt:mode` | Mode tile: Choose a Mode, as Quick Race |
| `opt:laps` `kills` `time_limit` `flags` `targets` `ai_bots` | Number tiles, only those the mode uses |
| `opt:players` MAX PLAYERS | Rules > Most players |
| `opt:car`, `opt:paint`, `open_car_browser`, `online_garage` (not while ready) | Car, Paint, Garage tiles; Garage says "Not while you're ready" as a message |
| `opt:assigned_car`, `opt:detention_role` | Car tile: "School bus. The host drives it in Detention" |
| `opt:driver_names`, `rule_turbo` `rule_chicken` `rule_damage` `rule_durability` `rule_recovery`, `tune_turbo` `tune_reload` `tune_force` `tune_size` | Rules tab, two columns; strengths appear with their cheat |
| `open_rules_drawer` | Rules > Custom rules (the page already in the game); guest: the same lines without arrows |
| `opt:drivers`, `open_dares`, `dare` | Drivers line; Dare tile; "Only first place wins it" (`feats_dares`) |
| `opt:skip_stuck` | Dialog on Start: "Sam's download has stopped": Start without Sam |
| roster `player` (name, car, ping, YOU, READY, NOT READY, SYNCING MAP, NEXT EVENT, IN RACE, SPEAKING, MUTED), header counts, `ai_summary` | Player list on the Race tab (first ones and a count); full scrolling grid for 128 on Players |
| `kick:` two presses | Players > a player > Remove: dialog, Keep first |
| `p2_seat` | Second player tile |
| `modset`, content problem, "picked a car you do not have" | Line under the track name, red when it blocks |
| `lock_room`, `late_join` | Room tab |
| `hide_code`, Garage Code in the bar, Ctrl/Cmd+C, `route` | Code beside the title; Hide on the Room tab; Copy the code (button and Ctrl/Cmd+C) |
| `mic` + NO INPUT / DEAFENED, `mute`, `deafen`, `voicevolume`, `voicefocus` | Room tab, Voice column |
| `end_event` BACK TO LOBBY / CANCEL START | Pause > End the race for everyone; loading screen > Cancel start |
| `withdraw` | Pause > Leave this race, stay in the lobby |
| `leave` CLOSE LOBBY / LEAVE LOBBY / LEAVE PARTY | B in the lobby and Room tab: dialog, Stay first |
| Text chat: does not exist in the code (no message, no command) | NEW: Y in the lobby and pause menu; last lines on the Race tab |
| Mute one player: `muted` only follows MUTE OTHERS | NEW: Players > a player > Mute |

### Career (`rows_play` Career, `eve_pick_*`)
| Today | Here |
|---|---|
| `career_warp` (8 places) + `career_continue` | One shelf: the place you press is where you start |
| Snapshot card: rank, cash, garage, Eves | Line under the title |
| `career_new`, `career_new_confirm`, `career_new_cancel` | Start again: dialog, Keep my Career first |
| CHOOSE EVE, note "CAREER WON", `eve_pick_N`, back / close (-1 / -2) | Choose an Eve |
| DRIVE WHICH CAR?, start on the driven car, back to list | Which car? |
Choose Eve and Which car are drawn by the old code (`rows_play`, `frontend_draw`), so section 6 cannot be deleted without them. Owner, 2026-12-24: the original screens inside Career (garage, dealer, repair, upgrades, malt shop, raceday, rank) stay. Every original screen outside Career goes.

### Settings (`rows_settings`, `rows_graphics`, `rows_inputs`)
| Today | Here |
|---|---|
| `resolution`, `apply_resolution` | Picture > Resolution: list, applies, asks "Keep this picture?", goes back after 15 s |
| `fullscreen` `vsync` `fps_limit` `smooth` `frameskip` `detail` `fov` `fps` | Picture, plain names |
| `plume_look`, `modern`, `m_*` (9 rows) | OWNER QUESTION: proposed to go |
| `audio` `volume` `menumusicvolume` `musicvolume` `enginevolume` `sfxvolume` `announcervolume` `voicevolume` `voicefocus` | Sound |
| `music`, `song*`, `songx*` (reason), `musicscan`, `musicnone`, `musicback` | Sound > My own music |
| `pause` `fast_boot` `skip_memcard` `recovery` `durability` (HOST RULE ONLINE) `nickname` `snapshot_buffer` | Game |
| `unified_fe` | OWNER QUESTION: proposed to go, with every use of `unified_frontend` |
| `dev1`-`dev4` swap | Controls > Who has which controller |
| `kbport` `padlayout` `kblayout` `vibration` (first three not on Windows today) | Controls |
| `dz` `out` `curve` `tdz` `tcurve`, players 1 and 2 | Controls > Sticks and pedals, with a live picture of the stick |
| `bind` (read-only list) | Controls > Driving buttons. Changing them: NEW |
| `key0`-`key15`, Esc cancels | Controls > Keyboard keys; a clash swaps and says so |
| `text_size` `high_contrast` `menu_pad0`-`7` `menu_pad_defaults` | Accessibility |
| `verbose_logging` `visual_inspector` `log_path` `crash_dir`, version | Files and help |
| `first_run_done` | First launch: Continue |
| Y reset page, KEEP / RESET | Y, dialog, Keep first |
| Details panel per row, "APPLIES: LIVE / NEXT LAUNCH" | The sentence at the top; "From the next start" when it is not at once |

### Cheats (`rows_cheats`)
All 23 rows: Racing (turbo, chickens, unbreakable, 7 prizes, 4 strengths), Career (unlock, 6 career cheats, cheats in Career). OFFLINE ONLY while online: a sentence at the top. Buh-Kwawk and Chicken fight switch each other off and say so (`toggle_prize`).

### Mods outside the Workshop (`mod_manager.cpp`)
| Today | Here |
|---|---|
| Use mods in local games, Allow gameplay mods | Mod settings (Workshop > My Mods > Manage) |
| Installed list, on/off, details, conflicts, needs, uninstall | My Mods (done) |
| MOVE UP / MOVE DOWN | Mod settings > Which mod wins |
| Downloads: progress, retry, cancel, Cancel all | Tile, Details and counter (done); Stop all downloads: Mod settings |
| Import file, import folder text, Export to file | Mod settings |
| Received list, delete, Clear all received | Mod settings > Got from lobbies |
| My mods (made by you), Built-in Phantom and Cup Car, filter chips | My Mods: "Made by you" shelf; built-in cars are not mods and leave; tabs replace chips |
| Mods unavailable in this mode; online uses the host's mods | Sentence at the top |

### Pause (`rows_quick_rail`)
| Today | Here |
|---|---|
| `qr_resume`, B, Start | Keep driving |
| `qr_scoreboard` + active rules | Always on the right |
| `qr_rematch` | Restart the race |
| `qr_paint_shop` `qr_career_save` | Career: Paint Shop, Save |
| `qr_warp_*` (6) | Career: Go to, pictures |
| `qr_next_round`, `end_event` | Host: Next round, End the race for everyone |
| `qr_jump_hub` `qr_jump_online` `qr_jump_career` | Leave the race: Home, Multiplayer, Career |
| `save_jump_save` `save_jump_discard` `save_jump_cancel`; failed save stays | Leaving Career: Stay, Save and leave, Leave without saving |
| `qr_force_reset` | Stuck? Force it back Home |
| `qr_full_menu` | Settings, Cheats, Workshop: three lines; B returns to the pause menu |

### Results
| Today | Here |
|---|---|
| `draw_results`, 1-128 rows, Race (time, best lap, laps) / Arena (place), wrecked, still racing, quit, ties, local players | Same, own place in view on opening |
| Continue, Restart | Back to Quick Race, Race again |
| Career Eve: event k of n, standing, points; Continue / quit; complete | Next event, Quit this Eve (asks), Eve complete |
| Online panel "Event results" 9 states, "Returning to the lobby" | Same page over the race |
| Dares results | `feats_dares`, being built elsewhere |

### Notices
| Today | Here |
|---|---|
| Error screen: `browse`, `retry`, `quit`; fatal: restart | Same three, plain words |
| Disc browser: `dir`, `up`, `use`, `file:`, `cancel`; INSTALLING YOUR DISC | Find your game, installing bar |
| First-launch cook banner, Failed + Retry | Getting ready pill with bar; Try again |
| Controller lost, reconnect or take over, dismiss | Same |
| Seat dropped / refused toasts, status line, `launch_error` | Toast |
| Speakers, frame rate, renderer look notice, inspect banner and toast, online strip | Same places, new look |
| Race badge "Standard (Vanilla) [GRAV 1.50x]", rounds, fuse, storm, zone and storm warnings | One line in words. World markers and name tags stay |
| Banners from `consume_banner` | Same text, new look |

## The original game's own menus: every screen the program opens outside Career
Method, 2026-12-24: all `.lyt` layouts decoded with `tools/formats/layt.py`, then every layout name in `SLUS_209.10` traced to the function that opens it. 134 names; the ones not listed here are Career screens (`tu*`, `buy*`, `malt*`, `hc_*`, `gate*`, `rank_*`, `won`, `locker`, `*choose_eve`, `sell_car`, `repair`, `teleport`, `tel_drive`, `last_eve`, `saveprompt`, `upgradecar`, `endsection`, `infotext`, `cecar`) or cannot be reached (another game's leftovers: `RaceSet*`, `op*`, `leagues`, `eves`, `mpeves`, `Replay*`, `trackpoint`, `NamedSaveFile`, `OpenFile`, `pkit_*`, `e3chal`, `techdemo`, `home`, `loadkiosk`, `imgtest`, `alt_start`, `yesnocan`, `creatsrv`).

State 2026-12-24: `f_00270C10` (`src/session_start.cpp`) is the only door to an original screen. Outside Career `original_menu_allowed()` lets just the loading screens through (2C1A0C, 2C2018, 2C2178, 2C26F4, 2C6118); every other caller is answered -1 and logged `[SESSION] original menu XXXXXXXX refused`. Three refusals within 120 frames end the attempt and the page that started it shows "The race did not start". `f_002A1298_orig` still runs as the game's main loop, but its screen (caller 2A16D8) is answered in code and never opens. The car and track screens' own code is no longer called.

| Original screen (opener) | What it can do | New home | Today |
|---|---|---|---|
| `dd_legal` 2C6068, `splash` 2C5B38, `start` 2BEC08, attract film | Legal text, title, press Start | First launch and Home; legal text and film in About | Title skipped; legal and film gone |
| `main` 2A1298 | Action, Career, Load, Options | Home | Runs hidden under the hub |
| `arcade` 2C0EB0 | Race, Dare, Save; also opens options and unlock list | Quick Race, Dares; saves by itself | Replaced |
| `s_and_m` 2C0BB8 | Single or Multi | Quick Race, Split-Screen | Answered in code |
| `track1` / `track23` / `track4` 2C7340 | Track | Choose a track | Replaced |
| same: `#ai_strength`, 5 levels, `0x3EC458`: 1 Rookie, 2 Pro, 3 Veteran, 4 Champ, 5 Legend (4-player screen has none, no computer cars) | How good computer drivers are | **AI difficulty**, see below | Built |
| same: `#event_count`: 1, 3, 5, 7 events | An Eve: several events in a row on one track, with points | Race length > An Eve of 3, 5 or 7 events | Built |
| `myoeve` 2C6BE8, `addevent` 2C6500, `remevent` 2C6878, `chtrack` 2C6190 (track value 1000, needs Career finished: `until_career_done`) | My Own Eve: add and remove events, pick ONE track (`chtrack`) and add events legal at it, start | Quick Race > My own Eve, open to all | Built |
| `carchoose` 2A4FC8, `carclass` 2C9930, `Drivers` 2A59E0 | Class, car, paint, driver name; speed, handling, durability | Choose a car, Garage | Built, but players 2 to 4 cannot set a name: **NOT BUILT** |
| `rollcall` 2B7710 | Press to join, class, car, name for 4 players | Split-Screen join | Built, but players 2 to 4 cannot set a name: **NOT BUILT** |
| `chalcat` 2CB410, `chal` 2CA068, `dd_chsr` 2CAEA0 | Dares: 5 chapters x 6, medals, car | Dares page | Replaced |
| `turaceday` 378E50, `tustand(_mp)` 378060, `tuevent_mp` 379728, `tueventconfirm`, `tuexit` 378808 (used by an Action Eve too) | Next event, skip event, standings between events, choose the next event, leave | Eve page between events | Built |
| `endeve(mp)` 376F00 / 377600, `evesum` 376348, `awards` 37C8E8 | Final standings, total points, hits, kills, bonuses, awards; Exit, Restart Eve | Results, Eve edition: standings and My night | Built |
| Race over panel 0x1039B0; `tureplay` (cameras, focus car, restart, pause, exit) | Watch the replay | Results > Watch the replay | Built |
| Pause: Resume, Restart, End Race | | Pause | Replaced |
| `options` 2A1CA8 | Volume, Audio/Video, Setup, Extras | Settings | Replaced |
| `sound` 2A4B30 | Music, effects, announcer volume | Settings > Sound | Replaced |
| `display` 2A3CF0, `s_adjust` 2A3B40 | 4:3 or 16:9, screen position | Not needed: the picture always fits the screen | Replaced |
| same: Mono, Stereo, Dolby Pro Logic II | Sound output | Settings > Sound > Speakers: Stereo or Mono | Built |
| `controller` 2AABD8 | Normal, Type 1, Type 2 button sets | Controls > Driving buttons: three ready-made sets, then change any one | Built |
| `vibration` 2CD828 / 2CDD08 | On/off for each player | Controls, one line for each player | Built |
| `setup` 2CD590: Speed MPH / KPH | Units | Settings > Game > Speed shown in | Built |
| `rating` 2ABA08, `unlock` 2C3088 | Reputation points and what they open: 16 cars and tracks, 500 to 70000 points (`unlock.val`) | Dares > Prizes: points and what comes next; Unlock all stays in Cheats | **NOT BUILT**, mock-up `../polish/` |
| `feats` 2C3358 | Feats, done or how to earn | Dares > Feats | Replaced |
| `videos` 2CCF08 | 10 event films, opened by Career rank (`vidrank.val`: Compact Derby, Chain Race, Boat Race, Derby Basics, Derby Strategy, Flagpole Race, Camper Race, Figure 8 Bus Race, Car Soccer, Extreme) | Settings > Extras > Films | Built |
| `credits` | Credits | Settings > Extras > Credits | Built |
| `loadbth` 2C1CA8, `gensave*`, `gmem3lin`, `gsaving`, `mem3line`, `msaving`, `namenter` 2B6938 | Choose a save, save now, name it, errors | Saves by itself; Career page: Choose a save, Make a copy | Built |
| `loadtrk` 2C18B8, `loading` 2C2420, `l-hint*.img` | Loading picture and driving hints | Our race splash, with the hints | **NOT BUILT**, mock-up `../polish/` |
| `cancel`, `input`, `ok`, `yesno` | Small questions | The new dialog | Must never open |

Original pause menu and its "reconnect the controller" box: only `f_00116558` switches them on. It is wrapped (`config/hle.txt`) and always refused, logged `[SESSION] original pause menu refused`. Controller lost: solo opens Pause, split-screen waits on our own page.

Known, not menu work: quitting an online race while it loads, several times in a row, can close the game (`Can't load resource set ".trk"`); fast random input in Career once ended in a game panic.

## AI difficulty (owner, 2026-12-24: a real setting, working everywhere)
- Original table `0x3F6A30` read by `0x15F4D8`: Rookie = easy; Pro = half way to medium; Veteran = medium; Champ = half way to hard; Legend = hard. It blends each event's own `easy/medium/hard` speed and skill figures. Stored at race setup +0x28 (`kSessionAIStrength`). Written in 3 places by `src/session_start.cpp` as 1.
- One choice, same five names, everywhere computer cars drive: Quick Race, Split-Screen, Dares (today's Easier / Original / Harder becomes the same line, with "As the dare was made"), Online lobby (host rule, shown to guests), Eves, My own Eve. Career keeps its own.
- The last choice is remembered. Default Pro, what players race against now.
- To prove in the build: events with one flat skill figure instead of three (`skill: using flat skill`), mod tracks, NASCAR, battle modes and all car counts must also change. Measure lap times and wrecks at Rookie, Pro and Legend for each mode, not only that the number is stored.

## Build notes from the finished mock-up
- `current/index.html` is one file: style, engine, screens as data (`V.<name>`). Art in `current/art/`.
- Checked in a headless Chromium: 768 focus positions per size with no cut word, no overlap and no focus outside the page, at 1024x768, 1280x720, 1280x800, 1920x1080, 2560x1440, 3440x1440, 3840x1080, with text 100 / 150 / 200 % and high contrast; about 86,000 random inputs (buttons, keys, clicks, fake controller, resizes, jumps); scripted journeys and attacks. Not checked: a real controller, the game itself.
- Rules the tests forced, keep them in C++: a delayed heading dies with its page; a grabbed key beats every menu shortcut; joining dies on Cancel; the picture countdown dies when the page changes; buttons and keys swap, never double; Pause cannot be moved.
- Large text: a name shrinks to fit (never under 26), a tile note that does not fit is left out, the heading drops its second line first, then shrinks.
- Career place pictures (Malt Shop, Dealer, Time Gates, Troy's Place) are stand-ins from tracks and cars. Take real ones in the build.
- Ready-made button sets are proposals: read the original's Normal / Type 1 / Type 2 before building.

## Online additions (data owned by the Online session, `runtime/app/game_frontend.h`)
| Row | Data | Home |
|---|---|---|
| Public lobbies shelf | `Snapshot.public_lobbies`, `lobby_list` Loading / Ready / Unavailable, join by `JoinCode` | Multiplayer hub; Unavailable drawn as its own tile, codes still offered |
| Who can join | Option `public_lobby`, default code only | Lobby > Room > Public lobby |
| Make host | Command `MakeHost`, `Snapshot.next_host` | Lobby > Players > a player |
| Host leaves | phase Connecting then Lobby | Joining page, then a short notice. Never an error |
| Text chat | Command `Chat` (120 bytes), `Snapshot.chat` (last 50) | Y in the lobby, Chat page, race menu |
| Mute one player | local only | Lobby > Players, X |
