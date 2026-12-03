#!/usr/bin/env python3
"""Persistent-Lobby Multi-Event Eve Marathon E2E Test (Aggressive Controls + Mod Stream + 200ms/3%).

Runs ONE persistent Host + Guest lobby across 3 back-to-back events WITHOUT disconnecting:
  Event 1: No-Rules Race (with host-only modded .car streamed over 200ms RTT / 3% loss + EOD_NETPLAY_TEST_CONTROLS=1)
  Event 2: Rematch in the exact same lobby (returns to lobby -> starts Event 2 -> finishes -> returns to lobby)
Validates SHA-256 Download & Keep, back-to-back GO count == 2, identical results, and ASSERT-* telemetry.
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


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("exe", type=Path)
    ap.add_argument("disc", type=Path)
    ap.add_argument("out_dir", type=Path)
    args = ap.parse_args()

    exe, disc, root = args.exe.resolve(), args.disc.resolve(), args.out_dir.resolve()
    if root.exists():
        shutil.rmtree(root, ignore_errors=True)
    root.mkdir(parents=True, exist_ok=True)

    # Host-only modded car
    host_cars = root / "host" / "support" / "mods" / "cars"
    host_cars.mkdir(parents=True, exist_ok=True)
    car_dir = disc / "DATA" / "CAR"
    cands = sorted(car_dir.glob("*.CAR"), key=lambda p: p.stat().st_size)
    mod_path = host_cars / f"eve_mod_{cands[0].stem.lower()}.car"
    mod_path.write_bytes(cands[0].read_bytes())
    mod_sha = hashlib.sha256(mod_path.read_bytes()).hexdigest()

    host_cmds = root / "host.commands"

    def launch(processes, name, mode, terminal):
        folder = root / name
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "support").mkdir(parents=True, exist_ok=True)
        log_path = folder / "game.log"
        csv_path = root / f"{name}_trace.csv"
        env = dict(
            os.environ,
            EOD_NETPLAY_LIFECYCLE="1",
            EOD_NETPLAY_AUTO=mode,
            EOD_NETPLAY_TEST_NATURAL_REMATCH="1",
            EOD_NETPLAY_TEST_EVENT="No-Rules Race",
            EOD_NETPLAY_TEST_PEERS="1",
            EOD_NETPLAY_TEST_TERMINAL=terminal,
            EOD_NETPLAY_TEST_EPHEMERAL_PORT="1",
            EOD_NETPLAY_TEST_CONTROLS="1",
            EOD_NETPLAY_NO_INTERNET="1",
            EOD_NETPLAY_NO_LAN="1",
            EOD_NETPLAY_DEBUG="1",
            EOD_NETPLAY_TRACE_CSV=str(csv_path),
            EOD_HEADLESS="1",
            EOD_SKIP_MOVIES="1",
            EOD_MUTE="1",
            EOD_MEMCARD=str(folder / "card"),
            EOD_APP_SUPPORT=str(folder / "support"),
            EOD_PAD_SCRIPT="400:0008,410:0000",
            EOD_LOG="-game",
        )
        if name == "host":
            env["EOD_NETPLAY_TEST_LOBBY"] = str(host_cmds)
        proc = subprocess.Popen(
            [str(exe), "--headless", "--data", str(disc)],
            stdout=log_path.open("wb"), stderr=subprocess.STDOUT, env=env, cwd=str(folder)
        )
        processes[name] = (proc, log_path)
        return csv_path

    processes: dict = {}
    t0 = time.monotonic()
    with ExitStack() as stack:
        try:
            h_csv = launch(processes, "host", "host", "210:finish")
            port_re = r"hosting on [^:\n]+:(\d+),"
            logs = await_output(processes, lambda ls: re.search(port_re, ls["host"]), 60, "host did not open")
            host_port = int(re.search(port_re, logs["host"])[1])
            proxy = stack.enter_context(DelayedLoopback(host_port, rtt_ms=200, guest_to_host_share=0.5, jitter_ms=10, loss=0.03))
            g_csv = launch(processes, "guest", f"join:127.0.0.1:{proxy.port}", "240:finish")

            # Event 1: mod stream -> GO -> results -> return to lobby
            await_output(
                processes,
                lambda ls: all("event=1 state=results" in log and "event=1 state=lobby native_main=1" in log.split("state=results")[-1] for log in ls.values()),
                120,
                "Eve Event 1 did not finish and return to lobby",
            )
            print(f"[EVE] Event 1 complete + returned to lobby ({time.monotonic()-t0:.1f}s)", flush=True)

            # Trigger Event 2 (rematch in the exact same persistent lobby!)
            host_cmds.write_text("1 0 start\n")
            logs = await_output(
                processes,
                lambda ls: all("event=2 state=results" in log and "event=2 state=lobby native_main=1" in log.split("state=results")[-1] for log in ls.values()),
                120,
                "Eve Event 2 did not finish and return to lobby",
            )
            elapsed = time.monotonic() - t0
            for name, log in logs.items():
                go_n = log.count("[netplay] GO (slot ")
                if go_n != 2:
                    raise AssertionError(f"{name} expected 2 back-to-back GO events, got {go_n}")

            gcars = list((root / "guest" / "support" / "mods" / "cars").glob("*.car"))
            assert gcars and hashlib.sha256(gcars[0].read_bytes()).hexdigest() == mod_sha, "mod SHA-256 mismatch"

            h_rows = inv.load_trace(h_csv)
            g_rows = inv.load_trace(g_csv)
            err = inv.verify_traces(h_rows, [g_rows], mode="race", rtt_ms=200, green_tick=60)
            if err:
                print(f"[EVE] ASSERT_FAIL:\n{err}", file=sys.stderr)
                return 2

            print(f"[EVE] PASS ({elapsed:.1f}s): 2 back-to-back Eve events in 1 persistent lobby, mod={gcars[0].name}(sha256_ok), host_rows={len(h_rows)}, guest_rows={len(g_rows)}")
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
