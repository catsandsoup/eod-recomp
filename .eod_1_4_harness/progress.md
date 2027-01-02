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
| `v1.4 Release` | Delete `.eod_1_4_harness/`, bump `VERSION` `1.3` → `1.4`, Final Gate & Human Sign-Off | `PENDING` | — | `PENDING` | — |

## Phase 0 Notes & Dead Ends
- 10 `MISMATCH` items logged verbatim in `.eod_1_4_harness/phase0_audit.md` (Section 1).
- Live Supabase (`eod-crash-reports`) inspected read-only: identified `ucrtbase.dll!strlen+0x10` receiving inline SSO `"Opponent"` (`0x746e656e6f70704f`) in `eod.exe+0x38e69a0`, OBS/RTSS Vulkan layer crash in `eod.exe+0x3e91211`, Paint Studio `0xC00` stride copy AV in `eod.exe+0x1d4db02`, confirmed `GarageAskRepair` (`0x003761E8`) `-1` panic on disk, and pinpointed macOS `MVKImagePlane::initSubresources` `SIGABRT` to `gs::hw::draw_overlay` → `vkgs::Context::CreateTexture2D`.
- No source, CMake, SQL, or doc files modified; no builds or MCP runs attempted in headless cloud sandbox.
