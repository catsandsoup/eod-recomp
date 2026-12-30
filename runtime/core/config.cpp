// config.cpp - eod.ini reading and writing.
#include "host_file.h"
#include "config.h"
#include "../platform/trigger_driving_map.h"
#include "../../src/battle_layout.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>

Config g_config;

const char *const kPadKeyNames[KEY_COUNT] = {"Up", "Down", "Left", "Right", "Cross", "Circle", "Square", "Triangle",
                                             "L1", "R1", "L2", "R2", "L3", "R3", "Start", "Select"};
const char *const kPadKeyLabels[KEY_COUNT] = {"Menu up", "Menu down", "Steer left", "Steer right",
                                              "Gas", "Reverse", "Brake / reverse", "Change view",
                                              "Look back", "Unused (R1)", "Shoot chicken", "Handbrake",
                                              "L3", "R3", "Pause", "Put me back on the track"};

const uint16_t kMenuPadButtons[MENU_ACTION_COUNT] = {0x4000, 0x2000, 0x8000, 0x1000, 0x0400, 0x0800, 0x0100, 0x0200};

const char *menu_button_name(uint16_t bit, bool xbox) {
    static const char *const ps[MENU_ACTION_COUNT] = {"CROSS", "CIRCLE", "SQUARE", "TRIANGLE", "L1", "R1", "L2", "R2"};
    static const char *const xb[MENU_ACTION_COUNT] = {"A", "B", "X", "Y", "LB", "RB", "LT", "RT"};
    for (int i = 0; i < MENU_ACTION_COUNT; ++i)
        if (kMenuPadButtons[i] == bit) return xbox ? xb[i] : ps[i];
    return "";
}

void menu_pad_assign(uint16_t (&pad)[MENU_ACTION_COUNT], int a, uint16_t bit) {
    if (a < 0 || a >= MENU_ACTION_COUNT || !*menu_button_name(bit, false)) return;
    for (int i = 0; i < MENU_ACTION_COUNT; ++i)
        if (i != a && pad[i] == bit) pad[i] = pad[a];
    pad[a] = bit;
}

Config::Config() {
#ifdef EOD_PLUME
    native_renderer = true;
#endif
    plume_modern = false;
    remaster_engine = false;
    render_scale = 0;  // 0 = auto (derived from active resolution height)
    frame_skip = true;
#ifdef EOD_R7_RELEASE
    fullscreen = true;
    detail = "maximum";
    draw_distance = 8.0f;
#endif
    static const char *const defaults[KEY_COUNT] = {
        "",          // KEY_UP (unused while driving)
        "",          // KEY_DOWN (unused while driving)
        "A,Left",    // KEY_LEFT: Steer left
        "D,Right",   // KEY_RIGHT: Steer right
        "W,Up",      // KEY_CROSS: Gas
        "R",         // KEY_CIRCLE: Reverse (instant reverse gear; untied from C)
        "S,Down",    // KEY_SQUARE: Brake / reverse
        "C",         // KEY_TRIANGLE: Change view / camera
        "Q",         // KEY_L1: Look back
        "",          // KEY_R1: Unused (avoids PS2 alt_reverse fallthrough)
        "F",         // KEY_L2: Shoot chicken (distinct from Turbo)
        "Space",     // KEY_R2: Handbrake
        "",          // KEY_L3
        "",          // KEY_R3
        "Escape",    // KEY_START: Pause (fixed)
        "Backspace"  // KEY_SELECT: Put me back on the track
    };
    for (int i = 0; i < KEY_COUNT; i++) keys[i] = defaults[i];
    turbo_keys = "Shift";
}

namespace {

struct KeyName {
    const char *name;
    int code;
};
const KeyName kKeys[] = {
    {"Backspace", 0x08}, {"Tab", 0x09}, {"Enter", 0x0D}, {"Shift", 0x10}, {"Ctrl", 0x11}, {"Alt", 0x12},
    {"Pause", 0x13}, {"CapsLock", 0x14}, {"Escape", 0x1B}, {"Space", 0x20}, {"PageUp", 0x21}, {"PageDown", 0x22},
    {"End", 0x23}, {"Home", 0x24}, {"Left", 0x25}, {"Up", 0x26}, {"Right", 0x27}, {"Down", 0x28},
    {"Insert", 0x2D}, {"Delete", 0x2E}, {"Numpad0", 0x60}, {"Numpad1", 0x61}, {"Numpad2", 0x62},
    {"Numpad3", 0x63}, {"Numpad4", 0x64}, {"Numpad5", 0x65}, {"Numpad6", 0x66}, {"Numpad7", 0x67},
    {"Numpad8", 0x68}, {"Numpad9", 0x69}, {"Multiply", 0x6A}, {"Add", 0x6B}, {"Subtract", 0x6D},
    {"Decimal", 0x6E}, {"Divide", 0x6F}, {"F1", 0x70}, {"F2", 0x71}, {"F3", 0x72}, {"F4", 0x73}, {"F5", 0x74},
    {"F6", 0x75}, {"F7", 0x76}, {"F8", 0x77}, {"F9", 0x78}, {"F10", 0x79}, {"F11", 0x7A}, {"F12", 0x7B},
    {"Semicolon", 0xBA}, {"Equals", 0xBB}, {"Comma", 0xBC}, {"Minus", 0xBD}, {"Period", 0xBE}, {"Slash", 0xBF},
    {"Backquote", 0xC0}, {"LeftBracket", 0xDB}, {"Backslash", 0xDC}, {"RightBracket", 0xDD}, {"Quote", 0xDE},
};

std::string trim(const std::string &s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

bool ieq(const std::string &a, const char *b) {
    size_t n = strlen(b);
    if (a.size() != n) return false;
    for (size_t i = 0; i < n; i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    return true;
}

bool to_bool(const std::string &v) { return ieq(v, "1") || ieq(v, "true") || ieq(v, "yes") || ieq(v, "on"); }

}  // namespace

int key_code(const std::string &name0) {
    std::string name = trim(name0);
    if (name.size() == 1) {
        char c = (char)toupper((unsigned char)name[0]);
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return c;
    }
    for (const KeyName &k : kKeys)
        if (ieq(name, k.name)) return k.code;
    return 0;
}

std::string key_name(int code) {
    if ((code >= 'A' && code <= 'Z') || (code >= '0' && code <= '9')) return std::string(1, (char)code);
    for (const KeyName &k : kKeys)
        if (k.code == code) return k.name;
    return "";
}

namespace {
bool list_has_key(const std::string &list, int vk) {
    if (vk <= 0) return false;
    for (size_t p = 0; p <= list.size();) {
        const size_t q = list.find(',', p);
        const std::string tok = list.substr(p, q == std::string::npos ? std::string::npos : q - p);
        if (key_code(tok) == vk) return true;
        if (q == std::string::npos) break;
        p = q + 1;
    }
    return false;
}
bool list_has_any_valid_key(const std::string &list) {
    for (size_t p = 0; p <= list.size();) {
        const size_t q = list.find(',', p);
        const std::string tok = list.substr(p, q == std::string::npos ? std::string::npos : q - p);
        const int vk = key_code(tok);
        if (vk > 0 && vk != 0x1B && vk != 0x70 && vk != 0x7A) return true;
        if (q == std::string::npos) break;
        p = q + 1;
    }
    return false;
}
constexpr int kActiveDrivingKeyIndices[] = {
    KEY_CROSS, KEY_SQUARE, KEY_CIRCLE, KEY_LEFT, KEY_RIGHT,
    KEY_R2, KEY_TRIANGLE, KEY_L1, KEY_L2, KEY_SELECT
};
}  // namespace

bool config_driving_uses_key(const Config &c, int vk) {
    if (list_has_key(c.turbo_keys, vk)) return true;
    for (int idx : kActiveDrivingKeyIndices)
        if (list_has_key(c.keys[idx], vk)) return true;
    return false;
}

std::string g_config_path = "eod.ini";

bool config_load(const std::string &path, Config &c) {
    if (&c == &g_config) g_config_path = path;
    std::ifstream file(host_path(path));
    const bool file_loaded = file.is_open();
    bool face_buttons = false;  // [Input] ControllerLayout=original
    int input_defaults = 0;  // [Input] InputDefaults: 2 = written after triggers became the default
    bool saw_legacy_remaster_look = false;
    int settings_version = 0;  // [Video] SettingsVersion
    std::string section, l;
    while (std::getline(file, l)) {
        l = trim(l);
        if (l.empty() || l[0] == ';') continue;
        if (l[0] == '[') {
            section = trim(l.substr(1, l.find(']') == std::string::npos ? std::string::npos : l.find(']') - 1));
            continue;
        }
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trim(l.substr(0, eq)), v = trim(l.substr(eq + 1));
        // The settings writer stores paths literally. A semicolon in a folder
        // name is valid on both Windows and macOS.
        if (!(ieq(section, "System") && (ieq(k, "DataPath") || ieq(k, "MemoryCard"))))
            v = trim(v.substr(0, v.find(';')));
        auto num = [&](int lo, int hi) {
            int n = atoi(v.c_str());
            return n < lo ? lo : n > hi ? hi : n;
        };
        if (ieq(section, "Video")) {
#ifdef _WIN32
            if (ieq(k, "Renderer"))
                c.renderer = ieq(v, "software") ? "software" : ieq(v, "warp") ? "warp" : ieq(v, "d3d11") ? "d3d11" : "vulkan";
#else
            if (ieq(k, "Renderer")) c.renderer = ieq(v, "software") ? "software" : ieq(v, "vulkan") ? "vulkan" : ieq(v, "warp") ? "warp" : "d3d11";
#endif
            else if (ieq(k, "Detail") && (ieq(v,"original") || ieq(v,"high") || ieq(v,"maximum")))
                c.detail = ieq(v,"maximum") ? "maximum" : ieq(v,"high") ? "high" : "original";
            else if (ieq(k, "DrawDistance")) {
                char *end = nullptr;
                const float d = strtof(v.c_str(), &end);
                if (end != v.c_str() && !*end && d >= 1 && d <= 8) c.draw_distance = d;
            }
            else if (ieq(k, "Fov")) c.fov = num(60, 120);
            else if (ieq(k, "Adapter")) c.adapter = num(0, 15);
            else if (ieq(k, "Fullscreen")) c.fullscreen = to_bool(v);
            else if (ieq(k, "Width")) { c.width = num(320, 16384); c.resolution_explicit = true; }
            else if (ieq(k, "Height")) { c.height = num(240, 16384); c.resolution_explicit = true; }
            else if (ieq(k, "VSync")) c.vsync = to_bool(v);
            else if (ieq(k, "SettingsVersion")) settings_version = num(0, 1000);
            else if (ieq(k, "FpsLimit")) c.fps_limit = ieq(v, "display") ? -1 : num(0, 1000);
            else if (ieq(k, "AspectRatio")) c.aspect = ieq(v, "display") ? "display" : ieq(v, "16:9") ? "16:9" : ieq(v, "16:10") ? "16:10" : ieq(v, "stretch") ? "stretch" : ieq(v, "4:3") ? "4:3" : "auto";
            else if (ieq(k, "RenderScale")) c.render_scale = num(0, kMaxRenderScale);
            else if (ieq(k, "SmoothDisplay")) c.smooth_display = to_bool(v);
            else if (ieq(k, "FrameSkip")) c.frame_skip = to_bool(v);
            else if (ieq(k, "ShowFps")) c.show_fps = to_bool(v);
            // ExtraCameras, the old name, is not read: the old default wrote it as 1 for everyone.
            else if (ieq(k, "MoreCameraViews")) c.extra_cameras = to_bool(v);
            else if (ieq(k, "Look") && (ieq(v, "Classic") || ieq(v, "Modern") || ieq(v, "Remaster"))) {
                // v1.1.3: Remaster/Modern graphics stripped; coerce legacy Look=Remaster/Modern to Classic.
                if (ieq(v, "Remaster") || ieq(v, "Modern")) saw_legacy_remaster_look = true;
                c.remaster_engine = false;
                c.plume_modern = false;
            }
            else if (ieq(k, "ModernRenderer")) c.modern_renderer = to_bool(v);
            else if (ieq(k, "NativeRenderer")) c.native_renderer = to_bool(v);
            else if (ieq(k, "SplitScreenParity")) c.split_screen_parity = to_bool(v);
            else if (ieq(k, "ModernShadows")) c.modern_shadows = num(0, 200);
            else if (ieq(k, "ModernSoftShadows")) c.modern_soft_shadows = to_bool(v);
            else if (ieq(k, "ModernReflections")) c.modern_reflections = num(0, 200);
            else if (ieq(k, "ModernAO")) c.modern_ao = num(0, 200);
            else if (ieq(k, "ModernBloom")) c.modern_bloom = num(0, 200);
            else if (ieq(k, "ModernVignette")) c.modern_vignette = num(0, 200);
            else if (ieq(k, "ModernExposure")) c.modern_exposure = num(25, 200);
            else if (ieq(k, "ModernHaze")) c.modern_haze = num(0, 200);
            else if (ieq(k, "ModernGrade")) c.modern_grade = num(0, 200);
        } else if (ieq(section, "Accessibility")) {
            if (ieq(k, "TextSize")) c.text_size = num(100, 200);
            else if (ieq(k, "HighContrast")) c.high_contrast = to_bool(v);
            else if (ieq(k, "LessMovement")) c.less_movement = to_bool(v);
            else if (ieq(k, "FirstRunDone")) c.first_run_done = to_bool(v);
            else if (ieq(k, "MenuButtons")) {
                // eight PadButton bits as decimal, comma separated; kept only when it is a full permutation
                uint16_t pad[MENU_ACTION_COUNT] = {};
                int n = 0;
                for (size_t p = 0; p <= v.size() && n < MENU_ACTION_COUNT;) {
                    const size_t q = v.find(',', p);
                    pad[n++] = (uint16_t)atoi(v.substr(p, q == std::string::npos ? std::string::npos : q - p).c_str());
                    if (q == std::string::npos) break;
                    p = q + 1;
                }
                bool ok = n == MENU_ACTION_COUNT;
                for (int i = 0; ok && i < MENU_ACTION_COUNT; ++i) {
                    ok = *menu_button_name(pad[i], false) != 0;
                    for (int j = 0; ok && j < i; ++j) ok = pad[j] != pad[i];
                }
                if (ok) for (int i = 0; i < MENU_ACTION_COUNT; ++i) c.menu_pad[i] = pad[i];
            }
        } else if (ieq(section, "Audio")) {
            if (ieq(k, "Enabled")) c.audio = to_bool(v);
            else if (ieq(k, "VoiceVolume")) c.voice_volume = num(0, 200);
            else if (ieq(k, "LowerGameDuringVoice")) c.lower_game_during_voice = num(0, 1) != 0;
            else if (ieq(k, "MenuMusicVolume")) c.menu_music_volume = num(0, 100);
            else if (ieq(k, "MusicVolume")) c.music_volume = num(0, 100);
            else if (ieq(k, "EngineVolume")) c.engine_volume = num(0, 100);
            else if (ieq(k, "SfxVolume")) c.sfx_volume = num(0, 100);
            else if (ieq(k, "AnnouncerVolume")) c.announcer_volume = num(0, 100);
            else if (ieq(k, "Volume")) c.volume = num(0, 100);
            else if (ieq(k, "Mono")) c.mono = to_bool(v);
        } else if (ieq(section, "Input")) {
            if (ieq(k, "Vibration")) std::fill(std::begin(c.vibration), std::end(c.vibration), to_bool(v));
            else if (ieq(k, "P1Vibration") || ieq(k, "P2Vibration") || ieq(k, "P3Vibration") || ieq(k, "P4Vibration")) c.vibration[k[1] - '1'] = to_bool(v);
            else if (ieq(k, "ButtonPictures") && (ieq(v, "xbox") || ieq(v, "playstation"))) c.button_pictures = ieq(v, "xbox") ? "xbox" : "playstation";
            else if (ieq(k, "LobbiesOpenOnly")) c.lobbies_open_only = to_bool(v);
            else if (ieq(k, "LobbiesNoMods")) c.lobbies_no_mods = to_bool(v);
            else if (ieq(k, "LobbiesMode")) c.lobbies_mode = v;
            else if (ieq(k, "LobbiesSort")) c.lobbies_sort = num(0, 2);
            else if (ieq(k, "ComputerDrivers")) c.ai_difficulty = num(1, 5);
            else if (ieq(k, "QuickEvents")) c.quick_events = num(1, 7) | 1;
            else if (ieq(k, "OwnEveTrack")) c.own_eve_track = v;
            else if (ieq(k, "OwnEve")) c.own_eve = v;
            else if (ieq(k, "SpeedInKPH")) c.kph = to_bool(v);
            else if (ieq(k, "InputDefaults")) input_defaults = atoi(v.c_str());
            else if (ieq(k, "TurboKey")) c.turbo_keys = v;
            else if (ieq(k, "DrivingButtons")) {  // nine different buttons (or migrate legacy eight)
                unsigned b[9] = {};
                const int cnt = sscanf(v.c_str(), "%u,%u,%u,%u,%u,%u,%u,%u,%u",
                                       b, b + 1, b + 2, b + 3, b + 4, b + 5, b + 6, b + 7, b + 8);
                if (cnt == 9) {
                    bool ok = true;
                    unsigned seen = 0x0008;  // Start always pauses
                    for (int i = 0; i < 9; ++i) {
                        const unsigned x = b[i];
                        ok = ok && x && x <= 0x8000 && !(x & (x - 1)) && !(seen & x);
                        seen |= x;
                    }
                    if (ok) {
                        for (int i = 0; i < 9; ++i) c.drive_pad[i] = (uint16_t)b[i];
                        face_buttons = false;
                    }
                } else if (cnt == 8) {
                    bool ok = true;
                    unsigned seen = 0x0008;
                    for (int i = 0; i < 8; ++i) {
                        const unsigned x = b[i];
                        ok = ok && x && x <= 0x8000 && !(x & (x - 1)) && !(seen & x);
                        seen |= x;
                    }
                    if (ok) {
                        static constexpr uint16_t kOldSets[3][8] = {
                            {0x0200, 0x0100, 0x1000, 0x8000, 0x0400, 0x2000, 0x0800, 0x0001},
                            {0x4000, 0x8000, 0x1000, 0x0800, 0x0400, 0x2000, 0x0100, 0x0001},
                            {0x0200, 0x0400, 0x1000, 0x2000, 0x4000, 0x0800, 0x0100, 0x0001},
                        };
                        int matched_old = -1;
                        for (int s = 0; s < 3; ++s) {
                            bool eq = true;
                            for (int i = 0; i < 8; ++i) eq = eq && b[i] == kOldSets[s][i];
                            if (eq) { matched_old = s; break; }
                        }
                        if (matched_old >= 0) {
                            std::copy(std::begin(pad_mapping::kDriveSets[matched_old].pad),
                                      std::end(pad_mapping::kDriveSets[matched_old].pad), c.drive_pad);
                        } else {
                            for (int i = 0; i < 7; ++i) c.drive_pad[i] = (uint16_t)b[i];
                            c.drive_pad[pad_mapping::DRIVE_RECOVER] = (uint16_t)b[7];
                            uint16_t turbo_btn = PAD_CROSS;
                            for (uint16_t cand : pad_mapping::kDriveButtons) {
                                if (!(seen & cand)) { turbo_btn = cand; break; }
                            }
                            c.drive_pad[pad_mapping::DRIVE_TURBO] = turbo_btn;
                        }
                        face_buttons = false;
                    }
                }
            }
            else if (ieq(k, "P1Deadzone")) c.stick_deadzone[0] = num(0, 50);
            else if (ieq(k, "P2Deadzone")) c.stick_deadzone[1] = num(0, 50);
            else if (ieq(k, "P1OuterDeadzone")) c.stick_outer[0] = num(50, 100);
            else if (ieq(k, "P2OuterDeadzone")) c.stick_outer[1] = num(50, 100);
            else if (ieq(k, "P1SteeringCurve")) c.stick_curve[0] = num(50, 300);
            else if (ieq(k, "P2SteeringCurve")) c.stick_curve[1] = num(50, 300);
            else if (ieq(k, "P1TriggerDeadzone")) c.trigger_deadzone[0] = num(0, 50);
            else if (ieq(k, "P2TriggerDeadzone")) c.trigger_deadzone[1] = num(0, 50);
            else if (ieq(k, "P1TriggerCurve")) c.trigger_curve[0] = num(50, 300);
            else if (ieq(k, "P2TriggerCurve")) c.trigger_curve[1] = num(50, 300);
#ifndef _WIN32  // SDL3 input options
            else if (ieq(k, "KeyboardPort")) c.keyboard_port = num(-1, 2);
            else if (ieq(k, "ControllerLayout")) face_buttons = ieq(v, "original");
            else if (ieq(k, "KeyboardLayout") && (ieq(v, "original") || ieq(v, "racing")))
                c.keyboard_layout = ieq(v, "racing") ? "racing" : "original";
#endif
            for (int i = 0; i < KEY_COUNT; i++)
                if (ieq(k, kPadKeyNames[i])) c.keys[i] = v;
        } else if (ieq(section, "Gameplay") || ieq(section, "Cheats")) {
            if (ieq(k, "CarDurability")) c.car_durability = to_bool(v);
            else if (ieq(k, "ManualRecovery")) c.manual_recovery = to_bool(v);
            else if (ieq(k, "ExpandDebris")) c.expand_debris = to_bool(v);
            else if (ieq(k, "UnlockAll")) c.unlock_all = to_bool(v);
            else if (ieq(k, "CareerCheats")) c.career_cheats = to_bool(v);
            else if (ieq(k, "TurboBoost") || ieq(k, "Turbo")) c.cheat_turbo = to_bool(v);
            else if (ieq(k, "ChickenFight") || ieq(k, "Chickens")) c.cheat_chickens = to_bool(v);
            else if (ieq(k, "TurboScale")) c.turbo_scale = (float)atof(v.c_str());
            else if (ieq(k, "ChickenForceScale")) c.chicken_force_scale = (float)atof(v.c_str());
            else if (ieq(k, "ChickenRadiusScale")) c.chicken_radius_scale = (float)atof(v.c_str());
            else if (ieq(k, "ChickenReload")) { const float r = (float)atof(v.c_str()); if (r >= 0.25f && r <= 10.0f) c.chicken_reload = r; }
            else if (ieq(k, "BattleBots")) c.battle_bots = to_bool(v);
            else if (ieq(k, "SinglePlayerBattle") || ieq(k, "SPBattle")) c.sp_battle_mode = to_bool(v);
            else if (ieq(k, "OfflineGametype")) { c.offline_gametype = num(0, 15); if (c.offline_gametype == 1 || c.offline_gametype == 6) c.offline_gametype = 0; }   // were Battle Royale and Chain Gang
            else if (ieq(k, "OfflineAIBots")) c.offline_ai_bots = num(0, static_cast<int>(battle_layout::kMaxCars) - 1);
            else if (ieq(k, "FeatPrizes")) c.feat_prizes = (uint32_t)std::strtoul(v.c_str(), nullptr, 0) & 0x7E4u;
            else if (ieq(k, "Invincible") || ieq(k, "GodMode")) c.cheat_invincible = to_bool(v);
            else if (ieq(k, "CareerMoney")) c.career_money = to_bool(v);
            else if (ieq(k, "CareerRank")) c.career_rank = to_bool(v);
            else if (ieq(k, "OpenCareer")) c.career_open = to_bool(v);
            else if (ieq(k, "AllCars")) c.career_all_cars = to_bool(v);
            else if (ieq(k, "FreeSwap")) c.career_free_swap = to_bool(v);
            else if (ieq(k, "KillableChallengers")) c.career_killable = to_bool(v);
            else if (ieq(k, "UniversalParts") || ieq(k, "CareerUniversalParts")) c.career_universal_parts = to_bool(v);
            else if (ieq(k, "MultiStageUpgrades") || ieq(k, "CareerMultiStage")) c.career_multistage_upgrades = to_bool(v);
            else if (ieq(k, "GarageExpansion") || ieq(k, "CareerGarageExpansion")) c.career_garage_expansion = to_bool(v);
        } else if (ieq(section, "Mods")) {
            if (!k.empty()) {
                bool found = false;
                for (auto &m : c.mods) if (m.first == k) { m.second = to_bool(v); found = true; }
                if (!found) c.mods.emplace_back(k, to_bool(v));
            }
        } else if (ieq(section, "Career")) {
            if (ieq(k, "CarLooks")) c.car_looks = v;
        } else if (ieq(section, "Online")) {
            if (ieq(k, "Nickname")) c.nickname = v;
            if (ieq(k, "Player2Name")) c.player_names[0] = v;
            if (ieq(k, "Player3Name")) c.player_names[1] = v;
            if (ieq(k, "Player4Name")) c.player_names[2] = v;
            else if (ieq(k, "SnapshotBufferMs")) c.snapshot_buffer_ms = num(60, 140);
        } else if (ieq(section, "System")) {
            if (ieq(k, "MemoryCard")) c.memcard_dir = v;
            else if (ieq(k, "DataPath")) c.data_dir = v;
            else if (ieq(k, "PauseInMenu")) c.pause_in_menu = to_bool(v);
            else if (ieq(k, "FastBoot")) c.fast_boot = to_bool(v);
            else if (ieq(k, "SkipIntros")) c.skip_intros = to_bool(v);
            else if (ieq(k, "SkipMemcard")) c.skip_memcard = to_bool(v);
            else if (ieq(k, "PlayStatistics")) c.play_stats = v == "1" ? 1 : v == "2" ? 2 : 0;
            else if (ieq(k, "SendCrashReports")) c.send_crash_reports = to_bool(v);
            else if (ieq(k, "VerboseLogging")) c.verbose_logging = to_bool(v);
        }
    }
    // A file from before DrivingButtons that chose the original controller layout keeps it.
    if (face_buttons && input_defaults >= 2) std::copy(std::begin(pad_mapping::kDriveSets[1].pad), std::end(pad_mapping::kDriveSets[1].pad), c.drive_pad);
    // Migrate pre-v3 keyboard defaults (which stored legacy PS2 emulator bindings X,Space / C=Circle / A,1=L2 / D,3=R2)
    // to unified action-based PC driving bindings, and ensure no active driving action boots disabled/empty.
    if (file_loaded) {
        const Config defaults;
        if (input_defaults < 3) {
            for (int i = 0; i < KEY_COUNT; ++i) c.keys[i] = defaults.keys[i];
            c.turbo_keys = defaults.turbo_keys;
        } else {
            c.keys[KEY_START] = "Escape";
            c.keys[KEY_R1].clear();
            c.keys[KEY_UP].clear();
            c.keys[KEY_DOWN].clear();
            c.keys[KEY_L3].clear();
            c.keys[KEY_R3].clear();
            auto pick_fallback = [&](const std::string &preferred) -> std::string {
                for (size_t p = 0; p <= preferred.size();) {
                    const size_t q = preferred.find(',', p);
                    const std::string tok = trim(preferred.substr(p, q == std::string::npos ? std::string::npos : q - p));
                    const int vk = key_code(tok);
                    if (vk > 0 && !config_driving_uses_key(c, vk)) return key_name(vk);
                    if (q == std::string::npos) break;
                    p = q + 1;
                }
                static constexpr int kFallbackPool[] = {
                    'W', 'S', 'A', 'D', 0x20, 'R', 'C', 'Q', 'F', 0x10, 0x08,
                    'I', 'K', 'J', 'L', 'V', 'B', 'N', 'M', 'G', 'H', 'U', 'O', 'P', 'Z', 'X'
                };
                for (int vk : kFallbackPool)
                    if (!config_driving_uses_key(c, vk)) return key_name(vk);
                return "Z";
            };
            for (int idx : kActiveDrivingKeyIndices) {
                if (!list_has_any_valid_key(c.keys[idx])) {
                    c.keys[idx].clear();
                    c.keys[idx] = pick_fallback(defaults.keys[idx]);
                }
            }
            if (!list_has_any_valid_key(c.turbo_keys)) {
                c.turbo_keys.clear();
                c.turbo_keys = pick_fallback(defaults.turbo_keys);
            }
        }
    }
    // v1.1.3: Migrate stale R7-poisoned eod.ini files (Look=Remaster/Modern persisted RenderScale=6
    // and FrameSkip=0 from EOD_R7_RELEASE, causing 7-11 FPS stalls on upgrade).
    if (saw_legacy_remaster_look) {
        if (c.render_scale >= 6) c.render_scale = 0;
        c.frame_skip = true;
        c.modern_renderer = false;
    }
#ifdef EOD_PLUME
    // Always enforce Plume Classic + auto render scale + display aspect on EOD_PLUME builds
    // regardless of whether Look was already Classic, so legacy eod.ini files (e.g.
    // NativeRenderer=0, RenderScale=8, AspectRatio=auto, Renderer=d3d11) upgrade cleanly.
    c.remaster_engine = false;
    c.plume_modern = false;
    c.modern_renderer = false;
    c.native_renderer = true;
    c.render_scale = 0;
    c.aspect = "display";
    if (c.renderer == "d3d11") c.renderer = "vulkan";
#endif

    // Settings files older than SettingsVersion 2 (60 Hz VSync default): move to the uncapped
    // high-refresh default once; the file is rewritten with the current version on save.
    if (file_loaded && settings_version < 2) c.vsync = false;

    return file_loaded;
}

bool config_save(const std::string &path, const Config &c) {
    FILE *f = host_fopen(path.c_str(), "w");
    if (!f) return false;
    fprintf(f, "; Test Drive: Eve of Destruction - PC port settings (written by eodsetup and the in-game menu)\n\n");
    fprintf(f, "[Video]\n");
    fprintf(f, "SettingsVersion=2\n");
    fprintf(f, "Detail=%s\n", c.detail.c_str());
    if (c.draw_distance != 1.0f) fprintf(f, "DrawDistance=%g\n", double(c.draw_distance));
    fprintf(f, "Fov=%d                 ; 3D camera field of view in degrees (60..120, default 75)\n", c.fov);
    fprintf(f, "MoreCameraViews=%d     ; 1: include extra chase/rear/overhead/TV views on the camera button\n", c.extra_cameras ? 1 : 0);
#ifdef _WIN32
    fprintf(f, "Renderer=%s        ; vulkan, d3d11, software or warp (Direct3D 11 without the graphics driver)\n", c.renderer.c_str());
#else
    fprintf(f, "Renderer=%s        ; vulkan or software\n", c.renderer.c_str());
#endif
    fprintf(f, "Adapter=%d\n", c.adapter);
    fprintf(f, "Fullscreen=%d\n", c.fullscreen ? 1 : 0);
    fprintf(f, "Width=%d\n", c.width);
    fprintf(f, "Height=%d\n", c.height);
    fprintf(f, "VSync=%d\n", c.vsync ? 1 : 0);
    if (c.fps_limit < 0) fprintf(f, "FpsLimit=display    ; VSync off: display (refresh - 3, for G-SYNC/FreeSync), 0 = uncapped, or a rate\n");
    else fprintf(f, "FpsLimit=%d    ; VSync off: display (refresh - 3, for G-SYNC/FreeSync), 0 = uncapped, or a rate\n", c.fps_limit);
    fprintf(f, "AspectRatio=%s      ; display (match drawable), auto (game option), 4:3, 16:9, 16:10 or stretch\n",
            c.aspect.c_str());
    fprintf(f, "RenderScale=%d        ; internal resolution: 0 = auto (matches active resolution), 1 = 640x448 (PS2), ...\n", c.render_scale);
    fprintf(f, "SmoothDisplay=%d\n", c.smooth_display ? 1 : 0);
    fprintf(f, "FrameSkip=%d\n", c.frame_skip ? 1 : 0);
    fprintf(f, "ShowFps=%d\n", c.show_fps ? 1 : 0);
    fprintf(f, "Look=%s\n", c.remaster_engine ? "Remaster" : (c.plume_modern ? "Modern" : "Classic"));
    fprintf(f, "ModernRenderer=%d     ; the modern renderer (F9 or L1+R1+R3 switch it live); effects in percent:\n",
            c.modern_renderer ? 1 : 0);
    fprintf(f, "NativeRenderer=%d     ; cars, props and characters drawn by the native renderer (preview)\n",
            c.native_renderer ? 1 : 0);
    fprintf(f, "SplitScreenParity=%d  ; split-screen views get the single-view track passes, detail and water\n",
            c.split_screen_parity ? 1 : 0);
    fprintf(f, "ModernShadows=%d\nModernSoftShadows=%d\nModernReflections=%d\nModernAO=%d\nModernBloom=%d\n",
            c.modern_shadows, c.modern_soft_shadows ? 1 : 0, c.modern_reflections, c.modern_ao, c.modern_bloom);
    fprintf(f, "ModernVignette=%d\nModernExposure=%d\nModernHaze=%d\nModernGrade=%d\n", c.modern_vignette,
            c.modern_exposure, c.modern_haze, c.modern_grade);
    fprintf(f, "\n[Accessibility]\n");
    fprintf(f, "TextSize=%d          ; smallest menu text, percent of 26 px at 1080p (100..200)\n", c.text_size);
    fprintf(f, "HighContrast=%d\nLessMovement=%d\nFirstRunDone=%d\n", c.high_contrast ? 1 : 0, c.less_movement ? 1 : 0, c.first_run_done ? 1 : 0);
    fprintf(f, "MenuButtons=");
    for (int i = 0; i < MENU_ACTION_COUNT; ++i) fprintf(f, i ? ",%u" : "%u", (unsigned)c.menu_pad[i]);
    fprintf(f, "  ; pad button per menu action: accept, back, details, reset, tab left/right, section left/right\n");
    fprintf(f, "\n[Audio]\n");
    fprintf(f, "Enabled=%d\n", c.audio ? 1 : 0);
    fprintf(f, "Mono=%d\n", c.mono ? 1 : 0);
    fprintf(f, "Volume=%d\nMenuMusicVolume=%d\nMusicVolume=%d\n", c.volume, c.menu_music_volume, c.music_volume);
    fprintf(f, "EngineVolume=%d\nSfxVolume=%d\nAnnouncerVolume=%d\n", c.engine_volume, c.sfx_volume, c.announcer_volume);
    fprintf(f, "VoiceVolume=%d\nLowerGameDuringVoice=%d\n", c.voice_volume, c.lower_game_during_voice);
    fprintf(f, "\n[Input]\n; keyboard driving keys for each action, separated by commas\n");
    for (int i = 0; i < KEY_COUNT; i++) fprintf(f, "%s=%s\n", kPadKeyNames[i], c.keys[i].c_str());
    fprintf(f, "TurboKey=%s\n", c.turbo_keys.c_str());
#ifndef _WIN32
    fprintf(f, "KeyboardPort=%d\n", c.keyboard_port);
#endif
    for (int p = 0; p < 4; ++p) fprintf(f, "P%dVibration=%d\n", p + 1, c.vibration[p] ? 1 : 0);
    fprintf(f, "DrivingButtons=%u", (unsigned)c.drive_pad[0]);
    for (int i = 1; i < pad_mapping::DRIVE_COUNT; ++i) fprintf(f, ",%u", (unsigned)c.drive_pad[i]);
    fprintf(f, "\nLobbiesOpenOnly=%d\nLobbiesNoMods=%d\nLobbiesMode=%s\nLobbiesSort=%d\n", c.lobbies_open_only ? 1 : 0, c.lobbies_no_mods ? 1 : 0, c.lobbies_mode.c_str(), c.lobbies_sort);
    fprintf(f, "\nButtonPictures=%s\nSpeedInKPH=%d\nComputerDrivers=%d\nQuickEvents=%d\nOwnEveTrack=%s\nOwnEve=%s\n", c.button_pictures.c_str(), c.kph ? 1 : 0, c.ai_difficulty, c.quick_events, c.own_eve_track.c_str(), c.own_eve.c_str());
    for (int p = 0; p < 2; p++) {
        fprintf(f, "P%dDeadzone=%d        ; left stick inner dead zone, percent (input mapping only)\n", p + 1, c.stick_deadzone[p]);
        fprintf(f, "P%dOuterDeadzone=%d  ; stick travel that already counts as full lock, percent\n", p + 1, c.stick_outer[p]);
        fprintf(f, "P%dSteeringCurve=%d  ; 100 = linear, higher = finer near the centre\n", p + 1, c.stick_curve[p]);
        fprintf(f, "P%dTriggerDeadzone=%d ; analog gas/brake trigger dead zone, percent\n", p + 1, c.trigger_deadzone[p]);
        fprintf(f, "P%dTriggerCurve=%d   ; 100 = linear trigger travel\n", p + 1, c.trigger_curve[p]);
    }
    fprintf(f, "InputDefaults=3\n");
#ifndef _WIN32
    fprintf(f, "KeyboardLayout=%s\n", c.keyboard_layout.c_str());
#endif
    fprintf(f, "\n[Gameplay]\n");
    fprintf(f, "CarDurability=%d      ; 1: each car's durability from its files (damage_scale) on top of its weight\n",
            c.car_durability ? 1 : 0);
    fprintf(f, "ManualRecovery=%d     ; 1: human countdown recovery disabled; SELECT retained\n", c.manual_recovery ? 1 : 0);
    fprintf(f, "ExpandDebris=%d       ; 1: detached wheels and panels never take a flying piece (offline; online keeps the PS2 pools)\n",
            c.expand_debris ? 1 : 0);
    fprintf(f, "\n[Cheats]\n");
    fprintf(f, "UnlockAll=%d          ; 1: unlock all career tracks, vehicles, dares, and feat prizes\n", c.unlock_all ? 1 : 0);
    fprintf(f, "CareerCheats=%d       ; 1: allow cheat feats to function in career mode\n", c.career_cheats ? 1 : 0);
    fprintf(f, "TurboBoost=%d         ; 1: enable turbo boost on L2\n", c.cheat_turbo ? 1 : 0);
    fprintf(f, "ChickenFight=%d       ; 1: enable explosive chicken shooting on L2\n", c.cheat_chickens ? 1 : 0);
    fprintf(f, "FeatPrizes=0x%x       ; feat prizes switched on (Dares and Feats page, Cheats page)\n", c.feat_prizes);
    fprintf(f, "Invincible=%d        ; 1: suppress damage/deformation for human players only; AI remain vulnerable\n", c.cheat_invincible ? 1 : 0);
    fprintf(f, "TurboScale=%.2f       ; multiplier for turbo thrust and top speed cap (default 1.0)\n", c.turbo_scale);
    fprintf(f, "ChickenForceScale=%.2f; multiplier for chicken explosion blast impulse (default 1.0)\n", c.chicken_force_scale);
    fprintf(f, "ChickenRadiusScale=%.2f; multiplier for chicken explosion blast radius (default 1.0)\n", c.chicken_radius_scale);
    fprintf(f, "ChickenReload=%.2f    ; seconds between chicken shots (default 3.0)\n", c.chicken_reload);
    fprintf(f, "BattleBots=%d         ; 1: fill Battle to four participants; restart event to apply\n", c.battle_bots ? 1 : 0);
    fprintf(f, "SinglePlayerBattle=%d ; 1: inject Battle Mode into single player action menus with AI\n", c.sp_battle_mode ? 1 : 0);
    fprintf(f, "OfflineGametype=%d    ; 0: Standard (Vanilla), 2..7: offline Mutator Gametype preset\n", c.offline_gametype);
    fprintf(f, "OfflineAIBots=%d      ; 0: Auto, 1..%u: explicit offline AI bot count (%u cars max)\n", c.offline_ai_bots,
            battle_layout::kMaxCars - 1, battle_layout::kMaxCars);
    fprintf(f, "CareerMoney=%d        ; 1: Career money never drops below $10,000 (winnings still add)\n", c.career_money ? 1 : 0);
    fprintf(f, "CareerRank=%d         ; 1: Career rank held at the top (shown 1st) without ending the Career\n", c.career_rank ? 1 : 0);
    fprintf(f, "OpenCareer=%d         ; 1: every Career shop, upgrade, time challenge, Troy's Place and Eve open from the start\n", c.career_open ? 1 : 0);
    fprintf(f, "AllCars=%d            ; 1: the Career dealer pages through every car, Phantom and the Cup car included\n", c.career_all_cars ? 1 : 0);
    fprintf(f, "FreeSwap=%d           ; 1: selling or trading a Career car refunds its full price\n", c.career_free_swap ? 1 : 0);
    fprintf(f, "KillableChallengers=%d; 1: Highway and Malt Shop challengers in Career free roam can be wrecked\n", c.career_killable ? 1 : 0);
    fprintf(f, "UniversalParts=%d     ; 1: allow any upgrade part to be installed on any chassis regardless of class\n", c.career_universal_parts ? 1 : 0);
    fprintf(f, "MultiStageUpgrades=%d ; 1: allow multi-stage tuning (stages 1-5, aero, brakes) with auto-swap refund\n", c.career_multistage_upgrades ? 1 : 0);
    fprintf(f, "GarageExpansion=%d    ; 1: expand career garage capacity from 4 to 16 slots with UI pagination\n", c.career_garage_expansion ? 1 : 0);
    fprintf(f, "\n[Mods]\n; MODS tab: <mod folder>=1 (on) or 0 (off), in load order; a mod not listed is on\n");
    for (const auto &m : c.mods) {
        // ids the ini syntax cannot carry are simply not remembered
        if (m.first.empty() || m.first.find_first_of("=;[\r\n") != std::string::npos) continue;
        fprintf(f, "%s=%d\n", m.first.c_str(), m.second ? 1 : 0);
    }
    fprintf(f, "\n[Career]\n; career cars shown as another car or paint job (career vehicle:vehicle, set by the save editor)\n");
    fprintf(f, "CarLooks=%s\n", c.car_looks.c_str());
    fprintf(f, "\n[Online]\nNickname=%s\n", c.nickname.c_str());
    for (int i = 0; i < 3; ++i) fprintf(f, "Player%dName=%s\n", i + 2, c.player_names[i].c_str());
    fprintf(f, "SnapshotBufferMs=%d\n", c.snapshot_buffer_ms);
    fprintf(f, "\n[System]\n");
    fprintf(f, "MemoryCard=%s\n", c.memcard_dir.c_str());
    fprintf(f, "DataPath=%s\n", c.data_dir.c_str());
    fprintf(f, "PauseInMenu=%d        ; the game stops while the in-game menu (F1) is open\n", c.pause_in_menu ? 1 : 0);
    fprintf(f, "FastBoot=%d           ; 1: skip intros, title screen, memcard & loading screen hold delays\n", c.fast_boot ? 1 : 0);
    fprintf(f, "SkipIntros=%d         ; 1: skip startup .PSS intro movies\n", c.skip_intros ? 1 : 0);
    fprintf(f, "SkipMemcard=%d        ; 1: skip PS2 memory card boot hold/prompt delays (save still loads)\n", c.skip_memcard ? 1 : 0);
    fprintf(f, "PlayStatistics=%d   ; 1: send play statistics, 2: do not, 0: ask once\n", c.play_stats);
    fprintf(f, "SendCrashReports=%d   ; 1: send crash files, without personal data, at the next start\n", c.send_crash_reports ? 1 : 0);
    fprintf(f, "VerboseLogging=%d     ; 1: emit detailed runtime diagnostics to the session log\n", c.verbose_logging ? 1 : 0);
    const bool wrote_settings = !ferror(f);
    return fclose(f) == 0 && wrote_settings;
}
