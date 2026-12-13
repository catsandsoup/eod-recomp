#include "native_kit/eodcol_bvh.hpp"
#include "native_kit/otsr_index.hpp"

#include <chrono>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    using namespace eod::native_kit;
    if (argc < 3) {
        std::cerr << "Usage:\n"
                  << "  eod_native_kit index-trk <dir>\n"
                  << "  eod_native_kit verify-eodmap <file.eodmap>\n"
                  << "  eod_native_kit inspect-eodcol <file.eodcol>\n";
        return 2;
    }

    const std::string cmd = argv[1];
    const std::filesystem::path target = argv[2];

    if (cmd == "index-trk") {
        const auto t0 = std::chrono::steady_clock::now();
        std::vector<std::string> errors;
        const auto catalog = scan_trk_directory(target, &errors);
        const auto t1 = std::chrono::steady_clock::now();
        const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        std::cout << catalog_to_json(catalog, ms) << '\n';
        for (const auto& e : errors) {
            std::cerr << "WARN: " << e << '\n';
        }
        return errors.empty() ? 0 : 1;
    }

    if (cmd == "verify-eodmap") {
        EodMapPackage pkg;
        std::string err;
        if (!verify_eodmap_file(target, pkg, err)) {
            std::cerr << "FAIL: " << err << '\n';
            return 1;
        }
        std::cout << "OK title=\"" << pkg.manifest.title << "\" base_arena=\""
                  << pkg.manifest.base_arena << "\" sha256=" << pkg.manifest.sha256 << '\n';
        return 0;
    }

    if (cmd == "inspect-eodcol") {
        EodColMesh mesh;
        std::string err;
        if (!read_eodcol_file(target, mesh, err)) {
            std::cerr << "FAIL: " << err << '\n';
            return 1;
        }
        TriangleBvh bvh;
        if (!bvh.build(mesh)) {
            std::cerr << "FAIL: BVH build failed\n";
            return 1;
        }
        std::cout << "OK vertices=" << mesh.vertices.size()
                  << " triangles=" << bvh.triangle_count()
                  << " bvh_nodes=" << bvh.node_count() << '\n';
        return 0;
    }

    std::cerr << "Unknown command: " << cmd << '\n';
    return 2;
}
