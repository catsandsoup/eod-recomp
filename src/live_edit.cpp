// live_edit.cpp - see live_edit.h.
#include "live_edit.h"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cmath>
#include <filesystem>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "core/engine.h"
#include "custom_map_collision.h"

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
std::string stem_of(std::string_view s) {
    const auto dot = s.find_last_of('.');
    return lower(dot == std::string_view::npos ? s : s.substr(0, dot));
}

// ------------------------------------------------------------------ models
struct ModelCache {
    std::mutex mu;
    std::unordered_map<std::string, std::shared_ptr<const Model>> models;   // by asset key
    std::unordered_map<std::string, std::unique_ptr<core::CookedFile>> files;
    std::uint64_t next_serial = 1;
} g_cache;

const core::CookedFile *open_file(const fs::path &path, A::FileKind kind) {
    const std::string key = path.string();
    auto &slot = g_cache.files[key];
    if (!slot) {
        slot = std::make_unique<core::CookedFile>();
        std::string err;
        std::error_code ec;
        if (fs::is_regular_file(path, ec)) slot->open(key.c_str(), kind, err);
    }
    return slot->is_open() ? slot.get() : nullptr;
}

std::shared_ptr<const Model> build_model(const core::CookedFile &f, const A::Model &src, bool from_scene) {
    const auto parts = f.get<A::MeshPart>(A::Section::MeshParts);
    const auto verts = f.get<A::Vertex>(A::Section::Vertices);
    const auto indices = f.get<std::uint32_t>(A::Section::Indices);
    const auto materials = f.get<A::Material>(A::Section::Materials);
    const auto textures = f.get<A::TextureDesc>(A::Section::Textures);
    const auto texels = f.raw(A::Section::TexelData);
    auto out = std::make_shared<Model>();
    auto &mesh = out->mesh;
    std::unordered_map<std::uint32_t, std::uint32_t> texture_slot;
    for (std::uint32_t i = src.first_part; i < src.first_part + src.part_count && i < parts.size(); ++i) {
        A::MeshPart p = parts[i];
        if (!p.index_count || p.material >= materials.size()) continue;
        const std::uint32_t tex = materials[p.material].texture;
        if (tex >= textures.size()) continue;
        const auto &td = textures[tex];
        if (td.texel_offset + td.texel_bytes > texels.size()) continue;
        const auto [it, added] = texture_slot.try_emplace(tex, std::uint32_t(mesh.textures.size()));
        if (added) {
            A::TextureDesc copy = td;
            copy.alpha = materials[p.material].alpha;
            // Mip levels are aligned from the start of the section, so keep this texture on the same boundary.
            mesh.texels.resize(A::align_up(mesh.texels.size()));
            copy.texel_offset = mesh.texels.size();
            mesh.texels.insert(mesh.texels.end(), texels.begin() + std::ptrdiff_t(td.texel_offset),
                               texels.begin() + std::ptrdiff_t(td.texel_offset + td.texel_bytes));
            mesh.textures.push_back(copy);
            mesh.texture_names.push_back(lower(f.str(td.name)));
        }
        const std::uint32_t first_vertex = std::uint32_t(mesh.vertices.size());
        const std::uint32_t first_index = std::uint32_t(mesh.indices.size());
        mesh.vertices.insert(mesh.vertices.end(), verts.begin() + p.base_vertex, verts.begin() + p.base_vertex + p.vertex_count);
        mesh.indices.insert(mesh.indices.end(), indices.begin() + p.first_index, indices.begin() + p.first_index + p.index_count);
        p.base_vertex = first_vertex;
        p.first_index = first_index;
        p.material = it->second;
        mesh.parts.push_back(p);
    }
    if (mesh.parts.empty()) return nullptr;
    out->bounds = src.local_bounds;
    if (from_scene) {
        out->base[0] = .5f * (src.local_bounds.min[0] + src.local_bounds.max[0]);
        out->base[1] = src.local_bounds.min[1];
        out->base[2] = .5f * (src.local_bounds.min[2] + src.local_bounds.max[2]);
    }
    out->serial = g_cache.next_serial++;
    return out;
}

std::shared_ptr<const Model> find_in_file(const core::CookedFile &f, std::uint32_t source_offset, const std::string &stem) {
    for (const auto &m : f.get<A::Model>(A::Section::Models)) {
        const bool match = source_offset ? m.source_offset == source_offset
                                         : !m.source_offset && stem_of(f.str(m.name)) == stem;
        if (match)
            if (auto model = build_model(f, m, source_offset != 0)) return model;
    }
    return nullptr;
}

// Asset keys: "univ/<TRK|RES|CAR>/<ARCHIVE>/<graf_0xOFFSET | file.mod>".
std::shared_ptr<const Model> model_for(const std::string &key) {
    std::lock_guard lock(g_cache.mu);
    if (const auto it = g_cache.models.find(key); it != g_cache.models.end()) return it->second;
    std::vector<std::string> part;
    for (std::size_t at = 0; at <= key.size();) {
        const auto slash = std::min(key.find('/', at), key.size());
        part.push_back(key.substr(at, slash - at));
        at = slash + 1;
    }
    const fs::path cooked = engine::cooked_dir();
    if (part.size() != 4 || part[0] != "univ" || cooked.empty()) return nullptr;
    std::uint32_t offset = 0;
    if (part[3].rfind("graf_0x", 0) == 0) offset = std::uint32_t(std::strtoul(part[3].c_str() + 7, nullptr, 16));
    const std::string stem = stem_of(part[3]);
    std::shared_ptr<const Model> found;
    if (part[1] == "CAR") {
        if (const auto *f = open_file(cooked / "cars" / (part[2] + ".eodcar"), A::FileKind::Car)) found = find_in_file(*f, 0, stem);
    } else {
        if (const auto *f = open_file(cooked / "tracks" / (part[2] + ".eodtrack"), A::FileKind::Track)) found = find_in_file(*f, offset, stem);
        // Shared props (RES archives) are cooked into the tracks that use them.
        std::error_code ec;
        if (!found && !offset)
            for (const auto &e : fs::directory_iterator(cooked / "tracks", ec)) {
                if (e.path().extension() != ".eodtrack") continue;
                if (const auto *f = open_file(e.path(), A::FileKind::Track); f && (found = find_in_file(*f, 0, stem))) break;
            }
    }
    if (found) g_cache.models.emplace(key, found);
    return found;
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
    std::unordered_map<std::uint64_t, std::uint32_t> existing_ids;        // entity -> retail model offset
    std::unordered_map<std::uint32_t, std::uint64_t> entity_of;           // and back
    std::unordered_map<std::uint32_t, Existing> existing;                 // by retail model offset
    std::string environment;                                             // track the offsets belong to
    std::unordered_map<std::uint32_t, std::uint32_t> object_of_offset;    // active track
    std::uint64_t generation = ~0ull;
    Placed ghost;
    bool collision_dirty = false;
} g_scene;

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
    list->reserve(g_scene.placed.size() + 1);
    auto add = [&](std::uint64_t id, const Placed &p, bool ghost) {
        if (!p.model || !p.visible) return;
        Instance i{id, p.model, mesh_to_world(p.transform, p.model->base), {}, ghost};
        i.bounds = core::transform_aabb(p.model->bounds, i.world);
        list->push_back(std::move(i));
    };
    for (const auto &[id, p] : g_scene.placed) add(id, p, false);
    add(0, g_scene.ghost, true);
    std::lock_guard lock(g_publish_mu);
    g_instances = std::move(list);
}

// Static track objects the cooked world draws and can therefore move (native_renderer.cpp draw_cooked_world).
bool editable(const core::TrackWorld &w, std::uint32_t i) {
    if (i >= w.cold.size() || w.model_ids[i] >= w.models.size()) return false;
    const auto subtype = w.models[w.model_ids[i]].subtype;
    return !(w.cold[i].flags & A::OBJ_EVENT_MEMBER) && w.cold[i].lod_level <= 0 &&
           (subtype == 0 || subtype == 20 || subtype == 33);
}
bool drawn(const core::TrackWorld &w, std::uint32_t i, std::uint32_t event_mask) {
    if (!w.object_alive(i) || !editable(w, i)) return false;
    if (w.models[w.model_ids[i]].subtype != 20) return true;
    const std::int32_t mode = w.cold[i].cond_mode;
    return mode > 0 && (event_mask & (1u << (std::uint32_t(mode - 1) & 31u)));
}

void apply_existing(core::TrackWorld &w, std::uint32_t offset, const Existing &e) {
    const auto it = g_scene.object_of_offset.find(offset);
    if (it == g_scene.object_of_offset.end()) return;
    const std::uint32_t obj = it->second;
    const auto original = w.file().get<Mat4>(A::Section::ObjWorldMatrices);
    const auto &local = w.models[w.model_ids[obj]].local_bounds;
    const float base[3] = {.5f * (local.min[0] + local.max[0]), local.min[1], .5f * (local.min[2] + local.max[2])};
    const Mat4 m = e.moved ? mesh_to_world(e.transform, base) : original[obj];
    std::unique_lock lock(world_mutex());
    w.set_world_matrix(obj, m);
    w.world_matrices[obj] = m;          // set_world_matrix drops shear
    w.world_aabbs[obj] = core::transform_aabb(local, m);
    w.set_deleted(obj, e.deleted);
    w.set_hidden(obj, !e.visible);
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
    g_scene.object_of_offset.clear();
    g_scene.collision_dirty = true;
    publish_marks(std::make_shared<Marks>());   // they name objects of the track that just went away
    g_track_edges.clear();
    auto *w = track();
    if (!w || !track_matches()) return;
    for (std::uint32_t i = 0; i < w->object_count(); ++i)
        if (editable(*w, i)) g_scene.object_of_offset.try_emplace(w->cold[i].model_offset, i);
    for (const auto &[offset, e] : g_scene.existing) apply_existing(*w, offset, e);
}

// Solid geometry of everything placed, plus track objects at their new position. A moved track
// object also leaves its original collision behind: the disc stores that merged with the ground.
void rebuild_collision() {
    g_scene.collision_dirty = false;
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
        if (i.ghost) continue;
        for (const auto &p : i.model->mesh.parts)
            add(std::span(i.model->mesh.vertices).subspan(p.base_vertex, p.vertex_count),
                std::span(i.model->mesh.indices).subspan(p.first_index, p.index_count), 0, i.world);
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
        for (const auto &[offset, e] : g_scene.existing) {
            const auto it = g_scene.object_of_offset.find(offset);
            if (!e.moved || e.deleted || !e.visible || it == g_scene.object_of_offset.end()) continue;
            const auto &model = w->models[w->model_ids[it->second]];
            for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
                const auto &p = w->mesh_parts[k];
                add(verts.subspan(p.base_vertex, p.vertex_count), tris.subspan(p.first_index, p.index_count), 0,
                    w->world_matrices[it->second]);
            }
        }
    }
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
        if (!g_scene.object_of_offset.contains(offset)) return "The game cannot move this track object";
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
    r["track_objects"] = g_scene.object_of_offset.size();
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
    if (!w || !g_scene.object_of_offset.contains(it->second)) return fail("The game cannot move this track object");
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
    if (!w || !g_scene.object_of_offset.contains(it->second)) return fail("The game cannot change this track object");
    auto &e = g_scene.existing[it->second];
    if (remove) e.deleted = true;
    else e.visible = visible;
    apply_existing(*w, it->second, e);
    return {{"ok", true}};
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

Hit cast(const float o[3], const float d[3], float limit, std::uint32_t event_mask, const std::unordered_set<std::uint64_t> &skip) {
    Hit hit;
    hit.t = limit;
    for (const auto &i : *instances()) {
        if (i.ghost || skip.contains(i.id) || !ray_box(o, d, i.bounds, hit.t)) continue;
        for (const auto &p : i.model->mesh.parts)
            if (ray_mesh(o, d, i.world, std::span(i.model->mesh.vertices).subspan(p.base_vertex, p.vertex_count),
                         std::span(i.model->mesh.indices).subspan(p.first_index, p.index_count), hit))
                hit.entity = i.id, hit.object = kNone;
    }
    if (const auto *w = engine::active_track()) {
        const auto verts = w->file().get<A::Vertex>(A::Section::Vertices);
        const auto tris = w->file().get<std::uint32_t>(A::Section::Indices);
        for (std::uint32_t i = 0; i < w->object_count(); ++i) {
            if (!drawn(*w, i, event_mask) || !ray_box(o, d, w->world_aabbs[i], hit.t)) continue;
            const auto owner = g_scene.entity_of.find(w->cold[i].model_offset);
            const std::uint64_t id = owner == g_scene.entity_of.end() ? 0 : owner->second;
            if (id && skip.contains(id)) continue;
            const auto &model = w->models[w->model_ids[i]];
            for (std::uint32_t k = model.first_part; k < model.first_part + model.part_count; ++k) {
                const auto &p = w->mesh_parts[k];
                if (ray_mesh(o, d, w->world_matrices[i], verts.subspan(p.base_vertex, p.vertex_count),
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

// {"uv":[x,y]} picks under a point of the picture; {"origin","dir"} casts any ray.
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
        double a[3], b[3];
        for (int k = 0; k < 3; ++k) a[k] = view.u[k] - uv[0] * view.w[k], b[k] = view.v[k] - uv[1] * view.w[k], o[k] = view.eye[k];
        double r[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
        const double len = std::sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
        if (!(len > 0)) return fail("The view is not usable");
        const double sign = r[0] * view.w[0] + r[1] * view.w[1] + r[2] * view.w[2] < 0 ? -1 / len : 1 / len;
        for (int k = 0; k < 3; ++k) d[k] = float(r[k] * sign);
    } else if (!vec("origin", o, 3) || !vec("dir", d, 3)) {
        return fail("world.raycast needs uv, or origin and dir");
    }
    std::unordered_set<std::uint64_t> skip;
    if (req.contains("ignore") && req["ignore"].is_array())
        for (const auto &i : req["ignore"])
            if (i.is_number_integer()) skip.insert(i.get<std::uint64_t>());
    const Hit hit = cast(o, d, 20000.f, view.event_mask, skip);
    Json r = {{"ok", true}, {"hit", hit.t < 20000.f}, {"origin", {o[0], o[1], o[2]}}, {"dir", {d[0], d[1], d[2]}}, {"view", view_json(view)}};
    if (hit.t < 20000.f) {
        r["pos"] = {o[0] + d[0] * hit.t, o[1] + d[1] * hit.t, o[2] + d[2] * hit.t};
        r["normal"] = hit.normal;
        r["distance"] = hit.t;
        r["entity_id"] = hit.entity;
        if (hit.object != kNone) {
            const auto &w = *engine::active_track();
            r["track_object"] = std::string(w.object_name(hit.object));
            // Wide pieces you can drive on are the ground, not a thing standing on it.
            const auto &box = w.world_aabbs[hit.object];
            const float x = o[0] + d[0] * hit.t, y = o[1] + d[1] * hit.t, z = o[2] + d[2] * hit.t;
            core::RayHit floor;
            r["is_ground"] = std::min(box.max[0] - box.min[0], box.max[2] - box.min[2]) > 6.f && hit.normal[1] > .5f &&
                             core::raycast_collision(w, {x, y + .4f, z}, {0, -1, 0}, .8f, floor);
        }
    }
    return r;
}

// {"points":[x,z,x,z,...]}: the drivable ground under each point, null where there is none.
Json ground(const Json &req) {
    const auto *w = engine::active_track();
    if (!w) return fail("No track is loaded");
    if (!req.contains("points") || !req["points"].is_array() || req["points"].size() > 16384) return fail("world.ground needs up to 8192 points");
    const float from = req.contains("from_y") && req["from_y"].is_number() ? req["from_y"].get<float>() : FLT_MAX;
    Json heights = Json::array(), normals = Json::array();
    const auto &pts = req["points"];
    for (std::size_t i = 0; i + 1 < pts.size(); i += 2) {
        core::RayHit hit;
        const float top = from == FLT_MAX ? 4000.f : from;
        const core::Vec3 o{pts[i].get<float>(), top, pts[i + 1].get<float>()};
        if (core::raycast_collision(*w, o, {0, -1, 0}, top + 4000.f, hit)) {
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
            if (const auto obj = g_scene.object_of_offset.find(known->second); obj != g_scene.object_of_offset.end()) {
                o.object = obj->second;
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
            if (drape && w && core::raycast_collision(*w, {p[0], p[1] + kReach, p[2]}, {0, -1, 0}, 2 * kReach, hit)) p[1] += kReach - hit.t + .03f;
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
            if (w && o.object < w->object_count() && w->object_alive(o.object)) out.outline(view, *o.edges, w->world_matrices[o.object], o.paint);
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
    auto want = [](const Json &e) {
        if (e.is_object() && e.contains("asset_key") && e["asset_key"].is_string() && !e.contains("retail_object"))
            model_for(e["asset_key"].get<std::string>());
    };
    if (req.contains("entity")) want(req["entity"]);
    if (req.contains("entities") && req["entities"].is_array())
        for (const auto &e : req["entities"]) want(e);
    want(req);
}

bool handle(const std::string &cmd, const Json &req, Json &reply) {
    bool changed = true, solid = true;
    if (g_scene.generation != engine::active_generation()) adopt_track();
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
        else if (cmd == "world.ground") reply = ground(req);
        else if (cmd == "scene.marks") reply = set_marks(req);
        else if (cmd == "world.view") {
            const View v = current_view();
            reply = v.valid ? view_json(v) : fail("The game has not drawn the track yet");
            if (v.valid) reply["ok"] = true;
        } else return false;
    }
    if (changed) {
        publish_instances();
        if (solid) g_scene.collision_dirty = true;
    }
    return true;
}

void tick() {
    if (g_scene.generation != engine::active_generation()) adopt_track();
    if (g_scene.collision_dirty) rebuild_collision();
}

} // namespace eod::live_edit
