"""Qt native child and geometry bridge for the in-process Plume viewport."""
from __future__ import annotations

import ctypes
import os
import shutil
import sys
from pathlib import Path
from typing import Iterable

import numpy as np
from PySide6.QtCore import Qt
from PySide6.QtWidgets import QWidget

from project_state import build_eodhtx_from_rgba

_DLL_DIR_HANDLES: list[object] = []
_REGISTERED_DLL_DIRS: set[str] = set()


def register_windows_dll_directories(extra_dirs: Iterable[Path | str] = ()) -> list[Path]:
    """Register Windows DLL search directories for Plume & MinGW/Vulkan runtime dependencies."""
    if os.name != "nt" or not hasattr(os, "add_dll_directory"):
        return []

    here = Path(__file__).resolve()
    repo_root = here.parents[2]
    candidates: list[Path] = []

    for raw in extra_dirs:
        if raw:
            candidates.append(Path(raw).expanduser())

    if getattr(sys, "frozen", False):
        exe_dir = Path(sys.executable).resolve().parent
        candidates.extend([exe_dir, exe_dir.parent])

    candidates.extend([
        here.parent,
        here.parents[1],
        repo_root / "build",
        repo_root / "build-win",
    ])

    for env_key in ("EOD_VULKAN_SDK", "VULKAN_SDK"):
        sdk = os.environ.get(env_key, "").strip()
        if sdk:
            candidates.append(Path(sdk) / "Bin")

    for entry in os.environ.get("PATH", "").split(os.pathsep):
        if entry:
            candidates.append(Path(entry))

    # Only fall back to scanning toolchains for libc++.dll if none of the direct/PATH dirs provide it.
    has_libcpp = any((d / "libc++.dll").is_file() for d in candidates if d.is_dir())
    if not has_libcpp:
        for tool in ("clang++", "llvm-objdump"):
            found = shutil.which(tool)
            if found:
                candidates.append(Path(found).resolve().parent)
                break
        winget_root = Path.home() / "AppData" / "Local" / "Microsoft" / "WinGet" / "Packages"
        if winget_root.is_dir():
            for bin_dir in sorted(winget_root.glob("MartinStorsjo.LLVM-MinGW*/*/bin")):
                candidates.append(bin_dir)
                break

    added: list[Path] = []
    for raw_dir in candidates:
        try:
            if not raw_dir.is_dir():
                continue
            resolved = raw_dir.resolve()
        except OSError:
            continue
        key = os.path.normcase(str(resolved))
        if key in _REGISTERED_DLL_DIRS:
            continue
        try:
            handle = os.add_dll_directory(str(resolved))
        except OSError:
            continue
        _DLL_DIR_HANDLES.append(handle)
        _REGISTERED_DLL_DIRS.add(key)
        added.append(resolved)
    return added

VERTEX = np.dtype([("xyz", "<f4", 3), ("uv", "<f4", 2), ("normal", "i1", 4), ("color", "u1", 4)])
BATCH = np.dtype([("first", "<u4"), ("count", "<u4"), ("slot", "<u4"), ("center", "<f4", 3)])
ALPHA_KIND = {"opaque": 0, "cutout": 1, "blend": 2}


def pack_world(world, layers, slots, spans=None):
    """Bake visible placements, batching solid surfaces and keeping translucent parts separate."""
    vertices, solid, blended = [], {}, []
    base = 0
    for obj in world.objects:
        if not layers.get(obj.category, True) or not world.object_visible_in_event_template(obj):
            continue
        model = world.models.get(obj.model_key)
        if model is None:
            continue
        first = base
        transform = obj.world_matrix()
        for part in model.parts:
            if not len(part.indices):
                continue
            src = part.vertices
            vertex = np.zeros(len(src), dtype=VERTEX)
            vertex["xyz"] = src[:, :3] @ transform[:3, :3].T + transform[:3, 3]
            vertex["uv"] = src[:, 6:8]
            vertex["color"] = (168, 176, 189, 255)  # the shared untextured fallback
            texture = world.textures.get(part.texture)
            slot = slots.setdefault(part.texture, len(slots) + 1) if texture is not None else 0
            vertices.append(vertex)
            indices = np.asarray(part.indices, dtype="<u4").reshape(-1) + base
            if texture is not None and texture.alpha_kind == "blend":
                blended.append((slot, indices, tuple(vertex["xyz"].mean(axis=0))))
            else:
                solid.setdefault(slot, []).append(indices)
            base += len(src)
        if spans is not None and base > first:
            spans[obj.obj_id] = (first, base)
    if not vertices:
        return np.empty(0, dtype=VERTEX), np.empty(0, dtype="<u4"), np.empty(0, dtype=BATCH)
    index_parts, records, offset = [], [], 0
    for slot, parts in solid.items():
        count = sum(len(indices) for indices in parts)
        records.append((offset, count, slot, (0, 0, 0)))
        index_parts.extend(parts)
        offset += count
    for slot, indices, center in blended:
        records.append((offset, len(indices), slot, center))
        index_parts.append(indices)
        offset += len(indices)
    return np.concatenate(vertices), np.concatenate(index_parts), np.array(records, dtype=BATCH)


def clip_matrix(view_proj):
    """OpenGL LH camera to Vulkan's top-left viewport and reversed [0, 1] depth."""
    clip = np.array(view_proj, dtype=np.float32, order="C", copy=True)
    clip[1] = -clip[1]
    clip[2] = (clip[3] - clip[2]) * 0.5
    return clip


class PlumeViewport(QWidget):
    def __init__(self, parent: QWidget, module_path: str):
        super().__init__(parent)
        resolved_module = Path(module_path).expanduser().resolve(strict=True)
        register_windows_dll_directories([resolved_module.parent])
        try:
            self.lib = ctypes.CDLL(str(resolved_module))
        except OSError as exc:
            raise OSError(f"Failed to load Plume DLL '{resolved_module}': {exc}") from exc
        ptr, u32 = ctypes.c_void_p, ctypes.c_uint32
        self.lib.eod_plume_view_create.argtypes = [ptr]
        self.lib.eod_plume_view_create.restype = ptr
        self.lib.eod_plume_view_destroy.argtypes = [ptr]
        self.lib.eod_plume_view_destroy.restype = None
        self.lib.eod_plume_view_mesh.argtypes = [ptr, ptr, u32, ptr, u32, ptr, u32]
        self.lib.eod_plume_view_mesh.restype = ctypes.c_bool
        self._patch = getattr(self.lib, "eod_plume_view_vertices", None)
        if self._patch is not None:
            self._patch.argtypes = [ptr, u32, ptr, u32]
            self._patch.restype = ctypes.c_bool
        self.lib.eod_plume_view_texture.argtypes = [ptr, u32, u32, u32, u32, ctypes.c_char_p, ctypes.c_uint64]
        self.lib.eod_plume_view_texture.restype = ctypes.c_bool
        self.lib.eod_plume_view_clear_textures.argtypes = [ptr]
        self.lib.eod_plume_view_clear_textures.restype = None
        if hasattr(self.lib, "eod_plume_view_overlay"):
            self.lib.eod_plume_view_overlay.argtypes = [ptr, ptr, u32, ptr, u32]
            self.lib.eod_plume_view_overlay.restype = ctypes.c_bool
        self.lib.eod_plume_view_draw.argtypes = [ptr, u32, u32, ptr, ptr, ptr]
        self.lib.eod_plume_view_draw.restype = ctypes.c_int
        self.handle = None
        self.triangles = 0
        self.presented = 0
        self._world = None
        self._slots = {}
        self._resident = {}
        self.setFocusPolicy(Qt.FocusPolicy.NoFocus)
        self.setAttribute(Qt.WidgetAttribute.WA_DontCreateNativeAncestors)
        self.setAttribute(Qt.WidgetAttribute.WA_NativeWindow)
        self.setAttribute(Qt.WidgetAttribute.WA_TransparentForMouseEvents)
        self.setAttribute(Qt.WidgetAttribute.WA_NoSystemBackground)

    def paintEvent(self, event):
        # Plume presents to the platform surface directly.
        pass

    def open_surface(self):
        if not self.handle:
            self.show()
            self.handle = self.lib.eod_plume_view_create(int(self.winId()))
            if not self.handle:
                raise RuntimeError("could not create a Vulkan child surface")

    def close_surface(self):
        if self.handle:
            self.lib.eod_plume_view_destroy(self.handle)
            self.handle = None
        self._world = None
        self._slots.clear()
        self._resident.clear()
        self.hide()

    def _upload_texture(self, name, texture):
        cached = self._resident.get(name)
        source_size = (texture.width, texture.height)
        retail_size = (texture.orig_width, texture.orig_height) if texture.is_replaced else source_size
        params = (source_size, retail_size, texture.alpha_kind)
        if cached and cached[0] is texture.rgba and cached[1:] == params:
            return
        encoded, width, height = build_eodhtx_from_rgba(texture.rgba, *source_size, *retail_size)
        # The native uploader takes the tightly packed RGBA levels after the EODHTX1 header.
        pixels = encoded[16:]
        if not self.lib.eod_plume_view_texture(self.handle, self._slots[name], width, height,
                                               ALPHA_KIND[texture.alpha_kind], pixels, len(pixels)):
            raise RuntimeError(f"could not upload track texture {name!r}")
        self._resident[name] = (texture.rgba, *params)

    def update_textures(self, world, names):
        """Update the changed descriptors, requesting geometry regrouping for alpha class changes."""
        if world is not self._world:
            return True
        regroup = False
        for name in names:
            texture = world.textures.get(name)
            cached = self._resident.get(name)
            if texture is None or cached is None:
                regroup = True
                continue
            regroup |= cached[-1] != texture.alpha_kind
            self._upload_texture(name, texture)
        return regroup

    def upload(self, world, layers):
        if world is not self._world:
            self.lib.eod_plume_view_clear_textures(self.handle)
            self._world = world
            self._slots.clear()
            self._resident.clear()
        self._spans = {}
        vertices, indices, batches = pack_world(world, layers, self._slots, self._spans)
        self._packed = vertices, indices, batches
        used_slots = set(batches["slot"])
        for name, slot in self._slots.items():
            if slot in used_slots:
                self._upload_texture(name, world.textures[name])
        if not self.lib.eod_plume_view_mesh(self.handle, vertices.ctypes.data, len(vertices),
                                            indices.ctypes.data, len(indices), batches.ctypes.data, len(batches)):
            raise RuntimeError("could not upload the current track geometry")
        self.triangles = len(indices) // 3

    def move_placements(self, world, objects):
        """Patch pre-existing, textured instances without repacking the rest of the map."""
        vertices, indices, batches = self._packed
        for obj in objects:
            if obj.obj_id not in self._spans:
                return False
            first, end = self._spans[obj.obj_id]
            at = first
            transform = obj.world_matrix()
            for part in world.models[obj.model_key].parts:
                if not len(part.indices):
                    continue
                stop = at + len(part.vertices)
                if stop > end:
                    return False
                vertices["xyz"][at:stop] = part.vertices[:, :3] @ transform[:3, :3].T + transform[:3, 3]
                at = stop
            if at != end:
                return False
            if self._patch is not None and not self._patch(self.handle, first, vertices[first:end].ctypes.data, end-first):
                return False
        if self._patch is not None:
            return True
        # Older viewport modules still display the moving textured object.
        return self.lib.eod_plume_view_mesh(self.handle, vertices.ctypes.data, len(vertices), indices.ctypes.data,
                                            len(indices), batches.ctypes.data, len(batches))

    def upload_overlay(self, top_verts: np.ndarray | None, depth_verts: np.ndarray | None) -> bool:
        """Upload 3D triangle overlays (gizmos, selection boxes, roads, markers, collision)."""
        if not self.handle or not hasattr(self.lib, "eod_plume_view_overlay"):
            return False
        t_arr = (
            np.ascontiguousarray(top_verts, dtype=np.float32).reshape(-1, 7)
            if top_verts is not None and len(top_verts) >= 3
            else None
        )
        d_arr = (
            np.ascontiguousarray(depth_verts, dtype=np.float32).reshape(-1, 7)
            if depth_verts is not None and len(depth_verts) >= 3
            else None
        )
        t_ptr = t_arr.ctypes.data if t_arr is not None else 0
        t_cnt = int(len(t_arr)) if t_arr is not None else 0
        d_ptr = d_arr.ctypes.data if d_arr is not None else 0
        d_cnt = int(len(d_arr)) if d_arr is not None else 0
        return bool(self.lib.eod_plume_view_overlay(self.handle, t_ptr, t_cnt, d_ptr, d_cnt))

    def draw(self, view_proj, env):
        matrix = clip_matrix(view_proj)
        fog = np.array((*env.fog_color, 0, env.fog_start, env.fog_end, env.fog_density, env.ambient_intensity),
                       dtype=np.float32)
        clear = np.array(env.sky_horizon, dtype=np.float32)
        dpr = self.devicePixelRatioF()
        width, height = round(self.width() * dpr), round(self.height() * dpr)
        result = self.lib.eod_plume_view_draw(self.handle, width, height, matrix.ctypes.data,
                                              fog.ctypes.data, clear.ctypes.data)
        if result < 0:
            raise RuntimeError(f"native presentation failed at {width}×{height}")
        self.presented += result
        return result > 0
