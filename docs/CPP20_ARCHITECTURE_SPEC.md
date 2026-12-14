# EOD engine + World Editor: unified pure C++20 architecture (v2.0)
Audience: LLM agents. Owner-set 2026-12-14. Authoritative where `CLAUDE.md` is silent on asset pipeline, memory architecture, editor internals. `CLAUDE.md` invariants stay binding (single build/exe, Native Plume Classic, online architecture, read-only retail disc).

## Hard guardrails
- Pure C++20 on every path doing disk I/O, binary parsing, geometry/normal math, texture decode, spatial query, collision edit, thumbnail raster, mod/map bake. End state: zero Python/PySide6/NumPy/ctypes in shipping build.
- No language detours: no Rust/Cargo, no second FFI bridge, no web ports.

## Owner decisions (2026-12-14)
- C++20 only; `CLAUDE.md` updated (Rust dropped).
- Python/Qt editor deleted 2026-12-14 (owner: "no python, get rid of it"); editor work goes in-engine (Plume overlay in `eod`).
- Order (revised 2026-12-14): rewrite first — Phase 1 cooker + Phase 2 `eod_core` in parallel, then `eod` loads cooked tracks, then Phases 3/4. Stock-opponent live route handoff waits until `eod_core` owns route data natively (its WIP is parked in a git stash). FBX last.
- Gates: verify macOS arm64 locally; Windows/Linux gates pending via CI (`.github/workflows/fork-windows-check.yml`) or owner.
- No graphics scope creep: Native Plume Classic (Vulkan 1.3 / MoltenVK) only; no PBR remaster.
- No build clutter: one exe per platform; no standalone CLI test bins, dup build dirs, throwaway glue scripts after a phase lands.

## Progress log (resume here)
- Cooked contract locked: `src/assets/cooked_format.h` (schema 1; FileHeader + SectionEntry table, 128 B sections, 28 B Plume vertex, SoA object sections).
- Owner rule 2026-12-14: native PC port (Windows/macOS/Linux), not a console simulation. Only `eod_cooker` touches retail source assets. `eod_core`, renderer and editor never call into, wrap, cache for, or key off lifted code (`gen/rec_*.c`), guest RAM/registers or `runtime/gs/` / VU/VIF/GIF simulation; native systems own cooked data and the lifted paths they replace get deleted, not fed. No console naming/limits in new code, configs or file names.
- Targets: `eod_cooker` STATIC (`src/cooker/`, sole retail parser home; `tools/native_kit` links it), `eod_core` STATIC (`src/core/` + `src/platform/`). Both cxx_std_20; top-level `CMakeLists.txt` adds them before `tools/native_kit`.
- Done 2026-12-14 (`59b1468`, `67090a3`): cooker cooks the whole disc (15 tracks, 37 cars, 2,656 textures, 311 MB) in ~0.5 s on 10 cores, staging swap + stable disc SHA verified; `eod_kit_cli cook <disc> <out>` drives it. `eod_core` loads every cooked track in 6–12 ms; all-object overlap pass 4–15 ms per track (old Python editor: 1.7 s cold load, ~4.4 s overlap pass on ANOKA); 0 hot-path heap allocs. Python world editor deleted (290→199 files, 115k→53k lines).
- Cooker gaps: car paint/livery resolution; NamedPoint/attachment markers stored as EventStart (needs `MarkerKind::NamedPoint`); barriers reduced to segments (needs box/tube kind + oriented footprint, schema 2 — `src/core/spatial.cpp` barrier overlap approximates until then); BPPT tree nodes not stored; shared textures duplicated per file; sky leaves skipped; dynamic ramp collision not ported.
- Core gaps: Windows/Linux file I/O compiled only by CI; `TrackWorld` cannot add objects (fixed count); event visibility = mask & bits only; no Tracy zones yet.
- Done 2026-12-14: project is C++20 (UTF-8 path helpers `host_path`/`host_path_utf8` in `runtime/core/host_file.h` replace `u8path`/`u8string`). `eod` links `eod_core` (which links `eod_cooker`). `src/core/engine.h` owns the one `JobSystem`, arenas, `TrackCache`, `<app_data>/cooked`; `engine::boot` (`runtime/main.cpp`, after `platform_init`) checks/cooks on a Foreground job (cancel via `CookOptions::cancel` in `app_exit`); progress pill drawn by `overlay_frame` (`frontend_draw::draw_status_banner`). `request_track` from `src/session_start.cpp` (`start`, `arm_net`, `arm_offline_match_plan`) → `active_track()`/`active_generation()`. Measured macOS M-series: cook 563 ms, current-check 0.2 ms, track acquire ~1 ms. Gaps: career/free-roam and custom-map ids do not request a track yet; cook failure shows a persistent pill only.
- Done 2026-12-14:
  - Career, Free Roam (`HomeBase`), Career Eve entry, native track picker fallbacks, and Live Link PIE hot-mount all wired to `eod::engine::request_track` + `set_active_event`. Cook failure banner now has a clickable `"Retry"` button calling `eod::engine::retry_cook()` and preserving queued track requests. Tracy zones (`EOD_ZONE`, `EOD_PLOT`, `EOD_THREAD_NAME`) wired across `eod_core` and cooked world renderer.
  - Native Plume cooked `TrackWorld` world renderer live (schema v6: multi-batch MSCNT offsets, exact baked vertex colors, cutout/blend classification + `aref=192`, dirt/grass overlay blend tokens, single-event `cooked_event_mask` never enabling multiple track combos, 1 GPU VB + 1 GPU IB + all mipmapped textures uploaded once per track in 4–8 ms, NEON frustum culling, 0 legacy world leaves submitted). Old per-frame world decoding deleted from `src/native_world.cpp`, `runtime/render/native_feed.cpp`, and `runtime/render/native_renderer.cpp`. Visually verified before/after on Anoka, Baxter, and Gilroy at 120 FPS.
  - Fixed live 3D FOV scaling leaking into 2D HUD/minimap projections (`src/detail_fov_policy.h`, `src/hle_camera.cpp`).
  - Deleted 128 obsolete shipping/editor/modding/kit Python files (38,729 lines; repo `.py`: 290→199→71 files, 115k→53k→14.5k lines, zero runtime Python) and cleaned obsolete Python ctests in `CMakeLists.txt`.
  - Built native C++20 in-engine World Editor (`src/editor/`, `eod_editor` linked into `eod`, zero Python, zero subprocesses): Wreckfest 2 dark charcoal/orange theme, Home Hub, 5-region fixed-dock shell, Explorer (`Tree`/`Models`/`Track`/`Layers`/`Spawns`), Inspector w/ RGB `Vec3Editor` mutating `TrackWorld` + 256-slot undo ring, 60s background atomic autosave via `JobSystem`, SOBL barrier controls, `F10` toggle + Unified Hub button, and in-process `F5` PIE hot-SoA snapshot/restore.
- Next: Migrate cars/props/sky/water (`KIND_QUEUE` / `KIND_WATER`) onto cooked `.eodcar`/`.eodpak`, add Plume 3D editor viewport overlay pass (gizmos/SOBL/ILIN) + persistent `VkPipelineCache` in Plume patch, then stock-opponent native ILIN route handoff, then FBX. Known unrelated pre-existing link/test issues: `eod_native_texture_upload_test`, `eod_lod_runtime_test`, `SymbolsDB` (missing archived `docs/INDEX.md`).

## Paradigm: cook once, run native + in-engine editor
- Retail disc/ISO = read-only input to `eod_cooker` only. Game and editor never parse PS2 formats or unswizzle at runtime.
- Editor = mode inside the `eod` exe on `eod_core` + the game's Plume renderer (Wreckfest model). Retire `ViewportGL`, `eod_editor_plume.dylib`, PIE subprocess in `QStackedWidget`.
- PIE: `F5` (free roam), `Ctrl/Cmd+Shift+F5` (play from camera), `Shift+F5` (play event) snapshot editable scene in RAM, switch loop Editor→Live Simulation in-process (same arenas, same GPU buffers, no spawn, no mandatory bake). `Esc`/`F5` restores snapshot + editor camera.

## Cooker + native format
- Inputs: `0TSR`, `GRAF`, `4SPS` VIF, `MODL`, `PSMT4/8`, `SCOL`/`SOBL`/`BPPT`, `ILIN`, `VALT`, `DATA/CAR`. Parallel across all cores. Runs on first launch or `EOD_ASSET_SCHEMA_VERSION` change.
- `cooked/manifest.bin`: `uint32_t asset_schema_version`, `uint8_t disc_sha256[32]`, saved disc/ISO path, GPU texture format tag (BC7 desktop; ASTC or RGBA8 Apple Silicon).
- Version mismatch → re-scan saved disc path, cook to staging, atomic swap into `cooked/`. Never touch `.eodworld.json`, `.eodmap`, `.eodmod`.
- Outputs `cooked/tracks/*.eodtrack`, `*.eodcar`, `shared.eodpak`. Zero-decode layout: fixed header + section table, 64/128-byte aligned, mmap-readable; vertex/index streams at Plume shader stride; smooth normals precomputed; opaque/cutout vs blend ranges pre-sorted; textures unswizzled with 2x alpha scale, water (`sween`,`water`,`pond`) and road-wear (`rdwr`,`skid`,`shadow`) treatments baked, mipmapped; flat SoA object tables; precomputed `compound_groups` (ramp+cap, fence/LOD twins, building+shadow quad); prebuilt XZ grid/BVH over SCOL/SOBL/object AABBs; clean ILIN spline arrays.
- Modding authors `.eodworld.json` / `.eodmap` / `.eodmod` v2 against the cooked schema. PS2 limits (shrink-only SOBL, 0TSR repack) apply only to explicit legacy-compat patch export.

## eod_core memory/CPU
- Arenas: persistent (registries, string interning, manifest); per-track (contiguous slab, bump alloc, O(1) reset on unload); per-frame scratch (cull lists, ray hits, UI strings, overlay verts). LRU of 2–3 decoded tracks, one arena each. No hot-path `malloc`/`new`.
- `TrackWorld` SoA. Hot: `world_matrices`, `positions`, `rot_hpr`, `scales`, `world_aabbs`, `model_ids`, `visibility_event_masks`, `group_ids`. Cold: names, `obj_id`, `section_mlist`, provenance, physics flags.
- False sharing: per-thread queues/counters `alignas(64)` x86_64, `alignas(128)` arm64.
- Work-stealing pool, `std::max(2u, hardware_concurrency()-1)`; replaces `workers.py` `QThreadPool`. P-core: load/cook/frame jobs. E-core/background: prefault, 60 s atomic autosave. Keep atomic `CancelToken` + monotonic generation IDs; background export/autosave copy immutable SoA snapshots.
- Replace O(N) scans (`static_overlap_counts()`, `find_overlapping_lod_twins_and_barriers()`, ray picking) with XZ grid/BVH.

## Renderer (shared game+editor)
- Replaces `pack_world()`, `move_placements()`, per-texture ctypes uploads, `ThumbnailBatchWorker`.
- One vertex + one index mega-buffer per scene (base-vertex/index offsets). Bindless textures (`VK_EXT_descriptor_indexing`), per-instance `texture_slot`; HOSTTEX PNG swap = one descriptor write.
- Compute cull over `AABB[]` + `visibility_event_masks[]` SSBOs → indirect buffer → `vkCmdDrawIndexedIndirectCount`. Move/hide/event-template switch = SSBO slice write, no vertex repack.
- Discrete GPU: dedicated `VK_QUEUE_TRANSFER_BIT` + persistent staging ring. Apple Silicon: `DEVICE_LOCAL|HOST_VISIBLE` zero-copy; transient depth/stencil `LOAD_OP_DONT_CARE`/`STORE_OP_DONT_CARE`.
- Persistent `VkPipelineCache` → `editor/pipeline_cache.bin`.
- Editor overlay pass on active target: gizmos, selection, SOBL wireframe by height (red ≥10 m, orange 3–10 m, yellow <3 m, dim green flattened), ILIN splines, markers. Thumbnails: offscreen Plume pass into atlas, visible-first.

## Platform (`src/platform/` only)
| | Windows x86_64 | macOS arm64 | Linux |
|---|---|---|---|
| Async I/O / mmap | IoRing/Overlapped; `CreateFileMappingW`+`MapViewOfFile` | `dispatch_io`; `mmap`+`madvise(WILLNEED)`/`F_RDAHEAD` | `io_uring`; `mmap`+`madvise` |
| GPU | Vulkan 1.3 `VK_KHR_win32_surface`, staging ring + transfer queue | MoltenVK `VK_EXT_metal_surface`, bundled ICD, UMA zero-copy + TBDR | Vulkan 1.3 xcb/wayland |
| Cache/SIMD | `alignas(64)`, AVX2 w/ SSE4.2 baseline | `alignas(128)`, NEON | per arch |
| Threads | normal / `THREAD_PRIORITY_BELOW_NORMAL` | `QOS_CLASS_USER_INITIATED` / `QOS_CLASS_BACKGROUND` | nice/idle |
| App data | `%LOCALAPPDATA%\TDEODRecomp`, DWM dark titlebar attrs 20/19/35 | `~/Library/Application Support/TDEODRecomp`, Cmd shortcuts, trackpad pan/pinch | `$XDG_DATA_HOME/TDEODRecomp` |
- Boot is frame-1-first: window + device + pipeline cache + UI shell, then stream cooked track into live viewport. Target cooked track load/switch 10–40 ms after window init.

## Editor parity checklist (no silent drops)
- Lifecycle: Home Hub (New, Recent w/ 384×216 thumbs, Quick Free Roam, Vehicle Importer), blank canvas `EMPTYT_1`, Open/Save/Save As `.eodworld.json`, New From Template, unsaved prompts, 60 s autosave (`.autosave.tmp`→rename) + recovery banner.
- Export/pipelines: `.eodmap` (Author), non-destructive mod layer (disc SHA untouched), `.eodmod` package, Mod Manager + profiles, texture folder export/import (HOSTTEX + reset), Blender RH Z-up OBJ export/import (replace selected / place new, MTL/PNG sidecars), NASCAR Dirt to Daytona ISO scanner/importer (day/night, `.eodmod` v2).
- Explorer/Inspector: track selector; tabs Tree, Models (2-col paginated drag-drop grid, search, category, Cars toggle, "only models the map places"), Track (active ILIN, mlist/GRAF/collision), Layers (live counts), Spawns (battle respawns, race grid, event refs, practice starts); Properties w/ RGB Vec3Editor, debounced flush-on-save; collapsible drawers (Tab).
- Camera/tools: MMB/two-finger pan, Shift+scroll/Alt+RMB orbit, pinch/Ctrl+scroll zoom, RMB look + scroll fly speed, WASD/QE, Shift 2.8×, F frame, top-down; G move, R rotate (+15° ghost), T scale, P ghost place, B scatter/paint, road (ILIN), Alt+drag dup; hotbar 1–9 (Start Gate, Respawn, Checkpoint, Finish, Ramp, Track Deck, Prop, Waypoint, Cone); 1 m grid, 15° snap, snap to ground (End/Ctrl+G), Ctrl+D, Replace Selection With, Select/Delete All Similar (LOD twin + overlapping SOBL cleanup toggle), auto-compound + user groups, undo/redo.
- Roads/builders: ILIN node add/move/delete/split/join, pull-out branch, lane delta, split exit ramp, two-way toggle, Check AI Lap Route; Banked Oval, Figure-8, Jump Ramp, Highway Bridge, ILIN spline extrusion, Organic Terrain Island (with `open_eod_junction`).
- Collision/env: SCOL+SOBL+BPPT+`.eodcol`, per-barrier height, Clamp Sky-Walls, Walls Noclip, Flatten All Barriers, Tallest Barriers report, Make Collision Volume; sky presets Track Default, Clear Day, Golden Sunset, Anoka Night, Overcast Storm, Desert Noon (sun, gradient, ambient, fog, borrowed sky track).
- Playtest/diagnostics: F5 / Ctrl+Shift+F5 / Shift+F5, practice from spawn/waypoint; toolbar Event Template (+ synced `.ild`), vehicle, AI 0–12, Sync All Events, renderer, render scale; Custom Race dialog, Car Tuner (speed boost + `.CAR` sync), F3 profiler HUD, Output Log, Tracy zones.

## Phases + gates (in order; each gated on Windows, macOS arm64, Linux)
1. `eod_cooker` + manifest. Gate: first cook seconds on all cores; schema bump re-cooks atomically, user projects untouched, disc SHA unchanged.
2. `eod_core` runtime (arenas, SoA, LRU, XZ grid/BVH, async I/O, work-stealing pool); `eod` consumes cooked assets, runtime PS2 parsers retired. Gate: Tracy shows no hot-path alloc, no JSON on load, tens-of-ms track loads.
3. Unified GPU-driven Plume (mega-buffers, bindless, compute cull + MDI, transfer queue, UMA/TBDR, pipeline cache, thumb atlas); delete `ViewportGL`, `plume_viewport.py`, `ThumbnailBatchWorker`. Gate: edits/event switch <1 ms with no repack; no shader stutter on repeat boot.
4. In-engine editor + in-process PIE + remove all `tools/world_editor/*.py` from shipping build. Gate: one C++20 exe, zero Python deps, full checklist parity, Tracy-smooth load/edit/autosave/F5.
- FBX import/export last, after merge, hot-path migration, live editor sync, and stock-opponent live route handoff are verified.

## Stock-opponent live route handoff (open)
- Facts (HANDOFF.md): stock AI reads ref-counted ILIN cache unchanged after authored-map ACK (125 nodes, 4 refs). Loader `0x0013D740`, node accessor `0x0013AF20`, next-link `0x0013AF48`, cache `0x003CD190`. Reads live 60-byte node pointers; depends on tangents, segment/cumulative + header lap lengths, branch-progress map, per-car race/lap state. Battle pursuit is a separate controller (`src/battle_driver.cpp`).
- Rule: no in-place guest pointer/topology mutation, no lap-progress reset. Build stable-ID immutable native route + progress remap at the simulation boundary; prove same lap, segment/progress, velocity per car across remount with `EOD_DIFF=1` before switching the controller.
