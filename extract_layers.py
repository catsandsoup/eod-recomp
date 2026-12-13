#!/usr/bin/env python3
"""extract_layers.py - export only the layers / categories you pick from a Test Drive: Eve of Destruction .TRK.

The "Layers" and "Tree" tabs of the World Editor group the render scene into categories
(Static World Geometry, Optional Terrain, Display Objects, Billboards, Dyno props, Sky) and there are
the collision layers (SCOL ground, SOBL barriers) and the racing lines (ILIN). This module exports any
combination of them as OBJ and/or FBX.

Two output styles for the visual categories
  as_terrain=True   everything chosen is welded into ONE mesh named "terrain" with ONE material named
                    "terrain" (custom prop col=1, UV1 + UV2) - the form the Wreckfest 2 editor accepts as terrain.
                    OBJ: one object "terrain" (so Blender's mesh data is also called "terrain").
  as_terrain=False  one mesh per original object, textured (props / buildings / scenery), one file per category.

Orientation: the Wreckfest 2 editor's handedness could not be tested, so any of four variants can be written
(see wf2_export.ORIENTATIONS).  Everything is read-only on the game data.

    python extract_layers.py AFTON OUT --game-dir "D:\\...\\Test Drive - Eve of Destruction (USA)" \
        --layers static,optional-terrain --terrain --orient all
"""
from __future__ import annotations

import argparse
import contextlib
import io
import json
import math
import re
import shutil
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))

import extract_all as ea  # noqa: E402
import fbx_inspect  # noqa: E402
import world_collision as wc  # noqa: E402
import world_export as we  # noqa: E402
import wf2_export as wf  # noqa: E402
from fbx_writer import FbxScene  # noqa: E402

VISUAL_LAYERS = {
    "static": "Static World Geometry (all texture families)",
    "optional-terrain": "Optional Terrain",
    "display-object": "Display Objects",
    "billboard": "Billboards / Sprites",
    "dyno": "Dyno / Track Props",
    "sky": "Sky",
}
OTHER_LAYERS = {
    "collision-terrain": "Collision ground (SCOL, exact drivable surface)",
    "collision-barriers": "Barrier volumes (SOBL wireframes)",
    "roads": "Racing lines (ILIN)",
}
ALL_LAYERS = {**VISUAL_LAYERS, **OTHER_LAYERS}


def layer_defs(families=None):
    """Ordered {layer key: label} for UIs. families: {family: object count} of the loaded track -> one
    'static:<family>' entry each (rd first, then gr*, then A-Z) in place of the single 'static' entry."""
    out = {}
    if families:
        for fam in sorted(families, key=we.family_sort_key):
            out["static:%s" % fam] = "static / %s   (%d objects)" % (fam, families[fam])
    else:
        out["static"] = VISUAL_LAYERS["static"]
    for k, v in VISUAL_LAYERS.items():
        if k != "static":
            out[k] = v
    out.update(OTHER_LAYERS)
    return out


def layer_of_instance(i):
    """Layer key of one placements.json instance: 'static:<family>' for world geometry, else its category."""
    if i["category"] == "static" and i.get("family"):
        return "static:%s" % i["family"]
    return i["category"]


def _wants(i, keys):
    k = layer_of_instance(i)
    return k in keys or i["category"] in keys          # "static" selects every family


def valid_layer(k):
    return k in ALL_LAYERS or (k.startswith("static:") and len(k) > 7)

Cancelled = ea.Cancelled


def _san(s):
    return wf._san(s)


# ------------------------------------------------------------------------------------------- reading
def _read_world_obj(path):
    """-> V, VT, objects{name: [(mtl, [(vi, ti), ...]), ...]} (zero-based)."""
    V, VT, objects, cur, cur_m = [], [], {}, None, None
    for ln in open(path, encoding="utf-8"):
        if ln.startswith("v "):
            p = ln.split(); V.append((float(p[1]), float(p[2]), float(p[3])))
        elif ln.startswith("vt "):
            p = ln.split(); VT.append((float(p[1]), float(p[2])))
        elif ln.startswith("o "):
            cur = ln[2:].strip(); objects[cur] = []
        elif ln.startswith("usemtl "):
            cur_m = ln.split()[1]
        elif ln.startswith("f ") and cur is not None:
            c = []
            for t in ln.split()[1:]:
                q = t.split("/")
                c.append((int(q[0]) - 1, int(q[1]) - 1 if len(q) > 1 and q[1] else -1))
            objects[cur].append((cur_m, c))
    return V, VT, objects


def _mtl_blocks(path):
    blocks, cur = {}, None
    for ln in open(path, encoding="utf-8"):
        if ln.startswith("newmtl "):
            cur = ln.split()[1]; blocks[cur] = [ln.rstrip("\n")]
        elif cur is not None and ln.strip():
            blocks[cur].append(ln.rstrip("\n"))
    return blocks


# ------------------------------------------------------------------------------------------- terrain merge
def merge_to_terrain(V, objects, names, weld_digits=3):
    """Weld the chosen objects into one triangle mesh. -> pos, tris, stats."""
    weld, pos, tris, seen = {}, [], [], set()
    raw = deg = dup = 0
    for nm in names:
        for _m, corners in objects[nm]:
            for k in range(1, len(corners) - 1):
                raw += 1
                ids = []
                for vi in (corners[0][0], corners[k][0], corners[k + 1][0]):
                    x, y, z = V[vi]
                    key = (round(x, weld_digits), round(y, weld_digits), round(z, weld_digits))
                    if key not in weld:
                        weld[key] = len(pos); pos.append((x, y, z))
                    ids.append(weld[key])
                a, b, c = ids
                if a == b or b == c or a == c:
                    deg += 1; continue
                p0, p1, p2 = pos[a], pos[b], pos[c]
                ux, uy, uz = (p1[i] - p0[i] for i in range(3)); vx, vy, vz = (p2[i] - p0[i] for i in range(3))
                if math.sqrt((uy * vz - uz * vy) ** 2 + (uz * vx - ux * vz) ** 2 + (ux * vy - uy * vx) ** 2) < 1e-4:
                    deg += 1; continue
                key3 = tuple(sorted(ids))
                if key3 in seen:
                    dup += 1; continue
                seen.add(key3)
                tris.append((a, b, c))
    up = 0
    for a, b, c in tris:
        p0, p1, p2 = pos[a], pos[b], pos[c]
        ny = (p1[2] - p0[2]) * (p2[0] - p0[0]) - (p1[0] - p0[0]) * (p2[2] - p0[2])   # y of (e1 x e2), rh Y-up
        up += 1 if ny > 0 else 0
    return pos, tris, dict(source_triangles=raw, triangles=len(tris), vertices=len(pos), dropped_degenerate=deg,
                           dropped_duplicate=dup, faces_pointing_up=round(up / len(tris), 3) if tris else None)


class _HeightGrid:
    """Top-down triangle lookup: all (triangle index, y) pairs covering a point (x, z)."""

    def __init__(self, pos, tris, cell=12.0):
        self.pos, self.tris, self.cell, self.g = pos, tris, cell, {}
        for ti, (a, b, c) in enumerate(tris):
            xs = (pos[a][0], pos[b][0], pos[c][0]); zs = (pos[a][2], pos[b][2], pos[c][2])
            for gx in range(int(math.floor(min(xs) / cell)), int(math.floor(max(xs) / cell)) + 1):
                for gz in range(int(math.floor(min(zs) / cell)), int(math.floor(max(zs) / cell)) + 1):
                    self.g.setdefault((gx, gz), []).append(ti)

    def at(self, x, z):
        out = []
        pos = self.pos
        for ti in self.g.get((int(math.floor(x / self.cell)), int(math.floor(z / self.cell))), ()):
            a, b, c = (pos[i] for i in self.tris[ti])
            d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
            if abs(d) < 1e-12:
                continue
            l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d
            l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d
            l3 = 1 - l1 - l2
            if l1 >= -1e-6 and l2 >= -1e-6 and l3 >= -1e-6:
                out.append((ti, l1 * a[1] + l2 * b[1] + l3 * c[1]))
        return out


def _tri_cells(p0, p1, p2, x0, z0, nx, nz, cs):
    """Cells whose CENTRE lies inside the triangle (seen from above) -> (ii, jj, y) arrays, or None."""
    import numpy as np
    ax, az, bx, bz, cx, cz = p0[0], p0[2], p1[0], p1[2], p2[0], p2[2]
    i0 = max(0, int((min(ax, bx, cx) - x0) / cs - 0.5)); i1 = min(nx - 1, int((max(ax, bx, cx) - x0) / cs + 0.5))
    j0 = max(0, int((min(az, bz, cz) - z0) / cs - 0.5)); j1 = min(nz - 1, int((max(az, bz, cz) - z0) / cs + 0.5))
    if i1 < i0 or j1 < j0:
        return None
    d = (bz - cz) * (ax - cx) + (cx - bx) * (az - cz)
    if abs(d) < 1e-9:
        return None
    PX, PZ = np.meshgrid(x0 + (np.arange(i0, i1 + 1) + 0.5) * cs, z0 + (np.arange(j0, j1 + 1) + 0.5) * cs, indexing="ij")
    l1 = ((bz - cz) * (PX - cx) + (cx - bx) * (PZ - cz)) / d
    l2 = ((cz - az) * (PX - cx) + (ax - cx) * (PZ - cz)) / d
    l3 = 1.0 - l1 - l2
    m = (l1 >= 0) & (l2 >= 0) & (l3 >= 0)
    if not m.any():
        return None
    ii, jj = np.nonzero(m)
    y = (l1 * p0[1] + l2 * p1[1] + l3 * p2[1])[ii, jj]
    return ii + i0, jj + j0, y


def _close_plan_gaps(pos, tris, steep, add, st, hole_max_area, walls=(), weld_digits=3, max_cells=8.0e6):
    """Seen from above the terrain must have no see-through spots (a one-sided editor / height sampler shows them as
    holes). 1) put back dropped 60-87 degree slopes that cover an uncovered spot; 2) patch what is still an enclosed hole."""
    import numpy as np
    from collections import deque
    P = np.array([pos[i] for t in tris for i in t]).reshape(-1, 3, 3)
    mn = P.reshape(-1, 3).min(0); mx = P.reshape(-1, 3).max(0)
    span = (mx[0] - mn[0]) * (mx[2] - mn[2])
    cs = max(1.0, math.sqrt(span / max_cells))
    x0, z0 = mn[0] - 2 * cs, mn[2] - 2 * cs
    nx, nz = int((mx[0] - x0) / cs) + 3, int((mx[2] - z0) / cs) + 3
    cov = np.zeros((nx, nz), bool); H = np.full((nx, nz), -1e9, np.float32)
    for a, b, c in tris:
        r = _tri_cells(pos[a], pos[b], pos[c], x0, z0, nx, nz, cs)
        if r is not None:
            ii, jj, y = r; cov[ii, jj] = True; H[ii, jj] = np.maximum(H[ii, jj], y)
    # 0) banks: connected groups of dropped steep faces that touch kept ground at two different heights (a cliff
    # step, a ditch side) are the missing link between a low and a high surface - without them the gap shows as a hole
    # when seen from the side. Needles and thorns touch the ground at one level only, so they stay out.
    if walls:
        def key(p):
            return (round(p[0], weld_digits), round(p[1], weld_digits), round(p[2], weld_digits))
        used = {key(pos[i]) for t in tris for i in t}
        par = {}

        def find(x):
            par.setdefault(x, x)
            while par[x] != x:
                par[x] = par[par[x]]; x = par[x]
            return x
        wk = [tuple(key(p) for p in w) for w in walls]
        for k0, k1, k2 in wk:
            par[find(k0)] = find(k1); par[find(k1)] = find(k2)
        groups = {}
        for wi, ks in enumerate(wk):
            groups.setdefault(find(ks[0]), []).append(wi)

        def hgt(x, z):
            i, j = int((x - x0) / cs), int((z - z0) / cs)
            return float(H[i, j]) if 0 <= i < nx and 0 <= j < nz and cov[i, j] else None
        for ws in groups.values():
            contacts = {k for wi in ws for k in wk[wi] if k in used}
            if len(contacts) < 3 or len(ws) > 600:
                continue
            ys = [k[1] for k in contacts]
            if max(ys) - min(ys) < 0.4:
                continue
            for wi in ws:
                p0, p1, p2 = walls[wi]
                e1 = (p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]); e2 = (p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2])
                nxv, nzv = e1[1] * e2[2] - e1[2] * e2[1], e1[0] * e2[1] - e1[1] * e2[0]     # horizontal part of the normal
                hl = math.hypot(nxv, nzv)
                flip = False
                if hl > 1e-9:
                    cx, cz = (p0[0] + p1[0] + p2[0]) / 3.0, (p0[2] + p1[2] + p2[2]) / 3.0
                    ha = hgt(cx + 1.5 * cs * nxv / hl, cz + 1.5 * cs * nzv / hl)
                    hb = hgt(cx - 1.5 * cs * nxv / hl, cz - 1.5 * cs * nzv / hl)
                    if ha is not None and hb is not None and abs(ha - hb) > 0.05:
                        flip = ha > hb        # face the LOWER side: flip when the normal points at the higher side
                if add(p0, p1, p2, "bank", force=True, flip=flip):
                    st["restored_banks"] += 1
    # 1) steep slopes that close a gap
    for p0, p1, p2 in steep:
        r = _tri_cells(p0, p1, p2, x0, z0, nx, nz, cs)
        if r is None:
            continue
        ii, jj, y = r
        new = ~cov[ii, jj]
        if new.any() and add_force(add, p0, p1, p2):
            st["restored_slopes"] += 1
            cov[ii, jj] = True; H[ii[new], jj[new]] = y[new]
    _patch_enclosed(cov, H, x0, z0, cs, add, st, hole_max_area)


def _patch_enclosed(cov, H, x0, z0, cs, add, st, hole_max_area, window=None, widen=False, sink=0.0,
                    key_n="patched_holes", key_m2="patched_hole_m2", key_big="holes_left_large", relax=120, merge_max=1):
    """Patch every enclosed uncovered spot of a plan-view raster (cov = covered, H = surface height).
    window = (i0, i1, j0, j1): only holes whose centre lies in that cell range are handled (tile overlap).
    widen: also cover the covered cells touching the hole, so sub-cell slivers at its edge are closed too.
    sink: patch vertices are put this far below the surface (keeps overlaps from z-fighting)."""
    import numpy as np
    from collections import deque
    nx, nz = cov.shape
    # 2) enclosed holes. "Outside" = open uncovered space reachable from the grid border through openings at least
    # 3 cells wide; hair-line cracks that only lead to the outside do not count as a way out, so they get patched.
    def nb8(a, op):
        r = a.copy()
        for da, db in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (1, -1), (-1, 1), (-1, -1)):
            sh = np.roll(np.roll(a, da, 0), db, 1)
            r = (r | sh) if op == "or" else (r & sh)
        return r
    unc = ~cov
    core = nb8(unc, "and")                                 # uncovered cells with an all-uncovered 8-neighbourhood
    outside = np.zeros_like(core)
    dq = deque()
    for i in range(nx):
        for j in (0, nz - 1):
            if core[i, j] and not outside[i, j]:
                outside[i, j] = True; dq.append((i, j))
    for j in range(nz):
        for i in (0, nx - 1):
            if core[i, j] and not outside[i, j]:
                outside[i, j] = True; dq.append((i, j))
    while dq:
        i, j = dq.popleft()
        for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if 0 <= a < nx and 0 <= b < nz and core[a, b] and not outside[a, b]:
                outside[a, b] = True; dq.append((a, b))
    outside = nb8(nb8(outside, "or"), "or") & unc          # give the open space back its 2-cell rim
    inner = unc & ~outside
    seen = np.zeros_like(inner)
    ci, cj = np.nonzero(inner)
    for i0, j0 in zip(ci.tolist(), cj.tolist()):
        if seen[i0, j0]:
            continue
        comp = [(i0, j0)]; seen[i0, j0] = True; k = 0; edge = False
        while k < len(comp):
            i, j = comp[k]; k += 1
            for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
                if not (0 <= a < nx and 0 <= b < nz):
                    edge = True; continue
                if inner[a, b] and not seen[a, b]:
                    seen[a, b] = True; comp.append((a, b))
        if edge:
            continue                                  # runs off the raster: not an enclosed hole
        area = len(comp) * cs * cs
        arr = np.array(comp)
        ia0, ia1 = arr[:, 0].min() - 1, arr[:, 0].max() + 1; ja0, ja1 = arr[:, 1].min() - 1, arr[:, 1].max() + 1
        ia0 = max(ia0, 0); ja0 = max(ja0, 0); ia1 = min(ia1, nx - 1); ja1 = min(ja1, nz - 1)
        hole = np.zeros((ia1 - ia0 + 1, ja1 - ja0 + 1), bool); hole[arr[:, 0] - ia0, arr[:, 1] - ja0] = True
        known = cov[ia0:ia1 + 1, ja0:ja1 + 1] & ~hole
        ring = np.zeros_like(hole)                      # covered cells touching the hole
        for da, db in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (1, -1), (-1, 1), (-1, -1)):
            sh = np.roll(np.roll(hole, da, 0), db, 1); ring |= sh & known
        if not ring.any():
            continue
        hv = H[ia0:ia1 + 1, ja0:ja1 + 1][ring]
        if window is not None:
            ci0, cj0 = arr.mean(0)
            if not (window[0] <= ci0 < window[1] and window[2] <= cj0 < window[3]):
                continue
        if area > hole_max_area or hv.max() - hv.min() > 8.0:
            st[key_big] += 1; continue       # real pit / pond / big opening: leave it
        val = np.where(known, H[ia0:ia1 + 1, ja0:ja1 + 1], hv.mean())
        for _ in range(relax):                            # smooth the hole surface from its rim
            nb = (np.roll(val, 1, 0) + np.roll(val, -1, 0) + np.roll(val, 1, 1) + np.roll(val, -1, 1)) / 4.0
            val = np.where(hole, nb, val)
        use = hole | ring | known
        quad = (hole | ring) if widen else hole
        # one quad per hole cell; corner height = mean of the 4 cells around the corner that have a value
        def corner(ci_, cj_):
            vs = [val[a, b] for a in (ci_ - 1, ci_) for b in (cj_ - 1, cj_)
                  if 0 <= a < val.shape[0] and 0 <= b < val.shape[1] and use[a, b]]
            return sum(vs) / len(vs)
        cache = {}
        def vert(ci_, cj_):
            if (ci_, cj_) not in cache:
                cache[(ci_, cj_)] = (x0 + (ia0 + ci_) * cs, corner(ci_, cj_) - sink, z0 + (ja0 + cj_) * cs)
            return cache[(ci_, cj_)]
        if merge_max > 1:
            # greedy merge of the hole cells into rectangles (up to merge_max cells a side): a handful of big
            # triangles instead of two per 12 cm cell, which in an editor looks like a black knot of edges
            done = np.zeros_like(quad)
            for a0, b0 in np.argwhere(quad).tolist():
                if done[a0, b0]:
                    continue
                b1 = b0
                while b1 + 1 < quad.shape[1] and b1 + 1 - b0 < merge_max - 1 and quad[a0, b1 + 1] and not done[a0, b1 + 1]:
                    b1 += 1
                a1 = a0
                while a1 + 1 < quad.shape[0] and a1 + 1 - a0 < merge_max - 1 and quad[a1 + 1, b0:b1 + 1].all() \
                        and not done[a1 + 1, b0:b1 + 1].any():
                    a1 += 1
                done[a0:a1 + 1, b0:b1 + 1] = True
                q = (vert(a0, b0), vert(a1 + 1, b0), vert(a1 + 1, b1 + 1), vert(a0, b1 + 1))
                add_force(add, q[0], q[3], q[2]); add_force(add, q[0], q[2], q[1])
        else:
            for a, b in np.argwhere(quad).tolist():
                q = (vert(a, b), vert(a + 1, b), vert(a + 1, b + 1), vert(a, b + 1))
                add_force(add, q[0], q[3], q[2]); add_force(add, q[0], q[2], q[1])
        st[key_n] += 1; st[key_m2] += round(area, 2)


def add_force(add, p0, p1, p2):
    """add() without the steep-slope rejection (these triangles were chosen on purpose)."""
    return add(p0, p1, p2, "gap", force=True)


# ------------------------------------------------------------------------------------------- heightfield terrain
def _take(A, d, axis):
    import numpy as np
    n = A.shape[axis]
    return A.take(np.clip(np.arange(n) + d, 0, n - 1), axis=axis)


def _minmax(A, r, op):
    import numpy as np
    f = np.minimum if op == "min" else np.maximum
    for axis in (0, 1):
        B = A
        for d in range(1, r + 1):
            B = f(B, f(_take(A, d, axis), _take(A, -d, axis)))
        A = B
    return A


def _blur(A):
    B = 0.25 * _take(A, -1, 0) + 0.5 * A + 0.25 * _take(A, 1, 0)
    return 0.25 * _take(B, -1, 1) + 0.5 * B + 0.25 * _take(B, 1, 1)


def _median3(A):
    import numpy as np
    st = np.stack([_take(_take(A, dy, 0), dx, 1) for dy in (-1, 0, 1) for dx in (-1, 0, 1)])
    return np.median(st, axis=0).astype(A.dtype)


def _fill_unknown(val, known):
    """Fill unknown cells by multi-scale averaging of the known ones (no holes, smooth extrapolation)."""
    import numpy as np
    if known.all():
        return val
    if not known.any():
        return np.zeros_like(val)
    h, w = val.shape
    if min(h, w) <= 2:
        out = val.copy(); out[~known] = val[known].mean(); return out
    ph, pw = h % 2, w % 2
    v = np.pad(np.where(known, val, 0), ((0, ph), (0, pw))); k = np.pad(known, ((0, ph), (0, pw))).astype(val.dtype)
    s2 = v[0::2, 0::2] + v[1::2, 0::2] + v[0::2, 1::2] + v[1::2, 1::2]
    c2 = k[0::2, 0::2] + k[1::2, 0::2] + k[0::2, 1::2] + k[1::2, 1::2]
    known2 = c2 > 0
    up = np.repeat(np.repeat(_fill_unknown(np.where(known2, s2 / np.maximum(c2, 1), 0).astype(val.dtype), known2), 2, 0), 2, 1)[:h, :w]
    out = np.where(known, val, up)
    for _ in range(6):                                   # relax the filled cells a little
        nb = 0.25 * (_take(out, 1, 0) + _take(out, -1, 0) + _take(out, 1, 1) + _take(out, -1, 1))
        out = np.where(known, val, nb)
    return out


def heightfield_terrain(pos, tris, colobj=None, grid_k=11, max_triangles=150000, ridge_m=4.0, near_m=40.0,
                        far_factor=3.0, st=None, slope_deg=0.0, smooth_passes=0, max_move=1.0):
    """Re-mesh the ground as ONE continuous height surface (what the Wreckfest terrain really is):
       top surface of the extracted ground -> fill every uncovered spot -> remove 1-cell spikes -> shave ridges
       narrower than ridge_m -> light smoothing -> adaptive crack-free triangulation (RTIN) within a triangle budget.
       Result: no holes, no overhangs ('porches'), no floating pieces, no needles. Bridges / overpasses are flattened.
       -> pos, tris, stats"""
    import numpy as np
    P = np.array(pos, np.float64); Tr = np.array(tris, np.int64)
    mn, mx = P.min(0), P.max(0)
    n_tiles = 2 ** grid_k; N = n_tiles + 1
    side = max(mx[0] - mn[0], mx[2] - mn[2]) + 8.0
    cs = max(1.0, side / (n_tiles - 4))
    x0 = (mn[0] + mx[0]) / 2 - cs * n_tiles / 2; z0 = (mn[2] + mx[2]) / 2 - cs * n_tiles / 2
    ox, oz = x0 - 0.5 * cs, z0 - 0.5 * cs                     # so that "cell centres" of _tri_cells sit on grid vertices
    H = np.full((N, N), -1e9, np.float32)                     # [z, x]

    def rasterise(V, T, into, need_up=False):
        for a, b, c in T:
            r = _tri_cells(V[a], V[b], V[c], ox, oz, N, N, cs)
            if r is not None:
                ii, jj, y = r
                into[jj, ii] = np.maximum(into[jj, ii], y)
    rasterise(P, Tr, H)
    known = H > -1e8
    n_src = int(known.sum())
    scol = None
    if colobj is not None:
        Vc, groups = wf.read_obj_groups(colobj)
        Vc = np.array(Vc, np.float64)
        Tc = [t for g, ts in groups.items() if g.startswith("terrain") for t in ts]
        Hc = np.full((N, N), -1e9, np.float32)
        rasterise(Vc, Tc, Hc)
        scol = Hc > -1e8
        fillc = ~known & scol
        H = np.where(fillc, Hc, H); known = known | scol
        st and st.update(hf_filled_from_collision=int(fillc.sum()))
    src = np.where(known, H, np.float32(0))
    Hf = _fill_unknown(np.where(known, H, np.float32(0)).astype(np.float32), known).astype(np.float32)
    n_unknown = int((~known).sum())
    Hd = _median3(Hf)                                          # kills single-cell spikes / pits
    if ridge_m > 0:
        r = max(1, int(round(ridge_m / 2.0 / cs)))
        Hd = _minmax(_minmax(Hd, r, "min"), r, "max")         # opening: removes ridges / posts narrower than ~ridge_m
    # near the drivable surface smooth lightly, elsewhere more
    near = np.zeros((N, N), bool)
    if scol is not None:
        f = 8
        m = np.pad(scol, ((0, (-N) % f), (0, (-N) % f)))
        m = m.reshape(m.shape[0] // f, f, m.shape[1] // f, f).any(axis=(1, 3))
        m = _minmax(m.astype(np.uint8), max(1, int(math.ceil(near_m / (cs * f)))), "max").astype(bool)
        near = np.repeat(np.repeat(m, f, 0), f, 1)[:N, :N]
    B1 = _blur(Hd); B2 = _blur(B1)
    Hs = np.where(near, Hd, B2).astype(np.float32) if scol is not None else B2.astype(np.float32)   # drivable area: no blur
    if slope_deg and slope_deg > 0:
        # turn every step into a ramp no steeper than slope_deg: raise the low side and lower the high side equally
        g = math.tan(math.radians(slope_deg)); H0 = Hs.astype(np.float32)
        Hl = H0.copy(); Hu = H0.copy(); sh = [(1, 0, cs), (-1, 0, cs), (0, 1, cs), (0, -1, cs)]
        for it in range(40):
            ch = False
            for dy, dx, d in sh:
                a = _take(_take(Hl, dy, 0), dx, 1) - g * d; m = a > Hl + 1e-4
                if m.any(): Hl = np.where(m, a, Hl); ch = True
                b = _take(_take(Hu, dy, 0), dx, 1) + g * d; m = b < Hu - 1e-4
                if m.any(): Hu = np.where(m, b, Hu); ch = True
            if not ch: break
        mv = np.clip(0.5 * (Hl + Hu) - H0, -max_move, max_move)
        Hs = (H0 + mv).astype(np.float32)
        st is not None and st.update(hf_slope_deg=slope_deg, hf_ramped_cells=int((np.abs(mv) > 0.02).sum()))
    for _ in range(int(smooth_passes)):
        Bs = _blur(Hs); Hs = np.where(np.abs(Bs - Hs) < 0.6, Bs, Hs).astype(np.float32)
    dev = np.abs(Hs - src)[known]
    wmap = np.where(near, 1.0, far_factor).astype(np.float32) if scol is not None else np.ones((N, N), np.float32)
    hts = Hs.ravel(); wf_ = wmap.ravel()

    # ---- RTIN error map (right-triangulated irregular network): crack-free by construction
    T = n_tiles
    ax = np.array([0, T], np.int32); ay = np.array([0, T], np.int32); bx = np.array([T, 0], np.int32); by = np.array([T, 0], np.int32)
    levels = []
    for _lv in range(2 * grid_k):
        levels.append((ax.astype(np.uint16), ay.astype(np.uint16), bx.astype(np.uint16), by.astype(np.uint16)))
        mxx = (ax + bx) >> 1; myy = (ay + by) >> 1
        cx = mxx + myy - ay; cy = myy + ax - mxx
        ax, ay, bx, by = np.concatenate([cx, bx]), np.concatenate([cy, by]), np.concatenate([ax, cx]), np.concatenate([ay, cy])
    errors = np.zeros(N * N, np.float32)
    for L in range(2 * grid_k - 1, -1, -1):
        ax, ay, bx, by = (a.astype(np.int64) for a in levels[L])
        mxx = (ax + bx) >> 1; myy = (ay + by) >> 1
        cx = mxx + myy - ay; cy = myy + ax - mxx
        midi = myy * N + mxx
        me = np.abs((hts[ay * N + ax] + hts[by * N + bx]) * 0.5 - hts[midi]) / wf_[midi]
        if L < 2 * grid_k - 1:
            li = ((ay + cy) >> 1) * N + ((ax + cx) >> 1); ri = ((by + cy) >> 1) * N + ((bx + cx) >> 1)
            me = np.maximum(me, np.maximum(errors[li], errors[ri]))
        order = np.argsort(me, kind="stable")
        errors[midi[order]] = me[order]                        # equal midpoints: the largest value is written last
    levels = None

    def mesh(tol):
        out = []
        stack = [(T, T, 0, 0, 0, T), (0, 0, T, T, T, 0)]
        err = errors
        while stack:
            a_x, a_y, b_x, b_y, c_x, c_y = stack.pop()
            m_x = (a_x + b_x) >> 1; m_y = (a_y + b_y) >> 1
            if abs(a_x - c_x) + abs(a_y - c_y) > 1 and err[m_y * N + m_x] > tol:
                stack.append((b_x, b_y, c_x, c_y, m_x, m_y)); stack.append((c_x, c_y, a_x, a_y, m_x, m_y))
            else:
                out.append((a_x, a_y, b_x, b_y, c_x, c_y))
        return out
    lo, hi = 0.005, float(errors.max()) + 1e-3
    best = mesh(hi)
    for _ in range(14):                                         # smallest tolerance that stays within the budget
        mid = math.sqrt(lo * hi)
        cand = mesh(mid)
        if len(cand) <= max_triangles:
            best, hi = cand, mid
        else:
            lo = mid
    tol = hi
    A = np.array(best, np.int64).reshape(-1, 3, 2)              # (tri, corner, (x, y))
    # keep only what lies over the real data (the grid is a bigger square)
    keep = ((A[:, :, 0].max(1) * cs + x0 >= mn[0] - 2 * cs) & (A[:, :, 0].min(1) * cs + x0 <= mx[0] + 2 * cs) &
            (A[:, :, 1].max(1) * cs + z0 >= mn[2] - 2 * cs) & (A[:, :, 1].min(1) * cs + z0 <= mx[2] + 2 * cs))
    A = A[keep]
    vid = A[:, :, 1] * N + A[:, :, 0]
    uniq, inv = np.unique(vid.ravel(), return_inverse=True)
    vx = (uniq % N) * cs + x0; vz = (uniq // N) * cs + z0; vy = hts[uniq].astype(np.float64)
    new_pos = np.stack([vx, vy, vz], 1)
    new_tris = inv.reshape(-1, 3)
    p0, p1, p2 = new_pos[new_tris[:, 0]], new_pos[new_tris[:, 1]], new_pos[new_tris[:, 2]]
    ny = (p1[:, 2] - p0[:, 2]) * (p2[:, 0] - p0[:, 0]) - (p1[:, 0] - p0[:, 0]) * (p2[:, 2] - p0[:, 2])
    flip = ny < 0
    new_tris[flip] = new_tris[flip][:, [0, 2, 1]]
    info = dict(heightfield=True, hf_cell_m=round(cs, 3), hf_grid=int(N), hf_tolerance_m=round(float(tol), 3),
                hf_triangles=int(len(new_tris)), hf_known_cells=n_src, hf_unknown_cells_filled=n_unknown,
                hf_ridge_m=ridge_m, hf_dev_median_m=round(float(np.median(dev)), 3),
                hf_dev_p99_m=round(float(np.percentile(dev, 99)), 3), hf_dev_max_m=round(float(dev.max()), 2))
    return [tuple(p) for p in new_pos.tolist()], [tuple(t) for t in new_tris.tolist()], info



def _clean_pieces(pos, tris, add, st, hover_clear=0.8, hover_max_area=80.0, fold_deg=140.0, fold_max_area=40.0,
                  skirt_max=14.0, reach=3.0, shelf_clear=2.5, shelf_max_area=2500.0, lip_max=0.0):
    """Tidy the pieced-together ground WITHOUT changing its shape:
       1. tabs: small triangles hovering above another ground surface (spikes / floating slivers) are deleted
       2. wedges: small triangles folded back sharply against their neighbours are deleted
       3. gaps: every open edge that leads to nothing is closed - by a skirt down (or up) to the surface it hangs over, or
          by a bridge to the surface just beyond it (<= `reach` m). Outer map border edges are left alone.
       tris is edited in place (same list object that add() appends to)."""
    import numpy as np
    st.update(clean_tabs_removed=0, clean_wedges_removed=0, clean_skirts=0, clean_bridges=0, clean_gaps_left=0)

    def area_n(t):
        p0, p1, p2 = (pos[i] for i in t)
        e1 = (p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]); e2 = (p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2])
        n = (e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0])
        L = math.sqrt(n[0] ** 2 + n[1] ** 2 + n[2] ** 2)
        return 0.5 * L, ((n[0] / L, n[1] / L, n[2] / L) if L > 1e-12 else (0.0, 1.0, 0.0))

    # ---- 1. hovering tabs: small triangles that hover above another ground surface AND hang on by one edge or less
    # (a berm / rim that hovers above the floor is joined to its neighbours on several sides and is kept)
    grid = _HeightGrid(pos, tris)
    drop = set()

    def shared_edges(alive):
        cnt = {}
        for ti in alive:
            t = tris[ti]
            for u, v in ((t[0], t[1]), (t[1], t[2]), (t[2], t[0])):
                cnt.setdefault((min(u, v), max(u, v)), []).append(ti)
        n = {ti: 0 for ti in alive}
        for ts in cnt.values():
            if len(ts) >= 2:
                for ti in ts:
                    n[ti] += 1
        return n
    hovering = set()
    for ti, t in enumerate(tris):
        ar, nrm = area_n(t)
        if ar > hover_max_area or abs(nrm[1]) < 0.5:
            continue
        p = [pos[i] for i in t]
        cx, cy, cz = [sum(q[k] for q in p) / 3.0 for k in range(3)]
        pts = [(cx, cz, cy)] + [(cx + 0.8 * (q[0] - cx), cz + 0.8 * (q[2] - cz), cy + 0.8 * (q[1] - cy)) for q in p]
        if all(any(tj != ti and cy_ - skirt_max < y < cy_ - hover_clear for tj, y in grid.at(px, pz)) for px, pz, cy_ in pts):
            hovering.add(ti)
    alive = set(range(len(tris)))
    for _round in range(4):                                   # peel dangling tabs, then what hung on them
        nb = shared_edges(alive)
        gone = {ti for ti in hovering if ti in alive and nb[ti] <= 1}
        if not gone:
            break
        drop |= gone; alive -= gone
    st["clean_tabs_removed"] = len(drop)
    # shelves / porches: pieces that hover well above ground that lies right under them (overhangs), up to shelf_max_area
    shelf = set()
    for ti, t in enumerate(tris):
        if ti in drop:
            continue
        p = [pos[i] for i in t]
        cx, cy, cz = [sum(q[k] for q in p) / 3.0 for k in range(3)]
        pts = [(cx, cz, cy)] + [(cx + 0.8 * (q[0] - cx), cz + 0.8 * (q[2] - cz), cy + 0.8 * (q[1] - cy)) for q in p]
        if all(any(tj != ti and cy_ - 40.0 < y < cy_ - shelf_clear for tj, y in grid.at(px, pz)) for px, pz, cy_ in pts):
            shelf.add(ti)
    if shelf:
        par = {}

        def fnd(x):
            par.setdefault(x, x)
            while par[x] != x:
                par[x] = par[par[x]]; x = par[x]
            return x
        for ti in shelf:
            a, b, c = tris[ti]; par[fnd(a)] = fnd(b); par[fnd(b)] = fnd(c)
        comp = {}
        for ti in shelf:
            comp.setdefault(fnd(tris[ti][0]), []).append(ti)
        for ts in comp.values():
            if sum(area_n(tris[t])[0] for t in ts) <= shelf_max_area:
                drop.update(ts); st["clean_shelf_tris"] = st.get("clean_shelf_tris", 0) + len(ts)
    # ---- 2. folded wedges
    e2t = {}
    for ti, t in enumerate(tris):
        for u, v in ((t[0], t[1]), (t[1], t[2]), (t[2], t[0])):
            e2t.setdefault((min(u, v), max(u, v)), []).append(ti)
    nrm_c = {}
    for ti, t in enumerate(tris):
        nrm_c[ti] = area_n(t)
    cosf = math.cos(math.radians(fold_deg))
    wedge = set()
    for ts in e2t.values():
        if len(ts) == 2 and ts[0] not in drop and ts[1] not in drop:
            a, b = ts
            if sum(x * y for x, y in zip(nrm_c[a][1], nrm_c[b][1])) < cosf:
                for t_ in (a, b):
                    if nrm_c[t_][0] <= fold_max_area:
                        wedge.add(t_)
    st["clean_wedges_removed"] = len(wedge)
    drop |= wedge
    if drop:
        tris[:] = [t for i, t in enumerate(tris) if i not in drop]

    # ---- 2b. lips: a wall that stands up above the ground right behind it is cut down to that ground (sharp thin ridges)
    inc = {}
    for ti, t in enumerate(tris):
        for i in t:
            inc.setdefault(i, []).append(ti)
    grid = _HeightGrid(pos, tris)
    nrm_all = {ti: area_n(t)[1] for ti, t in enumerate(tris)}
    moved = {}
    for vi, ts in inc.items():
        if not all(abs(nrm_all[t][1]) < 0.5 for t in ts):
            continue                                           # only vertices that belong to walls alone
        vx, vy, vz = pos[vi]
        best = None
        for dx, dz in (() if lip_max <= 0 else ((1.5, 0), (-1.5, 0), (0, 1.5), (0, -1.5), (1.1, 1.1), (-1.1, 1.1), (1.1, -1.1), (-1.1, -1.1), (0, 0))):
            for tj, y in grid.at(vx + dx, vz + dz):
                if tj in ts or abs(nrm_all[tj][1]) < 0.5:
                    continue
                if vy - lip_max <= y <= vy - 0.3 and (best is None or y > best):
                    best = y
        if best is not None:
            moved[vi] = best
    for vi, y in moved.items():
        pos[vi] = (pos[vi][0], y, pos[vi][2])
    st["clean_lip_vertices"] = len(moved)
    # triangles that collapsed flat / degenerate after trimming
    keep = [t for t in tris if area_n(t)[0] > 1e-4]
    st["clean_collapsed"] = len(tris) - len(keep)
    tris[:] = keep

    # ---- 3. open edges that lead to nothing
    grid = _HeightGrid(pos, tris)
    e2t = {}
    for ti, t in enumerate(tris):
        for k in range(3):
            u, v, w = t[k], t[(k + 1) % 3], t[(k + 2) % 3]
            e2t.setdefault((min(u, v), max(u, v)), []).append((ti, w))
    todo = []
    for (u, v), lst in e2t.items():
        if len(lst) != 1:
            continue
        ti, w = lst[0]
        A, B, Cc = pos[u], pos[v], pos[w]
        ex, ez = B[0] - A[0], B[2] - A[2]
        L = math.hypot(ex, ez)
        if L < 0.05:
            continue                                       # vertical edge: its two ends are handled through their neighbours
        nx_, nz_ = -ez / L, ex / L
        if (Cc[0] - A[0]) * nx_ + (Cc[2] - A[2]) * nz_ > 0:
            nx_, nz_ = -nx_, -nz_                          # point away from the triangle
        todo.append((ti, A, B, nx_, nz_, L))

    def surf(x, z, ref, skip, lo, hi):
        """heights of OTHER ground at (x, z) within [ref-lo, ref+hi]"""
        return [y for tj, y in grid.at(x, z) if tj != skip and ref - lo <= y <= ref + hi]

    new_tris = []
    for ti, A, B, nx_, nz_, L in todo:
        mx_, my_, mz_ = (A[0] + B[0]) / 2, (A[1] + B[1]) / 2, (A[2] + B[2]) / 2
        if surf(mx_ + nx_ * 0.03, mz_ + nz_ * 0.03, my_, ti, 0.35 + 0.02 * abs(B[1] - A[1]), 0.35 + 0.02 * abs(B[1] - A[1])):
            continue                                       # something is right there: no gap
        quad = None
        below = surf(mx_, mz_, my_, ti, skirt_max, -0.3)   # other ground under the edge
        above = surf(mx_, mz_, my_, ti, -0.3, skirt_max)   # ... or over it
        if below or above:
            def tgt(P_):
                hb = surf(P_[0], P_[2], P_[1], ti, skirt_max, -0.1); ha = surf(P_[0], P_[2], P_[1], ti, -0.1, skirt_max)
                c = (max(hb) if hb else None) if (hb or not ha) else min(ha)
                if c is None:
                    c = max(below) if below else min(above)
                return (P_[0], c, P_[2])
            quad = (A, B, tgt(B), tgt(A)); kind = "skirt"
        else:
            hit = None
            d = 0.25
            while d <= reach + 1e-9:
                hs = surf(mx_ + nx_ * d, mz_ + nz_ * d, my_, ti, 2.5, 2.5)
                if hs:
                    hit = (d, min(hs, key=lambda y: abs(y - my_))); break
                d += 0.25
            if hit is not None:
                def far(P_):
                    x, z = P_[0] + nx_ * hit[0], P_[2] + nz_ * hit[0]
                    hs2 = surf(x, z, hit[1], ti, 1.5, 1.5)
                    return (x, (min(hs2, key=lambda y: abs(y - hit[1])) if hs2 else hit[1]), z)
                quad = (A, B, far(B), far(A)); kind = "bridge"
        if quad is None:
            st["clean_gaps_left"] += 1
            continue
        new_tris.append((quad, nx_, nz_, kind))
    for (q0, q1, q2, q3), nx_, nz_, kind in new_tris:
        for tri in ((q0, q1, q2), (q0, q2, q3)):
            a_, b_, c_ = tri
            e1 = (b_[0] - a_[0], b_[1] - a_[1], b_[2] - a_[2]); e2 = (c_[0] - a_[0], c_[1] - a_[1], c_[2] - a_[2])
            n = (e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0])
            flip = (n[0] * nx_ + n[2] * nz_ + 0.3 * n[1]) < 0
            if add(a_, b_, c_, kind, force=True, flip=flip):
                st["clean_skirts" if kind == "skirt" else "clean_bridges"] += 1




def _trim_wall_tops(pos, tris, st, cs=0.5, ring_in=1.0, ring_out=4.0, min_over=0.3, max_over=6.0, steep_deg=70.0,
                    flat_deg=60.0, max_cells=2.5e7):
    """Thin walls and fins that stand up above the ground right behind them (the 'comb' on a bowl rim, a rim lip) are
    cut down to that ground. Only the HEIGHT of a wall-top vertex changes - never its x/z - so the terrain seen
    from above keeps exactly the same coverage and no new hole can appear. Vertices are only touched when ground
    surrounds them on (nearly) all sides, so outer map-border walls are left alone."""
    import numpy as np
    P = np.array([pos[i] for t in tris for i in t], float).reshape(-1, 3, 3)
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); L = np.linalg.norm(n, axis=1) + 1e-12
    ang = np.degrees(np.arccos(np.clip(np.abs(n[:, 1]) / L, 0, 1)))
    T = np.array(tris)
    steep_v = np.unique(T[ang > steep_deg].ravel())
    if len(steep_v) == 0:
        return 0
    mn = P.reshape(-1, 3).min(0); mx = P.reshape(-1, 3).max(0)
    cs = max(cs, math.sqrt((mx[0] - mn[0]) * (mx[2] - mn[2]) / max_cells))
    x0, z0 = mn[0] - 6, mn[2] - 6
    nx, nz = int((mx[0] - x0) / cs) + 14, int((mx[2] - z0) / cs) + 14
    H = np.full((nx, nz), -1e9, np.float32)
    for k in np.nonzero(ang < flat_deg)[0]:
        r = _tri_cells(P[k, 0], P[k, 1], P[k, 2], x0, z0, nx, nz, cs)
        if r is not None:
            ii, jj, y = r; H[ii, jj] = np.maximum(H[ii, jj], y)
    R = int(round(ring_out / cs))
    a, b = np.meshgrid(np.arange(-R, R + 1), np.arange(-R, R + 1), indexing="ij")
    rr = np.hypot(a, b) * cs
    off = np.argwhere((rr >= ring_in) & (rr <= ring_out)) - R
    new = {}
    for v in steep_v.tolist():
        x, y, z = pos[v]
        i, j = int((x - x0) / cs), int((z - z0) / cs)
        ii, jj = off[:, 0] + i, off[:, 1] + j
        ok = (ii >= 0) & (ii < nx) & (jj >= 0) & (jj < nz)
        if not ok.all():
            continue
        h = H[ii, jj]; h = h[h > -1e8]
        if len(h) < 0.8 * len(off):
            continue
        top = float(h.max())
        if min_over < y - top <= max_over:
            new[v] = top
    for v, top in new.items():
        pos[v] = (pos[v][0], top, pos[v][2])
    st["ridge_tops_lowered"] = len(new)
    return len(new)


def _patch_fine_holes(pos, tris, add, st, cs=0.125, tile=128.0, margin=8.0, hole_max_area=60.0, sink=0.02):
    """Second, much finer look for see-through spots (0.125 m cells, tile by tile): anything the 1 m pass could not
    resolve - gaps a few decimetres to a couple of metres wide between big triangles - gets covered."""
    import numpy as np
    P = np.array([pos[i] for t in tris for i in t], float).reshape(-1, 3, 3)
    mn = P.reshape(-1, 3).min(0); mx = P.reshape(-1, 3).max(0)
    bx0 = P[:, :, 0].min(1); bx1 = P[:, :, 0].max(1); bz0 = P[:, :, 2].min(1); bz1 = P[:, :, 2].max(1)
    tx = mn[0]
    while tx < mx[0]:
        tz = mn[2]
        while tz < mx[2]:
            wx0, wz0 = tx - margin, tz - margin
            w = tile + 2 * margin
            sel = np.nonzero((bx1 >= wx0) & (bx0 <= wx0 + w) & (bz1 >= wz0) & (bz0 <= wz0 + w))[0]
            if len(sel):
                nx = nz = int(w / cs) + 2
                cov = np.zeros((nx, nz), bool); H = np.full((nx, nz), -1e9, np.float32)
                for k in sel.tolist():
                    r = _tri_cells(P[k, 0], P[k, 1], P[k, 2], wx0, wz0, nx, nz, cs)
                    if r is not None:
                        ii, jj, y = r; cov[ii, jj] = True; H[ii, jj] = np.maximum(H[ii, jj], y)
                if not cov.any():
                    tz += tile; continue
                c0 = int(margin / cs); c1 = int((margin + tile) / cs)
                _patch_enclosed(cov, H, wx0, wz0, cs, add, st, hole_max_area, window=(c0, c1, c0, c1), widen=True,
                                sink=sink, key_n="fine_holes", key_m2="fine_hole_m2", key_big="fine_holes_left_large",
                                relax=300, merge_max=8)
            tz += tile
        tx += tile



def _ramp_steps(pos, tris, add, st, scol=None, cs=0.5, min_step=0.5, max_step=10.0, small_lo=0.03, w_min=1.0, w_max=3.0, probe=0.6,
                max_cells=2.5e7):
    """Stair steps: the edge of a higher ground level that ends in mid-air above a lower level (nothing joins them, so
    from the side there is a gap and in the 3D view a terrace). Every such edge gets a ramp strip down onto the
    lower surface (as wide as the drop, 1-3 m), so the ground reads as one continuous slope. Rules that keep it safe:
    only edges with real ground on both sides, only ramps that end on existing ground, only drops of 0.5 m or more
    (kerbs and road crowns are left alone). Ramp vertices are shared between neighbouring strips, so the strips close up along the edge."""
    import numpy as np
    from collections import Counter
    P = np.array([pos[i] for t in tris for i in t], float).reshape(-1, 3, 3)
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); L = np.linalg.norm(n, axis=1) + 1e-12
    ang = np.degrees(np.arccos(np.clip(np.abs(n[:, 1]) / L, 0, 1)))
    mn = P.reshape(-1, 3).min(0); mx = P.reshape(-1, 3).max(0)
    cs = max(cs, math.sqrt((mx[0] - mn[0]) * (mx[2] - mn[2]) / max_cells))
    x0, z0 = mn[0] - 6, mn[2] - 6
    nx, nz = int((mx[0] - x0) / cs) + 14, int((mx[2] - z0) / cs) + 14
    H = np.full((nx, nz), -1e9, np.float32)
    for k in np.nonzero(ang < 84.0)[0]:
        r = _tri_cells(P[k, 0], P[k, 1], P[k, 2], x0, z0, nx, nz, cs)
        if r is not None:
            ii, jj, y = r; H[ii, jj] = np.maximum(H[ii, jj], y)
    S = None
    if scol is not None and len(scol):
        S = np.full((nx, nz), -1e9, np.float32)
        for q in scol:
            r = _tri_cells(q[0], q[1], q[2], x0, z0, nx, nz, cs)
            if r is not None:
                ii, jj, y = r; S[ii, jj] = np.maximum(S[ii, jj], y)

    def hh(x, z, A=None):
        A = H if A is None else A
        i, j = int((x - x0) / cs), int((z - z0) / cs)
        if 0 <= i < nx and 0 <= j < nz and A[i, j] > -1e8:
            return float(A[i, j])
        return None
    cnt = Counter()
    for a, b, c in tris:
        for u, v in ((a, b), (b, c), (c, a)):
            cnt[(min(u, v), max(u, v))] += 1
    edges = []                                   # (u, v, outward unit normal (x, z), drop)
    small = []
    for a, b, c in tris:
        for u, v, w in ((a, b, c), (b, c, a), (c, a, b)):
            if cnt[(min(u, v), max(u, v))] != 1:
                continue
            p, q, r_ = pos[u], pos[v], pos[w]
            dx, dz = q[0] - p[0], q[2] - p[2]
            ln = math.hypot(dx, dz)
            if ln < 0.2:
                continue
            nxv, nzv = -dz / ln, dx / ln
            if nxv * (r_[0] - p[0]) + nzv * (r_[2] - p[2]) > 0:
                nxv, nzv = -nxv, -nzv            # point away from the triangle
            mx_, mz_ = (p[0] + q[0]) / 2, (p[2] + q[2]) / 2
            ye = (p[1] + q[1]) / 2
            ho = hh(mx_ + nxv * probe, mz_ + nzv * probe)
            hi = hh(mx_ - nxv * probe, mz_ - nzv * probe)
            if ho is None or hi is None or abs(hi - ye) > 1.5:
                continue                         # leads to nothing, or our own side is not the surface we think
            drop = ye - ho
            if min_step <= drop <= max_step:
                edges.append((u, v, nxv, nzv, drop))
            elif small_lo <= abs(drop) < min_step:
                small.append((u, v, nxv, nzv))
    # small steps (a few cm to half a metre): the two levels are brought level by moving ONLY heights. The higher
    # side drops onto the lower one; where the higher side is drivable (collision) surface and the lower one is not,
    # the lower side is raised instead, so the road keeps its height.
    big_v = {k for e in edges for k in e[:2]}
    tgt = {}
    for u, v, nxv, nzv in small:
        for k in (u, v):
            if k in big_v:
                continue
            x, y, z = pos[k]
            ox, oz = x + nxv * probe, z + nzv * probe
            ho_k = hh(ox, oz)
            if ho_k is None:
                continue
            d = y - ho_k
            if not (small_lo <= abs(d) < min_step):
                continue
            anch = False; other_anch = False
            if S is not None:
                sv = hh(x, z, S); so = hh(ox, oz, S)
                anch = sv is not None and abs(sv - y) < 0.12
                other_anch = so is not None and abs(so - ho_k) < 0.12
            if anch:
                continue
            if d > 0 or other_anch:
                tgt.setdefault(k, []).append(ho_k)
    for k, hs in tgt.items():
        pos[k] = (pos[k][0], sum(hs) / len(hs), pos[k][2])
    st["small_steps_closed"] = len(tgt)
    if not edges:
        st["ramp_edges"] = 0; return 0
    acc = {}
    for u, v, nxv, nzv, drop in edges:
        for k in (u, v):
            e = acc.setdefault(k, [0.0, 0.0, 0.0, 0])
            e[0] += nxv; e[1] += nzv; e[2] += drop; e[3] += 1
    disp = {}
    for k, (sx, sz, sd, m) in acc.items():
        ln = math.hypot(sx, sz)
        if ln < 1e-6:
            continue
        ux, uz = sx / ln, sz / ln
        w = min(w_max, max(w_min, sd / m)) * min(2.0, m / max(ln, 0.5))   # corner: stretch where normals disagree
        w = min(w, w_max * 1.5)
        x, y, z = pos[k]
        px, pz = x + ux * w, z + uz * w
        h2 = hh(px, pz)
        if h2 is None or h2 > y - 0.05:
            st["ramp_skip_ground"] = st.get("ramp_skip_ground", 0) + 1
            continue
        disp[k] = (px, h2, pz)
    done = 0
    for u, v, nxv, nzv, drop in edges:
        if u in disp and v in disp:
            p, q, p2, q2 = pos[u], pos[v], disp[u], disp[v]
            add_force(add, p, q, q2); add_force(add, p, q2, p2); done += 1
    st["ramp_edges"] = done
    st["ramp_edges_candidates"] = len(edges)
    return done



def _fill_trenches(pos, tris, st, cs=0.5, steep_deg=40.0, flat_deg=40.0, max_span=1.2, max_depth=1.2, min_depth=0.06,
                   reach=2.0, max_cells=2.5e7):
    """Narrow trenches (a ditch, a gutter, a worn groove: steep sides, under ~1.2 m deep, a few metres wide at most)
    show up as dark 'cuts' on the ground. Their floor is raised to the lower of the two rims. A vertex counts as
    trench floor only when ground that is higher (by 0.06-1.2 m) lies on BOTH opposite sides of it, so the foot of a
    single step or bank is never touched. Only heights change, so the surface stays closed."""
    import numpy as np
    P = np.array([pos[i] for t in tris for i in t], float).reshape(-1, 3, 3)
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); L = np.linalg.norm(n, axis=1) + 1e-12
    ang = np.degrees(np.arccos(np.clip(np.abs(n[:, 1]) / L, 0, 1)))
    span = P[:, :, 1].max(1) - P[:, :, 1].min(1)
    T = np.array(tris)
    cand = np.unique(T[(ang >= steep_deg) & (span < max_span)].ravel())
    if len(cand) == 0:
        st["trench_vertices_raised"] = 0; return 0
    mn = P.reshape(-1, 3).min(0); mx = P.reshape(-1, 3).max(0)
    cs = max(cs, math.sqrt((mx[0] - mn[0]) * (mx[2] - mn[2]) / max_cells))
    x0, z0 = mn[0] - 6, mn[2] - 6
    nx, nz = int((mx[0] - x0) / cs) + 14, int((mx[2] - z0) / cs) + 14
    H = np.full((nx, nz), -1e9, np.float32)
    for k in np.nonzero(ang < flat_deg)[0]:
        r = _tri_cells(P[k, 0], P[k, 1], P[k, 2], x0, z0, nx, nz, cs)
        if r is not None:
            ii, jj, y = r; H[ii, jj] = np.maximum(H[ii, jj], y)

    def hh(x, z):
        i, j = int((x - x0) / cs), int((z - z0) / cs)
        if 0 <= i < nx and 0 <= j < nz and H[i, j] > -1e8:
            return float(H[i, j])
        return None
    dirs = [(math.cos(a * math.pi / 8), math.sin(a * math.pi / 8)) for a in range(8)]      # 8 of 16 -> pairs below
    new = {}
    for v in cand.tolist():
        x, y, z = pos[v]
        best = None
        for dx, dz in dirs:
            for rr in (reach, reach * 1.5):
                a = hh(x + dx * rr, z + dz * rr); b = hh(x - dx * rr, z - dz * rr)
                if a is None or b is None:
                    continue
                if min_depth <= a - y <= max_depth and min_depth <= b - y <= max_depth:
                    t = min(a, b)
                    best = t if best is None else min(best, t)
        if best is not None:
            new[v] = best
    for v, t in new.items():
        pos[v] = (pos[v][0], t, pos[v][2])
    st["trench_vertices_raised"] = len(new)
    return len(new)



def _soften_small_steps(pos, tris, st, steep_deg=25.0, max_span=1.0, iters=8, max_move=0.35, grow=1):
    """Small steps that are joined by a narrow steep strip (a 0.1-1 m kerb, a worn edge, a terrace lip) are the dark
    'cuts' you see on the ground. The vertices of such strips (and their neighbours) are smoothed in HEIGHT only,
    weighted by 1/distance so the two rims of the strip pull together; no vertex moves more than max_move. Plan
    positions never change, so the surface stays closed. Big cliffs (span > max_span) are not touched."""
    import numpy as np
    W = np.array(pos, float); T = np.array(tris)
    P = W[T]
    n = np.cross(P[:, 1] - P[:, 0], P[:, 2] - P[:, 0]); L = np.linalg.norm(n, axis=1) + 1e-12
    ang = np.degrees(np.arccos(np.clip(np.abs(n[:, 1]) / L, 0, 1)))
    span = P[:, :, 1].max(1) - P[:, :, 1].min(1)
    strip = (ang >= steep_deg) & (span < max_span) & (span >= 0.04)
    if not strip.any():
        st["soft_vertices"] = 0; return 0
    nbr = [set() for _ in range(len(W))]
    for a, b, c in T.tolist():
        nbr[a].update((b, c)); nbr[b].update((a, c)); nbr[c].update((a, b))
    act = set(T[strip].ravel().tolist())
    for _ in range(grow):
        act |= {j for i in list(act) for j in nbr[i]}
    # vertices of big cliffs stay put
    cliff = set(T[(span >= max_span) & (ang >= steep_deg)].ravel().tolist())
    act -= cliff
    act = sorted(act)
    y0 = W[:, 1].copy(); y = y0.copy()
    nb_idx = {i: np.array(sorted(nbr[i]), int) for i in act}
    nb_w = {}
    for i in act:
        d = np.hypot(W[nb_idx[i], 0] - W[i, 0], W[nb_idx[i], 2] - W[i, 2]) + 0.25
        w = 1.0 / d; nb_w[i] = w / w.sum()
    for _ in range(iters):
        ynew = y.copy()
        for i in act:
            t = float((y[nb_idx[i]] * nb_w[i]).sum())
            ynew[i] = 0.5 * y[i] + 0.5 * t
        y = np.clip(ynew, y0 - max_move, y0 + max_move)
    moved = 0
    for i in act:
        if abs(y[i] - y0[i]) > 1e-4:
            pos[i] = (pos[i][0], float(y[i]), pos[i][2]); moved += 1
    st["soft_vertices"] = moved
    return moved



def ground_terrain(V, objects, names, collision_obj=None, max_slope_deg=60.0, fill_gaps=True,
                   overlay_band=(0.03, 1.0), weld_digits=3, min_island_area=250.0, float_clearance=0.6,
                   float_max_area=1500.0, close_gaps=None, hole_max_area=3000.0, keep_banks=True, clean=True,
                   step_fixes=False):
    """Terrain-grade ground from render meshes: keep only surfaces a car could drive on.
      * walls steeper than max_slope_deg are dropped (cliffs, fences, dirt walls = the 'spikes')
      * every kept triangle is turned to face UP (the game draws ground double-sided; many ground
        triangles are wound downward, which a one-sided editor shows as holes)
      * a triangle lying 0.03..1 m UNDER another one is dropped (overlay layers, shadow/decal sheets);
        bigger gaps are kept so bridges / under-passes survive
      * optional: SCOL (exact drivable surface) triangles are added where no ground survived.
      * close_gaps (default = fill_gaps): seen from above, every spot the filters left uncovered is closed - first by
        putting back the 60-87 degree slopes that were dropped and cover it, then by patching what is still an enclosed
        hole (up to hole_max_area m2) with a small grid whose height is smoothed from the surrounding ground.
    -> pos, tris, stats"""
    if close_gaps is None:
        close_gaps = fill_gaps
    cos_lim = math.cos(math.radians(max_slope_deg))
    weld, pos, tris, seen = {}, [], [], set()
    st = dict(source_triangles=0, dropped_steep=0, flipped_to_face_up=0, dropped_degenerate=0,
              dropped_duplicate=0, dropped_hidden_overlay=0, added_from_collision=0,
              restored_banks=0, restored_slopes=0, patched_holes=0, patched_hole_m2=0, holes_left_large=0,
              ridge_tops_lowered=0, soft_vertices=0, trench_vertices_raised=0, ramp_edges=0, small_steps_closed=0, fine_holes=0, fine_hole_m2=0, fine_holes_left_large=0)
    steep = []
    walls = []

    def add(p0, p1, p2, source, force=False, flip=None):
        # p* are (x, y, z). returns True if a triangle was added
        e1 = (p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]); e2 = (p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2])
        n = (e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0])
        L = math.sqrt(n[0] ** 2 + n[1] ** 2 + n[2] ** 2)
        if L < 2e-4:
            st["dropped_degenerate"] += 1; return False
        ny = n[1] / L
        if abs(ny) < cos_lim and not force:
            st["dropped_steep"] += 1
            walls.append((p0, p1, p2))
            if abs(ny) > 0.05:                      # not a vertical sliver: it can still cover ground seen from above
                steep.append((p0, p1, p2))
            return False
        if flip is None:
            if ny < 0:
                p1, p2 = p2, p1; st["flipped_to_face_up"] += 1
        elif flip:
            p1, p2 = p2, p1
        ids = []
        for p in (p0, p1, p2):
            key = (round(p[0], weld_digits), round(p[1], weld_digits), round(p[2], weld_digits))
            if key not in weld:
                weld[key] = len(pos); pos.append(p)
            ids.append(weld[key])
        if len(set(ids)) < 3:
            st["dropped_degenerate"] += 1; return False
        k3 = tuple(sorted(ids))
        if k3 in seen:
            st["dropped_duplicate"] += 1; return False
        seen.add(k3)
        tris.append(tuple(ids))
        return True

    for nm in names:
        for _m, corners in objects[nm]:
            for k in range(1, len(corners) - 1):
                st["source_triangles"] += 1
                add(V[corners[0][0]], V[corners[k][0]], V[corners[k + 1][0]], "visual")
    # hidden overlay layers: a triangle is only dropped when ALL of its sample points (centre + three points near
    # the corners) lie 0.03..1 m under some other ground triangle; a partly covered strip is kept (no cracks)
    def samples(a, b, c):
        pa, pb, pc = pos[a], pos[b], pos[c]
        cx, cy, cz = [(pa[i] + pb[i] + pc[i]) / 3.0 for i in range(3)]
        pts = [(cx, cz, cy)]
        for p in (pa, pb, pc):
            pts.append((cx + 0.8 * (p[0] - cx), cz + 0.8 * (p[2] - cz), cy + 0.8 * (p[1] - cy)))
        return pts

    if tris and overlay_band:
        lo, hi = overlay_band
        grid = _HeightGrid(pos, tris)
        keep = []
        for ti, (a, b, c) in enumerate(tris):
            hidden = all(any(tj != ti and lo < y - py < hi for tj, y in grid.at(px, pz))
                         for px, pz, py in samples(a, b, c))
            if hidden:
                st["dropped_hidden_overlay"] += 1
            else:
                keep.append((a, b, c))
        tris = keep

    # floating / isolated pieces: split the ground into connected pieces; the biggest one is the main surface.
    # A small piece is dropped when it hovers more than `float_clearance` above the main surface, or when it
    # touches nothing and is tiny. Small pieces that lie ON the main surface (patches, overlays) are kept.
    st["dropped_floating_pieces"] = 0; st["dropped_floating_triangles"] = 0
    if tris and min_island_area:
        vkey, par = {}, []

        def vid(p):
            k = (round(p[0] / 0.05), round(p[1] / 0.05), round(p[2] / 0.05))
            if k not in vkey:
                vkey[k] = len(par); par.append(len(par))
            return vkey[k]

        def find(x):
            while par[x] != x:
                par[x] = par[par[x]]; x = par[x]
            return x
        tv = [tuple(vid(pos[i]) for i in t) for t in tris]
        for a, b, c in tv:
            par[find(a)] = find(b); par[find(b)] = find(c)
        comps = {}
        for ti, (a, _b, _c) in enumerate(tv):
            comps.setdefault(find(a), []).append(ti)

        def tri_area(t):
            p0, p1, p2 = (pos[i] for i in t)
            e1 = [p1[j] - p0[j] for j in range(3)]; e2 = [p2[j] - p0[j] for j in range(3)]
            n = (e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0])
            return 0.5 * math.sqrt(n[0] ** 2 + n[1] ** 2 + n[2] ** 2)
        areas = {r: sum(tri_area(tris[t]) for t in ts) for r, ts in comps.items()}
        main_root = max(areas, key=areas.get)
        main_idx = comps[main_root]
        mg = _HeightGrid(pos, [tris[t] for t in main_idx])
        drop = set()
        for r, ts in comps.items():
            if r == main_root or areas[r] >= float_max_area:
                continue
            on = above = 0
            for t in ts:
                a, b, c = tris[t]
                cx = (pos[a][0] + pos[b][0] + pos[c][0]) / 3.0; cz = (pos[a][2] + pos[b][2] + pos[c][2]) / 3.0
                cy = (pos[a][1] + pos[b][1] + pos[c][1]) / 3.0
                ys = [y for _i, y in mg.at(cx, cz)]
                if any(abs(cy - y) <= float_clearance for y in ys):
                    on += 1
                elif ys and cy - max(ys) > float_clearance:
                    above += 1
            if above > on or (on == 0 and areas[r] < min_island_area):
                drop.update(ts); st["dropped_floating_pieces"] += 1
        st["dropped_floating_triangles"] = len(drop)
        tris = [t for i, t in enumerate(tris) if i not in drop]

    # fill holes from the exact drivable surface (any collision triangle with an uncovered sample point)
    if fill_gaps and collision_obj is not None and tris:
        Vc, groups = wf.read_obj_groups(collision_obj)
        grid = _HeightGrid(pos, tris)
        for g, ts in groups.items():
            if not g.startswith("terrain"):
                continue
            for a, b, c in ts:
                p0, p1, p2 = Vc[a], Vc[b], Vc[c]
                cx, cy, cz = [(p0[i] + p1[i] + p2[i]) / 3.0 for i in range(3)]
                pts = [(cx, cz, cy)] + [(cx + 0.8 * (p[0] - cx), cz + 0.8 * (p[2] - cz), cy + 0.8 * (p[1] - cy))
                                        for p in (p0, p1, p2)]
                if all(any(abs(y - py) <= 1.0 for _t, y in grid.at(px, pz)) for px, pz, py in pts):
                    continue
                if add(p0, p1, p2, "collision"):      # add() appends to the current `tris` list
                    st["added_from_collision"] += 1
    scol_tris = None
    if collision_obj is not None:
        try:
            Vc2, groups2 = wf.read_obj_groups(collision_obj)
            sl = []
            for g, ts in groups2.items():
                if g.startswith("terrain"):
                    for a, b, c in ts:
                        p0, p1, p2 = Vc2[a], Vc2[b], Vc2[c]
                        nyv = (p1[2] - p0[2]) * (p2[0] - p0[0]) - (p1[0] - p0[0]) * (p2[2] - p0[2])
                        ar = math.sqrt(sum(x * x for x in (
                            (p1[1] - p0[1]) * (p2[2] - p0[2]) - (p1[2] - p0[2]) * (p2[1] - p0[1]),
                            (p1[2] - p0[2]) * (p2[0] - p0[0]) - (p1[0] - p0[0]) * (p2[2] - p0[2]),
                            (p1[0] - p0[0]) * (p2[1] - p0[1]) - (p1[1] - p0[1]) * (p2[0] - p0[0])))) + 1e-12
                        if abs(nyv) / ar > 0.7:
                            sl.append((p0, p1, p2))
            scol_tris = sl
        except Exception:
            scol_tris = None
    if close_gaps and tris:
        _close_plan_gaps(pos, tris, steep, add, st, hole_max_area, walls if keep_banks else (), weld_digits)
    if clean and close_gaps and tris:
        _clean_pieces(pos, tris, add, st)
        _trim_wall_tops(pos, tris, st)
        if step_fixes:                      # experimental (v16 made the result worse): off by default
            _soften_small_steps(pos, tris, st)
            _fill_trenches(pos, tris, st)
            _ramp_steps(pos, tris, add, st, scol_tris)
        _patch_fine_holes(pos, tris, add, st)
    up = sum(1 for a, b, c in tris
             if (pos[b][2] - pos[a][2]) * (pos[c][0] - pos[a][0]) - (pos[b][0] - pos[a][0]) * (pos[c][2] - pos[a][2]) > 0)
    st.update(triangles=len(tris), vertices=len(pos), faces_pointing_up=round(up / len(tris), 3) if tris else None)
    return pos, tris, st


def _terrain_uvs(pos, uv1_tile):
    xs = [p[0] for p in pos]; zs = [p[2] for p in pos]
    minx, maxx, minz, maxz = min(xs), max(xs), min(zs), max(zs)
    sx, sz = (maxx - minx) or 1.0, (maxz - minz) or 1.0
    return ([(p[0] / uv1_tile, p[2] / uv1_tile) for p in pos],
            [((p[0] - minx) / sx, (p[2] - minz) / sz) for p in pos])


def write_terrain_fbx(path, pos, tris, uv1_tile=8.0, comment="terrain"):
    uv1, uv2 = _terrain_uvs(pos, uv1_tile)
    sc = FbxScene(unit_meters=True)
    mat = sc.add_material("terrain", diffuse=(0.45, 0.42, 0.35))
    sc.add_mesh("terrain", pos, tris, uv_sets=[uv1, uv2], materials=[mat], custom_props={"col": 1})
    sc.save(path, comment=comment)


def write_terrain_obj(path, pos, tris, uv1_tile=8.0):
    """ONE object called 'terrain' with ONE material called 'terrain' (so Blender's mesh data is 'terrain' too)."""
    path = Path(path)
    uv1, _ = _terrain_uvs(pos, uv1_tile)
    mtl = path.with_suffix(".mtl")
    mtl.write_text("newmtl terrain\nKd 0.45 0.42 0.35\nKa 0 0 0\nKs 0 0 0\nillum 1\n", encoding="utf-8")
    with open(path, "w", encoding="utf-8") as f:
        f.write("# terrain: right-handed, Y-up, metres; UV = world x/z divided by %.1f m (UV2 is only in the FBX)\n" % uv1_tile)
        f.write("mtllib %s\no terrain\nusemtl terrain\n" % mtl.name)
        for x, y, z in pos:
            f.write("v %.4f %.4f %.4f\n" % (x, y, z))
        for u, v in uv1:
            f.write("vt %.5f %.5f\n" % (u, v))
        for a, b, c in tris:
            f.write("f %d/%d %d/%d %d/%d\n" % (a + 1, a + 1, b + 1, b + 1, c + 1, c + 1))


def write_objects_obj(path, V, VT, objects, names, mtl_blocks, tex_src, mirror_z, reverse):
    """Textured per-object OBJ (+ MTL + the textures it uses) for a subset of objects."""
    path = Path(path)
    used = []
    vmap, tmap, outv, outt, lines = {}, {}, [], [], []
    for nm in names:
        lines.append("o " + nm)
        cur = None
        for mname, corners in objects[nm]:
            if mname != cur:
                lines.append("usemtl " + str(mname)); cur = mname
                if mname not in used:
                    used.append(mname)
            idx = []
            for vi, ti in corners:
                if vi not in vmap:
                    vmap[vi] = len(outv) + 1
                    x, y, z = V[vi]; outv.append((x, y, -z if mirror_z else z))
                if ti not in tmap:
                    tmap[ti] = len(outt) + 1; outt.append(VT[ti] if ti >= 0 else (0.0, 0.0))
                idx.append("%d/%d" % (vmap[vi], tmap[ti]))
            if reverse:
                idx.reverse()
            lines.append("f " + " ".join(idx))
    mtl = path.with_suffix(".mtl")
    tex_out = path.parent / "textures"
    mt = []
    for m in used:
        blk = mtl_blocks.get(m)
        if not blk:
            continue
        mt.extend(blk); mt.append("")
        for ln in blk:
            if ln.startswith(("map_Kd ", "map_d ")):
                rel = ln.split(None, 1)[1].strip()
                src = Path(tex_src) / rel
                if src.is_file():
                    tex_out.mkdir(exist_ok=True)
                    dst = path.parent / rel
                    dst.parent.mkdir(exist_ok=True)
                    if not dst.exists():
                        shutil.copy2(src, dst)
    mtl.write_text("\n".join(mt) + "\n", encoding="utf-8")
    with open(path, "w", encoding="utf-8") as f:
        f.write("# right-handed, Y-up, metres (mirrored=%s, faces reversed=%s)\nmtllib %s\n" % (mirror_z, reverse, mtl.name))
        for x, y, z in outv:
            f.write("v %.4f %.4f %.4f\n" % (x, y, z))
        for u, v in outt:
            f.write("vt %.5f %.5f\n" % (u, v))
        f.write("\n".join(lines) + "\n")


# ------------------------------------------------------------------------------------------- driver
def extract_layers(track, out_dir, layers, game_dir=None, as_terrain=True, formats=("fbx", "obj"),
                   orientations=("normal",), min_footprint=0.0, skip_textures=(), instance_ids=None,
                   uv1_tile=8.0, road_width=ea.ROAD_WIDTH, token=None, progress=None,
                   ground_only=True, fill_gaps=True, max_slope_deg=60.0, float_max_area=1500.0, keep_banks=True,
                   heightfield=False, hf_max_triangles=150000, hf_ridge_m=4.0, hf_grid_k=11, clean=True, hf_slope_deg=0.0, hf_smooth=0, single_file=False, join_mesh=False, group_name=None, collide=False, face_up=False, double_sided=False, keep_position=False):
    """layers: iterable of keys from ALL_LAYERS. instance_ids: optional set like {"i0070", ...} restricting the
    visual objects (the editor passes the objects selected in its Tree tab). Returns a manifest dict.
    ground_only (terrain style only): keep drivable-angle surfaces only, face them up, drop hidden overlays;
    fill_gaps: add exact collision ground where the visual ground has holes."""
    t0 = time.time()
    layers = [k for k in layers if valid_layer(k)]
    if not layers:
        raise ValueError("Pick at least one layer to extract.")
    orientations = [o for o in orientations if o in wf.ORIENTATIONS] or ["normal"]
    formats = tuple(formats)
    vis_keys = [k for k in layers if k in VISUAL_LAYERS or k.startswith("static:")]

    def step(pct, msg):
        if token is not None and getattr(token, "is_cancelled", False):
            raise Cancelled()
        if progress and pct is not None:
            progress(pct, msg)

    step(2, "Locating track...")
    disc, rel, tmp, name = ea._locate(track, game_dir)
    try:
        if group_name:
            # a named selection gets its own folder, and an existing one is never wiped: _2, _3, ...
            gbase = _san(group_name) or "selection"
            root = Path(out_dir).expanduser().resolve() / gbase
            k = 2
            while root.exists():
                root = Path(out_dir).expanduser().resolve() / ("%s_%d" % (gbase, k)); k += 1
        else:
            root = Path(out_dir).expanduser().resolve() / (name + "_layers")
        if str(root).startswith(str(disc)):
            raise ValueError("Output folder must be outside the game data folder (%s). Pick another location." % disc)
        if root.exists():
            shutil.rmtree(root, ignore_errors=True)
        root.mkdir(parents=True)
        work = root / "_work"
        work.mkdir()
        t = name.lower()
        manifest = dict(track=name, layers=layers, as_terrain=as_terrain, orientations=orientations,
                        ground_only=bool(ground_only and as_terrain), fill_gaps=bool(fill_gaps), keep_banks=bool(keep_banks), heightfield=bool(heightfield and ground_only and as_terrain), max_slope_deg=max_slope_deg,
                        min_footprint_m2=min_footprint, skip_textures=list(skip_textures),
                        restricted_to_instances=sorted(instance_ids) if instance_ids else None,
                        outputs=[], notes=[])

        # ---------------------------------------------------------------- visual categories
        if vis_keys:
            step(6, "Decoding render scene (GRAF) and textures...")
            args = argparse.Namespace(disc=str(disc), track=rel.as_posix(), dest=str(work / "visual"), lod=0,
                                      props_only=False, terrain_only=False, blender=False, rh=False, alpha="cutout",
                                      double_sided=False, include_sky="sky" in vis_keys, event=None,
                                      include_unspawned=False, preview=False)
            with contextlib.redirect_stdout(io.StringIO()):
                we.export(args)
            vis = work / "visual"
            wobj = vis / (t + "_world.obj")
            ea._obj_to_rh_yup(wobj)
            step(35, "Reading objects...")
            pl = json.loads((vis / "placements.json").read_text(encoding="utf-8"))
            inst = {i["name"]: i for i in pl["instances"] if i.get("selected")}
            V, VT, objects = _read_world_obj(wobj)
            skip = [s.strip().lower() for s in skip_textures if s.strip()]

            def wanted(nm):
                i = inst.get(nm)
                if i is None or not objects.get(nm) or not _wants(i, vis_keys):
                    return False
                if instance_ids and i["id"] not in instance_ids:
                    return False
                b = i["bbox"]
                if (b["max"][0] - b["min"][0]) * (b["max"][2] - b["min"][2]) < min_footprint:
                    return False
                if skip and any(s in tx.lower() for tx in i.get("textures", []) for s in skip):
                    return False
                return True

            chosen = [nm for nm in objects if wanted(nm)]
            per_cat = {}
            for nm in chosen:
                per_cat.setdefault(layer_of_instance(inst[nm]), []).append(nm)
            manifest["visual_objects"] = {c: len(v) for c, v in per_cat.items()}
            if not chosen:
                manifest["notes"].append("No visual objects matched the layer / selection / filter settings.")
            step(45, "%d objects selected" % len(chosen))

            if chosen and as_terrain:
                label = (_san("_".join(sorted(per_cat))) if len(per_cat) <= 3 else "%d_layers" % len(per_cat)) or "layers"
                tdir = root if group_name else root / "terrain"
                tdir.mkdir(exist_ok=True)
                if ground_only:
                    step(46, "Building ground-only terrain (this takes a few seconds)...")
                    colobj = None
                    do_fill = fill_gaps and any(k.startswith("static") and k != "static:rd" for k in per_cat)   # needs real ground, not only the road
                    if fill_gaps and not do_fill:
                        manifest["notes"].append("Gap filling from collision was skipped: it only applies when ground families (not only rd) are included.")
                    if do_fill:
                        trk0 = wc.load_track(disc / rel, disc=str(disc))
                        wc.export_track(trk0, work / "collision_fill", render=False)
                        colobj = work / "collision_fill" / "collision.obj"
                        ea._obj_to_rh_yup(colobj)
                    pos0, tris0, st = ground_terrain(V, objects, chosen, collision_obj=colobj,
                                                     max_slope_deg=max_slope_deg, fill_gaps=do_fill,
                                                     float_max_area=float_max_area, keep_banks=keep_banks, clean=clean)
                    if heightfield and do_fill:
                        step(58, "Building one continuous terrain surface (heightfield)...")
                        pos0, tris0, hst = heightfield_terrain(pos0, tris0, colobj, grid_k=hf_grid_k, max_triangles=hf_max_triangles,
                                                               ridge_m=hf_ridge_m, slope_deg=hf_slope_deg, smooth_passes=hf_smooth)
                        st.update(hst)
                        st["triangles"], st["vertices"], st["faces_pointing_up"] = len(tris0), len(pos0), 1.0
                    elif heightfield:
                        manifest["notes"].append("Continuous-surface (heightfield) clean-up was skipped: it needs a ground family other than rd.")
                else:
                    pos0, tris0, st = merge_to_terrain(V, objects, chosen)
                manifest["terrain_merge"] = dict(st, objects_merged=len(chosen), categories=sorted(per_cat))
                if st["faces_pointing_up"] is not None and st["faces_pointing_up"] < 0.6:
                    manifest["notes"].append(
                        "Only %.0f%% of the merged triangles face up (walls, roofs and undersides of props are "
                        "included). Terrain is best made from ground meshes: raise 'Min. footprint' or untick "
                        "props." % (st["faces_pointing_up"] * 100))
                for oi, o in enumerate(orientations):
                    step(45 + 25 * oi / len(orientations), "Writing terrain (%s)..." % wf.ORIENT_LABELS[o])
                    m, r = wf.ORIENTATIONS[o]
                    pos, tris = wf.orient(pos0, tris0, m, r)
                    suffix = "" if (o == "normal" or (group_name and len(orientations) == 1)) else "_" + o
                    base = (root.name + suffix) if group_name else "%s_terrain_%s%s" % (t, label, suffix)
                    if "fbx" in formats:
                        p = tdir / (base + ".fbx")
                        write_terrain_fbx(p, pos, tris, uv1_tile, "terrain from %s" % ", ".join(sorted(per_cat)))
                        manifest["outputs"].append(dict(file=p.relative_to(root).as_posix(), orientation=o, triangles=len(tris),
                                                        fbx_problems=fbx_inspect.inspect(str(p), quiet=True)))
                    if "obj" in formats:
                        p = tdir / (base + ".obj")
                        write_terrain_obj(p, pos, tris, uv1_tile)
                        manifest["outputs"].append(dict(file=p.relative_to(root).as_posix(), orientation=o, triangles=len(tris)))
            elif chosen:
                odir = root if group_name else root / "objects"
                odir.mkdir(exist_ok=True)
                o = orientations[0]
                m, r = wf.ORIENTATIONS[o]
                suffix = "" if (o == "normal" or (group_name and len(orientations) == 1)) else "_" + o
                if len(orientations) > 1:
                    manifest["notes"].append("Objects are written in ONE orientation only (%s) to keep the files small." % o)
                blocks = _mtl_blocks(vis / (t + "_world.mtl"))
                groups = [("selection", sorted(chosen))] if single_file else sorted(per_cat.items())
                for ci, (cat, names) in enumerate(groups):
                    step(45 + 25 * ci / max(1, len(groups)), "Writing %s..." % ALL_LAYERS.get(cat, cat))
                    if "fbx" in formats:
                        keepset = set(names)
                        lay = dict(visual_objects={n: layer_of_instance(inst[n]) for n in names})
                        p = odir / ((root.name + ".fbx") if group_name else ("%s_%s%s.fbx" % (t, _san(cat), suffix)))
                        st = wf.build_scenery(vis, lay, odir, p, exclude=set(), mirror_z=m, reverse=r,
                                              keep=keepset.__contains__, join_name=((root.name if group_name else "selection") if join_mesh else None), collide=collide, face_up=face_up, double_sided=double_sided, keep_position=keep_position)
                        st["fbx_problems"] = fbx_inspect.inspect(str(p), quiet=True)
                        manifest["outputs"].append(dict(file=p.relative_to(root).as_posix(), category=cat, orientation=o, **st))
                        if join_mesh and st.get("original_position_xyz"):
                            ox_, oy_, oz_ = st["original_position_xyz"]
                            (odir / (p.stem + "_original_position.txt")).write_text(
                                "The FBX is centred on the origin (bottom-centre of the group at 0,0,0).\n"
                                "Where this group sits in the %s map (%s orientation, metres): X %.3f  Y %.3f  Z %.3f\n"
                                "Move it by that amount if you want it back at its original spot.\n" % (name, o, ox_, oy_, oz_), encoding="utf-8")
                            manifest["notes"].append("Group centred on the origin; original position X %.2f Y %.2f Z %.2f (see %s_original_position.txt)." % (ox_, oy_, oz_, p.stem))
                    if "obj" in formats:
                        p = odir / ("%s_%s%s.obj" % (t, _san(cat), suffix))
                        write_objects_obj(p, V, VT, objects, names, blocks, vis, m, r)
                        manifest["outputs"].append(dict(file="objects/" + p.name, category=cat, orientation=o,
                                                        objects=len(names)))

        # ---------------------------------------------------------------- collision / roads
        need_trk = any(k in layers for k in OTHER_LAYERS)
        if need_trk:
            step(72, "Decoding collision and racing lines...")
            trk = wc.load_track(disc / rel, disc=str(disc))
            col = work / "collision"
            wc.export_track(trk, col, render=False)
            for f in ("collision.obj", "boundaries.obj"):
                ea._obj_to_rh_yup(col / f)
            if "collision-terrain" in layers:
                cdir = root / "collision"
                cdir.mkdir(exist_ok=True)
                for o in orientations:
                    m, r = wf.ORIENTATIONS[o]
                    suffix = "" if (o == "normal" or (group_name and len(orientations) == 1)) else "_" + o
                    base = "%s_terrain_collision%s" % (t, suffix)
                    st, pos, tris = wf.build_terrain(col / "collision.obj", cdir / (base + ".fbx"), uv1_tile=uv1_tile,
                                                     mirror_z=m, reverse=r)
                    st["fbx_problems"] = fbx_inspect.inspect(str(cdir / (base + ".fbx")), quiet=True)
                    outs = [base + ".fbx"]
                    if "obj" in formats:
                        write_terrain_obj(cdir / (base + ".obj"), pos, tris, uv1_tile); outs.append(base + ".obj")
                    if "fbx" not in formats:
                        (cdir / (base + ".fbx")).unlink()
                        outs = outs[1:]
                    for fn in outs:
                        manifest["outputs"].append(dict(file="collision/" + fn, orientation=o, triangles=st["triangles"]))
            if "collision-barriers" in layers:
                cdir = root / "collision"
                cdir.mkdir(exist_ok=True)
                shutil.copy2(col / "boundaries.obj", cdir / (t + "_barriers.obj"))
                manifest["outputs"].append(dict(file="collision/%s_barriers.obj" % t, note="wireframe volumes, normal orientation"))
            if "roads" in layers:
                step(85, "Racing lines...")
                terr = wc.Terrain(trk["scol"])
                rep = ea._write_roads(trk, terr, root / "roads", road_width, step)
                manifest["outputs"].append(dict(file="roads/", lines=len([r for r in rep if "file" in r])))

        shutil.rmtree(work, ignore_errors=True)
        manifest["seconds"] = round(time.time() - t0, 1)
        (root / "manifest.json").write_text(json.dumps(manifest, indent=1), encoding="utf-8")
        (root / "README.txt").write_text(_readme(manifest), encoding="utf-8")
        step(100, "Done")
        manifest["output_dir"] = str(root)
        return manifest
    finally:
        if tmp is not None:
            shutil.rmtree(tmp, ignore_errors=True)


def _readme(m):
    lines = ["%s - selected layers: %s" % (m["track"], ", ".join(m["layers"])), ""]
    if m["as_terrain"]:
        lines += ['terrain/  every chosen visual layer welded into ONE mesh named "terrain" with ONE material named "terrain"',
                  '          (FBX: custom prop col=1, UV1 + UV2; OBJ: one object "terrain", so Blender\'s mesh data is "terrain").',
                  "          Textures are NOT kept - the Wreckfest 2 editor paints terrain itself."]
    else:
        lines += ["objects/  one textured mesh per original object, one file per category (textures beside the FBX / in textures/)."]
    lines += ["", "Orientation files (same geometry, different handedness - pick the one the editor shows correctly):",
              "  (no suffix)          as extracted: right-handed, Y-up, metres, faces up"]
    for k in ("mirrored", "flipfaces", "mirrored_flipfaces"):
        lines.append("  _%-19s %s" % (k, wf.ORIENT_LABELS[k]))
    lines += ["", "Not tested inside the Wreckfest 2 editor (it was not available here); FBX files pass an independent parser check."]
    for n in m["notes"]:
        lines.append("NOTE: " + n)
    return "\n".join(lines) + "\n"



def list_layers(track, game_dir=None):
    """What a track contains: {'families': {family: objects}, 'categories': {category: objects}, 'textures': {family: [..]}}."""
    import tempfile
    disc, rel, tmp, name = ea._locate(track, game_dir)
    work = Path(tempfile.mkdtemp(prefix="eod_layers_"))
    try:
        args = argparse.Namespace(disc=str(disc), track=rel.as_posix(), dest=str(work), lod=0, props_only=False,
                                  terrain_only=False, blender=False, rh=False, alpha="cutout", double_sided=False,
                                  include_sky=True, event=None, include_unspawned=False, preview=False)
        with contextlib.redirect_stdout(io.StringIO()):
            we.export(args)
        pl = json.loads((work / "placements.json").read_text(encoding="utf-8"))
    finally:
        shutil.rmtree(work, ignore_errors=True)
        if tmp is not None:
            shutil.rmtree(tmp, ignore_errors=True)
    fam, cat, tex = {}, {}, {}
    for i in pl["instances"]:
        if not i.get("selected"):
            continue
        cat[i["category"]] = cat.get(i["category"], 0) + 1
        if i["category"] == "static" and i.get("family"):
            fam[i["family"]] = fam.get(i["family"], 0) + 1
            tex.setdefault(i["family"], set()).update(i.get("textures", []))
    return dict(track=name, families=dict(sorted(fam.items(), key=lambda kv: we.family_sort_key(kv[0]))),
                categories=cat, textures={k: sorted(v) for k, v in tex.items()})


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("track"); ap.add_argument("out", nargs="?")
    ap.add_argument("--list-layers", action="store_true", help="print the texture families / categories of the track and exit")
    ap.add_argument("--game-dir")
    ap.add_argument("--layers", default="static", help="comma list of: " + ", ".join(ALL_LAYERS) + ", static:<family> (see --list-layers; static = all families)")
    ap.add_argument("--terrain", action="store_true", help="weld visual layers into one mesh named 'terrain'")
    ap.add_argument("--format", default="fbx,obj")
    ap.add_argument("--orient", default="normal", help="normal|mirrored|flipfaces|mirrored_flipfaces|all (comma list ok)")
    ap.add_argument("--min-footprint", type=float, default=0.0, help="skip visual objects smaller than this many m2 (plan view)")
    ap.add_argument("--skip-textures", default="", help="skip objects using a texture whose name contains one of these (comma list)")
    ap.add_argument("--no-ground-filter", action="store_true", help="weld every triangle as-is (walls, down-facing faces, overlays)")
    ap.add_argument("--no-fill", action="store_true", help="do not fill holes from the collision ground")
    ap.add_argument("--float-area", type=float, default=1500.0,
                    help="separate ground pieces smaller than this (m2) that hover above the main surface are removed")
    ap.add_argument("--heightfield", action="store_true", help="re-mesh the ground as one continuous height surface instead (flattens bridges, changes the look)")
    ap.add_argument("--no-clean", action="store_true", help="skip the tab / wedge / gap clean-up")
    ap.add_argument("--max-tris", type=int, default=150000, help="triangle budget of the continuous surface")
    ap.add_argument("--ridge-m", type=float, default=4.0, help="ridges narrower than this (m) are shaved off")
    ap.add_argument("--slope-deg", type=float, default=0.0, help="continuous surface: turn steps into ramps no steeper than this")
    ap.add_argument("--smooth", type=int, default=0, help="continuous surface: extra smoothing passes")
    ap.add_argument("--grid-k", type=int, default=11, help="surface grid = 2**k cells per side (12 = finer, needs more memory)")
    ap.add_argument("--no-banks", action="store_true", help="do not put back cliff/bank faces that join two ground levels")
    ap.add_argument("--max-slope", type=float, default=60.0, help="steepest surface kept as ground, degrees")
    a = ap.parse_args(argv)
    if a.list_layers:
        info = list_layers(a.track, a.game_dir)
        print("%s: %s" % (info["track"], ", ".join("%s %d" % kv for kv in info["categories"].items())))
        for f, n in info["families"].items():
            print("  static:%-10s %4d objects  textures: %s" % (f, n, ", ".join(info["textures"][f][:6])))
        return
    if not a.out:
        ap.error("OUT folder is required")
    orients = list(wf.ORIENTATIONS) if a.orient == "all" else a.orient.split(",")
    man = extract_layers(a.track, a.out, [s for s in a.layers.split(",") if s], game_dir=a.game_dir, as_terrain=a.terrain,
                         formats=a.format.split(","), orientations=orients, min_footprint=a.min_footprint,
                         skip_textures=a.skip_textures.split(","), ground_only=not a.no_ground_filter,
                         fill_gaps=not a.no_fill, max_slope_deg=a.max_slope, float_max_area=a.float_area, keep_banks=not a.no_banks, heightfield=a.heightfield, clean=not a.no_clean, hf_max_triangles=a.max_tris, hf_ridge_m=a.ridge_m, hf_grid_k=a.grid_k, hf_slope_deg=a.slope_deg, hf_smooth=a.smooth, progress=lambda p, m: print("[%3d%%] %s" % (p, m)))
    print(json.dumps({k: man[k] for k in ("output_dir", "visual_objects", "terrain_merge", "notes") if k in man}, indent=1))
    for o in man["outputs"]:
        print(" ", o["file"])


if __name__ == "__main__":
    main()
