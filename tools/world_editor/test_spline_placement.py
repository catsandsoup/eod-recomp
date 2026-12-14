import math
import unittest

from native_kit import _get_lib
from spline_placement import placement_route_points, sample_spline_placements
from world_loader import RoadGraph


class PlacementRouteTests(unittest.TestCase):
    def setUp(self):
        self.graph = RoadGraph("test.ild")
        self.a = self.graph.add_node(0, 0, 0, retail_index=0)
        self.b = self.graph.add_node(0, 0, 20)
        self.c = self.graph.add_node(20, 0, 20)
        self.side = self.graph.add_node(10, 0, 8, is_side=True)
        for start, end in ((self.a, self.b), (self.b, self.c), (self.a, self.side), (self.side, self.c)):
            self.graph.add_edge(start.node_id, end.node_id)

    def test_primary_route_excludes_branch_and_side_route_stops_at_merge(self):
        self.assertEqual(placement_route_points(self.graph), ([(0, 0, 0), (0, 0, 20), (20, 0, 20)], False))
        self.assertEqual(placement_route_points(self.graph, start_node_id=self.side.node_id),
                         ([(10, 0, 8), (20, 0, 20)], False))

    def test_closed_route_does_not_repeat_the_start(self):
        self.graph.add_edge(self.c.node_id, self.a.node_id)
        points, closed = placement_route_points(self.graph)
        self.assertTrue(closed)
        self.assertEqual(len(points), 3)

    def test_ambiguous_primary_route_requires_a_segment(self):
        d = self.graph.add_node(10, 0, 30)
        self.graph.add_edge(self.b.node_id, d.node_id)
        with self.assertRaisesRegex(ValueError, "multiple forward links"):
            placement_route_points(self.graph)
        self.assertEqual(placement_route_points(self.graph, start_node_id=self.a.node_id),
                         ([(0, 0, 0), (0, 0, 20)], False))


@unittest.skipUnless(hasattr(_get_lib(), "nk_spline_placements"), "build the native spline sampler first")
class NativePlacementTests(unittest.TestCase):
    def test_fixed_spacing_and_right_offset_across_segments(self):
        poses = sample_spline_placements([(0, 0, 0), (0, 0, 10), (0, 0, 30)], 6, lateral_offset_m=3)
        self.assertEqual(len(poses), 6)
        for i, pose in enumerate(poses):
            self.assertAlmostEqual(pose.position[0], 3)
            self.assertAlmostEqual(pose.position[1], 0)
            self.assertAlmostEqual(pose.position[2], 6 * i)
            self.assertAlmostEqual(pose.heading_deg, 0)

    def test_east_is_positive_ninety_and_offset_is_to_the_right(self):
        poses = sample_spline_placements([(0, 0, 0), (28, 0, 0)], 10, lateral_offset_m=2)
        self.assertEqual(len(poses), 3)
        self.assertAlmostEqual(poses[-1].position[0], 20)
        self.assertAlmostEqual(poses[-1].position[2], -2)
        self.assertAlmostEqual(poses[-1].heading_deg, 90)

    def test_closed_spline_no_duplicate_start_and_finite_rotations(self):
        square = [(0, 0, 0), (0, 0, 20), (20, 0, 20), (20, 0, 0)]
        poses = sample_spline_placements(square, 6, closed=True)
        self.assertGreater(len(poses), 12)
        self.assertEqual(poses[0].position, square[0])
        self.assertTrue(all(pose.position != square[0] for pose in poses[1:]))
        self.assertTrue(all(math.isfinite(pose.heading_deg) for pose in poses))

    def test_invalid_waypoints_and_cap_fail_without_partial_results(self):
        line = [(0, 0, 0), (0, 0, 30)]
        with self.assertRaisesRegex(ValueError, "Spacing must be positive"):
            sample_spline_placements(line, -1)
        with self.assertRaisesRegex(ValueError, "Too many objects"):
            sample_spline_placements(line, 10, max_placements=3)
        with self.assertRaisesRegex(ValueError, "finite position"):
            sample_spline_placements([(0, 0, 0), (0, math.nan, 10)], 5)
        with self.assertRaisesRegex(ValueError, "overlap"):
            sample_spline_placements([(0, 0, 0), (0, 0, 0)], 5)


if __name__ == "__main__":
    unittest.main()
