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
#include <future>
#include <chrono>
#include <set>
#include <sstream>
#include <string_view>
#include <memory>
#include <mutex>
#include <thread>

#include "../../third_party/imgui/imgui.h"
#include "paint_shop_reference_color.h"
#include "paint_ui_assets.h"
#include "paint_ui_kit.h"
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
#include "paint_shop_input.h"
#include "paint_shop_reference_cards.h"
#include "paint_shop_desktop.h"
#include "paint_gallery_preferences.h"
#include "../../src/paint_png.h"
#include "../platform/pad_script.h"
#include "ui_art.h"
#include "ui_preview.h"
#include "../../src/career_upgrades.h"
#include "../../src/netplay_modes_sync.h"
#include "../../src/netplay_session.h"
#include "../../src/mutator_hooks.h"
#include "../../src/paint_studio.h"
#include "../../src/paint_projection.h"
#include "../../src/paint_library.h"
#include "../../src/paint_gallery_client.h"
#include "../../src/native_garage.h"
#include "../../src/native_garage_preview.h"
#include "../../src/native_garage_damage.h"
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
ImFont *g_font_paint_body;
uint32_t g_ps_stage_texture=0;
uint32_t g_ps_stage_blur_texture=0;
uint32_t g_ps_crest_texture=0;
paint_ui::AnimBank g_ps_anim;
int g_ps_base_swatch_page=0;
std::string g_ps_last_focus_sfx;

std::string ps_clean_panel_name(const std::string &raw) {
    if (raw.empty()) return "All body panels";
    std::string name = raw;
    const size_t colon = name.rfind(':');
    if (colon != std::string::npos) name = name.substr(colon + 1);
    const size_t dot = name.rfind('.');
    if (dot != std::string::npos) name = name.substr(0, dot);
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (lower == "courier" || lower == "body" || lower == "main" || lower.starts_with("car")) return "Body";
    if (!name.empty()) name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    return name;
}

uint32_t add_texture(int w, int h, const uint32_t *rgba);

uint32_t ps_ensure_crest_texture() {
    if (g_ps_crest_texture) return g_ps_crest_texture;
    std::vector<uint8_t> png_bytes(paint_ui_assets::kCrestPng,
                                   paint_ui_assets::kCrestPng + paint_ui_assets::kCrestPngSize);
    std::vector<uint32_t> packed;
    int cw = 0, ch = 0;
    if (ui_preview::decode_png(png_bytes, cw, ch, packed) &&
        cw > 0 && ch > 0 && packed.size() == size_t(cw) * size_t(ch)) {
        g_ps_crest_texture = add_texture(cw, ch, packed.data());
    }
    return g_ps_crest_texture;
}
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

// ---- Native Paint Shop interaction state ---------------------------------------
enum class PaintTab { Base, Finish, Presets, Vinyl, Text, Layers, Tools, Files, Library, Count };
using PaintMode = paint_shop_input::Mode;
enum class PaintTool { Brush, Fill, Eraser, Sample };
struct PaintStudioUiState {
    bool was_open = false;
    bool mouse_btn_ex[3]{};
    bool last_input_pad = false, keyboard_nav = false;
    bool rgb_edit = false, vehicle_picker = false;
    bool color_sampling = false;
    int palette_page=0;
    std::vector<uint32_t> recent_colors, favorite_colors;
    float wheel_delta = 0, last_mx = -1, last_my = -1;
    float last_top_bar_bottom = 0, last_right_inset = 0;
    std::string toast_msg;
    uint64_t toast_until_us = 0;
    PaintTab tab = PaintTab::Base;
    PaintMode mode = PaintMode::Browse;
    PaintTool tool = PaintTool::Brush;
    std::string focus = "ps_swatch_0";
    std::vector<OverlayUiWidget> controls;
    std::vector<int> key_queue;
    std::string select_id;
    uint16_t previous_pad = 0;
    int repeat_x = 0, repeat_y = 0;
    uint64_t repeat_at = 0;
    bool suppress_preview = false;
    bool previous_lmb = false, drawing = false, drag_camera = false;
    bool anchor_locked = false;
    bool pending_binding = false;
    bool save_apply = false, save_exit = false;
    uint32_t opened_vehicle = 0;
    int opened_slot = -1;
    std::string last_shared_code;
    std::string layout_hash;
    std::string paint_target;
    bool part_preview = false;
    uint32_t part_candidate = 0;
    bool wear_open = false, wear_preview = false;
    uint32_t wear_edit_id = 0, wear_candidate_id = 0;
    paint_studio::WearSettings wear{};
    float wear_opacity = 1.0f;
    bool stroke_has_hit = false;
    std::string stroke_part;
    float stroke_x = .5f, stroke_y = .5f;
    bool uv_split = false, uv_guides = true;
    ImVec2 uv_min{}, uv_max{};
    float pointer_x = .5f, pointer_y = .5f, stroke_u = .5f, stroke_v = .5f;
    int color_channel = 0;
    uint32_t candidate = 0;
    uint32_t art_color = 0;
    uint32_t preview_layer = 0;
    float last_transform_u = -1, last_transform_v = -1, last_transform_w = -1, last_transform_h = -1, last_transform_rot = -999;
    bool projector_mode = false, aspect_locked = false, projector_valid = false;
    PaintMode camera_return_mode=PaintMode::Browse;
    std::string camera_return_focus;
    paint_studio::CameraState camera_before{};
    bool camera_pan=false;
    int mirror_mode=0,transform_handle=0;
    bool transform_flip=false;
    float drag_start_width=0,drag_start_height=0,drag_start_rotation=0,drag_start_distance=0,drag_start_angle=0;
    bool group_preview=false,fill_preview=false;
    int fill_mode=0;
    std::string fill_part;
    uint32_t projector_triangle = UINT32_MAX, last_projector_triangle = UINT32_MAX;
    float projector_depth = .25f, projector_angle = 60.f, vinyl_skew = 0.f;
    float last_projector_depth = -1.f, last_projector_angle = -1.f, last_vinyl_skew = -2.f;
    bool share_remix = false;
    char creator[96] = "Local creator";
    paint_library::SharedRevision chosen_revision;
    bool cached_selection = false;
    int library_page = 0;
    bool gallery_own = false;
    bool room_offer_picker = false;
    bool friend_offer_picker = false, friend_share_rights = false;
    size_t gallery_offset = 0;
    bool library_refresh = true;
    bool show_hidden = false, gallery_favorites_only = false, gallery_filters_open = false;
    std::string gallery_creator_filter, gallery_finish_filter;
    int gallery_sort = 0;
    std::string latest_cached_revision, latest_room_transfer;
    bool gallery_unlisting = false;
    paint_gallery_preferences::Hidden hidden_revisions, favorite_revisions;
    std::vector<paint_library::DesignSummary> local_designs;
    std::vector<paint_library::SharedRevision> cached_designs;
    std::string gallery_query;
    paint_gallery::Listing listing;
    int gallery_visibility = 0;
    std::string gallery_update_of;
    uint32_t gallery_update_version = 1;
    std::string gallery_title, gallery_tags;
    bool gallery_rights = false;
    std::string shared_package;
    bool gallery_configured = false;
    uint64_t external_poll = 0;
    bool external_changed = false;
    uint32_t selected_layer = 0;
    std::vector<uint32_t> selected_layers;
    std::vector<paint_studio::ReusableGroup> reusable_groups;
    bool reusable_groups_loaded = false;
    bool preset_preview = false;
    bool text_placement = false, position_valid = false;
    paint_studio::TextStyle text_style{};
    uint32_t text_fill = 0xFFFFFFFFu;
    int selected_shape = 0;
    float u=.5f, v=.5f, width=.22f, height=.22f, rotation=0;
    bool mirror = false;
    float opacity = 1;
    std::string scalar_id, scalar_restore_id, scalar_exact_id;
    float scalar_initial = 0, scalar_restore_value = 0, scalar_exact_value = 0, scalar_value = 0, scalar_lo = 0, scalar_hi = 1;
    bool scalar_transaction = false;
    PaintMode scalar_return_mode=PaintMode::Browse;
    std::string pending_preset, pending_design, pending_stem;
    uint32_t pending_stock = 0;
    std::string import_path, folder;
    std::string import_part;
    char text[256]{};
    char hex[16]{};
    int text_target = 0;
    uint32_t pending_part = 0;
    std::string pending_part_name;
    int pending_part_price = 0;
    std::string external_path;
    bool external_watching = false;
    std::string external_editor;
};
PaintStudioUiState g_ps_ui;
struct PaintPickerRequest {
    OverlayFilePickKind kind = OverlayFilePickKind::Mod;
    uint32_t vehicle = 0;
    int slot = -1;
    std::string working_path;
    bool pending = false;
};
PaintPickerRequest g_paint_picker;
std::future<std::string> g_paint_desktop_task;
std::string g_paint_desktop_session;
bool ps_desktop_busy() { return g_paint_desktop_task.valid(); }
void play(frontend::Sound s);
using paint_studio::Studio;
using paint_studio::FinishKind;
void ps_draw_body_preview(int w,int h,ImDrawList *dl);
void ps_draw_uv_preview(int w,int h,float top,float bottom,ImDrawList *dl);
ui_preview::Pic ps_thumbnail(const std::string &path);
ui_preview::Pic ps_gallery_body(const std::string &path, const std::string &layout, const paint_studio::PaintMaterial &material);
ui_preview::Pic ps_external_current(const Studio &studio);

static constexpr const char *kPaintTabLabels[] = {
    "Base Paint", "Finish & Wear", "Presets & Stock", "Vinyls & Decals", "Text & Numbers",
    "Layer Manager", "Tools", "Save & Export", "Design Library"
};
static constexpr const char *kPaintTabIds[] = {
    "ps_tab_paint", "ps_tab_finish", "ps_tab_presets", "ps_tab_vinyls", "ps_tab_text",
    "ps_tab_layers", "ps_tab_tools", "ps_tab_file", "ps_tab_library"
};
static constexpr uint32_t kPaintColors[] = {
    0xe9e8e4ff,0xbec2c3ff,0x85888dff,0x373b3eff,0x131416ff,0xf3d745ff,0xd8a226ff,0xa9562eff,0xc82020ff,0xae1d22ff,0x6e2222ff,0x4d1725ff,
    0xb94725ff,0x4b9fcbff,0x2374a9ff,0x234f98ff,0x123b67ff,0x142a53ff,0x172434ff,0x27575bff,0x516d70ff,0x2a5e2dff,0x427a31ff,0x265038ff,
    0x263b2aff,0x5a4031ff,0x785539ff,0x663e34ff,0x777674ff,0xb1aaa0ff,0xd09493ff,0xaa786fff,0xc06225ff,0x965745ff,0x664b76ff,0xe7bf82ff
};
// Row-major colors sampled from the approved reference; Rusty Red is the
// authored #C82020 exactly. Stable action ids correspond to the visible swatches.
static constexpr const char *kPaintColorNames[] = {
    "Ivory","Silver","Steel","Gunmetal","Black","Yellow","Gold","Copper","Rusty Red","Crimson","Maroon","Burgundy",
    "Burnt Orange","Sky Blue","Pacific Blue","Royal Blue","Cobalt","Navy","Midnight","Deep Teal","Slate Teal","Forest Green","Grass Green","British Green",
    "Olive Green","Coffee","Bronze","Oxide","Primer","Warm Gray","Rose","Dusty Rose","Pumpkin","Saddle","Plum","Champagne"
};
struct PaintShape { const char *id, *shape, *label; float w, h; };
static constexpr PaintShape kPaintShapes[] = {
    {"ps_vinyl_racing_stripe","stripe","Racing stripe",.14f,.85f}, {"ps_vinyl_side_stripe","slant_stripe","Side stripe",.55f,.12f},
    {"ps_vinyl_hood_stripe","hood_vent","Hood stripe",.26f,.28f}, {"ps_vinyl_number_box","number_plate","Number box",.22f,.22f},
    {"ps_vinyl_circle","circle","Circle",.2f,.2f}, {"ps_vinyl_star","star","Star",.2f,.2f},
    {"ps_vinyl_chevron","chevron","Chevron",.24f,.18f}, {"ps_vinyl_checkers","checkers","Checkers",.28f,.16f}
};

void ps_show_toast(const std::string &message) {
    g_ps_ui.toast_msg = message;
    g_ps_ui.toast_until_us = platform_time_us() + 4000000ull;
}
void ps_launch_desktop(const std::string &path,const std::string &editor,const std::string &session) {
    if(ps_desktop_busy())return;
    if(!overlay_platform_can_pick_file()){ps_show_toast("Desktop applications are unavailable in headless mode");return;}
    g_paint_desktop_session=session;
    g_paint_desktop_task=std::async(std::launch::async,[path,editor]{return paint_shop_desktop::open_path(path,editor);});
}
void ps_poll_desktop() {
    if(!ps_desktop_busy()||g_paint_desktop_task.wait_for(std::chrono::seconds(0))!=std::future_status::ready)return;
    const auto error=g_paint_desktop_task.get();
    if(g_ps_ui.external_path==g_paint_desktop_session||g_ps_ui.shared_package==g_paint_desktop_session)ps_show_toast(error.empty()?"Desktop application opened":error);
    g_paint_desktop_session.clear();
}
void ps_result(bool okay, const std::string &message, const std::string &failure) {
    ps_show_toast(okay ? message : failure);
    play(okay ? frontend::Sound::Select : frontend::Sound::Error);
}
void ps_mode(PaintMode mode, const char *focus = "") {
    g_ps_ui.mode = mode;
    if(mode!=PaintMode::GalleryDetail){g_ps_ui.friend_offer_picker=false;g_ps_ui.friend_share_rights=false;}
    if(mode!=PaintMode::Color)g_ps_ui.color_sampling=false;
    g_ps_ui.focus = focus;
    g_ps_ui.controls.clear();
    g_ps_ui.select_id.clear();
}
void ps_cancel_preview(Studio &studio) {
    if(g_ps_ui.group_preview||g_ps_ui.fill_preview){studio.cancel_edit();g_ps_ui.group_preview=g_ps_ui.fill_preview=false;}
    if(g_ps_ui.wear_preview){studio.cancel_edit();g_ps_ui.wear_preview=false;g_ps_ui.wear_candidate_id=0;}
    if(g_ps_ui.part_preview){studio.cancel_edit();g_ps_ui.part_preview=false;}
    if (studio.preview_override_active()) studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
    g_ps_ui.suppress_preview = true;
}
void ps_preview_color(Studio &studio,uint32_t rgba) {
    auto &s=g_ps_ui;
    if(s.paint_target.empty()){studio.set_preview_override(true,rgba,studio.active_finish());return;}
    if(s.part_preview&&s.part_candidate==rgba)return;
    if(s.part_preview){studio.cancel_edit();s.part_preview=false;}
    if(studio.begin_edit()) {
        if(studio.fill_part(s.paint_target,rgba)){s.part_preview=true;s.part_candidate=rgba;}else studio.cancel_edit();
    }
}
void ps_save_palette_preferences(Studio &studio) {
    const auto path=host_path(studio.user_data_root())/"liveries"/"palette.txt";
    std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec)return;
    std::string data,error;
    for(uint32_t rgba:g_ps_ui.recent_colors)data+="R "+std::to_string(rgba)+"\n";
    for(uint32_t rgba:g_ps_ui.favorite_colors)data+="F "+std::to_string(rgba)+"\n";
    if(!eod::mods::write_file_atomic(path,data,error))ps_show_toast("Unable to save palette preferences");
}
void ps_load_palette_preferences(Studio &studio) {
    std::string data,error;
    const auto path=host_path(studio.user_data_root())/"liveries"/"palette.txt";
    if(!eod::mods::read_small_file(path,data,4096,error))return;
    std::istringstream stream(data);char tag;uint32_t rgba;
    while(stream>>tag>>rgba){
        auto *list=tag=='R'?&g_ps_ui.recent_colors:tag=='F'?&g_ps_ui.favorite_colors:nullptr;
        if(list&&list->size()<36&&std::find(list->begin(),list->end(),rgba)==list->end())list->push_back(rgba);
    }
}
void ps_note_recent(Studio &studio,uint32_t rgba) {
    auto &colors=g_ps_ui.recent_colors;
    colors.erase(std::remove(colors.begin(),colors.end(),rgba),colors.end());
    colors.insert(colors.begin(),rgba);
    if(colors.size()>36)colors.resize(36);
    ps_save_palette_preferences(studio);
}
void ps_apply_color(Studio &studio,uint32_t rgba) {
    auto &s=g_ps_ui;
    if(s.part_preview&&rgba==s.part_candidate){const bool applied=studio.commit_edit();s.part_preview=false;if(applied)ps_note_recent(studio,rgba);return;}
    ps_cancel_preview(studio);
    if(s.paint_target.empty()){studio.fill_whole_car(rgba,studio.active_finish());ps_note_recent(studio,rgba);}
    else {const bool applied=studio.fill_part(s.paint_target,rgba);ps_result(applied,"Part painted","Unable to paint selected part");if(applied)ps_note_recent(studio,rgba);}
}
void ps_switch_tab(Studio &studio, PaintTab tab) {
    if(tab!=PaintTab::Finish)native_garage::set_damage_preview(studio,false);
    if(!g_ps_ui.scalar_id.empty())return;
    studio.set_applied_comparison(false);
    if(g_ps_ui.group_preview||g_ps_ui.fill_preview){studio.cancel_edit();g_ps_ui.group_preview=g_ps_ui.fill_preview=false;}
    if(studio.source_read_only()&&tab!=PaintTab::Files&&tab!=PaintTab::Library){ps_show_toast("This design is licensed for use only. Choose a different design to edit.");return;}
    ps_cancel_preview(studio);
    g_ps_ui.tab = tab;
    if(tab==PaintTab::Library)g_ps_ui.library_refresh=true;
    if(tab==PaintTab::Vinyl)g_ps_ui.reusable_groups_loaded=false;
    if(tab!=PaintTab::Tools)g_ps_ui.uv_split=false;
    constexpr const char *first[]={"ps_swatch_0","ps_finish_solid","ps_preset_racing_stripes","ps_vinyl_racing_stripe","ps_text_number","","ps_tool_0","ps_file_save",""};
    ps_mode(PaintMode::Browse,first[static_cast<int>(tab)]);
    if(tab==PaintTab::Base)for(int i=0;i<36;++i)if(kPaintColors[i]==studio.color_rgba()){g_ps_ui.focus="ps_swatch_"+std::to_string(i);break;}
    play(frontend::Sound::Move);
}
bool ps_save_current(Studio &studio) {
    ps_cancel_preview(studio);
    if(studio.design_id().starts_with("slot_")&&!studio.source_read_only()) {
        g_ps_ui.save_apply=true;g_ps_ui.save_exit=g_ps_ui.mode==PaintMode::Exit;
        std::snprintf(g_ps_ui.text,sizeof(g_ps_ui.text),"%s",studio.title().c_str());ps_mode(PaintMode::SaveAs,"ps_save_as_confirm");return false;
    }
    g_ps_ui.save_exit=g_ps_ui.mode==PaintMode::Exit;
    if(studio.begin_save_apply())ps_mode(PaintMode::Saving,"ps_save_cancel");
    else ps_result(false,"","Unable to begin save. Working design retained.");
    return false;
}
bool ps_finish_exit(Studio &studio,bool restore_applied) {
    if(native_garage::is_active()&&native_garage::page()==native_garage::Page::PaintShop){
        if(restore_applied&&!studio.reload_applied_design()){
            ps_show_toast("Unable to restore the applied design. Keep editing or retry.");
            return false;
        }
        g_ps_ui.pending_binding=false;g_ps_ui.save_exit=false;
        g_ps_ui.external_watching=false;studio.set_applied_comparison(false);
        native_garage::set_page(native_garage::Page::Garage);
        ps_switch_tab(studio,PaintTab::Base);ps_mode(PaintMode::Browse,"garage_paint");
        return true;
    }
    studio.close(false);
    return true;
}
void ps_request_exit(Studio &studio) {
    ps_cancel_preview(studio);
    if (studio.is_dirty() || g_ps_ui.pending_binding) ps_mode(PaintMode::Exit, "ps_modal_cancel");
    else ps_finish_exit(studio,false);
}
void ps_cancel(Studio &studio) {
    if(g_ps_ui.mode==PaintMode::Browse&&g_ps_ui.vehicle_picker){g_ps_ui.vehicle_picker=false;return;}
    if(g_ps_ui.mode==PaintMode::Browse&&g_ps_ui.tab==PaintTab::Library){ps_switch_tab(studio,PaintTab::Files);return;}
    if(g_ps_ui.mode==PaintMode::Color&&g_ps_ui.color_sampling){g_ps_ui.color_sampling=false;g_ps_ui.focus="ps_custom_eyedropper";return;}
    if(g_ps_ui.mode==PaintMode::Camera){studio.restore_camera(g_ps_ui.camera_before);ps_mode(g_ps_ui.camera_return_mode,g_ps_ui.camera_return_focus.c_str());return;}
    if(g_ps_ui.group_preview||g_ps_ui.fill_preview){studio.cancel_edit();g_ps_ui.group_preview=g_ps_ui.fill_preview=false;return;}
    if(g_ps_ui.mode==PaintMode::Saving){studio.cancel_save_apply();return;}
    if(g_ps_ui.mode==PaintMode::GalleryText&&g_ps_ui.text_target>=7){ps_mode(PaintMode::Share,"ps_share_export");return;}

    if(g_ps_ui.preset_preview){studio.cancel_edit();g_ps_ui.preset_preview=false;ps_mode(PaintMode::Browse);play(frontend::Sound::Back);return;}
    using paint_shop_input::CancelScope;
    const auto scope=paint_shop_input::cancel_scope(g_ps_ui.mode,!g_ps_ui.scalar_id.empty(),g_ps_ui.drawing,
        g_ps_ui.wear_preview||((studio.preview_override_active()||g_ps_ui.part_preview)&&!g_ps_ui.suppress_preview));
    switch(scope){
        case CancelScope::ExactEntry: ps_mode(g_ps_ui.scalar_return_mode,g_ps_ui.scalar_id.c_str());return;
        case CancelScope::Scalar:
            if(g_ps_ui.scalar_transaction)studio.cancel_edit();
            else {g_ps_ui.scalar_restore_id=g_ps_ui.scalar_id;g_ps_ui.scalar_restore_value=g_ps_ui.scalar_initial;}
            g_ps_ui.scalar_transaction=false;g_ps_ui.scalar_id.clear();play(frontend::Sound::Back);return;
        case CancelScope::Stroke: studio.cancel_edit();g_ps_ui.drawing=false;return;
        case CancelScope::Transform: studio.cancel_edit();break;
        case CancelScope::Placement: if(g_ps_ui.preview_layer)studio.cancel_edit();g_ps_ui.preview_layer=0;break;
        case CancelScope::Hex: ps_mode(PaintMode::Color,"ps_custom_apply");return;
        case CancelScope::External: studio.stop_external_edit();g_ps_ui.external_watching=false;break;
        case CancelScope::Preview: ps_cancel_preview(studio);return;
        case CancelScope::ExitEditor: ps_request_exit(studio);return;
        case CancelScope::Dialog: break;
    }
    ps_cancel_preview(studio);ps_mode(PaintMode::Browse);play(frontend::Sound::Back);
}
void ps_sync_hex() {
    const auto rgba = g_ps_ui.candidate;
    std::snprintf(g_ps_ui.hex, sizeof(g_ps_ui.hex), "#%02X%02X%02X",
                  paint_studio::rgba_r(rgba), paint_studio::rgba_g(rgba), paint_studio::rgba_b(rgba));
}
bool ps_parse_hex_rgb(const char *s, uint32_t &out) {
    if (*s == '#') ++s;
    if (std::strlen(s) != 6) return false;
    for (int i=0;i<6;++i) if (!std::isxdigit(static_cast<unsigned char>(s[i]))) return false;
    out = (static_cast<uint32_t>(std::strtoul(s,nullptr,16)) << 8) | 255u;
    return true;
}
ImVec4 ps_rgba(uint32_t c) {
    return ImVec4(paint_studio::rgba_r(c)/255.f,paint_studio::rgba_g(c)/255.f,paint_studio::rgba_b(c)/255.f,1.f);
}
uint32_t ps_color(float r,float g,float b) {
    return paint_studio::make_rgba(static_cast<uint8_t>(std::lround(std::clamp(r,0.f,1.f)*255.f)),
                                  static_cast<uint8_t>(std::lround(std::clamp(g,0.f,1.f)*255.f)),
                                  static_cast<uint8_t>(std::lround(std::clamp(b,0.f,1.f)*255.f)));
}
void ps_color_open(Studio &studio) {
    g_ps_ui.candidate = studio.color_rgba();
    g_ps_ui.color_sampling=false;
    ps_sync_hex();
    ps_mode(PaintMode::Color, "ps_color_wheel");
}
void ps_begin_color_sampling(Studio &studio) {
    // Sample the applied artwork, not the temporary candidate wash.
    ps_cancel_preview(studio);
    g_ps_ui.color_sampling=true;
    g_ps_ui.focus="ps_custom_eyedropper";
}
void ps_navigate(int x,int y) {
    auto &s=g_ps_ui;
    const auto next=paint_shop_input::directional_focus(s.controls,s.focus,x,y);
    if(next!=s.focus){s.focus=next;s.suppress_preview=false;play(frontend::Sound::Move);}
}
int ps_input_port() {
    return native_garage::is_active()&&native_garage::context().origin==native_garage::Origin::SplitScreen?native_garage::context().input_port:0;
}
bool ps_mouse_allowed() {
    return !native_garage::is_active()||native_garage::context().origin!=native_garage::Origin::SplitScreen||ps_input_port()==-1;
}
bool ps_handle_key(int vk,bool down) {
    if (!Studio::instance().is_open() || !down || !ps_mouse_allowed()) return false;
    g_ps_ui.last_input_pad=false;g_ps_ui.keyboard_nav=true;
    if (g_context && ImGui::GetIO().WantTextInput && vk!=0x1b) return false;
    g_ps_ui.key_queue.push_back(vk);
    return true;
}

void draw_paint_studio_ui(int w,int h,float dt,ImDrawList *dl) {
    auto &studio=Studio::instance();
    auto &s=g_ps_ui;
    if (!studio.is_open()) { s.was_open=false; return; }
    if (!s.was_open || s.opened_vehicle!=studio.vehicle_id() || s.opened_slot!=studio.garage_slot()) {
        s=PaintStudioUiState{};
        s.opened_vehicle=studio.vehicle_id();s.opened_slot=studio.garage_slot();s.layout_hash=studio.layout_fingerprint();
        s.was_open=true;ps_load_palette_preferences(studio);
        s.mirror=studio.symmetry();s.art_color=studio.color_rgba();
        if(studio.source_read_only())s.tab=PaintTab::Files;
        HostPadState initial{};if(ps_input_port()>=0)overlay_platform_pad(ps_input_port(),&initial);s.previous_pad=initial.buttons;
        if(native_garage::is_active()&&native_garage::page()==native_garage::Page::Garage)s.focus="garage_paint";
    }
    if(s.mode==PaintMode::Saving){
        const auto result=studio.poll_save_apply();
        if(result==Studio::SaveState::Saved){
            s.pending_binding=false;ps_result(true,"Saved & applied to selected car","");
            if(s.save_exit){ps_finish_exit(studio,false);return;}
            ps_mode(PaintMode::Browse);
        }else if(result==Studio::SaveState::Cancelled||result==Studio::SaveState::Failed){
            ps_result(false,"",result==Studio::SaveState::Cancelled?"Save cancelled. Working design retained.":"Save failed. Working design retained.");
            ps_mode(PaintMode::Browse);
        }
    }
    auto &gallery=paint_gallery::Client::instance();
    static constexpr const char *gallery_sorts[]={"newest","most_liked","title","creator"};
    static constexpr const char *gallery_sort_labels[]={"Newest","Most liked","Title","Creator"};
    static constexpr const char *gallery_finishes[]={"","classic","solid","metallic","matte","pearl","chrome","rust","custom"};
    static constexpr const char *gallery_finish_labels[]={"All finishes","Classic","Gloss","Metallic","Matte","Pearl","Chrome","Rust / Weathered","Custom"};
    auto public_search=[&](){
        return gallery.search(studio.car_stem(),s.layout_hash,s.gallery_query,s.gallery_creator_filter,s.gallery_finish_filter,gallery_sorts[s.gallery_sort]);
    };
    if(!s.gallery_configured){
        gallery.configure_from_environment(studio.user_data_root());
        s.hidden_revisions=paint_gallery_preferences::load(studio.user_data_root());
        s.favorite_revisions=paint_gallery_preferences::load_favorites(studio.user_data_root());
        s.gallery_configured=true;
    }
    gallery.poll();
    if(s.gallery_unlisting&&gallery.state()!=paint_gallery::State::Busy){
        s.gallery_unlisting=false;
        if(gallery.state()==paint_gallery::State::Ready){
            ps_show_toast(gallery.message().empty()?"Listing unlisted":gallery.message());
            if(s.mode==PaintMode::GalleryDetail)ps_mode(PaintMode::Browse,"ps_library_community");
            s.gallery_offset=0;
            if(s.gallery_own)gallery.search_own();else public_search();
        }
    }
    if(!gallery.downloaded().revision.empty()&&gallery.downloaded().revision!=s.latest_cached_revision){
        s.latest_cached_revision=gallery.downloaded().revision;s.library_refresh=true;
    }
    const auto room_transfer=netplay::session().design_transfer_status();
    if(room_transfer.complete&&room_transfer.key!=s.latest_room_transfer){
        s.latest_room_transfer=room_transfer.key;s.library_refresh=true;ps_show_toast("Room gift verified. Review it in Shared With Me.");
    }
    ps_poll_desktop();
    auto &io=ImGui::GetIO();
    const float scale=std::clamp(std::min(w/1280.f,h/720.f),.66f,4.f);
    const float prev_scale=io.FontGlobalScale;
    ImFont *font=g_font_paint_body?g_font_paint_body:(g_font_main?g_font_main:ImGui::GetFont());
    io.FontGlobalScale=15.f*scale/std::max(1.f,font->FontSize);
    ImGui::PushFont(font);
    const auto accent=ImVec4(1.f,.66f,.30f,1);
    const auto green=ImVec4(.13f,.37f,.28f,1);
    const auto ink=ImVec4(.93f,.94f,.95f,1);
    const auto muted=ImVec4(.64f,.69f,.73f,1);
    // The reference rectangles are measured in pixels on the authored 1920x1080 mockups.
    // Scale them to the live surface. On non-16:9 viewports the content retains
    // the reference aspect rather than stretching typography or hit targets.
    const float px=scale/1.5f;
    const float m=20*px;
    const float header_h=76*px, nav_h=54*px,footer_h=60*px;
    const float stage_top=header_h+nav_h;
    const bool library_page=s.tab==PaintTab::Library&&s.mode==PaintMode::Browse;
    const float dock_h=library_page?h-footer_h-stage_top-2*m:282*px;
    const float dock_y=h-footer_h-dock_h;
    if(native_garage::is_active())
        studio.set_stage_viewport(stage_top/h,library_page?0.70f:dock_y/h);
    else
        studio.set_stage_viewport(0.f,1.f);
    s.last_top_bar_bottom=stage_top;
    s.last_right_inset=0;
    const float dx=s.last_mx<0?0:g_mx-s.last_mx,dy=s.last_my<0?0:g_my-s.last_my;
    s.last_mx=g_mx;s.last_my=g_my;
    const bool lmb=ps_mouse_allowed()&&(g_mouse_down||s.mouse_btn_ex[0]);
    const bool rmb=ps_mouse_allowed()&&s.mouse_btn_ex[1],mmb=ps_mouse_allowed()&&s.mouse_btn_ex[2];
    if (std::hypot(dx,dy)>2 || lmb || rmb || mmb || std::abs(s.wheel_delta)>.01f) {s.last_input_pad=false;s.keyboard_nav=false;}
    bool accept=false, sample_accept=false;
    int move_x=0,move_y=0;
    bool focus_next=false;
    auto cycle_tab=[&](int delta) {
        if(s.tab==PaintTab::Library){
            constexpr int pages[]={0,3,1,4,2};int index=0;
            for(int i=0;i<5;++i)if(pages[i]==s.library_page)index=i;
            s.library_page=pages[(index+delta+5)%5];s.gallery_offset=0;
            if(s.library_page==2&&gallery.configured()&&gallery.state()!=paint_gallery::State::Busy){s.gallery_own=false;public_search();}
            ps_mode(PaintMode::Browse);
            return;
        }
        if(native_garage::is_active()&&native_garage::page()!=native_garage::Page::PaintShop){
            const int current=native_garage::page()==native_garage::Page::Parts?2:0;
            const int next=(current+delta+4)%4;
            if(next==0||next==2){native_garage::set_page(next==0?native_garage::Page::Garage:native_garage::Page::Parts);ps_mode(PaintMode::Browse);}
            else {native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,next==1?PaintTab::Base:PaintTab::Library);}
            return;
        }
        constexpr PaintTab visible[]={PaintTab::Base,PaintTab::Finish,PaintTab::Presets,PaintTab::Vinyl,PaintTab::Text,PaintTab::Layers,PaintTab::Files};
        int current=0;
        const auto active=s.tab==PaintTab::Tools?PaintTab::Vinyl:s.tab==PaintTab::Library?PaintTab::Files:s.tab;
        for(int i=0;i<7;++i)if(visible[i]==active)current=i;
        ps_switch_tab(studio,visible[(current+delta+7)%7]);
    };
    auto begin_camera=[&] { if(s.scalar_id.empty()&&s.mode!=PaintMode::Camera){s.camera_before=studio.capture_camera();s.camera_pan=false;s.camera_return_mode=s.mode;s.camera_return_focus=s.focus;ps_mode(PaintMode::Camera,"ps_camera_0");} };
    auto commands=[&] { if(s.scalar_id.empty())ps_mode(PaintMode::Commands,"ps_save"); };
    auto key_queue=std::move(s.key_queue);s.key_queue.clear();
    for(int vk:key_queue) {
        if(vk==0x1b) {ps_cancel(studio);continue;}
        if(g_ctrl&&vk=='S'&&s.mode==PaintMode::Browse) {ps_save_current(studio);continue;}
        if(g_ctrl&&vk=='Z'&&s.mode==PaintMode::Browse) {if(g_shift)studio.redo();else studio.undo();continue;}
        if(g_ctrl&&vk=='Y'&&s.mode==PaintMode::Browse) {studio.redo();continue;}
        if(vk=='Q'&&s.mode==PaintMode::Browse) {cycle_tab(-1);continue;}
        if(vk=='E'&&s.mode==PaintMode::Browse) {cycle_tab(1);continue;}
        if(vk=='C'&&(s.mode==PaintMode::Browse||s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)) {begin_camera();continue;}
        if(vk==0x0d) accept=true;
        if(vk==0x09||vk==0x75) focus_next=true;
        if(vk==0x25) move_x=-1;
        if(vk==0x27) move_x=1;
        if(vk==0x26) move_y=-1;
        if(vk==0x28) move_y=1;
        if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit) {
            if(vk==0xdb) s.rotation-=1;
            if(vk==0xdd) s.rotation+=1;
        }
    }
    HostPadState pad{};if(ps_input_port()>=0)overlay_platform_pad(ps_input_port(),&pad);
    const auto axis=[](uint8_t n){const int v=static_cast<int>(n)-128;return std::abs(v)<17?0.f:(v>0?v-16:v+16)/112.f;};
    float lx=0,ly=0,rx=0,ry=0,lt=0,rt=0;
    uint16_t pressed=0;
    if(pad.connected) {
        lx=axis(pad.lx);ly=axis(pad.ly);rx=axis(pad.rx);ry=axis(pad.ry);
        lt=(pad.buttons&PAD_L2)?1.f:pad.pressure[10]/255.f;rt=(pad.buttons&PAD_R2)?1.f:pad.pressure[11]/255.f;
        pressed=pad.buttons & ~s.previous_pad;s.previous_pad=pad.buttons;
        if(pad.buttons||std::abs(lx)+std::abs(ly)+std::abs(rx)+std::abs(ry)>.02f||lt+rt>.05f)s.last_input_pad=true;
        int mx=((pad.buttons&PAD_RIGHT)!=0)-((pad.buttons&PAD_LEFT)!=0);
        int my=((pad.buttons&PAD_DOWN)!=0)-((pad.buttons&PAD_UP)!=0);
        if(!mx)mx=lx>.5f?1:lx<-.5f?-1:0;
        if(!my)my=ly>.5f?1:ly<-.5f?-1:0;
        const auto now=platform_time_us();
        if(mx!=s.repeat_x||my!=s.repeat_y||((mx||my)&&now>=s.repeat_at)) {
            move_x=mx;move_y=my;s.repeat_at=now+(mx!=s.repeat_x||my!=s.repeat_y?350000:90000);
            s.repeat_x=mx;s.repeat_y=my;
        }
        if(pressed&PAD_CIRCLE)ps_cancel(studio);
        else if(pressed&PAD_CROSS)accept=true;
        if(s.mode==PaintMode::Browse&&s.scalar_id.empty()) {
            if(pressed&PAD_L1)cycle_tab(-1);
            if(pressed&PAD_R1)cycle_tab(1);
            if(pressed&PAD_TRIANGLE)begin_camera();
            if(pressed&PAD_START)commands();
            if((pressed&PAD_SQUARE)&&s.tab==PaintTab::Base)ps_color_open(studio);
        }
        if((s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)&&(pressed&PAD_TRIANGLE))begin_camera();
        if(pressed&PAD_SELECT&&s.scalar_id.empty())focus_next=true;
        if((pressed&PAD_SQUARE)&&!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact){
            s.scalar_return_mode=s.mode;std::snprintf(s.text,sizeof(s.text),"%.3f",s.scalar_value);ps_mode(PaintMode::ScalarExact,"ps_text_done");
        }
    } else s.previous_pad=0;
    if(s.mode==PaintMode::Color&&s.scalar_id.empty()&&(pressed&PAD_TRIANGLE)){
        if(s.color_sampling)s.color_sampling=false;else ps_begin_color_sampling(studio);
    }
    if(s.mode==PaintMode::Color&&s.color_sampling){
        if(s.last_input_pad||s.keyboard_nav){
            s.pointer_x=std::clamp(s.pointer_x+lx*dt*.5f+move_x*.006f,0.f,1.f);
            s.pointer_y=std::clamp(s.pointer_y+ly*dt*.5f+move_y*.006f,stage_top/h,dock_y/h);
        }
        sample_accept=accept;accept=false;move_x=move_y=0;focus_next=false;
    }else if(s.mode==PaintMode::Color && s.focus=="ps_color_wheel") {
        ImVec4 c=ps_rgba(s.candidate);float hue,sat,val;ImGui::ColorConvertRGBtoHSV(c.x,c.y,c.z,hue,sat,val);
        if(s.last_input_pad) {hue+=lx*dt/6; sat-=ly*dt*.25f;val+=(rt-lt)*dt*.25f;}
        hue+=move_x/360.f;sat-=move_y*.01f;
        hue-=std::floor(hue);sat=std::clamp(sat,0.f,1.f);val=std::clamp(val,0.f,1.f);
        ImGui::ColorConvertHSVtoRGB(hue,sat,val,c.x,c.y,c.z);s.candidate=ps_color(c.x,c.y,c.z);ps_sync_hex();
        move_x=move_y=0;
        if(accept){s.focus="ps_custom_apply";accept=false;}
    }
    if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit) {
        const bool viewport_focus=s.focus.empty()||s.focus=="ps_stamp_vinyl"||s.focus=="ps_transform_apply";
        if(s.mode==PaintMode::Placement&&s.last_input_pad&&viewport_focus&&s.scalar_id.empty()) {
            s.pointer_x=std::clamp(s.pointer_x+lx*dt*.45f,0.f,1.f);
            s.pointer_y=std::clamp(s.pointer_y+ly*dt*.45f,stage_top/h,dock_y/h);
            const auto hit=studio.update_pointer(s.pointer_x,s.pointer_y,static_cast<float>(w)/h);
            s.position_valid=hit.hit;if(hit.hit){s.u=hit.uv[0];s.v=hit.uv[1];s.projector_triangle=hit.tri_idx;}
            if(pressed&PAD_SELECT) s.focus="ps_stamp_vinyl";
        } else if(s.mode==PaintMode::LayerEdit&&s.last_input_pad&&viewport_focus&&s.scalar_id.empty()) {
            s.u=std::clamp(s.u+lx*dt*.3f+move_x*.001f,0.f,1.f);s.v=std::clamp(s.v+ly*dt*.3f+move_y*.001f,0.f,1.f);
        }
        if(s.last_input_pad&&viewport_focus&&s.scalar_id.empty()) {
            const float old=s.width;s.width=std::clamp(s.width+(rt-lt)*dt*.3f,.01f,1.f);
            s.height=std::clamp(s.aspect_locked?s.height*s.width/old:s.height+(rt-lt)*dt*.3f,.01f,1.f);
            s.rotation=std::clamp(s.rotation+rx*dt*90,-180.f,180.f);
            // LS moves the viewport reticle; D-pad remains available to move
            // focus to the precise controls or mirror/camera actions.
            if(!(pad.buttons&(PAD_LEFT|PAD_RIGHT|PAD_UP|PAD_DOWN)))move_x=move_y=0;
        }
        if(accept&&s.last_input_pad&&!focus_next&&s.scalar_id.empty()&&(s.focus.empty()||s.focus=="ps_stamp_vinyl"||s.focus=="ps_transform_apply")){s.focus=s.mode==PaintMode::Placement?"ps_stamp_vinyl":"ps_transform_apply";}
    } else if(s.mode==PaintMode::Browse||s.mode==PaintMode::Camera) {
        if(s.tab!=PaintTab::Tools||s.mode==PaintMode::Camera)studio.zoom_camera((lt-rt)*dt*3);
        if(s.mode==PaintMode::Camera&&s.camera_pan)studio.pan_camera(rx*dt*2.4f,ry*dt*1.8f);
        else studio.orbit_camera(rx*dt*2.4f,ry*dt*1.8f);
    }
    const bool direct_garage=native_garage::is_active() && native_garage::page()!=native_garage::Page::PaintShop;
    const bool parts=direct_garage && native_garage::page()==native_garage::Page::Parts;
    static paint_shop_reference_cards::PartSelection part_selection;
    static bool finish_properties_open=false;
    const auto garage_parts=parts?native_garage::parts():std::vector<native_garage::PartStatus>{};
    const bool part_inspection=parts&&s.mode==PaintMode::ConfirmPart;
    const auto part_fit=part_inspection?native_garage::inspect_part(s.pending_part):native_garage::PartFit{};
    auto inspect_part=[&](const native_garage::PartStatus &part){
        s.pending_part=part.part_key;s.pending_part_name=part.category+" / "+part.installed;
        s.pending_part_price=part.price;ps_mode(PaintMode::ConfirmPart,"garage_part_cancel");
    };
    int slider_step=0;
    if (!s.scalar_id.empty() && s.mode!=PaintMode::ScalarExact) { slider_step=move_x;move_x=move_y=0;focus_next=false; }
    if(focus_next&&!s.controls.empty()) {
        auto it=std::find_if(s.controls.begin(),s.controls.end(),[&](const auto &c){return c.id==s.focus;});
        for(size_t idx=0;idx<s.controls.size();++idx){if(it==s.controls.end()||++it==s.controls.end())it=s.controls.begin();if(it->enabled){s.focus=it->id;break;}}
    }
    ps_navigate(move_x,move_y);
    if(!studio.is_open()){io.FontGlobalScale=prev_scale;ImGui::PopFont();return;}
    std::string remote;
    {std::lock_guard<std::mutex>lk(g_ui_tree_mtx);remote.swap(g_pending_activate_id);}
    if(accept)s.select_id=s.focus;
    std::vector<OverlayUiWidget> widgets;
    std::set<std::string> clipped_widgets;
    bool consumed=false;
    auto register_item=[&](const std::string &id,const char *label,const char *role,bool enabled,bool selected,bool clicked) {
        const auto mn=ImGui::GetItemRectMin(),mx=ImGui::GetItemRectMax();
        if(s.focus.empty()&&enabled)s.focus=id;
        const bool focused=s.focus==id;
        if(focused&&enabled&&(s.last_input_pad||s.keyboard_nav)){
            if(!ImGui::IsItemVisible())ImGui::SetScrollHereY(.5f);
            auto *draw=ImGui::GetWindowDrawList();
            draw->AddRect({mn.x-1*scale,mn.y-1*scale},{mx.x+1*scale,mx.y+1*scale},IM_COL32(255,180,80,42),5*scale,0,3*scale);
            draw->AddRect(mn,mx,IM_COL32(255,180,80,255),4*scale,0,1.6f*scale);
        }
        widgets.push_back({id,label,role,mn.x,mn.y,mx.x-mn.x,mx.y-mn.y,enabled,selected});
        if(!ImGui::IsItemVisible())clipped_widgets.insert(id);
        // The native focus model owns controller/keyboard confirmation. ImGui may
        // have a different internal gamepad focus; never allow that implicit click to steal A/Enter.
        const bool pointer_click=clicked&&!s.last_input_pad&&!s.keyboard_nav;
        const bool fire=paint_shop_input::activate(enabled,pointer_click,id,remote,s.select_id,consumed);
        if(fire){consumed=true;s.select_id.clear();s.focus=id;}
        return fire;
    };
    auto button=[&](const std::string &id,const char *label,ImVec2 size=ImVec2(0,0),bool enabled=true,bool selected=false) {
        if(!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact)enabled=false;
        ImGui::PushID(id.c_str());ImGui::BeginDisabled(!enabled);
        const bool primary=id=="ps_custom_apply"||id=="ps_stamp_vinyl"||id=="ps_transform_apply"||id=="ps_wear_apply"||id=="ps_gallery_publish"||id=="ps_gallery_view_design"||id=="ps_import_confirm"||id=="ps_room_send"||id=="ps_camera_done";
        if(primary&&enabled){
            ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.80f,.43f,.13f,1));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(.94f,.56f,.21f,1));
        }else if(selected)ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.20f,.22f,.25f,1));
        const bool click=ImGui::Button(label,size);
        const auto mn=ImGui::GetItemRectMin(),mx=ImGui::GetItemRectMax();
        if(selected&&enabled){
            auto *draw=ImGui::GetWindowDrawList();
            draw->AddRect(mn,mx,IM_COL32(255,172,67,220),4*scale,0,1.4f*scale);
            draw->AddRectFilled({mn.x+1*scale,mn.y+1*scale},{mn.x+3*scale,mx.y-1*scale},IM_COL32(255,172,67,205),2*scale);
        }
        if(primary&&enabled)ImGui::PopStyleColor(2);
        else if(selected)ImGui::PopStyleColor();
        const bool fire=register_item(id,label,"button",enabled,selected,click);
        ImGui::EndDisabled();ImGui::PopID();return fire;
    };
    auto slider=[&](const std::string &id,const char *label,float &value,float lo,float hi,const char *format,bool enabled=true) {
        ImGui::PushID(id.c_str());
        const bool active=s.scalar_id==id;
        if(active)ImGui::PushStyleColor(ImGuiCol_FrameBg,ImVec4(.36f,.27f,.12f,1));
        bool changed=ImGui::SliderFloat(label,&value,lo,hi,format);
        if(active)ImGui::PopStyleColor();
        if(active){
            const float old=value;
            float delta=slider_step*(hi-lo)*.01f;
            if(s.last_input_pad&&(pad.buttons&(PAD_LEFT|PAD_RIGHT))==0)delta=lx*dt*(hi-lo)*.25f;
            if(s.select_id!=id)value=std::clamp(value+delta,lo,hi);changed|=value!=old;
            s.scalar_value=value;s.scalar_lo=lo;s.scalar_hi=hi;
        }
        if(s.scalar_restore_id==id){value=s.scalar_restore_value;changed=true;s.scalar_restore_id.clear();}
        if(s.scalar_exact_id==id){value=std::clamp(s.scalar_exact_value,lo,hi);changed=true;s.scalar_exact_id.clear();}
        const bool selected=register_item(id,label,"slider",enabled,active,false);
        if(selected){
            if(active){if(s.scalar_transaction)studio.commit_edit();s.scalar_transaction=false;s.scalar_id.clear();}
            else {
                s.scalar_id=id;s.scalar_initial=value;s.scalar_value=value;s.scalar_lo=lo;s.scalar_hi=hi;
                const bool document=id.starts_with("ps_layer_op_")||id=="ps_roughness"||id=="ps_metallic"||id=="ps_clearcoat";
                s.scalar_transaction=document&&!studio.edit_active()&&studio.begin_edit();
            }
        }
        ImGui::PopID();return changed;
    };
    constexpr ImGuiWindowFlags flags=ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoCollapse;
    auto window=[&](const char *id,float x,float y,float width,float height){
        ImGui::SetNextWindowPos({x,y});ImGui::SetNextWindowSize({width,height});
        const std::string_view role(id);
        const bool rail=role=="##PaintShopHeader"||role=="##PaintShopTabs"||role=="##PaintShopFooter";
        // Flat regions sampled directly from the approved mockups.
        const ImVec4 background=role=="##PaintShopHeader"?ImVec4(21/255.f,24/255.f,29/255.f,1):
            role=="##PaintShopTabs"?ImVec4(18/255.f,21/255.f,26/255.f,1):
            role=="##PaintShopFooter"?ImVec4(22/255.f,25/255.f,32/255.f,1):
            role=="##PaintShopDock"?ImVec4(31/255.f,36/255.f,42/255.f,1):
            role=="##GalleryBrowsePane"?ImVec4(25/255.f,29/255.f,34/255.f,1):
            ImVec4(23/255.f,26/255.f,33/255.f,1);
        ImGui::PushStyleColor(ImGuiCol_WindowBg,background);
        if(rail)ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,0.f);
        if(role=="##GalleryBrowsePane")ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize,0.f);
        const bool visible=ImGui::Begin(id,nullptr,flags|(rail?ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoScrollWithMouse:0));
        if(role=="##GalleryBrowsePane")ImGui::PopStyleVar();
        if(rail)ImGui::PopStyleVar();
        ImGui::PopStyleColor();
        return visible;
    };
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,5*scale);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{12*scale,8*scale});
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,{8*scale,5*scale});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{7*scale,6*scale});
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,3*scale);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize,1*scale);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize,1*scale);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,3*scale);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize,8*scale);
    ImGui::PushStyleColor(ImGuiCol_WindowBg,ImVec4(.095f,.12f,.15f,.97f));
    ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.095f,.12f,.15f,0.f));
    ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.165f,.19f,.23f,1));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(.24f,.28f,.33f,1));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,ImVec4(.36f,.29f,.20f,1));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab,accent);
    ImGui::PushStyleColor(ImGuiCol_CheckMark,accent);
    ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.22f,.26f,.31f,1));
    ImGui::PushStyleColor(ImGuiCol_Text,ink);
    ImGui::PushStyleColor(ImGuiCol_TextDisabled,muted);
    ImGui::PushStyleColor(ImGuiCol_FrameBg,ImVec4(.11f,.145f,.18f,1));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,ImVec4(.18f,.22f,.27f,1));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive,ImVec4(.22f,.25f,.29f,1));
    ImGui::PushStyleColor(ImGuiCol_Separator,ImVec4(.24f,.28f,.33f,1));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg,ImVec4(.08f,.10f,.12f,.5f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab,ImVec4(.28f,.33f,.38f,1));
    auto at=[&](float x,float y){ImGui::SetCursorPos({x*px,y*px});};
    auto heading=[&](const char *label,float size=21.f){
        ImFont *display=g_font_main?g_font_main:font;
        ImGui::PushFont(display);
        ImGui::SetWindowFontScale(size*font->FontSize/(15.f*display->FontSize));
        // SetWindowFontScale multiplies the global scale; correct for fonts with different sizes.
        ImGui::TextUnformatted(label);
        ImGui::SetWindowFontScale(1.f);ImGui::PopFont();
    };
    auto property=[&](const char *label,const std::string &value){
        const auto a=ImGui::GetCursorScreenPos();
        const float width=ImGui::GetContentRegionAvail().x;
        const float height=46*px;
        auto *draw=ImGui::GetWindowDrawList();
        const ImVec2 b{a.x+width,a.y+height};
        draw->AddRectFilled(a,b,IM_COL32(35,42,50,255),3*scale);
        draw->AddRect(a,b,IM_COL32(57,64,74,255),3*scale);
        draw->AddText({a.x+8*px,a.y+(height-ImGui::GetFontSize())/2},IM_COL32(177,187,195,255),label);
        const float value_max=width*.58f;
        draw->PushClipRect({a.x+width-value_max,a.y},{b.x-8*scale,b.y},true);
        const auto text=ImGui::CalcTextSize(value.c_str());
        draw->AddText({std::max(a.x+width-value_max,b.x-8*scale-text.x),a.y+(height-ImGui::GetFontSize())/2},IM_COL32(240,241,242,255),value.c_str());
        draw->PopClipRect();
        ImGui::Dummy({width,height});
    };
    auto tab_button=[&](const std::string &id,const char *label,float width,bool enabled,bool selected){
        ImGui::PushID(id.c_str());ImGui::BeginDisabled(!enabled);
        ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(.17f,.20f,.24f,1));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,ImVec4(.20f,.23f,.27f,1));
        ImGui::PushStyleColor(ImGuiCol_Text,selected?accent:ink);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize,0.f);
        ImFont *display=g_font_main?g_font_main:font;
        ImGui::PushFont(display);
        ImGui::SetWindowFontScale(27.f*px*font->FontSize/(15.f*scale*display->FontSize));
        const bool clicked=ImGui::Button(label,{width,52*px});
        ImGui::SetWindowFontScale(1.f);ImGui::PopFont();
        ImGui::PopStyleVar();ImGui::PopStyleColor(4);
        if(selected){
            const auto a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
            ImGui::GetWindowDrawList()->AddRectFilled({a.x+1*scale,b.y-2*scale},{b.x-1*scale,b.y},IM_COL32(255,172,67,255));
        }
        const bool fire=register_item(id,label,"tab",enabled,selected,clicked);
        ImGui::EndDisabled();ImGui::PopID();return fire;
    };
    const auto mode_at_layout=s.mode;
    const auto tab_at_layout=s.tab;
    const auto page_at_layout=native_garage::page();
    const bool modal=s.mode==PaintMode::Saving||s.mode==PaintMode::Exit||s.mode==PaintMode::Replace||s.mode==PaintMode::Hex||s.mode==PaintMode::Text||s.mode==PaintMode::Import||s.mode==PaintMode::SaveAs||s.mode==PaintMode::Commands||s.mode==PaintMode::Camera||s.mode==PaintMode::FileBrowser||s.mode==PaintMode::ConfirmPart||s.mode==PaintMode::LayerName||s.mode==PaintMode::Share||s.mode==PaintMode::External||s.mode==PaintMode::GalleryDetail||s.mode==PaintMode::GalleryText||s.mode==PaintMode::PartTarget||s.mode==PaintMode::ScalarExact;
    ImDrawList *stage_draw=ImGui::GetBackgroundDrawList();
    if(library_page)stage_draw->AddRectFilled({0,stage_top},{static_cast<float>(w),h-footer_h},IM_COL32(25,29,34,255));
    else if(s.uv_split)ps_draw_uv_preview(w,h,stage_top,dock_y,stage_draw);
    else if (native_garage::is_active() && (!native_garage::uses_compatibility_scene() || native_garage::damage_preview_active() || studio.applied_comparison() || studio.preview_lighting()!=paint_studio::PreviewLighting::Garage)) ps_draw_body_preview(w,h,stage_draw);
    const bool floating_base_slice = (!direct_garage && !library_page && s.tab == PaintTab::Base && s.mode == PaintMode::Browse && !studio.hud_hidden());
    if (floating_base_slice) {
        g_ps_anim.begin_frame(io.DeltaTime);
        const uint32_t blur_tex = g_ps_stage_texture
            ? g_ps_stage_blur_texture
            : kOverlayBackdropBlurTex;
        const uint32_t crest_tex = ps_ensure_crest_texture();
        ImFont *disp_font = g_font_main ? g_font_main : font;
        ImFont *body_font = g_font_paint_body ? g_font_paint_body : disp_font;
        const float pulse = g_ps_anim.glow_pulse();
        const bool is_pad = s.last_input_pad;

        const float wf = static_cast<float>(w), hf = static_cast<float>(h);
        // Subtle viewport vignette + edge scrims (zero opaque chrome!).
        paint_ui::kit::DrawFeatheredScrimRect(stage_draw, {0, 0}, {wf, 190.f * px},
            paint_ui::tokens::col_scrim(205), paint_ui::tokens::col_scrim(140),
            paint_ui::tokens::col_scrim(0),   paint_ui::tokens::col_scrim(0));
        paint_ui::kit::DrawFeatheredScrimRect(stage_draw, {0, hf - 132.f * px}, {wf, hf},
            paint_ui::tokens::col_scrim(0),   paint_ui::tokens::col_scrim(0),
            paint_ui::tokens::col_scrim(225), paint_ui::tokens::col_scrim(225));
        paint_ui::kit::DrawFeatheredScrimRect(stage_draw, {wf - 460.f * px, 0}, {wf, hf * 0.65f},
            paint_ui::tokens::col_scrim(0),   paint_ui::tokens::col_scrim(130),
            paint_ui::tokens::col_scrim(0),   paint_ui::tokens::col_scrim(0));

        // 1) Invisible full-screen host window for our floating hitboxes & ImDrawList art.
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0.f, 0.f});
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({wf, hf});
        if (ImGui::Begin("##PaintShopFloatingBase", nullptr,
                         ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoTitleBar |
                         ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_NoBringToFrontOnFocus)) {
            ImDrawList *fdraw = ImGui::GetWindowDrawList();

            auto invisible_hit = [&](const std::string &id, const char *label, const char *role,
                                     ImVec2 p, ImVec2 sz, bool enabled, bool selected,
                                     bool &out_hov, bool &out_act) {
                ImGui::PushID(id.c_str());
                ImGui::SetCursorScreenPos(p);
                const bool clicked = ImGui::InvisibleButton("##hit", sz);
                out_hov = ImGui::IsItemHovered();
                out_act = ImGui::IsItemActive();
                const bool fire = register_item(id, label, role, enabled, selected, clicked);
                ImGui::PopID();
                return fire;
            };

            // Track focus SFX cleanly once per focus change.
            if (!s.focus.empty() && s.focus != g_ps_last_focus_sfx) {
                if (!g_ps_last_focus_sfx.empty()) play(frontend::Sound::Move);
                g_ps_last_focus_sfx = s.focus;
            }

            // ---- Top-left: metallic winged crest + title + dotted amber crosshair rules ----
            const ImVec2 hdr_a{32.f * px, 22.f * px};
            const ImVec2 hdr_b{328.f * px, 96.f * px};
            paint_ui::kit::DrawCrosshairRules(fdraw, hdr_a, hdr_b, px);
            if (crest_tex) {
                const float ch = 66.f * px;
                const float cw = ch * (float(paint_ui_assets::kCrestWidth) / float(paint_ui_assets::kCrestHeight));
                fdraw->AddImage(static_cast<ImTextureID>(crest_tex),
                                {hdr_a.x + 2.f * px, hdr_a.y + 4.f * px},
                                {hdr_a.x + 2.f * px + cw, hdr_a.y + 4.f * px + ch});
            }
            const float title_x = hdr_a.x + 132.f * px;
            paint_ui::kit::DrawShadowedText(fdraw, disp_font, 40.f * px,
                                            {title_x, hdr_a.y + 8.f * px},
                                            paint_ui::tokens::col_text_primary(), "PAINT SHOP", px, false);
            std::string stem_up = studio.car_stem();
            std::transform(stem_up.begin(), stem_up.end(), stem_up.begin(),
                           [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
            const std::string sub = "GARAGE BAY 03  ·  " + stem_up;
            paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px,
                                            {title_x + 1.f * px, hdr_a.y + 52.f * px},
                                            paint_ui::tokens::col_text_muted(), sub.c_str(), px, false);

            // Subtle status pill tucked cleanly beside subtitle.
            const char *status = studio.preview_override_active() ? "PREVIEW"
                               : studio.is_dirty() ? "UNSAVED"
                               : s.pending_binding ? "READY" : "SAVED";
            const bool is_saved = std::string_view(status) == "SAVED";
            const ImVec2 st_sz = body_font->CalcTextSizeA(11.f * px, FLT_MAX, 0.f, status);
            const ImVec2 st_a{hdr_a.x + 2.f * px, hdr_b.y + 10.f * px};
            const ImVec2 st_b{st_a.x + st_sz.x + 18.f * px, st_a.y + 20.f * px};
            fdraw->AddRectFilled(st_a, st_b, is_saved ? paint_ui::tokens::col_saved_bg() : paint_ui::tokens::col_dirty_bg(), 4.f * px);
            fdraw->AddRect(st_a, st_b, is_saved ? paint_ui::tokens::col_saved_fg(135) : paint_ui::tokens::col_amber(155), 4.f * px);
            paint_ui::kit::DrawShadowedText(fdraw, body_font, 11.f * px,
                                            {st_a.x + 9.f * px, st_a.y + (20.f * px - st_sz.y) * 0.5f},
                                            is_saved ? paint_ui::tokens::col_saved_fg() : paint_ui::tokens::col_dirty_fg(),
                                            status, px, false);

            // Subtle save/undo icon actions on top-left next to status pill (zero clutter!).
            {
                bool hov = false, act = false;
                const ImVec2 sv_a{st_b.x + 10.f * px, st_a.y};
                const ImVec2 sv_b{sv_a.x + 96.f * px, st_b.y};
                const bool save_en = !studio.edit_active();
                if (invisible_hit("ps_save", "Save & Apply", "button", sv_a, {sv_b.x - sv_a.x, sv_b.y - sv_a.y}, save_en, false, hov, act)) {
                    play(frontend::Sound::Select);
                    ps_save_current(studio);
                }
                const auto &an = g_ps_anim.update("ps_save", hov, s.focus == "ps_save", act);
                fdraw->AddRectFilled(sv_a, sv_b, paint_ui::tokens::col_glass_tint(int(145 + 45 * an.hover)), 4.f * px);
                fdraw->AddRect(sv_a, sv_b, hov ? paint_ui::tokens::col_amber(210) : paint_ui::tokens::col_border_metal(65), 4.f * px);
                const ImVec2 sv_ts = body_font->CalcTextSizeA(11.f * px, FLT_MAX, 0.f, "SAVE");
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 11.f * px,
                                                {sv_a.x + (sv_b.x - sv_a.x - sv_ts.x) * 0.5f, sv_a.y + (20.f * px - sv_ts.y) * 0.5f},
                                                hov ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_primary(215), "SAVE", px);
            }

            // ---- Top-center: Skewed frosted-glass tab bar (Mockup 4 signature motif!) ----
            struct TabSpec { PaintTab tab; const char *short_label; float width; };
            static constexpr TabSpec kTabs[6] = {
                {PaintTab::Base,   "BASE PAINT", 132.f},
                {PaintTab::Finish, "FINISH",      96.f},
                {PaintTab::Presets,"PRESETS",    104.f},
                {PaintTab::Vinyl,  "VINYLS",      96.f},
                {PaintTab::Layers, "LAYERS",      96.f},
                {PaintTab::Files,  "SAVE",        84.f},
            };
            const float skew = paint_ui::tokens::kTabSkewPx * px;
            const float tab_h = 44.f * px;
            float total_tw = 0.f;
            for (const auto &ts : kTabs) total_tw += ts.width * px;
            const float bar_pad = 58.f * px;
            const float bar_w = total_tw + bar_pad * 2.f;
            const float bar_x = (w - bar_w) * 0.5f;
            const float bar_y = 32.f * px;
            paint_ui::kit::DrawGlassPanel(fdraw, {bar_x, bar_y}, {bar_x + bar_w, bar_y + tab_h},
                                          6.f * px, px, w, h, blur_tex);

            paint_ui::kit::DrawCapsuleGlyph(fdraw, body_font, 12.f * px,
                                            {bar_x + 12.f * px, bar_y + 10.f * px},
                                            is_pad ? "LB" : "Q", px);
            paint_ui::kit::DrawCapsuleGlyph(fdraw, body_font, 12.f * px,
                                            {bar_x + bar_w - 46.f * px, bar_y + 10.f * px},
                                            is_pad ? "RB" : "E", px);

            // Compute & glide active tab highlight parallelogram.
            float cur_x = bar_x + bar_pad - skew * 0.5f;
            float active_tx = cur_x, active_tw = kTabs[0].width * px;
            for (int i = 0; i < 6; ++i) {
                const float tw = kTabs[i].width * px;
                if (kTabs[i].tab == s.tab) { active_tx = cur_x; active_tw = tw; }
                cur_x += tw;
            }
            g_ps_anim.glide_tab(active_tx, active_tw);
            paint_ui::kit::AddSkewedQuad(fdraw, g_ps_anim.tab_x, bar_y + 2.f * px,
                                         g_ps_anim.tab_w, tab_h - 4.f * px, skew,
                                         paint_ui::tokens::col_amber_deep(115));
            fdraw->AddLine({g_ps_anim.tab_x + 2.f * px, bar_y + tab_h - 2.f * px},
                           {g_ps_anim.tab_x + g_ps_anim.tab_w - 2.f * px, bar_y + tab_h - 2.f * px},
                           paint_ui::tokens::col_amber_bright(int(245 * pulse)), 2.5f * px);
            fdraw->AddLine({g_ps_anim.tab_x + 6.f * px, bar_y + tab_h},
                           {g_ps_anim.tab_x + g_ps_anim.tab_w - 6.f * px, bar_y + tab_h},
                           paint_ui::tokens::col_amber(int(85 * pulse)), 6.f * px);

            // Draw individual skewed tab dividers + clickable labels.
            cur_x = bar_x + bar_pad - skew * 0.5f;
            for (int i = 0; i < 6; ++i) {
                const auto &spec = kTabs[i];
                const float tw = spec.width * px;
                if (i > 0) {
                    fdraw->AddLine({cur_x + skew, bar_y + 9.f * px},
                                   {cur_x, bar_y + tab_h - 9.f * px},
                                   IM_COL32(255, 255, 255, 36), 1.f * px);
                }
                const int tab_idx = static_cast<int>(spec.tab);
                const bool sel = (spec.tab == s.tab);
                const bool en = !studio.source_read_only() || spec.tab == PaintTab::Files;
                bool hov = false, act = false;
                if (invisible_hit(kPaintTabIds[tab_idx], kPaintTabLabels[tab_idx], "tab",
                                  {cur_x, bar_y}, {tw, tab_h}, en, sel, hov, act)) {
                    play(frontend::Sound::Select);
                    ps_switch_tab(studio, spec.tab);
                }
                const auto &ta = g_ps_anim.update(kPaintTabIds[tab_idx], hov, s.focus == kPaintTabIds[tab_idx], act);
                const ImVec2 lsz = disp_font->CalcTextSizeA(17.f * px, FLT_MAX, 0.f, spec.short_label);
                const ImU32 tcol = sel ? paint_ui::tokens::col_amber_bright()
                                 : (hov || ta.focus > 0.1f) ? paint_ui::tokens::col_text_primary()
                                 : paint_ui::tokens::col_text_primary(175);
                paint_ui::kit::DrawShadowedText(fdraw, disp_font, 17.f * px,
                                                {cur_x + skew * 0.5f + (tw - lsz.x) * 0.5f,
                                                 bar_y + (tab_h - lsz.y) * 0.5f},
                                                tcol, spec.short_label, px, sel);
                cur_x += tw;
            }

            // ---- Top-right: 4-layer frosted glass Palette card (zero sidebar clutter!) ----
            const float card_w = 376.f * px;
            const float card_h = 378.f * px;
            const ImVec2 card_a{w - card_w - 32.f * px, 134.f * px};
            const ImVec2 card_b{card_a.x + card_w, card_a.y + card_h};
            paint_ui::kit::DrawGlassPanel(fdraw, card_a, card_b,
                                          paint_ui::tokens::kRadiusPanel * px, px, w, h, blur_tex);

            // Sub-tabs: Palette / Recent / Favorites
            const char *p_ids[3] = {"ps_palette_main", "ps_palette_recent", "ps_palette_favorites"};
            const char *p_labels[3] = {"Palette", "Recent", "Favorites"};
            const float p_widths[3] = {88.f, 88.f, 102.f};
            float px_cur = card_a.x + 22.f * px;
            for (int i = 0; i < 3; ++i) {
                const float pw = p_widths[i] * px;
                bool hov = false, act = false;
                if (invisible_hit(p_ids[i], p_labels[i], "tab",
                                  {px_cur, card_a.y + 14.f * px}, {pw, 30.f * px},
                                  true, s.palette_page == i, hov, act)) {
                    play(frontend::Sound::Select);
                    s.palette_page = i;
                }
                const bool sel = (s.palette_page == i);
                const ImVec2 psz = body_font->CalcTextSizeA(15.f * px, FLT_MAX, 0.f, p_labels[i]);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 15.f * px,
                                                {px_cur + (pw - psz.x) * 0.5f, card_a.y + 20.f * px},
                                                sel ? paint_ui::tokens::col_text_primary()
                                                    : hov ? paint_ui::tokens::col_text_primary(220)
                                                    : paint_ui::tokens::col_text_muted(),
                                                p_labels[i], px, sel);
                if (sel) {
                    fdraw->AddLine({px_cur + 12.f * px, card_a.y + 44.f * px},
                                   {px_cur + pw - 12.f * px, card_a.y + 44.f * px},
                                   paint_ui::tokens::col_amber_bright(), 2.f * px);
                }
                if (i < 2) {
                    paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px,
                                                    {px_cur + pw + 2.f * px, card_a.y + 21.f * px},
                                                    paint_ui::tokens::col_text_dim(), "/", px);
                }
                px_cur += pw + 12.f * px;
            }
            fdraw->AddLine({card_a.x + 18.f * px, card_a.y + 50.f * px},
                           {card_b.x - 18.f * px, card_a.y + 50.f * px},
                           IM_COL32(255, 255, 255, 28), 1.f * px);

            // 6x3 glossy swatch grid (with 1/2 page toggle for all 36 retail colors!).
            bool preview = false;
            uint32_t preview_rgba = studio.color_rgba();
            const char *preview_name = nullptr;
            const auto palette_colors = s.palette_page == 1 ? s.recent_colors : s.favorite_colors;
            const int total_count = s.palette_page == 0 ? 36 : static_cast<int>(palette_colors.size());
            const int start_idx = (s.palette_page == 0) ? (g_ps_base_swatch_page * 18) : 0;
            const int show_count = std::min(18, std::max(0, total_count - start_idx));
            const float sw_w = 48.f * px, sw_h = 44.f * px, sw_gap = 8.f * px;
            const float grid_x = card_a.x + (card_w - (6.f * sw_w + 5.f * sw_gap)) * 0.5f;
            const float grid_y = card_a.y + 66.f * px;
            for (int k = 0; k < show_count; ++k) {
                const int i = start_idx + k;
                const uint32_t rgba = s.palette_page == 0 ? kPaintColors[i] : palette_colors[i];
                char hex_buf[12];
                std::snprintf(hex_buf, sizeof(hex_buf), "#%02X%02X%02X",
                              paint_studio::rgba_r(rgba), paint_studio::rgba_g(rgba), paint_studio::rgba_b(rgba));
                const char *label = s.palette_page == 0 ? kPaintColorNames[i] : hex_buf;
                const std::string id = (s.palette_page == 0 ? "ps_swatch_" :
                                        s.palette_page == 1 ? "ps_recent_swatch_" :
                                        "ps_favorite_swatch_") + std::to_string(i);
                const ImVec2 sa{grid_x + float(k % 6) * (sw_w + sw_gap),
                                grid_y + float(k / 6) * (sw_h + sw_gap)};
                const ImVec2 sb{sa.x + sw_w, sa.y + sw_h};
                const bool is_sel = (studio.color_rgba() == rgba);
                bool hov = false, act = false;
                if (invisible_hit(id, label, "swatch", sa, {sw_w, sw_h}, true, is_sel, hov, act)) {
                    play(frontend::Sound::Select);
                    ps_apply_color(studio, rgba);
                    s.suppress_preview = true;
                } else if (((!s.last_input_pad && !s.keyboard_nav && hov) ||
                            ((s.last_input_pad || s.keyboard_nav) && s.focus == id && !s.suppress_preview)) &&
                           !consumed) {
                    ps_preview_color(studio, rgba);
                    preview = true;
                    preview_rgba = rgba;
                    preview_name = label;
                }
                const bool is_foc = (s.focus == id && (s.last_input_pad || s.keyboard_nav));
                const auto &sw_anim = g_ps_anim.update(id.c_str(), hov, is_foc, act);
                paint_ui::kit::DrawGlossySwatch(fdraw, sa, sb, rgba, px, is_sel, hov, is_foc, sw_anim, pulse);
            }
            if (!total_count) {
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 14.f * px,
                                                {grid_x, grid_y + 54.f * px},
                                                paint_ui::tokens::col_text_muted(),
                                                s.palette_page == 1 ? "Pick a color to fill Recent."
                                                                    : "Add colors in Custom HSV.", px);
            }
            if (!preview) ps_cancel_preview(studio);

            // Page switcher `< 1/2 >` for the 36-color retail Palette.
            if (s.palette_page == 0) {
                const float py = grid_y + 3.f * (sw_h + sw_gap) + 2.f * px;
                bool hp = false, ap = false, hn = false, an = false;
                if (invisible_hit("ps_palette_prev", "Previous colors", "button", {grid_x, py}, {36.f * px, 22.f * px}, true, false, hp, ap)) {
                    g_ps_base_swatch_page = (g_ps_base_swatch_page + 1) % 2;
                    play(frontend::Sound::Move);
                }
                if (invisible_hit("ps_palette_next", "Next colors", "button", {grid_x + 84.f * px, py}, {36.f * px, 22.f * px}, true, false, hn, an)) {
                    g_ps_base_swatch_page = (g_ps_base_swatch_page + 1) % 2;
                    play(frontend::Sound::Move);
                }
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px, {grid_x + 8.f * px, py + 2.f * px},
                                                hp ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_muted(), "<", px);
                char pg_lbl[16];
                std::snprintf(pg_lbl, sizeof(pg_lbl), "%d / 2", g_ps_base_swatch_page + 1);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 12.f * px, {grid_x + 42.f * px, py + 3.f * px},
                                                paint_ui::tokens::col_text_muted(), pg_lbl, px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px, {grid_x + 96.f * px, py + 2.f * px},
                                                hn ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_muted(), ">", px);
            }

            // Footer inside glass card: Current / Preview chips + #HEX + finish readout + Custom HSV / Target pills.
            const float ft_y = card_a.y + 258.f * px;
            fdraw->AddLine({card_a.x + 18.f * px, ft_y}, {card_b.x - 18.f * px, ft_y},
                           IM_COL32(255, 255, 255, 26), 1.f * px);
            const uint32_t cur_rgba = studio.color_rgba();
            const uint32_t prv_rgba = preview ? preview_rgba : cur_rgba;
            auto draw_chip = [&](float cx, const char *cap, uint32_t rgba, bool show_hex) {
                const ImVec2 ca{cx, ft_y + 16.f * px}, cb{cx + 38.f * px, ft_y + 52.f * px};
                paint_ui::WidgetAnim idle;
                paint_ui::kit::DrawGlossySwatch(fdraw, ca, cb, rgba, px, false, false, false, idle, 1.f);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px, {cb.x + 10.f * px, ca.y + 2.f * px},
                                                paint_ui::tokens::col_text_muted(), cap, px);
                if (show_hex) {
                    char hb[12];
                    std::snprintf(hb, sizeof(hb), "#%02X%02X%02X",
                                  paint_studio::rgba_r(rgba), paint_studio::rgba_g(rgba), paint_studio::rgba_b(rgba));
                    paint_ui::kit::DrawShadowedText(fdraw, body_font, 14.f * px, {cb.x + 10.f * px, ca.y + 19.f * px},
                                                    paint_ui::tokens::col_text_primary(), hb, px);
                } else {
                    const char *fn = studio.active_finish() == FinishKind::Solid
                        ? "Gloss" : paint_studio::finish_kind_name(studio.active_finish());
                    paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px, {cb.x + 10.f * px, ca.y + 19.f * px},
                                                    paint_ui::tokens::col_text_primary(210), fn, px);
                }
            };
            draw_chip(card_a.x + 22.f * px, "Current", cur_rgba, false);
            draw_chip(card_a.x + 188.f * px, "Preview", prv_rgba, true);
            (void)preview_name;

            // Compact Custom HSV / Target pill actions at bottom of glass card.
            auto glass_pill = [&](const char *id, const char *label, ImVec2 pa, float pw) {
                bool hov = false, act = false;
                const bool fire = invisible_hit(id, label, "button", pa, {pw, 32.f * px}, true, false, hov, act);
                const auto &pa_anim = g_ps_anim.update(id, hov, s.focus == id, act);
                fdraw->AddRectFilled(pa, {pa.x + pw, pa.y + 32.f * px},
                                     paint_ui::tokens::col_glass_dark(int(165 + 50 * pa_anim.hover)), 5.f * px);
                fdraw->AddRect(pa, {pa.x + pw, pa.y + 32.f * px},
                               (hov || s.focus == id) ? paint_ui::tokens::col_amber_bright(220) : paint_ui::tokens::col_border_metal(72), 5.f * px);
                const ImVec2 lsz = body_font->CalcTextSizeA(13.f * px, FLT_MAX, 0.f, label);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px,
                                                {pa.x + (pw - lsz.x) * 0.5f, pa.y + (32.f * px - lsz.y) * 0.5f},
                                                hov ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_primary(),
                                                label, px);
                return fire;
            };
            if (glass_pill("ps_custom_color_toggle", "Custom HSV", {card_a.x + 22.f * px, card_b.y - 46.f * px}, 160.f * px)) {
                play(frontend::Sound::Select);
                ps_color_open(studio);
            }
            const std::string tgt_lbl = "Region: " + ps_clean_panel_name(s.paint_target);
            if (glass_pill("ps_paint_target", tgt_lbl.c_str(), {card_a.x + 194.f * px, card_b.y - 46.f * px}, 160.f * px)) {
                play(frontend::Sound::Select);
                ps_cancel_preview(studio);
                ps_mode(PaintMode::PartTarget, "ps_target_all");
            }

            // ---- Bottom ribbon: 1px amber-peaked horizon hairline + unboxed vector glyphs ----
            const float rib_y = h - 62.f * px;
            paint_ui::kit::DrawHorizonHairline(fdraw, 0.f, w, rib_y, px, pulse);
            float rx = 44.f * px;
            const float ry = rib_y + 30.f * px;
            auto prompt_face = [&](const char *glyph, ImU32 ring, const char *label) {
                paint_ui::kit::DrawFaceButtonGlyph(fdraw, body_font, 13.f * px, {rx + 12.f * px, ry}, 12.f * px, ring, glyph, px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 15.f * px, {rx + 32.f * px, ry - 8.f * px},
                                                paint_ui::tokens::col_text_primary(235), label, px);
                rx += 32.f * px + body_font->CalcTextSizeA(15.f * px, FLT_MAX, 0.f, label).x + 30.f * px;
            };
            auto prompt_key = [&](const char *key, const char *label) {
                const float kw = paint_ui::kit::DrawCapsuleGlyph(fdraw, body_font, 11.f * px, {rx, ry - 12.f * px}, key, px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 15.f * px, {rx + kw + 10.f * px, ry - 8.f * px},
                                                paint_ui::tokens::col_text_primary(235), label, px);
                rx += kw + 10.f * px + body_font->CalcTextSizeA(15.f * px, FLT_MAX, 0.f, label).x + 28.f * px;
            };
            if (is_pad) {
                prompt_face("A", paint_ui::tokens::col_btn_a(), "Select");
                prompt_face("X", paint_ui::tokens::col_btn_x(), "Custom HSV");
                prompt_face("Y", paint_ui::tokens::col_btn_y(), "Eyedropper");
                prompt_face("B", paint_ui::tokens::col_btn_b(), "Back");
                paint_ui::kit::DrawStickOrbitGlyph(fdraw, body_font, 10.f * px, {rx + 12.f * px, ry}, 12.f * px, px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 15.f * px, {rx + 32.f * px, ry - 8.f * px},
                                                paint_ui::tokens::col_text_primary(235), "Orbit", px);
            } else {
                prompt_key("LMB", "Select");
                prompt_key("Q / E", "Switch Tab");
                prompt_key("RMB", "Orbit");
                prompt_key("CTRL+Z", "Undo");
                prompt_key("ESC", "Back");
            }
            // Also register invisible exit action for LiveLink/Esc compatibility.
            bool eh = false, ea = false;
            if (invisible_hit("ps_exit", "Back", "button", {w - 130.f * px, rib_y + 10.f * px}, {96.f * px, 40.f * px}, true, false, eh, ea)) {
                play(frontend::Sound::Back);
                ps_request_exit(studio);
            }
            paint_ui::kit::DrawShadowedText(fdraw, body_font, 13.f * px, {w - 108.f * px, ry - 7.f * px},
                                            eh ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_muted(),
                                            "EXIT", px);
            // Toast notification if active.
            if (!s.toast_msg.empty() && platform_time_us() < s.toast_until_us) {
                const ImVec2 tsz = body_font->CalcTextSizeA(15.f * px, FLT_MAX, 0.f, s.toast_msg.c_str());
                const ImVec2 ta{(w - tsz.x) * 0.5f - 18.f * px, 90.f * px};
                const ImVec2 tb{ta.x + tsz.x + 36.f * px, ta.y + tsz.y + 18.f * px};
                paint_ui::kit::DrawGlassPanel(fdraw, ta, tb, 6.f * px, px, w, h, blur_tex);
                fdraw->AddRect(ta, tb, paint_ui::tokens::col_amber(200), 6.f * px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 15.f * px, {ta.x + 18.f * px, ta.y + 9.f * px},
                                                paint_ui::tokens::col_amber_bright(), s.toast_msg.c_str(), px);
            }
        }
        ImGui::End();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(16);ImGui::PopStyleVar(9);io.FontGlobalScale=prev_scale;ImGui::PopFont();
        if (mode_at_layout == s.mode && tab_at_layout == s.tab && page_at_layout == native_garage::page()) {
            s.controls = widgets;
            if (std::none_of(s.controls.begin(), s.controls.end(), [&](const auto &item) { return item.enabled && item.id == s.focus; })) {
                for (const auto &item : s.controls) { if (item.enabled) { s.focus = item.id; break; } }
            }
        } else s.controls.clear();
        const auto audit = [&](const char *id, std::string value) { widgets.push_back({id, std::move(value), "status", 0, 0, 0, 0, false, false}); };
        const bool stable = mode_at_layout == s.mode && tab_at_layout == s.tab && page_at_layout == native_garage::page();
        for (auto &widget : widgets) {
            if (!stable) widget.enabled = false;
            if (clipped_widgets.contains(widget.id)) { widget.w = 0; widget.h = 0; }
        }
        audit("ps_diag_mode", "browse");
        audit("ps_diag_tab", kPaintTabLabels[static_cast<int>(s.tab)]);
        audit("ps_diag_device", s.last_input_pad ? "controller" : s.keyboard_nav ? "keyboard" : "mouse");
        audit("ps_diag_focus", s.focus);
        audit("ps_diag_layout", stable ? "stable" : "transition");
        audit("ps_diag_library", s.library_page == 0 ? "local" : s.library_page == 1 ? "shared" : "community");
        audit("ps_diag_transaction", studio.edit_active() ? "editing" : studio.is_dirty() ? "dirty" : s.pending_binding ? "pending apply" : "clean");
        if (platform_time_us() < s.toast_until_us) audit("ps_diag_feedback", s.toast_msg);
        publish_ui_tree("paint_studio", std::move(widgets));
        return;
    }
    if(!studio.hud_hidden()) {
        if(window("##PaintShopHeader",0,0,w,header_h)) {
            at(32,9);heading(direct_garage?"GARAGE":library_page?"DESIGN LIBRARY":"PAINT SHOP",30.f);
            const float title_end=direct_garage?162.f:library_page?280.f:214.f;
            const auto pos=ImGui::GetWindowPos();
            ImGui::GetWindowDrawList()->AddLine({pos.x+title_end*px,pos.y+14*px},{pos.x+title_end*px,pos.y+54*px},IM_COL32(81,91,101,255),1*px);
            at(title_end+22,25);
            std::string stem=studio.car_stem();std::transform(stem.begin(),stem.end(),stem.begin(),[](unsigned char c){return static_cast<char>(std::toupper(c));});
            ImGui::TextColored(muted,"%s / %s",stem.c_str(),library_page?"COMPATIBLE DESIGNS":studio.title().empty()?"Untitled":studio.title().c_str());
            const float breadcrumb_end=ImGui::GetItemRectMax().x-pos.x;
            const char *status=library_page?(gallery.connected()?"ONLINE":"OFFLINE"):s.mode==PaintMode::Color||s.mode==PaintMode::Placement||studio.preview_override_active()||s.part_preview||s.wear_preview?"PREVIEW":studio.is_dirty()?"UNSAVED":s.pending_binding?"READY TO APPLY":"SAVED";
            const bool saved=std::string_view(status)=="SAVED";
            const float status_x=std::max((direct_garage?416.f:library_page?530.f:462.f)*px,breadcrumb_end+18*px);
            ImGui::SetCursorPos({status_x+10*px,25*px});
            const auto status_pos=ImGui::GetCursorScreenPos(),status_size=ImGui::CalcTextSize(status);
            auto *status_draw=ImGui::GetWindowDrawList();
            status_draw->AddRectFilled({status_pos.x-10*px,status_pos.y-5*px},{status_pos.x+status_size.x+10*px,status_pos.y+status_size.y+5*px},library_page?IM_COL32(32,47,63,255):saved?IM_COL32(30,65,53,255):IM_COL32(81,54,29,255),3*px);
            ImGui::TextColored(library_page?ImVec4(.73f,.85f,.96f,1):saved?ImVec4(.65f,.90f,.75f,1):accent,"%s",status);
            if(!modal||s.mode==PaintMode::Camera) {
                const bool header_active=!modal;
                const float offset=w-1920*px;
                auto header_at=[&](float x,float y){ImGui::SetCursorPos({offset+x*px,y*px});};
                if(library_page){
                    header_at(1652,18);if(button("ps_library_filters","Filters",{112*px,40*px},s.library_page==2)){s.gallery_filters_open=!s.gallery_filters_open;}
                    header_at(1780,18);if(button("ps_library_back","Back",{108*px,40*px}))ps_switch_tab(studio,PaintTab::Files);
                }else if(direct_garage){
                    header_at(1614,18);if(button("ps_cam_cycle","Camera",{132*px,40*px},header_active))begin_camera();
                    header_at(1766,18);if(button("ps_exit","Return",{122*px,40*px},header_active))ps_request_exit(studio);
                }else{
                    auto history_button=[&](const char *id,const char *label,bool undo,bool enabled){
                        const bool fired=button(id,"##history",{54*px,46*px},enabled);
                        widgets.back().label=label;
                        const ImVec2 a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
                        const float cx=(a.x+b.x)/2,cy=(a.y+b.y)/2;
                        auto *draw=ImGui::GetWindowDrawList();const auto col=enabled?IM_COL32(236,239,241,255):IM_COL32(128,140,151,255);
                        const float d=undo?-1.f:1.f;
                        draw->PathClear();draw->PathArcTo({cx,cy-1*px},10*px,undo?3.28f:-.14f,undo?6.0f:-2.86f,18);draw->PathStroke(col,0,2*px);
                        const ImVec2 tip{cx+10*px*d,cy-4*px};
                        draw->AddLine({tip.x-6*px*d,tip.y-4*px},tip,col,2*px);
                        draw->AddLine({tip.x-3*px*d,tip.y+7*px},tip,col,2*px);
                        return fired;
                    };
                    header_at(1302,14);if(history_button("ps_undo","Undo",true,header_active&&studio.can_undo()&&!studio.edit_active()))studio.undo();
                    header_at(1376,14);if(history_button("ps_redo","Redo",false,header_active&&studio.can_redo()&&!studio.edit_active()))studio.redo();
                    header_at(1448,18);if(button("ps_cam_cycle","Camera",{170*px,42*px},header_active))begin_camera();
                    header_at(1636,14);ImGui::PushStyleColor(ImGuiCol_Button,green);
                    if(button("ps_save","Save & Apply",{162*px,46*px},s.mode==PaintMode::Browse&&!studio.edit_active()))ps_save_current(studio);
                    ImGui::PopStyleColor();
                    header_at(1818,14);ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.43f,.19f,.16f,1));
                    if(button("ps_exit","Exit",{70*px,46*px},header_active))ps_request_exit(studio);
                    ImGui::PopStyleColor();
                }
            }
        }ImGui::End();
        if(window("##PaintShopTabs",0,header_h,w,nav_h)) {
            const float center_offset=(w-1920*px)/2;
            auto nav_at=[&](float x){ImGui::SetCursorPos({center_offset+x*px,0});};
            auto glyph=[&](float x,const char *label){
                const auto origin=ImGui::GetWindowPos();
                const ImVec2 a{origin.x+center_offset+x*px,origin.y+14*px},b{a.x+36*px,a.y+28*px};
                auto *draw=ImGui::GetWindowDrawList();
                draw->AddRectFilled(a,b,IM_COL32(27,33,40,255),5*px);
                draw->AddRect(a,b,IM_COL32(101,111,120,255),5*px);
                const auto ts=ImGui::CalcTextSize(label);draw->AddText({a.x+(36*px-ts.x)/2,a.y+(28*px-ts.y)/2},IM_COL32(229,232,235,255),label);
            };
            if(library_page){
                glyph(544,s.last_input_pad?"LB":"Q");
                nav_at(582);if(tab_button("ps_library_local","My Designs",160*px,true,s.library_page==0)){s.library_page=0;s.gallery_offset=0;}
                nav_at(752);if(tab_button("ps_library_stock","Stock",90*px,true,s.library_page==3)){s.library_page=3;s.gallery_offset=0;}
                nav_at(852);if(tab_button("ps_library_cached","Shared With Me",176*px,true,s.library_page==1)){s.library_page=1;s.gallery_offset=0;}
                nav_at(1038);if(tab_button("ps_library_room","This Room",136*px,true,s.library_page==4)){s.library_page=4;s.gallery_offset=0;}
                nav_at(1184);if(tab_button("ps_library_community","Community",142*px,true,s.library_page==2)){
                    s.library_page=2;s.gallery_offset=0;if(gallery.configured()&&gallery.state()!=paint_gallery::State::Busy){s.gallery_own=false;public_search();}
                }
                glyph(1340,s.last_input_pad?"RB":"E");
            }else if(direct_garage) {
                glyph(642,s.last_input_pad?"LB":"Q");
                nav_at(686);if(tab_button("garage_home","Garage",114*px,!modal,!parts)){ps_cancel_preview(studio);native_garage::set_page(native_garage::Page::Garage);ps_mode(PaintMode::Browse,"garage_paint");}
                nav_at(810);if(tab_button("garage_paint","Paint Shop",128*px,!modal,false)){native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,PaintTab::Base);}
                nav_at(948);if(tab_button("garage_parts","Parts",104*px,!modal,parts)){ps_cancel_preview(studio);native_garage::set_page(native_garage::Page::Parts);ps_mode(PaintMode::Browse);}
                nav_at(1062);if(tab_button("garage_library","Design Library",164*px,!modal,false)){native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,PaintTab::Library);}
                glyph(1238,s.last_input_pad?"RB":"E");
            } else {
                constexpr int visible[]={0,1,2,3,4,5,7};
                constexpr float starts[]={344,492,660,846,1032,1218,1402};
                constexpr float widths[]={138,156,176,192,192,192,176};
                glyph(296,s.last_input_pad?"LB":"Q");
                for(int i=0;i<7;++i){const int t=visible[i];nav_at(starts[i]);
                    const auto active=s.tab==PaintTab::Tools?PaintTab::Vinyl:s.tab==PaintTab::Library?PaintTab::Files:s.tab;
                    if(tab_button(kPaintTabIds[t],kPaintTabLabels[t],widths[i]*px,!modal&&s.mode==PaintMode::Browse&&(!studio.source_read_only()||t==static_cast<int>(PaintTab::Files)),active==static_cast<PaintTab>(t)))ps_switch_tab(studio,static_cast<PaintTab>(t));
                }
                glyph(1582,s.last_input_pad?"RB":"E");
            }
        }ImGui::End();
        if(window(library_page?"##GalleryBrowsePane":"##PaintShopDock",library_page?32*px:m,library_page?154*px:dock_y,library_page?1120*px:w-2*m,library_page?754*px:dock_h)) {
            at(library_page?0:24,library_page?2:12);heading(direct_garage?(parts?(part_selection.category.empty()?"PARTS":part_selection.category.c_str()):"GARAGE"):library_page?(s.library_page==2?"COMMUNITY DESIGNS":s.library_page==1?"SHARED WITH ME":s.library_page==3?"STOCK LIVERIES":s.library_page==4?"THIS ROOM":"MY DESIGNS"):s.tab==PaintTab::Base?(s.mode==PaintMode::Color?"COLOR PICKER":"BODY COLOR"):s.tab==PaintTab::Finish&&!s.wear_open?"PAINT FINISHES":kPaintTabLabels[static_cast<int>(s.tab)]);
            if(!direct_garage&&!library_page&&s.tab!=PaintTab::Base)ImGui::Separator();
            if(part_inspection){
                at(24,48);heading(part_fit.inspection_only?"INSTALLED VEHICLE / STOCK SPECIFICATION":"CURRENT / CANDIDATE TUNING",20.f);
                if(part_fit.inspection_only) {
                    at(24,84);ImGui::TextUnformatted(part_fit.name.c_str());
                    for(size_t i=0;i<part_fit.effects.size();++i){
                        at(24+(i%3)*486,118+(i/3)*46);
                        ImGui::TextUnformatted(part_fit.effects[i].c_str());
                    }
                }else{
                    at(24,84);ImGui::TextUnformatted(part_fit.name.c_str());
                    for(size_t i=0;i<part_fit.effects.size();++i){
                        at(24+(i%3)*486,118+(i/3)*34);
                        ImGui::TextUnformatted(part_fit.effects[i].c_str());
                    }
                    if(part_fit.effects.empty()){at(24,120);ImGui::TextDisabled("Inspect availability at right.");}
                }
                at(1450,48);heading("PAINT LAYOUT",20.f);
                at(1450,84);ImGui::BeginChild("##partLayout",{400*px,132*px},false);
                ImGui::TextColored(green,"Original layout retained");
                ImGui::TextWrapped("All authored layers stay on this vehicle. Its original component meshes and UVs are unchanged by the retail tuning upgrades.");
                ImGui::EndChild();
            }
            else if(modal){ImGui::TextDisabled("Complete the current dialog to continue editing.");}
            else if(direct_garage) {
                if(parts) {
                    paint_shop_reference_cards::draw_parts_cards(px,at,button,
                        [&](const char* label){widgets.back().label=label;},garage_parts,part_selection,inspect_part,s.last_input_pad||s.keyboard_nav?s.focus:std::string{});
                } else {
                    const float dock_width=ImGui::GetWindowSize().x;
                    const float right_shift=dock_width-1878*px;
                    auto garage_at=[&](float x,float y){ImGui::SetCursorPos({x*px+(x>1670?right_shift:0),y*px});};
                    garage_at(20,54);if(button("garage_open_paint","Paint Shop",{542*px,90*px},true,true)){native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,PaintTab::Base);}
                    garage_at(570,58);if(button("garage_open_parts","Parts",{532*px,82*px})){native_garage::set_page(native_garage::Page::Parts);ps_mode(PaintMode::Browse);}
                    garage_at(1116,58);if(button("garage_open_designs","Design Library",{532*px,82*px})){native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,PaintTab::Library);}
                    garage_at(24,158);ImGui::TextDisabled("Select an area to customize your vehicle.");
                    const auto origin=ImGui::GetWindowPos();
                    ImGui::GetWindowDrawList()->AddLine({origin.x+1672*px+right_shift,origin.y+18*px},{origin.x+1672*px+right_shift,origin.y+266*px},IM_COL32(65,73,83,255),1*px);
                    const auto cars=native_garage::vehicles();
                    garage_at(1694,12);heading("SELECTED CAR",20.f);
                    if(!s.vehicle_picker){
                        for(const auto &car:cars)if(car.selected){
                            garage_at(1694,58);
                            const auto a=ImGui::GetCursorScreenPos();
                            if(button("garage_vehicle_"+std::to_string(car.slot),"##car",{162*px,176*px},true,true)){s.vehicle_picker=true;}
                            widgets.back().label=car.car_stem;
                            auto *draw=ImGui::GetWindowDrawList();
                            if(g_ps_stage_texture)draw->AddImage(static_cast<ImTextureID>(g_ps_stage_texture),{a.x+8*px,a.y+8*px},{a.x+154*px,a.y+106*px},{.17f,.22f},{.76f,.68f});
                            draw->AddText({a.x+8*px,a.y+114*px},IM_COL32_WHITE,car.car_stem.c_str());
                            draw->AddText({a.x+8*px,a.y+145*px},IM_COL32(183,189,196,255),"Current");
                        }
                    }else{
                        garage_at(24,192);
                        for(const auto &car:cars){
                            if(button("garage_vehicle_"+std::to_string(car.slot),car.car_stem.c_str(),{170*px,52*px},true,car.selected)){
                                if(!car.selected){std::string error;const bool ok=native_garage::select_owned_car(car.slot,error);ps_result(ok,"Vehicle selected",error);}
                                s.vehicle_picker=false;
                            }ImGui::SameLine();
                        }
                    }
                }
            } else if(s.mode==PaintMode::Color) {
                ImVec4 c=ps_rgba(s.candidate);float rgb[3]={c.x,c.y,c.z};
                float hue,saturation,value;ImGui::ColorConvertRGBtoHSV(c.x,c.y,c.z,hue,saturation,value);
                at(20,64);const ImVec2 wheel_pos=ImGui::GetCursorScreenPos();
                const float radius=105*px;const ImVec2 center{wheel_pos.x+radius,wheel_pos.y+radius};
                ImGui::InvisibleButton("##paint_disc",{2*radius,2*radius});
                register_item("ps_color_wheel","Hue / saturation","control",true,false,false);
                if(ImGui::IsItemActive()&&!s.last_input_pad&&!s.keyboard_nav){
                    const float x=g_mx-center.x,y=g_my-center.y;
                    hue=std::atan2(-y,x)/(2*3.141592654f);if(hue<0)hue+=1.f;
                    saturation=std::clamp(std::hypot(x,y)/radius,0.f,1.f);
                    ImGui::ColorConvertHSVtoRGB(hue,saturation,value,rgb[0],rgb[1],rgb[2]);s.candidate=ps_color(rgb[0],rgb[1],rgb[2]);ps_sync_hex();
                }
                auto *draw=ImGui::GetWindowDrawList();const auto uv=ImGui::GetFontTexUvWhitePixel();
                constexpr int sectors=96,rings=6;
                auto wheel_vertex=[&](int ring,int sector){
                    const float sat=float(ring)/rings,hue_at=float(sector)/sectors,angle=hue_at*2*3.141592654f;
                    float r,g,b;ImGui::ColorConvertHSVtoRGB(hue_at,sat,1.f,r,g,b);
                    draw->PrimVtx({center.x+radius*sat*std::cos(angle),center.y-radius*sat*std::sin(angle)},uv,ImGui::ColorConvertFloat4ToU32({r,g,b,1}));
                };
                for(int ring=0;ring<rings;++ring)for(int sector=0;sector<sectors;++sector){
                    draw->PrimReserve(6,6);
                    wheel_vertex(ring,sector);wheel_vertex(ring+1,sector);wheel_vertex(ring+1,sector+1);
                    wheel_vertex(ring,sector);wheel_vertex(ring+1,sector+1);wheel_vertex(ring,sector+1);
                }
                draw->AddCircle(center,radius,IM_COL32(210,214,217,255),96,2*px);
                const ImVec2 marker{center.x+radius*saturation*std::cos(hue*2*3.141592654f),center.y-radius*saturation*std::sin(hue*2*3.141592654f)};
                draw->AddCircle(marker,11*px,IM_COL32(24,28,32,255),32,4*px);draw->AddCircle(marker,10*px,IM_COL32_WHITE,32,2*px);
                at(236,62);if(button("ps_color_hsv","HSV",{70*px,44*px},true,!s.rgb_edit))s.rgb_edit=false;
                at(314,62);if(button("ps_color_rgb","RGB",{70*px,44*px},true,s.rgb_edit))s.rgb_edit=true;
                at(392,62);if(button("ps_hex_input","HEX",{70*px,44*px}))ps_mode(PaintMode::Hex,"ps_hex_done");
                using paint_shop_reference_color::track;
                using paint_shop_reference_color::Channel;
                const paint_shop_reference_color::Color color{hue,saturation,value,rgb[0],rgb[1],rgb[2]};
                if(s.rgb_edit){
                    float red=rgb[0]*255,green_value=rgb[1]*255,blue=rgb[2]*255;
                    bool changed=track(px,141,"ps_red","Red",red,255,"%.0f",Channel::Red,color,slider);
                    changed|=track(px,198,"ps_green","Green",green_value,255,"%.0f",Channel::Green,color,slider);
                    changed|=track(px,252,"ps_blue","Blue",blue,255,"%.0f",Channel::Blue,color,slider);
                    if(changed){s.candidate=ps_color(red/255,green_value/255,blue/255);ps_sync_hex();}
                }else{
                    float hv=hue*360,sv=saturation*100,vv=value*100;
                    bool changed=track(px,141,"ps_hue","Hue",hv,360,"%.0f°",Channel::Hue,color,slider);
                    changed|=track(px,198,"ps_sat","Saturation",sv,100,"%.0f%%",Channel::Saturation,color,slider);
                    changed|=track(px,252,"ps_val","Value",vv,100,"%.0f%%",Channel::Value,color,slider);
                    if(changed){ImGui::ColorConvertHSVtoRGB(hv/360,sv/100,vv/100,rgb[0],rgb[1],rgb[2]);s.candidate=ps_color(rgb[0],rgb[1],rgb[2]);ps_sync_hex();}
                }
                const auto origin=ImGui::GetWindowPos();const float shift=ImGui::GetWindowSize().x-1878*px;
                auto right_at=[&](float x,float y){ImGui::SetCursorPos({x*px+shift,y*px});};
                draw->AddLine({origin.x+1490*px+shift,origin.y+18*px},{origin.x+1490*px+shift,origin.y+266*px},IM_COL32(65,73,83,255),1*px);
                right_at(1512,12);heading("PALETTE & ACTIONS",20.f);
                auto chip=[&](float x,const char *name,const char *id,uint32_t rgba){
                    right_at(x,60);ImGui::TextDisabled("%s",name);right_at(x,82);ImGui::ColorButton(id,ps_rgba(rgba),ImGuiColorEditFlags_NoTooltip,{166*px,50*px});
                    right_at(x,144);ImGui::Text("#%02X%02X%02X",paint_studio::rgba_r(rgba),paint_studio::rgba_g(rgba),paint_studio::rgba_b(rgba));
                };
                chip(1512,"Current","##current",studio.color_rgba());chip(1690,"Preview","##candidate",s.candidate);
                const bool favorite=std::find(s.favorite_colors.begin(),s.favorite_colors.end(),s.candidate)!=s.favorite_colors.end();
                right_at(1512,174);if(button("ps_custom_favorite",favorite?"Remove favorite":"Add favorite",{166*px,42*px},true,favorite)){
                    if(favorite)s.favorite_colors.erase(std::remove(s.favorite_colors.begin(),s.favorite_colors.end(),s.candidate),s.favorite_colors.end());
                    else if(s.favorite_colors.size()<36)s.favorite_colors.push_back(s.candidate);
                    else ps_show_toast("Palette favorites are full");
                    ps_save_palette_preferences(studio);
                }
                right_at(1690,174);if(button("ps_custom_eyedropper",s.color_sampling?"Cancel picker":"Eyedropper",{166*px,42*px},true,s.color_sampling)){if(s.color_sampling)s.color_sampling=false;else ps_begin_color_sampling(studio);}
                right_at(1512,226);if(button("ps_custom_apply","Apply",{126*px,44*px},!s.color_sampling)){ps_apply_color(studio,s.candidate);ps_mode(PaintMode::Browse);}
                right_at(1650,226);if(button("ps_custom_cancel","Cancel",{138*px,44*px}))ps_cancel(studio);
                if(s.mode==PaintMode::Color&&!s.color_sampling)ps_preview_color(studio,s.candidate);
            } else if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit) {
                at(24,60);ImGui::Text("%s · %s",s.mode==PaintMode::Placement?"Place artwork":"Transform selected layer",s.position_valid||s.mode==PaintMode::LayerEdit?"Valid target":"Choose a paintable surface");
                const float sw=350*px;
                const float shift=ImGui::GetWindowSize().x-1878*px;
                auto transform_at=[&](float x,float y){ImGui::SetCursorPos({x*px+shift,y*px});};
                const auto origin=ImGui::GetWindowPos();
                ImGui::GetWindowDrawList()->AddLine({origin.x+1670*px+shift,origin.y+18*px},{origin.x+1670*px+shift,origin.y+266*px},IM_COL32(65,73,83,255),1*px);
                transform_at(1692,12);heading("PROPERTY EDIT",20.f);
                at(24,82);ImGui::SetNextItemWidth(sw);slider("ps_vinyl_u","Position U",s.u,0,1,"%.3f");
                at(540,82);ImGui::SetNextItemWidth(sw);slider("ps_vinyl_v","Position V",s.v,0,1,"%.3f");
                at(1060,82);ImGui::SetNextItemWidth(sw);slider("ps_vinyl_rot","Rotation",s.rotation,-180,180,"%.0f deg");
                const float old_width=s.width,old_height=s.height;
                at(24,126);ImGui::SetNextItemWidth(sw);const bool width_changed=slider("ps_vinyl_w","Width",s.width,.01f,1,"%.3f");
                at(435,126);ImGui::SetNextItemWidth(sw);const bool height_changed=slider("ps_vinyl_h","Height",s.height,.01f,1,"%.3f");
                if(s.aspect_locked){if(width_changed)s.height=std::clamp(old_height*s.width/old_width,.01f,1.f);else if(height_changed)s.width=std::clamp(old_width*s.height/old_height,.01f,1.f);}
                at(850,126);if(button("ps_vinyl_aspect",s.aspect_locked?"Aspect: locked":"Aspect: free",{200*px,40*px}))s.aspect_locked=!s.aspect_locked;
                at(1060,126);ImGui::SetNextItemWidth(sw);slider("ps_vinyl_skew","Skew",s.vinyl_skew,-1,1,"%.2f");
                const bool projected=s.projector_mode;
                if(s.mode==PaintMode::Placement){
                    at(24,174);if(button("ps_vinyl_projection",projected?"Projection: surface":"Projection: UV",{220*px,40*px})){if(s.preview_layer){studio.cancel_edit();s.preview_layer=0;}s.projector_mode=!s.projector_mode;s.last_transform_u=-1;}
                    ImGui::SameLine();
                }
                if(s.mode==PaintMode::Placement){
                    constexpr const char* mirrors[]={"Mirror: off","Mirror: readable pair","Mirror: exact reflection","Mirror: independent copy"};
                    at(252,174);if(button("ps_vinyl_mirror",mirrors[s.mirror_mode],{350*px,40*px})){if(s.preview_layer){studio.cancel_edit();s.preview_layer=0;}s.mirror_mode=(s.mirror_mode+1)%4;s.mirror=s.mirror_mode!=0;s.last_transform_u=-1;}
                } else if(s.mirror){
                    at(24,174);if(button("ps_vinyl_mirror_mode",s.mirror_mode==1?"Mirror: readable pair":"Mirror: exact reflection",{260*px,40*px})){
                        s.mirror_mode=s.mirror_mode==1?2:1;studio.set_mirror_readable(s.selected_layer,s.mirror_mode==1);s.last_transform_u=-1;
                    }
                    at(292,174);if(button("ps_vinyl_unlink","Unlink pair",{180*px,40*px})){if(studio.unlink_mirror(s.selected_layer))s.mirror=false;}
                }
                at(612,174);if(button("ps_vinyl_flip",s.transform_flip?"Flip: On":"Flip: Off",{160*px,40*px})){s.transform_flip=!s.transform_flip;s.last_transform_u=-1;}
                if(s.projector_mode){
                    at(24,220);ImGui::SetNextItemWidth(600*px);slider("ps_vinyl_depth","Surface depth",s.projector_depth,.005f,1,"%.3f");ImGui::SameLine();
                    at(846,220);ImGui::SetNextItemWidth(600*px);slider("ps_vinyl_angle","Normal angle",s.projector_angle,1,89,"%.0f deg");
                }
                const uint32_t triangle=s.projector_mode?s.projector_triangle:UINT32_MAX;
                const auto changed_transform=[&]{return s.u!=s.last_transform_u||s.v!=s.last_transform_v||s.width!=s.last_transform_w||s.height!=s.last_transform_h||s.rotation!=s.last_transform_rot||s.vinyl_skew!=s.last_vinyl_skew||triangle!=s.last_projector_triangle||s.projector_depth!=s.last_projector_depth||s.projector_angle!=s.last_projector_angle;};
                const auto update_transform=[&](uint32_t id,bool flip){
                    s.projector_valid=studio.set_projector_transform(id,triangle,s.u,s.v,s.width,s.height,s.rotation,flip,s.vinyl_skew,s.projector_depth,s.projector_angle);
                    s.last_transform_u=s.u;s.last_transform_v=s.v;s.last_transform_w=s.width;s.last_transform_h=s.height;s.last_transform_rot=s.rotation;
                    s.last_vinyl_skew=s.vinyl_skew;s.last_projector_triangle=triangle;s.last_projector_depth=s.projector_depth;s.last_projector_angle=s.projector_angle;
                };
                if(s.mode==PaintMode::Placement){
                    if(s.position_valid && !s.preview_layer && changed_transform()&&studio.begin_edit()){
                        s.preview_layer=s.text_placement?studio.add_text_layer(s.text,s.u,s.v,s.width,s.height,s.rotation,s.text_fill,s.mirror,s.text_style):studio.add_stripe_or_decal(kPaintShapes[s.selected_shape].shape,s.u,s.v,s.width,s.height,s.rotation,s.art_color,s.mirror);
                        if (!s.preview_layer)studio.cancel_edit();
                        else if(s.mirror)studio.set_mirror_readable(s.preview_layer,s.mirror_mode==1||(s.mirror_mode==3&&s.text_placement));
                        s.last_transform_u=-1;
                    }
                    if(s.preview_layer&&changed_transform()){
                        update_transform(s.preview_layer,s.transform_flip);
                        if(!s.projector_valid){studio.cancel_edit();s.preview_layer=0;}
                    }
                    transform_at(1692,110);if(button("ps_stamp_vinyl","Place artwork",{164*px,48*px},s.position_valid&&s.preview_layer!=0&&s.projector_valid&&(s.anchor_locked||s.last_input_pad))){
                        if(s.mirror_mode==3)studio.unlink_mirror(s.preview_layer);
                        if(studio.commit_edit()){s.selected_layer=s.preview_layer;s.preview_layer=0;ps_mode(PaintMode::Browse);ps_show_toast("Artwork added");}
                    }
                } else {
                    if(changed_transform())update_transform(s.selected_layer,s.transform_flip);
                    transform_at(1692,110);if(button("ps_transform_apply","Commit",{164*px,48*px},s.projector_valid)){studio.commit_edit();ps_mode(PaintMode::Browse);}
                }
                transform_at(1692,168);if(button("ps_transform_cancel","Cancel",{164*px,48*px}))ps_cancel(studio);
            } else if(s.tab==PaintTab::Base) {
                at(24,64);ImGui::TextDisabled("36 stock and derby colors");
                at(1170,62);
                if(button("ps_palette_main","Palette",{92*px,44*px},true,s.palette_page==0))s.palette_page=0;
                at(1270,62);if(button("ps_palette_recent","Recent",{92*px,44*px},true,s.palette_page==1))s.palette_page=1;
                at(1368,62);if(button("ps_palette_favorites","Favorites",{114*px,44*px},true,s.palette_page==2))s.palette_page=2;
                bool preview=false;uint32_t preview_rgba=studio.color_rgba();
                const auto palette_colors=s.palette_page==1?s.recent_colors:s.favorite_colors;
                const int palette_count=s.palette_page==0?36:static_cast<int>(palette_colors.size());
                for(int j=0;j<palette_count;++j){
                    const int i=j;
                    const uint32_t rgba=s.palette_page==0?kPaintColors[i]:palette_colors[i];
                    char color_name[12];std::snprintf(color_name,sizeof(color_name),"#%02X%02X%02X",paint_studio::rgba_r(rgba),paint_studio::rgba_g(rgba),paint_studio::rgba_b(rgba));
                    const char *label=s.palette_page==0?kPaintColorNames[i]:color_name;
                    const std::string id=(s.palette_page==0?"ps_swatch_":s.palette_page==1?"ps_recent_swatch_":"ps_favorite_swatch_")+std::to_string(i);
                    at(24+(j%12)*122,120+(j/12)*48);
                    ImGui::PushID(id.c_str());
                    const bool clicked=ImGui::ColorButton("##swatch",ps_rgba(rgba),ImGuiColorEditFlags_NoTooltip,{114*px,42*px});
                    const bool hover=(!s.last_input_pad&&!s.keyboard_nav&&ImGui::IsItemHovered())||((s.last_input_pad||s.keyboard_nav)&&s.focus==id&&!s.suppress_preview);
                    if(register_item(id,label,"swatch",true,studio.color_rgba()==rgba,clicked)){ps_apply_color(studio,rgba);s.suppress_preview=true;}
                    else if(hover&&!consumed){ps_preview_color(studio,rgba);preview=true;preview_rgba=rgba;}
                    const auto a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
                    auto *draw=ImGui::GetWindowDrawList();
                    draw->AddRect({a.x+1*px,a.y+1*px},{b.x-1*px,b.y-1*px},IM_COL32(230,236,241,90),4*px);
                    draw->AddRectFilled({a.x+3*px,a.y+3*px},{b.x-3*px,a.y+5*px},IM_COL32(255,255,255,65),2*px);
                    if(studio.color_rgba()==rgba){
                        draw->AddRect(a,b,IM_COL32(255,177,71,255),4*px,0,2*px);
                        const ImVec2 c{b.x-13*px,a.y+13*px};
                        draw->AddCircleFilled(c,9*px,IM_COL32(16,21,26,210));draw->AddLine({c.x-4*px,c.y},{c.x-1*px,c.y+4*px},IM_COL32_WHITE,2*px);draw->AddLine({c.x-1*px,c.y+4*px},{c.x+5*px,c.y-4*px},IM_COL32_WHITE,2*px);
                    }
                    if(!s.last_input_pad&&ImGui::IsItemHovered())ImGui::SetTooltip("%s",label);
                    ImGui::PopID();
                }
                if(!palette_count){at(24,120);ImGui::TextDisabled(s.palette_page==1?"Choose a paint color to add it here.":"Add favorite colors in Custom Color.");}
                if(!preview)ps_cancel_preview(studio);
                const auto origin=ImGui::GetWindowPos();const float right_shift=ImGui::GetWindowSize().x-1878*px;
                auto paint_at=[&](float x,float y){ImGui::SetCursorPos({x*px+right_shift,y*px});};
                ImGui::GetWindowDrawList()->AddLine({origin.x+1504*px+right_shift,origin.y+18*px},{origin.x+1504*px+right_shift,origin.y+266*px},IM_COL32(65,73,83,255),1*px);
                paint_at(1526,12);heading("CURRENT PAINT",20.f);
                const auto current=studio.color_rgba();
                auto chip=[&](float x,const char *id,const char *name,uint32_t rgba){
                    paint_at(x,60);ImGui::TextDisabled("%s",name);paint_at(x,82);
                    ImGui::ColorButton(id,ps_rgba(rgba),ImGuiColorEditFlags_NoTooltip,{158*px,50*px});
                    paint_at(x,144);ImGui::Text("#%02X%02X%02X",paint_studio::rgba_r(rgba),paint_studio::rgba_g(rgba),paint_studio::rgba_b(rgba));
                };
                chip(1526,"##bodyColor","Current",current);chip(1696,"##previewColor","Preview",preview?preview_rgba:current);
                paint_at(1526,178);if(button("ps_custom_color_toggle","Custom Color",{202*px,44*px}))ps_color_open(studio);
                paint_at(1738,178);if(button("ps_paint_target","Target",{118*px,44*px})){ps_cancel_preview(studio);ps_mode(PaintMode::PartTarget,"ps_target_all");}
                paint_at(1526,236);ImGui::TextDisabled("%s · %s",s.paint_target.empty()?"Body":s.paint_target.c_str(),paint_studio::finish_kind_name(studio.active_finish()));
            } else if(s.tab==PaintTab::Finish) {
                if(s.wear_open) {
                    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,5*px});
                    if(button("ps_wear_back","Return to finishes",{0,32*px},true)) { ps_cancel_preview(studio);s.wear_open=false; }
                    ImGui::SameLine();ImGui::TextColored(accent,"AUTHORED WEAR · Cosmetic layer");
                    const bool previewing=s.wear_preview;
                    if(!previewing){
                        paint_studio::WearSettings existing;
                        if(s.wear_edit_id&&!studio.wear_settings(s.wear_edit_id,existing))s.wear_edit_id=0;
                        if(button("ps_wear_new","New wear layer",{0,32*px})){s.wear_edit_id=0;s.wear_opacity=1.f;}
                        ImGui::SameLine();
                        for(const auto &layer:studio.layers()){
                            paint_studio::WearSettings authored;
                            if(!studio.wear_settings(layer.id,authored))continue;
                            if(button("ps_wear_layer_"+std::to_string(layer.id),layer.name.c_str(),{0,32*px},!layer.locked,s.wear_edit_id==layer.id)) {
                                s.wear_edit_id=layer.id;s.wear=authored;s.wear_opacity=layer.opacity;s.paint_target=authored.part;
                            }ImGui::SameLine();
                        }
                        ImGui::NewLine();
                    }
                    const char *wear_labels[]={"Oxidation / rust","Primer chips","Surface scuffs"};
                    for(int n=0;n<3;++n){if(n)ImGui::SameLine();const auto k=static_cast<paint_studio::WearKind>(n);
                        if(button("ps_wear_preset_"+std::to_string(n),wear_labels[n],{175*px,32*px},!previewing,s.wear.kind==k))s.wear.kind=k;}
                    ImGui::SameLine();
                    if(button("ps_wear_target",s.paint_target.empty()?"All body panels":s.paint_target.c_str(),{0,32*px},!previewing))ps_mode(PaintMode::PartTarget,"ps_target_all");
                    ImGui::BeginDisabled(previewing);
                    ImGui::SetNextItemWidth(135*px);slider("ps_wear_amount","Coverage",s.wear.amount,0.f,1.f,"%.2f",!previewing);ImGui::SameLine();
                    ImGui::SetNextItemWidth(135*px);slider("ps_wear_scale","Pattern scale",s.wear.scale,.5f,8.f,"%.2f",!previewing);ImGui::SameLine();
                    ImGui::SetNextItemWidth(135*px);slider("ps_wear_opacity","Opacity",s.wear_opacity,0.f,1.f,"%.2f",!previewing);ImGui::SameLine();
                    float seed=static_cast<float>(s.wear.seed%65536u);ImGui::SetNextItemWidth(130*px);
                    if(slider("ps_wear_seed","Seed",seed,0.f,65535.f,"%.0f",!previewing))s.wear.seed=static_cast<uint32_t>(std::lround(seed));
                    ImGui::EndDisabled();
                    if(previewing){
                        if(button("ps_wear_apply","Apply wear",{185*px,36*px})){
                            const bool ok=studio.commit_edit();s.wear_preview=false;
                            if(ok){s.wear_edit_id=s.wear_candidate_id;s.selected_layer=s.wear_candidate_id;}
                            s.wear_candidate_id=0;ps_result(ok,"Wear layer applied","Unable to apply wear");
                        }ImGui::SameLine();
                        if(button("ps_wear_cancel","Cancel preview",{165*px,36*px}))ps_cancel_preview(studio);
                    }else if(button("ps_wear_preview","Preview wear",{185*px,36*px},s.scalar_id.empty())){
                        s.wear.part=s.paint_target;
                        if(studio.begin_edit()){
                            uint32_t id=s.wear_edit_id;
                            if(id){if(!studio.update_wear_layer(id,s.wear))id=0;}
                            else id=studio.add_wear_layer(s.wear);
                            if(id&&studio.set_layer_opacity(id,s.wear_opacity)){
                                s.wear_candidate_id=id;s.wear_preview=true;s.focus="ps_wear_apply";
                            }else{studio.cancel_edit();ps_show_toast("Wear unavailable: target has shared UVs or layer is locked.");}
                        }
                    }
                    ImGui::SameLine();ImGui::TextDisabled("Separate from crash damage · select texture scale and preview");
                    ImGui::PopStyleVar();
                } else {
                bool preview=false;
                paint_shop_reference_cards::draw_finish_cards(px,at,button,
                    [&](const char* label){widgets.back().label=label;},studio.color_rgba(),studio.active_finish(),
                    [&](FinishKind finish){studio.set_applied_comparison(false);studio.fill_whole_car(studio.color_rgba(),finish);s.suppress_preview=true;},
                    [&](const char* id,FinishKind finish,bool hovered){
                        if(!studio.applied_comparison()&&((!s.last_input_pad&&!s.keyboard_nav&&hovered)||((s.last_input_pad||s.keyboard_nav)&&s.focus==id&&!s.suppress_preview))&&!consumed){
                            studio.set_preview_override(true,studio.color_rgba(),finish);preview=true;
                        }
                    });
                if(!preview)ps_cancel_preview(studio);
                paint_shop_reference_cards::draw_lighting(px,at,heading,button,studio);
                if(finish_properties_open){
                    auto material=studio.base_material();
                    auto material_slider=[&](float x,const char *id,const char *label,float &value){
                        at(x,188);ImGui::SetNextItemWidth(180*px);const bool changed=slider(id,label,value,0,1,"%.2f");
                        if(s.scalar_id.empty()&&ImGui::IsItemActivated())studio.begin_edit();if(changed){studio.set_applied_comparison(false);studio.set_base_material(material);}if(s.scalar_id.empty()&&ImGui::IsItemDeactivated()&&studio.edit_active())studio.commit_edit();
                    };
                    material_slider(24,"ps_roughness","Roughness",material.roughness);
                    material_slider(370,"ps_metallic","Metallic",material.metallic);
                    material_slider(690,"ps_clearcoat","Clearcoat",material.clearcoat);
                }else{at(24,194);ImGui::TextDisabled("Finish is independent of body color.");}
                at(1090,188);if(button("ps_wear_open","Authored wear",{248*px,38*px})){studio.set_applied_comparison(false);ps_cancel_preview(studio);s.wear_open=true;}
                at(1390,188);if(button("ps_finish_properties",finish_properties_open?"Hide properties":"Finish properties",{208*px,38*px})){
                    finish_properties_open=!finish_properties_open;
                    if(finish_properties_open)s.focus="ps_roughness";
                }
                }
            } else if(s.tab==PaintTab::Presets) {
                static constexpr const char *presets[]={"racing_stripes","two_tone","side_stripes","m3_gtr","reset_stock"};
                static constexpr const char *labels[]={"Racing stripes","Two-tone","Side stripes","Blue racing","Restore stock"};
                static constexpr const char *ids[]={"ps_preset_racing_stripes","ps_preset_two_tone","ps_preset_side_stripes","ps_preset_m3_gtr","ps_preset_reset_stock"};
                const float bw=(ImGui::GetContentRegionAvail().x-4*7*scale)/5;
                for(int i=0;i<5;++i){if(i)ImGui::SameLine();if(button(ids[i],labels[i],{bw,46*scale})){s.pending_preset=presets[i];s.pending_stock=0;s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");}}
                ImGui::TextUnformatted("Stock liveries");
                for(const auto &stock:studio.stock_paints()){
                    const std::string id="ps_stock_"+std::to_string(stock.vehicle_id);
                    const std::string label=stock.label.empty()?stock.tex_name:stock.label;
                    if(button(id,label.c_str(),{120*scale,38*scale})){s.pending_stock=stock.vehicle_id;s.pending_preset.clear();s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");}
                    if(ImGui::GetContentRegionAvail().x>135*scale)ImGui::SameLine();
                }
            } else if(s.tab==PaintTab::Vinyl) {
                const float bw=(ImGui::GetContentRegionAvail().x-7*8*px)/8;
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,5*px});
                for(int i=0;i<8;++i){if(i)ImGui::SameLine();if(button(kPaintShapes[i].id,kPaintShapes[i].label,{bw,64*px})){s.selected_shape=i;s.width=kPaintShapes[i].w;s.height=kPaintShapes[i].h;s.rotation=0;s.text_placement=false;s.position_valid=false;s.anchor_locked=false;s.preview_layer=0;s.projector_mode=true;s.projector_triangle=UINT32_MAX;s.projector_depth=.25f;s.projector_angle=60.f;s.vinyl_skew=0;s.mirror=false;s.mirror_mode=0;s.transform_flip=false;s.last_transform_u=-1;ps_mode(PaintMode::Placement,"ps_stamp_vinyl");}}
                ImGui::TextUnformatted("Choose a graphic, position it on a paintable surface and confirm.");ImGui::SameLine();if(button("ps_tab_tools","Brush / UV Tools",{0,32*px}))ps_switch_tab(studio,PaintTab::Tools);
                for(int i=0;i<12;++i){if(i)ImGui::SameLine();ImGui::PushID(i);const bool clicked=ImGui::ColorButton("##artColor",ps_rgba(kPaintColors[i]),0,{34*px,26*px});if(register_item("ps_vinyl_swatch_"+std::to_string(i),kPaintColorNames[i],"swatch",true,s.art_color==kPaintColors[i],clicked))s.art_color=kPaintColors[i];ImGui::PopID();}
                ImGui::TextUnformatted("My reusable groups");ImGui::SameLine();
                const bool refresh_groups=button("ps_groups_refresh","Refresh groups",{0,30*px});
                if(!s.reusable_groups_loaded||refresh_groups){s.reusable_groups=studio.reusable_groups();s.reusable_groups_loaded=true;}
                if(s.reusable_groups.empty()){ImGui::SameLine();ImGui::TextDisabled("Save selected artwork in Layer Manager. Compatible groups appear here.");}
                else{
                    for(const auto &group:s.reusable_groups){
                        const std::string label=group.name+" ("+std::to_string(group.layer_count)+")";
                        if(button("ps_group_insert_"+group.id,label.c_str(),{200*px,32*px},!studio.source_read_only())){
                            const bool ok=studio.insert_reusable_group(group.id);ps_result(ok,"Editable group added","Group unavailable or incompatible with this design");
                            if(ok&&!studio.layers().empty())s.selected_layer=studio.layers().back().id;
                        }
                        if(ImGui::GetContentRegionAvail().x>215*px)ImGui::SameLine();
                    }
                }
                ImGui::PopStyleVar();
            } else if(s.tab==PaintTab::Text) {
                const auto layers=studio.layers();
                auto selected=std::find_if(layers.begin(),layers.end(),[&](const auto &layer){return layer.id==s.selected_layer&&layer.kind=="text";});
                const bool editing=selected!=layers.end();
                const bool enabled=!studio.source_read_only()&&(!editing||!selected->locked);
                auto style=editing?selected->text_style:s.text_style;
                auto fill=editing?selected->color_rgba:s.text_fill;
                ImGui::Text("%s",editing?selected->name.c_str():"New lettering style");
                ImGui::SameLine();if(button("ps_text_number","Race number",{},!studio.source_read_only())){s.text_style=style;s.text_fill=fill;std::snprintf(s.text,sizeof(s.text),"65");s.text_target=0;ps_mode(PaintMode::Text,"ps_text_done");}
                ImGui::SameLine();if(button("ps_text_add","Text / team name",{},!studio.source_read_only())){s.text_style=style;s.text_fill=fill;s.text[0]=0;s.text_target=0;ps_mode(PaintMode::Text,"ps_text_done");}
                if(editing){ImGui::SameLine();if(button("ps_text_edit_value","Edit wording",{},enabled)){std::snprintf(s.text,sizeof(s.text),"%s",selected->text.c_str());s.text_target=8;ps_mode(PaintMode::Text,"ps_text_done");}}
                bool changed=false;
                constexpr const char *faces[]={"Block","Condensed","Stencil"};
                for(int i=0;i<3;++i){if(i)ImGui::SameLine();if(button("ps_text_face_"+std::to_string(i),faces[i],{},enabled,style.face==static_cast<paint_studio::TextFace>(i))){style.face=static_cast<paint_studio::TextFace>(i);changed=true;}}
                ImGui::SameLine();ImGui::TextUnformatted("Alignment");
                constexpr const char *align[]={"Left","Center","Right"};
                for(int i=0;i<3;++i){ImGui::SameLine();if(button("ps_text_align_"+std::to_string(i),align[i],{},enabled,style.align==static_cast<paint_studio::TextAlign>(i))){style.align=static_cast<paint_studio::TextAlign>(i);changed=true;}}
                // Stepped controls keep each controller or mouse click a single undoable adjustment.
                auto adjust=[&](const char *id,const char *label,float &value,float step,float min,float max){
                    const auto prefix=std::string(id);ImGui::Text("%s %.2f",label,value);ImGui::SameLine();
                    if(button(prefix+"_down","-",{},enabled&&value>min)){value=std::max(min,value-step);changed=true;}
                    ImGui::SameLine();if(button(prefix+"_up","+",{},enabled&&value<max)){value=std::min(max,value+step);changed=true;}
                };
                adjust("ps_text_tracking","Tracking",style.tracking,.25f,.25f,3.f);ImGui::SameLine();
                adjust("ps_text_fit","Width",style.width,.125f,.25f,1.f);ImGui::SameLine();
                adjust("ps_text_outline","Outline",style.outline,.01f,0.f,.10f);
                constexpr uint32_t colors[]={0xFFFFFFFFu,0x000000FFu,0xD62528FFu,0xF9A825FFu,0x114FC9FFu,0x258542FFu};
                constexpr const char *names[]={"White","Black","Red","Gold","Blue","Green"};
                auto color_cycle=[&](const char *id,const char *caption,uint32_t &color,bool transparent){
                    const bool none=transparent&&!paint_studio::rgba_a(color);
                    int idx=0;while(idx<6&&(colors[idx]&0xFFFFFF00u)!=(color&0xFFFFFF00u))++idx;
                    const std::string label=std::string(caption)+": "+(none?"None":idx<6?names[idx]:"Custom");
                    if(button(id,label.c_str(),{},enabled)){
                        const uint32_t alpha=transparent&&!none?color&0xFFu:0xFFu;
                        color=none?colors[0]:idx==5&&transparent?0u:(colors[idx>=5?0:idx+1]&0xFFFFFF00u)|alpha;
                        changed=true;
                    }
                };
                color_cycle("ps_text_fill","Fill",fill,false);ImGui::SameLine();
                color_cycle("ps_text_outline_color","Outline",style.outline_rgba,false);ImGui::SameLine();
                color_cycle("ps_text_background","Background",style.background_rgba,true);ImGui::SameLine();
                if(button("ps_text_color_current","Use current paint color",{},enabled)){fill=studio.color_rgba();changed=true;}
                float background_alpha=paint_studio::rgba_a(style.background_rgba)/255.f;
                const auto old_alpha=background_alpha;
                adjust("ps_text_background_alpha","Background opacity",background_alpha,.25f,0.f,1.f);
                if(background_alpha!=old_alpha)style.background_rgba=(style.background_rgba&0xFFFFFF00u)|static_cast<uint32_t>(std::lround(background_alpha*255.f));
                if(changed){if(!editing||studio.set_layer_text_style(selected->id,style,fill)){s.text_style=style;s.text_fill=fill;}}
                ImGui::TextDisabled("Lettering supports A-Z, 0-9, # and spaces (64 characters). Select existing text in Layer Manager to restyle.");
            } else if(s.tab==PaintTab::Layers) {
                if(s.group_preview){
                    ImGui::TextColored(accent,"GROUP ORDER PREVIEW · Confirm to commit");
                    if(button("ps_group_preview_up","Group up"))studio.move_group(s.selected_layer,1);ImGui::SameLine();
                    if(button("ps_group_preview_down","Group down"))studio.move_group(s.selected_layer,-1);ImGui::SameLine();
                    if(button("ps_group_preview_apply","Apply order")){studio.commit_edit();s.group_preview=false;}ImGui::SameLine();
                    if(button("ps_group_preview_cancel","Cancel order")){studio.cancel_edit();s.group_preview=false;}
                    for(auto it=studio.layers().rbegin();it!=studio.layers().rend();++it){
                        if(it->group_id)ImGui::TextColored(accent,"%s / %s",it->group_name.c_str(),it->name.c_str());
                        else ImGui::TextUnformatted(it->name.c_str());
                    }
                }else{
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,4*px});
                if(button("ps_group_layers","Group selection",{0,32*px},s.selected_layers.size()>1)){std::snprintf(s.text,sizeof(s.text),"Group");s.text_target=2;ps_mode(PaintMode::LayerName,"ps_text_done");}
                ImGui::SameLine();
                if(button("ps_group_save","Save reusable artwork",{0,32*px},!studio.source_read_only()&&(!s.selected_layers.empty()||s.selected_layer!=0))){std::snprintf(s.text,sizeof(s.text),"My group");s.text_target=6;ps_mode(PaintMode::LayerName,"ps_text_done");}
                auto layers=studio.layers();
                // Keep selected-layer context actions pinned above the scroll list so they are never clipped by the footer.
                auto sel_it=std::find_if(layers.begin(),layers.end(),[&](const auto &l){return l.id==s.selected_layer;});
                if(sel_it!=layers.end()){
                    const auto &layer=*sel_it;const auto id=std::to_string(layer.id);
                    ImGui::SameLine();ImGui::TextDisabled("|");
                    if(layer.group_id){ImGui::SameLine();if(button("ps_group_reorder_"+id,"Reorder group",{0,32*px},!layer.locked)&&studio.begin_edit())s.group_preview=true;}
                    if(layer.kind=="text"){ImGui::SameLine();if(button("ps_layer_typography_"+id,"Typography",{0,32*px},!layer.locked)){ps_switch_tab(studio,PaintTab::Text);}}
                    ImGui::SameLine();if(button("ps_layer_rename_"+id,"Rename",{0,32*px},!layer.locked)){std::snprintf(s.text,sizeof(s.text),"%s",layer.name.c_str());s.text_target=1;ps_mode(PaintMode::LayerName,"ps_text_done");}
                    ImGui::SameLine();if(button("ps_layer_ungroup_"+id,"Ungroup",{0,32*px},layer.group_id!=0&&!layer.locked))studio.ungroup_layer(layer.id);
                    ImGui::SameLine();if(button("ps_layer_external_"+id,"Edit externally",{0,32*px},!layer.locked&&(layer.kind=="paint"||layer.kind=="import")&&!layer.asset_key.starts_with("wear-v1:"))){
                        const std::string dir=studio.user_data_root()+"/liveries/external";std::error_code ec;std::filesystem::create_directories(host_path(dir),ec);s.external_path=dir+"/working-"+std::to_string(platform_time_us())+".png";
                        if(!ec&&studio.start_external_edit(layer.id,s.external_path)){s.external_watching=true;s.external_changed=false;ps_mode(PaintMode::External,"ps_external_open");}else ps_show_toast("Unable to export this raster layer");}
                    if(layer.kind=="fill"||layer.kind=="decal"||layer.kind=="text"){
                        ImGui::SameLine();
                        const auto finish_label=std::string("Material: ")+paint_studio::finish_kind_name(layer.finish);
                        if(button("ps_layer_material_"+id,finish_label.c_str(),{0,32*px},!layer.locked&&!studio.source_read_only())){
                            const auto next=static_cast<FinishKind>((static_cast<unsigned>(layer.finish)+1)%static_cast<unsigned>(FinishKind::Count));
                            studio.set_layer_material(layer.id,next);
                        }
                    }
                }
                const float scroll_h=std::max(60*px,ImGui::GetContentRegionAvail().y-4*px);
                if(ImGui::BeginChild("##ps_layers_scroll",{0,scroll_h},false)){
                for(auto it=layers.rbegin();it!=layers.rend();++it){const auto &layer=*it;const auto id=std::to_string(layer.id);
                    if(button("ps_layer_select_"+id,layer.name.c_str(),{210*px,32*px},true,s.selected_layer==layer.id))s.selected_layer=layer.id;ImGui::SameLine();
                    if(button("ps_layer_vis_"+id,layer.visible?"Visible":"Hidden",{0,32*px}))studio.toggle_layer(layer.id);ImGui::SameLine();
                    if(button("ps_layer_lock_"+id,layer.locked?"Unlock":"Lock",{0,32*px}))studio.set_layer_locked(layer.id,!layer.locked);ImGui::SameLine();
                    if(button("ps_layer_up_"+id,"Up",{0,32*px},!layer.locked))studio.move_layer(layer.id,1);ImGui::SameLine();
                    if(button("ps_layer_dn_"+id,"Down",{0,32*px},!layer.locked))studio.move_layer(layer.id,-1);ImGui::SameLine();
                    if(button("ps_layer_dup_"+id,"Duplicate",{0,32*px},!layer.locked))s.selected_layer=studio.duplicate_layer(layer.id);ImGui::SameLine();
                    if(button("ps_layer_del_"+id,"Delete",{0,32*px},!layer.locked&&layer.kind!="fill"))studio.delete_layer(layer.id);ImGui::SameLine();
                    if(button("ps_layer_edit_"+id,"Transform",{0,32*px},!layer.locked&&(layer.kind=="decal"||layer.kind=="text"))&&studio.begin_edit()){
                        s.selected_layer=layer.id;s.u=layer.uv_x;s.v=layer.uv_y;s.width=layer.uv_w;s.height=layer.uv_h;s.rotation=layer.rot_deg;s.mirror=layer.mirror_id!=0;s.mirror_mode=s.mirror?(layer.mirror_readable?1:2):0;s.transform_flip=layer.flip_x;s.projector_valid=true;s.last_transform_u=-1;s.projector_triangle=layer.projector_triangle;s.projector_mode=layer.projector_triangle!=UINT32_MAX;s.projector_depth=layer.projector_depth;s.projector_angle=layer.projector_angle;s.vinyl_skew=layer.skew;s.text_placement=layer.kind=="text";ps_mode(PaintMode::LayerEdit,"ps_transform_apply");}
                    ImGui::SameLine();float op=layer.opacity;ImGui::SetNextItemWidth(120*px);ImGui::BeginDisabled(layer.locked);
                    const bool changed=slider("ps_layer_op_"+id,"Opacity",op,0,1,"%.2f",!layer.locked);
                    if(s.scalar_id.empty()&&ImGui::IsItemActivated())studio.begin_edit();
                    if(changed&&!layer.locked)studio.set_layer_opacity(layer.id,op);
                    if(s.scalar_id.empty()&&ImGui::IsItemDeactivated()&&studio.edit_active())studio.commit_edit();
                    ImGui::EndDisabled();
                    ImGui::SameLine();if(button("ps_layer_multi_"+id,std::find(s.selected_layers.begin(),s.selected_layers.end(),layer.id)==s.selected_layers.end()?"Select":"Selected",{0,32*px},!layer.locked)){
                        const auto pos=std::find(s.selected_layers.begin(),s.selected_layers.end(),layer.id);if(pos==s.selected_layers.end())s.selected_layers.push_back(layer.id);else s.selected_layers.erase(pos);}
                }
                }
                ImGui::EndChild();
                ImGui::PopStyleVar();
                }
            } else if(s.tab==PaintTab::Tools) {
                static constexpr const char *labels[]={"Brush","Fill","Eraser","Eyedropper"};
                for(int i=0;i<4;++i){if(i)ImGui::SameLine();if(button("ps_tool_"+std::to_string(i),labels[i],{145*scale,46*scale},!s.fill_preview,s.tool==static_cast<PaintTool>(i)))s.tool=static_cast<PaintTool>(i);}
                if(s.tool==PaintTool::Fill){
                    constexpr const char* targets[]={"Fill body","Fill picked panel","Fill selected layer","Fill selected layer on panel"};
                    if(button("ps_fill_target",targets[s.fill_mode],{},!s.fill_preview))s.fill_mode=(s.fill_mode+1)%4;
                    ImGui::SameLine();ImGui::Text("Panel: %s",s.fill_part.empty()?"Pick a surface":s.fill_part.c_str());
                    ImGui::ColorButton("##fillColor",ps_rgba(s.art_color));ImGui::SameLine();
                    if(s.fill_preview){
                        if(button("ps_fill_apply","Apply fill")){studio.commit_edit();s.fill_preview=false;}ImGui::SameLine();
                        if(button("ps_fill_cancel","Cancel fill")){studio.cancel_edit();s.fill_preview=false;}
                    }else if(button("ps_fill_preview","Preview fill",{},(s.fill_mode==0||s.fill_mode==2||!s.fill_part.empty())&&(s.fill_mode<2||s.selected_layer!=0))&&studio.begin_edit()){
                        bool ok=true;
                        if(s.fill_mode==0)studio.fill_whole_car(s.art_color,studio.active_finish());
                        else if(s.fill_mode==1)ok=studio.fill_part(s.fill_part,s.art_color);
                        else ok=studio.fill_raster_layer(s.selected_layer,s.art_color,s.fill_mode==3?s.fill_part:std::string{});
                        if(ok)s.fill_preview=true;else{studio.cancel_edit();ps_show_toast("No fillable area or the requested paint mask overlaps another panel.");}
                    }
                    ImGui::TextDisabled("Select a panel using the reticle, then preview and confirm the fill.");
                }
                float radius=studio.brush_size_px(),hardness=studio.brush_hardness(),opacity=studio.brush_opacity();
                ImGui::SetNextItemWidth(200*scale);if(slider("ps_brush_radius","Radius",radius,1,256,"%.0f px"))studio.set_brush_size_px(radius);ImGui::SameLine();
                ImGui::SetNextItemWidth(200*scale);if(slider("ps_brush_hardness","Hardness",hardness,0,1,"%.2f"))studio.set_brush_hardness(hardness);ImGui::SameLine();
                ImGui::SetNextItemWidth(200*scale);if(slider("ps_brush_opacity","Opacity",opacity,0,1,"%.2f"))studio.set_brush_opacity(opacity);
                if(button("ps_uv_workspace",s.uv_split?"3D view":"UV / 3D split"))s.uv_split=!s.uv_split;ImGui::SameLine();
                if(s.uv_split&&button("ps_uv_guides",s.uv_guides?"Guides: on":"Guides: off"))s.uv_guides=!s.uv_guides;
                ImGui::TextUnformatted(s.last_input_pad?"Left stick moves reticle · RT draws · Release commits":"LMB drag draws · Release commits · RMB orbits");
            } else if(s.tab==PaintTab::Files) {
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,6*px});
                if(button("ps_file_save","Save & Apply",{185*px,40*px}))ps_save_current(studio);ImGui::SameLine();
                if(button("ps_save_draft","Save Draft",{145*px,40*px}))ps_result(studio.save_draft(),"Draft saved","Draft save failed");ImGui::SameLine();
                if(button("ps_save_as","Save As",{135*px,40*px},!studio.source_read_only())){s.save_apply=false;s.save_exit=false;std::snprintf(s.text,sizeof(s.text),"New Design");ps_mode(PaintMode::SaveAs,"ps_save_as_confirm");}ImGui::SameLine();
                if(button("ps_design_library","Design Library",{175*px,40*px}))ps_switch_tab(studio,PaintTab::Library);ImGui::SameLine();
                if(button("ps_recover","Recover Draft",{165*px,40*px},studio.has_draft())){s.pending_preset="@recover";s.pending_stock=0;s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");}
                if(button("ps_import_png","Import Artwork",{185*px,40*px})){s.folder=studio.user_data_root();ps_mode(PaintMode::FileBrowser);}
                ImGui::SameLine();if(button("ps_export_png","Export PNG",{145*px,40*px})){
                    const std::string dir=studio.user_data_root()+"/liveries/exports";std::error_code ec;std::filesystem::create_directories(host_path(dir),ec);
                    ps_result(!ec&&studio.export_png(dir+"/paint-"+std::to_string(platform_time_us())+".png"),"Exported paint PNG","Export failed");}
                ImGui::SameLine();if(button("ps_export_template","UV Template",{150*px,40*px})){const std::string dir=studio.user_data_root()+"/liveries/exports/template-"+std::to_string(platform_time_us());ps_result(studio.export_uv_template(dir),"Exported UV template and paint","Template export failed");}
                ImGui::SameLine();if(button("ps_share","Share saved design",{185*px,40*px},!studio.is_dirty()&&!studio.design_id().empty()&&!studio.source_read_only()&&!s.layout_hash.empty())){s.share_remix=false;s.shared_package.clear();s.room_offer_picker=false;s.gallery_update_of.clear();s.gallery_update_version=1;s.gallery_visibility=0;s.gallery_title=studio.title();s.gallery_tags.clear();s.gallery_rights=false;if(!gallery.creator().empty())std::snprintf(s.creator,sizeof(s.creator),"%s",gallery.creator().c_str());ps_mode(PaintMode::Share,"ps_share_export");}
                if(s.external_watching){ImGui::SameLine();if(button("ps_external_session","External edit session",{190*px,40*px}))ps_mode(PaintMode::External,"ps_external_accept");}
                ImGui::TextUnformatted("Texture resolution");ImGui::SameLine();
                const uint32_t sizes[]={2048,4096,8192};const char *ids[]={"ps_res_2k","ps_res_4k","ps_res_8k"};const char *labels[]={"2K","4K","8K"};
                for(int i=0;i<3;++i){if(i)ImGui::SameLine();if(button(ids[i],labels[i],{64*px,36*px},!studio.source_read_only(),studio.width()==sizes[i]))studio.set_resolution(sizes[i],sizes[i]/2);}
                if(studio.source_read_only())ImGui::TextDisabled("This shared design is licensed for use only. Open a different design to edit artwork.");
                else if(studio.is_dirty())ImGui::TextDisabled("Save a revision before sharing it.");
                else if(s.layout_hash.empty())ImGui::TextDisabled("A verified vehicle layout is required for sharing.");
                ImGui::PopStyleVar();
            } else if(s.tab==PaintTab::Library) {
                if(s.library_refresh) {
                    s.local_designs=paint_library::list_local(studio.user_data_root(),studio.car_stem());
                    s.cached_designs=paint_library::list_cached(studio.user_data_root());
                    s.library_refresh=false;
                    s.gallery_offset=0;
                }
                const auto room_offers=netplay::session().design_offers();
                if(s.library_page!=2){if(button("ps_library_refresh","Refresh local",{125*scale,0})){s.library_refresh=true;}ImGui::SameLine();}
                if(s.library_page==1){if(button("ps_library_show_hidden",s.show_hidden?"Hide hidden designs":"Show hidden designs",{},true,s.show_hidden)){s.show_hidden=!s.show_hidden;s.gallery_offset=0;}}
                if(s.library_page!=2)ImGui::Separator();
                const auto thumb=[&](const std::string &path) {
                    auto pic=ps_thumbnail(path);
                    if(pic.ok())ImGui::Image(static_cast<ImTextureID>(pic.tex),{100*scale,50*scale});
                    else {const auto pos=ImGui::GetCursorScreenPos();ImGui::Dummy({100*scale,50*scale});
                        ImGui::GetWindowDrawList()->AddRectFilled(pos,{pos.x+100*scale,pos.y+50*scale},IM_COL32(45,51,62,255),3*scale);
                        ImGui::GetWindowDrawList()->AddText({pos.x+10*scale,pos.y+17*scale},IM_COL32(177,188,197,255),"No preview");}
                    ImGui::SameLine();
                };
                const float gallery_card_w=366*px;
                auto gallery_card=[&](const std::string &id,const std::string &title,const std::string &meta,ui_preview::Pic pic,bool enabled=true){
                    ImGui::BeginGroup();
                    const ImVec2 pos=ImGui::GetCursorScreenPos();
                    const float height=234*px;
                    const bool fire=button(id,"##card",{gallery_card_w,height},enabled);
                    // Keep the semantic label meaningful for inspection/navigation despite
                    // the custom text hierarchy rendered within the card.
                    widgets.back().label=title+" · "+meta;
                    auto *draw=ImGui::GetWindowDrawList();
                    const ImVec2 a{pos.x+7*scale,pos.y+7*scale},b{pos.x+gallery_card_w-7*scale,pos.y+162*px};
                    draw->AddRectFilled(a,b,IM_COL32(23,28,34,255),3*scale);
                    if(pic.ok()){
                        const float aw=b.x-a.x,ah=b.y-a.y;
                        const float pw=std::min(aw,ah*pic.aspect),ph=pw/pic.aspect;
                        const ImVec2 mn{a.x+(aw-pw)/2,a.y+(ah-ph)/2};
                        draw->AddImage(static_cast<ImTextureID>(pic.tex),mn,{mn.x+pw,mn.y+ph});
                    }else{
                        const char *label="Preview unavailable";
                        const auto ts=ImGui::CalcTextSize(label);
                        draw->AddText({(a.x+b.x-ts.x)/2,(a.y+b.y-ts.y)/2},IM_COL32(158,168,178,255),label);
                    }
                    draw->AddRect(a,b,IM_COL32(57,64,74,255),3*scale);
                    draw->PushClipRect({a.x,b.y},{pos.x+gallery_card_w-7*scale,pos.y+height-2*scale},true);
                    draw->AddText(font,23.f*px,{a.x,b.y+5*px},IM_COL32(242,244,245,255),title.c_str());
                    draw->AddText({a.x,b.y+35*px},IM_COL32(172,183,193,255),meta.c_str());
                    draw->PopClipRect();
                    ImGui::EndGroup();
                    return fire;
                };
                constexpr size_t per_page=6;
                size_t count=0;
                const auto paged=[&](){return count++>=s.gallery_offset&&count<=s.gallery_offset+per_page;};
                if(s.library_page==0) {
                    ImGui::TextUnformatted("My Designs · compatible vehicle · UV previews");
                    for(const auto &design:s.local_designs) {
                        if(!paged())continue;
                        const auto pic=ps_thumbnail(design.preview_path);
                        const std::string meta=(design.creator.empty()?"Owned":"From "+design.creator)+(design.baked_only?" · Baked only":" · Editable")+(design.design_id==studio.design_id()?" · Current":"");
                        if(gallery_card("ps_design_"+design.design_id,design.title,meta,pic)) {
                            s.pending_design=design.design_id;s.pending_stem=design.car_stem;s.pending_preset.clear();s.pending_stock=0;ps_mode(PaintMode::Replace,"ps_replace_cancel");
                        }
                        if((count-s.gallery_offset)%3!=0)ImGui::SameLine(0,12*px);
                    }
                    ImGui::NewLine();
                    if(!count)ImGui::TextDisabled("Save a design to build your local library.");
                } else if(s.library_page==3){
                    ImGui::TextDisabled("Original paint appearances compatible with this vehicle.");
                    for(const auto &stock:studio.stock_paints()){
                        if(!paged())continue;
                        const std::string label=stock.label.empty()?stock.tex_name:stock.label;
                        if(button("ps_stock_"+std::to_string(stock.vehicle_id),label.c_str(),{350*px,55*px})){
                            s.pending_stock=stock.vehicle_id;s.pending_preset.clear();s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");
                        }
                        if((count-s.gallery_offset)%3!=0)ImGui::SameLine(0,12*px);
                    }ImGui::NewLine();
                } else if(s.library_page==1||s.library_page==4) {
                    ImGui::TextUnformatted("Verified downloads and room offers");
                    if(!room_offers.empty()) {
                        ImGui::TextDisabled("Room offers · confirm download before opening verified artwork");
                        if(!gallery.configured()&&std::any_of(room_offers.begin(),room_offers.end(),[](const auto& o){return !o.package_size;}))ImGui::TextDisabled("Hosted offers require the Gallery service. Room package gifts arrive directly through the room.");
                        if(gallery.state()==paint_gallery::State::Error)ImGui::TextWrapped("%s",gallery.error().c_str());
                        if(gallery.state()==paint_gallery::State::Busy)ImGui::TextDisabled("Contacting gallery service…");
                    }
                    for(const auto &offer:room_offers) {
                        if(!paged())continue;
                        const auto id=netplay::design_offer::key(offer);
                        const auto cached=std::find_if(s.cached_designs.begin(),s.cached_designs.end(),[&](const auto& r){return r.revision==offer.revision;});
                        const auto *verified=gallery.downloaded().revision==offer.revision?&gallery.downloaded():cached!=s.cached_designs.end()?&*cached:nullptr;
                        if(verified) {
                            thumb(verified->preview_path);
                            ImGui::TextWrapped("%s · %s",verified->metadata.title.c_str(),verified->metadata.creator.c_str());
                            const bool compatible=verified->metadata.car_stem==studio.car_stem()&&verified->metadata.vehicle_layout==s.layout_hash;
                            if(!compatible)ImGui::TextDisabled("Select the compatible vehicle to import.");
                            if(button("ps_room_review_"+id,"Review verified design",{},compatible)) {
                                s.chosen_revision=*verified;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                                netplay::session().ignore_design_offer(id);
                            }
                        } else {
                            ImGui::TextWrapped("%s offered: %s",offer.sender_name.c_str(),offer.title.c_str());
                            ImGui::TextDisabled("Unverified revision %.16s",offer.revision.c_str());
                            if(offer.package_size){
                                ImGui::TextDisabled("Direct room gift · %.1f MB",offer.package_size/1048576.f);
                                if(room_transfer.key==id&&room_transfer.active){
                                    ImGui::TextUnformatted("Receiving package…");
                                    ImGui::ProgressBar(float(room_transfer.received)/float(room_transfer.total),{-1,20*scale});
                                }else{
                                    if(room_transfer.key==id&&!room_transfer.error.empty())ImGui::TextWrapped("%s",room_transfer.error.c_str());
                                    if(button("ps_room_download_"+id,"Accept & verify gift",{},!room_transfer.active)){
                                        if(!netplay::session().begin_design_download(id))ps_show_toast("Cannot start the room gift. Check the room and try again.");
                                    }
                                }
                            }else if(button("ps_room_download_"+id,"Download & verify offer",{},gallery.configured()&&gallery.state()!=paint_gallery::State::Busy)){
                                if(!gallery.download(offer.revision))ps_show_toast("Could not start the offered revision download.");
                            }
                        }
                        ImGui::SameLine();if(button("ps_room_ignore_"+id,"Ignore"))netplay::session().ignore_design_offer(id);
                    }

                    if(s.library_page==1){
                        const auto friends=netplay::session().design_friends();
                        ImGui::Separator();ImGui::TextUnformatted("Remembered friends");
                        if(friends.empty())ImGui::TextDisabled("Play together and save a friend to receive offers here.");
                        if(button("ps_friend_inbox_refresh","Refresh friend inbox",{},!friends.empty()&&gallery.configured()&&!gallery.creator().empty()&&gallery.state()!=paint_gallery::State::Busy)){
                            std::vector<std::string> channels;for(const auto& f:friends)channels.push_back(f.channel);
                            if(!gallery.refresh_friend_offers(channels))ps_show_toast("Unable to refresh friend inbox");
                        }
                        for(const auto& offer:gallery.friend_offers()){
                            if(std::none_of(friends.begin(),friends.end(),[&](const auto& f){return f.channel==offer.channel;}))continue;
                            const bool compatible=offer.car_stem==studio.car_stem()&&offer.layout==s.layout_hash;
                            ImGui::TextWrapped("%s sent %s · %.1f MiB",offer.sender.c_str(),offer.title.c_str(),offer.byte_size/1048576.f);
                            ImGui::TextDisabled("%s · %s",offer.permission=="editable_remix"?"Remix permitted":"Baked only",compatible?"Compatible vehicle":"Different vehicle/layout");
                            auto cached=std::find_if(s.cached_designs.begin(),s.cached_designs.end(),[&](const auto& item){return item.revision==offer.revision;});
                            if(cached!=s.cached_designs.end()){
                                if(button("ps_friend_review_"+offer.id,"Review verified friend gift",{},compatible)){
                                    s.chosen_revision=*cached;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                                }
                            }else if(button("ps_friend_accept_"+offer.id,"Accept & verify friend gift",{},gallery.state()!=paint_gallery::State::Busy&&compatible)){
                                if(!gallery.download_friend_offer(offer))ps_show_toast("Unable to start verification");
                            }
                            ImGui::SameLine();if(button("ps_friend_ignore_"+offer.id,"Dismiss",{},gallery.state()!=paint_gallery::State::Busy))gallery.dismiss_friend_offer(offer);
                        }
                        if(!gallery.message().empty())ImGui::TextWrapped("%s",gallery.message().c_str());
                        if(gallery.state()==paint_gallery::State::Error)ImGui::TextWrapped("%s",gallery.error().c_str());
                    }
                    if(s.library_page==1)for(const auto &revision:s.cached_designs) {
                        const bool hidden=s.hidden_revisions.contains(revision.revision);
                        if((hidden&&!s.show_hidden)||!paged())continue;
                        thumb(revision.preview_path);
                        const bool compatible=revision.metadata.car_stem==studio.car_stem()&&revision.metadata.vehicle_layout==s.layout_hash;
                        const std::string label=revision.metadata.title+" · "+revision.metadata.creator+
                            (revision.metadata.permission==paint_library::Permission::EditableRemix?" · Remix allowed":" · Baked only")+
                            (hidden?" · Hidden":"")+(compatible?"":" · Incompatible layout");
                        if(button("ps_cached_"+revision.revision,label.c_str(),{std::min(400*scale,ImGui::GetContentRegionAvail().x),50*scale},compatible)){
                            s.chosen_revision=revision;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                        }
                    }
                    if(!count)ImGui::TextDisabled("No visible downloads. Verify a shared file or download a Community design.");
                } else {
                    const bool busy=gallery.state()==paint_gallery::State::Busy;
                    at(932,0);
                    if(button("ps_library_publish","Publish design",{188*px,44*px},!studio.is_dirty()&&!studio.design_id().empty()&&!studio.source_read_only()&&!s.layout_hash.empty())){
                        s.share_remix=false;s.shared_package.clear();s.room_offer_picker=false;s.gallery_update_of.clear();s.gallery_update_version=1;s.gallery_visibility=0;s.gallery_title=studio.title();s.gallery_tags.clear();s.gallery_rights=false;
                        if(!gallery.creator().empty())std::snprintf(s.creator,sizeof(s.creator),"%s",gallery.creator().c_str());ps_mode(PaintMode::Share,"ps_share_export");
                    }
                    if(gallery.configured()) {
                        at(0,56);
                        if(button("ps_gallery_search",s.gallery_query.empty()?"Search designs":("Search: "+s.gallery_query).c_str(),{366*px,44*px},!busy&&!s.gallery_own)){
                            std::snprintf(s.text,sizeof(s.text),"%s",s.gallery_query.c_str());s.text_target=3;ps_mode(PaintMode::GalleryText,"ps_text_done");
                        }
                        at(378,56);ImGui::BeginChild("##galleryVehicle",{366*px,44*px},0,ImGuiWindowFlags_NoScrollbar);property("Vehicle",studio.car_stem()+" · Compatible");ImGui::EndChild();
                        // The three search fields use the exact authored row rectangles.
                        at(752,56);if(button("ps_gallery_sort",("Sort: "+std::string(gallery_sort_labels[s.gallery_sort])).c_str(),{368*px,44*px},!busy&&!s.gallery_own)){
                            s.gallery_sort=(s.gallery_sort+1)%4;s.gallery_offset=0;public_search();
                        }
                        at(0,116);ImGui::TextColored(ImVec4(.61f,.87f,.74f,1),"Compatible only");
                        const auto finish=std::find(std::begin(gallery_finishes),std::end(gallery_finishes),s.gallery_finish_filter);
                        const size_t finish_index=finish==std::end(gallery_finishes)?0:size_t(finish-std::begin(gallery_finishes));
                        at(162,116);if(button("ps_gallery_finish",gallery_finish_labels[finish_index],{156*px,40*px},!busy&&!s.gallery_own)){
                            s.gallery_finish_filter=gallery_finishes[(finish_index+1)%std::size(gallery_finishes)];s.gallery_offset=0;public_search();
                        }
                        at(326,116);if(button("ps_gallery_creator_filter",(s.gallery_creator_filter.empty()?"All creators":"Creator: "+s.gallery_creator_filter).c_str(),{218*px,40*px},!busy&&!s.gallery_own)){
                            std::snprintf(s.text,sizeof(s.text),"%s",s.gallery_creator_filter.c_str());s.text_target=6;ps_mode(PaintMode::GalleryText,"ps_text_done");
                        }
                        at(970,116);if(button("ps_gallery_advanced_filters","Filters",{150*px,40*px},true,s.gallery_filters_open))s.gallery_filters_open=!s.gallery_filters_open;
                        // Secondary filters and account actions are disclosed when requested.
                        // With no account the creator action remains directly reachable.
                        float grid_y=172*px;
                        if(s.gallery_filters_open||gallery.creator().empty()){
                            const float row=166;
                            at(0,row);if(button("ps_gallery_browse_public","Public designs",{154*px,36*px},!busy,!s.gallery_own)){s.gallery_own=false;s.gallery_offset=0;public_search();}
                            at(162,row);if(button("ps_gallery_browse_own","My publications",{186*px,36*px},!busy&&!gallery.creator().empty(),s.gallery_own)){s.gallery_own=true;s.gallery_offset=0;gallery.search_own();}
                            at(356,row);if(button("ps_gallery_refresh","Refresh",{118*px,36*px},!busy)){s.gallery_offset=0;if(s.gallery_own)gallery.search_own();else public_search();}
                            at(482,row);if(button("ps_library_show_hidden",s.show_hidden?"Hide hidden":"Show hidden",{158*px,36*px},true,s.show_hidden)){s.show_hidden=!s.show_hidden;s.gallery_offset=0;}
                            at(648,row);if(button("ps_gallery_favorites",s.gallery_favorites_only?"Favorites: on":"Favorites",{152*px,36*px},true,s.gallery_favorites_only)){s.gallery_favorites_only=!s.gallery_favorites_only;s.gallery_offset=0;}
                            at(808,row);if(button("ps_gallery_filters_reset","Reset",{118*px,36*px},!busy)){s.gallery_finish_filter.clear();s.gallery_creator_filter.clear();s.gallery_query.clear();s.gallery_sort=0;s.gallery_favorites_only=false;s.gallery_offset=0;public_search();}
                            if(gallery.creator().empty()){
                                at(0,row+42);if(button("ps_gallery_register","Create creator profile",{260*px,36*px},!busy)){s.text[0]=0;s.text_target=4;ps_mode(PaintMode::GalleryText,"ps_text_done");}
                                grid_y=252*px;
                            }else grid_y=212*px;
                        }
                        ImGui::SetCursorPos({0,grid_y});
                        if(busy)ImGui::TextUnformatted("Loading gallery...");
                        if(gallery.state()==paint_gallery::State::Error)ImGui::TextWrapped("%s",gallery.error().c_str());
                        for(const auto &listing:gallery.listings()) {
                            const bool hidden=s.hidden_revisions.contains(listing.revision);
                            const bool compatible=listing.car_stem==studio.car_stem()&&listing.layout==s.layout_hash;
                            if((!s.gallery_own&&!compatible)||(hidden&&!s.show_hidden)||(!s.gallery_own&&s.gallery_favorites_only&&!s.favorite_revisions.contains(listing.revision))||!paged())continue;
                            const auto cached=std::find_if(s.cached_designs.begin(),s.cached_designs.end(),[&](const auto &revision){return revision.revision==listing.revision;});
                            ui_preview::Pic pic{};
                            if(cached!=s.cached_designs.end()){
                                const auto &metadata=cached->metadata;
                                pic=ps_gallery_body(cached->preview_path,metadata.vehicle_layout,
                                    {metadata.roughness,metadata.metallic,metadata.clearcoat,metadata.paint_effect});
                                if(!pic.ok())pic=ps_thumbnail(cached->preview_path);
                            }else if(!listing.preview_path.empty()){
                                pic=ps_gallery_body(listing.preview_path,listing.layout,{listing.roughness,listing.metallic,listing.clearcoat,listing.paint_effect});
                                if(!pic.ok())pic=ps_thumbnail(listing.preview_path);
                            }
                            const std::string meta=listing.creator+" · "+(listing.permission=="editable_remix"?"Remix allowed":"Baked only")+" · "+std::to_string(listing.likes)+" likes"+
                                (s.gallery_own?" · "+listing.status+" · "+listing.visibility:"")+(hidden?" · Hidden":"")+(compatible?"":" · Other vehicle")+
                                (s.favorite_revisions.contains(listing.revision)?" · Favorite":"")+(cached==s.cached_designs.end()?"":" · Verified");
                            const size_t index=count-s.gallery_offset-1;
                            ImGui::SetCursorPos({(index%3)*378*px,grid_y+(index/3)*248*px});
                            const std::string card_id="ps_gallery_listing_"+listing.revision;
                            if(gallery_card(card_id,listing.title,meta,pic)){s.listing=listing;s.text_target=0;s.room_offer_picker=false;ps_mode(PaintMode::GalleryDetail,"ps_gallery_download");}
                            else if((s.last_input_pad||s.keyboard_nav)?s.focus==card_id:ImGui::IsItemHovered())s.listing=listing;
                            if(s.listing.revision.empty())s.listing=listing;
                        }
                        ImGui::SetCursorPos({0,std::max(684*px,grid_y+std::min<size_t>(2,(count+2)/3)*248*px)});
                        if(!busy&&!count)ImGui::TextDisabled("No visible compatible results.");
                        if(!s.gallery_own){
                            ImGui::TextDisabled("Loaded %zu of %zu compatible results",gallery.listings().size(),gallery.total());
                            if(gallery.can_search_more()){
                                ImGui::SetCursorPos({964*px,std::max(662*px,grid_y+std::min<size_t>(2,(count+2)/3)*248*px)});if(button("ps_gallery_load_more","Load more",{156*px,42*px},!busy))gallery.search_more();
                            }
                        }
                    } else ImGui::TextUnformatted("Local designs and previously downloaded revisions remain available.");
                }
                if(s.gallery_offset>=count&&s.gallery_offset>0)s.gallery_offset=0;
                if(count>per_page){if(button("ps_library_previous","Previous",{},s.gallery_offset>0))s.gallery_offset-=per_page;ImGui::SameLine();
                    ImGui::Text("%zu–%zu of %zu",s.gallery_offset+1,std::min(count,s.gallery_offset+per_page),count);ImGui::SameLine();
                    if(button("ps_library_next","Next",{},s.gallery_offset+per_page<count))s.gallery_offset+=per_page;}

            }
        }ImGui::End();
    }
    if((!modal||s.mode==PaintMode::Camera)&&!direct_garage&&!studio.hud_hidden()&&!s.uv_split) {
        const float panel_w=380*px, panel_h=570*px;
        if(s.tab==PaintTab::Vinyl||s.tab==PaintTab::Text||s.tab==PaintTab::Layers||s.mode==PaintMode::LayerEdit||s.mode==PaintMode::Placement){
            if(window("##PaintShopLayers",30*px,stage_top+16*px,352*px,panel_h)){
                heading("LAYERS");ImGui::Separator();const auto layers=studio.layers();
                for(auto it=layers.rbegin();it!=layers.rend();++it){const auto &layer=*it;
                    if(layer.id==s.preview_layer)continue;const std::string label=(layer.visible?"":"[Hidden] ")+layer.name+(layer.locked?"  [Locked]":"");
                    if(button("ps_stack_"+std::to_string(layer.id),label.c_str(),{-1,30*scale},s.mode==PaintMode::Browse,s.selected_layer==layer.id))s.selected_layer=layer.id;
                }
                ImGui::TextDisabled("%zu layers",layers.size());
            }ImGui::End();
        }
        if(s.mode!=PaintMode::Camera&&s.mode!=PaintMode::Color&&(s.tab==PaintTab::Base||s.tab==PaintTab::Finish||s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)){
            s.last_right_inset=panel_w+m;
            if(window("##PaintShopInspector",w-panel_w-28*px,stage_top+16*px,panel_w,panel_h)){
                at(16,16);heading(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit?"PROJECTOR":s.tab==PaintTab::Finish&&!s.wear_open?"FINISH":"PAINT TARGET");
                if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit){
                    at(16,56);property("Projection",s.projector_mode?"Surface":"UV");
                    const auto &mesh=studio.mesh_triangles();property("Target",s.projector_triangle<mesh.size()?ps_clean_panel_name(mesh[s.projector_triangle].part_name):"Choose surface");
                    char value[32];std::snprintf(value,sizeof(value),"%.0f cm",s.projector_depth*100);property("Depth",value);
                    std::snprintf(value,sizeof(value),"%.0f deg",s.projector_angle);property("Angle limit",value);
                    property("Occlusion",s.projector_mode?"On":"UV mode");property("Mask",s.projector_mode?"Paintable panels":"UV artwork");
                }else if(s.tab==PaintTab::Finish&&!s.wear_open){
                    const auto material=studio.base_material();const auto rgba=studio.color_rgba();
                    char color[12],roughness[16],metallic[16],clearcoat[16];
                    std::snprintf(color,sizeof(color),"#%02X%02X%02X",paint_studio::rgba_r(rgba),paint_studio::rgba_g(rgba),paint_studio::rgba_b(rgba));
                    std::snprintf(roughness,sizeof(roughness),"%.0f%%",material.roughness*100.f);
                    std::snprintf(metallic,sizeof(metallic),"%.0f%%",material.metallic*100.f);
                    std::snprintf(clearcoat,sizeof(clearcoat),"%.0f%%",material.clearcoat*100.f);
                    at(16,54);property("Material",studio.active_finish()==FinishKind::Solid?"Gloss enamel":paint_studio::finish_kind_name(studio.active_finish()));
                    at(16,102);property("Color",color);at(16,150);property("Roughness",roughness);at(16,198);property("Metallic",metallic);at(16,246);property("Clearcoat",clearcoat);
                    at(16,332);property("Condition",native_garage::damage_preview_available(studio)?"Stored Career condition":"No stored body snapshot");
                    at(16,406);if(button("ps_stored_damage",native_garage::damage_preview_active()?"Return to undamaged view":"Show stored damage",{348*px,48*px},native_garage::damage_preview_available(studio),native_garage::damage_preview_active())){
                        studio.set_applied_comparison(false);
                        native_garage::set_damage_preview(studio,!native_garage::damage_preview_active());
                    }
                    at(16,508);
                    if(button("ps_inspector_finish_properties","Edit properties",{348*px,48*px})){finish_properties_open=true;s.focus="ps_roughness";}
                }else{
                    at(16,52);property("Region",ps_clean_panel_name(s.paint_target));
                    property("Material",studio.active_finish()==FinishKind::Solid?"Gloss enamel":paint_studio::finish_kind_name(studio.active_finish()));
                    property("Current design",studio.title());
                    at(16,514);if(button("ps_inspector_target","Select region",{348*px,42*px},s.mode==PaintMode::Browse)){ps_cancel_preview(studio);ps_mode(PaintMode::PartTarget,"ps_target_all");}
                }
            }ImGui::End();
        }
    }
    if(library_page&&s.library_page==2&&!studio.hud_hidden()){
        const auto found=std::find_if(gallery.listings().begin(),gallery.listings().end(),[&](const auto &entry){return entry.revision==s.listing.revision;});
        if(found==gallery.listings().end()&&!gallery.listings().empty())s.listing=gallery.listings().front();
        else if(found!=gallery.listings().end())s.listing=*found;
        if(window("##GalleryBrowseRail",w-742*px,154*px,710*px,752*px)){
            if(gallery.listings().empty()){heading("COMMUNITY DESIGNS",22.f);ImGui::TextDisabled("Select a listing to inspect it.");}
            else{
                at(20,20);heading(s.listing.title.c_str(),24.f);
                at(20,70);ImGui::TextDisabled("%s · Revision %u · %s",s.listing.creator.c_str(),s.listing.version,s.listing.car_stem.c_str());
                const auto cached=std::find_if(s.cached_designs.begin(),s.cached_designs.end(),[&](const auto &revision){return revision.revision==s.listing.revision;});
                ui_preview::Pic pic{};
                if(cached!=s.cached_designs.end()){
                    const auto &metadata=cached->metadata;
                    pic=ps_gallery_body(cached->preview_path,metadata.vehicle_layout,{metadata.roughness,metadata.metallic,metadata.clearcoat,metadata.paint_effect});
                    if(!pic.ok())pic=ps_thumbnail(cached->preview_path);
                }else if(!s.listing.preview_path.empty()){
                    pic=ps_gallery_body(s.listing.preview_path,s.listing.layout,{s.listing.roughness,s.listing.metallic,s.listing.clearcoat,s.listing.paint_effect});
                    if(!pic.ok())pic=ps_thumbnail(s.listing.preview_path);
                }
                at(20,106);const auto a=ImGui::GetCursorScreenPos();const ImVec2 b{a.x+670*px,a.y+330*px};auto *draw=ImGui::GetWindowDrawList();
                draw->AddRectFilled(a,b,IM_COL32(19,24,30,255),4*px);
                if(pic.ok()){const float pw=std::min(670*px,330*px*pic.aspect),ph=pw/pic.aspect;const ImVec2 mn{a.x+(670*px-pw)/2,a.y+(330*px-ph)/2};draw->AddImage(static_cast<ImTextureID>(pic.tex),mn,{mn.x+pw,mn.y+ph});}
                else {const char *message="Loading verified browse preview";const auto ts=ImGui::CalcTextSize(message);draw->AddText({(a.x+b.x-ts.x)/2,(a.y+b.y-ts.y)/2},IM_COL32(167,176,185,255),message);}
                draw->AddRect(a,b,IM_COL32(65,73,83,255),4*px);ImGui::Dummy({670*px,330*px});
                at(20,452);property("Permission",s.listing.permission=="editable_remix"?"Allow editable remix":"Baked appearance only");
                property("Likes",std::to_string(s.listing.likes));
                char size[32];if(s.listing.byte_size)std::snprintf(size,sizeof(size),"%.2f MiB",s.listing.byte_size/1048576.0);else std::snprintf(size,sizeof(size),"Unavailable");
                property("Download",size);
                at(20,632);if(button("ps_gallery_view_design","View design",{670*px,48*px})){s.text_target=0;s.room_offer_picker=false;ps_mode(PaintMode::GalleryDetail,"ps_gallery_download");}
                at(20,694);const bool favorite=s.favorite_revisions.contains(s.listing.revision);
                if(button("ps_gallery_browse_favorite",favorite?"Remove favorite":"Favorite",{670*px,42*px},true,favorite)){
                    std::string error;if(!paint_gallery_preferences::set_favorite(studio.user_data_root(),s.favorite_revisions,s.listing.revision,!favorite,error))ps_show_toast(error);
                }
            }
        }ImGui::End();
    }
    if(!modal&&direct_garage&&parts&&!studio.hud_hidden()&&!s.uv_split){
        if(window("##GaragePartCategories",30*px,stage_top+16*px,352*px,572*px))
            paint_shop_reference_cards::draw_part_categories(px,at,heading,button,garage_parts,part_selection);
        ImGui::End();
        if(window("##GarageSelectedPart",w-408*px,stage_top+16*px,380*px,570*px))
            paint_shop_reference_cards::draw_selected_part(px,at,heading,property,button,garage_parts,part_selection,inspect_part);
        ImGui::End();
    }
    if(!modal&&direct_garage&&!parts&&!studio.hud_hidden()&&!s.uv_split){
        const float panel_w=380*px,panel_h=570*px;
        if(window("##GarageDetails",w-panel_w-28*px,stage_top+16*px,panel_w,panel_h)){
            at(16,16);heading("VEHICLE DETAILS");
            at(16,56);ImGui::TextColored(green,"Applied: %s",studio.title().c_str());
            at(16,116);property("Vehicle",studio.car_stem());
            const auto condition=native_garage::inspect_condition();
            if(condition.available){char pct[16];std::snprintf(pct,sizeof(pct),"%.0f%%",condition.condition*100.f);property("Condition",pct);}
            property("Paint design",studio.title());
            property("Material",studio.active_finish()==FinishKind::Solid?"Gloss enamel":paint_studio::finish_kind_name(studio.active_finish()));
            at(16,508);if(button("garage_change_vehicle","Change vehicle",{348*px,48*px})){s.vehicle_picker=true;}
        }ImGui::End();
    }
    if(part_inspection&&!studio.hud_hidden()){
        if(window("##GarageFitPreview",w-408*px,stage_top+16*px,380*px,570*px)){
            at(16,16);heading(part_fit.inspection_only?"FITTED COMPONENT":"PART FIT & EFFECTS",20.f);
            at(16,56);ImGui::BeginChild("##partFitInfo",{348*px,420*px},false);
            ImGui::TextWrapped("%s",part_fit.name.c_str());
            ImGui::Separator();
            ImGui::TextWrapped("%s",part_fit.compatibility.c_str());
            if(!part_fit.inspection_only&&!part_fit.already_installed){
                property("Net cost","$"+std::to_string(part_fit.price));
                if(part_fit.can_install){
                    property("Current balance","$"+std::to_string(part_fit.balance_before));
                    property("After installation","$"+std::to_string(part_fit.balance_after));
                }
            }
            ImGui::Spacing();
            ImGui::TextWrapped("%s",part_fit.artwork_compatibility.c_str());
            ImGui::EndChild();
            if(!part_fit.inspection_only&&!part_fit.already_installed){
                at(16,448);
                if(button("garage_part_confirm","Confirm installation",{348*px,48*px},part_fit.can_install)){
                    std::string error;
                    const bool ok=native_garage::install_part(s.pending_part,error);
                    ps_result(ok,"Part installed",error);if(ok)ps_mode(PaintMode::Browse);
                }
            }
            at(16,508);if(button("garage_part_cancel",part_fit.inspection_only||part_fit.already_installed?"Close":"Cancel",{348*px,48*px}))ps_mode(PaintMode::Browse);
        }ImGui::End();
    }
    if(modal&&!part_inspection) {
        // Shade the vehicle stage behind all widgets. A foreground veil would
        // also darken the modal itself and make the text and controls unreadable.
        const bool camera_mode=s.mode==PaintMode::Camera;
        if(!camera_mode)stage_draw->AddRectFilled({0,0},{static_cast<float>(w),static_cast<float>(h)},IM_COL32(0,0,0,165));
        const bool review=s.mode==PaintMode::Share||s.mode==PaintMode::GalleryDetail||s.mode==PaintMode::External;
        const float mw=std::min(w*.88f,(review?940.f:800.f)*scale),mh=std::min(h*.88f,(review?635.f:460.f)*scale);
        if(window("##PaintShopDialog",camera_mode?m:(w-mw)/2,camera_mode?dock_y:(h-mh)/2,camera_mode?w-2*m:mw,camera_mode?dock_h:mh)) {
            if(s.mode==PaintMode::Saving) {
                heading("SAVING & APPLYING",25.f);ImGui::Separator();
                ImGui::TextWrapped("Writing an independent revision. Your current applied design remains active until all files are ready.");
                ImGui::ProgressBar(studio.save_progress(),{-1,24*scale});
                if(button("ps_save_cancel",studio.save_cancelling()?"Cancelling after current file":"Cancel save",{-1,40*scale},!studio.save_cancelling()))studio.cancel_save_apply();
            } else if(s.mode==PaintMode::Exit) {
                heading("UNSAVED CHANGES",25.f);ImGui::Separator();ImGui::TextWrapped("Choose how to leave the Paint Shop. Your previously applied design remains available.");ImGui::Separator();
                if(button("ps_modal_save","Save & Apply & Exit",{-1,40*scale}))ps_save_current(studio);
                if(button("ps_modal_draft","Save Draft & Exit",{-1,40*scale})){if(studio.save_draft())ps_finish_exit(studio,true);else ps_show_toast("Could not save draft. Keep editing or retry.");}
                if(button("ps_modal_discard","Discard Unsaved & Exit",{-1,40*scale}))ps_finish_exit(studio,true);
                if(button("ps_modal_cancel","Keep Editing",{-1,40*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::PartTarget) {
                heading("PAINT TARGET",25.f);ImGui::Separator();ImGui::TextUnformatted("Choose an actual paintable mesh region. Shared UVs may overlap.");
                const char *target_return=s.tab==PaintTab::Finish&&s.wear_open?"ps_wear_target":"ps_swatch_0";
                if(button("ps_target_all","All body panels",{-1,36*scale},true,s.paint_target.empty())){s.paint_target.clear();ps_mode(PaintMode::Browse,target_return);}
                for(const auto &part:studio.paintable_parts())if(button("ps_target_"+part,part.c_str(),{-1,36*scale},true,s.paint_target==part)){s.paint_target=part;ps_mode(PaintMode::Browse,target_return);}
                if(button("ps_target_cancel","Cancel",{-1,36*scale}))ps_cancel(studio);
            } else if(s.mode==PaintMode::ConfirmPart) {
                const auto fit=native_garage::inspect_part(s.pending_part);
                ImGui::TextColored(accent,"PART FIT & EFFECTS");ImGui::TextWrapped("%s",s.pending_part_name.c_str());ImGui::TextWrapped("%s",fit.compatibility.c_str());ImGui::Text("Net cost: $%d",fit.price);
                for(const auto& effect:fit.effects)ImGui::BulletText("%s",effect.c_str());
                if(fit.can_install&&fit.effects.empty())ImGui::TextDisabled("No named tuning multiplier changes.");
                if(button("garage_part_confirm","Confirm installation",{-1,42*scale},fit.can_install)){std::string error;const bool ok=native_garage::install_part(s.pending_part,error);ps_result(ok,"Part installed",error);if(ok)ps_mode(PaintMode::Browse);}
                if(button("garage_part_cancel","Cancel",{-1,42*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::Replace) {
                const bool racing=!s.pending_preset.empty()&&s.pending_preset!="@recover"&&s.pending_preset!="reset_stock";
                ImGui::TextColored(accent,racing?"RACING PRESET OPTIONS":"OPEN / REPLACE WORKING DESIGN");ImGui::TextWrapped(racing?"Add editable artwork, replace the working design, or create an independent saved variant.":"Your current working design will be replaced. Save a draft first if you want to keep it.");
                if(racing){
                    if(button("ps_preset_preview",s.preset_preview?"Restore working design":"Preview replacement",{-1,38*scale})){
                        if(s.preset_preview){studio.cancel_edit();s.preset_preview=false;}
                        else if(studio.begin_edit()){if(studio.apply_racing_preset(s.pending_preset))s.preset_preview=true;else{studio.cancel_edit();ps_show_toast("Unable to preview this preset");}}
                    }
                    if(button("ps_preset_add_group","Add editable group",{-1,38*scale})){
                        if(s.preset_preview){studio.cancel_edit();s.preset_preview=false;}
                        const bool ok=studio.apply_racing_preset(s.pending_preset,true);ps_result(ok,"Editable preset added","Unable to add preset group");if(ok)ps_mode(PaintMode::Browse);
                    }
                    if(button("ps_preset_variant","Save as variant",{-1,38*scale})){
                        if(s.preset_preview){studio.cancel_edit();s.preset_preview=false;}
                        std::snprintf(s.text,sizeof(s.text),"%s variant",studio.title().c_str());s.text_target=7;ps_mode(PaintMode::LayerName,"ps_text_done");
                    }
                }
                if(!s.preset_preview&&studio.is_dirty()&&button("ps_replace_draft","Save Draft",{-1,42*scale}))ps_result(studio.save_draft(),"Draft saved","Draft save failed");
                if(button("ps_replace_confirm",racing?"Replace design":"Open selected design",{-1,42*scale})) {
                    bool ok=false;
                    if(s.preset_preview){ok=studio.commit_edit();s.preset_preview=false;}
                    else if(!s.pending_design.empty()){ok=studio.load_design(s.pending_stem,s.pending_design);if(ok)s.pending_binding=true;}
                    else if(s.pending_preset=="@recover")ok=studio.recover_draft();
                    else if(!s.pending_preset.empty())ok=studio.apply_racing_preset(s.pending_preset);
                    else if(s.pending_stock)ok=studio.apply_stock_livery(s.pending_stock);
                    ps_result(ok,"Working design loaded","Unable to load design");if(ok)ps_mode(PaintMode::Browse);
                }
                if(button("ps_replace_cancel","Cancel",{-1,42*scale}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Hex||s.mode==PaintMode::Text||s.mode==PaintMode::SaveAs||s.mode==PaintMode::LayerName||s.mode==PaintMode::GalleryText||s.mode==PaintMode::ScalarExact) {
                const bool hex=s.mode==PaintMode::Hex,save=s.mode==PaintMode::SaveAs,layer_name=s.mode==PaintMode::LayerName,gallery_text=s.mode==PaintMode::GalleryText,exact=s.mode==PaintMode::ScalarExact;
                ImGui::TextColored(accent,hex?"ENTER HEX COLOR":save?"SAVE AS":layer_name?(s.text_target==6?"NAME REUSABLE GROUP":s.text_target==7?"NAME PRESET VARIANT":"NAME LAYER / GROUP"):gallery_text?(s.text_target==3?"SEARCH COMMUNITY":s.text_target==6?"FILTER BY CREATOR":(s.text_target==4||s.text_target==7)?"CREATOR ALIAS":s.text_target==8?"PUBLICATION TITLE":s.text_target==9?"TAGS · SEPARATE WITH SPACES":"REPORT DESIGN"):exact?"ENTER EXACT VALUE":"EDIT TEXT / NUMBER");
                char *dst=hex?s.hex:s.text;const size_t cap=hex?sizeof(s.hex):sizeof(s.text);
                ImGui::SetNextItemWidth(-1);ImGui::InputText("##textEntry",dst,cap);register_item("ps_text_field","Text entry","text",true,false,false);
                const bool lettering=s.mode==PaintMode::Text;
                const char *keys=hex?"0123456789ABCDEF":exact?"0123456789.-":lettering?"1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ#":"1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ-_.";
                int index=0;for(const char *p=keys;*p;++p,++index){if(index%10)ImGui::SameLine();char label[2]={*p,0};
                    if(button("ps_key_"+std::to_string(index),label,{(mw-100*scale)/10,32*scale})){const size_t n=std::strlen(dst);if(n+1<cap){dst[n]=*p;dst[n+1]=0;}}}
                if(!hex&&!exact&&button("ps_key_space","Space",{100*scale,0})){const size_t n=std::strlen(dst);if(n+1<cap){dst[n]=' ';dst[n+1]=0;}}ImGui::SameLine();
                if(button("ps_key_backspace","Backspace")){const auto len=std::strlen(dst);if(len)dst[len-1]=0;}ImGui::SameLine();
                if(button("ps_key_clear","Clear"))dst[0]=0;
                if(hex&&button("ps_hex_done","Done",{-1,37*scale})) {uint32_t parsed;if(ps_parse_hex_rgb(dst,parsed)){s.candidate=parsed;ps_mode(PaintMode::Color,"ps_custom_apply");}else ps_show_toast("Enter exactly six RGB hex digits");}
                if(save&&button("ps_save_as_confirm",s.save_apply?"Save & Apply":"Save Design",{-1,37*scale},dst[0]!=0)){
                    if(s.save_apply){if(studio.begin_save_apply(dst))ps_mode(PaintMode::Saving,"ps_save_cancel");else ps_show_toast("Unable to begin save. Choose a valid name.");}
                    else if(studio.save_as(dst,false)){ps_show_toast("Design saved");ps_mode(PaintMode::Browse);}else ps_show_toast("Unable to save design. Choose a valid name.");
                }
                if(layer_name&&button("ps_text_done",s.text_target>=6?"Save":"Apply name",{-1,37*scale},dst[0]!=0)){
                    bool ok=false;
                    if(s.text_target==6){const auto ids=s.selected_layers.empty()?std::vector<uint32_t>{s.selected_layer}:s.selected_layers;ok=studio.save_reusable_group(ids,dst);s.reusable_groups_loaded=false;ps_result(ok,"Reusable group saved","Unable to save group. Select compatible artwork layers.");}
                    else if(s.text_target==7){ok=studio.save_preset_variant(s.pending_preset,dst);ps_result(ok,"Preset variant saved; working design kept","Unable to save variant");}
                    else {ok=s.text_target==2?studio.group_layers(s.selected_layers,dst):studio.rename_layer(s.selected_layer,dst);ps_result(ok,"Name applied","Unable to apply name");}
                    if(ok){s.selected_layers.clear();ps_mode(PaintMode::Browse);}
                }
                if(gallery_text&&button("ps_text_done","Confirm",{-1,37*scale},s.text_target==3||s.text_target==6||s.text_target==9||dst[0]!=0)){
                    if(s.text_target==7){
                        std::snprintf(s.creator,sizeof(s.creator),"%s",dst);
                        s.shared_package.clear();s.last_shared_code.clear();ps_mode(PaintMode::Share,"ps_share_export");
                    } else if(s.text_target==8||s.text_target==9){
                        if(s.text_target==8)s.gallery_title=dst;else s.gallery_tags=dst;
                        s.shared_package.clear();s.last_shared_code.clear();ps_mode(PaintMode::Share,"ps_share_export");
                    } else {
                        if(s.text_target==3){s.gallery_query=dst;s.gallery_offset=0;public_search();}
                        else if(s.text_target==6){s.gallery_creator_filter=dst;s.gallery_offset=0;public_search();}
                        else if(s.text_target==4)gallery.register_creator(dst);
                        ps_mode(PaintMode::Browse);
                    }
                }
                if(exact&&button("ps_text_done","Apply exact value",{-1,37*scale})){char *end=nullptr;const float value=std::strtof(dst,&end);if(end&&end!=dst&&!*end&&std::isfinite(value)&&value>=s.scalar_lo&&value<=s.scalar_hi){s.scalar_exact_id=s.scalar_id;s.scalar_exact_value=value;ps_mode(s.scalar_return_mode,s.scalar_id.c_str());}else ps_show_toast("Enter a number in the allowed range");}
                if(lettering){
                    const std::string value(dst);
                    const bool valid=!value.empty()&&value.size()<=64&&std::all_of(value.begin(),value.end(),[](unsigned char c){return c==' '||c=='#'||(c>='0'&&c<='9')||(c>='A'&&c<='Z')||(c>='a'&&c<='z');});
                    if(!valid)ImGui::TextDisabled("Enter up to 64 letters, digits, # or spaces.");
                    if(button("ps_text_done",s.text_target==8?"Apply wording":"Continue to placement",{-1,37*scale},valid)){
                        if(s.text_target==8){const bool ok=studio.set_layer_text(s.selected_layer,value);ps_result(ok,"Text updated","Unable to update selected text");if(ok)ps_mode(PaintMode::Browse);}
                        else{s.text_placement=true;s.position_valid=false;s.anchor_locked=false;s.preview_layer=0;s.width=.25f;s.height=.18f;s.rotation=0;s.projector_mode=true;s.projector_triangle=UINT32_MAX;s.vinyl_skew=0;s.mirror=false;s.mirror_mode=0;s.transform_flip=false;s.last_transform_u=-1;ps_mode(PaintMode::Placement,"ps_stamp_vinyl");}
                    }
                }
                if(button("ps_text_cancel","Cancel",{-1,0})){
                    if(gallery_text&&s.text_target>=7)ps_mode(PaintMode::Share,"ps_share_export");else ps_cancel(studio);
                }
            } else if(s.mode==PaintMode::FileBrowser) {
                ImGui::TextColored(accent,"IMPORT ARTWORK");ImGui::TextWrapped("%s",s.folder.c_str());
                if(button("ps_file_os","Choose file using system browser",{-1,0},overlay_platform_can_pick_file()&&!g_paint_picker.pending)){
                    if(overlay_platform_pick_file(OverlayFilePickKind::Artwork))
                        g_paint_picker={OverlayFilePickKind::Artwork,studio.vehicle_id(),studio.garage_slot(),{},true};
                    else ps_show_toast("The system file picker is busy.");
                }
                const auto cur=host_path(s.folder);if(cur.has_parent_path()&&cur.parent_path()!=cur&&button("ps_file_parent","Parent folder",{-1,0}))s.folder=host_path_utf8(cur.parent_path());
                std::error_code ec;std::vector<std::filesystem::directory_entry> entries;
                for(std::filesystem::directory_iterator it(cur,std::filesystem::directory_options::skip_permission_denied,ec),end;it!=end&&!ec;it.increment(ec)) {
                    auto ext=host_path_utf8(it->path().extension());for(char &ch:ext)ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
                    std::error_code type_ec;if(it->is_directory(type_ec)||ext==".png"||ext==".eodlivery")entries.push_back(*it);
                }
                std::sort(entries.begin(),entries.end(),[](const auto&a,const auto&b){return a.path().filename()<b.path().filename();});
                for(const auto &entry:entries){const auto path=host_path_utf8(entry.path()),label=host_path_utf8(entry.path().filename());if(button("ps_file_"+path,label.c_str(),{-1,0})) {std::error_code type_ec;if(entry.is_directory(type_ec)){s.folder=path;s.focus.clear();}else{s.import_path=path;s.cached_selection=false;ps_mode(PaintMode::Import,"ps_import_confirm");}}}
                if(ec)ImGui::TextDisabled("Folder unavailable");
                if(button("ps_file_cancel","Cancel",{-1,0}))ps_cancel(studio);
            } else if(s.mode==PaintMode::External) {
                heading("EXTERNAL ARTWORK EDIT",26.f);ImGui::Separator();
                ImGui::TextWrapped("Open this working copy in an image editor and save it. Accept the update here when ready.");
                ImGui::TextWrapped("%s",host_path_utf8(host_path(s.external_path).filename()).c_str());
                const bool busy=ps_desktop_busy()||g_paint_picker.pending;
                const float edit_column=(ImGui::GetContentRegionAvail().x-7*scale)/2;
                if(button("ps_external_open",s.external_editor.empty()?"Open in default application":"Open in selected editor",{edit_column,36*scale},!busy&&overlay_platform_can_pick_file()))
                    ps_launch_desktop(s.external_path,s.external_editor,s.external_path);
                ImGui::SameLine();if(button("ps_external_choose","Choose image editor…",{edit_column,36*scale},!busy&&paint_shop_desktop::editor_supported()&&overlay_platform_can_pick_file())) {
                    if(overlay_platform_pick_file(OverlayFilePickKind::Editor))
                        g_paint_picker={OverlayFilePickKind::Editor,studio.vehicle_id(),studio.garage_slot(),s.external_path,true};
                    else ps_show_toast("The system file picker is busy.");
                }
                if(!s.external_editor.empty()) {
                    ImGui::TextWrapped("Editor: %s",s.external_editor.c_str());
                    if(button("ps_external_default","Use default application",{-1,30*scale},!busy))s.external_editor.clear();
                }
                if(button("ps_external_folder","Open working folder",{edit_column,28*scale},!busy&&overlay_platform_can_pick_file()))
                    ps_launch_desktop(host_path_utf8(host_path(s.external_path).parent_path()),{},s.external_path);
                if(busy)ImGui::TextDisabled("Waiting for desktop application…");
                if(platform_time_us()-s.external_poll>500000){s.external_changed=studio.external_edit_changed();s.external_poll=platform_time_us();}
                ImGui::TextUnformatted(s.external_changed?"External save detected":"Waiting for a valid external save");
                const bool conflict=studio.external_edit_conflicts();
                if(conflict){heading("BOTH VERSIONS CHANGED",23.f);ImGui::TextDisabled("Compare the in-game artwork and the external file before choosing.");}
                if(s.external_changed){
                    const auto current=ps_external_current(studio),external=ps_thumbnail(s.external_path);
                    const float preview_w=edit_column,preview_h=150*scale;
                    auto compare=[&](const char *label,ui_preview::Pic pic){
                        ImGui::BeginGroup();ImGui::TextUnformatted(label);
                        const auto a=ImGui::GetCursorScreenPos();const ImVec2 b{a.x+preview_w,a.y+preview_h};
                        auto *draw=ImGui::GetWindowDrawList();draw->AddRectFilled(a,b,IM_COL32(14,19,25,255),3*scale);
                        if(pic.ok()){const float pw=std::min(preview_w-8*scale,(preview_h-8*scale)*pic.aspect),ph=pw/pic.aspect;
                            const ImVec2 pos{a.x+(preview_w-pw)/2,a.y+(preview_h-ph)/2};draw->AddImage(static_cast<ImTextureID>(pic.tex),pos,{pos.x+pw,pos.y+ph});}
                        draw->AddRect(a,b,IM_COL32(64,72,83,255),3*scale);
                        ImGui::Dummy({preview_w,preview_h});ImGui::EndGroup();
                    };
                    compare("Current in game",current);ImGui::SameLine();compare("External editor",external);
                }
                if(button("ps_external_accept",conflict?"Replace current layer with external copy":"Accept external update",{edit_column,42*scale},s.external_changed)){ps_result(studio.accept_external_edit(conflict),"External image applied","Update rejected: locked/missing layer or changed dimensions; import as new layer instead");}
                ImGui::SameLine();if(button("ps_external_import_new","Import external copy as new layer",{edit_column,42*scale},s.external_changed)){if(studio.import_png(s.external_path)){studio.stop_external_edit();s.external_watching=false;ps_mode(PaintMode::Browse);}}
                if(button("ps_external_continue","Continue editing while watching",{edit_column,42*scale}))ps_mode(PaintMode::Browse);
                ImGui::SameLine();if(button("ps_external_stop","Stop watching / keep current",{edit_column,42*scale})){studio.stop_external_edit();s.external_watching=false;ps_mode(PaintMode::Browse);}
            } else if(s.mode==PaintMode::GalleryDetail) {
                heading("COMMUNITY DESIGN",26.f);ImGui::Separator();
                const auto live_listing=std::find_if(gallery.listings().begin(),gallery.listings().end(),[&](const auto &entry){return entry.revision==s.listing.revision;});
                if(live_listing!=gallery.listings().end())s.listing=*live_listing;
                ImGui::TextWrapped("%s",s.listing.title.c_str());ImGui::Text("Creator: %s",s.listing.creator.c_str());ImGui::Text("Permission: %s",s.listing.permission=="editable_remix"?"Editable remix allowed":"Baked appearance only");ImGui::Text("Revision: %.24s",s.listing.revision.c_str());
                ImGui::Text("Status: %s · %s",s.listing.status.c_str(),s.listing.visibility.c_str());
                const bool busy=gallery.state()==paint_gallery::State::Busy;
                ImGui::Text("Finish: %s   ·   Download: %.2f MiB   ·   %llu likes",s.listing.finish.c_str(),s.listing.byte_size/1048576.0,static_cast<unsigned long long>(s.listing.likes));
                const bool favorite=s.favorite_revisions.contains(s.listing.revision);
                if(button("ps_gallery_detail_favorite",favorite?"Remove favorite":"Add favorite",{165*scale,30*scale},true,favorite)){
                    std::string error;if(!paint_gallery_preferences::set_favorite(studio.user_data_root(),s.favorite_revisions,s.listing.revision,!favorite,error))ps_show_toast(error.empty()?"Unable to save favorite":error);
                }ImGui::SameLine();
                if(button("ps_gallery_detail_like",s.listing.liked?"Unlike design":"Like design",{165*scale,30*scale},!busy&&!gallery.creator().empty()&&s.listing.status=="published"&&s.listing.visibility!="private",s.listing.liked)){
                    if(!gallery.set_like(s.listing.revision,!s.listing.liked))ps_show_toast("Unable to update like");
                }
                if(busy)ImGui::TextUnformatted("Contacting gallery service...");
                if(gallery.state()==paint_gallery::State::Error)ImGui::TextWrapped("%s",gallery.error().c_str());
                const auto cached=std::find_if(s.cached_designs.begin(),s.cached_designs.end(),[&](const auto &r){return r.revision==s.listing.revision;});
                const auto *verified=gallery.downloaded().revision==s.listing.revision?&gallery.downloaded():cached!=s.cached_designs.end()?&*cached:nullptr;
                if(verified) {
                    const auto &m=verified->metadata;
                    const paint_studio::PaintMaterial material{m.roughness,m.metallic,m.clearcoat,m.paint_effect};
                    auto pic=ps_gallery_body(verified->preview_path,m.vehicle_layout,material);
                    if(pic.ok()){ImGui::TextDisabled("Verified artwork on vehicle body");ImGui::Image(static_cast<ImTextureID>(pic.tex),{400*scale,225*scale});}
                    else {pic=ps_thumbnail(verified->preview_path);if(pic.ok()){ImGui::TextDisabled("Verified UV artwork preview");ImGui::Image(static_cast<ImTextureID>(pic.tex),{200*scale,100*scale});}}
                    const bool compatible=verified->metadata.car_stem==studio.car_stem()&&verified->metadata.vehicle_layout==s.layout_hash;
                    if(!compatible)ImGui::TextDisabled("Select this design's vehicle to import it.");
                    if(button("ps_gallery_import","Save verified design to My Designs",{-1,42*scale},compatible)) {s.chosen_revision=*verified;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_confirm");}
                } else {
                    if(!s.listing.preview_path.empty()){
                        auto pic=ps_gallery_body(s.listing.preview_path,s.listing.layout,{s.listing.roughness,s.listing.metallic,s.listing.clearcoat,s.listing.paint_effect});
                        if(!pic.ok())pic=ps_thumbnail(s.listing.preview_path);
                        if(pic.ok()){ImGui::TextDisabled("Verified browse preview · download design to import");ImGui::Image(static_cast<ImTextureID>(pic.tex),{400*scale,225*scale});}
                    }
                    if(s.listing.status!="published")ImGui::TextDisabled("Download available after publication is approved.");
                    if(button("ps_gallery_download","Download & verify",{-1,42*scale},!busy&&s.listing.status=="published"))gallery.download(s.listing.revision);
                }
                if(gallery.creator().empty())ImGui::TextDisabled("Create a creator profile to report this listing.");
                else if(s.listing.status!="published"||s.listing.visibility=="private")ImGui::TextDisabled("Reports are available for published shared designs.");
                else if(s.text_target!=5) {
                    if(button("ps_gallery_report","Report design",{-1,36*scale},!busy))s.text_target=5;
                } else {
                    ImGui::TextUnformatted("Choose a report reason");
                    const char *reasons[]={"inappropriate","harassment","attribution","other"};
                    const char *labels[]={"Inappropriate","Harassment","Attribution","Other"};
                    for(int i=0;i<4;++i){if(i)ImGui::SameLine();
                        if(button("ps_gallery_reason_"+std::to_string(i),labels[i],{},!busy)){
                            if(gallery.report(s.listing.revision,reasons[i]))s.text_target=0;
                            else ps_show_toast("The report could not be started.");
                        }
                    }
                    if(button("ps_gallery_report_cancel","Cancel report",{},!busy))s.text_target=0;
                }
                const auto targets=netplay::session().design_share_targets();
                const bool hosted=s.listing.status=="published"&&(s.listing.visibility=="public"||s.listing.visibility=="unlisted");
                if(hosted&&!targets.empty()) {
                    if(button("ps_room_share_toggle",s.room_offer_picker?"Cancel room share":"Share with a room player",{-1,36*scale},gallery.connected()))s.room_offer_picker=!s.room_offer_picker;
                    if(s.room_offer_picker) {
                        ImGui::TextWrapped("Choose one room player. They receive a revision offer and decide whether to download it.");
                        for(const auto& target:targets) {
                            const std::string label="Offer to "+target.name;
                            if(button("ps_room_send_"+std::to_string(target.id),label.c_str(),{-1,32*scale})) {
                                if(netplay::session().offer_design(target,s.listing.revision,s.listing.title)) {
                                    ps_show_toast("Offer queued for "+target.name+". Delivery is not confirmed.");s.room_offer_picker=false;
                                } else ps_show_toast("Could not queue the room offer. Check the player or try again.");
                            }
                        }
                    }
                } else if(netplay::session().active())ImGui::TextDisabled("Room sharing needs an approved public or unlisted revision and another player in the lobby.");
                const auto remembered=netplay::session().design_friends();
                const bool friend_share_allowed=s.listing.status=="published"&&(s.listing.visibility!="private"||s.listing.creator==gallery.creator());
                if(friend_share_allowed){
                    if(button("ps_friend_share_toggle",s.friend_offer_picker?"Cancel friend share":"Share with remembered friend",{-1,36*scale},gallery.configured()&&!gallery.creator().empty()&&!remembered.empty())){
                        s.friend_offer_picker=!s.friend_offer_picker;s.friend_share_rights=false;
                    }
                    if(remembered.empty())ImGui::TextDisabled("No remembered friends yet. Play together first.");
                    if(s.friend_offer_picker){
                        ImGui::TextWrapped("The friend will receive this revision in Shared With Me, even if away from the room. They choose whether to download and apply it.");
                        if(button("ps_friend_share_rights",s.friend_share_rights?"Sharing rights confirmed":"Confirm sharing rights",{-1,34*scale},true,s.friend_share_rights))s.friend_share_rights=!s.friend_share_rights;
                        for(size_t i=0;i<remembered.size();++i){
                            if(button("ps_friend_send_"+std::to_string(i),("Send to "+remembered[i].name).c_str(),{-1,32*scale},s.friend_share_rights&&gallery.state()!=paint_gallery::State::Busy)){
                                if(gallery.send_friend_offer(remembered[i].channel,s.listing.revision,true)){s.friend_offer_picker=false;s.friend_share_rights=false;}
                                else ps_show_toast("Unable to queue friend offer");
                            }
                        }
                    }
                }
                const bool hidden=s.hidden_revisions.contains(s.listing.revision);
                if(button("ps_gallery_hide",hidden?"Show design in my gallery":"Hide design locally",{-1,36*scale})) {
                    std::string error;
                    if(paint_gallery_preferences::set_hidden(studio.user_data_root(),s.hidden_revisions,s.listing.revision,!hidden,error)) {
                        ps_show_toast(hidden?"Design restored to your gallery":"Design hidden on this machine");
                        if(!hidden&&!s.show_hidden)ps_mode(PaintMode::Browse,"ps_library_community");
                    } else ps_show_toast(error);
                }
                if(s.listing.creator==gallery.creator()&&!gallery.creator().empty()&&button("ps_gallery_unlist","Unlist my design",{-1,36*scale},!busy)) {
                    if(gallery.unlist(s.listing.revision))s.gallery_unlisting=true;
                    else ps_show_toast("Could not start the unlist request.");
                }
                const bool own=s.listing.creator==gallery.creator()&&!gallery.creator().empty();
                const bool same_layout=s.listing.car_stem==studio.car_stem()&&s.listing.layout==s.layout_hash;
                if(own&&s.listing.newer_revision.empty()&&(!same_layout||studio.is_dirty()||studio.source_read_only()))ImGui::TextDisabled("Save an editable design for this vehicle before publishing an update.");
                if(own&&s.listing.newer_revision.empty()&&s.listing.version<UINT32_MAX&&button("ps_gallery_update","Publish current saved design as an update",{-1,36*scale},!busy&&same_layout&&!studio.is_dirty()&&!studio.source_read_only()&&!studio.design_id().empty())) {
                    s.gallery_update_of=s.listing.revision;s.gallery_update_version=s.listing.version+1;s.share_remix=s.listing.permission=="editable_remix";
                    s.shared_package.clear();s.last_shared_code.clear();s.gallery_visibility=0;s.gallery_title=studio.title();s.gallery_tags.clear();s.gallery_rights=false;
                    std::snprintf(s.creator,sizeof(s.creator),"%s",gallery.creator().c_str());ps_mode(PaintMode::Share,"ps_share_export");
                }
                if(!s.listing.newer_revision.empty()) {
                    ImGui::TextColored(accent,"New version available · applied revision remains pinned");
                    if(gallery.downloaded().revision==s.listing.newer_revision) {
                        const auto &next=gallery.downloaded();const auto &m=next.metadata;
                        const paint_studio::PaintMaterial material{m.roughness,m.metallic,m.clearcoat,m.paint_effect};
                        auto newer=ps_gallery_body(next.preview_path,m.vehicle_layout,material);
                        if(newer.ok()){ImGui::TextDisabled("New revision · verified vehicle body");ImGui::Image(static_cast<ImTextureID>(newer.tex),{240*scale,135*scale});}
                        else {newer=ps_thumbnail(next.preview_path);if(newer.ok()){ImGui::TextDisabled("New revision · verified UV artwork");ImGui::Image(static_cast<ImTextureID>(newer.tex),{200*scale,100*scale});}}
                        if(button("ps_gallery_update_preview","Save newer version to My Designs",{-1,36*scale},same_layout)){
                            s.chosen_revision=gallery.downloaded();s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                        }
                    } else if(button("ps_gallery_update_download","Download newer revision",{-1,36*scale},!busy))gallery.download(s.listing.newer_revision);
                }
                if(!gallery.message().empty())ImGui::TextWrapped("%s",gallery.message().c_str());
                if(button("ps_gallery_back","Back",{-1,42*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::Share) {
                ImGui::TextColored(accent,"SHARE DESIGN");
                const auto local_preview=host_path(studio.user_data_root())/"liveries"/host_path(studio.car_stem())/host_path(studio.design_id())/"preview.png";
                const auto review_pic=ps_gallery_body(host_path_utf8(local_preview),s.layout_hash,studio.base_material());
                if(review_pic.ok()){ImGui::Image(static_cast<ImTextureID>(review_pic.tex),{260*scale,146*scale});ImGui::SameLine();}
                ImGui::BeginGroup();ImGui::Text("Design: %s",studio.title().c_str());ImGui::Text("Vehicle: %s",studio.car_stem().c_str());
                ImGui::TextDisabled("Saved appearance");ImGui::EndGroup();
                if(s.gallery_title.empty())s.gallery_title=studio.title();
                const float share_column=(ImGui::GetContentRegionAvail().x-14*scale)/3;
                if(button("ps_share_title",("Title: "+s.gallery_title).c_str(),{share_column,34*scale})){
                    std::snprintf(s.text,sizeof(s.text),"%s",s.gallery_title.c_str());s.text_target=8;ps_mode(PaintMode::GalleryText,"ps_text_done");
                }
                ImGui::SameLine();if(button("ps_share_tags",s.gallery_tags.empty()?"Add tags":("Tags: "+s.gallery_tags).c_str(),{share_column,34*scale})){
                    std::snprintf(s.text,sizeof(s.text),"%s",s.gallery_tags.c_str());s.text_target=9;ps_mode(PaintMode::GalleryText,"ps_text_done");
                }
                ImGui::SameLine();if(button("ps_share_creator",("Creator: "+std::string(s.creator)).c_str(),{share_column,34*scale})){
                    std::snprintf(s.text,sizeof(s.text),"%s",s.creator);s.text_target=7;ps_mode(PaintMode::GalleryText,"ps_text_done");
                }
                if(!s.gallery_update_of.empty())ImGui::TextWrapped("Publication update · Version %u · Previous %.16s",s.gallery_update_version,s.gallery_update_of.c_str());
                ImGui::TextWrapped("Choose whether recipients may edit the original artwork.");
                const float permission_w=(ImGui::GetContentRegionAvail().x-7*scale)/2;
                if(button("ps_share_baked","Baked only",{permission_w,36*scale},true,!s.share_remix)&&s.share_remix){s.share_remix=false;s.shared_package.clear();s.last_shared_code.clear();}
                ImGui::SameLine();if(button("ps_share_editable","Allow editable remix",{permission_w,36*scale},!studio.source_read_only(),s.share_remix)&&!s.share_remix){s.share_remix=true;s.shared_package.clear();s.last_shared_code.clear();}
                if(button("ps_share_export","Export verified package",{-1,42*scale},s.creator[0]!='\0')) {
                    const std::string dir=studio.user_data_root()+"/liveries/exports";std::error_code ec;std::filesystem::create_directories(host_path(dir),ec);
                    paint_library::ShareMetadata metadata;metadata.title=s.gallery_title;metadata.creator=s.creator;metadata.car_stem=studio.car_stem();metadata.design_id=studio.design_id();metadata.vehicle_layout=s.layout_hash;metadata.permission=s.share_remix?paint_library::Permission::EditableRemix:paint_library::Permission::BakedOnly;
                    std::istringstream tag_stream(s.gallery_tags);std::string tag;while(tag_stream>>tag)metadata.tags.push_back(std::move(tag));
                    metadata.updates_revision=s.gallery_update_of;metadata.version=s.gallery_update_version;
                    for(const auto &design:paint_library::list_local(studio.user_data_root(),studio.car_stem()))if(design.design_id==studio.design_id()){
                        metadata.parent_revision=design.revision;break;
                    }
                    paint_library::SharedRevision result;std::string error;const bool ok=!ec&&paint_library::export_revision(studio.user_data_root(),metadata,dir+"/livery-"+std::to_string(platform_time_us())+".eodlivery",result,error);ps_result(ok,"Share package exported: "+host_path_utf8(host_path(result.package_path).filename()),error.empty()?"Export failed":error);if(ok){s.last_shared_code=result.revision;s.shared_package=result.package_path;}
                }
                if(!s.shared_package.empty()){ImGui::TextUnformatted("Verified share package ready");
                    ImGui::SameLine();if(button("ps_share_folder","Open export folder",{180*scale,25*scale},!ps_desktop_busy()&&overlay_platform_can_pick_file()))
                        ps_launch_desktop(host_path_utf8(host_path(s.shared_package).parent_path()),{},s.shared_package);
                    const auto room_targets=netplay::session().design_share_targets();
                    if(!room_targets.empty()){
                        ImGui::TextWrapped("Gift the verified package to one room player. They choose whether to receive or ignore it. Packages up to 64 MiB are supported.");
                        if(button("ps_local_room_share",s.room_offer_picker?"Cancel room gift":"Gift directly to room player",{-1,36*scale}))s.room_offer_picker=!s.room_offer_picker;
                        if(s.room_offer_picker){
                            if(button("ps_local_room_rights",s.gallery_rights?"Confirmed: I have permission to share this artwork":"Confirm permission to share artwork",{-1,34*scale},true,s.gallery_rights))s.gallery_rights=!s.gallery_rights;
                            for(const auto& target:room_targets){
                                if(button("ps_local_room_target_"+std::to_string(target.id),("Gift to "+target.name).c_str(),{-1,36*scale},s.gallery_rights)){
                                    std::string error;
                                    if(netplay::session().offer_local_design(target,s.last_shared_code,s.shared_package,error)){
                                        ps_show_toast("Gift offered to "+target.name+". Awaiting their acceptance.");s.room_offer_picker=false;
                                    }else ps_show_toast(error.empty()?"Unable to offer room gift.":error);
                                }
                            }
                        }
                    }
                    if(gallery.configured()&&!gallery.creator().empty()&&gallery.creator()==s.creator){
                        if(button("ps_visibility_public","Public",{},true,s.gallery_visibility==0))s.gallery_visibility=0;ImGui::SameLine();
                        if(button("ps_visibility_unlisted","Unlisted",{},true,s.gallery_visibility==1))s.gallery_visibility=1;ImGui::SameLine();
                        if(button("ps_visibility_private","Private",{},true,s.gallery_visibility==2))s.gallery_visibility=2;
                        if(s.gallery_visibility!=2&&button("ps_gallery_rights",s.gallery_rights?"Confirmed: I have permission to share this artwork":"Confirm permission to share artwork",{-1,34*scale},true,s.gallery_rights))s.gallery_rights=!s.gallery_rights;
                        if(button("ps_gallery_publish",s.gallery_visibility==2?"Save private revision online":"Publish to Community",{-1,38*scale},gallery.state()!=paint_gallery::State::Busy&&(s.gallery_visibility==2||s.gallery_rights))) {
                            const char* visibility=s.gallery_visibility==0?"public":s.gallery_visibility==1?"unlisted":"private";
                            if(!gallery.publish(s.shared_package,s.last_shared_code,visibility,s.gallery_rights))ps_show_toast("Unable to start publication. Check your creator account and try again.");
                        }
                        if(gallery.state()==paint_gallery::State::Busy){const float progress=gallery.upload_progress();
                            if(progress>=0.f){ImGui::TextUnformatted(progress>=1.f?"Upload sent · awaiting service receipt":"Transferring verified package");ImGui::ProgressBar(progress,{-1,20*scale});}
                            else ImGui::TextUnformatted("Contacting gallery service...");}
                        else if(gallery.state()==paint_gallery::State::Error)ImGui::TextWrapped("%s",gallery.error().c_str());
                        else if(!gallery.message().empty())ImGui::TextWrapped("%s",gallery.message().c_str());
                    } else if(gallery.configured())ImGui::TextDisabled("Create a creator profile in Community before publishing.");
                }
                if(button("ps_share_cancel","Done / Back",{-1,36*scale}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Import) {
                if(s.cached_selection){heading("SHARED DESIGN",25.f);ImGui::Separator();ImGui::Text("%s  /  %s",s.chosen_revision.metadata.title.c_str(),s.chosen_revision.metadata.creator.c_str());ImGui::TextUnformatted(s.chosen_revision.metadata.permission==paint_library::Permission::EditableRemix?"Editable remix permitted":"Baked appearance only");ImGui::Text("Revision: %.20s",s.chosen_revision.revision.c_str());
                    if(button("ps_import_confirm","Save to My Designs",{-1,40*scale})){paint_library::DesignSummary result;std::string error;if(paint_library::import_revision(studio.user_data_root(),s.chosen_revision,studio.car_stem(),s.layout_hash,result,error)){ps_show_toast("Saved to My Designs");s.cached_selection=false;ps_switch_tab(studio,PaintTab::Library);}else ps_show_toast(error);}
                } else if([](const std::string &path){auto ext=host_path_utf8(host_path(path).extension());for(char &ch:ext)ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));return ext==".eodlivery";}(s.import_path)) {
                    heading("VERIFY SHARE PACKAGE",25.f);ImGui::Separator();ImGui::TextWrapped("%s",s.import_path.c_str());ImGui::TextWrapped("Validate the local package and show its revision, compatibility and creator permissions before importing.");
                    if(button("ps_import_confirm","Verify package",{-1,40*scale})){std::string error;if(paint_library::cache_local_revision(studio.user_data_root(),s.import_path,s.chosen_revision,error))s.cached_selection=true;else ps_show_toast(error);}
                } else {
                    heading("IMPORT ARTWORK",26.f);ImGui::Separator();ImGui::TextWrapped("%s",host_path_utf8(host_path(s.import_path).filename()).c_str());
                    const auto pic=ps_thumbnail(s.import_path);
                    if(pic.ok()) {
                        // Draw a checker pattern beneath the PNG so transparent pixels remain visible.
                        const float iw=std::min(ImGui::GetContentRegionAvail().x*.48f,165.f*scale*pic.aspect),ih=iw/pic.aspect;
                        const ImVec2 pos=ImGui::GetCursorScreenPos();auto *draw=ImGui::GetWindowDrawList();
                        const float cell=10.f*scale;
                        for(int y=0;y*cell<ih;++y)for(int x=0;x*cell<iw;++x)
                            draw->AddRectFilled({pos.x+x*cell,pos.y+y*cell},{pos.x+std::min(iw,(x+1)*cell),pos.y+std::min(ih,(y+1)*cell)},(x+y)%2?IM_COL32(89,94,104,255):IM_COL32(56,60,69,255));
                        ImGui::Image(static_cast<ImTextureID>(pic.tex),{iw,ih});
                    } else ImGui::TextDisabled("PNG cannot be decoded. Select another image.");
                    ImGui::Separator();ImGui::TextWrapped("UV artwork target: %s",s.import_part.empty()?"All paintable artwork":s.import_part.c_str());
                    const auto parts=studio.paintable_parts();
                    if(button("ps_import_target","Cycle target panel",{},!parts.empty())){
                        const auto next=std::find(parts.begin(),parts.end(),s.import_part);
                        s.import_part=s.import_part.empty()?parts.front():next!=parts.end()&&std::next(next)!=parts.end()?*std::next(next):std::string{};
                    }ImGui::SameLine();if(button("ps_import_target_all","All UV artwork",{},!s.import_part.empty()))s.import_part.clear();
                    const bool editable=pic.ok()&&!studio.source_read_only();
                    const float import_w=(ImGui::GetContentRegionAvail().x-7*scale)/2;
                    if(button("ps_import_confirm","Import UV artwork",{import_w,40*scale},editable)){if(studio.import_png(s.import_path,s.import_part)){ps_show_toast("Imported editable UV artwork");ps_mode(PaintMode::Browse);}else ps_show_toast("Image or independent panel UV could not be imported");}
                    ImGui::SameLine();if(button("ps_import_decal","Place editable decal",{import_w,40*scale},editable)){
                        if(studio.begin_edit()) {
                            s.u=.5f;s.v=.5f;s.width=.26f;s.height=std::clamp(s.width/pic.aspect,.005f,2.f);s.rotation=0;
                            s.text_placement=false;s.projector_mode=false;s.projector_triangle=UINT32_MAX;s.vinyl_skew=0;s.transform_flip=false;s.mirror=false;s.mirror_mode=0;s.last_transform_u=-1;s.projector_valid=true;
                            const auto id=studio.add_stripe_or_decal(s.import_path,s.u,s.v,s.width,s.height,0,0xFFFFFFFFu,false);
                            if(id){s.selected_layer=id;s.tab=PaintTab::Vinyl;ps_mode(PaintMode::LayerEdit,"ps_transform_apply");}
                            else{studio.cancel_edit();ps_show_toast("Decal import failed");}
                        }
                    }
                }
                if(button("ps_import_cancel","Cancel",{-1,40*scale}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Commands) {
                heading("PAINT SHOP COMMANDS",25.f);ImGui::Separator();
                if(button("ps_save","Save & Apply",{-1,40*scale})&&ps_save_current(studio))ps_mode(PaintMode::Browse);
                if(button("ps_save_draft","Save Draft",{-1,40*scale})){ps_result(studio.save_draft(),"Draft saved","Draft failed");ps_mode(PaintMode::Browse);}
                if(button("ps_command_undo","Undo",{-1,40*scale},studio.can_undo())){studio.undo();ps_mode(PaintMode::Browse);}
                if(button("ps_command_redo","Redo",{-1,40*scale},studio.can_redo())){studio.redo();ps_mode(PaintMode::Browse);}
                if(button("ps_command_cancel","Keep editing",{-1,40*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::Camera) {
                at(24,12);heading("CAMERA ADJUST",22.f);
                at(24,64);ImGui::TextDisabled("The placement transaction is suspended. Preserve selected artwork and return when done.");
                at(24,96);
                constexpr int quick[]={0,1,2,5};
                for(int i=0;i<4;++i){if(i)ImGui::SameLine();const auto preset=static_cast<paint_studio::CameraPreset>(quick[i]);
                    if(button("ps_camera_quick_"+std::to_string(quick[i]),paint_studio::camera_preset_name(preset),{120*px,48*px},true,studio.active_preset()==preset))studio.set_camera_preset(preset,false);
                }
                ImGui::SameLine();if(button("ps_camera_quick_reset","Reset view",{173*px,48*px}))studio.set_camera_preset(studio.active_preset(),false);
                ImGui::SameLine();if(button("ps_camera_done","Done",{122*px,48*px}))ps_mode(s.camera_return_mode,s.camera_return_focus.c_str());
                ImGui::SameLine();if(button("ps_camera_cancel","Restore camera",{180*px,48*px}))ps_cancel(studio);
                if(window("##PaintCameraFlyout",w-322*px,170*px,286*px,490*px)){
                    at(10,20);ImGui::TextDisabled("CAMERA PRESETS");
                    for(int i=0;i<static_cast<int>(paint_studio::CameraPreset::Count);++i){const auto preset=static_cast<paint_studio::CameraPreset>(i);
                        at(10,48+i*49);if(button("ps_camera_"+std::to_string(i),paint_studio::camera_preset_name(preset),{266*px,44*px},true,studio.active_preset()==preset))studio.set_camera_preset(preset,false);
                    }
                    at(10,391);if(button("ps_camera_pan",s.camera_pan?"Pan mode":"Orbit mode",{266*px,44*px},true,s.camera_pan))s.camera_pan=!s.camera_pan;
                    at(10,440);if(button("ps_camera_reset","Reset camera",{266*px,44*px}))studio.set_camera_preset(studio.active_preset(),false);
                }ImGui::End();

            }
        }ImGui::End();
    }
    // Unified direct mouse/reticle surface interaction. The raycaster receives screen-normalised coordinates.
    const bool surface=ps_mouse_allowed()&&!modal&&!io.WantCaptureMouse&&g_my>=stage_top&&g_my<dock_y;
    const bool click_started=lmb&&!s.previous_lmb;
    if(!modal&&s.mode==PaintMode::Color&&s.color_sampling){
        if(!s.last_input_pad&&surface){s.pointer_x=g_mx/w;s.pointer_y=g_my/h;}
        const auto hit=studio.update_pointer(s.pointer_x,s.pointer_y,static_cast<float>(w)/h);
        if(!studio.hud_hidden()){
            const ImVec2 c{s.pointer_x*w,s.pointer_y*h};
            const auto col=hit.hit?IM_COL32(255,174,66,255):IM_COL32(237,88,55,255);
            dl->AddCircle(c,14*scale,col,32,2*scale);
            dl->AddLine({c.x-20*scale,c.y},{c.x+20*scale,c.y},col,2*scale);
            dl->AddLine({c.x,c.y-20*scale},{c.x,c.y+20*scale},col,2*scale);
        }
        if(sample_accept||(!s.last_input_pad&&surface&&click_started)){
            if(hit.hit){s.candidate=studio.eyedropper_at_uv(hit.uv[0],hit.uv[1])|255u;ps_sync_hex();s.color_sampling=false;s.focus="ps_custom_apply";}
            else ps_show_toast("Choose a paintable surface");
        }
    }
    if(!modal&&(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)) {
        using namespace paint_studio::projection;
        const bool manipulating=s.mode==PaintMode::LayerEdit||s.anchor_locked;
        if(!lmb)s.transform_handle=0;
        if(manipulating&&s.projector_mode&&s.projector_triangle!=UINT32_MAX){
            Frame anchor;
            if(frame(studio.mesh_triangles(),s.projector_triangle,s.u,s.v,anchor)){
                const auto cam=studio.get_camera_basis();
                const float tan_half=std::tan(cam.fov_deg*.00872664626f),aspect=float(w)/h;
                auto screen=[&](V3 p,ImVec2& out){const auto delta=sub(p,vec(cam.eye));const float z=dot(delta,vec(cam.forward));if(z<.001f)return false;
                    out={(.5f+.5f*dot(delta,vec(cam.right))/(z*tan_half*aspect))*w,(.5f-.5f*dot(delta,vec(cam.up))/(z*tan_half))*h};return std::isfinite(out.x)&&std::isfinite(out.y);};
                const float c=std::cos(s.rotation*.01745329252f),sn=std::sin(s.rotation*.01745329252f),r=studio.projector_model_scale();
                const auto right=add(mul(anchor.right,c),mul(anchor.down,sn)),down=add(mul(anchor.right,-sn),mul(anchor.down,c));
                auto point=[&](float x,float y){return add(anchor.anchor,add(mul(right,(x+s.vinyl_skew*y)*r*s.width),mul(down,y*r*s.height)));};
                ImVec2 handles[6];bool valid=screen(anchor.anchor,handles[0])&&screen(point(-.5f,-.5f),handles[1])&&screen(point(.5f,-.5f),handles[2])&&screen(point(.5f,.5f),handles[3])&&screen(point(-.5f,.5f),handles[4])&&screen(point(0,-.75f),handles[5]);
                if(valid){
                    const auto col=IM_COL32(255,175,67,255);
                    const float inset=studio.hud_hidden()?0.f:235*scale;
                    dl->PushClipRect({inset,stage_top},{w-inset,dock_y},true);
                    for(int i=1;i<=4;++i){dl->AddLine(handles[i],handles[i==4?1:i+1],col,2*scale);dl->AddRectFilled({handles[i].x-5*scale,handles[i].y-5*scale},{handles[i].x+5*scale,handles[i].y+5*scale},col);}
                    dl->AddCircle(handles[0],7*scale,col,24,2*scale);dl->AddLine({(handles[1].x+handles[2].x)*.5f,(handles[1].y+handles[2].y)*.5f},handles[5],col,2*scale);dl->AddCircle(handles[5],7*scale,col,24,2*scale);
                    dl->PopClipRect();
                    const float mx=g_mx-handles[0].x,my=g_my-handles[0].y;
                    if(surface&&click_started&&!s.last_input_pad){float best=12*scale;for(int i=0;i<6;++i){const float distance=std::hypot(g_mx-handles[i].x,g_my-handles[i].y);if(distance<best){best=distance;s.transform_handle=i+1;}}
                        if(s.transform_handle){s.drag_start_width=s.width;s.drag_start_height=s.height;s.drag_start_rotation=s.rotation;s.drag_start_distance=std::max(1.f,std::hypot(mx,my));s.drag_start_angle=std::atan2(my,mx);}}
                    if(lmb&&s.transform_handle>=2&&s.transform_handle<=5){const float ratio=std::hypot(mx,my)/s.drag_start_distance;
                        s.width=std::clamp(s.drag_start_width*ratio,.01f,1.f);s.height=std::clamp(s.drag_start_height*ratio,.01f,1.f);}
                    else if(lmb&&s.transform_handle==6){s.rotation=std::remainder(s.drag_start_rotation+(std::atan2(my,mx)-s.drag_start_angle)*57.2957795f,360.f);}
                }
            }
        }
        if(!s.last_input_pad&&surface&&s.transform_handle<=1&&(!manipulating||lmb)) {
            s.pointer_x=g_mx/w;s.pointer_y=g_my/h;
            const auto hit=studio.update_pointer(s.pointer_x,s.pointer_y,static_cast<float>(w)/h);
            if(hit.hit){s.position_valid=true;s.u=hit.uv[0];s.v=hit.uv[1];s.projector_triangle=hit.tri_idx;}else if(click_started)s.position_valid=false;
            if(click_started&&hit.hit&&s.mode==PaintMode::Placement){s.anchor_locked=true;s.focus="ps_stamp_vinyl";}
        }
    if(!studio.hud_hidden()) {
            const ImVec2 c{s.pointer_x*w,s.pointer_y*h};const auto col=s.position_valid?IM_COL32(255,175,67,255):IM_COL32(237,88,55,255);
            dl->AddCircle(c,15*scale,col,32,2*scale);dl->AddLine({c.x-23*scale,c.y},{c.x+23*scale,c.y},col,2*scale);dl->AddLine({c.x,c.y-23*scale},{c.x,c.y+23*scale},col,2*scale);
        }
    }
    if(!direct_garage&&!modal&&s.tab==PaintTab::Tools&&s.mode==PaintMode::Browse){
        if(s.last_input_pad){s.pointer_x=std::clamp(s.pointer_x+lx*dt*.5f,0.f,1.f);s.pointer_y=std::clamp(s.pointer_y+ly*dt*.5f,stage_top/h,dock_y/h);}
        else if(surface){s.pointer_x=g_mx/w;s.pointer_y=g_my/h;}
        paint_studio::RayHit hit;
        if(s.uv_split){const float px=s.pointer_x*w,py=s.pointer_y*h;
            if(px>=s.uv_min.x&&px<=s.uv_max.x&&py>=s.uv_min.y&&py<=s.uv_max.y){hit.hit=true;hit.uv[0]=(px-s.uv_min.x)/(s.uv_max.x-s.uv_min.x);hit.uv[1]=(py-s.uv_min.y)/(s.uv_max.y-s.uv_min.y);}
        }else hit=studio.update_pointer(s.pointer_x,s.pointer_y,static_cast<float>(w)/h);
        const bool drawing=s.scalar_id.empty()&&(s.last_input_pad?rt>.2f:lmb&&(surface||s.drawing));
        if(!studio.hud_hidden())dl->AddCircle({s.pointer_x*w,s.pointer_y*h},std::clamp(studio.brush_size_px()*.4f,5.f,70.f)*scale,hit.hit?IM_COL32(255,174,66,255):IM_COL32(237,88,55,255),32,2*scale);
        if(drawing&&hit.hit&&!s.fill_preview){
            if(s.tool==PaintTool::Brush||s.tool==PaintTool::Eraser) {
                if(!s.drawing&&studio.begin_edit()){s.drawing=true;s.stroke_has_hit=false;}
                if(s.drawing){
                    const bool jump=!s.stroke_has_hit||s.stroke_part!=hit.part_name||std::abs(hit.uv[0]-s.stroke_u)>.25f||std::abs(hit.uv[1]-s.stroke_v)>.25f;
                    if(jump){s.stroke_u=hit.uv[0];s.stroke_v=hit.uv[1];s.stroke_x=s.pointer_x;s.stroke_y=s.pointer_y;}
                    if(s.tool==PaintTool::Brush){
                        if(s.uv_split)studio.paint_uv_stroke(s.stroke_u,s.stroke_v,hit.uv[0],hit.uv[1],s.art_color,studio.brush_size_px(),studio.brush_hardness(),studio.brush_opacity(),studio.symmetry());
                        else studio.paint_screen_stroke(s.stroke_x,s.stroke_y,s.pointer_x,s.pointer_y,static_cast<float>(w)/h,s.art_color,studio.brush_size_px(),studio.brush_hardness(),studio.brush_opacity(),studio.symmetry());
                    } else if(s.selected_layer)studio.erase_layer_uv_stroke(s.selected_layer,s.stroke_u,s.stroke_v,hit.uv[0],hit.uv[1],studio.brush_size_px(),studio.brush_hardness(),studio.brush_opacity(),studio.symmetry());
                    else studio.erase_uv_stroke(s.stroke_u,s.stroke_v,hit.uv[0],hit.uv[1],studio.brush_size_px(),studio.brush_hardness(),studio.brush_opacity(),studio.symmetry());
                    s.stroke_u=hit.uv[0];s.stroke_v=hit.uv[1];s.stroke_x=s.pointer_x;s.stroke_y=s.pointer_y;s.stroke_has_hit=true;s.stroke_part=hit.part_name;
                }
            }else if(!s.drawing){if(s.tool==PaintTool::Fill){if(!hit.part_name.empty())s.fill_part=hit.part_name;else ps_show_toast("Panel picking requires the 3D surface.");}else s.art_color=studio.eyedropper_at_uv(hit.uv[0],hit.uv[1]);s.drawing=true;}
        }
        if(!hit.hit)s.stroke_has_hit=false;
        if(!drawing&&s.drawing){if(s.tool==PaintTool::Brush||s.tool==PaintTool::Eraser)studio.commit_edit();s.drawing=false;}
    }
    const bool camera_surface=s.mode==PaintMode::Camera&&ps_mouse_allowed()&&!io.WantCaptureMouse&&g_my>=stage_top&&g_my<dock_y;
    if((!modal&&surface)||camera_surface){if(rmb){studio.orbit_camera(dx*.006f,dy*.005f);}else if(mmb){studio.pan_camera(-dx*.004f,dy*.004f);}if(s.wheel_delta!=0)studio.zoom_camera(-s.wheel_delta*.55f);}
    s.previous_lmb=lmb;s.wheel_delta=0;s.select_id.clear();
    if(window("##PaintShopFooter",0,h-footer_h,w,footer_h)){
        using Hint=std::pair<const char*,const char*>;
        std::vector<Hint> hints;
        if(s.last_input_pad){
            if(!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact)hints={{"LS","Adjust"},{"D-pad","Fine"},{"X","Exact value"},{"A","Commit"},{"B","Cancel"}};
            else if(s.mode==PaintMode::Camera)hints={{"RS","Orbit"},{"LT/RT","Zoom"},{"D-pad","View preset"},{"A","Done"},{"B","Restore camera"}};
            else if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)hints={{"LS","Move"},{"D-pad","Fine adjust"},{"LT/RT","Scale"},{"RS","Rotate"},{"A","Commit"},{"B","Cancel"}};
            else if(s.mode==PaintMode::Color&&s.color_sampling)hints={{"LS","Aim at paint"},{"D-pad","Fine"},{"A","Sample"},{"B","Cancel eyedropper"}};
            else if(s.mode==PaintMode::Color)hints={{"LS","Hue / saturation"},{"D-pad","Fine"},{"LT/RT","Value"},{"A","Done"},{"B","Cancel"}};
            else if(modal)hints={{"D-pad","Navigate"},{"A","Select"},{"B","Cancel"}};
            else if(direct_garage)hints={{"D-pad","Navigate"},{"A","Open"},{"B","Return"},{"Y","Camera"},{"RS","Orbit"}};
            else if(library_page)hints={{"D-pad","Browse"},{"A","View design"},{"LB/RB","Tab"},{"B","Back"}};
            else hints={{"D-pad","Navigate"},{"A","Apply"},{"B","Back"},{"LB/RB","Tab"},{"RS","Orbit"},{"LT/RT","Zoom"},{"Y","Camera"},{"Menu","Commands"}};
        }else{
            if(!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact)hints={{"← / →","Fine adjust"},{"Enter","Commit"},{"Esc","Cancel"}};
            else if(s.mode==PaintMode::Camera)hints={{"RMB","Orbit"},{"Wheel","Zoom"},{"Enter","Done"},{"Esc","Restore camera"}};
            else if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)hints={{"LMB","Surface"},{"[ / ]","Rotate"},{"Enter","Commit"},{"Esc","Cancel"}};
            else if(s.mode==PaintMode::Color&&s.color_sampling)hints={{"LMB","Sample paint"},{"Esc","Cancel eyedropper"}};
            else if(s.mode==PaintMode::Color)hints={{"Drag","Hue / saturation"},{"HEX","Exact color"},{"Enter","Apply"},{"Esc","Cancel"}};
            else if(modal)hints={{"Click / Tab","Navigate"},{"Enter","Confirm"},{"Esc","Cancel"}};
            else if(library_page)hints={{"LMB","Browse"},{"Q/E","Tab"},{"Esc","Back"}};
            else hints={{"LMB","Select"},{"Q/E","Tab"},{"RMB","Orbit"},{"Wheel","Zoom"},{"Ctrl+S","Save"},{"Ctrl+Z","Undo"},{"Esc","Back"}};
        }
        auto *draw=ImGui::GetWindowDrawList();const auto pos=ImGui::GetWindowPos();
        const float text_size=18*px,y=pos.y+20*px,badge_h=24*px;
        float x=30*px;
        for(const auto &hint:hints){
            const auto key_size=font->CalcTextSizeA(text_size,FLT_MAX,0,hint.first);
            const auto label_size=font->CalcTextSizeA(text_size,FLT_MAX,0,hint.second);
            const float badge_w=key_size.x+11*px;
            if(x+badge_w+label_size.x+40*px>w-168*px)break;
            const ImVec2 a{pos.x+x,y},b{a.x+badge_w,a.y+badge_h};
            draw->AddRectFilled(a,b,IM_COL32(34,41,50,255),4*px);
            draw->AddRect(a,b,IM_COL32(105,114,124,255),4*px);
            draw->AddText(font,text_size,{a.x+5*px,a.y+3*px},IM_COL32(237,240,242,255),hint.first);
            draw->AddText(font,text_size,{b.x+7*px,a.y+3*px},IM_COL32(223,228,232,255),hint.second);
            x+=badge_w+label_size.x+30*px;
        }
        const char *device=s.last_input_pad?"CONTROLLER":"KEYBOARD / MOUSE";
        const auto device_size=font->CalcTextSizeA(17*px,FLT_MAX,0,device);
        draw->AddText(font,17*px,{w-device_size.x-26*px,y+4*px},IM_COL32(179,188,196,255),device);
    }ImGui::End();
    if(!s.toast_msg.empty()&&platform_time_us()<s.toast_until_us){const auto size=ImGui::CalcTextSize(s.toast_msg.c_str());const ImVec2 a{w-size.x-32*scale,stage_top+16*scale},b{w-12*scale,a.y+size.y+20*scale};dl->AddRectFilled(a,b,IM_COL32(26,36,28,247),4*scale);dl->AddRect(a,b,IM_COL32(255,177,71,220),4*scale);dl->AddText({a.x+10*scale,a.y+10*scale},IM_COL32_WHITE,s.toast_msg.c_str());}
    ImGui::PopStyleColor(16);ImGui::PopStyleVar(9);io.FontGlobalScale=prev_scale;ImGui::PopFont();
    if(mode_at_layout==s.mode&&tab_at_layout==s.tab&&page_at_layout==native_garage::page()){
        s.controls=widgets;
        if(std::none_of(s.controls.begin(),s.controls.end(),[&](const auto& item){return item.enabled&&item.id==s.focus;})){for(const auto& item:s.controls){if(item.enabled){s.focus=item.id;break;}}}
    }else s.controls.clear();
    const auto audit=[&](const char *id,std::string value){widgets.push_back({id,std::move(value),"status",0,0,0,0,false,false});};
    const auto audit_mode=[](PaintMode mode) -> const char* {
        switch(mode) {
        case PaintMode::Browse:return "browse";case PaintMode::Color:return "color";case PaintMode::Hex:return "hex";
        case PaintMode::Placement:return "placement";case PaintMode::LayerEdit:return "layer_edit";case PaintMode::Text:return "text";
        case PaintMode::Exit:return "exit";case PaintMode::Replace:return "replace";case PaintMode::Import:return "import";
        case PaintMode::FileBrowser:return "file_browser";case PaintMode::SaveAs:return "save_as";case PaintMode::Commands:return "commands";
        case PaintMode::Camera:return "camera";case PaintMode::ConfirmPart:return "confirm_part";case PaintMode::LayerName:return "layer_name";
        case PaintMode::Share:return "share";case PaintMode::External:return "external";case PaintMode::GalleryDetail:return "gallery_detail";
        case PaintMode::GalleryText:return "gallery_text";case PaintMode::PartTarget:return "part_target";case PaintMode::ScalarExact:return "scalar_exact";case PaintMode::Saving:return "saving";
        }
        return "unknown";
    };
    const bool stable=mode_at_layout==s.mode&&tab_at_layout==s.tab&&page_at_layout==native_garage::page();
    // While layout changes, do not advertise stale enabled widgets to the replay driver.
    for(auto &widget:widgets){
        if(!stable)widget.enabled=false;
        if(clipped_widgets.contains(widget.id)){widget.w=0;widget.h=0;}
    }
    audit("ps_diag_mode",audit_mode(s.mode));audit("ps_diag_tab",kPaintTabLabels[static_cast<int>(s.tab)]);
    audit("ps_diag_device",s.last_input_pad?"controller":s.keyboard_nav?"keyboard":"mouse");
    audit("ps_diag_focus",s.focus);audit("ps_diag_layout",stable?"stable":"transition");
    audit("ps_diag_library",s.library_page==0?"local":s.library_page==1?"shared":"community");
    audit("ps_diag_transaction",studio.edit_active()?"editing":studio.is_dirty()?"dirty":s.pending_binding?"pending apply":"clean");
    if(!s.scalar_id.empty())audit("ps_diag_scalar",s.scalar_id);
    if(platform_time_us()<s.toast_until_us)audit("ps_diag_feedback",s.toast_msg);
    publish_ui_tree(direct_garage?(parts?"garage_parts":"garage"):"paint_studio",std::move(widgets));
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

ui_preview::Pic ps_thumbnail(const std::string &path) {
    if(path.empty())return {};
    struct Entry{std::string path;ui_preview::Pic pic;uint64_t last=0;std::filesystem::file_time_type modified{};uintmax_t size=0;};
    static std::vector<Entry> cache;
    const auto now=platform_time_us();
    std::error_code ec;const auto modified=host_path(path);
    const auto stamp=std::filesystem::last_write_time(modified,ec);if(ec)return {};
    const auto file_size=std::filesystem::file_size(modified,ec);if(ec)return {};
    auto existing=std::find_if(cache.begin(),cache.end(),[&](const auto &entry){return entry.path==path;});
    if(existing!=cache.end()&&existing->modified==stamp&&existing->size==file_size){existing->last=now;return existing->pic;}
    uint32_t w=0,h=0;std::vector<uint8_t> rgba;
    if(!paint_png::read_png_rgba(path,w,h,rgba))return {};
    if(w>1024||h>1024){
        const auto scale=1024.f/std::max(w,h);const uint32_t nw=std::max(1u,static_cast<uint32_t>(w*scale)),nh=std::max(1u,static_cast<uint32_t>(h*scale));
        std::vector<uint8_t> reduced(static_cast<size_t>(nw)*nh*4);
        for(uint32_t y=0;y<nh;++y)for(uint32_t x=0;x<nw;++x)std::memcpy(reduced.data()+(static_cast<size_t>(y)*nw+x)*4,rgba.data()+(static_cast<size_t>(y*h/nh)*w+x*w/nw)*4,4);
        rgba=std::move(reduced);w=nw;h=nh;
    }
    std::vector<uint32_t> pixels(static_cast<size_t>(w)*h);
    std::memcpy(pixels.data(),rgba.data(),rgba.size());
    // Bounded texture slots. At most three library cards and one modal preview are drawn per frame.
    ui_preview::Pic pic;pic.aspect=static_cast<float>(w)/h;
    if(cache.size()<24&&existing==cache.end()) {
        pic.tex=add_texture(w,h,pixels.data());
        cache.push_back({path,pic,now,stamp,file_size});
    } else {
        auto it=existing!=cache.end()?existing:std::min_element(cache.begin(),cache.end(),[](const auto &a,const auto &b){return a.last<b.last;});
        pic.tex=it->pic.tex;
        {std::lock_guard<std::mutex> lk(g_tex_mtx);auto &t=g_tex[pic.tex-1];t.w=w;t.h=h;t.px=std::move(pixels);++t.gen;}
        *it={path,pic,now,stamp,file_size};
    }
    return pic;
}
ui_preview::Pic ps_external_current(const Studio &studio) {
    static uint32_t id=0;static uint64_t updated=0;static ui_preview::Pic pic;
    const auto now=platform_time_us();if(now-updated<150000&&pic.ok())return pic;
    uint32_t w=0,h=0;std::vector<uint8_t> rgba;
    if(!studio.external_current_preview(w,h,rgba))return {};
    std::vector<uint32_t> pixels(static_cast<size_t>(w)*h);std::memcpy(pixels.data(),rgba.data(),rgba.size());
    if(!id)id=add_texture(w,h,pixels.data());else{std::lock_guard<std::mutex>lk(g_tex_mtx);auto&t=g_tex[id-1];t.w=w;t.h=h;t.px=std::move(pixels);++t.gen;}
    pic.tex=id;pic.aspect=static_cast<float>(w)/h;updated=now;return pic;
}

ui_preview::Pic ps_gallery_body(const std::string &path,const std::string &layout,const paint_studio::PaintMaterial &material) {
    auto &studio=Studio::instance();
    if(path.empty()||layout!=g_ps_ui.layout_hash||studio.mesh_triangles().empty())return {};
    struct Entry{std::string key;uint32_t id;uint64_t last;};static std::vector<Entry> entries;
    std::error_code ec;const auto stamp=std::filesystem::last_write_time(host_path(path),ec);
    if(ec)return {};
    const auto key=path+layout+std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(stamp.time_since_epoch()).count());
    const auto now=platform_time_us();uint32_t id=0;
    auto found=std::find_if(entries.begin(),entries.end(),[&](const Entry &entry){return entry.key==key;});
    if(found!=entries.end()){found->last=now;id=found->id;}
    else {
        uint32_t w=0,h=0;std::vector<uint8_t> pixels;std::vector<uint32_t> body;
        if(!paint_png::read_png_rgba(path,w,h,pixels)||!native_garage::render_design_preview(pixels,w,h,material,480,270,body))return {};
        if(entries.size()<8){id=add_texture(480,270,body.data());entries.push_back({key,id,now});}
        else{
            auto oldest=std::min_element(entries.begin(),entries.end(),[](const Entry &a,const Entry &b){return a.last<b.last;});id=oldest->id;
            {std::lock_guard<std::mutex>lk(g_tex_mtx);auto&t=g_tex[id-1];t.w=480;t.h=270;t.px=std::move(body);++t.gen;}
            *oldest={key,id,now};
        }
    }
    ui_preview::Pic result;result.tex=id;result.aspect=480.f/270;return result;
}
void ps_draw_body_preview(int w,int h,ImDrawList *dl) {
    auto &studio=Studio::instance();
    static uint32_t texture_id=0;
    static uint32_t blur_texture_id=0;
    static uint64_t last_update=0;
    static int last_w=0,last_h=0;
    static std::string last_stem;
    static bool valid=false;
    const int width=std::min(w,1440),height=std::max(1,static_cast<int>(static_cast<float>(h)*width/w));
    const auto now=platform_time_us();
    if(now-last_update>=65000||last_w!=width||last_h!=height||last_stem!=Studio::instance().car_stem()) {
        std::vector<uint32_t> pixels;
        valid=native_garage::render_body_preview(width,height,pixels)&&pixels.size()==static_cast<size_t>(width)*height;
        if(valid){
            // Compute a fast 1/4-res 2-pass separable box blur so frosted glass panels
            // blur the actual live 3D garage car/bay behind them in native preview mode.
            const int bw=std::max(32,width/4),bh=std::max(18,height/4);
            std::vector<uint32_t> ds(size_t(bw)*bh);
            for(int y=0;y<bh;++y){
                const int sy=std::min(height-1,(y*height)/bh);
                for(int x=0;x<bw;++x){
                    const int sx=std::min(width-1,(x*width)/bw);
                    ds[size_t(y)*bw+x]=pixels[size_t(sy)*width+sx];
                }
            }
            std::vector<uint32_t> tmp(size_t(bw)*bh),blurred(size_t(bw)*bh);
            constexpr int kR=4;
            for(int pass=0;pass<2;++pass){
                const auto &in=pass?blurred:ds;
                for(int y=0;y<bh;++y){
                    for(int x=0;x<bw;++x){
                        uint32_t r=0,g=0,b=0,c=0;
                        for(int dx=-kR;dx<=kR;++dx){
                            const int xx=std::clamp(x+dx,0,bw-1);
                            const uint32_t p=in[size_t(y)*bw+xx];
                            r+=p&0xFFu;g+=(p>>8)&0xFFu;b+=(p>>16)&0xFFu;++c;
                        }
                        tmp[size_t(y)*bw+x]=0xFF000000u|((b/c)<<16)|((g/c)<<8)|(r/c);
                    }
                }
                for(int y=0;y<bh;++y){
                    for(int x=0;x<bw;++x){
                        uint32_t r=0,g=0,b=0,c=0;
                        for(int dy=-kR;dy<=kR;++dy){
                            const int yy=std::clamp(y+dy,0,bh-1);
                            const uint32_t p=tmp[size_t(yy)*bw+x];
                            r+=p&0xFFu;g+=(p>>8)&0xFFu;b+=(p>>16)&0xFFu;++c;
                        }
                        blurred[size_t(y)*bw+x]=0xFF000000u|((b/c)<<16)|((g/c)<<8)|(r/c);
                    }
                }
            }
            if(!blur_texture_id)blur_texture_id=add_texture(bw,bh,blurred.data());
            else{std::lock_guard<std::mutex>lk(g_tex_mtx);auto&t=g_tex[blur_texture_id-1];t.w=bw;t.h=bh;t.px=std::move(blurred);++t.gen;}
            if(!texture_id)texture_id=add_texture(width,height,pixels.data());
            else{std::lock_guard<std::mutex>lk(g_tex_mtx);auto&t=g_tex[texture_id-1];t.w=width;t.h=height;t.px=std::move(pixels);++t.gen;}
        }
        last_update=now;last_w=width;last_h=height;last_stem=Studio::instance().car_stem();
    }
    dl->AddRectFilled({0,0},{static_cast<float>(w),static_cast<float>(h)},IM_COL32(22,24,29,255));
    g_ps_stage_texture=valid?texture_id:0;
    g_ps_stage_blur_texture=valid?blur_texture_id:0;
    if(valid&&texture_id)dl->AddImage(static_cast<ImTextureID>(texture_id),{0,0},{static_cast<float>(w),static_cast<float>(h)});
    const float px=std::min(w/1920.f,h/1080.f);
    const bool garage=native_garage::is_active()&&native_garage::page()!=native_garage::Page::PaintShop;
    if(!garage&&g_ps_ui.tab==PaintTab::Base&&g_ps_ui.mode==PaintMode::Browse)return;
    std::string tag;
    if(!valid)tag="Vehicle preview unavailable";
    else if(garage){tag=studio.car_stem();std::transform(tag.begin(),tag.end(),tag.begin(),[](unsigned char c){return static_cast<char>(std::toupper(c));});tag+="  ·  Current vehicle";}
    else if(g_ps_ui.mode==PaintMode::Color)tag="Custom color  ·  Candidate only";
    else if(studio.applied_comparison())tag="Applied appearance · Comparison";
    else {
        const char *light=studio.preview_lighting()==paint_studio::PreviewLighting::Night?"Night":
            studio.preview_lighting()==paint_studio::PreviewLighting::Neutral?"Neutral":
            studio.preview_lighting()==paint_studio::PreviewLighting::Daylight?"Daylight":"Garage light";
        tag=(g_ps_ui.paint_target.empty()?"Body panels":g_ps_ui.paint_target)+std::string("  ·  ")+light;
    }
    auto *body_font=g_font_paint_body?g_font_paint_body:g_font_main;
    if(body_font&&(garage||g_ps_ui.tab==PaintTab::Base||g_ps_ui.tab==PaintTab::Finish||g_ps_ui.tab==PaintTab::Presets||g_ps_ui.tab==PaintTab::Files)){
        const float size=18*px;
        const auto ts=body_font->CalcTextSizeA(size,FLT_MAX,0,tag.c_str());
        const ImVec2 a{32*px,g_ps_ui.last_top_bar_bottom+18*px},b{a.x+std::max(250*px,ts.x+28*px),a.y+46*px};
        dl->AddRectFilled(a,b,IM_COL32(23,27,33,235),3*px);
        dl->AddRect(a,b,IM_COL32(62,69,79,255),3*px);
        dl->AddText(body_font,size,{a.x+13*px,a.y+13*px},IM_COL32(228,232,235,255),tag.c_str());
    }
}

void ps_draw_uv_preview(int w,int h,float top,float bottom,ImDrawList *dl) {
    static uint32_t tex=0,body_tex=0;
    static uint64_t next_update=0;
    auto &studio=Studio::instance();auto &s=g_ps_ui;
    const float uv_w=w*.5f-24.f,uv_h=bottom-top-36.f;
    const float aspect=static_cast<float>(studio.width())/std::max(1u,studio.height());
    const float fit_w=std::min(uv_w,uv_h*aspect),fit_h=fit_w/aspect;
    s.uv_min={12.f+(uv_w-fit_w)*.5f,top+26.f+(uv_h-fit_h)*.5f};s.uv_max={s.uv_min.x+fit_w,s.uv_min.y+fit_h};
    const int tw=std::min(768u,studio.width()),th=std::max(1,static_cast<int>(tw/aspect));
    const int bw=std::max(1,std::min(768,static_cast<int>(w*.5f))),bh=std::max(1,static_cast<int>(bw*(bottom-top)/(w*.5f)));
    const auto now=platform_time_us();
    auto upload=[&](uint32_t &id,int width,int height,std::vector<uint32_t> pixels){if(!id)id=add_texture(width,height,pixels.data());else{std::lock_guard<std::mutex>lk(g_tex_mtx);auto &t=g_tex[id-1];t.w=width;t.h=height;t.px=std::move(pixels);++t.gen;}};
    if(now>=next_update) {
        const auto &rgba=studio.canvas_rgba();
        if(rgba.size()==static_cast<size_t>(studio.width())*studio.height()*4){std::vector<uint32_t> pixels(static_cast<size_t>(tw)*th);for(int y=0;y<th;++y)for(int x=0;x<tw;++x){const auto idx=(static_cast<size_t>(y)*studio.height()/th*studio.width()+static_cast<size_t>(x)*studio.width()/tw)*4;pixels[static_cast<size_t>(y)*tw+x]=IM_COL32(rgba[idx],rgba[idx+1],rgba[idx+2],rgba[idx+3]);}upload(tex,tw,th,std::move(pixels));}
        std::vector<uint32_t> body;if(native_garage::render_body_preview(bw,bh,body)&&body.size()==static_cast<size_t>(bw)*bh)upload(body_tex,bw,bh,std::move(body));
        next_update=now+65000;
    }
    dl->AddRectFilled({0,top},{static_cast<float>(w),bottom},IM_COL32(33,37,43,255));
    if(tex)dl->AddImage(static_cast<ImTextureID>(tex),s.uv_min,s.uv_max);
    if(body_tex)dl->AddImage(static_cast<ImTextureID>(body_tex),{w*.5f,top},{static_cast<float>(w),bottom});
    dl->AddLine({w*.5f,top},{w*.5f,bottom},IM_COL32(114,121,130,255),2.f);
    if(s.uv_guides){dl->PushClipRect(s.uv_min,s.uv_max,true);const auto &triangles=studio.mesh_triangles();const size_t stride=std::max<size_t>(1,(triangles.size()+1999)/2000);for(size_t index=0;index<triangles.size();index+=stride){const auto &triangle=triangles[index];for(int i=0;i<3;++i){const int j=(i+1)%3;dl->AddLine({s.uv_min.x+triangle.uv[i][0]*fit_w,s.uv_min.y+triangle.uv[i][1]*fit_h},{s.uv_min.x+triangle.uv[j][0]*fit_w,s.uv_min.y+triangle.uv[j][1]*fit_h},IM_COL32(244,245,245,100),.8f);}}dl->PopClipRect();}
    dl->AddText({16.f,top+8.f},IM_COL32_WHITE,"UV · paintable texture");dl->AddText({w*.5f+16.f,top+8.f},IM_COL32_WHITE,"3D body preview");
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
    static const char *body_paths[] = {
#ifdef _WIN32
        "C:\\Windows\\Fonts\\segoeui.ttf", "C:\\Windows\\Fonts\\arial.ttf",
#else
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
#endif
    };
    for(const char *path:body_paths){
        FILE *file=std::fopen(path,"rb");
        if(!file)continue;
        std::fclose(file);
        ImFontConfig cfg;cfg.OversampleH=2;cfg.OversampleV=2;
        static const ImWchar ranges[]={0x20,0xff,0x2022,0x2026,0x2190,0x2193,0};
        g_font_paint_body=io.Fonts->AddFontFromFileTTF(path,64.f,&cfg,ranges);
        if(g_font_paint_body)break;
    }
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
    if (fx.open_paint_shop && !paint_studio::Studio::instance().is_open()) {
        std::string error;
        if (!native_garage::open_from_menu(fx.garage_request, error)) {
            if(g_menu)g_menu->set_status(error.empty() ? "Unable to open Garage" : error);
        }else if(!paint_studio::Studio::instance().is_open()){
            // A validated Career request queued the original retail transition.
            open_menu(false);
        }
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
        // Developer UI acceptance runs must exercise the same native hub as the
        // player while SDL stays windowless and audio devices stay disabled.
        const char *headless_ui = std::getenv("EOD_HEADLESS_UI");
        if (headless && headless[0] == '1' && !(headless_ui && headless_ui[0] == '1')) return;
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
    if (native_garage::is_active() && !native_garage::uses_compatibility_scene()) return true;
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
        if(!ps_mouse_allowed())return true;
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
        if(Studio::instance().is_open()&&!ps_mouse_allowed())return;
        ImGui::GetIO().AddInputCharacter(c);
        return;
    }
    if (g_open) g_chars.push_back(c);
}
void overlay_paste(const char *utf8) {
    if (!utf8) return;
    if (g_context && Studio::instance().is_open()) { if(ps_mouse_allowed())ImGui::GetIO().AddInputCharactersUTF8(utf8); return; }
    if (g_open) g_paste.append(utf8, strnlen(utf8, 256));
}
std::string overlay_copy_text() {
    if (Studio::instance().is_open()) return g_ps_ui.mode==PaintMode::External?g_ps_ui.external_path:g_ps_ui.last_shared_code;
    return g_open && g_menu ? g_menu->copy_text() : std::string();
}
void overlay_mouse_move(float x, float y) {
    if(Studio::instance().is_open()&&!ps_mouse_allowed())return;
    if (g_context && (eod::editor::is_open() || paint_studio::Studio::instance().is_open())) ImGui::GetIO().AddMousePosEvent(x, y);
    if (x == g_mx && y == g_my) return;
    g_mx = x;
    g_my = y;
    g_mouse_moved = true;
}
void overlay_mouse_button(bool down) {
    if(Studio::instance().is_open()&&!ps_mouse_allowed())return;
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
    if(Studio::instance().is_open()&&!ps_mouse_allowed())return;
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
    if(Studio::instance().is_open()&&!ps_mouse_allowed())return;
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
    native_garage::tick();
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
        if (overlay_platform_picked_file(picked)) {
            if (g_paint_picker.pending) {
                const auto request=std::move(g_paint_picker);
                g_paint_picker={};
                auto &studio=Studio::instance();
                const bool same=studio.is_open()&&studio.vehicle_id()==request.vehicle&&studio.garage_slot()==request.slot;
                if(!picked.empty()&&same&&request.kind==OverlayFilePickKind::Artwork&&g_ps_ui.mode==PaintMode::FileBrowser){
                    auto ext=host_path_utf8(host_path(picked).extension());
                    for(char &ch:ext)ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
                    if(ext==".png"||ext==".eodlivery"){g_ps_ui.import_path=picked;g_ps_ui.cached_selection=false;ps_mode(PaintMode::Import,"ps_import_confirm");}
                    else ps_show_toast("Choose PNG artwork or an EOD livery package.");
                } else if(!picked.empty()&&same&&request.kind==OverlayFilePickKind::Editor&&
                          g_ps_ui.mode==PaintMode::External&&g_ps_ui.external_path==request.working_path) {
                    g_ps_ui.external_editor=picked;
                    ps_launch_desktop(request.working_path,picked,request.working_path);
                }
            } else if (!picked.empty()) {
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
    } else if (g_open && g_import_state != 1 && !paint_studio::Studio::instance().is_open()) {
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
    if (!paint_studio_open && g_ps_ui.was_open) {g_ps_ui.was_open=false;g_release_wait=true;}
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
        if (g_ui_screen == "paint_studio" || g_ui_screen == "garage" || g_ui_screen == "garage_parts") {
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
__attribute__((weak)) bool overlay_platform_pick_file(OverlayFilePickKind) { return false; }
__attribute__((weak)) bool overlay_platform_picked_file(std::string &) { return false; }
__attribute__((weak)) bool overlay_platform_display(int *, int *) { return false; }
__attribute__((weak)) std::string overlay_platform_mods_root() { return g_game_root + "/mods"; }
#endif
