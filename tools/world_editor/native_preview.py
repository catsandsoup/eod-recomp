"""Use optional C++ widgets inside the editor's existing Qt window."""

import ctypes
from functools import lru_cache
import os
from pathlib import Path
import sys
from typing import NamedTuple

import PySide6.QtConcurrent  # Load and bundle the same Qt runtime used by the widget.
from PySide6.QtGui import QAction
from PySide6.QtWidgets import (
    QButtonGroup,
    QDialog,
    QDoubleSpinBox,
    QFrame,
    QHBoxLayout,
    QLabel,
    QPushButton,
    QWidget,
)
from shiboken6 import getCppPointer, wrapInstance


@lru_cache(maxsize=1)
def _library():
    name = {
        "darwin": "libeod_editor_preview.dylib",
        "win32": "eod_editor_preview.dll",
    }.get(sys.platform, "libeod_editor_preview.so")
    here = Path(__file__).resolve().parent
    root = here.parents[1]
    bundled = getattr(sys, "_MEIPASS", None)
    paths = []
    if configured := os.environ.get("EOD_EDITOR_PREVIEW_LIBRARY"):
        paths.append(Path(configured))
    if bundled:
        paths.append(Path(bundled) / name)
    else:
        paths.extend((root / "build" / "tools" / "world_editor" / "native" / name,
                      root / "build" / "native-editor" / name))
    for path in paths:
        if not path.is_file():
            continue
        try:
            library = ctypes.CDLL(str(path))
            library.eod_create_asset_preview.argtypes = [ctypes.c_void_p]
            library.eod_create_asset_preview.restype = ctypes.c_void_p
            library.eod_preview_texture.argtypes = [ctypes.c_void_p, ctypes.c_char_p,
                                                    ctypes.c_int, ctypes.c_int, ctypes.c_int]
            library.eod_preview_texture.restype = None
            return library
        except (AttributeError, OSError):
            continue
    return None


def create_preview(parent: QWidget) -> QWidget | None:
    library = _library()
    if library is None:
        return None
    address = library.eod_create_asset_preview(getCppPointer(parent)[0])
    return wrapInstance(address, QWidget) if address else None


def show_texture(widget: QWidget, texture) -> None:
    pixels = None
    width = height = 0
    if texture is not None and len(texture.rgba) == texture.width * texture.height * 4:
        pixels, width, height = texture.rgba, texture.width, texture.height
    _library().eod_preview_texture(getCppPointer(widget)[0], pixels, width, height, 0)


@lru_cache(maxsize=1)
def _navigation_library():
    library = _library()
    if library is None:
        return None
    try:
        library.eod_create_navigation_panel.argtypes = [ctypes.c_void_p]
        library.eod_create_navigation_panel.restype = ctypes.c_void_p
        library.eod_navigation_focus_button.argtypes = [ctypes.c_void_p]
        library.eod_navigation_focus_button.restype = ctypes.c_void_p
        library.eod_update_navigation_panel.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p,
                                                       ctypes.c_char_p, ctypes.c_int, ctypes.c_int,
                                                       ctypes.c_int, ctypes.c_int]
        library.eod_update_navigation_panel.restype = None
    except AttributeError:
        return None
    return library


def create_navigation_panel(parent: QWidget) -> tuple[QWidget, QPushButton] | None:
    library = _navigation_library()
    if library is None:
        return None
    address = library.eod_create_navigation_panel(getCppPointer(parent)[0])
    if not address:
        return None
    panel = wrapInstance(address, QWidget)
    focus = wrapInstance(library.eod_navigation_focus_button(address), QPushButton)
    return panel, focus


def update_navigation_panel(widget: QWidget, line: str, result: str, color: str,
                            counts: tuple[int, int, int], can_focus: bool) -> None:
    _navigation_library().eod_update_navigation_panel(getCppPointer(widget)[0], line.encode("utf-8"),
                                                     result.encode("utf-8"), color.encode("utf-8"),
                                                     *counts, can_focus)


@lru_cache(maxsize=1)
def _package_dialog_library():
    library = _library()
    if library is None:
        return None
    try:
        create = library.eod_create_package_dialog
    except AttributeError:
        return None
    create.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p]
    create.restype = ctypes.c_void_p
    return library


def create_package_dialog(parent: QWidget | None, name: str, game_dir: Path | None) -> QDialog | None:
    library = _package_dialog_library()
    if library is None or parent is None:
        return None
    directory = str(game_dir.expanduser()).encode("utf-8") if game_dir is not None else None
    address = library.eod_create_package_dialog(getCppPointer(parent)[0], name.encode("utf-8"), directory)
    return wrapInstance(address, QDialog) if address else None


class SplinePlacementOption(NamedTuple):
    label: str
    spacing_m: float
    offset_m: float
    specified_count: int | None


class _SplinePlacementOption(ctypes.Structure):
    _fields_ = [
        ("label", ctypes.c_char_p),
        ("spacing", ctypes.c_double),
        ("offset", ctypes.c_double),
        ("count", ctypes.c_int),
        ("counted", ctypes.c_int),
    ]


@lru_cache(maxsize=1)
def _spline_placement_factory():
    create = getattr(_library(), "eod_create_spline_placement_dialog", None)
    if create is not None:
        create.argtypes = [ctypes.c_void_p, ctypes.POINTER(_SplinePlacementOption),
                           ctypes.c_int, ctypes.c_int, ctypes.c_int]
        create.restype = ctypes.c_void_p
    return create


def create_native_spline_placement_dialog(parent: QWidget, options: list[SplinePlacementOption],
                                          active_index: int, can_place: bool) -> QDialog | None:
    create = _spline_placement_factory()
    if create is None:
        return None
    rows = (_SplinePlacementOption * len(options))(*(
        _SplinePlacementOption(option.label.encode("utf-8"), option.spacing_m, option.offset_m,
                               option.specified_count or 0, option.specified_count is not None)
        for option in options
    ))
    address = create(getCppPointer(parent)[0], rows, len(rows), active_index, can_place)
    return wrapInstance(address, QDialog) if address else None


@lru_cache(maxsize=1)
def _playtest_surface_factory():
    library = _library()
    create = getattr(library, "eod_create_playtest_surface", None)
    if create is not None:
        create.argtypes = [ctypes.c_void_p, ctypes.c_char_p]
        create.restype = ctypes.c_void_p
    return create


def create_playtest_surface(parent: QWidget, frame_path: Path) -> QWidget | None:
    create = _playtest_surface_factory()
    if create is None:
        return None
    address = create(getCppPointer(parent)[0], str(frame_path).encode("utf-8"))
    return wrapInstance(address, QWidget) if address else None


@lru_cache(maxsize=1)
def _playtest_controls_factory():
    create = getattr(_library(), "eod_create_playtest_controls", None)
    if create is not None:
        create.argtypes = [ctypes.c_void_p]
        create.restype = ctypes.c_void_p
    return create


def create_playtest_controls(parent: QWidget) -> QFrame | None:
    create = _playtest_controls_factory()
    if create is None:
        return None
    address = create(getCppPointer(parent)[0])
    return wrapInstance(address, QFrame) if address else None


@lru_cache(maxsize=1)
def _track_mode_bar_factory():
    create = getattr(_library(), "eod_create_track_mode_bar", None)
    if create is not None:
        create.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_char_p), ctypes.c_int, ctypes.c_int]
        create.restype = ctypes.c_void_p
    return create


class TrackModeBar(NamedTuple):
    widget: QFrame
    group: QButtonGroup
    buttons: dict[str, QPushButton]
    drive: QPushButton
    check_route: QPushButton
    dirty_badge: QLabel


def _fallback_track_mode_bar(parent: QWidget, modes: tuple[str, ...], active_mode: int) -> TrackModeBar:
    bar = QFrame(parent)
    layout = QHBoxLayout(bar)
    layout.setContentsMargins(8, 4, 8, 4)
    layout.setSpacing(4)
    group = QButtonGroup(bar)
    group.setExclusive(True)
    buttons = {}
    for index, mode in enumerate(modes):
        button = QPushButton(mode, bar)
        button.setCheckable(True)
        group.addButton(button, index)
        button.setChecked(index == active_mode)
        layout.addWidget(button)
        buttons[mode] = button

    layout.addStretch(1)
    drive = QPushButton("Drive", bar)
    check_route = QPushButton("Check Route", bar)
    dirty_badge = QLabel(bar)
    for widget in (drive, check_route, dirty_badge):
        layout.addWidget(widget)
    drive.hide()
    check_route.hide()
    return TrackModeBar(bar, group, buttons, drive, check_route, dirty_badge)


def create_track_mode_bar(parent: QWidget, modes: tuple[str, ...], active: str) -> TrackModeBar:
    active_mode = modes.index(active)
    create = _track_mode_bar_factory()
    address = None
    if create is not None:
        names = (ctypes.c_char_p * len(modes))(*(mode.encode("utf-8") for mode in modes))
        address = create(getCppPointer(parent)[0], names, len(modes), active_mode)

    if address:
        widget = wrapInstance(address, QFrame)
        group = widget.findChild(QButtonGroup, "trackModeGroup")
        controls = TrackModeBar(
            widget, group, {mode: group.button(index) for index, mode in enumerate(modes)},
            widget.findChild(QPushButton, "trackDriveButton"),
            widget.findChild(QPushButton, "trackCheckRouteButton"),
            widget.findChild(QLabel, "TrackDirtyBadge"),
        )
    else:
        controls = _fallback_track_mode_bar(parent, modes, active_mode)

    controls.widget.setObjectName("TrackEditModeBar")
    controls.widget.setStyleSheet(
        "QFrame#TrackEditModeBar { background: #141923; border-bottom: 1px solid #263142; }"
        "QFrame#TrackEditModeBar QPushButton { background: transparent; color: #cbd5e1; border: 1px solid transparent; "
        "border-radius: 4px; padding: 3px 10px; font-weight: 600; font-size: 8.5pt; }"
        "QFrame#TrackEditModeBar QPushButton:hover { background: #1e293b; color: #f8fafc; }"
        "QFrame#TrackEditModeBar QPushButton:checked { background: #2563eb; color: #ffffff; border-color: #3b82f6; }"
    )
    controls.drive.setToolTip("Switch between editing and driving (F4)")
    controls.dirty_badge.setObjectName("TrackDirtyBadge")
    controls.dirty_badge.setToolTip("Unsaved track changes")
    controls.dirty_badge.setStyleSheet(
        "color: #fbbf24; font-weight: 800; font-size: 11pt; padding: 0 6px; background: transparent;"
    )
    return controls


class _TransformAxes(NamedTuple):
    x: QDoubleSpinBox
    y: QDoubleSpinBox
    z: QDoubleSpinBox

    def values(self) -> tuple[float, float, float]:
        return self.x.value(), self.y.value(), self.z.value()


class _ObjectTransformEditor:
    def __init__(self, library, address: int):
        self._library = library
        self._address = address
        self.widget = wrapInstance(address, QWidget)
        axes = [self.widget.findChild(QDoubleSpinBox, f"transformAxis{axis}") for axis in range(9)]
        self.position = _TransformAxes(*axes[:3])
        self.rotation = _TransformAxes(*axes[3:6])
        self.scale = _TransformAxes(*axes[6:])
        self.editing_finished = self.widget.findChild(QAction, "transformCommit").triggered

    def set_values(self, position, rotation, scale) -> None:
        values = (ctypes.c_double * 9)(*position, *rotation, *scale)
        self._library.eod_set_object_transform(self._address, values)

    def flush(self) -> None:
        self._library.eod_flush_object_transform(self._address)


@lru_cache(maxsize=1)
def _object_transform_library():
    library = _library()
    if library is None:
        return None
    try:
        library.eod_create_object_transform_editor.argtypes = [ctypes.c_void_p]
        library.eod_create_object_transform_editor.restype = ctypes.c_void_p
        library.eod_set_object_transform.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_double)]
        library.eod_set_object_transform.restype = None
        library.eod_flush_object_transform.argtypes = [ctypes.c_void_p]
        library.eod_flush_object_transform.restype = None
    except AttributeError:
        return None
    return library


def create_object_transform_editor(parent: QWidget) -> _ObjectTransformEditor | None:
    library = _object_transform_library()
    if library is None:
        return None
    address = library.eod_create_object_transform_editor(getCppPointer(parent)[0])
    return _ObjectTransformEditor(library, address) if address else None
