// play_ui.cpp - see play_ui.h.
#include "added_car_files.h"
#include "play_ui.h"
#include "../core/crash_handler.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <ctime>

#include "../../src/battle_layout.h"
#include "../../src/career_saves.h"
#include "../../src/field_plan.h"
#include "../../src/join_link.h"
#include "../../src/menu_car.h"
#include "../../src/mutator_presets.h"
#include "../../src/native_save.h"
#include "../../src/special_events.h"
#include "../../src/updater_service.h"
#include "event_pictures.h"
#include "menu_pictures.h"
#include "page_kit.h"
#include "quick_eve.h"
#include "track_film.h"
#include "ui_preview.h"

extern std::string g_game_root;

namespace play_ui {
namespace {

using namespace page_kit;
using frontend::Effects;
using frontend::HubPage;
using frontend::Menu;
using frontend::Page;
using game_frontend::SessionKind;
using Sub = Menu::SubScreen;

const char *const kTop[] = {"Home", "Career", "Quick Race", "Multiplayer", "Workshop", "Settings", "Cheats"};
const char *const kSections[] = {"Mode", "Weapons", "Physics", "Drivers"};
// The order PlayStation controllers light up in: blue, red, green, pink.
constexpr ImU32 kSeatCol[4] = {rgb(0x5fb0ff), rgb(0xff6f66), rgb(0x7ddb7a), rgb(0xff8fd6)};
constexpr ImU32 kSeatInk = rgb(0x10131a);

struct Words2 { const char *name, *about; };
constexpr Words2 kTracks[] = {
    {"Anoka", "Dirt oval, downtown lights and the big bridge."}, {"Ashland", "A banked dirt oval out among the farms."}, {"Baxter", "A dirt bowl under the lights."},
    {"Dennison", "Dirt oval with a wide open middle."}, {"Dundas", "Packed clay under a big sky."}, {"Eagan", "Rough dirt under the smokestacks and the railway bridge."},
    {"Gilroy", "Night racing around a big ramp."}, {"Hampton", "Night racing in front of full stands."}, {"Hastings", "Dirt, fields and floodlights."},
    {"Home", "Open country around your own garage."}, {"Kenyon", "Fast dirt under the big Kenyon sign."}, {"Mankato", "Paved, fast and out in the hills."},
    {"Welch", "Short, tight and rough."}, {"Woodly", "Wide open dirt with trees in the way."}};
constexpr Words2 kModes[] = {
    {"Battle", "Wreck other cars to score. First to the target wins."}, {"No-Rules Race", "A race with full contact. Finish first to win."}, {"Figure-8", "The track crosses itself, so cars come from the side. Finish first to win."}, {"Figure-8 Jump Race", "A crossing and a jump on every lap. Finish first to win."},
    {"Jump Race", "A race over big jumps. Finish first to win."}, {"Knock-Out", "Knock the other cars out. If you are knocked out, it is over."}, {"Last Man Race", "The car in last place goes out. Last car left wins."}, {"Suicide Race", "Half the cars drive the wrong way. Finish first to win."},
    {"School Bus Race", "Everyone drives a bus. Finish first to win."}, {"Trailer Race", "Every car pulls a trailer. Finish first to win."}, {"Chain Race", "Two cars are chained together. Finish first to win."}, {"Whip Around Race", "Drive out, turn around and race back. Finish first to win."},
    {"Flagpole Race", "Drive around the flagpole every lap. Finish first to win."}, {"Forward-Backward Race", "Drive one lap forward, then one in reverse. Finish first to win."}, {"Stop-and-Go Race", "Stop at the mark every lap, then go. Finish first to win."},
    {"Shortcut Race", "Shortcuts save time but are risky. Finish first to win."}, {"Point-To-Point Race", "One drive from start to end, no laps. Finish first to win."}, {"Demolition Derby", "Wreck the other cars to score. Most points wins."}, {"Push-Off", "Push the other cars out of the ring. Most points wins."},
    {"Red Rover", "Drive across the field without getting wrecked. Most points wins."}, {"Survival", "Get to each safe ring before time runs out."}, {"Gauntlet", "One player drives the hearse. Everyone else tries to wreck it."}, {"Detention", "One player drives the school bus. Everyone else tries to wreck it."},
    {"Wrangling", "Catch the runaway car before time runs out."}, {"Soccer Match", "Hit the giant ball into the other goal. Most goals wins."}, {"Capture the Flag", "Take the flag and bring it back. First to the target wins."}};
constexpr Words2 kParty[] = {  // by mutator::PRESET_*
    {"Standard", "The original rules."}, {"", ""}, {"Tips", "One car is tagged. Hit another car to pass it on before time runs out."},
    {"Infection", "One car starts infected. Every car it hits is infected too."}, {"DestructionWare", "The rules change every 25 seconds."},
    {"Fiesta Roulette", "Weapons, gravity and grip change every 20 seconds."}, {"", ""}, {"My own mode", "Your own rules."},
    {"Crown Run", "Two teams, one crown. Wreck the king to take it, then hold the castle as it moves."},
    {"Burn the Hay", "Set as much hay on fire as you can in 3 minutes. Starts slow, gets faster as you do well."}};
static_assert(std::size(kParty) == mutator::PRESET_COUNT);
struct RuleWords { const char *id, *name, *about; float low = 0, high = 0; bool rolled = false; };  // the range, for its bar; rolled: Fiesta Roulette picks it
constexpr RuleWords kRules[] = {
    {"draft_fuse", "Fuse", "How long the tagged car has before it blows.", 5.0f, 120.0f}, {"draft_storm_r", "Safe zone size", "How big the safe zone is at the start.", 20.0f, 250.0f},
    {"draft_storm_s", "Shrink speed", "How fast the safe zone closes in.", 0.0f, 10.0f}, {"draft_storm_dps", "Storm damage", "Damage every second outside the zone.", 0.0f, 100.0f}, {"draft_fiesta", "Reroll every", "Time between new weapons and physics.", 5.0f, 120.0f},
    {"draft_shuffle", "Mix up the rounds", "The short rounds come in a random order."}, {"draft_turbo", "Turbo", "Everyone gets a turbo boost."}, {"draft_chickens", "Chicken launcher", "Exploding chickens, fired straight ahead."},
    {"draft_chicken_reload", "Chicken reload", "Seconds between shots.", 0.25f, 10.0f, true}, {"draft_chicken_force", "Chicken blast", "How hard the explosion throws cars.", 0.25f, 8.0f, true}, {"draft_ohk", "One-hit wrecks", "A solid hit wrecks the other car."},
    {"draft_deadly", "Leader loses health", "Being in first place slowly hurts your car."}, {"draft_invincible", "Unbreakable cars", "Cars never wreck. A Battle then goes on until you leave it."}, {"draft_grav", "Gravity", "Low is the moon, high is glued down.", 0.1f, 4.0f, true},
    {"draft_mass", "Car weight", "Heavy cars hit harder and are slow to pull away.", 0.4f, 5.0f, true}, {"draft_grip", "Tyre grip", "Low slides like ice, high sticks like a slot car.", 0.2f, 3.0f, true}, {"draft_torque", "Engine power", "How hard cars pull away.", 0.25f, 3.0f, true},
    {"draft_speed", "Top speed", "How fast cars can go.", 0.4f, 3.0f, true}, {"draft_dmg", "Damage taken", "How much each hit hurts. At 0 nobody can wreck.", 0.0f, 5.0f, true}, {"play_ai", "Opponents", "How many computer drivers join, up to 128 cars in total."},
    {"draft_save_json", "Save as my own mode", "Saves these rules as a mode under Choose a mode, My modes."}};

template <size_t N> const char *about_of(const Words2 (&list)[N], const std::string &name) {
    for (const auto &w : list) if (name == w.name) return w.about;
    return nullptr;
}
std::string car_name(std::string n) {  // the game's own names, spaced
    if (n == "Copcar") return "Cop Car";
    if (auto t = added_car::title(n); !t.empty()) return t;
    if (n.size() > 7 && n.compare(0, 7, "Trailer") == 0 && std::isdigit((unsigned char)n[7])) n.insert(7, " ");
    return n;
}
std::string class_name(const std::string &c) {
    if (c == "MODDED") return "Workshop";
    std::string out = c;
    for (size_t i = 1; i < out.size(); ++i) out[i] = char(tolower((unsigned char)out[i]));
    return out;
}
std::string series_about(const std::string &s) { return s + " car. Races its own series" + (s.find("irt") != s.npos || s.find("obby") != s.npos ? ", best on dirt." : ", best on tarmac."); }
// The paint a seat wears: "24 Jeff Gordon", or "3 of 5" on a car whose paints have no names.
std::string paint_name(uint32_t number, int paint, int count) {
    const std::string named = added_car::label(number);
    return named.empty() ? std::to_string(paint + 1) + " of " + std::to_string(count) : named;
}
const char *class_about(const std::string &c) {
    if (c == "COMPACT") return "Light, quick and easy to turn.";
    if (c == "MIDSIZE") return "Good all-rounder that can take a hit.";
    if (c == "MUSCLE") return "Big engine, big hits, big slides.";
    if (c == "SPECIAL") return "Heavy and odd.";
    if (c == "TRAILERS") return "No engine at all. Good luck.";
    if (c == "CAREER") return "Your own car, in the paint it wears in Career.";
    return "Added from the Workshop.";
}
// "25.00 S" -> "25 s", "0.25 M/S" -> "0.25 m/s", "1.10X" -> "1.1x", "ON" -> "On", "GAME DEFAULT" -> "Game default"
std::string rule_value(const std::string &v) {
    std::string out;
    if (!v.empty() && std::isdigit((unsigned char)v[0]) && v.find('.') != std::string::npos) {
        const size_t end = v.find_first_not_of("0123456789.");
        out = v.substr(0, end);
        while (out.back() == '0') out.pop_back();
        if (out.back() == '.') out.pop_back();
        for (size_t i = end; i < v.size(); ++i) out += char(tolower((unsigned char)v[i]));
        return out;
    }
    out = v;
    for (size_t i = 1; i < out.size(); ++i) out[i] = char(tolower((unsigned char)out[i]));
    return out;
}
std::string plural(int n, const char *one, const char *many) { return std::to_string(n) + " " + (n == 1 ? one : many); }
std::string clock_text(int s) { char b[16]; std::snprintf(b, sizeof b, "%d:%02d", s / 60, s % 60); return b; }

// The picture of a track: the menu's own, or the one a mod brought.
std::string track_picture(const std::string &name) {
    if (name.empty()) return {};
    if (!menu_pictures::find(name).empty()) return "menu:" + name;
    return ui_preview::added_track_picture(name);
}

enum class View { Home, Race, Pick, Rules, Join };
enum { AreaUpdaterUpdate = AreaRow + 1, AreaUpdaterLater, AreaMotdDismiss, AreaMotdCta };

struct Cell {
    std::string id;           // what it is, and its id in the accessibility tree
    std::string name, note;   // the two lines under the picture
    std::string picture;      // a crisp::picture path
    std::string value;        // big words in place of a picture
    uint32_t car = 0;         // portrait, and the 3D car
    std::string model;
    int seat = -1;            // split-screen player
    bool now = false;         // the one in use
    int number = 0;           // its step in setting up a race
    int item = -1;            // Menu::browser_items() index
    int card = -1;            // Menu::activate_home_card index
    float meter = -1;         // 0..1: how much of its range is used
    int span = 1;             // columns it takes
};
struct Shelf { std::string title; std::vector<Cell> cells; };

struct Words {
    std::string kind, title, about, meta;
    ImU32 meta_col = kGrey;
    std::string button;
    Key key = Key::A;
    std::string other;     // what A does when the button is Start
    std::string picture;
    uint32_t car = 0;
    std::string model;
    int seat = 0;
};

class Play final : public HubPage, page_kit::Kit {
  public:
    explicit Play(std::string version) : version_(std::move(version)) {}

    void opened() override { menu_car::designs_changed(); last_ = {}; dialog_open_ = false; racing_ = false; }
    void prepare(const Frame &f) override { size(f); }
    const std::vector<Spot> &spots() const override { return spots_; }

    void update(Menu &menu, const Input &given, Effects &fx) override {
        const Input in = settle(given);
        tick();
        menu_ = &menu;
        fx_ = &fx;
        sound_ = Sound::None;
        areas_ok_ = true;
        sync();
        if (view_ == View::Home && !dialog_open_)
            if (const std::string why = native_save::take_load_problem(); !why.empty()) open({.title = "Your save could not be loaded", .text = why, .options = {{.label = "OK"}}});
        if (racing_) {
            if (now_ - race_t_ > 0.45f) { racing_ = false; menu.press(split() ? "launch_split" : "launch_solo", fx); }
        } else if (dialog_open_) dialog_input(in);
        else if (view_ == View::Join) join_input(given);
        else if (view_ == View::Rules) rules_input(in);
        else shelf_input(in);
        turn_car(given);
        if (sound_ != Sound::None) fx.sound = sound_;
        sync();
        fx_ = nullptr;
    }

    void draw(ImDrawList *dl, const Frame &f, Menu &menu) override;

  private:
    // ---- the race --------------------------------------------------------------------------------
    bool split() const { return menu_->session_kind() == SessionKind::SplitScreen; }
    int humans() const { return split() ? std::clamp(menu_->split_players(), 2, 4) : 1; }
    int room() const { return int(battle_layout::kMaxCars) - humans(); }
    const game_frontend::SplitSeatConfig &seat(int i) const { return menu_->split_seats()[size_t(std::clamp(i, 0, 3))]; }
    // The car the chooser has marked: the lobby's when it was opened from a lobby.
    bool has_car(const std::string &model, uint32_t number, bool career) const {
        if (const std::string &rule = menu_->car_browser_for(); !rule.empty()) {
            if (!menu_->online_lobby()) { const auto r = menu_->race_numbers().rules; return int(number) == (rule == "hunted_car" ? r.hunted_car : r.other_car); }
            for (const auto &o : snap_.options) if (o.id == rule) return o.value == model;
            return false;
        }
        if (!menu_->online_lobby()) { const auto &s = seat(menu_->car_browser_seat()); return career ? number == s.vehicle_num : model == s.car_model; }
        if (career) return number == snap_.car_pic;
        for (const auto &c : snap_.car_catalog)
            if (c.model == model) return frontend::wears(c, snap_.car_pic);
        return false;
    }
    native_garage::Origin car_origin() const { return menu_->online_lobby() ? native_garage::Origin::Online : split() ? native_garage::Origin::SplitScreen : native_garage::Origin::Solo; }
    std::string track_name() const {
        const std::string &map = menu_->offline_custom_map();
        if (map.empty()) return menu_->offline_track();
        for (const auto &m : snap_.custom_maps) if (m.id == map) return m.title.empty() ? m.id : m.title;
        return map;
    }
    std::string mode_name() const {
        const int p = menu_->offline_preset();
        return p == mutator::PRESET_CUSTOM_JSON ? menu_->mutator_draft().name : p > 0 ? kParty[p].name : menu_->offline_event();
    }
    static std::string event_picture(const std::string &event, const std::string &track) {
        const std::string own = event_pictures::event(event);
        return own.empty() ? track_picture(track) : own;
    }
    std::string mode_picture() const {
        const std::string party = event_pictures::party(menu_->offline_preset());
        return party.empty() ? event_picture(menu_->offline_event(), menu_->offline_track()) : party;
    }

    // One number setting: its row, words, how it reads and the quick picks.
    struct Number { const char *row, *name, *about; std::array<int, 3> quick; };
    static constexpr Number kNumbers[] = {
        {"play_ai", "Opponents", "How many computer drivers join, up to 128 cars in total.", {31, 63, 127}},
        {"play_laps", "Laps", "How long the race is.", {3, 5, 10}},
        {"play_kills", "Kills to win", "First driver to this many wins.", {5, 10, 25}},
        {"play_time", "Time limit", "The match ends when this runs out.", {180, 300, 600}},
        {"play_flags", "Flags to win", "First driver to this many wins.", {3, 5, 10}},
        {"play_targets", "Targets", "How many hearses, buses, runaways or balls are in play.", {-1, 4, 16}}};
    static const Number *number(const std::string &row) { for (const auto &n : kNumbers) if (row == n.row) return &n; return nullptr; }
    static int &field(Menu::RaceNumbers &n, const std::string &row) {
        return row == "play_ai" ? n.ai : row == "play_laps" ? n.laps : row == "play_kills" ? n.rules.kills : row == "play_time" ? n.rules.time_limit_s : row == "play_flags" ? n.rules.flags : n.rules.targets;
    }
    std::string reads(const std::string &row) const {
        Menu::RaceNumbers n = menu_->race_numbers();
        const int v = field(n, row);
        if (row == "play_ai") return v < 0 ? "Default" : v == 0 ? "None" : v >= room() ? "Full, " + std::to_string(room()) : std::to_string(v);
        if (row == "play_laps") return v < 1 ? "Default" : std::to_string(v);
        if (row == "play_kills") return v < 1 ? "Default, " + std::to_string(match_rules::kNativeKills) : std::to_string(v);
        if (row == "play_time") return v < 1 ? "Default" : clock_text(v);
        if (row == "play_flags") return v < 1 ? "Default, " + std::to_string(match_rules::kNativeFlags) : std::to_string(v);
        return v == 0 ? "Default" : v < 0 ? "All against 1" : std::to_string(v);
    }
    static std::string quick_text(const std::string &row, int v) {
        if (row == "play_ai") return std::to_string(v + 1) + " cars";
        if (row == "play_laps") return std::to_string(v) + " laps";
        if (row == "play_kills") return std::to_string(v) + " kills";
        if (row == "play_time") return std::to_string(v / 60) + " minutes";
        if (row == "play_flags") return std::to_string(v) + " flags";
        return v < 0 ? "All against 1" : std::to_string(v) + " targets";
    }
    std::string summary() const {
        std::string out = mode_name();
        const auto add = [&](const std::string &t) { if (!t.empty()) out += ", " + t; };
        const auto n = menu_->race_numbers();
        add(n.ai >= 0 ? std::to_string(std::min(n.ai, room()) + humans()) + " cars" : "default opponents");
        for (const auto &g : goals_) {
            if (g == "play_laps" && n.laps > 0) add(plural(n.laps, "lap", "laps"));
            if (g == "play_kills") add("first to " + plural(n.rules.kills > 0 ? n.rules.kills : match_rules::kNativeKills, "kill", "kills"));
            if (g == "play_time" && n.rules.time_limit_s > 0) add(clock_text(n.rules.time_limit_s) + " on the clock");
            if (g == "play_flags") add("first to " + plural(n.rules.flags > 0 ? n.rules.flags : match_rules::kNativeFlags, "flag", "flags"));
            if (g == "play_targets" && n.rules.targets) add(n.rules.targets < 0 ? "all against 1" : plural(n.rules.targets, "target", "targets"));
        }
        if (menu_->custom_rules_apply() && menu_->rules_changed()) add("custom rules");
        return out + ".";
    }

    // ---- what is on the page ---------------------------------------------------------------------
    static View view_of(const Menu &m) {
        switch (m.sub_screen()) {
        case Sub::HomeHub: return View::Home;
        case Sub::ModeBrowser: case Sub::MapBrowser: case Sub::CarBrowser: return View::Pick;
        case Sub::RulesDrawer: return View::Rules;
        case Sub::SeatSetup: return View::Join;
        default: return View::Race;
        }
    }
    std::array<int, 2> &place() { return pos_[int(view_) * 100 + (view_ == View::Pick ? int(sub_) * 10 : view_ == View::Race && split())]; }
    const Cell *current() {
        const auto &p = place();
        return p[0] < int(shelves_.size()) && p[1] < int(shelves_[size_t(p[0])].cells.size()) ? &shelves_[size_t(p[0])].cells[size_t(p[1])] : nullptr;
    }

    void sync() {
        Menu &m = *menu_;
        if (m.network()) snap_ = m.network()->snapshot();
        m.resolve_seats();
        const View v = view_of(m);
        const auto stamp = std::array<int, 4>{int(v), int(m.sub_screen()), m.browser_category(), 0};
        const bool fresh = stamp != last_, moved = stamp[0] != last_[0] || stamp[1] != last_[1];
        const int moved_from = last_[0];
        last_ = stamp;
        view_ = v;
        sub_ = m.sub_screen();
        if (v == View::Race && split() && m.seat_devices().size() < 2) m.set_session_kind(SessionKind::Solo);  // left the seat screen alone
        if (v == View::Race) {
            goals_ = m.goals();
            const auto group = m.mode_group();
            hunted_ = match_rules::mode_has_sides(group) ? match_rules::hunted_name(group) : nullptr;
        }
        build();
        if (fresh) {
            if (v == View::Pick) {  // on the one in use
                auto &p = place();
                p = {0, 0};
                if (moved) for (size_t r = 0; r < shelves_.size(); ++r) for (size_t c = 0; c < shelves_[r].cells.size(); ++c) if (shelves_[r].cells[c].now) p = {int(r), int(c)};
            }
            if (v == View::Race && (moved_from == int(View::Home) || moved_from < 0)) place() = {0, 0};
            if (v == View::Rules) line_ = 0;
            enter_t_ = now_;
            ring_ready_ = false;
            if (moved) { line_ready_ = false; words_key_ = "?"; focus_.clear(); }
        }
        auto &p = place();
        p[0] = std::clamp(p[0], 0, std::max(0, int(shelves_.size()) - 1));
        p[1] = shelves_.empty() ? 0 : std::clamp(p[1], 0, std::max(0, int(shelves_[size_t(p[0])].cells.size()) - 1));
        if (const std::string why = m.take_launch_error(); !why.empty())
            open({.title = "THE RACE DID NOT START", .text = why, .options = {{"Try again", "", [this] { start(); }}, {"Change something first", "", {}}}});
        else if (!m.status().empty()) say(m.status());
        m.set_status("");
    }

    // Quick Race always shows its whole set-up: two rows, never a scroll. The others are shelves that run on.
    void layout() {
        const bool race = view_ == View::Race;
        laid_ = {W_, text_};
        cols_ = race ? 5 : std::clamp(int((W_ - 168) / (344 * (1 + (text_ - 1) * 0.6f))), 2, 8);
        if (view_ == View::Home && cols_ >= 4 && text_ < 1.05f) cols_ = 6;  // all six tiles in one row
        shelf_top_ = race ? 492 : 556 + 60 * std::max(0.0f, text_ - 1);
        row_gap_ = race ? 12 : 26;
        const float words = race ? 0 : 23 + 68 * text_;
        pic_h_ = race ? (968 - 8 - shelf_top_ - row_gap_) * 0.5f - tall(kStrong) - 8 : 183 - 50 * (text_ - 1);
        tile_h_ = pic_h_ + words;
        // Large text: the race's settings get fewer, taller tiles in as many rows as they need.
        const float need = 13 + tall(kBody) + 6 + tall(kValue) + tall(kState) + 14;
        roomy_ = race && need > tile_h_;
        if (roomy_) {
            cols_ = std::clamp(int((W_ - 168) / (344 * (1 + (text_ - 1) * 0.6f))), 2, 5);
            shelf_top_ = 156 + 16 + tall(kHero) + 12 + tall(kLead) + 12 + tall(kBody) + 22 + 36 + 34 * std::max(1.0f, text_) + 24;
            row_gap_ = 26;
            pic_h_ = tile_h_ = need;
        }
        col_w_ = (W_ - 192 - 24 * float(cols_ - 1)) / float(cols_);
    }
    void add(const std::string &title, const std::vector<Cell> &cells) {
        for (size_t at = 0; at < cells.size(); at += size_t(cols_))
            shelves_.push_back({at ? "" : title, {cells.begin() + long(at), cells.begin() + long(std::min(cells.size(), at + size_t(cols_)))}});
    }
    // The dares take turns in the picture, the next one to win first. The one after is read ahead, so it never blinks.
    std::string dare_picture() const {
        const auto *next = dares::next();
        const int first = next ? next->id : 1, turn = still_ ? 0 : int(now_ / 4);
        const auto at = [&](int n) { return event_pictures::dare((first - 1 + n) % 26 + 1); };
        int w, h;
        picture_box(w, h);
        crisp::picture(at(turn + 1), w, h, 0.5f, 0.4f);
        crisp::picture(at(turn + 1), int(col_w_ * u_ * 1.03f + 0.5f), int(pic_h_ * u_ * 1.03f + 0.5f));
        return at(turn);
    }
    Cell car_cell(int i) const {
        const auto &s = seat(i);
        Cell c{.id = "seat" + std::to_string(i) + "_car", .name = "Car", .value = car_name(s.car_model), .car = s.vehicle_num, .model = s.car_model};
        c.note = split() ? (added_car::label(s.vehicle_num).empty() ? "Paint " : "") + paint_name(s.vehicle_num, s.paint, menu_->paint_count(i)) : "Any car, any class";
        c.seat = split() ? i : -1;
        return c;
    }
    Cell number_cell(const std::string &row) const {
        Cell c{.id = row, .name = number(row)->name, .note = "Default", .value = reads(row)};
        if (c.value.compare(0, 9, "Default, ") == 0) c.value = c.value.substr(9);
        else if (c.value == "Default") c.value = "Default", c.note = "Set by the game";
        else c.note = "Changed";
        return c;
    }
    void build() {
        shelves_.clear();
        layout();
        Menu &m = *menu_;
        if (view_ == View::Home) {
            const auto &career = snap_.career;
            const bool has_public = std::any_of(snap_.public_lobbies.begin(), snap_.public_lobbies.end(),
                                                [](const auto &l) { return l.joinable() && !l.password && !l.code.empty(); });
            const std::string quick_note = has_public ? "Join an open lobby"
                : (snap_.internet_invites && snap_.lobby_list != game_frontend::Snapshot::LobbyList::Unavailable)
                    ? "Host a public lobby"
                    : "Start a solo race";
            add("", {{.id = "quick_play", .name = "Quick Play", .note = quick_note, .picture = "menu:multi", .card = 7},
                     {.id = "home_card:0", .name = career_saves::current().fresh ? "Start Career" : "Continue Career", .note = career.loaded ? "Rank " + std::to_string(career_saves::rank()) : "Town, Eves, garage", .picture = "menu:Home", .card = 0},
                     {.id = "home_card:5", .name = "Dares and Feats", .note = std::to_string(dares::won_count()) + " of 26 dares won", .picture = dare_picture(), .card = 5},
                     {.id = "home_card:2", .name = "Quick Race", .note = "1 to 4 players", .picture = "menu:Eagan", .card = 2},
                     {.id = "home_card:1", .name = "Multiplayer", .note = "Join or host online", .picture = "menu:multi", .card = 1},
                     {.id = "home_card:4", .name = "Settings", .note = "Picture, sound", .picture = "menu:settings", .card = 4},
                     {.id = "quit_game", .name = "Quit to desktop", .note = "Close the game", .picture = "menu:Gilroy", .card = 6}});
        } else if (view_ == View::Race) {
            const int n = m.rules_changed();
            Cell ai = number_cell("play_ai");
            const int bots = m.race_numbers().ai;
            ai.note = bots < 0 ? "Up to 128 cars" : std::to_string(std::min(bots, room()) + humans()) + " cars in all";
            if (bots >= 0) { ai.value = bots ? std::to_string(std::min(bots, room())) : "None"; ai.meter = float(std::min(bots, room())) / float(room()); }
            // Only what this race has: its own numbers, and custom rules where the game runs them.
            std::vector<Cell> race{{.id = "track", .name = "Track", .note = m.offline_custom_map().empty() ? "Original track" : "Your own map", .picture = track_picture(m.offline_track()), .value = track_name()},
                                   {.id = "mode", .name = "Mode", .note = m.offline_preset() ? "Party mode" : "Original mode", .picture = mode_picture(), .value = mode_name()}};
            if (eve()) { race[1].note = "Or build a custom Eve"; race[1].value = "Random events"; }
            else for (const auto &g : goals_) race.push_back(number_cell(g));
            race.push_back(ai);
            if (bots) race.push_back({.id = "drivers", .name = "Drivers", .note = m.race_numbers().rules.hunt ? "Hunt the leader" : "Skill level", .value = match_rules::kDifficulty[std::clamp(m.cfg().ai_difficulty, 1, 5) - 1]});
            if ((bots || hunted_) && !eve()) race.push_back(field_cell());
            if (m.custom_rules_apply() && !eve()) race.push_back({.id = "rules", .name = "Custom rules", .note = "Weapons, physics", .value = n ? std::to_string(n) + " changed" : "Standard"});
            std::vector<Cell> who{{.id = "players", .name = "Players", .note = "Up to 4 players", .value = split() ? plural(humans(), "player", "players") : "1 player"}};
            for (int i = 0; i < humans(); ++i) who.push_back(car_cell(i));
            if (!split()) {
                const int paints = std::max(1, m.paint_count(0));
                who.push_back({.id = "paint", .name = "Paint", .note = "On your " + car_name(seat(0).car_model), .value = paint_name(seat(0).vehicle_num, seat(0).paint, m.paint_count(0)), .meter = float(seat(0).paint + 1) / float(paints)});
                who.push_back({.id = "garage", .name = "Garage", .note = "Upgrades, paint", .picture = "menu:garage", .value = "Open garage"});
            }
            if (eve_fits()) who.push_back({.id = "events", .name = "Length", .note = eve() ? "Most points wins" : "One race or an Eve", .value = eve() ? "Eve of " + std::to_string(m.cfg().quick_events) : "One race", .meter = float(m.cfg().quick_events / 2) / 3});
            for (size_t k = 0; k < race.size(); ++k) race[k].number = int(k) + 1;
            if (roomy_) { add("Race setup", race); add("Players and cars", who); return; }
            cols_ = std::max({cols_, int(race.size()), int(who.size())});
            col_w_ = (W_ - 192 - 24 * float(cols_ - 1)) / float(cols_);
            for (int k = 0, room_left = cols_ - int(race.size()); k < room_left; ++k) ++race[size_t(k % 2)].span;  // track, then mode, take the free room
            add("Race setup", race);
            const int spare = cols_ - int(who.size());  // the row always fills the page
            if (!split()) who[1].span += spare;
            else if (spare >= humans()) for (int i = 1; i <= humans(); ++i) who[size_t(i)].span += spare / humans();
            else who[0].span += spare;
            add("Players and cars", who);
        } else if (view_ == View::Pick) {
            items_ = m.browser_items();
            std::vector<Cell> cells;
            for (size_t i = 0; i < items_.size(); ++i) {
                const auto &it = items_[i];
                const std::string key = it.id.substr(it.id.find(':') + 1);
                Cell c{.id = it.id, .item = int(i)};
                if (it.is_save_new) { c.name = "Save these rules"; c.note = "Makes a new mode"; c.value = "+"; }
                else if (it.is_car) {
                    c.name = car_name(key);
                    const size_t dot = it.subtitle.rfind("  ");
                    c.note = !it.series.empty() ? it.series + ", " + (dot == std::string::npos ? "" : rule_value(it.subtitle.substr(dot + 2))) : class_name(it.is_trailer ? "TRAILERS" : it.is_modded ? "MODDED" : it.badge) + ", " + (dot == std::string::npos ? "" : rule_value(it.subtitle.substr(dot + 2)));
                    if (it.series.empty()) for (char &ch : c.note) if (&ch != c.note.data()) ch = char(tolower((unsigned char)ch));
                    c.car = it.car_num;
                    c.model = key;
                    c.now = has_car(key, it.car_num, it.is_career);
                    if (it.is_career) c.note = "Career car";
                } else if (sub_ == Sub::MapBrowser) {
                    c.name = it.is_custom_map ? it.title : key;
                    c.note = it.is_custom_map ? "Your own map" : it.badge == "MOD" ? "From the Workshop" : "Original track";
                    c.picture = track_picture(it.track_art);
                    c.now = it.is_custom_map ? key == m.offline_custom_map() : m.offline_custom_map().empty() && key == m.offline_track();
                } else {
                    const bool party = it.preset_id > 0 && !it.is_custom_mode;
                    c.name = party ? kParty[it.preset_id].name : it.is_custom_mode ? it.title : key;
                    if (it.is_custom_mode && c.name.compare(0, 8, "MY MODE ") == 0) c.name = "My mode " + c.name.substr(8);
                    c.note = party ? "Party" : it.is_custom_mode ? "My modes" : special_events::restored(key) ? "Lost Event" : "Original";
                    c.picture = it.is_custom_mode ? track_picture(it.track_art) : party ? event_pictures::party(it.preset_id) : event_picture(key, it.track_art);
                    c.now = party ? it.preset_id == m.offline_preset() : it.is_custom_mode ? m.offline_preset() == mutator::PRESET_CUSTOM_JSON && m.mutator_draft().id == key : !m.offline_preset() && key == m.offline_event();
                }
                cells.push_back(std::move(c));
            }
            add("", cells);
        } else if (view_ == View::Rules) {
            lines_.clear();
            const bool rolled = m.mutator_draft().preset_id == mutator::PRESET_FIESTA_ROULETTE;  // it sets these itself, every few seconds
            for (int part = 0; part < 4; ++part) {  // every rule at once, one block for each kind
                for (const auto &r : m.rules(part))
                    for (const auto &w : kRules) if (r.id == w.id && !(rolled && w.rolled)) {
                        Line l{.id = r.id, .name = w.name, .about = w.about, .value = rule_value(r.value), .action = r.action, .part = part};
                        if (r.id == "play_ai") l.value = reads("play_ai");
                        if (l.value == "On" || l.value == "Off") l.toggle = true;
                        if (w.high > w.low && !l.toggle) l.meter = std::clamp((float(std::atof(l.value.c_str())) - w.low) / (w.high - w.low), 0.0f, 1.0f);
                        if (r.id == "play_ai") l.meter = m.race_numbers().ai < 0 ? 0 : float(std::min(m.race_numbers().ai, room())) / float(room());
                        if (l.action) l.value.clear();
                        lines_.push_back(std::move(l));
                    }
            }
            if (const int n = m.rules_changed()) lines_.push_back({.id = "undo", .name = "Undo my changes", .about = "Puts " + plural(n, "rule", "rules") + " back the way the mode has " + (n == 1 ? "it." : "them."), .value = "", .action = true, .part = 3});
            line_ = std::clamp(line_, 0, std::max(0, int(lines_.size()) - 1));
        }
    }

    Words words() {
        Words w;
        Menu &m = *menu_;
        if (view_ == View::Join) { w.picture = track_picture(m.offline_track()); return w; }
        if (view_ == View::Rules) {
            w.picture = track_picture(m.offline_track());
            if (line_ < int(lines_.size())) { const auto &l = lines_[size_t(line_)]; w.title = l.name + (l.value.empty() ? "" : ": " + l.value); w.about = lines_[size_t(line_)].about; }
            return w;
        }
        const Cell *c = current();
        if (!c) { w.title = "Nothing here yet"; w.about = sub_ == Sub::ModeBrowser ? "Change some rules, then save them as your own mode." : "Open the Workshop to add some."; w.picture = "menu:garage"; return w; }
        w.title = c->name;
        w.picture = c->picture;
        if (view_ == View::Home) {
            static constexpr const char *kAbout[] = {"Drive around town, race in Eves and upgrade your cars.", "Join a lobby, or host your own and invite friends.", "Any track, any car, any rules. Up to 128 cars.",
                                                     "Build a track, draw the racing line and drive it straight away.", "Picture, sound and controls, all in one place.", "Win dares on five circuits and complete eight feats to unlock prizes.",
                                                     "Close Eve of Destruction and return to the desktop.",
                                                     "Join an open lobby, host one if none are open, or start a solo race offline."};
            static constexpr const char *kVerb[] = {"Continue", "Go online", "Set up a race", "Open the editor", "Open settings", "Choose a dare", "Quit", "Play"};
            static_assert(std::size(kAbout) == std::size(kVerb));
            const size_t card_idx = (c->card >= 0 && static_cast<size_t>(c->card) < std::size(kAbout)) ? static_cast<size_t>(c->card) : 0u;
            w.about = kAbout[card_idx];
            w.button = card_idx == 0 && career_saves::current().fresh ? "Start" : kVerb[card_idx];
            if (const auto *next = card_idx == 5 ? dares::next() : nullptr) w.meta = std::string("Next: ") + next->name + ", " + next->track;
            return w;
        }
        if (view_ == View::Pick) {
            const auto &it = items_[size_t(c->item)];
            w.kind = c->note + ",  " + std::to_string(c->item + 1) + " of " + std::to_string(items_.size());
            if (c->now) { w.meta = "Selected"; w.meta_col = kGood; }
            if (it.is_save_new) { w.kind = "Your own mode"; w.about = "Saves your current rules as a mode."; w.button = "Save"; w.picture = track_picture(m.offline_track()); }
            else if (it.is_car) {
                w.about = !it.series.empty() ? series_about(it.series) : class_about(it.is_trailer ? "TRAILERS" : it.is_modded ? "MODDED" : it.badge);
                w.button = "Choose";
                w.car = c->car;
                w.model = c->model;
                w.seat = m.car_browser_seat();
            } else if (sub_ == Sub::MapBrowser) { const char *a = about_of(kTracks, c->name); w.about = a ? a : it.is_custom_map ? "Your own track." : "Added from the Workshop."; w.button = "Choose"; }
            else { const char *a = it.preset_id > 0 && !it.is_custom_mode ? kParty[it.preset_id].about : about_of(kModes, c->name); if (const auto *cut = a ? nullptr : special_events::restored(c->name)) a = cut->about; w.about = a ? a : it.is_custom_mode ? "Your own rules." : it.subtitle; w.button = "Choose"; }
            return w;
        }
        w.kind = split() ? "Split-screen, " + std::to_string(humans()) + " players" : "Quick Race";
        w.title = track_name();
        w.about = summary();
        if (eve()) { w.kind = "An Eve of Destruction"; w.about = std::to_string(m.cfg().quick_events) + " events in a row. Most points at the end wins."; }
        if (!split()) w.meta = "You drive the " + car_name(seat(0).car_model) + ", " + (added_car::label(seat(0).vehicle_num).empty() ? "paint " + std::to_string(seat(0).paint + 1) : added_car::label(seat(0).vehicle_num));
        w.button = eve() ? "Start Eve" : "Start race";
        w.key = Key::Start;
        w.other = verb(*c);
        w.picture = track_picture(m.offline_track());
        if (c->car || c->id == "paint" || c->id == "garage") { const int s = std::max(0, c->seat); w.car = seat(s).vehicle_num; w.model = seat(s).car_model; w.seat = s; }
        return w;
    }
    static std::string verb(const Cell &c) {
        return c.id == "track" ? "Change track" : c.id == "mode" ? "Change mode" : c.car || c.id.ends_with("_car") ? "Change car" : c.id == "paint" ? "Next paint" : c.id == "garage" ? "Open garage" : c.id == "rules" ? "Change rules" : c.id == "players" ? "Change players" : "Change";
    }
    static bool steps(const Cell &c) { return c.id == "events" || c.id == "paint" || c.id == "drivers" || number(c.id); }

    // ---- actions ---------------------------------------------------------------------------------
    void start() {
        if (split() && menu_->seat_devices().size() < 2) { menu_->press("seat_setup", *fx_); return; }
        press_t_ = now_;
        sound_ = Sound::Select;
        if (eve()) {
            auto offered = menu_->events_on(menu_->offline_track());
            quick_eve::begin(menu_->offline_track(), quick_eve::mix(std::move(offered), menu_->cfg().quick_events));
            return;
        }
        start_race(upper(track_name()), track_picture(menu_->offline_track()), summary(), mode_name());
    }
    // An Eve: 3, 5 or 7 events on this track. A map of the player's own has no events of its own to pick from.
    bool eve_fits() const { return menu_->offline_custom_map().empty() && menu_->events_on(menu_->offline_track()).size() > 1; }
    bool eve() const { return menu_->cfg().quick_events > 1 && eve_fits(); }
    void set_events(int n) { menu_->cfg().quick_events = n; menu_->mark_dirty(); fx_->save = true; }
    void events_dialog() {
        Dialog d{.title = "HOW LONG", .text = "One race, or a whole Eve: several events in a row on this track, with points for every place.", .focus = std::clamp(menu_->cfg().quick_events / 2, 0, 3)};
        for (const int n : {1, 3, 5, 7}) d.options.push_back({n == 1 ? "One race" : "An Eve of " + std::to_string(n), "", [this, n] { set_events(n); }});
        d.options.push_back({"Build a custom Eve", "", [] { quick_eve::build(); }});
        open(std::move(d));
    }
    void step(const Cell &c, int dir) {
        step_dir_ = dir;
        sound_ = Sound::Move;
        if (c.id == "events") { set_events((menu_->cfg().quick_events / 2 + dir + 4) % 4 * 2 + 1); return; }
        if (c.id == "drivers") { set_drivers((menu_->cfg().ai_difficulty - 1 + dir + 5) % 5 + 1); return; }
        menu_->step(c.id == "paint" ? "seat0_paint" : c.id, dir, *fx_);
        sound_ = Sound::Move;
    }
    void set_drivers(int level) { menu_->cfg().ai_difficulty = level; menu_->mark_dirty(); fx_->save = true; }
    static const char *drivers_about(int level) {
        return level == 1 ? "Slow and careful" : level == 2 ? "Default" : level == 3 ? "Fast, few mistakes" : level == 4 ? "Very fast, hard to pass" : "The best";
    }
    void drivers_dialog() {
        Dialog d{.title = "DRIVERS", .text = "How good the computer drivers are. Saved for all Quick Races.", .focus = std::clamp(menu_->cfg().ai_difficulty, 1, 5) - 1};
        for (int i = 1; i <= 5; ++i) d.options.push_back({match_rules::kDifficulty[i - 1], drivers_about(i), [this, i] { set_drivers(i); }});
        const bool hunt = menu_->race_numbers().rules.hunt;
        d.options.push_back({"Hunt the leader", hunt ? "On, for this race" : "Off", [this, hunt] {
            auto n = menu_->race_numbers();
            n.rules.hunt = !hunt;
            menu_->set_race_numbers(n);
            drivers_dialog();
            dialog_.focus = 5;
            dialog_t_ = now_ - 1;
        }});
        open(std::move(d));
    }
    // Which side people play, and what the computer drivers drive.
    std::string field_car(int number, const char *usual) const {
        for (const auto &c : snap_.car_catalog) if (number && int(c.vehicle_num) == number) return car_name(c.model);
        return usual;
    }
    static std::string side_text(int role, const std::string &hunted) {
        return role == field_plan::kHunters ? "Against the " + hunted : "The " + hunted;
    }
    Cell field_cell() const {
        const auto r = menu_->race_numbers().rules;
        Cell c{.id = "field", .name = hunted_ ? "Sides and cars" : "Their cars", .note = "Set by the game", .value = "Mixed"};
        if (r.other_car) { c.value = field_car(r.other_car, "Mixed"); c.note = "For all computer drivers"; }
        if (hunted_) { c.value = side_text(r.role, hunted_); c.note = r.other_car ? "Against: " + field_car(r.other_car, "Mixed") : "You drive"; }
        return c;
    }
    void field_dialog(int focus = 0) {
        const auto r = menu_->race_numbers().rules;
        Dialog d{.title = hunted_ ? "SIDES AND CARS" : "THEIR CARS", .text = hunted_ ? "Pick your side and what everybody drives." : "What the computer drivers drive.", .focus = focus};
        const auto again = [this](int at) { field_dialog(at); dialog_t_ = now_ - 1; };
        if (hunted_) {
            d.options.push_back({split() ? "You all play" : "You play", side_text(r.role, hunted_), [this, again] {
                auto n = menu_->race_numbers();
                n.rules.role = n.rules.role == field_plan::kHunters ? field_plan::kUsual : field_plan::kHunters;
                menu_->set_race_numbers(n);
                again(0);
            }});
            d.options.push_back({"The " + std::string(hunted_), field_car(r.hunted_car, "Usual car"), [this] { menu_->pick_field_car("hunted_car"); }});
        }
        d.options.push_back({hunted_ ? "The others" : "Pick a car", field_car(r.other_car, "Mixed"), [this] { menu_->pick_field_car("other_car"); }});
        if (r.role || r.hunted_car || r.other_car) d.options.push_back({"Default", "", [this] {
            auto n = menu_->race_numbers();
            n.rules.role = n.rules.hunted_car = n.rules.other_car = 0;
            menu_->set_race_numbers(n);
        }});
        d.options.push_back({"Close", "", {}});
        open(std::move(d));
    }
    void number_dialog(const std::string &row) {
        const Number &n = *number(row);
        const auto was = menu_->race_numbers();
        const auto set = [this, row](int v) { auto now = menu_->race_numbers(); field(now, row) = row == "play_ai" ? std::min(v, room()) : v; menu_->set_race_numbers(now); };
        Dialog d{.title = upper(n.name), .text = n.about, .options = {{"Done", "Left and right to change", {}}}};
        for (const int v : n.quick) d.options.push_back({quick_text(row, v), "", [set, v] { set(v); }});
        d.options.push_back({"Default", "", [set, row] { set(row == "play_ai" || row == "play_laps" ? -1 : 0); }});
        d.number = [this, row] { return reads(row); };
        d.step = [this, row](int dir) { menu_->step(row, dir, *fx_); };
        d.undo = [this, was] { menu_->set_race_numbers(was); };
        d.back = "Undo";
        open(std::move(d));
    }
    void car_dialog(int i, int focus = 0) {
        const std::string id = "seat" + std::to_string(i);
        const auto &s = seat(i);
        Dialog d{.title = (split() ? "PLAYER " + std::to_string(i + 1) + ": " : "") + upper(car_name(s.car_model)), .text = "Pick the car, its paint, or take it to the garage.", .focus = focus};
        d.options = {{"Change car", "", [this, id] { menu_->press(id + "_car", *fx_); }},
                     {"Paint", paint_name(s.vehicle_num, s.paint, menu_->paint_count(i)) + ", press for the next", [this, id, i] { menu_->step(id + "_paint", 1, *fx_); car_dialog(i, 1); dialog_t_ = now_ - 1; }},
                     {"Garage", "Upgrades and Paint Shop", [this, id] { garage(id); }},
                     {"Close", "", {}}};
        open(std::move(d));
    }
    void garage(const std::string &seat_id) {
        menu_->press(seat_id + "_garage", *fx_);
        if (fx_->sound == Sound::Error) { sound_ = Sound::Error; say("Cars are still loading. Try again soon"); }
    }
    std::string m_name(int i) const { return menu_->player_name(i); }
    void players_dialog() {
        Dialog d{.title = "WHO IS PLAYING?", .text = "Friends can join on this screen, each with their own controller.", .focus = split() ? 1 : 0};
        d.options = {{"1 player", "", [this] { menu_->set_session_kind(SessionKind::Solo); }}, {"Split-screen", "2 to 4 players", [this] { menu_->press("seat_setup", *fx_); }}};
        if (split()) d.options.push_back({"Names", m_name(0) + ", " + m_name(1) + (humans() > 2 ? "..." : ""), [this] { menu_->open_names(); }});
        d.options.push_back({"Close", "", {}});
        open(std::move(d));
    }
    void grid_dialog() {
        std::string who = "You drive the " + car_name(seat(0).car_model) + ".";
        if (split()) { who.clear(); for (int i = 0; i < humans(); ++i) who += (i ? ", " : "") + m_name(i) + " " + car_name(seat(i).car_model); who += "."; }
        const int ai = std::min(menu_->race_numbers().ai, room());
        open({.title = "THE GRID", .text = who + (ai < 0 ? " The usual drivers for this track and mode join in." : " " + (ai ? plural(ai, "computer driver", "computer drivers") : std::string("No computer drivers")) + ". " + std::to_string(ai + humans()) + " of " + std::to_string(battle_layout::kMaxCars) + " places filled."),
              .options = {{"Change opponents", "", [this] { number_dialog("play_ai"); }}, {"Close", "", {}}}, .focus = 1});
    }
    void ask_quit() {
        open({.title = "Quit to desktop?", .text = menu_->in_online_game() ? "You leave the lobby." : "", .options = {{"Cancel", "", {}}, {"Quit", "", [this] { menu_->quit_game(); }, true}}, .back = "Cancel"});
    }
    void press(const Cell &c) {
        sound_ = Sound::Select;
        press_t_ = now_;
        Menu &m = *menu_;
        if (view_ == View::Home && c.id == "quick_play") {
            crash_flight_record(FlightEventKind::ScreenId, 7, "quick_play");
            const game_frontend::PublicLobby *best = nullptr;
            for (const auto &l : snap_.public_lobbies) {
                if (!l.joinable() || l.password || l.code.empty()) continue;
                if (!best || l.players > best->players || (l.players == best->players && l.ping_ms < best->ping_ms))
                    best = &l;
            }
            if (best) {
                game_frontend::Command cmd;
                cmd.kind = game_frontend::Command::Kind::JoinCode;
                cmd.text = best->code;
                m.submit_join(std::move(cmd));
                m.activate_home_card(1, *fx_);
            } else if (snap_.internet_invites && snap_.lobby_list != game_frontend::Snapshot::LobbyList::Unavailable) {
                game_frontend::Command cmd;
                cmd.kind = game_frontend::Command::Kind::Host;
                m.submit_join(std::move(cmd));
                m.activate_home_card(1, *fx_);
            } else {
                m.set_session_kind(SessionKind::Solo);
                m.press("start_offline", *fx_);
            }
            return;
        }
        if (view_ == View::Home && c.id == "quit_game") { ask_quit(); return; }
        if (view_ == View::Home) { crash_flight_record(FlightEventKind::ScreenId, static_cast<uint32_t>(c.card), c.id.c_str()); m.activate_home_card(c.card, *fx_); return; }
        if (view_ == View::Pick) {
            const bool cars = sub_ == Sub::CarBrowser, tracks = sub_ == Sub::MapBrowser, save = items_[size_t(c.item)].is_save_new;
            const std::string track = track_name(), mode = mode_name();
            const int driver = m.car_browser_seat();
            const bool field_car = !m.car_browser_for().empty();
            m.activate_browser_item(c.item, *fx_);
            if (!save && !field_car) {  // on to the next step
                auto &next = pos_[int(View::Race) * 100 + split()];
                if (cars) next = {1, split() ? std::min(driver + 2, humans()) : 2};
                else next = {0, tracks ? 1 : 2};
            }
            if (!cars && !save) {
                if (tracks && mode_name() != mode) say(track_name() + " does not have " + mode + ", so this is a " + mode_name());
                if (!tracks && track_name() != track) say("Moved to " + track_name() + ", which has " + mode_name());
            }
            return;
        }
        if (c.id == "track") m.press("open_map_browser", *fx_);
        else if (c.id == "mode") { if (eve()) quick_eve::build(); else m.press("open_mode_browser", *fx_); }
        else if (c.id == "events") events_dialog();
        else if (c.id == "paint") step(c, 1);
        else if (c.id == "garage") garage("seat0");
        else if (c.id == "players") players_dialog();
        else if (c.id == "rules") m.press("open_rules_drawer", *fx_);
        else if (c.id == "drivers") drivers_dialog();
        else if (c.id == "field") field_dialog();
        else if (number(c.id)) number_dialog(c.id);
        else m.press(c.id, *fx_);  // a player's car
    }

    // ---- input -----------------------------------------------------------------------------------
    std::vector<int> parts() const {  // the kinds of rule this mode has
        std::vector<int> out;
        for (const auto &l : lines_) if (out.empty() || out.back() != l.part) out.push_back(l.part);
        return out;
    }
    std::vector<std::string> tab_names() const {
        if (view_ == View::Rules) { std::vector<std::string> out; for (const int p : parts()) out.push_back(kSections[p]); return out; }
        if (view_ != View::Pick) return {std::begin(kTop), std::end(kTop)};
        if (sub_ == Sub::MapBrowser) return {"All", "Original", "Workshop"};
        if (sub_ == Sub::ModeBrowser) return {"All", "Original", "Party", "My modes"};
        return {"All", "Compact", "Midsize", "Muscle", "Special", "Trailers", "Workshop", "Career"};
    }
    void tab_input(int to) {
        const int n = std::max(1, int(tab_names().size()));
        to = (to + n) % n;
        sound_ = Sound::Tab;
        if (view_ == View::Pick) menu_->set_browser_category(to);
        else if (view_ == View::Rules) { for (int i = int(lines_.size()) - 1; i >= 0; --i) if (lines_[size_t(i)].part == parts()[size_t(to)]) line_ = i; }
        else menu_->select_home_nav(to);
    }
    int rules_tab() const {
        const auto all = parts();
        return line_ < int(lines_.size()) ? int(std::find(all.begin(), all.end(), lines_[size_t(line_)].part) - all.begin()) : 0;
    }
    int tab_now() const { return view_ == View::Pick ? menu_->browser_category() : view_ == View::Rules ? rules_tab() : menu_->nav_index(); }
    bool tab_keys(const Input &in) {
        if (const Area *a = hit(in, AreaTab); a && in.click) { if (a->a != tab_now()) tab_input(a->a); return true; }
        const bool chooser = view_ == View::Pick || view_ == View::Rules;
        if (in.prev_tab || in.next_tab) {
            if (chooser) tab_input(tab_now() + (in.next_tab ? 1 : -1));
            else { menu_->step_nav(in.next_tab ? 1 : -1); sound_ = Sound::Tab; }
            return true;
        }
        if (chooser && in.section && view_ == View::Pick) { tab_input(tab_now() + in.section); return true; }
        return false;
    }
    void shelf_input(const Input &in) {
        if (tab_keys(in)) return;
        if (view_ == View::Home && in.click) {
            if (hit(in, AreaUpdaterUpdate)) {
                sound_ = Sound::Select;
                eod::updater::global_service().start_stage_download_async();
                return;
            }
            if (hit(in, AreaUpdaterLater)) {
                sound_ = Sound::Back;
                eod::updater::global_service().defer_update_banner();
                return;
            }
            if (hit(in, AreaMotdCta) && active_motd_.has_value()) {
                sound_ = Sound::Select;
                std::string join_uri;
                bool started_updater = false;
                if (eod::updater::global_service().trigger_motd_cta(*active_motd_, 0, join_uri, started_updater)) {
                    if (!join_uri.empty()) join_link::receive(join_uri);
                }
                return;
            }
            if (hit(in, AreaMotdDismiss) && !active_motd_id_.empty()) {
                sound_ = Sound::Back;
                eod::updater::global_service().dismiss_motd(active_motd_id_);
                active_motd_id_.clear();
                active_motd_.reset();
                return;
            }
        }
        if (view_ == View::Home && in.details) {
            const auto usnap = eod::updater::global_service().poll_snapshot(
                menu_->over_race(), eod::updater::global_service().paint_shop_blocked());
            if (usnap.show_update_banner && usnap.state == eod::updater::UpdateState::UpdateAvailable) {
                sound_ = Sound::Select;
                Dialog d{.title = "UPDATE " + usnap.available_version,
                         .text = "Download the update in the background, or defer until later.",
                         .focus = 0};
                d.options.push_back({"Update", "Download now", [] {
                    eod::updater::global_service().start_stage_download_async();
                }});
                d.options.push_back({"Later", "Remind me next time", [] {
                    eod::updater::global_service().defer_update_banner();
                }});
                if (usnap.show_motd && usnap.active_motd.has_value()) {
                    const std::string mid = usnap.active_motd->id;
                    d.options.push_back({"Dismiss notice", usnap.active_motd->title, [this, mid] {
                        eod::updater::global_service().dismiss_motd(mid);
                        active_motd_id_.clear();
                    }});
                }
                open(std::move(d));
                return;
            }
            if (usnap.show_motd && usnap.active_motd.has_value()) {
                sound_ = Sound::Back;
                eod::updater::global_service().dismiss_motd(usnap.active_motd->id);
                active_motd_id_.clear();
                return;
            }
        }
        auto &p = place();
        bool accept = in.accept;
        const bool race = view_ == View::Race;
        if (const Area *a = hit(in, AreaTile)) {  // pointing picks, one click presses
            const std::array<int, 2> there{a->a, a->b};
            const bool still = view_ != View::Pick && !roomy_;  // nothing scrolls away under the pointer
            if (in.mouse_moved && (still || a->a == p[0]) && there != p) { p = there; sound_ = Sound::Move; }
            if (in.click) {
                p = there;
                if (const Area *arrow = hit(in, AreaLess); arrow && current()) { step(Cell(*current()), arrow->a); return; }
                accept = true;
            }
        }
        if (in.click && hit(in, AreaMore)) accept = true;
        const bool go = in.click && hit(in, AreaButton);
        if ((race && (in.close || in.key == 'S')) || (race && go)) { start(); return; }
        accept |= go;
        const Cell *c = current();
        if (in.back || in.close) {
            sound_ = Sound::Back;
            if (view_ == View::Home && in.back && !menu_->over_race()) ask_quit();  // with a race behind the menu, Back goes on driving
            else if (view_ == View::Home) { menu_->leave_home(*fx_); sound_ = fx_->sound; }
            else if (view_ == View::Pick) menu_->set_sub_screen(Sub::None);
            else menu_->select_home_nav(0);
            return;
        }
        if (c && accept) { press(Cell(*c)); return; }
        if (c && race && in.section && steps(*c)) { step(Cell(*c), in.section); return; }
        if (c && race && in.details) {
            if (c->id.ends_with("_car")) { sound_ = Sound::Select; car_dialog(std::max(0, c->seat)); }
            else if (c->id == "play_ai") { sound_ = Sound::Select; grid_dialog(); }
            return;
        }
        const int dy = in.dy ? in.dy : in.wheel > 0 ? -1 : in.wheel < 0 ? 1 : 0;
        if ((!in.dx && !dy) || shelves_.empty()) return;
        std::array<int, 2> to = p;
        if (in.dx) to[1] += in.dx;
        else {
            to[0] += dy;
            if (race && c && to[0] >= 0 && to[0] < int(shelves_.size())) {
                int left = 0, column = 0, pick = 0;
                for (int k = 0; k < p[1]; ++k) left += shelves_[size_t(p[0])].cells[size_t(k)].span;
                const auto &row = shelves_[size_t(to[0])].cells;
                for (int k = 0; k < int(row.size()); ++k) { if (column <= left) pick = k; column += row[size_t(k)].span; }
                to[1] = pick;
            }
        }
        if (to[0] < 0 || to[0] >= int(shelves_.size()) || to[1] < 0 || (in.dx && to[1] >= int(shelves_[size_t(to[0])].cells.size()))) { if (!in.wheel) bump(in.dx, in.dx ? 0 : dy); return; }
        to[1] = std::min(to[1], int(shelves_[size_t(to[0])].cells.size()) - 1);
        p = to;
        sound_ = Sound::Move;
    }
    void rules_input(const Input &in) {
        if (tab_keys(in)) return;
        int turn = in.dx ? in.dx : in.section;
        bool accept = in.accept;
        if (const Area *a = hit(in, AreaRow)) {
            if ((in.mouse_moved || in.click) && a->a != line_) { line_ = a->a; sound_ = Sound::Move; }
            if (in.click) { if (hit(in, AreaLess)) turn = -1; else if (hit(in, AreaMore)) turn = 1; else accept = true; }
        }
        if (in.back || in.close) { menu_->press("rules_back", *fx_); sound_ = Sound::Back; return; }
        const int n = int(lines_.size());
        if (!n) return;
        if (in.dy) { line_ = (line_ + (in.dy > 0 ? 1 : n - 1)) % n; sound_ = Sound::Move; return; }
        if (in.wheel) { line_ = std::clamp(line_ + (in.wheel > 0 ? -1 : 1), 0, n - 1); sound_ = Sound::Move; return; }
        const Line l = lines_[size_t(line_)];
        if (l.action) { if (accept) { sound_ = Sound::Select; if (l.id == "undo") { menu_->reset_rules(); say(mode_name() + " rules reset"); } else menu_->press(l.id, *fx_); } return; }
        if (accept) turn = 1;
        if (turn) { step_dir_ = turn; menu_->step(l.id, turn, *fx_); sound_ = Sound::Move; }
    }
    void join_input(const Input &in) {
        const Effects fx = menu_->update_seat_screen(in);
        sound_ = fx.sound;
        if (!menu_->toast().empty() && fx.sound == Sound::Error) say(menu_->toast());
    }
    // The fly-by film of the track on show, once it has been there long enough not to be passing by.
    uint32_t film() {
        const bool here = !car_shown_ && !racing_ && (view_ == View::Race || (view_ == View::Pick && sub_ == Sub::MapBrowser));
        const std::string track = here && next_.picture.compare(0, 5, "menu:") == 0 ? next_.picture.substr(5) : "";
        if (track != film_of_) { film_of_ = track; film_t_ = now_; track_film::set_folder(g_game_root + "/DATA/VIDEO"); }
        return track.empty() || now_ - film_t_ < 0.45f ? 0 : track_film::play(track, backdrop_shape());
    }

    // ---- drawing ---------------------------------------------------------------------------------
    void draw_header();
    void draw_words();
    void draw_shelves();
    void draw_tile(const Cell &c, float x, float y, float w, float focus, float a);
    void draw_setup(const Cell &c, float x, float y, float w, float focus, float a);
    float nudge(const std::string &id, const std::string &value);  // 0..1 since a value last changed
    void meter(const std::string &id, float x, float y, float w, float to, ImU32 col, float a);
    void draw_lines();
    void draw_seats();
    void draw_hints();

    std::string version_;
    Menu *menu_ = nullptr;
    Effects *fx_ = nullptr;
    game_frontend::Snapshot snap_;
    View view_ = View::Home;
    Sub sub_ = Sub::None;
    std::array<int, 4> last_{-1, -1, -1, -1};
    std::vector<std::string> goals_;  // the number rows this mode uses
    const char *hunted_ = nullptr;    // "bus", "hearse": the mode has two sides
    std::vector<Shelf> shelves_;
    std::vector<Menu::BrowserItem> items_;
    struct Line { std::string id, name, about, value; bool action = false; int part = 0; bool toggle = false; float meter = -1; };
    std::vector<Line> lines_;
    int line_ = 0, cols_ = 5;
    std::map<int, std::array<int, 2>> pos_;
    std::vector<Spot> spots_;
    std::string active_motd_id_;
    std::optional<eod::dev_notice::DevNotice> active_motd_;
    bool areas_ok_ = false;

    std::string film_of_, words_key_ = "?";
    float film_t_ = 0;
    Words shown_, next_;
    float words_t_ = 0, enter_t_ = 0;
    bool roomy_ = false;  // Quick Race with large text
    float tile_h_ = 274, pic_h_ = 183, col_w_ = 0, shelf_top_ = 556, row_gap_ = 26;
    std::array<float, 2> laid_{};
    crisp::Glide scroll_;
    std::map<std::string, crisp::Glide> focus_, meters_;
    std::map<std::string, std::pair<std::string, float>> values_;  // what each setting last read, and since when
    int step_dir_ = 1;
};

void Play::draw_header() {
    header_band(72, 48, W_ - 72, 118);
    const bool main = view_ == View::Home || view_ == View::Race, tight = narrow();
    std::string title = "EVE OF DESTRUCTION";
    if (view_ == View::Rules) title = upper(mode_name()) + " RULES";
    if (view_ == View::Join) title = "WHO IS PLAYING?";
    if (view_ == View::Pick) title = sub_ == Sub::MapBrowser ? "CHOOSE A TRACK" : sub_ == Sub::ModeBrowser ? "CHOOSE A MODE" : menu_->car_browser_for() == "hunted_car" ? "THE HUNTED CAR" : !menu_->car_browser_for().empty() ? "THE OTHER CARS" : split() ? "PLAYER " + std::to_string(menu_->car_browser_seat() + 1) + " CAR" : "CHOOSE A CAR";
    const Style &big = main && tight ? kTitleSmall : kTitle;
    const float w = put(big, 96, main && tight ? 66.0f : 62.0f, kText, title);
    if (view_ == View::Join) return;
    tabs(tab_names(), tab_now(), 96 + w + (tight ? 22 : 40), tight ? (main ? kTabSmall : kTabTight) : kTab, tight ? (main ? 12.0f : 17.0f) : 24.0f);
    if (main) downloads(158);
}

void Play::draw_words() {
    const Cell *c = view_ == View::Rules || view_ == View::Join ? nullptr : current();
    const std::string key = view_ == View::Rules ? std::to_string(rules_tab()) + "/" + std::to_string(line_) : c ? std::to_string(int(view_)) + c->id : "";
    if (key != words_key_) {
        words_t_ = words_key_ == "?" ? now_ - 1 : now_;
        if (words_key_ == "?") shown_ = next_;
        words_key_ = key;
    }
    // the words leave for 80 ms, so running along a shelf never flickers
    const float since = now_ - words_t_;
    if (since >= 0.08f) shown_ = next_;
    const Words &w = shown_;
    const float a = since < 0.08f ? 1 - since / 0.08f : std::min(1.0f, (since - 0.08f) / 0.16f);
    const bool rules = view_ == View::Rules;
    const float x = 96.0f + 14 * (since < 0.08f ? 1 - a : 1 - crisp::ease((since - 0.08f) / 0.2f)), max_w = rules ? W_ - 192 : W_ * 0.62f - 96;
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    const crisp::Shadow soft{1, 8, rgb(0, int(255 * a))};
    float y = rules ? 132 : 156;
    if (rules) {
        put(kDialog, x, y, ink(kText), crisp::ellipsis(kDialog, upper(w.title), max_w * u_), soft);
        put(kLead, x, y + tall(kDialog) + 4, ink(rgb(0xc6ccd6)), crisp::ellipsis(kLead, w.about, max_w * u_), soft);
        return;
    }
    const bool kind = !w.kind.empty() && !roomy_;  // large text: the page's name is in the row above already
    if (kind) put(kStrong, x, y, ink(kAccent), w.kind, soft);
    y += (kind ? tall(kStrong) : 0) + 16;
    const std::string title = upper(w.title);
    const Style &big = title.size() > 17 ? kHeroLong : kHero;
    { put(big, x, y, ink(kText), crisp::ellipsis(big, title, max_w * u_), {2, 14, rgb(0, int(204 * a))}); y += tall(big); }
    y += 12;
    for (const auto &l : crisp::wrap(kLead, w.about, std::min(max_w, 720 * text_) * u_, std::clamp(int((shelf_top_ - 30 - y - 58 - 34 * std::max(1.0f, text_) - (w.meta.empty() ? 0 : tall(kBody) + 12)) / tall(kLead)), 1, 3))) { put(kLead, x, y, ink(kText), l, soft); y += tall(kLead); }
    if (!w.meta.empty()) { y += 12; put(kBody, x, y, ink(w.meta_col), w.meta, soft); y += tall(kBody); }
    y += 22;
    if (w.button.empty()) return;
    float bw, bh;
    main_button(w.key, w.button, x, y, a, bw, bh);
    if (!w.other.empty()) {
        const float ox = x + bw + 26, gw = glyph(Key::A, ox, y + bh * 0.5f, a);
        const float end = ox + gw + 10 + put(kBody, ox + gw + 10, y + (bh - tall(kBody)) * 0.5f, ink(rgb(0xdfe4eb)), w.other, {1, 6, rgb(0, int(255 * a))});
        areas_.push_back({X(ox), Y(y), X(end), Y(y + bh), AreaMore, 0, 0});
    }
}

void Play::draw_tile(const Cell &c, float x, float y, float w, float focus, float a) {
    if (view_ == View::Race) { draw_setup(c, x, y, w, focus, a); return; }
    const float s = 1 + 0.03f * focus, cx = x + w * 0.5f, cy = y + tile_h_ * 0.5f;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const ImVec2 t0(sx(x), sy(y)), t1(sx(x + w), sy(y + tile_h_)), p1(t1.x, sy(y + pic_h_));
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    const float r = 4 * u_ * s;
    const int v = int(219 + 36 * focus);
    face(t0, t1, r, focus, a);
    std::string value = c.value;
    if (c.car || !c.model.empty()) {  // the game's own portrait, cropped to fill
        crisp::box(dl_, t0, p1, r, ink(rgb(0x2c323b)), ink(rgb(0x1d2128)), ImDrawFlags_RoundCornersTop);
        const auto pic = car_portrait({c.model, c.car, native_garage::design_slot(car_origin(), menu_->car_browser_seat())});
        if (pic.ok()) {
            const float want = (p1.x - t0.x) / (p1.y - t0.y), have = pic.aspect;
            const float fu = have > want ? want / have : 1, fv = have > want ? 1 : have / want, du = pic.u1 - pic.u0, dv = pic.v1 - pic.v0;
            dl_->AddImageRounded(ImTextureID(pic.tex), t0, p1, ImVec2(pic.u0 + du * (1 - fu) * 0.5f, pic.v0 + dv * (1 - fv) * 0.5f), ImVec2(pic.u1 - du * (1 - fu) * 0.5f, pic.v1 - dv * (1 - fv) * 0.5f),
                                 ink(IM_COL32(v, v, v, 255)), r, ImDrawFlags_RoundCornersTop);
        } else value = c.car ? c.name : "Please wait";
    } else if (!c.picture.empty()) {
        const uint32_t tex = crisp::picture(c.card >= 0 ? c.picture : crisp::small_picture(c.picture), int(w * u_ * 1.03f + 0.5f), int(pic_h_ * u_ * 1.03f + 0.5f));
        if (tex) quad_picture(tex, t0, p1, 1, ink(IM_COL32(v, v, v, 255)), r, ImDrawFlags_RoundCornersTop);
        else crisp::box(dl_, t0, p1, r, ink(rgb(0x2c323b)), ink(rgb(0x1d2128)), ImDrawFlags_RoundCornersTop);
    } else crisp::box(dl_, t0, p1, r, ink(rgb(0x1d2026)), ink(rgb(0x14171c)), ImDrawFlags_RoundCornersTop);
    if (!value.empty()) {
        const bool arrows = steps(c);
        const float space = w - (arrows ? 116 : 32), my = y + pic_h_ * 0.5f;
        const Style &st = wide(kValue, value) <= space ? kValue : kAll;
        const auto lines = crisp::wrap(st, value, space * u_, 2);
        float ly = my - tall(st) * float(lines.size()) * 0.5f + tall(st) * 0.06f;
        for (const auto &l : lines) { put(st, cx - wide(st, l) * 0.5f, ly, ink(kText), l); ly += tall(st); }
        if (arrows) for (const int side : {-1, 1}) {
            const ImVec2 m(sx(cx + float(side) * (w * 0.5f - 30)), sy(my));
            const float d = 11 * u_ * float(side);
            dl_->AddTriangleFilled(ImVec2(m.x - d * 0.7f, m.y - 13 * u_), ImVec2(m.x - d * 0.7f, m.y + 13 * u_), ImVec2(m.x + d, m.y), ink(crisp::mix(rgb(0x7f8996), kAccent, focus)));
            areas_.push_back({m.x - 34 * u_, t0.y, m.x + 34 * u_, p1.y, AreaLess, side, 0});
        }
    }
    const float tx = in_units(sx(x + 14) - ox_), ty = in_units(sy(y + pic_h_ + 11) - oy_), zoom = focus <= 0 || focus >= 1 ? 1 : focus > 0.5f ? s / 1.03f : s;
    const Style &name = focus > 0.5f ? kNameOn : kName, &note = focus > 0.5f ? kStateOn : kState;
    put(name, tx, ty, ink(this->ink(focus, crisp::mix(kText, kAccent, focus))), crisp::ellipsis(kName, c.name, (w - 28) * u_), {}, zoom);
    put(note, tx, ty + tall(name) * zoom, ink(this->ink(focus, rgb(0xb8bec6))), crisp::ellipsis(kState, c.note, (w - 28) * u_), {}, zoom);
    edge(t0, t1, r, focus, a);
    if (c.number) {
        const ImVec2 m(sx(x + 30), sy(y + 30));
        dl_->AddCircleFilled(m, 18 * u_, ink(crisp::mix(rgb(0x111316, 225), kAccent, focus)), 32);
        const std::string n = std::to_string(c.number);
        put(kTabSmall, in_units(m.x - ox_) - wide(kTabSmall, n) * 0.5f, in_units(m.y - oy_) - tall(kTabSmall) * 0.5f, ink(crisp::mix(kText, kSeatInk, focus)), n);
    }
    if (c.seat >= 0) {
        const std::string tag = "P" + std::to_string(c.seat + 1);
        const float bw = wide(kTabSmall, tag) + 28;
        dl_->AddRectFilled(ImVec2(sx(x + 12), sy(y + 12)), ImVec2(sx(x + 12 + bw), sy(y + 52)), ink(kSeatCol[c.seat]), 4 * u_);
        put(kTabSmall, x + 26 - (w * 0.5f) * (s - 1), y + 16 - tile_h_ * 0.5f * (s - 1), ink(kSeatInk), tag);
    }
    if (c.now) {
        const ImVec2 m(sx(x + w - 35), sy(y + 35));
        dl_->AddCircleFilled(m, 23 * u_, ink(rgb(0x18301e)), 40);
        dl_->AddCircle(m, 22 * u_, ink(kGood), 40, 2 * u_);
        const ImVec2 k[3] = {{m.x - 9 * u_, m.y + 0.5f * u_}, {m.x - 2.5f * u_, m.y + 7 * u_}, {m.x + 10 * u_, m.y - 7 * u_}};
        dl_->AddPolyline(k, 3, ink(kGood), 0, 4 * u_);
    }
}

float Play::nudge(const std::string &id, const std::string &value) {
    auto &v = values_[id];
    if (v.first != value) v = {value, v.first.empty() ? -1e6f : now_};
    return crisp::ease(std::clamp((now_ - v.second) / 0.18f, 0.0f, 1.0f));
}

void Play::meter(const std::string &id, float x, float y, float w, float to, ImU32 col, float a) {
    auto it = meters_.find(id);
    if (it == meters_.end()) { it = meters_.emplace(id, crisp::Glide{}).first; it->second.jump(to); }
    it->second.go(to, now_, 0.18f);
    const float v = std::clamp(it->second.at(now_), 0.0f, 1.0f);
    dl_->AddRectFilled(P(x, y), P(x + w, y + 6), crisp::alpha(rgb(0xffffff, 40), a), 3 * u_);
    if (v > 0.002f) dl_->AddRectFilled(P(x, y), P(x + std::max(6.0f, w * v), y + 6), crisp::alpha(col, a), 3 * u_);
}

// One step of setting up a race: what it is on top, what it is set to in large type, a word about it below.
void Play::draw_setup(const Cell &c, float x, float y, float w, float focus, float a) {
    const float s = 1 + 0.03f * focus, cx = x + w * 0.5f, cy = y + tile_h_ * 0.5f, r = 4 * u_ * s;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    const ImVec2 t0(sx(x), sy(y)), t1(sx(x + w), sy(y + tile_h_));
    const int v = int(205 + 50 * focus);
    bool art = false;  // none under words in high contrast
    face(t0, t1, r, focus, a);
    if (c.car && !contrast_) {
        if (const auto pic = car_portrait({c.model, c.car, native_garage::design_slot(car_origin(), menu_->car_browser_seat())}); pic.ok()) {
            const ImVec2 q0(std::max(t0.x, t1.x - (t1.y - t0.y) * 1.72f), t0.y);
            const float want = (t1.x - q0.x) / (t1.y - q0.y), have = pic.aspect, fu = have > want ? want / have : 1, fv = have > want ? 1 : have / want, du = pic.u1 - pic.u0, dv = pic.v1 - pic.v0;
            dl_->AddImageRounded(ImTextureID(pic.tex), q0, t1, ImVec2(pic.u0 + du * (1 - fu) * 0.5f, pic.v0 + dv * (1 - fv) * 0.5f), ImVec2(pic.u1 - du * (1 - fu) * 0.5f, pic.v1 - dv * (1 - fv) * 0.5f), ink(IM_COL32(v, v, v, 255)), r);
            art = true;
        }
    } else if (!c.picture.empty() && !contrast_) {
        if (const uint32_t tex = crisp::picture(c.card >= 0 ? c.picture : crisp::small_picture(c.picture), int(w * u_ * 1.03f + 0.5f), int(tile_h_ * u_ * 1.03f + 0.5f))) { quad_picture(tex, t0, t1, 1, ink(IM_COL32(v, v, v, 255)), r, ImDrawFlags_RoundCornersAll); art = true; }
    }
    if (art && c.car && c.span > 1) art = false;  // the words have their own room
    if (art) {  // words stay readable over any picture
        const ImU32 deep = crisp::mix(rgb(0x111316, 232), rgb(0x27251b, 238), focus);
        crisp::box(dl_, ImVec2(t0.x, sy(y + tile_h_ * 0.30f)), t1, r, ink(crisp::alpha(deep, 0)), ink(deep), ImDrawFlags_RoundCornersBottom);
        crisp::box(dl_, t0, ImVec2(t1.x, sy(y + tile_h_ * 0.42f)), r, ink(rgb(0x111316, 190)), ink(rgb(0x111316, 0)), ImDrawFlags_RoundCornersTop);
    }
    const crisp::Shadow soft = contrast_ ? crisp::Shadow{} : crisp::Shadow{1, 6, rgb(0, int(200 * a))};
    const float pad = 18, lx = in_units(sx(x + pad) - ox_);
    float at = lx;
    const float ly = in_units(sy(y + 13) - oy_);
    if (c.seat >= 0 || c.number) {
        const std::string tag = c.seat >= 0 ? "P" + std::to_string(c.seat + 1) : std::to_string(c.number);
        const float bh = tall(kBody), bw = std::max(bh, wide(kTabSmall, tag) + 18);
        dl_->AddRectFilled(P(at, ly), P(at + bw, ly + bh), ink(c.seat >= 0 ? kSeatCol[c.seat] : crisp::mix(rgb(0xffffff, 44), kAccent, focus)), c.seat >= 0 ? 6 * u_ : bh * 0.5f * u_);
        put(kTabSmall, at + (bw - wide(kTabSmall, tag)) * 0.5f, ly + (bh - tall(kTabSmall)) * 0.5f, ink(c.seat >= 0 || focus > 0.5f ? kSeatInk : kText), tag);
        at += bw + 10;
    }
    put(kBody, at, ly, ink(this->ink(focus, crisp::mix(rgb(0xd5dae2), kText, focus))), crisp::ellipsis(kBody, c.name, (lx + w - pad * 2 - at) * u_), soft);
    // what it is set to: slides in from the side it was turned towards
    const bool arrows = steps(c);
    const float space = w - pad * 2 - (arrows ? 92 : 0), in = nudge(c.id, c.value), foot = y + tile_h_ - 14 - tall(kState);
    const Style &big = wide(kValue, c.value) <= space ? kValue : kAll;
    const auto lines = crisp::wrap(big, c.value, space * u_, roomy_ ? 1 : 2);
    float vy = foot - tall(big) * float(lines.size());
    for (const auto &l : lines) { put(big, lx + float(step_dir_) * 16 * (1 - in), in_units(sy(vy) - oy_), crisp::alpha(ink(this->ink(focus, kText)), 0.25f + 0.75f * in), l, soft); vy += tall(big); }
    put(kState, lx, in_units(sy(foot) - oy_), ink(this->ink(focus, rgb(0xc6ccd6))), crisp::ellipsis(kState, c.note, (w - pad * 2) * u_), soft);
    if (arrows) for (const int side : {-1, 1}) {
        const ImVec2 m(sx(x + w - (side < 0 ? 78 : 32)), sy(foot - tall(big) * 0.5f));
        const float push = step_dir_ == side ? 5 * (1 - in) * u_ * float(side) : 0, d = 10 * u_ * float(side);
        dl_->AddCircleFilled(m, 20 * u_, ink(crisp::mix(rgb(0xffffff, 22), crisp::alpha(kAccent, 0.22f), focus)), 40);
        dl_->AddTriangleFilled(ImVec2(m.x + push - d * 0.6f, m.y - 11 * u_), ImVec2(m.x + push - d * 0.6f, m.y + 11 * u_), ImVec2(m.x + push + d * 0.9f, m.y), ink(this->ink(focus, crisp::mix(rgb(0x9aa3af), kAccent, focus))));
        areas_.push_back({m.x - 23 * u_, m.y - 34 * u_, m.x + 23 * u_, m.y + 34 * u_, AreaLess, side, 0});
    }
    if (c.meter >= 0) meter(c.id, lx, in_units(sy(y + tile_h_ - 11) - oy_), w - pad * 2, c.meter, this->ink(focus, crisp::mix(rgb(0x9aa3af), kAccent, focus)), a);
    edge(t0, t1, r, focus, a);
}

void Play::draw_shelves() {
    const bool race = view_ == View::Race;
    const float kTop0 = shelf_top_, gap = 24, w = col_w_, head = race ? tall(kStrong) + 8 : tall(kShelf);
    const auto wide_of = [&](const Cell &c) { return w * float(c.span) + gap * float(c.span - 1); };
    const Style &heading = race ? kStrong : kShelf;
    const auto p = place();
    std::vector<float> top(shelves_.size());
    float y = race && !roomy_ ? 0.0f : 14.0f, target = 0;
    for (size_t r = 0; r < shelves_.size(); ++r) {
        const float from = y;
        if (!shelves_[r].title.empty()) y += head;
        top[r] = y;
        if (int(r) == p[0] && (!race || roomy_)) target = from - 14;
        y += tile_h_ + row_gap_;
    }
    if (!ring_ready_) scroll_.jump(target); else scroll_.go(target, now_, 0.2f);
    const float sc = scroll_.at(now_);
    dl_->PushClipRect(P(0, kTop0), P(W_, 968), true);
    for (int pass = 0; pass < 2; ++pass)  // the focused tile is drawn last, over its neighbours
        for (size_t r = 0; r < shelves_.size(); ++r) {
            const float ry = kTop0 + top[r] - sc;
            if (ry > 980 || ry + tile_h_ < kTop0 - 20) continue;
            if (!pass && !shelves_[r].title.empty()) put(heading, 96, ry - head, kText, shelves_[r].title);
            int column = 0;
            for (size_t c = 0; c < shelves_[r].cells.size(); ++c) {
                const float x = 96 + float(column) * (w + gap), tw = wide_of(shelves_[r].cells[c]);
                column += shelves_[r].cells[c].span;
                const bool on = int(r) == p[0] && int(c) == p[1];
                if (on != (pass == 1)) continue;
                const Cell &cell = shelves_[r].cells[c];
                auto &g = focus_[std::to_string(r) + "/" + std::to_string(c)];
                if (!ring_ready_) g.jump(on ? 1.0f : 0.0f); else g.go(on ? 1.0f : 0.0f, now_, 0.14f);
                const int row = int(r) - p[0];
                const float in = row < 0 || row > 1 ? 1 : crisp::ease((now_ - enter_t_ - float(c) * 0.022f) / 0.2f);
                draw_tile(cell, x, ry + 18 * (1 - in), tw, g.at(now_), in);
                const float a0 = std::max(ry, kTop0), a1 = std::min(ry + tile_h_, 968.0f);
                if (a1 <= a0) continue;
                areas_.push_back({X(x), Y(a0), X(x + tw), Y(a1), AreaTile, int(r), int(c)});
                spots_.push_back({cell.id, cell.value.empty() || cell.item >= 0 ? cell.name : cell.name + ": " + cell.value, "card", X(x), Y(a0), tw * u_, (a1 - a0) * u_, on});
            }
        }
    dl_->PopClipRect();
    if (view_ == View::Pick && sub_ == Sub::CarBrowser && items_.empty())
        put(kBody, 96, kTop0 + 14, kText, menu_->browser_category() == 7 ? "Cars you paint in Career show up here." : "Nothing here yet. The Workshop has more cars.");
    if (shelves_.empty() || shelves_[size_t(p[0])].cells.empty()) return;
    if ((view_ == View::Pick || roomy_) && shelves_.size() > 1) {  // where this row is among all of them
        const float x = W_ - 60, h = 968 - kTop0 - 28, n = float(shelves_.size()), len = std::max(48.0f, h / n), at = (h - len) * std::clamp(sc / std::max(1.0f, (tile_h_ + row_gap_) * (n - 1)), 0.0f, 1.0f);
        dl_->AddRectFilled(P(x, kTop0 + 14), P(x + 8, kTop0 + 14 + h), rgb(0xffffff, 26), 4 * u_);
        dl_->AddRectFilled(P(x, kTop0 + 14 + at), P(x + 8, kTop0 + 14 + at + len), kAccent, 4 * u_);
    }
    int column = 0;
    const auto &row = shelves_[size_t(p[0])].cells;
    for (int c = 0; c < p[1] && c < int(row.size()); ++c) column += row[size_t(c)].span;
    ring(96 + float(column) * (w + gap) - 9, kTop0 + top[size_t(p[0])] - target - 8, (p[1] < int(row.size()) ? wide_of(row[size_t(p[1])]) : w) + 18, tile_h_ + 16, crisp::ease((now_ - enter_t_) / 0.2f));
}

// Every custom rule on one page: how the mode plays and its weapons on the left, physics and drivers on the right.
void Play::draw_lines() {
    if (lines_.empty()) return;
    const float gap = 48, w = (W_ - 192 - gap) * 0.5f, top = 132 + tall(kDialog) + 4 + tall(kLead) + 18, bottom = 962, head = tall(kStrong) + 8;
    int rows[2] = {0, 0};
    for (const auto &l : lines_) ++rows[l.part / 2];
    const float step = std::clamp((bottom - top - head * 2 - 12) / float(std::max(rows[0], rows[1])), 14 + 40 * text_, 24 + 46 * text_), row = step - 9;
    std::vector<ImVec2> at(lines_.size());
    float ends[2] = {0, 0};
    std::array<ImVec2, 4> title{};
    for (size_t k = 0; k < lines_.size(); ++k) {
        const int part = lines_[k].part, col = part / 2;
        float &y = ends[col];
        if (!k || lines_[k - 1].part != part) { if (y > 0) y += 12; title[size_t(part)] = ImVec2(96 + float(col) * (w + gap), y); y += head; }
        at[k] = ImVec2(96 + float(col) * (w + gap), y);
        y += step;
    }
    const float room_y = bottom - top, over = std::max(0.0f, std::max(ends[0], ends[1]) - room_y), want = std::clamp(at[size_t(line_)].y - room_y * 0.5f, 0.0f, over);
    if (!ring_ready_) scroll_.jump(want); else scroll_.go(want, now_, 0.2f);
    const float sc = scroll_.at(now_);
    dl_->PushClipRect(P(0, top - 6), P(W_, bottom + 6), true);
    const auto shown = [&](float y) { return crisp::ease(std::clamp((now_ - enter_t_ - y * 0.00025f) / 0.22f, 0.0f, 1.0f)); };
    for (const int p : parts()) put(kStrong, title[size_t(p)].x, top + title[size_t(p)].y - sc, crisp::alpha(lines_[size_t(line_)].part == p ? kAccent : rgb(0xc6ccd6), shown(title[size_t(p)].y)), kSections[p]);
    for (int k = 0; k < int(lines_.size()); ++k) {
        const Line &l = lines_[size_t(k)];
        const float in = shown(at[size_t(k)].y), x = at[size_t(k)].x, y = top + at[size_t(k)].y - sc + 14 * (1 - in), mid = y + row * 0.5f, ty = y + (row - tall(kRow)) * 0.5f;
        const auto ink = [&](ImU32 col) { return crisp::alpha(col, in); };
        const ImVec2 a = P(x, y), b = P(x + w, y + row);
        const bool on = k == line_;
        auto &g = focus_[l.id];
        if (!ring_ready_) g.jump(on ? 1.0f : 0.0f); else g.go(on ? 1.0f : 0.0f, now_, 0.14f);
        const float f = g.at(now_);
        face(a, b, 4 * u_, f, in);
        edge(a, b, 4 * u_, f, in);
        put(kRow, x + 20, ty, ink(this->ink(f, crisp::mix(kText, kAccent, f))), l.name);
        if (b.y > Y(top - 6) && a.y < Y(bottom + 6)) {
            areas_.push_back({a.x, a.y, b.x, b.y, AreaRow, k, 0});
            spots_.push_back({l.id, l.value.empty() ? l.name : l.name + ": " + l.value, l.action ? "button" : "choice", a.x, a.y, b.x - a.x, b.y - a.y, on});
        }
        if (l.action) continue;
        const float move = nudge(l.id, l.value), right = x + w - 20;
        if (l.toggle) {  // a switch that slides
            auto it = meters_.find(l.id);
            const float to = l.value == "On" ? 1.0f : 0.0f;
            if (it == meters_.end()) { it = meters_.emplace(l.id, crisp::Glide{}).first; it->second.jump(to); }
            it->second.go(to, now_, 0.16f);
            const float t = it->second.at(now_), sw = 58, sh = 30;
            dl_->AddRectFilled(P(right - sw, mid - sh * 0.5f), P(right, mid + sh * 0.5f), ink(crisp::mix(rgb(0x3a4352), kAccent, t)), sh * 0.5f * u_);
            dl_->AddCircleFilled(P(right - sw + sh * 0.5f + (sw - sh) * t, mid), (sh * 0.5f - 4) * u_, ink(crisp::mix(rgb(0xc6ccd6), rgb(0x1a1207), t)), 32);
            put(kRow, right - sw - 16 - wide(kRow, l.value), ty, ink(this->ink(f, crisp::mix(rgb(0xaeb6c2), kText, t))), l.value);
            continue;
        }
        const float vw = wide(kRow, l.value), vx = right - 26 - vw;
        put(kRow, vx + float(step_dir_) * 10 * (1 - move) * f, ty, ink(this->ink(f, kText)), l.value);
        if (l.meter >= 0) meter(l.id, x + w * 0.44f, mid - 3, w * 0.24f, l.meter, crisp::mix(rgb(0x9aa3af), kAccent, f), in);
        for (const int side : {-1, 1}) {
            const ImVec2 m = P(side < 0 ? vx - 22 : right - 8, mid);
            const float d = 8 * u_ * float(side);
            dl_->AddTriangleFilled(ImVec2(m.x - d * 0.7f, m.y - 10 * u_), ImVec2(m.x - d * 0.7f, m.y + 10 * u_), ImVec2(m.x + d, m.y), ink(this->ink(f, crisp::mix(rgb(0x667080), kAccent, f))));
            areas_.push_back({m.x - 22 * u_, a.y, m.x + 22 * u_, b.y, side < 0 ? AreaLess : AreaMore, k, 0});
        }
    }
    dl_->PopClipRect();
    const ImVec2 &c = at[size_t(line_)];
    ring(c.x - 6, top + c.y - want - 6, w + 12, row + 12, crisp::ease((now_ - enter_t_) / 0.2f));
}

void Play::draw_seats() {
    const auto &join = menu_->seat_join();
    const int n = join.joined();
    put(kRaceLine, 96, 190, kText, n < 2 ? "Each player presses their main button. 2 to 4 players." : std::to_string(n) + " players in. " + (n < 4 ? "More can join." : "All 4 joined."));
    const float gap = 24, w = (W_ - 192 - gap * 3) / 4, y = 300, h = 560;
    const float in = crisp::ease((now_ - enter_t_) / 0.2f);
    for (int i = 0; i < 4; ++i) {
        const auto &s = join.seats()[size_t(i)];
        const float x = 96 + float(i) * (w + gap), cx = x + w * 0.5f, yy = y + 18 * (1 - in);
        const auto ink = [&](ImU32 col) { return crisp::alpha(col, in); };
        crisp::box(dl_, P(x, yy), P(x + w, yy + h), 4 * u_, ink(kGlass), ink(kGlassDeep));
        const auto centred = [&](const Style &st, float ty, ImU32 col, const std::string &t) { const std::string cut = crisp::ellipsis(st, t, (w - 40) * u_); put(st, cx - wide(st, cut) * 0.5f, ty, ink(col), cut); };
        dl_->AddRectFilled(P(x, yy + h - 104), P(x + w, yy + h), ink(s.joined ? kSeatCol[i] : rgb(0x2a2e35)), 4 * u_, ImDrawFlags_RoundCornersBottom);
        centred(kAll, yy + h - 104 + 32, s.joined ? kSeatInk : rgb(0xaeb6c2), upper(menu_->player_name(i)));
        if (s.joined) {
            const auto &host = menu_->host();
            std::string pad = s.device == frontend::kKeyboardDevice ? "Keyboard" : frontend::friendly_device_name(host.device[s.device], host.xbox[s.device]);
            if (pad.empty() || (pad == "Keyboard" && s.device != frontend::kKeyboardDevice)) pad = "Controller " + std::to_string(s.device + 1);
            if (const auto pic = car_portrait({seat(i).car_model, seat(i).vehicle_num, 0}); pic.ok()) {
                const float half = w * 0.62f, ph = half * 2 / std::max(0.5f, pic.aspect), py = yy + 172 - ph * 0.5f;  // the portrait has wide empty edges
                dl_->PushClipRect(P(x, yy), P(x + w, yy + 318), true);
                dl_->AddImage(ImTextureID(pic.tex), P(cx - half, py), P(cx + half, py + ph), ImVec2(pic.u0, pic.v0), ImVec2(pic.u1, pic.v1), ink(IM_COL32_WHITE));
                dl_->PopClipRect();
            }
            centred(kRow, yy + 322, kText, pad);
            centred(kBody, yy + 366, kGrey, car_name(seat(i).car_model));
        } else {
            const std::string a = "Press", b = "to join";
            const float gw = glyph_width(Key::A), total = wide(kRow, a) + wide(kRow, b) + gw + 24;
            float tx = cx - total * 0.5f;
            tx += put(kRow, tx, yy + 180, ink(kText), a) + 12;
            tx += glyph(Key::A, tx, yy + 197, in) + 12;
            put(kRow, tx, yy + 180, ink(kText), b);
            if (frame_.glyphs != Glyphs::Keyboard) centred(kBody, yy + 224, kGrey, "or Enter on the keyboard");
        }
        if (s.joined) dl_->AddRect(P(x, yy), P(x + w, yy + h), ink(kSeatCol[i]), 4 * u_, 0, 3 * std::max(1.0f, u_));
        else eod_frame(P(x, yy), P(x + w, yy + h), in, 16.0f, true);
        spots_.push_back({"seat:" + std::to_string(i), s.joined ? "Player " + std::to_string(i + 1) + " is in" : "Empty", "row", X(x), Y(yy), w * u_, h * u_, s.joined});
    }
}

void Play::draw_hints() {
    Hints h;
    const Cell *c = view_ == View::Rules || view_ == View::Join ? nullptr : current();
    if (dialog_open_) h = {{Key::A, dialog_.number ? "Done" : "Select"}, {Key::B, dialog_.back}};
    else if (view_ == View::Home) h = {{Key::A, next_.button}, {Key::B, menu_->over_race() ? "Resume" : "Quit"}};
    else if (view_ == View::Rules) h = {{Key::A, line_ < int(lines_.size()) && lines_[size_t(line_)].action ? "Select" : "Change"}, {Key::B, "Done"}};
    else if (view_ == View::Join) { h = {{Key::A, "Join"}}; if (menu_->seat_join().can_start()) h.push_back({Key::Start, "Done"}); h.push_back({Key::B, "Leave"}); }
    else if (view_ == View::Pick) { if (c) h.push_back({Key::A, items_[size_t(c->item)].is_save_new ? "Save" : "Pick"}); if (car_shown_) h.push_back({Key::Stick, "Turn"}); h.push_back({Key::B, "Back"}); }
    else if (c) {
        h.push_back({Key::A, verb(*c)});
        if (steps(*c)) { h.push_back({Key::LT, ""}); h.push_back({Key::RT, c->id == "paint" ? "Paint" : "Less, more"}); }
        if (c->id.ends_with("_car")) h.push_back({Key::X, "Paint and garage"});
        if (c->id == "play_ai") h.push_back({Key::X, "See the grid"});
        if (car_shown_) h.push_back({Key::Stick, "Turn"});
        if (!narrow()) h.push_back({Key::Start, eve() ? "Start Eve" : "Start race"});
        h.push_back({Key::B, "Home"});
    }
    footer(h);
    if (dialog_open_ || view_ == View::Join || (view_ == View::Pick && menu_->online_lobby())) return;  // in a lobby everyone has their own screen
    float x = W_ - 96 - 4 * 52 - 30;
    for (int i = 0; i < 4; ++i) {
        const float bx = x + float(i) * 62;
        const bool on = i < humans();
        if (on) dl_->AddRectFilled(P(bx, 986), P(bx + 52, 1026), kSeatCol[i], 6 * u_);
        else dl_->AddRect(P(bx, 986), P(bx + 52, 1026), rgb(0x4a5567), 6 * u_, 0, std::max(1.0f, u_));
        const std::string t = "P" + std::to_string(i + 1);
        const float z = std::min({1.0f, 42 / wide(kTabSmall, t), 38 / tall(kTabSmall)});
        put(kTabSmall, bx + (52 - wide(kTabSmall, t) * z) * 0.5f, 1006 - tall(kTabSmall) * z * 0.5f, on ? kSeatInk : contrast_ ? kText : rgb(0x8a93a0), t, {}, z);
    }
    if (view_ == View::Home) { const std::string v = "Version " + version_; put(kBody, x - 24 - wide(kBody, v), 1006 - tall(kBody) * 0.5f, rgb(0xaeb6c2), v); }
}

void Play::draw(ImDrawList *dl, const Frame &f, Menu &menu) {
    tick();
    dl_ = dl;
    menu_ = &menu;
    size(f);
    if (!crisp::ready()) { dl_->AddRectFilled(ImVec2(0, 0), ImVec2(f.w, f.h), kInk); return; }
    if (laid_ != std::array<float, 2>{W_, text_}) {  // the same tile keeps the focus on another shape of screen
        const Cell *c = current();
        const std::string keep = c ? c->id : "";
        ring_ready_ = false;
        focus_.clear();
        last_ = {-1, -1, -1, -1};
        sync();
        for (size_t r = 0; r < shelves_.size(); ++r) for (size_t k = 0; k < shelves_[r].cells.size(); ++k) if (shelves_[r].cells[k].id == keep) place() = {int(r), int(k)};
    } else if (view_of(menu) != view_ || menu.sub_screen() != sub_ || last_[0] < 0) sync();
    areas_.clear();
    spots_.clear();
    dl_->Flags |= ImDrawListFlags_AntiAliasedLines | ImDrawListFlags_AntiAliasedFill;
    next_ = words();
    const auto origin = car_origin();
    const bool setup = view_ == View::Race;  // less room under the car
    show_car({next_.model, next_.car, native_garage::design_slot(origin, next_.seat)}, setup ? 0.21f : 0.10f, setup ? 0.94f : 1.0f);
    backdrop(car_shown_ ? kLiveCar : next_.picture, view_ == View::Join || view_ == View::Rules, film());
    if (view_ == View::Rules) dl_->AddRectFilled(P(-ox_ / u_, 0), P(W_ + ox_ / u_, 1080), crisp::alpha(kInk, 0.58f));
    draw_header();
    if (view_ == View::Join) draw_seats();
    else {
        draw_words();
        if (view_ == View::Rules) draw_lines(); else draw_shelves();
    }
    draw_dialog();
    if (dialog_open_) {  // only the dialog can be used while it is open
        spots_.clear();
        for (const Area &o : areas_) if (o.kind == AreaOption && o.a < int(dialog_.options.size())) spots_.push_back({"option:" + std::to_string(o.a), dialog_.options[size_t(o.a)].label, "button", o.x0, o.y0, o.x1 - o.x0, o.y1 - o.y0, o.a == dialog_.focus});
    }
    if (view_ == View::Home && !dialog_open_) {
        const auto usnap = eod::updater::global_service().poll_snapshot(
            menu_->over_race(), eod::updater::global_service().paint_shop_blocked());
        if (usnap.show_update_banner || usnap.show_motd || !usnap.status_notice.empty()) {
            const float card_w = 460.0f;
            const float x = W_ - 96.0f - card_w;
            float y = 136.0f;

            if (usnap.show_update_banner) {
                const float h = 92.0f;
                dl_->AddRectFilled(P(x, y), P(x + card_w, y + h), kGlass, 4 * u_);
                metal_strip(P(x, y), P(x + card_w, y + 40.0f), 1.0f, false);
                eod_frame(P(x, y), P(x + card_w, y + h), 1.0f, 14.0f, true);
                const std::string hdr = usnap.state == eod::updater::UpdateState::Downloading
                                            ? ("Downloading " + usnap.available_version + " (" +
                                               std::to_string(int(usnap.download_progress * 100.0f)) + "%)")
                                            : ("Update " + usnap.available_version);
                put(kStrong, x + 16, y + 12, kAccent, crisp::ellipsis(kStrong, hdr, (card_w - 32) * u_));
                if (usnap.state == eod::updater::UpdateState::UpdateAvailable) {
                    put(kState, x + 16, y + 48, rgb(0xd0d4da), "Update  |  Later");
                    const float ux0 = X(x + 16), uy0 = Y(y + 44), ux1 = ux0 + 100 * u_, uy1 = uy0 + 32 * u_;
                    const float lx0 = X(x + 128), ly0 = Y(y + 44), lx1 = lx0 + 90 * u_, ly1 = ly0 + 32 * u_;
                    areas_.push_back({ux0, uy0, ux1, uy1, AreaUpdaterUpdate, 0, 0});
                    areas_.push_back({lx0, ly0, lx1, ly1, AreaUpdaterLater, 0, 0});
                    spots_.push_back({"update_banner", "Update", "banner", X(x), Y(y), card_w * u_, h * u_, false});
                    spots_.push_back({"updater:update", "Update", "button", ux0, uy0, ux1 - ux0, uy1 - uy0, false});
                    spots_.push_back({"updater:later", "Later", "button", lx0, ly0, lx1 - lx0, ly1 - ly0, false});
                } else if (usnap.state == eod::updater::UpdateState::Downloading) {
                    const float bar_w = card_w - 32;
                    dl_->AddRectFilled(P(x + 16, y + 58), P(x + 16 + bar_w, y + 68), rgb(0xffffff, 36), 3 * u_);
                    dl_->AddRectFilled(P(x + 16, y + 58), P(x + 16 + bar_w * usnap.download_progress, y + 68), kAccent, 3 * u_);
                }
                y += h + 12.0f;
            }

            if (usnap.show_motd && usnap.active_motd.has_value()) {
                const auto &m = *usnap.active_motd;
                active_motd_id_ = m.id;
                active_motd_ = m;
                const float h = 112.0f;
                dl_->AddRectFilled(P(x, y), P(x + card_w, y + h), kGlass, 4 * u_);
                metal_strip(P(x, y), P(x + card_w, y + 32.0f), 1.0f, false);
                eod_frame(P(x, y), P(x + card_w, y + h), 1.0f, 14.0f, true);
                put(kTabSmall, x + 16, y + 10, kAccent, m.kind == "update_required" ? "Update Required" : "Notice");
                put(kStrong, x + 16, y + 32, kText, crisp::ellipsis(kStrong, m.title, (card_w - 32) * u_));
                std::string body_line = m.body;
                bool is_live_event = false;
                std::string join_uri;
                if (m.kind == "event_countdown") {
                    const int64_t now_utc = static_cast<int64_t>(std::time(nullptr));
                    const int64_t ev_epoch = (m.event_utc_epoch > 0) ? m.event_utc_epoch : m.start_utc_epoch;
                    const int tz_off = eod::dev_notice::local_utc_offset_seconds(ev_epoch > 0 ? ev_epoch : now_utc);
                    body_line = eod::dev_notice::format_event_countdown_local(m, now_utc, tz_off, is_live_event, join_uri);
                }
                put(kState, x + 16, y + 64, rgb(0xc8ccd2), crisp::ellipsis(kState, body_line, (card_w - 32) * u_));
                const float mx0 = X(x), my0 = Y(y), mx1 = mx0 + card_w * u_, my1 = my0 + h * u_;
                const bool has_cta = (m.kind == "update_recommended" || m.kind == "update_required" ||
                                      (m.kind == "event_countdown" && is_live_event) ||
                                      m.cta_action == eod::dev_notice::CtaAction::JoinCode ||
                                      m.cta_action == eod::dev_notice::CtaAction::Update);
                if (has_cta) {
                    const float cx0 = X(x + 16), cy0 = Y(y + 82), cx1 = cx0 + 130 * u_, cy1 = cy0 + 26 * u_;
                    areas_.push_back({cx0, cy0, cx1, cy1, AreaMotdCta, 0, 0});
                    spots_.push_back({"motd:cta", m.cta_label.empty() ? "Open" : m.cta_label, "button", cx0, cy0, cx1 - cx0, cy1 - cy0, false});
                }
                areas_.push_back({mx0, my0, mx1, my1, AreaMotdDismiss, 0, 0});
                spots_.push_back({"dev_notice_card", m.title, "card", mx0, my0, mx1 - mx0, my1 - my0, false});
                spots_.push_back({"motd:dismiss", "Notice", "card", mx0, my0, mx1 - mx0, my1 - my0, false});
                y += h + 12.0f;
            } else {
                active_motd_id_.clear();
                active_motd_.reset();
            }

            if (!usnap.status_notice.empty()) {
                const float h = 44.0f;
                dl_->AddRectFilled(P(x, y), P(x + card_w, y + h), kGlassDeep, 4 * u_);
                dl_->AddRect(P(x, y), P(x + card_w, y + h), kEdge, 4 * u_, 0, std::max(1.0f, u_));
                put(kState, x + 16, y + 12, kText, crisp::ellipsis(kState, usnap.status_notice, (card_w - 32) * u_));
            }
        }
    }
    draw_hints();  // over the dimmed screen: the buttons always say what they do now
    draw_toast();
    draw_race();
}

}  // namespace

std::string mode_about(const std::string &event) {
    if (const auto *cut = special_events::restored(event)) return cut->about;
    const char *a = about_of(kModes, event);
    return a ? a : "";
}
std::string mode_picture(const std::string &event, const std::string &track) {
    const std::string own = event_pictures::event(event);
    return own.empty() ? track_picture(track) : own;
}
std::unique_ptr<HubPage> create(const std::string &version) { return std::make_unique<Play>(version); }

}  // namespace play_ui
