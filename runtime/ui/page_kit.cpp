// page_kit.cpp - see page_kit.h.
#include "page_kit.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>

#include "../../src/workshop_service.h"
#include "overlay.h"

namespace page_kit {
namespace {
const std::vector<Style> kStyles{kTitle, kTitleSmall, kTab, kTabTight, kTabSmall, kShelf, kHero, kHeroLong, kName, kNameOn, kAll, kDialog, kRace, kValue, kNumber, kBody, kState, kStateOn, kLead, kRaceLine, kStrong, kButton, kRow, kKey};
const char *const kKeys[] = {"Enter", "Esc", "Space", "R", "Q", "E", "PgUp", "PgDn", "S", "Drag"};
}  // namespace

std::string upper(std::string t) { for (char &c : t) c = char(toupper((unsigned char)c)); return t; }
static double g_passed = 0;
void pass(double s) { g_passed += s; }
double seconds() { return g_passed + std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

Input Kit::settle(const Input &given) {
    Input in = given;
    if (in.dx || in.dy || in.accept || in.back) mouse_rests_ = true, rest_x_ = last_x_, rest_y_ = last_y_;
    if (in.click) mouse_rests_ = false;
    if (in.mouse_moved && mouse_rests_) {
        if (rest_x_ < 0) rest_x_ = in.mx, rest_y_ = in.my;
        if (std::hypot(in.mx - rest_x_, in.my - rest_y_) < 24 * u_) in.mouse_moved = false;
        else mouse_rests_ = false;
    }
    if (given.mouse_moved || in.click) last_x_ = given.mx, last_y_ = given.my;
    return in;
}

void Kit::dialog_input(const Input &in) {
    const int n = int(dialog_.options.size());
    bool go = in.accept;
    if (const Area *a = hit(in, AreaOption)) { dialog_.focus = a->a; go |= in.click; }
    int turn = in.dx;
    if (in.click && dialog_.step) turn += (hit(in, AreaMore) ? 1 : 0) - (hit(in, AreaLess) ? 1 : 0);
    if (in.dy) { dialog_.focus = (dialog_.focus + (in.dy > 0 ? 1 : n - 1)) % n; sound_ = Sound::Move; }
    else if (turn && dialog_.step) { dialog_.step(turn); dialog_.focus = 0; sound_ = Sound::Move; }
    else if (in.back || in.close) {
        if (dialog_.undo) dialog_.undo();
        close_dialog();
        sound_ = Sound::Back;
    } else if (go) {
        const auto run = dialog_.options[size_t(dialog_.focus)].run;
        sound_ = Sound::Select;
        close_dialog();
        if (run) run();
    }
}

void Kit::quad_picture(uint32_t tex, ImVec2 a, ImVec2 b, float zoom, ImU32 tint, float r, ImDrawFlags corners) {
    const float m = 0.5f - 0.5f / zoom;
    if (r > 0) dl_->AddImageRounded(ImTextureID(tex), a, b, ImVec2(m, m), ImVec2(1 - m, 1 - m), tint, r, corners);
    else dl_->AddImage(ImTextureID(tex), a, b, ImVec2(m, m), ImVec2(1 - m, 1 - m), tint);
}

float Kit::glyph_width(Key k) const {
    if (frame_.glyphs == Glyphs::Keyboard) return kKeys[int(k)][1] ? std::max(38.0f, wide(kKey, kKeys[int(k)]) + 22) : 38.0f;
    return k < Key::LB ? 38.0f : k == Key::Start ? std::max(38.0f, wide(kKey, "Start") + 22) : 52.0f;
}

// One button prompt, centred on yc; returns its width. Follows the device in use and the player's own button layout.
float Kit::glyph(Key k, float x, float yc, float a) {
    static constexpr int kAction[] = {MENU_ACCEPT, MENU_BACK, MENU_DETAILS, MENU_RESET, MENU_TAB_LEFT, MENU_TAB_RIGHT, MENU_SECTION_LEFT, MENU_SECTION_RIGHT};
    const float y = yc - 19;
    std::string label = kKeys[int(k)];
    ImU32 edge = rgb(0xaeb6c2), ink = IM_COL32_WHITE;
    float r = 8;
    if (frame_.glyphs != Glyphs::Keyboard && k >= Key::Start) label = k == Key::Start ? "Start" : frame_.glyphs == Glyphs::Xbox ? "RS" : "R";
    else if (frame_.glyphs != Glyphs::Keyboard) {
        int at = 0;
        while (at < MENU_ACTION_COUNT && kMenuPadButtons[at] != frame_.pad[kAction[int(k)]]) ++at;
        if (at == MENU_ACTION_COUNT) at = kAction[int(k)];
        if (frame_.glyphs == Glyphs::PlayStation) {
            if (at < 4) {  // cross, circle, square, triangle: drawn sharp at any size, in the same ring as the lettered buttons
                static constexpr ImU32 kEdges[] = {rgb(0x69a8f5), rgb(0xf0796b), rgb(0xe58ac8), rgb(0x5fd0a5)}, kInks[] = {rgb(0xacd0ff), rgb(0xffb4aa), rgb(0xffc4ea), rgb(0xa5efd2)};
                const ImVec2 c = P(x + 19, yc);
                const float line = 2.6f * u_, d = 6.2f * u_;
                const ImU32 col = crisp::alpha(kInks[at], a);
                dl_->AddCircleFilled(c, 19 * u_, crisp::alpha(rgb(0x0f1217), a), 48);
                dl_->AddCircle(c, 18 * u_, crisp::alpha(kEdges[at], a), 48, 2 * u_);
                if (at == 0) { dl_->AddLine(ImVec2(c.x - d, c.y - d), ImVec2(c.x + d, c.y + d), col, line); dl_->AddLine(ImVec2(c.x - d, c.y + d), ImVec2(c.x + d, c.y - d), col, line); }
                if (at == 1) dl_->AddCircle(c, 7.4f * u_, col, 32, line);
                if (at == 2) dl_->AddRect(ImVec2(c.x - d, c.y - d), ImVec2(c.x + d, c.y + d), col, 0, 0, line);
                if (at == 3) dl_->AddTriangle(ImVec2(c.x, c.y - 8.2f * u_), ImVec2(c.x + 7.6f * u_, c.y + 5.0f * u_), ImVec2(c.x - 7.6f * u_, c.y + 5.0f * u_), col, line);
                return 38;
            }
        }
        label = menu_button_name(kMenuPadButtons[at], frame_.glyphs == Glyphs::Xbox);
        if (label.size() == 1) {
            r = 19;
            if (label == "A") { edge = rgb(0x6fd07b); ink = rgb(0xa9efb1); }
            if (label == "B") { edge = rgb(0xf0796b); ink = rgb(0xffb4aa); }
            if (label == "X") { edge = rgb(0x69a8f5); ink = rgb(0xacd0ff); }
            if (label == "Y") { edge = rgb(0xf1c64d); ink = rgb(0xffe08d); }
        }
    }
    const float w = label.size() == 1 ? 38 : std::max(38.0f, wide(kKey, label) + 22);
    dl_->AddRectFilled(P(x, y), P(x + w, y + 38), crisp::alpha(rgb(0x0f1217), a), r * u_);
    dl_->AddRect(P(x + 1, y + 1), P(x + w - 1, y + 37), crisp::alpha(edge, a), (r - 1) * u_, 0, 2 * u_);
    put(kKey, x + (w - wide(kKey, label)) * 0.5f, yc - tall(kKey) * 0.5f, crisp::alpha(ink, a), label);
    return w;
}

ui_preview::Pic car_portrait(const menu_car::Want &want) {
    if (want.garage < 0)
        if (const auto pic = ui_preview::car(want.number); pic.ok()) return pic;
    struct Drawn { std::shared_ptr<const menu_model::Image> image; ui_preview::Pic pic; };
    static std::map<std::string, Drawn> kept;
    const auto image = menu_car::portrait(want);
    if (!image) return {};
    Drawn &d = kept[want.model + "/" + std::to_string(want.number) + "/" + std::to_string(want.garage) + "/" + std::to_string(want.seat_slot)];
    if (d.image != image) {
        d.image = image;
        std::vector<uint32_t> px(size_t(image->w) * image->h);
        std::memcpy(px.data(), image->rgba.data(), px.size() * 4);
        d.pic.tex = overlay_set_texture(d.pic.tex, int(image->w), int(image->h), std::move(px));
        d.pic.aspect = float(image->w) / float(image->h);
    }
    return d.pic;
}

bool Kit::show_car(const menu_car::Want &want, float low, float zoom) {
    car_shown_ = false;
    if (!want.number || !menu_model::available()) return false;
    const auto car = menu_car::get(want);
    if (!car || !car->mesh) return false;
    int pw, ph;
    picture_box(pw, ph);
    const std::array<float, 6> at{yaw_, pitch_, float(pw), float(ph), low, zoom};
    if (car != car_ || at != model_at_ || !model_) {
        car_ = car;
        model_at_ = at;
        auto v = std::make_shared<menu_model::View>();
        v->mesh = car->mesh;
        v->coats = car->coats;
        v->w = pw;
        v->h = ph;
        v->centre_x = 0.12f;
        v->centre_y = low;
        menu_model::orbit(*v, yaw_, pitch_, zoom);
        model_ = v;
        menu_model::show(model_);
    }
    return car_shown_ = true;
}

void Kit::turn_car(const Input &in) {
    const float dt = std::clamp(now_ - turn_t_, 0.0f, 0.1f);
    turn_t_ = now_;
    const bool free = car_shown_ && !dialog_open_ && !racing_;
    if (in.mouse_down && !car_drag_ && in.click && free && in.mx > X(W_ * 0.42f) && in.my > Y(120) && in.my < Y(545) && !hit(in, AreaButton) && !hit(in, AreaMore) && !hit(in, AreaRow)) { car_drag_ = true; drag_x_ = in.mx; drag_y_ = in.my; }
    if (!in.mouse_down) car_drag_ = false;
    if (car_drag_) {
        const float dx = (in.mx - drag_x_) / u_ * 0.0062f, dy = (in.my - drag_y_) / u_ * 0.003f;
        drag_x_ = in.mx, drag_y_ = in.my;
        yaw_ -= dx;
        pitch_ += dy;
        if (dt > 0) spin_ += (-dx / dt - spin_) * std::min(1.0f, dt * 18);
    } else {
        const auto curve = [](float v) { return v * std::fabs(v); };
        const float want = free ? -curve(in.turn) * 3.4f : 0;
        spin_ += (want - spin_) * std::min(1.0f, dt * (std::fabs(want) > 0.01f ? 12.0f : 4.5f));
        if (std::fabs(spin_) < 0.002f) spin_ = 0;
        yaw_ += spin_ * dt;
        if (free) pitch_ += curve(in.tilt) * 0.9f * dt;
    }
    pitch_ = std::clamp(pitch_, 0.02f, 0.62f);
}

void Kit::backdrop(const std::string &path, bool full, uint32_t film) {
    (void)full;
    dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), kInk);
    if (contrast_) return;  // no pictures behind words
    const float x0 = W_ * 0.22f, h = 844;
    int pw, ph;
    picture_box(pw, ph);
    const auto texture = [&](const std::string &p) { return p == kLiveCar ? kOverlayModelTex : crisp::picture(p, pw, ph, 0.5f, 0.4f); };
    if (!path.empty() && (layers_.empty() || layers_.back().path != path) && texture(path)) {
        layers_.push_back({path, now_});
        if (layers_.size() > 3) layers_.erase(layers_.begin());
    }
    if (path.empty() && !layers_.empty()) {  // nothing chosen: the last picture leaves
        if (gone_t_ < 0) gone_t_ = now_;
        if (now_ - gone_t_ > 0.25f) layers_.clear();
    } else gone_t_ = -1;
    dl_->PushClipRect(P(x0, 0), P(W_, 780), true);
    for (size_t n = 0; n < layers_.size(); ++n) {
        const uint32_t tex = texture(layers_[n].path);
        if (!tex) continue;
        const float in = std::clamp((now_ - layers_[n].t) / 0.22f, 0.0f, 1.0f) * (gone_t_ < 0 ? 1.0f : std::clamp(1 - (now_ - gone_t_) / 0.22f, 0.0f, 1.0f)), push = still_ ? 1 : std::clamp((now_ - layers_[n].t) / 14.0f, 0.0f, 1.0f);
        const float zoom = layers_[n].path == kLiveCar ? 1.0f : 1.0f + 0.05f * (1 - (1 - push) * (1 - push));
        quad_picture(tex, P(x0, 0), P(W_, h), zoom, IM_COL32(255, 255, 255, int(255 * in)));
    }
    if (film) film_ = film;
    film_in_.go(film ? 1.0f : 0.0f, now_, film ? 0.6f : 0.12f);
    if (const float in = film_in_.at(now_); film_ && in > 0.002f) quad_picture(film_, P(x0, 0), P(W_, h), 1, IM_COL32(255, 255, 255, int(255 * std::min(in, 1.0f))));
    dl_->PopClipRect();
    if (layers_.size() > 1 && now_ - layers_.back().t > 0.25f) layers_.erase(layers_.begin(), layers_.end() - 1);
    // the three shades that keep words readable over any picture
    const ImU32 none = rgb(0x0d0f12, 0);
    fade(x0 - 1, 0, W_ * 0.36f, 1080, kInk, rgb(0x0d0f12, 224), true);
    fade(W_ * 0.36f, 0, W_ * 0.66f, 1080, rgb(0x0d0f12, 224), none, true);
    fade(0, 1080 * 0.42f, W_, 1080 * 0.69f, none, kInk, false);
    dl_->AddRectFilled(P(0, 1080 * 0.69f), P(W_, 1080), kInk);
    fade(0, 0, W_, 1080 * 0.18f, rgb(0x0d0f12, 204), none, false);
}

float Kit::tabs(const std::vector<std::string> &names, int on, float x, const Style &style, float pad) {
    x += glyph(Key::LB, x, 84);
    for (int i = 0; i < int(names.size()); ++i) {
        const float w = wide(style, names[size_t(i)]) + pad * 2;
        put(style, x + pad, 68, i == on ? kAccent : rgb(0xc6ccd6), names[size_t(i)]);
        areas_.push_back({X(x), Y(54), X(x + w), Y(114), AreaTab, i, 0});
        if (i == on) {
            if (!line_ready_) { line_x_.jump(x); line_w_.jump(w); line_ready_ = true; }
            line_x_.go(x, now_, 0.16f);
            line_w_.go(w, now_, 0.16f);
        }
        x += w;
    }
    const float lx = line_x_.at(now_), lw = line_w_.at(now_);
    crisp::shadow(dl_, P(lx, 110), P(lx + lw, 114), 18 * u_, rgb(0xffab47, 136));
    dl_->AddRectFilled(P(lx, 110), P(lx + lw, 114), kAccent);
    x += glyph(Key::RB, x, 84);
    return x;
}

void Kit::ring(float rx, float ry, float w, float h, float in) {
    if (!ring_ready_) { ring_x_.jump(rx); ring_y_.jump(ry); ring_w_.jump(w); ring_h_.jump(h); ring_ready_ = true; }
    ring_x_.go(rx, now_, 0.1f);
    ring_y_.go(ry, now_, 0.1f);
    ring_w_.go(w, now_, 0.1f);
    ring_h_.go(h, now_, 0.1f);
    const float k = std::clamp((now_ - bump_t_) / 0.14f, 0.0f, 1.0f), nudge = still_ ? 0 : 9 * std::sin(k * 3.14159f);
    const float x = ring_x_.at(now_) + bump_.x * nudge, yy = ring_y_.at(now_) + bump_.y * nudge, rw = ring_w_.at(now_), rh = ring_h_.at(now_);
    if (contrast_) { dl_->AddRect(P(x, yy), P(x + rw, yy + rh), crisp::alpha(kYellow, in), 12 * u_, 0, 6 * u_); return; }
    crisp::shadow(dl_, P(x, yy), P(x + rw, yy + rh), 26 * u_, crisp::alpha(rgb(0xffab47, 102), in), true, 4 * u_);
    dl_->AddRect(P(x - 1, yy - 1), P(x + rw + 1, yy + rh + 1), crisp::alpha(rgb(0x1a1207, 119), in), 13 * u_, 0, 2 * u_);
    dl_->AddRect(P(x + 2, yy + 2), P(x + rw - 2, yy + rh - 2), crisp::alpha(kAccent, in), 10 * u_, 0, 4 * u_);
}

// The orange button: the one thing this page wants pressed.
void Kit::main_button(Key key, const std::string &label, float x, float y, float a, float &w, float &h) {
    h = 36 + 34 * std::max(1.0f, text_);
    w = 22 + 34 + wide(kButton, label) + glyph_width(key) + 14;
    const float dip = now_ - press_t_ < 0.16f ? 1 - 0.035f * std::sin(std::clamp((now_ - press_t_) / 0.16f, 0.0f, 1.0f) * 3.14159f) : 1;
    const float gx = w * (1 - dip) * 0.5f, gy = h * (1 - dip) * 0.5f, r = 7 * u_;
    const ImVec2 b0 = P(x + gx, y + gy), b1 = P(x + w - gx, y + h - gy);
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    crisp::shadow(dl_, ImVec2(b0.x, b0.y + 8 * u_), ImVec2(b1.x, b1.y + 8 * u_), 28 * u_, ink(rgb(0, 136)), false);
    crisp::box(dl_, b0, b1, r, ink(rgb(0xffb861)), ink(kAccentLow));
    dl_->AddRectFilled(ImVec2(b0.x + r * 0.6f, b0.y), ImVec2(b1.x - r * 0.6f, b0.y + std::max(1.0f, u_)), ink(IM_COL32(255, 255, 255, 102)));
    const float tx = x + 22 + glyph(key, x + 22, y + h * 0.5f, a) + 14;
    put(kButton, tx, y + (h - tall(kButton)) * 0.5f, ink(kDark), label);
    areas_.push_back({b0.x, b0.y, b1.x, b1.y, AreaButton, 0, 0});
}

// What the Workshop is downloading, right-aligned on `at`.
void Kit::downloads(float at) {
    const auto snap = workshop::service().snapshot();
    // what is downloading
    double done = 0, all = 0;
    int n = 0;
    for (const auto &[id, s] : snap->status)
        if (s.state == workshop::State::Downloading) if (const auto *i = snap->find(id)) { ++n; all += double(i->size()); done += double(i->size()) * s.progress; }
    chip_.go(n ? 1.0f : 0.0f, now_, 0.18f);
    const float a = chip_.at(now_);
    // measured against everything asked for since the last quiet moment, so a long queue visibly gets done
    chip_peak_ = n ? std::max(chip_peak_, all) : 0;
    if (n) { chip_text_n_ = n; chip_fill_ = chip_peak_ > 0 ? float(1 - (all - done) / chip_peak_) : 0; }
    if (a > 0.01f) {
        const std::string t = chip_text_n_ > 1 ? "Downloading " + std::to_string(chip_text_n_) : "Downloading";
        const float yc = at - 8 * (1 - a), w = wide(kBody, t), x0 = W_ - 96 - 130 - 14 - w;
        put(kBody, x0, yc - tall(kBody) * 0.5f, crisp::alpha(kText, a), t, {1, 6, rgb(0, int(255 * a))});
        dl_->AddRectFilled(P(W_ - 226, yc - 4), P(W_ - 96, yc + 4), crisp::alpha(rgb(0x2a313d), a), 4 * u_);
        if (chip_fill_ > 0.02f) dl_->AddRectFilled(P(W_ - 226, yc - 4), P(W_ - 226 + 130 * chip_fill_, yc + 4), crisp::alpha(kAccent, a), 4 * u_);
    }
}

void Kit::footer(const Hints &hints) {
    float x = 96;
    for (const auto &[key, label] : hints) {
        x += glyph(key, x, 1006) + 11;
        if (!label.empty()) x += put(kBody, x, 1006 - tall(kBody) * 0.5f, kText, label, {1, 6, rgb(0)}) + (narrow() ? 26 : 44);
    }
}

void Kit::draw_toast() {
    const float t = now_ - toast_t_, a = t < 2.6f ? crisp::ease(t / 0.18f) : 1 - std::clamp((t - 2.6f) / 0.18f, 0.0f, 1.0f);
    if (toast_.empty() || a <= 0) return;
    const float w = wide(kStrong, toast_) + 48 + 6, h = tall(kStrong) + 32, x = W_ - 96 - w + 24 * (1 - a), y = 1034 - h;
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    dl_->AddRectFilled(P(x, y), P(x + w, y + h), ink(rgb(0x6fd07b)), 7 * u_);
    dl_->AddRectFilled(P(x + 6, y), P(x + w, y + h), ink(rgb(0x173521)), 7 * u_, ImDrawFlags_RoundCornersRight);
    dl_->AddRect(P(x, y), P(x + w, y + h), ink(rgb(0x57b568)), 7 * u_, 0, std::max(1.0f, u_));
    put(kStrong, x + 30, y + 16, ink(kText), toast_);
}

void Kit::draw_dialog() {
    const float t = still_ ? 1 : std::clamp((now_ - dialog_t_) / 0.14f, 0.0f, 1.0f), a = dialog_open_ ? t : 1 - t;
    if (a <= 0 || dialog_.options.empty()) return;
    areas_.clear();
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), ink(rgb(0x05070a, 184)));
    const float row = 38 + 34 * text_, step = row + 12, head = 34 + tall(kDialog) + 8;
    const auto words = crisp::wrap(kBody, dialog_.text, 920 * u_, 3);
    const float words_h = tall(kBody) * float(words.size()) + (dialog_.number ? 170.0f : 0.0f);
    const int fit = std::max(3, int((960 - 40 - head - words_h - 2 - 34) / step)), n = int(dialog_.options.size()), shown = std::min(fit, n);
    const int first = std::clamp(dialog_.focus - shown / 2, 0, n - shown);
    const float h = head + words_h + 2 + step * float(shown) + 34, w = 1000, x = W_ * 0.5f - 500, y = std::min(236.0f, (960 - h) * 0.5f);
    const float s = 0.98f + 0.02f * (dialog_open_ ? crisp::ease(t) : a), cx = W_ * 0.5f, cy = y + h * 0.5f;
    const auto at = [&](float px, float py) { return ImVec2(cx + (px - cx) * s, cy + (py - cy) * s); };
    const auto Q = [&](float px, float py) { const ImVec2 v = at(px, py); return P(v.x, v.y); };
    crisp::shadow(dl_, Q(x, y + 30), Q(x + w, y + h + 30), 90 * u_, ink(rgb(0)), false);
    crisp::box(dl_, Q(x, y), Q(x + w, y + h), 12 * u_, ink(contrast_ ? rgb(0) : rgb(0x1f2631)), ink(contrast_ ? rgb(0) : rgb(0x171c24)));
    dl_->AddRect(Q(x, y), Q(x + w, y + h), ink(contrast_ ? kText : rgb(0x4a5567)), 12 * u_, 0, (contrast_ ? 2 : 1) * std::max(1.0f, u_));
    const auto say_at = [&](const Style &st, float px, float py, ImU32 col, const std::string &str) { const ImVec2 v = at(px, py); return put(st, v.x, v.y, ink(col), str); };
    say_at(kDialog, x + 40, y + 34, kText, crisp::ellipsis(kDialog, dialog_.title, 920 * u_));
    float ty = y + head;
    for (const auto &l : words) { say_at(kBody, x + 40, ty, rgb(0xd5dae2), l); ty += tall(kBody); }
    if (dialog_.number) {  // left and right change it
        const std::string value = dialog_.number();
        const bool caps = value.size() <= 5 && value.find_first_not_of("0123456789:") == std::string::npos;
        const Style &st = caps ? kNumber : kValue;
        const float half = wide(st, value) * 0.5f, vy = ty + 20 + (130 - tall(st)) * 0.5f, m = W_ * 0.5f, ay = ty + 78;
        say_at(st, m - half, vy, kText, value);
        for (const int side : {-1, 1}) {
            const ImVec2 c = Q(m + float(side) * (half + 78), ay);
            const float d = 20 * u_ * float(side);
            dl_->AddTriangleFilled(ImVec2(c.x - d * 0.8f, c.y - 24 * u_), ImVec2(c.x - d * 0.8f, c.y + 24 * u_), ImVec2(c.x + d, c.y), ink(kAccent));
            if (dialog_open_) areas_.push_back({c.x - 50 * u_, c.y - 55 * u_, c.x + 50 * u_, c.y + 55 * u_, side < 0 ? AreaLess : AreaMore, 0, 0});
        }
        ty += 170;
    }
    ty += 2;
    for (int k = first; k < first + shown; ++k) {
        const Option &o = dialog_.options[size_t(k)];
        const float oy = ty + 12;
        const ImVec2 o0 = Q(x + 40, oy), o1 = Q(x + w - 40, oy + row);
        if (k == dialog_.focus) {
            crisp::box(dl_, o0, o1, 8 * u_, ink(contrast_ ? kYellow : rgb(0x5a4022)), ink(contrast_ ? kYellow : rgb(0x46321c)));
            dl_->AddRect(ImVec2(o0.x - 3 * u_, o0.y - 3 * u_), ImVec2(o1.x + 3 * u_, o1.y + 3 * u_), ink(kAccent), 11 * u_, 0, 4 * u_);
        } else {
            dl_->AddRectFilled(o0, o1, ink(contrast_ ? rgb(0) : rgb(0x252c37)), 8 * u_);
            dl_->AddRect(o0, o1, ink(contrast_ ? kText : kEdge), 8 * u_, 0, std::max(1.0f, u_));
        }
        const float lw = say_at(kRow, x + 64, oy + (row - tall(kRow)) * 0.5f, contrast_ && k == dialog_.focus ? rgb(0) : o.danger ? kBad : kText, o.label);
        const std::string note = crisp::ellipsis(kBody, o.note, (872 - lw - 30) * u_);
        if (!o.note.empty()) say_at(kBody, x + w - 64 - wide(kBody, note), oy + (row - tall(kBody)) * 0.5f, contrast_ ? k == dialog_.focus ? rgb(0) : kText : kGrey, note);
        if (dialog_open_) areas_.push_back({o0.x, o0.y, o1.x, o1.y, AreaOption, k, 0});
        ty += step;
    }
    // more options above or below
    const auto arrow = [&](float ay, float dir) {
        const ImVec2 m = Q(x + w - 20, ay);
        dl_->AddTriangleFilled(ImVec2(m.x - 8 * u_, m.y - 5 * u_ * dir), ImVec2(m.x + 8 * u_, m.y - 5 * u_ * dir), ImVec2(m.x, m.y + 6 * u_ * dir), ink(kAccent));
    };
    if (first > 0) arrow(y + head + words_h + 2 + 12 + row * 0.5f, -1);
    if (first + shown < n) arrow(ty - row * 0.5f, 1);
}

void Kit::draw_race() {
    if (!racing_) return;
    const float t = now_ - race_t_, a = std::clamp(t / 0.3f, 0.0f, 1.0f), zoom = still_ ? 1 : 1.12f - 0.12f * crisp::ease(t / 0.9f);
    dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), crisp::alpha(kInk, a));
    if (const uint32_t tex = crisp::picture(race_pic_, int(frame_.w), int(frame_.h))) quad_picture(tex, ImVec2(0, 0), ImVec2(frame_.w, frame_.h), zoom, IM_COL32(255, 255, 255, int(255 * a)));
    const float top = 1080 - 70 - 44 - 140 - 200;
    fade(0, top, W_, 1080 - (1080 - top) * 0.2f, rgb(0, 0), rgb(0, int(238 * a)), false);
    dl_->AddRectFilled(P(0, 1080 - (1080 - top) * 0.2f), P(W_, 1080), rgb(0, int(238 * a)));
    put(kRace, 80, 1080 - 70 - 44 - 140, crisp::alpha(kText, a), crisp::ellipsis(kRace, race_title_, (W_ - 160) * u_));
    put(kRaceLine, 80, 1080 - 70 - 44, crisp::alpha(kText, a), race_line_);
}

void Kit::size(const Frame &f) {
    frame_ = f;
    W_ = std::clamp(1080 * f.w / std::max(1.0f, f.h), 1440.0f, 3840.0f);
    u_ = std::min(f.w / W_, f.h / 1080);
    ox_ = (f.w - W_ * u_) * 0.5f;
    oy_ = (f.h - 1080 * u_) * 0.5f;
    text_ = f.text;
    contrast_ = f.contrast;
    crisp::still = still_ = f.still;
    crisp::begin(u_, text_, kStyles);
}

}  // namespace page_kit
