// paint_place_view.cpp - see paint_place_view.h.
#include "paint_place_view.h"

#include <algorithm>
#include <cctype>

namespace paint_place {
using namespace page_kit;

const std::vector<Control> &View::draw(ImDrawList *dl, const Frame &f, const State &s, ImVec2 pointer) {
    dl_ = dl;
    tick();
    size(f);
    areas_.clear();
    controls_.clear();
    const auto add = [&](std::string id, std::string label, const char *role, ImVec2 a, ImVec2 b, bool enabled = true, bool selected = false) {
        controls_.push_back({std::move(id), std::move(label), role, a, b, enabled, selected});
        return enabled && pointer.x >= a.x && pointer.x < b.x && pointer.y >= a.y && pointer.y < b.y;
    };
    const crisp::Shadow soft{1, 8, rgb(0, 230)};
    // Shades only where words stand: the car keeps the rest of the screen.
    fade(-W_, 0, W_ * 2, 250, rgb(0x0d0f12, 225), rgb(0x0d0f12, 0), false);
    fade(-W_, 730, W_ * 2, 1080, rgb(0x0d0f12, 0), rgb(0x0d0f12, 245), false);

    const Style &title = narrow() ? kTitleSmall : kTitle, &tab = narrow() ? kTabSmall : kTab;
    float x = 96;
    x += put(title, x, 84 - tall(title) * 0.5f, kText, s.editing ? "EDIT VINYL" : "PLACE VINYL", soft) + (narrow() ? 24 : 44);
    tabs({std::begin(kSides), std::end(kSides)}, s.side, x, tab, narrow() ? 12.0f : 18.0f);
    for (const Area &a : areas_)
        if (a.kind == AreaTab) add("ps_side_" + std::to_string(a.a), kSides[a.a], "tab", {a.x0, a.y0}, {a.x1, a.y1}, true, a.a == s.side);

    const bool big = !s.name.empty() && s.name.size() <= 14 && std::all_of(s.name.begin(), s.name.end(), [](unsigned char c) { return std::isalnum(c) || c == ' '; });
    const Style &name = big ? kHeroLong : kDialog;
    put(kStrong, 96, 142, kAccent, s.panel, soft);
    put(name, 96, 142 + tall(kStrong) + 2, kText, crisp::ellipsis(name, upper(s.name), W_ * 0.34f * u_), soft);

    const bool keys = f.glyphs == Glyphs::Keyboard;
    if (!s.settings) {
        const float gap = 18, h = 122 * std::max(1.0f, text_ * 0.92f), y = 930 - h, w = (W_ - 192 - gap * float(s.tiles.size())) / (float(s.tiles.size()) + 1.45f);
        if (shown_.size() != s.tiles.size()) { shown_.assign(s.tiles.size(), {}); changed_.assign(s.tiles.size(), -9); }
        for (size_t n = 0; n < s.tiles.size(); ++n) {
            const Tile &t = s.tiles[n];
            const float left = 96 + float(n) * (w + gap);
            if (shown_[n] != t.value) { if (!shown_[n].empty()) changed_[n] = now_; shown_[n] = t.value; }
            const float lit = 1 - std::clamp((now_ - changed_[n] - 0.25f) / 0.3f, 0.0f, 1.0f);
            const ImVec2 a = P(left, y), b = P(left + w, y + h);
            const float third = (b.x - a.x) * 0.3f;
            bool less = false, more = false, over;
            if (t.steps) {
                less = add(std::string(t.id) + "_less", std::string(t.label) + " less", "button", a, {a.x + third, b.y});
                more = add(std::string(t.id) + "_more", std::string(t.label) + " more", "button", {b.x - third, a.y}, b);
                over = less || more;
            } else over = add(t.id, t.label, "button", a, b);
            dl_->AddRectFilled(a, b, rgb(over ? 0x2b333f : 0x1b2129, 228), 10 * u_);
            dl_->AddRect(a, b, crisp::mix(over ? kAccent : kEdge, kAccent, lit), 10 * u_, 0, std::max(1.0f, (lit > 0 ? 2.5f : 1.5f) * u_));
            if (t.steps) {
                const float yc = Y(y + h * 0.66f), r = 9 * u_;
                dl_->AddTriangleFilled({a.x + 24 * u_ - r, yc}, {a.x + 24 * u_ + r, yc - r}, {a.x + 24 * u_ + r, yc + r}, less ? kAccent : rgb(0xc6ccd6));
                dl_->AddTriangleFilled({b.x - 24 * u_ + r, yc}, {b.x - 24 * u_ - r, yc - r}, {b.x - 24 * u_ - r, yc + r}, more ? kAccent : rgb(0xc6ccd6));
            }
            const std::string label = std::string(t.label) + (t.key[0] ? "  " + std::string(t.key) : "");
            put(kState, left + (w - wide(kState, label)) * 0.5f, y + 14, rgb(0xc6ccd6), label);
            const Style &value = wide(kAll, t.value) < w - (t.steps ? 84 : 24) ? kAll : kState;
            put(value, left + (w - wide(value, t.value)) * 0.5f, y + h * 0.66f - tall(value) * 0.5f, crisp::mix(kText, kAccent, lit), t.value);
        }
        const char *go = s.editing ? "Save it" : "Place it";
        const float bx = 96 + float(s.tiles.size()) * (w + gap), room = W_ - 96 - bx;
        const ImVec2 a = P(bx, y), b = P(bx + room, y + h);
        crisp::shadow(dl_, a, b, 28 * u_, rgb(0, 136), false);
        crisp::box(dl_, a, b, 10 * u_, crisp::alpha(rgb(0xffb861), s.ready ? 1.0f : 0.45f), crisp::alpha(kAccentLow, s.ready ? 1.0f : 0.45f));
        const float bw = glyph_width(Key::A) + 14 + wide(kButton, go);
        const float bh = y + h * 0.5f, gx = bx + (room - bw) * 0.5f;
        put(kButton, gx + glyph(Key::A, gx, bh) + 14, bh - tall(kButton) * 0.5f, kDark, go);
        add(s.editing ? "ps_transform_apply" : "ps_stamp_vinyl", go, "button", a, b, s.ready, true);
    }
    Hints hints;
    if (s.settings) hints = {{Key::A, "Hold a value"}, {Key::X, "Back to the car"}, {Key::B, "Cancel"}};
    else if (keys) hints = {{Key::Stick, "Move, right-drag looks"}, {Key::LT, ""}, {Key::RT, "Size"}, {Key::X, "All settings"}, {Key::B, "Cancel"}};
    else hints = {{Key::LT, ""}, {Key::RT, "Size"}, {Key::Stick, "Turn"}, {Key::Y, "Hold to look"}, {Key::X, "All settings"}, {Key::B, "Cancel"}};
    footer(hints);
    return controls_;
}

}  // namespace paint_place
