#!/usr/bin/env python3
"""fbx_writer.py - minimal, dependency-free binary FBX 7.4 writer (meshes, UV sets, materials, textures).

No Blender and no Autodesk SDK. Written to the published binary-FBX layout and to the same node/property
vocabulary Blender's own exporter uses, so Blender, Unity, Unreal, assimp and similar readers expect it.
It has been validated here only with an independent parser (fbx_inspect.py) - NOT with a real importer.

    scene = FbxScene(unit_meters=True)
    mat   = scene.add_material("terrain", diffuse=(0.5, 0.5, 0.5), texture=None)
    scene.add_mesh("terrain", positions, polygons, uv_sets=[uv1, uv2], material_ids=None, materials=[mat],
                   custom_props={"col": 1})
    scene.save("track_terrain.fbx")

positions : list of (x, y, z) floats, units = metres, right-handed, +Y up
polygons  : list of tuples of vertex indices (triangles or n-gons)
uv_sets   : list of per-vertex UVs [(u, v), ...] (len == len(positions)), one list per UV channel
"""
import array
import io
import struct
import sys
import time

FBX_VERSION = 7400
_NULL = b"\x00" * 13
_FOOT_ID = bytes([0xfa, 0xbc, 0xab, 0x09, 0xd0, 0xc8, 0xd4, 0x66, 0xb1, 0x76, 0xfb, 0x83, 0x1c, 0xf7, 0x26, 0x7e])
_FOOT_MAGIC = bytes([0xf8, 0x5a, 0x8c, 0x6a, 0xde, 0xf5, 0xd9, 0x7e, 0xec, 0xe9, 0x0c, 0xe3, 0x75, 0x8f, 0x29, 0x0b])
_FILE_ID = bytes([0x28, 0xb3, 0x2a, 0xeb, 0xb6, 0x24, 0xcc, 0xc2, 0xbf, 0xc8, 0xb0, 0x2a, 0xa9, 0x2b, 0xfc, 0xf1])


class Node:
    __slots__ = ("name", "props", "children")

    def __init__(self, name, *props, children=None):
        self.name = name
        self.props = list(props)        # list of (type_code, value)
        self.children = children or []

    def add(self, node):
        self.children.append(node)
        return node


# property constructors ---------------------------------------------------------------------
def C(v): return ("C", bool(v))
def I(v): return ("I", int(v))
def L(v): return ("L", int(v))
def D(v): return ("D", float(v))
def S(v): return ("S", v)
def R(v): return ("R", bytes(v))
def AD(v): return ("d", v)
def AI(v): return ("i", v)


def _ser_prop(code, v):
    if code == "C": return b"C" + struct.pack("<B", 1 if v else 0)
    if code == "I": return b"I" + struct.pack("<i", v)
    if code == "L": return b"L" + struct.pack("<q", v)
    if code == "D": return b"D" + struct.pack("<d", v)
    if code == "S":
        b = v.encode("utf-8") if isinstance(v, str) else bytes(v)
        return b"S" + struct.pack("<I", len(b)) + b
    if code == "R": return b"R" + struct.pack("<I", len(v)) + v
    if code in ("d", "i"):
        arr = array.array(code, v)
        if sys.byteorder != "little":
            arr.byteswap()
        data = arr.tobytes()
        return code.encode() + struct.pack("<III", len(arr), 0, len(data)) + data
    raise ValueError("bad property code %r" % code)


def _write_node(f, node):
    start = f.tell()
    name = node.name.encode("ascii")
    props = b"".join(_ser_prop(c, v) for c, v in node.props)
    f.write(struct.pack("<IIIB", 0, len(node.props), len(props), len(name)))
    f.write(name)
    f.write(props)
    for ch in node.children:
        _write_node(f, ch)
    if node.children:
        f.write(_NULL)
    end = f.tell()
    f.seek(start)
    f.write(struct.pack("<I", end))
    f.seek(end)


def write_binary_fbx(path, top_nodes):
    f = io.BytesIO()
    f.write(b"Kaydara FBX Binary  \x00\x1a\x00" + struct.pack("<I", FBX_VERSION))
    for n in top_nodes:
        _write_node(f, n)
    f.write(_NULL)
    f.write(_FOOT_ID)
    pad = ((f.tell() + 15) & ~15) - f.tell()
    f.write(b"\x00" * (pad if pad else 16))
    f.write(b"\x00" * 4)
    f.write(struct.pack("<I", FBX_VERSION))
    f.write(b"\x00" * 120)
    f.write(_FOOT_MAGIC)
    with open(path, "wb") as out:
        out.write(f.getvalue())


# scene builder ----------------------------------------------------------------------------
def P(name, ptype, label, flags, *values):
    """One Properties70 entry: P: name, type, label, flags, values..."""
    props = [S(name), S(ptype), S(label), S(flags)]
    for v in values:
        props.append(D(v) if isinstance(v, float) else I(v) if isinstance(v, int) and not isinstance(v, bool)
                     else S(v) if isinstance(v, str) else C(v))
    return Node("P", *props)


def _pn(name, cls):                 # object name as stored in binary FBX: "name\x00\x01Class"
    return S(name.encode("utf-8") + b"\x00\x01" + cls.encode("ascii"))


class _Mat:
    def __init__(self, oid, name, diffuse, texture):
        self.id, self.name, self.diffuse, self.texture = oid, name, diffuse, texture


class FbxScene:
    def __init__(self, unit_meters=True, creator="eod extract_all"):
        self._next = 1000000
        self.geoms, self.models, self.mats, self.texs, self.vids, self.conns = [], [], [], [], [], []
        self.unit_meters = unit_meters
        self.creator = creator
        self._tex_cache = {}

    def _id(self):
        self._next += 1
        return self._next

    def add_material(self, name, diffuse=(0.8, 0.8, 0.8), texture=None):
        """texture: bare file name (e.g. 'rd_1_c.png'), expected next to the .fbx. Returns a material handle."""
        m = _Mat(self._id(), name, diffuse, texture)
        self.mats.append(m)
        if texture:
            if texture not in self._tex_cache:
                tid, vid = self._id(), self._id()
                tn = Node("Texture", L(tid), _pn("tex_" + texture, "Texture"), S(""))
                tn.add(Node("Type", S("TextureVideoClip")))
                tn.add(Node("Version", I(202)))
                tn.add(Node("TextureName", S("Texture::tex_" + texture)))
                tn.add(Node("Properties70", children=[P("UseMaterial", "bool", "", "", 1)]))
                tn.add(Node("Media", S("Video::vid_" + texture)))
                tn.add(Node("FileName", S(texture)))
                tn.add(Node("RelativeFilename", S(texture)))
                tn.add(Node("ModelUVTranslation", D(0), D(0)))
                tn.add(Node("ModelUVScaling", D(1), D(1)))
                tn.add(Node("Texture_Alpha_Source", S("None")))
                tn.add(Node("Cropping", I(0), I(0), I(0), I(0)))
                vn = Node("Video", L(vid), _pn("vid_" + texture, "Video"), S("Clip"))
                vn.add(Node("Type", S("Clip")))
                vn.add(Node("Properties70", children=[P("Path", "KString", "XRefUrl", "", texture)]))
                vn.add(Node("UseMipMap", I(0)))
                vn.add(Node("Filename", S(texture)))
                vn.add(Node("RelativeFilename", S(texture)))
                self.texs.append(tn)
                self.vids.append(vn)
                self.conns.append(("OO", vid, tid, None))
                self._tex_cache[texture] = tid
            self.conns.append(("OP", self._tex_cache[texture], m.id, "DiffuseColor"))
        return m

    def add_mesh(self, name, positions, polygons, uv_sets=(), uv_indices=None, material_ids=None, materials=(),
                 custom_props=None, translation=(0.0, 0.0, 0.0), vertex_colors=None):
        """vertex_colors: optional per-vertex (r, g, b, a) floats 0..1 -> a colour layer (Blender: Color Attribute).
        uv_sets: per-vertex UV lists. uv_indices (optional): per-set list of per-corner indices into that set
        (flat, same order as the polygons' corners); default = the corner's vertex index."""
        gid, mid = self._id(), self._id()
        verts = array.array("d")
        for x, y, z in positions:
            verts.extend((x, y, z))
        pvi = array.array("i")
        corners = []
        for poly in polygons:
            n = len(poly)
            for k, v in enumerate(poly):
                pvi.append(~v if k == n - 1 else v)
                corners.append(v)
        g = Node("Geometry", L(gid), _pn(name, "Geometry"), S("Mesh"))
        g.add(Node("GeometryVersion", I(124)))
        g.add(Node("Vertices", AD(verts)))
        g.add(Node("PolygonVertexIndex", AI(pvi)))
        mats_for_layer0 = []
        if materials:
            if material_ids is None or len(set(material_ids)) <= 1:
                mi = [material_ids[0]] if material_ids else [0]
                g.add(Node("LayerElementMaterial", I(0), children=[
                    Node("Version", I(101)), Node("Name", S("")), Node("MappingInformationType", S("AllSame")),
                    Node("ReferenceInformationType", S("IndexToDirect")), Node("Materials", AI(mi))]))
            else:
                g.add(Node("LayerElementMaterial", I(0), children=[
                    Node("Version", I(101)), Node("Name", S("")), Node("MappingInformationType", S("ByPolygon")),
                    Node("ReferenceInformationType", S("IndexToDirect")), Node("Materials", AI(material_ids))]))
            mats_for_layer0 = ["LayerElementMaterial"]
        uv_nodes = []
        for si, uvs in enumerate(uv_sets):
            flat = array.array("d")
            for u, v in uvs:
                flat.extend((u, v))
            idx = array.array("i", uv_indices[si] if uv_indices else corners)
            uv_nodes.append(Node("LayerElementUV", I(si), children=[
                Node("Version", I(101)), Node("Name", S("UVMap" if si == 0 else "UVMap%d" % (si + 1))),
                Node("MappingInformationType", S("ByPolygonVertex")),
                Node("ReferenceInformationType", S("IndexToDirect")), Node("UV", AD(flat)), Node("UVIndex", AI(idx))]))
        for n in uv_nodes:
            g.add(n)
        col_node = None
        if vertex_colors is not None:
            cflat = array.array("d")
            for r, gg, b, a in vertex_colors:
                cflat.extend((r, gg, b, a))
            col_node = Node("LayerElementColor", I(0), children=[
                Node("Version", I(101)), Node("Name", S("Col")), Node("MappingInformationType", S("ByPolygonVertex")),
                Node("ReferenceInformationType", S("IndexToDirect")), Node("Colors", AD(cflat)),
                Node("ColorIndex", AI(array.array("i", corners)))])
            g.add(col_node)
        # layers: layer 0 = material + first UV set; one more layer per extra UV set (Blender's convention)
        def le(t, i):
            return Node("LayerElement", children=[Node("Type", S(t)), Node("TypedIndex", I(i))])
        l0 = Node("Layer", I(0), children=[Node("Version", I(100))])
        for t in mats_for_layer0:
            l0.add(le(t, 0))
        if uv_nodes:
            l0.add(le("LayerElementUV", 0))
        if col_node is not None:
            l0.add(le("LayerElementColor", 0))
        g.add(l0)
        for si in range(1, len(uv_nodes)):
            g.add(Node("Layer", I(si), children=[Node("Version", I(100)), le("LayerElementUV", si)]))
        self.geoms.append(g)

        m = Node("Model", L(mid), _pn(name, "Model"), S("Mesh"))
        m.add(Node("Version", I(232)))
        props = [P("Lcl Translation", "Lcl Translation", "", "A", float(translation[0]), float(translation[1]), float(translation[2])),
                 P("Lcl Rotation", "Lcl Rotation", "", "A", 0.0, 0.0, 0.0),
                 P("Lcl Scaling", "Lcl Scaling", "", "A", 1.0, 1.0, 1.0),
                 P("DefaultAttributeIndex", "int", "Integer", "", 0)]
        for k, v in (custom_props or {}).items():
            props.append(P(k, "int", "Integer", "U", int(v)))
        m.add(Node("Properties70", children=props))
        m.add(Node("Shading", C(True)))
        m.add(Node("Culling", S("CullingOff")))
        self.models.append(m)
        self.conns.append(("OO", mid, 0, None))
        self.conns.append(("OO", gid, mid, None))
        for mt in materials:
            self.conns.append(("OO", mt.id, mid, None))
        return mid

    def _material_nodes(self):
        out = []
        for m in self.mats:
            n = Node("Material", L(m.id), _pn(m.name, "Material"), S(""))
            n.add(Node("Version", I(102)))
            n.add(Node("ShadingModel", S("phong")))
            n.add(Node("MultiLayer", I(0)))
            r, g, b = m.diffuse
            n.add(Node("Properties70", children=[
                P("DiffuseColor", "Color", "", "A", float(r), float(g), float(b)),
                P("AmbientColor", "Color", "", "A", 0.0, 0.0, 0.0),
                P("SpecularColor", "Color", "", "A", 0.0, 0.0, 0.0),
                P("Shininess", "double", "Number", "", 20.0),
                P("Opacity", "double", "Number", "A", 1.0)]))
            out.append(n)
        return out

    def save(self, path, comment=""):
        t = time.gmtime()
        stamp = time.strftime("%Y-%m-%d %H:%M:%S", t) + ":000"
        hdr = Node("FBXHeaderExtension")
        hdr.add(Node("FBXHeaderVersion", I(1003)))
        hdr.add(Node("FBXVersion", I(FBX_VERSION)))
        hdr.add(Node("CreationTimeStamp", children=[Node("Version", I(1000)), Node("Year", I(t.tm_year)),
                 Node("Month", I(t.tm_mon)), Node("Day", I(t.tm_mday)), Node("Hour", I(t.tm_hour)),
                 Node("Minute", I(t.tm_min)), Node("Second", I(t.tm_sec)), Node("Millisecond", I(0))]))
        hdr.add(Node("Creator", S(self.creator)))
        hdr.add(Node("SceneInfo", S(b"GlobalInfo\x00\x01SceneInfo"), S("UserData"), children=[
            Node("Type", S("UserData")), Node("Version", I(100)),
            Node("MetaData", children=[Node("Version", I(100)), Node("Title", S("")), Node("Subject", S("")),
                                       Node("Author", S("")), Node("Keywords", S("")), Node("Revision", S("")),
                                       Node("Comment", S(comment))]),
            Node("Properties70", children=[P("DocumentUrl", "KString", "Url", "", "scene.fbx")])]))
        unit = 100.0 if self.unit_meters else 1.0
        gs = Node("GlobalSettings", children=[Node("Version", I(1000)), Node("Properties70", children=[
            P("UpAxis", "int", "Integer", "", 1), P("UpAxisSign", "int", "Integer", "", 1),
            P("FrontAxis", "int", "Integer", "", 2), P("FrontAxisSign", "int", "Integer", "", 1),
            P("CoordAxis", "int", "Integer", "", 0), P("CoordAxisSign", "int", "Integer", "", 1),
            P("OriginalUpAxis", "int", "Integer", "", 1), P("OriginalUpAxisSign", "int", "Integer", "", 1),
            P("UnitScaleFactor", "double", "Number", "", unit), P("OriginalUnitScaleFactor", "double", "Number", "", unit),
            P("AmbientColor", "ColorRGB", "Color", "", 0.0, 0.0, 0.0),
            P("DefaultCamera", "KString", "", "", "Producer Perspective"),
            P("TimeMode", "enum", "", "", 11)])])
        docs = Node("Documents", children=[Node("Count", I(1)), Node("Document", L(1234567890), S("Scene"), S("Scene"),
                    children=[Node("Properties70", children=[P("SourceObject", "object", "", ""),
                                                             P("ActiveAnimStackName", "KString", "", "", "")]),
                              Node("RootNode", L(0))])])
        mats = self._material_nodes()
        defs = Node("Definitions", children=[Node("Version", I(100)),
                    Node("Count", I(1 + len(self.models) + len(self.geoms) + len(mats) + len(self.texs) + len(self.vids)))])
        for nm, cnt in (("GlobalSettings", 1), ("Model", len(self.models)), ("Geometry", len(self.geoms)),
                        ("Material", len(mats)), ("Texture", len(self.texs)), ("Video", len(self.vids))):
            if cnt:
                defs.add(Node("ObjectType", S(nm), children=[Node("Count", I(cnt))]))
        objs = Node("Objects", children=self.geoms + self.models + mats + self.texs + self.vids)
        conns = Node("Connections")
        for kind, child, parent, prop in self.conns:
            args = [S(kind), L(child), L(parent)] + ([S(prop)] if prop else [])
            conns.add(Node("C", *args))
        top = [hdr, Node("FileId", R(_FILE_ID)), Node("CreationTime", S(stamp)), Node("Creator", S(self.creator)),
               gs, docs, Node("References"), defs, objs, conns, Node("Takes", children=[Node("Current", S(""))])]
        write_binary_fbx(path, top)
