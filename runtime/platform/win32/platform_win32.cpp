// platform_win32.cpp - Windows backend (Windows 7 and later).
//
// Uses only components that ship with Windows 7: GDI for presentation,
// waveOut for audio, XInput (loaded dynamically, optional) and the
// keyboard for input, fibers for EE threads.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "../../core/host_file.h"
#include <atomic>
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include "../../../src/netplay_hooks.h"
#include "../../../src/join_link.h"
#include "../../core/config.h"
#include "../../app/windows_settings.h"
#include "../../core/memory.h"
#include "../../ui/overlay.h"
#include "../platform.h"
#include "../presentation.h"
#include "../keyboard_input.h"
#include "../pad_script.h"
#include "../trigger_driving_map.h"
#include "../../gs/modern_scene.h"
#include "../../render/visual_inspector.h"
#ifdef EOD_WIN_SDL_PADS
#include "../sdl3/sdl_input.h"
#include "../../ui/frontend.h"
#include <mutex>
#endif

void build_key_map();

namespace {

PlatformConfig g_cfg;
HWND g_hwnd;
bool g_quit;
bool g_fullscreen;
bool g_winsock_ready;
WINDOWPLACEMENT g_prev_placement = {sizeof(WINDOWPLACEMENT)};
std::vector<uint32_t> g_bgra;
int g_fw = 640, g_fh = 448;
LARGE_INTEGER g_qpf;
bool g_keys[256];

// ------------------------------------------------------------- XInput
struct XINPUT_GAMEPAD_ {
    WORD wButtons;
    BYTE bLeftTrigger, bRightTrigger;
    SHORT sThumbLX, sThumbLY, sThumbRX, sThumbRY;
};
struct XINPUT_STATE_ {
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD_ Gamepad;
};
struct XINPUT_VIBRATION_ {
    WORD wLeftMotorSpeed, wRightMotorSpeed;
};
typedef DWORD(WINAPI *XInputGetState_t)(DWORD, XINPUT_STATE_ *);
typedef DWORD(WINAPI *XInputSetState_t)(DWORD, XINPUT_VIBRATION_ *);
XInputGetState_t pXInputGetState;
XInputSetState_t pXInputSetState;

void load_xinput() {
    const char *dlls[] = {"xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll"};
    for (const char *d : dlls) {
        HMODULE m = LoadLibraryA(d);
        if (!m) continue;
        pXInputGetState = (XInputGetState_t)GetProcAddress(m, "XInputGetState");
        pXInputSetState = (XInputSetState_t)GetProcAddress(m, "XInputSetState");
        if (pXInputGetState) return;
    }
}

void set_window_rect(HWND window, const RECT &bounds) {
    SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.right - bounds.left, bounds.bottom - bounds.top,
                 SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER);
}

void toggle_fullscreen() {
    DWORD style = GetWindowLong(g_hwnd, GWL_STYLE);
    if (!g_fullscreen) {
        MONITORINFO mi = {sizeof mi};
        if (GetWindowPlacement(g_hwnd, &g_prev_placement) &&
            GetMonitorInfo(MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTOPRIMARY), &mi)) {
            g_fullscreen = true;
            SetWindowLong(g_hwnd, GWL_STYLE, style & ~WS_OVERLAPPEDWINDOW);
            SetWindowPos(g_hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                         mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        }
    } else {
        g_fullscreen = false;
        SetWindowLong(g_hwnd, GWL_STYLE, style | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(g_hwnd, &g_prev_placement);
        SetWindowPos(g_hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
}

void paint(HDC dc) {
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int cw = rc.right - rc.left, ch = rc.bottom - rc.top;
    if (g_bgra.empty() || cw <= 0 || ch <= 0) return;
    int vx, vy, vw, vh;
    platform_display_rect(cw, ch, &vx, &vy, &vw, &vh);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = g_fw;
    bmi.bmiHeader.biHeight = -g_fh;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc, vx, vy, vw, vh, 0, 0, g_fw, g_fh, g_bgra.data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
    // black bars
    HBRUSH black = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RECT r;
    if (vx > 0) {
        SetRect(&r, 0, 0, vx, ch);
        FillRect(dc, &r, black);
        SetRect(&r, vx + vw, 0, cw, ch);
        FillRect(dc, &r, black);
    }
    if (vy > 0) {
        SetRect(&r, 0, 0, cw, vy);
        FillRect(dc, &r, black);
        SetRect(&r, 0, vy + vh, cw, ch);
        FillRect(dc, &r, black);
    }
}

std::vector<DisplayMode> g_mode_cache;  // platform_list_resolutions
bool g_mode_cache_valid = false;
std::atomic<int> g_refresh_hz{-1};  // -1 = not read since the last WM_DISPLAYCHANGE

bool g_focus_lost = false;  // platform_pump stops the controllers' motors: a message can arrive while their lock is held

LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (overlay_wndproc(h, msg, wp, lp)) return 0;  // the in-game menu
    switch (msg) {
    case WM_COPYDATA: {   // an invite link, from the copy of the game that Windows started for it
        const auto *data = reinterpret_cast<const COPYDATASTRUCT *>(lp);
        return data && data->dwData == 0x454F444A && data->lpData && data->cbData <= 64 && join_link::receive(std::string(static_cast<const char *>(data->lpData), data->cbData));
    }
    case WM_CLOSE:
        g_quit = true;
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        paint(dc);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_DPICHANGED: {
        const RECT &suggested = *reinterpret_cast<const RECT *>(lp);
        MONITORINFO monitor{sizeof(MONITORINFO)};
        if (g_fullscreen && GetMonitorInfo(MonitorFromRect(&suggested, MONITOR_DEFAULTTONEAREST), &monitor))
            set_window_rect(h, monitor.rcMonitor);
        else
            set_window_rect(h, suggested);
        return 0;
    }
    case WM_DISPLAYCHANGE:
        g_mode_cache_valid = false;
        g_refresh_hz.store(-1, std::memory_order_relaxed);
        if (g_fullscreen) {
            MONITORINFO monitor{sizeof(MONITORINFO)};
            if (GetMonitorInfo(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &monitor))
                set_window_rect(h, monitor.rcMonitor);
        }
        break;
    case WM_SIZE:
        presentation::set_drawable_size(LOWORD(lp), HIWORD(lp));
        break;
    case WM_ERASEBKGND:
        return 1;
    case WM_SYSKEYDOWN:
        if (wp == VK_RETURN && (lp & (1 << 29))) {  // Alt+Enter
            toggle_fullscreen();
            return 0;
        }
        // Let Windows handle Alt+Tab, Alt+F4, Alt+Space, and Alt menu activation cleanly.
        break;
    case WM_SYSKEYUP:
        g_keys[wp & 255] = false;
        break;
    case WM_SYSCOMMAND:
        // Alt or F10 alone would open the window menu, whose own loop stops the game until the next key. Alt+Space still opens it.
        if ((wp & 0xFFF0) == SC_KEYMENU && lp != ' ') return 0;
        break;
    case WM_KEYDOWN:
        if ((wp == VK_ESCAPE || wp == VK_F5) && getenv("EOD_EDITOR_MAP_TEST")) {
            g_quit = true;
            return 0;
        }
        if (wp == VK_F11) toggle_fullscreen();
        if (wp == VK_F9 && !(lp & (1 << 30)) && GetFocus() == h) visual_inspector::toggle();
        g_keys[wp & 255] = true;
        return 0;
    case WM_KEYUP:
        g_keys[wp & 255] = false;
        return 0;
    case WM_MOUSEACTIVATE:
        if (GetFocus() != h) SetFocus(h);
        return MA_ACTIVATE;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
        if (GetFocus() != h) SetFocus(h);
        break;
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE) {
            memset(g_keys, 0, sizeof g_keys);
            ReleaseCapture();
            ClipCursor(nullptr);
            overlay_focus_lost();
            g_focus_lost = true;
        }
        break;
    case WM_KILLFOCUS:
        memset(g_keys, 0, sizeof g_keys);
        ReleaseCapture();
        ClipCursor(nullptr);
        overlay_focus_lost();
        g_focus_lost = true;
        return 0;
    }
    return DefWindowProcA(h, msg, wp, lp);
}

// ------------------------------------------------------------- audio
HWAVEOUT g_wave;
constexpr int kAudioBuffers = 8;
constexpr int kAudioChunk = 1024;  // frames per buffer
WAVEHDR g_hdr[kAudioBuffers];
std::vector<int16_t> g_abuf[kAudioBuffers];
std::vector<int16_t> g_pending;
CRITICAL_SECTION g_audio_cs;

void audio_pump() {
    if (!g_wave) return;
    for (int i = 0; i < kAudioBuffers; i++) {
        WAVEHDR &h = g_hdr[i];
        if ((h.dwFlags & WHDR_PREPARED) && !(h.dwFlags & WHDR_DONE)) continue;
        if (g_pending.size() < (size_t)kAudioChunk * 2) return;
        if (h.dwFlags & WHDR_PREPARED) waveOutUnprepareHeader(g_wave, &h, sizeof h);
        memcpy(g_abuf[i].data(), g_pending.data(), kAudioChunk * 4);
        g_pending.erase(g_pending.begin(), g_pending.begin() + kAudioChunk * 2);
        memset(&h, 0, sizeof h);
        h.lpData = reinterpret_cast<LPSTR>(g_abuf[i].data());
        h.dwBufferLength = kAudioChunk * 4;
        waveOutPrepareHeader(g_wave, &h, sizeof h);
        waveOutWrite(g_wave, &h, sizeof h);
    }
}

// ------------------------------------------------------------- ticker
void (*g_tick_cb)();
DWORD WINAPI ticker_thread(LPVOID p) {
    unsigned period = (unsigned)(uintptr_t)p;
    DWORD ms = period / 1000;
    if (ms == 0) ms = 1;
    for (;;) {
        Sleep(ms);
        g_tick_cb();
    }
}

}  // namespace

// ================================================================= API
bool platform_init(const PlatformConfig &cfg) {
    WSADATA winsock{};
    g_winsock_ready = WSAStartup(MAKEWORD(2, 2), &winsock) == 0;
    g_cfg = cfg;
    presentation::set_drawable_size(cfg.width, cfg.height);
    QueryPerformanceFrequency(&g_qpf);
    timeBeginPeriod(1);
    load_xinput();
    if (cfg.headless) return true;
    WNDCLASSA wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wndproc;
    wc.hInstance = GetModuleHandleA(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconA(wc.hInstance, MAKEINTRESOURCEA(1));  // tools/windows_icon.ico
    wc.lpszClassName = "EodWindow";
    RegisterClassA(&wc);
    build_key_map();
    RECT r = {0, 0, cfg.width > 0 ? cfg.width : 1280, cfg.height > 0 ? cfg.height : 960};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    g_hwnd = CreateWindowA("EodWindow", cfg.title, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           r.right - r.left, r.bottom - r.top, nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_hwnd) return false;
    ShowWindow(g_hwnd, SW_SHOW);
    if (cfg.fullscreen) toggle_fullscreen();
    UpdateWindow(g_hwnd);
    return true;
}

void platform_shutdown() {
    if (g_wave) {
        waveOutReset(g_wave);
        waveOutClose(g_wave);
        g_wave = nullptr;
    }
    platform_mic_close();
    if (g_winsock_ready) { WSACleanup(); g_winsock_ready = false; }
    timeEndPeriod(1);
}

void platform_fatal_message(const char *msg) {
    std::string detail = msg;
    const auto support = windows_support_folder();
    std::error_code ec;
    if (!support.empty()) {
        std::filesystem::create_directories(support, ec);
        if (FILE *file = _wfopen((support / L"crash.log").c_str(), L"a")) {
            SYSTEMTIME now;
            GetLocalTime(&now);
            const bool wrote = std::fprintf(file, "[%04u-%02u-%02u %02u:%02u:%02u] %s\n",
                unsigned(now.wYear), unsigned(now.wMonth), unsigned(now.wDay),
                unsigned(now.wHour), unsigned(now.wMinute), unsigned(now.wSecond), msg) >= 0;
            if (std::fclose(file) == 0 && wrote)
                detail += "\n\nSaved to crash.log in the game settings folder.";
        }
    }
    const char *h = getenv("EOD_HEADLESS");
    const char *nd = getenv("EOD_NO_FATAL_DIALOG");  // automated live runs
    if (g_cfg.headless || (h && h[0] == '1') || (nd && nd[0] == '1')) return;
    MessageBoxA(g_hwnd, detail.c_str(), "Eve of Destruction - fatal error", MB_OK | MB_ICONERROR);
}

bool platform_pump() {
    MSG m;
    while (PeekMessageA(&m, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    if (std::exchange(g_focus_lost, false)) for (int p = 0; p < 4; ++p) platform_set_vibration(p, 0, 0);
    if (g_wave) {
        EnterCriticalSection(&g_audio_cs);
        audio_pump();
        LeaveCriticalSection(&g_audio_cs);
    }
    return !g_quit;
}

void platform_present(const uint32_t *pixels, int width, int height, int stride) {
    if (!g_hwnd) return;
    g_fw = width;
    g_fh = height;
    g_bgra.resize((size_t)width * height);
    for (int y = 0; y < height; y++) {
        const uint32_t *s = pixels + (size_t)y * stride;
        uint32_t *d = &g_bgra[(size_t)y * width];
        for (int x = 0; x < width; x++) {
            uint32_t p = s[x];
            d[x] = ((p & 0xFF) << 16) | (p & 0xFF00) | ((p >> 16) & 0xFF);
        }
    }
    HDC dc = GetDC(g_hwnd);
    paint(dc);
    ReleaseDC(g_hwnd, dc);
}

uint64_t platform_time_us() {
    LARGE_INTEGER c;
    if (!g_qpf.QuadPart) QueryPerformanceFrequency(&g_qpf);  // (replays run without platform_init)
    QueryPerformanceCounter(&c);
    return (uint64_t)(c.QuadPart / (double)g_qpf.QuadPart * 1000000.0);
}

int platform_cpu_count() {
    DWORD_PTR proc = 0, sys = 0;
    int n = 0;
    if (GetProcessAffinityMask(GetCurrentProcess(), &proc, &sys))
        for (; proc; proc &= proc - 1) n++;
    if (n <= 0) {
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        n = (int)si.dwNumberOfProcessors;
    }
    return n > 0 ? n : 1;
}

int platform_core_count() {
    // cores with at least one of our processors (GetLogicalProcessorInformation: XP SP3 and later)
    DWORD_PTR proc = 0, sys = 0;
    if (!GetProcessAffinityMask(GetCurrentProcess(), &proc, &sys)) proc = ~(DWORD_PTR)0;
    DWORD len = 0;
    GetLogicalProcessorInformation(nullptr, &len);
    std::vector<SYSTEM_LOGICAL_PROCESSOR_INFORMATION> info(len / sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION) + 1);
    int n = 0;
    if (len && GetLogicalProcessorInformation(info.data(), &len)) {
        for (DWORD i = 0; i < len / sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION); i++)
            if (info[i].Relationship == RelationProcessorCore && (info[i].ProcessorMask & proc)) n++;
    }
    int cpus = platform_cpu_count();
    return n > 0 && n <= cpus ? n : cpus;
}

void platform_sleep_us(uint32_t us) {
    if (us >= 1000)
        Sleep(us / 1000);
    else
        Sleep(0);
}

// The EE idle wait (runtime/kernel/kernel.cpp ee_idle_poll) used Sleep(0) for sub-millisecond waits:
// a spinning core. A high-resolution waitable timer sleeps precisely; interrupts raised by other
// threads (GS, DMA, IPU, ticker) set the wake event.
static HANDLE g_wake_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
static std::atomic<bool> g_sleeper{false};
void platform_sleep_us_wakeable(uint32_t us) {
    static thread_local HANDLE timer = CreateWaitableTimerExW(
        nullptr, nullptr, 0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */, TIMER_ALL_ACCESS);
    if (!timer || !g_wake_event || us < 50) return platform_sleep_us(us);
    LARGE_INTEGER due;
    due.QuadPart = -(LONGLONG)us * 10;
    if (!SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) return platform_sleep_us(us);
    g_sleeper.store(true, std::memory_order_seq_cst);
    HANDLE handles[2] = {timer, g_wake_event};
    WaitForMultipleObjects(2, handles, FALSE, (us + 999) / 1000 + 2);
    g_sleeper.store(false, std::memory_order_relaxed);
    CancelWaitableTimer(timer);
}
void platform_wake_sleeper() {
    if (g_sleeper.load(std::memory_order_seq_cst) && g_wake_event) SetEvent(g_wake_event);
}

// ------------------------------------------------------------------ input
static bool window_has_input_focus() {
    if (!g_hwnd) return false;
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    if (fg == g_hwnd || IsChild(fg, g_hwnd)) return true;
    HWND root = GetAncestor(g_hwnd, GA_ROOT);
    return root && fg == root;
}

static inline bool key(int vk) {
    if (g_keys[vk & 255]) return true;
    if (window_has_input_focus()) return (GetAsyncKeyState(vk & 255) & 0x8000) != 0;
    return false;
}

namespace {
std::vector<keyboard_input::Binding> g_key_map;
keyboard_input::Mapper g_keyboard;
const uint16_t kPadBits[KEY_COUNT] = {PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_CROSS, PAD_CIRCLE, PAD_SQUARE,
                                      PAD_TRIANGLE, PAD_L1, PAD_R1, PAD_L2, PAD_R2, PAD_L3, PAD_R3, PAD_START,
                                      PAD_SELECT};

keyboard_input::Context win32_keyboard_context() {
    auto word = [](uint32_t address) {
        uint32_t v = 0;
        if (g_ram) memcpy(&v, g_ram + address, sizeof v);
        return v;
    };
    const uint32_t title = word(0x003D7BB8), alternate = word(0x003D7BBC);
    const uint32_t race = word(0x00437BB8);
    uint32_t modal = word(0x004A1AD4) | (word(0x003CDA24) == 1);  // the second: "Race to the track against ...?" on the highway
    if (word(0x003C4C04) == 0x130) modal |= word(0x00437BF8) | word(0x003CDAC4);  // Career: the result panel after every event
    return keyboard_input::context(title, alternate, race, modal);
}

bool eod_is_paintkit_painting_active() {
    return keyboard_input::is_paintkit_painting_active(g_ram, EE_RAM_SIZE);
}
}  // namespace

// keyboard bindings from eod.ini ([Input], comma separated key names)
void build_key_map() {
    g_key_map.clear();
    g_keyboard = {};
    const auto append_list = [](const std::string &list, uint16_t button, bool turbo) {
        size_t p = 0;
        while (p <= list.size()) {
            size_t c = list.find(',', p);
            if (c == std::string::npos) c = list.size();
            int vk = key_code(list.substr(p, c - p));
            if (vk > 0 && vk < 256) g_key_map.push_back({vk, button, turbo});
            p = c + 1;
        }
    };
    static constexpr int kDrivingSlots[] = {
        KEY_CROSS, KEY_SQUARE, KEY_CIRCLE, KEY_LEFT, KEY_RIGHT,
        KEY_R2, KEY_TRIANGLE, KEY_L1, KEY_L2, KEY_SELECT, KEY_START
    };
    for (int i : kDrivingSlots) append_list(g_config.keys[i], kPadBits[i], false);
    append_list(g_config.turbo_keys, 0, true);
}

void platform_get_pad(int port, HostPadState *out) {
    *out = HostPadState();
    if (port < 0 || port >= 4) {
        if (port >= 0 && pad_script_state(port, out) && overlay_captures_input()) {
            *out = HostPadState();
            out->connected = true;
        }
        return;
    }
    HostPadState c;
    platform_get_controller(port, &c);
    // Match SDL3 controller-first ownership: Keyboard is P1 when no XInput controller is on
    // port 0, and automatically moves to P2 when XInput 0 is connected (enabling 1-pad + keyboard
    // 2-player split-screen without hitting the PS2 "2 controllers required" modal).
    HostPadState c0;
    if (port == 1) platform_get_controller(0, &c0);
    const bool use_keyboard = keyboard_input::port_uses_keyboard(port, c.connected, c0.connected);
    if (use_keyboard) {
        const keyboard_input::Context ctx = win32_keyboard_context();
        // One snapshot (focus check + 255 GetAsyncKeyState) per 2 ms: the pad is read several
        // times per vblank and per-key focus checks cost ~6% of the EE thread (EOD_EE_PROFILE).
        static keyboard_input::Keys snap{};
        static bool focused = false;
        static uint64_t snap_at = 0;
        const uint64_t snap_now = platform_time_us();
        if (!snap_at || snap_now - snap_at >= 2000) {
            snap_at = snap_now;
            const bool has_focus = window_has_input_focus();
            bool any_held = false;
            for (int vk = 1; vk < 256; ++vk) {
                snap[vk] = g_keys[vk] || (has_focus && (GetAsyncKeyState(vk) & 0x8000) != 0);
                any_held |= g_keys[vk] != 0;
            }
            focused = (has_focus || any_held) && !overlay_writing();
        }
        const bool racing_layout = true;
        const bool paintkit_active = eod_is_paintkit_painting_active();
        *out = g_keyboard.read(snap, ctx, racing_layout, g_key_map, focused, paintkit_active);
    }
    if (c.connected) {
        out->connected = true;
        out->buttons |= c.buttons;
        out->turbo |= c.turbo;
        if (c.lx != 128) out->lx = c.lx;  // (the stick outside its dead zone)
        if (c.ly != 128) out->ly = c.ly;
        out->rx = c.rx;
        out->ry = c.ry;
        for (int i = 0; i < 12; ++i) {
            if (c.pressure[i] > out->pressure[i]) out->pressure[i] = c.pressure[i];
        }
    }
    // the in-game menu has the input
    if (overlay_captures_input()) {
        const bool was_connected = out->connected;
        *out = HostPadState();
        out->connected = was_connected;
    }
    // EOD_PAD_SCRIPT / EOD_PAD_SCRIPT1 (automated testing) replace the port's input, sticks and
    // pressures included (as on SDL3), so 2-player split screen can be driven by two scripts
    HostPadState scripted;
    if (pad_script_state(port, &scripted)) {
        *out = scripted;
        out->connected = true;
        return;
    }
    // pressure for digital buttons
    static const uint16_t order[12] = {PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN, PAD_TRIANGLE, PAD_CIRCLE,
                                       PAD_CROSS, PAD_SQUARE, PAD_L1, PAD_R1, PAD_L2, PAD_R2};
    for (int i = 0; i < 12; i++)
        if ((out->buttons & order[i]) && out->pressure[i] == 0) out->pressure[i] = 255;
}

#ifdef EOD_WIN_SDL_PADS
// SDL3 gamepads (CMake EOD_WIN_SDL_PADS): PlayStation, Switch and HID pads plus XInput ones, with
// hot-plug; ports fill P1, P2, ... (sdl_input.h). XInput below is the fallback when SDL fails to
// start or EOD_SDL_PADS=0. Pad reads come from the EE thread and the overlay: one lock.
namespace {
std::mutex g_sdl_pad_mutex;
bool sdl_pads_active() {
    static const bool on = [] {
        if (const char *e = getenv("EOD_SDL_PADS"); e && e[0] == '0') return false;
        sdl_input::set_hints();
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        sdl_input::set_keyboard_port(-1, false);  // the Win32 keyboard path owns the keyboard
        if (!SDL_Init(SDL_INIT_GAMEPAD)) {
            fprintf(stderr, "[pads] SDL3 gamepads unavailable (%s): XInput only\n", SDL_GetError());
            return false;
        }
        fprintf(stderr, "[pads] SDL3 %d.%d.%d gamepads (PlayStation, Switch, XInput, HID)\n",
                SDL_VERSIONNUM_MAJOR(SDL_GetVersion()), SDL_VERSIONNUM_MINOR(SDL_GetVersion()),
                SDL_VERSIONNUM_MICRO(SDL_GetVersion()));
        return true;
    }();
    return on;
}
void sdl_pads_pump() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_GAMEPAD_ADDED) sdl_input::on_added(e.gdevice.which);
        else if (e.type == SDL_EVENT_GAMEPAD_REMOVED) sdl_input::on_removed(e.gdevice.which);
    }
    sdl_input::assign_waiting();
    sdl_input::update_rumble();
}
bool sdl_read_controller(int port, HostPadState *out, bool menu_open) {
    if (!sdl_pads_active()) return false;
    std::lock_guard<std::mutex> lock(g_sdl_pad_mutex);
    sdl_pads_pump();
    *out = HostPadState();
    SDL_Gamepad *gp = port >= 0 && port < sdl_input::kPorts ? sdl_input::port_gamepad(port) : nullptr;
    if (!gp) return true;
    const bool focused = window_has_input_focus();
    if (menu_open) {
        sdl_input::read_menu_gamepad(gp, out, focused);
        return true;
    }
    sdl_input::read_gamepad(gp, out, focused, win32_keyboard_context() == keyboard_input::Context::Driving);
    const int p = port & 1;  // per-player stick shaping and trigger response (front end INPUTS tab)
    out->lx = frontend::shape_axis(out->lx, g_config.stick_deadzone[p], g_config.stick_outer[p], g_config.stick_curve[p]);
    out->ly = frontend::shape_axis(out->ly, g_config.stick_deadzone[p], g_config.stick_outer[p], g_config.stick_curve[p]);
    for (int i : {6, 7, 10, 11})
        out->pressure[i] = frontend::shape_trigger(out->pressure[i], g_config.trigger_deadzone[p], g_config.trigger_curve[p]);
    return true;
}
}  // namespace
bool win32_sdl_rumble(int port, uint8_t small_motor, uint8_t large_motor) {
    if (!sdl_pads_active()) return false;
    std::lock_guard<std::mutex> lock(g_sdl_pad_mutex);
    sdl_input::rumble(port, small_motor, large_motor);
    return true;
}
std::string win32_sdl_device(int port, bool *xbox) {
    if (!sdl_pads_active()) return std::string("\x01");
    std::lock_guard<std::mutex> lock(g_sdl_pad_mutex);
    return sdl_input::port_description(port, xbox);
}
void win32_sdl_swap_ports(int a, int b) {
    if (!sdl_pads_active()) return;
    std::lock_guard<std::mutex> lock(g_sdl_pad_mutex);
    sdl_input::swap_ports(a, b);
}
#endif

void platform_get_controller(int port, HostPadState *out) {
    // (asked by the game and by the in-game menu every vblank: XInput is read once)
    static HostPadState last[4];
    static uint64_t when[4];
    static bool last_menu_open[4];
    const bool menu_open = overlay_menu_open();
    uint64_t now = platform_time_us();
    if (port >= 0 && port < 4 && when[port] && last_menu_open[port] == menu_open && now - when[port] < 4000) {
        *out = last[port];
        return;
    }
    *out = HostPadState();
#ifdef EOD_WIN_SDL_PADS
    if (sdl_read_controller(port, out, menu_open)) {
        if (port >= 0 && port < 4) {
            last[port] = *out;
            when[port] = now;
            last_menu_open[port] = menu_open;
        }
        return;
    }
#endif
    // XInputGetState on an empty slot enumerates devices and can block the EE thread for 100+ ms
    // (EOD_STALL_SAMPLE_MS): re-probe empty slots once a second, as SDL does.
    static uint64_t empty_until[4];
    const bool probe = port < 0 || port >= 4 || now >= empty_until[port];
    if (pXInputGetState && probe) {
        XINPUT_STATE_ xs;
        const DWORD rc = pXInputGetState((DWORD)port, &xs);
        if (rc != 0 && port >= 0 && port < 4) empty_until[port] = now + 1000000;
        if (rc == 0) {
            out->connected = true;
            WORD b = xs.Gamepad.wButtons;
            struct XMap {
                WORD x;
                uint16_t btn;
            } xm[] = {
                {0x0001, PAD_UP},     {0x0002, PAD_DOWN},  {0x0004, PAD_LEFT},     {0x0008, PAD_RIGHT},
                {0x0010, PAD_START},  {0x0020, PAD_SELECT}, {0x0040, PAD_L3},      {0x0080, PAD_R3},
                {0x0100, PAD_L1},     {0x0200, PAD_R1},    {0x1000, PAD_CROSS},    {0x2000, PAD_CIRCLE},
                {0x4000, PAD_SQUARE}, {0x8000, PAD_TRIANGLE},
            };
            for (const XMap &m : xm)
                if (b & m.x) out->buttons |= m.btn;
            const bool driving = win32_keyboard_context() == keyboard_input::Context::Driving;
            const bool modern_pad = pad_mapping::should_use_modern_triggers(driving, menu_open);
            static pad_mapping::ModalTransitionGuard s_win32_modal_guard[4];
            uint8_t lt = xs.Gamepad.bLeftTrigger;
            uint8_t rt = xs.Gamepad.bRightTrigger;
            s_win32_modal_guard[static_cast<size_t>(port) & 3u].filter(out->buttons, lt, rt, modern_pad, 30);
            pad_mapping::apply_gamepad_driving_layout(
                *out, lt, rt,
                modern_pad, g_config.drive_pad, 30);
            auto axis = [](SHORT v, bool invert) {
                int a = (v + 32768) >> 8;
                if (invert) a = 255 - a;
                return (uint8_t)(a < 0 ? 0 : a > 255 ? 255 : a);
            };
            uint8_t lx = axis(xs.Gamepad.sThumbLX, false), ly = axis(xs.Gamepad.sThumbLY, true);
            if (lx < 112 || lx > 144) out->lx = lx;
            if (ly < 112 || ly > 144) out->ly = ly;
            out->rx = axis(xs.Gamepad.sThumbRX, false);
            out->ry = axis(xs.Gamepad.sThumbRY, true);
        }
    }
    if (port >= 0 && port < 4) {
        last[port] = *out;
        when[port] = now;
        last_menu_open[port] = menu_open;
    }
}

void platform_set_aspect(int aspect) { presentation::requested.store(aspect, std::memory_order_relaxed); }

void platform_display_rect(int cw, int ch, int *x, int *y, int *w, int *h) {
    if (cw <= 0 || ch <= 0) { *x = *y = *w = *h = 0; return; }
    if (g_config.aspect == "display") {
        // Active-resolution-derived viewport: 0px black bars on all edges (Hor+ projection matches cw:ch).
        const int active = drawable_aspect(cw, ch);
        const auto rect = display_rect(active, cw, ch);
        *x = rect.x; *y = rect.y; *w = rect.width; *h = rect.height;
        return;
    }
    const int requested = presentation::requested.load(std::memory_order_relaxed);
    const auto rect = display_rect(presentation::current(requested < 0 ? g_cfg.aspect : requested), cw, ch);
    *x=rect.x; *y=rect.y; *w=rect.width; *h=rect.height;
}

DisplayMode platform_native_resolution() {
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) && dm.dmPelsWidth >= 320 && dm.dmPelsHeight >= 240) {
        return {static_cast<int>(dm.dmPelsWidth), static_cast<int>(dm.dmPelsHeight),
                static_cast<int>(dm.dmDisplayFrequency)};
    }
    const int w = GetSystemMetrics(SM_CXSCREEN);
    const int h = GetSystemMetrics(SM_CYSCREEN);
    if (w >= 320 && h >= 240) return {w, h, 60};
    return {1920, 1080, 60};
}

// EnumDisplaySettingsW enumeration takes 100-400 ms on some drivers (Radeon, 5K) and the overlay
// asks every frame (runtime/ui/overlay_core.cpp refresh_host), freezing the EE thread and dropping
// audio. Enumerate once; WM_DISPLAYCHANGE invalidates (g_mode_cache_valid).

static std::vector<DisplayMode> enumerate_resolutions() {
    std::vector<DisplayMode> modes;
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    for (DWORD i = 0; EnumDisplaySettingsW(nullptr, i, &dm); ++i) {
        const int w = static_cast<int>(dm.dmPelsWidth);
        const int h = static_cast<int>(dm.dmPelsHeight);
        const int hz = static_cast<int>(dm.dmDisplayFrequency);
        if (w < 640 || h < 480) continue;
        auto it = std::find_if(modes.begin(), modes.end(), [&](const DisplayMode &m) {
            return m.width == w && m.height == h;
        });
        if (it == modes.end()) {
            modes.push_back({w, h, hz});
        } else if (hz > it->refresh_hz) {
            it->refresh_hz = hz;
        }
    }
    const DisplayMode native = platform_native_resolution();
    if (native.width >= 320 && native.height >= 240) {
        auto it = std::find_if(modes.begin(), modes.end(), [&](const DisplayMode &m) {
            return m.width == native.width && m.height == native.height;
        });
        if (it == modes.end()) modes.push_back(native);
    }
    std::sort(modes.begin(), modes.end(), [](const DisplayMode &a, const DisplayMode &b) {
        return a.width != b.width ? a.width < b.width : a.height < b.height;
    });
    return modes;
}

std::vector<DisplayMode> platform_list_resolutions() {
    if (!g_mode_cache_valid) {
        g_mode_cache = enumerate_resolutions();
        g_mode_cache_valid = true;
    }
    return g_mode_cache;
}

bool platform_set_resolution(int width, int height) {
    if (width < 320 || height < 240 || width > 16384 || height > 16384) return false;
    g_cfg.width = width;
    g_cfg.height = height;
    if (!g_hwnd || !g_fullscreen) {
        g_cfg.aspect = drawable_aspect(width, height);
        presentation::set_drawable_size(width, height);
        presentation::swapchain_aspect.store(g_cfg.aspect, std::memory_order_relaxed);
    }
    if (g_hwnd) {
        RECT r = {0, 0, width, height};
        DWORD style = (DWORD)GetWindowLong(g_hwnd, GWL_STYLE);
        if (!g_fullscreen) {
            AdjustWindowRect(&r, style, FALSE);
            SetWindowPos(g_hwnd, nullptr, 0, 0, r.right - r.left, r.bottom - r.top,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
        } else {
            // Preserve the new windowed size so exiting fullscreen applies it cleanly.
            AdjustWindowRect(&r, style | WS_OVERLAPPEDWINDOW, FALSE);
            g_prev_placement.length = sizeof(g_prev_placement);
            g_prev_placement.rcNormalPosition.right = g_prev_placement.rcNormalPosition.left + (r.right - r.left);
            g_prev_placement.rcNormalPosition.bottom = g_prev_placement.rcNormalPosition.top + (r.bottom - r.top);
        }
    }
    return true;
}

int platform_display_refresh_hz() {
    int hz = g_refresh_hz.load(std::memory_order_relaxed);
    if (hz >= 0) return hz;
    hz = 0;
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    DEVMODEW dm{};
    dm.dmSize = sizeof dm;
    if (g_hwnd && GetMonitorInfoW(MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST), &mi) &&
        EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency > 1)
        hz = (int)dm.dmDisplayFrequency;
    if (g_hwnd) g_refresh_hz.store(hz, std::memory_order_relaxed);
    return hz;
}

void platform_set_vsync(bool /*on*/) {
    // Hardware backends (Vulkan vk_compat.h / D3D11 Present) read live g_config.vsync directly.
}

void *platform_native_window() { return g_hwnd; }
void *platform_native_instance() { return GetModuleHandleW(nullptr); }
void platform_window_pixels(int *w, int *h) {
    RECT rc{};
    if (g_hwnd) GetClientRect(g_hwnd, &rc);
    *w = rc.right - rc.left;
    *h = rc.bottom - rc.top;
}

void platform_set_fullscreen(bool on) {
    if (g_hwnd && on != g_fullscreen) toggle_fullscreen();
}

bool platform_fullscreen() { return g_fullscreen; }

void platform_set_status(const char *text) {
    if (!g_hwnd) return;
    char buf[256];
    snprintf(buf, sizeof buf, "%s - %s", g_cfg.title, text);
    // SetWindowTextA enters win32k and can block for 100+ ms on the EE thread: only on change.
    static char last[256];
    if (!strcmp(buf, last)) return;
    memcpy(last, buf, sizeof buf);
    SetWindowTextA(g_hwnd, buf);
}

void platform_show_hud_banner(const char *text, int duration_ms) {
    (void)duration_ms;
    platform_set_status(text);
}

void platform_set_mod_overlay(bool visible) {
    (void)visible;
}

static uint64_t g_haptic_pulse_until = 0;

void platform_haptic_pulse(int port, int duration_ms, uint8_t small_motor, uint8_t large_motor) {
    if (!(port >= 0 && port < 4 && g_config.vibration[port])) return;
    g_haptic_pulse_until = platform_time_us() + (uint64_t)duration_ms * 1000;
#ifdef EOD_WIN_SDL_PADS
    if (win32_sdl_rumble(port, small_motor, large_motor)) return;
#endif
    if (!pXInputSetState) return;
    XINPUT_VIBRATION_ v;
    v.wLeftMotorSpeed = (WORD)(large_motor * 257);
    v.wRightMotorSpeed = small_motor ? 0xFFFF : 0;
    pXInputSetState((DWORD)port, &v);
}

void platform_set_vibration(int port, uint8_t small_motor, uint8_t large_motor) {
    uint64_t now_us = platform_time_us();
    if (now_us < g_haptic_pulse_until) return; // protect timed haptic pulse
    if (!(port >= 0 && port < 4 && g_config.vibration[port])) small_motor = large_motor = 0;
#ifdef EOD_WIN_SDL_PADS
    if (win32_sdl_rumble(port, small_motor, large_motor)) return;
#endif
    if (!pXInputSetState) return;
    XINPUT_VIBRATION_ v;
    v.wLeftMotorSpeed = (WORD)(large_motor * 257);
    v.wRightMotorSpeed = small_motor ? 0xFFFF : 0;
    pXInputSetState((DWORD)port, &v);
}

void platform_audio_feedback(bool enabled) {
    (void)enabled;
}

// ------------------------------------------------------------------ audio
bool platform_audio_open(int sample_rate) {
    InitializeCriticalSection(&g_audio_cs);
    const char *m = getenv("EOD_MUTE");  // as platform_sdl3.cpp: no audio device
    if (m && m[0] == '1') return false;
    WAVEFORMATEX wf = {};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = 2;
    wf.nSamplesPerSec = (DWORD)sample_rate;
    wf.wBitsPerSample = 16;
    wf.nBlockAlign = 4;
    wf.nAvgBytesPerSec = wf.nSamplesPerSec * 4;
    if (waveOutOpen(&g_wave, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        g_wave = nullptr;
        return false;
    }
    for (int i = 0; i < kAudioBuffers; i++) {
        g_abuf[i].assign(kAudioChunk * 2, 0);
        memset(&g_hdr[i], 0, sizeof(WAVEHDR));
    }
    return true;
}

void platform_audio_submit(const int16_t *samples, int frames) {
    if (!g_wave) return;
    EnterCriticalSection(&g_audio_cs);
    g_pending.insert(g_pending.end(), samples, samples + frames * 2);
    // avoid unbounded latency if the game produces audio faster than real time
    if (g_pending.size() > (size_t)48000 * 2 / 4) g_pending.erase(g_pending.begin(), g_pending.end() - 48000 * 2 / 8);
    audio_pump();
    LeaveCriticalSection(&g_audio_cs);
}

int platform_audio_queued_frames() {
    if (!g_wave) return 0;
    int n = (int)(g_pending.size() / 2);
    for (int i = 0; i < kAudioBuffers; i++)
        if ((g_hdr[i].dwFlags & WHDR_PREPARED) && !(g_hdr[i].dwFlags & WHDR_DONE)) n += kAudioChunk;
    return n;
}

static HWAVEIN g_wave_in = nullptr;
static WAVEHDR g_in_hdr[4] = {};
static std::vector<int16_t> g_in_buf[4];
static int g_in_next = 0;
static int g_in_target_rate = 48000;
static int g_in_dev_rate = 48000;
static int g_in_dev_channels = 1;
static std::vector<int16_t> g_in_resample_fifo;
// Hot-plug: platform_mic_read reopens when no buffer completes for 1 s (device pulled), when the
// waveIn device count changes (headset/BT mic added: WAVE_MAPPER follows the default), and retries
// every 2 s while voice wants a mic but none opened.
static int g_mic_wanted_rate = 0;
static UINT g_mic_dev_count = 0;
static uint64_t g_mic_last_data_us = 0, g_mic_last_probe_us = 0;
static bool mic_open_device(int sample_rate);

// Universal Windows USB microphone opener:
// Many USB microphones (Blue Yeti, HyperX, audio interfaces, headsets) reject
// 48kHz mono PCM on legacy waveIn with WAVERR_BADFORMAT. Negotiate across
// (48kHz/44.1kHz/24kHz/16kHz) x (mono/stereo) on WAVE_MAPPER and explicit
// capture devices, then downmix + resample cleanly to target sample_rate.
bool platform_mic_open(int sample_rate) {
    if (g_cfg.headless) return false;
    g_mic_wanted_rate = sample_rate > 0 ? sample_rate : 48000;
    g_mic_last_probe_us = platform_time_us();
    return mic_open_device(sample_rate);
}

static bool mic_open_device(int sample_rate) {
    if (g_wave_in) return true;
    g_mic_dev_count = waveInGetNumDevs();
    g_mic_last_data_us = platform_time_us();
    g_in_target_rate = sample_rate > 0 ? sample_rate : 48000;
    g_in_resample_fifo.clear();

    struct MicFmt { int rate; int ch; };
    const MicFmt formats[] = {
        {g_in_target_rate, 1}, {g_in_target_rate, 2},
        {48000, 1}, {48000, 2},
        {44100, 1}, {44100, 2},
        {24000, 1}, {24000, 2},
        {16000, 1}, {16000, 2},
    };

    const UINT num_devs = waveInGetNumDevs();
    std::vector<UINT> dev_ids;
    dev_ids.push_back(WAVE_MAPPER);
    for (UINT d = 0; d < num_devs; ++d) dev_ids.push_back(d);

    bool opened = false;
    for (UINT dev_id : dev_ids) {
        for (const MicFmt &fmt : formats) {
            WAVEFORMATEX wf = {};
            wf.wFormatTag = WAVE_FORMAT_PCM;
            wf.nChannels = (WORD)fmt.ch;
            wf.nSamplesPerSec = (DWORD)fmt.rate;
            wf.wBitsPerSample = 16;
            wf.nBlockAlign = (WORD)(fmt.ch * 2);
            wf.nAvgBytesPerSec = wf.nSamplesPerSec * wf.nBlockAlign;
            if (waveInOpen(&g_wave_in, dev_id, &wf, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR) {
                g_in_dev_rate = fmt.rate;
                g_in_dev_channels = fmt.ch;
                opened = true;
                break;
            }
            g_wave_in = nullptr;
        }
        if (opened) break;
    }
    if (!opened || !g_wave_in) return false;

    // 20ms per buffer at the negotiated device rate.
    const int frames_per_buf = std::max(320, g_in_dev_rate / 50);
    const size_t samples_per_buf = (size_t)frames_per_buf * (size_t)g_in_dev_channels;
    for (int i = 0; i < 4; i++) {
        g_in_buf[i].assign(samples_per_buf, 0);
        memset(&g_in_hdr[i], 0, sizeof(WAVEHDR));
        g_in_hdr[i].lpData = (LPSTR)g_in_buf[i].data();
        g_in_hdr[i].dwBufferLength = (DWORD)(samples_per_buf * sizeof(int16_t));
        waveInPrepareHeader(g_wave_in, &g_in_hdr[i], sizeof(WAVEHDR));
        waveInAddBuffer(g_wave_in, &g_in_hdr[i], sizeof(WAVEHDR));
    }
    g_in_next = 0;
    waveInStart(g_wave_in);
    return true;
}

static void mic_close_device();
void platform_mic_close() {
    g_mic_wanted_rate = 0;
    mic_close_device();
}

static void mic_close_device() {
    if (!g_wave_in) return;
    waveInReset(g_wave_in);
    for (int i = 0; i < 4; i++)
        if (g_in_hdr[i].dwFlags & WHDR_PREPARED)
            waveInUnprepareHeader(g_wave_in, &g_in_hdr[i], sizeof(WAVEHDR));
    waveInClose(g_wave_in);
    g_wave_in = nullptr;
    g_in_next = 0;
    g_in_resample_fifo.clear();
}

int platform_mic_read(int16_t *samples, int max_samples) {
    if (g_mic_wanted_rate) {
        const uint64_t now = platform_time_us();
        if (now - g_mic_last_probe_us >= 2000000) {
            g_mic_last_probe_us = now;
            const UINT devs = waveInGetNumDevs();
            const bool stalled = g_wave_in && now - g_mic_last_data_us >= 1000000;
            if (stalled || (g_wave_in && devs != g_mic_dev_count) || !g_wave_in) {
                if (g_wave_in) mic_close_device();
                if (mic_open_device(g_mic_wanted_rate) && (stalled || devs != g_mic_dev_count))
                    fprintf(stderr, "[mic] reopened (%u capture devices)\n", devs);
            }
        }
    }
    if (!g_wave_in || max_samples < 960) return 0;
    for (int step = 0; step < 4; step++) {
        int i = (g_in_next + step) & 3;
        if (g_in_hdr[i].dwFlags & WHDR_DONE) {
            const int bytes = (int)g_in_hdr[i].dwBytesRecorded;
            const int frame_bytes = g_in_dev_channels * 2;
            const int frames = frame_bytes > 0 ? (bytes / frame_bytes) : 0;
            if (frames > 0) {
                // Downmix stereo -> mono if needed.
                std::vector<int16_t> mono((size_t)frames);
                const int16_t *src = g_in_buf[i].data();
                if (g_in_dev_channels == 1) {
                    memcpy(mono.data(), src, (size_t)frames * sizeof(int16_t));
                } else {
                    for (int f = 0; f < frames; ++f) {
                        int32_t sum = 0;
                        for (int c = 0; c < g_in_dev_channels; ++c) sum += src[f * g_in_dev_channels + c];
                        mono[(size_t)f] = (int16_t)(sum / g_in_dev_channels);
                    }
                }
                // Linear resample to target sample_rate if device rate differs (e.g. 44.1kHz -> 48kHz).
                if (g_in_dev_rate == g_in_target_rate) {
                    g_in_resample_fifo.insert(g_in_resample_fifo.end(), mono.begin(), mono.end());
                } else {
                    const int out_frames = (int)(((int64_t)frames * g_in_target_rate) / g_in_dev_rate);
                    const double ratio = (double)frames / (double)std::max(1, out_frames);
                    for (int o = 0; o < out_frames; ++o) {
                        const double pos = o * ratio;
                        const int idx0 = std::min((int)pos, frames - 1);
                        const int idx1 = std::min(idx0 + 1, frames - 1);
                        const double frac = pos - idx0;
                        const double v = mono[(size_t)idx0] * (1.0 - frac) + mono[(size_t)idx1] * frac;
                        int iv = (int)(v >= 0.0 ? (v + 0.5) : (v - 0.5));
                        if (iv < -32768) iv = -32768;
                        if (iv > 32767) iv = 32767;
                        g_in_resample_fifo.push_back((int16_t)iv);
                    }
                }
            }
            g_in_hdr[i].dwBytesRecorded = 0;
            g_mic_last_data_us = platform_time_us();
            waveInAddBuffer(g_wave_in, &g_in_hdr[i], sizeof(WAVEHDR));
            g_in_next = (i + 1) & 3;
            if ((int)g_in_resample_fifo.size() >= 960) break;
        }
    }
    if ((int)g_in_resample_fifo.size() < 960) return 0;
    const int take = std::min(max_samples, (int)g_in_resample_fifo.size());
    memcpy(samples, g_in_resample_fifo.data(), (size_t)take * sizeof(int16_t));
    g_in_resample_fifo.erase(g_in_resample_fifo.begin(), g_in_resample_fifo.begin() + take);
    return take;
}

// ----------------------------------------------------------------- fibers
struct HostFiber {
    LPVOID fiber;
    void (*fn)(void *);
    void *arg;
};

static VOID CALLBACK fiber_start(LPVOID p) {
    HostFiber *f = static_cast<HostFiber *>(p);
    f->fn(f->arg);
    platform_fatal_message("fiber returned");
    ExitProcess(1);
}

static HostFiber *g_cur_fiber;

HostFiber *fiber_init_main() {
    HostFiber *f = new HostFiber();
    f->fiber = ConvertThreadToFiber(nullptr);
    g_cur_fiber = f;
    return f;
}

HostFiber *fiber_create(size_t stack_size, void (*fn)(void *), void *arg) {
    HostFiber *f = new HostFiber();
    f->fn = fn;
    f->arg = arg;
    f->fiber = CreateFiberEx(64 * 1024, stack_size, 0, fiber_start, f);
    if (!f->fiber) {
        platform_fatal_message("CreateFiber failed");
        ExitProcess(1);
    }
    return f;
}

void fiber_switch(HostFiber *to) {
    if (to == g_cur_fiber) return;
    g_cur_fiber = to;
    SwitchToFiber(to->fiber);
}

HostFiber *fiber_current() { return g_cur_fiber; }

void fiber_delete(HostFiber *f) {
    if (f->fiber) DeleteFiber(f->fiber);
    delete f;
}

void platform_start_ticker(void (*cb)(), unsigned period_us) {
    g_tick_cb = cb;
    HANDLE t = CreateThread(nullptr, 0, ticker_thread, (LPVOID)(uintptr_t)period_us, 0, nullptr);
    if (t) {
        SetThreadPriority(t, THREAD_PRIORITY_TIME_CRITICAL);
        CloseHandle(t);
    }
}

// ------------------------------------------------------------------ files
bool platform_find_file(const char *root, const char *rel, char *out, size_t out_size) {
    std::string p = root;
    p += "\\";
    for (const char *c = rel; *c; c++) p += (*c == '/') ? '\\' : *c;
    DWORD a = GetFileAttributesW(host_path(p).c_str());
    if (a == INVALID_FILE_ATTRIBUTES) return false;
    if (p.size() >= out_size) return false;
    memcpy(out, p.c_str(), p.size() + 1);
    return true;
}

bool platform_mkdir(const char *path) { return CreateDirectoryW(host_path(path).c_str(), nullptr) != 0; }

bool platform_list_dir(const char *path, std::vector<DirEntryInfo> &out) {
    std::string pat = std::string(path) + "\\*";
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(host_path(pat).c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return false;
    do {
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
        DirEntryInfo info = {};
        const auto name = host_path_utf8(std::filesystem::path(fd.cFileName));
        if (name.size() >= sizeof info.name) continue;
        memcpy(info.name, name.c_str(), name.size() + 1);
        info.is_dir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        info.size = ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
        out.push_back(info);
    } while (FindNextFileW(h, &fd));
    const DWORD error = GetLastError();
    FindClose(h);
    return error == ERROR_NO_MORE_FILES;
}
