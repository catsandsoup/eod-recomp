"""Blank Test Track generator for EOD World Editor & Live-Edit workflows.

Creates a self-contained TrackWorld with:
  - Flat checkerboard grid mesh (512x512m at y=0, UV1 tile + UV2 macro)
  - Default WF2 terrain layer metadata [Grid, Sand, Gravel, Asphalt, Grass]
  - 12 Start Grid markers + 4 Battle Respawn markers
  - Closed oval default RoadGraph (passing lap_route_issue validation)
  - Valid CollisionData (mesh + wireframe + ground_height/ground_sample at y=0)
  - export_blank_eodmap() helper delegating to eodmap.export_eodmap
"""

from __future__ import annotations

import hashlib
import math
from pathlib import Path
from typing import Any

import numpy as np

import eodmap
from world_loader import (
    CollisionData,
    CustomRaceConfig,
    EnvironmentState,
    MeshPart,
    RoadGraph,
    TextureAsset,
    TrackWorld,
    WorldMarker,
    WorldModel,
    WorldObject,
)

DEFAULT_WF2_LAYERS: list[dict[str, Any]] = [
    {"index": 0, "name": "Grid", "uv_scale": 1.0, "color_rgb": (176, 181, 184), "roughness": 0.65, "friction": 1.00},
    {"index": 1, "name": "Sand", "uv_scale": 2.0, "color_rgb": (208, 186, 142), "roughness": 0.90, "friction": 0.78},
    {"index": 2, "name": "Gravel", "uv_scale": 2.5, "color_rgb": (152, 146, 138), "roughness": 0.85, "friction": 0.86},
    {"index": 3, "name": "Asphalt", "uv_scale": 1.5, "color_rgb": (74, 78, 84), "roughness": 0.55, "friction": 1.08},
    {"index": 4, "name": "Grass", "uv_scale": 3.0, "color_rgb": (92, 136, 74), "roughness": 0.88, "friction": 0.82},
]


def _make_checkerboard_texture(name: str = "blank_grid_checker", size: int = 256, cells: int = 8) -> TextureAsset:
    """Generate a deterministic RGBA checkerboard texture for the blank test ground."""
    img = np.zeros((size, size, 4), dtype=np.uint8)
    cell_px = max(1, size // cells)
    yy, xx = np.indices((size, size))
    checker = ((xx // cell_px) + (yy // cell_px)) & 1
    light = np.array([204, 208, 212, 255], dtype=np.uint8)
    dark = np.array([148, 154, 160, 255], dtype=np.uint8)
    img[checker == 0] = light
    img[checker == 1] = dark
    # Subtle darker 1px border on cell edges
    border = (xx % cell_px == 0) | (yy % cell_px == 0)
    img[border] = np.array([112, 118, 124, 255], dtype=np.uint8)
    rgba = img.tobytes()
    avg_rgb = (int(img[:, :, 0].mean()), int(img[:, :, 1].mean()), int(img[:, :, 2].mean()))
    digest = hashlib.sha256(rgba).hexdigest()[:16]
    return TextureAsset(
        name=name,
        width=size,
        height=size,
        rgba=rgba,
        alpha_kind="opaque",
        average_rgb=avg_rgb,
        asset_id=f"tex_{digest}",
    )


def _build_flat_grid_mesh(
    size_m: float,
    grid_step: float,
    texture_name: str,
) -> tuple[MeshPart, np.ndarray, np.ndarray]:
    """Build a subdivided flat y=0 grid mesh with UV1 (tiled) and UV2 (0..1 macro)."""
    if size_m <= 0.0:
        raise ValueError("size_m must be > 0")
    if grid_step <= 0.0:
        raise ValueError("grid_step must be > 0")

    cells = max(1, int(round(size_m / grid_step)))
    half = size_m * 0.5
    xs = np.linspace(-half, half, cells + 1, dtype=np.float32)
    zs = np.linspace(-half, half, cells + 1, dtype=np.float32)
    gx, gz = np.meshgrid(xs, zs, indexing="xy")  # shape (cells+1, cells+1)

    px = gx.reshape(-1)
    pz = gz.reshape(-1)
    py = np.zeros_like(px, dtype=np.float32)
    nx = np.zeros_like(px, dtype=np.float32)
    ny = np.ones_like(px, dtype=np.float32)
    nz = np.zeros_like(px, dtype=np.float32)

    # UV1: tiled per grid_step
    u1 = (px + half) / float(grid_step)
    v1 = (pz + half) / float(grid_step)
    # UV2: normalized [0, 1] macro UV for WF2 splat/layer blending
    u2 = (px + half) / float(size_m)
    v2 = (pz + half) / float(size_m)

    vertices = np.column_stack((px, py, pz, nx, ny, nz, u1, v1)).astype(np.float32)
    uv2 = np.column_stack((u2, v2)).astype(np.float32)

    stride = cells + 1
    r = np.arange(cells, dtype=np.uint32)
    c = np.arange(cells, dtype=np.uint32)
    rr, cc = np.meshgrid(r, c, indexing="ij")
    v00 = (rr * stride + cc).reshape(-1)
    v10 = (rr * stride + (cc + 1)).reshape(-1)
    v01 = ((rr + 1) * stride + cc).reshape(-1)
    v11 = ((rr + 1) * stride + (cc + 1)).reshape(-1)

    # Upward (+Y) winding: (v00, v01, v11) and (v00, v11, v10)
    tri_a = np.column_stack((v00, v01, v11))
    tri_b = np.column_stack((v00, v11, v10))
    indices = np.vstack((tri_a, tri_b)).reshape(-1).astype(np.uint32)
    tri_count = int(indices.size // 3)

    part = MeshPart(
        texture=texture_name,
        vertices=vertices,
        indices=indices,
        tri_count=tri_count,
    )
    # Attach UV2 macro channel for WF2 multi-layer terrain tooling
    part.uv2 = uv2  # type: ignore[attr-defined]
    return part, vertices[:, :3].copy(), indices.copy()


def _build_grid_wireframe(size_m: float, grid_step: float) -> np.ndarray:
    """Build line-segment vertex pairs for collision wireframe overlay."""
    cells = max(1, int(round(size_m / grid_step)))
    half = size_m * 0.5
    coords = np.linspace(-half, half, cells + 1, dtype=np.float32)
    segs: list[list[float]] = []
    for v in coords:
        # Line parallel to Z
        segs.append([float(v), 0.02, -half])
        segs.append([float(v), 0.02, half])
        # Line parallel to X
        segs.append([-half, 0.02, float(v)])
        segs.append([half, 0.02, float(v)])
    return np.asarray(segs, dtype=np.float32)


def _build_default_oval_road(size_m: float, num_nodes: int = 24) -> tuple[RoadGraph, float, float]:
    """Create a closed oval RoadGraph centered at origin that passes lap_route_issue()."""
    rx = min(140.0, size_m * 0.28)
    rz = min(180.0, size_m * 0.35)
    rg = RoadGraph(line_name="track.ild", available_lines=["track.ild"])
    node_ids: list[int] = []
    for i in range(num_nodes):
        theta = (2.0 * math.pi * i) / num_nodes
        x = rx * math.cos(theta)
        z = rz * math.sin(theta)
        node = rg.add_node(x, 0.0, z, lanes=2, width=16.0, two_way=False, retail_index=i)
        node_ids.append(node.node_id)
    for i in range(num_nodes):
        rg.add_edge(node_ids[i], node_ids[(i + 1) % num_nodes], lanes=2, width=16.0, two_way=False)
    return rg, rx, rz


def _build_default_markers(rx: float, rz: float) -> list[WorldMarker]:
    """Create 12 Start Grid markers (6 rows x 2 cols) and 4 Battle Respawn markers."""
    markers: list[WorldMarker] = []

    # 12 Start Grid markers along the +X straightaway facing +Z (heading_deg=0.0)
    for idx in range(12):
        row = idx // 2
        col = idx % 2
        x = rx + (-3.5 if col == 0 else 3.5)
        z = -10.0 - row * 10.0
        markers.append(
            WorldMarker(
                marker_id=f"m_start_{idx + 1}",
                name=f"Start Grid {idx + 1}",
                kind="Start Grid",
                position=(float(x), 0.0, float(z)),
                heading_deg=0.0,
                source="Placed by the editor",
                normal=(0.0, 1.0, 0.0),
            )
        )

    # 4 Battle Respawns in the 4 inner quadrants facing the origin
    qx = rx * 0.45
    qz = rz * 0.45
    quadrants = [
        (qx, qz),
        (-qx, qz),
        (-qx, -qz),
        (qx, -qz),
    ]
    for idx, (x, z) in enumerate(quadrants, start=1):
        heading = math.degrees(math.atan2(-x, -z))
        markers.append(
            WorldMarker(
                marker_id=f"m_respawn_{idx}",
                name=f"Battle Respawn {idx}",
                kind="Spawn",
                position=(float(x), 0.0, float(z)),
                heading_deg=float(heading),
                source="Placed by the editor",
                normal=(0.0, 1.0, 0.0),
            )
        )

    return markers


def create_blank_test_track(
    title: str = "Blank Test Track",
    size_m: float = 512.0,
    grid_step: float = 16.0,
) -> TrackWorld:
    """Create a complete, editable, exportable blank test track TrackWorld."""
    tex_name = "blank_grid_checker"
    tex = _make_checkerboard_texture(tex_name)
    part, col_positions, col_indices = _build_flat_grid_mesh(size_m, grid_step, tex_name)

    half = float(size_m) * 0.5
    model_key = "blank_ground_grid"
    model_hash = hashlib.sha256(part.vertices.tobytes() + part.indices.tobytes()).hexdigest()[:16]
    model = WorldModel(
        key=model_key,
        name="Blank Test Ground",
        category="terrain",
        model_store="procedural",
        hash_hex=model_hash,
        parts=[part],
        tri_count=part.tri_count,
        textures=[tex_name],
        bbox_min=np.array([-half, 0.0, -half], dtype=np.float32),
        bbox_max=np.array([half, 0.0, half], dtype=np.float32),
        pivot=(0.0, 0.0, 0.0),
        placed_by_map=True,
        subtype="Blank Test Ground",
    )

    ground_obj = WorldObject(
        obj_id="obj_blank_ground",
        name="Blank Test Ground",
        model_key=model_key,
        source="Placed by the editor",
        category="terrain",
        subtype="Blank Test Ground",
        section_mlist="terrain",
        model_store="procedural",
        hash_hex=model_hash,
        tri_count=part.tri_count,
        textures=[tex_name],
        position=(0.0, 0.0, 0.0),
        rotation_hpr=(0.0, 0.0, 0.0),
        scale=(1.0, 1.0, 1.0),
        has_custom_collision=True,
        physics_mode="Fixed",
    )

    road_graph, rx, rz = _build_default_oval_road(size_m)
    markers = _build_default_markers(rx, rz)

    wireframe = _build_grid_wireframe(size_m, grid_step)
    collision = CollisionData(
        scol_count=part.tri_count,
        sobl_count=0,
        sobl_boxes=0,
        sobl_tubes=0,
        scol_line_verts=wireframe,
        eodcol_mesh={
            "vertices": col_positions,
            "indices": col_indices,
        },
    )

    wf2_layers = [dict(layer) for layer in DEFAULT_WF2_LAYERS]
    slug = "".join(ch if ch.isalnum() else "_" for ch in title.lower()).strip("_") or "blank_test_track"

    env = EnvironmentState()
    env.apply_preset("Clear Day")

    world = TrackWorld(
        game_dir=Path("."),
        trk_path=Path(f"{slug}.trk"),
        trk_rel=f"DATA/TRACKS/{slug.upper()}.TRK",
        track_name=slug,
        display_name=title,
        entries=[],
        graf_summary={
            "blank_track": True,
            "size_m": float(size_m),
            "grid_step": float(grid_step),
            "wf2_layers": wf2_layers,
        },
        mlist_info=[],
        models={model_key: model},
        objects=[ground_obj],
        textures={tex_name: tex},
        collision=collision,
        road_graph=road_graph,
        all_road_graphs={"track.ild": road_graph},
        markers=markers,
        world_center=(0.0, 0.0, 0.0),
        world_radius=float(math.hypot(half, half)),
        environment=env,
        custom_race=CustomRaceConfig(event_name="No-Rules Race", event_type="No-Rules Race"),
        available_events=["Battle (Free Roam)", "No-Rules Race"],
        default_practice_start=markers[0].marker_id,
    )
    # Expose WF2 layer metadata directly on TrackWorld as well as graf_summary
    world.wf2_layers = wf2_layers  # type: ignore[attr-defined]
    return world


def export_blank_eodmap(
    out_path: str | Path,
    *,
    title: str = "Blank Test Track",
    size_m: float = 512.0,
    grid_step: float = 16.0,
    author: str = "",
) -> dict[str, str]:
    """Generate a Blank Test Track and export it as a portable .eodmap USTAR archive."""
    world = create_blank_test_track(title=title, size_m=size_m, grid_step=grid_step)
    return eodmap.export_eodmap(
        world,
        title,
        Path(out_path),
        author=author,
        replace_retail_spawns=True,
    )
