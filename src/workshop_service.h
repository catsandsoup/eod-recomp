#pragma once
// The Workshop's data side: the online catalogue, downloads, installs, automatic updates and pictures.
//  - Two threads of its own (mods, pictures). Every public call is cheap: no network, hashing or disk on the caller.
//  - A download is <mods>/.downloads/<id>-v<n>.part (resumed with Range after a restart), checked against the
//    catalogue's sha256 and the package's own manifest, then given to eod::mods::Library::install.
//  - <mods>/workshop.json: mods that came from the Workshop, versions the player chose to keep, unfinished downloads.
//    <mods>/.workshop/: the last good catalogue and pictures by sha256.
//  - While a race runs (set_racing) nothing is downloaded, hashed or installed.
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "../runtime/mods/mod_types.h"

namespace workshop {

struct Picture { std::string file, sha256; };
struct Release {
    uint32_t version = 1;
    uint64_t size = 0;
    std::string date, note, file, sha256, game_min;
    bool withdrawn = false;
};
struct Item {
    std::string id, title, author, summary, updated;
    eod::mods::Kind kind = eod::mods::Kind::Track;
    std::vector<std::string> depends;
    Picture hero, tile;
    std::vector<Release> versions;  // newest first; empty = not in the catalogue
    std::string local_picture;      // the installed package's own preview.png
    uint64_t local_size = 0;
    const Release *newest() const;  // newest release that is not withdrawn
    uint64_t size() const { const Release *r = newest(); return r ? r->size : local_size; }
};
struct Shelf { std::string title, note, collection; std::vector<std::string> mods; };
struct Collection { std::string id, title, tile, summary; Picture hero; std::vector<std::string> mods; };

enum class State : uint8_t { None, Downloading, Installed, Off, Failed, NeedsGame };
struct Status {
    State state = State::None;
    float progress = 0;    // 0..1 while Downloading
    uint32_t version = 0;  // installed version
    bool kept = false;     // the player chose an older version: no updates
    std::string error;     // Failed / NeedsGame: one plain sentence
};
struct Snapshot {
    enum class Online : uint8_t { Loading, Ready, Unreachable } online = Online::Loading;
    std::vector<Item> items;  // the catalogue, then installed mods that are not in it
    std::vector<Shelf> shelves;
    std::vector<Collection> collections;
    std::map<std::string, Status> status;
    const Item *find(const std::string &id) const;
    Status of(const std::string &id) const;
};

// One package on its way from the mod host (Service::fetch_package). The owner reads it from any thread.
struct PackageFetch {
    enum State : int { Running, Done, Failed };
    std::atomic<int> state{Running};
    std::atomic<uint64_t> received{0};
    std::atomic<bool> cancel{false};  // set it when the file is no longer wanted; the thread removes it
    std::filesystem::path file;       // complete and checked against its sha256 once Done
};

class Service {
  public:
    void start(const std::string &game_version);  // once; waits by itself for the mod library to open
    void set_racing(bool on);
    uint64_t revision() const;                    // changes with every new snapshot
    std::shared_ptr<const Snapshot> snapshot() const;
    void refresh();                               // fetch the catalogue again (at most once a minute)
    void install(const std::string &id, uint32_t version = 0);  // 0 = newest; an older one is kept, without updates
    void stop(const std::string &id);
    void remove(const std::vector<std::string> &ids);
    void set_on(const std::string &id, bool on);
    // A lobby guest takes the host's exact package from the mod host, which is quicker than the host's own upload.
    // Null when the catalogue does not list this sha256: the lobby then sends it itself.
    std::shared_ptr<PackageFetch> fetch_package(const std::string &sha256, uint64_t size, const std::filesystem::path &to);
    // Local path of a catalogue picture, or "" while it is being fetched / when it cannot be.
    std::string picture(const Picture &p);
    ~Service();

  private:
    struct Impl;
    Impl *impl();
    std::shared_ptr<Impl> impl_;
};
Service &service();

}  // namespace workshop
