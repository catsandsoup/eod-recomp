// dares_page.h - Dares, Feats and Lost Events as one full-screen place: the shelves, setting a dare up, choosing one for
// a lobby, and how it went. Look: page_kit.h. What it shows and starts: src/special_events.h.
#pragma once
#include <memory>

#include "frontend.h"

namespace dares_page {
std::unique_ptr<frontend::HubPage> create();
}
