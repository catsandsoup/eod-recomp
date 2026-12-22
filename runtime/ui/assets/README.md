# Paint Shop surfaces

The supplied 1920 × 1080 garage screenshot defines the appearance. The older remaster mockups describe workflows. Keep the live vehicle visible through the open center, the original crest at top left, the slanted navigation centered and the main tool card 32 design pixels from the right edge.

## Asset sources

These five original surface and sample images were generated with ImageGen and reduced to runtime size. The existing winged crest remains in `../paint_ui_assets.h`. Text, highlights, vector icons, borders, clipping and hit areas are drawn live. The generated images contain no labels or game imagery.

| File | Size | Direction and use |
| --- | --- | --- |
| paint_graphite.png | 256 × 256 | Low-contrast near-black brushed gunmetal with a cool sheen for glass and control faces |
| paint_enamel.png | 128 × 128 | Neutral white enamel with an overhead reflection, tinted by the actual paint color |
| paint_amber.png | 256 × 256 | Brushed bronze with a warm upper highlight for active tabs, primary actions and progress |
| paint_materials.png | 384 × 384 | 3 × 3 atlas with gloss, matte, metallic, pearl, chrome, weathered steel, oxidation, chipped primer and scuffs |
| paint_parts.png | 384 × 256 | 3 × 2 atlas with engine, suspension, aero, brake, reinforcement and stock assembly category illustrations |

The finish tiles use the current color for the four tintable materials. The vehicle renderer supplies the live material preview. Part illustrations identify categories only. The selected vehicle and career catalog supply the actual parts, prices and compatibility.

The controls use live drawing code in `paint_ui_kit.h`, `paint_ui_icons.h` and `paint_ui_samples.h`.

## GPU rendering

Open Garage from Career Drive Around. The game pauses simulation while the normal Plume Vulkan scene continues drawing the owned vehicle. Camera presets change the game camera. Only the selected owner's paint batches receive a working texture. Switching vehicles happens in Career. The UV workspace and gallery display 2D artwork. Without a live car the workspace shows the texture alone.

Controller navigation follows the [Xbox focus guidance](https://learn.microsoft.com/en-us/xbox/accessibility/xbox-accessibility-guidelines/112) and [SDL physical face positions](https://wiki.libsdl.org/SDL3/SDL_GamepadButton). Use D-pad for focus, A to select, B to cancel, bumpers for tabs and View to step focus. Left and right stick clicks undo and redo. Y opens or accepts camera controls. In Vinyls use X to access Tools, then aim with the left stick and paint with RT. The on-screen keyboard accepts X to erase and Start to confirm.

For a hardware capture, set `EOD_HEADLESS=1 EOD_HEADLESS_UI=1 EOD_MUTE=1 EOD_SCREENSHOT_OVERLAY=1 EOD_SCREENSHOT_WIDTH=1920 EOD_SCREENSHOT_HEIGHT=1080`. Verify the device log and run `tools/tests/r7_release_gate.py` against the resulting binary, build graph and linker map.


Run `python3 tools/embed_paint_ui_assets.py` at the repository root after replacing any PNG. Commit the regenerated `runtime/ui/paint_ui_surfaces.h` with its source images. The executable loads the embedded bytes.

## Live acceptance checks

1. Compare Base Paint at 1920 × 1080 with the supplied screenshot. Check the card at (1512, 134), its 376 × 378 bounds, swatches, preview color, recent and favorite paging, custom HSV, sampling and panel selection.
2. Check all six finishes under each lighting mode. Change material properties, preview wear and cancel. Check saved damage and applied comparison with a compatible career vehicle.
3. Place text and vinyl, orbit through all seven presets, resume and commit. Test grouped layers, undo, brushes, UV split and fill. Check keyboard, controller and mouse focus while scrolling.
4. Open Garage, inspect an installed part and a candidate, change vehicles and visit each library page. Exercise save, import, export, sharing, recovery and exit dialogs.
5. Repeat at 1280 × 720 and 1440 × 1080. Check for clipped controls, wheel input reaching the vehicle through panels, focus outlines and any default widget rendering.

The standalone command in `tests/paint_ui_smoke_test.cpp` checks PNG decoding and ImGui draw data without retail assets. Screen appearance and interaction in the game require a native build and game data.
