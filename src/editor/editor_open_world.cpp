// Native C++20 Open-World Layout, 3D Road Spline, Terrain Sculpt/Paint, Forge Asset Brush,
// AI Node Graph, Ambient Venue Arena, and 1-Click In-Process Re-Cook implementation.
#include "editor/editor_open_world.h"
#include "editor/editor_state.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <system_error>

#include "core/engine.h"
#include "open_world.h"
#include "platform/file_io.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

namespace eod::editor {

namespace fs = std::filesystem;
using Json = nlohmann::json;

namespace {

constexpr const char* kPropCategories[] = {
    "barriers", "haybales", "tires", "barrels", "trees", "barns", "trailers", "billboards", "ramps",
};
constexpr const char* kCollisionClasses[] = {
    "solid", "smashable", "visual_only",
};

std::uint64_t fnv1a64_str(const std::string& s) {
    std::uint64_t h = 14695981039346656037ULL;
    for (unsigned char c : s) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return h;
}

float dist_point_to_seg_xz(float px, float pz, float ax, float az, float bx, float bz) {
    const float vx = bx - ax, vz = bz - az;
    const float wx = px - ax, wz = pz - az;
    const float len2 = vx * vx + vz * vz;
    if (len2 < 1e-6f) return std::hypot(wx, wz);
    const float t = std::clamp((wx * vx + wz * vz) / len2, 0.f, 1.f);
    return std::hypot(px - (ax + t * vx), pz - (az + t * vz));
}

bool write_file_atomic(const fs::path& target, const std::string& data, std::string& err) {
    std::error_code ec;
    fs::create_directories(target.parent_path(), ec);
    const fs::path tmp = target.string() + ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) {
            err = "cannot write " + tmp.string();
            return false;
        }
        out.write(data.data(), std::streamsize(data.size()));
        if (!out) {
            err = "short write to " + tmp.string();
            return false;
        }
    }
    fs::rename(tmp, target, ec);
    if (ec) {
        fs::remove(target, ec);
        ec.clear();
        fs::rename(tmp, target, ec);
        if (ec) {
            err = "atomic rename failed: " + ec.message();
            return false;
        }
    }
    return true;
}

}  // namespace

// ------------------------------------------------------------------ OwTerrainDelta
void OwTerrainDelta::ensure_init(float extent) {
    if (initialized && height_delta.size() == size_t(kGridN + 1) * size_t(kGridN + 1)) return;
    extent_m = std::max(500.f, extent);
    height_delta.assign(size_t(kGridN + 1) * size_t(kGridN + 1), 0.f);
    surf_paint.assign(size_t(kGridN) * size_t(kGridN), 0xFFu);
    initialized = true;
    dirty = false;
}

bool OwTerrainDelta::load_from(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    nk::TerrainDeltaHeader hdr{};
    in.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (!in || std::memcmp(hdr.magic, "EODTDLT1", 8) != 0 || hdr.grid_n != kGridN || hdr.extent_m < 100.f)
        return false;
    const size_t vcnt = size_t(kGridN + 1) * size_t(kGridN + 1);
    const size_t ccnt = size_t(kGridN) * size_t(kGridN);
    height_delta.resize(vcnt);
    surf_paint.resize(ccnt, 0xFFu);
    in.read(reinterpret_cast<char*>(height_delta.data()), std::streamsize(vcnt * sizeof(float)));
    in.read(reinterpret_cast<char*>(surf_paint.data()), std::streamsize(ccnt));
    if (!in) {
        height_delta.clear();
        surf_paint.clear();
        initialized = false;
        return false;
    }
    extent_m = hdr.extent_m;
    initialized = true;
    dirty = false;
    return true;
}

bool OwTerrainDelta::save_to(const fs::path& path) const {
    if (!initialized || height_delta.size() != size_t(kGridN + 1) * size_t(kGridN + 1)) return false;
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    const fs::path tmp = path.string() + ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        nk::TerrainDeltaHeader hdr{};
        std::memcpy(hdr.magic, "EODTDLT1", 8);
        hdr.grid_n = kGridN;
        hdr.extent_m = extent_m;
        out.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));
        out.write(reinterpret_cast<const char*>(height_delta.data()),
                  std::streamsize(height_delta.size() * sizeof(float)));
        out.write(reinterpret_cast<const char*>(surf_paint.data()), std::streamsize(surf_paint.size()));
        if (!out) return false;
    }
    fs::rename(tmp, path, ec);
    if (ec) {
        fs::remove(path, ec);
        ec.clear();
        fs::rename(tmp, path, ec);
    }
    return !ec;
}

float OwTerrainDelta::sample_delta(float wx, float wz) const {
    if (!initialized || height_delta.empty()) return 0.f;
    const float step = (2.f * extent_m) / float(kGridN);
    const float fx = std::clamp((wx + extent_m) / step, 0.f, float(kGridN) - 1e-3f);
    const float fz = std::clamp((wz + extent_m) / step, 0.f, float(kGridN) - 1e-3f);
    const std::uint32_t ix = std::uint32_t(fx), iz = std::uint32_t(fz);
    const float tx = fx - ix, tz = fz - iz;
    const size_t stride = size_t(kGridN) + 1;
    const float h00 = height_delta[iz * stride + ix];
    const float h10 = height_delta[iz * stride + ix + 1];
    const float h01 = height_delta[(iz + 1) * stride + ix];
    const float h11 = height_delta[(iz + 1) * stride + ix + 1];
    return (h00 * (1.f - tx) + h10 * tx) * (1.f - tz) + (h01 * (1.f - tx) + h11 * tx) * tz;
}

void OwTerrainDelta::apply_brush(TerrainBrushMode mode, float wx, float wz, float radius_m, float strength,
                                 float flatten_target_y, std::uint8_t paint_surface_id) {
    ensure_init(extent_m);
    const float step = (2.f * extent_m) / float(kGridN);
    const int rad_cells = std::max(1, int(std::ceil(radius_m / step)));
    const int cx = int(std::round((wx + extent_m) / step));
    const int cz = int(std::round((wz + extent_m) / step));
    const size_t stride = size_t(kGridN) + 1;

    if (mode == TerrainBrushMode::SurfacePaint) {
        for (int gz = std::max(0, cz - rad_cells); gz <= std::min(int(kGridN) - 1, cz + rad_cells); ++gz) {
            const float z = -extent_m + (gz + 0.5f) * step;
            for (int gx = std::max(0, cx - rad_cells); gx <= std::min(int(kGridN) - 1, cx + rad_cells); ++gx) {
                const float x = -extent_m + (gx + 0.5f) * step;
                if (std::hypot(x - wx, z - wz) <= radius_m) {
                    surf_paint[size_t(gz) * kGridN + size_t(gx)] = paint_surface_id;
                    dirty = true;
                }
            }
        }
        return;
    }

    std::vector<float> smooth_copy;
    if (mode == TerrainBrushMode::Smooth) smooth_copy = height_delta;

    for (int gz = std::max(0, cz - rad_cells); gz <= std::min(int(kGridN), cz + rad_cells); ++gz) {
        const float z = -extent_m + gz * step;
        for (int gx = std::max(0, cx - rad_cells); gx <= std::min(int(kGridN), cx + rad_cells); ++gx) {
            const float x = -extent_m + gx * step;
            const float d = std::hypot(x - wx, z - wz);
            if (d > radius_m) continue;
            const float t = 1.f - (d / radius_m);
            const float falloff = t * t * (3.f - 2.f * t);
            float& h = height_delta[size_t(gz) * stride + size_t(gx)];
            switch (mode) {
                case TerrainBrushMode::Raise:
                    h = std::clamp(h + strength * falloff, -80.f, 160.f);
                    break;
                case TerrainBrushMode::Lower:
                    h = std::clamp(h - strength * falloff, -80.f, 160.f);
                    break;
                case TerrainBrushMode::Flatten:
                    h = h + (flatten_target_y - h) * std::clamp(falloff * 0.35f, 0.f, 1.f);
                    break;
                case TerrainBrushMode::Smooth: {
                    float sum = 0.f;
                    int cnt = 0;
                    for (int dz = -1; dz <= 1; ++dz) {
                        for (int dx = -1; dx <= 1; ++dx) {
                            const int nx = std::clamp(gx + dx, 0, int(kGridN));
                            const int nz = std::clamp(gz + dz, 0, int(kGridN));
                            sum += smooth_copy[size_t(nz) * stride + size_t(nx)];
                            ++cnt;
                        }
                    }
                    h = h + ((sum / float(cnt)) - h) * std::clamp(falloff * 0.5f, 0.f, 1.f);
                    break;
                }
                case TerrainBrushMode::Plateau: {
                    const float flat_t = std::clamp((1.f - d / radius_m) * 2.f, 0.f, 1.f);
                    h = h + (flatten_target_y - h) * flat_t * 0.65f;
                    break;
                }
                case TerrainBrushMode::RampToHeight: {
                    h = h + (flatten_target_y - h) * std::clamp(falloff * 0.45f, 0.f, 1.f);
                    break;
                }
                case TerrainBrushMode::Noise: {
                    const float n = std::sin(x * 0.043f + z * 0.029f) * std::cos(x * 0.019f - z * 0.037f);
                    h = std::clamp(h + n * strength * falloff, -80.f, 160.f);
                    break;
                }
                default:
                    break;
            }
            dirty = true;
        }
    }
}

// ------------------------------------------------------------------ Layout Discovery & I/O
fs::path default_open_world_layout_path() {
    std::error_code ec;
    const fs::path candidates[] = {
        fs::current_path(ec) / "config" / "open_world_layout.json",
        engine::cooked_dir().parent_path() / "config" / "open_world_layout.json",
        editor_projects_dir() / "open_world_layout.json",
    };
    for (const auto& p : candidates) {
        if (!p.empty() && fs::exists(p, ec)) return p;
    }
    return candidates[0];
}

bool load_open_world_layout(OpenWorldDoc& doc, const fs::path& path, std::string& out_err) {
    std::ifstream in(path);
    if (!in) {
        out_err = "Cannot open layout JSON: " + path.string();
        return false;
    }
    Json j;
    try {
        j = Json::parse(in);
    } catch (const std::exception& e) {
        out_err = std::string("JSON parse error: ") + e.what();
        return false;
    }

    doc = OpenWorldDoc{};
    doc.active = true;
    doc.layout_path = path;
    doc.world_name = j.value("world_name", "REDWOOD_COUNTY");
    doc.layout_mode = j.value("layout_mode", "multi_highway");
    doc.valley_floor_y = j.value("valley_floor_y", -114.f);
    if (j.contains("fog") && j["fog"].is_object()) {
        doc.fog_start_m = j["fog"].value("start_m", 450.f);
        doc.fog_end_m = j["fog"].value("end_m", 2800.f);
    }

    for (const Json& r : j.value("regions", Json::array())) {
        OwRegion reg;
        reg.region_id = r.value("region_id", int(doc.regions.size()) + 1);
        reg.name = r.value("name", "HOMEBASE");
        if (r.contains("translation") && r["translation"].size() >= 3) {
            reg.translation = {r["translation"][0].get<float>(), r["translation"][1].get<float>(),
                               r["translation"][2].get<float>()};
        }
        reg.yaw_deg = r.value("yaw_deg", 0.f);
        reg.relight_daytime = r.value("relight_daytime", false);
        reg.trim_padding_m = r.value("trim_padding_m", 0.f);
        if (r.contains("portal") && r["portal"].is_object()) {
            const Json& pt = r["portal"];
            if (pt.contains("world_pos") && pt["world_pos"].size() >= 3) {
                reg.has_portal = true;
                reg.portal_pos = {pt["world_pos"][0].get<float>(), pt["world_pos"][1].get<float>(),
                                  pt["world_pos"][2].get<float>()};
                reg.portal_width = pt.value("road_width", 22.f);
                if (pt.contains("world_tangent") && pt["world_tangent"].size() >= 3) {
                    reg.portal_tangent = {pt["world_tangent"][0].get<float>(), pt["world_tangent"][1].get<float>(),
                                          pt["world_tangent"][2].get<float>()};
                }
            }
        }
        for (const Json& cv : r.value("cutout_volumes", Json::array())) {
            OwCutoutVolume c;
            if (cv.contains("center") && cv["center"].size() >= 3)
                c.center = {cv["center"][0].get<float>(), cv["center"][1].get<float>(), cv["center"][2].get<float>()};
            if (cv.contains("half_extents") && cv["half_extents"].size() >= 3)
                c.half_extents = {cv["half_extents"][0].get<float>(), cv["half_extents"][1].get<float>(),
                                  cv["half_extents"][2].get<float>()};
            c.yaw_deg = cv.value("yaw_deg", 0.f);
            reg.cutouts.push_back(c);
        }
        doc.regions.push_back(std::move(reg));
    }

    for (const Json& h : j.value("highways", Json::array())) {
        OwHighwaySpline sp;
        sp.name = h.value("name", "Highway");
        sp.kind = h.value("kind", "state");
        sp.material = h.value("material", "tarmac_hwy");
        sp.guardrail = h.value("guardrail", "auto");
        sp.shoulder_width = h.value("shoulder_width", 5.f);
        sp.closed = h.value("closed", false);
        for (const Json& pt : h.value("points", Json::array())) {
            if (!pt.contains("pos") || pt["pos"].size() < 3) continue;
            OwSplinePoint p;
            p.pos = {pt["pos"][0].get<float>(), pt["pos"][1].get<float>(), pt["pos"][2].get<float>()};
            p.width = pt.value("width", 28.f);
            p.bank_deg = pt.value("bank_deg", 0.f);
            sp.points.push_back(p);
        }
        doc.highways.push_back(std::move(sp));
    }

    for (const Json& cp : j.value("custom_props", Json::array())) {
        if (!cp.contains("pos") || cp["pos"].size() < 3) continue;
        OwCustomProp p;
        p.category = cp.value("category", "barrels");
        p.collision_class = cp.value("collision_class", "smashable");
        p.pos = {cp["pos"][0].get<float>(), cp["pos"][1].get<float>(), cp["pos"][2].get<float>()};
        p.yaw_deg = cp.value("yaw_deg", 0.f);
        p.scale = cp.value("scale", 1.f);
        p.ground_snap = cp.value("ground_snap", true);
        doc.custom_props.push_back(std::move(p));
    }

    for (const Json& ar : j.value("ambient_arenas", Json::array())) {
        if (!ar.contains("center") || ar["center"].size() < 3) continue;
        OwAmbientArena a;
        a.name = ar.value("name", "Ambient Arena");
        a.event_kind = ar.value("event_kind", "figure8_jump");
        a.roster = ar.value("roster", "random_retail");
        a.center = {ar["center"][0].get<float>(), ar["center"][1].get<float>(), ar["center"][2].get<float>()};
        a.radius_m = ar.value("radius_m", 95.f);
        a.car_count = ar.value("car_count", 16);
        a.non_hostile = ar.value("non_hostile", true);
        doc.ambient_arenas.push_back(std::move(a));
    }

    for (const Json& an : j.value("custom_ai_nodes", Json::array())) {
        if (!an.contains("pos") || an["pos"].size() < 3) continue;
        OwCustomAiNode n;
        n.pos = {an["pos"][0].get<float>(), an["pos"][1].get<float>(), an["pos"][2].get<float>()};
        n.speed_mps = an.value("speed_mps", 32.f);
        n.width_m = an.value("width_m", 14.f);
        n.tag = an.value("tag", "CRUISE");
        if (an.contains("links") && an["links"].is_array()) {
            for (const auto& lk : an["links"]) n.links.push_back(lk.get<int>());
        }
        doc.custom_ai_nodes.push_back(std::move(n));
    }

    const fs::path delta_path = path.parent_path() / "terrain_delta.bin";
    if (!doc.terrain.load_from(delta_path)) {
        doc.terrain.ensure_init(5000.f);
    }

    refresh_open_world_diagnostics(doc);
    return true;
}

bool save_open_world_layout(const OpenWorldDoc& doc, const fs::path& path, std::string& out_err) {
    Json j = Json::object();
    // Preserve untouched fields (like connectors, spawn_clusters, hub_spawn_cluster) if file already exists
    if (std::ifstream prev(path); prev) {
        try {
            j = Json::parse(prev);
        } catch (...) {
            j = Json::object();
        }
    }
    j["world_name"] = doc.world_name;
    j["layout_mode"] = doc.layout_mode;
    j["valley_floor_y"] = doc.valley_floor_y;
    j["fog"] = {{"start_m", doc.fog_start_m}, {"end_m", doc.fog_end_m}};

    // Merge regions (preserving existing spawn_cluster if region matches by name/id)
    Json old_regions = j.value("regions", Json::array());
    Json new_regions = Json::array();
    for (const auto& r : doc.regions) {
        Json rj = Json::object();
        for (const auto& old_r : old_regions) {
            if (old_r.value("name", "") == r.name && old_r.value("region_id", -1) == r.region_id) {
                rj = old_r;
                break;
            }
        }
        rj["region_id"] = r.region_id;
        rj["name"] = r.name;
        rj["translation"] = {r.translation.x, r.translation.y, r.translation.z};
        rj["yaw_deg"] = r.yaw_deg;
        rj["relight_daytime"] = r.relight_daytime;
        rj["trim_padding_m"] = r.trim_padding_m;
        if (r.has_portal) {
            rj["portal"] = {
                {"world_pos", {r.portal_pos.x, r.portal_pos.y, r.portal_pos.z}},
                {"world_tangent", {r.portal_tangent.x, r.portal_tangent.y, r.portal_tangent.z}},
                {"road_width", r.portal_width},
            };
        } else if (!rj.contains("portal")) {
            rj["portal"] = {{"road_width", r.portal_width}};
        }
        Json cvs = Json::array();
        for (const auto& cv : r.cutouts) {
            cvs.push_back({
                {"center", {cv.center.x, cv.center.y, cv.center.z}},
                {"half_extents", {cv.half_extents.x, cv.half_extents.y, cv.half_extents.z}},
                {"yaw_deg", cv.yaw_deg},
            });
        }
        rj["cutout_volumes"] = std::move(cvs);
        if (!rj.contains("spawn_cluster")) {
            rj["spawn_cluster"] = {
                {"slots", Json::array({{{"pos", {r.translation.x, r.translation.y + 1.f, r.translation.z}},
                                        {"yaw_deg", r.yaw_deg}}})}};
        }
        new_regions.push_back(std::move(rj));
    }
    j["regions"] = std::move(new_regions);

    Json hwys = Json::array();
    for (const auto& h : doc.highways) {
        Json pts = Json::array();
        for (const auto& pt : h.points) {
            pts.push_back({
                {"pos", {pt.pos.x, pt.pos.y, pt.pos.z}},
                {"width", pt.width},
                {"bank_deg", pt.bank_deg},
            });
        }
        hwys.push_back({
            {"name", h.name},
            {"kind", h.kind},
            {"material", h.material},
            {"guardrail", h.guardrail},
            {"shoulder_width", h.shoulder_width},
            {"closed", h.closed},
            {"points", std::move(pts)},
        });
    }
    j["highways"] = std::move(hwys);
    if (!j.contains("connectors")) j["connectors"] = Json::array();
    if (!j.contains("hub_spawn_cluster")) {
        Json slots = Json::array();
        for (int i = 0; i < 16; ++i) {
            const float row = float(i / 4), col = float(i % 4);
            slots.push_back({{"pos", {(col - 1.5f) * 6.0f, 1.0f, row * 10.0f}}, {"yaw_deg", 0.0}});
        }
        j["hub_spawn_cluster"] = {{"slots", std::move(slots)}};
    }

    Json sclusters = Json::array();
    for (const auto& sc : doc.spawn_clusters) {
        sclusters.push_back({
            {"name", sc.name},
            {"mode_tag", sc.mode_tag},
            {"center", {sc.center.x, sc.center.y, sc.center.z}},
            {"yaw_deg", sc.yaw_deg},
            {"slot_count", sc.slot_count},
            {"ghost_sec", sc.ghost_sec},
        });
    }
    if (!sclusters.empty()) j["spawn_clusters"] = std::move(sclusters);

    Json trigs = Json::array();
    for (const auto& tr : doc.triggers) {
        trigs.push_back({
            {"name", tr.name},
            {"kind", tr.kind},
            {"pos", {tr.pos.x, tr.pos.y, tr.pos.z}},
            {"half_extents", {tr.half_extents.x, tr.half_extents.y, tr.half_extents.z}},
            {"yaw_deg", tr.yaw_deg},
        });
    }
    if (!trigs.empty()) j["triggers"] = std::move(trigs);

    Json pbs = Json::array();
    for (const auto& pf : doc.prefabs) {
        Json items = Json::array();
        for (const auto& it : pf.items) {
            items.push_back({
                {"category", it.category},
                {"collision_class", it.collision_class},
                {"pos", {it.pos.x, it.pos.y, it.pos.z}},
                {"yaw_deg", it.yaw_deg},
                {"scale", it.scale},
                {"ground_snap", it.ground_snap},
            });
        }
        pbs.push_back({{"name", pf.name}, {"items", std::move(items)}});
    }
    if (!pbs.empty()) j["prefabs"] = std::move(pbs);

    Json aib = Json::array();
    for (const auto& bl : doc.ai_behaviors) {
        aib.push_back({
            {"zone_name", bl.zone_name},
            {"behavior", bl.behavior},
            {"roster", bl.roster},
            {"aggression", bl.aggression},
            {"rubber_band", bl.rubber_band},
            {"speed_mult", bl.speed_mult},
            {"hostile_demo", bl.hostile_demo},
        });
    }
    if (!aib.empty()) j["ai_behaviors"] = std::move(aib);
    // Note: doc.issue_pins are intentionally temporary and NEVER written to exported layout JSON.

    Json props = Json::array();
    for (const auto& cp : doc.custom_props) {
        props.push_back({
            {"category", cp.category},
            {"collision_class", cp.collision_class},
            {"pos", {cp.pos.x, cp.pos.y, cp.pos.z}},
            {"yaw_deg", cp.yaw_deg},
            {"scale", cp.scale},
            {"ground_snap", cp.ground_snap},
        });
    }
    j["custom_props"] = std::move(props);

    Json arenas = Json::array();
    for (const auto& ar : doc.ambient_arenas) {
        arenas.push_back({
            {"name", ar.name},
            {"event_kind", ar.event_kind},
            {"roster", ar.roster},
            {"center", {ar.center.x, ar.center.y, ar.center.z}},
            {"radius_m", ar.radius_m},
            {"car_count", ar.car_count},
            {"non_hostile", ar.non_hostile},
        });
    }
    j["ambient_arenas"] = std::move(arenas);

    Json ainodes = Json::array();
    for (const auto& an : doc.custom_ai_nodes) {
        ainodes.push_back({
            {"pos", {an.pos.x, an.pos.y, an.pos.z}},
            {"speed_mps", an.speed_mps},
            {"width_m", an.width_m},
            {"tag", an.tag},
            {"links", an.links},
        });
    }
    j["custom_ai_nodes"] = std::move(ainodes);

    if (!write_file_atomic(path, j.dump(2), out_err)) return false;

    if (doc.terrain.initialized && doc.terrain.dirty) {
        doc.terrain.save_to(path.parent_path() / "terrain_delta.bin");
    }
    return true;
}

bool create_blank_open_world_template(OpenWorldDoc& doc, const fs::path& out_layout_path,
                                      const std::string& world_name, float size_km, std::string& out_err) {
    doc = OpenWorldDoc{};
    doc.active = true;
    doc.layout_path = out_layout_path;
    doc.world_name = world_name.empty() ? "BLANK_SANDBOX" : world_name;
    doc.layout_mode = "blank_template";
    doc.valley_floor_y = -40.f;
    doc.fog_start_m = 450.f;
    doc.fog_end_m = std::max(2500.f, size_km * 500.f);

    const float half_m = std::clamp(size_km, 2.f, 50.f) * 500.f;
    doc.terrain.ensure_init(half_m);

    // One clean starter oval highway loop so the creator can immediately drive and branch off
    OwHighwaySpline starter;
    starter.name = "STARTER_LOOP";
    starter.kind = "state";
    starter.material = "tarmac_hwy";
    starter.guardrail = "auto";
    starter.closed = true;
    const float r = std::min(600.f, half_m * 0.25f);
    starter.points = {
        {{0.f, 0.2f, -r}, 26.f, 0.f},
        {{r, 0.2f, 0.f}, 26.f, 2.f},
        {{0.f, 0.2f, r}, 26.f, 0.f},
        {{-r, 0.2f, 0.f}, 26.f, 2.f},
    };
    doc.highways.push_back(std::move(starter));

    // Include HOMEBASE as a lightweight anchor region at origin if cooked track exists
    std::error_code ec;
    if (fs::exists(engine::cooked_dir() / "tracks" / "EMPTYT_1.eodtrack", ec)) {
        OwRegion base;
        base.region_id = 1;
        base.name = "EMPTYT_1";
        base.translation = {0.f, 0.f, 0.f};
        base.yaw_deg = 0.f;
        doc.regions.push_back(std::move(base));
    }

    refresh_open_world_diagnostics(doc);
    return save_open_world_layout(doc, out_layout_path, out_err);
}

void refresh_open_world_diagnostics(OpenWorldDoc& doc) {
    for (auto& r : doc.regions) r.overlapping = false;
    std::uint32_t overlaps = 0;
    for (size_t i = 0; i < doc.regions.size(); ++i) {
        for (size_t j = i + 1; j < doc.regions.size(); ++j) {
            const float dx = doc.regions[i].translation.x - doc.regions[j].translation.x;
            const float dz = doc.regions[i].translation.z - doc.regions[j].translation.z;
            const float min_d = doc.regions[i].approx_radius_m + doc.regions[j].approx_radius_m;
            if (dx * dx + dz * dz < min_d * min_d) {
                doc.regions[i].overlapping = true;
                doc.regions[j].overlapping = true;
                ++overlaps;
            }
        }
    }
    float max_grade = 0.f;
    std::uint32_t steep = 0;
    for (const auto& h : doc.highways) {
        for (size_t i = 0; i + 1 < h.points.size(); ++i) {
            const auto& a = h.points[i].pos;
            const auto& b = h.points[i + 1].pos;
            const float horiz = std::max(1.f, std::hypot(b.x - a.x, b.z - a.z));
            const float grade_pct = std::abs(b.y - a.y) / horiz * 100.f;
            max_grade = std::max(max_grade, grade_pct);
            if (grade_pct > 8.0f) ++steep;
        }
    }
    doc.last_audit.overlapping_regions = overlaps;
    doc.last_audit.steep_segments = steep;
    doc.last_audit.max_grade_pct = max_grade;
}

bool point_on_road_corridor(const OpenWorldDoc& doc, float wx, float wz, float extra_margin_m) {
    for (const auto& h : doc.highways) {
        const size_t n = h.points.size();
        if (n < 2) continue;
        const size_t segs = h.closed ? n : (n - 1);
        for (size_t i = 0; i < segs; ++i) {
            const auto& a = h.points[i];
            const auto& b = h.points[(i + 1) % n];
            const float hw = 0.5f * std::max(a.width, b.width) + extra_margin_m;
            if (dist_point_to_seg_xz(wx, wz, a.pos.x, a.pos.z, b.pos.x, b.pos.z) <= hw) return true;
        }
    }
    return false;
}

bool find_nearest_portal_snap(const OpenWorldDoc& doc, float wx, float wz, float max_dist_m,
                              core::Vec3& out_pos, float& out_width, std::string& out_label) {
    float best_d = max_dist_m;
    bool found = false;
    for (const auto& r : doc.regions) {
        if (r.has_portal) {
            const float d = std::hypot(wx - r.portal_pos.x, wz - r.portal_pos.z);
            if (d < best_d) {
                best_d = d;
                out_pos = r.portal_pos;
                out_width = r.portal_width;
                out_label = r.name + " Portal";
                found = true;
            }
        }
        for (size_t ci = 0; ci < r.cutouts.size(); ++ci) {
            const auto& cv = r.cutouts[ci];
            const float d = std::hypot(wx - cv.center.x, wz - cv.center.z);
            if (d < best_d) {
                best_d = d;
                out_pos = cv.center;
                out_width = r.portal_width;
                out_label = r.name + " Exit #" + std::to_string(ci + 1);
                found = true;
            }
        }
    }
    return found;
}

void conform_terrain_to_roads(OpenWorldDoc& doc) {
    doc.terrain.ensure_init(doc.terrain.extent_m);
    const std::uint32_t N = OwTerrainDelta::kGridN;
    const float ext = doc.terrain.extent_m;
    const float step = (2.f * ext) / float(N);
    const size_t stride = size_t(N) + 1;
    // Gently zero out excessive positive height deltas inside road corridors so roads stay cleanly graded
    for (std::uint32_t gz = 0; gz <= N; ++gz) {
        const float z = -ext + gz * step;
        for (std::uint32_t gx = 0; gx <= N; ++gx) {
            const float x = -ext + gx * step;
            if (point_on_road_corridor(doc, x, z, 24.f)) {
                float& h = doc.terrain.height_delta[size_t(gz) * stride + size_t(gx)];
                if (h > 0.f) {
                    h = 0.f;
                    doc.terrain.dirty = true;
                }
            }
        }
    }
    doc.dirty = true;
    log_msg(0, "Conformed terrain delta grid smoothly to all road corridors.");
}

int scatter_props_at(OpenWorldDoc& doc, float wx, float wz) {
    auto next_u32 = [&]() -> std::uint32_t {
        doc.scatter_rng = doc.scatter_rng * 6364136223846793005ULL + 1442695040888963407ULL;
        return std::uint32_t(doc.scatter_rng >> 32);
    };
    auto rand_f = [&](float lo, float hi) {
        return lo + (float(next_u32() & 0xFFFFu) / 65535.f) * (hi - lo);
    };

    const float rad = std::clamp(doc.scatter_radius_m, 10.f, 250.f);
    const float spacing = std::clamp(doc.scatter_spacing_m, 4.f, 60.f);
    const int attempts = std::clamp(int((rad * rad) / (spacing * spacing) * 2.2f), 4, 48);
    const char* cat = kPropCategories[std::clamp(doc.prop_category_idx, 0, int(std::size(kPropCategories)) - 1)];
    const char* cls = kCollisionClasses[std::clamp(doc.prop_collision_idx, 0, int(std::size(kCollisionClasses)) - 1)];

    int placed = 0;
    for (int i = 0; i < attempts; ++i) {
        const float ang = rand_f(0.f, 6.2831853f);
        const float r = rad * std::sqrt(rand_f(0.f, 1.f));
        const float px = wx + std::cos(ang) * r;
        const float pz = wz + std::sin(ang) * r;
        if (doc.scatter_exclude_roads && point_on_road_corridor(doc, px, pz, 6.f)) continue;

        bool too_close = false;
        for (const auto& existing : doc.custom_props) {
            const float dx = existing.pos.x - px, dz = existing.pos.z - pz;
            if (dx * dx + dz * dz < spacing * spacing) {
                too_close = true;
                break;
            }
        }
        if (too_close) continue;

        OwCustomProp p;
        p.category = cat;
        p.collision_class = cls;
        const auto gy = query_ground_height(px, pz);
        p.pos = {px, gy.value_or(0.f) - 0.15f, pz};
        p.yaw_deg = rand_f(0.f, 360.f);
        p.scale = 1.f + rand_f(-doc.scatter_scale_jitter, doc.scatter_scale_jitter);
        p.ground_snap = true;
        doc.custom_props.push_back(std::move(p));
        ++placed;
    }
    if (placed > 0) doc.dirty = true;
    return placed;
}

bool recook_open_world(OpenWorldDoc& doc, bool enter_pie_after) {
    if (!doc.active) {
        log_msg(1, "No Open-World layout is active.");
        return false;
    }
    const auto t0 = std::chrono::steady_clock::now();
    std::string err;
    if (doc.layout_path.empty()) doc.layout_path = default_open_world_layout_path();
    if (!save_open_world_layout(doc, doc.layout_path, err)) {
        log_msg(2, "Failed to save layout before cook: %s", err.c_str());
        return false;
    }

    const fs::path cooked_tracks = engine::cooked_dir() / "tracks";
    const fs::path cooked_mods = engine::cooked_dir().parent_path() / "cooked_mods";
    const fs::path mods_maps_dir = engine::cooked_dir().parent_path() / "mods" / "maps";
    std::error_code ec;
    fs::create_directories(cooked_mods, ec);
    fs::create_directories(mods_maps_dir, ec);
    const fs::path out_eodmap = mods_maps_dir / "EOD_OPEN_WORLD.eodmap";
    const fs::path out_world_track = cooked_mods / "OPEN_WORLD-world-9.eodtrack";

    log_msg(0, "Cooking Open World '%s' in-process...", doc.world_name.c_str());
    const nk::OpenWorldResult r = nk::build_open_world(cooked_tracks, doc.layout_path, out_eodmap, out_world_track);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();

    refresh_open_world_diagnostics(doc);
    doc.last_audit.ran = true;
    doc.last_audit.cook_ms = ms;
    doc.last_audit.void_gaps = r.void_gaps;
    doc.last_audit.terrain_clips = r.terrain_clips;
    doc.last_audit.portal_snaps = r.portal_snaps;
    doc.last_audit.spawns = r.spawns;
    doc.last_audit.spawns_missed = r.spawns_missed;
    doc.last_audit.worst_seam_step_m = r.worst_seam_step_m;
    doc.last_audit.sha256 = r.sha256;

    if (!r.ok) {
        doc.last_audit.passed = false;
        doc.last_audit.summary = "Cook failed: " + r.error;
        log_msg(2, "Open-World cook failed: %s", r.error.c_str());
        return false;
    }

    doc.dirty = false;
    doc.terrain.dirty = false;
    doc.last_audit.passed = (r.void_gaps == 0 && r.terrain_clips == 0 && r.spawns_missed == 0 &&
                             doc.last_audit.overlapping_regions == 0);
    {
        std::ostringstream ss;
        ss << (doc.last_audit.passed ? "PASS" : "WARN")
           << " | " << r.objects << " objs, " << r.triangles << " tris, "
           << r.spawns << " spawns (" << r.spawns_missed << " missed), "
           << r.void_gaps << " voids, " << r.terrain_clips << " clips, "
           << r.portal_snaps << " snaps (" << int(ms) << " ms)";
        doc.last_audit.summary = ss.str();
    }
    log_msg(0, "Cooked '%s' in %.0f ms -> %s", doc.world_name.c_str(), ms, doc.last_audit.summary.c_str());

    // Record layout hash for auto-cook staleness detection
    if (std::ifstream lf(doc.layout_path, std::ios::binary); lf) {
        std::ostringstream ls;
        ls << lf.rdbuf();
        const std::uint64_t h = fnv1a64_str(ls.str());
        std::ofstream hf(out_eodmap.string() + ".layout.hash", std::ios::trunc);
        if (hf) hf << std::hex << h;
    }

    // Hot-reload OPEN_WORLD-world-9.eodtrack in the engine
    EditorState& st = state();
    st.preserve_camera_on_load = true;
    st.active_track_stem = "OPEN_WORLD-world-9";
    engine::request_world_track("OPEN_WORLD");
    if (enter_pie_after) {
        enter_pie(PieLaunchMode::FreeRoam);
    }
    return true;
}

bool autocook_open_world_if_stale(const fs::path& layout_path, std::string& out_msg) {
    std::error_code ec;
    if (!fs::exists(layout_path, ec)) {
        out_msg = "layout not found";
        return false;
    }
    std::ifstream lf(layout_path, std::ios::binary);
    if (!lf) return false;
    std::ostringstream ls;
    ls << lf.rdbuf();
    const std::string content = ls.str();
    const std::uint64_t cur_hash = fnv1a64_str(content);

    const fs::path cooked_tracks = engine::cooked_dir() / "tracks";
    const fs::path cooked_mods = engine::cooked_dir().parent_path() / "cooked_mods";
    const fs::path mods_maps_dir = engine::cooked_dir().parent_path() / "mods" / "maps";
    const fs::path out_eodmap = mods_maps_dir / "EOD_OPEN_WORLD.eodmap";
    const fs::path out_world_track = cooked_mods / "OPEN_WORLD-world-9.eodtrack";
    const fs::path hash_file = out_eodmap.string() + ".layout.hash";

    std::uint64_t prev_hash = 0;
    if (std::ifstream hf(hash_file); hf) hf >> std::hex >> prev_hash;
    if (prev_hash == cur_hash && fs::exists(out_eodmap, ec) && fs::exists(out_world_track, ec)) {
        out_msg = "up-to-date";
        return true;
    }

    fs::create_directories(cooked_mods, ec);
    fs::create_directories(mods_maps_dir, ec);
    const nk::OpenWorldResult r = nk::build_open_world(cooked_tracks, layout_path, out_eodmap, out_world_track);
    if (!r.ok) {
        out_msg = "autocook failed: " + r.error;
        return false;
    }
    if (std::ofstream hf(hash_file, std::ios::trunc); hf) hf << std::hex << cur_hash;
    out_msg = "autocooked (" + std::to_string(r.objects) + " objs, " + std::to_string(r.triangles) + " tris)";
    return true;
}

std::string serialize_open_world_layout_json(const OpenWorldDoc& doc, const fs::path& base_path_for_merge) {
    Json j = Json::object();
    const fs::path src = base_path_for_merge.empty() ? doc.layout_path : base_path_for_merge;
    if (!src.empty()) {
        if (std::ifstream prev(src); prev) {
            try { j = Json::parse(prev); } catch (...) { j = Json::object(); }
        }
    }
    j["world_name"] = doc.world_name;
    j["layout_mode"] = doc.layout_mode;
    j["valley_floor_y"] = doc.valley_floor_y;
    j["fog"] = {{"start_m", doc.fog_start_m}, {"end_m", doc.fog_end_m}};

    Json old_regions = j.value("regions", Json::array());
    Json new_regions = Json::array();
    for (const auto& r : doc.regions) {
        Json rj = Json::object();
        for (const auto& old_r : old_regions) {
            if (old_r.value("name", "") == r.name && old_r.value("region_id", -1) == r.region_id) {
                rj = old_r;
                break;
            }
        }
        rj["region_id"] = r.region_id;
        rj["name"] = r.name;
        rj["translation"] = {r.translation.x, r.translation.y, r.translation.z};
        rj["yaw_deg"] = r.yaw_deg;
        rj["relight_daytime"] = r.relight_daytime;
        rj["trim_padding_m"] = r.trim_padding_m;
        if (r.has_portal) {
            rj["portal"] = {
                {"world_pos", {r.portal_pos.x, r.portal_pos.y, r.portal_pos.z}},
                {"world_tangent", {r.portal_tangent.x, r.portal_tangent.y, r.portal_tangent.z}},
                {"road_width", r.portal_width},
            };
        }
        Json cvs = Json::array();
        for (const auto& cv : r.cutouts) {
            cvs.push_back({
                {"center", {cv.center.x, cv.center.y, cv.center.z}},
                {"half_extents", {cv.half_extents.x, cv.half_extents.y, cv.half_extents.z}},
                {"yaw_deg", cv.yaw_deg},
            });
        }
        rj["cutout_volumes"] = std::move(cvs);
        new_regions.push_back(std::move(rj));
    }
    j["regions"] = std::move(new_regions);

    Json hwys = Json::array();
    for (const auto& h : doc.highways) {
        Json pts = Json::array();
        for (const auto& pt : h.points) {
            pts.push_back({{"pos", {pt.pos.x, pt.pos.y, pt.pos.z}}, {"width", pt.width}, {"bank_deg", pt.bank_deg}});
        }
        hwys.push_back({
            {"name", h.name}, {"kind", h.kind}, {"material", h.material},
            {"guardrail", h.guardrail}, {"shoulder_width", h.shoulder_width},
            {"closed", h.closed}, {"points", std::move(pts)},
        });
    }
    j["highways"] = std::move(hwys);

    Json props = Json::array();
    for (const auto& cp : doc.custom_props) {
        props.push_back({
            {"category", cp.category}, {"collision_class", cp.collision_class},
            {"pos", {cp.pos.x, cp.pos.y, cp.pos.z}}, {"yaw_deg", cp.yaw_deg},
            {"scale", cp.scale}, {"ground_snap", cp.ground_snap},
        });
    }
    j["custom_props"] = std::move(props);

    Json arenas = Json::array();
    for (const auto& ar : doc.ambient_arenas) {
        arenas.push_back({
            {"name", ar.name}, {"event_kind", ar.event_kind}, {"roster", ar.roster},
            {"center", {ar.center.x, ar.center.y, ar.center.z}},
            {"radius_m", ar.radius_m}, {"car_count", ar.car_count}, {"non_hostile", ar.non_hostile},
        });
    }
    j["ambient_arenas"] = std::move(arenas);

    Json ainodes = Json::array();
    for (const auto& an : doc.custom_ai_nodes) {
        ainodes.push_back({
            {"pos", {an.pos.x, an.pos.y, an.pos.z}}, {"speed_mps", an.speed_mps},
            {"width_m", an.width_m}, {"tag", an.tag}, {"one_way", an.one_way},
            {"jump_hint", an.jump_hint}, {"offroad_shortcut", an.offroad_shortcut},
            {"links", an.links},
        });
    }
    j["custom_ai_nodes"] = std::move(ainodes);

    Json sclusters = Json::array();
    for (const auto& sc : doc.spawn_clusters) {
        sclusters.push_back({
            {"name", sc.name}, {"mode_tag", sc.mode_tag},
            {"center", {sc.center.x, sc.center.y, sc.center.z}},
            {"yaw_deg", sc.yaw_deg}, {"slot_count", sc.slot_count}, {"ghost_sec", sc.ghost_sec},
        });
    }
    j["spawn_clusters"] = std::move(sclusters);

    Json trigs = Json::array();
    for (const auto& tr : doc.triggers) {
        trigs.push_back({
            {"name", tr.name}, {"kind", tr.kind},
            {"pos", {tr.pos.x, tr.pos.y, tr.pos.z}},
            {"half_extents", {tr.half_extents.x, tr.half_extents.y, tr.half_extents.z}},
            {"yaw_deg", tr.yaw_deg},
        });
    }
    j["triggers"] = std::move(trigs);

    Json aib = Json::array();
    for (const auto& bl : doc.ai_behaviors) {
        aib.push_back({
            {"zone_name", bl.zone_name}, {"behavior", bl.behavior}, {"roster", bl.roster},
            {"aggression", bl.aggression}, {"rubber_band", bl.rubber_band},
            {"speed_mult", bl.speed_mult}, {"hostile_demo", bl.hostile_demo},
        });
    }
    j["ai_behaviors"] = std::move(aib);
    return j.dump(2);
}

bool apply_open_world_layout_json(OpenWorldDoc& doc, const std::string& json_text, std::string& out_err) {
    Json j;
    try {
        j = Json::parse(json_text);
    } catch (const std::exception& e) {
        out_err = std::string("JSON parse error: ") + e.what();
        return false;
    }
    doc.world_name = j.value("world_name", doc.world_name);
    doc.layout_mode = j.value("layout_mode", doc.layout_mode);
    doc.valley_floor_y = j.value("valley_floor_y", doc.valley_floor_y);
    if (j.contains("fog") && j["fog"].is_object()) {
        doc.fog_start_m = j["fog"].value("start_m", doc.fog_start_m);
        doc.fog_end_m = j["fog"].value("end_m", doc.fog_end_m);
    }

    doc.regions.clear();
    for (const Json& r : j.value("regions", Json::array())) {
        OwRegion reg;
        reg.region_id = r.value("region_id", int(doc.regions.size()) + 1);
        reg.name = r.value("name", "HOMEBASE");
        if (r.contains("translation") && r["translation"].size() >= 3)
            reg.translation = {r["translation"][0].get<float>(), r["translation"][1].get<float>(), r["translation"][2].get<float>()};
        reg.yaw_deg = r.value("yaw_deg", 0.f);
        reg.relight_daytime = r.value("relight_daytime", false);
        reg.trim_padding_m = r.value("trim_padding_m", 0.f);
        if (r.contains("portal") && r["portal"].is_object() && r["portal"].contains("world_pos")) {
            const Json& pt = r["portal"];
            reg.has_portal = true;
            reg.portal_pos = {pt["world_pos"][0].get<float>(), pt["world_pos"][1].get<float>(), pt["world_pos"][2].get<float>()};
            reg.portal_width = pt.value("road_width", 22.f);
            if (pt.contains("world_tangent") && pt["world_tangent"].size() >= 3)
                reg.portal_tangent = {pt["world_tangent"][0].get<float>(), pt["world_tangent"][1].get<float>(), pt["world_tangent"][2].get<float>()};
        }
        for (const Json& cv : r.value("cutout_volumes", Json::array())) {
            OwCutoutVolume c;
            if (cv.contains("center") && cv["center"].size() >= 3)
                c.center = {cv["center"][0].get<float>(), cv["center"][1].get<float>(), cv["center"][2].get<float>()};
            if (cv.contains("half_extents") && cv["half_extents"].size() >= 3)
                c.half_extents = {cv["half_extents"][0].get<float>(), cv["half_extents"][1].get<float>(), cv["half_extents"][2].get<float>()};
            c.yaw_deg = cv.value("yaw_deg", 0.f);
            reg.cutouts.push_back(c);
        }
        doc.regions.push_back(std::move(reg));
    }

    doc.highways.clear();
    for (const Json& h : j.value("highways", Json::array())) {
        OwHighwaySpline sp;
        sp.name = h.value("name", "Highway");
        sp.kind = h.value("kind", "state");
        sp.material = h.value("material", "tarmac_hwy");
        sp.guardrail = h.value("guardrail", "auto");
        sp.shoulder_width = h.value("shoulder_width", 5.f);
        sp.closed = h.value("closed", false);
        for (const Json& pt : h.value("points", Json::array())) {
            if (!pt.contains("pos") || pt["pos"].size() < 3) continue;
            sp.points.push_back({{pt["pos"][0].get<float>(), pt["pos"][1].get<float>(), pt["pos"][2].get<float>()},
                                 pt.value("width", 28.f), pt.value("bank_deg", 0.f)});
        }
        doc.highways.push_back(std::move(sp));
    }

    doc.custom_props.clear();
    for (const Json& cp : j.value("custom_props", Json::array())) {
        if (!cp.contains("pos") || cp["pos"].size() < 3) continue;
        doc.custom_props.push_back({cp.value("category", "barrels"), cp.value("collision_class", "smashable"),
                                    {cp["pos"][0].get<float>(), cp["pos"][1].get<float>(), cp["pos"][2].get<float>()},
                                    cp.value("yaw_deg", 0.f), cp.value("scale", 1.f), cp.value("ground_snap", true)});
    }

    doc.ambient_arenas.clear();
    for (const Json& ar : j.value("ambient_arenas", Json::array())) {
        if (!ar.contains("center") || ar["center"].size() < 3) continue;
        doc.ambient_arenas.push_back({ar.value("name", "Arena"), ar.value("event_kind", "figure8_jump"),
                                      ar.value("roster", "random_retail"),
                                      {ar["center"][0].get<float>(), ar["center"][1].get<float>(), ar["center"][2].get<float>()},
                                      ar.value("radius_m", 95.f), ar.value("car_count", 16), ar.value("non_hostile", true)});
    }

    doc.custom_ai_nodes.clear();
    for (const Json& an : j.value("custom_ai_nodes", Json::array())) {
        if (!an.contains("pos") || an["pos"].size() < 3) continue;
        OwCustomAiNode n;
        n.pos = {an["pos"][0].get<float>(), an["pos"][1].get<float>(), an["pos"][2].get<float>()};
        n.speed_mps = an.value("speed_mps", 32.f);
        n.width_m = an.value("width_m", 14.f);
        n.tag = an.value("tag", "CRUISE");
        n.one_way = an.value("one_way", false);
        n.jump_hint = an.value("jump_hint", false);
        n.offroad_shortcut = an.value("offroad_shortcut", false);
        for (const auto& lk : an.value("links", Json::array())) n.links.push_back(lk.get<int>());
        doc.custom_ai_nodes.push_back(std::move(n));
    }

    doc.spawn_clusters.clear();
    for (const Json& sc : j.value("spawn_clusters", Json::array())) {
        if (!sc.contains("center") || sc["center"].size() < 3) continue;
        doc.spawn_clusters.push_back({sc.value("name", "Spawn"), sc.value("mode_tag", "free_roam"),
                                      {sc["center"][0].get<float>(), sc["center"][1].get<float>(), sc["center"][2].get<float>()},
                                      sc.value("yaw_deg", 0.f), sc.value("slot_count", 16), sc.value("ghost_sec", 4.f)});
    }

    doc.triggers.clear();
    for (const Json& tr : j.value("triggers", Json::array())) {
        if (!tr.contains("pos") || tr["pos"].size() < 3) continue;
        OwTrigger t;
        t.name = tr.value("name", "Trigger");
        t.kind = tr.value("kind", "checkpoint");
        t.pos = {tr["pos"][0].get<float>(), tr["pos"][1].get<float>(), tr["pos"][2].get<float>()};
        if (tr.contains("half_extents") && tr["half_extents"].size() >= 3)
            t.half_extents = {tr["half_extents"][0].get<float>(), tr["half_extents"][1].get<float>(), tr["half_extents"][2].get<float>()};
        t.yaw_deg = tr.value("yaw_deg", 0.f);
        doc.triggers.push_back(std::move(t));
    }

    doc.ai_behaviors.clear();
    for (const Json& bl : j.value("ai_behaviors", Json::array())) {
        doc.ai_behaviors.push_back({bl.value("zone_name", "County"), bl.value("behavior", "highway_cruiser"),
                                    bl.value("roster", "random"), bl.value("aggression", 0.25f),
                                    bl.value("rubber_band", 0.f), bl.value("speed_mult", 1.f),
                                    bl.value("hostile_demo", false)});
    }

    refresh_open_world_diagnostics(doc);
    return true;
}

void commit_open_world_transaction(OpenWorldDoc& doc, const std::string& label,
                                   std::string before_json, bool capture_terrain,
                                   std::vector<float> before_height,
                                   std::vector<std::uint8_t> before_surf) {
    if (doc.tx_cursor < doc.tx_undo.size()) {
        doc.tx_undo.resize(doc.tx_cursor);
    }
    constexpr std::size_t kMaxTx = 128;
    if (doc.tx_undo.size() >= kMaxTx) {
        doc.tx_undo.erase(doc.tx_undo.begin());
        if (doc.tx_cursor > 0) --doc.tx_cursor;
    }
    OpenWorldDoc::Transaction tx;
    tx.label = label;
    tx.before_json = std::move(before_json);
    tx.after_json = serialize_open_world_layout_json(doc);
    if (capture_terrain) {
        tx.has_terrain = true;
        tx.before_height = std::move(before_height);
        tx.before_surf = std::move(before_surf);
        tx.after_height = doc.terrain.height_delta;
        tx.after_surf = doc.terrain.surf_paint;
    }
    doc.tx_undo.push_back(std::move(tx));
    doc.tx_cursor = doc.tx_undo.size();
    doc.dirty = true;
}

bool undo_open_world_transaction(OpenWorldDoc& doc, std::string& out_label) {
    if (doc.tx_cursor == 0 || doc.tx_undo.empty()) return false;
    --doc.tx_cursor;
    const auto& tx = doc.tx_undo[doc.tx_cursor];
    std::string err;
    if (!apply_open_world_layout_json(doc, tx.before_json, err)) return false;
    if (tx.has_terrain) {
        doc.terrain.height_delta = tx.before_height;
        doc.terrain.surf_paint = tx.before_surf;
        doc.terrain.dirty = true;
    }
    out_label = tx.label;
    doc.dirty = (doc.tx_cursor > 0);
    return true;
}

bool redo_open_world_transaction(OpenWorldDoc& doc, std::string& out_label) {
    if (doc.tx_cursor >= doc.tx_undo.size()) return false;
    const auto& tx = doc.tx_undo[doc.tx_cursor];
    std::string err;
    if (!apply_open_world_layout_json(doc, tx.after_json, err)) return false;
    if (tx.has_terrain) {
        doc.terrain.height_delta = tx.after_height;
        doc.terrain.surf_paint = tx.after_surf;
        doc.terrain.dirty = true;
    }
    out_label = tx.label;
    ++doc.tx_cursor;
    doc.dirty = true;
    return true;
}

std::vector<OwPortalSocket> extract_portal_sockets(const OpenWorldDoc& doc) {
    std::vector<OwPortalSocket> out;
    auto make_socket = [](const std::string& reg, const std::string& lbl, core::Vec3 c, core::Vec3 tan, float w) {
        const float l = std::max(1e-5f, std::hypot(tan.x, tan.z));
        const core::Vec3 t{tan.x / l, 0.f, tan.z / l};
        const core::Vec3 right{t.z, 0.f, -t.x};
        const float hw = w * 0.5f;
        OwPortalSocket s;
        s.region_name = reg;
        s.label = lbl;
        s.center = c;
        s.tangent = t;
        s.width = w;
        s.left_xyz = {c.x - right.x * hw, c.y, c.z - right.z * hw};
        s.right_xyz = {c.x + right.x * hw, c.y, c.z + right.z * hw};
        return s;
    };
    for (const auto& r : doc.regions) {
        if (r.has_portal) {
            out.push_back(make_socket(r.name, r.name + "_PORTAL", r.portal_pos, r.portal_tangent, r.portal_width));
        }
        for (size_t i = 0; i < r.cutouts.size(); ++i) {
            const float rad = r.cutouts[i].yaw_deg * 3.1415926535f / 180.f;
            out.push_back(make_socket(r.name, r.name + "_EXIT_" + std::to_string(i + 1),
                                      r.cutouts[i].center, {std::sin(rad), 0.f, std::cos(rad)}, r.portal_width));
        }
    }
    return out;
}

bool merge_road_junction(OpenWorldDoc& doc, int spline_a, int spline_b, const std::string& mode, std::string& out_err) {
    if (spline_a < 0 || spline_a >= int(doc.highways.size()) ||
        spline_b < 0 || spline_b >= int(doc.highways.size()) || spline_a == spline_b) {
        out_err = "Invalid spline indices for junction merge";
        return false;
    }
    auto& a = doc.highways[spline_a];
    auto& b = doc.highways[spline_b];
    if (a.points.size() < 2 || b.points.size() < 2) {
        out_err = "Both splines must have at least 2 control points";
        return false;
    }
    size_t best_ia = 0, best_ib = 0;
    float best_d2 = 1e30f;
    for (size_t ia = 0; ia < a.points.size(); ++ia) {
        for (size_t ib = 0; ib < b.points.size(); ++ib) {
            const float dx = a.points[ia].pos.x - b.points[ib].pos.x;
            const float dz = a.points[ia].pos.z - b.points[ib].pos.z;
            const float d2 = dx * dx + dz * dz;
            if (d2 < best_d2) { best_d2 = d2; best_ia = ia; best_ib = ib; }
        }
    }
    const core::Vec3 pa = a.points[best_ia].pos;
    const core::Vec3 pb = b.points[best_ib].pos;
    const core::Vec3 mid{0.5f * (pa.x + pb.x), 0.5f * (pa.y + pb.y), 0.5f * (pa.z + pb.z)};

    if (mode == "OVERPASS") {
        b.points[best_ib].pos.y = std::max(b.points[best_ib].pos.y, pa.y + 6.5f);
    } else if (mode == "ROUNDABOUT") {
        OwHighwaySpline rb;
        rb.name = "ROUNDABOUT_" + a.name + "_" + b.name;
        rb.kind = "state";
        rb.material = a.material;
        rb.guardrail = "auto";
        rb.closed = true;
        const float r = 38.f;
        for (int k = 0; k < 8; ++k) {
            const float ang = float(k) * (6.2831853f / 8.f);
            rb.points.push_back({{mid.x + std::cos(ang) * r, mid.y, mid.z + std::sin(ang) * r}, 22.f, 0.f});
        }
        doc.highways.push_back(std::move(rb));
    } else {
        b.points[best_ib].pos = pa;
        b.points[best_ib].width = std::clamp(0.5f * (a.points[best_ia].width + b.points[best_ib].width), 12.f, 36.f);
    }
    refresh_open_world_diagnostics(doc);
    return true;
}

StuntSolution solve_stunt_jump(core::Vec3 launch_pos, core::Vec3 landing_pos,
                               const std::string& vehicle_preset, float target_speed_mph) {
    StuntSolution sol;
    const float g = 9.81f;
    const float dx = landing_pos.x - launch_pos.x;
    const float dz = landing_pos.z - launch_pos.z;
    sol.gap_m = std::hypot(dx, dz);
    sol.delta_y_m = landing_pos.y - launch_pos.y;
    const float drag_factor = (vehicle_preset == "bus") ? 0.86f : (vehicle_preset == "truck") ? 0.92f : 0.96f;
    const float v = std::max(5.f, target_speed_mph * 0.44704f * drag_factor);
    sol.speed_mps = v;

    float best_theta = 22.f;
    float best_err = 1e9f;
    bool found = false;
    for (float deg = 10.f; deg <= 38.f; deg += 0.5f) {
        const float rad = deg * 3.1415926535f / 180.f;
        const float vx = v * std::cos(rad);
        const float vy = v * std::sin(rad);
        if (vx < 1.f) continue;
        const float t = sol.gap_m / vx;
        const float y_at_gap = vy * t - 0.5f * g * t * t;
        const float err = std::abs(y_at_gap - sol.delta_y_m);
        if (err < best_err) {
            best_err = err;
            best_theta = deg;
            sol.airtime_sec = t;
            sol.apex_height_m = (vy * vy) / (2.f * g);
            if (err < 1.5f) found = true;
        }
    }
    sol.feasible = found && sol.gap_m >= 5.f;
    sol.launch_angle_deg = best_theta;
    const float tan_th = std::tan(best_theta * 3.1415926535f / 180.f);
    sol.ramp_length_m = std::clamp(sol.gap_m * 0.35f, 12.f, 45.f);
    sol.ramp_height_m = std::clamp(sol.ramp_length_m * tan_th * 0.65f, 1.5f, 16.f);
    sol.runup_length_m = std::clamp((v * v) / (2.f * (vehicle_preset == "bus" ? 3.2f : 5.5f)), 35.f, 320.f);
    sol.landing_downslope_deg = std::clamp(best_theta * 0.85f, 10.f, 32.f);
    sol.note = sol.feasible ? "Trajectory solved cleanly"
                            : "Target speed too low for gap/elevation; increase speed or shorten gap";
    return sol;
}

bool is_forbidden_retail_path(const fs::path& p) {
    const std::string fn = p.filename().string();
    std::string low = fn;
    for (char& c : low) c = char(std::tolower(static_cast<unsigned char>(c)));
    if (low == "slus_209.10") return true;
    const std::string ext = p.extension().string();
    std::string lext = ext;
    for (char& c : lext) c = char(std::tolower(static_cast<unsigned char>(c)));
    return (lext == ".trk" || lext == ".car" || lext == ".res" || lext == ".iso");
}

}  // namespace eod::editor
