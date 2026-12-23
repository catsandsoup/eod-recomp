#pragma once

#include <cmath>
#include <string>
#include <string_view>
#include <vector>

namespace paint_shop_input {

enum class Mode {
    Browse, Color, Hex, Placement, LayerEdit, Text, Exit, Replace, Import, FileBrowser,
    SaveAs, Commands, Camera, ConfirmPart, LayerName, Share, External, GalleryDetail,
    GalleryText, PartTarget, ScalarExact, Saving, DraftFound
};

enum class CancelScope { ExactEntry, Scalar, Stroke, Transform, Placement, Hex, External, Preview, ExitEditor, Dialog };

// Back always cancels the innermost transaction. It may request editor exit
// only from Browse when neither a preview nor an edit is outstanding.
constexpr CancelScope cancel_scope(Mode mode, bool scalar, bool stroke, bool preview) {
    if (mode == Mode::ScalarExact) return CancelScope::ExactEntry;
    if (scalar) return CancelScope::Scalar;
    if (stroke) return CancelScope::Stroke;
    switch (mode) {
        case Mode::LayerEdit: return CancelScope::Transform;
        case Mode::Placement: return CancelScope::Placement;
        case Mode::Hex: return CancelScope::Hex;
        case Mode::External: return CancelScope::External;
        case Mode::Browse: return preview ? CancelScope::Preview : CancelScope::ExitEditor;
        default: return CancelScope::Dialog;
    }
}

// Feed pointer clicks, controller/keyboard confirmation and semantic activation
// through one latch. The same frame can never commit two neighboring controls.
inline bool activate(bool enabled, bool clicked, std::string_view id, std::string_view remote,
                     std::string_view confirm, bool &consumed) {
    if (!enabled || consumed || (!clicked && remote != id && confirm != id)) return false;
    consumed = true;
    return true;
}

// Widget geometry already belongs to the semantic overlay tree. Keep focus
// selection shared across all tabs and modals and skip disabled actions.
template<class Widget>
std::string directional_focus(const std::vector<Widget> &widgets, std::string_view current,
                              int horizontal, int vertical) {
    if (!horizontal && !vertical) return std::string(current);
    const Widget *from = nullptr;
    for (const auto &widget : widgets) {
        if (widget.enabled && widget.id == current) from = &widget;
    }
    if (!from) {
        for (const auto &widget : widgets) if (widget.enabled) return widget.id;
        return std::string(current);
    }
    const Widget *best = nullptr;
    float best_score = 1e20f;
    for (const auto &widget : widgets) {
        if (!widget.enabled || widget.id == from->id) continue;
        const float dx = widget.x + widget.w * .5f - from->x - from->w * .5f;
        const float dy = widget.y + widget.h * .5f - from->y - from->h * .5f;
        const float along = horizontal ? dx * horizontal : dy * vertical;
        // Going up or down, anything overhead or underfoot counts as in line, however
        // wide it is. Otherwise a full-width button beats a nearer row of small ones.
        const float across = horizontal ? std::abs(dy)
            : std::fmax(0.f, std::abs(dx) - (widget.w + from->w) * .5f) + .1f * std::abs(dx);
        if (along <= 1.f) continue;
        // Measure the forward gap between edges. Wide neighbouring buttons
        // otherwise lose to a small swatch on the next row.
        const float extent = horizontal ? (widget.w + from->w) * .5f : (widget.h + from->h) * .5f;
        const float score = std::fmax(0.f, along - extent) + .1f * along + 2.7f * across;
        if (score < best_score) { best = &widget; best_score = score; }
    }
    return best ? best->id : std::string(current);
}

// The areas the View button steps through. Tabs are left out: LB and RB change them.
enum class Region { Panel, Layers, Header, Tabs };
inline Region region(std::string_view id) {
    if (id == "ps_tab_tools" || id == "ps_tab_text") return Region::Panel; // buttons on the Vinyls page
    if (id.starts_with("ps_tab_")) return Region::Tabs;
    if (id.starts_with("ps_stack_")) return Region::Layers;
    if (id == "ps_undo" || id == "ps_redo" || id == "ps_cam_cycle" || id == "ps_save" || id == "ps_exit") return Region::Header;
    return Region::Panel;
}

// Where focus lands in an area: on what is already chosen there, else on its first control.
template<class Widget>
std::string region_focus(const std::vector<Widget> &widgets, Region where) {
    const Widget *first = nullptr;
    for (const auto &widget : widgets) {
        if (!widget.enabled || region(widget.id) != where) continue;
        if (widget.selected && widget.role != "tab") return widget.id;
        if (!first) first = &widget;
    }
    return first ? first->id : std::string{};
}

template<class Widget>
std::string next_region(const std::vector<Widget> &widgets, std::string_view current) {
    const int from = region(current) == Region::Tabs ? 2 : static_cast<int>(region(current));
    for (int step = 1; step < 3; ++step)
        if (auto id = region_focus(widgets, static_cast<Region>((from + step) % 3)); !id.empty()) return id;
    return std::string(current);
}

// One D-pad press on a slider, in the units it shows: a degree, a pixel, a percent.
inline float fine_step(std::string_view format, float lo, float hi) {
    if (format.starts_with("%.0f")) return 1.f;
    if (format.starts_with("%.3f")) return .002f;
    if (format.starts_with("%.2f")) return hi - lo > 2.f ? .05f : .01f;
    return (hi - lo) * .01f;
}

} // namespace paint_shop_input
