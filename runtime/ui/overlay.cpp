// overlay.cpp - Win32 plumbing of the in-game front end (see overlay.h): window
// messages to the shared menu (overlay_core.cpp) and the platform hooks it calls.
// macOS feeds the same menu from SDL events in platform_sdl3.cpp.
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "overlay.h"

#include <windows.h>
#include <commdlg.h>

#include <algorithm>
#include <mutex>
#include <string>
#include <thread>

#include "../core/config.h"
#include "../platform/keyboard_input.h"
#include "../platform/platform.h"
#include "../platform/pad_script.h"
#include "../platform/headless_controller.h"
#include "../render/visual_inspector.h"

void build_key_map();
extern std::string g_game_root;

// Window messages (EE thread): true when the overlay used the message.
bool overlay_wndproc(void *hwnd, unsigned msg, uintptr_t wp, intptr_t lp) {
    switch (msg) {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        // Never eat OS Alt combos (Alt+Tab, Alt+F4, Alt+Space, Alt+Enter) or F11
        if (wp == VK_F11) return false;
        if (msg == WM_SYSKEYDOWN && (wp == VK_RETURN || wp == VK_TAB || wp == VK_F4 || wp == VK_SPACE || wp == VK_MENU))
            return false;
        if (lp & (1 << 30) && wp == VK_F1) return true;  // auto-repeat
        return overlay_key((int)wp, true);
    case WM_KEYUP:
    case WM_SYSKEYUP:
        overlay_key((int)wp, false);
        return false;  // (the game's key state still sees the release)
    case WM_CHAR:
        if (!overlay_menu_open() && !overlay_writing()) return false;
        if (wp >= 32 && wp < 127) overlay_char((unsigned)wp);
        return true;
    case WM_MOUSEMOVE:
        if (overlay_mouse_looks()) {   // measured from the middle of the window, and put back there
            RECT r; GetClientRect((HWND)hwnd, &r);
            const int cx = r.right / 2, cy = r.bottom / 2, x = (short)LOWORD(lp), y = (short)HIWORD(lp);
            static ULONGLONG last = 0;
            const ULONGLONG now = GetTickCount64();
            if (x != cx || y != cy) {
                if (now - last < 1000) overlay_mouse_look((float)(x - cx), (float)(y - cy));   // the first one only says where it was
                last = now;
                POINT middle{cx, cy};
                ClientToScreen((HWND)hwnd, &middle);
                SetCursorPos(middle.x, middle.y);
            }
            return true;
        }
        overlay_mouse_move((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
        return overlay_menu_open() || visual_inspector::is_active();
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (!overlay_menu_open() && !visual_inspector::is_active()) return false;
        overlay_mouse_move((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
        overlay_mouse_button(true);
        SetCapture((HWND)hwnd);
        return true;
    case WM_LBUTTONUP:
        if (!overlay_menu_open() && !visual_inspector::is_active()) return false;
        overlay_mouse_button(false);
        ReleaseCapture();
        return true;
    case WM_RBUTTONDOWN:
    case WM_RBUTTONDBLCLK:
        if (!overlay_menu_open()) return false;
        overlay_mouse_move((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
        overlay_mouse_button_ex(1, true);
        SetCapture((HWND)hwnd);
        return true;
    case WM_RBUTTONUP:
        if (!overlay_menu_open()) return false;
        overlay_mouse_button_ex(1, false);
        if ((wp & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON)) == 0) ReleaseCapture();
        return true;
    case WM_MBUTTONDOWN:
    case WM_MBUTTONDBLCLK:
        if (!overlay_menu_open()) return false;
        overlay_mouse_move((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
        overlay_mouse_button_ex(2, true);
        SetCapture((HWND)hwnd);
        return true;
    case WM_MBUTTONUP:
        if (!overlay_menu_open()) return false;
        overlay_mouse_button_ex(2, false);
        if ((wp & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON)) == 0) ReleaseCapture();
        return true;
    case WM_MOUSEWHEEL:
        if (!overlay_menu_open()) return false;
        overlay_mouse_wheel((float)(short)HIWORD(wp) / (float)WHEEL_DELTA);
        return true;
    }
    return false;
}

void overlay_platform_pad(int port, HostPadState *out) {
    if (headless_controller::poll(port, out)) return;
    platform_get_controller(port, out);
    // EOD_PAD_SCRIPT (automated tests) reaches the menu too: Start+Select opens it headless
    uint16_t sb;
    if (port == 0 && pad_script_buttons(sb)) {
        out->connected = true;
        out->buttons |= sb;
    }
}
bool overlay_platform_keys_held() {
    for (int vk = 0x08; vk < 0x100; vk++)
        if (GetAsyncKeyState(vk) & 0x8000) return true;
    return false;
}

#ifdef EOD_WIN_SDL_PADS
std::string win32_sdl_device(int port, bool *xbox);  // platform_win32.cpp; "\x01" = SDL not running
void win32_sdl_swap_ports(int a, int b);
#endif
std::string overlay_platform_device(int port, bool *xbox) {
#ifdef EOD_WIN_SDL_PADS
    {
        std::string d = win32_sdl_device(port, xbox);
        if (d != "\x01") {
            if (!d.empty()) return d;
            HostPadState p0;
            if (port == 1) platform_get_controller(0, &p0);
            return keyboard_input::port_uses_keyboard(port, false, p0.connected) ? "Keyboard" : "";
        }
    }
#endif
    HostPadState s;
    platform_get_controller(port, &s);
    if (xbox) *xbox = s.connected;  // XInput controllers
    if (s.connected) return "XInput controller";
    HostPadState p0;
    if (port == 1) platform_get_controller(0, &p0);
    return keyboard_input::port_uses_keyboard(port, s.connected, p0.connected) ? "Keyboard" : "";
}

void overlay_platform_apply() { build_key_map(); }
void overlay_platform_swap_ports(int a, int b) {
#ifdef EOD_WIN_SDL_PADS
    win32_sdl_swap_ports(a, b);
#else
    (void)a; (void)b;
#endif
}
void overlay_platform_set_cursor_unlocked(bool unlocked) {
    static int s_show_delta = 0;
    if (unlocked) {
        ClipCursor(nullptr);
        while (ShowCursor(TRUE) < 0) {
            ++s_show_delta;
        }
        SetCursor(LoadCursor(nullptr, IDC_CROSS));
    } else {
        while (s_show_delta > 0) {
            ShowCursor(FALSE);
            --s_show_delta;
        }
        SetCursor(LoadCursor(nullptr, IDC_ARROW));
    }
}
// Native open-file dialog on its own thread (GetOpenFileNameW is modal); the answer is polled each frame.
namespace {
std::mutex g_pick_mutex;
bool g_pick_ready = false, g_picking = false;
std::string g_pick_path;
}  // namespace
bool overlay_platform_can_pick_file() { return true; }
bool overlay_platform_pick_file(OverlayFilePickKind kind) {
    {
        std::lock_guard<std::mutex> lk(g_pick_mutex);
        if (g_picking || g_pick_ready) return false;
        g_picking = true;
    }
    HWND owner = (HWND)platform_native_window();
    std::thread([owner, kind] {
        wchar_t file[1024] = L"";
        OPENFILENAMEW ofn{};
        ofn.lStructSize = sizeof ofn;
        ofn.hwndOwner = owner;
        ofn.lpstrFilter = kind == OverlayFilePickKind::Artwork
            ? L"Artwork and livery packages (*.png;*.eodlivery)\0*.png;*.eodlivery\0"
            : kind == OverlayFilePickKind::Editor
            ? L"Applications (*.exe)\0*.exe\0"
            : kind == OverlayFilePickKind::Vinyls
            ? L"Need for Speed Carbon or an HD vinyl pack (NFSC.exe;VINYLS.BIN;*.dds)\0*.exe;VINYLS.BIN;*.dds\0"
            : L"Mod files (*.eodmod;*.eodshare)\0*.eodmod;*.eodshare\0All files\0*.*\0";
        ofn.lpstrFile = file;
        ofn.nMaxFile = 1024;
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
        std::string out;
        if (GetOpenFileNameW(&ofn)) {
            const int n = WideCharToMultiByte(CP_UTF8, 0, file, -1, nullptr, 0, nullptr, nullptr);
            if (n > 1) { out.resize(static_cast<size_t>(n)); WideCharToMultiByte(CP_UTF8, 0, file, -1, out.data(), n, nullptr, nullptr); out.pop_back(); }
        }
        std::lock_guard<std::mutex> lk(g_pick_mutex);
        g_pick_path = out;
        g_pick_ready = true;
        g_picking = false;
    }).detach();
    return true;
}
bool overlay_platform_picked_file(std::string &path) {
    std::lock_guard<std::mutex> lk(g_pick_mutex);
    if (!g_pick_ready) return false;
    g_pick_ready = false;
    path = g_pick_path;
    return true;
}

bool overlay_platform_display(int *w, int *h) {
    RECT rc = {0, 0, 0, 0};
    HWND hw = (HWND)platform_native_window();
    if (!hw || !GetClientRect(hw, &rc)) return false;
    *w = std::max(1L, rc.right - rc.left);
    *h = std::max(1L, rc.bottom - rc.top);
    return true;
}

std::string overlay_platform_mods_root() { return g_game_root + "\\mods"; }
#endif  // _WIN32
