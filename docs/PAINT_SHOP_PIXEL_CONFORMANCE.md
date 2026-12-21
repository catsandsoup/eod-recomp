# Garage / Paint Shop pixel conformance

## Measurement contract

The 81 numbered JPEGs in `docs/mockups/paint_shop/remaster` are the approved visual targets. This document establishes measurable implementation failures against 18 priority states. Status is **open** unless stated otherwise. A working interaction or a new aesthetic treatment does not constitute visual acceptance.

- Reference canvas: **1920 × 1080** pixels, origin at the top-left. All rectangles below are `[left, top, right, bottom]` in reference pixels, edges exclusive. Bounds were read from local 960 × 540 copies of the actual 1920 × 1080 JPEGs and doubled. Border alignment uncertainty is ±2 px; a partial glyph edge or photographed object may have ±4 px uncertainty.
- Color values below were sampled using local JPEG-to-PNG conversion and RGB pixel decoding at the coordinates given. JPEG encoding and card gradients introduce slight variation. Use explicit reference tokens, then verify rendered appearance at the sample positions.
- Actual observations refer to the headless captures under the workspace's local `work/live-validation/final-screens` directory. `premium-01-garage.png` and `premium-03-paint.png` are the first visual pass. Earlier `final-*` and `*-pass1` images are explicitly dated observations, not new evidence about the latest binary.
- Render actual vehicle, design, account, layer, revision, part and download data. The images contain sample names, numbers, fleet inventory, rating and price information. Never fabricate values to reproduce the reference. Capture a deterministic matching fixture only if that real project state can be created.
- Keep the reference geometry as a design canvas. Use an aspect-fit transform for other viewport sizes, then explicitly validate keyboard, mouse and controller focus order, hit boxes and clipping. No game windows or audio are needed for these comparisons.

## Shared chrome and asset conflicts

| Surface | Reference bounds | Acceptance |
| --- | --- | --- |
| Header | [0,0,1920,76] | White condensed heading left x32 y16, divider, secondary breadcrumb at y26, colored status pill aligned within header; action cluster anchored right at x1888. |
| Navigation | [0,76,1920,130] | Centered tab labels at y98, selected amber label and 4 px underline y126–130. LB/RB or Q/E glyphs flank group. No nav scrollbar. |
| Editor vehicle stage | [0,130,1920,734] | Original vehicle and room rendered behind overlays; unobscured hero vehicle, no excess empty floor. |
| Dock | [20,738,1898,1020] | Border and heading inset 24 px. Consistent rows, bottom actions and no vertical clipping of required controls. |
| Footer | [0,1020,1920,1080] | Left interaction hints start x30 around y1040; right-aligned active input-device label, end x1888. |

Shared color sample positions from reference 03, converted and measured at source size:

| Position | RGB |
| --- | --- |
| Header (6,10) | #15181D |
| Navigation (6,100) | #12151A |
| Dock (36,748) | #1F242A |
| Inspector rail (1542,156) | #171A21 |
| Footer (30,1040) | #161920 |

Use neutral slate button faces, charcoal key/value rows, hairline borders, moderate 3–6 px corner radius, amber selected outlines/glow, solid amber action emphasis with dark text, green saved action/pill and muted red exit. Primary action, keyboard focus, selected value, disabled action, and destructive action have different visual semantics. Use the mockup's condensed heading treatment and legible regular sans for content; never use a uniform condensed typeface for every value. Sample reference button and focus edge colors per state when implementing the renderer.

**3D scene clash:** Mockup garage has high-detail corrugated walls, beams, fluorescent/skylight highlights, tooling, darker concrete and contact shadows. Actual native ISO scene has low-poly geometry, sparse props and visibly filtered/pixelated textures, bright pale ground and faceted body materials. The first premium hero fills x380..1356 versus reference x446..1410 at similar scale, but vehicle angle and silhouette differ. Reconstruct camera/framing/lighting and add ground contact shading and appropriate material sampling from real assets; higher-detail authored assets are a separate remaster workstream. A screenshot cannot substitute for a real interactive car. Pixel conformance of UI chrome should be assessed independently from matched scene fixture and vehicle rendering. Whole-image 1:1 comparison against illustrative mockup art cannot pass until the vehicle and scene are brought to that visual standard.

## State-by-state geometry and current failures

### 01 — Garage entry

Header: title x32 y16 and separator x162; breadcrumb x184 y26; SAVED [416,20,496,54]; Camera [1614,18,1746,58]; Return [1766,18,1888,58]. Navigation LB [642,90,678,118], Garage selected [686,78,800,130], Paint Shop center x874, Parts x1000, Design Library x1144, RB [1238,90,1274,118].

Stage vehicle tag [32,148,326,194]; right rail [1512,146,1892,716], heading x1528 y166; applied badge [1528,202,1876,234]; four property rows x1528–1876, y262–456, approx 46 px tall with 5 px spacing; Change vehicle [1528,654,1876,702]. Dock: actions [40,792,582,882], [590,796,1122,878], [1136,796,1668,878]; selected-car divider x1692 and selected card [1714,796,1876,972]; helper x44 y896.

**Observed premium-01:** Dock actual [16,740,1904,1024]; rail [1536,140,1902,726]; title x20. Header retains paint Undo/Redo/Save despite reference Garage header. Garage nav lacks Design Library tab, card target right is missing, and current selectable vehicle is a small text button on a second full-width row. Vehicle details have three sparse rows and no equivalent bottom action. Fix exact anchors, real details on right, selected-car thumbnail and tab geometry.

### 03 — Base Paint

Title x32 y16; breadcrumb x236 y26; status pill [462,20,544,54]. Header controls: Undo [1302,14,1356,60], Redo [1376,14,1430,60], Camera [1448,18,1618,60], Save [1636,14,1798,60], Exit [1818,14,1888,60]. Tabs: LB [296,90,334,118], selected Base Paint [344,78,482,130], subsequent centers x570,748,942,1128,1314,1490, RB x1582.

Right rail [1512,146,1892,716], heading x1528 y166; Region [1528,198,1876,244], Material [1528,250,1876,290], Current design [1528,298,1876,340], Select region [1528,660,1876,702]. Dock title x44 y756; three palette categories [1190,800,1282,844], [1290,800,1382,844], [1388,800,1502,844]. Palette x44–1500, each swatch ~114 px wide, column step 122 px. Rows y858–900, y906–946, y954–996. Current Paint divider x1524; heading x1546 y756. Current and preview chips [1546,820,1704,870], [1716,820,1876,870], labels y798, hex values y882; Custom color [1546,916,1748,960], Target [1758,916,1876,960].

Measured reference RGB at centers x=102+122i, i=0…11; rows y=878,926,974:

```text
E9E8E4 BEC2C3 85888D 373B3E 131416 F3D745 D8A226 A9562E C82020 AE1D22 6E2222 4D1725
B94725 4B9FCB 2374A9 234F98 123B67 142A53 172434 27575B 516D70 2A5E2D 427A31 265038
263B2A 5A4031 785539 663E34 777674 B1AAA0 D09493 AA786F C06225 965745 664B76 E7BF82
```

Rusty Red's shown exact value is #C82020. Each actual swatch must commit its displayed RGB and preserve its semantic name/ID; if catalog values change, migrate or update tests, and retain existing designs' stored RGB. Do not substitute sampled JPEG appearance while applying a different underlying color.

**Observed premium-03:** actual palette [34,834,1488,998], row one starts 24 px high; colors and order differ, three categories absent, right rail [1566,140,1902,726] and bottom region action appears midway rather than anchored; current/preview chips and geometry differ, second Target control clipped. Hovered preview is allowed but reference saved-state fixture has matching current/preview and Rusty Red selection. Capture saved and preview states separately.

### 07 — Custom color wheel

No right stage inspector. Dock [20,738,1898,1020]; color wheel [40,802,250,1010]; HSV/RGB/HEX tabs occupy x256–478, y800–844; HSV bars x406–790 centered y880,936,990 with values x828. Palette/actions divider x1510; heading x1532 y756, paired chips x1532–1876 y820–870; Add favorite/Eyedropper y912–952, Apply/Cancel y964–1010. Candidate-only stage tag x32 y148. This is a fill-disk color wheel including saturation/value preview, not a triangular picker in the screenshot.

**Observed premium-controller-custom-color:** right stage rail remains; ring and triangle [34,802,278,1006]; HSV/RGB x552 and x628, HEX tab absent; numerical bars are short ImGui controls centered x552..946; current/preview at y1000, actions below dock clipping. Resolve wheel geometry using custom draw/input behavior if the native picker cannot conform. Do not silently commit preview.

### 12 — Finish & Wear

Right Finish rail [1512,146,1892,716]; five rows x1528–1876, y200–436; Edit properties [1528,654,1876,702]. Paint Finishes dock title x44 y756. Six cards x44–1618, y796–912, about 254 px each, with ~64 px diameter material spheres and labels. Lighting Preview divider x1640; four options x1664–1876, y796–1010.

**Observed 12-finish-wear-pass1:** text-only cards across almost entire dock x34..1890 with no material spheres; different card order (Gloss/Metallic/Matte…), three raw sliders directly below and only switch-lighting action. Reference illumination cards are Garage, Daylight, Night and Compare applied. Render each real finish sample under a common light, use actual material settings, and expose independent authored wear through its intended interaction. Night or compare states require real implementation and verified results.

### 21 — Parts browse

Garage chrome. Left categories [30,146,382,718]; 6 category rows x44–366 y196–496. Right Selected Part [1512,146,1892,716]; four property rows x1528–1876 y198–386; Preview options [1528,654,1876,702]. Four cards [44,796,492,972], [506,796,952,972], [968,796,1414,972], [1428,796,1876,972]; icon well on upper half, label and status below.

**Observed final-74-career-parts:** no left or right panel; unlocked mechanical upgrades are plain rows near x34 y800 up to x914 y920. Their real effects are available; mockup wheel/bumper/hood/trim categories, meshes and option counts are separate missing functionality. Create actual groups/cards for implemented parts. Reserve visual geometry for completed physical part fitment, and never claim fake wheel meshes, counts or compatibility.

### 27 — Projector properties

Left Layers [30,146,382,718], header x44 y166, count x44 y210; Add [268,202,366,242]; rows [44,248,366,300] stepping ~60; thumbnail/visibility x54–132, layer title x140 and opacity x312. Group/New layer y570–612. Right Projection [1512,146,1892,718]; six rows x1528–1876 y202–482, step48; Show cage y508–550; Commit y556–604. Pose mockup side profile body x382–1512 y394–728, gizmo approx [836,510,1032,638]. Dock: heading x44 y756, divider x1690, Mode [44,798,848,844], Mask [860,798,1668,844]; depth x192–766 y876, angle x1008–1578 y876; explanation banner [44,910,1668,960]. Property Edit buttons x1712–1876 at y796–954, Commit central.

**Observed final-27-surface-projection:** actual layer rail [16,144,352,724] text-only rows, right rail [1566,144,1902,724] with raw transform values; hero is 3/4 view, smaller than profile target; bottom four-column sliders left-aligned with unused space and required buttons clipped. Provide exact projector controls, eligible-surface target, truthful occlusion/mask state, and clear visible Commit/Cancel. Check preview and committed projected artwork against the real selected surface.

### 29 — Camera flyout

Same left rail, side-profile stage and paused gizmo as 27. Right floating window [1598,170,1884,660], nine compact rows x1608–1874 y218–652 with step ~48. Bottom Camera Adjust header x44 y756, suspended transaction explanation y804, compact presets and Done x44–804 y834–882. No central darkening overlay.

**Observed final-29-camera-suspended:** old center modal [360,196,1560,884] blocks car entirely. The current source has since moved this mode to a bottom dock; recapture before acceptance. Verify that the selected projector remains paused and visible, and Cancel restores camera without modifying design.

### 36 — Group reorder

Left Layer Stack [30,146,382,718], actual parent group row and distinct indented child rows. Commit order near x44–366 y612–660. Right Group Order [1512,146,1892,718], name/previous/candidate rows x1528–1876 y200–338, warning text y350–410, Commit y420–466, Cancel y472–520. Dock heading x44 y756; explanatory text y804 and Move up/Move down/Commit/Cancel row x44–624 y836–882.

**Observed final-36-group-order:** side rail has flat layer names only; bottom shows first two rows of 6 with tiny action buttons and a partially visible Reorder group entry, no dedicated candidate/previous order inspector. Build a true reorder state from the transaction, with truthful indices, indentation and primary commit. Test candidate preview, cancel and undo as independent states.

### 44 — Saving and applying

Centered dialog [520,306,1400,844], title band y306–384; design and completion % at y416–438, progress bar x548–1372 y456–474; three step rows x548–1372 y494–656; explanation y680–728; footer [520,758,1400,844], Cancel pending [1146,776,1374,826], heading status SAVING.

**Observed 44-async-save-pass1 and 44-save-progress-pass1:** both record the preceding Save As keyboard, not progress, so there is no visual proof of progress yet. Instrument a deterministic fixture or controlled delay in the save state, capture actual progress/cancellable boundary, and verify the existing applied design remains active until commit. Do not display invented percentage or make unsafe cancellation available.

### 50 and 80 — Image import (controller / keyboard and mouse)

Dialog [364,310,1556,842], header y310–388 with filename x392 y330. Preview well [394,442,956,654], actual contained thumbnail at its center; key/value properties x966–1526 y416–680 (file type, dimensions, color space, import as, aspect); explanation x394 y704; footer y756–842, Cancel [1076,774,1218,824] and Place [1228,774,1528,824]. KB/M state swaps footer to Tab/click, Enter Confirm, Esc Cancel; close glyph Esc; footer actions x1150..1528.

**Observed final-80-transparent-import:** outer [360,196,1560,884], no heading band, actual full machine path displayed, tiny checkerboard artwork [378,272,550,446] left aligned, target and three full-width actions at y486..734. Keep transparent checkerboard within the large preview well to distinguish alpha. Derive shown filename/type/dimensions from parsed file; represent only verified color space, aspect and actual import target. Controller and mouse confirm state must both work with visible primary button.

### 54 — External edit conflict

Dialog [364,224,1556,928]; title band bottom y302, conflict explanation x394 y336. Equal preview wells [394,376,954,540] and [966,376,1526,540], captions at y552. Four options x392–1526 from y590–816. Footer y842–928: Defer [1150,858,1276,908], safe Import new layer [1288,858,1528,908].

**Observed final-54-external-conflict:** oversized dialog, working copy absolute path, three full-width external-open controls dominate top; conflict previews only approx [294,498,420,560] and [448,488,612,568] in actual 1920 screenshot, rather than centered matched wells. Resolve with compare wells, preserved labels and explicit safe default preserve-both action. Replacing current requires explicit choice; stop watching and defer remain grounded in real state.

### 56 and 81 — Community gallery (controller / keyboard and mouse)

A distinct full-screen library, with title DESIGN LIBRARY x32 y16, compatibility breadcrumb x302 y26 and Online pill [624,20,712,54]. Header filter/back at x1652–1888, nav [0,76,1920,130], centered tabs x582–1340.

Left region [32,154,1152,908], right listing inspector [1178,154,1888,906]. Left heading x32 y160; Publish [964,154,1152,198]; Search [32,210,398,254], Vehicle [410,210,776,254], Sort [784,210,1152,254]; secondary filters y270–310. Three-by-two cards at [32,326,398,560], [410,326,776,560], [788,326,1152,560] and second row y574–802. Each image has 10 px interior margin and occupies y336–488 of first row. Title and creator/permission below. Count x32 y838; Load more [996,816,1152,858]. Right title x1198 y174, compatibility badge x1754–1868, creator y224, hero [1198,260,1868,590], property rows x1198–1868 y606–772, View [1198,786,1868,834], Favorite y848–890 only with real backing. 81 highlights Search and exposes actual typing, Q/E, F6, Escape.

**Observed final-81-community and 56-community-list-pass1:** car stage remains largest surface, Design Library is a nested scroll dock [16,740,1904,1024], actual card begins x32 y980 with image and metadata extending past footer. No standalone library navigation/header, listing grid or inspection panel. This fails the reference composition. Build a distinct library context using real items, compatible layout, immutable revisions and verified thumbnails. Empty/offline/fewer-than-six results must remain accurate and show genuine available actions rather than fabricated contents. Missing ratings/favorites/sort modes require separate implementation.

### 57 — Gallery detail

Same full-screen title and tabs as 56. Left frame [32,202,1152,948], verified preview [52,220,1132,714], Previous/View/Next [52,726,1132,770]; attribution footer x32 y980. Right [1178,154,1888,998], title x1198 y174, creator y244, information rows x1198–1868 y282–550, primary action [1198,588,1868,640], secondary rows y650–980.

**Observed final-57-gallery-detail:** generic editor modal [256,64,1664,1014] with 360×202 px image [272,306,634,508]; car itself uses a fraction of that thumbnail. Full-width action rows with identical weight, no full-screen library. Render verified preview larger and keep true rights/compatibility/revision/size visible. Actual Save/Apply/Remix remain separate choices; do not advertise unimplemented favorite/view creator or popularity. If side orbit is added, the verified design must remain preview-only until apply.

### 62 — Publish review

Dialog [364,200,1556,952] with two-column body: left metadata rows x392–954 y336–550 and visibility segmented control y558–604; right preview x966–1526 y308–466 and revision/visibility/rights rows y480–634. Editable remix and artwork rights consent x394–1526 y652–704 and y720–772. Immutable revision warning [394,788,1526,840]; footer y866–952 with Cancel [1038,884,1182,934], Preview listing [1192,884,1372,934], Publish [1382,884,1528,934].

**Observed final-62-review-exported:** actual large modal [254,64,1664,1014]; narrow preview x272–662 near top, metadata and permission stacked full-width; Publish is below viewport and requires scrolling. Condense data into named rows, grouped selection modes and fixed action footer. Publishing requires package verification, explicit permission and genuine service state. No false success or implied external hosting.

### 69 — Newer gallery revision

Full-screen My Designs behind dialog [364,350,1556,802]. Title band y350–428. Two revision cards [392,452,958,642] and [966,452,1526,642] with equal previews plus immutable revision labels and current/pinned state. Explanatory line x394 y668, separator y714; Keep current [1038,734,1240,784], Download & preview [1252,734,1528,784].

**Observed final-69-new-version:** stacked on gallery detail modal; old tiny preview at x272 y308, new tiny image x272 y844, new action below bottom viewport. Use two equal side-by-side verified versions, keep current applied appearance pinned, and require explicit apply after previewing newest revision.

### 75 — KB/M transform

Left Layers [30,146,382,718], right Transform [1512,146,1892,718]; selected layer chip x1528 y202 and preview chip near x1800; seven labelled slider rows x1528–1876 at center y260,308,354,402,450,498,544; Tool options [1528,590,1876,632]. Stage side-profile with projector handle cage. Dock heading x44 y756, mode row x44–684 y796–842 (Move, Scale, Rotate, Skew, Alignment, Mirror), property values x44–1640 y852–898, explanatory line y914; divider x1664, Apply [1688,796,1876,842], Cancel [1688,852,1876,896]. Footer lists direct drag, Shift aspect lock, rotate shortcut, orbit, Enter Apply/Esc Cancel.

**Observed final-75-restored-transform:** actual left rail same as projector, right contains terse text and no slider controls; lower dock repeats U/V/width/height/rotation/skew with bottom actions off-screen. Keep real axis/units: reference publishes cm and percentage; these need valid surface-space conversion before showing centimetres. Don't label UV coordinates cm. Use the reference's right inspector and bottom tool modes; make mouse handles, focus, fine input, apply/cancel real. Verify the transform can be committed via visible button and Enter and rolled back via Esc.

## Acceptance pipeline

1. Record the reference ID and capture filename, viewport size, mode, input device, fixture revision, selected vehicle/design/part, expected enabled controls, and actual UI tree. Match fixture state, not sample content invented by the mockup. A captured preceding screen is a coverage gap.
2. Capture at 1920 × 1080 through the existing local headless LiveLink path. Match UI rectangle coordinates against this document at ±2 px for container edges and ±4 px for internal text/icon placement; tolerate content-dependent measurement only when labels or real data differ. Compare sampled flat panel colors within 3 RGB units on each channel; use a separate mask for text, focus glow, dynamic preview and photograph/asset differences. Record exact max/mean errors, not generic assertions. Test additional 1280×720 and 2560×1440 plus a narrower aspect.
3. Enforce visible primary/cancel buttons in all states without scrolling. Verify mouse hitboxes match rendered controls, invalid/disabled state is visible, focus border tracks controller/keyboard selection, footer hints reflect device and mode. Verify transitions by actual clicks and pad navigation.
4. For interactive effects validate candidate-vs-applied behavior, reversible edit transaction, save failure/cancel, gallery permission/download/update and no hidden or placeholder functionality. Use source/model/loopback automated tests as additional evidence. For physical part cards compare actual mesh/fit and real compatibility.
5. Record screenshots, per-state comparison, failures, renderer/asset gaps, and semantic issues. Reject any state if required UI controls are hidden, wrong function, wrong geometry or falsely claim a capability. Promote to conformance only after a matching capture and verified interaction both pass. Evaluate scene/vehicle quality separately against reference, and explicitly document any asset work still open.

## Rendering implementation direction

The current ImGui layout calculates many controls relative to text widths and available region, while the reference uses fixed, aligned tracks and deliberately separated panels. Adopt a reference-coordinate layout with explicit scaled rectangles, desktop DPI conversion, and custom styled controls driven by the existing IDs and state model. ImGui may continue to supply input, focus, editor and rendering primitives. Use custom ImDrawList drawing for bevels, gradients, fills, borders, tab underline and circular swatches; use one coherent hit target/focus registry for each visual element. For library and dialog compositions, separate reusable layout functions from paint operations, provide scrollable results only inside intended grid, and keep committed action bars pinned. This preserves semantic controller/KB/M support and allows exact screenshot checks. A replacement UI renderer is appropriate only if the reference layout and interaction requirements cannot be met through the existing primitives.

Never use static mockup JPEGs as UI textures or replica screen backdrops. Reference chrome must be interactive and real data-driven.

### Offline conformance measurement example

Run the repository tool `python3 tools/paint_shop_pixel_check.py` with the reference JPEG, actual screenshot PNG and `--layout base`, `garage`, `library` or `no-rail`. The script uses only installed sips and Python standard library, prints sampled RGB errors, estimated reference/actual boundaries, estimated edge offsets and ambiguity flags, and includes all 36 palette references and actual reference-center samples in base mode. Edge gradients can mistake texture/decorative lines for panel edges; compare the offsets with the drawn rectangle or UI-tree geometry before deciding pass/fail.

First measured premium-03 baseline: mean flat-panel color channel error 6.6, maximum channel error 16; estimated header bottom −7 px, nav bottom −4 px, footer top −12 px, dock top +7 px, dock left −5 px, rail top −19 px, rail bottom −9 px, right rail edge +14 px. Left rail edge was ambiguous. These numbers diagnose the first capture only; they must be recomputed for every new build.

### Reference layout pass 1, measured 1920 × 1080

- In `reference1-03-rusty-red.png`, all 36/36 swatch center RGB values exactly matched the reference samples (maximum channel error 0). The committed Rusty Red value was #C82020. Header, nav, dock and right inspector color samples matched exactly. Mean panel sample error fell from 6.6 to 2.6 after the reference-coordinate revision; the remaining 13-channel difference at the footer sample includes a different device-specific prompt. Container edge detection remains heuristic and should be reconciled with actual rectangles.
- Real headless controller regression: LB/RB selects the paint tab, D-pad moves swatch focus from Rusty Red to the next reference swatch, A applies #AE1D22 and leaves the editor in browse mode. X opens custom color, B cancels, Y opens the visible camera flyout and B returns. The former wrong-action on A was reproduced and fixed by making semantic focus authoritative.
- Real loopback gallery UI toggled a local favorite, switched Most liked sort, and recorded a genuine like through the gallery client (the button changed to Unlike). This is live interaction evidence, with remaining thumbnail/layout verification and public deployment tracked separately.
- The material regression revealed transparent imported artwork could disable the authored base material on save and in the race renderer. It now preserves base material selection and is covered by the passing PaintStudio regression.

### Final measured pass, actual current executable

The final Base Paint screenshot matches all 36 reference swatch center RGB values with zero channel deviation. Header, navigation, dock and inspector flat patch colors each have zero channel deviation. Mean flat-panel patch deviation is **0.6 RGB units**, with a maximum of **5** at the footer prompt. This measures selected flat colors; whole-frame or all-state identity remains unproven.

Headless 1920×1080 captures verify the actual reference-aligned Garage, Paint Shop, controller color state, custom color wheel, material cards, Night/Neutral/applied comparison, projector, unobscured camera flyout, transparent import, gallery grid/inspection with genuine thumbnail, and draft recovery. Live controller confirmation, Save & Exit, Draft & Exit/recovery, Discard Unsaved & Exit all reached their intended state. At 1280×720 the swatches and target/custom color controls remained inside the viewport, and the color wheel opened and cancelled.

The native room, vehicle shape, engine detail and combined trim atlas remain visually distinct from concept art, particularly full body recolor of headlights/grille/bumper. A verified material partition or authored trim mask and rebuilt visual assets are necessary for full-frame parity. The reference includes multiple illustrative cars, names and ratings; the local gallery exposes its real data and uses a deterministic, filled actual thumbnail camera. No invented data appears in the fixture. Other reference states retain their measured failure/acceptance notes until equivalent captures and interactions are verified.
