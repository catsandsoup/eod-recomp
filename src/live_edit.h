// live_edit.h - objects, scene picking and collision that the Creation Kit changes while the game runs.
//
// Threads:
//  - prepare() runs on the Live Link socket thread and only fills the model cache (file reads).
//  - handle() and tick() run on the game thread (live_link_pump).
//  - instances(), world_mutex() and publish_view() are used by the render thread.
// Object matrices are column-major float[16]. An entity's own origin is the middle of the object's
// base (the lowest point of its box), which is what the Creation Kit shows and drags. Loose .mod
// files keep the origin they were authored with.
#pragma once
#include <cstdint>
#include <memory>
#include <shared_mutex>
#include <string>
#include <vector>

#include "../tools/editor/third_party/nlohmann/json.hpp"
#include "core/track_world.h"
#include "live_marks.h"
#include "render/cooked_interior.h"

namespace eod::live_edit {

struct Model {
    native::Interior mesh;             // one object, ready for the cooked-world renderer
    assets::Aabb bounds{};             // of the mesh
    float base[3]{};                   // mesh point that sits at the entity origin
    std::vector<bool> shadow;          // by mesh part: a shadow painted on the ground, not solid
    std::uint64_t serial = 0;          // unique for the life of the process (GPU cache key)
    bool brief = false;                // replaced again and again while a brush moves; free it at once
};

struct Instance {
    std::uint64_t id = 0;
    std::shared_ptr<const Model> model;
    core::Mat4 world{};                // mesh -> world
    assets::Aabb bounds{};             // world
    bool ghost = false;                // placement preview: see-through, not solid, not pickable
    std::uint32_t replaces = assets::kInvalid;   // the object of the cooked track this is drawn instead of
    bool paint = false;                // a painted layer over the ground, drawn after all of it
    bool solid = true;
};

// What the last main view drew: world point p lands on the picture at
// (dot(u, p1) / dot(w, p1), dot(v, p1) / dot(w, p1)), 0..1 from the top left, p1 = {p, 1}.
struct View {
    double u[4]{}, v[4]{}, w[4]{};
    float eye[3]{};
    std::uint32_t event_mask = 0;
    bool valid = false;
};

using InstanceList = std::vector<Instance>;
std::shared_ptr<const InstanceList> instances();
std::shared_mutex &world_mutex();      // shared while drawing the track, exclusive while editing it
void publish_view(const View &view);
// Editor lines for the frame being drawn with `view`. Call with world_mutex() held for reading.
Strokes marks(const View &view);

// What a point of the picture looks at, 0..1 from the top left. `solid` is the distance to the first
// thing on the ray, or -1 for the sky.
struct Aim {
    float eye[3]{}, dir[3]{};
    float solid = -1;
};
bool aim(float u, float v, Aim &out);
bool ground_below(const float p[3], float &y);

void prepare(const nlohmann::json &req);
// False when `cmd` is not a live-edit command. Otherwise `reply` holds "ok" and, on failure, "error".
bool handle(const std::string &cmd, const nlohmann::json &req, nlohmann::json &reply);
void tick();

} // namespace eod::live_edit
