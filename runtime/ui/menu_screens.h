// menu_screens.h - every menu page that is not Home, Quick Race, Dares or the Workshop, described for board.h.
#pragma once
#include <memory>

#include "frontend.h"

namespace menu_screens {
std::unique_ptr<frontend::HubPage> create();
}
