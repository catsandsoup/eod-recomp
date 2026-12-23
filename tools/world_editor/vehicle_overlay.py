"""Check how an imported vehicle is registered in a local mod layer."""

from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path
import re
import shutil
import tempfile

from modding_backend import directory, payload
from mod_package import scan_tree
from project_state import export_mod_layer, mark_road_edits_for_fresh_bake
from valt import parse_binary_valt


@dataclass(frozen=True)
class RegisteredVehicle:
    layer: Path
    archive: Path
    chassis: str
    number: int


def registered_vehicle(layer: Path, chassis: str, number: int) -> RegisteredVehicle:
    if not re.fullmatch(r"[A-Za-z][A-Za-z0-9_]{0,7}", chassis):
        raise ValueError("Use a chassis name of 1 to 8 letters, digits or underscores")
    if not 0 <= number < 2147483646:
        raise ValueError("Choose a valid vehicle number")
    root = layer.resolve()
    archive = root / "DATA" / "CAR" / f"{chassis.upper()}.CAR"
    resources = root / "DATA" / "RES"
    common = resources / "COMMON.RES"
    textures = resources / "CT.RES"
    portraits = resources / "UICAR.RES"
    for path in (archive, common, textures, portraits):
        if not path.is_file() or not path.resolve().is_relative_to(root):
            raise ValueError(f"Missing imported vehicle resource: {path.name}")

    classes = parse_binary_valt(payload(common, "carclass.val")[0])["sections"]
    name = chassis.casefold()
    if not any(key.casefold() == name for section in classes for key, _ in section["pairs"]):
        raise ValueError(f"{chassis} is absent from the car class list")
    roster = parse_binary_valt(payload(common, "dirt.val")[0])["sections"]
    matches = [dict(section["pairs"]) for section in roster if section["name"].casefold() == "driver"]
    matches = [record for record in matches if record.get("number") == str(number)]
    if len(matches) != 1 or matches[0].get("chassis", "").casefold() != name:
        raise ValueError(f"Vehicle #{number} does not uniquely identify {chassis} in the action roster")
    texture_names = {entry["name"].casefold() for entry in directory(textures)}
    if not {f"{number}.tex", f"{number}.tm0"} <= texture_names:
        raise ValueError(f"Missing numbered livery for vehicle #{number} in CT.RES")
    return RegisteredVehicle(root, archive, matches[0]["chassis"], number)


def build_vehicle_pie_layer(world, project_name: str, vehicle: RegisteredVehicle,
                            *, token, progress):
    vehicle = registered_vehicle(vehicle.layer, vehicle.chassis, vehicle.number)
    workspace = tempfile.TemporaryDirectory(prefix="eod-vehicle-pie-")
    try:
        layer = Path(workspace.name) / "overlay"
        mark_road_edits_for_fresh_bake(world, token)
        report = export_mod_layer(world, project_name, layer, token=token, allow_delta=False,
                                  progress=lambda pct, message: progress(10 + pct * 7 // 10, message))
        progress(85, f"Composing {vehicle.chassis} #{vehicle.number} with the track")
        for name in scan_tree(vehicle.layer):
            if token.is_cancelled:
                raise InterruptedError("Vehicle test drive cancelled")
            if not name.startswith(("DATA/CAR/", "DATA/RES/")):
                continue
            target = layer / name
            if target.exists():
                raise ValueError(f"The vehicle and track both supply {name}")
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(vehicle.layer / name, target)
        registered_vehicle(layer, vehicle.chassis, vehicle.number)
        progress(100, "Registered vehicle ready to test")
        return {**report, "pie_overlay": workspace, "pie_layer": layer, "pie_vehicle": vehicle}
    except BaseException:
        workspace.cleanup()
        raise
