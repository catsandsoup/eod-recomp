Eve of Destruction Remaster preview build. It brings everything added since 1.1.1. You need your own North American game disc (SLUS_209.10). No retail game data, NASCAR disc data or personal mods are included.

**Downloads**
- `eod-win64.zip`: Windows 64-bit. Unzip it and double-click `eod.exe`.
- `eod-macos-arm64.dmg`: Mac with Apple silicon. Open it and drag the app to Applications.
- `eod-linux-x86_64.tar.gz`: Linux test build.

This is a preview, so expect rough edges. Please report anything that looks or feels wrong.

## New since 1.1.1

### One menu for everything
- The game starts in the new Play Hub. Every setting lives there, and the separate setup program is gone.
- Career, Solo, 2–4 player split-screen and Online all start from the same hub. Finishing or quitting a race returns you to it.
- Mode and map browsers, custom rules, and a Cheats tab kept separate from Mods.
- Plain-English labels throughout. Menu music starts at 0%, and each audio channel has its own slider.
- Built for controllers. L1/R1 switch the top tabs, and L2/R2 switch sections and pages. Each player who connects a controller gets a seat (P1–P4) for split-screen.

### Accessibility
- A short setup screen the first time you launch: text size, high contrast, and menu buttons.
- Text and menu size go up to 200%, and the layouts stay readable at that size.
- High-contrast mode. Warnings never rely on colour alone.
- Menu buttons can be remapped.
- **Reset Defaults** now asks before wiping a page.

### Mods
- A built-in mod library and mod manager on the MODS tab. Turn mods on and off, filter them, and see details. Mods you made appear under MY MODS, and mods shared with you under SHARED WITH ME.
- No account is needed to use mods.
- Offline games always use your own mods. There is a switch to turn them all off.
- Online, the host decides which mods are used (up to 16), and guests receive them automatically. When you leave the lobby, your own mods come back.
- Music mods now play in-game.

### Bigger races and battles
- Grids of up to 128 cars in every mode, including battles.
- The host sets the match rules for each mode.
- More cars to choose from.

### Online
- Live 2-player split-screen online, mod streaming to guests, and USB microphone support with hot-plug.
- Stronger lobby and grid sync between Windows, Mac and Linux.

### Graphics and performance
- Much faster rendering: far fewer draw calls, the whole track kept in video memory, and high frame rates at 4K and 5K.
- Live resolution, widescreen and field-of-view changes with no restart and no black bars. Uncapped frame rate, plus an optional FPS limit.
- Sharper widescreen detail, permanent debris, and a fix for the flickering patch on screen.
- All race camera views are on the view button, and your own car's shadow is fixed.
- Windows gamepads use SDL3.

### Track building
- The World Editor is now native and built into the same codebase: live map sync with the game, and test-play straight from the editor.
- Tracks are pre-processed (cooked) for faster loading, with a retry option if cooking fails.

### Reliability
- Logging and automatic crash reports, with a Verbose Mode toggle in-game.
- Audio stall fixes.

## Known issues
- New menus and mod screens are waiting for hands-on testing on real hardware. Please report any layout or controller problems.
- Online mods are limited to 16 per match.
- NASCAR cars and the modded Phantom are not bundled. Importing NASCAR requires your own disc.
- No 32-bit Windows build this time.
