# EOD recomp: agent rules
Audience: LLM agents only. The owner does not read docs.

## Goals (owner-set, 2026-12-12). Anything outside these needs the owner's OK.
1. An ultra-performant PC port that runs on any Vulkan 1.3-class GPU.
2. A modern, optimized UI that covers every game function: cheats, mods, online play, local multiplayer and career.
3. Online play.

Graphics upgrades (remaster/modern look) are postponed. The renderer stays Native Plume Classic.
Do not invent priority orderings or "blocks X" gates. If priority is unclear, ask the owner.

## Talking to the owner
- Give TLDR answers in plain English. No jargon walls.
- Ask before big or irreversible choices.

## Testing
- Test fullscreen with audio, not headless. Visual and audio checks happen in the real game window.
- Unit tests and ctests are fine to keep, but a test must earn its place.
- Throwaway test scripts, captures and logs get deleted once used.

## Docs
- Write docs only for LLM agents: dense, with file:line references, addresses and invariants. No prose for humans.
- Add a doc only when the code can't carry the information (a comment beside the code is preferred).
- Delete docs once they are obsolete or used up.
- Old docs, including the former MASTER_SPEC, decomp ledgers and renderer specs, are removed from the tree. They are recoverable with `git show docs-archive:docs/<NAME>.md` (tag `docs-archive` = ac4d471). Code comments that cite `docs/*.md` refer to that tag.
- Kept docs: `docs/` modding docs served by `tools/eod_mcp/content.py` DOCS, `docs/img/` (README screenshots), and `dist/*.md` (read by `.github/workflows/release.yml` and `tools/publish_release.sh`).

## Working
- Work autonomously; verify with builds, ctests and live runs rather than self-assessment. Split big work across parallel sessions/subagents with separate file ownership and one shared `build/`.
- Static analysis before live runs: find every affected site in the code first, then launch once.
- Before reading code, run `git status --short` and `git diff --stat`. Then read only the line ranges you need; no bulk reads of `gen/rec_*.c`.
- Commit only when the owner asks.
- A subagent runs at most ~45 min or ~200k tokens. Split the work, and after a limit resume delta-only.
- Byte parity for decomp work: `EOD_DIFF=1` (`runtime/core/diff_harness.cpp`).
