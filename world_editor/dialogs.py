"""Modal Dialogs for EOD World Editor:
  1. ReplaceModelDialog — Twinmotion/UE-style 'Replace Selection With...' picker (including Cars & Wrecks)
  2. CustomRaceDialog   — Custom Race & AI Pathfinding (ILIN) Editor feeding PIE & Mod Export
"""

from __future__ import annotations

from PySide6.QtCore import QSize, Qt
from PySide6.QtGui import QIcon
from PySide6.QtWidgets import (
    QCheckBox,
    QComboBox,
    QFileDialog,
    QRadioButton,
    QScrollArea,
    QDialog,
    QDialogButtonBox,
    QDoubleSpinBox,
    QFormLayout,
    QHBoxLayout,
    QLabel,
    QLineEdit,
    QListView,
    QListWidget,
    QListWidgetItem,
    QPushButton,
    QSpinBox,
    QVBoxLayout,
    QWidget,
)

from theme import TEXT_MUTED, TEXT_PRIMARY, TEXT_SECONDARY, enable_windows_dark_titlebar, svg_icon
from thumbnails import THUMB_H, THUMB_W, ThumbnailCache
from world_loader import CustomRaceConfig, TrackWorld


class ReplaceModelDialog(QDialog):
    """Searchable visual 3D thumbnail picker to replace selected prop with any model or car/wreck."""

    def __init__(
        self,
        world: TrackWorld,
        thumb_cache: ThumbnailCache,
        current_name: str = "",
        default_category: str = "car-wreck",
        parent: QWidget | None = None,
    ):
        super().__init__(parent)
        self.world = world
        self.thumb_cache = thumb_cache
        self.selected_model_key: str | None = None

        self.setWindowTitle(f"Replace Selection With... ({current_name})")
        self.resize(720, 560)
        enable_windows_dark_titlebar(self)

        root = QVBoxLayout(self)
        root.setContentsMargins(12, 12, 12, 12)
        root.setSpacing(8)

        hdr = QLabel(f"Swap <b>{current_name or 'selected object'}</b> with any track model or retail Car / Wreck:")
        hdr.setStyleSheet(f"color: {TEXT_PRIMARY}; font-size: 9.5pt;")
        root.addWidget(hdr)

        bar = QHBoxLayout()
        bar.setSpacing(8)
        self.search_ed = QLineEdit()
        self.search_ed.setPlaceholderText("Search cars, wrecks, barrels, buildings, textures...")
        self.search_ed.textChanged.connect(self._populate)

        self.cat_combo = QComboBox()
        self.cat_combo.setMinimumWidth(190)
        cat_counts: dict[str, int] = {}
        for m in world.models.values():
            cat_counts[m.category] = cat_counts.get(m.category, 0) + 1
        self.cat_combo.addItem(f"All models ({len(world.models)})", "all")
        if "car-wreck" in cat_counts:
            self.cat_combo.addItem(f"Cars & Wrecks ({cat_counts['car-wreck']})", "car-wreck")
        for cat, cnt in sorted(cat_counts.items()):
            if cat == "car-wreck":
                continue
            self.cat_combo.addItem(f"{cat} ({cnt})", cat)
        idx = self.cat_combo.findData(default_category)
        if idx >= 0:
            self.cat_combo.setCurrentIndex(idx)
        self.cat_combo.currentIndexChanged.connect(self._populate)

        bar.addWidget(self.search_ed, 1)
        bar.addWidget(self.cat_combo)
        root.addLayout(bar)

        self.grid = QListWidget()
        self.grid.setViewMode(QListView.ViewMode.IconMode)
        self.grid.setResizeMode(QListView.ResizeMode.Adjust)
        self.grid.setMovement(QListView.Movement.Static)
        self.grid.setWrapping(True)
        self.grid.setSpacing(6)
        self.grid.setIconSize(QSize(THUMB_W, THUMB_H))
        self.grid.setGridSize(QSize(THUMB_W + 20, THUMB_H + 34))
        self.grid.setUniformItemSizes(True)
        self.grid.setWordWrap(True)
        self.grid.itemDoubleClicked.connect(self._accept_selected)
        root.addWidget(self.grid, 1)

        btns = QDialogButtonBox(QDialogButtonBox.StandardButton.Ok | QDialogButtonBox.StandardButton.Cancel)
        btns.button(QDialogButtonBox.StandardButton.Ok).setText("Replace Selection")
        btns.button(QDialogButtonBox.StandardButton.Ok).setProperty("primary", True)
        btns.accepted.connect(self._accept_selected)
        btns.rejected.connect(self.reject)
        root.addWidget(btns)

        self._populate()

    def _populate(self) -> None:
        self.grid.clear()
        q = self.search_ed.text().strip().lower()
        cat = self.cat_combo.currentData() or "all"
        matched = []
        for m in self.world.models.values():
            if cat != "all" and m.category != cat:
                continue
            if q:
                hay = f"{m.name} {m.category} {m.subtype} {' '.join(m.textures)}".lower()
                if q not in hay:
                    continue
            matched.append(m)
        matched.sort(key=lambda m: (0 if m.category == "car-wreck" else 1, m.name.lower()))
        for m in matched[:220]:
            pm = self.thumb_cache.get(m, self.world.textures)
            item = QListWidgetItem(QIcon(pm), f"{m.name}\n{m.tri_count} tris")
            item.setData(Qt.ItemDataRole.UserRole, m.key)
            item.setToolTip(f"{m.name}\n{m.model_store}\n{m.tri_count} triangles")
            self.grid.addItem(item)
        if self.grid.count() > 0:
            self.grid.setCurrentRow(0)

    def _accept_selected(self) -> None:
        item = self.grid.currentItem()
        if item is not None:
            self.selected_model_key = str(item.data(Qt.ItemDataRole.UserRole))
            self.accept()


class CustomRaceDialog(QDialog):
    """Custom Race & AI Pathfinding (ILIN) Editor feeding directly into PIE & Mod Export."""

    EVENT_PRESETS = [
        "No-Rules Race",
        "Demolition Derby",
        "Figure-8 Jump",
        "Battle (8 AI)",
        "Flag Rush",
        "Trailer Race",
        "Suicide Race",
        "Gauntlet",
        "Whiparound",
    ]

    FREE_ROAM_PLACES = ["home", "dealer", "garage", "malt shop", "pete's", "tj's", "junkyard", "arena"]

    def __init__(self, world: TrackWorld, parent: QWidget | None = None):
        super().__init__(parent)
        self.world = world
        self.launch_pie_after = False
        self.setWindowTitle(f"Custom Race & AI Pathfinding (ILIN) — {world.display_name}")
        self.resize(480, 440)
        enable_windows_dark_titlebar(self)

        root = QVBoxLayout(self)
        root.setContentsMargins(14, 14, 14, 14)
        root.setSpacing(10)

        hdr = QLabel(
            f"<b>{world.display_name} ({world.track_name})</b> — Configure race rules, vehicle, "
            f"linked AI racing line (ILIN), and Play-In-Editor (PIE) launch parameters."
        )
        hdr.setWordWrap(True)
        hdr.setStyleSheet(f"color: {TEXT_SECONDARY}; font-size: 8.5pt;")
        root.addWidget(hdr)

        form = QFormLayout()
        form.setSpacing(8)
        cfg = world.custom_race

        self.ed_name = QLineEdit(cfg.event_name)
        form.addRow("Event Name:", self.ed_name)

        self.cmb_event = QComboBox()
        self.cmb_event.setEditable(True)
        seen: set[str] = set()
        for ev in list(world.available_events) + self.EVENT_PRESETS:
            if ev not in seen:
                self.cmb_event.addItem(ev)
                seen.add(ev)
        self.cmb_event.setCurrentText(cfg.event_type)
        form.addRow("Event Type / Contest:", self.cmb_event)

        self.cmb_car = QComboBox()
        car_names = sorted(
            {
                m.name.split("(")[0].strip()
                for m in world.models.values()
                if m.category == "car-wreck" and not m.name.lower().startswith("trailer")
            }
        )
        if not car_names:
            car_names = ["Algar", "Bulldog", "Bus", "Copcar", "Coyote", "Gladia", "Hunter", "Taxi", "Venom"]
        for cn in car_names:
            self.cmb_car.addItem(cn)
        idx_c = self.cmb_car.findText(cfg.player_car, Qt.MatchFlag.MatchFixedString)
        if idx_c >= 0:
            self.cmb_car.setCurrentIndex(idx_c)
        form.addRow("Player Vehicle:", self.cmb_car)

        self.spn_laps = QSpinBox()
        self.spn_laps.setRange(1, 50)
        self.spn_laps.setValue(cfg.laps)
        form.addRow("Laps:", self.spn_laps)

        self.spn_ai = QSpinBox()
        self.spn_ai.setRange(0, 15)
        self.spn_ai.setValue(cfg.ai_count)
        form.addRow("AI Opponents:", self.spn_ai)

        self.spn_speed = QDoubleSpinBox()
        self.spn_speed.setRange(0.4, 2.5)
        self.spn_speed.setSingleStep(0.05)
        self.spn_speed.setDecimals(2)
        self.spn_speed.setSuffix(" x")
        self.spn_speed.setValue(cfg.ai_speed_scale)
        form.addRow("AI Speed Scale:", self.spn_speed)

        self.cmb_ilin = QComboBox()
        for lname, g in world.all_road_graphs.items():
            self.cmb_ilin.addItem(f"{lname} ({len(g.nodes)} nodes)", lname)
        idx_l = self.cmb_ilin.findData(cfg.ilin_line)
        if idx_l >= 0:
            self.cmb_ilin.setCurrentIndex(idx_l)
        form.addRow("Linked ILIN AI Line:", self.cmb_ilin)

        self.cmb_place = QComboBox()
        for pl in self.FREE_ROAM_PLACES:
            self.cmb_place.addItem(pl)
        idx_p = self.cmb_place.findText(cfg.free_roam_place)
        if idx_p >= 0:
            self.cmb_place.setCurrentIndex(idx_p)
        form.addRow("Career Free-Roam Place:", self.cmb_place)

        grid_cnt = sum(1 for m in world.markers if m.kind in ("Spawn", "Start Grid", "Car"))
        lbl_grid = QLabel(f"{grid_cnt} Start Grid / Spawn / Car markers placed on track")
        lbl_grid.setStyleSheet(f"color: {TEXT_MUTED}; font-size: 8.5pt;")
        form.addRow("Start Grid Markers:", lbl_grid)

        root.addLayout(form)
        root.addStretch(1)

        btn_row = QHBoxLayout()
        btn_play = QPushButton(" Save && Play Event (PIE)")
        btn_play.setIcon(svg_icon("launch", "#2ecc71"))
        btn_play.setProperty("primary", True)
        btn_play.clicked.connect(self._save_and_play)

        btn_save = QPushButton("Save Settings")
        btn_save.clicked.connect(self._save_only)

        btn_cancel = QPushButton("Cancel")
        btn_cancel.clicked.connect(self.reject)

        btn_row.addWidget(btn_play)
        btn_row.addStretch(1)
        btn_row.addWidget(btn_save)
        btn_row.addWidget(btn_cancel)
        root.addLayout(btn_row)

    def build_config(self) -> CustomRaceConfig:
        return CustomRaceConfig(
            event_name=self.ed_name.text().strip() or self.cmb_event.currentText().strip() or "No-Rules Race",
            event_type=self.cmb_event.currentText().strip() or "No-Rules Race",
            laps=int(self.spn_laps.value()),
            ai_count=int(self.spn_ai.value()),
            player_car=self.cmb_car.currentText().strip() or "Algar",
            ai_speed_scale=float(self.spn_speed.value()),
            ilin_line=str(self.cmb_ilin.currentData() or self.world.road_graph.line_name),
            free_roam_place=self.cmb_place.currentText().strip() or "home",
        )

    def _save_only(self) -> None:
        self.world.custom_race = self.build_config()
        self.launch_pie_after = False
        self.accept()

    def _save_and_play(self) -> None:
        self.world.custom_race = self.build_config()
        self.launch_pie_after = True
        self.accept()


class ExtractLayersDialog(QDialog):
    """Pick which layers / categories to export, and how (one welded 'terrain' mesh or separate objects)."""

    ORIENT_CHOICES = [
        ("normal", "Normal (worked in the Wreckfest 2 editor)"),
        ("all", "Try all four orientations (terrain files only)"),
        ("mirrored", "Mirrored (left/right swapped)"),
        ("flipfaces", "Faces flipped (fixes inside-out / see-through terrain)"),
        ("mirrored_flipfaces", "Mirrored + faces flipped"),
    ]

    def __init__(self, layer_defs: dict, ticked: set, tree_count: int, default_dir: str, parent=None):
        super().__init__(parent)
        self.setWindowTitle("Extract Selected Layers")
        self.setMinimumWidth(560)
        enable_windows_dark_titlebar(self)
        lay = QVBoxLayout(self)

        lay.addWidget(QLabel("<b>1. Layers to extract</b>  (rd = road surface first, then gr*, then the rest)"))
        row0 = QHBoxLayout()
        b_all = QPushButton("All"); b_none = QPushButton("None"); b_world = QPushButton("World texture families only")
        row0.addWidget(b_all); row0.addWidget(b_none); row0.addWidget(b_world); row0.addStretch(1)
        lay.addLayout(row0)
        host = QWidget()
        hl = QVBoxLayout(host)
        hl.setContentsMargins(4, 2, 4, 2); hl.setSpacing(2)
        self.checks: dict[str, QCheckBox] = {}
        for key, label in layer_defs.items():
            cb = QCheckBox(label)
            cb.setChecked(key in ticked)
            hl.addWidget(cb)
            self.checks[key] = cb
        hl.addStretch(1)
        sc = QScrollArea()
        sc.setWidgetResizable(True)
        sc.setMinimumHeight(220)
        sc.setWidget(host)
        lay.addWidget(sc)
        b_all.clicked.connect(lambda: [c.setChecked(True) for c in self.checks.values()])
        b_none.clicked.connect(lambda: [c.setChecked(False) for c in self.checks.values()])
        b_world.clicked.connect(lambda: [c.setChecked(k.startswith("static")) for k, c in self.checks.items()])
        self._tree_count = tree_count
        self.chk_tree = QCheckBox(f"Only the {tree_count} object(s) I selected in the Tree tab")
        self.chk_tree.setVisible(tree_count > 0)
        self.chk_tree.setChecked(tree_count > 0)
        lay.addWidget(self.chk_tree)

        lay.addWidget(QLabel("<b>2. Output style (for the visual layers)</b>"))
        self.rb_terrain = QRadioButton('One welded mesh named "terrain", one material "terrain" (Wreckfest 2 terrain)')
        self.rb_objects = QRadioButton("Separate textured objects, one file per layer (props, buildings, scenery)")
        self.rb_terrain.setChecked(True)
        lay.addWidget(self.rb_terrain)
        self.chk_ground = QCheckBox("   Ground only: drop walls/cliffs (the spikes), turn every face up (the holes), remove hidden overlays")
        self.chk_ground.setChecked(True)
        self.chk_fill = QCheckBox("   Fill remaining gaps from the exact collision ground")
        self.chk_fill.setChecked(True)
        self.chk_banks = QCheckBox("   Keep bank / cliff faces that join two ground levels (closes see-through gaps; untick if you get spikes)")
        self.chk_banks.setChecked(True)
        lay.addWidget(self.chk_ground)
        lay.addWidget(self.chk_fill)
        lay.addWidget(self.chk_banks)
        self.chk_clean = QCheckBox("   Clean up (recommended): delete hovering tabs, overhanging shelves and folded wedges, close every see-through gap")
        self.chk_clean.setChecked(True)
        lay.addWidget(self.chk_clean)
        self.chk_hf = QCheckBox("   Alternative: re-mesh as ONE smooth continuous surface (rounds everything off, flattens bridges, many more triangles)")
        self.chk_hf.setChecked(False)
        lay.addWidget(self.chk_hf)
        hrow = QHBoxLayout()
        hrow.addWidget(QLabel("      Triangle budget"))
        self.spin_tris = QSpinBox(); self.spin_tris.setRange(5_000, 1_000_000); self.spin_tris.setSingleStep(10_000); self.spin_tris.setValue(150_000)
        self.spin_tris.setToolTip("The surface is simplified until it fits. Lower = lighter file / editor, higher = more detail.")
        hrow.addWidget(self.spin_tris)
        hrow.addWidget(QLabel("   shave ridges narrower than"))
        self.spin_ridge = QDoubleSpinBox(); self.spin_ridge.setRange(0, 30); self.spin_ridge.setDecimals(1); self.spin_ridge.setValue(4.0)
        self.spin_ridge.setSuffix(" m"); self.spin_ridge.setToolTip("Sharp thin ridges, posts and spikes narrower than this are cut down. 0 = off.")
        hrow.addWidget(self.spin_ridge); hrow.addStretch(1)
        lay.addLayout(hrow)
        frow = QHBoxLayout()
        frow.addWidget(QLabel("   Remove floating pieces smaller than"))
        self.spin_float = QDoubleSpinBox()
        self.spin_float.setRange(0, 1_000_000); self.spin_float.setDecimals(0); self.spin_float.setValue(1500)
        self.spin_float.setSuffix(" m\u00b2")
        self.spin_float.setToolTip("Separate ground pieces hovering above the main surface and smaller than this are deleted. "
                                   "Raise it (e.g. 6000) if platforms still float; lower it if real ramps disappear.")
        frow.addWidget(self.spin_float); frow.addStretch(1)
        lay.addLayout(frow)
        self.rb_terrain.toggled.connect(lambda on: (self.chk_ground.setEnabled(on), self.chk_fill.setEnabled(on), self.chk_banks.setEnabled(on), self.chk_clean.setEnabled(on), self.chk_hf.setEnabled(on), self.spin_tris.setEnabled(on), self.spin_ridge.setEnabled(on), self.spin_float.setEnabled(on)))
        lay.addWidget(self.rb_objects)

        row = QHBoxLayout()
        self.chk_fbx = QCheckBox("FBX"); self.chk_fbx.setChecked(True)
        self.chk_obj = QCheckBox("OBJ"); self.chk_obj.setChecked(True)
        row.addWidget(QLabel("Formats:")); row.addWidget(self.chk_fbx); row.addWidget(self.chk_obj); row.addStretch(1)
        lay.addLayout(row)

        form = QFormLayout()
        self.cmb_orient = QComboBox()
        for k, label in self.ORIENT_CHOICES:
            self.cmb_orient.addItem(label, k)
        form.addRow("Orientation:", self.cmb_orient)
        self.spin_foot = QDoubleSpinBox()
        self.spin_foot.setRange(0, 1_000_000); self.spin_foot.setDecimals(0); self.spin_foot.setValue(0)
        self.spin_foot.setSuffix(" m\u00b2")
        self.spin_foot.setToolTip("Skip visual objects whose top-down footprint is smaller than this. ~400 keeps big ground "
                                  "pieces and drops trees, signs and small props.")
        form.addRow("Min. object footprint:", self.spin_foot)
        self.ed_skip = QLineEdit()
        self.ed_skip.setPlaceholderText("e.g. shadow, lod-, fence   (skip objects using a texture containing these words)")
        form.addRow("Skip textures:", self.ed_skip)
        lay.addLayout(form)

        lay.addWidget(QLabel("<b>3. Output folder</b> (must be outside the game folder)"))
        row2 = QHBoxLayout()
        self.ed_dir = QLineEdit(default_dir)
        btn = QPushButton("Browse...")
        btn.clicked.connect(self._browse)
        row2.addWidget(self.ed_dir, 1); row2.addWidget(btn)
        lay.addLayout(row2)

        bb = QDialogButtonBox(QDialogButtonBox.StandardButton.Ok | QDialogButtonBox.StandardButton.Cancel)
        bb.button(QDialogButtonBox.StandardButton.Ok).setText("Extract")
        bb.accepted.connect(self._accept)
        bb.rejected.connect(self.reject)
        lay.addWidget(bb)

    def _browse(self) -> None:
        d = QFileDialog.getExistingDirectory(self, "Output folder", self.ed_dir.text())
        if d:
            self.ed_dir.setText(d)

    def _accept(self) -> None:
        if not any(c.isChecked() for c in self.checks.values()):
            return
        if not (self.chk_fbx.isChecked() or self.chk_obj.isChecked()):
            return
        self.accept()

    def result_options(self) -> dict:
        orient = self.cmb_orient.currentData()
        return dict(
            layers=[k for k, c in self.checks.items() if c.isChecked()],
            as_terrain=self.rb_terrain.isChecked(),
            formats=tuple(f for f, c in (("fbx", self.chk_fbx), ("obj", self.chk_obj)) if c.isChecked()),
            orientation=orient,
            min_footprint=float(self.spin_foot.value()),
            skip_textures=[s for s in self.ed_skip.text().split(",") if s.strip()],
            ground_only=self.chk_ground.isChecked(),
            fill_gaps=self.chk_fill.isChecked(),
            float_max_area=float(self.spin_float.value()),
            keep_banks=self.chk_banks.isChecked(),
            clean=self.chk_clean.isChecked(), heightfield=self.chk_hf.isChecked(), hf_max_triangles=int(self.spin_tris.value()), hf_ridge_m=float(self.spin_ridge.value()),
            only_tree=self._tree_count > 0 and self.chk_tree.isChecked(),
            out_dir=self.ed_dir.text().strip(),
        )
