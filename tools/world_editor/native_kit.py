"""Thin ctypes bridge to the native C++ eod_native_kit library."""

from __future__ import annotations

import ctypes
import json
import os
from pathlib import Path
import random
from typing import Any

import numpy as np

from world_loader import MeshPart, TextureAsset, WorldModel


class NativeKitError(RuntimeError):
    """Raised when a native_kit C call returns an error."""


class _NkPartView(ctypes.Structure):
    _fields_ = [
        ("texture", ctypes.c_char_p),
        ("group", ctypes.c_uint32),
        ("vertex_count", ctypes.c_uint32),
        ("index_count", ctypes.c_uint32),
        ("vertices_xyz_nrm_uv", ctypes.POINTER(ctypes.c_float)),
        ("indices", ctypes.POINTER(ctypes.c_uint32)),
    ]


class _NkMapMesh(ctypes.Structure):
    _fields_ = [
        ("vertices", ctypes.POINTER(ctypes.c_float)),
        ("indices", ctypes.POINTER(ctypes.c_uint32)),
        ("vertex_count", ctypes.c_uint32),
        ("vertex_stride", ctypes.c_uint32),
        ("index_count", ctypes.c_uint32),
        ("transform", ctypes.c_float * 12),
        ("color", ctypes.c_float * 3),
    ]


class _NkSpawnSpec(ctypes.Structure):
    _fields_ = [
        ("role", ctypes.c_char_p),
        ("position", ctypes.c_double * 3),
        ("normal", ctypes.c_double * 3),
        ("heading_deg", ctypes.c_double),
    ]


class _NkScatterSample(ctypes.Structure):
    _fields_ = [
        ("species", ctypes.c_size_t),
        ("x", ctypes.c_double),
        ("z", ctypes.c_double),
        ("yaw", ctypes.c_double),
        ("scale", ctypes.c_double),
    ]


_REPO_ROOT = Path(__file__).resolve().parents[2]
_LIB: ctypes.CDLL | None = None
_LIB_LOAD_ATTEMPTED = False
_DLL_DIR_HANDLES: list[Any] = []


def find_library() -> Path | None:
    env = os.environ.get("EOD_NATIVE_KIT_DLL", "").strip()
    if env:
        p = Path(env)
        if p.is_file():
            return p
    ext = ".dll" if os.name == "nt" else (".dylib" if os.uname().sysname == "Darwin" else ".so")
    stem = "eod_native_kit" if os.name == "nt" else "libeod_native_kit"
    candidates = [
        _REPO_ROOT / "build" / "tools" / "native_kit" / f"{stem}{ext}",
        _REPO_ROOT / "build" / f"{stem}{ext}",
        Path(__file__).resolve().parent / f"{stem}{ext}",
    ]
    for p in candidates:
        if p.is_file():
            return p
    return None


def _bind_api(lib: ctypes.CDLL) -> None:
    u32_p = ctypes.POINTER(ctypes.c_uint32)
    u8_p = ctypes.POINTER(ctypes.c_uint8)
    f32_p = ctypes.POINTER(ctypes.c_float)

    lib.nk_version.argtypes = []
    lib.nk_version.restype = ctypes.c_uint32

    lib.nk_crc32.argtypes = [u8_p, ctypes.c_uint64]
    lib.nk_crc32.restype = ctypes.c_uint32

    lib.nk_scan_library.argtypes = [
        ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int,
        ctypes.c_char_p, ctypes.c_uint32,
        ctypes.c_char_p, ctypes.c_uint32,
    ]
    lib.nk_scan_library.restype = ctypes.c_int

    lib.nk_decode_archive_texture.argtypes = [
        ctypes.c_char_p, ctypes.c_char_p,
        u32_p, u32_p, ctypes.c_uint8 * 3,
        ctypes.c_char_p, ctypes.c_uint32,
    ]
    lib.nk_decode_archive_texture.restype = ctypes.c_void_p

    lib.nk_texture_rgba.argtypes = [ctypes.c_void_p]
    lib.nk_texture_rgba.restype = u8_p

    lib.nk_free_texture.argtypes = [ctypes.c_void_p]
    lib.nk_free_texture.restype = None

    lib.nk_extract_archive_model.argtypes = [
        ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint32, ctypes.c_int,
        u32_p, ctypes.c_float * 3, ctypes.c_float * 3,
        ctypes.c_char_p, ctypes.c_uint32,
    ]
    lib.nk_extract_archive_model.restype = ctypes.c_void_p

    lib.nk_model_part_view.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.POINTER(_NkPartView)]
    lib.nk_model_part_view.restype = ctypes.c_int

    lib.nk_free_model.argtypes = [ctypes.c_void_p]
    lib.nk_free_model.restype = None

    lib.nk_compile_eodmap.argtypes = [
        ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int,
        f32_p, f32_p, ctypes.c_uint32,
        u32_p, ctypes.c_uint32,
        ctypes.POINTER(_NkSpawnSpec), ctypes.c_uint32,
        ctypes.c_char_p, ctypes.c_uint32,
        ctypes.c_char_p, ctypes.c_uint32,
    ]
    lib.nk_compile_eodmap.restype = ctypes.c_int

    lib.nk_compile_blank_test_track.argtypes = [
        ctypes.c_char_p, ctypes.c_float, ctypes.c_char_p, ctypes.c_char_p,
        ctypes.c_char_p, ctypes.c_uint32,
        ctypes.c_char_p, ctypes.c_uint32,
    ]
    lib.nk_compile_blank_test_track.restype = ctypes.c_int

    if hasattr(lib, "nk_pack_map_geometry"):
        lib.nk_pack_map_geometry.argtypes = [
            ctypes.POINTER(_NkMapMesh), ctypes.c_size_t,
            f32_p, f32_p, ctypes.c_uint32, u32_p, ctypes.c_size_t,
        ]
        lib.nk_pack_map_geometry.restype = ctypes.c_int

    if hasattr(lib, "nk_pick_gizmo_handle"):
        lib.nk_pick_gizmo_handle.argtypes = [ctypes.c_int, f32_p, f32_p, f32_p, f32_p, f32_p, ctypes.c_float]
        lib.nk_pick_gizmo_handle.restype = ctypes.c_int

    if hasattr(lib, "nk_sample_gizmo_drag"):
        lib.nk_sample_gizmo_drag.argtypes = [ctypes.c_int, f32_p, f32_p, f32_p, f32_p,
                                            ctypes.POINTER(ctypes.c_double)]
        lib.nk_sample_gizmo_drag.restype = ctypes.c_int

    if hasattr(lib, "nk_sample_scatter_brush"):
        lib.nk_sample_scatter_brush.argtypes = [
            ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_double), ctypes.c_size_t,
            ctypes.c_double, ctypes.c_uint32, ctypes.c_uint64, ctypes.c_int, ctypes.c_double,
            ctypes.c_double, ctypes.POINTER(_NkScatterSample), ctypes.POINTER(ctypes.c_size_t),
        ]
        lib.nk_sample_scatter_brush.restype = ctypes.c_size_t

    if hasattr(lib, "nk_swept_scatter_indices"):
        lib.nk_swept_scatter_indices.argtypes = [
            ctypes.POINTER(ctypes.c_double), ctypes.c_size_t, ctypes.c_double, ctypes.c_double,
            ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_size_t),
        ]
        lib.nk_swept_scatter_indices.restype = ctypes.c_size_t


def _get_lib() -> ctypes.CDLL | None:
    global _LIB, _LIB_LOAD_ATTEMPTED
    if _LIB is not None:
        return _LIB
    if _LIB_LOAD_ATTEMPTED:
        return None
    _LIB_LOAD_ATTEMPTED = True
    path = find_library()
    if path is None:
        return None
    if os.name == "nt" and hasattr(os, "add_dll_directory"):
        for d in [path.parent, *map(Path, os.environ.get("PATH", "").split(os.pathsep))]:
            if d and d.is_dir():
                try:
                    _DLL_DIR_HANDLES.append(os.add_dll_directory(str(d)))
                except OSError:
                    pass
    try:
        lib = ctypes.CDLL(str(path))
        _bind_api(lib)
        _LIB = lib
    except OSError:
        _LIB = None
    return _LIB


def is_available() -> bool:
    return _get_lib() is not None


def _require_lib() -> ctypes.CDLL:
    lib = _get_lib()
    if lib is None:
        raise NativeKitError("eod_native_kit shared library not found")
    return lib


def sample_scatter_brush(
    center: tuple[float, float], spacing: tuple[float, ...], *, radius: float, density: int,
    random_yaw: bool, yaw: float, jitter: float, rng: random.Random | None = None,
) -> tuple[list[tuple[int, float, float, float, float]], int] | None:
    sample = getattr(_get_lib(), "nk_sample_scatter_brush", None)
    if sample is None:
        return None
    distances = (ctypes.c_double * len(spacing))(*spacing)
    samples = (_NkScatterSample * density)()
    next_species = ctypes.c_size_t()
    seed = (rng or random).getrandbits(64)
    count = sample(*center, distances, len(distances), radius, density, seed, random_yaw, yaw,
                   jitter, samples, ctypes.byref(next_species))
    return [(s.species, s.x, s.z, s.yaw, s.scale) for s in samples[:count]], next_species.value


def swept_scatter_indices(
    points_xz: np.ndarray, start: np.ndarray, end: np.ndarray, radius: float,
) -> np.ndarray | None:
    sweep = getattr(_get_lib(), "nk_swept_scatter_indices", None)
    if sweep is None:
        return None
    points = np.ascontiguousarray(points_xz, dtype=np.float64)
    indices = np.empty(len(points), dtype=np.uintp)
    count = sweep(points.ctypes.data_as(ctypes.POINTER(ctypes.c_double)), len(points), *start, *end, radius,
                  indices.ctypes.data_as(ctypes.POINTER(ctypes.c_size_t)))
    return indices[:count]


_GIZMO_MODE = {"move": 0, "select": 0, "rotate": 1, "scale": 2}
_GIZMO_DRAG_MODE = {"axis": 0, "plane": 1, "rotate": 2, "heading": 3}
_F32_VEC3 = ctypes.c_float * 3
_F32_MAT3 = ctypes.c_float * 9
_F64_VEC3 = ctypes.c_double * 3


def pick_gizmo_handle(
    tool: str, ray_o: np.ndarray, ray_d: np.ndarray, origin: np.ndarray,
    axes: np.ndarray, camera: np.ndarray, size: float,
) -> int | None:
    """Return a handle index, -1 for a miss, or None when the native picker is unavailable."""
    pick = getattr(_get_lib(), "nk_pick_gizmo_handle", None)
    if pick is None:
        return None
    return pick(_GIZMO_MODE[tool], _F32_VEC3(*ray_o), _F32_VEC3(*ray_d), _F32_VEC3(*origin),
                _F32_MAT3(*axes.flat), _F32_VEC3(*camera), size)


def sample_gizmo_drag(
    mode: str, ray_o: np.ndarray, ray_d: np.ndarray, origin: np.ndarray, axis: np.ndarray,
) -> tuple[float, ...] | None:
    """Return a sample, an empty tuple for a miss, or None for an older library."""
    sample = getattr(_get_lib(), "nk_sample_gizmo_drag", None)
    if sample is None:
        return None
    result = _F64_VEC3()
    status = sample(_GIZMO_DRAG_MODE[mode], _F32_VEC3(*ray_o), _F32_VEC3(*ray_d),
                    _F32_VEC3(*origin), _F32_VEC3(*axis), result)
    if status != 1:
        return () if status == 0 else None
    return tuple(result) if mode == "plane" else (result[0],)


def pack_map_geometry(world) -> tuple[np.ndarray, np.ndarray, np.ndarray] | None:
    pack = getattr(_get_lib(), "nk_pack_map_geometry", None)
    if pack is None:
        return None

    meshes = {}
    records = []
    names = []
    vertex_count = index_count = 0
    for obj in world.objects:
        if obj.deleted or obj.source == "Retail":
            continue
        transform = (ctypes.c_float * 12)(*obj.world_matrix()[:3, :].flat)
        for part in world.models[obj.model_key].parts:
            if not part.indices.size:
                continue
            mesh_id = id(part)
            cached = meshes.get(mesh_id)
            if cached is None:
                points = np.ascontiguousarray(part.vertices, dtype=np.float32)
                faces = np.asarray(part.indices)
                if (points.ndim != 2 or points.shape[1] < 3 or
                        faces.size > 0xffffffff or points.shape[0] > 0xffffffff):
                    raise ValueError(f"Invalid mesh in {obj.name}")
                if faces.dtype != np.uint32 and (faces.min() < 0 or faces.max() >= len(points)):
                    raise ValueError(f"Invalid mesh in {obj.name}")
                faces = np.ascontiguousarray(faces, dtype=np.uint32)
                asset = world.textures.get(part.texture)
                color = _F32_VEC3(*(v / 255 for v in (asset.average_rgb if asset else (176, 181, 184))))
                cached = meshes[mesh_id] = (points, faces, color)
            points, faces, color = cached
            vertex_count += len(points)
            index_count += faces.size
            if vertex_count > 0xffffffff:
                raise ValueError(f"Invalid mesh in {obj.name}")
            records.append(_NkMapMesh(
                points.ctypes.data_as(ctypes.POINTER(ctypes.c_float)),
                faces.ctypes.data_as(ctypes.POINTER(ctypes.c_uint32)),
                len(points), points.shape[1], faces.size, transform, color,
            ))
            names.append(obj.name)

    shape = (vertex_count, 3) if records else (0,)
    positions = np.empty(shape, dtype="<f4")
    colors = np.empty_like(positions)
    indices = np.empty(index_count, dtype="<u4")
    if records:
        failed = pack(
            (_NkMapMesh * len(records))(*records), len(records),
            positions.ctypes.data_as(ctypes.POINTER(ctypes.c_float)),
            colors.ctypes.data_as(ctypes.POINTER(ctypes.c_float)), vertex_count,
            indices.ctypes.data_as(ctypes.POINTER(ctypes.c_uint32)), index_count,
        )
        if failed:
            raise ValueError(f"Invalid mesh in {names[failed - 1]}")
    return positions, colors, indices


def crc32(data: bytes) -> int:
    lib = _require_lib()
    buf = (ctypes.c_uint8 * len(data)).from_buffer_copy(data) if data else (ctypes.c_uint8 * 1)()
    return int(lib.nk_crc32(buf, ctypes.c_uint64(len(data))))


def scan_library(disc_dir: Path | str, cache_dir: Path | str, threads: int = 0) -> dict[str, Any]:
    lib = _require_lib()
    out_buf = ctypes.create_string_buffer(8192)
    err_buf = ctypes.create_string_buffer(2048)
    ok = lib.nk_scan_library(
        str(disc_dir).encode("utf-8"),
        str(cache_dir).encode("utf-8"),
        int(threads),
        out_buf,
        len(out_buf),
        err_buf,
        len(err_buf),
    )
    if not ok:
        raise NativeKitError(err_buf.value.decode("utf-8", errors="replace") or "nk_scan_library failed")
    summary = json.loads(out_buf.value.decode("utf-8"))
    cat_path = summary.get("catalog_json_path")
    if cat_path and Path(cat_path).is_file():
        with open(cat_path, "r", encoding="utf-8") as fh:
            summary["catalog"] = json.load(fh)
    return summary


def decode_archive_texture(archive_path: Path | str, member_name: str) -> TextureAsset:
    lib = _require_lib()
    w = ctypes.c_uint32()
    h = ctypes.c_uint32()
    avg = (ctypes.c_uint8 * 3)()
    err_buf = ctypes.create_string_buffer(1024)
    handle = lib.nk_decode_archive_texture(
        str(archive_path).encode("utf-8"),
        member_name.encode("utf-8"),
        ctypes.byref(w),
        ctypes.byref(h),
        avg,
        err_buf,
        len(err_buf),
    )
    if not handle:
        raise NativeKitError(err_buf.value.decode("utf-8", errors="replace") or f"Failed to decode {member_name}")
    try:
        rgba_ptr = lib.nk_texture_rgba(handle)
        nbytes = int(w.value) * int(h.value) * 4
        rgba = ctypes.string_at(rgba_ptr, nbytes) if (rgba_ptr and nbytes > 0) else b""
        alpha_kind = "opaque"
        if rgba:
            alpha = np.frombuffer(rgba, dtype=np.uint8)[3::4]
            if np.any(alpha < 250):
                alpha_kind = "cutout" if np.all((alpha < 20) | (alpha > 235)) else "blend"
        stem = Path(member_name).stem
        return TextureAsset(
            name=stem,
            width=int(w.value),
            height=int(h.value),
            rgba=rgba,
            alpha_kind=alpha_kind,
            average_rgb=(int(avg[0]), int(avg[1]), int(avg[2])),
            asset_id=f"nk:{Path(archive_path).stem}:{member_name}",
        )
    finally:
        lib.nk_free_texture(handle)


def extract_archive_model(
    archive_path: Path | str,
    member_name: str,
    *,
    model_key: str,
    name: str,
    category: str = "props",
    model_offset: int = 0,
    subtype: int = 0,
    recenter_static: bool | None = None,
    hash_hex: str = "",
) -> WorldModel:
    lib = _require_lib()
    if recenter_static is None:
        recenter_static = bool(model_offset > 0 and subtype != 3)
    part_cnt = ctypes.c_uint32()
    bmin = (ctypes.c_float * 3)()
    bmax = (ctypes.c_float * 3)()
    err_buf = ctypes.create_string_buffer(1024)
    handle = lib.nk_extract_archive_model(
        str(archive_path).encode("utf-8"),
        member_name.encode("utf-8"),
        ctypes.c_uint32(int(model_offset)),
        1 if recenter_static else 0,
        ctypes.byref(part_cnt),
        bmin,
        bmax,
        err_buf,
        len(err_buf),
    )
    if not handle:
        raise NativeKitError(err_buf.value.decode("utf-8", errors="replace") or f"Failed to extract {member_name}")
    try:
        parts: list[MeshPart] = []
        textures: list[str] = []
        tri_total = 0
        for pi in range(int(part_cnt.value)):
            pv = _NkPartView()
            if not lib.nk_model_part_view(handle, ctypes.c_uint32(pi), ctypes.byref(pv)):
                continue
            vc = int(pv.vertex_count)
            ic = int(pv.index_count)
            if vc > 0 and pv.vertices_xyz_nrm_uv:
                verts = np.ctypeslib.as_array(pv.vertices_xyz_nrm_uv, shape=(vc, 8)).copy()
            else:
                verts = np.zeros((0, 8), dtype=np.float32)
            if ic > 0 and pv.indices:
                inds = np.ctypeslib.as_array(pv.indices, shape=(ic,)).copy()
            else:
                inds = np.zeros((0,), dtype=np.uint32)
            tex = pv.texture.decode("utf-8", errors="replace") if pv.texture else ""
            if tex and tex not in textures:
                textures.append(tex)
            tc = ic // 3
            tri_total += tc
            parts.append(MeshPart(texture=tex, vertices=verts, indices=inds, tri_count=tc))
        bmin_arr = np.array([bmin[0], bmin[1], bmin[2]], dtype=np.float32)
        bmax_arr = np.array([bmax[0], bmax[1], bmax[2]], dtype=np.float32)
        return WorldModel(
            key=model_key,
            name=name,
            category=category,
            model_store=f"univ:{Path(archive_path).name}:{member_name}",
            hash_hex=hash_hex or model_key,
            parts=parts,
            tri_count=tri_total,
            textures=textures,
            bbox_min=bmin_arr,
            bbox_max=bmax_arr,
            pivot=(0.0, 0.0, 0.0),
            placed_by_map=False,
            model_offset=int(model_offset) if model_offset > 0 else None,
            subtype="Dynamic" if subtype == 3 else "Simple Model",
        )
    finally:
        lib.nk_free_model(handle)


def supports_navigation_routes() -> bool:
    library = _get_lib()
    return library is not None and library.nk_version() >= 2


def compile_eodmap(
    output_path: Path | str,
    *,
    title: str,
    author: str,
    base_arena: str,
    replace_retail_spawns: bool,
    positions_xyz: np.ndarray,
    colors_rgb: np.ndarray,
    indices: np.ndarray,
    spawns: dict[str, list[dict[str, Any]]],
) -> str:
    lib = _require_lib()
    pos_c = np.ascontiguousarray(positions_xyz, dtype=np.float32)
    col_c = np.ascontiguousarray(colors_rgb, dtype=np.float32)
    idx_c = np.ascontiguousarray(indices, dtype=np.uint32)
    if pos_c.ndim != 2 or pos_c.shape[1] != 3 or col_c.shape != pos_c.shape:
        raise ValueError("positions_xyz and colors_rgb must be (N, 3) float32")
    flat_idx = idx_c.reshape(-1)
    if len(flat_idx) % 3 != 0:
        raise ValueError("indices count must be a multiple of 3")

    spawn_items: list[_NkSpawnSpec] = []
    role_keepalive: list[bytes] = []
    for role in ("grid_starts", "battle_respawns", "checkpoints", "finish_gates", "ai_waypoints", "navigation_route"):
        rb = role.encode("utf-8")
        role_keepalive.append(rb)
        for item in spawns.get(role, ()) or ():
            p = item.get("position", (0.0, 0.0, 0.0))
            n = item.get("normal", (0.0, 1.0, 0.0))
            spec = _NkSpawnSpec()
            spec.role = rb
            spec.position[0], spec.position[1], spec.position[2] = float(p[0]), float(p[1]), float(p[2])
            spec.normal[0], spec.normal[1], spec.normal[2] = float(n[0]), float(n[1]), float(n[2])
            spec.heading_deg = float(item.get("heading_deg", 0.0))
            spawn_items.append(spec)
    spawn_arr = (_NkSpawnSpec * max(1, len(spawn_items)))()
    for i, sp in enumerate(spawn_items):
        spawn_arr[i] = sp

    sha_buf = ctypes.create_string_buffer(128)
    err_buf = ctypes.create_string_buffer(2048)
    ok = lib.nk_compile_eodmap(
        str(output_path).encode("utf-8"),
        title.encode("utf-8"),
        author.encode("utf-8"),
        base_arena.encode("utf-8"),
        1 if replace_retail_spawns else 0,
        pos_c.ctypes.data_as(ctypes.POINTER(ctypes.c_float)) if len(pos_c) else None,
        col_c.ctypes.data_as(ctypes.POINTER(ctypes.c_float)) if len(col_c) else None,
        ctypes.c_uint32(len(pos_c)),
        flat_idx.ctypes.data_as(ctypes.POINTER(ctypes.c_uint32)) if len(flat_idx) else None,
        ctypes.c_uint32(len(flat_idx)),
        spawn_arr if spawn_items else None,
        ctypes.c_uint32(len(spawn_items)),
        sha_buf,
        len(sha_buf),
        err_buf,
        len(err_buf),
    )
    if not ok:
        raise NativeKitError(err_buf.value.decode("utf-8", errors="replace") or "nk_compile_eodmap failed")
    return sha_buf.value.decode("utf-8")


def compile_blank_test_track(
    output_path: Path | str,
    *,
    half_extent_m: float = 250.0,
    title: str = "Blank Test Track",
    base_arena: str = "EMPTYT_1",
) -> str:
    lib = _require_lib()
    sha_buf = ctypes.create_string_buffer(128)
    err_buf = ctypes.create_string_buffer(2048)
    ok = lib.nk_compile_blank_test_track(
        str(output_path).encode("utf-8"),
        ctypes.c_float(float(half_extent_m)),
        title.encode("utf-8"),
        base_arena.encode("utf-8"),
        sha_buf,
        len(sha_buf),
        err_buf,
        len(err_buf),
    )
    if not ok:
        raise NativeKitError(err_buf.value.decode("utf-8", errors="replace") or "nk_compile_blank_test_track failed")
    return sha_buf.value.decode("utf-8")
