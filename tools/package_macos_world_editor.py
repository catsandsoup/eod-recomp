#!/usr/bin/env python3
"""Build a relocatable macOS World Editor app with its native game and tools."""

import argparse
import os
from pathlib import Path
import plistlib
import platform
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
APP_NAME = "EOD World Editor"


def run(*args, **options):
    subprocess.run(args, check=True, **options)


def package(game: Path, plume: Path, output: Path, preview: Path | None = None, *,
            native_kit: Path | None = None, arch: str = "arm64", app_only: bool = False) -> Path:
    if output.exists():
        raise ValueError(f"Choose a new output directory: {output}")
    output.parent.mkdir(parents=True, exist_ok=True)
    tools = ROOT / "tools"
    editor = tools / "world_editor"
    env = os.environ.copy()
    env.pop("EOD_BUNDLE_MODS", None)
    # Cloud-managed working folders can attach Finder metadata while a bundle is being signed.
    with tempfile.TemporaryDirectory(prefix="eod-world-editor-") as folder:
        stage = Path(folder)
        env["PYINSTALLER_CONFIG_DIR"] = str(stage / "pyinstaller-cache")
        runtime = stage / "GameRuntime.bundle"
        run(sys.executable, tools / "macos/bundle.py", runtime, game, env=env)
        runtime_contents = runtime / "Contents"
        icd_dir = runtime_contents / "Resources/vulkan/icd.d"
        fw_dir = runtime_contents / "Frameworks"
        if not (icd_dir / "MoltenVK_icd.json").is_file():
            import json
            mvk = Path("/opt/homebrew/opt/molten-vk")
            vl = Path("/opt/homebrew/opt/vulkan-loader/lib")
            icd_dir.mkdir(parents=True, exist_ok=True)
            for src_lib in (mvk / "lib/libMoltenVK.dylib", vl / "libvulkan.1.dylib"):
                dst_lib = fw_dir / src_lib.name
                if src_lib.is_file() and not dst_lib.exists():
                    shutil.copyfile(src_lib, dst_lib)
                    dst_lib.chmod(0o755)
                    run("codesign", "--force", "--sign", "-", dst_lib)
            icd_src = mvk / "etc/vulkan/icd.d/MoltenVK_icd.json"
            if icd_src.is_file():
                data = json.loads(icd_src.read_text())
                data["ICD"]["library_path"] = "../../../Frameworks/libMoltenVK.dylib"
                (icd_dir / "MoltenVK_icd.json").write_text(json.dumps(data, indent=2))
            run("codesign", "--force", "--sign", "-", runtime)
        if not (runtime_contents / "Resources/vulkan/icd.d/MoltenVK_icd.json").is_file():
            raise ValueError("Build the game with Plume and Vulkan before packaging the editor")
        icon = runtime_contents / "Resources/AppIcon.icns"
        run(
            sys.executable, "-m", "PyInstaller", "--noconfirm", "--onedir", "--windowed",
            "--name", APP_NAME, "--osx-bundle-identifier", "org.eod-recomp.worldeditor",
            "--target-arch", arch, "--icon", icon,
            "--paths", tools, "--paths", editor, "--distpath", stage / "dist",
            "--workpath", stage / "work", "--specpath", stage,
            "--add-data", f"{tools / 'formats/valt_schema_data.json'}:formats",
            editor / "app.py", env=env,
        )
        app = stage / "dist" / f"{APP_NAME}.app"
        contents = app / "Contents"
        runtime.rename(contents / "Resources" / runtime.name)
        libraries = [("eod_editor_plume.dylib", plume)]
        if preview is not None:
            libraries.append(("libeod_editor_preview.dylib", preview))
        if native_kit is not None:
            libraries.append(("libeod_native_kit.dylib", native_kit))
        for name, source in libraries:
            shutil.copyfile(source, contents / "Frameworks" / name)
            if name != "eod_editor_plume.dylib":
                (contents / "Resources" / name).symlink_to(Path("..") / "Frameworks" / name)
        run("xattr", "-cr", app)
        # PyInstaller's initial deep sign can fail on cloud/Finder metadata.
        # Renew resource seals on the real framework bundles before the parent.
        frameworks = [path for path in (contents / "Frameworks").rglob("*.framework")
                      if path.is_dir() and not path.is_symlink()]
        for framework in sorted(frameworks, key=lambda path: len(path.parts), reverse=True):
            run("codesign", "--force", "--sign", "-", framework)
        for name, _ in libraries:
            run("codesign", "--force", "--sign", "-", contents / "Frameworks" / name)
        info_path = contents / "Info.plist"
        info = plistlib.loads(info_path.read_bytes())
        game_info = plistlib.loads((contents / "Resources" / runtime.name / "Contents/Info.plist").read_bytes())
        info["CFBundleShortVersionString"] = game_info["CFBundleShortVersionString"]
        info["CFBundleVersion"] = game_info["CFBundleVersion"]
        info["LSMinimumSystemVersion"] = game_info["LSMinimumSystemVersion"]
        info["NSHighResolutionCapable"] = True
        info_path.write_bytes(plistlib.dumps(info))
        for path in app.rglob("*"):
            if path.name in ("DATA", "Mods", "SLUS_209.10") or path.suffix.lower() in (
                ".iso", ".trk", ".car", ".res", ".eodproject", ".eodworld", ".eodmod",
            ):
                raise ValueError(f"Unexpected game or project data in the editor bundle: {path}")
        run("codesign", "--force", "--sign", "-", app)
        run("codesign", "--verify", "--deep", "--strict", app)
        artifact = app
        if not app_only:
            artifact = stage / f"EOD-World-Editor-macOS-{arch}.zip"
            run("ditto", "-c", "-k", "--keepParent", "--norsrc", app, artifact)
        output.mkdir()
        shutil.move(app, output / app.name)
        if artifact != app:
            shutil.move(artifact, output / artifact.name)
    return output / artifact.name


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-executable", required=True, type=Path)
    parser.add_argument("--plume-library", required=True, type=Path)
    parser.add_argument("--preview-library", type=Path, help="Native Qt editor widgets")
    parser.add_argument("--native-kit-library", type=Path, help="Native asset and gizmo tools")
    parser.add_argument("--arch", choices=("arm64", "x86_64"), default=platform.machine())
    parser.add_argument("--app-only", action="store_true", help="Build the signed application")
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    if sys.platform != "darwin":
        parser.error("Build the macOS World Editor on macOS")
    print(package(args.game_executable.resolve(strict=True), args.plume_library.resolve(strict=True),
                  args.output.resolve(), args.preview_library.resolve(strict=True) if args.preview_library else None,
                  native_kit=args.native_kit_library.resolve(strict=True) if args.native_kit_library else None,
                  arch=args.arch, app_only=args.app_only))


if __name__ == "__main__":
    main()
