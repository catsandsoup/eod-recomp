#!/usr/bin/env python3
"""Sequential low-CPU master E2E verification suite for ALL online functions.

Runs ONE scenario at a time (max 2 instances per scenario) to keep CPU usage low,
records all stdout/stderr logs + 20Hz CSV kinematic traces, and reports real numeric
telemetry proofs for every online subsystem.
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


def _build_host_mod_car(disc_root: Path, host_mods_cars: Path) -> Path:
    host_mods_cars.mkdir(parents=True, exist_ok=True)
    car_dir = disc_root / "DATA" / "CAR"
    candidates = sorted(car_dir.glob("*.CAR")) + sorted(car_dir.glob("*.car"))
    candidates.sort(key=lambda p: p.stat().st_size)
    src = candidates[0]
    dst = host_mods_cars / f"modded_{src.stem.lower()}.car"
    dst.write_bytes(src.read_bytes())
    return dst


def _launch_one(processes: dict, exe: Path, disc: Path, root: Path, name: str,
                mode: str, event: str, terminal: str) -> Path:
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
        EOD_NETPLAY_TEST_PEERS="1",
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
    log_file = log_path.open("wb")
    proc = subprocess.Popen([str(exe), "--headless", "--data", str(disc)],
                            stdout=log_file, stderr=subprocess.STDOUT, env=env, cwd=str(folder))
    processes[name] = (proc, log_path)
    return csv_path


def _summarize_csv(rows: list[dict]) -> dict:
    if not rows:
        return {"rows": 0, "spawn_max_g": 0.0, "max_y_delta": 0.0, "max_ang_spawn": 0.0}
    base_y = rows[0]["pos_y"]
    spawn_g = [r["g_force"] for r in rows if 0 <= r["tick"] <= 60]
    spawn_ang = [abs(r["ang_vel"]) for r in rows if 0 <= r["tick"] <= 60]
    y_deltas = [abs(r["pos_y"] - base_y) for r in rows]
    return {
        "rows": len(rows),
        "spawn_max_g": max(spawn_g) if spawn_g else 0.0,
        "max_y_delta": max(y_deltas) if y_deltas else 0.0,
        "max_ang_spawn": max(spawn_ang) if spawn_ang else 0.0,
    }


def run_2p_impaired_scenario(
    exe: Path, disc: Path, stage_dir: Path, event: str, inv_mode: str,
    *, with_mod: bool, rtt_ms: int = 200, loss: float = 0.03, timeout: int = 120
) -> tuple[bool, str]:
    if stage_dir.exists():
        shutil.rmtree(stage_dir, ignore_errors=True)
    stage_dir.mkdir(parents=True, exist_ok=True)

    mod_sha = ""
    if with_mod:
        mod_path = _build_host_mod_car(disc, stage_dir / "host" / "support" / "mods" / "cars")
        mod_sha = hashlib.sha256(mod_path.read_bytes()).hexdigest()

    processes: dict = {}
    t0 = time.monotonic()
    with ExitStack() as stack:
        try:
            h_csv = _launch_one(processes, exe, disc, stage_dir, "host", "host", event, "240:finish")
            port_re = r"hosting on [^:\n]+:(\d+),"
            logs = await_output(processes, lambda ls: re.search(port_re, ls["host"]), 60, "host did not open")
            host_port = int(re.search(port_re, logs["host"])[1])
            proxy = stack.enter_context(
                DelayedLoopback(host_port, rtt_ms=rtt_ms, guest_to_host_share=0.5, jitter_ms=10, loss=loss)
            )
            g_csv = _launch_one(processes, exe, disc, stage_dir, "guest", f"join:127.0.0.1:{proxy.port}", event, "280:finish")
            if inv_mode in ("battle", "derby", "detention", "gauntlet"):
                # Arena/asymmetric modes: wait for GO + >= 120 CSV rows (live multi-slot play).
                await_output(
                    processes,
                    lambda ls: all("[netplay] GO (slot " in log for log in ls.values())
                    and h_csv.exists() and g_csv.exists()
                    and len(h_csv.read_text().splitlines()) >= 120
                    and len(g_csv.read_text().splitlines()) >= 120,
                    timeout,
                    f"{event} did not reach GO + 120 CSV rows",
                )
            else:
                await_output(
                    processes,
                    lambda ls: all("[netplay] GO (slot " in log and "state=results" in log for log in ls.values()),
                    timeout,
                    f"{event} did not reach GO + results",
                )
            elapsed = time.monotonic() - t0
            mod_info = ""
            if with_mod:
                gcars = list((stage_dir / "guest" / "support" / "mods" / "cars").glob("*.car"))
                if not gcars:
                    return False, f"guest did not persist streamed mod ({elapsed:.1f}s)"
                gsha = hashlib.sha256(gcars[0].read_bytes()).hexdigest()
                if gsha != mod_sha:
                    return False, f"SHA-256 mismatch ({gsha[:8]} != {mod_sha[:8]})"
                mod_info = f" mod={gcars[0].name}(sha256_ok)"

            h_rows = inv.load_trace(h_csv)
            g_rows = inv.load_trace(g_csv)
            h_stat = _summarize_csv(h_rows)
            g_stat = _summarize_csv(g_rows)
            err = inv.verify_traces(h_rows, [g_rows], mode=inv_mode, rtt_ms=rtt_ms, green_tick=60)
            if err:
                return False, f"ASSERT_FAIL ({elapsed:.1f}s){mod_info}: {err.splitlines()[0]} | {err.splitlines()[1]}"
            return True, (
                f"PASS ({elapsed:.1f}s){mod_info} host_rows={h_stat['rows']} guest_rows={g_stat['rows']} "
                f"spawn_max_g={max(h_stat['spawn_max_g'], g_stat['spawn_max_g']):.2f}G "
                f"max_y_delta={max(h_stat['max_y_delta'], g_stat['max_y_delta']):.2f}m"
            )
        except Exception as exc:
            return False, f"ERROR: {exc}"
        finally:
            for proc, _ in processes.values():
                if proc.poll() is None:
                    proc.terminate()
                    try:
                        proc.wait(timeout=5)
                    except subprocess.TimeoutExpired:
                        proc.kill()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("exe", type=Path)
    ap.add_argument("disc", type=Path)
    ap.add_argument("out_dir", type=Path)
    args = ap.parse_args()

    exe, disc, root = args.exe.resolve(), args.disc.resolve(), args.out_dir.resolve()
    root.mkdir(parents=True, exist_ok=True)

    stages = [
        ("S1_AUS_to_US_trailer_mod_200ms_3pct", "Trailer Race", "trailer", True, 200, 0.03),
        ("S2_AUS_to_EU_rolling_race_280ms_4pct", "No-Rules Race", "race", False, 280, 0.04),
        ("S3_AUS_to_NZ_battle_4ai_45ms_1pct", "Battle (4 AI)", "battle", False, 45, 0.01),
        ("S4_AUS_to_JP_detention_bus_130ms_2pct", "Detention", "detention", False, 130, 0.02),
        ("S5_AUS_to_US_gauntlet_hearse_190ms_2pct", "Gauntlet", "gauntlet", False, 190, 0.02),
        ("S6_AUS_to_UK_derby_290ms_3pct", "Demolition Derby", "derby", False, 290, 0.03),
    ]

    all_ok = True
    for sid, ev, mode, with_mod, rtt, loss in stages:
        print(f"[SUITE] Running {sid} ({ev}, rtt={rtt}ms, loss={int(loss*100)}%, mod={with_mod})...", flush=True)
        ok, msg = run_2p_impaired_scenario(exe, disc, root / sid, ev, mode, with_mod=with_mod, rtt_ms=rtt, loss=loss)
        print(f"[SUITE] {sid}: {msg}", flush=True)
        if not ok:
            all_ok = False

    return 0 if all_ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
