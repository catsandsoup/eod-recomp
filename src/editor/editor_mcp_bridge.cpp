// Bounded main-thread MCP command bridge implementing all C++20 World Editor MCP verbs:
//   Core 8:      editor.inspect, editor.region, editor.road_spline, editor.terrain,
//                editor.scatter, editor.gameplay, editor.undo_redo, editor.recook_and_drive
//   Superpowers: editor.batch_transform, editor.stunt_calc, editor.camera_capture
//   QA Markers:  editor.issue_pins
#include "editor/editor_mcp_bridge.h"
#include "editor/editor_open_world.h"
#include "editor/editor_state.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#include "core/engine.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

namespace eod::editor {

using Json = nlohmann::json;

namespace {

constexpr std::size_t kMaxQueueDepth = 32;

struct PendingMcpOp {
    std::string req_json;
    std::string reply_json;
    bool done = false;
    std::mutex mu;
    std::condition_variable cv;
};

struct BridgeQueue {
    std::mutex mu;
    std::deque<std::shared_ptr<PendingMcpOp>> queue;
};

BridgeQueue& bridge_queue() {
    static BridgeQueue q;
    return q;
}

double r3(double v) { return std::round(v * 1000.0) / 1000.0; }
Json jv3(core::Vec3 v) { return Json::array({r3(v.x), r3(v.y), r3(v.z)}); }

bool read_vec3(const Json& j, const char* key, core::Vec3& out) {
    if (!j.contains(key) || !j[key].is_array() || j[key].size() < 3) return false;
    out = {j[key][0].get<float>(), j[key][1].get<float>(), j[key][2].get<float>()};
    return std::isfinite(out.x) && std::isfinite(out.y) && std::isfinite(out.z);
}

Json err_reply(const std::string& error, const std::string& hint = {}, const Json& options = Json()) {
    Json r = {{"ok", false}, {"error", error}};
    if (!hint.empty()) r["hint"] = hint;
    if (!options.is_null()) r["valid_options"] = options;
    return r;
}

// Ensure open_world doc is loaded if active_track is OPEN_WORLD, or load default layout
bool ensure_open_world_loaded(EditorState& st, std::string& err) {
    if (st.open_world.active) return true;
    const auto lp = default_open_world_layout_path();
    if (!load_open_world_layout(st.open_world, lp, err)) return false;
    return true;
}

// ------------------------------------------------------------------ 1. editor.inspect
Json handle_inspect(EditorState& st, const Json& req) {
    const std::string section = req.value("section", "summary");
    const int offset = std::max(0, req.value("offset", 0));
    const int limit = std::clamp(req.value("limit", 40), 1, 100);
    auto& ow = st.open_world;

    if (section == "summary") {
        const auto portals = extract_portal_sockets(ow);
        return {
            {"ok", true},
            {"section", "summary"},
            {"mode", int(st.mode)},
            {"track_stem", st.active_track_stem},
            {"project_path", ow.active ? ow.layout_path.string() : st.project_path.string()},
            {"world_name", ow.world_name},
            {"open_world_active", ow.active},
            {"dirty", ow.active ? ow.dirty : st.dirty},
            {"undo_depth", ow.active ? ow.tx_cursor : st.undo.cursor()},
            {"redo_depth", ow.active ? (ow.tx_undo.size() - ow.tx_cursor) : (st.undo.count() - st.undo.cursor())},
            {"counts", {
                {"regions", ow.regions.size()},
                {"portals", portals.size()},
                {"splines", ow.highways.size()},
                {"custom_props", ow.custom_props.size()},
                {"spawn_clusters", ow.spawn_clusters.size()},
                {"ai_nodes", ow.custom_ai_nodes.size()},
                {"ai_behaviors", ow.ai_behaviors.size()},
                {"arenas", ow.ambient_arenas.size()},
                {"triggers", ow.triggers.size()},
                {"prefabs", ow.prefabs.size()},
                {"issue_pins", ow.issue_pins.size()},
            }},
            {"camera", {{"pos", jv3(st.camera.pos)}, {"yaw_deg", r3(st.camera.yaw_deg)}, {"pitch_deg", r3(st.camera.pitch_deg)}}},
            {"diagnostics", {
                {"overlapping_regions", ow.last_audit.overlapping_regions},
                {"steep_segments", ow.last_audit.steep_segments},
                {"max_grade_pct", r3(ow.last_audit.max_grade_pct)},
                {"worst_seam_step_m", r3(ow.last_audit.worst_seam_step_m)},
            }},
        };
    }

    if (section == "regions") {
        Json arr = Json::array();
        const int end = std::min<int>(int(ow.regions.size()), offset + limit);
        for (int i = offset; i < end; ++i) {
            const auto& r = ow.regions[i];
            arr.push_back({
                {"index", i}, {"region_id", r.region_id}, {"name", r.name},
                {"translation", jv3(r.translation)}, {"yaw_deg", r3(r.yaw_deg)},
                {"relight_daytime", r.relight_daytime}, {"trim_padding_m", r3(r.trim_padding_m)},
                {"overlapping", r.overlapping}, {"cutout_count", r.cutouts.size()},
            });
        }
        return {{"ok", true}, {"section", "regions"}, {"total", ow.regions.size()}, {"offset", offset}, {"items", std::move(arr)}};
    }

    if (section == "portals") {
        const auto portals = extract_portal_sockets(ow);
        Json arr = Json::array();
        const int end = std::min<int>(int(portals.size()), offset + limit);
        for (int i = offset; i < end; ++i) {
            const auto& p = portals[i];
            arr.push_back({
                {"index", i}, {"region", p.region_name}, {"label", p.label},
                {"center", jv3(p.center)}, {"left_xyz", jv3(p.left_xyz)}, {"right_xyz", jv3(p.right_xyz)},
                {"tangent", jv3(p.tangent)}, {"width", r3(p.width)},
            });
        }
        return {{"ok", true}, {"section", "portals"}, {"total", portals.size()}, {"offset", offset}, {"items", std::move(arr)}};
    }

    if (section == "splines") {
        Json arr = Json::array();
        const int end = std::min<int>(int(ow.highways.size()), offset + limit);
        for (int i = offset; i < end; ++i) {
            const auto& h = ow.highways[i];
            float max_g = 0.f;
            for (size_t k = 0; k + 1 < h.points.size(); ++k) {
                const float hz = std::max(1.f, std::hypot(h.points[k + 1].pos.x - h.points[k].pos.x,
                                                          h.points[k + 1].pos.z - h.points[k].pos.z));
                max_g = std::max(max_g, std::abs(h.points[k + 1].pos.y - h.points[k].pos.y) / hz * 100.f);
            }
            arr.push_back({
                {"index", i}, {"name", h.name}, {"material", h.material}, {"guardrail", h.guardrail},
                {"shoulder_width", r3(h.shoulder_width)}, {"closed", h.closed},
                {"point_count", h.points.size()}, {"max_grade_pct", r3(max_g)},
            });
        }
        return {{"ok", true}, {"section", "splines"}, {"total", ow.highways.size()}, {"offset", offset}, {"items", std::move(arr)}};
    }

    if (section == "spawns") {
        Json arr = Json::array();
        for (size_t i = 0; i < ow.spawn_clusters.size(); ++i) {
            const auto& sc = ow.spawn_clusters[i];
            arr.push_back({{"index", i}, {"name", sc.name}, {"mode_tag", sc.mode_tag},
                           {"center", jv3(sc.center)}, {"yaw_deg", r3(sc.yaw_deg)},
                           {"slot_count", sc.slot_count}, {"ghost_sec", r3(sc.ghost_sec)}});
        }
        return {{"ok", true}, {"section", "spawns"}, {"total", ow.spawn_clusters.size()}, {"items", std::move(arr)}};
    }

    if (section == "ai_nodes") {
        Json arr = Json::array();
        const int end = std::min<int>(int(ow.custom_ai_nodes.size()), offset + limit);
        for (int i = offset; i < end; ++i) {
            const auto& n = ow.custom_ai_nodes[i];
            arr.push_back({{"index", i}, {"pos", jv3(n.pos)}, {"speed_mps", r3(n.speed_mps)},
                           {"width_m", r3(n.width_m)}, {"tag", n.tag}, {"one_way", n.one_way},
                           {"jump_hint", n.jump_hint}, {"links", n.links}});
        }
        return {{"ok", true}, {"section", "ai_nodes"}, {"total", ow.custom_ai_nodes.size()},
                {"behaviors", ow.ai_behaviors.size()}, {"items", std::move(arr)}};
    }

    if (section == "arenas") {
        Json arr = Json::array();
        for (size_t i = 0; i < ow.ambient_arenas.size(); ++i) {
            const auto& a = ow.ambient_arenas[i];
            arr.push_back({{"index", i}, {"name", a.name}, {"event_kind", a.event_kind}, {"roster", a.roster},
                           {"center", jv3(a.center)}, {"radius_m", r3(a.radius_m)},
                           {"car_count", a.car_count}, {"non_hostile", a.non_hostile}});
        }
        return {{"ok", true}, {"section", "arenas"}, {"total", ow.ambient_arenas.size()}, {"items", std::move(arr)}};
    }

    if (section == "layers") {
        return {
            {"ok", true}, {"section", "layers"},
            {"terrain",   {{"locked", ow.layers.terrain.locked},   {"hidden", ow.layers.terrain.hidden}}},
            {"roads",     {{"locked", ow.layers.roads.locked},     {"hidden", ow.layers.roads.hidden}}},
            {"props",     {{"locked", ow.layers.props.locked},     {"hidden", ow.layers.props.hidden}}},
            {"ai_nodes",  {{"locked", ow.layers.ai_nodes.locked},  {"hidden", ow.layers.ai_nodes.hidden}}},
            {"collision", {{"locked", ow.layers.collision.locked}, {"hidden", ow.layers.collision.hidden}}},
        };
    }

    if (section == "prefabs") {
        Json arr = Json::array();
        for (const auto& p : ow.prefabs) arr.push_back({{"name", p.name}, {"item_count", p.items.size()}});
        return {{"ok", true}, {"section", "prefabs"}, {"items", std::move(arr)}};
    }

    if (section == "triggers") {
        Json arr = Json::array();
        for (size_t i = 0; i < ow.triggers.size(); ++i) {
            const auto& t = ow.triggers[i];
            arr.push_back({{"index", i}, {"name", t.name}, {"kind", t.kind},
                           {"pos", jv3(t.pos)}, {"half_extents", jv3(t.half_extents)}, {"yaw_deg", r3(t.yaw_deg)}});
        }
        return {{"ok", true}, {"section", "triggers"}, {"items", std::move(arr)}};
    }

    if (section == "selection") {
        return {
            {"ok", true}, {"section", "selection"},
            {"selected_object", st.selected_object},
            {"selected_region", ow.selected_region},
            {"selected_highway", ow.selected_highway},
            {"selected_spline_pt", ow.selected_spline_pt},
            {"selected_arena", ow.selected_arena},
            {"selected_ai_node", ow.selected_ai_node},
        };
    }

    if (section == "issue_pins") {
        Json arr = Json::array();
        const int end = std::min<int>(int(ow.issue_pins.size()), offset + limit);
        for (int i = offset; i < end; ++i) {
            const auto& pin = ow.issue_pins[i];
            arr.push_back({{"id", pin.id}, {"severity", pin.severity}, {"category", pin.category},
                           {"message", pin.message}, {"pos", jv3(pin.pos)}, {"resolved", pin.resolved}});
        }
        return {{"ok", true}, {"section", "issue_pins"}, {"total", ow.issue_pins.size()}, {"items", std::move(arr)}};
    }

    return err_reply("unknown_section", "Choose a valid inspect section",
                     {"summary", "regions", "portals", "splines", "spawns", "ai_nodes", "arenas", "layers",
                      "prefabs", "triggers", "selection", "issue_pins"});
}

// ------------------------------------------------------------------ 2. editor.region
Json handle_region(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    auto& ow = st.open_world;
    const std::string op = req.value("op", "");
    const bool dry_run = req.value("dry_run", false);

    auto find_reg = [&](int& out_idx) -> bool {
        if (req.contains("index") && req["index"].is_number_integer()) {
            const int i = req["index"].get<int>();
            if (i >= 0 && i < int(ow.regions.size())) { out_idx = i; return true; }
        }
        if (req.contains("name") && req["name"].is_string()) {
            const std::string nm = req["name"].get<std::string>();
            for (int i = 0; i < int(ow.regions.size()); ++i) {
                if (ow.regions[i].name == nm) { out_idx = i; return true; }
            }
        }
        return false;
    };

    if (op == "add") {
        const std::string name = req.value("name", "");
        if (name.empty() || is_forbidden_retail_path(name))
            return err_reply("invalid_region_name", "Provide a cooked track stem such as AFTON or HASTINGS (not a retail .TRK path)");
        core::Vec3 pos{0.f, 0.f, 0.f};
        read_vec3(req, "translation", pos);
        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: add region " + name, {pos}, {}};
            return {{"ok", true}, {"dry_run", true}, {"would_add", name}, {"translation", jv3(pos)}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        OwRegion r;
        r.region_id = int(ow.regions.size()) + 1;
        r.name = name;
        r.translation = pos;
        r.yaw_deg = req.value("yaw_deg", 0.f);
        r.relight_daytime = req.value("relight_daytime", false);
        r.trim_padding_m = req.value("trim_padding_m", 0.f);
        ow.regions.push_back(std::move(r));
        refresh_open_world_diagnostics(ow);
        commit_open_world_transaction(ow, "MCP: Add Region " + name, before, false);
        return {{"ok", true}, {"region_index", ow.regions.size() - 1}, {"overlapping_regions", ow.last_audit.overlapping_regions},
                {"undo_depth", ow.tx_cursor}};
    }

    int idx = -1;
    if (!find_reg(idx)) {
        Json names = Json::array();
        for (const auto& r : ow.regions) names.push_back(r.name);
        return err_reply("region_not_found", "Specify a valid region name or index", names);
    }

    if (op == "move" || op == "rotate_yaw" || op == "set_props") {
        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: " + op + " region " + ow.regions[idx].name, {ow.regions[idx].translation}, {}};
            return {{"ok", true}, {"dry_run", true}, {"region", ow.regions[idx].name}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        auto& r = ow.regions[idx];
        if (op == "move") {
            core::Vec3 pos = r.translation;
            if (!read_vec3(req, "translation", pos)) return err_reply("missing_translation", "Provide translation: [x,y,z]");
            r.translation = pos;
        } else if (op == "rotate_yaw") {
            r.yaw_deg = req.value("yaw_deg", r.yaw_deg);
        } else {
            if (req.contains("relight_daytime")) r.relight_daytime = req["relight_daytime"].get<bool>();
            if (req.contains("trim_padding_m")) r.trim_padding_m = std::max(0.f, req["trim_padding_m"].get<float>());
            if (req.contains("add_cutout") && req["add_cutout"].is_object()) {
                OwCutoutVolume cv;
                read_vec3(req["add_cutout"], "center", cv.center);
                read_vec3(req["add_cutout"], "half_extents", cv.half_extents);
                cv.yaw_deg = req["add_cutout"].value("yaw_deg", 0.f);
                r.cutouts.push_back(cv);
            }
        }
        refresh_open_world_diagnostics(ow);
        commit_open_world_transaction(ow, "MCP: " + op + " " + r.name, before, false);
        return {{"ok", true}, {"region", r.name}, {"overlapping", r.overlapping},
                {"overlapping_regions", ow.last_audit.overlapping_regions}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "remove") {
        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: remove region " + ow.regions[idx].name, {ow.regions[idx].translation}, {}};
            return {{"ok", true}, {"dry_run", true}, {"would_remove", ow.regions[idx].name}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        const std::string nm = ow.regions[idx].name;
        ow.regions.erase(ow.regions.begin() + idx);
        refresh_open_world_diagnostics(ow);
        commit_open_world_transaction(ow, "MCP: Remove Region " + nm, before, false);
        return {{"ok", true}, {"removed", nm}, {"undo_depth", ow.tx_cursor}};
    }

    return err_reply("unknown_op", "Supported ops for editor_region", {"add", "move", "rotate_yaw", "set_props", "remove"});
}

// ------------------------------------------------------------------ 3. editor.road_spline
Json handle_road_spline(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    auto& ow = st.open_world;
    if (ow.layers.roads.locked) return err_reply("layer_locked", "Roads layer is locked");
    const std::string op = req.value("op", "");
    const bool dry_run = req.value("dry_run", false);

    auto valid_mat = [](const std::string& m) {
        return m == "tarmac_hwy" || m == "tarmac_rural" || m == "dirt" || m == "concrete";
    };
    auto valid_gr = [](const std::string& g) {
        return g == "none" || g == "w_beam" || g == "wbeam" || g == "jersey" || g == "auto";
    };

    if (op == "create" || op == "paint_path") {
        if (!req.contains("points") || !req["points"].is_array() || req["points"].size() < 2)
            return err_reply("invalid_points", "Provide at least 2 points: [[x,y,z], ...]");
        const std::string mat = req.value("material", op == "paint_path" ? "dirt" : "tarmac_hwy");
        const std::string gr = req.value("guardrail", op == "paint_path" ? "none" : "auto");
        if (!valid_mat(mat)) return err_reply("invalid_material", "Valid materials", {"tarmac_hwy", "tarmac_rural", "dirt", "concrete"});
        if (!valid_gr(gr)) return err_reply("invalid_guardrail", "Valid guardrails", {"none", "wbeam", "jersey", "auto"});
        const float def_w = std::clamp(req.value("width", 26.f), 12.f, 36.f);
        const float def_bank = std::clamp(req.value("bank_deg", 0.f), -12.f, 12.f);
        const bool snap_portals = req.value("snap_portals", true);

        OwHighwaySpline sp;
        sp.name = req.value("name", (op == "paint_path" ? "PAINTED_PATH_" : "SPLINE_") + std::to_string(ow.highways.size() + 1));
        sp.material = mat;
        sp.guardrail = (gr == "wbeam") ? "w_beam" : gr;
        sp.shoulder_width = std::clamp(req.value("shoulder_width", 5.f), 3.f, 12.f);
        sp.closed = req.value("closed", false);

        int snapped_ends = 0;
        for (size_t i = 0; i < req["points"].size(); ++i) {
            const auto& jp = req["points"][i];
            core::Vec3 p{0.f, 0.f, 0.f};
            float w = def_w, bk = def_bank;
            if (jp.is_array() && jp.size() >= 3) {
                p = {jp[0].get<float>(), jp[1].get<float>(), jp[2].get<float>()};
            } else if (jp.is_object() && read_vec3(jp, "pos", p)) {
                w = std::clamp(jp.value("width", def_w), 12.f, 36.f);
                bk = std::clamp(jp.value("bank_deg", def_bank), -12.f, 12.f);
            } else {
                return err_reply("invalid_point_entry", "Each point must be [x,y,z] or {pos:[x,y,z], width?, bank_deg?}");
            }
            if (snap_portals && (i == 0 || i + 1 == req["points"].size())) {
                core::Vec3 sp_pos{};
                float sp_w = w;
                std::string lbl;
                if (find_nearest_portal_snap(ow, p.x, p.z, 32.f, sp_pos, sp_w, lbl)) {
                    p = sp_pos;
                    w = sp_w;
                    ++snapped_ends;
                }
            }
            sp.points.push_back({p, w, bk});
        }

        float max_grade = 0.f;
        for (size_t i = 0; i + 1 < sp.points.size(); ++i) {
            const float hz = std::max(1.f, std::hypot(sp.points[i + 1].pos.x - sp.points[i].pos.x,
                                                      sp.points[i + 1].pos.z - sp.points[i].pos.z));
            max_grade = std::max(max_grade, std::abs(sp.points[i + 1].pos.y - sp.points[i].pos.y) / hz * 100.f);
        }
        if (dry_run) {
            ow.dry_run_preview.active = true;
            ow.dry_run_preview.summary = "Dry-run: create spline " + sp.name;
            ow.dry_run_preview.highlight_segments.clear();
            for (size_t i = 0; i + 1 < sp.points.size(); ++i)
                ow.dry_run_preview.highlight_segments.push_back({sp.points[i].pos, sp.points[i + 1].pos});
            return {{"ok", true}, {"dry_run", true}, {"name", sp.name}, {"point_count", sp.points.size()},
                    {"snapped_ends", snapped_ends}, {"max_grade_pct", r3(max_grade)}, {"weld_step_m", 0.0}};
        }

        const std::string before = serialize_open_world_layout_json(ow);
        ow.highways.push_back(std::move(sp));
        refresh_open_world_diagnostics(ow);
        commit_open_world_transaction(ow, "MCP: Create Road Spline " + ow.highways.back().name, before, false);
        return {{"ok", true}, {"spline_index", ow.highways.size() - 1}, {"snapped_ends", snapped_ends},
                {"max_grade_pct", r3(max_grade)}, {"grade_warning", max_grade > 8.f}, {"weld_step_m", 0.0},
                {"undo_depth", ow.tx_cursor}};
    }

    if (op == "merge_junction") {
        const int a = req.value("spline_a", -1);
        const int b = req.value("spline_b", -1);
        const std::string mode = req.value("merge_mode", "T_JUNCTION");
        if (mode != "T_JUNCTION" && mode != "Y_INTERCHANGE" && mode != "ROUNDABOUT" && mode != "OVERPASS")
            return err_reply("invalid_merge_mode", "Valid merge modes", {"T_JUNCTION", "Y_INTERCHANGE", "ROUNDABOUT", "OVERPASS"});
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"spline_a", a}, {"spline_b", b}, {"merge_mode", mode}};
        const std::string before = serialize_open_world_layout_json(ow);
        if (!merge_road_junction(ow, a, b, mode, err)) return err_reply("merge_failed", err);
        commit_open_world_transaction(ow, "MCP: Merge Junction (" + mode + ")", before, false);
        return {{"ok", true}, {"merge_mode", mode}, {"spline_count", ow.highways.size()}, {"undo_depth", ow.tx_cursor}};
    }

    const int idx = req.value("index", -1);
    if (idx < 0 || idx >= int(ow.highways.size()))
        return err_reply("spline_not_found", "Provide valid spline index in [0, " + std::to_string(ow.highways.size()) + ")");

    if (op == "update") {
        const std::string mat = req.value("material", ow.highways[idx].material);
        const std::string gr = req.value("guardrail", ow.highways[idx].guardrail);
        if (!valid_mat(mat)) return err_reply("invalid_material", "Valid materials", {"tarmac_hwy", "tarmac_rural", "dirt", "concrete"});
        if (!valid_gr(gr)) return err_reply("invalid_guardrail", "Valid guardrails", {"none", "wbeam", "jersey", "auto"});
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_update", ow.highways[idx].name}};
        const std::string before = serialize_open_world_layout_json(ow);
        auto& h = ow.highways[idx];
        h.material = mat;
        h.guardrail = (gr == "wbeam") ? "w_beam" : gr;
        if (req.contains("shoulder_width")) h.shoulder_width = std::clamp(req["shoulder_width"].get<float>(), 3.f, 12.f);
        if (req.contains("closed")) h.closed = req["closed"].get<bool>();
        if (req.contains("width")) {
            const float w = std::clamp(req["width"].get<float>(), 12.f, 36.f);
            for (auto& pt : h.points) pt.width = w;
        }
        if (req.contains("bank_deg")) {
            const float bk = std::clamp(req["bank_deg"].get<float>(), -12.f, 12.f);
            for (auto& pt : h.points) pt.bank_deg = bk;
        }
        refresh_open_world_diagnostics(ow);
        commit_open_world_transaction(ow, "MCP: Update Road Spline " + h.name, before, false);
        return {{"ok", true}, {"name", h.name}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "delete") {
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_delete", ow.highways[idx].name}};
        const std::string before = serialize_open_world_layout_json(ow);
        const std::string nm = ow.highways[idx].name;
        ow.highways.erase(ow.highways.begin() + idx);
        refresh_open_world_diagnostics(ow);
        commit_open_world_transaction(ow, "MCP: Delete Road Spline " + nm, before, false);
        return {{"ok", true}, {"deleted", nm}, {"undo_depth", ow.tx_cursor}};
    }

    return err_reply("unknown_op", "Supported ops for editor_road_spline", {"create", "update", "merge_junction", "paint_path", "delete"});
}

// ------------------------------------------------------------------ 4. editor.terrain
Json handle_terrain(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    auto& ow = st.open_world;
    if (ow.layers.terrain.locked) return err_reply("layer_locked", "Terrain layer is locked");
    const std::string op = req.value("op", "");
    const bool dry_run = req.value("dry_run", false);

    ow.terrain.ensure_init(ow.terrain.extent_m);

    if (op == "conform_to_roads") {
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"op", "conform_to_roads"}};
        const std::string before = serialize_open_world_layout_json(ow);
        auto bh = ow.terrain.height_delta;
        auto bs = ow.terrain.surf_paint;
        conform_terrain_to_roads(ow);
        commit_open_world_transaction(ow, "MCP: Conform Terrain to Roads", before, true, std::move(bh), std::move(bs));
        return {{"ok", true}, {"op", "conform_to_roads"}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "set_biome_lighting") {
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"op", "set_biome_lighting"}};
        const std::string before = serialize_open_world_layout_json(ow);
        if (req.contains("fog_start_m")) ow.fog_start_m = std::max(50.f, req["fog_start_m"].get<float>());
        if (req.contains("fog_end_m")) ow.fog_end_m = std::max(ow.fog_start_m + 100.f, req["fog_end_m"].get<float>());
        commit_open_world_transaction(ow, "MCP: Set Biome Lighting", before, false);
        return {{"ok", true}, {"fog_start_m", r3(ow.fog_start_m)}, {"fog_end_m", r3(ow.fog_end_m)}, {"undo_depth", ow.tx_cursor}};
    }

    core::Vec3 center{0.f, 0.f, 0.f};
    if (!read_vec3(req, "pos", center)) return err_reply("missing_pos", "Provide pos: [x,y,z]");
    const float rad = std::clamp(req.value("radius_m", 65.f), 10.f, 400.f);
    const float str = std::clamp(req.value("strength", 4.f), 0.1f, 50.f);
    const float target_y = req.value("target_y", center.y);

    if (op == "sculpt" || op == "paint_surface" || op == "carve_tunnel") {
        TerrainBrushMode bm = TerrainBrushMode::Raise;
        std::uint8_t surf_id = 2;
        if (op == "paint_surface") {
            bm = TerrainBrushMode::SurfacePaint;
            const std::string surf = req.value("surface", "dirt");
            if (surf == "grass") surf_id = 5;
            else if (surf == "dirt" || surf == "mud_sand") surf_id = 2;
            else if (surf == "rock") surf_id = 14;
            else if (surf == "asphalt") surf_id = 0;
            else return err_reply("invalid_surface", "Valid surfaces", {"grass", "dirt", "mud_sand", "rock", "asphalt"});
        } else if (op == "carve_tunnel") {
            bm = TerrainBrushMode::Lower;
        } else {
            const std::string brush = req.value("brush", "raise");
            if (brush == "raise") bm = TerrainBrushMode::Raise;
            else if (brush == "lower") bm = TerrainBrushMode::Lower;
            else if (brush == "smooth") bm = TerrainBrushMode::Smooth;
            else if (brush == "flatten") bm = TerrainBrushMode::Flatten;
            else if (brush == "plateau") bm = TerrainBrushMode::Plateau;
            else if (brush == "ramp_to_height") bm = TerrainBrushMode::RampToHeight;
            else if (brush == "noise") bm = TerrainBrushMode::Noise;
            else return err_reply("invalid_brush", "Valid brushes",
                                  {"raise", "lower", "smooth", "flatten", "plateau", "ramp_to_height", "noise"});
        }

        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: terrain " + op, {center}, {}};
            return {{"ok", true}, {"dry_run", true}, {"op", op}, {"pos", jv3(center)}, {"radius_m", r3(rad)}};
        }

        const std::string before = serialize_open_world_layout_json(ow);
        auto bh = ow.terrain.height_delta;
        auto bs = ow.terrain.surf_paint;
        ow.terrain.apply_brush(bm, center.x, center.z, rad, str, target_y, surf_id);
        commit_open_world_transaction(ow, "MCP: Terrain " + op, before, true, std::move(bh), std::move(bs));
        return {{"ok", true}, {"op", op}, {"pos", jv3(center)}, {"radius_m", r3(rad)}, {"undo_depth", ow.tx_cursor}};
    }

    return err_reply("unknown_op", "Supported ops for editor_terrain",
                     {"conform_to_roads", "sculpt", "paint_surface", "carve_tunnel", "set_biome_lighting"});
}

// ------------------------------------------------------------------ 5. editor.scatter
Json handle_scatter(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    auto& ow = st.open_world;
    if (ow.layers.props.locked) return err_reply("layer_locked", "Props layer is locked");
    const std::string op = req.value("op", "");
    const bool dry_run = req.value("dry_run", false);

    static constexpr const char* kCats[] = {
        "barriers", "haybales", "tires", "barrels", "trees", "barns", "trailers", "billboards", "ramps"};
    auto cat_index = [](const std::string& c) -> int {
        for (int i = 0; i < 9; ++i) if (c == kCats[i]) return i;
        return -1;
    };

    if (op == "place") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos: [x,y,z]");
        const std::string cat = req.value("category", "barrels");
        if (cat_index(cat) < 0) return err_reply("invalid_category", "Valid categories",
                                                 {"barriers", "haybales", "tires", "barrels", "trees", "barns", "trailers", "billboards", "ramps"});
        const std::string cls = req.value("collision_class", (cat == "haybales" || cat == "barrels") ? "smashable" : "solid");
        if (cls != "solid" && cls != "smashable" && cls != "visual_only")
            return err_reply("invalid_collision_class", "Valid classes", {"solid", "smashable", "visual_only"});
        if (req.value("exclude_roads", true) && point_on_road_corridor(ow, pos.x, pos.z, 4.f))
            return err_reply("on_road_corridor", "Point lies on road deck and exclude_roads=true");
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_place", 1}, {"category", cat}};
        const std::string before = serialize_open_world_layout_json(ow);
        ow.custom_props.push_back({cat, cls, pos, req.value("yaw_deg", 0.f), req.value("scale", 1.f), req.value("ground_snap", true)});
        commit_open_world_transaction(ow, "MCP: Place Prop " + cat, before, false);
        return {{"ok", true}, {"placed", 1}, {"prop_index", ow.custom_props.size() - 1}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "brush") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos: [x,y,z]");
        const std::string cat = req.value("category", "trees");
        const int ci = cat_index(cat);
        if (ci < 0) return err_reply("invalid_category", "Valid categories",
                                     {"barriers", "haybales", "tires", "barrels", "trees", "barns", "trailers", "billboards", "ramps"});
        const std::string cls = req.value("collision_class", (cat == "haybales" || cat == "barrels" || cat == "trees") ? "smashable" : "solid");
        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: scatter " + cat, {pos}, {}};
            return {{"ok", true}, {"dry_run", true}, {"category", cat}, {"radius_m", req.value("radius_m", ow.scatter_radius_m)}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        ow.prop_category_idx = ci;
        ow.prop_collision_idx = (cls == "solid") ? 0 : (cls == "smashable" ? 1 : 2);
        ow.scatter_radius_m = std::clamp(req.value("radius_m", ow.scatter_radius_m), 10.f, 250.f);
        ow.scatter_spacing_m = std::clamp(req.value("spacing_m", ow.scatter_spacing_m), 4.f, 60.f);
        ow.scatter_exclude_roads = req.value("exclude_roads", true);
        const int placed = scatter_props_at(ow, pos.x, pos.z);
        commit_open_world_transaction(ow, "MCP: Scatter " + std::to_string(placed) + " " + cat, before, false);
        return {{"ok", true}, {"placed", placed}, {"total_props", ow.custom_props.size()}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "erase") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos: [x,y,z]");
        const float rad = std::clamp(req.value("radius_m", 40.f), 2.f, 500.f);
        int count = 0;
        for (const auto& p : ow.custom_props) {
            if (std::hypot(p.pos.x - pos.x, p.pos.z - pos.z) <= rad) ++count;
        }
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_erase", count}};
        const std::string before = serialize_open_world_layout_json(ow);
        ow.custom_props.erase(std::remove_if(ow.custom_props.begin(), ow.custom_props.end(), [&](const OwCustomProp& p) {
            return std::hypot(p.pos.x - pos.x, p.pos.z - pos.z) <= rad;
        }), ow.custom_props.end());
        commit_open_world_transaction(ow, "MCP: Erase " + std::to_string(count) + " Props", before, false);
        return {{"ok", true}, {"erased", count}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "save_prefab") {
        const std::string name = req.value("name", "");
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (name.empty() || !read_vec3(req, "pos", pos)) return err_reply("missing_args", "Provide name and pos:[x,y,z]");
        const float rad = std::clamp(req.value("radius_m", 40.f), 2.f, 300.f);
        OwPrefab pf{name, {}};
        for (const auto& p : ow.custom_props) {
            if (std::hypot(p.pos.x - pos.x, p.pos.z - pos.z) <= rad) {
                OwCustomProp rel = p;
                rel.pos = {p.pos.x - pos.x, p.pos.y - pos.y, p.pos.z - pos.z};
                pf.items.push_back(std::move(rel));
            }
        }
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"captured_items", pf.items.size()}};
        const std::string before = serialize_open_world_layout_json(ow);
        ow.prefabs.push_back(std::move(pf));
        commit_open_world_transaction(ow, "MCP: Save Prefab " + name, before, false);
        return {{"ok", true}, {"name", name}, {"item_count", ow.prefabs.back().items.size()}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "stamp_prefab") {
        const std::string name = req.value("name", "");
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (name.empty() || !read_vec3(req, "pos", pos)) return err_reply("missing_args", "Provide name and pos:[x,y,z]");
        const OwPrefab* found = nullptr;
        for (const auto& pf : ow.prefabs) if (pf.name == name) { found = &pf; break; }
        if (!found) return err_reply("prefab_not_found", "No prefab named " + name);
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_stamp", found->items.size()}};
        const std::string before = serialize_open_world_layout_json(ow);
        for (const auto& it : found->items) {
            OwCustomProp p = it;
            p.pos = {pos.x + it.pos.x, pos.y + it.pos.y, pos.z + it.pos.z};
            ow.custom_props.push_back(std::move(p));
        }
        commit_open_world_transaction(ow, "MCP: Stamp Prefab " + name, before, false);
        return {{"ok", true}, {"stamped", found->items.size()}, {"undo_depth", ow.tx_cursor}};
    }

    return err_reply("unknown_op", "Supported ops for editor_scatter", {"place", "brush", "erase", "save_prefab", "stamp_prefab"});
}

// ------------------------------------------------------------------ 6. editor.gameplay
Json handle_gameplay(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    auto& ow = st.open_world;
    const std::string op = req.value("op", "");
    const bool dry_run = req.value("dry_run", false);

    if (op == "add_spawn_cluster") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos:[x,y,z]");
        const int slots = std::clamp(req.value("slot_count", 16), 5, 128);
        const std::string mode_tag = req.value("mode_tag", "free_roam");
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"slot_count", slots}, {"mode_tag", mode_tag}};
        const std::string before = serialize_open_world_layout_json(ow);
        ow.spawn_clusters.push_back({req.value("name", "Spawn_" + std::to_string(ow.spawn_clusters.size() + 1)),
                                     mode_tag, pos, req.value("yaw_deg", 0.f), slots, req.value("ghost_sec", 4.f)});
        commit_open_world_transaction(ow, "MCP: Add Spawn Cluster (" + std::to_string(slots) + ")", before, false);
        return {{"ok", true}, {"cluster_index", ow.spawn_clusters.size() - 1}, {"slot_count", slots}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "paint_ai_path" || op == "add_ai_node") {
        if (ow.layers.ai_nodes.locked) return err_reply("layer_locked", "AI Nodes layer is locked");
        if (op == "add_ai_node") {
            core::Vec3 pos{0.f, 0.f, 0.f};
            if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos:[x,y,z]");
            if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_add", 1}};
            const std::string before = serialize_open_world_layout_json(ow);
            OwCustomAiNode nd;
            nd.pos = pos;
            nd.speed_mps = req.value("speed_mps", 32.f);
            nd.width_m = req.value("width_m", 14.f);
            nd.tag = req.value("tag", "CRUISE");
            nd.one_way = req.value("one_way", false);
            nd.jump_hint = req.value("jump_hint", false);
            nd.offroad_shortcut = req.value("offroad_shortcut", false);
            ow.custom_ai_nodes.push_back(std::move(nd));
            commit_open_world_transaction(ow, "MCP: Add AI Node", before, false);
            return {{"ok", true}, {"node_index", ow.custom_ai_nodes.size() - 1}, {"undo_depth", ow.tx_cursor}};
        }
        if (!req.contains("points") || !req["points"].is_array() || req["points"].size() < 2)
            return err_reply("invalid_points", "Provide points: [[x,y,z], ...]");
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"would_add_nodes", req["points"].size()}};
        const std::string before = serialize_open_world_layout_json(ow);
        const bool one_way = req.value("one_way", false);
        const int base = int(ow.custom_ai_nodes.size());
        for (size_t i = 0; i < req["points"].size(); ++i) {
            const auto& jp = req["points"][i];
            OwCustomAiNode nd;
            nd.pos = {jp[0].get<float>(), jp[1].get<float>(), jp[2].get<float>()};
            nd.speed_mps = req.value("speed_mps", 32.f);
            nd.width_m = req.value("width_m", 14.f);
            nd.tag = req.value("tag", "CRUISE");
            nd.one_way = one_way;
            if (i + 1 < req["points"].size()) nd.links.push_back(base + int(i) + 1);
            if (!one_way && i > 0) nd.links.push_back(base + int(i) - 1);
            ow.custom_ai_nodes.push_back(std::move(nd));
        }
        commit_open_world_transaction(ow, "MCP: Paint AI Path (" + std::to_string(req["points"].size()) + " nodes)", before, false);
        return {{"ok", true}, {"added_nodes", req["points"].size()}, {"first_index", base}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "link_ai_nodes") {
        const int from = req.value("from", -1), to = req.value("to", -1);
        if (from < 0 || from >= int(ow.custom_ai_nodes.size()) || to < 0 || to >= int(ow.custom_ai_nodes.size()))
            return err_reply("invalid_node_index", "from/to out of bounds");
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"from", from}, {"to", to}};
        const std::string before = serialize_open_world_layout_json(ow);
        auto& lks = ow.custom_ai_nodes[from].links;
        if (std::find(lks.begin(), lks.end(), to) == lks.end()) lks.push_back(to);
        if (!req.value("one_way", false)) {
            auto& rlks = ow.custom_ai_nodes[to].links;
            if (std::find(rlks.begin(), rlks.end(), from) == rlks.end()) rlks.push_back(from);
        }
        commit_open_world_transaction(ow, "MCP: Link AI Nodes", before, false);
        return {{"ok", true}, {"from", from}, {"to", to}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "add_arena") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos:[x,y,z]");
        const std::string kind = req.value("event_kind", "figure8_jump");
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"event_kind", kind}};
        const std::string before = serialize_open_world_layout_json(ow);
        ow.ambient_arenas.push_back({req.value("name", "ARENA_" + std::to_string(ow.ambient_arenas.size() + 1)),
                                     kind, req.value("roster", "random_retail"), pos,
                                     std::clamp(req.value("radius_m", 95.f), 35.f, 350.f),
                                     std::clamp(req.value("car_count", 16), 4, 24),
                                     !req.value("hostile_demo", false)});
        commit_open_world_transaction(ow, "MCP: Add Ambient Arena " + ow.ambient_arenas.back().name, before, false);
        return {{"ok", true}, {"arena_index", ow.ambient_arenas.size() - 1}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "add_ai_behavior") {
        const std::string beh = req.value("behavior", "highway_cruiser");
        if (beh != "highway_cruiser" && beh != "street_racer" && beh != "venue_arena" && beh != "parked_meet")
            return err_reply("invalid_behavior", "Valid behaviors", {"highway_cruiser", "street_racer", "venue_arena", "parked_meet"});
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"behavior", beh}};
        const std::string before = serialize_open_world_layout_json(ow);
        ow.ai_behaviors.push_back({req.value("zone_name", "County"), beh, req.value("roster", "random"),
                                   std::clamp(req.value("aggression", 0.25f), 0.f, 1.f),
                                   std::clamp(req.value("rubber_band", 0.f), 0.f, 1.f),
                                   std::clamp(req.value("speed_mult", 1.f), 0.4f, 1.8f),
                                   req.value("hostile_demo", false)});
        commit_open_world_transaction(ow, "MCP: Add AI Behavior " + beh, before, false);
        return {{"ok", true}, {"behavior_index", ow.ai_behaviors.size() - 1}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "add_trigger") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos:[x,y,z]");
        const std::string kind = req.value("kind", "checkpoint");
        if (kind != "checkpoint" && kind != "finish_gate" && kind != "jump_zone" && kind != "drift_zone" &&
            kind != "repair_pad" && kind != "speed_trap" && kind != "oob_reset")
            return err_reply("invalid_trigger_kind", "Valid trigger kinds",
                             {"checkpoint", "finish_gate", "jump_zone", "drift_zone", "repair_pad", "speed_trap", "oob_reset"});
        if (dry_run) return {{"ok", true}, {"dry_run", true}, {"kind", kind}};
        const std::string before = serialize_open_world_layout_json(ow);
        OwTrigger tr;
        tr.name = req.value("name", kind + "_" + std::to_string(ow.triggers.size() + 1));
        tr.kind = kind;
        tr.pos = pos;
        read_vec3(req, "half_extents", tr.half_extents);
        tr.yaw_deg = req.value("yaw_deg", 0.f);
        ow.triggers.push_back(std::move(tr));
        commit_open_world_transaction(ow, "MCP: Add Trigger " + ow.triggers.back().name, before, false);
        return {{"ok", true}, {"trigger_index", ow.triggers.size() - 1}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "set_layer") {
        const std::string layer = req.value("layer", "");
        OwLayerFlags* lf = (layer == "terrain") ? &ow.layers.terrain
                         : (layer == "roads") ? &ow.layers.roads
                         : (layer == "props") ? &ow.layers.props
                         : (layer == "ai_nodes") ? &ow.layers.ai_nodes
                         : (layer == "collision") ? &ow.layers.collision : nullptr;
        if (!lf) return err_reply("invalid_layer", "Valid layers", {"terrain", "roads", "props", "ai_nodes", "collision"});
        if (req.contains("locked")) lf->locked = req["locked"].get<bool>();
        if (req.contains("hidden")) lf->hidden = req["hidden"].get<bool>();
        if (layer == "ai_nodes") st.layer_show_ai_graph = !lf->hidden;
        if (layer == "collision") st.layer_show_collision = !lf->hidden;
        return {{"ok", true}, {"layer", layer}, {"locked", lf->locked}, {"hidden", lf->hidden}};
    }

    return err_reply("unknown_op", "Supported ops for editor_gameplay",
                     {"add_spawn_cluster", "paint_ai_path", "add_ai_node", "link_ai_nodes",
                      "add_arena", "add_ai_behavior", "add_trigger", "set_layer"});
}

// ------------------------------------------------------------------ 7. editor.undo_redo
Json handle_undo_redo(EditorState& st, const Json& req) {
    const std::string op = req.value("op", "undo");
    const int steps = std::clamp(req.value("steps", 1), 1, 50);
    auto& ow = st.open_world;
    std::string last_lbl;
    int performed = 0;

    if (ow.active) {
        for (int i = 0; i < steps; ++i) {
            const bool ok = (op == "redo") ? redo_open_world_transaction(ow, last_lbl)
                                           : undo_open_world_transaction(ow, last_lbl);
            if (!ok) break;
            ++performed;
        }
        return {{"ok", true}, {"op", op}, {"performed", performed}, {"top_label", last_lbl},
                {"undo_depth", ow.tx_cursor}, {"redo_depth", ow.tx_undo.size() - ow.tx_cursor}, {"dirty", ow.dirty}};
    }

    core::TrackWorld* w = sync_active_world();
    for (int i = 0; i < steps; ++i) {
        const bool ok = (op == "redo") ? st.undo.redo(w, st.barrier_heights, last_lbl)
                                       : st.undo.undo(w, st.barrier_heights, last_lbl);
        if (!ok) break;
        ++performed;
    }
    return {{"ok", true}, {"op", op}, {"performed", performed}, {"top_label", last_lbl},
            {"undo_depth", st.undo.cursor()}, {"redo_depth", st.undo.count() - st.undo.cursor()}, {"dirty", st.dirty}};
}

// ------------------------------------------------------------------ 8. editor.recook_and_drive
Json handle_recook_and_drive(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    const bool enter_pie_flag = req.value("drive", false);
    const auto t0 = std::chrono::steady_clock::now();
    const bool ok = recook_open_world(st.open_world, enter_pie_flag);
    const double total_ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    const auto& aud = st.open_world.last_audit;
    return {
        {"ok", ok},
        {"cook_ms", r3(aud.cook_ms)},
        {"reload_ms", r3(std::max(0.0, total_ms - aud.cook_ms))},
        {"passed", aud.passed},
        {"void_gaps", aud.void_gaps},
        {"terrain_clips", aud.terrain_clips},
        {"portal_snaps", aud.portal_snaps},
        {"spawns", aud.spawns},
        {"spawns_missed", aud.spawns_missed},
        {"worst_seam_step_m", r3(aud.worst_seam_step_m)},
        {"sha256", aud.sha256},
        {"summary", aud.summary},
    };
}

// ------------------------------------------------------------------ 9. editor.batch_transform
Json handle_batch_transform(EditorState& st, const Json& req) {
    std::string err;
    if (!ensure_open_world_loaded(st, err)) return err_reply("no_open_world", err);
    auto& ow = st.open_world;
    const std::string op = req.value("op", "");
    const bool dry_run = req.value("dry_run", false);

    if (op == "dress_road") {
        const float lamp_spacing = std::clamp(req.value("lamp_spacing_m", 75.f), 25.f, 200.f);
        const int spline_idx = req.value("spline_index", -1);
        std::vector<OwCustomProp> to_add;
        for (int hi = 0; hi < int(ow.highways.size()); ++hi) {
            if (spline_idx >= 0 && hi != spline_idx) continue;
            const auto& h = ow.highways[hi];
            for (size_t i = 0; i + 1 < h.points.size(); ++i) {
                const auto& a = h.points[i];
                const auto& b = h.points[i + 1];
                const float dx = b.pos.x - a.pos.x, dz = b.pos.z - a.pos.z;
                const float len = std::hypot(dx, dz);
                if (len < lamp_spacing) continue;
                const float tx = dx / len, tz = dz / len;
                const float rx = tz, rz = -tx;
                const float yaw = float(std::atan2(tx, tz) * 180.0 / 3.1415926535);
                const int steps = std::max(1, int(len / lamp_spacing));
                for (int k = 1; k < steps; ++k) {
                    const float t = float(k) / float(steps);
                    const float side = (k & 1) ? 1.f : -1.f;
                    const float off = a.width * 0.5f + 2.5f;
                    to_add.push_back({"lamps", "solid",
                                      {a.pos.x + dx * t + rx * off * side, a.pos.y + (b.pos.y - a.pos.y) * t,
                                       a.pos.z + dz * t + rz * off * side},
                                      yaw + (side > 0 ? -90.f : 90.f), 1.f, true});
                }
            }
        }
        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: dress_road +" + std::to_string(to_add.size()) + " props", {}, {}};
            for (const auto& p : to_add) ow.dry_run_preview.highlight_points.push_back(p.pos);
            return {{"ok", true}, {"dry_run", true}, {"would_add", to_add.size()}, {"undo_depth", ow.tx_cursor}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        ow.custom_props.insert(ow.custom_props.end(), to_add.begin(), to_add.end());
        commit_open_world_transaction(ow, "MCP: Dress Road (" + std::to_string(to_add.size()) + " props)", before, false);
        return {{"ok", true}, {"added", to_add.size()}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "swap_theme") {
        const std::string new_mat = req.value("road_material", "");
        const bool has_relight = req.contains("relight_daytime");
        int changed_splines = 0, changed_regions = 0;
        if (dry_run) {
            if (!new_mat.empty()) changed_splines = int(ow.highways.size());
            if (has_relight) changed_regions = int(ow.regions.size());
            return {{"ok", true}, {"dry_run", true}, {"would_update_splines", changed_splines},
                    {"would_update_regions", changed_regions}, {"undo_depth", ow.tx_cursor}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        if (!new_mat.empty()) {
            for (auto& h : ow.highways) { h.material = new_mat; ++changed_splines; }
        }
        if (has_relight) {
            const bool rel = req["relight_daytime"].get<bool>();
            for (auto& r : ow.regions) { r.relight_daytime = rel; ++changed_regions; }
        }
        commit_open_world_transaction(ow, "MCP: Swap Theme", before, false);
        return {{"ok", true}, {"updated_splines", changed_splines}, {"updated_regions", changed_regions}, {"undo_depth", ow.tx_cursor}};
    }

    if (op == "cleanup") {
        int smashable_fixes = 0, snapped_props = 0;
        std::vector<core::Vec3> pts;
        for (const auto& p : ow.custom_props) {
            if ((p.category == "haybales" || p.category == "barrels") && p.collision_class == "solid") {
                ++smashable_fixes;
                pts.push_back(p.pos);
            }
            if (!p.ground_snap) {
                ++snapped_props;
                pts.push_back(p.pos);
            }
        }
        if (dry_run) {
            ow.dry_run_preview = {true, "Dry-run: cleanup", std::move(pts), {}};
            return {{"ok", true}, {"dry_run", true}, {"would_fix_smashable", smashable_fixes},
                    {"would_snap_floating", snapped_props}, {"undo_depth", ow.tx_cursor}};
        }
        const std::string before = serialize_open_world_layout_json(ow);
        for (auto& p : ow.custom_props) {
            if ((p.category == "haybales" || p.category == "barrels") && p.collision_class == "solid") {
                p.collision_class = "smashable";
            }
            if (!p.ground_snap) {
                const auto gy = query_ground_height(p.pos.x, p.pos.z);
                if (gy) p.pos.y = *gy - 0.15f;
                p.ground_snap = true;
            }
        }
        commit_open_world_transaction(ow, "MCP: Cleanup Props", before, false);
        return {{"ok", true}, {"fixed_smashable", smashable_fixes}, {"snapped_floating", snapped_props}, {"undo_depth", ow.tx_cursor}};
    }

    return err_reply("unknown_op", "Supported ops for editor_batch_transform", {"dress_road", "swap_theme", "cleanup"});
}

// ------------------------------------------------------------------ 10. editor.stunt_calc
Json handle_stunt_calc(EditorState& st, const Json& req) {
    core::Vec3 launch{0.f, 0.f, 0.f}, landing{0.f, 0.f, 0.f};
    if (!read_vec3(req, "launch_pos", launch) || !read_vec3(req, "landing_pos", landing))
        return err_reply("missing_positions", "Provide launch_pos:[x,y,z] and landing_pos:[x,y,z]");
    const std::string veh = req.value("vehicle", "sedan");
    const float mph = std::clamp(req.value("speed_mph", 90.f), 15.f, 220.f);
    const StuntSolution sol = solve_stunt_jump(launch, landing, veh, mph);
    bool placed = false;
    if (req.value("place_ramps", false) && sol.feasible && !req.value("dry_run", false)) {
        std::string err;
        if (ensure_open_world_loaded(st, err)) {
            auto& ow = st.open_world;
            const std::string before = serialize_open_world_layout_json(ow);
            const float yaw = float(std::atan2(landing.x - launch.x, landing.z - launch.z) * 180.0 / 3.1415926535);
            const float scl = std::clamp(sol.ramp_length_m / 28.f, 0.6f, 2.0f);
            ow.custom_props.push_back({"ramps", "solid", launch, yaw, scl, true});
            ow.custom_props.push_back({"ramps", "solid", landing, yaw + 180.f, scl, true});
            commit_open_world_transaction(ow, "MCP: Place Stunt Jump Ramps", before, false);
            placed = true;
        }
    }
    return {
        {"ok", true},
        {"feasible", sol.feasible},
        {"gap_m", r3(sol.gap_m)},
        {"delta_y_m", r3(sol.delta_y_m)},
        {"launch_angle_deg", r3(sol.launch_angle_deg)},
        {"ramp_height_m", r3(sol.ramp_height_m)},
        {"ramp_length_m", r3(sol.ramp_length_m)},
        {"runup_length_m", r3(sol.runup_length_m)},
        {"landing_downslope_deg", r3(sol.landing_downslope_deg)},
        {"apex_height_m", r3(sol.apex_height_m)},
        {"airtime_sec", r3(sol.airtime_sec)},
        {"placed_ramps", placed},
        {"note", sol.note},
    };
}

// ------------------------------------------------------------------ 11. editor.camera_capture
Json handle_camera_capture(EditorState& st, const Json& req) {
    core::Vec3 pos = st.camera.pos;
    if (read_vec3(req, "pos", pos)) {
        st.camera.pos = pos;
    } else if (req.contains("portal_index") && st.open_world.active) {
        const auto portals = extract_portal_sockets(st.open_world);
        const int pi = req["portal_index"].get<int>();
        if (pi < 0 || pi >= int(portals.size())) return err_reply("invalid_portal_index", "Out of bounds");
        st.camera.pos = {portals[pi].center.x, portals[pi].center.y + 1.4f, portals[pi].center.z};
        st.camera.yaw_deg = float(std::atan2(portals[pi].tangent.x, portals[pi].tangent.z) * 180.0 / 3.1415926535);
        st.camera.pitch_deg = -4.f;
    }
    if (req.contains("yaw_deg")) st.camera.yaw_deg = req["yaw_deg"].get<float>();
    if (req.contains("pitch_deg")) st.camera.pitch_deg = req["pitch_deg"].get<float>();
    const std::string mode = req.value("mode", "lit");
    st.layer_show_collision = (mode == "collision_overlay" || mode == "diff_visual_no_collision" || mode == "diff_invisible_wall");
    return {
        {"ok", true},
        {"mode", mode},
        {"pose", {{"pos", jv3(st.camera.pos)}, {"yaw_deg", r3(st.camera.yaw_deg)}, {"pitch_deg", r3(st.camera.pitch_deg)}}},
    };
}

// ------------------------------------------------------------------ 12. editor.issue_pins
Json handle_issue_pins(EditorState& st, const Json& req) {
    auto& ow = st.open_world;
    const std::string op = req.value("op", "list");
    if (op == "add") {
        core::Vec3 pos{0.f, 0.f, 0.f};
        if (!read_vec3(req, "pos", pos)) return err_reply("missing_pos", "Provide pos:[x,y,z]");
        OwIssuePin pin;
        pin.id = ow.next_pin_id++;
        pin.severity = req.value("severity", "warn");
        pin.category = req.value("category", "seam");
        pin.message = req.value("message", "Issue detected");
        pin.pos = pos;
        ow.issue_pins.push_back(pin);
        return {{"ok", true}, {"id", pin.id}, {"total_pins", ow.issue_pins.size()}};
    }
    if (op == "list") {
        Json arr = Json::array();
        for (const auto& p : ow.issue_pins) {
            arr.push_back({{"id", p.id}, {"severity", p.severity}, {"category", p.category},
                           {"message", p.message}, {"pos", jv3(p.pos)}, {"resolved", p.resolved}});
        }
        return {{"ok", true}, {"total", ow.issue_pins.size()}, {"pins", std::move(arr)}};
    }
    if (op == "focus") {
        const std::uint32_t id = req.value("id", 0u);
        for (const auto& p : ow.issue_pins) {
            if (p.id == id) {
                st.camera.pos = {p.pos.x, p.pos.y + 12.f, p.pos.z - 22.f};
                st.camera.pitch_deg = -26.f;
                return {{"ok", true}, {"focused_id", id}, {"pos", jv3(p.pos)}};
            }
        }
        return err_reply("pin_not_found", "No issue pin with that id");
    }
    if (op == "resolve") {
        const std::uint32_t id = req.value("id", 0u);
        for (auto& p : ow.issue_pins) {
            if (p.id == id) { p.resolved = true; return {{"ok", true}, {"resolved_id", id}}; }
        }
        return err_reply("pin_not_found", "No issue pin with that id");
    }
    if (op == "clear") {
        const size_t n = ow.issue_pins.size();
        ow.issue_pins.clear();
        ow.dry_run_preview.active = false;
        return {{"ok", true}, {"cleared", n}};
    }
    return err_reply("unknown_op", "Supported ops for editor_issue_pins", {"add", "list", "focus", "resolve", "clear"});
}

std::string execute_on_main_thread(const std::string& req_json) {
    Json req = Json::parse(req_json, nullptr, false);
    if (!req.is_object()) return err_reply("invalid_json", "Expected JSON object").dump();

    EditorState& st = state();
    if (st.mode == EditorMode::Closed) {
        return err_reply("editor_inactive", "Open the World Editor first (press F8 or launch with EOD_START_WORLD_EDITOR=1)").dump();
    }

    const std::string cmd = req.value("cmd", "");
    Json reply;
    if (cmd == "editor.inspect")              reply = handle_inspect(st, req);
    else if (cmd == "editor.region")          reply = handle_region(st, req);
    else if (cmd == "editor.road_spline")     reply = handle_road_spline(st, req);
    else if (cmd == "editor.terrain")         reply = handle_terrain(st, req);
    else if (cmd == "editor.scatter")         reply = handle_scatter(st, req);
    else if (cmd == "editor.gameplay")        reply = handle_gameplay(st, req);
    else if (cmd == "editor.undo_redo")       reply = handle_undo_redo(st, req);
    else if (cmd == "editor.recook_and_drive") reply = handle_recook_and_drive(st, req);
    else if (cmd == "editor.batch_transform") reply = handle_batch_transform(st, req);
    else if (cmd == "editor.stunt_calc")      reply = handle_stunt_calc(st, req);
    else if (cmd == "editor.camera_capture")  reply = handle_camera_capture(st, req);
    else if (cmd == "editor.issue_pins")      reply = handle_issue_pins(st, req);
    else reply = err_reply("unknown_editor_cmd", "Unknown command: " + cmd);

    return reply.dump();
}

}  // namespace

std::string submit_editor_mcp_json(const std::string& request_json, int timeout_ms) {
    auto op = std::make_shared<PendingMcpOp>();
    op->req_json = request_json;
    {
        auto& q = bridge_queue();
        std::lock_guard<std::mutex> lk(q.mu);
        if (q.queue.size() >= kMaxQueueDepth) {
            return err_reply("editor_queue_full", "Too many concurrent editor MCP requests").dump();
        }
        q.queue.push_back(op);
    }
    std::unique_lock<std::mutex> lk(op->mu);
    const bool finished = op->cv.wait_for(lk, std::chrono::milliseconds(std::clamp(timeout_ms, 50, 30000)),
                                          [&] { return op->done; });
    if (!finished) {
        return err_reply("editor_timeout", "Main UI thread did not drain editor MCP command within timeout").dump();
    }
    return op->reply_json;
}

void drain_editor_mcp_commands() {
    std::deque<std::shared_ptr<PendingMcpOp>> batch;
    {
        auto& q = bridge_queue();
        std::lock_guard<std::mutex> lk(q.mu);
        if (q.queue.empty()) return;
        batch.swap(q.queue);
    }
    for (auto& op : batch) {
        std::string rep = execute_on_main_thread(op->req_json);
        {
            std::lock_guard<std::mutex> lk(op->mu);
            op->reply_json = std::move(rep);
            op->done = true;
        }
        op->cv.notify_one();
    }
}

}  // namespace eod::editor
