// quick_eve.cpp - see quick_eve.h.
#include "quick_eve.h"

#include <algorithm>
#include <random>

namespace quick_eve {
namespace {

using unified_results::Entry;
Stage g_stage = Stage::None;
Eve g_eve;
int g_owed = 0;  // events skipped before anyone knew who is driving: the first race settles them
std::mt19937 &dice() { static std::mt19937 d{std::random_device{}()}; return d; }

void rank() {
    auto &t = g_eve.table;
    std::stable_sort(t.begin(), t.end(), [](const Entry &a, const Entry &b) { return a.eve_points != b.eve_points ? a.eve_points > b.eve_points : a.place > b.place; });
    for (size_t i = 0; i < t.size(); ++i) t[i].eve_place = i && t[i].eve_points == t[i - 1].eve_points ? t[i - 1].eve_place : int(i) + 1;
}
// An event the player did not drive: the others finish it in any order.
void without_player() {
    std::vector<Entry *> field;
    for (Entry &e : g_eve.table) { e.place = 0; if (!e.local) field.push_back(&e); }
    std::shuffle(field.begin(), field.end(), dice());
    for (size_t i = 0; i < field.size(); ++i) { field[i]->place = points_for(int(i) + 1); field[i]->eve_points += field[i]->place; }
}
void done(int place, int points) {
    g_eve.nights.push_back({g_eve.events[g_eve.nights.size()], place, points});
    g_stage = Stage::Between;
}

}  // namespace

Stage stage() { return g_stage; }
const Eve &now() { return g_eve; }
bool over() { return g_eve.nights.size() >= g_eve.events.size(); }

int points_for(int place) {
    static constexpr int kTop[] = {100, 85, 75, 67, 60, 54, 48, 43, 38, 34, 30, 27};
    return place < 1 ? 0 : place <= 12 ? kTop[place - 1] : std::max(1, 38 - place);
}

void build() { g_stage = Stage::Build; }
void begin(std::string track, std::vector<std::string> events) {
    if (events.empty()) return;
    if (int(events.size()) > kMostEvents) events.resize(kMostEvents);
    g_eve = {};
    g_owed = 0;
    g_eve.track = std::move(track);
    g_eve.events = std::move(events);
    g_stage = Stage::Between;
}
void again() { begin(g_eve.track, g_eve.events); }
void racing() { if (g_stage == Stage::Between && !over()) g_stage = Stage::Racing; }
void not_started() { if (g_stage == Stage::Racing) g_stage = Stage::Between; }
void leave() { g_stage = Stage::None; g_eve = {}; }

// Grid slots shift whenever an event's car count changes (PS2 puts humans at the end, or slot 0 in Chain Race).
// Key Eve standings by stable group ordinal: local seats 0..3, AI drivers 1000+ai_index.
int stable_id(const std::vector<Entry> &entries, const Entry &e) {
    int ord = 0;
    for (const Entry &o : entries)
        if (o.local == e.local && o.slot < e.slot) ++ord;
    return e.local ? ord : (1000 + ord);
}

void took(const unified_results::RaceResults &r) {
    if (g_stage != Stage::Racing || over()) return;
    int place = 0, points = 0;
    if (g_eve.table.empty()) {
        for (Entry e : r.entries) {
            e.slot = stable_id(r.entries, e);
            e.eve_points = 0;
            g_eve.table.push_back(std::move(e));
        }
        for (; g_owed > 0; --g_owed) without_player();
    }
    for (Entry &e : g_eve.table) e.place = 0;
    for (const Entry &e : r.entries) {
        const int id = stable_id(r.entries, e);
        auto at = std::find_if(g_eve.table.begin(), g_eve.table.end(), [&](const Entry &t) { return t.slot == id; });
        if (at == g_eve.table.end()) {
            Entry added = e;
            added.slot = id;
            added.eve_points = 0;
            g_eve.table.push_back(std::move(added));
            at = g_eve.table.end() - 1;
        }
        at->local = e.local;
        at->place = points_for(e.place);
        at->eve_points += at->place;
        if (e.local && !place) {
            place = e.place;
            points = at->place;
            if (e.best_lap_s > 0 && (g_eve.best_lap < 0 || e.best_lap_s < g_eve.best_lap)) g_eve.best_lap = e.best_lap_s;
        }
    }
    rank();
    done(place, points);
}
void same_names(unified_results::RaceResults &r) {
    if (g_stage == Stage::None) return;
    for (Entry &e : r.entries) {
        const int id = stable_id(r.entries, e);
        for (const Entry &t : g_eve.table) if (t.slot == id) { e.driver = t.driver; break; }
    }
}
void skip() {
    if (g_stage != Stage::Between || over()) return;
    if (g_eve.table.empty()) ++g_owed;
    else without_player();
    rank();
    done(0, 0);
}

std::vector<std::string> mix(std::vector<std::string> offered, int count) {
    std::vector<std::string> out;
    if (offered.empty()) return out;
    while (int(out.size()) < count) {
        std::shuffle(offered.begin(), offered.end(), dice());
        if (!out.empty() && offered.size() > 1 && offered.front() == out.back()) std::swap(offered.front(), offered.back());
        for (const auto &e : offered) if (int(out.size()) < count) out.push_back(e);
    }
    return out;
}
std::vector<std::string> split(const std::string &kept) {
    std::vector<std::string> out;
    for (size_t at = 0; at < kept.size() && int(out.size()) < kMostEvents;) {
        const size_t end = std::min(kept.find('|', at), kept.size());
        if (end > at) out.push_back(kept.substr(at, end - at));
        at = end + 1;
    }
    return out;
}
std::string join(const std::vector<std::string> &events) {
    std::string out;
    for (const auto &e : events) out += (out.empty() ? "" : "|") + e;
    return out;
}

}  // namespace quick_eve
