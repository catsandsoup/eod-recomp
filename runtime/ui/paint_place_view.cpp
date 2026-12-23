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

float View::prompt(const std::string &keys, float x) {
    static const std::pair<const char *, Key> kFaces[] = {{"A", Key::A}, {"B", Key::B}, {"X", Key::X}, {"Y", Key::Y}, {"LB", Key::LB}, {"RB", Key::RB}, {"LT", Key::LT}, {"RT", Key::RT}};
    static const std::pair<const char *, const char *> kSony[] = {{"LS", "L"}, {"RS", "R"}, {"View", "Create"}, {"Menu", "Options"}};
    const float from = x;
    size_t at = 0;
    while (at <= keys.size()) {
        const size_t end = std::min(keys.find_first_of("/+", at), keys.size());
        std::string key = keys.substr(at, end - at);
        at = end + 1;
        if (x > from) x += 6;
        bool drawn = false;
        if (frame_.glyphs != Glyphs::Keyboard) {
            for (const auto &[name, face] : kFaces) if (key == name) { x += glyph(face, x, 1006); drawn = true; }
            if (frame_.glyphs == Glyphs::PlayStation) for (const auto &[name, sony] : kSony) if (key == name) { key = sony; break; }
        } else key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
        if (drawn) continue;
        const float w = std::max(38.0f, wide(kKey, key) + 22);
        dl_->AddRectFilled(P(x, 987), P(x + w, 1025), rgb(0x0f1217), 8 * u_);
        dl_->AddRect(P(x + 1, 988), P(x + w - 1, 1024), rgb(0xaeb6c2), 7 * u_, 0, 2 * u_);
        put(kKey, x + (w - wide(kKey, key)) * 0.5f, 1006 - tall(kKey) * 0.5f, kText, key);
        x += w;
    }
    return x - from;
}

const std::vector<Control> &View::frame(ImDrawList *dl, const Frame &f, const Page &p, ImVec2 pointer) {
    dl_ = dl;
    tick();
    size(f);
    areas_.clear();
    controls_.clear();
    const auto inside = [&](ImVec2 a, ImVec2 b) { return pointer.x >= a.x && pointer.x < b.x && pointer.y >= a.y && pointer.y < b.y; };
    const crisp::Shadow soft{1, 8, rgb(0, 230)};
    fade(-W_, 0, W_ * 2, 220, rgb(0x0d0f12, 235), rgb(0x0d0f12, 0), false);
    fade(-W_, 820, W_ * 2, 1080, rgb(0x0d0f12, 0), rgb(0x0d0f12, 245), false);

    // The largest lettering that still leaves both shoulder buttons on the screen.
    const Style *title = &kTitle, *tab = &kTab;
    float pad = 18;
    const auto fits = [&] {
        float x = 96 + wide(*title, p.title) + 44 + glyph_width(Key::LB) + glyph_width(Key::RB) + 96;
        for (const Button &t : p.tabs) x += wide(*tab, t.label) + pad * 2;
        return x <= W_;
    };
    if (!fits()) { tab = &kTabTight; pad = 14; }
    if (!fits()) { title = &kTitleSmall; tab = &kTabSmall; pad = 10; }
    float x = 96;
    x += put(*title, x, 84 - tall(*title) * 0.5f, kText, p.title, soft) + (pad > 10 ? 44 : 20);
    std::vector<std::string> names;
    for (const Button &t : p.tabs) names.push_back(t.label);
    tabs(names, p.on, x, *tab, pad);
    for (const Area &a : areas_) if (a.kind == AreaTab) {
        const Button &t = p.tabs[size_t(a.a)];
        const ImVec2 from{a.x0, a.y0}, to{a.x1, a.y1};
        const bool lit = t.enabled && (inside(from, to) || p.focus == t.id);
        if (lit) dl_->AddRect(from, to, crisp::alpha(kAccent, p.focus == t.id ? 1.0f : 0.4f), 10 * u_, 0, 2.5f * u_);
        controls_.push_back({t.id, t.label, "tab", from, to, t.enabled, a.a == p.on});
    }

    x = 96;
    for (const Button &b : p.actions) {
        const float w = wide(kButton, b.label) + (b.main ? 72 : 52);
        const ImVec2 from = P(x, 884), to = P(x + w, 948);
        const bool focused = p.focus == b.id, lit = b.enabled && (focused || inside(from, to));
        const float a = b.enabled ? 1.0f : 0.45f;
        if (b.main) crisp::box(dl_, from, to, 10 * u_, crisp::alpha(rgb(lit ? 0xffcb8a : 0xffb861), a), crisp::alpha(lit ? kAccent : kAccentLow, a));
        else {
            dl_->AddRectFilled(from, to, crisp::alpha(rgb(lit ? 0x2b333f : 0x1b2129, 236), a), 10 * u_);
            dl_->AddRect(from, to, crisp::alpha(lit ? kAccent : kEdge, a), 10 * u_, 0, std::max(1.0f, 1.5f * u_));
        }
        if (focused) dl_->AddRect({from.x - 4 * u_, from.y - 4 * u_}, {to.x + 4 * u_, to.y + 4 * u_}, kAccent, 13 * u_, 0, 3 * u_);
        put(kButton, x + (b.main ? 36 : 26), 916 - tall(kButton) * 0.5f, crisp::alpha(b.main ? kDark : kText, a), b.label);
        controls_.push_back({b.id, b.label, "button", from, to, b.enabled, false});
        x += w + 14;
    }

    const float right = W_ - 96 - wide(kStrong, p.status), car = right - 22 - wide(kBody, p.car);
    put(kStrong, right, 1006 - tall(kStrong) * 0.5f, p.good ? kGood : kAccent, p.status, soft);
    put(kBody, car, 1006 - tall(kBody) * 0.5f, kGrey, p.car, soft);
    x = 96;
    for (const auto &[keys, label] : p.hints) {
        if (x + 60 + float(keys.size()) * 14 + wide(kBody, label) > car - 30) break;
        x += prompt(keys, x) + 11;
        x += put(kBody, x, 1006 - tall(kBody) * 0.5f, kText, label, {1, 6, rgb(0)}) + (narrow() ? 22 : 34);
    }
    return controls_;
}

}  // namespace paint_place
