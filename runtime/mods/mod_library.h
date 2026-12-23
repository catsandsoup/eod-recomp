// mod_library.h - Installed mods: on-disk library, load order, enable flags, local mount stack.
// Layout under root (the mods root, overlay_platform_mods_root()):
//   library/<id>/<version>/        unpacked package (mod.json, preview.png, content/), read-only
//   library/<id>/<version>.ok      written LAST, holds the package sha256: the install is complete
//   .mod_staging/<random>/         extraction area (ours alone; netplay owns .staging); wiped by open()
//   .downloads/                    reserved (.part files)
//   .legacy_backup/<name>/         old mods/<name>/ folders after conversion
//   library.json                   {"order":[ids],"enabled":{id:bool},"use_local":bool,"allow_gameplay":bool}
// Active version of an id = highest <version> with a .ok. All public methods lock one mutex; list() copies.
#pragma once

#include "mod_types.h"

#include <atomic>
#include <filesystem>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace eod::mods {

namespace fs = std::filesystem;

class Library {
  public:
    explicit Library(fs::path root);

    // Creates dirs, loads library.json, crash recovery (wipes .mod_staging/*, deletes version dirs without .ok),
    // then migrate_legacy(). Returns false only when the library itself is unusable; a legacy folder that
    // fails to convert leaves a message in err but still returns true.
    bool open(std::string &err);
    bool is_open() const;
    fs::path root() const;

    struct Installed {
        Manifest m;
        fs::path dir;  // library/<id>/<version>
        std::string package_sha256;
        bool enabled = false;
        std::vector<std::string> conflicts_with;  // enabled mods sharing a content path (case-insensitive)
    };
    std::vector<Installed> list() const;  // load order, index 0 = lowest priority

    // Idempotent: the same package already installed (.ok sha matches) -> true, no work. A newer version of an
    // installed id installs side by side and becomes active; gc() removes the old one once unlocked. An older
    // version, or the same version with different bytes, is refused. Never leaves partial state.
    bool install(const fs::path &pkg, std::string &err, std::string *out_id = nullptr);
    bool uninstall(const std::string &id, std::string &err);  // refuses while locked

    void set_enabled(const std::string &id, bool on);
    void move(const std::string &id, int new_index);
    void set_use_local(bool on);
    void set_allow_gameplay(bool on);
    bool use_local() const;
    bool allow_gameplay() const;

    void lock(const std::string &id);    // in use by a running match (counted)
    void unlock(const std::string &id);
    void gc();                           // remove superseded versions of ids that are not locked

    std::vector<fs::path> local_mount_stack() const;  // content dirs, lowest priority first
    std::vector<std::pair<std::string, fs::path>> music_packs() const;  // enabled Music mods: id, content dir

    // Changes whenever the installed set, order or an enable flag changes.
    uint64_t revision() const { return revision_.load(std::memory_order_acquire); }

    bool migrate_legacy(std::string &err);

  private:
    struct Entry {
        Manifest m;
        fs::path dir;
        std::string sha;
    };
    bool open_locked(std::string &err);
    void scan_locked();
    bool save_locked(std::string &err) const;
    void save_quiet_locked() const;
    bool install_locked(const fs::path &pkg, std::string &err, std::string *out_id);
    bool migrate_locked(std::string &err);
    void gc_locked();
    bool enabled_locked(const std::string &id) const;
    std::vector<fs::path> stack_locked() const;

    mutable std::mutex mu_;
    mutable std::atomic<uint64_t> revision_{0};
    fs::path root_;
    bool open_ = false;
    std::vector<std::string> order_;
    std::map<std::string, bool> enabled_;
    std::map<std::string, Entry> active_;  // id -> active version
    std::map<std::string, int> locks_;
    bool use_local_ = true;
    bool allow_gameplay_ = true;
};

// ActiveProfile = [profile_overlay (if non-empty, highest), then the library stack, highest first].
// Unmounts ActiveProfile when nothing is left. While an online session is active only profile_overlay mounts.
void apply_local_mounts(const Library &lib, const std::string &profile_overlay);
// Re-applies the current stack after the library changed.
void refresh_local_mounts();
// A mod whose only files are DATA/TRACKS/<STEM>.TRK with stems the disc does not have. It cannot change anything
// that exists without it, so it stays mounted online.
bool adds_only_tracks(const Manifest &m);
// The same for cars: DATA/CAR/<CHASSIS>.CAR bodies and one DATA/RES/<XX>.RES, none of them on the disc.
bool adds_only_cars(const Manifest &m);
// Online lobbies hand these two kinds of mods to players who do not have them.
fs::path session_package(const std::string &mod_id, std::string &err);  // an installed mod as its .eodmod
// Reads a file of an installed mod. `file` is where it was when its list was made; an update moves it.
std::vector<uint8_t> read_mod_file(const std::string &mod_id, const fs::path &file);
bool has_session_package(const std::string &package_sha256);            // installed (and switched on)
bool install_session_package(const fs::path &package, std::string &err);
// Online: the host decides mods. true -> drop local library mods except added tracks (keep profile_overlay); false -> re-apply.
void set_online_session_active(bool active);
bool online_session_active();

// Process-wide library. open_global_library() runs once at boot; until then global_library() is an empty,
// unopened library (list() empty, install() fails) so callers never need a null check.
bool open_global_library(const fs::path &root, std::string &err);
Library &global_library();

}  // namespace eod::mods
