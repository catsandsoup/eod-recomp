"""
blender_build_fbx.py - combine an extract_all.py output folder into ONE FBX, sorted into layers.

    blender --background --python blender_build_fbx.py -- <folder> <out.fbx> [layers]

<folder>  the <TRACK> folder written by extract_all.py (contains layers.json, visual/, collision/, roads/)
layers    all (default) | collision | visual | a comma list of collection names, e.g.
          Visual_static,Visual_optional-terrain,Collision_terrain,Roads

Collections made:  Visual_<category> (static, optional-terrain, display-object, dyno, billboard, sky),
                   Collision_terrain, Collision_barriers, Roads
Input OBJs are right-handed Y-up metres; the FBX is written Y-up, metres, transforms baked.
Works on Blender 3.2+ (uses the new OBJ importer; falls back to the legacy one on older versions).
"""
import json
import os
import re
import sys

import bpy

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
if len(argv) < 2:
    raise SystemExit("usage: blender --background --python blender_build_fbx.py -- <folder> <out.fbx> [layers]")
root, out_fbx = os.path.abspath(argv[0]), os.path.abspath(argv[1])
want = argv[2] if len(argv) > 2 else "all"

layers = json.load(open(os.path.join(root, "layers.json")))
vis_cat = layers["visual_objects"]            # object name -> category


def wanted(coll):
    if want == "all":
        return True
    if want == "visual":
        return coll.startswith("Visual_")
    if want == "collision":
        return coll.startswith("Collision_")
    return coll in [s.strip() for s in want.split(",")]


def import_obj(path):
    before = set(bpy.data.objects)
    if hasattr(bpy.ops.wm, "obj_import"):
        bpy.ops.wm.obj_import(filepath=path, forward_axis='NEGATIVE_Z', up_axis='Y')
    else:
        bpy.ops.import_scene.obj(filepath=path, axis_forward='-Z', axis_up='Y', split_mode='ON')
    return [o for o in bpy.data.objects if o not in before]


def collection(name):
    c = bpy.data.collections.get(name)
    if c is None:
        c = bpy.data.collections.new(name)
        bpy.context.scene.collection.children.link(c)
    return c


def move(obj, cname):
    c = collection(cname)
    for old in list(obj.users_collection):
        old.objects.unlink(obj)
    c.objects.link(obj)


def base_name(n):
    return re.sub(r"\.\d{3}$", "", n)


bpy.ops.wm.read_factory_settings(use_empty=True)
counts = {}


def place(objs, chooser):
    for o in objs:
        cname = chooser(base_name(o.name))
        if cname and wanted(cname):
            move(o, cname)
            counts[cname] = counts.get(cname, 0) + 1
        else:
            bpy.data.objects.remove(o, do_unlink=True)


# visual scene -----------------------------------------------------------------------------
if any(wanted("Visual_" + c) for c in set(vis_cat.values())) or want in ("all", "visual"):
    objs = import_obj(os.path.join(root, layers["visual_obj"]))
    place(objs, lambda n: "Visual_" + vis_cat.get(n, "static"))

# collision -------------------------------------------------------------------------------
if wanted("Collision_terrain") or want in ("all", "collision"):
    objs = import_obj(os.path.join(root, "collision", "collision.obj"))
    place(objs, lambda n: "Collision_terrain")
if wanted("Collision_barriers") or want in ("all", "collision"):
    objs = import_obj(os.path.join(root, "collision", "boundaries.obj"))
    place(objs, lambda n: "Collision_barriers")

# roads ----------------------------------------------------------------------------------
if wanted("Roads"):
    for rel in layers.get("roads", []):
        objs = import_obj(os.path.join(root, rel))
        place(objs, lambda n: "Roads")

if not bpy.data.objects:
    raise SystemExit("nothing to export for layers=%r" % want)

for o in bpy.data.objects:
    o.select_set(True)
bpy.ops.export_scene.fbx(
    filepath=out_fbx, use_selection=False, object_types={'MESH', 'EMPTY'},
    axis_forward='-Z', axis_up='Y', global_scale=1.0, apply_unit_scale=True,
    apply_scale_options='FBX_SCALE_NONE', bake_space_transform=True,
    path_mode='COPY', embed_textures=True, use_mesh_modifiers=True, mesh_smooth_type='OFF',
    add_leaf_bones=False)
print("FBX written:", out_fbx)
print("objects per collection:", counts)
