#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

namespace eod::physics {
using MapPoint = std::array<float, 3>;

struct MapContact {
    MapPoint point{}, normal{};
    float fraction{}, penetration{};
    uint32_t surface = 6;  // retail SCOL surface/material id (default 6)
};

// Mesh coordinates and all queries are in guest world metres (Y up).
class CustomMapCollision {
  public:
    bool build(const std::vector<MapPoint>& vertices, const std::vector<uint32_t>& indices,
               const std::vector<uint8_t>& surfaces = {});

    // Highest triangle beneath this point in the specified vertical interval.
    bool ground(const MapPoint& top, float bottom, MapContact& hit) const;

    // Translate an oriented chassis box from start to end, preserving its axes.
    // A starting overlap reports the minimum translation required for separation.
    bool sweep_box(const MapPoint& start, const MapPoint& end, const std::array<MapPoint, 3>& axes,
                   const MapPoint& half, MapContact& hit) const;

    // Maximum absolute XZ coordinate of the built collision mesh (for dynamic broadphase & far-clip scaling).
    float world_extent() const { return world_extent_; }

  private:
    struct Triangle {
        MapPoint vertices[3], normal;
        uint32_t ordinal;
        uint32_t surface = 6;
    };
    struct Node {
        MapPoint low, high;
        uint32_t first, count, right;
    };
    std::vector<Triangle> triangles_;
    std::vector<Node> nodes_;
    float world_extent_ = 1000.0f;
    uint32_t partition(uint32_t first, uint32_t count);
    template <class Visit> void query(const MapPoint& low, const MapPoint& high, Visit&& visit) const;
};

// Objects the Creation Kit has added to the running track (live_edit.cpp); null when there are none.
void set_live_collision(std::shared_ptr<const CustomMapCollision> mesh);
std::shared_ptr<const CustomMapCollision> live_collision();
} // namespace eod::physics
