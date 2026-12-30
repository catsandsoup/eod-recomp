// live_models.cpp - see live_models.h.
#include "live_models.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <unordered_map>

#include "core/engine.h"

namespace eod::live_edit {
namespace {

using Json = nlohmann::json;
namespace A = eod::assets;
namespace fs = std::filesystem;
constexpr std::uint32_t kNone = A::kInvalid;

std::string lower(std::string_view s) {
    std::string out(s);
    for (char &c : out) c = char(std::tolower(static_cast<unsigned char>(c)));
    return out;
}
std::string stem_of(std::string_view s) {
    const auto dot = s.find_last_of('.');
    return lower(dot == std::string_view::npos ? s : s.substr(0, dot));
}

struct ModelCache {
    std::mutex mu;
    std::unordered_map<std::string, std::shared_ptr<const Model>> models;   // by asset key
    std::unordered_map<std::string, std::unique_ptr<core::CookedFile>> files;
    std::uint64_t next_serial = 1;
} g_cache;

const core::CookedFile *open_file(const fs::path &path, A::FileKind kind) {
    const std::string key = path.string();
    auto &slot = g_cache.files[key];
    if (!slot) {
        slot = std::make_unique<core::CookedFile>();
        std::string err;
        std::error_code ec;
        if (fs::is_regular_file(path, ec)) slot->open(key.c_str(), kind, err);
    }
    return slot->is_open() ? slot.get() : nullptr;
}

// The disc paints these shadows for one spot under one sun, some as solid black. Anywhere else that
// looks like a hole in the ground, so placed objects get a soft one.
bool painted_shadow(const std::string &name, const A::TextureDesc &t) {
    const std::string s = stem_of(name);
    const bool named = s.find("shad") != std::string::npos || s.find("shd") != std::string::npos ||
                       s.find("-sh") != std::string::npos || s.find("_sh") != std::string::npos;
    return named && std::max({t.average_rgb[0], t.average_rgb[1], t.average_rgb[2]}) < 64;
}
void soften(std::byte *rgba, std::size_t bytes) {
    constexpr int kDarkest = 110;
    int most = 1;
    for (std::size_t i = 3; i < bytes; i += 4) most = std::max(most, int(rgba[i]));
    if (most <= kDarkest) return;
    for (std::size_t i = 3; i < bytes; i += 4) rgba[i] = std::byte(int(rgba[i]) * kDarkest / most);
}

// Wheels, trim and the like have only a colour per vertex. Grey 128 leaves it as it is.
std::uint32_t plain_texture(native::Interior &mesh) {
    mesh.texels.resize(A::align_up(mesh.texels.size()));
    A::TextureDesc plain{};
    plain.width = plain.height = plain.mip_levels = 1;
    plain.format = A::TexFormat::RGBA8;
    plain.alpha = A::AlphaKind::Opaque;
    plain.average_rgb[0] = plain.average_rgb[1] = plain.average_rgb[2] = 128;
    plain.texel_offset = mesh.texels.size();
    plain.texel_bytes = 4;
    for (const int c : {128, 128, 128, 255}) mesh.texels.push_back(std::byte(c));
    mesh.textures.push_back(plain);
    mesh.texture_names.emplace_back();
    return std::uint32_t(mesh.textures.size() - 1);
}

// The disc paints objects that stand in deep shade almost black. Placed anywhere else they would be
// black shapes, so they are lit up to an ordinary level, keeping their own light and dark sides.
void light_if_black(native::Interior &mesh) {
    constexpr float kDim = 56.f, kOrdinary = 96.f;
    float light = 0;
    for (const auto &v : mesh.vertices) light += float(std::max({v.c[0], v.c[1], v.c[2]}));
    light /= float(std::max<std::size_t>(mesh.vertices.size(), 1));
    if (light >= kDim) return;
    for (auto &v : mesh.vertices) {
        for (int k = 0; k < 3; ++k) {
            const float lit = light < 1.f ? 128.f : float(v.c[k]) * kOrdinary / light;
            v.c[k] = static_cast<std::uint8_t>(std::min(lit, 255.f));
        }
    }
}

std::shared_ptr<const Model> build_model(const core::CookedFile &f, const A::Model &src, bool from_scene) {
    const auto parts = f.get<A::MeshPart>(A::Section::MeshParts);
    const auto verts = f.get<A::Vertex>(A::Section::Vertices);
    const auto indices = f.get<std::uint32_t>(A::Section::Indices);
    const auto materials = f.get<A::Material>(A::Section::Materials);
    const auto textures = f.get<A::TextureDesc>(A::Section::Textures);
    const auto texels = f.raw(A::Section::TexelData);
    auto out = std::make_shared<Model>();
    auto &mesh = out->mesh;
    std::unordered_map<std::uint32_t, std::uint32_t> texture_slot;
    for (std::uint32_t i = src.first_part; i < src.first_part + src.part_count && i < parts.size(); ++i) {
        A::MeshPart p = parts[i];
        if (!p.index_count) continue;
        std::uint32_t tex = p.material < materials.size() ? materials[p.material].texture : kNone;
        if (tex >= textures.size() || textures[tex].texel_offset + textures[tex].texel_bytes > texels.size()) tex = kNone;
        const auto [it, added] = texture_slot.try_emplace(tex, std::uint32_t(mesh.textures.size()));
        if (added && tex == kNone) {
            it->second = plain_texture(mesh);
        } else if (added) {
            const auto &td = textures[tex];
            A::TextureDesc copy = td;
            copy.alpha = materials[p.material].alpha;
            // Mip levels are aligned from the start of the section, so keep this texture on the same boundary.
            mesh.texels.resize(A::align_up(mesh.texels.size()));
            copy.texel_offset = mesh.texels.size();
            mesh.texels.insert(mesh.texels.end(), texels.begin() + std::ptrdiff_t(td.texel_offset),
                               texels.begin() + std::ptrdiff_t(td.texel_offset + td.texel_bytes));
            const std::string name = lower(f.str(td.name));
            if (painted_shadow(name, td)) {
                copy.alpha = A::AlphaKind::Blend;
                soften(mesh.texels.data() + copy.texel_offset, std::size_t(td.texel_bytes));
            }
            mesh.textures.push_back(copy);
            mesh.texture_names.push_back(name);
        }
        const std::uint32_t first_vertex = std::uint32_t(mesh.vertices.size());
        const std::uint32_t first_index = std::uint32_t(mesh.indices.size());
        mesh.vertices.insert(mesh.vertices.end(), verts.begin() + p.base_vertex, verts.begin() + p.base_vertex + p.vertex_count);
        mesh.indices.insert(mesh.indices.end(), indices.begin() + p.first_index, indices.begin() + p.first_index + p.index_count);
        p.base_vertex = first_vertex;
        p.first_index = first_index;
        p.material = it->second;
        mesh.parts.push_back(p);
        out->shadow.push_back(painted_shadow(mesh.texture_names[p.material], mesh.textures[p.material]));
    }
    light_if_black(mesh);
    if (mesh.parts.empty()) return nullptr;
    out->bounds = src.local_bounds;
    if (from_scene) {
        out->base[0] = .5f * (src.local_bounds.min[0] + src.local_bounds.max[0]);
        out->base[1] = src.local_bounds.min[1];
        out->base[2] = .5f * (src.local_bounds.min[2] + src.local_bounds.max[2]);
    }
    out->serial = g_cache.next_serial++;
    return out;
}

std::shared_ptr<const Model> find_in_file(const core::CookedFile &f, std::uint32_t source_offset, const std::string &stem) {
    for (const auto &m : f.get<A::Model>(A::Section::Models)) {
        const bool match = source_offset ? m.source_offset == source_offset
                                         : !m.source_offset && stem_of(f.str(m.name)) == stem;
        // Dynos and Afton's digger are not stored standing up; the Creation Kit sends those upright.
        if (match && source_offset && (m.subtype == 3 || (m.subtype == 23 && source_offset == 0x1bceb8))) return nullptr;
        if (match)
            if (auto model = build_model(f, m, source_offset != 0)) return model;
    }
    return nullptr;
}

// Asset keys: "univ/<TRK|RES|CAR>/<ARCHIVE>/<graf_0xOFFSET | file.mod>".
}  // namespace

std::shared_ptr<const Model> model_for(const std::string &key) {
    std::lock_guard lock(g_cache.mu);
    if (const auto it = g_cache.models.find(key); it != g_cache.models.end()) return it->second;
    std::vector<std::string> part;
    for (std::size_t at = 0; at <= key.size();) {
        const auto slash = std::min(key.find('/', at), key.size());
        part.push_back(key.substr(at, slash - at));
        at = slash + 1;
    }
    const fs::path cooked = engine::cooked_dir();
    if (part.size() != 4 || part[0] != "univ" || cooked.empty()) return nullptr;
    std::uint32_t offset = 0;
    if (part[3].rfind("graf_0x", 0) == 0) offset = std::uint32_t(std::strtoul(part[3].c_str() + 7, nullptr, 16));
    const std::string stem = stem_of(part[3]);
    std::shared_ptr<const Model> found;
    if (part[1] == "CAR") {
        if (const auto *f = open_file(cooked / "cars" / (part[2] + ".eodcar"), A::FileKind::Car)) found = find_in_file(*f, 0, stem);
    } else {
        if (const auto *f = open_file(cooked / "tracks" / (part[2] + ".eodtrack"), A::FileKind::Track)) found = find_in_file(*f, offset, stem);
        // Shared props (RES archives) are cooked into the tracks that use them.
        std::error_code ec;
        if (!found && !offset)
            for (const auto &e : fs::directory_iterator(cooked / "tracks", ec)) {
                if (e.path().extension() != ".eodtrack") continue;
                if (const auto *f = open_file(e.path(), A::FileKind::Track); f && (found = find_in_file(*f, 0, stem))) break;
            }
    }
    if (found) g_cache.models.emplace(key, found);
    return found;
}

namespace {

// Files written by the Creation Kit (crates/eod-formats/src/model_file.rs), little endian:
//   "EODMODEL", u32 version, u32 textures, u32 parts
//   texture: u32 name length, name, u32 width, u32 height, u32 alpha kind, RGBA8 pixels
//   part: u32 texture or ~0, u32 vertices, u32 indices, vertices (position, normal, uv as f32), u32 indices
struct Reader {
    std::span<const char> left;
    bool ok = true;
    const char *take(std::uint64_t n) {
        if (!ok || n > left.size()) return ok = false, nullptr;
        const char *p = left.data();
        left = left.subspan(std::size_t(n));
        return p;
    }
    std::uint32_t u32() {
        std::uint32_t v = 0;
        if (const char *p = take(4)) std::memcpy(&v, p, 4);
        return v;
    }
};

void add_smaller_copies(std::vector<std::byte> &texels, A::TextureDesc &t) {
    std::uint32_t w = t.width, h = t.height;
    std::uint64_t from = t.texel_offset;
    while (w > 1 || h > 1) {
        const std::uint32_t nw = std::max(1u, w / 2), nh = std::max(1u, h / 2);
        const std::uint64_t to = A::align_up(texels.size());
        texels.resize(to + std::uint64_t(nw) * nh * 4);
        const auto at = [&](std::uint32_t x, std::uint32_t y, int c) {
            return int(texels[from + (std::uint64_t(std::min(y, h - 1)) * w + std::min(x, w - 1)) * 4 + c]);
        };
        for (std::uint32_t y = 0; y < nh; ++y)
            for (std::uint32_t x = 0; x < nw; ++x)
                for (int c = 0; c < 4; ++c)
                    texels[to + (std::uint64_t(y) * nw + x) * 4 + c] =
                        std::byte((at(2 * x, 2 * y, c) + at(2 * x + 1, 2 * y, c) + at(2 * x, 2 * y + 1, c) + at(2 * x + 1, 2 * y + 1, c) + 2) / 4);
        from = to;
        w = nw, h = nh;
        ++t.mip_levels;
    }
    t.texel_bytes = texels.size() - t.texel_offset;
}

std::shared_ptr<Model> read_model_file(const std::vector<char> &bytes) {
    Reader r{bytes};
    const char *magic = r.take(8);
    if (!magic || std::memcmp(magic, "EODMODEL", 8) || r.u32() != 1) return nullptr;
    const std::uint32_t textures = r.u32(), parts = r.u32();
    if (!r.ok || textures > 4096 || parts > 65536) return nullptr;
    auto out = std::make_shared<Model>();
    auto &mesh = out->mesh;
    for (std::uint32_t i = 0; i < textures; ++i) {
        const std::uint32_t name_len = r.u32();
        const char *name = name_len <= 256 ? r.take(name_len) : nullptr;
        A::TextureDesc t{};
        t.width = r.u32(), t.height = r.u32();
        const std::uint32_t alpha = r.u32();
        if (!name || !r.ok || !t.width || !t.height || t.width > 4096 || t.height > 4096 || alpha > 2) return nullptr;
        const std::uint64_t size = std::uint64_t(t.width) * t.height * 4;
        const char *pixels = r.take(size);
        if (!pixels) return nullptr;
        mesh.texels.resize(A::align_up(mesh.texels.size()));
        t.mip_levels = 1;
        t.format = A::TexFormat::RGBA8;
        t.alpha = A::AlphaKind(alpha);
        t.texel_offset = mesh.texels.size();
        const auto *first = reinterpret_cast<const std::byte *>(pixels);
        mesh.texels.insert(mesh.texels.end(), first, first + size);
        std::uint64_t sum[3]{};
        for (std::uint64_t p = 0; p < size; p += 4)
            for (int c = 0; c < 3; ++c) sum[c] += std::uint64_t(first[p + c]);
        for (int c = 0; c < 3; ++c) t.average_rgb[c] = std::uint8_t(sum[c] / (size / 4));
        const std::string low = lower(std::string_view(name, name_len));
        if (painted_shadow(low, t)) {
            t.alpha = A::AlphaKind::Blend;
            soften(mesh.texels.data() + t.texel_offset, std::size_t(size));
        }
        add_smaller_copies(mesh.texels, t);
        mesh.textures.push_back(t);
        mesh.texture_names.push_back(low);
    }
    bool any = false;
    for (std::uint32_t i = 0; i < parts; ++i) {
        A::MeshPart p{};
        p.material = r.u32();
        p.vertex_count = r.u32();
        p.index_count = r.u32();
        if (!r.ok || p.index_count % 3 || (p.material != kNone && p.material >= textures)) return nullptr;
        const char *verts = r.take(std::uint64_t(p.vertex_count) * 32);
        const char *tris = r.take(std::uint64_t(p.index_count) * 4);
        if (!verts || !tris) return nullptr;
        if (!p.index_count) continue;
        if (p.material == kNone) p.material = plain_texture(mesh);
        p.base_vertex = std::uint32_t(mesh.vertices.size());
        p.first_index = std::uint32_t(mesh.indices.size());
        for (std::uint32_t k = 0; k < p.vertex_count; ++k) {
            float f[8];
            std::memcpy(f, verts + std::size_t(k) * 32, 32);
            for (const float v : f)
                if (!std::isfinite(v)) return nullptr;
            A::Vertex v{};
            const float len = std::sqrt(f[3] * f[3] + f[4] * f[4] + f[5] * f[5]);
            for (int c = 0; c < 3; ++c) {
                v.p[c] = f[c];
                v.n[c] = std::int8_t(len > 1e-6f ? std::lround(f[3 + c] / len * 127.f) : c == 1 ? 127 : 0);
                v.c[c] = 128;
                out->bounds.min[c] = any ? std::min(out->bounds.min[c], f[c]) : f[c];
                out->bounds.max[c] = any ? std::max(out->bounds.max[c], f[c]) : f[c];
            }
            any = true;
            v.n[3] = 1;
            v.c[3] = 128;
            v.uv[0] = f[6], v.uv[1] = f[7];
            mesh.vertices.push_back(v);
        }
        for (std::uint32_t k = 0; k < p.index_count; ++k) {
            std::uint32_t index;
            std::memcpy(&index, tris + std::size_t(k) * 4, 4);
            if (index >= p.vertex_count) return nullptr;
            mesh.indices.push_back(index);
        }
        mesh.parts.push_back(p);
        out->shadow.push_back(painted_shadow(mesh.texture_names[p.material], mesh.textures[p.material]));
    }
    return r.left.empty() && any ? out : nullptr;
}

} // namespace

std::uint64_t next_model_serial() {
    std::lock_guard lock(g_cache.mu);
    return g_cache.next_serial++;
}

void load_model_request(const Json &req) {
    if (!req.contains("asset_key") || !req["asset_key"].is_string()) return;
    std::vector<char> bytes;
    if (req.contains("file") && req["file"].is_binary()) {      // from the host of an online match (live_share.h)
        const auto &sent = req["file"].get_binary();
        bytes.assign(sent.begin(), sent.end());
    } else {
        if (!req.contains("path") || !req["path"].is_string()) return;
        std::ifstream file(fs::path(req["path"].get<std::string>()), std::ios::binary | std::ios::ate);
        const auto size = file ? std::int64_t(file.tellg()) : 0;
        constexpr std::int64_t kLargest = std::int64_t(1) << 30;
        if (size <= 0 || size > kLargest) return;
        bytes.resize(static_cast<std::size_t>(size));
        file.seekg(0);
        if (!file.read(bytes.data(), size)) return;
    }
    auto model = read_model_file(bytes);
    if (!model) return;
    std::lock_guard lock(g_cache.mu);
    model->serial = g_cache.next_serial++;
    const auto key = req["asset_key"].get<std::string>();
    model->brief = key.starts_with("gen/");      // markings and roads, made again with every change
    g_cache.models[key] = std::move(model);
}

Json model_reply(const Json &req) {
    std::lock_guard lock(g_cache.mu);
    if (req.contains("asset_key") && req["asset_key"].is_string()) {
        if (g_cache.models.contains(req["asset_key"].get<std::string>())) return {{"ok", true}};
        return {{"ok", false}, {"error", "The model file could not be read"}};
    }
    if (!req.contains("keys") || !req["keys"].is_array()) return {{"ok", false}, {"error", "keys is missing"}};
    Json missing = Json::array();
    for (const auto &k : req["keys"])
        if (k.is_string() && !g_cache.models.contains(k.get<std::string>())) missing.push_back(k);
    return {{"ok", true}, {"missing", missing}};
}

} // namespace eod::live_edit
