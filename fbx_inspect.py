#!/usr/bin/env python3
"""fbx_inspect.py - independent binary-FBX reader/validator (separate code path from fbx_writer.py).

    python fbx_inspect.py file.fbx            prints a structural report and exits 1 on any structural error

Checks: magic/version, every node's end offset, property sizes, null-record terminators, footer, arrays
decode to their declared length, polygon index encoding, every connection refers to an existing object,
every mesh has materials, UV counts match corner counts, and prints bounds and counts per mesh.
"""
import array
import struct
import sys


class FbxError(Exception):
    pass


def _read_prop(b, o):
    t = chr(b[o]); o += 1
    if t == "C": return b[o], o + 1
    if t == "Y": return struct.unpack_from("<h", b, o)[0], o + 2
    if t == "I": return struct.unpack_from("<i", b, o)[0], o + 4
    if t == "L": return struct.unpack_from("<q", b, o)[0], o + 8
    if t == "F": return struct.unpack_from("<f", b, o)[0], o + 4
    if t == "D": return struct.unpack_from("<d", b, o)[0], o + 8
    if t in "SR":
        n = struct.unpack_from("<I", b, o)[0]; o += 4
        v = bytes(b[o:o + n]); return (v.decode("utf-8", "replace") if t == "S" else v), o + n
    if t in "dfilb":
        n, enc, clen = struct.unpack_from("<III", b, o); o += 12
        data = bytes(b[o:o + clen])
        if enc == 1:
            import zlib
            data = zlib.decompress(data)
        elif enc != 0:
            raise FbxError("unknown array encoding %d" % enc)
        item = {"d": "d", "f": "f", "i": "i", "l": "q", "b": "b"}[t]
        arr = array.array(item); arr.frombytes(data)
        if len(arr) != n:
            raise FbxError("array length %d != declared %d" % (len(arr), n))
        return list(arr), o + clen
    raise FbxError("unknown property type %r at %d" % (t, o))


def _read_node(b, o, depth=0):
    end, nprops, plen, nlen = struct.unpack_from("<IIIB", b, o)
    if end == 0:
        return None, o + 13
    name = bytes(b[o + 13:o + 13 + nlen]).decode("ascii")
    p = o + 13 + nlen
    props = []
    for _ in range(nprops):
        v, p = _read_prop(b, p)
        props.append(v)
    if p != o + 13 + nlen + plen:
        raise FbxError("node %s: property bytes %d != declared %d" % (name, p - (o + 13 + nlen), plen))
    children = []
    while p < end:
        ch, p = _read_node(b, p, depth + 1)
        if ch is None:
            break
        children.append(ch)
    if p != end:
        raise FbxError("node %s: ends at %d, header says %d" % (name, p, end))
    return (name, props, children), end


def parse(path):
    b = open(path, "rb").read()
    if b[:21] != b"Kaydara FBX Binary  \x00" or b[21:23] != b"\x1a\x00":
        raise FbxError("bad magic")
    ver = struct.unpack_from("<I", b, 23)[0]
    o, top = 27, []
    while True:
        n, o = _read_node(b, o)
        if n is None:
            break
        top.append(n)
    tail = len(b) - o
    return b, ver, top, tail


def _find(children, name):
    return [c for c in children if c[0] == name]


def meshes(top):
    """-> {geometry_id: dict(name, verts[(x,y,z)], polys[[...]], uv_sets[[(u,v)...]], uv_index[[...]], mat_ids)}"""
    obj = _find(top, "Objects")[0][2]
    out = {}
    for n, props, ch in obj:
        if n != "Geometry":
            continue
        v = _find(ch, "Vertices")[0][1][0]
        pvi = _find(ch, "PolygonVertexIndex")[0][1][0]
        verts = [(v[i], v[i + 1], v[i + 2]) for i in range(0, len(v), 3)]
        polys, cur = [], []
        for i in pvi:
            if i < 0:
                cur.append(~i); polys.append(cur); cur = []
            else:
                cur.append(i)
        if cur:
            raise FbxError("geometry %s: unterminated polygon" % props[1])
        uvs, uvi = [], []
        for lc in _find(ch, "LayerElementUV"):
            uvs.append(list(zip(*[iter(_find(lc[2], "UV")[0][1][0])] * 2)))
            uvi.append(_find(lc[2], "UVIndex")[0][1][0])
        mats = None
        for lc in _find(ch, "LayerElementMaterial"):
            mats = (_find(lc[2], "MappingInformationType")[0][1][0], _find(lc[2], "Materials")[0][1][0])
        out[props[0]] = dict(name=props[1].split("\x00")[0], verts=verts, polys=polys, uv=uvs, uv_index=uvi, mats=mats)
    return out


def inspect(path, quiet=False):
    b, ver, top, tail = parse(path)
    problems = []
    names = [t[0] for t in top]
    for need in ("FBXHeaderExtension", "GlobalSettings", "Definitions", "Objects", "Connections"):
        if need not in names:
            problems.append("missing top-level node " + need)
    if tail < 16 + 4 + 4 + 120 + 16 - 16:
        problems.append("footer too short (%d bytes after top-level nodes)" % tail)
    if b[-16:] != bytes([0xf8, 0x5a, 0x8c, 0x6a, 0xde, 0xf5, 0xd9, 0x7e, 0xec, 0xe9, 0x0c, 0xe3, 0x75, 0x8f, 0x29, 0x0b]):
        problems.append("footer magic differs")
    obj = _find(top, "Objects")[0][2]
    ids = {0}
    kinds = {}
    for n, props, ch in obj:
        ids.add(props[0]); kinds[n] = kinds.get(n, 0) + 1
    conns = _find(top, "Connections")[0][2]
    bad = [c for c in conns if c[1][1] not in ids or c[1][2] not in ids]
    if bad:
        problems.append("%d connections point at missing objects" % len(bad))
    gs = {p[1][0]: p[1][4:] for p in _find(_find(top, "GlobalSettings")[0][2], "Properties70")[0][2] if p[0] == "P"}
    ms = meshes(top)
    model_by_geom = {}
    mat_conn = {}
    for c in conns:
        kind, child, parent = c[1][0], c[1][1], c[1][2]
        if kind == "OO" and child in ms:
            model_by_geom[child] = parent
        mat_conn.setdefault(parent, []).append(child)
    mat_ids = {props[0] for n, props, ch in obj if n == "Material"}
    rep = []
    tris_total = verts_total = 0
    for gid, m in ms.items():
        nv, npoly = len(m["verts"]), len(m["polys"])
        corners = sum(len(p) for p in m["polys"])
        if any(i >= nv or i < 0 for p in m["polys"] for i in p):
            problems.append("%s: polygon index out of range" % m["name"])
        for si, (u, ui) in enumerate(zip(m["uv"], m["uv_index"])):
            if len(ui) != corners:
                problems.append("%s: UV set %d has %d indices for %d corners" % (m["name"], si, len(ui), corners))
            if ui and (max(ui) >= len(u) or min(ui) < 0):
                problems.append("%s: UV set %d index out of range" % (m["name"], si))
        model = model_by_geom.get(gid)
        mats = [x for x in mat_conn.get(model, []) if x in mat_ids]
        if not mats:
            problems.append("%s: no material attached" % m["name"])
        if m["mats"] and m["mats"][0] == "ByPolygon" and len(m["mats"][1]) != npoly:
            problems.append("%s: ByPolygon material list %d != %d polygons" % (m["name"], len(m["mats"][1]), npoly))
        if m["mats"] and m["mats"][1] and max(m["mats"][1]) >= max(1, len(mats)):
            problems.append("%s: material index >= attached materials (%d)" % (m["name"], len(mats)))
        tris_total += sum(len(p) - 2 for p in m["polys"]); verts_total += nv
        xs = [v[0] for v in m["verts"]]; ys = [v[1] for v in m["verts"]]; zs = [v[2] for v in m["verts"]]
        rep.append((m["name"], nv, npoly, len(m["uv"]), [len(set(x)) for x in [mats]][0], (min(xs), max(xs), min(ys), max(ys), min(zs), max(zs)) if xs else None))
    if not quiet:
        print("%s: FBX %d, %d bytes, %d top-level nodes; objects: %s" % (path, ver, len(b), len(top), kinds))
        print("global: up-axis %s, unit scale factor %s" % (gs.get("UpAxis"), gs.get("UnitScaleFactor")))
        print("meshes: %d, vertices %d, triangles %d" % (len(ms), verts_total, tris_total))
        for r in rep[:6]:
            print("  %-28s verts %-7d polys %-7d uvsets %d mats %d bounds %s" % (r[0][:28], r[1], r[2], r[3], r[4],
                  tuple(round(x, 1) for x in r[5]) if r[5] else None))
        if len(rep) > 6:
            print("  ... %d more meshes" % (len(rep) - 6))
        print("PROBLEMS: " + ("none" if not problems else "\n  " + "\n  ".join(problems[:20])))
    return problems


if __name__ == "__main__":
    try:
        sys.exit(1 if inspect(sys.argv[1]) else 0)
    except FbxError as e:
        print("STRUCTURE ERROR:", e)
        sys.exit(1)
