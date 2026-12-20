// overlay_core.cpp - the platform-independent half of the in-game front end
// (see overlay.h): ImGui context, fonts, textures, controller/keyboard/mouse
// input for the menu, menu sounds, publishing the draw lists for the renderer.
#include "overlay.h"
#include "../iop/custom_music.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <thread>

#include "../../third_party/imgui/imgui.h"
#include "../app/game_frontend.h"
#include "../core/config.h"
#include "../core/host_file.h"
#include "../core/crash_handler.h"
#include "../core/log.h"
#include "../gs/gs.h"
#include "../gs/gs_hw.h"
#include "../gs/modern_scene.h"
#include "core/memory.h"
#include "../platform/platform.h"
#include "../platform/presentation.h"
#include "../core/frame_pacing.h"
#include "../render/native_renderer.h"
#include "../render/visual_inspector.h"
#include "frontend.h"
#include "frontend_draw.h"
#include "results_screen.h"
#include "../mods/mod_library.h"
#include "menu_input.h"
#include "../platform/pad_script.h"
#include "ui_art.h"
#include "ui_preview.h"
#include "../../src/career_upgrades.h"
#include "../../src/netplay_modes_sync.h"
#include "../../src/netplay_session.h"
#include "../../src/mutator_hooks.h"
#include "../../src/paint_studio.h"
#include "../../src/session_start.h"
#include "../../src/catalog_cache.h"
#include "../../src/core/engine.h"
#include "../../src/editor/editor_ui.h"
#include "../../src/live_link.h"
extern "C" void f_00176710(void);  // RequestPhysicsPause
extern "C" void f_001766F8(void);  // RequestPhysicsUnpause
extern "C" void f_002E2EC8(void);  // CareerGetActiveGarageSlot() -> slot index
extern "C" void f_002E1D18(void);  // CareerGarageGetSlotVehicleId(slot)
extern "C" void f_002D60B0(void);  // CareerSetPaintShopVehicleId(vid)
extern "C" void f_002E2F00(void);  // CareerSetHubExitFlag(int)
extern uint64_t kernel_vblank_count();
extern uint64_t kernel_menu_hold_frames();

[[noreturn]] void app_exit(int code);
uint64_t gs_drawn_frames();
void gs_overlay_redraw();
void gs_notify_display_change();
extern std::string g_game_root;

#ifndef EOD_RECOMP_VERSION
#define EOD_RECOMP_VERSION "0.1.0"
#endif

namespace {

std::atomic<bool> g_available{false};
std::atomic<bool> g_open{false};
bool g_context;
bool g_published_any;
uint64_t g_last_time;
// Keep the notice and its expiry together when input and overlay rendering run on different threads.
std::atomic<uint64_t> g_renderer_notice{0};
constexpr unsigned kRendererLookBits = 2;
constexpr uint64_t kRendererLookMask = (1u << kRendererLookBits) - 1;
std::unique_ptr<frontend::Menu> g_menu;
std::unique_ptr<game_frontend::Command> g_resumed_invite;
std::shared_ptr<game_frontend::Network> g_net;
ImFont *g_font_main;
menu_input::PadEdges g_pads[4];
frontend::Repeater g_rep_x, g_rep_y, g_rep_page;
frontend::Glyphs g_glyphs = frontend::Glyphs::PlayStation;
bool g_release_wait;  // the game stays neutral until the closing buttons are released
std::vector<frontend_draw::Hit> g_hits;

// queued keyboard / mouse input (EE thread only: platform pump and overlay_frame share it)
struct KeyEvent { int vk; bool down; };
std::vector<KeyEvent> g_keys;
std::vector<unsigned> g_chars;
std::string g_paste;
float g_mx = -1, g_my = -1, g_wheel;
bool g_mouse_moved, g_click, g_mouse_down, g_dragging_slider;
frontend_draw::Hit g_slider_track{};
frontend_draw::Rect g_status_retry_rect{};
bool g_editor_return_to_menu = false;
bool g_shift;
bool g_ctrl;
bool g_alt;

// ---- Thread-safe Semantic UI Tree Snapshot (for MCP ui.tree / ui.activate) --------
std::mutex g_ui_tree_mtx;
std::string g_ui_screen = "none";
std::vector<OverlayUiWidget> g_ui_widgets;
std::string g_pending_activate_id;

void publish_ui_tree(const std::string &screen, std::vector<OverlayUiWidget> widgets) {
    std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
    g_ui_screen = screen;
    g_ui_widgets = std::move(widgets);
}

bool provide_live_link_ui_tree(std::string &out_screen, std::vector<eod::live_link::UiWidgetNode> &out_widgets) {
    std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
    out_screen = g_ui_screen;
    out_widgets.clear();
    out_widgets.reserve(g_ui_widgets.size());
    for (const auto &w : g_ui_widgets) {
        out_widgets.push_back({w.id, w.label, w.role, w.x, w.y, w.w, w.h, w.enabled, w.selected});
    }
    return true;
}

const char *detect_renderer_backend() {
#ifdef EOD_HW_SELECT
    if (gs::hw::g_on) return gs::hw::vulkan_active() ? "plume_vulkan" : "d3d11";
    return "software";
#elif defined(EOD_VULKAN) || defined(EOD_PLUME)
    return gs::hw::g_on ? "plume_vulkan" : "software";
#elif defined(_WIN32)
    return gs::hw::g_on ? "d3d11" : "software";
#else
    return "software";
#endif
}

struct LiveLinkUiTreeRegistrar {
    LiveLinkUiTreeRegistrar() {
        eod::live_link::set_ui_tree_provider(provide_live_link_ui_tree);
    }
} g_ui_tree_registrar;

// ---- Native C++20 Paint Studio UI state -------------------------------------------
struct PaintStudioUiState {
    bool was_open = false;
    bool mouse_btn_ex[3] = {false, false, false};
    bool orbiting = false;
    bool panning = false;
    bool drag_from_viewport = false;
    bool prev_orbit_btn = false;
    bool prev_pan_btn = false;
    float last_mx = -1.f, last_my = -1.f;
    float wheel_delta = 0.f;
    bool free_orbit_active = false;
    int active_tab = 0;          // 0=Base Paint, 1=Finish, 2=Presets & Stock, 3=Vinyls, 4=Layers, 5=File
    int focus_idx = 0;           // Gamepad D-pad/LS focus within current tab
    bool last_input_pad = false; // true -> controller prompt/focus; false -> KB/M prompt
    bool custom_color_open = false;
    bool custom_picker_dirty = false;
    bool preview_suppressed = false;
    bool exit_modal_open = false;
    int exit_modal_focus = 0;    // 0=Save & Apply, 1=Discard, 2=Keep Editing
    uint16_t prev_pad_btns = 0;
    uint64_t pad_rep_next_us = 0;
    int pad_rep_dir_x = 0;
    int pad_rep_dir_y = 0;
    // Projected vinyl transform state (Tab 3)
    int selected_decal = 0;
    float vinyl_u = 0.50f;
    float vinyl_v = 0.50f;
    float vinyl_w = 0.20f;
    float vinyl_h = 0.20f;
    float vinyl_rot = 0.0f;
    bool vinyl_mirror = true;
    // File & history state
    bool export_wireframe = false;
    bool pending_import_png = false;
    int undo_steps = 0;
    int redo_steps = 0;
    float last_top_bar_bottom = 0.0f;
    float last_right_inset = 0.0f;
    char hex_buf[16] = "#E63946";
    uint32_t last_hex_rgba = 0u;
    std::string toast_msg;
    uint64_t toast_until_us = 0;
};
PaintStudioUiState g_ps_ui;
void play(frontend::Sound s);

static constexpr paint_studio::CameraPreset kPsCamCycle[6] = {
    paint_studio::CameraPreset::Hero34,
    paint_studio::CameraPreset::Left,
    paint_studio::CameraPreset::RearBumper,
    paint_studio::CameraPreset::Right,
    paint_studio::CameraPreset::FrontBumper,
    paint_studio::CameraPreset::TopRoof,
};
static constexpr const char *kPsCamCycleNames[6] = {
    "3/4", "Left", "Rear", "Right", "Front", "Top"
};

int ps_cam_cycle_index(paint_studio::CameraPreset preset) {
    for (int i = 0; i < 6; ++i) {
        if (kPsCamCycle[i] == preset) return i;
    }
    return 0;
}

void ps_cycle_camera(paint_studio::Studio &studio) {
    const int cur = ps_cam_cycle_index(studio.active_preset());
    const int next = (cur + 1) % 6;
    g_ps_ui.free_orbit_active = false;
    studio.set_camera_preset(kPsCamCycle[next], false);
    play(frontend::Sound::Move);
}

void ps_record_edit(const paint_studio::Studio &studio) {
    g_ps_ui.undo_steps = std::min(static_cast<int>(paint_studio::Studio::kMaxUndoSteps), g_ps_ui.undo_steps + 1);
    g_ps_ui.redo_steps = 0;
    if (!studio.can_undo()) g_ps_ui.undo_steps = 0;
}

void ps_sync_history_counts(const paint_studio::Studio &studio) {
    if (!studio.can_undo()) g_ps_ui.undo_steps = 0;
    else if (g_ps_ui.undo_steps <= 0) g_ps_ui.undo_steps = 1;
    if (!studio.can_redo()) g_ps_ui.redo_steps = 0;
    else if (g_ps_ui.redo_steps <= 0) g_ps_ui.redo_steps = 1;
}

bool ps_parse_hex_rgb(const char *s, uint32_t &out_rgba) {
    if (!s) return false;
    while (*s == ' ' || *s == '\t') ++s;
    if (*s == '#') ++s;
    else if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    size_t len = 0;
    while (s[len] && std::isxdigit(static_cast<unsigned char>(s[len]))) ++len;
    if (len != 6) return false;
    char buf[7] = {};
    std::memcpy(buf, s, 6);
    const uint32_t rgb = static_cast<uint32_t>(std::strtoul(buf, nullptr, 16));
    out_rgba = (rgb << 8) | 0xFFu;
    return true;
}

void ps_sync_hex_buf(uint32_t rgba) {
    std::snprintf(g_ps_ui.hex_buf, sizeof(g_ps_ui.hex_buf), "#%02X%02X%02X",
                  paint_studio::rgba_r(rgba),
                  paint_studio::rgba_g(rgba),
                  paint_studio::rgba_b(rgba));
    g_ps_ui.last_hex_rgba = rgba;
}

void ps_show_toast(const std::string &msg) {
    g_ps_ui.toast_msg = msg;
    g_ps_ui.toast_until_us = platform_time_us() + 3000000ull;
}

void ps_save_current(paint_studio::Studio &studio) {
    studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
    std::string design_id;
    if (studio.save_current(&design_id)) {
        ps_show_toast("Saved & Applied to Career Car");
        play(frontend::Sound::Select);
    } else {
        ps_show_toast("Save failed");
        play(frontend::Sound::Error);
    }
}

void ps_request_exit(paint_studio::Studio &studio) {
    if (studio.preview_override_active()) {
        studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
        g_ps_ui.preview_suppressed = true;
    }
    if (studio.is_dirty()) {
        g_ps_ui.exit_modal_open = true;
        g_ps_ui.exit_modal_focus = 0;
        play(frontend::Sound::Back);
    } else {
        studio.close(false);
        play(frontend::Sound::Back);
    }
}

void ps_switch_tab(paint_studio::Studio &studio, int new_tab) {
    new_tab = (new_tab % 6 + 6) % 6;
    if (new_tab != g_ps_ui.active_tab) {
        g_ps_ui.active_tab = new_tab;
        g_ps_ui.focus_idx = 0;
        g_ps_ui.preview_suppressed = false;
        g_ps_ui.custom_picker_dirty = false;
        studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
        play(frontend::Sound::Move);
    }
}

std::string ps_upper_ascii(std::string s) {
    for (char &ch : s) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return s;
}

void ps_draw_focus_ring(ImDrawList *dl, const ImVec2 &mn, const ImVec2 &mx,
                        float rounding, float ui_scale, bool focused, bool selected, bool hovered) {
    if (!dl) return;
    if (focused) {
        const float pad = 2.0f * ui_scale;
        dl->AddRect(ImVec2(mn.x - pad, mn.y - pad), ImVec2(mx.x + pad, mx.y + pad),
                    IM_COL32(255, 255, 255, 240), rounding + pad, 0, std::max(1.5f, 1.5f * ui_scale));
        dl->AddRect(mn, mx, IM_COL32(242, 143, 36, 255), rounding, 0, std::max(2.0f, 2.2f * ui_scale));
    } else if (selected) {
        dl->AddRect(mn, mx, IM_COL32(255, 255, 255, 235), rounding, 0, std::max(1.5f, 1.8f * ui_scale));
    } else if (hovered) {
        dl->AddRect(mn, mx, IM_COL32(255, 220, 150, 210), rounding, 0, std::max(1.0f, 1.3f * ui_scale));
    }
}

bool ps_handle_key(int vk, bool down) {
    auto &studio = paint_studio::Studio::instance();
    if (!studio.is_open() || !down) return false;
    g_ps_ui.last_input_pad = false;
    if (g_context && ImGui::GetIO().WantTextInput && !(g_ctrl && (vk == 'S' || vk == 'Z' || vk == 'Y')) && vk != 0x1B) {
        return false;
    }

    if (g_ctrl && vk == 'S') {
        ps_save_current(studio);
        return true;
    }
    if (g_ctrl && vk == 'Z') {
        if (g_shift) {
            if (studio.redo()) {
                g_ps_ui.redo_steps = std::max(0, g_ps_ui.redo_steps - 1);
                g_ps_ui.undo_steps = std::min(static_cast<int>(paint_studio::Studio::kMaxUndoSteps), g_ps_ui.undo_steps + 1);
                ps_show_toast("Redo");
                play(frontend::Sound::Move);
            }
        } else {
            if (studio.undo()) {
                g_ps_ui.undo_steps = std::max(0, g_ps_ui.undo_steps - 1);
                g_ps_ui.redo_steps = std::min(static_cast<int>(paint_studio::Studio::kMaxUndoSteps), g_ps_ui.redo_steps + 1);
                ps_show_toast("Undo");
                play(frontend::Sound::Move);
            }
        }
        return true;
    }
    if (g_ctrl && vk == 'Y') {
        if (studio.redo()) {
            g_ps_ui.redo_steps = std::max(0, g_ps_ui.redo_steps - 1);
            g_ps_ui.undo_steps = std::min(static_cast<int>(paint_studio::Studio::kMaxUndoSteps), g_ps_ui.undo_steps + 1);
            ps_show_toast("Redo");
            play(frontend::Sound::Move);
        }
        return true;
    }
    if (vk == 0x1B) {  // Escape: cancel preview -> close modal -> close picker -> unhide HUD -> exit/confirm
        if (studio.preview_override_active()) {
            studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
            g_ps_ui.preview_suppressed = true;
            play(frontend::Sound::Back);
        } else if (g_ps_ui.exit_modal_open) {
            g_ps_ui.exit_modal_open = false;
            play(frontend::Sound::Back);
        } else if (g_ps_ui.custom_color_open) {
            g_ps_ui.custom_color_open = false;
            g_ps_ui.custom_picker_dirty = false;
            play(frontend::Sound::Back);
        } else if (studio.hud_hidden()) {
            studio.set_hud_hidden(false);
            play(frontend::Sound::Move);
        } else {
            ps_request_exit(studio);
        }
        return true;
    }
    if (g_ps_ui.exit_modal_open) {
        if (vk == 0x25 || vk == 'A') { g_ps_ui.exit_modal_focus = (g_ps_ui.exit_modal_focus + 2) % 3; play(frontend::Sound::Move); return true; }
        if (vk == 0x27 || vk == 'D') { g_ps_ui.exit_modal_focus = (g_ps_ui.exit_modal_focus + 1) % 3; play(frontend::Sound::Move); return true; }
        if (vk == 0x0D) {
            if (g_ps_ui.exit_modal_focus == 0) {
                g_ps_ui.exit_modal_open = false;
                studio.close(true);
                play(frontend::Sound::Select);
            } else if (g_ps_ui.exit_modal_focus == 1) {
                g_ps_ui.exit_modal_open = false;
                studio.close(false);
                play(frontend::Sound::Back);
            } else {
                g_ps_ui.exit_modal_open = false;
                play(frontend::Sound::Back);
            }
            return true;
        }
        return true;
    }
    if (vk == 'Q') {
        ps_switch_tab(studio, g_ps_ui.active_tab - 1);
        return true;
    }
    if (vk == 'E') {
        ps_switch_tab(studio, g_ps_ui.active_tab + 1);
        return true;
    }
    if (vk == 'C') {
        ps_cycle_camera(studio);
        return true;
    }
    if (vk >= '1' && vk <= '6') {
        g_ps_ui.free_orbit_active = false;
        studio.set_camera_preset(kPsCamCycle[vk - '1'], false);
        play(frontend::Sound::Move);
        return true;
    }
    if (vk == 'H') {
        studio.set_hud_hidden(!studio.hud_hidden());
        play(frontend::Sound::Move);
        return true;
    }
    if (vk == 'M') {
        g_ps_ui.vinyl_mirror = !g_ps_ui.vinyl_mirror;
        studio.set_symmetry(g_ps_ui.vinyl_mirror);
        ps_show_toast(g_ps_ui.vinyl_mirror ? "Mirror L-R: ON" : "Mirror L-R: OFF");
        play(frontend::Sound::Move);
        return true;
    }
    if (g_ps_ui.active_tab == 3) {  // Vinyl & Decal keyboard nudging
        constexpr float kNudge = 0.02f;
        if (vk == 'W' || vk == 0x26) { g_ps_ui.vinyl_v = std::clamp(g_ps_ui.vinyl_v - kNudge, 0.0f, 1.0f); return true; }
        if (vk == 'S' || vk == 0x28) { g_ps_ui.vinyl_v = std::clamp(g_ps_ui.vinyl_v + kNudge, 0.0f, 1.0f); return true; }
        if (vk == 'A' || vk == 0x25) { g_ps_ui.vinyl_u = std::clamp(g_ps_ui.vinyl_u - kNudge, 0.0f, 1.0f); return true; }
        if (vk == 'D' || vk == 0x27) { g_ps_ui.vinyl_u = std::clamp(g_ps_ui.vinyl_u + kNudge, 0.0f, 1.0f); return true; }
        if (vk == 0xDB) { g_ps_ui.vinyl_rot = std::max(-180.0f, g_ps_ui.vinyl_rot - 5.0f); return true; }  // '['
        if (vk == 0xDD) { g_ps_ui.vinyl_rot = std::min(180.0f, g_ps_ui.vinyl_rot + 5.0f); return true; }   // ']'
    }
    return false;
}

void draw_paint_studio_ui(int w, int h, float dt, ImDrawList *dl) {
    auto &studio = paint_studio::Studio::instance();
    if (!studio.is_open()) {
        g_ps_ui.was_open = false;
        return;
    }
    if (!g_ps_ui.was_open) {
        g_ps_ui.was_open = true;
        g_ps_ui.active_tab = 0;
        g_ps_ui.focus_idx = 0;
        g_ps_ui.custom_color_open = false;
        g_ps_ui.custom_picker_dirty = false;
        g_ps_ui.preview_suppressed = false;
        g_ps_ui.exit_modal_open = false;
        g_ps_ui.exit_modal_focus = 0;
        g_ps_ui.drag_from_viewport = false;
        g_ps_ui.orbiting = false;
        g_ps_ui.panning = false;
        g_ps_ui.last_mx = -1.0f;
        g_ps_ui.last_my = -1.0f;
        g_ps_ui.wheel_delta = 0.0f;
        g_ps_ui.prev_pad_btns = 0;
        g_ps_ui.vinyl_mirror = studio.symmetry();
        ps_sync_hex_buf(studio.color_rgba());
    }

    ps_sync_history_counts(studio);

    // Consume pending Live-Link ui.activate request once per frame.
    std::string activate_id;
    {
        std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
        activate_id.swap(g_pending_activate_id);
    }
    auto ps_activated = [&](const std::string &id) -> bool {
        if (!activate_id.empty() && activate_id == id) {
            activate_id.clear();
            return true;
        }
        return false;
    };

    std::vector<OverlayUiWidget> widgets;
    widgets.reserve(80);
    auto rec_item = [&](const std::string &id, const std::string &label, const char *role,
                        bool enabled = true, bool selected = false) {
        const ImVec2 mn = ImGui::GetItemRectMin();
        const ImVec2 mx = ImGui::GetItemRectMax();
        if (mx.x > mn.x && mx.y > mn.y) {
            widgets.push_back({id, label, role, mn.x, mn.y, mx.x - mn.x, mx.y - mn.y, enabled, selected});
        }
    };
    auto tooltip = [](const char *text) {
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort)) {
            ImGui::SetTooltip("%s", text);
        }
    };

    // Unified HiDPI scaling: crisp 720p through 5K (5120x2880) from single 96px baked font.
    const float ui_scale = std::clamp(std::min(static_cast<float>(w) / 1280.0f, static_cast<float>(h) / 720.0f), 0.75f, 4.0f);
    ImGuiIO &io = ImGui::GetIO();
    ImFont *ps_font = g_font_main ? g_font_main : ImGui::GetFont();
    const float base_font = (ps_font && ps_font->FontSize > 1.0f) ? ps_font->FontSize : std::max(1.0f, ImGui::GetFontSize());
    const float ps_font_px = 14.0f * ui_scale;
    const float ps_font_scale = std::clamp(ps_font_px / base_font, 0.08f, 3.0f);
    const float prev_font_global_scale = io.FontGlobalScale;
    io.FontGlobalScale = ps_font_scale;
    ImGui::PushFont(ps_font);

    // Poll mouse buttons (LMB/RMB/MMB)
    bool rmb = g_ps_ui.mouse_btn_ex[1];
    bool mmb = g_ps_ui.mouse_btn_ex[2];
#ifdef _WIN32
    rmb = rmb || ((GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0);
    mmb = mmb || ((GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0);
#endif
    const bool lmb = g_mouse_down || g_ps_ui.mouse_btn_ex[0];

    // Detect mouse activity to switch prompt glyphs cleanly.
    const float mdx = (g_ps_ui.last_mx >= 0.0f) ? (g_mx - g_ps_ui.last_mx) : 0.0f;
    const float mdy = (g_ps_ui.last_my >= 0.0f) ? (g_my - g_ps_ui.last_my) : 0.0f;
    const float move_dist = std::sqrt(mdx * mdx + mdy * mdy);
    if (move_dist > 3.0f || lmb || rmb || mmb || std::fabs(g_ps_ui.wheel_delta) > 1e-4f) {
        g_ps_ui.last_input_pad = false;
        if (move_dist > 3.0f) g_ps_ui.preview_suppressed = false;
    }
    g_ps_ui.last_mx = g_mx;
    g_ps_ui.last_my = g_my;

    // Build chassis-filtered stock livery list (reuses session_catalog::paints when ready).
    struct StockEntry { uint32_t vehicle_id; std::string label; };
    std::vector<StockEntry> stock_list;
    if (session_catalog::ready()) {
        std::string model_name;
        for (const auto &v : session_catalog::vehicles()) {
            if (v.number == studio.vehicle_id()) {
                model_name = v.name;
                break;
            }
        }
        if (!model_name.empty()) {
            const auto ids = session_catalog::paints(model_name);
            stock_list.reserve(ids.size());
            for (size_t i = 0; i < ids.size(); ++i) {
                stock_list.push_back({ids[i], "Stock #" + std::to_string(ids[i])});
            }
        }
    }
    if (stock_list.empty()) {
        const auto &sp = studio.stock_paints();
        stock_list.reserve(sp.size());
        for (const auto &s : sp) {
            stock_list.push_back({s.vehicle_id, s.label.empty() ? ("Stock #" + std::to_string(s.vehicle_id)) : s.label});
        }
    }

    // ---- Gamepad Port 0 Input (direct, zero reliance on ImGui nav hacks alone) ----
    HostPadState pad{};
    overlay_platform_pad(0, &pad);
    bool pad_accept = false;
    if (pad.connected) {
        auto axis = [](uint8_t raw) -> float {
            const int d = static_cast<int>(raw) - 128;
            if (std::abs(d) <= 16) return 0.0f;
            return static_cast<float>(d > 0 ? d - 16 : d + 16) / 112.0f;
        };
        const float rx = axis(pad.rx), ry = axis(pad.ry);
        const float lx = axis(pad.lx), ly = axis(pad.ly);
        const float l2 = (pad.buttons & PAD_L2) ? 1.0f : (pad.pressure[10] > 24 ? pad.pressure[10] / 255.0f : 0.0f);
        const float r2 = (pad.buttons & PAD_R2) ? 1.0f : (pad.pressure[11] > 24 ? pad.pressure[11] / 255.0f : 0.0f);
        const uint16_t btns = pad.buttons;
        const uint16_t pressed = static_cast<uint16_t>(btns & ~g_ps_ui.prev_pad_btns);
        g_ps_ui.prev_pad_btns = btns;

        if (btns != 0 || std::fabs(rx) > 0.02f || std::fabs(ry) > 0.02f ||
            std::fabs(lx) > 0.02f || std::fabs(ly) > 0.02f || l2 > 0.02f || r2 > 0.02f) {
            g_ps_ui.last_input_pad = true;
        }

        // Right stick orbits smoothly at all times; LT zooms out, RT zooms in.
        if (std::fabs(rx) > 0.01f || std::fabs(ry) > 0.01f) {
            studio.orbit_camera(rx * 2.4f * dt, ry * 1.8f * dt);
            g_ps_ui.free_orbit_active = true;
        }
        if (std::fabs(l2 - r2) > 0.01f) {
            studio.zoom_camera((l2 - r2) * 3.0f * dt);
        }

        // D-Pad + Left Stick directional navigation with 0.35s initial / 0.09s repeat.
        int dir_x = ((btns & PAD_RIGHT) ? 1 : 0) - ((btns & PAD_LEFT) ? 1 : 0);
        int dir_y = ((btns & PAD_DOWN) ? 1 : 0) - ((btns & PAD_UP) ? 1 : 0);
        if (dir_x == 0) dir_x = (lx > 0.45f ? 1 : (lx < -0.45f ? -1 : 0));
        if (dir_y == 0) dir_y = (ly > 0.45f ? 1 : (ly < -0.45f ? -1 : 0));
        int step_x = 0, step_y = 0;
        const uint64_t now_us = platform_time_us();
        if (dir_x != 0 || dir_y != 0) {
            if (dir_x != g_ps_ui.pad_rep_dir_x || dir_y != g_ps_ui.pad_rep_dir_y) {
                step_x = dir_x;
                step_y = dir_y;
                g_ps_ui.pad_rep_dir_x = dir_x;
                g_ps_ui.pad_rep_dir_y = dir_y;
                g_ps_ui.pad_rep_next_us = now_us + 350000ull;
            } else if (now_us >= g_ps_ui.pad_rep_next_us) {
                step_x = dir_x;
                step_y = dir_y;
                g_ps_ui.pad_rep_next_us = now_us + 90000ull;
            }
        } else {
            g_ps_ui.pad_rep_dir_x = 0;
            g_ps_ui.pad_rep_dir_y = 0;
        }
        if (step_x != 0 || step_y != 0) g_ps_ui.preview_suppressed = false;

        if (pressed & PAD_TRIANGLE) {
            ps_cycle_camera(studio);
        }
        if (pressed & PAD_START) {
            ps_save_current(studio);
        }
        if (pressed & PAD_CIRCLE) {
            if (studio.preview_override_active()) {
                studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
                g_ps_ui.preview_suppressed = true;
                play(frontend::Sound::Back);
            } else if (g_ps_ui.exit_modal_open) {
                g_ps_ui.exit_modal_open = false;
                play(frontend::Sound::Back);
            } else if (g_ps_ui.custom_color_open) {
                g_ps_ui.custom_color_open = false;
                g_ps_ui.custom_picker_dirty = false;
                play(frontend::Sound::Back);
            } else if (studio.hud_hidden()) {
                studio.set_hud_hidden(false);
                play(frontend::Sound::Move);
            } else {
                ps_request_exit(studio);
            }
        } else if (g_ps_ui.exit_modal_open) {
            if (step_x != 0) {
                g_ps_ui.exit_modal_focus = (g_ps_ui.exit_modal_focus + step_x + 3) % 3;
                play(frontend::Sound::Move);
            }
            if (pressed & PAD_CROSS) pad_accept = true;
        } else {
            if (pressed & PAD_L1) ps_switch_tab(studio, g_ps_ui.active_tab - 1);
            if (pressed & PAD_R1) ps_switch_tab(studio, g_ps_ui.active_tab + 1);
            if ((pressed & PAD_SQUARE) && g_ps_ui.active_tab == 0) {
                g_ps_ui.custom_color_open = !g_ps_ui.custom_color_open;
                play(frontend::Sound::Move);
            }
            if (step_x != 0 || step_y != 0) {
                if (g_ps_ui.active_tab == 0) {
                    const int row = g_ps_ui.focus_idx / 12;
                    const int col = g_ps_ui.focus_idx % 12;
                    const int n_col = (col + step_x + 12) % 12;
                    const int n_row = std::clamp(row + step_y, 0, 2);
                    g_ps_ui.focus_idx = n_row * 12 + n_col;
                    play(frontend::Sound::Move);
                } else if (g_ps_ui.active_tab == 1) {
                    g_ps_ui.focus_idx = (g_ps_ui.focus_idx + step_x + 6) % 6;
                    play(frontend::Sound::Move);
                } else if (g_ps_ui.active_tab == 2) {
                    const int stock_n = static_cast<int>(stock_list.size());
                    if (step_y > 0 && g_ps_ui.focus_idx < 5 && stock_n > 0) {
                        g_ps_ui.focus_idx = 5;
                    } else if (step_y < 0 && g_ps_ui.focus_idx >= 5) {
                        g_ps_ui.focus_idx = 0;
                    } else if (step_x != 0) {
                        if (g_ps_ui.focus_idx < 5) {
                            g_ps_ui.focus_idx = (g_ps_ui.focus_idx + step_x + 5) % 5;
                        } else if (stock_n > 0) {
                            const int s_idx = (g_ps_ui.focus_idx - 5 + step_x + stock_n) % stock_n;
                            g_ps_ui.focus_idx = 5 + s_idx;
                        }
                    }
                    play(frontend::Sound::Move);
                } else if (g_ps_ui.active_tab == 3) {
                    if (step_y > 0) g_ps_ui.focus_idx = 8;  // Stamp button
                    else if (step_y < 0 && g_ps_ui.focus_idx == 8) g_ps_ui.focus_idx = g_ps_ui.selected_decal;
                    else if (step_x != 0) {
                        g_ps_ui.focus_idx = (g_ps_ui.focus_idx == 8) ? 8 : ((g_ps_ui.focus_idx + step_x + 8) % 8);
                    }
                    play(frontend::Sound::Move);
                } else if (g_ps_ui.active_tab == 5) {
                    g_ps_ui.focus_idx = (g_ps_ui.focus_idx + step_x + 8) % 8;
                    play(frontend::Sound::Move);
                }
            }
            if (pressed & PAD_CROSS) pad_accept = true;
        }
    }

    // ---- Styling: Racing-Game Dark-Glass Palette ----
    const ImVec4 col_accent(0.95f, 0.56f, 0.14f, 1.0f);
    const ImVec4 col_accent_hi(1.00f, 0.67f, 0.28f, 1.0f);
    const ImVec4 col_save(0.14f, 0.66f, 0.36f, 0.96f);
    const ImVec4 col_save_hi(0.18f, 0.78f, 0.44f, 1.0f);
    const ImVec4 col_danger(0.72f, 0.20f, 0.20f, 0.94f);
    const ImVec4 col_danger_hi(0.85f, 0.25f, 0.25f, 1.0f);
    const ImVec4 col_amber_badge(0.95f, 0.68f, 0.16f, 1.0f);

    const ImVec2 win_pad(9.0f * ui_scale, 6.0f * ui_scale);
    const ImVec2 frame_pad(6.0f * ui_scale, 4.0f * ui_scale);
    const ImVec2 item_spacing(5.0f * ui_scale, 4.0f * ui_scale);
    const ImVec2 inner_spacing(4.0f * ui_scale, 4.0f * ui_scale);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f * ui_scale);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f * ui_scale);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 4.0f * ui_scale);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, std::max(1.0f, 0.7f * ui_scale));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, std::max(0.5f, 0.3f * ui_scale));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, win_pad);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, frame_pad);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, item_spacing);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemInnerSpacing, inner_spacing);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 9.0f * ui_scale);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 8.0f * ui_scale);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.058f, 0.072f, 0.88f));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.04f, 0.046f, 0.058f, 0.55f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.00f, 1.00f, 1.00f, 0.16f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.96f, 0.97f, 0.98f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(0.60f, 0.65f, 0.72f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.13f, 0.15f, 0.20f, 0.90f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.95f, 0.56f, 0.14f, 0.78f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, col_accent_hi);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.10f, 0.12f, 0.16f, 0.92f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.16f, 0.19f, 0.24f, 0.95f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, col_accent);
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, col_accent_hi);
    ImGui::PushStyleColor(ImGuiCol_CheckMark, col_accent_hi);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.06f, 0.07f, 0.09f, 0.96f));

    // Curated 36-swatch automotive & derby color palette (3 neat rows x 12 columns)
    static constexpr struct { uint32_t rgba; const char *name; } kSwatches[36] = {
        // Row 1: Classics & Racing
        {0xF8FAFCFFu, "Crisp White"},   {0xEDE9E0FFu, "Pearl Ivory"},   {0xC8CDD3FFu, "Silver"},        {0x94A3B8FFu, "Slate Gray"},
        {0x475569FFu, "Gunmetal"},      {0x141619FFu, "Carbon Black"},  {0x991B1BFFu, "Deep Crimson"},  {0xDC2626FFu, "Race Red"},
        {0xEF4444FFu, "Viper Red"},     {0xEA580CFFu, "Sunset Orange"}, {0xF97316FFu, "Ember Orange"},  {0xFACC15FFu, "Signal Yellow"},
        // Row 2: Metallics & Vivid
        {0xD4AF37FFu, "Gold"},          {0xA16207FFu, "Bronze"},        {0xB45309FFu, "Copper"},        {0xE7D3B0FFu, "Champagne"},
        {0x84CC16FFu, "Track Lime"},    {0x22C55EFFu, "Acid Green"},    {0x10B981FFu, "Emerald"},       {0x14532DFFu, "British Green"},
        {0x0D9488FFu, "Teal"},          {0x0EA5E9FFu, "Ice Blue"},      {0x2563EBFFu, "Cobalt Blue"},   {0x1D4ED8FFu, "Royal Blue"},
        // Row 3: Deep & Derby
        {0x1E293BFFu, "Midnight Navy"}, {0x3B5998FFu, "Steel Blue"},    {0x4338CAFFu, "Indigo"},        {0x7C3AEDFFu, "Ultraviolet"},
        {0x701A75FFu, "Plum"},          {0xDB2777FFu, "Hot Pink"},      {0x6B1224FFu, "Burgundy"},      {0x8B3A2BFFu, "Oxide Rust"},
        {0xC2A679FFu, "Desert Tan"},    {0x556B2FFFu, "Olive Drab"},    {0x2E3238FFu, "Charcoal"},      {0x6B7280FFu, "Primer Gray"},
    };
    static constexpr struct { paint_studio::FinishKind kind; const char *id; const char *label; const char *desc; } kFinishes[6] = {
        {paint_studio::FinishKind::Solid,    "ps_finish_solid",    "Gloss",            "High-gloss clear enamel"},
        {paint_studio::FinishKind::Metallic, "ps_finish_metallic", "Metallic",         "Flake metallic sheen"},
        {paint_studio::FinishKind::Matte,    "ps_finish_matte",    "Matte",            "Flat stealth finish"},
        {paint_studio::FinishKind::Pearl,    "ps_finish_pearl",    "Pearl",            "Flip-flop pearl luster"},
        {paint_studio::FinishKind::Chrome,   "ps_finish_chrome",   "Chrome",           "Mirror-polish metal"},
        {paint_studio::FinishKind::Rust,     "ps_finish_rust",     "Rust / Weathered", "Raw derby patina"},
    };
    static constexpr struct { const char *id; const char *preset; const char *label; } kPresets[5] = {
        {"ps_preset_racing_stripes", "racing_stripes", "Racing Stripes"},
        {"ps_preset_two_tone",       "two_tone",       "Two-Tone"},
        {"ps_preset_side_stripes",   "side_stripes",   "Side Stripes"},
        {"ps_preset_m3_gtr",         "m3_gtr",         "M3 GTR Style"},
        {"ps_preset_reset_stock",    "reset_stock",    "Reset to Stock"},
    };
    static constexpr struct { const char *id; const char *shape; const char *label; float dw; float dh; } kVinyls[8] = {
        {"ps_vinyl_racing_stripe", "stripe",       "Racing Stripe", 0.14f, 0.85f},
        {"ps_vinyl_side_stripe",   "slant_stripe", "Side Stripe",   0.55f, 0.12f},
        {"ps_vinyl_hood_stripe",   "hood_vent",    "Hood Stripe",   0.26f, 0.28f},
        {"ps_vinyl_number_box",    "number_plate", "Number Box",    0.22f, 0.22f},
        {"ps_vinyl_circle",        "circle",       "Circle",        0.20f, 0.20f},
        {"ps_vinyl_star",          "star",         "Star",          0.20f, 0.20f},
        {"ps_vinyl_chevron",       "chevron",      "Chevron",       0.24f, 0.18f},
        {"ps_vinyl_checkers",      "checkers",     "Checkers",      0.28f, 0.16f},
    };
    static constexpr const char *kTabIds[6] = {
        "ps_tab_paint", "ps_tab_finish", "ps_tab_presets", "ps_tab_vinyls", "ps_tab_layers", "ps_tab_file"
    };
    static constexpr const char *kTabLabels[6] = {
        "BASE PAINT", "FINISH", "PRESETS & STOCK", "VINYLS & DECALS", "LAYERS", "SAVE / FILE"
    };

    // Allow Live-Link ui.activate to jump straight to any tab.
    for (int t = 0; t < 6; ++t) {
        if (ps_activated(kTabIds[t])) ps_switch_tab(studio, t);
    }

    const float margin = 8.0f * ui_scale;
    const float frame_h = ImGui::GetFrameHeight();
    const float top_h = std::clamp(static_cast<float>(h) * 0.058f, frame_h + 2.0f * win_pad.y, static_cast<float>(h) * 0.072f);
    const char *prompt_text = g_ps_ui.last_input_pad
        ? "[D-Pad/LS] Navigate   [A] Apply   [B] Back   [LB/RB] Tab   [RS] Orbit   [LT/RT] Zoom   [Y] Camera   [Start] Save"
        : "[Click] Apply   [LMB/RMB Drag] Orbit   [Wheel] Zoom   [Q/E] Tab   [C] Camera   [Ctrl+Z/Y] Undo/Redo   [Esc] Exit";
    const float prompt_px = 12.5f * ui_scale;
    const ImVec2 prompt_sz = ps_font->CalcTextSizeA(prompt_px, static_cast<float>(w) * 0.94f, 0.0f, prompt_text);
    const float prompt_h = std::max(22.0f * ui_scale, prompt_sz.y + 6.0f * ui_scale);
    // Keep total vertical HUD budget <= ~25% so >=75% center hero car stays completely unobstructed.
    const float dock_h = std::clamp(static_cast<float>(h) * 0.168f, 118.0f * ui_scale, static_cast<float>(h) * 0.21f);
    const float prompt_y = static_cast<float>(h) - prompt_h - margin * 0.7f;
    const float dock_y = prompt_y - dock_h - margin * 0.7f;

    g_ps_ui.last_top_bar_bottom = 0.0f;
    g_ps_ui.last_right_inset = 0.0f;
    bool preview_this_frame = false;

    if (studio.hud_hidden()) {
        ImGui::SetNextWindowPos(ImVec2(margin, margin), ImGuiCond_Always);
        if (ImGui::Begin("##PaintStudioUnhide", nullptr,
                         ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize |
                             ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings)) {
            if (ImGui::Button("Show UI [H]") || ps_activated("ps_show_hud")) {
                studio.set_hud_hidden(false);
                play(frontend::Sound::Move);
            }
            rec_item("ps_show_hud", "Show UI", "button", true, false);
        }
        ImGui::End();
    } else {
        // ---- 1. Top Bar (~5.8% H): Title + 6 Horizontal Category Tabs + Right Actions ----
        const float top_w = static_cast<float>(w) - 2.0f * margin;
        ImGui::SetNextWindowPos(ImVec2(margin, margin), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(top_w, top_h), ImGuiCond_Always);
        if (ImGui::Begin("##PaintStudioTopBar", nullptr,
                         ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings)) {
            // Dynamically compute a tight font scale if needed so all 6 tabs fit cleanly even at 1280x720.
            const std::string car_upper = ps_upper_ascii(studio.car_stem().empty() ? "CAR" : studio.car_stem());
            const std::string cam_lbl = std::string("Cam: ") + kPsCamCycleNames[ps_cam_cycle_index(studio.active_preset())];
            const char *prev_badge = g_ps_ui.last_input_pad ? "[LB]" : "[Q]";
            const char *next_badge = g_ps_ui.last_input_pad ? "[RB]" : "[E]";
            const float pad_x = 4.5f * ui_scale;
            const float gap_x = 4.0f * ui_scale;
            const float est_left = ImGui::CalcTextSize("PAINT SHOP").x + ImGui::CalcTextSize(car_upper.c_str()).x +
                                   (studio.is_dirty() ? ImGui::CalcTextSize("UNSAVED").x + 12.0f * ui_scale : 0.0f) + 20.0f * ui_scale;
            float est_tabs = ImGui::CalcTextSize(prev_badge).x + ImGui::CalcTextSize(next_badge).x + 2.0f * gap_x;
            for (int t = 0; t < 6; ++t) est_tabs += ImGui::CalcTextSize(kTabLabels[t]).x + 2.0f * pad_x + gap_x;
            const float est_right = ImGui::CalcTextSize("Undo").x + ImGui::CalcTextSize("Redo").x +
                                    ImGui::CalcTextSize(cam_lbl.c_str()).x + ImGui::CalcTextSize("Save & Apply").x +
                                    ImGui::CalcTextSize("Exit").x + 10.0f * pad_x + 4.0f * gap_x + 12.0f * ui_scale;
            const float avail_top = top_w - 2.0f * win_pad.x;
            const float need_top = est_left + est_tabs + est_right + 16.0f * ui_scale;
            if (need_top > avail_top && need_top > 1.0f) {
                ImGui::SetWindowFontScale(std::clamp(avail_top / need_top, 0.72f, 1.0f));
            } else {
                ImGui::SetWindowFontScale(1.0f);
            }
            const float eff_pad_x = (need_top > avail_top) ? 3.0f * ui_scale : pad_x;
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(eff_pad_x, frame_pad.y));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(gap_x, 0.0f));

            const float cy = (top_h - 2.0f * win_pad.y - ImGui::GetFrameHeight()) * 0.5f;
            if (cy > 0.0f) ImGui::SetCursorPosY(win_pad.y + cy);

            // Left: PAINT SHOP + uppercase car stem + amber UNSAVED badge
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(col_accent_hi, "PAINT SHOP");
            ImGui::SameLine(0.0f, gap_x * 1.4f);
            ImGui::TextUnformatted(car_upper.c_str());
            if (studio.is_dirty()) {
                ImGui::SameLine(0.0f, gap_x * 1.6f);
                ImVec2 bp = ImGui::GetCursorScreenPos();
                const char *dirty_txt = "UNSAVED";
                ImVec2 dsz = ImGui::CalcTextSize(dirty_txt);
                float bx0 = bp.x, by0 = bp.y + 1.0f * ui_scale;
                float bx1 = bx0 + dsz.x + 8.0f * ui_scale, by1 = by0 + ImGui::GetFrameHeight() - 2.0f * ui_scale;
                ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(bx0, by0), ImVec2(bx1, by1),
                                                          IM_COL32(235, 160, 28, 56), 4.0f * ui_scale);
                ImGui::GetWindowDrawList()->AddRect(ImVec2(bx0, by0), ImVec2(bx1, by1),
                                                    IM_COL32(245, 175, 42, 220), 4.0f * ui_scale, 0, 1.0f);
                ImGui::GetWindowDrawList()->AddText(ImVec2(bx0 + 4.0f * ui_scale, by0 + (by1 - by0 - dsz.y) * 0.5f),
                                                    IM_COL32(252, 200, 72, 255), dirty_txt);
                ImGui::Dummy(ImVec2(bx1 - bx0, ImGui::GetFrameHeight()));
            }

            // Compute exact centered tabs start X
            float tabs_w = ImGui::CalcTextSize(prev_badge).x + ImGui::CalcTextSize(next_badge).x + 2.0f * gap_x;
            for (int t = 0; t < 6; ++t) tabs_w += ImGui::CalcTextSize(kTabLabels[t]).x + 2.0f * eff_pad_x + gap_x;
            const float right_w = ImGui::CalcTextSize("Undo").x + ImGui::CalcTextSize("Redo").x +
                                  ImGui::CalcTextSize(cam_lbl.c_str()).x + ImGui::CalcTextSize("Save & Apply").x +
                                  ImGui::CalcTextSize("Exit").x + 10.0f * eff_pad_x + 4.0f * gap_x + 8.0f * ui_scale;
            const float left_end = ImGui::GetCursorPosX() + gap_x * 2.0f;
            const float right_start = ImGui::GetWindowWidth() - win_pad.x - right_w;
            const float tabs_x = std::clamp((ImGui::GetWindowWidth() - tabs_w) * 0.5f, left_end,
                                            std::max(left_end, right_start - tabs_w - gap_x * 2.0f));
            ImGui::SameLine(tabs_x);
            ImGui::AlignTextToFramePadding();
            ImGui::TextDisabled("%s", prev_badge);
            ImGui::SameLine(0.0f, gap_x);
            for (int t = 0; t < 6; ++t) {
                const bool active = (g_ps_ui.active_tab == t);
                if (active) ImGui::PushStyleColor(ImGuiCol_Button, col_accent);
                if (ImGui::Button(kTabLabels[t])) {
                    ps_switch_tab(studio, t);
                }
                if (active) ImGui::PopStyleColor();
                rec_item(kTabIds[t], kTabLabels[t], "tab", true, active);
                ImGui::SameLine(0.0f, gap_x);
            }
            ImGui::AlignTextToFramePadding();
            ImGui::TextDisabled("%s", next_badge);

            // Right: Undo | Redo | Cam: <name> | Save & Apply (green) | Exit (red)
            ImGui::SameLine(std::max(ImGui::GetCursorPosX() + gap_x * 2.0f, right_start));
            ImGui::BeginDisabled(!studio.can_undo());
            if (ImGui::Button("Undo") || (studio.can_undo() && ps_activated("ps_undo"))) {
                if (studio.undo()) {
                    g_ps_ui.undo_steps = std::max(0, g_ps_ui.undo_steps - 1);
                    g_ps_ui.redo_steps = std::min(static_cast<int>(paint_studio::Studio::kMaxUndoSteps), g_ps_ui.redo_steps + 1);
                    play(frontend::Sound::Move);
                }
            }
            rec_item("ps_undo", "Undo", "button", studio.can_undo(), false);
            ImGui::EndDisabled();
            tooltip("Undo (Ctrl+Z)");
            ImGui::SameLine(0.0f, gap_x);

            ImGui::BeginDisabled(!studio.can_redo());
            if (ImGui::Button("Redo") || (studio.can_redo() && ps_activated("ps_redo"))) {
                if (studio.redo()) {
                    g_ps_ui.redo_steps = std::max(0, g_ps_ui.redo_steps - 1);
                    g_ps_ui.undo_steps = std::min(static_cast<int>(paint_studio::Studio::kMaxUndoSteps), g_ps_ui.undo_steps + 1);
                    play(frontend::Sound::Move);
                }
            }
            rec_item("ps_redo", "Redo", "button", studio.can_redo(), false);
            ImGui::EndDisabled();
            tooltip("Redo (Ctrl+Y)");
            ImGui::SameLine(0.0f, gap_x);

            if (ImGui::Button(cam_lbl.c_str()) || ps_activated("ps_cam_cycle")) {
                ps_cycle_camera(studio);
            }
            rec_item("ps_cam_cycle", cam_lbl, "button", true, false);
            tooltip("Cycle Camera Angle (Y / C)");
            ImGui::SameLine(0.0f, gap_x);

            ImGui::PushStyleColor(ImGuiCol_Button, col_save);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_save_hi);
            if (ImGui::Button("Save & Apply") || ps_activated("ps_save")) {
                ps_save_current(studio);
            }
            ImGui::PopStyleColor(2);
            rec_item("ps_save", "Save & Apply", "button", true, false);
            tooltip("Save & Apply to Career Car (Start / Ctrl+S)");
            ImGui::SameLine(0.0f, gap_x);

            ImGui::PushStyleColor(ImGuiCol_Button, col_danger);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_danger_hi);
            if (ImGui::Button("Exit") || ps_activated("ps_exit")) {
                ps_request_exit(studio);
            }
            ImGui::PopStyleColor(2);
            rec_item("ps_exit", "Exit", "button", true, false);
            tooltip("Exit Paint Shop (B / Esc)");

            ImGui::PopStyleVar(2);
            ImGui::SetWindowFontScale(1.0f);
        }
        ImGui::End();
        g_ps_ui.last_top_bar_bottom = margin + top_h;

        // ---- 2. Bottom Compact Dock (~16.8% H, edge-anchored above prompt bar) ----
        ImGui::SetNextWindowPos(ImVec2(margin, dock_y), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(w) - 2.0f * margin, dock_h), ImGuiCond_Always);
        if (ImGui::Begin("##PaintStudioBottomDock", nullptr,
                         ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings)) {
            ImDrawList *wdl = ImGui::GetWindowDrawList();
            const float avail_w = ImGui::GetContentRegionAvail().x;
            const float avail_h = ImGui::GetContentRegionAvail().y;

            if (g_ps_ui.active_tab == 0) {
                // ---- TAB 0: BASE PAINT (36-swatch 3x12 grid + Live Preview + Custom Color Toggle) ----
                const uint32_t cur_rgba = studio.color_rgba();
                const paint_studio::FinishKind cur_finish = studio.active_finish();
                const float side_w = g_ps_ui.custom_color_open
                                         ? std::clamp(avail_w * 0.34f, 240.0f * ui_scale, 420.0f * ui_scale)
                                         : std::clamp(avail_w * 0.16f, 148.0f * ui_scale, 230.0f * ui_scale);
                const float grid_w = std::max(240.0f * ui_scale, avail_w - side_w - item_spacing.x * 2.0f);
                const float sw_gap = 4.0f * ui_scale;
                const float sw_w = std::max(14.0f * ui_scale, std::floor((grid_w - 11.0f * sw_gap) / 12.0f));
                const float sw_h = std::max(16.0f * ui_scale, std::floor((avail_h - 2.0f * sw_gap - 2.0f * ui_scale) / 3.0f));

                if (ImGui::BeginChild("##BasePaintGrid", ImVec2(grid_w, avail_h), false, ImGuiWindowFlags_NoScrollbar)) {
                    ImDrawList *gdl = ImGui::GetWindowDrawList();
                    int hovered_idx = -1;
                    for (int i = 0; i < 36; ++i) {
                        if (i % 12 != 0) ImGui::SameLine(0.0f, sw_gap);
                        const uint32_t sc = kSwatches[i].rgba;
                        const ImVec4 sv(paint_studio::rgba_r(sc) / 255.0f,
                                        paint_studio::rgba_g(sc) / 255.0f,
                                        paint_studio::rgba_b(sc) / 255.0f, 1.0f);
                        ImGui::PushID(i);
                        const bool clicked = ImGui::ColorButton("##sw", sv,
                                                                ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoBorder,
                                                                ImVec2(sw_w, sw_h));
                        const bool hovered = ImGui::IsItemHovered();
                        const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == i);
                        const bool selected = (cur_rgba == sc);
                        ps_draw_focus_ring(gdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                           4.0f * ui_scale, ui_scale, focused, selected, hovered);
                        rec_item("ps_swatch_" + std::to_string(i), kSwatches[i].name, "swatch", true, selected);
                        tooltip(kSwatches[i].name);
                        if (hovered) {
                            hovered_idx = i;
                            g_ps_ui.preview_suppressed = false;
                        }
                        const bool triggered = clicked || (focused && pad_accept) || ps_activated("ps_swatch_" + std::to_string(i));
                        if (triggered) {
                            studio.set_preview_override(false, sc, cur_finish);
                            studio.set_color_rgba(sc);
                            studio.fill_whole_car(sc, cur_finish);
                            ps_record_edit(studio);
                            ps_sync_hex_buf(sc);
                            g_ps_ui.custom_picker_dirty = false;
                            g_ps_ui.preview_suppressed = false;
                            ps_show_toast(std::string("Applied: ") + kSwatches[i].name);
                            play(frontend::Sound::Select);
                        }
                        ImGui::PopID();
                    }
                    // Instant live 3D preview for hovered or gamepad-focused swatch
                    const int pv_idx = (hovered_idx >= 0) ? hovered_idx
                                     : ((g_ps_ui.last_input_pad && !g_ps_ui.preview_suppressed && !g_ps_ui.exit_modal_open &&
                                         g_ps_ui.focus_idx >= 0 && g_ps_ui.focus_idx < 36) ? g_ps_ui.focus_idx : -1);
                    if (pv_idx >= 0 && !g_ps_ui.custom_picker_dirty) {
                        studio.set_preview_override(true, kSwatches[pv_idx].rgba, cur_finish);
                        preview_this_frame = true;
                    }
                }
                ImGui::EndChild();

                ImGui::SameLine(0.0f, item_spacing.x * 2.0f);
                if (ImGui::BeginChild("##BasePaintSide", ImVec2(side_w, avail_h), false, ImGuiWindowFlags_NoScrollbar)) {
                    if (cur_rgba != g_ps_ui.last_hex_rgba && !ImGui::IsAnyItemActive()) {
                        ps_sync_hex_buf(cur_rgba);
                    }
                    const ImVec4 cv(paint_studio::rgba_r(cur_rgba) / 255.0f,
                                    paint_studio::rgba_g(cur_rgba) / 255.0f,
                                    paint_studio::rgba_b(cur_rgba) / 255.0f, 1.0f);
                    const char *toggle_lbl = g_ps_ui.last_input_pad ? "Custom Color [X]" : "Custom Color";
                    if (!g_ps_ui.custom_color_open) {
                        ImGui::ColorButton("##cur_chip", cv, ImGuiColorEditFlags_NoTooltip, ImVec2(ImGui::GetContentRegionAvail().x, avail_h * 0.42f));
                        ImGui::TextDisabled("%s", g_ps_ui.hex_buf);
                        if (ImGui::Button(toggle_lbl, ImVec2(-1.0f, std::max(frame_h, avail_h * 0.30f))) ||
                            ps_activated("ps_custom_color_toggle")) {
                            g_ps_ui.custom_color_open = true;
                            play(frontend::Sound::Move);
                        }
                        rec_item("ps_custom_color_toggle", "Custom Color", "toggle", true, false);
                    } else {
                        // Compact inline HSV/RGB ColorPicker + Hex input right alongside the grid
                        float col[3] = {cv.x, cv.y, cv.z};
                        const float picker_w = std::max(110.0f * ui_scale, ImGui::GetContentRegionAvail().x * 0.50f);
                        if (ImGui::BeginChild("##CustomPickerLeft", ImVec2(picker_w, avail_h), false, ImGuiWindowFlags_NoScrollbar)) {
                            ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
                            const bool edited = ImGui::ColorEdit3("##hsv_rgb", col,
                                                                  ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoSidePreview |
                                                                      ImGuiColorEditFlags_InputRGB | ImGuiColorEditFlags_DisplayHSV);
                            if (edited) {
                                const uint32_t nr = paint_studio::make_rgba(
                                    static_cast<uint8_t>(std::clamp(col[0] * 255.0f, 0.0f, 255.0f)),
                                    static_cast<uint8_t>(std::clamp(col[1] * 255.0f, 0.0f, 255.0f)),
                                    static_cast<uint8_t>(std::clamp(col[2] * 255.0f, 0.0f, 255.0f)), 255u);
                                studio.set_color_rgba(nr);
                                studio.set_preview_override(true, nr, cur_finish);
                                ps_sync_hex_buf(nr);
                                g_ps_ui.custom_picker_dirty = true;
                                preview_this_frame = true;
                            }
                            if (ImGui::IsItemDeactivatedAfterEdit()) {
                                studio.set_preview_override(false, studio.color_rgba(), cur_finish);
                                studio.fill_whole_car(studio.color_rgba(), cur_finish);
                                ps_record_edit(studio);
                                g_ps_ui.custom_picker_dirty = false;
                                play(frontend::Sound::Select);
                            }
                            ImGui::AlignTextToFramePadding();
                            ImGui::TextUnformatted("Hex");
                            ImGui::SameLine(0.0f, item_spacing.x);
                            ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
                            if (ImGui::InputText("##ps_hex", g_ps_ui.hex_buf, sizeof(g_ps_ui.hex_buf),
                                                 ImGuiInputTextFlags_CharsNoBlank | ImGuiInputTextFlags_EnterReturnsTrue)) {
                                uint32_t parsed = 0;
                                if (ps_parse_hex_rgb(g_ps_ui.hex_buf, parsed)) {
                                    studio.set_preview_override(false, parsed, cur_finish);
                                    studio.set_color_rgba(parsed);
                                    studio.fill_whole_car(parsed, cur_finish);
                                    ps_record_edit(studio);
                                    g_ps_ui.last_hex_rgba = parsed;
                                    g_ps_ui.custom_picker_dirty = false;
                                    play(frontend::Sound::Select);
                                }
                            }
                            rec_item("ps_hex_input", "Hex Color", "control", true, false);
                        }
                        ImGui::EndChild();
                        ImGui::SameLine(0.0f, item_spacing.x);
                        if (ImGui::BeginChild("##CustomPickerRight", ImVec2(0.0f, avail_h), false, ImGuiWindowFlags_NoScrollbar)) {
                            ImGui::PushStyleColor(ImGuiCol_Button, col_accent);
                            if (ImGui::Button("Apply", ImVec2(-1.0f, frame_h)) || ps_activated("ps_custom_apply")) {
                                studio.set_preview_override(false, studio.color_rgba(), cur_finish);
                                studio.fill_whole_car(studio.color_rgba(), cur_finish);
                                ps_record_edit(studio);
                                g_ps_ui.custom_picker_dirty = false;
                                play(frontend::Sound::Select);
                            }
                            ImGui::PopStyleColor();
                            rec_item("ps_custom_apply", "Apply Custom Color", "button", true, false);
                            if (ImGui::Button(toggle_lbl, ImVec2(-1.0f, frame_h)) || ps_activated("ps_custom_color_toggle")) {
                                g_ps_ui.custom_color_open = false;
                                g_ps_ui.custom_picker_dirty = false;
                                studio.set_preview_override(false, studio.color_rgba(), cur_finish);
                                play(frontend::Sound::Move);
                            }
                            rec_item("ps_custom_color_toggle", "Close Custom Color", "toggle", true, true);
                        }
                        ImGui::EndChild();
                    }
                }
                ImGui::EndChild();
            } else if (g_ps_ui.active_tab == 1) {
                // ---- TAB 1: FINISH (6 horizontal finish cards with live preview) ----
                const uint32_t cur_color = studio.color_rgba();
                const float gap = 8.0f * ui_scale;
                const float card_w = std::max(80.0f * ui_scale, (avail_w - 5.0f * gap) / 6.0f);
                const float card_h = avail_h - 2.0f * ui_scale;
                int hovered_f = -1;
                for (int f = 0; f < 6; ++f) {
                    if (f > 0) ImGui::SameLine(0.0f, gap);
                    const bool sel = (studio.active_finish() == kFinishes[f].kind);
                    const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == f);
                    const ImVec2 pos = ImGui::GetCursorScreenPos();
                    ImGui::PushID(f);
                    const bool clicked = ImGui::InvisibleButton("##fin_card", ImVec2(card_w, card_h));
                    const bool hovered = ImGui::IsItemHovered();
                    const ImVec2 mn = ImGui::GetItemRectMin();
                    const ImVec2 mx = ImGui::GetItemRectMax();
                    wdl->AddRectFilled(mn, mx, sel ? IM_COL32(46, 36, 20, 232) : IM_COL32(24, 28, 36, 224), 7.0f * ui_scale);
                    ps_draw_focus_ring(wdl, mn, mx, 7.0f * ui_scale, ui_scale, focused, sel, hovered);

                    // Mini tinted finish preview disc
                    const float cr = std::min(card_h * 0.28f, card_w * 0.20f);
                    const ImVec2 cc(pos.x + cr + 10.0f * ui_scale, pos.y + card_h * 0.50f);
                    const ImU32 base_c = IM_COL32(paint_studio::rgba_r(cur_color), paint_studio::rgba_g(cur_color), paint_studio::rgba_b(cur_color), 255);
                    wdl->AddCircleFilled(cc, cr, base_c, 28);
                    if (kFinishes[f].kind == paint_studio::FinishKind::Solid) {
                        wdl->AddCircleFilled(ImVec2(cc.x - cr * 0.3f, cc.y - cr * 0.3f), cr * 0.32f, IM_COL32(255, 255, 255, 190), 16);
                    } else if (kFinishes[f].kind == paint_studio::FinishKind::Metallic) {
                        wdl->AddCircleFilled(ImVec2(cc.x - cr * 0.2f, cc.y - cr * 0.2f), cr * 0.48f, IM_COL32(255, 255, 255, 85), 20);
                    } else if (kFinishes[f].kind == paint_studio::FinishKind::Chrome) {
                        wdl->AddCircleFilled(cc, cr * 0.92f, IM_COL32(210, 222, 235, 215), 28);
                        wdl->AddRectFilled(ImVec2(cc.x - cr * 0.7f, cc.y - cr * 0.12f), ImVec2(cc.x + cr * 0.7f, cc.y + cr * 0.18f), IM_COL32(60, 70, 88, 130));
                    } else if (kFinishes[f].kind == paint_studio::FinishKind::Pearl) {
                        wdl->AddCircleFilled(ImVec2(cc.x + cr * 0.22f, cc.y - cr * 0.18f), cr * 0.45f, IM_COL32(255, 190, 240, 120), 20);
                    } else if (kFinishes[f].kind == paint_studio::FinishKind::Rust) {
                        wdl->AddCircleFilled(ImVec2(cc.x + cr * 0.15f, cc.y + cr * 0.2f), cr * 0.55f, IM_COL32(138, 60, 28, 175), 16);
                    }
                    wdl->AddCircle(cc, cr, IM_COL32(255, 255, 255, 70), 28, 1.2f);

                    const float tx = cc.x + cr + 10.0f * ui_scale;
                    wdl->AddText(ps_font, 14.0f * ui_scale, ImVec2(tx, pos.y + card_h * 0.26f),
                                 sel ? IM_COL32(255, 198, 92, 255) : IM_COL32(246, 248, 252, 255), kFinishes[f].label);
                    wdl->AddText(ps_font, 11.0f * ui_scale, ImVec2(tx, pos.y + card_h * 0.54f),
                                 IM_COL32(170, 180, 196, 220), kFinishes[f].desc);
                    rec_item(kFinishes[f].id, kFinishes[f].label, "pill", true, sel);
                    if (hovered) {
                        hovered_f = f;
                        g_ps_ui.preview_suppressed = false;
                    }
                    if (clicked || (focused && pad_accept) || ps_activated(kFinishes[f].id)) {
                        studio.set_preview_override(false, cur_color, kFinishes[f].kind);
                        studio.set_active_finish(kFinishes[f].kind);
                        studio.fill_whole_car(cur_color, kFinishes[f].kind);
                        ps_record_edit(studio);
                        g_ps_ui.preview_suppressed = false;
                        ps_show_toast(std::string("Finish: ") + kFinishes[f].label);
                        play(frontend::Sound::Select);
                    }
                    ImGui::PopID();
                }
                const int pv_f = (hovered_f >= 0) ? hovered_f
                               : ((g_ps_ui.last_input_pad && !g_ps_ui.preview_suppressed && !g_ps_ui.exit_modal_open &&
                                   g_ps_ui.focus_idx >= 0 && g_ps_ui.focus_idx < 6) ? g_ps_ui.focus_idx : -1);
                if (pv_f >= 0) {
                    studio.set_preview_override(true, cur_color, kFinishes[pv_f].kind);
                    preview_this_frame = true;
                }
            } else if (g_ps_ui.active_tab == 2) {
                // ---- TAB 2: PRESETS & STOCK (Row 1: 5 racing presets, Row 2: scrollable stock liveries) ----
                const float row_h = std::max(frame_h, (avail_h - item_spacing.y * 2.0f) * 0.44f);
                const float pw = std::max(80.0f * ui_scale, (avail_w - 4.0f * item_spacing.x) / 5.0f);
                for (int i = 0; i < 5; ++i) {
                    if (i > 0) ImGui::SameLine(0.0f, item_spacing.x);
                    const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == i);
                    if (i == 4) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.32f, 0.22f, 0.22f, 0.92f));
                    const bool clicked = ImGui::Button(kPresets[i].label, ImVec2(pw, row_h));
                    if (i == 4) ImGui::PopStyleColor();
                    ps_draw_focus_ring(wdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                       4.0f * ui_scale, ui_scale, focused, false, ImGui::IsItemHovered());
                    rec_item(kPresets[i].id, kPresets[i].label, "button", true, false);
                    if (clicked || (focused && pad_accept) || ps_activated(kPresets[i].id)) {
                        if (studio.apply_racing_preset(kPresets[i].preset)) {
                            ps_record_edit(studio);
                            ps_show_toast(std::string("Preset: ") + kPresets[i].label);
                            play(frontend::Sound::Select);
                        } else {
                            ps_show_toast("Preset unavailable");
                            play(frontend::Sound::Error);
                        }
                    }
                }
                ImGui::Spacing();
                if (ImGui::BeginChild("##StockLiveryRow", ImVec2(avail_w, std::max(frame_h + 6.0f * ui_scale, avail_h - row_h - item_spacing.y * 2.0f)),
                                      false, ImGuiWindowFlags_HorizontalScrollbar)) {
                    ImDrawList *sdl = ImGui::GetWindowDrawList();
                    if (stock_list.empty()) {
                        ImGui::AlignTextToFramePadding();
                        ImGui::TextDisabled("No stock liveries indexed for this chassis.");
                    } else {
                        for (size_t i = 0; i < stock_list.size(); ++i) {
                            if (i > 0) ImGui::SameLine(0.0f, item_spacing.x);
                            const int fidx = 5 + static_cast<int>(i);
                            const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == fidx);
                            const std::string sid = "ps_stock_" + std::to_string(stock_list[i].vehicle_id);
                            ImGui::PushID(static_cast<int>(i));
                            const bool clicked = ImGui::Button(stock_list[i].label.c_str(), ImVec2(std::max(86.0f * ui_scale, 0.0f), row_h * 0.88f));
                            ps_draw_focus_ring(sdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                               4.0f * ui_scale, ui_scale, focused, false, ImGui::IsItemHovered());
                            rec_item(sid, stock_list[i].label, "button", true, false);
                            if (clicked || (focused && pad_accept) || ps_activated(sid)) {
                                if (studio.apply_stock_livery(stock_list[i].vehicle_id)) {
                                    ps_record_edit(studio);
                                    ps_show_toast("Applied " + stock_list[i].label);
                                    play(frontend::Sound::Select);
                                }
                            }
                            ImGui::PopID();
                        }
                    }
                }
                ImGui::EndChild();
            } else if (g_ps_ui.active_tab == 3) {
                // ---- TAB 3: VINYLS & DECALS (Projected layers — zero freehand brush!) ----
                const float shape_row_h = std::max(frame_h, avail_h * 0.34f);
                const float vw = std::max(72.0f * ui_scale, (avail_w - 7.0f * item_spacing.x) / 8.0f);
                for (int i = 0; i < 8; ++i) {
                    if (i > 0) ImGui::SameLine(0.0f, item_spacing.x);
                    const bool sel = (g_ps_ui.selected_decal == i);
                    const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == i);
                    if (sel) ImGui::PushStyleColor(ImGuiCol_Button, col_accent);
                    const bool clicked = ImGui::Button(kVinyls[i].label, ImVec2(vw, shape_row_h));
                    if (sel) ImGui::PopStyleColor();
                    ps_draw_focus_ring(wdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                       4.0f * ui_scale, ui_scale, focused, sel, ImGui::IsItemHovered());
                    rec_item(kVinyls[i].id, kVinyls[i].label, "pill", true, sel);
                    if (clicked || (focused && pad_accept) || ps_activated(kVinyls[i].id)) {
                        g_ps_ui.selected_decal = i;
                        g_ps_ui.vinyl_w = kVinyls[i].dw;
                        g_ps_ui.vinyl_h = kVinyls[i].dh;
                        play(frontend::Sound::Move);
                    }
                }
                // Row 2: Compact vinyl color swatches + horizontal transform sliders + Mirror + Stamp Vinyl [A]
                const float sw = std::max(16.0f * ui_scale, frame_h * 0.85f);
                for (int i = 0; i < 12; ++i) {
                    if (i > 0) ImGui::SameLine(0.0f, 3.0f * ui_scale);
                    const uint32_t sc = kSwatches[i].rgba;
                    const ImVec4 sv(paint_studio::rgba_r(sc) / 255.0f,
                                    paint_studio::rgba_g(sc) / 255.0f,
                                    paint_studio::rgba_b(sc) / 255.0f, 1.0f);
                    ImGui::PushID(100 + i);
                    if (ImGui::ColorButton("##vsw", sv, ImGuiColorEditFlags_NoTooltip, ImVec2(sw, sw)) ||
                        ps_activated("ps_vinyl_swatch_" + std::to_string(i))) {
                        studio.set_color_rgba(sc);
                        ps_sync_hex_buf(sc);
                        play(frontend::Sound::Move);
                    }
                    ps_draw_focus_ring(wdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                       3.0f * ui_scale, ui_scale, false, studio.color_rgba() == sc, ImGui::IsItemHovered());
                    rec_item("ps_vinyl_swatch_" + std::to_string(i), kSwatches[i].name, "swatch", true, studio.color_rgba() == sc);
                    ImGui::PopID();
                }
                ImGui::SameLine(0.0f, item_spacing.x * 2.0f);
                if (ImGui::Checkbox("Mirror L-R [M]", &g_ps_ui.vinyl_mirror) || ps_activated("ps_vinyl_mirror")) {
                    studio.set_symmetry(g_ps_ui.vinyl_mirror);
                    play(frontend::Sound::Move);
                }
                rec_item("ps_vinyl_mirror", "Mirror L-R", "toggle", true, g_ps_ui.vinyl_mirror);
                ImGui::SameLine(0.0f, item_spacing.x * 2.0f);
                ImGui::TextDisabled("WASD/Arrows: Nudge  |  [ / ]: Rotate");

                const float stamp_w = std::max(150.0f * ui_scale, avail_w * 0.16f);
                const float sl_area = std::max(200.0f * ui_scale, avail_w - stamp_w - item_spacing.x * 6.0f);
                const float sl_w = std::max(54.0f * ui_scale, (sl_area - 4.0f * item_spacing.x) / 5.0f);
                ImGui::PushItemWidth(sl_w);
                ImGui::SliderFloat("##vu", &g_ps_ui.vinyl_u, 0.0f, 1.0f, "U %.2f");
                rec_item("ps_vinyl_u", "Pos U", "slider", true, false);
                ImGui::SameLine(0.0f, item_spacing.x);
                ImGui::SliderFloat("##vv", &g_ps_ui.vinyl_v, 0.0f, 1.0f, "V %.2f");
                rec_item("ps_vinyl_v", "Pos V", "slider", true, false);
                ImGui::SameLine(0.0f, item_spacing.x);
                ImGui::SliderFloat("##vw", &g_ps_ui.vinyl_w, 0.04f, 1.0f, "W %.2f");
                rec_item("ps_vinyl_w", "Width", "slider", true, false);
                ImGui::SameLine(0.0f, item_spacing.x);
                ImGui::SliderFloat("##vh", &g_ps_ui.vinyl_h, 0.04f, 1.0f, "H %.2f");
                rec_item("ps_vinyl_h", "Height", "slider", true, false);
                ImGui::SameLine(0.0f, item_spacing.x);
                ImGui::SliderFloat("##vr", &g_ps_ui.vinyl_rot, -180.0f, 180.0f, "Rot %.0f");
                rec_item("ps_vinyl_rot", "Rotation", "slider", true, false);
                ImGui::PopItemWidth();

                ImGui::SameLine(0.0f, item_spacing.x * 2.0f);
                const bool stamp_focus = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == 8);
                ImGui::PushStyleColor(ImGuiCol_Button, col_accent);
                const char *stamp_lbl = g_ps_ui.last_input_pad ? "Stamp Vinyl [A]" : "Stamp Vinyl";
                const bool stamped = ImGui::Button(stamp_lbl, ImVec2(stamp_w, frame_h));
                ImGui::PopStyleColor();
                ps_draw_focus_ring(wdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                   4.0f * ui_scale, ui_scale, stamp_focus, false, ImGui::IsItemHovered());
                rec_item("ps_stamp_vinyl", "Stamp Vinyl", "button", true, false);
                if (stamped || (stamp_focus && pad_accept) || ps_activated("ps_stamp_vinyl")) {
                    studio.add_stripe_or_decal(kVinyls[g_ps_ui.selected_decal].shape,
                                               g_ps_ui.vinyl_u, g_ps_ui.vinyl_v,
                                               g_ps_ui.vinyl_w, g_ps_ui.vinyl_h, g_ps_ui.vinyl_rot,
                                               studio.color_rgba(), g_ps_ui.vinyl_mirror);
                    ps_record_edit(studio);
                    ps_show_toast(std::string("Stamped ") + kVinyls[g_ps_ui.selected_decal].label);
                    play(frontend::Sound::Select);
                }
            } else if (g_ps_ui.active_tab == 4) {
                // ---- TAB 4: LAYERS (compact scrollable list) ----
                const auto layers = studio.layers();
                if (layers.empty()) {
                    ImGui::AlignTextToFramePadding();
                    ImGui::TextDisabled("No layers yet. Choose a Base Paint, Preset, or Vinyl.");
                } else {
                    if (ImGui::BeginChild("##LayerListDock", ImVec2(avail_w, avail_h), false)) {
                        for (int idx = static_cast<int>(layers.size()) - 1; idx >= 0; --idx) {
                            const auto &ly = layers[static_cast<size_t>(idx)];
                            const std::string sid = std::to_string(ly.id);
                            ImGui::PushID(static_cast<int>(ly.id));
                            bool vis = ly.visible;
                            if (ImGui::Checkbox("##vis", &vis) || ps_activated("ps_layer_vis_" + sid)) {
                                studio.toggle_layer(ly.id);
                                ps_record_edit(studio);
                                play(frontend::Sound::Move);
                            }
                            rec_item("ps_layer_vis_" + sid, "Toggle " + ly.name, "toggle", true, vis);
                            ImGui::SameLine(0.0f, item_spacing.x * 1.4f);
                            ImGui::AlignTextToFramePadding();
                            ImGui::Text("%s", ly.name.c_str());

                            const float right_ctrl = std::min(avail_w * 0.56f, 440.0f * ui_scale);
                            ImGui::SameLine(std::max(ImGui::GetCursorPosX() + 12.0f * ui_scale, avail_w - right_ctrl));
                            float lop = ly.opacity;
                            ImGui::SetNextItemWidth(std::max(90.0f * ui_scale, right_ctrl * 0.42f));
                            if (ImGui::SliderFloat("##op", &lop, 0.0f, 1.0f, "Opacity %.2f")) {
                                studio.set_layer_opacity(ly.id, lop);
                            }
                            rec_item("ps_layer_op_" + sid, "Opacity " + ly.name, "slider", true, false);
                            ImGui::SameLine(0.0f, item_spacing.x);
                            if (ImGui::SmallButton("Up") || ps_activated("ps_layer_up_" + sid)) {
                                studio.move_layer(ly.id, +1); ps_record_edit(studio); play(frontend::Sound::Move);
                            }
                            rec_item("ps_layer_up_" + sid, "Layer Up " + ly.name, "button", true, false);
                            ImGui::SameLine(0.0f, item_spacing.x);
                            if (ImGui::SmallButton("Dn") || ps_activated("ps_layer_dn_" + sid)) {
                                studio.move_layer(ly.id, -1); ps_record_edit(studio); play(frontend::Sound::Move);
                            }
                            rec_item("ps_layer_dn_" + sid, "Layer Down " + ly.name, "button", true, false);
                            ImGui::SameLine(0.0f, item_spacing.x);
                            if (ImGui::SmallButton("Dup") || ps_activated("ps_layer_dup_" + sid)) {
                                studio.duplicate_layer(ly.id); ps_record_edit(studio); play(frontend::Sound::Select);
                            }
                            rec_item("ps_layer_dup_" + sid, "Duplicate " + ly.name, "button", true, false);
                            ImGui::SameLine(0.0f, item_spacing.x);
                            if (ImGui::SmallButton("Del") || ps_activated("ps_layer_del_" + sid)) {
                                studio.delete_layer(ly.id); ps_record_edit(studio); play(frontend::Sound::Back);
                            }
                            rec_item("ps_layer_del_" + sid, "Delete " + ly.name, "button", true, false);
                            ImGui::PopID();
                        }
                    }
                    ImGui::EndChild();
                }
            } else {
                // ---- TAB 5: SAVE / FILE (Horizontal actions + Resolution 2K/4K/8K) ----
                const float bh = std::max(frame_h * 1.15f, avail_h * 0.42f);
                const float big_y = (avail_h - bh) * 0.35f;
                if (big_y > 0.0f) ImGui::SetCursorPosY(win_pad.y + big_y);

                auto file_btn = [&](int idx, const char *id, const char *lbl, float bw, bool enabled, const ImVec4 *bg, const ImVec4 *bg_hi) -> bool {
                    const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == idx);
                    ImGui::BeginDisabled(!enabled);
                    if (bg) ImGui::PushStyleColor(ImGuiCol_Button, *bg);
                    if (bg_hi) ImGui::PushStyleColor(ImGuiCol_ButtonHovered, *bg_hi);
                    const bool clicked = ImGui::Button(lbl, ImVec2(bw, bh));
                    if (bg_hi) ImGui::PopStyleColor();
                    if (bg) ImGui::PopStyleColor();
                    ps_draw_focus_ring(wdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                       4.0f * ui_scale, ui_scale, focused, false, ImGui::IsItemHovered());
                    rec_item(id, lbl, "button", enabled, false);
                    ImGui::EndDisabled();
                    return enabled && (clicked || (focused && pad_accept) || ps_activated(id));
                };

                const float res_w = std::max(44.0f * ui_scale, avail_w * 0.048f);
                const float save_w = std::max(170.0f * ui_scale, avail_w * 0.19f);
                const float act_w = std::max(106.0f * ui_scale, (avail_w - save_w - 3.0f * res_w - 7.0f * item_spacing.x) / 4.0f);

                if (file_btn(0, "ps_file_save", "Save & Apply to Career Car", save_w, true, &col_save, &col_save_hi)) {
                    ps_save_current(studio);
                }
                ImGui::SameLine(0.0f, item_spacing.x);

                const struct { const char *id; const char *lbl; uint32_t rw, rh; } kRes[3] = {
                    {"ps_res_2k", "2K", 2048u, 1024u},
                    {"ps_res_4k", "4K", 4096u, 2048u},
                    {"ps_res_8k", "8K", 8192u, 4096u},
                };
                for (int r = 0; r < 3; ++r) {
                    const bool active = (studio.width() == kRes[r].rw);
                    const bool focused = g_ps_ui.last_input_pad && !g_ps_ui.exit_modal_open && (g_ps_ui.focus_idx == (1 + r));
                    if (active) ImGui::PushStyleColor(ImGuiCol_Button, col_accent);
                    const bool clicked = ImGui::Button(kRes[r].lbl, ImVec2(res_w, bh));
                    if (active) ImGui::PopStyleColor();
                    ps_draw_focus_ring(wdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                       4.0f * ui_scale, ui_scale, focused, active, ImGui::IsItemHovered());
                    rec_item(kRes[r].id, kRes[r].lbl, "pill", true, active);
                    if (clicked || (focused && pad_accept) || ps_activated(kRes[r].id)) {
                        studio.set_resolution(kRes[r].rw, kRes[r].rh);
                        ps_show_toast(std::string("Resolution: ") + kRes[r].lbl);
                        play(frontend::Sound::Select);
                    }
                    ImGui::SameLine(0.0f, item_spacing.x);
                }

                if (file_btn(4, "ps_export_png", "Export PNG", act_w, true, nullptr, nullptr)) {
                    const std::string dir = studio.user_data_root() + "/liveries/exports";
                    std::error_code ec;
                    std::filesystem::create_directories(host_path(dir), ec);
                    const std::string out_path = dir + "/" + (studio.car_stem().empty() ? "car" : studio.car_stem()) +
                                                 "_" + std::to_string(platform_time_us() / 1000ull) + ".png";
                    if (studio.export_png(out_path, g_ps_ui.export_wireframe)) {
                        ps_show_toast("Exported PNG to liveries/exports/");
                        play(frontend::Sound::Select);
                    } else {
                        ps_show_toast("Export PNG failed");
                        play(frontend::Sound::Error);
                    }
                }
                ImGui::SameLine(0.0f, item_spacing.x);

                const bool can_pick = overlay_platform_can_pick_file();
                if (file_btn(5, "ps_import_png", "Import PNG...", act_w, can_pick, nullptr, nullptr)) {
                    if (overlay_platform_pick_file()) g_ps_ui.pending_import_png = true;
                    play(frontend::Sound::Select);
                }
                ImGui::SameLine(0.0f, item_spacing.x);

                if (file_btn(6, "ps_exit_save", "Save & Exit", act_w, true, &col_accent, &col_accent_hi)) {
                    studio.close(true);
                    play(frontend::Sound::Select);
                }
                ImGui::SameLine(0.0f, item_spacing.x);

                if (file_btn(7, "ps_exit_discard", "Discard & Exit", act_w, true, &col_danger, &col_danger_hi)) {
                    studio.close(false);
                    play(frontend::Sound::Back);
                }
            }
        }
        ImGui::End();

        // ---- 3. Exit Confirmation Modal (only when dirty) ----
        if (g_ps_ui.exit_modal_open) {
            const float mw = std::clamp(440.0f * ui_scale, 340.0f, static_cast<float>(w) * 0.85f);
            const float mh = 136.0f * ui_scale;
            ImGui::SetNextWindowPos(ImVec2((static_cast<float>(w) - mw) * 0.5f, (static_cast<float>(h) - mh) * 0.45f), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(mw, mh), ImGuiCond_Always);
            dl->AddRectFilled(ImVec2(0.0f, 0.0f), ImVec2(static_cast<float>(w), static_cast<float>(h)), IM_COL32(0, 0, 0, 128));
            if (ImGui::Begin("##PaintStudioExitModal", nullptr,
                             ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings)) {
                ImDrawList *mdl = ImGui::GetWindowDrawList();
                ImGui::TextColored(col_amber_badge, "UNSAVED CHANGES");
                ImGui::TextUnformatted("Save your livery before leaving the Paint Shop?");
                ImGui::Spacing();
                const float bw = (ImGui::GetContentRegionAvail().x - 2.0f * item_spacing.x) / 3.0f;
                const float bh = std::max(frame_h * 1.1f, 34.0f * ui_scale);

                ImGui::PushStyleColor(ImGuiCol_Button, col_save);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_save_hi);
                const bool b_save = ImGui::Button("Save & Apply", ImVec2(bw, bh));
                ImGui::PopStyleColor(2);
                ps_draw_focus_ring(mdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                   4.0f * ui_scale, ui_scale, g_ps_ui.last_input_pad && g_ps_ui.exit_modal_focus == 0, false, ImGui::IsItemHovered());
                rec_item("ps_modal_save", "Save & Apply", "button", true, false);
                if (b_save || (pad_accept && g_ps_ui.exit_modal_focus == 0) || ps_activated("ps_modal_save")) {
                    g_ps_ui.exit_modal_open = false;
                    studio.close(true);
                    play(frontend::Sound::Select);
                }

                ImGui::SameLine(0.0f, item_spacing.x);
                ImGui::PushStyleColor(ImGuiCol_Button, col_danger);
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_danger_hi);
                const bool b_disc = ImGui::Button("Discard Changes", ImVec2(bw, bh));
                ImGui::PopStyleColor(2);
                ps_draw_focus_ring(mdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                   4.0f * ui_scale, ui_scale, g_ps_ui.last_input_pad && g_ps_ui.exit_modal_focus == 1, false, ImGui::IsItemHovered());
                rec_item("ps_modal_discard", "Discard Changes", "button", true, false);
                if (b_disc || (pad_accept && g_ps_ui.exit_modal_focus == 1) || ps_activated("ps_modal_discard")) {
                    g_ps_ui.exit_modal_open = false;
                    studio.close(false);
                    play(frontend::Sound::Back);
                }

                ImGui::SameLine(0.0f, item_spacing.x);
                const bool b_keep = ImGui::Button("Keep Editing", ImVec2(bw, bh));
                ps_draw_focus_ring(mdl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                   4.0f * ui_scale, ui_scale, g_ps_ui.last_input_pad && g_ps_ui.exit_modal_focus == 2, false, ImGui::IsItemHovered());
                rec_item("ps_modal_cancel", "Keep Editing", "button", true, false);
                if (b_keep || (pad_accept && g_ps_ui.exit_modal_focus == 2) || ps_activated("ps_modal_cancel")) {
                    g_ps_ui.exit_modal_open = false;
                    play(frontend::Sound::Back);
                }
            }
            ImGui::End();
        }

        // ---- 4. Bottom Prompt Bar (~3.5% H, dark pill, device-adaptive glyphs) ----
        const float hpad_x = 14.0f * ui_scale;
        const float hx = (static_cast<float>(w) - prompt_sz.x) * 0.5f - hpad_x;
        dl->AddRectFilled(ImVec2(hx, prompt_y), ImVec2(hx + prompt_sz.x + 2.0f * hpad_x, prompt_y + prompt_h),
                          IM_COL32(12, 15, 20, 212), prompt_h * 0.5f);
        dl->AddRect(ImVec2(hx, prompt_y), ImVec2(hx + prompt_sz.x + 2.0f * hpad_x, prompt_y + prompt_h),
                    IM_COL32(255, 255, 255, 38), prompt_h * 0.5f, 0, 1.0f);
        dl->AddText(ps_font, prompt_px, ImVec2(hx + hpad_x, prompt_y + (prompt_h - prompt_sz.y) * 0.5f),
                    IM_COL32(220, 228, 238, 235), prompt_text);
    }

    // Clear live preview override automatically when nothing is hovered/focused/dragging.
    if (!preview_this_frame && !g_ps_ui.custom_picker_dirty && studio.preview_override_active()) {
        studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
    }

    ImGui::PopStyleColor(14);
    ImGui::PopStyleVar(11);
    io.FontGlobalScale = prev_font_global_scale;
    ImGui::PopFont();

    // Publish semantic UI tree for Live-Link ui.tree / ui.activate
    publish_ui_tree("paint_studio", std::move(widgets));

    // ---- Viewport Mouse Camera Controls (LMB drag OR RMB drag orbits 360°; ZERO click painting!) ----
    const bool over_viewport = !io.WantCaptureMouse && !g_ps_ui.exit_modal_open;
    const bool orbit_btn = lmb || (rmb && !g_shift);
    const bool pan_btn = mmb || (rmb && g_shift);
    const bool orbit_started = orbit_btn && !g_ps_ui.prev_orbit_btn;
    const bool pan_started = pan_btn && !g_ps_ui.prev_pan_btn;
    if ((orbit_started || pan_started) && over_viewport) {
        g_ps_ui.drag_from_viewport = true;
    }
    if (!orbit_btn && !pan_btn) {
        g_ps_ui.drag_from_viewport = false;
    }
    g_ps_ui.prev_orbit_btn = orbit_btn;
    g_ps_ui.prev_pan_btn = pan_btn;

    g_ps_ui.orbiting = false;
    g_ps_ui.panning = false;
    if (g_ps_ui.drag_from_viewport && !g_ps_ui.exit_modal_open) {
        if (pan_btn) {
            g_ps_ui.panning = true;
            g_ps_ui.free_orbit_active = true;
            if (std::fabs(mdx) > 0.01f || std::fabs(mdy) > 0.01f) {
                studio.pan_camera(-mdx * 0.004f, mdy * 0.004f);
            }
        } else if (orbit_btn) {
            g_ps_ui.orbiting = true;
            g_ps_ui.free_orbit_active = true;
            if (std::fabs(mdx) > 0.01f || std::fabs(mdy) > 0.01f) {
                studio.orbit_camera(mdx * 0.006f, mdy * 0.005f);
            }
        }
    }
    if (over_viewport && std::fabs(g_ps_ui.wheel_delta) > 1e-4f) {
        studio.zoom_camera(-g_ps_ui.wheel_delta * 0.55f);
    }
    g_ps_ui.wheel_delta = 0.0f;

    // ---- Toast Banner (above bottom dock, never blocks center car) ----
    if (!g_ps_ui.toast_msg.empty() && platform_time_us() < g_ps_ui.toast_until_us) {
        const float px = 14.5f * ui_scale;
        const ImVec2 tsz = ps_font->CalcTextSizeA(px, static_cast<float>(w) * 0.8f, 0.0f, g_ps_ui.toast_msg.c_str());
        const float pad = 9.0f * ui_scale;
        const float bx = (static_cast<float>(w) - tsz.x) * 0.5f - pad;
        const float by = (studio.hud_hidden() ? (static_cast<float>(h) - margin) : dock_y) - tsz.y - pad - 10.0f * ui_scale;
        dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + tsz.x + 2.0f * pad, by + tsz.y + pad),
                          IM_COL32(14, 17, 22, 236), 6.0f * ui_scale);
        dl->AddRect(ImVec2(bx, by), ImVec2(bx + tsz.x + 2.0f * pad, by + tsz.y + pad),
                    IM_COL32(242, 143, 36, 228), 6.0f * ui_scale, 0, 1.3f);
        dl->AddText(ps_font, px, ImVec2(bx + pad, by + pad * 0.5f),
                    IM_COL32(250, 248, 242, 255), g_ps_ui.toast_msg.c_str());
    }
}

ImGuiKey vk_to_imgui_key(int vk) {
    if (vk >= 'A' && vk <= 'Z') return static_cast<ImGuiKey>(ImGuiKey_A + (vk - 'A'));
    if (vk >= '0' && vk <= '9') return static_cast<ImGuiKey>(ImGuiKey_0 + (vk - '0'));
    switch (vk) {
    case 0x08: return ImGuiKey_Backspace;
    case 0x09: return ImGuiKey_Tab;
    case 0x0D: return ImGuiKey_Enter;
    case 0x10: return ImGuiKey_LeftShift;
    case 0x11: return ImGuiKey_LeftCtrl;
    case 0x1B: return ImGuiKey_Escape;
    case 0x20: return ImGuiKey_Space;
    case 0x23: return ImGuiKey_End;
    case 0x24: return ImGuiKey_Home;
    case 0x25: return ImGuiKey_LeftArrow;
    case 0x26: return ImGuiKey_UpArrow;
    case 0x27: return ImGuiKey_RightArrow;
    case 0x28: return ImGuiKey_DownArrow;
    case 0x2E: return ImGuiKey_Delete;
    case 0xBD: return ImGuiKey_Minus;
    case 0xBE: return ImGuiKey_Period;
    default: return ImGuiKey_None;
    }
}

// error screen
OverlayDiscHandler g_disc_handler;
std::atomic<int> g_error_result{0};
bool g_fatal_screen = false;  // overlay_fatal_screen is running
std::thread g_import;
std::atomic<int> g_import_state{0};  // 0 idle, 1 running, 2 done ok, 3 failed
std::string g_import_error;          // written by the import thread before state 3

// published draw lists (EE thread -> GS thread)
std::mutex g_pub_mtx;
OverlayDraw g_pub;
bool g_pub_new;
std::atomic<bool> g_changed{false};
uint64_t g_pub_hash;

// textures: id 1 = font, 2.. = UI art
struct Tex { int w, h; std::vector<uint32_t> px; uint32_t gen; };
std::mutex g_tex_mtx;
std::vector<Tex> g_tex;  // index = id - 1
std::atomic<uint32_t> g_font_gen{0};

uint32_t add_texture(int w, int h, const uint32_t *rgba) {
    std::lock_guard<std::mutex> lk(g_tex_mtx);
    Tex t{w, h, std::vector<uint32_t>(rgba, rgba + (size_t)w * h), 1};
    g_tex.push_back(std::move(t));
    return (uint32_t)g_tex.size();
}

// ------------------------------------------------------------------ sounds
std::mutex g_snd_mtx;
std::vector<int16_t> g_snd;   // current sound, mono at g_snd_rate
int g_snd_rate = 22050;
double g_snd_pos;

void play(frontend::Sound s) {
    using frontend::Sound;
    if (s == Sound::None || !g_config.audio) return;
    ui_art::Sfx x = s == Sound::Select ? ui_art::Sfx::Select : s == Sound::Back ? ui_art::Sfx::Back
                    : s == Sound::Error ? ui_art::Sfx::Error : ui_art::Sfx::Move;
    int rate = 0;
    const std::vector<int16_t> &pcm = ui_art::sound(x, rate);
    if (pcm.empty()) return;
    std::lock_guard<std::mutex> lk(g_snd_mtx);
    g_snd = pcm;
    g_snd_rate = rate;
    g_snd_pos = 0;
}


// The MODS tab's Custom Music list, backed by the music library (runtime/iop/custom_music.h).
class MusicAdapter : public frontend::MusicSource {
public:
    std::vector<frontend::MusicSong> songs() override {
        using S = custom_music::State;
        std::vector<frontend::MusicSong> out;
        for (const custom_music::Song &s : custom_music::songs()) {
            frontend::MusicSong m;
            m.rel = s.rel;
            m.name = s.name;
            m.reason = s.reason;
            m.enabled = s.enabled;
            switch (s.state) {
            case S::Pending: m.status = frontend::MusicSong::Status::Waiting; break;
            case S::Scanning: m.status = frontend::MusicSong::Status::Decoding; break;
            case S::Ready: m.status = frontend::MusicSong::Status::Ready; break;
            case S::Skipped: m.status = frontend::MusicSong::Status::Skipped; break;
            case S::Protected: m.status = frontend::MusicSong::Status::Protected; break;
            }
            out.push_back(std::move(m));
        }
        return out;
    }
    void progress(int &done, int &total, bool &scanning) override {
        const custom_music::Progress p = custom_music::progress();
        done = p.done; total = p.total; scanning = p.scanning;
    }
    void set_enabled(const std::string &rel, bool on) override { custom_music::set_enabled(rel, on); }
    std::string folder() override { return custom_music::root_dir(); }
    void rescan() override { custom_music::rescan(); }
};

void refresh_host();

void load_menu_art() {
    static bool loaded;
    if (loaded) return;
    ui_art::load(g_game_root, add_texture);
    ui_preview::init(g_game_root, add_texture);
    loaded = true;
}

void open_menu(bool open) {
    if (g_open == open) return;
    g_open = open;
    g_dragging_slider = false;
    if (open) {
        load_menu_art();
        if (g_menu) {
            refresh_host();  // the mods root and device names before the rescan
            g_menu->open();
        }
        g_release_wait = false;
        for (int p = 0; p < 4; p++) {
            HostPadState s;
            overlay_platform_pad(p, &s);
            g_pads[p].reset(s.connected ? s.buttons : 0);  // the chord's buttons are not menu presses
        }
    } else {
        g_release_wait = true;
        unified_results::eve_pick_answer(-2);  // closing the menu over Choose Eve = cancel/close (not explicit Back)
        if (g_menu && g_menu->dirty()) {
            config_save(g_config_path);
            g_menu->clear_dirty();
        }
    }
}

bool load_font(ImGuiIO &io, float px) {
    static const char *paths[] = {
#ifdef _WIN32
        "C:\\Windows\\Fonts\\bahnschrift.ttf", "C:\\Windows\\Fonts\\arialnb.ttf", "C:\\Windows\\Fonts\\segoeuib.ttf",
#else
        "/System/Library/Fonts/Supplemental/DIN Condensed Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial Narrow Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf",
#endif
    };
    for (const char *p : paths) {
        FILE *f = fopen(p, "rb");
        if (!f) continue;
        fclose(f);
        ImFontConfig fc;
        fc.OversampleH = 2;
        fc.OversampleV = 2;
        static const ImWchar ranges[] = {0x20, 0xFF, 0x2022, 0x2026, 0x2190, 0x2193, 0};
        g_font_main = io.Fonts->AddFontFromFileTTF(p, px, &fc, ranges);
        if (g_font_main) { fprintf(stderr, "[frontend] font %s\n", p); return true; }
    }
    ImFontConfig fc;
    fc.SizePixels = px * 0.5f;
    g_font_main = io.Fonts->AddFontDefault(&fc);
    fprintf(stderr, "[frontend] no condensed system font found: ImGui default font\n");
    return false;
}

void ensure_context() {
    if (g_context) return;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    io.BackendPlatformName = "eod";
    io.BackendRendererName = "eod_overlay";
    load_font(io, 96.0f);  // drawn at any size from one atlas (razor-sharp on Retina & 4K)
    unsigned char *pixels;
    int fw, fh;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &fw, &fh);
    {
        std::lock_guard<std::mutex> lk(g_tex_mtx);
        Tex t{fw, fh, std::vector<uint32_t>(reinterpret_cast<uint32_t *>(pixels), reinterpret_cast<uint32_t *>(pixels) + fw * fh), 1};
        if (g_tex.empty()) g_tex.push_back(std::move(t));
        else g_tex[0] = std::move(t);
    }
    io.Fonts->SetTexID((ImTextureID)1);
    g_font_gen++;
    g_menu = std::make_unique<frontend::Menu>(g_config);
    g_menu->set_music(std::make_shared<MusicAdapter>());
    g_net = std::shared_ptr<game_frontend::Network>(&netplay::session(), [](game_frontend::Network *) {});
    g_menu->set_network(g_net);
    g_context = true;
}

void display_size(int &w, int &h) {
    if (overlay_platform_display(&w, &h) && w > 0 && h > 0) return;
    const char *sw = getenv("EOD_SCREENSHOT_WIDTH"), *sh = getenv("EOD_SCREENSHOT_HEIGHT");
    w = sw ? atoi(sw) : 0;
    h = sh ? atoi(sh) : 0;
    if (w <= 0 || h <= 0) { w = 1280; h = 720; }
}

void refresh_host() {
    frontend::HostInfo hi;
    hi.version = EOD_RECOMP_VERSION;
    for (int p = 0; p < 4; p++) {
        bool xbox = false;
        hi.device[p] = overlay_platform_device(p, &xbox);
        hi.xbox[p] = xbox;
    }
    hi.mods_root = overlay_platform_mods_root();
    hi.file_picker = overlay_platform_can_pick_file();
    hi.log_path = log_file_path();
    hi.crash_dir = crash_handler_dir();
    if (native::look_available())
        hi.plume_look = native::look_modern() ? frontend::PlumeLook::Modern : frontend::PlumeLook::Classic;
    else
        hi.legacy_modern_available = modern::available();
    for (const DisplayMode &dm : platform_list_resolutions()) {
        hi.resolutions.emplace_back(dm.width, dm.height);
    }
    hi.visual_inspector_active = visual_inspector::is_active();
    g_menu->set_host(hi);
}

const char *hit_kind_name(frontend_draw::HitKind k) {
    switch (k) {
    case frontend_draw::HitRow: return "HitRow";
    case frontend_draw::HitTab: return "HitTab";
    case frontend_draw::HitLeft: return "HitLeft";
    case frontend_draw::HitRight: return "HitRight";
    case frontend_draw::HitSlider: return "HitSlider";
    case frontend_draw::HitBrowserTile: return "HitBrowserTile";
    case frontend_draw::HitBrowserCat: return "HitBrowserCat";
    case frontend_draw::HitSubTab: return "HitSubTab";
    case frontend_draw::HitHomeCard: return "HitHomeCard";
    case frontend_draw::HitMultiCard: return "HitMultiCard";
    case frontend_draw::HitHomeNav: return "HitHomeNav";
    case frontend_draw::HitModCard: return "HitModCard";
    case frontend_draw::HitModSection: return "HitModSection";
    case frontend_draw::HitModFilter: return "HitModFilter";
    case frontend_draw::HitConfirm: return "HitConfirm";
    }
    return "HitUnknown";
}

void record_overlay_ui_hits_at(float px, float py) {
    uint32_t sub_idx = 0;
    for (const frontend_draw::Hit &h : g_hits) {
        if (px >= h.x0 && px < h.x1 && py >= h.y0 && py < h.y1) {
            visual_inspector::InspectHit hit{};
            hit.source = "hud_ui";
            hit.kind = "KIND_UI_WIDGET";
            hit.draw_submission_index = sub_idx;
            hit.tex_name_or_id = "imgui_overlay";
            hit.blend_mode = "ALPHA_BLEND";
            hit.cull_mode = "NONE";
            hit.ui_widget_id = std::string(hit_kind_name(h.kind)) + "#" + std::to_string(h.index);
            hit.ui_rect = {h.x0, h.y0, h.x1, h.y1};
            hit.has_ui_rect = true;
            visual_inspector::record_ui_hit(std::move(hit));
        }
        ++sub_idx;
    }
}

bool trigger_visual_inspector_click(int px, int py) {
    int w = 1280, h = 720;
    display_size(w, h);
    if (px < 0) px = w / 2;
    if (py < 0) py = h / 2;
    visual_inspector::request_capture(px, py, w, h);
    record_overlay_ui_hits_at(static_cast<float>(px), static_cast<float>(py));
    if (overlay_paused()) gs_overlay_redraw();
    return true;
}

// A local (not online) match is running: the split-screen controller watch applies.
bool local_gameplay() {
    return !netplay::session().active() && g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0);
}

// Controller + keyboard + mouse -> one frame of menu input.
frontend::Input gather_input(bool &toggled) {
    frontend::Input in;
    const uint64_t now = platform_time_us() / 1000;
    int dx = 0, dy = 0, page = 0;
    toggled = false;
    for (int p = 0; p < 4; p++) {
        HostPadState s;
        overlay_platform_pad(p, &s);
        menu_input::PadFrame f = g_pads[p].update(s);
        // per-pad edges for "Press A to join" and the mid-match controller watch (the menu may be closed)
        in.port_connected[p] = s.connected;
        in.port_pressed[p] = f.pressed;
        if (f.toggle) { toggled = true; continue; }
        const bool in_gameplay = netplay::session().event_active() ||
            (g_config.unified_frontend && g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0));
        if (!g_open && !paint_studio::Studio::instance().is_open() && in_gameplay && (f.pressed & PAD_START) && !(f.held & PAD_SELECT)) {
            if (g_menu) g_menu->set_quick_rail(true);
            toggled = true;
            continue;
        }
        // The results view takes the controller even with the menu closed (Continue / Restart / scroll).
        if (!g_open && !unified_results::active()) continue;
        const uint16_t pr = f.pressed;
        if (pr || f.dx || f.dy) {
            bool xbox = false;
            overlay_platform_device(p, &xbox);
            g_glyphs = xbox ? frontend::Glyphs::Xbox : frontend::Glyphs::PlayStation;
        }
        // menu actions follow the player's remap (Config::menu_pad, a permutation of the eight face/shoulder buttons)
        const uint16_t *mp = g_config.menu_pad;
        if ((pr & mp[MENU_ACCEPT]) && in.source < 0) in.source = p;
        in.accept |= (pr & mp[MENU_ACCEPT]) != 0;
        in.back |= (pr & mp[MENU_BACK]) != 0;
        in.details |= (pr & mp[MENU_DETAILS]) != 0;
        in.reset |= (pr & mp[MENU_RESET]) != 0;
        in.prev_tab |= (pr & mp[MENU_TAB_LEFT]) != 0;
        in.next_tab |= (pr & mp[MENU_TAB_RIGHT]) != 0;
        if (pr & mp[MENU_SECTION_LEFT]) in.section = -1;
        if (pr & mp[MENU_SECTION_RIGHT]) in.section = 1;
        if ((pr & PAD_START) && !(f.held & PAD_SELECT)) in.close = true;
        if (!dx) dx = f.dx;
        if (!dy) dy = f.dy;
        if (!page && s.connected) page = (s.ry > 192) - (s.ry < 64);  // right stick: page jump
    }
    in.dx = g_rep_x.step(dx, now);
    in.dy = g_rep_y.step(dy, now);
    in.page = g_rep_page.step(page, now);
    const bool rebinding = g_menu && g_menu->rebinding() >= 0, typing = g_menu && g_menu->editing_text();
    for (const KeyEvent &k : g_keys) {
        if (!k.down) continue;
        g_glyphs = frontend::Glyphs::Keyboard;
        if (rebinding) { in.key = k.vk; continue; }
        switch (k.vk) {
        case 0x26: in.dy = -1; break;  // arrows
        case 0x28: in.dy = 1; break;
        case 0x25: in.dx = -1; break;
        case 0x27: in.dx = 1; break;
        case 0x0D: in.accept = in.kb_accept = true; if (in.source < 0) in.source = frontend::kKeyboardDevice; break;  // Enter
        case 0x1B: in.back = in.kb_back = true; break;    // Esc
        case 0x08: if (typing) in.erase = true; else in.back = true; break;
        case 0x20: if (!typing) in.details = true; break;  // Space
        case 0x09: if (g_shift) in.prev_tab = true; else in.next_tab = true; break;
        case 'Q': if (!typing) in.prev_tab = true; break;
        case 'E': if (!typing) in.next_tab = true; break;
        case 'R': if (!typing) in.reset = true; break;
        case 0x21: in.section = -1; break;  // PageUp
        case 0x22: in.section = 1; break;
        default: break;
        }
        in.key = k.vk;
    }
    if (typing) {
        for (unsigned c : g_chars)
            if (c >= 32 && c < 127) in.paste.push_back((char)c);
        in.paste += g_paste;
    }
    g_keys.clear();
    g_chars.clear();
    g_paste.clear();
    if (g_mouse_moved || g_click || g_wheel != 0) {
        in.mouse_moved = g_mouse_moved;
        in.mx = g_mx;
        in.my = g_my;
        in.wheel = g_wheel;
        // A held thumb follows the pointer beyond the ends of its track.
        if (g_dragging_slider && g_menu) {
            in.slider_fraction = std::clamp((g_mx - g_slider_track.x0) / (g_slider_track.x1 - g_slider_track.x0), 0.0f, 1.0f);
            if (!g_mouse_down) g_dragging_slider = false;
            g_mouse_moved = g_click = false;
            g_wheel = 0;
            return in;
        }
        // hit-test the last drawn frame
        for (const frontend_draw::Hit &h : g_hits) {
            if (g_mx < h.x0 || g_mx >= h.x1 || g_my < h.y0 || g_my >= h.y1) continue;
            if (h.kind == frontend_draw::HitRow && g_menu) {
                if (g_mouse_moved || g_click) g_menu->select(h.index);
                if (g_click) in.accept = true;
            } else if (h.kind == frontend_draw::HitTab && g_click && g_menu) {
                g_menu->set_tab((frontend::Tab)h.index);
            } else if (h.kind == frontend_draw::HitSlider && g_click && g_menu) {
                g_menu->select(h.index);
                in.accept = false;
                in.slider_fraction = (g_mx - h.x0) / (h.x1 - h.x0);
                g_slider_track = h;
                g_dragging_slider = g_mouse_down;
            } else if (h.kind == frontend_draw::HitLeft && g_click) {
                if (g_menu) g_menu->select(h.index);
                in.dx = -1;
            } else if (h.kind == frontend_draw::HitRight && g_click) {
                if (g_menu) g_menu->select(h.index);
                in.dx = 1;
            } else if (h.kind == frontend_draw::HitBrowserTile && g_menu) {
                if (g_mouse_moved || g_click) g_menu->set_browser_selected(h.index);
                if (g_click) in.accept = true;
            } else if (h.kind == frontend_draw::HitBrowserCat && g_click && g_menu) {
                g_menu->set_browser_category(h.index);
            } else if (h.kind == frontend_draw::HitSubTab && g_click && g_menu) {
                g_menu->set_rules_tab(h.index);
            } else if (h.kind == frontend_draw::HitHomeCard && g_menu) {
                if (g_mouse_moved || g_click) g_menu->set_home_selected(h.index);
                if (g_click) in.accept = true;
            } else if (h.kind == frontend_draw::HitMultiCard && g_menu) {
                if (g_mouse_moved || g_click) g_menu->set_multi_selected(h.index);
                if (g_click) in.accept = true;
            } else if (h.kind == frontend_draw::HitModCard && g_menu) {
                if (g_mouse_moved || g_click) g_menu->mod_manager().set_focus(h.index);
                if (g_click) in.accept = true;
            } else if (h.kind == frontend_draw::HitModSection && g_click && g_menu) {
                g_menu->mod_manager().set_section((frontend::ModSection)h.index);
            } else if (h.kind == frontend_draw::HitModFilter && g_click && g_menu) {
                g_menu->mod_manager().set_filter((frontend::ModFilter)h.index);
            } else if (h.kind == frontend_draw::HitConfirm && g_menu) {
                // confirm dialogs (RESET DEFAULTS, mod uninstall): hover picks, click confirms
                if (g_mouse_moved || g_click) {
                    g_menu->set_reset_choice(h.index);
                    g_menu->mod_manager().set_confirm_choice(h.index);
                }
                if (g_click) in.accept = true;
            } else if (h.kind == frontend_draw::HitHomeNav && g_click && g_menu) {
                g_menu->select_home_nav(h.index);
                play(frontend::Sound::Tab);
            }
        }
        if (g_wheel != 0 && g_menu) in.dy = g_wheel > 0 ? -1 : 1;
        g_mouse_moved = g_click = false;
        g_wheel = 0;
    }
    return in;
}

void apply(const frontend::Effects &fx) {
    play(fx.sound);
    if (fx.toggle_plume_look && native::look_available()) {
        modern::toggle_from_input("settings menu");
        refresh_host();
    }
    if (fx.fullscreen) platform_set_fullscreen(g_config.fullscreen);
    if (fx.resolution) {
        platform_set_resolution(g_config.width, g_config.height);
        gs_notify_display_change();
    }
    if (fx.vsync) {
        platform_set_vsync(g_config.vsync);
        frame_pacing::apply_config();
        gs_notify_display_change();
    }
    if (fx.verbose_logging) log_set_verbose(g_config.verbose_logging);
    if (fx.toggle_visual_inspector) {
        visual_inspector::toggle();
        refresh_host();
    }
    if (fx.audio || fx.keys || fx.input_layout) overlay_platform_apply();
    for (const auto &[a, b] : fx.port_swaps) overlay_platform_swap_ports(a, b);
    if (!fx.port_swaps.empty()) refresh_host();
    if (fx.remount_mods) {
        const char *overlay = getenv("EOD_MOD_DIR");
        eod::mods::apply_local_mounts(eod::mods::global_library(), overlay ? overlay : "");
        overlay_sync_music_packs();
    }
    if (fx.pick_mod_file && !overlay_platform_pick_file()) g_menu->set_status("No file picker here: use the import folder");
    if (fx.open) open_menu(true);
    if (fx.open_editor) {
        open_menu(false);
        g_editor_return_to_menu = true;
        eod::editor::open_home();
    }
    if (fx.save) config_save(g_config_path);
    if (fx.close) open_menu(false);
    if (fx.open_paint_shop && g_ram && !paint_studio::Studio::instance().is_open()) {
        const EEState saved_ee = g_ee;
        // Mirror retail Sweeny's Garage transition (gen/rec_106.c:3285-3292):
        // f_002E2EC8() -> f_002E1D18(slot) -> f_002D60B0(vid) -> f_002E2F00(1).
        f_002E2EC8();
        uint32_t slot_idx = g_ee.r[2].uw[0];
        if (slot_idx == 0xFFFFFFFFu || slot_idx >= 16u) {
            slot_idx = eod::Garage_GetActiveCarIndex();
        }
        g_ee.r[4].ud[0] = slot_idx;
        f_002E1D18();
        uint32_t vid = g_ee.r[2].uw[0];
        if (vid == 0u || vid == 0xFFFFFFFFu) {
            if (const eod::CDBGarageSlot *slot = eod::Garage_GetSlot(slot_idx)) {
                if (slot->vehicle_id != 0u && slot->vehicle_id != 0xFFFFFFFFu) {
                    vid = slot->vehicle_id;
                }
            }
        }
        if (vid == 0u || vid == 0xFFFFFFFFu) {
            const uint32_t cur = ee_r32(0x003D81C4u);
            if (cur != 0u && cur != 0xFFFFFFFFu) vid = cur;
        }
        if (vid != 0u && vid != 0xFFFFFFFFu) {
            g_ee.r[4].ud[0] = vid;
            f_002D60B0();             // writes 0x003D81C4 (read by f_002D6098() in CareerRun)
            ee_w32(0x003E5C34u, 0u);  // prevent auto-reopening Sweeny's menu on exit
            g_ee.r[4].sd[0] = 1;
            f_002E2F00();             // sets 0x003D93A8=1 & 0x004AAFCC=1 -> CareerRun -> f_002D5760()
        } else if (g_menu) {
            g_menu->set_status("No active Career vehicle for Paint Shop.");
        }
        g_ee = saved_ee;
    }
    if (fx.quit) {
        g_error_result = 2;
        if (g_fatal_screen) return;  // the panic screen's one choice: the caller restarts the game
        app_exit(0);
    }
    if (fx.retry) g_error_result = 1;
    if (fx.choose_disc && g_disc_handler && g_import_state != 1) {
        if (g_import.joinable()) g_import.join();
        g_import_state = 1;
        const std::string path = fx.disc_path;
        g_import = std::thread([path] {
            g_import_error = g_disc_handler(path);
            g_import_state = g_import_error.empty() ? 2 : 3;
        });
    }
}

void publish(ImDrawData *dd) {
    OverlayDraw d;
    d.w = (int)dd->DisplaySize.x;
    d.h = (int)dd->DisplaySize.y;
    d.verts.reserve((size_t)dd->TotalVtxCount);
    d.indices.reserve((size_t)dd->TotalIdxCount);
    for (const ImDrawList *l : dd->CmdLists) {
        uint32_t vbase = (uint32_t)d.verts.size(), ibase = (uint32_t)d.indices.size();
        for (const ImDrawVert &v : l->VtxBuffer) d.verts.push_back({v.pos.x, v.pos.y, v.uv.x, v.uv.y, v.col});
        d.indices.insert(d.indices.end(), l->IdxBuffer.begin(), l->IdxBuffer.end());
        for (const ImDrawCmd &c : l->CmdBuffer) {
            if (c.UserCallback || !c.ElemCount) continue;
            OverlayCmd o;
            o.clip[0] = std::max(0.0f, c.ClipRect.x);
            o.clip[1] = std::max(0.0f, c.ClipRect.y);
            o.clip[2] = std::min(dd->DisplaySize.x, c.ClipRect.z);
            o.clip[3] = std::min(dd->DisplaySize.y, c.ClipRect.w);
            if (o.clip[2] <= o.clip[0] || o.clip[3] <= o.clip[1]) continue;
            o.first_index = ibase + c.IdxOffset;
            o.index_count = c.ElemCount;
            o.base_vertex = vbase + c.VtxOffset;
            o.texture = (uint32_t)c.GetTexID();
            if (!o.texture) o.texture = 1;
            d.cmds.push_back(o);
        }
    }
    uint64_t h = 1469598103934665603ull;
    auto mix = [&](const void *p, size_t n) {
        const uint8_t *b = static_cast<const uint8_t *>(p);
        for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull;
    };
    mix(d.verts.data(), d.verts.size() * sizeof(OverlayVertex));
    mix(d.indices.data(), d.indices.size() * 2);
    for (const OverlayCmd &c : d.cmds) mix(&c.texture, 4);
    mix(&d.w, sizeof d.w);
    mix(&d.h, sizeof d.h);
    g_published_any = !d.cmds.empty();
    std::lock_guard<std::mutex> lk(g_pub_mtx);
    g_pub = std::move(d);
    g_pub_new = true;
    if (h != g_pub_hash) {
        g_pub_hash = h;
        g_changed = true;
    }
}

void fps_text(char *text, size_t n) {
    static uint64_t t0, f0;
    static char last[32] = "";
    uint64_t now = platform_time_us(), f = gs_drawn_frames();
    if (!t0) t0 = now, f0 = f;
    if (now - t0 >= 500000) {
        snprintf(last, sizeof last, "%.0f FPS", (double)(f - f0) * 1e6 / (double)(now - t0));
        t0 = now;
        f0 = f;
    }
    snprintf(text, n, "%s", last);
}

// While the game is held (pause), the SPU does not run: feed the menu sounds directly.
void pump_paused_audio() {
    bool has_menu_snd = false;
    {
        std::lock_guard<std::mutex> lk(g_snd_mtx);
        has_menu_snd = !g_snd.empty();
    }
    if (!has_menu_snd && !netplay::session().active()) return;
    if (platform_audio_queued_frames() > 48000 / 20) return;
    static int16_t buf[1600 * 2];
    memset(buf, 0, sizeof buf);
    overlay_mix_audio(buf, 1600);
    platform_audio_submit(buf, 1600);
}

}  // namespace

void overlay_sync_music_packs() {
    std::vector<custom_music::Pack> packs;
    for (const auto &[id, dir] : eod::mods::global_library().music_packs()) packs.push_back({id, host_path_utf8(dir)});
    custom_music::set_packs(std::move(packs));
}

// --------------------------------------------------------------------------- API
void overlay_enable() {
    g_available = true;
    pad_script_condition = [](const char *cond) {
        const bool gameplay = g_ram && ee_r32(0x00437BB8) != 0;
        if (!std::strcmp(cond, "hub")) return g_open && g_menu && g_menu->home_hub_open() && !gameplay;
        if (!std::strcmp(cond, "race")) return gameplay && !g_open && !unified_results::active();
        if (!std::strcmp(cond, "results")) return unified_results::active();
        return false;
    };
    catalog_cache::global().refresh(overlay_platform_mods_root());
    {
        visual_inspector::HostHooks vhooks{};
        vhooks.pause_physics = [] { if (g_ram) f_00176710(); };
        vhooks.unpause_physics = [] { if (g_ram) f_001766F8(); };
        vhooks.set_cursor_unlocked = overlay_platform_set_cursor_unlocked;
        vhooks.read_display = gs_read_display;
        vhooks.write_png = gs_write_png;
        vhooks.active_map_name = []() -> std::string {
            if (const auto *tw = eod::engine::active_track()) return std::string(tw->name());
            return {};
        };
        vhooks.time_us = platform_time_us;
        visual_inspector::set_host_hooks(vhooks);

        eod::live_link::InspectBridgeOps iops{};
        iops.inspect_click = [](int x, int y) -> bool {
            return trigger_visual_inspector_click(x, y);
        };
        eod::live_link::set_inspect_bridge_ops(iops);
    }
    session_set_hub_arrival_handler([] {
        if (!g_available || !g_config.unified_frontend) return;
        const char *headless = std::getenv("EOD_HEADLESS");
        if (headless && headless[0] == '1') return;
        const char *direct = std::getenv("EOD_DIRECT_START");
        if (direct && direct[0]) return;
        const char *pad_script = std::getenv("EOD_PAD_SCRIPT");
        if (pad_script && pad_script[0] && !pad_script_drives_hub()) return;
        const char *net_auto = std::getenv("EOD_NETPLAY_AUTO");
        if (net_auto && net_auto[0]) return;
        ensure_context();
        // A hub the player already has open (quit / mode jump unwinding behind it) keeps its screen.
        if (g_open) return;
        if (g_menu) {
            g_menu->set_quick_rail(false);
            g_menu->set_tab(frontend::Tab::Play);
        }
        open_menu(true);
    });
}
const char *overlay_renderer_look_label(RendererLook look) {
    switch (look) {
    case RendererLook::Classic: return "RENDERER: CLASSIC";
    case RendererLook::Modern: return "RENDERER: REMASTER";
    case RendererLook::Original: return "RENDERER: ORIGINAL";
    }
    return "";
}
void overlay_show_renderer_look(RendererLook look) {
    if (!g_available) return;
    const uint64_t until = platform_time_us() + 2500000;
    g_renderer_notice.store((until << kRendererLookBits) | uint64_t(look), std::memory_order_relaxed);
}
bool overlay_menu_open() { return g_open || paint_studio::Studio::instance().is_open(); }
bool overlay_captures_input() { return g_open || g_release_wait || unified_results::active() || eod::editor::captures_input() || paint_studio::Studio::instance().is_open() || visual_inspector::is_active(); }
// Never hold the game when an online session is active (Hosting, Connecting, Lobby, or Racing): holding the EE
// thread freezes the local simulation, which desyncs multiplayer. Which tab is on screen never matters, so
// switching tabs never resumes a held game or its music; the network pump keeps running while the game is
// held (hold_for_menu draws the menu through overlay_frame, which polls the session).
bool overlay_paused() {
    if (netplay::session().active()) return false;
    if (eod::editor::captures_input()) return true;
    // a split-screen player lost their controller: hold the local match until they are back (or dismissed)
    if (g_open && g_menu && g_menu->lost_seat() >= 0) return true;
    // A quit / restart / mode jump unwinds the match behind the open hub: the game must keep running
    // until it reaches the main menu, or the race stays frozen under the menu (src/session_start.cpp).
    if (session_unwind_active()) return false;
    if (unified_results::active()) return true;  // the results view holds the game (main menu behind it)
    return g_open && g_config.pause_in_menu && !(g_menu && g_menu->error_active());
}
void overlay_toggle() { open_menu(!g_open); }
bool overlay_in_screenshots() {
    const char *e = getenv("EOD_SCREENSHOT_OVERLAY");
    return !(e && e[0] == '0');
}

bool overlay_key(int vk, bool down) {
    if (vk == 0x10) g_shift = down;
    if (vk == 0x11) g_ctrl = down;
    if (vk == 0x12) g_alt = down;
    if (!g_available) return false;
    if (paint_studio::Studio::instance().is_open()) {
        if (g_context) {
            ImGuiIO &io = ImGui::GetIO();
            io.AddKeyEvent(ImGuiMod_Ctrl, g_ctrl);
            io.AddKeyEvent(ImGuiMod_Shift, g_shift);
            io.AddKeyEvent(ImGuiMod_Alt, g_alt);
            const ImGuiKey ik = vk_to_imgui_key(vk);
            if (ik != ImGuiKey_None) io.AddKeyEvent(ik, down);
        }
        ps_handle_key(vk, down);
        return true;
    }
    // F10 toggles the native C++20 In-Engine World Editor.
    if (down && vk == 0x79) {
        if (!g_context) ensure_context();
        if (g_open) open_menu(false);
        eod::editor::toggle();
        play(eod::editor::is_open() ? frontend::Sound::Select : frontend::Sound::Back);
        return true;
    }
    if (eod::editor::is_open()) {
        if (g_context) {
            ImGuiIO &io = ImGui::GetIO();
            io.AddKeyEvent(ImGuiMod_Ctrl, g_ctrl);
            io.AddKeyEvent(ImGuiMod_Shift, g_shift);
            const ImGuiKey ik = vk_to_imgui_key(vk);
            if (ik != ImGuiKey_None) io.AddKeyEvent(ik, down);
        }
        if (down && eod::editor::handle_key(vk, g_ctrl, g_shift)) return true;
        if (eod::editor::captures_input()) return true;
    }
    if (visual_inspector::is_active()) {
        if (down && (vk == 0x1B || vk == 0x78)) {
            visual_inspector::set_active(false);
            play(frontend::Sound::Back);
            return true;
        }
        return true;
    }
    // F1 (and Cmd+, on the Mac) opens/closes the full menu. During gameplay (online or Unified Front-End
    // Career/Solo/Split-Screen), Esc opens the Screen D translucent Quick Pause Rail.
    const bool in_gameplay = netplay::session().event_active() ||
        (g_config.unified_frontend && g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0));
    if (!g_open && down && vk == 0x1B && in_gameplay) {
        if (!g_context) ensure_context();
        if (g_menu) g_menu->set_quick_rail(true);
        open_menu(true);
        play(frontend::Sound::Select);
        return true;
    }
    // The results view (menu closed) owns the keyboard: Enter/Esc continue to the hub, R restarts, arrows scroll;
    // F1 continues to the hub too, so the hub is never hidden behind the results.
    if (!g_open && unified_results::active()) {
        g_keys.push_back({vk == 0x70 ? 0x0D : vk, down});
        return true;
    }
    if (down && vk == 0x70) {
        if (!g_context) ensure_context();
        if (g_menu && (g_menu->error_active() || g_menu->online_modal_title())) return true;
        if (vk == 0x70 && g_open && g_menu && g_menu->rebinding() < 0) { open_menu(false); play(frontend::Sound::Back); return true; }
        if (!g_open) { open_menu(true); play(frontend::Sound::Select); return true; }
    }
    if (!g_open) return false;
    // Let the platform's focused F9 shortcut through during ordinary menu navigation.
    if (down && vk == 0x78 && g_menu && g_menu->rebinding() < 0 &&
        !g_menu->editing_text() && !g_menu->error_active()) return false;
    g_keys.push_back({vk, down});
    return true;
}
void overlay_char(unsigned c) {
    if (g_context && (eod::editor::captures_input() || paint_studio::Studio::instance().is_open())) {
        ImGui::GetIO().AddInputCharacter(c);
        return;
    }
    if (g_open) g_chars.push_back(c);
}
void overlay_paste(const char *utf8) { if (g_open && utf8) g_paste.append(utf8, strnlen(utf8, 256)); }
std::string overlay_copy_text() { return g_open && g_menu ? g_menu->copy_text() : std::string(); }
void overlay_mouse_move(float x, float y) {
    if (g_context && (eod::editor::is_open() || paint_studio::Studio::instance().is_open())) ImGui::GetIO().AddMousePosEvent(x, y);
    if (x == g_mx && y == g_my) return;
    g_mx = x;
    g_my = y;
    g_mouse_moved = true;
}
void overlay_mouse_button(bool down) {
    g_mouse_down = down;
    g_ps_ui.mouse_btn_ex[0] = down;
    if (g_context && (eod::editor::is_open() || paint_studio::Studio::instance().is_open())) {
        ImGui::GetIO().AddMouseButtonEvent(0, down);
        return;
    }
    if (visual_inspector::is_active()) {
        if (down) {
            trigger_visual_inspector_click(static_cast<int>(g_mx), static_cast<int>(g_my));
            play(frontend::Sound::Select);
        }
        return;
    }
    if (!down && g_dragging_slider) g_mouse_moved = true;
    if (down && g_status_retry_rect.contains(g_mx, g_my)) {
        if (eod::engine::retry_cook()) {
            g_status_retry_rect = {};
            play(frontend::Sound::Select);
        }
        return;
    }
    if (down && g_open) {
        g_click = true;
        g_glyphs = frontend::Glyphs::Keyboard;
    }
}
void overlay_mouse_button_ex(int button, bool down) {
    if (button == 0) {
        overlay_mouse_button(down);
        return;
    }
    if (button >= 0 && button < 3) g_ps_ui.mouse_btn_ex[button] = down;
    if (g_context && (eod::editor::is_open() || paint_studio::Studio::instance().is_open())) {
        ImGui::GetIO().AddMouseButtonEvent(button, down);
    }
}
void overlay_mouse_wheel(float dy) {
    if (paint_studio::Studio::instance().is_open()) {
        if (g_context) ImGui::GetIO().AddMouseWheelEvent(0.0f, dy);
        g_ps_ui.wheel_delta += dy;
        return;
    }
    if (g_context && eod::editor::captures_input()) {
        ImGui::GetIO().AddMouseWheelEvent(0.0f, dy);
        return;
    }
    if (g_open) g_wheel += dy;
}

void overlay_show_error(const std::string &title, const std::string &message, bool offer_disc, OverlayDiscHandler handler) {
    g_available = true;
    ensure_context();
    load_menu_art();
    g_disc_handler = handler;
    g_error_result = 0;
    g_menu->show_error(title, message, offer_disc);
    g_open = true;
}
bool overlay_fatal_screen(const std::string &title, const std::string &message) {
    if (!g_available) return false;  // Renderer startup failed before the overlay could draw.
    g_fatal_screen = true;
    ensure_context();
    load_menu_art();
    g_disc_handler = nullptr;
    g_error_result = 0;
    g_menu->show_error(title, message, false, true);
    g_open = true;
    // The game is stopped for good: this is the same hold as the in-game menu's (kernel.cpp).
    while (g_error_result == 0) {
        gs_overlay_redraw();
        platform_sleep_us(16000);
        if (!platform_pump()) app_exit(0);
        overlay_frame();
    }
    return true;
}
int overlay_error_result() { return g_error_result; }

void overlay_show_online() {
    if (!g_available) return;
    ensure_context();
    if (!g_open) { open_menu(true); play(frontend::Sound::Select); }
    if (g_menu) {
        g_menu->set_quick_rail(false);
        g_menu->set_tab(frontend::Tab::Play);
        g_menu->set_session_kind(game_frontend::SessionKind::Online);
    }
}

void overlay_resume_join(const game_frontend::Command &command) {
    g_resumed_invite = std::make_unique<game_frontend::Command>(command);
    netplay::session().submit(command);
}

// Developer test hook: EOD_MENU_SCRIPT="FRAME:ROW[:left|right],..." presses a menu row by its id at a presented
// frame (game vblanks plus frames drawn while the menu holds the game), through the menu's own input path.
static void menu_script(frontend::Input &in) {
    struct Step { uint64_t frame; std::string id; int dx; bool done; };
    static std::vector<Step> steps;
    static bool parsed = false;
    if (!parsed) {
        parsed = true;
        if (const char *e = getenv("EOD_MENU_SCRIPT")) {
            std::string all = e;
            for (size_t pos = 0; pos < all.size();) {
                size_t end = all.find(',', pos);
                if (end == std::string::npos) end = all.size();
                const std::string item = all.substr(pos, end - pos);
                pos = end + 1;
                const size_t c1 = item.find(':');
                if (c1 == std::string::npos) continue;
                const size_t c2 = item.rfind(':');
                Step st{strtoull(item.c_str(), nullptr, 10), item.substr(c1 + 1), 0, false};
                if (c2 != c1) {
                    const std::string tail = item.substr(c2 + 1);
                    if (tail == "left" || tail == "right") { st.dx = tail == "left" ? -1 : 1; st.id = item.substr(c1 + 1, c2 - c1 - 1); }
                }
                steps.push_back(st);
            }
        }
    }
    if (steps.empty() || !g_open || !g_menu) return;
    const uint64_t frame = kernel_vblank_count() + kernel_menu_hold_frames();
    for (Step &st : steps) {
        if (st.done || frame < st.frame) continue;
        st.done = true;
        bool found = false;
        for (int t = 0; t < (int)frontend::Tab::Count && !found; t++) {
            const auto &rows = g_menu->rows_for((frontend::Tab)t);
            for (size_t i = 0; i < rows.size(); i++) {
                if (rows[i].id != st.id) continue;
                g_menu->set_tab((frontend::Tab)t);
                g_menu->select((int)i);
                if (st.dx) in.dx = st.dx; else in.accept = true;
                found = true;
                break;
            }
        }
        fprintf(stderr, "[menu] script frame=%llu row=%s %s\n", (unsigned long long)frame, st.id.c_str(), found ? "pressed" : "NOT FOUND");
        return;   // one step per frame
    }
}

void overlay_frame() {
    static const bool menu_trace = getenv("EOD_MENU_TRACE") != nullptr;
    const uint64_t poll_t0 = menu_trace ? platform_time_us() : 0;
    struct FrameClock {  // developer trace: a menu frame that holds the game thread (the app's main thread)
        uint64_t t0; bool on;
        ~FrameClock() { if (on && platform_time_us() - t0 > 50000) fprintf(stderr, "[menu] STALL: menu frame took %llu ms\n", (unsigned long long)((platform_time_us() - t0) / 1000)); }
    } frame_clock{poll_t0, menu_trace};
    netplay::session().poll();   // network pump: every vblank, also with the menu closed or headless
    session_unwind_watchdog_tick();
    {
        std::string banner_text;
        int banner_ms = 0;
        if (mutator_hooks::consume_banner(banner_text, banner_ms)) {
            platform_show_hud_banner(banner_text.c_str(), banner_ms);
        }
    }
    if (menu_trace && platform_time_us() - poll_t0 > 50000)
        fprintf(stderr, "[menu] STALL: network pump held the game thread %llu ms\n", (unsigned long long)((platform_time_us() - poll_t0) / 1000));
    static const bool trace_names = std::getenv("EOD_NETPLAY_TEST_NAMES") != nullptr;
    if (!g_available && !trace_names) {
        if (unified_results::eve_pick_active()) unified_results::eve_pick_answer(-2);
        return;
    }
    if (g_available && g_editor_return_to_menu && !eod::editor::is_open()) {
        g_editor_return_to_menu = false;
        ensure_context();
        open_menu(true);
    }
    if (g_available && g_resumed_invite) {
        overlay_show_online();
        g_menu->remember_join(*g_resumed_invite);
        g_resumed_invite.reset();
    }
    const auto tags = (!g_open || trace_names) ? netplay::session().driver_tags() : std::vector<netplay::names::Tag>{};
    if (!g_available) {
        if (unified_results::eve_pick_active()) unified_results::eve_pick_answer(-2);
        return;
    }
    const uint64_t renderer_notice = g_renderer_notice.load(std::memory_order_relaxed);
    const bool show_renderer_look = renderer_notice && (renderer_notice >> kRendererLookBits) > platform_time_us();
    const auto msnap = mutator_hooks::copy_render_snapshot();
    const bool mutator_hud_visible = msnap.hud.visible &&
        (netplay::session().event_active() || (g_ram && ee_r32(0x0048522C) != 0 && ee_r32(0x003CF194) != 0));
    if (!g_context) {
        // the chord before the first use (no context yet: nothing else to do)
        bool toggled = false;
        for (int p = 0; p < 4; p++) {
            HostPadState s;
            overlay_platform_pad(p, &s);
            if (g_pads[p].update(s).toggle) toggled = true;
        }
        if (toggled || g_open) { ensure_context(); g_open = false; open_menu(true); play(frontend::Sound::Select); }
        if (!g_open && !unified_results::active() && !eod::editor::is_open() && !paint_studio::Studio::instance().is_open() && eod::engine::status_line().empty() && !g_config.show_fps && !show_renderer_look && !mutator_hud_visible && netplay::session().strip().empty() && tags.empty()) return;
    }
    ensure_context();
    refresh_host();
    // import thread finished?
    if (g_import_state == 2 || g_import_state == 3) {
        if (g_import.joinable()) g_import.join();
        if (g_import_state == 2) g_error_result = 1;
        else g_menu->show_error(g_menu->error_title(), g_import_error, true);
        g_import_state = 0;
    }
    bool toggled = false;
    frontend::Input in = gather_input(toggled);
    menu_script(in);
    if (!paint_studio::Studio::instance().is_open()) {
        std::string act_id;
        {
            std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
            act_id.swap(g_pending_activate_id);
        }
        if (!act_id.empty() && g_open && g_menu) {
            const auto &rows = g_menu->rows();
            for (size_t i = 0; i < rows.size(); ++i) {
                if (rows[i].id == act_id && rows[i].enabled && rows[i].kind != frontend::RowKind::Header) {
                    g_menu->select(static_cast<int>(i));
                    in.accept = true;
                    break;
                }
            }
        }
    }
    g_menu->set_time_ms(platform_time_us() / 1000);
    {
        std::string picked;
        if (overlay_platform_picked_file(picked) && !picked.empty()) {
            if (g_ps_ui.pending_import_png && paint_studio::Studio::instance().is_open()) {
                g_ps_ui.pending_import_png = false;
                if (paint_studio::Studio::instance().import_png(picked)) {
                    ps_show_toast("Imported PNG: " + picked);
                } else {
                    ps_show_toast("Import PNG failed");
                }
            } else {
                g_ps_ui.pending_import_png = false;
                g_menu->import_mod_file(picked);
            }
        }
    }
    // split-screen: a seated controller unplugged mid-match opens the notice; reconnect/takeover closes it
    apply(g_menu->watch_match(in, local_gameplay()));
    if (unified_results::eve_pick_take_open()) {  // Career Choose Eve: the CAREER tab lists the Eves
        g_menu->set_quick_rail(false);
        open_menu(true);
        g_menu->set_tab(frontend::Tab::Play);
        g_menu->set_session_kind(game_frontend::SessionKind::Career);
    }
    const bool results_open = unified_results::active() && !g_open;
    if (results_open) {  // the results view owns the input until Continue / Restart
        unified_results::update(in);
        if (!unified_results::active()) {
            g_release_wait = true;
            play(frontend::Sound::Select);
            // A finished match's results (shown at the main menu, src/session_start.cpp f_002A1298): Continue
            // opens the hub, Restart reruns the same match.
            // A Career Eve view (src/session_start.cpp) is answered by the waiting game loop itself.
            const unified_results::Choice choice = unified_results::game_owned() ? unified_results::Choice::None
                                                                                 : unified_results::take_choice();
            const bool gameplay = g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0);
            if (!gameplay && choice == unified_results::Choice::Restart) {
                netplay::session().submit({game_frontend::Command::Kind::InstantRematch});
            } else if (!gameplay && choice == unified_results::Choice::Continue && g_config.unified_frontend) {
                g_menu->set_quick_rail(false);
                g_menu->set_tab(frontend::Tab::Play);
                open_menu(true);
            }
        }
    } else if (toggled && !paint_studio::Studio::instance().is_open() && !g_menu->error_active() && !g_menu->online_modal_title()) {
        open_menu(!g_open);
        play(g_open ? frontend::Sound::Select : frontend::Sound::Back);
    } else if (g_open && g_import_state != 1) {
        apply(g_menu->update(in));
    }
    if (menu_trace && g_open) {  // developer trace: the focused card / row / browser item, per change
        static std::string last_focus;
        std::string focus;
        const auto sub = g_menu->sub_screen();
        if (g_menu->home_hub_open()) focus = "hub card " + std::to_string(g_menu->home_selected());
        else if (g_menu->tab() == frontend::Tab::Play && (sub == frontend::Menu::SubScreen::ModeBrowser || sub == frontend::Menu::SubScreen::MapBrowser)) {
            const auto items = g_menu->browser_items();
            const int b = g_menu->browser_selected();
            focus = "browser " + std::to_string(b) + "/" + std::to_string(items.size()) + " " + (b >= 0 && b < (int)items.size() ? items[b].id : "?");
        } else {
            const auto &rows = g_menu->rows_for(g_menu->tab());
            const int r = g_menu->selected();
            focus = "row " + std::to_string(r) + "/" + std::to_string(rows.size()) + " " + (r >= 0 && r < (int)rows.size() ? rows[r].id + " = " + rows[r].value : "?");
        }
        if (focus != last_focus) { last_focus = focus; fprintf(stderr, "[menu] focus %s\n", focus.c_str()); }
    }
    if (menu_trace) {  // developer trace: menu tab and whether the game is held, per change
        static int last = -1;
        const int now = g_open ? (int)g_menu->tab() * 2 + (overlay_paused() ? 1 : 0) : -1;
        if (now != last) {
            last = now;
            fprintf(stderr, "[menu] open=%d tab=%d paused=%d vblank=%llu\n", (int)g_open, g_open ? (int)g_menu->tab() : -1,
                    (int)overlay_paused(), (unsigned long long)kernel_vblank_count());
        }
    }
    if (g_release_wait) {
        bool any = false;
        for (int p = 0; p < 4; p++) {
            HostPadState s;
            overlay_platform_pad(p, &s);
            any |= s.connected && s.buttons;
        }
        any |= overlay_platform_keys_held();  // e.g. the Esc/Enter that closed the menu: not a game press
        if (!any) g_release_wait = false;
    }
    const std::string strip = netplay::session().strip();
    const auto *event_results = netplay::session().event_results();
    // First-launch cook / cooked-file check (src/core/engine.h), drawn over the hub and the game.
    const std::string engine_status = eod::engine::status_line();
    const eod::engine::Status engine_state = eod::engine::status();
    const std::vector<std::string> speakers = netplay::session().speakers();
    const bool paint_studio_open = paint_studio::Studio::instance().is_open();
    const bool inspect_active = visual_inspector::is_active();
    const std::string inspect_toast = visual_inspector::toast_message(platform_time_us());
    if (!g_open && !results_open && !eod::editor::is_open() && !paint_studio_open && !inspect_active && inspect_toast.empty() && engine_status.empty() && !g_config.show_fps && !show_renderer_look && !mutator_hud_visible && strip.empty() && speakers.empty() && !event_results && tags.empty()) {
        g_status_retry_rect = {};
        publish_ui_tree("gameplay", {});
#ifdef TRACY_ENABLE
        constexpr bool kTracyOn = true;
#else
        constexpr bool kTracyOn = false;
#endif
        const uint64_t now_idle = platform_time_us();
        const float dt_ms_idle = (g_last_time && now_idle > g_last_time)
                                     ? std::clamp(static_cast<float>(now_idle - g_last_time) / 1000.0f, 0.0f, 250.0f)
                                     : 0.0f;
        eod::live_link::update_runtime_telemetry(detect_renderer_backend(), kTracyOn, dt_ms_idle);
        if (g_published_any) {
            g_published_any = false;
            std::lock_guard<std::mutex> lk(g_pub_mtx);
            g_pub = OverlayDraw();
            g_pub_new = true;
            g_pub_hash = 0;
            g_changed = true;
        }
        return;
    }
    ImGuiIO &io = ImGui::GetIO();
    int w, h;
    display_size(w, h);
    io.DisplaySize = ImVec2((float)w, (float)h);
    uint64_t now = platform_time_us();
    io.DeltaTime = g_last_time && now > g_last_time ? (float)(now - g_last_time) / 1e6f : 1.0f / 60.0f;
    if (io.DeltaTime > 0.25f || io.DeltaTime <= 0) io.DeltaTime = 1.0f / 60.0f;
    g_last_time = now;
    ImGui::NewFrame();
    frontend_draw::Ctx c;
    c.font = g_font_main;
    c.w = (float)w;
    c.h = (float)h;
    c.dt = io.DeltaTime;
    c.glyphs = g_glyphs;
    c.version = EOD_RECOMP_VERSION;
    if (g_import_state == 1) c.busy = "INSTALLING YOUR DISC...";
    ImDrawList *dl = ImGui::GetForegroundDrawList();
    if (!g_open && !tags.empty()) {
        const int requested = presentation::requested.load(std::memory_order_relaxed);
        const int eff_aspect = g_config.aspect == "display"
                                   ? drawable_aspect(w, h)
                                   : (requested >= 0 ? requested : display_aspect(g_config.aspect, presentation::active_drawable()));
        const auto rect = display_rect(eff_aspect, w, h);
        const float scale = rect.height / 720.f;
        for (const auto &tag : tags) {
            const float size = scale * (15.f + 12.f / (1.f + tag.distance / 18.f));
            const ImVec2 text = g_font_main->CalcTextSizeA(size, FLT_MAX, 0.f, tag.name.c_str());
            const float x = rect.x + tag.x * rect.width - text.x * 0.5f;
            const float y = rect.y + tag.y * rect.height - text.y - 3.f * scale;
            dl->PushClipRect(ImVec2(rect.x, rect.y), ImVec2(rect.x + rect.width, rect.y + rect.height), true);
            dl->AddRectFilled(ImVec2(x - 4.f * scale, y - scale), ImVec2(x + text.x + 4.f * scale, y + text.y + scale),
                              IM_COL32(14, 12, 10, 180), 3.f * scale);
            dl->AddText(g_font_main, size, ImVec2(x, y), IM_COL32(255, 250, 238, 255), tag.name.c_str());
            dl->PopClipRect();
        }
    }
    if (paint_studio_open) {
        g_hits.clear();
        draw_paint_studio_ui(w, h, io.DeltaTime, dl);
    } else if (eod::editor::is_open()) {
        g_hits.clear();
        publish_ui_tree("world_editor", {});
        eod::editor::draw_overlay((float)w, (float)h);
    } else if (g_open) {
        frontend_draw::draw_menu(dl, *g_menu, c, g_hits);
        std::vector<OverlayUiWidget> widgets;
        widgets.reserve(g_hits.size());
        static const char *kNavNames[7] = {"HOME", "CAREER", "QUICK RACE", "MULTIPLAYER", "MODS", "SETTINGS", "CHEATS"};
        static const char *kHomeCards[5] = {"CONTINUE CAREER", "MULTIPLAYER", "QUICK RACE", "TRACK EDITOR", "SETTINGS & GRAPHICS"};
        static const char *kMultiCards[3] = {"QUICK MATCH", "SERVER BROWSER", "CREATE SERVER"};
        static const char *kRuleTabs[4] = {"MODE RULES", "FEATS & WEAPONS", "PHYSICS & SCALE", "BOTS & ROLES"};
        static const char *kModeCats[4] = {"ALL", "RETAIL", "PARTY & ARENA", "MY CUSTOM MODES"};
        static const char *kMapCats[3] = {"ALL MAPS", "RETAIL TRACKS", "CUSTOM MAPS (.EODMAP)"};
        static const char *kCarCats[7] = {"ALL", "COMPACT", "MIDSIZE", "MUSCLE", "SPECIAL", "TRAILERS", "MODDED"};
        const auto &rows = g_menu->rows();
        const auto browser_items = (g_menu->sub_screen() == frontend::Menu::SubScreen::ModeBrowser ||
                                    g_menu->sub_screen() == frontend::Menu::SubScreen::MapBrowser ||
                                    g_menu->sub_screen() == frontend::Menu::SubScreen::CarBrowser)
                                       ? g_menu->browser_items()
                                       : std::vector<frontend::Menu::BrowserItem>{};
        const auto &mod_cards = g_menu->mod_manager().cards();
        std::vector<uint8_t> row_emitted(rows.size(), 0);
        bool any_row_emitted = false;
        for (const auto &ht : g_hits) {
            const float hw = ht.x1 - ht.x0, hh = ht.y1 - ht.y0;
            if (hw <= 0.0f || hh <= 0.0f) continue;
            OverlayUiWidget wd;
            wd.x = ht.x0; wd.y = ht.y0; wd.w = hw; wd.h = hh;
            switch (ht.kind) {
            case frontend_draw::HitHomeNav:
                wd.id = "nav:" + std::to_string(ht.index);
                wd.label = (ht.index >= 0 && ht.index < 7) ? kNavNames[ht.index] : wd.id;
                wd.role = "tab";
                wd.selected = (g_menu->nav_index() == ht.index);
                break;
            case frontend_draw::HitHomeCard:
                wd.id = "home_card:" + std::to_string(ht.index);
                wd.label = (ht.index >= 0 && ht.index < 5) ? kHomeCards[ht.index] : wd.id;
                wd.role = "card";
                wd.selected = (g_menu->home_selected() == ht.index);
                break;
            case frontend_draw::HitMultiCard:
                wd.id = "multi_card:" + std::to_string(ht.index);
                wd.label = (ht.index >= 0 && ht.index < 3) ? kMultiCards[ht.index] : wd.id;
                wd.role = "card";
                wd.selected = (g_menu->multi_selected() == ht.index);
                break;
            case frontend_draw::HitTab:
                wd.id = "tab:" + std::to_string(ht.index);
                wd.label = frontend::tab_name(static_cast<frontend::Tab>(ht.index));
                wd.role = "tab";
                wd.selected = (static_cast<int>(g_menu->tab()) == ht.index);
                break;
            case frontend_draw::HitSubTab:
                wd.id = "rules_tab:" + std::to_string(ht.index);
                wd.label = (ht.index >= 0 && ht.index < 4) ? kRuleTabs[ht.index] : wd.id;
                wd.role = "tab";
                wd.selected = (g_menu->rules_tab() == ht.index);
                break;
            case frontend_draw::HitBrowserCat:
                wd.id = "browser_cat:" + std::to_string(ht.index);
                if (g_menu->sub_screen() == frontend::Menu::SubScreen::CarBrowser && ht.index >= 0 && ht.index < 7)
                    wd.label = kCarCats[ht.index];
                else if (g_menu->sub_screen() == frontend::Menu::SubScreen::MapBrowser && ht.index >= 0 && ht.index < 3)
                    wd.label = kMapCats[ht.index];
                else if (ht.index >= 0 && ht.index < 4)
                    wd.label = kModeCats[ht.index];
                else
                    wd.label = wd.id;
                wd.role = "pill";
                wd.selected = (g_menu->browser_category() == ht.index);
                break;
            case frontend_draw::HitBrowserTile:
                if (ht.index >= 0 && static_cast<size_t>(ht.index) < browser_items.size()) {
                    wd.id = browser_items[static_cast<size_t>(ht.index)].id;
                    wd.label = browser_items[static_cast<size_t>(ht.index)].title;
                } else {
                    wd.id = "browser_tile:" + std::to_string(ht.index);
                    wd.label = wd.id;
                }
                wd.role = "card";
                wd.selected = (g_menu->browser_selected() == ht.index);
                break;
            case frontend_draw::HitRow:
            case frontend_draw::HitLeft:
            case frontend_draw::HitRight:
            case frontend_draw::HitSlider:
                if (ht.index >= 0 && static_cast<size_t>(ht.index) < rows.size()) {
                    const auto &row = rows[static_cast<size_t>(ht.index)];
                    if (ht.kind == frontend_draw::HitRow) {
                        row_emitted[static_cast<size_t>(ht.index)] = 1;
                        any_row_emitted = true;
                    }
                    wd.id = row.id + (ht.kind == frontend_draw::HitLeft ? ":prev"
                                     : ht.kind == frontend_draw::HitRight ? ":next"
                                     : ht.kind == frontend_draw::HitSlider ? ":slider" : "");
                    wd.label = row.label + (ht.kind == frontend_draw::HitLeft ? " <"
                                          : ht.kind == frontend_draw::HitRight ? " >" : "");
                    wd.role = (ht.kind == frontend_draw::HitSlider) ? "slider"
                            : (ht.kind != frontend_draw::HitRow) ? "button"
                            : (row.kind == frontend::RowKind::Action) ? "button"
                            : (row.kind == frontend::RowKind::Toggle) ? "toggle"
                            : (row.kind == frontend::RowKind::Choice) ? "choice"
                            : (row.kind == frontend::RowKind::Check) ? "checkbox" : "row";
                    wd.enabled = row.enabled;
                    wd.selected = (g_menu->selected() == ht.index && ht.kind == frontend_draw::HitRow);
                } else {
                    wd.id = "row:" + std::to_string(ht.index);
                    wd.label = wd.id;
                    wd.role = "row";
                }
                break;
            case frontend_draw::HitModSection:
                wd.id = "mod_section:" + std::to_string(ht.index);
                wd.label = frontend::mod_section_label(static_cast<frontend::ModSection>(ht.index));
                wd.role = "tab";
                wd.selected = (static_cast<int>(g_menu->mod_manager().section()) == ht.index);
                break;
            case frontend_draw::HitModFilter:
                wd.id = "mod_filter:" + std::to_string(ht.index);
                wd.label = frontend::mod_filter_label(static_cast<frontend::ModFilter>(ht.index));
                wd.role = "pill";
                wd.selected = (static_cast<int>(g_menu->mod_manager().filter()) == ht.index);
                break;
            case frontend_draw::HitModCard:
                if (ht.index >= 0 && static_cast<size_t>(ht.index) < mod_cards.size()) {
                    wd.id = "mod:" + mod_cards[static_cast<size_t>(ht.index)].key;
                    wd.label = mod_cards[static_cast<size_t>(ht.index)].title;
                } else {
                    wd.id = "mod_card:" + std::to_string(ht.index);
                    wd.label = wd.id;
                }
                wd.role = "card";
                wd.selected = (g_menu->mod_manager().focus() == ht.index);
                break;
            case frontend_draw::HitConfirm:
                wd.id = "confirm:" + std::to_string(ht.index);
                wd.label = (ht.index == 0) ? "CANCEL" : "CONFIRM";
                wd.role = "button";
                break;
            }
            widgets.push_back(std::move(wd));
        }
        // Expose scrolled-off-screen actionable rows (e.g. qr_jump_hub in Career Quick Rail)
        // with zero rect so ui.activate routes through overlay_ui_activate cleanly.
        if (any_row_emitted) {
            for (size_t i = 0; i < rows.size(); ++i) {
                if (row_emitted[i]) continue;
                const auto &row = rows[i];
                if (row.kind == frontend::RowKind::Header || row.id.empty()) continue;
                OverlayUiWidget wd;
                wd.id = row.id;
                wd.label = row.label;
                wd.role = (row.kind == frontend::RowKind::Action) ? "button"
                        : (row.kind == frontend::RowKind::Toggle) ? "toggle"
                        : (row.kind == frontend::RowKind::Choice) ? "choice"
                        : (row.kind == frontend::RowKind::Check) ? "checkbox" : "row";
                wd.x = wd.y = wd.w = wd.h = 0.0f;
                wd.enabled = row.enabled;
                wd.selected = (g_menu->selected() == static_cast<int>(i));
                widgets.push_back(std::move(wd));
            }
        }
        const std::string scr = g_menu->quick_rail_open() ? "quick_rail"
                              : g_menu->home_hub_open() ? "home_hub"
                              : g_menu->multiplayer_hub_open() ? "multiplayer_hub"
                              : "unified_menu";
        publish_ui_tree(scr, std::move(widgets));
    } else if (results_open) {
        frontend_draw::draw_results(dl, *g_menu, c, g_hits);
        publish_ui_tree("results", {});
    } else {
        g_hits.clear();
        publish_ui_tree("gameplay", {});
    }
#ifdef TRACY_ENABLE
    eod::live_link::update_runtime_telemetry(detect_renderer_backend(), true, io.DeltaTime * 1000.0f);
#else
    eod::live_link::update_runtime_telemetry(detect_renderer_backend(), false, io.DeltaTime * 1000.0f);
#endif
    if (!g_open && mutator_hud_visible) {
        const auto &mh = msnap.hud;
        const bool tips_beacon = ((mh.active_rule_flags & mutator::RF_TIPS_TAG) != 0) &&
            mh.tips_in_slot < mutator::kMaxSlots;
        // 3D-projected trigger zones, shrinking Battle Royale storm ring, CTF flags, chain tethers & Tips "IN!" beacon
        if (msnap.world_camera.valid &&
            (!msnap.triggers.empty() || !msnap.chains.empty() || tips_beacon)) {
            const int requested = presentation::requested.load(std::memory_order_relaxed);
            const auto rect = display_rect(requested >= 0 ? requested : display_aspect(g_config.aspect, presentation::active_drawable()), w, h);
            const auto &wc = msnap.world_camera;
            netplay::names::Camera cam{};
            for (int i = 0; i < 3; ++i) {
                cam.position[i] = wc.position[i];
                for (int j = 0; j < 3; ++j) cam.axes[i][j] = wc.axes[i][j];
            }
            cam.horizontal_scale = wc.horizontal_scale;
            cam.vertical_scale = wc.vertical_scale;
            cam.width = wc.width;
            cam.height = wc.height;

            auto proj_screen = [&](float wx, float wy, float wz, ImVec2 &out_pt) -> bool {
                netplay::names::Tag tg;
                if (!netplay::names::project(cam, {wx, wy, wz}, tg)) return false;
                out_pt = ImVec2(rect.x + tg.x * rect.width, rect.y + tg.y * rect.height);
                return true;
            };
            auto rgba_to_u32 = [](uint32_t rgba, uint8_t alpha_override = 0) -> ImU32 {
                const uint8_t r = (uint8_t)((rgba >> 16) & 0xFF);
                const uint8_t g = (uint8_t)((rgba >> 8) & 0xFF);
                const uint8_t b = (uint8_t)(rgba & 0xFF);
                const uint8_t a = alpha_override ? alpha_override : (uint8_t)((rgba >> 24) & 0xFF);
                return IM_COL32(r, g, b, a);
            };

            dl->PushClipRect(ImVec2(rect.x, rect.y), ImVec2(rect.x + rect.width, rect.y + rect.height), true);
            const float line_scale = std::max(1.0f, rect.height / 720.f);

            for (const auto &tr : msnap.triggers) {
                if (!tr.active) continue;
                const ImU32 col = rgba_to_u32(tr.color_rgba, 220);
                const ImU32 col_hi = rgba_to_u32(tr.color_rgba, 110);
                if (tr.kind == mutator::TriggerKind::RingOut || tr.kind == mutator::TriggerKind::Cylinder ||
                    tr.kind == mutator::TriggerKind::Sphere) {
                    constexpr int kSegs = 48;
                    const float wall_h = (tr.kind == mutator::TriggerKind::RingOut) ? 14.0f : std::min(tr.extents[1], 10.0f);
                    for (int i = 0; i < kSegs; ++i) {
                        const float a0 = (2.0f * 3.14159265f * i) / kSegs;
                        const float a1 = (2.0f * 3.14159265f * (i + 1)) / kSegs;
                        const float x0 = tr.center[0] + std::cos(a0) * tr.radius;
                        const float z0 = tr.center[2] + std::sin(a0) * tr.radius;
                        const float x1 = tr.center[0] + std::cos(a1) * tr.radius;
                        const float z1 = tr.center[2] + std::sin(a1) * tr.radius;
                        ImVec2 p0, p1, q0, q1;
                        if (proj_screen(x0, tr.center[1] + 0.5f, z0, p0) && proj_screen(x1, tr.center[1] + 0.5f, z1, p1)) {
                            dl->AddLine(p0, p1, col, 2.5f * line_scale);
                        }
                        if (proj_screen(x0, tr.center[1] + wall_h, z0, q0) && proj_screen(x1, tr.center[1] + wall_h, z1, q1)) {
                            dl->AddLine(q0, q1, col_hi, 1.5f * line_scale);
                        }
                        if ((i % 4) == 0 && proj_screen(x0, tr.center[1] + 0.5f, z0, p0) && proj_screen(x0, tr.center[1] + wall_h, z0, q0)) {
                            dl->AddLine(p0, q0, col_hi, 1.5f * line_scale);
                        }
                    }
                } else if (tr.kind == mutator::TriggerKind::OBB) {
                    const float c = std::cos(tr.yaw_rad), s = std::sin(tr.yaw_rad);
                    const float hx = tr.extents[0], hz = tr.extents[2];
                    const float sx[4] = {-hx, hx, hx, -hx}, sz[4] = {-hz, -hz, hz, hz};
                    ImVec2 lo[4], hi[4];
                    bool lo_ok[4], hi_ok[4];
                    for (int k = 0; k < 4; ++k) {
                        const float wx = tr.center[0] + sx[k] * c - sz[k] * s;
                        const float wz = tr.center[2] + sx[k] * s + sz[k] * c;
                        lo_ok[k] = proj_screen(wx, tr.center[1] + 0.4f, wz, lo[k]);
                        hi_ok[k] = proj_screen(wx, tr.center[1] + std::min(tr.extents[1], 8.0f), wz, hi[k]);
                    }
                    for (int k = 0; k < 4; ++k) {
                        const int nk = (k + 1) & 3;
                        if (lo_ok[k] && lo_ok[nk]) dl->AddLine(lo[k], lo[nk], col, 2.5f * line_scale);
                        if (hi_ok[k] && hi_ok[nk]) dl->AddLine(hi[k], hi[nk], col_hi, 1.5f * line_scale);
                        if (lo_ok[k] && hi_ok[k]) dl->AddLine(lo[k], hi[k], col_hi, 1.5f * line_scale);
                    }
                } else if (tr.kind == mutator::TriggerKind::Flag) {
                    ImVec2 base, top;
                    if (proj_screen(tr.center[0], tr.center[1], tr.center[2], base) &&
                        proj_screen(tr.center[0], tr.center[1] + 4.5f, tr.center[2], top)) {
                        dl->AddLine(base, top, IM_COL32(255, 230, 80, 240), 2.5f * line_scale);
                        const float d = 9.0f * line_scale;
                        ImVec2 dia[4] = {ImVec2(top.x, top.y - d), ImVec2(top.x + d, top.y),
                                         ImVec2(top.x, top.y + d), ImVec2(top.x - d, top.y)};
                        dl->AddConvexPolyFilled(dia, 4, col);
                    }
                }
            }

            // Glowing spring-damper chain tethers between linked cars
            for (const auto &ch : msnap.chains) {
                const uint32_t ca = netplay_car::car_of_slot(ch.slot_a);
                const uint32_t cb = netplay_car::car_of_slot(ch.slot_b);
                if (!ca || !cb || ca > EE_RAM_SIZE - 0x94u || cb > EE_RAM_SIZE - 0x94u) continue;
                auto rflt = [](uint32_t a) { uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; };
                const float ax = rflt(ca + 0x88u), ay = rflt(ca + 0x8Cu) + 0.8f, az = rflt(ca + 0x90u);
                const float bx = rflt(cb + 0x88u), by = rflt(cb + 0x8Cu) + 0.8f, bz = rflt(cb + 0x90u);
                const float dist = std::sqrt((bx - ax) * (bx - ax) + (by - ay) * (by - ay) + (bz - az) * (bz - az));
                const bool taut = dist > ch.rest_len_m;
                const ImU32 chain_col = taut ? IM_COL32(255, 96, 48, 245) : IM_COL32(245, 200, 90, 215);
                ImVec2 pa, pb;
                if (proj_screen(ax, ay, az, pa) && proj_screen(bx, by, bz, pb)) {
                    dl->AddLine(pa, pb, chain_col, (taut ? 4.0f : 2.5f) * line_scale);
                }
            }

            // Pulsing 3D red vertical beacon beam + diamond + "IN!" label above current Tips tagger
            if (tips_beacon && g_ram) {
                const uint32_t in_car = netplay_car::car_of_slot(mh.tips_in_slot);
                if (in_car && in_car <= EE_RAM_SIZE - 0x94u) {
                    auto rflt = [](uint32_t a) { uint32_t u = ee_r32(a); float f; std::memcpy(&f, &u, 4); return f; };
                    const float cx = rflt(in_car + 0x88u), cy = rflt(in_car + 0x8Cu), cz = rflt(in_car + 0x90u);
                    const float pulse = 0.5f + 0.5f * static_cast<float>(std::sin(static_cast<double>(now / 1000) * 0.012));
                    ImVec2 p_base, p_top;
                    if (proj_screen(cx, cy + 1.2f, cz, p_base) &&
                        proj_screen(cx, cy + 8.5f + 1.5f * pulse, cz, p_top)) {
                        const uint8_t glow_a = static_cast<uint8_t>(110 + static_cast<int>(120.f * pulse));
                        dl->AddLine(p_base, p_top, IM_COL32(255, 40, 40, glow_a), (7.5f + 3.0f * pulse) * line_scale);
                        dl->AddLine(p_base, p_top, IM_COL32(255, 225, 190, 240), 2.5f * line_scale);
                        const float d = (10.f + 4.f * pulse) * line_scale;
                        ImVec2 dia[4] = {ImVec2(p_top.x, p_top.y - d), ImVec2(p_top.x + d, p_top.y),
                                         ImVec2(p_top.x, p_top.y + d), ImVec2(p_top.x - d, p_top.y)};
                        dl->AddConvexPolyFilled(dia, 4, IM_COL32(255, 48, 48, 245));
                        dl->AddPolyline(dia, 4, IM_COL32(255, 245, 220, 255), ImDrawFlags_Closed, 2.0f * line_scale);
                        const float lbl_px = 18.f * line_scale;
                        const char *lbl = "IN!";
                        const ImVec2 lsz = g_font_main->CalcTextSizeA(lbl_px, FLT_MAX, 0.f, lbl);
                        const float lx = p_top.x - lsz.x * 0.5f;
                        const float ly = p_top.y - d - lsz.y - 6.f * line_scale;
                        dl->AddRectFilled(ImVec2(lx - 6.f * line_scale, ly - 2.f * line_scale),
                                          ImVec2(lx + lsz.x + 6.f * line_scale, ly + lsz.y + 2.f * line_scale),
                                          IM_COL32(180, 18, 18, 230), 4.f * line_scale);
                        dl->AddText(g_font_main, lbl_px, ImVec2(lx, ly), IM_COL32(255, 255, 255, 255), lbl);
                    }
                }
            }
            dl->PopClipRect();
        }

        const float scale = (float)h / 720.f;
        const float title_px = 20.f * scale;
        const float sub_px = 14.f * scale;
        const float pad_x = 16.f * scale, pad_y = 8.f * scale;

        char header[160];
        if (mh.active_rule_flags & mutator::RF_TIPS_TAG) {
            if (mh.local_role == mutator::RoleId::Tagger && mh.tips_in_slot < mutator::kMaxSlots) {
                std::snprintf(header, sizeof(header), "YOU'RE IN!  |  FUSE %.1fs", mh.tips_fuse_sec);
            } else if (mh.tips_in_slot < mutator::kMaxSlots) {
                std::snprintf(header, sizeof(header), "RUN!  |  ALIVE: %u  |  FUSE %.1fs",
                              (unsigned)mh.tips_alive_count, mh.tips_fuse_sec);
            } else {
                std::snprintf(header, sizeof(header), "TIPS (TAG)  |  ALIVE: %u", (unsigned)mh.tips_alive_count);
            }
        } else if (mh.total_rounds > 0 && mh.remaining_sec > 0.0f) {
            const int secs = (int)std::ceil(mh.remaining_sec);
            std::snprintf(header, sizeof(header), "ROUND %u/%u  |  %s  |  %d:%02d",
                          mh.round_number, mh.total_rounds, mh.round_title.c_str(), secs / 60, secs % 60);
        } else if (mh.remaining_sec > 0.0f) {
            const int secs = (int)std::ceil(mh.remaining_sec);
            std::snprintf(header, sizeof(header), "%s  |  %d:%02d",
                          mh.round_title.c_str(), secs / 60, secs % 60);
        } else {
            std::snprintf(header, sizeof(header), "%s", mh.round_title.c_str());
        }

        std::string badges;
        auto add_badge = [&](const char *b) {
            if (!badges.empty()) badges += "  ";
            badges += b;
        };
        switch (mh.local_role) {
        case mutator::RoleId::Survivor:   add_badge("[SURVIVOR]"); break;
        case mutator::RoleId::Infected:   add_badge("[INFECTED]"); break;
        case mutator::RoleId::Juggernaut: add_badge("[JUGGERNAUT]"); break;
        case mutator::RoleId::VIP:        add_badge("[VIP]"); break;
        case mutator::RoleId::Bus:        add_badge("[BUS]"); break;
        case mutator::RoleId::Tagger:     add_badge("[IN! - TAG SOMEONE]"); break;
        default: break;
        }
        if (mh.active_rule_flags & mutator::RF_INFECTION_TAG) {
            char ib[48];
            std::snprintf(ib, sizeof(ib), "[SURV:%u  INF:%u]", (unsigned)mh.survivors_alive, (unsigned)mh.infected_count);
            add_badge(ib);
        }
        if (mh.storm_radius_m > 0.5f) {
            char sb[32];
            std::snprintf(sb, sizeof(sb), "[STORM %.0fm]", mh.storm_radius_m);
            add_badge(sb);
        }
        if (mh.active_rule_flags & mutator::RF_CHAIN_TETHER) add_badge("[CHAINED]");
        if (mh.local_direction_sign < 0) add_badge("[REVERSED]");
        if (std::fabs(mh.local_gravity_scale - 1.0f) > 0.05f) {
            char gb[24];
            std::snprintf(gb, sizeof(gb), "[GRAV %.2fx]", mh.local_gravity_scale);
            add_badge(gb);
        }
        if (mh.local_feat_bits & mutator::FB_INVINCIBLE) add_badge("[INVINCIBLE]");
        if (mh.local_feat_bits & mutator::FB_ONE_HIT_KILLS) add_badge("[1-HIT]");
        if (mh.local_feat_bits & mutator::FB_DEADLY_AMBITION) add_badge("[DEADLY AMBITION]");
        if (mh.local_feat_bits & mutator::FB_RAIN_CHICKENS) add_badge("[CHICKEN RAIN]");
        else if (mh.local_feat_bits & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR)) add_badge("[CHICKENS]");
        if (mh.local_feat_bits & mutator::FB_TURBO) add_badge("[TURBO]");

        const ImVec2 h_sz = g_font_main->CalcTextSizeA(title_px, (float)w * 0.9f, 0.f, header);
        const ImVec2 b_sz = badges.empty() ? ImVec2(0, 0) : g_font_main->CalcTextSizeA(sub_px, (float)w * 0.9f, 0.f, badges.c_str());
        const float box_w = std::max(h_sz.x, b_sz.x) + 2.f * pad_x;
        const float box_h = h_sz.y + (badges.empty() ? 0.f : b_sz.y + 4.f * scale) + 2.f * pad_y;
        const float box_x = ((float)w - box_w) * 0.5f;
        const float box_y = 14.f * scale;
        const bool tips_critical = (mh.active_rule_flags & mutator::RF_TIPS_TAG) &&
            mh.tips_in_slot < mutator::kMaxSlots && mh.tips_fuse_sec < 5.0f;
        const ImU32 border = (tips_critical || (mh.remaining_sec > 0.0f && mh.remaining_sec <= 5.0f))
            ? IM_COL32(255, 72, 64, 240)
            : (mh.remaining_sec > 0.0f && mh.remaining_sec <= 10.0f)
                ? IM_COL32(255, 196, 48, 230)
                : IM_COL32(240, 140, 36, 200);
        dl->AddRectFilled(ImVec2(box_x, box_y), ImVec2(box_x + box_w, box_y + box_h), IM_COL32(14, 14, 18, 196), 8.f * scale);
        dl->AddRect(ImVec2(box_x, box_y), ImVec2(box_x + box_w, box_y + box_h), border, 8.f * scale, 0, 2.f * scale);
        dl->AddText(g_font_main, title_px, ImVec2(box_x + (box_w - h_sz.x) * 0.5f, box_y + pad_y),
                    IM_COL32(255, 250, 238, 255), header);
        if (!badges.empty()) {
            dl->AddText(g_font_main, sub_px, ImVec2(box_x + (box_w - b_sz.x) * 0.5f, box_y + pad_y + h_sz.y + 4.f * scale),
                        IM_COL32(255, 210, 110, 255), badges.c_str());
        }
        // LOG-001: Battle Royale outside-storm damage warning & elimination banner.
        const auto &br_hud = netplay::modes_sync::engine().br_hud();
        if (!br_hud.warning_banner.empty()) {
            const float warn_px = std::clamp(20.f * scale, 13.f, 30.f);
            const ImVec2 w_sz = g_font_main->CalcTextSizeA(warn_px, (float)w * 0.9f, 0.f, br_hud.warning_banner.c_str());
            const float wb_w = w_sz.x + 2.f * pad_x;
            const float wb_h = w_sz.y + 1.5f * pad_y;
            const float wb_x = ((float)w - wb_w) * 0.5f;
            const float wb_y = box_y + box_h + 8.f * scale;
            const ImU32 wb_bg = br_hud.local_eliminated ? IM_COL32(120, 18, 18, 225) : IM_COL32(180, 36, 24, 220);
            dl->AddRectFilled(ImVec2(wb_x, wb_y), ImVec2(wb_x + wb_w, wb_y + wb_h), wb_bg, 6.f * scale);
            dl->AddRect(ImVec2(wb_x, wb_y), ImVec2(wb_x + wb_w, wb_y + wb_h), IM_COL32(255, 220, 90, 245), 6.f * scale, 0, 2.f * scale);
            dl->AddText(g_font_main, warn_px, ImVec2(wb_x + pad_x, wb_y + 0.75f * pad_y),
                        IM_COL32(255, 250, 235, 255), br_hud.warning_banner.c_str());
        }
        if (!mh.zone_warning.empty()) {
            const float warn_px = 18.f * scale;
            const ImVec2 w_sz = g_font_main->CalcTextSizeA(warn_px, (float)w * 0.85f, 0.f, mh.zone_warning.c_str());
            const float wx = ((float)w - w_sz.x) * 0.5f - 14.f * scale;
            const float wy = box_y + box_h + 8.f * scale;
            const bool danger = mh.zone_warning.find("OUTSIDE") != std::string::npos;
            dl->AddRectFilled(ImVec2(wx, wy), ImVec2(wx + w_sz.x + 28.f * scale, wy + w_sz.y + 10.f * scale),
                              danger ? IM_COL32(160, 22, 22, 220) : IM_COL32(24, 96, 48, 220), 6.f * scale);
            dl->AddText(g_font_main, warn_px, ImVec2(wx + 14.f * scale, wy + 5.f * scale),
                        IM_COL32(255, 255, 255, 255), mh.zone_warning.c_str());
        }
    }
    if (show_renderer_look && (!g_open || g_menu->tab() != frontend::Tab::Graphics)) {
        const auto look = static_cast<RendererLook>(renderer_notice & kRendererLookMask);
        const char *label = overlay_renderer_look_label(look);
        const float scale = h / 720.f, px = 24.f * scale, pad = 12.f * scale;
        const float width = g_font_main->CalcTextSizeA(px, (float)w, 0.f, label).x + 2.f * pad;
        const ImVec2 a((w - width) * 0.5f, strip.empty() ? pad : 38.f + pad);
        dl->AddRectFilled(a, ImVec2(a.x + width, a.y + px + pad),
                          IM_COL32(24, 14, 8, 230), 4.f * scale);
        dl->AddText(g_font_main, px, ImVec2(a.x + pad, a.y + pad * 0.5f),
                    IM_COL32(255, 180, 80, 255), label);
    }
    if (!strip.empty()) {
        dl->AddRectFilled(ImVec2(0, 0), ImVec2((float)w, 38), IM_COL32(24, 14, 8, 215));
        dl->AddRectFilled(ImVec2(0, 36), ImVec2((float)w, 38), IM_COL32(230, 120, 30, 255));
        dl->AddText(g_font_main, 22.f, ImVec2(18, 7), IM_COL32(255, 160, 50, 255), strip.c_str());
    }
    if (event_results) {
        using netplay::EventFinishState;
        const float scale = std::min(w / 720.f, h / 640.f);
        const float width = 490.f * scale;
        const float height = (93.f + 27.f * event_results->size()) * scale;
        const float x = (w - width) * 0.5f, y = (h - height) * 0.5f;
        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + height), IM_COL32(24, 14, 8, 245), 8.f * scale);
        dl->AddText(g_font_main, 31.f * scale, ImVec2(x + 24.f * scale, y + 14.f * scale),
                    IM_COL32(255, 180, 80, 255), "Event results");
        float row_y = y + 59.f * scale;
        for (const auto &row : *event_results) {
            std::string status;
            switch (row.state) {
            case EventFinishState::Finished: status = "Finished"; break;
            case EventFinishState::Totalled: status = "Totalled"; break;
            case EventFinishState::Completed: status = "Event complete"; break;
            case EventFinishState::BattleScore: status = std::to_string(row.score) + (row.score == 1 ? " point" : " points"); break;
            case EventFinishState::Withdrawn: status = "Withdrew"; break;
            case EventFinishState::Disconnected: status = "Disconnected"; break;
            case EventFinishState::TimedOut: status = "Time expired"; break;
            case EventFinishState::Survivor: status = "Winner"; break;
            case EventFinishState::Active: break;
            }
            const std::string rank = row.rank ? std::to_string(row.rank) : "-";
            const auto color = IM_COL32(250, 240, 225, 255);
            dl->AddText(g_font_main, 22.f * scale, ImVec2(x + 24.f * scale, row_y), color, rank.c_str());
            dl->AddText(g_font_main, 22.f * scale, ImVec2(x + 70.f * scale, row_y), color, row.name.c_str());
            dl->AddText(g_font_main, 22.f * scale, ImVec2(x + 325.f * scale, row_y), color, status.c_str());
            row_y += 27.f * scale;
        }
        dl->AddText(g_font_main, 20.f * scale, ImVec2(x + 24.f * scale, row_y + 3.f * scale),
                    IM_COL32(255, 180, 80, 255), "Returning to the lobby...");
    }
    if (!speakers.empty()) {
        float y = strip.empty() ? 18.f : 48.f;
        for (const std::string &spk : speakers) {
            const float x = 18.f, bh = 32.f, bw = 210.f;
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + bw, y + bh), IM_COL32(18, 24, 18, 220), 4.f);
            dl->AddRect(ImVec2(x, y), ImVec2(x + bw, y + bh), IM_COL32(110, 235, 120, 240), 4.f, 0, 1.5f);
            // Halo-style speaker cone + radiating voice waves
            const float cx = x + 14.f, cy = y + bh * 0.5f;
            dl->AddRectFilled(ImVec2(cx - 5.f, cy - 3.5f), ImVec2(cx - 1.f, cy + 3.5f), IM_COL32(130, 255, 140, 255));
            ImVec2 cone[4] = {ImVec2(cx - 1.f, cy - 3.5f), ImVec2(cx + 4.f, cy - 8.f), ImVec2(cx + 4.f, cy + 8.f), ImVec2(cx - 1.f, cy + 3.5f)};
            dl->AddConvexPolyFilled(cone, 4, IM_COL32(130, 255, 140, 255));
            dl->AddBezierQuadratic(ImVec2(cx + 7.f, cy - 5.f), ImVec2(cx + 11.f, cy), ImVec2(cx + 7.f, cy + 5.f), IM_COL32(130, 255, 140, 255), 1.8f);
            dl->AddBezierQuadratic(ImVec2(cx + 10.f, cy - 8.f), ImVec2(cx + 16.f, cy), ImVec2(cx + 10.f, cy + 8.f), IM_COL32(130, 255, 140, 200), 1.8f);
            dl->AddText(g_font_main, 19.f, ImVec2(x + 36.f, y + 6.f), IM_COL32(235, 255, 235, 255), spk.c_str());
            y += bh + 6.f;
        }
    }
    if (!engine_status.empty()) {
        const bool can_retry = engine_state.state == eod::engine::CookState::Failed;
        g_status_retry_rect = frontend_draw::draw_status_banner(
            dl, c, engine_status.c_str(),
            engine_state.state == eod::engine::CookState::Cooking ? engine_state.progress : -1.0f,
            can_retry ? "Retry" : nullptr, g_mx, g_my);
    } else {
        g_status_retry_rect = {};
    }
    if (g_config.show_fps) {
        char t[32];
        fps_text(t, sizeof t);
        if (t[0]) {
            const bool hub_header_visible = g_open && g_menu && !g_menu->quick_rail_open() &&
                                            !eod::editor::is_open() && !paint_studio_open;
            if (hub_header_visible) {
                const float ui_scale = std::max(0.5f, std::min(c.h / 720.0f, c.w / 1280.0f));
                const float ts = std::clamp(g_menu->cfg().text_size, 100, 200) / 100.0f;
                const float bar_h = (34.0f + 34.0f * ts) * ui_scale;
                const bool settings_pills = !g_menu->error_active() && !g_menu->online_modal_title() &&
                                            (g_menu->nav_index() == 5);
                const float top_y = settings_pills
                                        ? (80.0f + 34.0f * (ts - 1.0f) + 32.0f * ts + 4.0f) * ui_scale
                                        : (bar_h + 3.0f * ui_scale);
                ImFont *font = c.font ? c.font : ImGui::GetFont();
                const float px = 16.0f * ui_scale;
                const ImVec2 sz = font->CalcTextSizeA(px, 1e9f, 0.0f, t);
                const float pad_x = 6.0f * ui_scale;
                const float pad_y = 2.0f * ui_scale;
                const float bw = std::min(c.w, c.h * 16.0f / 9.0f);
                const float bx = (c.w - bw) * 0.5f;
                const float k = bw / 1280.0f;
                const float right_edge = bx + bw - 42.0f * k;
                const ImVec2 p(right_edge - sz.x - pad_x, top_y + pad_y);
                dl->AddRectFilled(ImVec2(p.x - pad_x, p.y - pad_y),
                                  ImVec2(p.x + sz.x + pad_x, p.y + sz.y + pad_y),
                                  IM_COL32(0, 0, 0, 170), 4.0f * ui_scale);
                dl->AddText(font, px, p, IM_COL32(255, 255, 255, 235), t);
            } else if (paint_studio_open && g_ps_ui.last_top_bar_bottom > 0.0f) {
                // Place below Paint Studio top bar and left of Inspector so nothing collides.
                const float ps_scale = std::clamp(std::min(c.w / 1280.0f, c.h / 720.0f), 0.75f, 4.0f);
                const float margin = 8.0f * ps_scale;
                ImFont *font = c.font ? c.font : ImGui::GetFont();
                const float px = 14.0f * ps_scale;
                const ImVec2 sz = font->CalcTextSizeA(px, 1e9f, 0.0f, t);
                const float pad_x = 7.0f * ps_scale;
                const float pad_y = 3.0f * ps_scale;
                const float right_edge = (g_ps_ui.last_right_inset > 0.0f)
                                             ? (c.w - g_ps_ui.last_right_inset - margin)
                                             : (c.w - margin);
                const float top_y = g_ps_ui.last_top_bar_bottom + margin;
                const ImVec2 p(right_edge - sz.x - pad_x, top_y + pad_y);
                dl->AddRectFilled(ImVec2(p.x - pad_x, p.y - pad_y),
                                  ImVec2(p.x + sz.x + pad_x, p.y + sz.y + pad_y),
                                  IM_COL32(14, 16, 20, 198), 5.0f * ps_scale);
                dl->AddRect(ImVec2(p.x - pad_x, p.y - pad_y),
                            ImVec2(p.x + sz.x + pad_x, p.y + sz.y + pad_y),
                            IM_COL32(255, 255, 255, 36), 5.0f * ps_scale, 0, 1.0f);
                dl->AddText(font, px, p, IM_COL32(255, 255, 255, 235), t);
            } else {
                frontend_draw::draw_fps(dl, c, t);
            }
        }
    }
    if (inspect_active && g_font_main) {
        const float sc = std::max(1.0f, static_cast<float>(h) / 720.0f);
        const float px = 18.0f * sc;
        const float pad_x = 12.0f * sc, pad_y = 7.0f * sc;
        const char *banner = "INSPECT MODE - Click to capture, F9/ESC to exit";
        const ImVec2 bsz = g_font_main->CalcTextSizeA(px, static_cast<float>(w) * 0.9f, 0.0f, banner);
        const float bx = 14.0f * sc, by = 14.0f * sc;
        dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bsz.x + 2.0f * pad_x, by + bsz.y + 2.0f * pad_y),
                          IM_COL32(20, 12, 12, 232), 6.0f * sc);
        dl->AddRect(ImVec2(bx, by), ImVec2(bx + bsz.x + 2.0f * pad_x, by + bsz.y + 2.0f * pad_y),
                    IM_COL32(240, 64, 52, 240), 6.0f * sc, 0, 2.0f * sc);
        dl->AddText(g_font_main, px, ImVec2(bx + pad_x, by + pad_y),
                    IM_COL32(255, 244, 240, 255), banner);
    }
    if (!inspect_toast.empty() && g_font_main) {
        const float sc = std::max(1.0f, static_cast<float>(h) / 720.0f);
        const float px = 18.0f * sc;
        const float pad_x = 14.0f * sc, pad_y = 8.0f * sc;
        const ImVec2 tsz = g_font_main->CalcTextSizeA(px, static_cast<float>(w) * 0.85f, 0.0f, inspect_toast.c_str());
        const float tx = (static_cast<float>(w) - tsz.x) * 0.5f - pad_x;
        const float ty = static_cast<float>(h) - tsz.y - 32.0f * sc;
        dl->AddRectFilled(ImVec2(tx, ty), ImVec2(tx + tsz.x + 2.0f * pad_x, ty + tsz.y + 2.0f * pad_y),
                          IM_COL32(14, 22, 16, 235), 6.0f * sc);
        dl->AddRect(ImVec2(tx, ty), ImVec2(tx + tsz.x + 2.0f * pad_x, ty + tsz.y + 2.0f * pad_y),
                    IM_COL32(80, 225, 110, 235), 6.0f * sc, 0, 1.8f * sc);
        dl->AddText(g_font_main, px, ImVec2(tx + pad_x, ty + pad_y),
                    IM_COL32(238, 255, 242, 255), inspect_toast.c_str());
    }
    ImGui::Render();
    publish(ImGui::GetDrawData());
    if (overlay_paused()) pump_paused_audio();
}

bool overlay_ui_tree(std::string &out_screen, std::vector<OverlayUiWidget> &out_widgets) {
    std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
    out_screen = g_ui_screen;
    out_widgets = g_ui_widgets;
    return true;
}

bool overlay_latest(OverlayDraw &out) {
    {
        std::lock_guard<std::mutex> lk(g_pub_mtx);
        if (g_pub_new) {
            out = g_pub;
            g_pub_new = false;
        }
    }
    return !out.cmds.empty();
}

bool overlay_changed() { return g_changed.exchange(false); }

bool overlay_texture(uint32_t id, OverlayTexture &out) {
    std::lock_guard<std::mutex> lk(g_tex_mtx);
    if (id == 0 || id > g_tex.size()) return false;
    const Tex &t = g_tex[id - 1];
    out.w = t.w;
    out.h = t.h;
    out.rgba = t.px.data();  // stable: textures are never replaced after creation (font: generation)
    out.generation = id == 1 ? g_font_gen.load() : t.gen;
    return true;
}

const uint32_t *overlay_font(int &w, int &h, uint32_t &generation) {
    OverlayTexture t;
    if (!overlay_texture(1, t)) return nullptr;
    w = t.w;
    h = t.h;
    generation = t.generation;
    return t.rgba;
}

void overlay_mix_audio(int16_t *stereo, int frames) {
    netplay::session().mix_voice(stereo, frames);
    std::lock_guard<std::mutex> lk(g_snd_mtx);
    if (g_snd.empty()) return;
    const double step = (double)g_snd_rate / 48000.0;
    const int vol = std::clamp(g_config.volume, 0, 100) * std::clamp(g_config.sfx_volume, 0, 100) * 180 / 10000;  // menu sounds a little under full scale
    for (int i = 0; i < frames; i++) {
        const size_t k = (size_t)g_snd_pos;
        if (k + 1 >= g_snd.size()) { g_snd.clear(); break; }
        const double t = g_snd_pos - (double)k;
        const int s = (int)((g_snd[k] * (1 - t) + g_snd[k + 1] * t) * vol / 256);
        for (int c = 0; c < 2; c++) stereo[i * 2 + c] = (int16_t)std::clamp(stereo[i * 2 + c] + s, -32768, 32767);
        g_snd_pos += step;
    }
}

extern "C" bool overlay_ui_activate(const char *id) {
    if (!id || !*id) return false;
    if (paint_studio::Studio::instance().is_open()) {
        std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
        if (g_ui_screen == "paint_studio") {
            for (const auto &w : g_ui_widgets) {
                if (w.id == id && w.enabled) {
                    g_pending_activate_id = id;
                    return true;
                }
            }
        }
        return false;
    }
    if (!g_open || !g_menu) return false;
    const auto &rows = g_menu->rows();
    for (size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].id == id && rows[i].kind != frontend::RowKind::Header) {
            if (!rows[i].enabled) return false;
            std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
            g_pending_activate_id = id;
            return true;
        }
    }
    return false;
}

// Defaults for platforms without their own hooks (headless POSIX builds).
#if !defined(_WIN32)
__attribute__((weak)) void overlay_platform_pad(int port, HostPadState *out) {
    *out = HostPadState();
    (void)port;
}
__attribute__((weak)) std::string overlay_platform_device(int, bool *xbox) {
    if (xbox) *xbox = false;
    return "";
}
__attribute__((weak)) void overlay_platform_apply() {}
__attribute__((weak)) bool overlay_platform_keys_held() { return false; }
__attribute__((weak)) void overlay_platform_swap_ports(int, int) {}
__attribute__((weak)) void overlay_platform_set_cursor_unlocked(bool) {}
__attribute__((weak)) bool overlay_platform_can_pick_file() { return false; }
__attribute__((weak)) bool overlay_platform_pick_file() { return false; }
__attribute__((weak)) bool overlay_platform_picked_file(std::string &) { return false; }
__attribute__((weak)) bool overlay_platform_display(int *, int *) { return false; }
__attribute__((weak)) std::string overlay_platform_mods_root() { return g_game_root + "/mods"; }
#endif
