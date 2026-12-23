// frontend_online.cpp - MULTIPLAYER tab rows: browser (FRIENDS | LOCAL NETWORK), typed join errors,
// lobby (LOBBY | RACE RULES). Shows only what the transport reports (no ping/region/public list
// before connecting). Every exit (leave, host left, connection lost, kicked) lands back here.
#include "frontend_online.h"

#include <algorithm>
#include <cctype>
#include <cstring>

#include "../../src/battle_layout.h"
#include "../../src/netplay_invariants.h"
#include "../../src/netplay_online_wire.h"

namespace frontend {
namespace {
using P = game_frontend::Snapshot::Phase;
using CK = game_frontend::Command::Kind;

Row mk(const char *id, RowKind kind, const char *label, const std::string &value, const char *help) {
    Row r;
    r.id = id; r.kind = kind; r.label = label; r.value = value; r.help = help;
    return r;
}
Row action(const char *id, const char *label, const std::string &value, const char *help = "") { return mk(id, RowKind::Action, label, value, help); }
Row info(const char *id, const char *label, const std::string &value, const char *help = "") { return mk(id, RowKind::Info, label, value, help); }
Row choice(const char *id, const char *label, const std::string &value, const char *help = "") { return mk(id, RowKind::Choice, label, value, help); }
Row toggle(const char *id, const char *label, bool on, const char *note, const char *help) {
    Row r = mk(id, RowKind::Toggle, label, on ? "ON" : "OFF", help);
    r.note = note; r.checked = on;
    return r;
}
Row header(const std::string &label) {
    Row r;
    r.kind = RowKind::Header; r.label = label; r.enabled = false;
    return r;
}
std::string upper(std::string s) {
    for (char &c : s) c = (char)std::toupper((unsigned char)c);
    return s;
}
bool has(const std::string &s, const char *needle) { return s.find(needle) != std::string::npos; }

// Real AI count the next event fields, or -1 for the event's own roster (GAME DEFAULT).
int effective_ai(const game_frontend::Snapshot &s, int humans) {
    const int v = s.lobby_ai_count;
    if (v < 0 || v >= netplay::LobbyInvariants::kAiGameDefault) return -1;
    if (v >= netplay::LobbyInvariants::kAiFillToMax) return std::max(0, (int)battle_layout::kMaxCars - humans);
    return std::clamp(v, 0, std::max(0, (int)battle_layout::kMaxCars - humans));
}
}  // namespace

OnlineError classify_online_error(const std::string &m, bool can_match_content) {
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

const char *online_error_title(OnlineError e, bool was_in_lobby) {
    switch (e) {
    case OnlineError::NotFound: return "LOBBY NOT FOUND";
    case OnlineError::Full: return "LOBBY FULL OR LOCKED";
    case OnlineError::Version: return "VERSION MISMATCH";
    case OnlineError::Content: return "CONTENT MISMATCH";
    case OnlineError::Removed: return "REMOVED BY HOST";
    case OnlineError::HostLeft: return "HOST LEFT";
    case OnlineError::ConnectionLost: return "CONNECTION LOST";
    case OnlineError::TimedOut: return "TIMED OUT";
    case OnlineError::EventRunning: return "RACE IN PROGRESS";
    case OnlineError::None: case OnlineError::Generic: break;
    }
    return was_in_lobby ? "SESSION ENDED" : "COULD NOT CONNECT";
}

void Menu::rows_online(std::vector<Row> &r) {
    game_frontend::Snapshot s;
    if (net_) { net_->viewing_online(); s = net_->snapshot(); }
    const bool can_select_map = s.phase == P::Lobby && s.is_host;
    if (!can_select_map) close_map_picker();
    if (map_return_row_ >= 0) {
        r.push_back(header("SELECT MAP"));
        auto add_map = [&](const std::string &id, const std::string &label, const std::string &help) {
            Row row = action(("map:" + id).c_str(), label.c_str(), "", help.c_str());
            row.kind = RowKind::Check;
            row.checked = id == s.custom_map_id;
            r.push_back(std::move(row));
        };
        add_map("", "RETAIL TRACK", "Use the track selected in the lobby.");
        for (const auto &map : s.custom_maps)
            add_map(map.id, map.title.empty() ? map.id : map.title, map.id);
        if (s.custom_maps.empty())
            r.push_back(info("empty_maps", "NO CUSTOM MAPS", "Place .eodmap files in mods/maps beside eod.ini before hosting."));
        r.push_back(action("map_back", "BACK", "", "Return to the lobby."));
        return;
    }

    // ---- connecting / join error dialog
    const bool connecting = s.phase == P::Connecting || s.phase == P::CheckingCompatibility || s.phase == P::Hosting;
    const bool connected = s.phase != P::Offline && s.phase != P::Disconnected && s.phase != P::Error;
    const bool failed = !connected && !s.error.empty();
    online_dialog_ = connecting ? OnlineDialog::Connecting : failed ? OnlineDialog::Failure : OnlineDialog::None;
    const OnlineError kind = failed ? classify_online_error(s.error, s.can_match_content) : OnlineError::None;
    online_error_title_ = failed ? online_error_title(kind, joined_lobby_) : "";
    if (connecting || failed) {
        in_lobby_rows_ = false;
        pic_track_.clear();
        pic_car_ = 0;
        text_id_.clear();
        details_ = false;
        confirm_force_start_ = false;
        if (connecting) {
            r.push_back(info("status", "STATUS", upper(s.status.empty() ? "CONNECTING" : s.status)));
            if (s.can_cancel) r.push_back(action("leave", "CANCEL", "", "Stop connecting and go back to Online."));
        } else {
            Row error = info("error", online_error_title_.c_str(), s.error);
            error.warn = true;
            r.push_back(error);
            if (s.checking_installed_content) r.push_back(info("profile_search", "CHECKING INSTALLED CONTENT", ""));
            if (s.can_match_content) r.push_back(action("profile_match", "RESTART AND REJOIN", "",
                "Restart with matching content already installed. Your usual profile stays selected for future launches."));
            const bool retry_ok = kind != OnlineError::Removed && kind != OnlineError::Version;
            if (join_attempt_ && retry_ok && (!joined_lobby_ || s.retryable_error))
                r.push_back(action("join_retry", joined_lobby_ ? "REJOIN" : "RETRY", "", "Try connecting to the same lobby again."));
            r.push_back(action("join_back", "BACK", "", "Go back to the multiplayer browser."));
        }
        return;
    }

    // ---- browser (not connected): pinned HOST / JOIN BY CODE, then FRIENDS | LOCAL NETWORK
    if (!connected) {
        in_lobby_rows_ = false;
        joined_lobby_ = false;
        confirm_force_start_ = false;
        pic_track_.clear();
        pic_car_ = 0;
        r.push_back(action("host", "HOST GAME", "[ HOST ]", "Open a lobby. Friends join with your Garage Code or from your network."));
        std::string code_value = "[ ENTER CODE ]";
        if (text_id_ == "code") {
            code_value = text_;
            code_value += pad_char_ >= 0 ? std::string("[") + netplay_online::code_alphabet()[pad_char_] + "]" : std::string("_");
        }
        Row code = action("code", "JOIN BY CODE", code_value,
                          "5-character Garage Code. Pad: up/down picks a letter, right adds it, left deletes, A joins.");
        code.kind = RowKind::Text;
        r.push_back(code);
        const std::string tab_friends = "FRIENDS (" + std::to_string(s.crew.size()) + ")";
        const std::string tab_lan = "LOCAL NETWORK (" + std::to_string(s.lan.size()) + ")";
        Row tabs = action("browse_tab", "SHOW", online_browse_tab_ == 0 ? "[ " + tab_friends + " ]   " + tab_lan
                                                                         : tab_friends + "   [ " + tab_lan + " ]",
                          "L2 / R2 (or select this row) switches between Friends hosting now and games on your network.");
        r.push_back(tabs);
        const auto &list = online_browse_tab_ == 0 ? s.crew : s.lan;
        const char *prefix = online_browse_tab_ == 0 ? "crew:" : "lan:";
        r.push_back(header(online_browse_tab_ == 0 ? "FRIENDS HOSTING NOW" : "GAMES ON YOUR NETWORK"));
        for (const auto &g : list) {
            const std::string players = std::to_string(g.players) + (g.players == 1 ? " PLAYER" : " PLAYERS");
            const std::string help = "HOST: " + upper(g.name) + "\nPLAYERS: " + std::to_string(g.players) +
                                     "\nMap, mode and rules appear after you connect.";
            r.push_back(action((prefix + g.address).c_str(), upper(g.name).c_str(), "[ JOIN ]  " + players, help.c_str()));
        }
        if (list.empty())
            r.push_back(info("browse_empty", online_browse_tab_ == 0 ? "NO FRIENDS HOSTING" : "NO GAMES FOUND",
                             online_browse_tab_ == 0 ? "Friends you have played with appear here while they host."
                                                     : "Games hosted on this network appear here automatically."));
        if (online_browse_tab_ == 1) {
            Row addr = action("addr", "DIRECT ADDRESS", text_id_ == "addr" ? text_ + "_" : "[ ENTER ADDRESS ]",
                              "Example: 192.168.1.20:27015.");
            addr.kind = RowKind::Text;
            r.push_back(addr);
        }
        return;
    }

    // ---- lobby / race
    if (s.phase == P::Lobby || s.phase == P::Racing) joined_lobby_ = true;
    if (s.phase == P::Lobby && !in_lobby_rows_) focus_first_row_ = true;  // land on START / READY
    in_lobby_rows_ = s.phase == P::Lobby;
    pic_track_ = s.track_pic;
    pic_car_ = s.car_pic;
    if (s.phase != P::Lobby) online_lobby_tab_ = 0;
    if (!s.error.empty()) {
        Row e = info("error", "MESSAGE", s.error);
        e.warn = true;
        r.push_back(e);
    }
    // pinned first: START (host) / READY (guest) and race controls, so one press reaches them
    if (s.is_host && s.phase == P::Lobby) {
        const bool alone = s.players.size() <= 1;
        const bool can = s.can_start || s.can_force_start;
        Row start = action("start", s.can_rematch ? "REMATCH (SAME SETTINGS)" : alone && s.can_start ? "START EVENT ALONE" : "START EVENT",
                           s.can_start ? "[ START ]" : s.can_force_start ? (confirm_force_start_ ? "[ CONFIRM: START WITH UNREADY ]" : "[ START - NOT ALL READY ]") : "WAITING",
                           s.can_start ? "" : s.can_force_start ? "Some players are not Ready. Press again to start anyway." : s.status.c_str());
        start.enabled = can;
        r.push_back(start);
    }
    if (s.phase == P::Lobby && !s.is_host) {
        Row ready = toggle("ready", "READY", s.ready, "", "");
        if (s.map_downloading) {
            ready.enabled = false;
            ready.value = "DOWNLOADING MAP (" + std::to_string(s.map_download_pct) + "%)";
            ready.help = "Downloading and verifying the host's custom map before you can ready up.";
        } else {
            ready.enabled = s.ready || s.car_pic != 0;
            if (!ready.enabled) ready.help = "Choose a drivable car before marking Ready.";
        }
        r.push_back(ready);
    }
    if (s.is_host && (s.phase == P::Racing || s.phase == P::Loading))
        r.push_back(action("end_event", "BACK TO LOBBY", s.phase == P::Loading ? "[ CANCEL START ]" : "[ END RACE ]",
                           "Ends the race for everyone. Keeps the lobby open."));
    if (s.can_rejoin_lobby)
        r.push_back(action("withdraw", "RETURN TO LOBBY", "[ LEAVE RACE ]",
                           "Withdraw from this event and keep your place for the next one."));
    if (s.phase == P::Lobby)
        r.push_back(action("lobby_tab", s.is_host ? "HOST LOBBY" : "LOBBY",
                           online_lobby_tab_ == 0 ? "[ LOBBY ]   RACE RULES" : "LOBBY   [ RACE RULES ]",
                           "L2 / R2 (or select this row) switches between the lobby and the race rules."));

    const int humans = (int)s.players.size();
    const int ai = effective_ai(s, humans);
    if (online_lobby_tab_ == 1 && s.phase == P::Lobby) {
        const std::string map_name = s.custom_map_title.empty() ? s.custom_map_id : s.custom_map_title;
        if (can_select_map)
            r.push_back(action("custom_map", "MAP", map_name.empty() ? "RETAIL TRACK" : map_name,
                               "Choose an installed custom map or race on the retail track."));
        else if (!map_name.empty())
            r.push_back(info("custom_map", "MAP", map_name, "Selected by the host."));
        for (const auto &o : s.options) {
            const std::string label = o.id == "rule_turbo" ? online_turbo_label(cfg_, host_) : o.label;
            std::string value = upper(o.value);
            if (o.id == "ai_bots")
                value += "  |  TOTAL " + (ai < 0 ? std::string("GAME DEFAULT") : std::to_string(humans + ai)) +
                         " / " + std::to_string(battle_layout::kMaxCars);
            if (o.editable) r.push_back(choice(("opt:" + o.id).c_str(), label.c_str(), value, o.help.c_str()));
            else r.push_back(info(("opt:" + o.id).c_str(), label.c_str(), value, o.help.c_str()));
        }
        r.push_back(action("open_rules_drawer", s.is_host ? "CUSTOMIZE RULES" : "VIEW HOST RULES",
                           s.is_host ? "[ CONFIGURE ]" : "[ READ-ONLY ]",
                           s.is_host ? "Tune mode rules, weapons/feats, and physics traits for this lobby."
                                     : "Inspect the host's active mode rules, weapons, and physics settings."));
        return;
    }

    // roster: humans (slot, name, car, ping, state) + one AI summary row
    r.push_back(header("PLAYERS " + std::to_string(humans) + "  |  CARS " +
                       (ai < 0 ? std::to_string(humans) + " + EVENT AI" : std::to_string(humans + ai)) +
                       " / " + std::to_string(battle_layout::kMaxCars)));
    if (s.players.empty()) r.push_back(info("noplayers", "PLAYERS", "WAITING FOR LOBBY"));
    for (const auto &p : s.players) {
        std::string pstate = p.waiting ? "NEXT EVENT"
                           : s.phase == P::Racing ? "IN RACE"
                           : !p.map_ready ? "SYNCING MAP"
                           : p.ready ? "READY" : "NOT READY";
        Row pr = info("player", ("P" + std::to_string(p.slot + 1) + "  " + upper(p.name)).c_str(),
                      pstate + (p.speaking ? " - SPEAKING" : "") + (p.muted ? " - MUTED" : ""));
        pr.good = p.map_ready && (p.ready || p.speaking);
        pr.warn = !p.map_ready;
        r.push_back(pr);
    }
    if (s.phase == P::Lobby) {
        Row p2 = action("p2_seat", "PAD 2  (SPLIT-SCREEN ON THIS PC)", s.local_split_p2 ? "[ SEATED - LEAVE ]" : "[ PRESS A TO JOIN ]",
                        "Adds a second local player on Pad 2 for the next event (split-screen). Counts toward the 128-car grid.");
        p2.good = s.local_split_p2;
        r.push_back(p2);
    }
    r.push_back(info("ai_summary", "AI DRIVERS", ai < 0 ? "EVENT DEFAULT" : std::to_string(ai),
                     "Set in RACE RULES. Humans plus AI never exceed 128 cars."));

    if (s.phase == P::Lobby && s.is_host)
        r.push_back(action("open_dares", s.dare ? "CHANGE THE DARE" : "PLAY A DARE", "[ CHOOSE ]",
                           "Any of the 30 dares, for everyone here. Each player gets the dare's car, and only the player who finishes first wins it."));
    else if (s.phase == P::Lobby && s.dare)
        r.push_back(info("dare", "DARE", "ONLY FIRST PLACE WINS IT", "Everyone gets the dare's car. Finish first and the win is yours."));
    if (s.phase == P::Lobby) {
        r.push_back(action("open_car_browser", "BROWSE CARS", "[ BY CLASS & MODS ]",
                           "Visual Car Selector sorted by class (Compact, Midsize, Muscle, Special, Trailers & Modded)."));
        Row garage = action("online_garage", "GARAGE", "[ OPEN ]", "Customize your selected car while keeping the room open.");
        garage.enabled = s.car_pic != 0 && !s.ready;
        if (s.ready) garage.help = "Clear Ready before editing your car.";
        r.push_back(garage);
        if (s.is_host && s.can_rematch)
            r.push_back(action("change_map", "CHANGE MAP", "[ RACE RULES ]", "Pick a different track or mode for the next event."));
    }
    Row mods = info("modset", "GAME CONTENT", s.content_problem.empty() ? (humans <= 1 ? "WAITING FOR PLAYERS" : "MATCHED") : s.content_problem,
                    "Players need matching game content and gameplay mods. Music stays local.");
    mods.warn = !s.content_problem.empty();
    r.push_back(mods);
    if (s.is_host && s.phase == P::Lobby) {
        r.push_back(header("ROOM"));
        r.push_back(toggle("lock_room", "LOCK ROOM", s.room_locked, "LIVE", "New players cannot join while locked."));
        r.push_back(toggle("late_join", "LATE JOIN", s.late_join, "LIVE",
                           "ON: players can join during a race and wait for the next event. OFF: they are turned away until it ends."));
    }
    if (!s.code.empty())
        r.push_back(toggle("hide_code", "HIDE GARAGE CODE", garage_code_hidden_, "LIVE",
                           "Hides the code in the top bar (for streaming). Ctrl+C / Cmd+C still copies it."));

    r.push_back(header("VOICE"));
    online_voice_rows(r, cfg_);
    Row mic = toggle("mic", "MICROPHONE", s.microphone_enabled, "LIVE", "");
    mic.enabled = s.voice;
    if (s.microphone_enabled && !s.microphone_capture) {
        mic.value = s.deafened ? "DEAFENED" : "NO INPUT";
        mic.help = s.deafened ? "Turn off Deafen to use your microphone."
                             : "Check microphone permission and the selected input device.";
    }
    r.push_back(mic);
    Row mute = toggle("mute", "MUTE OTHERS", s.muted, "LIVE", "");
    mute.enabled = s.voice;
    r.push_back(mute);
    Row deaf = toggle("deafen", "DEAFEN", s.deafened, "LIVE", "Mutes your microphone and incoming voice.");
    deaf.enabled = s.voice;
    r.push_back(deaf);
    if (s.is_host && std::any_of(s.players.begin(), s.players.end(), [](const auto &p) { return p.slot != 0; })) {
        r.push_back(header("MANAGE PLAYERS"));
        for (const auto &player : s.players) if (player.slot) {
            const auto id = "kick:" + std::to_string(player.slot) + ":" + std::to_string(player.identity);
            r.push_back(action(id.c_str(), ("REMOVE " + upper(player.name)).c_str(),
                               remove_player_ == id ? "[ CONFIRM REMOVE ]" : "[ REMOVE ]",
                               "Disconnects this player. They cannot rejoin until the lobby closes."));
        }
    }

    const bool guest_in_race = !s.is_host && s.phase == P::Racing;
    Row leave = action("leave", s.is_host ? "CLOSE LOBBY" : guest_in_race ? "LEAVE PARTY" : "LEAVE LOBBY", "[ DISCONNECT ]",
                       s.is_host ? "Disconnects everyone." : guest_in_race ? "Disconnects you. Other players keep racing." : "");
    r.push_back(leave);
}

bool Menu::activate_online(const Row &row, Effects &fx) {
    const std::string &id = row.id;
    if (id == "browse_tab") { online_browse_tab_ ^= 1; fx.sound = Sound::Tab; return true; }
    if (id == "lobby_tab") { online_lobby_tab_ ^= 1; sel_[(int)Tab::Play] = 0; fx.sound = Sound::Tab; return true; }
    if (id == "hide_code") { garage_code_hidden_ = !garage_code_hidden_; fx.sound = Sound::Select; return true; }
    if (!net_) return false;
    const auto s = net_->snapshot();
    if (id == "online_garage") {
        if (s.phase != game_frontend::Snapshot::Phase::Lobby || s.ready || !s.car_pic) { fx.sound = Sound::Error; return true; }
        auto car = std::find_if(s.car_catalog.begin(), s.car_catalog.end(), [&](const auto& item) {
            return s.car_pic >= item.vehicle_num && s.car_pic - item.vehicle_num < static_cast<uint32_t>(std::max(1, item.paint_count));
        });
        if (car == s.car_catalog.end()) { fx.sound = Sound::Error; return true; }
        fx.garage_request = {native_garage::Origin::Online, s.car_pic, 0, car->model};
        fx.open_paint_shop = true;
        fx.sound = Sound::Select;
        return true;
    }
    if (id == "lock_room" || id == "late_join") {
        game_frontend::Command c{};
        c.kind = id == "lock_room" ? CK::LockRoom : CK::LateJoin;
        c.enabled = id == "lock_room" ? !s.room_locked : !s.late_join;
        net_->submit(std::move(c));
        fx.sound = Sound::Select;
        return true;
    }
    if (id == "p2_seat") {
        game_frontend::Command c{};
        c.kind = CK::ToggleSplitP2;
        c.enabled = !s.local_split_p2;
        net_->submit(std::move(c));
        fx.sound = Sound::Select;
        return true;
    }
    if (id == "change_map") {
        online_lobby_tab_ = 1;
        rows_for(Tab::Play);
        const auto &r = rows_[(int)Tab::Play];
        for (size_t i = 0; i < r.size(); ++i)
            if (r[i].id == "opt:track" || r[i].id == "custom_map") { sel_[(int)Tab::Play] = (int)i; break; }
        fx.sound = Sound::Tab;
        return true;
    }
    if (id == "start") {
        if (!s.is_host || s.phase != P::Lobby || (!s.can_start && !s.can_force_start)) { fx.sound = Sound::Error; return true; }
        if (!s.can_start && !confirm_force_start_) { confirm_force_start_ = true; fx.sound = Sound::Select; return true; }
        game_frontend::Command c{};
        c.kind = CK::Start;
        c.enabled = !s.can_start;  // start with unready players (confirmed)
        confirm_force_start_ = false;
        net_->submit(std::move(c));
        fx.close = true;
        return true;
    }
    return false;
}

bool Menu::update_online(const Input &in, Effects &fx) {
    if (error_active() || tab_ != Tab::Play || quick_rail_ || sub_screen_ != SubScreen::None ||
        session_kind_ != game_frontend::SessionKind::Online || online_modal_title() || map_return_row_ >= 0)
        return false;
    if (text_id_ != "code") pad_char_ = -1;
    // pad code entry: up/down picks a character, right adds it, left deletes, A commits and joins
    if (text_id_ == "code") {
        static const int n = (int)std::strlen(netplay_online::code_alphabet());
        if (in.dy) { pad_char_ = pad_char_ < 0 ? 0 : (pad_char_ + (in.dy > 0 ? 1 : n - 1)) % n; fx.sound = Sound::Move; return true; }
        if (in.dx > 0 && pad_char_ >= 0 && text_.size() < 5) {
            text_.push_back(netplay_online::code_alphabet()[pad_char_]);
            pad_char_ = text_.size() < 5 ? pad_char_ : -1;
            fx.sound = Sound::Move;
            return true;
        }
        if (in.dx < 0) { if (pad_char_ >= 0) pad_char_ = -1; else if (!text_.empty()) text_.pop_back(); fx.sound = Sound::Back; return true; }
        if (in.ch) pad_char_ = -1;
        if ((in.accept || in.close) && pad_char_ >= 0 && text_.size() < 5) text_.push_back(netplay_online::code_alphabet()[pad_char_]);
        if (in.accept || in.close || in.back) pad_char_ = -1;
        return false;  // typing / accept / back: the shared text-entry path
    }
    if (!text_id_.empty() || !in.section) return false;
    game_frontend::Snapshot s;
    if (net_) s = net_->snapshot();
    const bool connected = s.phase != P::Offline && s.phase != P::Disconnected && s.phase != P::Error;
    if (!connected) online_browse_tab_ ^= 1;
    else if (s.phase == P::Lobby) online_lobby_tab_ ^= 1;
    else return false;
    sel_[(int)Tab::Play] = 0;
    fx.sound = Sound::Tab;
    return true;
}

}  // namespace frontend
