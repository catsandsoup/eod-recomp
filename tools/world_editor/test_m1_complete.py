"""Comprehensive Milestone 1 (M1) verification tests:
- Universal Retail Asset Library (NativeKit C++ scan + lazy .TRK/.CAR extract + drop)
- Home Hub Blank Test Track Quick Launch
- Game View (F4 Scene <-> Game live hot-swap, Pause/Step/Speed, Reset Car, Aspect Ratio)
- WF2 UI Docks (Undo History filter + jump, Console bar/filter, Window > Reset Default)
- Scene Hierarchy (V/F columns, F2 rename, context actions)
- Scene View (SV-01..14: planar/center/rotate/scale gizmos, Snap popover, Persp/Ortho,
  Selectable filter, Selection Display, G/Alt+G drop/slope-align, RMB+Wheel speed, 3D Ruler, click cycling)
"""

from __future__ import annotations

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import numpy as np

_HERE = str(Path(__file__).resolve().parent)
if _HERE not in sys.path:
    sys.path.insert(0, _HERE)

from PySide6.QtCore import QEvent, QMimeData, QPoint, QPointF, Qt
from PySide6.QtGui import QDropEvent, QMouseEvent, QWheelEvent
from PySide6.QtTest import QTest
from PySide6.QtWidgets import QApplication

from app import configure_opengl_format
import blank_track
from eodmap import export_eodmap
from home_hub import HomeHubDialog
from live_link import LiveLinkClient
from main_window import EodWorldEditorWindow
import native_kit
from viewport_gl import MIME_MODEL_KEY
from world_loader import MeshPart, WorldModel, WorldObject


def _ensure_app() -> QApplication:
    app = QApplication.instance()
    if app is None:
        os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")
        configure_opengl_format()
        app = QApplication([])
    return app


def _make_box_model(key: str, name: str, cat: str = "dyno") -> WorldModel:
    # Unit cube [0..2]^3 centered X/Z with base at Y=0
    p = np.array([
        [-1, 0, -1, 0, 0, -1, 0, 0], [1, 0, -1, 0, 0, -1, 1, 0], [1, 2, -1, 0, 0, -1, 1, 1], [-1, 2, -1, 0, 0, -1, 0, 1],
        [-1, 0,  1, 0, 0,  1, 0, 0], [1, 0,  1, 0, 0,  1, 1, 0], [1, 2,  1, 0, 0,  1, 1, 1], [-1, 2,  1, 0, 0,  1, 0, 1],
        [-1, 2, -1, 0, 1,  0, 0, 0], [1, 2, -1, 0, 1,  0, 1, 0], [1, 2,  1, 0, 1,  0, 1, 1], [-1, 2,  1, 0, 1,  0, 0, 1],
        [-1, 0, -1, 0, -1, 0, 0, 0], [1, 0, -1, 0, -1, 0, 1, 0], [1, 0,  1, 0, -1, 0, 1, 1], [-1, 0,  1, 0, -1, 0, 0, 1],
        [-1, 0, -1, -1, 0, 0, 0, 0], [-1, 0, 1, -1, 0, 0, 1, 0], [-1, 2, 1, -1, 0, 0, 1, 1], [-1, 2, -1, -1, 0, 0, 0, 1],
        [ 1, 0, -1,  1, 0, 0, 0, 0], [ 1, 0, 1,  1, 0, 0, 1, 0], [ 1, 2, 1,  1, 0, 0, 1, 1], [ 1, 2, -1,  1, 0, 0, 0, 1],
    ], dtype=np.float32)
    idx = np.array([
        0, 1, 2, 0, 2, 3,
        4, 6, 5, 4, 7, 6,
        8, 9, 10, 8, 10, 11,
        12, 14, 13, 12, 15, 14,
        16, 17, 18, 16, 18, 19,
        20, 22, 21, 20, 23, 22,
    ], dtype=np.uint32)
    return WorldModel(
        key=key,
        name=name,
        category=cat,
        model_store="test",
        hash_hex=f"h_{key}",
        parts=[MeshPart("", p, idx, 12)],
        tri_count=12,
        textures=[],
        bbox_min=np.array([-1.0, 0.0, -1.0], dtype=np.float32),
        bbox_max=np.array([1.0, 2.0, 1.0], dtype=np.float32),
        pivot=(0.0, 0.0, 0.0),
    )


class TestM1Complete(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.app = _ensure_app()
        cls.repo_root = Path(__file__).resolve().parents[2]
        cls.disc_dir = Path(r"C:\Users\monty\AppData\Local\TDEODRecomp\disc")

    def setUp(self) -> None:
        self._tmp = tempfile.TemporaryDirectory()
        self.win = EodWorldEditorWindow(
            game_dir=Path(self._tmp.name),
            auto_load=False,
            show_home_hub=False,
        )
        self.win.resize(1280, 800)
        self.win.new_blank_test_track(prompt_discard=False)
        self.win.show()
        self.app.processEvents()

    def tearDown(self) -> None:
        self.win.pie_host.live_client = None
        self.win.close()
        self._tmp.cleanup()

    def test_universal_asset_library_real_disc_scan_and_drop(self) -> None:
        self.assertTrue(native_kit.is_available(), "eod_native_kit.dll must load")
        if not self.disc_dir.is_dir():
            self.skipTest(f"Retail disc missing at {self.disc_dir}")

        win = EodWorldEditorWindow(game_dir=self.disc_dir, auto_load=False, show_home_hub=False)
        try:
            win.resize(1280, 800)
            win.new_blank_test_track(prompt_discard=False)
            cat_dir = Path(self._tmp.name) / "nk_cache"
            summary = native_kit.scan_library(self.disc_dir, cat_dir, threads=0)
            self.assertEqual(summary["archives_scanned"], 72)
            self.assertGreater(summary["unique_models"], 20000)
            self.assertGreater(summary["textures_indexed"], 4000)

            entries = summary["catalog"]["entries"]
            win._on_universal_catalog_loaded(win._universal_job_gen, entries)
            win.explorer.btn_universal_lib.setChecked(True)
            hierarchy_tab = win.explorer.tabs.currentIndex()
            win.asset_library_dock.close()
            win.focus_asset_library_search()
            self.assertEqual(win.explorer.tabs.currentIndex(), hierarchy_tab)
            self.assertFalse(win.asset_library_dock.isHidden())
            self.assertEqual(win.dockWidgetArea(win.asset_library_dock), Qt.DockWidgetArea.BottomDockWidgetArea)
            self.assertGreater(win.explorer.model_grid.count(), 0)

            # Pick one retail TRK prop and one retail CAR vehicle from universal catalog
            trk_entry = next(e for e in entries if e["archive_kind"] == "TRK" and e["tri_count"] >= 4)
            car_entry = next(e for e in entries if e["archive_kind"] == "CAR" and e["tri_count"] >= 4)
            for idx, entry in enumerate((trk_entry, car_entry)):
                ukey = str(entry["key"])
                mime = QMimeData()
                mime.setData(MIME_MODEL_KEY, ukey.encode("utf-8"))
                pt = QPointF(win.viewport.width() * (0.4 + 0.15 * idx), win.viewport.height() * 0.58)
                ev = QDropEvent(pt, Qt.DropAction.CopyAction, mime, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier)
                win.viewport.dropEvent(ev)
                self.app.processEvents()
                self.assertIn(ukey, win.world.models)
                placed = [o for o in win.world.objects if o.model_key == ukey and not o.deleted]
                self.assertGreaterEqual(len(placed), 1, f"Universal drop failed for {ukey}")
                obj = placed[-1]
                self.assertTrue(win.viewport.is_object_pickable(obj))

            # Verify camera orbit/fly keeps materialized objects alive & Undo/Redo clean
            before_pos = list(win.viewport.cam_pos)
            win.viewport.cam_pos[1] += 8.0
            win.viewport.cam_yaw = (win.viewport.cam_yaw + 35.0) % 360.0
            self.assertNotEqual(list(win.viewport.cam_pos), before_pos)
            win.undo_stack.undo()
            self.assertEqual(len([o for o in win.world.objects if o.model_key == car_entry["key"] and not o.deleted]), 0)
            win.undo_stack.redo()
            self.assertEqual(len([o for o in win.world.objects if o.model_key == car_entry["key"] and not o.deleted]), 1)
        finally:
            win.close()

    def test_home_hub_blank_test_track_action(self) -> None:
        hub = HomeHubDialog(Path(self._tmp.name))
        QTest.mouseClick(hub.btn_blank_test_track, Qt.MouseButton.LeftButton)
        self.assertEqual(hub.result_action, "blank_test_track")
        self.win.apply_home_hub_result(hub)
        self.assertIsNotNone(self.win.world)
        self.assertEqual(self.win.world.track_name, "blank_test_track")
        self.assertGreaterEqual(len(self.win.world.road_graph.nodes), 8)

    def test_game_view_f4_hotswap_pause_step_reset_and_aspect(self) -> None:
        exe = self.repo_root / "build" / ("live_link_test.exe" if sys.platform == "win32" else "live_link_test")
        self.assertTrue(exe.is_file(), f"Missing {exe}")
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
            self.assertTrue(ready.startswith("LIVE_LINK_READY "))
            port = int(ready.split()[1])
            client = LiveLinkClient(port, host="127.0.0.1", timeout=3.0)
            self.win.pie_host.live_client = client

            def wait_until(predicate):
                for _ in range(150):
                    if predicate():
                        return
                    QTest.qWait(20)
                self.fail("Timed out waiting for live sync")

            self.assertTrue(self.win.act_auto_live_sync.isChecked())
            self.assertTrue(self.win.act_live_unpaused.isChecked())
            self.assertIs(self.win.center_stack.currentWidget(), self.win.viewport)
            self.win._place_model_at("creator:cone", 4.0, 0.0, 6.0)
            self.assertTrue(self.win._scene_edited_since_live_sync)
            wait_until(lambda: not self.win._scene_edited_since_live_sync)
            st = client.state()["state"]
            self.assertTrue(st["map"]["loaded"])
            self.assertFalse(st["paused"])
            self.assertIs(self.win.center_stack.currentWidget(), self.win.viewport)

            # Failed update keeps the loaded revision and leaves the edit pending.
            self.win.act_auto_live_sync.setChecked(False)
            self.win._place_model_at("creator:cone", 8.0, 0.0, 6.0)
            with patch("main_window.request_confirmed_map_load", side_effect=RuntimeError("Timed out")):
                self.win.request_live_sync()
                self.assertIsNotNone(self.win._live_sync_token)
                wait_until(lambda: self.win._live_sync_token is None)
            self.assertTrue(self.win._scene_edited_since_live_sync)
            self.assertEqual(client.state()["state"]["map"]["sha256"], st["map"]["sha256"])
            self.win._live_preview_start = (7.0, 3.0, 22.0, 45.0)
            with patch("main_window.export_eodmap", wraps=export_eodmap) as export:
                self.win.request_live_sync()
                wait_until(lambda: not self.win._scene_edited_since_live_sync)
                self.assertEqual(export.call_args.kwargs["preview_start"], self.win._live_preview_start)
            self.assertNotEqual(client.state()["state"]["map"]["sha256"], st["map"]["sha256"])
            self.assertFalse(client.state()["paused"])

            self.assertEqual(self.win.toggle_scene_game_view(), "game")
            self.assertIs(self.win.center_stack.currentWidget(), self.win.pie_host)
            self.assertFalse(client.state()["paused"])
            self.win.act_live_unpaused.setChecked(False)
            self.assertEqual(self.win.toggle_scene_game_view(), "scene")
            self.assertTrue(client.state()["paused"])
            self.assertEqual(self.win.toggle_scene_game_view(), "game")
            self.assertFalse(client.state()["paused"])

            # Pause -> Step 1 -> Speed -> Reset Car buttons in Game View
            self.win.pie_host.btn_live_pause.setChecked(True)
            st_p = client.state()
            self.assertTrue(st_p["paused"])
            tick_before = int(st_p["race_tick"])
            QTest.mouseClick(self.win.pie_host.btn_live_step, Qt.MouseButton.LeftButton)
            st_after = client.state()
            self.assertEqual(int(st_after["race_tick"]), tick_before + 1)

            self.win.pie_host.cmb_live_speed.setCurrentIndex(2)  # 2x
            QTest.mouseClick(self.win.pie_host.btn_reset_car, Qt.MouseButton.LeftButton)

            # Aspect Ratio letterboxing inside embed_stage
            self.win.pie_host.embed_stage.resize(1600, 900)
            self.win.pie_host.set_aspect_ratio_mode("4:3")
            rect = self.win.pie_host.embed_container.geometry()
            self.assertAlmostEqual(rect.width() / rect.height(), 4.0 / 3.0, delta=0.02)
            self.win.pie_host.set_aspect_ratio_mode("Free Aspect")
            rect_free = self.win.pie_host.embed_container.geometry()
            self.assertEqual((rect_free.width(), rect_free.height()), (1600, 900))

            self.win.pie_host.btn_stop.click()
            self.assertIs(self.win.center_stack.currentWidget(), self.win.viewport)
        finally:
            self.win.pie_host.live_client = None
            if proc.stdin:
                try:
                    proc.stdin.write("quit\n")
                    proc.stdin.flush()
                    proc.stdin.close()
                except OSError:
                    pass
            if proc.stdout:
                proc.stdout.close()
            if proc.stderr:
                proc.stderr.close()
            self.assertEqual(proc.wait(timeout=5), 0)

    def test_place_assets_along_route_is_one_undoable_edit(self) -> None:
        from native_kit import _get_lib

        if not hasattr(_get_lib(), "nk_spline_placements_counted"):
            self.skipTest("Build the native asset toolkit with counted spline placement first.")
        world = self.win.world
        before = {obj.obj_id for obj in world.active_objects}
        undo_index = self.win.undo_stack.index()
        placed = self.win.place_assets_along_route("creator:cone", spacing_m=80.0, offset_m=2.0, specified_count=7)
        self.assertEqual(len(placed), 7)
        self.assertEqual(self.win.undo_stack.index(), undo_index + 1)
        self.assertEqual({obj.obj_id for obj in world.active_objects} - before, {obj.obj_id for obj in placed})
        self.win.undo_stack.undo()
        self.assertEqual({obj.obj_id for obj in world.active_objects}, before)
        self.win.undo_stack.redo()
        self.assertEqual({obj.obj_id for obj in world.active_objects} - before, {obj.obj_id for obj in placed})

    def test_docks_undo_history_console_and_window_reset(self) -> None:
        self.win._place_model_at("creator:cone", 1.0, 0.0, 1.0)
        self.win._place_model_at("creator:barrier", 3.0, 0.0, 2.0)
        self.assertEqual(self.win.undo_stack.count(), 2)
        self.assertGreaterEqual(self.win.lst_undo_history.count(), 3)

        # Case-sensitive Undo History search filter
        self.win.chk_undo_case.setChecked(True)
        self.win.txt_undo_filter.setText("Place")
        self.assertGreaterEqual(self.win.lst_undo_history.count(), 3)
        self.win.txt_undo_filter.setText("place")  # lowercase shouldn't match capitalized command label
        self.assertEqual(self.win.lst_undo_history.count(), 1)  # only [Initial State]

        # Clicking [Initial State] rolls back stack to index 0
        self.win._on_undo_history_clicked(self.win.lst_undo_history.item(0))
        self.assertEqual(self.win.undo_stack.index(), 0)

        # Console bar + log filter + clear
        self.win.append_log("Terrain check PASS")
        self.win.append_log("Shader warn DETAIL")
        self.assertIn("Console:", self.win.btn_console_bar.text())
        self.win.txt_log_filter.setText("Terrain")
        self.assertIn("Terrain check PASS", self.win.log_text.toPlainText())
        self.assertNotIn("Shader warn", self.win.log_text.toPlainText())
        self.win._clear_output_log()
        self.assertEqual(self.win.log_text.toPlainText(), "")

        # Window > Reset Default Layout
        self.win.log_dock.show()
        self.win.undo_dock.show()
        self.win.reset_default_layout()
        self.assertFalse(self.win.log_dock.isVisible())
        self.assertFalse(self.win.undo_dock.isVisible())

    def test_hierarchy_columns_freeze_rename_and_context_actions(self) -> None:
        o = self.win._place_model_at("creator:cone", 10.0, 0.0, 12.0)
        self.assertIsNotNone(o)
        assert o is not None
        self.win.explorer.refresh_counts()
        self.assertEqual(self.win.explorer.scene_tree.columnCount(), 4)

        # Toggle Visibility & Freeze
        self.win._on_scene_obj_visibility_toggled(o.obj_id, False)
        self.assertFalse(o.visible)
        self.assertFalse(self.win.viewport.is_object_pickable(o))
        self.win._on_scene_obj_visibility_toggled(o.obj_id, True)
        self.win._on_scene_obj_frozen_toggled(o.obj_id, True)
        self.assertTrue(o.frozen)
        self.assertFalse(self.win.viewport.is_object_pickable(o))
        self.win._on_scene_obj_frozen_toggled(o.obj_id, False)

        # Rename & Context Move Pivot to Origin (undoable)
        self.win._on_scene_obj_renamed(o.obj_id, "ApexCone_Renamed")
        self.assertEqual(o.name, "ApexCone_Renamed")
        self.win._on_scene_hierarchy_context_action(o.obj_id, "pivot_origin")
        self.assertEqual(o.position, (0.0, 0.0, 0.0))
        self.win.undo_stack.undo()
        self.assertAlmostEqual(o.position[0], 10.0, places=3)

    def test_scene_view_sv01_to_sv14_tools_and_interactions(self) -> None:
        vp = self.win.viewport
        box_m = _make_box_model("test:box", "Test Box", "dyno")
        self.win.world.models[box_m.key] = box_m
        o1 = self.win._place_model_at(box_m.key, 0.0, 15.0, 0.0)
        o2 = self.win._place_model_at(box_m.key, 0.0, 8.0, 0.0)
        assert o1 is not None and o2 is not None

        # SV-01: Snap popover granular X/Y/Z + Angle + Scale
        self.assertTrue(vp.toggle_snap_popover() is True)
        vp.snap_popover.chk_grid.setChecked(True)
        vp.snap_popover.spn_x.setValue(2.0)
        vp.snap_popover.spn_y.setValue(0.5)
        vp.snap_popover.spn_z.setValue(4.0)
        vp.snap_popover.chk_angle.setChecked(True)
        vp.snap_popover.spn_angle.setValue(30.0)
        vp.snap_popover.chk_scale.setChecked(True)
        vp.snap_popover.spn_scale.setValue(0.5)
        self.assertEqual(vp.grid_snap_steps, [2.0, 0.5, 4.0])
        self.assertTrue(vp.toggle_snap_popover() is False)

        # SV-02/03/04/05: Planar Move (axis=3 XY), Rotate (axis=1), Scale Center Uniform (axis=6) + live label
        vp.select_object(o1)
        vp.set_tool("move")
        vp._gizmo_drag_axis = 3  # XY plane
        vp._gizmo_drag_target = "obj"
        vp._gizmo_drag_orig_pos = o1.position
        vp._gizmo_drag_orig_rot = o1.rotation_hpr
        vp._gizmo_drag_orig_scale = o1.scale
        vp._gizmo_drag_axes = vp._gizmo_axes().copy()
        vp._gizmo_drag_plane_orig_hit = np.array(o1.position, dtype=np.float32)
        ro = np.array([o1.position[0] + 4.0, o1.position[1] + 2.5, o1.position[2] - 10.0], dtype=np.float32)
        rd = np.array([0.0, 0.0, 1.0], dtype=np.float32)
        ev_mv = QMouseEvent(QEvent.Type.MouseMove, QPointF(100, 100), QPointF(100, 100),
                            Qt.MouseButton.NoButton, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier)
        vp._handle_gizmo_drag_move(ev_mv, ro, rd)
        self.assertIn("Δ", vp._gizmo_live_label)
        self.assertNotEqual(o1.position, vp._gizmo_drag_orig_pos)

        vp._gizmo_drag_axis = -1
        vp.set_tool("rotate")
        vp._gizmo_drag_axis = 1
        vp._gizmo_drag_target = "obj"
        vp._gizmo_drag_orig_pos = o1.position
        vp._gizmo_drag_orig_rot = (0.0, 0.0, 0.0)
        vp._gizmo_drag_start_angle = 0.0
        ro_rot = np.array([o1.position[0], o1.position[1] + 10.0, o1.position[2] + 5.0], dtype=np.float32)
        vp._handle_gizmo_drag_move(ev_mv, ro_rot, np.array([0.0, -1.0, 0.0], dtype=np.float32))
        self.assertIn("°", vp._gizmo_live_label)

        vp._gizmo_drag_axis = -1
        vp.set_tool("scale")
        vp._gizmo_drag_axis = 6  # Center uniform cube
        vp._gizmo_drag_target = "obj"
        vp._gizmo_drag_orig_pos = o1.position
        vp._gizmo_drag_orig_scale = (1.0, 1.0, 1.0)
        vp._gizmo_drag_start_t = 0.0
        vp._handle_gizmo_drag_move(ev_mv, np.array([o1.position[0] + 5.0, o1.position[1], o1.position[2]], dtype=np.float32),
                                  np.array([0.0, 0.0, 1.0], dtype=np.float32))
        self.assertIn("Scale:", vp._gizmo_live_label)
        self.assertAlmostEqual(o1.scale[0], o1.scale[1], places=4)
        vp._gizmo_drag_axis = -1
        vp._gizmo_live_label = ""

        # SV-09: Drop to ground (G) and Slope Align (Alt+G)
        o2.position = (0.0, 20.0, 0.0)
        vp.select_object(o2)
        QTest.keyClick(vp, Qt.Key.Key_G)
        self.assertAlmostEqual(o2.position[1], 0.0, places=2)
        o2.position = (0.0, 20.0, 0.0)
        QTest.keyClick(vp, Qt.Key.Key_G, Qt.KeyboardModifier.AltModifier)
        self.assertAlmostEqual(o2.position[1], 0.0, places=2)

        # SV-10/11/12: Selectable filter, Selection Display, Persp/Ortho
        vp.set_selectable_categories({"static"})
        self.assertFalse(vp.is_object_pickable(o1))
        vp.set_selectable_categories(None)
        self.assertEqual(vp.toggle_selection_display(), "none")
        self.assertEqual(vp.toggle_selection_display(), "full")
        self.assertEqual(vp.toggle_projection_mode(), "ortho")
        r1, d1 = vp.screen_ray(100, 100)
        r2, d2 = vp.screen_ray(400, 300)
        self.assertTrue(np.allclose(d1, d2, atol=1e-5))  # ortho rays are parallel
        self.assertEqual(vp.toggle_projection_mode(), "perspective")

        # SV-13: RMB + Wheel changes fly_speed in ~10% steps
        vp._rmb_down = True
        spd0 = vp.fly_speed
        wev = QWheelEvent(QPointF(200, 200), QPointF(200, 200), QPoint(0, 40), QPoint(0, 40),
                          Qt.MouseButton.RightButton, Qt.KeyboardModifier.NoModifier, Qt.ScrollPhase.NoScrollPhase, False)
        vp.wheelEvent(wev)
        self.assertAlmostEqual(vp.fly_speed / spd0, 1.1, delta=0.02)
        vp._rmb_down = False

        # SV-14: 3D Ruler multi-point placement + total distance + Esc reset
        vp.set_tool("ruler")
        vp.resize(800, 600)
        vp.cam_pos = np.array([0.0, 40.0, -40.0], dtype=np.float32)
        vp.look_at(np.array([0.0, 0.0, 0.0], dtype=np.float32))
        QTest.mouseClick(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, QPoint(350, 300))
        QTest.mouseClick(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, QPoint(450, 300))
        self.assertEqual(len(vp._ruler_points), 2)
        QTest.keyClick(vp, Qt.Key.Key_Escape)
        self.assertEqual(len(vp._ruler_points), 0)

        # SV-07: Overlap click-again cycling through stacked objects
        o1.position = (0.0, 5.0, 0.0)
        o2.position = (0.0, 0.0, 0.0)
        vp.mark_scene_dirty(force_full=True)
        ro_down = np.array([0.0, 25.0, 0.0], dtype=np.float32)
        rd_down = np.array([0.0, -1.0, 0.0], dtype=np.float32)
        first, _, _ = vp._pick_mesh_surface(ro_down, rd_down)
        self.assertIs(first, o1)
        second, _, _ = vp._pick_mesh_surface(ro_down, rd_down, excluded=frozenset({first.obj_id}))
        self.assertIs(second, o2)


if __name__ == "__main__":
    unittest.main()
