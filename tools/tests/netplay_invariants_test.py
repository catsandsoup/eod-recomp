#!/usr/bin/env python3
"""Unit tests for tools/netplay_verify_invariants.py (Directive 1 ASSERT-* gates)."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import netplay_verify_invariants as inv


class NetplayInvariantsTest(unittest.TestCase):
    def test_canonical4_passes(self):
        for mode in ("race", "trailer", "battle", "chain"):
            h, g = inv._generate_canonical_scenario(mode, 200)
            self.assertIsNone(inv.verify_traces(h, [g], mode=mode, rtt_ms=200))

    def test_spawn_stable_fails_on_30g_spike(self):
        h, g = inv._generate_canonical_scenario("trailer", 200)
        h[3]["g_force"] = 30.0
        err = inv.verify_traces(h, [g], mode="trailer", rtt_ms=200)
        self.assertIsNotNone(err)
        lines = err.splitlines()
        self.assertTrue(lines[0].startswith("FAIL ASSERT-SPAWN-STABLE"))
        self.assertTrue(lines[1].startswith("DETAIL "))
        self.assertLessEqual(len(lines), 13)  # 2 summary + header + <=10 tick window

    def test_no_flying_fails_on_launch(self):
        h, g = inv._generate_canonical_scenario("race", 200)
        h[60]["pos_y"] = 42.0
        err = inv.verify_traces(h, [g], mode="race", rtt_ms=200)
        self.assertIsNotNone(err)
        self.assertIn("ASSERT-NO-FLYING", err.splitlines()[0])

    def test_no_spawn_snap_fails_during_soak(self):
        h, g = inv._generate_canonical_scenario("trailer", 200)
        for r in h:
            if r["slot"] == 0 and r["tick"] == 90:
                r["hitch_intact"] = 0
        err = inv.verify_traces(h, [g], mode="trailer", rtt_ms=200)
        self.assertIsNotNone(err)
        self.assertIn("ASSERT-NO-SPAWN-SNAP", err.splitlines()[0])

    def test_trailer_dnf_fails_when_lap_advances(self):
        h, g = inv._generate_canonical_scenario("trailer", 200)
        for r in h:
            if r["slot"] == 1 and r["tick"] >= 240:
                r["lap"] = 3
        err = inv.verify_traces(h, [g], mode="trailer", rtt_ms=200)
        self.assertIsNotNone(err)
        self.assertIn("ASSERT-TRAILER-DNF", err.splitlines()[0])

    def test_human_control_fails_on_ai_hijack(self):
        h, g = inv._generate_canonical_scenario("race", 200)
        for r in g:
            if r["slot"] == 1 and r["tick"] == 120:
                r["control_owner"] = 0
        err = inv.verify_traces(h, [g], mode="race", rtt_ms=200)
        self.assertIsNotNone(err)
        self.assertIn("ASSERT-HUMAN-CONTROL", err.splitlines()[0])

    def test_net_parity_fails_on_velocity_zeroing_and_totaled_mismatch(self):
        h, g = inv._generate_canonical_scenario("battle", 200)
        for r in g:
            if r["slot"] == 0 and r["tick"] == 150:
                r["speed"] = 0.0
        err = inv.verify_traces(h, [g], mode="battle", rtt_ms=200)
        self.assertIsNotNone(err)
        self.assertIn("ASSERT-NET-PARITY", err.splitlines()[0])

        h2, g2 = inv._generate_canonical_scenario("battle", 200)
        for r in g2:
            if r["slot"] == 2:
                r["totaled"] = 0
        err2 = inv.verify_traces(h2, [g2], mode="battle", rtt_ms=200)
        self.assertIsNotNone(err2)
        self.assertIn("ASSERT-NET-PARITY", err2.splitlines()[0])


if __name__ == "__main__":
    unittest.main()
