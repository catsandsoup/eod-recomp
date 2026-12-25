// screen_kit.h - what the described pages (menu_screens.cpp, online_screens.cpp) share: setting lines, writing with the
// on-screen keyboard, button names, and the steps of one frame.
#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>

#include "../platform/platform.h"
#include "board.h"

namespace screen_kit {

using namespace board;
using frontend::Effects;
using frontend::Menu;
using frontend::Tab;

inline std::string percent(int v) { return std::to_string(v) + "%"; }
inline std::string times(float v) { char b[24]; snprintf(b, sizeof b, "%g x", v); return b; }
// A place on the controller, by its PadButton bit.
struct Spotted { uint16_t bit; const char *xbox, *ps; };
constexpr Spotted kPlaces[] = {
    {PAD_CROSS, "A", "Cross"}, {PAD_CIRCLE, "B", "Circle"}, {PAD_SQUARE, "X", "Square"}, {PAD_TRIANGLE, "Y", "Triangle"},
    {PAD_L1, "LB", "L1"}, {PAD_R1, "RB", "R1"}, {PAD_L2, "LT", "L2"}, {PAD_R2, "RT", "R2"}, {PAD_SELECT, "View", "Create"},
    {PAD_START, "Menu", "Options"}, {PAD_L3, "Left stick click", "L3"}, {PAD_R3, "Right stick click", "R3"},
    {PAD_UP, "D-pad up", "D-pad up"}, {PAD_DOWN, "D-pad down", "D-pad down"}, {PAD_LEFT, "D-pad left", "D-pad left"}, {PAD_RIGHT, "D-pad right", "D-pad right"}};

class ScreenPage : public frontend::HubPage, protected Board {
  public:
    void prepare(const frontend::Page::Frame &f) override { size(f); }
    const std::vector<Spot> &spots() const override { return spots_; }
    bool takes_text() const override { return typing_.on || (chatting() && !dialog_open_); }

  protected:
    virtual Screen page() = 0;
    virtual bool chatting() const { return false; }   // the chat page shows: a letter on the keyboard starts a message
    virtual void out() = 0;  // Back, on a page made by lines()

    Config &cfg() const { return menu_->cfg(); }
    void changed() { menu_->mark_dirty(); }
    void saved() { changed(); if (fx_) fx_->save = true; }

    // ---- lines -------------------------------------------------------------------------------------
    using Done = std::function<void()>;
    Item flips(const char *id, const char *name, const char *help, bool on, Done flip) {
        Item it;
        it.id = id; it.name = name; it.help = help; it.toggle = true; it.on = on; it.value = on ? "On" : "Off";
        it.press = flip;
        it.step = [flip](int) { flip(); };
        return it;
    }
    Item on_off(const char *id, const char *name, const char *help, bool &v, Done after = {}) {
        return flips(id, name, help, v, Done([this, &v, after] { v = !v; changed(); if (after) after(); }));
    }
    template <class T, class F> Item range(const char *id, const char *name, const char *help, T &v, T lo, T hi, T by, F text, Done after = {}) {
        Item it;
        it.id = id; it.name = name; it.help = help; it.value = text(v);
        it.bar = std::clamp(float(v - lo) / float(hi - lo), 0.0f, 1.0f);
        const auto set = [this, &v, after](T to) { if (to == v) return; v = to; changed(); if (after) after(); };
        it.step = [this, &v, lo, hi, by, set](int d) {
            const T to = std::clamp(T(std::lround(float(v) / float(by)) * by + by * T(d)), lo, hi);
            if (to == v) bump(d, 0);
            set(to);
        };
        it.press = [] {};
        it.slide = [lo, hi, by, set](float f) { set(std::clamp(T(lo + T(std::lround(f * float(hi - lo) / float(by))) * by), lo, hi)); };
        return it;
    }
    // One of a few: left and right go round, A lists them all.
    Item choice(const char *id, const std::string &name, const std::string &help, std::vector<std::string> names, int at, std::function<void(int)> set) {
        Item it;
        it.id = id; it.name = name; it.help = help;
        const int n = int(names.size());
        it.value = at >= 0 && at < n ? names[size_t(at)] : "My own";
        it.step = [set, at, n](int d) { set(at < 0 ? 0 : (at + d + n) % n); };
        it.press = [this, name, help, names, at, set, n] {
            if (n < 3) { set((at + 1) % n); return; }
            Dialog d{.title = name, .text = help, .focus = std::max(0, at)};
            for (int i = 0; i < n; ++i) d.options.push_back({names[size_t(i)], i == at ? "Now" : "", [set, i] { set(i); }});
            open(std::move(d));
        };
        return it;
    }
    Item action(const char *id, const std::string &name, const std::string &help, Done go, const std::string &value = {}) {
        Item it;
        it.id = id; it.name = name; it.help = help; it.value = value; it.press = std::move(go); it.quiet = true;
        return it;
    }
    void ask_reset(const std::string &what, Done go) {
        open({.title = "Reset " + what + "?", .text = "All settings on this page go back to normal.",
              .options = {{"Cancel", "", {}}, {"Reset", "", [this, what, go] { go(); say(what + " reset"); }, true}}, .back = "Cancel"});
    }
    Screen lines(const std::string &name, const std::string &title) {
        Screen s;
        s.kind = Screen::Kind::Lines;
        s.name = name;
        s.title = title;
        s.picture = "menu:settings";
        s.hero = [](const Item *it) { return Words{.title = it ? it->name + (it->value.empty() || it->quiet ? "" : ": " + it->value) : "", .text = it ? it->why.empty() ? it->help : it->why : ""}; };
        s.back = [this] { out(); };
        return s;
    }
    // The prompts say what the chosen line can do.
    Screen &foot(Screen &s, const char *back = "Back") {
        const Item *it = chosen(s);
        s.hints.clear();
        if (it && it->why.empty()) {
            if (it->toggle) s.hints.push_back({Key::A, "Turn on or off"});
            else if (it->bar < 0 && it->press) s.hints.push_back({Key::A, it->step ? "Change" : "Open"});
            if (it->step && !it->toggle) { s.hints.push_back({Key::LT, "Less"}); s.hints.push_back({Key::RT, "More"}); }
        }
        if (s.on.count(Key::Y)) s.hints.push_back({Key::Y, "Reset"});
        s.hints.push_back({Key::B, back});
        return s;
    }
    const char *home() const { return menu_->quick_rail_open() ? "Pause" : "Home"; }

    bool online() const {
        using P = game_frontend::Snapshot::Phase;
        const auto *net = menu_->network();
        if (!net) return false;
        const auto p = menu_->network()->snapshot().phase;
        return p != P::Offline && p != P::Disconnected && p != P::Error;
    }
    bool xbox() const { return cfg().button_pictures == "xbox" || (cfg().button_pictures != "playstation" && menu_->host().xbox[0]); }
    std::string place(uint16_t bit) const { for (const auto &p : kPlaces) if (p.bit == bit) return xbox() ? p.xbox : p.ps; return ""; }

    // ---- writing something -------------------------------------------------------------------------
    struct Typing {
        bool on = false;
        std::string head, text, value;
        size_t most = 24;
        std::function<void(const std::string &)> done;
        std::string letters = {}, start_on = "Q", picture = "menu:settings";  // letters: the only ones allowed; empty = all
        std::vector<std::string> rows = {"1234567890", "QWERTYUIOP", "ASDFGHJKL-", "ZXCVBNM_.!"};
        int boxes = 0;       // a code of this many letters: capitals only, and done by itself when they are all there
        bool small = false;  // an address: small letters, no spaces
        float full = -1;     // when the last box was filled
    };
    void start_typing(const std::string &head, const std::string &text, const std::string &value, size_t most, std::function<void(const std::string &)> done) {
        typing_ = {};
        typing_.on = true;
        typing_.head = head; typing_.text = text; typing_.value = value; typing_.most = most; typing_.done = std::move(done);
        capital_ = value.empty();
        forget("typing");
        come_from(1);
    }
    void add(char c) {
        if (typing_.boxes) c = char(std::toupper((unsigned char)c));
        if (typing_.small && c == ' ') return;
        if (!typing_.letters.empty() && typing_.letters.find(c) == std::string::npos) { sound_ = Sound::Error; say(c == ' ' ? "Codes never use spaces" : std::string("Codes never use ") + c); return; }
        if (typing_.value.size() >= typing_.most) { sound_ = Sound::Error; bump(1, 0); return; }
        typing_.value += c;
        if (typing_.boxes && typing_.value.size() == typing_.most) typing_.full = now_;
        if (capital_ && !typing_.boxes && !typing_.small && std::isalpha((unsigned char)c)) capital_ = false;
    }
    void erase() { typing_.full = -1; if (typing_.value.empty()) { bump(-1, 0); return; } typing_.value.pop_back(); }
    void finish() {
        if (typing_.boxes && typing_.value.size() < typing_.most) { sound_ = Sound::Error; say("A code has five letters"); return; }
        auto t = std::exchange(typing_, {});
        come_from(-1);
        while (!t.value.empty() && t.value.back() == ' ') t.value.pop_back();
        t.done(t.value);
    }
    void type(const Input &in) {
        if (typing_.full >= 0 && now_ - typing_.full > 0.35f) { sound_ = Sound::Select; finish(); return; }
        if (in.ch >= ' ' && in.ch <= '~') { sound_ = Sound::Move; add(in.ch); return; }
        if (!in.paste.empty()) {
            for (char c : in.paste) if (c > ' ' || (c == ' ' && !typing_.boxes && !typing_.small)) if (c <= '~' && typing_.value.size() < typing_.most && (typing_.letters.empty() || typing_.letters.find(char(std::toupper((unsigned char)c))) != std::string::npos)) add(c);
            return;
        }
        if (in.erase) { erase(); return; }
        if (in.kb_back) { typing_ = {}; writing_ = false; come_from(-1); sound_ = Sound::Back; return; }
        if (in.kb_accept) { sound_ = Sound::Select; finish(); return; }
        input(keys_page(), in);
    }
    Screen keys_page() {
        Screen s;
        s.kind = Screen::Kind::Keys;
        s.name = "typing";
        s.title = "";
        s.picture = typing_.picture;
        s.head = typing_.head;
        s.text = typing_.text;
        s.typed = typing_.value;
        s.boxes = typing_.boxes;
        s.over_race = writing_ && menu_->quick_rail_open();
        const bool words = !typing_.boxes && !typing_.small;
        std::vector<Group> rows;
        for (const auto &r : typing_.rows) {
            Group g;
            for (const char c : r) {
                const char ch = typing_.boxes || (words && capital_) ? c : char(std::tolower((unsigned char)c));
                Item it;
                it.id = std::string(1, char(std::toupper((unsigned char)c)));
                it.name = std::string(1, ch);
                it.press = [this, ch] { add(ch); };
                g.items.push_back(it);
            }
            rows.push_back(g);
        }
        Group last;
        const auto wide_key = [&](const char *id, const char *name, Done go) { Item it; it.id = id; it.name = name; it.press = std::move(go); last.items.push_back(it); };
        if (words) {
            wide_key("case", capital_ ? "abc" : "ABC", [this] { capital_ = !capital_; });
            wide_key("space", "Space", [this] { add(' '); });
        }
        wide_key("erase", "Delete", [this] { erase(); });
        wide_key("done", typing_.boxes || typing_.small ? "Join" : "Done", [this] { finish(); });
        rows.push_back(last);
        s.columns = {rows};
        s.start_on = typing_.start_on;
        s.back = [this] { typing_ = {}; writing_ = false; };
        s.on[Key::X] = [this] { erase(); };
        if (words) s.on[Key::Y] = [this] { add(' '); };
        s.on[Key::Start] = [this] { finish(); };
        s.hints = {{Key::A, "Type"}, {Key::X, "Delete"}, {Key::Start, words ? "Done" : "Join"}, {Key::B, "Cancel"}};
        if (words) s.hints.insert(s.hints.begin() + 2, {Key::Y, "Space"});
        return s;
    }

    // ---- chat: the lobby and the pause page of an online race -------------------------------------
    static constexpr unsigned kNobody = 254;   // from the game itself: who came, who left, who is wrecked
    void send_chat(const std::string &t) {
        if (t.empty() || !menu_->network()) return;
        game_frontend::Command c{};
        c.kind = game_frontend::Command::Kind::Chat;
        c.text = t;
        menu_->network()->submit(std::move(c));
    }
    bool chat_types(const Input &in) {
        if (typing_.on || dialog_open_ || !chatting() || in.paste.empty()) return false;
        write_chat(chat_picture_);
        type(in);
        return true;
    }
    void write_chat(const std::string &picture) {
        start_typing("Write a message", "", std::exchange(draft_, {}), 120, [this](const std::string &t) { writing_ = false; send_chat(t); });
        writing_ = true;
        typing_.picture = picture;
        typing_.rows = {"1234567890", "QWERTYUIOP", "ASDFGHJKL'", "ZXCVBNM,.!", "?-:()"};
    }
    void keep_draft() { if (typing_.on && writing_) draft_ = typing_.value; writing_ = false; }   // the page went in the middle of a sentence
    void chat_lines(const Box &b, const std::vector<game_frontend::ChatLine> &chat, unsigned mine) {
        float y = b.y + b.h;
        if (chat.empty()) { put(kBody, b.x + 24, b.y, kGrey, "No messages yet"); return; }
        for (auto it = chat.rbegin(); it != chat.rend(); ++it) {
            const bool nobody = it->slot == kNobody;
            const float name = nobody ? 0 : wide(kStrong, it->name) + 12;
            const auto lines = crisp::wrap(kBody, it->text, std::max(120.0f, b.w - 48 - name) * u_, 3);
            y -= tall(kBody) * float(std::max<size_t>(1, lines.size()));
            if (y < b.y - 1) break;
            if (!nobody) put(kStrong, b.x + 24, y, it->slot == mine ? kAccent : contrast_ ? kText : rgb(0xffc48a), it->name);
            float ly = y;
            for (const auto &l : lines) { put(kBody, b.x + 24 + name, ly, nobody && !contrast_ ? kGrey : kText, l); ly += tall(kBody); }
        }
    }
    Screen chat_page(const std::string &title, const std::string &picture, const std::vector<game_frontend::ChatLine> &chat, unsigned mine) {
        static constexpr const char *kSay[] = {"Good race!", "One more?", "Give me a minute", "Follow me", "That was the bus", "Sorry!", "Nice hit!"};
        Screen s;
        s.kind = Screen::Kind::Menu;
        s.name = "chat";
        chat_picture_ = picture;
        s.title = title;
        s.head = "Chat";
        s.picture = picture;
        Group g;
        g.items.push_back(action("write", "Write a message", "", [this, picture] { write_chat(picture); }));
        for (const char *t : kSay) g.items.push_back(action(t, t, "", [this, t] { send_chat(t); }));
        s.columns = {{g}};
        s.side = [this, chat, mine](const Box &b) { panel(b, "", ""); chat_lines({b.x, b.y + 20, b.w, b.h - 40}, chat, mine); };
        s.on[Key::Y] = [this, picture] { write_chat(picture); };
        s.back = [this] { out(); };
        s.hints = {{Key::A, "Send"}, {Key::Y, "Write"}, {Key::B, "Back"}};
        return s;
    }

    bool writing_ = false;    // the keyboard is open for a chat message
    std::string draft_, chat_picture_;
    Menu *menu_ = nullptr;
    Effects *fx_ = nullptr;
    std::vector<Spot> spots_;
    Typing typing_;
    bool capital_ = true;
};

}  // namespace screen_kit
