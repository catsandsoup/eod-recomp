// hle_career.h - Career unlocks (src/hle_career.cpp, docs/CAREER_UNLOCKS.md)
#pragma once
#include <cstdint>
#include <string>

// Every vblank (game_patches_vblank): the money floor and the rank (while the Career's free-roam world runs), the gate table, the dealer's page banner. `pressed` is the pad-0 buttons that went down this vblank.
void career_vblank(uint16_t pressed);


// Saves the running Career to the memory card now (no retail dialog): the hub Save's pre-save copies, then every save
// section written straight to the card file. Call on the EE thread. `message` is the line to show the player.
bool career_save_now(std::string &message);

// Every pump of the menus: in the town of a Career, saves by itself soon after money, cars, parts, rank or Eves changed.
void career_autosave_tick();
