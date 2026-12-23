#pragma once
// Tracks added by mods: a DATA/TRACKS/<STEM>.TRK whose stem is not one of the disc's tracks and which carries a
// "mod_track.val" member (an Eve list in the shape of the disc's <track>_eves.val, plus a "track_info" section).
// They are listed, previewed, loaded and raced exactly like the disc's own tracks.
//  - sync() follows the mod library: mods dropped into the mods folder or installed while the game runs appear
//    without a restart. Any thread may read; list() is an immutable snapshot that stays valid.
//  - Only the selected track's Eve is in the guest tables (40 Eves at most natively). select() and the Eve load run
//    on the guest thread; the Eve is appended after the native ones by battle_events.cpp's 0x1244A8 hook.
#include <filesystem>
#include <string>
#include <vector>

namespace mod_tracks {
struct Track {
    std::string name;      // "Bristol (NASCAR)": what players see and what lobbies send
    std::string stem;      // archive stem, also the native track id
    std::string title;     // "Bristol Motor Speedway"
    std::string note;      // "0.55 mile asphalt oval, Bristol, TN"
    std::string mod_id, mod_title;
    std::string key;       // sha256 of the archive
    std::vector<std::string> event_types;  // "normal_race", ... in list order
    std::filesystem::path archive, picture;
};

// Installs dropped .eodmod files and rescans when the library changed. True when the list changed.
bool sync();
const std::vector<Track> &list();
const Track *find(const std::string &name_or_stem);
// Makes `name` the track whose Eve is loaded next to the disc's (none for a disc track). True when it changed, in
// which case the caller reloads the Eve tables.
bool select(const std::string &name);
const Track *selected();
// Online. The host sends the package of the track it picked; "" for a disc track (or with err set, when it cannot).
std::filesystem::path session_package(const std::string &name, std::string &err);
// A guest takes a package from the host only when it adds tracks and does nothing else.
bool has_session_package(const std::string &package_sha256);
bool install_session_package(const std::filesystem::path &package, std::string &err);
// Row in the native file table for a disc path naming an added track's archive, or -1. Guest thread.
int disc_row(const std::string &disc_path);
}  // namespace mod_tracks
