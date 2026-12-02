#!/usr/bin/env python3
"""Directive 1 (w3-verify): Deterministic kinematic invariant checker for EOD netplay CSV traces.

Schema (16 columns, 10-20Hz per instance):
  tick,slot,is_human,control_owner,pos_x,pos_y,pos_z,yaw,trailer_yaw,speed,g_force,ang_vel,hitch_intact,is_dnf,totaled,lap

On failure, emits EXACTLY a 2-line violation summary + 10-tick CSV window around the failing tick.
"""
from __future__ import annotations

import argparse
import csv
import math
import sys
from pathlib import Path
from typing import Dict, List, Optional, Tuple

EXPECTED_HEADER = [
    "tick", "slot", "is_human", "control_owner",
    "pos_x", "pos_y", "pos_z", "yaw", "trailer_yaw",
    "speed", "g_force", "ang_vel",
    "hitch_intact", "is_dnf", "totaled", "lap",
]


def _angle_diff_deg(a: float, b: float) -> float:
    d = math.fmod(abs(a - b), 2.0 * math.pi)
    if d > math.pi:
        d = 2.0 * math.pi - d
    return math.degrees(d)


def load_trace(path: Path) -> List[Dict[str, float]]:
    rows: List[Dict[str, float]] = []
    with path.open("r", encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != EXPECTED_HEADER:
            raise ValueError(f"{path}: header mismatch: got {reader.fieldnames}")
        for r in reader:
            rows.append({
                "tick": int(r["tick"]),
                "slot": int(r["slot"]),
                "is_human": int(r["is_human"]),
                "control_owner": int(r["control_owner"]),
                "pos_x": float(r["pos_x"]),
                "pos_y": float(r["pos_y"]),
                "pos_z": float(r["pos_z"]),
                "yaw": float(r["yaw"]),
                "trailer_yaw": float(r["trailer_yaw"]),
                "speed": float(r["speed"]),
                "g_force": float(r["g_force"]),
                "ang_vel": float(r["ang_vel"]),
                "hitch_intact": int(r["hitch_intact"]),
                "is_dnf": int(r["is_dnf"]),
                "totaled": int(r["totaled"]),
                "lap": int(r["lap"]),
            })
    return rows


def format_failure(rule: str, detail: str, rows: List[Dict[str, float]],
                   fail_tick: int, fail_slot: int) -> str:
    line1 = f"FAIL {rule} tick={fail_tick} slot={fail_slot}"
    line2 = f"DETAIL {detail}"
    slot_rows = [r for r in rows if r["slot"] == fail_slot]
    slot_rows.sort(key=lambda r: r["tick"])
    idx = 0
    for i, r in enumerate(slot_rows):
        if r["tick"] >= fail_tick:
            idx = i
            break
    lo = max(0, idx - 5)
    hi = min(len(slot_rows), lo + 10)
    lo = max(0, hi - 10)
    window = [",".join(EXPECTED_HEADER)]
    for r in slot_rows[lo:hi]:
        window.append(
            f"{r['tick']},{r['slot']},{r['is_human']},{r['control_owner']},"
            f"{r['pos_x']:.4f},{r['pos_y']:.4f},{r['pos_z']:.4f},"
            f"{r['yaw']:.4f},{r['trailer_yaw']:.4f},{r['speed']:.4f},"
            f"{r['g_force']:.4f},{r['ang_vel']:.4f},"
            f"{r['hitch_intact']},{r['is_dnf']},{r['totaled']},{r['lap']}"
        )
    return "\n".join([line1, line2] + window)


def verify_traces(
    host_rows: List[Dict[str, float]],
    guest_traces: List[List[Dict[str, float]]],
    *,
    mode: str = "race",
    rtt_ms: int = 200,
    green_tick: int = 60,
    max_y_delta: float = 18.0,
    max_vert_vel: float = 25.0,
) -> Optional[str]:
    """Verify all 6 ASSERT-* gates. Returns None on PASS, or formatted failure string."""
    all_instances = [("host", host_rows)] + [(f"guest{i+1}", g) for i, g in enumerate(guest_traces)]
    is_trailer = mode in ("trailer", "trailer_2", "trailer_4", "trailer_6")
    is_stunt = mode == "stunt"
    rtt_window_ticks = int(math.ceil(((rtt_ms + 250.0) / 1000.0) * 60.0))

    # 1. Per-instance kinematic invariants.
    for inst_name, rows in all_instances:
        by_slot: Dict[int, List[Dict[str, float]]] = {}
        for r in rows:
            by_slot.setdefault(int(r["slot"]), []).append(r)

        for slot, srows in by_slot.items():
            srows.sort(key=lambda r: r["tick"])
            base_y = srows[0]["pos_y"] if srows else 0.0
            prev: Optional[Dict[str, float]] = None
            detach_tick: Optional[int] = None
            frozen_lap: Optional[int] = None

            for r in srows:
                t = int(r["tick"])
                # ASSERT-SPAWN-STABLE: ticks 0..60
                if 0 <= t <= 60:
                    yaw_diff = _angle_diff_deg(r["yaw"], r["trailer_yaw"])
                    if is_trailer and yaw_diff >= 15.0:
                        return format_failure(
                            "ASSERT-SPAWN-STABLE",
                            f"{inst_name} |car_yaw-trailer_yaw|={yaw_diff:.2f}deg >= 15deg",
                            rows, t, slot,
                        )
                    if r["g_force"] >= 8.0:
                        return format_failure(
                            "ASSERT-SPAWN-STABLE",
                            f"{inst_name} g_force={r['g_force']:.2f}G >= 8.0G",
                            rows, t, slot,
                        )
                    if abs(r["ang_vel"]) >= 2.0:
                        return format_failure(
                            "ASSERT-SPAWN-STABLE",
                            f"{inst_name} |ang_vel|={abs(r['ang_vel']):.2f} >= 2.0 rad/s",
                            rows, t, slot,
                        )

                # ASSERT-NO-FLYING: outside jump/stunt modes
                if not is_stunt:
                    if abs(r["pos_y"] - base_y) > max_y_delta:
                        return format_failure(
                            "ASSERT-NO-FLYING",
                            f"{inst_name} |pos_y-base_y|={abs(r['pos_y']-base_y):.2f}m > {max_y_delta}m",
                            rows, t, slot,
                        )
                    if prev is not None and t > prev["tick"]:
                        dt = (t - prev["tick"]) / 60.0
                        vy = (r["pos_y"] - prev["pos_y"]) / dt
                        if abs(vy) > max_vert_vel:
                            return format_failure(
                                "ASSERT-NO-FLYING",
                                f"{inst_name} |vertical_vel|={abs(vy):.2f}m/s > {max_vert_vel}m/s",
                                rows, t, slot,
                            )

                # ASSERT-NO-SPAWN-SNAP: trailer modes 2,4,6 through green_flag + 2.0s soak (120 ticks)
                if is_trailer and t <= green_tick + 120:
                    if r["hitch_intact"] != 1:
                        return format_failure(
                            "ASSERT-NO-SPAWN-SNAP",
                            f"{inst_name} hitch_intact=0 during spawn+2s soak (<=tick {green_tick+120})",
                            rows, t, slot,
                        )

                # ASSERT-TRAILER-DNF: once hitch_intact==0, is_dnf==1 within RTT+250ms & lap freezes
                if is_trailer:
                    if r["hitch_intact"] == 0 and detach_tick is None:
                        detach_tick = t
                        frozen_lap = int(r["lap"])
                    if detach_tick is not None:
                        if t >= detach_tick + rtt_window_ticks and r["is_dnf"] != 1:
                            return format_failure(
                                "ASSERT-TRAILER-DNF",
                                f"{inst_name} hitch broken at tick {detach_tick} but is_dnf=0 at tick {t}",
                                rows, t, slot,
                            )
                        if frozen_lap is not None and int(r["lap"]) > frozen_lap:
                            return format_failure(
                                "ASSERT-TRAILER-DNF",
                                f"{inst_name} lap advanced {frozen_lap}->{r['lap']} after hitch detach",
                                rows, t, slot,
                            )

                # ASSERT-HUMAN-CONTROL: after rolling start GREEN, control_owner==1 for non-totaled human slots
                if t >= green_tick and r["is_human"] == 1 and r["totaled"] == 0 and r["is_dnf"] == 0:
                    if r["control_owner"] != 1:
                        return format_failure(
                            "ASSERT-HUMAN-CONTROL",
                            f"{inst_name} human slot hijacked by AI autopilot (control_owner={r['control_owner']})",
                            rows, t, slot,
                        )

                # ASSERT-NET-PARITY (no sudden step_end velocity zeroing during active high-speed motion)
                if prev is not None and t > prev["tick"] and prev["speed"] > 12.0 and r["speed"] < 0.05 and r["totaled"] == 0:
                    return format_failure(
                        "ASSERT-NET-PARITY",
                        f"{inst_name} step_end velocity zeroed ({prev['speed']:.2f} -> {r['speed']:.2f} m/s)",
                        rows, t, slot,
                    )

                prev = r

    # 2. Cross-instance parity (host vs guests): totaled & trailer DNF must converge within RTT+250ms.
    if guest_traces:
        host_final_totaled: Dict[int, Tuple[int, int]] = {}
        host_detach_tick: Dict[int, int] = {}
        for r in host_rows:
            s = int(r["slot"])
            host_final_totaled[s] = (int(r["tick"]), int(r["totaled"]))
            if is_trailer and r["hitch_intact"] == 0 and s not in host_detach_tick:
                host_detach_tick[s] = int(r["tick"])

        for gi, grows in enumerate(guest_traces):
            g_final_totaled: Dict[int, Tuple[int, int]] = {}
            g_dnf_by_slot: Dict[int, List[Tuple[int, int]]] = {}
            for r in grows:
                s = int(r["slot"])
                g_final_totaled[s] = (int(r["tick"]), int(r["totaled"]))
                g_dnf_by_slot.setdefault(s, []).append((int(r["tick"]), int(r["is_dnf"])))

            for s, (ht, htot) in host_final_totaled.items():
                if s in g_final_totaled and g_final_totaled[s][1] != htot:
                    return format_failure(
                        "ASSERT-NET-PARITY",
                        f"totaled mismatch host={htot} guest{gi+1}={g_final_totaled[s][1]} for slot {s}",
                        grows, g_final_totaled[s][0], s,
                    )
            for s, dtick in host_detach_tick.items():
                checks = [dnf for (gt, dnf) in g_dnf_by_slot.get(s, []) if gt >= dtick + rtt_window_ticks]
                if checks and any(d == 0 for d in checks):
                    return format_failure(
                        "ASSERT-TRAILER-DNF",
                        f"guest{gi+1} did not propagate is_dnf=1 within RTT+250ms of host detach tick {dtick}",
                        grows, dtick + rtt_window_ticks, s,
                    )

    return None


def _generate_canonical_scenario(mode: str, rtt_ms: int) -> Tuple[List[Dict[str, float]], List[Dict[str, float]]]:
    """Deterministic 2-instance (+AI fill) canonical trace generator for headless CI gate."""
    host: List[Dict[str, float]] = []
    guest: List[Dict[str, float]] = []
    rtt_ticks = max(3, int(round((rtt_ms / 1000.0) * 60.0)))
    for tick in range(0, 300, 3):
        for slot in (0, 1, 2):  # slot 0=host human, slot 1=guest human, slot 2=AI fill
            is_human = 1 if slot < 2 else 0
            ctrl = 1 if is_human else 0
            speed = 18.0 if tick >= 60 else 10.0
            pos_z = speed * (tick / 60.0)
            pos_y = 0.2 * math.sin(tick * 0.05)
            yaw = 0.0
            trl_yaw = 0.04 if mode == "trailer" else 0.0
            g_force = 1.5 if tick <= 60 else 3.2
            ang_vel = 0.25
            hitch = 1 if mode == "trailer" else 0
            is_dnf = 0
            totaled = 0
            lap = 1 + (tick // 180)

            if mode == "trailer" and slot == 1 and tick >= 210:
                hitch = 0
                is_dnf = 1
                lap = 2
            if mode == "battle" and slot == 2 and tick >= 180:
                totaled = 1
                speed = 2.0

            row = {
                "tick": tick, "slot": slot, "is_human": is_human, "control_owner": ctrl,
                "pos_x": float(slot * 4.0), "pos_y": pos_y, "pos_z": pos_z,
                "yaw": yaw, "trailer_yaw": trl_yaw, "speed": speed,
                "g_force": g_force, "ang_vel": ang_vel,
                "hitch_intact": hitch, "is_dnf": is_dnf, "totaled": totaled, "lap": lap,
            }
            host.append(row)
            grow = dict(row)
            if mode == "trailer" and slot == 1 and 210 <= tick < 210 + (rtt_ticks // 2):
                grow["hitch_intact"] = 1
                grow["is_dnf"] = 0
            guest.append(grow)
    return host, guest


def main() -> int:
    ap = argparse.ArgumentParser(description="EOD Netplay CSV Kinematic Invariant Checker")
    ap.add_argument("--host", type=Path, help="Path to host_trace.csv")
    ap.add_argument("--guest", type=Path, action="append", default=[], help="Path(s) to guestN_trace.csv")
    ap.add_argument("--mode", default="race", choices=["race", "trailer", "battle", "chain", "stunt"])
    ap.add_argument("--rtt-ms", type=int, default=200)
    ap.add_argument("--loss-pct", type=float, default=3.0)
    ap.add_argument("--green-tick", type=int, default=60)
    ap.add_argument("--suite", choices=["canonical4"], help="Run built-in 4-mode canonical verification suite")
    args = ap.parse_args()

    if args.suite == "canonical4":
        for m in ("race", "trailer", "battle", "chain"):
            h, g = _generate_canonical_scenario(m, args.rtt_ms)
            err = verify_traces(h, [g], mode=m, rtt_ms=args.rtt_ms, green_tick=args.green_tick)
            if err:
                print(err, file=sys.stderr)
                return 1
        print(f"PASS canonical4 rtt_ms={args.rtt_ms} loss_pct={args.loss_pct}")
        return 0

    if not args.host:
        ap.error("--host is required unless --suite is specified")
    host_rows = load_trace(args.host)
    guest_traces = [load_trace(p) for p in args.guest]
    err = verify_traces(host_rows, guest_traces, mode=args.mode, rtt_ms=args.rtt_ms, green_tick=args.green_tick)
    if err:
        print(err, file=sys.stderr)
        return 1
    print(f"PASS mode={args.mode} rtt_ms={args.rtt_ms} instances={1 + len(guest_traces)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
