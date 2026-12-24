// online_screens.h - Multiplayer: the lobby list, joining, the lobby itself, chat, and the menu over an online race.
#pragma once
#include <memory>

#include "frontend.h"

namespace online_screens {
std::unique_ptr<frontend::HubPage> create();
}
