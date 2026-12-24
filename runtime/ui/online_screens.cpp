// online_screens.cpp - see online_screens.h. What it shows comes from game_frontend::Snapshot; what it does are
// game_frontend::Command. The words and the order are docs/mockups/unified_ui/to-build/index.html (multi, lob0-3, who, chat).
#include "online_screens.h"

#include <algorithm>
#include <cmath>

#include "../../src/mutator_schema.h"
#include "../../src/netplay_invariants.h"
#include "../../src/netplay_online_wire.h"
#include "../../src/special_events.h"
#include "../../src/netplay_hooks.h"
#include "event_pictures.h"
#include "menu_pictures.h"
#include "screen_kit.h"
#include "ui_preview.h"

namespace online_screens {
// What went wrong, from the session's own sentence.
enum class OnlineError { None, Generic, NotFound, Full, Version, Content, Removed, HostLeft, ConnectionLost, TimedOut, EventRunning };
static bool has(const std::string &s, const char *needle) { return s.find(needle) != std::string::npos; }
static OnlineError classify_online_error(const std::string &m, bool can_match_content) {
    if (m.empty()) return OnlineError::None;
    if (can_match_content || has(m, "content") || has(m, "mod manifest") || has(m, "gameplay packages")) return OnlineError::Content;
    if (has(m, "Removed from the lobby")) return OnlineError::Removed;
    if (has(m, "host closed the game")) return OnlineError::HostLeft;
    if (has(m, "Lost connection") || has(m, "stopped receiving") || has(m, "Could not reach the internet")) return OnlineError::ConnectionLost;
    if (has(m, "different game version") || has(m, "older lobby")) return OnlineError::Version;
    if (has(m, "is full")) return OnlineError::Full;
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
constexpr int kFill = netplay::LobbyInvariants::kAiFillToMax, kUsual = netplay::LobbyInvariants::kAiGameDefault;

// A player of the lobby. The list writes "NAME (YOU)  CAR  23ms" in one line; the pages need its parts.
struct Who : game_frontend::Player {
    std::string driver, car;
    int ping_ms = -1;
    bool is_host = false, is_me = false, fetching = false;  // fetching: the mods of this lobby are still on their way
};
Who who_is(const game_frontend::Player &p) {
    Who w;
    static_cast<game_frontend::Player &>(w) = p;
    std::string line = p.name;
    if (const size_t at = line.rfind("  "); at != std::string::npos && line.size() > at + 4 && line.compare(line.size() - 2, 2, "ms") == 0 && std::isdigit((unsigned char)line[at + 2])) {
        w.ping_ms = std::atoi(line.c_str() + at + 2);
        line.resize(at);
    }
    if (const size_t at = line.rfind("  "); at != std::string::npos) { w.car = line.substr(at + 2); line.resize(at); }
    if (line.size() >= 6 && line.compare(line.size() - 6, 6, " (YOU)") == 0) { w.is_me = true; line.resize(line.size() - 6); }
    w.driver = line;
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
    if (t == "GAME DEFAULT") return "Usual";
    for (size_t i = 1; i < t.size(); ++i) t[i] = char(std::tolower((unsigned char)t[i]));
    return t;
}
const char *speed(unsigned ms) { return ms < 80 ? "Good" : ms < 160 ? "Fair" : "Slow"; }
int band(unsigned ms) { return ms < 80 ? 0 : ms < 160 ? 1 : 2; }
std::string state(const PublicLobby &l) {
    return !l.same_version ? "Different version" : l.locked ? "Locked" : l.players >= l.capacity ? "Full" : l.racing ? "Racing now" : l.mods ? "Uses mods" : "";
}
const std::vector<std::string> kTabs = {"Race", "Players", "Rules", "Room"};
const char *const kSorts[] = {"Best first", "Fullest first", "Nearest first"};
const char *const kSay[] = {"Good race!", "One more?", "Give me a minute", "Follow me", "That was the bus"};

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
        if (typing_.on && !dialog_open_) type(in);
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
            typing_ = {};
            chat_ = false;
            if (!failing_) dialog_open_ = false;
            if (place_ == Place::Lobby && was != Place::Race) { tab_ = 0; choose("lob0", "track"); seen_chat_ = s_.chat.empty() ? 0 : s_.chat.back().serial; }
            come_from(place_ == Place::Browser ? -1 : 1);
        }
        if (place_ == Place::Lobby || place_ == Place::Race) inside_ = true;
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
            seen_chat_ = s_.chat.back().serial;
            if (!chat_ && tab_ != 0 && !me(s_.chat.back().slot)) say(s_.chat.back().name + ": " + s_.chat.back().text);
        }
    }
    void out() override { come_from(-1); chat_ = false; }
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
    void join(CK kind, const std::string &text, const std::string &name) {
        joining_ = name;
        failed_.clear();
        Command c{};
        c.kind = kind;
        c.text = text;
        menu_->submit_join(std::move(c));
    }
    void enter(const PublicLobby &l) {
        const std::string why = !l.same_version ? l.host + " has another version of the game. Update the older one, then join."
                              : l.locked ? "This lobby is locked. The host is not letting anyone else in."
                              : l.players >= l.capacity ? "This lobby just filled up. Pick another one."
                              : l.racing && !l.late_join ? "They are racing. You can join when the race ends." : "";
        if (!why.empty()) { sound_ = Sound::Error; say(why); return; }
        join(CK::JoinCode, l.code, l.host);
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
    void show_all() { cfg().lobbies_open_only = cfg().lobbies_no_mods = false; cfg().lobbies_mode.clear(); saved(); }
    void filters(int focus = 0) {
        const auto again = [this](int at) { return [this, at] { filters(at); }; };
        std::vector<std::string> modes{""};
        for (const auto &l : s_.public_lobbies) if (std::find(modes.begin(), modes.end(), l.mode) == modes.end()) modes.push_back(l.mode);
        if (std::find(modes.begin(), modes.end(), cfg().lobbies_mode) == modes.end()) modes.push_back(cfg().lobbies_mode);
        std::sort(modes.begin() + 1, modes.end());
        Dialog d{.title = "Which lobbies", .text = hidden_ ? plural(hidden_, "lobby is", "lobbies are") + " hidden." : "Nothing is hidden.", .back = "Done", .focus = focus};
        d.options.push_back({"Only ones I can join", cfg().lobbies_open_only ? "On" : "Off", [this, again] { cfg().lobbies_open_only = !cfg().lobbies_open_only; saved(); resort(); again(0)(); }});
        d.options.push_back({"Mode", cfg().lobbies_mode.empty() ? "Any" : cfg().lobbies_mode, [this, modes, again] {
            const size_t at = size_t(std::find(modes.begin(), modes.end(), cfg().lobbies_mode) - modes.begin());
            cfg().lobbies_mode = modes[(at + 1) % modes.size()];
            saved(); resort(); again(1)();
        }});
        d.options.push_back({"Without mods", cfg().lobbies_no_mods ? "On" : "Off", [this, again] { cfg().lobbies_no_mods = !cfg().lobbies_no_mods; saved(); resort(); again(2)(); }});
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
        s.tabs = {"Home", "Career", "Quick Race", "Multiplayer", "Workshop", "Settings", "Cheats"};
        s.title = "EVE OF DESTRUCTION";
        s.tab = 3;
        s.on_tab = [this](int to, int dir) { if (to == 3 + dir) menu_->step_nav(dir); else menu_->select_home_nav(to); };
        std::vector<Group> rows;
        Group first;
        const PublicLobby *best = nullptr;
        for (const auto &l : lobbies_) if (l.joinable() && !l.racing && (!best || band(l.ping_ms) < band(best->ping_ms) || (band(l.ping_ms) == band(best->ping_ms) && l.players > best->players))) best = &l;
        if (best) { const PublicLobby l = *best; first.items.push_back(tile("best", "Join the best one", l.host + ", " + l.track, track_picture(l.track), [this, l] { enter(l); })); }
        first.items.push_back(tile("host", "Host a lobby", "Open your own", "menu:multi", [this] { host(); }));
        Item code = tile("code", "Join with a code", "Five letters", "", [this] { ask_code(); });
        code.value = "K7QMX";
        first.items.push_back(code);
        Item addr = tile("addr", "Join by address", "For your own servers", "", [this] { ask_address(); });
        addr.value = "192.168.";
        first.items.push_back(addr);
        rows.push_back(first);

        if (!s_.crew.empty()) {
            Group g{"Friends", "", {}};
            for (const auto &l : s_.crew) g.items.push_back(tile("crew:" + l.address, l.name, plural(int(l.players), "player", "players"), "menu:multi", [this, l] { join(CK::JoinCrew, l.address, l.name); }));
            rows.push_back(g);
        }
        Group g{"Public lobbies", hidden_ ? std::to_string(hidden_) + " hidden" : kSorts[cfg().lobbies_sort], {}};
        for (const auto &l : lobbies_) {
            const std::string st = state(l);
            Item it = tile("lob:" + l.code, l.host, st.empty() ? std::to_string(l.players) + " of " + std::to_string(l.capacity) + " players, " + std::to_string(l.ping_ms) + " ms" : st + ", " + std::to_string(l.players) + " of " + std::to_string(l.capacity), track_picture(l.track), [this, l] { enter(l); });
            if (!l.joinable()) it.lock = st;
            g.items.push_back(it);
        }
        if (g.items.empty()) {
            const bool down = s_.lobby_list == Snapshot::LobbyList::Unavailable, wait = s_.lobby_list == Snapshot::LobbyList::Loading;
            Item it = tile("none", down ? "Can't load the list" : wait ? "Looking for lobbies" : hidden_ ? "All of them are hidden" : "Nobody here yet",
                           down ? "Codes still work" : wait ? "One moment" : hidden_ ? "Show all" : "Looks again by itself", "", {});
            it.value = down ? "!" : "...";
            if (hidden_ && !down) it.press = [this] { show_all(); resort(); };
            else it.press = [this, down] { say(down ? "Join with a code, or host your own" : "It looks again every few seconds"); };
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
        s.hero = [this](const Item *it) {
            if (!it) return Words{};
            if (const auto *l = lobby_of(it->id)) {
                const std::string who = std::to_string(l->players) + " of " + std::to_string(l->capacity) + " players" + (l->ai ? ", plus computer cars" : "") + ".";
                Words w{.kicker = "Hosted by " + l->host, .title = l->track, .text = l->mode + ". " + who + (l->racing && l->joinable() ? " They are racing. You join after this race." : ""),
                        .meta = std::string(speed(l->ping_ms)) + " connection, " + std::to_string(l->ping_ms) + " ms" + (l->mods ? ". Fetches " + plural(int(l->mods), "mod", "mods") + " first" : "")};
                if (l->joinable()) w.button = "Join"; else w.text = state(*l) + ". " + w.text;
                return w;
            }
            if (it->id == "host") return Words{.title = it->name, .text = "You pick the race. Friends join with a five letter code, up to 128 cars. Friends only until you make it public.", .button = "Host"};
            if (it->id == "code") return Words{.title = it->name, .text = "Ask the host for the code at the top of their lobby.", .button = "Type the code"};
            if (it->id == "addr") return Words{.title = it->name, .text = "For a game on your own network or a server you run.", .button = "Type the address"};
            if (it->id == "none") return Words{.title = it->name, .text = s_.lobby_list == Snapshot::LobbyList::Unavailable ? "The list of public lobbies is not answering. You can still join with a code or an address, or host your own." : hidden_ ? "There are lobbies, but your choices hide them." : "Host one and make it public, and others will find you here.", .button = hidden_ ? "Show all" : ""};
            return Words{.title = it->name, .text = it->note + ".", .button = "Join"};
        };
        const Item *it = chosen(s);
        chosen_lobby_ = it && it->id.compare(0, 4, "lob:") == 0;
        s.picture = it && !it->picture.empty() ? "" : "menu:multi";
        s.on[Key::X] = [this] { filters(); };
        s.on[Key::Y] = [this] { cfg().lobbies_sort = (cfg().lobbies_sort + 1) % 3; saved(); resort(); say(kSorts[cfg().lobbies_sort]); };
        s.hints = {{Key::A, it && it->id == "none" ? (hidden_ ? "Show all" : "Look again") : it && it->id == "host" ? "Host" : it && (it->id == "code" || it->id == "addr") ? "Type" : "Join"}, {Key::X, "Which lobbies"}, {Key::Y, "Sort"}, {Key::B, "Home"}};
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
        s.title = "MULTIPLAYER";
        s.picture = "menu:multi";
        s.hero = [this](const Item *) {
            std::string now = s_.status;
            if (s_.map_downloading) now += ", " + std::to_string(s_.map_download_pct) + "%";
            return Words{.title = s_.is_host || joining_.empty() ? "Opening your lobby" : "Joining " + joining_, .text = now.empty() ? "One moment." : now + ".", .key = Key::B, .button = "Cancel"};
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
        case OnlineError::Full: title = "This lobby is full or locked"; text = "A seat may open after this race."; break;
        case OnlineError::Version: title = "Different versions"; text = "You and the host have different versions of the game. Update the older one, then join again."; again.clear(); break;
        case OnlineError::NotFound: title = "No lobby with that code"; text = "Check the five letters with the host. A code stops working when the lobby closes."; again = "Type it again"; break;
        case OnlineError::Content: title = "Different mods"; again = s_.can_match_content ? "Restart and join again" : "Try again"; break;
        case OnlineError::Removed: title = "The host removed you"; text = "You can join another lobby, or open your own."; again.clear(); break;
        case OnlineError::HostLeft: title = "The session is over"; text = "The host closed the lobby."; again.clear(); break;
        case OnlineError::ConnectionLost: title = "Connection lost"; text = "The game stopped hearing from the others."; again = "Join again"; break;
        case OnlineError::TimedOut: title = "No answer"; text = "The host did not answer in time. Their connection may be slow."; break;
        case OnlineError::EventRunning: title = "They are racing"; text = "You can join as soon as this race ends."; break;
        default: if (inside_) { title = "The session is over"; again = "Join again"; } break;
        }
        if (inside_ && !s_.retryable_error && !s_.can_match_content) again.clear();
        const auto close = [this] { failing_ = false; menu_->cancel_join(); };
        Dialog d{.title = title, .text = text};
        if (!again.empty()) d.options.push_back({again, "", [this, kind] {
            failing_ = false;
            if (s_.can_match_content) { send(CK::MatchContent); return; }
            if (kind == OnlineError::NotFound) { menu_->cancel_join(); ask_code(); return; }
            failed_.clear();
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
        return ai < 0 || ai >= kUsual ? -1 : ai >= kFill ? s_.lobby_capacity : std::min(n + ai, int(battle_layout::kMaxCars));
    }
    std::string ai_text() const { const int v = s_.lobby_ai_count; return v < 0 || v >= kUsual ? "Usual" : v >= kFill ? "Full" : v ? std::to_string(v) : "None"; }
    std::string car_name() const { return option_value("car"); }
    std::vector<std::string> waiting() const {
        std::vector<std::string> out;
        for (const auto &p : who_) if (!p.is_host && !p.waiting && !p.ready) out.push_back(p.driver + (p.fetching ? " (fetching files)" : ""));
        return out;
    }
    void leave() {
        if (s_.is_host && who_.size() > 1) {
            std::string next;
            for (const auto &p : who_) if (int(p.slot) == s_.next_host) next = p.driver;
            open({.title = "Leave the lobby?", .text = next.empty() ? "The others go back to their menus." : next + " becomes the host, and the lobby goes on.",
                  .options = {{"Stay", "", {}}, {"Leave", "", [this] { gone(); }, true}}, .back = "Stay"});
            return;
        }
        open({.title = s_.is_host ? "Close the lobby?" : "Leave the lobby?", .text = s_.is_host ? "Nobody else is here." : "You can come back with the same code while it is open.",
              .options = {{"Stay", "", {}}, {s_.is_host ? "Close it" : "Leave", "", [this] { gone(); }, true}}, .back = "Stay"});
    }
    void gone() { inside_ = false; menu_->leave_online(); }
    void go() {
        if (!s_.is_host) {
            if (s_.map_downloading) { sound_ = Sound::Error; say("Your files are still coming, " + std::to_string(s_.map_download_pct) + "%"); return; }
            if (!s_.ready && !s_.car_pic) { sound_ = Sound::Error; say("Pick a car first"); return; }
            send(CK::Ready, "", !s_.ready);
            say(s_.ready ? "Not ready any more" : "You are ready");
            return;
        }
        if (s_.can_start) { start(false); return; }
        if (!s_.can_force_start) { sound_ = Sound::Error; say(s_.status.empty() ? "Not everyone is here yet" : s_.status); return; }
        const auto who = waiting();
        std::string names;
        for (size_t i = 0; i < std::min<size_t>(5, who.size()); ++i) names += (i ? ", " : "") + who[i];
        if (who.size() > 5) names += " and " + std::to_string(who.size() - 5) + " more";
        open({.title = who.size() == 1 ? "1 player is not ready" : std::to_string(who.size()) + " players are not ready", .text = names + ".",
              .options = {{"Wait for them", "", {}}, {"Start without them", "", [this] { start(true); }}}, .back = "Wait"});
    }
    void start(bool force) { send(CK::Start, "", force); }
    void write() {
        start_typing("Say something", "Everyone in the lobby can read it.", "", 120, [this](const std::string &t) { if (!t.empty()) send(CK::Chat, t); });
        typing_.picture = track_picture(s_.track_pic);
        typing_.rows = {"1234567890", "QWERTYUIOP", "ASDFGHJKL'", "ZXCVBNM,.!", "?-:()"};
    }
    Screen room(int n) {
        Screen s;
        s.name = "lob" + std::to_string(n);
        s.title = "LOBBY";
        s.tabs = kTabs;
        s.tab = n;
        s.on_tab = [this](int to, int dir) { come_from(dir); tab_ = (to + int(kTabs.size())) % int(kTabs.size()); };
        s.right = s_.code.empty() ? "" : menu_->garage_code_hidden() ? "Code hidden" : "Code  " + s_.code;
        s.picture = track_picture(s_.track_pic);
        s.back = [this] { leave(); };
        s.on[Key::Start] = [this] { go(); };
        s.on[Key::Y] = [this] { come_from(1); chat_ = true; };
        return s;
    }
    void room_hints(Screen &s, const char *a, bool turn) {
        s.hints.clear();
        if (a) s.hints.push_back({Key::A, a});
        if (turn) { s.hints.push_back({Key::LT, "Less"}); s.hints.push_back({Key::RT, "More"}); }
        if (s.on.count(Key::X)) s.hints.push_back({Key::X, "Mute"});
        s.hints.push_back({Key::Start, s_.is_host ? "Start race" : s_.ready ? "Not ready" : "Ready"});
        s.hints.push_back({Key::Y, "Chat"});
        s.hints.push_back({Key::B, "Leave"});
    }
    Screen lobby() {
        switch (tab_) {
        case 1: return people();
        case 2: return rules();
        case 3: return settings();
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
        Screen s = room(0);
        Group a{"The race", s_.is_host ? "" : "The host picks these", {}}, b{"You", "", {}};
        Item track = setting_tile("track", "Track", s_.custom_map_title.empty() ? s_.track_pic : s_.custom_map_title, s_.custom_map_id.empty() ? "" : "Your own map", 4, [this] { menu_->choose_for_lobby(Menu::SubScreen::MapBrowser); }, [this](int d) { option("track", d); });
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
                pick(g.name, g.about, g.id, {{"Usual", 0}, {name(g.a), g.a}, {name(g.b), g.b}, {name(g.c), g.c}}, 9999);
            }, [this, id = std::string(g.id)](int d) { option(id, d); })));
        }
        const int all = cars();
        Item ai = setting_tile("ai_bots", "Computer cars", ai_text(), all < 0 ? "Set by the game" : plural(all, "car in all", "cars in all"), 2, [this] {
            pick("Computer cars", "They fill the seats nobody takes. Up to 128 cars in all.", "ai_bots", {{"Usual", kUsual}, {"None", 0}, {"15", 15}, {"31", 31}, {"63", 63}, {"Full grid", kFill}}, s_.lobby_ai_count);
        }, [this](int d) { option("ai_bots", d); });
        if (s_.lobby_ai_count >= 0 && s_.lobby_ai_count < kUsual) ai.bar = float(std::min(s_.lobby_ai_count, 127)) / 127;
        a.items.push_back(hosted(ai));
        if (s_.lobby_ai_count != 0 && find_option("difficulty")) a.items.push_back(hosted(setting_tile("difficulty", "Drivers", option_value("difficulty"), "How good they are", 2, [this] {
            pick("Drivers", "How good the computer drivers are.", "difficulty", {{"Rookie", 1}, {"Pro", 2}, {"Veteran", 3}, {"Champ", 4}, {"Legend", 5}}, difficulty());
        }, [this](int d) { option("difficulty", d); })));
        if (s_.is_host || s_.dare) a.items.push_back(hosted(setting_tile("dare", "Dare", s_.dare ? "Playing one" : "Play one", s_.dare ? "First place wins it" : "Everyone gets its car", 2, [this] { menu_->open_dares(frontend::DaresView::Pick); })));

        const auto *car = find_option("car"), *paint = find_option("paint");
        if (car) {
            Item it = setting_tile("car", "Car", car->value, "Any car, any class", 4, [this] { if (!busy_ready()) menu_->press("open_car_browser", *fx_); }, [this](int d) { if (!busy_ready()) option("car", d); });
            it.car = s_.car_pic;
            b.items.push_back(it);
        } else if (find_option("assigned_car")) b.items.push_back(setting_tile("car", "Car", "School bus", "The host drives it here", 4, [this] { say("In Detention the host always drives the bus"); }));
        if (paint) b.items.push_back(setting_tile("paint", "Paint", plain(paint->value.compare(0, 6, "PAINT ") == 0 ? paint->value.substr(6) : paint->value), "On your car", 2, [this] { if (!busy_ready()) option("paint", 1); }, [this](int d) { if (!busy_ready()) option("paint", d); }));
        Item g = setting_tile("garage", "Garage", "Tune and paint", s_.ready ? "Not while you are ready" : "Upgrades, paint", 2, [this] { garage(); });
        g.picture = "menu:garage";
        b.items.push_back(g);
        b.items.push_back(setting_tile("p2", "Player 2", s_.local_split_p2 ? "Joined" : "Nobody", "On this screen, second controller", 2, [this] { send(CK::ToggleSplitP2, "", !s_.local_split_p2); }));
        b.items.push_back(setting_tile("chat", "Chat", s_.chat.empty() ? "Say hello" : plural(int(s_.chat.size()), "message", "messages"), "Read and write", 2, [this] { come_from(1); chat_ = true; }));
        s.columns = {{a, b}};
        s.start_on = "track";
        s.hero = [this](const Item *) {
            const auto laps = option_value("laps");
            const int all = cars(), n = int(waiting().size());
            std::string text = mode_name() + (laps.empty() || laps == "GAME DEFAULT" ? "" : ", " + laps + " laps") + ", " + (all < 0 ? plural(int(who_.size()), "player", "players") + " and the usual opponents" : plural(all, "car", "cars")) + ".";
            Words w{.kicker = s_.is_host ? "You are the host" : "Hosted by " + host_name(), .title = s_.custom_map_title.empty() ? s_.track_pic : s_.custom_map_title, .text = text, .key = Key::Start};
            w.meta = s_.map_downloading ? "Fetching files, " + std::to_string(s_.map_download_pct) + "%" : !s_.content_problem.empty() ? s_.content_problem : s_.is_host && n ? plural(n, "player is", "players are") + " not ready" : !s_.is_host || !s_.can_start ? s_.status : "";
            w.button = s_.is_host ? s_.can_rematch ? "Race again" : "Start race" : s_.ready ? "You are ready" : "I am ready";
            return w;
        };
        s.side = [this](const Box &b) { panels(b); };
        const Item *it = chosen(s);
        room_hints(s, it && it->id == "chat" ? "Open" : "Choose", it && bool(it->step));
        return s;
    }
    std::string host_name() const { for (const auto &p : who_) if (p.is_host) return p.driver; return "someone"; }
    std::string player_state(const Who &p) const {
        return p.fetching ? "Fetching files" : p.waiting ? "Next race" : p.is_host ? "Host" : p.ready ? "Ready" : "Not ready";
    }
    void panels(const Box &b) {
        const float row = 6 + 36 * text_, head = 24 + tall(kAll);
        const bool talk = text_ <= 1.4f;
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
        if (!talk) return;
        const Box low{b.x, top.y + top.h + 12, b.w, b.y + b.h - top.y - top.h - 12};
        if (low.h > head + row) { panel(low, "Chat", "Everyone can read it"); lines_of_chat({low.x, low.y + head, low.w, low.h - head - 10}); }
    }
    void lines_of_chat(const Box &b) {
        float y = b.y + b.h;
        if (s_.chat.empty()) { put(kBody, b.x + 24, b.y, kGrey, "Nobody has written yet"); return; }
        for (auto it = s_.chat.rbegin(); it != s_.chat.rend(); ++it) {
            const float name = wide(kStrong, it->name) + 12;
            const float room = std::max(120.0f, b.w - 48 - name);
            const auto lines = crisp::wrap(kBody, it->text, room * u_, 3);
            y -= tall(kBody) * float(std::max<size_t>(1, lines.size()));
            if (y < b.y - 1) break;
            put(kStrong, b.x + 24, y, me(it->slot) ? kAccent : contrast_ ? kText : rgb(0xffc48a), it->name);
            float ly = y;
            for (const auto &l : lines) { put(kBody, b.x + 24 + name, ly, kText, l); ly += tall(kBody); }
        }
    }

    // ---- who is here -------------------------------------------------------------------------------
    static std::string key_of(const Who &p) { return std::to_string(p.slot) + ":" + std::to_string(p.identity); }
    void about(const Who &p) {
        if (p.is_me) { say("That is you"); return; }
        Dialog d{.title = p.driver, .text = p.car + (p.is_host ? "" : ", " + std::to_string(p.ping_ms) + " ms") + "."};
        d.options.push_back({"Back", "", {}});
        if (s_.is_host) {
            d.options.push_back({"Make them the host", "", [this, p] {
                open({.title = "Make " + p.driver + " the host?", .text = "They pick the race and the rules from then on. You stay in the lobby.",
                      .options = {{"Stay the host", "", {}}, {"Make them the host", "", [this, p] { send(CK::MakeHost, key_of(p)); }}}, .back = "Stay the host"});
            }});
            d.options.push_back({"Remove from the lobby", "", [this, p] {
                open({.title = "Remove " + p.driver + "?", .text = "They cannot come back until this lobby closes.",
                      .options = {{"Keep them", "", {}}, {"Remove", "", [this, p] { send(CK::Kick, key_of(p)); }, true}}, .back = "Keep them"});
            }, true});
        }
        open(std::move(d));
    }
    Screen people() {
        Screen s = room(1);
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
        const Item *it = chosen(s);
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
        Screen s = room(2);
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
        hurt.push_back(rule("rule_durability", "Each car is as tough as it looks", "Big cars take more hits than small ones. Off: all the same."));
        hurt.push_back(rule("rule_recovery", "Put yourself back by hand", "On: a stuck car waits for its driver's button. Off: it is put back on the track by itself."));
        guns.push_back(rule("rule_turbo", "Turbo", "A button for a burst of speed."));
        tune(guns, "tune_turbo", "Turbo strength", "How hard turbo pushes.", netplay_hooks::TurboStrength);
        guns.push_back(rule("rule_chicken", "Chicken launcher", "Exploding chickens. That is the whole rule."));
        tune(guns, "tune_reload", "Time to reload", "Seconds between chickens.", netplay_hooks::ChickenReload);
        tune(guns, "tune_force", "Blast", "How far a chicken throws a car.", netplay_hooks::ChickenForce);
        tune(guns, "tune_size", "Blast size", "How wide the blast is.", netplay_hooks::ChickenSize);
        Item own = action("custom", "Custom rules", "Gravity, grip, zones, rounds and more. Everyone in the lobby gets them.", [this] { menu_->choose_for_lobby(Menu::SubScreen::RulesDrawer); });
        if (!s_.is_host) own = hosted(own);
        more.push_back(own);
        s.columns = {{{"Drivers", "", who}, {"Damage", "", hurt}}, {{"Weapons", "", guns}, {"More", "", more}}};
        if (!s_.is_host) s.status = "The host sets the rules";
        return kept(s);
    }
    Screen settings() {
        Screen s = room(3);
        s.kind = Screen::Kind::Lines;
        std::vector<Item> a, b;
        if (s_.is_host) {
            a.push_back(flips("public_lobby", "Public lobby", "Anyone can find this lobby under Public lobbies. Off: only people with the code, friends and your network.", s_.public_lobby, Done([this] { option("public_lobby", 1); })));
            a.push_back(flips("lock_room", "Lock the room", "Nobody else can come in, even with the code.", s_.room_locked, Done([this] { send(CK::LockRoom, "", !s_.room_locked); })));
            a.push_back(flips("late_join", "Join while racing", "New players wait in the lobby and drive the next race.", s_.late_join, Done([this] { send(CK::LateJoin, "", !s_.late_join); })));
            if (find_option("skip_stuck")) a.push_back(action("skip_stuck", "Skip a stuck download", "Starts without waiting for someone whose files stopped coming.", [this] { option("skip_stuck", 1); say("Not waiting for them any more"); }));
        }
        if (!s_.code.empty()) {
            a.push_back(flips("hide_code", "Hide the code", "Leaves the code out of the corner, for streaming.", menu_->garage_code_hidden(), Done([this] { menu_->hide_garage_code(!menu_->garage_code_hidden()); })));
            a.push_back(action("copy", "Copy the code", "Paste it into a message to your friends.", [this] { ImGui::SetClipboardText(s_.code.c_str()); say(menu_->garage_code_hidden() ? "Copied the code" : "Copied " + s_.code); }));
        }
        Item bye = action("leave", s_.is_host && who_.size() < 2 ? "Close the lobby" : "Leave the lobby", s_.is_host ? "If others are here, one of them becomes the host." : "You can come back with the code.", [this] { leave(); });
        bye.red = true;
        a.push_back(bye);
        Item mic = flips("mic", "Microphone", "Everyone in the lobby hears you while it is on.", s_.microphone_enabled, Done([this] { send(CK::MicrophoneEnabled, "", !s_.microphone_enabled); }));
        if (!s_.voice) mic.why = "Voice is not available here.";
        else if (s_.microphone_enabled && s_.deafened) mic.help = "Off while everyone is muted.";
        else if (s_.microphone_enabled && !s_.microphone_capture) mic.help = "No sound is coming in. Check that the game may use the microphone, and which one is chosen in your computer's settings.";
        b.push_back(mic);
        b.push_back(flips("mute", "Mute everyone", "You hear nobody. They still hear you if your microphone is on.", s_.muted, Done([this] { send(CK::Muted, "", !s_.muted); })));
        b.push_back(flips("deafen", "Mute everyone and me", "Nobody hears anybody, on your side.", s_.deafened, Done([this] { send(CK::Deafened, "", !s_.deafened); })));
        const Done loud = [this] { fx_->audio = true; send(CK::VoiceVolume, "", false, float(cfg().voice_volume)); };
        b.push_back(range("voicevolume", "Voice volume", "How loud the other players are.", cfg().voice_volume, 0, 200, 5, percent, loud));
        b.push_back(on_off("voicefocus", "Quieter while people talk", "Engines and music go quieter so you can hear them.", cfg().lower_game_during_voice, [this] { fx_->audio = true; }));
        s.columns = {{{"Room", "", a}}, {{"Voice", "", b}}};
        s.status = s_.route;
        return kept(s);
    }

    // ---- chat --------------------------------------------------------------------------------------
    Screen talk() {
        Screen s;
        s.kind = Screen::Kind::Menu;
        s.name = "chat";
        s.title = "LOBBY";
        s.kicker = "Chat";
        s.head = "Say it fast";
        s.text = "Ready-made lines, or write your own.";
        s.picture = track_picture(s_.track_pic);
        Group g;
        g.items.push_back(action("write", "Write a message", "", [this] { write(); }));
        for (const char *t : kSay) g.items.push_back(action(t, t, "", [this, t] { send(CK::Chat, t); }));
        s.columns = {{g}};
        s.side = [this](const Box &b) { panel(b, "", ""); lines_of_chat({b.x, b.y + 20, b.w, b.h - 40}); };
        s.on[Key::Y] = [this] { write(); };
        s.back = [this] { out(); };
        s.hints = {{Key::A, "Send"}, {Key::Y, "Write"}, {Key::B, "Back"}};
        return s;
    }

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
                Words w{.title = over ? "Back to the lobby" : s_.track_pic, .text = over ? "One moment." : "Starting for everyone."};
                if (s_.is_host && !over) { w.key = Key::B; w.button = "Cancel"; }
                return w;
            };
            if (s_.is_host && !over) { s.hints = {{Key::B, "Cancel"}}; s.back = [this] { send(CK::EndEvent); }; }
            else { s.hints = {{Key::B, "Leave"}}; s.back = [this] { ask_quit(); }; }
            return s;
        }
        s.kind = Screen::Kind::Menu;
        s.over_race = true;
        s.kicker = "The race goes on";
        s.head = s_.track_pic;
        s.text = mode_name() + ", " + plural(int(who_.size()), "player", "players") + ".";
        Group g;
        g.items.push_back(action("resume", "Back to the race", "", [this] { fx_->close = true; }));
        g.items.push_back(action("write", "Write a message", "", [this] { write(); }));
        g.items.push_back(flips("mic", "Microphone", "", s_.microphone_enabled, Done([this] { send(CK::MicrophoneEnabled, "", !s_.microphone_enabled); })));
        g.items.push_back(flips("mute", "Mute everyone", "", s_.muted, Done([this] { send(CK::Muted, "", !s_.muted); })));
        if (s_.is_host) g.items.push_back(action("end", "End the race for everyone", "", [this] {
            open({.title = "End the race?", .text = "Everyone goes back to the lobby.", .options = {{"Keep racing", "", {}}, {"End it", "", [this] { send(CK::EndEvent); }, true}}, .back = "Keep racing"});
        }));
        else if (s_.can_rejoin_lobby) g.items.push_back(action("withdraw", "Wait in the lobby", "", [this] {
            open({.title = "Leave this race?", .text = "You keep your place for the next one.", .options = {{"Keep racing", "", {}}, {"Go to the lobby", "", [this] { send(CK::RejoinLobby); }, true}}, .back = "Keep racing"});
        }));
        Item bye = action("leave", "Leave the lobby", "", [this] { ask_quit(); });
        bye.red = true;
        g.items.push_back(bye);
        s.columns = {{g}};
        s.side = [this](const Box &b) { panels(b); };
        s.back = [this] { fx_->close = true; };
        s.hints = {{Key::A, "Select"}, {Key::B, "Back to the race"}};
        return s;
    }
    void ask_quit() {
        open({.title = "Leave the lobby?", .text = s_.is_host && who_.size() > 1 ? "The race ends for you, and someone else becomes the host." : "The others keep racing.",
              .options = {{"Stay", "", {}}, {"Leave", "", [this] { gone(); }, true}}, .back = "Stay"});
    }

    Snapshot s_;
    std::vector<Who> who_;
    Place place_ = Place::Browser;
    int tab_ = 0, hidden_ = 0;
    bool chat_ = false, failing_ = false, inside_ = false, chosen_lobby_ = false;
    uint32_t seen_chat_ = 0;
    std::string failed_, told_, joining_;
    std::vector<PublicLobby> lobbies_;
    std::vector<std::string> order_;
};

}  // namespace

std::unique_ptr<frontend::HubPage> create() { return std::make_unique<Online>(); }

}  // namespace online_screens
