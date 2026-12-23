// frontend.h - the in-game front end (recomp settings, mods, network-play setup).
//
// Platform-independent model: tabs, rows, controller-first navigation and the
// changes the rows make to the settings (Config). No ImGui, no OS calls: the
// overlay (overlay_core.cpp) feeds Input, applies Effects and draws the View
// (frontend_draw.cpp). Unit-tested by tests/frontend_menu_test.cpp.
//
// Top bar: HOME | CAREER | QUICK RACE | MULTIPLAYER | MODS | SETTINGS | CHEATS (L1/R1, see nav_index).
// L2/R2 switch sections inside a screen. D-pad/stick moves, left/right changes "< value >" rows,
// Cross/A selects or toggles, Circle/B goes back (closes at the top level), Square/X opens details,
// Triangle/Y resets the tab to defaults. The native game menus are
// untouched: this front end only holds recomp settings, mods and online setup.
#pragma once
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

enum class RowKind { Header, Choice, Toggle, Action, Info, Check, Text };

struct Row {
    std::string id;
    RowKind kind = RowKind::Info;
    std::string label, value;
    std::string note;   // "LIVE", "NEXT LAUNCH", "NEXT EVENT", "BUILT-IN", ...
    std::string help;   // right-hand panel text
    bool enabled = true;
    bool warn = false;  // drawn red (conflicts, errors)
    bool good = false;  // drawn green (connected, intact)
    float slider_fraction = -1;  // 0..1 draws a track in the value area
    bool checked = false;  // Check rows
};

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
    bool toggle_plume_look = false;
    bool audio = false;          // volume / sound on-off changed
    bool verbose_logging = false; // verbose logging toggled live
    bool toggle_visual_inspector = false; // toggle F9 Visual & Geometry Inspector live
    bool keys = false;           // keyboard bindings changed
    bool input_layout = false;   // controller/keyboard layout, keyboard port, deadzones
    std::vector<std::pair<int, int>> port_swaps;  // exchange these player ports, in order (INPUTS Swap, seat binding)
    bool remount_mods = false;   // the mod library changed: re-apply the local mount stack (mods::apply_local_mounts)
    bool pick_mod_file = false;  // open the native file picker for a .eodmod/.eodshare (result: Menu::import_mod_file)
    bool open = false;           // open the menu (controller lost mid-match)
    bool open_editor = false;    // open the Track / World Editor (flicker-free return to menu)
    bool open_paint_shop = false; // open the unified Garage without leaving caller
    native_garage::Request garage_request{};
    bool quit = false;           // the error screen's Quit
    bool choose_disc = false;    // the error screen's disc chooser was confirmed: path in disc_path
    bool retry = false;          // the error screen's Retry
    std::string disc_path;
};

enum class PlumeLook { Unavailable, Classic, Modern };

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
    PlumeLook plume_look = PlumeLook::Unavailable;
    bool legacy_modern_available = false;
    bool visual_inspector_active = false;
    std::vector<std::pair<int, int>> resolutions;  // enumerated OS display modes (WxH, sorted)
};

// A full-screen place that takes over a hub tab (the Workshop on MODS). It draws and handles input itself; the Menu
// carries out where to go next.
class Page {
public:
    enum class Go { Stay, Home, PrevTab, NextTab, Race, RaceSetup, Advanced };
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
};
enum class DaresView { Dares, Result, Pick };  // Pick: choosing one for the lobby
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
};

class Menu {
public:
    explicit Menu(Config &cfg);
    ~Menu();
    Config &cfg() { return cfg_; }

    void set_host(const HostInfo &h) { host_ = h; }
    const HostInfo &host() const { return host_; }
    void set_network(std::shared_ptr<game_frontend::Network> n);
    void remember_join(const game_frontend::Command &command);
    void set_music(std::shared_ptr<MusicSource> m) { music_ = std::move(m); }
    bool music_open() const { return music_open_; }
    game_frontend::Network *network() { return net_.get(); }

    // Opens on the remembered tab; clears transient states (rebind, details, text).
    void open();
    Effects update(const Input &in);

    Tab tab() const { return tab_; }
    void set_tab(Tab t);
    int selected() const { return sel_[error_active() ? (int)Tab::Count : (int)tab_]; }
    void select(int row);
    const std::vector<Row> &rows() { return rows_for(error_active() ? Tab::Count : tab_); }
    std::vector<Row> &rows_for(Tab t);
    bool details_open() const { return details_; }
    int rebinding() const { return rebind_; }   // pad key index waiting for a keyboard key, -1 none
    bool editing_text() const { return !text_id_.empty(); }
    const std::string &text_value() const { return text_; }
    const std::string &pic_track() const { return pic_track_; }
    uint32_t pic_car() const { return pic_car_; }
    const char *online_modal_title() const;
    bool garage_code_hidden() const { return garage_code_hidden_; }  // lobby HIDE GARAGE CODE (streamers)
    int online_browse_tab() const { return online_browse_tab_; }      // 0 FRIENDS, 1 LOCAL NETWORK
    int online_lobby_tab() const { return online_lobby_tab_; }        // 0 LOBBY, 1 RACE RULES
    std::string copy_text();       // what Cmd+C copies on this screen (the hosted Garage Code), "" if nothing
    bool dirty() const { return dirty_; }
    void clear_dirty() { dirty_ = false; }

    // The Workshop fills the MODS tab when set; its ADVANCED opens the mod manager below.
    void set_workshop(std::unique_ptr<Page> page) { workshop_ = std::move(page); }
    Page *workshop_page() const { return workshop_.get(); }
    Page *workshop() const { return !error_active() && tab_ == Tab::Mods && !music_open_ && !mods_advanced_ && workshop_live_ ? workshop_.get() : nullptr; }

    void set_hub(std::unique_ptr<HubPage> page) { hub_ = std::move(page); }
    HubPage *hub_page() const { return hub_.get(); }
    HubPage *hub() const;  // the page when it is what shows now
    void set_dares_page(std::unique_ptr<HubPage> page) { dares_ = std::move(page); }
    void open_dares(DaresView view = DaresView::Dares, int dare = 0);
    bool take_dares_ask(DaresAsk &ask);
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
    // The hub page's way in: the same actions the rows run, by row id.
    void press(const std::string &id, Effects &fx);
    void step(const std::string &id, int dir, Effects &fx);
    void leave_home(Effects &fx);  // Back on HOME: closes over a running race, else stays
    struct RaceNumbers { int ai = -1, laps = -1; match_rules::Rules rules{}; };
    RaceNumbers race_numbers() const { return {offline_ai_bots_, offline_laps_, offline_rules_}; }
    void set_race_numbers(const RaceNumbers &n) { offline_ai_bots_ = n.ai; offline_laps_ = n.laps; offline_rules_ = n.rules; }
    void resolve_seats();                 // every seat's car name to its vehicle number, once the game has listed its cars
    int paint_count(int seat) const;
    int rules_changed() const;            // custom rules that differ from the mode's own
    bool custom_rules_apply() const { return offline_preset_ > 0 || offline_event_ == "Battle"; }  // the engine runs them on a Battle
    std::string save_mode();              // keeps the rules as "My mode N"; returns the name
    int car_browser_seat() const { return car_browser_seat_; }
    std::string take_launch_error() { return std::exchange(launch_error_, {}); }
    Effects update_seat_screen(const Input &in);

    // MODS tab (mod_manager.h); the Custom Music sub-list stays a row list (music_open()).
    ModManager &mod_manager() { return mods_; }
    void import_mod_file(const std::string &path) { mods_.import_file(path); }
    void set_time_ms(uint64_t now_ms) { now_ms_ = now_ms; }  // the host's clock (job polling)

    // Split-screen seats ("Press A to join", local_play.h)
    const SeatJoin &seat_join() const { return seat_join_; }
    bool seat_screen_open() const { return !error_active() && tab_ == Tab::Play && sub_screen_ == SubScreen::SeatSetup; }
    void open_seat_screen(int opener_device);
    const std::vector<int> &seat_devices() const { return seat_devices_; }  // committed seats (device per player)
    int inputs_swap_from() const { return swap_from_; }                      // INPUTS: first port picked for Swap
    // Mid-match controller watch: called every frame (menu open or closed). split_gameplay = a local
    // split-screen match is running. Returns open/close/port_swaps for the host.
    Effects watch_match(const Input &in, bool split_gameplay);
    int lost_seat() const { return watch_.lost_seat(); }
    const std::string &toast() const { return toast_; }

    // Error screen (missing/corrupt content, no disc): replaces the tabs until resolved.
    // fatal: the game cannot continue (a game panic); the screen offers only QUIT.
    void show_error(const std::string &title, const std::string &message, bool offer_disc, bool fatal = false);
    bool error_active() const { return !error_title_.empty(); }
    const std::string &error_title() const { return error_title_; }
    const std::string &error_message() const { return error_message_; }
    bool browsing() const { return browse_; }
    const std::string &browse_dir() const { return browse_dir_; }
    void set_status(const std::string &s) { status_ = s; }
    const std::string &status() const { return status_; }

    // Scroll offset of the selected tab's list (rows kept visible by the view).
    int scroll() const { return scroll_[error_active() ? (int)Tab::Count : (int)tab_]; }
    void set_scroll(int s) { scroll_[error_active() ? (int)Tab::Count : (int)tab_] = s; }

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
    int distinct_chassis_count() const;

    // Screen B (Visual Mode, Map & Car Browser) & Screen C (Customize Rules Drawer) state
    enum class SubScreen : uint8_t { None = 0, HomeHub, MultiplayerHub, ModeBrowser, MapBrowser, CarBrowser, RulesDrawer, SeatSetup, DaresHub };
    SubScreen sub_screen() const { return sub_screen_; }
    void set_sub_screen(SubScreen s);
    bool home_hub_open() const { return !error_active() && !quick_rail_ && tab_ == Tab::Play && sub_screen_ == SubScreen::HomeHub; }
    bool multiplayer_hub_open() const { return !error_active() && !quick_rail_ && tab_ == Tab::Play && sub_screen_ == SubScreen::MultiplayerHub; }
    int home_selected() const { return home_sel_; }
    void set_home_selected(int idx);
    int multi_selected() const { return multi_sel_; }
    void set_multi_selected(int idx);
    void activate_home_card(int idx, Effects &fx);
    void activate_multi_card(int idx, Effects &fx);
    void select_home_nav(int nav_idx);
    // The one tab model: the top bar's pills (HOME, CAREER, QUICK RACE, MULTIPLAYER, MODS, SETTINGS, CHEATS).
    // L1/R1 step between pills (wrapping) on every screen; sections inside a screen are on L2/R2
    // (Input::section). SETTINGS holds three pages (Settings, Graphics, Inputs).
    static constexpr int kNavCount = 7;
    int nav_index() const;
    void step_nav(int dir);
    bool first_run() const { return first_run_; }
    // RESET DEFAULTS asks first: -1 closed, 0 = KEEP (the default), 1 = RESET. A confirms, B keeps.
    int reset_confirm() const { return reset_confirm_; }
    void set_reset_choice(int c) { if (reset_confirm_ >= 0) reset_confirm_ = c ? 1 : 0; }
    int browser_category() const { return browser_cat_; }
    void set_browser_category(int c);
    int browser_selected() const { return browser_sel_; }
    void set_browser_selected(int idx) { browser_sel_ = idx; }
    int browser_first_row() const { return browser_row_; }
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
    int rules_tab() const { return rules_tab_; } // 0=MODE RULES, 1=FEATS & WEAPONS, 2=PHYSICS & SCALE, 3=BOTS & ROLES
    void set_rules_tab(int t);
    void reset_rules();  // back to the picked mode as it was

    // Screen D (In-Match Translucent Pause Rail) state
    bool quick_rail_open() const { return quick_rail_; }
    void set_quick_rail(bool on);
    bool quick_scoreboard_open() const { return quick_scoreboard_; }
    bool save_prompt_open() const { return save_prompt_; }
    bool classic_ps2_mode() const { return !cfg_.unified_frontend; }

    // The menu's own defaults per tab (Triangle / Y); exposed for tests.
    void reset_tab(Tab t);
    void reset_current_tab(Effects &fx);

private:
    std::string pic_track_;
    uint32_t pic_car_ = 0;
    void rebuild(Tab t);
    void rows_play(std::vector<Row> &r);
    void rows_graphics(std::vector<Row> &r);
    void rows_mods(std::vector<Row> &r);
    void rows_cheats(std::vector<Row> &r);
    void rows_settings(std::vector<Row> &r);
    void rows_inputs(std::vector<Row> &r);
    void rows_online(std::vector<Row> &r);           // frontend_online.cpp
    bool activate_online(const Row &row, Effects &fx);  // frontend_online.cpp: lobby/browser ids; false = not ours
    bool update_online(const Input &in, Effects &fx);   // frontend_online.cpp: tabs (L2/R2) + pad code entry
    void rows_rules_drawer(std::vector<Row> &r);
    void rows_quick_rail(std::vector<Row> &r);
    void rows_error(std::vector<Row> &r);
    void submit_join(game_frontend::Command command);
    void cancel_join();
    void close_map_picker();
    void sync_draft_from_preset(uint8_t preset_id);
    void sync_draft_from_config(const mutator::GametypeConfig &cfg, uint8_t preset_id);
    void push_mutator_draft();
    void launch_offline_match(bool split, Effects &fx);
    void commit_seats();
    void export_share(Effects &fx);
    void launch_career(bool new_career);
    void change(const Row &row, int dir, Effects &fx);
    void activate(const Row &row, Effects &fx);
    std::vector<std::pair<int, int>> available_resolutions() const;
    void move_selection(int dy);
    void browse_into(const std::string &dir);

    Config &cfg_;
    HostInfo host_;
    int pending_width_ = 0;
    int pending_height_ = 0;
    std::shared_ptr<game_frontend::Network> net_;
    std::unique_ptr<game_frontend::Command> join_attempt_;
    enum class OnlineDialog { None, Connecting, Failure } online_dialog_ = OnlineDialog::None;
    int online_browse_tab_ = 0, online_lobby_tab_ = 0;
    bool garage_code_hidden_ = false;
    bool in_lobby_rows_ = false;  // last rows_online built the lobby
    bool focus_first_row_ = false;  // rows_online just entered the lobby: rebuild focuses START / READY
    bool confirm_force_start_ = false;
    int pad_char_ = -1;                 // code entry: alphabet index chosen with the d-pad, -1 none
    std::string online_error_title_;    // typed join/session error (NOT FOUND, FULL, ...)
    bool joined_lobby_ = false;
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
    std::string launch_error_;
    SubScreen sub_screen_ = SubScreen::None, chooser_back_ = SubScreen::None;
    void leave_chooser() { sub_screen_ = std::exchange(chooser_back_, SubScreen::None); }
    void take_seats(bool split, Effects &fx);  // the joined controllers onto the match's player ports
    std::unique_ptr<HubPage> dares_;
    DaresAsk dares_ask_;
    bool dares_asked_ = false, dare_launched_ = false;
    int home_sel_ = 0;
    int multi_sel_ = 0;
    int browser_cat_ = 0;
    size_t seats_checked_ = 0;  // size of the car list the seats were last checked against
    int browser_sel_ = 0;
    int browser_row_ = 0;  // first card row shown; only keys and the wheel move it, so a card stays under the mouse
    int car_browser_seat_ = 0;
    int rules_tab_ = 0;
    bool quick_rail_ = false;
    bool quick_scoreboard_ = false;
    bool save_prompt_ = false;
    game_frontend::TransitionRequest pending_save_jump_{};
    int sel_[(int)Tab::Count + 1] = {};
    int scroll_[(int)Tab::Count + 1] = {};
    std::vector<Row> rows_[(int)Tab::Count + 1];  // [Count] = error screen
    ModManager mods_;
    uint64_t now_ms_ = 0;
    SeatJoin seat_join_;
    std::vector<int> seat_devices_;  // committed: device per player (0..3 port, kKeyboardDevice)
    SeatWatch watch_;
    int last_source_ = -1;
    std::unique_ptr<Page> workshop_;
    bool workshop_live_ = false;   // entered since the MODS tab was opened
    bool mods_advanced_ = false;   // the Workshop's Advanced: the mod manager
    int workshop_from_ = 0;        // which side step_nav() came from
    bool mods_live_ = false;  // the mod manager was opened since the MODS tab was entered
    int swap_from_ = -1;
    std::string toast_;
    std::shared_ptr<MusicSource> music_;
    std::vector<MusicSong> music_songs_;  // as of the last rows_mods()
    bool music_open_ = false;
    int reset_confirm_ = -1;
    bool first_run_ = false;  // this open is the first launch: SETTINGS shows the accessibility setup first
    int map_return_row_ = -1;
    std::string remove_player_;
    bool details_ = false;
    int rebind_ = -1;
    std::string text_id_, text_, text_before_;
    bool dirty_ = false;
    std::string status_;
    std::string error_title_, error_message_;
    bool error_disc_ = false, error_fatal_ = false, browse_ = false;
    std::string browse_dir_;
    std::vector<std::string> browse_entries_;  // full paths; "" = "use this folder"
};

// Steering response (input mapping only; the game's physics is untouched): applies an
// inner dead zone (percent of travel), an outer saturation point and a response curve
// (100 = linear, >100 = finer control near the centre) to a 0..255 DualShock axis.
uint8_t shape_axis(uint8_t v, int inner_pct, int outer_pct, int curve_pct);
// Trigger pressure (0..255, 0 = released) through a dead zone and response curve; full travel
// (and the 255 of a face button or key) stays 255.
uint8_t shape_trigger(uint8_t v, int deadzone_pct, int curve_pct);

}  // namespace frontend
