"""Project and undo regressions for authored spline placements on a blank track."""

import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from PySide6.QtGui import QUndoStack

from blank_track import create_blank_test_track
from creator_props import ensure_creator_prop
from native_kit import _get_lib
import project_state as ps
from world_loader import WorldObject


class SplinePlacementProjectTests(unittest.TestCase):
    def setUp(self):
        self.world = create_blank_test_track(size_m=64)
        self.graph = self.world.road_graph
        a = self.graph.add_node(0, 0, 0)
        b = self.graph.add_node(0, 0, 30)
        self.graph.add_edge(a.node_id, b.node_id)
        self.start = a.node_id
        self.end = b.node_id
        self.key = "creator:cone"
        self.stack = QUndoStack()

    def build(self, world, model_key, position, heading_deg):
        ensure_creator_prop(world, model_key)
        model = world.models.get(model_key)
        if model is None:
            return None
        return WorldObject(
            obj_id="placed-test", name=model.name, model_key=model_key,
            source="Placed by the editor", category=model.category, subtype=model.subtype,
            section_mlist="editor_layer", model_store=model.model_store, hash_hex=model.hash_hex,
            tri_count=model.tri_count, textures=list(model.textures), position=position,
            rotation_hpr=(heading_deg, 0, 0), scale=(1, 1, 1),
        )

    def command(self, world=None, **overrides):
        world = self.world if world is None else world
        settings = {"model_key": self.key, "spacing_m": 10, "offset_m": 3, **overrides}
        return ps.make_spline_placement_command(
            world, lambda: None, lambda *args: self.build(world, *args), **settings,
        )

    @unittest.skipUnless(hasattr(_get_lib(), "nk_spline_placements_counted"), "build the counted native spline sampler")
    def test_regeneration_and_removal_restore_instances_and_metadata(self):
        initial = self.command(start_node_id=self.start)
        self.stack.push(initial)
        component, = ps.spline_placements(self.world).values()
        original_ids = component.instance_ids
        self.assertEqual(len(original_ids), 4)
        self.assertEqual(len(set(original_ids)), 4)
        first = initial.objects[0]
        self.assertEqual(first.position, (3, 0, 0))
        ps.MakeCollisionCommand(self.world, first, lambda: None).redo()
        self.world.user_groups["existing"] = [first.obj_id, self.world.objects[0].obj_id]
        first.user_group_id = "existing"

        regenerate = self.command(component_id=component.component_id, specified_count=2, offset_m=-2)
        self.stack.push(regenerate)
        regenerated = ps.spline_placements(self.world)[component.component_id]
        self.assertEqual(regenerated.specified_count, 2)
        self.assertEqual(regenerated.start_node_id, self.start)
        self.assertEqual(self.stack.count(), 2)
        self.assertEqual(len(self.world.active_objects), 3)
        self.assertEqual(regenerate.objects[-1].position, (-2, 0, 30))
        self.assertFalse(self.world.collision.custom_boxes)
        self.assertNotIn(first.obj_id, self.world.user_groups["existing"])
        self.stack.undo()
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], component)
        self.assertEqual([o.obj_id for o in self.world.active_objects[1:]], list(original_ids))
        self.assertTrue(self.world.collision.custom_boxes)
        self.assertIn(first.obj_id, self.world.user_groups["existing"])
        self.stack.redo()
        self.stack.push(ps.remove_spline_placement_command(self.world, component.component_id, lambda: None))
        self.assertEqual(len(self.world.active_objects), 1)
        self.assertFalse(ps.spline_placements(self.world))
        self.stack.undo()
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], regenerated)
        self.assertEqual(len(self.world.active_objects), 3)

    @unittest.skipUnless(hasattr(_get_lib(), "nk_spline_placements"), "build the native spline sampler")
    def test_overlay_reopen_and_legacy_overlay(self):
        self.stack.push(self.command(start_node_id=self.start))
        with TemporaryDirectory() as directory:
            file = Path(directory) / "course.eodworld.json"
            saved = ps.build_project_overlay_dict("course", self.world)
            file.write_text(json.dumps(saved))
            reopened = create_blank_test_track(size_m=64)
            ps.apply_project_overlay(reopened, file)
            self.assertEqual(ps.spline_placements(reopened), ps.spline_placements(self.world))
            self.assertEqual([o.obj_id for o in reopened.active_objects], [o.obj_id for o in self.world.active_objects])
            component, = ps.spline_placements(reopened).values()
            saved_generated = reopened.active_objects[1].position
            reopened_stack = QUndoStack()
            reopened_stack.push(self.command(reopened, component_id=component.component_id, offset_m=0))
            self.assertEqual(len(reopened.active_objects), 5)
            self.assertNotEqual(reopened.active_objects[1].position, saved_generated)
            reopened_stack.undo()
            self.assertEqual(reopened.active_objects[1].position, saved_generated)
            saved.pop("spline_placements")
            file.write_text(json.dumps(saved))
            legacy = create_blank_test_track(size_m=64)
            ps.apply_project_overlay(legacy, file)
            self.assertFalse(ps.spline_placements(legacy))
            self.assertEqual(len(legacy.active_objects), 5)

    def test_missing_route_reports_an_error_without_changing_world(self):
        with self.assertRaisesRegex(ValueError, "Route .* was not found"):
            self.command(line_name="missing")
        self.assertFalse(ps.spline_placements(self.world))
        self.assertEqual(len(self.world.active_objects), 1)

    @unittest.skipUnless(hasattr(_get_lib(), "nk_spline_placements"), "build the native spline sampler")
    def test_moving_waypoint_reflows_spline_in_one_undo_step(self):
        placement = self.command(start_node_id=self.start)
        self.stack.push(placement)
        component = placement.component
        original = placement.objects[:]
        node = self.graph.nodes[self.end]
        refreshed = []
        move = ps.make_move_road_node_command(
            self.world, node, (0, 0, 30), (0, 0, 50), lambda: refreshed.append(node.z),
            lambda *args: self.build(self.world, *args),
        )
        self.assertEqual(node.z, 30)
        self.stack.push(move)
        current = ps.spline_placements(self.world)[component.component_id]
        self.assertEqual(current.instance_ids[:4], component.instance_ids)
        self.assertEqual(len(current.instance_ids), 6)
        self.assertEqual(len(set(current.instance_ids)), 6)
        self.assertEqual(len(self.world.active_objects), 7)
        self.assertIs(self.world.object_by_id(component.instance_ids[0]), original[0])
        self.assertEqual(self.stack.count(), 2)
        self.assertEqual(refreshed, [50])
        self.stack.undo()
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], component)
        self.assertEqual(len(self.world.active_objects), 5)
        self.stack.redo()
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], current)
        self.assertEqual(refreshed, [50, 30, 50])

    @unittest.skipUnless(hasattr(_get_lib(), "nk_spline_placements"), "build the native spline sampler")
    def test_broken_waypoint_move_keeps_instances_and_repair_updates_them(self):
        placement = self.command(start_node_id=self.start)
        self.stack.push(placement)
        component = placement.component
        original = [obj.position for obj in placement.objects]
        node = self.graph.nodes[self.end]

        def move(old, new):
            self.stack.push(ps.make_move_road_node_command(
                self.world, node, old, new, lambda: None, lambda *args: self.build(self.world, *args),
            ))

        move((0, 0, 30), (0, 0, 0))
        self.assertEqual([obj.position for obj in placement.objects], original)
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], component)
        move((0, 0, 0), (30, 0, 0))
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], component)
        self.assertEqual(placement.objects[0].position, (0, 0, -3))
        self.stack.undo()
        self.assertEqual([obj.position for obj in placement.objects], original)

    @unittest.skipUnless(hasattr(_get_lib(), "nk_spline_placements"), "build the native spline sampler")
    def test_missing_model_leaves_previous_placement_untouched(self):
        self.stack.push(self.command(start_node_id=self.start))
        component, = ps.spline_placements(self.world).values()
        with self.assertRaisesRegex(ValueError, "Asset .* could not be loaded"):
            self.command(component_id=component.component_id, model_key="missing")
        self.assertEqual(ps.spline_placements(self.world)[component.component_id], component)
        self.assertEqual(len(self.world.active_objects), 5)
