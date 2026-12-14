"""Road-node click/drag interaction regression (synthetic world, offscreen-safe, no retail data)."""
from __future__ import annotations

import sys
import unittest
from pathlib import Path

import numpy as np
from PySide6.QtCore import QEvent, QPoint, QPointF, Qt
from PySide6.QtGui import QMouseEvent
from PySide6.QtTest import QTest
from PySide6.QtWidgets import QApplication

sys.path.insert(0, str(Path(__file__).resolve().parent))
import world_loader as wl
from app import configure_opengl_format
from viewport_gl import ViewportGL


def make_world(with_floor_mesh: bool = False):
    g = wl.RoadGraph("test.ild")
    for x, z in [(0, 20), (30, 20), (60, 20), (90, 20)]:
        g.add_node(x, 0.0, z)
    w = wl.TrackWorld.__new__(wl.TrackWorld)
    w.models, w.objects, w.markers = {}, [], []
    w.textures = {}
    w.road_graph = g
    w.all_road_graphs = {"test.ild": g}
    w.world_center, w.world_radius = (45.0, 0.0, 20.0), 120.0
    w.collision = None
    w.compound_groups = {}
    w.user_groups = {}
    if with_floor_mesh:
        # Large flat road/deck mesh sitting directly under the road nodes at y=0
        verts = np.array([
            [-20, 0, -20, 0, 1, 0, 0, 0],
            [120, 0, -20, 0, 1, 0, 1, 0],
            [120, 0,  60, 0, 1, 0, 1, 1],
            [-20, 0,  60, 0, 1, 0, 0, 1],
        ], dtype=np.float32)
        inds = np.array([0, 1, 2, 0, 2, 3], dtype=np.uint32)
        part = wl.MeshPart(texture="", vertices=verts, indices=inds, tri_count=2)
        mdl = wl.WorldModel(
            key="floor",
            name="FloorDeck",
            category="Track",
            model_store="custom",
            hash_hex="00",
            parts=[part],
            tri_count=2,
            textures=[],
            bbox_min=np.array([-20.0, -0.1, -20.0], np.float32),
            bbox_max=np.array([120.0, 0.1, 60.0], np.float32),
            pivot=(0.0, 0.0, 0.0),
        )
        obj = wl.WorldObject(
            obj_id="floor_1",
            name="FloorDeck",
            model_key="floor",
            source="Placed by the editor",
            category="Track",
            subtype="Simple Model",
            section_mlist="",
            model_store="custom",
            hash_hex="00",
            tri_count=2,
            textures=[],
            position=(0.0, 0.0, 0.0),
        )
        w.models["floor"] = mdl
        w.objects.append(obj)
    return w, g


class TestRoadNodeInteraction(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        configure_opengl_format()
        cls.app = QApplication.instance() or QApplication(["road-node-test"])

    def _make_vp(self, with_floor_mesh: bool = False):
        world, g = make_world(with_floor_mesh=with_floor_mesh)
        vp = ViewportGL()
        vp.resize(900, 600)
        vp.world = world
        vp.show_roads = True
        vp.cam_pos = np.array([45.0, 60.0, -40.0], np.float32)
        vp.look_at(np.array([45.0, 0.0, 20.0], np.float32))
        return vp, world, g

    def screen_of(self, vp: ViewportGL, world_pt) -> QPoint:
        """Analytically invert ViewportGL.screen_ray() to exact widget pixel coords."""
        import math
        w = max(1, vp.width())
        h = max(1, vp.height())
        fwd, right, up = vp.camera_vectors()
        v = np.asarray(world_pt, dtype=np.float32) - vp.cam_pos
        z = float(np.dot(v, fwd))
        tan_half = math.tan(math.radians(vp.cam_fov) * 0.5)
        aspect = w / h
        nx = float(np.dot(v, right)) / (z * aspect * tan_half)
        ny = float(np.dot(v, up)) / (z * tan_half)
        sx = (nx + 1.0) * 0.5 * w
        sy = (1.0 - ny) * 0.5 * h
        return QPoint(int(round(sx)), int(round(sy)))

    def node_pos(self, vp: ViewportGL, node) -> QPoint:
        return self.screen_of(vp, (node.x, node.y + 0.65, node.z))

    def click_every_node(self, vp: ViewportGL, g: wl.RoadGraph, tool: str, mode: str):
        vp.set_tool(tool)
        vp.edit_mode = mode
        for nid, node in g.nodes.items():
            vp.select_road_node(None)
            QTest.mouseClick(vp, Qt.MouseButton.LeftButton, pos=self.node_pos(vp, node))
            self.assertEqual(
                vp.selected_road_node_id, nid,
                f"tool={tool} mode={mode}: click on node {nid} did not select it",
            )

    def test_click_selects_node_in_all_tools_and_modes(self):
        vp, _w, g = self._make_vp(with_floor_mesh=True)
        for tool, mode in [
            ("move", "edit"),
            ("move", "object"),
            ("select", "object"),
            ("rotate", "object"),
            ("scale", "object"),
            ("road", "edit"),
        ]:
            with self.subTest(tool=tool, mode=mode):
                self.click_every_node(vp, g, tool, mode)

    def test_single_motion_drag_unselected_node_over_floor_in_object_mode(self):
        vp, w, g = self._make_vp(with_floor_mesh=True)
        vp.set_tool("move")
        vp.edit_mode = "object"
        moved_events = []
        vp.roadNodeMoved.connect(lambda n, old_p, new_p: moved_events.append((n.node_id, old_p, new_p)))

        node = g.nodes[2]
        orig = (node.x, node.y, node.z)
        floor_orig = w.objects[0].position
        p0 = self.node_pos(vp, node)
        p1 = p0 + QPoint(40, -25)

        QTest.mousePress(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, p0)
        self.assertEqual(vp.selected_road_node_id, 2)
        ev_move = QMouseEvent(
            QEvent.Type.MouseMove, QPointF(p1), QPointF(p1),
            Qt.MouseButton.NoButton, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier,
        )
        self.app.sendEvent(vp, ev_move)
        QTest.mouseRelease(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, p1)

        self.assertEqual(len(moved_events), 1, "dragging road node must emit roadNodeMoved for undo")
        nid, old_p, new_p = moved_events[0]
        self.assertEqual(nid, 2)
        self.assertEqual(old_p, orig)
        self.assertGreater(np.linalg.norm(np.array(new_p) - np.array(orig)), 1.0)
        # Floor mesh underneath must NOT have been moved
        self.assertEqual(w.objects[0].position, floor_orig)

    def test_shift_drag_changes_road_node_elevation(self):
        vp, _w, g = self._make_vp(with_floor_mesh=True)
        vp.set_tool("move")
        vp.edit_mode = "object"
        moved_events = []
        vp.roadNodeMoved.connect(lambda n, old_p, new_p: moved_events.append((n.node_id, old_p, new_p)))

        node = g.nodes[2]
        p0 = self.node_pos(vp, node)
        p1 = p0 + QPoint(0, -60)

        QTest.mousePress(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.NoModifier, p0)
        ev_move = QMouseEvent(
            QEvent.Type.MouseMove, QPointF(p1), QPointF(p1),
            Qt.MouseButton.NoButton, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.ShiftModifier,
        )
        self.app.sendEvent(vp, ev_move)
        QTest.mouseRelease(vp, Qt.MouseButton.LeftButton, Qt.KeyboardModifier.ShiftModifier, p1)

        self.assertEqual(len(moved_events), 1)
        _nid, old_p, new_p = moved_events[0]
        self.assertGreater(new_p[1], old_p[1] + 2.0)

    def test_planar_and_center_gizmos_move_markers_and_road_nodes(self):
        for kind in ("marker", "road node"):
            for handle in (3, 6):
                with self.subTest(kind=kind, handle=handle):
                    vp, world, graph = self._make_vp()
                    vp.set_tool("move")
                    vp.show_markers = True
                    vp.grid_snap_enabled = True
                    vp.grid_snap_steps = [1., 2., .5]
                    events = []
                    mods = Qt.KeyboardModifier.NoModifier
                    if kind == "marker":
                        target = wl.WorldMarker("start", "Start", "Start Grid", (30., 0., 20.), 35.)
                        world.markers.append(target)
                        vp.select_marker(target)
                        vp.markerTransformed.connect(lambda _m, old, _h, new, _nh, _label, _n:
                                                     events.append((old, new)))
                        mods = Qt.KeyboardModifier.ShiftModifier  # Use the center gizmo over surface drag.
                    else:
                        target = graph.nodes[2]
                        vp.select_road_node(target.node_id)
                        vp.roadNodeMoved.connect(lambda _node, old, new: events.append((old, new)))
                    pivot, _ = vp._active_gizmo_origin()
                    vp.cam_pos = pivot + np.array([0, 0, -45], dtype=np.float32)
                    vp.look_at(pivot)
                    point = pivot + vp._gizmo_scale(pivot) * np.array([.3, .3, 0] if handle == 3 else [0, 0, 0])
                    start = self.screen_of(vp, point)
                    end = start + QPoint(32, -24)
                    left = Qt.MouseButton.LeftButton
                    QTest.mousePress(vp, left, mods, start)
                    self.assertEqual(vp._gizmo_drag_axis, handle)
                    ev = QMouseEvent(QEvent.Type.MouseMove, QPointF(end), QPointF(end),
                                     Qt.MouseButton.NoButton, left, mods)
                    vp.mouseMoveEvent(ev)
                    QTest.keyClick(vp, Qt.Key.Key_Escape)
                    QTest.mouseRelease(vp, left, mods, end)
                    self.assertEqual(events, [])
                    if kind == "marker":
                        self.assertEqual(target.position, tuple(pivot))
                    else:
                        np.testing.assert_allclose([target.x, target.y + .65, target.z], pivot)

                    QTest.mousePress(vp, left, mods, start)
                    self.assertEqual(vp._gizmo_drag_axis, handle)
                    vp.mouseMoveEvent(ev)
                    QTest.mouseRelease(vp, left, mods, end)
                    self.assertEqual(len(events), 1)
                    old, new = events[0]
                    self.assertGreater(new[0] - old[0], 1.)
                    self.assertGreater(new[1] - old[1], 1.)
                    self.assertAlmostEqual((new[0] - old[0]) % 1., 0.)
                    self.assertAlmostEqual((new[1] - old[1]) % 2., 0.)
                    self.assertAlmostEqual(new[2], old[2], places=4)
                    if kind == "marker":
                        self.assertEqual(target.heading_deg, 35.)

    def test_hidden_roads_cannot_be_picked(self):
        vp, _w, g = self._make_vp(with_floor_mesh=False)
        vp.set_tool("move")
        vp.edit_mode = "object"
        vp.show_roads = False
        QTest.mouseClick(vp, Qt.MouseButton.LeftButton, pos=self.node_pos(vp, g.nodes[2]))
        self.assertIsNone(vp.selected_road_node_id)


if __name__ == "__main__":
    unittest.main()
