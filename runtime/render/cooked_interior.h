#pragma once
#include "native_renderer.h"
#include "../../src/assets/cooked_format.h"

namespace native {
// Immutable game data. The world command takes a copy of the transform so
// late frames never consult mutable Career state on the rendering thread.
struct Interior {
    std::vector<eod::assets::Vertex> vertices;
    std::vector<uint32_t> indices;
    std::vector<eod::assets::MeshPart> parts;
    std::vector<eod::assets::TextureDesc> textures;
    std::vector<std::byte> texels;
    std::vector<std::string> texture_names;  // lower case; empty when nothing here glows
};
struct InteriorPlacement {
    const Interior *model = nullptr; // process-lifetime retail room
    float matrix[16]{};
};
inline thread_local InteriorPlacement active_interior;
struct WorldSubmission {
    Packet packet;
    uint32_t event_mask;
    InteriorPlacement interior;
};
}
