// paint_ui_anim.h — Retained per-widget animation state for ImGui Paint Shop.
// Lightweight, zero-allocation steady state, ticked once per frame by io.DeltaTime.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include "../../third_party/imgui/imgui.h"
#include "paint_ui_tokens.h"

namespace paint_ui {

struct WidgetAnim {
    float hover = 0.0f;
    float focus = 0.0f;
    float press = 0.0f;
    float scale = 1.0f;
    float toggle = -1.0f;
};

struct AnimBank {
    std::unordered_map<uint32_t, WidgetAnim> items;
    float time = 0.0f;
    float tab_x = -1.0f;
    float tab_w = 0.0f;

    void begin_frame(float dt) {
        dt = std::clamp(dt, 0.0f, 0.05f);
        time += dt;
        last_dt_ = dt;
    }

    float dt() const { return last_dt_; }

    float damp(float current, float target, float speed) const {
        const float k = 1.0f - std::exp(-speed * std::max(last_dt_, 1e-4f));
        return current + (target - current) * k;
    }

    static uint32_t hash_id(const char *id) {
        uint32_t h = 2166136261u;
        if (!id) return h;
        for (const unsigned char *p = reinterpret_cast<const unsigned char *>(id); *p; ++p) {
            h ^= *p;
            h *= 16777619u;
        }
        return h;
    }

    WidgetAnim &update(const char *id, bool hovered, bool focused, bool active) {
        const uint32_t key = hash_id(id);
        WidgetAnim &a = items[key];
        a.hover = damp(a.hover, hovered ? 1.0f : 0.0f, tokens::kHoverSpeed);
        a.focus = damp(a.focus, focused ? 1.0f : 0.0f, tokens::kHoverSpeed);
        a.press = damp(a.press, active  ? 1.0f : 0.0f, 22.0f);
        const float pop = std::max(a.hover, a.focus) * tokens::kSwatchPop - a.press * 0.04f;
        a.scale = 1.0f + pop;
        return a;
    }

    // Smooth breathing glow pulse in [0.68, 1.0].
    float glow_pulse() const {
        return 0.84f + 0.16f * std::sin(time * tokens::kPulseSpeed);
    }

    // Glide the skewed active tab highlight across the tab bar.
    void glide_tab(float target_x, float target_w) {
        if (tab_x < 0.0f) {
            tab_x = target_x;
            tab_w = target_w;
        } else {
            tab_x = damp(tab_x, target_x, tokens::kTabGlide);
            tab_w = damp(tab_w, target_w, tokens::kTabGlide);
        }
    }

private:
    float last_dt_ = 1.0f / 60.0f;
};

} // namespace paint_ui
