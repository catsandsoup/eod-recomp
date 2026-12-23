// mod_library.cpp - Installed mod library, legacy folder conversion and the local ActiveProfile mount stack.
#include "mod_library.h"

#include "mod_package.h"
#include "../vfs/layered_vfs.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <memory>
#include <set>
#include <string_view>

namespace eod::mods {
namespace {

using Json = nlohmann::json;

std::string u8(const fs::path &p) {
    const auto s = p.generic_u8string();
    return std::string(s.begin(), s.end());
}

std::string lower(std::string s) {
    for (char &c : s) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
    return s;
}

bool fail(std::string &err, Failure f, std::string msg) {
    note_failure(f);
    err = std::move(msg);
    return false;
}

bool fail_io(std::string &err, const std::string &what, std::error_code ec) {
    if (ec == std::errc::no_space_on_device) return fail(err, Failure::NoSpace, "Not enough disk space: " + what);
    return fail(err, Failure::Transient, what + ": " + ec.message());
}

bool parse_version_dir(const std::string &name, uint32_t &v) {
    if (name.empty() || name.size() > 10 || name[0] == '0') return false;
    auto [p, ec] = std::from_chars(name.data(), name.data() + name.size(), v);
    return ec == std::errc{} && p == name.data() + name.size() && v >= 1;
}

// Removes the .ok marker first so a crash mid-delete is cleaned up by the next open().
void remove_version(const fs::path &id_dir, uint32_t v) {
    std::error_code ec;
    fs::remove(id_dir / (std::to_string(v) + ".ok"), ec);
    fs::remove_all(id_dir / std::to_string(v), ec);
}

// Old tolerant mod.json "kind" spellings -> kinds. Unknown kinds count as gameplay (filtered by "Allow gameplay
// mods"), the safe side.
Kind legacy_kind(std::string k) {
    k = lower(std::move(k));
    if (auto exact = parse_kind(k)) return *exact;
    if (k == "map" || k == "maps" || k == "tracks" || k == "level" || k == "arena") return Kind::Track;
    if (k == "cars" || k == "vehicle" || k == "vehicles") return Kind::Car;
    if (k == "skins" || k == "livery" || k == "paint" || k == "decal") return Kind::Skin;
    if (k == "gametype" || k == "gametypes" || k == "modes") return Kind::Mode;
    if (k == "textures" || k == "graphics" || k == "visual" || k == "visuals") return Kind::Texture;
    if (k == "sound" || k == "sounds" || k == "sfx") return Kind::Audio;
    if (k == "ui" || k == "hud" || k == "menu") return Kind::Interface;
    return Kind::Gameplay;
}

std::string clip(std::string s, size_t n) {
    if (s.size() > n) s.resize(n);
    return s;
}

}  // namespace

Library::Library(fs::path root) : root_(std::move(root)) {}

bool Library::is_open() const {
    std::lock_guard lk(mu_);
    return open_;
}

fs::path Library::root() const {
    std::lock_guard lk(mu_);
    return root_;
}

bool Library::open(std::string &err) {
    std::lock_guard lk(mu_);
    return open_locked(err);
}

bool Library::open_locked(std::string &err) {
    err.clear();
    if (root_.empty()) return fail(err, Failure::Permanent, "No mods folder");
    std::error_code ec;
    for (const char *sub : {"library", ".mod_staging", ".downloads"}) {
        fs::create_directories(root_ / sub, ec);
        if (ec) return fail_io(err, "Cannot create " + u8(root_ / sub), ec);
    }
    // Crash recovery: anything in .mod_staging (ours alone; netplay owns .staging) is an interrupted extraction or download.
    for (fs::directory_iterator it(root_ / ".mod_staging", ec), end; !ec && it != end; it.increment(ec)) {
        std::error_code ignore;
        fs::remove_all(it->path(), ignore);
    }
    order_.clear();
    enabled_.clear();
    use_local_ = allow_gameplay_ = true;
    std::string text, ignore;
    if (read_small_file(root_ / "library.json", text, 4u << 20, ignore)) {
        const Json j = Json::parse(text, nullptr, false);
        if (j.is_object()) {
            if (auto o = j.find("order"); o != j.end() && o->is_array())
                for (const auto &v : *o)
                    if (v.is_string() && is_mod_id(v.get<std::string>()) &&
                        std::find(order_.begin(), order_.end(), v.get<std::string>()) == order_.end())
                        order_.push_back(v.get<std::string>());
            if (auto e = j.find("enabled"); e != j.end() && e->is_object())
                for (const auto &[k, v] : e->items())
                    if (v.is_boolean() && is_mod_id(k)) enabled_[k] = v.get<bool>();
            if (auto u = j.find("use_local"); u != j.end() && u->is_boolean()) use_local_ = u->get<bool>();
            if (auto a = j.find("allow_gameplay"); a != j.end() && a->is_boolean()) allow_gameplay_ = a->get<bool>();
        }
    }
    scan_locked();
    open_ = true;
    if (!save_locked(err)) return false;
    std::string merr;
    if (!migrate_locked(merr)) err = merr;
    return true;
}

// Rebuilds active_ from disk; deletes version dirs without .ok (interrupted installs) and stray markers.
void Library::scan_locked() {
    active_.clear();
    std::error_code ec;
    const fs::path lib = root_ / "library";
    for (fs::directory_iterator it(lib, ec), end; !ec && it != end; it.increment(ec)) {
        const std::string id = u8(it->path().filename());
        std::error_code e2;
        if (!is_mod_id(id) || !fs::is_directory(it->symlink_status(e2))) continue;
        std::vector<uint32_t> dirs, oks;
        for (fs::directory_iterator v(it->path(), e2), vend; !e2 && v != vend; v.increment(e2)) {
            std::string name = u8(v->path().filename());
            uint32_t n = 0;
            std::error_code e3;
            if (fs::is_directory(v->symlink_status(e3)) && parse_version_dir(name, n)) dirs.push_back(n);
            else if (name.size() > 3 && name.ends_with(".ok") && parse_version_dir(name.substr(0, name.size() - 3), n))
                oks.push_back(n);
            else if (name.ends_with(".tmp")) fs::remove(v->path(), e3);
        }
        std::sort(dirs.begin(), dirs.end());
        for (uint32_t n : oks)
            if (!std::binary_search(dirs.begin(), dirs.end(), n)) fs::remove(it->path() / (std::to_string(n) + ".ok"), e2);
        Entry best;
        bool have = false;
        for (uint32_t n : dirs) {
            const fs::path vdir = it->path() / std::to_string(n);
            std::string sha, mj, perr;
            Manifest m;
            if (std::find(oks.begin(), oks.end(), n) == oks.end() ||
                !read_small_file(it->path() / (std::to_string(n) + ".ok"), sha, 256, perr) ||
                !read_small_file(vdir / "mod.json", mj, 64u << 20, perr) || !parse_manifest(mj, m, perr) ||
                m.id != id || m.version != n) {
                remove_version(it->path(), n);
                continue;
            }
            std::error_code e3;
            fs::create_directories(vdir / "content", e3);
            best = Entry{std::move(m), vdir, sha.substr(0, 64)};
            have = true;
        }
        if (have) active_[id] = std::move(best);
        else fs::remove_all(it->path(), e2);
    }
    std::erase_if(order_, [&](const std::string &id) { return !active_.count(id); });
    for (const auto &[id, e] : active_)
        if (std::find(order_.begin(), order_.end(), id) == order_.end()) order_.push_back(id);
    std::erase_if(enabled_, [&](const auto &kv) { return !active_.count(kv.first); });
    for (const auto &id : order_) enabled_.try_emplace(id, true);
}

bool Library::save_locked(std::string &err) const {
    revision_.fetch_add(1, std::memory_order_acq_rel);  // every change ends in a save
    Json j;
    j["order"] = order_;
    j["enabled"] = Json::object();
    for (const auto &[id, on] : enabled_) j["enabled"][id] = on;
    j["use_local"] = use_local_;
    j["allow_gameplay"] = allow_gameplay_;
    return write_file_atomic(root_ / "library.json", j.dump(2) + "\n", err);
}

void Library::save_quiet_locked() const {
    std::string err;
    if (open_) save_locked(err);
}

std::vector<Library::Installed> Library::list() const {
    std::lock_guard lk(mu_);
    std::vector<Installed> out;
    std::map<std::string, std::vector<size_t>> owners;  // lowercase content path -> enabled mods
    for (const auto &id : order_) {
        const Entry &e = active_.at(id);
        Installed in{e.m, e.dir, e.sha, enabled_locked(id), {}};
        if (in.enabled)
            for (const auto &f : e.m.files) owners[lower(f.path)].push_back(out.size());
        out.push_back(std::move(in));
    }
    for (const auto &[path, who] : owners)
        for (size_t a : who)
            for (size_t b : who) {
                auto &list = out[a].conflicts_with;
                if (a != b && std::find(list.begin(), list.end(), out[b].m.id) == list.end())
                    list.push_back(out[b].m.id);
            }
    return out;
}

bool Library::enabled_locked(const std::string &id) const {
    auto it = enabled_.find(id);
    return it == enabled_.end() || it->second;
}

bool Library::install(const fs::path &pkg, std::string &err, std::string *out_id) {
    std::lock_guard lk(mu_);
    note_failure(Failure::None);
    return install_locked(pkg, err, out_id);
}

bool Library::install_locked(const fs::path &pkg, std::string &err, std::string *out_id) {
    if (!open_) return fail(err, Failure::Permanent, "The mod library is not available");
    const std::string sha = sha256_file(pkg, err);
    if (sha.empty()) return false;
    Manifest m;
    if (!read_manifest(pkg, m, err)) return false;
    if (out_id) *out_id = m.id;
    const fs::path id_dir = root_ / "library" / m.id;
    const fs::path vdir = id_dir / std::to_string(m.version);
    const fs::path ok = id_dir / (std::to_string(m.version) + ".ok");
    std::string have, ignore;
    std::error_code ec;
    if (fs::exists(ok, ec) && read_small_file(ok, have, 256, ignore)) {
        if (have.substr(0, 64) == sha) return true;  // already installed: no work
        return fail(err, Failure::Permanent,
                    "Version " + std::to_string(m.version) + " of \"" + m.title +
                        "\" is already installed with different contents. The mod needs a higher version number.");
    }
    if (auto cur = active_.find(m.id); cur != active_.end() && cur->second.m.version > m.version)
        return fail(err, Failure::Permanent, "A newer version of \"" + m.title + "\" is already installed");

    const fs::path staging = root_ / ".mod_staging" / random_hex(8);
    if (!extract_package(pkg, staging, err)) return false;
    fs::create_directories(id_dir, ec);
    if (!ec && fs::exists(vdir)) fs::remove_all(vdir, ec);  // leftover without .ok
    if (!ec) fs::rename(staging, vdir, ec);
    if (ec) {
        std::error_code e2;
        fs::remove_all(staging, e2);
        return fail_io(err, "Cannot install into " + u8(vdir), ec);
    }
    if (!write_file_atomic(ok, sha + "\n", err)) {
        fs::remove_all(vdir, ec);
        return false;
    }
    active_[m.id] = Entry{m, vdir, sha};
    if (std::find(order_.begin(), order_.end(), m.id) == order_.end()) order_.push_back(m.id);
    enabled_.try_emplace(m.id, true);
    gc_locked();
    return save_locked(err);
}

bool Library::uninstall(const std::string &id, std::string &err) {
    std::lock_guard lk(mu_);
    note_failure(Failure::None);
    if (!open_ || !is_mod_id(id)) return fail(err, Failure::Permanent, "Unknown mod");
    if (locks_.count(id)) return fail(err, Failure::Permanent, "This mod is in use by the current match");
    const fs::path id_dir = root_ / "library" / id;
    std::error_code ec;
    for (fs::directory_iterator it(id_dir, ec), end; !ec && it != end; it.increment(ec))
        if (it->path().extension() == ".ok") fs::remove(it->path(), ec);
    std::error_code rec;
    fs::remove_all(id_dir, rec);
    active_.erase(id);
    std::erase(order_, id);
    enabled_.erase(id);
    if (!save_locked(err)) return false;
    if (rec) return fail_io(err, "Some files could not be removed from " + u8(id_dir), rec);
    return true;
}

void Library::set_enabled(const std::string &id, bool on) {
    std::lock_guard lk(mu_);
    if (!active_.count(id)) return;
    enabled_[id] = on;
    save_quiet_locked();
}

void Library::move(const std::string &id, int new_index) {
    std::lock_guard lk(mu_);
    auto it = std::find(order_.begin(), order_.end(), id);
    if (it == order_.end()) return;
    order_.erase(it);
    const int n = static_cast<int>(order_.size());
    order_.insert(order_.begin() + std::clamp(new_index, 0, n), id);
    save_quiet_locked();
}

void Library::set_use_local(bool on) {
    std::lock_guard lk(mu_);
    use_local_ = on;
    save_quiet_locked();
}

void Library::set_allow_gameplay(bool on) {
    std::lock_guard lk(mu_);
    allow_gameplay_ = on;
    save_quiet_locked();
}

bool Library::use_local() const {
    std::lock_guard lk(mu_);
    return use_local_;
}

bool Library::allow_gameplay() const {
    std::lock_guard lk(mu_);
    return allow_gameplay_;
}

void Library::lock(const std::string &id) {
    std::lock_guard lk(mu_);
    ++locks_[id];
}

void Library::unlock(const std::string &id) {
    std::lock_guard lk(mu_);
    auto it = locks_.find(id);
    if (it != locks_.end() && --it->second <= 0) locks_.erase(it);
}

void Library::gc() {
    std::lock_guard lk(mu_);
    gc_locked();
}

void Library::gc_locked() {
    if (!open_) return;
    for (const auto &[id, e] : active_) {
        if (locks_.count(id)) continue;
        const fs::path id_dir = root_ / "library" / id;
        std::vector<uint32_t> old;
        std::error_code ec;
        for (fs::directory_iterator it(id_dir, ec), end; !ec && it != end; it.increment(ec)) {
            std::string name = u8(it->path().filename());
            if (name.ends_with(".ok")) name.resize(name.size() - 3);
            uint32_t v = 0;
            if (parse_version_dir(name, v) && v != e.m.version) old.push_back(v);
        }
        for (uint32_t v : old) remove_version(id_dir, v);
    }
}

std::vector<fs::path> Library::stack_locked() const {
    std::vector<fs::path> out;
    if (!open_ || !use_local_) return out;
    for (const auto &id : order_) {
        if (!enabled_locked(id)) continue;
        const Entry &e = active_.at(id);
        if (!allow_gameplay_ && !is_cosmetic(e.m.kind)) continue;
        out.push_back(e.dir / "content");
    }
    return out;
}

std::vector<fs::path> Library::local_mount_stack() const {
    std::lock_guard lk(mu_);
    return stack_locked();
}

std::vector<std::pair<std::string, fs::path>> Library::music_packs() const {
    std::lock_guard lk(mu_);
    std::vector<std::pair<std::string, fs::path>> out;
    if (!open_ || !use_local_) return out;
    for (const auto &id : order_)
        if (enabled_locked(id) && active_.at(id).m.kind == Kind::Music) out.push_back({id, active_.at(id).dir / "content"});
    return out;
}

bool Library::migrate_legacy(std::string &err) {
    std::lock_guard lk(mu_);
    return migrate_locked(err);
}

// mods/<name>/mod.json (old tolerant format) -> .eodmod -> install -> move to .legacy_backup/<name>.
// write_package is deterministic, so a rerun after a crash before the move is an idempotent no-op install.
bool Library::migrate_locked(std::string &err) {
    err.clear();
    if (!open_) return fail(err, Failure::Permanent, "The mod library is not available");
    static const char *kSkip[] = {"music", "maps", "cars", "gametypes", "integrated", "library", "packages"};
    std::vector<fs::path> folders;
    std::error_code ec;
    for (fs::directory_iterator it(root_, ec), end; !ec && it != end; it.increment(ec)) {
        const std::string name = u8(it->path().filename());
        std::error_code e2;
        if (name.empty() || name[0] == '.' || !fs::is_directory(it->symlink_status(e2))) continue;
        if (std::any_of(std::begin(kSkip), std::end(kSkip), [&](const char *s) { return lower(name) == s; })) continue;
        if (fs::is_regular_file(fs::symlink_status(it->path() / "mod.json", e2))) folders.push_back(it->path());
    }
    std::sort(folders.begin(), folders.end());
    bool all_ok = true;
    for (const fs::path &dir : folders) {
        const std::string name = u8(dir.filename());
        std::string text, why;
        Manifest m;
        if (!read_small_file(dir / "mod.json", text, 1u << 20, why)) {
            err += name + ": " + why + "\n";
            all_ok = false;
            continue;
        }
        if (!parse_manifest(text, m, why)) {  // old format: name/version/author/description/kind
            m = Manifest{};
            m.id = sha256_hex("legacy:" + name).substr(0, 32);
            m.title = clip(name, 128);
            const Json j = Json::parse(text, nullptr, false);
            auto field = [&](const char *k) {
                auto it = j.is_object() ? j.find(k) : j.end();
                return j.is_object() && it != j.end() && it->is_string() ? it->get<std::string>() : std::string{};
            };
            if (const auto t = field("name"); !t.empty()) m.title = clip(t, 128);
            m.author = clip(field("author"), 128);
            m.description = clip(field("description"), 8192);
            m.kind = legacy_kind(field("kind"));
        }
        const fs::path pkg = root_ / ".mod_staging" / (random_hex(8) + ".eodmod");
        std::string ierr;
        const bool ok = write_package(dir, m, pkg, ierr) && install_locked(pkg, ierr, nullptr);
        std::error_code e2;
        fs::remove(pkg, e2);
        if (!ok) {
            err += name + ": " + ierr + "\n";
            all_ok = false;
            continue;
        }
        fs::create_directories(root_ / ".legacy_backup", e2);
        fs::path backup = root_ / ".legacy_backup" / dir.filename();
        for (int n = 2; fs::exists(backup, e2); ++n) backup = root_ / ".legacy_backup" / (name + "-" + std::to_string(n));
        fs::rename(dir, backup, e2);
        if (e2) {
            err += name + ": converted, but the old folder could not be moved: " + e2.message() + "\n";
            all_ok = false;
        }
    }
    return all_ok;
}

// ---------------------------------------------------------------- mounting
namespace {
std::mutex g_mount_mu;
const Library *g_mount_lib = nullptr;
std::string g_overlay;
bool g_online = false;

void remount_locked() {
    std::vector<std::string> roots;
    std::error_code ec;
    if (!g_overlay.empty() && fs::is_directory(g_overlay, ec)) roots.push_back(g_overlay);
    if (g_mount_lib) {
        std::vector<fs::path> stack;
        if (!g_online) stack = g_mount_lib->local_mount_stack();
        else
            for (const auto &m : g_mount_lib->list())
                if (m.enabled && (adds_only_tracks(m.m) || adds_only_cars(m.m))) stack.push_back(m.dir / "content");
        for (auto it = stack.rbegin(); it != stack.rend(); ++it) {
            std::error_code e2;
            if (!fs::is_directory(*it, e2)) continue;
            try {
                roots.push_back(it->string());
            } catch (const std::exception &) {  // path not representable in the narrow encoding
            }
        }
    }
    auto &vfs = eod::vfs::global_vfs();
    if (roots.empty() || !vfs.mount_stack(eod::vfs::Layer::ActiveProfile, roots, "local-mods"))
        vfs.unmount(eod::vfs::Layer::ActiveProfile);
}
}  // namespace

void apply_local_mounts(const Library &lib, const std::string &profile_overlay) {
    std::lock_guard lk(g_mount_mu);
    g_mount_lib = &lib;
    g_overlay = profile_overlay;
    remount_locked();
}

void refresh_local_mounts() {
    std::lock_guard lk(g_mount_mu);
    if (g_mount_lib) remount_locked();
}

bool adds_only_tracks(const Manifest &m) {
    static const std::set<std::string> kDisc = {"afton",    "anoka",    "baxter", "bemidji",  "dennison", "dundas",  "eagan",    "emptyt_1",
                                                "gilroy",   "hastings", "homebase", "kenyon", "mankato",  "spring_1", "welch"};
    static constexpr std::string_view kDir = "data/tracks/", kExt = ".trk";
    for (const auto &f : m.files) {
        const std::string p = lower(f.path);
        if (!p.starts_with(kDir) || !p.ends_with(kExt) || p.size() <= kDir.size() + kExt.size()) return false;
        const std::string stem = p.substr(kDir.size(), p.size() - kDir.size() - kExt.size());
        if (stem.find('/') != std::string::npos || kDisc.count(stem)) return false;
    }
    return !m.files.empty();
}

bool adds_only_cars(const Manifest &m) {
    static const std::set<std::string> kDiscCars = {"algar",  "ambula_1", "arrow",  "blitz",    "bulldog", "bus",      "cannon",  "copcar", "coyote", "desio",  "digit",    "durand",   "empire",
                                                    "fillmore", "gladia_1", "guerilla", "hearse", "hunter", "hurric_1", "limo",  "mongoose", "moth", "ocelot", "orbital", "outlaw",   "palo",
                                                    "postal", "prince",   "rocket", "taxi",     "top",     "trailer",  "trailer2", "trailer3", "trailer4", "trailer5", "venom"};
    size_t bodies = 0, shared = 0;
    for (const auto &f : m.files) {
        const std::string p = lower(f.path);
        const auto stem = [&](std::string_view dir, std::string_view ext) {
            return p.starts_with(dir) && p.ends_with(ext) && p.size() > dir.size() + ext.size() ? p.substr(dir.size(), p.size() - dir.size() - ext.size()) : std::string();
        };
        if (const auto s = stem("data/car/", ".car"); !s.empty() && s.find('/') == s.npos && s.size() <= 10 && !kDiscCars.count(s)) ++bodies;
        else if (const auto r = stem("data/res/", ".res"); r.size() == 2) ++shared;  // every archive of the disc has a longer name, but CT
        else return false;
        if (p == "data/res/ct.res") return false;
    }
    return bodies && shared == 1;
}

fs::path session_package(const std::string &mod_id, std::string &err) {
    err.clear();
    Library &lib = global_library();
    for (const auto &m : lib.list()) {
        if (m.m.id != mod_id) continue;
        // Packing is byte-for-byte repeatable, so this is the package the mod was installed from.
        const fs::path dir = lib.root() / ".cache" / "session", file = dir / (m.m.id + "-" + m.package_sha256.substr(0, 16) + ".eodmod");
        std::error_code ec;
        if (fs::is_regular_file(file, ec)) return file;
        fs::create_directories(dir, ec);
        return write_package(m.dir / "content", m.m, file, err, m.dir / "preview.png") ? file : fs::path();
    }
    err = "it is no longer installed";
    return {};
}

std::vector<uint8_t> read_mod_file(const std::string &mod_id, const fs::path &file) {
    const auto read = [](const fs::path &p) {
        std::ifstream in(p, std::ios::binary);
        return std::vector<uint8_t>((std::istreambuf_iterator<char>(in)), {});
    };
    auto bytes = read(file);
    if (bytes.empty())
        for (const auto &m : global_library().list())
            if (m.m.id == mod_id)
                for (const auto &f : m.m.files)
                    if (lower(fs::path(f.path).filename().string()) == lower(file.filename().string())) bytes = read(m.dir / "content" / f.path);
    return bytes;
}

bool has_session_package(const std::string &sha) {
    Library &lib = global_library();
    for (const auto &m : lib.list()) {
        if (m.package_sha256 != sha) continue;
        if (!m.enabled) lib.set_enabled(m.m.id, true);
        return true;
    }
    return false;
}

bool install_session_package(const fs::path &package, std::string &err) {
    Manifest m;
    if (!read_manifest(package, m, err)) return false;
    if (!(m.kind == Kind::Track && adds_only_tracks(m)) && !(m.kind == Kind::Car && adds_only_cars(m))) { err = "it changes more than adding a track or cars"; return false; }
    Library &lib = global_library();
    auto files = [](const Manifest &x) { std::vector<std::string> v; for (const auto &f : x.files) v.push_back(f.path + "|" + f.sha256); std::sort(v.begin(), v.end()); return v; };
    for (const auto &have : lib.list()) {
        // The same content packed with another picture or description is the same mod.
        if (have.m.id != m.id || files(have.m) != files(m)) continue;
        if (!have.enabled) lib.set_enabled(m.id, true);
        return true;
    }
    if (!lib.install(package, err)) return false;
    lib.set_enabled(m.id, true);
    return true;
}

void set_online_session_active(bool active) {
    std::lock_guard lk(g_mount_mu);
    if (g_online == active) return;
    g_online = active;
    remount_locked();
}

bool online_session_active() {
    std::lock_guard lk(g_mount_mu);
    return g_online;
}

// ---------------------------------------------------------------- global
namespace {
std::mutex g_lib_mu;
std::unique_ptr<Library> g_lib;
}  // namespace

bool open_global_library(const fs::path &root, std::string &err) {
    std::lock_guard lk(g_lib_mu);
    if (g_lib) return fail(err, Failure::Permanent, "The mod library is already open");
    auto lib = std::make_unique<Library>(root);
    const bool ok = lib->open(err);
    if (ok) g_lib = std::move(lib);
    return ok;
}

Library &global_library() {
    static Library empty{fs::path{}};
    std::lock_guard lk(g_lib_mu);
    return g_lib ? *g_lib : empty;
}

}  // namespace eod::mods
