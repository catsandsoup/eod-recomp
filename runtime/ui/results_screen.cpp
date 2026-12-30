// results_screen.cpp - state and input of the Unified UI results view (see results_screen.h).
#include "results_screen.h"

#include <algorithm>
#include <cmath>
#include <mutex>

#include "frontend.h"

namespace unified_results {
namespace {
std::mutex g_mtx;
bool g_active = false;
RaceResults g_results;
int g_scroll = 0, g_focus = 0, g_visible = 12;
Choice g_choice = Choice::None;

void keep_focus_visible() {
    const int n = (int)g_results.entries.size();
    g_focus = std::clamp(g_focus, 0, std::max(0, n - 1));
    if (g_focus < g_scroll) g_scroll = g_focus;
    if (g_focus >= g_scroll + g_visible) g_scroll = g_focus - g_visible + 1;
    g_scroll = std::clamp(g_scroll, 0, std::max(0, n - g_visible));
}
}  // namespace

std::string ordinal(int n) {
    const int t = n % 100, u = n % 10;
    const char *suffix = (t >= 11 && t <= 13) ? "th" : u == 1 ? "st" : u == 2 ? "nd" : u == 3 ? "rd" : "th";
    return std::to_string(n) + suffix;
}

void show(const RaceResults &results) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_results = results;
    std::stable_sort(g_results.entries.begin(), g_results.entries.end(),
                     [](const Entry &a, const Entry &b) { return a.place < b.place; });
    g_active = true;
    g_choice = Choice::None;
    // Open on the local player's row, centred.
    g_focus = 0;
    for (size_t i = 0; i < g_results.entries.size(); ++i)
        if (g_results.entries[i].local) { g_focus = (int)i; break; }
    g_scroll = g_focus - g_visible / 2;
    keep_focus_visible();
}

namespace {
bool g_pick_closing = false, g_pick_active = false, g_pick_open_req = false, g_pick_answered = false;
int g_pick_answer = -1;
PickScreen g_pick;
}  // namespace

void eve_pick_open(const PickScreen &screen) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_pick = screen;
    g_pick_active = g_pick_open_req = true;
    g_pick_answered = g_pick_closing = false;
    g_pick_answer = -1;
}
namespace { Replay g_replay; std::vector<Replay::Command> g_replay_asked; bool g_replay_allowed = false; }
bool eve_pick_active() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_pick_active;
}
bool eve_pick_take_open() {
    std::lock_guard<std::mutex> lk(g_mtx);
    const bool r = g_pick_open_req;
    g_pick_open_req = false;
    return r;
}
PickScreen eve_pick_screen() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_pick;
}
void eve_pick_answer(int eve) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (!g_pick_active) return;
    g_pick_active = g_pick_open_req = false;
    g_pick_answered = true;
    g_pick_answer = eve;
    g_pick_closing = eve != -2;  // -2: the menu is closed already
}
bool eve_pick_closing() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_pick_closing;
}
void eve_pick_closed() {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_pick_closing = false;
}
bool eve_pick_take(int &eve) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (!g_pick_answered) return false;
    g_pick_answered = false;
    eve = g_pick_answer;
    return true;
}

Replay replay() { std::lock_guard<std::mutex> lk(g_mtx); return g_replay; }
void replay_do(Replay::Command c) { std::lock_guard<std::mutex> lk(g_mtx); if (g_replay.on && g_replay_asked.size() < 8) g_replay_asked.push_back(c); }
void replay_begin() { std::lock_guard<std::mutex> lk(g_mtx); g_replay = {.on = true, .playing = true}; g_replay_asked.clear(); }
Replay::Command replay_take() {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (g_replay_asked.empty()) return Replay::Command::None;
    const auto c = g_replay_asked.front();
    g_replay_asked.erase(g_replay_asked.begin());
    return c;
}
void replay_say(const Replay &now) { std::lock_guard<std::mutex> lk(g_mtx); g_replay = now; }
void replay_end() { std::lock_guard<std::mutex> lk(g_mtx); g_replay = {}; }
void allow_replay(bool on) { std::lock_guard<std::mutex> lk(g_mtx); g_replay_allowed = on; }
bool replay_allowed() { std::lock_guard<std::mutex> lk(g_mtx); return g_replay_allowed; }

void hide() {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_active = false;
}

bool active() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_active;
}

bool game_owned() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_results.eve_events > 0;
}

void answer(Choice c) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (!g_active) return;
    g_choice = c;
    g_active = false;
    // The replay counts as on from here: with neither page the menu would show Home and hold the game.
    if (c == Choice::Replay) { g_replay = {.on = true, .playing = true}; g_replay_asked.clear(); }
}

Choice take_choice() {
    std::lock_guard<std::mutex> lk(g_mtx);
    const Choice c = g_choice;
    g_choice = Choice::None;
    return c;
}

void update(const frontend::Input &in) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (!g_active) return;
    if (in.dy) g_focus += in.dy;
    if (in.page) g_focus += in.page * g_visible;
    if (in.wheel != 0.0f) g_focus -= (int)std::lround(in.wheel * 3.0f);
    keep_focus_visible();
    if (in.accept || in.back) { g_choice = Choice::Continue; g_active = false; }
    else if (in.reset && !g_results.eve_final) { g_choice = Choice::Restart; g_active = false; }
}

bool view(View &out) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (!g_active) return false;
    out.results = g_results;
    out.scroll = g_scroll;
    out.focus = g_focus;
    return true;
}

void set_scroll(int first_visible, int visible_rows) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_visible = std::max(1, visible_rows);
    g_scroll = first_visible;
    keep_focus_visible();
}

}  // namespace unified_results
