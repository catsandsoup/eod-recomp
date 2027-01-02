// Front end tests: the real menu pages (Quick Race, Settings, Cheats, Mod settings, Pause, first start, lobby) driven by
// a player's input without a window, plus the menu model, controller seats, stick shaping and the menu-input mapper.
#include "../src/mutator_schema.h"
#include "../runtime/platform/trigger_driving_map.h"
#include "../third_party/imgui/imgui.h"
#include "../third_party/imgui/imgui_internal.h"
#include "ui/frontend.h"
#include "ui/crisp.h"
#include "ui/event_pictures.h"
#include "ui/menu_input.h"
#include "ui/menu_screens.h"
#include "ui/online_screens.h"
#include "ui/page_kit.h"
#include "ui/overlay.h"
#include "ui/play_ui.h"
#include "ui/quick_eve.h"
#include "ui/race_screens.h"
#include "ui/results_screen.h"
#include "ui/track_film.h"
#include "ui/ui_preview.h"
#include "app/game_frontend.h"
#include "mods/mod_library.h"
#include "mods/mod_worker.h"
#include "render/menu_model.h"
#include "career_saves.h"
#include "extras.h"
#include "menu_car.h"
#include "native_garage_preview.h"
#include "native_garage_scene.h"
#include "native_garage_appearance.h"
#include "native_garage_parts.h"
#include "race_results.h"
#include "special_events.h"
#include "workshop_service.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <thread>

// What the pages ask of the running game.
uint32_t overlay_set_texture(uint32_t id, int, int, std::vector<uint32_t>) { static uint32_t next = 1; return id ? id : next++; }
bool overlay_platform_open_folder(const std::string &) { return true; }
void platform_get_controller(int, HostPadState *out) { *out = {}; }
std::string g_game_root;
namespace menu_model { void orbit(View &, float, float, float) {} void show(std::shared_ptr<const View>) {} bool available() { return false; } }
namespace menu_car { std::shared_ptr<const Car> get(const Want &) { return {}; } std::shared_ptr<const menu_model::Image> portrait(const Want &) { return {}; } void designs_changed() {} }
namespace track_film { void set_folder(const std::string &) {} uint32_t play(const std::string &, float) { return 0; } bool still(const std::string &, std::vector<uint8_t> &, int &, int &) { return false; } }
namespace ui_art { Sprite sprite(Spr) { return {}; } }
namespace ui_preview { bool track_art(const std::string &, int &, int &, std::vector<uint8_t> &) { return false; } }
namespace ui_preview { Pic car(uint32_t) { return {}; } std::string added_track_picture(const std::string &) { return {}; } }
namespace event_pictures { std::string dare(int) { return {}; } std::string event(const std::string &) { return {}; } std::string party(int) { return {}; } }
namespace special_events { std::string plain_name(const std::string &e) { return e; } const Restored *restored(const std::string &) { return nullptr; } }
namespace dares { int won_count() { return 0; } const Dare *next() { return nullptr; } }
namespace native_garage { int design_slot(Origin, int) { return 0; } }
namespace race_results { unified_results::RaceResults collect(uint32_t, bool, const std::string &, const std::string &) { return {}; } }
namespace native_save {
std::string take_load_problem() { return {}; }
std::string user_data_root() { return {}; }
}
namespace career_saves {
static std::vector<Save> saves{{.id = "a", .name = "Career 1", .current = true, .rank = 40, .played = 1700000000}};
const std::vector<Save> &list() { return saves; }
const Save &current() { return saves[0]; }
int money() { return 0; }
int rank() { return 40; }
int shown_rank(const Save &save) { return save.rank; }
bool load(const std::string &, std::string &) { return true; }
bool start_new(std::string &) { saves[0].fresh = true; return true; }
bool copy(const std::string &, std::string &) { return true; }
bool rename(const std::string &, const std::string &, std::string &) { return true; }
bool remove(const std::string &, std::string &) { return true; }
}
namespace extras {
const std::vector<Film> &films(int) { static std::vector<Film> f; return f; }
const std::vector<Prize> &prizes() { static std::vector<Prize> p; return p; }
int points() { return 0; }
const std::vector<std::pair<std::string, bool>> &credits() { static std::vector<std::pair<std::string, bool>> c; return c; }
void play(const std::string &) {} void stop() {} bool playing() { return false; }
}
namespace workshop {
Service &service() { static Service *s = nullptr; return *s; }
const Release *Item::newest() const { return nullptr; }
const Item *Snapshot::find(const std::string &) const { return nullptr; }
std::shared_ptr<const Snapshot> Service::snapshot() const { static const auto s = std::make_shared<Snapshot>(); return s; }
}

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

using namespace frontend;
using CK = game_frontend::Command::Kind;
using Phase = game_frontend::Snapshot::Phase;
using Session = game_frontend::SessionKind;
using Sub = Menu::SubScreen;

struct FakeNet : game_frontend::Network {
    game_frontend::Snapshot snap;
    std::vector<game_frontend::Command> got;
    game_frontend::Snapshot snapshot() const override { return snap; }
    void submit(game_frontend::Command c) override { got.push_back(c); }
    size_t count(CK k) const { return size_t(std::count_if(got.begin(), got.end(), [k](const auto &c) { return c.kind == k; })); }
};

static Input none() { return Input(); }
// One frame of per-pad input: mask = connected ports, port presses buttons (PadButton bits).
static Input pad(int mask, int port = -1, uint16_t pressed = 0) {
    Input in;
    for (int p = 0; p < 4; ++p) in.port_connected[p] = (mask >> p) & 1;
    if (port >= 0) { in.port_pressed[port] = pressed; in.source = port; }
    return in;
}
// Split-screen seat screen: pad 0 opens it (Player 1), pads 1..n-1 press A, pad 0 presses Start.
static void join_players(Menu &m, int n) {
    m.open_seat_screen(0);
    for (int p = 1; p < n; ++p) m.update(pad(0xF, p, PAD_CROSS));
    m.update(pad(0xF, 0, PAD_START));
}
static void fit_pages(Menu &m) {
    m.set_hub(play_ui::create("test"));
    m.set_screens(menu_screens::create());
    m.set_race_pages(race_screens::create());
    m.set_online(online_screens::create());
}
static ImDrawList *canvas() {
    static ImDrawListSharedData shared;
    if (shared.CircleSegmentMaxError <= 0) {   // the real frame sets these; without them round corners divide by zero, which stops x86
        shared.CurveTessellationTol = 1.25f;
        shared.SetCircleTessellationMaxError(0.30f);
    }
    static ImDrawList list(&shared);
    list._ResetForNewFrame();
    list.PushClipRectFullScreen();
    return &list;
}
// What the page shows now, drawn as the game draws it.
static std::vector<HubPage::Spot> look(Menu &m, float w = 1920, float h = 1080) {
    HubPage *page = m.hub();
    if (!page) return {};
    for (int i = 0; i < 1000 && !crisp::ready(); ++i) {  // the letters are made on another thread at the first start
        page->draw(canvas(), {w, h, Glyphs::Xbox, m.cfg().menu_pad, 1, false, true}, m);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    page_kit::pass(1);
    page->draw(canvas(), {w, h, Glyphs::Xbox, m.cfg().menu_pad, float(m.cfg().text_size) / 100, m.cfg().high_contrast, true}, m);
    page_kit::pass(1);
    page->draw(canvas(), {w, h, Glyphs::Xbox, m.cfg().menu_pad, float(m.cfg().text_size) / 100, m.cfg().high_contrast, true}, m);
    return page->spots();
}
static const HubPage::Spot *spot(const std::vector<HubPage::Spot> &all, const std::string &id) {
    for (const auto &s : all) if (s.id == id) return &s;
    return nullptr;
}
static bool shows(Menu &m, const std::string &id) { const auto all = look(m); return spot(all, id) != nullptr; }
static std::string words(Menu &m, const std::string &id) { const auto all = look(m); const auto *s = spot(all, id); return s ? s->label : ""; }
// Moves to it the way a player does: looks where it is and pushes that way, or searches the page when it is out of view.
static bool go(Menu &m, const std::string &id) {
    const auto nudge = [&](int dx, int dy) {
        const auto was = look(m);
        Input in; in.dx = dx; in.dy = dy; m.update(in);
        const auto now = look(m);
        for (size_t i = 0; i < was.size() && i < now.size(); ++i) if (was[i].id != now[i].id || was[i].selected != now[i].selected) return true;
        return was.size() != now.size();
    };
    std::set<std::pair<std::string, int>> tried;
    for (int i = 0; i < 160; ++i) {
        const auto all = look(m);
        const auto *to = spot(all, id);
        if (to && to->selected) return true;
        const HubPage::Spot *at = nullptr;
        for (const auto &s : all) if (s.selected) at = &s;
        if (!to || !at) { if (!nudge(0, i / 40 % 2 ? -1 : 1)) nudge(i / 40 % 2 ? -1 : 1, 0); continue; }
        const float x = to->x + to->w / 2 - at->x - at->w / 2, y = to->y + to->h / 2 - at->y - at->h / 2;
        const int dx = std::abs(x) > std::min(to->w, at->w) / 2 ? (x > 0 ? 1 : -1) : 0, dy = std::abs(y) > std::min(to->h, at->h) / 2 ? (y > 0 ? 1 : -1) : 0;
        const auto fresh = [&](int d) { return d && tried.insert({at->id, d}).second; };  // the same push from the same place never helps twice
        const int go_x = fresh(dx) ? dx : 0, go_y = go_x ? 0 : fresh(dy * 2) ? dy : 0;
        if (!go_x && !go_y) { if (tried.size() > 40) break; tried.insert({"", i}); nudge(i % 2 ? 1 : 0, i % 2 ? 0 : 1); continue; }
        nudge(go_x, go_y);
    }
    std::fprintf(stderr, "not reached: %s; on the page:", id.c_str());
    for (const auto &s : look(m)) std::fprintf(stderr, " %s%s", s.selected ? "*" : "", s.id.c_str());
    std::fprintf(stderr, "\n");
    ++failures;
    return false;
}
static Effects push(Menu &m) { look(m); Input in; in.accept = true; return m.update(in); }
static Effects press(Menu &m, const std::string &id) { return go(m, id) ? push(m) : Effects{}; }
static Effects turn(Menu &m, const std::string &id, int by) { if (!go(m, id)) return {}; Input in; in.section = by; return m.update(in); }
static Effects back(Menu &m) { look(m); Input in; in.back = true; return m.update(in); }
static Effects click(Menu &m, const std::string &id) {
    const auto all = look(m);
    const auto *s = spot(all, id);
    CHECK(s);
    if (!s) return {};
    Input in; in.click = in.mouse_moved = in.mouse_down = true; in.mx = s->x + s->w * 0.3f; in.my = s->y + s->h * 0.5f;
    return m.update(in);
}
// Answers the open question. Every question opens on the safe answer, so 0 has to be moved to as well.
static Effects answer(Menu &m, int option) {
    const std::string want = "option:" + std::to_string(option);
    for (int i = 0; i < 12; ++i) {
        const auto all = look(m);
        const auto *s = spot(all, want);
        if (s && s->selected) return push(m);
        Input in; in.dx = 1; m.update(in);
        const auto after = look(m);
        if (const auto *t = spot(after, want); t && t->selected) return push(m);
        in = none(); in.dy = 1; m.update(in);
    }
    std::fprintf(stderr, "no answer %d\n", option);
    ++failures;
    return {};
}
static bool asking(Menu &m) { return shows(m, "option:0"); }
// Y asks before a page goes back to how it came; the first answer keeps it.
static Effects reset_page(Menu &m) { look(m); Input in; in.reset = true; m.update(in); CHECK(asking(m)); return answer(m, 1); }
static bool has(const std::vector<std::string> &v, const char *id) { return std::find(v.begin(), v.end(), id) != v.end(); }
static std::string rule(Menu &m, int part, const char *id) { for (const auto &r : m.rules(part)) if (r.id == id) return r.value.empty() ? "-" : r.value; return ""; }

int main() {
    ImGui::CreateContext();
    namespace fs = std::filesystem;
    Input in;
    Effects fx;
    const Config untouched;
    Config cfg;
    cfg.first_run_done = true;  // past the first start (tested on its own)
    Menu m(cfg);
    fit_pages(m);
    m.open();
    // The top strip: L1/R1 step HOME CAREER QUICK-RACE MULTIPLAYER MODS SETTINGS CHEATS and wrap.
    CHECK(m.tab() == Tab::Play && m.nav_index() == 0);
    m.step_nav(-1);
    CHECK(m.tab() == Tab::Cheats && m.nav_index() == 6);
    m.step_nav(-1);
    CHECK(m.nav_index() == 5);
    m.step_nav(1); m.step_nav(1);
    CHECK(m.tab() == Tab::Play && m.nav_index() == 0);
    in = none(); in.next_tab = true; fx = m.update(in);
    CHECK(m.nav_index() == 1 && m.session_kind() == Session::Career);

    // Picture: nothing about render scale, shape or look; the new size is tried first and goes back by itself or on request.
    HostInfo sizes;
    sizes.resolutions = {{1280, 720}, {1920, 1080}, {2560, 1440}};
    m.set_host(sizes);
    m.set_tab(Tab::Graphics);
    for (const char *id : {"scale", "aspect", "plume_look", "modern", "m_shadows", "unified_fe"}) CHECK(!shows(m, id));
    CHECK(shows(m, "resolution") && shows(m, "vsync") && shows(m, "fov") && shows(m, "detail"));
    cfg.width = 1920; cfg.height = 1080;
    press(m, "resolution");
    CHECK(asking(m) && cfg.width == 1920);
    fx = answer(m, 0);
    CHECK(cfg.width == 1280 && cfg.height == 720 && fx.resolution && fx.save && cfg.resolution_explicit && cfg.aspect == "display" && cfg.render_scale == 0);
    CHECK(asking(m));  // keep it?
    fx = back(m);
    CHECK(cfg.width == 1920 && cfg.height == 1080 && fx.resolution && !fx.close && !asking(m));
    press(m, "resolution"); answer(m, 0); answer(m, 0);
    CHECK(cfg.width == 1280 && !asking(m));
    // a change of page while it is asked puts the old size back
    press(m, "resolution"); answer(m, 2);
    CHECK(cfg.width == 2560);
    const bool sync_was = cfg.vsync;
    back(m);
    CHECK(cfg.width == 1280);
    fx = press(m, "vsync");
    CHECK(cfg.vsync != sync_was && fx.vsync && fx.save);
    const bool full_was = cfg.fullscreen;
    fx = press(m, "fullscreen");
    CHECK(cfg.fullscreen != full_was && fx.fullscreen);
    CHECK(cfg.fov == 75);
    turn(m, "fov", 1);
    CHECK(cfg.fov == 80);
    for (int i = 0; i < 20; ++i) turn(m, "fov", 1);
    CHECK(cfg.fov == 120);
    for (int i = 0; i < 20; ++i) turn(m, "fov", -1);
    CHECK(cfg.fov == 60);
    std::set<std::string> details;
    for (int i = 0; i < 3; ++i) { fx = turn(m, "detail", i == 2 ? -1 : 1); CHECK(fx.save); details.insert(cfg.detail); }
    for (int i = 0; i < 3; ++i) { turn(m, "detail", -1); details.insert(cfg.detail); }
    CHECK(details == (std::set<std::string>{"original", "high", "maximum"}));
    // Y asks first; the safe answer and Back leave everything as it is
    const auto wide_view = cfg.fov;
    look(m); in = none(); in.reset = true; m.update(in);
    CHECK(asking(m) && cfg.fov == wide_view);
    push(m);
    CHECK(!asking(m) && cfg.fov == wide_view);
    in = none(); in.reset = true; m.update(in);
    fx = back(m);
    CHECK(!asking(m) && cfg.fov == wide_view && !fx.save && !fx.close);
    fx = reset_page(m);
    CHECK(cfg.vsync == Config().vsync && cfg.fullscreen == Config().fullscreen && cfg.aspect == "display" && cfg.fov == 75 && cfg.detail == Config().detail && cfg.render_scale == 0);
    CHECK(fx.vsync && fx.fullscreen && fx.save && cfg.width == 1280);  // the size of the screen has no factory value

    // Sound: steps of 5 that stop at both ends, each by itself, and a bar that follows the mouse
    m.set_tab(Tab::Settings);
    in = none(); in.prev_tab = true;
    for (int i = 0; i < 7 && !shows(m, "sfxvolume"); ++i) m.update(in);
    CHECK(shows(m, "sfxvolume"));
    CHECK(cfg.menu_music_volume == 10 && cfg.music_volume == 100 && cfg.engine_volume == 100 && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);
    fx = turn(m, "volume", 1);
    CHECK(cfg.volume == 100);
    fx = turn(m, "volume", -1);
    CHECK(cfg.volume == 95 && fx.audio && m.dirty());
    for (int i = 0; i < 3; ++i) turn(m, "menumusicvolume", -1);
    CHECK(cfg.menu_music_volume == 0 && words(m, "menumusicvolume").find("0%") != std::string::npos);
    fx = turn(m, "menumusicvolume", 1);
    CHECK(cfg.menu_music_volume == 5 && fx.audio && cfg.music_volume == 100);
    fx = turn(m, "enginevolume", -1);
    CHECK(cfg.engine_volume == 95 && fx.audio && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);
    for (int i = 0; i < 12; ++i) turn(m, "sfxvolume", -1);
    CHECK(cfg.sfx_volume == 40 && cfg.engine_volume == 95 && cfg.announcer_volume == 100);
    for (int i = 0; i < 25; ++i) turn(m, "announcervolume", -1);
    CHECK(cfg.announcer_volume == 0 && cfg.engine_volume == 95 && cfg.sfx_volume == 40 && cfg.music_volume == 100);
    CHECK(cfg.voice_volume == 100 && cfg.lower_game_during_voice);
    for (int i = 0; i < 25; ++i) turn(m, "voicevolume", -1);
    CHECK(cfg.voice_volume == 0 && cfg.volume == 95 && cfg.music_volume == 100);
    for (int i = 0; i < 45; ++i) turn(m, "voicevolume", 1);
    CHECK(cfg.voice_volume == 200);
    press(m, "voicefocus");
    CHECK(!cfg.lower_game_during_voice && cfg.voice_volume == 200);
    Config heard = cfg;
    fx = reset_page(m);
    CHECK(fx.audio && cfg.voice_volume == 100 && cfg.lower_game_during_voice && cfg.volume == 100 && cfg.menu_music_volume == 10 && cfg.engine_volume == 100 && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);

    // Controls: a key is waited for, Esc leaves it; two seats swap; sticks shape
    m.set_tab(Tab::Inputs);
    press(m, "port1");
    CHECK(asking(m));
    fx = answer(m, 2);  // players 1, 3, 4
    CHECK(fx.port_swaps.size() == 1 && fx.port_swaps[0] == std::make_pair(1, 3));
    press(m, "keysmap");
    {
        const auto keys = look(m);
        CHECK(keys.size() >= 12);
        // Verify BUG-02 defaults: Brake/reverse = S,Down; Reverse = R (untied from C); Change view = C;
        // Shoot chicken = F and Turbo = Shift (distinct actions).
        CHECK(cfg.keys[KEY_CROSS] == "W,Up" && cfg.keys[KEY_SQUARE] == "S,Down");
        CHECK(cfg.keys[KEY_CIRCLE] == "R" && cfg.keys[KEY_TRIANGLE] == "C");
        CHECK(cfg.keys[KEY_L2] == "F" && cfg.turbo_keys == "Shift");

        const std::string first = keys.empty() ? "" : keys[0].id;
        const Config was = cfg;
        press(m, first);
        CHECK(m.rebinding() >= 0);
        in = none(); in.key = 0x1B; in.back = true; m.update(in);
        CHECK(m.rebinding() < 0 && std::equal(std::begin(was.keys), std::end(was.keys), std::begin(cfg.keys)) && m.tab() == Tab::Inputs);
        press(m, first);
        in = none(); in.key = 'J'; fx = m.update(in);
        int changed = 0;
        for (size_t k = 0; k < std::size(cfg.keys); ++k) changed += cfg.keys[k] != was.keys[k];
        CHECK(fx.keys && m.rebinding() < 0 && changed >= 1 && std::find(std::begin(cfg.keys), std::end(cfg.keys), "J") != std::end(cfg.keys));

        // Explicitly rebind Gas ("k4") to 'I' as well, plus conflict swap & persistence:
        // rebinding Reverse ("k5", currently "R") onto Change view's key ('C') swaps Change view to "R"
        // so neither action is ever left disabled, and persists across config_save/load.
        press(m, "k4");
        in = none(); in.key = 'I'; fx = m.update(in);
        CHECK(fx.keys && fx.save && cfg.keys[KEY_CROSS] == "I");
        press(m, "k5");
        in = none(); in.key = 'C'; fx = m.update(in);
        CHECK(fx.keys && fx.save && cfg.keys[KEY_CIRCLE] == "C" && cfg.keys[KEY_TRIANGLE] == "R");

        // Rebind Turbo ("k16") to 'V' and Shoot chicken ("k10") to 'G', verify persistence across restart
        press(m, "k16");
        in = none(); in.key = 'V'; m.update(in);
        press(m, "k10");
        in = none(); in.key = 'G'; m.update(in);
        CHECK(cfg.turbo_keys == "V" && cfg.keys[KEY_L2] == "G");

        const fs::path ini_tmp = fs::temp_directory_path() / "eod_bug01_bug02_remap_test.ini";
        CHECK(config_save(ini_tmp.string(), cfg));
        Config reloaded;
        CHECK(config_load(ini_tmp.string(), reloaded));
        CHECK(reloaded.keys[KEY_CROSS] == "I" && reloaded.keys[KEY_SQUARE] == "J" &&
              reloaded.keys[KEY_CIRCLE] == "C" && reloaded.keys[KEY_TRIANGLE] == "R");
        CHECK(reloaded.turbo_keys == "V" && reloaded.keys[KEY_L2] == "G");
        fs::remove(ini_tmp);

        reset_page(m);
        CHECK(std::equal(std::begin(cfg.keys), std::end(cfg.keys), std::begin(untouched.keys)) && cfg.turbo_keys == untouched.turbo_keys);
        back(m);
    }
    press(m, "sticks");
    turn(m, "curve", 1);
    CHECK(cfg.stick_curve[0] == 110 && cfg.stick_curve[1] == 100);
    reset_page(m);
    CHECK(cfg.stick_curve[0] == 100);
    back(m);
    CHECK(shows(m, "sticks"));

    // Help: write down everything, and the folders
    m.set_tab(Tab::Settings);
    in = none(); in.next_tab = true;
    for (int i = 0; i < 7 && !shows(m, "verbose_logging"); ++i) m.update(in);
    CHECK(shows(m, "verbose_logging") && shows(m, "log_path") && shows(m, "crash_dir") && !cfg.verbose_logging);
    fx = press(m, "verbose_logging");
    CHECK(cfg.verbose_logging && fx.verbose_logging && m.dirty());
    press(m, "verbose_logging");
    CHECK(!cfg.verbose_logging);

    // Cheats have a place of their own and are saved; mods never hold them.
    const fs::path root = fs::temp_directory_path() / "eod_frontend_mods_test";
    fs::remove_all(root);
    fs::create_directories(root);
    m.set_tab(Tab::Cheats);
    CHECK(std::string(tab_name(Tab::Cheats)) == "CHEATS");
    const std::string turbo = "prize:" + std::to_string(mutator::FB_TURBO), chickens = "prize:" + std::to_string(mutator::FB_CHICKEN_STRAIGHT);
    CHECK(shows(m, turbo) && shows(m, chickens) && shows(m, "invincible") && !shows(m, "cu_money"));
    press(m, chickens); press(m, turbo);
    in = none(); in.next_tab = true; m.update(in);
    CHECK(m.nav_index() == 6);
    for (const char *id : {"unlock", "career_cheats", "cu_money", "cu_rank", "cu_open", "cu_cars", "cu_swap", "cu_kill"}) CHECK(shows(m, id));
    {   // every cheat is off until the player switches it on
        const Config d;
        CHECK(!d.unlock_all && !d.career_cheats && !d.career_money && !d.career_rank && !d.career_open && !d.career_all_cars && !d.career_free_swap && !d.career_killable &&
              !d.cheat_turbo && !d.cheat_chickens && !d.cheat_invincible && !d.feat_prizes);
    }
    for (Config *c : {&cfg, &heard}) c->career_money = c->career_rank = c->career_open = c->career_all_cars = c->career_free_swap = c->career_killable = true;
    m.clear_dirty();
    press(m, "cu_money"); CHECK(m.dirty());
    press(m, "cu_swap"); press(m, "cu_kill");
    CHECK(!cfg.career_money && !cfg.career_free_swap && !cfg.career_killable && cfg.career_rank && cfg.career_open && cfg.cheat_chickens && cfg.cheat_turbo && m.dirty());
    {
        heard.career_money = heard.career_free_swap = heard.career_killable = false;
        heard.cheat_chickens = heard.cheat_turbo = true;
        const std::string ini = (root / "eod.ini").string();
        CHECK(config_save(ini, heard));
        Config loaded;
        CHECK(config_load(ini, loaded) && !loaded.career_money && !loaded.career_free_swap && !loaded.career_killable && loaded.career_rank && loaded.career_open && loaded.career_all_cars &&
              loaded.cheat_chickens && loaded.cheat_turbo);
        CHECK(loaded.voice_volume == 200 && !loaded.lower_game_during_voice && loaded.menu_music_volume == 5 && loaded.music_volume == 100 && loaded.engine_volume == 95 && loaded.sfx_volume == 40 && loaded.announcer_volume == 0);
        std::ofstream(root / "old.ini") << "[Audio]\nMusicVolume=35\nVolume=70\n";
        Config old;
        CHECK(config_load((root / "old.ini").string(), old));
        CHECK(old.voice_volume == 100 && old.lower_game_during_voice && old.menu_music_volume == 10 && old.music_volume == 35 && old.engine_volume == 100 && old.sfx_volume == 100 && old.announcer_volume == 100 && old.volume == 70);
    }
    fx = reset_page(m);
    CHECK(fx.save && !cfg.career_money && !cfg.career_rank && !cfg.career_open && !cfg.career_all_cars && !cfg.career_free_swap && !cfg.career_killable && !cfg.cheat_chickens && !cfg.cheat_turbo);

    // Mod settings over a real library (legacy folders convert on open)
    fs::create_directories(root / "a_music");
    fs::create_directories(root / "b_car");
    fs::create_directories(root / "c_track");
    std::ofstream(root / "a_music" / "mod.json") << "{\"name\": \"Loud Music\", \"version\": \"1.2\", \"kind\": \"music\"}";
    std::ofstream(root / "b_car" / "mod.json") << "{\"name\": \"Iron Beast\", \"kind\": \"car\", \"author\": \"Tester\"}";
    std::ofstream(root / "c_track" / "mod.json") << "{\"name\": \"Dirt Bowl\", \"kind\": \"track\"}";
    {
        struct Place : Page {  // the Workshop, which opens Mod settings
            bool open_settings = false;
            void enter(int) override {}
            Go update(const Input &, Sound &, bool) override { return std::exchange(open_settings, false) ? Go::Settings : Go::Stay; }
            void draw(ImDrawList *, const Frame &) override {}
            void prepare(const Frame &) override {}
            const std::string &track() const override { static const std::string none; return none; }
        };
        auto place = std::make_unique<Place>();
        Place *shop = place.get();
        m.set_workshop(std::move(place));
        std::string err;
        eod::mods::Library lib(root);
        CHECK(lib.open(err) && lib.list().size() == 3);
        eod::mods::Worker worker(lib);
        HostInfo h; h.mods_root = root.string();
        m.set_host(h);
        m.mod_manager().bind(&lib, &worker);
        m.set_tab(Tab::Mods);
        m.update(none());
        CHECK(m.workshop() && !m.mod_settings() && !m.hub());
        shop->open_settings = true;
        m.update(none());
        CHECK(m.mod_settings() && !m.workshop());
        for (const char *id : {"cu_money", "turbo", "chickens", "unlock"}) CHECK(!shows(m, id));
        CHECK(shows(m, "use_local") && shows(m, "allow_gameplay") && shows(m, "import") && shows(m, "export"));
        fx = press(m, "use_local");
        CHECK(fx.remount_mods && !lib.use_local());
        press(m, "use_local");
        CHECK(lib.use_local());
        // the top one wins: the list is the load order upside down, and a mod keeps the choice as it moves
        const std::string top = lib.list().back().m.id, below = lib.list()[1].m.id;
        fx = turn(m, "mod:" + top, 1);
        CHECK(fx.remount_mods && lib.list()[1].m.id == top && lib.list().back().m.id == below);
        { const auto now = look(m); const auto *s = spot(now, "mod:" + top); CHECK(s && s->selected); }
        turn(m, "mod:" + top, -1);
        CHECK(lib.list().back().m.id == top);
        fx = turn(m, "mod:" + top, -1);  // already the top one
        CHECK(!fx.remount_mods && lib.list().back().m.id == top);
        // off and on, kept by the library itself
        std::string beast;
        for (const auto &x : lib.list()) if (x.m.title == "Iron Beast") beast = x.m.id;
        press(m, "mod:" + beast);
        fx = answer(m, 1);
        const auto on = [&](const std::string &id) { for (const auto &x : lib.list()) if (x.m.id == id) return x.enabled; return false; };
        CHECK(fx.remount_mods && !on(beast));
        { eod::mods::Library again(root); CHECK(again.open(err)); for (const auto &x : again.list()) if (x.m.id == beast) CHECK(!x.enabled); }
        press(m, "mod:" + beast); answer(m, 1);
        CHECK(on(beast));
        bool car = false;
        for (const auto &e : m.mod_manager().enabled_mods()) car |= e.first == "Iron Beast" && e.second == eod::mods::Kind::Car;
        CHECK(car);
        // removing asks first, and opens on Keep; Back keeps too
        std::string music;
        for (const auto &x : lib.list()) if (x.m.title == "Loud Music") music = x.m.id;
        press(m, "mod:" + music); answer(m, 3);
        CHECK(asking(m));
        back(m);
        CHECK(lib.list().size() == 3 && m.mod_settings());
        press(m, "mod:" + music); answer(m, 3); push(m);
        CHECK(lib.list().size() == 3);
        press(m, "mod:" + music); answer(m, 3);
        fx = answer(m, 1);
        CHECK(fx.remount_mods);
        for (int i = 0; i < 200 && !worker.idle(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
        CHECK(lib.list().size() == 2);
        // the added car is in Quick Race's cars, beside the game's own
        m.set_tab(Tab::Play);
        for (auto kind : {Session::Solo, Session::SplitScreen}) {
            m.set_session_kind(kind);
            m.set_sub_screen(Sub::CarBrowser);
            m.set_browser_category(0);
            bool own = false, added = false, beast_car = false;
            for (const auto &it : m.browser_items()) { own |= it.is_car && !it.is_modded && !it.is_trailer; added |= it.is_modded; beast_car |= it.id == "car:Iron Beast"; }
            CHECK(own && added && beast_car);
            m.set_sub_screen(Sub::ModeBrowser);
            m.set_browser_category(0);
            bool original = false, party = false;
            for (const auto &it : m.browser_items()) { original |= it.id.compare(0, 7, "retail:") == 0; party |= it.id.compare(0, 7, "preset:") == 0; }
            CHECK(original && party);
            m.set_sub_screen(Sub::None);
        }
        // online the host's mods are in use, and the page says so without locking anything away
        m.set_tab(Tab::Mods);
        CHECK(!m.mod_settings());
        m.update(none());
        shop->open_settings = true;
        m.update(none());
        fx = back(m);
        CHECK(!m.mod_settings() && !fx.close && m.tab() == Tab::Mods);
        // a library that did not open: the page still works and says why nothing can be changed
        eod::mods::Library closed(root / "never_opened");
        m.mod_manager().bind(&closed, &worker);
        shop->open_settings = true;
        m.update(none());
        CHECK(shows(m, "use_local") && shows(m, "nomods"));
        fx = press(m, "use_local");
        CHECK(!fx.remount_mods);
        m.mod_manager().bind(nullptr, nullptr);
        worker.shutdown();
        m.set_workshop(nullptr);
    }
    fs::remove_all(root);

    // Split-screen seats: "Press A to join" state machine with fake pads
    {
        SeatJoin sj;
        std::string toast;
        sj.open(2);  // the pad on port 3 opened the screen: it is Player 1
        CHECK(sj.joined() == 1 && sj.seats()[0].device == 2 && !sj.can_start());
        SeatFrame f;
        for (bool &c : f.connected) c = true;
        auto press = [&](int port, uint16_t b) { SeatFrame g = f; g.pressed[port] = b; return sj.update(g, toast); };
        CHECK(press(2, PAD_START) == SeatJoin::Result::Refused && !toast.empty());  // one player cannot start
        CHECK(press(0, PAD_CROSS) == SeatJoin::Result::Joined && sj.seats()[1].device == 0);
        CHECK(press(0, PAD_CROSS) == SeatJoin::Result::None);  // already seated: no second seat
        SeatFrame kb = f; kb.kb_accept = true;
        CHECK(sj.update(kb, toast) == SeatJoin::Result::Refused);  // the keyboard is Player 1 or 2 only
        CHECK(press(3, PAD_CROSS) == SeatJoin::Result::Joined && sj.seats()[2].device == 3);
        CHECK(press(0, PAD_CIRCLE) == SeatJoin::Result::Left && sj.seats()[1].joined == false);  // B leaves
        kb = f; kb.kb_accept = true;
        CHECK(sj.update(kb, toast) == SeatJoin::Result::Joined && sj.seats()[1].device == kKeyboardDevice);  // fills the gap
        CHECK(press(1, PAD_CROSS) == SeatJoin::Result::Joined && sj.seats()[3].device == 1);
        CHECK(press(0, PAD_CROSS) == SeatJoin::Result::Refused);  // four seats taken
        // unplugging a seated pad frees its seat with a notice
        SeatFrame un = f; un.connected[3] = false;
        CHECK(sj.update(un, toast) == SeatJoin::Result::Dropped && toast == "Player 3 controller disconnected" && sj.joined() == 3);
        CHECK(sj.devices_in_order() == (std::vector<int>{2, kKeyboardDevice, 1}));
        CHECK(press(2, PAD_START) == SeatJoin::Result::Start);
        // seat i drives port i: port 2 -> 0 (swap 0,2), then port 1 (now at 1? no: device 1 stays) -> 2
        const auto swaps = port_swaps_for(sj.devices_in_order());
        int at[4] = {0, 1, 2, 3};
        for (auto [a, c] : swaps) std::swap(at[a], at[c]);
        CHECK(at[0] == 2 && at[2] == 1);
        CHECK(port_swaps_for({0, 1}).empty());
        // B from an unseated pad leaves the screen
        sj.open(0);
        CHECK(press(1, PAD_CIRCLE) == SeatJoin::Result::Exit);
        CHECK(friendly_device_name("DualSense Wireless Controller", false) == "DualSense" &&
              friendly_device_name("Controller (XBOX 360 For Windows)", true) == "Xbox controller" &&
              friendly_device_name("Keyboard", false) == "Keyboard" && friendly_device_name("", false).empty());

        // the Menu: Split-Screen opens the seat screen; Start commits; the launch binds the pads
        Config scfg;
        scfg.first_run_done = true;
        Menu sm(scfg);
        fit_pages(sm);
        auto snet = std::make_shared<FakeNet>();
        sm.set_network(snet);
        sm.set_tab(Tab::Play);
        sm.set_session_kind(Session::Solo);
        sm.update(pad(0xF, 1, PAD_RIGHT));  // pad 2 was used last
        sm.press("seat_setup", fx);
        CHECK(sm.seat_screen_open() && sm.seat_join().seats()[0].device == 1);
        sm.update(pad(0xF, 3, PAD_CROSS));
        sm.update(pad(0xF, 1, PAD_START));
        CHECK(!sm.seat_screen_open() && sm.split_players() == 2 && sm.seat_devices() == (std::vector<int>{1, 3}));
        CHECK(words(sm, "players").find("2 players") != std::string::npos);
        Effects launch;
        sm.press("launch_split", launch);
        CHECK(snet->got.back().transition.humans == 2 && launch.close);
        int at2[4] = {0, 1, 2, 3};
        for (auto [x1, x2] : launch.port_swaps) std::swap(at2[x1], at2[x2]);
        CHECK(at2[0] == 1 && at2[1] == 3 && sm.split_seats()[0].pad_port == 0 && sm.split_seats()[1].pad_port == 1);
        // mid-match: player 2's pad unplugs -> the menu opens with a notice; A on a spare pad takes over
        Effects w = sm.watch_match(pad(0xF), true);
        CHECK(!w.open && sm.lost_seat() < 0);
        w = sm.watch_match(pad(0xD), true);
        CHECK(w.open && sm.lost_seat() == 1 && sm.toast() == "Player 2 controller disconnected");
        CHECK(shows(sm, "wait") && shows(sm, "without"));
        sm.update(pad(0xD));
        CHECK(sm.lost_seat() == 1);  // the menu waits
        w = sm.watch_match(pad(0xD, 2, PAD_CROSS), true);
        CHECK(w.close && w.port_swaps.size() == 1 && w.port_swaps[0] == std::make_pair(1, 2) && sm.lost_seat() < 0);
        // reconnecting the same pad resumes on its own
        w = sm.watch_match(pad(0xE), true);
        CHECK(w.open && sm.lost_seat() == 0);
        w = sm.watch_match(pad(0xF), true);
        CHECK(w.close && sm.lost_seat() < 0);
        // a Solo launch stops the watch
        sm.set_session_kind(Session::Solo);
        sm.press("launch_solo", launch);
        CHECK(!sm.watch_match(pad(0x0), true).open);
    }

    // Quick Race: every mode shows its own numbers, and the launch carries what was picked
    {
        Config c; c.first_run_done = true;
        Menu hub(c);
        fit_pages(hub);
        auto net = std::make_shared<FakeNet>();
        hub.set_network(net);
        hub.open();
        CHECK(hub.nav_index() == 0 && hub.home_hub_open());
        net->snap.retail_tracks = {"Anoka", "Woodly"};
        net->snap.retail_track_events = {{"Battle", "Figure-8", "Downtown", "Gauntlet"}, {"No-Rules Race", "Battle"}};
        net->snap.retail_track_event_types = {{0x18000224u, 0x01002105u, 0x00000022u, 0x00000014u}, {0x00002110u, 0x18000224u}};
        hub.select_home_nav(2);
        CHECK(hub.nav_index() == 2);
        const auto only = [&](std::vector<std::string> want) { auto got = hub.goals(); std::sort(got.begin(), got.end()); std::sort(want.begin(), want.end()); return got == want; };
        const auto pick_mode = [&](const std::string &name) {
            hub.press("open_mode_browser", fx);
            CHECK(hub.sub_screen() == Sub::ModeBrowser);
            hub.set_browser_category(1);
            press(hub, "retail:" + name);
            CHECK(hub.sub_screen() == Sub::None && hub.offline_event() == name);
        };
        CHECK(hub.offline_event() == "Battle" && only({"play_kills"}));
        pick_mode("Figure-8"); CHECK(only({"play_laps"}));
        pick_mode("No-Rules Race"); CHECK(only({"play_laps"}));
        pick_mode("Downtown"); CHECK(only({"play_flags", "play_time"}));
        pick_mode("Gauntlet"); CHECK(only({"play_laps", "play_targets"}));
        CHECK(shows(hub, "play_laps") && shows(hub, "play_targets") && !shows(hub, "play_kills") && !shows(hub, "play_flags"));
        CHECK(hub.race_numbers().rules.targets == 0);
        turn(hub, "play_targets", 1); CHECK(hub.race_numbers().rules.targets == match_rules::step_targets(0, 1));
        turn(hub, "play_targets", 1); CHECK(hub.race_numbers().rules.targets == 2);
        hub.set_field_car("hunted_car", 505); hub.set_field_car("other_car", 14);
        CHECK(hub.race_numbers().rules.hunted_car == 505 && hub.race_numbers().rules.other_car == 14);
        hub.pick_field_car("other_car"); CHECK(hub.sub_screen() == Sub::CarBrowser && hub.car_browser_for() == "other_car");
        hub.press("rules_back", fx); CHECK(hub.sub_screen() == Sub::None && hub.car_browser_for().empty());
        Effects go_fx;
        hub.press("launch_solo", go_fx);
        CHECK(go_fx.close && net->got.back().kind == CK::LaunchTransition);
        const auto first = net->got.back().transition;
        CHECK(first.target == 3 && first.humans == 1 && first.ai_bots == -1 && first.rules.targets == 2);
        // computer drivers: from the usual number down goes round to a full grid
        const int fill = int(battle_layout::kMaxCars) - 1;
        turn(hub, "play_ai", -1);
        CHECK(hub.offline_ai_bots() == fill);
        hub.press("launch_solo", go_fx);
        CHECK(net->got.back().transition.ai_bots == fill);
        turn(hub, "play_ai", 1);
        CHECK(hub.offline_ai_bots() == -1);
        turn(hub, "play_laps", -1); CHECK(hub.offline_laps() == 50);
        turn(hub, "play_laps", 1); CHECK(hub.offline_laps() == -1);
        // how good they drive: five steps, kept in the settings
        CHECK(c.ai_difficulty == 2 && words(hub, "drivers").find("Pro") != std::string::npos);
        turn(hub, "drivers", 1); CHECK(c.ai_difficulty == 3);
        for (int i = 0; i < 8; ++i) turn(hub, "drivers", 1);
        CHECK(c.ai_difficulty >= 1 && c.ai_difficulty <= 5);
        // four players
        hub.set_session_kind(Session::SplitScreen);
        join_players(hub, 4);
        CHECK(hub.split_players() == 4);
        hub.press("launch_split", go_fx);
        CHECK(net->got.back().transition.target == 4 && net->got.back().transition.humans == 4);
        // plain words on both set-ups
        for (auto kind : {Session::Solo, Session::SplitScreen}) {
            hub.set_session_kind(kind);
            if (kind == Session::SplitScreen) join_players(hub, 3);
            for (const auto &s : look(hub)) {
                std::string t = s.label;
                for (char &ch : t) ch = char(tolower((unsigned char)ch));
                for (const char *no : {"chassis", "strip", "4-seat", "couch", "multitap", "classic ps2", "retail", "vanilla"}) CHECK(t.find(no) == std::string::npos);
            }
        }
        // Career
        hub.drive_career(3, false);
        CHECK(net->got.back().transition.target == 2 && net->got.back().transition.career_place == 3 && !net->got.back().transition.new_career && hub.career_warp_index() == 3);

        // Custom rules: each mode has its own, chickens only where there are weapons
        hub.set_session_kind(Session::Solo);
        pick_mode("Battle");
        hub.press("open_rules_drawer", fx);
        CHECK(hub.sub_screen() == Sub::RulesDrawer);
        hub.step("draft_preset", 1, fx);
        CHECK(hub.mutator_draft().preset_id == 2 && !hub.mutator_draft().uses_weapons && !rule(hub, 0, "draft_fuse").empty() && rule(hub, 0, "draft_storm_r").empty() && rule(hub, 0, "draft_fiesta").empty());
        CHECK(net->got.back().kind == CK::UpdateMutatorDraft);
        CHECK(rule(hub, 1, "draft_chickens").empty() && rule(hub, 1, "draft_chicken_reload").empty() && rule(hub, 1, "draft_chicken_force").empty());
        hub.step("draft_grav", 1, fx);
        CHECK(hub.mutator_draft().gravity_scale > 1.05f && net->got.back().kind == CK::UpdateMutatorDraft);
        CHECK(!look(hub).empty());
        hub.press("draft_save_json", fx);
        CHECK(net->got.back().kind == CK::SaveCustomGametype);
        hub.set_sub_screen(Sub::None);

        // the choosers
        net->snap.retail_tracks = {"Anoka", "HomeBase", "Woodly"};
        net->snap.custom_maps = {{"sky_arena.eodmap", "Sky Arena", "Anoka", "Tester"}};
        hub.press("open_mode_browser", fx);
        CHECK(hub.browser_category() == 0 && hub.browser_items().size() >= 6 && hub.browser_items()[0].featured);
        for (int cat = 1; cat <= 3; ++cat) { look(hub); in = none(); in.section = 1; hub.update(in); CHECK(hub.browser_category() == cat); }
        { const auto own = hub.browser_items(); CHECK(!own.empty() && own.back().is_save_new); press(hub, own.empty() ? "" : own.back().id); }
        CHECK(net->got.back().kind == CK::SaveCustomGametype);
        hub.press("open_map_browser", fx);
        CHECK(hub.sub_screen() == Sub::MapBrowser);
        hub.set_browser_category(2);
        { const auto maps = hub.browser_items(); CHECK(maps.size() == 1 && maps[0].is_custom_map); if (!maps.empty()) press(hub, maps[0].id); }
        CHECK(hub.sub_screen() == Sub::None && hub.offline_custom_map() == "sky_arena.eodmap");
        // a chooser never opens on the last one's category
        hub.set_sub_screen(Sub::CarBrowser);
        CHECK(hub.browser_items().size() >= 7);
        hub.set_browser_category(5);
        { const auto t = hub.browser_items(); CHECK(t.size() == 1 && t[0].is_trailer); }
        hub.set_browser_category(6);
        CHECK(hub.browser_items().size() == 2 && hub.browser_items()[0].is_modded);
        hub.set_sub_screen(Sub::MapBrowser);
        CHECK(hub.browser_category() == 0 && !hub.browser_items().empty());
        hub.set_sub_screen(Sub::None);
        // player 2's car leaves player 1's alone
        hub.set_session_kind(Session::SplitScreen);
        join_players(hub, 2);
        const std::string p1 = hub.split_seats()[0].car_model;
        press(hub, "seat1_car");
        CHECK(hub.sub_screen() == Sub::CarBrowser);
        hub.set_browser_category(6);
        press(hub, "car:Phantom");
        CHECK(hub.sub_screen() == Sub::None && hub.split_seats()[1].car_model == "Phantom" && hub.split_seats()[0].car_model == p1);
        // paints go round by the car's real number of them
        net->snap.car_catalog = {{"Cup Car", "MODDED", 4, 777, 3, false, true}, {"Top", "MIDSIZE", 1, 865, 2, false, false}};
        net->snap.retail_cars = {"Top"};
        hub.set_session_kind(Session::Solo);
        const auto take = [&](const char *seat_car, int category, const std::string &id) { hub.press(seat_car, fx); hub.set_browser_category(category); press(hub, id); };
        take("seat0_car", 6, "car:Cup Car");
        CHECK(hub.split_seats()[0].vehicle_num == 777 && hub.split_seats()[0].paint == 0);
        for (int i = 1; i <= 3; ++i) { turn(hub, "paint", 1); CHECK(hub.split_seats()[0].paint == i % 3 && hub.split_seats()[0].vehicle_num == 777 + uint32_t(i % 3)); }
        // the garage opens on the chosen seat's car
        take("seat0_car", 2, "car:Top");
        fx = press(hub, "garage");
        CHECK(fx.open_paint_shop && !fx.close && fx.garage_request.origin == native_garage::Origin::Solo && fx.garage_request.vehicle_id == 865 && fx.garage_request.car_stem == "Top");
        hub.set_session_kind(Session::SplitScreen);
        join_players(hub, 2);
        take("seat1_car", 2, "car:Top");
        fx = {}; hub.press("seat1_garage", fx);
        CHECK(fx.open_paint_shop && !fx.close && fx.garage_request.origin == native_garage::Origin::SplitScreen && fx.garage_request.seat == 1 && fx.garage_request.vehicle_id == 865 && fx.garage_request.input_port == 1);
    }

    // Back on Home never uncovers anything while nothing is being driven; over a race it goes back to it
    {
        Config c; c.first_run_done = true;
        Menu cm(c);
        fit_pages(cm);
        auto net = std::make_shared<FakeNet>();
        cm.set_network(net);
        net->snap.ee_state = 1;
        for (int nav = 0; nav < Menu::kNavCount; ++nav) {
            if (nav == 4) continue;  // the Workshop is tested with the mods
            cm.open();
            cm.select_home_nav(nav);
            for (int i = 0; i < 6; ++i) {
                look(cm);
                in = none(); in.back = i % 2 == 0; in.close = !in.back;
                CHECK(!cm.update(in).close && cm.hub());
            }
        }
        {   // Back on Home asks to quit, with Cancel first; Start does nothing
            cm.open(); cm.select_home_nav(0); look(cm);
            in = none(); in.close = true; cm.update(in);
            CHECK(!asking(cm));
            back(cm);
            CHECK(asking(cm) && !push(cm).quit && !asking(cm) && cm.home_hub_open());
            back(cm); back(cm);
            CHECK(!asking(cm) && !cm.update(none()).quit);
            back(cm);
            CHECK(answer(cm, 1).quit || cm.update(none()).quit);
        }
        {   // An Eve offers each mode once under its plain name, and Drive again keeps the track.
            const auto tracks = net->snap.retail_tracks; const auto events = net->snap.retail_track_events;
            net->snap.retail_tracks = {"Gilroy"};
            net->snap.retail_track_events = {{"Battle (1v1, humans only)", "Figure-8", "Battle (4 AI)", "Battle (8 AI)"}};
            CHECK((cm.events_on("Gilroy") == std::vector<std::string>{"Figure-8", "Battle"}));
            net->snap.retail_tracks = tracks; net->snap.retail_track_events = events;
            quick_eve::begin("Gilroy", {"Figure-8", "Battle"});
            {   // a driver keeps the name and the car of the first event
                unified_results::RaceResults r;
                r.entries = {{.place = 1, .slot = 3, .driver = "Bob Pool", .car = "Rocket"}};
                quick_eve::racing(); quick_eve::took(r);
                r.entries = {{.place = 1, .slot = 3, .driver = "Ted Finger", .car = "Bus"}};
                quick_eve::racing(); quick_eve::took(r); quick_eve::same_names(r);
                CHECK(r.entries[0].driver == "Bob Pool" && quick_eve::now().table[0].driver == "Bob Pool" && quick_eve::now().table[0].car == "Rocket");
            }
            quick_eve::again();
            quick_eve::skip(); quick_eve::skip();
            CHECK(quick_eve::over());
            quick_eve::again();
            CHECK(!quick_eve::over() && quick_eve::now().track == "Gilroy" && quick_eve::now().events.size() == 2);
            quick_eve::leave();
        }
        // Career: Pause has Save, the Paint Shop and the places; leaving asks, with Stay first
        net->snap.ee_state = 6;
        cm.set_quick_rail(true);
        CHECK(cm.quick_rail_open() && shows(cm, "resume") && shows(cm, "save") && shows(cm, "paint") && shows(cm, "leave"));
        for (int d : {1, -1}) { in = none(); (d > 0 ? in.next_tab : in.prev_tab) = true; cm.update(in); CHECK(cm.quick_rail_open() && cm.tab() == Tab::Play); }
        press(cm, "save");
        CHECK(net->got.back().kind == CK::CareerSaveNow);
        press(cm, "Garage");
        CHECK(net->got.back().kind == CK::CareerWarp && net->got.back().value == 4.0f && !cm.quick_rail_open());
        cm.set_quick_rail(true);
        fx = press(cm, "paint");
        CHECK(fx.open_paint_shop && !fx.close && fx.garage_request.origin == native_garage::Origin::Career);
        cm.open(); cm.set_quick_rail(true);
        size_t sent = net->got.size();
        press(cm, "leave");
        CHECK(asking(cm));
        push(cm);
        CHECK(net->got.size() == sent && cm.quick_rail_open());
        net->snap.career_save_ok = false;  // a failed save never leaves
        press(cm, "leave"); answer(cm, 1);
        CHECK(net->count(CK::LaunchTransition) == 0 && net->got.back().kind == CK::CareerSaveNow);
        cm.open(); cm.set_quick_rail(true);
        net->snap.career_save_ok = true;
        press(cm, "leave"); answer(cm, 1);
        CHECK(net->got.size() >= 2 && net->got[net->got.size() - 2].kind == CK::CareerSaveNow && net->got.back().kind == CK::LaunchTransition && net->got.back().transition.target == 1 && cm.nav_index() == 0);
        // Quit to desktop: asks with Cancel first, saves a Career first and stays when that fails
        cm.open(); cm.set_quick_rail(true);
        CHECK(shows(cm, "quit_game"));
        sent = net->got.size();
        press(cm, "quit_game");
        CHECK(asking(cm) && !push(cm).quit && net->got.size() == sent && cm.quick_rail_open());
        net->snap.career_save_ok = false;
        press(cm, "quit_game");
        CHECK(!answer(cm, 1).quit && !cm.update(none()).quit && net->got.back().kind == CK::CareerSaveNow && cm.quick_rail_open());
        net->snap.career_save_ok = true;
        press(cm, "quit_game");
        CHECK((answer(cm, 1).quit || cm.update(none()).quit) && net->got.back().kind == CK::CareerSaveNow);
        // an offline Career Eve race: "Restart Race" + "Exit Event" + "Force quit" available; no save/paint/Garage
        net->snap.ee_state = 7;
        cm.open(); cm.set_quick_rail(true);
        CHECK(!shows(cm, "save") && !shows(cm, "paint") && !shows(cm, "Garage") && shows(cm, "restart") && shows(cm, "exit_event") && shows(cm, "stuck"));
        press(cm, "restart"); answer(cm, 1);
        CHECK(net->got.back().kind == CK::InstantRematch);
        cm.open(); cm.set_quick_rail(true);
        press(cm, "stuck"); answer(cm, 1);
        CHECK(!cm.quick_rail_open() && cm.home_hub_open() && net->got.back().kind == CK::LaunchTransition && net->got.back().transition.target == 1 && net->got.back().transition.online_arg == "force_reset");
        // one race: Start and Back drive on; Leave goes where it says
        for (int way = 0; way < 2; ++way) {
            net->snap.ee_state = 2;
            cm.open(); cm.set_quick_rail(true);
            look(cm); in = none(); (way ? in.close : in.back) = true;
            CHECK(cm.update(in).close && !cm.quick_rail_open());
            cm.open(); cm.set_quick_rail(true);
            press(cm, "leave"); answer(cm, way + 1);
            CHECK(net->got.back().kind == CK::LaunchTransition && net->got.back().transition.target == 1 && cm.nav_index() == (way ? 0 : 2));
        }
        // the list of Eves holds every way out until it is answered
        net->snap.ee_state = 5;
        cm.open();
        unified_results::eve_pick_open({"CHOOSE EVE", "", false, {{0, "Eve 0", "", ""}}});
        look(cm);
        in = none(); in.next_tab = true; cm.update(in);
        in = none(); in.prev_tab = true; cm.update(in);
        cm.set_tab(Tab::Mods);
        CHECK(cm.tab() == Tab::Play);
        back(cm);
        int picked = 0;
        CHECK(unified_results::eve_pick_take(picked) && picked == -1);
        fx = {};
        for (int i = 0; i < 20 && !fx.close; ++i) { look(cm); fx = cm.update(none()); }
        CHECK(fx.close && !unified_results::eve_pick_closing());  // the game asked nothing more: the page leaves by itself
    }

    // The first start: readable at once, never locked in, shown once
    {
        Config a;
        Menu am(a);
        fit_pages(am);
        am.open();
        am.update(none());
        CHECK(am.first_run() && shows(am, "text") && shows(am, "contrast") && shows(am, "continue"));
        for (int i = 0; i < 12; ++i) turn(am, "text", 1);
        CHECK(a.text_size == 200);
        for (int i = 0; i < 12; ++i) turn(am, "text", -1);
        CHECK(a.text_size == 100);
        press(am, "contrast");
        CHECK(a.high_contrast);
        fx = press(am, "continue");
        CHECK(!am.first_run() && a.first_run_done && fx.save && am.nav_index() == 0);
        am.open();
        CHECK(!am.first_run());
        // Play statistics are asked for once, at Home, only when they can be sent, and are off until a yes.
        CHECK(!am.asks_play_stats() && a.play_stats == 0);
        frontend::HostInfo host = am.host();
        host.play_stats = true;
        am.set_host(host);
        am.update(none());
        CHECK(am.asks_play_stats() && shows(am, "stats_yes") && shows(am, "stats_no"));
        for (int text : {100, 200}) { a.text_size = text; for (const auto &s : look(am, 1280, 720)) CHECK(s.x >= -1 && s.x + s.w <= 1281 && s.y + s.h <= 721); }
        a.text_size = 100;
        am.select_home_nav(3);
        CHECK(!am.asks_play_stats());  // online is never held up
        am.select_home_nav(0);
        look(am);
        in = none(); in.accept = true;
        fx = am.update(in);
        CHECK(a.play_stats == 2 && fx.save && !am.asks_play_stats());  // a hasty second press on Continue is a no
        am.open();
        CHECK(!am.asks_play_stats());
        a.play_stats = 0;
        am.update(none());
        press(am, "stats_yes");
        CHECK(a.play_stats == 1 && !am.asks_play_stats());
        a.play_stats = 0;
        am.update(none());
        in = none(); in.back = true;
        am.update(in);
        CHECK(a.play_stats == 2);
        // menu buttons: a taken one swaps, so every action keeps a button; the seat screen follows
        am.set_tab(Tab::Settings);
        in = none(); in.next_tab = true;
        for (int i = 0; i < 7 && !shows(am, "menu_pad0"); ++i) am.update(in);
        press(am, "menu_pad0");
        { int want = 0; for (int i = 0; i < MENU_ACTION_COUNT; ++i) if (kMenuPadButtons[i] == 0x2000) want = i; answer(am, want); }
        CHECK(a.menu_pad[MENU_ACCEPT] == 0x2000 && a.menu_pad[MENU_BACK] == 0x4000);
        for (int x = 0; x < MENU_ACTION_COUNT; ++x) for (int y = 0; y < x; ++y) CHECK(a.menu_pad[x] != a.menu_pad[y]);
        SeatJoin sj;
        SeatFrame f;
        f.connected[0] = true;
        f.pressed[0] = 0x2000;
        f.accept = a.menu_pad[MENU_ACCEPT];
        f.back = a.menu_pad[MENU_BACK];
        std::string t;
        CHECK(sj.update(f, t) == SeatJoin::Result::Joined);
        // saved and loaded intact; a damaged MenuButtons line (not a permutation) keeps the defaults
        const fs::path dir = fs::temp_directory_path() / "eod_frontend_a11y_test";
        fs::create_directories(dir);
        const std::string ini = (dir / "eod.ini").string();
        CHECK(config_save(ini, a));
        Config again;
        CHECK(config_load(ini, again) && again.high_contrast && again.first_run_done && again.menu_pad[MENU_ACCEPT] == 0x2000 && again.menu_pad[MENU_BACK] == 0x4000);
        std::ofstream(ini) << "[Accessibility]\nMenuButtons=16384,16384,32768,4096,1024,2048,256,512\nTextSize=999\n";
        Config bad;
        CHECK(config_load(ini, bad) && bad.menu_pad[MENU_ACCEPT] == 0x4000 && bad.menu_pad[MENU_BACK] == 0x2000 && bad.text_size == 200);
        fs::remove_all(dir);
        // every page fits its words and controls at each size of screen and text
        for (auto [w, h] : {std::pair{1280.f, 720.f}, {1024.f, 768.f}, {1920.f, 1080.f}, {3440.f, 1440.f}, {5120.f, 2880.f}})
            for (int text : {100, 150, 200}) for (Tab tab : {Tab::Graphics, Tab::Settings, Tab::Inputs, Tab::Cheats, Tab::Play}) {
                a.text_size = text;
                am.set_tab(tab);
                for (const auto &s : look(am, w, h)) CHECK(s.x >= -1 && s.x + s.w <= w + 1 && s.w > 0 && s.h > 0);
            }
    }

    // Multiplayer: from the code to the race and back
    {
        Config c; c.first_run_done = true;
        Menu o(c);
        fit_pages(o);
        auto net = std::make_shared<FakeNet>();
        auto &s = net->snap;
        o.set_network(net);
        o.open();
        o.select_home_nav(3);
        CHECK(o.nav_index() == 3 && shows(o, "host") && shows(o, "code") && shows(o, "addr"));
        press(o, "host");
        if (asking(o)) push(o);
        CHECK(net->count(CK::Host) == 1);
        press(o, "code");
        CHECK(o.editing_text());
        for (char ch : std::string("DEMA2")) { in = none(); in.ch = ch; o.update(in); }
        in = none(); in.close = true; look(o); o.update(in);
        CHECK(!o.editing_text() && net->got.back().kind == CK::JoinCode && net->got.back().text == "DEMA2");
        // joining: only Cancel, and no page of the menu shows the last lobby
        s.phase = Phase::CheckingCompatibility; s.status = "Checking your game files"; s.can_cancel = true;
        s.players.push_back({0, "Stale host"});
        CHECK(!shows(o, "code") && !shows(o, "track") && !shows(o, "leave"));
        // different files: the game offers to match them, then to join again
        s = {}; s.phase = Phase::Error; s.error = "The lobby did not respond."; s.can_match_content = true;
        look(o); o.update(none()); look(o);
        CHECK(asking(o));
        answer(o, 0);
        CHECK(net->got.back().kind == CK::MatchContent);
        s = {}; look(o); o.update(none());
        s.phase = Phase::Error; s.error = "The lobby did not respond.";
        look(o); o.update(none());
        size_t sent = net->got.size();
        answer(o, 0);
        CHECK(net->got.size() == sent + 1 && net->got.back().kind == CK::JoinCode && net->got.back().text == "DEMA2");
        s = {}; s.phase = Phase::Connecting; s.can_cancel = true;
        look(o); fx = back(o);
        CHECK(!fx.close && net->got.back().kind == CK::Cancel);
        s = {}; look(o); o.update(none());
        CHECK(shows(o, "host"));

        // a guest: a car first, then ready; the host's settings are to look at
        s.phase = Phase::Lobby; s.code = "ABCDE"; s.track_pic = "Woodly"; s.lobby_capacity = 128;
        s.options = {{"mode", "MODE", "Battle", false, ""}, {"car", "CAR", "Top", true, ""}, {"rule_turbo", "TURBO", "ON", false, ""}};
        s.players = {{0, "ANA", true}, {1, "BEN (YOU)", false}};
        look(o); o.update(none());
        CHECK(shows(o, "track") && shows(o, "car") && shows(o, "garage"));
        const auto start = [&] { look(o); in = none(); in.close = true; return o.update(in); };
        sent = net->got.size();
        CHECK(!start().close && net->got.size() == sent);
        s.car_catalog = {{"Top", "MIDSIZE", 1, 865, 2, false, false}};
        s.car_pic = 866; s.map_downloading = true; s.map_download_pct = 42;
        start();
        CHECK(net->count(CK::Ready) == 0);
        s.map_downloading = false;
        start();
        CHECK(net->got.back().kind == CK::Ready && net->got.back().enabled);
        const auto readies = net->count(CK::Ready);
        look(o); in = none(); in.key = 'S'; o.update(in);  // the key drawn on the button
        CHECK(net->count(CK::Ready) == readies + 1);
        fx = press(o, "garage");
        CHECK(fx.open_paint_shop && !fx.close && fx.garage_request.origin == native_garage::Origin::Online && fx.garage_request.vehicle_id == 866);
        s.ready = true;
        fx = press(o, "garage");
        CHECK(!fx.open_paint_shop);
        sent = net->got.size();
        press(o, "track"); turn(o, "ai_bots", 1);
        CHECK(net->got.size() == sent && o.sub_screen() != Sub::MapBrowser);
        // the host's custom rules can be read, not changed
        s.mutator_draft.name = "Tips (Tag)"; s.mutator_draft.gravity_scale = 0.70f;
        CHECK(rule(o, 2, "draft_grav") == "0.70X" && rule(o, 3, "draft_save_json").empty());
        o.step("draft_grav", 1, fx);
        CHECK(net->got.size() == sent && fx.sound == Sound::Error);

        // the host: start only when the game says so; removing somebody takes two answers and names that one person
        s.is_host = true; s.ready = false; s.can_start = false;
        s.players = {{0, "ANA (YOU)", true}, {1, "BEN", false}};
        s.players[1].identity = 41;
        start();
        CHECK(net->count(CK::Start) == 0);
        s.can_start = true;
        {   // the question about players who are not ready follows them: one gets ready, the last one leaves
            const auto were = s.players;
            const size_t starts = net->count(CK::Start);
            s.can_start = false; s.can_force_start = true;
            s.players.push_back({2, "CAT", false});
            start();
            CHECK(asking(o));
            s.players[1].ready = true;
            look(o); o.update(none()); look(o);
            CHECK(asking(o));
            s.players.pop_back();
            o.update(none()); look(o);
            CHECK(!asking(o) && net->count(CK::Start) == starts);
            s.players = were; s.can_force_start = false; s.can_start = true;
        }
        start();
        CHECK(net->got.back().kind == CK::Start);
        for (int i = 0; i < 2; ++i) { in = none(); in.next_tab = true; o.update(in); look(o); }  // past the Eve
        CHECK(shows(o, "who:1:41"));
        press(o, "who:1:41"); answer(o, 1);  // Mute, then Unmute
        CHECK(net->got.back().kind == CK::MutePlayer && net->got.back().text == "1:41" && net->got.back().enabled);
        s.players[1].muted = true;
        press(o, "who:1:41"); answer(o, 1);
        CHECK(net->got.back().kind == CK::MutePlayer && !net->got.back().enabled);
        s.players[1].muted = false;
        press(o, "who:1:41"); answer(o, 3);
        CHECK(asking(o) && net->count(CK::Kick) == 0);
        push(o);
        CHECK(net->count(CK::Kick) == 0);
        press(o, "who:1:41"); answer(o, 3);
        s.players[1].identity = 42;  // somebody else took the seat while it was asked
        answer(o, 1);
        CHECK(net->got.back().kind == CK::Kick && net->got.back().text == "1:41");
        // a map still on its way shows on that player
        s.players[1].map_ready = false;
        CHECK(words(o, "who:1:42").find("Downloading files") != std::string::npos);
        // somebody joining never moves the choice
        go(o, "who:1:42");
        s.players.push_back({2, "CAL", false});
        { const auto now = look(o); const auto *w = spot(now, "who:1:42"); CHECK(w && w->selected); }
        // leaving asks
        back(o);
        CHECK(asking(o) && net->count(CK::Disconnect) == 0);
        push(o);
        CHECK(net->count(CK::Disconnect) == 0);
        // the race: the host ends it for everyone and the menu stays; a guest can go back and wait
        s.phase = Phase::Racing; s.ee_state = 4;
        look(o); o.update(none());
        press(o, "end");
        fx = answer(o, 1);
        CHECK(!fx.close && net->got.back().kind == CK::EndEvent);
        s.is_host = false; s.can_rejoin_lobby = true;
        CHECK(!shows(o, "end"));
        press(o, "withdraw"); answer(o, 1);
        CHECK(net->got.back().kind == CK::RejoinLobby);
        // it ended while Pause stood over it: on to the lobby
        o.set_quick_rail(true);
        s.phase = Phase::Lobby; s.ee_state = 1;
        look(o); o.update(none());
        CHECK(!o.quick_rail_open() && o.nav_index() == 3);
    }

    // a fault stands over everything until it is dealt with
    {
        Config c; c.first_run_done = true;
        Menu e(c);
        fit_pages(e);
        e.open();
        e.show_error("The race stopped", "x", false);
        CHECK(shows(e, "retry") && shows(e, "quit"));
        fx = back(e);
        CHECK(!fx.close && e.error_active());
        CHECK(press(e, "retry").retry);
        press(e, "quit");
        CHECK(answer(e, 1).quit);
    }

    // auto-repeat timing
    Repeater r;
    CHECK(r.step(1, 0) == 1 && r.step(1, 100) == 0 && r.step(1, 351) == 1 && r.step(1, 400) == 0 && r.step(1, 452) == 1);
    CHECK(r.step(0, 500) == 0 && r.step(-1, 501) == -1);

    // stick shaping: neutral by default, dead zone, saturation, curve
    CHECK(shape_axis(200, 0, 100, 100) == 200);
    CHECK(shape_axis(140, 20, 100, 100) == 128);
    CHECK(shape_axis(250, 0, 90, 100) == 255);
    CHECK(shape_axis(0, 0, 90, 100) == 0);
    CHECK(shape_axis(192, 0, 100, 200) < 192 && shape_axis(192, 0, 100, 200) > 128);

    // trigger shaping: neutral default, dead zone, curve, full travel kept
    CHECK(shape_trigger(128, 0, 100) == 128);
    CHECK(shape_trigger(20, 10, 100) == 0);
    CHECK(shape_trigger(255, 20, 200) == 255);
    CHECK(shape_trigger(128, 0, 200) < 128 && shape_trigger(128, 0, 200) > 40);
    const Config fresh_cfg;
    CHECK(std::equal(std::begin(fresh_cfg.drive_pad), std::end(fresh_cfg.drive_pad), pad_mapping::kDriveSets[0].pad));

    // menu input mapping: chords, edges, trigger-proof menus
    menu_input::PadEdges pe;
    HostPadState p; p.connected = true;
    p.buttons = PAD_START;
    CHECK(!pe.update(p).toggle);
    p.buttons = PAD_START | PAD_SELECT;
    CHECK(pe.update(p).toggle);
    CHECK(!pe.update(p).toggle);  // held: once
    p.buttons = 0; pe.update(p);
    p.buttons = PAD_CROSS;
    menu_input::PadFrame f = pe.update(p);
    CHECK(f.pressed & PAD_CROSS);
    p.buttons = PAD_CROSS;
    CHECK(!(pe.update(p).pressed & PAD_CROSS));
    p.buttons = PAD_LEFT; p.lx = 128;
    CHECK(pe.update(p).dx == -1);
    p.buttons = 0; p.lx = 20;
    CHECK(pe.update(p).dx == -1);

    {
        // Real mesh/UV preview resolves nearer geometry independently of draw order.
        paint_studio::CameraBasis camera;
        camera.right[0] = camera.up[1] = camera.forward[2] = 1.0f;
        camera.fov_deg = 60;
        paint_studio::MeshTriangle near_tri, far_tri;
        const float triangle[3][2] = {{-0.55f, -0.55f}, {0.55f, -0.55f}, {0.0f, 0.55f}};
        for (int i = 0; i < 3; ++i) {
            near_tri.v[i][0] = triangle[i][0]; near_tri.v[i][1] = triangle[i][1]; near_tri.v[i][2] = 1;
            far_tri.v[i][0] = triangle[i][0] * 2; far_tri.v[i][1] = triangle[i][1] * 2; far_tri.v[i][2] = 2;
            near_tri.uv[i][0] = 1; far_tri.uv[i][0] = 0;
            near_tri.n[i][1] = far_tri.n[i][1] = 1;
        }
        std::vector<uint8_t> canvas{255, 0, 0, 255, 0, 255, 0, 255};
        std::vector<uint32_t> rgba, reversed;
        CHECK(native_garage::preview::render_body({near_tri, far_tri}, camera, canvas, 2, 1, 64, 64, rgba));
        CHECK(native_garage::preview::render_body({far_tri, near_tri}, camera, canvas, 2, 1, 64, 64, reversed));
        CHECK(rgba == reversed && rgba.size() == 64u * 64u);
        if (!rgba.empty()) {
            const uint32_t center = rgba[32u * 64u + 32u];
            CHECK((center & 0xffu) == 0 && ((center >> 8u) & 0xffu) > 150u);
        }
        CHECK(!native_garage::preview::render_body({}, camera, canvas, 2, 1, 64, 64, rgba));
    }

    {
        // Paint bay and body have independent scene layers. Chrome samples
        // the actual reflection data and switching light changes the image.
        using namespace native_garage::scene;
        Room room;room.loaded=true;room.minimum={-3,-3,-3};room.maximum={3,3,6};
        paint_studio::CameraBasis camera;
        camera.right[0]=camera.up[1]=camera.forward[2]=1.f;camera.fov_deg=60;
        paint_studio::MeshTriangle tri;
        const float points[3][2]={{-.55f,-.55f},{.55f,-.55f},{0,.55f}};
        for(int i=0;i<3;++i){tri.v[i][0]=points[i][0];tri.v[i][1]=points[i][1];tri.v[i][2]=1.f;tri.n[i][2]=-1.f;}
        const std::vector<uint8_t> white{255,255,255,255};
        paint_studio::PaintMaterial chrome;chrome.metallic=1.f;chrome.roughness=.05f;
        std::vector<uint32_t> red,blue,night;
        // The supplied synthetic cube represents the daylight environment.
        // The renderer rebuilds the cube when the lighting mode changes.
        room.reflection_lighting=Lighting::Daylight;
        for(auto& face:room.reflection)face.assign(env_size*env_size,0xff0000ffu);
        CHECK(render(room,{tri},camera,white,1,1,64,64,red,chrome,true));
        for(auto& face:room.reflection)std::fill(face.begin(),face.end(),0xffff0000u);
        CHECK(render(room,{tri},camera,white,1,1,64,64,blue,chrome,true));
        CHECK(render(room,{tri},camera,white,1,1,64,64,night,chrome,false));
        CHECK(red.size()==4096&&blue.size()==4096&&red!=blue&&blue!=night);
        if(red.size()==4096&&blue.size()==4096){const size_t center=32*64+32;
            CHECK((red[center]&255u)>((red[center]>>16)&255u));
            CHECK((blue[center]&255u)<((blue[center]>>16)&255u));
        }
    }

    {
        // Two owners of the same geometry submit independent livery IDs. A
        // stock car and nested wheel/body calls cannot leak the prior scope.
        native_garage::InstanceAppearances appearances;
        appearances.set(100u, 17u);
        appearances.set(200u, 42u);
        constexpr uint64_t shared_model_fallback = 999;
        CHECK(native_garage::appearance_for_submission(shared_model_fallback) == shared_model_fallback);
        {
            native_garage::AppearanceScope first(appearances.get(100u));
            CHECK(native_garage::appearance_for_submission(shared_model_fallback) == 17u);
            {
                native_garage::AppearanceScope second(appearances.get(200u));
                CHECK(native_garage::appearance_for_submission(shared_model_fallback) == 42u);
            }
            CHECK(native_garage::appearance_for_submission(shared_model_fallback) == 17u);
        }
        {
            native_garage::AppearanceScope stock(appearances.get(300u));
            CHECK(native_garage::appearance_for_submission(shared_model_fallback) == 0);
        }
        appearances.erase(100u, 99u);
        CHECK(appearances.get(100u) == 17u);
        appearances.erase(100u, 17u);
        CHECK(appearances.get(100u) == 0 && appearances.get(200u) == 42u);
    }

    {
        // Mechanical fitment is transactional and preserves the other owner's
        // tuning. Failed purchase, duplicate part and invalid numeric values
        // leave the inventory and cash byte-identical.
        using namespace native_garage::mechanical;
        eod::CDBupgr state{};
        state.car_count = 2;
        state.cars[0].vehicle_id = 65;
        state.cars[1].vehicle_id = 66;
        state.cars[0].tuning.power_mult = state.cars[1].tuning.power_mult = 1.0f;
        state.money = 120;
        Upgrade first{1, 0, 100, "Engine 1", ""}, next{2, 0, 140, "Engine 2", ""};
        first.delta[0] = 0.25f; next.delta[0] = 0.5f;
        std::vector<Upgrade> catalog{first, next};
        std::string error;
        CHECK(apply(state, 0, catalog, 1, true, false, error));
        CHECK(state.money == 20 && state.part_count == 1 && state.parts[0].car_idx == 65);
        CHECK(state.cars[0].tuning.power_mult == 1.25f && state.cars[1].tuning.power_mult == 1.0f);
        const eod::CDBupgr prior = state;
        CHECK(!apply(state, 0, catalog, 1, true, false, error));
        CHECK(!apply(state, 0, catalog, 2, true, false, error));
        CHECK(std::memcmp(&state, &prior, sizeof(state)) == 0);
        state.money = 100;
        CHECK(apply(state, 0, catalog, 2, true, false, error));
        CHECK(state.money == 35 && state.part_count == 1 && state.parts[0].part_id == 2);
        CHECK(state.cars[0].tuning.power_mult == 1.5f);
        catalog[0].delta[0] = std::numeric_limits<float>::quiet_NaN();
        const eod::CDBupgr before_bad_delta = state;
        CHECK(!apply(state, 0, catalog, 1, true, false, error));
        CHECK(std::memcmp(&state, &before_bad_delta, sizeof(state)) == 0);
    }

    // BUG-4 regression: Freeplay Eve scoring across changing grid sizes (8 -> 12 -> 14 -> 8 -> Chain slot 0)
    {
        auto make_race = [](int total, int player_slot, int player_place) {
            unified_results::RaceResults r;
            int next_ai_place = 1;
            for (int s = 0; s < total; ++s) {
                unified_results::Entry e;
                e.slot = s;
                e.local = (s == player_slot);
                e.human = e.local;
                e.driver = e.local ? "player1" : ("AI_" + std::to_string(s));
                if (e.local) {
                    e.place = player_place;
                } else {
                    if (next_ai_place == player_place) ++next_ai_place;
                    e.place = next_ai_place++;
                }
                r.entries.push_back(e);
            }
            return r;
        };
        quick_eve::begin("Anoka", {"Jump Race, Old Course", "Gauntlet", "Jump Race", "Demolition Derby", "Chain Race"});
        // Event 1: 8 cars, player at slot 7, wins 1st (100 pts)
        quick_eve::racing();
        auto r1 = make_race(8, 7, 1);
        quick_eve::took(r1);
        // Event 2: 12 cars (Gauntlet), player shifts to slot 11, wins 1st (200 pts total)
        quick_eve::racing();
        auto r2 = make_race(12, 11, 1);
        quick_eve::took(r2);
        quick_eve::same_names(r2);
        // Event 3: 14 cars, player shifts to slot 13, wins 1st (300 pts total)
        quick_eve::racing();
        auto r3 = make_race(14, 13, 1);
        quick_eve::took(r3);
        // Event 4: shrinking grid back to 8 cars (slot 7), wins 1st (400 pts total, zero duplicate local rows)
        quick_eve::racing();
        auto r4 = make_race(8, 7, 1);
        quick_eve::took(r4);
        // Event 5: Chain Race reverses player to slot 0 (14 cars), wins 1st (500 pts total)
        quick_eve::racing();
        auto r5 = make_race(14, 0, 1);
        quick_eve::took(r5);

        int local_rows = 0, player_pts = 0, max_ai_pts = 0;
        for (const auto &e : quick_eve::now().table) {
            if (e.local) { ++local_rows; player_pts = e.eve_points; }
            else max_ai_pts = std::max(max_ai_pts, e.eve_points);
        }
        CHECK(local_rows == 1);
        CHECK(player_pts == 500);
        CHECK(max_ai_pts < player_pts);
        // AI slot 7 must NEVER steal "player1" name on Event 2
        CHECK(r2.entries[7].driver != "player1" && r2.entries[11].driver == "player1");
        quick_eve::leave();
    }

    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures ? 1 : 0;
}
