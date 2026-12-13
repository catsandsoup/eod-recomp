# EOD World Editor & Native Creation Kit — Master Orchestrator Spec

## 0. Mission & Non-Negotiables
Build a **1:1 feature-parity, zero-limitations** Eve of Destruction World Editor & Creation Kit modeled on Wreckfest 2's mod tools — integrated **natively** into `eod-recomp` (not bolted on).

**Hard Rules (NEVER violate):**
1. **No PS2/artificial ceilings**:
   - Support **4K & 8K textures** (BC1/BC3/BC4/BC7 + mipmaps) and **very high-poly custom models** natively across every player's game (host-side Vulkan/Plume mesh & texture storage + multiplayer content sync; never cap to PS2 GS/VU1 VRAM or vertex limits).
   - Lift engine caps: `custom_map_physics.cpp` `kMaxCars=20` → `128`; broadphase hash grid `[-1000,+1000)m` (`mmo_entity_pools.h`) → unlimited/dynamic; remove Battle-only restriction on custom maps (`session_start.cpp:577`); decompile & lift PS2 GRAF culling/LOD/object caps.
2. **True EOD-native engine understanding BEFORE porting WF2 UX**:
   - Do NOT blindly project Wreckfest abstractions onto EOD. First **decompile, recompile, and runtime-monitor** how EOD actually executes ILIN navigation lines, splines, surfaces, checkpoints/laps/pit/start grids, all game modes (Race, Derby, Figure-8, Gauntlet, Trailer, Battle), culling/LOD, and dynamic/breakable objects — with `EOD_DIFF` byte-parity verification where replacing generated code — then bind WF2's intuitive UI directly onto EOD's native runtime.
3. **Native C++ (or Rust) for ALL heavy/slow hot paths**:
   - Toolchain already installed: `cmake 4.4.4`, `ninja`, `llvm-mingw` (`clang`/`clang++`) building `eod-recomp` (C++20). `rustc`/`cargo` not installed yet (use C++ native shared lib/CLI sharing headers with `runtime/vfs/custom_map.h`, `src/custom_map_collision.h`, and Plume — or install Rust via `rustup` if a standalone crate is preferred).
   - Move ALL slow work out of Python into native C++: universal retail `.TRK`/0TSR asset extraction & thumbnail indexing, 4K/8K texture decode/compress/mipgen, high-poly FBX/glTF/OBJ import (`#lod`/`#col`/`$damaged` + `col`/`vis`/`dyn` props), `.eodmap`/`.TRK`/`.eodcol`/`.lnhm` compilation, BVH building, and spline road/placer/bend geometry & collision baking.
   - Keep Python strictly as the thin PySide6/Qt6 UI shell & command orchestration layer calling the native DLL/CLI.
4. **Zero "Implemented in Code" Illusions — Real Human-Interaction Verification**:
   - Every single UI/viewport/engine feature MUST pass automated **simulated Qt user-interaction tests** (`QTest.mousePress`/`mouseMove`/`mouseRelease`/`mouseClick`/drag-and-drop/camera-orbit/WASD/hotkeys/undo-redo) AND **real-GPU foreground live gameplay tests** (`--fullscreen`, never `--headless` for FPS/GPU/rendering; `>=60 FPS` and `>=0.98x` real-time).
   - Explicitly test failure modes humans hit immediately:
     - Clicking & dragging road/nav nodes in EVERY tool & mode (including over solid meshes).
     - Drag-and-dropping an asset from the Library into the viewport → moving/orbiting the camera → asserting the asset stays visible, properly culled/bounded, and pickable (never vanishes!).
     - Switching `F4` Scene View ↔ Live Game View, pausing/stepping, hot-swapping geometry/collision, driving on newly placed roads immediately.
     - Undo/Redo restoring exact visual + collision + live-game state.
5. **1:1 WF2 UI/UX Parity + Fix WF2's Own User Pain Points**:
   - Match the 5-region dark IDE layout, 5 Track-Edit modes (`Scene Edit | Terrain Paint | Terrain Decals | Foliage Paint | Navigation`), dockable panels (`Scene Hierarchy` w/ V/F cols, `Game View`/`Scene View` tabs, `Properties` component stack, `Library Panel`/`Asset Library` tabs, `Undo History`, clickable timestamped `Console` bar), and WF2 hotkeys (`Q/W/E/R`, `F`, `G`/`Alt+G`, `H`, `X`, `K`, `F2`, `F4`, `Ctrl+F`, `Ctrl+D`, `Del`, `Ctrl+Z/Y`, `Ctrl+S`).
   - Also solve WF2's documented user pain points (see `docs/wf2_ui_ux_and_user_feedback.txt`): add obvious **Reset/Repair Car** button in Game View, **auto-save & Recycle Bin** protection, **60+ FPS instanced foliage budget guardrails**, **in-editor terrain sculpting/banking**, **flood-fill & square paint brushes**, **live animated-prop preview in Scene View**, and **Track Doctor**-grade actionable errors with per-row `[Auto fix]`, click-to-jump camera, and clear "What to do" tooltips.
   - Ship a **Blank Test Track** template (flat checkerboard grid + Sand/Gravel/Asphalt/Grass layers + instant drive-test in Game View) AND a **Universal Retail EOD Asset Library** (every prop, building, barrier, tire, sign, ramp, foliage, sky, texture, material, and car across ALL retail `.TRK`/archives, searchable with thumbnails and auto-collision).
   - Ship **pre-built, immediately drivable road presets** (asphalt, dirt, mud, banked oval, bridge, jump) so laying down spline nodes immediately builds textured mesh + surface physics + collision + barriers with zero manual texture-layering boilerplate.
6. **ZERO Repo Clutter / Scratchpad Waste**:
   - Do NOT dump scratchpad screenshots, stray `.png`/`.ppm` captures, or throwaway temp files around the repo or scratch folders.
   - Do NOT create scattered test `.exe`s or extra `test_*` build folders everywhere — keep all build outputs strictly inside the single existing `build/` directory and reuse existing test targets.

---

## 0.5 Locked Design Decisions (From `/grill-me` Alignment)
1. **Track/World Format**: Unified next-gen `.eodmap` as the first-class target (supports retail track templates + 4K/8K + high-poly + all game modes + terrain/foliage). Keep retail `.TRK` overlay export only as a legacy option for pure retail tweaks.
2. **Renderer & Visual Pipeline**: Preserve the game's existing Native Plume Classic baseline (mimicking the in-game remaster-disabled look for retail assets), while unlocking the new Plume Vulkan 1.3 capabilities needed for mod/editor content (4K/8K textures, high-poly meshes, HDR skyboxes, terrain splat blending, decals, GPU-instanced foliage).
3. **UI & Controls**: Wreckfest 2 defaults (`Q/W/E/R` tools, `X` World/Local, `K` Snap, `G`/`Alt+G` ground drop/align, `H` hide, `F4` Scene/Game View, `RMB+WASD` fly-cam, 5-mode top switcher) + optional Legacy keymap toggle in Editor Settings.
4. **Terrain & Roads on Retail Templates**: Opening a retail track "From Template" automatically converts its terrain into an editable height/mesh + UV2 splat layer so sculpting, terrain paint, decals, and spline road carving work identically on retail templates and Blank/FBX tracks.
5. **Game Modes & Events**: Multi-event track container (EOD + WF2): one track venue can define multiple playable Event configs (Race, Derby, Figure-8, Gauntlet, Trailer, Battle, etc.), each with its own AI routes, checkpoints, start grid, pit point, obstacles, weather, and car-count rules.
6. **Mods & Online Distribution**: Content-addressed `.eodmod`/`.rpck` packages with chunked host-to-client auto-download on join (`src/netplay_mod_stream.cpp`), hash deduplication so shared textures/models aren't re-downloaded, plus optional external URL/mirror manifest for huge 4K/8K packs.
7. **Live Editing Scope**: Single-creator local live editing first (M1–M6, testing live with up to 128 AI), then add host-authoritative live world-edit sync to online guests in M7 (Forge/Sandbox mode where friends watch & drive while the host edits live).
8. **Decomp Policy (Pure Decomp First)**: Decompile EVERY touched retail subsystem to full `EOD_DIFF` byte-parity BEFORE adding any native extensions or lifted limits. Zero silent retail regressions.
9. **Surface Physics (`.srfc`)**: Decompile EOD's native surface-ID physics table (`100..106`) to byte-parity first, then map `.srfc` directly onto EOD's tire/suspension/friction/bump/skid/dust fields + add special triggers (`resetplayer`, `resetplayer_delay`, `nofriction`, `speedup`).
10. **Map Size & Total Elimination of PS2 Limits**: Dynamic/unbounded spatial hash + BVH supporting huge 16km × 16km+ worlds; throw all PS2 VRAM/RAM/pool/grid limits out the window (baseline target: 6–8GB VRAM, 16GB RAM).
11. **AI & Navigation**: Decompile EOD's `ILIN` + derby AI to byte-parity first, then upgrade EOD's AI controller to consume WF2 sectors (asymmetric yellow/orange width edges, 32 alt routes + split %, sector flags, Circle/Rect/Poly avoidance obstacles, bridge height) natively — auto-converting unmodified retail `ILIN` into sectors at load time.
12. **Dynamic/Breakable Props & Foliage Physics**: Decompile EOD's dynamic/breaker entity physics to byte-parity, lift all entity/collider caps, and extend with `.dntp` presets (`$damaged`/`$piece`) + spring-bend foliage hooks (`Per object` tilt / `Per vertex` bend).
13. **Universal Retail Asset Library & Mod Redistribution**: Reference retail EOD assets (all tracks + Home Base + Sweeney's Garage + cars + props + skies) by archive+hash ID resolved locally from each player's retail game folder and cached by `tools/native_kit/`; `.eodmod` bundles ONLY custom/modified assets.
14. **Audio, Environment Volumes & Weather**: Decompile EOD's weather/sky/lighting/audio-trigger systems to byte-parity first, then add WF2-style Reverb Volumes, Rain Kill Volumes, Volume Triggers, custom WAV/OGG ambient/trigger audio, and multi-weather lists (including custom 4K/8K HDR skyboxes).
15. **Culling & Zero Pop-In**: Disable PS2 cell/PVS/distance culling and aggressive LOD drop-offs completely by default on retail & custom tracks (draw whole track/world at max LOD within far-clip; GPU frustum culling only for off-screen objects; optional distance LOD only for 10,000+ instanced foliage/grass). Zero grey clipping slabs or vanishing props.
16. **Camera Control Overhaul**: Identical controls in Editor Scene View AND In-Game Free Cam (`RMB+WASD` fly, `Q/E` down/up, `Shift` fast / `Ctrl` slow, `RMB+Wheel` speed ±10%, `MMB` pan, `F` frame car/selection, clean HUD hide, instant `F4` toggle preserving car & camera).
17. **Strict 4-Layer Anti-Lazy Proof Gate**: NO feature/fix is marked done without: (1) Clean C++ build + unit tests; (2) Real Qt GUI interaction tests with actual mouse/key/drag-drop/camera-move/undo-redo + non-blank framebuffer pixel assertions (never mock out the renderer or widget); (3) Live foreground `eod.exe` launch + screenshot/telemetry proof (zero culling pop-in, `>=60 FPS`, `>=0.98x` real-time); (4) Explicit adversarial edge-case tests (missing DLLs, empty/corrupt inputs, undo after drag, rapid mode switches).
18. **Immediate Priority Order**: Finish wiring M1 first (`live_link` + WF2 Scene View UX), then immediately fix `world_editor_plume.dll` startup load + eliminate PS2 culling/pop-in & overhaul Free-Cam controls (with live screenshot proof) before starting M2.
19. **Autosave & Project Safety**: Rotating 60s background autosave + clean shutdown auto-clears stale recovery banners + Recycle Bin soft-delete for projects/tracks + per-mode orange `*` dirty indicator (`Ctrl+S` active mode / `Ctrl+Shift+S` all).
20. **Build & Zero-Blank-Screen Startup**: Single-command CMake build stages `world_editor_plume.dll`, `eod_native_kit.exe`, `eod.exe`, and runtime DLLs together; editor auto-registers DLL search dirs on launch AND if Native Plume still fails, auto-falls back to Classic OpenGL preview with a non-blocking warning toast (never a blank dark viewport).
21. **Universal EOD Retail & Environment Asset Library**: Index EVERYTHING on the retail disc into one searchable native-C++ Library — all track scenery/props, Home Base & Sweeney's Garage/Career hub models, all cars/trailers/school buses/weapons/hazards, dynamic/breakable props, skies/weather/lighting presets, surfaces, and SFX/ambient audio — all draggable into any world.
22. **Gameplay & Game-Mode Logic Decompiling**: Decompile ALL retail EOD game modes to `EOD_DIFF` byte-parity first, expose every mode's rules/parameters as JSON event presets, AND add a data-driven **Volume Trigger + Rule** system (checkpoint/zone triggers → score, boost, repair, respawn, spawn hazard, win condition) so modders can invent brand-new game modes safely without recompiling C++.
23. **NASCAR: Dirt to Daytona Integration**: First-class native C++ importer in `tools/native_kit/` for owner-supplied D2D disc data — playable tracks → `.eodmap` (banking, collision, AI lines, start grids), full NASCAR vehicle class (body, 42-bone damage, physics, audio/gearbox, menu art), AND D2D scenery/props indexed right into the Universal Asset Library alongside EOD assets.
24. **Porting Maps & Cars from Other Games**: Universal native C++ FBX/glTF/OBJ/DAE importer (zero poly/texture caps, auto-material/surface mapping, `#lod`/`#col`/`$damaged`, scale/up-axis presets, auto-collision & Track Doctor nav setup) + modular plugin converters for common formats (Assetto Corsa KN5, BeamNG DAE/JBeam-to-bounds, Wreckfest/Blender) normalizing into the same `.eodmap` / vehicle pipeline.
25. **Online Mod Storage & Hybrid Distribution**: (1) Small mods (<20MB) stream directly over netplay/P2P on join; (2) Large 4K/8K mods use SHA-256 content-addressed HTTP mirror URLs (Cloudflare R2 / S3 / GitHub Releases / community index JSON) downloaded at full broadband speed with resume + hash verification (bypassing `garage_relay.py`'s 512 KB/s throttle); (3) Built-in In-Game Mod Browser & Load-Order Manager with one-click subscribe/update.
26. **Interaction Model (Direct Manipulation Contract)**: (1) Anything visibly rendered as a handle/node/gizmo is ALWAYS clickable & hover-highlighted with cursor feedback; (2) 1 drag/stroke/edit = 1 atomic undo step; (3) `Esc` cancels any active drag/tool cleanly without leaving half-mutated state; (4) RMB fly-cam NEVER triggers a context menu on release; (5) Invalid actions show an inline non-blocking toast + Track Doctor explanation instead of silently doing nothing.
27. **HIG & Visual Ergonomics**: Modern Windows 11 + WF2 Pro-IDE HIG — crisp HiDPI scaling (`100%–250%`), `>=28×28px` hit targets, readable 10–11pt high-contrast typography, 5-region dockable layout + Reset Default Layout, rich hover tooltips (shortcut + plain-English explanation), non-blocking progress bars for any op `>150ms`, zero modal pop-up spam (use inline toasts & clickable Console log).
28. **Windows Packaging (`.exe`)**: Standalone portable Windows bundle (`EOD_World_Editor.exe` via PyInstaller/Nuitka onedir + `eod.exe` + `world_editor_plume.dll` + `eod_native_kit.exe` + all MinGW/Qt/Vulkan runtime DLLs in one clean folder/zip + optional MSI/Inno Setup installer), built by one reproducible script and smoke-tested on a clean `PATH` with zero Python installed.
29. **HARD ANTI-POTEMKIN UI & HUMAN SIGN-OFF CONTRACT**:
    - **NEVER** show a tab, button, tool, or menu item whose underlying end-to-end functionality is not actually implemented and verified! (Hide `Terrain Paint`, `Terrain Decals`, `Foliage Paint` until M5/M6 actually ships their working brush + shader + collision pipelines.)
    - **Mode-Scoped Clean Viewport**: `Scene Edit` hides navigation ribbons/diamonds by default (shown in `Navigation` mode or via explicit `Show AI Route` toggle).
    - **Clean Asset Library**: Hide internal raw sub-mesh fragments (`shadow_*`, `branch_*`, LOD/col sub-meshes) by default behind a `"Show Raw Sub-Meshes"` filter so creators only see clean, placeable assets.
    - **Zero-Illusion Sign-Off**: Every milestone requires scripted end-to-end human-journey tests with real rendered screenshots inspected by the agent, zero swallowed errors, explicit `"Awaiting Human Visual/Feel Sign-Off"` labels for GUI/GPU feel, and immediate rejection of any test that mocks out the real renderer, widget, or binary.

## 1. Ground-Truth Source Docs (Read These First!)
- `docs/wf2_parity_matrix.tsv` — 85 capabilities across 18 areas (`have=2`, `partial=39`, `missing=44`; `editor_only=53`, `runtime_decomp=24`, `renderer=5`, `format_re=3`).
- `docs/wf2_parity_summary.txt` — counts + top 15 runtime decomp dependencies + 5 renderer + 3 format dependencies.
- `docs/eod_live_edit_recon.txt` — concrete EOD runtime hook points, `.eodmap` hot-swap architecture, `EOD_LIVE_PORT` TCP live-link design, and decomp status.
- `docs/wf2_ui_ux_and_user_feedback.txt` — visual audit of 14 YouTube screenshots + 15 official WF2 docs screenshots + 4 transcripts (exact UI layout, toolbars, Track Doctor error copy, user pain points, blank template).
- Reference assets on disk: `C:\Users\monty\eod-tool\reference-site\modding.wreckfestgame.com\` and `C:\Users\monty\eod-tool\Youtube Transcripts with Screenshots\`.
- Already completed & verified: Road-node click/drag fix in `tools/world_editor/viewport_gl.py` + `tools/world_editor/test_road_node_interaction.py` (23 passed, 0 failed, 1 skipped).

---

## 2. Ordered Implementation Milestones (Fun, Longevity & Virality Priority Order)
> **Priority Rule**: Ship features that maximize fun mods, game longevity, and YouTube virality FIRST. Heavy external importers/8K pipelines (M4) and GPU-instanced foliage/grass paint (M6) are explicitly **LAST / lowest priority**.
> **Execution Order**: Fix A (running) → Fix B (Zero Pop-In & Free Cam) → M2 (Drivable Spline Roads/Ramps/Loops + Universal EOD & NASCAR Library) → M3 (All EOD Game Modes + AI + Custom Volume-Trigger Rules + 128-Car Chaos + Unbounded Maps) → M7 (Standalone Windows `.exe` + 1-Click Share/Mod Browser + Live Forge Co-op Multiplayer) → M5 (Terrain Sculpt/Paint/Decals) → **LAST**: M4 (FBX/KN5/BeamNG, 4K/8K BC7, `.srfc`, Reverb) → **LAST**: M6 (GPU-Instanced Foliage/Grass Paint).

### M1 — Live Link, Core Runtime Fixes, Native Asset Tooling & Scene View UX (23 items)
1. **Runtime (`src/custom_map_physics.cpp`)**: Fix `kMaxCars=20` → `battle_layout::kMaxCars` (128).
2. **Runtime (`src/live_link.cpp` + `src/game_patches.cpp:654` + `runtime/vfs/custom_map.cpp`)**:
   - Localhost TCP `EOD_LIVE_PORT` thread (u32-len JSON frames), drained on EE thread in `game_patches_vblank()`.
   - Commands: `hello`, `state`, `sim.pause`, `sim.step`, `map.load` (parse+BVH on link thread → atomic `mount_prebuilt()` swap in pump), `car.pose`, `car.reset` (`f_00188F20`), `cam`, `freecam`, `ctl`.
   - Unit-test JSON framing/pump + live integration test (`eod.exe --map A.eodmap` → `map.load B` → verify ack, vblank advancing, wheel ground height changes).
3. **Native C++ Asset Engine (`tools/native_kit/` via CMake+Ninja)**:
   - Native extractor/indexer for ALL retail `.TRK`/0TSR archives → Universal EOD Asset Library (meshes, textures, thumbnails, auto-collision bounds).
   - Fast native `.eodmap` + `.eodcol` BVH compiler replacing slow Python export path for <150ms live-link hot-swap.
4. **Editor UX (`tools/world_editor/`)**:
   - `live_link.py` client + `F4` Scene View ↔ Live Game View toggle (auto-pause/resume + Reset/Repair Car button + aspect ratio presets).
   - 5-mode Track-Edit switcher (`Scene Edit | Terrain Paint | Terrain Decals | Foliage Paint | Navigation`) + orange `*` unsaved badge + auto-save.
   - WF2 Scene View toolbar & hotkeys (`Q/W/E/R`, `X` World/Local gizmo, planar move squares, center scale handle, `K` granular Move/Rotate/Scale snap, box/marquee select, overlap cycling, Selectable filter, Selection Display Full/None, Perspective/Ortho, 3D Ruler, `G`/`Alt+G` drop/align, `H` hide, `F2` rename, `Ctrl+F` Asset Library, clickable Console log, Undo History panel).
   - **Blank Test Track** template (grid terrain + default layers + instant drive-test).
   - **Mandatory Interaction Test Suite**: automated Qt tests for drag-and-drop from Library → camera orbit/WASD → verify still visible & pickable; road-node click/drag; gizmo World/Local; box-select; undo/redo; live-link round-trip.

### M2 — Splines, Pre-Built Drivable Roads, Object Placer & Object Bend (11 items)
1. Generic `Spline` component (Draw Mode, Closed loop, Bezier tangents: Smooth/Linear/Mirrored/Continuous/Broken, Alt+Click insert, Subdivide, Shift align, Snap/Drop to ground).
2. **Pre-built Drivable Road Presets** (asphalt, dirt, mud, banked oval, bridge, jump) backed by native C++ mesh+collision baker — drop spline nodes → immediately textured, collided, and drivable via live link.
3. `Spline Object Placer` (multi-object middle/start/end/both, Specified Amount / Fit Spline, offset/rotation/flip/randomization, live tri/object stats, Convert to Scene Objects).
4. `Object Bend` (native C++ spline mesh & collision deformation, Flat/All-directions, axis, slices, Keep Length/Stretch, reusable variants).

### M3 — Full EOD Navigation, AI & Game Modes Decomp (15 items)
1. **Decompile & runtime-monitor EOD navigation & game modes**:
   - ILIN format & all bitflags (`256/258/1026/1282/2051`), checkpoint/lap/finish-gate/pit structs, AI route following (`decomp_battle_ai.cpp` / `battle_navigation.cpp`), and all EOD game modes (Race, Derby, Figure-8, Gauntlet, Trailer, Battle).
   - Remove custom-map Battle-only restriction (`session_start.cpp:577`); wire runtime consumers for `checkpoints`, `finish_gates`, `ai_waypoints`, sector flags, alt routes (up to 32 + AI split %), Start Route, parametric Start Grid, Pit Point, and AI Track Obstacles (Circle/Rect/Polygon + Derby Arena outline).
2. **Navigation Editor + Track Doctor**:
   - Sector generator with yellow race-edge / orange outer-edge handles, 3-click Curve tool, Optimize, `T` top-down, floating 12-icon bottom toolbar.
   - **Track Doctor** validator with exact actionable diagnostics, per-row `[Auto fix]`, click-to-jump camera, and "What to do" tooltips.
   - Live In-Scene-View AI Race testing (`1x/2x/4x` speed, `AI drives my car`, live lap-time comparator, car follow).

### M4 — High-Poly FBX/Model Import, 4K/8K Textures, Surfaces & Dynamic/Breakable Objects (9 items)
1. Native C++ FBX/glTF/OBJ importer (`Basic Object`, `Terrain`, `Foliage Paint Object`): no poly caps, parses `col`/`vis`/`dyn` custom props, `#lod1..7`, `#col1..7`, `$damaged/$piece`, dual UVs, vertex colors.
2. Native 4K/8K texture pipeline (`_c`, `_c1`, `_c5`, `_cf`, `_nr`, `_m`, `_s`, `_t`, `_dp`, `_o` → BC1/3/4/7 + mips) + `.mtrl` PBR/Blend/Foliage/Decal shaders in native Plume Vulkan renderer.
3. Data-driven `.srfc` Surface physics (friction, bump, tire offset, restitution, skidmarks, dirt, shakiness, special triggers `resetplayer`/`nofriction`/`speedup`) + 128-slot mod surface registry + live hot-reload under wheels.
4. Dynamic/breakable `.dntp` physics presets + runtime breakable piece swap & keyframed Animated Object preview/playback.

### M5 — Terrain Sculpting, Multi-Layer Paint & Decals (10 items)
1. Dual-UV custom terrain import + `Set Terrain Scene` + in-editor terrain sculpting/banking.
2. Multi-layer blended Vulkan terrain shader (`.terp` splat masks + height blending) + Terrain Paint brushes (Circle, Bitmap, Smooth, Straight Line, Flood Fill, Square) + Layer stack UI.
3. Runtime wheel UV2 splatmap surface-ID lookup in `src/custom_map_physics.cpp`.
4. Projected Terrain Decals & Object Decals (`.genc`, fade, priority, bend handles).

### M6 — GPU-Instanced Foliage, Culling/LOD & Map-Size Lifting (6 items)
1. Lift `[-1000,+1000)m` broadphase limit (`mmo_entity_pools.h`) + decompile/lift PS2 GRAF culling & LOD caps.
2. Native Vulkan GPU-instanced foliage/clutter renderer + distance LOD/grass culling + incremental BVH collision + collider budget guardrails (locked 60+ FPS).
3. Foliage Paint mode (Paint/Erase/Update/Single/Drop/Select brushes, `.obpa`/`.opmi` per-type props, single-instance gizmo editing, car-foliage bend/tilt physics).

### M7 — Live Publish, Mod Load Order & Multiplayer Sync (9 items)
1. Hotload Track / Open Mod Event / live car-count switching.
2. Multi-track Mod Settings + Share Mod wizard (`.rpck` seal, source toggle, 4K/8K & high-poly asset streaming via `netplay_mod_stream.cpp`, 5 perf-budget checks, AI lap proof, overlapping copies auto-fix).
3. In-game Mod Manager (install, load order, local-vs-shared conflict guard) + multiplayer auto-download & sync so every player's game renders/collides 4K/8K textures and high-poly custom models seamlessly.

---

## 3. Orchestrator Execution Protocol
- Work **milestone by milestone** (start immediately at **M1**).
- Use parallel subagents for independent workstreams (e.g., C++ `live_link` + `kMaxCars` fix in parallel with native C++ asset indexer and Qt Scene View UX), keeping inter-agent messages compact LLM-first notation.
- Never declare a milestone or task done until:
  1. Native C++ builds cleanly and passes unit/integration tests.
  2. Automated Qt interaction tests pass (mouse/keyboard/drag-drop/camera-move/undo-redo).
  3. Live foreground Vulkan gameplay test verifies rendering, collision, and `>= 60 FPS` / `>= 0.98x` real-time (or explicitly mark GPU/GUI-only checks unverified with exact user test steps if no interactive display is available).
