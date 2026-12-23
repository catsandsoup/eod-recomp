// workshop_catalog.cpp - see workshop_catalog.h.
#include "workshop_catalog.h"

#include "mods/mod_package.h"
#include "../editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <fstream>

namespace eod::mods {
namespace fs = std::filesystem;
using Json = nlohmann::ordered_json;

bool update_workshop(const fs::path &repo, const std::vector<fs::path> &packages, const std::string &note, const std::string &date,
                     std::string &report) {
    const auto fail = [&](const std::string &why) { report = "FAIL " + why + "\n"; return false; };
    std::string err;
    Json cat;
    if (fs::exists(repo / "catalog.json")) {
        std::ifstream in(repo / "catalog.json", std::ios::binary);
        cat = Json::parse(in, nullptr, false);
        if (!cat.is_object() || cat.value("schema", 0) != 1) return fail("catalog.json is damaged");
    } else {
        cat = Json{{"schema", 1}, {"mirrors", Json::array()}, {"mods", Json::array()}, {"collections", Json::array()}, {"shelves", Json::array()}};
    }
    struct Copy { fs::path from, to; };
    std::vector<Copy> copies;
    for (const fs::path &file : packages) {
        const std::string name = file.filename().string();
        Manifest m;
        if (!read_manifest(file, m, err)) return fail(name + ": " + err);
        if (m.title.empty() || m.title == file.stem().string() + ".eodmod") return fail(name + ": it has no title");
        const std::string sha = sha256_file(file, err);
        if (sha.empty()) return fail(name + ": " + err);
        Json pictures;
        for (const char *kind : {"hero", "tile"}) {
            const std::string at = "art/" + m.id + "/" + kind + ".jpg", hash = fs::exists(repo / at) ? sha256_file(repo / at, err) : "";
            if (hash.empty()) return fail(name + ": no " + at);
            pictures[kind] = {{"file", at}, {"sha256", hash}};
        }
        Json &mods = cat["mods"];
        auto it = std::find_if(mods.begin(), mods.end(), [&](const Json &j) { return j.value("id", "") == m.id; });
        if (it == mods.end()) {
            mods.push_back({{"id", m.id}, {"kind", kind_name(m.kind)}, {"title", m.title}, {"author", m.author}, {"summary", m.description},
                            {"updated", date}, {"depends", Json::array()}, {"hero", {}}, {"tile", {}}, {"versions", Json::array()}});
            it = mods.end() - 1;
        }
        (*it)["hero"] = pictures["hero"];
        (*it)["tile"] = pictures["tile"];
        Json &versions = (*it)["versions"];
        const auto same = std::find_if(versions.begin(), versions.end(), [&](const Json &v) { return v.value("version", 0u) == m.version; });
        if (same != versions.end()) {
            if (same->value("sha256", "") != sha) return fail(name + ": version " + std::to_string(m.version) + " is already published with other contents. Raise the version.");
            report += "same " + m.title + "\n";
            continue;
        }
        if (note.empty()) return fail(name + ": a new version needs a note for players");
        if (!versions.empty() && versions[0].value("version", 0u) > m.version) return fail(name + ": a newer version is already published");
        const std::string flat = m.id + "-v" + std::to_string(m.version) + ".eodmod";
        versions.insert(versions.begin(), Json{{"version", m.version}, {"date", date}, {"note", note}, {"file", flat}, {"sha256", sha},
                                               {"size", uint64_t(fs::file_size(file))}});
        (*it)["updated"] = date;
        copies.push_back({file, repo / "files" / flat});
        report += "new  " + m.title + " version " + std::to_string(m.version) + "\n";
    }
    std::error_code ec;
    fs::create_directories(repo / "files", ec);
    for (const auto &c : copies)
        if (!fs::copy_file(c.from, c.to, fs::copy_options::overwrite_existing, ec)) return fail("cannot write " + c.to.string());
    return write_file_atomic(repo / "catalog.json", cat.dump(1) + "\n", err) || fail(err);
}
}  // namespace eod::mods
