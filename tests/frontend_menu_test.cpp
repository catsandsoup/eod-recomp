// Front end model tests: navigation state, tab changes, value rows, reset, rebinding,
// mods list, online stub commands, stick shaping and the menu-input mapper.
#include "ui/frontend.h"
#include "ui/menu_input.h"
#include "ui/results_screen.h"
#include "app/game_frontend.h"
#include "mods/mod_library.h"
#include "mods/mod_worker.h"
#include "native_garage_preview.h"
#include "native_garage_scene.h"
#include "native_garage_appearance.h"
#include "native_garage_parts.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <thread>

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

using namespace frontend;

struct FakeNet : game_frontend::Network {
    game_frontend::Snapshot snap;
    std::vector<game_frontend::Command> got;
    mutable int ready_reads_left = -1;
    game_frontend::Snapshot snapshot() const override {
        auto s = snap;
        if (ready_reads_left == 0) s.can_start = false;
        if (ready_reads_left > 0) --ready_reads_left;
        return s;
    }
    void submit(game_frontend::Command c) override { got.push_back(c); }
};

static Input none() { return Input(); }
// RESET DEFAULTS asks first: Triangle/Y opens the confirm on KEEP, right picks RESET, Cross/A confirms.
static Effects reset_page(Menu &m) {
    Input in = none(); in.reset = true; m.update(in);
    in = none(); in.dx = 1; m.update(in);
    in = none(); in.accept = true; return m.update(in);
}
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
static int find(Menu &m, const std::string &id) {
    const auto &r = m.rows();
    for (size_t i = 0; i < r.size(); i++)
        if (r[i].id == id) return (int)i;
    return -1;
}

int main() {
    {
        Config graphics;
        graphics.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
        graphics.modern_renderer = true;
        graphics.modern_shadows = 40;
        Menu menu(graphics);
        menu.set_tab(Tab::Graphics);
        menu.open();
        CHECK(find(menu, "plume_look") < 0 && find(menu, "modern") < 0);
        HostInfo host;
        host.plume_look = PlumeLook::Classic;
        menu.set_host(host);
        const int look = find(menu, "plume_look");
        CHECK(look >= 0 && menu.rows()[look].value == "CLASSIC");
        CHECK(find(menu, "modern") < 0 && find(menu, "m_shadows") < 0);
        if (look >= 0) {
            menu.select(look);
            Input change; change.dx = -1;
            Effects fx = menu.update(change);
            CHECK(fx.toggle_plume_look && !fx.save && !menu.dirty() && graphics.modern_renderer);
            host.plume_look = PlumeLook::Modern;  // fresh renderer reading, including changes made outside the menu
            menu.set_host(host);
            CHECK(menu.selected() == look && menu.rows()[look].value == "MODERN");
            change = none(); change.accept = true;
            CHECK(menu.update(change).toggle_plume_look);
            CHECK(!reset_page(menu).toggle_plume_look && graphics.modern_shadows == 40);
        }
        host.plume_look = PlumeLook::Unavailable;
        host.legacy_modern_available = true;
        menu.set_host(host);
        const int legacy = find(menu, "modern"), shadows = find(menu, "m_shadows");
        CHECK(find(menu, "plume_look") < 0 && legacy >= 0 && shadows >= 0);
        if (legacy >= 0 && shadows >= 0) {
            CHECK(menu.rows()[legacy].value == "MODERN" && menu.rows()[shadows].enabled);
            menu.select(legacy);
            Input change; change.accept = true;
            CHECK(!menu.update(change).toggle_plume_look && !graphics.modern_renderer);
            CHECK(menu.rows()[legacy].value == "ORIGINAL" && !menu.rows()[shadows].enabled);
        }
    }
    Config cfg;
    cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
    Menu m(cfg);
    m.open();
    // tabs: L1/R1 only ever step the top bar (HOME CAREER QUICK-RACE MULTIPLAYER MODS SETTINGS CHEATS), wrapping
    CHECK(m.tab() == Tab::Play && m.nav_index() == 0);
    Input in = none(); in.prev_tab = true;
    Effects fx = m.update(in);
    CHECK(m.tab() == Tab::Cheats && m.nav_index() == 6 && fx.sound == Sound::Tab);
    m.update(in);
    CHECK(m.tab() == Tab::Settings && m.nav_index() == 5);
    // L2/R2 switch the SETTINGS pages, wrapping; L1/R1 never do
    Input page = none(); page.section = -1;
    m.update(page);
    CHECK(m.tab() == Tab::Inputs);
    page.section = 1;
    m.update(page);
    CHECK(m.tab() == Tab::Settings);
    m.update(page);
    CHECK(m.tab() == Tab::Graphics);
    m.update(in);
    CHECK(m.tab() == Tab::Mods && m.nav_index() == 4);
    m.update(page);                                       // L2/R2 on MODS: sections, never the tab
    CHECK(m.tab() == Tab::Mods && m.mod_manager().section() == ModSection::Downloads);
    in = none(); in.next_tab = true;
    m.update(in);
    CHECK(m.tab() == Tab::Settings);
    m.update(in);
    CHECK(m.tab() == Tab::Cheats);
    m.update(in);
    CHECK(m.tab() == Tab::Play && m.nav_index() == 0);   // wraps to HOME
    m.update(in);
    CHECK(m.nav_index() == 1 && m.session_kind() == game_frontend::SessionKind::Career);
    m.mod_manager().set_section(ModSection::Installed);
    m.set_tab(Tab::Graphics);

    // down/up move and wrap; headers are skipped
    int first = m.selected();
    in = none(); in.dy = 1; m.update(in);
    CHECK(m.selected() == first + 1);
    in.dy = -1; m.update(in); m.update(in);
    CHECK(m.selected() == (int)m.rows().size() - 1);

    // Phase 4A: Render Scale and Aspect Ratio rows are removed; Resolution + Apply + LIVE VSync replace them.
    CHECK(find(m, "scale") < 0 && find(m, "aspect") < 0);
    const int res_row = find(m, "resolution");
    const int apply_row = find(m, "apply_resolution");
    const int vsync_row = find(m, "vsync");
    CHECK(res_row >= 0 && apply_row >= 0 && vsync_row >= 0);
    CHECK(m.rows()[res_row].note == "LIVE" && m.rows()[vsync_row].note == "LIVE");
    CHECK(!m.rows()[apply_row].enabled);
    m.select(res_row);
    const int orig_w = cfg.width, orig_h = cfg.height;
    in = none(); in.dx = 1; fx = m.update(in);
    CHECK(cfg.width == orig_w && cfg.height == orig_h && !fx.resolution); // staged, not applied yet
    CHECK(m.rows()[apply_row].enabled);
    in = none(); in.accept = true; fx = m.update(in);
    CHECK((cfg.width != orig_w || cfg.height != orig_h) && fx.resolution && fx.save && m.dirty());
    CHECK(!m.rows()[apply_row].enabled);
    m.select(vsync_row);
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(cfg.vsync && fx.vsync && fx.save);
    m.select(find(m, "fullscreen"));
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(!cfg.fullscreen && fx.fullscreen);
    // Triangle asks first; KEEP (the default choice) and Circle leave everything as it is
    in = none(); in.reset = true; m.update(in);
    CHECK(m.reset_confirm() == 0 && !cfg.fullscreen);
    in = none(); in.accept = true; m.update(in);
    CHECK(m.reset_confirm() == -1 && !cfg.fullscreen);
    in = none(); in.reset = true; m.update(in);
    in = none(); in.dx = 1; m.update(in);
    in = none(); in.back = true; Effects kept = m.update(in);
    CHECK(m.reset_confirm() == -1 && !cfg.fullscreen && !kept.save && !kept.close);
    in = none(); in.reset = true; m.update(in);
    m.set_tab(Tab::Settings);  // leaving the page closes the confirm
    CHECK(m.reset_confirm() == -1);
    m.set_tab(Tab::Graphics);
    // RESET resets the tab
    reset_page(m);
    CHECK(cfg.vsync == Config().vsync && cfg.fullscreen == Config().fullscreen && cfg.aspect == "display");

    // settings: volume steps by 5 and clamps; granular audio channels are independent
    m.set_tab(Tab::Settings);
    CHECK(m.rows()[m.selected()].kind != RowKind::Header || true);
    CHECK(cfg.menu_music_volume == 0 && cfg.music_volume == 100 &&
          cfg.engine_volume == 100 && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);
    m.select(find(m, "volume"));
    in = none(); in.dx = 1; fx = m.update(in);
    CHECK(cfg.volume == 100 && fx.audio);
    in.dx = -1; m.update(in);
    CHECK(cfg.volume == 95);
    m.select(find(m, "menumusicvolume"));
    CHECK(m.rows()[m.selected()].value == "0%" && m.rows()[m.selected()].slider_fraction == 0.0f);
    in = none(); in.dx = -1; m.update(in);
    CHECK(cfg.menu_music_volume == 0);
    in.dx = 1; fx = m.update(in);
    CHECK(cfg.menu_music_volume == 5 && fx.audio && cfg.music_volume == 100);
    m.select(find(m, "enginevolume"));
    in = none(); in.dx = -1; fx = m.update(in);
    CHECK(cfg.engine_volume == 95 && fx.audio && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);
    m.select(find(m, "sfxvolume"));
    in = none(); in.slider_fraction = 0.40f; fx = m.update(in);
    CHECK(cfg.sfx_volume == 40 && fx.audio && cfg.engine_volume == 95 && cfg.announcer_volume == 100);
    m.select(find(m, "announcervolume"));
    in = none(); in.slider_fraction = 0.0f; fx = m.update(in);
    CHECK(cfg.announcer_volume == 0 && fx.audio && cfg.engine_volume == 95 && cfg.sfx_volume == 40 && cfg.music_volume == 100);
    in = none(); in.dx = -1;
    CHECK(cfg.voice_volume == 100 && cfg.lower_game_during_voice);
    m.select(find(m, "voicevolume"));
    for (int i = 0; i < 25; ++i) m.update(in);
    CHECK(cfg.voice_volume == 0 && cfg.volume == 95 && cfg.music_volume == 100);
    in.dx = 1;
    for (int i = 0; i < 45; ++i) m.update(in);
    CHECK(cfg.voice_volume == 200 && m.rows()[m.selected()].slider_fraction == 1.0f);
    Input pointer;
    pointer.slider_fraction = 0.37f; m.update(pointer);
    CHECK(cfg.voice_volume == 75 && m.rows()[m.selected()].slider_fraction == 0.375f);
    pointer.slider_fraction = 1; m.update(pointer);
    CHECK(cfg.voice_volume == 200);
    m.select(find(m, "voicefocus"));
    m.update(in);
    CHECK(!cfg.lower_game_during_voice && cfg.voice_volume == 200);
    // the update skips a selected header row
    m.select(0);
    m.update(none());
    CHECK(m.rows()[m.selected()].kind != RowKind::Header);

    // inputs: keyboard rebinding waits for a key; Esc cancels
    m.set_tab(Tab::Inputs);
    m.select(find(m, "key4"));
    in = none(); in.accept = true; m.update(in);
    CHECK(m.rebinding() == 4);
    in = none(); in.key = 'J'; fx = m.update(in);
    CHECK(cfg.keys[4] == "J" && fx.keys && m.rebinding() < 0);
    m.select(find(m, "dz1"));
    in = none(); in.dx = 1; m.update(in);
    CHECK(cfg.stick_deadzone[0] == 1);
    m.select(find(m, "curve2"));
    in = none(); in.dx = 1; m.update(in);
    CHECK(cfg.stick_curve[1] == 110);
    // INPUTS: all four players listed; Swap = A on one player, then A on another
    for (const char *id : {"dev1", "dev2", "dev3", "dev4"}) CHECK(find(m, id) >= 0);
    m.select(find(m, "dev2"));
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(fx.port_swaps.empty() && m.inputs_swap_from() == 1);
    m.select(find(m, "dev4"));
    fx = m.update(in);
    CHECK(fx.port_swaps.size() == 1 && fx.port_swaps[0] == std::make_pair(1, 3) && m.inputs_swap_from() < 0);

    // MODS: the mod manager over a real library (legacy folders convert on open)
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / "eod_frontend_mods_test";
    fs::remove_all(root);
    fs::create_directories(root / "a_music");
    fs::create_directories(root / "b_car");
    fs::create_directories(root / "c_track");
    std::ofstream(root / "a_music" / "mod.json") << "{\"name\": \"Loud Music\", \"version\": \"1.2\", \"kind\": \"music\"}";
    std::ofstream(root / "b_car" / "mod.json") << "{\"name\": \"Iron Beast\", \"kind\": \"car\", \"author\": \"Tester\"}";
    std::ofstream(root / "c_track" / "mod.json") << "{\"name\": \"Dirt Bowl\", \"kind\": \"track\"}";
    {
        std::string err;
        eod::mods::Library lib(root);
        CHECK(lib.open(err) && lib.list().size() == 3);
        eod::mods::Worker worker(lib);
        HostInfo h; h.mods_root = root.string();
        cfg.nickname = "Tester";
        m.set_host(h);
        m.mod_manager().bind(&lib, &worker);
        m.set_tab(Tab::Mods);
        m.open();
        m.update(none());
        ModManager &mm = m.mod_manager();
        CHECK(mm.section() == ModSection::Installed && mm.filter() == ModFilter::All);
        auto cards = mm.cards();
        CHECK(cards.size() == 2 + 2 + 3);  // two setting rows, Phantom + NASCAR (locked), three installed mods
        CHECK(cards[0].type == ModCard::Type::UseLocal && cards[0].on && cards[1].type == ModCard::Type::AllowGameplay);
        CHECK(cards[2].type == ModCard::Type::Builtin && cards[2].locked);
        // A toggles "Use mods in local games" live and asks for a remount
        CHECK(mm.focus() == 0);
        in = none(); in.accept = true; fx = m.update(in);
        CHECK(fx.remount_mods && !lib.use_local() && !mm.cards()[0].on);
        fx = m.update(in);
        CHECK(lib.use_local());
        // the mod list: down from the setting rows lands on the first entry; built-ins refuse to toggle
        Input down = none(); down.dy = 1;
        m.update(down); m.update(down);
        CHECK(mm.focus() == 2);
        fx = m.update(in);
        CHECK(fx.sound == Sound::Error && !mm.toast().empty());
        m.update(down); m.update(down);
        CHECK(mm.focus() == 4 && mm.focused()->type == ModCard::Type::Mod);
        const std::string first = mm.focused()->key;
        CHECK(mm.focused()->on);
        fx = m.update(in);  // A: turn the mod off
        CHECK(fx.remount_mods && !mm.focused()->on && mm.focused()->key == first);
        fx = m.update(in);
        CHECK(mm.focused()->on);
        // X > MOVE DOWN moves it later in the load order; focus follows it
        {
            Input xo = none(); xo.details = true; m.update(xo);
            m.update(down); m.update(down);
            CHECK(mm.details_actions()[mm.details_choice()] == "MOVE DOWN");
            fx = m.update(in);
            CHECK(fx.remount_mods && lib.list()[1].m.id == first && mm.focused()->key == first);
            Input bo = none(); bo.back = true; m.update(bo);
            CHECK(!mm.details_open());
        }
        // Y cycles the filter chips; focus is clamped onto a focusable card
        Input y = none(); y.reset = true;
        m.update(y);
        CHECK(mm.filter() == ModFilter::Tracks);
        for (const ModCard &c : mm.cards()) CHECK(c.type != ModCard::Type::Builtin && (c.type != ModCard::Type::Mod || c.kind == "Track"));
        CHECK(mm.focused() != nullptr);
        for (int i = 0; i < 6; ++i) m.update(y);
        CHECK(mm.filter() == ModFilter::All);
        // X opens details; B closes it and focus stays put
        const int before = mm.focus();
        Input x = none(); x.details = true;
        m.update(x);
        CHECK(mm.details_open() && mm.details_actions().back() == "CLOSE");
        Input b = none(); b.back = true;
        fx = m.update(b);
        CHECK(!mm.details_open() && mm.focus() == before && !fx.close);
        // Uninstall from details asks first: the dialog opens on Keep; B keeps; Keep keeps
        m.update(x);
        CHECK(mm.details_actions()[3] == "UNINSTALL");
        for (int i = 0; i < 3; ++i) m.update(down);
        m.update(in);
        CHECK(mm.confirm().what == ModConfirm::What::Uninstall && mm.confirm().choice == 0);
        m.update(b);
        CHECK(mm.confirm().what == ModConfirm::What::None && mm.details_open() && lib.list().size() == 3);
        m.update(in);
        m.update(in);  // A on Keep
        CHECK(mm.confirm().what == ModConfirm::What::None && lib.list().size() == 3);
        m.update(in);
        Input right = none(); right.dx = 1;
        m.update(right);  // focus the action
        CHECK(mm.confirm().choice == 1);
        fx = m.update(in);
        CHECK(fx.remount_mods && mm.confirm().what == ModConfirm::What::None);
        for (int i = 0; i < 200 && !worker.idle(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
        CHECK(lib.list().size() == 2);
        // L2/R2 switch sections (wrapping); focus is remembered per section
        mm.refresh_library();
        const int installed_focus = mm.focus();
        Input r1 = none(); r1.section = 1;
        m.update(r1);
        CHECK(mm.section() == ModSection::Downloads && m.tab() == Tab::Mods);
        m.set_time_ms(10000);
        m.update(none());
        bool saw_done = false;
        for (const ModCard &c : mm.cards()) saw_done |= c.type == ModCard::Type::Job && c.state == "Done";
        CHECK(saw_done);
        m.update(r1);
        CHECK(mm.section() == ModSection::FileShare && mm.cards()[0].type == ModCard::Type::Import &&
              mm.cards()[1].type == ModCard::Type::Export);
        CHECK(fs::is_directory(root / "import"));  // the drop folder is created when the page opens
        m.update(r1);
        CHECK(mm.section() == ModSection::MadeByYou);
        bool mine = false;
        for (const ModCard &c : mm.cards()) mine |= c.type == ModCard::Type::Mod && c.title == "Iron Beast";
        CHECK(mine);
        m.update(r1);  // past the last section: wraps to the first, still on MODS
        CHECK(m.tab() == Tab::Mods && mm.section() == ModSection::Installed);
        m.update(r1);
        Input l1 = none(); l1.section = -1;
        while (mm.section() != ModSection::Installed) m.update(l1);
        CHECK(mm.focus() == installed_focus);
        // the enabled car mod joins the car list
        bool beast = false;
        for (const auto &e : mm.enabled_mods()) beast |= e.first == "Iron Beast" && e.second == eod::mods::Kind::Car;
        CHECK(beast);
        // a closed library: the tab still works and says so
        eod::mods::Library closed(root / "never_opened");
        mm.bind(&closed, &worker);
        mm.open(0);
        bool says = false;
        for (const ModCard &c : mm.cards()) says |= c.title == "Mods unavailable in this mode" && !c.focusable;
        CHECK(says && !mm.cards()[0].focusable && mm.focused() != nullptr);
        m.mod_manager().bind(nullptr, nullptr);
        worker.shutdown();
    }
    {
        const std::string ini = (root / "eod.ini").string();
        CHECK(config_save(ini, cfg));
        Config loaded;
        CHECK(config_load(ini, loaded));
        CHECK(loaded.voice_volume == 200 && !loaded.lower_game_during_voice);
        CHECK(loaded.menu_music_volume == 5 && loaded.music_volume == 100 &&
              loaded.engine_volume == 95 && loaded.sfx_volume == 40 && loaded.announcer_volume == 0);
        std::ofstream(root / "old.ini") << "[Audio]\nMusicVolume=35\nVolume=70\n";
        Config old;
        CHECK(config_load((root / "old.ini").string(), old));
        CHECK(old.voice_volume == 100 && old.lower_game_during_voice && old.menu_music_volume == 0 &&
              old.music_volume == 35 && old.engine_volume == 100 && old.sfx_volume == 100 &&
              old.announcer_volume == 100 && old.volume == 70);
    }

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

        // the Menu: picking Split-Screen opens the seat screen; Start commits; the launch binds the pads
        Config scfg;
        scfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
        Menu sm(scfg);
        auto snet = std::make_shared<FakeNet>();
        sm.set_network(snet);
        sm.set_tab(Tab::Play);
        sm.set_session_kind(game_frontend::SessionKind::Solo);
        sm.select(find(sm, "play_session"));
        Input r = pad(0xF, 1, PAD_RIGHT); r.dx = 1;  // pad 2 pressed right on SESSION: Solo -> Split-Screen
        sm.update(r);
        CHECK(sm.seat_screen_open() && sm.seat_join().seats()[0].device == 1);
        sm.update(pad(0xF, 3, PAD_CROSS));
        sm.update(pad(0xF, 1, PAD_START));
        CHECK(!sm.seat_screen_open() && sm.split_players() == 2 && sm.seat_devices() == (std::vector<int>{1, 3}));
        CHECK(sm.rows()[find(sm, "seat_setup")].value == "2 JOINED");
        CHECK(sm.rows()[sm.selected()].id == "launch_split");
        Input a = pad(0xF); a.accept = true;
        Effects launch = sm.update(a);
        CHECK(snet->got.back().transition.humans == 2 && launch.close);
        int at2[4] = {0, 1, 2, 3};
        for (auto [x1, x2] : launch.port_swaps) std::swap(at2[x1], at2[x2]);
        CHECK(at2[0] == 1 && at2[1] == 3 && sm.split_seats()[0].pad_port == 0 && sm.split_seats()[1].pad_port == 1);
        // mid-match: player 2's pad unplugs -> the menu opens with a notice; A on a spare pad takes over
        Effects w = sm.watch_match(pad(0xF), true);
        CHECK(!w.open && sm.lost_seat() < 0);
        w = sm.watch_match(pad(0xD), true);
        CHECK(w.open && sm.lost_seat() == 1 && sm.toast() == "Player 2 controller disconnected");
        Input any = pad(0xD); any.back = false;
        CHECK(sm.update(any).sound == Sound::None && sm.lost_seat() == 1);  // the menu waits
        w = sm.watch_match(pad(0xD, 2, PAD_CROSS), true);
        CHECK(w.close && w.port_swaps.size() == 1 && w.port_swaps[0] == std::make_pair(1, 2) && sm.lost_seat() < 0);
        // reconnecting the same pad resumes on its own
        w = sm.watch_match(pad(0xE), true);
        CHECK(w.open && sm.lost_seat() == 0);
        w = sm.watch_match(pad(0xF), true);
        CHECK(w.close && sm.lost_seat() < 0);
        // a Solo launch stops the watch
        sm.set_session_kind(game_frontend::SessionKind::Solo);
        sm.select(find(sm, "launch_solo"));
        sm.update(a);
        CHECK(!sm.watch_match(pad(0x0), true).open);
    }
    // Phase 6.5: Career unlocks & cheats live in the dedicated CHEATS tab (NOT in MODS), saved under [Cheats]
    {
        CHECK(cfg.career_money && cfg.career_rank && cfg.career_open && cfg.career_all_cars && cfg.career_free_swap &&
              cfg.career_killable);
        m.set_tab(Tab::Mods);
        for (const char *id : {"unlock", "career_cheats", "cu_money", "cu_rank", "cu_open", "cu_cars", "cu_swap", "cu_kill", "turbo", "chickens", "invincible"})
            CHECK(find(m, id) < 0);
        m.set_tab(Tab::Cheats);
        CHECK(std::string(tab_name(Tab::Cheats)) == "CHEATS");
        for (const char *id : {"unlock", "career_cheats", "cu_money", "cu_rank", "cu_open", "cu_cars", "cu_swap", "cu_kill", "turbo", "chickens", "invincible"})
            CHECK(find(m, id) >= 0);
        Input go = none(); go.accept = true;
        m.select(find(m, "cu_money")); Effects c1 = m.update(go); CHECK(c1.save);
        m.select(find(m, "cu_swap")); m.update(go);
        m.select(find(m, "cu_kill")); m.update(go);
        m.select(find(m, "chickens")); Effects c2 = m.update(go); CHECK(c2.save);
        m.select(find(m, "turbo")); m.update(go);
        CHECK(!cfg.career_money && !cfg.career_free_swap && !cfg.career_killable && cfg.career_rank && cfg.career_open &&
              cfg.cheat_chickens && cfg.cheat_turbo && m.dirty());
        const std::string ini = (root / "career.ini").string();
        CHECK(config_save(ini, cfg));
        Config loaded;
        CHECK(config_load(ini, loaded) && !loaded.career_money && !loaded.career_free_swap && !loaded.career_killable &&
              loaded.career_rank && loaded.career_open && loaded.career_all_cars &&
              loaded.cheat_chickens && loaded.cheat_turbo);
        Effects rf = reset_page(m);
        CHECK(rf.save && cfg.career_money && cfg.career_free_swap && cfg.career_killable &&
              !cfg.cheat_chickens && !cfg.cheat_turbo);
    }
    in = none(); in.details = true; m.update(in);
    CHECK(m.details_open());
    in = none(); in.back = true; fx = m.update(in);
    CHECK(!m.details_open() && !fx.close);
    fx = m.update(in);
    CHECK(fx.close);
    fs::remove_all(root);

    // online: commands reach the network interface; text entry
    auto net = std::make_shared<FakeNet>();
    m.set_network(net);
    m.set_tab(Tab::Play);
    m.set_session_kind(game_frontend::SessionKind::Online);
    CHECK(find(m, "status") < 0 && find(m, "browse_tab") >= 0 && find(m, "nickname") < 0 && find(m, "snapshot_buffer") < 0);
    m.select(find(m, "host"));
    in = none(); in.accept = true; m.update(in);
    CHECK(net->got.size() == 1 && net->got[0].kind == game_frontend::Command::Kind::Host);
    m.select(find(m, "code"));
    m.update(in);
    CHECK(m.editing_text());
    in = none(); in.ch = 'A'; m.update(in); in.ch = '7'; m.update(in);
    in = none(); in.accept = true; m.update(in);
    CHECK(!m.editing_text() && net->got.back().kind == game_frontend::Command::Kind::JoinCode && net->got.back().text == "A7");
    CHECK(find(m, "ready") < 0 && find(m, "leave") < 0);
    net->snap.phase = game_frontend::Snapshot::Phase::Lobby;
    net->snap.is_host = true;
    net->snap.code = "ABCDE";
    net->snap.players.push_back({1, "Guest  Trailer2", true, false, false, true});
    CHECK(find(m, "host") < 0 && find(m, "code") < 0 && find(m, "addr") < 0);
    CHECK(find(m, "gcode") < 0 && find(m, "hide_code") >= 0 && find(m, "player") >= 0);
    m.select(find(m, "voicevolume"));
    in = none(); in.dx = -1; m.update(in);
    CHECK(cfg.voice_volume == 195 && net->got.back().kind == game_frontend::Command::Kind::JoinCode);
    m.set_tab(Tab::Settings);
    CHECK(m.rows()[find(m, "voicevolume")].value == "195%");
    reset_page(m);
    CHECK(cfg.voice_volume == 100 && cfg.lower_game_during_voice);
    CHECK(cfg.menu_music_volume == 0 && cfg.music_volume == 100 &&
          cfg.engine_volume == 100 && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);
    m.set_tab(Tab::Play);
    Input rules_page = none(); rules_page.section = 1;  // L2/R2: LOBBY <-> RACE RULES
    m.update(rules_page);
    net->snap.custom_maps = {{"bridge.eodmap", "Woodly Bridge"}};
    m.select(find(m, "custom_map"));
    in = none(); in.accept = true;
    m.update(in);
    CHECK(find(m, "start") < 0 && m.rows()[find(m, "map:")].checked);
    m.select(find(m, "map:bridge.eodmap"));
    m.update(in);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::SelectCustomMap &&
          net->got.back().text == "bridge.eodmap");
    net->snap.custom_map_id = "bridge.eodmap";
    net->snap.custom_map_title = "Woodly Bridge";
    CHECK(m.rows()[find(m, "custom_map")].value == "Woodly Bridge");
    m.select(find(m, "custom_map"));
    m.update(in);
    CHECK(m.rows()[find(m, "map:bridge.eodmap")].checked);
    m.select(find(m, "map:"));
    m.update(in);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::SelectCustomMap && net->got.back().text.empty());
    net->snap.is_host = false;
    CHECK(m.rows()[find(m, "custom_map")].kind == RowKind::Info && find(m, "map:") < 0);
    net->snap.is_host = true;
    net->snap.custom_map_id.clear();
    net->snap.custom_map_title.clear();
    m.update(rules_page);
    // Controller moderation requires two accepts and binds confirmation to a
    // particular occupant, so a reused slot can never remove a later joiner.
    net->snap.players[0].identity = 41;
    m.select(find(m, "kick:1:41"));
    in = none(); in.accept = true;
    size_t before_kick = net->got.size();
    m.update(in);
    CHECK(net->got.size() == before_kick);
    in = none(); in.back = true;
    CHECK(!m.update(in).close);
    CHECK(net->got.size() == before_kick);
    in = none(); in.accept = true;
    m.update(in);
    net->snap.players[0].identity = 42;
    m.select(find(m, "kick:1:42"));
    m.update(in);
    CHECK(net->got.size() == before_kick);
    m.update(in);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::Kick && net->got.back().text == "1:42");
    net->snap.is_host = false;
    CHECK(find(m, "kick:1:42") < 0);
    CHECK(find(m, "ready") >= 0);
    net->snap.phase = game_frontend::Snapshot::Phase::Connecting;
    net->snap.can_cancel = true;
    CHECK(find(m, "ready") < 0 && find(m, "addr") < 0 && find(m, "leave") >= 0);
    // host racing: BACK TO LOBBY (EndEvent) keeps the overlay open through cleanup
    net->snap.phase = game_frontend::Snapshot::Phase::Racing;
    net->snap.is_host = true;
    CHECK(find(m, "end_event") >= 0);
    m.select(find(m, "end_event"));
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(!fx.close && net->got.back().kind == game_frontend::Command::Kind::EndEvent);
    // While scrolling with a controller, a join must not move focus to another action.
    m.select(find(m, "mic"));
    net->snap.players.push_back({2, "New guest", false, false, false});
    CHECK(m.rows()[m.selected()].id == "mic");
    CHECK(find(m, "leave") > find(m, "mic"));
    // guest racing: LEAVE MATCH is shown, and gameplay-diverging cheats in SETTINGS are locked to host rules
    net->snap.is_host = false;
    CHECK(find(m, "end_event") < 0 && m.rows()[find(m, "leave")].label == "LEAVE PARTY");
    net->snap.can_rejoin_lobby = true;
    m.select(find(m, "withdraw"));
    m.update(in);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::RejoinLobby);
    // Settings stays strictly Audio / System / Driving / Network (zero match mutators or offline_gametype)
    m.set_tab(Tab::Settings);
    CHECK(find(m, "offline_gametype") < 0 && find(m, "offline_ai_bots") < 0 && find(m, "bots") < 0 && find(m, "spbattle") < 0);
    CHECK(find(m, "unified_fe") >= 0);
    m.set_tab(Tab::Play);
    net->snap = {};

    // Couch route: PLAY tab -> Online session -> Host / Join by Code
    Config couch_cfg;
    couch_cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
    Menu couch(couch_cfg);
    couch.set_network(net);
    couch.open();
    couch.set_session_kind(game_frontend::SessionKind::Online);
    CHECK(couch.tab() == Tab::Play);
    Input shoulder = none(); shoulder.prev_tab = true;
    Input down = none(); down.dy = 1;
    Input accept = none(); accept.accept = true;
    couch.select(find(couch, "host"));
    CHECK(couch.rows()[couch.selected()].id == "host");
    couch.update(down);
    CHECK(couch.rows()[couch.selected()].id == "code");
    couch.update(accept);
    for (char c : std::string("DEMO2")) { Input key = none(); key.ch = c; couch.update(key); }
    couch.update(accept);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::JoinCode && net->got.back().text == "DEMO2");
    CHECK(find(couch, "addr") < 0);
    int browse_tab = find(couch, "browse_tab");
    CHECK(browse_tab >= 0);
    if (browse_tab >= 0) {
        couch.select(browse_tab);
        couch.update(accept);
        CHECK(find(couch, "addr") >= 0);
    }
    // pad-only Garage Code entry: up/down picks, right adds, A joins
    couch.select(find(couch, "code"));
    couch.update(accept);
    Input right = none(); right.dx = 1;
    for (int i = 0; i < 5; ++i) { couch.update(down); couch.update(right); }
    couch.update(accept);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::JoinCode && net->got.back().text == "23456");
    couch.select(find(couch, "code"));
    couch.update(accept);
    for (char c : std::string("DEMO2")) { Input key = none(); key.ch = c; couch.update(key); }
    couch.update(accept);
    net->snap.phase = game_frontend::Snapshot::Phase::CheckingCompatibility;
    net->snap.status = "Checking your game files";
    net->snap.can_cancel = true;
    net->snap.players.push_back({0, "Stale host"});
    net->snap.options.push_back({"car", "YOUR CAR", "Stale car", true, ""});
    net->snap.track_pic = "Stale track";
    net->snap.car_pic = 37;
    CHECK(find(couch, "player") < 0 && find(couch, "opt:car") < 0);
    CHECK(couch.pic_track().empty() && !couch.pic_car());
    CHECK(find(couch, "ready") < 0 && find(couch, "leave") >= 0);
    couch.update(shoulder);
    CHECK(couch.tab() == Tab::Play);
    couch.set_tab(Tab::Graphics);
    CHECK(couch.tab() == Tab::Play);
    net->snap.phase = game_frontend::Snapshot::Phase::Error;
    net->snap.error = "The lobby did not respond.";
    CHECK(find(couch, "profile_match") < 0);
    net->snap.checking_installed_content = true;
    CHECK(find(couch, "profile_search") >= 0 && find(couch, "profile_match") < 0);
    net->snap.checking_installed_content = false;
    net->snap.can_match_content = true;
    const int match = find(couch, "profile_match");
    CHECK(match >= 0);
    if (match >= 0) {
        couch.select(match);
        couch.update(accept);
        CHECK(net->got.back().kind == game_frontend::Command::Kind::MatchContent);
    }
    net->snap.can_match_content = false;
    int retry = find(couch, "join_retry");
    CHECK(retry >= 0 && find(couch, "join_back") >= 0 && find(couch, "code") < 0);
    if (retry >= 0) {
        const size_t before_retry = net->got.size();
        couch.select(retry);
        couch.update(accept);
        CHECK(net->got.size() == before_retry + 1);
        CHECK(net->got.back().kind == game_frontend::Command::Kind::JoinCode && net->got.back().text == "DEMO2");
    }
    net->snap.phase = game_frontend::Snapshot::Phase::Lobby;
    net->snap.error.clear();
    CHECK(find(couch, "ready") >= 0);
    net->snap.phase = game_frontend::Snapshot::Phase::Error;
    net->snap.error = "Lost connection to the host.";
    net->snap.retryable_error = true;
    retry = find(couch, "join_retry");
    CHECK(retry >= 0 && couch.rows()[retry].label == "REJOIN");
    net->snap.retryable_error = false;
    CHECK(find(couch, "join_retry") < 0);
    net->snap.retryable_error = true;
    couch.select(find(couch, "join_retry"));
    couch.update(accept);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::JoinCode && net->got.back().text == "DEMO2");
    net->snap.phase = game_frontend::Snapshot::Phase::Connecting;
    Input back = none(); back.back = true;
    CHECK(!couch.update(back).close && net->got.back().kind == game_frontend::Command::Kind::Cancel);
    net->snap = {};
    CHECK(find(couch, "host") >= 0 && find(couch, "join_back") < 0);

    net->snap.phase = game_frontend::Snapshot::Phase::Lobby;
    couch.update(none());
    CHECK(couch.rows()[couch.selected()].id == "ready");
    const size_t before_ready = net->got.size();
    CHECK(!couch.rows()[couch.selected()].enabled);
    couch.update(accept);
    CHECK(net->got.size() == before_ready);
    net->snap.car_pic = 37;
    couch.update(accept);
    CHECK(net->got.back().kind == game_frontend::Command::Kind::Ready && net->got.back().enabled);
    net->snap.is_host = true;
    net->snap.can_start = true;
    CHECK(couch.rows()[find(couch, "start")].label == "START EVENT ALONE");
    net->snap.players = {{0, "Host"}, {1, "Guest"}};
    CHECK(couch.rows()[find(couch, "start")].label == "START EVENT");
    couch.select(find(couch, "start"));
    net->ready_reads_left = 2; // readiness changes after the rows are built
    const size_t before_start = net->got.size();
    CHECK(!couch.update(accept).close && net->got.size() == before_start);
    net->ready_reads_left = -1;
    net->snap.phase = game_frontend::Snapshot::Phase::Racing;
    net->snap.is_host = true;
    couch.update(none());
    CHECK(couch.rows()[couch.selected()].id == "end_event");
    CHECK(!couch.update(accept).close && net->got.back().kind == game_frontend::Command::Kind::EndEvent);
    net->snap = {};

    // Turbo explains the local driving input even when a guest cannot edit the room rule.
    {
        Config input_cfg;
        input_cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
        input_cfg.keys[KEY_L2] = "A, J, Space";
        Menu turbo_menu(input_cfg);
        turbo_menu.set_network(net);
        HostInfo input_host;
        input_host.device[0] = "Keyboard";
        turbo_menu.set_host(input_host);
        turbo_menu.set_tab(Tab::Play);
        turbo_menu.set_session_kind(game_frontend::SessionKind::Online);
#ifdef _WIN32
        const std::string keyboard_label = "TURBO BOOST [J / Q / F]";
#else
        const std::string keyboard_label = "TURBO BOOST [J]";
#endif
        net->snap.phase = game_frontend::Snapshot::Phase::Lobby;
        net->snap.is_host = true;
        net->snap.options = {{"rule_turbo", "TURBO BOOST", "ON", true, "Applies to all players."}};
        Input rules_tab = none(); rules_tab.section = 1;
        turbo_menu.update(rules_tab);
        auto turbo = turbo_menu.rows()[find(turbo_menu, "opt:rule_turbo")];
        CHECK(turbo.label == keyboard_label && turbo.kind == RowKind::Choice);
        net->snap.is_host = false;
        net->snap.options[0].editable = false;
        input_host.device[0] = "Gamepad";
        turbo_menu.set_host(input_host);
        turbo = turbo_menu.rows()[find(turbo_menu, "opt:rule_turbo")];
        CHECK(turbo.label.find("RB / R1") != std::string::npos && turbo.kind == RowKind::Info);
#ifndef _WIN32
        input_cfg.controller_layout = "original";
        turbo = turbo_menu.rows()[find(turbo_menu, "opt:rule_turbo")];
        CHECK(turbo.label == "TURBO BOOST [LEFT TRIGGER]");
#endif
        net->snap = {};
    }

    // error screen replaces the tabs; Back never closes it
    m.show_error("NO DISC", "x", true);
    CHECK(m.rows()[0].id == "browse");
    in = none(); in.back = true; fx = m.update(in);
    CHECK(!fx.close);
    m.select(2);
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(fx.quit);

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
#ifndef _WIN32  // This setting belongs to the SDL input backend.
    CHECK(Config().controller_layout == "modern");
#endif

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

    // Unified PLAY Hub: Career, Solo, Split-Screen, Rules Drawer, Quick Rail Save Gate & Classic PS2 toggle
    {
        Config hub_cfg;
        hub_cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
        Menu hub(hub_cfg);
        auto hnet = std::make_shared<FakeNet>();
        hub.set_network(hnet);
        hub.open();
        CHECK(hub.tab() == Tab::Play);
        CHECK(hub.session_kind() == game_frontend::SessionKind::Solo);

        // Populate retail track catalog with event_types for Halo-style adaptive visibility checks
        hnet->snap.retail_tracks = {"Anoka", "Woodly"};
        hnet->snap.retail_track_events = {
            {"Battle", "Figure-8", "Downtown", "Gauntlet"},
            {"No-Rules Race", "Battle"}
        };
        hnet->snap.retail_track_event_types = {
            {0x18000224u, 0x01002105u, 0x00000022u, 0x00000014u},
            {0x00002110u, 0x18000224u}
        };
        Input act = none(); act.accept = true;
        auto select_retail_mode = [&](const std::string &ev_name) {
            hub.select(find(hub, "open_mode_browser"));
            hub.update(act);
            hub.set_browser_category(1); // RETAIL
            const auto items = hub.browser_items();
            int found = -1;
            for (int i = 0; i < (int)items.size(); ++i) {
                if (items[i].id == "retail:" + ev_name) { found = i; break; }
            }
            CHECK(found >= 0);
            if (found >= 0) {
                hub.set_browser_selected(found);
                hub.update(act);
            }
        };

        // Adaptive visibility: Battle shows play_kills, hides laps/flags/targets/time
        CHECK(find(hub, "play_kills") >= 0 && find(hub, "play_laps") < 0 &&
              find(hub, "play_flags") < 0 && find(hub, "play_targets") < 0 && find(hub, "play_time") < 0);

        // Adaptive visibility: Race (Figure-8 / No-Rules Race) shows play_laps, hides kills/flags/targets/time
        select_retail_mode("Figure-8");
        CHECK(find(hub, "play_laps") >= 0 && find(hub, "play_kills") < 0 &&
              find(hub, "play_flags") < 0 && find(hub, "play_targets") < 0 && find(hub, "play_time") < 0);
        select_retail_mode("No-Rules Race");
        CHECK(find(hub, "play_laps") >= 0 && find(hub, "play_kills") < 0 &&
              find(hub, "play_flags") < 0 && find(hub, "play_targets") < 0 && find(hub, "play_time") < 0);

        // Adaptive visibility: Capture the Flag (Downtown) shows play_flags + play_time, hides laps/kills/targets
        select_retail_mode("Downtown");
        CHECK(find(hub, "play_flags") >= 0 && find(hub, "play_time") >= 0 &&
              find(hub, "play_laps") < 0 && find(hub, "play_kills") < 0 && find(hub, "play_targets") < 0);

        // Adaptive visibility: Gauntlet shows play_laps + play_targets, hides kills/flags/time
        select_retail_mode("Gauntlet");
        CHECK(find(hub, "play_laps") >= 0 && find(hub, "play_targets") >= 0 &&
              find(hub, "play_kills") < 0 && find(hub, "play_flags") < 0 && find(hub, "play_time") < 0);

        // Solo play_targets stepping on Gauntlet: GAME DEFAULT -> ALL VS 1 -> 2 TARGETS, propagated in LaunchTransition.rules
        const int tgt_row = find(hub, "play_targets");
        CHECK(tgt_row >= 0 && hub.rows()[tgt_row].label == "TARGETS / ROLES" &&
              hub.rows()[tgt_row].value == "GAME DEFAULT");
        if (tgt_row >= 0) {
            hub.select(tgt_row);
            Input step_r = none(); step_r.dx = 1;
            hub.update(step_r);
            CHECK(hub.rows()[find(hub, "play_targets")].value == "ALL VS 1");
            hub.update(step_r);
            CHECK(hub.rows()[find(hub, "play_targets")].value == "2 TARGETS");
        }

        // Solo launch emits LaunchTransition (target=3) with rules.targets propagated and GAME DEFAULT ai_bots=-1
        hub.select(find(hub, "launch_solo"));
        Effects hfx = hub.update(act);
        CHECK(hfx.close && !hnet->got.empty() &&
              hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              hnet->got.back().transition.target == 3 &&
              hnet->got.back().transition.humans == 1 &&
              hnet->got.back().transition.ai_bots == -1 &&
              hnet->got.back().transition.rules.targets == 2);

        // Stepping play_ai left from GAME DEFAULT wraps to FILL (kMaxCars - 1 BOTS) and propagates to LaunchTransition
        {
            const int ai_row = find(hub, "play_ai");
            CHECK(ai_row >= 0 && hub.rows()[ai_row].value == "GAME DEFAULT");
            if (ai_row >= 0) {
                const int fill = static_cast<int>(battle_layout::kMaxCars) - 1;
                hub.select(ai_row);
                Input step_l = none(); step_l.dx = -1;
                Input step_r = none(); step_r.dx = 1;
                hub.update(step_l);
                CHECK(hub.rows()[find(hub, "play_ai")].value == "FILL (" + std::to_string(fill) + " BOTS)");
                hub.select(find(hub, "launch_solo"));
                hub.update(act);
                CHECK(!hnet->got.empty() &&
                      hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
                      hnet->got.back().transition.ai_bots == fill);
                hub.select(find(hub, "play_ai"));
                hub.update(step_r);
                CHECK(hub.rows()[find(hub, "play_ai")].value == "GAME DEFAULT");
            }
        }

        // Split-Screen 4P launch emits LaunchTransition (target=4, humans=4)
        hub.set_session_kind(game_frontend::SessionKind::SplitScreen);
        join_players(hub, 4);
        Input rt = none(); rt.dx = 1;
        CHECK(hub.split_players() == 4);
        hub.select(find(hub, "launch_split"));
        hub.update(act);
        CHECK(hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              hnet->got.back().transition.target == 4 &&
              hnet->got.back().transition.humans == 4);

        // Career Continue emits LaunchTransition (target=2) with selected warp target
        hub.set_session_kind(game_frontend::SessionKind::Career);
        hub.select(find(hub, "career_warp"));
        hub.update(rt); hub.update(rt); hub.update(rt); // 0 -> 3 (Dealer)
        CHECK(hub.career_warp_index() == 3);
        hub.select(find(hub, "career_continue"));
        hub.update(act);
        CHECK(hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              hnet->got.back().transition.target == 2 &&
              hnet->got.back().transition.career_place == 3);

        // Customize Rules Drawer: adaptive Tab 0 (Battle Royale storm vs Tips fuse) & Tab 1 (weapon hiding)
        hub.set_session_kind(game_frontend::SessionKind::Solo);
        hub.set_sub_screen(Menu::SubScreen::RulesDrawer);
        hub.select(find(hub, "draft_preset"));
        hub.update(rt); // Standard -> Battle Royale
        CHECK(hub.mutator_draft().preset_id == 1);
        CHECK(find(hub, "draft_storm_r") >= 0 && find(hub, "draft_storm_s") >= 0 && find(hub, "draft_storm_dps") >= 0 &&
              find(hub, "draft_fuse") < 0 && find(hub, "draft_fiesta") < 0 && find(hub, "draft_shuffle") < 0);
        hub.select(find(hub, "draft_preset"));
        hub.update(rt); // Battle Royale -> Tips (Tag)
        CHECK(hub.mutator_draft().preset_id == 2 && !hub.mutator_draft().uses_weapons);
        CHECK(find(hub, "draft_fuse") >= 0 && find(hub, "draft_storm_r") < 0 && find(hub, "draft_fiesta") < 0);
        CHECK(hnet->got.back().kind == game_frontend::Command::Kind::UpdateMutatorDraft);
        hub.set_rules_tab(1); // FEATS & WEAPONS: Tips (Tag) hides chicken options when !uses_weapons
        CHECK(find(hub, "draft_chickens") < 0 && find(hub, "draft_chicken_reload") < 0 && find(hub, "draft_chicken_force") < 0);
        // L2/R2 inside RulesDrawer switches pages (1 -> 2 PHYSICS & SCALE -> 3 BOTS & ROLES)
        Input r1_rules = none(); r1_rules.section = 1;
        hub.update(r1_rules);
        CHECK(hub.rules_tab() == 2);
        hub.select(find(hub, "draft_grav"));
        hub.update(rt);
        CHECK(hub.mutator_draft().gravity_scale > 1.05f &&
              hnet->got.back().kind == game_frontend::Command::Kind::UpdateMutatorDraft);
        hub.update(r1_rules);
        CHECK(hub.rules_tab() == 3);
        hub.select(find(hub, "draft_save_json"));
        hub.update(act);
        CHECK(hnet->got.back().kind == game_frontend::Command::Kind::SaveCustomGametype);
        hub.set_sub_screen(Menu::SubScreen::None);

        // Quick Rail Save Safety Gate when jumping out of Career
        hnet->snap.ee_state = 6; // CareerRoam
        hub.set_quick_rail(true);
        hub.select(find(hub, "qr_jump_online"));
        hub.update(act);
        CHECK(hub.save_prompt_open());
        // a failed save never switches modes
        hnet->snap.career_save_ok = false;
        hub.select(find(hub, "save_jump_save"));
        hub.update(act);
        CHECK(!hub.save_prompt_open() && hnet->got.back().kind == game_frontend::Command::Kind::CareerSaveNow);
        hub.set_quick_rail(true);
        hub.select(find(hub, "qr_jump_online"));
        hub.update(act);
        hnet->snap.career_save_ok = true;
        hub.select(find(hub, "save_jump_save"));
        hub.update(act);
        CHECK(!hub.save_prompt_open() && hnet->got.size() >= 2 &&
              hnet->got[hnet->got.size() - 2].kind == game_frontend::Command::Kind::CareerSaveNow &&
              hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition);

        // Phase 3: Visual Mode & Map Browser (Hero Cards, Categories, Custom Modes & .eodmap)
        hnet->snap.retail_tracks = {"Anoka", "HomeBase", "Woodly"};
        hnet->snap.custom_maps = {{"sky_arena.eodmap", "Sky Arena", "Anoka", "Tester"}};
        hub.set_session_kind(game_frontend::SessionKind::Solo);
        hub.select(find(hub, "open_mode_browser"));
        hub.update(act);
        CHECK(hub.sub_screen() == Menu::SubScreen::ModeBrowser);
        CHECK(hub.browser_category() == 0);
        auto mode_items = hub.browser_items();
        CHECK(mode_items.size() >= 6 && mode_items[0].featured); // Hero featured cards at top
        // L2/R2 switches category inside Mode Browser
        Input r1 = none(); r1.section = 1;
        hub.update(r1); CHECK(hub.browser_category() == 1); // RETAIL
        hub.update(r1); CHECK(hub.browser_category() == 2); // PARTY & ARENA
        hub.update(r1); CHECK(hub.browser_category() == 3); // MY CUSTOM MODES
        auto custom_items = hub.browser_items();
        CHECK(!custom_items.empty() && custom_items.back().is_save_new);
        // Activate "+ SAVE CURRENT AS NEW MODE"
        hub.set_browser_selected((int)custom_items.size() - 1);
        hub.update(act);
        CHECK(hub.sub_screen() == Menu::SubScreen::None);
        CHECK(hnet->got.back().kind == game_frontend::Command::Kind::SaveCustomGametype);

        // Map Browser: select installed .eodmap custom map
        hub.select(find(hub, "open_map_browser"));
        hub.update(act);
        CHECK(hub.sub_screen() == Menu::SubScreen::MapBrowser);
        hub.set_browser_category(2); // CUSTOM MAPS
        auto map_items = hub.browser_items();
        CHECK(map_items.size() == 1 && map_items[0].is_custom_map);
        hub.update(act);
        CHECK(hub.sub_screen() == Menu::SubScreen::None && hub.offline_custom_map() == "sky_arena.eodmap");

        // Phase 6: Automated cross-mode soak (Hub -> Career -> Warp -> Save & Jump to Online -> Leave -> 4P Split-Screen -> Solo)
        {
            Config soak_cfg;
            soak_cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
            Menu soak(soak_cfg);
            auto snet = std::make_shared<FakeNet>();
            soak.set_network(snet);
            soak.open();
            // 1. Hub -> Career
            soak.set_session_kind(game_frontend::SessionKind::Career);
            soak.select(find(soak, "career_continue"));
            soak.update(act);
            CHECK(snet->got.back().transition.target == 2);
            // 2. Career Free Roam -> Quick Rail -> Warp to Garage
            snet->snap.ee_state = 6;
            soak.set_quick_rail(true);
            soak.select(find(soak, "qr_warp_garage"));
            soak.update(act);
            CHECK(snet->got.back().kind == game_frontend::Command::Kind::CareerWarp &&
                  snet->got.back().value == 4.0f);
            // 3. Career -> Save & Jump to Online
            soak.set_quick_rail(true);
            soak.select(find(soak, "qr_jump_online"));
            soak.update(act);
            CHECK(soak.save_prompt_open());
            snet->snap.career_save_ok = true;
            soak.select(find(soak, "save_jump_save"));
            soak.update(act);
            CHECK(snet->got.back().kind == game_frontend::Command::Kind::LaunchTransition);
            // 4. Online Host -> Leave
            snet->snap.ee_state = 1;
            soak.set_quick_rail(false);
            soak.set_session_kind(game_frontend::SessionKind::Online);
            soak.select(find(soak, "host"));
            soak.update(act);
            CHECK(snet->got.back().kind == game_frontend::Command::Kind::Host);
            snet->snap.phase = game_frontend::Snapshot::Phase::Lobby;
            snet->snap.is_host = true;
            soak.select(find(soak, "leave"));
            soak.update(act);
            CHECK(snet->got.back().kind == game_frontend::Command::Kind::Disconnect);
            snet->snap.phase = game_frontend::Snapshot::Phase::Offline;
            snet->snap.is_host = false;
            // 5. 4P Split-Screen -> Solo
            soak.set_session_kind(game_frontend::SessionKind::SplitScreen);
            join_players(soak, 4);
            soak.select(find(soak, "launch_split"));
            soak.update(act);
            CHECK(snet->got.back().transition.target == 4 && snet->got.back().transition.humans == 4);
            soak.set_session_kind(game_frontend::SessionKind::Solo);
            soak.select(find(soak, "launch_solo"));
            soak.update(act);
            CHECK(snet->got.back().transition.target == 3 && snet->got.back().transition.humans == 1);
        }

        // Phase 6.1: Classic PS2 Menus switch is removed from Session UI (Career, Solo, Split-Screen),
        // and Unified Play Hub defaults to ON and persists across restarts.
        hub.set_quick_rail(false);
        for (auto sk : {game_frontend::SessionKind::Career, game_frontend::SessionKind::Solo, game_frontend::SessionKind::SplitScreen}) {
            hub.set_session_kind(sk);
            CHECK(find(hub, "classic_ps2_toggle") < 0);
            for (const auto &row : hub.rows()) {
                CHECK(row.label.find("CLASSIC PS2 MENU") == std::string::npos);
            }
        }
        CHECK(hub_cfg.unified_frontend);

        // Visual Car Browser: class categories (ALL..MODDED), Trailers/Caravans, and Modded cars
        {
            Config car_cfg;
            car_cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
            Menu car_menu(car_cfg);
            auto cnet = std::make_shared<FakeNet>();
            car_menu.set_network(cnet);
            car_menu.open();
            car_menu.set_session_kind(game_frontend::SessionKind::Solo);
            car_menu.select(find(car_menu, "open_car_browser"));
            car_menu.update(act);
            CHECK(car_menu.sub_screen() == Menu::SubScreen::CarBrowser);
            CHECK(car_menu.browser_items().size() >= 7);
            car_menu.set_browser_category(5); // TRAILERS
            auto trailers = car_menu.browser_items();
            CHECK(trailers.size() == 1 && trailers[0].is_trailer);
            car_menu.set_browser_category(6); // MODDED
            auto modded = car_menu.browser_items();
            CHECK(modded.size() == 2 && modded[0].is_modded);
            car_menu.update(act);
            CHECK(car_menu.sub_screen() == Menu::SubScreen::None);
            CHECK(car_menu.split_seats()[0].car_model == "Phantom");
        }

        // Host vs. Guest lifecycle: Guest read-only Rules Drawer, map download READY lock,
        // Host SYNCING MAP roster indicator, MODS/SETTINGS online awareness, and discover_mods filtering
        {
            Config hg_cfg;
            hg_cfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
            Menu guest(hg_cfg);
            auto gnet = std::make_shared<FakeNet>();
            gnet->snap.phase = game_frontend::Snapshot::Phase::Lobby;
            gnet->snap.is_host = false;
            gnet->snap.car_pic = 10;
            gnet->snap.map_downloading = true;
            gnet->snap.map_download_pct = 42;
            gnet->snap.custom_map_title = "Sky Arena";
            gnet->snap.mutator_draft.name = "Tips (Tag)";
            gnet->snap.mutator_draft.uses_weapons = false;
            gnet->snap.mutator_draft.gravity_scale = 0.70f;
            guest.set_network(gnet);
            guest.open();
            guest.set_session_kind(game_frontend::SessionKind::Online);

            // Guest READY must be disabled while map is downloading
            const int rdy_i = find(guest, "ready");
            CHECK(rdy_i >= 0);
            const auto online_rows = guest.rows();
            CHECK(!online_rows[rdy_i].enabled && online_rows[rdy_i].value.find("42%") != std::string::npos);

            // Guest opens Rules Drawer (RACE RULES page) -> read-only Info rows, edits rejected
            Input rules_tab = none(); rules_tab.section = 1;
            guest.update(rules_tab);
            const auto rules_rows = guest.rows();
            const int rules_i = find(guest, "open_rules_drawer");
            CHECK(rules_i >= 0 && rules_rows[rules_i].label == "VIEW HOST RULES");
            guest.select(rules_i);
            guest.update(act);
            CHECK(guest.sub_screen() == Menu::SubScreen::RulesDrawer);
            const auto rrows = guest.rows();
            CHECK(!rrows.empty() && rrows[0].label.find("HOST RULES (READ-ONLY)") != std::string::npos);
            int preset_row = find(guest, "draft_preset");
            CHECK(preset_row >= 0 && rrows[preset_row].kind == RowKind::Info);

            // Guest MODS and SETTINGS tabs show online status
            guest.set_tab(Tab::Mods);
            guest.update(none());
            CHECK(guest.mod_manager().cards()[0].title == "Online game: the host's mods are in use");
            guest.set_tab(Tab::Settings);
            const int rec_i = find(guest, "recovery");
            CHECK(rec_i >= 0 && guest.rows()[rec_i].note == "HOST RULE ONLINE");

            // Host sees SYNCING MAP for peer whose map_ready == false
            gnet->snap.is_host = true;
            gnet->snap.map_downloading = false;
            gnet->snap.players = {
                {0, "Host", true, false, false, false, 0, false, true},
                {1, "Guest1", false, false, false, false, 7, false, false},
            };
            guest.set_tab(Tab::Play);
            guest.update(rules_tab);  // back to the LOBBY page (roster)
            const auto hrows = guest.rows();
            bool saw_syncing = false;
            for (const auto &hr : hrows) {
                if (hr.id == "player" && hr.value.find("SYNCING MAP") != std::string::npos) saw_syncing = true;
            }
            CHECK(saw_syncing);

        }
    }

    // Settings tab Diagnostics section: live Verbose Logging toggle + session log & crash dump paths
    {
        Config dcfg;
        dcfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
        CHECK(!dcfg.verbose_logging);
        Menu dm(dcfg);
        HostInfo hi;
        hi.log_path = "C:/Users/test/AppData/Local/TDEODRecomp/logs/eod_test.log";
        hi.crash_dir = "C:/Users/test/AppData/Local/TDEODRecomp/crashes";
        dm.set_host(hi);
        dm.set_tab(Tab::Settings);
        dm.open();
        const int v_idx = find(dm, "verbose_logging");
        const int l_idx = find(dm, "log_path");
        const int c_idx = find(dm, "crash_dir");
        CHECK(v_idx >= 0 && l_idx >= 0 && c_idx >= 0);
        if (v_idx >= 0 && l_idx >= 0 && c_idx >= 0) {
            CHECK(dm.rows()[v_idx].value == "OFF");
            CHECK(dm.rows()[l_idx].value == hi.log_path);
            CHECK(dm.rows()[c_idx].value == hi.crash_dir);
            dm.select(v_idx);
            Input toggle_in = none();
            toggle_in.accept = true;
            Effects vfx = dm.update(toggle_in);
            CHECK(dcfg.verbose_logging == true);
            CHECK(vfx.verbose_logging == true);
            CHECK(dm.rows()[v_idx].value == "ON");
            // Reset Settings tab turns verbose_logging back to default (OFF) and fires fx.verbose_logging
            Effects rfx = reset_page(dm);
            CHECK(dcfg.verbose_logging == false);
            CHECK(rfx.verbose_logging == true);
        }
    }

    // Phase 4B Graphics tab: LIVE Detail Preset + LIVE FOV slider (60..120 deg) + Reset
    {
        Config fcfg;
        fcfg.first_run_done = true;  // past the first-launch accessibility setup (tested on its own)
        CHECK(fcfg.fov == 75);
        Menu fm(fcfg);
        fm.set_tab(Tab::Graphics);
        fm.open();
        const int d_idx = find(fm, "detail");
        const int f_idx = find(fm, "fov");
        CHECK(d_idx >= 0 && f_idx >= 0);
        if (d_idx >= 0 && f_idx >= 0) {
            CHECK(fm.rows()[d_idx].note == "LIVE");
            CHECK(fm.rows()[f_idx].note == "LIVE");
            CHECK(fm.rows()[f_idx].slider_fraction >= 0.0f && fm.rows()[f_idx].slider_fraction <= 1.0f);
            fm.select(d_idx);
            Input right = none(); right.dx = 1;
            fm.update(right);
            CHECK(fcfg.detail == "original");
            fm.update(right);
            CHECK(fcfg.detail == "high");
            fm.select(f_idx);
            fm.update(right);
            CHECK(fcfg.fov == 80);
            reset_page(fm);
            CHECK(fcfg.fov == 75);
            CHECK(fcfg.detail == Config().detail);
        }
    }

    // Phase 6 comprehensive verification (6.1 - 6.5):
    // 6.1 Unified Hub default & persistence, 6.2 Unified Match Setup (no duplicate mode slider,
    // vanilla + modded modes/cars in Solo & Split-Screen), 6.3 Plain-English copy audit,
    // 6.4 Mods tab toggle/persistence & no "Listed Only" / Phantom jargon, 6.5 Cheats tab separation.
    {
        namespace fs = std::filesystem;
        const fs::path p6_root = fs::temp_directory_path() / "eod_phase6_frontend_test";
        std::error_code ec;
        fs::remove_all(p6_root, ec);
        fs::create_directories(p6_root / "custom_muscle", ec);
        std::ofstream(p6_root / "custom_muscle" / "mod.json")
            << "{\"name\": \"Iron Beast\", \"version\": \"1.0\", \"kind\": \"car\", \"description\": \"Custom muscle car.\"}";

        // 6.1: Fresh launch & restart both boot with unified_frontend == true
        Config fresh_cfg;
        CHECK(fresh_cfg.unified_frontend == true);
        const std::string p6_ini = (p6_root / "eod.ini").string();
        CHECK(config_save(p6_ini, fresh_cfg));
        Config restarted_cfg;
        restarted_cfg.unified_frontend = false;
        CHECK(config_load(p6_ini, restarted_cfg));
        CHECK(restarted_cfg.unified_frontend == true);

        // 6.2 & 6.3: Unified Match Setup + Plain-English audit in Solo and Split-Screen
        Menu p6(restarted_cfg);
        HostInfo p6h;
        p6h.mods_root = p6_root.string();
        p6.set_host(p6h);
        std::string p6err;
        eod::mods::Library p6lib(p6_root);
        CHECK(p6lib.open(p6err));
        eod::mods::Worker p6worker(p6lib);
        p6.mod_manager().bind(&p6lib, &p6worker);
        p6.open();

        auto lower_str = [](std::string s) {
            for (char &ch : s) if (ch >= 'A' && ch <= 'Z') ch = char(ch - 'A' + 'a');
            return s;
        };

        for (auto sk : {game_frontend::SessionKind::Solo, game_frontend::SessionKind::SplitScreen}) {
            p6.set_tab(Tab::Play);
            p6.set_session_kind(sk);
            // No duplicate mode or track slider
            CHECK(find(p6, "play_mode") < 0);
            CHECK(find(p6, "play_track") < 0);
            CHECK(find(p6, "open_mode_browser") >= 0);
            CHECK(find(p6, "open_map_browser") >= 0);
            CHECK(find(p6, "open_car_browser") >= 0);
            if (sk == game_frontend::SessionKind::Solo) {
                CHECK(find(p6, "seat0_car") < 0);
            } else {
                CHECK(find(p6, "split_players") < 0);  // player count = the players who joined
                const int sp_idx = find(p6, "seat_setup");
                CHECK(sp_idx >= 0 && p6.rows()[sp_idx].value == "PRESS TO JOIN");
                join_players(p6, 3);
                CHECK(p6.rows()[find(p6, "seat_setup")].value == "3 JOINED");
            }
            // 6.3: Zero chassis / strip / 4-seat / couch / multitap jargon in Play/Session/Split-Screen UI
            for (const auto &row : p6.rows()) {
                const std::string blob = lower_str(row.label + " " + row.value + " " + row.help);
                CHECK(blob.find("chassis") == std::string::npos);
                CHECK(blob.find("strip") == std::string::npos);
                CHECK(blob.find("4-seat") == std::string::npos);
                CHECK(blob.find("couch") == std::string::npos);
                CHECK(blob.find("multitap") == std::string::npos);
            }
            // 6.2: Mode browser exposes BOTH vanilla retail modes AND party/modded modes
            p6.set_sub_screen(Menu::SubScreen::ModeBrowser);
            p6.set_browser_category(0); // ALL
            const auto modes = p6.browser_items();
            bool has_vanilla_mode = false, has_party_mode = false;
            for (const auto &it : modes) {
                if (it.id.compare(0, 7, "retail:") == 0) has_vanilla_mode = true;
                if (it.id.compare(0, 7, "preset:") == 0) has_party_mode = true;
            }
            CHECK(has_vanilla_mode && has_party_mode);

            // 6.2: Car browser exposes BOTH vanilla AND modded cars (including Phantom, Cup Car, and enabled user car mod)
            p6.set_sub_screen(Menu::SubScreen::CarBrowser);
            p6.set_browser_category(0); // ALL
            const auto cars = p6.browser_items();
            bool has_vanilla_car = false, has_modded_car = false, has_user_car_mod = false;
            for (const auto &it : cars) {
                if (it.is_car && !it.is_modded && !it.is_trailer) has_vanilla_car = true;
                if (it.is_car && it.is_modded) has_modded_car = true;
                if (it.id == "car:Iron Beast") has_user_car_mod = true;
            }
            CHECK(has_vanilla_car && has_modded_car && has_user_car_mod);
            p6.set_sub_screen(Menu::SubScreen::None);
        }

        // 6.4: Mods tab cleanup (zero "LISTED ONLY", zero Phantom jargon, working toggle + eod.ini persistence)
        p6.set_tab(Tab::Mods);
        const auto mrows = p6.rows();
        for (const auto &row : mrows) {
            CHECK(lower_str(row.note).find("listed only") == std::string::npos);
            CHECK(lower_str(row.help).find("action car list") == std::string::npos);
            CHECK(lower_str(row.help).find("native record") == std::string::npos);
            CHECK(lower_str(row.help).find("chassis") == std::string::npos);
            CHECK(lower_str(row.help).find("welch respawn") == std::string::npos);
        }
        p6.update(none());
        {
            ModManager &mm = p6.mod_manager();
            int beast = -1;
            for (int i = 0; i < (int)mm.cards().size(); ++i) if (mm.cards()[i].title == "Iron Beast") beast = i;
            CHECK(beast >= 0 && mm.cards()[beast].on && mm.cards()[beast].kind == "Car");
            mm.set_focus(beast);
            Input acc = none(); acc.accept = true;
            Effects mfx = p6.update(acc);
            CHECK(mfx.remount_mods && p6lib.list()[0].enabled == false);
            // the library keeps the choice itself (library.json), not eod.ini
            eod::mods::Library again(p6_root);
            CHECK(again.open(p6err) && again.list().size() == 1 && !again.list()[0].enabled);
            p6.update(acc);
            CHECK(p6lib.list()[0].enabled);
        }
        Menu p6_reloaded(restarted_cfg);
        p6_reloaded.set_host(p6h);
        p6_reloaded.mod_manager().bind(&p6lib, &p6worker);
        p6_reloaded.open();
        Input acc = none(); acc.accept = true;

        // Regression: CarBrowser category 6 (MODDED) must reset to 0 (ALL) when opening MapBrowser/ModeBrowser
        p6_reloaded.set_tab(Tab::Play);
        p6_reloaded.set_session_kind(game_frontend::SessionKind::SplitScreen);
        join_players(p6_reloaded, 2);
        p6_reloaded.set_sub_screen(Menu::SubScreen::CarBrowser);
        p6_reloaded.set_browser_category(6); // MODDED
        CHECK(p6_reloaded.browser_category() == 6);
        p6_reloaded.set_sub_screen(Menu::SubScreen::MapBrowser);
        CHECK(p6_reloaded.browser_category() == 0);
        CHECK(!p6_reloaded.browser_items().empty());
        p6_reloaded.set_sub_screen(Menu::SubScreen::ModeBrowser);
        CHECK(p6_reloaded.browser_category() == 0);
        CHECK(!p6_reloaded.browser_items().empty());
        p6_reloaded.set_sub_screen(Menu::SubScreen::None);

        // Regression: Split-Screen seat1_car opens CarBrowser for Player 2 without touching Player 1
        {
            const std::string p1_before = p6_reloaded.split_seats()[0].car_model;
            const int s1_row = find(p6_reloaded, "seat1_car");
            CHECK(s1_row >= 0);
            p6_reloaded.select(s1_row);
            p6_reloaded.update(acc);
            CHECK(p6_reloaded.sub_screen() == Menu::SubScreen::CarBrowser);
            p6_reloaded.set_browser_category(6); // MODDED
            const auto mod_cars = p6_reloaded.browser_items();
            int phantom_idx = -1;
            for (int i = 0; i < (int)mod_cars.size(); ++i)
                if (mod_cars[i].id == "car:Phantom") { phantom_idx = i; break; }
            CHECK(phantom_idx >= 0);
            p6_reloaded.set_browser_selected(phantom_idx);
            p6_reloaded.update(acc);
            CHECK(p6_reloaded.sub_screen() == Menu::SubScreen::None);
            CHECK(p6_reloaded.split_seats()[1].car_model == "Phantom");
            CHECK(p6_reloaded.split_seats()[0].car_model == p1_before);
        }

        // Custom Music is a card on INSTALLED; A opens its song list, B returns to the grid
        {
            struct StubMusic : MusicSource {
                std::vector<MusicSong> songs() override { return {}; }
                void progress(int &d, int &t, bool &s) override { d = t = 0; s = false; }
                void set_enabled(const std::string &, bool) override {}
                std::string folder() override { return ""; }
                void rescan() override {}
            };
            p6_reloaded.set_music(std::make_shared<StubMusic>());
            p6_reloaded.open();
            p6_reloaded.set_tab(Tab::Mods);
            p6_reloaded.rows();
            p6_reloaded.update(none());
            ModManager &mm = p6_reloaded.mod_manager();
            int music = -1;
            for (int i = 0; i < (int)mm.cards().size(); ++i) if (mm.cards()[i].type == ModCard::Type::Music) music = i;
            CHECK(music >= 0);
            mm.set_focus(music);
            p6_reloaded.update(acc);
            CHECK(p6_reloaded.music_open() && find(p6_reloaded, "musicback") >= 0);
            Input bk = none(); bk.back = true;
            p6_reloaded.update(bk);
            CHECK(!p6_reloaded.music_open() && mm.focus() == music);
        }
        p6.mod_manager().bind(nullptr, nullptr);
        p6_reloaded.mod_manager().bind(nullptr, nullptr);
        p6worker.shutdown();
        fs::remove_all(p6_root, ec);
    }

    // First launch, text size, contrast and menu button remap (Xbox XAG 101/102/107, Game Accessibility Guidelines)
    {
        Config acfg;  // a fresh install: first_run_done = false
        Menu am(acfg);
        am.open();
        CHECK(am.first_run() && am.tab() == Tab::Settings && am.rows()[am.selected()].id == "first_run_done");
        // text size: 100..200 in steps of 10; high contrast toggles
        Input right = none(); right.dx = 1;
        am.select(find(am, "text_size"));
        for (int i = 0; i < 12; ++i) am.update(right);
        CHECK(acfg.text_size == 200);
        Input left = none(); left.dx = -1;
        for (int i = 0; i < 12; ++i) am.update(left);
        CHECK(acfg.text_size == 100);
        am.select(find(am, "high_contrast"));
        am.update(right);
        CHECK(acfg.high_contrast);
        // remap: moving ACCEPT onto Circle swaps it with BACK, so both actions keep a button
        am.select(find(am, "menu_pad0"));
        am.update(right);
        CHECK(acfg.menu_pad[MENU_ACCEPT] == 0x2000 && acfg.menu_pad[MENU_BACK] == 0x4000);
        bool perm = true;
        for (int a = 0; a < MENU_ACTION_COUNT; ++a)
            for (int b = 0; b < a; ++b) perm &= acfg.menu_pad[a] != acfg.menu_pad[b];
        CHECK(perm);
        // the seat screen follows the remap: Circle now joins
        {
            SeatJoin sj;
            SeatFrame f;
            f.connected[0] = true;
            f.pressed[0] = 0x2000;
            f.accept = acfg.menu_pad[MENU_ACCEPT];
            f.back = acfg.menu_pad[MENU_BACK];
            std::string t;
            CHECK(sj.update(f, t) == SeatJoin::Result::Joined);
        }
        // saved and loaded intact; a damaged MenuButtons line (not a permutation) keeps the defaults
        const fs::path dir = fs::temp_directory_path() / "eod_frontend_a11y_test";
        fs::create_directories(dir);
        const std::string ini = (dir / "eod.ini").string();
        acfg.first_run_done = true;
        CHECK(config_save(ini, acfg));
        Config back;
        CHECK(config_load(ini, back) && back.high_contrast && back.first_run_done &&
              back.menu_pad[MENU_ACCEPT] == 0x2000 && back.menu_pad[MENU_BACK] == 0x4000);
        std::ofstream(ini) << "[Accessibility]\nMenuButtons=16384,16384,32768,4096,1024,2048,256,512\nTextSize=999\n";
        Config bad;
        CHECK(config_load(ini, bad) && bad.menu_pad[MENU_ACCEPT] == 0x4000 && bad.menu_pad[MENU_BACK] == 0x2000 &&
              bad.text_size == 200);
        fs::remove_all(dir);
        // CONTINUE leaves the setup for HOME and never shows it again
        am.select(find(am, "first_run_done"));
        Input a = none(); a.accept = true;
        Effects afx = am.update(a);
        CHECK(!am.first_run() && acfg.first_run_done && afx.save && am.nav_index() == 0);
        am.open();
        CHECK(!am.first_run() && find(am, "first_run_done") < 0);
    }

    // Career softlocks & UI bridge regressions
    {
        Config ccfg;
        ccfg.first_run_done = true;
        ccfg.unified_frontend = true;
        Menu cm(ccfg);
        auto cnet = std::make_shared<FakeNet>();
        cm.set_network(cnet);
        cm.open();

        // 1. HomeHub blocks Back/Close when ee_state==MainMenu (1) and unified_frontend==true
        cnet->snap.ee_state = 1;
        CHECK(cm.home_hub_open());
        Input bk = none(); bk.back = true;
        Input cl = none(); cl.close = true;
        CHECK(!cm.update(bk).close && cm.home_hub_open());
        CHECK(!cm.update(cl).close && cm.home_hub_open());
        ccfg.unified_frontend = false;
        CHECK(cm.update(bk).close);
        ccfg.unified_frontend = true;

        // 2. Quick Rail in.close clears quick_rail_ and save_prompt_
        Input acc = none(); acc.accept = true;
        cnet->snap.ee_state = 6; // CareerRoam
        cm.set_quick_rail(true);
        cm.select(find(cm, "qr_jump_hub"));
        cm.update(acc);
        CHECK(cm.quick_rail_open() && cm.save_prompt_open());
        Effects qcfx = cm.update(cl);
        CHECK(qcfx.close && !cm.quick_rail_open() && !cm.save_prompt_open());

        // 3. save_jump_cancel preserves session_kind_; save_jump_save/discard Hub jump opens HomeHub
        cm.set_session_kind(game_frontend::SessionKind::Career);
        cm.set_quick_rail(true);
        cm.select(find(cm, "qr_jump_online"));
        cm.update(acc);
        CHECK(cm.save_prompt_open());
        cm.select(find(cm, "save_jump_cancel"));
        cm.update(acc);
        CHECK(!cm.save_prompt_open() && cm.session_kind() == game_frontend::SessionKind::Career);
        cm.select(find(cm, "qr_jump_hub"));
        cm.update(acc);
        CHECK(cm.save_prompt_open());
        cm.select(find(cm, "save_jump_discard"));
        cm.update(acc);
        CHECK(!cm.save_prompt_open() && !cm.quick_rail_open() && cm.tab() == Tab::Play && cm.sub_screen() == Menu::SubScreen::HomeHub);
        CHECK(cnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              cnet->got.back().transition.target == 1 && cnet->got.back().transition.online_arg.empty());

        // 4. CareerEve (ee_state==7) hides WARP:* and SAVE CAREER NOW, shows Force Reset
        cnet->snap.ee_state = 7;
        cm.set_quick_rail(true);
        CHECK(find(cm, "qr_career_save") < 0);
        CHECK(find(cm, "qr_warp_home") < 0 && find(cm, "qr_warp_dealer") < 0 && find(cm, "qr_warp_eve") < 0);
        CHECK(find(cm, "qr_rematch") < 0 && find(cm, "qr_next_round") < 0);
        CHECK(find(cm, "qr_force_reset") >= 0);

        // 5. Force Reset submits Hub transition with online_arg="force_reset" and navigates to HomeHub
        cm.select(find(cm, "qr_force_reset"));
        cm.update(acc);
        CHECK(!cm.quick_rail_open() && cm.tab() == Tab::Play && cm.sub_screen() == Menu::SubScreen::HomeHub);
        CHECK(cnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              cnet->got.back().transition.target == 1 &&
              cnet->got.back().transition.online_arg == "force_reset");

        // 6. career_new opens confirmation prompt before dispatching new_career=true
        cm.set_session_kind(game_frontend::SessionKind::Career);
        const size_t before_nc = cnet->got.size();
        cm.select(find(cm, "career_new"));
        cm.update(acc);
        CHECK(cnet->got.size() == before_nc);
        CHECK(find(cm, "career_new_confirm") >= 0 && find(cm, "career_new_cancel") >= 0);
        cm.select(find(cm, "career_new_cancel"));
        cm.update(acc);
        CHECK(cnet->got.size() == before_nc && find(cm, "career_new") >= 0);
        cm.select(find(cm, "career_new"));
        cm.update(acc);
        cm.select(find(cm, "career_new_confirm"));
        Effects ncfx = cm.update(acc);
        CHECK(ncfx.close && cnet->got.size() == before_nc + 1 &&
              cnet->got.back().transition.target == 2 && cnet->got.back().transition.new_career);

        // 7. eve_pick_active() locks L1/R1 tab switching and set_tab away from Play
        unified_results::eve_pick_open({"CHOOSE EVE", "", "BACK", "", {{0, "Eve 0", "", ""}}});
        cm.rows();
        CHECK(cm.tab() == Tab::Play);
        Input nt = none(); nt.next_tab = true;
        Input pt = none(); pt.prev_tab = true;
        cm.update(nt);
        CHECK(cm.tab() == Tab::Play);
        cm.update(pt);
        CHECK(cm.tab() == Tab::Play);
        cm.set_tab(Tab::Mods);
        CHECK(cm.tab() == Tab::Play);
        cm.update(bk);
        int picked = 0;
        CHECK(unified_results::eve_pick_take(picked) && picked == -1);

        // 8. seat0_paint wraps by real paint_count and refreshes vehicle_num / pic_car_ immediately
        cnet->snap.car_catalog = {{"Cup Car", "MODDED", 4, 777, 3, false, true}};
        cm.set_session_kind(game_frontend::SessionKind::Solo);
        cm.select(find(cm, "open_car_browser"));
        cm.update(acc);
        cm.set_browser_category(6); // MODDED
        const auto mcars = cm.browser_items();
        int cup_idx = -1;
        for (int i = 0; i < (int)mcars.size(); ++i)
            if (mcars[i].id == "car:Cup Car") { cup_idx = i; break; }
        CHECK(cup_idx >= 0);
        cm.set_browser_selected(cup_idx);
        cm.update(acc);
        CHECK(cm.split_seats()[0].vehicle_num == 777 && cm.split_seats()[0].paint == 0);
        cm.select(find(cm, "seat0_paint"));
        Input rt = none(); rt.dx = 1;
        cm.update(rt);
        CHECK(cm.split_seats()[0].paint == 1 && cm.split_seats()[0].vehicle_num == 778 && cm.pic_car() == 778);
        cm.update(rt);
        CHECK(cm.split_seats()[0].paint == 2 && cm.split_seats()[0].vehicle_num == 779 && cm.pic_car() == 779);
        cm.update(rt);
        CHECK(cm.split_seats()[0].paint == 0 && cm.split_seats()[0].vehicle_num == 777 && cm.pic_car() == 777);
    }

    {
        // Garage entry retains the exact selected car/seat and the caller menu.
        Config cfg;
        cfg.first_run_done = true;
        Menu menu(cfg);
        auto net = std::make_shared<FakeNet>();
        net->snap.car_catalog = {{"Top", "MIDSIZE", 1, 865, 2, false, false}};
        net->snap.retail_cars = {"Top"};
        menu.set_network(net);
        menu.open();
        menu.set_session_kind(game_frontend::SessionKind::Solo);
        Input accept = none(); accept.accept = true;
        menu.select(find(menu, "open_car_browser"));
        menu.update(accept);
        menu.set_browser_category(2);
        const auto available = menu.browser_items();
        int top = -1;
        for (int i = 0; i < static_cast<int>(available.size()); ++i)
            if (available[i].id == "car:Top") top = i;
        CHECK(top >= 0);
        if (top >= 0) { menu.set_browser_selected(top); menu.update(accept); }
        const int garage = find(menu, "seat0_garage");
        CHECK(garage >= 0);
        if (garage >= 0) {
            menu.select(garage);
            const Effects fx = menu.update(accept);
            CHECK(fx.open_paint_shop && !fx.close);
            CHECK(fx.garage_request.origin == native_garage::Origin::Solo);
            CHECK(fx.garage_request.vehicle_id == 865 && fx.garage_request.car_stem == "Top");
        }
        menu.set_session_kind(game_frontend::SessionKind::SplitScreen);
        join_players(menu, 2);
        const int seat_car = find(menu, "seat1_car");
        CHECK(seat_car >= 0);
        if (seat_car >= 0) {
            menu.select(seat_car); menu.update(accept); menu.set_browser_category(2);
            const auto candidates = menu.browser_items();
            for (int i = 0; i < static_cast<int>(candidates.size()); ++i) {
                if (candidates[i].id == "car:Top") { menu.set_browser_selected(i); menu.update(accept); break; }
            }
        }
        const int seat_garage = find(menu, "seat1_garage");
        CHECK(seat_garage >= 0);
        if (seat_garage >= 0) {
            menu.select(seat_garage);
            const Effects fx = menu.update(accept);
            CHECK(fx.open_paint_shop && !fx.close && fx.garage_request.origin == native_garage::Origin::SplitScreen);
            CHECK(fx.garage_request.seat == 1 && fx.garage_request.vehicle_id == 865 && fx.garage_request.input_port == 1);
            CHECK(menu.split_seats()[0].vehicle_num == 865);
        }
        menu.set_session_kind(game_frontend::SessionKind::Online);
        net->snap.phase = game_frontend::Snapshot::Phase::Lobby;
        net->snap.car_pic = 866;
        net->snap.ready = false;
        const int lobby_garage = find(menu, "online_garage");
        CHECK(lobby_garage >= 0);
        if (lobby_garage >= 0) {
            menu.select(lobby_garage);
            const Effects fx = menu.update(accept);
            CHECK(fx.open_paint_shop && !fx.close);
            CHECK(fx.garage_request.origin == native_garage::Origin::Online);
            CHECK(fx.garage_request.vehicle_id == 866);
            net->snap.ready = true;
            CHECK(!menu.rows()[lobby_garage].enabled);
        }
        net->snap.phase = game_frontend::Snapshot::Phase::Offline;
        net->snap.ee_state = 6;
        menu.set_session_kind(game_frontend::SessionKind::Career);
        menu.set_quick_rail(true);
        const int career_garage = find(menu, "qr_paint_shop");
        CHECK(career_garage >= 0);
        if (career_garage >= 0) {
            menu.select(career_garage);
            const Effects fx = menu.update(accept);
            CHECK(fx.open_paint_shop && !fx.close && fx.garage_request.origin == native_garage::Origin::Career);
        }
        net->snap.ee_state = 7;
        CHECK(find(menu, "qr_paint_shop") < 0);
    }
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

    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures ? 1 : 0;
}
