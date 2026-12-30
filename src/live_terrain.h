// live_terrain.h - ground sculpted and painted in the Creation Kit, redrawn while the game runs.
//
// The track's ground pieces are large triangles. Every piece the editor touched is drawn again as a
// finer mesh in its place, with the painted layers on top. Everything here runs on the game thread.
#pragma once
#include "core/spatial.h"
#include "live_edit.h"
#include "live_track.h"
#include "terrain_shape.h"

namespace eod::live_edit {

struct GroundPiece {
    std::uint32_t object = 0;                 // in the cooked track
    std::shared_ptr<const Model> model;       // in world space
    std::shared_ptr<const Model> paint;       // the layers over it, null without any
};

class LiveTerrain {
public:
    // terrain.new {"n","extent"}: unchanged ground, ready for patches. terrain.load {"path"}: a whole
    // EODTDLT1 file. terrain.patch {"x","z","w","h","heights","surface","strength","holes"}: w by h cells
    // from cell x, z, and their (w+1) by (h+1) corners; each a list or one number for all, and
    // {"patches":[...]} takes several. terrain.clear: the track's own ground. terrain.layers {"layers":[{"surface","key","tile"}]}: what
    // each painted surface looks like; "key" names a model whose first texture is used.
    nlohmann::json request(const std::string &cmd, const nlohmann::json &req);
    // Redraws what changed since the last call. True when `pieces` changed.
    bool rebuild(const core::TrackWorld &w, const TrackObjects &track);
    void track_changed();                     // another track: every piece has to be made again
    const std::vector<GroundPiece> &pieces() const { return pieces_; }
    bool is_ground(const core::TrackWorld &w, const TrackObject &o);

private:
    struct Layer {
        std::uint8_t surface = 0;
        std::string key;
        float tile = 8;
    };
    void touch(float x0, float z0, float x1, float z1);
    GroundPiece redraw(const core::TrackWorld &w, const TrackObject &o, const terrain::Shape &s) const;

    std::vector<GroundPiece> pieces_;
    std::vector<Layer> layers_;
    std::unordered_map<std::uint32_t, bool> ground_;      // by object
    float dirty_[4]{};                                    // x0, z0, x1, z1
    bool dirty_any_ = false;
};

// The first ground under (x, from_y, z) no further down than `reach`, as it is now. hit.t is the distance.
bool ground_ray(const core::TrackWorld &w, float x, float from_y, float z, float reach, core::RayHit &hit);

}  // namespace eod::live_edit
