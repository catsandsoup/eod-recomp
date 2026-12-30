// online_screens.cpp - see online_screens.h. What it shows comes from game_frontend::Snapshot; what it does are
// game_frontend::Command. The words and the order are docs/mockups/unified_ui/to-build/index.html (multi, lob0-3, who, chat).
#include "online_screens.h"

#include <algorithm>
#include <cmath>

#include "../../src/field_plan.h"
#include "../../src/mutator_presets.h"
#include "../../src/netplay_invariants.h"
#include "../../src/netplay_online_wire.h"
#include "../../src/join_link.h"
#include "../../src/special_events.h"
#include "../../src/netplay_hooks.h"
#include "event_pictures.h"
#include "menu_pictures.h"
#include "screen_kit.h"
#include "ui_preview.h"

namespace online_screens {
// What went wrong, from the session's own sentence.
enum class OnlineError { None, Generic, NotFound, Full, Locked, Version, Content, Removed, HostLeft, ConnectionLost, TimedOut, EventRunning, Password, FriendsOnly };
static bool has(const std::string &s, const char *needle) { return s.find(needle) != std::string::npos; }
static OnlineError classify_online_error(const std::string &m, bool can_match_content) {
    if (m.empty()) return OnlineError::None;
    if (can_match_content || has(m, "content") || has(m, "mod manifest") || has(m, "gameplay packages")) return OnlineError::Content;
    if (has(m, "password")) return OnlineError::Password;
    if (has(m, "friends only")) return OnlineError::FriendsOnly;
    if (has(m, "Removed from the lobby")) return OnlineError::Removed;
    if (has(m, "host closed the game")) return OnlineError::HostLeft;
    if (has(m, "Lost connection") || has(m, "stopped receiving") || has(m, "Could not reach the internet")) return OnlineError::ConnectionLost;
    if (has(m, "different game version") || has(m, "older lobby")) return OnlineError::Version;
    if (has(m, "is full")) return OnlineError::Full;
    if (has(m, "has locked")) return OnlineError::Locked;
    if (has(m, "event is running")) return OnlineError::EventRunning;
    if (has(m, "not found") || has(m, "not hosting right now") || has(m, "Garage Code") || has(m, "not in your list"))
        return OnlineError::NotFound;
    if (has(m, "did not respond") || has(m, "did not arrive") || has(m, "Could not reach the host") || has(m, "could not connect directly"))
        return OnlineError::TimedOut;
    return OnlineError::Generic;
}

namespace {

using namespace screen_kit;
using game_frontend::Command;
using game_frontend::PublicLobby;
using game_frontend::Snapshot;
using Phase = Snapshot::Phase;
using CK = Command::Kind;
using Stage = game_frontend::Evening::Stage;
constexpr int kUsual = netplay::LobbyInvariants::kAiGameDefault;

// A player of the lobby. The list writes "NAME (YOU)  CAR  23ms" in one line; the pages need its parts.
struct Who : game_frontend::Player {
    std::string driver, car;
    int ping_ms = -1;
    bool is_host = false, is_me = false, fetching = false;  // fetching: the mods of this lobby are still on their way
};
Who who_is(const game_frontend::Player &p) {
    Who w;
    static_cast<game_frontend::Player &>(w) = p;
    std::vector<std::string> parts;   // name, car, ping, how far the car's paint has come
    for (size_t from = 0; from < p.name.size();) {
        const size_t to = std::min(p.name.find("  ", from), p.name.size());
        if (to > from) parts.push_back(p.name.substr(from, to - from));
        from = to + 2;
    }
    if (!parts.empty()) w.driver = parts[0];
    if (parts.size() > 1) w.car = parts[1];
    for (size_t i = 2; i < parts.size(); ++i) if (std::isdigit((unsigned char)parts[i][0]) && parts[i].ends_with("ms")) w.ping_ms = std::atoi(parts[i].c_str());
    if (w.driver.ends_with(" (YOU)")) { w.is_me = true; w.driver.resize(w.driver.size() - 6); }
    w.is_host = p.slot == 0;
    w.fetching = !p.map_ready;
    return w;
}

std::string plural(int n, const char *one, const char *many) { return std::to_string(n) + " " + (n == 1 ? one : many); }
std::string track_picture(const std::string &name) {
    if (name.empty()) return {};
    if (!menu_pictures::find(name).empty()) return "menu:" + name;
    return ui_preview::added_track_picture(name);
}
// "FIRST TO 5" as the rest of the menu writes it.
std::string plain(std::string t) {
    if (t == "GAME DEFAULT") return "Default";
    for (size_t i = 1; i < t.size(); ++i) t[i] = char(std::tolower((unsigned char)t[i]));
    return t;
}
const char *speed(unsigned ms) { return ms < 80 ? "Good" : ms < 160 ? "Fair" : "Slow"; }
int band(unsigned ms) { return ms < 80 ? 0 : ms < 160 ? 1 : 2; }
std::string state(const PublicLobby &l) {
    return !l.same_version ? "Different version" : l.locked ? "Locked" : l.players >= l.capacity ? "Full" : l.waiting_race ? "Waiting for players" : l.racing ? l.events ? "Event " + std::to_string(l.event) + " of " + std::to_string(l.events) : "Racing now" : l.password ? "Password" : l.mods ? "Uses mods" : "";
}
std::string lobby_title(const PublicLobby &l) { return l.name.empty() ? l.host : l.name; }
std::string small(std::string t) { for (char &c : t) c = char(std::tolower((unsigned char)c)); return t; }
const std::vector<std::string> kTabs = {"Race", "Eve", "Players", "Rules", "Lobby"};
enum { TabRace, TabEve, TabPlayers, TabRules, TabLobby };
const char *const kSorts[] = {"Best match", "Most players", "Best connection"};

class Online final : public ScreenPage {
  public:
    void opened() override { dialog_open_ = racing_ = false; typing_ = {}; chat_ = false; fresh(); }
    void update(Menu &menu, const Input &given, Effects &fx) override {
        const Input in = settle(given);
        tick();
        menu_ = &menu;
        fx_ = &fx;
        sound_ = Sound::None;
        sync();
        refresh_unready();
        if (!dialog_open_) if (const std::string why = menu.take_launch_error(); !why.empty()) open({.title = "The race did not start", .text = why, .options = {{"Close", "", {}}}});
        if (chat_types(in)) {}
        else if (typing_.on && !dialog_open_) type(in);
        else input(page(), in);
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
        if (const float left = s_.evening.seconds_left; place_ == Place::Lobby && !dialog_open_ && left > 0 && left <= 3) lamps(4 - int(std::ceil(left)), false, 1, 212);
    }

  private:
    enum class Place { Browser, Joining, Lobby, Race };

    void send(CK kind, const std::string &text = {}, bool on = false, float value = 0) {
        Command c{};
        c.kind = kind;
        c.text = text;
        c.enabled = on;
        c.value = value;
        if (menu_->network()) menu_->network()->submit(std::move(c));
    }
    void option(const std::string &id, int dir) { send(CK::Option, id, false, float(dir)); }
    void set(const std::string &id, const std::string &value) { send(CK::Option, "set:" + id + ":" + value); }

    void sync() {
        auto *net = menu_->network();
        if (!net) { s_ = {}; who_.clear(); return; }
        net->viewing_online();
        s_ = net->snapshot();
        who_.clear();
        for (const auto &p : s_.players) who_.push_back(who_is(p));
        const Place was = place_;
        const bool joining = s_.phase == Phase::Connecting || s_.phase == Phase::CheckingCompatibility || s_.phase == Phase::Hosting;
        const bool off = s_.phase == Phase::Offline || s_.phase == Phase::Disconnected || s_.phase == Phase::Error;
        place_ = joining ? Place::Joining : off ? Place::Browser : s_.phase == Phase::Lobby ? Place::Lobby : Place::Race;
        if (place_ != was) {
            keep_draft();
            typing_ = {};
            chat_ = false;
            if (!failing_) dialog_open_ = false;
            eve_shown_ = false;
            if (place_ == Place::Lobby && was != Place::Race) { tab_ = 0; choose("lob0", "track"); seen_chat_ = s_.chat.empty() ? 0 : s_.chat.back().serial; cars_.clear(); bubbles_.clear(); }
            come_from(place_ == Place::Browser ? -1 : 1);
        }
        if (place_ == Place::Lobby || place_ == Place::Race) inside_ = true;
        // During an Eve everyone comes back to its page: the vote, the table and the next event are there.
        if (place_ == Place::Lobby && !eve_shown_ && !typing_.on && (s_.evening.running || s_.evening.stage == Stage::Over)) {
            eve_shown_ = true;
            if (tab_ == TabRace || was == Place::Race) { tab_ = TabEve; choose("lob1", s_.evening.running && s_.evening.choices.size() > 1 ? "vote0" : "ev0"); }
        }
        if (place_ == Place::Browser) {
            if (!s_.error.empty() && s_.error != failed_) fail();
            else if (s_.error.empty()) { failed_.clear(); if (!failing_) inside_ = false; }
            sort_lobbies();
        } else {
            failed_.clear();
            failing_ = false;
            if (s_.error != told_) { told_ = s_.error; if (!told_.empty()) say(told_); }
        }
        // Someone wrote while another page was open.
        if (!s_.chat.empty() && s_.chat.back().serial != seen_chat_ && place_ == Place::Lobby) {
            for (const auto &l : s_.chat) if (l.serial > seen_chat_ && l.slot != kNobody) bubbles_[l.slot] = {l.text, now_};
            seen_chat_ = s_.chat.back().serial;
            const auto &last = s_.chat.back();
            const bool shown = tab_ == TabRace && (!on_grid() || !s_.evening.live.empty() || stands(last.slot) || (last.slot == kNobody && (last.text.ends_with(" joined") || last.text.ends_with(" left"))));
            if (!chat_ && !shown && !me(s_.chat.back().slot)) say(s_.chat.back().slot == kNobody ? s_.chat.back().text : s_.chat.back().name + ": " + s_.chat.back().text);
        }
    }
    void out() override { come_from(-1); chat_ = false; }
    bool chatting() const override { return chat_ && place_ == Place::Lobby; }
    void home() { menu_->select_home_nav(0); }

    Screen page() override {
        if (typing_.on) return keys_page();
        switch (place_) {
        case Place::Joining: return joining();
        case Place::Race: return racing();
        case Place::Lobby: return chat_ ? talk() : lobby();
        default: return browser();
        }
    }

    // ---- the list ----------------------------------------------------------------------------------
    bool wanted(const PublicLobby &l) const {
        if (cfg().lobbies_open_only && !l.joinable()) return false;
        if (cfg().lobbies_no_mods && l.mods) return false;
        if (!search_.empty() && small(lobby_title(l) + "\n" + l.host + "\n" + l.track + "\n" + l.mode).find(small(search_)) == std::string::npos) return false;
        return cfg().lobbies_mode.empty() || l.mode == cfg().lobbies_mode;
    }
    // A tile never moves while one of them is chosen: new ones join at the end, and the order is put right afterwards.
    void sort_lobbies() {
        const bool still = chosen_lobby_;
        std::vector<PublicLobby> now;
        hidden_ = 0;
        for (const auto &l : s_.public_lobbies) if (wanted(l)) now.push_back(l); else ++hidden_;
        const int how = cfg().lobbies_sort;
        std::stable_sort(now.begin(), now.end(), [&](const PublicLobby &a, const PublicLobby &b) {
            if (a.joinable() != b.joinable()) return a.joinable();
            if (how == 2) return a.ping_ms < b.ping_ms;
            if (how == 0 && band(a.ping_ms) != band(b.ping_ms)) return band(a.ping_ms) < band(b.ping_ms);
            return a.players > b.players;
        });
        if (still) {
            const auto at = [&](const PublicLobby &l) { const auto it = std::find(order_.begin(), order_.end(), l.code); return size_t(it - order_.begin()); };
            std::stable_sort(now.begin(), now.end(), [&](const PublicLobby &a, const PublicLobby &b) { return at(a) < at(b); });
        }
        lobbies_ = std::move(now);
        order_.clear();
        for (const auto &l : lobbies_) order_.push_back(l.code);
    }
    void join(CK kind, const std::string &text, const std::string &name, const std::string &password = {}) {
        joining_ = name;
        typed_ = text == name;  // a code, not a lobby from the list
        failed_.clear();
        send(CK::Password, password);
        Command c{};
        c.kind = kind;
        c.text = text;
        menu_->submit_join(std::move(c));
    }
    void enter(const PublicLobby &l) {
        const std::string why = !l.same_version ? l.host + " has another version of the game. Update the older one, then join."
                              : l.locked ? "This lobby is locked. The host is not letting anyone else in."
                              : l.players >= l.capacity ? "This lobby just filled up. Pick another one."
                              : l.racing && !l.late_join && !l.waiting_race ? "They are racing. You can join when the race ends." : "";
        if (!why.empty()) { sound_ = Sound::Error; say(why); return; }
        if (l.password) { ask_password([this, l](const std::string &t) { join(CK::JoinCode, l.code, lobby_title(l), t); }); return; }
        join(CK::JoinCode, l.code, lobby_title(l));
    }
    void ask_password(std::function<void(const std::string &)> then) {
        start_typing("Password", "", "", 24, [this, then](const std::string &t) { if (t.empty()) { sound_ = Sound::Error; say("Type the password"); } else then(t); });
        typing_.picture = "menu:multi";
        capital_ = false;
    }
    void host() { join(CK::Host, "", ""); }
    void ask_code() {
        start_typing("Join with a code", "Five letters and numbers. You can type or paste it too.", "", 5, [this](const std::string &t) { join(CK::JoinCode, t, t); });
        typing_.boxes = 5;
        typing_.letters = netplay_online::code_alphabet();
        typing_.picture = "menu:multi";
        typing_.start_on = "2";
        typing_.rows.clear();
        for (size_t k = 0; k < typing_.letters.size(); k += 11) typing_.rows.push_back(typing_.letters.substr(k, 11));
    }
    void ask_address() {
        start_typing("Join by address", "Like 192.168.1.20. Add :27015 at the end if the host gave you a port.", "", 63, [this](const std::string &t) {
            if (t.size() < 4) { sound_ = Sound::Error; say("That address is too short"); return; }
            join(CK::JoinAddress, t, t);
        });
        typing_.small = true;
        typing_.picture = "menu:multi";
        typing_.start_on = "1";
        typing_.rows = {"1234567890.:", "ABCDEFGHIJKLM", "NOPQRSTUVWXYZ-"};
    }
    void show_all() { cfg().lobbies_open_only = cfg().lobbies_no_mods = false; cfg().lobbies_mode.clear(); search_.clear(); saved(); }
    void search() {
        start_typing("Search", "Lobby, host, track or mode", search_, 24, [this](const std::string &t) { search_ = t; resort(); });
        typing_.picture = "menu:multi";
        capital_ = false;
    }
    void filters(int focus = 0) {
        const auto again = [this](int at) { return [this, at] { filters(at); }; };
        std::vector<std::string> modes{""};
        for (const auto &l : s_.public_lobbies) if (std::find(modes.begin(), modes.end(), l.mode) == modes.end()) modes.push_back(l.mode);
        if (std::find(modes.begin(), modes.end(), cfg().lobbies_mode) == modes.end()) modes.push_back(cfg().lobbies_mode);
        std::sort(modes.begin() + 1, modes.end());
        Dialog d{.title = "Search and filter", .text = hidden_ ? plural(hidden_, "lobby is", "lobbies are") + " hidden." : "Nothing is hidden.", .back = "Done", .focus = focus};
        d.options.push_back({"Search", search_.empty() ? "Any" : search_, [this] { search(); }});
        d.options.push_back({"Only ones I can join", cfg().lobbies_open_only ? "On" : "Off", [this, again] { cfg().lobbies_open_only = !cfg().lobbies_open_only; saved(); resort(); again(1)(); }});
        d.options.push_back({"Mode", cfg().lobbies_mode.empty() ? "Any" : cfg().lobbies_mode, [this, modes, again] {
            const size_t at = size_t(std::find(modes.begin(), modes.end(), cfg().lobbies_mode) - modes.begin());
            cfg().lobbies_mode = modes[(at + 1) % modes.size()];
            saved(); resort(); again(2)();
        }});
        d.options.push_back({"Without mods", cfg().lobbies_no_mods ? "On" : "Off", [this, again] { cfg().lobbies_no_mods = !cfg().lobbies_no_mods; saved(); resort(); again(3)(); }});
        d.options.push_back({"Show all", "", [this] { show_all(); resort(); }});
        open(std::move(d));
    }
    void resort() { chosen_lobby_ = false; sort_lobbies(); }

    static Item tile(const std::string &id, const std::string &name, const std::string &note, const std::string &picture, Done go) {
        Item it;
        it.id = id; it.name = name; it.note = note; it.picture = picture; it.press = std::move(go);
        return it;
    }
    Screen browser() {
        Screen s;
        s.name = "multi";
        s.kind = Screen::Kind::Rooms;
        s.tabs = {"Home", "Career", "Quick Race", "Multiplayer", "Workshop", "Settings", "Cheats"};
        s.title = "EVE OF DESTRUCTION";
        s.tab = 3;
        s.on_tab = [this](int to, int dir) { if (to == 3 + dir) menu_->step_nav(dir); else menu_->select_home_nav(to); };
        std::vector<Group> rows;
        Group first;
        first.strip = true;
        const auto button = [](const std::string &id, const std::string &name, Done go) { return tile(id, name, "", "", std::move(go)); };
        const PublicLobby *best = nullptr;
        for (const auto &l : lobbies_) if (l.joinable() && !l.password && (!l.racing || l.waiting_race) && (!best || band(l.ping_ms) < band(best->ping_ms) || (band(l.ping_ms) == band(best->ping_ms) && l.players > best->players))) best = &l;
        if (best) { const PublicLobby l = *best; first.items.push_back(button("best", "Quick join", [this, l] { enter(l); })); }
        first.items.push_back(button("host", "Host", [this] { host(); }));
        first.items.push_back(button("code", "Code", [this] { ask_code(); }));
        first.items.push_back(button("addr", "Address", [this] { ask_address(); }));
        rows.push_back(first);

        if (!s_.crew.empty()) {
            Group g{"Friends", "", {}};
            for (const auto &l : s_.crew) g.items.push_back(tile("crew:" + l.address, l.name, plural(int(l.players), "player", "players"), "menu:multi", [this, l] { join(CK::JoinCrew, l.address, l.name); }));
            rows.push_back(g);
        }
        Group g{"Public lobbies", hidden_ ? std::to_string(hidden_) + " hidden" : kSorts[cfg().lobbies_sort], {}};
        for (const auto &l : lobbies_) {
            const std::string st = state(l);
            Item it = tile("lob:" + l.code, lobby_title(l), l.track + ", " + (st.empty() ? l.mode : small(st)), track_picture(l.track), [this, l] { enter(l); });
            it.value = std::to_string(l.players) + "/" + std::to_string(l.capacity);
            it.bar = float(l.players) / float(std::max(1u, l.capacity));
            it.signal = 3 - band(l.ping_ms);
            if (!l.joinable()) it.lock = st;
            g.items.push_back(it);
        }
        if (g.items.empty()) {
            const bool down = s_.lobby_list == Snapshot::LobbyList::Unavailable, wait = s_.lobby_list == Snapshot::LobbyList::Loading;
            Item it = tile("none", down ? "Can't load the list" : wait ? "Looking for lobbies" : hidden_ ? "All lobbies are hidden" : "No lobbies found",
                           down ? "You can still use a code" : wait ? "Please wait" : hidden_ ? "Show all" : "Refreshes by itself", "", {});
            it.wait = wait;
            if (hidden_ && !down) it.press = [this] { show_all(); resort(); };
            else it.press = [this, down] { say(down ? "Join with a code, or host your own" : "Refreshes every few seconds"); };
            g.items.push_back(it);
        }
        rows.push_back(g);
        if (!s_.lan.empty()) {
            Group n{"Your network", "", {}};
            for (const auto &l : s_.lan) n.items.push_back(tile("lan:" + l.address, l.name, plural(int(l.players), "player", "players") + ", " + l.address, "menu:multi", [this, l] { join(CK::JoinAddress, l.address, l.name); }));
            rows.push_back(n);
        }
        s.columns = {rows};
        s.start_on = best ? "best" : "host";
        const std::string quick = best ? "lob:" + best->code : "";
        s.hero = [this, quick](const Item *it) {
            if (!it) return Words{};
            if (const auto *l = lobby_of(it->id == "best" ? quick : it->id)) {
                const std::string who = std::to_string(l->players) + " of " + std::to_string(l->capacity) + " players" + (l->ai ? ", plus computer cars" : "") + ".";
                Words w{.kicker = (l->name.empty() ? "Hosted by " + l->host : l->name + ", hosted by " + l->host), .title = l->track, .text = l->mode + ". " + who + (l->waiting_race ? " The race starts when you join." : l->racing && l->joinable() ? " They are racing" + (l->events ? ", event " + std::to_string(l->event) + " of " + std::to_string(l->events) : std::string()) + ". You join the next race." : l->events ? " An Eve of " + std::to_string(l->events) + " events." : ""),
                        .meta = std::string(speed(l->ping_ms)) + " connection, " + std::to_string(l->ping_ms) + " ms" + (l->mods ? ". Downloads " + plural(int(l->mods), "mod", "mods") + " first" : "") + (l->password ? ". Password" : "")};
                if (l->joinable()) w.button = "Join"; else w.text = state(*l) + ". " + w.text;
                return w;
            }
            if (it->id == "host") return Words{.title = "Host a lobby", .text = "You pick the race. Friends join with a five letter code, up to 128 cars.", .button = "Host"};
            if (it->id == "code") return Words{.title = "Join with a code", .text = "Ask the host for the code at the top of their lobby.", .button = "Type the code"};
            if (it->id == "addr") return Words{.title = "Join by address", .text = "For a game on your own network or a server you run.", .button = "Type the address"};
            if (it->id == "none") return Words{.title = it->name, .text = s_.lobby_list == Snapshot::LobbyList::Unavailable ? "The lobby list is not loading. You can still join with a code or address, or host your own." : hidden_ ? "Your filters hide all lobbies." : "Host one and make it public, and others will find you here.", .button = hidden_ ? "Show all" : ""};
            return Words{.title = it->name, .text = it->note + ".", .button = "Join"};
        };
        const Item *it = chosen(s);
        chosen_lobby_ = it && it->id.compare(0, 4, "lob:") == 0;
        s.picture = it && it->id == "best" && best ? track_picture(best->track) : "menu:multi";
        s.on[Key::X] = [this] { filters(); };
        s.on[Key::Y] = [this] { cfg().lobbies_sort = (cfg().lobbies_sort + 1) % 3; saved(); resort(); say(kSorts[cfg().lobbies_sort]); };
        s.hints = {{Key::A, it && it->id == "none" ? (hidden_ ? "Show all" : "Refresh") : it && it->id == "host" ? "Host" : it && (it->id == "code" || it->id == "addr") ? "Type" : "Join"}, {Key::X, "Search"}, {Key::Y, "Sort"}, {Key::B, "Home"}};
        s.back = [this] { home(); };
        return s;
    }
    const PublicLobby *lobby_of(const std::string &id) const {
        for (const auto &l : lobbies_) if (id == "lob:" + l.code) return &l;
        return nullptr;
    }

    // ---- joining, and when it does not work --------------------------------------------------------
    Screen joining() {
        Screen s;
        s.kind = Screen::Kind::Words;
        s.name = "joining";
        s.grow = true;
        s.title = "MULTIPLAYER";
        s.picture = "menu:multi";
        s.hero = [this](const Item *) {
            std::string now = s_.status;
            if (s_.map_downloading) now += ", " + std::to_string(s_.map_download_pct) + "%";
            return Words{.title = s_.is_host || joining_.empty() ? "Opening your lobby" : "Joining " + joining_, .text = now.empty() ? "Please wait." : now + ".", .key = Key::B, .button = "Cancel"};
        };
        s.hints = {{Key::B, "Cancel"}};
        s.back = [this] { menu_->cancel_join(); say("Cancelled"); };
        return s;
    }
    void fail() {
        failed_ = s_.error;
        failing_ = true;
        const auto kind = classify_online_error(s_.error, s_.can_match_content);
        std::string title = "Could not connect", text = s_.error, again = "Try again";
        switch (kind) {
        case OnlineError::Full: title = "This lobby is full"; text = "A seat may open after this race."; break;
        case OnlineError::Locked: title = "This lobby is locked"; text = "The host can unlock it for you."; break;
        case OnlineError::Version: title = "Different versions"; text = "You and the host have different versions of the game. Update the older one, then join again."; again.clear(); break;
        case OnlineError::NotFound: if (!typed_) { title = "This lobby has closed"; text.clear(); again.clear(); break; } title = "No lobby with that code"; text = "Check the five letters with the host. A code stops working when the lobby closes."; again = "Type it again"; break;
        case OnlineError::Content: title = "Different mods"; again = s_.can_match_content ? "Restart and join again" : "Try again"; break;
        case OnlineError::Removed: title = "The host removed you"; text = "You can join another lobby, or open your own."; again.clear(); break;
        case OnlineError::Password: title = has(text, "not the") ? "Wrong password" : "This lobby has a password"; text.clear(); again = "Type the password"; break;
        case OnlineError::FriendsOnly: title = "Friends only"; text = "Only the host's friends can join."; again.clear(); break;
        case OnlineError::HostLeft: title = "The lobby closed"; text = "The host closed the lobby."; again.clear(); break;
        case OnlineError::ConnectionLost: title = "Connection lost"; text = "You lost contact with the other players."; again = "Join again"; break;
        case OnlineError::TimedOut: title = "No answer"; text = "The host did not answer in time. Their connection may be slow."; break;
        case OnlineError::EventRunning: title = "They are racing"; text = "You can join as soon as this race ends."; break;
        default: if (inside_) { title = "The lobby closed"; again = "Join again"; } break;
        }
        if (inside_ && !s_.retryable_error && !s_.can_match_content) again.clear();
        const auto close = [this] { failing_ = false; menu_->cancel_join(); };
        Dialog d{.title = title, .text = text};
        if (!again.empty()) d.options.push_back({again, "", [this, kind] {
            failing_ = false;
            if (s_.can_match_content) { send(CK::MatchContent); return; }
            if (kind == OnlineError::NotFound) { menu_->cancel_join(); ask_code(); return; }
            failed_.clear();
            if (kind == OnlineError::Password) {
                failed_ = s_.error;
                ask_password([this](const std::string &t) { failed_.clear(); send(CK::Password, t); menu_->retry_join(); });
                return;
            }
            menu_->retry_join();
        }});
        d.options.push_back({"Back to Multiplayer", "", close});
        d.back = "Back";
        d.undo = close;
        open(std::move(d));
        sound_ = Sound::Error;
    }

    // ---- the lobby ---------------------------------------------------------------------------------
    bool me(unsigned slot) const { for (const auto &p : who_) if (p.slot == slot) return p.is_me; return false; }
    const game_frontend::Option *find_option(const std::string &id) const { for (const auto &o : s_.options) if (o.id == id) return &o; return nullptr; }
    std::string option_value(const std::string &id) const { const auto *o = find_option(id); return o ? o->value : ""; }
    int cars() const {
        const int n = int(who_.size()), ai = s_.lobby_ai_count;
        return ai < 0 || ai >= kUsual ? -1 : std::max(n, ai);
    }
    // All cars together, players included: the number stays while people come and go.
    std::vector<std::pair<std::string, int>> car_choices() const {
        std::vector<std::pair<std::string, int>> out{{"Default", kUsual}, {"Players only", 0}};
        for (const int all : {24, 32, 48, 64, 80, 128}) out.push_back({std::to_string(all), all});
        return out;
    }
    void step_cars(int d) {
        const auto all = car_choices();
        int at = 0;
        for (size_t i = 0; i < all.size(); ++i) if (all[i].second == s_.lobby_ai_count) at = int(i);
        const int n = int(all.size());
        set("ai_bots", std::to_string(all[size_t((at + d + n) % n)].second));
    }
    std::string car_name() const { return option_value("car"); }
    std::vector<std::string> waiting() const {
        std::vector<std::string> out;
        for (const auto &p : who_) if (!p.is_host && !p.waiting && !p.ready) out.push_back(p.driver + (p.fetching ? " (downloading files)" : ""));
        return out;
    }
    void leave() {
        if (s_.is_host && who_.size() > 1) {
            std::string next;
            for (const auto &p : who_) if (int(p.slot) == s_.next_host) next = p.driver;
            open({.title = "Leave lobby?", .text = next.empty() ? "The others go back to their menus." : next + " becomes the host, and the lobby goes on.",
                  .options = {{"Cancel", "", {}}, {"Leave", "", [this] { gone(); }, true}}, .back = "Cancel"});
            return;
        }
        open({.title = s_.is_host ? "Close lobby?" : "Leave lobby?", .text = s_.is_host ? "Nobody else is here." : "You can come back with the same code while it is open.",
              .options = {{"Cancel", "", {}}, {s_.is_host ? "Close lobby" : "Leave", "", [this] { gone(); }, true}}, .back = "Cancel"});
    }
    void gone() { inside_ = false; menu_->leave_online(); }
    Item quit_line() {
        Item it = action("quit_game", "Quit to desktop", "Leaves the lobby and closes the game.", [this] {
            open({.title = "Quit to desktop?", .text = s_.is_host && who_.size() > 1 ? "You leave the lobby. Another player becomes the host." : "You leave the lobby.",
                  .options = {{"Cancel", "", {}}, {"Quit", "", [this] { menu_->quit_game(); }, true}}, .back = "Cancel"});
        });
        it.red = true;
        return it;
    }
    bool alone() const { return who_.size() < 2; }
    // Alone in the lobby, the host drives until someone comes.
    bool drives_alone() const { return s_.is_host && alone() && !s_.evening.running; }
    void evening(const std::string &what) { send(CK::Evening, what); }
    std::string countdown() const {
        const auto &e = s_.evening;
        return e.held && e.running ? "Countdown stopped" : e.stage == Stage::Starting ? "Starting" : e.seconds_left >= 0 ? "Race in " + std::to_string(int(std::ceil(e.seconds_left))) + " s" : "";
    }
    void go() {
        if (s_.is_host && tab_ == TabEve && !s_.evening.running && !s_.evening.plan.empty()) { evening(s_.evening.stage == Stage::Over ? "again" : "start"); return; }
        if (drives_alone() && (s_.can_start || s_.can_force_start)) { if (!s_.evening.waits) evening("wait"); return; }
        if (!s_.is_host) {
            if (s_.map_downloading) { sound_ = Sound::Error; say("Still downloading files, " + std::to_string(s_.map_download_pct) + "%"); return; }
            if (!s_.ready && !s_.car_pic) { sound_ = Sound::Error; say("Pick a car first"); return; }
            send(CK::Ready, "", !s_.ready);
            say(s_.ready ? "Not ready" : "You are ready");
            return;
        }
        if (s_.can_start) { start(false); return; }
        if (!s_.can_force_start) { sound_ = Sound::Error; say(s_.status.empty() ? "Not everyone is here yet" : s_.status); return; }
        ask_unready();
    }
    void ask_unready() {
        const auto who = waiting();
        std::string names;
        for (size_t i = 0; i < std::min<size_t>(5, who.size()); ++i) names += (i ? ", " : "") + who[i];
        if (who.size() > 5) names += " and " + std::to_string(who.size() - 5) + " more";
        asked_ = who;
        open({.title = who.size() == 1 ? "1 player is not ready" : std::to_string(who.size()) + " players are not ready", .text = names + ".",
              .options = {{"Wait for them", "", {}}, {"Start without them", "", [this] { start(true); }}}, .back = "Wait"});
    }
    std::vector<std::string> asked_;   // the players the open question is about
    void refresh_unready() {           // they get ready or leave while the host decides
        if (asked_.empty()) return;
        if (!dialog_open_ || dialog_.back != "Wait") { asked_.clear(); return; }
        const auto who = waiting();
        if (who == asked_) return;
        const int focus = dialog_.focus;
        if (who.empty()) { asked_.clear(); close_dialog(); say("Everyone is ready"); return; }
        ask_unready();
        dialog_.focus = focus;
    }
    void start(bool force) { send(CK::Start, "", force); }
    void write() { write_chat(track_picture(s_.track_pic)); }
    unsigned my_seat() const { for (const auto &p : who_) if (p.is_me) return p.slot; return 255; }
    Screen room(int n) {
        Screen s;
        s.name = "lob" + std::to_string(n);
        s.title = s_.lobby_name.empty() ? "LOBBY" : s_.lobby_name;
        s.tabs = kTabs;
        s.tab = n;
        s.on_tab = [this](int to, int dir) { come_from(dir); tab_ = (to + int(kTabs.size())) % int(kTabs.size()); };
        s.right = s_.code.empty() ? "" : menu_->garage_code_hidden() ? "Code hidden" : "Code  " + s_.code;
        s.picture = track_picture(s_.track_pic);
        s.back = [this] { leave(); };
        s.on[Key::Start] = [this] { go(); };
        s.on[Key::Y] = [this] { come_from(1); chat_ = true; };
        if (s_.is_host && (s_.evening.seconds_left >= 0 || (s_.evening.held && s_.evening.running))) s.on[Key::X] = [this] { evening("hold"); };
        if (s_.can_watch) s.on[Key::X] = [this] { watch(); };
        return s;
    }
    void watch() { send(CK::Watch); say("Loading the race"); }
    Item watch_tile() { return setting_tile("watch", "Race", s_.watch_asked ? "Loading" : "Watch", "See it live", 3, [this] { if (s_.can_watch) watch(); }); }
    bool may_watch() const { return s_.can_watch || s_.watch_asked; }
    void room_hints(Screen &s, const char *a, bool turn) {
        s.hints.clear();
        if (a) s.hints.push_back({Key::A, a});
        if (turn) { s.hints.push_back({Key::LT, "Less"}); s.hints.push_back({Key::RT, "More"}); }
        if (s.on.count(Key::X)) s.hints.push_back({Key::X, s_.can_watch ? "Watch" : s_.evening.held ? "Go on" : "Stop countdown"});
        s.hints.push_back({Key::Start, start_word()});
        s.hints.push_back({Key::Y, "Chat"});
        s.hints.push_back({Key::B, "Leave"});
        if (const std::string in = countdown(); !in.empty()) s.status = in;
    }
    const char *start_word() const {
        if (!s_.is_host) return s_.ready ? "Not ready" : "Ready";
        if (tab_ == TabEve && !s_.evening.running && !s_.evening.plan.empty()) return s_.evening.stage == Stage::Over ? "Race it again" : "Start Eve";
        return drives_alone() ? "Drive while you wait" : s_.evening.running ? "Start now" : "Start race";
    }
    Screen lobby() {
        switch (tab_) {
        case TabEve: return eve();
        case TabPlayers: return people();
        case TabRules: return rules();
        case TabLobby: return settings();
        default: return race();
        }
    }
    // Only the host changes these; everyone sees them.
    Item hosted(Item it) {
        if (s_.is_host) return it;
        it.step = {};
        it.slide = {};
        it.press = [this] { sound_ = Sound::Error; say("Only the host can change this"); };
        return it;
    }
    Item setting_tile(const std::string &id, const std::string &name, const std::string &value, const std::string &note, int span, Done press, std::function<void(int)> step = {}) {
        Item it;
        it.id = id; it.name = name; it.value = value; it.note = note; it.span = span; it.press = std::move(press); it.step = std::move(step);
        return it;
    }
    void pick(const std::string &title, const std::string &text, const std::string &id, const std::vector<std::pair<std::string, int>> &list, int now) {
        Dialog d{.title = title, .text = text};
        for (const auto &[label, value] : list) {
            if (value == now) d.focus = int(d.options.size());
            d.options.push_back({label, value == now ? "Now" : "", [this, id, value] { set(id, std::to_string(value)); }});
        }
        open(std::move(d));
    }
    static std::string side_text(int role, const std::string &hunted) {
        return role == field_plan::kHunted ? "All drive a " + hunted : role == field_plan::kHunters ? "All against the " + hunted : "Host drives the " + hunted;
    }
    // Which side people play, and what the computer drivers drive.
    void field_dialog() {
        const auto *role = find_option("role"), *hunted = find_option("hunted_car"), *other = find_option("other_car");
        Dialog d{.title = role ? "SIDES AND CARS" : "THEIR CARS", .text = role ? "Pick the sides and what everybody drives." : "What the computer drivers drive."};
        if (role) {
            const int now = std::atoi(role->value.c_str());
            d.options.push_back({"Sides", side_text(now, role->help), [this, now, hunted = role->help] {
                pick("Sides", "", "role", {{side_text(0, hunted), 0}, {side_text(1, hunted), 1}, {side_text(2, hunted), 2}}, now);
            }});
            if (hunted) d.options.push_back({"The " + role->help, hunted->value.empty() ? "Usual car" : hunted->value, [this] { menu_->pick_field_car("hunted_car"); }});
        }
        if (other) d.options.push_back({role ? "The others" : "Pick a car", other->value.empty() ? "Mixed" : other->value, [this] { menu_->pick_field_car("other_car"); }});
        if ((role && role->value != "0") || (hunted && !hunted->value.empty()) || (other && !other->value.empty()))
            d.options.push_back({"Default", "", [this] { for (const char *id : {"role", "hunted_car", "other_car"}) set(id, "0"); }});
        d.options.push_back({"Close", "", {}});
        open(std::move(d));
    }
    int difficulty() const {
        const std::string v = option_value("difficulty");
        for (int i = 0; i < 5; ++i) if (v == match_rules::kDifficulty[i]) return i + 1;
        return 2;
    }
    std::string mode_name() const { return option_value("mode"); }
    std::string mode_picture() const {
        const int preset = s_.mutator_draft.preset_id;
        const std::string own = preset ? event_pictures::party(preset) : event_pictures::event(special_events::plain_name(mode_name()));
        return own.empty() ? track_picture(s_.track_pic) : own;
    }
    bool busy_ready() { if (!s_.ready) return false; sound_ = Sound::Error; say("Not while you are ready"); return true; }
    void garage() {
        if (busy_ready()) return;
        if (!menu_->open_online_garage(*fx_)) { sound_ = Sound::Error; say("Pick a car first"); }
    }
    Screen race() {
        Screen s = room(TabRace);
        Group a{"The race", s_.is_host ? "" : "Set by the host", {}}, b{"You", "", {}};
        Item track = setting_tile("track", "Track", s_.custom_map_title.empty() ? s_.track_pic : s_.custom_map_title, s_.custom_map_id.empty() ? "" : "Your own map", 3, [this] { menu_->choose_for_lobby(Menu::SubScreen::MapBrowser); }, [this](int d) { option("track", d); });
        track.picture = track_picture(s_.track_pic);
        Item mode = setting_tile("mode", "Mode", s_.dare ? "Dare" : mode_name(), s_.dare ? mode_name() : s_.mutator_draft.preset_id ? "Party mode" : "", 3, [this] { menu_->choose_for_lobby(Menu::SubScreen::ModeBrowser); }, [this](int d) { option("mode", d); });
        mode.picture = mode_picture();
        a.items = {hosted(track), hosted(mode)};
        static constexpr struct { const char *id, *name, *about; int a, b, c; } kGoals[] = {
            {"laps", "Laps", "How long the race is.", 3, 5, 10}, {"kills", "Kills to win", "First driver to this many wins.", 5, 10, 25}, {"time_limit", "Time limit", "The match ends when this runs out.", 180, 300, 600},
            {"flags", "Flags to win", "First driver to this many wins.", 3, 5, 10}, {"targets", "Targets", "How many hearses, buses, runaways or balls are in play.", -1, 4, 16}};
        for (const auto &g : kGoals) if (const auto *o = find_option(g.id)) {
            const auto name = [id = std::string(g.id)](int v) { return id == "time_limit" ? std::to_string(v / 60) + " minutes" : v < 0 ? std::string("All against 1") : std::to_string(v); };
            a.items.push_back(hosted(setting_tile(g.id, g.name, plain(o->value), "Same for everyone", 2, [this, g, name] {
                pick(g.name, g.about, g.id, {{"Default", 0}, {name(g.a), g.a}, {name(g.b), g.b}, {name(g.c), g.c}}, 9999);
            }, [this, id = std::string(g.id)](int d) { option(id, d); })));
        }
        if (const auto *pairs = find_option("pairs")) {
            const bool two = pairs->value == "1";
            a.items.push_back(hosted(setting_tile("pairs", "Per chain", two ? "Two players" : "One player", two ? "One in each car" : "The game steers the back car", 2,
                                                  [this, two] { set("pairs", two ? "0" : "1"); }, [this, two](int) { set("pairs", two ? "0" : "1"); })));
        }
        const int all = cars();
        Item ai = setting_tile("ai_bots", "Cars", all < 0 ? "Default" : std::to_string(all), all < 0 ? "Set by the game" : all > int(who_.size()) ? plural(all - int(who_.size()), "computer car", "computer cars") : "Players only", 2, [this] {
            pick("Cars", "", "ai_bots", car_choices(), s_.lobby_ai_count);
        }, [this](int d) { step_cars(d); });
        if (all >= 0) ai.bar = float(all) / float(battle_layout::kMaxCars);
        a.items.push_back(hosted(ai));
        if (s_.lobby_ai_count != 0 && find_option("difficulty")) a.items.push_back(hosted(setting_tile("difficulty", "Drivers", option_value("difficulty"), option_value("hunt") == "1" ? "Hunt the leader" : "Skill level", 2, [this] {
            Dialog d{.title = "DRIVERS", .text = "How good the computer drivers are.", .focus = difficulty() - 1};
            for (int i = 1; i <= 5; ++i) d.options.push_back({match_rules::kDifficulty[i - 1], i == difficulty() ? "Now" : "", [this, i] { set("difficulty", std::to_string(i)); }});
            const bool hunt = option_value("hunt") == "1";
            d.options.push_back({"Hunt the leader", hunt ? "On" : "Off", [this, hunt] { set("hunt", hunt ? "0" : "1"); }});
            open(std::move(d));
        }, [this](int d) { option("difficulty", d); })));
        if (const auto *other = find_option("other_car"); other && (s_.lobby_ai_count != 0 || find_option("role"))) {
            const auto *role = find_option("role");
            a.items.push_back(hosted(setting_tile("field", role ? "Sides and cars" : "Their cars", role ? side_text(std::atoi(role->value.c_str()), role->help) : other->value.empty() ? "Mixed" : other->value,
                                                  role ? "Who drives what" : "For all computer drivers", 2, [this] { field_dialog(); })));
        }
        if (s_.is_host || s_.dare) a.items.push_back(hosted(setting_tile("dare", "Dare", s_.dare ? "Playing one" : "Play one", s_.dare ? "First place wins the dare" : "Everyone drives the dare's car", 2, [this] { menu_->open_dares(frontend::DaresView::Pick); })));

        const auto *car = find_option("car"), *paint = find_option("paint");
        if (may_watch()) b.items.push_back(watch_tile());
        if (car) {
            Item it = setting_tile("car", "Car", car->value, "Any car, any class", 4, [this] { if (!busy_ready()) menu_->choose_for_lobby(Menu::SubScreen::CarBrowser); }, [this](int d) { if (!busy_ready()) option("car", d); });
            if (!on_grid()) { it.car = s_.car_pic; it.model = car->value; }  // there it stands on the grid
            b.items.push_back(it);
        } else if (find_option("assigned_car")) b.items.push_back(setting_tile("car", "Car", "School bus", "The host drives it here", 4, [this] { say("In Detention the host always drives the bus"); }));
        if (paint) b.items.push_back(setting_tile("paint", "Paint", plain(paint->value.compare(0, 6, "PAINT ") == 0 ? paint->value.substr(6) : paint->value), "On your car", 2, [this] { if (!busy_ready()) option("paint", 1); }, [this](int d) { if (!busy_ready()) option("paint", d); }));
        Item g = setting_tile("garage", "Garage", "Open garage", s_.ready ? "Not while you are ready" : "Upgrades, paint", 2, [this] { garage(); });
        g.picture = "menu:garage";
        b.items.push_back(g);
        b.items.push_back(setting_tile("chat", "Chat", s_.chat.empty() ? "Say hello" : plural(int(s_.chat.size()), "message", "messages"), "Read and write", 2, [this] { come_from(1); chat_ = true; }));
        if (s_.is_host && alone()) {
            const int at = s_.friends_only ? 2 : s_.public_lobby ? 0 : 1;
            const auto to = [this](int n) { set("who", kWho[size_t((n + 3) % 3)]); };
            a.items.push_back(setting_tile("open_to", "Who can join", kWhoNames[size_t(at)], "", 2, [to, at] { to(at + 1); }, [to, at](int d) { to(at + d); }));
        }
        if (drives_alone()) a.items.push_back(setting_tile("solo", "Start", "Race now", "Do not wait", 2, [this] { start(false); }));
        if (on_grid()) {
            s.kind = Screen::Kind::Grid;
            b.strip = true;
        }
        s.columns = {{a, b}};
        s.start_on = "track";
        s.hero = [this](const Item *) {
            const auto laps = option_value("laps");
            const int all = cars(), n = int(waiting().size());
            std::string text = mode_name() + (laps.empty() || laps == "GAME DEFAULT" ? "" : ", " + small(laps)) + ", " + (all < 0 ? plural(int(who_.size()), "player", "players") + " and the usual opponents" : plural(all, "car", "cars")) + ".";
            Words w{.kicker = s_.is_host ? "You are the host" : "Hosted by " + host_name(), .title = s_.custom_map_title.empty() ? s_.track_pic : s_.custom_map_title, .text = text, .key = Key::Start};
            w.meta = s_.map_downloading ? "Downloading files, " + std::to_string(s_.map_download_pct) + "%" : !s_.content_problem.empty() ? s_.content_problem : s_.is_host && n ? plural(n, "player is", "players are") + " not ready" : !s_.is_host || !s_.can_start ? s_.status : "";
            if (const std::string in = countdown(); !in.empty()) w.meta = in + (w.meta.empty() || w.meta == s_.status ? "" : ". " + w.meta);
            w.button = s_.is_host ? s_.can_rematch && !alone() && !s_.evening.running ? "Race again" : start_word() : s_.ready ? "You are ready" : "Ready";
            return w;
        };
        s.side = [this](const Box &b) { if (on_grid()) starting_grid(b); else panels(b); };
        const Item *it = chosen(s);
        room_hints(s, it && it->id == "chat" ? "Open" : "Choose", it && bool(it->step));
        return s;
    }
    // ---- the Eve: several races, points, a champion --------------------------------------------------
    static std::string laps_and_cars(const game_frontend::Evening::Event &e, int people) {
        return (e.laps ? plural(e.laps, "lap", "laps") + ", " : "") + (e.ai >= kUsual ? "default cars" : plural(std::max(e.ai, people), "car", "cars"));
    }
    void change_event(int i) {
        const auto &e = s_.evening;
        if (i >= int(e.plan.size())) return;
        const auto &ev = e.plan[size_t(i)];
        const std::string at = ":" + std::to_string(i);
        const int first = e.running ? e.next + 1 : 0;
        Dialog d{.title = std::to_string(i + 1) + ". " + ev.track, .text = ev.mode + ", " + laps_and_cars(ev, int(who_.size())) + ".", .back = "Done"};
        const auto list = [this, i](const std::string &title, const std::string &what, const std::vector<std::pair<std::string, int>> &all, int now) {
            return [this, i, title, what, all, now] {
                Dialog l{.title = title};
                for (const auto &[label, v] : all) { if (v == now) l.focus = int(l.options.size()); l.options.push_back({label, v == now ? "Now" : "", [this, i, what, v] { evening(what + ":" + std::to_string(i) + ":" + std::to_string(v)); }}); }
                open(std::move(l));
            };
        };
        d.options.push_back({"Laps", ev.laps ? std::to_string(ev.laps) : "Default", list("Laps", "laps", {{"Default", 0}, {"3", 3}, {"5", 5}, {"10", 10}, {"20", 20}}, ev.laps)});
        d.options.push_back({"Cars", laps_and_cars({.ai = ev.ai}, int(who_.size())), list("Cars", "ai", car_choices(), ev.ai)});
        if (i > first) d.options.push_back({"Earlier", "", [this, at, i] { evening("up" + at); choose("lob1", "ev" + std::to_string(i - 1)); }});
        if (i + 1 < int(e.plan.size())) d.options.push_back({"Later", "", [this, i] { evening("up:" + std::to_string(i + 1)); choose("lob1", "ev" + std::to_string(i + 1)); }});
        d.options.push_back({"Remove", "", [this, at] { evening("remove" + at); }, true});
        open(std::move(d));
    }
    void add_event() {
        const char *why = s_.evening.plan.size() >= 7 ? "An Eve has seven events at most" : s_.dare ? "A dare can not be part of an Eve" : !s_.custom_map_id.empty() ? "Your own map can not be part of an Eve" : nullptr;
        if (why) { sound_ = Sound::Error; say(why); return; }
        evening("add");
        say("Added " + s_.track_pic + ", " + mode_name());
    }
    void mix() {
        Dialog d{.title = "Random Eve", .text = s_.evening.plan.empty() ? "" : "This replaces the events here.", .focus = 0};
        for (const int n : {3, 5, 7}) d.options.push_back({std::to_string(n) + " events", "", [this, n] { evening("mix:" + std::to_string(n)); choose("lob1", "ev0"); }});
        open(std::move(d));
    }
    static constexpr std::array<const char *, 3> kWho{"public", "code", "friends"}, kWhoNames{"Everyone", "By code", "Past players"};
    Screen eve() {
        const auto &e = s_.evening;
        const int people = int(who_.size()), done = e.running ? e.next : e.stage == Stage::Over ? int(e.plan.size()) : 0;
        Screen s = room(TabEve);
        std::vector<Group> rows;
        if (e.running && e.choices.size() > 1 && e.stage != Stage::Racing && e.stage != Stage::Starting) {
            Group g{"Vote for event " + std::to_string(e.next + 1), "", {}};
            for (int i = 0; i < int(e.choices.size()); ++i) {
                const auto &c = e.choices[size_t(i)];
                const int votes = i < int(e.votes.size()) ? e.votes[size_t(i)] : 0;
                Item it = tile("vote" + std::to_string(i), c.track, c.mode + (votes ? ", " + plural(votes, "vote", "votes") : ""), track_picture(c.track), [this, i] { evening("vote:" + std::to_string(s_.evening.my_vote == i ? -1 : i)); });
                it.ticked = e.my_vote == i;
                g.items.push_back(it);
            }
            rows.push_back(g);
        }
        if (may_watch()) rows.push_back({"", "", {watch_tile()}});
        Group plan{e.plan.empty() ? "Events" : plural(int(e.plan.size()), "event", "events"), "", {}};
        for (int i = 0; i < int(e.plan.size()); ++i) {
            const auto &ev = e.plan[size_t(i)];
            const bool now = e.running && i == e.next;
            Item it = tile("ev" + std::to_string(i), std::to_string(i + 1) + ". " + ev.track, ev.mode, track_picture(ev.track), [this, i, done, now] {
                if (i < done) say("This event is over");
                else if (!s_.is_host) { sound_ = Sound::Error; say("Only the host can change this"); }
                else if (now) say("Change it on the Race page");
                else change_event(i);
            });
            it.ticked = i < done;
            plan.items.push_back(it);
        }
        if (s_.is_host && e.plan.size() < 7) { Item it = tile("add", "Add this race", s_.track_pic + ", " + mode_name(), "", [this] { add_event(); }); it.value = "+"; plan.items.push_back(it); }
        if (!s_.is_host && plan.items.empty()) { Item it = tile("none", "No Eve yet", "The host picks the events", "", [this] { say("The host picks the events"); }); it.value = "..."; plan.items.push_back(it); }
        rows.push_back(plan);
        if (s_.is_host) {
            Group g{"", "", {}};
            if (e.running) {
                g.items.push_back(setting_tile("skip", "This event", "Skip", "", 3, [this] { evening("skip"); }));
                g.items.push_back(setting_tile("stop", "Eve", "Stop", "", 3, [this] {
                    open({.title = "Stop the Eve?", .text = "The points are lost.", .options = {{"Cancel", "", {}}, {"Stop", "", [this] { evening("stop"); }, true}}, .back = "Cancel"});
                }));
            } else {
                g.items.push_back(setting_tile("mix", "Random Eve", "Pick for me", "", 3, [this] { mix(); }));
                if (!e.plan.empty()) g.items.push_back(setting_tile("clear", "Events", "Remove all", "", 3, [this] { evening("clear"); }));
            }
            Item votes = setting_tile("votes", "Votes", e.vote ? "On" : "Off", "", 3, [this] { evening("votes"); });
            votes.toggle = true; votes.on = e.vote;
            g.items.push_back(votes);
            rows.push_back(g);
        }
        s.columns = {rows};
        s.start_on = e.running && e.choices.size() > 1 ? "vote0" : e.plan.empty() ? "add" : "ev0";
        s.hero = [this, people, done](const Item *it) {
            const auto &e = s_.evening;
            // An event that is still to come says what it is.
            if (it && it->id.size() == 3 && it->id.compare(0, 2, "ev") == 0) if (const int i = it->id[2] - '0'; i >= 0 && i < int(e.plan.size()) && i >= done && !(e.running && i == e.next)) {
                const auto &ev = e.plan[size_t(i)];
                return Words{.kicker = "Event " + std::to_string(i + 1), .title = ev.track, .text = ev.mode + ", " + laps_and_cars(ev, people) + ".", .meta = countdown(), .key = Key::Start, .button = s_.is_host || !s_.ready ? start_word() : "You are ready"};
            }
            Words w{.key = Key::Start, .button = s_.is_host || !s_.ready ? start_word() : "You are ready"};
            if (e.stage == Stage::Over && !e.table.empty()) {
                w.kicker = "Champion"; w.title = e.table.front().name;
                w.text = plural(e.table.front().points, "point", "points") + ", " + plural(e.table.front().wins, "win", "wins") + ".";
            } else if (e.running && e.next < int(e.plan.size())) {
                size_t lead = 0;   // what the votes say so far; the plan wins a tie
                for (size_t i = 1; i < e.choices.size() && i < e.votes.size(); ++i) if (e.votes[i] > e.votes[lead]) lead = i;
                const auto &now = lead ? e.choices[lead] : e.plan[size_t(e.next)];
                w.kicker = "Event " + std::to_string(e.next + 1) + " of " + std::to_string(e.plan.size()); w.title = now.track;
                w.text = now.mode + ", " + laps_and_cars(now, people) + ".";
            } else { w.title = "Eve"; w.text = e.plan.empty() ? "Several races, one champion." : plural(int(e.plan.size()), "race", "races") + ", one champion."; }
            w.meta = countdown();
            return w;
        };
        s.side = [this](const Box &b) { table(b); };
        const Item *it = chosen(s);
        room_hints(s, it && it->id.compare(0, 4, "vote") == 0 && it->id != "votes" ? "Vote" : it && it->id == "add" ? "Add" : "Choose", false);
        return s;
    }
    void table(const Box &b) {
        const auto &e = s_.evening;
        if (e.table.empty() || !e.live.empty()) { panels(b); return; }
        const float row = 6 + 36 * text_, head = 24 + tall(kAll);
        const bool talk = text_ <= 1.4f;
        const int n = std::min(std::max(2, int(((talk ? b.h * 0.6f : b.h) - head - 8) / row)), int(e.table.size()));
        int mine = -1;
        for (int i = 0; i < int(e.table.size()); ++i) if (e.table[size_t(i)].me) mine = i;
        const Box top{b.x, b.y, b.w, head + row * float(n) + 10};
        panel(top, "Points", e.running ? "After " + std::to_string(e.next) + " of " + std::to_string(e.plan.size()) : "Final");
        for (int i = 0; i < n; ++i) {
            const int at = i == n - 1 && mine >= n ? mine : i;   // I am always on it
            const auto &r = e.table[size_t(at)];
            const float y = top.y + head + row * (float(i) + 0.5f);
            const float right = fit(kStrong, b.x + b.w - 24, y, b.w * 0.2f, kText, std::to_string(r.points), 1);
            const float last = r.last ? fit(kBody, b.x + b.w - 44 - right, y, b.w * 0.2f, kGood, "+" + std::to_string(r.last), 1) : 0;
            fit(kStrong, b.x + 28, y, b.w - right - last - 90, r.me ? kAccent : r.person ? kText : kGrey, std::to_string(at + 1) + "  " + r.name);
        }
        if (talk) chat_under(b, top, row, head);
    }
    std::string host_name() const { for (const auto &p : who_) if (p.is_host) return p.driver; return "someone"; }
    std::string player_state(const Who &p) const {
        return p.fetching ? "Downloading files" : p.waiting ? "Next race" : p.is_host ? "Host" : p.ready ? "Ready" : "Not ready";
    }
    // ---- everyone in their own car on the starting grid ------------------------------------------
    static constexpr int kOnGrid = 8;
    struct Parked { std::string id; crisp::Glide x, y, w, light; float born = 0, gone = -1; Who who; };
    struct Bubble { std::string text; float t = 0; };
    bool on_grid() const { return text_ <= 1.15f && W_ >= 1700; }  // otherwise the names stand in a list
    bool stands(unsigned slot) const { for (const auto &c : cars_) if (c.gone < 0 && c.who.slot == slot) return true; return false; }
    std::string model_of(uint32_t number) const {
        for (const auto &c : s_.car_catalog) if (frontend::wears(c, number)) return c.model;
        return {};
    }
    void park(const Box &b) {
        std::vector<const Who *> in;
        for (const auto &p : who_) if (int(in.size()) < kOnGrid) in.push_back(&p);
        for (const auto &p : who_) if (p.is_me && !in.empty() && std::find(in.begin(), in.end(), &p) == in.end()) in.back() = &p;
        const bool first = cars_.empty();
        std::set<std::string> here;
        for (size_t i = 0; i < in.size(); ++i) {
            const std::string id = key_of(*in[i]);
            here.insert(id);
            auto c = std::find_if(cars_.begin(), cars_.end(), [&](const Parked &p) { return p.id == id && p.gone < 0; });
            const bool fresh = c == cars_.end();
            if (fresh) { c = cars_.insert(cars_.end(), Parked{}); c->id = id; c->born = now_ + (first ? 0.055f * float(i) : 0.0f); }
            // front, back, front, back: the first is nearest
            const bool back = i % 2;
            const float k = float(i / 2), w = b.w * (back ? 0.27f : 0.33f);
            const float x = b.x + (back ? b.w * 0.13f : -b.w * 0.03f) + k * b.w * (back ? 0.235f : 0.25f), y = b.y + b.h * (back ? 0.34f : 0.77f);
            if (fresh) { c->x.jump(x); c->y.jump(y); c->w.jump(w); }
            else { if (c->x.to != x) c->x.go(x, now_, 0.5f); if (c->y.to != y) c->y.go(y, now_, 0.5f); if (c->w.to != w) c->w.go(w, now_, 0.5f); }
            c->who = *in[i];
            const float lit = (in[i]->ready || in[i]->is_host) && !in[i]->fetching ? 1.0f : 0.0f;
            if (fresh) c->light.jump(0);
            if (c->light.to != lit) c->light.go(lit, now_ , 0.35f);
        }
        for (auto &c : cars_) if (c.gone < 0 && !here.count(c.id)) c.gone = now_;
        std::erase_if(cars_, [&](const Parked &c) { return c.gone >= 0 && (still_ || now_ - c.gone > 0.6f); });
    }
    void starting_grid(const Box &b) {
        if (!s_.evening.live.empty()) {  // the others race: how it goes, and the chat beside it
            const float row = 6 + 36 * text_, head = 24 + tall(kAll), half = (b.w - 14) * 0.5f;
            const Box right{b.x + half + 14, b.y + 10, half, b.h - 10};
            live({b.x, b.y + 10, half, b.h - 10}, row, head, false);
            panel(right, "Chat", "");
            lines_of_chat({right.x, right.y + head, right.w, right.h - head - 10});
            return;
        }
        park(b);
        dl_->PushClipRect(P(-ox_ / u_, 134), P(b.x + b.w + 24, 1080), true);
        std::vector<const Parked *> order;
        for (const auto &c : cars_) order.push_back(&c);
        std::stable_sort(order.begin(), order.end(), [&](const Parked *l, const Parked *r) { return l->y.at(now_) < r->y.at(now_); });
        struct Label { const Parked *c; float x, top, a; };
        std::vector<Label> labels;
        for (const Parked *c : order) {
            const float in = still_ ? 1 : std::clamp((now_ - c->born) / 0.95f, 0.0f, 1.0f), away = c->gone < 0 ? 0 : std::clamp((now_ - c->gone) / 0.6f, 0.0f, 1.0f);
            const float a = std::min(1.0f, in * 5) * (1 - away), w = c->w.at(now_), x = c->x.at(now_) + (1 - crisp::ease(in)) * b.w * 0.8f - away * away * b.w * 0.5f, y = c->y.at(now_);
            const auto pic = car_portrait({model_of(c->who.vehicle_num), c->who.vehicle_num, 0, -1, c->who.paint});
            const float h = w / (pic.ok() ? std::max(0.5f, pic.aspect) : 1.7f), y0 = y - h * 0.5f;
            if (pic.ok()) dl_->AddImage(ImTextureID(pic.tex), P(x, y0), P(x + w, y0 + h), ImVec2(pic.u0, pic.v0), ImVec2(pic.u1, pic.v1), crisp::alpha(IM_COL32_WHITE, a));
            if (const float lit = c->light.at(now_) * a; lit > 0.01f && !contrast_) {
                const float hx = x + w * 0.17f, hy = y0 + h * 0.60f, s = 0.4f + 0.6f * c->light.at(now_);
                crisp::shadow(dl_, P(hx - w * 0.15f * s, hy - w * 0.07f * s), P(hx + w * 0.07f * s, hy + w * 0.07f * s), w * 0.14f * s * u_, rgb(0xffd97a, int(170 * lit)), false);
                crisp::shadow(dl_, P(hx - w * 0.05f * s, hy - w * 0.035f * s), P(hx + w * 0.045f * s, hy + w * 0.035f * s), w * 0.06f * s * u_, rgb(0xfff3c4, int(245 * lit)), false);
            }
            labels.push_back({c, x + w * 0.5f, y - w * 0.215f, a});
        }
        for (const auto &l : labels) {
            const auto &p = l.c->who;
            const std::string more = p.fetching ? "  " + std::to_string(p.download_pct) + "%" : p.waiting ? "  Next race" : "";
            const std::string name = crisp::ellipsis(kStrong, p.is_me ? "You" : p.driver, 230 * u_);
            const float dot = p.speaking ? 20.0f : 0.0f, wn = wide(kStrong, name), w = wn + wide(kBody, more) + dot + 28, x = l.x - w * 0.5f, y = l.top - 20;
            dl_->AddRectFilled(P(x, y - 20), P(x + w, y + 20), crisp::alpha(kInk, l.a * 0.85f), 8 * u_);
            if (p.speaking) dl_->AddCircleFilled(P(x + 20, y), 6 * u_, crisp::alpha(kGood, l.a), 20);
            put(kStrong, x + 14 + dot, y - tall(kStrong) * 0.5f, crisp::alpha((p.ready || p.is_host) && !p.fetching ? kGood : p.is_me ? kAccent : kText, l.a), name);
            if (!more.empty()) put(kBody, x + 14 + dot + wn, y - tall(kBody) * 0.5f, crisp::alpha(kAccent, l.a), more);
        }
        for (const auto &l : labels) {
            const auto it = bubbles_.find(l.c->who.slot);
            if (it == bubbles_.end() || l.c->gone >= 0) continue;
            const float t = now_ - it->second.t, stay = 3.5f + 0.04f * float(it->second.text.size());
            if (t > stay) continue;
            const float a = std::min(1.0f, std::min(t / 0.12f, (stay - t) / 0.25f)) * l.a, pop = still_ ? 1 : 0.5f + 0.5f * std::min(1.12f, crisp::ease(t / 0.22f) * (1.12f - 0.12f * std::min(1.0f, t / 0.32f)));
            const auto lines = crisp::wrap(kBody, it->second.text, 380 * u_, 2);
            float w = 0;
            for (const auto &s : lines) w = std::max(w, wide(kBody, s));
            const float bw = (w + 36) * pop, bh = (tall(kBody) * float(lines.size()) + 16) * pop, foot = l.top - 52, x = std::clamp(l.x - bw * 0.5f, 60.0f, std::max(60.0f, b.x + b.w + 16 - bw));
            const ImU32 paper = crisp::alpha(rgb(0xf5f7fa), a);
            dl_->AddRectFilled(P(x, foot - bh), P(x + bw, foot), paper, 14 * u_);
            dl_->AddTriangleFilled(P(l.x - 10, foot - 1), P(l.x + 10, foot - 1), P(l.x, foot + 11), paper);
            if (pop > 0.9f) for (size_t k = 0; k < lines.size(); ++k) put(kBody, x + 18, foot - bh + 8 + tall(kBody) * float(k), crisp::alpha(rgb(0x14171c), a), lines[k]);
        }
        dl_->PopClipRect();
        if (const int more = int(who_.size()) - kOnGrid; more > 0) fit(kStrong, b.x + b.w, 424, 300, kText, "and " + std::to_string(more) + " more", 1);
    }
    void panels(const Box &b) {
        const float row = 6 + 36 * text_, head = 24 + tall(kAll);
        const bool talk = text_ <= 1.4f;
        if (!s_.evening.live.empty()) { live(b, row, head, talk); return; }
        const int fits = std::max(1, int(((talk ? b.h * 0.55f : b.h) - head - 8) / row)), n = std::min(fits, int(who_.size()));
        const Box top{b.x, b.y, b.w, head + row * float(n) + 10};
        const int all = cars();
        panel(top, plural(int(who_.size()), "player", "players"), all < 0 ? "Room for " + std::to_string(s_.lobby_capacity) : std::to_string(all) + " cars");
        for (int i = 0; i < n; ++i) {
            const auto &p = who_[size_t(i)];
            const float y = top.y + head + row * (float(i) + 0.5f);
            const bool ok = p.ready || p.is_host;
            const float right = fit(kBody, b.x + b.w - 24, y, b.w * 0.45f, p.fetching ? kAccent : ok ? kGood : kGrey, player_state(p), 1);
            if (p.speaking) dl_->AddCircleFilled(P(b.x + 14, y), 6 * u_, kGood, 20);
            const float used = fit(kStrong, b.x + 28, y, b.w - right - 80, p.is_me ? kAccent : kText, p.driver + (p.is_me ? " (you)" : ""));
            const float left = b.w - right - used - 110;
            if (left > 120 && text_ < 1.3f) fit(kBody, b.x + 28 + used + 20, y, left, kGrey, p.car);
        }
        if (talk) chat_under(b, top, row, head);
    }
    void chat_under(const Box &b, const Box &top, float row, float head) {
        const Box low{b.x, top.y + top.h + 12, b.w, b.y + b.h - top.y - top.h - 12};
        if (low.h > head + row) { panel(low, "Chat", ""); lines_of_chat({low.x, low.y + head, low.w, low.h - head - 10}); }
    }
    // The others race: how it goes, for who came in the middle of it.
    void live(const Box &b, float row, float head, bool talk) {
        const auto &e = s_.evening;
        const int n = std::min(std::max(1, int(((talk ? b.h * 0.55f : b.h) - head - 8) / row)), int(e.live.size()));
        const Box top{b.x, b.y, b.w, head + row * float(n) + 10};
        const int lap = e.live.front().laps + 1;
        panel(top, "Racing now", e.live_laps ? "Lap " + std::to_string(std::min(lap, e.live_laps)) + " of " + std::to_string(e.live_laps) : plural(e.live_cars, "car", "cars"));
        for (int i = 0; i < n; ++i) {
            const auto &c = e.live[size_t(i)];
            const float y = top.y + head + row * (float(i) + 0.5f);
            const float right = fit(kBody, b.x + b.w - 24, y, b.w * 0.3f, c.finished ? kGood : kGrey, c.finished ? "Finished" : c.out ? "Out" : e.live_laps ? plural(c.laps, "lap", "laps") : "In", 1);
            fit(kStrong, b.x + 28, y, b.w - right - 80, kText, (e.live_laps ? std::to_string(i + 1) + "  " : "") + c.name);
        }
        if (talk) chat_under(b, top, row, head);
    }
    void lines_of_chat(const Box &b) { chat_lines(b, s_.chat, my_seat()); }

    // ---- who is here -------------------------------------------------------------------------------
    static std::string key_of(const Who &p) { return std::to_string(p.slot) + ":" + std::to_string(p.identity); }
    void about(const Who &p) {
        if (p.is_me) { say("You"); return; }
        Dialog d{.title = p.driver, .text = p.car + (p.is_host ? "" : ", " + std::to_string(p.ping_ms) + " ms") + "."};
        d.options.push_back({"Back", "", {}});
        const bool off = p.muted;
        if (off && (s_.muted || s_.deafened)) d.options.push_back({"Everyone is muted", "", [this] { tab_ = TabLobby; choose("lob4", "mute"); }});
        else d.options.push_back({off ? "Unmute" : "Mute", "", [this, p, off] { send(CK::MutePlayer, key_of(p), !off); say(off ? "You can hear " + p.driver + " again" : "You do not hear " + p.driver + " any more"); }});
        if (s_.is_host) {
            d.options.push_back({"Make host", "", [this, p] {
                open({.title = "Make " + p.driver + " the host?", .text = "They pick the race and the rules from then on. You stay in the lobby.",
                      .options = {{"Cancel", "", {}}, {"Make host", "", [this, p] { send(CK::MakeHost, key_of(p)); }}}, .back = "Cancel"});
            }});
            d.options.push_back({"Remove player", "", [this, p] {
                open({.title = "Remove " + p.driver + "?", .text = "They cannot come back until this lobby closes.",
                      .options = {{"Cancel", "", {}}, {"Remove", "", [this, p] { send(CK::Kick, key_of(p)); }, true}}, .back = "Cancel"});
            }, true});
        }
        open(std::move(d));
    }
    Screen people() {
        Screen s = room(TabPlayers);
        s.kind = Screen::Kind::Lines;
        std::vector<std::vector<Group>> cols(narrow() ? 2 : W_ > 2700 ? 4 : 3);
        for (auto &c : cols) c.push_back({});
        for (size_t i = 0; i < who_.size(); ++i) {
            const Who p = who_[i];
            Item it;
            it.id = "who:" + key_of(p);
            it.name = p.driver + (p.is_me ? " (you)" : "");
            it.value = p.muted ? "Muted" : p.speaking ? "Talking" : player_state(p);
            it.help = p.car + ". " + player_state(p) + "." + (p.is_host ? "" : " " + std::string(speed(p.ping_ms)) + " connection, " + std::to_string(p.ping_ms) + " ms.") + (int(p.slot) == s_.next_host ? " Takes over if the host leaves." : "");
            it.press = [this, p] { about(p); };
            cols[i % cols.size()][0].items.push_back(it);
        }
        s.columns = cols;
        s.hero = [](const Item *it) { return Words{.title = it ? it->name : "", .text = it ? it->help : ""}; };
        s.status = plural(int(who_.size()), "player", "players") + ", room for " + std::to_string(s_.lobby_capacity);
        room_hints(s, "Options", false);
        return s;
    }

    // ---- rules and room ----------------------------------------------------------------------------
    Item rule(const char *id, const char *name, const char *help) {
        const auto *o = find_option(id);
        Item it = flips(id, name, help, o && o->value == "ON", Done([this, id = std::string(id)] { option(id, 1); }));
        return hosted(it);
    }
    void tune(std::vector<Item> &to, const char *id, const char *name, const char *help, netplay_hooks::Tune which) {
        const auto *o = find_option(id);
        if (!o) return;
        const auto r = netplay_hooks::tune_ranges[which];
        const float v = std::strtof(o->value.c_str(), nullptr) * 4;
        Item it;
        it.id = id; it.name = name; it.help = help;
        it.value = which == netplay_hooks::ChickenReload ? times(v / 4).substr(0, times(v / 4).size() - 1) + "s" : times(v / 4);
        it.bar = std::clamp((v - float(r.lo)) / float(std::max(1, r.hi - r.lo)), 0.0f, 1.0f);
        it.press = [] {};
        it.step = [this, id = std::string(id)](int d) { option(id, d); };
        to.push_back(hosted(it));
    }
    Screen &kept(Screen &s) {
        s.hero = [](const Item *it) { return Words{.title = it ? it->name + (it->value.empty() || it->quiet ? "" : ": " + it->value) : "", .text = it ? it->why.empty() ? it->help : it->why : ""}; };
        const Item *it = chosen(s);
        room_hints(s, !it || !it->why.empty() ? nullptr : it->toggle ? "Turn on or off" : it->bar >= 0 ? nullptr : "Open", it && it->step && !it->toggle);
        return s;
    }
    Screen rules() {
        Screen s = room(TabRules);
        s.kind = Screen::Kind::Lines;
        std::vector<Item> who, hurt, guns, more;
        Item most;
        most.id = "players"; most.name = "Most players"; most.help = "How many people can be here at once. Computer cars are extra.";
        most.value = std::to_string(s_.lobby_capacity);
        most.bar = float(s_.lobby_capacity - 2) / 126;
        most.press = [] {};
        most.step = [this](int d) { option("players", d); };
        most.slide = [this](float f) { set("players", std::to_string(2 + int(std::lround(f * 126)))); };
        who.push_back(hosted(most));
        if (find_option("driver_names")) who.push_back(rule("driver_names", "Names over cars", "Shows who is who while you race."));
        hurt.push_back(rule("rule_damage", "Unbreakable cars", "Cars bend and lose parts but never stop."));
        hurt.push_back(rule("rule_durability", "Bigger cars are tougher", "Big cars take more hits before they wreck."));
        hurt.push_back(rule("rule_recovery", "Manual reset", "On: press a button to reset a stuck car. Off: it resets by itself."));
        guns.push_back(rule("rule_turbo", "Turbo", "A button for a burst of speed."));
        tune(guns, "tune_turbo", "Turbo strength", "How hard turbo pushes.", netplay_hooks::TurboStrength);
        guns.push_back(rule("rule_chicken", "Chicken launcher", "Everyone can fire exploding chickens."));
        tune(guns, "tune_reload", "Time to reload", "Seconds between chickens.", netplay_hooks::ChickenReload);
        tune(guns, "tune_force", "Blast", "How far a chicken throws a car.", netplay_hooks::ChickenForce);
        tune(guns, "tune_size", "Blast size", "How wide the blast is.", netplay_hooks::ChickenSize);
        Item own = action("custom", "Custom rules", "Gravity, grip, zones, rounds and more. Everyone in the lobby gets them.", [this] { menu_->choose_for_lobby(Menu::SubScreen::RulesDrawer); });
        if (!s_.is_host) own = hosted(own);
        if (*mutator::preset_match(s_.mutator_draft.preset_id) || s_.dare) own.why = "This mode keeps its own rules.";
        more.push_back(own);
        s.columns = {{{"Drivers", "", who}, {"Damage", "", hurt}}, {{"Weapons", "", guns}, {"More", "", more}}};
        if (!s_.is_host) s.status = "The host sets the rules";
        return kept(s);
    }
    Screen settings() {
        Screen s = room(TabLobby);
        s.kind = Screen::Kind::Lines;
        std::vector<Item> a, b;
        if (s_.is_host) {
            a.push_back(action("name", "Lobby name", "", [this] {
                start_typing("Lobby name", "", s_.lobby_name, 24, [this](const std::string &t) { set("lobby_name", t); });
                typing_.picture = track_picture(s_.track_pic);
            }, s_.lobby_name.empty() ? "None" : s_.lobby_name));
            a.push_back(choice("who", "Who can join", "", {kWhoNames.begin(), kWhoNames.end()}, s_.friends_only ? 2 : s_.public_lobby ? 0 : 1, [this](int to) { set("who", kWho[size_t(to)]); }));
            a.push_back(action("password", "Password", "", [this] {
                start_typing("Password", "Leave it empty for none", menu_->garage_code_hidden() ? "" : s_.password, 24, [this](const std::string &t) { set("password", t); say(t.empty() ? "No password" : "Password set"); });
                typing_.picture = track_picture(s_.track_pic);
                capital_ = false;
            }, s_.password_kept ? "Set" : s_.password.empty() ? "None" : menu_->garage_code_hidden() ? "Hidden" : s_.password));
            a.push_back(flips("auto", "Start by itself", "The race starts when enough players are here.", s_.evening.auto_start, Done([this] { evening("auto"); })));
            {
                Item it;
                it.id = "start_at"; it.name = "Players needed"; it.value = std::to_string(s_.evening.start_at); it.bar = float(s_.evening.start_at - 2) / 14;
                it.press = [] {};
                it.step = [this](int d) { evening("start_at:" + std::to_string(s_.evening.start_at + d)); };
                it.slide = [this](float f) { evening("start_at:" + std::to_string(2 + int(std::lround(f * 14)))); };
                a.push_back(it);
            }
            a.push_back(flips("lock_room", "Lock lobby", "Nobody else can come in, even with the code.", s_.room_locked, Done([this] { send(CK::LockRoom, "", !s_.room_locked); })));
            a.push_back(flips("late_join", "Join while racing", "New players wait in the lobby and drive the next race.", s_.late_join, Done([this] { send(CK::LateJoin, "", !s_.late_join); })));
            if (find_option("skip_stuck")) a.push_back(action("skip_stuck", "Skip a stuck download", "Start without a player whose download stopped.", [this] { option("skip_stuck", 1); say("Not waiting for them any more"); }));
        }
        if (!s_.code.empty()) {
            a.push_back(flips("hide_code", "Hide the code", "Leaves the code out of the corner, for streaming.", menu_->garage_code_hidden(), Done([this] { menu_->hide_garage_code(!menu_->garage_code_hidden()); })));
            a.push_back(action("invite", "Copy invite link", "Paste it into Discord or any chat. It opens the game in this lobby.", [this] { ImGui::SetClipboardText(join_link::web(s_.code).c_str()); say("Copied the invite link"); }));
            a.push_back(action("copy", "Copy the code", "Paste it into a message to your friends.", [this] { ImGui::SetClipboardText(s_.code.c_str()); say(menu_->garage_code_hidden() ? "Copied the code" : "Copied " + s_.code); }));
        }
        Item bye = action("leave", s_.is_host && who_.size() < 2 ? "Close lobby" : "Leave lobby", s_.is_host ? "If others are here, one of them becomes the host." : "You can come back with the code.", [this] { leave(); });
        bye.red = true;
        a.push_back(bye);
        a.push_back(quit_line());
        Item mic = flips("mic", "Microphone", "Everyone in the lobby hears you while it is on.", s_.microphone_enabled, Done([this] { send(CK::MicrophoneEnabled, "", !s_.microphone_enabled); }));
        if (!s_.voice) mic.why = "Voice is not available here.";
        else if (s_.microphone_enabled && s_.deafened) mic.help = "Off while everyone is muted.";
        else if (s_.microphone_enabled && !s_.microphone_capture) mic.help = "No sound is coming in. Check that the game may use the microphone, and which one is chosen in your computer's settings.";
        b.push_back(mic);
        b.push_back(flips("mute", "Mute everyone", "You do not hear anyone. They still hear you if your microphone is on.", s_.muted, Done([this] { send(CK::Muted, "", !s_.muted); })));
        b.push_back(flips("deafen", "Mute everyone and me", "You do not hear anyone and they do not hear you.", s_.deafened, Done([this] { send(CK::Deafened, "", !s_.deafened); })));
        const Done loud = [this] { fx_->audio = true; send(CK::VoiceVolume, "", false, float(cfg().voice_volume)); };
        b.push_back(range("voicevolume", "Voice volume", "How loud the other players are.", cfg().voice_volume, 0, 200, 5, percent, loud));
        b.push_back(on_off("voicefocus", "Lower game sound for voices", "Engines and music go quieter so you can hear them.", cfg().lower_game_during_voice, [this] { fx_->audio = true; }));
        s.columns = {{{"Lobby", "", a}}, {{"Voice", "", b}}};
        s.status = s_.route;
        return kept(s);
    }

    Screen talk() { return chat_page(s_.lobby_name.empty() ? "LOBBY" : s_.lobby_name, track_picture(s_.track_pic), s_.chat, my_seat()); }

    // ---- over an online race -----------------------------------------------------------------------
    Screen racing() {
        Screen s;
        s.name = "netrace";
        s.title = "ONLINE RACE";
        const bool loading = s_.phase == Phase::Loading || s_.phase == Phase::WaitingForStart, over = s_.phase == Phase::Results;
        if (loading || over) {
            s.kind = Screen::Kind::Words;
            s.picture = track_picture(s_.track_pic);
            s.hero = [this, over](const Item *) {
                Words w{.title = over ? "Back to lobby" : s_.track_pic, .text = over ? "Please wait." : "Starting for everyone."};
                if (s_.is_host && !over) { w.key = Key::B; w.button = "Cancel"; }
                return w;
            };
            if (s_.is_host && !over) { s.hints = {{Key::B, "Cancel"}}; s.back = [this] { send(CK::EndEvent); }; }
            else { s.hints = {{Key::B, "Leave"}}; s.back = [this] { ask_quit(); }; }
            return s;
        }
        s.kind = Screen::Kind::Menu;
        s.over_race = true;
        s.kicker = "Race still running";
        s.head = s_.track_pic;
        s.text = mode_name() + ", " + plural(int(who_.size()), "player", "players") + ".";
        Group g;
        g.items.push_back(action("resume", "Resume", "", [this] { fx_->close = true; }));
        g.items.push_back(action("write", "Write a message", "", [this] { write(); }));
        g.items.push_back(flips("mic", "Microphone", "", s_.microphone_enabled, Done([this] { send(CK::MicrophoneEnabled, "", !s_.microphone_enabled); })));
        g.items.push_back(flips("mute", "Mute everyone", "", s_.muted, Done([this] { send(CK::Muted, "", !s_.muted); })));
        if (s_.is_host) g.items.push_back(action("end", "End race for everyone", "", [this] {
            open({.title = "End race?", .text = "Everyone goes back to the lobby.", .options = {{"Cancel", "", {}}, {"End race", "", [this] { send(CK::EndEvent); }, true}}, .back = "Cancel"});
        }));
        else if (s_.can_rejoin_lobby) g.items.push_back(action("withdraw", "Back to lobby", "", [this] {
            open({.title = "Go back to the lobby?", .text = "You keep your place for the next race.", .options = {{"Cancel", "", {}}, {"Back to lobby", "", [this] { send(CK::RejoinLobby); }, true}}, .back = "Cancel"});
        }));
        Item bye = action("leave", "Leave lobby", "", [this] { ask_quit(); });
        bye.red = true;
        g.items.push_back(bye);
        g.items.push_back(quit_line());
        s.columns = {{g}};
        s.side = [this](const Box &b) { panels(b); };
        s.back = [this] { fx_->close = true; };
        s.hints = {{Key::A, "Select"}, {Key::B, "Resume"}};
        return s;
    }
    void ask_quit() {
        open({.title = "Leave lobby?", .text = s_.is_host && who_.size() > 1 ? "The race ends for you, and someone else becomes the host." : "The others keep racing.",
              .options = {{"Cancel", "", {}}, {"Leave", "", [this] { gone(); }, true}}, .back = "Cancel"});
    }

    Snapshot s_;
    std::vector<Who> who_;
    Place place_ = Place::Browser;
    int tab_ = 0, hidden_ = 0;
    bool eve_shown_ = false;   // the lobby opened its Eve page by itself, once per stay
    bool chat_ = false, failing_ = false, inside_ = false, chosen_lobby_ = false, typed_ = false;
    uint32_t seen_chat_ = 0;
    std::vector<Parked> cars_;             // on the starting grid, those just leaving included
    std::map<unsigned, Bubble> bubbles_;   // what each player said last
    std::string failed_, told_, joining_, search_;
    std::vector<PublicLobby> lobbies_;
    std::vector<std::string> order_;
};

}  // namespace

void race_begins(const Snapshot &s) {
    std::string mode, players = plural(int(s.players.size()), "player", "players");
    for (const auto &o : s.options) if (o.id == "mode") mode = o.value;
    // During an Eve the countdown has already shown the red lamps.
    page_kit::start_cover(upper(s.custom_map_title.empty() ? s.track_pic : s.custom_map_title), track_picture(s.track_pic), mode.empty() ? players : mode + ", " + players, mode, s.evening.running ? 2 : 1);
}

std::unique_ptr<frontend::HubPage> create() { return std::make_unique<Online>(); }

}  // namespace online_screens
