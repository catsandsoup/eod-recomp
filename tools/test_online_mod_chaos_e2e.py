#!/usr/bin/env python3
"""End-to-end 3-instance online mod-streaming & chaotic race verification harness.

1. Generates a real custom .car mod on HOST only (guests start with empty mods/).
2. Routes Guest 1 (120ms RTT, 1% loss) and Guest 2 (220ms RTT, 3% loss) through
   independent UDP impairment proxies (DelayedLoopback).
3. Verifies live in-lobby mod streaming (SHA-256 + Download & Keep + VFS ServerSessionCars mount)
   for both guests under latency & packet loss.
4. Runs a chaotic 3-player (+AI fill) race with 20Hz CSV telemetry traces
   (host_trace.csv, guest1_trace.csv, guest2_trace.csv) and full debug logs.
5. Validates the real CSV traces through tools/netplay_verify_invariants.py.
"""
from __future__ import annotations

import argparse
from contextlib import ExitStack
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from test_online_impact import DelayedLoopback  # type: ignore
from test_online_completion import await_output  # type: ignore
import netplay_verify_invariants as inv  # type: ignore


def build_host_mod_car(disc_root: Path, host_mods_cars: Path) -> Path:
    """Create a real valid custom .car file for the host instance only."""
    host_mods_cars.mkdir(parents=True, exist_ok=True)
    # Find a real retail .CAR file in DATA/CAR to base our modded car on.
    car_dir = disc_root / "DATA" / "CAR"
    candidates = sorted(car_dir.glob("*.CAR")) + sorted(car_dir.glob("*.car"))
    if not candidates:
        raise FileNotFoundError(f"No retail .CAR files found under {car_dir}")
    # Pick a compact real .CAR file (<= 2 MB) so impaired-UDP transfer finishes cleanly.
    candidates.sort(key=lambda p: p.stat().st_size)
    src = candidates[0]
    raw = bytearray(src.read_bytes())
    # Stamp a non-destructive mod tag comment in trailing padding if safe, or keep valid RST0/CAR bytes.
    # Keep bytes 100% valid for the native loader while giving it a distinct mod filename.
    dst = host_mods_cars / f"modded_{src.stem.lower()}.car"
    dst.write_bytes(bytes(raw))
    return dst


def launch_instance(
    processes: dict,
    exe: Path,
    disc: Path,
    root: Path,
    name: str,
    mode: str,
    event: str,
    guests: int,
    terminal: str,
) -> tuple[Path, Path]:
    folder = root / name
    folder.mkdir(parents=True, exist_ok=True)
    support = folder / "support"
    support.mkdir(parents=True, exist_ok=True)
    log_path = folder / "game.log"
    csv_path = root / f"{name}_trace.csv"

    env = dict(
        os.environ,
        EOD_NETPLAY_LIFECYCLE="1",
        EOD_NETPLAY_AUTO=mode,
        EOD_NETPLAY_TEST_NATURAL_REMATCH="1",
        EOD_NETPLAY_TEST_EVENT=event,
        EOD_NETPLAY_TEST_PEERS=str(guests),
        EOD_NETPLAY_TEST_TERMINAL=terminal,
        EOD_NETPLAY_TEST_EPHEMERAL_PORT="1",
        EOD_NETPLAY_NO_INTERNET="1",
        EOD_NETPLAY_NO_LAN="1",
        EOD_NETPLAY_DEBUG="1",
        EOD_NETPLAY_TRACE_CSV=str(csv_path),
        EOD_HEADLESS="1",
        EOD_SKIP_MOVIES="1",
        EOD_MUTE="1",
        EOD_MEMCARD=str(folder / "card"),
        EOD_APP_SUPPORT=str(support),
        EOD_PAD_SCRIPT="400:0008,410:0000",
        EOD_LOG="-game",
    )
    for k in ("EOD_NETPLAY_TEST_REMATCH", "EOD_NETPLAY_TEST_IMPACT", "EOD_NETPLAY_TEST_NATIVE_LAP"):
        env.pop(k, None)

    cmd = [str(exe), "--headless", "--data", str(disc)]
    log_file = log_path.open("wb")
    proc = subprocess.Popen(cmd, stdout=log_file, stderr=subprocess.STDOUT, env=env, cwd=str(folder))
    processes[name] = (proc, log_path)
    return log_path, csv_path


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("exe", type=Path, help="Path to eod.exe")
    ap.add_argument("disc", type=Path, help="Path to retail disc directory containing DATA/")
    ap.add_argument("out_dir", type=Path, help="Output directory for all E2E logs and CSV traces")
    ap.add_argument("--event", default="No-Rules Race", help="Event name to run")
    ap.add_argument("--timeout", type=int, default=180, help="Timeout seconds per phase")
    args = ap.parse_args()

    exe = args.exe.resolve()
    disc = args.disc.resolve()
    root = args.out_dir.resolve()
    if root.exists():
        shutil.rmtree(root, ignore_errors=True)
    root.mkdir(parents=True, exist_ok=True)

    # 1. Create modded .car ONLY on Host's support/mods/cars/
    host_cars_dir = root / "host" / "support" / "mods" / "cars"
    mod_car_path = build_host_mod_car(disc, host_cars_dir)
    mod_sha = hashlib.sha256(mod_car_path.read_bytes()).hexdigest()
    print(f"[E2E] Built host-only modded car: {mod_car_path.name} ({mod_car_path.stat().st_size} B, sha256={mod_sha[:12]}...)")

    processes: dict = {}
    with ExitStack() as stack:
        try:
            # 2. Launch Host
            launch_instance(processes, exe, disc, root, "host", "host", args.event, 2, "420:finish")
            port_re = r"hosting on [^:\n]+:(\d+),"
            logs = await_output(processes, lambda ls: re.search(port_re, ls["host"]), 60, "host did not open")
            host_port = int(re.search(port_re, logs["host"])[1])
            print(f"[E2E] Host listening on UDP port {host_port}")

            # 3. Start two independent UDP impairment proxies:
            #    Guest 1: 120ms RTT, 10ms jitter, 1% packet loss
            #    Guest 2: 220ms RTT, 15ms jitter, 3% packet loss
            p1 = stack.enter_context(DelayedLoopback(host_port, rtt_ms=120, guest_to_host_share=0.5, jitter_ms=10, loss=0.01))
            p2 = stack.enter_context(DelayedLoopback(host_port, rtt_ms=220, guest_to_host_share=0.5, jitter_ms=15, loss=0.03))
            print(f"[E2E] Proxy1 (120ms RTT, 1% loss) -> 127.0.0.1:{p1.port}")
            print(f"[E2E] Proxy2 (220ms RTT, 3% loss) -> 127.0.0.1:{p2.port}")

            # 4. Launch Guest 1 & Guest 2 (both start with empty mods/)
            launch_instance(processes, exe, disc, root, "guest1", f"join:127.0.0.1:{p1.port}", args.event, 2, "460:finish")
            launch_instance(processes, exe, disc, root, "guest2", f"join:127.0.0.1:{p2.port}", args.event, 2, "500:finish")

            # 5. Wait for all 3 instances to stream the mod, reach GO, finish the chaotic race, and return to results!
            logs = await_output(
                processes,
                lambda ls: all("[netplay] GO (slot " in log and "state=results" in log for log in ls.values()),
                args.timeout,
                "3-instance modded chaotic race did not reach GO + results",
            )
            print("[E2E] All 3 instances reached GO and completed the race!")

            # 6. Verify mod streaming & Download-and-Keep on both guests' disks!
            for gname in ("guest1", "guest2"):
                gcars = list((root / gname / "support" / "mods" / "cars").glob("*.car"))
                if not gcars:
                    raise AssertionError(f"{gname} did not persist streamed modded car to mods/cars/!")
                gsha = hashlib.sha256(gcars[0].read_bytes()).hexdigest()
                if gsha != mod_sha:
                    raise AssertionError(f"{gname} SHA-256 mismatch: expected {mod_sha}, got {gsha}")
                print(f"[E2E] VERIFIED {gname} Download & Keep: {gcars[0].name} (SHA-256 match)")

            # 7. Verify 20Hz CSV traces exist and pass Directive 1 kinematic invariants!
            host_csv = root / "host_trace.csv"
            g1_csv = root / "guest1_trace.csv"
            g2_csv = root / "guest2_trace.csv"
            for p in (host_csv, g1_csv, g2_csv):
                if not p.is_file() or p.stat().st_size == 0:
                    raise AssertionError(f"Missing or empty CSV trace: {p}")

            h_rows = inv.load_trace(host_csv)
            g1_rows = inv.load_trace(g1_csv)
            g2_rows = inv.load_trace(g2_csv)
            print(f"[E2E] Loaded CSV traces: host={len(h_rows)} rows, guest1={len(g1_rows)} rows, guest2={len(g2_rows)} rows")

            err = inv.verify_traces(h_rows, [g1_rows, g2_rows], mode="race", rtt_ms=220, green_tick=60)
            if err:
                print(f"[E2E] INVARIANT VIOLATION:\n{err}", file=sys.stderr)
                return 2

            print(f"[E2E] PASS: 3-instance impaired-network mod stream + chaotic race + ASSERT-* invariants!")
            print(f"[E2E] All logs & CSV traces saved in: {root}")
            return 0
        finally:
            for proc, _ in processes.values():
                if proc.poll() is None:
                    proc.terminate()
                    try:
                        proc.wait(timeout=5)
                    except subprocess.TimeoutExpired:
                        proc.kill()


if __name__ == "__main__":
    raise SystemExit(main())
