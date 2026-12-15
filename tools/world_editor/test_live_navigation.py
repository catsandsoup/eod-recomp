"""Regression tests for creator map routes sent to the running game."""

import json
from pathlib import Path
import tarfile
import tempfile
from types import SimpleNamespace
import unittest

import numpy as np

import eodmap
import native_kit
from world_loader import RoadGraph


class LiveNavigationTest(unittest.TestCase):
    @staticmethod
    def _world():
        graph = RoadGraph("track.ild")
        for x, z in [(0, 0), (12, 0), (12, 15), (-5, 5)]:
            graph.add_node(x, 0, z)
        graph.nodes[4].is_side = True
        for a, b in [(1, 3), (3, 2), (2, 1), (2, 4)]:
            graph.add_edge(a, b)
        return SimpleNamespace(road_graph=graph, objects=[], markers=[], models={}, textures={},
                               track_name="AFTON", default_practice_start=None)

    def test_snapshot_freezes_directed_lap_and_export_updates_when_edited(self):
        world = self._world()
        saved = eodmap.snapshot_for_export(world)
        world.road_graph.nodes[3].z += 4
        with tempfile.TemporaryDirectory() as folder:
            first_path = Path(folder) / "before.eodmap"
            second_path = Path(folder) / "after.eodmap"
            first = eodmap.export_eodmap(saved, "Track", first_path, replace_retail_spawns=False)
            second = eodmap.export_eodmap(world, "Track", second_path, replace_retail_spawns=False)
            self.assertNotEqual(first["sha256"], second["sha256"])
            with tarfile.open(first_path) as archive:
                doc = json.load(archive.extractfile("spawns.json"))
            self.assertEqual([node["position"] for node in doc["navigation_route"]],
                             [[0, 0, 0], [12, 0, 15], [12, 0, 0]])
            world.road_graph.edges = world.road_graph.edges[1:]
            eodmap.export_eodmap(world, "Track", second_path, replace_retail_spawns=False)
            with tarfile.open(second_path) as archive:
                doc = json.load(archive.extractfile("spawns.json"))
            self.assertNotIn("navigation_route", doc)

    def test_native_compiler_preserves_optional_navigation_route(self):
        if not native_kit.is_available() or native_kit._get_lib().nk_version() < 2:
            self.skipTest("Requires the rebuilt native kit")
        entries = [{"position": [x, 0, z], "normal": [0, 1, 0], "heading_deg": 0}
                   for x, z in [(0, 0), (10, 0), (10, 10)]]
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "native.eodmap"
            native_kit.compile_eodmap(
                path, title="Track", author="", base_arena="AFTON", replace_retail_spawns=False,
                positions_xyz=np.array([[0, 0, 0], [0, 0, 4], [4, 0, 0]], dtype=np.float32),
                colors_rgb=np.zeros((3, 3), dtype=np.float32),
                indices=np.array([0, 1, 2], dtype=np.uint32),
                spawns={"navigation_route": entries},
            )
            with tarfile.open(path) as archive:
                payload = json.load(archive.extractfile("spawns.json"))
            self.assertEqual(payload["navigation_route"], entries)
