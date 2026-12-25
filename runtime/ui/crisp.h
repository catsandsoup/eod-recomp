// crisp.h - the drawing kit for full-screen menus: type, pictures, shadows and motion at browser quality.
//  - Text is rasterized at the exact pixel size it is shown at (never one big atlas shrunk), with CSS metrics:
//    sizes are em sizes and a line of text sits in its line box the way a browser places it.
//  - Pictures are decoded and resampled on a background thread to the exact pixels they cover.
//  - Shadows and glows are real Gaussian falloffs.
// Positions are overlay pixels. Everything here runs on the UI thread except the picture loader.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "../../third_party/imgui/imgui.h"

namespace crisp {

enum class Face : uint8_t { Condensed, Body, Bold };
struct Style {
    Face face;
    float size;         // em size in design units
    float line;         // line height in design units
    float spacing = 0;  // letter spacing in design units
};

// Call once per frame before drawing: `unit` = pixels per design unit, `text` = the player's text size (1..2).
// `styles` lists every Style the screen uses; the letters are redrawn in the background when
// any of the three changes, and until the first set is ready() text draws nothing.
void begin(float unit, float text, const std::vector<Style> &styles);
bool ready();

struct Shadow { float dy = 0, blur = 0; ImU32 col = 0; };
float width(const Style &s, const std::string &t);
// (x, y) = top left of the line box. `zoom` is for text that is growing or shrinking. Returns the width.
float text(ImDrawList *dl, const Style &s, float x, float y, ImU32 col, const std::string &t, const Shadow &sh = {}, float zoom = 1);
float line(const Style &s);  // line height in pixels
std::string ellipsis(const Style &s, const std::string &t, float max_w);
std::vector<std::string> wrap(const Style &s, const std::string &t, float max_w, int max_lines);

// Vertical gradient box with rounded corners.
void box(ImDrawList *dl, ImVec2 a, ImVec2 b, float r, ImU32 top, ImU32 bottom, ImDrawFlags corners = 0);
// Gaussian shadow of a box; outside_only leaves the box itself untouched (CSS box-shadow), except for
// `under` pixels along its edge, which fill the gaps behind rounded corners.
void shadow(ImDrawList *dl, ImVec2 a, ImVec2 b, float blur, ImU32 col, bool outside_only = true, float under = 0);

// The texture of an image file, cropped to fill w x h pixels (focus = which part to keep, 0..1), or 0 until ready.
uint32_t picture(const std::string &path, int w, int h, float focus_x = 0.5f, float focus_y = 0.5f);
bool picture_failed(const std::string &path);
// The picture for a small square: an original track shows its loading screen art (map, photo, the town's sign).
// Any other path comes back as it is. Behind a page the track's own scene stays.
std::string small_picture(const std::string &path);

ImU32 alpha(ImU32 col, float a);
ImU32 mix(ImU32 a, ImU32 b, float t);
float ease(float t);  // cubic-bezier(.2,.8,.2,1)

// A value that travels to its target in a fixed time and can be redirected at any moment.
extern bool still;  // less movement: everything that glides arrives at once

struct Glide {
    float from = 0, to = 0, t0 = -1e9f, dur = 0;
    float at(float now) const;
    void go(float target, float now, float seconds);
    void jump(float v) { from = to = v; dur = 0; }
};

}  // namespace crisp
