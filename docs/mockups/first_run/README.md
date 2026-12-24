# First run: getting the game's files (mock-up)
Status: BUILT 2026-12-24 in `runtime/ui/setup_screen.cpp`. Replaces `V.find` and `V.install` in `../unified_ui/to-build/index.html`; `V.first` (text size, contrast) still follows on the first Home visit. `current/art/` holds smaller copies of `runtime/ui/pictures/`, which are already inside the exe.

## Use
Open `current/index.html`. Arrows, Enter, Esc, mouse or controller. The blue strip jumps to any state.

## Flow
start -> Developer's copy (a disc image found on this computer, never a download) | pick -> copy -> ready -> Home. No page needs a file the player does not have yet.

## Build notes
- `run_setup_screen` (`runtime/main.cpp`) draws the UI with no game loaded and hands `setup_screen::Host` the importer on Mac and Windows. Ready restarts the program.
- `disc_import` (`runtime/app/disc_import.cpp`) builds `disc.unfinished` + `.list`, carries on per file after a stop, then reads every file back before the swap.
- Owner, 2026-12-24: no computer-to-computer copy. No server holds retail files.
