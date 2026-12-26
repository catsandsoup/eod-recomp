// dares_page.cpp - see dares_page.h.
#include "dares_page.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "../../src/battle_layout.h"
#include "../../src/menu_car.h"
#include "../../src/special_events.h"
#include "added_car_files.h"
#include "event_pictures.h"
#include "page_kit.h"
#include "overlay.h"

namespace dares_page {
namespace {

using namespace page_kit;
using dares::Dare;
using frontend::DaresView;
using frontend::Effects;
using frontend::Menu;
using game_frontend::SessionKind;
using Sub = Menu::SubScreen;

constexpr ImU32 kWarn = rgb(0xffc48a), kSoft = rgb(0xc6ccd6);
const std::vector<std::string> kTabs = {"Dares", "Feats", "Lost Events", "Prizes"};

std::string car_name(const std::string &n) {
    if (n == "Copcar") return "Cop Car";
    const std::string t = added_car::title(n);
    return t.empty() ? n : t;
}
std::string number(int n) { return std::to_string(n); }
std::string line(const Dare &d, const char *who = "you drive") {
    return std::string(d.track) + ", " + number(d.cars) + " cars" + (d.laps ? ", " + number(d.laps) + " laps" : "") + ", " + who + " the " + car_name(d.car) + ".";
}
// The dare in one line: the event, where, and in what.
std::string brief(const Dare &d) { return std::string(d.name) + " at " + d.track + " in the " + car_name(d.car) + "."; }
std::string field(const Dare &d) { return number(d.cars) + " cars" + (d.laps ? ", " + number(d.laps) + " laps" : "") + "."; }
std::vector<const Dare *> in_circuit(int c) {
    std::vector<const Dare *> out;
    for (const Dare &d : dares::all()) if (d.circuit == c) out.push_back(&d);
    return out;
}
const Dare &dare(int id) { return dares::all()[size_t(std::clamp(id, 1, dares::kCount) - 1)]; }
// What has to be won before a closed dare opens.
std::string closed_because(const Dare &d) {
    if (!dares::circuit_open(d.circuit)) {
        if (d.circuit < 4) return std::string("Finish ") + dares::circuit_name(0) + " to open this circuit.";
        return d.circuit == 4 ? "Finish the three circuits before it to open this one." : std::string("Finish ") + dares::circuit_name(4) + " to open these.";
    }
    for (const Dare *b : in_circuit(d.circuit)) if (b->id < d.id && !dares::won(b->id)) return std::string("Win ") + b->name + " first.";
    return "";
}

enum class View { Dares, Feats, Lost, Setup, Result };
constexpr int kLostPrize = feats::kCount;
constexpr float kStamp = 0.57f;  // the picture stands a moment before the stamp falls

struct Tile {
    std::string id, name, note, picture, value;
    ImU32 value_col = kText;
    int item = 0;          // dare id, feat, or place in the list of lost events
    bool tick = false, locked = false;
    float meter = -1;
};
struct Shelf { std::string title, note; std::vector<Tile> tiles; };
struct Row { std::string id, name, value, note; bool turns = false; };

class DaresPage final : public frontend::HubPage, page_kit::Kit {
  public:
    void opened() override { dialog_open_ = racing_ = false; fresh_ = true; }
    void prepare(const Frame &f) override { size(f); }
    const std::vector<Spot> &spots() const override { return spots_; }

    void update(Menu &menu, const Input &given, Effects &fx) override {
        const Input in = settle(given);
        tick();
        menu_ = &menu;
        fx_ = &fx;
        sound_ = Sound::None;
        sync();
        if (racing_) {
            if (now_ - race_t_ > 0.45f) { racing_ = false; launch(); }
        } else if (dialog_open_) dialog_input(in);
        else if (view_ == View::Setup) setup_input(in);
        else if (view_ == View::Result) result_input(in);
        else shelf_input(in);
        const float dt = std::clamp(now_ - turn_t_, 0.0f, 0.1f);
        turn_t_ = now_;
        yaw_ -= given.turn * std::fabs(given.turn) * 3.4f * dt;
        if (sound_ != Sound::None) fx.sound = sound_;
        sync();
        fx_ = nullptr;
    }
    void draw(ImDrawList *dl, const Frame &f, Menu &menu) override;

  private:
    // ---- the dare being set up -------------------------------------------------------------------
    struct Choice { int id = 1, ai = -1, laps = -1, drivers = 0; bool own = false; };
    bool split() const { return menu_->session_kind() == SessionKind::SplitScreen && menu_->seat_devices().size() >= 2; }
    int humans() const { return split() ? std::clamp(int(menu_->seat_devices().size()), 2, 4) : 1; }
    void pick(int id) { if (choice_.id != id) choice_ = {id}; }
    dares::Setup setup() const {
        dares::Setup s{.humans = humans(), .ai = opponents(), .laps = choice_.laps, .drivers = choice_.drivers};
        const auto &c = menu_->cfg();
        s.cheats = c.cheat_turbo || c.cheat_chickens || c.cheat_invincible;
        if (choice_.own) for (int i = 0; i < s.humans; ++i) s.cars.push_back(menu_->split_seats()[size_t(i)].car_model);
        return s;
    }
    std::string easier() const { return dares::easier_because(dare(choice_.id), setup()); }
    // The row that keeps a win from counting, on its own.
    bool easier(const std::string &row) const {
        dares::Setup s = setup();
        if (row != "car") s.cars.clear();
        if (row != "ai") s.ai = -1;
        if (row != "laps") s.laps = -1;
        if (row != "drivers") s.drivers = 0;
        s.cheats = false;
        return !dares::easier_because(dare(choice_.id), s).empty();
    }
    std::vector<int> steps(const std::string &row) const {
        const Dare &d = dare(choice_.id);
        std::vector<int> out{-1};
        if (row == "ai") { for (int v : {1, 5, 13, 31, 63, int(battle_layout::kMaxCars) - humans()}) if (v != d.cars - humans()) out.push_back(v); }
        else for (int v : {3, 5, 10, 20, 50, 60}) if (v != d.laps) out.push_back(v);
        return out;
    }
    std::vector<Row> setup_rows() const {
        const Dare &d = dare(choice_.id);
        std::vector<Row> out;
        const auto add = [&](const char *id, const char *name, std::string value) { out.push_back({id, name, std::move(value), easier(id) ? "Win won't count" : "", true}); };
        add("players", "Players", split() ? number(humans()) + " players" : "1 player");
        add("car", split() ? "Your cars" : "Your car", !choice_.own ? "Original, " + car_name(d.car) : split() ? "Own cars" : car_name(menu_->split_seats()[0].car_model));
        add("ai", "Opponents", choice_.ai < 0 ? "Original, " + number(std::max(0, d.cars - humans())) : number(choice_.ai));
        if (d.laps) add("laps", "Laps", choice_.laps < 0 ? "Original, " + number(d.laps) : number(choice_.laps));
        add("drivers", "Drivers", choice_.drivers < 0 ? "Easier" : choice_.drivers ? "Harder" : "Original");
        return out;
    }
    static const char *about(const std::string &row) {
        return row == "players" ? "1 to 4 players on one screen. If one of you wins, you all win." : row == "car" ? "A win only counts in the dare's own car."
             : row == "ai" ? "How many computer drivers join." : row == "laps" ? "How long the race is." : "How good the computer drivers are.";
    }
    void change(const std::string &row, int dir) {
        sound_ = Sound::Move;
        if (row == "players") {
            if (split()) menu_->set_session_kind_here(SessionKind::Solo);
            else { menu_->choose_from_dares(); menu_->press("seat_setup", *fx_); }
        } else if (row == "car") choice_.own = !choice_.own;
        else if (row == "drivers") choice_.drivers = (choice_.drivers + 1 + dir + 3) % 3 - 1;
        else {
            int &v = row == "ai" ? choice_.ai : choice_.laps;
            const auto list = steps(row);
            const int n = int(list.size()), at = int(std::find(list.begin(), list.end(), v) - list.begin());
            v = list[size_t(((at == n ? 0 : at) + dir + n) % n)];
        }
    }
    void choose_car(int seat) {
        choice_.own = true;
        menu_->choose_from_dares();
        menu_->press(split() ? "seat" + number(seat) + "_car" : "open_car_browser", *fx_);
    }
    void press_row(const std::string &row) {
        if (row != "car") { change(row, 1); return; }
        sound_ = Sound::Select;
        const Dare &d = dare(choice_.id);
        Dialog box{.title = split() ? "YOUR CARS" : "YOUR CAR", .text = "This dare gives you the " + car_name(d.car) + ". A win counts only in that car.", .focus = choice_.own ? 1 : 0};
        box.options = {{"Original, " + car_name(d.car), "", [this] { choice_.own = false; }}};
        for (int i = 0; i < humans(); ++i) box.options.push_back({split() ? menu_->player_name(i) : "My car", car_name(menu_->split_seats()[size_t(i)].car_model), [this, i] { choose_car(i); }});
        open(std::move(box));
    }
    std::string picture() const { return event_pictures::dare(choice_.id); }
    void start() {
        press_t_ = now_;
        sound_ = Sound::Select;
        const Dare &d = dare(choice_.id);
        start_race(upper(d.name), picture(), line(d), dares::event_name(d));
    }
    // The game's own split-screen count is the players alone, so the dare's grid is asked for by number.
    int opponents() const { return choice_.ai < 0 && split() ? std::max(0, dare(choice_.id).cars - humans()) : choice_.ai; }
    void launch() {
        const Dare &d = dare(choice_.id);
        menu_->launch_event({.track = d.track, .event = dares::event_name(d), .car = d.car, .vehicle = d.vehicle, .split = split(), .own_cars = choice_.own, .ai = opponents(), .laps = choice_.laps, .drivers = choice_.drivers}, *fx_);
    }
    void online(const std::string &track, const std::string &event) {
        sound_ = Sound::Select;
        if (!menu_->play_online(track, event)) { sound_ = Sound::Error; say("Online play is still loading. Try again soon"); }
    }
    void online_dare() { const Dare &d = dare(choice_.id); online(d.track, dares::event_name(d)); }

    // ---- prizes ----------------------------------------------------------------------------------
    static uint32_t prize(int f) { return f == kLostPrize ? feats::kLostPrizeBit : feats::all()[size_t(f)].bits; }
    static const char *prize_name(int f) { return f == kLostPrize ? "Precious Cars" : feats::all()[size_t(f)].prize; }
    bool usable(int f) const { return f == kLostPrize || feats::done(f) || menu_->cfg().unlock_all; }
    void toggle(int f) {
        const uint32_t off = menu_->toggle_prize(prize(f));
        fx_->save = true;
        sound_ = Sound::Select;
        for (int o = 0; off && o < feats::kCount; ++o) if (prize(o) == off) { say(std::string(prize_name(o)) + " is now off, they can't run together"); return; }
        say(std::string(prize_name(f)) + (menu_->prize_on(prize(f)) ? " is on" : " is off"));
    }
    // The race a feat needs, ready to start in Quick Race.
    static std::pair<const char *, const char *> feat_race(int f) {
        return f == 1 ? std::pair{"Dennison", "Point-To-Point Race"} : f == 4 ? std::pair{"Hampton", "Wrangling"} : f == 5 ? std::pair{"Baxter", "Figure-8 Jump Race"} : std::pair<const char *, const char *>{nullptr, nullptr};
    }
    static std::string feat_place(int f) { const std::string w = feats::all()[size_t(f)].where; return w == "dares" ? "Dares" : w == "career" ? "Career" : "Quick Race"; }

    // ---- what is on the page ---------------------------------------------------------------------
    std::array<int, 2> &place() { return pos_[size_t(view_ == View::Setup || view_ == View::Result ? View::Dares : view_)]; }
    const Tile *current() {
        const auto &p = place();
        return p[0] < int(shelves_.size()) && p[1] < int(shelves_[size_t(p[0])].tiles.size()) ? &shelves_[size_t(p[0])].tiles[size_t(p[1])] : nullptr;
    }
    void stand_on(int id) {
        const Dare &d = dare(id);
        const auto all = in_circuit(d.circuit);
        pos_[size_t(View::Dares)] = {d.circuit, int(std::find(all.begin(), all.end(), &d) - all.begin())};
        placed_ = true;
    }
    void show(View v) {
        view_ = v;
        row_ = 0;
        fresh_ = true;
        if (v == View::Dares && !placed_) { const Dare *n = dares::next(); stand_on(n ? n->id : 1); }
    }
    void sync() {
        if (frontend::DaresAsk ask; menu_->take_dares_ask(ask)) {
            dialog_open_ = racing_ = false;
            picking_ = ask.view == DaresView::Pick;
            if (ask.dare) { pick(ask.dare); stand_on(ask.dare); }
            out_ = ask.view == DaresView::Result ? dares::take_outcome() : dares::Outcome{};
            show(out_.ready ? View::Result : ask.view == DaresView::Feats ? View::Feats : ask.view == DaresView::Lost ? View::Lost : View::Dares);
            if (out_.ready) win_t_ = now_;
        }
        if (const std::string why = menu_->take_launch_error(); !why.empty())
            open({.title = "THE DARE DID NOT START", .text = why, .options = {{"Try again", "", [this] { start(); }}, {"Dares", "", {}}}});
        build();
    }
    void build() {
        shelves_.clear();
        laid_ = {W_, text_};
        cols_ = std::clamp(int((W_ - 168) / (344 * (1 + (text_ - 1) * 0.6f))), 2, 8);
        col_w_ = (W_ - 192 - 24 * float(cols_ - 1)) / float(cols_);
        pic_h_ = 183 - 50 * (text_ - 1);
        tile_h_ = pic_h_ + 23 + 68 * text_;
        if (view_ == View::Feats) build_feats();
        else if (view_ == View::Lost) {
            Shelf s{"Lost Events", "Events cut from the original game.", {}};
            const auto &all = special_events::all_restored();
            for (size_t i = 0; i < all.size(); ++i) {
                const auto tracks = special_events::tracks_of(all[i]->name);
                s.tiles.push_back({.id = "lost:" + number(int(i)), .name = all[i]->name, .note = number(int(tracks.size())) + " tracks", .picture = event_pictures::event(all[i]->name), .item = int(i)});
            }
            shelves_.push_back(std::move(s));
        } else for (int c = 0; c < dares::kCircuits; ++c) {
            Shelf s{dares::circuit_name(c), "Locked", {}};
            int won = 0;
            for (const Dare *d : in_circuit(c)) {
                won += dares::won(d->id);
                s.tiles.push_back({.id = "dare:" + number(d->id), .name = d->name, .note = d->track, .picture = event_pictures::dare(d->id), .item = d->id, .tick = dares::won(d->id), .locked = !dares::open(d->id)});
            }
            if (dares::circuit_open(c)) s.note = number(won) + " of " + number(int(s.tiles.size())) + " won" + (c == dares::kCircuits - 1 ? ". In the original game's files, never shown" : "");
            shelves_.push_back(std::move(s));
        }
        auto &p = place();
        p[0] = std::clamp(p[0], 0, std::max(0, int(shelves_.size()) - 1));
        p[1] = std::clamp(p[1], 0, std::max(0, int(shelves_[size_t(p[0])].tiles.size()) - 1));
    }
    void build_feats() {
        Shelf todo{"Not done", "", {}}, won{"Won", "Turn prizes on or off here, or in Cheats", {}};
        const auto tile = [&](int f) {
            const bool on = menu_->prize_on(prize(f)), done = f == kLostPrize || feats::done(f);
            Tile t{.id = "feat:" + number(f), .name = f == kLostPrize ? "Precious Cars" : feats::all()[size_t(f)].name, .note = f == kLostPrize ? "One-hit wrecks" : prize_name(f), .value = on ? "On" : "Off", .value_col = on ? kAccent : kGrey, .item = f};
            if (!done) {
                const auto p = feats::progress(f);
                t.value = p.need > 1 && p.have >= 0 ? number(p.have) + " of " + number(p.need) : "Not done";
                t.value_col = kText;
                if (p.need > 1 && p.have >= 0) t.meter = float(p.have) / float(p.need);
            }
            return t;
        };
        for (int f = 0; f < feats::kCount; ++f) (feats::done(f) ? won : todo).tiles.push_back(tile(f));
        for (auto *s : {&todo, &won}) if (!s->tiles.empty()) shelves_.push_back(std::move(*s));
        shelves_.push_back({"Lost Prize", "Never given out in the original game", {tile(kLostPrize)}});
    }

    struct Link { Key key; std::string text; };
    struct Words { std::string kind, title, about, prize, meta, button; ImU32 kind_col = kAccent, meta_col = kGrey; Key key = Key::A; std::vector<Link> links; std::string picture; };
    Words words() {
        Words w;
        const Tile *t = current();
        if (view_ == View::Setup) {
            const Dare &d = dare(choice_.id);
            const auto rows = setup_rows();
            const Row &r = rows[size_t(std::clamp(row_, 0, int(rows.size()) - 1))];
            const std::string why = easier();
            w.kind = std::string(d.name) + ", " + d.track;
            w.title = r.name;
            w.about = about(r.id);
            w.meta = d.circuit == dares::kCircuits - 1 ? "A bonus dare. It does not change your prize." : why.empty() ? "A win here counts." : "A win here won't count: " + why + ".";
            w.meta_col = d.circuit == dares::kCircuits - 1 ? kGrey : why.empty() ? kGood : kWarn;
            w.button = "Start";
            w.key = Key::Start;
            w.picture = picture();
            return w;
        }
        if (!t) return w;
        w.title = t->name;
        w.picture = t->picture;
        if (view_ == View::Lost) {
            const auto *e = special_events::all_restored()[size_t(t->item)];
            w.kind = "Lost Event";
            w.about = e->about;
            w.meta = t->note + " have a course for it.";
            w.button = "Set up";
            w.links = {{Key::Y, "Play online"}};
        } else if (view_ == View::Dares) {
            const Dare &d = dare(t->item);
            w.kind = dares::circuit_name(d.circuit);
            w.about = t->locked ? closed_because(d) : brief(d);
            w.meta = field(d) + (t->tick ? " Won." : "");
            if (t->tick) w.meta_col = kGood;
            if (t->locked) return w;
            w.button = picking_ ? "Choose" : t->tick ? "Play again" : "Play";
            if (!picking_) w.links = {{Key::X, "Set up"}, {Key::Y, "Play online"}};
        } else {
            const int f = t->item;
            const bool lost = f == kLostPrize, done = lost || feats::done(f), on = menu_->prize_on(prize(f));
            const std::string turn = on ? "Turn off" : "Turn on", where = lost ? "" : feat_place(f);
            w.kind = lost ? "Lost Prize" : done ? "Feat done" : "Feat";
            if (done && !lost) w.kind_col = kGood;
            w.about = lost ? "The original game never gave this prize out. You have it from the start." : feats::all()[size_t(f)].goal;
            w.prize = lost ? "One hit and you are out." : std::string("Prize: ") + prize_name(f) + ". " + feats::all()[size_t(f)].prize_about;
            if (!done && t->meter >= 0) w.meta = t->value + (f == 2 ? ", your best Eve so far" : "");
            w.button = done ? turn : feat_race(f).first ? "Set up" : "Go to " + where;
            if (!done && usable(f)) w.links = {{Key::X, turn}};
            w.picture = feat_race(f).first ? event_pictures::event(feat_race(f).second) : where == "Career" ? "menu:Home" : where == "Dares" ? event_pictures::dare(26) : event_pictures::event("No-Rules Race");
        }
        return w;
    }

    // ---- input -----------------------------------------------------------------------------------
    void press(const Tile &t) {
        press_t_ = now_;
        sound_ = Sound::Select;
        if (t.locked) { sound_ = Sound::Error; bump(0, 1); return; }
        if (view_ == View::Dares) {
            if (picking_) { pick(t.item); online_dare(); return; }
            choice_ = {t.item};
            if (split()) menu_->set_session_kind_here(SessionKind::Solo);
            start();
        } else if (view_ == View::Lost) {
            const auto *e = special_events::all_restored()[size_t(t.item)];
            menu_->preselect_race(t.picture.substr(5), e->name);
        } else if (t.item == kLostPrize || feats::done(t.item)) toggle(t.item);
        else if (feat_race(t.item).first) menu_->preselect_race(feat_race(t.item).first, feat_race(t.item).second);
        else if (feat_place(t.item) == "Dares") show(View::Dares);
        else menu_->select_home_nav(feat_place(t.item) == "Career" ? 1 : 2);
    }
    void leave() {
        sound_ = Sound::Back;
        if (picking_) menu_->set_sub_screen(Sub::None); else menu_->select_home_nav(0);
    }
    void shelf_input(const Input &in) {
        if (!picking_) {
            const Area *a = hit(in, AreaTab);
            const int step = in.next_tab ? 1 : in.prev_tab ? 2 : 0, to = a && in.click ? a->a : (int(view_) + (step == 2 ? 3 : step)) % 4;
            if (to == 3) { sound_ = Sound::Tab; menu_->open_prizes(); return; }
            if (to != int(view_)) { sound_ = Sound::Tab; show(View(to)); return; }
            if (a && in.click) return;
        }
        auto &p = place();
        bool accept = in.accept, x = in.details, y = in.reset;
        if (const Area *a = hit(in, AreaTile)) {
            const std::array<int, 2> there{a->a, a->b};
            if (in.mouse_moved && a->a == p[0] && there != p) { p = there; sound_ = Sound::Move; }
            if (in.click) { accept = there == p; if (!accept) { p = there; sound_ = Sound::Move; return; } }  // the first click shows it, the second takes it
        }
        if (in.click) { if (hit(in, AreaButton)) accept = true; if (const Area *a = hit(in, AreaMore)) (a->a == int(Key::X) ? x : y) = true; }
        if (in.back || in.close) { leave(); return; }
        const Tile *now = current();
        if (!now) return;
        const Tile t = *now;
        if (accept) { press(t); return; }
        if (x && !picking_ && !t.locked) {
            if (view_ == View::Dares) { pick(t.item); show(View::Setup); sound_ = Sound::Select; return; }
            if (view_ == View::Feats && usable(t.item)) { toggle(t.item); return; }
        }
        if (y && !picking_ && !t.locked) {
            if (view_ == View::Dares) { choice_ = {t.item}; online_dare(); return; }
            if (view_ == View::Lost) { online(t.picture.substr(5), t.name); return; }
        }
        const int dy = in.dy ? in.dy : in.wheel > 0 ? -1 : in.wheel < 0 ? 1 : 0;
        if (!in.dx && !dy) return;
        std::array<int, 2> to{p[0] + (in.dx ? 0 : dy), p[1] + in.dx};
        if (to[0] < 0 || to[0] >= int(shelves_.size()) || to[1] < 0 || (in.dx && to[1] >= int(shelves_[size_t(to[0])].tiles.size()))) { if (!in.wheel) bump(in.dx, in.dx ? 0 : dy); return; }
        if (!in.dx) to[1] = std::clamp(p[1] - first_col_[size_t(p[0])] + first_col_[size_t(to[0])], 0, int(shelves_[size_t(to[0])].tiles.size()) - 1);
        p = to;
        sound_ = Sound::Move;
    }
    void setup_input(const Input &in) {
        const auto rows = setup_rows();
        const int n = int(rows.size());
        row_ = std::clamp(row_, 0, n - 1);
        int turn = in.dx ? in.dx : in.section;
        bool accept = in.accept;
        if (const Area *a = hit(in, AreaRow)) {
            if (a->a != row_) { row_ = a->a; sound_ = Sound::Move; }
            if (in.click) { if (const Area *arrow = hit(in, AreaLess)) turn = arrow->b; else accept = true; }
        }
        if (in.close || in.key == 'S' || (in.click && hit(in, AreaButton))) { start(); return; }
        if (in.back) { sound_ = Sound::Back; stand_on(choice_.id); show(View::Dares); return; }
        if (in.details) { choice_ = {choice_.id}; if (split()) menu_->set_session_kind_here(SessionKind::Solo); sound_ = Sound::Select; say("Settings reset"); return; }
        if (in.reset) { online_dare(); return; }
        if (in.dy) { row_ = (row_ + (in.dy > 0 ? 1 : n - 1)) % n; sound_ = Sound::Move; return; }
        if (turn) { step_dir_ = turn; change(rows[size_t(row_)].id, turn); }
        else if (accept) { step_dir_ = 1; press_row(rows[size_t(row_)].id); }
    }

    // ---- how it went -----------------------------------------------------------------------------
    std::vector<Row> result_rows() const {
        std::vector<Row> out;
        const bool net = menu_->online_lobby();
        const Dare *n = dares::next();
        if (out_.online && !net) return {{"dares", "Dares", "", "", false}};
        if ((!net || menu_->hosting()) && out_.won && n) out.push_back({"next", "Next dare", std::string(n->name) + ", " + n->track});
        if (!net || menu_->hosting()) out.push_back({"again", out_.won || net ? "Play again" : "Try again"});
        if (net) { out.push_back({"lobby", "Back to lobby"}); if (!menu_->hosting()) out.push_back({"leave", "Leave lobby"}); return out; }
        out.push_back({"setup", "Set up"});
        if (out_.finished_all) out.push_back({"prize", "View prize"});
        out.push_back({"dares", "Dares"});
        return out;
    }
    void run(const std::string &id) {
        sound_ = Sound::Select;
        if (id == "next") { if (const Dare *n = dares::next()) { choice_ = {n->id}; stand_on(n->id); } }
        if (id == "next" || id == "again") {
            if (!menu_->online_lobby()) { start(); return; }
            online_dare();
            menu_->start_lobby();
        } else if (id == "lobby") menu_->set_sub_screen(Sub::None);
        else if (id == "leave") { menu_->press("leave", *fx_); menu_->select_home_nav(3); }
        else if (id == "setup") show(View::Setup);
        else if (id == "prize") { show(View::Feats); for (size_t r = 0; r < 3; ++r) { pos_[size_t(View::Feats)] = {int(r), 0}; build(); if (const Tile *t = current(); t && t->item == 0) break; } }
        else show(View::Dares);
    }
    void result_input(const Input &in) {
        const auto rows = result_rows();
        const int n = int(rows.size());
        row_ = std::clamp(row_, 0, n - 1);
        bool accept = in.accept;
        if (const Area *a = hit(in, AreaRow)) { if (a->a != row_) { row_ = a->a; sound_ = Sound::Move; } accept |= in.click; }
        if (in.back || in.close) { sound_ = Sound::Back; if (menu_->online_lobby()) menu_->set_sub_screen(Sub::None); else show(View::Dares); return; }
        if (in.dy) { row_ = (row_ + (in.dy > 0 ? 1 : n - 1)) % n; sound_ = Sound::Move; return; }
        if (accept) { press_t_ = now_; run(rows[size_t(row_)].id); }
    }

    // ---- drawing ---------------------------------------------------------------------------------
    bool show_car(float x, float y, float w, float h);
    float draw_words(float x, float y, float max_w);
    void draw_tile(const Tile &t, float x, float y, float focus, float a);
    void draw_shelves();
    void draw_rows(const std::vector<Row> &rows, float x, float y, float w);
    void draw_result();
    void draw_hints();

    Menu *menu_ = nullptr;
    Effects *fx_ = nullptr;
    View view_ = View::Dares;
    bool picking_ = false, placed_ = false, fresh_ = true;
    Choice choice_;
    dares::Outcome out_;
    std::vector<Shelf> shelves_;
    std::array<std::array<int, 2>, 3> pos_{};
    std::array<int, 8> first_col_{};
    std::vector<Spot> spots_;
    int row_ = 0, cols_ = 5, step_dir_ = 1;
    float col_w_ = 320, pic_h_ = 183, tile_h_ = 274, enter_t_ = 0, words_t_ = 0, win_t_ = 0;
    std::array<float, 2> laid_{};
    std::string words_key_ = "?";
    Words shown_, next_;
    crisp::Glide scroll_;
    std::array<crisp::Glide, 8> slide_;
    std::map<std::string, crisp::Glide> focus_;
    float yaw_ = 0.62f, turn_t_ = 0;
    std::shared_ptr<const menu_car::Car> car_;
    std::shared_ptr<const menu_model::View> model_;
    std::array<float, 3> model_at_{};
};

// The car the dare is driven in, turning with the right stick, while its row is chosen. It has its own box: no words over it.
bool DaresPage::show_car(float x, float y, float w, float h) {
    const auto rows = setup_rows();
    if (view_ != View::Setup || rows[size_t(std::clamp(row_, 0, int(rows.size()) - 1))].id != "car" || !menu_model::available()) return false;
    const Dare &d = dare(choice_.id);
    const auto &mine = menu_->split_seats()[0];
    const auto car = menu_car::get({choice_.own ? mine.car_model : d.car, choice_.own ? mine.vehicle_num : d.vehicle, native_garage::design_slot(split() ? native_garage::Origin::SplitScreen : native_garage::Origin::Solo, 0)});
    if (!car || !car->mesh) return false;
    const int pw = int(X(x + w) - X(x)), ph = int(Y(y + h) - Y(y));
    if (pw < 16 || ph < 16) return false;
    const std::array<float, 3> at{yaw_, float(pw), float(ph)};
    if (car != car_ || at != model_at_ || !model_) {
        car_ = car;
        model_at_ = at;
        auto v = std::make_shared<menu_model::View>();
        v->mesh = car->mesh;
        v->coats = car->coats;
        v->w = pw;
        v->h = ph;
        menu_model::orbit(*v, yaw_, 0.14f, 1.3f);
        model_ = v;
    }
    menu_model::show(model_);
    dl_->AddImageRounded(static_cast<ImTextureID>(kOverlayModelTex), P(x, y), P(x + w, y + h), {0, 0}, {1, 1}, IM_COL32_WHITE, X(8) - X(0));
    return true;
}

// Returns where the words end.
float DaresPage::draw_words(float x, float y, float max_w) {
    const Tile *c = current();
    const std::string key = number(int(view_)) + (view_ == View::Setup ? "row" + number(row_) : c ? c->id : "");
    if (key != words_key_) { words_t_ = words_key_ == "?" ? now_ - 1 : now_; if (words_key_ == "?") shown_ = next_; words_key_ = key; }
    const float since = now_ - words_t_;
    if (since >= 0.08f) shown_ = next_;
    const Words &w = shown_;
    const float a = since < 0.08f ? 1 - since / 0.08f : std::min(1.0f, (since - 0.08f) / 0.16f);
    x += 14 * (since < 0.08f ? 1 - a : 1 - crisp::ease((since - 0.08f) / 0.2f));
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    const crisp::Shadow soft{1, 8, rgb(0, int(255 * a))};
    const auto text = [&](const Style &s, const std::string &t, ImU32 col, size_t lines) { for (const auto &l : crisp::wrap(s, t, std::min(max_w, 760 * text_) * u_, int(lines))) { put(s, x, y, ink(col), l, soft); y += tall(s); } };
    if (!w.kind.empty()) { put(kStrong, x, y, ink(w.kind_col), crisp::ellipsis(kStrong, w.kind, max_w * u_), soft); y += tall(kStrong) + 16; }
    const std::string title = upper(w.title);
    const Style &big = title.size() > 17 || wide(kHero, title) > max_w ? kHeroLong : kHero;
    put(big, x, y, ink(kText), crisp::ellipsis(big, title, max_w * u_), {2, 14, rgb(0, int(204 * a))});
    y += tall(big) + 12;
    text(kLead, w.about, kText, 3);
    if (!w.prize.empty()) { y += 8; text(kLead, w.prize, kAccent, 2); }
    if (!w.meta.empty()) { y += 10; text(kBody, w.meta, w.meta_col, 3); }
    if (w.button.empty()) return y;
    y += 20;
    float bw, bh;
    main_button(w.key, w.button, x, y, a, bw, bh);
    float ox = x + bw + 26;
    for (const auto &l : w.links) {
        const float gw = glyph(l.key, ox, y + bh * 0.5f, a), end = ox + gw + 10 + put(kBody, ox + gw + 10, y + (bh - tall(kBody)) * 0.5f, ink(rgb(0xdfe4eb)), l.text, soft);
        areas_.push_back({X(ox), Y(y), X(end), Y(y + bh), AreaMore, int(l.key), 0});
        spots_.push_back({"link:" + l.text, l.text, "button", X(ox), Y(y), (end - ox) * u_, bh * u_, false});
        ox = end + 26;
    }
    return y + bh;
}

void DaresPage::draw_tile(const Tile &t, float x, float y, float focus, float a) {
    const float s = 1 + 0.03f * focus, w = col_w_, cx = x + w * 0.5f, cy = y + tile_h_ * 0.5f, r = 8 * u_ * s;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    const ImVec2 t0(sx(x), sy(y)), t1(sx(x + w), sy(y + tile_h_)), p1(t1.x, sy(y + pic_h_));
    const int v = t.locked ? 70 : int(219 + 36 * focus);
    face(t0, t1, r, focus, a);
    crisp::box(dl_, t0, p1, r, ink(rgb(0x1a2028)), ink(rgb(0x141920)), ImDrawFlags_RoundCornersTop);
    if (!t.picture.empty())
        if (const uint32_t tex = crisp::picture(crisp::small_picture(t.picture), int(w * u_ * 1.03f + 0.5f), int(pic_h_ * u_ * 1.03f + 0.5f))) quad_picture(tex, t0, p1, 1, ink(IM_COL32(v, v, v, 255)), r, ImDrawFlags_RoundCornersTop);
    const std::string big = t.locked ? "Locked" : t.value;
    if (!big.empty()) {
        const Style &st = t.locked || wide(kValue, big) > w - 32 ? kAll : kValue;
        put(st, cx - wide(st, big) * 0.5f, y + pic_h_ * 0.5f - tall(st) * 0.47f, ink(t.locked ? kSoft : t.value_col), big, {1, 6, rgb(0, int(200 * a))});
    }
    if (t.meter >= 0) {
        dl_->AddRectFilled(P(x + 16, y + pic_h_ - 22), P(x + w - 16, y + pic_h_ - 14), ink(rgb(0x2a313d)), 4 * u_);
        if (t.meter > 0) dl_->AddRectFilled(P(x + 16, y + pic_h_ - 22), P(x + 16 + std::max(8.0f, (w - 32) * std::min(1.0f, t.meter)), y + pic_h_ - 14), ink(kAccent), 4 * u_);
    }
    const float tx = in_units(sx(x + 14) - ox_), ty = in_units(sy(y + pic_h_ + 11) - oy_), zoom = focus <= 0 || focus >= 1 ? 1 : focus > 0.5f ? s / 1.03f : s;
    const Style &name = focus > 0.5f ? kNameOn : kName, &note = focus > 0.5f ? kStateOn : kState;
    put(name, tx, ty, ink(this->ink(focus, t.locked ? rgb(0x8f98a5) : kText)), crisp::ellipsis(kName, t.name, (w - 28) * u_), {}, zoom);
    put(note, tx, ty + tall(name) * zoom, ink(this->ink(focus, rgb(0xbcc4cf))), crisp::ellipsis(kState, t.note, (w - 28) * u_), {}, zoom);
    edge(t0, t1, r, focus, a);
    if (t.tick) stamp(kShelf, "WON", in_units(sx(x + w - 62) - ox_), in_units(sy(y + 40) - oy_), 9, a);
}

// One shelf for each circuit: up and down change the shelf, left and right slide along it.
void DaresPage::draw_shelves() {
    constexpr float kTop0 = 556, kEnd = 968, gap = 24;
    const float head = tall(kShelf), step = head + tile_h_ + 26;
    const auto p = place();
    const float target = step * float(p[0]);
    if (!ring_ready_) scroll_.jump(target); else scroll_.go(target, now_, 0.2f);
    const float sc = scroll_.at(now_);
    dl_->PushClipRect(P(-ox_ / u_, kTop0), P(W_ + ox_ / u_, kEnd), true);
    for (int pass = 0; pass < 2; ++pass)
        for (size_t r = 0; r < shelves_.size(); ++r) {
            const auto &shelf = shelves_[r];
            const float hy = kTop0 + 14 + step * float(r) - sc, ry = hy + head;
            const int n = int(shelf.tiles.size());
            int &first = first_col_[r];
            if (int(r) == p[0]) first = std::clamp(first, std::max(0, p[1] - cols_ + 1), p[1]);
            first = std::clamp(first, 0, std::max(0, n - cols_));
            const float slide = float(first) * (col_w_ + gap);
            if (!pass) { if (!ring_ready_) slide_[r].jump(slide); else slide_[r].go(slide, now_, 0.16f); }
            if (hy > kEnd + 12 || ry + tile_h_ < kTop0 - 20) continue;
            if (!pass) {
                const float w = put(kShelf, 96, hy, kText, shelf.title);
                put(kBody, 96 + w + 14, hy + (head - tall(kBody)) * 0.5f - 1, kGrey, crisp::ellipsis(kBody, shelf.note, (W_ - 192 - w - 14) * u_));
            }
            for (int c = 0; c < n; ++c) {
                const float x = 96 + float(c) * (col_w_ + gap) - slide_[r].at(now_);
                const bool on = int(r) == p[0] && c == p[1];
                if (on != (pass == 1) || x > W_ || x + col_w_ < 0) continue;
                const Tile &t = shelf.tiles[size_t(c)];
                auto &g = focus_[t.id];
                if (!ring_ready_) g.jump(on ? 1.0f : 0.0f); else g.go(on ? 1.0f : 0.0f, now_, 0.14f);
                const int row = int(r) - p[0];
                const float in = row < 0 || row > 1 ? 1 : crisp::ease((now_ - enter_t_ - float(c - first) * 0.022f) / 0.2f);
                draw_tile(t, x, ry + 18 * (1 - in), g.at(now_), in);
                const float a0 = std::max(ry, kTop0), a1 = std::min(ry + tile_h_, kEnd);
                if (a1 <= a0) continue;
                areas_.push_back({X(x), Y(a0), X(x + col_w_), Y(a1), AreaTile, int(r), c});
                spots_.push_back({t.id, t.name + ": " + (t.locked ? "Locked" : t.tick ? "Won" : t.value.empty() ? t.note : t.value), "card", X(x), Y(a0), col_w_ * u_, (a1 - a0) * u_, on});
            }
        }
    dl_->PopClipRect();
    ring(96 + float(p[1] - first_col_[size_t(p[0])]) * (col_w_ + gap) - 9, kTop0 + 14 + head - 8, col_w_ + 18, tile_h_ + 16, crisp::ease((now_ - enter_t_) / 0.2f));
}

void DaresPage::draw_rows(const std::vector<Row> &rows, float x, float y, float w) {
    const float h = 72, step = h + 12;
    for (int k = 0; k < int(rows.size()); ++k) {
        const Row &r = rows[size_t(k)];
        const bool on = k == row_;
        const float in = crisp::ease(std::clamp((now_ - enter_t_ - float(k) * 0.022f) / 0.2f, 0.0f, 1.0f)), ry = y + float(k) * step + 14 * (1 - in), ty = ry + (h - tall(kRow)) * 0.5f, right = x + w - 24;
        const auto ink = [&](ImU32 col) { return crisp::alpha(col, in); };
        auto &g = focus_["row:" + r.id];
        if (!ring_ready_) g.jump(on ? 1.0f : 0.0f); else g.go(on ? 1.0f : 0.0f, now_, 0.14f);
        const float f = g.at(now_);
        const ImVec2 a = P(x, ry), b = P(x + w, ry + h);
        face(a, b, 8 * u_, f, in);
        edge(a, b, 8 * u_, f, in);
        const float nw = put(kRow, x + 24, ty, ink(this->ink(f, kText)), r.name);
        areas_.push_back({a.x, a.y, b.x, b.y, AreaRow, k, 0});
        spots_.push_back({"row:" + r.id, r.value.empty() ? r.name : r.name + ": " + r.value, r.turns ? "choice" : "button", a.x, a.y, b.x - a.x, b.y - a.y, on});
        if (r.turns) {
            const float vw = wide(kRow, r.value), vx = right - 26 - vw;
            put(kRow, vx, ty, ink(this->ink(f, kText)), r.value);
            if (!r.note.empty() && x + 24 + nw + 16 + wide(kBody, r.note) < vx - 40) put(kBody, x + 24 + nw + 16, ry + (h - tall(kBody)) * 0.5f, ink(this->ink(f, kWarn)), r.note);
            for (const int side : {-1, 1}) {
                const ImVec2 m = P(side < 0 ? vx - 22 : right - 8, ry + h * 0.5f);
                const float d = 8 * u_ * float(side);
                dl_->AddTriangleFilled(ImVec2(m.x - d * 0.7f, m.y - 10 * u_), ImVec2(m.x - d * 0.7f, m.y + 10 * u_), ImVec2(m.x + d, m.y), ink(this->ink(f, crisp::mix(rgb(0x667080), kAccent, f))));
                areas_.push_back({m.x - 22 * u_, a.y, m.x + 22 * u_, b.y, AreaLess, k, side});
            }
        } else if (!r.value.empty()) put(kBody, right - wide(kBody, r.value), ry + (h - tall(kBody)) * 0.5f, ink(this->ink(f, kGrey)), r.value);
    }
    ring(x - 6, y + float(row_) * step - 6, w + 12, h + 12, crisp::ease((now_ - enter_t_) / 0.2f));
}

void DaresPage::draw_result() {
    const Dare &d = dare(out_.id);
    const bool counts = out_.easier.empty(), bonus = d.circuit == dares::kCircuits - 1;
    float y = 130;
    const crisp::Shadow soft{1, 8, rgb(0)};
    put(kStrong, 96, y, kAccent, std::string(dares::circuit_name(d.circuit)) + (bonus || d.circuit != 4 ? ". " : " ") + (out_.won && counts ? "" : std::string(d.name) + ", ") + d.track, soft);
    y += tall(kStrong) + 16;
    const float pop = crisp::ease(std::clamp((now_ - win_t_) / 0.32f, 0.0f, 1.0f));
    put(kHero, 96 + 30 * (1 - pop), y, crisp::alpha(kText, pop), out_.won ? counts ? upper(d.name) : "FIRST PLACE" : "DARE LOST", {2, 14, rgb(0, 204)});
    if (out_.won && counts) stamp(kRace, "DARE WON", std::max(96 + 860 + 60 + (W_ - 1016 - 40) * 0.5f, W_ * 0.70f), 330, now_ - win_t_ - kStamp);
    y += tall(kHero) + 12;
    std::string text;
    if (out_.won && counts && out_.online) text = "You finished first, so the win is yours. ";
    if (out_.won && counts && !out_.online && humans() > 1 && out_.winner) text = menu_->player_name(out_.winner - 1) + " finished first, and that counts for all of you. ";
    if (!out_.won && out_.place > 1) text = "You finished " + number(out_.place) + " of " + number(out_.cars) + ". ";
    text += out_.won ? counts ? bonus ? "A bonus dare, done." : number(dares::won_count()) + " of 26 dares won." : "This win doesn't count: " + out_.easier + "."
                     : menu_->online_lobby() && !menu_->hosting() ? "Only first place wins. The host picks the next race." : "Only first place wins. Try again.";
    const float w = std::min(W_ - 192, 860.0f);
    for (const auto &l : crisp::wrap(kLead, text, w * u_, 3)) { put(kLead, 96, y, kText, l, soft); y += tall(kLead); }
    std::string gift, inside;
    if (out_.finished_all) { gift = "You have won Dare mode!"; inside = "Turbo Boost is now unlocked! Turn it on in Feats or Cheats."; }
    else if (!out_.opened.empty()) {
        gift = out_.opened.size() == 3 ? "Three new circuits" : out_.opened.size() > 1 ? "New circuits" : "New circuit";
        for (const int c : out_.opened) inside += (inside.empty() ? "" : ", ") + std::string(dares::circuit_name(c));
        if (inside.back() == '!') inside.pop_back();
        inside += out_.opened.size() > 1 ? " are open." : " is open.";
    }
    y += 22;
    if (!gift.empty()) {
        const auto lines = crisp::wrap(kLead, inside, (w - 52) * u_, 3);
        const float h = 40 + tall(kDialog) + tall(kLead) * float(lines.size());
        crisp::box(dl_, P(96, y), P(96 + w, y + h), 10 * u_, rgb(0x5a4022, 238), rgb(0x46321c, 238));
        dl_->AddRect(P(96, y), P(96 + w, y + h), kAccent, 10 * u_, 0, 2 * u_);
        put(kDialog, 122, y + 18, kAccent, gift);
        float ly = y + 20 + tall(kDialog);
        for (const auto &l : lines) { put(kLead, 122, ly, kText, l); ly += tall(kLead); }
        y += h + 22;
    }
    draw_rows(result_rows(), 96, y, w);
}

void DaresPage::draw_hints() {
    Hints h;
    const Tile *t = current();
    if (dialog_open_) h = {{Key::A, "Select"}, {Key::B, dialog_.back}};
    else if (view_ == View::Setup) h = {{Key::Start, "Start"}, {Key::LT, ""}, {Key::RT, "Change"}, {Key::X, "Reset"}, {Key::Y, "Play online"}, {Key::B, "Back"}};
    else if (view_ == View::Result) h = {{Key::A, "Select"}, {Key::B, menu_->online_lobby() ? "Back to lobby" : "Dares"}};
    else {
        const std::string home = picking_ ? "Back to lobby" : "Home";
        if (t && view_ == View::Lost) h = {{Key::A, "Set up"}, {Key::Y, "Play online"}};
        else if (t && view_ == View::Feats) h = {{Key::A, t->item == kLostPrize || feats::done(t->item) ? "On / Off" : feat_race(t->item).first ? "Set up" : "Go"}};
        else if (t && !t->locked) { h = {{Key::A, picking_ ? "Choose" : t->tick ? "Play again" : "Play"}}; if (!picking_) { h.push_back({Key::X, "Set up"}); h.push_back({Key::Y, "Play online"}); } }
        h.push_back({Key::B, home});
    }
    footer(h);
    if (dialog_open_ || (view_ != View::Dares && view_ != View::Feats)) return;
    const std::string sum = view_ == View::Dares ? number(dares::won_count()) + " of 26 dares won" : number(feats::done_count()) + " of 8 feats done";
    put(kBody, W_ - 96 - wide(kBody, sum), 1006 - tall(kBody) * 0.5f, kText, sum);
}

void DaresPage::draw(ImDrawList *dl, const Frame &f, Menu &menu) {
    tick();
    dl_ = dl;
    menu_ = &menu;
    size(f);
    if (!crisp::ready()) { dl_->AddRectFilled(ImVec2(0, 0), ImVec2(f.w, f.h), kInk); return; }
    if (laid_ != std::array<float, 2>{W_, text_}) fresh_ = true;
    sync();
    if (fresh_) { fresh_ = false; enter_t_ = now_; ring_ready_ = line_ready_ = false; words_key_ = "?"; focus_.clear(); }
    areas_.clear();
    spots_.clear();
    dl_->Flags |= ImDrawListFlags_AntiAliasedLines | ImDrawListFlags_AntiAliasedFill;
    if (view_ == View::Result) {
        const float shake = out_.won && out_.easier.empty() ? thud(now_ - win_t_ - kStamp) * u_ : 0;
        oy_ += shake;
        backdrop(event_pictures::dare(out_.id), true);
        oy_ -= shake;
        draw_result();
    } else {
        next_ = words();
        const bool setup = view_ == View::Setup;
        backdrop(next_.picture);
        const float w = put(kTitle, 96, 62, kText, setup ? "SET UP THIS DARE" : picking_ ? "CHOOSE A DARE" : "DARES AND FEATS");
        if (!setup && !picking_) tabs(kTabs, int(view_), 96 + w + (narrow() ? 22 : 40), narrow() ? kTabTight : kTab, narrow() ? 17.0f : 24.0f);
        if (setup) {
            const float left = std::min(820.0f, W_ * 0.5f);
            draw_rows(setup_rows(), 96, 150, left);
            const float x = 96 + left + 56, w = W_ - 96 - x, end = draw_words(x, 156, w) + 24;
            show_car(x, end, w, 950 - end);
        } else { draw_words(96, 156, W_ * 0.62f - 96); draw_shelves(); }
    }
    draw_dialog();
    if (dialog_open_) {
        spots_.clear();
        for (const Area &o : areas_) if (o.kind == AreaOption && o.a < int(dialog_.options.size()))
            spots_.push_back({"option:" + number(o.a), dialog_.options[size_t(o.a)].label, "button", o.x0, o.y0, o.x1 - o.x0, o.y1 - o.y0, o.a == dialog_.focus});
    }
    draw_hints();
    draw_toast();
    draw_race();
}

}  // namespace

std::unique_ptr<frontend::HubPage> create() { return std::make_unique<DaresPage>(); }

}  // namespace dares_page
