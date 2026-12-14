"""Modal Dialogs for EOD World Editor:
  1. ReplaceModelDialog — Twinmotion/UE-style 'Replace Selection With...' picker (including Cars & Wrecks)
  2. CustomRaceDialog   — Custom Race & AI Pathfinding (ILIN) Editor feeding PIE & Mod Export
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Any, Callable

from PySide6.QtCore import QSize, Qt
from PySide6.QtGui import QIcon
from PySide6.QtWidgets import (
    QCheckBox,
    QComboBox,
    QDialog,
    QDialogButtonBox,
    QDoubleSpinBox,
    QFileDialog,
    QFormLayout,
    QHBoxLayout,
    QLabel,
    QLineEdit,
    QListView,
    QListWidget,
    QListWidgetItem,
    QMessageBox,
    QPushButton,
    QSlider,
    QSpinBox,
    QScrollArea,
    QTabWidget,
    QVBoxLayout,
    QWidget,
)

from car_studio_graphs import CarTelemetryGraphsPanel
from car_studio_handling import CarHandlingSheet
from car_studio_showroom import CarShowroomPanel
from nascar_import_panel import NascarImportPanel
from game_caps import MAX_AI, MAX_CARS, clamp_ai
from native_preview import SplinePlacementOption, create_native_spline_placement_dialog, create_package_dialog
from pie_host import ARCADE_MODES
from theme import TEXT_MUTED, TEXT_PRIMARY, TEXT_SECONDARY, enable_windows_dark_titlebar, svg_icon
from thumbnails import THUMB_H, THUMB_W, ThumbnailCache
from world_loader import CustomRaceConfig, TrackWorld
from mod_package import ID_RE, disc_root, semver_key


REMOVE_SPLINE_PLACEMENT = 2


def create_spline_placement_dialog(parent: QWidget, options: list[SplinePlacementOption],
                                   active_index: int, can_place: bool) -> QDialog:
    dialog = create_native_spline_placement_dialog(parent, options, active_index, can_place)
    if dialog is not None:
        return dialog

    dialog = QDialog(parent)
    dialog.setWindowTitle("Spline Placement")
    form = QFormLayout(dialog)
    placement = QComboBox(dialog)
    placement.setObjectName("splinePlacement")
    placement.addItem("New Placement")
    for option in options:
        placement.addItem(option.label)
    placement.setCurrentIndex(active_index)
    distribution = QComboBox(dialog)
    distribution.setObjectName("splineDistribution")
    distribution.addItems(["Fixed distance", "Specified amount"])
    spacing = QDoubleSpinBox(dialog)
    spacing.setObjectName("splineSpacing")
    spacing.setRange(0.25, 1000)
    spacing.setSuffix(" m")
    count = QSpinBox(dialog)
    count.setObjectName("splineCount")
    count.setRange(1, 512)
    offset = QDoubleSpinBox(dialog)
    offset.setObjectName("splineOffset")
    offset.setRange(-100, 100)
    offset.setSuffix(" m")
    offset.setToolTip("Positive values offset to the right.")
    form.addRow("Placement", placement)
    form.addRow("Distribution", distribution)
    form.addRow("Spacing", spacing)
    form.addRow("Object count", count)
    form.addRow("Side offset", offset)
    buttons = QDialogButtonBox(QDialogButtonBox.StandardButton.Ok | QDialogButtonBox.StandardButton.Cancel)
    apply = buttons.button(QDialogButtonBox.StandardButton.Ok)
    remove = buttons.addButton("Remove", QDialogButtonBox.ButtonRole.DestructiveRole)
    remove.setObjectName("splineRemove")
    buttons.accepted.connect(dialog.accept)
    buttons.rejected.connect(dialog.reject)
    remove.clicked.connect(lambda: dialog.done(REMOVE_SPLINE_PLACEMENT))
    form.addRow(buttons)

    def refresh_placement(index: int) -> None:
        option = options[index - 1] if index > 0 else None
        specified_count = option.specified_count if option else None
        distribution.setCurrentIndex(int(specified_count is not None))
        spacing.setValue(option.spacing_m if option else 10)
        offset.setValue(option.offset_m if option else 0)
        count.setValue(specified_count if specified_count is not None else 20)
        apply.setText("Update" if option else "Place")
        apply.setEnabled(bool(option or can_place))
        remove.setVisible(option is not None)
        spacing.setEnabled(specified_count is None)
        count.setEnabled(specified_count is not None)

    placement.currentIndexChanged.connect(refresh_placement)
    distribution.currentIndexChanged.connect(lambda index: spacing.setEnabled(index == 0))
    distribution.currentIndexChanged.connect(lambda index: count.setEnabled(index == 1))
    refresh_placement(active_index)
    return dialog


def spline_placement_values(dialog: QDialog) -> tuple[int, float, float, int | None]:
    index = dialog.findChild(QComboBox, "splinePlacement").currentIndex()
    spacing = dialog.findChild(QDoubleSpinBox, "splineSpacing").value()
    offset = dialog.findChild(QDoubleSpinBox, "splineOffset").value()
    counted = dialog.findChild(QComboBox, "splineDistribution").currentIndex() == 1
    count = dialog.findChild(QSpinBox, "splineCount").value() if counted else None
    return index, spacing, offset, count


def create_package_mod_dialog(name: str, parent: QWidget, *, game_dir: Path | None = None) -> QDialog:
    dialog = create_package_dialog(parent, name, game_dir)
    return dialog if dialog is not None else PackageModDialog(name, parent, game_dir=game_dir)


def package_mod_values(dialog: QDialog) -> tuple[str, str, str]:
    package_id = dialog.findChild(QLineEdit, "packageId").text().strip()
    name = dialog.findChild(QLineEdit, "packageName").text().strip()
    version = dialog.findChild(QLineEdit, "packageVersion").text().strip()
    return package_id, name, version


class PackageModDialog(QDialog):
    """Package dialog fallback for editor installations with an older native library."""

    def __init__(self, name: str, parent: QWidget | None = None, *, game_dir: Path | None = None) -> None:
        super().__init__(parent)
        self.setWindowTitle("Package Mod as .eodmod")
        self._game_dir = game_dir
        package_id = re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")[:64] or "world-mod"
        self.id_edit = QLineEdit(package_id)
        self.name_edit = QLineEdit(name)
        self.version_edit = QLineEdit("1.0.0")
        self.id_edit.setObjectName("packageId")
        self.name_edit.setObjectName("packageName")
        self.version_edit.setObjectName("packageVersion")
        self.filename = QLabel()
        self.filename.setObjectName("packageFilename")
        self.filename.setTextFormat(Qt.TextFormat.PlainText)
        self.filename.setTextInteractionFlags(Qt.TextInteractionFlag.TextSelectableByMouse)
        self.filename.setWordWrap(True)
        self.checks = QLabel()
        self.checks.setObjectName("packageErrors")
        self.checks.setTextFormat(Qt.TextFormat.PlainText)
        self.checks.setWordWrap(True)
        self.form = QFormLayout()
        self.form.addRow("Mod ID", self.id_edit)
        self.form.addRow("Display name", self.name_edit)
        self.form.addRow("Version", self.version_edit)
        self.form.addRow("Suggested filename", self.filename)

        buttons = QDialogButtonBox(QDialogButtonBox.StandardButton.Ok | QDialogButtonBox.StandardButton.Cancel)
        self.build_button = buttons.button(QDialogButtonBox.StandardButton.Ok)
        self.build_button.setObjectName("packageBuild")
        self.build_button.setText("Build .eodmod Package")
        buttons.accepted.connect(self.accept)
        buttons.rejected.connect(self.reject)
        layout = QVBoxLayout(self)
        layout.addLayout(self.form)
        layout.addWidget(self.checks)
        layout.addWidget(buttons)
        for field in (self.id_edit, self.name_edit, self.version_edit):
            field.textChanged.connect(self._refresh_checks)
        self._refresh_checks()

    def values(self) -> tuple[str, str, str]:
        return package_mod_values(self)

    def _refresh_checks(self) -> bool:
        package_id, name, version = self.values()
        errors = []
        valid_id = bool(ID_RE.fullmatch(package_id))
        if not valid_id:
            errors.append("Use 1 to 64 lowercase letters, numbers, dots, underscores, or hyphens for the ID. Start with a letter or number.")
        if not name:
            errors.append("Enter a display name.")
        try:
            semver_key(version)
        except ValueError:
            valid_version = False
            errors.append("Enter a semantic version, such as 1.0.0.")
        else:
            valid_version = True
        if self._game_dir is not None:
            try:
                disc_root(self._game_dir)
            except (OSError, RuntimeError, ValueError):
                errors.append("Game data is missing. Select the extracted game folder in the editor and try again.")

        self.form.setRowVisible(self.filename, valid_id and valid_version)
        self.filename.setText(f"{package_id}-{version}.eodmod" if valid_id and valid_version else "")
        self.build_button.setEnabled(not errors)
        self.checks.setText("\n".join(errors))
        self.checks.setVisible(bool(errors))
        return not errors

    def accept(self) -> None:
        if self._refresh_checks():
            super().accept()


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
        self.spn_laps.setToolTip("Applies to Play Event contests that finish by lap count.")
        form.addRow("Laps:", self.spn_laps)

        self.spn_ai = QSpinBox()
        self.spn_ai.setRange(0, MAX_AI)
        self.spn_ai.setValue(clamp_ai(cfg.ai_count))
        self.spn_ai.setToolTip(f"AI opponents: up to {MAX_AI} ({MAX_CARS} cars with you) in every event type.")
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

        self.cmb_arcade = QComboBox()
        for key, title in ARCADE_MODES:
            self.cmb_arcade.addItem(title, key)
        idx_a = self.cmb_arcade.findData(cfg.arcade_mode)
        if idx_a >= 0:
            self.cmb_arcade.setCurrentIndex(idx_a)
        form.addRow("Arcade Game Mode:", self.cmb_arcade)

        self.chk_sync_events = QCheckBox("Sync Modded Ramps && Props to All Events / Free Roam")
        self.chk_sync_events.setChecked(bool(world.sync_all_events))
        form.addRow("Event Layout Sync:", self.chk_sync_events)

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
        sync_on = self.chk_sync_events.isChecked()
        self.world.sync_all_events = sync_on
        return CustomRaceConfig(
            event_name=self.ed_name.text().strip() or self.cmb_event.currentText().strip() or "No-Rules Race",
            event_type=self.cmb_event.currentText().strip() or "No-Rules Race",
            laps=int(self.spn_laps.value()),
            ai_count=int(self.spn_ai.value()),
            player_car=self.cmb_car.currentText().strip() or "Algar",
            ai_speed_scale=float(self.spn_speed.value()),
            ilin_line=str(self.cmb_ilin.currentData() or self.world.road_graph.line_name),
            free_roam_place=self.cmb_place.currentText().strip() or "home",
            arcade_mode=str(self.cmb_arcade.currentData() or "free_roam"),
            sync_all_events=sync_on,
            include_lod_twins=bool(self.world.include_lod_twins),
        )

    def _save_only(self) -> None:
        self.world.custom_race = self.build_config()
        self.launch_pie_after = False
        self.accept()

    def _save_and_play(self) -> None:
        self.world.custom_race = self.build_config()
        self.launch_pie_after = True
        self.accept()


class VehicleTunerDialog(QDialog):
    """Unified Car Studio: 3D Showroom, Handling Sheet, Dyno & Telemetry, and NASCAR Import."""

    def __init__(
        self,
        game_dir: Path,
        on_live_boost_changed: Callable[[float], None] | None = None,
        parent: QWidget | None = None,
    ):
        super().__init__(parent)
        self.game_dir = Path(game_dir)
        self._on_live_boost = on_live_boost_changed
        self._syncing_car = False
        self.setWindowTitle("Car Studio")
        self.resize(860, 740)
        enable_windows_dark_titlebar(self)

        root = QVBoxLayout(self)
        root.setContentsMargins(14, 14, 14, 14)
        root.setSpacing(10)

        tabs = QTabWidget()

        # Tab 0: 3D Assembled Showroom, Bone.mvl Damage Slider & Texture/HOSTTEX Studio
        self.showroom = CarShowroomPanel(self.game_dir, self)
        tabs.addTab(self.showroom, "3D Showroom && Paint")

        # Tab 1: Car Studio handling and live PIE session controls
        t_live = QWidget()
        l_lay = QVBoxLayout(t_live)
        l_lay.setSpacing(10)
        self.handling = CarHandlingSheet(self.game_dir)
        self.cmb_car = self.handling.car_picker
        l_lay.addWidget(self.handling, 1)

        self.sld_boost = QSlider(Qt.Orientation.Horizontal)
        self.sld_boost.setRange(50, 250)
        self.sld_boost.setValue(100)
        self.lbl_boost = QLabel("1.00 x")
        self.sld_boost.valueChanged.connect(self._on_boost_slider)
        b_row = QHBoxLayout()
        b_row.addWidget(QLabel("Live PIE speed boost"))
        b_row.addWidget(self.sld_boost, 1)
        b_row.addWidget(self.lbl_boost)
        self.sld_boost.setToolTip("Adjust speed during PIE. This setting is separate from the saved car.")
        l_lay.addLayout(b_row)

        tabs.addTab(t_live, "Handling")

        # Tab 2: Live Dyno, Gearbox Sawtooth & Pacejka Tyre Telemetry
        self.telemetry = CarTelemetryGraphsPanel(
            self.showroom.assembly.physics_fields if self.showroom.assembly else None,
            self,
        )
        tabs.addTab(self.telemetry, "Dyno && Telemetry")

        # Tab 3: NASCAR Import
        self.nascar = NascarImportPanel(self.game_dir, self)
        nascar_scroll = QScrollArea()
        nascar_scroll.setWidgetResizable(True)
        nascar_scroll.setFrameShape(QScrollArea.Shape.NoFrame)
        nascar_scroll.setWidget(self.nascar)
        self._nascar_index = tabs.addTab(nascar_scroll, "NASCAR Import")
        self._vehicle_tabs = tabs
        self.finished.connect(self.nascar.cancel)

        # Keep Showroom, Handling Sheet, and Telemetry Dyno Graphs synchronized
        self.showroom.carChanged.connect(self._on_showroom_car_changed)
        self.handling.car_picker.currentIndexChanged.connect(self._on_handling_car_changed)
        self.handling._undo.indexChanged.connect(lambda _idx: self._sync_telemetry_from_handling())
        self.handling.archiveSaved.connect(lambda _res: self._sync_telemetry_from_handling())
        tabs.currentChanged.connect(self._on_tab_changed)

        root.addWidget(tabs, 1)

        btns = QDialogButtonBox(QDialogButtonBox.StandardButton.Close)
        btns.rejected.connect(self.accept)
        btns.accepted.connect(self.accept)
        root.addWidget(btns)

    def _on_showroom_car_changed(self, archive_rel: str, physics_fields: dict[str, Any]) -> None:
        if physics_fields:
            self.telemetry.set_physics(physics_fields)
        if self._syncing_car:
            return
        self._syncing_car = True
        try:
            if not self.handling.dirty and not self.handling._busy:
                idx = self.handling.car_picker.findData(archive_rel)
                if idx >= 0 and idx != self.handling.car_picker.currentIndex():
                    self.handling.car_picker.setCurrentIndex(idx)
        finally:
            self._syncing_car = False

    def _on_handling_car_changed(self, _index: int) -> None:
        if self._syncing_car:
            return
        archive_rel = self.handling.current_archive
        if not archive_rel:
            return
        self._syncing_car = True
        try:
            self.showroom.select_car_by_archive(archive_rel)
        finally:
            self._syncing_car = False

    def _sync_telemetry_from_handling(self) -> None:
        merged: dict[str, Any] = {}
        if self.showroom.assembly and self.showroom.assembly.physics_fields:
            for sec, kv in self.showroom.assembly.physics_fields.items():
                merged[sec] = dict(kv) if isinstance(kv, dict) else kv
        for field_id, field in getattr(self.handling, "_fields", {}).items():
            sec = str(field.get("section", ""))
            key = str(field.get("key", ""))
            if not sec or not key:
                continue
            val = self.handling._values.get(field_id, field.get("value", field.get("original")))
            if val is not None:
                merged.setdefault(sec, {})[key] = val
        if merged:
            self.telemetry.set_physics(merged)

    def _on_tab_changed(self, index: int) -> None:
        if index == 2:
            self._sync_telemetry_from_handling()

    def show_nascar_import(self) -> None:
        self._vehicle_tabs.setCurrentIndex(self._nascar_index)

    def done(self, result: int) -> None:
        if not self.handling.saving and self.handling.confirm_discard():
            super().done(result)

    def _on_boost_slider(self, val: int) -> None:
        mult = val / 100.0
        self.lbl_boost.setText(f"{mult:.2f} x")
        if self._on_live_boost is not None:
            self._on_live_boost(mult)
