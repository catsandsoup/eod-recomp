#!/usr/bin/env python3
"""First-run Phantom modded car auto-generator (zero copyrighted disc assets in release).

Given the user's verified retail PS2 DATA/ directory and mods/ root, generates the
Phantom modded car profile locally (idempotent: no-op if already present).
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))


def ensure_phantom_mod(retail_data: Path, mods_root: Path) -> bool:
    """Build Phantom modded car locally from retail DATA/. Returns True if ready."""
    phantom_dir = mods_root / "phantom"
    marker = phantom_dir / "phantom_mod_ready.json"
    if marker.is_file():
        return True
    if not retail_data.is_dir():
        return False

    from build_mod_profiles import build_phantom_profile  # type: ignore

    phantom_dir.mkdir(parents=True, exist_ok=True)
    build_phantom_profile(retail_data, phantom_dir)
    marker.write_text(
        json.dumps({"mod_id": "phantom", "source": "local_iso_generated", "version": "1.0"}, indent=2),
        encoding="utf-8",
    )
    return True


def main() -> int:
    ap = argparse.ArgumentParser(description="Auto-generate Phantom modded car from verified PS2 DATA/")
    ap.add_argument("--data", type=Path, required=True, help="Path to extracted retail DATA/ directory")
    ap.add_argument("--mods", type=Path, required=True, help="Path to user mods/ directory")
    args = ap.parse_args()
    try:
        ok = ensure_phantom_mod(args.data, args.mods)
        if not ok:
            print("Phantom auto-gen skipped: retail DATA/ not found", file=sys.stderr)
            return 1
        print(f"Phantom modded car ready at {args.mods / 'phantom'}")
        return 0
    except Exception as exc:
        print(f"Phantom auto-gen failed: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
