#!/usr/bin/env python3
"""wf2_export.py - build Wreckfest 2 editor-ready FBX files from an extract_all.py output folder.

Rules implemented (from https://modding.wreckfestgame.com/fbx_import.html, retrieved Dec 2026):
  * 1 unit = 1 metre; scale (1,1,1); node names lowercase letters/digits/_
  * terrain = ONE mesh, ONE material named exactly "terrain", custom property col = 1, UV channel 1
    (texture layout) AND UV channel 2 (0..1, intended not to overlap); import it with Object Type = Terrain
  * every mesh has a material; textures are .png/.tga in the SAME folder as the FBX and linked in the FBX
  * texture suffixes: _c = colour (BC1/BC3), _c1 = cut-out opacity in alpha (BC1)

Outputs (<out>/wreckfest2/):  <track>_terrain.fbx   <track>_scenery.fbx   textures (*.png)   README
"""
import json
import math
import re
import shutil
from pathlib import Path

import fbx_inspect
from fbx_writer import FbxScene

SKIP_CATEGORIES = {"sky"}           # the game supplies its own sky

# (mirror_z, reverse_winding) for every way the geometry can be handed over. The OBJ/FBX base data is
# right-handed Y-up (x, y, -z) with faces up. WF2's handedness could not be tested, so four variants exist:
ORIENTATIONS = {
    "normal": (False, False),               # as extracted (what the first pack contained)
    "mirrored": (True, True),               # left/right swapped (z -> -z), faces still up
    "flipfaces": (False, True),             # same layout, every face turned inside out
    "mirrored_flipfaces": (True, False),    # left/right swapped AND faces turned inside out
}
ORIENT_LABELS = {
    "normal": "Normal",
    "mirrored": "Mirrored (left/right swapped)",
    "flipfaces": "Faces flipped (inside-out fix)",
    "mirrored_flipfaces": "Mirrored + faces flipped",
}


def orient(pos, polys, mirror_z, reverse):
    """Return (pos, polys) transformed for one orientation variant."""
    if mirror_z:
        pos = [(x, y, -z) for x, y, z in pos]
    if reverse:
        polys = [tuple(reversed(p)) for p in polys]
    return pos, polys


def _san(name, fallback="x"):
    s = re.sub(r"[^a-z0-9_]", "_", name.lower()).strip("_")
    return s or fallback


# ------------------------------------------------------------------------------------------- OBJ reading
def read_obj_groups(path):
    """-> V list, groups {name: [(a,b,c),...] zero-based}, in file order."""
    V, groups, cur = [], {}, None
    for ln in open(path, encoding="utf-8"):
        if ln.startswith("v "):
            p = ln.split()
            V.append((float(p[1]), float(p[2]), float(p[3])))
        elif ln.startswith("g "):
            cur = ln[2:].split()[0]
            groups.setdefault(cur, [])
        elif ln.startswith("f ") and cur is not None:
            idx = [int(t.split("/")[0]) - 1 for t in ln.split()[1:]]
            for k in range(1, len(idx) - 1):
                groups[cur].append((idx[0], idx[k], idx[k + 1]))
    return V, groups


# ------------------------------------------------------------------------------------------- terrain
def build_terrain(collision_obj, out_fbx, include_optional=True, uv1_tile=8.0, mirror_z=False, name="terrain",
                  reverse=None):
    """reverse=None keeps the old meaning (mirror_z implies reversed winding)."""
    if reverse is None:
        reverse = mirror_z
    V, groups = read_obj_groups(collision_obj)
    keep = [g for g in groups if g.startswith("terrain") and (include_optional or "_opt" not in g)]
    weld, pos, tris, seen = {}, [], [], set()
    raw = dropped_degenerate = dropped_dup = 0
    for g in keep:
        for t in groups[g]:
            raw += 1
            ids = []
            for vi in t:
                x, y, z = V[vi]
                key = (round(x, 3), round(y, 3), round(z, 3))
                if key not in weld:
                    weld[key] = len(pos)
                    pos.append((x, y, z))
                ids.append(weld[key])
            a, b, c = ids
            if a == b or b == c or a == c:
                dropped_degenerate += 1
                continue
            p0, p1, p2 = pos[a], pos[b], pos[c]
            ux, uy, uz = p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]
            vx, vy, vz = p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]
            area2 = math.sqrt((uy * vz - uz * vy) ** 2 + (uz * vx - ux * vz) ** 2 + (ux * vy - uy * vx) ** 2)
            if area2 < 1e-4:
                dropped_degenerate += 1
                continue
            k = tuple(sorted(ids))
            if k in seen:
                dropped_dup += 1
                continue
            seen.add(k)
            tris.append((a, b, c))
    pos, tris = orient(pos, tris, mirror_z, reverse)
    xs = [p[0] for p in pos]; zs = [p[2] for p in pos]
    minx, maxx, minz, maxz = min(xs), max(xs), min(zs), max(zs)
    sx, sz = (maxx - minx) or 1.0, (maxz - minz) or 1.0
    uv1 = [(p[0] / uv1_tile, p[2] / uv1_tile) for p in pos]
    uv2 = [((p[0] - minx) / sx, (p[2] - minz) / sz) for p in pos]
    scene = FbxScene(unit_meters=True)
    mat = scene.add_material("terrain", diffuse=(0.45, 0.42, 0.35))
    scene.add_mesh(name, pos, tris, uv_sets=[uv1, uv2], materials=[mat], custom_props={"col": 1})
    scene.save(out_fbx, comment="terrain from track.bsc (SCOL) drivable surface")
    stats = dict(groups=keep, source_triangles=raw, triangles=len(tris), vertices=len(pos),
                 dropped_degenerate=dropped_degenerate, dropped_duplicate=dropped_dup,
                 bounds_m=dict(x=[round(minx, 1), round(maxx, 1)], z=[round(minz, 1), round(maxz, 1)],
                               y=[round(min(p[1] for p in pos), 1), round(max(p[1] for p in pos), 1)]),
                 uv1_tile_m=uv1_tile, mirrored=bool(mirror_z), faces_reversed=bool(reverse))
    stats["uv2_plan_overlap_fraction"] = _plan_overlap(pos, tris)
    return stats, pos, tris


def _plan_overlap(pos, tris, cell=1.0):
    """Fraction of covered 1 m ground cells that more than one terrain triangle covers (top-down).
    UV2 is a planar top-down map, so overlap here = overlap in UV2. None if numpy is unavailable."""
    try:
        import numpy as np
    except Exception:
        return None
    P = np.array(pos)[:, [0, 2]]
    x0, z0 = P.min(0)
    W = int((P[:, 0].max() - x0) / cell) + 2
    H = int((P[:, 1].max() - z0) / cell) + 2
    if W * H > 60_000_000:
        return None
    cnt = np.zeros((H, W), np.uint8)
    for a, b, c in tris:
        A, B, Cc = P[a], P[b], P[c]
        lo = np.floor((np.minimum(np.minimum(A, B), Cc) - [x0, z0]) / cell).astype(int)
        hi = np.ceil((np.maximum(np.maximum(A, B), Cc) - [x0, z0]) / cell).astype(int)
        gx, gz = np.meshgrid(np.arange(lo[0], hi[0] + 1), np.arange(lo[1], hi[1] + 1))
        px = x0 + (gx + 0.5) * cell; pz = z0 + (gz + 0.5) * cell
        d = (B[1] - Cc[1]) * (A[0] - Cc[0]) + (Cc[0] - B[0]) * (A[1] - Cc[1])
        if abs(d) < 1e-12:
            continue
        l1 = ((B[1] - Cc[1]) * (px - Cc[0]) + (Cc[0] - B[0]) * (pz - Cc[1])) / d
        l2 = ((Cc[1] - A[1]) * (px - Cc[0]) + (A[0] - Cc[0]) * (pz - Cc[1])) / d
        ins = (l1 >= 0) & (l2 >= 0) & (1 - l1 - l2 >= 0)
        np.add.at(cnt, (gz[ins], gx[ins]), 1)
    covered = (cnt > 0).sum()
    return round(float((cnt > 1).sum()) / float(covered), 4) if covered else 0.0


def sample_height(pos, tris, points, cell=16.0):
    """Highest terrain triangle under each (x, z); mirrors the game's own ground lookup. -> list of y or None."""
    grid = {}
    for ti, (a, b, c) in enumerate(tris):
        xs = [pos[a][0], pos[b][0], pos[c][0]]; zs = [pos[a][2], pos[b][2], pos[c][2]]
        for gx in range(int(math.floor(min(xs) / cell)), int(math.floor(max(xs) / cell)) + 1):
            for gz in range(int(math.floor(min(zs) / cell)), int(math.floor(max(zs) / cell)) + 1):
                grid.setdefault((gx, gz), []).append(ti)
    out = []
    for x, z in points:
        best = None
        for ti in grid.get((int(math.floor(x / cell)), int(math.floor(z / cell))), ()):
            a, b, c = (pos[i] for i in tris[ti])
            d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
            if abs(d) < 1e-12:
                continue
            l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d
            l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d
            l3 = 1 - l1 - l2
            if l1 >= -1e-6 and l2 >= -1e-6 and l3 >= -1e-6:
                y = l1 * a[1] + l2 * b[1] + l3 * c[1]
                if best is None or y > best:
                    best = y
        out.append(best)
    return out


# ------------------------------------------------------------------------------------------- scenery
def _read_mtl(path):
    mats, cur = {}, None
    for ln in open(path, encoding="utf-8"):
        p = ln.split()
        if not p:
            continue
        if p[0] == "newmtl":
            cur = mats.setdefault(p[1], dict(map_kd=None, cutout=False))
        elif p[0] == "map_Kd" and cur is not None:
            cur["map_kd"] = " ".join(p[1:])
        elif p[0] == "map_d" and cur is not None:
            cur["cutout"] = True
    return mats


def _convert_png(src, dst, keep_alpha):
    try:
        from PIL import Image
        im = Image.open(src)
        im = im.convert("RGBA" if keep_alpha else "RGB")
        im.save(dst)
    except Exception:
        shutil.copy2(src, dst)


def build_scenery(visual_dir, layers, out_dir, out_fbx, exclude=SKIP_CATEGORIES, mirror_z=False, reverse=None, keep=None,
                  join_name=None, collide=False, face_up=False, double_sided=False, keep_position=False):
    """keep(object_name) -> bool is an optional extra filter; reverse=None means "same as mirror_z".
    double_sided: also write every triangle reversed, so no piece can be culled from either side.
    face_up: turn nearly-flat triangles of ground-like pieces to face up (the PS2 draws both sides, WF2 only the front).
    collide: write the custom property col=1 on every mesh (Wreckfest 2: cars collide with it).
    join_name: if given, ALL kept objects are written as ONE mesh with that name (world positions, one material per texture)."""
    if reverse is None:
        reverse = mirror_z
    visual_dir, out_dir = Path(visual_dir), Path(out_dir)
    obj = next(visual_dir.glob("*_world.obj"))
    mtl = _read_mtl(visual_dir / (obj.stem + ".mtl"))
    cat_of = layers["visual_objects"]
    V, VT = [], []
    objects, cur, cur_mtl = {}, None, None
    for ln in open(obj, encoding="utf-8"):
        if ln.startswith("v "):
            p = ln.split(); V.append((float(p[1]), float(p[2]), float(p[3])))
        elif ln.startswith("vt "):
            p = ln.split(); VT.append((float(p[1]), float(p[2])))
        elif ln.startswith("o "):
            cur = ln[2:].strip()
            objects[cur] = dict(faces=[])
        elif ln.startswith("usemtl "):
            cur_mtl = ln.split()[1]
        elif ln.startswith("f ") and cur is not None:
            c = []
            for t in ln.split()[1:]:
                q = t.split("/")
                c.append((int(q[0]) - 1, int(q[1]) - 1 if len(q) > 1 and q[1] else -1))
            objects[cur]["faces"].append((cur_mtl, c))
    # materials / textures
    scene = FbxScene(unit_meters=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    mat_handle, used_names, tex_done = {}, set(), {}

    def material(name):
        if name in mat_handle:
            return mat_handle[name]
        base = _san(name, "mat")
        n, i = base, 2
        while n in used_names:
            n = "%s_%d" % (base, i); i += 1
        used_names.add(n)
        info = mtl.get(name, {})
        tex = None
        if info.get("map_kd"):
            src = visual_dir / info["map_kd"]
            if src.is_file():
                stem = _san(re.sub(r"\.tex$", "", src.stem) if src.suffix.lower() == ".png" else src.stem, "tex")
                tname = "%s_%s.png" % (stem, "c1" if info.get("cutout") else "c")
                if tname not in tex_done:
                    _convert_png(src, out_dir / tname, bool(info.get("cutout")))
                    tex_done[tname] = True
                tex = tname
        mat_handle[name] = scene.add_material(n, diffuse=(1.0, 1.0, 1.0), texture=tex)
        return mat_handle[name]

    kept = skipped = tris_total = flipped_total = 0
    names_used = set()
    J = dict(pos=[], uvs=[], uvidx=[], polys=[], mat_ids=[], mat_local=[]) if join_name else None
    for oname, o in objects.items():
        cat = cat_of.get(oname, "static")
        if cat in exclude or not o["faces"] or (keep is not None and not keep(oname)):
            skipped += 1
            continue
        vmap, tmap, pos, uvs, uvidx, polys, mat_local, mat_ids = {}, {}, [], [], [], [], [], []
        for mname, corners in o["faces"]:
            if mname not in mat_local:
                mat_local.append(mname)
            poly = []
            for vi, ti in corners:
                if vi not in vmap:
                    vmap[vi] = len(pos); pos.append(V[vi])
                if ti not in tmap:
                    tmap[ti] = len(uvs); uvs.append(VT[ti] if ti >= 0 else (0.0, 0.0))
                poly.append(vmap[vi]); uvidx.append(tmap[ti])
            polys.append(tuple(poly))
            mat_ids.append(mat_local.index(mname))
        if face_up and polys:
            nys = []
            for pl_ in polys:
                nx_ = ny_ = nz_ = 0.0
                for k_ in range(len(pl_)):               # Newell normal (works for tris and quads)
                    a_, b_ = pos[pl_[k_]], pos[pl_[(k_ + 1) % len(pl_)]]
                    nx_ += (a_[1] - b_[1]) * (a_[2] + b_[2]); ny_ += (a_[2] - b_[2]) * (a_[0] + b_[0]); nz_ += (a_[0] - b_[0]) * (a_[1] + b_[1])
                ln_ = math.sqrt(nx_ * nx_ + ny_ * ny_ + nz_ * nz_)
                nys.append(ny_ / ln_ if ln_ > 1e-12 else 0.0)
            if sum(1 for v_ in nys if abs(v_) > 0.5) >= 0.8 * len(nys):          # a ground-like (flat) piece
                new_polys = []; nf = 0
                for pl_, v_ in zip(polys, nys):
                    if v_ < -0.3:
                        new_polys.append(tuple(reversed(pl_))); nf += 1
                    else:
                        new_polys.append(pl_)
                if nf:
                    # reversing a polygon reverses its corner order: keep the UV corner indices aligned
                    off_ = 0; new_uvidx = []
                    for pl_, v_ in zip(polys, nys):
                        seg = uvidx[off_:off_ + len(pl_)]; off_ += len(pl_)
                        new_uvidx.extend(reversed(seg) if v_ < -0.3 else seg)
                    polys, uvidx = new_polys, new_uvidx; flipped_total += nf
        if double_sided and polys:
            off_ = 0; rev_polys, rev_uvidx = [], []
            for pl_ in polys:
                seg = uvidx[off_:off_ + len(pl_)]; off_ += len(pl_)
                rev_polys.append(tuple(reversed(pl_))); rev_uvidx.extend(reversed(seg))
            mat_ids = list(mat_ids) + list(mat_ids)
            polys = list(polys) + rev_polys; uvidx = list(uvidx) + rev_uvidx
        if J is not None:
            base_v, base_t = len(J["pos"]), len(J["uvs"])
            gm = []
            for m_ in mat_local:
                if m_ not in J["mat_local"]:
                    J["mat_local"].append(m_)
                gm.append(J["mat_local"].index(m_))
            pp = [(x, y, -z) for x, y, z in pos] if mirror_z else list(pos)
            J["pos"].extend(pp); J["uvs"].extend(uvs)
            pl = [tuple(v + base_v for v in p) for p in polys]
            if reverse:
                pl = [tuple(reversed(p)) for p in pl]
            J["polys"].extend(pl); J["uvidx"].extend(t + base_t for t in uvidx)
            J["mat_ids"].extend(gm[i] for i in mat_ids)
            kept += 1; tris_total += sum(len(p) - 2 for p in pl)
            continue
        xs = [p[0] for p in pos]; ys = [p[1] for p in pos]; zs = [p[2] for p in pos]
        pv = ((min(xs) + max(xs)) / 2, min(ys), (min(zs) + max(zs)) / 2)   # pivot: bottom-centre of the object
        local = [(x - pv[0], y - pv[1], z - pv[2]) for x, y, z in pos]
        if mirror_z:
            local = [(x, y, -z) for x, y, z in local]; pv = (pv[0], pv[1], -pv[2])
        if reverse:
            polys = [tuple(reversed(p)) for p in polys]
        idnum = oname.rsplit("_i", 1)[-1]
        nm = "%s_i%s" % (_san(cat), _san(idnum))
        if nm in names_used:
            nm += "_b"
        names_used.add(nm)
        scene.add_mesh(nm, local, polys, uv_sets=[uvs], uv_indices=[uvidx], material_ids=mat_ids,
                       materials=[material(m) for m in mat_local], translation=pv,
                       custom_props=({"col": 1} if collide else None))
        kept += 1
        tris_total += sum(len(p) - 2 for p in polys)
    offset = None
    if J is not None and J["polys"]:
        xs_ = [p[0] for p in J["pos"]]; ys_ = [p[1] for p in J["pos"]]; zs_ = [p[2] for p in J["pos"]]
        offset = ((min(xs_) + max(xs_)) / 2, min(ys_), (min(zs_) + max(zs_)) / 2)   # bottom-centre of the whole group
        if keep_position:
            offset = (0.0, 0.0, 0.0)
        J["pos"] = [(x - offset[0], y - offset[1], z - offset[2]) for x, y, z in J["pos"]]
        scene.add_mesh(_san(join_name), J["pos"], J["polys"], uv_sets=[J["uvs"]], uv_indices=[J["uvidx"]], material_ids=J["mat_ids"],
                       materials=[material(m) for m in J["mat_local"]],
                       custom_props=({"col": 1} if collide else None))
    scene.save(out_fbx, comment="scenery from track.grf (GRAF) render scene")
    return dict(objects=kept, skipped=skipped, triangles=tris_total, textures=len(tex_done),
                materials=len(mat_handle), excluded_categories=sorted(exclude), col=bool(collide), faces_turned_up=flipped_total, double_sided=bool(double_sided),
                **({"original_position_xyz": [round(v, 3) for v in offset]} if offset else {}))


# ------------------------------------------------------------------------------------------- driver
README = """Wreckfest 2 import pack - %(track)s
=====================================
Files (keep them TOGETHER; the editor copies every .png/.tga found next to an imported FBX):
  %(t)s_terrain.fbx   one mesh "terrain", one material "terrain", col=1, UV1 + UV2
  %(t)s_terrain_mirrored.fbx / _flipfaces.fbx / _mirrored_flipfaces.fbx
                      the SAME terrain in the other three orientations (see "Orientation" below)
  %(t)s_scenery.fbx   %(objs)d textured objects (props, buildings, billboards...), one mesh each
  *.png                the scenery textures, linked inside the FBX

In the Wreckfest 2 Community Editor (docs: https://modding.wreckfestgame.com/tutorial_terrain.html and
https://modding.wreckfestgame.com/fbx_import.html):
  1. Start a track project (the Terrain option needs a track that has terrain paint).
  2. Import the terrain FBX with Object Type = Terrain, then Edit > Set Terrain Scene.
  3. Import the scenery FBX as a static model, if you want the original objects.

Read this
  * Units are metres (the editor's native unit), so Import Scale stays at 1.
  * UV2 is a flat top-down map. Where two terrain surfaces lie over each other in plan view (%(ov)s of the
    covered ground here) those parts share UV2 space, which the editor documents as "should not overlap".
  * UV1 repeats every %(tile)s m (a guess at a sensible tiling; the editor replaces the material anyway).
  * The scenery file still contains the ORIGINAL ground meshes (the game does not tag them), so they sit at
    the same height as the new terrain: delete them in the editor. Sky objects are left out.
  * The terrain includes the "optional terrain" triangles (they fill gaps such as the start/finish area and
    never overlap the rest), so it is one continuous surface. Which events switch them on is not stored in
    the track file, so all of them are kept.
  * Scenery has no collision flag set (col is off by default); add col to props you want solid.
  * NOT TESTED in the Wreckfest 2 editor itself (it was not available when this was made). Files were
    checked with an independent FBX parser only. If the editor reports an error, send me the log line.
  * Orientation: the editor's handedness could not be tested, so the terrain is written four ways. If the
    first import looks inside-out (dark, see-through, only odd patches shown) use *_flipfaces; if the layout
    is left/right swapped use *_mirrored; if it is both, *_mirrored_flipfaces. Only the first is read back and
    checked against the road heights; the others are the same triangles transformed.
"""


def build_wf2_pack(root, track_name, mirror_z=False, include_optional=True, uv1_tile=8.0):
    root = Path(root)
    out = root / "wreckfest2"
    out.mkdir(exist_ok=True)
    t = track_name.lower()
    layers = json.loads((root / "layers.json").read_text(encoding="utf-8"))
    res = {}
    tstats, pos, tris = build_terrain(root / "collision" / "collision.obj", out / ("%s_terrain.fbx" % t),
                                      include_optional=include_optional, uv1_tile=uv1_tile, mirror_z=mirror_z)
    # end-to-end check: read the FBX back and compare terrain height under every main road node
    back = fbx_inspect.meshes(fbx_inspect.parse(out / ("%s_terrain.fbx" % t))[2])
    m = next(iter(back.values()))
    bpos, btris = m["verts"], [tuple(p) for p in m["polys"]]
    pts, want = [], []
    csv_path = root / "roads" / "track_ild_nodes.csv"
    if csv_path.is_file():
        import csv
        for r in csv.DictReader(open(csv_path, encoding="utf-8")):
            if r["role"] == "main":
                z = -float(r["z"]) * (-1 if mirror_z else 1)
                pts.append((float(r["x"]), z)); want.append(float(r["ground_y"]))
    ys = sample_height(bpos, btris, pts) if pts else []
    errs = [abs(y - w) for y, w in zip(ys, want) if y is not None]
    tstats["readback_check"] = dict(
        meshes_in_file=len(back), triangles=len(btris), road_nodes_checked=len(errs), road_nodes_without_terrain=sum(1 for y in ys if y is None),
        max_abs_height_error_m=round(max(errs), 4) if errs else None)
    tstats["fbx_problems"] = fbx_inspect.inspect(str(out / ("%s_terrain.fbx" % t)), quiet=True)
    # the other orientations of the same terrain, so one of them can be matched to the editor's handedness
    tstats["variants"] = {}
    for vname, (vm, vr) in ORIENTATIONS.items():
        if vm == mirror_z and vr == mirror_z:
            continue
        vp = out / ("%s_terrain_%s.fbx" % (t, vname))
        vs, _, _ = build_terrain(root / "collision" / "collision.obj", vp, include_optional=include_optional,
                                 uv1_tile=uv1_tile, mirror_z=vm, reverse=vr)
        tstats["variants"][vname] = dict(file=vp.name, triangles=vs["triangles"],
                                         fbx_problems=fbx_inspect.inspect(str(vp), quiet=True))
    res["terrain"] = tstats
    sstats = build_scenery(root / "visual", layers, out, out / ("%s_scenery.fbx" % t), mirror_z=mirror_z)
    sstats["fbx_problems"] = fbx_inspect.inspect(str(out / ("%s_scenery.fbx" % t)), quiet=True)
    res["scenery"] = sstats
    ov = tstats["uv2_plan_overlap_fraction"]
    (out / "README.txt").write_text(README % dict(
        track=track_name, t=t, objs=sstats["objects"], tile=uv1_tile,
        ov=("%.1f%%" % (ov * 100)) if ov is not None else "an unmeasured part"), encoding="utf-8")
    res["folder"] = str(out)
    return res
