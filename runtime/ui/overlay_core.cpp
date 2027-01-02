#include "../core/original_menus.h"
#include "../../src/play_stats.h"
#include "../../src/added_car_files.h"
#include "../../src/mod_tracks.h"
#include "../../src/career_saves.h"
#include "../../src/online_career_state.h"
#include "online_career_hud.h"
#include "../../src/hle_career.h"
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
#include <bit>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <deque>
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
#include "paint_ui_surfaces.h"
#include "paint_ui_kit.h"
#include "paint_ui_icons.h"
#include "paint_ui_samples.h"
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
#include "results_screen.h"
#include "../mods/mod_library.h"
#include "menu_input.h"
#include "paint_place_view.h"
#include "paint_shop_input.h"
#include "paint_shop_reference_cards.h"
#include "paint_shop_desktop.h"
#include "paint_gallery_preferences.h"
#include "../../src/paint_png.h"
#include "../platform/pad_script.h"
#include "ui_art.h"
#include "ui_preview.h"
#include "../../src/menu_car.h"
#include "play_ui.h"
#include "dares_page.h"
#include "menu_screens.h"
#include "online_screens.h"
#include "race_screens.h"
#include "page_kit.h"
#include "../../src/race_results.h"
#include "../../src/extras.h"
#include "setup_screen.h"
#include "../../src/special_events.h"
#include "workshop_ui.h"
#include "../../src/workshop_service.h"
#include "../../src/career_upgrades.h"
#include "../../src/netplay_modes_sync.h"
#include "../../src/netplay_session.h"
#include "../../src/mutator_hooks.h"
#include "../../src/paint_studio.h"
#include "../../src/updater_service.h"
#include "../../src/paint_sheet.h"
#include "../../src/vinyl_packs.h"
#include "../../src/paint_projection.h"
#include "../../src/paint_library.h"
#include "../../src/paint_gallery_client.h"
#include "../../src/native_garage.h"
#include "../platform/headless_controller.h"
#include "../platform/trigger_driving_map.h"
#include "../../src/native_garage_damage.h"
#include "../../src/session_start.h"
#include "../../src/catalog_cache.h"
#include "../../src/core/engine.h"
#include "../../src/editor/editor_ui.h"
#include "../../src/editor/editor_mcp_bridge.h"
#include "../../src/live_link.h"
#include "../../src/watch_camera.h"
#include "../../src/netplay_referee.h"
#include "../../src/event_contract.h"
#include "../../src/battle_layout.h"
#include "screen_kit.h"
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

#ifndef EOD_VERSION
#define EOD_VERSION "0.1.0"
#endif

namespace {

std::atomic<bool> g_available{false};
std::atomic<bool> g_open{false};
bool g_context;
bool g_published_any;
uint64_t g_last_time;
std::unique_ptr<frontend::Menu> g_menu;
std::unique_ptr<game_frontend::Command> g_resumed_invite;
std::shared_ptr<game_frontend::Network> g_net;
ImFont *g_font_main;
ImFont *g_font_paint_body;
paint_ui::AnimBank g_ps_anim;
uint32_t g_ps_enamel_texture=0;
uint32_t g_ps_material_texture=0;
uint32_t g_ps_parts_texture=0;
std::string g_ps_last_focus_sfx;

// Paint regions with a texture of their own, kept apart from the body's panels.
struct PaintPartTarget { paint_studio::CarPart part; const char *target, *id, *label; };
constexpr PaintPartTarget kPaintPartTargets[] = {
    {paint_studio::CarPart::FrontBumper, "@front_bumper", "ps_target_front_bumper", "Front bumper"},
    {paint_studio::CarPart::RearBumper, "@rear_bumper", "ps_target_rear_bumper", "Rear bumper"},
    {paint_studio::CarPart::Rims, "@rims", "ps_target_rims", "Rims"},
    {paint_studio::CarPart::Interior, "@interior", "ps_target_interior", "Interior"},
};
const PaintPartTarget *ps_part_target(const std::string &target) {
    for (const auto &part : kPaintPartTargets) if (target == part.target) return &part;
    return nullptr;
}
const char *ps_surface_label(paint_studio::PaintSurface surface) {
    return kPaintPartTargets[surface == paint_studio::PaintSurface::RearBumper ? 1 : 0].label;
}
std::string ps_clean_panel_name(const std::string &raw) {
    if (raw.empty()) return "Whole body";
    if (const auto *part = ps_part_target(raw)) return part->label;
    std::string name = raw;
    const size_t colon = name.rfind(':');
    if (colon != std::string::npos) name = name.substr(colon + 1);
    const size_t slash=name.find_last_of("/\\");
    if(slash!=std::string::npos)name=name.substr(slash+1);
    const size_t dot = name.rfind('.');
    if (dot != std::string::npos) name = name.substr(0, dot);
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (lower == "courier" || lower == "body" || lower == "main" || lower.starts_with("car")) return "Body";
    std::replace(name.begin(),name.end(),'_',' ');
    if (!name.empty()) name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    return name;
}

uint32_t add_texture(int w, int h, const uint32_t *rgba);

template<size_t N>
uint32_t ps_ensure_ui_texture(uint32_t &texture, const uint8_t (&png)[N]) {
    if (texture) return texture;
    const std::vector<uint8_t> png_bytes(png, png + N);
    std::vector<uint32_t> packed;
    int cw = 0, ch = 0;
    if (ui_preview::decode_png(png_bytes, cw, ch, packed) &&
        cw > 0 && ch > 0 && packed.size() == size_t(cw) * size_t(ch)) {
        texture = add_texture(cw, ch, packed.data());
    }
    return texture;
}

// File names as a player reads them: "slant_stripe" is "Slant stripe".
std::string shown_name(std::string name) {
    std::replace(name.begin(), name.end(), '_', ' ');
    if (!name.empty()) name[0] = char(std::toupper(static_cast<unsigned char>(name[0])));
    return name;
}
std::string shown_car(const std::string &stem) { const auto title = added_car::title(stem); return title.empty() ? shown_name(stem) : title; }
// A design the player never named is told apart by its car and when it was made (the end of its id, in microseconds).
std::string shown_design(const paint_library::DesignSummary &design) {
    if (design.title != "Untitled Design") return design.title;
    const auto at = design.design_id.rfind('_');
    const time_t made = at == std::string::npos ? 0 : time_t(std::strtoll(design.design_id.c_str() + at + 1, nullptr, 10) / 1000000);
    const std::tm *when = made > 0 ? std::localtime(&made) : nullptr;
    char text[32];
    if (!when || !std::strftime(text, sizeof text, "%b %d, %H:%M", when)) return shown_car(design.car_stem);
    return shown_car(design.car_stem) + ", " + text;
}

menu_input::PadEdges g_pads[4];
frontend::Repeater g_rep_x, g_rep_y, g_rep_page;
frontend::Glyphs g_glyphs = frontend::Glyphs::PlayStation;
bool g_release_keys_only;
bool g_release_wait;  // the game stays neutral until the closing buttons are released

// queued keyboard / mouse input (EE thread only: platform pump and overlay_frame share it)
struct KeyEvent { int vk; bool down; };
std::vector<KeyEvent> g_keys;
std::vector<unsigned> g_chars;
std::string g_paste;
float g_mx = -1, g_my = -1, g_wheel;
bool g_mouse_moved, g_click, g_mouse_down;
race_screens::Area g_status_retry_rect{};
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
    int palette_page=0, swatch_page=0;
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
    uint64_t repeat_at = 0, repeat_began = 0;
    bool suppress_preview = false;
    bool previous_lmb = false, drawing = false, wait_brush_release = false, drag_camera = false;
    bool anchor_locked = false;
    float aim_x = .5f, aim_y = .5f;  // where on screen the artwork being placed sits
    bool pad_aiming = false;  // the controller has put its crosshairs somewhere in this edit
    bool pending_binding = false;
    bool save_apply = false, save_exit = false;
    uint32_t opened_vehicle = 0;
    int opened_slot = -1;
    std::string last_shared_code;
    std::string layout_hash;
    std::string paint_target;
    bool draft_asked = false;
    bool part_preview = false;
    uint32_t part_candidate = 0;
    paint_studio::FinishKind part_candidate_finish = paint_studio::FinishKind::Solid;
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
    float panel_width=0,panel_height=0,fitted_width=0,fitted_height=0,upright_rotation=0;
    bool upright_flip=false;  // the panel under the artwork is drawn mirrored
    bool open_place_settings=false;  // asked for by a click: opens with the next frame's layout
    float place_base=0;       // width that counts as 100%
    uint32_t upright_triangle=UINT32_MAX;
    int side_followed=0;
    uint64_t side_follow_until=0;  // new artwork rides along while the camera swings to another side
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
    // The layer being edited lies on the unfolded car: u and v are its place there, and
    // width and height are lengths as fractions of the car's.
    bool sheet = false;
    bool sheet_copy = false;
    float sheet_grab_u = 0, sheet_grab_v = 0, sheet_start_u = 0, sheet_start_v = 0;
    int vinyl_shelf = -1, vinyl_page = 0;  // -1: basic shapes
    size_t vinyl_part = 0;
    bool vinyl_shelves_open = false;
    paint_studio::TextStyle text_style{};
    uint32_t text_fill = 0xFFFFFFFFu;
    int selected_shape = 0;
    float u=.5f, v=.5f, width=.22f, height=.22f, rotation=0;
    bool mirror = false;
    float opacity = 1;
    std::string scalar_id, scalar_restore_id, scalar_exact_id;
    float scalar_carry = 0, scalar_initial = 0, scalar_restore_value = 0, scalar_exact_value = 0, scalar_value = 0, scalar_lo = 0, scalar_hi = 1;
    std::string scalar_label;
    bool scalar_transaction = false, scalar_replace = false;
    PaintMode scalar_return_mode=PaintMode::Browse;
    std::string pending_preset, pending_design, pending_stem, delete_armed;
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
void ps_draw_uv_preview(int w,int h,float top,float bottom,ImDrawList *dl);
// Outside Career there is no car standing in a garage: the menu's own 3D model takes its place.
bool ps_model_stage() { return !native_garage::live_owner() && !native_garage::uses_compatibility_scene() && menu_model::available(); }
bool ps_flat_only() { return !native_garage::live_owner() && !native_garage::uses_compatibility_scene() && !menu_model::available(); }
void ps_draw_model(int w, int h, ImDrawList *dl);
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

uint32_t ps_vinyl_thumb(int index) {
    static uint32_t textures[std::size(kPaintShapes)]{};
    if (textures[index]) return textures[index];
    constexpr int side=96;
    std::vector<uint32_t> pixels(side*side);
    for(int y=0;y<side;++y)for(int x=0;x<side;++x) {
        const float alpha=paint_studio::procedural_shape_coverage(kPaintShapes[index].shape,
                            (x+.5f)/side-.5f,(y+.5f)/side-.5f);
        pixels[y*side+x]=IM_COL32(255,255,255,int(alpha*255.f+.5f));
    }
    textures[index]=add_texture(side,side,pixels.data());
    return textures[index];
}

void ps_show_toast(const std::string &message) {
    g_ps_ui.toast_msg = message;
    g_ps_ui.toast_until_us = platform_time_us() + 4000000ull;
}
void ps_launch_desktop(const std::string &path,const std::string &editor,const std::string &session) {
    if(ps_desktop_busy())return;
    if(!overlay_platform_can_pick_file()){ps_show_toast("This needs the game window");return;}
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
// What the player is aiming with stays selected while it cannot be pressed yet.
bool ps_keeps_focus() {
    return (g_ps_ui.mode==PaintMode::Placement&&g_ps_ui.focus=="ps_stamp_vinyl")||(g_ps_ui.mode==PaintMode::LayerEdit&&g_ps_ui.focus=="ps_transform_apply");
}
// Artwork on the car itself has the screen to itself (paint_place_view.h). A flat sheet keeps the side panels.
bool ps_placing() { return (g_ps_ui.mode==PaintMode::Placement||g_ps_ui.mode==PaintMode::LayerEdit)&&(g_ps_ui.projector_mode||g_ps_ui.sheet)&&!g_ps_ui.uv_split&&!ps_flat_only()&&!Studio::instance().hud_hidden(); }
const char *ps_place_commit() { return g_ps_ui.mode==PaintMode::LayerEdit?"ps_transform_apply":"ps_stamp_vinyl"; }
bool ps_on_car() { return g_ps_ui.focus.empty()||g_ps_ui.focus==ps_place_commit(); }  // otherwise All settings is open
// The side of the car in view, as in paint_place::kSides and CameraPreset from Left on.
int ps_side(const Studio &studio) {
    const auto camera=studio.capture_camera();
    const float yaw=std::remainder(camera.target[0],6.2831853f),pitch=camera.target[1];
    if(pitch>.56f)return 4;
    if(std::abs(yaw)<.8f)return pitch>.26f?5:2;
    return std::abs(yaw)>2.35f?3:yaw>0?0:1;
}
void ps_look_at_side(Studio &studio,int side) {
    studio.set_camera_preset(static_cast<paint_studio::CameraPreset>(1+(side+6)%6));
    if(side%6>=4)studio.zoom_camera(studio.model_radius()*(side%6==4?.9f:.55f));  // seen from above the car is long: keep it clear of the tiles
    g_ps_ui.side_followed=(side+6)%6;
    if(g_ps_ui.mode==PaintMode::Placement)g_ps_ui.side_follow_until=platform_time_us()+700000;
    g_ps_ui.focus=ps_place_commit();
    play(frontend::Sound::Move);
}
// Artwork follows the pointer but stays on the car (Studio::aim_artwork).
bool ps_aim(Studio &studio, float aspect) {
    auto &s = g_ps_ui;
    const auto hit = studio.aim_artwork(s.pointer_x, s.pointer_y, aspect, s.projector_mode ? s.height : 0.f);
    s.pointer_x = studio.pointer_x();
    s.pointer_y = studio.pointer_y();
    if (!hit.hit) return false;
    s.u = hit.uv[0], s.v = hit.uv[1], s.projector_triangle = hit.tri_idx;
    s.aim_x = hit.screen[0], s.aim_y = hit.screen[1];
    return s.position_valid = true;
}
// How far down the screen the middle of the roof is, looking from above: the highest part of the car.
float ps_roof_height(const Studio &studio, float aspect) {
    std::array<std::pair<float,float>,24> seen;  // screen y, height on the car
    size_t count=0;
    float top=-1e9f;
    for(size_t n=0;n<seen.size();++n) {
        const float y=.15f+.02f*float(n);
        if(const auto hit=studio.raycast_screen(.5f,y,aspect);hit.hit){seen[count++]={y,hit.pos[1]};top=std::max(top,hit.pos[1]);}
    }
    float sum=0,near_top=0;
    for(size_t n=0;n<count;++n)if(seen[n].second>top-.06f*studio.model_radius()){sum+=seen[n].first;++near_top;}
    return near_top?sum/near_top:.5f;
}
void ps_mode(PaintMode mode, const char *focus = "") {
    if((mode==PaintMode::Placement||mode==PaintMode::LayerEdit)&&g_ps_ui.mode!=PaintMode::Camera&&g_ps_ui.mode!=PaintMode::ScalarExact){g_ps_ui.pad_aiming=false;g_ps_ui.place_base=0;g_ps_ui.upright_triangle=UINT32_MAX;}
    g_ps_ui.mode = mode;
    if(mode==PaintMode::Browse||mode==PaintMode::Placement)g_ps_ui.sheet=false;
    if(mode!=PaintMode::GalleryDetail){g_ps_ui.friend_offer_picker=false;g_ps_ui.friend_share_rights=false;}
    if(mode!=PaintMode::Color)g_ps_ui.color_sampling=false;
    const bool typing = mode==PaintMode::Hex || mode==PaintMode::Text || mode==PaintMode::SaveAs ||
        mode==PaintMode::LayerName || mode==PaintMode::GalleryText || mode==PaintMode::ScalarExact;
    g_ps_ui.focus = typing && g_ps_ui.last_input_pad ? "ps_key_0" : focus;
    g_ps_ui.controls.clear();
    g_ps_ui.select_id.clear();
}
// Opens a layer for moving, turning and sizing. The caller has begun the edit.
void ps_edit_layer(const paint_studio::Layer &layer) {
    auto &s=g_ps_ui;
    s.selected_layer=layer.id;s.u=layer.uv_x;s.v=layer.uv_y;s.width=layer.uv_w;s.height=layer.uv_h;s.rotation=layer.rot_deg;s.mirror=layer.mirror_id!=0;s.mirror_mode=s.mirror?(layer.mirror_readable?1:2):0;
    s.transform_flip=layer.flip_x;s.projector_valid=true;s.last_transform_u=-1;s.projector_triangle=layer.projector_triangle;s.projector_mode=layer.projector_triangle!=UINT32_MAX;
    s.projector_depth=layer.projector_depth;s.projector_angle=layer.projector_angle;s.vinyl_skew=layer.skew;s.text_placement=layer.kind=="text";
    ps_mode(PaintMode::LayerEdit,"ps_transform_apply");
    s.sheet=layer.sheet;s.vinyl_part=0;s.transform_handle=0;
    if(s.sheet){s.upright_rotation=std::round(s.rotation/90)*90;s.upright_flip=false;s.aspect_locked=true;}
}
// A library vinyl goes straight to where it belongs on the car, ready to adjust.
void ps_add_vinyl(Studio &studio,const vinyl::Item &item) {
    if(!studio.begin_edit())return;
    const auto id=studio.add_vinyl(item,item.placement.mirror);
    const auto layers=studio.layers();
    const auto layer=std::find_if(layers.begin(),layers.end(),[&](const auto &l){return l.id==id;});
    if(!id||layer==layers.end()){studio.cancel_edit();ps_show_toast("This vinyl could not be added to this car");return;}
    const int seen=ps_side(studio);
    if(item.placement.stretch)studio.set_camera_preset(paint_studio::CameraPreset::Hero34);
    else if(layer->uv_x>.3f&&layer->uv_x<.7f)ps_look_at_side(studio,layer->uv_y<.4f?5:4);
    else if(!layer->mirror_id||seen>1)ps_look_at_side(studio,layer->uv_x>.5f?1:0);
    ps_edit_layer(*layer);
}
const vinyl::Item *ps_m3_gtr() { return vinyl::Packs::instance().find(".GENERIC_HEROCAR"); }
bool ps_apply_preset(Studio &studio,const std::string &preset,bool add=false) {
    if(preset!="m3_gtr")return studio.apply_racing_preset(preset,add);
    const auto *wrap=ps_m3_gtr();
    if(!wrap)return false;
    const paint_studio::Studio::Batch one_repaint(studio);
    const bool inside=studio.edit_active();
    if(!inside&&!studio.begin_edit())return false;
    const bool ok=(add||studio.apply_racing_preset(preset))&&studio.add_vinyl(*wrap,false)!=0;
    if(!inside){if(ok)studio.commit_edit();else studio.cancel_edit();}
    return ok;
}
// Which way the hand moves artwork: over a mirrored copy, sideways is the other way round.
float ps_sheet_way(float u) { const auto &s=g_ps_ui;return s.mirror&&std::abs(u-(1-s.u))<std::abs(u-s.u)?-1.f:1.f; }
// Moves artwork on the unfolded car the way a stick or arrow points on the screen.
void ps_sheet_move(Studio &studio,float x,float y,float distance,float aspect) {
    auto &s=g_ps_ui;
    const float length_in=std::hypot(x,y);
    if(length_in<1e-4f)return;
    float u0,v0,u1,v1,sign=1,at_x=.5f,at_y=.5f;
    if(!studio.screen_from_sheet(s.u,s.v,aspect,at_x,at_y)||at_x<.05f||at_x>.95f||at_y<.05f||at_y>.95f)
        if(!s.mirror||!studio.screen_from_sheet(1-s.u,s.v,aspect,at_x,at_y))at_x=at_y=.5f;
    if(!studio.sheet_from_screen(at_x,at_y,aspect,u0,v0)){at_x=at_y=.5f;if(!studio.sheet_from_screen(at_x,at_y,aspect,u0,v0))return;}
    const float dx=x/length_in*.012f/aspect,dy=y/length_in*.012f;
    if(!studio.sheet_from_screen(at_x+dx,at_y+dy,aspect,u1,v1)||std::hypot(u1-u0,v1-v0)>.1f){sign=-1;if(!studio.sheet_from_screen(at_x-dx,at_y-dy,aspect,u1,v1))return;}
    const auto &car=studio.sheet_layout();
    const float du=(u1-u0)*car.width*sign,dv=(v1-v0)*car.height*sign,length=std::hypot(du,dv);
    if(length<1e-6f)return;
    s.u=std::clamp(s.u+du/length*distance*car.body_length/car.width*ps_sheet_way(u0),0.f,1.f);
    s.v=std::clamp(s.v+dv/length*distance*car.body_length/car.height,0.f,1.f);
}
uint32_t ps_picture_texture(const std::shared_ptr<const vinyl::Image> &picture) {
    std::vector<uint32_t> pixels(size_t(picture->width)*picture->height);
    std::memcpy(pixels.data(),picture->rgba.data(),pixels.size()*4);
    return add_texture(int(picture->width),int(picture->height),pixels.data());
}
uint32_t ps_library_thumb(uint32_t index) {
    static std::unordered_map<std::string,uint32_t> textures;
    auto &packs=vinyl::Packs::instance();
    auto &texture=textures[packs.items()[index].id];
    if(!texture)if(const auto picture=packs.thumbnail(index))texture=ps_picture_texture(picture);
    return texture;
}
// Shelves with something on them, basic shapes first.
std::vector<int> ps_vinyl_shelves() {
    std::vector<int> out{-1};
    for(int n=0;n<int(vinyl::Category::Count);++n)if(!vinyl::Packs::instance().in(vinyl::Category(n)).empty())out.push_back(n);
    return out;
}
void ps_cancel_preview(Studio &studio) {
    if(g_ps_ui.group_preview||g_ps_ui.fill_preview){studio.cancel_edit();g_ps_ui.group_preview=g_ps_ui.fill_preview=false;}
    if(g_ps_ui.wear_preview){studio.cancel_edit();g_ps_ui.wear_preview=false;g_ps_ui.wear_candidate_id=0;}
    if(g_ps_ui.part_preview){studio.cancel_edit();g_ps_ui.part_preview=false;}
    if (studio.preview_override_active()) studio.set_preview_override(false, studio.color_rgba(), studio.active_finish());
    g_ps_ui.suppress_preview = true;
}
// Bumper and rim paint: previews and commits as one undoable edit, like a body panel.
bool ps_preview_part(Studio &studio,const PaintPartTarget &part,uint32_t rgba,FinishKind finish) {
    auto &s=g_ps_ui;
    if(s.part_preview&&s.part_candidate==rgba&&s.part_candidate_finish==finish)return true;
    if(s.part_preview){studio.cancel_edit();s.part_preview=false;}
    // Already painted this way: an open preview would only lock Save & Apply.
    if(const auto &coat=studio.part_coats()[part.part];coat.painted&&coat.rgba==(rgba|0xFFu)&&(coat.finish==finish||is_unglossed(part.part)))return true;
    if(!studio.begin_edit())return false;
    if(!studio.set_part_coat(part.part,{true,rgba,finish})){studio.cancel_edit();return false;}
    s.part_preview=true;s.part_candidate=rgba;s.part_candidate_finish=finish;return true;
}
FinishKind ps_part_finish(const Studio &studio,const PaintPartTarget &part) {
    const auto &coat=studio.part_coats()[part.part];
    return coat.painted?coat.finish:is_unglossed(part.part)?FinishKind::Solid:studio.active_finish();
}
// The colour currently on the selected region.
uint32_t ps_region_color(const Studio &studio) {
    const auto *part=ps_part_target(g_ps_ui.paint_target);
    return part&&studio.part_coats()[part->part].painted?studio.part_coats()[part->part].rgba:studio.color_rgba();
}
void ps_body_target() { if(ps_part_target(g_ps_ui.paint_target))g_ps_ui.paint_target.clear(); }
// Hovering a look the body already wears is not a preview, and must not be labelled as one.
void ps_preview_body(Studio &studio,uint32_t rgba,FinishKind finish,bool finish_only) {
    const auto body=studio.body_coat();
    const bool worn=body&&body->finish==finish&&(finish_only||body->rgba==(rgba|0xFFu));
    studio.set_preview_override(!worn,rgba,finish,finish_only);
}
void ps_preview_color(Studio &studio,uint32_t rgba) {
    auto &s=g_ps_ui;
    if(const auto *part=ps_part_target(s.paint_target)){
        const auto finish=s.part_preview?s.part_candidate_finish:ps_part_finish(studio,*part);
        ps_preview_part(studio,*part,rgba,finish);return;}
    if(s.paint_target.empty()){ps_preview_body(studio,rgba,studio.active_finish(),false);return;}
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
bool ps_is_bumper(paint_studio::CarPart part) { return !is_unglossed(part); }
// Panels and bumpers that a whole-body colour leaves alone.
std::vector<std::string> ps_separate_areas(const Studio &studio) {
    std::vector<std::string> names;
    const auto body=studio.body_coat();
    for(const auto &part:kPaintPartTargets)
        if(ps_is_bumper(part.part)&&studio.supports_part(part.part)&&!Studio::follows_body(studio.part_coats()[part.part],body))names.push_back(part.label);
    constexpr std::string_view panel="Panel paint: ";
    for(const auto &layer:studio.layers())if(layer.kind=="paint"&&layer.visible&&layer.name.starts_with(panel)){
        const auto name=ps_clean_panel_name(layer.name.substr(panel.size()));
        if(std::find(names.begin(),names.end(),name)==names.end())names.push_back(name);
    }
    return names;
}
// Bumpers still in factory rust on a repainted car, without the player having asked for that.
bool ps_bumpers_missed(const Studio &studio) {
    if(!studio.body_coat())return false;
    for(const auto &part:kPaintPartTargets){const auto &coat=studio.part_coats()[part.part];
        if(ps_is_bumper(part.part)&&studio.supports_part(part.part)&&!coat.painted&&!coat.factory)return true;}
    return false;
}
void ps_paint_body(Studio &studio,uint32_t rgba,FinishKind finish,bool finish_only=false) {
    if(!studio.fill_whole_car(rgba,finish,finish_only)){ps_result(false,"","The base layer is locked. Unlock it in Layers to paint the body.");return;}
    if(!finish_only)ps_note_recent(studio,rgba);
    if(const auto cover=studio.covering_picture();!cover.empty()){
        ps_show_toast("\""+cover+"\" covers the car, so this paint does not show. Hide it in Layers.");return;}
    const auto kept=ps_separate_areas(studio);
    if(!kept.empty()){
        std::string names;
        for(size_t n=0;n<kept.size()&&n<3;++n)names+=(n?", ":"")+kept[n];
        if(kept.size()>3)names+=" and "+std::to_string(kept.size()-3)+" more";
        ps_show_toast("Body painted. Kept its own paint: "+names);
    }else ps_show_toast(studio.body_coat()&&studio.supports_part(paint_studio::CarPart::FrontBumper)?"Body and bumpers painted":"Body painted");
}
void ps_step_history(Studio &studio,bool redo) {
    ps_cancel_preview(studio);
    if(!(redo?studio.redo():studio.undo())){ps_show_toast(redo?"Nothing to redo":"Nothing to undo");play(frontend::Sound::Error);return;}
    std::string what=studio.last_change();
    constexpr std::string_view panel="Panel paint: ";
    if(what.starts_with(panel))what=ps_clean_panel_name(what.substr(panel.size()))+" paint";
    ps_show_toast((redo?"Redid: ":"Undid: ")+what);play(frontend::Sound::Select);
}
void ps_save_draft(Studio &studio) { ps_result(studio.save_draft(),"Draft saved. The car still wears its old paint until Save & Apply","Draft save failed"); }
void ps_apply_part(Studio &studio,const PaintPartTarget &part,uint32_t rgba,FinishKind finish) {
    ps_cancel_preview(studio);
    const bool applied=studio.set_part_coat(part.part,{true,rgba,finish});
    ps_result(applied,std::string(part.label)+" painted","Unable to paint this part");
    if(applied)ps_note_recent(studio,rgba);
}
void ps_apply_color(Studio &studio,uint32_t rgba) {
    auto &s=g_ps_ui;
    if(const auto *part=ps_part_target(s.paint_target)){
        ps_cancel_preview(studio);ps_apply_part(studio,*part,rgba,ps_part_finish(studio,*part));return;}
    if(s.part_preview&&rgba==s.part_candidate){const bool applied=studio.commit_edit();s.part_preview=false;if(applied)ps_note_recent(studio,rgba);return;}
    ps_cancel_preview(studio);
    if(s.paint_target.empty())ps_paint_body(studio,rgba,studio.active_finish());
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
    // A part picked earlier must not swallow a colour meant for the whole car.
    if(tab!=PaintTab::Base&&tab!=PaintTab::Finish)g_ps_ui.paint_target.clear();
    if(tab==PaintTab::Library)g_ps_ui.library_refresh=true;
    if(tab==PaintTab::Vinyl)g_ps_ui.reusable_groups_loaded=false;
    if(tab!=PaintTab::Tools)g_ps_ui.uv_split=false;
    constexpr const char *first[]={"ps_swatch_0","ps_finish_solid","ps_preset_racing_stripes","ps_vinyl_racing_stripe","ps_text_number","","ps_tool_0","ps_file_save",""};
    ps_mode(PaintMode::Browse,first[static_cast<int>(tab)]);
    if(tab==PaintTab::Base) {
        g_ps_ui.palette_page=0;g_ps_ui.swatch_page=0;
        for(int i=0;i<36;++i)if(kPaintColors[i]==studio.color_rgba()){g_ps_ui.focus="ps_swatch_"+std::to_string(i);g_ps_ui.swatch_page=0;break;}
    }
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
    if(native_garage::is_active()&&native_garage::context().origin!=native_garage::Origin::Career&&native_garage::page()==native_garage::Page::PaintShop){
        if(restore_applied&&!studio.reload_applied_design()){
            ps_show_toast("Unable to restore the applied design. Keep editing or retry.");
            return false;
        }
        studio.discard_autosave();
        g_ps_ui.pending_binding=false;g_ps_ui.save_exit=false;
        g_ps_ui.external_watching=false;studio.set_applied_comparison(false);
        native_garage::set_page(native_garage::Page::Garage);
        ps_switch_tab(studio,PaintTab::Base);ps_mode(PaintMode::Browse,"garage_open_paint");
        return true;
    }
    studio.discard_autosave();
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
    if(ps_placing()&&g_ps_ui.scalar_id.empty()&&!ps_on_car()&&g_ps_ui.focus!="ps_transform_cancel"){g_ps_ui.focus=ps_place_commit();play(frontend::Sound::Back);return;}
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
        case CancelScope::Stroke: studio.cancel_edit();g_ps_ui.drawing=false;g_ps_ui.wait_brush_release=true;return;
        case CancelScope::Transform: studio.cancel_edit();break;
        case CancelScope::Placement: if(g_ps_ui.preview_layer)studio.cancel_edit();g_ps_ui.preview_layer=0;break;
        case CancelScope::Hex: ps_mode(PaintMode::Color,"ps_custom_apply");return;
        case CancelScope::External: studio.stop_external_edit();g_ps_ui.external_watching=false;break;
        case CancelScope::Preview: ps_cancel_preview(studio);return;
        case CancelScope::ExitEditor:
            if(native_garage::is_active()&&native_garage::page()==native_garage::Page::Parts){
                native_garage::set_page(native_garage::Page::Garage);ps_mode(PaintMode::Browse,"garage_parts");return;
            }
            if(g_ps_ui.tab==PaintTab::Tools||g_ps_ui.tab==PaintTab::Text){
                const bool tools=g_ps_ui.tab==PaintTab::Tools;
                ps_switch_tab(studio,PaintTab::Vinyl);
                if(tools)g_ps_ui.focus="ps_tab_tools";
                return;
            }
            ps_request_exit(studio);return;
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
    g_ps_ui.candidate = ps_region_color(studio);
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
        ps_body_target();s.opened_vehicle=studio.vehicle_id();s.opened_slot=studio.garage_slot();s.layout_hash=studio.layout_fingerprint();
        s.was_open=true;ps_load_palette_preferences(studio);
        for(int i=0;i<36;++i)if(kPaintColors[i]==studio.color_rgba()){s.focus="ps_swatch_"+std::to_string(i);s.swatch_page=0;break;}
        s.mirror=studio.symmetry();s.art_color=studio.color_rgba();
        if(studio.source_read_only())s.tab=PaintTab::Files;
        HostPadState initial{};if(ps_input_port()>=0)overlay_platform_pad(ps_input_port(),&initial);s.previous_pad=initial.buttons;
        if(native_garage::is_active()&&native_garage::page()==native_garage::Page::Garage)s.focus="garage_open_paint";
        else if(s.focus.empty()&&s.tab==PaintTab::Base){s.focus="ps_swatch_0";s.suppress_preview=true;}
    }
    if(native_garage::is_active()&&native_garage::page()!=native_garage::Page::PaintShop)s.draft_asked=false;
    else if(!s.draft_asked&&s.mode==PaintMode::Browse){
        s.draft_asked=true;
        if(!studio.is_dirty()&&!studio.source_read_only()&&studio.has_draft())ps_mode(PaintMode::DraftFound,"ps_draft_continue");
    }
    studio.autosave(platform_time_us(),s.mode==PaintMode::Browse&&s.scalar_id.empty()&&!s.drawing&&!g_mouse_down&&!s.mouse_btn_ex[1]&&!s.mouse_btn_ex[2]);
    if(s.mode==PaintMode::Saving){
        const auto result=studio.poll_save_apply();
        if(result==Studio::SaveState::Saved){
            if(native_garage::live_owner()){
                std::string error;
                if(!career_save_now(error)){
                    s.pending_binding=true;
                    s.save_exit=false;
                    ps_mode(PaintMode::Browse);
                    ps_show_toast("Paint saved locally. Career save failed. Retry Save & Apply.");
                    return;
                }
            }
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
    vinyl::Packs::instance().open(studio.user_data_root());
    vinyl::Packs::instance().poll();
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
    const float base_scale=std::min(w/1280.f,h/720.f);
    float scale=base_scale;
    // A resting mouse must not light up controls while a controller is in use.
    struct Pointer {ImGuiIO &io;ImVec2 at;~Pointer(){io.MousePos=at;}} pointer{io,io.MousePos};
    if(s.last_input_pad)io.MousePos={-FLT_MAX,-FLT_MAX};
    const float prev_scale=io.FontGlobalScale;
    ImFont *font=g_font_paint_body?g_font_paint_body:(g_font_main?g_font_main:ImGui::GetFont());
    io.FontGlobalScale=18.f*(scale/1.5f)/std::max(1.f,font->FontSize);
    ImGui::PushFont(font);
    const auto accent=ImVec4(1.f,.66f,.30f,1);
    const auto ink=ImVec4(.93f,.94f,.95f,1);
    const auto muted=ImVec4(.64f,.69f,.73f,1);
    // The reference rectangles are measured in pixels on the authored 1920x1080 mockups.
    // Scale them to the live surface. On non-16:9 viewports the content retains
    // the reference aspect rather than stretching typography or hit targets.
    const float base_px=std::min(w/1920.f,h/1080.f);
    float px=base_px;
    // The panels keep their reference layout and are drawn larger, so their words can be read from a sofa.
    constexpr float kPanelZoom=1.35f;
    const auto zoom=[&](float k){
        px=base_px*k;scale=base_scale*k;io.FontGlobalScale=18.f*(scale/1.5f)/std::max(1.f,font->FontSize);
        auto &style=ImGui::GetStyle();
        style.WindowPadding={12*scale,8*scale};style.FramePadding={8*scale,5*scale};style.ItemSpacing={7*scale,6*scale};style.ScrollbarSize=8*scale;
    };
    // The frame around the car (paint_place::View::frame) is measured in units of a 1080-high page.
    const float unit=h/1080.f,footer_h=120*unit,stage_top=130*unit,panel_top=148*unit;
    const uint32_t enamel_tex=ps_ensure_ui_texture(g_ps_enamel_texture,paint_ui_assets::kEnamelPng);
    g_ps_anim.begin_frame(io.DeltaTime);
    const uint32_t materials_tex=ps_ensure_ui_texture(g_ps_material_texture,paint_ui_assets::kMaterialsPng);
    const bool placing=ps_placing();
    const float dock_y=placing?h*.735f:h-footer_h;
    s.last_top_bar_bottom=stage_top;
    const float dx=s.last_mx<0?0:g_mx-s.last_mx,dy=s.last_my<0?0:g_my-s.last_my;
    s.last_mx=g_mx;s.last_my=g_my;
    const bool lmb=ps_mouse_allowed()&&(g_mouse_down||s.mouse_btn_ex[0]);
    const bool rmb=ps_mouse_allowed()&&s.mouse_btn_ex[1],mmb=ps_mouse_allowed()&&s.mouse_btn_ex[2];
    if (std::hypot(dx,dy)>2 || lmb || rmb || mmb || std::abs(s.wheel_delta)>.01f) {s.last_input_pad=false;s.keyboard_nav=false;}
    const float turn=6.5f/h;  // radians per pixel: one drag turns the car the same amount at any resolution
    bool accept=false, sample_accept=false;
    int move_x=0,move_y=0;
    bool focus_next=false,focus_back=false;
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
        constexpr PaintTab visible[]={PaintTab::Base,PaintTab::Finish,PaintTab::Presets,PaintTab::Vinyl,PaintTab::Layers,PaintTab::Files};
        int current=0;
        const auto active=s.tab==PaintTab::Tools||s.tab==PaintTab::Text?PaintTab::Vinyl:s.tab==PaintTab::Library?PaintTab::Files:s.tab;
        constexpr int count=int(std::size(visible));
        for(int i=0;i<count;++i)if(visible[i]==active)current=i;
        ps_switch_tab(studio,visible[(current+delta+count)%count]);
    };
    auto begin_camera=[&] { if(s.scalar_id.empty()&&s.mode!=PaintMode::Camera){s.camera_before=studio.capture_camera();s.camera_pan=false;s.camera_return_mode=s.mode;s.camera_return_focus=s.focus;ps_mode(PaintMode::Camera,"ps_camera_0");} };
    auto commands=[&] { if(s.scalar_id.empty())ps_mode(PaintMode::Commands,"ps_save"); };
    std::string place_action;
    const float turn_way=s.upright_flip?-1.f:1.f;  // clockwise on screen, whichever way the panel is drawn
    auto key_queue=std::move(s.key_queue);s.key_queue.clear();
    for(int vk:key_queue) {
        if(vk==0x1b) {ps_cancel(studio);continue;}
        if(g_ctrl&&vk=='S'&&s.mode==PaintMode::Browse) {ps_save_current(studio);continue;}
        if(g_ctrl&&vk=='Z'&&s.mode==PaintMode::Browse) {ps_step_history(studio,g_shift);continue;}
        if(g_ctrl&&vk=='Y'&&s.mode==PaintMode::Browse) {ps_step_history(studio,true);continue;}
        if(vk=='Q'&&s.mode==PaintMode::Browse) {cycle_tab(-1);continue;}
        if(vk=='E'&&s.mode==PaintMode::Browse) {cycle_tab(1);continue;}
        if(placing&&s.scalar_id.empty()) {
            if(vk=='Q'||vk=='E') {ps_look_at_side(studio,ps_side(studio)+(vk=='Q'?-1:1));continue;}
            if(vk==0x20||(vk==0x09&&ps_on_car())) {s.focus=ps_on_car()?"ps_vinyl_u":ps_place_commit();continue;}
            if(vk==0x21||vk==0x22) {s.width=std::clamp(s.width*(vk==0x21?.96f:1.04f),.01f,1.f);s.height=std::clamp(s.height*(vk==0x21?.96f:1.04f),.01f,1.f);continue;}
            if(vk=='F'||vk=='M') {place_action=vk=='F'?"ps_place_flip":"ps_place_mirror";continue;}
        }
        if(vk=='C'&&(s.mode==PaintMode::Browse||s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)) {begin_camera();continue;}
        if(vk==0x0d) accept=true;
        if(vk==0x09||vk==0x75){focus_next=true;focus_back=g_shift;}
        if(vk==0x25) move_x=-1;
        if(vk==0x27) move_x=1;
        if(vk==0x26) move_y=-1;
        if(vk==0x28) move_y=1;
        if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit) {
            if(vk==0xdb) s.rotation-=turn_way;
            if(vk==0xdd) s.rotation+=turn_way;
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
        const bool aiming=s.scalar_id.empty()&&((s.mode==PaintMode::Browse&&s.tab==PaintTab::Tools)||s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit);
        if(!aiming&&!mx)mx=lx>.5f?1:lx<-.5f?-1:0;
        if(!aiming&&!my)my=ly>.5f?1:ly<-.5f?-1:0;
        const auto now=platform_time_us();
        if(mx!=s.repeat_x||my!=s.repeat_y||((mx||my)&&now>=s.repeat_at)) {
            const bool fresh=mx!=s.repeat_x||my!=s.repeat_y;
            if(fresh)s.repeat_began=now;
            move_x=mx;move_y=my;s.repeat_at=now+(fresh?350000:90000);
            s.repeat_x=mx;s.repeat_y=my;
        }
        if(pressed&PAD_CIRCLE)ps_cancel(studio);
        else if((pressed&PAD_TRIANGLE)&&s.mode==PaintMode::Camera){
            ps_mode(s.camera_return_mode,s.camera_return_focus.c_str());
            pressed &= ~PAD_TRIANGLE;
        }
        else if(pressed&PAD_CROSS)accept=true;
        if(s.mode==PaintMode::Browse&&s.scalar_id.empty()&&!s.drawing) {
            if(!studio.edit_active()&&(pressed&(PAD_L3|PAD_R3)))ps_step_history(studio,!(pressed&PAD_L3));
            if((pressed&PAD_SQUARE)&&s.tab==PaintTab::Vinyl)ps_switch_tab(studio,PaintTab::Tools);
            if(pressed&PAD_L1)cycle_tab(-1);
            if(pressed&PAD_R1)cycle_tab(1);
            if(pressed&PAD_TRIANGLE)begin_camera();
            if(pressed&PAD_START)commands();
            if((pressed&PAD_SQUARE)&&s.tab==PaintTab::Base)ps_color_open(studio);
        }
        if(placing&&s.scalar_id.empty()) {
            if(pressed&(PAD_L1|PAD_R1))ps_look_at_side(studio,ps_side(studio)+(pressed&PAD_L1?-1:1));
            if(pressed&PAD_L3)place_action="ps_place_flip";
            if(pressed&PAD_R3)place_action="ps_place_mirror";
            if(pressed&PAD_SQUARE)pressed|=PAD_SELECT;
        } else if((s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)&&(pressed&PAD_TRIANGLE))begin_camera();
        if((pressed&PAD_SELECT)&&s.scalar_id.empty()) {
            if(s.mode==PaintMode::Browse&&!s.controls.empty()){s.focus=paint_shop_input::next_region(s.controls,s.focus);play(frontend::Sound::Move);}
            else focus_next=true;
        }
        if((pressed&PAD_SQUARE)&&!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact){
            s.scalar_return_mode=s.mode;std::snprintf(s.text,sizeof(s.text),"%.3f",s.scalar_value);ps_mode(PaintMode::ScalarExact,"ps_text_done");
            s.scalar_replace=true;pressed&=~PAD_SQUARE;  // the first digit replaces the old value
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
        const char *commit=s.mode==PaintMode::Placement?"ps_stamp_vinyl":"ps_transform_apply";
        const float widest=s.sheet?2.f:1.f;
        if(s.mode==PaintMode::Placement&&!s.position_valid) {  // new artwork starts on the car, ready to move
            s.pointer_x=s.pointer_y=.5f;
            s.pad_aiming=s.anchor_locked=ps_aim(studio,static_cast<float>(w)/h);
        }
        if(!s.place_base)s.place_base=s.width;
        if(s.open_place_settings){s.focus="ps_vinyl_u";s.open_place_settings=false;}
        if(s.side_follow_until) {
            if(platform_time_us()>s.side_follow_until)s.last_projector_triangle=UINT32_MAX-1;  // the camera has stopped: level the artwork to this view
            if(platform_time_us()>s.side_follow_until||rmb||std::hypot(lx,ly)>.1f||move_x||move_y)s.side_follow_until=0;
            else {s.pointer_x=.5f;s.pointer_y=s.side_followed==4?ps_roof_height(studio,static_cast<float>(w)/h):.5f;ps_aim(studio,static_cast<float>(w)/h);}
        }
        const bool looking=pad.buttons&(placing?PAD_TRIANGLE:PAD_L1);
        // View switches between the car and the settings; touching a stick or trigger
        // also goes back to the car (docs/PAINT_SHOP_INTERACTION_SPEC.md, J05).
        if(s.last_input_pad&&s.scalar_id.empty()) {
            const bool on_car=s.focus.empty()||s.focus==commit;
            if(pressed&PAD_SELECT){s.focus=on_car?"ps_vinyl_u":commit;focus_next=false;}
            else if(std::hypot(lx,ly)>.25f||std::abs(rx)>.25f||lt+rt>.2f)s.focus=commit;
        }
        const bool viewport_focus=s.focus.empty()||s.focus==commit;
        // On the car the D-pad and arrow keys nudge the artwork (Shift: ten times as far).
        const bool nudging=viewport_focus&&s.scalar_id.empty()&&(move_x||move_y)&&(s.last_input_pad||s.anchor_locked||s.mode==PaintMode::LayerEdit);
        const float nudge=nudging?(g_shift?.02f:.002f):0.f;
        if((s.last_input_pad||nudging)&&viewport_focus&&s.scalar_id.empty()) {
            if(looking) {
                studio.orbit_camera(rx*(.35f+.65f*std::abs(rx))*dt*3.f,ry*(.35f+.65f*std::abs(ry))*dt*2.2f);
                studio.zoom_camera((lt-rt)*dt*3);
            } else {
                const float old=s.width;s.width=std::clamp(s.width*std::exp((rt-lt)*dt*.9f),.01f,widest);
                s.height=std::clamp(s.aspect_locked?s.height*s.width/old:s.height*std::exp((rt-lt)*dt*.9f),.01f,widest);
                s.rotation=std::remainder(s.rotation+turn_way*rx*std::abs(rx)*dt*110,360.f);
            }
            // A light touch creeps, a full push crosses the car in about a second, at
            // the same speed in every direction.
            const float tilt=std::hypot(lx,ly),step=tilt*std::min(tilt,1.f)*dt*.85f,aspect=static_cast<float>(w)/h;
            if(s.sheet) {
                if(tilt>0&&!looking)ps_sheet_move(studio,lx,ly,step*.55f,aspect);
                if(nudging)ps_sheet_move(studio,float(move_x),float(move_y),nudge,aspect);
            } else if(s.mode==PaintMode::LayerEdit&&!s.projector_mode) {
                s.u=std::clamp(s.u+lx*dt*.3f+move_x*nudge,0.f,1.f);s.v=std::clamp(s.v+ly*dt*.3f+move_y*nudge,0.f,1.f);
            } else if(s.mode==PaintMode::Placement||tilt>0||nudging||(looking&&s.pad_aiming)) {
                if(!s.pad_aiming&&(s.last_input_pad||s.mode==PaintMode::LayerEdit)) {  // start on the artwork being moved, or in the middle of the car
                    s.pad_aiming=true;s.pointer_x=s.pointer_y=.5f;
                    using namespace paint_studio::projection;Frame anchor;
                    const auto &mesh=studio.mesh_triangles();
                    if(s.mode==PaintMode::LayerEdit&&s.projector_triangle<mesh.size()&&frame(mesh,s.projector_triangle,s.u,s.v,anchor,false,surface_of(mesh[s.projector_triangle]))) {
                        const auto cam=studio.get_camera_basis();const auto away=sub(anchor.anchor,vec(cam.eye));
                        const float z=dot(away,vec(cam.forward)),reach=std::tan(cam.fov_deg*.00872664626f)*z;
                        if(z>.001f&&dot(anchor.normal,away)<0) {
                            s.pointer_x=.5f+.5f*dot(away,vec(cam.right))/(reach*aspect);s.pointer_y=.5f-.5f*dot(away,vec(cam.up))/reach;
                        }
                    }
                }
                const bool whole=placing||studio.hud_hidden();const float left=whole?0.f:390.f*px*kPanelZoom/w,right=whole?1.f:1.f-410.f*px*kPanelZoom/w;
                if(tilt>0||nudging) {
                    const float reach=tilt>0?step/tilt:0.f;
                    s.pointer_x=std::clamp(s.pointer_x+(lx*reach+move_x*nudge)/aspect,left,right);
                    s.pointer_y=std::clamp(s.pointer_y+ly*reach+move_y*nudge,stage_top/h,dock_y/h);
                }
                ps_aim(studio,aspect);
            }
            move_x=move_y=0;
            if(accept&&s.mode==PaintMode::Placement&&!s.position_valid)accept=false;
        }
    } else if(s.mode==PaintMode::Browse||s.mode==PaintMode::Camera) {
        if(s.tab!=PaintTab::Tools||s.mode==PaintMode::Camera)studio.zoom_camera((lt-rt)*dt*3);
        if(s.mode==PaintMode::Camera&&s.camera_pan)studio.pan_camera(rx*dt*2.4f,ry*dt*1.8f);
        else studio.orbit_camera(rx*(.35f+.65f*std::abs(rx))*dt*3.f,ry*(.35f+.65f*std::abs(ry))*dt*2.2f);
    }
    const bool direct_garage=native_garage::is_active() && native_garage::page()!=native_garage::Page::PaintShop;
    // Resolve after keyboard and controller input so the stage and panels change together.
    const bool library_page=!direct_garage&&s.tab==PaintTab::Library&&s.mode==PaintMode::Browse;
    const bool floating_base_slice=!direct_garage&&s.tab==PaintTab::Base&&s.mode==PaintMode::Browse&&!studio.hud_hidden();
    if(native_garage::live_owner()||ps_model_stage()){if(placing)studio.set_stage_viewport(.17f,.72f);else studio.set_stage_viewport(.18f,.74f);}
    else studio.set_stage_viewport(0.f,1.f);
    s.last_right_inset=library_page||studio.hud_hidden()?0.f:408.f*px*kPanelZoom;
    const bool parts=direct_garage && native_garage::page()==native_garage::Page::Parts;
    static paint_shop_reference_cards::PartSelection part_selection;
    static bool finish_properties_open=false;
    const auto garage_parts=parts?native_garage::parts():std::vector<native_garage::PartStatus>{};
    const bool no_parts=parts && paint_shop_reference_cards::categories(garage_parts).empty();
    const bool part_inspection=s.mode==PaintMode::ConfirmPart;
    const auto part_fit=part_inspection?native_garage::inspect_part(s.pending_part):native_garage::PartFit{};
    auto inspect_part=[&](const native_garage::PartStatus &part){
        s.pending_part=part.part_key;s.pending_part_name=part.category+" / "+part.installed;
        s.pending_part_price=part.price;ps_mode(PaintMode::ConfirmPart,"garage_part_cancel");
    };
    int slider_step=0;
    const bool slider_default=!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact&&(pressed&PAD_TRIANGLE);
    if (!s.scalar_id.empty() && s.mode!=PaintMode::ScalarExact) {
        slider_step=move_x;move_x=move_y=0;focus_next=false;
        // Held for a while, the D-pad covers ground faster.
        if((pad.buttons&(PAD_LEFT|PAD_RIGHT))&&platform_time_us()-s.repeat_began>1500000)slider_step*=5;
    }
    if(focus_next&&!s.controls.empty()) {
        auto it=std::find_if(s.controls.begin(),s.controls.end(),[&](const auto &c){return c.id==s.focus;});
        for(size_t idx=0;idx<s.controls.size();++idx){if(focus_back){if(it==s.controls.begin())it=s.controls.end();--it;}
            else if(it==s.controls.end()||++it==s.controls.end())it=s.controls.begin();
            if(it->enabled){s.focus=it->id;break;}}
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
        if(s.focus.empty()&&enabled&&paint_shop_input::region(id)==paint_shop_input::Region::Panel&&s.tab!=PaintTab::Layers)s.focus=id;
        const bool focused=s.focus==id;
        if(focused&&enabled&&(s.last_input_pad||s.keyboard_nav)){
            if(!ImGui::IsItemVisible())ImGui::SetScrollHereY(.5f);
            auto *draw=ImGui::GetWindowDrawList();
            draw->AddRect({mn.x-1*scale,mn.y-1*scale},{mx.x+1*scale,mx.y+1*scale},IM_COL32(255,180,80,42),5*scale,0,3*scale);
            draw->AddRect(mn,mx,IM_COL32(255,180,80,255),4*scale,0,1.6f*scale);
            if(s.scalar_id==id) {  // a held slider is filled and has arrows at both ends
                draw->AddRectFilled(mn,mx,IM_COL32(255,160,50,60),4*scale);
                const float y=(mn.y+mx.y)*.5f,r=5*scale;
                draw->AddTriangleFilled({mn.x-4*scale-r,y},{mn.x-4*scale,y-r},{mn.x-4*scale,y+r},IM_COL32(255,180,80,255));
                draw->AddTriangleFilled({mx.x+4*scale+r,y},{mx.x+4*scale,y+r},{mx.x+4*scale,y-r},IM_COL32(255,180,80,255));
            }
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
        using Tone=paint_ui::kit::ControlTone;
        const bool primary=id=="ps_modal_save"||id=="ps_custom_apply"||id=="ps_stamp_vinyl"||id=="ps_transform_apply"||id=="ps_wear_apply"||id=="ps_gallery_publish"||id=="ps_gallery_view_design"||id=="ps_import_confirm"||id=="ps_import_decal"||id=="ps_room_send"||id=="ps_camera_done"||id=="ps_save_as_confirm"||id=="garage_part_confirm"||id=="ps_replace_confirm";
        const bool destructive=id=="ps_modal_discard"||id=="ps_exit"||id.starts_with("ps_layer_del_")||id=="ps_stack_del"||id=="ps_replace_delete"||id=="ps_gallery_unlist";
        const auto tone=primary?Tone::Primary:id=="ps_save"?Tone::Saved:destructive?Tone::Destructive:Tone::Neutral;
        ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_NavHighlight,ImVec4(0,0,0,0));
        const bool click=ImGui::Button(label,size);
        const auto a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
        const bool hovered=ImGui::IsItemHovered(),pressed=ImGui::IsItemActive();
        ImGui::PopStyleColor(6);
        auto *draw=ImGui::GetWindowDrawList();
        paint_ui::kit::DrawControlFace(draw,a,b,px,tone,enabled,hovered,pressed,selected);
        const auto &anim=g_ps_anim.update(id.c_str(),hovered,enabled&&s.focus==id&&(s.keyboard_nav||s.last_input_pad),pressed);
        const float glow=std::max(anim.hover,anim.focus);
        if(enabled&&glow>.01f)
            draw->AddRect(a,b,paint_ui::tokens::col_amber_bright(int(160*glow)),5*px,0,1.2f*px);
        const char *end=std::strstr(label,"##");
        const std::string visible= end?std::string(label,end):std::string(label);
        if(!visible.empty()) {
            const float font_size=std::min(ImGui::GetFontSize(),18.f*px);
            const auto ts=font->CalcTextSizeA(font_size,FLT_MAX,0,visible.c_str());
            draw->PushClipRect({a.x+4.f*px,a.y},{b.x-4.f*px,b.y},true);
            const auto icon_col=enabled?(primary?IM_COL32(37,24,10,255):selected||glow>.4f?
                paint_ui::tokens::col_amber_bright():paint_ui::tokens::col_text_primary(210)):paint_ui::tokens::col_text_dim(125);
            const bool camera=id.starts_with("ps_camera_");
            const float icon_size=std::min((camera?25.f:19.f)*px,b.y-a.y-6*px);
            const std::string_view icon_id=id=="ps_light_preview"?
                (visible=="Daylight"?"ps_light_daylight":"ps_light_garage"):std::string_view(id);
            const bool icon=b.x-a.x>=ts.x+icon_size+24*px&&paint_ui::kit::DrawActionIcon(draw,icon_id,
                {a.x+11*px+icon_size*.5f,(a.y+b.y)*.5f},icon_size,icon_col);
            const float inset=icon?icon_size+18*px:5*px;
            const ImVec2 pos{a.x+std::max(inset,(b.x-a.x-ts.x)*.5f),a.y+(b.y-a.y-ts.y)*.5f+anim.press*px};
            const auto col=enabled?(primary?IM_COL32(34,24,13,255):paint_ui::tokens::col_text_primary()):paint_ui::tokens::col_text_dim(175);
            if(primary)draw->AddText(font,font_size,pos,col,visible.c_str());
            else paint_ui::kit::DrawShadowedText(draw,font,font_size,pos,col,visible.c_str(),px);
            draw->PopClipRect();
        }
        const bool fire=register_item(id,label,"button",enabled,selected,click);
        ImGui::EndDisabled();ImGui::PopID();return fire;
    };
    auto icon_tile=[&](const std::string &id,const char *label,float width,bool enabled=true,bool selected=false) {
        const bool click=button(id,"##tile",{width,76*px},enabled,selected);
        widgets.back().label=label;
        const auto a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
        auto *draw=ImGui::GetWindowDrawList();
        const float mid=(a.x+b.x)*.5f;
        const auto color=!widgets.back().enabled?paint_ui::tokens::col_text_dim(130):selected?
            paint_ui::tokens::col_amber_bright():id.starts_with("ps_layer_del_")?IM_COL32(240,128,110,255):paint_ui::tokens::col_text_primary();
        draw->PushClipRect(a,b,true);
        paint_ui::kit::DrawActionIcon(draw,std::string_view(label)=="Hidden"?"ps_layer_hidden_":
            std::string_view(label)=="Unlock"?"ps_layer_unlock_":std::string_view(id),{mid,a.y+28*px},(id.starts_with("ps_camera_")?34:27)*px,color);
        const float size=16*px;
        const float tw=font->CalcTextSizeA(size,FLT_MAX,0,label).x;
        draw->AddText(font,size,{mid-tw*.5f,a.y+51*px},color,label);
        draw->PopClipRect();
        return click;
    };
    auto toggle=[&](const std::string &id,const char *label,bool on,ImVec2 size,bool enabled=true) {
        const bool fired=button(id,"##switch",size,enabled);
        auto &widget=widgets.back();
        widget.label=label;widget.selected=on;
        const auto a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
        const float mid=(a.y+b.y)*.5f;
        auto *draw=ImGui::GetWindowDrawList();
        float &position=g_ps_anim.items[paint_ui::AnimBank::hash_id(id.c_str())].toggle;
        const float target=on?1.f:0.f;
        position=position<0?target:g_ps_anim.damp(position,target,23.f);
        paint_ui::kit::DrawSwitch(draw,{b.x-29*px,mid},px,position,widget.enabled,ImGui::IsItemHovered());
        const auto col=widget.enabled?paint_ui::tokens::col_text_primary():paint_ui::tokens::col_text_dim(140);
        const bool icon=b.x-a.x>210*px&&paint_ui::kit::DrawActionIcon(draw,id,{a.x+20*px,mid},18*px,col);
        draw->PushClipRect(a,{b.x-50*px,b.y},true);
        draw->AddText(font,17*px,{a.x+(icon?38:11)*px,mid-8.5f*px},col,label);
        draw->PopClipRect();
        return fired;
    };
    auto color_widget=[&](const char *id,uint32_t color,ImVec2 size=ImVec2(0,0),bool selected=false) {
        if(size.x<=0)size.x=ImGui::GetFrameHeight();if(size.y<=0)size.y=ImGui::GetFrameHeight();
        const bool clicked=ImGui::InvisibleButton(id,size);
        paint_ui::WidgetAnim idle;
        paint_ui::kit::DrawGlossySwatch(ImGui::GetWindowDrawList(),ImGui::GetItemRectMin(),ImGui::GetItemRectMax(),
                                      color,px,selected,ImGui::IsItemHovered(),false,idle,1.f,enamel_tex);
        return clicked;
    };
    auto progress_bar=[&](float progress,ImVec2 size) {
        if(size.x<=0)size.x=ImGui::GetContentRegionAvail().x;if(size.y<=0)size.y=ImGui::GetFrameHeight();
        const auto a=ImGui::GetCursorScreenPos();const ImVec2 b{a.x+size.x,a.y+size.y};
        ImGui::Dummy(size);auto *draw=ImGui::GetWindowDrawList();
        paint_ui::kit::DrawProgressTrack(draw,a,b,progress,px);
        if(size.y>=16.f*px) {
            char text[16];std::snprintf(text,sizeof(text),"%.0f%%",std::clamp(progress,0.f,1.f)*100.f);
            const auto ts=font->CalcTextSizeA(16*px,FLT_MAX,0,text);
            paint_ui::kit::DrawShadowedText(draw,font,16*px,{a.x+(size.x-ts.x)*.5f,a.y+(size.y-ts.y)*.5f},paint_ui::tokens::col_text_primary(),text,px);
        }
    };
    auto divider=[&] {
        const auto a=ImGui::GetCursorScreenPos();const float width=ImGui::GetContentRegionAvail().x;
        ImGui::Dummy({width,1.f*px});ImGui::GetWindowDrawList()->AddLine(a,{a.x+width,a.y},paint_ui::tokens::col_border_metal(55),px);
    };
    auto text_field=[&](const char *id,char *value,size_t capacity) {
        const auto a=ImGui::GetCursorScreenPos();const ImVec2 b{a.x+ImGui::CalcItemWidth(),a.y+ImGui::GetFrameHeight()};
        auto *draw=ImGui::GetWindowDrawList();ImDrawListSplitter split;split.Split(draw,2);split.SetCurrentChannel(draw,1);
        ImGui::PushStyleColor(ImGuiCol_FrameBg,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_TextSelectedBg,ImVec4(.62f,.36f,.12f,.6f));
        const bool changed=ImGui::InputText(id,value,capacity);
        const bool hovered=ImGui::IsItemHovered(),active=ImGui::IsItemActive();ImGui::PopStyleColor(3);
        split.SetCurrentChannel(draw,0);paint_ui::kit::DrawControlFace(draw,a,b,px,paint_ui::kit::ControlTone::Neutral,true,hovered,active,active);
        split.Merge(draw);return changed;
    };
    // What Y puts back while a slider is held: its usual value, or where it started.
    const auto slider_reset=[&](const std::string &id)->float {
        const PaintStudioUiState fresh{};
        if(id=="ps_vinyl_rot")return s.upright_rotation;
        if(id=="ps_vinyl_skew")return 0.f;
        if(id=="ps_vinyl_depth")return fresh.projector_depth;
        if(id=="ps_vinyl_angle")return fresh.projector_angle;
        if(id=="ps_brush_radius")return 36.f;
        if(id=="ps_brush_hardness")return .65f;
        if(id=="ps_brush_opacity"||id=="ps_wear_opacity"||id.starts_with("ps_layer_op_"))return 1.f;
        if(id=="ps_wear_amount")return fresh.wear.amount;
        if(id=="ps_wear_scale")return fresh.wear.scale;
        const auto usual=paint_studio::material_properties(studio.active_finish());
        if(id=="ps_roughness")return usual.roughness;
        if(id=="ps_metallic")return usual.metallic;
        if(id=="ps_clearcoat")return usual.clearcoat;
        return s.scalar_initial;
    };
    auto slider=[&](const std::string &id,const char *label,float &value,float lo,float hi,const char *format,bool enabled=true) {
        ImGui::PushID(id.c_str());ImGui::BeginDisabled(!enabled);
        const bool active=s.scalar_id==id;
        const auto a=ImGui::GetCursorScreenPos();const ImVec2 b{a.x+ImGui::CalcItemWidth(),a.y+ImGui::GetFrameHeight()};
        auto *draw=ImGui::GetWindowDrawList();ImDrawListSplitter split;split.Split(draw,2);split.SetCurrentChannel(draw,1);
        ImGui::PushStyleColor(ImGuiCol_FrameBg,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive,ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(0,0,0,0));
        bool changed=ImGui::SliderFloat(label,&value,lo,hi,format);
        ImGui::PopStyleColor(6);
        const bool hovered=ImGui::IsItemHovered(),dragging=ImGui::IsItemActive();
        split.SetCurrentChannel(draw,0);
        paint_ui::kit::DrawSliderTrack(draw,a,b,(value-lo)/(hi-lo),px,hovered,dragging||active,enabled);
        split.Merge(draw);
        if(active){
            const float old=value,step=paint_shop_input::fine_step(format,lo,hi);
            float delta=slider_step*step;
            // The stick is fine near the middle and quick at the edge. It moves in whole
            // steps, so slow turns are never lost to rounding.
            if(s.last_input_pad&&(pad.buttons&(PAD_LEFT|PAD_RIGHT))==0){
                s.scalar_carry=lx==0?0:s.scalar_carry+lx*std::abs(lx)*dt*(hi-lo)*.5f;
                delta=std::trunc(s.scalar_carry/step)*step;s.scalar_carry-=delta;
            }
            if(s.select_id!=id&&delta!=0) {
                value+=delta;
                if(id=="ps_vinyl_rot"||id=="ps_hue")value=value>hi?value-(hi-lo):value<lo?value+(hi-lo):value;
                value=std::clamp(value,lo,hi);
            }
            if(slider_default)value=std::clamp(slider_reset(id),lo,hi);
            changed|=value!=old;
            s.scalar_value=value;s.scalar_lo=lo;s.scalar_hi=hi;
        }
        if(s.scalar_restore_id==id){value=s.scalar_restore_value;changed=true;s.scalar_restore_id.clear();}
        if(s.scalar_exact_id==id){value=std::clamp(s.scalar_exact_value,lo,hi);changed=true;s.scalar_exact_id.clear();}
        const bool selected=register_item(id,label,"slider",enabled,active,false);
        if(selected){
            if(active){if(s.scalar_transaction)studio.commit_edit();s.scalar_transaction=false;s.scalar_id.clear();}
            else {
                s.scalar_id=id;s.scalar_label=label;s.scalar_carry=0;s.scalar_initial=value;s.scalar_value=value;s.scalar_lo=lo;s.scalar_hi=hi;
                const bool document=id.starts_with("ps_layer_op_")||id=="ps_roughness"||id=="ps_metallic"||id=="ps_clearcoat"||id=="ps_second_color";
                s.scalar_transaction=document&&!studio.edit_active()&&studio.begin_edit();
            }
        }
        ImGui::EndDisabled();ImGui::PopID();return changed;
    };
    constexpr ImGuiWindowFlags flags=ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoCollapse;
    auto window=[&](const char *id,float x,float y,float width,float height){
        ImGui::SetNextWindowPos({x,y});ImGui::SetNextWindowSize({width,height});
        const std::string_view role(id);
        ImGui::PushStyleColor(ImGuiCol_WindowBg,ImVec4(0,0,0,0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
        // Preserve each panel's scroll position independently when switching tools or dialogs.
        std::string panel_id=id;
        if(role=="##PaintShopDock"||role=="##PaintShopDialog"||role=="##GalleryBrowsePane")
            panel_id+="_"+std::to_string(int(native_garage::page()))+"_"+std::to_string(int(s.tab))+"_"+
                std::to_string(int(s.mode))+"_"+std::to_string(library_page?s.library_page:int(s.wear_open));
        const bool visible=ImGui::Begin(panel_id.c_str(),nullptr,flags);
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
        if(visible) {
            auto *draw=ImGui::GetWindowDrawList();
            const ImVec2 a=ImGui::GetWindowPos(), sz=ImGui::GetWindowSize();
            const ImVec2 b{a.x+sz.x,a.y+sz.y};
            draw->PushClipRect({0,0},{float(w),float(h)},false);
            const uint32_t blur=library_page?0:kOverlayBackdropBlurTex;
            paint_ui::kit::DrawGlassPanel(draw,a,b, 12.f*px,px,w,h,blur);
            draw->PopClipRect();
            paint_ui::kit::DrawScrollRail(px);
        }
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
    ImGui::PushStyleColor(ImGuiCol_NavHighlight,ImVec4(0,0,0,0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered,ImVec4(0,0,0,0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive,ImVec4(0,0,0,0));
    ImGui::PushStyleColor(ImGuiCol_WindowBg,ImVec4(.095f,.12f,.15f,.97f));
    ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.095f,.12f,.15f,0.f));
    ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.082f,.09f,.105f,.94f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(.16f,.17f,.19f,1));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,ImVec4(.36f,.29f,.20f,1));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab,accent);
    ImGui::PushStyleColor(ImGuiCol_CheckMark,accent);
    ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.38f,.40f,.43f,.72f));
    ImGui::PushStyleColor(ImGuiCol_Text,ink);
    ImGui::PushStyleColor(ImGuiCol_TextDisabled,muted);
    ImGui::PushStyleColor(ImGuiCol_FrameBg,ImVec4(.075f,.085f,.10f,.96f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,ImVec4(.18f,.22f,.27f,1));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive,ImVec4(.22f,.25f,.29f,1));
    ImGui::PushStyleColor(ImGuiCol_Separator,ImVec4(.16f,.17f,.19f,1));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg,ImVec4(0,0,0,0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab,ImVec4(0,0,0,0));
    auto at=[&](float x,float y){ImGui::SetCursorPos({x*px,y*px});};
    auto heading=[&](const char *label,float size=21.f){
        ImFont *display=g_font_main?g_font_main:font;
        ImGui::PushFont(display);
        ImGui::SetWindowFontScale(size*font->FontSize/(18.f*display->FontSize));
        // SetWindowFontScale multiplies the global scale; correct for fonts with different sizes.
        ImGui::TextUnformatted(label);
        ImGui::SetWindowFontScale(1.f);ImGui::PopFont();
    };
    auto panel_title=[&](std::string label){for(char &ch:label)ch=char(std::toupper(static_cast<unsigned char>(ch)));heading(label.c_str());};
    auto property=[&](const char *label,const std::string &value){
        const auto a=ImGui::GetCursorScreenPos();
        const float width=ImGui::GetContentRegionAvail().x;
        const float height=46*px;
        auto *draw=ImGui::GetWindowDrawList();
        const ImVec2 b{a.x+width,a.y+height};
        draw->AddRectFilled(a,b,IM_COL32(18,20,24,235),3*scale);
        draw->AddRect(a,b,IM_COL32(74,77,82,160),3*scale);
        draw->AddText({a.x+8*px,a.y+(height-ImGui::GetFontSize())/2},IM_COL32(177,187,195,255),label);
        const float value_max=width*.58f;
        draw->PushClipRect({a.x+width-value_max,a.y},{b.x-8*scale,b.y},true);
        const auto text=ImGui::CalcTextSize(value.c_str());
        draw->AddText({std::max(a.x+width-value_max,b.x-8*scale-text.x),a.y+(height-ImGui::GetFontSize())/2},IM_COL32(240,241,242,255),value.c_str());
        draw->PopClipRect();
        ImGui::Dummy({width,height});
    };
    const auto mode_at_layout=s.mode;
    const auto tab_at_layout=s.tab;
    const auto page_at_layout=native_garage::page();
    const bool modal=s.mode==PaintMode::Saving||s.mode==PaintMode::Exit||s.mode==PaintMode::Replace||s.mode==PaintMode::Hex||s.mode==PaintMode::Text||s.mode==PaintMode::Import||s.mode==PaintMode::SaveAs||s.mode==PaintMode::Commands||s.mode==PaintMode::Camera||s.mode==PaintMode::FileBrowser||s.mode==PaintMode::ConfirmPart||s.mode==PaintMode::LayerName||s.mode==PaintMode::Share||s.mode==PaintMode::External||s.mode==PaintMode::GalleryDetail||s.mode==PaintMode::GalleryText||s.mode==PaintMode::PartTarget||s.mode==PaintMode::ScalarExact||s.mode==PaintMode::DraftFound;
    ImDrawList *stage_draw=ImGui::GetBackgroundDrawList();
    if(ps_model_stage())ps_draw_model(w,h,stage_draw);
    if(library_page)stage_draw->AddRectFilled({0,stage_top},{static_cast<float>(w),h-footer_h},IM_COL32(9,11,14,88));
    else if(s.uv_split||ps_flat_only())ps_draw_uv_preview(int(w-424*px*kPanelZoom),h,stage_top,dock_y,stage_draw);
    // What stands around the car on every page but placement. Drawn last: the prompts say what the focused control does.
    const auto draw_frame=[&]{
        std::vector<std::pair<std::string,std::string>> hints;
        // A says what it will do to the control that has focus.
        std::string action="Select";
        if(const auto it=std::find_if(widgets.begin(),widgets.end(),[&](const auto &item){return item.id==s.focus;});it!=widgets.end()){
            if(it->role=="slider")action="Adjust "+it->label;
            else if(s.mode==PaintMode::Browse&&s.tab==PaintTab::Vinyl&&it->id.starts_with("ps_vinyl_"))action="Place";
            else if(it->id.starts_with("ps_stack_")&&it->id!="ps_stack_add")action="Edit layer";
            else if(it->id.starts_with("ps_layer_select_"))action="Select";
            else if(it->role=="swatch")action="Apply";
            else if(const auto colon=it->label.find(':');colon!=std::string::npos)action="Change "+it->label.substr(0,colon);
            else if(!it->label.empty()&&it->label.size()<=22&&!it->label.starts_with("##"))action=it->label;
        }
        const bool in_settings=(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)&&!s.focus.empty()&&s.focus!=(s.mode==PaintMode::Placement?"ps_stamp_vinyl":"ps_transform_apply");
        if(s.last_input_pad){
            if(!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact)hints={{"LS","Adjust"},{"D-pad","Small steps"},{"X","Type a number"},{"Y","Reset"},{"A","Keep"},{"B","Put back"}};
            else if(s.mode==PaintMode::Camera)hints={{"RS","Orbit"},{"LT/RT","Zoom"},{"D-pad","View preset"},{"A","Select"},{"Y","Done"},{"B","Restore camera"}};
            else if(in_settings)hints={{"D-pad","Choose"},{"A",action},{"View","Back to car"},{"Y","Camera"},{"B","Cancel"}};
            else if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)hints={{"LS","Move"},{"D-pad","Nudge"},{"RS","Turn"},{"LT/RT","Size"},{"LB+RS","Look around"},{"View","Settings"},{"A","Place"},{"B","Cancel"}};
            else if(s.mode==PaintMode::Color&&s.color_sampling)hints={{"LS","Aim at paint"},{"D-pad","Fine"},{"A","Sample"},{"B","Cancel eyedropper"}};
            else if(s.mode==PaintMode::Color)hints={{"LS","Hue / saturation"},{"D-pad","Fine"},{"LT/RT","Value"},{"A","Done"},{"B","Cancel"}};
            else if(modal)hints={{"D-pad","Navigate"},{"A",action},{"B","Cancel"}};
            else if(direct_garage)hints={{"D-pad","Navigate"},{"A","Open"},{"B","Return"},{"Y","Camera"},{"RS","Orbit"}};
            else if(s.tab==PaintTab::Tools)hints={{"LS","Aim"},{"RT","Paint"},{"D-pad","Tools"},{"A",action},{"L3/R3","Undo / redo"},{"Y","Camera"},{"B","Back"}};
            else if(s.tab==PaintTab::Vinyl)hints={{"D-pad","Browse"},{"A",action},{"View","Next panel"},{"LB/RB","Tab"},{"X","Brush"},{"Y","Camera"},{"B","Back"}};
            else if(s.tab==PaintTab::Base)hints={{"D-pad","Choose"},{"A",action},{"X","Custom color"},{"LB/RB","Tab"},{"L3/R3","Undo / redo"},{"RS","Orbit"},{"LT/RT","Zoom"},{"Y","Camera"},{"B","Back"}};
            else if(library_page)hints={{"D-pad","Browse"},{"A","View design"},{"LB/RB","Tab"},{"B","Back"}};
            else hints={{"D-pad","Navigate"},{"A",action},{"B","Back"},{"View","Next panel"},{"LB/RB","Tab"},{"RS","Orbit"},{"LT/RT","Zoom"},{"Menu","Commands"},{"Y","Camera"}};
        }else{
            if(!s.scalar_id.empty()&&s.mode!=PaintMode::ScalarExact)hints={{"Left/Right","Fine adjust"},{"Enter","Done"},{"Esc","Cancel"}};
            else if(s.mode==PaintMode::Camera)hints={{"Right-drag","Orbit"},{"Wheel","Zoom"},{"Enter","Done"},{"Esc","Restore camera"}};
            else if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit)hints={{"Drag","Move"},{"Arrows","Nudge"},{"[/]","Rotate"},{"Tab","Settings"},{"Enter","Place"},{"Esc","Cancel"}};
            else if(s.mode==PaintMode::Color&&s.color_sampling)hints={{"Click","Sample paint"},{"Esc","Cancel eyedropper"}};
            else if(s.mode==PaintMode::Color)hints={{"Drag","Hue / saturation"},{"HEX","Exact color"},{"Enter","Apply"},{"Esc","Cancel"}};
            else if(modal)hints={{"Tab","Navigate"},{"Enter","Confirm"},{"Esc","Cancel"}};
            else if(library_page)hints={{"Click","Browse"},{"Q/E","Tab"},{"Esc","Back"}};
            else hints={{"Click","Select"},{"Q/E","Tab"},{"Right-drag","Orbit"},{"Wheel","Zoom"},{"Ctrl+S","Save"},{"Ctrl+Z","Undo"},{"Esc","Back"}};
        }
        static paint_place::View view;
        static const Config menu_defaults;
        bool xbox=true;
        if(s.last_input_pad)overlay_platform_device(std::max(0,ps_input_port()),&xbox);
        const auto glyphs=!s.last_input_pad?frontend::Glyphs::Keyboard:xbox?frontend::Glyphs::Xbox:frontend::Glyphs::PlayStation;
        paint_place::Page page;
        page.title=library_page?"DESIGN LIBRARY":direct_garage?"GARAGE":"PAINT SHOP";
        page.car=shown_car(studio.car_stem());
        page.status=library_page?(gallery.connected()?"Online":"Offline"):s.mode==PaintMode::Saving?"Saving":
            s.mode==PaintMode::Color||studio.preview_override_active()||s.part_preview||s.wear_preview?"Preview":
            studio.is_dirty()?"Not saved":s.pending_binding?"Ready to apply":"Saved";
        page.good=page.status=="Saved"||page.status=="Online";
        if(s.last_input_pad||s.keyboard_nav)page.focus=s.focus;
        const bool open=!modal&&s.mode==PaintMode::Browse;
        constexpr PaintTab tabs[]={PaintTab::Base,PaintTab::Finish,PaintTab::Presets,PaintTab::Vinyl,PaintTab::Layers,PaintTab::Files};
        constexpr std::pair<const char*,int> pages[]={{"ps_library_local",0},{"ps_library_stock",3},{"ps_library_cached",1},{"ps_library_room",4},{"ps_library_community",2}};
        if(library_page) {
            constexpr const char *labels[]={"My designs","Stock","Shared with me","This room","Community"};
            for(int n=0;n<5;++n){page.tabs.push_back({pages[n].first,labels[n],true});if(pages[n].second==s.library_page)page.on=n;}
        } else if(direct_garage) {
            page.tabs={{"garage_home","Garage",!modal},{"garage_paint","Paint shop",!modal},{"garage_parts","Parts",!modal},{"garage_library","Design library",!modal}};
            page.on=parts?2:0;
        } else {
            constexpr const char *labels[]={"Base paint","Finish","Presets","Vinyls","Layers","Save"};
            const auto active=s.tab==PaintTab::Tools||s.tab==PaintTab::Text?PaintTab::Vinyl:s.tab==PaintTab::Library?PaintTab::Files:s.tab;
            for(int n=0;n<6;++n){
                page.tabs.push_back({kPaintTabIds[static_cast<int>(tabs[n])],labels[n],open&&(!studio.source_read_only()||tabs[n]==PaintTab::Files)});
                if(active==tabs[n])page.on=n;
            }
        }
        if(!modal) {
            if(library_page){page.actions={{"ps_library_back","Back"}};if(s.library_page==2)page.actions.push_back({"ps_library_filters","Filters"});}
            else if(direct_garage)page.actions={{"ps_cam_cycle","Camera"},{"ps_exit","Return"}};
            else page.actions={{"ps_save","Save & Apply",open&&!studio.edit_active(),true},{"ps_undo","Undo",studio.can_undo()&&!studio.edit_active()},
                {"ps_redo","Redo",studio.can_redo()&&!studio.edit_active()},{"ps_cam_cycle","Camera"},{"ps_exit","Exit"}};
        }
        page.hints=std::move(hints);
        const frontend::Page::Frame at_size{float(w),float(h),glyphs,menu_defaults.menu_pad,g_menu?std::clamp(g_menu->cfg().text_size,100,200)/100.f:1.f};
        const bool mouse=ps_mouse_allowed()&&!s.last_input_pad&&!io.WantCaptureMouse;
        const bool clicked=mouse&&lmb&&!s.previous_lmb;
        std::string chosen;
        for(const auto &c:view.frame(stage_draw,at_size,page,mouse?ImVec2(g_mx,g_my):ImVec2(-1,-1))) {
            const bool inside=mouse&&g_mx>=c.a.x&&g_mx<c.b.x&&g_my>=c.a.y&&g_my<c.b.y;
            widgets.push_back({c.id,c.label,c.role,c.a.x,c.a.y,c.b.x-c.a.x,c.b.y-c.a.y,c.enabled,c.selected});
            if(paint_shop_input::activate(c.enabled,clicked&&inside,c.id,remote,s.select_id,consumed)){consumed=true;s.select_id.clear();chosen=c.id;}
        }
        if(chosen.empty())return;
        play(chosen=="ps_exit"||chosen=="ps_library_back"?frontend::Sound::Back:frontend::Sound::Select);
        for(const auto tab:tabs)if(chosen==kPaintTabIds[static_cast<int>(tab)])ps_switch_tab(studio,tab);
        for(const auto &[id,number]:pages)if(chosen==id){
            s.library_page=number;s.gallery_offset=0;
            if(number==2&&gallery.configured()&&gallery.state()!=paint_gallery::State::Busy){s.gallery_own=false;public_search();}
        }
        if(chosen=="ps_save")ps_save_current(studio);
        else if(chosen=="ps_undo")ps_step_history(studio,false);
        else if(chosen=="ps_redo")ps_step_history(studio,true);
        else if(chosen=="ps_cam_cycle")begin_camera();
        else if(chosen=="ps_exit")ps_request_exit(studio);
        else if(chosen=="ps_library_back")ps_switch_tab(studio,PaintTab::Files);
        else if(chosen=="ps_library_filters")s.gallery_filters_open=!s.gallery_filters_open;
        else if(chosen=="garage_home"){ps_cancel_preview(studio);native_garage::set_page(native_garage::Page::Garage);ps_mode(PaintMode::Browse,"garage_open_paint");}
        else if(chosen=="garage_parts"){ps_cancel_preview(studio);native_garage::set_page(native_garage::Page::Parts);ps_mode(PaintMode::Browse);}
        else if(chosen=="garage_paint"||chosen=="garage_library"){
            native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,chosen=="garage_paint"?PaintTab::Base:PaintTab::Library);
        }
    };
    // A click on the frame is not a click on the car behind it.
    const bool over_frame=std::any_of(s.controls.begin(),s.controls.end(),[&](const auto &c){
        return (paint_shop_input::region(c.id)==paint_shop_input::Region::Header||paint_shop_input::region(c.id)==paint_shop_input::Region::Tabs)&&
            g_mx>=c.x&&g_mx<c.x+c.w&&g_my>=c.y&&g_my<c.y+c.h;});
    if (floating_base_slice) {
        zoom(kPanelZoom);

        const uint32_t blur_tex = kOverlayBackdropBlurTex;
        ImFont *disp_font = g_font_main ? g_font_main : font;
        ImFont *body_font = g_font_paint_body ? g_font_paint_body : disp_font;
        const float pulse = g_ps_anim.glow_pulse();

        const float wf = static_cast<float>(w), hf = static_cast<float>(h);
        // The invisible window that holds the card's hitboxes.
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0.f, 0.f});
        constexpr int kSwatches=36;  // every factory colour at once
        // The tab this frame shows. A click on another tab counts from the next frame: its colors and their number belong together.
        const int palette_page=s.palette_page;
        const auto palette_colors=palette_page==1?s.recent_colors:s.favorite_colors;
        const int total_count=palette_page==0?36:int(palette_colors.size());
        const int page_count=std::max(1,(total_count+kSwatches-1)/kSwatches);
        const float footer_at=392.f+(page_count>1?24.f:0.f);
        const float card_w = 376.f * px, card_h = (footer_at + 120.f) * px;
        const ImVec2 card_a{w - card_w - 32.f * px, panel_top}, card_b{card_a.x + card_w, card_a.y + card_h};
        // Only the card takes the mouse: the frame and the car around it stay clickable.
        ImGui::SetNextWindowPos(card_a);
        ImGui::SetNextWindowSize({card_w, card_h});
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

            // The palette card.
            fdraw->PushClipRect({0,0},{wf,hf},false);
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
                    s.swatch_page = 0;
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
                    paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px,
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
            uint32_t preview_rgba = ps_region_color(studio);
            const char *preview_name = nullptr;
            s.swatch_page = std::clamp(s.swatch_page, 0, page_count-1);
            const int start_idx = s.swatch_page * kSwatches;
            const int show_count = std::min(kSwatches, std::max(0, total_count - start_idx));
            const float sw_w = 48.f * px, sw_h = 44.f * px, sw_gap = 8.f * px;
            const float grid_x = card_a.x + (card_w - (6.f * sw_w + 5.f * sw_gap)) * 0.5f;
            const float grid_y = card_a.y + 66.f * px;
            for (int k = 0; k < show_count; ++k) {
                const int i = start_idx + k;
                const uint32_t rgba = palette_page == 0 ? kPaintColors[i] : palette_colors[i];
                char hex_buf[12];
                std::snprintf(hex_buf, sizeof(hex_buf), "#%02X%02X%02X",
                              paint_studio::rgba_r(rgba), paint_studio::rgba_g(rgba), paint_studio::rgba_b(rgba));
                const char *label = palette_page == 0 ? kPaintColorNames[i] : hex_buf;
                const std::string id = (palette_page == 0 ? "ps_swatch_" :
                                        palette_page == 1 ? "ps_recent_swatch_" :
                                        "ps_favorite_swatch_") + std::to_string(i);
                const ImVec2 sa{grid_x + float(k % 6) * (sw_w + sw_gap),
                                grid_y + float(k / 6) * (sw_h + sw_gap)};
                const ImVec2 sb{sa.x + sw_w, sa.y + sw_h};
                const bool is_sel = (ps_region_color(studio) == rgba);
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
                paint_ui::kit::DrawGlossySwatch(fdraw, sa, sb, rgba, px, is_sel, hov, is_foc, sw_anim, pulse, enamel_tex);
            }
            if (!total_count) {
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px,
                                                {grid_x, grid_y + 54.f * px},
                                                paint_ui::tokens::col_text_muted(),
                                                palette_page == 1 ? "Pick a color to fill Recent."
                                                                    : "Add colors in Custom color.", px);
            }
            if (!preview) ps_cancel_preview(studio);

            // Page switcher `< 1/2 >` for the 36-color retail Palette.
            if (page_count > 1) {
                const float py = grid_y + 6.f * (sw_h + sw_gap) + 2.f * px;
                bool hp = false, ap = false, hn = false, an = false;
                if (invisible_hit("ps_palette_prev", "Previous colors", "button", {grid_x, py}, {36.f * px, 22.f * px}, true, false, hp, ap)) {
                    s.swatch_page = (s.swatch_page + page_count - 1) % page_count;
                    play(frontend::Sound::Move);
                }
                if (invisible_hit("ps_palette_next", "Next colors", "button", {grid_x + 84.f * px, py}, {36.f * px, 22.f * px}, true, false, hn, an)) {
                    s.swatch_page = (s.swatch_page + 1) % page_count;
                    play(frontend::Sound::Move);
                }
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px, {grid_x + 8.f * px, py + 2.f * px},
                                                hp ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_muted(), "<", px);
                char pg_lbl[16];
                std::snprintf(pg_lbl, sizeof(pg_lbl), "%d / %d", s.swatch_page + 1, page_count);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px, {grid_x + 42.f * px, py + 3.f * px},
                                                paint_ui::tokens::col_text_muted(), pg_lbl, px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px, {grid_x + 96.f * px, py + 2.f * px},
                                                hn ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_muted(), ">", px);
            }

            // Footer inside glass card: Current / Preview chips + #HEX + finish readout + Custom HSV / Target pills.
            const float ft_y = card_a.y + footer_at * px;
            fdraw->AddLine({card_a.x + 18.f * px, ft_y}, {card_b.x - 18.f * px, ft_y},
                           IM_COL32(255, 255, 255, 26), 1.f * px);
            const uint32_t cur_rgba = ps_region_color(studio);
            const uint32_t prv_rgba = preview ? preview_rgba : cur_rgba;
            auto draw_chip = [&](float cx, const char *cap, uint32_t rgba, bool show_hex) {
                const ImVec2 ca{cx, ft_y + 16.f * px}, cb{cx + 38.f * px, ft_y + 52.f * px};
                paint_ui::WidgetAnim idle;
                paint_ui::kit::DrawGlossySwatch(fdraw, ca, cb, rgba, px, false, false, false, idle, 1.f, enamel_tex);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px, {cb.x + 10.f * px, ca.y + 2.f * px},
                                                paint_ui::tokens::col_text_muted(), cap, px);
                if (show_hex) {
                    char hb[12];
                    std::snprintf(hb, sizeof(hb), "#%02X%02X%02X",
                                  paint_studio::rgba_r(rgba), paint_studio::rgba_g(rgba), paint_studio::rgba_b(rgba));
                    paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px, {cb.x + 10.f * px, ca.y + 19.f * px},
                                                    paint_ui::tokens::col_text_primary(), hb, px);
                } else {
                    const auto *region = ps_part_target(s.paint_target);
                    const auto finish = region ? ps_part_finish(studio, *region) : studio.active_finish();
                    const char *fn = region && is_unglossed(region->part) ? "Color"
                        : finish == FinishKind::Solid ? "Gloss" : paint_studio::finish_kind_name(finish);
                    paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px, {cb.x + 10.f * px, ca.y + 19.f * px},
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
                g_ps_anim.update(id, hov, s.focus == id, act);
                paint_ui::kit::DrawControlFace(fdraw,pa,{pa.x+pw,pa.y+32.f*px},px,paint_ui::kit::ControlTone::Neutral,true,hov,act,false);
                const ImVec2 lsz = body_font->CalcTextSizeA(16.f * px, FLT_MAX, 0.f, label);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 16.f * px,
                                                {pa.x + (pw - lsz.x) * 0.5f, pa.y + (32.f * px - lsz.y) * 0.5f},
                                                hov ? paint_ui::tokens::col_amber_bright() : paint_ui::tokens::col_text_primary(),
                                                label, px);
                return fire;
            };
            if (glass_pill("ps_custom_color_toggle", "Custom color", {card_a.x + 22.f * px, card_b.y - 46.f * px}, 160.f * px)) {
                play(frontend::Sound::Select);
                ps_color_open(studio);
            }
            const std::string tgt_lbl = "Region: " + ps_clean_panel_name(s.paint_target);
            if (glass_pill("ps_paint_target", tgt_lbl.c_str(), {card_a.x + 194.f * px, card_b.y - 46.f * px}, 160.f * px)) {
                play(frontend::Sound::Select);
                ps_cancel_preview(studio);
                ps_mode(PaintMode::PartTarget, "ps_target_all");
            }

            // Toast notification if active.
            if (!s.toast_msg.empty() && platform_time_us() < s.toast_until_us) {
                const ImVec2 tsz = body_font->CalcTextSizeA(15.f * px, FLT_MAX, 0.f, s.toast_msg.c_str());
                const ImVec2 ta{(w - tsz.x) * 0.5f - 18.f * px, stage_top + 14.f * px};
                const ImVec2 tb{ta.x + tsz.x + 36.f * px, ta.y + tsz.y + 18.f * px};
                paint_ui::kit::DrawGlassPanel(fdraw, ta, tb, 6.f * px, px, w, h, blur_tex);
                fdraw->AddRect(ta, tb, paint_ui::tokens::col_amber(200), 6.f * px);
                paint_ui::kit::DrawShadowedText(fdraw, body_font, 15.f * px, {ta.x + 18.f * px, ta.y + 9.f * px},
                                                paint_ui::tokens::col_amber_bright(), s.toast_msg.c_str(), px);
            }
            fdraw->PopClipRect();
        }
        ImGui::End();
        draw_frame();
        ImGui::PopStyleVar(2);
        const bool over_palette=g_mx>=card_a.x&&g_mx<card_b.x&&g_my>=card_a.y&&g_my<card_b.y;
        const bool on_stage=ps_mouse_allowed() && !over_frame && g_my>=stage_top && g_my<dock_y && !over_palette;
        if(mode_at_layout==s.mode && tab_at_layout==s.tab && on_stage) {
            if(rmb)studio.orbit_camera(dx*turn,dy*turn*.85f);
            else if(mmb)studio.pan_camera(-dx*turn*.67f,dy*turn*.67f);
            if(s.wheel_delta!=0)studio.zoom_camera(-s.wheel_delta*.55f);
        }
        s.previous_lmb=lmb;s.wheel_delta=0;s.select_id.clear();
        ImGui::PopStyleColor(19);ImGui::PopStyleVar(9);io.FontGlobalScale=prev_scale;ImGui::PopFont();
        if (mode_at_layout == s.mode && tab_at_layout == s.tab && page_at_layout == native_garage::page()) {
            s.controls = widgets;
            if (!ps_keeps_focus() && std::none_of(s.controls.begin(), s.controls.end(), [&](const auto &item) { return item.enabled && item.id == s.focus; })) {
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
    // Puts the artwork being placed or edited where the settings say, whichever screen changed them.
    const auto place_artwork=[&] {
        const auto &mesh=studio.mesh_triangles();
        const uint32_t triangle=s.projector_mode?s.projector_triangle:UINT32_MAX;
        const auto changed_transform=[&]{return s.u!=s.last_transform_u||s.v!=s.last_transform_v||s.width!=s.last_transform_w||s.height!=s.last_transform_h||s.rotation!=s.last_transform_rot||s.vinyl_skew!=s.last_vinyl_skew||triangle!=s.last_projector_triangle||s.projector_depth!=s.last_projector_depth||s.projector_angle!=s.last_projector_angle;};
        const auto update_transform=[&](uint32_t id,bool flip){
            s.projector_valid=studio.set_projector_transform(id,triangle,s.u,s.v,s.width,s.height,s.rotation,flip,s.vinyl_skew,s.projector_depth,s.projector_angle);
            s.last_transform_u=s.u;s.last_transform_v=s.v;s.last_transform_w=s.width;s.last_transform_h=s.height;s.last_transform_rot=s.rotation;
            s.last_vinyl_skew=s.vinyl_skew;s.last_projector_triangle=triangle;s.last_projector_depth=s.projector_depth;s.last_projector_angle=s.projector_angle;
        };
        // Which way up the panel under the artwork is drawn. Retail UV islands can be
        // rotated and reflected, so 0 degrees there is rarely upright on the car.
        const auto upright=[&](float &angle,bool &mirrored){
            if(triangle>=mesh.size())return false;
            using namespace paint_studio::projection;
            Frame panel;
            if(!frame(mesh,triangle,s.u,s.v,panel,false,surface_of(mesh[triangle])))return false;
            const auto camera=studio.get_camera_basis();
            const V3 down=std::abs(panel.normal[1])<.8f ? V3{0,-1,0} : mul(vec(camera.up),-1);
            const float turn=std::atan2(-dot(down,panel.right),dot(down,panel.down));
            angle=turn*57.2957795f;
            mirrored=dot(add(mul(panel.right,std::cos(turn)),mul(panel.down,std::sin(turn))),vec(camera.right))<0;
            return true;
        };
        // New artwork takes its size from the panel under the pointer until the player
        // sets it by hand, and keeps the player's turn and flip from panel to panel.
        const auto settle_on_panel=[&]{
            if(!s.projector_mode||triangle>=mesh.size())return;
            const auto surface=surface_of(mesh[triangle]);
            if(s.panel_height>0&&s.width==s.fitted_width&&s.height==s.fitted_height){s.width=s.panel_width;s.height=s.panel_height;}
            s.panel_height=0;
            if(surface!=paint_studio::PaintSurface::Body)if(const float fit=studio.surface_height(surface)*paint_studio::Studio::kBumperArtworkFit;s.height>fit){
                s.panel_width=s.width;s.panel_height=s.height;
                s.width=std::max(.01f,s.width*fit/s.height);s.height=std::max(.01f,fit);
                s.fitted_width=s.width;s.fitted_height=s.height;
            }
            float angle;bool mirrored;
            if(!upright(angle,mirrored))return;
            const bool fresh=s.rotation==0&&!s.transform_flip;
            const float turned=fresh?0.f:(s.upright_flip?-1.f:1.f)*std::remainder(s.rotation-s.upright_rotation,360.f);
            const bool flipped=!fresh&&s.transform_flip!=s.upright_flip;
            s.rotation=std::remainder(angle+(mirrored?-turned:turned),360.f);
            s.transform_flip=mirrored!=flipped;
            s.upright_rotation=angle;s.upright_flip=mirrored;s.upright_triangle=triangle;
        };
        if(s.mode==PaintMode::Placement){
            const paint_studio::Studio::Batch one_repaint(studio);
            // On the centre line there is no other side to mirror to: one copy until it moves off again.
            if(s.position_valid&&changed_transform())if(const bool mirror=s.mirror_mode!=0&&(!s.projector_mode||studio.mirror_fits(triangle,s.u,s.v));mirror!=s.mirror) {
                if(s.preview_layer){studio.cancel_edit();s.preview_layer=0;}
                s.mirror=mirror;s.last_transform_u=-1;
            }
            if(s.position_valid && !s.preview_layer && changed_transform()&&studio.begin_edit()){
                settle_on_panel();
                s.preview_layer=s.text_placement?studio.add_text_layer(s.text,s.u,s.v,s.width,s.height,s.rotation,s.text_fill,s.mirror,s.text_style):studio.add_stripe_or_decal(kPaintShapes[s.selected_shape].shape,s.u,s.v,s.width,s.height,s.rotation,s.art_color,s.mirror);
                if (!s.preview_layer)studio.cancel_edit();
                else if(s.mirror)studio.set_mirror_readable(s.preview_layer,s.mirror_mode==1||(s.mirror_mode==3&&s.text_placement));
                s.last_transform_u=-1;
            }
            if(s.preview_layer&&changed_transform()){
                if(triangle!=s.last_projector_triangle)settle_on_panel();
                update_transform(s.preview_layer,s.transform_flip);
                if(!s.projector_valid){studio.cancel_edit();s.preview_layer=0;}
            }
        } else {
            if(s.projector_mode&&s.upright_triangle!=triangle&&upright(s.upright_rotation,s.upright_flip))s.upright_triangle=triangle;
            if(changed_transform())update_transform(s.selected_layer,s.transform_flip);
        }
    };
    const auto place_ready=[&]{return s.projector_valid&&(s.mode==PaintMode::LayerEdit||(s.position_valid&&s.preview_layer!=0&&(s.anchor_locked||s.last_input_pad)));};
    const auto place_commit=[&] {
        if(s.mode==PaintMode::LayerEdit){studio.commit_edit();ps_mode(PaintMode::Browse);return;}
        if(s.mirror&&s.mirror_mode==3)studio.unlink_mirror(s.preview_layer);
        const bool one_side=!s.mirror&&studio.mirror_fits(s.projector_triangle,s.u,s.v);
        if(studio.commit_edit()){s.selected_layer=s.preview_layer;s.preview_layer=0;ps_mode(PaintMode::Browse,s.text_placement?"":kPaintShapes[s.selected_shape].id);ps_show_toast(one_side?"Added to this side only. Turn on Mirror to do both sides.":"Artwork added");}
    };
    const auto next_mirror=[&] {
        if(s.sheet) {  // both read, reflected, this side only
            if(s.mirror_mode==1)studio.set_mirror_readable(s.selected_layer,false);
            else if(s.mirror_mode==2)studio.set_mirrored(s.selected_layer,false);
            else {studio.set_mirrored(s.selected_layer,true);studio.set_mirror_readable(s.selected_layer,true);}
            s.mirror_mode=(s.mirror_mode+1)%3;s.mirror=s.mirror_mode!=0;
        } else if(s.mode==PaintMode::LayerEdit) {
            if(s.mirror){s.mirror_mode=s.mirror_mode==1?2:1;studio.set_mirror_readable(s.selected_layer,s.mirror_mode==1);}
        } else {
            if(s.preview_layer){studio.cancel_edit();s.preview_layer=0;}
            s.mirror_mode=(s.mirror_mode+1)%4;s.mirror=s.mirror_mode!=0;
        }
        s.last_transform_u=-1;
    };
    if(!studio.hud_hidden()) {
        zoom(library_page?(s.library_page==2?1.f:1.2f):kPanelZoom);
        const float compact_height=std::min(dock_y-panel_top,(no_parts?146.f:s.mode==PaintMode::Color?692.f:s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit?(s.sheet?824.f:694.f):s.tab==PaintTab::Finish?(s.wear_open||finish_properties_open?680.f:555.f):s.tab==PaintTab::Presets?600.f:s.tab==PaintTab::Vinyl?650.f:s.tab==PaintTab::Files?560.f:650.f)*px);
        if(!modal&&(!placing||!ps_on_car())) {
        if(window(library_page?"##GalleryBrowsePane":"##PaintShopDock",library_page?32*px:w-408*px,
                  panel_top,library_page?1120*px:376*px,
                  library_page?std::min(754*px,860*unit-panel_top):compact_height)) {
            at(18,14);panel_title(direct_garage?(parts?(part_selection.category.empty()?"PARTS":part_selection.category.c_str()):"GARAGE"):library_page?(s.library_page==2?"COMMUNITY DESIGNS":s.library_page==1?"SHARED WITH ME":s.library_page==3?"STOCK LIVERIES":s.library_page==4?"THIS ROOM":"MY DESIGNS"):s.tab==PaintTab::Base?(s.mode==PaintMode::Color?"COLOR PICKER":"BODY COLOR"):s.tab==PaintTab::Finish&&!s.wear_open?"PAINT FINISHES":kPaintTabLabels[static_cast<int>(s.tab)]);
            if(!direct_garage&&!library_page&&s.tab!=PaintTab::Base)divider();
            if(direct_garage) {
                divider();
                const auto condition=native_garage::inspect_condition();
                if(parts) {
                    const auto options=paint_shop_reference_cards::category_parts(garage_parts,part_selection);
                    if(options.empty()){
                        ImGui::TextWrapped("%s",garage_parts.empty()?"No compatible mechanical parts available.":garage_parts.front().detail.c_str());
                        if(button("garage_empty_return","Back to garage",{-1,34*px}))native_garage::set_page(native_garage::Page::Garage);
                    }
                    const unsigned begin=part_selection.page*4,end=std::min(begin+4,unsigned(options.size()));
                    const native_garage::PartStatus *selected=nullptr;
                    for(unsigned i=begin;i<end;++i){
                        const auto &part=*options[i];
                        const auto id="garage_part_"+std::to_string(part.part_key);
                        if(button(id,part.installed.c_str(),{-1,42*px},true,part_selection.focused==part.part_key)){
                            part_selection.focused=part.part_key;
                            inspect_part(part);
                        }
                        if((s.last_input_pad||s.keyboard_nav)?s.focus==id:ImGui::IsItemHovered())
                            part_selection.focused=part.part_key;
                        if(part.inspection_only)ImGui::TextDisabled("Original component");
                        else if(part.already_installed)ImGui::TextDisabled("Installed");
                        else if(part.can_install)ImGui::TextDisabled("Compatible · $%d",part.price);
                        else ImGui::TextDisabled("Inspect availability");
                        if(part_selection.focused==part.part_key)selected=&part;
                    }
                    if(options.size()>4){
                        if(button("garage_parts_prev","Previous",{116*px,34*px},begin>0)){
                            --part_selection.page;part_selection.focused=options[begin-4]->part_key;
                        }
                        ImGui::SameLine();ImGui::TextDisabled("%u / %u",begin/4+1,unsigned((options.size()+3)/4));
                        ImGui::SameLine();
                        if(button("garage_parts_next","Next",{116*px,34*px},end<options.size())){
                            ++part_selection.page;part_selection.focused=options[end]->part_key;
                        }
                    }
                    if(selected){
                        divider();
                        if(condition.available)ImGui::TextDisabled("Vehicle condition   %.0f%%",condition.condition*100.f);
                        if(button("garage_part_preview",selected->inspection_only?"Inspect fitted component":"Inspect upgrade",{-1,42*px}))
                            inspect_part(*selected);
                        ImGui::TextWrapped("%s",selected->detail.c_str());
                    }
                } else {
                    property("Vehicle",shown_car(studio.car_stem()));property("Design",studio.title());
                    property("Material",studio.active_finish()==FinishKind::Solid?"Gloss enamel":paint_studio::finish_kind_name(studio.active_finish()));
                    if(condition.available){char pct[16];std::snprintf(pct,sizeof(pct),"%.0f%%",condition.condition*100.f);property("Condition",pct);}
                    divider();
                    if(button("garage_open_paint","Paint Shop",{-1,44*px},true,true)){native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,PaintTab::Base);}
                    if(button("garage_open_parts","Parts",{-1,44*px})){native_garage::set_page(native_garage::Page::Parts);ps_mode(PaintMode::Browse);}
                    if(button("garage_open_designs","Design Library",{-1,44*px})){native_garage::set_page(native_garage::Page::PaintShop);ps_switch_tab(studio,PaintTab::Library);}
                    divider();const auto cars=native_garage::vehicles();
                    if(native_garage::live_owner())ImGui::TextDisabled("Switch vehicles in Career");
                    else if(button("garage_change_vehicle",s.vehicle_picker?"Close vehicle list":"Change vehicle",{-1,34*px}))s.vehicle_picker=!s.vehicle_picker;
                    if(!native_garage::live_owner())for(const auto &car:cars)if(s.vehicle_picker||car.selected){
                        if(button("garage_vehicle_"+std::to_string(car.slot),shown_car(car.car_stem).c_str(),{-1,38*px},true,car.selected)){
                            if(!car.selected){std::string error;const bool ok=native_garage::select_owned_car(car.slot,error);ps_result(ok,"Vehicle selected",error);s.vehicle_picker=false;}
                            else s.vehicle_picker=!s.vehicle_picker;
                        }
                    }
                }
            } else if(s.mode==PaintMode::Color) {
                ImVec4 c=ps_rgba(s.candidate);float rgb[3]={c.x,c.y,c.z};
                float hue,saturation,value;ImGui::ColorConvertRGBtoHSV(c.x,c.y,c.z,hue,saturation,value);
                at(83,58);const ImVec2 wheel_pos=ImGui::GetCursorScreenPos();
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
                at(22,280);if(button("ps_color_hsv","HSV",{104*px,34*px},true,!s.rgb_edit))s.rgb_edit=false;
                at(134,280);if(button("ps_color_rgb","RGB",{104*px,34*px},true,s.rgb_edit))s.rgb_edit=true;
                at(246,280);if(button("ps_hex_input","HEX",{108*px,34*px}))ps_mode(PaintMode::Hex,"ps_hex_done");
                auto channel=[&](float y,const char *id,const char *name,float &v,float hi,const char *fmt){
                    at(22,y);ImGui::SetNextItemWidth(190*px);return slider(id,name,v,0,hi,fmt);};
                if(s.rgb_edit){float red=rgb[0]*255,green_value=rgb[1]*255,blue=rgb[2]*255;
                    bool changed=channel(326,"ps_red","Red",red,255,"%.0f");
                    changed|=channel(366,"ps_green","Green",green_value,255,"%.0f");
                    changed|=channel(406,"ps_blue","Blue",blue,255,"%.0f");
                    if(changed){s.candidate=ps_color(red/255,green_value/255,blue/255);ps_sync_hex();}
                }else{float hv=hue*360,sv=saturation*100,vv=value*100;
                    bool changed=channel(326,"ps_hue","Hue",hv,360,"%.0f");
                    changed|=channel(366,"ps_sat","Saturation",sv,100,"%.0f%%");
                    changed|=channel(406,"ps_val","Value",vv,100,"%.0f%%");
                    if(changed){ImGui::ColorConvertHSVtoRGB(hv/360,sv/100,vv/100,rgb[0],rgb[1],rgb[2]);s.candidate=ps_color(rgb[0],rgb[1],rgb[2]);ps_sync_hex();}
                }
                at(22,448);divider();
                auto chip=[&](float x,const char *name,const char *id,uint32_t rgba){
                    at(x,462);ImGui::TextDisabled("%s",name);at(x,488);color_widget(id,rgba,{160*px,32*px});
                    at(x,526);ImGui::Text("#%02X%02X%02X",paint_studio::rgba_r(rgba),paint_studio::rgba_g(rgba),paint_studio::rgba_b(rgba));
                };
                chip(22,"Current","##current",ps_region_color(studio));chip(192,"Preview","##candidate",s.candidate);
                const bool favorite=std::find(s.favorite_colors.begin(),s.favorite_colors.end(),s.candidate)!=s.favorite_colors.end();
                at(22,564);if(button("ps_custom_favorite",favorite?"Remove favorite":"Add favorite",{162*px,34*px},true,favorite)){
                    if(favorite)s.favorite_colors.erase(std::remove(s.favorite_colors.begin(),s.favorite_colors.end(),s.candidate),s.favorite_colors.end());
                    else if(s.favorite_colors.size()<36)s.favorite_colors.push_back(s.candidate);
                    else ps_show_toast("Palette favorites are full");ps_save_palette_preferences(studio);
                }
                at(192,564);if(button("ps_custom_eyedropper",s.color_sampling?"Cancel picker":"Eyedropper",{162*px,34*px},true,s.color_sampling)){if(s.color_sampling)s.color_sampling=false;else ps_begin_color_sampling(studio);}
                at(22,608);if(button("ps_custom_apply","Apply",{162*px,40*px},!s.color_sampling)){ps_apply_color(studio,s.candidate);ps_mode(PaintMode::Browse);}
                at(192,608);if(button("ps_custom_cancel","Cancel",{162*px,40*px}))ps_cancel(studio);
                if(s.mode==PaintMode::Color&&!s.color_sampling)ps_preview_color(studio,s.candidate);
            } else if(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit) {
                const auto &mesh=studio.mesh_triangles();
                std::string target=s.sheet?"Wrapped over the whole car":!s.projector_mode?"All artwork":s.projector_triangle<mesh.size()
                    ?ps_clean_panel_name(mesh[s.projector_triangle].part_name):"Choose a part to paint";
                if(s.projector_mode&&s.projector_triangle<mesh.size())if(const auto surface=surface_of(mesh[s.projector_triangle]);surface!=paint_studio::PaintSurface::Body){
                    static std::string mirror_key;static bool mirrors=false;
                    if(const auto key=studio.car_stem()+paint_studio::surface_name(surface);key!=mirror_key){mirror_key=key;mirrors=studio.surface_mirrors(surface);}
                    target=ps_surface_label(surface);
                    if(mirrors)target+="\nThis bumper mirrors its artwork side to side";
                }
                at(22,56);ImGui::TextWrapped("%s",target.c_str());
                float down=0;  // a vinyl's colors come first
                if(s.sheet) {
                    const auto layers=studio.layers();
                    const auto layer=std::find_if(layers.begin(),layers.end(),[&](const auto &l){return l.id==s.selected_layer;});
                    if(layer!=layers.end()&&!layer->vinyl_colors.empty()) {
                        down=130;
                        s.vinyl_part=std::min(s.vinyl_part,layer->vinyl_colors.size()-1);
                        at(22,92);ImGui::TextDisabled("Colors");
                        for(size_t n=0;n<layer->vinyl_colors.size()&&n<6;++n) {
                            at(104+float(n)*42,88);ImGui::PushID(int(n));
                            const bool hit=color_widget("##vinylPart",layer->vinyl_colors[n],{38*px,24*px},s.vinyl_part==n);ImGui::PopID();
                            if(register_item("ps_vinyl_part_"+std::to_string(n),("Color "+std::to_string(n+1)).c_str(),"swatch",true,s.vinyl_part==n,hit))s.vinyl_part=n;
                        }
                        for(int n=0;n<36;++n) {
                            at(22+float(n%12)*28,120+float(n/12)*29);ImGui::PushID(100+n);
                            const bool on=layer->vinyl_colors[s.vinyl_part]==kPaintColors[n];
                            const bool hit=color_widget("##vinylColor",kPaintColors[n],{25*px,25*px},on);ImGui::PopID();
                            if(register_item("ps_vinyl_color_"+std::to_string(n),kPaintColorNames[n],"swatch",true,on,hit))studio.set_vinyl_color(layer->id,s.vinyl_part,kPaintColors[n]);
                        }
                    }
                }
                const float sw=185*px;
                auto parameter=[&](float y,const char *id,const char *label,float &v,float low,float high,const char *fmt){at(22,y+down);ImGui::SetNextItemWidth(sw);return slider(id,label,v,low,high,fmt);};
                parameter(94,"ps_vinyl_u","Position X",s.u,0,1,"%.3f");
                parameter(134,"ps_vinyl_v","Position Y",s.v,0,1,"%.3f");
                parameter(174,"ps_vinyl_rot","Rotation",s.rotation,-180,180,"%.0f deg");
                const float old_width=s.width,old_height=s.height;
                const bool width_changed=parameter(214,"ps_vinyl_w","Width",s.width,.01f,s.sheet?2.f:1.f,"%.3f");
                const bool height_changed=parameter(254,"ps_vinyl_h","Height",s.height,.01f,s.sheet?2.f:1.f,"%.3f");
                if(s.aspect_locked){const float most=s.sheet?2.f:1.f;if(width_changed)s.height=std::clamp(old_height*s.width/old_width,.01f,most);else if(height_changed)s.width=std::clamp(old_width*s.height/old_height,.01f,most);}
                parameter(294,"ps_vinyl_skew","Skew",s.vinyl_skew,-1,1,"%.2f");
                at(22,334+down);if(toggle("ps_vinyl_aspect","Lock aspect",s.aspect_locked,{162*px,34*px}))s.aspect_locked=!s.aspect_locked;
                at(192,334+down);if(toggle("ps_vinyl_flip","Flip",s.transform_flip,{162*px,34*px})){s.transform_flip=!s.transform_flip;s.last_transform_u=-1;}
                if(s.mode==PaintMode::Placement){
                    at(22,374+down);if(button("ps_vinyl_projection",s.projector_mode?"Paint on: car":"Paint on: flat sheet",{332*px,34*px})){if(s.preview_layer){studio.cancel_edit();s.preview_layer=0;}s.projector_mode=!s.projector_mode;s.last_transform_u=-1;}
                    constexpr const char* mirrors[]={"Mirror: off","Mirror: readable pair","Mirror: exact reflection","Mirror: independent copy"};
                    at(22,414+down);if(button("ps_vinyl_mirror",mirrors[s.mirror_mode],{332*px,34*px}))next_mirror();
                } else if(s.sheet) {
                    constexpr const char *both[]={"Mirror: this side only","Mirror: both sides read","Mirror: exact reflection"};
                    at(22,374+down);if(button("ps_vinyl_mirror_mode",both[s.mirror_mode],{332*px,34*px}))next_mirror();
                } else if(s.mirror){
                    at(22,374+down);if(button("ps_vinyl_mirror_mode",s.mirror_mode==1?"Mirror: readable pair":"Mirror: exact reflection",{332*px,34*px}))next_mirror();
                    at(22,414+down);if(button("ps_vinyl_unlink","Unlink pair",{332*px,34*px})){if(studio.unlink_mirror(s.selected_layer))s.mirror=false;}
                }
                if(s.projector_mode){parameter(454,"ps_vinyl_depth","Wrap depth",s.projector_depth,.005f,1,"%.3f");parameter(494,"ps_vinyl_angle","Wrap angle",s.projector_angle,1,89,"%.0f deg");}
                at(22,538+down);if(button("ps_transform_camera","Camera",{332*px,34*px}))begin_camera();
                place_artwork();
                if(s.mode==PaintMode::Placement) {
                    at(22,578+down);if(button("ps_stamp_vinyl","Place artwork",{332*px,40*px},place_ready()))place_commit();
                } else {
                    at(22,578+down);if(button("ps_transform_apply","Done",{332*px,40*px},place_ready()))place_commit();
                }
                at(22,622+down);if(button("ps_transform_cancel","Cancel",{332*px,40*px}))ps_cancel(studio);
            } else if(s.tab==PaintTab::Finish) {
                if(s.wear_open) {
                    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,5*px});
                    if(button("ps_wear_back","Return to finishes",{0,32*px},true)) { ps_cancel_preview(studio);s.wear_open=false; }
                    ImGui::TextColored(accent,"WEAR AND SCRATCHES");
                    const bool previewing=s.wear_preview;
                    if(!previewing){
                        paint_studio::WearSettings existing;
                        if(s.wear_edit_id&&!studio.wear_settings(s.wear_edit_id,existing))s.wear_edit_id=0;
                        if(button("ps_wear_new","New wear layer",{0,32*px})){s.wear_edit_id=0;s.wear_opacity=1.f;}

                        for(const auto &layer:studio.layers()){
                            paint_studio::WearSettings authored;
                            if(!studio.wear_settings(layer.id,authored))continue;
                            if(button("ps_wear_layer_"+std::to_string(layer.id),layer.name.c_str(),{0,32*px},!layer.locked,s.wear_edit_id==layer.id)) {
                                s.wear_edit_id=layer.id;s.wear=authored;s.wear_opacity=layer.opacity;s.paint_target=authored.part;
                            }
                        }
                        ImGui::NewLine();
                    }
                    const char *wear_labels[]={"Oxidation / rust","Primer chips","Surface scuffs"};
                    for(int n=0;n<3;++n){const auto k=static_cast<paint_studio::WearKind>(n);
                        if(button("ps_wear_preset_"+std::to_string(n),wear_labels[n],{-1,46*px},!previewing,s.wear.kind==k))s.wear.kind=k;
                        const auto a=ImGui::GetItemRectMin();
                        paint_ui::kit::DrawMaterialTile(ImGui::GetWindowDrawList(),{a.x+6*px,a.y+5*px},{a.x+62*px,a.y+41*px},6+n,IM_COL32_WHITE,px,materials_tex);
                    }

                    if(button("ps_wear_target",s.paint_target.empty()?"All body panels":s.paint_target.c_str(),{0,32*px},!previewing))ps_mode(PaintMode::PartTarget,"ps_target_all");
                    ImGui::BeginDisabled(previewing);
                    ImGui::SetNextItemWidth(185*px);slider("ps_wear_amount","Coverage",s.wear.amount,0.f,1.f,"%.2f",!previewing);
                    ImGui::SetNextItemWidth(185*px);slider("ps_wear_scale","Pattern scale",s.wear.scale,.5f,8.f,"%.2f",!previewing);
                    ImGui::SetNextItemWidth(185*px);slider("ps_wear_opacity","Opacity",s.wear_opacity,0.f,1.f,"%.2f",!previewing);
                    float seed=static_cast<float>(s.wear.seed%65536u);ImGui::SetNextItemWidth(185*px);
                    if(slider("ps_wear_seed","Seed",seed,0.f,65535.f,"%.0f",!previewing))s.wear.seed=static_cast<uint32_t>(std::lround(seed));
                    ImGui::EndDisabled();
                    if(previewing){
                        if(button("ps_wear_apply","Apply wear",{185*px,36*px})){
                            const bool ok=studio.commit_edit();s.wear_preview=false;
                            if(ok){s.wear_edit_id=s.wear_candidate_id;s.selected_layer=s.wear_candidate_id;}
                            s.wear_candidate_id=0;ps_result(ok,"Wear added","The wear could not be added");
                        }
                        if(button("ps_wear_cancel","Cancel preview",{165*px,36*px}))ps_cancel_preview(studio);
                    }else if(button("ps_wear_preview","Preview wear",{185*px,36*px},s.scalar_id.empty())){
                        s.wear.part=s.paint_target;
                        if(studio.begin_edit()){
                            uint32_t id=s.wear_edit_id;
                            if(id){if(!studio.update_wear_layer(id,s.wear))id=0;}
                            else id=studio.add_wear_layer(s.wear);
                            if(id&&studio.set_layer_opacity(id,s.wear_opacity)){
                                s.wear_candidate_id=id;s.wear_preview=true;s.focus="ps_wear_apply";
                            }else{studio.cancel_edit();ps_show_toast("No wear here. This part shares its paint, or the layer is locked.");}
                        }
                    }
                    ImGui::TextWrapped("This is only for looks. Crash damage is separate.");
                    ImGui::PopStyleVar();
                } else {
                    struct FinishCard{FinishKind kind;const char *id,*label;int tile;};
                    constexpr FinishCard cards[]={{FinishKind::Solid,"ps_finish_solid","Gloss",0},{FinishKind::Matte,"ps_finish_matte","Matte",1},
                        {FinishKind::Metallic,"ps_finish_metallic","Metallic",2},{FinishKind::Pearl,"ps_finish_pearl","Pearl",3},
                        {FinishKind::Iridescent,"ps_finish_iridescent","Iridescent",-1},{FinishKind::Chrome,"ps_finish_chrome","Chrome",4},{FinishKind::Rust,"ps_finish_rust","Weathered",5}};
                    bool preview=false;
                    const auto *part=ps_part_target(s.paint_target);
                    if(part&&(is_unglossed(part->part)||!studio.part_coats()[part->part].painted)){
                        at(22,60);ImGui::PushTextWrapPos(354*px);
                        ImGui::TextWrapped(is_unglossed(part->part)?"This part can only change colour. Pick another part to change its finish.":"Paint this bumper first, then choose its finish.");
                        ImGui::PopTextWrapPos();
                        at(22,120);if(button("ps_finish_body","Change the body finish",{332*px,34*px})){s.paint_target.clear();s.focus="ps_finish_solid";}
                    }else for(int i=0;i<7;++i){const auto &card=cards[i];at(22+(i%4)*84,56+(i/4)*102);
                        const auto a=ImGui::GetCursorScreenPos();const bool fire=button(card.id,"##finish",{80*px,96*px},true,(part?ps_part_finish(studio,*part):studio.active_finish())==card.kind);
                        widgets.back().label=card.label;auto *draw=ImGui::GetWindowDrawList();
                        const auto color=ps_region_color(studio);
                        const auto tint=IM_COL32(paint_studio::rgba_r(color),paint_studio::rgba_g(color),paint_studio::rgba_b(color),255);
                        if(materials_tex&&card.tile>=0)paint_ui::kit::DrawMaterialTile(draw,{a.x+6*px,a.y+8*px},{a.x+74*px,a.y+64*px},card.tile,tint,px,materials_tex);
                        else paint_shop_reference_cards::material_sample(draw,{a.x+40*px,a.y+36*px},25*px,color,card.kind);
                        const auto ts=font->CalcTextSizeA(16*px,FLT_MAX,0,card.label);paint_ui::kit::DrawShadowedText(draw,font,16*px,{a.x+40*px-ts.x*.5f,a.y+72*px},paint_ui::tokens::col_text_primary(),card.label,px);
                        if(fire&&part){studio.set_applied_comparison(false);const auto rgba=color;ps_apply_part(studio,*part,rgba,card.kind);s.suppress_preview=true;}
                        else if(fire){studio.set_applied_comparison(false);ps_paint_body(studio,studio.color_rgba(),card.kind,true);s.suppress_preview=true;}
                        else if(!studio.applied_comparison()&&((!s.last_input_pad&&!s.keyboard_nav&&ImGui::IsItemHovered())||((s.last_input_pad||s.keyboard_nav)&&s.focus==card.id&&!s.suppress_preview))&&!consumed){
                            if(part)ps_preview_part(studio,*part,color,card.kind);else ps_preview_body(studio,studio.color_rgba(),card.kind,true);
                            preview=true;}
                    }
                    if(!preview)ps_cancel_preview(studio);
                    at(22,264);heading("LIGHTING",16.f);
                    using Light=paint_studio::PreviewLighting;const auto lighting=studio.preview_lighting();
                    at(22,291);if(button(lighting==Light::Daylight?"ps_light_preview":"ps_light_garage","Garage",{162*px,32*px},true,lighting==Light::Garage))studio.set_preview_lighting(Light::Garage);
                    at(192,291);if(button(lighting==Light::Daylight?"ps_light_daylight":"ps_light_preview","Daylight",{162*px,32*px},true,lighting==Light::Daylight))studio.set_preview_lighting(Light::Daylight);
                    at(22,329);if(button("ps_light_night","Night",{162*px,32*px},true,lighting==Light::Night))studio.set_preview_lighting(Light::Night);
                    at(192,329);if(button("ps_light_neutral","Neutral",{162*px,32*px},true,lighting==Light::Neutral))studio.set_preview_lighting(Light::Neutral);
                    at(22,367);if(button("ps_compare_applied",studio.applied_comparison()?"Return to working":"Compare applied",{332*px,34*px},studio.has_applied_preview(),studio.applied_comparison()))studio.set_applied_comparison(!studio.applied_comparison());
                    at(22,408);if(button("ps_wear_open","Wear and scratches",{162*px,34*px})){studio.set_applied_comparison(false);ps_cancel_preview(studio);ps_body_target();s.wear_open=true;}
                    at(192,408);if(button("ps_finish_properties",finish_properties_open?"Hide properties":"Finish settings",{162*px,34*px})){finish_properties_open=!finish_properties_open;if(finish_properties_open)s.focus="ps_roughness";}
                    at(22,449);if(button("ps_keep_rust",studio.keep_rust()?"Keep rust: On":"Keep rust: Off",{162*px,34*px},studio.can_keep_rust(),studio.keep_rust())){
                        studio.set_applied_comparison(false);ps_cancel_preview(studio);studio.set_keep_rust(!studio.keep_rust());}
                    if(native_garage::live_owner()){at(192,457);ImGui::TextDisabled("Live Career damage");}
                    const bool second_color=!part&&studio.active_finish()==FinishKind::Iridescent;
                    if(!finish_properties_open&&!second_color){
                        const auto color=ps_region_color(studio);
                        at(22,498);color_widget("##finish_chip",color,{34*px,30*px});ImGui::SameLine();
                        ImGui::Text("%s   #%06X",paint_studio::finish_kind_name(part?ps_part_finish(studio,*part):studio.active_finish()),unsigned(color>>8));
                    }
                    if(!finish_properties_open&&second_color){
                        auto material=studio.base_material();
                        const auto color=ps_region_color(studio);
                        float h,sat,val,r,g,b;ImGui::ColorConvertRGBtoHSV(paint_studio::rgba_r(color)/255.f,paint_studio::rgba_g(color)/255.f,paint_studio::rgba_b(color)/255.f,h,sat,val);
                        ImGui::ColorConvertHSVtoRGB(std::fmod(h+material.metallic,1.f),.85f,std::max(val,.55f),r,g,b);
                        at(22,496);ImGui::ColorButton("##second_color",{r,g,b,1},ImGuiColorEditFlags_NoTooltip,{34*px,26*px});ImGui::SameLine();
                        ImGui::SetNextItemWidth(170*px);const bool changed=slider("ps_second_color","Second color",material.metallic,0,1,"");
                        if(s.scalar_id.empty()&&ImGui::IsItemActivated())studio.begin_edit();
                        if(changed){studio.set_applied_comparison(false);studio.set_base_material(material);}
                        if(s.scalar_id.empty()&&ImGui::IsItemDeactivated()&&studio.edit_active())studio.commit_edit();
                    }
                    if(finish_properties_open){auto material=studio.base_material();
                        auto adjust_material=[&](const char *id,const char *label,float &v){ImGui::SetNextItemWidth(190*px);const bool changed=slider(id,label,v,0,1,"%.2f");
                            if(s.scalar_id.empty()&&ImGui::IsItemActivated())studio.begin_edit();if(changed){studio.set_applied_comparison(false);studio.set_base_material(material);}if(s.scalar_id.empty()&&ImGui::IsItemDeactivated()&&studio.edit_active())studio.commit_edit();};
                        at(22,492);adjust_material("ps_roughness","Roughness",material.roughness);adjust_material("ps_metallic",material.effect==3?"Second color":"Metallic",material.metallic);adjust_material("ps_clearcoat","Clearcoat",material.clearcoat);
                    }
                }
            } else if(s.tab==PaintTab::Presets) {
                static constexpr const char *presets[]={"racing_stripes","two_tone","side_stripes","m3_gtr","reset_stock","start_blank"};
                static constexpr const char *labels[]={"Racing stripes","Two-tone","Side stripes","M3 GTR","Restore stock","Start blank"};
                static constexpr const char *ids[]={"ps_preset_racing_stripes","ps_preset_two_tone","ps_preset_side_stripes","ps_preset_m3_gtr","ps_preset_reset_stock","ps_preset_start_blank"};
                const auto *gtr=ps_m3_gtr();
                for(int i=0;i<6;++i){
                    if(i==3&&!gtr)continue;  // needs the vinyl pack it comes in
                    const bool clicked=button(ids[i],"##preset",{-1,60*px});
                    widgets.back().label=labels[i];
                    const auto a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();
                    auto *draw=ImGui::GetWindowDrawList();
                    paint_ui::kit::DrawPresetSample(draw,{a.x+8*px,a.y+8*px},px,i,studio.color_rgba());
                    if(i==3)if(const uint32_t picture=ps_library_thumb(uint32_t(gtr-vinyl::Packs::instance().items().data())))
                        draw->AddImage(static_cast<ImTextureID>(picture),{a.x+34*px,a.y+8*px},{a.x+78*px,a.y+52*px});
                    const bool focused=ImGui::IsItemHovered()||((s.keyboard_nav||s.last_input_pad)&&s.focus==ids[i]);
                    const auto tint=focused?paint_ui::tokens::col_amber_bright():paint_ui::tokens::col_text_primary();
                    paint_ui::kit::DrawShadowedText(draw,font,16*px,{a.x+120*px,a.y+22*px},tint,labels[i],px);
                    draw->AddLine({b.x-21*px,a.y+25*px},{b.x-16*px,a.y+30*px},tint,px);
                    draw->AddLine({b.x-16*px,a.y+30*px},{b.x-21*px,a.y+35*px},tint,px);
                    if(clicked){s.pending_preset=presets[i];s.pending_stock=0;s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");}
                }
                divider();heading("STOCK LIVERIES",17.f);
                for(const auto &stock:studio.stock_paints()){
                    const std::string id="ps_stock_"+std::to_string(stock.vehicle_id);
                    const std::string label=stock.label.empty()?stock.tex_name:stock.label;
                    if(button(id,label.c_str(),{-1,38*px})){s.pending_stock=stock.vehicle_id;s.pending_preset.clear();s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");}
                }
            } else if(s.tab==PaintTab::Vinyl) {
                const float bw=162*px;
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,5*px});
                auto &packs=vinyl::Packs::instance();
                const auto shelves=ps_vinyl_shelves();
                auto shelf=std::find(shelves.begin(),shelves.end(),s.vinyl_shelf);
                if(shelf==shelves.end()){shelf=shelves.begin();s.vinyl_shelf=-1;s.vinyl_page=0;}
                const auto turn_shelf=[&](int by){s.vinyl_shelf=shelves[size_t(int(shelf-shelves.begin())+by+int(shelves.size()))%shelves.size()];s.vinyl_page=0;s.vinyl_shelves_open=false;};
                if(button("ps_vinyl_shelf_less","<",{40*px,34*px},shelves.size()>1))turn_shelf(-1);
                ImGui::SameLine();
                const std::string shelf_name=*shelf<0?"Basic shapes":std::string(vinyl::category_name(vinyl::Category(*shelf)))+" ("+std::to_string(packs.in(vinyl::Category(*shelf)).size())+")";
                if(button("ps_vinyl_shelf",shelf_name.c_str(),{236*px,34*px},shelves.size()>1,s.vinyl_shelves_open))s.vinyl_shelves_open=!s.vinyl_shelves_open;
                ImGui::SameLine();if(button("ps_vinyl_shelf_more",">",{40*px,34*px},shelves.size()>1))turn_shelf(1);
                if(s.vinyl_shelves_open) {
                    for(size_t n=0;n<shelves.size();++n) {
                        if(n%2)ImGui::SameLine();
                        const char *name=shelves[n]<0?"Basic shapes":vinyl::category_name(vinyl::Category(shelves[n]));
                        if(button("ps_vinyl_shelf_"+std::to_string(n),name,{bw,34*px},true,shelves[n]==s.vinyl_shelf)){s.vinyl_shelf=shelves[n];s.vinyl_page=0;s.vinyl_shelves_open=false;}
                    }
                } else if(*shelf>=0) {
                    const auto &found=packs.in(vinyl::Category(*shelf));
                    constexpr int per_page=12;
                    const int pages=(int(found.size())+per_page-1)/per_page;
                    s.vinyl_page=std::clamp(s.vinyl_page,0,pages-1);
                    const uint32_t *chosen=nullptr;
                    const float tw=105*px,th=98*px;
                    for(int n=s.vinyl_page*per_page;n<std::min(int(found.size()),(s.vinyl_page+1)*per_page);++n) {
                        if(n%3)ImGui::SameLine();
                        const auto &item=packs.items()[found[size_t(n)]];
                        const auto a=ImGui::GetCursorScreenPos();
                        if(button("ps_vinyl_item_"+std::to_string(n%per_page),"##item",{tw,th},!studio.source_read_only()))chosen=&found[size_t(n)];
                        widgets.back().label=item.name;
                        auto *draw=ImGui::GetWindowDrawList();
                        const ImVec2 mn{a.x+(tw-68*px)*.5f,a.y+5*px},mx{mn.x+68*px,mn.y+68*px};
                        draw->AddRectFilled(mn,mx,IM_COL32(126,130,134,255),3*px);  // dark and light artwork both show on it
                        if(const auto tex=ps_library_thumb(found[size_t(n)]))draw->AddImage(static_cast<ImTextureID>(tex),mn,mx);
                        draw->PushClipRect({a.x+4*px,a.y},{a.x+tw-4*px,a.y+th},true);
                        const auto size=font->CalcTextSizeA(14*px,FLT_MAX,0,item.name.c_str());
                        paint_ui::kit::DrawShadowedText(draw,font,14*px,{a.x+std::max(4*px,(tw-size.x)*.5f),a.y+77*px},paint_ui::tokens::col_text_primary(),item.name.c_str(),px);
                        draw->PopClipRect();
                    }
                    if(pages>1) {
                        if(button("ps_vinyl_page_less","<",{40*px,30*px}))s.vinyl_page=(s.vinyl_page+pages-1)%pages;
                        ImGui::SameLine();
                        if(button("ps_vinyl_page",("Page "+std::to_string(s.vinyl_page+1)+" of "+std::to_string(pages)).c_str(),{236*px,30*px}))s.vinyl_page=(s.vinyl_page+1)%pages;
                        ImGui::SameLine();if(button("ps_vinyl_page_more",">",{40*px,30*px}))s.vinyl_page=(s.vinyl_page+1)%pages;
                    }
                    if(chosen)ps_add_vinyl(studio,packs.items()[*chosen]);
                } else {
                for(int i=0;i<8;++i) {
                    if(i%2)ImGui::SameLine();
                    const auto &shape=kPaintShapes[i];const auto a=ImGui::GetCursorScreenPos();
                    const bool clicked=button(shape.id,"##vinyl",{bw,72*px});
                    widgets.back().label=shape.label;
                    const auto tex=ps_vinyl_thumb(i);auto *draw=ImGui::GetWindowDrawList();
                    const float aspect=shape.w/shape.h;
                    const float ih=std::min(36.f*px,80.f*px/aspect),iw=ih*aspect;
                    const ImVec2 c{a.x+bw*.5f,a.y+24.f*px};
                    if(tex)draw->AddImage(static_cast<ImTextureID>(tex),{c.x-iw*.5f,c.y-ih*.5f},{c.x+iw*.5f,c.y+ih*.5f},
                                         {0,0},{1,1},paint_ui::tokens::col_text_primary());
                    const auto ts=font->CalcTextSizeA(16*px,FLT_MAX,0,shape.label);
                    paint_ui::kit::DrawShadowedText(draw,font,16*px,{c.x-ts.x*.5f,a.y+52.f*px},
                                                    paint_ui::tokens::col_text_primary(),shape.label,px);
                    if(clicked){s.selected_shape=i;s.width=shape.w;s.height=shape.h;s.rotation=0;s.text_placement=false;s.position_valid=false;s.anchor_locked=false;s.preview_layer=0;s.projector_mode=true;s.projector_triangle=UINT32_MAX;s.projector_depth=.25f;s.projector_angle=60.f;s.vinyl_skew=0;s.mirror=false;s.mirror_mode=0;s.transform_flip=false;s.last_transform_u=-1;ps_mode(PaintMode::Placement,"ps_stamp_vinyl");}
                }
                if(button("ps_tab_tools","Brush tools",{0,32*px}))ps_switch_tab(studio,PaintTab::Tools);
                ImGui::SameLine();if(button("ps_tab_text","Text / Numbers",{0,32*px}))ps_switch_tab(studio,PaintTab::Text);
                for(int i=0;i<12;++i){if(i%6)ImGui::SameLine();ImGui::PushID(i);const bool clicked=color_widget("##artColor",kPaintColors[i],{34*px,26*px},s.art_color==kPaintColors[i]);if(register_item("ps_vinyl_swatch_"+std::to_string(i),kPaintColorNames[i],"swatch",true,s.art_color==kPaintColors[i],clicked))s.art_color=kPaintColors[i];ImGui::PopID();}
                if(!packs.has_carbon()){
                    heading("MORE VINYLS",17.f);
                    ImGui::TextWrapped("Download vinyl packs from the Workshop in Mods.");
                }
                heading("MY GROUPS",17.f);
                const bool refresh_groups=button("ps_groups_refresh","Refresh groups",{0,30*px});
                if(!s.reusable_groups_loaded||refresh_groups){s.reusable_groups=studio.reusable_groups();s.reusable_groups_loaded=true;}
                if(s.reusable_groups.empty()){ImGui::TextWrapped("Save artwork as a group in Layers and it shows up here.");}
                else{
                    for(const auto &group:s.reusable_groups){
                        const std::string label=group.name+" ("+std::to_string(group.layer_count)+")";
                        if(button("ps_group_insert_"+group.id,label.c_str(),{200*px,32*px},!studio.source_read_only())){
                            const bool ok=studio.insert_reusable_group(group.id);ps_result(ok,"Group added","This group does not fit this car");
                            if(ok&&!studio.layers().empty())s.selected_layer=studio.layers().back().id;
                        }

                    }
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
                if(button("ps_text_number","Race number",{},!studio.source_read_only())){s.text_style=style;s.text_fill=fill;std::snprintf(s.text,sizeof(s.text),"65");s.text_target=0;ps_mode(PaintMode::Text,"ps_text_done");}
                if(button("ps_text_add","Text / team name",{},!studio.source_read_only())){s.text_style=style;s.text_fill=fill;s.text[0]=0;s.text_target=0;ps_mode(PaintMode::Text,"ps_text_done");}
                if(editing){if(button("ps_text_edit_value","Edit wording",{},enabled)){std::snprintf(s.text,sizeof(s.text),"%s",selected->text.c_str());s.text_target=8;ps_mode(PaintMode::Text,"ps_text_done");}}
                bool changed=false;
                constexpr const char *faces[]={"Block","Condensed","Stencil"};
                const float face_width=(ImGui::GetContentRegionAvail().x-2*ImGui::GetStyle().ItemSpacing.x)/3.f;
                for(int i=0;i<3;++i){
                    if(i)ImGui::SameLine();
                    const auto face=static_cast<paint_studio::TextFace>(i);
                    const bool chosen=style.face==face;
                    const bool clicked=button("ps_text_face_"+std::to_string(i),"##face",{face_width,63*px},enabled,chosen);
                    widgets.back().label=faces[i];
                    const auto a=ImGui::GetItemRectMin();
                    auto *draw=ImGui::GetWindowDrawList();
                    const float cx=a.x+face_width*.5f;
                    const auto tint=!enabled?paint_ui::tokens::col_text_dim(140):chosen?paint_ui::tokens::col_amber_bright():paint_ui::tokens::col_text_primary();
                    paint_ui::kit::DrawFaceSample(draw,{cx,a.y+22*px},px,i,tint);
                    const auto ts=font->CalcTextSizeA(16*px,FLT_MAX,0,faces[i]);
                    paint_ui::kit::DrawShadowedText(draw,font,16*px,{cx-ts.x*.5f,a.y+42*px},tint,faces[i],px);
                    if(clicked){style.face=face;changed=true;}
                }
                ImGui::TextUnformatted("Alignment");
                constexpr const char *align[]={"Left","Center","Right"};
                for(int i=0;i<3;++i){if(i)ImGui::SameLine();if(button("ps_text_align_"+std::to_string(i),align[i],{},enabled,style.align==static_cast<paint_studio::TextAlign>(i))){style.align=static_cast<paint_studio::TextAlign>(i);changed=true;}}
                // Stepped controls keep each controller or mouse click a single undoable adjustment.
                auto adjust=[&](const char *id,const char *label,float &value,float step,float min,float max){
                    const auto prefix=std::string(id);ImGui::Text("%s %.2f",label,value);ImGui::SameLine();
                    if(button(prefix+"_down","-",{},enabled&&value>min)){value=std::max(min,value-step);changed=true;}
                    ImGui::SameLine();if(button(prefix+"_up","+",{},enabled&&value<max)){value=std::min(max,value+step);changed=true;}
                };
                adjust("ps_text_tracking","Tracking",style.tracking,.25f,.25f,3.f);
                adjust("ps_text_fit","Width",style.width,.125f,.25f,1.f);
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
                color_cycle("ps_text_fill","Fill",fill,false);
                color_cycle("ps_text_outline_color","Outline",style.outline_rgba,false);
                color_cycle("ps_text_background","Background",style.background_rgba,true);
                if(button("ps_text_color_current","Use current paint color",{},enabled)){fill=studio.color_rgba();changed=true;}
                float background_alpha=paint_studio::rgba_a(style.background_rgba)/255.f;
                const auto old_alpha=background_alpha;
                adjust("ps_text_background_alpha","Background opacity",background_alpha,.25f,0.f,1.f);
                if(background_alpha!=old_alpha)style.background_rgba=(style.background_rgba&0xFFFFFF00u)|static_cast<uint32_t>(std::lround(background_alpha*255.f));
                if(changed){if(!editing||studio.set_layer_text_style(selected->id,style,fill)){s.text_style=style;s.text_fill=fill;}}
                ImGui::TextWrapped("You can use A-Z, 0-9, # and spaces, up to 64. To change text you already added, pick it in Layers.");
            } else if(s.tab==PaintTab::Layers) {
                if(s.group_preview){
                    ImGui::TextColored(accent,"MOVE GROUP");
                    if(button("ps_group_preview_up","Group up"))studio.move_group(s.selected_layer,1);ImGui::SameLine();
                    if(button("ps_group_preview_down","Group down"))studio.move_group(s.selected_layer,-1);
                    if(button("ps_group_preview_apply","Keep order")){studio.commit_edit();s.group_preview=false;}ImGui::SameLine();
                    if(button("ps_group_preview_cancel","Cancel")){studio.cancel_edit();s.group_preview=false;}
                    for(auto it=studio.layers().rbegin();it!=studio.layers().rend();++it){
                        if(it->group_id)ImGui::TextColored(accent,"%s / %s",it->group_name.c_str(),it->name.c_str());
                        else ImGui::TextUnformatted(it->name.c_str());
                    }
                }else{
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,4*px});
                if(button("ps_group_layers","Group these",{-1,32*px},s.selected_layers.size()>1)){std::snprintf(s.text,sizeof(s.text),"Group");s.text_target=2;ps_mode(PaintMode::LayerName,"ps_text_done");}

                if(button("ps_group_save","Save reusable artwork",{-1,32*px},!studio.source_read_only()&&(!s.selected_layers.empty()||s.selected_layer!=0))){std::snprintf(s.text,sizeof(s.text),"My group");s.text_target=6;ps_mode(PaintMode::LayerName,"ps_text_done");}
                auto layers=studio.layers();
                if(!layers.empty()&&std::none_of(layers.begin(),layers.end(),[&](const auto &layer){return layer.id==s.selected_layer;}))s.selected_layer=layers.back().id;
                // Keep selected-layer context actions pinned above the scroll list so they are never clipped by the footer.
                auto sel_it=std::find_if(layers.begin(),layers.end(),[&](const auto &l){return l.id==s.selected_layer;});
                if(sel_it!=layers.end()){
                    const auto &layer=*sel_it;const auto id=std::to_string(layer.id);
                    divider();
                    if(layer.group_id){if(button("ps_group_reorder_"+id,"Move group",{-1,32*px},!layer.locked)&&studio.begin_edit())s.group_preview=true;}
                    if(layer.kind=="text"){if(button("ps_layer_typography_"+id,"Typography",{-1,32*px},!layer.locked)){ps_switch_tab(studio,PaintTab::Text);}}

                    if(button("ps_layer_ungroup_"+id,"Ungroup",{-1,32*px},layer.group_id!=0&&!layer.locked))studio.ungroup_layer(layer.id);
                    if(button("ps_layer_external_"+id,"Edit externally",{-1,32*px},!layer.locked&&(layer.kind=="paint"||layer.kind=="import")&&!layer.asset_key.starts_with("wear-v1:"))){
                        const std::string dir=studio.user_data_root()+"/liveries/external";std::error_code ec;std::filesystem::create_directories(host_path(dir),ec);s.external_path=dir+"/working-"+std::to_string(platform_time_us())+".png";
                        if(!ec&&studio.start_external_edit(layer.id,s.external_path)){s.external_watching=true;s.external_changed=false;ps_mode(PaintMode::External,"ps_external_open");}else ps_show_toast("This layer could not be saved as a picture");}
                    if(layer.surface==paint_studio::PaintSurface::Body&&(layer.kind=="fill"||layer.kind=="decal"||layer.kind=="text")){

                        const bool matching=layer.kind!="fill"&&!layer.pbr;  // artwork shines like the paint under it
                        const auto finish_label=std::string("Finish: ")+(matching?"same as the car":paint_studio::finish_kind_name(layer.finish));
                        if(button("ps_layer_material_"+id,finish_label.c_str(),{-1,32*px},!layer.locked&&!studio.source_read_only())){
                            const auto next=static_cast<FinishKind>((static_cast<unsigned>(layer.finish)+1)%static_cast<unsigned>(FinishKind::Count));
                            if(matching)studio.set_layer_material(layer.id,FinishKind::Solid);
                            else if(layer.kind!="fill"&&next==FinishKind{})studio.match_car_finish(layer.id);
                            else studio.set_layer_material(layer.id,next);
                        }
                    }
                }
                const float scroll_h=std::max(240*px,ImGui::GetContentRegionAvail().y-4*px);
                if(ImGui::BeginChild("##ps_layers_scroll",{0,scroll_h},false)){
                paint_ui::kit::DrawScrollRail(px);
                for(auto it=layers.rbegin();it!=layers.rend();++it){const auto &layer=*it;const auto id=std::to_string(layer.id);
                    if(s.selected_layer!=layer.id)continue;
                    if(button("ps_layer_select_"+id,shown_name(layer.name).c_str(),{-1,36*px},true,s.selected_layer==layer.id))s.selected_layer=layer.id;
                    const float tile_w=(ImGui::GetContentRegionAvail().x-3*ImGui::GetStyle().ItemSpacing.x)*.25f;
                    if(icon_tile("ps_layer_vis_"+id,layer.visible?"Visible":"Hidden",tile_w,true,layer.visible))studio.toggle_layer(layer.id);
                    ImGui::SameLine();
                    if(icon_tile("ps_layer_lock_"+id,layer.locked?"Unlock":"Lock",tile_w,true,layer.locked))studio.set_layer_locked(layer.id,!layer.locked);
                    ImGui::SameLine();
                    if(icon_tile("ps_layer_dup_"+id,"Duplicate",tile_w,!layer.locked))s.selected_layer=studio.duplicate_layer(layer.id);
                    ImGui::SameLine();
                    if(icon_tile("ps_layer_rename_"+id,"Rename",tile_w,!layer.locked)){std::snprintf(s.text,sizeof(s.text),"%s",layer.name.c_str());s.text_target=1;ps_mode(PaintMode::LayerName,"ps_text_done");}
                    if(icon_tile("ps_layer_up_"+id,"Raise",tile_w,!layer.locked))studio.move_layer(layer.id,1);
                    ImGui::SameLine();
                    if(icon_tile("ps_layer_dn_"+id,"Lower",tile_w,!layer.locked))studio.move_layer(layer.id,-1);
                    ImGui::SameLine();
                    if(icon_tile("ps_layer_edit_"+id,"Move",tile_w,!layer.locked&&(layer.kind=="decal"||layer.kind=="text"))&&studio.begin_edit()){
                        ps_edit_layer(layer);}
                    ImGui::SameLine();
                    if(icon_tile("ps_layer_del_"+id,"Delete",tile_w,!layer.locked&&layer.kind!="fill")){const std::string name=layer.name;if(studio.delete_layer(layer.id))ps_show_toast("Deleted "+name+". Undo brings it back.");}
                    float op=layer.opacity;ImGui::SetNextItemWidth(120*px);ImGui::BeginDisabled(layer.locked);
                    const bool changed=slider("ps_layer_op_"+id,"Opacity",op,0,1,"%.2f",!layer.locked);
                    if(s.scalar_id.empty()&&ImGui::IsItemActivated())studio.begin_edit();
                    if(changed&&!layer.locked)studio.set_layer_opacity(layer.id,op);
                    if(s.scalar_id.empty()&&ImGui::IsItemDeactivated()&&studio.edit_active())studio.commit_edit();
                    ImGui::EndDisabled();
                    if(toggle("ps_layer_multi_"+id,"Include in selection",std::find(s.selected_layers.begin(),s.selected_layers.end(),layer.id)!=s.selected_layers.end(),{-1,32*px},!layer.locked)){
                        const auto pos=std::find(s.selected_layers.begin(),s.selected_layers.end(),layer.id);if(pos==s.selected_layers.end())s.selected_layers.push_back(layer.id);else s.selected_layers.erase(pos);}
                }
                }
                ImGui::EndChild();
                ImGui::PopStyleVar();
                }
            } else if(s.tab==PaintTab::Tools) {
                static constexpr const char *labels[]={"Brush","Fill","Eraser","Eyedropper"};
                for(int i=0;i<4;++i){if(i%2)ImGui::SameLine();if(button("ps_tool_"+std::to_string(i),labels[i],{162*px,40*px},!s.fill_preview,s.tool==static_cast<PaintTool>(i)))s.tool=static_cast<PaintTool>(i);}
                if(s.tool==PaintTool::Fill){
                    constexpr const char* targets[]={"Fill body and bumpers","Fill picked panel","Fill selected layer","Fill selected layer on panel"};
                    if(button("ps_fill_target",targets[s.fill_mode],{},!s.fill_preview))s.fill_mode=(s.fill_mode+1)%4;
                    ImGui::Text("Panel: %s",s.fill_part.empty()?"Pick a surface":s.fill_part.c_str());
                    color_widget("##fillColor",s.art_color);ImGui::SameLine();
                    if(s.fill_preview){
                        if(button("ps_fill_apply","Apply fill")){studio.commit_edit();s.fill_preview=false;}ImGui::SameLine();
                        if(button("ps_fill_cancel","Cancel fill")){studio.cancel_edit();s.fill_preview=false;}
                    }else if(button("ps_fill_preview","Preview fill",{},(s.fill_mode==0||s.fill_mode==2||!s.fill_part.empty())&&(s.fill_mode<2||s.selected_layer!=0))&&studio.begin_edit()){
                        bool ok=true;
                        if(s.fill_mode==0)ok=studio.fill_whole_car(s.art_color,studio.active_finish());
                        else if(s.fill_mode==1)ok=studio.fill_part(s.fill_part,s.art_color);
                        else ok=studio.fill_raster_layer(s.selected_layer,s.art_color,s.fill_mode==3?s.fill_part:std::string{});
                        if(ok)s.fill_preview=true;else{studio.cancel_edit();ps_show_toast("Nothing to fill here. Try another part.");}
                    }
                    ImGui::TextWrapped("Point at a part of the car, then fill it.");
                }
                float radius=studio.brush_size_px(),hardness=studio.brush_hardness(),opacity=studio.brush_opacity();
                ImGui::SetNextItemWidth(182*px);if(slider("ps_brush_radius","Radius",radius,1,256,"%.0f px"))studio.set_brush_size_px(radius);
                ImGui::SetNextItemWidth(182*px);if(slider("ps_brush_hardness","Hardness",hardness,0,1,"%.2f"))studio.set_brush_hardness(hardness);
                ImGui::SetNextItemWidth(182*px);if(slider("ps_brush_opacity","Opacity",opacity,0,1,"%.2f"))studio.set_brush_opacity(opacity);
                if(toggle("ps_brush_symmetry","Mirror strokes",studio.symmetry(),{-1,34*px},!s.drawing&&!s.fill_preview))
                    studio.set_symmetry(!studio.symmetry());
                if(toggle("ps_uv_workspace","Flat and 3D view",s.uv_split,{-1,34*px}))s.uv_split=!s.uv_split;
                if(s.uv_split&&toggle("ps_uv_guides","Show part outlines",s.uv_guides,{-1,34*px}))s.uv_guides=!s.uv_guides;
                ImGui::TextWrapped("%s",s.last_input_pad?"Aim with the left stick and hold RT to paint.":"Drag on the car to paint. Right-drag turns the car.");
            } else if(s.tab==PaintTab::Files) {
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,{8*px,6*px});
                if(button("ps_file_save","Save & Apply",{-1,36*px}))ps_save_current(studio);
                if(button("ps_save_draft","Save Draft",{-1,36*px}))ps_save_draft(studio);
                if(button("ps_save_as","Save As",{-1,36*px},!studio.source_read_only())){s.save_apply=false;s.save_exit=false;std::snprintf(s.text,sizeof(s.text),"New Design");ps_mode(PaintMode::SaveAs,"ps_save_as_confirm");}
                if(button("ps_design_library","Design Library",{-1,36*px}))ps_switch_tab(studio,PaintTab::Library);
                if(button("ps_recover","Recover Draft",{-1,36*px},studio.has_draft())){s.pending_preset="@recover";s.pending_stock=0;s.pending_design.clear();ps_mode(PaintMode::Replace,"ps_replace_cancel");}
                if(button("ps_import_png","Add picture",{-1,36*px})){s.folder=studio.user_data_root();ps_mode(PaintMode::FileBrowser);}
                if(button("ps_export_png","Save as picture",{-1,36*px})){
                    const std::string dir=studio.user_data_root()+"/liveries/exports";std::error_code ec;std::filesystem::create_directories(host_path(dir),ec);
                    ps_result(!ec&&studio.export_png(dir+"/paint-"+std::to_string(platform_time_us())+".png"),"Picture saved","Could not save the picture");}
                if(button("ps_export_template","Save a blank template",{-1,36*px})){const std::string dir=studio.user_data_root()+"/liveries/exports/template-"+std::to_string(platform_time_us());ps_result(studio.export_uv_template(dir),"Template and paint saved","Could not save the template");}
                if(button("ps_share","Share saved design",{-1,36*px},!studio.is_dirty()&&!studio.design_id().empty()&&!studio.source_read_only()&&!s.layout_hash.empty())){s.share_remix=false;s.shared_package.clear();s.room_offer_picker=false;s.gallery_update_of.clear();s.gallery_update_version=1;s.gallery_visibility=0;s.gallery_title=studio.title();s.gallery_tags.clear();s.gallery_rights=false;if(!gallery.creator().empty())std::snprintf(s.creator,sizeof(s.creator),"%s",gallery.creator().c_str());ps_mode(PaintMode::Share,"ps_share_export");}
                if(s.external_watching){if(button("ps_external_session","External edit session",{-1,36*px}))ps_mode(PaintMode::External,"ps_external_accept");}
                ImGui::TextUnformatted("Paint detail");
                const uint32_t sizes[]={2048,4096,8192};const char *ids[]={"ps_res_2k","ps_res_4k","ps_res_8k"};const char *labels[]={"2K","4K","8K"};
                for(int i=0;i<3;++i){if(i)ImGui::SameLine();if(button(ids[i],labels[i],{64*px,36*px},!studio.source_read_only(),studio.width()==sizes[i]))studio.set_resolution(sizes[i],sizes[i]/2);}
                if(studio.source_read_only())ImGui::TextWrapped("This shared design is licensed for use only. Open a different design to edit artwork.");
                else if(studio.is_dirty())ImGui::TextDisabled("Save it before you share it.");
                else if(s.layout_hash.empty())ImGui::TextDisabled("This car cannot share designs yet.");
                ImGui::PopStyleVar();
            } else if(s.tab==PaintTab::Library) {
                if(s.library_refresh) {
                    s.local_designs=paint_library::list_local(studio.user_data_root(),studio.car_stem());
                    s.cached_designs=paint_library::list_cached(studio.user_data_root());
                    s.library_refresh=false;
                    s.gallery_offset=0;
                }
                const auto room_offers=netplay::session().design_offers();
                if(s.library_page!=2){if(button("ps_library_refresh","Refresh",{125*scale,0})){s.library_refresh=true;}if(s.library_page==1)ImGui::SameLine();}
                if(s.library_page==1){if(button("ps_library_show_hidden",s.show_hidden?"Hide hidden designs":"Show hidden designs",{},true,s.show_hidden)){s.show_hidden=!s.show_hidden;s.gallery_offset=0;}}
                if(s.library_page!=2)divider();
                const auto thumb=[&](const std::string &path) {
                    auto pic=ps_thumbnail(path);
                    if(pic.ok())ImGui::Image(static_cast<ImTextureID>(pic.tex),{100*scale,50*scale});
                    else {const auto pos=ImGui::GetCursorScreenPos();ImGui::Dummy({100*scale,50*scale});
                        ImGui::GetWindowDrawList()->AddRectFilled(pos,{pos.x+100*scale,pos.y+50*scale},IM_COL32(45,51,62,255),3*scale);
                        ImGui::GetWindowDrawList()->AddText({pos.x+10*scale,pos.y+17*scale},IM_COL32(177,188,197,255),"No preview");}
                    ImGui::SameLine();
                };
                const float gallery_card_w=(ImGui::GetContentRegionAvail().x-24*px)/3;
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
                    draw->AddRect(a,b,IM_COL32(74,77,82,160),3*scale);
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
                    ImGui::TextUnformatted("Designs that fit this car");
                    for(const auto &design:s.local_designs) {
                        if(!paged())continue;
                        const auto pic=ps_thumbnail(design.preview_path);
                        const std::string meta=(design.creator.empty()?"Owned":"From "+design.creator)+(design.baked_only?" · Baked only":" · Editable")+(design.design_id==studio.design_id()?" · Current":"");
                        if(gallery_card("ps_design_"+design.design_id,shown_design(design),meta,pic)) {
                            s.delete_armed.clear();s.pending_design=design.design_id;s.pending_stem=design.car_stem;s.pending_preset.clear();s.pending_stock=0;ps_mode(PaintMode::Replace,"ps_replace_cancel");
                        }
                        if((count-s.gallery_offset)%3!=0)ImGui::SameLine(0,12*px);
                    }
                    ImGui::NewLine();
                    if(!count)ImGui::TextDisabled("Designs you save show up here.");
                } else if(s.library_page==3){
                    ImGui::TextDisabled("The paint jobs this car came with.");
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
                        ImGui::TextDisabled("Offered by players in your lobby");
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
                            if(!compatible)ImGui::TextDisabled("Pick the car this design is for.");
                            if(button("ps_room_review_"+id,"Look at design",{},compatible)) {
                                s.chosen_revision=*verified;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                                netplay::session().ignore_design_offer(id);
                            }
                        } else {
                            ImGui::TextWrapped("%s offered: %s",offer.sender_name.c_str(),offer.title.c_str());
                            ImGui::TextDisabled("Not checked yet: %.16s",offer.revision.c_str());
                            if(offer.package_size){
                                ImGui::TextDisabled("Direct room gift · %.1f MB",offer.package_size/1048576.f);
                                if(room_transfer.key==id&&room_transfer.active){
                                    ImGui::TextUnformatted("Receiving package…");
                                    progress_bar(float(room_transfer.received)/float(room_transfer.total),{-1,20*scale});
                                }else{
                                    if(room_transfer.key==id&&!room_transfer.error.empty())ImGui::TextWrapped("%s",room_transfer.error.c_str());
                                    if(button("ps_room_download_"+id,"Accept & verify gift",{},!room_transfer.active)){
                                        if(!netplay::session().begin_design_download(id))ps_show_toast("Cannot start the room gift. Check the room and try again.");
                                    }
                                }
                            }else if(button("ps_room_download_"+id,"Download & verify offer",{},gallery.configured()&&gallery.state()!=paint_gallery::State::Busy)){
                                if(!gallery.download(offer.revision))ps_show_toast("The download did not start. Try again.");
                            }
                        }
                        ImGui::SameLine();if(button("ps_room_ignore_"+id,"Ignore"))netplay::session().ignore_design_offer(id);
                    }

                    if(s.library_page==1){
                        const auto friends=netplay::session().design_friends();
                        divider();ImGui::TextUnformatted("Remembered friends");
                        if(friends.empty())ImGui::TextDisabled("Play together and save a friend to receive offers here.");
                        if(button("ps_friend_inbox_refresh","Refresh friend inbox",{},!friends.empty()&&gallery.configured()&&!gallery.creator().empty()&&gallery.state()!=paint_gallery::State::Busy)){
                            std::vector<std::string> channels;for(const auto& f:friends)channels.push_back(f.channel);
                            if(!gallery.refresh_friend_offers(channels))ps_show_toast("Unable to refresh friend inbox");
                        }
                        for(const auto& offer:gallery.friend_offers()){
                            if(std::none_of(friends.begin(),friends.end(),[&](const auto& f){return f.channel==offer.channel;}))continue;
                            const bool compatible=offer.car_stem==studio.car_stem()&&offer.layout==s.layout_hash;
                            ImGui::TextWrapped("%s sent %s · %.1f MiB",offer.sender.c_str(),offer.title.c_str(),offer.byte_size/1048576.f);
                            ImGui::TextDisabled("%s · %s",offer.permission=="editable_remix"?"Others may change it":"Cannot be changed",compatible?"For this car":"For another car");
                            auto cached=std::find_if(s.cached_designs.begin(),s.cached_designs.end(),[&](const auto& item){return item.revision==offer.revision;});
                            if(cached!=s.cached_designs.end()){
                                if(button("ps_friend_review_"+offer.id,"Look at gift",{},compatible)){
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
                            (hidden?" · Hidden":"")+(compatible?"":" · Does not fit this car");
                        if(button("ps_cached_"+revision.revision,label.c_str(),{std::min(400*scale,ImGui::GetContentRegionAvail().x),50*scale},compatible)){
                            s.chosen_revision=revision;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                        }
                    }
                    if(!count)ImGui::TextDisabled("No downloads yet. Get a design from Community or open a shared file.");
                } else {
                    const bool busy=gallery.state()==paint_gallery::State::Busy;
                    at(932,0);
                    if(button("ps_library_publish","Share design",{188*px,44*px},!studio.is_dirty()&&!studio.design_id().empty()&&!studio.source_read_only()&&!s.layout_hash.empty())){
                        s.share_remix=false;s.shared_package.clear();s.room_offer_picker=false;s.gallery_update_of.clear();s.gallery_update_version=1;s.gallery_visibility=0;s.gallery_title=studio.title();s.gallery_tags.clear();s.gallery_rights=false;
                        if(!gallery.creator().empty())std::snprintf(s.creator,sizeof(s.creator),"%s",gallery.creator().c_str());ps_mode(PaintMode::Share,"ps_share_export");
                    }
                    if(gallery.configured()) {
                        at(0,56);
                        if(button("ps_gallery_search",s.gallery_query.empty()?"Search designs":("Search: "+s.gallery_query).c_str(),{366*px,44*px},!busy&&!s.gallery_own)){
                            std::snprintf(s.text,sizeof(s.text),"%s",s.gallery_query.c_str());s.text_target=3;ps_mode(PaintMode::GalleryText,"ps_text_done");
                        }
                        at(378,56);ImGui::BeginChild("##galleryVehicle",{366*px,44*px},0,ImGuiWindowFlags_NoScrollbar);property("Vehicle",shown_car(studio.car_stem())+" · Compatible");ImGui::EndChild();
                        // The three search fields use the exact authored row rectangles.
                        at(752,56);if(button("ps_gallery_sort",("Sort: "+std::string(gallery_sort_labels[s.gallery_sort])).c_str(),{368*px,44*px},!busy&&!s.gallery_own)){
                            s.gallery_sort=(s.gallery_sort+1)%4;s.gallery_offset=0;public_search();
                        }
                        at(0,116);ImGui::TextColored(ImVec4(.61f,.87f,.74f,1),"Fits this car");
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
                                at(0,row+42);if(button("ps_gallery_register","Make creator profile",{260*px,36*px},!busy)){s.text[0]=0;s.text_target=4;ps_mode(PaintMode::GalleryText,"ps_text_done");}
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
                            const std::string meta=listing.creator+" · "+(listing.permission=="editable_remix"?"Remix allowed":"Cannot be changed")+" · "+std::to_string(listing.likes)+" likes"+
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
                        if(!busy&&!count)ImGui::TextDisabled("Nothing found for this car.");
                        if(!s.gallery_own){
                            ImGui::TextDisabled("Showing %zu of %zu",gallery.listings().size(),gallery.total());
                            if(gallery.can_search_more()){
                                ImGui::SetCursorPos({964*px,std::max(662*px,grid_y+std::min<size_t>(2,(count+2)/3)*248*px)});if(button("ps_gallery_load_more","Load more",{156*px,42*px},!busy))gallery.search_more();
                            }
                        }
                    } else ImGui::TextUnformatted("Designs on this computer still work.");
                }
                if(s.gallery_offset>=count&&s.gallery_offset>0)s.gallery_offset=0;
                if(count>per_page){if(button("ps_library_previous","Previous",{},s.gallery_offset>0))s.gallery_offset-=per_page;ImGui::SameLine();
                    ImGui::Text("%zu to %zu of %zu",s.gallery_offset+1,std::min(count,s.gallery_offset+per_page),count);ImGui::SameLine();
                    if(button("ps_library_next","Next",{},s.gallery_offset+per_page<count))s.gallery_offset+=per_page;}

            }
        }ImGui::End();
        }
    }
    if((!modal||s.mode==PaintMode::Camera)&&!placing&&!direct_garage&&!studio.hud_hidden()&&!s.uv_split) {
        zoom(kPanelZoom);
        const float panel_h=std::min(570*px,(modal?dock_y:860*unit)-panel_top);
        if(s.tab==PaintTab::Vinyl||s.tab==PaintTab::Text||s.tab==PaintTab::Layers||s.mode==PaintMode::LayerEdit||s.mode==PaintMode::Placement){
            if(window("##PaintShopLayers",30*px,panel_top,352*px,panel_h)){
                heading("LAYERS");divider();
                const auto layers=studio.layers();
                ImGui::BeginChild("##layer_rows",{0,-46*px},false);
                paint_ui::kit::DrawScrollRail(px);
                for(auto it=layers.rbegin();it!=layers.rend();++it){
                    const auto &layer=*it;
                    if(layer.id==s.preview_layer)continue;
                    const auto a=ImGui::GetCursorScreenPos();
                    if(button("ps_stack_"+std::to_string(layer.id),"##row",{-1,54*px},s.mode==PaintMode::Browse,s.selected_layer==layer.id)) {
                        s.selected_layer=layer.id;
                        // With a controller, choosing a layer goes straight to its controls.
                        if(s.last_input_pad){if(s.tab!=PaintTab::Layers)ps_switch_tab(studio,PaintTab::Layers);s.focus="ps_layer_select_"+std::to_string(layer.id);}
                    }
                    widgets.back().label=shown_name(layer.name);
                    const auto b=ImGui::GetItemRectMax();
                    auto *draw=ImGui::GetWindowDrawList();
                    const ImVec2 mn{a.x+10*px,a.y+10*px},mx{mn.x+34*px,mn.y+34*px};
                    uint32_t shape=0;
                    for(int i=0;i<int(std::size(kPaintShapes));++i)
                        if(layer.asset_key==kPaintShapes[i].shape){shape=ps_vinyl_thumb(i);break;}
                    const auto rgba=layer.color_rgba;
                    if(shape)draw->AddImage(static_cast<ImTextureID>(shape),mn,mx,{0,0},{1,1},
                        IM_COL32(paint_studio::rgba_r(rgba),paint_studio::rgba_g(rgba),paint_studio::rgba_b(rgba),255));
                    else {
                        paint_ui::WidgetAnim idle;
                        paint_ui::kit::DrawGlossySwatch(draw,mn,mx,rgba,px,false,false,false,idle,1.f,enamel_tex);
                    }
                    char status[128];
                    std::snprintf(status,sizeof(status),"%s   %.0f%%%s%s%s",layer.kind.c_str(),layer.opacity*100,
                                  layer.visible?"":"   Hidden",layer.locked?"   Locked":"",layer.group_id?"   Grouped":"");
                    draw->PushClipRect(a,b,true);
                    draw->AddText(font,16*px,{a.x+56*px,a.y+8*px},paint_ui::tokens::col_text_primary(),shown_name(layer.name).c_str());
                    draw->AddText(font,16*px,{a.x+56*px,a.y+30*px},paint_ui::tokens::col_text_dim(),status);
                    draw->PopClipRect();
                }
                ImGui::EndChild();
                const float row_w=std::max(120*px,(ImGui::GetContentRegionAvail().x-ImGui::GetStyle().ItemSpacing.x)*.5f);
                if(button("ps_stack_add","Add artwork",{row_w,36*px},s.mode==PaintMode::Browse&&!studio.source_read_only()))ps_switch_tab(studio,PaintTab::Vinyl);
                ImGui::SameLine();
                const auto sel_it=std::find_if(layers.begin(),layers.end(),[&](const auto &l){return l.id==s.selected_layer;});
                const bool can_del=s.mode==PaintMode::Browse&&!studio.source_read_only()&&sel_it!=layers.end()&&!sel_it->locked&&sel_it->kind!="fill";
                if(button("ps_stack_del","Delete",{row_w,36*px},can_del)){const std::string name=sel_it->name;if(studio.delete_layer(sel_it->id))ps_show_toast("Deleted "+name+". Undo brings it back.");}
            }ImGui::End();
        }
    }
    if(library_page&&s.library_page==2&&!studio.hud_hidden()){
        const auto found=std::find_if(gallery.listings().begin(),gallery.listings().end(),[&](const auto &entry){return entry.revision==s.listing.revision;});
        if(found==gallery.listings().end()&&!gallery.listings().empty())s.listing=gallery.listings().front();
        else if(found!=gallery.listings().end())s.listing=*found;
        zoom(1.f);
        if(window("##GalleryBrowseRail",w-742*px,panel_top,710*px,dock_y-panel_top)){
            if(gallery.listings().empty()){heading("COMMUNITY DESIGNS",22.f);ImGui::TextDisabled("Pick a design to see more.");}
            else{
                at(20,20);heading(s.listing.title.c_str(),24.f);
                at(20,70);ImGui::TextDisabled("%s · Version %u · %s",s.listing.creator.c_str(),s.listing.version,s.listing.car_stem.c_str());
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
                else {const char *message="Loading preview";const auto ts=ImGui::CalcTextSize(message);draw->AddText({(a.x+b.x-ts.x)/2,(a.y+b.y-ts.y)/2},IM_COL32(167,176,185,255),message);}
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
    if(!modal&&direct_garage&&parts&&!no_parts&&!studio.hud_hidden()&&!s.uv_split){
        zoom(kPanelZoom);
        if(window("##GaragePartCategories",30*px,panel_top,352*px,std::min(572*px,860*unit-panel_top)))
        {
            const auto parts_tex=ps_ensure_ui_texture(g_ps_parts_texture,paint_ui_assets::kPartsPng);
            auto category=[&](const std::string &id,const std::string &name,unsigned count,bool selected){
                const bool clicked=button(id,"##part_category",{324*px,76*px},true,selected);
                widgets.back().label=name;
                const auto a=ImGui::GetItemRectMin();
                auto *draw=ImGui::GetWindowDrawList();
                paint_ui::kit::DrawPartTile(draw,{a.x+7*px,a.y+6*px},64*px,name,parts_tex);
                draw->AddText(font,16*px,{a.x+84*px,a.y+18*px},selected?paint_ui::tokens::col_amber_bright():paint_ui::tokens::col_text_primary(),name.c_str());
                const auto tally=std::to_string(count)+(count==1?" item":" items");
                draw->AddText(font,16*px,{a.x+84*px,a.y+44*px},paint_ui::tokens::col_text_muted(),tally.c_str());
                return clicked;
            };
            paint_shop_reference_cards::draw_part_categories(px,at,heading,category,garage_parts,part_selection);
        }
        ImGui::End();
    }
    if(part_inspection&&!studio.hud_hidden()){
        zoom(kPanelZoom);
        if(window("##GarageFitPreview",w-408*px,panel_top,376*px,std::min(704*px,dock_y-panel_top))){
            const bool offer=!part_fit.inspection_only&&!part_fit.already_installed;
            at(18,16);heading(part_fit.inspection_only?"FITTED COMPONENT":"PART FIT & EFFECTS",20.f);
            ImGui::PushID(static_cast<int>(s.pending_part));
            at(18,56);ImGui::BeginChild("##partFitInfo",{340*px,(offer?516.f:572.f)*px},false);
                paint_ui::kit::DrawScrollRail(px);
            ImGui::TextWrapped("%s",part_fit.name.empty()?s.pending_part_name.c_str():part_fit.name.c_str());
            divider();
            ImGui::TextWrapped("%s",part_fit.compatibility.c_str());
            if(!part_fit.inspection_only&&!part_fit.already_installed){
                property("Net cost","$"+std::to_string(part_fit.price));
                if(part_fit.can_install){
                    property("Current balance","$"+std::to_string(part_fit.balance_before));
                    property("After installation","$"+std::to_string(part_fit.balance_after));
                }
            }
            if(!part_fit.effects.empty()){
                divider();
                heading(part_fit.inspection_only?"SPECIFICATIONS":"TUNING EFFECTS",17.f);
                for(const auto &effect:part_fit.effects)ImGui::TextWrapped("%s",effect.c_str());
            }else if(part_fit.can_install)ImGui::TextDisabled("No named tuning changes.");
            divider();
            heading("PAINT LAYOUT",17.f);
            ImGui::TextWrapped("%s",part_fit.artwork_compatibility.c_str());
            ImGui::EndChild();
            ImGui::PopID();
            if(offer){
                at(18,584);
                if(button("garage_part_confirm","Install",{340*px,44*px},part_fit.can_install)){
                    std::string error;
                    const bool ok=native_garage::install_part(s.pending_part,error);
                    ps_result(ok,"Part installed",error);if(ok)ps_mode(PaintMode::Browse);
                }
            }
            at(18,640);if(button("garage_part_cancel",offer?"Cancel":"Close",{340*px,44*px}))ps_mode(PaintMode::Browse);
        }ImGui::End();
    }
    if(modal&&!part_inspection) {
        // Shade the vehicle stage behind all widgets. A foreground veil would
        // also darken the modal itself and make the text and controls unreadable.
        const bool camera_mode=s.mode==PaintMode::Camera;
        const bool regions=s.mode==PaintMode::PartTarget;
        if(!camera_mode&&!regions)stage_draw->AddRectFilled({0,0},{static_cast<float>(w),static_cast<float>(h)},IM_COL32(0,0,0,165));
        const bool review=s.mode==PaintMode::Share||s.mode==PaintMode::GalleryDetail||s.mode==PaintMode::External;
        const bool saving=s.mode==PaintMode::Saving;
        const bool importing=s.mode==PaintMode::Import;
        const bool typing=s.mode==PaintMode::Hex||s.mode==PaintMode::Text||s.mode==PaintMode::SaveAs||s.mode==PaintMode::LayerName||s.mode==PaintMode::GalleryText||s.mode==PaintMode::ScalarExact;
        zoom(regions||camera_mode?kPanelZoom:review?1.f:1.22f);
        const float mw=std::min(w*.88f,(regions?376.f:s.mode==PaintMode::Exit||s.mode==PaintMode::DraftFound||s.mode==PaintMode::Replace||s.mode==PaintMode::Commands?520.f:saving?880.f:importing?1192.f:review?1410.f:typing?1000.f:900.f)*px);
        const auto region_rows=[&]{size_t n=studio.paintable_parts().size();if(!(s.tab==PaintTab::Finish&&s.wear_open))for(const auto &part:kPaintPartTargets)n+=studio.supports_part(part.part);return n;};
        const bool region_match=regions&&!(s.tab==PaintTab::Finish&&s.wear_open)&&studio.body_coat()&&!ps_separate_areas(studio).empty();
        const bool bumpers_missed=s.mode==PaintMode::Exit&&ps_bumpers_missed(studio);
        const float mh=std::min(h*.82f,(regions?206.f+49.f*(region_rows()+region_match):s.mode==PaintMode::DraftFound?300.f:s.mode==PaintMode::Exit?(bumpers_missed?500.f:396.f):s.mode==PaintMode::Replace?(!s.pending_design.empty()?384.f:s.pending_preset.empty()||s.pending_preset=="@recover"||s.pending_preset=="reset_stock"||s.pending_preset=="start_blank"?330.f:466.f):s.mode==PaintMode::Commands?410.f:saving?538.f:importing?532.f:review?952.5f:s.mode==PaintMode::Hex||s.mode==PaintMode::ScalarExact?430.f:typing?530.f:660.f)*px);
        const float modal_y=(h-mh)*.5f;
        if(window("##PaintShopDialog",camera_mode?32*px:regions?w-408*px:(w-mw)/2,camera_mode?dock_y-258*px:regions?panel_top:modal_y,camera_mode?350*px:mw,camera_mode?258*px:mh)) {
            if(s.mode==PaintMode::Saving) {
                at(28,22);heading("SAVING & APPLYING",30.f);
                auto *draw=ImGui::GetWindowDrawList();const auto origin=ImGui::GetWindowPos();
                draw->AddLine({origin.x+28*px,origin.y+78*px},{origin.x+mw-28*px,origin.y+78*px},paint_ui::tokens::col_border_metal(85),px);
                at(28,110);ImGui::TextUnformatted(studio.title().c_str());
                at(28,150);progress_bar(studio.save_progress(),{mw-56*px,18*px});
                at(28,236);ImGui::TextWrapped("Saving a new copy. The car keeps its old paint until this is done.");
                at(28,400);ImGui::TextDisabled("You keep your work if you cancel.");
                at(28,470);if(button("ps_save_cancel",studio.save_cancelling()?"Cancelling...":"Cancel save",{mw-56*px,50*px},!studio.save_cancelling()))studio.cancel_save_apply();
            } else if(s.mode==PaintMode::Exit) {
                heading("UNSAVED CHANGES",25.f);divider();ImGui::TextWrapped("The car only wears this paint after Save & Apply. A draft waits here for next time.");divider();
                if(bumpers_missed){
                    ImGui::TextWrapped("The bumpers still have their factory rust.");
                    if(button("ps_modal_bumpers","Paint the bumpers to match",{-1,40*scale})&&studio.fill_whole_car(studio.color_rgba(),studio.active_finish()))ps_show_toast("Body and bumpers painted");
                }
                if(button("ps_modal_save","Save & Apply & Exit",{-1,40*scale}))ps_save_current(studio);
                if(button("ps_modal_draft","Save Draft & Exit",{-1,40*scale})){if(studio.save_draft())ps_finish_exit(studio,true);else ps_show_toast("Could not save draft. Keep editing or retry.");}
                if(button("ps_modal_discard","Discard Unsaved & Exit",{-1,40*scale}))ps_finish_exit(studio,true);
                if(button("ps_modal_cancel","Keep Editing",{-1,40*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::DraftFound) {
                heading("UNFINISHED PAINT",25.f);divider();ImGui::TextWrapped("This car has paint you had not put on it yet. Do you want to carry on with it?");divider();
                if(button("ps_draft_continue","Carry on painting",{-1,40*scale})){ps_result(studio.recover_draft(),"Unfinished paint opened. Save & Apply puts it on the car","The unfinished paint could not be opened");ps_mode(PaintMode::Browse);}
                if(button("ps_draft_later","Start from the paint on the car",{-1,40*scale})){ps_mode(PaintMode::Browse);ps_show_toast("Your unfinished paint stays in Files, Recover Draft");}
            } else if(s.mode==PaintMode::PartTarget) {
                heading("PART TO PAINT",21.f);divider();ImGui::TextWrapped("Some parts change together.");
                const char *target_return=s.tab==PaintTab::Finish&&s.wear_open?"ps_wear_target":"ps_swatch_0";
                const bool wear=s.tab==PaintTab::Finish&&s.wear_open;
                if(button("ps_target_all",!wear&&studio.supports_part(paint_studio::CarPart::FrontBumper)?"Whole body and bumpers":"Whole body",{-1,40*px},true,s.paint_target.empty())){s.paint_target.clear();ps_mode(PaintMode::Browse,target_return);}
                for(const auto &part:studio.paintable_parts())if(button("ps_target_"+part,ps_clean_panel_name(part).c_str(),{-1,40*px},true,s.paint_target==part)){s.paint_target=part;ps_mode(PaintMode::Browse,target_return);}
                if(region_match&&button("ps_target_match","Paint it all one colour",{-1,40*px})){
                    ps_result(studio.match_everything_to_body(),"Panels and bumpers now match the body","Unable to match the body");ps_mode(PaintMode::Browse,target_return);}
                if(!wear)for(const auto &part:kPaintPartTargets){
                    if(!studio.supports_part(part.part))continue;
                    const auto body=studio.body_coat();
                    const auto coat=studio.part_coats()[part.part];
                    const bool painted=coat.painted;
                    const bool can_match=ps_is_bumper(part.part)&&body&&!(painted&&Studio::follows_body(coat,body));
                    if(button(part.id,part.label,{can_match?painted?120*px:210*px:painted?210*px:-1,40*px},true,s.paint_target==part.target)){s.paint_target=part.target;ps_mode(PaintMode::Browse,target_return);}
                    if(can_match){
                        ImGui::SameLine();
                        if(button(std::string(part.id)+"_match","Match body",{painted?104*px:-1,40*px}))
                            ps_result(studio.set_part_coat(part.part,*body),std::string(part.label)+" matches the body","Unable to change this part");
                    }
                    if(!painted)continue;
                    ImGui::SameLine();
                    if(button(std::string(part.id)+"_original","Original",{-1,40*px})){
                        paint_studio::PartCoat original;original.factory=ps_is_bumper(part.part);
                        ps_result(studio.set_part_coat(part.part,original),std::string(part.label)+" back to original","Unable to change this part");}
                }
                if(button("ps_target_cancel","Cancel",{-1,40*px}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Replace) {
                const bool blank=s.pending_preset=="start_blank";
                const bool racing=!s.pending_preset.empty()&&s.pending_preset!="@recover"&&s.pending_preset!="reset_stock"&&!blank;
                ImGui::TextColored(accent,racing?"READY-MADE DESIGN":blank?"START BLANK":"OPEN THIS DESIGN");const bool factory=s.pending_stock||s.pending_preset=="reset_stock";
                ImGui::TextWrapped(racing?s.pending_preset=="m3_gtr"?"Add editable artwork, or replace everything: the vinyls, panel, bumper and rim paint on the car go. Undo brings them back."
                                                                       :"Add editable artwork, or replace the vinyls and panel paint on the car. Undo brings them back."
                    :blank?"This takes everything off and leaves one plain coat of paint. Undo brings your earlier paint back."
                    :factory?"This puts the factory paint back. Your colours, vinyls, bumper, rim and interior paint go. Undo brings them back."
                    :studio.is_dirty()?"This replaces the paint you are working on. Your paint is kept in the Design Library.":"This replaces the paint you are working on.");
                if(racing){
                    if(button("ps_preset_preview",s.preset_preview?"Restore working design":"Preview replacement",{-1,38*scale})){
                        if(s.preset_preview){studio.cancel_edit();s.preset_preview=false;}
                        else if(studio.begin_edit()){if(ps_apply_preset(studio,s.pending_preset))s.preset_preview=true;else{studio.cancel_edit();ps_show_toast("This design could not be shown");}}
                    }
                    if(button("ps_preset_add_group","Add to my paint",{-1,38*scale})){
                        if(s.preset_preview){studio.cancel_edit();s.preset_preview=false;}
                        const bool ok=ps_apply_preset(studio,s.pending_preset,true);ps_result(ok,"Design added","The design could not be added");if(ok)ps_mode(PaintMode::Browse);
                    }
                    if(button("ps_preset_variant","Save as variant",{-1,38*scale})){
                        if(s.preset_preview){studio.cancel_edit();s.preset_preview=false;}
                        std::snprintf(s.text,sizeof(s.text),"%s variant",studio.title().c_str());s.text_target=7;ps_mode(PaintMode::LayerName,"ps_text_done");
                    }
                }
                if((racing||factory||blank)&&!s.preset_preview&&studio.is_dirty()&&button("ps_replace_draft","Save Draft",{-1,42*scale}))ps_save_draft(studio);
                if(button("ps_replace_confirm",racing?"Replace design":blank?"Start blank":factory?"Use factory paint":"Open it",{-1,42*scale})) {
                    bool ok=false;
                    // Opening another design clears Undo, so unsaved work goes to the library first.
                    std::string kept;
                    if(!racing&&!factory&&!blank&&studio.is_dirty()&&!studio.source_read_only()){
                        kept=studio.title().substr(0,100)+" (unsaved)";
                        if(!studio.save_as(kept,false)){ps_result(false,"","Could not keep your current paint, so nothing was opened. Free some disk space and retry.");kept="!";}
                        s.library_refresh=true;
                    }
                    if(kept=="!"){}
                    else
                    if(s.preset_preview){ok=studio.commit_edit();s.preset_preview=false;}
                    else if(!s.pending_design.empty()){ok=studio.load_design(s.pending_stem,s.pending_design);if(ok)s.pending_binding=true;}
                    else if(s.pending_preset=="@recover")ok=studio.recover_draft();
                    else if(!s.pending_preset.empty())ok=ps_apply_preset(studio,s.pending_preset);
                    else if(s.pending_stock)ok=studio.apply_stock_livery(s.pending_stock);
                    if(kept!="!")ps_result(ok,!kept.empty()?"Opened. Your earlier paint is in the Design Library as \""+kept+"\"":racing||factory||blank?"Done. Undo brings your earlier paint back":"Opened","Unable to load design");if(ok)ps_mode(PaintMode::Browse);
                }
                if(!s.pending_design.empty()&&button("ps_replace_delete",s.delete_armed==s.pending_design?"Press again to delete for good":"Delete design",{-1,42*scale})) {
                    if(s.delete_armed!=s.pending_design)s.delete_armed=s.pending_design;
                    else {
                    const bool ok=studio.delete_design(s.pending_stem,s.pending_design);
                    if(ok){s.pending_design.clear();s.pending_stem.clear();s.library_refresh=true;ps_mode(PaintMode::Browse);}
                    s.delete_armed.clear();ps_result(ok,"Design deleted","Could not delete the design");
                    }
                }
                if(button("ps_replace_cancel","Cancel",{-1,42*scale}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Hex||s.mode==PaintMode::Text||s.mode==PaintMode::SaveAs||s.mode==PaintMode::LayerName||s.mode==PaintMode::GalleryText||s.mode==PaintMode::ScalarExact) {
                const bool hex=s.mode==PaintMode::Hex,save=s.mode==PaintMode::SaveAs,layer_name=s.mode==PaintMode::LayerName,gallery_text=s.mode==PaintMode::GalleryText,exact=s.mode==PaintMode::ScalarExact;
                heading(hex?"ENTER HEX COLOR":save?"SAVE AS":layer_name?(s.text_target==6?"NAME THIS GROUP":s.text_target==7?"NAME THIS DESIGN":"NAME LAYER / GROUP"):gallery_text?(s.text_target==3?"SEARCH COMMUNITY":s.text_target==6?"FILTER BY CREATOR":(s.text_target==4||s.text_target==7)?"CREATOR ALIAS":s.text_target==8?"PUBLICATION TITLE":s.text_target==9?"TAGS · SEPARATE WITH SPACES":"REPORT DESIGN"):exact?"TYPE A NUMBER":"EDIT TEXT / NUMBER",25.f);divider();
                if(exact)ImGui::Text("%s, from %g to %g",s.scalar_label.c_str(),s.scalar_lo,s.scalar_hi);
                char *dst=hex?s.hex:s.text;const size_t cap=hex?sizeof(s.hex):sizeof(s.text);
                if(s.last_input_pad){
                    if((pressed&PAD_SQUARE)&&dst[0]){
                        s.scalar_replace=false;
                        size_t n=std::strlen(dst)-1;
                        while(n&&(static_cast<unsigned char>(dst[n])&0xc0)==0x80)--n;
                        dst[n]=0;
                    }
                    if(pressed&PAD_START)s.select_id=hex?"ps_hex_done":save?"ps_save_as_confirm":"ps_text_done";
                    ImGui::TextDisabled("X  Delete     Start  Confirm     B  Cancel");
                }
                ImGui::SetNextItemWidth(-1);text_field("##textEntry",dst,cap);register_item("ps_text_field","Text entry","text",true,false,false);
                const bool lettering=s.mode==PaintMode::Text;
                const char *keys=hex?"0123456789ABCDEF":exact?"0123456789.-":lettering?"1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ#":"1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ-_.";
                int index=0;for(const char *p=keys;*p;++p,++index){if(index%10)ImGui::SameLine();char label[2]={*p,0};
                    if(button("ps_key_"+std::to_string(index),label,{(ImGui::GetWindowContentRegionMax().x-ImGui::GetWindowContentRegionMin().x-9*ImGui::GetStyle().ItemSpacing.x)/10,32*scale})){if(exact&&s.scalar_replace)dst[0]=0;s.scalar_replace=false;const size_t n=std::strlen(dst);if(n+1<cap){dst[n]=*p;dst[n+1]=0;}}}
                if(!hex&&!exact&&button("ps_key_space","Space",{100*scale,0})){const size_t n=std::strlen(dst);if(n+1<cap){dst[n]=' ';dst[n+1]=0;}}ImGui::SameLine();
                if(button("ps_key_backspace","Backspace")){const auto len=std::strlen(dst);if(len)dst[len-1]=0;}ImGui::SameLine();
                if(button("ps_key_clear","Clear"))dst[0]=0;
                if(hex&&button("ps_hex_done","Done",{-1,37*scale})) {uint32_t parsed;if(ps_parse_hex_rgb(dst,parsed)){s.candidate=parsed;ps_mode(PaintMode::Color,"ps_custom_apply");}else ps_show_toast("Enter exactly six RGB hex digits");}
                if(save&&button("ps_save_as_confirm",s.save_apply?"Save & Apply":"Save Design",{-1,37*scale},dst[0]!=0)){
                    if(s.save_apply){if(studio.begin_save_apply(dst))ps_mode(PaintMode::Saving,"ps_save_cancel");else ps_show_toast("Unable to begin save. Choose a valid name.");}
                    else if(studio.save_as(dst,false)){ps_show_toast("Design saved. The car wears it after Save & Apply");ps_mode(PaintMode::Browse);}else ps_show_toast("Unable to save design. Choose a valid name.");
                }
                if(layer_name&&button("ps_text_done",s.text_target>=6?"Save":"Save name",{-1,37*scale},dst[0]!=0)){
                    bool ok=false;
                    if(s.text_target==6){const auto ids=s.selected_layers.empty()?std::vector<uint32_t>{s.selected_layer}:s.selected_layers;ok=studio.save_reusable_group(ids,dst);s.reusable_groups_loaded=false;ps_result(ok,"Group saved","The group could not be saved. Pick artwork layers only.");}
                    else if(s.text_target==7){ok=studio.save_variant([&]{return ps_apply_preset(studio,s.pending_preset);},dst);ps_result(ok,"Saved as a new design","Unable to save variant");}
                    else {ok=s.text_target==2?studio.group_layers(s.selected_layers,dst):studio.rename_layer(s.selected_layer,dst);ps_result(ok,"Name applied","The name could not be saved");}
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
                if(exact&&button("ps_text_done","Set",{-1,37*scale})){char *end=nullptr;const float value=std::strtof(dst,&end);if(end&&end!=dst&&!*end&&std::isfinite(value)&&value>=s.scalar_lo&&value<=s.scalar_hi){s.scalar_exact_id=s.scalar_id;s.scalar_exact_value=value;ps_mode(s.scalar_return_mode,s.scalar_id.c_str());}else ps_show_toast("Enter a number in the allowed range");}
                if(lettering){
                    const std::string value(dst);
                    const bool valid=!value.empty()&&value.size()<=64&&std::all_of(value.begin(),value.end(),[](unsigned char c){return c==' '||c=='#'||(c>='0'&&c<='9')||(c>='A'&&c<='Z')||(c>='a'&&c<='z');});
                    if(!valid)ImGui::TextDisabled("Enter up to 64 letters, digits, # or spaces.");
                    if(button("ps_text_done",s.text_target==8?"Save text":"Continue to placement",{-1,37*scale},valid)){
                        if(s.text_target==8){const bool ok=studio.set_layer_text(s.selected_layer,value);ps_result(ok,"Text updated","The text could not be changed");if(ok)ps_mode(PaintMode::Browse);}
                        else{s.text_placement=true;s.position_valid=false;s.anchor_locked=false;s.preview_layer=0;
                            if(s.last_input_pad&&studio.active_preset()==paint_studio::CameraPreset::Hero34){s.pointer_x=.55f;s.pointer_y=.56f;}
                            s.width=.14f;s.height=.085f;s.rotation=0;s.projector_mode=true;s.projector_triangle=UINT32_MAX;s.vinyl_skew=0;s.mirror=false;s.mirror_mode=0;s.transform_flip=false;s.last_transform_u=-1;ps_mode(PaintMode::Placement,"ps_stamp_vinyl");}
                    }
                }
                if(button("ps_text_cancel","Cancel",{-1,0})){
                    if(gallery_text&&s.text_target>=7)ps_mode(PaintMode::Share,"ps_share_export");else ps_cancel(studio);
                }
            } else if(s.mode==PaintMode::FileBrowser) {
                heading("ADD PICTURE",25.f);divider();ImGui::TextWrapped("%s",s.folder.c_str());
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
                if(ec)ImGui::TextDisabled("This folder cannot be opened");
                if(button("ps_file_cancel","Cancel",{-1,0}))ps_cancel(studio);
            } else if(s.mode==PaintMode::External) {
                heading("EXTERNAL ARTWORK EDIT",26.f);divider();
                ImGui::TextWrapped("Open this working copy in an image editor and save it. Accept the update here when ready.");
                ImGui::TextWrapped("%s",host_path_utf8(host_path(s.external_path).filename()).c_str());
                const bool busy=ps_desktop_busy()||g_paint_picker.pending;
                const float edit_column=(ImGui::GetContentRegionAvail().x-7*scale)/2;
                if(button("ps_external_open",s.external_editor.empty()?"Open in default application":"Open in your picture editor",{edit_column,36*scale},!busy&&overlay_platform_can_pick_file()))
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
                if(button("ps_external_accept",conflict?"Replace this layer with your edited copy":"Accept external update",{edit_column,42*scale},s.external_changed)){ps_result(studio.accept_external_edit(conflict),"External image applied","Update rejected: locked/missing layer or changed dimensions; import as new layer instead");}
                ImGui::SameLine();if(button("ps_external_import_new","Add your edited copy as a new layer",{edit_column,42*scale},s.external_changed)){if(studio.import_png(s.external_path)){studio.stop_external_edit();s.external_watching=false;ps_mode(PaintMode::Browse);}}
                if(button("ps_external_continue","Continue editing while watching",{edit_column,42*scale}))ps_mode(PaintMode::Browse);
                ImGui::SameLine();if(button("ps_external_stop","Stop watching / keep current",{edit_column,42*scale})){studio.stop_external_edit();s.external_watching=false;ps_mode(PaintMode::Browse);}
            } else if(s.mode==PaintMode::GalleryDetail) {
                heading("COMMUNITY DESIGN",26.f);divider();
                const auto live_listing=std::find_if(gallery.listings().begin(),gallery.listings().end(),[&](const auto &entry){return entry.revision==s.listing.revision;});
                if(live_listing!=gallery.listings().end())s.listing=*live_listing;
                ImGui::TextWrapped("%s",s.listing.title.c_str());ImGui::Text("Creator: %s",s.listing.creator.c_str());ImGui::Text("Permission: %s",s.listing.permission=="editable_remix"?"Editable remix allowed":"Baked appearance only");ImGui::Text("Version: %.24s",s.listing.revision.c_str());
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
                    else {pic=ps_thumbnail(verified->preview_path);if(pic.ok()){ImGui::TextDisabled("Preview");ImGui::Image(static_cast<ImTextureID>(pic.tex),{200*scale,100*scale});}}
                    const bool compatible=verified->metadata.car_stem==studio.car_stem()&&verified->metadata.vehicle_layout==s.layout_hash;
                    if(!compatible)ImGui::TextDisabled("Pick the car this design is for.");
                    if(button("ps_gallery_import","Save to My Designs",{-1,42*scale},compatible)) {s.chosen_revision=*verified;s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_confirm");}
                } else {
                    if(!s.listing.preview_path.empty()){
                        auto pic=ps_gallery_body(s.listing.preview_path,s.listing.layout,{s.listing.roughness,s.listing.metallic,s.listing.clearcoat,s.listing.paint_effect});
                        if(!pic.ok())pic=ps_thumbnail(s.listing.preview_path);
                        if(pic.ok()){ImGui::TextDisabled("Preview. Download the design to use it.");ImGui::Image(static_cast<ImTextureID>(pic.tex),{400*scale,225*scale});}
                    }
                    if(s.listing.status!="published")ImGui::TextDisabled("Download available after publication is approved.");
                    if(button("ps_gallery_download","Download & verify",{-1,42*scale},!busy&&s.listing.status=="published"))gallery.download(s.listing.revision);
                }
                if(gallery.creator().empty())ImGui::TextDisabled("Make a creator profile to report this design.");
                else if(s.listing.status!="published"||s.listing.visibility=="private")ImGui::TextDisabled("Only shared designs can be reported.");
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
                    if(button("ps_room_share_toggle",s.room_offer_picker?"Cancel":"Share with a player here",{-1,36*scale},gallery.connected()))s.room_offer_picker=!s.room_offer_picker;
                    if(s.room_offer_picker) {
                        ImGui::TextWrapped("Pick a player. They choose if they want to download it.");
                        for(const auto& target:targets) {
                            const std::string label="Offer to "+target.name;
                            if(button("ps_room_send_"+std::to_string(target.id),label.c_str(),{-1,32*scale})) {
                                if(netplay::session().offer_design(target,s.listing.revision,s.listing.title)) {
                                    ps_show_toast("Offer queued for "+target.name+". Delivery is not confirmed.");s.room_offer_picker=false;
                                } else ps_show_toast("It could not be sent. Try again.");
                            }
                        }
                    }
                } else if(netplay::session().active())ImGui::TextDisabled("Share this design online first, and have another player in your lobby.");
                const auto remembered=netplay::session().design_friends();
                const bool friend_share_allowed=s.listing.status=="published"&&(s.listing.visibility!="private"||s.listing.creator==gallery.creator());
                if(friend_share_allowed){
                    if(button("ps_friend_share_toggle",s.friend_offer_picker?"Cancel":"Share with remembered friend",{-1,36*scale},gallery.configured()&&!gallery.creator().empty()&&!remembered.empty())){
                        s.friend_offer_picker=!s.friend_offer_picker;s.friend_share_rights=false;
                    }
                    if(remembered.empty())ImGui::TextDisabled("No remembered friends yet. Play together first.");
                    if(s.friend_offer_picker){
                        ImGui::TextWrapped("Your friend finds it in Shared With Me and chooses if they want to use it.");
                        if(button("ps_friend_share_rights",s.friend_share_rights?"You may share this artwork":"I may share this artwork",{-1,34*scale},true,s.friend_share_rights))s.friend_share_rights=!s.friend_share_rights;
                        for(size_t i=0;i<remembered.size();++i){
                            if(button("ps_friend_send_"+std::to_string(i),("Send to "+remembered[i].name).c_str(),{-1,32*scale},s.friend_share_rights&&gallery.state()!=paint_gallery::State::Busy)){
                                if(gallery.send_friend_offer(remembered[i].channel,s.listing.revision,true)){s.friend_offer_picker=false;s.friend_share_rights=false;}
                                else ps_show_toast("Unable to queue friend offer");
                            }
                        }
                    }
                }
                const bool hidden=s.hidden_revisions.contains(s.listing.revision);
                if(button("ps_gallery_hide",hidden?"Show design in my gallery":"Hide this design",{-1,36*scale})) {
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
                if(own&&s.listing.newer_revision.empty()&&(!same_layout||studio.is_dirty()||studio.source_read_only()))ImGui::TextDisabled("Save a design for this car before you share an update.");
                if(own&&s.listing.newer_revision.empty()&&s.listing.version<UINT32_MAX&&button("ps_gallery_update","Share your saved design as an update",{-1,36*scale},!busy&&same_layout&&!studio.is_dirty()&&!studio.source_read_only()&&!studio.design_id().empty())) {
                    s.gallery_update_of=s.listing.revision;s.gallery_update_version=s.listing.version+1;s.share_remix=s.listing.permission=="editable_remix";
                    s.shared_package.clear();s.last_shared_code.clear();s.gallery_visibility=0;s.gallery_title=studio.title();s.gallery_tags.clear();s.gallery_rights=false;
                    std::snprintf(s.creator,sizeof(s.creator),"%s",gallery.creator().c_str());ps_mode(PaintMode::Share,"ps_share_export");
                }
                if(!s.listing.newer_revision.empty()) {
                    ImGui::TextColored(accent,"New version available. Your car keeps this one.");
                    if(gallery.downloaded().revision==s.listing.newer_revision) {
                        const auto &next=gallery.downloaded();const auto &m=next.metadata;
                        const paint_studio::PaintMaterial material{m.roughness,m.metallic,m.clearcoat,m.paint_effect};
                        auto newer=ps_gallery_body(next.preview_path,m.vehicle_layout,material);
                        if(newer.ok()){ImGui::TextDisabled("New version, on the car");ImGui::Image(static_cast<ImTextureID>(newer.tex),{240*scale,135*scale});}
                        else {newer=ps_thumbnail(next.preview_path);if(newer.ok()){ImGui::TextDisabled("New version, flat picture");ImGui::Image(static_cast<ImTextureID>(newer.tex),{200*scale,100*scale});}}
                        if(button("ps_gallery_update_preview","Save newer version to My Designs",{-1,36*scale},same_layout)){
                            s.chosen_revision=gallery.downloaded();s.cached_selection=true;ps_mode(PaintMode::Import,"ps_import_cancel");
                        }
                    } else if(button("ps_gallery_update_download","Download new version",{-1,36*scale},!busy))gallery.download(s.listing.newer_revision);
                }
                if(!gallery.message().empty())ImGui::TextWrapped("%s",gallery.message().c_str());
                if(button("ps_gallery_back","Back",{-1,42*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::Share) {
                ImGui::TextColored(accent,"SHARE DESIGN");
                const auto local_preview=host_path(studio.user_data_root())/"liveries"/host_path(studio.car_stem())/host_path(studio.design_id())/"preview.png";
                const auto review_pic=ps_gallery_body(host_path_utf8(local_preview),s.layout_hash,studio.base_material());
                if(review_pic.ok()){ImGui::Image(static_cast<ImTextureID>(review_pic.tex),{260*scale,146*scale});ImGui::SameLine();}
                ImGui::BeginGroup();ImGui::Text("Design: %s",studio.title().c_str());ImGui::Text("Vehicle: %s",shown_car(studio.car_stem()).c_str());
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
                ImGui::TextWrapped("Choose if others may change your artwork.");
                const float permission_w=(ImGui::GetContentRegionAvail().x-7*scale)/2;
                if(button("ps_share_baked","Cannot be changed",{permission_w,36*scale},true,!s.share_remix)&&s.share_remix){s.share_remix=false;s.shared_package.clear();s.last_shared_code.clear();}
                ImGui::SameLine();if(button("ps_share_editable","Allow editable remix",{permission_w,36*scale},!studio.source_read_only(),s.share_remix)&&!s.share_remix){s.share_remix=true;s.shared_package.clear();s.last_shared_code.clear();}
                if(button("ps_share_export","Save as a file to share",{-1,42*scale},s.creator[0]!='\0')) {
                    const std::string dir=studio.user_data_root()+"/liveries/exports";std::error_code ec;std::filesystem::create_directories(host_path(dir),ec);
                    paint_library::ShareMetadata metadata;metadata.title=s.gallery_title;metadata.creator=s.creator;metadata.car_stem=studio.car_stem();metadata.design_id=studio.design_id();metadata.vehicle_layout=s.layout_hash;metadata.permission=s.share_remix?paint_library::Permission::EditableRemix:paint_library::Permission::BakedOnly;
                    std::istringstream tag_stream(s.gallery_tags);std::string tag;while(tag_stream>>tag)metadata.tags.push_back(std::move(tag));
                    metadata.updates_revision=s.gallery_update_of;metadata.version=s.gallery_update_version;
                    for(const auto &design:paint_library::list_local(studio.user_data_root(),studio.car_stem()))if(design.design_id==studio.design_id()){
                        metadata.parent_revision=design.revision;break;
                    }
                    paint_library::SharedRevision result;std::string error;const bool ok=!ec&&paint_library::export_revision(studio.user_data_root(),metadata,dir+"/livery-"+std::to_string(platform_time_us())+".eodlivery",result,error);ps_result(ok,"Share package exported: "+host_path_utf8(host_path(result.package_path).filename()),error.empty()?"Could not save the picture":error);if(ok){s.last_shared_code=result.revision;s.shared_package=result.package_path;}
                }
                if(!s.shared_package.empty()){ImGui::TextUnformatted("Verified share package ready");
                    ImGui::SameLine();if(button("ps_share_folder","Open export folder",{180*scale,25*scale},!ps_desktop_busy()&&overlay_platform_can_pick_file()))
                        ps_launch_desktop(host_path_utf8(host_path(s.shared_package).parent_path()),{},s.shared_package);
                    const auto room_targets=netplay::session().design_share_targets();
                    if(!room_targets.empty()){
                        ImGui::TextWrapped("Send this design to one player here. They choose if they want it. The limit is 64 MB.");
                        if(button("ps_local_room_share",s.room_offer_picker?"Cancel":"Send to a player here",{-1,36*scale}))s.room_offer_picker=!s.room_offer_picker;
                        if(s.room_offer_picker){
                            if(button("ps_local_room_rights",s.gallery_rights?"Confirmed: I have permission to share this artwork":"I may share this artwork",{-1,34*scale},true,s.gallery_rights))s.gallery_rights=!s.gallery_rights;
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
                        if(s.gallery_visibility!=2&&button("ps_gallery_rights",s.gallery_rights?"Confirmed: I have permission to share this artwork":"I may share this artwork",{-1,34*scale},true,s.gallery_rights))s.gallery_rights=!s.gallery_rights;
                        if(button("ps_gallery_publish",s.gallery_visibility==2?"Save online, only for you":"Share to Community",{-1,38*scale},gallery.state()!=paint_gallery::State::Busy&&(s.gallery_visibility==2||s.gallery_rights))) {
                            const char* visibility=s.gallery_visibility==0?"public":s.gallery_visibility==1?"unlisted":"private";
                            if(!gallery.publish(s.shared_package,s.last_shared_code,visibility,s.gallery_rights))ps_show_toast("Unable to start publication. Check your creator account and try again.");
                        }
                        if(gallery.state()==paint_gallery::State::Busy){const float progress=gallery.upload_progress();
                            if(progress>=0.f){ImGui::TextUnformatted(progress>=1.f?"Upload sent · awaiting service receipt":"Sending design");progress_bar(progress,{-1,20*scale});}
                            else ImGui::TextUnformatted("Contacting gallery service...");}
                        else if(gallery.state()==paint_gallery::State::Error)ImGui::TextWrapped("%s",gallery.error().c_str());
                        else if(!gallery.message().empty())ImGui::TextWrapped("%s",gallery.message().c_str());
                    } else if(gallery.configured())ImGui::TextDisabled("Make a creator profile in Community first.");
                }
                if(button("ps_share_cancel","Done / Back",{-1,36*scale}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Import) {
                if(s.cached_selection){heading("SHARED DESIGN",25.f);divider();ImGui::Text("%s  /  %s",s.chosen_revision.metadata.title.c_str(),s.chosen_revision.metadata.creator.c_str());ImGui::TextUnformatted(s.chosen_revision.metadata.permission==paint_library::Permission::EditableRemix?"Editable remix permitted":"Baked appearance only");ImGui::Text("Version: %.20s",s.chosen_revision.revision.c_str());
                    if(button("ps_import_confirm","Save to My Designs",{-1,40*scale})){paint_library::DesignSummary result;std::string error;if(paint_library::import_revision(studio.user_data_root(),s.chosen_revision,studio.car_stem(),s.layout_hash,result,error)){ps_show_toast("Saved to My Designs");s.cached_selection=false;ps_switch_tab(studio,PaintTab::Library);}else ps_show_toast(error);}
                } else if([](const std::string &path){auto ext=host_path_utf8(host_path(path).extension());for(char &ch:ext)ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));return ext==".eodlivery";}(s.import_path)) {
                    heading("VERIFY SHARE PACKAGE",25.f);divider();ImGui::TextWrapped("%s",s.import_path.c_str());ImGui::TextWrapped("Checks the file and shows which car it is for before you add it.");
                    if(button("ps_import_confirm","Verify package",{-1,40*scale})){std::string error;if(paint_library::cache_local_revision(studio.user_data_root(),s.import_path,s.chosen_revision,error))s.cached_selection=true;else ps_show_toast(error);}
                } else {
                    heading("ADD PICTURE",26.f);divider();ImGui::TextWrapped("%s",host_path_utf8(host_path(s.import_path).filename()).c_str());
                    const auto pic=ps_thumbnail(s.import_path);
                    if(pic.ok()) {
                        at(30,132);const ImVec2 pos=ImGui::GetCursorScreenPos();auto *draw=ImGui::GetWindowDrawList();
                        const float ww=std::min(562.f*px,mw*.48f),hh=212.f*px,cell=12.f*px;
                        for(int y=0;y*cell<hh;++y)for(int x=0;x*cell<ww;++x)
                            draw->AddRectFilled({pos.x+x*cell,pos.y+y*cell},{pos.x+std::min(ww,(x+1)*cell),pos.y+std::min(hh,(y+1)*cell)},(x+y)%2?IM_COL32(89,94,104,255):IM_COL32(56,60,69,255));
                        const float iw=std::min(ww,hh*pic.aspect),ih=iw/pic.aspect;
                        const ImVec2 a{pos.x+(ww-iw)*.5f,pos.y+(hh-ih)*.5f};
                        draw->AddImage(static_cast<ImTextureID>(pic.tex),a,{a.x+iw,a.y+ih});
                        draw->AddRect(pos,{pos.x+ww,pos.y+hh},paint_ui::tokens::col_border_metal(120),4*px);
                        at(620,106);property("File type","PNG");
                        at(620,158);property("Aspect ratio",std::to_string(pic.aspect));
                        at(620,210);property("Target",s.import_part.empty()?"All paintable artwork":s.import_part);
                    } else {at(30,132);ImGui::TextDisabled("PNG cannot be decoded. Select another image.");}
                    at(30,356);ImGui::TextWrapped("Goes on: %s",s.import_part.empty()?"All paintable artwork":s.import_part.c_str());
                    const auto parts=studio.paintable_parts();
                    if(button("ps_import_target","Next part",{},!parts.empty())){
                        const auto next=std::find(parts.begin(),parts.end(),s.import_part);
                        s.import_part=s.import_part.empty()?parts.front():next!=parts.end()&&std::next(next)!=parts.end()?*std::next(next):std::string{};
                    }ImGui::SameLine();if(button("ps_import_target_all","All artwork",{},!s.import_part.empty()))s.import_part.clear();
                    const bool editable=pic.ok()&&!studio.source_read_only();
                    at(30,430);const float import_w=(mw-88*px)/3;
                    if(button("ps_import_confirm","Add flat picture",{import_w,44*px},editable)){if(studio.import_png(s.import_path,s.import_part)){ps_show_toast("Picture added");ps_mode(PaintMode::Browse);}else ps_show_toast("This picture could not be added to this part");}
                    ImGui::SameLine();if(button("ps_import_decal","Place editable decal",{import_w,44*px},editable)){
                        if(studio.begin_edit()) {
                            s.u=.5f;s.v=.5f;s.width=.26f;s.height=std::clamp(s.width/pic.aspect,.005f,2.f);s.rotation=0;
                            s.text_placement=false;s.projector_mode=false;s.projector_triangle=UINT32_MAX;s.vinyl_skew=0;s.transform_flip=false;s.mirror=false;s.mirror_mode=0;s.last_transform_u=-1;s.projector_valid=true;
                            const auto id=studio.add_stripe_or_decal(s.import_path,s.u,s.v,s.width,s.height,0,0xFFFFFFFFu,false);
                            if(id){s.selected_layer=id;s.tab=PaintTab::Vinyl;s.sheet=false;ps_mode(PaintMode::LayerEdit,"ps_transform_apply");}
                            else{studio.cancel_edit();ps_show_toast("The picture could not be added");}
                        }
                    }
                }
                at(30,482);if(button("ps_import_cancel","Cancel",{mw-60*px,36*px}))ps_cancel(studio);
            } else if(s.mode==PaintMode::Commands) {
                heading("PAINT SHOP COMMANDS",25.f);divider();
                if(button("ps_save","Save & Apply",{-1,40*scale})&&ps_save_current(studio))ps_mode(PaintMode::Browse);
                if(button("ps_save_draft","Save Draft",{-1,40*scale})){ps_save_draft(studio);ps_mode(PaintMode::Browse);}
                if(button("ps_command_undo","Undo",{-1,40*scale},studio.can_undo())){ps_step_history(studio,false);ps_mode(PaintMode::Browse);}
                if(button("ps_command_redo","Redo",{-1,40*scale},studio.can_redo())){ps_step_history(studio,true);ps_mode(PaintMode::Browse);}
                if(button("ps_command_cancel","Keep editing",{-1,40*scale}))ps_mode(PaintMode::Browse);
            } else if(s.mode==PaintMode::Camera) {
                at(18,14);heading("CAMERA ADJUST",20.f);
                at(18,52);ImGui::TextWrapped("%s",s.camera_return_mode==PaintMode::Placement||s.camera_return_mode==PaintMode::LayerEdit?"Artwork placement paused":"Adjust your view of the vehicle");
                constexpr int quick[]={0,1,2,5};constexpr const char *quick_names[]={"Hero","Left","Right","Roof"};
                for(int i=0;i<4;++i){at(18+(i%2)*154,92+(i/2)*38);const auto preset=static_cast<paint_studio::CameraPreset>(quick[i]);
                    if(button("ps_camera_quick_"+std::to_string(quick[i]),quick_names[i],{146*px,34*px},true,studio.active_preset()==preset))studio.set_camera_preset(preset,false);}
                at(18,170);if(button("ps_camera_quick_reset","Reset view",{146*px,32*px}))studio.set_camera_preset(studio.active_preset(),false);
                at(172,170);if(button("ps_camera_done","Done",{146*px,32*px}))ps_mode(s.camera_return_mode,s.camera_return_focus.c_str());
                at(18,208);if(button("ps_camera_cancel","Restore camera",{300*px,27*px}))ps_cancel(studio);
                if(window("##PaintCameraFlyout",w-408*px,panel_top,376*px,286*px)){
                    at(22,14);heading("CAMERA VIEWS",20.f);divider();
                    constexpr const char *views[]={"Hero","Left","Right","Front","Rear","Roof","Hood"};
                    static_assert(std::size(views)==static_cast<int>(paint_studio::CameraPreset::Count));
                    for(int i=0;i<int(std::size(views));++i){
                        const auto preset=static_cast<paint_studio::CameraPreset>(i);
                        at(22+(i%4)*85,56+(i/4)*84);
                        if(icon_tile("ps_camera_"+std::to_string(i),views[i],77*px,true,studio.active_preset()==preset))
                            studio.set_camera_preset(preset,false);
                    }
                    at(277,140);if(icon_tile("ps_camera_pan",s.camera_pan?"Pan":"Orbit",77*px,true,s.camera_pan))s.camera_pan=!s.camera_pan;
                    at(22,228);if(button("ps_camera_reset","Reset camera",{332*px,36*px}))studio.set_camera_preset(studio.active_preset(),false);
                }ImGui::End();

            }
        }ImGui::End();
    }
    zoom(1.f);
    bool over_control=over_frame;
    if(placing&&!modal&&ps_placing()) {
        static paint_place::View view;
        static const Config menu_defaults;
        bool xbox=true;
        if(s.last_input_pad)overlay_platform_device(std::max(0,ps_input_port()),&xbox);
        const auto glyphs=!s.last_input_pad?frontend::Glyphs::Keyboard:xbox?frontend::Glyphs::Xbox:frontend::Glyphs::PlayStation;
        const bool on_car=ps_on_car();
        paint_place::State state;
        const auto &mesh=studio.mesh_triangles();
        if(s.projector_triangle<mesh.size()) {
            const auto surface=surface_of(mesh[s.projector_triangle]);
            state.panel=surface==paint_studio::PaintSurface::Body?"On the body":std::string("On the ")+ps_surface_label(surface);
            for(size_t n=7;n<state.panel.size();++n)state.panel[n]=char(std::tolower(static_cast<unsigned char>(state.panel[n])));
        }
        if(s.sheet)state.panel="Wrapped over the car";
        state.name=s.text_placement?s.text:kPaintShapes[s.selected_shape].label;
        if(s.mode==PaintMode::LayerEdit)for(const auto &layer:studio.layers())if(layer.id==s.selected_layer)state.name=layer.name;
        state.side=ps_side(studio);state.editing=s.mode==PaintMode::LayerEdit;state.settings=!on_car;state.ready=place_ready();
        const int percent=int(std::lround(100*s.width/std::max(.001f,s.place_base)));
        const int turned=int(std::lround((s.upright_flip?-1.f:1.f)*std::remainder(s.rotation-s.upright_rotation,360.f)));
        constexpr const char *mirrors[]={"Off","Both read","Reflected","Two copies"};
        state.tiles={{"ps_place_size","Size",std::to_string(percent)+"%","",true},{"ps_place_turn","Turn",std::to_string(turned)+"\xC2\xB0","",true},
            {"ps_place_flip","Flip",s.transform_flip!=s.upright_flip?"On":"Off",s.last_input_pad?xbox?"LS":"L3":"F",false}};
        if(!state.editing||s.mirror||s.sheet)state.tiles.push_back({"ps_place_mirror","Mirror",s.mirror_mode&&!s.mirror?"Not here":mirrors[s.mirror_mode],s.last_input_pad?xbox?"RS":"R3":"M",false});
        state.tiles.push_back({"ps_place_settings","All settings",s.sheet?"Colors, stretch":"Stretch, wrap","",false});
        const frontend::Page::Frame frame{float(w),float(h),glyphs,menu_defaults.menu_pad,g_menu?std::clamp(g_menu->cfg().text_size,100,200)/100.f:1.f};
        const bool mouse=ps_mouse_allowed()&&!s.last_input_pad&&!io.WantCaptureMouse;
        const bool clicked=mouse&&lmb&&!s.previous_lmb;
        for(const auto &c:view.draw(stage_draw,frame,state,mouse?ImVec2(g_mx,g_my):ImVec2(-1,-1))) {
            const bool inside=mouse&&g_mx>=c.a.x&&g_mx<c.b.x&&g_my>=c.a.y&&g_my<c.b.y;
            over_control|=inside;
            widgets.push_back({c.id,c.label,c.role,c.a.x,c.a.y,c.b.x-c.a.x,c.b.y-c.a.y,c.enabled,c.selected});
            if(paint_shop_input::activate(c.enabled,clicked&&inside,c.id,remote,s.select_id,consumed)){s.select_id.clear();place_action=c.id;}
        }
        const auto resize=[&](float to){const float by=to/std::max(1.f,float(percent));const float most=s.sheet?2.f:1.f;s.width=std::clamp(s.width*by,.01f,most);s.height=std::clamp(s.height*by,.01f,most);};
        const float way=s.upright_flip?-1.f:1.f;
        if(place_action.starts_with("ps_side_"))ps_look_at_side(studio,place_action.back()-'0');
        else if(place_action=="ps_place_size_less")resize(float(std::max(5,percent-5)));
        else if(place_action=="ps_place_size_more")resize(float(percent+5));
        else if(place_action=="ps_place_turn_less")s.rotation=std::remainder(s.rotation-5*way,360.f);
        else if(place_action=="ps_place_turn_more")s.rotation=std::remainder(s.rotation+5*way,360.f);
        else if(place_action=="ps_place_flip"){s.transform_flip=!s.transform_flip;s.last_transform_u=-1;}
        else if(place_action=="ps_place_mirror")next_mirror();
        else if(place_action=="ps_place_settings")s.open_place_settings=true;
        const bool commit=place_action==ps_place_commit();
        if(on_car)place_artwork();
        if(commit&&place_ready())place_commit();
    }
    // Unified direct mouse/reticle surface interaction. The raycaster receives screen-normalised coordinates.
    const bool surface=ps_mouse_allowed()&&!modal&&!io.WantCaptureMouse&&!over_control&&g_my>=stage_top&&g_my<dock_y;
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
            else ps_show_toast("Choose a part to paint");
        }
    }
    const bool paused_transform=s.mode==PaintMode::Camera&&
        (s.camera_return_mode==PaintMode::Placement||s.camera_return_mode==PaintMode::LayerEdit);
    if(paused_transform||(!modal&&(s.mode==PaintMode::Placement||s.mode==PaintMode::LayerEdit))) {
        using namespace paint_studio::projection;
        const bool manipulating=paused_transform||s.mode==PaintMode::LayerEdit||s.anchor_locked;
        if(paused_transform||!lmb)s.transform_handle=0;
        if(s.sheet) {
            paint_studio::Layer shown;
            shown.uv_x=s.u;shown.uv_y=s.v;shown.uv_w=s.width;shown.uv_h=s.height;shown.rot_deg=s.rotation;shown.skew=s.vinyl_skew;
            const float aspect=static_cast<float>(w)/h;
            if(s.mirror&&!s.transform_handle) {  // handles go to the copy in view
                float u,v,x,y;
                s.sheet_copy=studio.sheet_from_screen(.5f,.5f,aspect,u,v)&&std::abs(u-.5f)>.1f?ps_sheet_way(u)<0:!studio.screen_from_sheet(s.u,s.v,aspect,x,y)&&studio.screen_from_sheet(1-s.u,s.v,aspect,x,y);
            }
            if(!s.mirror)s.sheet_copy=false;
            if(s.sheet_copy){shown.uv_x=1-s.u;shown.rot_deg=-s.rotation;shown.skew=-s.vinyl_skew;}
            const float way=s.sheet_copy?-1.f:1.f;
            const auto &car=studio.sheet_layout();
            const auto on_screen=[&](float u,float v,ImVec2 &out){float x,y;if(!studio.screen_from_sheet(u,v,aspect,x,y))return false;out={x*w,y*h};return true;};
            const auto spot=[&](float x,float y,ImVec2 &out){float u,v;studio.sheet_layer_point(shown,x,y,u,v);return on_screen(u,v,out);};
            const auto col=IM_COL32(255,175,67,255);
            dl->PushClipRect({0,stage_top},{float(w),dock_y},true);
            constexpr float corners[5][2]={{-.5f,-.5f},{.5f,-.5f},{.5f,.5f},{-.5f,.5f},{-.5f,-.5f}};
            constexpr int steps=14;
            for(int side=0;side<4;++side) {  // the outline follows the car; parts out of sight are left out
                ImVec2 last;bool had=false;
                for(int n=0;n<=steps;++n) {
                    const float k=float(n)/steps;ImVec2 at;
                    const bool seen=spot(corners[side][0]+(corners[side+1][0]-corners[side][0])*k,corners[side][1]+(corners[side+1][1]-corners[side][1])*k,at);
                    if(seen&&had&&std::hypot(at.x-last.x,at.y-last.y)<.25f*h)dl->AddLine(last,at,col,2*scale);
                    last=at;had=seen;
                }
            }
            ImVec2 handles[6];bool shows[6];
            shows[0]=spot(0,0,handles[0]);
            for(int n=0;n<4;++n)shows[n+1]=spot(corners[n][0],corners[n][1],handles[n+1]);
            shows[5]=spot(0,-.75f,handles[5]);
            for(int n=1;n<5;++n)if(shows[n])dl->AddRectFilled({handles[n].x-5*scale,handles[n].y-5*scale},{handles[n].x+5*scale,handles[n].y+5*scale},col);
            for(const int n:{0,5})if(shows[n])dl->AddCircle(handles[n],7*scale,col,24,2*scale);
            dl->PopClipRect();
            float u=0,v=0;
            const auto reach=[&]{return std::max(1e-4f,std::hypot((u-shown.uv_x)*car.width,(v-s.v)*car.height));};
            const auto angle=[&]{return std::atan2((v-s.v)*car.height,(u-shown.uv_x)*car.width);};
            if(!paused_transform&&!s.last_input_pad&&surface&&click_started&&studio.sheet_from_screen(g_mx/w,g_my/h,aspect,u,v)) {
                s.transform_handle=1;s.focus=ps_place_commit();
                float best=14*scale;
                for(int n=1;n<6;++n)if(shows[n])if(const float away=std::hypot(g_mx-handles[n].x,g_my-handles[n].y);away<best){best=away;s.transform_handle=n+1;}
                s.sheet_grab_u=u;s.sheet_grab_v=v;s.sheet_start_u=s.u;s.sheet_start_v=s.v;
                s.drag_start_width=s.width;s.drag_start_height=s.height;s.drag_start_rotation=s.rotation;s.drag_start_distance=reach();s.drag_start_angle=angle();
            } else if(!paused_transform&&lmb&&s.transform_handle&&studio.sheet_from_screen(g_mx/w,g_my/h,aspect,u,v)) {
                if(s.transform_handle==1) {
                    s.u=std::clamp(s.sheet_start_u+(u-s.sheet_grab_u)*way,0.f,1.f);
                    s.v=std::clamp(s.sheet_start_v+v-s.sheet_grab_v,0.f,1.f);
                } else if(s.transform_handle==6)s.rotation=std::remainder(s.drag_start_rotation+way*(angle()-s.drag_start_angle)*57.2957795f,360.f);
                else {
                    const float ratio=reach()/s.drag_start_distance;
                    s.width=std::clamp(s.drag_start_width*ratio,.01f,2.f);s.height=std::clamp(s.drag_start_height*ratio,.01f,2.f);
                }
            }
        }
        if(manipulating&&s.projector_mode&&s.projector_triangle!=UINT32_MAX){
            Frame anchor;
            const auto& mesh=studio.mesh_triangles();
            if(s.projector_triangle<mesh.size()&&frame(mesh,s.projector_triangle,s.u,s.v,anchor,false,surface_of(mesh[s.projector_triangle]))){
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
                    const float inset=placing||studio.hud_hidden()?0.f:235*scale;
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
        if(!s.sheet&&!s.last_input_pad&&surface&&s.transform_handle<=1&&(!manipulating||lmb)) {
            s.pointer_x=g_mx/w;s.pointer_y=g_my/h;
            const float aspect=static_cast<float>(w)/h;
            const bool on_car=ps_aim(studio,aspect);
            if(lmb)s.side_follow_until=0;
            if(click_started&&on_car){s.anchor_locked=true;s.focus=ps_place_commit();}
        }
        if(s.mode==PaintMode::Placement&&!studio.hud_hidden()) {
            const ImVec2 c{s.aim_x*w,s.aim_y*h};const auto col=IM_COL32(255,175,67,255);
            dl->AddCircle(c,15*scale,col,32,2*scale);dl->AddLine({c.x-23*scale,c.y},{c.x+23*scale,c.y},col,2*scale);dl->AddLine({c.x,c.y-23*scale},{c.x,c.y+23*scale},col,2*scale);
        }
    }
    if(!direct_garage&&!modal&&s.tab==PaintTab::Tools&&s.mode==PaintMode::Browse){
        if(s.last_input_pad){s.pointer_x=std::clamp(s.pointer_x+lx*dt*.5f,0.f,1.f);s.pointer_y=std::clamp(s.pointer_y+ly*dt*.5f,stage_top/h,dock_y/h);}
        else if(surface){s.pointer_x=g_mx/w;s.pointer_y=g_my/h;}
        paint_studio::RayHit hit;
        const bool flat_canvas=s.uv_split||ps_flat_only();
        if(flat_canvas){const float px=s.pointer_x*w,py=s.pointer_y*h;
            if(px>=s.uv_min.x&&px<=s.uv_max.x&&py>=s.uv_min.y&&py<=s.uv_max.y){hit.hit=true;hit.uv[0]=(px-s.uv_min.x)/(s.uv_max.x-s.uv_min.x);hit.uv[1]=(py-s.uv_min.y)/(s.uv_max.y-s.uv_min.y);}
        }else hit=studio.update_pointer(s.pointer_x,s.pointer_y,static_cast<float>(w)/h);
        if(rt<=.2f&&!lmb)s.wait_brush_release=false;
        const bool drawing=!s.wait_brush_release&&s.scalar_id.empty()&&(s.last_input_pad?rt>.2f:lmb&&(surface||s.drawing));
        if(!studio.hud_hidden())dl->AddCircle({s.pointer_x*w,s.pointer_y*h},std::clamp(studio.brush_size_px()*.4f,5.f,70.f)*scale,hit.hit?IM_COL32(255,174,66,255):IM_COL32(237,88,55,255),32,2*scale);
        if(drawing&&hit.hit&&!s.fill_preview){
            if(s.tool==PaintTool::Brush||s.tool==PaintTool::Eraser) {
                if(!s.drawing&&studio.begin_edit()){s.drawing=true;s.stroke_has_hit=false;}
                if(s.drawing){
                    const bool jump=!s.stroke_has_hit||s.stroke_part!=hit.part_name||std::abs(hit.uv[0]-s.stroke_u)>.25f||std::abs(hit.uv[1]-s.stroke_v)>.25f;
                    if(jump){s.stroke_u=hit.uv[0];s.stroke_v=hit.uv[1];s.stroke_x=s.pointer_x;s.stroke_y=s.pointer_y;}
                    if(s.tool==PaintTool::Brush){
                        if(flat_canvas)studio.paint_uv_stroke(s.stroke_u,s.stroke_v,hit.uv[0],hit.uv[1],s.art_color,studio.brush_size_px(),studio.brush_hardness(),studio.brush_opacity(),studio.symmetry());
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
    if((!modal&&surface)||(camera_surface&&!over_frame)){if(rmb){if(s.mode==PaintMode::Camera&&s.camera_pan)studio.pan_camera(-dx*turn*.67f,dy*turn*.67f);else studio.orbit_camera(dx*turn,dy*turn*.85f);}else if(mmb){studio.pan_camera(-dx*turn*.67f,dy*turn*.67f);}if(s.wheel_delta!=0)studio.zoom_camera(-s.wheel_delta*.55f);}
    if(!studio.hud_hidden()&&!placing)draw_frame();
    s.previous_lmb=lmb;s.wheel_delta=0;s.select_id.clear();
    zoom(1.25f);
    if(!s.toast_msg.empty()&&platform_time_us()<s.toast_until_us){const auto size=ImGui::CalcTextSize(s.toast_msg.c_str());const ImVec2 a{(w-size.x)*.5f-10*scale,stage_top+16*scale},b{(w+size.x)*.5f+10*scale,a.y+size.y+20*scale};dl->AddRectFilled(a,b,IM_COL32(26,36,28,247),4*scale);dl->AddRect(a,b,IM_COL32(255,177,71,220),4*scale);dl->AddText({a.x+10*scale,a.y+10*scale},IM_COL32_WHITE,s.toast_msg.c_str());}
    ImGui::PopStyleColor(19);ImGui::PopStyleVar(9);io.FontGlobalScale=prev_scale;ImGui::PopFont();
    if(mode_at_layout==s.mode&&tab_at_layout==s.tab&&page_at_layout==native_garage::page()){
        s.controls=widgets;
        if(!ps_keeps_focus()&&std::none_of(s.controls.begin(),s.controls.end(),[&](const auto& item){return item.enabled&&item.id==s.focus;})){
            if(auto id=paint_shop_input::region_focus(s.controls,paint_shop_input::Region::Panel);!id.empty())s.focus=id;
            else for(const auto& item:s.controls){if(item.enabled){s.focus=item.id;break;}}}
    }else s.controls.clear();
    const auto audit=[&](const char *id,std::string value){widgets.push_back({id,std::move(value),"status",0,0,0,0,false,false});};
    const auto audit_mode=[](PaintMode mode) -> const char* {
        switch(mode) {
        case PaintMode::Browse:return "browse";case PaintMode::Color:return "color";case PaintMode::Hex:return "hex";
        case PaintMode::Placement:return "placement";case PaintMode::LayerEdit:return "layer_edit";case PaintMode::Text:return "text";
        case PaintMode::DraftFound:return "draft";case PaintMode::Exit:return "exit";case PaintMode::Replace:return "replace";case PaintMode::Import:return "import";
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
struct Tex { int w, h; std::shared_ptr<const std::vector<uint32_t>> px; uint32_t gen; };
std::mutex g_tex_mtx;
std::vector<Tex> g_tex;  // index = id - 1
std::atomic<uint32_t> g_font_gen{0};

uint32_t add_texture(int w, int h, const uint32_t *rgba) {
    auto buf = std::make_shared<std::vector<uint32_t>>(rgba, rgba + (size_t)w * h);
    std::lock_guard<std::mutex> lk(g_tex_mtx);
    Tex t{w, h, std::move(buf), 1};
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
        overlay_set_texture(pic.tex, w, h, std::move(pixels));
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
    if(!id)id=add_texture(w,h,pixels.data());else overlay_set_texture(id, w, h, std::move(pixels));
    pic.tex=id;pic.aspect=static_cast<float>(w)/h;updated=now;return pic;
}

ui_preview::Pic ps_gallery_body(const std::string &path,const std::string &,const paint_studio::PaintMaterial &) {
    return ps_thumbnail(path);
}

// The car being painted, full window, through the studio's own camera so the brush lands where it points.
void ps_draw_model(int w, int h, ImDrawList *dl) {
    using Coats = std::array<menu_model::Coat, menu_model::WearCount>;
    static std::future<Coats> dressing;
    static Coats coats;
    static std::shared_ptr<const menu_model::Mesh> mesh;
    static uint64_t worn = 0, asked = 0, seen = 0, changed_at = 0, next = 0;
    static bool worn_sharp = false, asked_sharp = false;
    auto &studio = Studio::instance();
    const menu_car::Want want{studio.car_stem(), studio.vehicle_id(), 0};
    const auto car = menu_car::get(want);
    const uint64_t now = platform_time_us(), look = studio.look_revision() * 2 + studio.applied_comparison();
    if (look != seen) seen = look, changed_at = now;
    if (dressing.valid() && dressing.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        coats = dressing.get();
        worn = asked;
        worn_sharp = asked_sharp;
    }
    dl->AddRectFilled({0, 0}, {float(w), float(h)}, IM_COL32(13, 15, 18, 255));
    if (!car || !car->mesh || !(car->want == want)) return;
    if (mesh != car->mesh) mesh = car->mesh, coats = car->coats, worn = 0;
    // a quick half-size copy while the brush moves, the full picture as soon as it rests
    const bool sharp = now - changed_at > 250000;
    if (!dressing.valid() && now >= next && (worn != look || (sharp && !worn_sharp))) {
        next = now + 65000;
        asked = look;
        asked_sharp = sharp;
        dressing = std::async(std::launch::async, [base = car->coats, design = studio.look(sharp ? 4096 : 1024)]() mutable {
            menu_car::wear(base, std::move(design));
            return base;
        });
    }
    const auto cam = studio.get_camera_basis();
    auto v = std::make_shared<menu_model::View>();
    v->mesh = mesh;
    v->coats = coats;
    std::copy(cam.eye, cam.eye + 3, v->eye);
    std::copy(cam.right, cam.right + 3, v->right);
    std::copy(cam.up, cam.up + 3, v->up);
    std::copy(cam.forward, cam.forward + 3, v->forward);
    v->tan_y = std::tan(cam.fov_deg * .00872664626f);
    v->tan_x = v->tan_y * float(w) / float(h);
    v->w = w;
    v->h = h;
    menu_model::show(std::move(v));
    dl->AddImage(static_cast<ImTextureID>(kOverlayModelTex), {0, 0}, {float(w), float(h)});
}

void ps_draw_uv_preview(int w,int h,float top,float bottom,ImDrawList *dl) {
    static uint32_t tex=0;
    static uint64_t next_update=0;
    auto &studio=Studio::instance();auto &s=g_ps_ui;
    const float split=ps_flat_only()?float(w):w*.4f;
    const float uv_w=split-24.f,uv_h=bottom-top-36.f;
    const float aspect=static_cast<float>(studio.width())/std::max(1u,studio.height());
    const float fit_w=std::min(uv_w,uv_h*aspect),fit_h=fit_w/aspect;
    s.uv_min={12.f+(uv_w-fit_w)*.5f,top+26.f+(uv_h-fit_h)*.5f};s.uv_max={s.uv_min.x+fit_w,s.uv_min.y+fit_h};
    const int tw=std::min(768u,studio.width()),th=std::max(1,static_cast<int>(tw/aspect));
    const auto now=platform_time_us();
    auto upload=[&](uint32_t &id,int width,int height,std::vector<uint32_t> pixels){if(!id)id=add_texture(width,height,pixels.data());else overlay_set_texture(id, width, height, std::move(pixels));};
    if(now>=next_update) {
        const auto &rgba=studio.canvas_rgba();
        if(rgba.size()==static_cast<size_t>(studio.width())*studio.height()*4){std::vector<uint32_t> pixels(static_cast<size_t>(tw)*th);for(int y=0;y<th;++y)for(int x=0;x<tw;++x){const auto idx=(static_cast<size_t>(y)*studio.height()/th*studio.width()+static_cast<size_t>(x)*studio.width()/tw)*4;pixels[static_cast<size_t>(y)*tw+x]=IM_COL32(rgba[idx],rgba[idx+1],rgba[idx+2],rgba[idx+3]);}upload(tex,tw,th,std::move(pixels));}
        next_update=now+65000;
    }
    dl->AddRectFilled({0,top},{split,bottom},IM_COL32(33,37,43,255));
    if(tex)dl->AddImage(static_cast<ImTextureID>(tex),s.uv_min,s.uv_max);
    dl->AddLine({split,top},{split,bottom},IM_COL32(114,121,130,255),2.f);
    if(s.uv_guides){dl->PushClipRect(s.uv_min,s.uv_max,true);const auto &triangles=studio.mesh_triangles();const size_t stride=std::max<size_t>(1,(triangles.size()+1999)/2000);for(size_t index=0;index<triangles.size();index+=stride){const auto &triangle=triangles[index];for(int i=0;i<3;++i){const int j=(i+1)%3;dl->AddLine({s.uv_min.x+triangle.uv[i][0]*fit_w,s.uv_min.y+triangle.uv[i][1]*fit_h},{s.uv_min.x+triangle.uv[j][0]*fit_w,s.uv_min.y+triangle.uv[j][1]*fit_h},IM_COL32(244,245,245,100),.8f);}}dl->PopClipRect();}
    dl->AddText({16.f,top+8.f},IM_COL32_WHITE,"Flat paint");if(split<w)dl->AddText({split+16.f,top+8.f},IM_COL32_WHITE,"Your car");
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
    ui_preview::set_added_track_pictures([](const std::string &name) {
        const auto *t = mod_tracks::find(name);
        return t ? host_path_utf8(t->picture) : std::string();
    });
    loaded = true;
}

void open_menu(bool open) {
    if (g_open == open) return;
    g_open = open;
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
#if defined(EOD_SDL3) && !defined(_WIN32)   // without it a copy button reaches only Dear ImGui's own clipboard here
    ImGui::GetPlatformIO().Platform_SetClipboardTextFn = [](ImGuiContext *, const char *text) { platform_copy_text(text); };
#endif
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
        auto buf = std::make_shared<std::vector<uint32_t>>(reinterpret_cast<uint32_t *>(pixels), reinterpret_cast<uint32_t *>(pixels) + fw * fh);
        std::lock_guard<std::mutex> lk(g_tex_mtx);
        Tex t{fw, fh, std::move(buf), 1};
        if (g_tex.empty()) g_tex.push_back(std::move(t));
        else g_tex[0] = std::move(t);
    }
    io.Fonts->SetTexID((ImTextureID)1);
    g_font_gen++;
    g_menu = std::make_unique<frontend::Menu>(g_config);
    g_menu->set_music(std::make_shared<MusicAdapter>());
    g_menu->set_workshop(workshop_ui::create(EOD_VERSION, [](const std::string &mod_id) {
        for (const auto &t : mod_tracks::list()) if (t.mod_id == mod_id) return t.name;
        return std::string();
    }));
    g_menu->set_hub(play_ui::create(EOD_VERSION));
    g_menu->set_dares_page(dares_page::create());
    g_menu->set_screens(menu_screens::create());
    g_menu->set_race_pages(race_screens::create());
    g_menu->set_online(online_screens::create());
    g_menu->set_setup_page(setup_screen::create());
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
    hi.version = EOD_VERSION;
    for (int p = 0; p < 4; p++) {
        bool xbox = false;
        hi.device[p] = overlay_platform_device(p, &xbox);
        hi.xbox[p] = xbox;
    }
    hi.mods_root = overlay_platform_mods_root();
    hi.file_picker = overlay_platform_can_pick_file();
    hi.log_path = log_file_path();
    hi.crash_dir = crash_handler_dir();
    for (const DisplayMode &dm : platform_list_resolutions()) {
        hi.resolutions.emplace_back(dm.width, dm.height);
    }
    hi.visual_inspector_active = visual_inspector::is_active();
    hi.play_stats = play_stats::available;
    g_menu->set_host(hi);
}

void record_overlay_ui_hits_at(float px, float py) {
    const auto *page = g_open && g_menu ? g_menu->hub() : nullptr;
    if (!page) return;
    uint32_t index = 0;
    for (const auto &s : page->spots()) {
        if (px >= s.x && px < s.x + s.w && py >= s.y && py < s.y + s.h) {
            visual_inspector::InspectHit hit{};
            hit.source = "hud_ui";
            hit.kind = "KIND_UI_WIDGET";
            hit.draw_submission_index = index;
            hit.tex_name_or_id = "imgui_overlay";
            hit.blend_mode = "ALPHA_BLEND";
            hit.cull_mode = "NONE";
            hit.ui_widget_id = s.role + "#" + s.id;
            hit.ui_rect = {s.x, s.y, s.x + s.w, s.y + s.h};
            hit.has_ui_rect = true;
            visual_inspector::record_ui_hit(std::move(hit));
        }
        ++index;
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

bool gameplay_runs() { return g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0); }
// A local (not online) match is running: the split-screen controller watch applies.
bool local_gameplay() { return !netplay::session().active() && gameplay_runs(); }

// The end of an online race: the words over it and its one button, while the menu is closed.
struct OnlineEnding {
    game_frontend::Ending now;
    uint64_t read_at = 0;
    bool pressed = false, voted = false;
    int named = -1;
    std::string watching;
    bool asks() const { return now.can_watch || (now.stage == game_frontend::Ending::Stage::Results && now.skip_needed > 0 && !voted); }
};
OnlineEnding g_ending;
// Whoever has no car left to drive looks around. One press each: X and Y as every page draws them, Q and LB the car before.
enum class Look { Next, Before, Camera, Fly };
bool look_around(Look what) {
    if (g_open || !g_ending.now.can_watch) return false;
    if (what == Look::Camera) watch_camera::next();
    else if (what == Look::Fly) watch_camera::toggle_free();
    else {
        if (g_ending.now.still_racing < 1 && !watch_camera::free()) return false;
        watch_camera::follow();
        game_frontend::Command c{};
        c.kind = game_frontend::Command::Kind::WatchNext;
        c.value = what == Look::Before ? -1.f : 1.f;
        netplay::session().submit(std::move(c));
        g_ending.read_at = 0;
    }
    play(frontend::Sound::Move);
    return true;
}
// Arena events end when the cars have done something, so one that stands still holds everybody up. True after ten seconds
// with nothing pressed and a car that at most creeps (in gear it rolls by itself, about 3 m/s).
struct Idle {
    static constexpr uint64_t kAfter = 10000000;
    uint64_t since = 0;
    bool on = false;
    void read(uint64_t now, uint64_t touched) {
        const auto number = [](uint32_t at) { return std::bit_cast<float>(ee_r32(at)); };
        const uint32_t type = g_ram ? ee_r32(0x003CF19C) : 0;
        const int slot = netplay::session().own_slot();
        const uint32_t car = g_ram && slot >= 0 && uint32_t(slot) < battle_layout::kMaxCars ? ee_r32(battle_layout::kParticipantTable + uint32_t(slot) * 4) : 0;
        on = false;
        if (g_ending.now.stage != game_frontend::Ending::Stage::None || !gameplay_runs() || !ee_r32(0x003CDA8C) || !car || (car & 3) || car >= EE_RAM_SIZE - 0x2000 ||
            netplay_referee::regions(type).empty() || events::over()) { since = 0; return; }
        if (!since || touched > since || std::hypot(number(car + 0x104), number(car + 0x10C)) > 8) since = now;
        if (now - since > kAfter && overlay_platform_keys_held()) since = now;  // held down against a wall
        on = now - since > kAfter;
    }
};
Idle g_idle;
// What was said lately in an online race, and the message being typed (T, or the Chat line of the pause page).
struct RaceChat {
    struct Line { uint32_t serial; race_screens::Said said; uint64_t at; };
    std::vector<Line> lines;
    std::string typed;
    std::atomic<bool> on{false};
    bool key_held = false, primed = false;   // key_held: the T that opened it is not a letter
    game_frontend::Evening evening;
    void close() { on = false; g_release_wait = g_release_keys_only = true; }   // a pad may be driving
    void read(const game_frontend::Snapshot &s, unsigned mine, uint64_t now) {
        evening = s.evening;
        for (const auto &c : s.chat) if (lines.empty() ? true : int32_t(c.serial - lines.back().serial) > 0)
            lines.push_back({c.serial, {c.slot == 254 ? "" : c.name, c.text, c.slot == mine, 1}, primed ? now : 0});   // older than the race: known already
        primed = true;
        if (lines.size() > 24) lines.erase(lines.begin(), lines.end() - 24);
    }
    std::vector<race_screens::Said> shown(uint64_t now) const {
        std::vector<race_screens::Said> out;
        constexpr uint64_t kStay = 9000000, kLeave = 600000;
        for (const auto &l : lines) {
            race_screens::Said s = l.said;
            if (!on) { if (!l.at || now - l.at > kStay) continue; s.strong = std::min(1.0f, float(kStay - (now - l.at)) / float(kLeave)); }
            out.push_back(std::move(s));
        }
        const size_t most = on ? 8 : 5;
        if (out.size() > most) out.erase(out.begin(), out.end() - long(most));
        return out;
    }
};
RaceChat g_race_chat;

std::atomic<uint64_t> g_touched_at{0};  // the last time a key or a controller was used
// Three texts the race itself shows name a button. They name the one this player has: a key, or a place on the controller
// touched last.
std::atomic<int> g_driving_pad{-1};  // the port, or -1: the keyboard
void name_race_buttons() {
    if (!g_ram) return;
    std::string reset, pause = "Esc";
    const int port = g_driving_pad;
    if (port < 0) reset = g_config.keys[KEY_SELECT].substr(0, g_config.keys[KEY_SELECT].find(','));
    if (reset.empty()) {
        bool xbox = false;
        overlay_platform_device(std::max(0, port), &xbox);
        if (g_config.button_pictures != "auto") xbox = g_config.button_pictures == "xbox";
        for (const auto &p : screen_kit::kPlaces) {
            if (p.bit == g_config.drive_pad[pad_mapping::DRIVE_RECOVER]) reset = xbox ? p.xbox : p.ps;
            if (p.bit == PAD_START && port >= 0) pause = xbox ? p.xbox : p.ps;
        }
    }
    const auto write = [](uint32_t at, const char *was, size_t room, std::string text) {
        text.resize(std::min(text.size(), room - 1));
        static std::map<uint32_t, std::string> ours;
        const auto there = [at](const std::string &t) {
            for (size_t i = 0; i <= t.size(); ++i) if (uint8_t(ee_r32(uint32_t(at + i) & ~3u) >> (8 * ((at + i) & 3))) != uint8_t(t.c_str()[i])) return false;
            return true;
        };
        std::string &mine = ours[at];
        if (there(text) || (!there(was) && (mine.empty() || !there(mine)))) return;  // right already, or not loaded yet
        for (size_t i = 0; i < room; ++i) ee_w8(uint32_t(at + i), i < text.size() ? uint8_t(text[i]) : 0);
        mine = text;
    };
    write(0x003EF9A8, "Press the SELECT button", 48, "Reset: " + reset);  // under "Get back in the race!"
    write(0x003F7560, "Press the SELECT button to respawn", 40, mutator_hooks::last_car_wins ? std::string("You are out. Last car running wins.") : "Press " + reset + " to respawn");
    write(0x003F81F0, "Press the START button and jump to your home for repairs", 64, "Press " + pause + " and jump to your home for repairs");
}

// Controller + keyboard + mouse -> one frame of menu input.
std::atomic<bool> g_pause_asked{false};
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
        if (f.pressed || f.dx || f.dy) g_driving_pad = p;
        if (s.connected && (s.buttons || f.dx || f.dy)) g_touched_at = platform_time_us();
        if (p == 0) {  // the controller that was driving goes away: the race waits (split-screen has its own page)
            static uint64_t drove = 0;
            const auto pushed = [](uint8_t v) { return v < 88 || v > 168; };
            if (s.connected && (s.buttons || pushed(s.lx) || pushed(s.rx) || pushed(s.ry))) drove = now;
            else if (!s.connected && drove) {
                if (now - drove < 30000 && !netplay::session().event_active()) g_pause_asked = true;
                drove = 0;
            }
        }
        if (f.toggle) { toggled = true; continue; }
        const bool in_gameplay = netplay::session().event_active() ||
            (g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0));
        if (!g_open && !paint_studio::Studio::instance().is_open() && in_gameplay && !original_menus_for_test() && (f.pressed & PAD_START) && !(f.held & PAD_SELECT)) {
            if (g_menu) g_menu->set_quick_rail(true);
            toggled = true;
            continue;
        }
        if (!g_open && (f.pressed & g_config.menu_pad[MENU_ACCEPT])) g_ending.pressed = true;
        if (!g_open && g_ending.now.stage != game_frontend::Ending::Stage::None && (f.pressed || f.dx || f.dy)) {
            bool xbox = false;
            overlay_platform_device(p, &xbox);
            if (g_config.button_pictures != "auto") xbox = g_config.button_pictures == "xbox";
            g_glyphs = xbox ? frontend::Glyphs::Xbox : frontend::Glyphs::PlayStation;
        }
        if (!g_open && g_ending.now.can_watch) {
            if (f.pressed & PAD_SQUARE) look_around(Look::Camera);
            if (f.pressed & PAD_TRIANGLE) look_around(Look::Fly);
            if (!watch_camera::free() && (f.pressed & PAD_L1)) look_around(Look::Before);   // flying, they go up and down
            if (!watch_camera::free() && (f.pressed & PAD_R1)) look_around(Look::Next);
        }
        // The results view takes the controller even with the menu closed (Continue / Restart / scroll).
        if (!g_open && !unified_results::active()) continue;
        const uint16_t pr = f.pressed;
        if (pr || f.dx || f.dy) {
            bool xbox = false;
            overlay_platform_device(p, &xbox);
            if (g_config.button_pictures != "auto") xbox = g_config.button_pictures == "xbox";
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
        const auto axis = [](int raw) { const float v = float(raw - 128), dead = 14; return std::fabs(v) <= dead ? 0.0f : std::clamp((v - std::copysign(dead, v)) / (127 - dead), -1.0f, 1.0f); };
        if (s.connected && in.turn == 0 && in.tilt == 0) { in.turn = axis(s.rx); in.tilt = axis(s.ry); }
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
    in.mouse_down = g_mouse_down;
    if (g_mouse_moved || g_click || g_wheel != 0 || g_mouse_down) {
        in.mouse_moved = g_mouse_moved;
        in.click = g_click;
        in.mx = g_mx;
        in.my = g_my;
        in.wheel = g_wheel;
        if (g_wheel != 0 && g_menu) in.dy = g_wheel > 0 ? -1 : 1;
        g_mouse_moved = g_click = false;
        g_wheel = 0;
    }
    return in;
}

}  // namespace
bool overlay_platform_open_folder(const std::string &dir) {
    std::error_code ec;
    return std::filesystem::is_directory(host_path(dir), ec) && paint_shop_desktop::open_path(dir).empty();
}
namespace {
bool g_mouse_held = false;
void apply(const frontend::Effects &fx) {
    play(fx.sound);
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
    // A choice is on disk at once; a bar being dragged is written when it is let go.
    if (fx.save || (g_menu->dirty() && !g_mouse_held)) {
        config_save(g_config_path);
        g_menu->clear_dirty();
    }
    if (fx.close) open_menu(false);
    if (fx.open_paint_shop && !paint_studio::Studio::instance().is_open()) {
        std::string error;
        if (!native_garage::open_from_menu(fx.garage_request, error)) {
            if(g_menu)g_menu->set_status(error.empty() ? "Unable to open Garage" : error);
        }else if(fx.garage_request.origin==native_garage::Origin::Career || !paint_studio::Studio::instance().is_open()){
            // The shop owns input until exit. Resume driving directly afterwards.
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
        if (!g_available) return;
        const char *headless = std::getenv("EOD_HEADLESS");
        // Developer UI acceptance runs must exercise the same native hub as the
        // player while SDL stays windowless and audio devices stay disabled.
        const char *headless_ui = std::getenv("EOD_HEADLESS_UI");
        if (headless && headless[0] == '1' && !(headless_ui && headless_ui[0] == '1')) return;
        const char *pad_script = std::getenv("EOD_PAD_SCRIPT");
        if (pad_script && pad_script[0] && !pad_script_drives_hub()) return;
        const char *net_auto = std::getenv("EOD_NETPLAY_AUTO");
        if (net_auto && net_auto[0]) return;
        ensure_context();
        // A dare that was played or left: back to it, with how it went.
        const int dare = dares::take_played();
        const auto show_dare = [dare] { g_menu->open_dares(dares::outcome().ready ? frontend::DaresView::Result : frontend::DaresView::Dares, dare); };
        // A hub the player already has open (quit / mode jump unwinding behind it) keeps its screen.
        const std::string failed = session_take_launch_error();
        if (g_open) {
            if (g_menu && !failed.empty()) g_menu->launch_failed(failed);
            else if (dare && g_menu && (g_menu->home_hub_open() || dares::outcome().online)) show_dare();
            return;
        }
        if (g_menu) {
            g_menu->set_quick_rail(false);
            if (failed.empty()) g_menu->set_tab(frontend::Tab::Play);
        }
        open_menu(true);
        if (g_menu && !failed.empty()) g_menu->launch_failed(failed);
        else if (g_menu && dare) show_dare();
    });
}
bool overlay_menu_open() { return g_open || paint_studio::Studio::instance().is_open(); }
bool overlay_writing() { return g_race_chat.on; }
bool overlay_captures_input() { return g_open || g_release_wait || unified_results::active() || eod::editor::captures_input() || paint_studio::Studio::instance().is_open() || visual_inspector::is_active(); }
// Never hold the game when an online session is active (Hosting, Connecting, Lobby, or Racing): holding the EE
// thread freezes the local simulation, which desyncs multiplayer. Which tab is on screen never matters, so
// switching tabs never resumes a held game or its music; the network pump keeps running while the game is
// held (hold_for_menu draws the menu through overlay_frame, which polls the session).
void overlay_ask_pause() { g_pause_asked = true; }
bool overlay_paused() {
    if (netplay::session().active()) return false;
    if (eod::editor::captures_input()) return true;
    // a split-screen player lost their controller: hold the local match until they are back (or dismissed)
    if (g_open && g_menu && g_menu->lost_seat() >= 0) return true;
    // A quit / restart / mode jump unwinds the match behind the open hub: the game must keep running
    // until it reaches the main menu, or the race stays frozen under the menu (src/session_start.cpp).
    if (session_unwind_active()) return false;
    // Keep presenting gameplay while Career simulation is paused.
    if (native_garage::live_owner()) return false;
    if (native_garage::is_active() && !native_garage::uses_compatibility_scene()) return true;
    if (unified_results::eve_pick_closing()) return false;  // the game runs on to its next choice
    if (unified_results::replay().on || extras::working()) return false;
    if (unified_results::active()) return true;  // the results view holds the game (main menu behind it)
    return g_open && g_config.pause_in_menu && !(g_menu && g_menu->error_active());
}
void overlay_toggle() { open_menu(!g_open); }
bool overlay_in_screenshots() {
    const char *e = getenv("EOD_SCREENSHOT_OVERLAY");
    return !(e && e[0] == '0');
}

void overlay_focus_lost() {
    g_shift = false;
    g_ctrl = false;
    g_alt = false;
    if (g_context) {
        ImGuiIO &io = ImGui::GetIO();
        io.AddKeyEvent(ImGuiMod_Ctrl, false);
        io.AddKeyEvent(ImGuiMod_Shift, false);
        io.AddKeyEvent(ImGuiMod_Alt, false);
        io.AddFocusEvent(false);
    }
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
    const bool rebinding = g_open && g_menu && g_menu->rebinding() >= 0;
    if (down && vk == 0x77 && !rebinding) {  // F8 toggles native C++20 World Editor
        eod::editor::toggle();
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
        (g_ram && (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0));
    if (vk == 0x54 && !down) g_race_chat.key_held = false;
    if (g_race_chat.on) {
        if (!down) return false;
        if (vk == 0x1B) { g_race_chat.typed.clear(); g_race_chat.close(); }
        else if (vk == 0x08) { if (!g_race_chat.typed.empty()) g_race_chat.typed.pop_back(); }
        else if (vk == 0x0D) {
            if (!g_race_chat.typed.empty()) { game_frontend::Command c{}; c.kind = game_frontend::Command::Kind::Chat; c.text = std::exchange(g_race_chat.typed, {}); netplay::session().submit(std::move(c)); }
            g_race_chat.close();
        }
        return true;
    }
    if (!g_open && down && vk == 0x54 && netplay::session().event_active() && !unified_results::active() && !g_ctrl && !g_alt &&
        !config_driving_uses_key(g_config, 'T')) {   // unless T is bound to a driving action
        g_race_chat.key_held = true;
        g_race_chat.on = true;
        play(frontend::Sound::Move);
        return true;
    }
    if (!g_open && down && vk == 0x1B && in_gameplay) {
        if (!g_context) ensure_context();
        if (g_menu) g_menu->set_quick_rail(true);
        open_menu(true);
        play(frontend::Sound::Select);
        return true;
    }
    if (!g_open && down && g_ending.now.stage != game_frontend::Ending::Stage::None) g_glyphs = frontend::Glyphs::Keyboard;
    if (!g_open && watch_camera::key(vk, down)) return true;
    if (!g_open && down && g_ending.now.can_watch) {
        if (vk == 0x20 && look_around(Look::Camera)) return true;
        if (vk == 'R' && look_around(Look::Fly)) return true;
        if ((vk == 'Q' || vk == 0x25) && look_around(Look::Before)) return true;
        if ((vk == 'E' || vk == 0x27) && look_around(Look::Next)) return true;
    }
    if (!g_open && down && vk == 0x0D && g_ending.asks()) { g_ending.pressed = true; return true; }
    // The results view (menu closed) owns the keyboard: Enter/Esc continue to the hub, R restarts, arrows scroll;
    // F1 continues to the hub too, so the hub is never hidden behind the results.
    if (!g_open && unified_results::active()) {
        g_keys.push_back({vk == 0x70 ? 0x0D : vk, down});
        return true;
    }
    if (down && vk == 0x70 && !rebinding) {
        if (!g_context) ensure_context();
        if (g_menu && (g_menu->error_active())) return true;
        if (g_open) { if (g_menu && !g_menu->editing_text()) g_keys.push_back({0x1B, true}); return true; }  // one step back
        if (!unified_results::active()) {
            if (g_menu) g_menu->set_quick_rail(in_gameplay);
            open_menu(true);
            play(frontend::Sound::Select);
            return true;
        }
    }
    if (down) { g_driving_pad = -1; g_touched_at = platform_time_us(); }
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
    if (g_race_chat.on) {
        if ((c == 't' || c == 'T') && g_race_chat.key_held) return;
        if (c >= ' ' && c <= '~' && g_race_chat.typed.size() < 120) g_race_chat.typed += char(c);
        return;
    }
    if (g_open) g_chars.push_back(c);
}
void overlay_paste(const char *utf8) {
    if (!utf8) return;
    if (g_context && Studio::instance().is_open()) { if(ps_mouse_allowed())ImGui::GetIO().AddInputCharactersUTF8(utf8); return; }
    if (g_race_chat.on) { for (const char *c = utf8; *c && g_race_chat.typed.size() < 120; ++c) if (*c >= ' ' && *c <= '~') g_race_chat.typed += *c; return; }
    if (g_open) g_paste.append(utf8, strnlen(utf8, 256));
}
std::string overlay_copy_text() {
    if (Studio::instance().is_open()) return g_ps_ui.mode==PaintMode::External?g_ps_ui.external_path:g_ps_ui.last_shared_code;
    return g_open && g_menu ? g_menu->copy_text() : std::string();
}
bool overlay_mouse_looks() { return watch_camera::free() && !g_open && !g_race_chat.on; }
void overlay_mouse_look(float dx, float dy) { watch_camera::look(dx, dy); }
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
extern "C" void live_link_pump();  // src/live_link.cpp: the test tools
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
        live_link_pump();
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

// Everyone's result on one screen, whatever the size of the field: more cars, more columns.
static std::string clock_text(float seconds) {
    const int s = std::max(0, int(std::ceil(seconds)));
    char t[16];
    std::snprintf(t, sizeof t, "%d:%02d", s / 60, s % 60);
    return t;
}
static void read_ending() {
    using Stage = game_frontend::Ending::Stage;
    if (!netplay::session().event_active()) { g_ending = {}; g_idle = {}; g_race_chat.lines.clear(); g_race_chat.primed = false; if (g_race_chat.on) g_race_chat.close(); return; }
    if (g_open && g_race_chat.on) g_race_chat.on = false;
    const uint64_t now = platform_time_us();
    if (now - g_ending.read_at > 100000) {
        g_ending.read_at = now;
        const auto snapshot = netplay::session().snapshot();
        g_ending.now = snapshot.ending;
        unsigned mine = 255;
        for (const auto &p : snapshot.players) if (p.name.find(" (YOU)") != std::string::npos) mine = p.slot;
        g_race_chat.read(snapshot, mine, now);
        g_ending.watching = g_ending.now.watching_name;
        if (g_ending.now.stage != Stage::Results) g_ending.voted = false;
        g_idle.read(now, g_touched_at);
    }
    if (!std::exchange(g_ending.pressed, false) || g_open || !g_ending.asks()) return;
    if (g_ending.now.can_watch) { look_around(Look::Next); return; }
    game_frontend::Command c{};
    c.kind = game_frontend::Command::Kind::SkipResults;
    g_ending.voted = true;
    netplay::session().submit(std::move(c));
    g_ending.read_at = 0;
    play(frontend::Sound::Select);
}
// True when it said what the session's own line would say.
static bool draw_ending(ImDrawList *dl, float w, float h) {
    using Stage = game_frontend::Ending::Stage;
    using State = netplay::EventFinishState;
    const auto &e = g_ending.now;
    race_screens::Ending out;
    out.glyphs = g_glyphs;
    out.alarm = e.seconds_left >= 0 && e.seconds_left < 10;
    if (e.stage == Stage::LeaderFinished) {
        out.head = "Time left";
        out.value = clock_text(e.seconds_left);
        if (!e.leader_name.empty()) out.note = e.leader_name + " finished first";
    } else if (e.stage == Stage::IFinished) {
        const State mine = State(e.my_state);
        out.alarm = false;
        out.head = mine == State::Totalled ? "You are wrecked" : mine == State::Eliminated ? "You are out" : "You finished";
        if (mine == State::Finished && e.my_place > 0) out.value = unified_results::ordinal(e.my_place);
        if (e.still_racing > 0) out.note = std::to_string(e.still_racing) + " still racing";
        if (e.seconds_left >= 0) out.note += (out.note.empty() ? "Results in " : ", results in ") + clock_text(e.seconds_left);
        if (e.spectator) { out.head = "Watching"; out.value = g_ending.watching; }
        else if (!g_ending.watching.empty()) out.note += (out.note.empty() ? "" : ". ") + ("Watching " + g_ending.watching);
        if (e.can_watch) {
            const std::string camera = watch_camera::name();
            if (watch_camera::free()) out.note = g_glyphs == frontend::Glyphs::Keyboard ? "Free camera: W A S D, Q, E, mouse. Shift is faster" : g_glyphs == frontend::Glyphs::Xbox ? "Free camera: sticks, LB, RB. RT is faster" : "Free camera: sticks, L1, R1. R2 is faster";
            else if (!camera.empty()) out.note += (out.note.empty() ? "" : ". ") + ("Camera: " + camera);
            out.button = watch_camera::free() ? "Follow a car" : g_ending.watching.empty() ? "Watch another car" : "Next car";
            out.camera = watch_camera::free() ? "" : "Camera";
            out.fly = watch_camera::free() ? "Back" : "Free camera";
        }
    } else if (g_idle.on) {
        out.head = "You are idle";
        out.note = "The others are waiting for you";
        out.alarm = true;
    } else return false;
    if (g_race_chat.on) out.button.clear();   // Enter sends, and the line being written lies over the strip
    race_screens::draw_ending(dl, w, h, out);
    return true;
}
static void draw_event_results(ImDrawList *dl, float w, float h, const std::vector<netplay::EventResultRow> &rows) {
    using netplay::EventFinishState;
    const int cars = static_cast<int>(rows.size()), columns = cars <= 14 ? 1 : cars <= 36 ? 2 : cars <= 75 ? 3 : 4;
    const int lines = (cars + columns - 1) / columns;
    const float scale = std::min(w / 1280.f, h / 720.f);
    const float line = std::min(34.f, 560.f / std::max(lines, 1)) * scale, text = std::min(line * .82f, 24.f * scale);
    const float column = (columns == 1 ? 560.f : columns == 2 ? 500.f : columns == 3 ? 400.f : 306.f) * scale, pad = 20.f * scale;
    const float width = column * columns + pad * 2, top = 64.f * scale, height = top + line * lines + 44.f * scale;
    const float x = (w - width) * .5f, y = (h - height) * .5f;
    const auto words = [&](float at, float row, float size, ImU32 color, const std::string &t, float room) {
        const ImVec4 clip(at, row, at + room, row + size * 1.5f);
        dl->AddText(g_font_main, size, ImVec2(at, row), color, t.c_str(), nullptr, 0.f, &clip);
    };
    dl->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + height), IM_COL32(14, 17, 24, 240), 8.f * scale);
    // In an Eve: which event this was, and the points each car got for it.
    const auto &eve = g_race_chat.evening;
    const bool points = eve.running && eve.next > 0 && !eve.table.empty();
    const std::string heading = points ? "Event " + std::to_string(eve.next) + " of " + std::to_string(eve.plan.size()) : "Results";
    words(x + pad, y + 14.f * scale, 34.f * scale, IM_COL32(255, 170, 60, 255), heading, width);
    const int mine = netplay::session().own_slot();
    for (int i = 0; i < cars; ++i) {
        const auto &row = rows[i];
        std::string status;
        switch (row.state) {
        case EventFinishState::Finished: {
            char t[24]; std::snprintf(t, sizeof t, "%u:%02u.%02u", row.time_ms / 60000, row.time_ms / 1000 % 60, row.time_ms / 10 % 100);
            status = row.time_ms ? t : "Finished"; break;
        }
        case EventFinishState::Totalled: status = "Wrecked"; break;
        case EventFinishState::Completed: status = row.score == 1 ? "Won" : ""; break;
        case EventFinishState::Eliminated: status = "Out"; break;
        case EventFinishState::BattleScore: status = std::to_string(row.score) + (row.score == 1 ? " point" : " points"); break;
        case EventFinishState::Withdrawn: status = "Left the race"; break;
        case EventFinishState::Disconnected: status = "Lost connection"; break;
        case EventFinishState::TimedOut: status = row.laps ? std::to_string(row.laps) + (row.laps == 1 ? " lap" : " laps") : "Still running"; break;
        case EventFinishState::Survivor: status = "Last one running"; break;
        case EventFinishState::Active: break;
        }
        if (points && columns < 4) for (const auto &r : eve.table) if (r.name == row.name && r.person == netplay::session().player_seat(row.slot)) { if (r.last) status += (status.empty() ? "+" : ",  +") + std::to_string(r.last); break; }
        const float at = x + pad + column * (i / lines), row_y = y + top + line * (i % lines), place = text * 1.9f;
        const bool me = row.slot == mine;
        if (me) dl->AddRectFilled(ImVec2(at - 6.f * scale, row_y - line * .06f), ImVec2(at + column - 10.f * scale, row_y + line * .94f), IM_COL32(200, 112, 20, 235), 4.f * scale);
        const ImU32 color = me ? IM_COL32(255, 255, 255, 255) : row.rank == 1 ? IM_COL32(255, 200, 90, 255) : IM_COL32(230, 232, 238, 255);
        const float side = g_font_main->CalcTextSizeA(text, FLT_MAX, 0.f, status.c_str()).x, right = at + column - 18.f * scale;
        words(at, row_y, text, color, row.rank ? std::to_string(row.state != EventFinishState::BattleScore && row.score > 0 ? row.score : row.rank) : "-", place);
        words(at + place, row_y, text, color, row.name, right - side - at - place - 8.f * scale);
        words(right - side, row_y, text, color, status, side + 2.f);
    }
    const int left = static_cast<int>(std::ceil(netplay::session().results_seconds_left()));
    // Beside the heading: chat lies over the lower left corner.
    const std::string back = left > 0 ? "Back to the lobby in " + std::to_string(left) : "Back to the lobby...";
    const float back_w = g_font_main->CalcTextSizeA(20.f * scale, FLT_MAX, 0.f, back.c_str()).x;
    words(x + width - pad - back_w, y + 24.f * scale, 20.f * scale, IM_COL32(255, 170, 60, 255), back, back_w + 2.f);
    const auto &e = g_ending.now;
    if (e.skip_needed > 0 && left > 0) {
        const std::string count = e.skip_needed > 1 ? " (" + std::to_string(e.skip_votes) + " of " + std::to_string(e.skip_needed) + ")" : "";
        if (g_ending.voted) words(x + width * .5f, y + height - 34.f * scale, 20.f * scale, IM_COL32(230, 232, 238, 255), "Waiting for the others" + count, width * .5f - pad);
        else race_screens::draw_ending(dl, w, h, {.button = "Continue" + count, .right = x + width - pad, .bottom = y + height - 6.f * scale, .glyphs = g_glyphs});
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
    eod::updater::global_service().set_paint_shop_blocked(paint_studio::Studio::instance().is_open());
    session_unwind_watchdog_tick();
    if (!online_career::is_active()) career_saves::autosave_tick();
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
    // The original main menu never stands uncovered: whatever closed the hub there (F1, Back, a failed start), it returns.
    static int uncovered = 0;
    uncovered = g_available && !original_menus_for_test() && !g_open && !unified_results::active() && !eod::editor::is_open() && !Studio::instance().is_open() &&
                session_main_menu_idle() && !netplay::session().event_starting() ? uncovered + 1 : 0;
    if (uncovered >= 3) { uncovered = 0; session_return_to_hub(); }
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
    const auto msnap = mutator_hooks::copy_render_snapshot();
    const bool mutator_hud_visible = msnap.hud.visible &&
        (netplay::session().event_active() || (g_ram && ee_r32(0x0048522C) != 0 && ee_r32(0x003CF194) != 0));
    name_race_buttons();
    if (!g_context) {
        // Before the first use Start wakes the menu: gather_input below then sees the press (pause, or the Start+Select chord).
        bool start = false;
        for (int p = 0; p < 4; p++) {
            HostPadState s;
            overlay_platform_pad(p, &s);
            start |= s.connected && (s.buttons & PAD_START);
        }
        if (g_open) { ensure_context(); g_open = false; open_menu(true); play(frontend::Sound::Select); }
        if (!start && !g_open && !unified_results::active() && !eod::editor::is_open() && !paint_studio::Studio::instance().is_open() && eod::engine::status_line().empty() && !g_config.show_fps && !mutator_hud_visible && netplay::session().strip().empty() && tags.empty()) return;
    }
    ensure_context();
    refresh_host();
    // import thread finished?
    if (g_import_state == 2 || g_import_state == 3) {
        if (g_import.joinable()) g_import.join();
        setup_screen::finished(g_import_error);
        g_import_state = 0;
    }
    bool toggled = false;
    frontend::Input in = gather_input(toggled);
    if (original_menus_for_test()) toggled = false;  // Start belongs to the original pause menu
    if (g_pause_asked.exchange(false) && !g_open && g_menu->over_race() && !g_menu->watches_seats()) toggled = true;  // split-screen has its own page for this
    if (!paint_studio::Studio::instance().is_open()) {
        std::string act_id;
        {
            std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
            act_id.swap(g_pending_activate_id);
        }
        if (!act_id.empty() && g_open && g_menu) {
            if (const auto *page = g_menu->hub()) for (const auto &s : page->spots()) if (s.id == act_id) {
                in.mx = s.x + s.w * 0.5f; in.my = s.y + s.h * 0.5f;
                in.mouse_moved = in.click = true;
                break;
            }
        }
    }
    g_mouse_held = in.mouse_down;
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
                } else if(!picked.empty()&&request.kind==OverlayFilePickKind::Vinyls) {
                    const auto from=vinyl::sources_near(picked);
                    if(from.carbon.empty()&&from.pack.empty())ps_show_toast("No Carbon vinyls found there. Choose a file in the game's own folder.");
                    else vinyl::Packs::instance().import_from(from);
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
        // Spec 1.4.3c: Skip unified_results::eve_pick_take_open() when Online Career is active,
        // keeping the native retail Career Eve UI intact.
        if (!online_career::is_active()) {
            g_menu->set_quick_rail(false);
            open_menu(true);
            g_menu->set_tab(frontend::Tab::Play);
            g_menu->set_session_kind(game_frontend::SessionKind::Career);
        }
    }
    if (unified_results::active() && !g_open) {  // a race ended: its results are a page of the menu
        g_menu->set_quick_rail(false);
        open_menu(true);
    }
    // F1 and Start+Select open Pause over a race. Where nothing can be uncovered they only go back one step.
    const bool opens = toggled && !paint_studio::Studio::instance().is_open() && !g_menu->error_active();
    if (opens && !g_open) {
        g_menu->set_quick_rail(g_menu->over_race() || netplay::session().event_active());
        open_menu(true);
        play(frontend::Sound::Select);
    } else if (opens && g_menu->over_race() && !unified_results::active()) {
        open_menu(false);
        play(frontend::Sound::Back);
    } else if (g_open && !paint_studio::Studio::instance().is_open()) {
        if (opens) in.back = true;
        apply(g_menu->update(in));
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
        for (int p = 0; p < 4 && !g_release_keys_only; p++) {
            HostPadState s;
            overlay_platform_pad(p, &s);
            any |= s.connected && s.buttons;
        }
        any |= overlay_platform_keys_held();  // e.g. the Esc/Enter that closed the menu: not a game press
        if (!any) g_release_wait = g_release_keys_only = false;
    }
    workshop::service().set_racing(!g_open && (local_gameplay() || netplay::session().event_active()));  // no downloads in a race
    read_ending();
    std::string strip = netplay::session().strip();
    const auto *event_results = netplay::session().event_results();
    // First-launch cook / cooked-file check (src/core/engine.h), drawn over the hub and the game.
    const std::string engine_status = eod::engine::status_line();
    const eod::engine::Status engine_state = eod::engine::status();
    const std::vector<std::string> speakers = netplay::session().speakers();
    const bool paint_studio_open = paint_studio::Studio::instance().is_open();
    if (!paint_studio_open && g_ps_ui.was_open) {
        g_ps_ui.was_open = false;
        g_release_wait = true;
        if (g_menu && g_menu->hub_page()) g_menu->hub_page()->opened();
        if (g_menu && g_menu->screens()) g_menu->screens()->opened();
        if (g_menu && g_menu->race_pages()) g_menu->race_pages()->opened();
        if (g_menu && g_menu->online_page()) g_menu->online_page()->opened();
    }
    const bool inspect_active = visual_inspector::is_active();
    const std::string inspect_toast = visual_inspector::toast_message(platform_time_us());
    std::vector<race_screens::Said> said = g_open || !netplay::session().event_active() ? std::vector<race_screens::Said>{} : g_race_chat.shown(platform_time_us());
    static bool was_online_race = false;
    if (const bool now = netplay::session().event_active(); now != was_online_race) {
        was_online_race = now;
        if (now && g_menu && g_menu->network()) online_screens::race_begins(g_menu->network()->snapshot());
    }
    const bool cover = page_kit::cover_up(g_open || paint_studio_open || eod::editor::is_open() || (netplay::session().active() && !was_online_race), gameplay_runs());
    if (!cover && said.empty() && !g_race_chat.on && !g_open && !eod::editor::is_open() && !paint_studio_open && !inspect_active && inspect_toast.empty() && engine_status.empty() && !g_config.show_fps && !mutator_hud_visible && strip.empty() && !g_idle.on && g_ending.now.stage == game_frontend::Ending::Stage::None && speakers.empty() && !event_results && tags.empty()) {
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
    const frontend::Page::Frame frame{float(w), float(h), g_glyphs, g_config.menu_pad, std::clamp(g_config.text_size, 100, 200) / 100.0f, g_config.high_contrast, g_config.less_movement};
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
    eod::editor::drain_editor_mcp_commands();
    static bool s_auto_editor_checked = false;
    if (!s_auto_editor_checked) {
        s_auto_editor_checked = true;
        const char *env_ed = std::getenv("EOD_START_WORLD_EDITOR");
        if (env_ed && env_ed[0] == '1') {
            eod::editor::open_home();
        }
    }
    if (paint_studio_open) {
        draw_paint_studio_ui(w, h, io.DeltaTime, dl);
    } else if (eod::editor::is_open()) {
        publish_ui_tree("world_editor", {});
        eod::editor::draw_overlay((float)w, (float)h);
    } else if (g_open) {
        frontend::HubPage *page = g_menu->hub();
        if (page) page->draw(dl, frame, *g_menu);
        else if (frontend::Page *place = g_menu->workshop()) place->draw(dl, frame);
        if (frontend::Page *place = page ? g_menu->workshop_page() : nullptr) place->prepare(frame);
        std::vector<OverlayUiWidget> widgets;
        if (page) for (const auto &s : page->spots()) {
            OverlayUiWidget wd;
            wd.id = s.id; wd.label = s.label; wd.role = s.role;
            wd.x = s.x; wd.y = s.y; wd.w = s.w; wd.h = s.h;
            wd.selected = s.selected;
            widgets.push_back(std::move(wd));
        }
        const std::string scr = unified_results::active() ? "results" : g_menu->quick_rail_open() ? "quick_rail"
                              : g_menu->home_hub_open() ? "home_hub"
                              : page == g_menu->online_page() ? "multiplayer_hub"
                              : "unified_menu";
        publish_ui_tree(scr, std::move(widgets));
    } else {
        if (cover) page_kit::draw_cover(dl, frame);
        publish_ui_tree(cover ? "loading" : "gameplay", {});
    }
#ifdef TRACY_ENABLE
    eod::live_link::update_runtime_telemetry(detect_renderer_backend(), true, io.DeltaTime * 1000.0f);
#else
    eod::live_link::update_runtime_telemetry(detect_renderer_backend(), false, io.DeltaTime * 1000.0f);
#endif
    if (!g_open && mutator_hud_visible && !event_results) {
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

        // The words at the top of the race (race_screens::label).
        race_screens::Label label;
        const auto clock = [](float s) { const int n = int(std::ceil(s)); char c[16]; std::snprintf(c, sizeof c, "%d:%02d", n / 60, n % 60); return std::string(c); };
        const auto fuse = [&] { char c[24]; std::snprintf(c, sizeof c, "%.1f s", mh.tips_fuse_sec); return std::string(c); };
        const auto left = [&] { return std::to_string(mh.tips_alive_count) + " left"; };
        const bool tagged = (mh.active_rule_flags & mutator::RF_TIPS_TAG) != 0, somebody = mh.tips_in_slot < mutator::kMaxSlots;
        if (tagged) {
            label.head = !somebody ? "Tag" : mh.local_role == mutator::RoleId::Tagger ? "You're in! Tag someone" : "Run!";
            label.value = somebody ? fuse() : "";
            if (!somebody || mh.local_role != mutator::RoleId::Tagger) label.notes.push_back(left());
            label.alarm = somebody && mh.tips_fuse_sec < 5.0f;
        } else {
            label.head = mh.round_title;
            if (mh.remaining_sec > 0.0f) label.value = clock(mh.remaining_sec);
            if (mh.total_rounds > 0 && mh.remaining_sec > 0.0f) label.notes.push_back("Round " + std::to_string(mh.round_number) + " of " + std::to_string(mh.total_rounds));
            label.alarm = mh.remaining_sec > 0.0f && mh.remaining_sec <= 10.0f;
        }
        switch (mh.local_role) {
        case mutator::RoleId::Survivor:   label.notes.push_back("You are a survivor"); break;
        case mutator::RoleId::Infected:   label.notes.push_back("You are infected"); break;
        case mutator::RoleId::Juggernaut: label.notes.push_back("You are the juggernaut"); break;
        case mutator::RoleId::VIP:        label.notes.push_back("You are the VIP"); break;
        case mutator::RoleId::Bus:        label.notes.push_back("You drive the bus"); break;
        default: break;
        }
        if (mh.active_rule_flags & mutator::RF_INFECTION_TAG) label.notes.push_back(std::to_string(mh.survivors_alive) + " healthy, " + std::to_string(mh.infected_count) + " infected");
        if (mh.storm_radius_m > 0.5f) label.notes.push_back("Safe circle " + std::to_string(std::lround(mh.storm_radius_m)) + " m");
        if (mh.active_rule_flags & mutator::RF_CHAIN_TETHER) label.notes.push_back("Chained together");
        if (mh.local_direction_sign < 0) label.notes.push_back("Drive the wrong way");
        if (std::fabs(mh.local_gravity_scale - 1.0f) > 0.05f) label.notes.push_back(mh.local_gravity_scale < 1 ? "Low gravity" : "Strong gravity");
        if (mh.local_feat_bits & mutator::FB_INVINCIBLE) label.notes.push_back("Nothing hurts you");
        if (mh.local_feat_bits & mutator::FB_ONE_HIT_KILLS) label.notes.push_back("One hit wrecks");
        if (mh.local_feat_bits & mutator::FB_DEADLY_AMBITION) label.notes.push_back("The leader loses health");
        if (mh.local_feat_bits & mutator::FB_RAIN_CHICKENS) label.notes.push_back("Chickens everywhere");
        else if (mh.local_feat_bits & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR)) label.notes.push_back("Exploding chickens");
        if (mh.local_feat_bits & mutator::FB_TURBO) label.notes.push_back("Turbo");
        const auto &br_hud = netplay::modes_sync::engine().br_hud();
        if (!br_hud.warning_banner.empty()) label.warnings.push_back({br_hud.warning_banner, true});
        if (!mh.zone_warning.empty()) label.warnings.push_back({mh.zone_warning, mh.zone_warning.find("OUTSIDE") != std::string::npos});
        race_screens::draw_label(dl, float(w), float(h), label);
    }
    // the session's own words for the same thing give way
    if (!g_open && draw_ending(dl, float(w), float(h)) && (strip.starts_with("Finish") || strip.starts_with("Totalled"))) strip.clear();
    if (!strip.empty() && !g_open) race_screens::draw_line(dl, float(w), float(h), strip);
    if (event_results) draw_event_results(dl, float(w), float(h), *event_results);
    if (event_results && !g_race_chat.on) std::erase_if(said, [](const auto &s) { return s.name.empty(); });   // the table says who won and who is wrecked
    if (!said.empty() || g_race_chat.on) race_screens::draw_chat(dl, float(w), float(h), said, g_race_chat.on ? &g_race_chat.typed : nullptr);
    if (!speakers.empty()) race_screens::draw_speakers(dl, float(w), float(h), speakers);
    if (!engine_status.empty()) {
        const bool can_retry = engine_state.state == eod::engine::CookState::Failed;
        g_status_retry_rect = race_screens::draw_status(dl, float(w), float(h), engine_status, engine_state.state == eod::engine::CookState::Cooking ? engine_state.progress : -1.0f,
                                                        can_retry ? "Try again" : "", g_mx, g_my);
    } else {
        g_status_retry_rect = {};
    }
    if (g_config.show_fps) {
        char t[32];
        fps_text(t, sizeof t);
        if (t[0]) {
            // in the Paint Shop: under its top bar and left of its panel
            const bool shop = paint_studio_open && g_ps_ui.last_top_bar_bottom > 0.0f;
            race_screens::draw_frame_rate(dl, float(w), float(h), t, shop ? std::max(0.0f, g_ps_ui.last_right_inset) : 0.0f, shop ? g_ps_ui.last_top_bar_bottom : 0.0f);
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
    if (online_career::is_active() || online_career_hud::global_hud().hit_target_banner().active) {
        std::vector<online_career_hud::HudWidgetRect> hud_widgets;
        online_career_hud::global_hud().collect_mcp_widgets(1920.0f, 1080.0f, hud_widgets);
        for (const auto &hw : hud_widgets) {
            out_widgets.push_back({hw.id, hw.label, hw.role,
                                   hw.bounds.x, hw.bounds.y, hw.bounds.w, hw.bounds.h,
                                   hw.enabled, hw.selected});
        }
    }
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

uint32_t overlay_set_texture(uint32_t id, int w, int h, std::vector<uint32_t> rgba) {
    if (w <= 0 || h <= 0 || rgba.size() < static_cast<size_t>(w) * static_cast<size_t>(h)) return id;
    auto buf = std::make_shared<const std::vector<uint32_t>>(std::move(rgba));
    std::lock_guard<std::mutex> lk(g_tex_mtx);
    if (id == 0 || id > g_tex.size()) {
        g_tex.push_back({w, h, std::move(buf), 1});
        return (uint32_t)g_tex.size();
    }
    Tex &t = g_tex[id - 1];
    t.w = w;
    t.h = h;
    t.px = std::move(buf);
    ++t.gen;
    return id;
}

bool overlay_texture(uint32_t id, OverlayTexture &out) {
    std::lock_guard<std::mutex> lk(g_tex_mtx);
    if (id == 0 || id > g_tex.size()) return false;
    const Tex &t = g_tex[id - 1];
    if (t.w <= 0 || t.h <= 0 || !t.px || t.px->size() < static_cast<size_t>(t.w) * static_cast<size_t>(t.h))
        return false;
    out.w = t.w;
    out.h = t.h;
    out.owner = t.px;
    out.rgba = out.owner->data();
    out.generation = id == 1 ? g_font_gen.load() : t.gen;
    return true;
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
    std::lock_guard<std::mutex> lk(g_ui_tree_mtx);
    for (const auto &w : g_ui_widgets) if (w.id == id && w.enabled) { g_pending_activate_id = id; return true; }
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
