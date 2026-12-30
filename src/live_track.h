// live_track.h - every object that belongs to the track, whoever draws it.
//
// Three parts of the engine draw a track, and each keeps its objects somewhere else:
//  - Scenery   plain models, terrain that depends on the race, signs, trees and lamps: the cooked-world renderer.
//  - Display   flags, banners, drones and placed signs: the game's own display objects, through
//              RenderQueueSubmitModel (0x34BDA8) and RenderQueueSubmitWorldModel (0x34CC98).
//  - Breakable cones, tyres, fences, boxes: physical objects in the 'OBST' part of the phob list.
//    Concrete walls, trailers and tanks come from the same event files but stand still: `fixed`.
//
// The Creation Kit names an object by one number: the disc offset of its model, or
// kByRecord | record for a model that is placed several times, or kByEvent | n for a breakable.
// Everything here runs on the game thread.
#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>

#include "core/track_world.h"

namespace eod::live_edit {

inline constexpr std::uint32_t kByRecord = 0x40000000u, kByEvent = 0x80000000u;

enum class TrackKind : std::uint8_t { Scenery, Display, Breakable };

struct TrackObject {
    std::uint32_t number = 0;
    TrackKind kind = TrackKind::Scenery;
    std::uint32_t object = 0;          // in the cooked track
    std::uint32_t phob = 0;            // breakables: the live physical object, 0 while there is none
    core::Mat4 original{};             // cooked mesh -> world, as the disc has it
    core::Mat4 seat{};                 // where the game really has a fixed one; else `original`
    core::Mat4 home{};                 // the same place for an object with its origin at its base
    core::Mat4 change{};               // what the editor did to it: world -> world
    bool changed = false, gone = false;
    bool fixed = false;                // a breakable kind that never moves by itself
    bool physical() const { return kind == TrackKind::Breakable && !fixed; }
};

core::Mat4 multiply(const core::Mat4 &a, const core::Mat4 &b);
bool inverse(const core::Mat4 &m, core::Mat4 &out);        // of an affine matrix; false when flat
bool rigid(const core::Mat4 &m);                           // only moves and turns

namespace game { struct Breakable; }

class TrackObjects {
public:
    void adopt(core::TrackWorld &w);
    void clear();
    TrackObject *find(std::uint32_t number);
    TrackObject *of_object(std::uint32_t object);
    const std::vector<TrackObject> &all() const { return objects_; }
    // Puts the object at `transform` (null: where the disc has it), or takes it away.
    void apply(core::TrackWorld &w, TrackObject &o, const core::Mat4 *transform, bool gone);
    // Brings the cooked matrices of everything that moves by itself up to date for picking.
    void refresh(core::TrackWorld &w);
    // False for something that drives or flies around until the game has drawn it once: only then is
    // it known where it is.
    bool placed(const core::TrackWorld &w, const TrackObject &o) const;
    // On screen in the race that is running now.
    bool present(const core::TrackWorld &w, const TrackObject &o, std::uint32_t event_mask) const;

    // Things the race has standing around that are missing from this list.
    std::size_t unlisted() const { return unlisted_; }

private:
    void pair_breakables(const std::vector<game::Breakable> &live);
    std::vector<TrackObject> objects_;
    std::unordered_map<std::uint32_t, std::size_t> by_number_, by_object_;
    std::size_t unlisted_ = 0;
    std::uint64_t paired_ = 0;         // which set of physical objects the breakables are paired with
};

// ---- the running game's side (live_track_game.cpp; tests/live_link_test.cpp has a stand-in)
struct DisplayEdit {
    core::Mat4 change{};
    bool gone = false;
};
struct Drawn {
    core::Mat4 model_to_world{};       // before the editor's change
    std::uint32_t frame = 0;
};
namespace game {
// Null: as the disc has it. `centre` is the middle of the object there.
void set_display_edit(std::uint32_t number, const DisplayEdit *edit, const float centre[3]);
void clear_display_edits();
const Drawn *last_drawn(std::uint32_t number);
std::uint32_t frame();                                                  // world pictures so far
struct Breakable {                     // one physical object
    std::uint32_t phob = 0;
    core::Mat4 spawn{};                // where the disc puts it
    core::Mat4 rest{};                 // where the game puts it when a race starts
    core::Mat4 pose{};                 // where it is
    bool fixed = false;                // `phob` is the drawn object of a wall or trailer
};
std::vector<Breakable> breakables();
void place_fixed(std::uint32_t object, const core::Mat4 &pose);          // with its shadow
void place_breakable(std::uint32_t phob, const core::Mat4 &pose);       // at rest, before the next picture
// Takes away the disc's walls and ground that belong to these triangles (9 floats each), undoing the
// previous call. A wall also shared with one of `staying` stays.
// `places`: where moved or removed fixed objects stood.
// Returns what is left of walls that were only partly theirs: unit cube -> world.
std::vector<core::Mat4> remove_disc_collision(const std::vector<std::vector<float>> &meshes, const std::vector<std::vector<float>> &staying,
                                              const std::vector<core::Mat4> &places = {});
bool disc_collision_intact();          // false once the game has loaded its collision again
struct RemovedCollision {
    std::uint32_t walls = 0, ground = 0;
};
RemovedCollision removed_disc_collision();
}  // namespace game

}  // namespace eod::live_edit
