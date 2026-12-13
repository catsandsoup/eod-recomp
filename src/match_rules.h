// Host-chosen match end rules for the next event (offline hub, online lobby, direct start).
// 0 in any field keeps the game's own rule. Read by the native masters:
//   kills        Battle 0x167D58 (net kills to win, native 5)
//   time_limit_s Soccer ctor 0x14B1F0 (+0x10, native 180), CaptureMaster update 0x164E60 (native 240),
//                Wrangling ctor 0x1597E8 (+0x58, native 60/45/30 by difficulty)
//   flags        CaptureMaster update 0x164E60 (flags to win, native 4)
//   laps         races, Gauntlet, Detention: session laps override (WD+0x9B0 -> 0x48501C), session_start.cpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <string>

namespace match_rules {

struct Rules {
    int kills = 0;         // 1..kMaxKills
    int time_limit_s = 0;  // kMinTime..kMaxTime seconds
    int flags = 0;         // 1..kMaxFlags
    int laps = 0;          // 1..kMaxLaps (online lobby; offline uses PendingOfflineMatch::laps)
    bool operator==(const Rules &o) const { return kills == o.kills && time_limit_s == o.time_limit_s && flags == o.flags && laps == o.laps; }
};

constexpr int kNativeKills = 5, kMaxKills = 999;
constexpr int kMinTime = 30, kMaxTime = 3600;
constexpr int kNativeFlags = 4, kMaxFlags = 99;
constexpr int kMaxLaps = 50;

inline Rules clamp(Rules r) {
    r.kills = r.kills <= 0 ? 0 : std::min(r.kills, kMaxKills);
    r.time_limit_s = r.time_limit_s <= 0 ? 0 : std::clamp(r.time_limit_s, kMinTime, kMaxTime);
    r.flags = r.flags <= 0 ? 0 : std::min(r.flags, kMaxFlags);
    r.laps = r.laps <= 0 ? 0 : std::min(r.laps, kMaxLaps);
    return r;
}

// The rules of the event being started / running. Set by session start, cleared back to native on hub return.
inline Rules &active() { static Rules r; return r; }
inline void set_active(const Rules &r) { active() = clamp(r); }

inline int kill_target() { return active().kills > 0 ? active().kills : kNativeKills; }

// ---- UI (offline hub and online lobby) ----
inline std::string kills_label(int v) {
    return v <= 0 ? "GAME DEFAULT (" + std::to_string(kNativeKills) + ")" : std::to_string(v) + " KILLS";
}
inline std::string time_label(int s) {
    if (s <= 0) return "GAME DEFAULT";
    return std::to_string(s / 60) + ":" + (s % 60 < 10 ? "0" : "") + std::to_string(s % 60);
}
inline std::string laps_label(int v) { return v <= 0 ? "GAME DEFAULT" : std::to_string(v) + " LAPS"; }
inline std::string flags_label(int v) {
    return v <= 0 ? "GAME DEFAULT (" + std::to_string(kNativeFlags) + ")" : std::to_string(v) + " FLAGS";
}

// Left/Right stepping; 0 (GAME DEFAULT) sits below the minimum and wraps with the maximum.
inline int step_value(int v, int dir, int min, int max, int (*step_of)(int)) {
    if (v <= 0) return dir >= 0 ? min : max;
    const int next = dir >= 0 ? v + step_of(v) : v - step_of(v - 1);
    if (next < min) return 0;
    if (next > max) return v == max ? 0 : max;
    return next;
}
inline int step_kills(int v, int dir) {
    return step_value(v, dir, 1, kMaxKills, [](int x) { return x < 20 ? 1 : x < 100 ? 5 : 50; });
}
inline int step_time(int v, int dir) {
    return step_value(v, dir, kMinTime, kMaxTime, [](int x) { return x < 300 ? 30 : x < 900 ? 60 : 300; });
}
inline int step_laps(int v, int dir) { return step_value(v, dir, 1, kMaxLaps, [](int) { return 1; }); }
inline int step_flags(int v, int dir) {
    return step_value(v, dir, 1, kMaxFlags, [](int x) { return x < 20 ? 1 : 5; });
}

} // namespace match_rules
