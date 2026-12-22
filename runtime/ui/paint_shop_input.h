#pragma once

#include <cmath>
#include <string>
#include <string_view>
#include <vector>

namespace paint_shop_input {

enum class Mode {
    Browse, Color, Hex, Placement, LayerEdit, Text, Exit, Replace, Import, FileBrowser,
    SaveAs, Commands, Camera, ConfirmPart, LayerName, Share, External, GalleryDetail,
    GalleryText, PartTarget, ScalarExact, Saving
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
        const float across = horizontal ? std::abs(dy) : std::abs(dx);
        if (along <= 1.f) continue;
        // Measure the forward gap between edges. Wide neighbouring buttons
        // otherwise lose to a small swatch on the next row.
        const float extent = horizontal ? (widget.w + from->w) * .5f : (widget.h + from->h) * .5f;
        const float score = std::fmax(0.f, along - extent) + .1f * along + 2.7f * across;
        if (score < best_score) { best = &widget; best_score = score; }
    }
    return best ? best->id : std::string(current);
}

} // namespace paint_shop_input
