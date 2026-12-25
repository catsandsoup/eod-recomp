// board.h - draws a menu page from a description, and moves the selection in it by controller, keyboard and mouse.
// menu_screens.cpp describes every page that is not Home, Quick Race, Dares or the Workshop. The look, the sizes and the
// rules are docs/mockups/unified_ui/README.md. A page is described anew each frame; the Board keeps what moves.
#pragma once
#include <map>
#include <memory>
#include <set>

#include "page_kit.h"

namespace board {

using namespace page_kit;

struct Item {
    std::string id, name, note;    // note: the second line of a tile, small grey words on a line
    std::string value, help;       // help: the sentence in the heading while this is chosen
    std::string picture;           // crisp::picture path; the square of a track shows crisp::small_picture of it
    bool scene = false;            // not a track: the square keeps the picture itself
    uint32_t car = 0;              // a car's portrait, and with `model` the car itself behind the page
    std::string model;             // session_catalog::Vehicle::name
    int garage = -1;               // its place in the Career's garage: it wears that design
    int span = 0;                  // a setting tile, this many twelfths wide; 0 = a picture tile
    float bar = -1;                // 0..1: how far along its range
    bool toggle = false, on = false, ticked = false, red = false, quiet = false;  // quiet: the heading leaves the value out
    std::string lock;              // closed: this word stands over the darkened picture
    int signal = 0;                // Rooms: 1 to 3 bars of connection; 0 draws none
    bool wait = false;             // Rooms: still loading, it breathes
    std::string why;               // cannot be used now, and why
    std::function<void()> press = {};
    std::function<void(int)> step = {};
    std::function<void(float)> slide = {};  // the bar was dragged to 0..1
};
struct Group { std::string title, note; std::vector<Item> items; bool strip = false; };  // strip: Rooms, buttons side by side; Grid, the row along the bottom
struct Words {
    std::string kicker, title, text, meta;
    Key key = Key::A;
    std::string button;
    std::vector<std::pair<Key, std::string>> also;
};
struct Box { float x, y, w, h; };  // design units

struct Screen {
    // Rooms: a list on the left, and the chosen one's picture and words in a big panel on the right.
    // Grid: setting tiles down the right and, for groups marked strip, along the bottom. `side` has the free middle.
    enum class Kind { Tiles, Lines, Menu, Keys, Words, Rooms, Grid };
    Kind kind = Kind::Tiles;
    std::string name;              // which page this is: motion and the remembered place go by it
    std::string title = "EVE OF DESTRUCTION";
    std::vector<std::string> tabs;
    int tab = -1;
    std::function<void(int to, int dir)> on_tab;  // `to` is past either end when LB/RB ran off the strip
    std::string right;             // small words at the right end of the title line
    std::string picture;           // empty: the chosen item's own
    bool over_race = false;        // the race stays visible behind it
    bool bare = false;             // over_race, and nothing darkens it: only `side` (the whole page) and the prompts
    bool grow = false;             // comes in by growing out of the panel of the Rooms page before it
    float road = -1;               // Tiles: all in one row along a road, and how far along it the player is (0 = the first tile, 1.5 = halfway from the second to the third)
    float top = 0;                 // Tiles: where the first row starts; 0 = the usual place
    std::vector<std::vector<Group>> columns = {{}};  // Lines: side by side. Everything else uses the first
    std::function<Words(const Item *)> hero;
    std::string kicker, head, text;  // Menu and Keys: the words above the list
    std::string typed;             // Keys: what is written so far
    int boxes = 0;                 // Keys: this many separate letters instead of one line
    std::function<void(const Box &)> side;   // a panel of its own: right of a Menu, or under the last column of Lines
    Hints hints;
    std::string status;            // grey words at the right of the prompts
    std::map<Key, std::function<void()>> on;
    std::function<void()> back;
    std::string start_on;          // the item chosen when the page first opens
};

class Board : protected Kit {
  protected:
    // One frame. `input` before anything else changes; `paint` after size().
    void input(const Screen &s, const Input &in);
    void paint(const Screen &s, std::vector<frontend::HubPage::Spot> &spots);
    const Item *chosen(const Screen &s);
    void choose(const std::string &page, const std::string &id) { place_[page] = {id, -1}; }
    void forget(const std::string &page) { place_.erase(page); }
    void fresh() { page_ = "\n"; }              // the next paint moves in like a new page
    void come_from(int dir) { from_ = float(dir); }

    // Pieces for `side` panels.
    void panel(const Box &b, const std::string &title, const std::string &note);
    // Words that do not fit get smaller, never under 26, and only then lose their end. y = the middle of the line.
    float fit(const Style &s, float x, float yc, float room, ImU32 col, const std::string &t, float align = 0, const crisp::Shadow &sh = {});
    float since_page() const { return now_ - page_t_; }
    static constexpr float kFoot = 968;

  private:
    struct Slot { const Item *it; float x, y, w, h; int line, group; };  // line: the row, or in Lines the column
    struct Head { const Group *g; float x, y; int index; };
    struct Place { std::string id; int at; };
    void lay(const Screen &s);
    int find(const Screen &s);
    void take(const Screen &s, int to);
    void move(const Screen &s, int dx, int dy, bool wheel);
    void act(const Item &it, int turn);
    bool key(const Screen &s, Key k);
    void draw_words(const Screen &s, const Item *it);
    void draw_tile(const Slot &sl, float y, float f, float in);
    void draw_setting(const Slot &sl, float y, float f, float in);
    void draw_line(const Slot &sl, float y, float f, float in);
    void draw_room(const Slot &sl, float y, float f, float in);
    void draw_panel(const std::string &picture);
    void draw_moves(const Screen &s);
    Box panel_box() const { const float x = 96 + rooms_wide() + 44; return {x, 150, W_ - 96 - x, kFoot - 160}; }
    float grid_wide() const { return std::max(534.0f, W_ * 0.29f); }  // Grid: the column on the right
    float rooms_wide() const { return (W_ - 192) * (text_ > 1.3f ? 0.56f : 0.53f); }
    void draw_key(const Slot &sl, float y, float f, float in);
    void prompts(const Screen &s);
    float turned(const std::string &id, const std::string &value);
    float glide(const std::string &id, float to, float seconds);

    std::vector<Slot> slots_;
    std::vector<Head> heads_;
    float top_ = 0, bottom_ = kFoot, tall_ = 0;  // the part that scrolls, and how much there is
    std::map<std::string, Place> place_;
    std::string page_, words_key_, panel_now_, panel_was_;
    float panel_t_ = -9, grow_t_ = -9, door_t_ = -9;
    bool was_rooms_ = false;
    Words shown_, next_;
    float page_t_ = 0, words_t_ = 0, from_ = 1, scroll_to_ = 0;
    crisp::Glide scroll_, along_, driven_;  // along: how far a road has slid; driven: the marker on it
    std::map<std::string, crisp::Glide> glides_;
    std::map<std::string, std::pair<std::string, float>> values_;
    std::string dragging_;
    int turn_ = 1;
    float side_y_ = 0;
};

}  // namespace board
