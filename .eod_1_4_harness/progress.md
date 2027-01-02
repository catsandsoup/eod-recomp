# EOD v1.4 Multi-Agent Execution Ledger

- **Repository**: `catsandsoup/eod-recomp` (baseline commit `50cdf6e`, `VERSION: 1.3`)
- **Active Branch**: `main` (read-only Phase 0 audit; branch `v1.4` to be created when owner authorizes 1.4.1)
- **Current Gate**: **PHASE 0 APPROVED BY OWNER — READY FOR MILESTONE 1.4.1 (LOCAL MAC/WINDOWS)**

## Milestone Status

| Slice | Scope | Status | Worker | Evaluator Verdict | Checkpoint Commit |
|---|---|---|---|---|---|
| `Phase 0` | Read-Only Audit, Seam Map, `MISMATCH` Register, Locked Schemas, `contract.json`, Pre-Impl Grill | `APPROVED_BY_OWNER` | Cloud Phase 0 Initializer | `APPROVED_BY_OWNER` (2027-01-02) | — |
| `1.4.1` | Stability, Crash Fixes, Relay Promotion, Flight Recorder, Funnel Telemetry (`AC-01`–`AC-08`) | `PENDING` | — | `PENDING` | — |
| `1.4.2` | Signed Auto-Updater, Delta `content_files[]`, Dev VFS Stream, Branding, Chaos QA (`AC-09`–`AC-17`, `AC-67`) | `PENDING` | — | `PENDING` | — |
| `1.4.3-trace` | Live MCP Offline Career Playthrough & Call-Graph Trace (`AC-72`) | `PENDING` | — | `PENDING` (Owner Gate) | — |
| `1.4.3a` | Retail Cap Lifts, Referee & Input Fixes (`AC-40`, `AC-51`) | `PENDING` | — | `PENDING` | — |
| `1.4.3b` | Native Career State, Server/Downloadable Saves, Offline Isolation & Home Base Sync (`AC-31`–`AC-39`, `AC-57`, `AC-58`) | `PENDING` | — | `PENDING` | — |
| `1.4.3c` | Eve Barrier, Paint/Cosmetics Busy-State, Proximity Voice, MOTD, `ops.sql` & HUD (`AC-18`–`AC-23`, `AC-41`–`AC-56`, `AC-59`, `AC-60`, `AC-68`, `AC-71`) | `PENDING` | — | `PENDING` | — |
| `1.4.3c (SQL)` | Cloud Worker Task 1: `tools/crash_server/ops.sql` + `tests/ops_sql_test.sh` (`AC-71` + Online Save Auth) | `UNVERIFIED_ENV` (`LOCAL_CI` PASS) | Cloud Worker (Task 1) | `APPROVE_MILESTONE` | `a69dd58` |
| `1.4.3 (Relay)` | Cloud Worker Task 2: `tools/relay/relay_core.h` + `tests/garage_relay_test.cpp` (80m voice cull, appearance cache, PlayerID eviction, 3-tier QoS, 0-alloc proof) | `DONE (RELAY_SUBLAYER)` | Cloud Worker (Task 2) | `APPROVE_MILESTONE` | `967f6ca` |
| `1.4.2 (Core)` | Cloud Worker Task 3: `src/update_manifest.*`, `src/dev_notice.*`, `third_party/monocypher/`, `tests/update_and_motd_core_test.cpp` | `DONE (CORE_SUBLAYER)` | Cloud Worker (Task 3) | `APPROVE_MILESTONE` | `431ce2d` |
| `1.4.2 (Brand)` | Cloud Worker Task 4: Terminology, Credits & `EOD_VERSION` cleanup (`FR-2.10`) | `DONE (BRAND_SUBLAYER)` | Cloud Worker (Task 4) | `APPROVE_MILESTONE` | `milestone(1.4.2-brand)` |
| `v1.4 Release` | Delete `.eod_1_4_harness/`, bump `VERSION` `1.3` → `1.4`, Final Gate & Human Sign-Off | `PENDING` | — | `PENDING` | — |

## Phase 0 & Cloud Worker Notes
- **Phase 0:** 10 `MISMATCH` items logged verbatim in `.eod_1_4_harness/phase0_audit.md` (Section 1); 9 Pre-Implementation Grill decisions signed off in Section 6; pushed on `v1.4` (`961a83c`).
- **Cloud Worker Task 1 (`ops.sql`, `AC-71`):** Authored idempotent `tools/crash_server/ops.sql` and pure-bash throwaway Postgres 16 test `tests/ops_sql_test.sh`. All 7 checks + 2-pass idempotency passed (exit code 0, verbatim output in `.eod_1_4_harness/logs/AC-71.log`). Fresh read-only Evaluator returned `APPROVE_MILESTONE`; Evaluator tightenings pushed in `a69dd58`. Status remains `UNVERIFIED_ENV` until owner applies `ops.sql` to live Supabase.
- **Cloud Worker Task 2 (`relay_core.h`):** Added 80 m Home Base voice culling (`K_VOICE=18`), 192 B + 32 B SHA-256 appearance cache replay on admission, `PlayerID` stale-lease eviction in full rooms, 3-tier QoS, and 0-alloc `expire()`. Verified `alloc_count=0` across 1,200 sends + 30-client disconnect/expire spikes (`.eod_1_4_harness/logs/relay_core_test.log`). Fresh read-only Evaluator returned `APPROVE_MILESTONE`; pushed in `967f6ca`.
- **Cloud Worker Task 3 (`update_manifest` + `dev_notice` + Monocypher 4.0.2):** Vendored portable CC0/BSD-2-Clause Monocypher 4.0.2 (RFC 8032 Ed25519), implemented fail-closed manifest/delta verifier and MOTD targeter/sanitizer (`passed=84 failed=0`, 0 warnings, `.eod_1_4_harness/logs/update_and_motd_core_test.log`). Fresh read-only Evaluator returned `APPROVE_MILESTONE`; pushed in `431ce2d`.
- **Cloud Worker Task 4 (`FR-2.10` Branding & Credits):** Removed third-party recomp credits from `runtime/ui/menu_screens.cpp` and `README.md`, standardized branding to Eve of Destruction PC / Remaster, renamed `EOD_RECOMP_VERSION` → `EOD_VERSION` (`0` forbidden hits across `runtime/`, `src/`, `tests/`, `README.md`, `CMakeLists.txt`; `catsandsoup/eod-recomp` URLs and `"PlayStation"` glyphs preserved). Fresh read-only Evaluator returned `APPROVE_MILESTONE`.

