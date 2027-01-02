#include "online_career_hud.h"

#include <algorithm>
#include <cmath>

namespace online_career_hud {

SafeZoneLayout compute_safe_zone_layout(float screen_w, float screen_h) noexcept {
    const float w = std::max(screen_w, 640.0f);
    const float h = std::max(screen_h, 480.0f);
    const float margin_x = w * 0.025f;
    const float margin_y = h * 0.025f;

    SafeZoneLayout l{};
    // Top-Left: Co-op Status Strip + Save Status Pill
    l.coop_strip = {margin_x, margin_y, w * 0.24f, h * 0.065f};
    l.save_status_pill = {margin_x, margin_y + h * 0.075f, w * 0.18f, h * 0.038f};

    // Top-Center: Ready-Up / DNF / Spectator / Migration banner + Hit-Target Name on Damage
    l.ready_up_pill = {w * 0.34f, margin_y, w * 0.32f, h * 0.055f};
    l.hit_target_banner = {w * 0.36f, margin_y + h * 0.065f, w * 0.28f, h * 0.045f};

    // Top-Right: 3-slot Toast Rail + Dev Notice Card (cap 1) + Update Banner
    const float right_w = w * 0.25f;
    const float right_x = w - margin_x - right_w;
    l.toast_rail = {right_x, margin_y, right_w, h * 0.16f};
    l.dev_notice_card = {right_x, margin_y + h * 0.175f, right_w, h * 0.11f};
    l.update_banner = {right_x, margin_y + h * 0.295f, right_w, h * 0.085f};

    // Left Edge: Friends / Warp Drawer (kept cleanly left of Center modal)
    l.friends_drawer = {margin_x, h * 0.22f, w * 0.22f, h * 0.42f};

    // Bottom-Left: Chat Feed
    l.chat_feed = {margin_x, h * 0.72f, w * 0.28f, h * 0.22f};

    // Bottom-Center: Ghosting Badge & Speaking Pill
    l.ghost_badge = {w * 0.38f, h * 0.89f, w * 0.24f, h * 0.065f};

    // Center modal (only used when Paint 3-Way prompt is open)
    l.paint_busy_prompt = {w * 0.30f, h * 0.32f, w * 0.40f, h * 0.36f};

    // Keep-clear reserved zones: Center (yesno.lyt / 3-Way Paint) and Bottom-Right (speedometer)
    l.reserved_center_modal = {w * 0.30f, h * 0.32f, w * 0.40f, h * 0.36f};
    l.reserved_bottom_right_speedo = {w * 0.70f, h * 0.70f, w * 0.28f, h * 0.28f};
    return l;
}

bool verify_passive_hud_keeps_reserved_clear(float screen_w, float screen_h) noexcept {
    const SafeZoneLayout l = compute_safe_zone_layout(screen_w, screen_h);
    const Rect passive[] = {
        l.coop_strip,
        l.save_status_pill,
        l.ready_up_pill,
        l.hit_target_banner,
        l.toast_rail,
        l.dev_notice_card,
        l.update_banner,
        l.friends_drawer,
        l.chat_feed,
        l.ghost_badge,
    };
    for (const Rect &r : passive) {
        if (r.overlaps(l.reserved_center_modal)) return false;
        if (r.overlaps(l.reserved_bottom_right_speedo)) return false;
    }
    return true;
}

void OnlineCareerHud::push_focus(FocusLayer layer, uint64_t now_ms) {
    if (layer == FocusLayer::Drive) {
        focus_stack_.clear();
        last_focus_change_ms_ = now_ms;
        return;
    }
    // Enforce strict ordering: DRIVE < RETAIL_MENU < SOCIAL_OVERLAY < CHAT_INPUT.
    while (!focus_stack_.empty() && static_cast<uint8_t>(focus_stack_.back()) >= static_cast<uint8_t>(layer)) {
        focus_stack_.pop_back();
    }
    focus_stack_.push_back(layer);
    last_focus_change_ms_ = now_ms;
}

bool OnlineCareerHud::pop_focus(uint64_t now_ms) {
    if (focus_stack_.empty()) return false;
    if (now_ms >= last_focus_change_ms_ && (now_ms - last_focus_change_ms_) < kFocusDebounceMs) {
        return false;  // 350 ms debounce protects against double-pop.
    }
    focus_stack_.pop_back();
    last_focus_change_ms_ = now_ms;
    return true;
}

FocusLayer OnlineCareerHud::active_focus() const noexcept {
    return focus_stack_.empty() ? FocusLayer::Drive : focus_stack_.back();
}

void OnlineCareerHud::reset_focus() noexcept {
    focus_stack_.clear();
    last_focus_change_ms_ = 0;
}

void OnlineCareerHud::update_driving_state(bool is_driving, uint64_t now_ms) noexcept {
    if (!is_driving) {
        driving_ = false;
        driving_since_ms_ = 0;
        strip_opacity_ = 1.0f;
        return;
    }
    if (!driving_) {
        driving_ = true;
        driving_since_ms_ = now_ms;
        strip_opacity_ = 1.0f;
        return;
    }
    if (now_ms >= driving_since_ms_ && (now_ms - driving_since_ms_) >= kStripDimAfterDriveMs) {
        strip_opacity_ = kStripDimmedOpacity;
    } else {
        strip_opacity_ = 1.0f;
    }
}

void OnlineCareerHud::push_toast(std::string_view key, std::string_view text, uint64_t now_ms,
                                 bool amber, uint64_t duration_ms) {
    const uint64_t exp = now_ms + (duration_ms ? duration_ms : kToastDurationMs);
    // Deduplicate by key: refresh existing slot in place.
    for (auto &t : toasts_) {
        if (t.key == key) {
            t.text.assign(text);
            t.amber = amber;
            t.expires_at_ms = exp;
            return;
        }
    }
    if (toasts_.size() >= kMaxToastSlots) {
        toasts_.erase(toasts_.begin());
    }
    toasts_.push_back(ToastItem{std::string(key), std::string(text), amber, exp});
}

void OnlineCareerHud::set_speaking(std::string_view speaker_name, uint64_t now_ms) {
    speaking_name_ = online_career::sanitize_gamertag(speaker_name);
    speaking_until_ms_ = now_ms + kSpeakingFadeMs;
}

bool OnlineCareerHud::speaking_pill_visible(uint64_t now_ms) const noexcept {
    return !speaking_name_.empty() && now_ms < speaking_until_ms_;
}

void OnlineCareerHud::push_chat(const online_career::ChatMessage &msg) {
    chat_messages_.push_back(msg);
    constexpr size_t kMaxChatRows = 8;
    if (chat_messages_.size() > kMaxChatRows) {
        chat_messages_.erase(chat_messages_.begin());
    }
}

void OnlineCareerHud::sync_updater_snapshot(const eod::updater::UiSnapshot &snap) {
    updater_snap_ = snap;
}

void OnlineCareerHud::notify_hit_target(std::string_view raw_target_name, float damage_01,
                                        bool is_human, uint64_t now_ms) {
    const float clamped = std::clamp(damage_01, 0.0f, 1.0f);
    const int pct = static_cast<int>(std::lround(clamped * 100.0f));
    hit_target_.active = true;
    hit_target_.target_name = online_career::sanitize_gamertag(raw_target_name);
    hit_target_.damage_pct = pct;
    hit_target_.wrecked = (pct >= 100);
    hit_target_.is_human = is_human;
    hit_target_.expires_at_ms = now_ms + kHitTargetBannerMs;
    if (hit_target_.wrecked) {
        hit_target_.display_text = hit_target_.target_name + " — WRECKED";
    } else {
        hit_target_.display_text = hit_target_.target_name + " — " + std::to_string(pct) + "% DMG";
    }
}

void OnlineCareerHud::tick(uint64_t now_ms) {
    toasts_.erase(std::remove_if(toasts_.begin(), toasts_.end(),
                                 [now_ms](const ToastItem &t) { return now_ms >= t.expires_at_ms; }),
                  toasts_.end());

    chat_messages_.erase(std::remove_if(chat_messages_.begin(), chat_messages_.end(),
                                        [now_ms](const online_career::ChatMessage &m) {
                                            return now_ms >= m.timestamp_ms && (now_ms - m.timestamp_ms) >= kChatFadeMs;
                                        }),
                         chat_messages_.end());

    if (hit_target_.active && now_ms >= hit_target_.expires_at_ms) {
        hit_target_.active = false;
    }
}

void OnlineCareerHud::collect_mcp_widgets(float screen_w, float screen_h, std::vector<HudWidgetRect> &out) const {
    const SafeZoneLayout l = compute_safe_zone_layout(screen_w, screen_h);

    out.push_back({"coop_strip", "Co-op Status", "status", l.coop_strip, true, false});
    out.push_back({"ready_up_pill", status_banner_.empty() ? "Ready-Up" : status_banner_, "banner",
                   l.ready_up_pill, !status_banner_.empty(), false});
    out.push_back({"paint_busy_prompt", "Save & Join / Discard & Join / Decline", "dialog",
                   l.paint_busy_prompt, paint_busy_prompt_open_, paint_busy_prompt_open_});
    out.push_back({"ghost_badge", ghost_label_, "badge", l.ghost_badge, ghosted_, false});
    out.push_back({"friends_drawer", "Friends & Warp", "drawer", l.friends_drawer, friends_drawer_open_, false});
    out.push_back({"toast_rail", "Notifications", "rail", l.toast_rail, !toasts_.empty(), false});
    out.push_back({"save_status_pill", save_status_text_.empty() ? "Save OK" : save_status_text_, "status",
                   l.save_status_pill, !save_status_text_.empty(), false});
    out.push_back({"dev_notice_card",
                   (updater_snap_.show_motd && updater_snap_.active_motd.has_value())
                       ? updater_snap_.active_motd->title
                       : "Notice",
                   "card", l.dev_notice_card, dev_notice_visible(), false});
    out.push_back({"update_banner",
                   updater_snap_.available_version.empty() ? "Update" : ("Update " + updater_snap_.available_version),
                   "banner", l.update_banner, update_banner_visible(), false});
    if (hit_target_.active) {
        out.push_back({"hit_target_banner", hit_target_.display_text, "banner",
                       l.hit_target_banner, true, false});
    }
}

void OnlineCareerHud::reset() {
    focus_stack_.clear();
    last_focus_change_ms_ = 0;
    driving_ = false;
    driving_since_ms_ = 0;
    strip_opacity_ = 1.0f;
    toasts_.clear();
    status_banner_.clear();
    paint_busy_prompt_open_ = false;
    ghosted_ = false;
    ghost_label_ = "Ghosted";
    speaking_name_.clear();
    speaking_until_ms_ = 0;
    save_status_text_.clear();
    save_status_amber_ = false;
    friends_drawer_open_ = false;
    friends_.clear();
    chat_messages_.clear();
    updater_snap_ = {};
    hit_target_ = {};
}

OnlineCareerHud &global_hud() {
    static OnlineCareerHud hud{};
    return hud;
}

}  // namespace online_career_hud
