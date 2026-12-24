// race_screens.h - the pages around driving: Career and its saves, Pause, the Eve choice, results, the first start, a
// lost controller and faults.
#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "frontend.h"

namespace race_screens {
std::unique_ptr<frontend::HubPage> create();

// The small label at the top of a race with extra rules: what it is, a clock, what is special now, and warnings.
struct Label {
    std::string head, value;
    std::vector<std::string> notes;
    std::vector<std::pair<std::string, bool>> warnings;  // true: danger
    bool alarm = false;                                  // the clock is nearly out
};
void draw_label(ImDrawList *dl, float w, float h, const Label &label);
// Other things drawn over a race or a menu. Everything is in pixels.
struct Area {
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    bool contains(float x, float y) const { return x >= x0 && x < x1 && y >= y0 && y < y1; }
};
void draw_line(ImDrawList *dl, float w, float h, const std::string &words);  // one sentence at the top
void draw_speakers(ImDrawList *dl, float w, float h, const std::vector<std::string> &names);
void draw_frame_rate(ImDrawList *dl, float w, float h, const std::string &words, float right, float top);  // kept free at the right and top
// What the game is getting ready; progress < 0: no bar. Returns where the button is.
Area draw_status(ImDrawList *dl, float w, float h, const std::string &words, float progress, const std::string &button, float mx, float my);
}
