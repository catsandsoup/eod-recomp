"""Real Qt human-interaction tests for M1.5 WF2 Scene View UX, Live Link, and Blank Test Track.

Runs fully offline under QT_QPA_PLATFORM=offscreen with synthetic geometry and a mock
localhost TCP Live Link server (zero retail disc assets required).
"""
from __future__ import annotations

import os
import socket
import sys
import tempfile
import threading
import time
import unittest
from pathlib import Path

os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")

import numpy as np
from PySide6.QtCore import QEvent, QMimeData, QPoint, QPointF, Qt
from PySide6.QtGui import QDropEvent, QMouseEvent
from PySide6.QtTest import QTest
from PySide6.QtWidgets import QApplication

sys.path.insert(0, str(Path(__file__).resolve().parent))
import blank_track
import world_loader as wl
from app import configure_opengl_format
from live_link import LiveLinkClient, encode_frame, recv_frame
from main_window import EodWorldEditorWindow
from pie_host import build_pie_launch_spec
from viewport_gl import MIME_MODEL_KEY, ViewportGL


def _make_box_model(key: str, name: str, half_extent: float = 2.0) -> wl.WorldModel:
    """Build a closed 12-triangle axis-aligned box WorldModel for raycast picking tests."""
    h = float(half_extent)
    corners = np.array(
        [
            [-h, -h, -h],
            [+h, -h, -h],
            [+h, +h, -h],
            [-h, +h, -h],
            [-h, -h, +h],
            [+h, -h, +h],
            [+h, +h, +h],
            [-h, +h, +h],
        ],
        dtype=np.float32,
    )
    faces = [
        ((0, 1, 2, 3), (0.0, 0.0, -1.0)),
        ((4, 5, 6, 7), (0.0, 0.0, +1.0)),
        ((0, 1, 5, 4), (0.0, -1.0, 0.0)),
        ((2, 3, 7, 6), (0.0, +1.0, 0.0)),
        ((0, 3, 7, 4), (-1.0, 0.0, 0.0)),
        ((1, 2, 6, 5), (+1.0, 0.0, 0.0)),
    ]
    verts: list[list[float]] = []
    inds: list[int] = []
    for (a, b, c, d), n in faces:
        base = len(verts)
        for idx, (u, v) in zip((a, b, c, d), ((0, 0), (1, 0), (1, 1), (0, 1))):
            p = corners[idx]
            verts.append([float(p[0]), float(p[1]), float(p[2]), n[0], n[1], n[2], float(u), float(v)])
        inds.extend([base, base + 1, base + 2, base, base + 2, base + 3])
    v_arr = np.asarray(verts, dtype=np.float32)
    i_arr = np.asarray(inds, dtype=np.uint32)
    part = wl.MeshPart(texture="", vertices=v_arr, indices=i_arr, tri_count=len(inds) // 3)
    return wl.WorldModel(
        key=key,
        name=name,
        category="prop-catalog",
        model_store="custom",
        hash_hex="deadbeef",
        parts=[part],
        tri_count=part.tri_count,
        textures=[],
        bbox_min=np.array([-h, -h, -h], dtype=np.float32),
        bbox_max=np.array([+h, +h, +h], dtype=np.float32),
        pivot=(0.0, 0.0, 0.0),
    )


def _make_prop_object(
    obj_id: str,
    model: wl.WorldModel,
    pos: tuple[float, float, float],
    rot_hpr: tuple[float, float, float] = (0.0, 0.0, 0.0),
) -> wl.WorldObject:
    return wl.WorldObject(
        obj_id=obj_id,
        name=f"{model.name}_{obj_id}",
        model_key=model.key,
        source="Placed by the editor",
        category="prop-catalog",
        subtype="Prop",
        section_mlist="",
        model_store="custom",
        hash_hex=model.hash_hex,
        tri_count=model.tri_count,
        textures=[],
        position=pos,
        rotation_hpr=rot_hpr,
        scale=(1.0, 1.0, 1.0),
    )


class _MockLiveLinkServer:
    """Minimal localhost TCP server implementing the u32-LE JSON Live Link protocol."""

    def __init__(self) -> None:
        self._sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self._sock.bind(("127.0.0.1", 0))
        self.port = int(self._sock.getsockname()[1])
        self._sock.listen(4)
        self._sock.settimeout(0.1)
        self._stop = threading.Event()
        self.received: list[dict] = []
        self._lock = threading.Lock()
        self._thread = threading.Thread(target=self._serve, daemon=True)
        self._thread.start()

    def _serve(self) -> None:
        while not self._stop.is_set():
            try:
                conn, _ = self._sock.accept()
            except socket.timeout:
                continue
            except OSError:
                break
            threading.Thread(target=self._handle_client, args=(conn,), daemon=True).start()

    def _handle_client(self, conn: socket.socket) -> None:
        with conn:
            conn.settimeout(0.2)
            while not self._stop.is_set():
                try:
                    msg = recv_frame(conn)
                except socket.timeout:
                    continue
                except Exception:
                    break
                with self._lock:
                    self.received.append(msg)
                reply = {"id": msg.get("id", 0), "ok": True}
                try:
                    conn.sendall(encode_frame(reply))
                except OSError:
                    break

    def close(self) -> None:
        self._stop.set()
        try:
            self._sock.close()
        except OSError:
            pass
        self._thread.join(timeout=1.0)


class TestWF2SceneUX(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        configure_opengl_format()
        cls.app = QApplication.instance() or QApplication(["wf2-scene-ux-test"])

    def setUp(self) -> None:
        self._tmpdir = tempfile.TemporaryDirectory(prefix="eod-wf2-ux-")
        self.win = EodWorldEditorWindow(
            game_dir=Path(self._tmpdir.name),
            auto_load=False,
            show_home_hub=False,
        )
        self.win.resize(1200, 760)
        self.win.viewport.resize(900, 600)

    def tearDown(self) -> None:
        self.win.pie_host.live_client = None
        self.win.close()
        self.app.processEvents()
        self._tmpdir.cleanup()

    def _attach_blank_with_crate(self) -> tuple[wl.TrackWorld, wl.WorldModel]:
        world = self.win.new_blank_test_track(prompt_discard=False)
        assert world is not None
        crate_model = _make_box_model("prop_crate", "TestCrate", half_extent=2.5)
        world.models[crate_model.key] = crate_model
        vp = self.win.viewport
        vp.render_mode = "ps2"
        vp.show_roads = False
        vp.show_markers = False
        vp.resize(900, 600)
        vp.cam_pos = np.array([0.0, 22.0, -45.0], dtype=np.float32)
        vp.look_at(np.array([0.0, 0.0, 0.0], dtype=np.float32))
        return world, crate_model

    # 1. Drag-and-drop survives camera move & orbit, and re-picking works at new projected pos
    def test_drag_drop_survives_camera_move_and_orbit(self) -> None:
        world, crate_model = self._attach_blank_with_crate()
        vp = self.win.viewport
        before_count = len(world.objects)

        drop_pt = QPointF(vp.width() * 0.5, vp.height() * 0.55)
        mime = QMimeData()
        mime.setData(MIME_MODEL_KEY, crate_model.key.encode("utf-8"))
        ev = QDropEvent(
            drop_pt,
            Qt.DropAction.CopyAction,
            mime,
            Qt.MouseButton.LeftButton,
            Qt.KeyboardModifier.NoModifier,
        )
        vp.dropEvent(ev)
        self.app.processEvents()

        self.assertEqual(len(world.objects), before_count + 1)
        placed = world.objects[-1]
        self.assertEqual(placed.model_key, crate_model.key)
        self.assertFalse(placed.deleted)
        self.assertTrue(placed.visible)
        lo, hi = placed.world_aabb(crate_model)
        self.assertTrue(np.all(np.isfinite(lo)) and np.all(np.isfinite(hi)))
        self.assertTrue(np.all(hi > lo))

        # Clear selection, then move camera to a new vantage point and orbit yaw/pitch
        vp.select_object(None)
        vp.cam_pos = np.array([35.0, 18.0, 28.0], dtype=np.float32)
        vp.cam_yaw = (vp.cam_yaw + 135.0) % 360.0
        vp.cam_pitch = -24.0
        center = (lo + hi) * 0.5
        vp.look_at(center)

        # Verify object survived camera move/orbit untouched
        self.assertIn(placed, world.objects)
        self.assertFalse(placed.deleted)
        lo2, hi2 = placed.world_aabb(crate_model)
        self.assertTrue(np.all(np.isfinite(lo2)) and np.all(hi2 > lo2))

        # Project its center to the new screen coordinates and click it with real QTest mouseClick
        sp = vp.world_to_screen(center)
        self.assertIsNotNone(sp)
        sx, sy = sp
        self.assertTrue(0 <= sx <= vp.width() and 0 <= sy <= vp.height())
        QTest.mouseClick(vp, Qt.MouseButton.LeftButton, pos=QPoint(int(round(sx)), int(round(sy))))
        self.assertIs(vp.selected_obj, placed)

    # 2. WF2 hotkeys (Q/W/E/R, X world/local, K snap, H hide) + RMB+W fly-cam preservation
    def test_wf2_hotkeys_and_world_local_gizmo(self) -> None:
        world, crate_model = self._attach_blank_with_crate()
        vp = self.win.viewport
        obj = _make_prop_object("crate_rot", crate_model, (0.0, 2.5, 0.0), rot_hpr=(45.0, 0.0, 0.0))
        world.objects.append(obj)
        vp.select_object(obj)
        vp.setFocus()

        QTest.keyClick(vp, Qt.Key.Key_Q)
        self.assertEqual(vp.active_tool, "select")
        QTest.keyClick(vp, Qt.Key.Key_W)
        self.assertEqual(vp.active_tool, "move")
        QTest.keyClick(vp, Qt.Key.Key_E)
        self.assertEqual(vp.active_tool, "rotate")
        QTest.keyClick(vp, Qt.Key.Key_R)
        self.assertEqual(vp.active_tool, "scale")

        # X toggles world <-> local and changes _gizmo_axes() on rotated object
        self.assertEqual(vp.gizmo_space, "world")
        world_axes = vp._gizmo_axes()
        self.assertTrue(np.allclose(world_axes, np.eye(3, dtype=np.float32), atol=1e-5))

        QTest.keyClick(vp, Qt.Key.Key_X)
        self.assertEqual(vp.gizmo_space, "local")
        local_axes = vp._gizmo_axes()
        self.assertFalse(np.allclose(local_axes, world_axes, atol=1e-3))
        # Local X rotated by 45 deg heading around +Y
        self.assertAlmostEqual(float(np.linalg.norm(local_axes[0])), 1.0, places=4)
        self.assertAlmostEqual(float(np.dot(local_axes[0], local_axes[2])), 0.0, places=4)

        QTest.keyClick(vp, Qt.Key.Key_X)
        self.assertEqual(vp.gizmo_space, "world")
        self.assertTrue(np.allclose(vp._gizmo_axes(), np.eye(3, dtype=np.float32), atol=1e-5))

        # K toggles grid_snap_enabled
        snap0 = vp.grid_snap_enabled
        QTest.keyClick(vp, Qt.Key.Key_K)
        self.assertEqual(vp.grid_snap_enabled, not snap0)
        QTest.keyClick(vp, Qt.Key.Key_K)
        self.assertEqual(vp.grid_snap_enabled, snap0)

        # H hides selected object
        self.assertTrue(obj.visible)
        QTest.keyClick(vp, Qt.Key.Key_H)
        self.assertFalse(obj.visible)
        self.assertIsNone(vp.selected_obj)

        # RMB + W flies camera and does NOT switch active_tool from "select" to "move"
        vp.set_tool("select")
        cam_before = vp.cam_pos.copy()
        center_pt = QPoint(vp.width() // 2, vp.height() // 2)
        QTest.mousePress(vp, Qt.MouseButton.RightButton, Qt.KeyboardModifier.NoModifier, center_pt)
        self.assertTrue(vp._rmb_down)
        QTest.keyPress(vp, Qt.Key.Key_W)
        self.assertEqual(vp.active_tool, "select")
        self.assertIn(Qt.Key.Key_W, vp._keys_down)
        vp._last_tick = time.perf_counter() - 0.05
        vp._on_tick()
        self.assertGreater(float(np.linalg.norm(vp.cam_pos - cam_before)), 0.5)
        QTest.keyRelease(vp, Qt.Key.Key_W)
        QTest.mouseRelease(vp, Qt.MouseButton.RightButton, Qt.KeyboardModifier.NoModifier, center_pt)
        self.assertFalse(vp._rmb_down)

    # 3. Marquee / box-select LMB drag across 2 objects selects both
    def test_marquee_box_select(self) -> None:
        world, crate_model = self._attach_blank_with_crate()
        vp = self.win.viewport
        vp.set_tool("select")

        obj_a = _make_prop_object("box_a", crate_model, (-8.0, 2.5, 0.0))
        obj_b = _make_prop_object("box_b", crate_model, (+8.0, 2.5, 0.0))
        obj_hidden = _make_prop_object("box_hidden", crate_model, (0.0, 2.5, 0.0))
        obj_hidden.visible = False
        world.objects.extend([obj_a, obj_b, obj_hidden])
        vp.select_object(None)

        sp_a = vp.world_to_screen(obj_a.position)
        sp_b = vp.world_to_screen(obj_b.position)
        self.assertIsNotNone(sp_a)
        self.assertIsNotNone(sp_b)

        # Start drag on empty ground/sky above-left of both boxes, release below-right
        p0 = QPoint(max(10, int(min(sp_a[0], sp_b[0]) - 60)), max(10, int(min(sp_a[1], sp_b[1]) - 60)))
        p1 = QPoint(min(vp.width() - 10, int(max(sp_a[0], sp_b[0]) + 60)), min(vp.height() - 10, int(max(sp_a[1], sp_b[1]) + 60)))

        QTest.mousePress(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, p0)
        ev_move = QMouseEvent(
            QEvent.Type.MouseMove,
            QPointF(p1),
            QPointF(p1),
            Qt.MouseButton.NoButton,
            Qt.MouseButton.LeftButton,
            Qt.KeyboardModifier.NoModifier,
        )
        self.app.sendEvent(vp, ev_move)
        self.assertTrue(vp._marquee_active)
        QTest.mouseRelease(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, p1)
        self.assertFalse(vp._marquee_active)

        selected_ids = {o.obj_id for o in vp.selected_objects}
        self.assertIn("box_a", selected_ids)
        self.assertIn("box_b", selected_ids)
        self.assertNotIn("box_hidden", selected_ids)
        self.assertNotIn("obj_blank_ground", selected_ids)

    # 4. F4 toggles Scene View <-> Game View (sim.pause=0/1) & Reset Car sends car.reset(slot=0)
    def test_f4_toggle_and_reset_car_over_mock_livelink(self) -> None:
        srv = _MockLiveLinkServer()
        try:
            # Verify build_pie_launch_spec assigns a valid EOD_LIVE_PORT
            spec = build_pie_launch_spec(
                game_dir=self._tmpdir.name,
                mod_dir=self._tmpdir.name,
                track_display_name="Blank Test Track",
            )
            self.assertIn("EOD_LIVE_PORT", spec["env"])
            self.assertGreater(int(spec["env"]["EOD_LIVE_PORT"]), 0)

            self.win.act_live_unpaused.setChecked(False)
            self.win.pie_host.live_client = LiveLinkClient(srv.port, timeout=2.0)
            self.win.show()
            self.app.processEvents()

            # Starts in Scene View (viewport)
            self.assertIs(self.win.center_stack.currentWidget(), self.win.viewport)

            # First F4 -> Game View -> sim.pause = 0
            QTest.keyClick(self.win, Qt.Key.Key_F4)
            self.app.processEvents()
            self.assertIs(self.win.center_stack.currentWidget(), self.win.pie_host)

            # Click visible "Reset Car" button on PIE toolbar -> car.reset(slot=0)
            self.assertTrue(self.win.pie_host.btn_reset_car.isVisible())
            QTest.mouseClick(self.win.pie_host.btn_reset_car, Qt.MouseButton.LeftButton)
            self.app.processEvents()

            # Second F4 -> Scene View -> sim.pause = 1
            QTest.keyClick(self.win, Qt.Key.Key_F4)
            self.app.processEvents()
            self.assertIs(self.win.center_stack.currentWidget(), self.win.viewport)

            msgs = list(srv.received)
            self.assertGreaterEqual(len(msgs), 3, f"Expected >=3 live-link frames, got {msgs}")
            self.assertEqual(msgs[0]["t"], "sim")
            self.assertEqual(msgs[0]["pause"], 0)
            self.assertEqual(msgs[1]["t"], "car.reset")
            self.assertEqual(msgs[1]["slot"], 0)
            self.assertEqual(msgs[2]["t"], "sim")
            self.assertEqual(msgs[2]["pause"], 1)

            # The mode bar button uses the same view switch and follows its current state.
            self.assertTrue(self.win.btn_control.isVisible())
            self.assertEqual(self.win.btn_control.text(), "Drive")
            QTest.mouseClick(self.win.btn_control, Qt.MouseButton.LeftButton)
            self.assertIs(self.win.center_stack.currentWidget(), self.win.pie_host)
            self.assertEqual(self.win.btn_control.text(), "Edit")
            QTest.mouseClick(self.win.btn_control, Qt.MouseButton.LeftButton)
            self.assertIs(self.win.center_stack.currentWidget(), self.win.viewport)
            self.assertEqual(self.win.btn_control.text(), "Drive")
        finally:
            self.win.pie_host.live_client = None
            srv.close()

    # 5. Blank Test Track attaches cleanly to EodWorldEditorWindow + 5-mode switcher & dirty badge
    def test_blank_test_track_attaches_to_window(self) -> None:
        self.win.act_new_blank_test_track.trigger()
        self.app.processEvents()

        world = self.win.world
        self.assertIsNotNone(world)
        self.assertEqual(world.display_name, "Blank Test Track")
        self.assertIsNotNone(world.road_graph)
        self.assertGreaterEqual(len(world.road_graph.nodes), 24)
        self.assertIsNone(world.road_graph.lap_route_issue())
        self.assertGreaterEqual(len(world.markers), 16)
        self.assertTrue(any(o.model_key == "blank_ground_grid" for o in world.objects))
        self.assertIs(self.win.viewport.world, world)

        expected_modes = ("Scene Edit", "Foliage", "Navigation")
        self.assertEqual(tuple(self.win.track_mode_buttons), expected_modes)
        self.assertTrue(self.win.track_mode_buttons["Scene Edit"].isChecked())
        self.assertTrue(self.win.btn_navigation_checks.isHidden())
        QTest.mouseClick(self.win.track_mode_buttons["Foliage"], Qt.MouseButton.LeftButton)
        self.assertEqual(self.win.active_track_edit_mode, "Foliage")
        self.assertEqual(self.win.explorer.model_filter.currentData(), "foliage")
        QTest.mouseClick(self.win.track_mode_buttons["Navigation"], Qt.MouseButton.LeftButton)
        self.assertEqual(self.win.active_track_edit_mode, "Navigation")
        self.assertTrue(self.win.track_mode_buttons["Navigation"].isChecked())
        self.assertFalse(self.win.track_mode_buttons["Foliage"].isChecked())
        self.assertFalse(self.win.btn_navigation_checks.isHidden())
        self.assertEqual(self.win.track_dirty_badge.text(), "")
        self.win._nonundo_dirty = True
        self.win._update_window_chrome()
        self.assertEqual(self.win.track_dirty_badge.text(), "*")


if __name__ == "__main__":
    unittest.main()
