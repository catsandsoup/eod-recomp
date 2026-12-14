#pragma once
// Compatibility checksum, not an authentication or trust signature. Compare the
// effective read-only DATA tree in the same overlay order as the IOP. Soundtracks
// and movies are local presentation; gameplay archives must match byte for byte.
#include "../runtime/core/host_file.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <memory>
#include <string>
#include <stdexcept>
namespace netplay {
enum class ContentSource : uint8_t { Disc = 1, Integrated, Custom };
struct ContentProfile {
    ContentSource source = ContentSource::Disc;
    std::vector<std::string> packages;
    bool more_packages = false;
};
struct ContentFingerprint { std::string value, error; ContentProfile profile; };

inline bool checksum_text(const std::string &s, size_t length) {
    return s.size() == length && s.find_first_not_of("0123456789abcdef") == s.npos;
}

inline bool package_label(const std::string &s) {
    const auto at = s.find('@');
    return at > 0 && at < 65 && ((s[0] >= 'a' && s[0] <= 'z') || (s[0] >= '0' && s[0] <= '9')) &&
           at + 1 < s.size() && s.size() <= 96 && s.find('@', at + 1) == s.npos &&
           s.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789._-") >= at &&
           s.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.+-", at + 1) == s.npos &&
           s[at + 1] >= '0' && s[at + 1] <= '9' && s.find("..") == s.npos;
}

// Only report package IDs and versions recorded by the verified local package composer.
// Project names, paths, and arbitrary manifest text never cross the wire.
inline ContentProfile describe_overlay(const std::filesystem::path &root) {
    namespace fs = std::filesystem;
    ContentProfile profile{ContentSource::Custom};
    std::error_code ec;
    const auto file = root / "PROFILE.TXT";
    const auto status = fs::symlink_status(file, ec);
    if (!fs::exists(status)) {
        if (fs::is_regular_file(fs::symlink_status(root / "INTEGRATED.MANIFEST", ec)) &&
            fs::is_regular_file(root / "DATA/CAR/PHANTOM.CAR", ec) &&
            fs::is_regular_file(root / "DATA/RES/COMMON.RES", ec)) profile.source = ContentSource::Integrated;
        return profile;
    }
    if (!fs::is_regular_file(status) || fs::file_size(file, ec) > 65536 || ec) return profile;
    std::ifstream input(file);
    std::string line;
    if (!std::getline(input, line) || line.rfind("profile ", 0) != 0 ||
        !std::getline(input, line)) return profile;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.rfind("game ", 0) != 0 || !checksum_text(line.substr(5), 64)) return profile;
    std::map<std::string, bool> seen;
    while (std::getline(input, line)) {
        if (line.rfind("package ", 0) != 0) continue;
        std::istringstream in(line.substr(8));
        std::string id, version, marker, hash, extra;
        if (!(in >> id >> version >> marker >> hash) || in >> extra || marker != "manifest" ||
            !checksum_text(hash, 64) || !package_label(id + "@" + version) || !seen.emplace(id, true).second)
            return {ContentSource::Custom};
        if (profile.packages.size() < 3) profile.packages.push_back(id + "@" + version);
        else profile.more_packages = true;
    }
    return profile;
}

inline const char *profile_name(ContentSource profile) {
    switch (profile) {
    case ContentSource::Disc: return "disc content without a gameplay pack";
    case ContentSource::Integrated: return "the integrated content pack";
    default: return "custom gameplay content";
    }
}

inline ContentFingerprint content_fingerprint(const std::string &disc, const std::string &overlay) {
    namespace fs = std::filesystem;
    try {
        std::map<std::string,fs::path> files;
        std::map<std::string,bool> types;
        auto upper = [](std::string s) { for (char &c:s) if(c>='a'&&c<='z') c-=32; return s; };
        bool gameplay_overlay = false;
        auto inventory = [&](const std::string &root, bool required, const char *tree, const std::string &prefix) {
            if(root.empty()) return;
            fs::path data;
            for(const auto &e:fs::directory_iterator(host_path(root)))
                if(upper(host_path_utf8(e.path().filename()))==upper(tree)) {
                    if(!data.empty()) throw std::runtime_error("Ambiguous DATA folders.");
                    if(e.is_symlink() || !e.is_directory()) throw std::runtime_error("DATA must be a real folder.");
                    data=e.path();
                }
            if(data.empty()) { if(required) throw std::runtime_error("Game DATA folder is missing."); return; }
            std::map<std::string,fs::path> layer;
            std::map<std::string,bool> layer_types;
            for(const auto &e:fs::recursive_directory_iterator(data)) {
                if(e.is_symlink()) throw std::runtime_error("Linked game content cannot be checked.");
                const std::string rel=prefix+upper(host_path_generic_utf8(e.path().lexically_relative(data)));
                const bool directory=e.is_directory();
                if(!directory && !e.is_regular_file()) throw std::runtime_error("Unsupported game content entry.");
                if(!layer_types.emplace(rel,directory).second) throw std::runtime_error("Ambiguous game content names.");
                auto previous=types.find(rel);
                if(previous!=types.end() && previous->second!=directory) throw std::runtime_error("Game overlay file/folder collision.");
                if(directory) continue;
                const auto ext=upper(host_path_utf8(e.path().extension()));
                if(rel.compare(0,6,"VIDEO/")==0 || ext==".BNK" || ext==".MP3" || ext==".AAC" || ext==".FLAC" || ext==".WAV") continue;
                if(!layer.emplace(rel,e.path()).second) throw std::runtime_error("Ambiguous game content filenames.");
            }
            if (!required && !layer.empty()) gameplay_overlay = true;
            for(const auto &entry:layer_types) types[entry.first]=entry.second;
            for(const auto &entry:layer) files[entry.first]=entry.second;
        };
        inventory(disc,true,"DATA",""); inventory(overlay,false,"DATA","");
        inventory(overlay,false,"battle-alternates","@BATTLE/");
        if(files.empty()) throw std::runtime_error("No game content could be checked.");
        uint64_t hash=14695981039346656037ULL;
        auto bytes=[&](const void *p,size_t n) { const auto *b=(const unsigned char*)p; for(size_t i=0;i<n;++i) { hash^=b[i]; hash*=1099511628211ULL; } };
        auto number=[&](uint64_t n) { for(int i=0;i<8;++i) { unsigned char b=(unsigned char)(n>>(8*i)); bytes(&b,1); } };
        auto buffer=std::make_unique<std::array<unsigned char,1024*1024>>();
        for(const auto &entry:files) {
            const auto size=fs::file_size(entry.second);
            const auto stamp=fs::last_write_time(entry.second);
            number(entry.first.size()); bytes(entry.first.data(),entry.first.size()); number(size);
            std::unique_ptr<FILE,decltype(&fclose)> f(host_fopen(host_path_utf8(entry.second).c_str(),"rb"),fclose);
            if(!f) throw std::runtime_error("A game content file could not be read.");
            uint64_t read=0; size_t n;
            while((n=fread(buffer->data(),1,buffer->size(),f.get()))!=0) { bytes(buffer->data(),n); read+=n; }
            if(ferror(f.get()) || read!=size || fs::file_size(entry.second)!=size || fs::last_write_time(entry.second)!=stamp)
                throw std::runtime_error("Game content changed while checking it. Try again.");
        }
        char text[17]; std::snprintf(text,sizeof text,"%016llx",(unsigned long long)hash);
        return {text,{},gameplay_overlay ? describe_overlay(host_path(overlay)) : ContentProfile{}};
    } catch(const std::exception &e) { return {{},e.what()}; }
}

// ---------------------------------------------------------------------------
// Wave 3 FR-LOB-1 / FR-LOB-2 / RT-3 / RT-21: version-based join & clash-safe
// mod library helpers (zero UI/graphics/EE dependencies).
// ---------------------------------------------------------------------------

enum class ContentKind : uint8_t {
    Map = 1,
    Car = 2,
    Gametype = 3,
    Preset = 4,
    ModPackage = 5,
};

enum class ContentOrigin : uint8_t {
    Local = 0,
    HostStreamed = 1,
    DiscordImport = 2,
};

inline const char *content_kind_name(ContentKind kind) {
    switch (kind) {
    case ContentKind::Map: return "custom map";
    case ContentKind::Car: return "custom car";
    case ContentKind::Gametype: return "custom gametype";
    case ContentKind::Preset: return "custom game preset";
    case ContentKind::ModPackage: return "mod package";
    default: return "custom mod";
    }
}

inline const char *content_kind_subdir(ContentKind kind) {
    switch (kind) {
    case ContentKind::Map: return "maps";
    case ContentKind::Car: return "cars";
    case ContentKind::Gametype:
    case ContentKind::Preset: return "gametypes";
    case ContentKind::ModPackage: return "packages";
    default: return "misc";
    }
}

inline const char *content_kind_ext(ContentKind kind) {
    switch (kind) {
    case ContentKind::Map: return ".eodmap";
    case ContentKind::Car: return ".car";
    case ContentKind::Gametype:
    case ContentKind::Preset: return ".json";
    case ContentKind::ModPackage: return ".eodmod";
    default: return ".bin";
    }
}

inline const char *content_origin_tag(ContentOrigin origin) {
    switch (origin) {
    case ContentOrigin::HostStreamed: return "host";
    case ContentOrigin::DiscordImport: return "discord";
    default: return "local";
    }
}

struct HandshakeCompat {
    bool protocol_ok = false;
    bool local_mods_differ = false;
    std::string host_hash;
    std::string guest_hash;
};

// FR-LOB-1: Matching protocol/executable versions always admit guests into the
// lobby even when their local offline mods/ differ from the host.
inline HandshakeCompat evaluate_join_compatibility(uint16_t host_proto, uint16_t guest_proto,
                                                   const std::string &host_hash,
                                                   const std::string &guest_hash) {
    HandshakeCompat out;
    out.protocol_ok = (host_proto == guest_proto);
    out.host_hash = host_hash;
    out.guest_hash = guest_hash;
    out.local_mods_differ = (!host_hash.empty() && !guest_hash.empty() && host_hash != guest_hash);
    return out;
}

inline bool safe_relative_filename(const std::string &name) {
    if (name.empty() || name.size() > 128) return false;
    if (name == "." || name == "..") return false;
    if (name.find("..") != std::string::npos) return false;
    for (unsigned char c : name) {
        if (c < 0x20 || c == 0x7F || c == '/' || c == '\\' || c == ':' ||
            c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') {
            return false;
        }
    }
    return name.front() != ' ' && name.back() != ' ' && name.back() != '.';
}

inline std::string sanitize_slug(const std::string &raw, size_t max_len = 48) {
    std::string out;
    out.reserve(std::min(raw.size(), max_len));
    bool prev_sep = false;
    for (unsigned char c : raw) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            out.push_back(static_cast<char>(c));
            prev_sep = false;
        } else if ((c == '-' || c == '_') && !out.empty() && !prev_sep) {
            out.push_back(static_cast<char>(c));
            prev_sep = true;
        } else if (!out.empty() && !prev_sep) {
            out.push_back('_');
            prev_sep = true;
        }
        if (out.size() >= max_len) break;
    }
    while (!out.empty() && (out.back() == '_' || out.back() == '-')) out.pop_back();
    if (out.empty()) return "mod";
    std::string upper = out;
    for (char &c : upper) if (c >= 'a' && c <= 'z') c -= 32;
    if (upper == "CON" || upper == "PRN" || upper == "AUX" || upper == "NUL" ||
        (upper.size() == 4 && (upper.compare(0, 3, "COM") == 0 || upper.compare(0, 3, "LPT") == 0) &&
         upper[3] >= '1' && upper[3] <= '9')) {
        out = "mod_" + out;
    }
    return out;
}

inline std::string tagged_filename(const std::string &stem, const std::string &ext,
                                   const std::string &version, const std::string &source_tag,
                                   const std::string &short_hash) {
    std::string base = sanitize_slug(stem, 48);
    std::string ver = version.empty() ? std::string() : sanitize_slug(version, 16);
    std::string src = source_tag.empty() ? std::string() : sanitize_slug(source_tag, 16);
    std::string h = sanitize_slug(short_hash, 8);
    std::string result = base + "__";
    if (!ver.empty()) result += "v" + ver + "_";
    if (!src.empty()) result += src + "_";
    result += h.empty() ? "streamed" : h;
    result += ext;
    return result;
}

struct ClashSafeTarget {
    std::filesystem::path path;
    bool already_present = false;
    bool renamed_clash = false;
    std::string stored_filename;
};

// RT-3: Never overwrite a guest's existing local mod with the same filename.
// If an existing file already matches `expected_hash`, reuse it without rewriting.
// Otherwise save the incoming mod alongside it tagged by version/source/hash.
template <typename HashFileFn>
inline bool resolve_keep_both_destination(const std::filesystem::path &library_dir,
                                          const std::string &preferred_filename,
                                          const std::string &expected_hash,
                                          const std::string &version,
                                          const std::string &source_tag,
                                          HashFileFn &&hash_file,
                                          ClashSafeTarget &out,
                                          std::string &error) {
    namespace fs = std::filesystem;
    out = {};
    if (!safe_relative_filename(preferred_filename) || !checksum_text(expected_hash, 64)) {
        error = "Invalid mod filename or integrity hash.";
        return false;
    }
    std::error_code ec;
    fs::create_directories(library_dir, ec);
    if (ec) {
        error = "Could not access local mod library folder: " + ec.message();
        return false;
    }
    const fs::path preferred_path = host_path(preferred_filename);
    const std::string ext = host_path_utf8(preferred_path.extension());
    const std::string stem = host_path_utf8(preferred_path.stem());

    // Reuse an already-cached identical file anywhere in library_dir if its SHA-256 matches.
    for (fs::directory_iterator it(library_dir, ec), end; !ec && it != end; it.increment(ec)) {
        const auto &entry = *it;
        if (!fs::is_regular_file(entry.symlink_status(ec))) continue;
        if (!ext.empty() && host_path_utf8(entry.path().extension()) != ext) continue;
        std::string hash_err;
        if (hash_file(entry.path(), hash_err) == expected_hash) {
            out.path = entry.path();
            out.already_present = true;
            out.renamed_clash = false;
            out.stored_filename = host_path_utf8(entry.path().filename());
            return true;
        }
    }

    const fs::path direct = library_dir / preferred_path;
    ec.clear();
    const auto direct_st = fs::symlink_status(direct, ec);
    if (direct_st.type() == fs::file_type::not_found) {
        out.path = direct;
        out.stored_filename = preferred_filename;
        return true;
    }

    const std::string short_hash = expected_hash.substr(0, 8);
    std::string candidate_name = tagged_filename(stem, ext, version, source_tag, short_hash);
    for (int attempt = 0; attempt < 64; ++attempt) {
        const std::string name = attempt == 0
            ? candidate_name
            : tagged_filename(stem, ext, version, source_tag, short_hash + "_" + std::to_string(attempt + 1));
        const fs::path candidate = library_dir / host_path(name);
        ec.clear();
        const auto cand_st = fs::symlink_status(candidate, ec);
        if (cand_st.type() == fs::file_type::not_found) {
            out.path = candidate;
            out.already_present = false;
            out.renamed_clash = true;
            out.stored_filename = name;
            return true;
        }
        std::string hash_err;
        if (fs::is_regular_file(cand_st) &&
            hash_file(candidate, hash_err) == expected_hash) {
            out.path = candidate;
            out.already_present = true;
            out.renamed_clash = true;
            out.stored_filename = name;
            return true;
        }
    }
    error = "Too many conflicting versions of '" + preferred_filename + "' in local mod library.";
    return false;
}
}
