// race_screens.cpp - see race_screens.h. The words and the order are docs/mockups/unified_ui/to-build/index.html (career,
// saves, eves, whichcar, pause, pnet, pcareer, results, first, find, install, fault, lostPad).
#include "race_screens.h"
#include "play_ui.h"
#include "quick_eve.h"

#include <algorithm>
#include <cmath>
#include <ctime>

#include "../../src/career_saves.h"
#include "../../src/native_save.h"
#include "../../src/online_career_save.h"
#include "../../src/online_career_state.h"
#include "../../src/race_results.h"
#include "menu_pictures.h"
#include "results_screen.h"
#include "screen_kit.h"
#include "ui_preview.h"

namespace race_screens {
namespace {

using namespace screen_kit;
using game_frontend::Command;
using unified_results::Entry;
using unified_results::RaceResults;
using unified_results::Status;
using unified_results::ordinal;
using CK = Command::Kind;
using Phase = game_frontend::Snapshot::Phase;
enum { MainMenuState = 1, SplitState = 3, CareerHub = 5, CareerRoam = 6, CareerEve = 7 };  // Snapshot::ee_state

std::string plural(int n, const char *one, const char *many) { return std::to_string(n) + " " + (n == 1 ? one : many); }
std::string dollars(int v) {
    std::string t = std::to_string(std::abs(v));
    for (int i = int(t.size()) - 3; i > 0; i -= 3) t.insert(size_t(i), ",");
    return (v < 0 ? "-$" : "$") + t;
}
std::string clock_text(float s) {
    if (s < 0) return "";
    char b[24];
    const int c = int(std::lround(s * 100));
    snprintf(b, sizeof b, "%d:%02d.%02d", c / 6000, c / 100 % 60, c % 100);
    return b;
}
std::string track_picture(const std::string &name) {
    if (name.empty()) return {};
    if (!menu_pictures::find(name).empty()) return "menu:" + name;
    return ui_preview::added_track_picture(name);
}
std::string when(long long t) {
    if (!t) return "";
    const std::time_t then = std::time_t(t), now = std::time(nullptr);
    const std::tm a = *std::localtime(&then), b = *std::localtime(&now);
    char s[48];
    std::strftime(s, sizeof s, a.tm_year == b.tm_year && a.tm_yday == b.tm_yday ? "today at %H:%M" : "%d %B at %H:%M", &a);
    return s;
}

struct Spot8 { const char *name, *line, *picture; int place; };
constexpr Spot8 kTown[] = {{"Home base", "Your trailer and cars", "menu:Home", 0}, {"Malt Shop", "Side races for cash", "menu:Eagan", 1},
                           {"Choose an Eve", "Race to raise your rank", "menu:Kenyon", 2}, {"Dealer", "Buy and sell cars", "menu:Baxter", 3},
                           {"Garage", "Repair, upgrade and paint", "menu:garage", 4}, {"Time Gate 1", "A time trial", "menu:Welch", 5},
                           {"Time Gate 2", "A longer time trial", "menu:Hastings", 6}, {"Troy's Place", "Race a challenger", "menu:Mankato", 7}};

class RacePages final : public ScreenPage {
  public:
    void opened() override { dialog_open_ = racing_ = eve_go_ = false; typing_ = {}; sub_.clear(); go_ = first_ = -1; seen_at_ = -9; fresh(); }

    void update(Menu &menu, const Input &given, Effects &fx) override {
        Input in = settle(given);
        tick();
        menu_ = &menu;
        fx_ = &fx;
        sound_ = Sound::None;
        sync();
        if (eve_go_) {
            if (now_ - race_t_ > 0.45f) {
                racing_ = eve_go_ = false;
                const auto &e = quick_eve::now();
                frontend::EventLaunch l{.track = e.track, .event = e.events[e.nights.size()], .split = menu.session_kind() == game_frontend::SessionKind::SplitScreen, .own_cars = true, .ai = menu.race_numbers().ai, .eve = true};
                quick_eve::racing();
                menu.launch_event(l, fx);
            }
        } else if (go_ >= 0) {  // the picture of the place stands for a moment before the game takes over
            if (now_ - race_t_ > 0.45f) {
                racing_ = false;
                menu.drive_career(std::exchange(go_, -1), career_saves::current().fresh);
                fx.close = true;
            }
        } else if (unified_results::eve_pick_closing()) {  // the game answers with the next choice, or goes on
            if (++waited_ > 10) { unified_results::eve_pick_closed(); fx.close = true; }
        } else {
            waited_ = 0;
            if (in.close && !typing_.on) {
                in.close = false;
                if (!dialog_open_) {
                    const Screen now = page();
                    if (const auto it = now.on.find(Key::Start); it != now.on.end()) { it->second(); in = {}; }
                    else if (start(in)) in = {};
                }
            }
            if (chat_types(in)) {}
            else if (typing_.on) type(in);
            else input(page(), in);
        }
        if (sound_ != Sound::None) fx.sound = sound_;
        fx_ = nullptr;
    }
    void draw(ImDrawList *dl, const frontend::Page::Frame &f, Menu &menu) override {
        dl_ = dl;
        size(f);
        tick();
        menu_ = &menu;
        sync();
        spots_.clear();
        paint(page(), spots_);
    }

  private:
    enum class Show { Fault, Lost, Results, Pick, First, Ask, Pause, Eve, Career };
    Show which() const {
        if (menu_->error_active()) return Show::Fault;
        if (menu_->lost_seat() >= 0) return Show::Lost;
        if (unified_results::active() || unified_results::replay().on) return Show::Results;
        if (unified_results::eve_pick_active() || unified_results::eve_pick_closing()) return Show::Pick;
        if (menu_->first_run()) return Show::First;
        if (menu_->asks_play_stats()) return Show::Ask;
        return menu_->quick_rail_open() ? Show::Pause : quick_eve::showing() ? Show::Eve : Show::Career;
    }
    void sync() {
        s_ = menu_->network() ? menu_->network()->snapshot() : game_frontend::Snapshot{};
        const Show now = which();
        if (now != show_) {  // whatever was open belongs to the page that went
            show_ = now;
            keep_draft();
            dialog_open_ = false;
            typing_ = {};
            sub_.clear();
            first_ = -1;
            seen_at_ = -9;
            points_ = false;
        }
        if (show_ == Show::Results) {
            unified_results::View v;
            if (unified_results::view(v)) { board_ = std::move(v.results); quick_eve::took(board_); quick_eve::same_names(board_); }
        } else if (show_ == Show::Eve) {
            board_ = {};
            board_.track = quick_eve::now().track;
            board_.entries = quick_eve::now().table;
        }
        // The standings move while an online race goes on behind the menu; a held race stays as it is.
        else if (show_ == Show::Pause && driving() && (seen_at_ < 0 || (online() && now_ - seen_at_ > 1))) { board_ = race_results::collect(0, true, s_.phase == Phase::Racing ? s_.track_pic : ""); quick_eve::same_names(board_); seen_at_ = now_; }
    }
    bool driving() const { return s_.ee_state > MainMenuState && s_.ee_state != CareerHub && s_.ee_state != CareerRoam; }

    void send(CK k) { if (menu_->network()) { Command c{}; c.kind = k; menu_->network()->submit(std::move(c)); } }
    void go_on() { menu_->set_quick_rail(false); fx_->close = true; }
    void out() override { come_from(-1); sub_.clear(); }

    // Start: goes on where that is what it means, and is nothing anywhere else.
    bool start(const Input &) {
        if (show_ == Show::Pause) { sound_ = Sound::Back; go_on(); return true; }
        if (show_ == Show::First) { finish_first(); return true; }
        return false;
    }

    bool chatting() const override { return show_ == Show::Pause && sub_ == "chat" && online() && s_.ee_state != CareerHub && s_.ee_state != CareerRoam; }
    Screen page() override {
        if (typing_.on) return keys_page();
        switch (show_) {
        case Show::Fault: return fault();
        case Show::Lost: return lost_pad();
        case Show::Results: return results();
        case Show::Pick: return pick();
        case Show::Eve: return quick_eve::stage() == quick_eve::Stage::Build ? sub_.empty() ? own_eve() : own_eve_pick() : sub_ == "night" ? my_night() : between();
        case Show::First: return first_start();
        case Show::Ask: return ask_play_stats();
        case Show::Pause: return s_.ee_state == CareerHub || s_.ee_state == CareerRoam ? in_town() : sub_ == "chat" && online() ? race_chat() : pause();
        default: return sub_ == "saves" ? saves() : career();
        }
    }
    Screen list_page(const std::string &name) {
        Screen s;
        s.kind = Screen::Kind::Menu;
        s.name = name;
        s.title.clear();
        s.hints = {{Key::A, "Select"}};
        return s;
    }
    static Item line(const char *id, const std::string &name, Done go, bool red = false) {
        Item it;
        it.id = id; it.name = name; it.press = std::move(go); it.red = red;
        return it;
    }

    // ---- leaving ---------------------------------------------------------------------------------
    void leave_to(int nav) { menu_->leave_race(nav); }
    void ask_stuck() {
        open({.title = "Force quit to Home?", .text = "Use this if the game is frozen. You lose this race. Your saves are safe.",
              .options = {{"Cancel", "", {}}, {"Force quit", "", [this] { menu_->force_home(); say("Race closed"); }, true}}, .back = "Cancel"});
    }
    void ask_leave_race() {
        open({.title = "Quit race?", .text = quick_eve::stage() == quick_eve::Stage::Racing ? "This ends the Eve. You lose your points." : "Choose where to go.",
              .options = {{"Cancel", "", {}}, {"Quick Race", "", [this] { leave_to(2); }}, {"Home", "", [this] { leave_to(0); }}}, .back = "Cancel"});
    }
    void ask_quit_game() {
        const bool career = !online() && (s_.ee_state == CareerHub || s_.ee_state == CareerRoam || s_.ee_state == CareerEve);
        const std::string text = online() ? s_.is_host ? "You leave this race. Another player becomes the host." : "You leave this race."
                               : career ? s_.ee_state == CareerEve ? "Your Career is saved first. You lose this race." : "Your Career is saved first."
                               : quick_eve::stage() == quick_eve::Stage::Racing ? "You lose this race and your Eve points." : "You lose this race.";
        open({.title = "Quit to desktop?", .text = text,
              .options = {{"Cancel", "", {}}, {"Quit", "", [this, career] { if (!career || save_now()) menu_->quit_game(); }, true}}, .back = "Cancel"});
    }
    void ask_leave_career() {
        const auto &save = career_saves::current();
        open({.title = "Leave Career?", .text = save.played ? "Last saved " + when(save.played) + "." : "This Career is not saved yet.",
              .options = {{"Cancel", "", {}},
                          {"Save and leave", "", [this] { if (save_now()) { leave_to(0); } }},
                          {"Leave without saving", "", [this] { leave_to(0); }, true}},
              .back = "Cancel"});
    }
    bool save_now() {
        send(CK::CareerSaveNow);  // runs now, on this thread
        s_ = menu_->network() ? menu_->network()->snapshot() : game_frontend::Snapshot{};
        say(s_.career_save_ok ? "Saved" : s_.career_save_message.empty() ? "Save failed" : s_.career_save_message);
        if (!s_.career_save_ok) sound_ = Sound::Error;
        return s_.career_save_ok;
    }

    // ---- Pause -------------------------------------------------------------------------------------
    std::string where_in_race() const {
        std::string t = board_.track;
        const auto me = mine();
        if (me && board_.laps_total > 0) t += (t.empty() ? "Lap " : ", lap ") + std::to_string(std::min(me->laps + 1, board_.laps_total)) + " of " + std::to_string(board_.laps_total);
        else if (!board_.event.empty()) t += (t.empty() ? "" : ", ") + board_.event;
        return t;
    }
    Screen pause() {
        const bool net = online(), career = s_.ee_state == CareerEve;
        Screen s = list_page(net ? "pnet" : career ? "peve" : "pause");
        s.over_race = true;
        s.kicker = net ? "The race is still running" : where_in_race();
        s.head = net ? "Menu" : "Paused";
        Group g;
        g.items.push_back(line("resume", "Resume", [this] { go_on(); }));
        if (net) {
            g.items.push_back(line("chat", "Chat", [this] { come_from(1); sub_ = "chat"; }));
            g.items.back().value = "T";
            if (s_.can_rejoin_lobby) g.items.push_back(line("withdraw", "Back to lobby", [this] {
                open({.title = "Go back to the lobby?", .text = "You wait there until the race ends.", .options = {{"Cancel", "", {}}, {"Back to lobby", "", [this] { send(CK::RejoinLobby); go_on(); }}}, .back = "Cancel"});
            }));
            if (s_.is_host) g.items.push_back(line("end_event", "End race", [this] {
                open({.title = "End race for everyone?", .text = "All players go back to the lobby.", .options = {{"Cancel", "", {}}, {"End race", "", [this] { send(CK::EndEvent); go_on(); }, true}}, .back = "Cancel"});
            }));
        } else {
            g.items.push_back(line("restart", "Restart Race", [this] {
                open({.title = "Restart Race?", .text = "The race starts over.",
                      .options = {{"Resume", "", [this] { go_on(); }},
                                  {"Restart Race", "", [this] { send(CK::InstantRematch); go_on(); }}},
                      .back = "Close"});
            }));
            if (career) {
                g.items.push_back(line("exit_event", "Exit Event", [this] {
                    open({.title = "Exit Event?", .text = "Return to Home Base. You forfeit this event.",
                          .options = {{"Cancel", "", {}}, {"Exit Event", "", [this] { send(CK::CareerExitEvent); go_on(); }, true}}, .back = "Cancel"});
                }));
            }
        }
        g.items.push_back(line("settings", "Settings", [this] { menu_->select_home_nav(5); }));
        g.items.push_back(line("cheats", "Cheats", [this] { menu_->select_home_nav(6); }));
        g.items.push_back(line("stuck", "Force quit", [this] { ask_stuck(); }));
        if (net) g.items.push_back(line("leave", "Leave lobby", [this] {
            open({.title = "Leave lobby?", .text = s_.is_host ? "Another player becomes the host." : "You can join again while it is open.", .options = {{"Cancel", "", {}}, {"Leave", "", [this] { menu_->set_quick_rail(false); menu_->leave_online(); }, true}}, .back = "Cancel"});
        }, true));
        else if (career) g.items.push_back(line("leave", "Leave Career", [this] { ask_leave_career(); }, true));
        else g.items.push_back(line("leave", "Quit race", [this] { ask_leave_race(); }, true));
        g.items.push_back(line("quit_game", "Quit to desktop", [this] { ask_quit_game(); }, true));
        s.columns = {{g}};
        const auto me = mine();
        standings(s, me ? ordinal(me->place) : "Drivers", plural(int(board_.entries.size()), "car", "cars"), false);
        s.back = [this] { go_on(); };
        s.hints.push_back({Key::B, "Resume"});
        return s;
    }
    Screen race_chat() {
        unsigned mine = 255;
        for (const auto &p : s_.players) if (p.name.find(" (YOU)") != std::string::npos) mine = p.slot;
        Screen s = chat_page("", "", s_.chat, mine);
        s.over_race = true;
        return s;
    }
    Screen in_town() {
        Screen s;
        s.name = "pcareer";
        s.title.clear();
        s.over_race = true;
        const auto &c = career_saves::current();
        s.top = 480;
        const auto tile = [](const char *id, const char *name, const char *value, const char *note, int span, const char *picture, const std::string &help, Done go) {
            Item it;
            it.id = id; it.name = name; it.value = value; it.note = note; it.span = span; it.picture = picture; it.scene = true; it.help = help; it.press = std::move(go);
            return it;
        };
        Group g, town{.title = "Go to"};
        g.items.push_back(tile("resume", "Career", "Resume", "Keep driving", 4, "menu:Home", "Keep driving.", [this] { go_on(); }));
        g.items.push_back(tile("save", "Save", "Save now", "Autosave is on", 2, "", "Save your Career now.", [this] { save_now(); }));
        if (s_.ee_state == CareerRoam) g.items.push_back(tile("paint", "Paint Shop", "Paint this car", "Change its design", 2, "menu:garage", "Paint the car you are driving.", [this] {
            fx_->garage_request = {native_garage::Origin::Career};
            fx_->open_paint_shop = true;
        }));
        g.items.push_back(tile("settings", "Settings", "Settings", "Picture and sound", 2, "", "Picture, sound, controls and cheats.", [this] { menu_->select_home_nav(5); }));
        g.items.push_back(tile("leave", "Leave", "Leave Career", "Exit to Home", 2, "", "Exit to Home. You can save first.", [this] { ask_leave_career(); }));
        for (const auto &p : kTown) if (p.place != 5 && p.place != 6) town.items.push_back(tile(p.name, "", p.name, p.line, 2, p.picture, std::string(p.line) + ".", [this, p] {
            Command w{};
            w.kind = CK::CareerWarp;
            w.value = float(p.place);
            if (menu_->network()) menu_->network()->submit(std::move(w));
            go_on();
        }));
        Group end;
        end.items.push_back(tile("quit_game", "Quit", "Quit to desktop", "Saves first", 2, "", "Save your Career and close the game.", [this] { ask_quit_game(); }));
        s.columns = {{g, town, end}};
        s.hero = [this, c](const Item *it) { return Words{.kicker = c.name + ", ranked " + ordinal(career_saves::rank()), .title = "Paused", .text = it ? it->help : "", .meta = dollars(career_saves::money()) + " in the bank"}; };
        s.on[Key::X] = [this] { ask_stuck(); };
        s.back = [this] { go_on(); };
        s.hints = {{Key::A, "Select"}, {Key::X, "Force quit"}, {Key::B, "Resume"}};
        return s;
    }

    // ---- the drivers, beside Pause and Results -----------------------------------------------------
    const Entry *mine() const { for (const auto &e : board_.entries) if (e.local) return &e; return nullptr; }
    int rows_in(float h) const { return std::max(1, int((h - 24 - tall(kAll) - 12) / (6 + 38 * text_))); }
    void standings(Screen &s, const std::string &title, const std::string &note, bool over) {
        if (board_.entries.empty()) return;
        s.side = [this, title, note, over](const Box &b) { drivers(b, title, note, over); };
        s.on[Key::LT] = [this] { turn_page(-1); };
        s.on[Key::RT] = [this] { turn_page(1); };
        if (int(board_.entries.size()) > fits_) s.hints.push_back({Key::RT, "More drivers"});
    }
    void turn_page(int d) {
        const int most = std::max(0, int(board_.entries.size()) - fits_), to = std::clamp(from_row_ + d * std::max(1, fits_ - 1), 0, most);
        if (to == from_row_) { bump(0, d); return; }
        first_ = to;
        sound_ = Sound::Move;
    }
    void drivers(const Box &b, const std::string &title, const std::string &note, bool over) {
        std::vector<const Entry *> rows;
        for (const auto &e : board_.entries) if (!points_ || e.eve_place > 0) rows.push_back(&e);
        if (points_) std::stable_sort(rows.begin(), rows.end(), [](const Entry *a, const Entry *c) { return a->eve_place < c->eve_place; });
        const int n = int(rows.size());
        fits_ = rows_in(b.h);
        from_row_ = first_;
        if (first_ < 0) {  // around the player until they turn the page
            int me = 0;
            for (int i = 0; i < n; ++i) if (rows[size_t(i)]->local) { me = i; break; }
            from_row_ = me < fits_ ? 0 : me - fits_ / 2;
        }
        from_row_ = std::clamp(from_row_, 0, std::max(0, n - fits_));
        const int shown = std::min(fits_, n);
        const float row = 6 + 38 * text_, head = 24 + tall(kAll);
        panel({b.x, b.y, b.w, head + row * float(shown) + 12}, points_ ? "Standings" : title, note);
        const bool cars = b.w > 760 && text_ < 1.3f;
        const float number = 34 + wide(kStrong, "128"), end = b.x + b.w - 24;
        for (int i = 0; i < shown; ++i) {
            const Entry &e = *rows[size_t(from_row_ + i)];
            const float in = still_ ? 1.0f : crisp::ease(std::clamp((since_page() - 0.02f * float(i)) / 0.2f, 0.0f, 1.0f)), y = b.y + head + row * (float(i) + 0.5f) + 8 * (1 - in);
            if (e.local) dl_->AddRectFilled(P(b.x + 8, y - row * 0.5f + 1), P(b.x + b.w - 8, y + row * 0.5f - 1), crisp::alpha(contrast_ ? rgb(0x333300) : rgb(0x4a3a20), in), 6 * u_);
            const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
            fit(kStrong, b.x + 24, y, number - 10, col(e.local ? kAccent : kText), std::to_string(points_ ? e.eve_place : e.place));
            std::string right;
            ImU32 tone = kGrey;
            const bool race = board_.kind == unified_results::Kind::Race;
            if (points_) { right = plural(e.eve_points, "point", "points"); tone = kText; }
            else if (e.flags >= 0) { right = plural(e.flags, "flag", "flags"); tone = kText; }
            else if (e.status == Status::Wrecked) { right = "Wrecked"; tone = kBad; }
            else if (e.status == Status::Finished && race) { right = clock_text(e.time_s); if (right.empty()) right = "Finished"; tone = kGood; }
            else if (race && !over) right = e.laps >= 0 ? "Lap " + std::to_string(e.laps + 1) : "";
            else if (over && race) right = "Did not finish";
            const float rw = right.empty() ? 0 : fit(kBody, end, y, b.w * 0.4f, col(tone), right, 1);
            const float room = b.w - number - 48 - rw - 24;
            const float car = b.x + number + (b.w - number) * 0.45f;  // one straight column, whatever stands to its right
            fit(kStrong, b.x + number, y, cars ? car - b.x - number - 16 : room, col(e.local ? kAccent : kText), named(e));
            if (cars) fit(kBody, car, y, end - rw - 24 - car, col(kGrey), e.car);
        }
        if (n > shown) {
            const float x = b.x + b.w - 10, h = row * float(shown), len = std::max(30.0f, h * float(shown) / float(n)), y = b.y + head + (h - len) * float(from_row_) / float(n - shown);
            dl_->AddRectFilled(P(x, y), P(x + 5, y + len), kAccent, 3 * u_);
        }
    }

    // The game calls a player "player1"; offline that is the name in Settings, or Player 1.
    std::string named(const Entry &e) const {
        const std::string &d = e.driver;
        int seats = 0, seat = 0;   // split-screen: the game made names up for players 2 to 4; seats are in grid order
        if (e.local) for (const auto &x : board_.entries) if (x.local) { ++seats; seat += x.slot < e.slot; }
        if (seats > 1) return menu_->player_name(seat);
        if (!e.local || d.size() != 7 || d.compare(0, 6, "player") || d[6] < '1' || d[6] > '4') return d;
        return menu_->player_name(d[6] - '1');
    }

    // ---- Results -----------------------------------------------------------------------------------
    Screen watching(const unified_results::Replay &r) {
        using RC = unified_results::Replay::Command;
        static const char *kCamera[] = {"Trackside", "Camera 2", "Camera 3", "Camera 4", "Camera 5"};
        const auto ask = [this](RC c) { return [this, c] { unified_results::replay_do(c); sound_ = Sound::Move; }; };
        Screen s;
        s.name = "replay"; s.title = ""; s.kind = Screen::Kind::Words; s.bare = s.over_race = true;
        std::string who;
        for (const auto &e : board_.entries) if (e.slot == r.slot) who = named(e) + ", " + ordinal(e.place);
        s.side = [this, r, who](const Box &b) {
            const std::string words = std::string(kCamera[std::clamp(r.camera, 0, 4)]) + (who.empty() ? "" : ", " + who);
            const float h = tall(kStrong) + 24, a = wide(kStrong, "Replay") + 16, w = std::min(b.w, a + wide(kBody, words) + 48);
            dl_->AddRectFilled(P(b.x, b.y), P(b.x + w, b.y + h), rgb(0x0d0f12, contrast_ ? 255 : 205), 8 * u_);
            fit(kStrong, b.x + 24, b.y + h * 0.5f, a, kAccent, "Replay");
            fit(kBody, b.x + 24 + a, b.y + h * 0.5f, w - a - 44, kText, words);
            dl_->AddRectFilled(P(b.x, 946), P(b.x + b.w, 956), rgb(0xffffff, 60), 5 * u_);
            dl_->AddRectFilled(P(b.x, 946), P(b.x + std::max(10.0f, b.w * r.at), 956), kAccent, 5 * u_);
        };
        s.on[Key::A] = ask(RC::PlayPause);
        s.on[Key::X] = ask(RC::Camera);
        s.on[Key::Y] = ask(RC::NextCar);
        s.on[Key::LT] = ask(RC::CarBefore);
        s.on[Key::RT] = ask(RC::NextCar);
        s.on[Key::Start] = ask(RC::Restart);
        s.back = [] { unified_results::replay_do(RC::Stop); };
        s.hints = {{Key::A, r.playing ? "Pause" : "Play"}, {Key::X, "Camera"}, {Key::Y, "Next car"}, {Key::Start, "Restart"}, {Key::B, "Results"}};
        return s;
    }
    Screen results() {
        if (const auto r = unified_results::replay(); r.on) return watching(r);
        Screen s = list_page("results");
        const auto me = mine();
        const bool eve = board_.eve_events > 0;
        s.picture = track_picture(board_.track);
        if (s.picture.empty()) s.picture = "menu:Kenyon";
        s.kicker = eve ? "Event " + std::to_string(board_.eve_event) + " of " + std::to_string(board_.eve_events) + (board_.track.empty() ? "" : ", " + board_.track)
                       : board_.event + (board_.track.empty() || board_.event.empty() ? "" : ", ") + board_.track;
        s.head = !me ? "Results" : me->status == Status::Wrecked && board_.kind == unified_results::Kind::Race ? "Wrecked" : ordinal(me->place);
        using unified_results::Verdict;
        if (me && board_.verdict != Verdict::None) s.head = board_.verdict == Verdict::Won ? "You won" : board_.verdict == Verdict::Lost ? "You lost" : "Draw";
        if (board_.goals >= 0) s.text = "Your team " + std::to_string(board_.goals) + ", other team " + std::to_string(board_.goals_against) + ". ";
        int seats = 0;
        bool together = board_.verdict != Verdict::None;  // everyone on the couch won or lost the same way
        for (const auto &e : board_.entries) if (e.local) { ++seats; together &= board_.goals >= 0 ? e.team == me->team : e.place == me->place; }
        if (seats > 1 && !together && board_.verdict != Verdict::Draw) {  // everyone on the couch, in seat order
            std::vector<const Entry *> own;
            for (const auto &e : board_.entries) if (e.local) own.push_back(&e);
            std::sort(own.begin(), own.end(), [](const Entry *a, const Entry *b) { return a->slot < b->slot; });
            if (board_.goals >= 0) {  // Soccer with people on both sides; the colours are those of the score above the field
                const int won = board_.verdict == Verdict::Won ? me->team : 1 - me->team;
                s.head = won ? "Red team wins" : "Blue team wins";
                s.text = std::to_string(std::max(board_.goals, board_.goals_against)) + " to " + std::to_string(std::min(board_.goals, board_.goals_against)) + ".";
                for (int team = 0; team < 2; ++team) {
                    std::string names;
                    for (size_t i = 0; i < own.size(); ++i) if (own[i]->team == team) names += (names.empty() ? "" : ", ") + menu_->player_name(int(i));
                    if (!names.empty()) s.text += (team ? " Red: " : " Blue: ") + names + ".";
                }
            } else {
                const auto best = std::min_element(own.begin(), own.end(), [](const Entry *a, const Entry *b) { return a->place < b->place; });
                s.head = menu_->player_name(int(best - own.begin())) + " wins";
                for (size_t i = 0; i < own.size(); ++i) s.text += (i ? ", " : "") + menu_->player_name(int(i)) + " " + ordinal(own[i]->place);
                s.text += ".";
            }
        } else if (me) {
            if (me->time_s >= 0) s.text = "Your time was " + clock_text(me->time_s) + ". ";
            if (me->best_lap_s >= 0) s.text += "Your best lap was " + clock_text(me->best_lap_s) + ". ";
            if (eve && me->eve_place > 0) s.text += std::string(board_.eve_final ? "You finished the Eve " : "You are ") + ordinal(me->eve_place) + (board_.eve_final ? "" : " in the Eve") + " with " + plural(me->eve_points, "point", "points") + ".";
        }
        Group g;
        if (eve) {
            g.items.push_back(line("next", board_.eve_final ? "Back to town" : "Next event", [this] { unified_results::answer(unified_results::Choice::Continue); fx_->close = true; }));
            g.items.push_back(line("points", points_ ? "Results" : "Standings", [this] { points_ = !points_; first_ = -1; }));
            if (!board_.eve_final) g.items.push_back(line("quit", "Quit Eve", [this] {
                open({.title = "Quit Eve?", .text = "You keep your points but miss the other events.",
                      .options = {{"Cancel", "", {}}, {"Quit Eve", "", [this] { unified_results::answer(unified_results::Choice::Restart); fx_->close = true; }, true}}, .back = "Cancel"});
            }, true));
            s.back = [this] { bump(-1, 0); };
        } else if (quick_eve::stage() != quick_eve::Stage::None) {
            const auto &e = quick_eve::now();
            if (!e.nights.empty() && me) {
                s.kicker = "Event " + std::to_string(e.nights.size()) + " of " + std::to_string(e.events.size()) + ", " + board_.event;
                s.text += plural(e.nights.back().points, "point", "points") + " for the Eve.";
            }
            const auto on = [this] { unified_results::hide(); menu_->back_to_pause(); };
            g.items.push_back(line("next", quick_eve::over() ? "Standings" : "Standings", on));
            if (unified_results::replay_allowed()) g.items.push_back(line("replay", "Replay", [] { unified_results::answer(unified_results::Choice::Replay); }));
            s.back = on;
        } else {
            g.items.push_back(line("again", "Race again", [this] { unified_results::hide(); send(CK::InstantRematch); fx_->close = true; }));
            if (unified_results::replay_allowed()) g.items.push_back(line("replay", "Replay", [] { unified_results::answer(unified_results::Choice::Replay); }));
            g.items.push_back(line("change", "Change race", [this] { unified_results::hide(); menu_->select_home_nav(2); }));
            g.items.push_back(line("home", "Home", [this] { unified_results::hide(); menu_->select_home_nav(0); }));
            s.back = [this] { unified_results::hide(); menu_->select_home_nav(2); };
        }
        s.columns = {{g}};
        standings(s, "Results", plural(int(board_.entries.size()), "car", "cars"), true);
        if (!eve) s.hints.push_back({Key::B, quick_eve::stage() != quick_eve::Stage::None ? "Standings" : "Quick Race"});
        return s;
    }

    // ---- an Eve outside Career ---------------------------------------------------------------------
    void leave_eve() {
        if (quick_eve::over()) { to_quick_race(); return; }
        open({.title = "Quit Eve?", .text = quick_eve::now().nights.empty() ? "It has not started." : "You lose your points.",
              .options = {{"Cancel", "", {}}, {"Quit Eve", "", [this] { to_quick_race(); }, true}}, .back = "Cancel"});
    }
    void to_quick_race() { quick_eve::leave(); sub_.clear(); menu_->select_home_nav(2); }
    Screen between() {
        const auto &e = quick_eve::now();
        const bool done = quick_eve::over();
        const std::string next = done ? "" : e.events[e.nights.size()];
        if (const std::string why = menu_->take_launch_error(); !why.empty()) open({.title = "The race did not start", .text = why, .options = {{"Close", "", {}}}});
        points_ = true;
        Screen s = list_page("eve");
        s.picture = play_ui::mode_picture(next, e.track);
        Group g;
        if (done) {
            const Entry *me = mine();
            s.kicker = "Eve finished, " + e.track;
            s.head = !me ? "Eve finished" : me->eve_place == 1 ? "You won the Eve" : "You finished " + ordinal(me->eve_place);
            if (me) s.text = plural(me->eve_points, "point", "points") + " from " + plural(int(e.events.size()), "event", "events") + ".";
            g.items = {line("again", "Play again", [this] { quick_eve::again(); choose("eve", "race"); fresh(); }), line("night", "My results", [this] { sub_ = "night"; }), line("done", "Back to Quick Race", [this] { to_quick_race(); })};
        } else {
            s.kicker = e.track + ", event " + std::to_string(e.nights.size() + 1) + " of " + std::to_string(e.events.size());
            s.head = next;
            s.text = play_ui::mode_about(next);
            g.items.push_back(line("race", "Race", [this, next] {
                if (still_closing()) return;
                eve_go_ = true;
                start_race(page_kit::upper(next), play_ui::mode_picture(next, quick_eve::now().track), quick_eve::now().track + ", event " + std::to_string(quick_eve::now().nights.size() + 1) + ".", next);
            }));
            g.items.push_back(line("skip", "Skip event", [this] {
                open({.title = "Skip event?", .text = "You get 0 points. The others still race.", .options = {{"Cancel", "", {}}, {"Skip", "", [this] { quick_eve::skip(); choose("eve", "race"); fresh(); }}}, .back = "Cancel"});
            }));
            if (!e.nights.empty()) g.items.push_back(line("night", "My results", [this] { sub_ = "night"; }));
            g.items.push_back(line("settings", "Settings", [this] { menu_->select_home_nav(5); }));
            g.items.push_back(line("leave", "Quit Eve", [this] { leave_eve(); }, true));
        }
        s.columns = {{g}};
        if (board_.entries.empty()) s.side = [this](const Box &b) {
            const auto &e = quick_eve::now();
            const float row = 14 + 40 * text_, head = 24 + tall(kAll);
            panel({b.x, b.y, b.w, head + row * float(e.events.size()) + 16}, "Events", e.nights.empty() ? "No points yet" : "Points show after the next race");
            for (size_t i = 0; i < e.events.size(); ++i) {
                const float y = b.y + head + row * (float(i) + 0.5f), at = i < e.nights.size() ? fit(kBody, b.x + b.w - 24, y, b.w * 0.25f, kGrey, "Skipped", 1) : 0;
                fit(kBody, b.x + 24, y, b.w - at - 80, i == e.nights.size() ? kAccent : i < e.nights.size() ? kGrey : kText, std::to_string(i + 1) + ".  " + e.events[i]);
            }
        };
        else standings(s, "Standings", "After event " + std::to_string(e.nights.size()) + " of " + std::to_string(e.events.size()), true);
        s.back = [this] { leave_eve(); };
        s.hints.push_back({Key::B, done ? "Quick Race" : "Quit Eve"});
        return s;
    }
    Screen my_night() {
        const auto &e = quick_eve::now();
        Screen s = list_page("night");
        s.picture = track_picture(e.track);
        const Entry *me = mine();
        s.kicker = "My results, " + e.track;
        s.head = plural(me ? me->eve_points : 0, "point", "points");
        if (e.best_lap > 0) s.text = "Your best lap was " + clock_text(e.best_lap) + ".";
        s.columns = {{Group{.items = {line("back", "Back", [this] { out(); })}}}};
        s.side = [this](const Box &b) {
            const auto &nights = quick_eve::now().nights;
            const float row = 14 + 40 * text_, head = 24 + tall(kAll);
            panel({b.x, b.y, b.w, head + row * float(nights.size()) + 16}, "Results", "");
            for (size_t i = 0; i < nights.size(); ++i) {
                const float y = b.y + head + row * (float(i) + 0.5f);
                const float pts = fit(kStrong, b.x + b.w - 24, y, b.w * 0.2f, kText, plural(nights[i].points, "point", "points"), 1);
                const float at = fit(kBody, b.x + b.w - 48 - pts, y, b.w * 0.25f, nights[i].place ? kGood : kGrey, nights[i].place ? ordinal(nights[i].place) : "Skipped", 1);
                fit(kBody, b.x + 24, y, b.w - pts - at - 110, kText, std::to_string(i + 1) + ".  " + nights[i].event);
            }
        };
        s.back = [this] { out(); };
        s.hints.push_back({Key::B, "Back"});
        return s;
    }

    // My own Eve: a track, and up to seven of its events in any order.
    std::string own_track() const {
        const auto all = menu_->tracks_with_events();
        const std::string &kept = menu_->cfg().own_eve_track;
        if (std::find(all.begin(), all.end(), kept) != all.end()) return kept;
        return std::find(all.begin(), all.end(), menu_->offline_track()) != all.end() ? menu_->offline_track() : all.empty() ? "" : all.front();
    }
    std::vector<std::string> own_events() const {  // only what the track still has
        const auto offered = menu_->events_on(own_track());
        auto kept = quick_eve::split(menu_->cfg().own_eve);
        std::erase_if(kept, [&](const std::string &e) { return std::find(offered.begin(), offered.end(), e) == offered.end(); });
        return kept;
    }
    void keep(const std::string &track, const std::vector<std::string> &events) {
        menu_->cfg().own_eve_track = track;
        menu_->cfg().own_eve = quick_eve::join(events);
        menu_->mark_dirty();
        fx_->save = true;
    }
    Screen own_eve() {
        Screen s;
        s.name = "myeve";
        s.title = "CUSTOM EVE";
        const std::string track = own_track();
        const auto events = own_events();
        Group g;
        g.items.push_back({.id = "track", .name = track, .note = "Track", .help = "Every event is on this track.", .picture = track_picture(track), .press = [this] { pick_event_ = -1; sub_ = "track"; }});
        for (int i = 0; i < int(events.size()); ++i) {
            Item it{.id = "event" + std::to_string(i), .name = std::to_string(i + 1) + ". " + events[size_t(i)], .note = "Event " + std::to_string(i + 1), .help = play_ui::mode_about(events[size_t(i)]), .picture = play_ui::mode_picture(events[size_t(i)], track)};
            it.press = [this, i] { pick_event_ = i; sub_ = "event"; };
            it.step = [this, i, track, events](int d) {
                const int to = i + d;
                if (to < 0 || to >= int(events.size())) { bump(d, 0); return; }
                auto now = events;
                std::swap(now[size_t(i)], now[size_t(to)]);
                keep(track, now);
                choose("myeve", "event" + std::to_string(to));
            };
            g.items.push_back(std::move(it));
        }
        if (int(events.size()) < quick_eve::kMostEvents) g.items.push_back({.id = "add", .name = "Add an event", .note = std::to_string(events.size()) + " of 7", .value = "+", .help = "Up to 7 events, in any order. You can add the same one twice.", .press = [this] { pick_event_ = quick_eve::kMostEvents; sub_ = "event"; }});
        if (events.empty()) s.start_on = "add";
        const Item *at = nullptr;
        s.columns = {{g}};
        at = chosen(s);
        const bool one = at && at->id.compare(0, 5, "event") == 0;
        const auto go = [this, track, events] {
            if (events.empty()) { sound_ = Sound::Error; say("Add at least one event first"); return; }
            sound_ = Sound::Select;
            quick_eve::begin(track, events);
        };
        s.hero = [events](const Item *it) {
            Words w{.kicker = "Custom Eve", .title = it ? it->name : "", .text = it ? it->help : "", .meta = plural(int(events.size()), "event", "events") + ". Saved for next time."};
            if (!events.empty()) { w.key = Key::Start; w.button = "Start Eve"; }
            return w;
        };
        s.on[Key::Start] = go;
        if (one) s.on[Key::X] = [this, track, events, i = std::atoi(at->id.c_str() + 5)] {
            auto now = events;
            if (i < 0 || i >= int(now.size())) return;
            say(now[size_t(i)] + " removed");
            now.erase(now.begin() + i);
            keep(track, now);
            sound_ = Sound::Back;
        };
        s.hints = {{Key::A, one ? "Change event" : at && at->id == "track" ? "Change track" : "Choose"}};
        if (one) { s.hints.push_back({Key::LT, "Move up or down"}); s.hints.push_back({Key::X, "Remove"}); }
        if (!events.empty()) s.hints.push_back({Key::Start, "Start Eve"});
        s.hints.push_back({Key::B, "Quick Race"});
        s.back = [this] { to_quick_race(); };
        return s;
    }
    Screen own_eve_pick() {
        const bool tracks = sub_ == "track";
        const std::string track = own_track();
        const auto events = own_events();
        Screen s;
        s.name = tracks ? "evetrack" : "eveevent";
        s.title = tracks ? "CHOOSE A TRACK" : "CHOOSE AN EVENT";
        Group g;
        const std::string now = tracks ? track : pick_event_ < int(events.size()) ? events[size_t(pick_event_)] : "";
        for (const std::string &n : tracks ? menu_->tracks_with_events() : menu_->events_on(track)) {
            Item it{.id = n, .name = n, .help = tracks ? plural(int(menu_->events_on(n).size()), "event", "events") + " to choose from. Events not on this track are removed." : play_ui::mode_about(n),
                    .picture = tracks ? track_picture(n) : play_ui::mode_picture(n, track)};
            it.ticked = n == now;
            it.press = [this, n, tracks, track, events] {
                auto list = events;
                if (!tracks) { if (pick_event_ < int(list.size())) list[size_t(pick_event_)] = n; else list.push_back(n); choose("myeve", "event" + std::to_string(std::min(pick_event_, int(list.size()) - 1))); }
                keep(tracks ? n : track, list);
                out();
            };
            g.items.push_back(std::move(it));
        }
        s.start_on = now;
        s.columns = {{g}};
        s.hero = [](const Item *it) { return Words{.kicker = "Custom Eve", .title = it ? it->name : "Nothing here yet", .text = it ? it->help : "The game is still loading. Try again soon.", .button = it ? "Choose" : ""}; };
        s.back = [this] { out(); };
        s.hints = {{Key::A, "Choose"}, {Key::B, "Back"}};
        return s;
    }

    // ---- Career ------------------------------------------------------------------------------------
    uint32_t car_number(const std::string &name) const { for (const auto &c : s_.car_catalog) if (c.model == name) return c.vehicle_num; return 0; }
    static std::string sum_of(const career_saves::Save &c) { return c.fresh ? "Not started yet" : "Ranked " + ordinal(career_saves::shown_rank(c)) + ", " + dollars(c.money); }
    bool still_closing() {  // the race that was left is still being put away
        if (s_.ee_state <= MainMenuState) return false;
        sound_ = Sound::Error;
        say("Please wait, the last race is closing");
        return true;
    }
    Screen career() {
        Screen s;
        s.name = "career";
        s.tabs = {"Home", "Career", "Quick Race", "Multiplayer", "Workshop", "Settings", "Cheats"};
        s.tab = 1;
        s.on_tab = [this](int to, int dir) { if (to == 1 + dir) menu_->step_nav(dir); else menu_->select_home_nav(to); };
        const auto c = career_saves::current();
        Group g{.title = "Start at"};
        for (const auto &p : kTown) {
            Item it;
            it.id = p.name; it.name = p.name; it.note = p.line; it.picture = p.picture; it.scene = true;
            it.press = [this, p] {
                if (!s_.catalog_ready || still_closing()) { if (!s_.catalog_ready) say("Please wait, the game is loading"); return; }
                go_ = p.place;
                start_race(p.name, p.picture, p.place == 2 ? "Opening the list of Eves." : "Loading the town.", "Career", p.place != 2);
            };
            g.items.push_back(std::move(it));
        }
        s.columns = {{g}};
        s.hero = [c](const Item *it) {
            return Words{.kicker = c.name, .title = it ? it->name : "Career", .text = it ? it->note + "." : "", .meta = c.fresh ? "A new Career: you start ranked 100th" : sum_of(c) + ", " + plural(c.cars, "car", "cars") + ", " + plural(c.eves, "Eve", "Eves") + " done",
                         .button = it && it->id == "Choose an Eve" ? "Choose an Eve" : "Start here", .also = {{Key::X, "Choose a save"}, {Key::Y, "New Career"}}};
        };
        s.on[Key::X] = [this] { come_from(1); sub_ = "saves"; choose("saves", career_saves::current().id); };
        s.on[Key::Y] = [this, c] {
            if (c.fresh) { say(c.name + " is already new. Choose where to start"); return; }
            open({.title = "Start a new Career?", .text = "It gets its own save. " + c.name + " stays as it is.",
                  .options = {{"Continue this Career", "", {}}, {"Start a new Career", "", [this] {
                      if (still_closing()) return;
                      std::string why;
                      if (career_saves::start_new(why)) say("New Career created. Autosave is on"); else { sound_ = Sound::Error; say(why); }
                  }}}, .back = "Continue"});
        };
        s.back = [this] { menu_->select_home_nav(0); };
        s.hints = {{Key::A, "Start here"}, {Key::X, "Choose a save"}, {Key::Y, "New Career"}, {Key::B, "Home"}};
        return s;
    }
    Screen saves() {
        Screen s;
        s.name = "saves";
        s.title = "CHOOSE A SAVE";
        Group g;
        const auto all = career_saves::list();
        for (size_t i = 0; i < all.size(); ++i) {
            const auto &c = all[i];
            Item it;
            it.id = c.id; it.name = c.name; it.note = sum_of(c); it.picture = kTown[i % std::size(kTown)].picture; it.scene = true; it.ticked = c.current;
            it.press = [this, c] {
                std::string why;
                if (!c.current && (still_closing() || !career_saves::load(c.id, why))) { if (!why.empty()) { sound_ = Sound::Error; say(why); } return; }
                say(c.name + " is loaded");
                out();
            };
            g.items.push_back(std::move(it));
        }
        if (online_career::is_active()) {
            Item dl;
            dl.id = "download_online_save";
            dl.name = "Download Save";
            dl.note = "Export verified online backup";
            dl.picture = kTown[0].picture;
            dl.scene = true;
            dl.press = [this] {
                const auto &prof = online_career::active_profile();
                const auto &camp = online_career::active_campaign();
                online_career::OnlineSaveEnvelope env{};
                env.campaign_id = camp.campaign_id.empty() ? "online" : camp.campaign_id;
                env.player_id = prof.player_id.empty() ? "local" : prof.player_id;
                env.save_seq = prof.save_seq;
                env.profile = prof;
                const std::string out_path = online_career::default_backup_path(
                    native_save::user_data_root(), env.campaign_id, env.save_seq);
                std::string sha, err;
                if (online_career::export_online_save_backup(env, out_path, sha, err)) {
                    say("Online save exported");
                } else {
                    sound_ = Sound::Error;
                    say(err.empty() ? "Export failed" : err);
                }
            };
            g.items.push_back(std::move(dl));
        }
        s.columns = {{g}};
        s.hero = [all](const Item *it) {
            for (const auto &c : all) if (it && c.id == it->id)
                return Words{.title = c.name, .text = c.fresh ? "Not started yet." : sum_of(c) + ". " + plural(c.cars, "car", "cars") + ", " + plural(c.eves, "Eve", "Eves") + " done.",
                             .meta = c.played ? "Last saved " + when(c.played) : "", .button = c.current ? "Keep this one" : "Load"};
            return Words{};
        };
        const auto at = [this]() -> const career_saves::Save * {
            const Screen now = page();  // chosen() points into it
            const Item *it = chosen(now);
            if (it) for (const auto &c : career_saves::list()) if (c.id == it->id) return &c;
            return nullptr;
        };
        s.on[Key::X] = [this, at] {
            const auto *c = at();
            std::string why;
            if (c && career_saves::copy(c->id, why)) say("Copied"); else { sound_ = Sound::Error; say(why.empty() ? "Copy failed" : why); }
        };
        s.on[Key::Y] = [this, at] { if (const auto *c = at()) ask_save(*c); };
        s.back = [this] { out(); };
        s.hints = {{Key::A, "Load"}, {Key::X, "Copy"}, {Key::Y, "Rename or delete"}, {Key::B, "Back"}};
        return s;
    }
    void ask_save(const career_saves::Save c) {
        open({.title = c.name, .options = {{"Back", "", {}},
              {"Rename", "", [this, c] { start_typing("Name this save", "Up to 20 letters.", c.name, 20, [this, c](const std::string &t) {
                  std::string why;
                  if (t.empty()) say("The name stays " + c.name);
                  else if (!career_saves::rename(c.id, t, why)) { sound_ = Sound::Error; say(why); }
              }); }},
              {"Delete", "", [this, c] {
                  if (career_saves::list().size() < 2) { say("You cannot delete your only save"); return; }
                  open({.title = "Delete " + c.name + "?", .text = "You cannot undo this.", .options = {{"Cancel", "", {}}, {"Delete", "", [this, c] {
                      std::string why;
                      if (c.current && still_closing()) return;
                      if (career_saves::remove(c.id, why)) say("Deleted"); else { sound_ = Sound::Error; say(why); }
                  }, true}}, .back = "Cancel"});
              }, true}}, .back = "Back"});
    }

    // ---- Choose an Eve, which car ------------------------------------------------------------------
    Screen pick() {
        if (unified_results::eve_pick_active()) pick_ = unified_results::eve_pick_screen();
        Screen s;
        s.name = "pick/" + pick_.title;
        s.title = pick_.title;
        Group g;
        for (const auto &o : pick_.options) {
            Item it;
            it.id = std::to_string(o.id); it.name = o.name; it.note = o.value; it.help = o.help; it.car = o.car;
            if (o.car) it.model = o.name, it.garage = o.id;
            if (!o.track.empty()) it.picture = track_picture(o.track);
            if (it.picture.empty() && !it.car) it.picture = "menu:Kenyon", it.scene = true;
            it.ticked = o.now;
            it.press = [this, id = o.id] { unified_results::eve_pick_answer(id); };
            g.items.push_back(std::move(it));
        }
        if (pick_.start >= 0 && pick_.start < int(g.items.size())) s.start_on = g.items[size_t(pick_.start)].id;
        const bool none = g.items.empty();
        if (none) s.kind = Screen::Kind::Words, s.picture = "menu:Kenyon";
        else s.columns = {{g}};
        const auto &c = career_saves::current();
        s.hero = [this, none, c](const Item *it) {
            if (none) return Words{.kicker = c.name, .title = "All Eves finished", .text = pick_.note, .key = Key::B, .button = "Back to town"};
            return Words{.kicker = c.name + ", ranked " + ordinal(career_saves::rank()), .title = it ? it->name : "", .text = it ? it->help : "", .button = pick_.cars ? "Choose car" : "Start Eve"};
        };
        s.back = [] { unified_results::eve_pick_answer(-1); };
        if (!none) s.hints = {{Key::A, pick_.cars ? "Choose car" : "Start Eve"}};
        s.hints.push_back({Key::B, pick_.cars ? "Back" : "Back to town"});
        return s;
    }

    // ---- the first start ---------------------------------------------------------------------------
    void finish_first() { sound_ = Sound::Select; menu_->select_home_nav(0); saved(); }
    Screen first_start() {
        Screen s = lines("first", "WELCOME");
        s.picture = "menu:Dundas";
        Config &c = cfg();
        Group read{.title = "Is this easy to read?"}, pad{.title = "Controller and sound"};
        read.items = {range("text", "Text size", "Makes all text bigger.", c.text_size, 100, 200, 10, percent),
                      on_off("contrast", "High contrast", "Black background, white borders, yellow selection.", c.high_contrast),
                      on_off("less", "Less movement", "Turns off sliding, zooming and fading.", c.less_movement)};
        Item it = action("pad", "Player 1", "Your controller. Change its buttons in Settings, Controls.", {}, menu_->host().device[0].empty() || menu_->host().device[0] == "None" ? "Keyboard" : menu_->host().device[0]);
        pad.items = {it, range("volume", "Volume", "Turns all sound up or down together.", c.volume, 0, 100, 5, percent, [this] { if (fx_) fx_->audio = true; }),
                     action("continue", "Continue", "Go to Home. You can change this later in Settings.", [this] { finish_first(); })};
        s.columns = {{read}, {pad}};
        s.back = [this] { bump(-1, 0); };
        foot(s);
        s.hints.pop_back();
        s.on[Key::Start] = [this] { finish_first(); };
        s.hints.push_back({Key::Start, "Continue"});
        return s;
    }

    Screen ask_play_stats() {
        const auto answer = [this](int a) { sound_ = Sound::Select; cfg().play_stats = a; saved(); };
        Screen s = list_page("ask_stats");
        s.picture = "menu:Dundas";
        s.head = "Share play statistics?";
        s.text = "This sends what you play and for how long, how online, Career and mods go, and how the game runs on your computer. Never your name, chat or lobby codes.";
        Group g;
        g.items = {line("stats_yes", "Share", [answer] { answer(1); }), line("stats_no", "No thanks", [answer] { answer(2); })};
        s.columns = {{g}};
        s.start_on = "stats_no";  // a second press on Continue is not a yes
        s.back = [answer] { answer(2); };
        s.hints = {{Key::A, "Select"}, {Key::B, "No thanks"}};
        return s;
    }

    // ---- a lost controller -------------------------------------------------------------------------
    Screen lost_pad() {
        Screen s = list_page("lost");
        const int seat = menu_->lost_seat();
        s.over_race = true;
        s.kicker = "The race is paused";
        s.head = menu_->player_name(seat);
        s.text = "Controller disconnected. Reconnect it to continue the race. Or press " + place(cfg().menu_pad[MENU_ACCEPT]) + " on another controller to use that one.";
        Group g;
        g.items.push_back(line("wait", "Waiting for controller", [this] { say("The race continues when it reconnects"); }));
        if (menu_->keyboard_can_drive(seat)) g.items.push_back(line("keyboard", "Use keyboard", [this] { menu_->keyboard_takes_lost_seat(*fx_); }));
        g.items.push_back(line("without", "Drop player " + std::to_string(seat + 1), [this] { menu_->go_on_without_lost_seat(*fx_); }, true));
        s.columns = {{g}};
        s.back = [this] { bump(-1, 0); };
        return s;
    }

    // ---- faults ------------------------------------------------------------------
    Screen fault() {
        Screen s = list_page("fault");
        s.picture = "menu:Home";
        s.kicker = "Something went wrong";
        s.head = menu_->error_title();
        s.text = menu_->error_message();
        Group g;
        if (menu_->error_is_fatal()) g.items.push_back(line("quit", "Restart game", [this] { menu_->press("quit", *fx_); }));
        else {
            g.items.push_back(line("retry", "Try again", [this] { menu_->press("retry", *fx_); }));
            g.items.push_back(line("quit", "Close the game", [this] {
                open({.title = "Close the game?", .options = {{"Cancel", "", {}}, {"Close", "", [this] { menu_->press("quit", *fx_); }, true}}, .back = "Cancel"});
            }, true));
        }
        s.columns = {{g}};
        s.back = [this] { bump(-1, 0); };
        return s;
    }

    game_frontend::Snapshot s_;
    Show show_ = Show::Career;
    std::string sub_;
    int go_ = -1, waited_ = 0;
    RaceResults board_;
    float seen_at_ = -9;
    int first_ = -1, from_row_ = 0, fits_ = 12;  // first_: the page the player turned to, -1 none yet
    bool points_ = false;
    unified_results::PickScreen pick_;
    bool eve_go_ = false;   // the next event starts when its picture has stood for a moment
    int pick_event_ = -1;   // My own Eve: the event being swapped; past the end adds one
};

// "OUTSIDE SAFE ZONE!" reads as "Outside safe zone!".
std::string calm(std::string t) {
    if (const size_t at = t.find("\xe2\x80\x94"); at != std::string::npos) t = t.substr(0, at ? at - 1 : 0) + "." + t.substr(at + 3);
    if (std::any_of(t.begin(), t.end(), [](unsigned char c) { return std::islower(c); })) return t;
    bool first = true;
    for (char &c : t) { if (std::isalpha(uint8_t(c))) { if (!first) c = char(std::tolower(uint8_t(c))); first = false; } else if (c == '.' || c == '!') first = true; }
    return t;
}
class LabelKit final : page_kit::Kit {
  public:
    LabelKit &on(ImDrawList *dl, float w, float h) {
        dl_ = dl;
        size({.w = w, .h = h, .text = float(std::clamp(g_config.text_size, 100, 200)) / 100, .contrast = g_config.high_contrast, .still = g_config.less_movement});
        return *this;
    }
    void line(const std::string &words) {
        const float most = W_ * 0.7f, tw = wide(kStrong, words), z = std::min(1.0f, most / std::max(1.0f, tw)), bw = tw * z + 56, bh = tall(kStrong) + 20;
        plate((W_ - bw) * 0.5f, 28, bw, bh, kEdge);
        put(kStrong, (W_ - tw * z) * 0.5f, 38, kText, words, {}, z);
    }
    void ending(const Ending &e) {
        if (!e.head.empty()) draw({.head = e.head, .value = e.value, .notes = e.note.empty() ? std::vector<std::string>{} : std::vector<std::string>{e.note}, .alarm = e.alarm});
        if (e.button.empty()) return;
        frame_.glyphs = e.glyphs;
        frame_.pad = g_config.menu_pad;
        std::vector<std::pair<page_kit::Key, std::string>> all{{page_kit::Key::A, e.button}};
        if (!e.camera.empty()) all.push_back({page_kit::Key::X, e.camera});
        if (!e.fly.empty()) all.push_back({page_kit::Key::Y, e.fly});
        float bw = 48 - 32;
        for (const auto &[key, word] : all) bw += glyph_width(key) + 12 + wide(kStrong, word) + 32;
        const float bh = tall(kStrong) + 20;
        float x = e.right > 0 ? (e.right - ox_) / u_ - bw : (W_ - bw) * 0.5f;
        const float y = e.bottom > 0 ? (e.bottom - oy_) / u_ - bh : 1048 - bh;
        plate(x, y, bw, bh, kEdge);
        x += 24;
        for (const auto &[key, word] : all) {
            x += glyph(key, x, y + bh * 0.5f) + 12;
            x += put(kStrong, x, y + 10, kText, word) + 32;
        }
    }
    void speakers(const std::vector<std::string> &names) {
        float y = 150;
        for (const auto &n : names) {
            const float bh = tall(kStrong) + 18, bw = wide(kStrong, n) + 84;
            plate(32, y, bw, bh, kGood);
            for (int i = 0; i < 3; ++i) {  // a voice: three bars that move
                const float tall_one = (still_ ? 0.6f : 0.35f + 0.65f * std::fabs(std::sin(float(ImGui::GetTime()) * (5 + float(i)) + float(i)))) * bh * 0.5f;
                dl_->AddRectFilled(P(50 + float(i) * 11, y + (bh - tall_one) * 0.5f), P(57 + float(i) * 11, y + (bh + tall_one) * 0.5f), kGood, 3 * u_);
            }
            put(kStrong, 94, y + 9, kText, n);
            y += bh + 8;
        }
    }
    // The newest at the bottom, over the lower left corner. `typed`: what is being written, nullptr = nothing.
    void chat(const std::vector<Said> &lines, const std::string *typed) {
        const float room = W_ * 0.36f, row = tall(kBody) + 12;
        float y = 1048;
        if (typed) {
            y -= row + 14;
            plate(32, y, room, row + 8, kAccent);
            std::string t = *typed;   // the end always shows
            while (t.size() > 1 && wide(kBody, t) > room - 60) t.erase(t.begin());
            const float used = t.empty() ? 0 : put(kBody, 50, y + 10, kText, t);
            if (t.empty()) put(kBody, 58, y + 10, kGrey, "Enter to send");
            if (std::fmod(float(ImGui::GetTime()), 1.0f) < 0.5f || still_) dl_->AddRectFilled(P(52 + used, y + 8), P(55 + used, y + row), kAccent);
        }
        for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
            const float name = it->name.empty() ? 0 : wide(kStrong, it->name) + 12;
            const auto words = crisp::wrap(kBody, it->text, std::max(120.0f, room - 36 - name) * u_, 2);
            float w = 0;
            for (const auto &l : words) w = std::max(w, wide(kBody, l));
            const float h = tall(kBody) * float(std::max<size_t>(1, words.size())) + 8;
            y -= h + 5;
            if (y < 420) break;
            const auto col = [&](ImU32 c) { return crisp::alpha(c, still_ ? 1 : it->strong); };
            dl_->AddRectFilled(P(32, y), P(32 + 36 + name + w, y + h), col(rgb(0x0d0f12, contrast_ ? 255 : 190)), 8 * u_);
            if (name > 0) put(kStrong, 50, y + 3, col(it->mine ? kAccent : contrast_ ? kText : rgb(0xffc48a)), it->name);
            float ly = y + 4;
            for (const auto &l : words) { put(kBody, 50 + name, ly, col(it->name.empty() && !contrast_ ? rgb(0xc6ccd6) : kText), l); ly += tall(kBody); }
        }
    }
    void frame_rate(const std::string &words, float right, float top) {
        const float bw = wide(kBody, words) + 28, bh = tall(kBody) + 10, x = W_ + ox_ / u_ - right / u_ - bw - 16, y = top / u_ + 14;
        plate(x, y, bw, bh, 0);
        put(kBody, x + 14, y + 5, kText, words);
    }
    Area status(const std::string &words, float progress, const std::string &button, float mx, float my) {
        const float tw = wide(kStrong, words), aw = button.empty() ? 0 : wide(kStrong, button) + 40, bw = tw + 48 + (aw > 0 ? aw + 20 : 0), bh = tall(kStrong) + (progress >= 0 ? 38 : 26);
        plate(28, 28, bw, bh, button.empty() ? kEdge : kBad);
        put(kStrong, 52, 41, kText, words);
        if (progress >= 0) {
            dl_->AddRectFilled(P(52, 28 + bh - 16), P(52 + tw, 28 + bh - 10), kEdge, 3 * u_);
            dl_->AddRectFilled(P(52, 28 + bh - 16), P(52 + tw * std::clamp(progress, 0.0f, 1.0f), 28 + bh - 10), kAccent, 3 * u_);
        }
        if (button.empty()) return {};
        const ImVec2 a = P(72 + tw, 34), b = P(72 + tw + aw, 22 + bh);
        const Area at{a.x, a.y, b.x, b.y};
        dl_->AddRectFilled(a, b, at.contains(mx, my) ? rgb(0xffc48a) : kAccent, 8 * u_);
        put(kStrong, 92 + tw, 41, rgb(0x0d0f12), button);
        return at;
    }
    void draw(const Label &l) {
        std::string notes;
        for (const auto &n : l.notes) notes += (notes.empty() ? "" : "   ") + n;
        const float gap = l.head.empty() || l.value.empty() ? 0 : 22;
        float a = wide(kAll, l.head), v = wide(kAll, l.value), n = wide(kBody, notes), z = 1;
        const float most = W_ * 0.44f, need = std::max(a + gap + v, n);
        if (need > most) z = std::max(0.7f, most / need);
        const float bw = std::max(a + gap + v, n) * z + 56, bh = 14 + tall(kAll) * z + (notes.empty() ? 6 : tall(kBody) * z + 10), x = (W_ - bw) * 0.5f;
        float y = 28;
        plate(x, y, bw, bh, l.alarm ? rgb(0xff9c8e) : kEdge);
        const float hx = (W_ - (a + gap + v) * z) * 0.5f;
        put(kAll, hx, y + 8, kText, l.head, {}, z);
        put(kAll, hx + (a + gap) * z, y + 8, l.alarm ? kBad : kAccent, l.value, {}, z);
        if (!notes.empty()) put(kBody, (W_ - n * z) * 0.5f, y + 8 + tall(kAll) * z, contrast_ ? kText : rgb(0xdfe4eb), notes, {}, z);
        y += bh + 12;
        for (const auto &[words, danger] : l.warnings) {
            const std::string t = calm(words);
            const float tw = wide(kStrong, t), tz = std::min(1.0f, W_ * 0.6f / std::max(1.0f, tw)), hh = tall(kStrong) + 18;
            dl_->AddRectFilled(P((W_ - tw * tz) * 0.5f - 24, y), P((W_ + tw * tz) * 0.5f + 24, y + hh), danger ? rgb(0x8c1f18, contrast_ ? 255 : 235) : rgb(0x1f5a34, contrast_ ? 255 : 235), 8 * u_);
            put(kStrong, (W_ - tw * tz) * 0.5f, y + 9, kText, t, {}, tz);
            y += hh + 8;
        }
    }
  private:
    void plate(float x, float y, float w, float h, ImU32 edge) {
        dl_->AddRectFilled(P(x, y), P(x + w, y + h), rgb(0x0d0f12, contrast_ ? 255 : 215), 10 * u_);
        if (edge || contrast_) dl_->AddRect(P(x, y), P(x + w, y + h), contrast_ ? kText : edge, 10 * u_, 0, 2 * u_);
    }
};
LabelKit &kit(ImDrawList *dl, float w, float h) { static LabelKit k; return k.on(dl, w, h); }
}  // namespace

std::unique_ptr<frontend::HubPage> create() { return std::make_unique<RacePages>(); }

void draw_label(ImDrawList *dl, float w, float h, const Label &label) {
    if (!label.head.empty() || !label.value.empty() || !label.notes.empty() || !label.warnings.empty()) kit(dl, w, h).draw(label);
}
void draw_ending(ImDrawList *dl, float w, float h, const Ending &e) { kit(dl, w, h).ending(e); }
void draw_line(ImDrawList *dl, float w, float h, const std::string &words) { kit(dl, w, h).line(words); }
void draw_speakers(ImDrawList *dl, float w, float h, const std::vector<std::string> &names) { kit(dl, w, h).speakers(names); }
void draw_chat(ImDrawList *dl, float w, float h, const std::vector<Said> &lines, const std::string *typed) { kit(dl, w, h).chat(lines, typed); }
void draw_frame_rate(ImDrawList *dl, float w, float h, const std::string &words, float right, float top) { kit(dl, w, h).frame_rate(words, right, top); }
Area draw_status(ImDrawList *dl, float w, float h, const std::string &words, float progress, const std::string &button, float mx, float my) { return kit(dl, w, h).status(words, progress, button, mx, my); }
}  // namespace race_screens
