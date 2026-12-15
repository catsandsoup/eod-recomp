#!/usr/bin/env python3
"""extract_all.py - one-shot "extract everything" for a Test Drive: Eve of Destruction .TRK.

One call produces, for a track, a folder that is ready to import into Blender / export as FBX:

  <OUT>/<TRACK>/
    visual/      GRAF render scene: <track>_world.obj/.mtl + textures/*.png + placements.json
                 (terrain/ground, scenery, props, sky, billboards, display objects)
    collision/   SCOL drivable-surface triangles (collision.obj) + SOBL barrier volumes (boundaries.obj)
    roads/       ILIN racing lines, draped on the SCOL surface: <line>.obj (ribbon + centreline) + .csv
    layers.json  object name -> layer map used by the Blender step
    manifest.json counts, input SHA-256, validation numbers
    blender_build_fbx.py, make_fbx.bat, README.txt

Everything is decoded by the project's own readers (world_export / world_collision / formats.ilin),
all read-only on the game data.  All OBJs are written in ONE shared space: right-handed, Y-up,
metres, (x, y, -z) relative to the game's native axes, with ground faces pointing up.

    python extract_all.py AFTON  OUT_DIR --game-dir "D:\\Test Drive - Eve of Destruction (USA)"
    python extract_all.py "D:\\...\\DATA\\TRACKS\\AFTON.TRK"  OUT_DIR  [--project X.eodworld.json] [--fbx]
"""
from __future__ import annotations

import argparse
import contextlib
import csv
import glob
import hashlib
import io
import json
import math
import os
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))

import world_collision as wc  # noqa: E402
import world_export as we  # noqa: E402
from formats import ilin  # noqa: E402

ROAD_LIFT = 0.35          # editor convention: road node y = SCOL surface y + 0.35 (checked on AFTON)
ROAD_WIDTH = 14.0         # metres; ILIN stores no width, 14 matches the 2-lane main line in .eodworld.json
BLENDER_SCRIPT = "blender_build_fbx.py"


class Cancelled(Exception):
    pass


# --------------------------------------------------------------------------- helpers

def _sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _locate(track, game_dir):
    """-> (disc_root, disc_relative_trk_path, temp_dir_or_None, TRACK_NAME)."""
    p = Path(track)
    if not (p.suffix.upper() == ".TRK" and p.is_file()):
        if game_dir is None:
            raise ValueError("'%s' is not a .TRK file; pass --game-dir so the track name can be resolved" % track)
        p = wc.resolve_track(str(track), str(game_dir))
    p = p.resolve()
    if p.parent.name.upper() == "TRACKS" and p.parent.parent.name.upper() == "DATA":
        disc = p.parents[2]
        return disc, Path("DATA") / "TRACKS" / p.name, None, p.stem.upper()
    tmp = Path(tempfile.mkdtemp(prefix="eod_disc_"))
    (tmp / "DATA" / "TRACKS").mkdir(parents=True)
    shutil.copy2(p, tmp / "DATA" / "TRACKS" / p.name)
    return tmp.resolve(), Path("DATA") / "TRACKS" / p.name, tmp, p.stem.upper()


def _obj_to_rh_yup(path):
    """Native (left-handed, +Y up) -> right-handed Y-up: (x, y, z) -> (x, y, -z).
    The mirror already flips each face's numeric normal, which is what turns the engine's ground faces
    (numerically facing down in right-handed maths) into faces that point UP. So the face order is
    kept as is; do NOT also reverse it (the project's own --rh does, which leaves ground facing down).
    Adds an 'o' line per 'g' (one Blender object per group) when the file has no 'o' lines."""
    text = Path(path).read_text(encoding="utf-8").splitlines()
    has_o = any(ln.startswith("o ") for ln in text)
    out = []
    for ln in text:
        if ln.startswith("v "):
            a = ln.split()
            out.append("v %s %s %.4f" % (a[1], a[2], -float(a[3])))
        elif ln.startswith("vn "):
            a = ln.split()
            out.append("vn %s %s %.5f" % (a[1], a[2], -float(a[3])))
        elif ln.startswith("g ") and not has_o:
            out.append("o " + ln[2:].strip())
            out.append(ln)
        else:
            out.append(ln)
    Path(path).write_text("\n".join(out) + "\n", encoding="utf-8")


def _obj_stats(path):
    v = f = l = 0
    for ln in open(path):
        if ln.startswith("v "): v += 1
        elif ln.startswith("f "): f += 1
        elif ln.startswith("l "): l += 1
    return dict(vertices=v, faces=f, line_segments=l)


def find_blender():
    env = os.environ.get("BLENDER")
    if env and Path(env).is_file():
        return env
    exe = shutil.which("blender")
    if exe:
        return exe
    pats = [r"C:\Program Files\Blender Foundation\Blender*\blender.exe",
            "/Applications/Blender.app/Contents/MacOS/Blender", "/usr/bin/blender", "/snap/bin/blender"]
    for pat in pats:
        hits = sorted(glob.glob(pat))
        if hits:
            return hits[-1]
    return None


# --------------------------------------------------------------------------- roads

def _write_roads(trk, terrain, dest, width, step):
    """One OBJ per ILIN line with EVERY segment (main line + side lines/shortcuts/pits).
    Node record (formats/ilin.py): x,z f32 at +0/+4, next-node pointer (file offset) at +20, the first
    `primary` nodes are the main line, the rest are side lines. Height is not stored: y = SCOL surface."""
    dest.mkdir(parents=True, exist_ok=True)
    report = []
    side_width = width * 9.0 / 14.0
    for e in trk["entries"]:
        if e["type"] != "ILIN" or not e["size"]:
            continue
        step(None, "Roads: " + e["name"])
        try:
            raw, _ = wc.member(trk["data"], trk["entries"], e["name"])
            lay = ilin._layout(raw)
            if lay["kind"] != "line":
                report.append(dict(line=e["name"], skipped="ghost line (recorded run, not a road)"))
                continue
            base, count, primary = lay["nodes_offset"], lay["count"], lay["primary"]
            nodes = []
            for i in range(count):
                o = base + i * ilin.NODE_SIZE
                nodes.append((ilin._f32(raw, o), ilin._f32(raw, o + 4), ilin._node_index(lay, ilin._u32(raw, o + 20))))
        except Exception as exc:  # keep going; record why
            report.append(dict(line=e["name"], skipped=str(exc)))
            continue
        if count < 3:
            report.append(dict(line=e["name"], skipped="fewer than 3 nodes"))
            continue
        gy, outside = [], 0
        for x, z, _ in nodes:
            g = terrain.ground(x, z)
            if not (g and g.get("inside")):
                outside += 1
            gy.append(g["y"] if g else 0.0)
        stem = e["name"].replace(".", "_")
        with open(dest / (stem + "_nodes.csv"), "w", newline="") as f:
            w = csv.writer(f)
            w.writerow(["i", "role", "x", "ground_y", "road_y", "z", "next", "note"])
            for i, (x, z, nxt) in enumerate(nodes):
                w.writerow([i, "main" if i < primary else "side", "%.4f" % x, "%.4f" % gy[i], "%.4f" % (gy[i] + ROAD_LIFT),
                            "%.4f" % z, "" if nxt is None else nxt, "native axes (z is negated in the .obj)"])
        # shared right-handed Y-up space: (x, y, -z)
        P = [(x, gy[i] + ROAD_LIFT, -z) for i, (x, z, _) in enumerate(nodes)]
        lines = ["# ILIN %s: %d nodes (%d main, %d side) draped on SCOL + %.2f m; rh Y-up metres"
                 % (e["name"], count, primary, count - primary, ROAD_LIFT), "o %s_ribbon" % stem]
        vi, segs = 0, 0
        for i, (_, _, nxt) in enumerate(nodes):
            if nxt is None:
                continue
            a, b = P[i], P[nxt]
            dx, dz = b[0] - a[0], b[2] - a[2]
            ln_ = math.hypot(dx, dz)
            if ln_ < 1e-6 or ln_ > 150:      # skip degenerate or wrap/teleport links
                continue
            half = (width if i < primary else side_width) / 2.0
            nx, nz = -dz / ln_ * half, dx / ln_ * half
            quad = [(a[0] + nx, a[1], a[2] + nz), (a[0] - nx, a[1], a[2] - nz),
                    (b[0] - nx, b[1], b[2] - nz), (b[0] + nx, b[1], b[2] + nz)]
            for q in quad:
                lines.append("v %.4f %.4f %.4f" % q)
            e1 = (quad[1][0] - quad[0][0], quad[1][2] - quad[0][2])
            e2 = (quad[2][0] - quad[0][0], quad[2][2] - quad[0][2])
            cy = e1[1] * e2[0] - e1[0] * e2[1]               # y of (e1 x e2) for vectors in the XZ plane
            order = (1, 2, 3, 4) if cy >= 0 else (4, 3, 2, 1)  # face up (+Y)
            lines.append("f " + " ".join(str(vi + k) for k in order))
            vi += 4; segs += 1
        lines.append("o %s_centerline" % stem)
        for v in P:
            lines.append("v %.4f %.4f %.4f" % v)
        for i, (_, _, nxt) in enumerate(nodes):
            if nxt is not None and math.hypot(P[nxt][0] - P[i][0], P[nxt][2] - P[i][2]) <= 150:
                lines.append("l %d %d" % (vi + 1 + i, vi + 1 + nxt))
        (dest / (stem + ".obj")).write_text("\n".join(lines) + "\n", encoding="utf-8")
        report.append(dict(line=e["name"], nodes=count, main_nodes=primary, side_nodes=count - primary, segments=segs,
                           nodes_outside_scol=outside, file="roads/%s.obj" % stem))
    return report


# --------------------------------------------------------------------------- main entry

def extract_everything(track, out_dir, game_dir=None, project=None, include_sky=True, include_unspawned=True,
                       road_width=ROAD_WIDTH, build_fbx=False, token=None, progress=None, wf2=True, mirror_z=False):
    """Extract every layer of one track. Returns the manifest dict. Safe to call from a worker thread."""
    t0 = time.time()

    def step(pct, msg):
        if token is not None and getattr(token, "is_cancelled", False):
            raise Cancelled()
        if progress and pct is not None:
            progress(pct, msg)

    step(2, "Locating track...")
    disc, rel, tmp, name = _locate(track, game_dir)
    try:
        root = Path(out_dir).expanduser().resolve() / name
        if str(root).startswith(str(disc)):
            raise ValueError("Output folder must be outside the game data folder (%s). Pick another location." % disc)
        root.mkdir(parents=True, exist_ok=True)
        trk_path = disc / rel

        # 1. visual scene -------------------------------------------------------------
        step(8, "Decoding render scene (GRAF) and textures...")
        vis = root / "visual"
        args = argparse.Namespace(disc=str(disc), track=rel.as_posix(), dest=str(vis), lod=0, props_only=False,
                                  terrain_only=False, blender=False, rh=False, alpha="cutout", double_sided=False,
                                  include_sky=include_sky, event=None, include_unspawned=include_unspawned,
                                  preview=False)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            we.export(args)
        step(50, "Render scene written")
        try:
            vstats = json.loads(buf.getvalue()[buf.getvalue().index("{"):]).get("stats", {})
        except Exception:
            vstats = {}
        world_obj = vis / (name.lower() + "_world.obj")
        _obj_to_rh_yup(world_obj)

        # 2. collision ----------------------------------------------------------------
        step(55, "Decoding drivable surface (SCOL) and barriers (SOBL)...")
        trk = wc.load_track(trk_path, disc=str(disc))
        col = root / "collision"
        wc.export_track(trk, col, render=False)
        for f in ("collision.obj", "boundaries.obj"):
            _obj_to_rh_yup(col / f)
        step(70, "Collision written")

        # 3. roads --------------------------------------------------------------------
        step(72, "Decoding racing lines (ILIN)...")
        terrain = wc.Terrain(trk["scol"])
        roads = _write_roads(trk, terrain, root / "roads", road_width, step)
        step(85, "Roads written")

        # 4. validation against an editor project, if given ---------------------------
        validation = None
        if project:
            try:
                pj = json.loads(Path(project).read_text(encoding="utf-8"))
                nodes = [n for n in pj["roads"]["track.ild"]["nodes"] if not n.get("is_side")]
                diffs = []
                for n in nodes:
                    g = terrain.ground(n["x"], n["z"])
                    if g and g.get("inside"):
                        diffs.append(n["y"] - g["y"])
                if diffs:
                    validation = dict(project=str(project), road_nodes_checked=len(diffs),
                                      json_y_minus_scol_median=round(statistics.median(diffs), 4),
                                      rms_about_median=round(math.sqrt(sum((d - statistics.median(diffs)) ** 2
                                                                           for d in diffs) / len(diffs)), 4))
            except Exception as exc:
                validation = dict(project=str(project), error=str(exc))

        # 5. layers.json + helpers ----------------------------------------------------
        step(88, "Writing layer map and helper scripts...")
        placements = json.loads((vis / "placements.json").read_text(encoding="utf-8"))
        layer_map = {i["name"]: i["category"] for i in placements.get("instances", []) if i.get("selected")}
        counts = {}
        for c in layer_map.values():
            counts[c] = counts.get(c, 0) + 1
        fam_map = {i["name"]: i["family"] for i in placements.get("instances", []) if i.get("selected") and i.get("family")}
        layers = dict(track=name, visual_families=fam_map, space="right-handed, Y-up, metres; native (x,y,z) -> (x,y,-z)",
                      visual_obj="visual/%s" % world_obj.name, visual_objects=layer_map,
                      collision=["collision/collision.obj", "collision/boundaries.obj"],
                      roads=sorted(r["file"] for r in roads if "file" in r))
        (root / "layers.json").write_text(json.dumps(layers, indent=1), encoding="utf-8")
        shutil.copy2(TOOLS / BLENDER_SCRIPT, root / BLENDER_SCRIPT)
        fbx_name = name.lower() + "_all.fbx"
        (root / "make_fbx.bat").write_text(
            '@echo off\r\nsetlocal\r\nset "HERE=%~dp0"\r\nif not defined BLENDER (\r\n'
            '  for /d %%D in ("C:\\Program Files\\Blender Foundation\\Blender *") do set "BLENDER=%%D\\blender.exe"\r\n)\r\n'
            'if not exist "%BLENDER%" (\r\n  echo Blender not found. Install it or set BLENDER=full\\path\\to\\blender.exe\r\n'
            '  pause\r\n  exit /b 1\r\n)\r\n'
            '"%BLENDER%" --background --python "%HERE%' + BLENDER_SCRIPT + '" -- "%HERE%." "%HERE%' + fbx_name + '" all\r\n'
            'echo.\r\necho Wrote %HERE%' + fbx_name + '\r\npause\r\n')
        wf2res = None
        if wf2:
            step(90, "Writing Wreckfest 2 FBX files (terrain + scenery)...")
            try:
                import wf2_export
                wf2res = wf2_export.build_wf2_pack(root, name, mirror_z=mirror_z)
            except Exception as exc:
                wf2res = dict(error="%s: %s" % (type(exc).__name__, exc))
        manifest = dict(
            track=name, input=str(trk_path), input_sha256=_sha256(trk_path), seconds=None,
            coordinate_space=layers["space"],
            visual=dict(obj="visual/" + world_obj.name, **_obj_stats(world_obj), categories=counts,
                        textures=len(list((vis / "textures").glob("*.png"))),
                        unresolved_materials=vstats.get("unresolvedMaterials", [])),
            collision=dict(scol_triangles=len(trk["scol"]["tris"]), sobl_records=len(trk["sobl"]["records"])
                           if isinstance(trk["sobl"], dict) and "records" in trk["sobl"] else None,
                           terrain_obj=_obj_stats(col / "collision.obj"), barriers_obj=_obj_stats(col / "boundaries.obj")),
            roads=roads, validation=validation, wreckfest2=wf2res, fbx=None)

        # 6. optional FBX through Blender --------------------------------------------
        if build_fbx:
            step(95, "Building combined FBX with Blender...")
            exe = find_blender()
            if not exe:
                manifest["fbx"] = dict(status="skipped", reason="Blender not found; run make_fbx.bat after installing it")
            else:
                cmd = [exe, "--background", "--python", str(root / BLENDER_SCRIPT), "--", str(root), str(root / fbx_name), "all"]
                try:
                    r = subprocess.run(cmd, capture_output=True, text=True, timeout=1800)
                    ok = (root / fbx_name).is_file()
                    manifest["fbx"] = dict(status="ok" if ok else "failed", file=fbx_name if ok else None,
                                           blender=exe, log_tail=(r.stdout + r.stderr)[-1500:])
                except Exception as exc:
                    manifest["fbx"] = dict(status="failed", reason=str(exc))
        manifest["seconds"] = round(time.time() - t0, 1)
        (root / "manifest.json").write_text(json.dumps(manifest, indent=1), encoding="utf-8")
        (root / "README.txt").write_text(_readme(name, manifest, fbx_name), encoding="utf-8")
        step(100, "Done")
        manifest["output_dir"] = str(root)
        return manifest
    finally:
        if tmp is not None:
            shutil.rmtree(tmp, ignore_errors=True)


def _readme(name, m, fbx_name):
    return """%(n)s - extracted by extract_all.py

wreckfest2/ READY-TO-IMPORT FBX files for the Wreckfest 2 editor (terrain + scenery + textures); see its README.txt

Layers (one shared coordinate space: right-handed, Y-up, metres):
  visual/     the render scene with textures (terrain, scenery, props, sky, billboards)
  collision/  collision.obj = exact drivable surface (SCOL), boundaries.obj = barrier volumes (SOBL wireframes)
  roads/      racing lines draped on the drivable surface (ribbon + centreline) and node CSVs
  layers.json maps every visual object to its category so Blender can sort them into collections.

To get an FBX: double-click make_fbx.bat (needs Blender, free from blender.org), or run
  blender --background --python blender_build_fbx.py -- . %(f)s all
Blender step arguments: <folder> <out.fbx> <layers>  where layers = all | collision | a comma list of collection
names such as Visual_static,Visual_optional-terrain,Collision_terrain.

Honest notes
 * GRAF categories do not separate "ground" from other fixed scenery: ground meshes are inside Visual_static
   (and Visual_optional-terrain). Collision_terrain is the exact ground surface if you want terrain alone.
 * Roads: ILIN stores no height or width; height comes from the drivable surface + 0.35 m, width is a
   constant (%(w).0f m) for display only.
 * Extraction reads the game files, not unsaved editor edits.
""" % dict(n=name, f=fbx_name, w=ROAD_WIDTH)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("track", help="track name (AFTON) with --game-dir, or a path to a .TRK")
    ap.add_argument("out", help="output folder (must be outside the game data folder)")
    ap.add_argument("--game-dir")
    ap.add_argument("--project", help=".eodworld.json to validate road heights against")
    ap.add_argument("--no-sky", action="store_true")
    ap.add_argument("--no-unspawned", action="store_true")
    ap.add_argument("--road-width", type=float, default=ROAD_WIDTH)
    ap.add_argument("--fbx", action="store_true", help="also build ONE combined FBX of every layer with Blender (optional)")
    ap.add_argument("--no-wf2", action="store_true", help="skip the Wreckfest 2 terrain/scenery FBX files")
    ap.add_argument("--mirror", action="store_true", help="mirror the Wreckfest 2 FBX files left/right (z -> -z)")
    a = ap.parse_args(argv)

    def prog(pct, msg):
        print("[%3d%%] %s" % (pct, msg), flush=True)

    m = extract_everything(a.track, a.out, game_dir=a.game_dir, project=a.project, include_sky=not a.no_sky,
                           include_unspawned=not a.no_unspawned, road_width=a.road_width, build_fbx=a.fbx,
                           progress=prog, wf2=not a.no_wf2, mirror_z=a.mirror)
    print(json.dumps({k: m[k] for k in ("output_dir", "visual", "collision", "validation", "wreckfest2", "fbx", "seconds")}, indent=1))


if __name__ == "__main__":
    main()
