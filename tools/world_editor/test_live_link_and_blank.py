"""Unit tests for live_link.py and blank_track.py."""

from __future__ import annotations

import hashlib
import json
from pathlib import Path
import socket
import struct
import subprocess
import sys
import tarfile
import tempfile
import threading
import time
import unittest

_HERE = str(Path(__file__).resolve().parent)
if _HERE not in sys.path:
    sys.path.insert(0, _HERE)

import numpy as np

from blank_track import DEFAULT_WF2_LAYERS, create_blank_test_track, export_blank_eodmap
import eodmap
from live_link import (
    LiveLinkClient,
    LiveLinkProtocolError,
    LiveLinkRemoteError,
    LiveLinkTimeoutError,
    encode_frame,
    recv_frame,
)


class _MockLiveServer:
    """Minimal real localhost TCP server speaking u32-LE length-prefixed JSON."""

    def __init__(self) -> None:
        self._srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self._srv.bind(("127.0.0.1", 0))
        self.port = self._srv.getsockname()[1]
        self._srv.listen(8)
        self._srv.settimeout(0.1)

        self._stop = threading.Event()
        self.received: list[dict] = []
        self.connections = 0
        self._lock = threading.Lock()

        # Behavior toggles for fault-injection tests
        self.drop_next_after_reply = False
        self.drop_before_reply_once = False
        self.force_error_for_type: str | None = None
        self.stall_next = False
        self.send_unsolicited_before_reply = False
        self.send_chunked = False
        self.send_bad_len_once = False

        self._thread = threading.Thread(target=self._accept_loop, daemon=True)
        self._thread.start()

    def close(self) -> None:
        self._stop.set()
        try:
            self._srv.close()
        except OSError:
            pass
        self._thread.join(timeout=2.0)

    def _accept_loop(self) -> None:
        while not self._stop.is_set():
            try:
                conn, _addr = self._srv.accept()
            except socket.timeout:
                continue
            except OSError:
                break
            with self._lock:
                self.connections += 1
            t = threading.Thread(target=self._handle_conn, args=(conn,), daemon=True)
            t.start()

    def _send_raw(self, conn: socket.socket, data: bytes) -> None:
        if self.send_chunked:
            for i in range(0, len(data), 3):
                conn.sendall(data[i : i + 3])
                time.sleep(0.001)
        else:
            conn.sendall(data)

    def _handle_conn(self, conn: socket.socket) -> None:
        conn.settimeout(0.2)
        try:
            while not self._stop.is_set():
                try:
                    req = recv_frame(conn)
                except socket.timeout:
                    continue
                except (EOFError, OSError, LiveLinkProtocolError):
                    break

                with self._lock:
                    self.received.append(req)
                    drop_before = self.drop_before_reply_once
                    if drop_before:
                        self.drop_before_reply_once = False
                    stall = self.stall_next
                    if stall:
                        self.stall_next = False
                    bad_len = self.send_bad_len_once
                    if bad_len:
                        self.send_bad_len_once = False
                    unsolicited = self.send_unsolicited_before_reply
                    if unsolicited:
                        self.send_unsolicited_before_reply = False
                    err_t = self.force_error_for_type
                    drop_after = self.drop_next_after_reply
                    if drop_after:
                        self.drop_next_after_reply = False

                if drop_before:
                    break
                if stall:
                    time.sleep(0.6)
                    continue
                if bad_len:
                    conn.sendall(struct.pack("<I", 0))
                    continue

                if unsolicited:
                    self._send_raw(conn, encode_frame({"t": "event", "id": 999999, "vblank": 42}))

                req_id = req.get("id")
                t = req.get("t")
                if err_t and t == err_t:
                    reply = {"id": req_id, "ok": False, "err": f"forced error on {t}"}
                elif t == "hello":
                    reply = {
                        "id": req_id,
                        "ok": True,
                        "t": "hello",
                        "pid": 12345,
                        "base_arena": "blank_test_track",
                        "vblank": 100,
                        "paused": 0,
                        "cars": 12,
                    }
                elif t == "state":
                    reply = {
                        "id": req_id,
                        "ok": True,
                        "t": "state",
                        "vblank": 105,
                        "paused": 0,
                        "cars": [{"slot": 0, "pos": [1.0, 0.0, 2.0], "vel": [0.0, 0.0, 10.0]}],
                    }
                else:
                    reply = {"id": req_id, "ok": True, "t": t, "echo": req}

                self._send_raw(conn, encode_frame(reply))
                if drop_after:
                    break
        finally:
            try:
                conn.close()
            except OSError:
                pass


class TestLiveLinkClient(unittest.TestCase):
    def setUp(self) -> None:
        self.server = _MockLiveServer()

    def tearDown(self) -> None:
        self.server.close()

    def test_all_protocol_methods_and_framing(self) -> None:
        self.server.send_chunked = True
        with LiveLinkClient(self.server.port, timeout=2.0) as client:
            r_hello = client.hello(ver=1)
            self.assertTrue(r_hello["ok"])
            self.assertEqual(r_hello["pid"], 12345)
            self.assertEqual(r_hello["cars"], 12)

            r_state = client.state()
            self.assertEqual(r_state["t"], "state")
            self.assertEqual(r_state["vblank"], 105)

            r_pause = client.set_pause(True)
            self.assertEqual(r_pause["echo"]["t"], "sim")
            self.assertEqual(r_pause["echo"]["pause"], 1)

            r_unpause = client.set_pause(False)
            self.assertEqual(r_unpause["echo"]["pause"], 0)

            r_step = client.step(4)
            self.assertEqual(r_step["echo"]["t"], "sim")
            self.assertEqual(r_step["echo"]["step"], 4)

            r_load = client.load_map("C:/tmp/test.eodmap", "deadbeef")
            self.assertEqual(r_load["echo"]["t"], "map.load")
            self.assertEqual(r_load["echo"]["path"], "C:/tmp/test.eodmap")
            self.assertEqual(r_load["echo"]["expect_sha"], "deadbeef")

            r_pose = client.set_car_pose(0, (10.0, 1.5, -20.0), 1.57, (0.0, 0.0, 15.0))
            self.assertEqual(r_pose["echo"]["t"], "car.pose")
            self.assertEqual(r_pose["echo"]["slot"], 0)
            self.assertEqual(r_pose["echo"]["pos"], [10.0, 1.5, -20.0])
            self.assertAlmostEqual(r_pose["echo"]["yaw"], 1.57)
            self.assertEqual(r_pose["echo"]["vel"], [0.0, 0.0, 15.0])

            r_reset = client.reset_car(3)
            self.assertEqual(r_reset["echo"]["t"], "car.reset")
            self.assertEqual(r_reset["echo"]["slot"], 3)
            self.assertEqual(r_reset["echo"]["mode"], "auto")
            self.assertEqual(client.unload_map()["echo"]["t"], "map.unload")

            r_cam = client.set_cam(5)
            self.assertEqual(r_cam["echo"]["t"], "cam")
            self.assertEqual(r_cam["echo"]["view"], 5)

            r_fc_on = client.set_freecam(True)
            self.assertEqual(r_fc_on["echo"]["t"], "freecam")
            self.assertEqual(r_fc_on["echo"]["on"], 1)

            r_fc_off = client.set_freecam(False)
            self.assertEqual(r_fc_off["echo"]["on"], 0)

            r_ctl = client.set_ctl(speed_boost=1.5, ai_autodrive=True, grip=1.2)
            self.assertEqual(r_ctl["echo"]["t"], "ctl")
            self.assertEqual(r_ctl["echo"]["speed_boost"], 1.5)
            self.assertTrue(r_ctl["echo"]["ai_autodrive"])
            self.assertEqual(r_ctl["echo"]["grip"], 1.2)

    def test_unsolicited_frame_id_matching(self) -> None:
        self.server.send_unsolicited_before_reply = True
        with LiveLinkClient(self.server.port, timeout=2.0) as client:
            resp = client.hello()
            self.assertEqual(resp["t"], "hello")
            unsolicited = client.pop_unsolicited()
            self.assertEqual(len(unsolicited), 1)
            self.assertEqual(unsolicited[0]["t"], "event")

    def test_remote_error_and_validation(self) -> None:
        self.server.force_error_for_type = "map.load"
        with LiveLinkClient(self.server.port, timeout=2.0) as client:
            with self.assertRaises(LiveLinkRemoteError) as ctx:
                client.load_map("bad.eodmap", "0000")
            self.assertIn("forced error", ctx.exception.err)

            with self.assertRaises(ValueError):
                client.step(0)
            with self.assertRaises(ValueError):
                client.set_car_pose(0, (1.0, 2.0), 0.0)  # type: ignore[arg-type]

    def test_timeout_and_protocol_error(self) -> None:
        with LiveLinkClient(self.server.port, timeout=0.15, auto_reconnect=False) as client:
            self.server.stall_next = True
            with self.assertRaises(LiveLinkTimeoutError):
                client.state()

        with LiveLinkClient(self.server.port, timeout=1.0, auto_reconnect=False) as client:
            self.server.send_bad_len_once = True
            with self.assertRaises(LiveLinkProtocolError):
                client.state()

    def test_auto_reconnect_after_peer_drop(self) -> None:
        with LiveLinkClient(
            self.server.port,
            timeout=2.0,
            auto_reconnect=True,
            reconnect_attempts=2,
            reconnect_delay=0.01,
        ) as client:
            self.server.drop_next_after_reply = True
            r1 = client.hello()
            self.assertTrue(r1["ok"])
            # Give server thread a moment to close socket, then also test drop mid-request
            time.sleep(0.05)
            self.server.drop_before_reply_once = True
            r2 = client.state()
            self.assertEqual(r2["t"], "state")
            self.assertGreaterEqual(self.server.connections, 2)

    def test_debounced_map_load(self) -> None:
        done = threading.Event()
        results: list[tuple[dict | None, Exception | None]] = []

        def on_done(resp: dict | None, exc: Exception | None) -> None:
            results.append((resp, exc))
            done.set()

        with LiveLinkClient(self.server.port, timeout=2.0) as client:
            client.schedule_map_load("v1.eodmap", "sha1", delay_s=0.08, callback=on_done)
            time.sleep(0.02)
            client.schedule_map_load("v2.eodmap", "sha2", delay_s=0.08, callback=on_done)
            time.sleep(0.02)
            client.schedule_map_load("v3.eodmap", "sha3", delay_s=0.08, callback=on_done)

            self.assertTrue(done.wait(timeout=2.0), "Debounced map_load did not fire")
            self.assertEqual(len(results), 1)
            resp, exc = results[0]
            self.assertIsNone(exc)
            assert resp is not None
            self.assertEqual(resp["echo"]["path"], "v3.eodmap")
            self.assertEqual(resp["echo"]["expect_sha"], "sha3")

            loads = [m for m in self.server.received if m.get("t") == "map.load"]
            self.assertEqual(len(loads), 1)


class TestBlankTestTrack(unittest.TestCase):
    def test_create_blank_test_track_structure(self) -> None:
        world = create_blank_test_track(title="Unit Blank Track", size_m=512.0, grid_step=16.0)
        self.assertEqual(world.display_name, "Unit Blank Track")
        self.assertEqual(len(world.objects), 1)
        obj = world.objects[0]
        self.assertEqual(obj.source, "Placed by the editor")
        model = world.models[obj.model_key]
        self.assertEqual(len(model.parts), 1)
        part = model.parts[0]

        # 32x32 cells -> 33x33 = 1089 verts, 2048 tris
        self.assertEqual(part.vertices.shape, (33 * 33, 8))
        self.assertEqual(part.tri_count, 32 * 32 * 2)
        self.assertTrue(np.allclose(part.vertices[:, 1], 0.0))
        self.assertAlmostEqual(float(part.vertices[:, 0].min()), -256.0)
        self.assertAlmostEqual(float(part.vertices[:, 0].max()), 256.0)
        self.assertAlmostEqual(float(part.vertices[:, 2].min()), -256.0)
        self.assertAlmostEqual(float(part.vertices[:, 2].max()), 256.0)
        # Normals point +Y
        self.assertTrue(np.allclose(part.vertices[:, 3:6], [0.0, 1.0, 0.0]))
        # UV1 tiling (0..32) and UV2 macro (0..1)
        self.assertAlmostEqual(float(part.vertices[:, 6].min()), 0.0)
        self.assertAlmostEqual(float(part.vertices[:, 6].max()), 32.0)
        uv2 = getattr(part, "uv2")
        self.assertEqual(uv2.shape, (33 * 33, 2))
        self.assertAlmostEqual(float(uv2.min()), 0.0)
        self.assertAlmostEqual(float(uv2.max()), 1.0)

        # WF2 layers [Grid, Sand, Gravel, Asphalt, Grass]
        layer_names = [l["name"] for l in world.graf_summary["wf2_layers"]]
        self.assertEqual(layer_names, ["Grid", "Sand", "Gravel", "Asphalt", "Grass"])
        self.assertEqual([l["name"] for l in DEFAULT_WF2_LAYERS], layer_names)

        # 12 start-grid markers + 4 battle respawns
        starts = [m for m in world.markers if m.kind == "Start Grid"]
        respawns = [m for m in world.markers if m.battle_spawn]
        self.assertEqual(len(starts), 12)
        self.assertEqual(len(respawns), 4)
        self.assertEqual(world.default_practice_start, starts[0].marker_id)

        # Closed oval RoadGraph passes validation
        self.assertIsNone(world.road_graph.lap_route_issue())
        self.assertGreaterEqual(len(world.road_graph.nodes), 16)

        # Valid CollisionData
        self.assertEqual(world.collision.scol_count, part.tri_count)
        self.assertEqual(world.collision.ground_height(0.0, 0.0), 0.0)
        gy, gn = world.collision.ground_sample(12.5, -34.0)
        self.assertEqual(gy, 0.0)
        self.assertEqual(gn, (0.0, 1.0, 0.0))
        self.assertIsNotNone(world.collision.eodcol_mesh)

    def test_export_blank_eodmap_roundtrip(self) -> None:
        with tempfile.TemporaryDirectory() as tmpdir:
            out_path = Path(tmpdir) / "blank_test.eodmap"
            res = export_blank_eodmap(out_path, title="Roundtrip Blank", author="TestSuite")
            self.assertTrue(out_path.is_file())
            self.assertEqual(Path(res["eodmap"]), out_path)
            self.assertEqual(len(res["sha256"]), 64)

            with tarfile.open(out_path, "r") as tf:
                names = tf.getnames()
                self.assertEqual(set(names), {"manifest.json", "spawns.json", "scene.glb", "collision.eodcol"})
                raw_manifest = tf.extractfile("manifest.json").read()  # type: ignore[union-attr]
                raw_spawns = tf.extractfile("spawns.json").read()  # type: ignore[union-attr]
                raw_glb = tf.extractfile("scene.glb").read()  # type: ignore[union-attr]
                raw_col = tf.extractfile("collision.eodcol").read()  # type: ignore[union-attr]

            manifest = json.loads(raw_manifest.decode("utf-8"))
            self.assertEqual(manifest["version"], 1)
            self.assertEqual(manifest["title"], "Roundtrip Blank")
            self.assertEqual(manifest["author"], "TestSuite")
            self.assertEqual(manifest["sha256"], res["sha256"])

            # Verify deterministic SHA-256 matches eodmap.py hashing rules
            manifest_no_sha = {k: v for k, v in manifest.items() if k != "sha256"}
            digest = hashlib.sha256()
            for blob in (eodmap.json_bytes(manifest_no_sha), raw_spawns, raw_glb, raw_col):
                digest.update(struct.pack("<Q", len(blob)))
                digest.update(blob)
            self.assertEqual(digest.hexdigest(), res["sha256"])

            spawns = json.loads(raw_spawns.decode("utf-8"))
            self.assertEqual(len(spawns["grid_starts"]), 12)
            self.assertEqual(len(spawns["battle_respawns"]), 4)

            # GLB header check
            magic, glb_ver, glb_len = struct.unpack_from("<4sII", raw_glb, 0)
            self.assertEqual(magic, b"glTF")
            self.assertEqual(glb_ver, 2)
            self.assertEqual(glb_len, len(raw_glb))

            # EODCOL1 header + geometry check
            col_magic, v_count, i_count = struct.unpack_from("<8sII", raw_col, 0)
            self.assertEqual(col_magic, b"EODCOL1\0")
            self.assertEqual(v_count, 33 * 33)
            self.assertEqual(i_count, 32 * 32 * 2 * 3)
            pts = np.frombuffer(raw_col, dtype="<f4", count=v_count * 3, offset=16).reshape(-1, 3)
            self.assertTrue(np.allclose(pts[:, 1], 0.0))


class TestLiveLinkCppInterop(unittest.TestCase):
    """End-to-end TCP RPC verification between Python LiveLinkClient and C++ src/live_link.cpp."""

    def test_python_client_talks_to_cpp_live_link_server(self) -> None:
        repo_root = Path(__file__).resolve().parents[2]
        exe = repo_root / "build" / ("live_link_test.exe" if sys.platform == "win32" else "live_link_test")
        self.assertTrue(exe.is_file(), f"Missing {exe}; build live_link_test target first")

        proc = subprocess.Popen(
            [str(exe), "--serve", "0"],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            assert proc.stdout is not None
            ready = proc.stdout.readline().strip()
            self.assertTrue(ready.startswith("LIVE_LINK_READY "), f"Unexpected banner: {ready!r}")
            port = int(ready.split()[1])
            client = LiveLinkClient(port, host="127.0.0.1", timeout=3.0)
            try:
                hello = client.hello(ver=1)
                self.assertTrue(hello["ok"])
                self.assertEqual(hello["max_cars"], 128)
                self.assertEqual(hello["state"]["car_count"], 128)

                st0 = client.state()
                self.assertFalse(st0["paused"])

                p_res = client.set_pause(True)
                self.assertTrue(p_res["ok"])
                self.assertTrue(p_res["paused"])
                t_paused = int(p_res["race_tick"])
                time.sleep(0.03)
                st_still = client.state()
                self.assertEqual(int(st_still["race_tick"]), t_paused)

                s_res = client.step(3)
                self.assertTrue(s_res["ok"])
                self.assertEqual(int(s_res["race_tick"]), t_paused + 3)

                with tempfile.TemporaryDirectory() as tmp:
                    out_map = Path(tmp) / "blank_interop.eodmap"
                    info = export_blank_eodmap(out_map, title="Interop Blank")
                    m_res = client.load_map(out_map, expect_sha=info["sha256"])
                    self.assertTrue(m_res["ok"])
                    self.assertEqual(m_res["sha256"], info["sha256"])

                for slot in (0, 127):
                    pose_res = client.set_car_pose(slot, (6.0, 2.0, -4.0), 1.1)
                    self.assertTrue(pose_res["ok"])
                    rst_res = client.reset_car(slot)
                    self.assertTrue(rst_res["ok"])

                self.assertTrue(client.set_freecam(True)["ok"])
                self.assertTrue(client.set_cam(6)["ok"])
                ctl_res = client.set_ctl(speed_boost=1.65, grip=1.25, ai_autodrive=True)
                self.assertTrue(ctl_res["ok"])
                self.assertTrue(ctl_res["ai_autodrive"])
            finally:
                client.close()
        finally:
            if proc.stdin:
                try:
                    proc.stdin.write("quit\n")
                    proc.stdin.flush()
                    proc.stdin.close()
                except OSError:
                    pass
            stderr_txt = ""
            if proc.stdout:
                proc.stdout.close()
            if proc.stderr:
                stderr_txt = proc.stderr.read()
                proc.stderr.close()
            rc = proc.wait(timeout=5)
            self.assertEqual(rc, 0, stderr_txt)


class GameCapsTest(unittest.TestCase):
    """Editor caps and PIE env must match the game (src/battle_layout.h, native_feed.cpp silencing)."""

    def test_max_cars_matches_battle_layout(self) -> None:
        import re
        import game_caps
        hdr = Path(_HERE).parents[1] / "src" / "battle_layout.h"
        if not hdr.is_file():
            self.skipTest("source tree not present")
        text = hdr.read_text(encoding="utf-8")
        m = re.search(r"constexpr uint32_t kSetupCapacity = (\d+)", text) or re.search(r"constexpr uint32_t kCapacity = (\d+)", text)
        self.assertIsNotNone(m)
        self.assertEqual(game_caps.MAX_CARS, int(m.group(1)))

    def test_pie_env_keeps_gs_vu_silenced(self) -> None:
        import os
        from unittest import mock
        import game_caps
        from pie_host import build_pie_launch_spec
        dirty = {k: "1" for k in game_caps.SILENCING_OVERRIDES}
        dirty["EOD_LOG"] = "vu,gs"
        with tempfile.TemporaryDirectory() as tmp, mock.patch.dict(os.environ, dirty), \
                mock.patch("pie_host.resolve_eod_exe", return_value=Path(tmp) / "eod.exe"):
            for rmode in ("ps2", "plume"):
                spec = build_pie_launch_spec(tmp, tmp, "Anoka", mode="event", event_name="Race",
                                             ai_count=500, renderer_mode=rmode)
                env = spec["env"]
                for k in game_caps.SILENCING_OVERRIDES:
                    self.assertNotIn(k, env)
                self.assertNotIn("EOD_LOG", env)
                self.assertNotIn("EOD_NATIVE", env)
                self.assertEqual(env["EOD_LOOK"], "classic")
                self.assertIn(f"ai={game_caps.MAX_AI}", spec["direct_start"])
                self.assertIn(f"DrawDistance={game_caps.MAX_DRAW_DIST}", spec["pie_ini_text"])


if __name__ == "__main__":
    unittest.main()
