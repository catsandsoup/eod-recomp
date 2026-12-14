// Native C++20 In-Engine World Editor UI (Wreckfest 2 flat dark charcoal + orange theme).
#include "editor/editor_ui.h"
#include "editor/editor_state.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

#include "core/engine.h"
#include "imgui.h"
#include "platform/file_io.h"
#include "trace.h"

namespace eod::editor {

namespace {

// ------------------------------------------------------------------ Wreckfest 2 Palette
constexpr ImVec4 col_hex(std::uint32_t rgb, float a = 1.0f) {
    return ImVec4(float((rgb >> 16) & 0xFF) / 255.f, float((rgb >> 8) & 0xFF) / 255.f,
                  float(rgb & 0xFF) / 255.f, a);
}

constexpr ImU32 col_u32(std::uint32_t rgb, std::uint8_t a = 255) {
    return IM_COL32((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF, a);
}

constexpr std::uint32_t kColWindowBg = 0x1E1E1Eu;
constexpr std::uint32_t kColPanelBg = 0x242424u;
constexpr std::uint32_t kColHeaderBg = 0x181818u;
constexpr std::uint32_t kColInputBg = 0x111111u;
constexpr std::uint32_t kColBorder = 0x333333u;
constexpr std::uint32_t kColAccent = 0xE87A1Eu;      // Wreckfest Orange
constexpr std::uint32_t kColAccentHover = 0xF58F38u;
constexpr std::uint32_t kColPlayGreen = 0x4CAF50u;
constexpr std::uint32_t kColPlayGreenHov = 0x5CC460u;
constexpr std::uint32_t kColSelection = 0x2A4D73u;
constexpr std::uint32_t kColText = 0xEBEBEBu;
constexpr std::uint32_t kColTextDim = 0x9E9E9Eu;
constexpr std::uint32_t kColAxisX = 0xE04040u;
constexpr std::uint32_t kColAxisY = 0x4CAF50u;
constexpr std::uint32_t kColAxisZ = 0x3B82F6u;

const char* kSkyPresetNames[] = {
    "Track Default", "Clear Day", "Golden Sunset", "Anoka Night", "Overcast Storm", "Desert Noon",
};

const char* kVehicleNames[] = {
    "Starter Sedan", "Stock Car", "Muscle Coupe", "Demolition Wagon",
    "School Bus",    "Hearse",    "Pickup Truck", "Compact Hatch",
};

const char* kHotbarLabels[9] = {
    "Start Gate", "Respawn", "Checkpoint", "Finish", "Ramp",
    "Track Deck", "Prop",    "Waypoint",   "Cone",
};

bool icontains(std::string_view hay, const char* needle) {
    if (!needle || !needle[0]) return true;
    const std::size_t nlen = std::strlen(needle);
    if (nlen > hay.size()) return false;
    for (std::size_t i = 0; i + nlen <= hay.size(); ++i) {
        bool ok = true;
        for (std::size_t j = 0; j < nlen; ++j) {
            if (std::tolower(static_cast<unsigned char>(hay[i + j])) !=
                std::tolower(static_cast<unsigned char>(needle[j]))) {
                ok = false;
                break;
            }
        }
        if (ok) return true;
    }
    return false;
}

float ui_font_scale() {
    const float base = ImGui::GetFontSize();
    if (base <= 1.f) return 1.f;
    return std::clamp(14.5f / base, 0.22f, 1.0f);
}

struct ScopedWreckfestTheme {
    ScopedWreckfestTheme() {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 2.f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.f);
        ImGui::PushStyleVar(ImGuiStyleVar_TabRounding, 2.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 2.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f, 6.f));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.f, 3.f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.f, 4.f));

        ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColWindowBg, 0.96f));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(kColPanelBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_PopupBg, col_hex(kColHeaderBg, 0.98f));
        ImGui::PushStyleColor(ImGuiCol_Border, col_hex(kColBorder, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_MenuBarBg, col_hex(kColHeaderBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, col_hex(kColInputBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, col_hex(0x1C1C1Cu, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, col_hex(0x282828u, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_TitleBg, col_hex(kColHeaderBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_TitleBgActive, col_hex(kColHeaderBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x2D2D2Du, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(0x3D3D3Du, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, col_hex(kColAccent, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Header, col_hex(kColSelection, 0.90f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, col_hex(kColSelection, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, col_hex(kColAccent, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Tab, col_hex(kColHeaderBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_TabHovered, col_hex(0x333333u, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_TabSelected, col_hex(kColPanelBg, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_TabSelectedOverline, col_hex(kColAccent, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, col_hex(kColAccent, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, col_hex(kColAccent, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, col_hex(kColAccentHover, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, col_hex(kColText, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_TextDisabled, col_hex(kColTextDim, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Separator, col_hex(kColBorder, 1.0f));
    }
    ~ScopedWreckfestTheme() {
        ImGui::PopStyleColor(26);
        ImGui::PopStyleVar(10);
    }
};

// Wreckfest-style RGB Vec3Editor with 3px red/green/blue left axis strips.
bool draw_vec3_editor(const char* label, const char* id_suffix, core::Vec3& v, float speed,
                      const char* fmt, bool& started_drag, bool& finished_drag) {
    bool changed = false;
    started_drag = false;
    finished_drag = false;

    ImGui::PushID(id_suffix);
    ImGui::TextColored(col_hex(kColTextDim), "%s", label);
    const float avail = ImGui::GetContentRegionAvail().x;
    const float item_w = std::max(54.f, (avail - 12.f) / 3.f);

    struct AxisDef {
        const char* id;
        float* ptr;
        std::uint32_t col;
    };
    AxisDef axes[3] = {
        {"##X", &v.x, kColAxisX},
        {"##Y", &v.y, kColAxisY},
        {"##Z", &v.z, kColAxisZ},
    };
    for (int i = 0; i < 3; ++i) {
        if (i > 0) ImGui::SameLine(0.f, 6.f);
        const ImVec2 p0 = ImGui::GetCursorScreenPos();
        ImGui::SetNextItemWidth(item_w);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(9.f, 3.f));
        if (ImGui::DragFloat(axes[i].id, axes[i].ptr, speed, 0.f, 0.f, fmt)) {
            changed = true;
        }
        if (ImGui::IsItemActivated()) started_drag = true;
        if (ImGui::IsItemDeactivatedAfterEdit()) finished_drag = true;
        ImGui::PopStyleVar();
        const ImVec2 p1 = ImGui::GetItemRectMax();
        ImGui::GetWindowDrawList()->AddRectFilled(p0, ImVec2(p0.x + 3.f, p1.y), col_u32(axes[i].col));
    }
    ImGui::PopID();
    return changed;
}

// ------------------------------------------------------------------ Home Hub
void draw_home_hub(float w, float h) {
    EOD_ZONE("eod::editor::draw_home_hub");
    EditorState& st = state();
    if (!st.catalog_scanned) scan_catalogs();

    ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
    ImGui::SetNextWindowSize(ImVec2(w, h));
    const ImGuiWindowFlags root_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
    ImGui::Begin("##EodEditorHomeHub", nullptr, root_flags);
    ImGui::SetWindowFontScale(ui_font_scale());

    const float rail_w = 220.f;
    // Left navigation rail
    ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(kColHeaderBg));
    ImGui::BeginChild("##HubRail", ImVec2(rail_w, h), false);
    ImGui::SetWindowFontScale(ui_font_scale());
    ImGui::Dummy(ImVec2(0.f, 14.f));
    ImGui::Indent(16.f);
    ImGui::TextColored(col_hex(kColAccent), "EOD WORLD EDITOR");
    ImGui::TextColored(col_hex(kColTextDim), "Native C++20 Engine");
    ImGui::Unindent(16.f);
    ImGui::Dummy(ImVec2(0.f, 10.f));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.f, 8.f));

    auto rail_btn = [&](const char* lbl, int nav_id, bool active) {
        if (active) {
            ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColSelection));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColSelection));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColHeaderBg));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(0x282828u));
        }
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.08f, 0.5f));
        const bool clicked = ImGui::Button(lbl, ImVec2(rail_w - 16.f, 34.f));
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
        if (clicked && nav_id >= 0) st.hub_nav = nav_id;
        return clicked;
    };

    ImGui::Indent(8.f);
    rail_btn("Home", 0, st.hub_nav == 0);
    rail_btn("New Project", 1, st.hub_nav == 1);
    rail_btn("My Projects", 2, st.hub_nav == 2);
    ImGui::Dummy(ImVec2(0.f, 10.f));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.f, 10.f));

    ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColPlayGreen));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColPlayGreenHov));
    if (ImGui::Button("Quick Free Roam", ImVec2(rail_w - 16.f, 36.f))) {
        const std::string target = st.active_track_stem.empty() ? "ANOKA" : st.active_track_stem;
        open_track_in_editor(target, target);
        enter_pie(PieLaunchMode::FreeRoam);
    }
    ImGui::PopStyleColor(2);

    ImGui::Dummy(ImVec2(0.f, 6.f));
    if (ImGui::Button("Refresh Catalog", ImVec2(rail_w - 16.f, 30.f))) {
        scan_catalogs();
    }

    ImGui::SetCursorPosY(h - 52.f);
    ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x33221Cu));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccent));
    if (ImGui::Button("Return to Game [F10]", ImVec2(rail_w - 16.f, 36.f))) {
        st.mode = EditorMode::Closed;
    }
    ImGui::PopStyleColor(2);
    ImGui::Unindent(8.f);
    ImGui::EndChild();
    ImGui::PopStyleColor();

    // Right main content area
    ImGui::SameLine(0.f, 0.f);
    ImGui::BeginChild("##HubMain", ImVec2(w - rail_w, h), false);
    ImGui::SetWindowFontScale(ui_font_scale());
    ImGui::Dummy(ImVec2(0.f, 14.f));
    ImGui::Indent(22.f);
    const float content_w = std::max(200.f, w - rail_w - 44.f);

    // Hero Banner
    ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(0x28211Cu));
    ImGui::BeginChild("##HeroBanner", ImVec2(content_w, 84.f), true);
    ImGui::SetWindowFontScale(ui_font_scale());
    ImGui::TextColored(col_hex(kColAccent), "WORLD EDITOR STUDIO");
    ImGui::TextWrapped("Edit cooked tracks in real time with zero-copy arenas, spatial XZ/BVH queries, "
                       "and instant F5 Play-In-Editor.");
    ImGui::TextColored(col_hex(kColTextDim), "Cooked Tracks: %zu  |  Saved Projects: %zu  |  Press F10 to Toggle",
                       st.cooked_tracks.size(), st.recent_projects.size());
    ImGui::EndChild();
    ImGui::PopStyleColor();

    // Recovery Banner (if .autosave.tmp exists)
    if (st.has_recovery_autosave) {
        ImGui::Dummy(ImVec2(0.f, 6.f));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(0x3A2414u));
        ImGui::PushStyleColor(ImGuiCol_Border, col_hex(kColAccent));
        ImGui::BeginChild("##RecoveryBanner", ImVec2(content_w, 46.f), true);
        ImGui::SetWindowFontScale(ui_font_scale());
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(col_hex(0xFFCC80u), "Unsaved autosave recovery file detected.");
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
        if (ImGui::Button("Recover Autosave")) {
            load_project_json(st.recovery_autosave_path);
            dismiss_recovery_autosave();
        }
        ImGui::PopStyleColor();
        ImGui::SameLine();
        if (ImGui::Button("Dismiss")) {
            dismiss_recovery_autosave();
        }
        ImGui::EndChild();
        ImGui::PopStyleColor(2);
    }

    ImGui::Dummy(ImVec2(0.f, 10.f));

    if (st.hub_nav == 2) {
        // My Projects view
        ImGui::TextColored(col_hex(kColAccent), "MY PROJECTS (.eodworld.json)");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.f, 4.f));
        if (st.recent_projects.empty()) {
            ImGui::TextColored(col_hex(kColTextDim), "No saved projects yet. Open any track below and press Ctrl+S.");
        } else {
            for (const auto& proj : st.recent_projects) {
                ImGui::PushID(proj.name.c_str());
                if (ImGui::Button(proj.name.c_str(), ImVec2(260.f, 30.f))) {
                    load_project_json(proj.path);
                }
                ImGui::SameLine();
                ImGui::TextColored(col_hex(kColTextDim), "Track: %s", proj.track_stem.c_str());
                ImGui::PopID();
            }
        }
    } else {
        // Home / New Project: Blank Canvas highlight + 15 Cooked Tracks Grid + Recent Projects
        ImGui::TextColored(col_hex(kColAccent), "START FROM BLANK CANVAS");
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x2A323Au));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColSelection));
        if (ImGui::Button("Blank Canvas (EMPTYT_1)  —  Build from Scratch", ImVec2(std::min(content_w, 380.f), 34.f))) {
            open_track_in_editor("EMPTYT_1", "BlankCanvas");
        }
        ImGui::PopStyleColor(2);

        ImGui::Dummy(ImVec2(0.f, 10.f));
        ImGui::TextColored(col_hex(kColAccent), "COOKED TRACKS (%zu)", st.cooked_tracks.size());
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.f, 6.f));

        if (st.cooked_tracks.empty()) {
            const std::string status = engine::status_line();
            ImGui::TextColored(col_hex(kColTextDim), "%s",
                               status.empty() ? "No cooked tracks found in cooked/tracks/." : status.c_str());
        } else {
            const int cols = std::max(2, int(content_w / 195.f));
            if (ImGui::BeginTable("##TrackGrid", cols, ImGuiTableFlags_SizingStretchSame)) {
                for (std::size_t i = 0; i < st.cooked_tracks.size(); ++i) {
                    const auto& tr = st.cooked_tracks[i];
                    ImGui::TableNextColumn();
                    ImGui::PushID(int(i));
                    if (tr.is_blank_canvas) {
                        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x283542u));
                    } else {
                        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColPanelBg));
                    }
                    char lbl[128];
                    std::snprintf(lbl, sizeof lbl, "%s\n[%s]", tr.display_name.c_str(), tr.stem.c_str());
                    if (ImGui::Button(lbl, ImVec2(-1.f, 52.f))) {
                        open_track_in_editor(tr.stem, tr.stem);
                    }
                    ImGui::PopStyleColor();
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
        }

        if (!st.recent_projects.empty()) {
            ImGui::Dummy(ImVec2(0.f, 12.f));
            ImGui::TextColored(col_hex(kColAccent), "RECENT PROJECTS");
            ImGui::Separator();
            const std::size_t show_n = std::min<std::size_t>(5, st.recent_projects.size());
            for (std::size_t i = 0; i < show_n; ++i) {
                const auto& proj = st.recent_projects[i];
                ImGui::PushID(int(1000 + i));
                if (ImGui::Button(proj.name.c_str(), ImVec2(240.f, 26.f))) {
                    load_project_json(proj.path);
                }
                ImGui::SameLine();
                ImGui::TextColored(col_hex(kColTextDim), "(%s)", proj.track_stem.c_str());
                ImGui::PopID();
            }
        }
    }

    ImGui::Unindent(22.f);
    ImGui::EndChild();
    ImGui::End();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Region 1: Top Menu Bar (24px)
void draw_top_menu_bar(float w, core::TrackWorld* world) {
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
    ImGui::SetNextWindowSize(ImVec2(w, 24.f));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_MenuBar |
                                   ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4.f, 0.f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg));
    if (ImGui::Begin("##EodEditorMenuBar", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Home Hub")) {
                    scan_catalogs();
                    st.mode = EditorMode::HomeHub;
                }
                if (ImGui::MenuItem("New Blank Canvas (EMPTYT_1)")) {
                    open_track_in_editor("EMPTYT_1", "BlankCanvas");
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Save Project", "Ctrl+S")) {
                    save_project_json(default_autosave_path());
                }
                if (ImGui::MenuItem("Reload Current Project") && !st.project_path.empty()) {
                    load_project_json(st.project_path);
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Close Editor", "F10")) {
                    st.mode = EditorMode::Closed;
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Edit")) {
                if (ImGui::MenuItem("Undo", "Ctrl+Z", false, st.undo.can_undo())) {
                    std::string lbl;
                    if (st.undo.undo(world, st.barrier_heights, lbl)) log_msg(0, "Undo: %s", lbl.c_str());
                }
                if (ImGui::MenuItem("Redo", "Ctrl+Y", false, st.undo.can_redo())) {
                    std::string lbl;
                    if (st.undo.redo(world, st.barrier_heights, lbl)) log_msg(0, "Redo: %s", lbl.c_str());
                }
                ImGui::Separator();
                const bool has_sel = world && world->loaded() && st.selected_object < world->object_count();
                if (ImGui::MenuItem("Snap to Ground", "End", false, has_sel)) snap_selected_to_ground();
                if (ImGui::MenuItem("Select All Similar", nullptr, false, has_sel)) select_similar_objects();
                if (ImGui::MenuItem("Delete Selected", "Del", false, has_sel)) {
                    const std::uint32_t idx = st.selected_object;
                    UndoCommand cmd;
                    cmd.kind = UndoKind::Delete;
                    cmd.target_index = idx;
                    cmd.old_flag = (world->edit_flags[idx] & core::EDIT_DELETED) != 0;
                    cmd.new_flag = true;
                    std::snprintf(cmd.label, sizeof cmd.label, "Delete Object #%u", idx);
                    world->set_deleted(idx, true);
                    st.undo.push(cmd);
                    st.dirty = true;
                    log_msg(0, "%s", cmd.label);
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Build")) {
                if (ImGui::MenuItem("Play Free Roam", "F5")) enter_pie(PieLaunchMode::FreeRoam);
                if (ImGui::MenuItem("Play From Camera", "Ctrl+Shift+F5")) enter_pie(PieLaunchMode::FromCamera);
                if (ImGui::MenuItem("Play Event", "Shift+F5")) enter_pie(PieLaunchMode::Event);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Collision")) {
                if (ImGui::MenuItem("Clamp Sky-Walls (<= 3.0m)")) clamp_sky_walls(st.sky_wall_clamp_m);
                if (ImGui::MenuItem("Flatten All Barriers (0.0m)")) flatten_all_barriers();
                if (ImGui::MenuItem("Tallest Barriers Report")) {
                    log_tallest_barriers();
                    st.bottom_drawer_open = true;
                    st.bottom_tab = 0;
                }
                ImGui::Separator();
                ImGui::MenuItem("Walls Noclip", nullptr, &st.walls_noclip);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Env")) {
                for (int i = 0; i < int(SkyPreset::Count); ++i) {
                    const bool cur = int(st.sky_preset) == i;
                    if (ImGui::MenuItem(kSkyPresetNames[i], nullptr, cur)) {
                        st.sky_preset = static_cast<SkyPreset>(i);
                        st.dirty = true;
                        log_msg(0, "Sky preset -> %s", kSkyPresetNames[i]);
                    }
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View")) {
                ImGui::MenuItem("Collapse Side Drawers", "Tab", &st.drawers_collapsed);
                ImGui::MenuItem("Bottom Console Drawer", nullptr, &st.bottom_drawer_open);
                ImGui::MenuItem("F3 Profiler HUD", "F3", &st.show_profiler_hud);
                ImGui::EndMenu();
            }

            // Right-aligned project badge + FPS / ms
            char right_txt[128];
            std::snprintf(right_txt, sizeof right_txt, "%s%s  |  %.0f FPS (%.1f ms)",
                          st.project_name.c_str(), st.dirty ? "*" : "", st.fps_smoothed, st.frame_ms_smoothed);
            const float tw = ImGui::CalcTextSize(right_txt).x;
            ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX() + 12.f, w - tw - 12.f));
            ImGui::TextColored(col_hex(kColTextDim), "%s", right_txt);
            ImGui::EndMenuBar();
        }
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Region 2: Top Toolbar (34px)
void draw_top_toolbar(float w, core::TrackWorld* world) {
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(0.f, 24.f));
    ImGui::SetNextWindowSize(ImVec2(w, 34.f));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.f, 5.f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColPanelBg));
    if (ImGui::Begin("##EodEditorToolbar", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());

        if (ImGui::Button("Home")) {
            scan_catalogs();
            st.mode = EditorMode::HomeHub;
        }
        ImGui::SameLine();

        // Track dropdown
        ImGui::SetNextItemWidth(135.f);
        const char* cur_track = st.active_track_stem.empty() ? "Select Track" : st.active_track_stem.c_str();
        if (ImGui::BeginCombo("##TrackCombo", cur_track)) {
            if (!st.catalog_scanned) scan_catalogs();
            for (const auto& tr : st.cooked_tracks) {
                const bool sel = (tr.stem == st.active_track_stem);
                if (ImGui::Selectable(tr.display_name.c_str(), sel)) {
                    open_track_in_editor(tr.stem, tr.stem);
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();

        // Tool buttons
        auto tool_btn = [&](const char* lbl, EditorTool t) {
            const bool on = st.tool == t;
            if (on) {
                ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccentHover));
            }
            if (ImGui::Button(lbl)) st.tool = t;
            if (on) ImGui::PopStyleColor(2);
            ImGui::SameLine(0.f, 3.f);
        };
        tool_btn("Sel", EditorTool::Select);
        tool_btn("G", EditorTool::Move);
        tool_btn("R", EditorTool::Rotate);
        tool_btn("T", EditorTool::Scale);
        tool_btn("P", EditorTool::Place);
        tool_btn("B", EditorTool::Scatter);
        tool_btn("Road", EditorTool::Road);
        ImGui::SameLine(0.f, 8.f);

        // World / Local toggle
        if (ImGui::Button(st.space == TransformSpace::World ? "World" : "Local")) {
            st.space = (st.space == TransformSpace::World) ? TransformSpace::Local : TransformSpace::World;
        }
        ImGui::SameLine(0.f, 4.f);

        // Snap 1m / 15 deg toggles
        auto snap_btn = [&](const char* lbl, bool& flag) {
            if (flag) ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColSelection));
            if (ImGui::Button(lbl)) flag = !flag;
            if (flag) ImGui::PopStyleColor();
            ImGui::SameLine(0.f, 4.f);
        };
        snap_btn("Snap 1m", st.snap_grid);
        snap_btn("15 deg", st.snap_angle);
        ImGui::SameLine(0.f, 8.f);

        // Green Play F5 button
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColPlayGreen));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColPlayGreenHov));
        if (ImGui::Button("Play F5")) {
            enter_pie(PieLaunchMode::FreeRoam);
        }
        ImGui::PopStyleColor(2);
        ImGui::SameLine(0.f, 8.f);

        // Event Template selector
        ImGui::SetNextItemWidth(115.f);
        const char* ev_preview = "All Events";
        if (world && world->loaded() && !world->event_templates.empty() &&
            st.selected_event_template >= 0 && std::size_t(st.selected_event_template) < world->event_templates.size()) {
            const auto sv = world->str(world->event_templates[st.selected_event_template].name);
            static char ev_buf[64];
            const std::size_t n = std::min(sv.size(), sizeof(ev_buf) - 1);
            std::memcpy(ev_buf, sv.data(), n);
            ev_buf[n] = '\0';
            ev_preview = ev_buf;
        }
        if (ImGui::BeginCombo("##EventCombo", ev_preview)) {
            if (world && world->loaded()) {
                for (std::size_t i = 0; i < world->event_templates.size(); ++i) {
                    const auto sv = world->str(world->event_templates[i].name);
                    std::string s(sv);
                    if (ImGui::Selectable(s.c_str(), st.selected_event_template == int(i))) {
                        st.selected_event_template = int(i);
                    }
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine(0.f, 6.f);

        // Vehicle selector
        ImGui::SetNextItemWidth(115.f);
        ImGui::Combo("##VehCombo", &st.selected_vehicle, kVehicleNames, IM_ARRAYSIZE(kVehicleNames));
        ImGui::SameLine(0.f, 6.f);

        // AI 0-12
        ImGui::SetNextItemWidth(68.f);
        ImGui::DragInt("##AICount", &st.ai_opponent_count, 0.2f, 0, 12, "AI %d");
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Region 3: Left Explorer Drawer (300px)
void draw_left_explorer(float top_y, float drawer_h, core::TrackWorld* world) {
    EOD_ZONE("eod::editor::draw_left_explorer");
    EditorState& st = state();
    constexpr float kW = 300.f;
    ImGui::SetNextWindowPos(ImVec2(0.f, top_y));
    ImGui::SetNextWindowSize(ImVec2(kW, drawer_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##EodExplorerDrawer", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());
        if (ImGui::BeginTabBar("##ExplorerTabs")) {
            // ---- Tab 1: Tree
            if (ImGui::BeginTabItem("Tree")) {
                st.explorer_tab = 0;
                ImGui::SetNextItemWidth(-1.f);
                ImGui::InputTextWithHint("##TreeSearch", "Filter objects...", st.tree_search, sizeof st.tree_search);
                if (!world || !world->loaded()) {
                    ImGui::TextColored(col_hex(kColTextDim), "No track loaded.");
                } else {
                    static std::vector<std::uint32_t> filtered;
                    filtered.clear();
                    const std::uint32_t n = world->object_count();
                    for (std::uint32_t i = 0; i < n; ++i) {
                        if (world->edit_flags[i] & core::EDIT_DELETED) continue;
                        if (st.tree_search[0] != '\0' && !icontains(world->object_name(i), st.tree_search)) continue;
                        filtered.push_back(i);
                    }
                    ImGui::TextColored(col_hex(kColTextDim), "Objects: %zu / %u", filtered.size(), n);
                    ImGui::BeginChild("##TreeList", ImVec2(0.f, 0.f), false);
                    ImGui::SetWindowFontScale(ui_font_scale());
                    ImGuiListClipper clipper;
                    clipper.Begin(int(filtered.size()));
                    while (clipper.Step()) {
                        for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; ++row) {
                            const std::uint32_t idx = filtered[row];
                            ImGui::PushID(int(idx));
                            const bool hidden = (world->edit_flags[idx] & core::EDIT_HIDDEN) != 0;
                            if (hidden) ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x3A2222u));
                            if (ImGui::SmallButton(hidden ? "-" : "V")) {
                                UndoCommand cmd;
                                cmd.kind = UndoKind::Visibility;
                                cmd.target_index = idx;
                                cmd.old_flag = hidden;
                                cmd.new_flag = !hidden;
                                cmd.old_mask = world->visibility_event_masks[idx];
                                cmd.new_mask = cmd.old_mask;
                                std::snprintf(cmd.label, sizeof cmd.label, "%s Object #%u",
                                              cmd.new_flag ? "Hide" : "Show", idx);
                                world->set_hidden(idx, !hidden);
                                st.undo.push(cmd);
                                st.dirty = true;
                            }
                            if (hidden) ImGui::PopStyleColor();
                            ImGui::SameLine();
                            const auto sv = world->object_name(idx);
                            char row_lbl[96];
                            if (sv.empty()) std::snprintf(row_lbl, sizeof row_lbl, "Object #%u", idx);
                            else std::snprintf(row_lbl, sizeof row_lbl, "%.*s (#%u)", int(sv.size()), sv.data(), idx);
                            const bool sel = (st.selected_object == idx);
                            if (ImGui::Selectable(row_lbl, sel)) {
                                st.selected_object = idx;
                                refresh_selected_overlap();
                            }
                            ImGui::PopID();
                        }
                    }
                    ImGui::EndChild();
                }
                ImGui::EndTabItem();
            }

            // ---- Tab 2: Models (2-col catalog browser)
            if (ImGui::BeginTabItem("Models")) {
                st.explorer_tab = 1;
                ImGui::SetNextItemWidth(-1.f);
                ImGui::InputTextWithHint("##ModelSearch", "Filter models...", st.model_search, sizeof st.model_search);
                ImGui::Checkbox("Only Placed", &st.models_only_placed);
                ImGui::SameLine();
                ImGui::Checkbox("Cars", &st.models_show_cars);
                if (!world || !world->loaded()) {
                    ImGui::TextColored(col_hex(kColTextDim), "No track loaded.");
                } else {
                    ImGui::BeginChild("##ModelGridScroll", ImVec2(0.f, 0.f), false);
                    ImGui::SetWindowFontScale(ui_font_scale());
                    if (ImGui::BeginTable("##Models2Col", 2, ImGuiTableFlags_SizingStretchSame)) {
                        for (std::uint32_t m = 0; m < std::uint32_t(world->models.size()); ++m) {
                            const auto mname = world->str(world->models[m].name);
                            const auto mcat = world->model_category(m);
                            if (st.model_search[0] && !icontains(mname, st.model_search) &&
                                !icontains(mcat, st.model_search)) {
                                continue;
                            }
                            if (st.models_show_cars && !icontains(mcat, "car") && !icontains(mname, "car")) continue;
                            ImGui::TableNextColumn();
                            ImGui::PushID(int(m));
                            const bool sel = (st.selected_model == m);
                            if (sel) ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColSelection));
                            char card[96];
                            std::snprintf(card, sizeof card, "%.*s\n%u tris",
                                          int(std::min<std::size_t>(mname.size(), 18)), mname.data(),
                                          world->models[m].tri_count);
                            if (ImGui::Button(card, ImVec2(-1.f, 44.f))) {
                                st.selected_model = m;
                                st.tool = EditorTool::Place;
                            }
                            if (sel) ImGui::PopStyleColor();
                            ImGui::PopID();
                        }
                        ImGui::EndTable();
                    }
                    ImGui::EndChild();
                }
                ImGui::EndTabItem();
            }

            // ---- Tab 3: Track (ILIN routes + collision stats)
            if (ImGui::BeginTabItem("Track")) {
                st.explorer_tab = 2;
                if (!world || !world->loaded()) {
                    ImGui::TextColored(col_hex(kColTextDim), "No track loaded.");
                } else {
                    ImGui::TextColored(col_hex(kColAccent), "COLLISION & GEOMETRY");
                    ImGui::Text("Collision Tris:  %zu", world->collision_tris.size());
                    ImGui::Text("SOBL Barriers:   %zu", world->barriers.size());
                    ImGui::Text("BVH Nodes:       %zu", world->bvh_nodes.size());
                    ImGui::Text("Compound Groups: %zu", world->compound_groups.size());
                    ImGui::Separator();
                    const auto routes = world->file().get<assets::RouteLine>(assets::Section::RouteLines);
                    ImGui::TextColored(col_hex(kColAccent), "ILIN ROUTES (%zu)", routes.size());
                    for (std::size_t i = 0; i < routes.size(); ++i) {
                        const auto& r = routes[i];
                        const auto rname = world->str(r.name);
                        ImGui::BulletText("%.*s (%u nodes, %.0fm)", int(rname.size()), rname.data(),
                                          r.node_count, r.lap_length);
                    }
                }
                ImGui::EndTabItem();
            }

            // ---- Tab 4: Layers (live counts)
            if (ImGui::BeginTabItem("Layers")) {
                st.explorer_tab = 3;
                const std::size_t obj_n = (world && world->loaded()) ? world->object_count() : 0;
                const std::size_t col_n = (world && world->loaded()) ? world->collision_tris.size() : 0;
                const std::size_t bar_n = (world && world->loaded()) ? world->barriers.size() : 0;
                const std::size_t rte_n =
                    (world && world->loaded()) ? world->file().get<assets::RouteLine>(assets::Section::RouteLines).size() : 0;
                const std::size_t mrk_n =
                    (world && world->loaded()) ? world->file().get<assets::Marker>(assets::Section::Markers).size() : 0;

                char lbl[64];
                std::snprintf(lbl, sizeof lbl, "World Props (%zu)", obj_n);
                ImGui::Checkbox(lbl, &st.layer_show_props);
                std::snprintf(lbl, sizeof lbl, "SCOL Collision (%zu)", col_n);
                ImGui::Checkbox(lbl, &st.layer_show_collision);
                std::snprintf(lbl, sizeof lbl, "SOBL Barriers (%zu)", bar_n);
                ImGui::Checkbox(lbl, &st.layer_show_barriers);
                std::snprintf(lbl, sizeof lbl, "ILIN Routes (%zu)", rte_n);
                ImGui::Checkbox(lbl, &st.layer_show_routes);
                std::snprintf(lbl, sizeof lbl, "Spawn Markers (%zu)", mrk_n);
                ImGui::Checkbox(lbl, &st.layer_show_markers);
                ImGui::EndTabItem();
            }

            // ---- Tab 5: Spawns (markers)
            if (ImGui::BeginTabItem("Spawns")) {
                st.explorer_tab = 4;
                if (!world || !world->loaded()) {
                    ImGui::TextColored(col_hex(kColTextDim), "No track loaded.");
                } else {
                    const auto markers = world->file().get<assets::Marker>(assets::Section::Markers);
                    ImGui::TextColored(col_hex(kColTextDim), "Markers: %zu", markers.size());
                    ImGui::BeginChild("##MarkerScroll", ImVec2(0.f, 0.f), false);
                    ImGui::SetWindowFontScale(ui_font_scale());
                    for (std::size_t i = 0; i < markers.size(); ++i) {
                        const auto& m = markers[i];
                        const char* kind = m.kind == assets::MarkerKind::BattleRespawn ? "Respawn"
                                         : m.kind == assets::MarkerKind::RaceGrid      ? "Grid"
                                         : m.kind == assets::MarkerKind::EventStart    ? "Event"
                                                                                       : "Practice";
                        const auto mname = world->str(m.name);
                        char mlbl[96];
                        std::snprintf(mlbl, sizeof mlbl, "[%s] %.*s #%u##m%zu", kind, int(mname.size()), mname.data(),
                                      m.index, i);
                        if (ImGui::Selectable(mlbl)) {
                            st.camera.pos = {m.pos[0], m.pos[1] + 8.f, m.pos[2] - 15.f};
                            log_msg(0, "Focused camera on marker %s #%u", kind, m.index);
                        }
                    }
                    ImGui::EndChild();
                }
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}

// ------------------------------------------------------------------ Region 4: Right Inspector Drawer (320px)
void draw_right_inspector(float w, float top_y, float drawer_h, core::TrackWorld* world) {
    EOD_ZONE("eod::editor::draw_right_inspector");
    EditorState& st = state();
    constexpr float kW = 320.f;
    ImGui::SetNextWindowPos(ImVec2(w - kW, top_y));
    ImGui::SetNextWindowSize(ImVec2(kW, drawer_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##EodInspectorDrawer", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());
        ImGui::TextColored(col_hex(kColAccent), "INSPECTOR");
        ImGui::Separator();

        if (world && world->loaded() && st.selected_object < world->object_count()) {
            const std::uint32_t idx = st.selected_object;
            const auto name = world->object_name(idx);
            const std::uint32_t mid = world->model_ids[idx];
            const auto cat = world->model_category(mid);
            ImGui::Text("%.*s", int(name.size()), name.data());
            ImGui::TextColored(col_hex(kColTextDim), "Object #%u  |  Model %u (%.*s)",
                               idx, mid, int(cat.size()), cat.data());

            if (ImGui::SmallButton("Snap Ground")) snap_selected_to_ground();
            ImGui::SameLine();
            if (ImGui::SmallButton("Select Similar")) select_similar_objects();
            ImGui::SameLine();
            if (ImGui::SmallButton("Refresh Overlap")) refresh_selected_overlap();

            ImGui::Separator();
            ImGui::TextColored(col_hex(kColAccent), "TRANSFORM");

            core::Vec3 pos = world->positions[idx];
            core::Vec3 rot = world->rot_hpr[idx];
            core::Vec3 scl = world->scales[idx];

            bool s_pos = false, e_pos = false;
            bool s_rot = false, e_rot = false;
            bool s_scl = false, e_scl = false;

            const bool c_pos = draw_vec3_editor("Position (X / Y / Z)", "pos", pos, st.snap_grid ? st.grid_size_m : 0.1f,
                                                "%.2f", s_pos, e_pos);
            const bool c_rot = draw_vec3_editor("Rotation (H / P / R)", "rot", rot,
                                                st.snap_angle ? st.angle_snap_deg : 0.5f, "%.1f", s_rot, e_rot);
            const bool c_scl = draw_vec3_editor("Scale (X / Y / Z)", "scl", scl, 0.02f, "%.3f", s_scl, e_scl);

            if (s_pos || s_rot || s_scl) {
                st.dragging_transform = true;
                st.drag_obj = idx;
                st.drag_start_tf = {world->positions[idx], world->rot_hpr[idx], world->scales[idx]};
            }
            if (c_pos || c_rot || c_scl) {
                world->set_transform(idx, pos, rot, scl);
                st.dirty = true;
            }
            if ((e_pos || e_rot || e_scl) && st.dragging_transform && st.drag_obj == idx) {
                UndoCommand cmd;
                cmd.kind = UndoKind::Transform;
                cmd.target_index = idx;
                cmd.old_tf = st.drag_start_tf;
                cmd.new_tf = {world->positions[idx], world->rot_hpr[idx], world->scales[idx]};
                std::snprintf(cmd.label, sizeof cmd.label, "Transform Object #%u", idx);
                st.undo.push(cmd);
                st.dragging_transform = false;
                refresh_selected_overlap();
            }

            // Event Visibility Bitmask
            ImGui::Separator();
            ImGui::TextColored(col_hex(kColAccent), "EVENT VISIBILITY MASK");
            std::uint32_t mask = world->visibility_event_masks[idx];
            if (world->event_templates.empty()) {
                ImGui::TextColored(col_hex(kColTextDim), "Mask: 0x%08X", mask);
            } else {
                for (std::size_t i = 0; i < world->event_templates.size(); ++i) {
                    const auto& ev = world->event_templates[i];
                    if (ev.bit >= 32) continue;
                    const std::uint32_t bit_val = 1u << ev.bit;
                    bool visible = (mask & bit_val) != 0;
                    const auto ev_name = world->str(ev.name);
                    char cb_lbl[64];
                    std::snprintf(cb_lbl, sizeof cb_lbl, "%.*s##ev%zu", int(ev_name.size()), ev_name.data(), i);
                    if (ImGui::Checkbox(cb_lbl, &visible)) {
                        const std::uint32_t new_mask = visible ? (mask | bit_val) : (mask & ~bit_val);
                        UndoCommand cmd;
                        cmd.kind = UndoKind::Visibility;
                        cmd.target_index = idx;
                        cmd.old_flag = (world->edit_flags[idx] & core::EDIT_HIDDEN) != 0;
                        cmd.new_flag = cmd.old_flag;
                        cmd.old_mask = mask;
                        cmd.new_mask = new_mask;
                        std::snprintf(cmd.label, sizeof cmd.label, "Event Mask #%u", idx);
                        world->set_visibility_mask(idx, new_mask);
                        st.undo.push(cmd);
                        st.dirty = true;
                        mask = new_mask;
                    }
                }
            }

            // Collision / Overlap Stats
            ImGui::Separator();
            ImGui::TextColored(col_hex(kColAccent), "COLLISION / OVERLAP");
            if (st.last_overlap.obj_index == idx) {
                ImGui::Text("SCOL Triangles:  %u", st.last_overlap.collision_tri_count);
                ImGui::Text("SOBL Barriers:   %u", st.last_overlap.barrier_count);
                ImGui::Text("Similar Objects: %u", st.last_overlap.similar_count);
            } else {
                ImGui::TextColored(col_hex(kColTextDim), "Click Refresh Overlap to query XZ grid.");
            }
        } else {
            ImGui::TextColored(col_hex(kColTextDim), "Select an object in Explorer Tree.");
        }

        // SOBL Barrier Height Controls (always accessible)
        ImGui::Separator();
        ImGui::TextColored(col_hex(kColAccent), "SOBL BARRIERS (%zu)", st.barrier_heights.size());
        ImGui::SetNextItemWidth(100.f);
        ImGui::DragFloat("Clamp Limit (m)", &st.sky_wall_clamp_m, 0.25f, 0.5f, 50.f, "%.1f m");
        if (ImGui::Button("Clamp Sky-Walls", ImVec2(145.f, 0.f))) {
            clamp_sky_walls(st.sky_wall_clamp_m);
        }
        ImGui::SameLine();
        if (ImGui::Button("Flatten All Barriers", ImVec2(-1.f, 0.f))) {
            flatten_all_barriers();
        }
        if (ImGui::Button("Tallest Barriers Report", ImVec2(-1.f, 0.f))) {
            log_tallest_barriers();
            st.bottom_drawer_open = true;
            st.bottom_tab = 0;
        }
    }
    ImGui::End();
}

// ------------------------------------------------------------------ Region 5: Bottom Drawer (24px / 210px)
void draw_bottom_drawer(float w, float h, core::TrackWorld* world) {
    EditorState& st = state();
    const float bh = st.bottom_drawer_open ? 210.f : 24.f;
    ImGui::SetNextWindowPos(ImVec2(0.f, h - bh));
    ImGui::SetNextWindowSize(ImVec2(w, bh));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.f, 3.f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg));
    if (ImGui::Begin("##EodBottomDrawer", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());
        if (ImGui::SmallButton(st.bottom_drawer_open ? "v Console" : "^ Console")) {
            st.bottom_drawer_open = !st.bottom_drawer_open;
        }
        ImGui::SameLine();
        if (!st.bottom_drawer_open) {
            if (st.log_count > 0) {
                const std::size_t last = (st.log_head + EditorState::kLogCapacity - 1) % EditorState::kLogCapacity;
                ImGui::TextColored(col_hex(kColTextDim), "%s", st.logs[last].text);
            } else {
                ImGui::TextColored(col_hex(kColTextDim), "Ready.");
            }
        } else {
            if (ImGui::BeginTabBar("##BottomTabs")) {
                if (ImGui::BeginTabItem("Output Log")) {
                    st.bottom_tab = 0;
                    ImGui::BeginChild("##LogScroll", ImVec2(0.f, 0.f), false);
                    ImGui::SetWindowFontScale(ui_font_scale());
                    const std::size_t start = (st.log_head + EditorState::kLogCapacity - st.log_count) %
                                              EditorState::kLogCapacity;
                    for (std::size_t i = 0; i < st.log_count; ++i) {
                        const LogEntry& e = st.logs[(start + i) % EditorState::kLogCapacity];
                        const ImVec4 c = e.level == 2 ? col_hex(0xFF6B6Bu)
                                       : e.level == 1 ? col_hex(0xFFCC66u)
                                                      : col_hex(kColText);
                        ImGui::TextColored(c, "[%6.1fs] %s", e.time_sec, e.text);
                    }
                    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 8.f) ImGui::SetScrollHereY(1.0f);
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Undo History")) {
                    st.bottom_tab = 1;
                    ImGui::BeginChild("##UndoScroll", ImVec2(0.f, 0.f), false);
                    ImGui::SetWindowFontScale(ui_font_scale());
                    if (st.undo.count() == 0) {
                        ImGui::TextColored(col_hex(kColTextDim), "No edits recorded.");
                    } else {
                        for (std::size_t i = 0; i < st.undo.count(); ++i) {
                            const bool applied = i < st.undo.cursor();
                            const bool current = (i + 1) == st.undo.cursor();
                            ImGui::TextColored(current ? col_hex(kColAccent)
                                                       : (applied ? col_hex(kColText) : col_hex(kColTextDim)),
                                               "%s %zu. %s", current ? ">" : " ", i + 1, st.undo.entry(i).label);
                        }
                    }
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("F3 Profiler")) {
                    st.bottom_tab = 2;
                    auto* pa = engine::persistent_arena();
                    auto* fa = engine::frame_arena();
                    auto* js = engine::jobs();
                    ImGui::Text("PersistentArena: %.2f MB used / %.2f MB high-water",
                                pa ? double(pa->used()) / (1024.0 * 1024.0) : 0.0,
                                pa ? double(pa->high_water()) / (1024.0 * 1024.0) : 0.0);
                    ImGui::Text("FrameArena:      %.1f KB current / %.1f KB high-water",
                                fa ? double(fa->current().used()) / 1024.0 : 0.0,
                                fa ? double(fa->current().high_water()) / 1024.0 : 0.0);
                    ImGui::Text("JobSystem:       %u foreground + %u background workers (fallbacks: %llu)",
                                js ? js->worker_count() : 0u, js ? js->background_count() : 0u,
                                js ? static_cast<unsigned long long>(js->inline_fallbacks()) : 0ull);
                    ImGui::Text("Active Track:    %s (%u objs, %zu tris, %zu barriers)",
                                (world && world->loaded()) ? st.active_track_stem.c_str() : "None",
                                (world && world->loaded()) ? world->object_count() : 0u,
                                (world && world->loaded()) ? world->collision_tris.size() : 0u,
                                (world && world->loaded()) ? world->barriers.size() : 0u);
#ifdef EOD_TRACY
                    ImGui::TextColored(col_hex(kColPlayGreen), "Tracy Profiler:  ENABLED");
#else
                    ImGui::TextColored(col_hex(kColTextDim), "Tracy Profiler:  Disabled (build with -DEOD_TRACY=ON)");
#endif
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
        }
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Floating 1-9 Hotbar
void draw_floating_hotbar(float w, float h) {
    EditorState& st = state();
    const float bh = st.bottom_drawer_open ? 210.f : 24.f;
    constexpr float kSlotW = 78.f;
    constexpr float kGap = 4.f;
    const float total_w = 9.f * kSlotW + 8.f * kGap + 12.f;
    const float bar_h = 34.f;
    ImGui::SetNextWindowPos(ImVec2((w - total_w) * 0.5f, h - bh - bar_h - 10.f));
    ImGui::SetNextWindowSize(ImVec2(total_w, bar_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.f, 4.f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg, 0.92f));
    if (ImGui::Begin("##EodHotbar", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());
        for (int i = 0; i < 9; ++i) {
            if (i > 0) ImGui::SameLine(0.f, kGap);
            const bool active = (st.active_hotbar_slot == i);
            if (active) {
                ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccentHover));
            }
            char lbl[32];
            std::snprintf(lbl, sizeof lbl, "%d %s", i + 1, kHotbarLabels[i]);
            if (ImGui::Button(lbl, ImVec2(kSlotW, 24.f))) {
                st.active_hotbar_slot = i;
                st.tool = EditorTool::Place;
            }
            if (active) ImGui::PopStyleColor(2);
        }
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ PIE Banner
void draw_pie_banner(float w) {
    const float bw = 420.f;
    ImGui::SetNextWindowPos(ImVec2((w - bw) * 0.5f, 10.f));
    ImGui::SetNextWindowSize(ImVec2(bw, 36.f));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg, 0.92f));
    ImGui::PushStyleColor(ImGuiCol_Border, col_hex(kColPlayGreen));
    if (ImGui::Begin("##EodPieBanner", nullptr, flags)) {
        ImGui::SetWindowFontScale(ui_font_scale());
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(col_hex(kColPlayGreen), "PIE LIVE");
        ImGui::SameLine();
        ImGui::Text("Press F5 or Esc to Return to Editor");
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
        if (ImGui::SmallButton("Stop")) {
            exit_pie();
        }
        ImGui::PopStyleColor();
    }
    ImGui::End();
    ImGui::PopStyleColor(2);
}

}  // namespace

// ------------------------------------------------------------------ Public API
bool is_open() { return state().mode != EditorMode::Closed; }

bool captures_input() {
    const EditorMode m = state().mode;
    return m == EditorMode::HomeHub || m == EditorMode::Editing;
}

bool is_in_pie() { return state().mode == EditorMode::PlayInEditor; }

void toggle() {
    EditorState& st = state();
    if (st.mode == EditorMode::Closed) {
        open_home();
    } else {
        if (st.pie.active) exit_pie();
        st.mode = EditorMode::Closed;
    }
}

void open_home() {
    EditorState& st = state();
    if (st.pie.active) exit_pie();
    scan_catalogs();
    st.mode = EditorMode::HomeHub;
}

void draw_overlay(float width, float height) {
    EOD_ZONE("eod::editor::draw_overlay");
    EditorState& st = state();
    if (st.mode == EditorMode::Closed) return;

    const ImGuiIO& io = ImGui::GetIO();
    const float dt = io.DeltaTime > 0.f ? io.DeltaTime : (1.f / 60.f);
    st.frame_ms_smoothed = st.frame_ms_smoothed * 0.9f + (dt * 1000.f) * 0.1f;
    st.fps_smoothed = st.frame_ms_smoothed > 0.01f ? (1000.f / st.frame_ms_smoothed) : 60.f;

    ScopedWreckfestTheme theme;

    if (st.mode == EditorMode::HomeHub) {
        draw_home_hub(width, height);
        return;
    }

    if (st.mode == EditorMode::PlayInEditor) {
        draw_pie_banner(width);
        return;
    }

    // Active Editing Shell
    tick_autosave();
    core::TrackWorld* world = sync_active_world();
    draw_top_menu_bar(width, world);
    draw_top_toolbar(width, world);

    const float top_y = 58.f;
    const float bottom_h = st.bottom_drawer_open ? 210.f : 24.f;
    const float drawer_h = std::max(120.f, height - top_y - bottom_h);

    if (!st.drawers_collapsed) {
        draw_left_explorer(top_y, drawer_h, world);
        draw_right_inspector(width, top_y, drawer_h, world);
    }
    draw_bottom_drawer(width, height, world);
    draw_floating_hotbar(width, height);
}

bool handle_key(int sdl_key, bool ctrl, bool shift) {
    EditorState& st = state();

    // F10 (VK 0x79) toggles World Editor from anywhere
    if (sdl_key == 0x79) {
        toggle();
        return true;
    }

    if (st.mode == EditorMode::Closed) return false;

    // F5 (VK 0x74) toggles in-process PIE
    if (sdl_key == 0x74) {
        if (st.mode == EditorMode::PlayInEditor) {
            exit_pie();
        } else if (st.mode == EditorMode::Editing) {
            const PieLaunchMode pm = (ctrl && shift) ? PieLaunchMode::FromCamera
                                   : shift           ? PieLaunchMode::Event
                                                     : PieLaunchMode::FreeRoam;
            enter_pie(pm);
        }
        return true;
    }

    // Esc (VK 0x1B) exits PIE back to Editor, or closes HomeHub
    if (sdl_key == 0x1B) {
        if (st.mode == EditorMode::PlayInEditor) {
            exit_pie();
            return true;
        }
        if (st.mode == EditorMode::HomeHub) {
            st.mode = EditorMode::Closed;
            return true;
        }
        return true;
    }

    // In PIE, let all other keys pass through to the driving simulation
    if (st.mode == EditorMode::PlayInEditor) return false;

    // Don't hijack single-letter shortcuts while typing inside an ImGui text input
    const bool typing = ImGui::GetCurrentContext() && ImGui::GetIO().WantTextInput;

    // Tab (VK 0x09) collapses side drawers in Editing mode
    if (sdl_key == 0x09 && st.mode == EditorMode::Editing && !typing) {
        st.drawers_collapsed = !st.drawers_collapsed;
        return true;
    }

    // F3 (VK 0x72) toggles Profiler tab in bottom drawer
    if (sdl_key == 0x72 && st.mode == EditorMode::Editing) {
        st.bottom_drawer_open = true;
        st.bottom_tab = 2;
        st.show_profiler_hud = !st.show_profiler_hud;
        return true;
    }

    if (st.mode != EditorMode::Editing) return true;

    // Ctrl shortcuts
    if (ctrl) {
        core::TrackWorld* world = sync_active_world();
        if (sdl_key == 'Z') {
            std::string lbl;
            if (shift) {
                if (st.undo.redo(world, st.barrier_heights, lbl)) log_msg(0, "Redo: %s", lbl.c_str());
            } else {
                if (st.undo.undo(world, st.barrier_heights, lbl)) log_msg(0, "Undo: %s", lbl.c_str());
            }
            return true;
        }
        if (sdl_key == 'Y') {
            std::string lbl;
            if (st.undo.redo(world, st.barrier_heights, lbl)) log_msg(0, "Redo: %s", lbl.c_str());
            return true;
        }
        if (sdl_key == 'S') {
            save_project_json(default_autosave_path());
            return true;
        }
        if (sdl_key == 'G') {
            snap_selected_to_ground();
            return true;
        }
    }

    if (typing) return true;

    // Tool & hotbar shortcuts
    switch (sdl_key) {
        case 'G': st.tool = EditorTool::Move; return true;
        case 'R': st.tool = EditorTool::Rotate; return true;
        case 'T': st.tool = EditorTool::Scale; return true;
        case 'P': st.tool = EditorTool::Place; return true;
        case 'B': st.tool = EditorTool::Scatter; return true;
        case 0x23: snap_selected_to_ground(); return true;  // End
        default: break;
    }
    if (sdl_key >= '1' && sdl_key <= '9') {
        st.active_hotbar_slot = sdl_key - '1';
        st.tool = EditorTool::Place;
        return true;
    }
    return true;
}

}  // namespace eod::editor
