// platform.h - host OS abstraction (Win32 for the real target, POSIX for
// development/testing).
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

struct DisplayMode {
    int width = 0;
    int height = 0;
    int refresh_hz = 0;
    bool operator==(const DisplayMode &o) const { return width == o.width && height == o.height; }
};

struct PlatformConfig {
    int width = 1280, height = 960;  // window client size
    bool fullscreen = false;         // borderless window over the whole monitor
    int aspect = 0;                  // displayed image: see display_rect.h for fixed and drawable ratios
    bool smooth = true;              // bilinear scaling of the image
    bool headless = false;     // no window (tests)
    bool vsync_throttle = true;
    const char *title = "Eve of Destruction";
};

// Set display-only state without creating windows, audio or input devices (replays).
// (Non-Windows backends; on Windows these optional hooks are no-ops, see the end.)
#ifndef _WIN32
void platform_configure_display(const PlatformConfig &cfg);
#endif
bool platform_init(const PlatformConfig &cfg);
void platform_shutdown();
void platform_fatal_message(const char *msg);

// Pumps OS events. Returns false when the user closed the window.
bool platform_pump();

// Ordered per-frame display aspect code (see display_rect.h).
void platform_set_aspect(int aspect);
// Where the image goes in a client area of cw x ch (aspect ratio setting).
void platform_display_rect(int cw, int ch, int *x, int *y, int *w, int *h);
// The native window (HWND on Windows; null when headless).
void *platform_native_window();
#ifdef _WIN32
// The module instance (HINSTANCE) and the window's client size in pixels (Vulkan surface).
void *platform_native_instance();
void platform_window_pixels(int *w, int *h);
#endif
// Borderless fullscreen (window thread).
void platform_set_fullscreen(bool on);
bool platform_fullscreen();
// Native OS display resolution enumeration, auto-detection, and live resize (zero restart).
std::vector<DisplayMode> platform_list_resolutions();
DisplayMode platform_native_resolution();
bool platform_set_resolution(int width, int height);
void platform_set_vsync(bool on);
int platform_display_refresh_hz();  // the game window's monitor refresh rate; 0 = unknown
// Short status text shown after the window title (speed statistics).
void platform_set_status(const char *text);
// High-visibility in-game HUD notification banner and mod guide overlay.
void platform_show_hud_banner(const char *text, int duration_ms = 2500);
void platform_set_mod_overlay(bool visible);
void platform_haptic_pulse(int port, int duration_ms = 150, uint8_t small_motor = 1, uint8_t large_motor = 150);
void platform_audio_feedback(bool enabled);
uint16_t game_patches_suppressed_buttons();
// Displays a 32-bit (0xAABBGGRR little endian, i.e. bytes R,G,B,A) image.
void platform_present(const uint32_t *pixels, int width, int height, int stride);

uint64_t platform_time_us();
// Logical CPUs this process may run on (its affinity), at least 1.
int platform_cpu_count();
// Physical cores among them (fewer than platform_cpu_count() with hyper-threading).
int platform_core_count();
void platform_copy_text(const char *text);  // SDL builds: to the computer's clipboard
void platform_sleep_us(uint32_t us);
// Sleeps up to `us` without spinning; platform_wake_sleeper() (any thread) ends it early.
void platform_sleep_us_wakeable(uint32_t us);
void platform_wake_sleeper();
// Asks the OS to run the calling thread on a fast core (macOS: user-interactive
// QoS, so the EE, GS and raster threads are not parked on efficiency cores).
#ifndef _WIN32
void platform_thread_fast();
#endif

// ------------------------------------------------------------------ input
// DualShock 2 button bits as reported by padman (active high here; the pad
// HLE inverts them).
enum PadButton : uint16_t {
    PAD_SELECT = 0x0001,
    PAD_L3 = 0x0002,
    PAD_R3 = 0x0004,
    PAD_START = 0x0008,
    PAD_UP = 0x0010,
    PAD_RIGHT = 0x0020,
    PAD_DOWN = 0x0040,
    PAD_LEFT = 0x0080,
    PAD_L2 = 0x0100,
    PAD_R2 = 0x0200,
    PAD_L1 = 0x0400,
    PAD_R1 = 0x0800,
    PAD_TRIANGLE = 0x1000,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    PAD_SQUARE = 0x8000,
};

struct HostPadState {
    bool connected = false;
    bool turbo = false;             // dedicated Turbo action (independent of PS2 pad bits / Shoot Chicken)
    uint16_t buttons = 0;           // PadButton bits, 1 = pressed
    uint8_t lx = 128, ly = 128, rx = 128, ry = 128;
    uint8_t pressure[12] = {};      // right,left,up,down,tri,circle,cross,square,L1,R1,L2,R2
};

void platform_get_pad(int port, HostPadState *out);
// The game controller alone (no keyboard), also while the in-game menu holds the game's input.
void platform_get_controller(int port, HostPadState *out);
void platform_set_vibration(int port, uint8_t small_motor, uint8_t large_motor);
// `eod --list-pads [--watch N]`: prints the controllers the host sees (no game
// data needed); with watch_seconds > 0 then shows each player's input live.
// Returns the process exit code. (Non-Windows backends only.)
#ifndef _WIN32
int platform_list_pads(int watch_seconds);
#endif

// ------------------------------------------------------------------ audio
// 48 kHz signed 16-bit stereo interleaved.
bool platform_audio_open(int sample_rate);
void platform_audio_submit(const int16_t *samples, int frames);
int platform_audio_queued_frames();
// 48 kHz signed 16-bit mono microphone capture for online voice chat.
bool platform_mic_open(int sample_rate);
void platform_mic_close();
int platform_mic_read(int16_t *samples, int max_samples);

// ----------------------------------------------------------------- fibers
struct HostFiber;
HostFiber *fiber_init_main();  // converts the calling thread
HostFiber *fiber_create(size_t stack_size, void (*fn)(void *), void *arg);
void fiber_switch(HostFiber *to);
HostFiber *fiber_current();
void fiber_delete(HostFiber *f);

// ---------------------------------------------------------- timer thread
// Calls cb() from a background thread roughly every period_us.
void platform_start_ticker(void (*cb)(), unsigned period_us);
// Stops and joins the ticker before shutdown (non-Windows backends).
#ifndef _WIN32
void platform_stop_ticker();
#endif

// --------------------------------------------------------------- files
// Case-insensitive lookup of a relative path under a root directory.
// Returns true and fills out (absolute host path) when found.
bool platform_find_file(const char *root, const char *rel, char *out, size_t out_size);
bool platform_mkdir(const char *path);

struct DirEntryInfo {
    char name[260];
    bool is_dir;
    uint64_t size;
};
// Lists a directory (without "." and ".."). Returns false if it can't be read.
bool platform_list_dir(const char *path, std::vector<DirEntryInfo> &out);

#ifdef _WIN32
// Hooks only the non-Windows (SDL3 / POSIX) backends implement; the Win32
// backend keeps upstream's behaviour.
inline void platform_configure_display(const PlatformConfig &) {}
inline void platform_thread_fast() {}
inline void platform_stop_ticker() {}
#endif
