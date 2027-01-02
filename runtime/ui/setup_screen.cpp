// setup_screen.cpp - see setup_screen.h. The words and the order are docs/mockups/first_run/current/index.html.
#include "setup_screen.h"
#include "../app/disc_import.h"

#include <chrono>
#include <filesystem>
#include <future>
#include <optional>
#include <thread>

#include "../core/host_file.h"
#include "screen_kit.h"

namespace setup_screen {

Job &job() { static Job j; return j; }
bool Job::go_on(uint64_t d, uint64_t t) {
    done = d;
    total = t;
    while (hold && !stop) std::this_thread::sleep_for(std::chrono::milliseconds(20));
    return !stop;
}

namespace {

namespace fs = std::filesystem;
using namespace screen_kit;

Host g_host;
std::optional<std::string> g_answer;
const crisp::Shadow kShade{2, 12, rgb(0, 220)};

struct Listing { std::vector<std::string> folders, images; bool game = false, failed = false; };

Listing list_folder(const std::string &dir) {
    Listing l;
    std::error_code ec;
    for (fs::directory_iterator it(host_path(dir), fs::directory_options::skip_permission_denied, ec), end; !ec && it != end; it.increment(ec)) {
        const std::string name = host_path_utf8(it->path().filename());
        if (name.empty() || name[0] == '.' || name[0] == '$' || name.ends_with(".app")) continue;
        std::string low = name;
        for (char &c : low) c = char(std::tolower((unsigned char)c));
        std::error_code e;
        if (low == "slus_209.10") l.game = true;
        else if (it->is_directory(e)) l.folders.push_back(host_path_utf8(it->path()));
        else if (low.ends_with(".iso") || low.ends_with(".cue") || low.ends_with(".bin")) l.images.push_back(host_path_utf8(it->path()));
    }
    l.failed = bool(ec);
    std::sort(l.folders.begin(), l.folders.end());
    std::sort(l.images.begin(), l.images.end());
    return l;
}
template <class T> bool ready(std::future<T> &f) { return f.valid() && f.wait_for(std::chrono::seconds(0)) == std::future_status::ready; }
std::string file_name(const std::string &path) { return host_path_utf8(host_path(path).filename()); }

class SetupPage final : public ScreenPage {
  public:
    void opened() override {}
    void update(Menu &menu, const Input &given, Effects &fx) override {
        const Input in = settle(given);
        tick();
        menu_ = &menu;
        fx_ = &fx;
        sound_ = Sound::None;
        work();
        if (now_ - wipe_t_ < kWipe) {}  // nothing to choose while the flag passes
        else if (at_ != At::Copy) input(page(), in);
        else if (dialog_open_) dialog_input(in);
        else if (in.back || in.close || (in.click && hit(in, AreaButton))) ask_stop();
        if (sound_ != Sound::None) fx.sound = sound_;
        fx_ = nullptr;
    }
    void draw(ImDrawList *dl, const frontend::Page::Frame &f, Menu &menu) override {
        dl_ = dl;
        size(f);
        tick();
        menu_ = &menu;
        spots_.clear();
        if (at_ == At::Copy) draw_copy();
        else paint(page(), spots_);
        draw_wipe();
    }

  private:
    enum class At { Start, Pick, Copy, Ready };
    static constexpr float kWipe = 1.1f;

    void out() override { come_from(-1); at_ = At::Start; }
    Screen page() override { return at_ == At::Pick ? pick() : at_ == At::Ready ? ready_page() : start(); }

    // What other threads have answered.
    void work() {
        if (at_ != At::Copy && at_ != At::Ready) {
            std::string dropped;
            if (disc_drop_take(dropped)) {
                copy(dropped);
                return;
            }
        }
        if (!looked_ && !search_.valid() && g_host.find_now) look(false);
        if (ready(search_)) {
            found_ = search_.get();
            looked_ = true;
            if (std::exchange(use_found_, false)) use_found();
        }
        if (ready(listing_)) shown_ = listing_.get();
        if (g_answer) {
            const std::string error = *std::exchange(g_answer, {});
            close_dialog();
            if (error.empty()) { wipe_t_ = still_ ? -9 : now_; turned_ = false; if (still_) arrive(); }
            else {
                come_from(-1);
                at_ = back_to_;
                if (job().stop) say("Stopped. What was copied is kept");
                else open({.title = job().total ? "Copying stopped" : "This copy can't be used", .text = error,
                           .options = {{"Try again", "", [this] { copy(source_); }}, {"Choose another copy", "", [this] { choose(); }}}, .back = "Back"});
            }
        }
        if (!turned_ && now_ - wipe_t_ > kWipe * 0.5f) arrive();
    }
    void arrive() { turned_ = true; at_ = At::Ready; fresh(); }

    // ---- the first page ----------------------------------------------------------------------------
    void look(bool use) {
        use_found_ = use;
        if (search_.valid() || !g_host.find) return;
        looked_ = false;
        search_ = std::async(std::launch::async, g_host.find);
    }
    void use_found() {
        if (!found_.empty()) { copy(found_); return; }
        open({.title = "No copy found", .text = "We looked " + g_host.where + ". Put your disc image or game folder there, or choose it yourself.",
              .options = {{"Look again", "", [this] { look(true); }}, {"Choose it myself", "", [this] { choose(); }}}, .back = "Back"});
    }
    void ask_close() {
        open({.title = "Close the game?", .text = "It can't start without its files.",
              .options = {{"Stay", "", {}}, {"Close the game", "", [this] { menu_->press("quit", *fx_); }, true}}, .back = "Stay"});
    }
    Screen start() {
        Screen s;
        s.name = "setup";
        s.picture = "menu:Gilroy";
        const bool looking = search_.valid();
        Item dev;
        dev.id = "developer"; dev.name = "Find my copy"; dev.picture = "menu:Dennison"; dev.scene = true;
        dev.note = looking ? "Looking for it" : !looked_ ? "Finds it for you" : found_.empty() ? "Not found yet" : file_name(found_);
        dev.press = [this] { if (looked_ && !found_.empty()) copy(found_); else look(true); };
        Item own;
        own.id = "own"; own.name = "Disc image or folder"; own.note = "You choose it"; own.picture = "menu:garage";
        own.press = [this] { choose(); };
        s.columns = {{Group{.items = {dev, own}}}};
        s.hero = [this](const Item *) {
            return Words{.title = "Bring your game", .text = menu_->error_message(), .meta = "Needs 2 GB of free space"};
        };
        s.back = [this] { ask_close(); };
        s.hints = {{Key::A, "Choose"}, {Key::B, "Close the game"}};
        return s;
    }

    // ---- choosing a file or folder -----------------------------------------------------------------
    void choose() { come_from(1); at_ = At::Pick; enter(""); }
    void enter(const std::string &dir) {
        dir_ = dir;
        shown_ = {};
        if (!dir.empty()) listing_ = std::async(std::launch::async, list_folder, dir);
    }
    void up() {
        come_from(-1);
        if (dir_.empty()) { at_ = At::Start; return; }
        for (const auto &[name, path] : g_host.places) if (path == dir_) { enter(""); return; }
        const fs::path here = host_path(dir_), over = here.parent_path();
        enter(over.empty() || over == here ? "" : host_path_utf8(over));
    }
    Screen pick() {
        Screen s;
        s.kind = Screen::Kind::Menu;
        s.name = "setup/" + dir_;
        s.title.clear();
        s.picture = "menu:garage";
        s.head = "Choose your copy";
        s.text = "A disc image (.iso, or .bin with .cue), or the folder of a copied disc.";
        Group g;
        const auto add = [&](const std::string &id, const std::string &name, const std::string &value, Done go) {
            Item it;
            it.id = id; it.name = name; it.value = value; it.press = std::move(go);
            g.items.push_back(std::move(it));
        };
        if (dir_.empty()) for (const auto &[name, path] : g_host.places) add(path, name, "", [this, path] { come_from(1); enter(path); });
        else if (listing_.valid()) add("wait", "Opening the folder", "", [] {});
        else {
            if (shown_.game) add("use", "Use this folder", "Game found", [this] { copy(dir_); });
            for (const auto &p : shown_.images) add(p, file_name(p), "Disc image", [this, p] { copy(p); });
            for (const auto &p : shown_.folders) add(p, file_name(p), "Folder", [this, p] { come_from(1); enter(p); });
            if (g.items.empty()) add("up", shown_.failed ? "This folder can't be opened. Go back" : "Nothing here. Go back", "", [this] { up(); });
        }
        s.columns = {{g}};
        if (!dir_.empty()) s.side = [this](const Box &b) {
            const auto words = crisp::wrap(kBody, dir_, (b.w - 48) * u_, 3);
            panel({b.x, b.y, b.w, 24 + tall(kAll) + 12 + tall(kBody) * float(words.size()) + 16}, "Looking in", "");
            float y = b.y + 24 + tall(kAll);
            for (const auto &w : words) { put(kBody, b.x + 24, y, kGrey, w); y += tall(kBody); }
        };
        s.back = [this] { up(); };
        s.hints = {{Key::A, "Choose"}, {Key::B, "Back"}};
        return s;
    }

    // ---- copying -----------------------------------------------------------------------------------
    void copy(const std::string &from) {
        source_ = from;
        back_to_ = at_ == At::Pick ? At::Pick : At::Start;
        at_ = At::Copy;
        auto &j = job();
        j.done = j.total = 0;
        j.hold = j.stop = false;
        copy_t_ = rate_t_ = now_;
        rate_ = 0;
        rate_done_ = 0;
        fx_->choose_disc = true;
        fx_->disc_path = from;
    }
    void ask_stop() {
        job().hold = true;
        const auto on = [] { job().hold = false; };
        open({.title = "Stop copying?", .text = "What's copied so far is kept, so next time carries on from here.",
              .options = {{"Keep copying", "", on}, {"Stop", "", [] { job().stop = true; }, true}}, .back = "Keep copying", .undo = on});
    }
    void draw_copy() {
        areas_.clear();
        const uint64_t total = job().total, done = std::min<uint64_t>(job().done, total);
        const float part = total ? float(double(done) / double(total)) : 0;
        const int step = !total ? 0 : done * 2 <= total && done < total ? 1 : 2;
        const float e0 = -ox_ / u_, e1 = W_ + ox_ / u_;
        dl_->AddRectFilled(ImVec2(0, 0), ImVec2(frame_.w, frame_.h), kInk);
        if (!contrast_) {
            constexpr const char *kPics[] = {"Anoka", "Dennison", "Eagan", "Woodly", "Gilroy", "Mankato", "Kenyon", "Hampton"};
            constexpr int n = int(std::size(kPics));
            const float t = std::max(0.0f, now_ - copy_t_), each = 5.2f;
            const int k = int(t / each);
            const float in = std::clamp((t - float(k) * each) / 1.0f, 0.0f, 1.0f);
            const int w = int(frame_.w), h = int(frame_.h);
            const auto show = [&](int i, float a, float age) {
                if (const uint32_t tex = crisp::picture(std::string("menu:") + kPics[i % n], w, h, 0.5f, 0.45f))
                    quad_picture(tex, ImVec2(0, 0), ImVec2(frame_.w, frame_.h), still_ ? 1 : 1.02f + 0.06f * std::min(1.0f, age / (each + 1)), IM_COL32(255, 255, 255, int(255 * a)));
            };
            if (k > 0 && in < 1) show(k - 1, 1, t - float(k - 1) * each);
            show(k, k || still_ ? in : std::min(1.0f, t / 0.3f), t - float(k) * each);
            crisp::picture(std::string("menu:") + kPics[(k + 1) % n], w, h, 0.5f, 0.45f);  // the next one is ready in time
            fade(e0, 0, e1, 240, rgb(0x0d0f12, 190), rgb(0x0d0f12, 0), false);
            fade(e0, 420, e1, 800, rgb(0x0d0f12, 0), rgb(0x0d0f12, 215), false);
            dl_->AddRectFilled(P(e0, 800), P(e1, 1080 + oy_ / u_), rgb(0x0d0f12, 215));
            put(kAll, W_ - 96 - wide(kAll, kPics[k % n]), 66, kText, kPics[k % n], kShade);
        }
        put(kTitle, 96, 62, kText, "EVE OF DESTRUCTION", kShade);
        const bool held = job().hold;
        const std::string number = std::to_string(std::min(99, int(part * 100))) + "%";
        const float nw = wide(kNumber, number);
        put(kNumber, W_ - 96 - nw, 838 - tall(kNumber), kText, number, kShade);
        fit(kHero, 96, 838 - tall(kHero) * 0.5f, W_ - 192 - nw - 40, kText, held ? "PAUSED" : step == 0 ? "CHECKING YOUR COPY" : step == 1 ? "COPYING YOUR GAME" : "CHECKING EVERY FILE", 0, kShade);
        // the bar runs to a chequered flag
        const float y0 = 852, h = 22, right = W_ - 96;
        dl_->AddRectFilled(P(96, y0), P(right, y0 + h), rgb(0x262e3a), 4 * u_);
        const float to = 96 + (right - 96) * part;
        if (to > 98) dl_->AddRectFilledMultiColor(P(96, y0), P(to, y0 + h), held ? rgb(0x8b94a1) : kAccentLow, held ? rgb(0x8b94a1) : kAccent, held ? rgb(0x8b94a1) : kAccent, held ? rgb(0x8b94a1) : kAccentLow);
        for (int c = 0; c < 6; ++c) for (int r = 0; r < 2; ++r) dl_->AddRectFilled(P(right - 66 + float(c) * 11, y0 + float(r) * 11), P(right - 55 + float(c) * 11, y0 + 11 + float(r) * 11), (c + r) % 2 ? kInk : kText);
        // the three steps, and how long it takes
        float x = 96;
        const char *names[] = {"Check your copy", "Copy the files", "Check every file"};
        for (int i = 0; i < 3; ++i) {
            const Style &st = i == step ? kStrong : kBody;
            x += put(st, x, 892, i < step ? kGood : i == step ? kText : contrast_ ? kText : kGrey, names[i], kShade) + 40;
        }
        if (!held && now_ - rate_t_ >= 1) {
            const double got = double(done - std::min(done, rate_done_)) / (now_ - rate_t_);
            rate_ = rate_ > 0 ? rate_ * 0.7 + got * 0.3 : got;
            rate_t_ = now_;
            rate_done_ = done;
        } else if (held) { rate_t_ = now_; rate_done_ = done; }
        if (!held && total && rate_ > 1e5) {
            char b[96];
            const int left = std::max(1, int(double(total - done) / rate_ + 0.5));
            const std::string time = left == 1 ? "1 second left" : left < 90 ? std::to_string(left) + " seconds left" : std::to_string((left + 30) / 60) + " minutes left";
            if (step == 1) snprintf(b, sizeof b, "%.1f of %.1f GB, about %s", double(done) / 1e9, double(total) / 2e9, time.c_str());
            else snprintf(b, sizeof b, "About %s", time.c_str());
            const float w = wide(kBody, b);
            if (right - w > x) put(kBody, right - w, 892, kText, b, kShade);
        }
        footer({{Key::B, "Stop"}});
        areas_.push_back({X(90), Y(980), X(260), Y(1032), AreaButton, 0, 0});
        spots_.push_back({"stop", "Stop", "button", X(90), Y(980), 170 * u_, 52 * u_, !dialog_open_});
        draw_dialog();
        if (dialog_open_) {
            spots_.clear();
            for (const Area &o : areas_) if (o.kind == AreaOption && o.a < int(dialog_.options.size())) spots_.push_back({"option:" + std::to_string(o.a), dialog_.options[size_t(o.a)].label, "button", o.x0, o.y0, o.x1 - o.x0, o.y1 - o.y0, o.a == dialog_.focus});
        }
    }

    // ---- done --------------------------------------------------------------------------------------
    Screen ready_page() {
        Screen s;
        s.kind = Screen::Kind::Menu;
        s.name = "setup-ready";
        s.title.clear();
        s.picture = "menu:Woodly";
        s.head = "Ready to race";
        s.text = "Every car and every track is on this computer.";
        Item go;
        go.id = "start"; go.name = "Start the game";
        go.press = [this] { menu_->press("retry", *fx_); };
        s.columns = {{Group{.items = {go}}}};
        s.back = [this] { bump(-1, 0); };
        s.hints = {{Key::A, "Start"}};
        return s;
    }
    void draw_wipe() {
        const float t = (now_ - wipe_t_) / kWipe;
        if (t < 0 || t >= 1) return;
        const float e0 = -ox_ / u_, wide_all = W_ + 2 * ox_ / u_, cell = 108, half = t < 0.45f ? t / 0.45f : t < 0.55f ? 1 : 1 + (t - 0.55f) / 0.45f;
        const float ease = half <= 1 ? half * half * (3 - 2 * half) : 1 + (half - 1) * (half - 1) * (3 - 2 * (half - 1)), x0 = e0 + (ease - 1) * (wide_all + cell);
        const int across = int(wide_all / cell) + 2;
        for (int c = 0; c < across; ++c) for (int r = 0; r <= 10; ++r)
            dl_->AddRectFilled(ImVec2(X(x0 + float(c) * cell), float(r) * cell * u_), ImVec2(X(x0 + float(c + 1) * cell) + 1, float(r + 1) * cell * u_ + 1), (c + r) % 2 ? kInk : kText);
    }

    At at_ = At::Start, back_to_ = At::Start;
    std::future<std::string> search_;
    std::future<Listing> listing_;
    Listing shown_;
    std::string found_, dir_, source_;
    bool looked_ = false, use_found_ = false, turned_ = true;
    float copy_t_ = 0, rate_t_ = 0, wipe_t_ = -9;
    double rate_ = 0;
    uint64_t rate_done_ = 0;
};

}  // namespace

void set_host(Host host) { g_host = std::move(host); }
void finished(const std::string &error) { g_answer = error; }
std::unique_ptr<frontend::HubPage> create() { return std::make_unique<SetupPage>(); }

}  // namespace setup_screen
