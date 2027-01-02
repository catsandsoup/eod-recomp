# Phase 0 Read-Only Audit — EOD v1.4
Baseline: `catsandsoup/eod-recomp` @ `50cdf6e` (`VERSION: 1.3`, 196 `src/decomp/*.cpp` files).
Live Telemetry Source: Supabase project `eod-crash-reports` (`jgeivgrcoygnrozsiqxa`, read-only inspection on 2027-01-02).
Mode: Read-only audit (headless Linux sandbox; zero builds, zero source edits).

---

## 1. Explicit `MISMATCH` Register (Verbatim Spec vs. Disk)

Every citation in the v1.4 specification that differs on disk is logged verbatim below. No silent substitutions were made.

| # | Milestone / Section | Spec Citation | Actual State on Disk |
|---|---|---|---|
| **M-01** | Sec 2.2 (`relay_core.h`) | `50 Mbit/s` & `kMonthlyBytes = 9 TB/mo` | `50 Mbit/s` appears only in comment (`tools/relay/relay_core.h:32`). Actual enforcement constants at `tools/relay/relay_core.h:33-34` are `kServerRate = 5.2e6` (41.6 Mbit/s), `kRoomRate = 4.0e6` (32 Mbit/s), `kMonthlyBytes = 9'000'000'000'000ull`. |
| **M-02** | 1.4.2 (ISO Discovery) | ISO discovery in `runtime/app/disc_import.*` & `runtime/ui/play_ui.cpp` | `runtime/ui/play_ui.cpp` has **0** ISO/disc discovery references. Interactive first-run ISO discovery lives in `runtime/ui/setup_screen.h:1-36`, `runtime/ui/setup_screen.cpp:1-335`, invoked by `run_setup_screen()` in `runtime/main.cpp:485-568`. |
| **M-03** | 1.4.2 (VFS Lazy Fetch) | `LayeredVfs::resolve()` lazily fetches missing `RetailBase` files | `LayeredVfs::resolve()` (`runtime/vfs/layered_vfs.h:56`, `.cpp:188-191`) and `Layer::RetailBase = 0` (`layered_vfs.h:16`) exist, **but** `runtime/iop/fileio.cpp:69` calls `global_vfs().resolve_overlay_only(rel, host)` (layers 4→1) and falls back to `EOD_MOD_DIR` (`:75-80`) and `platform_find_file(g_game_root.c_str(), ...)` (`:82-85`). `RetailBase` is never mounted or queried by `fileio.cpp`. Also stale comments in `layered_vfs.h:1,54,58` & `.cpp:1` still say "4-layer" / `EphemeralPie (3)` while `kLayerCount = 5`. |
| **M-04** | 1.4.2 (App-Data Migration) | macOS `~/Library/Application Support/TDEODRecomp` migration + save preservation | On disk, Windows/Linux app-data paths are **split**: settings/disc/online-profile/diagnostics use `TDEODRecomp` (`runtime/app/windows_settings.h:16`, `runtime/app/online_profile.cpp:49-52`, `src/platform/file_io_win32.cpp:271`), while `native_save::user_data_root()` (`src/native_save.cpp:384-399`, also used by `src/career_saves.cpp:34`) and `Studio::user_data_root()` (`src/paint_studio.cpp:1318-1333`) use `%LOCALAPPDATA%\EveOfDestruction` (Win) and `$XDG_DATA_HOME/eod-recomp` (Linux). Only macOS uses `TDEODRecomp` consistently. |
| **M-05** | 1.4.3 (`career_upgrades.h`) | `src/career_upgrades.h:95-109` | `struct CDBupgr` is lines `87-96` (`:95` is only `CDBGarageSlot cars[4];`), `static_assert`s are `:97-99`, and `struct CDBGarageExtSave` is lines `103-110` (`:109` omits closing `};` at `:110`). |
| **M-06** | 1.4.3 (`MenuRun` symbol) | `MenuRun (0x00270C10, src/decomp_hud_audio_cam.cpp)` | `src/decomp_hud_audio_cam.cpp:909-911` and `src/decomp/ui_layout.cpp:1424-1454` comment it as `MenuRun`, **but `config/symbols.txt:6689` names `00270C10` as `UiRunLayout [I]`**. |
| **M-07** | 1.4.3 (Limit Headers) | `texture.h:6,44`, `model.h:6,35`, `sound.h:52`, `effects.h:82-83,97` | All four headers live under `src/decomp/layout/` (`src/decomp/layout/texture.h`, `model.h`, `sound.h`, `effects.h`). Line numbers match exactly. |
| **M-08** | 1.4.3 (Referee Timers) | `Gauntlet (0x14A170), Derby (0x1440B8), Wrangling timers` | `0x0014A170` (`src/decomp/gauntlet.cpp:1602`) computes random hunter scores `0..100` (not a timer); `0x001440B8` (`src/decomp/arena.cpp:2243`, overridden in `src/derby_referee.cpp:51`) awards/invents survivor kills & places when humans are eliminated (not a timer). Only Wrangling (`WrangleMasterCtor` `0x001597E8`, `src/decomp_asymmetric_events.cpp:1135-1141,2455-2458`) has the difficulty time-limit timer (`60s/45s/30s`). |
| **M-09** | 1.4.3 (Ghosting & `'N'↔'A'`) | Ghosting flag & `'N'↔'A'` AI handoff | No runtime car/phob collision-disable ghosting flag exists yet (only protocol wire fields `respawn_ghost_ms`/`ghost_ms` in `src/netplay_protocol_v3.h:493,544`). No `'N'↔'A'` mode-byte toggle exists on disk (`'N'` in `netplay_relay.cpp:184` is relay "Not found"). Human car type is `0x50` (`'P'`) at `car + 0x1E0` (`src/netplay_car.h:25,29`), remote cars use `netplay_car::g_puppets[]` (`src/netplay_puppet.h:7-12`), and contact physics handoff uses `Peer::hand_over(tick)` (`src/netplay_session.cpp:457-460`). |
| **M-10** | 1.4.1 (Default Triggers) | FR-1.6: Default input mapping to modern analog triggers (RT/LT) | `runtime/core/config.cpp:175` already records `InputDefaults: 2 = written after triggers became the default`. Verify in 1.4.1 that fresh-profile boot (no `eod.ini`) actually binds RT/LT and doesn't regress, and add the primary `"Jump Into Live Chaos"` button at the top of `Tab::Play` (`runtime/ui/play_ui.cpp`), which does not yet exist. |

---

## 2. Root-Cause Findings — Top v1.3 Crashes & macOS SIGABRT

Grounded in live `crash.reports` rows from Supabase (`eod-crash-reports`) + static code inspection:

### 2.1 `eod.exe+0x38e69a0` (`ucrtbase.dll` AV in `home_hub` / `unified_menu` — 10 hits / 5 installs)
- **Telemetry Evidence** (`fp=19200f5068655999`, `436a24bb2da3fc6e`, `c9e9c0c9484e9ff1`):
  - Faulting instruction is inside `ucrtbase.dll!strlen+0x10` (Windows 10/11 UCRT offsets `0x25f10`, `0x2a3e0`, `0xed900`), called directly from `eod.exe+0x38e69a0` ← `0x38f05e3` ← `0x390d757` ← `0x38c7e11`.
  - **Smoking-gun registers** (`fp=19200f5068655999`):
    - `RAX = RDX = RSI = 0x746e656e6f70704f` → little-endian ASCII **`"Opponent"`** (first 8 bytes of SSO `std::string("Opponents")`)
    - `RBP = 0x0f` (15 = MSVC `std::string` SSO `_Myres` capacity!)
    - `R8  = 0x6c69473a756e656d` → little-endian ASCII **`"menu:Gil"`** (first 8 bytes of SSO `std::string("menu:Gilroy")`), `R11 = 0x0b` (length 11 = `strlen("menu:Gilroy")`).
- **Root-Cause Hypothesis (High Confidence)**:
  - A UI code path in `runtime/ui/` (handling menu tiles/screens containing `"Opponents"` and `"menu:Gilroy"`) passes an inline SSO `std::string` object where a `const char*` is expected (e.g., varargs `%s` / `ImGui` text formatting without `.c_str()`), OR dereferences a dangling pointer into a reallocated `std::vector` of menu items whose memory was overwritten by SSO `std::string` bytes, causing `strlen()` to treat the ASCII bytes `"Opponent"` (`0x746e656e6f70704f`) as a memory address.
- **Action in 1.4.1**: Symbolicate `0x38e69a0` against the v1.3 Windows PDB (or `dumpbin`/LLDB on local Windows box), fix the exact `std::string`/dangling-pointer callsite, and add a 100-boot + 50-menu-cycle regression check (AC-01).

### 2.2 `eod.exe+0x1d4db02` (Paint Studio AV — 1 hit / 1 install)
- **Telemetry Evidence** (`fp=aec890ad79219613`, `screen=paint_studio`, AMD RX550):
  - `EXCEPTION_ACCESS_VIOLATION` in `ucrtbase.dll+0x48b5e` (`memcpy`/`memmove`) called from `eod.exe+0x1d4db02` ← `0x1d72190` ← `0x1d7e4bb` ← `0x1c8c1c5` (worker thread via `ucrtbase.dll+0x21bb2`).
  - Registers: `RSI=0x0000029f156d4000` (exact 4 KB page boundary), `RDI=0x0000029f156cb000` (exact 4 KB page boundary), `R8=RBP=R15=0x0c00` (3072-byte row stride), `RCX=0x840`, `RDX=0x9000`, immediately after `[vinyls] import from '' and '': 0 added`.
- **Root-Cause Hypothesis**:
  - Out-of-bounds row-stride buffer copy (`0xC00` = 3072 B/row) during Paint Studio background raster/vinyl/preview image copy (likely source/dest width/height or bpp mismatch when copying a 1024×3 or 768×4 buffer across page boundary).
- **Action in 1.4.1**: Symbolicate `0x1d4db02` against v1.3 PDB; bounds-check source/dest strides and dimensions in `src/paint_studio.cpp` / `src/paint_network_raster.h`.

### 2.3 `eod.exe+0x3e91211` (Startup AV — 1 hit / 1 install)
- **Telemetry Evidence** (`fp=bf811a314683cebe`, `game={}`, Intel i7-4790 + AMD GPU):
  - `EXCEPTION_ACCESS_VIOLATION` at `RIP=0x0000000000000040` (null vtable/struct + `0x40`).
  - Stack: `<unknown>+0x40` ← `dxgi.dll` ← `graphics-hook64.dll` (OBS Game Capture) ← `RTSSVkLayer64.dll` (RivaTuner Statistics Server Vulkan layer) ← `amdvlk64.dll` ← `vulkan-1.dll` ← `eod.exe+0x3e91211`.
  - Log tail stops immediately after `[engine] cooking game files`, during Vulkan instance/device/swapchain init.
- **Root-Cause Hypothesis**:
  - Incompatible third-party implicit Vulkan layers (`RTSSVkLayer64.dll` + OBS `graphics-hook64.dll`) crash inside `dxgi.dll` when EOD initializes Vulkan (`eod.exe+0x3e91211`).
- **Action in 1.4.1**: Verify `0x3e91211` in PDB; ensure Vulkan init sets safe `VkApplicationInfo` / extension guards, catches/logs broken implicit layers or falls back cleanly (e.g., setting `DISABLE_RTSS_LAYER=1` / clean Vulkan-to-D3D11 fallback guard or structured pre-Vulkan crash marker) without crashing on startup.

### 2.4 `tusingle: choose_car(): unhandled selection -1` (`GarageAskRepair` `0x003761E8` — 1 hit / 1 install)
- **Verified on Disk** (`src/decomp/career_pages.cpp:1312-1378`):
  - `decomp_003761E8` calls `v22 = call(f_00375638, 0x3762F0, v38, self);` (`:1362`).
  - When `f_00375638` returns `-1` (cancel / empty / aborted selection), `(uint32_t)v22 >= 0xD` (`:1366`) breaks to `L376304` (`:1370`), which invokes `f_00331DF0` (`Panic`) with `"tusingle: choose_car(): unhandled selection %d"`. (Also note `goto L376314;` at `:1371` would infinite-loop if Panic returned.)
- **Action in 1.4.1**: Handle `v22 < 0` (including `-1`) gracefully as cancel/back (`v26 = 0; break;`) in `decomp_003761E8` and verify with AC-02.

### 2.5 macOS `MVKImagePlane::initSubresources` `SIGABRT` (3 hits / 1 install on v1.2, Apple M2 Pro)
- **Telemetry Evidence** (`fp=4e2fd796c8c3b2e9`, macOS + MoltenVK 1.4.2):
  - Already symbolicated in `crash.txt`:
    `gs_worker()` → `gs::hw::show()` → `gs::hw::draw_overlay()` → `vkgs::Context::CreateTexture2D()` → `vkCreateImage()` → `MVKImagePlane::initSubresources()` → `-[MTLTextureDescriptorInternal validateWithDevice:]` → `MTLReportFailure` → `abort()` (`SIGABRT`).
- **Verified Code Seam** (`runtime/gs/vulkan/gs_vulkan.cpp:3258-3383`, `runtime/gs/vulkan/vk_compat.h:920-978`):
  - `draw_overlay()` calls `CreateTexture2D` via `overlay_model()` (`:3359-3370`), `build_overlay_backdrop_blur()` (`:3279-3298`), and `overlay_srv()` (`:3258-3276`).
  - `overlay_model()` does not guard `w <= 0 || h <= 0 || w > maxImageDimension2D || h > maxImageDimension2D` before calling `CreateTexture2D`; `vk_compat.h:920` passes `d->Width`/`d->Height` straight into `vkCreateImage` without validating against `VkPhysicalDeviceLimits::maxImageDimension2D` or `> 0`. On Metal/MoltenVK, an invalid `MTLTextureDescriptor` aborts the process with `SIGABRT`.
- **Action in 1.4.1**: Validate `Width`/`Height`/`MipLevels` in `vkgs::Context::CreateTexture2D()` (`vk_compat.h:920`) and `overlay_model()`/`overlay_srv()`/`build_overlay_backdrop_blur()` (`gs_vulkan.cpp`), returning an error code instead of invoking `vkCreateImage` with invalid dimensions.

### 2.6 Bonus v1.3 Panics Observed in Live Supabase (Flagged for Awareness)
- `dealer: get_slot_for_car: couldn't find vehicle_id 900` / `856` (`fp=c81c37d7cfa41e08`, `fb948a70a07ef964`, `HOMEBASE.TRK` career) — worth checking alongside 1.4.3 garage cap lift.
- `ILineDestroy: Unrecognized alloc mode! 0x0` (`fp=a362a088d82322f8`, `MANKATO.TRK` Everything Race on macOS).

---

## 3. Code Seam Map by Milestone

### 3.1 Milestone 1.4.1 — Stability, Connectivity & Telemetry
- **Crash & Decomp Seams**:
  - `GarageAskRepair`: `src/decomp/career_pages.cpp:1312-1378` (`0x003761E8`, panic at `:1370`).
  - MoltenVK overlay image creation: `runtime/gs/vulkan/gs_vulkan.cpp:3258-3447` (`overlay_srv`, `build_overlay_backdrop_blur`, `overlay_model`, `draw_overlay`), `runtime/gs/vulkan/vk_compat.h:100-107,920-978`.
  - Crash handler & flight recorder seam: `runtime/core/crash_handler.cpp:38-46` (pre-allocated static buffers, `g_ee_state_callback`), `:141-250` (Win SEH/stack), POSIX signal handler.
- **Connectivity & Relay Promotion Seams**:
  - `src/netplay_relay.cpp:283-285`: `GarageRelay::choose_relay(uint64_t now)` currently waits `1200000` us (1.2 s) after `ready_since_`.
  - `src/netplay_session.cpp:135-139`: `kDirectJoinTimeoutUs = 8s`, `kOnlineHandshakeTimeoutUs = 10s`, `kOnlineDiscoveryTimeoutUs = 30s`, `kServiceAdmissionUs = 9.75s`.
  - `src/netplay_session.cpp:5215-5296`:
    - `:5215`: Direct-to-relay fallback currently waits **2.5 s** (`2500000` us) — tighten to **1.5 s** per FR-1.3.
    - `:5239`: `if (d.targets.empty() && d.relay.choose_relay(t))` — verify relay promotion still fires when direct candidate fails.
    - `:5251-5257`, `:5281-5294`: `not found` / `no answer` / `stopped` error strings mapped in `src/play_stats.cpp:80-86` (`join_reason`).
  - `src/netplay_online.cpp:183-217` (STUN / symmetric NAT detection), `:239,423`.
  - `tools/relay/relay_core.h:29-34` (`kMaxRooms=1024`, `kMaxPlayers=128`, `kServerRate=5.2e6`, `kRoomRate=4.0e6`, `kMonthlyBytes=9e12`).
- **Telemetry & First-Run UX Seams**:
  - `src/play_stats.h:14-65`, `src/play_stats_watch.cpp:63-68,139-199`, `src/play_stats.cpp:80-86`.
  - `runtime/core/config.h:115,130-132`, `runtime/core/config.cpp:175` (`InputDefaults=2`), `runtime/ui/play_ui.cpp` (add primary `"Jump Into Live Chaos"` button on `Tab::Play`).

### 3.2 Milestone 1.4.2 — Auto-Updater, Delta Content, Dev VFS Stream & Branding
- **Startup, ISO Discovery & Drag-and-Drop**:
  - `runtime/main.cpp:428-568` (`setup_host`, `run_setup_screen`), `:575-914` (`main` init sequence, macOS `:765-798`, Windows `:816-827`, ELF check `:832-855`).
  - `runtime/app/disc_import.h:1-64`, `runtime/app/disc_import.cpp:1-643` (`disc_find` at `:445`, `disc_check_folder`, `disc_recover_install`, `disc_import`).
  - `runtime/ui/setup_screen.h:1-36`, `runtime/ui/setup_screen.cpp:1-335` (`SetupPage`).
  - `runtime/platform/sdl3/platform_sdl3.cpp:551-554`: `SDL_EVENT_DROP_FILE` currently only forwards to `join_link::receive()` (wire ISO drag-and-drop here).
- **VFS & Dev Lazy Asset Stream**:
  - `runtime/vfs/layered_vfs.h:15-23,56,59,73-74`, `runtime/vfs/layered_vfs.cpp:188-223`.
  - `runtime/iop/fileio.cpp:63-98` (`resolve()` — currently bypasses `Layer::RetailBase`; wire `EOD_DEV_ASSET_STREAM` hook cleanly behind `#ifdef EOD_DEV_ASSET_STREAM` after local miss / inside `LayeredVfs`).
  - Confirmed 0 existing hits for `EOD_DEV_ASSET_STREAM` or updater code.
- **Paths, Packaging, Terminology & Credits**:
  - `CMakeLists.txt:10` (`EOD_RECOMP_VERSION` → `EOD_VERSION`), `CMakeLists.txt:1290` (`TDEODRecomp/local-build`).
  - `runtime/app/macos_app.mm:37,225,235`, `runtime/app/windows_settings.h:16`, `runtime/app/online_profile.cpp:49-52`, `src/native_save.cpp:384-399`, `src/paint_studio.cpp:1318-1333`.
  - `runtime/ui/menu_screens.cpp:926-927` (third-party recomp credits to remove), `README.md:157` (same).

### 3.3 Milestone 1.4.3 — Online Co-op Career, Cosmetics, MOTD & `ops.sql`
- **Career State & Saves**:
  - `src/decomp/career_data.cpp`: `CareerInfoNew` (`:35`), `CareerSaveStore` (`:51`), `CareerSaveLoaded` (`:115`), `CareerStartNew` (`:265`), `CareerGetPlayerRank` (`:743`), `CareerSetRank` (`:749`), `CareerAddMoney` (`:1438`), `CareerGarageCar` (`0x002E4280`, `:2847`), `CareerSellCar` (`0x002E4298`, `:2854`), `CareerBuyCar` (`0x002E4370`, `:2869`).
  - `src/decomp/career_saving.cpp:22,67,135,582` (`tusave.lyt`).
  - `src/native_save.h:25-137`, `src/career_saves.h:9-32`, `src/career_saves.cpp:275-294` (`autosave_tick()`).
  - `src/career_upgrades.h:87-110` (`CDBupgr`, `CDBGarageExtSave`), `src/decomp/layout/career_save.h:17-18` (`kParts`, `kCars`).
- **Home Base, Gate, Tutorial, Eve & UI Hooks**:
  - `HomeMaster`: `config/symbols.txt:2549`, `src/decomp/home_town.cpp:21-178,274-285` (`"gate1"` at `:84-85`, `"gate1_start"` at `:274`, `"Sweeny's Scrapyard"` at `:79`).
  - `src/decomp/tutorial.cpp:49,269,279,344,403-404,440,663,675` (`infotext.val` numeric IDs triggered from `town.cpp:755`, `dealer.cpp:36-37`, `upgrades.cpp:33`, `bets.cpp:427`).
  - `MenuRun` / `UiRunLayout` (`0x00270C10`): `src/decomp_hud_audio_cam.cpp:909-911,1447`, `src/decomp/ui_layout.cpp:1424-1454`, `src/session_start.cpp:1591`.
  - `src/career_warp.cpp:39-91`, `src/decomp/career_eves.cpp:27,90,532,538,1017`, `src/decomp/menu_eves.cpp:33,518,771,1170`, `src/decomp/dialogs.cpp:77,88,131,170`, `src/eve_tracker.h/.cpp`.
  - `runtime/ui/overlay_core.cpp`: `overlay_frame()` (`:5060`), `netplay::session().poll()` (`:5067`), `career_saves::autosave_tick()` (`:5069`), `unified_results::eve_pick_take_open()` (`:5172`), `overlay_ui_tree()` (`:5575`).
  - New module to create in 1.4.3c: `runtime/ui/online_career_hud.h/.cpp` (confirmed absent).
- **AI Symmetry, Paint/Cosmetics & Retail Caps**:
  - `IncidentIsHumanCar` (`0x00267310`): `src/decomp_session_eve.cpp:1842-1843,2301,2334`.
  - `roster_pre()`: `src/netplay_session.h:66`, `src/netplay_session.cpp:6069,7728`, `src/battle_bots.cpp:767`.
  - Paint commit: `src/paint_studio.cpp:5053,5060,5088,5105,5294,6045,6080` (`runtime/ui/overlay_core.cpp:800,3184,3517`).
  - `"siren"` roof attachment: `src/decomp/car_looks.cpp:1877`, `src/cooker/nascar_car.cpp:953`.
  - Stock Arcade/Custom-Race skins: `src/hle_paintkit.cpp:239`, `src/paint_studio.cpp:1736,3458,3633`, `src/menu_car.cpp:151`, `src/session_start.cpp:1503` (`kDriverTable`).
  - Caps: 7-chassis (`src/decomp_session_eve.cpp:24,1250`, `0x00123EE0`), 512 texlist (`src/decomp/layout/texture.h:6,44`), 16k nodes (`src/decomp/layout/model.h:6,35`, `TextureSwapsAdd 0x0034CA70` at `src/decomp/model_render.cpp:607-637`), 256 dying sounds (`src/decomp/layout/sound.h:52`), 24 track effects (`src/decomp/layout/effects.h:97`, `Panic 0x00331DF0`), 10 car-light sets / 8 on-screen lights (`src/decomp/layout/effects.h:82-83`).
  - Referees: Gauntlet `0x0014A170` (`src/decomp/gauntlet.cpp:1602`), Derby `0x001440B8` (`src/decomp/arena.cpp:2243`, `src/derby_referee.cpp:51`), Wrangling `0x001597E8` (`src/decomp_asymmetric_events.cpp:1135-1141,2455-2458`, HUD `src/decomp/wrangling.cpp:1045-1049`).
- **MOTD & Supabase Ops**:
  - Existing: `tools/crash_server/schema.sql:1-135`, `tools/crash_server/play_stats.sql:1-116`.
  - New in 1.4.3c: `tools/crash_server/ops.sql` (confirmed absent).

---

## 4. Locked Schemas (v1.4 Contract)

### 4.1 Update Manifest (`release_manifest.json` — Ed25519 Signed)
```json
{
  "schema_version": 1,
  "version": "1.4.0",
  "min_required_version": "1.4.0",
  "published_utc": "2027-01-15T00:00:00Z",
  "highlights": ["Short bullet 1", "Short bullet 2"],
  "binaries": {
    "windows-x64": { "url": "https://...", "sha256": "<64-hex>", "size": 0 },
    "macos-arm64": { "url": "https://...", "sha256": "<64-hex>", "size": 0 }
  },
  "content_files": [
    {
      "id": "patch-tracks-1.4",
      "vfs_layer": "ActiveProfile",
      "rel_path": "tracks/example.trk",
      "url": "https://...",
      "sha256": "<64-hex>",
      "size": 0,
      "optional_tier": "base|pbr"
    }
  ],
  "ed25519_sig": "<base64-64-byte-sig-over-canonical-payload-without-ed25519_sig>"
}
```
- **Invariants**: Fail closed if `ed25519_sig` missing/invalid, any URL non-HTTPS (except local loopback test harness), or any `sha256` mismatch. Zero retail ISO URLs permitted.

### 4.2 Dev Message Feed (`motd_feed.json` — Ed25519 Signed, `< 5 KB`)
```json
{
  "schema_version": 1,
  "generated_utc": "2027-01-15T00:00:00Z",
  "messages": [
    {
      "id": "motd-2027-01-15",
      "kind": "daily_motd|event_countdown|update_recommended|update_required|known_issue|mod_spotlight",
      "title": "Plain ASCII <= 64 chars",
      "body": "Plain sanitized text <= 280 chars (no HTML, no %, no control chars)",
      "min_version": "1.3",
      "max_version": "1.4.9",
      "os": ["windows", "macos"],
      "start_utc": "2027-01-15T00:00:00Z",
      "end_utc": "2027-01-22T00:00:00Z",
      "cta_action": "none|open_updater|join_code|open_url",
      "cta_target": "eod://join/CODE or https://allowlisted-host/...",
      "event_utc": "2027-01-16T20:00:00Z"
    }
  ],
  "ed25519_sig": "<base64-64-byte-sig>"
}
```

### 4.3 Supabase Ops Schema (`tools/crash_server/ops.sql`)
- Private schema `ops` (`revoke all from public, anon, authenticated`; RLS enabled on all tables, Auth/Realtime off).
- Role split on `crash.readers`: add `role text not null default 'owner' check (role in ('agent','owner'))` (hashed `token_sha256` lookup; `ops.check_role(token, required_role)` raises `PT403` if `agent` attempts `owner`-only actions).
- Tables:
  - `ops.issues`: `(id bigserial pk, fingerprint text unique, kind text, status text check (status in ('unresolved','in_progress','pending','completed','wontfix')), severity text, first_version text, last_version text, fixed_in_version text, fix_commit text, claimed_by text, claimed_at timestamptz, reopened_count int default 0, report_count int default 0, install_count int default 0, updated_at timestamptz)`
  - `ops.releases`: `(version text pk, status text check (status in ('staged','published','yanked')), manifest_json jsonb, changelog_md text, created_at timestamptz, published_at timestamptz)`
  - `ops.motd`: `(id text pk, payload_json jsonb, active boolean default false, published_at timestamptz)`
- RPCs (granted to `anon`, guarded by `crash.admit` or `ops.check_role`):
  - `public.submit_glitch(info jsonb, flight_tail text, picture_b64 text)`: calls `crash.admit('glitch', 5, 200)`, enforces JPEG magic + `< 200 KB` cap, inserts into `crash.reports` (`kind='glitch'`).
  - Trigger/hook on `crash.reports` insert: auto-creates `ops.issues(status='unresolved')` when `install_count >= 2` or `report_count >= 5`; auto-reopens `completed -> unresolved` and increments `reopened_count` when `version >= fixed_in_version`.
  - `ops_claim_issue(token, id, agent_name)`, `ops_mark_pending(token, id, commit, target_version)`, `ops_stage_release(token, version, manifest_json)` (`agent` or `owner`).
  - `ops_publish_release(token, version)`, `ops_publish_motd(token, id, payload_json)`, `ops_bulk_complete(token, ids[])` (**`owner` only**; `agent` gets `PT403`; `ops_publish_release` flips linked `pending` issues to `completed` and generates `changelog_md`).

### 4.4 Native Career Structs (`src/online_career_state.h`, new in 1.4.3b)
- `NativeOwnedCar`: `{ uint64_t stable_id; uint32_t vehicle_id; uint32_t parts_mask; uint8_t upgrade_stages[8]; float damage; uint8_t paint_sha256[32]; uint32_t cosmetic_flags; uint16_t arcade_skin_id; }`
- `NativeCareerProfile`: `{ std::string player_id; std::string gamertag; uint32_t save_version; uint64_t save_seq; int64_t cash; int32_t rank; int32_t rep_points; uint64_t active_car_id; std::vector<NativeOwnedCar> garage; uint64_t unlocked_cosmetics_mask; uint64_t unlocked_skins_mask; }`
- `CoopCampaignState`: `{ std::string campaign_id; std::string host_player_id; int32_t host_unlock_rank; uint16_t world_epoch; uint32_t eve_calendar_seed; int32_t active_eve_id; uint8_t phase; /* HOME_BASE_GHOSTED, HOME_BASE_SOLID, EVE_BARRIER, EVE_ACTIVE, STANDINGS */ }`

### 4.5 UDP Packet Extensions (`EOR1` / `netplay_protocol_v3.h`)
- **World Epoch Header Tag**: `uint16_t world_epoch` stamped on gameplay/Home Base packets; receiver drops mismatched epochs (`0` stale teleports).
- **`VehicleAppearancePacket` (~128 B, sent only on committed Paint Shop exit)**: `{ uint16_t world_epoch; uint8_t peer_slot; uint32_t vehicle_id; uint32_t cosmetic_flags; uint16_t arcade_skin_id; uint8_t livery_sha256[32]; uint32_t body_rgba; uint32_t trim_rgba; uint32_t wheel_rgba; uint8_t reserved[64]; }`
- **`EveProposalPacket` / `EveBarrierPacket`**: `{ uint32_t proposal_id; uint16_t world_epoch; int32_t eve_id; uint64_t event_seed; uint64_t launch_utc_ms; uint8_t action; /* PROPOSE, ACCEPT, DECLINE, BUSY_IN_SHOP, PEER_BUSY_IN_EVENT, PROPOSAL_SUPERSEDED, BARRIER_CANCELLED, EVE_LOCKED, LAUNCH */ }`
- **Relay Hot-Path Zero-Alloc Tables (`tools/relay/relay_core.h`)**: Fixed-size per-room arrays `[kMaxPlayers]` for `{ float x, y, z; bool in_eve; }` (80 m Home Base voice culling, Global in Eve), cached `VehicleAppearancePacket[kMaxPlayers]`, and 3-tier QoS byte-budget counters (Tier 1 Transforms/Control > Tier 2 Opus Voice > Tier 3 Livery/Mod chunks).

### 4.6 Online Save Blob (Supabase + `"Download Online Save"` Export)
```json
{
  "save_version": 1,
  "campaign_id": "<uuid>",
  "player_id": "<hex-id>",
  "save_seq": 42,
  "updated_utc": "2027-01-15T12:00:00Z",
  "profile": { "...NativeCareerProfile..." },
  "sha256": "<64-hex-over-canonical-profile-json>"
}
```
- Atomic upsert rejects `save_seq <= stored_seq` (no rollback clobber). Local retry queue lives in isolated `online_save_queue/` (never touching `saves/profile.json` or `saves/careers/*.json`).

---

## 5. Lifecycle Diagram (Phase 0 → v1.4 Release)

```mermaid
flowchart TD
    P0["Phase 0: Read-Only Audit & STOP GATE"] -->|Owner Sign-Off| M141["1.4.1: Stability, Relay & Flight Recorder (AC-01..08)"]
    M141 -->|Fresh Evaluator APPROVE| M142["1.4.2: Signed Updater, Delta VFS, Branding & Chaos QA (AC-09..17, AC-67)"]
    M142 -->|Fresh Evaluator APPROVE| T143["1.4.3-trace: Live MCP Offline Career Call-Graph (AC-72)"]
    T143 -->|Owner Sign-Off on Trace| M143A["1.4.3a: Retail Cap Lifts, Referees & Input Fixes (AC-40, AC-51)"]
    M143A -->|Fresh Evaluator APPROVE| M143B["1.4.3b: Native Career, Online Saves & Home Base Sync (AC-31..39, AC-57..58)"]
    M143B -->|Fresh Evaluator APPROVE| M143C["1.4.3c: Eve Barrier, Paint/Cosmetics, Voice, MOTD & ops.sql (AC-18..23, AC-41..56, AC-59..60, AC-68, AC-71)"]
    M143C -->|Fresh Evaluator APPROVE| REL["v1.4 Final Gate: Delete .eod_1_4_harness/, Bump VERSION 1.3->1.4, Human Visual/Feel Sign-Off"]
```

---

## 6. Owner-Approved Pre-Implementation Grill Decisions (Signed Off 2027-01-02)

1. **Game-Only Scope (No Editors):** v1.4 targets `eod.exe` (Windows) and `eod.app` (macOS) exclusively. World/game editors are permanently retired from this repo (moved to the owner's separate `creation kit` repo). Leave `world_editor/` untouched in git during v1.4 (do not build or package it); delete it in a separate post-v1.4 cleanup pass.
2. **1.4.1 Startup Vulkan Recovery (`eod.exe+0x3e91211`, OBS/RTSS):** Suppress known broken implicit Vulkan layers (RTSS/OBS) at startup **and** auto-fallback to D3D11 on next boot with a plain-English notice if Vulkan still crashes before the first frame.
3. **1.4.1 Extra v1.3 Panics Pulled In:** Pull both live-telemetry panics into Milestone 1.4.1:
   - `dealer: get_slot_for_car: couldn't find vehicle_id 900` / `856` (`HOMEBASE.TRK` career)
   - `ILineDestroy: Unrecognized alloc mode! 0x0` (`MANKATO.TRK` macOS)
4. **1.4.1 `"Jump Into Live Chaos"` Button (`Tab::Play`):** Auto-join the best open public lobby; if none are open, host a public Quick Chaos lobby (or start a solo Quick Race if offline).
5. **1.4.2 Unified App-Data Folder (`EveOfDestruction`):** Standardize both Windows and macOS on `EveOfDestruction` (`%LOCALAPPDATA%\EveOfDestruction` and `~/Library/Application Support/EveOfDestruction`), silently backing up `TDEODRecomp` and verifying SHA-256 integrity before progressing the player.
6. **1.4.2 / 1.4.3c Manifest & MOTD Hosting + Ed25519 Signing:** Host `release_manifest.json` on GitHub Releases/Pages and MOTD on GitHub Pages (or Supabase `ops.motd`). Embed the Ed25519 public key at compile time in `eod.exe`; keep the private signing key strictly offline on the owner's local machine.
7. **1.4.3 Composable Ghosting & Native Control State:** Implement ghosting as a resilient, deterministic native `GhostPolicy` / `GhostReason` bitmask (supporting `SpawnGarage`, `ReclaimShimmer`, `StationaryRule`, `PhotoMode` default-on unless opted out, `Spectator`, and v1.5b `PublicHubGhostMode`) evaluated in `chassis_swept_box_collide_impl`, paired with a dedicated native `NetControlMode` (mirrored to `car + 0x1E0` only for decomp compatibility).
8. **1.4.3 Cosmetic Unlock Thresholds:** Default Arcade/Custom-Race vehicle skins unlock at Online Career Rank 5 (or 1st Eve win); Red Roof Siren unlocks at Online Career Rank 10 (or Career completion), server-validated on equip.
9. **1.4.3 Online Save Auth & Export:** Generate a per-install `PlayerSecret` stored locally in `EveOfDestruction/`, store only `SHA-256(PlayerSecret)` in Supabase, and validate it in Online Career save RPCs. `"Download Online Save"` exports a verified SHA-256 backup that can also be imported into a **new** offline Career slot without ever touching existing offline `saves/profile.json` or `saves/careers/*.json`.

