"""Real Qt GUI verification tests for Post-M1 Fix A:
1. Anti-Potemkin UI (Decision 29): only working modes (Scene Edit, Navigation) visible.
2. Clean Viewport: show_roads=False in Scene Edit, auto-enabled in Navigation, restored cleanly.
3. Clean Asset Library: raw sub-meshes (shadow_*, branch_*, *_lod*, *_col*, etc.) hidden behind
   'Show Raw Sub-Meshes' checkbox by default.
4. Zero-Blank-Screen Plume DLL Startup (Decision 20): os.add_dll_directory loads real built
   eod_editor_plume.dll even on stripped PATH; missing/broken DLL auto-falls back to Classic
   OpenGL preview with non-blocking warning toast and zero dark error screen.
5. Clean Shutdown Autosave (Decision 19): clean close clears stale autosaves so recovery
   banners don't nag on normal relaunch, while crash (unclosed) keeps recovery available.
"""
from __future__ import annotations

import os
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest.mock import patch

os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")

import numpy as np
from PySide6.QtCore import QPoint, Qt
from PySide6.QtGui import QImage
from PySide6.QtTest import QTest
from PySide6.QtWidgets import QApplication, QPushButton

EDITOR_DIR = Path(__file__).resolve().parent
REPO_ROOT = EDITOR_DIR.parents[1]
if str(EDITOR_DIR) not in sys.path:
    sys.path.insert(0, str(EDITOR_DIR))

import world_loader as wl
from app import configure_opengl_format
from main_window import EodWorldEditorWindow
from project_state import autosave_path_for, save_project_overlay
from workers import shutdown_editor_workers


def _make_model(key: str, name: str, category: str = "prop-catalog", half_extent: float = 2.0) -> wl.WorldModel:
    h = float(half_extent)
    corners = np.array(
        [
            [-h, -h, -h], [+h, -h, -h], [+h, +h, -h], [-h, +h, -h],
            [-h, -h, +h], [+h, -h, +h], [+h, +h, +h], [-h, +h, +h],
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
    part = wl.MeshPart(
        texture="",
        vertices=np.asarray(verts, dtype=np.float32),
        indices=np.asarray(inds, dtype=np.uint32),
        tri_count=len(inds) // 3,
    )
    return wl.WorldModel(
        key=key,
        name=name,
        category=category,
        model_store="test",
        hash_hex=f"h_{key}",
        parts=[part],
        tri_count=part.tri_count,
        textures=[],
        bbox_min=np.array([-h, -h, -h], dtype=np.float32),
        bbox_max=np.array([+h, +h, +h], dtype=np.float32),
        pivot=(0.0, 0.0, 0.0),
        placed_by_map=True,
    )


def _qimage_rgb_array(img: QImage) -> np.ndarray:
    conv = img.convertToFormat(QImage.Format.Format_RGBA8888)
    arr = np.frombuffer(conv.constBits(), dtype=np.uint8).reshape(conv.height(), conv.bytesPerLine())
    return arr[:, : conv.width() * 4].reshape(conv.height(), conv.width(), 4)[:, :, :3].copy()


class TestPostM1FixA(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        configure_opengl_format()
        cls.app = QApplication.instance() or QApplication(["post-m1-fix-a-test"])

    @classmethod
    def tearDownClass(cls) -> None:
        shutdown_editor_workers()

    def setUp(self) -> None:
        self._tmpdir = tempfile.TemporaryDirectory(prefix="eod-fix-a-")
        self._appdata = Path(self._tmpdir.name) / "appdata"
        self._appdata.mkdir(parents=True, exist_ok=True)
        self._env_patch = patch.dict(
            os.environ,
            {
                "EOD_EDITOR_APPDATA": str(self._appdata),
                "EOD_EDITOR_NO_PROMPTS": "1",
            },
        )
        self._env_patch.start()

    def tearDown(self) -> None:
        self._env_patch.stop()
        self.app.processEvents()
        self._tmpdir.cleanup()

    def _new_window(self) -> EodWorldEditorWindow:
        win = EodWorldEditorWindow(
            game_dir=Path(self._tmpdir.name) / "empty_game",
            auto_load=False,
            show_home_hub=False,
        )
        win.resize(1240, 780)
        return win

    # 1 & 2. Anti-Potemkin mode bar + Clean Viewport road visibility transitions
    def test_anti_potemkin_modes_and_clean_viewport_roads(self) -> None:
        win = self._new_window()
        try:
            world = win.new_blank_test_track(prompt_discard=False)
            assert world is not None
            win.show()
            self.app.processEvents()

            # Only working modes ("Scene Edit", "Navigation") are visible in the top mode bar
            self.assertEqual(win.TRACK_EDIT_MODES, ("Scene Edit", "Navigation"))
            visible_mode_btns = [
                b.text() for b in win.track_edit_bar.findChildren(QPushButton) if b.isVisible()
            ]
            self.assertEqual(visible_mode_btns, ["Scene Edit", "Navigation"])

            for unimplemented in ("Terrain Paint", "Terrain Decals", "Foliage Paint"):
                btn = win.track_mode_buttons[unimplemented]
                self.assertFalse(btn.isVisible(), f"{unimplemented} must not be visible")
                self.assertFalse(btn.isEnabled(), f"{unimplemented} must not be enabled")
                win.set_track_edit_mode(unimplemented)
                self.assertEqual(win.active_track_edit_mode, "Scene Edit")

            # Scene Edit defaults to show_roads=False (clean viewport)
            vp = win.viewport
            self.assertEqual(win.active_track_edit_mode, "Scene Edit")
            self.assertFalse(vp.show_roads)
            self.assertFalse(win.act_v_roads.isChecked())
            self.assertFalse(win.explorer.layer_checks["roads"].isChecked())

            # Clicking a road node position in Scene Edit does NOT select hidden road nodes
            node = next(iter(world.road_graph.nodes.values()))
            vp.cam_pos = np.array([node.x, node.y + 30.0, node.z - 30.0], dtype=np.float32)
            vp.look_at(np.array([node.x, node.y, node.z], dtype=np.float32))
            sp = vp.world_to_screen(np.array([node.x, node.y + 0.65, node.z], dtype=np.float32))
            self.assertIsNotNone(sp)
            assert sp is not None
            QTest.mouseClick(vp, Qt.MouseButton.LeftButton, pos=QPoint(int(round(sp[0])), int(round(sp[1]))))
            self.assertIsNone(vp.selected_road_node_id)

            # Verify Plume overlay builder emits zero road geometry while hidden
            _top0, depth0 = vp._build_plume_overlay_verts()
            depth_count_hidden = 0 if depth0 is None else len(depth0)

            # Clicking Navigation mode auto-enables show_roads=True + syncs menu & layer check
            QTest.mouseClick(win.track_mode_buttons["Navigation"], Qt.MouseButton.LeftButton)
            self.app.processEvents()
            self.assertEqual(win.active_track_edit_mode, "Navigation")
            self.assertTrue(vp.show_roads)
            self.assertTrue(win.act_v_roads.isChecked())
            self.assertTrue(win.explorer.layer_checks["roads"].isChecked())

            # Overlay builder now includes road ribbons & node markers, and node is pickable
            _top1, depth1 = vp._build_plume_overlay_verts()
            depth_count_nav = 0 if depth1 is None else len(depth1)
            self.assertGreater(depth_count_nav, depth_count_hidden)

            QTest.mouseClick(vp, Qt.MouseButton.LeftButton, pos=QPoint(int(round(sp[0])), int(round(sp[1]))))
            self.assertEqual(vp.selected_road_node_id, node.node_id)

            # Returning to Scene Edit cleanly restores show_roads=False
            QTest.mouseClick(win.track_mode_buttons["Scene Edit"], Qt.MouseButton.LeftButton)
            self.app.processEvents()
            self.assertEqual(win.active_track_edit_mode, "Scene Edit")
            self.assertFalse(vp.show_roads)
            self.assertFalse(win.act_v_roads.isChecked())
            self.assertFalse(win.explorer.layer_checks["roads"].isChecked())

            # Explicit user toggle in Scene Edit is preserved across Navigation round-trip
            win.act_v_roads.trigger()
            self.assertTrue(vp.show_roads)
            QTest.mouseClick(win.track_mode_buttons["Navigation"], Qt.MouseButton.LeftButton)
            self.assertTrue(vp.show_roads)
            QTest.mouseClick(win.track_mode_buttons["Scene Edit"], Qt.MouseButton.LeftButton)
            self.assertTrue(vp.show_roads)
            win.act_v_roads.trigger()
            self.assertFalse(vp.show_roads)
        finally:
            win.close()

    # 3. Clean Asset Library filters internal raw sub-mesh fragments by default
    def test_clean_asset_library_filters_raw_submeshes(self) -> None:
        win = self._new_window()
        try:
            world = win.new_blank_test_track(prompt_discard=False)
            assert world is not None

            clean_models = [
                _make_model("m_crate", "WoodenCrate"),
                _make_model("m_stand", "Grandstand"),
                _make_model("m_oak", "OakTree"),
                _make_model("m_colpost", "color_post"),
                _make_model("m_column", "column_stone"),
                _make_model("m_lodge", "lodge_cabin"),
            ]
            raw_models = [
                _make_model("m_sh1", "shadow_4e858"),
                _make_model("m_sh2", "1shadow_135f78"),
                _make_model("m_br", "branch_01"),
                _make_model("m_lod1", "tree_lod1"),
                _make_model("m_lodf", "lod-f_1d68f8"),
                _make_model("m_lodsh", "lod-sh_1cdc08"),
                _make_model("m_col1", "ramp_col"),
                _make_model("m_col2", "wall_col0"),
                _make_model("m_shad", "st-shad_e02e8"),
            ]
            world.models = {m.key: m for m in clean_models + raw_models}
            win.explorer.set_world(world)
            win.show()
            self.app.processEvents()

            exp = win.explorer
            self.assertFalse(exp.chk_show_raw_submeshes.isChecked())

            def listed_keys() -> set[str]:
                return {
                    str(exp.model_grid.item(i).data(Qt.ItemDataRole.UserRole))
                    for i in range(exp.model_grid.count())
                }

            keys_default = listed_keys()
            self.assertEqual(keys_default, {m.key for m in clean_models})
            self.assertEqual(exp.model_filter.itemText(0), f"All models ({len(clean_models)})")

            # Universal catalog also respects the Show Raw Sub-Meshes filter
            exp.set_universal_catalog([
                {"key": "u:cone", "name": "W_Cone [RACE]", "category": "dyno", "tri_count": 12},
                {"key": "u:shadow", "name": "shadow.tex [AFTON]", "category": "static", "tri_count": 4},
                {"key": "u:lod", "name": "lod-f.tex [AFTON]", "category": "billboard", "tri_count": 2},
            ])
            exp.btn_universal_lib.setChecked(True)
            self.app.processEvents()
            keys_univ_clean = listed_keys()
            self.assertIn("u:cone", keys_univ_clean)
            self.assertNotIn("u:shadow", keys_univ_clean)
            self.assertNotIn("u:lod", keys_univ_clean)

            # Real user click on 'Show Raw Sub-Meshes' checkbox reveals raw fragments
            chk_pos = QPoint(10, max(4, exp.chk_show_raw_submeshes.height() // 2))
            QTest.mouseClick(exp.chk_show_raw_submeshes, Qt.MouseButton.LeftButton, pos=chk_pos)
            self.app.processEvents()
            self.assertTrue(exp.chk_show_raw_submeshes.isChecked())
            keys_with_raw = listed_keys()
            self.assertTrue({m.key for m in raw_models}.issubset(keys_with_raw))
            self.assertIn("u:shadow", keys_with_raw)
            self.assertIn("u:lod", keys_with_raw)
            self.assertEqual(exp.model_filter.itemText(0), f"All models ({len(clean_models) + len(raw_models)})")

            # Unchecking hides them again
            QTest.mouseClick(exp.chk_show_raw_submeshes, Qt.MouseButton.LeftButton, pos=chk_pos)
            self.app.processEvents()
            self.assertFalse(exp.chk_show_raw_submeshes.isChecked())
            self.assertEqual(listed_keys(), keys_univ_clean)
        finally:
            win.close()

    # 4a. Real Windows DLL loading on stripped PATH via os.add_dll_directory
    @unittest.skipUnless(sys.platform == "win32", "Windows DLL search test")
    def test_windows_plume_dll_loads_on_stripped_path(self) -> None:
        plume_dll = REPO_ROOT / "build" / "eod_editor_plume.dll"
        if not plume_dll.is_file():
            self.skipTest(f"Missing built DLL at {plume_dll}")

        env = os.environ.copy()
        sys_root = env.get("SystemRoot", r"C:\WINDOWS")
        env["PATH"] = f"{sys_root}\\System32;{sys_root}"
        code = (
            "import ctypes, sys; "
            f"sys.path.insert(0, {str(EDITOR_DIR)!r}); "
            "from app import configure_bundled_runtime; "
            "configure_bundled_runtime(); "
            f"lib = ctypes.CDLL({str(plume_dll)!r}); "
            "assert hasattr(lib, 'eod_plume_view_create')"
        )
        res = subprocess.run([sys.executable, "-c", code], env=env, capture_output=True, text=True, timeout=20)
        self.assertEqual(res.returncode, 0, f"stdout={res.stdout}\nstderr={res.stderr}")

    # 4b. Missing / unloadable Plume DLL falls back cleanly to Classic OpenGL with warning toast (no dark screen)
    def test_missing_and_broken_plume_dll_fallback_renders_classic_no_dark_screen(self) -> None:
        missing_dll = Path(self._tmpdir.name) / "nonexistent_plume.dll"
        broken_dll = Path(self._tmpdir.name) / "broken_plume.dll"
        broken_dll.write_bytes(b"NOT_A_VALID_PE_BINARY")

        for label, dll_path in (("missing", missing_dll), ("broken", broken_dll)):
            with self.subTest(case=label), patch.dict(os.environ, {"EOD_EDITOR_PLUME_LIBRARY": str(dll_path)}):
                win = self._new_window()
                try:
                    world = win.new_blank_test_track(prompt_discard=False)
                    assert world is not None
                    vp = win.viewport
                    if label == "missing":
                        # Missing file: starts in Classic ('ps2'), never shows dark _plume_error screen
                        self.assertEqual(vp.render_mode, "ps2")
                    else:
                        # Unloadable DLL file found on disk: starts as 'plume' and falls back on paint/load
                        self.assertEqual(vp.render_mode, "plume")

                    win.show()
                    self.app.processEvents()
                    vp.repaint()
                    self.app.processEvents()

                    # Force trying to switch back to Plume HQ via combo box -> must immediately fall back cleanly
                    idx_plume = win.cmb_renderer_mode.findData("plume")
                    win.cmb_renderer_mode.setCurrentIndex(idx_plume)
                    self.app.processEvents()
                    vp.repaint()
                    self.app.processEvents()

                    self.assertEqual(vp.render_mode, "ps2")
                    self.assertEqual(win.cmb_renderer_mode.currentData(), "ps2")
                    self.assertFalse(vp._plume_error.isVisible(), "Dark full-viewport error label must stay hidden")
                    self.assertTrue(vp._plume_toast.isVisible(), "Non-blocking fallback warning toast must be visible")
                    self.assertIn("Classic OpenGL", vp._plume_toast.text())
                    # Toast must be a compact non-blocking strip (< 12% of viewport area)
                    toast_area = vp._plume_toast.width() * vp._plume_toast.height()
                    vp_area = max(1, vp.width() * vp.height())
                    self.assertLess(toast_area / vp_area, 0.12)
                    self.assertLessEqual(vp._plume_toast.height(), 56)

                    # Framebuffer check when GL context is available (desktop WGL), plus widget grab check in all modes
                    fb = vp.grabFramebuffer()
                    if not fb.isNull():
                        arr = _qimage_rgb_array(fb)
                        self.assertGreater(float(arr.mean()), 40.0, "Classic fallback framebuffer must not be dark/blank")
                        self.assertGreater(float(arr.std()), 8.0, "Classic fallback framebuffer must render varied 3D pixels")
                    else:
                        pm = vp.grab().toImage()
                        arr = _qimage_rgb_array(pm)
                        # Old broken #1c2129 dark screen had RGB=(28,33,41), mean ~34
                        self.assertGreater(float(arr.mean()), 50.0, "Viewport widget must not show dark #1c2129 error screen")
                finally:
                    win.close()

    # 5. Clean shutdown clears stale autosave files; simulated crash keeps recovery banner
    def test_clean_shutdown_clears_autosave_but_crash_keeps_recovery(self) -> None:
        # Part A: Clean shutdown clears unsaved-track autosave -> relaunch shows no banner
        win1 = self._new_window()
        world1 = win1.new_blank_test_track(prompt_discard=False)
        assert world1 is not None
        win1._place_model_at("creator:cone", 5.0, 0.0, 8.0)
        auto_unsaved = win1.trigger_background_autosave(force=True, synchronous=True)
        self.assertIsNotNone(auto_unsaved)
        assert auto_unsaved is not None
        self.assertTrue(auto_unsaved.is_file())
        win1.close()
        self.app.processEvents()
        self.assertFalse(auto_unsaved.exists(), "Clean shutdown must remove stale unsaved autosave")

        win2 = self._new_window()
        try:
            win2.new_blank_test_track(prompt_discard=False)
            self.assertTrue(win2.autosave_banner.isHidden())
            self.assertIsNone(win2._pending_recovery_path)
        finally:
            win2.close()

        # Part B: Saved project with stale crash autosave detected -> clean close clears it -> next launch clean
        proj_path = Path(self._tmpdir.name) / "recovery_test.eodworld.json"
        win3 = self._new_window()
        w3 = win3.new_blank_test_track(prompt_discard=False)
        assert w3 is not None
        win3.project_name = "Recovery Test"
        win3.project_path = save_project_overlay(proj_path, "Recovery Test", w3)
        win3._place_model_at("creator:cone", 9.0, 0.0, 4.0)
        auto_saved = win3.trigger_background_autosave(force=True, synchronous=True)
        assert auto_saved is not None
        self.assertTrue(auto_saved.is_file())
        t_future = proj_path.stat().st_mtime + 5.0
        os.utime(auto_saved, (t_future, t_future))

        # Verify crash recovery detects it before clean close (simulating relaunch after crash)
        found = win3.check_autosave_recovery(proj_path)
        self.assertEqual(found, auto_saved)
        self.assertFalse(win3.autosave_banner.isHidden())

        # Clean close clears the stale autosave so subsequent normal relaunch does not nag
        win3.close()
        self.app.processEvents()
        self.assertFalse(auto_saved.exists(), "Clean shutdown must clear stale recovery autosave")

        win4 = self._new_window()
        try:
            w4 = win4.new_blank_test_track(prompt_discard=False)
            assert w4 is not None
            win4.project_name = "Recovery Test"
            win4.project_path = proj_path
            self.assertIsNone(win4.check_autosave_recovery(proj_path))
            self.assertTrue(win4.autosave_banner.isHidden())
        finally:
            win4.close()


if __name__ == "__main__":
    unittest.main()
