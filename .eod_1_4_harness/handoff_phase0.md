# Phase 0 Handoff — EOD v1.4 (`catsandsoup/eod-recomp`)

- **Date:** 2027-01-02
- **Branch:** `v1.4` (branched from `main` @ `50cdf6e`, `VERSION: 1.3`)
- **Environment:** Headless Linux cloud sandbox (read-only on codebase; zero builds or `build/eod --mcp` runs executed)
- **Gate Status:** `APPROVED_BY_OWNER` — Ready for local Mac/Windows Milestone 1.4.1 Worker

---

## 1. What Was Asked
1. Clone `catsandsoup/eod-recomp` and execute **ONLY Phase 0 (Section 4.0)** of the EOD v1.4 Hardened Single-Release Specification:
   - Strictly read-only on all existing source, CMake, SQL, and doc files (do not start Milestone 1.4.1).
   - Do not compile `eod` or run `build/eod --mcp` in the headless Linux sandbox.
   - Audit only the Decomp & Code Seams listed in Milestones 1.4.1–1.4.3 (respecting the skip list), logging any spec-vs-disk difference verbatim as `MISMATCH`.
   - Write deliverables strictly inside `.eod_1_4_harness/`: `phase0_audit.md`, `contract.json`, `progress.md`.
2. Run a `/grill-me` Pre-Implementation Grill interview to settle all open design branches before starting Milestone 1.4.1.
3. Commit and push `.eod_1_4_harness/` + this handoff to branch `v1.4`.

---

## 2. What Was Done
- **Repository & Seam Audit (`phase0_audit.md`):**
  - Audited all Section 2.2 reused modules and Milestone 1.4.1–1.4.3 code seams verbatim on disk (`src/decomp/*.cpp` confirmed 196 files; `runtime/ui/online_career_hud.h/.cpp` and `tools/crash_server/ops.sql` confirmed absent).
  - Logged **10 `MISMATCH` items (`M-01`–`M-10`)** verbatim (ISO discovery in `setup_screen.cpp` vs `play_ui.cpp`; `fileio.cpp` bypassing `Layer::RetailBase`; Windows `TDEODRecomp` vs `EveOfDestruction` split; `relay_core.h` rate constants; `config.cpp` trigger default already set; `src/decomp/layout/` paths; `career_upgrades.h` line span; `MenuRun` vs `UiRunLayout`; Gauntlet/Derby non-timer roles; absent ghosting flag & `'N'↔'A'` byte).
  - Locked v1.4 schemas: Ed25519 Update Manifest + `content_files[]`, Ed25519 MOTD Feed, `tools/crash_server/ops.sql`, Native Career Structs, UDP Packet Extensions, and Online Save Blob, plus the `1.4.1 → 1.4.3` Mermaid lifecycle diagram.
- **Live Supabase Crash Telemetry Analysis (`eod-crash-reports`, read-only):**
  - `eod.exe+0x38e69a0` (10 hits / 5 installs): `ucrtbase.dll!strlen+0x10` receiving inline SSO ASCII `"Opponent"` (`0x746e656e6f70704f`) as a `const char*` (with `"menu:Gil"` in `R8`).
  - `eod.exe+0x1d4db02` (Paint Studio AV): worker-thread `memcpy`/`memmove` AV at a 4 KB page boundary with `0xC00` (3072 B) row stride.
  - `eod.exe+0x3e91211` (startup AV): `RIP=0x40` inside `dxgi.dll` ← OBS `graphics-hook64.dll` ← RivaTuner `RTSSVkLayer64.dll` ← `vulkan-1.dll`.
  - `tusingle: choose_car(): unhandled selection -1`: confirmed directly in `src/decomp/career_pages.cpp:1362-1371` (`decomp_003761E8`).
  - macOS `MVKImagePlane::initSubresources` `SIGABRT`: symbolicated in live reports to `gs::hw::draw_overlay` → `vkgs::Context::CreateTexture2D` → Metal texture descriptor validation failure.
  - Identified 2 additional v1.3 panics (`dealer: get_slot_for_car` 900/856 and `ILineDestroy: Unrecognized alloc mode! 0x0`).
- **Default-FAIL Contract (`contract.json`):**
  - Initialized all **72 ACs** (`57` `v1.4` ACs set to `"status": "FAIL"` + `15` `v1.5` backlog ACs tagged `"DEFERRED_V1_5"`), validated JSON + counts.
- **Pre-Implementation Grill (`/grill-me`, 3 rounds — Owner-Approved):**
  - Recorded all **9 owner-approved decisions** in `phase0_audit.md` Section 6 (game-only scope / no editors; RTSS/OBS layer suppression + D3D11 auto-fallback; pulling both extra v1.3 panics into 1.4.1; `"Jump Into Live Chaos"` public-lobby/host/solo fallback; unified `EveOfDestruction` app-data folder with silent SHA-256-verified backup; GitHub Releases/Pages + compiled-in Ed25519 pubkey; composable native `GhostPolicy` bitmask + `NetControlMode`; cosmetic unlock ranks 5/10; per-install `PlayerSecret` hashed in Supabase + optional new-slot offline import).
- **Ledger (`progress.md`):**
  - Marked `Phase 0` as `APPROVED_BY_OWNER`; all implementation slices (`1.4.1` through `1.4.3c`) remain `PENDING`.

---

## 3. Deliverables Committed in `.eod_1_4_harness/`
- `.eod_1_4_harness/phase0_audit.md`
- `.eod_1_4_harness/contract.json`
- `.eod_1_4_harness/progress.md`
- `.eod_1_4_harness/handoff_phase0.md`

Zero existing game source, CMake, SQL, or doc files were modified.

---

## 4. Next Step (Local Mac/Windows — Fresh Worker for Milestone 1.4.1)
1. Checkout branch `v1.4`, run `git status --short` & `git log -n 5 --oneline`, read `.eod_1_4_harness/progress.md`, `phase0_audit.md` (Sections 1, 2, 3.1, 6), and `contract.json` (`AC-01`–`AC-08`).
2. Run baseline `ctest` and call `eod-game` MCP `game_guide`.
3. Symbolicate `eod.exe+0x38e69a0`, `0x1d4db02`, and `0x3e91211` against the local v1.3 Windows PDB, then implement and verify `AC-01`–`AC-08` (plus the two extra v1.3 panics approved in Section 6 #3) inside the single shared `build/`.
4. Hand off to a fresh read-only Evaluator agent for `APPROVE_MILESTONE` before unlocking `1.4.2`.
