"""Thin ctypes bridge to the native C++ eod_native_kit library."""

from __future__ import annotations

import ctypes
import json
import os
from pathlib import Path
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


class _NkSpawnSpec(ctypes.Structure):
    _fields_ = [
        ("role", ctypes.c_char_p),
        ("position", ctypes.c_double * 3),
        ("normal", ctypes.c_double * 3),
        ("heading_deg", ctypes.c_double),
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
    for role in ("grid_starts", "battle_respawns", "checkpoints", "finish_gates", "ai_waypoints"):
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
