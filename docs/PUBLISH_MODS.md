# Publishing mods (agent-only)
Every player's game reads `https://github.com/catsandsoup/eod-mods` (public) and updates by itself. A mod change that is not published there reaches nobody. Owner rule, 2026-12-24: whoever changes a published track, car or other mod also uploads the update, in the same task, without being asked again.

Applies when: a converter changes (`src/cooker/nascar_track.cpp`, `nascar_car.cpp`, `retail_writer.cpp`), a package's contents, title, description or preview change, or the owner asks for a new mod online. Does not apply to unfinished or untested work: finish and test first. Ask the owner before removing a mod or publishing one of a new kind.

## Steps
1. Raise the version, or installed copies never update: tracks and cars each have an `m.version` in `tools/native_kit/eod_kit_cli.cpp`.
2. Convert: `build/tools/native_kit/eod_kit_cli nascar-tracks <nascar_disc> <retail_disc> <out>` (`nascar-cars` for cars). Test the changed mods in `build/eod` with the game MCP: `track_check`, then a race.
3. Clone `eod-mods` into the scratch folder (never inside this repository), `git pull` first.
4. New mod only: `art/<mod id>/hero.jpg` (1920x1080, taken in the game, no race display, no text) and `tile.jpg` (640x360). The id is in the package's `mod.json`. Picture recipe: `game_launch` with 31 AI, `game_command` `{"cmd":"sim","op":"pause"}`, `race.cars`, `freecam` near cars ahead of the player (cars behind the player's own camera are not drawn), `{"cmd":"screenshot","path":...}`. The free camera hides the race display. NASCAR tracks: owner wants the disc's USA map and star in both pictures; `tile.jpg` is the package's `preview.png`, `hero.jpg` has the map at the upper right (x 1290, y 150, 580 wide). Tiles cover the lower part of the hero and the title covers its left.
5. `build/tools/native_kit/eod_kit_cli workshop <eod-mods> <yyyy-mm-dd> "<what changed, one plain sentence for players>" <files.eodmod>`. It refuses a missing picture, a missing note, and changed contents under an old version number. Pass only the mods that changed.
6. New mod only: add its id to a collection and shelf in `catalog.json`.
7. Commit and `git push`. The repository's `Publish` action checks every sha256 and uploads new files to the `files` release; the push itself updates the list and pictures.
8. Verify, never assume: the action is green; `curl -sL https://catsandsoup.github.io/eod-mods/catalog.json` shows the new version (up to 10 minutes behind); the release file downloads with the listed sha256; a `build/eod` with the old version installed updates by itself.

## Invariants
- The page shows two lines of a mod's description (about 90 letters): put the town and state first.
- Other sessions publish here too: `git pull --rebase` right before `git push`; never touch their entries.
- To test bad connections use `EOD_WORKSHOP_URL=http://127.0.0.1:<port>/.../catalog.json` with a local server whose `mirrors` fail; last run 2026-12-24 passed: 404, short file, damaged file, no resume support, drop every 900 KB, 30 s freeze, 300 ms lag with 4 queued, game killed mid-queue, delete/reinstall x3 byte-identical.
- Order matters to players for a few minutes: the list can be live before the release upload ends. The game then uses the next address in `mirrors` (GitHub Pages, then raw), so keep the files in the repository too.
- Never replace a published file; publish a higher version. To pull a bad one, set `"withdrawn": true` on that version.
- GitHub Pages: 1 GB site, 100 GB a month (soft). Release downloads carry the load. When `files/` passes about 700 MB, delete old versions from `files/` and set them withdrawn; keep them in the release.
- Never paid (owner-set 2026-12-24): 100% free, always. No paid plan, no card, no trial, no metered service, no Git LFS (it is metered); standard GitHub-hosted runners in the public repository only. Never upgrade the Oracle account from Always Free. If a free limit is reached, stop and tell the owner. Oracle runs only the lobby relay (`EOD_RELAY_ENDPOINT` in `CMakeLists.txt`), never mod files.
- Client: `src/workshop_service.cpp` (`kCatalogs`, `fetch_package`). Lobby guests take the host's exact package from here first, else from the host (`GuestModStreamer::poll_fetch`).
