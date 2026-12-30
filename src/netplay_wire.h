#pragma once
// Netplay v2 wire format (state sync). Plain UDP datagrams, big endian, no host structs.
// Car snapshots are disposable. Chicken events have an ordered, acknowledged stream
// per event and peer because multiple shots can occur between snapshots.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>
#include "netplay_car.h"
#include "netplay_event_completion.h"
#include "netplay_slot_mask.h"
#include "match_rules.h"
namespace netplay {
// 26: succession (host swap) and lobby chat; 32-byte snapshot car records sent by distance and budget, two cars per split-screen guest.
// 22: selective bounded transfer of explicitly accepted room design packages.
// 28: the host ranks every car (K_STANDINGS, result rows with laps and times).
// 21: explicit hosted design offers to selected room players.
// 20: variable-sized, losslessly encoded room appearance with explicit baked dimensions.
// 19: bounded baked room appearances with host verification.
// 18: match_rules::targets wire field + <=1200B MTU packet chunking (K_GRID, K_BATTLE_STATE, K_EVENT_RESULTS, K_LOBBY).
constexpr uint16_t kMagic = 0x7D3E, kProtocol = 30;
constexpr int kMaxPlayers = static_cast<int>(kMaxSlotBits);
constexpr size_t kMaxDatagramBytes = 1200;
constexpr size_t kOuterHeaderBytes = 4; // magic u16 + kind u8 + from u8
constexpr size_t kMaxGridCarsPerPacket = 18;
constexpr size_t kMaxResultRowsPerPacket = 28, kMaxResultName = 24;
constexpr size_t kMaxLobbyPlayersPerPacket = 11;
enum Kind : uint8_t {
    K_JOIN = 1, K_WELCOME, K_REFUSE, K_HEARTBEAT, K_LOBBY, K_START, K_TRACK, K_ROSTER, K_GO, K_END, K_LEAVE,
    K_SNAP, K_BEACON, K_KICK,
    K_PUNCH, K_PROBE, K_PROBE_REPLY,     // internet: NAT punch, friend-presence probe and its answer
    K_VOICE,                             // Opus voice frame (netplay::voice::Packet)
};
// Initial grid is event-scoped and must be applied before the guest acknowledges it.
// GRID uses the same bounded car records as SNAP, including the local human.
// GRID_ACK contains the event ID only.
constexpr uint8_t K_GRID = K_VOICE + 1, K_GRID_ACK = K_GRID + 1;
constexpr uint8_t K_FINISH_STATE = K_GRID_ACK + 1, K_FINISH_COUNTDOWN = K_FINISH_STATE + 1,
                  K_EVENT_RESULTS = K_FINISH_COUNTDOWN + 1, K_RESULT_CLOCK = K_EVENT_RESULTS + 1;
// Event ID, absolute post-contact body state, and the native damage feedback for its owner.
constexpr uint8_t K_IMPACT_STATE = K_EVENT_RESULTS + 2;
constexpr uint8_t K_BATTLE_STATE = K_IMPACT_STATE + 1, K_BATTLE_RESPAWN = K_BATTLE_STATE + 1;
constexpr uint8_t K_DAMAGE_DETAIL = K_BATTLE_RESPAWN + 1, K_DAMAGE_DETAIL_ACK = K_DAMAGE_DETAIL + 1;
constexpr uint8_t K_CHICKEN = K_DAMAGE_DETAIL_ACK + 1, K_CHICKEN_ACK = K_CHICKEN + 1;
constexpr uint8_t K_MAP_REQUEST = K_CHICKEN_ACK + 1, K_MAP_CHUNK = K_MAP_REQUEST + 1;
constexpr uint8_t K_MUTATOR_CONFIG = K_MAP_CHUNK + 1, K_MUTATOR_CONFIG_ACK = K_MUTATOR_CONFIG + 1;
constexpr uint8_t K_MUTATOR_ROUND = K_MUTATOR_CONFIG_ACK + 1, K_MUTATOR_ROUND_ACK = K_MUTATOR_ROUND + 1;
constexpr uint8_t K_MUTATOR_TRIGGER = K_MUTATOR_ROUND_ACK + 1;
// Host -> guests: Succession. Both ways: chat (serial u32, player u8, text), sent three times and dropped by serial.
constexpr uint8_t K_SUCCESSION = K_MUTATOR_TRIGGER + 1, K_CHAT = K_SUCCESSION + 1;
// Host -> guests: event u32, serial u32, the running order of every car (races).
constexpr uint8_t K_STANDINGS = K_CHAT + 1;
// Host -> guests: event u32, tick u32, words u16, page u8, then a page of the referee's words (netplay_referee.h).
// Page 255 is soccer's ball: 12 pose, 3 speed and 3 spin floats.
constexpr uint8_t K_REFEREE = K_STANDINGS + 1, kBallPage = 255;
// Both ways: event u32, tick u32, then rows of netplay_towed (what hangs behind each car).
constexpr uint8_t K_TOWED = K_REFEREE + 1;
// Host -> guests: serial u32, page u8, pages u8, a part of eve::encode() (netplay_eve.h) until the guest has it all.
// Guest -> host: that serial u32, event u32, vote u8.
constexpr uint8_t K_EVENING = K_TOWED + 1, K_VOTE = K_EVENING + 1;
// Host -> players in the lobby during a race: event u32, cars u8, laps u8, count u8, then {name, laps u8, state u8} in running order.
constexpr uint8_t K_LIVE = K_VOTE + 1;
constexpr size_t kLiveRows = 10;
// Guest in the lobby -> host: event u32, on u8. The host then sends it the event as it does to a driver, and K_GO also
// carries the race's tick u32 and clock f32. The watcher has no car: it sends nothing about the race.
constexpr uint8_t K_WATCH = K_LIVE + 1;
// Host -> guests: event u32, then one page of match::Match::write() (event_rules.h): rules, roles and scores of the match.
constexpr uint8_t K_MATCH = K_WATCH + 1;
// Rear driver of a chained pair -> host, and host -> the guest who drives the front car: event u32, tick u32, slot u8, netplay_towed::Pedals.
constexpr uint8_t K_PEDALS = K_MATCH + 1;
// Guest -> host: event u32, then a crash of the guest's own car (netplay_hit.h).
constexpr uint8_t K_HIT = K_PEDALS + 1;
// Chat from nobody: joined, left, wrecked, won.
constexpr uint8_t kSystemChat = 254;
// guest phase, reported in heartbeats
enum Phase : uint8_t { P_LOBBY = 0, P_STARTED, P_CAR_DONE, P_LOADED, P_RACING, P_DONE };

struct Writer {
    std::vector<uint8_t> b;
    void u8(uint32_t v) { b.push_back((uint8_t)v); }
    void u16(uint32_t v) { u8(v >> 8); u8(v); }
    void u32(uint32_t v) { u16(v >> 16); u16(v); }
    void f32(float f) { uint32_t u; std::memcpy(&u, &f, 4); u32(u); }
    void i16(float v, float scale) { int x = (int)(v * scale); if (x > 32767) x = 32767; if (x < -32768) x = -32768; u16((uint16_t)x); }
    void str(const std::string &s, size_t max) { size_t n = s.size() < max ? s.size() : max; u8((uint32_t)n); b.insert(b.end(), s.begin(), s.begin() + n); }
};
struct Reader {
    const uint8_t *p, *e; bool ok = true;
    Reader(const uint8_t *d, size_t n) : p(d), e(d + n) {}
    uint32_t u8() { if (p >= e) { ok = false; return 0; } return *p++; }
    uint32_t u16() { uint32_t a = u8(); return (a << 8) | u8(); }
    uint32_t u32() { uint32_t a = u16(); return (a << 16) | u16(); }
    float f32() { uint32_t u = u32(); float f; std::memcpy(&f, &u, 4); return f; }
    float i16(float scale) { return (float)(int16_t)u16() / scale; }
    std::string str() { size_t n = u8(); if (size_t(e - p) < n) { ok = false; return {}; } std::string s((const char *)p, n); p += n; return s; }
};
// Match end rules (lobby trailer and K_START trailer): kills u16, time limit seconds u16, flags u8, laps u8, targets i8, drivers i8,
// difficulty u8, role u8, hunted car u32, other cars u32, hunt u8, pairs u8.
constexpr int kRulesBytes = 20;
inline void put_rules(Writer &w, const match_rules::Rules &r) {
    const match_rules::Rules c = match_rules::clamp(r);
    w.u16(static_cast<uint32_t>(c.kills)); w.u16(static_cast<uint32_t>(c.time_limit_s));
    w.u8(static_cast<uint32_t>(c.flags)); w.u8(static_cast<uint32_t>(c.laps));
    w.u8(static_cast<uint8_t>(static_cast<int8_t>(c.targets)));
    w.u8(static_cast<uint8_t>(static_cast<int8_t>(c.drivers)));
    w.u8(static_cast<uint32_t>(c.difficulty));
    w.u8(static_cast<uint32_t>(c.role)); w.u32(static_cast<uint32_t>(c.hunted_car)); w.u32(static_cast<uint32_t>(c.other_car)); w.u8(static_cast<uint32_t>(c.hunt)); w.u8(static_cast<uint32_t>(c.pairs));
}
inline match_rules::Rules get_rules(Reader &r) {
    match_rules::Rules out;
    out.kills = static_cast<int>(r.u16()); out.time_limit_s = static_cast<int>(r.u16());
    out.flags = static_cast<int>(r.u8()); out.laps = static_cast<int>(r.u8());
    if (!r.ok) return match_rules::Rules{};
    if (r.p < r.e) out.targets = static_cast<int>(static_cast<int8_t>(r.u8()));
    if (r.p < r.e) out.drivers = static_cast<int>(static_cast<int8_t>(r.u8()));
    if (r.p < r.e) out.difficulty = static_cast<int>(r.u8());
    if (r.p < r.e) { out.role = static_cast<int>(r.u8()); out.hunted_car = static_cast<int>(r.u32()); out.other_car = static_cast<int>(r.u32()); out.hunt = static_cast<int>(r.u8()); out.pairs = static_cast<int>(r.u8()); }
    return r.ok ? match_rules::clamp(out) : match_rules::Rules{};
}
inline void put_result_row(Writer &w, const EventResultRow &row) {
    w.u8(row.slot); w.u8(static_cast<uint8_t>(row.state)); w.u8(row.rank); w.str(row.name, kMaxResultName);
    w.u32(static_cast<uint32_t>(row.score));
    w.u8(row.laps); w.u32(row.time_ms); w.u32(row.best_ms);
}
inline EventResultRow get_result_row(Reader &r) {
    EventResultRow row{};
    row.slot = static_cast<uint8_t>(r.u8());
    row.state = static_cast<EventFinishState>(r.u8());
    row.rank = static_cast<uint8_t>(r.u8());
    row.name = r.str();
    row.score = static_cast<int32_t>(r.u32());
    row.laps = static_cast<uint8_t>(r.u8()); row.time_ms = r.u32(); row.best_ms = r.u32();
    return row;
}
// Every place is held once. A car that finished, survived or scored always has one.
inline bool valid_result_rows(const std::vector<EventResultRow> &rows, size_t total) {
    SlotMask slots, ranks;
    for (const auto &row : rows) {
        const bool placed = row.state == EventFinishState::Finished || row.state == EventFinishState::Survivor ||
                            row.state == EventFinishState::BattleScore;
        if (row.slot >= kMaxPlayers || slots[row.slot] || row.state <= EventFinishState::Active ||
            row.state > EventFinishState::Eliminated || row.rank > total || (placed && !row.rank) ||
            (row.rank && ranks[row.rank - 1]) || row.name.empty() || row.name.size() > kMaxResultName) return false;
        slots[row.slot] = true;
        if (row.rank) ranks[row.rank - 1] = true;
    }
    return true;
}
// The running order, first car first. 128 cars are 896 bytes.
inline void put_standings(Writer &w, const std::vector<Standing> &cars) {
    w.u8(static_cast<uint32_t>(cars.size()));
    for (const auto &c : cars) { w.u8(c.slot); w.u8(static_cast<uint8_t>(c.state)); w.u8(c.laps); w.u32(c.time_ms); }
}
inline bool get_standings(Reader &r, size_t cars, std::vector<Standing> &out) {
    if (r.u8() != cars) return false;
    SlotMask seen;
    std::vector<Standing> decoded(cars);
    for (auto &c : decoded) {
        c.slot = static_cast<uint8_t>(r.u8()); c.state = static_cast<EventFinishState>(r.u8()); c.laps = static_cast<uint8_t>(r.u8()); c.time_ms = r.u32();
        if (c.slot >= cars || seen[c.slot] || c.state > EventFinishState::Eliminated) return false;
        seen[c.slot] = true;
    }
    if (!r.ok || r.p != r.e) return false;
    out = std::move(decoded);
    return true;
}
inline uint8_t event_results_page_count(size_t total_rows) {
    return total_rows ? static_cast<uint8_t>((total_rows + kMaxResultRowsPerPacket - 1) / kMaxResultRowsPerPacket) : 0;
}
inline void put_event_results_page(Writer &w, const std::vector<EventResultRow> &rows, uint8_t page) {
    const uint8_t pages = event_results_page_count(rows.size());
    const size_t start = static_cast<size_t>(page) * kMaxResultRowsPerPacket;
    const size_t end = start < rows.size() ? std::min(rows.size(), start + kMaxResultRowsPerPacket) : start;
    w.u8(static_cast<uint32_t>(rows.size()));
    w.u8(page);
    w.u8(pages);
    w.u8(static_cast<uint32_t>(end - start));
    for (size_t i = start; i < end; ++i) {
        put_result_row(w, rows[i]);
    }
}
inline bool get_event_results_page(Reader &r, uint8_t &total_rows, uint8_t &page, uint8_t &pages,
                                   std::vector<EventResultRow> &page_rows) {
    const uint32_t total = r.u8(), pg = r.u8(), pg_count = r.u8(), count = r.u8();
    if (!r.ok || !total || total > static_cast<uint32_t>(kMaxPlayers)) return false;
    const uint8_t expected_pages = event_results_page_count(total);
    if (pg_count != expected_pages || pg >= pg_count) return false;
    const size_t start = static_cast<size_t>(pg) * kMaxResultRowsPerPacket;
    const size_t expected_count = std::min(static_cast<size_t>(total) - start, kMaxResultRowsPerPacket);
    if (count != expected_count) return false;
    std::vector<EventResultRow> decoded;
    decoded.reserve(count);
    for (uint32_t i = 0; i < count && r.ok; ++i) decoded.push_back(get_result_row(r));
    if (!r.ok || r.p != r.e || !valid_result_rows(decoded, total)) return false;
    total_rows = static_cast<uint8_t>(total);
    page = static_cast<uint8_t>(pg);
    pages = static_cast<uint8_t>(pg_count);
    page_rows = std::move(decoded);
    return true;
}
inline bool validate_assembled_event_results(const std::vector<EventResultRow> &rows) {
    return !rows.empty() && rows.size() <= static_cast<size_t>(kMaxPlayers) && valid_result_rows(rows, rows.size());
}
struct LobbyPlayerWire {
    uint8_t id = 0;
    std::string name;
    bool ready = false;
    std::string vname;
    uint16_t ping = 0;
    bool waiting = false;
    uint32_t vehicle = 0;
    uint8_t download_pct = 100;
};
inline uint8_t lobby_page_count(size_t total_players) {
    return total_players ? static_cast<uint8_t>((total_players + kMaxLobbyPlayersPerPacket - 1) / kMaxLobbyPlayersPerPacket) : 0;
}
inline void put_lobby_players_page(Writer &w, const std::vector<LobbyPlayerWire> &players, uint8_t page) {
    const uint8_t pages = lobby_page_count(players.size());
    const size_t start = static_cast<size_t>(page) * kMaxLobbyPlayersPerPacket;
    const size_t end = start < players.size() ? std::min(players.size(), start + kMaxLobbyPlayersPerPacket) : start;
    w.u8(static_cast<uint32_t>(players.size()));
    w.u8(page);
    w.u8(pages);
    w.u8(static_cast<uint32_t>(end - start));
    for (size_t i = start; i < end; ++i) {
        const auto &p = players[i];
        w.u8(p.id);
        w.str(p.name, 16);
        w.u8((p.ready ? 1u : 0u) | (p.waiting ? 2u : 0u));
        w.str(p.vname, 48);
        w.u16(p.ping); w.u32(p.vehicle); w.u8(p.download_pct);
    }
}
inline bool get_lobby_players_page(Reader &r, uint8_t &total_players, uint8_t &page, uint8_t &pages,
                                   std::vector<LobbyPlayerWire> &page_players) {
    const uint32_t total = r.u8(), pg = r.u8(), pg_count = r.u8(), count = r.u8();
    if (!r.ok || total < 2 || total > static_cast<uint32_t>(kMaxPlayers)) return false;
    const uint8_t expected_pages = lobby_page_count(total);
    if (pg_count != expected_pages || pg >= pg_count) return false;
    const size_t start = static_cast<size_t>(pg) * kMaxLobbyPlayersPerPacket;
    const size_t expected_count = std::min(static_cast<size_t>(total) - start, kMaxLobbyPlayersPerPacket);
    if (count != expected_count) return false;
    SlotMask seen;
    std::vector<LobbyPlayerWire> decoded;
    decoded.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        LobbyPlayerWire player;
        player.id = static_cast<uint8_t>(r.u8());
        if (player.id >= kMaxPlayers || seen[player.id]) { r.ok = false; return false; }
        seen[player.id] = true;
        player.name = r.str();
        const unsigned flags = r.u8();
        player.ready = (flags & 1u) != 0;
        player.waiting = (flags & 2u) != 0;
        player.vname = r.str();
        player.ping = static_cast<uint16_t>(r.u16());
        player.vehicle = r.u32();
        player.download_pct = static_cast<uint8_t>(std::min(r.u8(), 100u));
        if (!r.ok) return false;
        decoded.push_back(std::move(player));
    }
    total_players = static_cast<uint8_t>(total);
    page = static_cast<uint8_t>(pg);
    pages = static_cast<uint8_t>(pg_count);
    page_players = std::move(decoded);
    return true;
}
inline void put_car(Writer &w, uint8_t slot, uint32_t tick, const netplay_car::State &s) {
    w.u8(slot); w.u32(tick);
    for (int i = 9; i < 12; ++i) w.f32(s.pose[i]);
    for (int i = 0; i < 3; ++i) w.f32(s.vel[i]);
    for (int i = 0; i < 3; ++i) w.i16(s.ang[i], 2000.f);
    float q[4]; netplay_car::matrix_to_quat(s.pose, q);
    if (q[3] < 0) for (float &v : q) v = -v;
    for (float v : q) w.i16(v, 32000.f);
    w.i16(s.steer, 30000.f); w.i16(s.gas, 30000.f); w.i16(s.brake, 30000.f); w.u8(s.handbrake > .5f); w.u8((uint8_t)(int8_t)s.gear);
    w.u8(s.warp_gen); w.f32(s.damage); w.u8(s.damage_stage);
}
inline bool get_car(Reader &r, uint8_t &slot, uint32_t &tick, netplay_car::State &s) {
    slot = (uint8_t)r.u8(); tick = r.u32();
    for (int i = 9; i < 12; ++i) s.pose[i] = r.f32();
    for (int i = 0; i < 3; ++i) s.vel[i] = r.f32();
    for (int i = 0; i < 3; ++i) s.ang[i] = r.i16(2000.f);
    float q[4]; for (float &v : q) v = r.i16(32000.f);
    netplay_car::quat_to_matrix(q, s.pose);
    s.steer = r.i16(30000.f); s.gas = r.i16(30000.f); s.brake = r.i16(30000.f); s.handbrake = r.u8() ? 1.f : 0.f; s.gear = (int8_t)r.u8();
    s.warp_gen = static_cast<uint8_t>(r.u8()); s.damage = r.f32(); s.damage_stage = r.u8();
    return r.ok && s.damage >= 0 && s.damage <= 4 && s.damage_stage <= 12 && netplay_car::valid_state(s);
}
inline uint8_t grid_page_count(size_t total_cars) {
    return total_cars ? static_cast<uint8_t>((total_cars + kMaxGridCarsPerPacket - 1) / kMaxGridCarsPerPacket) : 0;
}
inline void put_grid_page(Writer &w, uint32_t event_id, const std::vector<netplay_car::State> &grid, uint8_t page) {
    const uint8_t pages = grid_page_count(grid.size());
    const size_t start = static_cast<size_t>(page) * kMaxGridCarsPerPacket;
    const size_t end = start < grid.size() ? std::min(grid.size(), start + kMaxGridCarsPerPacket) : start;
    w.u32(event_id);
    w.u8(static_cast<uint32_t>(grid.size()));
    w.u8(page);
    w.u8(pages);
    w.u8(static_cast<uint32_t>(end - start));
    for (size_t i = start; i < end; ++i) put_car(w, static_cast<uint8_t>(i), 0, grid[i]);
}
inline bool get_grid_page(Reader &r, uint32_t &event_id, uint8_t &total_cars, uint8_t &page, uint8_t &pages,
                          std::vector<std::pair<uint8_t, netplay_car::State>> &cars) {
    const uint32_t id = r.u32(), total = r.u8(), pg = r.u8(), pg_count = r.u8(), count = r.u8();
    if (!r.ok || !total || total > static_cast<uint32_t>(kMaxPlayers)) return false;
    const uint8_t expected_pages = grid_page_count(total);
    if (pg_count != expected_pages || pg >= pg_count) return false;
    const size_t start = static_cast<size_t>(pg) * kMaxGridCarsPerPacket;
    const size_t expected_count = std::min(static_cast<size_t>(total) - start, kMaxGridCarsPerPacket);
    if (count != expected_count) return false;
    std::vector<std::pair<uint8_t, netplay_car::State>> decoded;
    decoded.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        uint8_t slot = 0; uint32_t tick = 0; netplay_car::State st{};
        if (!get_car(r, slot, tick, st) || slot != static_cast<uint8_t>(start + i) || tick != 0) return false;
        decoded.emplace_back(slot, st);
    }
    if (!r.ok || r.p != r.e) return false;
    event_id = id;
    total_cars = static_cast<uint8_t>(total);
    page = static_cast<uint8_t>(pg);
    pages = static_cast<uint8_t>(pg_count);
    cars = std::move(decoded);
    return true;
}
}  // namespace netplay
