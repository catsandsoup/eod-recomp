// live_track_hooks.h - where the game's drawing code tells live_track_game.cpp what it is doing.
#pragma once

namespace eod::live_edit {
void hook_world_frame();               // start of every world picture, with the guest's stack in place
void hook_display_pass(bool on);       // display objects are being drawn
bool hook_submit(bool world_space);    // true: the submit in the argument registers is dealt with
}  // namespace eod::live_edit
