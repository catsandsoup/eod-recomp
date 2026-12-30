// The online state as JSON, for the game MCP's online_state (src/agent_mcp.cpp). What a player could see, never the password.
#include "netplay_invariants.h"
#include "netplay_report.h"
#include "netplay_session.h"
#include "race_results.h"
#include "watch_camera.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"

namespace netplay {
std::string report_json() {
    using Json = nlohmann::json;
    static constexpr const char *kPhase[] = {"offline", "hosting", "connecting", "checking", "lobby", "loading", "waiting_for_start", "racing", "results", "disconnected", "error"};
    static constexpr const char *kStage[] = {"lobby", "waiting_race", "countdown", "starting", "racing", "over"};
    const auto cars = [](int n) { return n < 0 || n >= netplay::LobbyInvariants::kAiGameDefault ? Json("default") : n ? Json(n) : Json("players only"); };   // all together
    const auto s = session().snapshot();
    Json out = {{"phase", kPhase[size_t(s.phase)]}, {"is_host", s.is_host}, {"lobby_name", s.lobby_name}, {"code", s.code}, {"status", s.status}, {"error", s.error},
                {"over_the_race", session().strip()}, {"track", s.track_pic}, {"ready", s.ready}, {"can_start", s.can_start},
                {"public", s.public_lobby}, {"friends_only", s.friends_only}, {"password", !s.password.empty() || s.password_kept}, {"locked", s.room_locked}, {"late_join", s.late_join}};
    out["cars"] = cars(s.lobby_ai_count);
    out["can_watch"] = s.can_watch;
    if (s.ending.rear_of >= 0) out["rear_of"] = s.ending.rear_of;   // the front car of the pair
    if (s.ending.can_watch) out["watching"] = {{"spectator", s.ending.spectator}, {"slot", s.ending.watching_slot}, {"camera", watch_camera::name()}, {"still_racing", s.ending.still_racing}};
    Json rules = Json::object();
    for (const auto &o : s.options) rules[o.id] = o.value;
    out["rules"] = std::move(rules);
    Json players = Json::array();
    for (const auto &p : s.players)
        players.push_back({{"name", p.driver.empty() ? p.name : p.driver}, {"me", p.is_me}, {"host", p.is_host}, {"ready", p.ready}, {"car", p.car}, {"ping_ms", p.ping_ms},
                           {"files_ready", p.map_ready}, {"download_pct", p.download_pct}, {"waits_for_next_race", p.waiting}});
    out["players"] = std::move(players);
    const auto &e = s.evening;
    Json plan = Json::array(), votes = Json::array(), table = Json::array(), live = Json::array();
    for (const auto &v : e.plan) plan.push_back({{"track", v.track}, {"mode", v.mode}, {"laps", v.laps}, {"cars", cars(v.ai)}});
    for (size_t i = 0; i < e.choices.size(); ++i) votes.push_back({{"track", e.choices[i].track}, {"mode", e.choices[i].mode}, {"votes", i < e.votes.size() ? e.votes[i] : 0}});
    int place = 0;
    for (const auto &r : e.table) if (++place <= 10 || r.person) table.push_back({{"place", place}, {"name", r.name}, {"person", r.person}, {"points", r.points}, {"last", r.last}, {"wins", r.wins}});
    for (const auto &c : e.live) live.push_back({{"name", c.name}, {"laps", c.laps}, {"out", c.out}, {"finished", c.finished}});
    out["eve"] = {{"stage", kStage[size_t(e.stage)]}, {"running", e.running}, {"countdown_held", e.held}, {"seconds_left", e.seconds_left}, {"next_event", e.next},
                  {"plan", plan}, {"votes", votes}, {"my_vote", e.my_vote}, {"table", table}, {"live_order", live}};
    Json chat = Json::array();
    for (size_t i = s.chat.size() > 20 ? s.chat.size() - 20 : 0; i < s.chat.size(); ++i) chat.push_back(s.chat[i].name.empty() ? s.chat[i].text : s.chat[i].name + ": " + s.chat[i].text);
    out["chat"] = std::move(chat);
    if (const auto *rows = session().event_results()) {
        Json results = Json::array();
        for (const auto &r : *rows) results.push_back({r.rank, r.name, r.score});
        out["results"] = std::move(results);
    }
    // The running order as this player's own screen has it, then the final table (src/agent_online_qa.cpp compares players).
    if (s.phase == decltype(s.phase)::Racing || s.phase == decltype(s.phase)::Results) {
        static constexpr const char *kState[] = {"finished", "running", "wrecked", "quit"};  // unified_results::Status
        const auto now = race_results::collect();
        const bool race = now.kind == unified_results::Kind::Race;
        Json rows = Json::array();
        for (const auto &e : now.entries) {
            const char *how = kState[size_t(e.status)];
            rows.push_back({e.slot, e.place, e.laps, race || e.status != unified_results::Status::Finished ? how : "in", e.driver, e.time_s, e.human});
        }
        out["standings_fields"] = {"slot", "place", "laps", "state", "name", "time_s", "person"};
        out["standings_kind"] = race ? "race" : "arena";
        out["standings_official"] = session().event_results() != nullptr;
        out["standings"] = std::move(rows);
    }
    for (size_t i = 0; i < s.retail_tracks.size() && i < s.retail_track_events.size(); ++i) if (s.retail_tracks[i] == s.track_pic) out["modes_here"] = s.retail_track_events[i];
    if (!s.public_lobbies.empty()) {
        Json list = Json::array();
        for (const auto &l : s.public_lobbies)
            list.push_back({{"code", l.code}, {"host", l.host}, {"track", l.track}, {"mode", l.mode}, {"players", l.players}, {"racing", l.racing}, {"waiting_race", l.waiting_race},
                            {"password", l.password}, {"event", l.event}, {"events", l.events}, {"same_version", l.same_version}});
        out["public_lobbies"] = std::move(list);
    }
    return out.dump(-1, ' ', false, Json::error_handler_t::replace);
}
}  // namespace netplay
