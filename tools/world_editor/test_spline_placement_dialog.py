"""Offscreen regression checks for the native and compatibility Spline Placement forms."""

import os
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from PySide6.QtCore import Qt, QTimer
from PySide6.QtTest import QTest
from PySide6.QtWidgets import (
    QApplication, QComboBox, QDialog, QDialogButtonBox, QDoubleSpinBox, QPushButton, QSpinBox, QWidget,
)

from dialogs import REMOVE_SPLINE_PLACEMENT, create_spline_placement_dialog, spline_placement_values
from main_window import EodWorldEditorWindow
from native_preview import SplinePlacementOption, _spline_placement_factory
from project_state import spline_placements


def _buttons(dialog):
    return dialog.findChild(QDialogButtonBox)


class SplinePlacementDialogTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.app = QApplication.instance() or QApplication([])

    def _check_controls(self, *, native):
        rows = [SplinePlacementOption("Éditeur · Loop · 5", 7.25, -1.5, 5),
                SplinePlacementOption("Barrier · Line · 3", 9.25, 1.25, None)]
        parent = QWidget()
        dialog = create_spline_placement_dialog(parent, rows, 1, False)
        try:
            self.assertEqual(dialog.objectName() == "nativeSplinePlacementDialog", native)
            dialog.show()
            placement = dialog.findChild(QComboBox, "splinePlacement")
            distribution = dialog.findChild(QComboBox, "splineDistribution")
            spacing = dialog.findChild(QDoubleSpinBox, "splineSpacing")
            count = dialog.findChild(QSpinBox, "splineCount")
            accept = _buttons(dialog).button(QDialogButtonBox.StandardButton.Ok)
            remove = dialog.findChild(QPushButton, "splineRemove")

            self.assertEqual(placement.currentText(), rows[0].label)
            self.assertEqual(spline_placement_values(dialog), (1, 7.25, -1.5, 5))
            self.assertEqual(accept.text(), "Update")
            self.assertTrue(accept.isEnabled())
            self.assertTrue(remove.isVisible())
            self.assertFalse(spacing.isEnabled())
            self.assertTrue(count.isEnabled())

            placement.setCurrentIndex(0)
            self.assertEqual(spline_placement_values(dialog), (0, 10.0, 0.0, None))
            self.assertEqual(accept.text(), "Place")
            self.assertFalse(accept.isEnabled())
            self.assertTrue(remove.isHidden())
            self.assertTrue(spacing.isEnabled())
            self.assertFalse(count.isEnabled())

            placement.setCurrentIndex(2)
            self.assertEqual(spline_placement_values(dialog), (2, 9.25, 1.25, None))
            distribution.setCurrentIndex(1)
            count.setValue(17)
            self.assertEqual(spline_placement_values(dialog), (2, 9.25, 1.25, 17))
            QTest.mouseClick(remove, Qt.MouseButton.LeftButton)
            self.assertEqual(dialog.result(), REMOVE_SPLINE_PLACEMENT)
        finally:
            dialog.close()
            parent.close()

    def test_form_with_native_widget(self):
        if _spline_placement_factory() is None:
            self.skipTest("build the native editor Spline Placement dialog")
        self._check_controls(native=True)

    def test_form_with_missing_native_export(self):
        with patch("native_preview._spline_placement_factory", return_value=None):
            self._check_controls(native=False)

    def test_native_editor_dialog_creates_updates_and_removes_undoable_placement(self):
        if _spline_placement_factory() is None:
            self.skipTest("build the native editor Spline Placement dialog")
        with TemporaryDirectory(prefix="eod-spline-dialog-") as directory, patch.dict(
            os.environ, {"EOD_EDITOR_APPDATA": directory, "EOD_EDITOR_NO_PROMPTS": "1"}
        ):
            editor = EodWorldEditorWindow(game_dir=Path(directory), auto_load=False, show_home_hub=False)
            try:
                world = editor.new_blank_test_track(prompt_discard=False)
                self.assertIsNotNone(world)
                with patch.object(editor.explorer, "current_model_key", return_value="creator:cone"):
                    self._interact(editor, 0, 3)
                    (original,) = spline_placements(world).values()
                    self.assertEqual(len(original.instance_ids), 3)
                    self.assertEqual(editor.undo_stack.index(), 1)

                    self._interact(editor, 1, 5)
                    updated = spline_placements(world)[original.component_id]
                    self.assertEqual(len(updated.instance_ids), 5)
                    self.assertEqual(editor.undo_stack.index(), 2)

                    self._interact(editor, 1, None)
                    self.assertEqual(spline_placements(world), {})
                    self.assertEqual(editor.undo_stack.index(), 3)

                editor.undo_stack.undo()
                self.assertEqual(spline_placements(world)[original.component_id], updated)
                editor.undo_stack.undo()
                self.assertEqual(spline_placements(world)[original.component_id], original)
            finally:
                editor.close()
                self.app.processEvents()

    def _interact(self, editor, expected_row, count):
        errors = []

        def open_dialog(*args):
            dialog = create_spline_placement_dialog(*args)

            def act():
                try:
                    self.assertEqual(dialog.objectName(), "nativeSplinePlacementDialog")
                    self.assertEqual(spline_placement_values(dialog)[0], expected_row)
                    if count is None:
                        button = dialog.findChild(QPushButton, "splineRemove")
                    else:
                        dialog.findChild(QComboBox, "splineDistribution").setCurrentIndex(1)
                        dialog.findChild(QSpinBox, "splineCount").setValue(count)
                        button = _buttons(dialog).button(QDialogButtonBox.StandardButton.Ok)
                    self.assertTrue(button.isEnabled())
                    QTest.mouseClick(button, Qt.MouseButton.LeftButton)
                    self.assertNotEqual(dialog.result(), QDialog.DialogCode.Rejected)
                except Exception as error:
                    errors.append(error)
                    dialog.reject()

            QTimer.singleShot(0, act)
            return dialog

        with patch("main_window.create_spline_placement_dialog", side_effect=open_dialog):
            editor.open_spline_placement()
        if errors:
            raise errors[0]
