// page_kit.cpp - see page_kit.h.
#include "page_kit.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>

#include "../../src/workshop_service.h"
#include "overlay.h"
#include "ui_art.h"

namespace page_kit {
namespace {
const std::vector<Style> kStyles{kTitle, kTitleSmall, kTab, kTabTight, kTabSmall, kShelf, kHero, kHeroLong, kName, kNameOn, kAll, kDialog, kRace, kValue, kNumber, kBody, kState, kStateOn, kLead, kRaceLine, kStrong, kButton, kRow, kKey};
const char *const kKeys[] = {"Enter", "Esc", "Space", "R", "Q", "E", "PgUp", "PgDn", "S", "Drag"};

void draw_screw(ImDrawList *dl, ImVec2 c, float r, float a) {
    if (r < 2.0f || a <= 0.01f) return;
    dl->AddCircleFilled(c, r, crisp::alpha(rgb(0x88847c), a), 16);
    dl->AddCircle(c, r, crisp::alpha(rgb(0x1b1d20), a), 16, std::max(1.0f, r * 0.25f));
    const float d = r * 0.58f;
    dl->AddLine(ImVec2(c.x - d, c.y + d), ImVec2(c.x + d, c.y - d), crisp::alpha(rgb(0x232528), a), std::max(1.0f, r * 0.28f));
}
}  // namespace

std::string upper(std::string t) { for (char &c : t) c = char(toupper((unsigned char)c)); return t; }
static double g_passed = 0;
// What the eight tip cards of the original loading screen (UIBIG.RES L-Hint1..8) tell the driver.
std::string tip(const std::string &event) {
    static constexpr const char *kFor[][2] = {
        {"Whip Around Race", "Pull the handbrake to spin around fast."},
        {"Shortcut Race", "The back half of the pack gets the shortcut, so hanging back can pay off."},
        {"Trailer Race", "Lose your trailer and you are out. Go for the other trailers."},
        {"Detention", "The bus has to wreck every car before the race is over."}};
    static constexpr const char *kCareer[] = {"Sponsors pay for big hits and wrecks.", "Some damage is permanent. Keep an eye out for a new car."};
    static constexpr const char *kAny[] = {"Smoking and stopped cars are the easiest to wreck.", "Tougher cars take more hits, and hit harder too."};
    static unsigned turn = 0;
    for (const auto &t : kFor) if (event == t[0]) return t[1];
    ++turn;
    return event == "Career" ? kCareer[turn % 2] : kAny[turn % 2];
}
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

// The box is one height at every text size, so its letters stop growing where they would leave it.
float Kit::key_zoom() const { return std::min(1.0f, 34 / tall(kKey)); }
float Kit::glyph_width(Key k) const {
    const auto room = [&](const char *t) { return std::max(38.0f, wide(kKey, t) * key_zoom() + 22); };
    if (frame_.glyphs == Glyphs::Keyboard) return kKeys[int(k)][1] ? room(kKeys[int(k)]) : 38.0f;
    return k < Key::LB ? 38.0f : k == Key::Start ? room("Start") : std::max(52.0f, room("RB"));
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
    const float z = key_zoom(), w = label.size() == 1 ? 38 : std::max(38.0f, wide(kKey, label) * z + 22);
    dl_->AddRectFilled(P(x, y), P(x + w, y + 38), crisp::alpha(rgb(0x0f1217), a), r * u_);
    dl_->AddRect(P(x + 1, y + 1), P(x + w - 1, y + 37), crisp::alpha(edge, a), (r - 1) * u_, 0, 2 * u_);
    put(kKey, x + (w - wide(kKey, label) * z) * 0.5f, yc - tall(kKey) * z * 0.5f, crisp::alpha(ink, a), label, {}, z);
    return w;
}

ui_preview::Pic car_portrait(const menu_car::Want &want) {
    if (want.garage < 0 && !want.sent.bytes)
        if (const auto pic = ui_preview::car(want.number); pic.ok()) return pic;
    struct Drawn { std::shared_ptr<const menu_model::Image> image; ui_preview::Pic pic; };
    static std::map<std::string, Drawn> kept;
    const auto image = menu_car::portrait(want);
    if (!image && want.sent.bytes) return car_portrait({want.model, want.number});  // stock paint until it is drawn
    if (!image) return {};
    // Other players' paint is never the same twice: a few pictures are used again and again.
    static std::array<Drawn, 16> lent;
    static size_t next_lent = 0;
    const auto shown = std::find_if(lent.begin(), lent.end(), [&](const Drawn &o) { return o.image == image; });
    Drawn &d = want.sent.bytes ? shown != lent.end() ? *shown : lent[next_lent++ % lent.size()] : kept[want.model + "/" + std::to_string(want.number) + "/" + std::to_string(want.garage) + "/" + std::to_string(want.seat_slot)];
    if (d.image != image) {
        d.image = image;
        // The disc's pictures have empty edges: the same here, so that all cars are one size side by side.
        const size_t w = image->w, h = image->h, mx = want.garage < 0 ? w * 8 / 100 : 0, my = want.garage < 0 ? h * 8 / 100 : 0, row = w + mx * 2;
        std::vector<uint32_t> px(row * (h + my * 2));
        for (size_t y = 0; y < h; ++y) std::memcpy(&px[(y + my) * row + mx], image->rgba.data() + y * w * 4, w * 4);
        d.pic.tex = overlay_set_texture(d.pic.tex, int(row), int(h + my * 2), std::move(px));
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
    dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), contrast_ ? IM_COL32(0, 0, 0, 255) : kInk);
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
    const ImU32 none = crisp::alpha(kInk, 0.0f);
    fade(x0 - 1, 0, W_ * 0.36f, 1080, kInk, crisp::alpha(kInk, 0.88f), true);
    fade(W_ * 0.36f, 0, W_ * 0.66f, 1080, crisp::alpha(kInk, 0.88f), none, true);
    fade(0, 1080 * 0.42f, W_, 1080 * 0.69f, none, kInk, false);
    dl_->AddRectFilled(P(0, 1080 * 0.69f), P(W_, 1080), kInk);
    fade(0, 0, W_, 1080 * 0.18f, crisp::alpha(kInk, 0.82f), none, false);
}

void Kit::metal_strip(ImVec2 a, ImVec2 b, float in, bool screws) {
    if (in <= 0.01f) return;
    if (contrast_) {
        dl_->AddRectFilled(a, b, crisp::alpha(IM_COL32(0, 0, 0, 255), in));
        dl_->AddRect(a, b, crisp::alpha(IM_COL32_WHITE, in), 0, 0, 2 * u_);
        return;
    }
    crisp::box(dl_, a, b, 2 * u_, crisp::alpha(kSteelTop, in), crisp::alpha(kSteelBot, in));
    if (const auto sp = ui_art::sprite(ui_art::Spr::Metal); sp.ok()) {
        const float bw = std::max(1.0f, b.x - a.x), bh = std::max(1.0f, b.y - a.y);
        const float sp_aspect = sp.w / std::max(1.0f, sp.h), box_aspect = bw / bh;
        float u0 = sp.u0, u1 = sp.u1, v0 = sp.v0, v1 = sp.v1;
        if (box_aspect > sp_aspect) {
            const float dv = (v1 - v0) * (1.0f - sp_aspect / box_aspect) * 0.5f;
            v0 += dv; v1 -= dv;
        } else {
            const float du = (u1 - u0) * (1.0f - box_aspect / sp_aspect) * 0.5f;
            u0 += du; u1 -= du;
        }
        dl_->AddImage(ImTextureID(sp.tex), a, b, ImVec2(u0, v0), ImVec2(u1, v1), IM_COL32(205, 200, 192, int(115 * in)));
    }
    const float h1 = std::max(1.0f, u_);
    dl_->AddLine(ImVec2(a.x + h1, a.y + h1), ImVec2(b.x - h1, a.y + h1), crisp::alpha(IM_COL32(255, 252, 245, 48), in), h1);
    dl_->AddLine(ImVec2(a.x + h1, b.y - h1), ImVec2(b.x - h1, b.y - h1), crisp::alpha(IM_COL32(0, 0, 0, 130), in), h1);
    dl_->AddRect(a, b, crisp::alpha(kSteelOutline, in), 2 * u_, 0, std::max(1.5f, 1.5f * u_));
    if (screws && (b.x - a.x) > 96 * u_ && (b.y - a.y) >= 24 * u_) {
        const float r = std::clamp((b.y - a.y) * 0.16f, 3.0f * u_, 5.0f * u_);
        const float cy = (a.y + b.y) * 0.5f, inset = std::max(11.0f * u_, r * 2.4f);
        draw_screw(dl_, ImVec2(a.x + inset, cy), r, in * 0.9f);
        draw_screw(dl_, ImVec2(b.x - inset, cy), r, in * 0.9f);
    }
}

void Kit::header_band(float x0, float y0, float x1, float y1, float in) {
    if (in <= 0.01f) return;
    const ImVec2 a = P(x0, y0), b = P(x1, y1);
    if (contrast_) {
        dl_->AddRectFilled(a, b, crisp::alpha(IM_COL32(0, 0, 0, 255), in));
        dl_->AddLine(ImVec2(a.x, b.y), b, crisp::alpha(IM_COL32_WHITE, in), 2 * u_);
        return;
    }
    crisp::box(dl_, a, b, 2 * u_, crisp::alpha(rgb(0x303338, 214), in), crisp::alpha(rgb(0x1c1f24, 228), in));
    if (const auto sp = ui_art::sprite(ui_art::Spr::Metal); sp.ok()) {
        dl_->AddImage(ImTextureID(sp.tex), a, b, ImVec2(sp.u0, sp.v0 + (sp.v1 - sp.v0) * 0.25f),
                      ImVec2(sp.u1, sp.v0 + (sp.v1 - sp.v0) * 0.75f), IM_COL32(190, 185, 178, int(52 * in)));
    }
    const float h1 = std::max(1.0f, u_);
    dl_->AddLine(ImVec2(a.x, a.y), ImVec2(b.x, a.y), crisp::alpha(rgb(0x6b6861, 180), in), std::max(1.0f, 1.5f * u_));
    dl_->AddLine(ImVec2(a.x, b.y - h1), ImVec2(b.x, b.y - h1), crisp::alpha(rgb(0x7c7870, 210), in), std::max(1.5f, 2.0f * u_));
    dl_->AddLine(ImVec2(a.x, b.y + h1), ImVec2(b.x, b.y + h1), crisp::alpha(kSteelOutline, in), std::max(1.0f, 1.5f * u_));
    if ((b.x - a.x) > 120 * u_) {
        const float r = 4.0f * u_, cy = (a.y + b.y) * 0.5f;
        draw_screw(dl_, ImVec2(a.x + 11 * u_, cy), r, in * 0.78f);
        draw_screw(dl_, ImVec2(b.x - 11 * u_, cy), r, in * 0.78f);
    }
}

void Kit::eod_frame(ImVec2 a, ImVec2 b, float in, float corner, bool corners) {
    if (in <= 0.01f) return;
    if (contrast_) {
        dl_->AddRect(a, b, crisp::alpha(IM_COL32_WHITE, in), 2 * u_, 0, 2 * u_);
        return;
    }
    const float w = b.x - a.x, h = b.y - a.y;
    const float bar = std::max(3.0f, 4.5f * u_);
    const ImU32 tint = IM_COL32(214, 210, 202, int(235 * in));
    const auto bh = ui_art::sprite(ui_art::Spr::BarH), bv = ui_art::sprite(ui_art::Spr::BarV);
    const auto ctl = ui_art::sprite(ui_art::Spr::CornerTL), ctr = ui_art::sprite(ui_art::Spr::CornerTR);
    const auto cbl = ui_art::sprite(ui_art::Spr::CornerBL), cbr = ui_art::sprite(ui_art::Spr::CornerBR);
    if (bh.ok() && bv.ok()) {
        dl_->AddImage(ImTextureID(bh.tex), ImVec2(a.x, a.y), ImVec2(b.x, a.y + bar), ImVec2(bh.u0, bh.v0), ImVec2(bh.u1, bh.v1), tint);
        dl_->AddImage(ImTextureID(bh.tex), ImVec2(a.x, b.y - bar), ImVec2(b.x, b.y), ImVec2(bh.u0, bh.v0), ImVec2(bh.u1, bh.v1), tint);
        dl_->AddImage(ImTextureID(bv.tex), ImVec2(a.x, a.y), ImVec2(a.x + bar, b.y), ImVec2(bv.u0, bv.v0), ImVec2(bv.u1, bv.v1), tint);
        dl_->AddImage(ImTextureID(bv.tex), ImVec2(b.x - bar, a.y), ImVec2(b.x, b.y), ImVec2(bv.u0, bv.v0), ImVec2(bv.u1, bv.v1), tint);
    } else {
        const float t = std::max(1.5f, 2.0f * u_);
        dl_->AddRect(a, b, crisp::alpha(rgb(0x6d6a63), in), 2 * u_, 0, t);
        dl_->AddLine(ImVec2(a.x + t, a.y + t), ImVec2(b.x - t, a.y + t), crisp::alpha(rgb(0x8a867e, 140), in), std::max(1.0f, u_));
        dl_->AddLine(ImVec2(a.x + t, b.y - t), ImVec2(b.x - t, b.y - t), crisp::alpha(rgb(0x282624, 190), in), std::max(1.0f, u_));
    }
    dl_->AddRect(ImVec2(a.x - 1, a.y - 1), ImVec2(b.x + 1, b.y + 1), crisp::alpha(kSteelOutline, in), 2 * u_, 0, std::max(1.5f, 1.5f * u_));
    if (!corners) return;
    const float cs = std::min({corner * u_, w * 0.22f, h * 0.22f});
    if (cs < 8.0f) return;
    if (ctl.ok() && ctr.ok() && cbl.ok() && cbr.ok()) {
        const float pad = 2.0f * u_;
        const ImU32 ctint = IM_COL32(222, 218, 210, int(245 * in));
        dl_->AddImage(ImTextureID(ctl.tex), ImVec2(a.x - pad, a.y - pad), ImVec2(a.x - pad + cs, a.y - pad + cs), ImVec2(ctl.u0, ctl.v0), ImVec2(ctl.u1, ctl.v1), ctint);
        dl_->AddImage(ImTextureID(ctr.tex), ImVec2(b.x + pad - cs, a.y - pad), ImVec2(b.x + pad, a.y - pad + cs), ImVec2(ctr.u0, ctr.v0), ImVec2(ctr.u1, ctr.v1), ctint);
        dl_->AddImage(ImTextureID(cbl.tex), ImVec2(a.x - pad, b.y + pad - cs), ImVec2(a.x - pad + cs, b.y + pad), ImVec2(cbl.u0, cbl.v0), ImVec2(cbl.u1, cbl.v1), ctint);
        dl_->AddImage(ImTextureID(cbr.tex), ImVec2(b.x + pad - cs, b.y + pad - cs), ImVec2(b.x + pad, b.y + pad), ImVec2(cbr.u0, cbr.v0), ImVec2(cbr.u1, cbr.v1), ctint);
    } else {
        const float arm = cs * 0.85f, thick = std::max(4.0f, 5.5f * u_);
        const ImU32 fill = crisp::alpha(rgb(0x6d6a62), in), out = crisp::alpha(kSteelOutline, in);
        const auto bracket = [&](ImVec2 p, float sx, float sy) {
            const ImVec2 h0(sx > 0 ? p.x : p.x - arm, sy > 0 ? p.y : p.y - thick);
            const ImVec2 h1(sx > 0 ? p.x + arm : p.x, sy > 0 ? p.y + thick : p.y);
            const ImVec2 v0(sx > 0 ? p.x : p.x - thick, sy > 0 ? p.y : p.y - arm);
            const ImVec2 v1(sx > 0 ? p.x + thick : p.x, sy > 0 ? p.y + arm : p.y);
            dl_->AddRectFilled(h0, h1, fill);
            dl_->AddRectFilled(v0, v1, fill);
            dl_->AddRect(h0, h1, out, 0, 0, 1.0f);
            dl_->AddRect(v0, v1, out, 0, 0, 1.0f);
            draw_screw(dl_, ImVec2(p.x + sx * (thick * 0.55f), p.y + sy * (thick * 0.55f)), std::max(2.2f, thick * 0.36f), in);
        };
        bracket(ImVec2(a.x - 1, a.y - 1), 1, 1);
        bracket(ImVec2(b.x + 1, a.y - 1), -1, 1);
        bracket(ImVec2(a.x - 1, b.y + 1), 1, -1);
        bracket(ImVec2(b.x + 1, b.y + 1), -1, -1);
    }
}

void Kit::face(ImVec2 a, ImVec2 b, float r, float f, float in) {
    const float cr = std::min(r, 4.0f * u_);
    if (contrast_) dl_->AddRectFilled(a, b, crisp::alpha(f > 0.5f ? kYellow : IM_COL32(0, 0, 0, 255), in), cr);
    else {
        crisp::box(dl_, a, b, cr, crisp::alpha(crisp::mix(kRowTop, kRowFocusTop, f), in), crisp::alpha(crisp::mix(kRowBot, kRowFocusBot, f), in));
        dl_->AddLine(ImVec2(a.x + cr, a.y + std::max(1.0f, u_)), ImVec2(b.x - cr, a.y + std::max(1.0f, u_)),
                     crisp::alpha(crisp::mix(IM_COL32(255, 255, 255, 22), crisp::alpha(kAccent, 0.25f), f), in), std::max(1.0f, u_));
    }
}
void Kit::edge(ImVec2 a, ImVec2 b, float r, float f, float in) {
    const float cr = std::min(r, 4.0f * u_);
    if (contrast_) dl_->AddRect(a, b, crisp::alpha(IM_COL32_WHITE, in), cr, 0, 2 * u_);
    else {
        dl_->AddRect(ImVec2(a.x - 1, a.y - 1), ImVec2(b.x + 1, b.y + 1), crisp::alpha(kSteelOutline, in * 0.75f), cr, 0, std::max(1.0f, u_));
        dl_->AddRect(a, b, crisp::alpha(crisp::mix(kEdge, kAccent, f), in), cr, 0, std::max(1.0f, (1.0f + 0.6f * f) * u_));
    }
}

float Kit::tabs(const std::vector<std::string> &names, int on, float x, const Style &style, float pad) {
    float all = glyph_width(Key::LB) + glyph_width(Key::RB);
    for (const auto &n : names) all += wide(style, n) + pad * 2;
    const float z = std::min(1.0f, (W_ - 40 - x) / std::max(1.0f, all)), down = tall(style) * (1 - z) * 0.5f;  // large text: they shrink together to stay on the screen
    pad *= z;
    x += glyph(Key::LB, x, 84);
    for (int i = 0; i < int(names.size()); ++i) {
        const float w = wide(style, names[size_t(i)]) * z + pad * 2;
        put(style, x + pad, 68 + down, i == on ? kAccent : contrast_ ? kText : rgb(0xbec3ca), names[size_t(i)], {}, z);
        areas_.push_back({X(x), Y(54), X(x + w), Y(114), AreaTab, i, 0});
        if (i == on) {
            if (!line_ready_) { line_x_.jump(x); line_w_.jump(w); line_ready_ = true; }
            line_x_.go(x, now_, 0.16f);
            line_w_.go(w, now_, 0.16f);
        }
        x += w;
    }
    const float lx = line_x_.at(now_), lw = line_w_.at(now_);
    crisp::shadow(dl_, P(lx, 110), P(lx + lw, 114), 10 * u_, crisp::alpha(kAccent, 0.35f));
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
    if (contrast_) { dl_->AddRect(P(x, yy), P(x + rw, yy + rh), crisp::alpha(kYellow, in), 4 * u_, 0, 6 * u_); return; }
    crisp::shadow(dl_, P(x, yy), P(x + rw, yy + rh), 14 * u_, crisp::alpha(kAccent, 0.28f * in), true, 2 * u_);
    dl_->AddRect(P(x - 1, yy - 1), P(x + rw + 1, yy + rh + 1), crisp::alpha(kSteelOutline, 0.85f * in), 5 * u_, 0, 2 * u_);
    dl_->AddRect(P(x + 2, yy + 2), P(x + rw - 2, yy + rh - 2), crisp::alpha(kAccent, in), 4 * u_, 0, 3 * u_);
}

// The primary EOD motorsport-gold plate button: the one thing this page wants pressed.
void Kit::main_button(Key key, const std::string &label, float x, float y, float a, float &w, float &h) {
    h = 36 + 34 * std::max(1.0f, text_);
    w = 22 + 34 + wide(kButton, label) + glyph_width(key) + 14;
    const float dip = now_ - press_t_ < 0.16f ? 1 - 0.035f * std::sin(std::clamp((now_ - press_t_) / 0.16f, 0.0f, 1.0f) * 3.14159f) : 1;
    const float gx = w * (1 - dip) * 0.5f, gy = h * (1 - dip) * 0.5f, r = 4 * u_;
    const ImVec2 b0 = P(x + gx, y + gy), b1 = P(x + w - gx, y + h - gy);
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    crisp::shadow(dl_, ImVec2(b0.x, b0.y + 6 * u_), ImVec2(b1.x, b1.y + 6 * u_), 20 * u_, ink(rgb(0, 140)), false);
    crisp::box(dl_, b0, b1, r, ink(kAccentHi), ink(kAccentLow));
    dl_->AddRectFilled(ImVec2(b0.x + r * 0.5f, b0.y), ImVec2(b1.x - r * 0.5f, b0.y + std::max(1.0f, u_)), ink(IM_COL32(255, 252, 235, 110)));
    dl_->AddRect(b0, b1, ink(kSteelOutline), r, 0, std::max(1.5f, 1.5f * u_));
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
    dl_->AddRectFilled(P(x, y), P(x + w, y + h), ink(kGlassDeep), 4 * u_);
    dl_->AddRectFilled(P(x, y), P(x + 6, y + h), ink(kGood), 4 * u_, ImDrawFlags_RoundCornersLeft);
    dl_->AddRect(P(x, y), P(x + w, y + h), ink(kEdge), 4 * u_, 0, std::max(1.5f, 1.5f * u_));
    put(kStrong, x + 30, y + 16, ink(kText), toast_);
}

void Kit::draw_dialog() {
    const float t = still_ ? 1 : std::clamp((now_ - dialog_t_) / 0.14f, 0.0f, 1.0f), a = dialog_open_ ? t : 1 - t;
    if (a <= 0 || dialog_.options.empty()) return;
    areas_.clear();
    const auto ink = [&](ImU32 col) { return crisp::alpha(col, a); };
    dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), ink(rgb(0x090b0e, 192)));
    const float row = 38 + 34 * text_, step = row + 12, head = 34 + tall(kDialog) + 8;
    const auto words = crisp::wrap(kBody, dialog_.text, 920 * u_, 3);
    const float words_h = tall(kBody) * float(words.size()) + (dialog_.number ? 170.0f : 0.0f);
    const int fit = std::max(3, int((960 - 40 - head - words_h - 2 - 34) / step)), n = int(dialog_.options.size()), shown = std::min(fit, n);
    const int first = std::clamp(dialog_.focus - shown / 2, 0, n - shown);
    const float h = head + words_h + 2 + step * float(shown) + 34, w = 1000, x = W_ * 0.5f - 500, y = std::min(236.0f, (960 - h) * 0.5f);
    const float s = 0.98f + 0.02f * (dialog_open_ ? crisp::ease(t) : a), cx = W_ * 0.5f, cy = y + h * 0.5f;
    const auto at = [&](float px, float py) { return ImVec2(cx + (px - cx) * s, cy + (py - cy) * s); };
    const auto Q = [&](float px, float py) { const ImVec2 v = at(px, py); return P(v.x, v.y); };
    crisp::shadow(dl_, Q(x, y + 26), Q(x + w, y + h + 26), 72 * u_, ink(rgb(0)), false);
    crisp::box(dl_, Q(x, y), Q(x + w, y + h), 4 * u_, ink(contrast_ ? rgb(0) : kGlass), ink(contrast_ ? rgb(0) : kGlassDeep));
    metal_strip(Q(x, y), Q(x + w, y + head - 2), a, true);
    eod_frame(Q(x, y), Q(x + w, y + h), a, 20.0f, true);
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
            crisp::box(dl_, o0, o1, 4 * u_, ink(contrast_ ? kYellow : kRowFocusTop), ink(contrast_ ? kYellow : kRowFocusBot));
            dl_->AddRect(ImVec2(o0.x - 2 * u_, o0.y - 2 * u_), ImVec2(o1.x + 2 * u_, o1.y + 2 * u_), ink(kAccent), 5 * u_, 0, 3 * u_);
        } else {
            crisp::box(dl_, o0, o1, 4 * u_, ink(contrast_ ? rgb(0) : kRowTop), ink(contrast_ ? rgb(0) : kRowBot));
            dl_->AddRect(o0, o1, ink(contrast_ ? kText : kEdge), 4 * u_, 0, std::max(1.0f, u_));
        }
        const float lw = say_at(kRow, x + 64, oy + (row - tall(kRow)) * 0.5f, contrast_ && k == dialog_.focus ? rgb(0) : o.danger ? kBad : k == dialog_.focus ? kAccent : kText, o.label);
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

void Kit::stamp(const Style &s, const std::string &word, float cx, float cy, float since, float a) {
    if (since <= 0) return;
    const float t = still_ ? 1 : std::min(1.0f, since / kLand), grow = 1 + 1.6f * (1 - t) * (1 - t), in = a * std::min(1.0f, t * 2.5f);
    const float w = wide(s, word), h = s.size * text_, px = s.size * 0.38f, py = s.size * 0.10f, thick = std::max(2.0f, s.size * 0.11f);
    const int from = dl_->VtxBuffer.Size;
    const ImVec2 p0 = P(cx - w * 0.5f - px, cy - h * 0.5f - py), p1 = P(cx + w * 0.5f + px, cy + h * 0.5f + py);
    dl_->AddRectFilled(p0, p1, crisp::alpha(kInk, in * 0.72f), thick * 2 * u_);
    dl_->AddRect(p0, p1, crisp::alpha(kGood, in), thick * 2 * u_, 0, thick * u_);
    put(s, cx - w * 0.5f, cy - tall(s) * 0.47f, crisp::alpha(kGood, in), word);
    const ImVec2 m = P(cx, cy);
    const float c = std::cos(-0.122f) * grow, n = std::sin(-0.122f) * grow;  // 7 degrees
    for (int i = from; i < dl_->VtxBuffer.Size; ++i) {
        ImVec2 &p = dl_->VtxBuffer[i].pos;
        const float x = p.x - m.x, y = p.y - m.y;
        p = {m.x + x * c - y * n, m.y + x * n + y * c};
    }
}
float Kit::thud(float since) const {
    const float t = since - kLand;
    return still_ || t < 0 || t > 0.32f ? 0 : -14 * (1 - t / 0.32f) * std::fabs(std::sin(t * 42));
}

namespace {
struct Start { std::string title, picture, line, tip; double at = 0, gone = -1, ran = -1; bool on = false, left = false, idle = false; int lights = 0; } start;
}
void start_cover(const std::string &title, const std::string &picture, const std::string &line, const std::string &event, int lights) {
    start = {title, picture, line, tip(event), seconds(), -1, -1, true};
    start.lights = lights;
}
void Kit::lamps(int red, bool green, float a, float y) {
    for (int k = 0; k < 3; ++k) {
        const ImVec2 c = P(W_ * 0.5f + float(k - 1) * 170, y);
        const bool on = green || k < red;
        const ImU32 lamp = !on ? rgb(0x1b0d0d) : green ? rgb(0x54e06b) : rgb(0xff3b2f);
        const float r = 62 * u_;
        if (on && !contrast_) crisp::shadow(dl_, ImVec2(c.x - r * 0.6f, c.y - r * 0.6f), ImVec2(c.x + r * 0.6f, c.y + r * 0.6f), 90 * u_, crisp::alpha(lamp, a * 0.7f), false);
        dl_->AddCircleFilled(c, r + 7 * u_, crisp::alpha(rgb(0x2b313b), a), 64);
        dl_->AddCircleFilled(c, r, crisp::alpha(lamp, a), 64);
    }
}
void Kit::start_race(const std::string &title, const std::string &picture, const std::string &line, const std::string &event, bool cover) {
    racing_ = true;
    race_t_ = now_;
    race_title_ = upper(title);  // the big font holds capitals only
    race_pic_ = picture; race_line_ = line; race_tip_ = tip(event);
    start = {race_title_, picture, line, race_tip_, seconds(), -1, -1, cover};
}
bool cover_up(bool menu, bool live) {
    if (!start.on) return false;
    const double now = seconds();
    if (menu) { if (start.left || now - start.at > 8) start.on = false; return false; }  // it came back: the start failed
    start.left = true;
    if (!live) start.idle = true;  // the race before this one has been let go
    if (!live || !(start.idle || now - start.at > 4)) start.ran = -1;
    else if (start.ran < 0) start.ran = now;
    if (start.ran >= 0 && start.gone < 0 && now - start.ran > 0.25) start.gone = now;  // the old loading words go a moment after the race is there
    if ((start.gone >= 0 && now - start.gone > 0.3) || now - start.at > 20) start.on = false;
    return start.on;
}
void draw_cover(ImDrawList *dl, const frontend::Page::Frame &f) {
    static struct Cover : Kit {
        void draw(ImDrawList *dl, const Frame &f) {
            tick();
            dl_ = dl;
            size(f);
            racing_ = true;
            race_t_ = now_ - float(seconds() - start.at) - (start.lights ? 0.3f : 0);  // no page showed it before: there at once
            race_title_ = start.title; race_pic_ = start.picture; race_line_ = start.line; race_tip_ = start.tip;
            const float out = start.gone < 0 ? 1 : 1 - std::min(1.0f, float(seconds() - start.gone) / 0.3f);
            draw_race(out);
            if (!start.lights) return;
            const float t = float(seconds() - start.at) + (start.lights == 2 ? 0.42f : 0), a = out * std::clamp((1.8f - t) / 0.3f, 0.0f, 1.0f);
            if (a > 0) lamps(std::min(3, 1 + int(t / 0.14f)), t >= 0.42f, a);  // quick: a track is there in under a second
        }
    } cover;
    cover.draw(dl, f);
}

void Kit::draw_race(float out) {
    if (!racing_) return;
    const float t = now_ - race_t_, a = out * std::clamp(t / 0.3f, 0.0f, 1.0f), zoom = still_ ? 1 : 1.12f - 0.12f * crisp::ease(t / 0.9f);
    dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), crisp::alpha(kInk, a));
    if (const uint32_t tex = crisp::picture(race_pic_, int(frame_.w), int(frame_.h))) quad_picture(tex, ImVec2(0, 0), ImVec2(frame_.w, frame_.h), zoom, IM_COL32(255, 255, 255, int(255 * a)));
    const float top = 1080 - 70 - 44 - 140 - 200;
    fade(0, top, W_, 1080 - (1080 - top) * 0.2f, rgb(0, 0), rgb(0, int(238 * a)), false);
    dl_->AddRectFilled(P(0, 1080 - (1080 - top) * 0.2f), P(W_, 1080), rgb(0, int(238 * a)));
    put(kRace, 80, 1080 - 70 - 44 - 140, crisp::alpha(kText, a), crisp::ellipsis(kRace, race_title_, (W_ - 160) * u_));
    put(kRaceLine, 80, 1080 - 70 - 44, crisp::alpha(kText, a), race_line_);
    if (t > 1.2f) put(kRaceLine, W_ - 80 - wide(kRaceLine, "Loading"), 1080 - 70 - 44, crisp::alpha(kAccent, a * std::min(1.0f, (t - 1.2f) * 3) * (still_ ? 1 : 0.7f + 0.3f * std::sin(now_ * 4))), "Loading");
    if (race_tip_.empty()) return;
    fade(0, 0, W_, 260, rgb(0, int(210 * a)), rgb(0, 0), false);
    const float x = 80 + put(kAll, 80, 66, crisp::alpha(kAccent, a), "TIP") + 22;
    float y = 70;
    for (const auto &l : crisp::wrap(kRaceLine, race_tip_, (W_ - 80 - x) * u_, 2)) { put(kRaceLine, x, y, crisp::alpha(kText, a), l); y += tall(kRaceLine); }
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
