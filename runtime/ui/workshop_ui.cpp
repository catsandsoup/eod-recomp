// workshop_ui.cpp - see workshop_ui.h.
#include "workshop_ui.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <functional>
#include <map>
#include <set>

#include "../../src/workshop_service.h"
#include "page_kit.h"

namespace workshop_ui {
namespace {

using namespace page_kit;
using eod::mods::Kind;
using workshop::Item;
using workshop::Snapshot;
using workshop::State;
using workshop::Status;

enum { Discover, Tracks, Cars, Paint, Textures, Mine, TabCount };
const char *const kTabs[TabCount] = {"Discover", "Tracks", "Cars", "Paint", "Textures", "My Mods"};

// The same number everywhere: the download's size, or what is on disk for mods that came from elsewhere.
uint64_t one_size(const Item &i) { return i.size() ? i.size() : i.local_size; }
std::string size_text(uint64_t bytes) {
    char buf[32];
    if (bytes >= 1'000'000'000) std::snprintf(buf, sizeof buf, "%.1f GB", double(bytes) / 1e9);
    else std::snprintf(buf, sizeof buf, "%llu MB", (unsigned long long)std::max<uint64_t>(1, (bytes + 500'000) / 1'000'000));
    return buf;
}
std::string count_text(size_t n, const char *one, const char *many) { return std::to_string(n) + " " + (n == 1 ? one : many); }
const char *kind_text(Kind k) {
    switch (k) {
    case Kind::Track: return "Track";
    case Kind::Car: return "Car";
    case Kind::Skin: return "Paint";
    case Kind::Texture: return "Texture pack";
    case Kind::Music: return "Music";
    case Kind::Audio: return "Sounds";
    case Kind::Mode: return "Game mode";
    case Kind::Interface: return "Menu style";
    default: return "Mod";
    }
}

struct Cell { std::string id; int collection = -1; bool retry = false; };
struct Row { std::string title, note; std::vector<Cell> cells; };
class Workshop final : public frontend::Page, page_kit::Kit {
  public:
    Workshop(std::string version, std::string (*track_of)(const std::string &)) : version_(std::move(version)), track_of_(track_of) {}

    void enter(int from) override {
        tick();
        workshop::service().start(version_);
        workshop::service().refresh();
        if (from > 0) tab_ = Discover;
        if (from < 0) tab_ = Mine;
        dialog_ = {};
        dialog_open_ = false;
        selecting_ = false;
        racing_ = false;
        armed_.clear();
        built_ = 0;
        rebuild(true);
    }

    Go update(const Input &given, Sound &sound, bool in_lobby) override {
        const Input in = settle(given);
        tick();
        in_lobby_ = in_lobby;
        sound_ = Sound::None;
        go_ = Go::Stay;
        sync();
        if (racing_) {
            if (now_ - race_t_ > 0.45f) { racing_ = false; go_ = Go::Race; }
        } else if (dialog_open_) dialog_input(in);
        else main_input(in);
        sound = sound_;
        return go_;
    }

    const std::string &track() const override { return track_; }
    void draw(ImDrawList *dl, const frontend::Page::Frame &f) override;
    void prepare(const frontend::Page::Frame &f) override { size(f); }

  private:
    // ---- model ---------------------------------------------------------------------------------
    const Item *item(const std::string &id) const { return snap_->find(id); }
    Status status(const std::string &id) const { return snap_->of(id); }
    const Cell *current() const {
        const auto &p = pos_[size_t(tab_)];
        return p[0] < int(rows_.size()) && p[1] < int(rows_[size_t(p[0])].cells.size()) ? &rows_[size_t(p[0])].cells[size_t(p[1])] : nullptr;
    }
    static bool owned(State s) { return s == State::Installed || s == State::Off; }

    void sync() {
        const uint64_t rev = workshop::service().revision();
        if (rev != built_) rebuild(false);
        else snap_ = workshop::service().snapshot();  // download progress moves without a new revision
        for (const auto &[id, s] : snap_->status) {
            const auto was = seen_.find(id);
            if (was != seen_.end() && was->second == State::Downloading && s.state != State::Downloading) finished(id, s);
            if (was == seen_.end() || was->second != s.state) seen_[id] = s.state;
        }
        // "Race when ready": the track is installed and the game has listed it
        if (!armed_.empty() && status(armed_).state == State::Installed) {
            const std::string name = track_of_(armed_);
            const Cell *c = current();
            const bool here = !dialog_open_ && !selecting_ && c && c->id == armed_;
            if (!name.empty() && now_ - flag_[armed_] > 0.52f) {
                if (here && !in_lobby_) race(armed_);
                else if (const Item *i = item(armed_)) say(i->title + " is ready to race");
                armed_.clear();
            }
        }
    }
    void finished(const std::string &id, const Status &s) {
        const Item *i = item(id);
        if (!i) return;
        if (owned(s.state)) {
            flag_[id] = now_;
            sound_ = Sound::Select;
            if (armed_ != id) say("Installed: " + i->title);
        } else if (s.state == State::Failed) {
            sound_ = Sound::Error;
            say("Didn't install: " + i->title);
            if (armed_ == id) armed_.clear();
        }
    }

    void rebuild(bool fresh) {
        const Cell *c = current();
        const std::string keep = c ? c->id : "";
        const int keep_collection = c ? c->collection : -1;
        built_ = workshop::service().revision();
        snap_ = workshop::service().snapshot();
        if (fresh) seen_.clear();
        rows_.clear();
        const size_t cols = size_t(cols_);
        const auto pick = [&](auto want) { std::vector<const Item *> v; for (const Item &i : snap_->items) if (want(i)) v.push_back(&i); return v; };
        const auto newest_first = [](const Item *a, const Item *b) { return a->updated > b->updated; };
        const auto add = [&](std::string title, std::string note, const std::vector<const Item *> &items, size_t limit, int collection) {
            Row r{std::move(title), std::move(note), {}};
            for (const Item *i : items) if (r.cells.size() < limit) r.cells.push_back({i->id});
            if (collection >= 0) r.cells.push_back({"", collection});
            if (!r.cells.empty()) rows_.push_back(std::move(r));
        };
        if (tab_ == Discover) {
            if (!snap_->shelves.empty()) {
                for (const auto &s : snap_->shelves) {
                    std::vector<const Item *> items;
                    for (const auto &id : s.mods) if (const Item *i = item(id)) items.push_back(i);
                    int collection = -1;
                    for (size_t n = 0; n < snap_->collections.size(); ++n) if (!s.collection.empty() && snap_->collections[n].id == s.collection) collection = int(n);
                    add(s.title, s.note, items, collection >= 0 ? cols - 1 : cols, collection);
                }
            } else {
                auto fresh_items = pick([](const Item &i) { return i.newest() != nullptr; });
                std::stable_sort(fresh_items.begin(), fresh_items.end(), newest_first);
                add("New this week", "", fresh_items, cols, -1);
                static constexpr std::pair<Kind, const char *> kShelves[] = {{Kind::Track, "Tracks"}, {Kind::Car, "Cars"}, {Kind::Skin, "Paint"}, {Kind::Texture, "Texture packs"}};
                for (const auto &[kind, title] : kShelves) add(title, "", pick([k = kind](const Item &i) { return i.kind == k && i.newest(); }), cols, -1);
            }
        } else {
            std::vector<const Item *> items;
            if (tab_ == Mine) {
                items = pick([&](const Item &i) { const State s = status(i.id).state; return owned(s) || s == State::Downloading; });
                std::stable_sort(items.begin(), items.end(), [](const Item *a, const Item *b) { return a->kind < b->kind || (a->kind == b->kind && a->title < b->title); });
            } else {
                const Kind kind = tab_ == Tracks ? Kind::Track : tab_ == Cars ? Kind::Car : tab_ == Paint ? Kind::Skin : Kind::Texture;
                items = pick([&](const Item &i) { return i.kind == kind; });
                if (sort_ == 0) std::stable_sort(items.begin(), items.end(), newest_first);
                if (sort_ == 1) std::stable_sort(items.begin(), items.end(), [](const Item *a, const Item *b) { return a->title < b->title; });
                if (sort_ == 2) std::stable_sort(items.begin(), items.end(), [](const Item *a, const Item *b) { return a->size() < b->size(); });
            }
            for (size_t at = 0; at < items.size(); at += cols) add("", "", {items.begin() + long(at), items.begin() + long(std::min(items.size(), at + cols))}, cols, -1);
        }
        if (rows_.empty() && tab_ != Mine && snap_->online == Snapshot::Online::Unreachable) rows_.push_back({"", "", {{"", -1, true}}});
        // the same item keeps the focus wherever it moved to; if it left, its place is taken by the next one
        auto &p = pos_[size_t(tab_)];
        if (!rows_.empty()) {
            p[0] = std::clamp(p[0], 0, int(rows_.size()) - 1);
            p[1] = std::clamp(p[1], 0, int(rows_[size_t(p[0])].cells.size()) - 1);
            const auto is_it = [&](const Cell &x) { return x.id == keep && x.collection == keep_collection; };
            if (!is_it(*current()) && (!keep.empty() || keep_collection >= 0))
                for (size_t r = 0; r < rows_.size(); ++r)
                    for (size_t k = 0; k < rows_[r].cells.size(); ++k)
                        if (is_it(rows_[r].cells[k])) { p = {int(r), int(k)}; r = rows_.size() - 1; break; }
        } else p = {0, 0};
        std::erase_if(ticked_, [&](const std::string &id) { return !owned(status(id).state); });
        if (fresh) { enter_t_ = now_; ring_ready_ = false; hero_key_ = "?"; }
    }

    std::vector<std::string> missing(const workshop::Collection &c, uint64_t *bytes) const {
        std::vector<std::string> out;
        for (const auto &id : c.mods) {
            const Item *i = item(id);
            const State s = status(id).state;
            if (!i || (s != State::None && s != State::Failed)) continue;
            out.push_back(id);
            if (bytes) *bytes += i->size();
        }
        return out;
    }

    std::string tile_state(const Item &i, const Status &s, ImU32 &col) const {
        col = rgb(0xbcc4cf);
        switch (s.state) {
        case State::Downloading: col = kAccent; return "Downloading " + std::to_string(int(s.progress * 100)) + "%";
        case State::Installed: col = kGood; return s.kept ? "Kept on version " + std::to_string(s.version) : "Installed";
        case State::Off: return "Turned off";
        case State::Failed: col = kBad; return "Didn't install";
        case State::NeedsGame: return "Needs a newer game";
        default: return size_text(i.size());
        }
    }
    // The main button's words; "" = nothing to press (the button is drawn quiet).
    std::string verb(const Item &i, const Status &s) const {
        switch (s.state) {
        case State::None: return "Install, " + size_text(i.size());
        case State::Failed: return "Try again";
        case State::Off: return "Turn on";
        case State::Downloading: return i.kind != Kind::Track ? "" : armed_ == i.id ? "Racing when ready" : "Race when ready";
        case State::Installed: return i.kind == Kind::Track ? "Race now" : "";
        default: return "";
        }
    }

    void race(const std::string &id) {
        const std::string name = track_of_(id);
        const Item *i = item(id);
        if (!i) return;
        if (in_lobby_) { say("Leave the lobby to race this on your own"); return; }
        if (name.empty()) { say("Getting it ready. Try again in a moment"); return; }
        track_ = name;
        start_race(upper(i->title), hero_path(*i), "Starting the race");
    }

    void act() {
        const Cell *c = current();
        if (!c) return;
        press_t_ = now_;
        sound_ = Sound::Select;
        if (c->retry) { workshop::service().refresh(); return; }
        if (c->collection >= 0) {
            const auto &col = snap_->collections[size_t(c->collection)];
            uint64_t bytes = 0;
            const auto ids = missing(col, &bytes);
            if (ids.empty()) { sound_ = Sound::Error; return; }
            const std::string n = count_text(ids.size(), "item", "items");
            open({"INSTALL " + upper(n) + "?", size_text(bytes) + " in total. Keep playing while they download.",
                  {{"Install " + n, size_text(bytes), [ids] { for (const auto &id : ids) workshop::service().install(id); }}, {"Not now", "", [] {}}}});
            return;
        }
        if (const Item *i = item(c->id)) act_on(*i);
    }
    void act_on(const Item &i) {
        const Status s = status(i.id);
        const std::string id = i.id;
        switch (s.state) {
        case State::None:
        case State::Failed:
            if (i.size() >= 500'000'000)
                open({"INSTALL " + upper(i.title) + "?", "This one is big: " + size_text(i.size()) + ". Keep playing while it downloads.",
                      {{"Install", size_text(i.size()), [id] { workshop::service().install(id); }}, {"Not now", "", [] {}}}});
            else workshop::service().install(id);
            break;
        case State::Downloading: if (i.kind == Kind::Track) armed_ = armed_ == id ? "" : id; break;
        case State::Off: workshop::service().set_on(id, true); say("Turned on: " + i.title); break;
        case State::Installed: if (i.kind == Kind::Track) race(id); else sound_ = Sound::None; break;
        default: sound_ = Sound::None; break;
        }
    }
    void ask_remove(std::vector<std::string> ids) {
        uint64_t bytes = 0;
        for (const auto &id : ids) if (const Item *i = item(id)) bytes += one_size(*i);
        const Item *first = ids.empty() ? nullptr : item(ids[0]);
        if (!first) return;
        const bool many = ids.size() > 1;
        const std::string what = many ? count_text(ids.size(), "item", "items") : first->title;
        const bool again = std::all_of(ids.begin(), ids.end(), [&](const std::string &id) { const Item *i = item(id); return i && i->newest(); });
        open({"REMOVE " + upper(what) + "?",
              again ? std::string("You can install ") + (many ? "them" : "it") + " again any time." : std::string(many ? "Some of these are" : "This is") + " not in the Workshop, so you can't install it again from here.",
              {{many ? "Keep them" : "Keep it", "", [] {}},
               {"Remove", "Frees " + size_text(bytes), [this, ids, what] { workshop::service().remove(ids); ticked_.clear(); selecting_ = false; say(what + " removed"); }, true}},
              "Keep"});
    }
    void versions(const Item &i) {
        const Status s = status(i.id);
        const workshop::Release *top = i.newest();
        Dialog d{"VERSION HISTORY", i.title + ". Lobbies always use the host's version, whatever you pick here.", {}};
        for (const auto &r : i.versions) {
            if (r.withdrawn) continue;
            const bool here = r.version == s.version, newest = top && r.version == top->version;
            if (here) d.focus = int(d.options.size());
            d.options.push_back({"Version " + std::to_string(r.version) + (here ? ", in use" : newest ? ", newest" : ""), (r.date.empty() ? "" : r.date + ": ") + r.note,
                                 [this, id = i.id, title = i.title, v = r.version, here, newest] {
                                     if (here) return;
                                     workshop::service().install(id, v);
                                     say(newest ? title + " updates by itself again" : "Using version " + std::to_string(v) + ". Pick the newest to get updates again");
                                 }});
        }
        d.options.push_back({"Close", "", [] {}});
        open(std::move(d));
    }
    void more() {
        const Cell *c = current();
        const Item *found = c && c->collection < 0 && !c->retry ? item(c->id) : nullptr;
        if (!found) return;
        sound_ = Sound::Select;
        const Item i = *found;
        const Status s = status(i.id);
        Dialog d{upper(i.title), std::string(kind_text(i.kind)) + ", " + size_text(one_size(i)) + (i.author.empty() ? "" : ", by " + i.author) + ". " +
                 (!s.error.empty() ? s.error : s.kept ? "Staying on version " + std::to_string(s.version) + "." : i.newest() ? "Updates by itself." : "Added on this computer."), {}};
        if (s.state == State::None || s.state == State::Failed) d.options.push_back({s.state == State::None ? "Install" : "Try again", size_text(i.size()), [this, i] { act_on(i); }});
        if (s.state == State::Downloading) d.options.push_back({"Stop download", "Start again any time", [this, i] {
            if (armed_ == i.id) armed_.clear();
            seen_.erase(i.id);
            workshop::service().stop(i.id);
            say("Stopped: " + i.title);
        }});
        if (s.state == State::Installed && i.kind == Kind::Track) {
            d.options.push_back({"Race now", "Last car and rules", [this, i] { race(i.id); }});
            d.options.push_back({"Set up a race", "Pick cars, laps, mode", [this, i] { track_ = track_of_(i.id); if (track_.empty()) say("Getting it ready. Try again in a moment"); else go_ = Go::RaceSetup; }});
        }
        if (s.state != State::Downloading && !i.versions.empty()) d.options.push_back({"Version history", s.version ? "On version " + std::to_string(s.version) : "Version " + std::to_string(i.newest()->version), [this, i] { versions(i); }});
        if (s.state == State::Installed) d.options.push_back({"Turn off", "Hidden from menus, kept here", [this, i] { workshop::service().set_on(i.id, false); say("Turned off: " + i.title); }});
        if (s.state == State::Off) d.options.push_back({"Turn on", "", [this, i] { act_on(i); }});
        if (owned(s.state)) d.options.push_back({"Remove", "Frees " + size_text(one_size(i)), [this, i] { ask_remove({i.id}); }, true});
        d.options.push_back({"Close", "", [] {}});
        open(std::move(d));
    }
    void manage() {
        size_t n = 0;
        uint64_t bytes = 0;
        for (const Item &i : snap_->items) if (owned(status(i.id).state)) { ++n; bytes += one_size(i); }
        sound_ = Sound::Select;
        Dialog d{"MANAGE", n ? count_text(n, "item", "items") + ", " + size_text(bytes) + " used" : "Nothing is installed yet.", {}};
        if (n) d.options.push_back({"Select several to remove", "", [this] { selecting_ = true; ticked_.clear(); say("Press the main button on each one"); }});
        d.options.push_back({"Check for updates", "They install by themselves", [this] { workshop::service().refresh(); say("Checking for updates"); }});
        d.options.push_back({"Mod settings", "Which mod wins, files, downloads", [this] { go_ = Go::Settings; }});
        d.options.push_back({"Close", "", [] {}});
        open(std::move(d));
    }

    // ---- input ---------------------------------------------------------------------------------
    void set_tab(int t) {
        tab_ = t;
        sound_ = Sound::Tab;
        rebuild(true);
    }
    void main_input(const Input &in) {
        auto &p = pos_[size_t(tab_)];
        bool accept = in.accept, details = in.details;
        if (const Area *a = hit(in, AreaTab); a && in.click && !selecting_) { if (a->a != tab_) set_tab(a->a); return; }
        if (const Area *a = hit(in, AreaTile)) {
            // hovering picks inside the current shelf; a click picks anywhere, a second click presses
            const std::array<int, 2> there{a->a, a->b};
            if (in.click && there == p) accept = true;
            else if ((in.click || a->a == p[0]) && there != p) { p = there; sound_ = Sound::Move; }
        }
        if (in.click && hit(in, AreaButton)) accept = true;
        if (in.click && hit(in, AreaMore)) details = true;
        if (selecting_) {
            const Cell *c = current();
            if (in.back || in.close) { selecting_ = false; ticked_.clear(); sound_ = Sound::Back; return; }
            if (accept && c && item(c->id) && owned(status(c->id).state)) { if (!ticked_.erase(c->id)) ticked_.insert(c->id); sound_ = Sound::Select; return; }
            if (details) { if (!ticked_.empty()) ask_remove({ticked_.begin(), ticked_.end()}); return; }
        } else {
            if (in.prev_tab || in.next_tab) {
                // one strip with the hub's own tabs: past either end the hub carries on
                const int next = tab_ + (in.next_tab ? 1 : -1);
                if (next < 0) { go_ = Go::PrevTab; sound_ = Sound::Tab; }
                else if (next >= TabCount) { go_ = Go::NextTab; sound_ = Sound::Tab; }
                else set_tab(next);
                return;
            }
            if (in.back || in.close) {
                if (tab_ != Discover && in.back) { set_tab(Discover); sound_ = Sound::Back; }
                else { go_ = Go::Home; sound_ = Sound::Back; }
                return;
            }
            if (in.reset) {
                if (tab_ == Mine) manage();
                else if (tab_ != Discover) { sort_ = (sort_ + 1) % 3; p = {0, 0}; sound_ = Sound::Move; rows_.clear(); rebuild(true); }
                return;
            }
            if (accept) { act(); return; }
            if (details) { more(); return; }
        }
        int dx = in.dx, dy = in.dy;
        if (in.wheel != 0 && !dy) dy = in.wheel > 0 ? -1 : 1;
        if ((!dx && !dy) || rows_.empty()) return;
        std::array<int, 2> to = p;
        if (dx) to[1] += dx; else to[0] += dy;
        if (to[0] < 0 || to[0] >= int(rows_.size()) || to[1] < 0 || (dx && to[1] >= int(rows_[size_t(to[0])].cells.size()))) {
            bump(dx, dx ? 0 : dy);
            return;
        }
        to[1] = std::min(to[1], int(rows_[size_t(to[0])].cells.size()) - 1);
        p = to;
        sound_ = Sound::Move;
    }

    // ---- drawing -------------------------------------------------------------------------------
    std::string hero_path(const Item &i) const {
        for (const auto *p : {&i.hero, &i.tile}) if (const std::string f = workshop::service().picture(*p); !f.empty()) return f;
        return i.local_picture;
    }
    std::string tile_path(const Item &i) const {
        for (const auto *p : {&i.tile, &i.hero}) if (const std::string f = workshop::service().picture(*p); !f.empty()) return f;
        return i.local_picture;
    }
    void draw_backdrop();
    void draw_header();
    void draw_hero();
    void draw_rows();
    void draw_tile(const Cell &c, float x, float y, float w, float focus, float a);
    void draw_footer();
    std::string version_;
    std::string (*track_of_)(const std::string &);
    bool in_lobby_ = false;
    Go go_ = Go::Stay;
    std::string track_;
    std::shared_ptr<const Snapshot> snap_ = std::make_shared<Snapshot>();
    uint64_t built_ = 0;
    int tab_ = Discover, sort_ = 0, cols_ = 5;
    std::array<std::array<int, 2>, TabCount> pos_{};
    std::vector<Row> rows_;
    std::map<std::string, State> seen_;
    std::map<std::string, float> flag_;  // when the checkered flag started, per item
    std::string armed_;                  // "Race when ready"
    bool selecting_ = false;
    std::set<std::string> ticked_;

    float shelf_top_ = 556, tile_h_ = 274, pic_h_ = 183, col_w_ = 0;
    float enter_t_ = 0;
    crisp::Glide scroll_;
    std::map<std::string, crisp::Glide> tile_focus_;
    std::string hero_key_ = "?", hero_shown_;  // focused item; the item whose words are on screen
    float hero_t_ = 0;
};

void Workshop::draw_backdrop() {
    const Cell *c = current();
    std::string path;
    if (c && c->collection >= 0) path = workshop::service().picture(snap_->collections[size_t(c->collection)].hero);
    else if (const Item *i = c ? item(c->id) : nullptr) path = hero_path(*i);
    backdrop(path);
}

void Workshop::draw_header() {
    const bool tight = W_ < 1800 || text_ > 1.15f;
    put(kTitle, 96, 62, kText, "WORKSHOP");
    tabs({kTabs, kTabs + TabCount}, tab_, tight ? 350.0f : 400.0f, tight ? kTabTight : kTab, tight ? 17.0f : 24.0f);
    downloads(tight ? 158.0f : 84.0f);
}

void Workshop::draw_hero() {
    const Cell *c = current();
    const std::string key = !c ? "" : c->retry ? "retry" : c->collection >= 0 ? "c" + std::to_string(c->collection) : c->id;
    if (key != hero_key_) {
        if (hero_key_ == "?") { hero_shown_ = key; hero_t_ = now_ - 1; }
        else hero_t_ = now_;
        hero_key_ = key;
    }
    // the words leave for 80 ms, so running along a shelf never flickers
    const float since = now_ - hero_t_;
    if (since >= 0.08f) hero_shown_ = hero_key_;
    const float a = since < 0.08f ? 1 - since / 0.08f : std::min(1.0f, (since - 0.08f) / 0.16f);
    const float x = 96 + 14 * (since < 0.08f ? 1 - a : 1 - crisp::ease((since - 0.08f) / 0.2f));
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    std::string kind, title, about, meta, press, rest;
    ImU32 meta_col = kGrey;
    Status s;
    const Item *i = nullptr;
    const auto &shown = hero_shown_;
    if (shown.empty()) {
        if (tab_ == Mine) { title = "NOTHING HERE YET"; about = "Mods you install, and mods you pick up in lobbies, show up here."; }
        else if (snap_->online == Snapshot::Online::Loading) { title = "ONE MOMENT"; about = "Opening the Workshop."; }
        else { title = "NOTHING HERE YET"; about = "New ones are added all the time. Have a look again soon."; }
    } else if (shown == "retry") {
        title = "CAN'T REACH THE WORKSHOP";
        about = "Check your internet connection. Everything you have installed still works.";
        press = "Try again";
    } else if (shown[0] == 'c' && shown.size() < 32) {
        const size_t n = size_t(std::atoi(shown.c_str() + 1));
        if (n < snap_->collections.size()) {
            const auto &col = snap_->collections[n];
            uint64_t bytes = 0;
            const auto need = missing(col, &bytes);
            kind = "Collection";
            title = upper(col.title);
            about = col.summary;
            size_t coming = 0;
            for (const auto &id : col.mods) coming += status(id).state == State::Downloading;
            meta = need.empty() && coming ? std::to_string(coming) + " still downloading" : need.empty() ? "You have them all" : std::to_string(need.size()) + " to install, " + size_text(bytes);
            if (!need.empty()) press = "Install all";
            else rest = coming ? "Downloading" : "All installed";
        }
    } else if ((i = item(shown))) {
        s = status(i->id);
        kind = kind_text(i->kind);
        title = upper(i->title);
        about = i->summary;
        press = verb(*i, s);
        if (!s.error.empty()) { meta = s.error; meta_col = kBad; }
        else if (s.state == State::None) meta = "Not installed";
        else { meta = tile_state(*i, s, meta_col); if (s.state == State::Downloading) meta += " of " + size_text(i->size()); }
    }
    if (title.empty()) return;
    const crisp::Shadow soft{1, 8, rgb(0, int(255 * a))};
    float y = 156;
    if (!kind.empty()) put(kStrong, x, y, ink(kAccent), kind, soft);
    y += tall(kStrong) + 16;
    const Style &big = title.size() > 19 ? kHeroLong : kHero;
    put(big, x, y, ink(kText), crisp::ellipsis(big, title, (W_ * 0.62f - 96) * u_), {2, 14, rgb(0, int(204 * a))});
    y += tall(big) + 12;
    if (text_ <= 1.3f)
        for (const auto &l : crisp::wrap(kLead, about, 720 * text_ * u_, 2)) { put(kLead, x, y, ink(kText), l, soft); y += tall(kLead); }
    y += 12;
    put(kBody, x, y, ink(meta_col), meta, soft);
    y += tall(kBody) + 22;
    const bool quiet = !rest.empty() || (press.empty() && i && (s.state == State::Installed || s.state == State::NeedsGame));
    const bool loading = i && s.state == State::Downloading;
    std::string label = press;
    if (quiet && i) label = s.state == State::Installed ? "Installed and on" : "Can't install yet";
    if (loading && press.empty()) label = "Downloading " + std::to_string(int(s.progress * 100)) + "%";
    if (!rest.empty()) label = rest;
    if (label.empty() || selecting_) return;  // while ticking, the hints below say what the button does
    const float h = 36 + 34 * std::max(1.0f, text_);
    float w = 22 + 34 + wide(kButton, label) + (press.empty() ? 12 : glyph_width(Key::A) + 14);
    const float dip = now_ - press_t_ < 0.16f ? 1 - 0.035f * std::sin(std::clamp((now_ - press_t_) / 0.16f, 0.0f, 1.0f) * 3.14159f) : 1;
    const float gx = w * (1 - dip) * 0.5f, gy = h * (1 - dip) * 0.5f;
    const ImVec2 b0 = P(x + gx, y + gy), b1 = P(x + w - gx, y + h - gy);
    const float r = 7 * u_;
    if (quiet) {
        dl_->AddRectFilled(b0, b1, ink(rgb(0x232a35)), r);
        dl_->AddRect(b0, b1, ink(rgb(0x3a4352)), r, 0, std::max(1.0f, u_));
    } else if (loading) {
        dl_->AddRectFilled(b0, b1, ink(rgb(0x2b2418)), r);
        if (s.progress > 0) {
            dl_->PushClipRect(b0, ImVec2(b0.x + (b1.x - b0.x) * s.progress, b1.y), true);
            crisp::box(dl_, b0, b1, r, ink(rgb(0xa8641a)), ink(rgb(0x8a4d0e)));
            dl_->PopClipRect();
        }
        dl_->AddRect(ImVec2(b0.x + u_, b0.y + u_), ImVec2(b1.x - u_, b1.y - u_), ink(kAccentLow), r - u_, 0, 2 * u_);
    } else {
        crisp::shadow(dl_, ImVec2(b0.x, b0.y + 8 * u_), ImVec2(b1.x, b1.y + 8 * u_), 28 * u_, ink(rgb(0, 136)), false);
        crisp::box(dl_, b0, b1, r, ink(rgb(0xffb861)), ink(kAccentLow));
        dl_->AddRectFilled(ImVec2(b0.x + r * 0.6f, b0.y), ImVec2(b1.x - r * 0.6f, b0.y + std::max(1.0f, u_)), ink(IM_COL32(255, 255, 255, 102)));
    }
    float tx = x + 22;
    if (!press.empty()) tx += glyph(Key::A, tx, y + h * 0.5f, a) + 14; else tx += 6;
    put(kButton, tx, y + (h - tall(kButton)) * 0.5f, ink(quiet ? rgb(0xcfd5de) : loading ? kText : kDark), label);
    if (!press.empty()) areas_.push_back({b0.x, b0.y, b1.x, b1.y, AreaButton, 0, 0});
    if (i && !selecting_) {
        const float mx = x + w + 26, gw = glyph(Key::X, mx, y + h * 0.5f, a);
        const float end = mx + gw + 10 + put(kBody, mx + gw + 10, y + (h - tall(kBody)) * 0.5f, ink(rgb(0xdfe4eb)), "More", {1, 6, rgb(0, int(255 * a))});
        areas_.push_back({X(mx), Y(y), X(end), Y(y + h), AreaMore, 0, 0});
    }
}

void Workshop::draw_tile(const Cell &c, float x, float y, float w, float focus, float a) {
    const float s = 1 + 0.03f * focus, cx = x + w * 0.5f, cy = y + tile_h_ * 0.5f;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const ImVec2 t0(sx(x), sy(y)), t1(sx(x + w), sy(y + tile_h_));
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    const float r = 8 * u_ * s;
    crisp::box(dl_, t0, t1, r, ink(crisp::mix(rgb(0x242b36), rgb(0x5a4022), focus)), ink(crisp::mix(rgb(0x1a202a), rgb(0x46321c), focus)));
    if (c.collection >= 0 || c.retry) {
        const std::string t = c.retry ? "Try again" : snap_->collections[size_t(c.collection)].tile.empty() ? "All of " + snap_->collections[size_t(c.collection)].title : snap_->collections[size_t(c.collection)].tile;
        const auto lines = crisp::wrap(kAll, t, (w - 40) * u_, 3);
        float ly = cy - tall(kAll) * float(lines.size()) * 0.5f;
        for (const auto &l : lines) { put(kAll, cx - wide(kAll, l) * 0.5f, ly, ink(kText), l); ly += tall(kAll); }
        dl_->AddRect(t0, t1, ink(kEdge), r, 0, std::max(1.0f, u_));
        return;
    }
    const Item *i = item(c.id);
    if (!i) return;
    const Status st = status(i->id);
    const ImVec2 p1(t1.x, sy(y + pic_h_));
    const int pw = int(w * u_ * 1.03f + 0.5f), ph = int(pic_h_ * u_ * 1.03f + 0.5f);
    const std::string path = tile_path(*i);
    const uint32_t tex = crisp::picture(path, pw, ph);
    if (tex) {
        const int v = int(219 + 36 * focus);
        quad_picture(tex, t0, p1, 1, ink(IM_COL32(v, v, v, 255)), r, ImDrawFlags_RoundCornersTop);
    } else crisp::box(dl_, t0, p1, r, ink(rgb(0x2c3441)), ink(rgb(0x1d232d)), ImDrawFlags_RoundCornersTop);
    if (st.state == State::Downloading && st.progress > 0) {
        const float bx = t0.x + (t1.x - t0.x) * st.progress;
        crisp::shadow(dl_, ImVec2(t0.x, p1.y - 8 * u_), ImVec2(bx, p1.y), 14 * u_, ink(rgb(0xffab47, 150)));
        dl_->AddRectFilled(ImVec2(t0.x, p1.y - 8 * u_), ImVec2(bx, p1.y), ink(kAccent));
    }
    // the checkered flag crosses the picture once when a download is in
    if (const auto f = flag_.find(i->id); f != flag_.end() && now_ - f->second < 0.52f) {
        const float t = (now_ - f->second) / 0.52f, pw_ = p1.x - t0.x;
        const float shift = t < 0.5f ? -1 + crisp::ease(t * 2) : crisp::ease(t * 2 - 1);
        const float q = 24 * u_ * s, fx = t0.x + pw_ * shift * 1.01f;
        dl_->PushClipRect(t0, p1, true);
        for (int gy = 0; t0.y + float(gy) * q < p1.y; ++gy)
            for (int gx = 0; float(gx) * q < pw_; ++gx)
                dl_->AddRectFilled(ImVec2(fx + float(gx) * q, t0.y + float(gy) * q), ImVec2(fx + float(gx + 1) * q, t0.y + float(gy + 1) * q), (gx + gy) & 1 ? ink(rgb(0x111111)) : ink(IM_COL32_WHITE));
        dl_->PopClipRect();
    }
    ImU32 col;
    const std::string state = tile_state(*i, st, col);
    const float tx = in_units(sx(x + 14) - ox_), ty = in_units(sy(y + pic_h_ + 11) - oy_);
    const bool grown = focus > 0.5f;  // at rest either size is drawn exactly; in between it is stretched a touch
    const float zoom = focus <= 0 || focus >= 1 ? 1 : grown ? s / 1.03f : s;
    const Style &name = grown ? kNameOn : kName, &line = grown ? kStateOn : kState;
    put(name, tx, ty, ink(kText), crisp::ellipsis(kName, i->title, (w - 28) * u_), {}, zoom);
    put(line, tx, ty + tall(name) * zoom, ink(col), crisp::ellipsis(kState, state, (w - 28) * u_), {}, zoom);
    dl_->AddRect(t0, t1, ink(crisp::mix(kEdge, rgb(0x6b5130), focus)), r, 0, std::max(1.0f, u_));
    if (selecting_ && ticked_.count(i->id)) {
        const ImVec2 m(sx(x + w - 38), sy(y + 38));
        dl_->AddCircleFilled(m, 26 * u_, kAccent, 40);
        const ImVec2 k[3] = {{m.x - 11 * u_, m.y + 0.5f * u_}, {m.x - 3 * u_, m.y + 9 * u_}, {m.x + 12 * u_, m.y - 9 * u_}};
        dl_->AddPolyline(k, 3, kDark, 0, 5 * u_);
    }
}

void Workshop::draw_rows() {
    const float gap = 24, w = col_w_, head = tall(kShelf);
    const auto &p = pos_[size_t(tab_)];
    std::vector<float> top(rows_.size());  // of the tiles, before scrolling
    float y = 14, target = 0;
    for (size_t r = 0; r < rows_.size(); ++r) {
        const float start = y;
        if (!rows_[r].title.empty()) y += head;
        top[r] = y;
        if (int(r) == p[0]) target = start - 14;
        y += tile_h_ + 26;
    }
    if (!ring_ready_) scroll_.jump(target); else scroll_.go(target, now_, 0.2f);
    const float sc = scroll_.at(now_);
    dl_->PushClipRect(P(0, shelf_top_), P(W_, 968), true);
    for (int pass = 0; pass < 2; ++pass)  // the focused tile is drawn last, over its neighbours
        for (size_t r = 0; r < rows_.size(); ++r) {
            const float ry = shelf_top_ + top[r] - sc;
            if (ry > 980 || ry + tile_h_ < shelf_top_ - 20) continue;
            if (!pass && !rows_[r].title.empty()) {
                const float hw = put(kShelf, 96, ry - head, kText, rows_[r].title);
                if (!rows_[r].note.empty()) put(kBody, 96 + hw + 14, ry - head + (head - tall(kBody)) * 0.5f, kGrey, rows_[r].note);
            }
            for (size_t c = 0; c < rows_[r].cells.size(); ++c) {
                const bool on = int(r) == p[0] && int(c) == p[1];
                if (on != (pass == 1)) continue;
                const Cell &cell = rows_[r].cells[c];
                auto &g = tile_focus_[std::to_string(r) + "/" + std::to_string(c)];
                if (!ring_ready_) g.jump(on ? 1.0f : 0.0f); else g.go(on ? 1.0f : 0.0f, now_, 0.14f);
                const int visible_row = int(r) - p[0];
                const float in = visible_row < 0 || visible_row > 1 ? 1 : crisp::ease((now_ - enter_t_ - float(c) * 0.022f) / 0.2f);
                const float x = 96 + float(c) * (w + gap);
                draw_tile(cell, x, ry + 18 * (1 - in), w, g.at(now_), in);
                const float a0 = std::max(ry, shelf_top_), a1 = std::min(ry + tile_h_, 968.0f);
                if (a1 > a0) areas_.push_back({X(x), Y(a0), X(x + w), Y(a1), AreaTile, int(r), int(c)});
            }
        }
    dl_->PopClipRect();
    if (rows_.empty()) return;
    const float rx = 96 + float(p[1]) * (w + gap) - 9, ry = shelf_top_ + top[size_t(p[0])] - target - 8;
    ring(rx, ry, w + 18, tile_h_ + 16, crisp::ease((now_ - enter_t_) / 0.2f));
}

void Workshop::draw_footer() {
    Hints f;
    const Cell *c = current();
    const Item *i = c && c->collection < 0 && !c->retry ? item(c->id) : nullptr;
    if (dialog_open_) f = {{Key::A, "Select"}, {Key::B, dialog_.back}};
    else if (selecting_) {
        if (i) f.push_back({Key::A, ticked_.count(i->id) ? "Untick" : "Tick"});
        if (!ticked_.empty()) f.push_back({Key::X, "Remove " + std::to_string(ticked_.size())});
        f.push_back({Key::B, "Done"});
    } else {
        std::string a = !c ? "" : c->retry ? "Try again" : c->collection >= 0 ? (missing(snap_->collections[size_t(c->collection)], nullptr).empty() ? "" : "Install all") : i ? verb(*i, status(i->id)) : "";
        a = a.substr(0, a.find(','));
        if (!a.empty()) f.push_back({Key::A, a});
        if (i) f.push_back({Key::X, "More"});
        static const char *const kSort[] = {"Newest", "Name", "Smallest"};
        if (tab_ == Mine) f.push_back({Key::Y, "Manage"});
        else if (tab_ != Discover) f.push_back({Key::Y, std::string("Sort: ") + kSort[sort_]});
        f.push_back({Key::B, "Back"});
    }
    footer(f);
}

void Workshop::draw(ImDrawList *dl, const frontend::Page::Frame &f) {
    tick();
    dl_ = dl;
    size(f);
    if (!crisp::ready()) { dl_->AddRectFilled(ImVec2(0, 0), ImVec2(f.w, f.h), kInk); return; }
    // bigger text: fewer, taller tiles; the picture gives up a little height
    const int cols = std::clamp(int((W_ - 168) / (344 * (1 + (text_ - 1) * 0.6f))), 2, 8);
    pic_h_ = 183 - 50 * (text_ - 1);
    tile_h_ = pic_h_ + 23 + 68 * text_;
    shelf_top_ = 556;
    col_w_ = (W_ - 192 - 24 * float(cols - 1)) / float(cols);
    if (cols != cols_) { cols_ = cols; rebuild(false); ring_ready_ = false; tile_focus_.clear(); }
    areas_.clear();
    dl_->Flags |= ImDrawListFlags_AntiAliasedLines | ImDrawListFlags_AntiAliasedFill;
    draw_backdrop();
    draw_header();
    draw_hero();
    draw_rows();
    draw_dialog();
    draw_footer();  // over the dimmed screen: the buttons always say what they do now
    draw_toast();
    draw_race();
}

}  // namespace

std::unique_ptr<frontend::Page> create(const std::string &version, std::string (*track_of)(const std::string &)) {
    return std::make_unique<Workshop>(version, track_of);
}

}  // namespace workshop_ui
