// live_track.cpp - see live_track.h.
#include "live_track.h"

#include <algorithm>
#include <bit>
#include <cfloat>
#include <cmath>
#include <mutex>
#include <tuple>
#include <map>
#include <unordered_set>

#include "live_edit.h"

namespace eod::live_edit {
namespace {
namespace A = eod::assets;
using core::Mat4;

constexpr Mat4 kIdentity{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};

// Skies, suns, lights, fog and paths are settings or helpers, not things standing on the track.
bool is_thing(std::uint32_t subtype) {
    switch (subtype) {
    case 4: case 9: case 15: case 17: case 18: case 19: case 22: case 26: case 29: case 30: return false;
    default: return true;
    }
}

Mat4 shift(float x, float y, float z) {
    Mat4 m = kIdentity;
    m.m[12] = x, m.m[13] = y, m.m[14] = z;
    return m;
}

// Drones, cross-faders and air objects are submitted whole and can be moved while they run. Flags,
// scoreboard digits and other animations are rebuilt point by point by the game: once moved, they
// stand still.
static bool submitted_whole(std::uint32_t subtype) { return subtype == 23 || subtype == 25 || subtype == 31; }

float distance2(const float *a, const float *b) {
    float d = 0;
    for (int k = 0; k < 3; ++k) d += (a[k] - b[k]) * (a[k] - b[k]);
    return d;
}

bool same(const Mat4 &a, const Mat4 &b) {
    for (int k = 0; k < 16; ++k)
        if (std::fabs(a.m[k] - b.m[k]) > 1e-5f) return false;
    return true;
}

void set_world(core::TrackWorld &w, std::uint32_t i, const Mat4 &m) {
    std::unique_lock lock(world_mutex());
    w.set_world_matrix(i, m);
    w.world_matrices[i] = m;           // set_world_matrix drops shear
    w.world_aabbs[i] = core::transform_aabb(w.models[w.model_ids[i]].local_bounds, m);
}
}  // namespace

Mat4 multiply(const Mat4 &a, const Mat4 &b) {
    Mat4 r{};
    for (int c = 0; c < 4; ++c)
        for (int row = 0; row < 4; ++row)
            for (int k = 0; k < 4; ++k) r.m[c * 4 + row] += a.m[k * 4 + row] * b.m[c * 4 + k];
    return r;
}

bool inverse(const Mat4 &m, Mat4 &out) {
    const double a = m.m[0], b = m.m[4], c = m.m[8], d = m.m[1], e = m.m[5], f = m.m[9], g = m.m[2], h = m.m[6], i = m.m[10];
    const double det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    if (!(std::fabs(det) > 1e-12)) return false;
    const double n[9] = {(e * i - f * h) / det, (f * g - d * i) / det, (d * h - e * g) / det,
                         (c * h - b * i) / det, (a * i - c * g) / det, (b * g - a * h) / det,
                         (b * f - c * e) / det, (c * d - a * f) / det, (a * e - b * d) / det};
    out = kIdentity;
    for (int col = 0; col < 3; ++col)
        for (int row = 0; row < 3; ++row) out.m[col * 4 + row] = float(n[col * 3 + row]);
    for (int row = 0; row < 3; ++row)
        out.m[12 + row] = float(-(n[row] * m.m[12] + n[3 + row] * m.m[13] + n[6 + row] * m.m[14]));
    return true;
}

bool rigid(const Mat4 &m) {
    for (int a = 0; a < 3; ++a)
        for (int b = a; b < 3; ++b) {
            float dot = 0;
            for (int k = 0; k < 3; ++k) dot += m.m[a * 4 + k] * m.m[b * 4 + k];
            if (std::fabs(dot - (a == b ? 1.f : 0.f)) > 2e-3f) return false;
        }
    const float *x = m.m, *y = m.m + 4, *z = m.m + 8;
    return (x[1] * y[2] - x[2] * y[1]) * z[0] + (x[2] * y[0] - x[0] * y[2]) * z[1] + (x[0] * y[1] - x[1] * y[0]) * z[2] > 0;
}

void TrackObjects::clear() {
    objects_.clear();
    by_number_.clear();
    by_object_.clear();
    paired_ = 0, unlisted_ = 0;
    game::clear_display_edits();
}

void TrackObjects::adopt(core::TrackWorld &w) {
    clear();
    std::uint32_t event = 0;
    // The same cone is listed once for every kind of race it appears in. It is one object.
    std::map<std::tuple<std::uint32_t, long, long, long>, std::size_t> props;
    const auto original = w.file().get<Mat4>(A::Section::ObjWorldMatrices);
    for (std::uint32_t i = 0; i < w.object_count(); ++i) {
        const auto &cold = w.cold[i];
        const bool prop = cold.flags & A::OBJ_EVENT_MEMBER;
        const std::uint32_t nth = prop ? event++ : 0;
        if (w.model_ids[i] >= w.models.size() || i >= original.size()) continue;
        const auto &model = w.models[w.model_ids[i]];
        if (!prop && (!is_thing(model.subtype) || !model.tri_count)) continue;
        TrackObject o;
        o.object = i;
        if (prop) {
            o.kind = TrackKind::Breakable;
            o.number = kByEvent | nth;
        } else {
            o.kind = model.subtype == 0 || model.subtype == 20 || model.subtype == 33 || core::turns_to_camera(model.subtype) ? TrackKind::Scenery : TrackKind::Display;
            const bool repeated = (cold.flags & A::OBJ_DYNO) || by_number_.contains(cold.model_offset);
            o.number = repeated ? kByRecord | cold.record_offset : cold.model_offset;
        }
        const auto &b = model.local_bounds;
        o.original = o.seat = original[i];
        o.home = multiply(o.original, shift(.5f * (b.min[0] + b.max[0]), b.min[1], .5f * (b.min[2] + b.max[2])));
        o.change = kIdentity;
        if (prop) {
            const float *p = o.original.m + 12;
            const auto cell = [&](int k, int step) { return std::lround(p[k] * 10) + step; };
            std::size_t twin = objects_.size();
            for (int n = 0; n < 27 && twin == objects_.size(); ++n) {
                const auto at = props.find({w.model_ids[i], cell(0, n % 3 - 1), cell(1, n / 3 % 3 - 1), cell(2, n / 9 - 1)});
                if (at != props.end() && distance2(objects_[at->second].original.m + 12, p) < .03f * .03f) twin = at->second;
            }
            if (twin != objects_.size()) {
                by_object_[i] = twin;
                continue;
            }
            props.try_emplace({w.model_ids[i], cell(0, 0), cell(1, 0), cell(2, 0)}, objects_.size());
        }
        if (!by_number_.try_emplace(o.number, objects_.size()).second) continue;
        by_object_[i] = objects_.size();
        objects_.push_back(o);
    }
}

TrackObject *TrackObjects::find(std::uint32_t number) {
    const auto it = by_number_.find(number);
    return it == by_number_.end() ? nullptr : &objects_[it->second];
}
TrackObject *TrackObjects::of_object(std::uint32_t object) {
    const auto it = by_object_.find(object);
    return it == by_object_.end() ? nullptr : &objects_[it->second];
}

void TrackObjects::apply(core::TrackWorld &w, TrackObject &o, const Mat4 *transform, bool gone) {
    Mat4 back;
    o.change = kIdentity;
    if (transform && inverse(o.home, back)) o.change = multiply(*transform, back);
    o.changed = !same(o.change, kIdentity);
    if (!o.changed) o.change = kIdentity;
    o.gone = gone;
    set_world(w, o.object, multiply(o.change, o.seat));
    {
        std::unique_lock lock(world_mutex());
        w.set_deleted(o.object, gone);
        auto &flags = w.edit_flags[o.object];
        flags &= std::uint8_t(~core::EDIT_DRAW_STATIC);
        // The physics only knows moves and turns. A resized or skewed breakable stands as scenery.
        const bool still = o.kind == TrackKind::Display && !submitted_whole(w.models[w.model_ids[o.object]].subtype);
        if (!gone && ((o.kind == TrackKind::Breakable && !rigid(o.change)) || (still && o.changed))) flags |= core::EDIT_DRAW_STATIC;
    }
    if (o.kind == TrackKind::Display) {
        const DisplayEdit edit{o.change, gone || (w.edit_flags[o.object] & core::EDIT_DRAW_STATIC) != 0};
        const auto box = core::transform_aabb(w.models[w.model_ids[o.object]].local_bounds, o.original);
        const float centre[3] = {.5f * (box.min[0] + box.max[0]), .5f * (box.min[1] + box.max[1]), .5f * (box.min[2] + box.max[2])};
        game::set_display_edit(o.number, o.changed || gone ? &edit : nullptr, centre);
    }
}

// Pairs the track's breakables with the physical objects of the race that was just loaded: the
// converter puts them exactly where the game does.
void TrackObjects::pair_breakables(const std::vector<game::Breakable> &live) {
    struct Match { float error; std::size_t object, phob; };
    std::vector<Match> matches;
    for (std::size_t i = 0; i < objects_.size(); ++i) {
        auto &o = objects_[i];
        if (o.kind != TrackKind::Breakable) continue;
        o.phob = 0, o.fixed = false;
        for (std::size_t p = 0; p < live.size(); ++p) {
            const float *a = live[p].spawn.m + 12, *b = o.original.m + 12;
            const float d = distance2(a, b), *up = live[p].spawn.m + 4;
            const float above = (a[0] - b[0]) * up[0] + (a[1] - b[1]) * up[1] + (a[2] - b[2]) * up[2];
            // Tracks converted before December 2026 have concrete walls and tanks too low by up to half their height.
            if (d < .05f * .05f || (live[p].fixed && above > 0 && above < 2.f && d - above * above < .05f * .05f)) matches.push_back({d, i, p});
        }
    }
    std::sort(matches.begin(), matches.end(), [](const Match &a, const Match &b) {
        return a.error != b.error ? a.error < b.error : a.object < b.object;
    });
    std::unordered_set<std::size_t> taken;
    for (const auto &m : matches)
        if (!objects_[m.object].phob && taken.insert(m.phob).second) 
            objects_[m.object].phob = live[m.phob].phob, objects_[m.object].fixed = live[m.phob].fixed,
            objects_[m.object].seat = live[m.phob].fixed ? live[m.phob].spawn : objects_[m.object].original;
    unlisted_ = live.size() - taken.size();
}

void TrackObjects::refresh(core::TrackWorld &w) {
    std::unordered_map<std::uint32_t, game::Breakable> live;
    {
        const auto list = game::breakables();
        std::uint64_t signature = list.size();
        for (const auto &b : list) {
            signature = signature * 1099511628211ull ^ b.phob;
            for (int k = 12; k < 15; ++k) signature = signature * 1099511628211ull ^ std::bit_cast<std::uint32_t>(b.spawn.m[k]);
            live.emplace(b.phob, b);
        }
        if (signature != paired_) paired_ = signature, pair_breakables(list);
    }
    for (auto &o : objects_) {
        if (o.kind == TrackKind::Display) {
            const Drawn *d = game::last_drawn(o.number);
            if (!d) continue;
            const auto &model = w.models[w.model_ids[o.object]];
            const bool dyno = w.cold[o.object].flags & A::OBJ_DYNO;
            // The cooked mesh is centred on its pivot; the game's own is not.
            const Mat4 pivot = dyno ? kIdentity : shift(model.pivot[0], model.pivot[1], model.pivot[2]);
            const Mat4 now = multiply(o.change, multiply(d->model_to_world, pivot));
            if (!same(now, w.world_matrices[o.object])) set_world(w, o.object, now);
        } else if (o.kind == TrackKind::Breakable) {
            if (!o.phob) continue;
            const auto &b = live.at(o.phob);
            const bool scenery = w.edit_flags[o.object] & core::EDIT_DRAW_STATIC;
            Mat4 rest = multiply(scenery ? kIdentity : o.change, b.spawn);
            // Below -500 the game leaves a physical object alone: that is where it parks its own.
            if (o.gone || scenery) rest.m[13] = -600.f;
            if (!same(rest, b.rest)) {
                (o.fixed ? game::place_fixed : game::place_breakable)(o.phob, rest);
            } else if (Mat4 back; !scenery && !o.gone && inverse(b.spawn, back)) {
                const Mat4 now = multiply(multiply(b.pose, back), o.seat);
                if (!same(now, w.world_matrices[o.object])) set_world(w, o.object, now);
            }
        }
    }
}

bool TrackObjects::placed(const core::TrackWorld &w, const TrackObject &o) const {
    return o.kind != TrackKind::Display || !submitted_whole(w.models[w.model_ids[o.object]].subtype) || game::last_drawn(o.number);
}
bool TrackObjects::present(const core::TrackWorld &w, const TrackObject &o, std::uint32_t event_mask) const {
    if (!w.object_alive(o.object)) return false;
    if (o.kind == TrackKind::Breakable) return o.phob != 0;
    if (o.kind == TrackKind::Display) {
        if (!submitted_whole(w.models[w.model_ids[o.object]].subtype)) return true;
        const Drawn *d = game::last_drawn(o.number);
        return d && game::frame() - d->frame < 4;
    }
    if (w.models[w.model_ids[o.object]].subtype != 20) return true;
    const std::int32_t mode = w.cold[o.object].cond_mode;
    return mode > 0 && (event_mask & (1u << (std::uint32_t(mode - 1) & 31u)));
}

}  // namespace eod::live_edit
