// Native C++20 In-Engine World Editor UI (Wreckfest 2 flat dark charcoal + orange theme).
#include "editor/editor_ui.h"
#include "editor/editor_mcp_bridge.h"
#include "editor/editor_state.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <utility>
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

constexpr std::uint32_t kColStudioBg = 0x12151Bu;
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

// ------------------------------------------------------------------ 3D Math Helpers
inline core::Vec3 v_add(core::Vec3 a, core::Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline core::Vec3 v_sub(core::Vec3 a, core::Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline core::Vec3 v_mul(core::Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float v_dot(core::Vec3 a, core::Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline core::Vec3 v_cross(core::Vec3 a, core::Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float v_len_sq(core::Vec3 a) { return v_dot(a, a); }
inline core::Vec3 v_norm(core::Vec3 a) {
    const float l = std::sqrt(v_len_sq(a));
    return l > 1e-6f ? core::Vec3{a.x / l, a.y / l, a.z / l} : core::Vec3{0.f, 0.f, 1.f};
}

// ------------------------------------------------------------------ HiDPI Wreckfest Theme
struct ScopedWreckfestTheme {
    float prev_font_scale_ = 1.0f;

    explicit ScopedWreckfestTheme(float s) {
        ImGuiIO& io = ImGui::GetIO();
        prev_font_scale_ = io.FontGlobalScale;
        io.FontGlobalScale = (16.5f * s) / std::max(1.0f, ImGui::GetFontSize());

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 2.f * s);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.f * s);
        ImGui::PushStyleVar(ImGuiStyleVar_TabRounding, 2.f * s);
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 2.f * s);
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 14.f * s);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 10.f * s);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, std::max(1.f, std::round(1.f * s)));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, std::max(1.f, std::round(1.f * s)));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f * s, 6.f * s));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.f * s, 3.f * s));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.f * s, 4.f * s));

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
        ImGui::PopStyleVar(12);
        ImGui::GetIO().FontGlobalScale = prev_font_scale_;
    }
};

// Wreckfest-style RGB Vec3Editor with scaled red/green/blue left axis strips.
bool draw_vec3_editor(const char* label, const char* id_suffix, core::Vec3& v, float speed,
                      const char* fmt, float s, bool& started_drag, bool& finished_drag) {
    bool changed = false;
    started_drag = false;
    finished_drag = false;

    ImGui::PushID(id_suffix);
    ImGui::TextColored(col_hex(kColTextDim), "%s", label);
    const float avail = ImGui::GetContentRegionAvail().x;
    const float gap = 6.f * s;
    const float item_w = std::max(54.f * s, (avail - 2.f * gap) / 3.f);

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
        if (i > 0) ImGui::SameLine(0.f, gap);
        const ImVec2 p0 = ImGui::GetCursorScreenPos();
        ImGui::SetNextItemWidth(item_w);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(9.f * s, 3.f * s));
        if (ImGui::DragFloat(axes[i].id, axes[i].ptr, speed, 0.f, 0.f, fmt)) {
            changed = true;
        }
        if (ImGui::IsItemActivated()) started_drag = true;
        if (ImGui::IsItemDeactivatedAfterEdit()) finished_drag = true;
        ImGui::PopStyleVar();
        const ImVec2 p1 = ImGui::GetItemRectMax();
        ImGui::GetWindowDrawList()->AddRectFilled(p0, ImVec2(p0.x + 3.f * s, p1.y), col_u32(axes[i].col));
    }
    ImGui::PopID();
    return changed;
}

// ------------------------------------------------------------------ Live 3D Perspective Viewport
void draw_3d_viewport(float vx0, float vy0, float vx1, float vy1, float s, float dt, core::TrackWorld* world) {
    EOD_ZONE("eod::editor::draw_3d_viewport");
    if (vx1 <= vx0 + 16.f || vy1 <= vy0 + 16.f) return;

    EditorState& st = state();
    const ImGuiIO& io = ImGui::GetIO();

    constexpr float kDeg2Rad = 3.14159265358979323846f / 180.f;
    constexpr float kNear = 0.5f;

    auto compute_basis = [&]() {
        const float yaw = st.camera.yaw_deg * kDeg2Rad;
        const float pitch = std::clamp(st.camera.pitch_deg, -85.f, 85.f) * kDeg2Rad;
        const float cp = std::cos(pitch);
        const core::Vec3 fwd = {std::sin(yaw) * cp, std::sin(pitch), std::cos(yaw) * cp};
        const core::Vec3 right = v_norm(v_cross({0.f, 1.f, 0.f}, fwd));
        const core::Vec3 up = v_cross(fwd, right);
        return std::array<core::Vec3, 3>{fwd, right, up};
    };

    const float vw = vx1 - vx0;
    const float vh = vy1 - vy0;
    const float cx = vx0 + vw * 0.5f;
    const float cy = vy0 + vh * 0.5f;
    const float focal_y = (vh * 0.5f) / std::tan(65.f * 0.5f * kDeg2Rad);

    // ---- Interactive Camera & Picking
    const bool in_vp = (io.MousePos.x >= vx0 && io.MousePos.x <= vx1 && io.MousePos.y >= vy0 && io.MousePos.y <= vy1);
    const bool vp_hover = in_vp && !io.WantCaptureMouse;

    if (vp_hover && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        st.viewport_rmb_dragging = true;
    }
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
        st.viewport_rmb_dragging = false;
    }

    if (vp_hover && ImGui::IsMouseClicked(ImGuiMouseButton_Middle)) {
        st.viewport_mmb_dragging = true;
    }
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Middle)) {
        st.viewport_mmb_dragging = false;
    }

    // RMB drag: mouselook yaw/pitch
    if (st.viewport_rmb_dragging) {
        st.camera.yaw_deg += io.MouseDelta.x * 0.22f;
        st.camera.pitch_deg = std::clamp(st.camera.pitch_deg - io.MouseDelta.y * 0.22f, -85.f, 85.f);
    }

    auto basis = compute_basis();
    core::Vec3 fwd = basis[0];
    core::Vec3 right = basis[1];
    core::Vec3 cam_up = basis[2];

    // MMB drag: pan camera in screen plane
    if (st.viewport_mmb_dragging) {
        const float pan_speed = 0.0028f * std::max(15.f, st.camera.fly_speed) / std::max(1.f, s);
        st.camera.pos = v_sub(st.camera.pos, v_mul(right, io.MouseDelta.x * pan_speed));
        st.camera.pos = v_add(st.camera.pos, v_mul(cam_up, io.MouseDelta.y * pan_speed));
    }

    // Mouse wheel: dolly forward/back
    if (vp_hover && std::fabs(io.MouseWheel) > 0.001f) {
        const float boost = io.KeyShift ? 2.8f : 1.0f;
        st.camera.pos = v_add(st.camera.pos, v_mul(fwd, io.MouseWheel * st.camera.fly_speed * 0.35f * boost));
    }

    // WASD / QE fly camera
    if (st.viewport_rmb_dragging || (vp_hover && !io.WantTextInput)) {
        const float boost = io.KeyShift ? 2.8f : 1.0f;
        const float step = st.camera.fly_speed * boost * dt;
        if (ImGui::IsKeyDown(ImGuiKey_W)) st.camera.pos = v_add(st.camera.pos, v_mul(fwd, step));
        if (ImGui::IsKeyDown(ImGuiKey_S) && !io.KeyCtrl) st.camera.pos = v_sub(st.camera.pos, v_mul(fwd, step));
        if (ImGui::IsKeyDown(ImGuiKey_D)) st.camera.pos = v_add(st.camera.pos, v_mul(right, step));
        if (ImGui::IsKeyDown(ImGuiKey_A)) st.camera.pos = v_sub(st.camera.pos, v_mul(right, step));
        if (ImGui::IsKeyDown(ImGuiKey_E)) st.camera.pos.y += step;
        if (ImGui::IsKeyDown(ImGuiKey_Q)) st.camera.pos.y -= step;
    }

    // Helper: raycast cursor to world ground (TrackWorld BVH or Y=0 plane fallback)
    auto raycast_ground = [&](float mx, float my, core::Vec3& out_pt) -> bool {
        const float rx = (mx - cx) / focal_y;
        const float ry = (cy - my) / focal_y;
        const core::Vec3 ray_dir = v_norm(v_add(v_add(fwd, v_mul(right, rx)), v_mul(cam_up, ry)));
        core::RayHit hit;
        if (pick_object_at_ray(st.camera.pos, ray_dir, 8000.f, hit) && hit.index != assets::kInvalid) {
            out_pt = v_add(st.camera.pos, v_mul(ray_dir, hit.t));
            return true;
        }
        if (std::fabs(ray_dir.y) > 1e-4f) {
            const float t = (0.f - st.camera.pos.y) / ray_dir.y;
            if (t > 0.5f && t < 12000.f) {
                out_pt = v_add(st.camera.pos, v_mul(ray_dir, t));
                const auto gy = query_ground_height(out_pt.x, out_pt.z);
                if (gy) out_pt.y = *gy;
                return true;
            }
        }
        return false;
    };

    // Continuous LMB brush painting for Terrain Sculpt/Paint in Open-World mode
    if (st.open_world.active && st.tool == EditorTool::Terrain && vp_hover &&
        ImGui::IsMouseDown(ImGuiMouseButton_Left) && !st.viewport_rmb_dragging) {
        core::Vec3 hit_pt{};
        if (raycast_ground(io.MousePos.x, io.MousePos.y, hit_pt)) {
            const float step_str = st.open_world.brush_strength * std::clamp(dt * 8.f, 0.05f, 1.5f);
            st.open_world.terrain.apply_brush(st.open_world.terrain_brush, hit_pt.x, hit_pt.z,
                                              st.open_world.brush_radius_m, step_str,
                                              st.open_world.flatten_target_y, st.open_world.paint_surface_id);
            st.open_world.dirty = true;
        }
    }

    // LMB click (non-drag): raycast pick object or execute active Open-World creation tool
    if (vp_hover && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        st.viewport_lmb_down = true;
        st.viewport_lmb_down_x = io.MousePos.x;
        st.viewport_lmb_down_y = io.MousePos.y;
    }
    if (st.viewport_lmb_down && ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
        st.viewport_lmb_down = false;
        const float dx = io.MousePos.x - st.viewport_lmb_down_x;
        const float dy = io.MousePos.y - st.viewport_lmb_down_y;
        if (vp_hover && (dx * dx + dy * dy) <= (6.f * s) * (6.f * s)) {
            core::Vec3 ground_pt{};
            const bool got_ground = raycast_ground(io.MousePos.x, io.MousePos.y, ground_pt);
            if (st.open_world.active && got_ground && st.tool == EditorTool::Road) {
                auto& ow = st.open_world;
                if (ow.selected_highway < 0 || ow.selected_highway >= int(ow.highways.size())) {
                    OwHighwaySpline sp;
                    sp.name = "ROAD_SPLINE_" + std::to_string(ow.highways.size() + 1);
                    ow.highways.push_back(std::move(sp));
                    ow.selected_highway = int(ow.highways.size()) - 1;
                }
                core::Vec3 pt_pos = ground_pt;
                float pt_w = 26.f;
                std::string snap_lbl;
                if (find_nearest_portal_snap(ow, ground_pt.x, ground_pt.z, 32.f, pt_pos, pt_w, snap_lbl)) {
                    log_msg(0, "Road Spline magnet-snapped to %s (seam < 2 cm PASS)", snap_lbl.c_str());
                }
                ow.highways[ow.selected_highway].points.push_back({pt_pos, pt_w, 0.f});
                ow.selected_spline_pt = int(ow.highways[ow.selected_highway].points.size()) - 1;
                ow.dirty = true;
                refresh_open_world_diagnostics(ow);
            } else if (st.open_world.active && got_ground && st.tool == EditorTool::Place) {
                static constexpr const char* kCats[] = {
                    "barriers", "haybales", "tires", "barrels", "trees", "barns", "trailers", "billboards", "ramps"};
                static constexpr const char* kCls[] = {"solid", "smashable", "visual_only"};
                OwCustomProp p;
                p.category = kCats[std::clamp(st.open_world.prop_category_idx, 0, 8)];
                p.collision_class = kCls[std::clamp(st.open_world.prop_collision_idx, 0, 2)];
                p.pos = {ground_pt.x, ground_pt.y - 0.15f, ground_pt.z};
                p.ground_snap = true;
                st.open_world.custom_props.push_back(std::move(p));
                st.open_world.selected_prop = int(st.open_world.custom_props.size()) - 1;
                st.open_world.dirty = true;
            } else if (st.open_world.active && got_ground && st.tool == EditorTool::Scatter) {
                const int n_added = scatter_props_at(st.open_world, ground_pt.x, ground_pt.z);
                log_msg(0, "Scatter brush placed %d props (road exclusion %s)",
                        n_added, st.open_world.scatter_exclude_roads ? "ON" : "OFF");
            } else if (st.open_world.active && got_ground && st.tool == EditorTool::Arena) {
                OwAmbientArena ar;
                ar.name = "ARENA_" + std::to_string(st.open_world.ambient_arenas.size() + 1);
                ar.center = ground_pt;
                st.open_world.ambient_arenas.push_back(std::move(ar));
                st.open_world.selected_arena = int(st.open_world.ambient_arenas.size()) - 1;
                st.open_world.dirty = true;
                log_msg(0, "Placed Ambient Venue Arena at (%.1f, %.1f, %.1f)", ground_pt.x, ground_pt.y, ground_pt.z);
            } else if (st.open_world.active && got_ground && st.tool == EditorTool::AiNodes) {
                OwCustomAiNode node;
                node.pos = ground_pt;
                const int new_idx = int(st.open_world.custom_ai_nodes.size());
                if (st.open_world.selected_ai_node >= 0 &&
                    st.open_world.selected_ai_node < int(st.open_world.custom_ai_nodes.size())) {
                    st.open_world.custom_ai_nodes[st.open_world.selected_ai_node].links.push_back(new_idx);
                }
                st.open_world.custom_ai_nodes.push_back(std::move(node));
                st.open_world.selected_ai_node = new_idx;
                st.open_world.dirty = true;
            } else if (st.open_world.active && got_ground && st.tool == EditorTool::Cutout) {
                if (st.open_world.selected_region >= 0 &&
                    st.open_world.selected_region < int(st.open_world.regions.size())) {
                    OwCutoutVolume cv;
                    cv.center = ground_pt;
                    st.open_world.regions[st.open_world.selected_region].cutouts.push_back(cv);
                    st.open_world.selected_cutout =
                        int(st.open_world.regions[st.open_world.selected_region].cutouts.size()) - 1;
                    st.open_world.dirty = true;
                }
            } else if (st.tool != EditorTool::Terrain) {
                const float rx = (io.MousePos.x - cx) / focal_y;
                const float ry = (cy - io.MousePos.y) / focal_y;
                const core::Vec3 ray_dir = v_norm(v_add(v_add(fwd, v_mul(right, rx)), v_mul(cam_up, ry)));
                core::RayHit hit;
                if (pick_object_at_ray(st.camera.pos, ray_dir, 5000.f, hit) && hit.index != assets::kInvalid) {
                    st.selected_object = hit.index;
                    refresh_selected_overlap();
                }
            }
        }
    }

    // Recompute basis after input updates
    basis = compute_basis();
    fwd = basis[0];
    right = basis[1];
    cam_up = basis[2];
    const core::Vec3 cam_pos = st.camera.pos;

    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    dl->PushClipRect(ImVec2(vx0, vy0), ImVec2(vx1, vy1), true);

    // Subtle dark studio gradient backdrop inside the 3D viewport
    dl->AddRectFilledMultiColor(ImVec2(vx0, vy0), ImVec2(vx1, vy1),
                                col_u32(0x161A22u, 255), col_u32(0x161A22u, 255),
                                col_u32(0x0E1117u, 255), col_u32(0x0E1117u, 255));

    auto project_3d = [&](core::Vec3 p, ImVec2& out) -> bool {
        const core::Vec3 d = v_sub(p, cam_pos);
        const float zc = v_dot(d, fwd);
        if (zc <= kNear) return false;
        const float xc = v_dot(d, right);
        const float yc = v_dot(d, cam_up);
        out.x = cx + (xc / zc) * focal_y;
        out.y = cy - (yc / zc) * focal_y;
        return true;
    };

    auto draw_3d_line = [&](core::Vec3 a, core::Vec3 b, ImU32 col, float thickness) {
        const core::Vec3 da = v_sub(a, cam_pos);
        const core::Vec3 db = v_sub(b, cam_pos);
        const float za = v_dot(da, fwd);
        const float zb = v_dot(db, fwd);
        if (za <= kNear && zb <= kNear) return;
        if (za <= kNear) {
            const float t = (kNear - za) / (zb - za);
            a = v_add(a, v_mul(v_sub(b, a), t));
        } else if (zb <= kNear) {
            const float t = (kNear - zb) / (za - zb);
            b = v_add(b, v_mul(v_sub(a, b), t));
        }
        ImVec2 sa, sb;
        if (project_3d(a, sa) && project_3d(b, sb)) {
            dl->AddLine(sa, sb, col, thickness);
        }
    };

    auto draw_aabb_wire = [&](const assets::Aabb& box, ImU32 col, float thickness) {
        const float x0 = box.min[0], y0 = box.min[1], z0 = box.min[2];
        const float x1 = box.max[0], y1 = box.max[1], z1 = box.max[2];
        const core::Vec3 c000{x0, y0, z0}, c100{x1, y0, z0}, c101{x1, y0, z1}, c001{x0, y0, z1};
        const core::Vec3 c010{x0, y1, z0}, c110{x1, y1, z0}, c111{x1, y1, z1}, c011{x0, y1, z1};
        draw_3d_line(c000, c100, col, thickness);
        draw_3d_line(c100, c101, col, thickness);
        draw_3d_line(c101, c001, col, thickness);
        draw_3d_line(c001, c000, col, thickness);
        draw_3d_line(c010, c110, col, thickness);
        draw_3d_line(c110, c111, col, thickness);
        draw_3d_line(c111, c011, col, thickness);
        draw_3d_line(c011, c010, col, thickness);
        draw_3d_line(c000, c010, col, thickness);
        draw_3d_line(c100, c110, col, thickness);
        draw_3d_line(c101, c111, col, thickness);
        draw_3d_line(c001, c011, col, thickness);
    };

    // 1. Subtle 3D ground grid (-250m..250m, 25m spacing) at y = 0
    const ImU32 grid_col = col_u32(0x232A36u, 150);
    const ImU32 axis_x_col = col_u32(0x522A2Eu, 190);
    const ImU32 axis_z_col = col_u32(0x263E5Au, 190);
    for (int g = -250; g <= 250; g += 25) {
        const float fg = float(g);
        draw_3d_line({fg, 0.f, -250.f}, {fg, 0.f, 250.f}, (g == 0) ? axis_z_col : grid_col,
                     (g == 0 ? 1.5f : 1.0f) * s);
        draw_3d_line({-250.f, 0.f, fg}, {250.f, 0.f, fg}, (g == 0) ? axis_x_col : grid_col,
                     (g == 0 ? 1.5f : 1.0f) * s);
    }

    if (world && world->loaded()) {
        // 2. Track objects (capped to 600 closest for 120 FPS)
        if (st.layer_show_props && world->object_count() > 0) {
            static std::vector<std::pair<float, std::uint32_t>> nearest;
            nearest.clear();
            const std::uint32_t obj_n = world->object_count();
            nearest.reserve(obj_n);
            for (std::uint32_t i = 0; i < obj_n; ++i) {
                if (!world->object_alive(i)) continue;
                if (i == st.selected_object) continue;
                const core::Vec3 p = world->positions[i];
                const float d2 = v_len_sq(v_sub(p, cam_pos));
                nearest.emplace_back(d2, i);
            }
            constexpr std::size_t kMaxDrawObjects = 600;
            const std::size_t draw_n = std::min(kMaxDrawObjects, nearest.size());
            if (nearest.size() > draw_n) {
                std::nth_element(nearest.begin(), nearest.begin() + std::ptrdiff_t(draw_n), nearest.end(),
                                 [](const auto& a, const auto& b) { return a.first < b.first; });
            }
            const ImU32 obj_col = col_u32(0x5A6A82u, 110);
            const ImU32 multi_col = col_u32(0x38BDF8u, 210);
            for (std::size_t k = 0; k < draw_n; ++k) {
                const std::uint32_t idx = nearest[k].second;
                bool is_multi = false;
                if (!st.multi_selection.empty()) {
                    is_multi = std::find(st.multi_selection.begin(), st.multi_selection.end(), idx) !=
                               st.multi_selection.end();
                }
                draw_aabb_wire(world->world_aabbs[idx], is_multi ? multi_col : obj_col,
                               (is_multi ? 1.5f : 1.0f) * s);
            }
        }

        // 3. SOBL collision barriers colored by height
        if (st.layer_show_barriers && !world->barriers.empty()) {
            const std::size_t bn = world->barriers.size();
            for (std::size_t i = 0; i < bn; ++i) {
                const auto& b = world->barriers[i];
                const float h = (i < st.barrier_heights.size()) ? st.barrier_heights[i] : b.height;
                const std::uint32_t rgb = (h >= 10.f) ? 0xEF4444u
                                        : (h >= 3.f)  ? 0xF97316u
                                        : (h >= 0.1f) ? 0xEAB308u
                                                      : 0x2E6F40u;
                const core::Vec3 a0{b.a[0], b.a[1], b.a[2]};
                const core::Vec3 b0{b.b[0], b.b[1], b.b[2]};
                if (h < 0.1f) {
                    draw_3d_line(a0, b0, col_u32(rgb, 190), 1.4f * s);
                } else {
                    const core::Vec3 a1{b.a[0], b.a[1] + h, b.a[2]};
                    const core::Vec3 b1{b.b[0], b.b[1] + h, b.b[2]};
                    ImVec2 sa0, sb0, sb1, sa1;
                    if (project_3d(a0, sa0) && project_3d(b0, sb0) && project_3d(b1, sb1) && project_3d(a1, sa1)) {
                        dl->AddQuadFilled(sa0, sb0, sb1, sa1, col_u32(rgb, 46));
                    }
                    const ImU32 wire = col_u32(rgb, 220);
                    const float thick = 1.35f * s;
                    draw_3d_line(a0, b0, wire, thick);
                    draw_3d_line(a1, b1, wire, thick);
                    draw_3d_line(a0, a1, wire, thick);
                    draw_3d_line(b0, b1, wire, thick);
                }
            }
        }

        // 4. ILIN racing route splines + bright green START marker
        if (st.layer_show_routes) {
            const auto routes = world->file().get<assets::RouteLine>(assets::Section::RouteLines);
            const auto nodes = world->file().get<assets::RouteNode>(assets::Section::RouteNodes);
            bool drew_start = false;
            for (const auto& r : routes) {
                if (r.node_count < 2 || r.first_node + r.node_count > nodes.size()) continue;
                const bool primary = (r.flags & 3u) == 0u;
                const ImU32 rcol = primary ? col_u32(0x22D3EEu, 235) : col_u32(0xFACC15u, 200);
                const float thick = (primary ? 2.2f : 1.5f) * s;
                for (std::uint32_t k = 0; k + 1 < r.node_count; ++k) {
                    const auto& n0 = nodes[r.first_node + k];
                    const auto& n1 = nodes[r.first_node + k + 1];
                    draw_3d_line({n0.pos[0], n0.pos[1] + 0.25f, n0.pos[2]},
                                 {n1.pos[0], n1.pos[1] + 0.25f, n1.pos[2]}, rcol, thick);
                }
                if ((r.flags & 4u) != 0u) {
                    const auto& nf = nodes[r.first_node];
                    const auto& nl = nodes[r.first_node + r.node_count - 1];
                    draw_3d_line({nl.pos[0], nl.pos[1] + 0.25f, nl.pos[2]},
                                 {nf.pos[0], nf.pos[1] + 0.25f, nf.pos[2]}, rcol, thick);
                }
                if (!drew_start && (primary || routes.size() == 1)) {
                    drew_start = true;
                    const auto& n0 = nodes[r.first_node];
                    const core::Vec3 base{n0.pos[0], n0.pos[1], n0.pos[2]};
                    const core::Vec3 top{n0.pos[0], n0.pos[1] + 5.f, n0.pos[2]};
                    draw_3d_line(base, top, col_u32(0x22C55Eu, 255), 2.5f * s);
                    ImVec2 sp;
                    if (project_3d(top, sp)) {
                        const float rad = 8.f * s;
                        dl->AddQuadFilled(ImVec2(sp.x, sp.y - rad), ImVec2(sp.x + rad, sp.y),
                                          ImVec2(sp.x, sp.y + rad), ImVec2(sp.x - rad, sp.y),
                                          col_u32(0x22C55Eu, 245));
                        dl->AddText(ImVec2(sp.x + rad + 4.f * s, sp.y - 7.f * s), col_u32(0x22C55Eu, 255), "START");
                    }
                }
            }
        }

        // 5. Spawn & event markers as colored 3D diamonds
        if (st.layer_show_markers) {
            const auto markers = world->file().get<assets::Marker>(assets::Section::Markers);
            for (const auto& m : markers) {
                const std::uint32_t rgb = m.kind == assets::MarkerKind::RaceGrid      ? 0x22C55Eu
                                        : m.kind == assets::MarkerKind::EventStart    ? 0xF59E0Bu
                                        : m.kind == assets::MarkerKind::BattleRespawn ? 0xEF4444u
                                                                                      : 0x38BDF8u;
                const core::Vec3 base{m.pos[0], m.pos[1], m.pos[2]};
                const core::Vec3 tip{m.pos[0], m.pos[1] + 2.5f, m.pos[2]};
                draw_3d_line(base, tip, col_u32(rgb, 190), 1.5f * s);
                ImVec2 sp;
                if (project_3d(tip, sp)) {
                    const float rad = 5.5f * s;
                    dl->AddQuadFilled(ImVec2(sp.x, sp.y - rad), ImVec2(sp.x + rad, sp.y),
                                      ImVec2(sp.x, sp.y + rad), ImVec2(sp.x - rad, sp.y),
                                      col_u32(rgb, 235));
                    dl->AddQuad(ImVec2(sp.x, sp.y - rad), ImVec2(sp.x + rad, sp.y),
                                ImVec2(sp.x, sp.y + rad), ImVec2(sp.x - rad, sp.y),
                                col_u32(0x111111u, 220), 1.f * s);
                }
            }
        }

        // 6. Selected object's 3D AABB in bright Wreckfest orange + RGB XYZ axis gizmo
        if (st.selected_object < world->object_count() && world->object_alive(st.selected_object)) {
            const std::uint32_t sel = st.selected_object;
            draw_aabb_wire(world->world_aabbs[sel], col_u32(kColAccent, 255), 2.2f * s);

            const core::Vec3 piv = world->positions[sel];
            const float dist = std::sqrt(v_len_sq(v_sub(piv, cam_pos)));
            const float glen = std::clamp(dist * 0.14f, 2.5f, 36.f);
            const core::Vec3 tip_x{piv.x + glen, piv.y, piv.z};
            const core::Vec3 tip_y{piv.x, piv.y + glen, piv.z};
            const core::Vec3 tip_z{piv.x, piv.y, piv.z + glen};
            draw_3d_line(piv, tip_x, col_u32(kColAxisX, 255), 2.8f * s);
            draw_3d_line(piv, tip_y, col_u32(kColAxisY, 255), 2.8f * s);
            draw_3d_line(piv, tip_z, col_u32(kColAxisZ, 255), 2.8f * s);

            ImVec2 sp;
            if (project_3d(tip_x, sp)) dl->AddText(ImVec2(sp.x + 3.f * s, sp.y - 7.f * s), col_u32(kColAxisX), "X");
            if (project_3d(tip_y, sp)) dl->AddText(ImVec2(sp.x + 3.f * s, sp.y - 7.f * s), col_u32(kColAxisY), "Y");
            if (project_3d(tip_z, sp)) dl->AddText(ImVec2(sp.x + 3.f * s, sp.y - 7.f * s), col_u32(kColAxisZ), "Z");
        }
    }

    // 6b. Open-World 3D Overlays (Regions + Overlap Highlight, Portal Sockets, Cutouts, Grade-Colored Road Splines,
    //     Ambient Venue Arenas, Custom Props, AI Graph, and Terrain/Scatter Brush Ring)
    if (st.open_world.active && st.layer_show_open_world) {
        const auto& ow = st.open_world;
        auto draw_circle_3d = [&](core::Vec3 center, float rad, ImU32 col, float thick, int segs = 28) {
            for (int i = 0; i < segs; ++i) {
                const float a0 = float(i) / float(segs) * 6.2831853f;
                const float a1 = float(i + 1) / float(segs) * 6.2831853f;
                draw_3d_line({center.x + std::cos(a0) * rad, center.y, center.z + std::sin(a0) * rad},
                             {center.x + std::cos(a1) * rad, center.y, center.z + std::sin(a1) * rad}, col, thick);
            }
        };

        // Regions & Portal Sockets
        for (int ri = 0; ri < int(ow.regions.size()); ++ri) {
            const auto& r = ow.regions[ri];
            const bool is_sel = (ri == ow.selected_region);
            const ImU32 rcol = r.overlapping ? col_u32(0xEF4444u, 235)
                             : is_sel        ? col_u32(kColAccent, 240)
                                             : col_u32(0x38BDF8u, 150);
            draw_circle_3d({r.translation.x, r.translation.y + 1.5f, r.translation.z},
                           r.approx_radius_m, rcol, (is_sel ? 2.4f : 1.4f) * s, 32);
            ImVec2 lp;
            if (project_3d({r.translation.x, r.translation.y + 18.f, r.translation.z}, lp)) {
                dl->AddText(lp, rcol, r.name.c_str());
            }
            if (r.has_portal) {
                draw_circle_3d({r.portal_pos.x, r.portal_pos.y + 0.8f, r.portal_pos.z},
                               r.portal_width * 0.5f, col_u32(0x22C55Eu, 240), 2.2f * s, 18);
                draw_3d_line({r.portal_pos.x, r.portal_pos.y + 1.f, r.portal_pos.z},
                             {r.portal_pos.x + r.portal_tangent.x * 22.f, r.portal_pos.y + 1.f,
                              r.portal_pos.z + r.portal_tangent.z * 22.f},
                             col_u32(0x22C55Eu, 245), 2.4f * s);
            }
            // Cutout volumes
            for (int ci = 0; ci < int(r.cutouts.size()); ++ci) {
                const auto& cv = r.cutouts[ci];
                const bool csel = (is_sel && ci == ow.selected_cutout);
                assets::Aabb cb{{cv.center.x - cv.half_extents.x, cv.center.y - cv.half_extents.y,
                                 cv.center.z - cv.half_extents.z},
                                {cv.center.x + cv.half_extents.x, cv.center.y + cv.half_extents.y,
                                 cv.center.z + cv.half_extents.z}};
                draw_aabb_wire(cb, csel ? col_u32(0xFACC15u, 255) : col_u32(0xF97316u, 195), (csel ? 2.4f : 1.4f) * s);
            }
        }

        // Road Splines with live Grade % color-coding (Green <6%, Yellow 6-8%, Red >8%)
        for (int hi = 0; hi < int(ow.highways.size()); ++hi) {
            const auto& h = ow.highways[hi];
            const bool hsel = (hi == ow.selected_highway);
            const size_t n = h.points.size();
            const size_t segs = (h.closed && n >= 3) ? n : (n > 0 ? n - 1 : 0);
            for (size_t i = 0; i < segs; ++i) {
                const auto& a = h.points[i].pos;
                const auto& b = h.points[(i + 1) % n].pos;
                const float horiz = std::max(1.f, std::hypot(b.x - a.x, b.z - a.z));
                const float grade_pct = std::abs(b.y - a.y) / horiz * 100.f;
                const ImU32 gcol = grade_pct > 8.f ? col_u32(0xEF4444u, 245)
                                 : grade_pct > 6.f ? col_u32(0xFACC15u, 240)
                                 : hsel            ? col_u32(0x22C55Eu, 250)
                                                   : col_u32(0x34D399u, 190);
                draw_3d_line({a.x, a.y + 1.2f, a.z}, {b.x, b.y + 1.2f, b.z}, gcol, (hsel ? 3.0f : 1.8f) * s);
            }
            for (int pi = 0; pi < int(n); ++pi) {
                ImVec2 sp;
                if (project_3d({h.points[pi].pos.x, h.points[pi].pos.y + 1.5f, h.points[pi].pos.z}, sp)) {
                    const bool psel = hsel && (pi == ow.selected_spline_pt);
                    dl->AddCircleFilled(sp, (psel ? 6.f : 3.5f) * s,
                                        psel ? col_u32(kColAccent, 255) : col_u32(0xFFFFFFu, 220));
                }
            }
        }

        // Placeable Live Ambient Venue Arenas (Figure-8 or Oval preview)
        for (int ai = 0; ai < int(ow.ambient_arenas.size()); ++ai) {
            const auto& ar = ow.ambient_arenas[ai];
            const bool asel = (ai == ow.selected_arena);
            const ImU32 acol = asel ? col_u32(kColAccent, 255) : col_u32(0xF59E0Bu, 220);
            const bool is_fig8 = (ar.event_kind == "figure8_jump");
            const int n_pts = 32;
            for (int k = 0; k < n_pts; ++k) {
                const float t0 = float(k) / float(n_pts) * 6.2831853f;
                const float t1 = float(k + 1) / float(n_pts) * 6.2831853f;
                const core::Vec3 p0{ar.center.x + ar.radius_m * std::cos(t0), ar.center.y + 1.5f,
                                    ar.center.z + (is_fig8 ? ar.radius_m * 0.55f * std::sin(2.f * t0)
                                                           : ar.radius_m * 0.65f * std::sin(t0))};
                const core::Vec3 p1{ar.center.x + ar.radius_m * std::cos(t1), ar.center.y + 1.5f,
                                    ar.center.z + (is_fig8 ? ar.radius_m * 0.55f * std::sin(2.f * t1)
                                                           : ar.radius_m * 0.65f * std::sin(t1))};
                draw_3d_line(p0, p1, acol, (asel ? 2.8f : 1.8f) * s);
            }
            ImVec2 ap;
            if (project_3d({ar.center.x, ar.center.y + 12.f, ar.center.z}, ap)) {
                char abuf[96];
                std::snprintf(abuf, sizeof abuf, "%s (%d cars)", ar.name.c_str(), ar.car_count);
                dl->AddText(ap, acol, abuf);
            }
        }

        // Custom AI Nodes & Links
        if (st.layer_show_ai_graph) {
            for (int ni = 0; ni < int(ow.custom_ai_nodes.size()); ++ni) {
                const auto& nd = ow.custom_ai_nodes[ni];
                for (int dst : nd.links) {
                    if (dst >= 0 && dst < int(ow.custom_ai_nodes.size())) {
                        const auto& b = ow.custom_ai_nodes[dst];
                        draw_3d_line({nd.pos.x, nd.pos.y + 1.4f, nd.pos.z},
                                     {b.pos.x, b.pos.y + 1.4f, b.pos.z}, col_u32(0xA855F7u, 235), 2.2f * s);
                    }
                }
                ImVec2 np;
                if (project_3d({nd.pos.x, nd.pos.y + 1.4f, nd.pos.z}, np)) {
                    dl->AddCircleFilled(np, (ni == ow.selected_ai_node ? 6.f : 4.f) * s, col_u32(0xA855F7u, 250));
                }
            }
        }

        // Live Brush Ring Preview under cursor for Terrain / Scatter tools
        if (vp_hover && (st.tool == EditorTool::Terrain || st.tool == EditorTool::Scatter)) {
            core::Vec3 hp{};
            if (raycast_ground(io.MousePos.x, io.MousePos.y, hp)) {
                const float rad = (st.tool == EditorTool::Terrain) ? ow.brush_radius_m : ow.scatter_radius_m;
                const ImU32 bcol = (st.tool == EditorTool::Terrain) ? col_u32(0x22D3EEu, 240) : col_u32(0x4ADE80u, 240);
                draw_circle_3d({hp.x, hp.y + 0.8f, hp.z}, rad, bcol, 2.2f * s, 28);
            }
        }

        // Dry-run preview highlights (never mutates scene until committed)
        if (ow.dry_run_preview.active) {
            for (const auto& seg : ow.dry_run_preview.highlight_segments) {
                draw_3d_line({seg.first.x, seg.first.y + 2.f, seg.first.z},
                             {seg.second.x, seg.second.y + 2.f, seg.second.z}, col_u32(0x38BDF8u, 255), 3.f * s);
            }
            for (const auto& pt : ow.dry_run_preview.highlight_points) {
                ImVec2 sp;
                if (project_3d({pt.x, pt.y + 2.f, pt.z}, sp)) {
                    dl->AddCircle(sp, 7.f * s, col_u32(0x38BDF8u, 250), 12, 2.f * s);
                }
            }
        }

        // Temporary 3D QA Issue Pins (auto-stripped on .eodmap export)
        for (const auto& pin : ow.issue_pins) {
            if (pin.resolved) continue;
            const ImU32 pcol = (pin.severity == "error") ? col_u32(0xEF4444u, 255)
                             : (pin.severity == "warn")  ? col_u32(0xFACC15u, 250)
                                                         : col_u32(0x38BDF8u, 240);
            const core::Vec3 tip{pin.pos.x, pin.pos.y + 6.f, pin.pos.z};
            draw_3d_line(pin.pos, tip, pcol, 2.2f * s);
            ImVec2 sp;
            if (project_3d(tip, sp)) {
                const float r = 7.f * s;
                dl->AddQuadFilled(ImVec2(sp.x, sp.y - r), ImVec2(sp.x + r, sp.y),
                                  ImVec2(sp.x, sp.y + r), ImVec2(sp.x - r, sp.y), pcol);
                char plbl[96];
                std::snprintf(plbl, sizeof plbl, "#%u [%s]", pin.id, pin.category.c_str());
                dl->AddText(ImVec2(sp.x + r + 3.f * s, sp.y - 7.f * s), pcol, plbl);
            }
        }
    }

    // 7. Top-left viewport HUD pill
    char line1[192];
    if (world && world->loaded()) {
        std::snprintf(line1, sizeof line1, "%s  |  Cam (%.1f, %.1f, %.1f)  |  %u objs · %zu barriers",
                      st.active_track_stem.empty() ? "Track" : st.active_track_stem.c_str(),
                      cam_pos.x, cam_pos.y, cam_pos.z, world->object_count(), world->barriers.size());
    } else {
        std::snprintf(line1, sizeof line1, "%s  |  Cam (%.1f, %.1f, %.1f)  |  Loading track...",
                      st.active_track_stem.empty() ? "No Track" : st.active_track_stem.c_str(),
                      cam_pos.x, cam_pos.y, cam_pos.z);
    }
    const char* line2 = "RMB Look + WASD Fly · Scroll Zoom · Click Select";

    const ImVec2 sz1 = ImGui::CalcTextSize(line1);
    const ImVec2 sz2 = ImGui::CalcTextSize(line2);
    const float pad_x = 12.f * s;
    const float pad_y = 8.f * s;
    const float pill_w = std::min(vw - 24.f * s, std::max(sz1.x, sz2.x) + pad_x * 2.f + 4.f * s);
    const float pill_h = sz1.y + sz2.y + pad_y * 2.f + 4.f * s;
    const ImVec2 p0(vx0 + 12.f * s, vy0 + 12.f * s);
    const ImVec2 p1(p0.x + pill_w, p0.y + pill_h);

    dl->AddRectFilled(p0, p1, col_u32(0x141820u, 224), 4.f * s);
    dl->AddRect(p0, p1, col_u32(0x333C4Du, 230), 4.f * s, 0, std::max(1.f, 1.f * s));
    dl->AddRectFilled(p0, ImVec2(p0.x + 3.5f * s, p1.y), col_u32(kColAccent, 255), 4.f * s, ImDrawFlags_RoundCornersLeft);
    dl->AddText(ImVec2(p0.x + pad_x + 2.f * s, p0.y + pad_y), col_u32(kColText, 255), line1);
    dl->AddText(ImVec2(p0.x + pad_x + 2.f * s, p0.y + pad_y + sz1.y + 4.f * s), col_u32(kColTextDim, 255), line2);

    dl->PopClipRect();
}

// ------------------------------------------------------------------ Home Hub
void draw_home_hub(float w, float h, float s) {
    EOD_ZONE("eod::editor::draw_home_hub");
    EditorState& st = state();
    if (!st.catalog_scanned) scan_catalogs();

    ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
    ImGui::SetNextWindowSize(ImVec2(w, h));
    const ImGuiWindowFlags root_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
    ImGui::Begin("##EodEditorHomeHub", nullptr, root_flags);

    const float rail_w = 240.f * s;
    // Left navigation rail
    ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(kColHeaderBg));
    ImGui::BeginChild("##HubRail", ImVec2(rail_w, h), false);
    ImGui::Dummy(ImVec2(0.f, 14.f * s));
    ImGui::Indent(16.f * s);
    ImGui::TextColored(col_hex(kColAccent), "EOD WORLD EDITOR");
    ImGui::TextColored(col_hex(kColTextDim), "Native C++20 Engine");
    ImGui::Unindent(16.f * s);
    ImGui::Dummy(ImVec2(0.f, 10.f * s));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.f, 8.f * s));

    auto rail_btn = [&](const char* lbl, int nav_id, bool active) {
        if (active) {
            ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColSelection));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColSelection));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColHeaderBg));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(0x282828u));
        }
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.08f, 0.5f));
        const bool clicked = ImGui::Button(lbl, ImVec2(rail_w - 16.f * s, 36.f * s));
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
        if (clicked && nav_id >= 0) st.hub_nav = nav_id;
        return clicked;
    };

    ImGui::Indent(8.f * s);
    rail_btn("Home", 0, st.hub_nav == 0);
    rail_btn("New Project", 1, st.hub_nav == 1);
    rail_btn("My Projects", 2, st.hub_nav == 2);
    ImGui::Dummy(ImVec2(0.f, 10.f * s));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.f, 10.f * s));

    ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColPlayGreen));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColPlayGreenHov));
    if (ImGui::Button("Quick Free Roam", ImVec2(rail_w - 16.f * s, 38.f * s))) {
        const std::string target = st.active_track_stem.empty() ? "ANOKA" : st.active_track_stem;
        open_track_in_editor(target, target);
        enter_pie(PieLaunchMode::FreeRoam);
    }
    ImGui::PopStyleColor(2);

    ImGui::Dummy(ImVec2(0.f, 6.f * s));
    if (ImGui::Button("Refresh Catalog", ImVec2(rail_w - 16.f * s, 34.f * s))) {
        scan_catalogs();
    }

    ImGui::SetCursorPosY(std::max(ImGui::GetCursorPosY() + 16.f * s, h - 56.f * s));
    ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x33221Cu));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccent));
    if (ImGui::Button("BACK TO MENU", ImVec2(rail_w - 16.f * s, 40.f * s))) {
        st.mode = EditorMode::Closed;
    }
    ImGui::PopStyleColor(2);
    ImGui::Unindent(8.f * s);
    ImGui::EndChild();
    ImGui::PopStyleColor();

    // Right main content area
    ImGui::SameLine(0.f, 0.f);
    ImGui::BeginChild("##HubMain", ImVec2(w - rail_w, h), false);
    ImGui::Dummy(ImVec2(0.f, 14.f * s));
    ImGui::Indent(22.f * s);
    const float content_w = std::max(240.f * s, w - rail_w - 44.f * s);

    // Hero Banner
    ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(0x28211Cu));
    ImGui::BeginChild("##HeroBanner", ImVec2(content_w, 134.f * s), true);
    ImGui::TextColored(col_hex(kColAccent), "REDWOOD COUNTY & EOD FORGE WORLD EDITOR");
    ImGui::TextWrapped("Edit single tracks or full multi-track open worlds with 3D road splines, live terrain sculpting & "
                       "surface grip painting, Forge asset scatter brushes, ambient venue arenas, and 1-click Re-Cook & Drive.");
    ImGui::Dummy(ImVec2(0.f, 4.f * s));
    ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccentHover));
    if (ImGui::Button("Open Redwood County (.eodtrack)")) {
        const auto ow_file = engine::cooked_dir().parent_path() / "cooked_mods" / "OPEN_WORLD-world-9.eodtrack";
        std::error_code ec;
        if (std::filesystem::exists(ow_file, ec)) {
            open_eodtrack_file(ow_file);
        } else {
            std::string err;
            const auto lp = default_open_world_layout_path();
            if (load_open_world_layout(st.open_world, lp, err)) {
                st.explorer_tab = 5;
                st.mode = EditorMode::Editing;
                recook_open_world(st.open_world, false);
            } else {
                log_msg(2, "Could not find OPEN_WORLD-world-9.eodtrack or layout: %s", err.c_str());
            }
        }
    }
    ImGui::PopStyleColor(2);
    ImGui::SameLine();
    if (ImGui::Button("Open .eodtrack File...")) {
        if (auto chosen = browse_eodtrack_file(); chosen && !chosen->empty()) {
            open_eodtrack_file(*chosen);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("New Blank 5 km Template")) {
        std::string err;
        const auto outp = editor_projects_dir() / "blank_5km_layout.json";
        if (create_blank_open_world_template(st.open_world, outp, "BLANK_5KM", 5.f, err)) {
            st.explorer_tab = 5;
            st.mode = EditorMode::Editing;
            recook_open_world(st.open_world, false);
        } else {
            log_msg(2, "Blank template failed: %s", err.c_str());
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("New Blank 10 km Template")) {
        std::string err;
        const auto outp = editor_projects_dir() / "blank_10km_layout.json";
        if (create_blank_open_world_template(st.open_world, outp, "BLANK_10KM", 10.f, err)) {
            st.explorer_tab = 5;
            st.mode = EditorMode::Editing;
            recook_open_world(st.open_world, false);
        } else {
            log_msg(2, "Blank template failed: %s", err.c_str());
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();

    // Recovery Banner (if .autosave.tmp exists)
    if (st.has_recovery_autosave) {
        ImGui::Dummy(ImVec2(0.f, 8.f * s));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, col_hex(0x3A2414u));
        ImGui::PushStyleColor(ImGuiCol_Border, col_hex(kColAccent));
        ImGui::BeginChild("##RecoveryBanner", ImVec2(content_w, 52.f * s), true);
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

    ImGui::Dummy(ImVec2(0.f, 12.f * s));

    if (st.hub_nav == 2) {
        // My Projects view
        ImGui::TextColored(col_hex(kColAccent), "MY PROJECTS (.eodworld.json)");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.f, 6.f * s));
        if (st.recent_projects.empty()) {
            ImGui::TextColored(col_hex(kColTextDim), "No saved projects yet. Open any track below and press Ctrl+S.");
        } else {
            for (const auto& proj : st.recent_projects) {
                ImGui::PushID(proj.name.c_str());
                if (ImGui::Button(proj.name.c_str(), ImVec2(280.f * s, 36.f * s))) {
                    load_project_json(proj.path);
                }
                ImGui::SameLine();
                ImGui::AlignTextToFramePadding();
                ImGui::TextColored(col_hex(kColTextDim), "Track: %s", proj.track_stem.c_str());
                ImGui::PopID();
            }
        }
    } else {
        // Home / New Project: Blank Canvas highlight + Cooked Tracks Grid + Recent Projects
        ImGui::TextColored(col_hex(kColAccent), "START FROM BLANK CANVAS");
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x2A323Au));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColSelection));
        if (ImGui::Button("Blank Canvas (EMPTYT_1)  —  Build from Scratch",
                          ImVec2(std::min(content_w, 420.f * s), 40.f * s))) {
            open_track_in_editor("EMPTYT_1", "BlankCanvas");
        }
        ImGui::PopStyleColor(2);

        ImGui::Dummy(ImVec2(0.f, 12.f * s));
        ImGui::TextColored(col_hex(kColAccent), "COOKED TRACKS (%zu)", st.cooked_tracks.size());
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.f, 8.f * s));

        if (st.cooked_tracks.empty()) {
            const std::string status = engine::status_line();
            ImGui::TextColored(col_hex(kColTextDim), "%s",
                               status.empty() ? "No cooked tracks found in cooked/tracks/." : status.c_str());
        } else {
            const float card_w = 220.f * s;
            const float card_h = 76.f * s;
            const int cols = std::max(2, int(content_w / card_w));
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
                    if (ImGui::Button(lbl, ImVec2(-1.f, card_h))) {
                        open_track_in_editor(tr.stem, tr.stem);
                    }
                    ImGui::PopStyleColor();
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
        }

        if (!st.recent_projects.empty()) {
            ImGui::Dummy(ImVec2(0.f, 14.f * s));
            ImGui::TextColored(col_hex(kColAccent), "RECENT PROJECTS");
            ImGui::Separator();
            const std::size_t show_n = std::min<std::size_t>(5, st.recent_projects.size());
            for (std::size_t i = 0; i < show_n; ++i) {
                const auto& proj = st.recent_projects[i];
                ImGui::PushID(int(1000 + i));
                if (ImGui::Button(proj.name.c_str(), ImVec2(260.f * s, 32.f * s))) {
                    load_project_json(proj.path);
                }
                ImGui::SameLine();
                ImGui::AlignTextToFramePadding();
                ImGui::TextColored(col_hex(kColTextDim), "(%s)", proj.track_stem.c_str());
                ImGui::PopID();
            }
        }
    }

    ImGui::Unindent(22.f * s);
    ImGui::EndChild();
    ImGui::End();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Region 1: Top Menu Bar
void draw_top_menu_bar(float w, float menu_h, float s, core::TrackWorld* world) {
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
    ImGui::SetNextWindowSize(ImVec2(w, menu_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_MenuBar |
                                   ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.f * s, 0.f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg));
    if (ImGui::Begin("##EodEditorMenuBar", nullptr, flags)) {
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Open .eodtrack File...")) {
                    if (auto chosen = browse_eodtrack_file(); chosen && !chosen->empty()) {
                        open_eodtrack_file(*chosen);
                    }
                }
                if (ImGui::MenuItem("Open Redwood County (OPEN_WORLD-world-9.eodtrack)")) {
                    open_eodtrack_file(engine::cooked_dir().parent_path() / "cooked_mods" / "OPEN_WORLD-world-9.eodtrack");
                }
                ImGui::Separator();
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
                if (ImGui::MenuItem("BACK TO MENU")) {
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
                if (ImGui::MenuItem("PLAY TEST (Free Roam)")) enter_pie(PieLaunchMode::FreeRoam);
                if (ImGui::MenuItem("PLAY TEST (From Camera)")) enter_pie(PieLaunchMode::FromCamera);
                if (ImGui::MenuItem("PLAY TEST (Event)")) enter_pie(PieLaunchMode::Event);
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
                ImGui::MenuItem("Toggle Panels", "Tab", &st.drawers_collapsed);
                ImGui::MenuItem("Bottom Console Drawer", nullptr, &st.bottom_drawer_open);
                if (ImGui::MenuItem("Profiler", nullptr, &st.show_profiler_hud)) {
                    if (st.show_profiler_hud) {
                        st.bottom_drawer_open = true;
                        st.bottom_tab = 2;
                    }
                }
                ImGui::EndMenu();
            }

            // Right-aligned project badge + FPS / ms
            char right_txt[128];
            std::snprintf(right_txt, sizeof right_txt, "%s%s  |  %.0f FPS (%.1f ms)",
                          st.project_name.c_str(), st.dirty ? "*" : "", st.fps_smoothed, st.frame_ms_smoothed);
            const float tw = ImGui::CalcTextSize(right_txt).x;
            ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX() + 12.f * s, w - tw - 14.f * s));
            ImGui::TextColored(col_hex(kColTextDim), "%s", right_txt);
            ImGui::EndMenuBar();
        }
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Region 2: Top Toolbar
void draw_top_toolbar(float w, float menu_h, float toolbar_h, float s, core::TrackWorld* world) {
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(0.f, menu_h));
    ImGui::SetNextWindowSize(ImVec2(w, toolbar_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f * s, 6.f * s));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColPanelBg));
    if (ImGui::Begin("##EodEditorToolbar", nullptr, flags)) {
        // Prominent BACK TO MENU button
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(0x33221Cu));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccent));
        if (ImGui::Button("BACK TO MENU")) {
            st.mode = EditorMode::Closed;
        }
        ImGui::PopStyleColor(2);
        ImGui::SameLine(0.f, 6.f * s);

        if (ImGui::Button("Home")) {
            scan_catalogs();
            st.mode = EditorMode::HomeHub;
        }
        ImGui::SameLine(0.f, 6.f * s);

        // Track dropdown
        ImGui::SetNextItemWidth(145.f * s);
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
        ImGui::SameLine(0.f, 6.f * s);

        // Tool buttons
        auto tool_btn = [&](const char* lbl, EditorTool t) {
            const bool on = st.tool == t;
            if (on) {
                ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccentHover));
            }
            if (ImGui::Button(lbl)) st.tool = t;
            if (on) ImGui::PopStyleColor(2);
            ImGui::SameLine(0.f, 3.f * s);
        };
        tool_btn("Sel", EditorTool::Select);
        tool_btn("G", EditorTool::Move);
        tool_btn("R", EditorTool::Rotate);
        tool_btn("T", EditorTool::Scale);
        tool_btn("P", EditorTool::Place);
        tool_btn("B", EditorTool::Scatter);
        tool_btn("Road", EditorTool::Road);
        if (st.open_world.active) {
            tool_btn("Terr", EditorTool::Terrain);
            tool_btn("Cut", EditorTool::Cutout);
            tool_btn("AI", EditorTool::AiNodes);
            tool_btn("Arena", EditorTool::Arena);
        }
        ImGui::SameLine(0.f, 8.f * s);

        // World / Local toggle
        if (ImGui::Button(st.space == TransformSpace::World ? "World" : "Local")) {
            st.space = (st.space == TransformSpace::World) ? TransformSpace::Local : TransformSpace::World;
        }
        ImGui::SameLine(0.f, 4.f * s);

        // Snap 1m / 15 deg toggles
        auto snap_btn = [&](const char* lbl, bool& flag) {
            if (flag) ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColSelection));
            if (ImGui::Button(lbl)) flag = !flag;
            if (flag) ImGui::PopStyleColor();
            ImGui::SameLine(0.f, 4.f * s);
        };
        snap_btn("Snap 1m", st.snap_grid);
        snap_btn("15 deg", st.snap_angle);
        ImGui::SameLine(0.f, 8.f * s);

        // Green PLAY TEST or 1-Click Re-Cook & Drive button
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColPlayGreen));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColPlayGreenHov));
        if (st.open_world.active) {
            if (ImGui::Button("RE-COOK & DRIVE")) {
                recook_open_world(st.open_world, true);
            }
        } else if (ImGui::Button("PLAY TEST")) {
            enter_pie(PieLaunchMode::FreeRoam);
        }
        ImGui::PopStyleColor(2);
        ImGui::SameLine(0.f, 6.f * s);
        if (st.open_world.active) {
            if (ImGui::Button("Audit Seams")) {
                recook_open_world(st.open_world, false);
            }
            ImGui::SameLine(0.f, 6.f * s);
        }

        // Event Template selector
        ImGui::SetNextItemWidth(120.f * s);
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
                    std::string es(sv);
                    if (ImGui::Selectable(es.c_str(), st.selected_event_template == int(i))) {
                        st.selected_event_template = int(i);
                    }
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine(0.f, 6.f * s);

        // Vehicle selector
        ImGui::SetNextItemWidth(120.f * s);
        ImGui::Combo("##VehCombo", &st.selected_vehicle, kVehicleNames, IM_ARRAYSIZE(kVehicleNames));
        ImGui::SameLine(0.f, 6.f * s);

        // AI 0-12
        ImGui::SetNextItemWidth(72.f * s);
        ImGui::DragInt("##AICount", &st.ai_opponent_count, 0.2f, 0, 12, "AI %d");
        ImGui::SameLine(0.f, 6.f * s);

        if (ImGui::Button("Toggle Panels")) {
            st.drawers_collapsed = !st.drawers_collapsed;
        }
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

// ------------------------------------------------------------------ Region 3: Left Explorer Drawer
void draw_left_explorer(float left_w, float top_y, float drawer_h, float s, core::TrackWorld* world) {
    EOD_ZONE("eod::editor::draw_left_explorer");
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(0.f, top_y));
    ImGui::SetNextWindowSize(ImVec2(left_w, drawer_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##EodExplorerDrawer", nullptr, flags)) {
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
                            if (ImGui::Button(card, ImVec2(-1.f, 48.f * s))) {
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
                            st.camera.pos = {m.pos[0], m.pos[1] + 12.f, m.pos[2] - 20.f};
                            st.camera.yaw_deg = 0.f;
                            st.camera.pitch_deg = -25.f;
                            log_msg(0, "Focused camera on marker %s #%u", kind, m.index);
                        }
                    }
                    ImGui::EndChild();
                }
                ImGui::EndTabItem();
            }

            // ---- Tab 6: Open World Outliner (Regions / Road Splines / Cutouts / Arenas / Props / AI Nodes)
            if (st.open_world.active && ImGui::BeginTabItem("Open World")) {
                st.explorer_tab = 5;
                auto& ow = st.open_world;
                ImGui::TextColored(col_hex(kColAccent), "%s%s", ow.world_name.c_str(), ow.dirty ? " *" : "");
                if (ImGui::SmallButton("Save Layout")) {
                    std::string err;
                    if (save_open_world_layout(ow, ow.layout_path, err)) {
                        ow.dirty = false;
                        ow.terrain.dirty = false;
                        log_msg(0, "Saved layout '%s'", ow.layout_path.string().c_str());
                    } else {
                        log_msg(2, "Save failed: %s", err.c_str());
                    }
                }
                ImGui::SameLine();
                if (ImGui::SmallButton("Re-Cook")) recook_open_world(ow, false);

                if (ow.last_audit.ran) {
                    const ImVec4 ac = ow.last_audit.passed ? col_hex(0x4ADE80u) : col_hex(0xFACC15u);
                    ImGui::TextColored(ac, "%s", ow.last_audit.summary.c_str());
                }
                ImGui::Separator();

                ImGui::BeginChild("##OwOutlinerScroll", ImVec2(0.f, 0.f), false);
                if (ImGui::CollapsingHeader("Track Regions", ImGuiTreeNodeFlags_DefaultOpen)) {
                    for (int i = 0; i < int(ow.regions.size()); ++i) {
                        const auto& r = ow.regions[i];
                        const bool sel = (ow.selected_region == i);
                        if (r.overlapping) ImGui::PushStyleColor(ImGuiCol_Text, col_hex(0xEF4444u));
                        char lbl[96];
                        std::snprintf(lbl, sizeof lbl, "%s (Y=%.0fm)%s##reg%d", r.name.c_str(), r.translation.y,
                                      r.overlapping ? " [OVERLAP]" : "", i);
                        if (ImGui::Selectable(lbl, sel)) {
                            ow.selected_region = i;
                            ow.selected_highway = -1;
                            ow.selected_arena = -1;
                            ow.selected_ai_node = -1;
                            st.camera.pos = {r.translation.x, r.translation.y + 120.f, r.translation.z - 220.f};
                            st.camera.pitch_deg = -28.f;
                        }
                        if (r.overlapping) ImGui::PopStyleColor();
                    }
                }
                if (ImGui::CollapsingHeader("Road Splines", ImGuiTreeNodeFlags_DefaultOpen)) {
                    if (ImGui::SmallButton("+ New Road Spline")) {
                        OwHighwaySpline sp;
                        sp.name = "ROAD_SPLINE_" + std::to_string(ow.highways.size() + 1);
                        ow.highways.push_back(std::move(sp));
                        ow.selected_highway = int(ow.highways.size()) - 1;
                        st.tool = EditorTool::Road;
                        ow.dirty = true;
                    }
                    for (int i = 0; i < int(ow.highways.size()); ++i) {
                        const auto& h = ow.highways[i];
                        const bool sel = (ow.selected_highway == i);
                        char lbl[128];
                        std::snprintf(lbl, sizeof lbl, "%s [%s] (%zu pts)##hwy%d",
                                      h.name.c_str(), h.material.c_str(), h.points.size(), i);
                        if (ImGui::Selectable(lbl, sel)) {
                            ow.selected_highway = i;
                            ow.selected_spline_pt = h.points.empty() ? -1 : 0;
                            ow.selected_region = -1;
                            ow.selected_arena = -1;
                            st.tool = EditorTool::Road;
                            if (!h.points.empty()) {
                                st.camera.pos = {h.points[0].pos.x, h.points[0].pos.y + 80.f, h.points[0].pos.z - 140.f};
                            }
                        }
                    }
                }
                if (ImGui::CollapsingHeader("Ambient Venue Arenas", ImGuiTreeNodeFlags_DefaultOpen)) {
                    if (ImGui::SmallButton("+ Drop Ambient Arena")) {
                        st.tool = EditorTool::Arena;
                        log_msg(0, "Click anywhere in 3D Viewport to drop an Ambient Venue Arena.");
                    }
                    for (int i = 0; i < int(ow.ambient_arenas.size()); ++i) {
                        const auto& ar = ow.ambient_arenas[i];
                        char lbl[128];
                        std::snprintf(lbl, sizeof lbl, "%s [%s, %d cars]##ar%d",
                                      ar.name.c_str(), ar.event_kind.c_str(), ar.car_count, i);
                        if (ImGui::Selectable(lbl, ow.selected_arena == i)) {
                            ow.selected_arena = i;
                            ow.selected_region = -1;
                            ow.selected_highway = -1;
                            st.camera.pos = {ar.center.x, ar.center.y + 90.f, ar.center.z - 160.f};
                        }
                    }
                }
                if (ImGui::CollapsingHeader("Placed Props & AI Nodes")) {
                    ImGui::Text("Custom Props: %zu", ow.custom_props.size());
                    if (ImGui::SmallButton("Clear Custom Props") && !ow.custom_props.empty()) {
                        ow.custom_props.clear();
                        ow.selected_prop = -1;
                        ow.dirty = true;
                    }
                    ImGui::Text("Custom AI Nodes: %zu", ow.custom_ai_nodes.size());
                    if (ImGui::SmallButton("Clear AI Nodes") && !ow.custom_ai_nodes.empty()) {
                        ow.custom_ai_nodes.clear();
                        ow.selected_ai_node = -1;
                        ow.dirty = true;
                    }
                }
                ImGui::EndChild();
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}

// ------------------------------------------------------------------ Region 4: Right Inspector Drawer
void draw_right_inspector(float w, float right_w, float top_y, float drawer_h, float s, core::TrackWorld* world) {
    EOD_ZONE("eod::editor::draw_right_inspector");
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(w - right_w, top_y));
    ImGui::SetNextWindowSize(ImVec2(right_w, drawer_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##EodInspectorDrawer", nullptr, flags)) {
        ImGui::TextColored(col_hex(kColAccent), "INSPECTOR");
        ImGui::Separator();

        // Open-World Mode Tool & Selection Inspector (Regions, Road Splines, Cutouts, Terrain, Scatter, Arenas, AI)
        if (st.open_world.active) {
            auto& ow = st.open_world;
            if (st.tool == EditorTool::Terrain) {
                ImGui::TextColored(col_hex(0x22D3EEu), "TERRAIN SCULPT & SURFACE PAINT");
                static constexpr const char* kBrushNames[] = {
                    "Raise", "Lower", "Smooth", "Flatten", "Conform-to-Roads", "Surface Paint"};
                int bmode = int(ow.terrain_brush);
                if (ImGui::Combo("Brush", &bmode, kBrushNames, IM_ARRAYSIZE(kBrushNames))) {
                    ow.terrain_brush = TerrainBrushMode(bmode);
                }
                ImGui::DragFloat("Radius (m)", &ow.brush_radius_m, 1.f, 15.f, 250.f, "%.0f m");
                ImGui::DragFloat("Strength", &ow.brush_strength, 0.1f, 0.2f, 15.f, "%.1f");
                if (ow.terrain_brush == TerrainBrushMode::Flatten) {
                    ImGui::DragFloat("Target Y (m)", &ow.flatten_target_y, 0.5f, -60.f, 140.f, "%.1f m");
                }
                if (ow.terrain_brush == TerrainBrushMode::SurfacePaint) {
                    static constexpr const char* kSurfNames[] = {"Grass (5)", "Dirt/Mud (2)", "Rock (14)", "Asphalt (0)"};
                    static constexpr std::uint8_t kSurfIds[] = {5, 2, 14, 0};
                    int sidx = ow.paint_surface_id == 5 ? 0 : ow.paint_surface_id == 2 ? 1 : ow.paint_surface_id == 14 ? 2 : 3;
                    if (ImGui::Combo("Grip Surface", &sidx, kSurfNames, IM_ARRAYSIZE(kSurfNames))) {
                        ow.paint_surface_id = kSurfIds[sidx];
                    }
                }
                if (ImGui::Button("Conform Terrain to Roads & Tracks", ImVec2(-1.f, 0.f))) {
                    conform_terrain_to_roads(ow);
                }
                ImGui::TextColored(col_hex(kColTextDim), "Hold LMB in 3D Viewport to sculpt/paint.");
                ImGui::Separator();
            } else if (st.tool == EditorTool::Place || st.tool == EditorTool::Scatter) {
                ImGui::TextColored(col_hex(0x4ADE80u), "FORGE RETAIL ASSET PALETTE");
                static constexpr const char* kPropCats[] = {
                    "Barriers", "Haybales", "Tires", "Barrels", "Trees", "Barns", "Trailers", "Billboards", "Jump Ramps"};
                static constexpr const char* kColCls[] = {"SOLID", "SMASHABLE / DRIVE-THROUGH", "VISUAL_ONLY"};
                ImGui::Combo("Category", &ow.prop_category_idx, kPropCats, IM_ARRAYSIZE(kPropCats));
                ImGui::Combo("Collision", &ow.prop_collision_idx, kColCls, IM_ARRAYSIZE(kColCls));
                if (st.tool == EditorTool::Scatter) {
                    ImGui::DragFloat("Brush Radius", &ow.scatter_radius_m, 1.f, 10.f, 220.f, "%.0f m");
                    ImGui::DragFloat("Poisson Spacing", &ow.scatter_spacing_m, 0.5f, 4.f, 50.f, "%.1f m");
                    ImGui::DragFloat("Scale Jitter", &ow.scatter_scale_jitter, 0.01f, 0.f, 0.5f, "%.2f");
                    ImGui::Checkbox("Exclude Road Asphalt", &ow.scatter_exclude_roads);
                }
                ImGui::TextColored(col_hex(kColTextDim), "Click in 3D Viewport to %s.",
                                   st.tool == EditorTool::Scatter ? "scatter props" : "drop single prop");
                ImGui::Separator();
            } else if (ow.selected_region >= 0 && ow.selected_region < int(ow.regions.size())) {
                auto& r = ow.regions[ow.selected_region];
                ImGui::TextColored(col_hex(0x38BDF8u), "REGION: %s (ID %d)", r.name.c_str(), r.region_id);
                if (r.overlapping) ImGui::TextColored(col_hex(0xEF4444u), "WARNING: SCOL Footprint Overlap!");
                if (ImGui::DragFloat3("Translation", &r.translation.x, 2.f, -20000.f, 20000.f, "%.1f")) {
                    ow.dirty = true;
                    refresh_open_world_diagnostics(ow);
                }
                if (ImGui::DragFloat("Yaw (Pitch/Roll 0)", &r.yaw_deg, 1.f, -360.f, 360.f, "%.1f deg")) {
                    ow.dirty = true;
                }
                if (ImGui::Checkbox("Daytime Relight", &r.relight_daytime)) ow.dirty = true;
                if (ImGui::DragFloat("Farmland Trim (m)", &r.trim_padding_m, 5.f, 0.f, 500.f, "%.0f m")) ow.dirty = true;
                ImGui::Text("Cutout Volumes: %zu", r.cutouts.size());
                if (ImGui::SmallButton("+ Add Cutout Volume")) {
                    OwCutoutVolume cv;
                    cv.center = r.has_portal ? r.portal_pos : r.translation;
                    r.cutouts.push_back(cv);
                    ow.selected_cutout = int(r.cutouts.size()) - 1;
                    ow.dirty = true;
                }
                if (ow.selected_cutout >= 0 && ow.selected_cutout < int(r.cutouts.size())) {
                    auto& cv = r.cutouts[ow.selected_cutout];
                    if (ImGui::DragFloat3("Cutout Center", &cv.center.x, 1.f)) ow.dirty = true;
                    if (ImGui::DragFloat3("Half Extents", &cv.half_extents.x, 0.5f, 2.f, 120.f)) ow.dirty = true;
                    if (ImGui::DragFloat("Cutout Yaw", &cv.yaw_deg, 1.f, -360.f, 360.f)) ow.dirty = true;
                }
                ImGui::Separator();
            } else if (ow.selected_highway >= 0 && ow.selected_highway < int(ow.highways.size())) {
                auto& h = ow.highways[ow.selected_highway];
                ImGui::TextColored(col_hex(0x34D399u), "ROAD SPLINE: %s", h.name.c_str());
                static constexpr const char* kMatLabels[] = {
                    "Retail Tarmac (Lane Lines)", "Retail Rural Asphalt", "Retail Dirt Road", "Concrete Speedway"};
                static constexpr const char* kMatIds[] = {"tarmac_hwy", "tarmac_rural", "dirt", "concrete"};
                int midx = h.material == "tarmac_rural" ? 1 : h.material == "dirt" ? 2 : h.material == "concrete" ? 3 : 0;
                if (ImGui::Combo("Surface Material", &midx, kMatLabels, IM_ARRAYSIZE(kMatLabels))) {
                    h.material = kMatIds[midx];
                    ow.dirty = true;
                }
                static constexpr const char* kGrLabels[] = {"Auto on Drop-Offs", "W-Beam", "Concrete Jersey", "None"};
                static constexpr const char* kGrIds[] = {"auto", "w_beam", "jersey", "none"};
                int gidx = h.guardrail == "w_beam" ? 1 : h.guardrail == "jersey" ? 2 : h.guardrail == "none" ? 3 : 0;
                if (ImGui::Combo("Guardrail", &gidx, kGrLabels, IM_ARRAYSIZE(kGrLabels))) {
                    h.guardrail = kGrIds[gidx];
                    ow.dirty = true;
                }
                if (ImGui::DragFloat("Shoulder Width", &h.shoulder_width, 0.25f, 3.f, 12.f, "%.1f m")) ow.dirty = true;
                if (ImGui::Checkbox("Closed Loop", &h.closed)) ow.dirty = true;
                if (ow.selected_spline_pt >= 0 && ow.selected_spline_pt < int(h.points.size())) {
                    auto& pt = h.points[ow.selected_spline_pt];
                    ImGui::Text("Control Point #%d / %zu", ow.selected_spline_pt + 1, h.points.size());
                    if (ImGui::DragFloat3("Pt Pos", &pt.pos.x, 1.f)) {
                        ow.dirty = true;
                        refresh_open_world_diagnostics(ow);
                    }
                    if (ImGui::DragFloat("Width (m)", &pt.width, 0.5f, 12.f, 36.f, "%.1f m")) ow.dirty = true;
                    if (ImGui::DragFloat("Banking (deg)", &pt.bank_deg, 0.25f, -12.f, 12.f, "%.1f deg")) ow.dirty = true;
                    if (ImGui::SmallButton("Delete Point") && h.points.size() > 2) {
                        h.points.erase(h.points.begin() + ow.selected_spline_pt);
                        ow.selected_spline_pt = std::min(ow.selected_spline_pt, int(h.points.size()) - 1);
                        ow.dirty = true;
                        refresh_open_world_diagnostics(ow);
                    }
                }
                ImGui::TextColored(ow.last_audit.max_grade_pct > 8.f ? col_hex(0xEF4444u) : col_hex(0x4ADE80u),
                                   "Max Grade: %.1f%% (%u steep >8%%)", ow.last_audit.max_grade_pct, ow.last_audit.steep_segments);
                ImGui::Separator();
            } else if (ow.selected_arena >= 0 && ow.selected_arena < int(ow.ambient_arenas.size())) {
                auto& ar = ow.ambient_arenas[ow.selected_arena];
                ImGui::TextColored(col_hex(0xF59E0Bu), "AMBIENT VENUE ARENA: %s", ar.name.c_str());
                static constexpr const char* kEvtLabels[] = {
                    "Figure-8 Jump Race", "Suicide Race (50% Rev)", "Oval Race", "Demolition Chaos", "Cruise Loop"};
                static constexpr const char* kEvtIds[] = {"figure8_jump", "suicide_race", "oval", "demolition", "cruise"};
                int eidx = ar.event_kind == "suicide_race" ? 1 : ar.event_kind == "oval" ? 2
                         : ar.event_kind == "demolition" ? 3 : ar.event_kind == "cruise" ? 4 : 0;
                if (ImGui::Combo("Behavior", &eidx, kEvtLabels, IM_ARRAYSIZE(kEvtLabels))) {
                    ar.event_kind = kEvtIds[eidx];
                    ow.dirty = true;
                }
                if (ImGui::DragInt("Car Count", &ar.car_count, 0.2f, 4, 24)) ow.dirty = true;
                if (ImGui::DragFloat("Arena Radius", &ar.radius_m, 2.f, 35.f, 350.f, "%.0f m")) ow.dirty = true;
                if (ImGui::DragFloat3("Center", &ar.center.x, 1.f)) ow.dirty = true;
                ImGui::TextColored(col_hex(0x4ADE80u), "Aggression: Non-Hostile Race/Cruise (Safe)");
                if (ImGui::SmallButton("Delete Arena")) {
                    ow.ambient_arenas.erase(ow.ambient_arenas.begin() + ow.selected_arena);
                    ow.selected_arena = -1;
                    ow.dirty = true;
                }
                ImGui::Separator();
            } else if (ow.selected_ai_node >= 0 && ow.selected_ai_node < int(ow.custom_ai_nodes.size())) {
                auto& nd = ow.custom_ai_nodes[ow.selected_ai_node];
                ImGui::TextColored(col_hex(0xA855F7u), "AI ROAD NODE #%d", ow.selected_ai_node);
                if (ImGui::DragFloat3("Node Pos", &nd.pos.x, 1.f)) ow.dirty = true;
                if (ImGui::DragFloat("Speed Limit (m/s)", &nd.speed_mps, 1.f, 10.f, 65.f)) ow.dirty = true;
                if (ImGui::DragFloat("Lane Width (m)", &nd.width_m, 0.5f, 8.f, 32.f)) ow.dirty = true;
                ImGui::Text("Outgoing Links: %zu", nd.links.size());
                ImGui::Separator();
            }
        }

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
                                                "%.2f", s, s_pos, e_pos);
            const bool c_rot = draw_vec3_editor("Rotation (H / P / R)", "rot", rot,
                                                st.snap_angle ? st.angle_snap_deg : 0.5f, "%.1f", s, s_rot, e_rot);
            const bool c_scl = draw_vec3_editor("Scale (X / Y / Z)", "scl", scl, 0.02f, "%.3f", s, s_scl, e_scl);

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
            ImGui::TextColored(col_hex(kColTextDim), "Click an object in 3D Viewport or Explorer Tree.");
        }

        // SOBL Barrier Height Controls (always accessible)
        ImGui::Separator();
        ImGui::TextColored(col_hex(kColAccent), "SOBL BARRIERS (%zu)", st.barrier_heights.size());
        ImGui::SetNextItemWidth(110.f * s);
        ImGui::DragFloat("Clamp Limit (m)", &st.sky_wall_clamp_m, 0.25f, 0.5f, 50.f, "%.1f m");
        if (ImGui::Button("Clamp Sky-Walls", ImVec2(150.f * s, 0.f))) {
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

// ------------------------------------------------------------------ Region 5: Bottom Drawer
void draw_bottom_drawer(float w, float h, float bottom_h, float s, core::TrackWorld* world) {
    EditorState& st = state();
    ImGui::SetNextWindowPos(ImVec2(0.f, h - bottom_h));
    ImGui::SetNextWindowSize(ImVec2(w, bottom_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f * s, 4.f * s));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg));
    if (ImGui::Begin("##EodBottomDrawer", nullptr, flags)) {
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
                    const std::size_t start = (st.log_head + EditorState::kLogCapacity - st.log_count) %
                                              EditorState::kLogCapacity;
                    for (std::size_t i = 0; i < st.log_count; ++i) {
                        const LogEntry& e = st.logs[(start + i) % EditorState::kLogCapacity];
                        const ImVec4 c = e.level == 2 ? col_hex(0xFF6B6Bu)
                                       : e.level == 1 ? col_hex(0xFFCC66u)
                                                      : col_hex(kColText);
                        ImGui::TextColored(c, "[%6.1fs] %s", e.time_sec, e.text);
                    }
                    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 8.f * s) ImGui::SetScrollHereY(1.0f);
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Undo History")) {
                    st.bottom_tab = 1;
                    ImGui::BeginChild("##UndoScroll", ImVec2(0.f, 0.f), false);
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
                if (ImGui::BeginTabItem("Profiler")) {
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
void draw_floating_hotbar(float w, float h, float bottom_h, float s) {
    EditorState& st = state();
    const float slot_w = 86.f * s;
    const float slot_h = 38.f * s;
    const float gap = 4.f * s;
    const float pad_x = 6.f * s;
    const float pad_y = 5.f * s;
    const float total_w = 9.f * slot_w + 8.f * gap + 2.f * pad_x;
    const float bar_h = slot_h + 2.f * pad_y;
    ImGui::SetNextWindowPos(ImVec2((w - total_w) * 0.5f, h - bottom_h - bar_h - 10.f * s));
    ImGui::SetNextWindowSize(ImVec2(total_w, bar_h));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(pad_x, pad_y));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg, 0.92f));
    if (ImGui::Begin("##EodHotbar", nullptr, flags)) {
        for (int i = 0; i < 9; ++i) {
            if (i > 0) ImGui::SameLine(0.f, gap);
            const bool active = (st.active_hotbar_slot == i);
            if (active) {
                ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccentHover));
            }
            char lbl[32];
            std::snprintf(lbl, sizeof lbl, "%d %s", i + 1, kHotbarLabels[i]);
            if (ImGui::Button(lbl, ImVec2(slot_w, slot_h))) {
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
void draw_pie_banner(float w, float s) {
    const float bw = 460.f * s;
    const float bh = 42.f * s;
    ImGui::SetNextWindowPos(ImVec2((w - bw) * 0.5f, 12.f * s));
    ImGui::SetNextWindowSize(ImVec2(bw, bh));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar;
    ImGui::PushStyleColor(ImGuiCol_WindowBg, col_hex(kColHeaderBg, 0.94f));
    ImGui::PushStyleColor(ImGuiCol_Border, col_hex(kColPlayGreen));
    if (ImGui::Begin("##EodPieBanner", nullptr, flags)) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(col_hex(kColPlayGreen), "PLAY TEST LIVE");
        ImGui::SameLine(0.f, 12.f * s);
        ImGui::Text("Press Esc to Return to Editor");
        ImGui::SameLine(0.f, 12.f * s);
        ImGui::PushStyleColor(ImGuiCol_Button, col_hex(kColAccent));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hex(kColAccentHover));
        if (ImGui::Button("STOP TEST")) {
            exit_pie();
        }
        ImGui::PopStyleColor(2);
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
    drain_editor_mcp_commands();
    EditorState& st = state();
    if (st.mode == EditorMode::Closed) return;

    const ImGuiIO& io = ImGui::GetIO();
    const float dt = io.DeltaTime > 0.f ? io.DeltaTime : (1.f / 60.f);
    st.frame_ms_smoothed = st.frame_ms_smoothed * 0.9f + (dt * 1000.f) * 0.1f;
    st.fps_smoothed = st.frame_ms_smoothed > 0.01f ? (1000.f / st.frame_ms_smoothed) : 60.f;

    const float s = std::clamp(std::min(width / 1280.f, height / 720.f), 1.0f, 3.5f);
    ScopedWreckfestTheme theme(s);

    // Paint solid dark studio backdrop whenever HomeHub or Editing is active
    // so the frozen retail "Loading... Done" framebuffer never shows through.
    if (st.mode == EditorMode::HomeHub || st.mode == EditorMode::Editing) {
        ImGui::GetBackgroundDrawList()->AddRectFilled(
            ImVec2(0.f, 0.f), ImVec2(width, height), col_u32(kColStudioBg, 255));
    }

    if (st.mode == EditorMode::HomeHub) {
        draw_home_hub(width, height, s);
        return;
    }

    if (st.mode == EditorMode::PlayInEditor) {
        draw_pie_banner(width, s);
        return;
    }

    // Active Editing Shell
    tick_autosave();
    core::TrackWorld* world = sync_active_world();

    const float menu_h = 30.f * s;
    const float toolbar_h = 42.f * s;
    const float top_y = menu_h + toolbar_h;
    const float left_w = 300.f * s;
    const float right_w = 330.f * s;
    const float bottom_h = (st.bottom_drawer_open ? 220.f : 30.f) * s;
    const float drawer_h = std::max(120.f * s, height - top_y - bottom_h);

    // Live interactive 3D viewport in the center canvas rect
    const float vx0 = st.drawers_collapsed ? 0.f : left_w;
    const float vx1 = st.drawers_collapsed ? width : (width - right_w);
    draw_3d_viewport(vx0, top_y, vx1, height - bottom_h, s, dt, world);

    draw_top_menu_bar(width, menu_h, s, world);
    draw_top_toolbar(width, menu_h, toolbar_h, s, world);

    if (!st.drawers_collapsed) {
        draw_left_explorer(left_w, top_y, drawer_h, s, world);
        draw_right_inspector(width, right_w, top_y, drawer_h, s, world);
    }
    draw_bottom_drawer(width, height, bottom_h, s, world);
    draw_floating_hotbar(width, height, bottom_h, s);
}

bool handle_key(int sdl_key, bool ctrl, bool shift) {
    EditorState& st = state();

    if (st.mode == EditorMode::Closed) return false;

    // Esc (VK 0x1B) exits Play Test back to Editor, or closes HomeHub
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

    // In Play Test, let all other keys pass through to the driving simulation
    if (st.mode == EditorMode::PlayInEditor) return false;

    // Don't hijack single-letter shortcuts while typing inside an ImGui text input
    const bool typing = ImGui::GetCurrentContext() && ImGui::GetIO().WantTextInput;

    // Tab (VK 0x09) toggles side panels in Editing mode
    if (sdl_key == 0x09 && st.mode == EditorMode::Editing && !typing) {
        st.drawers_collapsed = !st.drawers_collapsed;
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
