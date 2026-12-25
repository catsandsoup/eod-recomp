#include "menu_model.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <mutex>

namespace menu_model {
namespace {
std::mutex g_mutex;
std::shared_ptr<const View> g_view;
std::shared_ptr<const View> wanted() { const std::lock_guard lock(g_mutex); return g_view; }
}  // namespace

std::shared_ptr<const Image> make_image(uint32_t w, uint32_t h, std::vector<uint8_t> rgba) {
    if (!w || !h || w > 8192 || h > 8192 || rgba.size() != size_t(w) * h * 4) return {};
    auto out = std::make_shared<Image>();
    out->w = w;
    out->h = h;
    size_t total = 0;
    for (uint32_t lw = w, lh = h;; lw = std::max(1u, lw / 2), lh = std::max(1u, lh / 2)) {
        total += size_t(lw) * lh * 4;
        ++out->levels;
        if (lw == 1 && lh == 1) break;
    }
    out->rgba = std::move(rgba);
    out->rgba.resize(total);
    uint8_t *above = out->rgba.data();
    for (uint32_t l = 1, aw = w, ah = h; l < out->levels; ++l) {
        const uint32_t lw = std::max(1u, aw / 2), lh = std::max(1u, ah / 2);
        uint8_t *to = above + size_t(aw) * ah * 4;
        for (uint32_t y = 0; y < lh; ++y) {
            const uint8_t *r0 = above + size_t(std::min(y * 2, ah - 1)) * aw * 4, *r1 = above + size_t(std::min(y * 2 + 1, ah - 1)) * aw * 4;
            for (uint32_t x = 0; x < lw; ++x) {
                const size_t a = size_t(std::min(x * 2, aw - 1)) * 4, b = size_t(std::min(x * 2 + 1, aw - 1)) * 4;
                for (int c = 0; c < 4; ++c) to[(size_t(y) * lw + x) * 4 + c] = uint8_t((r0[a + c] + r0[b + c] + r1[a + c] + r1[b + c] + 2) / 4);
            }
        }
        above = to;
        aw = lw;
        ah = lh;
    }
    return out;
}

void orbit(View &v, float yaw, float pitch, float zoom) {
    if (!v.mesh || v.w <= 0 || v.h <= 0) return;
    const auto &m = *v.mesh;
    const float half_w = (m.high[0] - m.low[0]) * 0.5f, half_l = (m.high[2] - m.low[2]) * 0.5f, tall = m.high[1] - m.low[1];
    const float middle[3] = {(m.high[0] + m.low[0]) * 0.5f, m.low[1] + tall * 0.46f, (m.high[2] + m.low[2]) * 0.5f};
    // fits the widest and the tallest the model gets on a full turn, so it never changes size while turning
    const float aspect = float(v.w) / float(v.h), reach = std::sqrt(half_w * half_w + half_l * half_l);
    v.tan_y = 0.235f;
    v.tan_x = v.tan_y * aspect;
    const float far_w = reach * 0.93f / (v.tan_x * 0.74f) + half_w * 0.6f, far_h = (tall * 0.5f + half_w * 0.28f) / (v.tan_y * 0.56f) + half_w;
    const float distance = std::max(far_w, far_h) / std::max(0.2f, zoom);
    const float sy = std::sin(yaw), cy = std::cos(yaw), sp = std::sin(pitch), cp = std::cos(pitch);
    // the cars live in a left-handed space facing +Z (as Studio::get_camera_basis), or their lettering reads backwards
    const float back[3] = {-sy * cp, sp, cy * cp};
    for (int i = 0; i < 3; ++i) {
        v.eye[i] = middle[i] + back[i] * distance;
        v.forward[i] = -back[i];
    }
    const float right[3] = {-cy, 0, -sy}, up[3] = {sy * sp, cp, -cy * sp};
    std::copy(right, right + 3, v.right);
    std::copy(up, up + 3, v.up);
}

void show(std::shared_ptr<const View> view) {
    const std::lock_guard lock(g_mutex);
    g_view = std::move(view);
}

bool size(int &w, int &h) {
    const auto v = wanted();
    if (!v || !v->mesh || v->mesh->vertices.empty() || v->w < 16 || v->h < 16) return false;
    w = std::min(v->w, 8192);
    h = std::min(v->h, 8192);
    return true;
}
}  // namespace menu_model

#ifdef EOD_PLUME
#include "core/log.h"
#include "gs/gs_hw.h"
#include "plume_device.h"
#include "plume_vulkan.h"
#include <deque>
#include <unordered_map>

namespace menu_model {
namespace {
#include "menu_model_spv.inc"
using namespace plume;

struct Constants { float clip[4][4], light[3][4], eye[4], ground[4], view[4]; };
struct DrawConstants { float material[4], mode[4]; };
struct Texture {
    std::shared_ptr<const Image> source;
    std::unique_ptr<RenderTexture> texture;
    std::unique_ptr<RenderDescriptorSet> set;
    const Image *finish = nullptr;  // the finish picture in the set
};
struct Old {  // freed once the GPU is past it
    uint64_t serial = 0;
    std::unique_ptr<RenderBuffer> buffer;
    std::unique_ptr<RenderTexture> texture;
    std::unique_ptr<RenderDescriptorSet> set;
    std::unique_ptr<RenderFramebuffer> frame;
};
constexpr uint32_t kShadow = 2048;
struct Gpu {
    bool tried = false, ok = false;
    VulkanDevice *dev = nullptr;
    std::unique_ptr<RenderCommandQueue> queue;
    std::unique_ptr<RenderCommandList> list;
    std::unique_ptr<RenderPipelineLayout> layout;
    std::unique_ptr<RenderPipeline> backdrop, floor, solid, clear, shadow;
    std::unique_ptr<RenderSampler> sampler;
    std::unique_ptr<RenderTexture> shadow_map, colour, depth;
    std::unique_ptr<RenderFramebuffer> shadow_frame, frame;
    int w = 0, h = 0;
    std::shared_ptr<const Mesh> mesh;
    std::unique_ptr<RenderBuffer> vertices;
    std::unordered_map<const Image *, Texture> textures;
    std::shared_ptr<const Image> white;
    std::shared_ptr<const View> drawn;
    uint64_t image = 0;
    std::deque<Old> old;
} g;

RenderDescriptorSetDesc picture_desc() {
    static const RenderDescriptorRange ranges[] = {{RenderDescriptorRangeType::TEXTURE, 0, 1}, {RenderDescriptorRangeType::SAMPLER, 1, 1}, {RenderDescriptorRangeType::TEXTURE, 2, 1}};
    return RenderDescriptorSetDesc(ranges, 3);
}
RenderDescriptorSetDesc scene_desc() {
    static const RenderDescriptorRange ranges[] = {{RenderDescriptorRangeType::CONSTANT_BUFFER, 0, 1}, {RenderDescriptorRangeType::TEXTURE, 1, 1}};
    return RenderDescriptorSetDesc(ranges, 2);
}

bool start() {
    if (g.tried) return g.ok;
    g.tried = true;
    g.dev = static_cast<VulkanDevice *>(plume_device::render_device());
    if (!g.dev) return false;
    g.queue = g.dev->createCommandQueue(RenderCommandListType::DIRECT);
    if (g.queue) g.list = g.queue->createCommandList();
    namespace Stage = RenderShaderStageFlag;
    const RenderPushConstantRange push(0, 0, 0, sizeof(DrawConstants), Stage::VERTEX | Stage::PIXEL);
    const RenderDescriptorSetDesc sets[] = {picture_desc(), scene_desc()};
    g.layout = g.dev->createPipelineLayout(RenderPipelineLayoutDesc(&push, 1, sets, 2, false, true));
    RenderSamplerDesc s;
    s.minFilter = s.magFilter = RenderFilter::LINEAR;
    s.mipmapMode = RenderMipmapMode::LINEAR;
    s.addressU = s.addressV = RenderTextureAddressMode::WRAP;
    s.anisotropyEnabled = true;
    s.maxAnisotropy = uint32_t(std::clamp(g.dev->physicalDeviceProperties.limits.maxSamplerAnisotropy, 1.0f, 16.0f));
    g.sampler = g.dev->createSampler(s);
    g.shadow_map = g.dev->createTexture(RenderTextureDesc::DepthTarget(kShadow, kShadow, RenderFormat::D32_FLOAT));
    if (!g.list || !g.layout || !g.sampler || !g.shadow_map) return false;
    g.shadow_frame = g.dev->createFramebuffer(RenderFramebufferDesc(nullptr, 0, g.shadow_map.get()));

    const auto shader = [](const uint32_t *code, size_t bytes, const char *entry) { return g.dev->createShader(code, bytes, entry, RenderShaderFormat::SPIRV); };
#define SHADER(name) shader(k_native_##name, sizeof k_native_##name, #name)
    const auto vs = SHADER(vs_menu_model), vs_shadow = SHADER(vs_menu_shadow), vs_back = SHADER(vs_menu_backdrop);
    const auto ps_back = SHADER(ps_menu_backdrop), ps_floor = SHADER(ps_menu_floor), ps = SHADER(ps_menu_model);
#undef SHADER
    if (!vs || !vs_shadow || !vs_back || !ps_back || !ps_floor || !ps || !g.shadow_frame) return false;
    const RenderInputSlot slot(0, sizeof(Vertex));
    const RenderInputElement elements[] = {
        RenderInputElement("POSITION", 0, 0, RenderFormat::R32G32B32_FLOAT, 0, offsetof(Vertex, pos)),
        RenderInputElement("NORMAL", 0, 1, RenderFormat::R32G32B32_FLOAT, 0, offsetof(Vertex, normal)),
        RenderInputElement("TEXCOORD", 0, 2, RenderFormat::R32G32_FLOAT, 0, offsetof(Vertex, uv))};
    const auto pipeline = [&](const RenderShader *v, const RenderShader *p, uint32_t inputs, bool colour, bool blend, bool test, bool write) {
        RenderGraphicsPipelineDesc d;
        d.pipelineLayout = g.layout.get();
        d.vertexShader = v;
        d.pixelShader = p;
        if (inputs) { d.inputSlots = &slot; d.inputSlotsCount = 1; d.inputElements = elements; d.inputElementsCount = inputs; }
        d.primitiveTopology = RenderPrimitiveTopology::TRIANGLE_LIST;
        d.cullMode = RenderCullMode::NONE;
        d.depthTargetFormat = RenderFormat::D32_FLOAT;
        d.depthEnabled = test;
        d.depthWriteEnabled = write;
        d.depthFunction = test ? RenderComparisonFunction::LESS_EQUAL : RenderComparisonFunction::ALWAYS;
        if (colour) {
            d.multisampling = RenderMultisampling(RenderSampleCount::COUNT_4);
            d.renderTargetCount = 1;
            d.renderTargetFormat[0] = RenderFormat::R8G8B8A8_UNORM;
            d.renderTargetBlend[0] = blend ? RenderBlendDesc::AlphaBlend() : RenderBlendDesc::Copy();
            d.renderTargetBlend[0].renderTargetWriteMask = blend ? 7 : 15;
        }
        auto made = g.dev->createGraphicsPipeline(d);
        if (made && !static_cast<VulkanGraphicsPipeline *>(made.get())->vk) made.reset();
        return made;
    };
    g.backdrop = pipeline(vs_back.get(), ps_back.get(), 0, true, false, false, false);
    g.floor = pipeline(vs.get(), ps_floor.get(), 3, true, true, true, false);
    g.solid = pipeline(vs.get(), ps.get(), 3, true, false, true, true);
    g.clear = pipeline(vs.get(), ps.get(), 3, true, true, true, false);
    g.shadow = pipeline(vs_shadow.get(), nullptr, 1, false, false, true, true);
    g.white = make_image(1, 1, {150, 150, 150, 255});
    g.ok = g.backdrop && g.floor && g.solid && g.clear && g.shadow;
    if (!g.ok) LOG(LOG_CORE, "[menu model] could not set up; the menu keeps its flat car pictures");
    return g.ok;
}

template <class T> void retire(uint64_t serial, std::unique_ptr<T> &what) {
    if (!what) return;
    Old o;
    o.serial = serial;
    if constexpr (std::is_same_v<T, RenderBuffer>) o.buffer = std::move(what);
    else if constexpr (std::is_same_v<T, RenderTexture>) o.texture = std::move(what);
    else if constexpr (std::is_same_v<T, RenderDescriptorSet>) o.set = std::move(what);
    else o.frame = std::move(what);
    g.old.push_back(std::move(o));
}

RenderDescriptorSet *picture(RenderCommandList *list, const std::shared_ptr<const Image> &image, uint64_t serial, const std::shared_ptr<const Image> &finish = {}) {
    const auto &source = image ? image : g.white;
    if (finish && !picture(list, finish, serial)) return nullptr;
    const auto finish_at = finish ? g.textures.find(finish.get()) : g.textures.end();
    RenderTexture *finish_texture = finish_at != g.textures.end() ? finish_at->second.texture.get() : nullptr;
    auto &t = g.textures[source.get()];
    if (t.set && t.finish == finish.get()) return t.set.get();
    const auto bind = [&](RenderTexture *texture) {
        auto set = g.dev->createDescriptorSet(picture_desc());
        if (!set) return false;
        set->setTexture(0, texture, RenderTextureLayout::SHADER_READ);
        set->setSampler(1, g.sampler.get());
        set->setTexture(2, finish_texture ? finish_texture : texture, RenderTextureLayout::SHADER_READ);
        retire(serial, t.set);
        t.set = std::move(set);
        t.finish = finish.get();
        return true;
    };
    if (t.texture) return bind(t.texture.get()) ? t.set.get() : nullptr;
    const uint32_t w = source->w, h = source->h, levels = source->levels;
    std::vector<uint64_t> at(levels);
    uint64_t bytes = 0;
    for (uint32_t l = 0; l < levels; ++l) {
        at[l] = bytes;
        bytes += uint64_t((std::max(1u, w >> l) * 4 + 255) & ~255u) * std::max(1u, h >> l);
    }
    auto texture = g.dev->createTexture(RenderTextureDesc::Texture2D(w, h, levels, RenderFormat::R8G8B8A8_UNORM));
    auto staging = g.dev->createBuffer(RenderBufferDesc::UploadBuffer(bytes));
    auto *to = staging ? static_cast<uint8_t *>(staging->map()) : nullptr;
    if (!texture || !to) { g.textures.erase(source.get()); return nullptr; }
    const uint8_t *from = source->rgba.data();
    for (uint32_t l = 0; l < levels; ++l) {
        const uint32_t lw = std::max(1u, w >> l), lh = std::max(1u, h >> l), row = (lw * 4 + 255) & ~255u;
        for (uint32_t y = 0; y < lh; ++y, from += size_t(lw) * 4) std::memcpy(to + at[l] + size_t(y) * row, from, size_t(lw) * 4);
    }
    staging->unmap();
    list->barriers(RenderBarrierStage::COPY, RenderTextureBarrier(texture.get(), RenderTextureLayout::COPY_DEST));
    for (uint32_t l = 0; l < levels; ++l) {
        const uint32_t lw = std::max(1u, w >> l), lh = std::max(1u, h >> l);
        list->copyTextureRegion(RenderTextureCopyLocation::Subresource(texture.get(), l),
                                RenderTextureCopyLocation::PlacedFootprint(staging.get(), RenderFormat::R8G8B8A8_UNORM, lw, lh, 1, ((lw * 4 + 255) & ~255u) / 4, at[l]));
    }
    list->barriers(RenderBarrierStage::GRAPHICS, RenderTextureBarrier(texture.get(), RenderTextureLayout::SHADER_READ));
    retire(serial, staging);
    t.source = source;
    t.texture = std::move(texture);
    return bind(t.texture.get()) ? t.set.get() : nullptr;
}

void row(float (&out)[4], const float (&axis)[3], const float (&origin)[3], float scale, float add = 0) {
    for (int i = 0; i < 3; ++i) out[i] = axis[i] * scale;
    out[3] = -(axis[0] * origin[0] + axis[1] * origin[1] + axis[2] * origin[2]) * scale + add;
}

Constants constants(const View &v, int w, int h) {
    Constants c{};
    const Mesh &m = *v.mesh;
    constexpr float near_z = 0.1f, far_z = 80.0f, depth = far_z / (far_z - near_z);
    float right[4], up[4], ahead[4];
    row(right, v.right, v.eye, 1 / v.tan_x);
    row(up, v.up, v.eye, 1 / v.tan_y);
    row(ahead, v.forward, v.eye, 1);
    for (int i = 0; i < 4; ++i) {
        c.clip[0][i] = right[i] + ahead[i] * v.centre_x;
        c.clip[1][i] = up[i] + ahead[i] * v.centre_y;
        c.clip[2][i] = ahead[i] * depth;
        c.clip[3][i] = ahead[i];
    }
    c.clip[2][3] -= near_z * depth;
    // the key light sees the whole model and its shadow on the floor
    float middle[3], extent = 0;
    for (int i = 0; i < 3; ++i) {
        middle[i] = (m.low[i] + m.high[i]) * 0.5f;
        const float half = (m.high[i] - m.low[i]) * 0.5f;
        extent += half * half;
    }
    const float reach = std::sqrt(extent) * 1.25f;
    float to_light[3] = {-0.42f, 0.86f, 0.46f};
    const float n = 1 / std::sqrt(to_light[0] * to_light[0] + to_light[1] * to_light[1] + to_light[2] * to_light[2]);
    for (float &k : to_light) k *= n;
    const float flat = std::sqrt(to_light[0] * to_light[0] + to_light[2] * to_light[2]);
    const float lx[3] = {to_light[2] / flat, 0, -to_light[0] / flat};
    const float ly[3] = {to_light[1] * lx[2], to_light[2] * lx[0] - to_light[0] * lx[2], -to_light[1] * lx[0]};
    const float lz[3] = {-to_light[0], -to_light[1], -to_light[2]};
    row(c.light[0], lx, middle, 1 / reach);
    row(c.light[1], ly, middle, 1 / reach);
    row(c.light[2], lz, middle, 0.5f / reach, 0.5f);
    std::copy(v.eye, v.eye + 3, c.eye);
    c.ground[0] = m.low[1];
    c.ground[1] = (m.high[0] - m.low[0]) * 0.5f;
    c.ground[2] = (m.high[2] - m.low[2]) * 0.5f;
    c.ground[3] = middle[2];
    c.view[0] = float(w);
    c.view[1] = float(h);
    c.view[2] = float(kShadow);
    c.view[3] = 2 * reach / float(kShadow);
    return c;
}
}  // namespace

bool available() {
#ifdef EOD_HW_SELECT
    if (!gs::hw::vulkan_active()) return false;
#endif
    return plume_device::render_device() != nullptr && !(g.tried && !g.ok);
}

bool changed(uint64_t image) { return image != g.image || wanted() != g.drawn; }

bool draw(void *command_buffer, uint64_t image, uint64_t recording, uint64_t completed) {
    while (!g.old.empty() && g.old.front().serial <= completed) g.old.pop_front();
    const auto view = wanted();
    int w = 0, h = 0;
    if (!view || !size(w, h) || !start()) return false;
    auto *vk_list = static_cast<VulkanCommandList *>(g.list.get());
    RenderCommandList *list = g.list.get();
    const Mesh &mesh = *view->mesh;

    const RenderMultisampling samples(RenderSampleCount::COUNT_4);
    if (g.w != w || g.h != h || !g.frame) {
        retire(recording, g.frame);
        retire(recording, g.colour);
        retire(recording, g.depth);
        g.w = g.h = 0;
        g.colour = g.dev->createTexture(RenderTextureDesc::ColorTarget(w, h, RenderFormat::R8G8B8A8_UNORM, samples));
        g.depth = g.dev->createTexture(RenderTextureDesc::DepthTarget(w, h, RenderFormat::D32_FLOAT, samples));
        if (!g.colour || !g.depth) return false;
        const RenderTexture *colours[] = {g.colour.get()};
        g.frame = g.dev->createFramebuffer(RenderFramebufferDesc(colours, 1, g.depth.get()));
        if (!g.frame) return false;
        g.w = w;
        g.h = h;
    }
    const uint32_t count = uint32_t(mesh.vertices.size());
    if (g.mesh != view->mesh) {  // the model, then the floor's two triangles
        retire(recording, g.vertices);
        g.mesh.reset();
        g.vertices = g.dev->createBuffer(RenderBufferDesc::UploadBuffer((size_t(count) + 6) * sizeof(Vertex), RenderBufferFlag::VERTEX));
        auto *to = g.vertices ? static_cast<Vertex *>(g.vertices->map()) : nullptr;
        if (!to) return false;
        std::memcpy(to, mesh.vertices.data(), count * sizeof(Vertex));
        const float x = (mesh.high[0] - mesh.low[0]) * 0.5f + 2.5f, z0 = mesh.low[2] - 2.5f, z1 = mesh.high[2] + 2.5f, y = mesh.low[1];
        const float corners[6][2] = {{-x, z0}, {x, z0}, {x, z1}, {-x, z0}, {x, z1}, {-x, z1}};
        for (int i = 0; i < 6; ++i) to[count + i] = {{corners[i][0], y, corners[i][1]}, {0, 1, 0}, {0, 0}};
        g.vertices->unmap();
        g.mesh = view->mesh;
    }
    const Constants c = constants(*view, w, h);
    auto constant = g.dev->createBuffer(RenderBufferDesc::UploadBuffer(sizeof c, RenderBufferFlag::CONSTANT));
    auto scene = g.dev->createDescriptorSet(scene_desc());
    void *mapped = constant ? constant->map() : nullptr;
    if (!mapped || !scene) return false;
    std::memcpy(mapped, &c, sizeof c);
    constant->unmap();
    scene->setBuffer(0, constant.get(), sizeof c);
    scene->setTexture(1, g.shadow_map.get(), RenderTextureLayout::SHADER_READ);

    const VkCommandBuffer owned = vk_list->vk;
    vk_list->vk = static_cast<VkCommandBuffer>(command_buffer);
    struct Piece { const Range *range; RenderDescriptorSet *set; Material material; bool finish; };
    std::vector<Piece> pieces;
    std::vector<const Image *> used{g.white.get()};
    for (const auto &r : mesh.ranges) {
        const Coat &coat = view->coats[r.wear];
        const auto &own = r.wear != Fixed && coat.image ? coat.image : r.image;
        const bool worn = r.wear != Fixed && coat.image;
        const auto finish = worn ? coat.finish : nullptr;
        if (auto *set = picture(list, own, recording, finish)) pieces.push_back({&r, set, worn ? coat.material : r.material, finish != nullptr});
        if (own) used.push_back(own.get());
        if (finish) used.push_back(finish.get());
    }
    RenderDescriptorSet *plain = picture(list, g.white, recording);

    list->barriers(RenderBarrierStage::GRAPHICS, RenderTextureBarrier(g.shadow_map.get(), RenderTextureLayout::DEPTH_WRITE));
    const RenderInputSlot slot(0, sizeof(Vertex));
    const RenderVertexBufferView vertices(g.vertices->at(0), (count + 6) * uint32_t(sizeof(Vertex)));
    const auto begin = [&](RenderFramebuffer *frame, int fw, int fh) {
        list->setFramebuffer(frame);
        list->setViewports(RenderViewport(0, float(fh), float(fw), -float(fh)));
        list->setScissors(RenderRect(0, 0, fw, fh));
    };
    begin(g.shadow_frame.get(), kShadow, kShadow);
    list->clearDepthStencil(true, false, 1.0f);
    list->setGraphicsPipelineLayout(g.layout.get());
    list->setPipeline(g.shadow.get());
    if (plain) list->setGraphicsDescriptorSet(plain, 0);
    list->setGraphicsDescriptorSet(scene.get(), 1);
    list->setVertexBuffers(0, &vertices, 1, &slot);
    list->drawInstanced(count, 1, 0, 0);
    list->setFramebuffer(nullptr);
    const RenderTextureBarrier ready[] = {RenderTextureBarrier(g.shadow_map.get(), RenderTextureLayout::SHADER_READ),
                                          RenderTextureBarrier(g.colour.get(), RenderTextureLayout::COLOR_WRITE),
                                          RenderTextureBarrier(g.depth.get(), RenderTextureLayout::DEPTH_WRITE)};
    list->barriers(RenderBarrierStage::GRAPHICS, nullptr, 0, ready, 3);

    begin(g.frame.get(), w, h);
    list->clearDepthStencil(true, false, 1.0f);
    list->setPipeline(g.backdrop.get());
    if (plain) list->setGraphicsDescriptorSet(plain, 0);
    list->setGraphicsDescriptorSet(scene.get(), 1);
    list->drawInstanced(3, 1, 0, 0);
    list->setVertexBuffers(0, &vertices, 1, &slot);
    list->setPipeline(g.floor.get());
    list->drawInstanced(6, 1, count, 0);
    for (int pass = 0; pass < 2; ++pass) {
        list->setPipeline(pass ? g.clear.get() : g.solid.get());
        for (const auto &p : pieces) {
            const DrawConstants d{{p.material.roughness, p.material.metallic, p.material.coat, p.material.effect},
                                  {float(pass), p.range->wear != Fixed && p.range->wear < Rim0 ? 1.0f : 0.0f, p.finish ? 1.0f : 0.0f, 0}};
            list->setGraphicsDescriptorSet(p.set, 0);
            list->setGraphicsPushConstants(0, &d, 0, sizeof d);
            list->drawInstanced(p.range->count, 1, p.range->first, 0);
        }
    }
    list->setFramebuffer(nullptr);

    VulkanTexture target(g.dev, reinterpret_cast<VkImage>(image));
    target.desc = RenderTextureDesc::Texture2D(w, h, 1, RenderFormat::R8G8B8A8_UNORM, RenderTextureFlag::RENDER_TARGET);
    target.imageFormat = VK_FORMAT_R8G8B8A8_UNORM;
    target.fillSubresourceRange();
    target.textureLayout = RenderTextureLayout::GENERAL;
    target.barrierStages = RenderBarrierStage::GRAPHICS | RenderBarrierStage::COPY;
    const RenderTextureBarrier resolve[] = {RenderTextureBarrier(g.colour.get(), RenderTextureLayout::RESOLVE_SOURCE),
                                            RenderTextureBarrier(&target, RenderTextureLayout::RESOLVE_DEST)};
    list->barriers(RenderBarrierStage::COPY, nullptr, 0, resolve, 2);
    list->resolveTexture(&target, g.colour.get());
    list->barriers(RenderBarrierStage::ALL, RenderTextureBarrier(&target, RenderTextureLayout::GENERAL));
    vk_list->vk = owned;

    retire(recording, constant);
    retire(recording, scene);
    if (g.textures.size() > 96)  // every texture of the last few cars stays; the rest goes
        for (auto it = g.textures.begin(); it != g.textures.end();) {
            if (std::find(used.begin(), used.end(), it->first) != used.end()) { ++it; continue; }
            retire(recording, it->second.set);
            retire(recording, it->second.texture);
            it = g.textures.erase(it);
        }
    g.drawn = view;
    g.image = image;
    return true;
}
}  // namespace menu_model
#else
namespace menu_model {
bool available() { return false; }
bool changed(uint64_t) { return false; }
bool draw(void *, uint64_t, uint64_t, uint64_t) { return false; }
}  // namespace menu_model
#endif
