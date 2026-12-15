import os
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from PySide6.QtWidgets import QApplication, QWidget

from main_window import EodWorldEditorWindow


class NativeObjectTransformTests(unittest.TestCase):
    def test_pending_position_rotation_and_scale_share_one_undo_entry(self):
        app = QApplication.instance() or QApplication([])
        with TemporaryDirectory() as directory, patch.dict(os.environ, {"EOD_EDITOR_APPDATA": directory}):
            window = EodWorldEditorWindow(game_dir=Path(directory), auto_load=False, show_home_hub=False)
            try:
                panel = window.properties
                if panel.findChild(QWidget, "nativeObjectTransformEditor") is None:
                    self.skipTest("build the native editor transform widget")

                window.new_blank_test_track(prompt_discard=False)
                ground = window.world.objects[0]
                window.viewport.select_object(ground)
                app.processEvents()
                self.assertEqual(panel.obj_pos_ed.x.decimals(), 4)
                self.assertEqual(panel.obj_rot_ed.z.decimals(), 2)
                self.assertEqual(panel.obj_scl_ed.y.minimum(), 0.05)
                count = window.undo_stack.count()

                panel.obj_pos_ed.x.lineEdit().setText("1.2345")
                panel.obj_rot_ed.z.lineEdit().setText("-32.50")
                panel.obj_scl_ed.y.lineEdit().setText("2.3750")
                panel.flush_pending_edits()
                panel.flush_pending_edits()

                self.assertEqual(window.undo_stack.count(), count + 1)
                self.assertEqual(ground.position, (1.2345, 0.0, 0.0))
                self.assertEqual(ground.rotation_hpr, (0.0, 0.0, -32.5))
                self.assertEqual(ground.scale, (1.0, 2.375, 1.0))

                window.undo_stack.undo()
                self.assertEqual(panel.obj_pos_ed.values(), (0.0, 0.0, 0.0))
                self.assertEqual(panel.obj_rot_ed.values(), (0.0, 0.0, 0.0))
                self.assertEqual(panel.obj_scl_ed.values(), (1.0, 1.0, 1.0))
                window.undo_stack.redo()
                self.assertEqual(panel.obj_pos_ed.values(), ground.position)
                self.assertEqual(panel.obj_rot_ed.values(), ground.rotation_hpr)
                self.assertEqual(panel.obj_scl_ed.values(), ground.scale)
                window.undo_stack.undo()
            finally:
                window.close()
