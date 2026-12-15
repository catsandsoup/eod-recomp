import math
import unittest
from types import SimpleNamespace
from unittest.mock import patch

import numpy as np

from native_kit import pick_gizmo_handle, sample_gizmo_drag
from viewport_gl import ViewportGL, _gizmo_drag_sample


class GizmoGeometryTests(unittest.TestCase):
    def setUp(self):
        self.origin = np.array([2, 3, 4], dtype=np.float32)
        self.basis = np.eye(3, dtype=np.float32)

    def pick(self, mode, ray, direction, camera=None, basis=None):
        ray = np.asarray(ray, dtype=np.float32) + self.origin
        direction = np.asarray(direction, dtype=np.float32)
        direction /= np.linalg.norm(direction)
        camera = ray if camera is None else np.asarray(camera, dtype=np.float32) + self.origin
        axes = self.basis if basis is None else basis
        result = pick_gizmo_handle(mode, ray, direction, self.origin, axes, camera, 1.0)
        self.assertIsNotNone(result, "build eod_native_kit with native gizmo geometry")
        self.assertEqual(result, ViewportGL._pick_gizmo_axis_python(mode, ray, direction, self.origin,
                                                                  axes, camera, 1.0))
        return result

    def test_move_center_planes_and_axis(self):
        for ray, direction, expected in (([0, 0, 5], [0, 0, -1], 6),
                                          ([.3, .3, 5], [0, 0, -1], 3),
                                          ([.3, 5, .3], [0, -1, 0], 4),
                                          ([5, .3, .3], [-1, 0, 0], 5),
                                          ([.9, 0, 5], [0, 0, -1], 0)):
            with self.subTest(handle=expected):
                self.assertEqual(self.pick("move", ray, direction), expected)

    def test_scale_center_and_local_axes(self):
        local_axes = np.array([[0, 1, 0], [-1, 0, 0], [0, 0, 1]], dtype=np.float32)
        self.assertEqual(self.pick("scale", [0, 0, 5], [0, 0, -1]), 6)
        self.assertEqual(self.pick("scale", [0, .9, 5], [0, 0, -1], basis=local_axes), 0)
        self.assertEqual(self.pick("scale", [.3, .3, 5], [0, 0, -1]), -1)

    def test_rotation_front_arc_and_empty_space(self):
        self.assertEqual(self.pick("rotate", [.8, .6, 5], [0, 0, -1], camera=[5, 0, 5]), 2)
        self.assertEqual(self.pick("rotate", [-.8, -.6, 5], [0, 0, -1], camera=[5, 0, 5]), -1)
        self.assertEqual(self.pick("rotate", [0, 0, 5], [0, 0, -1]), -1)

    def test_drag_samples_and_older_library_fallback(self):
        cases = (
            ("axis", [3, 0, 5], [0, 0, -1], 0, (3,)),
            ("axis", [3, 0, 5], [1, 0, 0], 0, (0,)),
            ("axis", [0, 2, 5], [0, 0, -1], 1, (2,)),
            ("plane", [.5, 1.25, 5], [0, 0, -1], 2, (2.5, 4.25, 4)),
            ("plane", [0, 0, -5], [0, 0, -1], 2, ()),
            ("plane", [0, 0, 5], [1, 0, 0], 2, ()),
            ("rotate", [0, -1, 5], [0, 0, -1], 2, (math.pi / 2,)),
            ("rotate", [-1, 5, 0], [0, -1, 0], 1, (math.pi / 2,)),
            ("rotate", [0, -1, -5], [0, 0, -1], 2, ()),
            ("heading", [1, 5, 1], [0, -1, 0], 1, (math.pi / 4,)),
        )
        for mode, position, direction, axis, expected in cases:
            with self.subTest(mode=mode, position=position, direction=direction, axis=axis):
                args = (mode, self.origin + np.asarray(position, dtype=np.float32),
                        np.asarray(direction, dtype=np.float32), self.origin, self.basis[axis])
                result = sample_gizmo_drag(*args)
                self.assertIsNotNone(result, "build eod_native_kit with native gizmo dragging")
                np.testing.assert_allclose(result, expected, atol=1e-6)
                np.testing.assert_allclose(_gizmo_drag_sample(*args), expected, atol=1e-6)
                with patch("native_kit._get_lib", return_value=SimpleNamespace()):
                    np.testing.assert_allclose(_gizmo_drag_sample(*args), expected, atol=1e-6)


if __name__ == "__main__":
    unittest.main()
