#pragma once
#include "disc_import.h"
#include <string>
std::string mac_app_support();
// Set optional launcher defaults before reading persisted settings.
void mac_app_apply_bundle_defaults();
bool mac_app_prepare(std::string &data, const std::string &config, bool headless, const DiscId &id);
// As above, but with problem set no Cocoa dialog opens: the reason is returned for the in-game
// error screen (and its controller disc chooser).
bool mac_app_prepare(std::string &data, const std::string &config, bool headless, const DiscId &id, std::string *problem);
// Remembers a verified disc folder in place or installs an image into Application Support/disc.
std::string mac_app_install_disc(const std::string &source, const std::string &config, const DiscId &id);
// The first start: always copies, so a USB stick can go afterwards. Returns "" or a message for the player.
std::string mac_app_copy_disc(const std::string &source, const std::string &config, const DiscId &id, const DiscProgress &progress);
bool mac_app_settings();
// Integrated content (Phantom, Battle, NASCAR Cup + native) is activated automatically before
// streaming starts; there is no player-facing chooser. EOD_MOD_DIR is the developer override and
// EOD_NATIVE_ONLY=1 the native-only diagnostic. Returns "" when the root is complete and intact.
std::string mac_app_validate_integrated(const std::string &root);
bool mac_app_activate_integrated(std::string *why = nullptr);
bool mac_app_select_mods(bool headless);  // false: error shown, do not start the game
bool mac_app_select_mods(bool headless, std::string *problem);  // problem: in-game error instead of an alert
// Cmd+Q held while this app is frontmost, read from the window server's key state (any thread). The stall
// watchdog (runtime/platform/sdl3/platform_sdl3.cpp) uses it when the main thread has stopped pumping events.
bool mac_app_quit_keys_held();
// Main thread, between frames: remembers where the game window's close button is on screen.
void mac_app_note_close_button();
// Any thread: the left mouse button is down on that close button and the game window is the top window there.
bool mac_app_close_button_held();
