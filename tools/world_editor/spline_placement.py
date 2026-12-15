"""Select a directed editor route and hand its coordinates to the native sampler."""
from __future__ import annotations

import ctypes
from dataclasses import dataclass
from typing import TYPE_CHECKING, Sequence

import numpy as np

from native_kit import _get_lib

if TYPE_CHECKING:
    from world_loader import RoadGraph


@dataclass(frozen=True)
class SplinePlacement:
    position: tuple[float, float, float]
    heading_deg: float


def placement_route_points(
    graph: RoadGraph, *, start_node_id: int | None = None
) -> tuple[list[tuple[float, float, float]], bool]:
    """Follow the primary route, or a selected segment up to its next junction."""
    if start_node_id is not None and start_node_id not in graph.nodes:
        raise ValueError("The selected waypoint is no longer part of this route.")
    side = start_node_id is not None and graph.nodes[start_node_id].is_side
    members = {ident for ident, node in graph.nodes.items() if node.is_side == side}
    if not members:
        raise ValueError("Draw an active route before placing objects along it.")

    forward = {ident: [] for ident in members}
    incoming = set()
    for edge in graph.edges:
        if edge.a in members and edge.b in graph.nodes and (side or edge.b in members):
            forward[edge.a].append(edge.b)
            incoming.add(edge.b)

    if start_node_id is None:
        roots = members - incoming
        if len(roots) > 1:
            raise ValueError("This racing line has several starts. Select a waypoint to choose one route.")
        retail_start = next((ident for ident in members if graph.nodes[ident].retail_index == 0), None)
        start_node_id = next(iter(roots)) if roots else retail_start if retail_start is not None else min(members)
        check_entire_line = True
    else:
        check_entire_line = False

    current = start_node_id
    visited = set()
    positions = []
    while current not in visited:
        node = graph.nodes[current]
        positions.append((node.x, node.y, node.z))
        visited.add(current)
        targets = forward.get(current, [])
        if not targets:
            break
        if len(targets) != 1:
            if not check_entire_line:
                break
            raise ValueError(f"Waypoint {current} has multiple forward links. Select one segment first.")
        current = targets[0]
    else:
        if current != start_node_id:
            raise ValueError("This segment joins a loop without returning to the selected waypoint.")
        if check_entire_line and visited != members:
            raise ValueError("This racing line has disconnected waypoints. Select one connected route first.")
        return positions, True

    if check_entire_line and visited != members:
        raise ValueError("This racing line has disconnected waypoints. Select one connected route first.")
    if len(positions) < 2:
        raise ValueError("Select a waypoint with a forward segment before placing objects.")
    return positions, False


def sample_spline_placements(
    points: Sequence[tuple[float, float, float]], spacing_m: float, *, closed: bool = False,
    lateral_offset_m: float = 0.0, max_placements: int = 512, specified_count: int | None = None,
) -> list[SplinePlacement]:
    """Return native poses at fixed intervals or for an exact object count."""
    control = np.ascontiguousarray(points, dtype=np.float64)
    if control.ndim != 2 or control.shape[1] != 3 or len(control) > 0xffff_ffff:
        raise ValueError("Provide the route as a sequence of XYZ waypoints.")
    if not 0 < max_placements <= 0xffff_ffff:
        raise ValueError("The placement limit must fit in a positive 32-bit count.")
    if specified_count is not None and not 1 <= specified_count <= max_placements:
        raise ValueError(f"Specify an amount from 1 to {max_placements}.")

    library = _get_lib()
    name = "nk_spline_placements" if specified_count is None else "nk_spline_placements_counted"
    sampler = getattr(library, name, None)
    if sampler is None:
        raise RuntimeError("The native asset toolkit needs to be rebuilt to place objects along a route.")
    doubles = ctypes.POINTER(ctypes.c_double)
    sampler.argtypes = [doubles, ctypes.c_uint32, ctypes.c_int, ctypes.c_double, ctypes.c_double,
                        doubles, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32), ctypes.c_char_p,
                        ctypes.c_uint32]
    extra = () if specified_count is None else (specified_count,)
    if extra:
        sampler.argtypes += [ctypes.c_uint32]
    sampler.restype = ctypes.c_int
    result = np.empty((max_placements, 4), dtype=np.float64)
    count = ctypes.c_uint32()
    error = ctypes.create_string_buffer(256)
    if not sampler(control.ctypes.data_as(doubles), len(control), int(closed), spacing_m, lateral_offset_m,
                   result.ctypes.data_as(doubles), len(result), ctypes.byref(count), error, len(error), *extra):
        raise ValueError(error.value.decode("utf-8", errors="replace") or "Could not sample the route.")
    return [SplinePlacement((float(x), float(y), float(z)), float(yaw))
            for x, y, z, yaw in result[:count.value]]
