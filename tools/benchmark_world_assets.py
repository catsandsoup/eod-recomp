#!/usr/bin/env python3
"""Time real World Editor track loads with isolated asset caches."""

import argparse
import hashlib
import json
import os
from pathlib import Path
from statistics import median
import subprocess
import sys
from tempfile import TemporaryDirectory
from time import perf_counter


DEFAULT_TRACKS = ("AFTON", "ANOKA", "MANKATO")
CRC_MODES = ("native", "python")


def find_tracks(disc, names):
    directory = disc / "DATA" / "TRACKS"
    if not directory.is_dir():
        raise ValueError(f"No DATA/TRACKS folder under {disc}")
    tracks = {p.stem.upper(): p for p in directory.iterdir()
              if p.is_file() and p.suffix.upper() == ".TRK"}
    selected = []
    for name in dict.fromkeys(name.upper().removesuffix(".TRK") for name in names):
        if name not in tracks:
            raise ValueError(f"Track {name!r} is unavailable. Choose from {', '.join(sorted(tracks))}")
        selected.append(tracks[name])
    return selected


def load_sample(load_track_world, track, disc, expect_cached):
    start = perf_counter()
    world = load_track_world(track, disc, include_cars=False, use_cache=True)
    seconds = perf_counter() - start
    if world.loaded_from_cache != expect_cached:
        stage = "cache hit" if expect_cached else "cache miss"
        raise RuntimeError(f"{track.name}: expected a {stage} in the temporary editor cache")
    scene = [len(world.models), len(world.objects), world.total_triangles, len(world.markers)]
    textures = {name: hashlib.sha256(asset.rgba).hexdigest() for name, asset in world.textures.items()}
    return seconds, [scene, textures]


def run_worker(mode, disc, tracks):
    os.environ["EOD_PY_CRC"] = "1" if mode == "python" else "0"
    sys.path.insert(0, str(Path(__file__).resolve().with_name("world_editor")))
    with TemporaryDirectory(prefix="eod-world-benchmark-") as appdata:
        os.environ["EOD_EDITOR_APPDATA"] = appdata
        import rst0
        from world_loader import load_track_world

        if mode == "native" and rst0._NK_CRC is None:
            raise RuntimeError("C++ checksum library unavailable. Build eod_native_kit or set EOD_NATIVE_KIT_DLL.")
        output = {}
        for track in tracks:
            miss, signature = load_sample(load_track_world, track, disc, expect_cached=False)
            hit, cached_signature = load_sample(load_track_world, track, disc, expect_cached=True)
            if signature != cached_signature:
                raise RuntimeError(f"{track.name}: scene counts or texture SHA-256 changed on cache hit")
            output[track.stem.upper()] = {"miss": miss, "hit": hit, "signature": signature}
        print(json.dumps(output))


def benchmark(disc, tracks, repeat):
    script = str(Path(__file__).resolve())
    expected = {}
    samples = {}
    for trial in range(repeat):
        modes = CRC_MODES if trial % 2 == 0 else CRC_MODES[::-1]
        for mode in modes:
            command = [sys.executable, script, "--worker", mode, str(disc), *(p.name for p in tracks)]
            process = subprocess.run(command, capture_output=True, text=True)
            if process.returncode:
                raise RuntimeError(process.stderr.strip() or f"{mode} benchmark exited {process.returncode}")
            for name, result in json.loads(process.stdout).items():
                if expected.setdefault(name, result["signature"]) != result["signature"]:
                    raise RuntimeError(f"{name}: scene counts or texture SHA-256 differ across benchmark arms")
                samples.setdefault((name, mode), []).append(result)

    print(f"Median of {repeat} run(s), in seconds. Cache miss includes decode and cache creation.")
    print("The operating system's file cache may be warm. Track loading excludes the vehicle library.")
    print(f"{'Track':<12} {'CRC':<8} {'Cache miss':>10} {'Cache hit':>10}")
    for (track, mode), results in samples.items():
        miss = median(sample["miss"] for sample in results)
        hit = median(sample["hit"] for sample in results)
        label = "C++" if mode == "native" else "Python"
        print(f"{track:<12} {label:<8} {miss:>10.3f} {hit:>10.3f}")
    print("Verified matching scene counts and per-texture SHA-256 across cache stages and CRC modes.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("disc", type=Path, help="mounted disc root containing DATA/TRACKS")
    parser.add_argument("tracks", nargs="*", help="track names or .TRK filenames (default: AFTON ANOKA MANKATO)")
    parser.add_argument("--repeat", type=int, default=3, help="runs per checksum mode (default: 3)")
    parser.add_argument("--worker", choices=CRC_MODES, help=argparse.SUPPRESS)
    args = parser.parse_intermixed_args()
    if args.repeat < 1:
        parser.error("--repeat must be at least 1")
    try:
        disc = args.disc.expanduser().resolve()
        tracks = find_tracks(disc, args.tracks or DEFAULT_TRACKS)
        if args.worker:
            run_worker(args.worker, disc, tracks)
        else:
            benchmark(disc, tracks, args.repeat)
    except (ValueError, OSError, RuntimeError, ImportError) as error:
        sys.exit(str(error))


if __name__ == "__main__":
    main()
