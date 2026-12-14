#include "native_kit_api.h"

#include <cmath>
#include <cstddef>

int nk_pack_map_geometry(const NkMapMesh *parts, size_t part_count,
                         float *positions, float *colors, uint32_t vertex_capacity,
                         uint32_t *indices, size_t index_capacity) {
    uint32_t vertex_offset = 0;
    size_t index_offset = 0;
    for (size_t part_index = 0; part_index < part_count; ++part_index) {
        const auto &part = parts[part_index];
        if (part.vertex_count > vertex_capacity - vertex_offset ||
            part.index_count > index_capacity - index_offset || part.index_count % 3 != 0 ||
            part.vertex_stride < 3) {
            return static_cast<int>(part_index + 1);
        }
        for (uint32_t index = 0; index < part.index_count; ++index) {
            const uint32_t vertex = part.indices[index];
            if (vertex >= part.vertex_count)
                return static_cast<int>(part_index + 1);
            indices[index_offset + index] = vertex + vertex_offset;
        }
        for (uint32_t vertex = 0; vertex < part.vertex_count; ++vertex) {
            const float *point = part.vertices + static_cast<size_t>(vertex) * part.vertex_stride;
            const size_t output = 3 * (static_cast<size_t>(vertex_offset) + vertex);
            for (size_t axis = 0; axis < 3; ++axis) {
                const float *m = part.transform + 4 * axis;
                const float position = point[0] * m[0] + point[1] * m[1] + point[2] * m[2] + m[3];
                if (!std::isfinite(position))
                    return static_cast<int>(part_index + 1);
                positions[output + axis] = position;
                colors[output + axis] = part.color[axis];
            }
        }
        vertex_offset += part.vertex_count;
        index_offset += part.index_count;
    }
    return 0;
}
