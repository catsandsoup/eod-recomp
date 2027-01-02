# EOD v1.4 Multi-Agent Execution Ledger

- **Repository**: `catsandsoup/eod-recomp` (baseline commit `50cdf6e`, `VERSION: 1.3`)
- **Active Branch**: `v1.4`
- **Current Gate**: **ALL v1.4 MILESTONES (1.4.1–1.4.3c) APPROVED ON MACOS — READY FOR WINDOWS PC PASS & FINAL v1.4 RELEASE GATE**

## Milestone Status

| Slice | Scope | Status | Worker | Evaluator Verdict | Checkpoint Commit |
|---|---|---|---|---|---|
| `Phase 0` | Read-Only Audit, Seam Map, `MISMATCH` Register, Locked Schemas, `contract.json`, Pre-Impl Grill | `APPROVED_BY_OWNER` | Cloud Phase 0 Initializer | `APPROVED_BY_OWNER` (2027-01-02) | `961a83c` |
| `1.4.1` | Stability, Crash Fixes, Relay Promotion, Flight Recorder, Funnel Telemetry (`AC-01`–`AC-08`) | `DONE (MACOS_VERIFIED)` | Milestone 1.4.1 Worker + Retry 1 | `APPROVE_MILESTONE` (soak capped at 10.5m per owner) | `50daeae` |
| `1.4.2` | Signed Auto-Updater, Delta `content_files[]`, Dev VFS Stream, Branding, Chaos QA (`AC-09`–`AC-17`, `AC-67`, `AC-68`) | `DONE (MACOS_VERIFIED)` | Milestone 1.4.2 Worker + Retry 1 | `APPROVE_MILESTONE` | `fdfdaa8` |
| `1.4.3-trace` | Live MCP Offline Career Playthrough & Call-Graph Trace (`AC-72`) | `APPROVED_BY_OWNER` | Milestone 1.4.3-trace Worker + Owner 16m Eve Run | `APPROVE_MILESTONE` (Approved by Owner) | `b001e80` |
| `1.4.3a` | Retail Cap Lifts, Referee & Input Fixes (`AC-40`, `AC-51`) | `DONE (MACOS_VERIFIED)` | Milestone 1.4.3a Worker + Retry 1 | `APPROVE_MILESTONE` | `3410320` |
| `1.4.3b` | Native Career State, Server/Downloadable Saves, Offline Isolation & Home Base Sync (`AC-31`–`AC-39`, `AC-57`, `AC-58`) | `DONE (MACOS_VERIFIED)` | Milestone 1.4.3b Worker + Retry 1 | `APPROVE_MILESTONE` | `15ba90e` |
| `1.4.3c` | Eve Barrier, Paint/Cosmetics Busy-State, Proximity Voice, MOTD, `ops.sql`, HUD, Offline Restart Race & Hit-Target Name (`AC-18`–`AC-23`, `AC-41`–`AC-56`, `AC-59`, `AC-60`, `AC-68`, `AC-71`) | `DONE (MACOS_VERIFIED)` | Milestone 1.4.3c Worker + Retry 1 | `APPROVE_MILESTONE` | `milestone(1.4.3c)` |
| `1.4.3c (SQL)` | Cloud Worker Task 1: `tools/crash_server/ops.sql` + `tests/ops_sql_test.sh` (`AC-71` + Online Save Auth) | `UNVERIFIED_ENV` (`LOCAL_CI` PASS) | Cloud Worker (Task 1) | `APPROVE_MILESTONE` | `a69dd58` |
| `1.4.3 (Relay)` | Cloud Worker Task 2: `tools/relay/relay_core.h` + `tests/garage_relay_test.cpp` (80m voice cull, appearance cache, PlayerID eviction, 3-tier QoS, 0-alloc proof) | `DONE (RELAY_SUBLAYER)` | Cloud Worker (Task 2) | `APPROVE_MILESTONE` | `967f6ca` |
| `1.4.2 (Core)` | Cloud Worker Task 3: `src/update_manifest.*`, `src/dev_notice.*`, `third_party/monocypher/`, `tests/update_and_motd_core_test.cpp` | `DONE (CORE_SUBLAYER)` | Cloud Worker (Task 3) | `APPROVE_MILESTONE` | `431ce2d` |
| `1.4.2 (Brand)` | Cloud Worker Task 4: Terminology, Credits & `EOD_VERSION` cleanup (`FR-2.10`) | `DONE (BRAND_SUBLAYER)` | Cloud Worker (Task 4) | `APPROVE_MILESTONE` | `3d9e666` |
| `1.4 (Hardening)` | Adversarial Security & QA Hardening Pass (2 CRITICAL, 7 HIGH, 6 MEDIUM + Task 4 cleanup) | `DONE (CLOUD_HARDENED)` | Cloud Hardening Workers A/B/C | `APPROVE_MILESTONE` | `hardening(1.4-cloud)` |
| `v1.4 Release` | Delete `.eod_1_4_harness/`, bump `VERSION` `1.3` → `1.4`, Final Gate & Human Sign-Off | `PENDING` | — | `PENDING` | — |

## Phase 0 & Cloud Worker Notes
- **Phase 0:** 10 `MISMATCH` items logged verbatim in `.eod_1_4_harness/phase0_audit.md` (Section 1); 9 Pre-Implementation Grill decisions signed off in Section 6; pushed on `v1.4` (`961a83c`).
- **Cloud Worker Task 1 (`ops.sql`, `AC-71`):** Authored idempotent `tools/crash_server/ops.sql` and pure-bash throwaway Postgres 16 test `tests/ops_sql_test.sh`. Hardened with `pg_total_relation_size` caps & pruning (`ops.online_saves` 80 MB / 128 KB payload / 180 d, `ops.issues` 20 MB/40 MB), `owner`-only `delete_crashes` & `delete_online_save`, uniform `PT403` anti-oracle + rate-limited `fetch_online_save`, JSON `null` guards, `yanked` protection, SemVer 2.0 pre-release handling, and `>= 2` install reopen threshold (11/11 checks PASS, `.eod_1_4_harness/logs/AC-71.log`). Status remains `UNVERIFIED_ENV` until owner applies `ops.sql` to live Supabase.
- **Cloud Worker Task 2 (`relay_core.h`):** Added 80 m Home Base voice culling (`K_VOICE=18`, double-precision coords bounded to `<= 1e6f`), 192 B + 32 B SHA-256 appearance cache replay gated by `kMonthlyBytes`/Tier 3 budget/`kMaxReplayBurst=64`, authenticated 16 B `reconnect_secret` + 5 s stale-evict guard on `PlayerID`, admission-only 128-player slot allocation (`kNoSlot` eliminated for admitted players), 3-tier QoS, and 0-alloc `expire()` (`alloc_count=0`, `.eod_1_4_harness/logs/relay_core_test.log`).
- **Cloud Worker Task 3 (`update_manifest` + `dev_notice` + Monocypher):** Vendored portable CC0/BSD-2-Clause Monocypher (RFC 8032 Ed25519), hardened with anti-downgrade (`version > current_version` & `>= min_required_version`), pre-parse byte/depth/array caps (`check_json_limits`), Windows reserved device names/case-collision/overflow protection, and MOTD ImGui `##` + UTF-8/C1/Bidi + strict `cta_target` enforcement (`passed=186 failed=0`, `-Werror`, `.eod_1_4_harness/logs/update_and_motd_core_test.log`).
- **Cloud Worker Task 4 (`FR-2.10` Branding & Credits):** Removed third-party recomp credits from `runtime/ui/menu_screens.cpp` and `README.md`, added Opus & Monocypher attribution, moved `#ifndef EOD_VERSION` to file scope in `runtime/main.cpp`, renamed `EOD_RECOMP_VERSION` → `EOD_VERSION` (`0` forbidden hits; `catsandsoup/eod-recomp` URLs and `"PlayStation"` glyphs preserved). Fresh Read-Only Adversarial Evaluator returned `APPROVE_MILESTONE`.

