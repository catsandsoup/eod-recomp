#pragma once
// Shared bit flags and packed metadata helpers for the Unified Open-World Road Node Graph
// stored natively in eod::assets::Section::RouteLines / RouteNodes / RouteLinks.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace eod::open_world_graph {

// RouteNode::flags bitmask
constexpr uint32_t RN_PAVED       = 1u << 0;
constexpr uint32_t RN_DIRT        = 1u << 1;
constexpr uint32_t RN_INTERSTATE  = 1u << 2;
constexpr uint32_t RN_RAMP        = 1u << 3;
constexpr uint32_t RN_VENUE_LOOP  = 1u << 4;
constexpr uint32_t RN_SUICIDE_REV = 1u << 5;
constexpr uint32_t RN_JUNCTION    = 1u << 6;
constexpr uint32_t RN_REVERSE_LN  = 1u << 7;
constexpr uint32_t RN_TOUGE       = 1u << 8;

// Pack (lane_count [0..255], region_id [0..255], speed_limit_dmps [0..65535]) into RouteNode::lanes
inline uint32_t pack_node_meta(uint8_t lane_count, uint8_t region_id, float speed_limit_mps) {
    const uint32_t dmps = uint32_t(std::clamp(int(std::lround(speed_limit_mps * 10.0f)), 50, 650));
    return uint32_t(lane_count) | (uint32_t(region_id) << 8) | (dmps << 16);
}

inline uint8_t unpack_lane_count(uint32_t packed) { return uint8_t(packed & 0xFFu); }
inline uint8_t unpack_region_id(uint32_t packed) { return uint8_t((packed >> 8) & 0xFFu); }
inline float unpack_speed_limit_mps(uint32_t packed) {
    const uint32_t dmps = (packed >> 16) & 0xFFFFu;
    return dmps >= 50 ? (float(dmps) * 0.1f) : 28.0f;
}

}  // namespace eod::open_world_graph
