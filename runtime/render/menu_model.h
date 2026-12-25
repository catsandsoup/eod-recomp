// menu_model.h - one lit 3D model drawn into a picture the menu shows (runtime/render/menu_model.hlsl).
//
// The menu publishes a View; the overlay pass draws it when its texture kOverlayModelTex (runtime/ui/overlay.h) is on
// screen, and only when the View changed. The picture is complete: dark studio backdrop, floor shadow and the model.
#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <vector>

namespace menu_model {

// RGBA picture with every smaller level behind it, ready to upload. Never changed after it is made.
struct Image {
    uint32_t w = 0, h = 0, levels = 0;
    std::vector<uint8_t> rgba;
};
std::shared_ptr<const Image> make_image(uint32_t w, uint32_t h, std::vector<uint8_t> rgba);

struct Vertex { float pos[3], normal[3], uv[2]; };
struct Material { float roughness = 0.42f, metallic = 0, coat = 0.35f, effect = 0; };
// What a run of triangles wears: Fixed takes Range::image, the others the View's own pictures.
enum Wear : uint8_t { Fixed, Body, FrontBumper, RearBumper, Trim, Rim0, Rim1, Rim2, Rim3, Interior0, Interior1, Interior2, WearCount };  // Interior*: the cabins seen from outside
struct Range { uint32_t first = 0, count = 0; Wear wear = Fixed; std::shared_ptr<const Image> image; Material material{0.72f, 0, 0, 0}; };
struct Mesh {
    std::vector<Vertex> vertices;   // plain triangles
    std::vector<Range> ranges;
    float low[3]{}, high[3]{};      // bounds, wheels included; low[1] is the floor
};
struct Coat {
    std::shared_ptr<const Image> image;   // none: Range::image stays
    Material material;
    std::shared_ptr<const Image> finish;  // each point's roughness, metallic, coat and effect (pack_paint_effect) instead of material
};

struct View {
    std::shared_ptr<const Mesh> mesh;
    std::array<Coat, WearCount> coats;
    float eye[3]{}, right[3]{1, 0, 0}, up[3]{0, 1, 0}, forward[3]{0, 0, 1};
    float tan_x = 0.5f, tan_y = 0.3f;     // half picture size at distance 1
    float centre_x = 0, centre_y = 0;     // moves the picture, in halves of its size
    int w = 0, h = 0;                     // pixels
};
// Around the model's middle: yaw 0 looks at the nose, pitch lifts the camera. Distance and lens keep any car the same size.
void orbit(View &view, float yaw, float pitch, float zoom = 1);

void show(std::shared_ptr<const View> view);  // any thread
bool available();                             // the running renderer can draw it

// Renderer thread, from the overlay pass. size(): the picture wanted (false: none). changed(): it needs drawing again.
bool size(int &w, int &h);
bool changed(uint64_t image);
bool draw(void *command_buffer, uint64_t image, uint64_t recording, uint64_t completed);

}  // namespace menu_model
