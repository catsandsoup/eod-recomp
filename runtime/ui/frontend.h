// frontend.h - what the menu knows and does: settings, mods, set-up of a race, online play. No ImGui and no OS calls.
//
// The pages (play_ui, menu_screens, race_screens, online_screens) draw themselves and ask this model for values and
// changes; the overlay (overlay_core.cpp) feeds Input and applies Effects. Unit-tested by tests/frontend_menu_test.cpp.
#pragma once
#include <optional>
#include <chrono>
#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../app/game_frontend.h"
#include "../core/config.h"
#include "local_play.h"
#include "../../src/native_garage.h"
#include "mod_manager.h"

struct ImDrawList;
namespace mutator { struct GametypeConfig; }

namespace frontend {

enum class Tab { Play, Mods, Cheats, Graphics, Inputs, Settings, Count };
const char *tab_name(Tab t);

// Which prompts to draw: follows the last device that pressed something.
enum class Glyphs { PlayStation, Xbox, Keyboard };

// One frame of menu input (edges already debounced / auto-repeated).
struct Input {
    int dx = 0, dy = 0;           // -1/0/1 (repeat handled by Repeater)
    bool accept = false, back = false, details = false, reset = false;
    bool prev_tab = false, next_tab = false;
    int section = 0;              // L2/R2 / PageUp-PageDown: previous/next section inside a screen (mod sections,
                                  // settings pages, browser categories, rules pages). L1/R1 only ever switch top tabs.
    int page = 0;                 // right stick up/down (edge): -1 / +1 page jump in grids
    bool close = false;           // Start / F1: close the menu
    int key = 0;                  // a keyboard key pressed (Windows VK code, for rebinding / text)
    char ch = 0;                  // printable character typed (text fields)
    std::string paste;            // text pasted with Cmd+V / Ctrl+V into a text field
    bool erase = false;           // backspace in a text field
    // mouse (window pixels; hit-testing uses the rectangles of the last View)
    bool mouse_moved = false, click = false;
    float mx = -1, my = -1, wheel = 0;
    float slider_fraction = -1;  // pointer position on an adjustable track
    bool mouse_down = false;      // held; mx, my are set
    float turn = 0, tilt = 0;     // right stick, -1..1, dead zone removed: turns the car on show
    // Per-device edges for "Press A to join" and controller-loss handling (not ORed: each pad separately).
    bool port_connected[4] = {};
    uint16_t port_pressed[4] = {};
    bool kb_accept = false, kb_back = false;  // Enter / Esc this frame
    int source = -1;              // device whose press produced accept this frame (0..3 port, kKeyboardDevice)
};

// Auto-repeat for held directions (350 ms, then 100 ms).
class Repeater {
public:
    // held: current direction (-1/0/1); returns the step to apply this frame.
    int step(int held, uint64_t now_ms);
private:
    int last_ = 0;
    uint64_t next_ = 0;
};

enum class Sound { None, Move, Select, Back, Tab, Error };

// The custom music library as the MODS tab sees it (runtime/iop/custom_music.h; the host
// supplies an adapter, so this model stays free of audio and OS code).
struct MusicSong {
    std::string rel, name;
    enum class Status { Waiting, Decoding, Ready, Skipped, Protected } status = Status::Waiting;
    std::string reason;
    bool enabled = true;
};
class MusicSource {
public:
    virtual ~MusicSource() = default;
    virtual std::vector<MusicSong> songs() = 0;
    virtual void progress(int &done, int &total, bool &scanning) = 0;
    virtual void set_enabled(const std::string &rel, bool on) = 0;
    virtual std::string folder() = 0;
    virtual void rescan() = 0;  // the menu opened: look for new or removed files
};

// Things the host must do after an update (platform effects; the Config is already changed).
struct Effects {
    Sound sound = Sound::None;
    bool close = false;
    bool save = false;           // write eod.ini now (the menu also saves on close when dirty)
    bool fullscreen = false;     // apply cfg.fullscreen to the window
    bool resolution = false;     // apply cfg.width x cfg.height live (zero restart)
    bool vsync = false;          // apply cfg.vsync live (zero restart)
    bool audio = false;          // volume / sound on-off changed
    bool verbose_logging = false; // verbose logging toggled live
    bool toggle_visual_inspector = false; // toggle F9 Visual & Geometry Inspector live
    bool keys = false;           // keyboard bindings changed
    bool input_layout = false;   // controller/keyboard layout, keyboard port, deadzones
    std::vector<std::pair<int, int>> port_swaps;  // exchange these player ports, in order (INPUTS Swap, seat binding)
    bool remount_mods = false;   // the mod library changed: re-apply the local mount stack (mods::apply_local_mounts)
    bool pick_mod_file = false;  // open the native file picker for a .eodmod/.eodshare (result: Menu::import_mod_file)
    bool open = false;           // open the menu (controller lost mid-match)
    bool open_paint_shop = false; // open the unified Garage without leaving caller
    native_garage::Request garage_request{};
    bool quit = false;           // the error screen's Quit
    bool choose_disc = false;    // the error screen's disc chooser was confirmed: path in disc_path
    bool retry = false;          // the error screen's Retry
    std::string disc_path;
};

// Live facts the host supplies each frame (device names, mods root, version...).
struct HostInfo {
    std::string version = "0.0.0";
    std::string device[4];          // "DualShock 4", "Keyboard", "None" (ports 0..3)
    bool xbox[4] = {};              // Xbox-style glyphs for the pad on that port
    std::string mods_root;          // the mod library root (overlay_platform_mods_root)
    bool file_picker = false;       // the platform has a native file picker
    std::string log_path;           // active persistent session log file (or log dir)
    std::string crash_dir;          // directory where automatic crash dumps are saved
    bool pause_supported = true;
    bool visual_inspector_active = false;
    bool play_stats = false;        // play statistics can be sent: the player is asked once
    std::vector<std::pair<int, int>> resolutions;  // enumerated OS display modes (WxH, sorted)
};

// A full-screen place that takes over a hub tab (the Workshop on MODS). It draws and handles input itself; the Menu
// carries out where to go next.
class Page {
public:
    enum class Go { Stay, Home, PrevTab, NextTab, Race, RaceSetup, Settings };
    struct Frame {
        float w = 1280, h = 720;
        Glyphs glyphs = Glyphs::PlayStation;
        const uint16_t *pad = nullptr;  // Config::menu_pad
        float text = 1;                 // the player's text size, 1..2
        bool contrast = false, still = false;  // high contrast; less movement
    };
    virtual ~Page() = default;
    virtual void enter(int from) = 0;   // from < 0 / > 0: stepped in from the hub tab after / before it
    virtual Go update(const Input &in, Sound &sound, bool in_lobby) = 0;
    virtual const std::string &track() const = 0;  // Race / RaceSetup: the track's name
    virtual void draw(ImDrawList *dl, const Frame &f) = 0;
    virtual void prepare(const Frame &) {}  // while other tabs show: get ready to appear at once
};

// The Dares page's requests (dares_page.h). A dare or cut event to start as it stands, whatever Quick Race is set to.
struct EventLaunch {
    std::string track, event, car;
    uint32_t vehicle = 0;
    bool split = false, own_cars = false;  // own cars: the seats' cars in place of `car`
    int ai = -1, laps = -1, drivers = 0;
    bool eve = false;  // one event of an Eve (quick_eve.h), not a dare
};
enum class DaresView { Dares, Result, Pick, Feats, Lost };  // Pick: choosing one for the lobby
struct DaresAsk { DaresView view = DaresView::Dares; int dare = 0; };

class Menu;

// HOME and QUICK RACE (with its choosers, custom rules and the seat screen) as one full-screen place (play_ui.h).
// The Menu keeps the race being set up; the page shows it and changes it through the Menu's own actions.
class HubPage {
public:
    struct Spot { std::string id, label, role; float x, y, w, h; bool selected; };  // pixels; for the accessibility tree
    virtual ~HubPage() = default;
    virtual void update(Menu &menu, const Input &in, Effects &fx) = 0;
    virtual void draw(ImDrawList *dl, const Page::Frame &f, Menu &menu) = 0;
    virtual void prepare(const Page::Frame &f) = 0;  // while other tabs show
    virtual void opened() = 0;                       // the menu opened, or a garage visit ended
    virtual const std::vector<Spot> &spots() const = 0;
    virtual bool takes_key() const { return false; }   // the next key is an answer, not a menu key
    virtual bool takes_text() const { return false; }  // letters are being typed
};

// Whether a vehicle number is one of a model's paints.
inline bool wears(const game_frontend::CarEntry &c, uint32_t number) {
    if (c.numbers.empty()) return number >= c.vehicle_num && number - c.vehicle_num < uint32_t(c.paint_count > 1 ? c.paint_count : 1);
    for (const uint32_t n : c.numbers) if (n == number) return true;
    return false;
}

class Menu {
public:
    enum class SubScreen : uint8_t { None = 0, HomeHub, MultiplayerHub, ModeBrowser, MapBrowser, CarBrowser, RulesDrawer, SeatSetup, DaresHub };
    explicit Menu(Config &cfg);
    ~Menu();
    Config &cfg() { return cfg_; }

    void set_host(const HostInfo &h) { host_ = h; }
    const HostInfo &host() const { return host_; }
    void set_network(std::shared_ptr<game_frontend::Network> n);
    void remember_join(const game_frontend::Command &command);
    void set_music(std::shared_ptr<MusicSource> m) { music_ = std::move(m); }
    MusicSource *music() const { return music_.get(); }
    game_frontend::Network *network() { return net_.get(); }

    // Opens on the remembered tab; clears transient states (rebind, details, text).
    void open();
    Effects update(const Input &in);

    Tab tab() const { return tab_; }
    void set_tab(Tab t);
    int rebinding() const { return hub() && hub()->takes_key() ? 0 : -1; }  // 0: a page waits for a key to put on a button
    bool editing_text() const { return hub() && hub()->takes_text(); }
    bool garage_code_hidden() const { return garage_code_hidden_; }  // for streaming
    std::string copy_text();       // what Cmd+C copies on this screen (the hosted Garage Code), "" if nothing
    bool dirty() const { return dirty_; }
    void clear_dirty() { dirty_ = false; }
    void mark_dirty() { dirty_ = true; }

    // The Workshop fills the MODS tab; from it Mod settings opens (a page of menu_screens.cpp).
    void set_workshop(std::unique_ptr<Page> page) { workshop_ = std::move(page); }
    Page *workshop_page() const { return workshop_.get(); }
    Page *workshop() const { return !hub() && !error_active() && tab_ == Tab::Mods && workshop_live_ ? workshop_.get() : nullptr; }

    void set_hub(std::unique_ptr<HubPage> page) { hub_ = std::move(page); }
    HubPage *hub_page() const { return hub_.get(); }
    HubPage *hub() const;  // the page when it is what shows now
    void set_dares_page(std::unique_ptr<HubPage> page) { dares_ = std::move(page); }
    void set_screens(std::unique_ptr<HubPage> page) { screens_ = std::move(page); }
    void set_online(std::unique_ptr<HubPage> page) { online_ = std::move(page); }
    HubPage *online_page() const { return online_.get(); }
    void submit_join(game_frontend::Command command);
    void cancel_join();
    void retry_join() { if (join_attempt_ && net_) submit_join(*join_attempt_); else cancel_join(); }
    void leave_online();
    void quit_game();                         // closes the game; online the others are told first
    bool in_online_game() const { return net_busy_; }
    void hide_garage_code(bool on) { garage_code_hidden_ = on; }
    void choose_for_lobby(SubScreen s);       // the track, mode or rules page for the lobby; Quick Race keeps its own set-up
    bool open_online_garage(Effects &fx);     // false: no car to work on
    HubPage *screens() const { return screens_.get(); }
    void set_race_pages(std::unique_ptr<HubPage> page) { race_ = std::move(page); }
    HubPage *race_pages() const { return race_.get(); }
    void set_setup_page(std::unique_ptr<HubPage> page) { setup_ = std::move(page); }  // shows while error_offers_disc()
    void leave_race(int nav);   // ends what is being driven and opens that place of the top strip
    void force_home();          // the same, whatever state the game is in
    bool mod_settings() const { return mod_settings_; }
    void close_mod_settings() { mod_settings_ = false; }
    std::string save_setup_as_file();
    void drive_career(int place, bool fresh) { career_warp_idx_ = place; launch_career(fresh); }
    void back_to_pause() { set_tab(Tab::Play); }
    void first_start_again() { select_home_nav(5); first_run_ = true; }
    bool keyboard_can_drive(int seat) const;  // a seat whose controller is lost
    void keyboard_takes_lost_seat(Effects &fx);
    void go_on_without_lost_seat(Effects &fx) { watch_.end(); fx.close = true; }
    bool error_offers_disc() const { return error_disc_; }
    bool error_is_fatal() const { return error_fatal_; }
    bool over_race() const;  // something is being driven behind the menu
    std::vector<std::pair<int, int>> available_resolutions() const;
    void open_dares(DaresView view = DaresView::Dares, int dare = 0);
    bool take_dares_ask(DaresAsk &ask);
    // A player on this screen: the name they gave, or "Player 2".
    std::string player_name(int seat) const {
        const std::string &n = seat <= 0 || seat > 3 ? cfg_.nickname : cfg_.player_names[seat - 1];
        return n.empty() ? "Player " + std::to_string(seat + 1) : n;
    }
    void open_names() { select_home_nav(5); names_asked_ = true; }  // Quick Race's split-screen players; menu_screens draws it
    bool take_names_ask() { return std::exchange(names_asked_, false); }
    void open_prizes() { select_home_nav(5); prizes_asked_ = true; }  // the Prizes tab of Dares and Feats; menu_screens draws it
    bool take_prizes_ask() { return std::exchange(prizes_asked_, false); }
    void launch_event(const EventLaunch &e, Effects &fx);
    void preselect_race(const std::string &track, const std::string &event);  // Quick Race with both picked
    bool play_online(const std::string &track, const std::string &event);     // in the player's lobby, opened when there is none
    void start_lobby();
    bool online_lobby() const;
    bool hosting() const { return net_ && net_->snapshot().is_host; }
    void choose_from_dares() { chooser_back_ = SubScreen::DaresHub; }         // the seat or car screen opened next returns there
    void set_session_kind_here(game_frontend::SessionKind k) { session_kind_ = k; }
    // Feat prizes (mutator::FeatBits), one switch for Cheats and Feats. Returns the prize that had to go off for it, or 0.
    bool prize_on(uint32_t bit) const;
    uint32_t toggle_prize(uint32_t bit);
    // What the race pages change and open, by id.
    std::vector<std::string> goals();
    struct Rule { std::string id, value; bool action = false; };
    std::vector<Rule> rules(int part) const;  // custom rules: 0 the mode, 1 weapons, 2 physics, 3 computer drivers
    void press(const std::string &id, Effects &fx);
    void step(const std::string &id, int dir, Effects &fx);
    void leave_home(Effects &fx);  // Back on HOME: closes over a running race, else stays
    struct RaceNumbers { int ai = -1, laps = -1; match_rules::Rules rules{}; };
    RaceNumbers race_numbers() const { return {offline_ai_bots_, offline_laps_, offline_rules_}; }
    void set_race_numbers(const RaceNumbers &n) { offline_ai_bots_ = n.ai; offline_laps_ = n.laps; offline_rules_ = n.rules; }
    void resolve_seats();                 // every seat's car name to its vehicle number, once the game has listed its cars
    int paint_count(int seat) const;
    int rules_changed() const;            // custom rules that differ from the mode's own
    bool custom_rules_apply() const;  // the engine runs them on a Battle, unless the mode has a match of its own
    std::string save_mode();              // keeps the rules as "My mode N"; returns the name
    int car_browser_seat() const { return car_browser_seat_; }
    // The car page also picks what the computer drivers take: "hunted_car" or "other_car"; empty while a person picks.
    const std::string &car_browser_for() const { return car_browser_for_; }
    void pick_field_car(const std::string &rule);
    void set_field_car(const std::string &rule, int number);
    match_rules::ModeRuleGroup mode_group();
    std::vector<std::string> events_on(const std::string &track) const;  // the modes the game has on that track
    std::vector<std::string> tracks_with_events() const;
    std::string take_launch_error() { return std::exchange(launch_error_, {}); }
    Effects update_seat_screen(const Input &in);

    ModManager &mod_manager() { return mods_; }
    void import_mod_file(const std::string &path) { status_ = mods_.import_file(path); }
    void set_time_ms(uint64_t now_ms) { now_ms_ = now_ms; }  // the host's clock (job polling)

    // Split-screen seats ("Press A to join", local_play.h)
    const SeatJoin &seat_join() const { return seat_join_; }
    bool seat_screen_open() const { return !error_active() && tab_ == Tab::Play && sub_screen_ == SubScreen::SeatSetup; }
    void open_seat_screen(int opener_device);
    const std::vector<int> &seat_devices() const { return seat_devices_; }  // committed seats (device per player)
    // Mid-match controller watch: called every frame (menu open or closed). split_gameplay = a local
    // split-screen match is running. Returns open/close/port_swaps for the host.
    Effects watch_match(const Input &in, bool split_gameplay);
    int lost_seat() const { return watch_.lost_seat(); }
    bool watches_seats() const { return watch_.active(); }
    const std::string &toast() const { return toast_; }

    // Error screen (missing/corrupt content, no disc): replaces the tabs until resolved.
    // fatal: the game cannot continue (a game panic); the screen offers only QUIT.
    void show_error(const std::string &title, const std::string &message, bool offer_disc, bool fatal = false);
    bool error_active() const { return !error_title_.empty(); }
    const std::string &error_title() const { return error_title_; }
    const std::string &error_message() const { return error_message_; }
    void set_status(const std::string &s) { status_ = s; }
    const std::string &status() const { return status_; }

    // PLAY Hub state (Screen A: Career / Solo / 2-4P Split-Screen / Online)
    game_frontend::SessionKind session_kind() const { return session_kind_; }
    void set_session_kind(game_frontend::SessionKind k);
    int split_players() const { return split_players_; }
    const std::array<game_frontend::SplitSeatConfig, 4> &split_seats() const { return split_seats_; }
    const game_frontend::MutatorDraft &mutator_draft() const { return mutator_draft_; }
    int career_warp_index() const { return career_warp_idx_; }
    int offline_ai_bots() const { return offline_ai_bots_; }
    int offline_laps() const { return offline_laps_; }
    const std::string &offline_track() const { return offline_track_; }
    const std::string &offline_event() const { return offline_event_; }
    const std::string &offline_custom_map() const { return offline_custom_map_; }
    uint8_t offline_preset() const { return offline_preset_; }

    // Screen B (Visual Mode, Map & Car Browser) & Screen C (Customize Rules Drawer) state
    SubScreen sub_screen() const { return sub_screen_; }
    void set_sub_screen(SubScreen s);
    bool home_hub_open() const { return !error_active() && !quick_rail_ && tab_ == Tab::Play && sub_screen_ == SubScreen::HomeHub; }
    void activate_home_card(int idx, Effects &fx);
    void select_home_nav(int nav_idx);
    // The one tab model: the top bar's pills (HOME, CAREER, QUICK RACE, MULTIPLAYER, MODS, SETTINGS, CHEATS).
    // L1/R1 step between pills (wrapping) on every screen; sections inside a screen are on L2/R2
    // (Input::section). SETTINGS holds three pages (Settings, Graphics, Inputs).
    static constexpr int kNavCount = 7;
    int nav_index() const;
    void step_nav(int dir);
    bool first_run() const { return first_run_; }
    // "Share play statistics?", once, in place of Home. Anything online goes first; then it waits for the next Home.
    bool asks_play_stats() const { return host_.play_stats && !cfg_.play_stats && !first_run_ && !net_busy_ && !join_attempt_ && home_hub_open() && !over_race(); }
    int browser_category() const { return browser_cat_; }
    void set_browser_category(int c);
    struct BrowserItem {
        std::string id;
        std::string title;
        std::string subtitle;
        std::string badge;
        std::string track_art; // UIBIG.RES track key for thumbnail
        uint32_t car_num = 0;  // UICAR.RES vehicle number for car portrait
        uint8_t preset_id = 0;
        bool is_custom_map = false;
        bool is_custom_mode = false;
        bool is_car = false;
        bool is_trailer = false;
        bool is_modded = false;
        std::string series;  // of a car added by a mod
        bool is_save_new = false;
        bool is_career = false;  // the painted car from the Career garage
        int paint = 0;
        bool featured = false;
    };
    std::vector<BrowserItem> browser_items() const;
    bool retail_track_offers(const std::string &track, const std::string &event) const;
    std::string track_for(const std::string &event, const std::string &wish) const;
    // Keeps the chosen mode possible on the chosen track: Battle when the track has it, else its first event.
    void fit_event_to_track();
    void launch_failed(const std::string &why);  // the race could not start: Quick Race again, saying why
    void activate_browser_item(int idx, Effects &fx);
    void reset_rules();  // back to the picked mode as it was

    // Screen D (In-Match Translucent Pause Rail) state
    bool quick_rail_open() const { return quick_rail_; }
    void set_quick_rail(bool on);

    // The menu's own defaults per tab (Triangle / Y); exposed for tests.
    void reset_tab(Tab t);

private:
    Effects update_page(const Input &in);
    void lobby_option(const std::string &text);
    std::vector<std::string> car_names() const;
    void sync_draft_from_preset(uint8_t preset_id);
    void sync_draft_from_config(const mutator::GametypeConfig &cfg, uint8_t preset_id);
    void push_mutator_draft();
    void launch_offline_match(bool split, Effects &fx);
    void commit_seats();
    void launch_career(bool new_career);

    Config &cfg_;
    HostInfo host_;
    std::shared_ptr<game_frontend::Network> net_;
    std::unique_ptr<game_frontend::Command> join_attempt_;
    bool garage_code_hidden_ = false;
    Tab tab_ = Tab::Play;
    game_frontend::SessionKind session_kind_ = game_frontend::SessionKind::Solo;
    int split_players_ = 2;
    std::array<game_frontend::SplitSeatConfig, 4> split_seats_{};
    std::string offline_track_ = "Anoka";
    std::string offline_event_ = "Battle";
    std::string offline_custom_map_;
    uint8_t offline_preset_ = 0;
    int offline_ai_bots_ = -1; // -1 = GAME DEFAULT (retail roster), 0..kMaxCars-humans explicit (top = fill)
    int offline_laps_ = -1;  // -1 = game default, 1..50
    match_rules::Rules offline_rules_{};  // KILLS TO WIN / TIME LIMIT / FLAGS TO WIN / TARGETS (0 = game default)
    int career_warp_idx_ = 0;  // 0 = Home Base .. 7 = Troy's Place
    game_frontend::MutatorDraft mutator_draft_{}, draft_base_{};  // base: the mode as it was picked
    std::unique_ptr<HubPage> hub_;
    bool net_busy_ = false;  // a lobby or a failed join owns PLAY; refreshed by update()
    std::optional<std::chrono::steady_clock::time_point> quit_at_;
    std::string launch_error_;
    SubScreen sub_screen_ = SubScreen::None, chooser_back_ = SubScreen::None;
    void leave_chooser() { car_browser_for_.clear(); sub_screen_ = std::exchange(chooser_back_, SubScreen::None); }
    void take_seats(bool split, Effects &fx);  // the joined controllers onto the match's player ports
    std::unique_ptr<HubPage> dares_, screens_, online_, race_, setup_;
    struct RaceSetup { std::string track, event, map; uint8_t preset; game_frontend::MutatorDraft draft, base; };
    std::unique_ptr<RaceSetup> own_setup_;  // Quick Race's, while the lobby borrows its pages
    DaresAsk dares_ask_;
    bool prizes_asked_ = false, names_asked_ = false;
    bool dares_asked_ = false, dare_launched_ = false;
    int browser_cat_ = 0;
    size_t seats_checked_ = 0;  // size of the car list the seats were last checked against
    int car_browser_seat_ = 0;
    std::string car_browser_for_;
    bool quick_rail_ = false;
    ModManager mods_;
    uint64_t now_ms_ = 0;
    SeatJoin seat_join_;
    std::vector<int> seat_devices_;  // committed: device per player (0..3 port, kKeyboardDevice)
    SeatWatch watch_;
    int last_source_ = -1;
    std::unique_ptr<Page> workshop_;
    bool workshop_live_ = false;   // entered since the MODS tab was opened
    bool mod_settings_ = false;    // opened from the Workshop
    int workshop_from_ = 0;        // which side step_nav() came from
    std::string toast_;
    std::shared_ptr<MusicSource> music_;
    bool first_run_ = false;  // this open is the first launch: SETTINGS shows the accessibility setup first
    bool dirty_ = false;
    std::string status_;
    std::string error_title_, error_message_;
    bool error_disc_ = false, error_fatal_ = false;
};

// Steering response (input mapping only; the game's physics is untouched): applies an
// inner dead zone (percent of travel), an outer saturation point and a response curve
// (100 = linear, >100 = finer control near the centre) to a 0..255 DualShock axis.
uint8_t shape_axis(uint8_t v, int inner_pct, int outer_pct, int curve_pct);
// Trigger pressure (0..255, 0 = released) through a dead zone and response curve; full travel
// (and the 255 of a face button or key) stays 255.
uint8_t shape_trigger(uint8_t v, int deadzone_pct, int curve_pct);

}  // namespace frontend
