#include "vinyl_library.h"
#include "paint_library.h"
#include "paint_png.h"
#include "core/host_file.h"
#include "mods/mod_package.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <set>
#include <tuple>

namespace paint_library {
namespace {
namespace fs = std::filesystem;
namespace mods = eod::mods;
using Json = nlohmann::json;
constexpr size_t kMetadataLimit = 32 * 1024 * 1024;  // a design carries the outlines of its vinyls
constexpr uint64_t kShareLimit = 256ull * 1024 * 1024;
constexpr size_t kMaxLayerFiles = 1024;

bool safe_component(const std::string& s) {
    return !s.empty() && s.size() <= 128 && s != "." && s != ".." &&
        std::all_of(s.begin(), s.end(), [](unsigned char ch) {
            return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                   (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' || ch == '.';
        });
}
bool is_hash(const std::string& s) {
    return s.size() == 64 && std::all_of(s.begin(), s.end(), [](char c) {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
    });
}
bool regular(const fs::path& path) {
    std::error_code ec;
    return fs::is_regular_file(fs::symlink_status(path, ec));
}
bool directory(const fs::path& path) {
    std::error_code ec;
    return fs::is_directory(fs::symlink_status(path, ec));
}
std::string string_field(const Json& j, const char* key, const std::string& fallback = {}) {
    auto v = j.find(key);
    return v != j.end() && v->is_string() ? v->get<std::string>() : fallback;
}
Json read_json(const fs::path& file) {
    std::string data, error;
    if (!regular(file) || !mods::read_small_file(file, data, kMetadataLimit, error)) return {};
    return Json::parse(data, nullptr, false);
}
std::string filename(const fs::path& p) { return host_path_utf8(p.filename()); }

struct ScratchDirectory {
    fs::path path;
    ~ScratchDirectory() { std::error_code ec; if (!path.empty()) fs::remove_all(path, ec); }
};

bool create_dirs(const fs::path& path, std::string& error) {
    std::error_code ec;
    fs::create_directories(path, ec);
    if (ec) { error = ec.message(); return false; }
    return true;
}
bool copy_regular(const fs::path& source, const fs::path& target, std::string& error) {
    std::error_code ec;
    if (!regular(source)) { error = "Missing or invalid required file: " + filename(source); return false; }
    if (!fs::copy_file(source, target, fs::copy_options::none, ec)) {
        error = ec ? ec.message() : "File already exists";
        return false;
    }
    return true;
}
bool publish_new_file(const fs::path& source, const fs::path& target, std::string& error) {
    // The link atomically claims a previously unused name. The temporary is
    // on the destination volume, so even external-drive exports are safe.
    auto staged = target;
    staged += ".stage-" + mods::random_hex(8);
    if (!copy_regular(source, staged, error)) {
        std::error_code ec;
        fs::remove(staged, ec);
        return false;
    }
    std::error_code ec;
    fs::create_hard_link(staged, target, ec);
    if (ec) error = ec.message();
    const bool created = !ec;
    fs::remove(staged, ec);
    return created;
}
bool is_layer_file(const std::string& file) {
    if (!file.starts_with("layer_") || !file.ends_with(".png") || file.size() <= 10) return false;
    return std::all_of(file.begin() + 6, file.end() - 4, [](char ch) { return ch >= '0' && ch <= '9'; });
}
// Separately painted bumpers, rims and interior. Absent parts keep their factory look.
bool part_coats_valid(const Json& coats) {
    if (!coats.is_object()) return false;
    for (const auto& [part, coat] : coats.items()) {
        if ((part != "front_bumper" && part != "rear_bumper" && part != "rims" && part != "interior") || !coat.is_object()) return false;
        const auto rgba = coat.find("rgba"), finish = coat.find("finish");
        if (rgba == coat.end() || !rgba->is_number_unsigned() || rgba->get<uint64_t>() > UINT32_MAX ||
            finish == coat.end() || !finish->is_string() || finish->get_ref<const std::string&>().size() > 32) return false;
    }
    return true;
}
constexpr const char* kBumperFiles[] = {"front_bumper.png", "rear_bumper.png"};
bool is_bumper_file(const std::string& file) { return file == kBumperFiles[0] || file == kBumperFiles[1]; }
bool layout_valid(const ShareMetadata& m) {
    return !m.title.empty() && m.title.size() <= 128 && !m.creator.empty() && m.creator.size() <= 128 &&
           safe_component(m.car_stem) && safe_component(m.design_id) && is_hash(m.vehicle_layout) &&
           (m.parent_revision.empty() || is_hash(m.parent_revision)) &&
           (m.updates_revision.empty() || is_hash(m.updates_revision)) && m.version != 0 && m.tags.size()<=8 &&
           std::all_of(m.tags.begin(),m.tags.end(),[](const std::string& tag){return !tag.empty()&&tag.size()<=32;});
}
Json revision_description(const ShareMetadata& m) {
    Json out{{"format", "eod-livery-v1"}, {"car_stem", m.car_stem}, {"design_id", m.design_id},
                {"vehicle_layout", m.vehicle_layout}, {"parent_revision", m.parent_revision},
                {"permission", m.permission == Permission::EditableRemix ? "editable_remix" : "baked_only"},
                {"pbr",m.pbr},{"roughness",m.roughness},{"metallic",m.metallic},{"clearcoat",m.clearcoat},
                {"updates_revision",m.updates_revision},{"paint_effect",m.paint_effect}};
    if (!m.part_coats.empty()) out["part_coats"] = Json::parse(m.part_coats, nullptr, false);
    return out;
}

bool read_material(const Json& info, ShareMetadata& m) {
    auto read = [&](const char* key,float& v,double min,double max) {
        auto it=info.find(key);if(it==info.end())return true;if(!it->is_number())return false;
        const double n=it->get<double>();if(!std::isfinite(n)||n<min||n>max)return false;v=static_cast<float>(n);return true;
    };
    auto pbr=info.find("pbr");if(pbr!=info.end()){if(!pbr->is_boolean())return false;m.pbr=pbr->get<bool>();}
    auto effect=info.find("paint_effect");if(effect!=info.end()){
        if(!effect->is_number_unsigned()||effect->get<uint64_t>()>3)return false;
        m.paint_effect=effect->get<uint8_t>();
    }
    m.part_coats.clear();
    if (auto coats=info.find("part_coats"); coats!=info.end()) {
        if (!part_coats_valid(*coats)) return false;
        m.part_coats=coats->dump();
    }
    return read("roughness",m.roughness,.05,1)&&read("metallic",m.metallic,0,1)&&read("clearcoat",m.clearcoat,0,1);
}

bool decode_metadata(const mods::Manifest& manifest, ShareMetadata& m, std::string& error) {
    auto info = Json::parse(manifest.description, nullptr, false);
    if (manifest.kind != mods::Kind::Skin || !info.is_object() || string_field(info, "format") != "eod-livery-v1") {
        error = "Not a supported livery package"; return false;
    }
    m.title = manifest.title; m.creator = manifest.author; m.version = manifest.version;
    m.car_stem = string_field(info, "car_stem"); m.design_id = string_field(info, "design_id");
    m.vehicle_layout = string_field(info, "vehicle_layout"); m.parent_revision = string_field(info, "parent_revision");
    m.updates_revision = string_field(info,"updates_revision");m.tags=manifest.tags;
    const auto permission = string_field(info, "permission");
    if (permission == "editable_remix") m.permission = Permission::EditableRemix;
    else if (permission == "baked_only") m.permission = Permission::BakedOnly;
    else { error = "Unknown remix permission"; return false; }
    if (!layout_valid(m) || !read_material(info,m)) { error = "Invalid livery metadata"; return false; }
    uint64_t total = 0;
    bool albedo = false, source = false;
    if (manifest.files.size() > kMaxLayerFiles + 5) { error = "Too many livery files"; return false; }
    for (const auto& entry : manifest.files) {
        const bool allowed = entry.path == "albedo.png" || entry.path == "material.png" || is_bumper_file(entry.path) || (m.permission == Permission::EditableRemix &&
                             (entry.path == "design.json" || is_layer_file(entry.path)));
        if (!allowed || entry.size > kShareLimit - total) { error = "Invalid or oversized livery content"; return false; }
        total += entry.size;
        albedo |= entry.path == "albedo.png";
        source |= entry.path == "design.json";
    }
    if (!albedo || (m.permission == Permission::EditableRemix && !source)) {
        error = "Required livery files are missing"; return false;
    }
    return true;
}
bool read_revision(const fs::path& package, const std::string& expected, SharedRevision& result, std::string& error) {
    std::error_code ec;
    if (!regular(package) || fs::file_size(package, ec) > kShareLimit || ec) {
        error = "Livery package missing or too large"; return false;
    }
    mods::Manifest manifest;
    ShareMetadata metadata;
    if (!mods::read_manifest(package, manifest, error) || !decode_metadata(manifest, metadata, error)) return false;
    auto hash = mods::sha256_file(package, error);
    if (!is_hash(hash) || (!expected.empty() && hash != expected)) {
        error = "Livery revision hash does not match"; return false;
    }
    result = {std::move(metadata), std::move(hash), host_path_utf8(package)};
    return true;
}

bool png_dimensions(const fs::path& path, uint32_t& width, uint32_t& height) {
    std::vector<uint8_t> pixels;
    return regular(path) && paint_png::read_png_rgba(host_path_utf8(path),width,height,pixels);
}

bool validate_extracted(const fs::path& dir, const ShareMetadata& m, std::string& error) {
    uint32_t width = 0, height = 0;
    if (!png_dimensions(dir / "content" / "albedo.png", width, height)) {
        error = "Invalid or unsupported livery image"; return false;
    }
    const auto material = dir / "content" / "material.png";
    if (fs::exists(material)) {
        uint32_t mw = 0, mh = 0;
        if (!png_dimensions(material, mw, mh) || mw != width || mh != height) {
            error = "Material map dimensions do not match albedo"; return false;
        }
    }
    for (const char* name : kBumperFiles) {
        const auto file = dir / "content" / name;
        if (!fs::exists(file)) continue;
        uint32_t bw = 0, bh = 0;
        if (!png_dimensions(file, bw, bh) || bw > width || bh > height) { error = "Invalid bumper image"; return false; }
    }
    if (m.permission == Permission::EditableRemix) {
        auto source = read_json(dir / "content" / "design.json");
        if (!source.is_object() || string_field(source, "car_stem") != m.car_stem ||
            !source.contains("layers") || !source["layers"].is_array()) {
            error = "Invalid editable livery document"; return false;
        }
        auto w = source.find("width"), h = source.find("height");
        if (w == source.end() || !w->is_number_unsigned() || w->get<uint64_t>() != width ||
            h == source.end() || !h->is_number_unsigned() || h->get<uint64_t>() != height ||
            source["layers"].size() > kMaxLayerFiles) { error = "Editable document dimensions or layer count are invalid"; return false; }
        if (source.contains("part_coats") && !part_coats_valid(source["part_coats"])) { error = "Invalid bumper or rim paint"; return false; }
        const size_t vinyls = source.contains("vinyls") && source["vinyls"].is_array() ? source["vinyls"].size() : 0;
        for (size_t n = 0; n < vinyls; ++n) {
            vinyl::Art art;
            const auto &text = source["vinyls"][n];
            if (!text.is_string() || !vinyl::decode(text.get_ref<const std::string &>(), art)) { error = "Invalid vinyl artwork"; return false; }
        }
        std::set<uint64_t> ids;
        auto number = [](const Json& layer, const char* name, double min, double max) {
            auto value = layer.find(name);
            if (value == layer.end()) return true;
            if (!value->is_number()) return false;
            const double n = value->get<double>();
            return std::isfinite(n) && n >= min && n <= max;
        };
        for (const auto& layer : source["layers"]) {
            if (!layer.is_object() || !layer.contains("id") || !layer["id"].is_number_unsigned() ||
                layer["id"].get<uint64_t>() == 0 || layer["id"].get<uint64_t>() >= UINT32_MAX ||
                !ids.insert(layer["id"].get<uint64_t>()).second) { error = "Invalid layer identifier"; return false; }
            if (!number(layer,"uv_x",0,1) || !number(layer,"uv_y",0,1) ||
                !number(layer,"uv_w",0.005,2) || !number(layer,"uv_h",0.005,2) ||
                !number(layer,"rot_deg",-360,360) || !number(layer,"opacity",0,1) ||
                !number(layer,"group_id",0,UINT32_MAX-1) || !number(layer,"mirror_id",0,UINT32_MAX-1) ||
                !number(layer,"skew",-1,1) || !number(layer,"projector_triangle",0,UINT32_MAX) ||
                !number(layer,"projector_depth",0.005,1) || !number(layer,"projector_angle",1,89) ||
                !number(layer,"roughness",0.05,1) || !number(layer,"metallic",0,1) || !number(layer,"clearcoat",0,1) || !number(layer,"paint_effect",0,3) ||
                !number(layer,"text_face",0,2) || !number(layer,"text_align",0,2) ||
                !number(layer,"text_tracking",0.25,3) || !number(layer,"text_width",0.25,1) || !number(layer,"text_outline",0,0.10)) {
                error = "Layer transform values exceed supported ranges"; return false;
            }
            const auto surface = string_field(layer, "surface", "body");
            if (surface != "body" && surface != "front_bumper" && surface != "rear_bumper") { error = "Unknown artwork surface"; return false; }
            const auto kind = string_field(layer, "kind");
            const auto asset = string_field(layer, "asset_key");
            const bool raster = kind == "paint" || kind == "stock" || kind == "import" ||
                                (kind == "decal" && asset == "embedded_png");
            if (kind != "fill" && kind != "decal" && kind != "text" && !raster) {
                error = "Unknown livery layer type"; return false;
            }
            if (kind == "decal" && !asset.empty() && (!safe_component(asset) || asset.ends_with(".png"))) {
                error = "Shared decals must embed their artwork"; return false;
            }
            if (asset == "vinyl" && (kind != "decal" || !layer.contains("vinyl") || !layer["vinyl"].is_number_unsigned() || layer["vinyl"].get<uint64_t>() >= vinyls)) {
                error = "A vinyl is missing its artwork"; return false;
            }
            if (raster) {
                uint32_t lw = 0, lh = 0;
                const auto raster_path = dir / "content" / ("layer_" + std::to_string(layer["id"].get<uint64_t>()) + ".png");
                if (!png_dimensions(raster_path,lw,lh)) { error = "Missing or invalid embedded artwork"; return false; }
            }
        }
    }
    return true;
}

DesignSummary summarize(const fs::path& design, const std::string& stem, const std::string& id) {
    auto j = read_json(design / "design.json");
    if (!j.is_object() || string_field(j, "car_stem") != stem || !regular(design / "albedo.png")) return {};
    DesignSummary s{stem, id, string_field(j, "title", id), "", "", "", false};
    if (regular(design / "preview.png")) s.preview_path = host_path_utf8(design / "preview.png");
    auto origin = read_json(design / "share_origin.json");
    if (origin.is_object()) {
        s.creator = string_field(origin, "creator"); s.revision = string_field(origin, "revision");
        s.baked_only = string_field(origin, "permission") == "baked_only";
    }
    return s;
}
} // namespace

std::vector<DesignSummary> list_local(const std::string& root, const std::string& compatible) {
    std::vector<DesignSummary> result;
    const fs::path liveries = host_path(root) / "liveries";
    std::error_code ec;
    if (!directory(liveries)) return result;
    for (fs::directory_iterator st(liveries, fs::directory_options::skip_permission_denied, ec), end; !ec && st != end; st.increment(ec)) {
        const auto stem = filename(st->path());
        if (!directory(st->path()) || !safe_component(stem) || (!compatible.empty() && stem != compatible)) continue;
        std::error_code inner;
        for (fs::directory_iterator d(st->path(), fs::directory_options::skip_permission_denied, inner); !inner && d != end; d.increment(inner)) {
            const auto id = filename(d->path());
            if (!directory(d->path()) || !safe_component(id) || id.starts_with("_") || id.starts_with(".")) continue;
            auto summary = summarize(d->path(), stem, id);
            if (!summary.design_id.empty()) result.push_back(std::move(summary));
        }
    }
    std::sort(result.begin(), result.end(), [](const DesignSummary& a, const DesignSummary& b) {
        return std::tie(a.title, a.car_stem, a.design_id) < std::tie(b.title, b.car_stem, b.design_id);
    });
    return result;
}

bool export_revision(const std::string& root, const ShareMetadata& m, const std::string& destination,
                     SharedRevision& result, std::string& error) {
    error.clear(); result = {};
    if (!layout_valid(m) || m.design_id.starts_with("_") || m.design_id.starts_with(".")) { error = "Invalid export metadata"; return false; }
    const fs::path base = host_path(root) / "liveries" / host_path(m.car_stem);
    const fs::path local = base / host_path(m.design_id);
    if (!directory(base) || !directory(local) || summarize(local, m.car_stem, m.design_id).design_id.empty()) {
        error = "Save the design before sharing"; return false;
    }
    const auto origin = read_json(local / "share_origin.json");
    if (origin.is_object() && string_field(origin, "permission") == "baked_only") {
        error = "This creator does not permit redistribution or editable remix"; return false;
    }
    if (origin.is_object() && string_field(origin, "revision") != m.parent_revision) {
        error = "Remix attribution must include the original revision"; return false;
    }
    auto saved = read_json(local / "design.json");
    ShareMetadata material_metadata=m;
    const auto saved_layout=string_field(saved,"layout_fingerprint");
    if ((!saved_layout.empty() && saved_layout!=m.vehicle_layout) || !read_material(saved,material_metadata)) {
        error="Saved document layout or material does not match the share request";return false;
    }
    ScratchDirectory staging{host_path(root) / "livery_share" / ("stage-" + mods::random_hex(12))};
    if (!create_dirs(staging.path, error) || !copy_regular(local / "albedo.png", staging.path / "albedo.png", error)) return false;
    if (regular(local / "material.png") && !copy_regular(local / "material.png", staging.path / "material.png", error)) return false;
    for (const char* name : kBumperFiles)
        if (regular(local / name) && !copy_regular(local / name, staging.path / name, error)) return false;
    if (regular(local / "preview.png") && !copy_regular(local / "preview.png", staging.path / "preview.png", error)) return false;
    if (m.permission == Permission::EditableRemix) {
        auto source = read_json(local / "design.json");
        if (!source.is_object() || !source.contains("layers") || !source["layers"].is_array()) {
            error = "Invalid local design document"; return false;
        }
        // Imported raster content is embedded in layer PNGs. Never disclose the
        // absolute path of the creator's Photoshop or other original file.
        for (auto& layer : source["layers"]) {
            if (!layer.is_object()) { error = "Invalid layer"; return false; }
            if (string_field(layer,"kind") == "import") layer["asset_key"] = "embedded_png";
        }
        if (!mods::write_file_atomic(staging.path / "design.json", source.dump(), error)) return false;
        std::error_code ec;
        for (fs::directory_iterator it(local, ec), end; !ec && it != end; it.increment(ec)) {
            auto name = filename(it->path());
            if (is_layer_file(name) && !copy_regular(it->path(), staging.path / host_path(name), error)) return false;
        }
        if (ec) { error = ec.message(); return false; }
    }
    // Build under an independent staging path, then verify before installing the export.
    mods::Manifest manifest;
    manifest.kind = mods::Kind::Skin; manifest.title = m.title; manifest.author = m.creator;
    manifest.version = m.version; manifest.description = revision_description(material_metadata).dump();manifest.tags=m.tags;
    manifest.id = mods::sha256_hex(m.creator + "\n" + m.car_stem + "\n" + m.design_id).substr(0, 32);
    const fs::path package = staging.path.parent_path() / ("package-" + mods::random_hex(12) + ".eodlivery");
    if (!mods::write_package(staging.path, manifest, package, error)) return false;
    SharedRevision verified;
    bool ok = read_revision(package, {}, verified, error);
    ScratchDirectory extracted{staging.path.parent_path() / ("check-" + mods::random_hex(12))};
    ok = ok && mods::extract_package(package, extracted.path, error) && validate_extracted(extracted.path, m, error);
    if (ok) ok = publish_new_file(package, host_path(destination), error);
    std::error_code ec;
    fs::remove(package, ec);
    if (!ok) return false;
    result = std::move(verified); result.package_path = destination;
    return true;
}

bool cache_revision(const std::string& root, const std::string& file, const std::string& expected,
                    SharedRevision& result, std::string& error) {
    result = {}; error.clear(); SharedRevision verified;
    if (!is_hash(expected) || !read_revision(host_path(file), expected, verified, error)) {
        if (error.empty()) error = "Missing expected revision hash"; return false;
    }
    const auto cache = host_path(root) / "livery_share" / "cache";
    if (!create_dirs(cache, error)) return false;
    const auto target = cache / (verified.revision + ".eodlivery");
    const auto thumbnail = cache / (verified.revision + ".preview.png");
    if (regular(target) && regular(thumbnail)) {
        if (!read_revision(target, expected, result, error)) return false;
        result.preview_path = host_path_utf8(thumbnail);
        return true;
    }
    ScratchDirectory staging{cache / ("stage-" + mods::random_hex(12))};
    if (!create_dirs(staging.path, error) || !copy_regular(host_path(file), staging.path / "revision.eodlivery", error) ||
        !read_revision(staging.path / "revision.eodlivery", expected, verified, error)) return false;
    ScratchDirectory extracted{staging.path / "verified"};
    if (!mods::extract_package(staging.path / "revision.eodlivery", extracted.path, error) ||
        !validate_extracted(extracted.path, verified.metadata, error)) return false;
    std::error_code ec;
    if (!regular(target)) {
        fs::rename(staging.path / "revision.eodlivery", target, ec);
        if (ec) { error = ec.message(); return false; }
    } else if (!read_revision(target, expected, verified, error)) return false;
    // The preview is optional presentation data covered by the same immutable package digest.
    // Decode it once in the verified extraction and persist only a bounded thumbnail.
    auto source_preview = extracted.path / "preview.png";
    uint32_t pw=0,ph=0;
    if (regular(source_preview) && png_dimensions(source_preview,pw,ph) && pw<=2048 && ph<=2048) {
        std::string data, preview_error;
        if (mods::read_small_file(source_preview,data,16*1024*1024,preview_error) &&
            mods::write_file_atomic(thumbnail,data,preview_error))
            verified.preview_path = host_path_utf8(thumbnail);
    }
    verified.package_path = host_path_utf8(target); result = std::move(verified); return true;
}

bool cache_local_revision(const std::string& root, const std::string& path,
                          SharedRevision& result, std::string& error) {
    SharedRevision inspected;
    if (!read_revision(host_path(path), {}, inspected, error)) return false;
    return cache_revision(root, path, inspected.revision, result, error);
}

bool inspect_revision(const std::string& package, const std::string& expected,
                      SharedRevision& result, std::string& error) {
    result={};error.clear();
    return (expected.empty() || is_hash(expected)) && read_revision(host_path(package),expected,result,error);
}

std::vector<SharedRevision> list_cached(const std::string& root, const std::string& compatible) {
    std::vector<SharedRevision> result;
    const auto cache = host_path(root) / "livery_share" / "cache";
    std::error_code ec;
    for (fs::directory_iterator it(cache, ec), end; !ec && it != end; it.increment(ec)) {
        auto path = it->path();
        if (path.extension() != ".eodlivery") continue;
        std::string error; SharedRevision r;
        auto hash = host_path_utf8(path.stem());
        if (is_hash(hash) && read_revision(path, hash, r, error) && (compatible.empty() || compatible == r.metadata.car_stem)) {
            const auto thumbnail = cache / (hash + ".preview.png");
            if (regular(thumbnail)) r.preview_path = host_path_utf8(thumbnail);
            result.push_back(std::move(r));
        }
    }
    std::sort(result.begin(), result.end(), [](const SharedRevision& a, const SharedRevision& b) { return a.revision < b.revision; });
    return result;
}

bool import_revision(const std::string& root, const SharedRevision& revision, const std::string& stem,
                     const std::string& layout, DesignSummary& result, std::string& error) {
    result = {}; error.clear(); SharedRevision verified;
    if (!is_hash(revision.revision) || !read_revision(host_path(revision.package_path), revision.revision, verified, error)) return false;
    const auto& m = verified.metadata;
    if (stem != m.car_stem || layout != m.vehicle_layout) { error = "Livery layout is incompatible with the selected vehicle"; return false; }
    const auto base = host_path(root) / "liveries" / host_path(stem);
    if (!create_dirs(base, error)) return false;
    ScratchDirectory staging{base / (".stage-" + mods::random_hex(12))};
    if (!mods::extract_package(host_path(verified.package_path), staging.path, error) || !validate_extracted(staging.path, m, error)) return false;
    const auto content = staging.path / "content";
    const std::string id = "shared-" + verified.revision.substr(0, 20) + "-" + mods::random_hex(4);
    Json source;
    if (m.permission == Permission::EditableRemix) source = read_json(content / "design.json");
    else {
        uint32_t width = 0, height = 0;
        if (!png_dimensions(content / "albedo.png", width, height)) { error = "Invalid baked livery"; return false; }
        source = Json{{"schema_version", 1}, {"width", width}, {"height", height}, {"layers", Json::array()},
                      {"pbr",m.pbr},{"roughness",m.roughness},{"metallic",m.metallic},{"clearcoat",m.clearcoat},{"paint_effect",m.paint_effect}};
        if (!m.part_coats.empty()) source["part_coats"] = Json::parse(m.part_coats, nullptr, false);
    }
    source["car_stem"] = stem; source["design_id"] = id; source["title"] = m.title;
    source["layout_fingerprint"] = m.vehicle_layout;
    if (!mods::write_file_atomic(content / "design.json", source.dump(), error)) return false;
    if (regular(staging.path / "preview.png") && !copy_regular(staging.path / "preview.png", content / "preview.png", error)) return false;
    const Json origin{{"creator",m.creator},{"revision",verified.revision},{"parent_revision",m.parent_revision},{"vehicle_layout",m.vehicle_layout},
                      {"permission",m.permission == Permission::EditableRemix ? "editable_remix" : "baked_only"}};
    if (!mods::write_file_atomic(content / "share_origin.json", origin.dump(), error)) return false;
    const auto destination = base / host_path(id);
    std::error_code ec; fs::rename(content, destination, ec);
    if (ec) { error = ec.message(); return false; }
    result = summarize(destination, stem, id); return !result.design_id.empty();
}

} // namespace paint_library
