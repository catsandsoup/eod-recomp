// paint_place_view.h - what stands around the car in the Paint Shop and Garage (docs/mockups/paint_shop/README.md):
// `draw` while a vinyl is being placed (the sides of the car are the tabs, the values stand along the bottom),
// `frame` on every other page (title, tabs, the row of actions and the button prompts; the panels are overlay_core's).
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
struct Button { std::string id, label; bool enabled = true, main = false; };
struct Page {
    std::string title, car, status, focus;  // focus: the control the controller is on, "" while a mouse is used
    bool good = true;                       // the status is nothing to act on
    std::vector<Button> tabs, actions;
    int on = 0;
    std::vector<std::pair<std::string, std::string>> hints;  // "LT/RT", "LB+RS", "Esc" -> what it does
};
struct Control { std::string id, label, role; ImVec2 a, b; bool enabled, selected; };

constexpr const char *kSides[] = {"Left", "Right", "Front", "Rear", "Roof", "Hood"};

class View : page_kit::Kit {
  public:
    // Pointer in pixels, or off screen while a controller is in use.
    const std::vector<Control> &draw(ImDrawList *dl, const Frame &f, const State &s, ImVec2 pointer);
    const std::vector<Control> &frame(ImDrawList *dl, const Frame &f, const Page &p, ImVec2 pointer);

  private:
    float prompt(const std::string &keys, float x);  // returns the width drawn
    std::vector<Control> controls_;
    std::vector<std::string> shown_;
    std::vector<float> changed_;  // when each value last changed: it lights up
};

}  // namespace paint_place
