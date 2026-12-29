#include "plume_scene.h"
#include "plume_vulkan.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#ifdef __APPLE__
#include <dlfcn.h>
#endif

namespace plume {
std::unique_ptr<RenderInterface> CreateVulkanInterface();
}

namespace {
using namespace plume;
using namespace native::scene;

constexpr uint32_t width = 64, height = 64;
constexpr RenderFormat format = RenderFormat::R8G8B8A8_UNORM;

bool matches(const uint8_t *pixel, int r, int g, int b) {
    return std::abs(pixel[0] - r) <= 1 && std::abs(pixel[1] - g) <= 1 && std::abs(pixel[2] - b) <= 1;
}

// The colour the Modern shader stores for an authored sRGB colour: hdr_encode(srgb_to_linear(c)) in
// native_modern.hlsl. Unlit surfaces are first brightened by luminance.
std::array<int, 3> modern_tone(float r, float g, float b, bool unlit) {
    std::array<float, 3> c{std::pow(r, 2.2f), std::pow(g, 2.2f), std::pow(b, 2.2f)};
    if (unlit) {
        const float t = std::clamp((0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2] - 0.55f) / 0.43f, 0.f, 1.f);
        for (float &v : c) v *= 1.f + t * t * (3.f - 2.f * t) * 0.85f;
    }
    const float low = std::min({c[0], c[1], c[2]});
    const float offset = low < 0.08f ? low - 6.25f * low * low : 0.04f;
    for (float &v : c) v -= offset;
    const float peak = std::max({c[0], c[1], c[2]});
    if (peak >= 0.76f) {
        const float d = 0.24f, compressed = 1.f - d * d / (peak + d - 0.76f);
        const float grey = 1.f - 1.f / (0.15f * (peak - compressed) + 1.f);
        for (float &v : c) v = v * compressed / peak * (1.f - grey) + compressed * grey;
    }
    std::array<int, 3> out{};
    for (int i = 0; i < 3; ++i) {
        const float v = std::clamp(c[i], 0.f, 1.f);
        out[i] = int(std::lround(255.f * (v <= 0.0031308f ? v * 12.92f : 1.055f * std::pow(v, 1.f / 2.4f) - 0.055f)));
    }
    return out;
}

enum class Draw { Classic, ModernFog, ModernTexture, ModernZeroAlpha, PaintStandard, PaintFlake, PaintPearl, PaintIridescent };

bool render(RenderDevice &dev, PipelineCache &scene, Draw draw, uint32_t *observed = nullptr) {
    const bool paint = draw == Draw::PaintStandard || draw == Draw::PaintFlake || draw == Draw::PaintPearl || draw == Draw::PaintIridescent;
    const bool modern = draw != Draw::Classic && !paint;
    auto queue = dev.createCommandQueue(RenderCommandListType::DIRECT);
    if (!queue) return false;
    auto list = queue->createCommandList();
    auto fence = dev.createCommandFence();
    auto color = dev.createTexture(RenderTextureDesc::ColorTarget(width, height, format));
    auto texture = dev.createTexture(RenderTextureDesc::Texture2D(2, 2, 1, format));
    RenderSamplerDesc filter;
    filter.minFilter = filter.magFilter = RenderFilter::NEAREST;
    auto sampler = dev.createSampler(filter);
    auto texture_set = dev.createDescriptorSet(texture_desc());
    auto environment_set = dev.createDescriptorSet(environment_desc());
    auto staging = dev.createBuffer(RenderBufferDesc::UploadBuffer(512));
    auto readback = dev.createBuffer(RenderBufferDesc::ReadbackBuffer(width * height * 4));
    static const Vertex vertices[] = {
        {{-.8f, -.7f, .5f}, {0, 0}, {}, {180, 85, 45, 128}},
        {{ .8f, -.7f, .5f}, {1, 0}, {}, {180, 85, 45, 128}},
        {{  0.f,  .8f, .5f}, {.5f, 1}, {}, {180, 85, 45, 128}},
    };
    static const uint32_t indices[] = {0, 1, 2};
    // Modern draws exercise a slice after an empty region of the upload page.
    const uint64_t vertex_offset = modern ? 256 : 0;
    const uint64_t index_offset = vertex_offset + sizeof vertices;
    auto mesh = dev.createBuffer(RenderBufferDesc::UploadBuffer(
        index_offset + sizeof indices, RenderBufferFlag::VERTEX | RenderBufferFlag::INDEX));
    auto environment = dev.createBuffer(RenderBufferDesc::UploadBuffer(8 * sizeof(float), RenderBufferFlag::CONSTANT));
    uint32_t key = (0xFu << 8) | (modern ? K_MODERN : 0u);
    if (draw == Draw::ModernZeroAlpha) key |= K_GENERIC | (2u << 16) | (3u << 18);
    auto *pipeline = scene.pipeline(key);
    if (!list || !fence || !color || !texture || !sampler || !texture_set || !environment_set ||
        !staging || !readback || !mesh || !environment || !pipeline) return false;
    const RenderTexture *attachments[] = {color.get()};
    auto framebuffer = dev.createFramebuffer(RenderFramebufferDesc(attachments, 1, nullptr));
    if (!framebuffer) return false;

    auto *mesh_bytes = static_cast<uint8_t *>(mesh->map());
    if (!mesh_bytes) return false;
    std::memset(mesh_bytes, 0, vertex_offset);
    std::memcpy(mesh_bytes + vertex_offset, vertices, sizeof vertices);
    if (paint) {
        auto *v=reinterpret_cast<Vertex*>(mesh_bytes+vertex_offset);
        for (size_t i=0;i<3;++i) { v[i].n[2]=-127; v[i].n[3]=1; }
    }
    std::memcpy(mesh_bytes + index_offset, indices, sizeof indices);
    mesh->unmap();
    auto *pixels = static_cast<uint8_t *>(staging->map());
    if (!pixels) return false;
    const uint8_t top[] = {255, 0, 0, 255, 0, 255, 0, 255};
    const uint8_t bottom[] = {0, 0, 255, 255, 255, 255, 0, 255};
    if (paint) {
        const uint8_t neutral[] = {128,128,128,255,128,128,128,255};
        std::memcpy(pixels,neutral,sizeof neutral);std::memcpy(pixels+256,neutral,sizeof neutral);
    } else {
        std::memcpy(pixels, top, sizeof top);
        std::memcpy(pixels + 256, bottom, sizeof bottom);
    }
    staging->unmap();
    void *params = environment->map();
    if (!params) return false;
    const float fog[] = {0, 1, 0, 0, 0, 1, 1, 1};
    std::memcpy(params, fog, sizeof fog);
    environment->unmap();
    texture_set->setTexture(0, texture.get(), RenderTextureLayout::SHADER_READ);
    texture_set->setSampler(1, sampler.get());
    texture_set->setTexture(2, texture.get(), RenderTextureLayout::SHADER_READ);
    environment_set->setBuffer(0, environment.get(), 8 * sizeof(float));

    list->begin();
    list->barriers(RenderBarrierStage::COPY, RenderTextureBarrier(texture.get(), RenderTextureLayout::COPY_DEST));
    list->copyTextureRegion(RenderTextureCopyLocation::Subresource(texture.get()),
                            RenderTextureCopyLocation::PlacedFootprint(staging.get(), format, 2, 2, 1, 64));
    const RenderTextureBarrier draw_barriers[] = {
        {texture.get(), RenderTextureLayout::SHADER_READ}, {color.get(), RenderTextureLayout::COLOR_WRITE}};
    list->barriers(RenderBarrierStage::GRAPHICS, draw_barriers, 2);
    list->setFramebuffer(framebuffer.get());
    list->setViewports(RenderViewport(0, 0, width, height));
    list->setScissors(RenderRect(0, 0, width, height));
    list->clearColor(0, RenderColor(0, 0, draw == Draw::ModernZeroAlpha ? 1 : 0, 1));
    list->setGraphicsPipelineLayout(scene.layout());
    list->setPipeline(pipeline);
    list->setGraphicsDescriptorSet(texture_set.get(), 0);
    if (modern) list->setGraphicsDescriptorSet(environment_set.get(), 1);
    PushConstants push{};
    push.cx[0] = push.cy[1] = push.cz[2] = push.cw[3] = 1;
    push.cw[2] = 1;  // model-space eye z = -1, fog saturates at a distance of 1
    push.ambient[3] = 128;
    if (draw == Draw::ModernZeroAlpha) {
        push.ambient[3] = 0;
        push.mode[0] = 0x4000u;
    }
    if (draw == Draw::ModernFog) push.mode[2] = 1u << 31;  // Modern authored fog
    if (draw == Draw::ModernTexture) {
        push.mode[0] = 1u | (1u << 2);  // texture decal
        push.mode[2] = 1u << 27;        // unlit
    }
    if(paint) {
        const uint32_t effect=draw==Draw::PaintFlake?1u:draw==Draw::PaintPearl?2u:draw==Draw::PaintIridescent?3u:0u;
        push.mode[0]=1u|(1u<<2)|0x400u|(effect<<27); // textured car body, authored effect
        push.mode[2]=0xC0000000u|(12u<<16)|(6u<<21)|(3u<<26);
        push.light[0]=-.2f;push.light[2]=-.98f;  // the eye is at z = -1
        push.light[3]=.2f;
        push.diffuse[0]=push.diffuse[1]=push.diffuse[2]=80.f;
        push.ambient[0]=push.ambient[1]=push.ambient[2]=20.f;
        const float half_z=.98f;std::memcpy(&push.mode[3],&half_z,sizeof half_z);
    }
    list->setGraphicsPushConstants(0, &push, 0, sizeof push);
    bind_indexed_mesh(*list, *mesh, sizeof vertices, index_offset, sizeof indices, vertex_offset);
    list->drawIndexedInstanced(3, 1, 0, 0, 0);
    list->setFramebuffer(nullptr);
    list->barriers(RenderBarrierStage::COPY, RenderTextureBarrier(color.get(), RenderTextureLayout::COPY_SOURCE));
    list->copyTextureRegion(RenderTextureCopyLocation::PlacedFootprint(readback.get(), format, width, height, 1, width),
                            RenderTextureCopyLocation::Subresource(color.get()));
    list->end();
    queue->executeCommandLists(list.get(), fence.get());
    queue->waitForCommandFence(fence.get());

    const auto *bytes = static_cast<const uint8_t *>(readback->map());
    if (!bytes) return false;
    const auto *middle = bytes + (height / 2 * width + width / 2) * 4;
    std::printf("%s center (%u, %u, %u), corner (%u, %u, %u)\n", modern ? "Modern" : "Classic",
                middle[0], middle[1], middle[2], bytes[0], bytes[1], bytes[2]);
    bool drawn;
    if(paint) {
        drawn=middle[0]>0&&middle[1]>0&&middle[2]>0;
        if(observed)*observed=uint32_t(middle[0])|(uint32_t(middle[1])<<8)|(uint32_t(middle[2])<<16);
    } else if (draw == Draw::ModernTexture) {
        auto pixel = [&](uint32_t x, uint32_t y) { return bytes + (y * width + x) * 4; };
        auto shows = [&](uint32_t x, uint32_t y, float r, float g, float b) {
            const auto want = modern_tone(r, g, b, true);
            return matches(pixel(x, y), want[0], want[1], want[2]);
        };
        drawn = shows(24, 24, 1, 0, 0) && shows(40, 24, 0, 1, 0) && shows(29, 38, 0, 0, 1) && shows(34, 38, 1, 1, 0);
        if (!drawn) std::fprintf(stderr, "Modern decal did not sample the four UV quadrants\n");
    } else if (draw == Draw::ModernZeroAlpha) {
        drawn = matches(middle, 0, 0, 255) && middle[3] == 0 && bytes[3] == 255;
    } else {
        const auto fog_tone = modern_tone(0, 1, 0, false);
        drawn = modern ? matches(middle, fog_tone[0], fog_tone[1], fog_tone[2]) : matches(middle, 180, 85, 45);
    }
    const bool valid = drawn && matches(bytes, 0, 0, draw == Draw::ModernZeroAlpha ? 255 : 0);
    readback->unmap();
    return valid;
}
}

int main(int argc,char** argv) {
#ifdef __APPLE__
    void *loader = dlopen(EOD_VULKAN_LOADER, RTLD_NOW | RTLD_LOCAL | RTLD_FIRST);
    auto get_proc = loader ? reinterpret_cast<PFN_vkGetInstanceProcAddr>(dlsym(loader, "vkGetInstanceProcAddr")) : nullptr;
    if (!get_proc) {
        std::fprintf(stderr, "Plume scene test requires a Vulkan loader\n");
        return 77;
    }
    volkInitializeCustom(get_proc);
#endif
    auto api = plume::CreateVulkanInterface();
    auto dev = api ? api->createDevice("") : nullptr;
    if (!dev) {
        std::fprintf(stderr, "Plume scene test requires a Vulkan device\n");
        return 77;
    }
    native::scene::PipelineCache scene;
    if(!scene.initialize(*dev))return 1;
    if(argc==2&&std::strcmp(argv[1],"--paint-only")==0){
        uint32_t standard=0,flake=0,pearl=0,iridescent=0;
        const bool standard_ok=render(*dev,scene,Draw::PaintStandard,&standard);
        const bool flake_ok=render(*dev,scene,Draw::PaintFlake,&flake);
        const bool pearl_ok=render(*dev,scene,Draw::PaintPearl,&pearl);
        const bool iridescent_ok=render(*dev,scene,Draw::PaintIridescent,&iridescent);
        if(!standard_ok||!flake_ok||!pearl_ok||!iridescent_ok||standard==flake||standard==pearl||standard==iridescent){
            std::fprintf(stderr,"Classic authored paint material test failed\n");return 1;
        }
        return 0;
    }
    if (!render(*dev, scene, Draw::Classic) || !render(*dev, scene, Draw::ModernFog) ||
        !render(*dev, scene, Draw::ModernTexture) || !render(*dev, scene, Draw::ModernZeroAlpha)) {
        std::fprintf(stderr, "Shared Plume scene draw failed\n");
        return 1;
    }
    return 0;
}
