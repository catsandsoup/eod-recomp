// Native C++20 In-Engine World Editor UI entrypoints (Wreckfest 2 dark charcoal + orange theme).
#pragma once

namespace eod::editor {

// True when the World Editor (Home Hub, Editing, or PIE banner) is active.
bool is_open();

// True when the World Editor is capturing UI input (HomeHub or Editing; false during PlayInEditor).
bool captures_input();

// True when in-process Play-In-Editor is running.
bool is_in_pie();

// Toggles the World Editor open (HomeHub) or closed (exiting PIE if needed).
void toggle();

// Opens the World Editor directly to the Home Hub.
void open_home();

// Renders the active World Editor shell into the current ImGui frame (call between NewFrame and Render).
void draw_overlay(float width, float height);

// Handles keyboard shortcuts (Windows VK codes: F10, F5, Esc, Tab, Ctrl+Z/Y/S, G/R/T/P/B, 1-9, F3).
// Returns true if the editor consumed the key.
bool handle_key(int sdl_key, bool ctrl, bool shift);

}  // namespace eod::editor
