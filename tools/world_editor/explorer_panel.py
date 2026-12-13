"""Left Explorer Panel for EOD World Editor.

Contains:
  - Track selector QComboBox (all retail .TRK files in DATA/TRACKS)
  - Icon tabs: Scene Tree, Models, Sections/Mlists, Layers (with live counts)
  - Models tab: Search box, 'All models (N)' category filter, 'Only models the map places'
    checkbox, and 2-column visual 3D thumbnail QListWidget with drag-and-drop & double-click placement.
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Any

from perf_profiler import get_profiler

from PySide6.QtCore import QByteArray, QEvent, QMimeData, QSize, Qt, QTimer, Signal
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
    """2-column IconMode thumbnail grid supporting drag-and-drop onto the 3D viewport."""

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
    replaceSelectedRequested = Signal(str)  # model_key -> Replace Selection With this model
    layerToggled = Signal(str, bool)     # layer_key, visible
    carsRequested = Signal()             # user clicked Cars filter before car library loaded
    universalCatalogRequested = Signal() # user clicked All Disc library toggle
    objectVisibilityToggled = Signal(str, bool)  # obj_id, visible
    objectFrozenToggled = Signal(str, bool)      # obj_id, frozen
    objectRenamed = Signal(str, str)             # obj_id, new_name
    sceneContextActionRequested = Signal(str, str)  # obj_id, action

    def __init__(self, parent: QWidget | None = None):
        super().__init__(parent)
        self.setMinimumWidth(275)
        self.setMaximumWidth(420)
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

        # Icon tabs: Scene Tree, Models, Sections/Mlists, Layers
        self.tabs = QTabWidget()
        self.tabs.setDocumentMode(False)
        self.tabs.setUsesScrollButtons(True)
        self.tabs.tabBar().setExpanding(True)
        self.tabs.tabBar().setElideMode(Qt.TextElideMode.ElideNone)
        root.addWidget(self.tabs, 1)

        # Tab 0: Scene Tree
        self._build_scene_tab()
        # Tab 1: Models (2-column visual thumbnail grid)
        self._build_models_tab()
        # Tab 2: Sections / Mlists
        self._build_sections_tab()
        # Tab 3: Layers
        self._build_layers_tab()
        self._build_spawns_tab()

        # Default to Models tab (matches clean-room workflow with 2-col preview grid!)
        self.tabs.setCurrentIndex(1)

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

    def _build_models_tab(self) -> None:
        w = QWidget()
        lay = QVBoxLayout(w)
        lay.setContentsMargins(4, 6, 4, 4)
        lay.setSpacing(5)

        self._asset_page = 0
        self.model_search = QLineEdit()
        self.model_search.setPlaceholderText("Search assets")
        self.model_search.setToolTip("Search models, cars, wrecks and textures")
        self.model_search.textChanged.connect(self._rebuild_model_grid)
        lay.addWidget(self.model_search)

        filter_row = QHBoxLayout()
        filter_row.setSpacing(4)
        self.model_filter = QComboBox()
        self.model_filter.addItem("All models (0)", "all")
        self.model_filter.addItem("Cars & Wrecks (0)", "car-wreck")
        self.model_filter.currentIndexChanged.connect(self._rebuild_model_grid)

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

        self.chk_only_placed = QCheckBox("Only models the map places")
        self.chk_only_placed.setChecked(False)
        self.chk_only_placed.toggled.connect(self._rebuild_model_grid)
        lay.addWidget(self.chk_only_placed)

        self.chk_show_raw_submeshes = QCheckBox("Show Raw Sub-Meshes")
        self.chk_show_raw_submeshes.setChecked(False)
        self.chk_show_raw_submeshes.setToolTip(
            "Include internal sub-mesh fragments (shadow_*, branch_*, *_lod*, *_col*)"
        )
        self.chk_show_raw_submeshes.toggled.connect(self._on_raw_submeshes_toggled)
        lay.addWidget(self.chk_show_raw_submeshes, 0, Qt.AlignmentFlag.AlignLeft)

        self.model_grid = ModelGridWidget()
        self.model_grid.modelPlaceRequested.connect(self.modelPlaceRequested.emit)
        self.model_grid.currentItemChanged.connect(self._on_model_item_changed)
        lay.addWidget(self.model_grid, 1)

        self.asset_pages = QWidget()
        page_row = QHBoxLayout(self.asset_pages)
        page_row.setContentsMargins(0, 0, 0, 0)
        self.prev_assets = QPushButton("Previous")
        self.next_assets = QPushButton("Next")
        self.asset_range = QLabel()
        self.asset_range.setAlignment(Qt.AlignmentFlag.AlignCenter)
        self.prev_assets.clicked.connect(lambda: self._rebuild_model_grid(page=self._asset_page - 1))
        self.next_assets.clicked.connect(lambda: self._rebuild_model_grid(page=self._asset_page + 1))
        page_row.addWidget(self.prev_assets)
        page_row.addWidget(self.asset_range, 1)
        page_row.addWidget(self.next_assets)
        self.asset_pages.hide()
        lay.addWidget(self.asset_pages)

        act_row = QGridLayout()
        act_row.setSpacing(4)
        btn_ghost = QPushButton("Place Cursor")
        btn_ghost.setIcon(svg_icon("place"))
        btn_ghost.setToolTip("Click on terrain to place copies of the selected model (R rotates preview)")
        btn_ghost.clicked.connect(self._ghost_place_selected_model)

        btn_scat = QPushButton("Scatter")
        btn_scat.setIcon(svg_icon("scatter"))
        btn_scat.setToolTip("Paint / Scatter selected model or wrecked car across terrain")
        btn_scat.clicked.connect(self._scatter_selected_model)

        btn_rep = QPushButton("Replace")
        btn_rep.setIcon(svg_icon("replace"))
        btn_rep.setToolTip("Replace currently selected scene object with this model/car")
        btn_rep.clicked.connect(self._replace_with_selected_model)

        btn_place = QPushButton("Spawn Here")
        btn_place.setToolTip("Instantly spawn one copy in front of the camera")
        btn_place.clicked.connect(self._place_selected_model)

        act_row.addWidget(btn_ghost, 0, 0)
        act_row.addWidget(btn_scat, 0, 1)
        act_row.addWidget(btn_rep, 1, 0)
        act_row.addWidget(btn_place, 1, 1)
        lay.addLayout(act_row)

        self.tabs.addTab(w, "Models")

    def _build_sections_tab(self) -> None:
        w = QWidget()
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
        self._rebuild_model_grid()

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
        for cat, cnt in sorted(cat_counts.items()):
            if cat == "car-wreck":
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
        self.tabs.setTabText(0, "Tree")
        self.tabs.setTabToolTip(0, f"Scene Tree ({len(active_objs)} instances)")
        self.tabs.setTabText(1, "Models")
        self.tabs.setTabToolTip(1, f"Models ({len(self.world.models)})")
        self.tabs.setTabText(2, "Track")
        self.tabs.setTabToolTip(2, f"Racing Lines & Track Sections ({mlist_cnt})")
        self.tabs.setTabText(3, "Layers")
        self.tabs.setTabToolTip(3, "Visibility Layers (9)")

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
        """Switch to Models tab and focus the search input (WF2 Ctrl+F)."""
        self.tabs.setCurrentIndex(1)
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
        self.tabs.setCurrentIndex(0)
        self.scene_tree.setFocus()
        self.scene_tree.editItem(item, 0)
        return True

    def _on_universal_lib_toggled(self, checked: bool) -> None:
        if checked and not self._universal_catalog:
            self.universalCatalogRequested.emit()
        self._rebuild_model_grid()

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

    def _rebuild_model_grid(self, *_filter_change, page: int = 0) -> None:
        with get_profiler().zone("explorer.rebuild_grid", "ui"):
            self._cancel_thumb_worker()
            self.model_grid.clear()
            if self.world is None:
                return

            q = self.model_search.text().strip().lower()
            cat = self.model_filter.currentData() or "all"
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
                if cat != "all" and m.category != cat:
                    continue
                if q:
                    hay = f"{m.name} {m.category} {m.subtype} {' '.join(m.textures)}".lower()
                    if q not in hay:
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
                    if cat != "all" and ce_cat != cat:
                        continue
                    if q:
                        tex_s = " ".join(ce.get("textures") or ())
                        hay = f"{ce_name} {ce_cat} {ce.get('archive_rel', '')} {ce.get('member', '')} {tex_s}".lower()
                        if q not in hay:
                            continue
                    matched.append((True, ce))

            # Put Cars & Wrecks first when viewing that category or searching
            if cat == "car-wreck":
                matched.sort(key=lambda pair: (pair[1]["name"] if pair[0] else pair[1].name).lower())

            to_render: list[tuple[str, WorldModel]] = []
            page_size = 400
            self._asset_page = min(max(0, page), max(0, (len(matched) - 1) // page_size))
            start = self._asset_page * page_size
            end = min(start + page_size, len(matched))
            self.asset_range.setText(f"{start + 1}–{end} of {len(matched)}" if matched else "0 assets")
            self.prev_assets.setEnabled(start > 0)
            self.next_assets.setEnabled(end < len(matched))
            self.asset_pages.setVisible(len(matched) > page_size)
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
        obj.name = new_name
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
        if current is not None:
            mkey = current.data(Qt.ItemDataRole.UserRole)
            if mkey:
                self.modelSelected.emit(str(mkey))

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
        mkey = self.current_model_key()
        if mkey:
            self.scatterModeRequested.emit(mkey)

    def _replace_with_selected_model(self) -> None:
        mkey = self.current_model_key()
        if mkey:
            self.replaceSelectedRequested.emit(mkey)
