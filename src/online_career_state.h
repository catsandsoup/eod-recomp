#pragma once
// Native Online Co-op Career state (Milestone 1.4.3b).
// Lifts retail 4-car / 20-part / slot-shifting limits, tracks both rank and rep_points/homes_beaten
// (Trace Surprise #2), preserves signed negative mid-Eve repair cash (Trace Surprise #7), and
// separates Home Base vs. active Eve via CoopCampaignState::phase + world_epoch (Trace Surprise #6).

#include <array>
#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

namespace online_career {

// Header-inline active flag so standalone unit tests (eod_career_unlocks_test, native_save_test,
// DecompParity) never hit undefined-symbol linker errors while still sharing a single process-wide
// Online Career mode bit.
inline std::atomic<bool> &active_flag() noexcept {
    static std::atomic<bool> flag{false};
    return flag;
}

inline bool is_active() noexcept {
    return active_flag().load(std::memory_order_acquire);
}

inline void set_active(bool on) noexcept {
    active_flag().store(on, std::memory_order_release);
}

// Active profile save_seq mirrored for lightweight tutorial gating (InfoTextShowOnce, AC-39).
inline std::atomic<uint64_t> &active_save_seq_atomic() noexcept {
    static std::atomic<uint64_t> seq{0};
    return seq;
}

inline uint64_t active_save_seq() noexcept {
    return active_save_seq_atomic().load(std::memory_order_acquire);
}

inline void set_active_save_seq(uint64_t seq) noexcept {
    active_save_seq_atomic().store(seq, std::memory_order_release);
}

// Trace Surprise #1: [Cheats] (career_money, career_rank, career_open, career_free_swap)
// are suppressed whenever Online Co-op Career is active.
inline bool cheats_suppressed() noexcept {
    return is_active();
}

// AC-39: Tutorial suppression policy for InfoTextShowOnce (0x00383A98).
// - Offline (!is_active()): never suppress (retail behavior intact).
// - Online (is_active()): allow Grandma alert (id == 0) once ONLY when save_seq == 0;
//   suppress Sweeney's (id == 2, 3), Upgrader (id == 4), and all other tutorials.
inline bool should_suppress_tutorial(int32_t infotext_id) noexcept {
    if (!is_active()) return false;
    if (infotext_id == 0 && active_save_seq() == 0) return false;
    return true;
}

// Trace Surprise #4: CareerGarageCar (0x002E4280) stores 800 + vehicle_id (e.g. 865 for Top 65).
// Normalize to canonical vehicle_id before persisting in NativeOwnedCar.
inline uint32_t normalize_career_vehicle_id(uint32_t raw_id) noexcept {
    if (raw_id >= 800u && raw_id < 1000u) return raw_id - 800u;
    return raw_id;
}

struct ScopedOnlineMode {
    bool prev = false;
    explicit ScopedOnlineMode(bool on = true) noexcept : prev(is_active()) { set_active(on); }
    ~ScopedOnlineMode() noexcept { set_active(prev); }
    ScopedOnlineMode(const ScopedOnlineMode &) = delete;
    ScopedOnlineMode &operator=(const ScopedOnlineMode &) = delete;
};

enum class CampaignPhase : uint8_t {
    HOME_BASE_GHOSTED = 0,
    HOME_BASE_SOLID   = 1,
    EVE_BARRIER       = 2,
    EVE_ACTIVE        = 3,
    STANDINGS         = 4,
};

inline const char *phase_name(CampaignPhase p) noexcept {
    switch (p) {
        case CampaignPhase::HOME_BASE_GHOSTED: return "HOME_BASE_GHOSTED";
        case CampaignPhase::HOME_BASE_SOLID:   return "HOME_BASE_SOLID";
        case CampaignPhase::EVE_BARRIER:       return "EVE_BARRIER";
        case CampaignPhase::EVE_ACTIVE:        return "EVE_ACTIVE";
        case CampaignPhase::STANDINGS:         return "STANDINGS";
    }
    return "UNKNOWN";
}

// Cosmetic unlock bit flags (purely visual; server-validated on equip).
constexpr uint32_t kCosmeticFlagRedSiren = 1u << 0;

struct NativeOwnedCar {
    uint64_t stable_id = 0;
    uint32_t vehicle_id = 0;
    uint32_t parts_mask = 0;
    std::array<uint8_t, 8> upgrade_stages{};
    float damage = 0.0f;
    std::array<uint8_t, 32> paint_sha256{};
    uint32_t cosmetic_flags = 0;
    uint16_t arcade_skin_id = 0;

    bool operator==(const NativeOwnedCar &) const = default;
};

struct NativeCareerProfile {
    std::string player_id;
    std::string gamertag;
    uint32_t save_version = 1;
    uint64_t save_seq = 0;
    int64_t cash = 75;              // Signed: mid-Eve repairs can go negative (Trace Surprise #7).
    int32_t rank = 99;              // 0-based retail convention: 99 = 100th, 0 = 1st/Champion.
    int32_t rep_points = 0;         // Troy's Place reputation gate (Trace Surprise #2).
    uint32_t homes_beaten = 0;      // Bitmask of beaten home challenges (Trace Surprise #2).
    uint64_t active_car_id = 0;
    std::vector<NativeOwnedCar> garage;
    uint64_t unlocked_cosmetics_mask = 0;
    uint64_t unlocked_skins_mask = 0;

    uint64_t next_stable_car_id() const noexcept;
    NativeOwnedCar &add_car(uint32_t raw_vehicle_id);
    bool remove_car(uint64_t stable_id);
    NativeOwnedCar *find_car(uint64_t stable_id) noexcept;
    const NativeOwnedCar *find_car(uint64_t stable_id) const noexcept;
    void apply_cash_delta(int64_t delta) noexcept { cash += delta; }
};

struct CoopCampaignState {
    std::string campaign_id;
    std::string host_player_id;
    int32_t host_unlock_rank = 99;
    uint16_t world_epoch = 1;
    uint32_t eve_calendar_seed = 0;
    int32_t active_eve_id = -1;
    CampaignPhase phase = CampaignPhase::HOME_BASE_GHOSTED;

    // Trace Surprise #6: never use legacy game_state.career.in_eve to distinguish Home Base vs Eve.
    bool is_home_base() const noexcept {
        return phase == CampaignPhase::HOME_BASE_GHOSTED || phase == CampaignPhase::HOME_BASE_SOLID;
    }
    bool is_eve_active() const noexcept {
        return phase == CampaignPhase::EVE_ACTIVE || phase == CampaignPhase::STANDINGS;
    }
    uint16_t advance_epoch() noexcept {
        world_epoch = static_cast<uint16_t>(world_epoch + 1u);
        if (world_epoch == 0) world_epoch = 1;
        return world_epoch;
    }
};

// Global runtime state accessors for UI / session integration.
NativeCareerProfile &active_profile();
CoopCampaignState &active_campaign();
void reset_active_session();

}  // namespace online_career
