// overlay.h - the in-game front end (recomp settings, mods, online setup) and the
// frame-rate counter, drawn with Dear ImGui draw lists over the game.
//
// The menu runs on the EE thread (which also pumps the window's events and owns
// the settings): each vblank it builds the menu and publishes the draw lists,
// which the GS thread draws over the composed image when it presents (Direct3D
// 11 on Windows, Vulkan on macOS). The menu itself (overlay_core.cpp,
// frontend.cpp and its pages) is shared by both; only the event plumbing is
// per platform (overlay.cpp: Win32 messages; platform_sdl3.cpp: SDL events).
//
// Open/close: Start+Select on any controller, F1 (or Cmd+,) on the keyboard. Esc stays the
// game's pause/back key. While it is open, and after it closes until every key and button
// is released, the game gets neutral input.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct OverlayVertex {  // as ImDrawVert
    float x, y, u, v;
    uint32_t rgba;
};

struct OverlayCmd {
    float clip[4];  // x0, y0, x1, y1 in overlay pixels
    uint32_t first_index, index_count, base_vertex;
    uint32_t texture;  // overlay texture id (1 = font atlas; see overlay_texture)
};

// Reserved texture ID sampled by frosted-glass Paint Shop panels; resolved by
// the Vulkan/D3D11 overlay pass to a 1/4-res blurred copy of the composed scene.
inline constexpr uint32_t kOverlayBackdropBlurTex = 0xFFFFFFFEu;
// Reserved texture ID of the menu's live 3D car (runtime/render/menu_model.h), drawn by the overlay pass at the size asked for.
inline constexpr uint32_t kOverlayModelTex = 0xFFFFFFFDu;

// One frame of the overlay (overlay pixels of a w x h area, scaled to the target).
struct OverlayDraw {
    int w = 0, h = 0;
    std::vector<OverlayVertex> verts;
    std::vector<uint16_t> indices;
    std::vector<OverlayCmd> cmds;
};

// An RGBA texture the overlay draws with (font atlas, decoded game UI art).
struct OverlayTexture {
    int w = 0, h = 0;
    const uint32_t *rgba = nullptr;
    uint32_t generation = 0;  // changes when the pixels do
};

// The renderer can draw the overlay (set by the hardware renderer at start).
void overlay_enable();
// Builds the menu / counter for this vblank (EE thread).
void overlay_frame();
// The menu is open: the game gets no keyboard or controller input.
bool overlay_menu_open();
// A chat message is being typed over an online race: letters go there, the keyboard does not drive, controllers do.
bool overlay_writing();
// The game's input is neutral: the menu is open, or the buttons that closed it are still held.
bool overlay_captures_input();
// The game is held while the menu is open (Settings > Pause game in this menu).
bool overlay_paused();
void overlay_ask_pause();  // the game wants to pause (a controller went away): Pause opens on the next frame
void overlay_toggle();
// Opens the menu on the ONLINE tab (the lobby comes back after an online event).
void overlay_show_online();
namespace game_frontend { struct Command; }
void overlay_resume_join(const game_frontend::Command &command);

// GS thread: the latest published overlay (false: nothing to draw).
bool overlay_latest(OverlayDraw &out);
// Something new to draw since the last call (present even when the game's image is unchanged).
bool overlay_changed();
// Texture by id (GS thread); false when unknown.
bool overlay_texture(uint32_t id, OverlayTexture &out);
// Adds an RGBA texture (id 0) or replaces one; returns its id. UI thread.
uint32_t overlay_set_texture(uint32_t id, int w, int h, std::vector<uint32_t> rgba);
// The font atlas (RGBA), and a number that changes when it does (texture id 1).
const uint32_t *overlay_font(int &w, int &h, uint32_t &generation);
// Thread-safe semantic UI snapshot of interactive buttons/tabs/pills/controls on screen.
struct OverlayUiWidget {
    std::string id;
    std::string label;
    std::string role;
    float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
    bool enabled = true;
    bool selected = false;
};
bool overlay_ui_tree(std::string &out_screen, std::vector<OverlayUiWidget> &out_widgets);

// The overlay is drawn into screenshots too (EOD_SCREENSHOT_OVERLAY=0 turns it off).
bool overlay_in_screenshots();

#ifdef _WIN32
// Window messages (EE thread): true when the overlay used the message (overlay.cpp).
bool overlay_wndproc(void *hwnd, unsigned msg, uintptr_t wp, intptr_t lp);
#endif

// ---- input from the platform layer (EE thread) -------------------------------------
// Windows virtual-key codes (what eod.ini key names use); true = consumed by the menu.
bool overlay_key(int vk, bool down);
void overlay_focus_lost();
void overlay_char(unsigned c);
// Clipboard (Cmd/Ctrl+V into a text field, Cmd/Ctrl+C on the ONLINE tab copies the hosted Garage Code).
void overlay_paste(const char *utf8);
std::string overlay_copy_text();
void overlay_mouse_move(float x, float y);
bool overlay_mouse_looks();                     // the mouse turns a camera: hide and hold it, and send how far it moved
void overlay_mouse_look(float dx, float dy);
void overlay_mouse_button(bool down);
void overlay_mouse_button_ex(int button, bool down);  // 0=LMB, 1=RMB, 2=MMB
void overlay_mouse_wheel(float dy);
// UI menu sounds mixed into the game's 48 kHz stereo output (SPU thread / hold loop).
void overlay_mix_audio(int16_t *stereo, int frames);

// ---- in-game errors and first-run disc setup ----------------------------------------
// Shows the error screen (replaces the tabs) and opens the menu. offer_disc adds the
// controller disc browser; the handler installs the chosen image/folder and returns ""
// or a message for the player.
using OverlayDiscHandler = std::string (*)(const std::string &path);
void overlay_show_error(const std::string &title, const std::string &message, bool offer_disc,
                        OverlayDiscHandler handler = nullptr);
// The error screen's result: 0 still open, 1 retry (or a disc was installed), 2 quit.
int overlay_error_result();
// A game panic (EE thread): shows the error screen with one choice, Start the game again, and
// keeps the window and the menu alive. Returns true when the player chose it (the caller then
// starts the game again). Returns false if the renderer is unavailable. Closing the window exits the process.
bool overlay_fatal_screen(const std::string &title, const std::string &message);

// ---- platform hooks the shared menu calls (per platform) -----------------------------
struct HostPadState;
// The controller states for the menu (keyboard excluded), before the menu's input gate.
void overlay_platform_pad(int port, HostPadState *out);
// Any keyboard key still physically held (the release wait after the menu closes).
bool overlay_platform_keys_held();
// Short device name on a player port ("" = none), and whether it has Xbox-style glyphs.
std::string overlay_platform_device(int port, bool *xbox);
// Settings changed: audio gain, key map, controller/keyboard layout, stick shaping.
void overlay_platform_apply();
// Exchange the controllers (and their remembered identities) on player ports a and b.
void overlay_platform_swap_ports(int a, int b);
// Unlock/show the OS mouse cursor while Visual Inspector mode is active, and restore on exit.
void overlay_platform_set_cursor_unlocked(bool unlocked);
// Native "open file" dialog for mod files (.eodmod / .eodshare). pick_file starts it (non-blocking; false when the
// platform has none); picked_file returns true once with the chosen path ("" = cancelled).
bool overlay_platform_can_pick_file();
enum class OverlayFilePickKind { Mod, Artwork, Editor, Vinyls };
bool overlay_platform_pick_file(OverlayFilePickKind kind = OverlayFilePickKind::Mod);
bool overlay_platform_picked_file(std::string &path);
// Shows a folder in the computer's own file browser (false: there is no such folder).
bool overlay_platform_open_folder(const std::string &dir);
// Window client size in pixels (false: no window; the overlay then uses the screenshot size
// EOD_SCREENSHOT_WIDTH/HEIGHT, else 1280x720).
bool overlay_platform_display(int *w, int *h);
// Where mods live ("<app support>/mods" on macOS, "<game>/mods" on Windows).
std::string overlay_platform_mods_root();
// Hands the enabled Music mods to the custom music player (startup and after every mod change).
void overlay_sync_music_packs();
