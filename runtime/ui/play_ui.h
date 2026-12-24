// play_ui.h - HOME and QUICK RACE as one full-screen place: the race being set up, the choosers for track, mode and
// car, custom rules and the split-screen seats. The design is docs/mockups/main_menu/README.md. The race itself lives
// in frontend::Menu; this page shows it and changes it through the Menu's own actions.
#pragma once
#include <memory>
#include <string>

#include "frontend.h"

namespace play_ui {
std::unique_ptr<frontend::HubPage> create(const std::string &game_version);

// What the race pages say and show about a mode or a track.
std::string mode_about(const std::string &event);
std::string mode_picture(const std::string &event, const std::string &track);
}
