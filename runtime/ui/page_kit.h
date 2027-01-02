// page_kit.h - what every full-screen menu page shares: the look (docs/mockups/workshop/README.md), button prompts,
// the picture behind the page, tabs, dialogs, toasts, the selection ring and the "Starting the race" picture.
// A page derives from Kit. Positions are design units: the page is 1080 high and W_ (1440..3840) wide.
#pragma once
#include <array>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "crisp.h"
#include "frontend.h"
#include "../../src/menu_car.h"
#include "ui_preview.h"

namespace page_kit {

using crisp::Face;
using crisp::Style;
using frontend::Glyphs;
using frontend::Input;
using frontend::Sound;

constexpr ImU32 rgb(uint32_t c, int a = 255) { return IM_COL32(c >> 16 & 255, c >> 8 & 255, c & 255, a); }
constexpr ImU32 kInk = rgb(0x111316), kText = rgb(0xf3f4f6), kGrey = rgb(0xb0b4ba);
constexpr ImU32 kAccent = rgb(0xe0c95a), kAccentHi = rgb(0xebda7c), kAccentLow = rgb(0xbca038);
constexpr ImU32 kGood = rgb(0x63be6f), kBad = rgb(0xd96b5e), kDark = rgb(0x16140c), kEdge = rgb(0x4b515a), kYellow = rgb(0xffd21f);
constexpr ImU32 kGlass = rgb(0x1a1d22, 220), kGlassDeep = rgb(0x14171c, 236);
constexpr ImU32 kRowTop = rgb(0x3a424e, 226), kRowBot = rgb(0x282e36, 234);
constexpr ImU32 kRowFocusTop = rgb(0x4c4835, 240), kRowFocusBot = rgb(0x353224, 244);
constexpr ImU32 kSteelTop = rgb(0x63605a, 236), kSteelBot = rgb(0x3f3d38, 242), kSteelOutline = rgb(0x14161a, 245);

// Styles of 74 and up hold capitals and digits only (crisp.cpp).
inline const Style kTitle{Face::Condensed, 60, 52, 1}, kTab{Face::Condensed, 38, 34, 0.3f}, kTabTight{Face::Condensed, 36, 34, 0.3f}, kTabSmall{Face::Condensed, 32, 34, 0.3f}, kTitleSmall{Face::Condensed, 46, 52, 1};
inline const Style kShelf{Face::Condensed, 36, 46, 0.3f}, kHero{Face::Condensed, 96, 88, 0.3f}, kHeroLong{Face::Condensed, 74, 70, 0.3f};
inline const Style kName{Face::Condensed, 34, 36}, kNameOn{Face::Condensed, 34 * 1.03f, 36 * 1.03f}, kAll{Face::Condensed, 42, 44, 0.3f}, kDialog{Face::Condensed, 60, 62, 0.3f}, kRace{Face::Condensed, 150, 140, 0.3f};
inline const Style kValue{Face::Condensed, 66, 66}, kNumber{Face::Condensed, 130, 130};
inline const Style kBody{Face::Body, 26, 34}, kState{Face::Body, 26, 32}, kStateOn{Face::Body, 26 * 1.03f, 32 * 1.03f}, kLead{Face::Body, 28, 38}, kRaceLine{Face::Body, 34, 44};
inline const Style kStrong{Face::Bold, 26, 34}, kButton{Face::Bold, 31, 34}, kRow{Face::Bold, 28, 34}, kKey{Face::Bold, 22, 26};

enum class Key { A, B, X, Y, LB, RB, LT, RT, Start, Stick };
using Hints = std::vector<std::pair<Key, std::string>>;

std::string upper(std::string t);
double seconds();
std::string tip(const std::string &event);  // a driving tip for this kind of race, another one each time
// The start picture stays over the game until the track is there, so nobody sees the original loading screen.
// menu: a page is up, which draws it itself. live: the race or the town runs. False when there is nothing to draw.
bool cover_up(bool menu, bool live);
// The same picture for a race that no page starts. lights: 0 none, 1 three red lamps and green, 2 green at once.
void start_cover(const std::string &title, const std::string &picture, const std::string &line, const std::string &event, int lights);
void draw_cover(ImDrawList *dl, const frontend::Page::Frame &f);
void pass(double s);  // moves that clock on, so a test need not wait for a page to arrive

// A car for a tile: the disc's portrait, or for a car that has none (the Career's) one drawn from its model and paint.
ui_preview::Pic car_portrait(const menu_car::Want &want);

struct Option { std::string label, note; std::function<void()> run; bool danger = false; };
struct Dialog {
    std::string title, text;
    std::vector<Option> options;
    std::string back = "Close";
    int focus = 0;
    std::function<std::string()> number;  // set: a big value stands above the options and left/right call step
    std::function<void(int)> step;
    std::function<void()> undo;           // B
};
struct Area { float x0, y0, x1, y1; int kind, a, b; };  // pixels
enum { AreaTile, AreaTab, AreaOption, AreaButton, AreaMore, AreaLess, AreaRow };

class Kit {
  protected:
    using Frame = frontend::Page::Frame;
    void tick() { now_ = float(seconds() - epoch_); }
    void size(const Frame &f);  // once per frame, before anything else here
    // A nudged mouse never takes the selection from the controller: it has to travel first.
    Input settle(const Input &given);
    const Area *hit(const Input &in, int kind) const {
        if (!in.mouse_moved && !in.click) return nullptr;
        for (const Area &a : areas_) if (a.kind == kind && in.mx >= a.x0 && in.mx < a.x1 && in.my >= a.y0 && in.my < a.y1) return &a;
        return nullptr;
    }
    void say(const std::string &t) { toast_ = t; toast_t_ = now_; }
    void open(Dialog d) { dialog_ = std::move(d); dialog_open_ = true; dialog_t_ = now_; }
    void close_dialog() { dialog_open_ = false; dialog_t_ = now_; }
    void dialog_input(const Input &in);
    void bump(int dx, int dy) { bump_t_ = now_; bump_ = ImVec2(float(dx), float(dy)); }

    float X(float u) const { return ox_ + u * u_; }
    float Y(float u) const { return oy_ + u * u_; }
    ImVec2 P(float x, float y) const { return ImVec2(X(x), Y(y)); }
    float in_units(float px) const { return px / u_; }
    float put(const Style &s, float x, float y, ImU32 col, const std::string &t, const crisp::Shadow &sh = {}, float zoom = 1) { return in_units(crisp::text(dl_, s, X(x), Y(y), col, t, sh, zoom)); }
    float wide(const Style &s, const std::string &t) const { return in_units(crisp::width(s, t)); }
    float tall(const Style &s) const { return in_units(crisp::line(s)); }
    void fade(float x0, float y0, float x1, float y1, ImU32 a, ImU32 b, bool across) {
        dl_->AddRectFilledMultiColor(P(x0, y0), P(x1, y1), a, across ? b : a, b, across ? a : b);
    }
    void quad_picture(uint32_t tex, ImVec2 a, ImVec2 b, float zoom, ImU32 tint, float r = 0, ImDrawFlags corners = 0);
    bool narrow() const { return W_ < 1800 || text_ > 1.15f; }

    float glyph(Key k, float x, float yc, float a = 1);  // one button prompt centred on yc; returns its width
    float key_zoom() const;
    float glyph_width(Key k) const;
    // The picture behind the page, upper right; a new path cross-fades. Shades keep words readable over it.
    // kLiveCar: the turning car (runtime/render/menu_model.h) instead of a file.
    static constexpr const char *kLiveCar = "car";
    // film: a moving picture that fades in over the still one (0 = none).
    void backdrop(const std::string &path, bool full = false, uint32_t film = 0);
    // Puts a car on show as kLiveCar; false until its model is read (the picture stays up meanwhile). low: how far its
    // middle stands above the picture's.
    bool show_car(const menu_car::Want &want, float low = 0.10f, float zoom = 1);
    void turn_car(const Input &in);  // the right stick or a drag turns it; letting go of a drag lets it roll out
    float backdrop_shape() const { return W_ * 0.78f / 844; }
    void picture_box(int &w, int &h) const { w = int(W_ * 0.78f * u_ + 0.5f); h = int(844 * u_ + 0.5f); }  // pixels
    // The strip of tabs with its LB / RB; returns where it ends.
    float tabs(const std::vector<std::string> &names, int on, float x, const Style &style, float pad);
    // What can be chosen stands on a plate: its face, then what is on it, then its edge. High contrast is black and
    // white, and yellow when chosen; ink() is the colour of words on it.
    void face(ImVec2 a, ImVec2 b, float r, float focus, float in = 1);
    void edge(ImVec2 a, ImVec2 b, float r, float focus, float in = 1);
    void plate(ImVec2 a, ImVec2 b, float r, float focus, float in = 1) { face(a, b, r, focus, in); edge(a, b, r, focus, in); }
    // Authentic 2004 EOD weathered galvanized sheet-metal header strip, top header band, and 4-screw bolted steel frame.
    // Uses ui_art sprites (tab_box.art / metal_back.art) when UIACTION.RES is loaded, with a subtle procedural fallback.
    void metal_strip(ImVec2 a, ImVec2 b, float in = 1.0f, bool screws = true);
    void header_band(float x0, float y0, float x1, float y1, float in = 1.0f);
    void eod_frame(ImVec2 a, ImVec2 b, float in = 1.0f, float corner = 18.0f, bool corners = true);
    ImU32 ink(float focus, ImU32 usual) const { return contrast_ ? (focus > 0.5f ? IM_COL32(0, 0, 0, 255) : kText) : usual; }
    void ring(float x, float y, float w, float h, float opacity);  // travels to the focused thing
    void main_button(Key key, const std::string &label, float x, float y, float a, float &w, float &h);
    void downloads(float at);
    void footer(const Hints &hints);
    void draw_dialog();
    void draw_toast();
    // event: what kind of race it is, or "Career": it picks the tip.
    void start_race(const std::string &title, const std::string &picture, const std::string &line, const std::string &event = "", bool cover = true);
    void draw_race(float out = 1);
    void lamps(int red, bool green, float a = 1, float y = 260);  // the start lights: this many red, or all green
    // A green rubber stamp, tilted, its middle at cx, cy. since: seconds since it began to fall; it lands after kLand.
    static constexpr float kLand = 0.28f;
    void stamp(const Style &s, const std::string &word, float cx, float cy, float since = 9, float a = 1);
    float thud(float since) const;  // how far the page jumps when a stamp lands, in units

    const double epoch_ = seconds();
    float now_ = 0;
    Sound sound_ = Sound::None;
    ImDrawList *dl_ = nullptr;
    Frame frame_;
    float u_ = 1, ox_ = 0, oy_ = 0, W_ = 1920, text_ = 1;
    bool contrast_ = false, still_ = false;  // the player's High contrast and Less movement
    std::vector<Area> areas_;
    Dialog dialog_;
    bool dialog_open_ = false;
    float dialog_t_ = -9;
    bool racing_ = false;
    float race_t_ = 0;
    std::string race_title_, race_pic_, race_line_, race_tip_;
    float press_t_ = -9;
    bool ring_ready_ = false, line_ready_ = false;
    bool car_shown_ = false;

  private:
    std::string toast_;
    float toast_t_ = -99, bump_t_ = -9, gone_t_ = -1;  // gone: when the backdrop started to leave
    ImVec2 bump_{};
    bool mouse_rests_ = true;
    float last_x_ = -1, last_y_ = -1, rest_x_ = -1, rest_y_ = 0;
    double chip_peak_ = 0;
    int chip_text_n_ = 0;
    float chip_fill_ = 0;
    crisp::Glide chip_, ring_x_, ring_y_, ring_w_, ring_h_, line_x_, line_w_, full_;
    struct Layer { std::string path; float t = 0; };
    std::vector<Layer> layers_;
    uint32_t film_ = 0;
    crisp::Glide film_in_;
    static constexpr float kRest = 0.62f, kTilt = 0.14f;  // how a car stands before anyone turns it
    bool car_drag_ = false;
    float yaw_ = kRest, pitch_ = kTilt, spin_ = 0, turn_t_ = 0, drag_x_ = 0, drag_y_ = 0;
    std::shared_ptr<const menu_car::Car> car_;
    std::shared_ptr<const menu_model::View> model_;
    std::array<float, 6> model_at_{};
};

}  // namespace page_kit
