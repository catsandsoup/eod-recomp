// frontend_draw.h - draws the themed front end (frontend::Menu) with ImGui draw lists:
// rusted-metal panels, riveted frames and chains from the game's UIACTION.RES art
// (ui_art.h), with a procedural imitation where an asset is unavailable. No ImGui
// windows or widgets: every pixel is placed here.
#pragma once
#include <string>
#include <vector>

#include "frontend.h"

struct ImDrawList;
struct ImFont;

namespace frontend_draw {

enum HitKind { HitRow, HitTab, HitLeft, HitRight, HitSlider, HitBrowserTile, HitBrowserCat, HitSubTab, HitHomeCard, HitMultiCard, HitHomeNav,
               HitModCard, HitModSection, HitModFilter, HitConfirm };
struct Hit {
    float x0, y0, x1, y1;
    HitKind kind;
    int index;
};

struct Rect {
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    bool empty() const { return x1 <= x0 || y1 <= y0; }
    bool contains(float x, float y) const { return !empty() && x >= x0 && x < x1 && y >= y0 && y < y1; }
};

struct Ctx {
    ImFont *font = nullptr;
    float w = 1280, h = 720;
    float dt = 1.0f / 60.0f;
    frontend::Glyphs glyphs = frontend::Glyphs::PlayStation;
    std::string version;
    std::string busy;  // e.g. "INSTALLING YOUR DISC..." (drawn over the panels)
};

// Draws one frame of the menu into dl. Needs only an ImGui context with a built font atlas: with no GPU and no
// game archives (ui_art::load / ui_preview::init never called) every sprite, track/car picture and mod preview
// falls back to procedural art, so tools can rasterize frames headless (feed dl's vertices to any rasterizer).
void draw_menu(ImDrawList *dl, frontend::Menu &m, const Ctx &c, std::vector<Hit> &hits);
// The Unified UI results view (results_screen.h) over the game while unified_results::active().
void draw_results(ImDrawList *dl, frontend::Menu &m, const Ctx &c, std::vector<Hit> &hits);
void draw_fps(ImDrawList *dl, const Ctx &c, const char *text);
// Small top-left status pill (e.g. "Preparing game files... 42%"); progress < 0 hides the bar.
// When action_label is non-empty (e.g. "Retry"), draws a clickable button inside the pill
// (highlighted on hover at mx, my) and returns its screen rect.
Rect draw_status_banner(ImDrawList *dl, const Ctx &c, const char *text, float progress,
                        const char *action_label = nullptr, float mx = -1.0f, float my = -1.0f);

}  // namespace frontend_draw
