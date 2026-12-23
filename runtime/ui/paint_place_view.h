// paint_place_view.h - the Paint Shop while a vinyl is being placed: the car fills the screen, the sides of the car
// are the tabs, and the values the player is changing stand along the bottom (docs/mockups/paint_shop/README.md).
// Draws and reports where its controls are; overlay_core.cpp owns the input and the vinyl.
#pragma once
#include <string>
#include <vector>

#include "page_kit.h"

namespace paint_place {

struct Tile { const char *id, *label; std::string value; const char *key; bool steps; };  // steps: an arrow at each end
struct State {
    std::string name, panel;         // the vinyl, and what it sits on
    int side = -1;                   // which tab is lit, -1 when the player has looked elsewhere
    bool editing = false, settings = false, ready = true;
    std::vector<Tile> tiles;
};
struct Control { std::string id, label, role; ImVec2 a, b; bool enabled, selected; };

constexpr const char *kSides[] = {"Left", "Right", "Front", "Rear", "Roof", "Hood"};

class View : page_kit::Kit {
  public:
    // Pointer in pixels, or off screen while a controller is in use.
    const std::vector<Control> &draw(ImDrawList *dl, const Frame &f, const State &s, ImVec2 pointer);

  private:
    std::vector<Control> controls_;
    std::vector<std::string> shown_;
    std::vector<float> changed_;  // when each value last changed: it lights up
};

}  // namespace paint_place
