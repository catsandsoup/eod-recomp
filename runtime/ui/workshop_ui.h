// workshop_ui.h - the Workshop: a full-screen place on the hub's MODS tab (docs/WORKSHOP_SPEC.md section 4).
// Data and downloads: src/workshop_service.h. Drawing kit: crisp.h. Layout is in units of a 1080-unit-high stage
// whose width follows the window's shape (1440..3840), exactly as docs/mockups/workshop/to-build/index.html.
#pragma once
#include <memory>
#include <string>

#include "frontend.h"

namespace workshop_ui {
// track_of: the name the game lists an installed track mod under, "" when it is not loaded (yet).
std::unique_ptr<frontend::Page> create(const std::string &game_version, std::string (*track_of)(const std::string &mod_id));
}
