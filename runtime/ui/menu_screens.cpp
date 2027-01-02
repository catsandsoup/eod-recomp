// menu_screens.cpp - see menu_screens.h. The words and the order are docs/mockups/unified_ui/to-build/index.html.
#include "menu_screens.h"
#include "../core/vulkan_recovery.h"
#include "quick_eve.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <regex>

#include "../../src/career_saves.h"
#include "../../src/detail_fov_policy.h"
#include "../../src/extras.h"
#include "../../src/mutator_schema.h"
#include "../platform/platform.h"
#include "../platform/trigger_driving_map.h"
#include "overlay.h"
#include "screen_kit.h"

namespace menu_screens {
namespace {

using namespace screen_kit;

std::string curve(int v) {
    char b[32];
    snprintf(b, sizeof b, "%s %.1f", v > 100 ? "Gentle" : v < 100 ? "Sharp" : "Normal", v / 100.0);
    return b;
}

const std::vector<std::string> kSettings = {"Picture", "Sound", "Game", "Controls", "Accessibility", "Extras", "Help"};
enum { Picture, SoundPage, Game, Controls, Access, Extras, Help };
// A still of each film, by its name on the disc: a place where a whole picture starts.
constexpr std::pair<const char *, const char *> kStills[] = {{"COMPACT", "21987328"}, {"CHAIN", "30588942"}, {"BOAT", "52609038"}, {"DERBBA", "19841038"}, {"DERBST", "4812814"},
    {"FLAG", "11255822"}, {"CAMPER", "45080590"}, {"BUS", "27901966"}, {"SOCCER", "29507598"}, {"EXTREME", "34893838"}};

class Screens final : public screen_kit::ScreenPage {
  public:
    void opened() override {
        dialog_open_ = racing_ = false;
        wait_key_ = wait_pad_ = -1;
        keep_ = {};
        typing_ = {};
        fresh();
    }
    bool takes_key() const override { return wait_key_ >= 0; }

    void update(Menu &menu, const Input &given, Effects &fx) override {
        const Input in = settle(given);
        tick();
        menu_ = &menu;
        fx_ = &fx;
        sound_ = Sound::None;
        sync();
        if (!menu.status().empty()) { say(menu.status()); menu.set_status(""); }
        if (keep_.on) count_down();
        if (wait_key_ >= 0) take_key(in);
        else if (wait_pad_ >= 0) take_button(in);
        else if (typing_.on) type(in);
        else input(page(), in);
        if (sound_ != Sound::None) fx.sound = sound_;
        fx_ = nullptr;
    }
    void draw(ImDrawList *dl, const frontend::Page::Frame &f, Menu &menu) override {
        dl_ = dl;
        size(f);
        tick();
        menu_ = &menu;
        last_pad_ = f.glyphs != Glyphs::Keyboard;
        sync();
        spots_.clear();
        paint(page(), spots_);
    }

  private:
    // ---- where we are ------------------------------------------------------------------------------
    void sync() {
        const Tab t = menu_->tab();
        if (t != tab_) {
            const bool cheats = tab_ == Tab::Cheats;
            tab_ = t;
            sub_.clear();
            typing_ = {};
            if (t == Tab::Graphics) set_ = Picture;
            else if (t == Tab::Inputs) set_ = Controls;
            else if (t == Tab::Settings && cheats) set_ = Help;
            else if (t == Tab::Settings && (set_ == Picture || set_ == Controls)) set_ = Game;
        }
        if (menu_->take_prizes_ask()) { come_from(1); forget("prizes"); fresh(); sub_ = "prizes"; prizes_tab_ = true; }
        else if (sub_ != "prizes") prizes_tab_ = false;
        if (menu_->take_names_ask()) into("names");
    }
    void to_setting(int n, int dir) {
        come_from(dir);
        sub_.clear();
        if (n < 0 || n >= int(kSettings.size())) { menu_->step_nav(dir); return; }
        set_ = n;
        tab_ = n == Picture ? Tab::Graphics : n == Controls ? Tab::Inputs : Tab::Settings;
        menu_->set_tab(tab_);
    }
    void into(const std::string &sub) { come_from(1); sub_ = sub; forget(sub); }
    void out() override { come_from(-1); sub_.clear(); if (tab_ == Tab::Mods) menu_->close_mod_settings(); }
    void leave() { if (menu_->quick_rail_open() || quick_eve::showing()) menu_->back_to_pause(); else menu_->select_home_nav(0); }

    Screen page() override {
        if (typing_.on) return keys_page();
        if (sub_ == "music") return music();
        if (sub_ == "buttons") return buttons();
        if (sub_ == "keysmap") return keysmap();
        if (sub_ == "sticks") return sticks();
        if (sub_ == "film") return film();
        if (sub_ == "names") return names_page();
        if (sub_ == "prizes") return prizes();
        if (sub_ == "credits") return credits();
        if (tab_ == Tab::Cheats) return cheats();
        if (tab_ == Tab::Mods) return mod_settings();
        switch (set_) {
        case Picture: return picture();
        case SoundPage: return sound();
        case Game: return game();
        case Controls: return controls();
        case Access: return access();
        case Extras: return extras_page();
        default: return help();
        }
    }

    void reset_tab(Tab t) {  // the whole of an old tab's settings
        menu_->reset_tab(t);
        saved();
        if (fx_) fx_->audio = fx_->keys = fx_->input_layout = fx_->verbose_logging = fx_->vsync = true;
    }

    Screen setting(int n, Done reset = {}) {
        Screen s = lines("set" + std::to_string(n), "SETTINGS");
        s.tabs = kSettings;
        s.tab = n;
        s.on_tab = [this](int to, int dir) { to_setting(to, dir); };
        s.back = [this] { leave(); };
        if (reset) s.on[Key::Y] = [this, n, reset] { ask_reset(kSettings[size_t(n)], reset); };
        return s;
    }
    // ---- Picture -----------------------------------------------------------------------------------
    bool prizes_tab_ = false;  // Prizes was opened as a tab of Dares and Feats
    struct Keep { bool on = false; int w = 0, h = 0; float until = 0; };
    static std::string size_name(int w, int h) { return std::to_string(w) + " x " + std::to_string(h); }
    void put_size(int w, int h) {
        cfg().width = w;
        cfg().height = h;
        cfg().aspect = "display";
        cfg().render_scale = 0;
        cfg().resolution_explicit = true;
        if (fx_) fx_->resolution = true;
        saved();
    }
    void go_back() {
        const Keep k = keep_;
        keep_ = {};
        if (!k.on) return;
        put_size(k.w, k.h);
        say("Back to " + size_name(k.w, k.h));
    }
    void try_size(int w, int h) {
        if (w == cfg().width && h == cfg().height) return;
        keep_ = {true, cfg().width, cfg().height, now_ + 15};
        put_size(w, h);
        const std::string was = size_name(keep_.w, keep_.h);
        open({.title = "Keep this resolution?", .text = size_name(w, h) + ". It changes back to " + was + " by itself.",
              .options = {{"Keep", "", [this] { keep_ = {}; }}, {"Undo", was, [this] { go_back(); }}}, .back = "Undo",
              .number = [this] { return std::to_string(std::max(0, int(std::ceil(keep_.until - now_)))); }, .step = [](int) {}, .undo = [this] { go_back(); }});
    }
    void count_down() { if (now_ >= keep_.until) { close_dialog(); go_back(); } }
    void pick_size() {
        Dialog d{.title = "Resolution", .text = "Picture size in pixels."};
        const auto modes = menu_->available_resolutions();
        int best_w = 0, best_h = 0;
        for (const auto &m : menu_->host().resolutions) if (m.first * m.second > best_w * best_h) best_w = m.first, best_h = m.second;
        for (const auto &m : modes) {
            const bool now = m.first == cfg().width && m.second == cfg().height;
            if (now) d.focus = int(d.options.size());
            d.options.push_back({size_name(m.first, m.second), now ? "Now" : m.first == best_w && m.second == best_h ? "Best for this screen" : "", [this, m] { try_size(m.first, m.second); }});
        }
        open(std::move(d));
    }
    Screen picture() {
        Config &c = cfg();
        static constexpr int kLimits[] = {-1, 0, 60, 120, 144, 165, 240};
        static const char *const kDetail[] = {"original", "high", "maximum"};
        Screen s = setting(Picture, [this] {
            const int w = cfg().width, h = cfg().height;
            reset_tab(Tab::Graphics);
            cfg().width = w; cfg().height = h;  // the size of the screen has no factory value
            if (fx_) fx_->fullscreen = true;
        });
        int limit = 0, detail = 2;
        for (int i = 0; i < 7; ++i) if (kLimits[i] == c.fps_limit) limit = i;
        for (int i = 0; i < 3; ++i) if (c.detail == kDetail[i]) detail = i;
        std::vector<Item> a, b;
        a.push_back(action("resolution", "Resolution", "Picture size in pixels. It changes back by itself if you do not keep it.", [this] { pick_size(); }, size_name(c.width, c.height)));
        a.back().quiet = false;
        a.push_back(on_off("fullscreen", "Full screen", "Off puts the game in a window you can move.", c.fullscreen, [this] { fx_->fullscreen = true; }));
        a.push_back(range("fov", "Field of view", "How wide the camera sees.", c.fov, eod_fov::kMinFovDeg, eod_fov::kMaxFovDeg, eod_fov::kFovStepDeg,
                          [](int v) { return std::to_string(v) + "\xc2\xb0"; }, [this] { saved(); }));
        a.push_back(on_off("extra_cameras", "Extra camera views", "Adds far chase, rear, overhead and TV cameras to the view button.", c.extra_cameras));
        a.push_back(choice("smooth", "Picture scaling", "How the picture is fitted to your screen when the sizes differ.", {"Sharp", "Smooth"}, c.smooth_display, [this](int i) { cfg().smooth_display = i != 0; changed(); }));
        b.push_back(on_off("vsync", "VSync", "Stops the picture tearing. Off gives the highest frame rate.", c.vsync, [this] { fx_->vsync = true; saved(); }));
        if (!c.vsync) b.push_back(choice("fps_limit", "Frame limit", "The most frames per second. A limit keeps the computer cooler.", {"Just below screen rate", "No limit", "60", "120", "144", "165", "240"}, limit,
                                         [this](int i) { cfg().fps_limit = kLimits[i]; fx_->vsync = true; saved(); }));
        b.push_back(on_off("frameskip", "Frame skip", "Shows fewer frames on a slow computer to keep full race speed.", c.frame_skip));
        b.push_back(on_off("fps", "Show frame rate", "Shows frames per second while you race.", c.show_fps));
#ifdef _WIN32
        if (vulkan_recovery::did_fallback_to_d3d11() || c.renderer == "d3d11") {
            const std::string notice = vulkan_recovery::last_notice();
            b.push_back(choice("renderer_backend", "Graphics backend",
                               notice.empty() ? "Vulkan is faster; Direct3D 11 is the safe fallback. Takes effect on next launch." : notice,
                               {"Vulkan", "Direct3D 11"}, c.renderer == "d3d11" ? 1 : 0,
                               [this](int i) {
                                   cfg().renderer = i == 0 ? "vulkan" : "d3d11";
                                   if (i == 0) vulkan_recovery::request_reenable_vulkan();
                                   saved();
                               }));
        }
#endif
        s.columns = {{{"Screen", "", a}, {"Detail", "", {choice("detail", "Detail", "How much detail distant things have.", {"Original", "High", "Maximum"}, detail,
                                                                  [this](int i) { cfg().detail = kDetail[i]; saved(); })}}},
                     {{"Frame rate", "", b}}};
        return foot(s, home());
    }

    // ---- Sound -------------------------------------------------------------------------------------
    Item volume(const char *id, const char *name, const char *help, int &v, int top = 100) {
        Item it = range(id, name, help, v, 0, top, 5, percent, [this] { fx_->audio = true; });
        if (!cfg().audio) it.why = "Sound is off. Turn it on under Speakers.";
        return it;
    }
    Item speakers() {
        return choice("mono", "Stereo or mono", "Mono plays the same sound in both ears.", {"Stereo", "Mono"}, cfg().mono, [this](int i) { cfg().mono = i != 0; saved(); });
    }
    Screen sound() {
        Config &c = cfg();
        Screen s = setting(SoundPage, [this] {
            const Config d;
            Config &c = cfg();
            c.audio = d.audio; c.volume = d.volume; c.menu_music_volume = d.menu_music_volume; c.music_volume = d.music_volume; c.engine_volume = d.engine_volume;
            c.sfx_volume = d.sfx_volume; c.announcer_volume = d.announcer_volume; c.voice_volume = d.voice_volume;
            c.lower_game_during_voice = d.lower_game_during_voice; c.mono = d.mono;
            fx_->audio = true;
            saved();
        });
        int on = 0;
        if (menu_->music()) for (const auto &m : songs()) on += m.status == frontend::MusicSong::Status::Ready && m.enabled;
        s.columns = {{{"Volume", "", {volume("volume", "All sound", "Volume of all sound.", c.volume),
                                      volume("menumusicvolume", "Menu music", "Music in these menus.", c.menu_music_volume),
                                      volume("musicvolume", "Race music", "Music while you drive.", c.music_volume),
                                      volume("enginevolume", "Engines", "Your engine and everyone else's.", c.engine_volume),
                                      volume("sfxvolume", "Crashes", "Metal, dirt, horns and chickens.", c.sfx_volume),
                                      volume("announcervolume", "Announcer", "The voice of the track.", c.announcer_volume)}}},
                     {{"Speakers", "", {on_off("audio", "Sound", "Turns all sound on or off.", c.audio, [this] { fx_->audio = true; }), speakers()}},
                      {"Voices online", "", {volume("voicevolume", "Other players", "How loud people in your lobby are.", c.voice_volume, 200),
                                             on_off("voicefocus", "Lower game sound for voices", "Engines and music go quieter so you can hear them.", c.lower_game_during_voice)}},
                      {"Music", "", {action("music", "My own music", "Race to songs from your own folder.", [this] { into("music"); }, on ? std::to_string(on) + (on == 1 ? " song" : " songs") : "Off")}}}};
        return foot(s, home());
    }
    const std::vector<frontend::MusicSong> &songs() {
        if (songs_t_ < 0 || now_ - songs_t_ > 0.5f) { songs_ = menu_->music()->songs(); songs_t_ = now_; }
        return songs_;
    }
    Screen music() {
        using St = frontend::MusicSong::Status;
        Screen s = lines("music", "MY OWN MUSIC");
        std::vector<Item> list, side;
        auto *lib = menu_->music();
        int done = 0, total = 0;
        bool looking = false;
        if (lib) {
            lib->progress(done, total, looking);
            for (const auto &m : songs()) {
                const std::string rel = m.rel;
                const bool on = m.enabled;
                if (m.status == St::Ready) {
                    list.push_back(flips(rel.c_str(), m.name.c_str(), "Plays in menus and races, mixed with the game's own songs.", on, Done([this, rel, on] { menu_->music()->set_enabled(rel, !on); songs_t_ = -1; })));
                } else {
                    Item it;
                    it.id = rel; it.name = m.name; it.quiet = true;
                    const bool bad = m.status == St::Skipped || m.status == St::Protected;
                    it.value = m.status == St::Protected ? "Copy-protected" : bad ? "Can't play" : "Getting ready";
                    it.why = bad ? m.reason.empty() ? "This file cannot be played." : m.reason : "This song joins the others in a moment.";
                    list.push_back(it);
                }
            }
        }
        if (list.empty()) {
            Item it;
            it.id = "none"; it.name = looking ? "Looking for songs" : "No songs yet"; it.quiet = true;
            it.why = "Put MP3, M4A, FLAC or WAV files in the music folder. Folders inside it are fine.";
            list.push_back(it);
        }
        const auto all = [this](bool on) {
            for (const auto &m : songs()) if (m.status == St::Ready && m.enabled != on) menu_->music()->set_enabled(m.rel, on);
            songs_t_ = -1;
            say(on ? "All songs are on" : "All songs are off");
        };
        side.push_back(action("allon", "All songs on", "Plays every song.", [all] { all(true); }));
        side.push_back(action("alloff", "All songs off", "Plays none of them.", [all] { all(false); }));
        side.push_back(action("rescan", "Find new songs", "Checks the folder again.", [this] { menu_->music()->rescan(); songs_t_ = -1; say("Looking for songs"); }));
        side.push_back(action("folder", "Music folder", lib ? "Put songs here: " + lib->folder() : "", [this] { overlay_platform_open_folder(menu_->music()->folder()); }));
        s.columns = {{{"Songs in your music folder", "", list}}, {{"What plays", "", side}}};
        if (looking) s.status = "Getting songs ready: " + std::to_string(done) + " of " + std::to_string(total);
        return foot(s);
    }

    // ---- Mod settings ------------------------------------------------------------------------------
    static std::string size_words(uint64_t n) {
        char b[32];
        if (n >= 1000000000) snprintf(b, sizeof b, "%.1f GB", double(n) / 1e9);
        else if (n >= 1000000) snprintf(b, sizeof b, "%.0f MB", double(n) / 1e6);
        else snprintf(b, sizeof b, "%llu KB", (unsigned long long)(n / 1000 + 1));
        return b;
    }
    static std::string mod_name(const frontend::ModManager::Installed &m) { return m.m.title.empty() ? m.m.id : m.m.title; }
    void about_mod(const frontend::ModManager::Installed &m) {
        auto &mods = menu_->mod_manager();
        const std::string id = m.m.id, name = mod_name(m);
        std::string text = m.m.description;
        const auto named = [&](const std::string &other) { for (const auto &o : mods.installed()) if (o.m.id == other) return mod_name(o); return other + " (missing)"; };
        const auto list = [&](const char *lead, const std::vector<std::string> &ids) {
            if (ids.empty()) return;
            text += text.empty() ? lead : std::string(" ") + lead;
            for (size_t i = 0; i < ids.size(); ++i) text += (i ? ", " : " ") + named(ids[i]);
            text += ".";
        };
        if (!m.m.author.empty()) text += (text.empty() ? "By " : " By ") + m.m.author + ".";
        list("Changes the same things as", m.conflicts_with);
        list("Needs", m.m.depends);
        Dialog d{.title = name, .text = text};
        d.options.push_back({"Back", "", {}});
        d.options.push_back({m.enabled ? "Turn it off" : "Turn it on", "", [this, id, on = m.enabled] { menu_->mod_manager().set_enabled(id, !on); fx_->remount_mods = true; }});
        d.options.push_back({"Save it as a file", "One file for a friend", [this, id] { say(menu_->mod_manager().save_as_file(id)); }});
        d.options.push_back({"Remove it", "", [this, id, name] {
            open({.title = "Remove " + name + "?", .text = "It goes from this computer. You can add it again.",
                  .options = {{"Cancel", "", {}}, {"Remove it", "", [this, id] { say(menu_->mod_manager().uninstall(id)); fx_->remount_mods = true; }, true}}, .back = "Cancel"});
        }, true});
        d.back = "Back";
        open(std::move(d));
    }
    void save_which() {
        Dialog d{.title = "Save which one?", .text = "It becomes one file you can give to a friend."};
        d.options.push_back({"Back", "", {}});
        for (const auto &m : menu_->mod_manager().installed()) d.options.push_back({mod_name(m), "", [this, id = m.m.id] { say(menu_->mod_manager().save_as_file(id)); }});
        d.options.push_back({"My Quick Race", "Its added track and mode", [this] { say(menu_->save_setup_as_file()); }});
        d.back = "Back";
        open(std::move(d));
    }
    void about_job(const eod::mods::JobStatus &j) {
        const std::string key = j.key;
        Dialog d{.title = j.title.empty() ? "Download" : j.title, .text = j.error};
        d.options.push_back({"Back", "", {}});
        d.options.push_back({"Try again", "", [this, key] { if (!menu_->mod_manager().retry(key)) { sound_ = Sound::Error; say("Already downloading"); } }});
        if (frontend::ModManager::unfinished(j)) d.options.push_back({"Stop it", "", [this, key] { menu_->mod_manager().cancel(key); }, true});
        d.back = "Back";
        open(std::move(d));
    }
    Screen mod_settings() {
        auto &mods = menu_->mod_manager();
        mods.poll(uint64_t(now_ * 1000));
        Screen s = lines("mods", "MOD SETTINGS");
        s.picture = "menu:Baxter";
        const bool ready = mods.library_open();
        std::vector<Item> use, order, files, moving, got;
        auto &lib = mods.lib();
        use.push_back(flips("use_local", "Use mods in my own races", "Off plays the game as it came. Online always uses the host's mods.", ready && lib.use_local(),
                            Done([this] { auto &l = menu_->mod_manager().lib(); l.set_use_local(!l.use_local()); fx_->remount_mods = true; })));
        use.push_back(flips("allow_gameplay", "Allow rule-changing mods", "Off allows only looks and sounds.", ready && lib.allow_gameplay(),
                            Done([this] { auto &l = menu_->mod_manager().lib(); l.set_allow_gameplay(!l.allow_gameplay()); fx_->remount_mods = true; })));
        if (!ready) for (auto &it : use) it.why = "Mods are off in this mode.";
        const auto &all = mods.installed();  // the last one wins, so the list shows them the other way round
        for (size_t n = all.size(); n-- > 0;) {
            const auto &m = all[n];
            const std::string id = m.m.id;
            Item it = action(("mod:" + id).c_str(), mod_name(m), "Left and right move it. The top one wins. Press for more.", [this, m] { about_mod(m); },
                             (m.enabled ? "" : "Off, ") + std::to_string(all.size() - n) + " of " + std::to_string(all.size()));
            it.step = [this, id](int d) {
                if (menu_->mod_manager().move(id, -d)) fx_->remount_mods = true;
                else bump(d, 0);
            };
            if (!m.conflicts_with.empty()) it.help = "Changes the same things as another mod. " + it.help;
            order.push_back(std::move(it));
        }
        if (order.empty()) { Item it; it.id = "nomods"; it.name = "No mods yet"; it.quiet = true; it.why = "Get some in the Workshop."; order.push_back(it); }
        files.push_back(action("import", "Add a mod file", "Any .eodmod or .eodshare file.", [this] {
            if (menu_->host().file_picker) { fx_->pick_mod_file = true; return; }
            overlay_platform_open_folder(menu_->mod_manager().mods_root() + "/import");
            say("Put the file in this folder, then open this page again");
        }));
        files.push_back(action("export", "Export mod", "Makes one file you can give to a friend.", [this] { save_which(); }));
        files.push_back(action("export_folder", "Exported mods", "Where they are kept.", [this] {
            if (!overlay_platform_open_folder(menu_->mod_manager().mods_root() + "/export")) say("No saved files yet");
        }));
        using J = eod::mods::JobStatus;
        bool any = false;
        for (const auto &j : mods.jobs()) {
            if (j.state == J::Done || j.state == J::Cancelled) continue;
            any |= frontend::ModManager::unfinished(j);
            const std::string how = j.state == J::Failed ? "Did not work" : j.state == J::Queued ? "Waiting" : j.state == J::Retrying ? "Again in " + std::to_string((j.retry_in_ms + 999) / 1000) + " s" : percent(int(j.progress * 100));
            moving.push_back(action(("job:" + j.key).c_str(), j.title.empty() ? "A mod" : j.title, j.error.empty() ? "Downloading." : j.error, [this, j] { about_job(j); }, how));
        }
        if (any) moving.push_back(action("stop_all", "Stop downloads", "Finished parts are kept for next time.", [this] { menu_->mod_manager().cancel_all(); say("Downloads stopped"); }));
        size_t lobby = 0;
        uint64_t bytes = 0;
        for (const auto &g : mods.received()) {
            if (g.streamed) { ++lobby; bytes += g.size; }
            got.push_back(action(("got:" + g.path).c_str(), g.name, g.streamed ? "Came from a host. Delete it any time." : "You added this one.", [this, g] {
                open({.title = "Delete " + g.name + "?", .text = g.streamed ? "It downloads again if a host uses it." : "It goes from this computer.",
                      .options = {{"Cancel", "", {}}, {"Delete", "", [this, g] { say(menu_->mod_manager().remove_received(g.path)); }, true}}, .back = "Cancel"});
            }, size_words(g.size)));
        }
        if (lobby) got.push_back(action("clear_got", "Delete lobby files", "Frees " + size_words(bytes) + ". Your own files stay.", [this] {
            open({.title = "Delete everything from lobbies?", .text = "Your own files and mods stay.",
                  .options = {{"Cancel", "", {}}, {"Delete all", "", [this] { say(menu_->mod_manager().clear_received()); }, true}}, .back = "Cancel"});
        }));
        if (got.empty()) { Item it; it.id = "nothing"; it.name = "Nothing here"; it.quiet = true; it.why = "Files from hosts show up here."; got.push_back(it); }
        s.columns = {{{"Using mods", "", use}, {"The top one wins", "", order}}, {{"Files", "", files}}};
        if (!moving.empty()) s.columns[1].push_back({"Downloads", "", moving});
        s.columns[1].push_back({"Added files, and files from lobbies", "", got});
        if (online()) s.status = "You are online: the host's mods are in use";
        return foot(s, "Workshop");
    }

    // ---- Game --------------------------------------------------------------------------------------
    Screen game() {
        Config &c = cfg();
        Screen s = setting(Game, [this] {
            const Config d;
            Config &c = cfg();
            c.kph = d.kph; c.manual_recovery = d.manual_recovery; c.car_durability = d.car_durability; c.fast_boot = d.fast_boot;
            c.skip_memcard = d.skip_memcard; c.pause_in_menu = d.pause_in_menu; c.snapshot_buffer_ms = d.snapshot_buffer_ms;
            saved();
        });
        const char *host = online() ? " Online, the host decides." : "";
        const std::string back = std::string("Puts your car back on the track if it is upside down or facing the wrong way.") + host;
        const std::string tough = std::string("Big cars take more hits before they wreck.") + host;
        s.columns = {{{"Driving", "", {choice("speed", "Speed shown in", "Used on the dial and in the garage.", {"MPH", "KPH"}, c.kph, [this](int i) { cfg().kph = i != 0; saved(); }),
                                       flips("recovery", "Auto reset", back.c_str(), !c.manual_recovery, Done([this] { cfg().manual_recovery = !cfg().manual_recovery; changed(); })),
                                       on_off("durability", "Bigger cars are tougher", tough.c_str(), c.car_durability)}},
                      {"Names", "", names()}},
                     {{"Starting and pausing", "", {on_off("fast_boot", "Skip intro videos", "Goes straight to Home when the game starts.", c.fast_boot),
                                                    on_off("skip_memcard", "Load saves in background", "The game starts without waiting for your saves.", c.skip_memcard),
                                                    on_off("pause", "Pause race in menus", "The race pauses while a menu is open. Not online.", c.pause_in_menu)}},
                      {"Online", "", {range("snapshot_buffer", "Smoothing", "Higher helps with a bad connection but shows other cars slightly late.", c.snapshot_buffer_ms, 60, 140, 20, [](int v) { return std::to_string(v) + " ms"; })}}}};
        return foot(s, home());
    }

    // Player 1's name is also the one other players see online.
    std::vector<Item> names() {
        static const char *const kIds[] = {"nickname", "name2", "name3", "name4"}, *const kName[] = {"Player 1", "Player 2", "Player 3", "Player 4"};
        std::vector<Item> out;
        for (int i = 0; i < 4; ++i) {
            const std::string now = i ? cfg().player_names[i - 1] : cfg().nickname;
            out.push_back(action(kIds[i], kName[i], i ? "Shown in split-screen results." : "Other players see this over your car. Leave it empty for a random one.", [this, i, now] {
                start_typing(i ? std::string(kName[i]) : "Your name", i ? "Up to 24 letters." : "Up to 24 letters. Empty gives you a random one.", now, 24, [this, i](const std::string &t) {
                    (i ? cfg().player_names[i - 1] : cfg().nickname) = t;
                    if (auto *n = menu_->network(); n && !i) { game_frontend::Command k{}; k.kind = game_frontend::Command::Kind::Nickname; k.text = t; n->submit(k); }
                    saved();
                });
            }, !now.empty() ? now : i ? "Not set" : "Random"));
        }
        return out;
    }
    Screen names_page() {
        Screen s = lines("names", "NAMES");
        s.columns = {{{"Players", "", names()}}, {}};
        s.back = [this] {
            out();
            menu_->select_home_nav(2);
            menu_->set_session_kind_here(game_frontend::SessionKind::SplitScreen);
        };
        return foot(s);
    }

    // ---- Controls ----------------------------------------------------------------------------------
    int drive_set() const {
        for (int i = 0; i < int(std::size(pad_mapping::kDriveSets)); ++i) if (std::equal(std::begin(cfg().drive_pad), std::end(cfg().drive_pad), pad_mapping::kDriveSets[i].pad)) return i;
        return -1;
    }
    void use_set(int i) { std::copy(std::begin(pad_mapping::kDriveSets[i].pad), std::end(pad_mapping::kDriveSets[i].pad), cfg().drive_pad); saved(); }
    void swap_ports(int p) {
        const auto &h = menu_->host();
        Dialog d{.title = "Swap player " + std::to_string(p + 1) + " with", .text = nobody(h.device[p]) ? "This seat has no controller." : h.device[p] + "."};
        for (int q = 0; q < 4; ++q) if (q != p) d.options.push_back({"Player " + std::to_string(q + 1), nobody(h.device[q]) ? "Nothing" : h.device[q], [this, p, q] {
            fx_->port_swaps.emplace_back(std::min(p, q), std::max(p, q));
            say("Player " + std::to_string(p + 1) + " and player " + std::to_string(q + 1) + " swapped");
        }});
        open(std::move(d));
    }
    static bool nobody(const std::string &n) { return n.empty() || n == "None"; }
    Screen controls() {
        Config &c = cfg();
        Screen s = setting(Controls);
        const int set = drive_set();
        std::vector<Item> who, shake;
        static const char *const kWho[] = {"port0", "port1", "port2", "port3"}, *const kShake[] = {"vib0", "vib1", "vib2", "vib3"}, *const kName[] = {"Player 1", "Player 2", "Player 3", "Player 4"};
        for (int p = 0; p < 4; ++p) {
            const std::string &d = menu_->host().device[p];
            who.push_back(action(kWho[p], kName[p], "Players get controllers in the order you plug them in. Press to swap.", [this, p] { swap_ports(p); }, nobody(d) ? "Nothing" : d));
            shake.push_back(on_off(kShake[p], kName[p], "The controller shakes when you hit things.", c.vibration[p], [this] { saved(); }));
        }
        const int pics = c.button_pictures == "xbox" ? 1 : c.button_pictures == "playstation" ? 2 : 0;
        s.columns = {{{"Buttons and keys", "", {action("buttons", "Driving buttons", "What each button on the controller does. Change any of them.", [this] { into("buttons"); }, set < 0 ? "My own" : pad_mapping::kDriveSets[set].name),
                                                action("keysmap", "Keyboard keys", "What each key does. Change any of them.", [this] { into("keysmap"); }),
                                                action("sticks", "Sticks and pedals", "Change how the sticks and pedals react.", [this] { into("sticks"); }),
                                                choice("pictures", "Button pictures", "Which buttons the game draws on screen.", {"Automatic", "Xbox", "PlayStation"}, pics,
                                                       [this](int i) { cfg().button_pictures = i == 1 ? "xbox" : i == 2 ? "playstation" : "auto"; saved(); })}},
#ifndef _WIN32
                      {"Keyboard", "", {choice("kbport", "Keyboard is for", "Which player uses the keyboard. Automatic: player 1, or player 2 if player 1 has a controller.", {"Automatic", "Nobody", "Player 1", "Player 2"}, c.keyboard_port + 1,
                                               [this](int i) { cfg().keyboard_port = i - 1; fx_->input_layout = true; saved(); })}},
#endif
                     },
                     {{"Who has which controller", "", who}, {"Vibration", "", shake}}};
        return foot(s, home());
    }

    // ---- Driving buttons ---------------------------------------------------------------------------
    static constexpr const char *kAction[pad_mapping::DRIVE_COUNT] = {
        "Gas", "Brake / reverse", "Reverse", "Handbrake", "Look back",
        "Change view", "Shoot chicken", "Turbo", "Put me back on the track"
    };
    void give(int a, uint16_t bit) {
        auto &map = cfg().drive_pad;
        const uint16_t was = map[a];
        if (bit == was) return;
        std::string more;
        for (int b = 0; b < pad_mapping::DRIVE_COUNT; ++b) if (map[b] == bit) { map[b] = was; more = std::string(". ") + kAction[b] + " moved to " + place(was); }
        map[a] = bit;
        saved();
        say(std::string(kAction[a]) + " is " + place(bit) + more);
    }
    void pick_button(int a) {
        if (last_pad_) {  // a controller asked: the next button it presses is the answer
            wait_pad_ = a;
            open({.title = kAction[a], .text = "Press the button you want. The Menu button leaves it as it was.", .options = {{"Cancel", "", {}}}, .back = "Cancel"});
            return;
        }
        Dialog d{.title = kAction[a], .text = "Pick the button. If it is taken, the two swap."};
        for (const uint16_t bit : pad_mapping::kDriveButtons) {
            std::string who;
            for (int b = 0; b < pad_mapping::DRIVE_COUNT; ++b) if (cfg().drive_pad[b] == bit) who = kAction[b];
            if (cfg().drive_pad[a] == bit) d.focus = int(d.options.size());
            d.options.push_back({place(bit), who, [this, a, bit] { give(a, bit); }});
        }
        open(std::move(d));
    }
    void take_button(const Input &in) {
        uint16_t bits = 0;
        for (const uint16_t p : in.port_pressed) bits |= p;
        if (bits & PAD_START || in.kb_back || in.click || !dialog_open_) { wait_pad_ = -1; close_dialog(); sound_ = Sound::Back; return; }
        for (const uint16_t b : pad_mapping::kDriveButtons) if (bits & b) {
            const int a = std::exchange(wait_pad_, -1);
            close_dialog();
            give(a, b);
            sound_ = Sound::Select;
            return;
        }
    }
    Screen buttons() {
        Screen s = lines("buttons", "DRIVING BUTTONS");
        std::vector<Item> a;
        const auto fixed = [&](const char *id, const char *name, const std::string &where, const char *why) { Item it; it.id = id; it.name = name; it.value = where; it.why = why; a.push_back(it); };
        fixed("steer", "Steer", "Left stick", "Steering stays on the left stick. The D-pad steers too.");
        static const char *const kIds[] = {"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8"};
        static_assert(std::size(kIds) == pad_mapping::DRIVE_COUNT);
        for (int i = 0; i < pad_mapping::DRIVE_COUNT; ++i) { a.push_back(action(kIds[i], kAction[i], "Press, then press the button you want.", [this, i] { pick_button(i); }, place(cfg().drive_pad[i]))); a.back().quiet = false; }
        fixed("pause", "Pause", place(PAD_START), "Pause always stays here, so you can never lock yourself out.");
        std::vector<std::string> names;
        for (const auto &set : pad_mapping::kDriveSets) names.push_back(set.name);
        s.columns = {{{"While driving", "", a}}, {{"", "", {choice("set", "Button layout", "Pick a layout. You can still change any button.", names, drive_set(), [this](int i) { use_set(i); })}}}};
        const Item *it = chosen(s);
        const std::string at = it ? it->id : "";
        uint16_t lit = at == "steer" ? 1 : at == "pause" ? uint16_t(PAD_START) : 0;
        const bool stick = at == "steer";
        if (at.size() == 2 && at[0] == 'd') lit = cfg().drive_pad[at[1] - '0'];
        s.side = [this, lit, stick](const Box &b) { controller(b, stick ? 0 : lit, stick); };
        s.on[Key::Y] = [this] { ask_reset("Driving buttons", [this] { use_set(0); }); };
        return foot(s);
    }
    // A controller with one place lit.
    void controller(const Box &b, uint16_t lit, bool stick) {
        panel(b, "", "");
        const float k = std::min(b.w / 620, b.h / 340), ox = b.x + (b.w - 620 * k) * 0.5f, oy = b.y + (b.h - 340 * k) * 0.5f;
        const auto at = [&](float x, float y) { return P(ox + x * k, oy + y * k); };
        const auto body = [&](float x, float y, float r) { dl_->AddCircleFilled(at(x, y), r * k * u_, rgb(0x2a3342), 40); };
        dl_->AddRectFilled(at(120, 78), at(500, 246), rgb(0x2a3342), 60 * k * u_);
        body(128, 236, 74);
        body(492, 236, 74);
        const auto on = [&](uint16_t bit) { return lit == bit && !stick; };
        const auto fill = [&](bool hot) { return hot ? kAccent : contrast_ ? rgb(0) : rgb(0x141920); };
        const auto word = [&](float x, float y, const std::string &t, bool hot) { const Style st{Face::Bold, std::max(15.0f, 17 * k), 20 * k}; put(st, ox + x * k - wide(st, t) * 0.5f, oy + y * k - tall(st) * 0.5f, hot ? kDark : kText, t); };
        const auto bar = [&](float x, float y, uint16_t bit) { const bool h = on(bit); dl_->AddRectFilled(at(x, y), at(x + 72, y + 26), fill(h), 8 * k * u_); dl_->AddRect(at(x, y), at(x + 72, y + 26), rgb(0x7f8996), 8 * k * u_, 0, 2 * u_); word(x + 36, y + 13, place(bit), h); };
        bar(128, 12, PAD_L2); bar(420, 12, PAD_R2); bar(128, 44, PAD_L1); bar(420, 44, PAD_R1);
        const auto round = [&](float x, float y, float r, bool hot, const std::string &t) { dl_->AddCircleFilled(at(x, y), r * k * u_, fill(hot), 36); dl_->AddCircle(at(x, y), r * k * u_, rgb(0x7f8996), 36, 2 * u_); if (!t.empty()) word(x, y, t, hot); };
        round(172, 142, 35, stick || on(PAD_L3), "");
        round(382, 208, 33, on(PAD_R3), "");
        const float fx = 452, fy = 142;
        const bool x = xbox();
        const auto shape = [&](float px, float py, uint16_t bit, const char *t) {
            round(px, py, 18, on(bit), x ? t : "");
            if (x) return;
            const ImU32 col = on(bit) ? kDark : kText;
            const ImVec2 c = at(px, py);
            const float r = 8 * k * u_, w = 2.4f * k * u_;
            if (bit == PAD_CROSS) { dl_->AddLine({c.x - r, c.y - r}, {c.x + r, c.y + r}, col, w); dl_->AddLine({c.x + r, c.y - r}, {c.x - r, c.y + r}, col, w); }
            else if (bit == PAD_CIRCLE) dl_->AddCircle(c, r, col, 24, w);
            else if (bit == PAD_SQUARE) dl_->AddRect({c.x - r, c.y - r}, {c.x + r, c.y + r}, col, 0, 0, w);
            else dl_->AddTriangle({c.x, c.y - r}, {c.x + r, c.y + r * 0.8f}, {c.x - r, c.y + r * 0.8f}, col, w);
        };
        shape(fx, fy + 36, PAD_CROSS, "A"); shape(fx + 36, fy, PAD_CIRCLE, "B"); shape(fx - 36, fy, PAD_SQUARE, "X"); shape(fx, fy - 36, PAD_TRIANGLE, "Y");
        round(345, 138, 11, on(PAD_START), "");
        round(275, 138, 11, on(PAD_SELECT), "");
        const auto arm = [&](float x0, float y0, float x1, float y1, uint16_t bit) { dl_->AddRectFilled(at(x0, y0), at(x1, y1), fill(on(bit)), 3 * k * u_); dl_->AddRect(at(x0, y0), at(x1, y1), rgb(0x7f8996), 3 * k * u_, 0, 1.5f * u_); };
        arm(226, 176, 248, 198, PAD_UP); arm(226, 220, 248, 242, PAD_DOWN); arm(204, 198, 226, 220, PAD_LEFT); arm(248, 198, 270, 220, PAD_RIGHT);
    }

    // ---- Keyboard keys -----------------------------------------------------------------------------
    static constexpr int kTurboSlot = KEY_COUNT;
    static constexpr struct { int key; const char *id, *name, *help; } kKeys[] = {
        {KEY_CROSS,    "k4",  "Gas", ""},
        {KEY_SQUARE,   "k6",  "Brake / reverse", ""},
        {KEY_CIRCLE,   "k5",  "Reverse", ""},
        {KEY_LEFT,     "k2",  "Steer left", ""},
        {KEY_RIGHT,    "k3",  "Steer right", ""},
        {KEY_R2,       "k11", "Handbrake", ""},
        {KEY_TRIANGLE, "k7",  "Change view", ""},
        {KEY_L1,       "k8",  "Look back", ""},
        {KEY_L2,       "k10", "Shoot chicken", ""},
        {kTurboSlot,   "k16", "Turbo", ""},
        {KEY_SELECT,   "k15", "Put me back on the track", ""}};
    std::string &key_slot(int slot) { return slot == kTurboSlot ? cfg().turbo_keys : cfg().keys[slot]; }
    const std::string &key_slot(int slot) const { return slot == kTurboSlot ? cfg().turbo_keys : cfg().keys[slot]; }
    static const std::string &default_key_slot(const Config &d, int slot) { return slot == kTurboSlot ? d.turbo_keys : d.keys[slot]; }
    static bool reserved_system_vk(int vk) {
        return vk == 0x70 || vk == 0x71 || (vk >= 0x74 && vk <= 0x78) || vk == 0x7A;  // F1, F2, F5-F9, F11
    }
    static std::vector<std::string> split(const std::string &v) {
        std::vector<std::string> out;
        for (size_t p = 0; p <= v.size();) { const size_t q = std::min(v.find(',', p), v.size()); if (q > p) out.push_back(v.substr(p, q - p)); p = q + 1; }
        return out;
    }
    static std::string shown(const std::string &v) { std::string out; for (const auto &k : split(v)) out += (out.empty() ? "" : " or ") + k; return out.empty() ? "Nothing" : out; }
    void take_key(const Input &in) {
        if (in.kb_back || in.key == 0x1B || in.click || (in.back && !in.key)) { wait_key_ = -1; sound_ = Sound::Back; return; }
        if (!in.key) return;
        if (reserved_system_vk(in.key)) {
            wait_key_ = -1;
            sound_ = Sound::Error;
            say(::key_name(in.key) + " is reserved for menu and display shortcuts");
            return;
        }
        const int k = std::exchange(wait_key_, -1);
        const std::string name = ::key_name(in.key);
        if (name.empty()) { sound_ = Sound::Error; say("That key cannot be used"); return; }
        const std::string was = key_slot(k);
        key_slot(k) = name;
        std::string more;
        const Config defaults;
        auto pick_free_fallback = [&](int slot) -> std::string {
            for (const auto &cand : split(default_key_slot(defaults, slot))) {
                const int vk = ::key_code(cand);
                if (vk > 0 && vk != in.key && !config_driving_uses_key(cfg(), vk)) return ::key_name(vk);
            }
            for (const auto &cand : split(default_key_slot(defaults, k))) {
                const int vk = ::key_code(cand);
                if (vk > 0 && vk != in.key && !config_driving_uses_key(cfg(), vk)) return ::key_name(vk);
            }
            static constexpr int kPool[] = {
                'W', 'S', 'A', 'D', 0x20, 'R', 'C', 'Q', 'F', 0x10, 0x08,
                'I', 'K', 'J', 'L', 'V', 'B', 'N', 'M', 'G', 'H', 'U', 'O', 'P', 'Z', 'X'
            };
            for (int vk : kPool)
                if (vk != in.key && !config_driving_uses_key(cfg(), vk)) return ::key_name(vk);
            return "Z";
        };
        for (const auto &o : kKeys) {
            if (o.key == k) continue;
            auto list = split(key_slot(o.key));
            auto at = std::find_if(list.begin(), list.end(), [&](const std::string &tok) {
                return ::key_code(tok) == in.key;
            });
            if (at == list.end()) continue;
            list.erase(at);
            std::string left;
            for (const auto &n : list) left += (left.empty() ? "" : ",") + n;
            if (left.empty()) {
                // Swap with the previous binding of `k` (minus `in.key`), or fall back to an unused default
                // so no driving action is ever left disabled.
                for (const auto &prev : split(was)) {
                    if (::key_code(prev) != in.key) left += (left.empty() ? "" : ",") + prev;
                }
                if (left.empty()) left = pick_free_fallback(o.key);
                more += std::string(". ") + o.name + " moved to " + shown(left);
            } else {
                more += std::string(". ") + o.name + " stays on " + shown(left);
            }
            key_slot(o.key) = left;
        }
        fx_->keys = true;
        saved();
        sound_ = Sound::Select;
        for (const auto &o : kKeys) if (o.key == k) say(std::string(o.name) + " is " + name + more);
    }
    Screen keysmap() {
        Screen s = lines("keysmap", "KEYBOARD KEYS");
        std::vector<Item> a, b;
        for (const auto &k : kKeys) {
            const bool wait = wait_key_ == k.key;
            Item it = action(k.id, k.name, wait ? "Press the key you want. Esc leaves it as it was." : "Press Enter or click, then press the new key.", [this, k] { wait_key_ = k.key; }, wait ? "Press a key" : shown(key_slot(k.key)));
            it.quiet = false;
            (a.size() < 6 ? a : b).push_back(it);
        }
        Item pause_it;
        pause_it.id = "k14";
        pause_it.name = "Pause";
        pause_it.value = "Escape";
        pause_it.why = "Pause always stays on Escape, so you can never lock yourself out.";
        b.push_back(pause_it);
        s.columns = {{{"Driving", "", a}}, {{"Camera and actions", "", b}}};
        s.on[Key::Y] = [this] { ask_reset("Keyboard keys", [this] { const Config d; for (int i = 0; i < KEY_COUNT; ++i) cfg().keys[i] = d.keys[i]; cfg().turbo_keys = d.turbo_keys; fx_->keys = true; saved(); }); };
        return foot(s);
    }

    // ---- Sticks and pedals -------------------------------------------------------------------------
    Screen sticks() {
        Config &c = cfg();
        const int p = stick_of_;
        const Done after = [this] { fx_->input_layout = true; };
        Screen s = lines("sticks", "STICKS AND PEDALS");
        s.columns = {{{"Steering stick", "", {choice("who", "Set up", "Players 1 and 3 share one feel, players 2 and 4 the other.", {"Player 1", "Player 2"}, p, [this](int i) { stick_of_ = i; }),
                                              range("dz", "Ignore small moves", "Raise this if the car steers by itself.", c.stick_deadzone[p], 0, 50, 1, percent, after),
                                              range("out", "Full steering at", "Lower this if you cannot steer all the way.", c.stick_outer[p], 50, 100, 1, percent, after),
                                              range("curve", "Feel", "Gentle is calmer near the middle. Sharp reacts at once.", c.stick_curve[p], 50, 300, 10, curve, after)}},
                      {"Gas and brake", "", {range("tdz", "Ignore light touches", "Raise this if the car moves by itself.", c.trigger_deadzone[p], 0, 50, 1, percent, after),
                                             range("tcurve", "Trigger feel", "How gas and brake build up as you press.", c.trigger_curve[p], 50, 300, 10, curve, after)}}},
                     {}};
        s.side = [this](const Box &b) { stick_picture(b); };
        s.on[Key::Y] = [this] {
            ask_reset("Sticks and pedals", [this] {
                const Config d;
                for (int i = 0; i < 2; ++i) { cfg().stick_deadzone[i] = d.stick_deadzone[i]; cfg().stick_outer[i] = d.stick_outer[i]; cfg().stick_curve[i] = d.stick_curve[i]; cfg().trigger_deadzone[i] = d.trigger_deadzone[i]; cfg().trigger_curve[i] = d.trigger_curve[i]; }
                fx_->input_layout = true;
                saved();
            });
        };
        return foot(s);
    }
    void stick_picture(const Box &b) {
        Config &c = cfg();
        const int p = stick_of_;
        HostPadState pad;
        platform_get_controller(p, &pad);
        panel(b, "", "");
        const float side = std::min((b.w - 120) * 0.42f, b.h - 150), y = b.y + 40, r = side * 0.5f;
        const float cx = b.x + 40 + r, cy = y + r, gx = b.x + b.w - 40 - side;
        const auto circle = [&](float pct, ImU32 fill, ImU32 edge) { dl_->AddCircleFilled(P(cx, cy), r * pct / 100 * u_, fill, 64); dl_->AddCircle(P(cx, cy), r * pct / 100 * u_, edge, 64, 2 * u_); };
        circle(100, rgb(0x0d1116), rgb(0x4a5567));
        circle(float(c.stick_outer[p]), rgb(0x0d1116), kGood);
        circle(float(c.stick_deadzone[p]), rgb(0x5a2a24), kBad);
        const float sx = (float(pad.lx) - 127.5f) / 127.5f, sy = (float(pad.ly) - 127.5f) / 127.5f, m = std::min(1.0f, std::sqrt(sx * sx + sy * sy)), k = m > 0 ? m / std::max(m, std::sqrt(sx * sx + sy * sy)) : 1;
        dl_->AddCircleFilled(P(cx + sx * k * r, cy + sy * k * r), 12 * u_, kAccent, 24);
        dl_->AddRectFilled(P(gx, y), P(gx + side, y + side), rgb(0x0d1116));
        dl_->AddRect(P(gx, y), P(gx + side, y + side), rgb(0x4a5567), 0, 0, 2 * u_);
        const auto answer = [&](float v) { return float(std::abs(int(frontend::shape_axis(uint8_t(std::clamp(127.5f + v * 127.5f, 0.0f, 255.0f)), c.stick_deadzone[p], c.stick_outer[p], c.stick_curve[p])) - 128)) / 127; };
        ImVec2 last = P(gx, y + side);
        for (int i = 1; i <= 48; ++i) { const float v = float(i) / 48; const ImVec2 q = P(gx + v * side, y + side - std::min(1.0f, answer(v)) * side); dl_->AddLine(last, q, kAccent, 4 * u_); last = q; }
        const float turn = std::fabs(sx);
        dl_->AddCircleFilled(P(gx + std::min(1.0f, turn) * side, y + side - std::min(1.0f, answer(turn)) * side), 9 * u_, kText, 20);
        // the pedals
        const float py = y + side + 22, pw = (b.w - 80 - 24) * 0.5f;
        for (int i = 0; i < 2; ++i) {
            const float x = b.x + 40 + float(i) * (pw + 24), v = float(frontend::shape_trigger(pad.pressure[i ? 11 : 10], c.trigger_deadzone[p], c.trigger_curve[p])) / 255;
            dl_->AddRectFilled(P(x, py), P(x + pw, py + 14), rgb(0x0d1116), 7 * u_);
            if (v > 0) dl_->AddRectFilled(P(x, py), P(x + pw * v, py + 14), kAccent, 7 * u_);
            put(kBody, x, py + 20, kGrey, place(i ? PAD_R2 : PAD_L2));
        }
    }

    // ---- Accessibility -----------------------------------------------------------------------------
    Screen access() {
        Config &c = cfg();
        Screen s = setting(Access, [this] {
            const Config d;
            Config &c = cfg();
            c.text_size = d.text_size; c.high_contrast = d.high_contrast; c.less_movement = d.less_movement; c.mono = d.mono;
            for (int i = 0; i < MENU_ACTION_COUNT; ++i) c.menu_pad[i] = d.menu_pad[i];
            saved();
        });
        static const char *const kName[] = {"Select", "Back", "More", "Sort and manage", "Tab left", "Tab right", "Less", "More"}, *const kIds[] = {"menu_pad0", "menu_pad1", "menu_pad2", "menu_pad3", "menu_pad4", "menu_pad5", "menu_pad6", "menu_pad7"};
        std::vector<Item> b;
        for (int a = 0; a < MENU_ACTION_COUNT; ++a) {
            b.push_back(action(kIds[a], kName[a], "Only for menus. Driving buttons are under Controls. Enter and Esc on the keyboard always work.", [this, a] {
                Dialog d{.title = kName[a], .text = "Pick the button. If it is taken, the two swap."};
                for (int i = 0; i < MENU_ACTION_COUNT; ++i) {
                    const uint16_t bit = kMenuPadButtons[i];
                    int who = 0;
                    while (who < MENU_ACTION_COUNT && cfg().menu_pad[who] != bit) ++who;
                    if (who == a) d.focus = i;
                    d.options.push_back({place(bit), who < MENU_ACTION_COUNT ? kName[who] : "", [this, a, bit, who] {
                        const uint16_t was = cfg().menu_pad[a];
                        if (who == a) return;
                        menu_pad_assign(cfg().menu_pad, a, bit);
                        saved();
                        say(std::string(kName[a]) + " is " + place(bit) + (who < MENU_ACTION_COUNT ? std::string(". ") + kName[who] + " moved to " + place(was) : ""));
                    }});
                }
                open(std::move(d));
            }, place(c.menu_pad[a])));
            b.back().quiet = false;
        }
        b.push_back(action("menu_pad_defaults", "Reset menu buttons", "Back to the original buttons.", [this] { const Config d; for (int i = 0; i < MENU_ACTION_COUNT; ++i) cfg().menu_pad[i] = d.menu_pad[i]; saved(); say("Menu buttons reset"); }));
        s.columns = {{{"Reading", "", {range("text_size", "Text size", "Makes all text bigger.", c.text_size, 100, 200, 10, percent),
                                       on_off("high_contrast", "High contrast", "Black background, white borders, yellow selection.", c.high_contrast),
                                       on_off("less_movement", "Less movement", "Turns off sliding, zooming and fading in the menus.", c.less_movement)}},
                      {"Hearing", "", {speakers()}}},
                     {{"Menu buttons", "", b}}};
        return foot(s, home());
    }

    // ---- Extras ------------------------------------------------------------------------------------
    bool busy() {  // films and credits need the game to stand at Home
        if (!menu_->over_race()) return false;
        sound_ = Sound::Error;
        say("Leave the race first");
        return true;
    }
    Screen extras_page() {
        Screen s = setting(Extras);
        s.kind = Screen::Kind::Tiles;
        const int rank = career_saves::current().fresh ? 100 : career_saves::current().rank;
        Group films{.title = "Videos"}, more{.title = "More"};
        int open = 0;
        for (const auto &f : extras::films(rank)) {
            Item it;
            it.id = f.file; it.name = f.title;
            for (const auto &[n, at] : kStills) if (f.file == n) it.picture = "film:" + f.file + "@" + at;
            open += f.open;
            if (f.open) {
                it.note = "Watch";
                it.help = "Real drivers explain how it is done.";
                it.press = [this, file = f.file] { if (busy()) return; extras::play(file); film_seen_ = false; film_t_ = now_; into("film"); };
            } else {
                it.lock = "Locked";
                it.note = "Reach rank " + std::to_string(f.rank);
                it.help = "Reach rank " + std::to_string(f.rank) + " in Career to watch this one. Unlock everything, in Cheats, opens it too.";
                it.press = [this, r = f.rank] { sound_ = Sound::Error; say("Reach rank " + std::to_string(r) + " in Career first"); };
            }
            films.items.push_back(std::move(it));
        }
        films.note = std::to_string(open) + " of " + std::to_string(films.items.size()) + " open";
        const auto tile = [this](const char *id, const char *name, const char *note, const char *help, const char *picture) {
            Item it;
            it.id = id; it.name = name; it.note = note; it.help = help; it.picture = picture; it.scene = true;
            it.press = [this, id = std::string(id)] { if (id == "credits" && busy()) return; into(id); };
            return it;
        };
        more.items = {tile("prizes", "Prizes", "Cars and tracks you unlocked", "Hits and wrecks earn points. Points unlock cars and tracks.", "menu:Kenyon"),
                      tile("credits", "Credits", "Who made the game", "The people behind the original game, and everyone who brought it to this computer.", "menu:Dundas")};
        s.columns = {{films, more}};
        s.hero = [](const Item *it) { return it ? Words{.kicker = "Extras", .title = it->name, .text = it->help, .button = !it->lock.empty() ? "" : it->id == "prizes" || it->id == "credits" ? "Open" : "Play"} : Words{}; };
        s.hints = {{Key::A, "Open"}, {Key::B, home()}};
        return s;
    }
    Screen film() {
        Screen s;
        s.name = "film"; s.title = ""; s.kind = Screen::Kind::Words; s.bare = s.over_race = true;
        film_seen_ |= extras::playing();
        if (!extras::playing() && now_ - film_t_ > 0.3f) out();
        s.back = [] { extras::stop(); };
        s.hints = {{Key::B, "Stop"}};
        return s;
    }
    Screen prizes() {
        Screen s;
        s.name = "prizes"; s.title = "PRIZES";
        if (prizes_tab_) {
            s.title = "DARES AND FEATS";
            s.tabs = {"Dares", "Feats", "Lost Events", "Prizes"};
            s.tab = 3;
            s.on_tab = [this](int to, int) {
                using V = frontend::DaresView;
                if (to == 3) return;
                out();
                menu_->open_dares(to == 1 ? V::Feats : to == 2 ? V::Lost : V::Dares);
            };
        }
        const int have = extras::points();
        Group g{.title = "You have " + number(have) + (have == 1 ? " point" : " points")};
        const auto shot = menu_->network() ? menu_->network()->snapshot() : game_frontend::Snapshot{};
        s.road = 0;
        int last = 0;
        for (const auto &p : extras::prizes()) {
            Item it;
            it.id = it.name = p.name; it.note = number(p.points) + " points"; it.ticked = p.open;
            if (p.car) { for (const auto &c : shot.car_catalog) if (c.model == p.name) { it.car = c.vehicle_num; it.model = c.model; break; } }
            else it.picture = "menu:" + p.name;
            if (!p.open) it.bar = float(have) / float(std::max(1, p.points));
            it.value = p.car ? "Car" : "Track";
            it.help = p.open ? "Yours." : number(p.points - have) + " points to go.";
            it.press = [this] { bump(1, 0); };
            // where the points stand between the last prize won and the next
            if (p.points <= have) { s.road = float(g.items.size()); last = p.points; }
            else if (s.start_on.empty()) {
                s.start_on = it.id;
                const float part = float(have - last) / float(std::max(1, p.points - last));
                s.road = g.items.empty() ? part * 0 : s.road + part;
            }
            g.items.push_back(std::move(it));
        }
        s.columns = {{g}};
        s.hero = [](const Item *it) { return it ? Words{.kicker = it->value, .title = it->name, .text = it->help, .meta = "Hits, wrecks and good places in any race earn points."} : Words{}; };
        s.back = [this] { const bool home = prizes_tab_; out(); if (home) menu_->select_home_nav(0); };
        s.hints = {{Key::B, "Back"}};
        return s;
    }
    static std::string number(int n) { std::string s = std::to_string(n); for (int i = int(s.size()) - 3; i > 0; i -= 3) s.insert(size_t(i), ","); return s; }
    Screen credits() {
        Screen s;
        s.kind = Screen::Kind::Menu; s.name = "credits"; s.title.clear();
        s.picture = "menu:Dundas";
        s.head = "Credits";
        s.text = "Eve of Destruction PC Remaster by Monty Giovenco / catsandsoup.\n\nAlso here: the people who made the original game.";
        Group g;
        g.items.push_back(action("back", "Back", "", [this] { out(); }));
        s.columns = {{g}};
        s.back = [this] { out(); };
        s.hints = {{Key::A, "Back"}};
        s.side = [this](const Box &b) { roll(b); };
        return s;
    }
    void roll(const Box &b) {
        std::vector<std::pair<std::string, bool>> all = extras::credits();
        if (all.empty()) roll_t_ = now_;
        else for (const auto &l : {std::pair{"", false}, {"", false}, {"Eve of Destruction PC Remaster", true}, {"Monty Giovenco / catsandsoup", false}, {"", false}, {"This version", true}, {"An unofficial, non-commercial fan project", false},
                                   {"", false}, {"Made with", true}, {"Plume", false}, {"SDL", false}, {"Dear ImGui", false}, {"Opus", false}}) all.push_back({l.first, l.second});
        const float row = 12 + 34 * text_, length = row * float(all.size()) + b.h, t = still_ ? std::floor((now_ - roll_t_) / 5) * 5 : now_ - roll_t_, up = std::fmod(t * 56 * text_, std::max(1.0f, length)) - b.h * 0.8f;
        dl_->PushClipRect(P(b.x, b.y), P(b.x + b.w, b.y + b.h), true);
        for (size_t i = 0; i < all.size(); ++i) {
            const float y = b.y + row * (float(i) + 0.5f) - up;
            if (y < b.y - row || y > b.y + b.h + row || all[i].first.empty()) continue;
            fit(all[i].second ? kStrong : kBody, b.x + 24, y, b.w - 48, all[i].second ? kAccent : kText, all[i].first, 0, {1, 6, rgb(0)});
        }
        dl_->PopClipRect();
    }
    bool film_seen_ = false;
    float film_t_ = 0, roll_t_ = 0;

    // ---- Help --------------------------------------------------------------------------------------
    void report() {
        const auto &h = menu_->host();
        const std::string made = make_report(h.log_path, h.crash_dir, h.version);
        if (made.empty()) { sound_ = Sound::Error; say("The report could not be created"); return; }
        open({.title = "Report ready", .text = "One file with the logs. Nothing is sent. Check it before you share it.",
              .options = {{"Show me the file", "", [this, made] { if (!overlay_platform_open_folder(std::filesystem::path(made).parent_path().string())) say("It is in the log folder"); }}, {"Done", "", {}}}, .back = "Done"});
    }
    // The end of today's notes and of the newest crash note, without the home folder, codes and addresses.
    static std::string make_report(const std::string &log_path, const std::string &crash_dir, const std::string &version) {
        namespace fs = std::filesystem;
        std::error_code ec;
        const fs::path log(log_path), folder = log.has_extension() ? log.parent_path() : log;
        const auto newest = [&](const fs::path &dir, const char *ext, const fs::path &not_this) {
            fs::path best;
            fs::file_time_type when{};
            for (const auto &e : fs::directory_iterator(dir, ec)) if (e.is_regular_file(ec) && e.path().extension() == ext && e.path() != not_this && (best.empty() || e.last_write_time(ec) > when)) best = e.path(), when = e.last_write_time(ec);
            return best;
        };
        const fs::path out = folder / "report.txt";
        const auto tail = [](const fs::path &p) {
            std::ifstream in(p, std::ios::binary | std::ios::ate);
            if (!in) return std::string();
            const auto size = in.tellg();
            const std::streamoff take = std::min<std::streamoff>(size, 200000);
            std::string t(size_t(take), 0);
            in.seekg(size - take);
            in.read(t.data(), take);
            return t;
        };
        std::string text = "Eve of Destruction PC " + version + "\n\n--- What the game wrote down ---\n" + tail(log.has_extension() ? log : newest(folder, ".log", {}));
        if (const auto crash = newest(crash_dir, ".txt", {}); !crash.empty()) text += "\n\n--- The newest crash ---\n" + tail(crash);
        static const std::regex home(R"((/Users/|/home/|\\Users\\)[^/\\\s"']+)"), address(R"(\b\d{1,3}(\.\d{1,3}){3}(:\d+)?\b)"), code(R"(((code|join|lobby|token|name|player|driver)["' ]*[=:] *)["']?[^\s"',]+)", std::regex::icase);
        text = std::regex_replace(text, home, "$1me");
        text = std::regex_replace(text, address, "(address)");
        text = std::regex_replace(text, code, "$1(left out)");
        std::ofstream f(out, std::ios::binary);
        f << text;
        f.close();
        return f ? out.string() : "";
    }
    Screen help() {
        Config &c = cfg();
        const auto &h = menu_->host();
        Screen s = setting(Help);
        std::error_code ec;
        int crashes = 0;
        if (crash_t_ < 0 || now_ - crash_t_ > 2) {
            for (const auto &e : std::filesystem::directory_iterator(h.crash_dir, ec)) crashes += e.is_regular_file(ec);
            crashes_ = crashes;
            crash_t_ = now_;
        }
        const std::string notes = std::filesystem::path(h.log_path).extension().empty() ? h.log_path : std::filesystem::path(h.log_path).parent_path().string();
        const auto folder = [this](const std::string &dir) { return Done([this, dir] { if (dir.empty() || !overlay_platform_open_folder(dir)) { sound_ = Sound::Error; say("That folder is not there yet"); } }); };
        s.columns = {{{"Problems", "", {action("report", "Bug report", "Puts the logs in one file to share.", [this] { report(); }), on_off("verbose_logging", "Detailed log", "Saves more detail for bug reports. Slows the game a little.", c.verbose_logging, [this] { fx_->verbose_logging = true; }),
                                                       on_off("send_crash_reports", "Send crash reports", "Sends crash details and a game picture to the developer, without your name.", c.send_crash_reports),
                                                       flips("play_stats", "Share play statistics", "Sends what you play and how the game runs, without your name.", c.play_stats == 1, [this] { cfg().play_stats = cfg().play_stats == 1 ? 2 : 1; saved(); }),
                                                       flips("visual_inspector", "Inspect objects", "Pauses the race and names what you click. For mod makers.", h.visual_inspector_active, Done([this] { fx_->toggle_visual_inspector = true; if (!menu_->host().visual_inspector_active) fx_->close = true; })),
                                                       action("log_path", "Log folder", "Log files, newest first.", folder(notes)),
                                                       action("crash_dir", "Crash folder", "Crash files are saved here.", folder(h.crash_dir), crashes_ ? std::to_string(crashes_) + (crashes_ == 1 ? " file" : " files") : "Empty")}}},
                     {{"About", "", {action("version", "Version", "The version you are playing.", [this] { say("This is version " + menu_->host().version); }, h.version),
                                      action("first", "First setup", "Text size, contrast and controller.", [this] { if (!busy()) menu_->first_start_again(); }),
                                      action("made_by", "Credits", "Eve of Destruction PC Remaster by Monty Giovenco / catsandsoup.", [this] { open({.title = "Credits", .text = "Eve of Destruction PC Remaster by Monty Giovenco / catsandsoup.", .options = {{"Back", "", {}}}, .back = "Back"}); }),
                                      action("legal", "Legal", "Legal notice.", [this] { open({.title = "Legal", .text = "This is an unofficial, non-commercial fan project. It is not affiliated with or endorsed by Atari, Monster Games or the owners of any trademarks. All names belong to their owners. You need your own copy of the game to play.", .options = {{"Back", "", {}}}, .back = "Back"}); })}}}};
        return foot(s, home());
    }

    // ---- Cheats ------------------------------------------------------------------------------------
    Item prize(uint32_t bit, const char *name, const char *help) {
        const std::string id = "prize:" + std::to_string(bit);
        return flips(id.c_str(), name, help, menu_->prize_on(bit), Done([this, bit] {
            const uint32_t off = menu_->toggle_prize(bit);
            saved();
            if (off) say(std::string(off == mutator::FB_RAIN_CHICKENS ? "Buh-Kwawk" : off == mutator::FB_CHICKEN_STRAIGHT ? "Chicken launcher" : "The other one") + " is now off. They can't run together");
        }));
    }
    Screen cheats() {
        Config &c = cfg();
        Screen s = lines("cheat" + std::to_string(cheat_), "CHEATS");
        s.tabs = {"Racing", "Career"};
        s.tab = cheat_;
        s.on_tab = [this](int to, int dir) { come_from(dir); if (to < 0 || to > 1) { cheat_ = 0; menu_->step_nav(dir); } else cheat_ = to; };
        s.back = [this] { leave(); };
        s.on[Key::Y] = [this] { ask_reset("Cheats", [this] { reset_tab(Tab::Cheats); }); };
        if (online()) s.status = "Cheats are off online";
        const Done keep = [this] { saved(); };
        if (cheat_ == 0) {
            std::vector<Item> a;
            const std::string turbo_btn = place(c.drive_pad[pad_mapping::DRIVE_TURBO]);
            const std::string chicken_btn = place(c.drive_pad[pad_mapping::DRIVE_CHICKEN]);
            a.push_back(prize(mutator::FB_TURBO, "Turbo", ("A burst of speed on " + turbo_btn + ".").c_str()));
            if (c.cheat_turbo) a.push_back(range("turbo_scale", "Turbo strength", "How hard it pushes.", c.turbo_scale, 1.0f, 4.0f, 0.25f, times, keep));
            a.push_back(prize(mutator::FB_CHICKEN_STRAIGHT, "Chicken launcher", ("Fires exploding chickens with " + chicken_btn + ".").c_str()));
            if (c.cheat_chickens) {
                a.push_back(range("chicken_reload", "Time to reload", "Seconds between chickens.", c.chicken_reload, 0.25f, 10.0f, 0.25f, [](float v) { char b[24]; snprintf(b, sizeof b, "%g s", v); return std::string(b); }, keep));
                a.push_back(range("chicken_force", "Blast", "How far a chicken throws a car.", c.chicken_force_scale, 0.25f, 8.0f, 0.25f, times, keep));
                a.push_back(range("chicken_size", "Blast size", "How wide the blast is.", c.chicken_radius_scale, 0.25f, 4.0f, 0.25f, times, keep));
            }
            a.push_back(on_off("invincible", "Unbreakable", "You bend but never stop.", c.cheat_invincible, keep));
            s.columns = {{{"Your car", "", a}},
                         {{"Prizes from Feats", "", {prize(mutator::FB_DEADLY_AMBITION, "Deadly Ambition", "The leader loses health all the time."),
                                                     prize(mutator::FB_RAIN_CHICKENS, "Buh-Kwawk", "Partly cloudy with a 100% chance of chickens."),
                                                     prize(mutator::FB_HARDCORE, "Hardcore", "Possibly harder than you will enjoy."),
                                                     prize(mutator::FB_FAST_FORWARD, "Fast forward", "Impatient? Everything runs faster."),
                                                     prize(mutator::FB_SEPIA, "Olde Tyme Racyng", "Racing footage from 1912."),
                                                     prize(mutator::FB_AI_VENGEANCE, "Vengeance", "The other drivers are out to get you."),
                                                     prize(mutator::FB_ONE_HIT_KILLS, "Precious Cars", "One hit and you are out.")}}}};
        } else {
            s.columns = {{{"Unlock", "", {on_off("unlock", "Unlock everything", "All cars, tracks, dares, prizes and films. From the next start of the game.", c.unlock_all, keep),
                                          on_off("career_cheats", "Allow racing cheats in Career", "Turbo and the rest work in Career too.", c.career_cheats, keep)}}},
                         {{"Career", "", {on_off("cu_money", "Unlimited money", "You always have at least $10,000.", c.career_money, keep),
                                          on_off("cu_rank", "Top rank", "You are ranked 1st. The Career does not end.", c.career_rank, keep),
                                          on_off("cu_open", "Every Eve and shop open", "Drive and visit them in any order.", c.career_open, keep),
                                          on_off("cu_cars", "Every car for sale", "The dealer shows new cars on every visit, until you have seen them all.", c.career_all_cars, keep),
                                          on_off("cu_swap", "Change cars for free", "Selling or trading a car gives back all it cost.", c.career_free_swap, keep),
                                          on_off("cu_kill", "Wreck the challengers", "Challengers out on the roads can be wrecked.", c.career_killable, keep)}}}};
        }
        return foot(s, home());
    }

    Tab tab_ = Tab::Count;
    int set_ = Picture, cheat_ = 0, stick_of_ = 0, crashes_ = 0;
    std::string sub_;
    Keep keep_;
    bool last_pad_ = false;
    int wait_key_ = -1, wait_pad_ = -1;
    std::vector<frontend::MusicSong> songs_;
    float songs_t_ = -1, crash_t_ = -1;
};

}  // namespace

std::unique_ptr<frontend::HubPage> create() { return std::make_unique<Screens>(); }

}  // namespace menu_screens
