#include "paint_library.h"
#include "core/host_file.h"
#include "mods/mod_package.h"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;
namespace mods = eod::mods;
using namespace paint_library;
namespace {
int failures = 0;
#define CHECK(c) do { if (!(c)) { std::cerr << __LINE__ << ": " << #c << '\n'; ++failures; } } while (false)
struct Temp {
    fs::path path = fs::temp_directory_path() / ("eod-paint-library-" + mods::random_hex(8));
    Temp() { fs::create_directories(path); }
    ~Temp() { std::error_code ec; fs::remove_all(path, ec); }
};
// A valid one-pixel RGBA PNG fixture. No imported game assets required.
const unsigned char rgba_png[] = {
    137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82,0,0,0,1,0,0,0,1,8,6,0,0,0,31,21,196,137,
    0,0,0,13,73,68,65,84,120,156,99,248,207,192,240,31,0,5,0,1,255,137,153,61,29,0,0,0,0,73,69,78,68,174,66,96,130
};
void png(const fs::path& file) { std::ofstream f(file,std::ios::binary); f.write(reinterpret_cast<const char*>(rgba_png),sizeof(rgba_png)); }
void text(const fs::path& file, const char* value) { std::ofstream f(file); f << value; }
}
int main() {
    Temp temp;
    auto doc = temp.path / "liveries/car_one/my_design";
    fs::create_directories(doc);
    const auto root = host_path_utf8(temp.path);
    text(doc / "design.json", R"({"schema_version":1,"car_stem":"car_one","design_id":"my_design","title":"Race 42","width":1,"height":1,"layers":[{"id":1,"kind":"paint","name":"Paint"}]})");
    png(doc / "albedo.png"); png(doc / "preview.png"); png(doc / "layer_1.png"); png(doc / "material.png");
    auto local = list_local(root, "car_one");
    CHECK(local.size() == 1 && local.front().title == "Race 42");
    CHECK(list_local(root, "another_car").empty());
    const auto layout = mods::sha256_hex("vehicle layout");
    ShareMetadata meta{"Race 42", "Creator", "car_one", "my_design", layout, {}, 1, Permission::BakedOnly};
    SharedRevision baked, cached;
    std::string error;
    auto baked_file = temp.path / "baked.eodlivery";
    CHECK(export_revision(root, meta, host_path_utf8(baked_file), baked, error));
    if (!error.empty()) std::cerr << error << '\n';
    mods::Manifest manifest;
    CHECK(mods::read_manifest(baked_file, manifest, error));
    CHECK(manifest.files.size() == 2 && manifest.files.front().path == "albedo.png");
    CHECK(manifest.files.back().path == "material.png");
    CHECK(!export_revision(root, meta, host_path_utf8(baked_file), cached, error)); // no silent overwrite
    // A PNG header alone is insufficient. Invalid compressed pixels must be rejected.
    { std::ofstream f(doc / "albedo.png", std::ios::binary | std::ios::trunc);
      f.write(reinterpret_cast<const char*>(rgba_png),24); }
    CHECK(!export_revision(root, meta, host_path_utf8(temp.path / "invalid.eodlivery"), cached, error));
    png(doc / "albedo.png");
    CHECK(!cache_revision(root, host_path_utf8(baked_file), mods::sha256_hex("wrong"), cached, error));
    CHECK(cache_revision(root, host_path_utf8(baked_file), baked.revision, cached, error));
    CHECK(cache_revision(root, host_path_utf8(baked_file), baked.revision, cached, error));
    CHECK(list_cached(root, "car_one").size() == 1);
    DesignSummary imported;
    CHECK(!import_revision(root, cached, "another_car", layout, imported, error));
    CHECK(!import_revision(root, cached, "car_one", mods::sha256_hex("other layout"), imported, error));
    CHECK(import_revision(root, cached, "car_one", layout, imported, error));
    CHECK(imported.baked_only && imported.creator == "Creator" && imported.revision == baked.revision);
    CHECK(fs::exists(temp.path / "liveries/car_one" / imported.design_id / "material.png"));
    meta.design_id = imported.design_id;
    CHECK(!export_revision(root, meta, host_path_utf8(temp.path / "restricted.eodlivery"), cached, error));
    meta.design_id = "my_design"; meta.permission = Permission::EditableRemix;
    auto editable_file = temp.path / "editable.eodlivery";
    SharedRevision editable;
    CHECK(export_revision(root, meta, host_path_utf8(editable_file), editable, error));
    CHECK(editable.revision != baked.revision);
    CHECK(cache_revision(root, host_path_utf8(editable_file), editable.revision, cached, error));
    CHECK(import_revision(root, cached, "car_one", layout, imported, error));
    CHECK(!imported.baked_only && imported.revision == editable.revision);
    CHECK(fs::exists(temp.path / "liveries/car_one" / imported.design_id / "layer_1.png"));
    CHECK(list_local(root, "car_one").size() == 3);
    // Bumper and rim paint survives both kinds of share.
    const char* coats = R"({"rims":{"finish":"Solid","rgba":16711935}})";
    auto painted = temp.path / "liveries/car_one/painted";
    fs::create_directories(painted);
    text(painted / "design.json", R"({"schema_version":2,"car_stem":"car_one","title":"P","width":1,"height":1,"part_coats":{"rims":{"rgba":16711935,"finish":"Solid"}},"layers":[{"id":1,"kind":"paint","surface":"body"}]})");
    for (const char* name : {"albedo.png", "layer_1.png", "front_bumper.png"}) png(painted / name);
    meta.design_id = "painted";
    for (const auto permission : {Permission::BakedOnly, Permission::EditableRemix}) {
        meta.permission = permission;
        const auto file = temp.path / (permission == Permission::BakedOnly ? "p1.eodlivery" : "p2.eodlivery");
        CHECK(export_revision(root, meta, host_path_utf8(file), baked, error) && baked.metadata.part_coats == coats);
        CHECK(import_revision(root, baked, "car_one", layout, imported, error));
        const auto dir = temp.path / "liveries/car_one" / imported.design_id;
        std::ifstream in(dir / "design.json"); const std::string saved((std::istreambuf_iterator<char>(in)), {});
        CHECK(fs::exists(dir / "front_bumper.png") && saved.find(coats) != std::string::npos);
    }
    text(painted / "design.json", R"({"car_stem":"car_one","width":1,"height":1,"part_coats":{"tyres":{"rgba":1,"finish":"Solid"}},"layers":[{"id":1,"kind":"paint"}]})");
    CHECK(!export_revision(root, meta, host_path_utf8(temp.path / "p3.eodlivery"), baked, error));
    CHECK(!fs::exists(temp.path / "liveries/garage_bindings.json"));
    if (failures) std::cerr << failures << " failure(s)\n";
    else std::cout << "Paint library: local, baked, editable, revision verification and compatibility passed\n";
    return failures ? 1 : 0;
}
