#pragma once
// Online Co-op Career HUD, Safe-Zone Layout, 4-Layer Input Focus Stack, MCP Widget Registry,
// and Hit-Target Driver Name on Damage Banner (Milestone 1.4.3c, INV-5).

#include "dev_notice.h"
#include "online_career_eve.h"
#include "updater_service.h"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace online_career_hud {

constexpr uint64_t kStripDimAfterDriveMs = 6000;
constexpr float kStripDimmedOpacity = 0.40f;
constexpr uint64_t kToastDurationMs = 4000;
constexpr size_t kMaxToastSlots = 3;
constexpr uint64_t kChatFadeMs = 8000;
constexpr uint64_t kSpeakingFadeMs = 800;
constexpr uint64_t kFocusDebounceMs = 350;
constexpr uint64_t kHitTargetBannerMs = 2500;

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;

    bool overlaps(const Rect &o) const noexcept {
        return x < (o.x + o.w) && (x + w) > o.x && y < (o.y + o.h) && (y + h) > o.y;
    }
};

struct HudWidgetRect {
    std::string id;
    std::string label;
    std::string role;
    Rect bounds{};
    bool enabled = true;
    bool selected = false;
};

// 4-Layer Input Focus Stack: DRIVE < RETAIL_MENU < SOCIAL_OVERLAY < CHAT_INPUT.
enum class FocusLayer : uint8_t {
    Drive         = 0,
    RetailMenu    = 1,
    SocialOverlay = 2,
    ChatInput     = 3,
};

struct ToastItem {
    std::string key;
    std::string text;
    bool amber = false;
    uint64_t expires_at_ms = 0;
};

struct FriendEntry {
    std::string player_id;
    std::string gamertag;
    float distance_m = 0.0f;
    bool in_eve = false;
    bool can_warp = true;
};

// Owner Addition: Hit-Target Driver Name on Damage banner state.
struct HitTargetDamageBanner {
    bool active = false;
    std::string target_name;
    int damage_pct = 0;
    bool wrecked = false;
    bool is_human = false;
    std::string display_text;
    uint64_t expires_at_ms = 0;
};

struct SafeZoneLayout {
    Rect coop_strip{};        // Top-Left
    Rect save_status_pill{};  // Top-Left below strip
    Rect ready_up_pill{};     // Top-Center
    Rect hit_target_banner{}; // Top-Center below ready_up_pill
    Rect toast_rail{};        // Top-Right (3-slot)
    Rect dev_notice_card{};   // Top-Right below toast_rail (cap 1)
    Rect update_banner{};     // Top-Right below dev_notice_card
    Rect friends_drawer{};    // Left Edge
    Rect chat_feed{};         // Bottom-Left
    Rect ghost_badge{};       // Bottom-Center
    Rect paint_busy_prompt{}; // Center modal (only when Paint 3-Way prompt is open)

    // Reserved keep-clear zones (never overlapped by passive HUD widgets).
    Rect reserved_center_modal{};
    Rect reserved_bottom_right_speedo{};
};

SafeZoneLayout compute_safe_zone_layout(float screen_w, float screen_h) noexcept;
bool verify_passive_hud_keeps_reserved_clear(float screen_w, float screen_h) noexcept;

class OnlineCareerHud {
public:
    // 4-Layer Focus Stack (Esc/B pops one layer; 350 ms debounce).
    void push_focus(FocusLayer layer, uint64_t now_ms);
    bool pop_focus(uint64_t now_ms);
    FocusLayer active_focus() const noexcept;
    void reset_focus() noexcept;

    // Co-op Status Strip dimming (40% after 6 s driving).
    void update_driving_state(bool is_driving, uint64_t now_ms) noexcept;
    float coop_strip_opacity() const noexcept { return strip_opacity_; }

    // Deduplicated 3-slot Toast Rail (4 s fade).
    void push_toast(std::string_view key, std::string_view text, uint64_t now_ms,
                    bool amber = false, uint64_t duration_ms = kToastDurationMs);
    const std::vector<ToastItem> &toasts() const noexcept { return toasts_; }

    // Ready-Up / DNF / Spectator / Migration Top-Center banner.
    void set_status_banner(std::string text) { status_banner_ = std::move(text); }
    const std::string &status_banner() const noexcept { return status_banner_; }

    // Paint Shop 3-Way Prompt modal state (Center).
    void set_paint_busy_prompt_open(bool open) noexcept { paint_busy_prompt_open_ = open; }
    bool paint_busy_prompt_open() const noexcept { return paint_busy_prompt_open_; }

    // Ghosting Badge & Speaking Pill (Bottom-Center, 0.8 s fade).
    void set_ghosted(bool ghosted, std::string label = "Ghosted") {
        ghosted_ = ghosted;
        ghost_label_ = std::move(label);
    }
    bool ghosted() const noexcept { return ghosted_; }
    void set_speaking(std::string_view speaker_name, uint64_t now_ms);
    bool speaking_pill_visible(uint64_t now_ms) const noexcept;
    const std::string &speaking_name() const noexcept { return speaking_name_; }

    // Save status pill (Top-Left).
    void set_save_status(std::string text, bool amber = false) {
        save_status_text_ = std::move(text);
        save_status_amber_ = amber;
    }
    const std::string &save_status_text() const noexcept { return save_status_text_; }

    // Friends / Warp Drawer (Left Edge).
    void set_friends_drawer_open(bool open) noexcept { friends_drawer_open_ = open; }
    bool friends_drawer_open() const noexcept { return friends_drawer_open_; }
    void set_friends(std::vector<FriendEntry> friends) { friends_ = std::move(friends); }
    const std::vector<FriendEntry> &friends() const noexcept { return friends_; }

    // Bottom-Left Chat Feed (8 s fade).
    void push_chat(const online_career::ChatMessage &msg);
    const std::vector<online_career::ChatMessage> &chat_messages() const noexcept { return chat_messages_; }

    // MOTD & Update Banner (Top-Right, synced from eod::updater::Service).
    void sync_updater_snapshot(const eod::updater::UiSnapshot &snap);
    bool dev_notice_visible() const noexcept { return updater_snap_.show_motd && updater_snap_.active_motd.has_value(); }
    bool update_banner_visible() const noexcept { return updater_snap_.show_update_banner; }
    const eod::updater::UiSnapshot &updater_snapshot() const noexcept { return updater_snap_; }

    // Owner Addition: Hit-Target Driver Name on Damage.
    void notify_hit_target(std::string_view raw_target_name, float damage_01,
                           bool is_human, uint64_t now_ms);
    const HitTargetDamageBanner &hit_target_banner() const noexcept { return hit_target_; }

    // Per-frame tick (expires toasts, chat, speaking pill, hit-target banner).
    void tick(uint64_t now_ms);

    // Exports active MCP widget IDs for overlay_ui_tree() (runtime/ui/overlay_core.cpp:5575).
    void collect_mcp_widgets(float screen_w, float screen_h, std::vector<HudWidgetRect> &out) const;

    void reset();

private:
    std::vector<FocusLayer> focus_stack_;
    uint64_t last_focus_change_ms_ = 0;

    bool driving_ = false;
    uint64_t driving_since_ms_ = 0;
    float strip_opacity_ = 1.0f;

    std::vector<ToastItem> toasts_;
    std::string status_banner_;
    bool paint_busy_prompt_open_ = false;

    bool ghosted_ = false;
    std::string ghost_label_ = "Ghosted";
    std::string speaking_name_;
    uint64_t speaking_until_ms_ = 0;

    std::string save_status_text_;
    bool save_status_amber_ = false;

    bool friends_drawer_open_ = false;
    std::vector<FriendEntry> friends_;

    std::vector<online_career::ChatMessage> chat_messages_;
    eod::updater::UiSnapshot updater_snap_{};
    HitTargetDamageBanner hit_target_{};
};

// Process-wide singleton used by overlay_core.cpp and collision/netplay hooks.
OnlineCareerHud &global_hud();

}  // namespace online_career_hud
