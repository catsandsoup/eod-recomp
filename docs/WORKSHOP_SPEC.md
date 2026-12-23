# Workshop + lobby mod sharing spec (agent-only)
Written 2026-12-23 against the working tree (HEAD b3d2235 + dirty). STATUS 2026-12-23: Workshop page, catalogue, downloader and auto-update BUILT and driven by virtual pad in `build/eod` on macOS against a local throttled HTTP server with 42 mock entries; look/feel "Awaiting Human Visual/Feel Sign-Off". Windows: syntax-checked with mingw only, never run. HOSTED since 2026-12-24: public repo `catsandsoup/eod-mods` (GitHub Pages + raw for the list and pictures; release `files`, Pages, raw for packages). How to publish: `docs/PUBLISH_MODS.md`.

Built: `src/workshop_service.*` (network, state, updates), `runtime/ui/workshop_ui.*` (page), `runtime/ui/crisp.*` (exact-size text, pictures, shadows; use it for new screens), `frontend::Page` in `runtime/ui/frontend.h`. Override the URL with `EOD_WORKSHOP_URL` (https, or http on 127.0.0.1).
Seen working: install, progress, race when ready -> race -> hub, stop dialog, turn off/on, remove one/several, older version (kept), auto-update 2->3, install all 32, resume after quit and after a dropped connection, damaged file refused then retried, offline with and without cache, Advanced and back, keyboard labels, 16:9/16:10/21:9/4:3, 150% text.
Not built: car "Drive it", paint "Put it on my car", own designs in My Mods, recently deleted, streamer features, hero-shot capture, "Get more tracks" entries. Lobby guests take a published package from the mod host and fall back to the lobby host (tested with two copies on one Mac). Delete this file once built and the code carries it.

## 0. Owner decisions (locked)
- Mod files are hosted on GitHub. No database (no Supabase). Oracle keeps the lobby relay.
- Short-term scope, two proofs: (A) mods used in a lobby reach everyone in it and are saved to their device; (B) players download mods from an in-game Workshop.
- Uploading is out of scope for now, except possibly car skins/vinyls.
- Mod updates install automatically.
- Everything works by controller alone. No CLI, scripts, browser, player account, or manual file handling.
- NASCAR content goes online only after the tracks work 100% natively in every mode that suits them (`docs/NASCAR_TRACK_MODS_SPEC.md`). Until then use owner-made sample mods.
- Owner is the only mod author. Content: tracks, cars, texture packs, paint designs/vinyls.
Out of scope: comments, ratings, player accounts, player mod uploads, World Editor Publish button (later).
Proposed, not yet confirmed: Oracle as mirror; separate public repo for mods; any-player suggestions (section 5).

## 1. What exists (code read, not run, for this spec)
| Piece | Where | State |
|---|---|---|
| `.eodmod` package, manifest, per-file sha256, preview.png, versions, depends | `runtime/mods/mod_types.h`, `mod_package.h` | reuse |
| Library install/uninstall/enable/order, version lock/gc | `runtime/mods/mod_library.h` | reuse |
| Background jobs, retry/backoff, persisted queue | `runtime/mods/mod_worker.h` | extend with a Download job |
| MODS tab: INSTALLED, DOWNLOADS, SHARED WITH ME, MY MODS; Y = filter; details pane; confirm dialog opening on Keep | `runtime/ui/mod_manager.{h,cpp}` | extend with a WORKSHOP section |
| HTTPS client (libcurl on Mac, WinHTTP on Windows) | `src/paint_gallery_client.cpp` `request()` | extract to a shared module |
| Lobby streaming: manifest, windowed chunks, progress, stall, skip, keep-both save | `src/netplay_mod_stream.*`, `src/netplay_session.cpp` | sends the custom map, `mods/cars/*.car` and preset only |
| Lobby paint: each player's baked paint reaches the room | `src/netplay_livery.h` | reuse; session display, not a saved design |
| Lobby design offers: `.eodlivery` package, verified then cached | `src/netplay_design_offer.h` | reuse for sharing skins |
| Public paint gallery service, moderation queue | `tools/native_gallery/` | not deployed; needs an HTTPS host |

Gaps that must be closed:
1. `ModPackage` is a wire kind, but the host never offers one, and the guest check in `validate_asset_bytes` returns true without inspecting it.
2. A received package would be saved to `mods/packages/`, never installed into `Library`.
3. The HTTPS client refuses redirects (GitHub release downloads redirect once), buffers the whole body in RAM (`kMaxPackage` 256 MB), and has a 90 s total timeout on Mac.
4. Online, only packages passing `adds_only_tracks()` stay mounted (`remount_locked`). Added cars and texture packs would be saved but not usable in that lobby.
5. Lobby caps: 16 MB via relay, 64 MB direct; 16 assets per session; cars capped at 8.
6. The paint library holds `.eodlivery` designs; `mods::Kind` has no vinyl-pack kind. Read `src/vinyl_library.h` and choose the vinyl container before building that category. It has a built-in collection plus an importer for vinyls from the player's own NFS Carbon install. Ask the owner before hosting imported artwork.

## 2. Hosting
- Separate public repo (proposed name `eod-mods`; ask the owner before creating it). Game code never lives there.
- Package = release asset `<mod_id>-v<version>-<sha8>.eodmod`. Immutable: a change is a new version and a new file.
- GitHub limits: < 2 GiB per asset, 1000 assets per release, no stated cap on release size or bandwidth (docs.github.com, About releases). Larger mods are split into parts listed in the catalog.
- `catalog.json` is a file in the repo, so a commit replaces it atomically. Fetch over plain HTTPS; do not use the GitHub REST API from the game (low unauthenticated rate limit).
- Preview images: small file for tiles, larger one for details, named by sha256.
- Mirrors: the catalog holds an ordered `mirrors` list. If one fails, try the next. Oracle can be added without a game update.
- The catalog base URL list is compiled into the game. Verify the raw-file host's throttling behaviour before relying on it; keep the last good catalog on disk either way.

### Catalog schema 1
As parsed by `src/workshop_service.cpp`: `schema:1, mirrors[], mods[], collections[], shelves[]`.
mod = `id (32 hex), kind, title, author, summary, updated, depends[], hero{file,sha256}, tile{file,sha256}, versions[{version,date,note,file,sha256,size,game_min,withdrawn}]`. collection = `id, title, tile (tile label, may hold \n), summary, hero, mods[]`. shelf = `title, note, collection, mods[]`. One file per version; no parts.
Rules: cap catalog at 4 MB; reject unknown schema, bad ids, unsafe paths, or missing hashes per entry (skip that entry, keep the rest). `kind` uses `mod.json` spelling. The package's own manifest must match id, version and kind or the install fails.

## 3. Modules (C++20)
- `runtime/net/https_download.{h,cpp}`: `fetch_small(url, limit)` and `download_file(url, dest_part, expected_size, expected_sha256, progress, cancel)`. Streams to `<name>.part`, resumes with Range (restart if the server ignores it), hashes the finished file, then renames. HTTPS only, at most 3 redirects, no credentials ever sent. Timeout on stall (30 s without data), not on total time. Checks free disk first. `paint_gallery_client` moves onto it; its authenticated calls keep redirects disabled.
- `runtime/mods/workshop.{h,cpp}`: catalog load/cache/search/sort, preview cache, install state (Not installed / Installed / Update / Needs newer game), collections, update planner. No UI types.
- `Worker` gains a Download job: download -> verify -> `Library::install` -> refresh mounts/catalog -> delete the temp file. Key by id+version so repeated presses do nothing.
- `ModManager` sections become Workshop and MyMods (section 4.2). Remember tombstones: an uninstalled mod is never re-added by auto-update or a collection update.
- Threading: no network, hashing or disk on the UI or game thread. During a race, pause downloads and hashing.

## 4. Workshop UX (researched 2026-12-23; mock-up signed off by owner: 2026-12-23)
Reference: high-fidelity mock-up `docs/mockups/workshop/to-build/index.html` (guide: `docs/mockups/workshop/README.md`). It defines flow, wording, layout and motion; where it and 4.3-4.6 differ, the mock-up wins and this file gets fixed. Mod data, sizes of non-track items and lobby players in it are examples.

### 4.1 Evidence -> decision
Strength: G = published guidance, C = player complaint threads (small samples, show a real failure, not how common it is).
| Evidence | Decision |
|---|---|
| C Wreckfest: servers don't say which mods they need; players subscribe, match load order and restart (steamcommunity 228380/1696043263496957331) | Lobby row states the need and size; the game fetches, orders and mounts. No restart, no load order shown |
| C Garry's Mod hosting guides: long join downloads make players give up | Show size before joining; download from GitHub first; send only this event's mods; lobby stays usable |
| C MJOLNIR Halo mod: host sees who is downloading and may start without them | Host options in 4.5 |
| G/C Minecraft: accept/decline prompt before a server pack | One decision, made by the Join button itself |
| C Warcraft III: a lost lobby loses the partial map | Partial download kept; finishes in the background |
| C Hot Wheels Unleashed: a track met online can't be found later | Always saved; shown in My Mods |
| C Forza: scroll hundreds of designs to find one that fits the current car | Paint shelf shows designs for the selected car first |
| C Baldur's Gate 3: paging jumps to random pages | Focus and scroll are stored state, never recomputed after a refresh |
| C Fallout 4: can't tell what is owned, installed or a mod | One fixed set of state words (4.4) |
| C SnowRunner: sign-in failures block the browser | No account, no sign-in |
| C Farming Simulator 25: downloads sit at 0%; older guides require a restart | Stall reason after 10 s, automatic retry, no restart |
| C Halo Infinite: X to equip instead of A | A always does the main action |
| G mod.io Template UI: gamepad first, tile state, progress %, free space | Same |
| G Xbox XAG 101: text >= 26 px at 1080p | Already enforced by `tp()` / `kMinTextPx` |
| G XAG 112: predictable focus; no wrap in grids; wrap in single lists; more than one way to find content; B always goes back | Rules in 4.6 |
| G XAG 113/114: focus always visible and moved into dialogs; nothing changes context unasked | Rules in 4.6 |
| G Microsoft TV guidance: about 6 presses edge to edge; keep essentials inside a 5% safe area; phone-like density | 6 tiles per row; one hero panel |
Not verified: no hands-on play of these games; mod.io and Halo UGC screens read about, not used. Sofa readability is unproven until a human tries it.

### 4.2 Problems in today's Mods tab (`frontend_draw.cpp` `draw_mod_manager`, `mod_manager.cpp`)
- Four sections (INSTALLED, DOWNLOADS, SHARED WITH ME, MY MODS) split one idea. A lobby track is in a different place from an installed one.
- Y steps through 7 filters forward only: up to 6 presses, 7 to undo a miss.
- 62-unit list rows give small pictures; details need reading left then right.
- "MY MODS" currently means mods the player authored, which most players will read as "mods I have".
- Load order, conflicts, file counts and versions compete with the main action.
Replace with one full-screen Workshop whose tabs are Discover, Tracks, Cars, Paint, Textures, My Mods. My Mods holds everything on this device, including from lobbies, tagged "From <host>". Downloads become a state on the tile plus one top-bar counter. Load order, conflicts and import/export move to an Advanced entry in My Mods. The authored-mods list goes to the World Editor work.

### 4.3 Screens
1. Discover: hero panel for the focused item (large picture, name, one-line summary, state, main button) above horizontal shelves: New this week, Paint for the selected car, Cars, a themed track shelf, Textures. Five across; the first shelf ends in a collection tile ("All 32 NASCAR tracks"). Up/down = category, left/right = item. Rationale: categories are visible instead of hidden behind a button, and details need no extra press.
2. Category tabs: 5-column grid under the same hero; LB/RB changes tab; Y cycles sort (Newest, Name, Size). No search in version 1 (catalogue under 100). Add it past that size.
3. Details (X): same main action first, then Stop download / Turn off / Remove / Close. Remove asks, focus on Keep it.
4. My Mods: same grid and same buttons.
Same content is also reachable where players already are: last tile of the track browser ("Get more tracks") and car browser ("Get more cars"), and in the Paint Shop library ("Get more designs"), each opening its category and returning to the exact place.

### 4.4 Main button and state words
| State | Tile text | A |
|---|---|---|
| Not installed | "6 MB" | INSTALL (6 MB), starts at once; 500 MB or more asks first |
| Downloading | "Downloading 43%" | Track: RACE WHEN READY toggles (then "Racing when ready"). Others: none, prompt hidden. Stopping is in Details |
| Installed | "Installed" | RACE NOW / DRIVE IT / PUT IT ON MY CAR / (texture: none, shows "Installed and on") |
| Off | "Turned off" | TURN ON |
| Failed | "Didn't install" | TRY AGAIN |
| Needs newer game | "Needs game 1.3" | none; reason shown in the hero |
RACE NOW starts at once with the last car, mode and rules (couch rule: fewest presses to racing); if any of those does not fit the track, open race setup instead. "Set up a race" is in Details. RACE WHEN READY auto-starts only if the player is still on that item with no dialog open; otherwise a toast says it is ready. Included in the signed-off mock-up. No other state words are allowed anywhere.
Install All: dialog with count and total size, skips owned items, one failure never stops the rest.

### 4.5 Lobby
- Browser row: name, track, mode, players, and "Ready to join" or "Needs Bristol, 6 MB". The prompt reads "Join and download 6 MB"; pressing it is the consent. Joining by code or invite, where no row exists, shows one dialog with the same facts.
- Guest: enters the lobby immediately; progress bar there; can change car, chat and look around. Finished: "Ready. Waiting for the host to start." and "Bristol is saved in My Mods".
- B asks "Leave Sam's Room?", focus on Stay. The download continues either way.
- Host: roster shows each player's state. Options in order: START WHEN EVERYONE IS READY (default, starts itself), START WITHOUT 2 PLAYERS, CHANGE TRACK. Count, not names, so it works at 128. Left-behind players keep downloading and join the next race.
- Host changing track: old download continues in the background, new one takes priority.
- Split-screen: one download per machine; player 1's controller answers.

### 4.6 Input and focus rules
| Action | Xbox / PlayStation | Keyboard |
|---|---|---|
| Move | D-pad or left stick, repeat 350 ms then 100 ms (existing `Repeater`) | Arrows |
| Main action / back / details / sort | A Cross, B Circle, X Square, Y Triangle | Enter, Esc, existing bindings |
| Workshop tabs | LB RB / L1 R1 | Q E |

The Workshop is a full-screen place like the Paint Shop, so the hub's top tabs are not on screen and LB/RB belongs to the Workshop's own tabs, the same as in the Paint Shop. If it is ever built inside a hub tab instead, its tabs must move to LT/RT.

- Every screen opens with something focused. Focus never rests on hidden or removed items: after a removal go to the next item, else the previous.
- Shelves and grids stop at edges; dialogs and single lists wrap. Moving down to a shorter shelf clamps to its last item.
- Back restores shelf, item, scroll, sort. A catalogue refresh or finished download never moves focus.
- Dialogs open on the safe choice when the other loses something.
- A held main, back, details or sort button acts once; only movement repeats.
- Nothing needs a hold, double press, stick-only move, hover or time limit. Everything works with D-pad, A and B alone, so X-only actions also exist elsewhere: add Details as the hero's second stop if the owner's test shows X is missed.
- Prompts follow the last-used device and the player's remapping (`g_pad`). Unplugging a controller keeps focus.
- Toasts report results only, never carry a needed action, and the same fact stays visible on the tile.
- State = word + colour. Destructive text is red and says what it removes.
- Text size setting up to its maximum: 5 columns drop to 4, then 3; no clipping, no sideways scrolling.
- Move, select, back and error sounds reuse `frontend::Sound`. Animation <= 160 ms and never delays input.

### 4.7 Messages (exact)
| State | Text |
|---|---|
| Offline, cached list | "You're offline. Showing the last list. Installed mods still work." |
| Offline, no list | "Can't reach the Workshop. Check your internet, then press A to try again." |
| Stalled 10 s | "Download paused. Trying again in 8 seconds." |
| Disk full | "Not enough space. This needs 1.2 GB and you have 800 MB." |
| Bad file | "The download was damaged, so it wasn't installed. Press A to try again." |
| Updated | "Updated: <name>" |

### 4.8 Look
Match the Paint Shop (`docs/PAINT_SHOP_PIXEL_CONFORMANCE.md`), values at 1080p: canvas #0D0F12, panels #192029 radius 8-10, line #38414F, text #F5F7FA, secondary #A9B1BD, accent #FFAB47 to #F28F24, installed #8FE39A, danger #FF9C8E. Display font for titles, tabs and shelf names only; body font for everything read as a sentence. Minimum text 26.
- TV-safe: all text and focusable items stay 96 from the sides and 54 from top and bottom; pictures and shading run to the edge. (Microsoft TV guidance: 48/27 effective px, doubled at 1080p. The Xbox developer docs give a 1720x1000 title-safe area, slightly looser top and bottom; use the stricter pair.)
- One header line: title, then tabs, then the download counter. No bars, boxes or lines behind it, no tagline. Prompts sit on the picture with no bar.
- No label anywhere saying which input device is in use. The prompts themselves switch glyphs with the last-used device. Applies to the whole game (owner, 2026-12-23).
- Focus = 4 px accent ring + warm fill + 1.03 scale: three cues, not colour alone.
- Art is the item itself: tracks use an in-game race shot, falling back to the package `preview.png`; cars and paint use a garage or race render. Never stock or generated art. Capture shots with the race display hidden. NASCAR previews are 683x384 and look soft as a hero, so every track needs a hero shot (4.13).
- Shade under text so it stays readable over any picture.

### 4.9 Motion
Input is always accepted immediately; every animation can be interrupted by the next press. Reduced motion: all rows below become instant.
| Trigger | Motion | Time |
|---|---|---|
| Move focus | Ring glides to the new tile, tile grows 3% | 100 ms / 140 ms |
| Edge of a list | Ring nudges 9 px and returns, low tone | 140 ms |
| Focus settles on an item | Hero text swaps after an 80 ms rest so fast scrolling does not flicker; text slides 14 px | 160-200 ms |
| Hero picture | Crossfade, then a very slow 5% push in | 220 ms, 14 s |
| Change shelf / tab | Rows slide to the new shelf / tiles rise 18 px, 22 ms apart, accent underline slides | 200 ms / 160 ms |
| Press the main button | Button dips to 96.5% | 80 ms |
| Downloading | Main button, tile edge and top counter fill together | live |
| Installed | Checkered flag wipes across the tile once, two rising notes, toast | 520 ms |
| Start a race | Track picture fills the screen and settles from 1.12 to 1.0 while loading | 900 ms, never longer than the load |
| Dialog | Fade, 0.98 to 1.0 | 140 ms |
Only installing and starting a race get a flourish. Only the hero push loops.

### 4.10 Streamers
- Garage Code hidden by default everywhere; Y shows it, and it hides again on leaving the screen. Copying it works while hidden.
- No pop-up ever covers a race: during a race, downloads, updates and shares are silent and are summed up in one toast back in the menu.
- START WHEN EVERYONE IS READY lets the host talk to viewers instead of watching the roster. Late joiners never block a start.
- Nothing on these screens shows file paths, internet addresses or account names.
- Menu sounds follow the menu volume, so a stream is never surprised by them.

### 4.11 Names
Show only the name a player sees in the game. File names, folder names and ids never reach the UI, search, sort, lobby rows, toasts or details.
- Retail tracks: Eve display name (`docs/RETAIL_EVENTS.md`): AFTON = Woodly (game spelling, not "Woodley"), BEMIDJI = Hampton, SPRING_1 = Ashland, HOMEBASE = Home. `session_start.cpp` `kTrackAliases` still uses Springfield and Bemidji as canonical names: check what the player sees on every track list before reusing it.
- NASCAR tracks: `mod.json` `title` without " (NASCAR)", e.g. Bemidji = Kingsfield Raceway, Cedar = Crystal Lake Raceway, Shakopee = Elk River Raceway, Charlotte = Lowe's Motor Speedway, Sears_Point = Infineon Raceway. Kind and tag carry "NASCAR".
- Fall back to a cleaned file name only if no name exists, and log it. Publishing refuses a mod whose title equals its file stem.
- Two items may not show the same name; add the place or series to the newer one.

### 4.12 Everything a player can do, on a controller
D-pad, A and B alone can reach every row; X and Y are shortcuts. No row needs a mouse, a hold, a double press or a real keyboard.
| Thing | Create | View | Change | Remove |
|---|---|---|---|---|
| Workshop mod | Install; Install All | Hero, Details | Turn on/off, choose a version | Remove; Manage > Select several |
| Own design | Paint Shop; Make a copy | My Mods | Edit, Rename, Share with this lobby, bring back a version | Delete to Recently deleted (30 days) |
| Lobby item | Saved by joining | My Mods, "From <host>" | as Workshop mod | as Workshop mod |
| Download | A on the item | Tile, top counter | none | Stop download |
| Published mod (owner only, later) | Publish | Its Workshop page | New version, text, hero shot | Take down (installed copies keep working) |
- My Mods: Y = Manage: space used, Select several, Recently deleted, Advanced. While selecting: A ticks, X removes the ticked, B ends.
- Turned-off mods keep their space; Remove says how much it frees.
- Text entry: on-screen keyboard; A types, X deletes, Y space, B cancels, Done saves. A real keyboard also types straight in. Empty names are refused, 24 characters at most, profanity rules only where others can see it.
- No save cap below what the disk allows: Forza players hit "too many saves", and deleting did not always clear it. Freed space must be usable at once.
- Details has every action, so X on an item is the one place to learn. Since X must stay optional, put Details as the hero's second stop.

### 4.13 Hero shots
Publishing is blocked until a mod has one; there is no "skip". Capture runs in `eod` itself, by controller.
- Free camera, race display hidden, paused or live. Guides show where the title goes (left half must be calm) and which part becomes the tile. X hides them. A takes it, then Use this picture / Take another.
- Checks: at least 3840x2160 rendered, display hidden, no cars under the title, not black or blank, at least 6 cars for a track, whole car visible for cars and paint. Warnings can be overridden, size and display cannot.
- Stored in the package as `hero` (16:9, no words or logos; Steam has the same rule for its library hero) plus a cropped tile made by the game. The catalog serves a 1080p and a 4K copy.
- The 32 NASCAR tracks: the game drives one lap per track and saves 8 candidates from fixed trackside cameras; the owner picks one each on the controller. Do not ship `preview.png` as a hero. Owner, 2026-12-24: track pictures must show the place as the NASCAR disc does. `tile.jpg` = the package's `preview.png` (disc picture with its USA map and star); `hero.jpg` = in-game race shot with that same map and star at the upper right. Claude chose the 32 shots; owner may swap any.

### 4.14 Version history
Details > Version history: newest first, one plain sentence each ("Fixed the pit exit"), the one in use marked. Publishing requires that sentence.
- Mods: picking an older version keeps it and stops updates for that mod only; the tile says "Kept on version 2". Picking the newest turns updates back on.
- Lobbies use the host's exact file (sha256) whatever the player picked. Both files can sit on disk; leaving restores the player's choice.
- Own designs: every save is a version. Bringing one back adds it as the newest, so nothing is lost.
- A withdrawn version is hidden and never offered, except to someone in a lobby already using it.
- Steam keeps history mainly for authors and picks by game version; the player-side picker here is our own design choice, so watch it in the player test.

### 4.15 Information architecture and screen shapes
Two levels only: tab, then item. Details, Manage and Version history are dialogs over the item, so Back never loses the place. One item has one home tab; Discover and My Mods are views of the same items, never copies. Reading order in the hero: what it is, its name, why you want it, its state, one main button.
Layout is computed from the real window size every time it changes, no restart. Height is always 1080 units; width follows the screen shape. Never letterbox.
| Shape | Width in units | Tiles across | Change |
|---|---|---|---|
| 4:3 | 1440 | 3 | Download counter drops below the header; tabs tighten |
| 16:10 handheld | 1728 to 1810 | 4 | as 4:3 below 1800 |
| 16:9 | 1920 | 5 | Reference layout |
| 21:9 | 2520 | 6 to 7 | Hero picture widens; text stays left |
| 32:9 | 3840 | 8 (cap) | same |
Tiles stay about 320 to 420 units wide: more tiles, never giant ones. Changing shape keeps the same item focused. Dialogs stay 1000 wide and centred. Toasts sit bottom right, level with the prompts, where nothing else lives.

### 4.16 Player test (before and after the C++ build)
At least 3 people who haven't seen it, on a sofa with a pad, no help given: (1) get Bristol and race on it, (2) remove a mod, (3) join a room that needs a track, (4) as host, start with one player still downloading, (5) find a paint job for their car. Pass: each task done unaided, no wrong destructive action, and they can say what state a mod is in. Record wrong presses and hesitations; fix the screen, not the player.

## 5. Lobby sharing
Goal: join, wait on a clear progress bar, race. The mod is kept afterwards.
1. The host picks a track or content from an installed mod. The manifest lists each needed package: id, version, sha256, size, title, kind, `in_workshop`. Send only what this event uses, never the whole library.
2. A guest that has the exact sha256 is ready at once.
3. Otherwise the guest downloads by sha256 from the Workshop host.
4. If the Workshop lacks it or can't be reached, the host streams it, subject to the lobby caps.
5. Verify hash, parse and validate the manifest, install into `Library`, mount for the session, report ready. The mod then appears in normal menus and in INSTALLED, marked "From <host>".

Why Workshop first (calculated from constants, not measured): one 32 KB window is in flight per guest (`window_chunks`), so speed is about 32 KB per round trip: near 640 KB/s at 50 ms, or 13 s for an 8 MB track. The real limit is the host's upload: 31 guests need about 248 MB. Via the relay's 512 KB/s room limit the same lobby takes about 8 minutes.

Rules
- Consent and lobby screens: section 4.5. Already installed = no download text, no prompt.
- Received kinds: Track, Car, Skin, Texture. Gameplay and Mode packages apply for the session only and never change local games. Packages are data; nothing in them is executed.
- Version differs from the host's: fetch the host's version for the session. Keep the newer version for local play; `lock()` both until the lobby ends.
- Guests see their own progress; the host sees each player's (existing `lobby_progress_summary`). The host may start without a stalled player (existing skip); that player stays in the lobby and keeps downloading.
- Leave, host quit, disconnect or crash: the download continues or resumes later, half-installed content never visible, return to the online hub.
- Late joiners during a race download while waiting.
- Extend the online mount rule: mount exactly the manifest's packages, on both host and guests, so added cars and textures work and all machines match. Replaces the `adds_only_tracks` special case for online play.
- Texture-only packs are cosmetic: offer them, never block the start on them.
- Wire change bumps the protocol version. Validate every field; cap items, sizes and strings; reject a package whose manifest disagrees with the offer.

Player-to-player sharing: (now) host's content plus every player's paint. (Next, needs owner's answer) any player presses "Share with lobby" on an installed track or car; the host sees "<name> suggests Bristol" and accepts with A; it then follows the steps above.

## 6. Skins and vinyls
Now, no server needed: a player's paint already shows to the room. Add "Save this design" on a player's roster row. If the owner of the design allows sharing, it uses the existing design offer and lands in the Paint Shop library. Default is "Ask me", never silent copying.
Later, public sharing: deploy `eod_gallery_service` on Oracle behind HTTPS (needs a hostname and certificate). Uploads wait in its moderation queue until the owner approves. Ask the owner first: moderation work, abuse reports, and artwork rights become ongoing jobs.

## 7. Automatic updates
Check at launch and on opening the Workshop, at most hourly. Download in the background; swap only in menus, never in a race, lobby or loading screen. The new version is fully verified before the old one is replaced; failure keeps the old one. Off stays off; removed stays removed. Skip mods the player keeps on an older version (4.14). Update only mods that came from the Workshop (record origin), never local or lobby-only files with the same id. Withdraw a bad update by publishing the old content as a higher version. On connections the OS reports as metered, and for updates over 500 MB, ask first.

## 8. Build order (each step ends live in `build/eod`)
1. HTTPS download module, catalog parser, Download job. Sample mods in a test repo.
2. Owner signs off the prototype (4.16 with it), then Workshop, details, My Mods, collections, home tile, "Get more" tiles.
3. Lobby packages: offer, validate, Workshop-first fetch, host fallback, install, session mounts.
4. Automatic updates.
5. "Save this design" in lobbies.
6. NASCAR publish after its own spec passes and the owner says go.
File conflicts: steps 2 and 3 touch `frontend.cpp`, `overlay_core.cpp`, `netplay_session.cpp`, `mod_library.*`, all currently being edited by the NASCAR and Paint Shop sessions. Start after those land.

## 9. Acceptance (record evidence; blank = UNTESTED)
UI rows are driven only by real pad/keyboard/mouse input. Mac and Windows are separate results; a Windows cross-build is not a Windows pass. Rotate track, mode and car count (32/64/128).

| # | Pass | Fail | Mac | Windows |
|---|---|---|---|---|
| W1 | Pad only: hub to installed track in <= 3 A presses, then PLAY NOW starts a race on it | Mouse, keyboard or restart needed | | |
| W2 | Every control in Workshop, details, dialogs and errors is reachable and leavable by pad; B restores place | Focus lost or trapped | | |
| W3 | Tiles show the right picture, name, size and state for 1, 50 and 500 entries at >= 60 FPS | Hitch, wrong or missing art | | |
| W4 | 1 GB+ file downloads, resumes after network loss and after quitting the game; RAM does not grow with file size | Restart from zero, or whole file in RAM | | |
| W5 | Altered file, wrong size, bad manifest, unsafe path, bad catalog entry: nothing installed, clear message | Any part mounted | | |
| W6 | Offline, server error, full disk: section 4.7 message, game stays usable | Freeze, silent failure | | |
| W7 | Installed track, car, texture pack and paint each appear in their normal menus with no restart | Missing until restart | | |
| W8 | Uninstall removes it everywhere; it does not come back | Leftover or reinstalled | | |
| W9 | Collection: one press, correct count and size, survives one failing item | False success | | |
| W10 | Section 4.16 player test passes in the real game | Anyone needs help or removes something by accident | | |
| W11 | D-pad, A and B alone complete install, race, remove and join | Any task needs another button | | |
| L1 | Guest without the track joins, gets it, races, and still has it after quitting and relaunching offline | Not saved | | |
| L2 | Same with the Workshop unreachable (host streams): direct and via relay | Stuck lobby | | |
| L3 | Guest who already has it: no prompt, no download | Re-download | | |
| L4 | Host and guest on different versions race the same content | Desync or mismatch | | |
| L5 | Added car and texture pack from the host show correctly on the guest | Wrong or missing | | |
| L6 | Cancel, leave, host quit, cable pull at 50%: clean return to the hub, resume later | Stuck, or a half mod visible | | |
| L7 | Mac and Windows players in one lobby share mods both ways | One direction fails | | |
| L8 | 2, 8, then 32+ clients; host start works with one stalled player | Lobby blocked | | |
| L9 | Malformed manifests and chunks are rejected without a crash | Crash or file outside `mods/` | | |
| U1 | New version installs itself in menus and shows "Updated" | Prompt needed | | |
| U2 | Update published mid-race or mid-lobby waits until after | Content changes mid-session | | |
| U3 | Disabled stays off, removed stays gone, failed update keeps the old version working | Any violated | | |
| P1 | A guest saves a shared design by pad, only with the designer's consent, and applies it to a matching car | Copied without consent | | |
Look, readability from the sofa, and feel: Awaiting Human Visual/Feel Sign-Off.

| W12 | Every row of 4.12 done with D-pad, A and B only | Any step needs another input | | |
| W13 | All 32 NASCAR tracks and all retail tracks show the in-game name on every screen | Any file name visible | | |
| W14 | Publishing without a hero shot or version note is refused | It goes through | | |
| W15 | Older version kept through an update check, a lobby and a restart, then back to newest | Wrong version anywhere | | |
| W16 | No text or focus outside the TV-safe area at 720p, 1080p, 4K and ultrawide; no device label | Any | | |

## 10. Risks
- A copyright complaint can remove the mods, and repeat complaints can threaten the GitHub account, which also holds the game. Owner accepted this. Mitigation: mirrors list, last good catalog, separate repo (does not protect the account itself).
- Whoever controls the mods repo can push content to every player through auto-update. Two-factor sign-in on the account; packages stay data-only; consider signing the catalog before a wide release.
