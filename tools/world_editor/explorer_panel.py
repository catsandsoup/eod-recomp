"""Left Explorer Panel for EOD World Editor.

Contains:
  - Track selector QComboBox (all retail .TRK files in DATA/TRACKS)
  - Scene tree, track sections, layers and spawns
  - Asset library with search, categories, thumbnail browsing and placement. It can live
    in the Models tab or in a separate dock without duplicating the selection or catalog.
"""

from __future__ import annotations

import ctypes
import re
import shlex
from contextlib import ExitStack, contextmanager
from fnmatch import fnmatchcase
from functools import lru_cache, partial
from pathlib import Path
from typing import Any

from foliage import is_foliage_asset, matches_foliage
from perf_profiler import get_profiler

from PySide6.QtCore import QByteArray, QEvent, QItemSelectionModel, QMimeData, QSize, Qt, QTimer, Signal
from PySide6.QtGui import QColor, QDrag, QIcon, QPainter, QPen, QPixmap
from PySide6.QtWidgets import (
    QAbstractItemView,
    QCheckBox,
    QComboBox,
    QFrame,
    QGridLayout,
    QHBoxLayout,
    QHeaderView,
    QLabel,
    QLineEdit,
    QListView,
    QListWidget,
    QListWidgetItem,
    QMenu,
    QPushButton,
    QTabWidget,
    QTreeWidget,
    QTreeWidgetItem,
    QVBoxLayout,
    QWidget,
)

from theme import (
    BG_ELEVATED,
    BORDER,
    TEXT_MUTED,
    TEXT_PRIMARY,
    TEXT_SECONDARY,
    svg_icon,
)
from thumbnails import THUMB_H, THUMB_W, ThumbnailCache, render_model_thumbnail_qimage
from viewport_gl import MIME_MODEL_KEY
from workers import CancelToken, ThumbnailBatchWorker, start_worker
from world_loader import event_start_references, TrackWorld, WorldMarker, WorldModel, WorldObject


_RAW_SUBMESH_TAG_RE = re.compile(r"\s+\[[^\]]+\]$")
_RAW_SUBMESH_RE = re.compile(
    r"^(?:\d+)?shadow(?:[_.-]|$)"
    r"|^branch(?:[_.-]|$)"
    r"|^lod(?:[_-]|$|\d)"
    r"|[_-]lod(?:\d*|[_.-]|$)"
    r"|[_-]col(?:\d*|[_.-]|$)"
    r"|[_-]sh(?:d|ad)?(?:[_.-]|$)"
)
def _asset_search_terms(query: str) -> list[tuple[str, str, bool]]:
    lexer = shlex.shlex(query, posix=True)
    lexer.whitespace_split = True
    lexer.commenters = ""
    lexer.escape = ""
    try:
        words = list(lexer)
    except ValueError as exc:
        raise ValueError("Close the quotation mark in the asset search.") from exc

    terms = []
    for word in words:
        excluded = word.startswith("-")
        word = word[1:] if excluded else word
        field, separator, value = word.casefold().partition(":")
        if not separator:
            field, value = "text", field
        elif field not in ("tag", "file", "mod"):
            raise ValueError(f"Unknown filter '{field}:'. Use tag:, file: or mod:.")

        value = value.strip()
        if field == "mod":
            if value:
                raise ValueError("Use mod: or -mod: without a value to filter project assets.")
        elif not value:
            prompt = {"text": "Enter a word after -.", "tag": "Enter a category or subtype after tag:.",
                      "file": "Enter a file name prefix or pattern after file:."}
            raise ValueError(prompt[field])

        if field == "file":
            value = value.replace("\\", "/")
            if not any(wildcard in value for wildcard in "*?["):
                value += "*"
        terms.append((field, value, excluded))
    return terms


def _asset_matches_search(terms: list[tuple[str, str, bool]], *, name: str, category: str, subtype: str,
                          files: tuple[str, ...], textures: list[str], project_asset: bool) -> bool:
    tags = (category.casefold(), subtype.casefold())
    searchable_text = " ".join((name, category, subtype, *files, *textures)).casefold()
    filenames = set()
    if any(field == "file" for field, _, _ in terms):
        for file in files:
            if file:
                path = file.replace("\\", "/").casefold()
                base = path.rsplit("/", 1)[-1]
                filenames.update((path, base, base.rsplit(".", 1)[0]))

    for field, value, excluded in terms:
        if field == "tag":
            matches = value in tags
        elif field == "file":
            matches = any(fnmatchcase(filename, value) for filename in filenames)
        elif field == "mod":
            matches = project_asset
        else:
            matches = value in searchable_text
        if matches == excluded:
            return False
    return True


class _AssetSearchTerm(ctypes.Structure):
    _fields_ = [("field", ctypes.c_uint8), ("excluded", ctypes.c_uint8), ("value", ctypes.c_char_p)]


@lru_cache(maxsize=1)
def _asset_search_api():
    from native_kit import _get_lib

    library = _get_lib()
    if library is None:
        return None
    try:
        create = library.nk_asset_search_create
        matches = library.nk_asset_search_matches
        destroy = library.nk_asset_search_destroy
    except AttributeError:
        return None
    create.argtypes = [ctypes.POINTER(_AssetSearchTerm), ctypes.c_uint32]
    create.restype = ctypes.c_void_p
    matches.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p,
                        ctypes.POINTER(ctypes.c_char_p), ctypes.c_uint32, ctypes.c_int]
    matches.restype = ctypes.c_int
    destroy.argtypes = [ctypes.c_void_p]
    destroy.restype = None
    return create, matches, destroy


@contextmanager
def _asset_search_matcher(terms: list[tuple[str, str, bool]]):
    fallback = partial(_asset_matches_search, terms)
    api = _asset_search_api() if terms else None
    if api is None or any("\0" in value for _, value, _ in terms):
        yield fallback
        return

    create, match, destroy = api
    fields = {"text": 0, "tag": 1, "file": 2, "mod": 3}
    try:
        packed = (_AssetSearchTerm * len(terms))(*(
            _AssetSearchTerm(fields[field], excluded, value.encode("utf-8"))
            for field, value, excluded in terms
        ))
    except UnicodeEncodeError:
        yield fallback
        return
    search = create(packed, len(packed))
    if not search:
        yield fallback
        return

    match_text = any(field == "text" for field, _, _ in terms)
    match_tags = any(field == "tag" for field, _, _ in terms)
    match_files = any(field == "file" for field, _, _ in terms)

    def matches(*, name, category, subtype, files, textures, project_asset):
        try:
            text = " ".join((name, category, subtype, *files, *textures)).casefold().encode() if match_text else b""
            tag = category.casefold().encode() if match_tags else b""
            kind = subtype.casefold().encode() if match_tags else b""
            paths = [path.casefold().encode() for path in files] if match_files else []
            if not any(b"\0" in part for part in (text, tag, kind, *paths)):
                packed_paths = (ctypes.c_char_p * len(paths))(*paths) if paths else None
                result = match(search, text, tag, kind, packed_paths, len(paths), project_asset)
                if result >= 0:
                    return bool(result)
        except UnicodeEncodeError:
            pass
        return fallback(name=name, category=category, subtype=subtype, files=files,
                        textures=textures, project_asset=project_asset)

    try:
        yield matches
    finally:
        destroy(search)


def _model_source_files(model_store: str) -> tuple[str, ...]:
    if model_store.startswith("univ:"):
        return tuple(model_store.split(":", 2)[1:])
    archive, separator, member = model_store.partition("::")
    return (archive, member) if separator else ()


def is_raw_submesh_model(name: str, model_key: str = "") -> bool:
    """Return True for internal raw sub-mesh fragments (shadow_*, branch_*, *_lod*, *_col*, etc.)."""
    s = (name or "").strip().lower()
    if s:
        if s.endswith("]") and "[" in s:
            s = _RAW_SUBMESH_TAG_RE.sub("", s)
        if s.endswith((".tex", ".mod")):
            s = s[:-4]
        if _RAW_SUBMESH_RE.search(s):
            return True
    if model_key:
        k = model_key.strip().lower()
        if k.startswith("mod:"):
            stem = k[4:]
            if stem.endswith((".mod", ".tex")):
                stem = stem[:-4]
            if _RAW_SUBMESH_RE.search(stem):
                return True
    return False


class ModelGridWidget(QListWidget):
    """Responsive thumbnail grid supporting drag-and-drop onto the 3D viewport."""

    modelPlaceRequested = Signal(str)

    def __init__(self, parent: QWidget | None = None):
        super().__init__(parent)
        self.setViewMode(QListView.ViewMode.IconMode)
        self.setResizeMode(QListView.ResizeMode.Adjust)
        self.setMovement(QListView.Movement.Static)
        self.setWrapping(True)
        self.setSpacing(0)
        self.setIconSize(QSize(THUMB_W, THUMB_H))
        self.setGridSize(QSize(THUMB_W + 18, THUMB_H + 34))
        self.setHorizontalScrollBarPolicy(Qt.ScrollBarPolicy.ScrollBarAlwaysOff)
        self.setUniformItemSizes(True)
        self.setWordWrap(True)
        self.setDragEnabled(True)
        self.setSelectionMode(QListWidget.SelectionMode.SingleSelection)
        self.itemDoubleClicked.connect(self._on_double_click)

    def resizeEvent(self, event):
        super().resizeEvent(event)
        # The icon view keeps a small inset around its first and last cells.
        width = max(1, self.viewport().width() - 6)
        columns = max(1, width // THUMB_W)
        cell = QSize(width // columns, THUMB_H + 28)
        if self.gridSize() != cell:
            self.setGridSize(cell)
            self.setIconSize(QSize(min(THUMB_W, max(1, cell.width() - 10)), THUMB_H))

    def _on_double_click(self, item: QListWidgetItem) -> None:
        mkey = item.data(Qt.ItemDataRole.UserRole)
        if mkey:
            self.modelPlaceRequested.emit(str(mkey))

    def startDrag(self, supportedActions) -> None:
        item = self.currentItem()
        if item is None:
            return
        mkey = item.data(Qt.ItemDataRole.UserRole)
        if not mkey:
            return
        mime = QMimeData()
        mime.setData(MIME_MODEL_KEY, QByteArray(str(mkey).encode("utf-8")))
        drag = QDrag(self)
        drag.setMimeData(mime)
        pm = item.icon().pixmap(QSize(THUMB_W, THUMB_H))
        if not pm.isNull():
            drag.setPixmap(pm)
        drag.exec(Qt.DropAction.CopyAction)


class ExplorerPanel(QWidget):
    """Left sidebar with Track Selector, Scene Tree, 2-column Models Grid (incl. Cars & Wrecks), Mlists, and Layers."""

    trackSelected = Signal(str)          # .TRK file path
    objectPicked = Signal(str)           # obj_id
    addPracticeStartRequested = Signal()
    swapSpawnRoleRequested = Signal()
    practiceSelectedRequested = Signal()
    defaultPracticeRequested = Signal()
    addBattleSpawnRequested = Signal()
    markerPicked = Signal(str)           # marker_id
    roadLineSelected = Signal(str)       # .ild name
    modelPlaceRequested = Signal(str)    # model_key (double-click or Place button)
    modelSelected = Signal(str)          # model_key (single click -> updates Ghost/Scatter target)
    ghostPlaceRequested = Signal(str)    # model_key -> activate Ghost Place Mode
    scatterModeRequested = Signal(str)   # model_key -> activate Scatter Brush Mode
    foliageScatterRequested = Signal(list)
    replaceSelectedRequested = Signal(str)  # model_key -> Replace Selection With this model
    layerToggled = Signal(str, bool)     # layer_key, visible
    carsRequested = Signal()             # user clicked Cars filter before car library loaded
    universalCatalogRequested = Signal() # user clicked All Disc library toggle
    objectVisibilityToggled = Signal(str, bool)  # obj_id, visible
    objectFrozenToggled = Signal(str, bool)      # obj_id, frozen
    objectRenamed = Signal(str, str)             # obj_id, new_name
    sceneContextActionRequested = Signal(str, str)  # obj_id, action

    def __init__(self, parent: QWidget | None = None, *, asset_library_docked: bool = False):
        super().__init__(parent)
        self.setMinimumWidth(275)
        self.setMaximumWidth(420)
        self._asset_library_docked = asset_library_docked
        self.world: TrackWorld | None = None
        self.event_starts: list[WorldMarker] = []
        self._universal_catalog: list[dict[str, Any]] = []
        self._universal_by_key: dict[str, dict[str, Any]] = {}
        self._rebuilding_tree: bool = False
        self.thumb_cache = ThumbnailCache()
        self._thumb_gen: int = 0
        self._thumb_token: CancelToken | None = None
        self._thumb_item_map: dict[str, QListWidgetItem] = {}
        self._placeholder_icon = QIcon(self._make_placeholder_pixmap())

        root = QVBoxLayout(self)
        root.setContentsMargins(8, 8, 8, 8)
        root.setSpacing(6)

        # Track selector header
        trk_row = QHBoxLayout()
        trk_row.setSpacing(6)
        lbl_trk = QLabel("TRACK")
        lbl_trk.setProperty("sectionTitle", True)
        self.track_combo = QComboBox()
        self.track_combo.setMinimumHeight(28)
        self.track_combo.currentIndexChanged.connect(self._on_track_combo)
        trk_row.addWidget(lbl_trk)
        trk_row.addWidget(self.track_combo, 1)
        root.addLayout(trk_row)

        # The hierarchy stays in the explorer when assets are shown below the viewport.
        self.tabs = QTabWidget()
        self.tabs.setDocumentMode(False)
        self.tabs.setUsesScrollButtons(True)
        self.tabs.tabBar().setExpanding(True)
        self.tabs.tabBar().setElideMode(Qt.TextElideMode.ElideNone)
        root.addWidget(self.tabs, 1)

        self._build_scene_tab()
        self._build_asset_library(asset_library_docked)
        self._build_sections_tab()
        self._build_layers_tab()
        self._build_spawns_tab()

        if not asset_library_docked:
            self.tabs.setCurrentWidget(self.asset_library)

    @staticmethod
    def _make_placeholder_pixmap() -> QPixmap:
        pm = QPixmap(THUMB_W, THUMB_H)
        pm.fill(QColor(28, 31, 41))
        painter = QPainter(pm)
        painter.setRenderHint(QPainter.RenderHint.Antialiasing, True)
        painter.setPen(QPen(QColor(52, 59, 76), 1))
        painter.drawRect(1, 1, THUMB_W - 2, THUMB_H - 2)
        # Subtle isometric cube placeholder mark so unloaded cards never look blank/broken
        cx, cy = THUMB_W // 2, THUMB_H // 2
        painter.setPen(QPen(QColor(82, 94, 118), 1.4))
        painter.drawLine(cx, cy - 12, cx + 13, cy - 5)
        painter.drawLine(cx, cy - 12, cx - 13, cy - 5)
        painter.drawLine(cx - 13, cy - 5, cx, cy + 2)
        painter.drawLine(cx + 13, cy - 5, cx, cy + 2)
        painter.drawLine(cx - 13, cy - 5, cx - 13, cy + 9)
        painter.drawLine(cx + 13, cy - 5, cx + 13, cy + 9)
        painter.drawLine(cx, cy + 2, cx, cy + 16)
        painter.drawLine(cx - 13, cy + 9, cx, cy + 16)
        painter.drawLine(cx + 13, cy + 9, cx, cy + 16)
        painter.end()
        return pm

    # -----------------------------------------------------------------------
    # Tab Builders
    # -----------------------------------------------------------------------
    def _build_scene_tab(self) -> None:
        w = QWidget()
        self.scene_tab = w
        lay = QVBoxLayout(w)
        lay.setContentsMargins(4, 6, 4, 4)
        lay.setSpacing(5)

        self.scene_search = QLineEdit()
        self.scene_search.setPlaceholderText("Filter scene objects...")
        self.scene_search.textChanged.connect(self._refresh_scene_tree)
        lay.addWidget(self.scene_search)

        self.scene_tree = QTreeWidget()
        self.scene_tree.setHeaderLabels(["Item", "Info", "V", "F"])
        hdr = self.scene_tree.header()
        hdr.setStretchLastSection(False)
        hdr.setSectionResizeMode(0, QHeaderView.ResizeMode.Stretch)
        self.scene_tree.setColumnWidth(1, 62)
        self.scene_tree.setColumnWidth(2, 24)
        self.scene_tree.setColumnWidth(3, 24)
        self.scene_tree.setEditTriggers(QAbstractItemView.EditTrigger.EditKeyPressed)
        self.scene_tree.setContextMenuPolicy(Qt.ContextMenuPolicy.CustomContextMenu)
        self.scene_tree.customContextMenuRequested.connect(self._on_scene_tree_context_menu)
        self.scene_tree.itemClicked.connect(self._on_scene_tree_click)
        self.scene_tree.itemChanged.connect(self._on_scene_tree_item_changed)
        self.scene_tree.installEventFilter(self)
        lay.addWidget(self.scene_tree, 1)

        self.tabs.addTab(w, "Tree")

    def _build_asset_library(self, docked: bool) -> None:
        self.asset_library = w = QWidget()
        lay = QVBoxLayout(w)
        lay.setContentsMargins(4, 6, 4, 4)
        lay.setSpacing(5)

        self._asset_page = 0
        self.model_search = QLineEdit()
        self.model_search.setPlaceholderText("Search assets")
        self.model_search.setToolTip(
            'Search by words or a quoted phrase.\n'
            'tag:car-wreck filters by category or subtype.\n'
            'file:barrel matches archive or member name prefixes. Use * for a wildcard.\n'
            'mod: shows assets authored in this project. -mod: hides them.\n'
            'Prefix a word or filter with - to exclude matching assets.'
        )
        self.model_search.textChanged.connect(self._reset_asset_search)
        filter_row = QHBoxLayout()
        filter_row.setSpacing(4)
        if docked:
            filter_row.addWidget(self.model_search, 2)
        else:
            lay.addWidget(self.model_search)
        self.model_filter = QComboBox()
        self.model_filter.addItem("All models (0)", "all")
        self.model_filter.addItem("Cars & Wrecks (0)", "car-wreck")
        self.model_filter.addItem("Foliage", "foliage")
        self.model_filter.currentIndexChanged.connect(self._reset_asset_search)

        self.btn_cars_quick = QPushButton(" Cars")
        self.btn_cars_quick.setIcon(svg_icon("car", "#ff8a8a"))
        self.btn_cars_quick.setCheckable(True)
        self.btn_cars_quick.setToolTip("Show retail Cars & Wrecks (DATA/CAR/*.CAR)")
        self.btn_cars_quick.toggled.connect(self._on_cars_quick_toggled)

        self.btn_universal_lib = QPushButton("All Disc")
        self.btn_universal_lib.setCheckable(True)
        self.btn_universal_lib.setToolTip("Browse Universal Retail EOD Asset Library across all 72 .TRK/.CAR/.RES archives")
        self.btn_universal_lib.toggled.connect(self._on_universal_lib_toggled)

        filter_row.addWidget(self.model_filter, 1)
        filter_row.addWidget(self.btn_cars_quick)
        filter_row.addWidget(self.btn_universal_lib)
        lay.addLayout(filter_row)

        self.asset_search_error = QLabel()
        self.asset_search_error.setWordWrap(True)
        self.asset_search_error.hide()
        lay.addWidget(self.asset_search_error)

        self.chk_only_placed = QCheckBox("Only models the map places")
        self.chk_only_placed.setChecked(False)
        self.chk_only_placed.toggled.connect(self._reset_asset_search)
        self.chk_show_raw_submeshes = QCheckBox("Show Raw Sub-Meshes")
        self.chk_show_raw_submeshes.setChecked(False)
        self.chk_show_raw_submeshes.setToolTip(
            "Include internal sub-mesh fragments (shadow_*, branch_*, *_lod*, *_col*)"
        )
        self.chk_show_raw_submeshes.toggled.connect(self._on_raw_submeshes_toggled)
        option_row = QHBoxLayout() if docked else QVBoxLayout()
        option_row.setSpacing(6 if docked else 4)
        option_row.addWidget(self.chk_only_placed)
        option_row.addWidget(self.chk_show_raw_submeshes)
        if docked:
            option_row.addStretch()
        lay.addLayout(option_row)

        self.model_grid = ModelGridWidget()
        self.model_grid.modelPlaceRequested.connect(self.modelPlaceRequested.emit)
        self.model_grid.currentItemChanged.connect(self._on_model_item_changed)
        lay.addWidget(self.model_grid, 1)

        self.asset_pages = QWidget()
        page_row = QHBoxLayout(self.asset_pages)
        page_row.setContentsMargins(0, 0, 0, 0)
        self.prev_assets = QPushButton("Previous")
        self.next_assets = QPushButton("Next")
        self.asset_range = QLabel("Load a track to browse assets")
        self.asset_range.setAlignment(Qt.AlignmentFlag.AlignCenter)
        self.prev_assets.clicked.connect(lambda: self._rebuild_model_grid(page=self._asset_page - 1))
        self.next_assets.clicked.connect(lambda: self._rebuild_model_grid(page=self._asset_page + 1))
        page_row.addWidget(self.prev_assets)
        page_row.addWidget(self.asset_range, 1)
        page_row.addWidget(self.next_assets)
        self.asset_pages.setVisible(docked)
        self.prev_assets.hide()
        self.next_assets.hide()
        if not docked:
            lay.addWidget(self.asset_pages)

        act_row = QGridLayout()
        act_row.setSpacing(4)
        btn_ghost = QPushButton("Place Cursor")
        btn_ghost.setIcon(svg_icon("place"))
        btn_ghost.setToolTip("Click on terrain to place copies of the selected model (R rotates preview)")
        btn_ghost.clicked.connect(self._ghost_place_selected_model)

        self.btn_scatter = QPushButton("Scatter")
        self.btn_scatter.setIcon(svg_icon("scatter"))
        self.btn_scatter.setToolTip("Paint the selected asset across the terrain")
        self.btn_scatter.clicked.connect(self._scatter_selected_model)

        btn_rep = QPushButton("Replace")
        btn_rep.setIcon(svg_icon("replace"))
        btn_rep.setToolTip("Replace currently selected scene object with this model/car")
        btn_rep.clicked.connect(self._replace_with_selected_model)

        btn_place = QPushButton("Spawn Here")
        btn_place.setToolTip("Instantly spawn one copy in front of the camera")
        btn_place.clicked.connect(self._place_selected_model)

        columns = 4 if docked else 2
        self._asset_action_buttons = (btn_ghost, self.btn_scatter, btn_rep, btn_place)
        self.model_grid.itemSelectionChanged.connect(self._update_scatter_button)
        for index, button in enumerate(self._asset_action_buttons):
            act_row.addWidget(button, index // columns, index % columns)
            button.setEnabled(False)
        if docked:
            footer = QHBoxLayout()
            footer.addWidget(self.asset_pages, 1)
            footer.addLayout(act_row)
            lay.addLayout(footer)
        else:
            lay.addLayout(act_row)

        if not docked:
            self.tabs.addTab(w, "Models")

    def _build_sections_tab(self) -> None:
        w = QWidget()
        self.sections_tab = w
        lay = QVBoxLayout(w)
        lay.setContentsMargins(4, 6, 4, 4)
        lay.setSpacing(6)

        lbl_road = QLabel("ACTIVE RACING LINE (ILIN)")
        lbl_road.setProperty("sectionTitle", True)
        lay.addWidget(lbl_road)

        self.road_line_combo = QComboBox()
        self.road_line_combo.currentIndexChanged.connect(self._on_road_line_changed)
        lay.addWidget(self.road_line_combo)

        lbl_sec = QLabel("TRACK SECTIONS & COLLISION")
        lbl_sec.setProperty("sectionTitle", True)
        lay.addWidget(lbl_sec)

        self.sections_tree = QTreeWidget()
        self.sections_tree.setHeaderLabels(["Section", "Count"])
        self.sections_tree.setColumnWidth(0, 185)
        lay.addWidget(self.sections_tree, 1)

        self.tabs.addTab(w, "Track")

    def _build_spawns_tab(self) -> None:
        self.spawns_tab = QWidget()
        layout = QVBoxLayout(self.spawns_tab)
        self.spawn_tree = QTreeWidget()
        self.spawn_tree.setHeaderLabels(["Spawn point", "Source"])
        self.spawn_tree.setColumnWidth(0, 170)
        self.spawn_tree.currentItemChanged.connect(lambda item, _: self._on_scene_tree_click(item, 0) if item else None)
        layout.addWidget(self.spawn_tree)
        self.add_spawn = QPushButton("Add Battle respawn at view target")
        self.add_spawn.setEnabled(False)
        self.add_spawn.clicked.connect(self.addBattleSpawnRequested.emit)
        layout.addWidget(self.add_spawn)
        for label, signal in (("Place practice start with mouse", self.addPracticeStartRequested),
                              ("Use selected start for F5", self.defaultPracticeRequested),
                              ("Switch selected start between practice and Battle", self.swapSpawnRoleRequested),
                              ("Drive from selected start", self.practiceSelectedRequested)):
            button = QPushButton(label)
            button.clicked.connect(signal.emit)
            layout.addWidget(button)
        self.tabs.addTab(self.spawns_tab, "Spawns")

    def _refresh_spawns(self) -> None:
        previous = self.spawn_tree.currentItem()
        selected = previous.data(0, Qt.ItemDataRole.UserRole) if previous else None
        self.spawn_tree.blockSignals(True)
        self.spawn_tree.clear()
        battle = [m for m in self.world.markers if m.battle_spawn]
        guides = [m for m in self.world.markers if m.kind == "Start Grid" or m.marker_id.startswith("m_start_")]
        for title, markers in ((f"Battle respawns ({len(battle)})", battle),
                               ("Race grid guides", guides), ("Contest starts and arena endpoints", self.event_starts),
                               ("Practice starts", [m for m in self.world.markers if m.kind == "Practice start"])):
            group = QTreeWidgetItem(self.spawn_tree, [title])
            for m in markers:
                origin = "Preset" if m.marker_id in self.world.retail_battle_spawn_ids else "Custom"
                if m.marker_id.startswith("m_start_"):
                    origin = "ILIN guide"
                if m.kind == "Event reference":
                    origin = "Reference"
                row = QTreeWidgetItem(group, [m.name, "F5 start" if m.kind == "Practice start" and m.marker_id == self.world.default_practice_start else origin])
                row.setData(0, Qt.ItemDataRole.UserRole, ("marker", m.marker_id))
                row.setToolTip(0, m.note or "Select to frame and edit this point")
                if selected == ("marker", m.marker_id):
                    self.spawn_tree.setCurrentItem(row)
            group.setExpanded(True)
        self.spawn_tree.blockSignals(False)
        self.add_spawn.setEnabled(True)
        self.add_spawn.setToolTip("Place a custom Battle respawn.")

    def _build_layers_tab(self) -> None:
        w = QWidget()
        self.layers_tab = w
        lay = QVBoxLayout(w)
        lay.setContentsMargins(6, 8, 6, 6)
        lay.setSpacing(6)

        lbl = QLabel("VISIBILITY LAYERS")
        lbl.setProperty("sectionTitle", True)
        lay.addWidget(lbl)

        self.layer_checks: dict[str, QCheckBox] = {}
        layer_defs = [
            ("static", "Static World Geometry", True),
            ("car-wreck", "Cars & Wrecks (Placed)", True),
            ("dyno", "Dyno / Track Props", True),
            ("event-prop", "Event Props (c_*.va0)", True),
            ("billboard", "Billboards / Sprites", True),
            ("optional-terrain", "Optional Terrain", True),
            ("display-object", "Display Objects", True),
            ("roads", "Racing Lines (ILIN)", False),
            ("collision", "Collision (SCOL + SOBL)", False),
            ("markers", "Markers / Spawns / Cars", True),
        ]
        for key, label, default_on in layer_defs:
            cb = QCheckBox(label)
            cb.setChecked(default_on)
            cb.toggled.connect(lambda checked, k=key: self.layerToggled.emit(k, checked))
            lay.addWidget(cb)
            self.layer_checks[key] = cb

        lay.addStretch(1)
        self.tabs.addTab(w, "Layers")

    # -----------------------------------------------------------------------
    # Population & Refresh
    # -----------------------------------------------------------------------
    def set_available_tracks(self, track_paths: list[Path], current_path: Path | None = None) -> None:
        self.track_combo.blockSignals(True)
        self.track_combo.clear()
        sel_idx = 0
        for i, p in enumerate(track_paths):
            self.track_combo.addItem(f"{p.stem.upper()}  ({p.name})", str(p))
            if current_path and p.resolve() == current_path.resolve():
                sel_idx = i
        if track_paths:
            self.track_combo.setCurrentIndex(sel_idx)
        self.track_combo.blockSignals(False)

    def set_world(self, world: TrackWorld) -> None:
        self.model_grid.clear()
        self._asset_page = 0
        self.asset_range.setText("0 assets")
        self.asset_pages.setVisible(self._asset_library_docked)
        self.prev_assets.hide()
        self.next_assets.hide()
        self.world = world
        self.event_starts = event_start_references(world)
        self.thumb_cache.clear()
        self._cancel_thumb_worker()
        self.refresh_model_categories()

        # Populate road lines
        self.road_line_combo.blockSignals(True)
        self.road_line_combo.clear()
        for lname, g in world.all_road_graphs.items():
            self.road_line_combo.addItem(f"{lname}  ({len(g.nodes)} nodes)", lname)
        idx = self.road_line_combo.findData(world.road_graph.line_name)
        if idx >= 0:
            self.road_line_combo.setCurrentIndex(idx)
        self.road_line_combo.blockSignals(False)

        self.refresh_counts()
        self._rebuild_model_grid()
        self._refresh_sections_tree()

    def _on_raw_submeshes_toggled(self, _checked: bool) -> None:
        self.refresh_model_categories()
        self._reset_asset_search()

    def refresh_model_categories(self) -> None:
        """Rebuild model category dropdown (keeping current selection & pinning Cars & Wrecks)."""
        if self.world is None:
            return
        show_raw = hasattr(self, "chk_show_raw_submeshes") and self.chk_show_raw_submeshes.isChecked()
        prev_cat = self.model_filter.currentData() or "all"
        self.model_filter.blockSignals(True)
        self.model_filter.clear()
        cat_counts: dict[str, int] = {}
        total_visible = 0
        for m in self.world.models.values():
            if not show_raw and is_raw_submesh_model(m.name, m.key):
                continue
            total_visible += 1
            cat_counts[m.category] = cat_counts.get(m.category, 0) + 1
        car_cnt = cat_counts.get("car-wreck", 0)
        self.model_filter.addItem(f"All models ({total_visible})", "all")
        if car_cnt > 0:
            self.model_filter.addItem(f"Cars & Wrecks ({car_cnt})", "car-wreck")
            self.btn_cars_quick.setText(f" Cars ({car_cnt})")
        else:
            self.model_filter.addItem("Cars & Wrecks (loading...)", "car-wreck")
            self.btn_cars_quick.setText(" Cars (...)")
        self.model_filter.addItem("Foliage", "foliage")
        for cat, cnt in sorted(cat_counts.items()):
            if cat == "car-wreck" or cat.casefold() == "foliage":
                continue
            self.model_filter.addItem(f"{cat} ({cnt})", cat)
        idx = self.model_filter.findData(prev_cat)
        self.model_filter.setCurrentIndex(idx if idx >= 0 else 0)
        self.model_filter.blockSignals(False)

    def refresh_counts(self) -> None:
        if self.world is None:
            return
        active_objs = [o for o in self.world.objects if not o.deleted]
        mlist_cnt = sum(1 for m in self.world.mlist_info if m is not None)
        self.tabs.setTabToolTip(self.tabs.indexOf(self.scene_tab), f"Scene Tree ({len(active_objs)} instances)")
        if (models_tab := self.tabs.indexOf(self.asset_library)) >= 0:
            self.tabs.setTabToolTip(models_tab, f"Models ({len(self.world.models)})")
        self.tabs.setTabToolTip(self.tabs.indexOf(self.sections_tab), f"Racing Lines & Track Sections ({mlist_cnt})")
        self.tabs.setTabToolTip(self.tabs.indexOf(self.layers_tab), "Visibility Layers (9)")

        # Update layer checkbox counts
        by_cat: dict[str, int] = {}
        for o in active_objs:
            by_cat[o.category] = by_cat.get(o.category, 0) + 1
        labels = {
            "static": f"Static World Geometry ({by_cat.get('static', 0)})",
            "car-wreck": f"Cars & Wrecks ({by_cat.get('car-wreck', 0)})",
            "dyno": f"Dyno / Track Props ({by_cat.get('dyno', 0)})",
            "event-prop": f"Event Props ({by_cat.get('event-prop', 0)})",
            "billboard": f"Billboards / Sprites ({by_cat.get('billboard', 0)})",
            "optional-terrain": f"Optional Terrain ({by_cat.get('optional-terrain', 0)})",
            "display-object": f"Display Objects ({by_cat.get('display-object', 0)})",
            "roads": f"Racing Lines / ILIN ({len(self.world.road_graph.nodes)} nodes)",
            "collision": f"Collision ({self.world.collision.scol_count} tris, {self.world.collision.sobl_boxes} boxes)",
            "markers": f"Markers / Spawns / Cars ({len(self.world.markers)})",
        }
        for k, text in labels.items():
            if k in self.layer_checks:
                self.layer_checks[k].setText(text)
        self._refresh_scene_tree()
        self._refresh_spawns()

    def set_universal_catalog(self, entries: list[dict[str, Any]]) -> None:
        """Install pre-scanned Universal Retail Asset Library catalog entries (native C++ NativeKit)."""
        self._universal_catalog = list(entries)
        self._universal_by_key = {str(e["key"]): e for e in self._universal_catalog if e.get("key")}
        self.btn_universal_lib.setText(f"All Disc ({len(self._universal_catalog):,})" if self._universal_catalog else "All Disc")
        if self.btn_universal_lib.isChecked():
            self._rebuild_model_grid()

    def focus_asset_search(self) -> None:
        """Focus the shared asset search, selecting Models if it is a tab."""
        if self.tabs.indexOf(self.asset_library) >= 0:
            self.tabs.setCurrentWidget(self.asset_library)
        self.model_search.setFocus()
        self.model_search.selectAll()

    def begin_rename_selected_tree_item(self) -> bool:
        """Begin inline F2 rename on the active Scene Hierarchy object row."""
        item = self.scene_tree.currentItem()
        if item is None:
            return False
        data = item.data(0, Qt.ItemDataRole.UserRole)
        if not data or data[0] != "obj":
            return False
        self.tabs.setCurrentWidget(self.scene_tab)
        self.scene_tree.setFocus()
        self.scene_tree.editItem(item, 0)
        return True

    def _on_universal_lib_toggled(self, checked: bool) -> None:
        if checked and not self._universal_catalog:
            self.universalCatalogRequested.emit()
        self._reset_asset_search()

    def eventFilter(self, watched, event) -> bool:
        if watched is self.scene_tree and event.type() == QEvent.Type.KeyPress:
            if event.key() == Qt.Key.Key_F2:
                if self.begin_rename_selected_tree_item():
                    return True
        return super().eventFilter(watched, event)

    def _refresh_scene_tree(self) -> None:
        self._rebuilding_tree = True
        try:
            self.scene_tree.blockSignals(True)
            self.scene_tree.clear()
            if self.world is None:
                return
            q = self.scene_search.text().strip().lower()

            # Group placed objects by category
            groups: dict[str, list[WorldObject]] = {}
            for o in self.world.objects:
                if o.deleted:
                    continue
                if q and q not in o.name.lower() and q not in o.obj_id.lower() and q not in o.category.lower():
                    continue
                grp_name = "Placed by Editor" if o.source != "Retail" else o.category
                groups.setdefault(grp_name, []).append(o)

            for grp_name, objs in sorted(groups.items()):
                parent = QTreeWidgetItem([f"{grp_name}", f"{len(objs)}", "", ""])
                self.scene_tree.addTopLevelItem(parent)
                for o in objs[:250]:
                    v_txt = "👁" if o.visible else "·"
                    f_txt = "🔒" if getattr(o, "frozen", False) else ""
                    child = QTreeWidgetItem([o.name, f"{o.tri_count}t", v_txt, f_txt])
                    child.setFlags(child.flags() | Qt.ItemFlag.ItemIsEditable)
                    child.setTextAlignment(2, Qt.AlignmentFlag.AlignCenter)
                    child.setTextAlignment(3, Qt.AlignmentFlag.AlignCenter)
                    child.setData(0, Qt.ItemDataRole.UserRole, ("obj", o.obj_id))
                    child.setToolTip(2, "Click to toggle Visibility (H)")
                    child.setToolTip(3, "Click to toggle Freeze lock")
                    parent.addChild(child)
                if len(objs) > 250:
                    more = QTreeWidgetItem([f"... +{len(objs) - 250} more (use search)", "", "", ""])
                    parent.addChild(more)
                if grp_name in ("Placed by Editor", "dyno", "event-prop"):
                    parent.setExpanded(True)

            # Markers & Cars
            if self.world.markers:
                m_parent = QTreeWidgetItem(["Markers & Cars", str(len(self.world.markers)), "", ""])
                self.scene_tree.addTopLevelItem(m_parent)
                for m in self.world.markers:
                    if q and q not in m.name.lower() and q not in m.kind.lower():
                        continue
                    child = QTreeWidgetItem([m.name, m.kind, "", ""])
                    child.setData(0, Qt.ItemDataRole.UserRole, ("marker", m.marker_id))
                    m_parent.addChild(child)
                m_parent.setExpanded(True)
        finally:
            self.scene_tree.blockSignals(False)
            self._rebuilding_tree = False

    def _cancel_thumb_worker(self) -> None:
        if self._thumb_token is not None:
            self._thumb_token.cancel()
        self._thumb_gen += 1
        self._thumb_item_map.clear()

    def _reset_asset_search(self, *_change: Any) -> None:
        self._rebuild_model_grid(page=0)

    def _rebuild_model_grid(self, *, page: int | None = None) -> None:
        with get_profiler().zone("explorer.rebuild_grid", "ui"), ExitStack() as stack:
            if self.world is None:
                return
            try:
                terms = _asset_search_terms(self.model_search.text())
            except ValueError as exc:
                self.asset_search_error.setText(str(exc))
                self.asset_search_error.show()
                return
            matches_search = stack.enter_context(_asset_search_matcher(terms))
            self.asset_search_error.hide()
            current_key = self.current_model_key()
            selected_keys = set(self._selected_model_keys())
            self._cancel_thumb_worker()
            self.model_grid.clear()

            cat = self.model_filter.currentData() or "all"
            foliage = cat == "foliage"
            self.model_grid.setSelectionMode(
                QAbstractItemView.SelectionMode.ExtendedSelection if foliage
                else QAbstractItemView.SelectionMode.SingleSelection
            )
            self.btn_scatter.setToolTip(
                "Use the selected plants in one brush" if foliage
                else "Paint the selected asset across the terrain"
            )
            only_placed = self.chk_only_placed.isChecked()
            show_raw = self.chk_show_raw_submeshes.isChecked()

            self.btn_cars_quick.blockSignals(True)
            self.btn_cars_quick.setChecked(cat == "car-wreck")
            self.btn_cars_quick.blockSignals(False)

            matched: list[tuple[bool, Any]] = []
            seen_keys: set[str] = set()
            seen_hashes: set[str] = set()
            for m in self.world.models.values():
                seen_keys.add(m.key)
                if m.hash_hex:
                    seen_hashes.add(str(m.hash_hex))
                if not show_raw and is_raw_submesh_model(m.name, m.key):
                    continue
                if only_placed and not m.placed_by_map:
                    continue
                if cat == "foliage":
                    if not is_foliage_asset(m):
                        continue
                elif cat != "all" and m.category != cat:
                    continue
                if terms and not matches_search(
                    name=m.name, category=m.category, subtype=m.subtype,
                    files=_model_source_files(m.model_store), textures=m.textures,
                    project_asset=m.model_store.partition(":")[0] == "procedural",
                ):
                    continue
                matched.append((False, m))

            if self.btn_universal_lib.isChecked() and self._universal_catalog and not only_placed:
                for ce in self._universal_catalog:
                    k = str(ce.get("key", ""))
                    gh = str(ce.get("geometry_hash", ""))
                    if not k or k in seen_keys or (gh and gh in seen_hashes):
                        continue
                    ce_name = str(ce.get("name", ""))
                    if not show_raw and is_raw_submesh_model(ce_name, k):
                        continue
                    ce_cat = str(ce.get("category", "props"))
                    textures = ce.get("textures") or []
                    if cat == "foliage":
                        if not matches_foliage(ce_cat, textures, retail=True):
                            continue
                    elif cat != "all" and ce_cat != cat:
                        continue
                    subtype = ce.get("subtype")
                    if terms and not matches_search(
                        name=ce_name, category=ce_cat, subtype=subtype if isinstance(subtype, str) else "",
                        files=(str(ce.get("archive_rel", "")), str(ce.get("member", ""))),
                        textures=textures, project_asset=False,
                    ):
                        continue
                    matched.append((True, ce))

            # Put Cars & Wrecks first when viewing that category or searching
            if cat == "car-wreck":
                matched.sort(key=lambda pair: (pair[1]["name"] if pair[0] else pair[1].name).lower())

            to_render: list[tuple[str, WorldModel]] = []
            page_size = 400
            requested_page = self._asset_page if page is None else page
            self._asset_page = min(max(0, requested_page), max(0, (len(matched) - 1) // page_size))
            start = self._asset_page * page_size
            end = min(start + page_size, len(matched))
            self.asset_range.setText(f"{start + 1}–{end} of {len(matched)}" if matched else "0 assets")
            self.prev_assets.setEnabled(start > 0)
            self.next_assets.setEnabled(end < len(matched))
            has_pages = len(matched) > page_size
            self.prev_assets.setVisible(has_pages)
            self.next_assets.setVisible(has_pages)
            self.asset_pages.setVisible(self._asset_library_docked or has_pages)
            selected_item = None
            for is_univ, entry in matched[start:end]:
                if not is_univ:
                    m = entry
                    label = f"{m.name}\n{m.tri_count} tris"
                    item = QListWidgetItem(self._placeholder_icon, label)
                    item.setData(Qt.ItemDataRole.UserRole, m.key)
                    item.setToolTip(
                        f"{m.name}\nStore: {m.model_store}\nCategory: {m.category} ({m.subtype})\n"
                        f"Triangles: {m.tri_count} | Textures: {len(m.textures)}\n"
                        f"Hash: {m.hash_hex}"
                    )
                    cached = self.thumb_cache._cache.get(m.key)
                    if cached is not None:
                        item.setIcon(QIcon(cached))
                    else:
                        self._thumb_item_map[m.key] = item
                        to_render.append((m.key, m))
                else:
                    ukey = str(entry["key"])
                    uname = str(entry.get("name", ukey))
                    tri_cnt = int(entry.get("tri_count", 0))
                    akind = str(entry.get("archive_kind", "TRK"))
                    ucat = str(entry.get("category", "props"))
                    label = f"{uname}\n{tri_cnt}t · {akind}"
                    item = QListWidgetItem(self._placeholder_icon, label)
                    item.setData(Qt.ItemDataRole.UserRole, ukey)
                    item.setToolTip(
                        f"{uname}\nUniversal Disc: {entry.get('archive_rel', '')}\n"
                        f"Member: {entry.get('member', '')} @ 0x{int(entry.get('model_offset', 0)):x}\n"
                        f"Category: {ucat} | Triangles: {tri_cnt}"
                    )
                    cached = self.thumb_cache._cache.get(ukey)
                    if cached is not None:
                        item.setIcon(QIcon(cached))
                self.model_grid.addItem(item)
                key = item.data(Qt.ItemDataRole.UserRole)
                if current_key and key == current_key:
                    selected_item = item
                if foliage and key in selected_keys:
                    item.setSelected(True)

            if selected_item is not None:
                if foliage:
                    self.model_grid.setCurrentItem(selected_item, QItemSelectionModel.SelectionFlag.NoUpdate)
                else:
                    self.model_grid.setCurrentItem(selected_item)
            self._update_scatter_button()

            # Render thumbnails off the UI thread on QThreadPool (prioritize visible viewport items first!)
            if to_render:
                self._start_thumb_worker(to_render)

    def _start_thumb_worker(self, to_render: list[tuple[str, WorldModel]]) -> None:
        if self.world is None or not to_render:
            return
        # Prioritize currently visible grid rows so the user never stares at blank placeholders
        vp_rect = self.model_grid.viewport().rect()
        visible_first: list[tuple[str, WorldModel]] = []
        deferred: list[tuple[str, WorldModel]] = []
        for mkey, m in to_render:
            item = self._thumb_item_map.get(mkey)
            if item is not None and vp_rect.intersects(self.model_grid.visualItemRect(item)):
                visible_first.append((mkey, m))
            else:
                deferred.append((mkey, m))
        ordered = visible_first + deferred
        token = CancelToken(self._thumb_gen)
        self._thumb_token = token
        worker = ThumbnailBatchWorker(
            ordered,
            dict(self.world.textures),
            render_model_thumbnail_qimage,
            token,
        )
        worker.signals.thumbnailReady.connect(self._on_worker_thumb_ready)
        start_worker(worker, priority=-5)

    def resume_thumbnails(self) -> None:
        """Restart thumbnail rendering for any remaining unrendered cards (e.g. after PIE stops)."""
        if self.world is None or not self._thumb_item_map:
            return
        remaining: list[tuple[str, WorldModel]] = []
        for mkey in list(self._thumb_item_map.keys()):
            if mkey in self.thumb_cache._cache:
                item = self._thumb_item_map.pop(mkey, None)
                if item is not None:
                    try:
                        item.setIcon(QIcon(self.thumb_cache._cache[mkey]))
                    except RuntimeError:
                        pass
                continue
            m = self.world.models.get(mkey)
            if m is not None:
                remaining.append((mkey, m))
        if remaining:
            self._thumb_gen += 1
            self._start_thumb_worker(remaining)

    def _on_worker_thumb_ready(self, gen: int, mkey: str, qimg: Any) -> None:
        with get_profiler().zone("explorer.thumb_apply", "ui"):
            if gen != self._thumb_gen:
                return
            pm = QPixmap.fromImage(qimg)
            self.thumb_cache._cache[mkey] = pm
            item = self._thumb_item_map.pop(mkey, None)
            if item is not None:
                try:
                    item.setIcon(QIcon(pm))
                except RuntimeError:
                    pass

    def _refresh_sections_tree(self) -> None:
        self.sections_tree.clear()
        if self.world is None:
            return
        for idx, minfo in enumerate(self.world.mlist_info):
            if not minfo:
                continue
            top = QTreeWidgetItem([f"mlist_{idx} @ 0x{minfo['offset']:x}", f"{minfo['batches']['count']} batches"])
            top.addChild(QTreeWidgetItem(["Textures", str(minfo["textures"]["count"])]))
            top.addChild(QTreeWidgetItem(["Cull Spheres", str(minfo["spheres"]["count"])]))
            top.addChild(QTreeWidgetItem(["Table 1C", str(minfo["table1c"]["count"])]))
            top.addChild(QTreeWidgetItem(["Table 24", str(minfo["table24"]["count"])]))
            self.sections_tree.addTopLevelItem(top)
            top.setExpanded(True)

        # GRAF leaf breakdown
        leaf_top = QTreeWidgetItem(["GRAF Leaf Breakdown", str(self.world.graf_summary.get("leaves", 0))])
        for k, v in self.world.graf_summary.get("leaf_kinds", {}).items():
            leaf_top.addChild(QTreeWidgetItem([k, str(v)]))
        self.sections_tree.addTopLevelItem(leaf_top)
        leaf_top.setExpanded(True)

        # Collision summary
        col_top = QTreeWidgetItem(["Collision Summary", ""])
        col_top.addChild(QTreeWidgetItem(["SCOL Terrain Tris", str(self.world.collision.scol_count)]))
        col_top.addChild(QTreeWidgetItem(["SOBL Boxes", str(self.world.collision.sobl_boxes)]))
        col_top.addChild(QTreeWidgetItem(["SOBL Tubes", str(self.world.collision.sobl_tubes)]))
        self.sections_tree.addTopLevelItem(col_top)
        col_top.setExpanded(True)

    # -----------------------------------------------------------------------
    # Handlers
    # -----------------------------------------------------------------------
    def _on_track_combo(self, _index: int) -> None:
        path = self.track_combo.currentData()
        if path:
            self.trackSelected.emit(str(path))

    def _on_road_line_changed(self, _index: int) -> None:
        lname = self.road_line_combo.currentData()
        if lname:
            self.roadLineSelected.emit(str(lname))

    def _on_scene_tree_click(self, item: QTreeWidgetItem, col: int) -> None:
        data = item.data(0, Qt.ItemDataRole.UserRole)
        if not data:
            return
        kind, ident = data
        if kind == "obj":
            if col == 2 and self.world is not None:
                obj = self.world.object_by_id(ident)
                if obj is not None:
                    new_vis = not obj.visible
                    obj.visible = new_vis
                    self.scene_tree.blockSignals(True)
                    item.setText(2, "👁" if new_vis else "·")
                    self.scene_tree.blockSignals(False)
                    self.objectVisibilityToggled.emit(ident, new_vis)
                return
            if col == 3 and self.world is not None:
                obj = self.world.object_by_id(ident)
                if obj is not None:
                    new_frz = not getattr(obj, "frozen", False)
                    obj.frozen = new_frz
                    self.scene_tree.blockSignals(True)
                    item.setText(3, "🔒" if new_frz else "")
                    self.scene_tree.blockSignals(False)
                    self.objectFrozenToggled.emit(ident, new_frz)
                return
            self.objectPicked.emit(ident)
        elif kind == "marker":
            self.markerPicked.emit(ident)

    def _on_scene_tree_item_changed(self, item: QTreeWidgetItem, col: int) -> None:
        if self._rebuilding_tree or col != 0 or self.world is None:
            return
        data = item.data(0, Qt.ItemDataRole.UserRole)
        if not data or data[0] != "obj":
            return
        ident = str(data[1])
        new_name = item.text(0).strip()
        obj = self.world.object_by_id(ident)
        if obj is None or not new_name or new_name == obj.name:
            if obj is not None and not new_name:
                self.scene_tree.blockSignals(True)
                item.setText(0, obj.name)
                self.scene_tree.blockSignals(False)
            return
        self.objectRenamed.emit(ident, new_name)

    def _on_scene_tree_context_menu(self, pos) -> None:
        item = self.scene_tree.itemAt(pos)
        if item is None:
            return
        data = item.data(0, Qt.ItemDataRole.UserRole)
        if not data or data[0] != "obj" or self.world is None:
            return
        ident = str(data[1])
        obj = self.world.object_by_id(ident)
        if obj is None:
            return
        menu = QMenu(self)
        vis_lbl = "Hide (H)" if obj.visible else "Show (H)"
        frz_lbl = "Unfreeze" if getattr(obj, "frozen", False) else "Freeze"
        menu.addAction(vis_lbl, lambda: self.sceneContextActionRequested.emit(ident, "toggle_vis"))
        menu.addAction(frz_lbl, lambda: self.sceneContextActionRequested.emit(ident, "toggle_freeze"))
        menu.addSeparator()
        menu.addAction("Move Pivot to Origin", lambda: self.sceneContextActionRequested.emit(ident, "pivot_origin"))
        menu.addAction("Adjust to Ground (G)", lambda: self.sceneContextActionRequested.emit(ident, "ground"))
        menu.addAction("Rename (F2)", lambda: self.begin_rename_selected_tree_item())
        menu.addSeparator()
        menu.addAction("Duplicate (Ctrl+D)", lambda: self.sceneContextActionRequested.emit(ident, "duplicate"))
        menu.addAction("Delete (Del)", lambda: self.sceneContextActionRequested.emit(ident, "delete"))
        menu.exec(self.scene_tree.viewport().mapToGlobal(pos))

    def _on_cars_quick_toggled(self, checked: bool) -> None:
        want = "car-wreck" if checked else "all"
        if checked and self.world is not None:
            has_cars = any(m.category == "car-wreck" for m in self.world.models.values())
            if not has_cars:
                self.carsRequested.emit()
        idx = self.model_filter.findData(want)
        if idx >= 0:
            self.model_filter.setCurrentIndex(idx)

    def _on_model_item_changed(self, current: QListWidgetItem | None, _prev: QListWidgetItem | None) -> None:
        model_key = current.data(Qt.ItemDataRole.UserRole) if current is not None else None
        for button in self._asset_action_buttons:
            button.setEnabled(bool(model_key))
        self._update_scatter_button()
        if model_key:
            self.modelSelected.emit(str(model_key))

    def _selected_model_keys(self) -> list[str]:
        return [str(key) for item in self.model_grid.selectedItems()
                if (key := item.data(Qt.ItemDataRole.UserRole))]

    def _update_scatter_button(self) -> None:
        if self.model_filter.currentData() == "foliage":
            self.btn_scatter.setEnabled(bool(self._selected_model_keys()))
        else:
            self.btn_scatter.setEnabled(bool(self.current_model_key()))

    def current_model_key(self) -> str | None:
        item = self.model_grid.currentItem()
        if item is not None:
            mkey = item.data(Qt.ItemDataRole.UserRole)
            if mkey:
                return str(mkey)
        return None

    def _place_selected_model(self) -> None:
        mkey = self.current_model_key()
        if mkey:
            self.modelPlaceRequested.emit(mkey)

    def _ghost_place_selected_model(self) -> None:
        mkey = self.current_model_key()
        if mkey:
            self.ghostPlaceRequested.emit(mkey)

    def _scatter_selected_model(self) -> None:
        if self.model_filter.currentData() == "foliage":
            keys = self._selected_model_keys()
            if keys:
                self.foliageScatterRequested.emit(keys)
            return
        mkey = self.current_model_key()
        if mkey:
            self.scatterModeRequested.emit(mkey)

    def _replace_with_selected_model(self) -> None:
        mkey = self.current_model_key()
        if mkey:
            self.replaceSelectedRequested.emit(mkey)
