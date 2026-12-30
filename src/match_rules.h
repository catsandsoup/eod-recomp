// Host-chosen match end rules for the next event (offline hub, online lobby, direct start).
// 0 in any field keeps the game's own rule. Read by the native masters:
//   kills        Battle 0x167D58 (net kills to win, native 5)
//   time_limit_s Soccer ctor 0x14B1F0 (+0x10, native 180), CaptureMaster update 0x164E60 (native 240),
//                Wrangling ctor 0x1597E8 (+0x58, native 60/45/30 by difficulty)
//   flags        CaptureMaster update 0x164E60 (flags to win, native 4)
//   laps         races, Gauntlet, Detention: session laps override (WD+0x9B0 -> 0x48501C), session_start.cpp
//   targets      multi-target modes (Gauntlet hearses, Detention buses, Wrangling quarries, Soccer balls):
//                0 = GAME DEFAULT, -1 = ALL VS 1 (single target), 1..kMaxTargets = N targets
#pragma once
#include "event_contract.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>

namespace match_rules {

struct Rules {
    int kills = 0;         // 1..kMaxKills
    int time_limit_s = 0;  // kMinTime..kMaxTime seconds
    int flags = 0;         // 1..kMaxFlags
    int laps = 0;          // 1..kMaxLaps (online lobby; offline uses PendingOfflineMatch::laps)
    int targets = 0;       // 0 = default, -1 = ALL VS 1, 1..kMaxTargets = explicit target count
    int drivers = 0;       // dares: -1 easier, 1 harder computer drivers
    int difficulty = 0;    // computer drivers: 0 = the event's own, 1 Rookie, 2 Pro, 3 Veteran, 4 Champ, 5 Legend
    int role = 0;          // field_plan::Role: which side the people play in Gauntlet and Detention
    int hunted_car = 0;    // vehicle number the hunted side drives; 0 = the event's own hearse or bus
    int other_car = 0;     // vehicle number of the model all other computer drivers take; 0 = the usual mix
    int hunt = 0;          // computer drivers: 0 = as the event has it, 1 all go for whoever leads
    int pairs = 0;         // Chain Race online: 1 = two people per chain, one in each car
    bool operator==(const Rules &o) const = default;
};

constexpr int kNativeKills = 5, kMaxKills = 999;
constexpr int kMinTime = 30, kMaxTime = 3600;
constexpr int kNativeFlags = 4, kMaxFlags = 99;
constexpr int kMaxLaps = 50;
constexpr int kTargetsAllVs1 = -1, kMaxTargets = 127;
constexpr int kMaxVehicle = 0xFFFFFF;   // vehicle numbers, those of mods too

inline constexpr const char *kDifficulty[] = {"Rookie", "Pro", "Veteran", "Champ", "Legend"};  // the game's own names

inline Rules clamp(Rules r) {
    r.kills = r.kills <= 0 ? 0 : std::min(r.kills, kMaxKills);
    r.time_limit_s = r.time_limit_s <= 0 ? 0 : std::clamp(r.time_limit_s, kMinTime, kMaxTime);
    r.flags = r.flags <= 0 ? 0 : std::min(r.flags, kMaxFlags);
    r.laps = r.laps <= 0 ? 0 : std::min(r.laps, kMaxLaps);
    if (r.targets < kTargetsAllVs1) r.targets = kTargetsAllVs1;
    else if (r.targets > kMaxTargets) r.targets = kMaxTargets;
    r.drivers = std::clamp(r.drivers, -1, 1);
    r.difficulty = std::clamp(r.difficulty, 0, 5);
    r.role = std::clamp(r.role, 0, 2);
    r.hunt = std::clamp(r.hunt, 0, 1);
    r.pairs = std::clamp(r.pairs, 0, 1);
    r.hunted_car = std::clamp(r.hunted_car, 0, kMaxVehicle);
    r.other_car = std::clamp(r.other_car, 0, kMaxVehicle);
    return r;
}

// The rules of the event being started / running. Set by session start, cleared back to native on hub return.
inline Rules &active() { static Rules r; return r; }
inline void set_active(const Rules &r) { active() = clamp(r); }

inline int kill_target() { return active().kills > 0 ? active().kills : kNativeKills; }

// Effective target count for a grid of `grid_n` cars (at least 1, at most max(1, grid_n - 1) for car-target modes).
inline int target_count(int grid_n, int default_count = 1, bool allow_equal_grid = false) {
    const int t = active().targets;
    const int raw = (t == kTargetsAllVs1) ? 1 : (t > 0 ? t : default_count);
    const int hi = allow_equal_grid ? std::max(1, kMaxTargets) : std::max(1, grid_n - 1);
    return std::clamp(raw, 1, hi);
}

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
inline std::string targets_label(int v) {
    if (v == 0) return "GAME DEFAULT";
    if (v == kTargetsAllVs1) return "ALL VS 1";
    return std::to_string(v) + (v == 1 ? " TARGET" : " TARGETS");
}

// Left/Right stepping; 0 (GAME DEFAULT) sits below the minimum and wraps with the maximum.
inline int step_value(int v, int dir, int min, int max, int (*step_of)(int)) {
    if (v <= 0) return dir >= 0 ? min : max;
    const int next = dir >= 0 ? v + step_of(v) : v - step_of(v - 1);
    if (next < min) return 0;
    if (next > max) return v == max ? 0 : max;
    return next;
}
// The same for a goal whose usual number is known: 0 stands where that number is, and the ends meet.
inline int step_goal(int v, int dir, int native, int max, int (*step_of)(int)) {
    if (v <= 0) v = native;
    const int next = dir >= 0 ? v + step_of(v) : v - step_of(v - 1);
    const int to = next < 1 ? max : next > max ? (v == max ? 1 : max) : next;
    return to == native ? 0 : to;
}
inline int step_kills(int v, int dir) {
    return step_goal(v, dir, kNativeKills, kMaxKills, [](int x) { return x < 20 ? 1 : x < 100 ? 5 : 50; });
}
inline int step_time(int v, int dir) {
    return step_value(v, dir, kMinTime, kMaxTime, [](int x) { return x < 300 ? 30 : x < 900 ? 60 : 300; });
}
inline int step_laps(int v, int dir) { return step_value(v, dir, 1, kMaxLaps, [](int) { return 1; }); }
inline int step_flags(int v, int dir) {
    return step_goal(v, dir, kNativeFlags, kMaxFlags, [](int x) { return x < 20 ? 1 : 5; });
}
inline int step_targets(int v, int dir) {
    // Cycle: 0 (GAME DEFAULT) <-> -1 (ALL VS 1) <-> 2..kMaxTargets
    if (dir >= 0) {
        if (v == 0) return kTargetsAllVs1;
        if (v == kTargetsAllVs1) return 2;
        if (v >= kMaxTargets) return 0;
        return v < 16 ? v + 1 : std::min(kMaxTargets, v + 4);
    } else {
        if (v == 0) return kMaxTargets;
        if (v == kTargetsAllVs1) return 0;
        if (v <= 2) return kTargetsAllVs1;
        return v <= 16 ? v - 1 : std::max(16, v - 4);
    }
}

// ---- Adaptive mode-rule classification (Halo-style custom setup menus) ----
enum class ModeRuleGroup : uint8_t {
    Race,
    Battle,
    Derby,
    Gauntlet,
    Detention,
    CaptureFlag,
    Wrangling,
    Soccer,
    PartyPreset
};

inline ModeRuleGroup classify_mode(std::string_view event_name, uint32_t event_type_code = 0, uint8_t preset_id = 0) {
    // Non-standard mutator presets (1..7) use party/custom rules rather than retail event settings.
    if (preset_id != 0) return ModeRuleGroup::PartyPreset;

    if (event_type_code != 0) {
        switch (events::of(event_type_code).referee) {
        case events::Referee::Battle: return ModeRuleGroup::Battle;
        case events::Referee::Gauntlet: return ModeRuleGroup::Gauntlet;
        case events::Referee::Detention: return ModeRuleGroup::Detention;
        case events::Referee::Capture: return ModeRuleGroup::CaptureFlag;
        case events::Referee::Wrangling: return ModeRuleGroup::Wrangling;
        case events::Referee::Soccer: return ModeRuleGroup::Soccer;
        case events::Referee::Derby: case events::Referee::OldDerby: case events::Referee::RedRover:
        case events::Referee::King: case events::Referee::Survival: case events::Referee::Jump:
            return ModeRuleGroup::Derby;
        case events::Referee::None: case events::Referee::Trailer: case events::Referee::PointToPoint: case events::Referee::FreeRoam:
            // Stunt Man runs on a clock, not on laps.
            return events::of(event_type_code).finish == events::Finish::Clock ? ModeRuleGroup::Derby : ModeRuleGroup::Race;
        }
    }

    // Fallback: case-insensitive name matching when catalog event_type_code is unavailable.
    std::string low;
    low.reserve(event_name.size());
    for (unsigned char c : event_name) low.push_back(static_cast<char>(std::tolower(c)));
    auto has = [&](std::string_view needle) { return low.find(needle) != std::string::npos; };

    if (has("battle") || has("free roam")) return ModeRuleGroup::Battle;
    if (has("gauntlet")) return ModeRuleGroup::Gauntlet;
    if (has("detention")) return ModeRuleGroup::Detention;
    if (has("capture") || has("downtown") || has("ctf")) return ModeRuleGroup::CaptureFlag;
    if (has("wrangl")) return ModeRuleGroup::Wrangling;
    if (has("soccer")) return ModeRuleGroup::Soccer;
    if (has("derby") || has("knockout") || has("push-off") || has("pushoff") ||
        has("red rover") || has("red_rover") || has("daredevil") || has("stunt") ||
        has("king of") || has("survival ring")) {
        return ModeRuleGroup::Derby;
    }
    return ModeRuleGroup::Race;
}

inline bool mode_uses_laps(ModeRuleGroup g) {
    return g == ModeRuleGroup::Race || g == ModeRuleGroup::Gauntlet || g == ModeRuleGroup::Detention;
}

// rule_flags: of the party mode. Tips, Infection and a last-car-running match have an end of their own.
inline bool mode_uses_kills(ModeRuleGroup g, uint8_t preset_id = 0, uint32_t rule_flags = 0) {
    constexpr uint8_t kDestructionWare = 4, kFiesta = 5, kCustomJson = 7;            // mutator::PRESET_*
    constexpr uint32_t kOwnEnd = 0x40000000u | 0x10000000u | 0x04000000u;            // mutator::RF_TIPS_TAG, RF_INFECTION_TAG, RF_PUSH_OFF
    if (rule_flags & kOwnEnd) return false;
    return g == ModeRuleGroup::Battle || preset_id == kDestructionWare || preset_id == kFiesta || preset_id == kCustomJson;
}

inline bool mode_uses_time_limit(ModeRuleGroup g) {
    return g == ModeRuleGroup::CaptureFlag || g == ModeRuleGroup::Wrangling || g == ModeRuleGroup::Soccer;
}

inline bool mode_uses_flags(ModeRuleGroup g) {
    return g == ModeRuleGroup::CaptureFlag;
}

inline bool mode_uses_targets(ModeRuleGroup g) {
    return g == ModeRuleGroup::Gauntlet || g == ModeRuleGroup::Detention ||
           g == ModeRuleGroup::Wrangling || g == ModeRuleGroup::Soccer;
}

// Online GAME DEFAULT: one hearse, bus or quarry per eight cars and one ball per sixteen, so a
// full field is not chasing a single target. A count chosen by the host always wins.
inline int online_targets(int chosen, ModeRuleGroup g, int cars) {
    if (chosen != 0 || !mode_uses_targets(g)) return chosen;
    return std::clamp((cars + (g == ModeRuleGroup::Soccer ? 8 : 4)) / (g == ModeRuleGroup::Soccer ? 16 : 8), 1, kMaxTargets);
}

// One side hunts, the other is hunted, and everybody may be on either.
inline bool mode_has_sides(ModeRuleGroup g) { return g == ModeRuleGroup::Gauntlet || g == ModeRuleGroup::Detention; }

inline const char *hunted_name(ModeRuleGroup g) { return g == ModeRuleGroup::Detention ? "bus" : "hearse"; }

inline bool mode_uses_tips_fuse(uint8_t preset_id, uint32_t rule_flags) {
    constexpr uint8_t kPresetTipsTag = 2;       // mutator::PRESET_TIPS_TAG
    constexpr uint32_t kRfTipsTag = 0x40000000u; // mutator::RF_TIPS_TAG
    return preset_id == kPresetTipsTag || (rule_flags & kRfTipsTag) != 0;
}

inline bool mode_has_safe_zone(uint32_t rule_flags) {
    constexpr uint32_t kRfPushOff = 0x04000000u; // mutator::RF_PUSH_OFF
    return (rule_flags & kRfPushOff) != 0;
}

inline bool mode_uses_fiesta_interval(uint8_t preset_id, uint32_t rule_flags) {
    constexpr uint8_t kPresetFiestaRoulette = 5;        // mutator::PRESET_FIESTA_ROULETTE
    constexpr uint32_t kRfFiestaRoulette = 0x20000000u; // mutator::RF_FIESTA_ROULETTE
    return preset_id == kPresetFiestaRoulette || (rule_flags & kRfFiestaRoulette) != 0;
}

inline bool mode_uses_shuffle_rounds(uint8_t preset_id) {
    constexpr uint8_t kPresetDestructionWare = 4; // mutator::PRESET_DESTRUCTIONWARE
    constexpr uint8_t kPresetCustomJson = 7;      // mutator::PRESET_CUSTOM_JSON
    return preset_id == kPresetDestructionWare || preset_id == kPresetCustomJson;
}

} // namespace match_rules
