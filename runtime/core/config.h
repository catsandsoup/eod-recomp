// config.h - user settings (eod.ini next to the executable), shared by the
// game and the setup program (eodsetup).
#pragma once
#include <atomic>
#include <string>
#include <utility>
#include <vector>

inline constexpr int kLegacyMaxRenderScale = 6;
inline constexpr int kMaxRenderScale = 8;

enum PadKey {
    KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
    KEY_CROSS, KEY_CIRCLE, KEY_SQUARE, KEY_TRIANGLE,
    KEY_L1, KEY_R1, KEY_L2, KEY_R2, KEY_L3, KEY_R3,
    KEY_START, KEY_SELECT,
    KEY_COUNT
};

// A saved preference read by the render threads and changed by live controls.
class ModernRendererPreference {
public:
    ModernRendererPreference() = default;
    ModernRendererPreference(const ModernRendererPreference &other) : value_(bool(other)) {}
    ModernRendererPreference &operator=(const ModernRendererPreference &other) { return *this = bool(other); }
    ModernRendererPreference &operator=(bool enabled) {
        value_.store(enabled, std::memory_order_relaxed);
        return *this;
    }
    operator bool() const { return value_.load(std::memory_order_relaxed); }
    bool toggle() {
        bool enabled = *this;
        while (!value_.compare_exchange_weak(enabled, !enabled, std::memory_order_relaxed)) {}
        return !enabled;
    }

private:
    std::atomic<bool> value_{false};
};

// Menu actions a player can move to another pad button (Config::menu_pad).
enum MenuAction { MENU_ACCEPT, MENU_BACK, MENU_DETAILS, MENU_RESET, MENU_TAB_LEFT, MENU_TAB_RIGHT, MENU_SECTION_LEFT,
                  MENU_SECTION_RIGHT, MENU_ACTION_COUNT };
// The remappable buttons, in menu order, and their names (PlayStation / Xbox).
extern const uint16_t kMenuPadButtons[MENU_ACTION_COUNT];
const char *menu_button_name(uint16_t bit, bool xbox);  // "CROSS" / "A"; "" for a bit outside kMenuPadButtons
// Moves action `a` to `bit`, swapping with whichever action held it (the table stays a permutation).
void menu_pad_assign(uint16_t (&pad)[MENU_ACTION_COUNT], int a, uint16_t bit);

struct Config {
    // [Video]
    std::string detail = "maximum";  // car/scenery/filtering detail preset (original | high | maximum); LIVE
    float draw_distance = 1.0f;      // track draw distance multiplier 1..8 (1 = original)
    int fov = 75;                    // 3D camera field of view in degrees (60..120, default 75 = native); LIVE
#if defined(__APPLE__) && defined(EOD_VULKAN)
    std::string renderer = "vulkan";  // vulkan | software (macOS)
#elif defined(__APPLE__)
    std::string renderer = "software";
#else
    std::string renderer = "vulkan";  // vulkan | d3d11 | software | warp (Direct3D 11 in software)
#endif
    int adapter = 0;                 // DXGI adapter index
    bool fullscreen = true;          // borderless window covering the monitor
    int width = 1280, height = 960;  // window client size (auto-detected to native OS desktop on first launch)
    bool resolution_explicit = false; // true when Width/Height was loaded from eod.ini
    bool vsync = false;              // off: decoupled 60 Hz sim, presents at display refresh - 3 (fps_limit)
    int fps_limit = -1;              // VSync off only: 0 = uncapped, -1 = display refresh - 3 (stays in VRR range), else Hz
    std::string aspect = "display";  // always derived automatically from active resolution (Width x Height)
    int render_scale = 0;            // 0 = auto (derived from active resolution height)
    bool smooth_display = true;      // bilinear filtering when scaling the image to the window
    bool frame_skip = true;          // drop frames when drawing can't keep up (the game keeps its speed)
    bool show_fps = false;           // frame rate in a corner (d3d11 renderer)
    bool extra_cameras = false;      // include extra chase/rear/overhead/TV views on the camera button
    // the modern renderer (Windows, d3d11): switched live in the Graphics panel, F9 or L1+R1+R3;
    // its effects in percent of the default look (docs/SCENE_CAPTURE.md "Modern renderer")
    ModernRendererPreference modern_renderer;
    ModernRendererPreference plume_modern; // native Plume look, independent of the legacy GS preference
    bool remaster_engine = false;          // Halo 2 Anniversary zero-VU/GS Forward+ Linear HDR engine (Look=Remaster)
    // the native renderer (docs/NATIVE_RENDERER.md, R1): queued 3D objects drawn by plume
    bool native_renderer = false;
    // split-screen views run the single-view track passes, mlist and water (P8; docs/NATIVE_RENDERER.md R2)
    bool split_screen_parity = true;
    int modern_shadows = 100;        // sun shadow strength (0: off)
    bool modern_soft_shadows = true; // soft shadows that harden at contact
    int modern_reflections = 100;    // paint clear coat, sky reflections, highlights
    int modern_ao = 100;             // ambient occlusion
    int modern_bloom = 100;
    int modern_vignette = 0;
    int modern_exposure = 100;
    int modern_haze = 100;           // distance haze
    int modern_grade = 100;          // colour grade (saturation and contrast)
    // [Accessibility]
    int text_size = 100;         // smallest menu text, percent of 26 px at 1080p (Xbox XAG 101 minimum); 100..200
    bool high_contrast = false;  // menu theme with >= 7:1 text contrast and no photos behind text (XAG 102)
    bool less_movement = false;  // menus: nothing slides, zooms or fades (XAG 117)
    // Pad button (PadButton bit) for each menu action (MenuAction). Always a permutation of the eight remappable
    // buttons (cross circle square triangle L1 R1 L2 R2), so no action can be left without a button.
    uint16_t menu_pad[8] = {0x4000, 0x2000, 0x8000, 0x1000, 0x0400, 0x0800, 0x0100, 0x0200};
    bool first_run_done = false; // the first menu open shows the accessibility settings before HOME
    // [Audio]
    bool audio = true;
    int menu_music_volume = 10;  // music in menus, hubs, and garages
    int music_volume = 100;      // in-race and custom soundtrack volume (0-100 percent)
    int engine_volume = 100;     // vehicle engine audio (0-100 percent)
    int sfx_volume = 100;        // collisions, tires, explosions, crowd, UI effects (0-100 percent)
    int announcer_volume = 100;  // race announcer and speech (0-100 percent)
    int voice_volume = 100;      // incoming chat, 0-200 percent
    bool lower_game_during_voice = true;
    int volume = 100;            // master volume, percent
    bool mono = false;           // both ears hear everything
    // [Input] keyboard driving bindings: key names separated by commas (see key_code)
    std::string keys[KEY_COUNT];
    std::string turbo_keys = "Shift";  // dedicated Turbo key(s), distinct from Shoot Chicken (keys[KEY_L2])
    bool vibration[4] = {true, true, true, true};  // each player
    // which button does what while driving, by pad_mapping::DriveAction (runtime/platform/trigger_driving_map.h)
    uint16_t drive_pad[9] = {0x0200, 0x0100, 0x2000, 0x8000, 0x0400, 0x1000, 0x0800, 0x4000, 0x0001};
    int quick_events = 1;            // Quick Race: 1 = one race, 3, 5 or 7 = an Eve of that many events
    std::string own_eve_track, own_eve;  // the player's own Eve: its track, and "event|event|event"
    int ai_difficulty = 2;           // computer drivers in Quick Race: 1 Rookie, 2 Pro, 3 Veteran, 4 Champ, 5 Legend
    bool lobbies_open_only = true, lobbies_no_mods = false;  // the public lobby list shows: only ones to join; none with mods
    std::string lobbies_mode;        // only this mode, empty = any
    int lobbies_sort = 0;            // 0 best, 1 fullest, 2 nearest first
    bool kph = false;                // speeds in KPH, not MPH
    std::string button_pictures = "auto";  // auto | xbox | playstation
    // per player (P1, P2) left-stick shaping, input mapping only (frontend::shape_axis):
    // inner dead zone %, outer saturation %, steering response curve (100 = linear)
    int stick_deadzone[2] = {0, 0};
    int stick_outer[2] = {100, 100};
    int stick_curve[2] = {100, 100};
    // per player trigger (Modern gas/brake) shaping: dead zone %, response curve (100 = linear)
    int trigger_deadzone[2] = {0, 0};
    int trigger_curve[2] = {100, 100};
#ifndef _WIN32  // SDL3 input options
    int keyboard_port = -1;          // -1: automatic, 0: disabled, 1 or 2: player port
    std::string keyboard_layout = "racing"; // racing (context-aware WASD/arrows) | original (Key_* bindings)
#endif
    // [System]
    std::string memcard_dir;  // empty: <game folder>/memcard
    std::string data_dir;     // empty: the executable's folder
    bool pause_in_menu = true;  // the game stops while the in-game menu (F1) is open
    bool fast_boot = true;      // instant PC boot: skip intros, title screen, memcard & loading holds
    bool skip_intros = true;    // skip startup .PSS intro movies (Atari / Infogrames / Monster Games)
    bool skip_memcard = true;   // skip PS2 memory card boot hold/prompt delays (save still loads)
    bool send_crash_reports = true; // crash files without personal data go to the project's server at the next start
    int play_stats = 0;         // play statistics (src/play_stats.h): 0 not asked yet, 1 yes, 2 no
    bool verbose_logging = false; // emit detailed runtime diagnostics to the session log
    // [Gameplay] each car's damage_scale (from its file; the game ignores it,
    // its menu durability ratings follow it) multiplies the damage it takes
    bool car_durability = false;
    bool manual_recovery = false; // humans: SELECT recovery only, no countdown reset
    // detached wheel/panel debris pools grow past the scene's PS2 phob count (offline only;
    // online events keep the PS2 pools so every peer simulates the same; src/debris_pool.cpp)
    bool expand_debris = true;
    // [Online]
    std::string player_names[3]; // split-screen players 2 to 4; empty: "Player 2"
    std::string nickname; // empty chooses a new callsign for each online session
    int snapshot_buffer_ms = 100;
    // [Cheats & Gameplay Mods]
    bool unlock_all = true;            // unlock all cars, tracks, dares, and feats out of the box
    bool career_cheats = true;         // allow cheats in career mode (master cheat flag)
    bool cheat_turbo = false;          // turbo boost active on L2
    bool cheat_chickens = false;       // chicken fight active on L2
    uint32_t feat_prizes = 0;          // feat prizes switched on, bits of mutator::FeatBits (turbo and chickens have their own switches)
    bool cheat_invincible = false;     // human players take no mechanical/deformation damage; AI remain vulnerable
    float turbo_scale = 1.75f;         // multiplier for turbo push force and top speed
    float chicken_force_scale = 1.0f;  // multiplier for chicken explosion blast force
    float chicken_radius_scale = 1.0f; // multiplier for chicken explosion blast radius
    float chicken_reload = 3.0f;       // seconds between chicken shots (3 = original)
    bool battle_bots = true;          // fill Battle to four cars with AI; restart event to apply
    bool sp_battle_mode = true;        // inject Battle Mode into single player action menus with AI
    int offline_gametype = 0;          // 0 = Standard (Vanilla), 1..7 = offline Mutator preset
    int offline_ai_bots = 0;           // 0 = Auto (event default), 1..kMaxCars-1 = explicit offline AI bots
    // Career unlocks (docs/CAREER_UNLOCKS.md); all on out of the box, each live in the MODS tab
    bool career_money = true;          // Career money never below a floor (raise-to-floor on an idle frame)
    bool career_rank = true;           // Career rank held at the top (stored 1, shown 1st) without ending the Career
    bool career_open = true;           // every shop, upgrade, time challenge, Troy's Place and Eve open from the start
    bool career_all_cars = true;       // the dealer pages through every car (Phantom and the Cup car included)
    bool career_free_swap = true;      // selling or trading a car refunds its full price
    bool career_killable = true;       // highway and Malt Shop challengers in Career free roam can be wrecked
    bool career_universal_parts = true; // allow any engine, turbo, or suspension part on any chassis
    bool career_multistage_upgrades = true; // multi-stage tuning (stages 1-5, aero, brakes) with auto-swap refunds
    bool career_garage_expansion = true; // expand garage from 4 to 16 slots with UI pagination
    // [Mods] the MODS tab: each listed mod's id and whether it is on, in load order. A mod with no
    // entry is on, so a missing or partial file leaves everything enabled.
    std::vector<std::pair<std::string, bool>> mods;
    // [Career] career cars drawn as another vehicle: "845:790,859:68" (career
    // vehicle : the vehicle it looks like; set by the save editor)
    std::string car_looks;

    Config();
};

extern Config g_config;

// A film plays. It is shown with VSync whatever the setting for races is: 30 pictures a second gain nothing from a
// torn one. Every present path asks vsync_now(), not the setting.
inline std::atomic<bool> g_film_on{false};
inline bool vsync_now() { return g_config.vsync || g_film_on.load(std::memory_order_relaxed); }
extern std::string g_config_path;  // the file config_load read (where the in-game menu saves)

// Reads path into g_config (missing file or keys keep the defaults).
bool config_load(const std::string &path, Config &c = g_config);
bool config_save(const std::string &path, const Config &c = g_config);

extern const char *const kPadKeyNames[KEY_COUNT];   // ini keys ("Up", "Cross", ...)
extern const char *const kPadKeyLabels[KEY_COUNT];  // for the setup UI

// Keyboard key names <-> Windows virtual-key codes (0 if unknown).
int key_code(const std::string &name);
std::string key_name(int code);
bool config_driving_uses_key(const Config &c, int vk);
