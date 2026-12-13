#pragma once
// Netplay v2 wire format (state sync). Plain UDP datagrams, big endian, no host structs.
// Car snapshots are disposable. Chicken events have an ordered, acknowledged stream
// per event and peer because multiple shots can occur between snapshots.
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "netplay_car.h"
#include "netplay_event_completion.h"
#include "netplay_slot_mask.h"
#include "match_rules.h"
namespace netplay {
// 16: player/slot cap 16 -> battle_layout::kMaxCars, slot masks u16 -> SlotMask (netplay_slot_mask.h).
constexpr uint16_t kMagic = 0x7D3E, kProtocol = 17;
constexpr int kMaxPlayers = static_cast<int>(kMaxSlotBits);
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
// Match end rules (lobby trailer and K_START trailer): kills u16, time limit seconds u16, flags u8, laps u8.
inline void put_rules(Writer &w, const match_rules::Rules &r) {
    w.u16(static_cast<uint32_t>(r.kills)); w.u16(static_cast<uint32_t>(r.time_limit_s)); w.u8(static_cast<uint32_t>(r.flags)); w.u8(static_cast<uint32_t>(r.laps));
}
inline match_rules::Rules get_rules(Reader &r) {
    match_rules::Rules out;
    out.kills = static_cast<int>(r.u16()); out.time_limit_s = static_cast<int>(r.u16()); out.flags = static_cast<int>(r.u8()); out.laps = static_cast<int>(r.u8());
    return r.ok ? match_rules::clamp(out) : match_rules::Rules{};
}
inline void put_event_results(Writer &w, const std::vector<EventResultRow> &rows) {
    w.u8(rows.size());
    for (const auto &row : rows) {
        w.u8(row.slot);
        w.u8(static_cast<uint8_t>(row.state));
        w.u8(row.rank);
        w.str(row.name, 16);
        if (row.state == EventFinishState::BattleScore) w.u32(static_cast<uint32_t>(row.score));
    }
}
inline bool get_event_results(Reader &r, std::vector<EventResultRow> &rows) {
    const uint32_t count = r.u8();
    if (!count || count > kMaxPlayers) return false;
    SlotMask slots, ranks;
    std::vector<EventResultRow> decoded;
    for (uint32_t i = 0; i < count && r.ok; ++i) {
        const auto slot = static_cast<uint8_t>(r.u8());
        const auto state = static_cast<EventFinishState>(r.u8());
        const auto rank = static_cast<uint8_t>(r.u8());
        auto name = r.str();
        const auto score = state == EventFinishState::BattleScore ? static_cast<int32_t>(r.u32()) : 0;
        const bool placed = state == EventFinishState::Finished || state == EventFinishState::Survivor ||
                            state == EventFinishState::BattleScore;
        if (slot >= kMaxPlayers || slots[slot] || state <= EventFinishState::Active ||
            state > EventFinishState::BattleScore || rank > count || placed != (rank != 0) ||
            (rank && ranks[rank - 1]) || name.empty() || name.size() > 16) return false;
        slots[slot] = true;
        if (rank) ranks[rank - 1] = true;
        decoded.push_back({slot, state, rank, std::move(name), score});
    }
    if (!r.ok || r.p != r.e) return false;
    rows = std::move(decoded);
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
}  // namespace netplay
