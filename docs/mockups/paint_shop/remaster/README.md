# Paint Shop remaster — visual implementation atlas

81 standalone 1920 × 1080 screen mockups across 11 player journeys. Open `index.html` locally to browse, filter, search, or step through the images at full resolution. The screenshots are visual specifications for the future native C++ Garage, Paint Shop, Parts and Design Library. They use the supplied EOD garage reference photographs and illustrative values, car appearances, parts icons, storage and network data. The underlying renderer, shader effects, gameplay, accessibility, file operations and network services must be implemented and validated against the implementation and interaction specifications.

The `manifest.json` records unique screen IDs, journey, UI mode, tab, status, input prompts, previous and next states, and screenshot filename. Journey IDs correspond to `docs/PAINT_SHOP_INTERACTION_SPEC.md`. Screen number is an atlas reading order; it is not a prescribed linear game navigation graph. Use the interaction specification for transition guards and cancellation semantics. The visual treatment is an original extension of the existing garage mockups.

The first 70 screens show the main journeys. States 71–81 add keyboard/mouse companions, with device-specific input prompts and a visible pointer. All files in this atlas are local. The viewer uses local JPEGs and embedded CSS and JavaScript.

## Screen inventory

### J01 — Quick Paint

| State | Player sees | UI mode |
|---|---|---|
| [01-garage-entry](01-garage-entry.jpg) | Garage · vehicle selected | Browse |
| [02-car-select](02-car-select.jpg) | Choose car and applied appearance | Vehicle selection |
| [03-base-paint](03-base-paint.jpg) | Base Paint · swatch focused | Browse |
| [04-swatch-preview](04-swatch-preview.jpg) | Swatch hover · preview without commit | Browse |
| [05-color-committed](05-color-committed.jpg) | Colour committed · unsaved working draft | Browse |
| [71-kbm-swatch-hover](71-kbm-swatch-hover.jpg) | KB/M · hover swatch, click to commit | Browse |

### J02 — Custom colour

| State | Player sees | UI mode |
|---|---|---|
| [06-paint-target](06-paint-target.jpg) | Choose paintable surfaces | Target selection |
| [07-custom-color-wheel](07-custom-color-wheel.jpg) | Custom color · wheel and exact fields | ColorEdit |
| [08-hue-adjust](08-hue-adjust.jpg) | Hue manipulation · live adjustment and cancel | ColorEdit |
| [09-color-rgb](09-color-rgb.jpg) | RGB values · keyboard/mouse precision | ColorEdit |
| [10-hex-keyboard](10-hex-keyboard.jpg) | Hex input · controller virtual keyboard | TextEntry |
| [11-eyedropper](11-eyedropper.jpg) | Eyedropper · sample authored surface | Pick surface |
| [72-kbm-color-wheel](72-kbm-color-wheel.jpg) | KB/M · drag color wheel and type exact value | ColorEdit |

### J03 — Materials & wear

| State | Player sees | UI mode |
|---|---|---|
| [12-finish-wear](12-finish-wear.jpg) | Finish & Wear · physically based material presets | Browse |
| [13-roughness-adjust](13-roughness-adjust.jpg) | Material slider · coarse, fine and exact adjustment | PropertyEdit |
| [14-opacity-adjust](14-opacity-adjust.jpg) | Layer opacity · 65% transparent | PropertyEdit |
| [15-wear-library](15-wear-library.jpg) | Authored wear · choose a reusable preset | Browse |
| [16-wear-inspector](16-wear-inspector.jpg) | Wear layer · amount, scale, mask and coat order | Browse |
| [17-light-damage-preview](17-light-damage-preview.jpg) | Inspection · light and damage comparison | CameraAdjust |
| [73-kbm-material-slider](73-kbm-material-slider.jpg) | KB/M · click, drag and enter roughness | PropertyEdit |

### J04 — Presets & Parts

| State | Player sees | UI mode |
|---|---|---|
| [18-presets-stock](18-presets-stock.jpg) | Choose editable racing preset or retail stock | Browse |
| [19-preset-options](19-preset-options.jpg) | Template add, replace or save variant | Browse |
| [20-stock-restore](20-stock-restore.jpg) | Restore stock · explicit dirty-design decision | Browse |
| [21-parts-browse](21-parts-browse.jpg) | Garage Parts · select compatible physical components | Browse |
| [22-part-fit](22-part-fit.jpg) | Part preview · physical fit and effects | Browse |
| [23-parts-layout-change](23-parts-layout-change.jpg) | Physical part changes · artwork compatibility resolver | Browse |
| [74-kbm-parts-browse](74-kbm-parts-browse.jpg) | KB/M · browse compatible parts and preview fit | Browse |

### J05 — Vinyl placement

| State | Player sees | UI mode |
|---|---|---|
| [24-vinyl-library](24-vinyl-library.jpg) | Vinyls & Decals · shape library and layer stack | Browse |
| [25-placement-ghost](25-placement-ghost.jpg) | Place vinyl · visible valid surface projection | Placement |
| [26-transform](26-transform.jpg) | Selected layer · direct transform mode | Placement |
| [27-projector-properties](27-projector-properties.jpg) | Projection settings · depth, angle and target | PropertyEdit |
| [28-mirror-dialog](28-mirror-dialog.jpg) | Mirror options · preserve readability or reflect geometry | Modal |
| [29-camera-flyout](29-camera-flyout.jpg) | Camera controls while transform is suspended | CameraAdjust |
| [75-kbm-transform](75-kbm-transform.jpg) | KB/M · direct handles, rotate and camera | Placement |

### J06 — Text & numbers

| State | Player sees | UI mode |
|---|---|---|
| [30-text-numbers](30-text-numbers.jpg) | Typography · semantic race number and style | Browse |
| [31-text-entry](31-text-entry.jpg) | Controller text entry · live semantic content | TextEntry |
| [32-text-mirrored](32-text-mirrored.jpg) | Number applied · linked readable left/right pair | Browse |
| [76-kbm-text-number](76-kbm-text-number.jpg) | KB/M · type race number and edit typography | Browse |

### J07 — Layers & groups

| State | Player sees | UI mode |
|---|---|---|
| [33-layer-manager](33-layer-manager.jpg) | Layer Manager · selected editable layer | Browse |
| [34-layer-context](34-layer-context.jpg) | Layer context menu · named actions | Context menu |
| [35-layer-multiselect](35-layer-multiselect.jpg) | Multi-select · select layers before a group operation | MultiSelect |
| [36-group-reorder](36-group-reorder.jpg) | Reorder group · candidate stack before commit | Reorder |
| [37-group-library](37-group-library.jpg) | Reusable group library · editable assets | Browse |
| [77-kbm-multiselect](77-kbm-multiselect.jpg) | KB/M · select multiple layers and group | MultiSelect |

### J08 — Brush & UV

| State | Player sees | UI mode |
|---|---|---|
| [38-brush-workspace](38-brush-workspace.jpg) | Brush tool · paintable surface reticle and settings | Brush |
| [39-fill-preview](39-fill-preview.jpg) | Fill tool · explicit masked target and preview | Fill preview |
| [40-erase-brush](40-erase-brush.jpg) | Eraser tool · remove selected artwork alpha without repainting | Brush |
| [41-uv-split](41-uv-split.jpg) | 2D UV / 3D split · guide and linked live preview | UV |
| [78-kbm-brush](78-kbm-brush.jpg) | KB/M · paint with mouse and adjust brush radius | Brush |

### J09 — Save & recovery

| State | Player sees | UI mode |
|---|---|---|
| [42-save-export](42-save-export.jpg) | Save & Export · project commands and own designs | Browse |
| [43-save-as](43-save-as.jpg) | First save / Save As · editable name and vehicle binding | Modal |
| [44-saving-applying](44-saving-applying.jpg) | Atomic Save & Apply · progress and cancellable work | Busy |
| [45-applied-success](45-applied-success.jpg) | Saved and applied · clean editor with confirmation | Browse |
| [46-unsaved-exit](46-unsaved-exit.jpg) | Unsaved exit · four clear alternatives | Modal |
| [47-save-failure](47-save-failure.jpg) | Save failed · retained previous revision and draft | Modal |
| [48-draft-recovery](48-draft-recovery.jpg) | Recovery · choose autosaved draft or applied design | Modal |
| [79-kbm-unsaved-exit](79-kbm-unsaved-exit.jpg) | KB/M · save or leave dirty work safely | Modal |

### J10 — Import/export & external edit

| State | Player sees | UI mode |
|---|---|---|
| [49-import-browser](49-import-browser.jpg) | Native file browser · controller reachable artwork selection | Modal |
| [50-import-preview](50-import-preview.jpg) | Import preview · transparent artwork and placement target | Modal |
| [51-export-template](51-export-template.jpg) | Export UV template · clean art and separated guides | Modal |
| [52-watch-external](52-watch-external.jpg) | External live-edit · watching working copy | Browse |
| [53-external-preview](53-external-preview.jpg) | External save detected · validate and accept one edit | External update |
| [54-external-conflict](54-external-conflict.jpg) | Conflict resolver · preserve both changed sources | Modal |
| [80-kbm-import-preview](80-kbm-import-preview.jpg) | KB/M · review imported transparent artwork | Modal |

### J11 — Library, gallery & room

| State | Player sees | UI mode |
|---|---|---|
| [55-My-Designs](55-My-Designs.jpg) | My Designs · local personal library | Browse |
| [56-community-gallery](56-community-gallery.jpg) | Community Gallery · compatible search and preview | Browse |
| [57-gallery-detail](57-gallery-detail.jpg) | Design details · inspect, creator attribution and permissions | Browse |
| [58-gallery-download](58-gallery-download.jpg) | Download and verify compatible material revision | Busy |
| [59-gallery-applied](59-gallery-applied.jpg) | Gallery design applied · creator and pinned revision visible | Browse |
| [60-remix-permission](60-remix-permission.jpg) | Remix permitted · create editable version with lineage | Modal |
| [61-remix-denied](61-remix-denied.jpg) | Baked-only design · use allowed, remix unavailable | Browse |
| [62-publish-review](62-publish-review.jpg) | Publication review · title, visibility and source permissions | Modal |
| [63-publish-progress](63-publish-progress.jpg) | Publish upload status · processing and server receipt | Busy |
| [64-published](64-published.jpg) | Published design · visible creator, revision and manage listing | Browse |
| [65-share-room](65-share-room.jpg) | Share with room or friend · explicit recipient choice | Modal |
| [66-incoming-room-offer](66-incoming-room-offer.jpg) | Incoming room offer · preview before accepting | Modal |
| [67-lobby-sync](67-lobby-sync.jpg) | Online lobby · per-player appearance synchronization | Browse |
| [68-gallery-offline](68-gallery-offline.jpg) | Gallery unavailable · local and cached work remains usable | Browse |
| [69-gallery-update](69-gallery-update.jpg) | Published version update · compare and keep pinned appearance | Modal |
| [70-report-hide](70-report-hide.jpg) | Report or hide design · real gallery moderation | Modal |
| [81-kbm-gallery](81-kbm-gallery.jpg) | KB/M · search, filter and inspect community designs | Browse |
