#include <optional>
// live_edit.cpp - see live_edit.h.
#include "live_edit.h"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <chrono>
#include <map>
#include <cmath>
#include <filesystem>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "core/engine.h"
#include "custom_map_collision.h"
#include "live_models.h"
#include "live_terrain.h"
#include "live_track.h"

namespace eod::live_edit {
namespace {

using Json = nlohmann::json;
using core::Mat4;
namespace A = eod::assets;
namespace fs = std::filesystem;
constexpr std::uint32_t kNone = A::kInvalid;

std::string lower(std::string_view s) {
    std::string out(s);
    for (char &c : out) c = char(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

// ------------------------------------------------------------------ scene (game thread)
struct Placed {
    std::shared_ptr<const Model> model;
    Mat4 transform{};
    bool visible = true, chaos = false;
    bool barrier = false;    // an invisible box to drive into, without a model
};
struct Existing {        // change to an object that belongs to the track
    Mat4 transform{};
    bool moved = false, visible = true, deleted = false;
};
struct Outline {         // shape outline around one object, wherever it is right now
    std::uint64_t entity = 0;
    std::uint32_t object = kNone;    // when it belongs to the track
    std::shared_ptr<const Edges> edges;
    Paint paint;
};
struct Marks {
    std::vector<Outline> outlines;
    std::vector<Line> lines;
};
struct Scene {
    std::unordered_map<std::uint64_t, Placed> placed;
    std::unordered_map<std::uint64_t, std::uint32_t> existing_ids;        // entity -> number on the disc
    std::unordered_map<std::uint32_t, std::uint64_t> entity_of;           // and back
    std::unordered_map<std::uint32_t, Existing> existing;                 // by number on the disc
    std::string environment;                                             // track the offsets belong to
    TrackObjects track;                                                  // of the active track
    std::uint64_t generation = ~0ull;
    Placed ghost;
    // Plants, markings and roads the editor keeps in lists of its own: by name, replaced as a whole.
    struct Group {
        std::vector<Placed> items;
        bool solid = false;
    };
    std::map<std::string, Group> groups;
    std::chrono::steady_clock::time_point collision_due = std::chrono::steady_clock::time_point::max();
    bool collision_dirty = false;
    bool used = false;           // an editor has asked for something
} g_scene;
LiveTerrain g_terrain;

std::mutex g_publish_mu;
std::shared_ptr<const InstanceList> g_instances = std::make_shared<InstanceList>();
std::shared_ptr<const Marks> g_marks = std::make_shared<Marks>();
View g_view;

core::TrackWorld *track() { return const_cast<core::TrackWorld *>(engine::active_track()); }

Mat4 mesh_to_world(const Mat4 &t, const float base[3]) {
    Mat4 m = t;
    for (int r = 0; r < 3; ++r)
        m.m[12 + r] = t.m[12 + r] - (t.m[r] * base[0] + t.m[4 + r] * base[1] + t.m[8 + r] * base[2]);
    return m;
}

void publish_instances() {
    auto list = std::make_shared<InstanceList>();
    list->reserve(g_scene.placed.size() + g_terrain.pieces().size() + 1);
    auto add = [&](std::uint64_t id, const Placed &p, bool ghost) {
        if (!p.model || !p.visible) return;
        Instance i{id, p.model, mesh_to_world(p.transform, p.model->base), {}, ghost};
        i.bounds = core::transform_aabb(p.model->bounds, i.world);
        list->push_back(std::move(i));
    };
    for (const auto &[id, p] : g_scene.placed) add(id, p, false);
    add(0, g_scene.ghost, true);
    for (const auto &[name, g] : g_scene.groups)
        for (const auto &p : g.items) {
            add(0, p, false);
            list->back().solid = g.solid;
        }
    for (const auto &p : g_terrain.pieces()) {
        const auto *o = g_scene.track.of_object(p.object);
        if (!o || o->changed || o->gone) continue;
        const auto owner = g_scene.entity_of.find(o->number);
        const std::uint64_t id = owner == g_scene.entity_of.end() ? 0 : owner->second;
        static constexpr Mat4 kHere{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
        list->push_back({id, p.model, kHere, p.model->bounds, false, p.object});
        if (p.paint) list->push_back({id, p.paint, kHere, p.paint->bounds, false, p.object, true});
    }
    std::lock_guard lock(g_publish_mu);
    g_instances = std::move(list);
}

void apply_existing(core::TrackWorld &w, std::uint32_t number, const Existing &e) {
    if (auto *o = g_scene.track.find(number)) g_scene.track.apply(w, *o, e.moved ? &e.transform : nullptr, e.deleted || !e.visible);
}

std::unordered_map<std::uint32_t, std::shared_ptr<const Edges>> g_track_edges;      // game thread, by model
std::unordered_map<std::uint64_t, std::shared_ptr<const Edges>> g_model_edges;      // game thread, by serial

void publish_marks(std::shared_ptr<const Marks> marks) {
    std::lock_guard lock(g_publish_mu);
    g_marks = std::move(marks);
}

std::shared_ptr<const Edges> edges_of(const core::TrackWorld &w, std::uint32_t object) {
    auto &slot = g_track_edges[w.model_ids[object]];
    if (!slot) {
        const auto verts = w.file().get<A::Vertex>(A::Section::Vertices);
        const auto tris = w.file().get<std::uint32_t>(A::Section::Indices);
        const auto &model = w.models[w.model_ids[object]];
        EdgeBuilder b;
        for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
            const auto &p = w.mesh_parts[k];
            b.add(verts.subspan(p.base_vertex, p.vertex_count), tris.subspan(p.first_index, p.index_count));
        }
        slot = b.finish();
    }
    return slot;
}
std::shared_ptr<const Edges> edges_of(const Model &model) {
    auto &slot = g_model_edges[model.serial];
    if (!slot) {
        EdgeBuilder b;
        for (const auto &p : model.mesh.parts)
            b.add(std::span(model.mesh.vertices).subspan(p.base_vertex, p.vertex_count),
                  std::span(model.mesh.indices).subspan(p.first_index, p.index_count));
        slot = b.finish();
    }
    return slot;
}

bool track_matches() {
    const auto *w = engine::active_track();
    return w && lower(w->name()) == lower(g_scene.environment);
}

void adopt_track() {
    g_scene.generation = engine::active_generation();
    g_scene.track.clear();
    g_scene.collision_dirty = true;
    publish_marks(std::make_shared<Marks>());   // they name objects of the track that just went away
    g_track_edges.clear();
    g_terrain.track_changed();
    auto *w = track();
    if (!w) return;
    g_scene.track.adopt(*w);
    if (!track_matches()) return;
    for (const auto &[offset, e] : g_scene.existing) apply_existing(*w, offset, e);
}

View current_view();

// Solid geometry of everything placed, plus track objects at their new position. The disc's own walls
// and raised ground go away with the object they belong to.
void rebuild_collision() {
    g_scene.collision_dirty = false;
    g_scene.collision_due = std::chrono::steady_clock::time_point::max();
    std::vector<std::vector<float>> leaving;     // triangles of moved and removed objects, where they were
    std::vector<Mat4> places;                    // where moved and removed walls and trailers stood
    std::vector<std::vector<float>> staying;     // and of the untouched ones around them
    std::vector<physics::MapPoint> points;
    std::vector<std::uint32_t> indices;
    auto add = [&](std::span<const A::Vertex> verts, std::span<const std::uint32_t> tri, std::uint32_t offset, const Mat4 &m) {
        const auto first = std::uint32_t(points.size());
        for (const auto &v : verts) {
            physics::MapPoint p{};
            for (int r = 0; r < 3; ++r) p[r] = m.m[r] * v.p[0] + m.m[4 + r] * v.p[1] + m.m[8 + r] * v.p[2] + m.m[12 + r];
            points.push_back(p);
        }
        for (const auto i : tri) indices.push_back(first + i + offset);
    };
    for (const auto &i : *instances()) {
        if (i.ghost || !i.solid) continue;
        for (std::size_t k = 0; k < i.model->mesh.parts.size(); ++k) {
            if (i.model->shadow[k]) continue;
            const auto &p = i.model->mesh.parts[k];
            add(std::span(i.model->mesh.vertices).subspan(p.base_vertex, p.vertex_count),
                std::span(i.model->mesh.indices).subspan(p.first_index, p.index_count), 0, i.world);
        }
    }
    // Barriers are boxes 1.5 m a side before scaling, standing on their origin.
    std::array<A::Vertex, 8> box{};
    for (int i = 0; i < 8; ++i)
        box[i].p[0] = i & 1 ? .75f : -.75f, box[i].p[1] = i & 2 ? 1.5f : 0.f, box[i].p[2] = i & 4 ? .75f : -.75f;
    static constexpr std::uint32_t kBoxFaces[] = {0, 1, 5, 0, 5, 4, 2, 6, 7, 2, 7, 3, 0, 4, 6, 0, 6, 2,
                                                  1, 3, 7, 1, 7, 5, 0, 2, 3, 0, 3, 1, 4, 5, 7, 4, 7, 6};
    for (const auto &[id, p] : g_scene.placed)
        if (p.barrier && p.visible) add(box, kBoxFaces, 0, p.transform);
    if (const auto *w = engine::active_track(); w && track_matches()) {
        const auto verts = w->file().get<A::Vertex>(A::Section::Vertices);
        const auto tris = w->file().get<std::uint32_t>(A::Section::Indices);
        const auto triangles = [&](const TrackObject &o) {
            std::vector<float> out;
            const auto &model = w->models[w->model_ids[o.object]];
            for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
                const auto &p = w->mesh_parts[k];
                for (const auto i : tris.subspan(p.first_index, p.index_count))
                    for (int r = 0; r < 3; ++r) {
                        const float *v = verts[p.base_vertex + i].p, *m = o.original.m;
                        out.push_back(m[r] * v[0] + m[4 + r] * v[1] + m[8 + r] * v[2] + m[12 + r]);
                    }
            }
            return out;
        };
        std::vector<A::Aabb> around;
        for (const auto &o : g_scene.track.all()) {
            const bool physical = o.physical();
            if (!o.changed && !o.gone) continue;
            if (o.fixed) places.push_back(o.seat);
            if (!physical && !o.fixed) {
                const auto &mesh = leaving.emplace_back(triangles(o));
                A::Aabb b{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
                for (std::size_t i = 0; i < mesh.size(); ++i) b.min[i % 3] = std::min(b.min[i % 3], mesh[i] - 1), b.max[i % 3] = std::max(b.max[i % 3], mesh[i] + 1);
                around.push_back(b);
            }
            if (o.gone || (physical && !(w->edit_flags[o.object] & core::EDIT_DRAW_STATIC))) continue;
            const auto &model = w->models[w->model_ids[o.object]];
            for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
                const auto &p = w->mesh_parts[k];
                add(verts.subspan(p.base_vertex, p.vertex_count), tris.subspan(p.first_index, p.index_count), 0, multiply(o.change, o.seat));
            }
        }
        const std::uint32_t events = current_view().event_mask;
        for (const auto &o : g_scene.track.all()) {
            if (o.kind != TrackKind::Scenery || o.changed || o.gone || core::turns_to_camera(w->models[w->model_ids[o.object]].subtype) ||
                !g_scene.track.present(*w, o, events)) continue;
            const auto &b = w->world_aabbs[o.object];
            if (std::any_of(around.begin(), around.end(), [&](const A::Aabb &a) {
                    return b.min[0] < a.max[0] && b.max[0] > a.min[0] && b.min[2] < a.max[2] && b.max[2] > a.min[2]; }))
                staying.push_back(triangles(o));
        }
    }
    for (int i = 0; i < 8; ++i)
        for (int k = 0; k < 3; ++k) box[i].p[k] = i >> k & 1 ? .5f : -.5f;
    for (const Mat4 &wall : game::remove_disc_collision(leaving, staying, places)) add(box, kBoxFaces, 0, wall);
    auto next = std::make_shared<physics::CustomMapCollision>();
    physics::set_live_collision(next->build(points, indices) ? next : nullptr);
}

// ------------------------------------------------------------------ requests
Json fail(const std::string &why) { return {{"ok", false}, {"error", why}}; }

bool read_transform(const Json &j, Mat4 &out) {
    if (!j.is_array() || j.size() != 16) return false;
    for (std::size_t i = 0; i < 16; ++i) {
        if (!j[i].is_number()) return false;
        out.m[i] = j[i].get<float>();
        if (!std::isfinite(out.m[i])) return false;
    }
    return true;
}
bool read_id(const Json &j, const char *key, std::uint64_t &id) {
    if (!j.contains(key) || !j[key].is_number_integer()) return false;
    id = j[key].get<std::uint64_t>();
    return id != 0;
}

// Empty on success.
std::string put_entity(const Json &e) {
    std::uint64_t id = 0;
    Mat4 t{};
    if (!e.is_object() || !read_id(e, "id", id)) return "The object has no id";
    if (!e.contains("transform") || !read_transform(e["transform"], t)) return "The object's position is not valid";
    const bool visible = !e.contains("visible") || (e["visible"].is_boolean() && e["visible"].get<bool>());
    if (e.contains("retail_object") && e["retail_object"].is_object()) {
        const auto offset = e["retail_object"].value("model_offset", 0u);
        if (!offset) return "The track object has no reference";
        g_scene.existing_ids[id] = offset;
        g_scene.entity_of[offset] = id;
        Existing change{t, true, visible, false};
        g_scene.existing[offset] = change;
        auto *w = track();
        if (!w || !track_matches()) return "The game is on a different track";
        if (!g_scene.track.find(offset)) return "The game cannot move this track object";
        apply_existing(*w, offset, change);
        return {};
    }
    const std::string kind = e.contains("kind") && e["kind"].is_string() ? e["kind"].get<std::string>() : "asset_prop";
    if (kind == "invisible_track_barrier" || kind == "invisible_height_barrier") {
        g_scene.placed[id] = {nullptr, t, visible, e.value("layer", std::string()) == "chaos", true};
        return {};
    }
    if (kind != "asset_prop") return "Folders stay in the editor";
    const std::string key = e.contains("asset_key") && e["asset_key"].is_string() ? e["asset_key"].get<std::string>() : "";
    if (key.empty()) return "The object has no model";
    auto model = model_for(key);
    if (!model) return "The game has no model for " + key;
    g_scene.placed[id] = {std::move(model), t, visible, e.value("layer", std::string()) == "chaos"};
    return {};
}

Json put_entities(const Json &list) {
    std::size_t applied = 0;
    Json problems = Json::array();
    for (const auto &e : list) {
        const std::string why = put_entity(e);
        if (why.empty()) ++applied;
        else if (problems.size() < 32) problems.push_back({{"entity_id", e.value("id", std::uint64_t(0))}, {"error", why}});
    }
    const bool ok = applied == list.size();
    Json r = {{"ok", ok}, {"applied", applied}, {"failed", list.size() - applied}, {"problems", problems}};
    if (!ok) r["error"] = problems[0]["error"];
    return r;
}

// {"group","solid","items":[{"asset_key","transform"}]}: everything in one group; none removes it.
Json set_group(const Json &req) {
    if (!req.contains("group") || !req["group"].is_string() || !req.contains("items") || !req["items"].is_array()) return fail("group.set needs a group and its items");
    Scene::Group next;
    next.solid = req.contains("solid") && req["solid"].is_boolean() && req["solid"].get<bool>();
    Json problems = Json::array();
    for (const auto &j : req["items"]) {
        Placed p;
        const std::string key = j.is_object() && j.contains("asset_key") && j["asset_key"].is_string() ? j["asset_key"].get<std::string>() : "";
        std::string why;
        if (!j.is_object() || !j.contains("transform") || !read_transform(j["transform"], p.transform)) why = "The position is not valid";
        else if (!(p.model = model_for(key))) why = "The game has no model for " + key;
        if (why.empty()) next.items.push_back(std::move(p));
        else if (std::none_of(problems.begin(), problems.end(), [&](const Json &x) { return x["error"] == why; }) && problems.size() < 32) problems.push_back({{"error", why}});
    }
    const auto name = req["group"].get<std::string>();
    const auto was = g_scene.groups.find(name);
    if (next.solid || (was != g_scene.groups.end() && was->second.solid))
        g_scene.collision_due = std::chrono::steady_clock::now() + std::chrono::milliseconds(200);      // once the brush rests
    const auto applied = next.items.size(), asked = req["items"].size();
    if (next.items.empty()) g_scene.groups.erase(name);
    else g_scene.groups[name] = std::move(next);
    Json r = {{"ok", applied == asked}, {"applied", applied}, {"failed", asked - applied}, {"problems", problems}};
    if (applied != asked) r["error"] = problems[0]["error"];
    return r;
}

Json resync(const Json &req) {
    if (!req.contains("entities") || !req["entities"].is_array()) return fail("scene.resync needs a list of objects");
    // Undo everything on the track first.
    if (auto *w = track(); w && track_matches())
        for (auto &[offset, e] : g_scene.existing) apply_existing(*w, offset, Existing{});
    g_scene.placed.clear();
    g_scene.existing.clear();
    g_scene.existing_ids.clear();
    g_scene.entity_of.clear();
    g_scene.environment = req.contains("environment") && req["environment"].is_string() ? req["environment"].get<std::string>() : "";
    adopt_track();
    // [entity, offset, entity, offset, ...] for every untouched track object.
    if (req.contains("retail_ids") && req["retail_ids"].is_array())
        for (std::size_t i = 0; i + 1 < req["retail_ids"].size(); i += 2) {
            const auto id = req["retail_ids"][i].get<std::uint64_t>();
            const auto offset = req["retail_ids"][i + 1].get<std::uint32_t>();
            g_scene.existing_ids[id] = offset;
            g_scene.entity_of[offset] = id;
        }
    if (req.contains("removed_retail") && req["removed_retail"].is_array())
        for (const auto &o : req["removed_retail"]) {
            const auto offset = o.get<std::uint32_t>();
            const auto &e = g_scene.existing[offset] = Existing{{}, false, true, true};
            if (auto *w = track(); w && track_matches()) apply_existing(*w, offset, e);
        }
    Json r = put_entities(req["entities"]);
    r["track"] = engine::active_track() ? std::string(engine::active_track()->name()) : "";
    r["track_matches"] = track_matches();
    r["track_objects"] = g_scene.track.all().size();
    return r;
}

Json move_entity(const Json &req) {
    std::uint64_t id = 0;
    Mat4 t{};
    if (!read_id(req, "entity_id", id)) return fail("entity_id is missing");
    if (!req.contains("transform") || !read_transform(req["transform"], t)) return fail("The position is not valid");
    if (auto it = g_scene.placed.find(id); it != g_scene.placed.end()) {
        it->second.transform = t;
        return {{"ok", true}};
    }
    const auto it = g_scene.existing_ids.find(id);
    if (it == g_scene.existing_ids.end()) return fail("The game does not have object #" + std::to_string(id));
    auto *w = track();
    if (!w || !g_scene.track.find(it->second)) return fail("The game cannot move this track object");
    auto &e = g_scene.existing[it->second];
    e.transform = t;
    e.moved = true;
    apply_existing(*w, it->second, e);
    return {{"ok", true}};
}

Json change_entity(const Json &req, bool remove) {
    std::uint64_t id = 0;
    if (!read_id(req, "entity_id", id)) return fail("entity_id is missing");
    const bool visible = !req.contains("visible") || (req["visible"].is_boolean() && req["visible"].get<bool>());
    if (auto it = g_scene.placed.find(id); it != g_scene.placed.end()) {
        if (remove) g_scene.placed.erase(it);
        else {
            it->second.visible = visible;
            if (req.contains("layer") && req["layer"].is_string()) it->second.chaos = req["layer"] == "chaos";
        }
        return {{"ok", true}};
    }
    const auto it = g_scene.existing_ids.find(id);
    if (it == g_scene.existing_ids.end()) return fail("The game does not have object #" + std::to_string(id));
    auto *w = track();
    if (!w || !g_scene.track.find(it->second)) return fail("The game cannot change this track object");
    auto &e = g_scene.existing[it->second];
    if (remove) e.deleted = true;
    else e.visible = visible;
    apply_existing(*w, it->second, e);
    return {{"ok", true}};
}

View current_view();
// An object as the camera sees it: flat trees and lamps turn towards it.
Mat4 seen_matrix(const core::TrackWorld &w, std::uint32_t object, const View &view) {
    const auto subtype = w.models[w.model_ids[object]].subtype;
    const float forward[3] = {float(view.w[0]), float(view.w[1]), float(view.w[2])};
    return core::turns_to_camera(subtype) ? core::facing_matrix(subtype, w.world_matrices[object], forward) : w.world_matrices[object];
}

// ------------------------------------------------------------------ picking
struct Hit {
    float t = FLT_MAX;
    float normal[3]{0, 1, 0};
    std::uint64_t entity = 0;
    std::uint32_t object = kNone;
};

bool ray_box(const float o[3], const float d[3], const A::Aabb &b, float limit) {
    float t0 = 0, t1 = limit;
    for (int k = 0; k < 3; ++k) {
        if (std::fabs(d[k]) < 1e-12f) {
            if (o[k] < b.min[k] || o[k] > b.max[k]) return false;
            continue;
        }
        float a = (b.min[k] - o[k]) / d[k], c = (b.max[k] - o[k]) / d[k];
        if (a > c) std::swap(a, c);
        t0 = std::max(t0, a);
        t1 = std::min(t1, c);
        if (t0 > t1) return false;
    }
    return true;
}

// Nearest triangle of one drawn object; true when closer than hit.t.
bool ray_mesh(const float o[3], const float d[3], const Mat4 &m, std::span<const A::Vertex> verts,
              std::span<const std::uint32_t> tri, Hit &hit) {
    auto at = [&](std::uint32_t i, float p[3]) {
        const float *v = verts[i].p;
        for (int r = 0; r < 3; ++r) p[r] = m.m[r] * v[0] + m.m[4 + r] * v[1] + m.m[8 + r] * v[2] + m.m[12 + r];
    };
    bool any = false;
    for (std::size_t i = 0; i + 2 < tri.size(); i += 3) {
        if (tri[i] >= verts.size() || tri[i + 1] >= verts.size() || tri[i + 2] >= verts.size()) continue;
        float a[3], b[3], c[3];
        at(tri[i], a), at(tri[i + 1], b), at(tri[i + 2], c);
        float e1[3], e2[3], s[3];
        for (int k = 0; k < 3; ++k) e1[k] = b[k] - a[k], e2[k] = c[k] - a[k], s[k] = o[k] - a[k];
        const float p[3] = {d[1] * e2[2] - d[2] * e2[1], d[2] * e2[0] - d[0] * e2[2], d[0] * e2[1] - d[1] * e2[0]};
        const float det = e1[0] * p[0] + e1[1] * p[1] + e1[2] * p[2];
        if (std::fabs(det) < 1e-12f) continue;
        const float u = (s[0] * p[0] + s[1] * p[1] + s[2] * p[2]) / det;
        if (u < 0 || u > 1) continue;
        const float q[3] = {s[1] * e1[2] - s[2] * e1[1], s[2] * e1[0] - s[0] * e1[2], s[0] * e1[1] - s[1] * e1[0]};
        const float v = (d[0] * q[0] + d[1] * q[1] + d[2] * q[2]) / det;
        if (v < 0 || u + v > 1) continue;
        const float t = (e2[0] * q[0] + e2[1] * q[1] + e2[2] * q[2]) / det;
        if (t <= 1e-3f || t >= hit.t) continue;
        float n[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]};
        const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        if (!(len > 0)) continue;
        const float sign = n[0] * d[0] + n[1] * d[1] + n[2] * d[2] > 0 ? -1.f / len : 1.f / len;  // towards the eye
        hit.t = t;
        for (int k = 0; k < 3; ++k) hit.normal[k] = n[k] * sign;
        any = true;
    }
    return any;
}

Hit cast(const float o[3], const float d[3], float limit, std::uint32_t event_mask, const std::unordered_set<std::uint64_t> &skip,
         bool ground_only = false) {
    Hit hit;
    hit.t = limit;
    const auto placed = instances();
    std::unordered_set<std::uint32_t> replaced;
    for (const auto &i : *placed) {
        if (i.replaces != kNone) replaced.insert(i.replaces);
        if (i.ghost || i.paint || (ground_only && i.replaces == kNone) || (i.id && skip.contains(i.id)) || !ray_box(o, d, i.bounds, hit.t)) continue;
        for (const auto &p : i.model->mesh.parts)
            if (ray_mesh(o, d, i.world, std::span(i.model->mesh.vertices).subspan(p.base_vertex, p.vertex_count),
                         std::span(i.model->mesh.indices).subspan(p.first_index, p.index_count), hit))
                hit.entity = i.id, hit.object = i.replaces;
    }
    if (const auto *w = engine::active_track()) {
        const auto verts = w->file().get<A::Vertex>(A::Section::Vertices);
        const auto tris = w->file().get<std::uint32_t>(A::Section::Indices);
        const View view = current_view();
        for (std::uint32_t i = 0; i < w->object_count(); ++i) {
            const auto *thing = g_scene.track.of_object(i);
            if (!thing || thing->object != i || replaced.contains(i) || !g_scene.track.present(*w, *thing, event_mask)) continue;
            if (ground_only && (thing->changed || thing->gone || !g_terrain.is_ground(*w, *thing))) continue;
            const auto &model = w->models[w->model_ids[i]];
            const bool turns = core::turns_to_camera(model.subtype);
            if (!ray_box(o, d, turns ? core::facing_bounds(w->world_aabbs[i]) : w->world_aabbs[i], hit.t)) continue;
            const Mat4 at = seen_matrix(*w, i, view);
            const auto owner = g_scene.entity_of.find(thing->number);
            const std::uint64_t id = owner == g_scene.entity_of.end() ? 0 : owner->second;
            if (id && skip.contains(id)) continue;
            for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
                const auto &p = w->mesh_parts[k];
                if (ray_mesh(o, d, at, verts.subspan(p.base_vertex, p.vertex_count),
                             tris.subspan(p.first_index, p.index_count), hit))
                    hit.entity = id, hit.object = i;
            }
        }
    }
    return hit;
}

View current_view() {
    std::lock_guard lock(g_publish_mu);
    return g_view;
}

Json view_json(const View &v) {
    return {{"u", v.u}, {"v", v.v}, {"w", v.w}, {"eye", v.eye}};
}

bool picture_ray(const View &view, float u, float v, float o[3], float d[3]) {
    double a[3], b[3];
    for (int k = 0; k < 3; ++k) a[k] = view.u[k] - u * view.w[k], b[k] = view.v[k] - v * view.w[k], o[k] = view.eye[k];
    double r[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
    const double len = std::sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    if (!(len > 0)) return false;
    const double sign = r[0] * view.w[0] + r[1] * view.w[1] + r[2] * view.w[2] < 0 ? -1 / len : 1 / len;
    for (int k = 0; k < 3; ++k) d[k] = float(r[k] * sign);
    return true;
}

// {"uv":[x,y]} picks under a point of the picture; {"origin","dir"} casts any ray. "ground":true sees
// nothing but the ground.
Json raycast(const Json &req) {
    const View view = current_view();
    float o[3], d[3];
    auto vec = [&](const char *key, float *out, std::size_t n) {
        if (!req.contains(key) || !req[key].is_array() || req[key].size() != n) return false;
        for (std::size_t i = 0; i < n; ++i) {
            if (!req[key][i].is_number()) return false;
            out[i] = req[key][i].get<float>();
            if (!std::isfinite(out[i])) return false;
        }
        return true;
    };
    float uv[2];
    if (vec("uv", uv, 2)) {
        if (!view.valid) return fail("The game has not drawn the track yet");
        if (!picture_ray(view, uv[0], uv[1], o, d)) return fail("The view is not usable");
    } else if (!vec("origin", o, 3) || !vec("dir", d, 3)) {
        return fail("world.raycast needs uv, or origin and dir");
    }
    std::unordered_set<std::uint64_t> skip;
    if (req.contains("ignore") && req["ignore"].is_array())
        for (const auto &i : req["ignore"])
            if (i.is_number_integer()) skip.insert(i.get<std::uint64_t>());
    const bool ground_only = req.contains("ground") && req["ground"].is_boolean() && req["ground"].get<bool>();
    const Hit hit = cast(o, d, 20000.f, view.event_mask, skip, ground_only);
    Json r = {{"ok", true}, {"hit", hit.t < 20000.f}, {"origin", {o[0], o[1], o[2]}}, {"dir", {d[0], d[1], d[2]}}, {"view", view_json(view)}};
    if (hit.t < 20000.f) {
        r["pos"] = {o[0] + d[0] * hit.t, o[1] + d[1] * hit.t, o[2] + d[2] * hit.t};
        r["normal"] = hit.normal;
        r["distance"] = hit.t;
        r["entity_id"] = hit.entity;
        if (hit.object != kNone) {
            const auto &w = *engine::active_track();
            r["track_object"] = std::string(w.object_name(hit.object));
            if (const auto *o = g_scene.track.of_object(hit.object)) r["track_number"] = o->number;
            // Wide pieces you can drive on are the ground, not a thing standing on it.
            const auto &box = w.world_aabbs[hit.object];
            const float x = o[0] + d[0] * hit.t, y = o[1] + d[1] * hit.t, z = o[2] + d[2] * hit.t;
            core::RayHit floor;
            r["is_ground"] = std::min(box.max[0] - box.min[0], box.max[2] - box.min[2]) > 6.f && hit.normal[1] > .5f &&
                             ground_ray(w, x, y + .4f, z, .8f, floor);
        }
    }
    return r;
}

// Everything on the track that can be picked, moved and removed.
Json scene_objects() {
    const auto *w = engine::active_track();
    if (!w) return fail("No track is loaded");
    Json list = Json::array();
    const std::uint32_t mask = current_view().event_mask;
    for (const auto &o : g_scene.track.all()) {
        const auto &model = w->models[w->model_ids[o.object]];
        const char *kind = o.kind == TrackKind::Scenery ? "scenery" : o.kind == TrackKind::Display ? "display" : "breakable";
        Json j = {{"number", o.number}, {"kind", kind}, {"name", std::string(w->str(model.name))}, {"subtype", model.subtype},
                  {"model_offset", model.source_offset}, {"transform", o.home.m},
                  {"min", w->world_aabbs[o.object].min}, {"max", w->world_aabbs[o.object].max},
                  {"fixed", o.fixed}, {"in_race", o.gone || o.kind == TrackKind::Display || g_scene.track.present(*w, o, mask)}, {"placed", g_scene.track.placed(*w, o)}};
        list.push_back(std::move(j));
    }
    return {{"ok", true}, {"track", std::string(w->name())}, {"objects", std::move(list)}, {"unlisted", g_scene.track.unlisted()},
            {"walls_removed", game::removed_disc_collision().walls}, {"ground_removed", game::removed_disc_collision().ground}};
}

// {"entity_id"}: the box around an object where it is now.
Json entity_bounds(const Json &req) {
    const std::uint64_t id = req.value("entity_id", std::uint64_t{0});
    const assets::Aabb *box = nullptr;
    const auto list = instances();
    for (const auto &i : *list)
        if (i.id == id && !i.ghost && !i.paint) box = &i.bounds;
    const auto *w = engine::active_track();
    if (const auto it = g_scene.existing_ids.find(id); !box && w && it != g_scene.existing_ids.end())
        for (const auto &o : g_scene.track.all())
            if (o.number == it->second) box = &w->world_aabbs[o.object];
    if (!box) return fail("The game does not show that object");
    return {{"ok", true}, {"min", box->min}, {"max", box->max}};
}

// {"points":[x,z,x,z,...]}: the drivable ground under each point, null where there is none.
// The ground one sees around a set of points. It lies a few centimetres off the ground cars drive on.
class SeenGround {
public:
    SeenGround(const core::TrackWorld &w, const Json &points) {
        A::Aabb area{{FLT_MAX, -FLT_MAX, FLT_MAX}, {-FLT_MAX, FLT_MAX, -FLT_MAX}};
        for (std::size_t i = 0; i + 1 < points.size(); ++i) {
            const int k = i % 2 ? 2 : 0;
            area.min[k] = std::min(area.min[k], points[i].get<float>()), area.max[k] = std::max(area.max[k], points[i].get<float>());
        }
        const auto near = [&](const A::Aabb &b) {
            return b.min[0] <= area.max[0] && b.max[0] >= area.min[0] && b.min[2] <= area.max[2] && b.max[2] >= area.min[2];
        };
        const auto add = [&](const Mat4 &at, std::span<const A::Vertex> verts, std::span<const std::uint32_t> tris) {
            for (std::size_t i = 0; i + 2 < tris.size(); i += 3) {
                Tri t;
                A::Aabb b{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
                for (int v = 0; v < 3; ++v)
                    for (int r = 0; r < 3; ++r) {
                        const float *p = verts[tris[i + std::size_t(v)]].p;
                        t.p[v][r] = at.m[r] * p[0] + at.m[4 + r] * p[1] + at.m[8 + r] * p[2] + at.m[12 + r];
                        b.min[r] = std::min(b.min[r], t.p[v][r]), b.max[r] = std::max(b.max[r], t.p[v][r]);
                    }
                if (!near(b)) continue;
                const auto from = [&](int k) { return cell(std::max(b.min[k], area.min[k])); };
                const auto to = [&](int k) { return cell(std::min(b.max[k], area.max[k])); };
                for (int x = from(0); x <= to(0); ++x)
                    for (int z = from(2); z <= to(2); ++z) cells_[key(x, z)].push_back(std::uint32_t(tris_.size()));
                tris_.push_back(t);
            }
        };
        std::unordered_set<std::uint32_t> replaced;
        const auto placed = instances();
        for (const auto &i : *placed) {
            if (i.replaces != kNone) replaced.insert(i.replaces);
            if (i.ghost || i.paint || i.replaces == kNone || !near(i.bounds)) continue;
            for (const auto &p : i.model->mesh.parts)
                add(i.world, std::span(i.model->mesh.vertices).subspan(p.base_vertex, p.vertex_count), std::span(i.model->mesh.indices).subspan(p.first_index, p.index_count));
        }
        const auto verts = w.file().get<A::Vertex>(A::Section::Vertices);
        const auto tris = w.file().get<std::uint32_t>(A::Section::Indices);
        for (const auto &o : g_scene.track.all()) {
            if (o.changed || o.gone || replaced.contains(o.object) || !near(w.world_aabbs[o.object]) || !g_terrain.is_ground(w, o)) continue;
            const auto &model = w.models[w.model_ids[o.object]];
            for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
                const auto &p = w.mesh_parts[k];
                add(w.world_matrices[o.object], verts.subspan(p.base_vertex, p.vertex_count), tris.subspan(p.first_index, p.index_count));
            }
        }
    }
    // The highest ground below `top`.
    bool at(float x, float top, float z, float &y, float normal[3]) const {
        const auto it = cells_.find(key(cell(x), cell(z)));
        if (it == cells_.end()) return false;
        bool found = false;
        for (const auto i : it->second) {
            const auto &p = tris_[i].p;
            const float ax = p[1][0] - p[0][0], az = p[1][2] - p[0][2], bx = p[2][0] - p[0][0], bz = p[2][2] - p[0][2];
            const float area = ax * bz - az * bx;
            if (std::fabs(area) < 1e-6f) continue;
            const float u = ((x - p[0][0]) * bz - (z - p[0][2]) * bx) / area, v = (ax * (z - p[0][2]) - az * (x - p[0][0])) / area;
            if (u < -1e-4f || v < -1e-4f || u + v > 1.0001f) continue;
            const float ay = p[1][1] - p[0][1], by = p[2][1] - p[0][1], h = p[0][1] + u * ay + v * by;
            if (h > top || (found && h <= y)) continue;
            float n[3] = {ay * bz - az * by, az * bx - ax * bz, ax * by - ay * bx};
            const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]), s = n[1] < 0 ? -1 / len : 1 / len;
            for (int k = 0; k < 3; ++k) normal[k] = n[k] * s;
            y = h, found = true;
        }
        return found;
    }

private:
    struct Tri { float p[3][3]; };
    static int cell(float v) { return int(std::floor(v / 4.f)); }
    static std::uint64_t key(int x, int z) { return std::uint64_t(std::uint32_t(x)) << 32 | std::uint32_t(z); }
    std::vector<Tri> tris_;
    std::unordered_map<std::uint64_t, std::vector<std::uint32_t>> cells_;
};

// {"points":[x,z,...],"from_y","seen"}: heights below `from_y`. "seen" asks for the ground in the
// picture where there is one, instead of the one cars drive on.
Json ground(const Json &req) {
    const auto *w = engine::active_track();
    if (!w) return fail("No track is loaded");
    if (!req.contains("points") || !req["points"].is_array() || req["points"].size() > 131072) return fail("world.ground needs up to 65536 points");
    const float from = req.contains("from_y") && req["from_y"].is_number() ? req["from_y"].get<float>() : FLT_MAX;
    Json heights = Json::array(), normals = Json::array();
    const auto &pts = req["points"];
    for (const auto &p : pts)
        if (!p.is_number() || !(std::fabs(p.get<float>()) < 1e6f)) return fail("A point is not a real place");
    std::optional<SeenGround> seen;
    if (req.contains("seen") && req["seen"].is_boolean() && req["seen"].get<bool>()) seen.emplace(*w, pts);
    for (std::size_t i = 0; i + 1 < pts.size(); i += 2) {
        core::RayHit hit;
        const float top = from == FLT_MAX ? 4000.f : from;
        if (float y, n[3]; seen && seen->at(pts[i].get<float>(), top, pts[i + 1].get<float>(), y, n)) {
            heights.push_back(y);
            normals.push_back({n[0], n[1], n[2]});
        } else if (ground_ray(*w, pts[i].get<float>(), top, pts[i + 1].get<float>(), top + 4000.f, hit)) {
            const float s = hit.normal.y < 0 ? -1.f : 1.f;
            heights.push_back(top - hit.t);
            normals.push_back({hit.normal.x * s, hit.normal.y * s, hit.normal.z * s});
        } else {
            heights.push_back(nullptr);
            normals.push_back(nullptr);
        }
    }
    return {{"ok", true}, {"heights", heights}, {"normals", normals}};
}

// {"outlines":[{"entity_id","color","width"}], "lines":[{"points":[x,y,z,...],"color","width","drape"}]}
// replaces every editor line. "drape" lays the line on the ground.
Json set_marks(const Json &req) {
    auto next = std::make_shared<Marks>();
    auto list = [&](const char *key) { return req.contains(key) && req[key].is_array() ? req[key] : Json::array(); };
    auto paint = [](const Json &j) {
        Paint p;
        if (j.contains("color") && j["color"].is_array() && j["color"].size() == 4)
            for (int k = 0; k < 4; ++k)
                if (j["color"][k].is_number()) p.color[k] = std::clamp(j["color"][k].get<float>(), 0.f, 1.f);
        if (j.contains("width") && j["width"].is_number()) p.width = std::clamp(j["width"].get<float>(), .5f, 16.f);
        return p;
    };
    const auto *w = engine::active_track();
    for (const auto &j : list("outlines")) {
        Outline o;
        if (!j.is_object() || !read_id(j, "entity_id", o.entity)) return fail("An outline needs an entity_id");
        o.paint = paint(j);
        if (const auto it = g_scene.placed.find(o.entity); it != g_scene.placed.end()) {
            if (it->second.model) o.edges = edges_of(*it->second.model);
        } else if (const auto known = g_scene.existing_ids.find(o.entity); w && known != g_scene.existing_ids.end()) {
            if (const auto *obj = g_scene.track.find(known->second)) {
                o.object = obj->object;
                o.edges = edges_of(*w, o.object);
            }
        }
        if (o.edges) next->outlines.push_back(std::move(o));
    }
    std::size_t total = 0;
    for (const auto &j : list("lines")) {
        if (!j.is_object() || !j.contains("points") || !j["points"].is_array() || j["points"].size() % 3) return fail("A line needs points as x, y, z");
        const auto &pts = j["points"];
        if ((total += pts.size() / 3) > 65536) return fail("Too many line points");
        Line line;
        line.paint = paint(j);
        const bool drape = j.contains("drape") && j["drape"].is_boolean() && j["drape"].get<bool>();
        for (std::size_t i = 0; i < pts.size(); i += 3) {
            Point p;
            for (int k = 0; k < 3; ++k) {
                if (!pts[i + k].is_number() || !std::isfinite(p[k] = pts[i + k].get<float>())) return fail("A line point is not a number");
            }
            core::RayHit hit;
            constexpr float kReach = 30.f;
            if (drape && w && ground_ray(*w, p[0], p[1] + kReach, p[2], 2 * kReach, hit)) p[1] += kReach - hit.t + .03f;
            line.points.push_back(p);
        }
        next->lines.push_back(std::move(line));
    }
    const auto shown = next->outlines.size();
    publish_marks(std::move(next));
    return {{"ok", true}, {"outlines", shown}};
}

} // namespace

std::shared_ptr<const InstanceList> instances() {
    std::lock_guard lock(g_publish_mu);
    return g_instances;
}
std::shared_mutex &world_mutex() {
    static std::shared_mutex mu;
    return mu;
}
void publish_view(const View &view) {
    std::lock_guard lock(g_publish_mu);
    g_view = view;
}

Strokes marks(const View &view) {
    std::shared_ptr<const Marks> m;
    {
        std::lock_guard lock(g_publish_mu);
        m = g_marks;
    }
    Strokes out;
    const auto placed = m->outlines.empty() ? nullptr : instances();
    for (const auto &o : m->outlines) {
        const auto *w = engine::active_track();
        if (o.object != kNone) {
            if (w && o.object < w->object_count() && w->object_alive(o.object)) out.outline(view, *o.edges, seen_matrix(*w, o.object, view), o.paint);
            continue;
        }
        for (const auto &i : *placed)
            if (i.id == o.entity && !i.ghost) out.outline(view, *o.edges, i.world, o.paint);
    }
    for (const auto &l : m->lines)
        for (std::size_t i = 1; i < l.points.size(); ++i) out.line(view, l.points[i - 1], l.points[i], l.paint);
    return out;
}

void prepare(const Json &req) {
    const std::string cmd = req.contains("cmd") && req["cmd"].is_string() ? req["cmd"].get<std::string>() : "";
    if (cmd == "model.load") return load_model_request(req);
    if (cmd == "model.have" && req.contains("keys") && req["keys"].is_array())
        for (const auto &k : req["keys"])
            if (k.is_string()) model_for(k.get<std::string>());
    auto want = [](const Json &e) {
        if (e.is_object() && e.contains("asset_key") && e["asset_key"].is_string() && !e.contains("retail_object"))
            model_for(e["asset_key"].get<std::string>());
    };
    if (cmd == "group.set" && req.contains("items") && req["items"].is_array())
        for (const auto &e : req["items"]) want(e);
    if (req.contains("entity")) want(req["entity"]);
    if (req.contains("entities") && req["entities"].is_array())
        for (const auto &e : req["entities"]) want(e);
    want(req);
}

bool aim(float u, float v, Aim &out) {
    const View view = current_view();
    if (!view.valid || !std::isfinite(u) || !std::isfinite(v) || !picture_ray(view, u, v, out.eye, out.dir)) return false;
    const Hit hit = cast(out.eye, out.dir, 20000.f, view.event_mask, {});
    out.solid = hit.t < 20000.f ? hit.t : -1.f;
    return true;
}

bool ground_below(const float p[3], float &y) {
    const auto *w = engine::active_track();
    core::RayHit hit;
    if (!w || !ground_ray(*w, p[0], p[1], p[2], 4000.f, hit)) return false;
    y = p[1] - hit.t;
    return true;
}

bool handle(const std::string &cmd, const Json &req, Json &reply) {
    bool changed = true, solid = true;
    if (g_scene.generation != engine::active_generation()) adopt_track();
    if (auto *w = track(); w && (cmd == "world.raycast" || cmd == "scene.objects")) g_scene.track.refresh(*w);
    if (cmd == "entity.spawn") {
        const std::string why = req.contains("entity") ? put_entity(req["entity"]) : "entity is missing";
        reply = why.empty() ? Json{{"ok", true}} : fail(why);
    } else if (cmd == "entity.spawn_batch") {
        reply = req.contains("entities") && req["entities"].is_array() ? put_entities(req["entities"]) : fail("entities is missing");
    } else if (cmd == "entity.transform") {
        reply = move_entity(req);
        solid = !(req.contains("grabbing") && req["grabbing"].is_boolean() && req["grabbing"].get<bool>());
    } else if (cmd == "entity.meta") {
        reply = change_entity(req, false);
    } else if (cmd == "entity.delete") {
        reply = change_entity(req, true);
    } else if (cmd == "chaos.clean") {
        const auto removed = std::erase_if(g_scene.placed, [](const auto &p) { return p.second.chaos; });
        reply = {{"ok", true}, {"removed", removed}};
    } else if (cmd == "scene.resync") {
        reply = resync(req);
    } else if (cmd == "group.set") {
        solid = false;
        reply = set_group(req);
    } else if (cmd == "group.clear") {
        g_scene.groups.clear();
        reply = {{"ok", true}};
    } else if (cmd.rfind("terrain.", 0) == 0) {
        solid = false;
        reply = g_terrain.request(cmd, req);
        if (const auto *w = engine::active_track()) g_terrain.rebuild(*w, g_scene.track);
    } else if (cmd == "entity.preview") {
        // The object under the cursor before it is placed; no asset_key clears it.
        solid = false;
        g_scene.ghost = {};
        reply = {{"ok", true}};
        if (req.contains("asset_key") && req["asset_key"].is_string()) {
            Mat4 t{};
            if (!req.contains("transform") || !read_transform(req["transform"], t)) reply = fail("The position is not valid");
            else if (auto model = model_for(req["asset_key"].get<std::string>())) g_scene.ghost = {std::move(model), t, true, false};
            else reply = fail("The game has no model for " + req["asset_key"].get<std::string>());
        }
    } else {
        changed = false;
        if (cmd == "world.raycast") reply = raycast(req);
        else if (cmd == "scene.objects") reply = scene_objects();
        else if (cmd == "entity.bounds") reply = entity_bounds(req);
        else if (cmd == "model.have" || cmd == "model.load") reply = model_reply(req);
        else if (cmd == "world.ground") reply = ground(req);
        else if (cmd == "scene.marks") reply = set_marks(req);
        else if (cmd == "world.view") {
            const View v = current_view();
            reply = v.valid ? view_json(v) : fail("The game has not drawn the track yet");
            if (v.valid) reply["ok"] = true;
        } else return false;
    }
    g_scene.used = true;
    if (changed) {
        publish_instances();
        if (solid) g_scene.collision_dirty = true;
    }
    return true;
}

void tick() {
    if (g_scene.generation != engine::active_generation()) adopt_track();
    if (!g_scene.used) return;           // an ordinary race, without an editor
    if (auto *w = track()) {
        g_scene.track.refresh(*w);
        if (g_terrain.rebuild(*w, g_scene.track)) publish_instances();
    }
    if (std::chrono::steady_clock::now() >= g_scene.collision_due) g_scene.collision_dirty = true;
    if (!game::disc_collision_intact()) g_scene.collision_dirty = true;
    if (g_scene.collision_dirty) rebuild_collision();
}

} // namespace eod::live_edit
