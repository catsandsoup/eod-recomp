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
    if (s.kind == K::Rooms) {
        const float w = rooms_wide(), gap = 12, h = 30 + tall(kName) + tall(kState), bh = 26 + 34 * t;
        float y = 0;
        int row = 0;
        for (const auto &g : s.columns[0]) {
            if (g.items.empty()) continue;
            if (!g.title.empty()) { if (y > 0) y += 10; heads_.push_back({&g, 96, y, int(heads_.size())}); y += tall(kStrong) + 8; }
            const int n = int(g.items.size()), across = g.strip ? t > 1.3f || W_ < 1500 ? std::min(2, n) : n : 1;
            for (int k = 0; k < n; ++k) {
                const float cell = (w - gap * float(across - 1)) / float(across);
                slots_.push_back({&g.items[size_t(k)], 96 + float(k % across) * (cell + gap), y, cell, g.strip ? bh : h, row, int(heads_.size()) - 1});
                if (k % across == across - 1 || k == n - 1) { y += (g.strip ? bh : h) + gap; ++row; }
            }
        }
        tall_ = y;
        top_ = 142;
        return;
    }
    if (s.kind == K::Grid) {  // everything fits, nothing scrolls
        const float gap = 14, side = grid_wide(), x0 = W_ - 96 - side, half = (side - gap) * 0.5f, low = 128;
        top_ = 134;
        const float view = bottom_ - top_ - 16;
        int rows = 0, row = 0;
        const auto place = [&](const Group &g, float h) {
            int used = 0;
            for (size_t k = 0; k < g.items.size(); ++k) {
                const bool wide_one = g.items[k].span >= 3 || (!used && (k + 1 == g.items.size() || g.items[k + 1].span >= 3));
                if (h > 0) slots_.push_back({&g.items[k], x0 + float(used) * (half + gap), float(row) * (h + gap), wide_one ? side : half, h, row, 0});
                if (wide_one || used) ++row, used = 0; else used = 1;
            }
        };
        for (const auto &g : s.columns[0]) if (!g.strip) place(g, 0);
        rows = std::max(1, row);
        row = 0;
        for (const auto &g : s.columns[0]) if (!g.strip) place(g, std::min(150.0f, (view + gap) / float(rows) - gap));
        for (const auto &g : s.columns[0]) if (g.strip && !g.items.empty()) {
            float parts = 0, x = 96;
            for (const auto &it : g.items) parts += float(std::max(1, it.span));
            const float each = (x0 - 40 - 96 - gap * float(g.items.size() - 1)) / parts;
            for (const auto &it : g.items) {
                const float w = each * float(std::max(1, it.span));
                slots_.push_back({&it, x, view - low, w, low, row, 0});
                x += w + gap;
            }
            ++row;
        }
        tall_ = view;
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
            if (used + span > full && s.road < 0) { y += (small ? sh + 14 : ph + 26); ++row; used = 0; }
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
    if (s.road >= 0) for (auto &sl : slots_) sl.x -= along_.at(now_);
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
    if (s.kind == Screen::Kind::Grid) {  // the nearest one that way
        const float hx = here.x + here.w * 0.5f, hy = here.y + here.h * 0.5f;
        float best = 1e9f;
        for (int k = 0; k < n; ++k) {
            const Slot &o = slots_[size_t(k)];
            const float ahead = dx ? (dx > 0 ? o.x - here.x - here.w : here.x - o.x - o.w) : dy > 0 ? o.y - here.y - here.h : here.y - o.y - o.h;
            if (k == at || ahead < -1) continue;
            const float off = dx ? std::max({0.0f, o.y - hy, hy - o.y - o.h}) : std::max({0.0f, o.x - hx, hx - o.x - o.w});
            const float d = ahead + off * 2 + 0.01f * (dx ? std::fabs(o.y - here.y) : std::fabs(o.x - here.x));
            if (d < best) best = d, to = k;
        }
    } else if (list && dy) {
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
        const bool rests = s.road >= 0 ? a->x0 >= X(90) && a->x1 <= X(W_ - 90) : (s.kind != Screen::Kind::Tiles && s.kind != Screen::Kind::Rooms) || (a->y1 - a->y0) / u_ > slots_[size_t(a->a)].h - 1;  // a half-shown tile would scroll away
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

void Board::panel(const Box &b, const std::string &title, const std::string &note) {
    const ImVec2 p0 = P(b.x, b.y), p1 = P(b.x + b.w, b.y + b.h);
    dl_->AddRectFilled(p0, p1, contrast_ ? IM_COL32(0, 0, 0, 255) : kGlass, 4 * u_);
    if (!title.empty()) {
        const float hdr_h = 30.0f + tall(kAll);
        metal_strip(p0, P(b.x + b.w, b.y + hdr_h), 1.0f, true);
    }
    eod_frame(p0, p1, 1.0f, 16.0f, true);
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
            // licence plates: a letter drops in and the plate turns from an empty frame to painted metal
            const float bx = 96 + float(k) * 188, pw = 168;
            const bool full = k < int(s.typed.size()), here = k == int(s.typed.size());
            const float in = glide("plate/" + std::to_string(k), full ? 1.0f : 0.0f, full ? 0.2f : 0.1f), drop = full ? 34 * (1 - in) : 0;
            const ImVec2 a = P(bx, y - drop), b = P(bx + pw, y + 110 - drop);
            dl_->AddRectFilled(P(bx, y), P(bx + pw, y + 110), rgb(0x141920), 12 * u_);
            if (in > 0.01f && !contrast_) crisp::box(dl_, a, b, 12 * u_, crisp::alpha(rgb(0xf3efe2), in), crisp::alpha(rgb(0xcfc8b4), in));
            dl_->AddRect(full ? a : P(bx, y), full ? b : P(bx + pw, y + 110), here ? kAccent : contrast_ ? IM_COL32_WHITE : full ? rgb(0x6b6656) : kEdge, 12 * u_, 0, 3 * u_);
            for (const float px : {bx + 26, bx + pw - 26}) dl_->AddCircleFilled(P(px, y + 16 - drop), 5 * u_, full && !contrast_ ? rgb(0x7c7664) : rgb(0x38414f), 16);
            if (full) fit(kHeroLong, bx + pw * 0.5f, y + 62 - drop, pw, contrast_ ? kText : kDark, std::string(1, s.typed[size_t(k)]), 0.5f);
            else if (here && blink) dl_->AddRectFilled(P(bx + pw * 0.5f - 2, y + 32), P(bx + pw * 0.5f + 2, y + 86), kAccent);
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
    const bool rooms = s.kind == K::Rooms;
    const Box side = panel_box();
    const float x = (rooms ? side.x + 36 : 96.0f) + 14 * (since < 0.08f ? 1 - a : 1 - crisp::ease((since - 0.08f) / 0.2f)), room = rooms ? side.w - 72 : s.kind == K::Grid ? W_ - 96 - grid_wide() - 40 - 96 : (s.kind == K::Words ? W_ * 0.7f : W_ * 0.62f) - 96;
    const auto col = [&](ImU32 c) { return crisp::alpha(c, a); };
    const crisp::Shadow soft{1, 8, rgb(0, int(255 * a))};
    const float end = rooms ? side.y + side.h - 26 : s.kind == K::Words ? 960.0f : s.kind == K::Grid ? 440.0f : top_ - 12;
    float y = rooms ? side.y + side.h * 0.47f : s.kind == K::Words ? 340.0f : 150.0f;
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
    const float s = 1 + 0.03f * f, cx = sl.x + sl.w * 0.5f, cy = y + sl.h * 0.5f, words = 23 + 68 * text_, ph = sl.h - words, r = 4 * u_ * s;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
    const ImVec2 t0(sx(sl.x), sy(y)), t1(sx(sl.x + sl.w), sy(y + sl.h)), p1(t1.x, sy(y + ph));
    plate(t0, t1, r, f, in);
    const int v = it.lock.empty() ? int(219 + 36 * f) : 74;
    const ImU32 tint = col(IM_COL32(v, v, v, 255));
    bool art = false;
    if (it.car) {
        crisp::box(dl_, t0, p1, r, col(rgb(0x2c323b)), col(rgb(0x1d2128)), ImDrawFlags_RoundCornersTop);
        if (const auto pic = car_portrait({it.model, it.car, 0, it.garage}); pic.ok()) {
            const float want = (p1.x - t0.x) / (p1.y - t0.y), have = pic.aspect, fu = have > want ? want / have : 1, fv = have > want ? 1 : have / want, du = pic.u1 - pic.u0, dv = pic.v1 - pic.v0;
            dl_->AddImageRounded(ImTextureID(pic.tex), t0, p1, ImVec2(pic.u0 + du * (1 - fu) * 0.5f, pic.v0 + dv * (1 - fv) * 0.5f), ImVec2(pic.u1 - du * (1 - fu) * 0.5f, pic.v1 - dv * (1 - fv) * 0.5f), tint, r, ImDrawFlags_RoundCornersTop);
            art = true;
        }
    } else if (!it.picture.empty()) {
        if (const uint32_t tex = crisp::picture(it.scene ? it.picture : crisp::small_picture(it.picture), int(sl.w * u_ * 1.03f + 0.5f), int(ph * u_ * 1.03f + 0.5f))) quad_picture(tex, t0, p1, 1, tint, r, ImDrawFlags_RoundCornersTop);
        else crisp::box(dl_, t0, p1, r, col(rgb(0x2c323b)), col(rgb(0x1d2128)), ImDrawFlags_RoundCornersTop);
        art = true;
    } else crisp::box(dl_, t0, p1, r, col(rgb(0x1d2026)), col(rgb(0x14171c)), ImDrawFlags_RoundCornersTop);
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
    fit(kName, tx, ty + tall(kName) * 0.5f, sl.w - 28, col(it.lock.empty() ? ink(f, crisp::mix(kText, kAccent, f)) : contrast_ ? ink(f, kText) : rgb(0x9aa3af)), it.name);
    if (wide(kState, it.note) * 26 / (26 * text_) <= sl.w - 28) fit(kState, tx, ty + tall(kName) + tall(kState) * 0.5f, sl.w - 28, col(ink(f, rgb(0xb8bec6))), it.note);  // a note that would be cut is left out
    if (lift) bar(dl_, ImVec2(sx(sl.x + 14), sy(y + sl.h - 14)), ImVec2(sx(sl.x + sl.w - 14), sy(y + sl.h - 7)), it.bar, col(rgb(0x2f353f)), col(crisp::mix(rgb(0xaeb6c2), kAccent, f)));
    if (it.ticked) {
        const ImVec2 m(sx(sl.x + sl.w - 35), sy(y + 35));
        dl_->AddCircleFilled(m, 23 * u_, col(rgb(0x18301e)), 40);
        dl_->AddCircle(m, 22 * u_, col(kGood), 40, 2 * u_);
        const ImVec2 k[3] = {{m.x - 9 * u_, m.y + 0.5f * u_}, {m.x - 2.5f * u_, m.y + 7 * u_}, {m.x + 10 * u_, m.y - 7 * u_}};
        dl_->AddPolyline(k, 3, col(kGood), 0, 4 * u_);
    }
}

// The picture of what is chosen, over the words that draw_words writes in the lower half.
void Board::draw_panel(const std::string &picture) {
    const Box b = panel_box();
    if (contrast_) { dl_->AddRect(P(b.x, b.y), P(b.x + b.w, b.y + b.h), kText, 4 * u_, 0, 2 * u_); return; }
    const int pw = int(b.w * u_ + 0.5f), ph = int(b.h * u_ + 0.5f);
    if (picture != panel_now_ && (picture.empty() || crisp::picture(picture, pw, ph))) { panel_was_ = panel_now_; panel_now_ = picture; panel_t_ = now_; }
    const float in = still_ ? 1 : std::clamp((now_ - panel_t_) / 0.25f, 0.0f, 1.0f);
    crisp::box(dl_, P(b.x, b.y), P(b.x + b.w, b.y + b.h), 4 * u_, kGlass, kGlassDeep);
    const auto draw = [&](const std::string &p, float a, float zoom) {
        if (p.empty() || a <= 0) return;
        if (const uint32_t tex = crisp::picture(p, pw, ph)) quad_picture(tex, P(b.x, b.y), P(b.x + b.w, b.y + b.h), zoom, IM_COL32(255, 255, 255, int(255 * a)), 4 * u_, ImDrawFlags_RoundCornersAll);
    };
    if (in < 1) draw(panel_was_, 1, 1);
    draw(panel_now_, in, still_ ? 1 : 1.05f - 0.05f * crisp::ease((now_ - panel_t_) / 1.2f));
    const float seam = in_units(std::floor(Y(b.y + b.h * 0.62f)) - oy_);  // on a whole pixel, or the two shades show a line
    fade(b.x, b.y + b.h * 0.25f, b.x + b.w, seam, crisp::alpha(kInk, 0.0f), crisp::alpha(kInk, 0.91f), false);
    dl_->AddRectFilled(P(b.x, seam), P(b.x + b.w, b.y + b.h), crisp::alpha(kInk, 0.91f), 4 * u_, ImDrawFlags_RoundCornersBottom);
    eod_frame(P(b.x, b.y), P(b.x + b.w, b.y + b.h), 1.0f, 18.0f, true);
}
// Joining: the panel's picture grows until it fills the screen.
void Board::draw_moves(const Screen &s) {
    const float t = (now_ - grow_t_) / 0.62f;
    if (!s.grow || t >= 1 || still_ || contrast_ || panel_now_.empty()) return;
    const float k = crisp::ease(t), e0 = -ox_ / u_, e1 = W_ + ox_ / u_;
    const Box b = panel_box();
    const auto mix = [&](float a, float z) { return a + (z - a) * k; };
    if (const uint32_t tex = crisp::picture(panel_now_, int(b.w * u_ + 0.5f), int(b.h * u_ + 0.5f)))
        quad_picture(tex, P(mix(b.x, e0), mix(b.y, 0)), P(mix(b.x + b.w, e1), mix(b.y + b.h, 1080)), 1, IM_COL32(255, 255, 255, int(255 * std::min(1.0f, (1 - t) * 2.5f))), 14 * u_ * (1 - k), ImDrawFlags_RoundCornersAll);
}

// One room: its picture, its name and what is going on, how full it is and the connection. A strip's items are buttons.
void Board::draw_room(const Slot &sl, float y, float f, float in) {
    const Item &it = *sl.it;
    const float s = 1 + 0.012f * f, cx = sl.x + sl.w * 0.5f, cy = y + sl.h * 0.5f, r = 4 * u_;
    const auto sx = [&](float v) { return X(cx + (v - cx) * s); };
    const auto sy = [&](float v) { return Y(cy + (v - cy) * s); };
    const auto col = [&](ImU32 c) { return crisp::alpha(c, in); };
    const ImVec2 t0(sx(sl.x), sy(y)), t1(sx(sl.x + sl.w), sy(y + sl.h));
    plate(t0, t1, r, f, in);
    const bool button = it.note.empty() && it.picture.empty() && !it.wait;
    if (button) { fit(kRow, cx, cy, sl.w - 24, col(ink(f, kText)), it.name, 0.5f); return; }
    const float pw = sl.h * 1.62f, tx = sl.x + (it.picture.empty() && !it.wait ? 24 : pw + 22), v = it.lock.empty() ? 215 + 40 * f : 90;
    if (it.wait) {
        const float beat = still_ ? 0.5f : 0.5f + 0.5f * std::sin(now_ * 3.6f - y * 0.006f);
        dl_->AddRectFilled(t0, ImVec2(sx(sl.x + pw), t1.y), col(rgb(0x3a4454, int(90 + 120 * beat))), r, ImDrawFlags_RoundCornersLeft);
    } else if (!it.picture.empty())
        if (const uint32_t tex = crisp::picture(it.scene ? it.picture : crisp::small_picture(it.picture), int(pw * u_ * 1.02f + 0.5f), int(sl.h * u_ * 1.02f + 0.5f))) quad_picture(tex, t0, ImVec2(sx(sl.x + pw), t1.y), 1, col(IM_COL32(int(v), int(v), int(v), 255)), r, ImDrawFlags_RoundCornersLeft);
    float right = sl.x + sl.w - 24;
    if (it.signal > 0) {
        const ImU32 on = it.signal == 3 ? kGood : it.signal == 2 ? kAccent : kBad;
        for (int k = 2; k >= 0; --k) { const float h = 12 + 9 * float(k); dl_->AddRectFilled(P(right - 9, cy + 15 - h), P(right, cy + 15), col(k < it.signal ? ink(f, on) : rgb(0xffffff, 45)), 2 * u_); right -= 14; }
        right -= 14;
    }
    if (!it.value.empty()) {
        const float vw = wide(kAll, it.value);
        const float go = turned("room/" + it.id, it.value);  // a changed number rolls in
        fit(kAll, right - vw, cy - 10 * (1 - go), vw + 4, col(ink(f, kText)), it.value);
        if (it.bar >= 0) bar(dl_, P(right - vw, y + sl.h - 16), P(right, y + sl.h - 10), glide("bar/" + it.id, it.bar, 0.4f), col(rgb(0xffffff, 40)), col(ink(f, kAccent)));
        right -= vw + 24;
    }
    const float ny = cy - (tall(kName) + tall(kState)) * 0.5f, room = right - tx;
    fit(kName, tx, ny + tall(kName) * 0.5f, room, col(it.lock.empty() ? ink(f, kText) : ink(f, rgb(0x9aa3af))), it.name);
    fit(kState, tx, ny + tall(kName) + tall(kState) * 0.5f, room, col(ink(f, rgb(0xbcc4cf))), it.note);
}

// What it is on top, what it is set to in large type, a word about it below.
void Board::draw_setting(const Slot &sl, float y, float f, float in) {
    const Item &it = *sl.it;
    const float s = 1 + 0.02f * f, cx = sl.x + sl.w * 0.5f, cy = y + sl.h * 0.5f, r = 4 * u_ * s, pad = 18;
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
        if (const uint32_t tex = crisp::picture(it.scene ? it.picture : crisp::small_picture(it.picture), int(sl.w * u_ * 1.02f + 0.5f), int(sl.h * u_ * 1.02f + 0.5f))) {
            quad_picture(tex, t0, t1, 1, col(rgb(0xffffff, int(115 + 50 * f))), r, ImDrawFlags_RoundCornersAll);
            const ImU32 deep = crisp::mix(rgb(0x111316, 215), rgb(0x28261b, 225), f);
            crisp::box(dl_, ImVec2(t0.x, sy(y + sl.h * 0.3f)), t1, r, col(crisp::alpha(deep, 0)), col(deep), ImDrawFlags_RoundCornersBottom);
        }
    }
    const crisp::Shadow soft = contrast_ ? crisp::Shadow{} : crisp::Shadow{1, 6, rgb(0, int(200 * in))};
    const bool arrows = it.step && !it.toggle && (text_ < 1.15f && W_ >= 1700 ? true : f > 0.5f);
    const float lx = in_units(sx(sl.x + pad) - ox_), room = sl.w - pad * 2, foot = y + sl.h - (it.bar >= 0 ? 20 : 12) - (sl.h < 160 ? 0 : tall(kState)), vc = (y + 11 + tall(kBody) + foot) * 0.5f;
    fit(kBody, lx, y + 11 + tall(kBody) * 0.5f, room, col(ink(f, rgb(0xd5dae2))), it.name, 0, soft);
    const std::string value = it.toggle ? (it.on ? "On" : "Off") : it.value;
    const float go = turned(it.id, value);
    fit(wide(kValue, value) <= room - (arrows ? 96 : 0) ? kValue : kAll, lx + float(turn_) * 16 * (1 - go), vc, room - (arrows ? 96 : 0), crisp::alpha(col(ink(f, kText)), 0.25f + 0.75f * go), value, 0, soft);
    if (sl.h >= 160 && wide(kState, it.note) / text_ <= room) fit(kState, lx, foot + tall(kState) * 0.5f, room, col(ink(f, rgb(0xc6ccd6))), it.note, 0, soft);
    if (arrows) for (const int side : {-1, 1}) {
        const ImVec2 m(sx(sl.x + sl.w - (side < 0 ? 78 : 32)), Y(vc));
        const float d = 10 * u_ * float(side), push = turn_ == side ? 5 * (1 - go) * u_ * float(side) : 0;
        dl_->AddCircleFilled(m, 20 * u_, col(contrast_ ? rgb(0, 40) : crisp::mix(rgb(0xffffff, 22), crisp::alpha(kAccent, 0.22f), f)), 40);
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
    if (it.red && f > 0.01f && !contrast_) { crisp::box(dl_, a, b, 4 * u_, col(crisp::mix(kRowTop, rgb(0x522622), f)), col(crisp::mix(kRowBot, rgb(0x3b1c19), f))); dl_->AddRect(a, b, col(crisp::mix(kEdge, kBad, f)), 4 * u_, 0, std::max(1.0f, u_)); }
    else plate(a, b, 4 * u_, f, in);
    const ImU32 text = !it.why.empty() ? ink(f, rgb(0x8b94a1)) : it.red ? ink(f, kBad) : ink(f, crisp::mix(kText, kAccent, f));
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
    plate(P(sl.x, y), P(sl.x + sl.w, y + sl.h), 4 * u_, f, in);
    fit(kAll, sl.x + sl.w * 0.5f, y + sl.h * 0.5f + 2, sl.w - 16, crisp::alpha(ink(f, crisp::mix(kText, kAccent, f)), in), sl.it->name, 0.5f);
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
    if (moved) {
        if (s.grow && was_rooms_) grow_t_ = now_;
        if (page_ == "joining" && s.kind != K::Rooms && !still_) door_t_ = now_;  // in: the garage door rolls up on the lobby
    }
    was_rooms_ = s.kind == K::Rooms;
    if (moved) { page_ = s.name; page_t_ = now_; ring_ready_ = false; if (s.tabs.empty()) line_ready_ = false; }
    // the picture
    if (s.bare) fade(-ox_ / u_, 820, W_ + ox_ / u_, 1080, crisp::alpha(kInk, 0.0f), crisp::alpha(kInk, contrast_ ? 1.0f : 0.88f), false);
    else if (s.over_race) {
        dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), crisp::alpha(kInk, contrast_ ? 0.92f : 0.47f));
        const float e0 = -ox_ / u_, e1 = W_ + ox_ / u_;
        fade(e0, 0, W_ * 0.6f, 1080, crisp::alpha(kInk, 0.94f), crisp::alpha(kInk, 0.0f), true);
        fade(e0, 700, e1, 1080, crisp::alpha(kInk, 0.0f), crisp::alpha(kInk, 0.92f), false);
    } else if (s.kind == K::Rooms) {
        car_shown_ = false;
        dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), contrast_ ? IM_COL32(0, 0, 0, 255) : kInk);
        draw_panel(it && !it->picture.empty() ? it->picture : s.picture);
    } else {
        std::string picture = !s.picture.empty() ? s.picture : it ? it->picture : "";
        const bool live = !contrast_ && s.picture.empty() && it && it->car && show_car({it->model, it->car, 0, it->garage}, 0.21f, 0.94f);
        if (!live) car_shown_ = false;
        backdrop(live ? kLiveCar : picture, false);
        if (contrast_) dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), rgb(0, 225));
        else if (s.kind == K::Lines || s.kind == K::Keys) dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), crisp::alpha(kInk, 0.58f));
        else if (s.kind == K::Grid) {  // the track goes dark towards the ground the cars stand on
            const float e0 = -ox_ / u_, e1 = W_ + ox_ / u_;
            fade(e0, 0, e1, 620, crisp::alpha(kInk, 0.35f), kInk, false);
            dl_->AddRectFilled(P(e0, 620), ImVec2(frame_.w, frame_.h), kInk);
            const float far = 490, near = 1080, vx = W_ * 0.46f;  // its painted lines run away from us
            fade(e0, far, e1, near, rgb(0x262b34, 0), rgb(0x262b34, 230), false);
            for (int k = -7; k <= 8; ++k) {
                const float n = vx + float(k) * 400 - 260, f = vx + float(k) * 110;
                const ImVec2 q[4] = {P(f, far), P(f + 2, far), P(n + 9, near), P(n, near)};
                dl_->AddConvexPolyFilled(q, 4, rgb(0xffffff, 15));
            }
        }
    }
    draw_moves(s);
    // the title line
    if (!s.title.empty() || !s.tabs.empty()) {
        header_band(72, 48, W_ - 72, 118);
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
    float ahead = 0;  // how far the road has still to slide
    if (s.road >= 0 && at >= 0) {
        const float was = along_.at(now_), x = slots_[size_t(at)].x + was, w = slots_[size_t(at)].w, end = slots_.back().x + was + w - (W_ - 96);
        const float to = std::clamp(x + w * 0.5f - W_ * 0.5f, 0.0f, std::max(0.0f, end));
        if (moved) { along_.jump(to); driven_.jump(still_ ? s.road : 0); } else along_.go(to, now_, 0.22f);
        if (now_ - page_t_ > 0.15f) driven_.go(s.road, now_, 1.1f);
        for (auto &sl : slots_) sl.x += was - along_.at(now_);
        ahead = to - along_.at(now_);
        const auto stop = [&](float n) { const auto &first = slots_.front(); return first.x + first.w * 0.5f + n * (slots_.size() > 1 ? slots_[1].x - first.x : 0); };
        const float ry = base + slots_.front().y + slots_.front().h + 34, mark = stop(driven_.at(now_)), far = slots_.back().x + w;
        dl_->AddRectFilled(P(slots_.front().x, ry), P(far, ry + 34), rgb(contrast_ ? 0 : 0x2a303a), 8 * u_);
        if (contrast_) dl_->AddRect(P(slots_.front().x, ry), P(far, ry + 34), kText, 8 * u_, 0, 2 * u_);
        for (float x = slots_.front().x + 20; x + 30 < far; x += 62) dl_->AddRectFilled(P(x, ry + 15), P(x + 30, ry + 19), rgb(0xffffff, 60), 2 * u_);
        dl_->AddRectFilled(P(slots_.front().x, ry), P(mark, ry + 34), crisp::alpha(kAccentLow, 0.85f), 8 * u_);
        for (size_t k = 0; k < slots_.size(); ++k) dl_->AddRectFilled(P(stop(float(k)) - 3, ry - 12), P(stop(float(k)) + 3, ry + 34), slots_[k].it->ticked ? kAccent : rgb(0x8a94a3), 3 * u_);
        crisp::shadow(dl_, P(mark - 11, ry - 13), P(mark + 11, ry + 47), 18 * u_, crisp::alpha(kAccent, 0.6f));
        dl_->AddRectFilled(P(mark - 11, ry - 13), P(mark + 11, ry + 47), kAccent, 7 * u_);
    }
    const auto shown = [&](float y) { return crisp::ease(std::clamp((now_ - page_t_ - std::max(0.0f, y - sc) * 0.0002f) / 0.2f, 0.0f, 1.0f)); };
    dl_->PushClipRect(P(0, top_), P(W_, bottom_), true);
    for (const auto &h : heads_) {
        const float y = base + h.y - sc, in = shown(h.y);
        const bool here = at >= 0 && slots_[size_t(at)].group == h.index, big = s.kind == K::Tiles;
        const Style &st = big ? kShelf : kStrong;
        if (y + tall(st) * 0.8f > bottom_ || y + tall(st) * 0.3f < top_) continue;  // never just the edge of a word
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
        if (s.kind == K::Rooms) draw_room(sl, y, f, in);
        else if (s.kind == K::Keys) draw_key(sl, y, f, in);
        else if (s.kind != K::Tiles && s.kind != K::Grid) draw_line(sl, y, f, in);
        else if (sl.it->span) draw_setting(sl, y, f, in);
        else draw_tile(sl, y, f, in);
    }
    dl_->PopClipRect();
    if (tall_ + lead * 2 > view + 12) {  // where this is among all of it
        const float x = s.kind == K::Rooms ? 96 + rooms_wide() + 12 : s.kind == K::Menu ? 96 + (narrow() ? 600.0f : 720.0f) + 14 : W_ - 60, h = view - 28, len = std::max(48.0f, h * view / tall_), y = (h - len) * std::clamp(sc / std::max(1.0f, tall_ + lead * 2 - view), 0.0f, 1.0f);
        dl_->AddRectFilled(P(x, top_ + 14), P(x + 8, top_ + 14 + h), rgb(0xffffff, 26), 4 * u_);
        dl_->AddRectFilled(P(x, top_ + 14 + y), P(x + 8, top_ + 14 + y + len), kAccent, 4 * u_);
    }
    if (s.side) {
        const bool lines = s.kind == K::Lines;
        const float gap = 48, n = float(s.columns.size()), w = (W_ - 192 - gap * (n - 1)) / n, x = narrow() ? 740.0f : 880.0f;
        const float tx = std::max(W_ * 0.66f, W_ - 96 - 660);
        const Box b = s.bare ? Box{96, 54, W_ - 192, bottom_ - 54} : s.kind == K::Grid ? Box{96, 450, W_ - 192 - grid_wide() - 40, bottom_ - 16 - 128 - 14 - 450} : s.kind == K::Tiles ? Box{tx, 138, W_ - 96 - tx, top_ - 150} : lines ? Box{W_ - 96 - w, base + side_y_ + 10 - sc, w, bottom_ - (base + side_y_ + 10 - sc) - 6} : Box{x, 150, W_ - 96 - x, bottom_ - 150};
        if (b.h > 120) s.side(b);
    }
    if (at >= 0 && !dialog_open_) {
        const Slot &me = slots_[size_t(at)];
        const float m = s.kind != K::Tiles && s.kind != K::Grid ? 5.0f : me.it->span ? 7.0f : 9.0f;
        dl_->PushClipRect(P(-ox_ / u_, top_ - 14), P(W_ + ox_ / u_, bottom_ + 14), true);
        ring(me.x - ahead - m, base + me.y - scroll_to_ - m, me.w + m * 2, me.h + m * 2, crisp::ease((now_ - page_t_) / 0.2f));
        dl_->PopClipRect();
    }
    draw_dialog();
    if (dialog_open_) {  // only the dialog can be used while it is open
        spots.clear();
        for (const Area &o : areas_) if (o.kind == AreaOption && o.a < int(dialog_.options.size())) spots.push_back({"option:" + std::to_string(o.a), dialog_.options[size_t(o.a)].label, "button", o.x0, o.y0, o.x1 - o.x0, o.y1 - o.y0, o.a == dialog_.focus});
    }
    prompts(s);
    if (const float t = (now_ - door_t_) / 0.5f; t < 1) {  // a rolling door, slat by slat
        const float up = crisp::ease(std::max(0.0f, t)), e0 = -ox_ / u_, e1 = W_ + ox_ / u_, low = 1080 * (1 - up);
        dl_->AddRectFilled(P(e0, -oy_ / u_), P(e1, low), rgb(0x39414d));
        for (float y = low - 60; y > -60; y -= 60) { fade(e0, y, e1, y + 54, rgb(0x4a5360), rgb(0x2b323c), false); }
        dl_->AddRectFilled(P(e0, low - 14), P(e1, low), kAccentLow);
    }
    draw_toast();
    draw_race();
}

}  // namespace board
