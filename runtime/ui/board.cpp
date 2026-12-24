// board.cpp - see board.h.
#include "board.h"

#include <algorithm>
#include <cmath>

#include "overlay.h"
#include "ui_preview.h"

namespace board {
namespace {
enum { AreaHint = AreaRow + 1, AreaBar, AreaGoto };
const Style kMenuHead{Face::Condensed, 96, 88, 0.3f};
const crisp::Shadow kSoft{1, 8, rgb(0, 255)};
}  // namespace

// ---- where everything is ---------------------------------------------------------------------------
void Board::lay(const Screen &s) {
    slots_.clear();
    heads_.clear();
    const float t = text_, room = W_ - 192;
    bottom_ = kFoot;
    side_y_ = 0;
    using K = Screen::Kind;
    if (s.kind == K::Lines) {
        const int n = int(s.columns.size());
        const float gap = 48, w = (room - gap * float(n - 1)) / float(std::max(1, n)), h = 20 + 42 * t;
        top_ = 132 + tall(kDialog) + 4 + tall(kLead) * (t > 1.3f ? 2 : 1) + 18;
        tall_ = 0;
        for (int c = 0; c < n; ++c) {
            float y = 0;
            const float x = 96 + float(c) * (w + gap);
            for (const auto &g : s.columns[size_t(c)]) {
                if (!g.title.empty()) { if (y > 0) y += 10; heads_.push_back({&g, x, y, int(heads_.size())}); y += tall(kStrong) + 6; }
                for (const auto &it : g.items) { slots_.push_back({&it, x, y, w, h, c, int(heads_.size()) - 1}); y += h + 8; }
            }
            if (c == n - 1) side_y_ = y;
            tall_ = std::max(tall_, y);
        }
        return;
    }
    if (s.columns.empty()) return;
    if (s.kind == K::Menu) {
        const float w = narrow() ? 600 : 720, h = 20 + 42 * t;
        float y = 0;
        for (const auto &g : s.columns[0]) {
            if (!g.title.empty()) { y += 6; heads_.push_back({&g, 96, y, int(heads_.size())}); y += tall(kStrong) + 6; }
            for (const auto &it : g.items) { slots_.push_back({&it, 96, y, w, h, int(slots_.size()), int(heads_.size()) - 1}); y += h + 8; }
        }
        tall_ = y;
        top_ = 156 + (s.kicker.empty() ? 0 : tall(kStrong)) + 10 + tall(s.head.size() > 13 ? kHeroLong : kMenuHead) + 10;
        if (!s.text.empty()) top_ += tall(kLead) * float(crisp::wrap(kLead, s.text, w * u_, t > 1.3f ? 2 : 4).size()) + 14;
        return;
    }
    if (s.kind == K::Keys) {
        top_ = 156 + tall(kHeroLong) + 8 + tall(kLead) + 24 + 110 + 26;
        const float h = 74 + 6 * t, gap = 12;
        float y = 0;
        int row = 0;
        for (const auto &g : s.columns[0]) {
            float cell = (narrow() ? 86.0f : 104.0f), x = 96, need = 0;
            for (const auto &it : g.items) need += (it.name.size() > 1 ? wide(kAll, it.name) + 60 : cell) + gap;
            const float k = std::min(1.0f, room / std::max(1.0f, need));
            for (const auto &it : g.items) {
                const float w = (it.name.size() > 1 ? wide(kAll, it.name) + 60 : cell) * k;
                slots_.push_back({&it, x, y, w, h, row, -1});
                x += w + gap * k;
            }
            ++row;
            y += h + gap;
        }
        tall_ = y;
        return;
    }
    // Tiles: setting tiles by twelfths, picture tiles by columns; both start a new row when one is full.
    const int cols = std::clamp(int((W_ - 168) / (344 * (1 + (t - 1) * 0.6f))), 2, 8);
    const float gap = 24, pw = (room - gap * float(cols - 1)) / float(cols), ph = 183 - 50 * (t - 1) + 23 + 68 * t;
    const float sg = 20, twelfth = (room - sg * 11) / 12, sh = 46 + tall(kBody) + tall(kValue) * 0.9f + tall(kState);
    const int least = t > 1.45f ? 4 : t > 1.15f || W_ < 1700 ? 3 : 1;
    float y = 0;
    int row = 0;
    bool settings = false;
    for (const auto &g : s.columns[0]) {
        if (g.items.empty()) continue;
        if (!g.title.empty()) { if (y > 0) y += 4; heads_.push_back({&g, 96, y, int(heads_.size())}); y += tall(kShelf); }
        const bool small = g.items[0].span > 0;
        if (!row) settings = small;
        int used = 0;
        const int full = small ? 12 : cols;
        for (const auto &it : g.items) {
            const int span = small ? std::min(12, std::max(least, it.span)) : 1;
            if (used + span > full) { y += (small ? sh + 14 : ph + 26); ++row; used = 0; }
            slots_.push_back({&it, 96 + float(used) * (small ? twelfth + sg : pw + gap), y, small ? twelfth * float(span) + sg * float(span - 1) : pw, small ? sh : ph, row, int(heads_.size()) - 1});
            used += span;
        }
        // a row of settings always fills the page
        if (small && used < 12) {
            size_t first = slots_.size();
            while (first > 0 && slots_[first - 1].line == row) --first;
            const size_t n = slots_.size() - first;
            const float extra = float(12 - used) * (twelfth + sg) / float(n);
            for (size_t k = 0; k < n; ++k) { slots_[first + k].x += extra * float(k); slots_[first + k].w += extra; }
        }
        y += small ? sh + 14 : ph + 26;
        ++row;
    }
    tall_ = y;
    top_ = (s.top > 0 ? s.top : settings ? 524.0f : 548.0f) + (s.top > 0 ? 0.0f : 40 * (t - 1));
}

int Board::find(const Screen &s) {
    if (slots_.empty()) return -1;
    auto it = place_.find(s.name);
    if (it == place_.end()) it = place_.emplace(s.name, Place{s.start_on, 0}).first;
    Place &p = it->second;
    for (size_t k = 0; k < slots_.size(); ++k) if (!p.id.empty() && slots_[k].it->id == p.id) return p.at = int(k);
    p.at = std::clamp(p.at, 0, int(slots_.size()) - 1);  // it is gone: the one that took its place
    p.id = slots_[size_t(p.at)].it->id;
    return p.at;
}

const Item *Board::chosen(const Screen &s) {
    lay(s);
    const int at = find(s);
    return at < 0 ? nullptr : slots_[size_t(at)].it;
}

void Board::take(const Screen &s, int to) { place_[s.name] = {slots_[size_t(to)].it->id, to}; }

// ---- input -----------------------------------------------------------------------------------------
void Board::act(const Item &item, int turn) {
    const Item it = item;  // pressing it may take the page away
    if (!it.why.empty()) { sound_ = Sound::Error; say(it.why); return; }
    if (turn) {
        if (!it.step) return;
        turn_ = turn;
        sound_ = Sound::Move;
        it.step(turn);
        return;
    }
    press_t_ = now_;
    if (it.press) { sound_ = Sound::Select; it.press(); }
    else if (it.step) { turn_ = 1; sound_ = Sound::Move; it.step(1); }
    else { sound_ = Sound::Error; bump(1, 0); }
}

bool Board::key(const Screen &s, Key k) {
    const auto it = s.on.find(k);
    if (it == s.on.end()) return false;
    const auto run = it->second;
    sound_ = Sound::Select;
    run();
    return true;
}

void Board::move(const Screen &s, int dx, int dy, bool wheel) {
    const int n = int(slots_.size()), at = find(s);
    if (at < 0) return;
    const Slot here = slots_[size_t(at)];
    const bool lines = s.kind == Screen::Kind::Lines, list = lines || s.kind == Screen::Kind::Menu;
    int to = -1;
    if (list && dy) {
        for (int k = 1; k <= n && to < 0; ++k) {
            const int j = ((at + dy * k) % n + n) % n;
            if (wheel && (dy > 0 ? j < at : j > at)) break;  // the wheel stops at the end
            if (!lines || slots_[size_t(j)].line == here.line) to = j;
        }
        if (to == at) to = -1;
    } else if (!list && dx) {
        int j = at + dx;
        const bool same = j >= 0 && j < n && slots_[size_t(j)].line == here.line;
        if (!same && s.kind == Screen::Kind::Keys) {  // letters run round
            j = at;
            while (j - dx >= 0 && j - dx < n && slots_[size_t(j - dx)].line == here.line) j -= dx;
            to = j;
        } else if (same) to = j;
    } else {  // to the nearest in the next row or column
        const int step = lines ? dx : dy, want = here.line + step;
        float best = 1e9f;
        for (int k = 0; k < n && step; ++k) {
            const Slot &o = slots_[size_t(k)];
            if (o.line != want) continue;
            const float p = lines ? here.y : here.x + std::min(here.w, 60.0f) * 0.5f, a = lines ? o.y : o.x, b = a + (lines ? 0 : o.w);
            const float d = p < a ? a - p : p > b ? p - b : 0;
            if (d < best) best = d, to = k;
        }
    }
    if (to < 0) { if (!wheel) bump(dx, dy); return; }
    if (to == at) return;
    take(s, to);
    sound_ = Sound::Move;
}

void Board::input(const Screen &s, const Input &in) {
    lay(s);
    turn_car(in);
    if (dialog_open_) { dialog_input(in); return; }
    const int at = find(s);
    if (!in.mouse_down) dragging_.clear();
    if (!dragging_.empty()) {
        for (const auto &sl : slots_) if (sl.it->id == dragging_ && sl.it->slide)
            for (const Area &a : areas_) if (a.kind == AreaBar && a.a < int(slots_.size()) && slots_[size_t(a.a)].it == sl.it) { const auto slide = sl.it->slide; slide(std::clamp((in.mx - a.x0) / (a.x1 - a.x0), 0.0f, 1.0f)); return; }
    }
    if (const Area *a = hit(in, AreaTab); a && in.click) { if (a->a != s.tab && s.on_tab) { sound_ = Sound::Tab; from_ = a->a > s.tab ? 1.0f : -1.0f; s.on_tab(a->a, a->a > s.tab ? 1 : -1); } return; }
    if ((in.prev_tab || in.next_tab) && s.on_tab) { const int d = in.next_tab ? 1 : -1; sound_ = Sound::Tab; from_ = float(d); s.on_tab(s.tab + d, d); return; }
    if ((in.prev_tab && key(s, Key::LB)) || (in.next_tab && key(s, Key::RB))) return;
    bool accept = in.accept;
    int turn = in.section;
    if (const Area *a = hit(in, AreaRow); a && a->a < int(slots_.size())) {
        const bool rests = s.kind != Screen::Kind::Tiles || (a->y1 - a->y0) / u_ > slots_[size_t(a->a)].h - 1;  // a half-shown tile would scroll away
        if (a->a != at && (in.click || (in.mouse_moved && rests))) { take(s, a->a); sound_ = Sound::Move; }
        if (in.click) {
            if (hit(in, AreaLess)) turn = -1;
            else if (hit(in, AreaMore)) turn = 1;
            else if (const Area *b = hit(in, AreaBar); b && slots_[size_t(b->a)].it->slide && slots_[size_t(b->a)].it->why.empty()) {
                dragging_ = slots_[size_t(b->a)].it->id;
                const auto slide = slots_[size_t(b->a)].it->slide;
                slide(std::clamp((in.mx - b->x0) / (b->x1 - b->x0), 0.0f, 1.0f));
                return;
            } else accept = true;
        }
    }
    Input more = in;
    if (in.click) if (const Area *h = hit(in, AreaHint)) {
        const Key k = Key(h->a);
        if (k == Key::A) accept = true;
        if (k == Key::B) more.back = true;
        if (k == Key::X) more.details = true;
        if (k == Key::Y) more.reset = true;
        if (k == Key::Start) more.close = true;
        if (k == Key::LT) turn = -1;
        if (k == Key::RT) turn = 1;
    }
    if (in.key == 'S' && s.on.count(Key::Start)) more.close = true;  // the S shown beside Start on a keyboard
    const int now = find(s);
    const Item *it = now < 0 ? nullptr : slots_[size_t(now)].it;
    if (more.back) { sound_ = Sound::Back; from_ = -1; if (s.back) { const auto back = s.back; back(); } return; }
    if (more.close) { if (!key(s, Key::Start) && s.back) { sound_ = Sound::Back; from_ = -1; const auto back = s.back; back(); } return; }
    if (more.details && key(s, Key::X)) return;
    if (more.reset && key(s, Key::Y)) return;
    if (accept) { if (s.on.count(Key::A)) key(s, Key::A); else if (it) act(*it, 0); return; }
    if (turn) {
        if (it && it->step) act(*it, turn);
        else if (!key(s, turn < 0 ? Key::LT : Key::RT) && it && s.kind != Screen::Kind::Tiles) bump(turn, 0);
        return;
    }
    // One column: left and right have nothing else to do, so they change the value too.
    if (in.dx && it && it->step && (s.kind == Screen::Kind::Menu || (s.kind == Screen::Kind::Lines && s.columns.size() < 2))) { act(*it, in.dx); return; }
    if (in.page && s.kind != Screen::Kind::Keys) { for (int k = 0; k < 6; ++k) move(s, 0, in.page, true); return; }
    if (in.dx || in.dy) move(s, in.dx, in.dx ? 0 : in.dy, false);
    else if (in.wheel != 0) move(s, 0, in.wheel > 0 ? -1 : 1, true);
}

// ---- drawing ---------------------------------------------------------------------------------------
float Board::glide(const std::string &id, float to, float seconds) {
    auto it = glides_.find(id);
    if (it == glides_.end()) { it = glides_.emplace(id, crisp::Glide{}).first; it->second.jump(to); }
    it->second.go(to, now_, seconds);
    return it->second.at(now_);
}
float Board::turned(const std::string &id, const std::string &value) {
    auto &v = values_[id];
    if (v.first != value) v = {value, v.first.empty() ? -1e6f : now_};
    return crisp::ease(std::clamp((now_ - v.second) / 0.18f, 0.0f, 1.0f));
}

float Board::fit(const Style &s, float x, float yc, float room, ImU32 col, const std::string &t, float align, const crisp::Shadow &sh) {
    float w = wide(s, t), z = 1;
    std::string cut = t;
    if (w > room) {
        const float real = s.size * (s.size >= 60 ? 1.0f : text_);
        z = std::clamp(room / w, std::min(1.0f, 26 / real), 1.0f);
        if (w * z > room + 0.5f) cut = crisp::ellipsis(s, t, room / z * u_);
        w = wide(s, cut) * z;
    }
    put(s, x - w * align, yc - tall(s) * z * 0.5f, col, cut, sh, z);
    return w;
}

void Board::plate(ImVec2 a, ImVec2 b, float r, float f, float in) {
    if (contrast_) {
        dl_->AddRectFilled(a, b, crisp::alpha(f > 0.5f ? kYellow : IM_COL32(0, 0, 0, 255), in), r);
        dl_->AddRect(a, b, crisp::alpha(IM_COL32_WHITE, in), r, 0, 2 * u_);
        return;
    }
    crisp::box(dl_, a, b, r, crisp::alpha(crisp::mix(rgb(0x252c37, 240), rgb(0x5a4022), f), in), crisp::alpha(crisp::mix(rgb(0x1d232d, 240), rgb(0x46321c), f), in));
    dl_->AddRect(a, b, crisp::alpha(crisp::mix(kEdge, rgb(0x6b5130), f), in), r, 0, std::max(1.0f, u_));
}

void Board::panel(const Box &b, const std::string &title, const std::string &note) {
    const ImVec2 p0 = P(b.x, b.y), p1 = P(b.x + b.w, b.y + b.h);
    dl_->AddRectFilled(p0, p1, contrast_ ? IM_COL32(0, 0, 0, 255) : rgb(0x141920, 236), 10 * u_);
    dl_->AddRect(p0, p1, contrast_ ? IM_COL32_WHITE : kEdge, 10 * u_, 0, (contrast_ ? 2.0f : 1.0f) * std::max(1.0f, u_));
    if (title.empty()) return;
    const float yc = b.y + 18 + tall(kAll) * 0.5f, nw = note.empty() ? 0 : std::min(b.w * 0.5f, wide(kBody, note));
    fit(kAll, b.x + 24, yc, b.w - 72 - nw, kText, title);
    if (!note.empty()) fit(kBody, b.x + b.w - 24, yc, nw + 1, kGrey, note, 1);
}

void Board::draw_words(const Screen &s, const Item *it) {
    using K = Screen::Kind;
    if (s.kind == K::Lines) {
        Words w;
        if (s.hero) w = s.hero(it);
        else if (it) { w.title = it->name + (it->quiet || (it->value.empty() && !it->toggle) ? "" : ": " + (it->toggle ? std::string(it->on ? "On" : "Off") : it->value)); w.text = it->why.empty() ? it->help : it->why; }
        fit(kDialog, 96, 132 + tall(kDialog) * 0.5f, W_ - 192, kText, upper(w.title), 0, kSoft);
        float y = 132 + tall(kDialog) + 4;
        for (const auto &l : crisp::wrap(kLead, w.text, (W_ - 192) * u_, text_ > 1.3f ? 2 : 1)) { put(kLead, 96, y, it && !it->why.empty() ? kAccent : rgb(0xd5dae2), l, kSoft); y += tall(kLead); }
        return;
    }
    if (s.kind == K::Menu || s.kind == K::Keys) {
        const float w = s.kind == K::Keys ? W_ - 192 : narrow() ? 600.0f : 720.0f, in = crisp::ease(since_page() / 0.2f), x = 96 + 20 * from_ * (1 - in);
        const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
        float y = 156;
        if (!s.kicker.empty()) { fit(kStrong, x, y + tall(kStrong) * 0.5f, w, col(kAccent), s.kicker, 0, kSoft); y += tall(kStrong); }
        const Style &big = s.kind == K::Keys || s.head.size() > 13 ? kHeroLong : kMenuHead;
        if (s.kind == K::Menu) y += 10;
        fit(big, x, y + tall(big) * 0.5f, w, col(kText), upper(s.head), 0, {2, 14, rgb(0, int(204 * in))});
        y += tall(big) + (s.kind == K::Keys ? 8 : 10);
        for (const auto &l : crisp::wrap(kLead, s.text, w * u_, s.kind == K::Keys ? 1 : text_ > 1.3f ? 2 : 4)) { put(kLead, x, y, col(rgb(0xd5dae2)), l, kSoft); y += tall(kLead); }
        if (s.kind != K::Keys) return;
        y += 24;
        const bool blink = std::fmod(now_, 1.0f) < 0.5f || still_;
        if (s.boxes) for (int k = 0; k < s.boxes; ++k) {
            const float bx = 96 + float(k) * 106;
            const bool here = k == int(s.typed.size());
            dl_->AddRectFilled(P(bx, y), P(bx + 90, y + 110), rgb(0x141920), 10 * u_);
            dl_->AddRect(P(bx, y), P(bx + 90, y + 110), here ? kAccent : contrast_ ? IM_COL32_WHITE : kEdge, 10 * u_, 0, 3 * u_);
            if (k < int(s.typed.size())) fit(kHeroLong, bx + 45, y + 58, 90, kText, std::string(1, s.typed[size_t(k)]), 0.5f);
            else if (here && blink) dl_->AddRectFilled(P(bx + 43, y + 30), P(bx + 47, y + 82), kAccent);
        } else {
            const float bw = std::min(1140.0f, W_ - 192);
            dl_->AddRectFilled(P(96, y + 10), P(96 + bw, y + 100), rgb(0x141920), 10 * u_);
            dl_->AddRect(P(96, y + 10), P(96 + bw, y + 100), kAccent, 10 * u_, 0, 3 * u_);
            std::string t = s.typed;  // the end always shows
            while (t.size() > 1 && wide(kRaceLine, t) > bw - 60) t.erase(t.begin());
            const float tw = t.empty() ? 0 : put(kRaceLine, 120, y + 55 - tall(kRaceLine) * 0.5f, kText, t);
            if (blink) dl_->AddRectFilled(P(122 + tw, y + 32), P(126 + tw, y + 78), kAccent);
        }
        return;
    }
    // Tiles and Words: the page's large words, which leave for 80 ms so running along a row never flickers.
    next_ = s.hero ? s.hero(it) : Words{};
    const std::string key = s.name + "/" + (it ? it->id : "");
    if (key != words_key_) { words_t_ = words_key_.compare(0, s.name.size() + 1, s.name + "/") ? now_ - 1 : now_; words_key_ = key; }
    const float since = now_ - words_t_;
    if (since >= 0.08f || still_) shown_ = next_;
    const Words &w = shown_;
    const float a = still_ ? 1 : since < 0.08f ? 1 - since / 0.08f : std::min(1.0f, (since - 0.08f) / 0.16f);
    const float x = 96 + 14 * (since < 0.08f ? 1 - a : 1 - crisp::ease((since - 0.08f) / 0.2f)), room = (s.kind == K::Words ? W_ * 0.7f : W_ * 0.62f) - 96;
    const auto col = [&](ImU32 c) { return crisp::alpha(c, a); };
    const crisp::Shadow soft{1, 8, rgb(0, int(255 * a))};
    const float end = s.kind == K::Words ? 960.0f : top_ - 12;
    float y = s.kind == K::Words ? 340.0f : 150.0f;
    const Style &big = w.title.size() > 17 ? kHeroLong : kHero;
    const float button = w.button.empty() ? 0 : 36 + 34 * std::max(1.0f, text_) + 14;
    // What does not fit goes in this order: the last line, the words above, then the sentence gets shorter.
    float left = end - y - tall(big) - button - 8;
    const bool meta = !w.meta.empty() && left >= tall(kStrong) + tall(kLead) + tall(kBody) + 16;
    if (meta) left -= tall(kBody) + 6;
    const bool kicker = !w.kicker.empty() && left >= tall(kStrong) + tall(kLead) + 14;
    if (kicker) { left -= tall(kStrong) + 10; fit(kStrong, x, y + tall(kStrong) * 0.5f, room, col(kAccent), w.kicker, 0, soft); y += tall(kStrong) + 10; }
    fit(big, x, y + tall(big) * 0.5f, room, col(kText), upper(w.title), 0, {2, 14, rgb(0, int(204 * a))});
    y += tall(big) + 8;
    const int most = std::clamp(int(left / tall(kLead)), 0, 4);
    if (most) for (const auto &l : crisp::wrap(kLead, w.text, std::min(room, 760 * text_) * u_, most)) { put(kLead, x, y, col(kText), l, soft); y += tall(kLead); }
    if (meta) { y += 6; fit(kBody, x, y + tall(kBody) * 0.5f, room, col(contrast_ ? kText : kGrey), w.meta, 0, soft); y += tall(kBody); }
    if (w.button.empty()) return;
    y += 14;
    float bw, bh;
    main_button(w.key, w.button, x, y, a, bw, bh);
    areas_.back().kind = AreaHint;
    areas_.back().a = int(w.key);
    float ox = x + bw + 26;
    for (const auto &[k, label] : w.also) {
        const float gw = glyph(k, ox, y + bh * 0.5f, a), end_x = ox + gw + 10 + put(kBody, ox + gw + 10, y + (bh - tall(kBody)) * 0.5f, col(rgb(0xdfe4eb)), label, soft);
        areas_.push_back({X(ox), Y(y), X(end_x), Y(y + bh), AreaHint, int(k), 0});
        ox = end_x + 26;
    }
}

namespace {
void bar(ImDrawList *dl, ImVec2 a, ImVec2 b, float v, ImU32 back, ImU32 front) {
    const float r = (b.y - a.y) * 0.5f;
    dl->AddRectFilled(a, b, back, r);
    if (v > 0.004f) dl->AddRectFilled(a, ImVec2(a.x + std::max(r * 2, (b.x - a.x) * std::min(v, 1.0f)), b.y), front, r);
}
}  // namespace

void Board::draw_tile(const Slot &sl, float y, float f, float in) {
    const Item &it = *sl.it;
    const float s = 1 + 0.03f * f, cx = sl.x + sl.w * 0.5f, cy = y + sl.h * 0.5f, words = 23 + 68 * text_, ph = sl.h - words, r = 8 * u_ * s;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
    const ImVec2 t0(sx(sl.x), sy(y)), t1(sx(sl.x + sl.w), sy(y + sl.h)), p1(t1.x, sy(y + ph));
    plate(t0, t1, r, f, in);
    const int v = it.lock.empty() ? int(219 + 36 * f) : 74;
    const ImU32 tint = col(IM_COL32(v, v, v, 255));
    bool art = false;
    if (it.car) {
        crisp::box(dl_, t0, p1, r, col(rgb(0x2c3441)), col(rgb(0x1d232d)), ImDrawFlags_RoundCornersTop);
        if (const auto pic = car_portrait({it.model, it.car, 0, it.garage}); pic.ok()) {
            const float want = (p1.x - t0.x) / (p1.y - t0.y), have = pic.aspect, fu = have > want ? want / have : 1, fv = have > want ? 1 : have / want, du = pic.u1 - pic.u0, dv = pic.v1 - pic.v0;
            dl_->AddImageRounded(ImTextureID(pic.tex), t0, p1, ImVec2(pic.u0 + du * (1 - fu) * 0.5f, pic.v0 + dv * (1 - fv) * 0.5f), ImVec2(pic.u1 - du * (1 - fu) * 0.5f, pic.v1 - dv * (1 - fv) * 0.5f), tint, r, ImDrawFlags_RoundCornersTop);
            art = true;
        }
    } else if (!it.picture.empty()) {
        if (const uint32_t tex = crisp::picture(it.picture, int(sl.w * u_ * 1.03f + 0.5f), int(ph * u_ * 1.03f + 0.5f))) quad_picture(tex, t0, p1, 1, tint, r, ImDrawFlags_RoundCornersTop);
        else crisp::box(dl_, t0, p1, r, col(rgb(0x2c3441)), col(rgb(0x1d232d)), ImDrawFlags_RoundCornersTop);
        art = true;
    } else crisp::box(dl_, t0, p1, r, col(rgb(0x1a2028)), col(rgb(0x141920)), ImDrawFlags_RoundCornersTop);
    const std::string mid = !it.lock.empty() ? it.lock : art ? "" : it.value;
    if (!mid.empty()) {
        const Style &st = wide(kValue, mid) <= sl.w - 32 ? kValue : kAll;
        const auto lines = crisp::wrap(it.lock.empty() ? st : kAll, mid, (sl.w - 32) * u_, 2);
        const Style &use = it.lock.empty() ? st : kAll;
        float ly = y + ph * 0.5f - tall(use) * float(lines.size()) * 0.5f;
        for (const auto &l : lines) { fit(use, cx, ly + tall(use) * 0.5f, sl.w - 24, col(it.lock.empty() ? kText : rgb(0xc6ccd6)), l, 0.5f); ly += tall(use); }
    }
    const bool lift = it.bar >= 0;
    const float tx = in_units(sx(sl.x + 14) - ox_), ty = in_units(sy(y + ph + (lift ? 4 : 11)) - oy_);
    fit(kName, tx, ty + tall(kName) * 0.5f, sl.w - 28, col(it.lock.empty() ? ink(f, kText) : contrast_ ? ink(f, kText) : rgb(0x9aa3af)), it.name);
    if (wide(kState, it.note) * 26 / (26 * text_) <= sl.w - 28) fit(kState, tx, ty + tall(kName) + tall(kState) * 0.5f, sl.w - 28, col(ink(f, rgb(0xbcc4cf))), it.note);  // a note that would be cut is left out
    if (lift) bar(dl_, ImVec2(sx(sl.x + 14), sy(y + sl.h - 14)), ImVec2(sx(sl.x + sl.w - 14), sy(y + sl.h - 7)), it.bar, col(rgb(0x2f3744)), col(crisp::mix(rgb(0xaeb6c2), kAccent, f)));
    if (it.ticked) {
        const ImVec2 m(sx(sl.x + sl.w - 35), sy(y + 35));
        dl_->AddCircleFilled(m, 23 * u_, col(rgb(0x173521)), 40);
        dl_->AddCircle(m, 22 * u_, col(rgb(0x6fd07b)), 40, 2 * u_);
        const ImVec2 k[3] = {{m.x - 9 * u_, m.y + 0.5f * u_}, {m.x - 2.5f * u_, m.y + 7 * u_}, {m.x + 10 * u_, m.y - 7 * u_}};
        dl_->AddPolyline(k, 3, col(kGood), 0, 4 * u_);
    }
}

// What it is on top, what it is set to in large type, a word about it below.
void Board::draw_setting(const Slot &sl, float y, float f, float in) {
    const Item &it = *sl.it;
    const float s = 1 + 0.02f * f, cx = sl.x + sl.w * 0.5f, cy = y + sl.h * 0.5f, r = 8 * u_ * s, pad = 18;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
    const ImVec2 t0(sx(sl.x), sy(y)), t1(sx(sl.x + sl.w), sy(y + sl.h));
    plate(t0, t1, r, f, in);
    if (!contrast_ && it.car) {
        if (const auto pic = car_portrait({it.model, it.car, 0, it.garage}); pic.ok()) {
            const ImVec2 q0(std::max(t0.x, t1.x - (t1.y - t0.y) * 1.72f), t0.y);
            const float want = (t1.x - q0.x) / (t1.y - q0.y), have = pic.aspect, fu = have > want ? want / have : 1, fv = have > want ? 1 : have / want, du = pic.u1 - pic.u0, dv = pic.v1 - pic.v0;
            dl_->AddImageRounded(ImTextureID(pic.tex), q0, t1, ImVec2(pic.u0 + du * (1 - fu) * 0.5f, pic.v0 + dv * (1 - fv) * 0.5f), ImVec2(pic.u1 - du * (1 - fu) * 0.5f, pic.v1 - dv * (1 - fv) * 0.5f), col(rgb(0xdddddd)), r);
        }
    } else if (!contrast_ && !it.picture.empty()) {
        if (const uint32_t tex = crisp::picture(it.picture, int(sl.w * u_ * 1.02f + 0.5f), int(sl.h * u_ * 1.02f + 0.5f))) {
            quad_picture(tex, t0, t1, 1, col(rgb(0xffffff, int(115 + 50 * f))), r, ImDrawFlags_RoundCornersAll);
            const ImU32 deep = crisp::mix(rgb(0x0b0d11, 215), rgb(0x2a1c0c, 225), f);
            crisp::box(dl_, ImVec2(t0.x, sy(y + sl.h * 0.3f)), t1, r, col(crisp::alpha(deep, 0)), col(deep), ImDrawFlags_RoundCornersBottom);
        }
    }
    const crisp::Shadow soft = contrast_ ? crisp::Shadow{} : crisp::Shadow{1, 6, rgb(0, int(200 * in))};
    const bool arrows = it.step && !it.toggle && (text_ < 1.15f && W_ >= 1700 ? true : f > 0.5f);
    const float lx = in_units(sx(sl.x + pad) - ox_), room = sl.w - pad * 2, foot = y + sl.h - (it.bar >= 0 ? 20 : 12) - tall(kState), vc = (y + 11 + tall(kBody) + foot) * 0.5f;
    fit(kBody, lx, y + 11 + tall(kBody) * 0.5f, room, col(ink(f, rgb(0xd5dae2))), it.name, 0, soft);
    const std::string value = it.toggle ? (it.on ? "On" : "Off") : it.value;
    const float go = turned(it.id, value);
    fit(wide(kValue, value) <= room - (arrows ? 96 : 0) ? kValue : kAll, lx + float(turn_) * 16 * (1 - go), vc, room - (arrows ? 96 : 0), crisp::alpha(col(ink(f, kText)), 0.25f + 0.75f * go), value, 0, soft);
    if (wide(kState, it.note) / text_ <= room) fit(kState, lx, foot + tall(kState) * 0.5f, room, col(ink(f, rgb(0xc6ccd6))), it.note, 0, soft);
    if (arrows) for (const int side : {-1, 1}) {
        const ImVec2 m(sx(sl.x + sl.w - (side < 0 ? 78 : 32)), Y(vc));
        const float d = 10 * u_ * float(side), push = turn_ == side ? 5 * (1 - go) * u_ * float(side) : 0;
        dl_->AddCircleFilled(m, 20 * u_, col(contrast_ ? rgb(0, 40) : crisp::mix(rgb(0xffffff, 22), rgb(0xffab47, 52), f)), 40);
        dl_->AddTriangleFilled(ImVec2(m.x + push - d * 0.6f, m.y - 11 * u_), ImVec2(m.x + push - d * 0.6f, m.y + 11 * u_), ImVec2(m.x + push + d * 0.9f, m.y), col(ink(f, crisp::mix(rgb(0x9aa3af), kAccent, f))));
        areas_.push_back({m.x - 23 * u_, m.y - 34 * u_, m.x + 23 * u_, m.y + 34 * u_, side < 0 ? AreaLess : AreaMore, 0, 0});
    }
    if (it.bar >= 0) bar(dl_, ImVec2(X(lx), sy(y + sl.h - 14)), ImVec2(X(lx + room), sy(y + sl.h - 8)), glide("bar/" + it.id, it.bar, 0.18f), col(rgb(0xffffff, 40)), col(ink(f, crisp::mix(rgb(0x9aa3af), kAccent, f))));
}

void Board::draw_line(const Slot &sl, float y, float f, float in) {
    const Item &it = *sl.it;
    const int index = int(&sl - slots_.data());
    const ImVec2 a = P(sl.x, y), b = P(sl.x + sl.w, y + sl.h);
    const float mid = y + sl.h * 0.5f, pad = text_ > 1.4f ? 14.0f : 20.0f;
    float right = sl.x + sl.w - pad;
    const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
    if (it.red && f > 0.01f && !contrast_) { crisp::box(dl_, a, b, 8 * u_, col(crisp::mix(rgb(0x252c37), rgb(0x5e2a24), f)), col(crisp::mix(rgb(0x1d232d), rgb(0x48201c), f))); dl_->AddRect(a, b, col(kEdge), 8 * u_, 0, std::max(1.0f, u_)); }
    else plate(a, b, 8 * u_, f, in);
    const ImU32 text = !it.why.empty() ? ink(f, rgb(0x8b94a1)) : it.red ? ink(f, kBad) : ink(f, kText);
    const float want = wide(kRow, it.name), room = sl.w - pad * 2;
    float value_room = std::max(room * 0.36f, room - want - 26);
    if (it.toggle) {
        const float t = glide("sw/" + it.id, it.on ? 1.0f : 0.0f, 0.16f), sw = 58, h = 30;
        dl_->AddRectFilled(P(right - sw, mid - h * 0.5f), P(right, mid + h * 0.5f), col(contrast_ ? (it.on ? IM_COL32(0, 110, 0, 255) : rgb(0x555555)) : crisp::mix(rgb(0x3a4352), kAccentLow, t)), h * 0.5f * u_);
        dl_->AddCircleFilled(P(right - sw + h * 0.5f + (sw - h) * t, mid), (h * 0.5f - 4) * u_, col(IM_COL32_WHITE), 32);
        right -= sw + 16;
        right -= fit(kRow, right, mid, 90 * text_, col(ink(f, crisp::mix(rgb(0xaeb6c2), kText, t))), it.on ? "On" : "Off", 1);
    } else if (it.step || !it.value.empty()) {
        if (it.step) value_room -= 60;
        const bool track = it.bar >= 0 && room - want - wide(kRow, it.value) > 330 * (narrow() ? 0.7f : 1.0f);
        const float bw = track ? (narrow() ? 110.0f : 200.0f) : 0, go = turned(it.id, it.value);
        const float vx = right - (it.step ? 28 : 0), vw = fit(kRow, vx + float(turn_) * 10 * (1 - go) * f, mid, value_room - (track ? bw + 24 : 0), col(it.why.empty() ? ink(f, it.quiet && !it.press && !it.step ? rgb(0xc6ccd6) : kText) : ink(f, rgb(0x8b94a1))), it.value, 1);
        right = vx - vw;
        if (it.step) {
            for (const int side : {-1, 1}) {
                const ImVec2 m = P(side < 0 ? right - 22 : sl.x + sl.w - pad - 6, mid);
                const float d = 8 * u_ * float(side);
                dl_->AddTriangleFilled(ImVec2(m.x - d * 0.7f, m.y - 10 * u_), ImVec2(m.x - d * 0.7f, m.y + 10 * u_), ImVec2(m.x + d, m.y), col(ink(f, crisp::mix(rgb(0x7f8996), kAccent, f))));
                areas_.push_back({m.x - 24 * u_, a.y, m.x + 24 * u_, b.y, side < 0 ? AreaLess : AreaMore, index, 0});
            }
            right -= 40;
        }
        if (track) {
            const ImVec2 p0 = P(right - bw - 8, mid - 4), p1 = P(right - 8, mid + 4);
            const float v = glide("bar/" + it.id, it.bar, dragging_ == it.id ? 0.0f : 0.18f);
            bar(dl_, p0, p1, v, col(contrast_ ? rgb(0x777777) : rgb(0xffffff, 40)), col(ink(f, crisp::mix(rgb(0x9aa3af), kAccent, f))));
            if (it.slide) { dl_->AddCircleFilled(ImVec2(p0.x + (p1.x - p0.x) * v, (p0.y + p1.y) * 0.5f), 9 * u_, col(ink(f, crisp::mix(rgb(0xc6ccd6), kAccent, f))), 32); areas_.push_back({p0.x, a.y, p1.x, b.y, AreaBar, index, 0}); }
            right -= bw + 16;
        }
    } else if (it.ticked) {
        const ImVec2 m = P(right - 14, mid), k[3] = {{m.x - 9 * u_, m.y + 0.5f * u_}, {m.x - 2.5f * u_, m.y + 7 * u_}, {m.x + 10 * u_, m.y - 7 * u_}};
        dl_->AddPolyline(k, 3, col(ink(f, kGood)), 0, 4 * u_);
        right -= 40;
    }
    float name_room = right - 18 - sl.x - pad;
    if (!it.note.empty() && want + wide(kBody, it.note) + 24 <= name_room) { fit(kBody, right - 6, mid, name_room, col(ink(f, kGrey)), it.note, 1); name_room -= wide(kBody, it.note) + 24; }
    fit(kRow, sl.x + pad, mid, name_room, col(text), it.name);
}

void Board::draw_key(const Slot &sl, float y, float f, float in) {
    plate(P(sl.x, y), P(sl.x + sl.w, y + sl.h), 8 * u_, f, in);
    fit(kAll, sl.x + sl.w * 0.5f, y + sl.h * 0.5f + 2, sl.w - 16, crisp::alpha(ink(f, kText), in), sl.it->name, 0.5f);
}

void Board::prompts(const Screen &s) {
    const Hints dialog{{Key::A, dialog_.number ? "Done" : "Select"}, {Key::B, dialog_.back}};
    Hints h = dialog_open_ ? dialog : s.hints;
    if (car_shown_ && !dialog_open_) h.insert(h.end() - (h.empty() ? 0 : 1), {Key::Stick, "Turn"});
    const auto need = [&](float gap) {
        float w = 0;
        for (const auto &[k, l] : h) w += glyph_width(k) + 11 + (l.empty() ? 0 : wide(kBody, l) + gap);
        return w;
    };
    const float room = W_ - 192;
    const bool status = !dialog_open_ && !s.status.empty() && need(26) + wide(kBody, s.status) + 40 <= room;
    float gap = need(44) + (status ? wide(kBody, s.status) + 40 : 0) <= room ? 44.0f : 22.0f;
    float z = need(gap) > room ? std::max(26 / (26 * text_), room / need(gap)) : 1, x = 96;
    for (const auto &[k, l] : h) {
        const float from = x;
        x += glyph(k, x, 1006) + 11;
        if (!l.empty()) x += put(kBody, x, 1006 - tall(kBody) * z * 0.5f, kText, l, {1, 6, rgb(0)}, z) + gap;
        areas_.push_back({X(from), Y(980), X(x), Y(1040), AreaHint, int(k), 0});
    }
    if (status) put(kBody, W_ - 96 - wide(kBody, s.status), 1006 - tall(kBody) * 0.5f, contrast_ ? kText : rgb(0xaeb6c2), s.status, {1, 6, rgb(0)});
}

void Board::paint(const Screen &s, std::vector<frontend::HubPage::Spot> &spots) {
    using K = Screen::Kind;
    areas_.clear();
    spots.clear();
    dl_->Flags |= ImDrawListFlags_AntiAliasedLines | ImDrawListFlags_AntiAliasedFill;
    lay(s);
    const int at = find(s);
    const Item *it = at < 0 ? nullptr : slots_[size_t(at)].it;
    const bool moved = s.name != page_;
    if (moved) { page_ = s.name; page_t_ = now_; ring_ready_ = false; if (s.tabs.empty()) line_ready_ = false; }
    // the picture
    if (s.bare) fade(-ox_ / u_, 820, W_ + ox_ / u_, 1080, rgb(0x0d0f12, 0), rgb(0x0d0f12, contrast_ ? 255 : 225), false);
    else if (s.over_race) {
        dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), rgb(0x0d0f12, contrast_ ? 235 : 120));
        const float e0 = -ox_ / u_, e1 = W_ + ox_ / u_;
        fade(e0, 0, W_ * 0.6f, 1080, rgb(0x0d0f12, 242), rgb(0x0d0f12, 0), true);
        fade(e0, 700, e1, 1080, rgb(0x0d0f12, 0), rgb(0x0d0f12, 235), false);
    } else {
        std::string picture = !s.picture.empty() ? s.picture : it ? it->picture : "";
        const bool live = !contrast_ && s.picture.empty() && it && it->car && show_car({it->model, it->car, 0, it->garage}, 0.21f, 0.94f);
        if (!live) car_shown_ = false;
        backdrop(live ? kLiveCar : picture, false);
        if (contrast_) dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), rgb(0, 225));
        else if (s.kind == K::Lines || s.kind == K::Keys) dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), rgb(0x0d0f12, 150));
    }
    // the title line
    if (!s.title.empty() || !s.tabs.empty()) {
        const bool tight = narrow() && s.tabs.size() > 3;
        const Style &big = tight ? kTitleSmall : kTitle;
        const float w = s.title.empty() ? 0 : put(big, 96, tight ? 66.0f : 62.0f, kText, s.title, kSoft);
        if (!s.tabs.empty()) tabs(s.tabs, s.tab, 96 + w + (tight ? 18 : 40), tight ? (W_ < 1700 || text_ > 1.4f ? kTabSmall : kTabTight) : kTab, tight ? (W_ < 1600 && s.tabs.size() > 5 ? 9.0f : 12.0f) : 24.0f);
    }
    if (!s.right.empty()) fit(kStrong, W_ - 96, 84, W_ * 0.35f, kText, s.right, 1, kSoft);
    draw_words(s, it);
    // what can be chosen
    const float view = bottom_ - top_, lead = s.kind == K::Tiles ? 14.0f : 8.0f;
    if (at >= 0) {
        const Slot &me = slots_[size_t(at)];
        float up = me.y;
        for (const auto &h : heads_) if (h.index == me.group && std::fabs(h.x - me.x) < 1 && me.y - h.y < me.h + 80) up = h.y;
        if (s.kind == K::Tiles) for (const auto &h : heads_) if (h.index == me.group && me.y - h.y < 80 * text_) up = h.y;
        float y = moved ? 0 : scroll_to_;
        const float low = me.y + me.h + lead + 10;
        if (tall_ + lead * 2 <= view + 12) y = 0;
        else { if (low - y > view - lead) y = low - view + lead; if (up - y < 0) y = up; }
        scroll_to_ = y;
    }
    if (moved) scroll_.jump(scroll_to_); else scroll_.go(scroll_to_, now_, 0.2f);
    const float sc = scroll_.at(now_), base = top_ + lead;
    const auto shown = [&](float y) { return crisp::ease(std::clamp((now_ - page_t_ - std::max(0.0f, y - sc) * 0.0002f) / 0.2f, 0.0f, 1.0f)); };
    dl_->PushClipRect(P(0, top_), P(W_, bottom_), true);
    for (const auto &h : heads_) {
        const float y = base + h.y - sc, in = shown(h.y);
        if (y > bottom_ || y < top_ - 90 * text_) continue;
        const bool here = at >= 0 && slots_[size_t(at)].group == h.index, big = s.kind == K::Tiles;
        const Style &st = big ? kShelf : kStrong;
        const float w = put(st, h.x, y, crisp::alpha(here && !big ? kAccent : big ? kText : rgb(0xdfe4eb), in), h.g->title, kSoft);
        if (!h.g->note.empty()) put(kBody, h.x + w + 16, y + (tall(st) - tall(kBody)) * 0.5f, crisp::alpha(contrast_ ? kText : kGrey, in), h.g->note, kSoft);
    }
    for (int pass = 0; pass < 2; ++pass) for (int k = 0; k < int(slots_.size()); ++k) {  // the chosen one is drawn last, over its neighbours
        const Slot &sl = slots_[size_t(k)];
        const bool on = k == at;
        if (on != (pass == 1)) continue;
        const float y0 = base + sl.y - sc;
        if (y0 > bottom_ + 20 || y0 + sl.h < top_ - 20) continue;
        const float in = shown(sl.y), y = y0 + 14 * (1 - in), f = glide("f/" + s.name + "/" + sl.it->id, on ? 1.0f : 0.0f, 0.14f);
        const float a0 = std::max(y0, top_), a1 = std::min(y0 + sl.h, bottom_);
        if (a1 > a0 + 4) {
            areas_.push_back({X(sl.x), Y(a0), X(sl.x + sl.w), Y(a1), AreaRow, k, 0});
            const std::string value = sl.it->toggle ? (sl.it->on ? "On" : "Off") : sl.it->value;
            spots.push_back({sl.it->id, (sl.it->name.empty() ? sl.it->value : value.empty() ? sl.it->name : sl.it->name + ": " + value) + (sl.it->lock.empty() ? "" : " (" + sl.it->lock + ")"), sl.it->toggle ? "toggle" : sl.it->step ? "choice" : "button", X(sl.x), Y(a0), sl.w * u_, (a1 - a0) * u_, on});
        }
        if (s.kind == K::Keys) draw_key(sl, y, f, in);
        else if (s.kind != K::Tiles) draw_line(sl, y, f, in);
        else if (sl.it->span) draw_setting(sl, y, f, in);
        else draw_tile(sl, y, f, in);
    }
    dl_->PopClipRect();
    if (tall_ + lead * 2 > view + 12) {  // where this is among all of it
        const float x = s.kind == K::Menu ? 96 + (narrow() ? 600.0f : 720.0f) + 14 : W_ - 60, h = view - 28, len = std::max(48.0f, h * view / tall_), y = (h - len) * std::clamp(sc / std::max(1.0f, tall_ + lead * 2 - view), 0.0f, 1.0f);
        dl_->AddRectFilled(P(x, top_ + 14), P(x + 8, top_ + 14 + h), rgb(0xffffff, 26), 4 * u_);
        dl_->AddRectFilled(P(x, top_ + 14 + y), P(x + 8, top_ + 14 + y + len), kAccent, 4 * u_);
    }
    if (s.side) {
        const bool lines = s.kind == K::Lines;
        const float gap = 48, n = float(s.columns.size()), w = (W_ - 192 - gap * (n - 1)) / n, x = narrow() ? 740.0f : 880.0f;
        const float tx = std::max(W_ * 0.66f, W_ - 96 - 660);
        const Box b = s.bare ? Box{96, 54, W_ - 192, bottom_ - 54} : s.kind == K::Tiles ? Box{tx, 138, W_ - 96 - tx, top_ - 150} : lines ? Box{W_ - 96 - w, base + side_y_ + 10 - sc, w, bottom_ - (base + side_y_ + 10 - sc) - 6} : Box{x, 150, W_ - 96 - x, bottom_ - 150};
        if (b.h > 120) s.side(b);
    }
    if (at >= 0 && !dialog_open_) {
        const Slot &me = slots_[size_t(at)];
        const float m = s.kind != K::Tiles ? 5.0f : me.it->span ? 7.0f : 9.0f;
        dl_->PushClipRect(P(-ox_ / u_, top_ - 14), P(W_ + ox_ / u_, bottom_ + 14), true);
        ring(me.x - m, base + me.y - scroll_to_ - m, me.w + m * 2, me.h + m * 2, crisp::ease((now_ - page_t_) / 0.2f));
        dl_->PopClipRect();
    }
    draw_dialog();
    if (dialog_open_) {  // only the dialog can be used while it is open
        spots.clear();
        for (const Area &o : areas_) if (o.kind == AreaOption && o.a < int(dialog_.options.size())) spots.push_back({"option:" + std::to_string(o.a), dialog_.options[size_t(o.a)].label, "button", o.x0, o.y0, o.x1 - o.x0, o.y1 - o.y0, o.a == dialog_.focus});
    }
    prompts(s);
    draw_toast();
    draw_race();
}

}  // namespace board
