# Build brief: paintable bumpers and rims

Status: researched 2026-12-23, not built. Delete this file when the feature lands.
Line numbers are from the tree at `4cd7d77` plus uncommitted edits; `src/paint_studio.cpp` was being edited at the time (clean coat / `keep_rust`), so find by symbol. Start only after that work is finished.
"Verified" = read in code or measured from the retail files. "Check" = not proven, prove it before relying on it.

## Scope

- Three new paint targets: Front bumper, Rear bumper, Rims (one colour for all four). Each is Original (default) or painted.
- Bumpers: colour + finish + vinyls and text. Rims: colour only.
- Out of scope: wear or PNG import on bumpers, any artwork on rims, tyre colour, per-wheel colour, Bus bumpers, trailers, NASCAR/Phantom rims. Hide these targets where unsupported; never show a dead control.
- Existing designs must look identical. Absent data = Original.

## Core decision: separate coat textures, not the body canvas

Do NOT un-skip groups 12/13 in `is_car_livery_batch` and paint the main canvas. Verified reasons:

- Front and rear bumpers use the same texels on ALGAR, BULLDOG, CANNON, DURAND, GUERILLA, HUNTER, MOTH, PALO, ROCKET, VENOM (85-100%), and ORBITAL (~22%). They could never differ in colour.
- Bumper texels are also shared with the body on EMPIRE/TAXI (g12 with nose g1, 18%), VENOM (g13 with tail g10, 2%), and with the underside (g21) on TOP (~21%). `make_part_raster` rejects such overlaps, so `fill_part` would fail.
- Existing saved `albedo.png` files already have base colour over bumper texels; un-skipping would repaint bumpers on every existing design.

Instead, each painted part gets its own small texture, selected per draw batch. No main-canvas, UV or `layout_fingerprint()` change. Do not rename `MeshTriangle::part_name`: it is hashed into the fingerprint, and a mismatch makes `load_design` reject projected decals and imported designs.

## Verified facts

Bumpers
- 4SPS group (+24, low 16 bits): 12 = front (+z), 13 = rear (-z), on all 31 cars with bumpers. Bus uses `Bus2.tex`, which is not an accepted body atlas. Trailers have none.
- Rocket bumpers use VU program 0x2E0 at LOD 1-3, and the scan found no bumper batch at LOD 1-3 on any car without 0x2E0. Existing livery texture and finish path therefore applies.
- Most cars have no group 12/13 at LOD 4; DURAND and ORBITAL also none at LOD 3. Check what is drawn there.

Rims
- Wheel models live in `DATA/RES/RACE.RES`: `compact*`, `mid*`, `muscle*`, `busfrnt*`, `busrear*`. Textures: `ComTire.tex`, `Tire.tex`, `MusTire.tex` (64x64), `bustire.tex` (128x128).
- Rim = group 8 on one of those four textures. Tyre = group 0 on the same texture. `Tread.tex` (any group, including g8 in `mid3.mod`) stays stock.
- Trial tint gave clean rims on all four textures: `s = clamp(luma/110, .12, 1.35); rgb = coat * s`. Only group 8 samples the coat, so tint the whole texture.
- All wheel batches use program 0x2A8, not 0x2E0. Two places drop liveries for it: `native_feed.cpp:3287` (sets `p.livery_id = 0`) and `native_renderer.cpp:5296`. Both need a narrow exception.
- 0x2A8 has no specular (`M_SPEC` is 0x2E0 only), and the finish code requires `M_SPEC`. That is why rims are colour only.
- Texture alpha is in GS units here (`native_shaders.hlsl:375`, `a = t.a * va / 128`): 0x80 is opaque. Decode the tyre texture with `expand_half_alpha=false` and copy alpha unchanged. Alpha 255 would be wrong.

Wheel draw paths
- Attached wheels all end in `f_00220788` (callers `f_00220698`, `f_002206F8`, `f_00220718`). It is already wrapped in `src/hle_nascar_wheels.cpp:45`; extend that wrapper, do not add a second hook.
- `AppearanceScope` (`src/hle_paintkit.cpp`, `submit_vehicle_geometry`) covers only wheels drawn inside `f_00218C38`. The batch loop in `f_00218E68_cars` (`gen/rec_046.c:5606-5618`) and `f_0021A9B0` call the wheel functions outside it. Relying on the existing scope would colour some wheels and not others.
- Wheel object: +0 class, +4 flags, +8 car index, +12 side (read by the existing trace).
- Detached wheels: spawn is C++ `wheel_spawn()` in `src/debris_pool.cpp` (car index at phob+0x1E0, wheel at +0x1E4), drawn through `f_00220C60` -> `f_00220740`.
- Compatibility paint room: `f_002AE250` -> `f_002B1270` -> `f_00220740`, also outside the scope.

## Design

1. Data (`paint_studio.h`)
   ```cpp
   struct PartCoat { bool painted=false; uint32_t rgba=0xFFFFFFFFu; FinishKind finish=FinishKind::Solid; };
   struct PartCoats { PartCoat front, rear, rims; };
   ```
   Add to `Studio` and to `UndoSnapshot`; carry through begin/cancel/commit edit, preview, save worker copy, applied comparison, draft, reset to stock and preset replace. Setting a coat marks the design dirty.

2. Registry keyed by body livery id: `livery id -> {front id, rear id, rim id[4 tyre textures]}`. Every design already has a body livery, so race seats, career slots, split-screen, remote players and unique detached panels inherit coats from their existing binding. Clear coats with their livery. Tag coat ids with a reserved bit; check it cannot collide with `livery::gpu_id` (sets bit 63) or the 32-bit local ids.

3. Coat textures
   - Bumper: stock texture size, full-coverage opaque colour with light detail only: `coat * clamp(pow(luma/mean_luma_of_part, .35), .75, 1.2)`. This covers rust and chrome. Alpha 255 as body canvases do. Upload with `upload_livery_texture` + `set_livery_material`.
   - Rims: the tint above for each of the four tyre textures.
   - Cache by (source texture, part, colour, finish) so 128 cars do not duplicate work.

4. Selection (`queue_record`, `src/render_queue.cpp:277`), before the existing body filter:
   - accepted atlas + group 12/13: use the front/rear coat id, else 0 (stock, as now);
   - one of the four tyre textures + group 8: use the current wheel scope's rim id, else 0;
   - otherwise existing behaviour. Keep 20/21 skipped.
   Allow 0x2A8 at the two renderer gates only for tagged rim ids.

5. Wheel ownership
   - Attached: in the `f_00220788` wrapper resolve car index (+8) to its CarObj, look up that owner's appearance and open a scope. Check the index matches the key used by `visual_owner()`; compare both at runtime for all cars before trusting it.
   - The scope must honour the live editor rule in `submit_vehicle_geometry` (unsaved edits, applied comparison).
   - Detached: scope the `f_00220C60` draw from the car index saved at spawn. Check that its argument is the phob base.
   - Compatibility paint room: scope the wheel submission with the Studio's livery.
   - Never write guest RAM.

6. Save (`write_design` / `load_design`): optional `"part_coats": {"front_bumper": {"rgba":..,"finish":..}, "rear_bumper":.., "rims":..}`. Missing = Original. Also read it in `upload_saved_livery_for_car`, which loads `albedo.png` directly and never calls `load_design`.

7. Sharing (`paint_library`): baked-only packages drop `design.json`, so add coats to `ShareMetadata`, write/validate them in the revision description, and restore them where import rebuilds `source` (~`:427`). Editable packages: validate the new block.

8. Online: add coats to `livery::Offer` (put/get/valid), include them in `digest()`, compare them in `Download::offer`, fill them from `read_network_appearance`, register them in `bind_remote_appearances`. The reader requires exact length, so bump `kProtocol` 23 -> 24 (`netplay_wire.h:21`) and the assert in `tests/netplay_livery_test.cpp`. Including coats in the hash matters: two designs with the same body but different rims must not share an id.

9. UI (`overlay_core.cpp`, `PaintMode::PartTarget`): list Body, Front bumper, Rear bumper, Rims, with an Original button for the last three. Today the list is one entry per texture, not per panel. Use sentinel target values and route them in `ps_preview_color` / `ps_apply_color`. Swatch hover must preview live. Reset the target to Body when entering wear or PNG import, which also read `paint_target`. Hide finish controls for rims.

## Bumper vinyls (owner asked for these 2026-12-23)

Vinyls and text work on both bumpers, whether the bumper is Original or painted. Wear and PNG import do not.

Why today's code cannot do it: `projection::coverage` (`src/paint_projection.h`) blocks any texel shared by surfaces that disagree. Front and rear share texels on the Rocket and similar cars, so the artwork would be blocked. About 21% of bumper texels on ROCKET/CANNON/DURAND are also shared between visible and hidden faces of the same bumper, which would leave holes.

- Surface domain: Body, Front (group 12), Rear (group 13). Give `coverage()` and `frame()` a domain. Only triangles in the domain are rasterised, conflict-checked, or used by the `frame()` UV fallback search. `Occlusion` still uses the whole mesh.
- Inside a bumper domain do not block conflicts: first valid sample wins. Body keeps the current rule.
- Known limit, measured on LOD 1: left and right halves share texture on DIGIT (both bumpers), MOTH (both) and LIMO (front); about a quarter of the visible rear bumper overlaps on EMPIRE and TAXI. A vinyl there also appears mirrored on the other side. Show "This bumper mirrors its artwork side to side" for DIGIT, MOTH, LIMO front; do not block placement. All other bumpers show a vinyl once.
- `Layer` gets `surface` ("body" default, "front_bumper", "rear_bumper"), set from the clicked triangle's group. Persist it. A layer without the field stays Body, so old vinyls dropped on a bumper (invisible today) do not suddenly appear.
- UV-mode (non-projector) vinyls are Body only. A vinyl belongs to one surface and does not wrap from body to bumper. Mirror pairs: the counterpart must be in the same domain. Moving a layer to another surface updates `surface`.
- `projector_triangle` indices and `layout_fingerprint()` do not change.

Bumper canvas (only when that bumper has a visible vinyl; otherwise use the small coat texture)
- Same size as the body canvas. Base = stock texture scaled up, or the coat; then this surface's vinyl/text layers in layer order.
- One finish per bumper: the coat's finish, or stock material when Original. No per-vinyl finish on bumpers, so no extra material maps. Hide that control there.
- Fill texels outside the bumper's UVs (plus an 8 px margin for mips) with one constant so files and network data compress.
- Recomposite only the surface being edited.
- Resolution: ROCKET's visible bumper is about 114x13 px at stock size, so 456x52 at 2048x1024. Large numbers read well; fine text will be soft. Expected.

Saved files: `front_bumper.png`, `rear_bumper.png` beside `albedo.png`, written only when a canvas exists. `upload_saved_livery_for_car` must load them, because races never call `load_design`. Missing file = coat or Original.

Sharing: add both names to the package whitelist and raise the file-count allowance (`paint_library.cpp:139-142`); copy on export and import; require dimensions equal to `albedo.png`.

Online: bumper canvases are pixels, so they travel in the appearance payload, not the offer. Add codec tag 3 in `paint_network_raster.h`: existing body payload plus up to two length-prefixed bumper images, each validated. The existing halving loop shrinks everything together to fit the 16 MB relay / 64 MB direct budget.

Memory: a 2048x1024 bumper with mips is about 11 MB. Two on each of 128 cars would be about 2.7 GB, so cap remote bumper canvases at 1024x512 (about 0.7 GB worst case). Local cars keep full size.

## Order of work

1. Registry, bumper coats, selection. Rocket: red body, blue front, yellow rear.
2. Rim gates, wheel ownership, rim coats, including detached wheels and the paint room.
3. Save/load, undo, draft.
4. UI.
5. Bumper vinyls: domains, canvas, save files, placement.
6. Sharing, online (coats and canvases).

## Pass criteria (real `eod`, menus by player input)

- Rocket: front, rear and rims each a different colour, no rust showing, tyres unchanged.
- EMPIRE, TAXI, VENOM, TOP, ORBITAL: painting a bumper changes no body or underside pixel.
- Vinyl and text on ROCKET front and rear, different on each, no holes, on Original and painted bumpers; repeat on COYOTE, HUNTER, VENOM. DIGIT shows the mirror note.
- A vinyl near a bumper edge does not touch the body, and a body vinyl does not touch the bumper.
- One car per wheel type (compact, mid, muscle); rims coloured near and far, moving and stopped.
- Two of the same car in one race with different rims; AI cars stay stock.
- Bumper and wheel knocked off keep their colour and vinyls.
- A design saved before this change renders identically.
- Undo/redo, Original, draft recovery, cold restart, baked-only and editable share round trip.
- Split-screen, online host and guest, and 32/64/128 cars on rotating maps with no frame-rate drop.
- Extend `paint_studio_test`, `paint_library_test`, `netplay_livery_test`; no new test files. Look and feel: "Awaiting Human Visual/Feel Sign-Off".
