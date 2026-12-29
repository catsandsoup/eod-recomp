// live_marks.h - lines the Creation Kit draws into the running world: shape outlines, brush rings
// and guides. They are built for the camera of the frame being drawn, so they never trail behind the
// picture, and the world's own depth hides whatever is behind something solid.
#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include "assets/cooked_format.h"
#include "core/track_world.h"

namespace eod::live_edit {

struct View;
using Point = std::array<float, 3>;

struct Paint {
    float color[4]{1, 1, 1, 1};   // 0..1
    float width = 2;              // pixels on a 720-line picture
};
struct Line {
    std::vector<Point> points;
    Paint paint;
};

// One mesh for outlining: its triangles, and its edges with the far corners of the triangles that
// share them.
struct Edges {
    struct Edge {
        std::uint32_t a, b;
        std::uint32_t corner[4];
        std::uint32_t corners;
    };
    std::vector<Point> points;
    std::vector<Edge> edges;
    std::vector<std::array<std::uint32_t, 3>> faces;
};
class EdgeBuilder {
  public:
    void add(std::span<const assets::Vertex> vertices, std::span<const std::uint32_t> triangles);
    std::shared_ptr<const Edges> finish();

  private:
    std::vector<Point> points_;
    std::vector<std::array<std::uint32_t, 3>> faces_;
};

// Flat triangles ready to draw. The renderer takes transparency per draw, hence the runs.
struct Strokes {
    struct Run {
        std::uint32_t first, count;
        float alpha;
    };
    std::vector<assets::Vertex> vertices;
    std::vector<Run> runs;

    void line(const View &view, const Point &a, const Point &b, const Paint &paint);
    // One clean line around the shape as the camera sees it, without its inner creases.
    void outline(const View &view, const Edges &edges, const core::Mat4 &world, const Paint &paint);
};

} // namespace eod::live_edit
