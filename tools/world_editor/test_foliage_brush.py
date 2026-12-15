"""Check the foliage palette and undoable paint and erase strokes."""
from dataclasses import replace
import random
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import numpy as np
from PySide6.QtCore import QPoint, Qt
from PySide6.QtGui import QUndoStack
from PySide6.QtTest import QTest
from PySide6.QtWidgets import QApplication

from blank_track import create_blank_test_track
from explorer_panel import ExplorerPanel
from project_state import MultiDeleteObjectsCommand, ScatterPlaceCommand
from viewport_gl import ViewportGL
from world_loader import WorldModel, WorldObject


class TestFoliageBrush(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.app = QApplication.instance() or QApplication(["foliage-brush-test"])

    def setUp(self):
        self.world = create_blank_test_track(size_m=64)
        self.viewport = ViewportGL()
        self.viewport.resize(700, 420)
        self.viewport.set_world(self.world)
        self.addCleanup(self.viewport.close)
        self.stack = QUndoStack()
        self.batches = []
        self.reed = WorldObject(
            obj_id="reed", name="Reeds", model_key="reed", source="Placed by the editor",
            category="billboard", subtype="", section_mlist="editor_layer", model_store="AFTON.TRK::track.env",
            hash_hex="01", tri_count=2, textures=["reeds2.tex"], position=(10, 0, 10),
        )
        self.imported = replace(
            self.reed, obj_id="imported", name="Imported grass", model_key="imported",
            category="foliage", model_store="imported:grass", textures=["grass.dds"], position=(22, 0, 10),
        )
        self.retail = replace(self.reed, obj_id="retail", source="Retail")
        self.prop = replace(self.reed, obj_id="prop", name="Post", category="static", textures=["sign.tex"])
        self.frozen = replace(self.reed, obj_id="frozen", frozen=True)
        self.hidden = replace(self.reed, obj_id="hidden", visible=False)
        self.hidden_layer = replace(
            self.imported, obj_id="hidden_layer", model_key="hidden_layer", category="trees", position=(10, 0, 10),
        )
        self.viewport.layer_visibility["trees"] = False
        self.outside = replace(self.reed, obj_id="outside", position=(10, 0, 20))
        self.world.objects.extend((self.reed, self.imported, self.retail, self.prop, self.frozen,
                                   self.hidden, self.hidden_layer, self.outside))

    def activate_erase(self):
        self.viewport.set_foliage_brush_enabled(True)
        self.viewport.set_tool("scatter")
        self.viewport.scatter_hud.spn_radius.setValue(3)
        self.viewport.foliageEraseStrokeCompleted.connect(self.commit)
        self.assertFalse(self.viewport.scatter_hud.btn_erase.isHidden())
        self.viewport.scatter_hud.btn_erase.click()

    def commit(self, objects):
        self.batches.append([obj.obj_id for obj in objects])
        self.stack.push(MultiDeleteObjectsCommand(self.world, objects, label="Erase Foliage"))

    def test_drag_erases_authored_foliage_once_and_undo_restores_it(self):
        self.activate_erase()
        # One sparse event crosses the imported plant. Swept erase must include it.
        with patch.object(self.viewport, "_raycast_terrain_point", side_effect=[
            np.array([9, 0, 10]), np.array([33, 0, 10]), np.array([33, 0, 10]),
        ]):
            QTest.mousePress(self.viewport, Qt.MouseButton.LeftButton, pos=QPoint(100, 100))
            QTest.mouseMove(self.viewport, QPoint(200, 100))
            self.assertEqual(self.stack.count(), 0)
            QTest.mouseRelease(self.viewport, Qt.MouseButton.LeftButton, pos=QPoint(200, 100))

        self.assertEqual(self.batches, [["reed", "imported"]])
        self.assertEqual(self.stack.count(), 1)
        self.assertEqual({obj.obj_id for obj in self.world.objects if obj.deleted}, {"reed", "imported"})
        self.stack.undo()
        self.assertFalse(any(obj.deleted for obj in self.world.objects))
        self.stack.redo()
        self.assertTrue(self.reed.deleted and self.imported.deleted)

    def test_escape_cancels_an_erase_and_leaving_foliage_resets_the_toggle(self):
        self.activate_erase()
        with patch.object(self.viewport, "_raycast_terrain_point", return_value=np.array([10, 0, 10])):
            QTest.mousePress(self.viewport, Qt.MouseButton.LeftButton, pos=QPoint(100, 100))
            QTest.keyClick(self.viewport, Qt.Key.Key_Escape)
            QTest.mouseRelease(self.viewport, Qt.MouseButton.LeftButton, pos=QPoint(100, 100))
        self.assertFalse(self.batches)
        self.assertFalse(self.reed.deleted)
        self.viewport.set_foliage_brush_enabled(False)
        self.assertTrue(self.viewport.scatter_hud.btn_erase.isHidden())
        self.assertFalse(self.viewport.scatter_hud.btn_erase.isChecked())


    def _add_foliage_palette_assets(self) -> None:
        for obj in (self.reed, self.imported, replace(self.prop, model_key="prop")):
            self.world.models[obj.model_key] = WorldModel(
                key=obj.model_key, name=obj.name, category=obj.category,
                model_store=obj.model_store, hash_hex=obj.hash_hex, parts=[], tri_count=obj.tri_count,
                textures=obj.textures, bbox_min=np.zeros(3), bbox_max=np.ones(3), pivot=(0, 0, 0),
            )

    def test_asset_library_passes_multiple_selected_plants_to_scatter(self) -> None:
        self._add_foliage_palette_assets()
        explorer = ExplorerPanel()
        self.addCleanup(explorer.close)
        with patch.object(explorer, "_start_thumb_worker"):
            explorer.set_world(self.world)
            explorer.model_filter.setCurrentIndex(explorer.model_filter.findData("foliage"))
            grid = explorer.model_grid
            keys = [grid.item(i).data(Qt.ItemDataRole.UserRole) for i in range(grid.count())]
            self.assertCountEqual(keys, ["reed", "imported"])
            for i in range(grid.count()):
                grid.item(i).setSelected(True)

            painted = []
            explorer.foliageScatterRequested.connect(painted.append)
            explorer.btn_scatter.click()
            self.assertEqual(len(painted), 1)
            self.assertCountEqual(painted[0], keys)

            explorer._rebuild_model_grid()
            self.assertCountEqual(explorer._selected_model_keys(), keys)
            grid.clearSelection()
            self.assertFalse(explorer.btn_scatter.isEnabled())
            explorer.btn_scatter.click()
            self.assertEqual(len(painted), 1)

    def test_one_paint_stroke_places_both_species_and_undoes_together(self) -> None:
        self._add_foliage_palette_assets()
        self.viewport.set_foliage_brush_enabled(True)
        self.viewport.set_tool("scatter")
        self.viewport.set_ghost_model("reed")
        self.viewport.set_foliage_palette(["reed", "imported", "prop", "relay", "reed"])
        self.viewport.scatter_hud.spn_radius.setValue(8)
        self.viewport.scatter_hud.spn_density.setValue(1)

        def commit(items):
            objects = [
                replace(self.reed, obj_id=f"new_{i}", model_key=item["model_key"], position=item["pos"])
                for i, item in enumerate(items)
            ]
            self.batches.append(objects)
            self.stack.push(ScatterPlaceCommand(self.world, objects, lambda: None))

        self.viewport.scatterStrokeCompleted.connect(commit)
        terrain = [np.array([10, 0, 10]), np.array([33, 0, 10])]
        with patch.object(self.viewport, "_raycast_terrain_point", side_effect=terrain):
            QTest.mousePress(self.viewport, Qt.MouseButton.LeftButton, pos=QPoint(100, 100))
            QTest.mouseMove(self.viewport, QPoint(200, 100))
            self.assertEqual(self.stack.count(), 0)
            QTest.mouseRelease(self.viewport, Qt.MouseButton.LeftButton, pos=QPoint(200, 100))

        self.assertEqual(self.stack.count(), 1)
        self.assertEqual([[obj.model_key for obj in batch] for batch in self.batches], [["reed", "imported"]])
        self.stack.undo()
        self.assertTrue(all(obj.deleted for obj in self.batches[0]))
        self.stack.redo()
        self.assertFalse(any(obj.deleted for obj in self.batches[0]))

        self.viewport.set_foliage_palette(())
        [placement] = self.viewport.scatter_at_point(10, 10, rng=random.Random(2))
        self.assertEqual(placement["model_key"], "reed")

    def test_brush_paints_and_sweeps_without_native_exports(self):
        self.prop.model_key = "prop"
        self._add_foliage_palette_assets()
        self.viewport.set_foliage_brush_enabled(True)
        self.viewport.set_tool("scatter")
        self.viewport.set_ghost_model("reed")
        self.viewport.scatter_hud.spn_radius.setValue(3)
        self.viewport.scatter_hud.spn_density.setValue(1)
        older_kit = SimpleNamespace(nk_version=lambda: 1)
        for name, kit in (("missing kit", None), ("older kit", older_kit)):
            with self.subTest(kit=name), patch("native_kit._get_lib", return_value=kit):
                [placement] = self.viewport.scatter_at_point(10, 10, rng=random.Random(2))
                self.assertEqual(placement["model_key"], "reed")
                self.assertLessEqual((placement["pos"][0] - 10) ** 2 + (placement["pos"][2] - 10) ** 2, 9)
                self.viewport._start_foliage_erase()
                self.viewport._collect_foliage_erase(np.array([9, 0, 10]))
                self.viewport._collect_foliage_erase(np.array([33, 0, 10]))
                self.assertEqual(list(self.viewport._foliage_erase_touched), ["reed", "imported"])
                self.viewport._clear_scatter_stroke()

    def test_native_stamp_keeps_placing_small_plants_when_large_plants_cannot_fit(self):
        from native_kit import sample_scatter_brush

        samples, next_species = sample_scatter_brush(
            (10.0, 20.0), (1.2, 11.0), radius=5.0, density=8, rng=random.Random(42),
            random_yaw=False, yaw=15.0, jitter=0.0,
        )
        self.assertEqual(len(samples), 8)
        self.assertEqual(next_species, 1)
        for index, (species, x, z, yaw, scale) in enumerate(samples):
            self.assertEqual((species, yaw, scale), (0, 15.0, 1.0))
            self.assertLessEqual((x - 10.0) ** 2 + (z - 20.0) ** 2, 25.0)
            for _, other_x, other_z, _, _ in samples[:index]:
                self.assertGreaterEqual((x - other_x) ** 2 + (z - other_z) ** 2, 1.2 ** 2)
