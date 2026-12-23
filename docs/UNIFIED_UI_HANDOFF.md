# Unified UI: move every remaining screen to the new look
For the agent that takes this over. Written 2026-12-24 on top of `e989bcf`. Other sessions edit `frontend.*` and `overlay_core.cpp`, so this file names functions, not lines: grep for them.

## 0. Goal (owner's words, 2026-12-24)
"we really need to unify the unified ui across your entire design lanugage and brand kit. Mockups and eveything." "None of the old unified UI should remain or be shipped."
Earlier, 2026-12-23: replace "the entire unified UI with this theme without losing any functionality".

Done means: every screen in section 5 is drawn by a `page_kit` page, every function in section 5 still works by mouse, keyboard and controller, and the old drawing code in section 6 is deleted, not hidden.

Answered 2026-12-24, see section 10 (in-Career screens stay out). Background: in-Career screens (Sweeny's shop: Upgrades, Paint, Drive; the old Career "Main Menu"; Choose Eve; "Drive which car?"). Another session relayed the owner's words "Not the in-career screens for now but the unified UI for sure". The later sentence above may or may not include them.

## 0a. Ship gate (owner, 2026-12-24, later the same day; wins over anything below)
Owner's words: "Please ship with absolutely everything to do with the new UI thoroughly confirmed and implemented everywhere wisely", "incredibly thorough research, incredibly granular UI design and control. Absolutely every single feature available and optimized for this new UI. Nothing missing. Checked on all resolution sizes. Checked in Wine or similar for Windows."
The Windows x64 + macOS arm64 release is ON HOLD until all of this is true:
1. Inventory first: a table of every row id, button, modal, error state, entry and exit found in the code (not only section 5, which may have gaps), each with its new home. It is finished when every line has been used in the new UI by mouse, keyboard and controller.
2. No old screen reachable; section 6 deleted; its grep is empty.
3. Research for each kind of screen (lobby, settings, remapping, pause, results, chat) from current console games and platform guidelines, with links in that mock-up's README.
4. Every screen looked at, in screenshots, at 1280x720, 1280x800, 1024x768 (4:3), 1920x1080, 2560x1440, 3440x1440 (21:9), 3840x2160 and 5120x2880, plus maximum text size and high contrast. Sizes this Mac cannot show for real: say so, do not count them as checked.
5. Every transition: launch, race start, pause, quit mid-race, finish, Career in and out, split-screen, online host, join, leave, kicked, connection lost, stuck load and force reset.
6. The Windows build run under Wine or similar: start, every screen, one race, quit. Wine is not a real PC and does not prove graphics drivers or real controllers: report it as Wine only.
7. Full ctest run on the final build. On 2026-12-24 07:55, 31 of 150 failed or did not run. Give each one a cause: real fault (fix), or out of date (say why). Never weaken a check to pass.
Mock-ups: make them for ALL remaining screens before coding, then ask the owner for one yes on the whole set, with all open questions in the same message.

## 1. State
| Screen | State | Code |
|---|---|---|
| Home, top bar | New look, live | `runtime/ui/play_ui.cpp` |
| Quick Race, Choose a Track / Mode / Car, number dialogs, Custom rules, Who is playing | New look, live | same |
| Workshop (Discover, Tracks, Cars, Paint, Textures, My Mods) | New look, live | `runtime/ui/workshop_ui.cpp`, `docs/WORKSHOP_SPEC.md` |
| Garage, Paint Shop, Parts, Design Library | Own kit in the same style (`paint_ui_*.h`, `ps_*` in `overlay_core.cpp`). Owned by the Paint Shop sessions: agree with them first | `docs/PAINT_SHOP_*.md` |
| Dares and Feats | Mock-up signed off; another session is building it (`dares_page.h`) | `docs/mockups/feats_dares/` |
| Everything in section 5 | OLD look | `frontend_draw.cpp`, rows from `frontend.cpp`, `frontend_online.cpp` |

`Menu::hub()` decides new or old: it returns the new page for Home, Solo and Split-screen only; anything else falls through to `draw_menu_body`. `Menu::workshop()` does the same for the Workshop. `draw_menu_body` asks both first.

Pictures of the finished screens, captured from the game: `docs/mockups/main_menu/built/*.jpg`. Match these; the game has moved past `main_menu/current/index.html` for Quick Race.

## 2. Design language
Source of truth in code: `runtime/ui/page_kit.h` (colours, styles, shared parts) and `runtime/ui/crisp.h` (text, shadows, pictures, easing). Source in words: `docs/WORKSHOP_SPEC.md` 4.6 to 4.15. Never invent a new colour, size, radius or timing: take one from there.

- Stage: always 1080 units high, `W_` 1440 to 3840 wide. `X()`/`Y()`/`P()` convert to pixels, `u_` = pixels per unit. `narrow()` = 4:3 or large text.
- Safe area: text and focusable things stay 96 from the sides, 54 from top and bottom. Pictures and shades run to the edge.
- Colours: ink `0d0f12`, tile `242b36` to `1a202a`, focused tile `5a4022` to `46321c`, edge `38414f`, text `f5f7fa`, grey `a9b1bd`, accent `ffab47` to `f28f24`, good `8fe39a`, bad `ff9c8e`. Players: `ffab47`, `5fb0ff`, `7ddb7a`, `e58bff`.
- Type: condensed display face for titles, tabs, names and big values; body face for sentences. Body text never under 26. Styles of 74 and up hold capitals and digits only.
- Page shape: title and tabs on one line at the top; picture upper right with three shades so words read; name, one sentence, main button on the left; tiles below; prompts at the bottom with P1 to P4 at the right. No boxes or bars behind headers or prompts.
- Focus = travelling accent ring + warm fill + 3% growth. Never colour alone. State = word + colour.
- Tile for a setting: label on top (step number in a circle when order matters), the value in large type, one short note, arrows when left/right changes it, thin bar when it has a range.
- Motion: ring 100 ms, tile 140 ms, words leave 80 ms and return 160, tabs 160, page 200, new value slides 180 from the side it was turned towards. All with `crisp::ease`. A press never waits for an animation.
- Hero: the real 3D car (`menu_model`, `menu_car::get`) wherever a car is the subject, turned by right stick or drag. The track's own film (`track_film::play`) where an original track is the subject, after 0.45 s over the still picture. Added tracks have no film: the NASCAR disc has none (all 56 of its films checked).
- Words: plain English, sentence case in body text. No "chassis", "strip", "HUD", "PS2", "Plume look", "GS", "vanilla", "retail". Say what happens. Never label which input device is in use.
- Cheats never sit with mods. Menu Music defaults to 0%.

## 3. Interaction rules
- LB/RB (Q/E) = the tabs on screen. LT/RT (PgUp/PgDn) = less/more on the focused setting. A = main action. B = one step back. X = more about this. Y = sort or manage. Start = the page's big action (Start race, Ready).
- Every screen opens with something focused; Back returns to the same tile. Shelves stop at edges with a nudge, lists wrap.
- A dialog opens on the safe choice. Number dialogs: big value, left/right, quick picks, B undoes.
- Show only what applies. Rows come and go with the mode, lobby role or device; never a greyed row that says "not in this mode".
- Mouse: pointing selects, one click acts, arrows on a tile are their own targets, the wheel moves one row. `Kit::settle()` stops a resting mouse from stealing focus. Everything also works with D-pad, A and B alone.
- Prompts follow the last device used, and the player's remapping.
- Keep one page per task. Research behind this: Gran Turismo 7 keeps custom race settings on one page; Forza Motorsport 7 was criticised for splitting them; console guidelines say avoid scrolling and reach everything by D-pad (links in section 9).

## 4. How to build a page
1. Derive from `page_kit::Kit` and `frontend::HubPage` (or `frontend::Page`, as the Workshop does). `play_ui.cpp` is the model to copy: `sync()` reads the Menu, `build()` makes cells, `words()` the hero text, `press()`/`step()` act, `draw_*()` draw.
2. Never copy logic out of the Menu. Rows already hold every value and rule: read them with `menu.rows_for(tab)`, act with `menu.press(id, fx)` and `menu.step(id, dir, fx)`. A row the page does not know must fail loudly in development, or a function gets lost.
3. Fill `areas_` (mouse) and `spots_` (names and ids for the game MCP and accessibility) while drawing. With a dialog open, list only the dialog's options as `option:N`.
4. Route it in `Menu::hub()`. Then delete the old branch of `draw_menu_body` for that screen in the same change.
5. Shared parts belong in `page_kit`, not in one page. Move `draw_setup`, `draw_lines` (switches, bars, sections), `meter`, `nudge` and the chooser's scroll bar there first: Settings, Cheats and lobby rules all need them. Split new screens into their own files (`settings_ui.cpp`, `online_ui.cpp`, ...); `play_ui.cpp` is already 1,200 lines.
6. Add files to the list in `CMakeLists.txt` beside `play_ui.cpp`.

## 5. Old screens and every function to keep
Row ids are in `frontend.cpp` / `frontend_online.cpp`. Tick each one off in the mock-up's "Nothing lost" table, as `docs/mockups/main_menu/README.md` does.

**Multiplayer** (`rows_online`, `activate_online`, `update_online`, `SubScreen::MultiplayerHub`, `activate_multi_card`)
- Hub: Join, Host, and the other cards. Browse: Friends / Local network tabs, `code` (pad entry: up/down picks a letter, right adds, left deletes), `addr`, `profile_search`, `profile_match`, `browse_empty`, `join_retry`, `join_back`.
- Lobby: `start`, `ready`, `end_event`, `withdraw`, `lobby_tab` (Lobby / Race rules), `custom_map`, `change_map`, `map_back`, `empty_maps`, track, mode and car pickers, `open_rules_drawer` (guests see rules read-only), `ai_summary`, `player` rows with mute and `kick:`, `p2_seat`, `online_garage`, `modset`, `lock_room`, `late_join`, `hide_code`, `mic`, `mute`, `deafen`, `leave`. Copying the code; hidden Garage Code.
- States: connecting, errors (`OnlineError`: not found, full, version, content, removed, host left, connection lost, timed out, event running), `online_modal_title`, mod download on joining (mock-up: `docs/mockups/workshop/to-build`, spec 4.5 and 5).
- Known faults: long mode names run over the arrows; player lines leave their box; Career car tiles (`browser_cat:7`) have no picture.
- 128 players must fit and scroll. Text and voice chat stay.

**Career tab from the top bar** (`rows_play` with session Career): `career_continue`, `career_warp` (target), `career_new`, `career_new_confirm`, `career_new_cancel` (overwrites progress: safe choice first).

**Settings** (`rows_settings`, `rows_graphics`, `rows_inputs`): one place, tabs Picture, Sound, Driving, Controls, Accessibility, Files and help.
- Picture: `resolution` + `apply_resolution`, `fullscreen`, `vsync`, `fps_limit`, `smooth`, `frameskip`, `detail`, `fov`, `fps`, `plume_look`, `modern`, `m_soft` (owner rule: keep the remaster off; ask before showing or removing renderer rows).
- Sound: `audio`, volumes, `voicevolume`, `voicefocus`, custom music (`musicscan`, `musicnone`, `musicback`, folder browser `browse_into`).
- Accessibility: `text_size`, `high_contrast`, `menu_pad_defaults` and menu button remapping. The new page must honour both settings itself.
- Game and network: `unified_fe` (pointless once the old UI is gone: propose removing), `pause`, `fast_boot`, `skip_memcard`, `recovery`, `durability`, `nickname`, `snapshot_buffer`.
- Help: `verbose_logging`, `visual_inspector`, `log_path`, `crash_dir`.
- Controls: `kbport`, `padlayout`, `kblayout`, `vibration`, `bind` list, `key` rebinding (waits for a key; Esc cancels).
- First run: `first_run_done`.

**Cheats** (`rows_cheats`): `unlock`, `career_cheats`, `cu_money`, `cu_rank`, `cu_open`, `cu_cars`, `cu_swap`, `cu_kill`, `turbo`, `chickens`, `invincible`, tuning `turbo_scale`, `chicken_reload`, `chicken_force`, `chicken_size`. Prizes from Feats share the same switches; see `feats_dares/README.md`.

**Mods outside the Workshop** (`draw_mod_manager`, `rows_mods`, `mod_manager.cpp`): check nothing is missing from My Mods, then delete.

**Pause menu** (`rows_quick_rail`): `qr_resume`, `qr_scoreboard`, `qr_paint_shop`, `qr_career_save`, `qr_warp_home`/`dealer`/`garage`/`malt`/`troy`/`eve`, `qr_rematch`, `qr_next_round`, `end_event`, `qr_jump_online`, `qr_jump_career`, `qr_jump_hub`, `qr_force_reset`, `qr_full_menu`. Leave-Career question: `save_jump_save`, `save_jump_discard`, `save_jump_cancel`. Force reset must work while the game loop is stuck: it may not depend on the race answering.

**Results** (`draw_results`, `results_screen.*`): up to 128 rows, race or arena columns, Career Eve line, Continue, Restart, scroll. The Career Eve version is answered by the waiting game loop (`game_owned()`).

**Notices**: `rows_error` (`dir`, `browse`, `cancel`, `retry`, `quit`), `draw_lost_seat` (controller unplugged), `draw_confirm`, `draw_status_banner` (downloads, retry), first-launch preparing screen in `overlay_frame`, `draw_fps`, toasts, chat box, voice icons, and the race badge that today reads "Standard (Vanilla)  [GRAV 1.50x] [1-HIT]". The in-world and score panels are the game's own HUD: ask before restyling.

**Old doubles of finished screens**: `draw_seat_screen`, the Home cards, the solo and split-screen lobby and the browser branches of `draw_menu_body`. Online still uses some of them; delete with Multiplayer.

## 6. Delete at the end
`runtime/ui/frontend_draw.cpp/.h` (about 1,940 lines), `ui_art.*` where nothing else uses it, `frontend_draw::Hit*` handling in `overlay_core.cpp`, the text labels and note strings only the old rows used, `cfg.unified_frontend`. Check with `grep -rn "frontend_draw" runtime src tests CMakeLists.txt`: must be empty. Tests tied to the old look: `frontend_menu`, `UIMenuEngine`, `UIMenuCrashExperiment`, `ui_hub_zero_cli`, `ui_mode_huds`. Move what still matters, never weaken a check to pass.

## 7. Order and method
Shared parts into `page_kit`, Multiplayer, Career tab, Settings with Controls, Cheats, rest of Mods, pause menu, results, notices, then section 6.
For each screen: list its rows and exits; make a mock-up in `docs/mockups/<feature>/current/` with real game pictures and a "Nothing lost" table; get the owner's yes in their own words; `git mv` to `to-build/`; build; test; delete the old path; update `docs/mockups/README.md`. Mock-ups are one self-contained page opened by double-click; copy tokens and motion from `workshop/to-build/index.html`.
The owner likes: big real game pictures, everything on one page, controller first, motion that feels alive, settings that adapt to the race. The owner dislikes: anything "half baked", squashed text, screens without a clear order, being asked too often, and long technical reports.

## 8. Working here
- Several sessions share this folder and `build/`. Check `pgrep -x ninja` before building; a build that stops with a missing `.o` was hit by another session's build: run it again. Commit only your own hunks, only when the owner asks. No stash, reset or branch switch.
- Test through the game MCP (`game_launch`, `game_ui`, `game_click`, `game_pad`, `game_screenshot`) with your own `game` name. `game_ui` coordinates are for a 1280x720 screen whatever the window size. Virtual controller 1 is shown as "Keyboard"; `controllers: 2` plus pads 1 and 2 gives two players.
- Copying a new build over a running copy makes macOS kill it: remove the old copy first.
- Check 4:3, 16:10, 16:9 and 21:9 (a window wider than the Mac's screen is shrunk: use 1500x640), text size at maximum, high contrast, mouse only, controller only.
- Look and feel is for the owner to approve: report it as "Awaiting Human Visual/Feel Sign-Off".

## 9. Checked, not checked
Checked 2026-12-24 on macOS: every Quick Race setting by mouse; race setup and start by controller alone; rows change with the mode (race, Battle, Gauntlet, Soccer, Derby, Tips, Fiesta Roulette, Chain Gang); changed rules act in the race; 64-car solo and 128-car split-screen start and quit to Home; join cards; four screen shapes; Garage and Workshop open; all 14 films decode like the reference.
Not checked: Windows; a physical controller; text size and high contrast on the new pages; four real players; saved custom modes loading again.
Seen, not looked into: Paint Shop opened right after Career starts showed a black room with no car (reported by another session); a one-lap AI-driven race listed the player 1st at 0:53.19 above a 0:34.90 finish; Capture the Flag has wording but none of the 14 tracks lists it.
Research: gran-turismo.com/us/gt7/manual/worldcircuit/08, uxdesign.cc/forza-motorsport-7-is-running-on-fumes-a-ux-review-4a4e87f63778, create.roblox.com/docs/production/publishing/console-guidelines, devdocs.xbox.com/gaming/accessibility/xbox-accessibility-guidelines/112 and /113.

## 10. Last notes from the chat that wrote this (it is closed; nobody else is coordinating)
The chat finishing the UI now also owns the final build, the last checks and the release.

**Owner's decisions**
- Release on hold until section 0a is met. The owner asked for one executable all chats run, one fully checked final version, then a GitHub release for Windows x64 and macOS arm64.
- In-Career screens: the owner told the UI chat on 2026-12-24 that every retail screen is replaced "except in career". That answers the open question in section 0; it also wants the retail main menu gone for good and AI difficulty present and working everywhere. The words in that chat win over this file.
- Race settings show only what the chosen race has. The 14 original tracks use their retail films; NASCAR films were dropped ("deprioritise then!"). Cooking the films gained nothing: decoding costs under 1 ms a frame off the UI thread.
- The hero is the live 3D car at full detail, turned by right stick or mouse drag. A first Quick Race with no visible track, mode or opponents choice was rejected as "half baked": keep all setup on the page.
- Missing ground at Home, Ashland and Hampton was put last by the owner. Not fixed.

**Known faults not fixed**
- `src/match_rules.h` `step_kills` (and probably `step_time`, `step_flags`, which share `step_value`): left from the usual value wraps to the top. Four presses left from the usual 5 kills gave "Kills to win: 849". Left from the usual should give 4.
- Results listed the player 1st with 0:53.19 above 0:34.90 after a one-lap, 32-car No-Rules Race at Dundas driven by AI. Cause unknown; may be how that test drove.
- Workshop "Can't reach the Workshop" page showed two "Try again" controls: the button and a tile under it.
- Whole-body colour change can hitch 50 to 80 ms (Paint Shop merge chat).

**Not tested by the writer**: right-stick or drag turning of the 3D car on Quick Race, Bus, Hearse, Trailer, Phantom and player designs on that car, player 2's name on the join card, saved custom modes loading. The Battle with changed rules was never played to its end; the one-lap race did reach results and returned to the menu.

**State of the folder, 2026-12-24 about 10:00**: `main` = `origin/main` = `4f8124d`. Uncommitted and the writer's: this file and the removal of 24 numbered copies. Uncommitted and not the writer's: `CMakeLists.txt` (rule that skips `name 2.cpp`), `cmake/NetplayVoice.cmake`, `dares_page.cpp`, `play_ui.cpp`, `main.cpp`, `plume_device.*`, SDL3 platform, `vk_compat.h`, `macos_vulkan.*` removal, macOS packaging. The copies and that CMake rule must both be committed before GitHub builds a release: its glob would otherwise compile the copies. Check for new copies before the final build: `git ls-files -co --exclude-standard | grep -E ' [0-9]+(\.|$)'`.

**Other chats**
- NASCAR cars `local_dabc8a18-4213-421b-afa7-a95aee32d1d2`: READY, nothing uncommitted. Reports the `eod-mods` Workshop live with five car packs at version 2, 128 cars raced on this Mac, version 1 updating itself to 2.
- Paint Shop merge `local_05e47c55-fa4d-4f82-af5d-33069c9d092a`: READY, nothing uncommitted. Offers to replay its bumper and draft steps by mouse and controller on the final build: take this up before publishing. Its hand tests predate the Paint Shop restyle and used only the Rocket.
- Vinyl lag `local_17b830ba-fca7-4c3b-add9-aec4c9e22cc5`: said its `runtime/ui` work is on main; `paint_place::View::frame` in `runtime/ui/paint_place_view.cpp` uses `page_kit`, so changes to `page_kit` affect it. No READY.
- NASCAR tracks `local_04225802-e911-401b-a791-3df2f2d63df3` and Feats and dares `local_aa925194-77c8-4387-b379-435d9a0c7419`: no READY.
- Messages are often reported "not delivered" although some were read. Check with the session tools; if a chat stays quiet, ask the owner to type to it.

- NASCAR tracks, later message (its report, not checked by the writer; still no READY): `catsandsoup/eod-mods` is live with 32 tracks and 5 car packs. The Workshop service starts with the game (`workshop::service().start()` in `runtime/main.cpp`, skipped with `EOD_NETPLAY_NO_INTERNET`). Fixed in `src/workshop_service.cpp`: resuming short or damaged files, servers that cannot resume, failed pictures never retried, queue lost when the game is killed, hand-installed mods never updating. Page code unchanged. So the `main.cpp` edit is at least partly its work.

**Final build and tests**
- Order: everyone READY, commit and push with the owner's yes, one build in `build/`, full ctest, section 0a checks, paint replay, Windows under Wine, publish.
- Failures reported by others at 07:55: SymbolsDB wants `docs/INDEX.md`, VulkanGS* byte differences, PlumeScene "Shared Plume scene draw failed", HUD tests not linking (`battle_driver_is_free_cam`), HUD and LOD tests not built. Older: `phase4a_display_vsync` (1) and `phase4b_culling_lod_fov` (4) also fail on `df12996`, before the Workshop UI. The five menu tests passed on 2026-12-24.

**Release**
- `.github/workflows/release.yml` ("Release builds") starts only by hand from the Actions tab, builds what is on GitHub, not this folder, and publishes by itself at the end. Its last run, 2026-12-15, succeeded after five failures. It needs the `EOD_DECOMP_TOKEN` secret.
- It makes `eod-win64.zip`, `eod-macos-arm64.dmg`, a Linux archive and `SHA256SUMS`. The owner asked for Windows and Mac only: ask about the Linux one.
- The tag picks the notes: `*-preview` uses `dist/prerelease-preview.md`; other `v*` becomes the latest full release with `dist/release-v1.0.md`; `v1.1.1*` uses its own; anything else is a development prerelease. The notes need rewriting for this version, and the version number is the owner's choice. Newest release online: `1.1.2_Review_Release`, 2026-12-18.
- `tools/publish_release.sh` is the local way: clean tree, HEAD equal to `origin/main`, `gh` signed in. `gh` is not signed in on this Mac; `git push` works. The owner signs in themself. It also packs a Creation Kit, and the Windows archive must be supplied.
- No retail disc files in any package. Nobody has reported running this version on a real Windows PC.

**Test technique**
- `build/eod --agent TOOL [JSON]` runs the game MCP tools from a shell. Use your own `game` name and stop it when done; others' test games may be running, so one at a time.
- `game_ui` lists ids and rectangles to click. A mouse resting on a tile takes focus: move it to an empty spot before keyboard or controller checks. A long list needs wheel steps before an item exists in `game_ui`.
- One-lap No-Rules Race with 32 cars reaches results in about a minute. Turn arrows by clicking near the tile's right edge.
- The writer's scratch scripts are deleted.
