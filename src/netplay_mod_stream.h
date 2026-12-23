#pragma once
// Wave 3 FR-LOB-2 / RT-3 / RT-19 / RT-21:
// Multi-kind lobby mod & custom game preset streaming (custom maps, custom cars,
// custom gametypes, Halo-style presets), Download & Keep clash-safe library
// persistence, host skip/kick progress telemetry, single-file Discord export/import,
// and crash-proof plain-English fallback on corrupt/missing mod data.
//
// Pure C++17 with zero graphics, audio, UI, or EE memory dependencies (NFR-5).
#include "mutator_schema.h"
#include "netplay_content.h"
#include "netplay_map_transfer.h"
#include "netplay_wire.h"
#include "workshop_service.h"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace netplay::mod_stream {

namespace fs = std::filesystem;

// Non-overlapping 0x40+ wire message IDs (aligned with netplay_protocol_v3.h).
namespace wire {
constexpr uint8_t K_MOD_MANIFEST     = 0x40; // Host -> Guest: active session manifest (maps, cars, presets)
constexpr uint8_t K_MOD_OFFER        = 0x41; // Host -> Guest: single-item mod offer
constexpr uint8_t K_MOD_REQUEST      = 0x42; // Guest -> Host: selective-retransmit window for a mod asset hash
constexpr uint8_t K_MOD_CHUNK        = 0x43; // Host -> Guest: chunk payload for a mod asset hash
constexpr uint8_t K_MOD_STATUS       = 0x44; // Guest -> Host: verified manifest hash, progress %, error/stall state
constexpr uint8_t K_PRESET_SYNC      = 0x45; // Host -> Guest: synced preset config
constexpr uint8_t K_PRESET_ACK       = 0x46; // Guest -> Host: preset ack
constexpr uint8_t K_CONTENT_FALLBACK = 0x47; // Host -> Guest: skip/fallback notice (RT-3 / RT-21)
constexpr uint8_t K_MOD_SKIP         = K_CONTENT_FALLBACK;
} // namespace wire

constexpr size_t kMaxSessionAssets = 16;
constexpr uint64_t kDefaultStallTimeoutUs = 15000000ull; // 15s without chunk progress -> stalled
constexpr uint64_t kFetchPatienceUs = 6000000ull;        // no data from the mod host for 6 s -> ask the lobby host
constexpr uint64_t kDefaultRequestPeriodUs = 150000ull;

using MapValidatorFn = std::function<bool(const fs::path &archive, std::string &error)>;
// The guest's mod library, for ModPackage assets: they live there, not in a folder of their own.
struct PackageStore {
    std::function<bool(const std::string &package_sha256)> has;                       // installed (and switched on)
    std::function<bool(const fs::path &package, std::string &error)> install;         // refuses what a host may not send
    explicit operator bool() const { return has && install; }
};

// Portable SHA-256 hex digest (zero external crypto library dependencies).
std::string sha256_bytes(const void *data, size_t size);
std::string sha256_bytes(const std::vector<uint8_t> &bytes);
std::string sha256_string(const std::string &text);
std::string sha256_file(const fs::path &path, std::string &error);

// Validates raw payload bytes for a given asset kind (never throws; plain-English error).
bool validate_asset_bytes(maps::TransferKind kind,
                          const std::vector<uint8_t> &bytes,
                          std::string &error,
                          const MapValidatorFn &map_validator = nullptr,
                          const fs::path &staged_file = {});

struct SessionManifest {
    std::string source_name; // Host display name for source tagging (RT-3)
    std::vector<maps::ContentOffer> items;
    std::string manifest_hash; // Empty when session uses stock retail content only

    bool empty() const { return items.empty() && manifest_hash.empty(); }
    void recompute_hash();
    bool valid() const;
};

struct PeerStreamState {
    uint8_t peer_id = 0;
    std::string peer_name;
    std::string verified_manifest_hash;
    std::string active_asset_hash;
    uint8_t progress_pct = 0;
    uint32_t bytes_received = 0;
    uint32_t bytes_total = 0;
    uint64_t last_progress_us = 0;
    uint64_t next_send_us = 0;
    bool stalled = false;
    bool skipped = false;
    bool failed = false;
    std::string error;
};

struct PersistedAsset {
    maps::TransferKind kind = maps::TransferKind::Map;
    std::string id;
    std::string title;
    std::string version;
    std::string source;
    std::string hash;
    fs::path library_path;
    fs::path session_overlay_path;
    bool already_present = false;
    bool renamed_clash = false;
};

// Host-side session asset builder, chunk server, and per-peer transfer tracker.
class HostModStreamer {
public:
    void clear();

    void set_source_name(std::string name) { source_name_ = std::move(name); }
    bool set_mods_root(const fs::path &mods_root, std::string &error);

    // Build active manifest from optional custom map, active custom car files,
    // and optional Halo-style custom game preset / gametype.
    bool set_active_session(const fs::path &mods_root,
                            const std::optional<fs::path> &custom_map_file,
                            const std::vector<fs::path> &custom_car_files,
                            const std::optional<mutator::GametypeConfig> &active_preset,
                            const std::string &version_tag,
                            std::string &error);

    // Mod packages the session needs; takes effect with the next set_active_session().
    struct Package { fs::path file; std::string title; };
    void set_packages(std::vector<Package> packages) { packages_ = std::move(packages); }

    const SessionManifest &manifest() const { return manifest_; }

    bool read_chunk(const std::string &hash, uint32_t index, std::vector<uint8_t> &out) const;

    // Peer lifecycle & telemetry
    void ensure_peer(uint8_t peer_id, const std::string &peer_name, uint64_t now_us);
    void remove_peer(uint8_t peer_id);
    void on_peer_status(uint8_t peer_id,
                        const std::string &verified_manifest_hash,
                        const std::string &active_asset_hash,
                        uint8_t progress_pct,
                        uint32_t bytes_received,
                        uint32_t bytes_total,
                        bool failed,
                        const std::string &error,
                        uint64_t now_us);
    void on_peer_chunk_served(uint8_t peer_id, uint64_t now_us);
    bool set_peer_skipped(uint8_t peer_id, bool skip);
    void poll_stalls(uint64_t now_us, uint64_t stall_timeout_us = kDefaultStallTimeoutUs);

    bool peer_ready_for_start(uint8_t peer_id) const;
    bool all_peers_ready_for_start() const;
    std::optional<uint8_t> first_stalled_peer() const;
    const PeerStreamState *peer_state(uint8_t peer_id) const;
    std::vector<PeerStreamState> peer_states() const;
    std::string lobby_progress_summary() const;

private:
    struct HostedPayload {
        maps::ContentOffer offer;
        fs::path file_path;          // Used for file-backed assets (maps, cars)
        std::vector<uint8_t> memory; // Used for canonical preset JSON
    };

    std::string source_name_ = "Host";
    fs::path mods_root_;
    std::vector<Package> packages_;
    SessionManifest manifest_;
    std::map<std::string, HostedPayload> payloads_;
    std::map<uint8_t, PeerStreamState> peers_;
};

// Guest-side session manifest receiver, sliding-window downloader, Download & Keep
// clash-safe persistence, isolated session overlay staging, and clean fallback.
class GuestModStreamer {
public:
    using SendRequestFn = std::function<void(const std::string &hash, uint32_t first, uint32_t missing)>;
    using SendStatusFn = std::function<void(const std::string &verified_manifest_hash,
                                            const std::string &active_hash,
                                            uint8_t progress_pct,
                                            uint32_t bytes_rx,
                                            uint32_t bytes_total,
                                            bool failed,
                                            const std::string &error)>;

    void set_map_validator(MapValidatorFn fn) { map_validator_ = std::move(fn); }
    void set_package_store(PackageStore store) { package_store_ = std::move(store); }
    // Where to get a package before asking the host for it; null for one it does not have.
    using PackageSource = std::function<std::shared_ptr<workshop::PackageFetch>(const std::string &sha256, uint64_t size, const fs::path &to)>;
    void set_package_source(PackageSource source) { package_source_ = std::move(source); }
    ~GuestModStreamer() { stop_fetch(); }

    bool apply_manifest(const fs::path &mods_root,
                        const SessionManifest &remote_manifest,
                        uint64_t now_us,
                        std::string &out_error);

    void poll(uint64_t now_us,
              const SendRequestFn &send_request,
              const SendStatusFn &send_status = nullptr,
              uint64_t stall_timeout_us = kDefaultStallTimeoutUs);

    bool accept_chunk(const std::string &hash,
                      uint32_t index,
                      const uint8_t *data,
                      size_t length,
                      uint64_t now_us,
                      const SendStatusFn &send_status = nullptr);

    // Cleans up ephemeral session overlay only; persisted Download & Keep files stay in library.
    void deactivate_session();

    // Resets all state (e.g. on disconnect); keeps persisted Download & Keep library files intact.
    void reset();

    const SessionManifest &manifest() const { return manifest_; }
    const std::string &verified_manifest_hash() const { return verified_manifest_hash_; }
    bool ready() const {
        return !failed_ && verified_manifest_hash_ == manifest_.manifest_hash;
    }
    bool failed() const { return failed_; }
    const std::string &last_error() const { return last_error_; }
    bool skipped_by_host() const { return skipped_by_host_; }
    void set_skipped_by_host(bool skipped) { skipped_by_host_ = skipped; }

    maps::TransferProgress progress() const;
    std::string active_download_hash() const { return download_.active() ? download_.offer().hash : std::string(); }
    const std::vector<PersistedAsset> &persisted_assets() const { return persisted_; }
    const std::optional<mutator::GametypeConfig> &active_preset() const { return active_preset_; }
    const fs::path &session_overlay_dir() const { return session_overlay_dir_; }
    std::optional<fs::path> active_map_path() const;

private:
    bool try_satisfy_from_library(const maps::ContentOffer &offer, PersistedAsset &out);
    bool start_next_download(uint64_t now_us, bool from_host_only = false);
    bool finish_item(const std::vector<uint8_t> &payload, const fs::path &file, uint64_t now_us, const SendStatusFn &send_status);
    bool poll_fetch(uint64_t now_us, const SendStatusFn &send_status);  // false = ask the host
    void stop_fetch();
    bool persist_and_stage(const maps::ContentOffer &offer,
                           const std::vector<uint8_t> &bytes,
                           const fs::path *staged_file,
                           PersistedAsset &out,
                           std::string &error);
    void fail_to_lobby(const std::string &reason, const SendStatusFn &send_status);

    fs::path mods_root_;
    fs::path session_overlay_dir_;
    SessionManifest manifest_;
    std::string verified_manifest_hash_;
    std::vector<maps::ContentOffer> queue_;
    size_t completed_items_ = 0;
    uint64_t bytes_completed_ = 0;
    uint64_t total_download_bytes_ = 0;
    maps::ContentDownload download_;
    uint64_t next_request_us_ = 0;
    uint32_t last_window_ = 0;
    bool stalled_ = false;
    bool failed_ = false;
    bool skipped_by_host_ = false;
    std::string last_error_;
    std::vector<PersistedAsset> persisted_;
    std::optional<mutator::GametypeConfig> active_preset_;
    MapValidatorFn map_validator_;
    PackageStore package_store_;
    PackageSource package_source_;
    std::shared_ptr<workshop::PackageFetch> fetch_;  // set while the current item comes from the mod host
    uint64_t fetch_seen_ = 0, fetch_progress_us_ = 0, fetch_status_us_ = 0;
};

// ---------------------------------------------------------------------------
// RT-19: Single-file Discord Share Bundle (.eodshare) export & import helpers.
// ---------------------------------------------------------------------------
struct ShareAsset {
    maps::TransferKind kind = maps::TransferKind::Map;
    std::string filename;
    std::string title;
    std::string version;
    std::vector<uint8_t> bytes;
};

struct ShareBundle {
    std::string title;
    std::string author;
    std::string version = "1.0.0";
    std::string notes;
    std::optional<ShareAsset> map;
    std::vector<ShareAsset> cars;
    std::optional<mutator::GametypeConfig> preset;
};

struct ImportResult {
    std::string title;
    std::string author;
    std::string version;
    std::vector<PersistedAsset> saved_items;
    std::optional<mutator::GametypeConfig> imported_preset;
};

bool export_share_bundle(const ShareBundle &bundle,
                         const fs::path &out_file,
                         std::string &error,
                         const MapValidatorFn &map_validator = nullptr);

bool export_session_for_discord(const std::string &title,
                                const std::string &author,
                                const std::string &version,
                                const std::optional<fs::path> &custom_map_file,
                                const std::vector<fs::path> &custom_car_files,
                                const std::optional<mutator::GametypeConfig> &active_preset,
                                const fs::path &out_file,
                                std::string &error,
                                const MapValidatorFn &map_validator = nullptr);

bool import_share_bundle(const fs::path &in_file,
                         const fs::path &mods_root,
                         const std::string &source_tag,
                         ImportResult &out,
                         std::string &error,
                         const MapValidatorFn &map_validator = nullptr);

// ---------------------------------------------------------------------------
// EoD File Share / Mod Library management APIs (INV-FILE-SHARE-UX, Q3=A).
// ---------------------------------------------------------------------------
struct LibraryModEntry {
    maps::TransferKind kind = maps::TransferKind::Map;
    std::string filename;
    std::string display_name;
    std::string source_tag;   // "Local" or "From <Host>"
    bool is_streamed = false;
    bool enabled = true;
    uint64_t size_bytes = 0;
    fs::path path;
};

std::vector<LibraryModEntry> list_library_mods(const fs::path &mods_root);
bool delete_library_mod(const fs::path &mods_root, const fs::path &mod_path, std::string &error);
size_t clear_streamed_mods(const fs::path &mods_root, std::string &error);
uint64_t manifest_total_bytes(const SessionManifest &m);

// ---------------------------------------------------------------------------
// Wire codecs (Reader / Writer) with strict validation (RT-21).
// ---------------------------------------------------------------------------
void put_manifest(Writer &w, const SessionManifest &m);
bool get_manifest(Reader &r, SessionManifest &out);

void put_mod_request(Writer &w, const std::string &hash, uint32_t first, uint32_t missing);
bool get_mod_request(Reader &r, std::string &hash, uint32_t &first, uint32_t &missing);

void put_mod_chunk(Writer &w, const std::string &hash, uint32_t index, const std::vector<uint8_t> &bytes);
bool get_mod_chunk(Reader &r, std::string &hash, uint32_t &index, const uint8_t *&data, size_t &length);

void put_mod_status(Writer &w,
                    const std::string &verified_manifest_hash,
                    const std::string &active_hash,
                    uint8_t progress_pct,
                    uint32_t bytes_rx,
                    uint32_t bytes_total,
                    bool failed,
                    const std::string &error);
bool get_mod_status(Reader &r,
                    std::string &verified_manifest_hash,
                    std::string &active_hash,
                    uint8_t &progress_pct,
                    uint32_t &bytes_rx,
                    uint32_t &bytes_total,
                    bool &failed,
                    std::string &error);

void put_mod_skip(Writer &w, bool skipped, const std::string &reason);
bool get_mod_skip(Reader &r, bool &skipped, std::string &reason);

} // namespace netplay::mod_stream
