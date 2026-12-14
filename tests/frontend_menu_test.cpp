// Front end model tests: navigation state, tab changes, value rows, reset, rebinding,
// mods list, online stub commands, stick shaping and the menu-input mapper.
#include "ui/frontend.h"
#include "ui/menu_input.h"
#include "app/game_frontend.h"

#include <cstdio>
#include <filesystem>
#include <fstream>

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
static int find(Menu &m, const std::string &id) {
    const auto &r = m.rows();
    for (size_t i = 0; i < r.size(); i++)
        if (r[i].id == id) return (int)i;
    return -1;
}

int main() {
    {
        Config graphics;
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
            change = none(); change.reset = true;
            CHECK(!menu.update(change).toggle_plume_look && graphics.modern_shadows == 40);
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
    Menu m(cfg);
    m.open();
    // tabs: L1/R1 cycle with wrap (Play | Mods | Graphics | Inputs | Settings)
    CHECK(m.tab() == Tab::Play);
    Input in = none(); in.next_tab = true;
    Effects fx = m.update(in);
    CHECK(m.tab() == Tab::Mods && fx.sound == Sound::Tab);
    in = none(); in.prev_tab = true;
    m.update(in); m.update(in);
    CHECK(m.tab() == Tab::Settings);
    in = none(); in.next_tab = true;
    m.update(in);
    CHECK(m.tab() == Tab::Play);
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
    // Triangle resets the tab
    in = none(); in.reset = true; m.update(in);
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
    m.select(find(m, "dev1"));
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(fx.swap_ports);

    // mods: built-ins are locked; discovered mods toggle and reorder
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / "eod_frontend_mods_test";
    fs::remove_all(root);
    fs::create_directories(root / "a_music");
    fs::create_directories(root / "b_tex");
    std::ofstream(root / "a_music" / "mod.json") << "{\"name\": \"Loud Music\", \"version\": \"1.2\", \"kind\": \"music\"}";
    std::ofstream(root / "b_tex" / "mod.json") << "{\"name\": \"HD Signs\"}";
    HostInfo h; h.mods_root = root.string();
    m.set_host(h);
    m.set_tab(Tab::Mods);
    m.open();
    CHECK(m.mods().size() == builtin_mods().size() + 2);
    const size_t a = builtin_mods().size();
    CHECK(m.mods()[a].name == "Loud Music" && m.mods()[a].version == "1.2");
    CHECK(!m.mods()[a + 1].conflict.empty());  // no "kind": red with a reason
    m.select(0);
    in = none(); in.accept = true; fx = m.update(in);
    CHECK(m.mods()[0].enabled && fx.sound == Sound::Error);
    m.select((int)a);
    CHECK(m.mods()[a].enabled && m.mods()[a + 1].enabled);  // discovered mods start on
    m.clear_dirty();
    m.update(in);
    CHECK(!m.mods()[a].enabled && m.dirty());
    in = none(); in.move = 1; m.update(in);
    CHECK(m.mods()[a + 1].name == "Loud Music" && m.selected() == (int)a + 1);
    // the toggle and the order are remembered in the Config and survive a save/load
    CHECK(cfg.mods.size() == 2 && cfg.mods[0].first == "b_tex" && cfg.mods[0].second &&
          cfg.mods[1].first == "a_music" && !cfg.mods[1].second);
    {
        const std::string ini = (root / "eod.ini").string();
        CHECK(config_save(ini, cfg));
        Config loaded;
        CHECK(loaded.mods.empty() && config_load(ini, loaded));
        CHECK(loaded.mods == cfg.mods);
        CHECK(loaded.voice_volume == 200 && !loaded.lower_game_during_voice);
        CHECK(loaded.menu_music_volume == 5 && loaded.music_volume == 100 &&
              loaded.engine_volume == 95 && loaded.sfx_volume == 40 && loaded.announcer_volume == 0);
        std::ofstream(root / "old.ini") << "[Audio]\nMusicVolume=35\nVolume=70\n";
        Config old;
        CHECK(config_load((root / "old.ini").string(), old));
        CHECK(old.voice_volume == 100 && old.lower_game_during_voice && old.menu_music_volume == 0 &&
              old.music_volume == 35 && old.engine_volume == 100 && old.sfx_volume == 100 &&
              old.announcer_volume == 100 && old.volume == 70);
        Menu again(loaded);
        again.set_host(h);
        again.open();
        CHECK(again.mods()[a].name == "HD Signs" && again.mods()[a].enabled);
        CHECK(again.mods()[a + 1].name == "Loud Music" && !again.mods()[a + 1].enabled);
        // a missing file and a partial one load as all on
        Config none_cfg;
        CHECK(!config_load((root / "absent.ini").string(), none_cfg) && none_cfg.mods.empty());
        Menu fresh(none_cfg); fresh.set_host(h); fresh.open();
        CHECK(fresh.mods()[a].enabled && fresh.mods()[a + 1].enabled);
        std::ofstream(root / "partial.ini") << "[Mods]\nb_tex=0\n[Audio]\nVolume=30\n";
        Config partial;
        CHECK(config_load((root / "partial.ini").string(), partial) && partial.volume == 30);
        Menu part(partial); part.set_host(h); part.open();
        CHECK(part.mods()[a].name == "HD Signs" && !part.mods()[a].enabled && part.mods()[a + 1].enabled);  // listed first, off; unlisted on
        // reset on the MODS tab turns everything back on
        part.set_tab(Tab::Mods);
        Input r = none(); r.reset = true; part.update(r);
        CHECK(part.mods()[a].enabled && part.mods()[a + 1].enabled && part.dirty());
        for (const auto &e : partial.mods) CHECK(e.second);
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
        Input r = none(); r.reset = true; Effects rf = m.update(r);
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
    CHECK(m.rows()[find(m, "status")].value == "NOT CONNECTED");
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
    CHECK(find(m, "gcode") >= 0 && find(m, "player") >= 0);
    m.select(find(m, "voicevolume"));
    in = none(); in.dx = -1; m.update(in);
    CHECK(cfg.voice_volume == 195 && net->got.back().kind == game_frontend::Command::Kind::JoinCode);
    m.set_tab(Tab::Settings);
    CHECK(m.rows()[find(m, "voicevolume")].value == "195%");
    in = none(); in.reset = true; m.update(in);
    CHECK(cfg.voice_volume == 100 && cfg.lower_game_during_voice);
    CHECK(cfg.menu_music_volume == 0 && cfg.music_volume == 100 &&
          cfg.engine_volume == 100 && cfg.sfx_volume == 100 && cfg.announcer_volume == 100);
    m.set_tab(Tab::Play);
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
    int advanced = find(couch, "advanced");
    CHECK(advanced >= 0);
    if (advanced >= 0) {
        couch.select(advanced);
        couch.update(accept);
        CHECK(find(couch, "addr") >= 0);
    }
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

        // Solo launch emits LaunchTransition (target=3) with rules.targets propagated and FILL (AUTO) filling grid
        hub.select(find(hub, "launch_solo"));
        Effects hfx = hub.update(act);
        CHECK(hfx.close && !hnet->got.empty() &&
              hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              hnet->got.back().transition.target == 3 &&
              hnet->got.back().transition.humans == 1 &&
              hnet->got.back().transition.ai_bots == static_cast<int>(battle_layout::kMaxCars) - 1 &&
              hnet->got.back().transition.rules.targets == 2);

        // Split-Screen 4P launch emits LaunchTransition (target=4, humans=4)
        hub.set_session_kind(game_frontend::SessionKind::SplitScreen);
        hub.select(find(hub, "split_players"));
        Input rt = none(); rt.dx = 1;
        hub.update(rt); hub.update(rt); // 2P -> 3P -> 4P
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
        // L1/R1 inside RulesDrawer switches sub-tabs (1 -> 2 PHYSICS & SCALE -> 3 BOTS & ROLES)
        Input r1_rules = none(); r1_rules.next_tab = true;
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
        hub.select(find(hub, "save_jump_save"));
        hub.update(act);
        CHECK(!hub.save_prompt_open() &&
              hnet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
              hnet->got.back().transition.save_career_first);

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
        // L1/R1 switches category inside Mode Browser
        Input r1 = none(); r1.next_tab = true;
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
            soak.select(find(soak, "save_jump_save"));
            soak.update(act);
            CHECK(snet->got.back().kind == game_frontend::Command::Kind::LaunchTransition &&
                  snet->got.back().transition.save_career_first);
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
            soak.select(find(soak, "split_players"));
            soak.update(rt); soak.update(rt);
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

            // Guest opens Rules Drawer -> read-only Info rows, edits rejected
            const int rules_i = find(guest, "open_rules_drawer");
            CHECK(rules_i >= 0 && online_rows[rules_i].label == "VIEW HOST RULES");
            guest.select(rules_i);
            guest.update(act);
            CHECK(guest.sub_screen() == Menu::SubScreen::RulesDrawer);
            const auto rrows = guest.rows();
            CHECK(!rrows.empty() && rrows[0].label.find("HOST RULES (READ-ONLY)") != std::string::npos);
            int preset_row = find(guest, "draft_preset");
            CHECK(preset_row >= 0 && rrows[preset_row].kind == RowKind::Info);

            // Guest MODS and SETTINGS tabs show online status
            guest.set_tab(Tab::Mods);
            CHECK(find(guest, "online_mod_banner") >= 0);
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
            const auto hrows = guest.rows();
            bool saw_syncing = false;
            for (const auto &hr : hrows) {
                if (hr.id == "player" && hr.value.find("SYNCING MAP") != std::string::npos) saw_syncing = true;
            }
            CHECK(saw_syncing);

            // discover_mods ignores maps/ and gametypes/ folders
            const fs::path tmp_mods = fs::temp_directory_path() / "eod_test_discover_mods_filter";
            std::error_code ec;
            fs::remove_all(tmp_mods, ec);
            fs::create_directories(tmp_mods / "maps", ec);
            fs::create_directories(tmp_mods / "gametypes", ec);
            fs::create_directories(tmp_mods / "music", ec);
            const auto found_mods = discover_mods(tmp_mods.string());
            CHECK(found_mods.empty());
            fs::remove_all(tmp_mods, ec);
        }
    }

    // Settings tab Diagnostics section: live Verbose Logging toggle + session log & crash dump paths
    {
        Config dcfg;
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
            Input reset_in = none();
            reset_in.reset = true;
            Effects rfx = dm.update(reset_in);
            CHECK(dcfg.verbose_logging == false);
            CHECK(rfx.verbose_logging == true);
        }
    }

    // Phase 4B Graphics tab: LIVE Detail Preset + LIVE FOV slider (60..120 deg) + Reset
    {
        Config fcfg;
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
            Input reset_in = none(); reset_in.reset = true;
            fm.update(reset_in);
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
                const int sp_idx = find(p6, "split_players");
                CHECK(sp_idx >= 0);
                CHECK(p6.rows()[sp_idx].value == "2 PLAYER");
                p6.select(sp_idx);
                Input right = none(); right.dx = 1;
                p6.update(right);
                CHECK(p6.rows()[find(p6, "split_players")].value == "3 PLAYER");
                p6.update(right);
                CHECK(p6.rows()[find(p6, "split_players")].value == "4 PLAYER");
                p6.update(right);
                CHECK(p6.rows()[find(p6, "split_players")].value == "2 PLAYER");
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
        CHECK(p6.active_mod_ids().size() == 1 && p6.active_mod_ids()[0] == "custom_muscle");
        const int user_mod_row = find(p6, "mod" + std::to_string(builtin_mods().size()));
        CHECK(user_mod_row >= 0);
        p6.select(user_mod_row);
        Input tog = none(); tog.dx = 1;
        Effects mfx = p6.update(tog);
        CHECK(mfx.save);
        CHECK(p6.active_mod_ids().empty());
        CHECK(config_save(p6_ini, restarted_cfg));
        Config mod_reloaded;
        CHECK(config_load(p6_ini, mod_reloaded));
        Menu p6_reloaded(mod_reloaded);
        p6_reloaded.set_host(p6h);
        p6_reloaded.open();
        CHECK(p6_reloaded.active_mod_ids().empty());
        // Toggle back ON via accept
        p6_reloaded.set_tab(Tab::Mods);
        p6_reloaded.select(find(p6_reloaded, "mod" + std::to_string(builtin_mods().size())));
        Input acc = none(); acc.accept = true;
        Effects mfx2 = p6_reloaded.update(acc);
        CHECK(mfx2.save);
        CHECK(p6_reloaded.active_mod_ids().size() == 1 && p6_reloaded.active_mod_ids()[0] == "custom_muscle");

        // Regression: CarBrowser category 6 (MODDED) must reset to 0 (ALL) when opening MapBrowser/ModeBrowser
        p6_reloaded.set_tab(Tab::Play);
        p6_reloaded.set_session_kind(game_frontend::SessionKind::SplitScreen);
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

        // Regression: Mod reorder with Custom Music attached keeps cursor on moved mod and sets fx.save
        {
            fs::create_directories(p6_root / "mods" / "z_second_mod", ec);
            {
                std::ofstream jf(p6_root / "mods" / "z_second_mod" / "mod.json");
                jf << R"({"name":"Track Pack","version":"1.0","author":"Tester","kind":"track","description":"Extra track."})";
            }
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
            const int first_user_row = find(p6_reloaded, "mod" + std::to_string(builtin_mods().size()));
            CHECK(first_user_row == (int)builtin_mods().size() + 1); // row 0 is Custom Music
            p6_reloaded.select(first_user_row);
            Input mv = none(); mv.move = +1;
            Effects mvfx = p6_reloaded.update(mv);
            CHECK(mvfx.save);
            CHECK(p6_reloaded.selected() == first_user_row + 1);
        }

        fs::remove_all(p6_root, ec);
    }

    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures ? 1 : 0;
}
