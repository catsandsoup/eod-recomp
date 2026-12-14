#include "native_kit_api.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace {

enum LapResult : int {
    Unavailable = -1,
    Valid = 0,
    ForwardLinks,
    WaypointPosition,
    EarlyLoop,
    SeparateLoop,
};

} // namespace

// Indices refer to the primary waypoints in editor order. The caller maps the
// reported index back to the visible waypoint ID and message.
extern "C" NK_EXPORT int nk_check_lap_route(const double *xyz, uint32_t node_count,
    const uint32_t *edge_pairs, uint32_t edge_count, uint32_t start_index,
    uint32_t *issue_index, uint32_t *detail) noexcept {
    if (!xyz || (edge_count && !edge_pairs) || !issue_index || !detail ||
        node_count < 3 || start_index >= node_count) {
        return Unavailable;
    }
    try {
        std::vector<uint32_t> forward_count(node_count, 0);
        std::vector<uint32_t> next(node_count, 0);
        for (std::size_t i = 0; i < edge_count; ++i) {
            const auto from = edge_pairs[2 * i];
            const auto to = edge_pairs[2 * i + 1];
            if (from >= node_count || to >= node_count) {
                return Unavailable;
            }
            ++forward_count[from];
            next[from] = to;
        }
        for (std::size_t i = 0; i < node_count; ++i) {
            if (forward_count[i] != 1) {
                *issue_index = static_cast<uint32_t>(i);
                *detail = forward_count[i];
                return ForwardLinks;
            }
            const auto *a = xyz + 3 * i;
            const auto *b = xyz + 3 * static_cast<std::size_t>(next[i]);
            const double length = std::hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
            if (!std::isfinite(length) || length < 0.01) {
                *issue_index = static_cast<uint32_t>(i);
                return WaypointPosition;
            }
        }

        std::vector<bool> visited(node_count, false);
        auto current = start_index;
        while (!visited[current]) {
            visited[current] = true;
            current = next[current];
        }
        if (current != start_index) {
            *issue_index = current;
            return EarlyLoop;
        }
        const auto missing = std::find(visited.cbegin(), visited.cend(), false);
        if (missing != visited.cend()) {
            *issue_index = static_cast<uint32_t>(missing - visited.cbegin());
            return SeparateLoop;
        }
        return Valid;
    } catch (...) {
        return Unavailable;
    }
}
