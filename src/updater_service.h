#pragma once

#include "dev_notice.h"
#include "update_manifest.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace eod::updater {

enum class TransportStatus {
    Ok = 0,
    Offline,
    Timeout,
    HttpError,
    Interrupted,
    IoError,
};

struct FetchResult {
    TransportStatus status = TransportStatus::Offline;
    long http_code = 0;
    std::string body;
    std::string error;
};

struct DownloadResult {
    TransportStatus status = TransportStatus::Offline;
    long http_code = 0;
    uint64_t bytes_written = 0;
    bool resumed = false;
    std::string error;
};

using ProgressCallback = std::function<void(uint64_t done_bytes, uint64_t total_bytes)>;

// Pluggable HTTPS transport (default: libcurl / WinHTTP; injectable in tests/chaos QA).
class Transport {
  public:
    virtual ~Transport() = default;
    virtual FetchResult fetch_bytes(const std::string &url, int timeout_ms) = 0;
    virtual DownloadResult download_file(
        const std::string &url,
        const std::filesystem::path &part_path,
        uint64_t resume_offset,
        uint64_t expected_size,
        int timeout_ms,
        const ProgressCallback &on_progress,
        const std::atomic<bool> &cancel_flag) = 0;
};

std::shared_ptr<Transport> make_default_transport();

enum class UpdateState {
    Idle = 0,
    Checking,
    UpToDate,
    UpdateAvailable,
    Downloading,
    StagedReady,
    Applying,
    Offline,
    Failed,
};

enum class BootOutcome {
    Normal = 0,
    PendingUpdateBoot,
    RolledBack,
};

struct Config {
    std::filesystem::path app_data_root;
    std::filesystem::path live_install_path;   // .app bundle on macOS, .exe on Windows
    std::filesystem::path content_target_dir;  // ActiveProfile overlay dir (never RetailBase)
    std::string current_version = "1.4.0";
    std::string target_os;                     // "macos" | "windows" | "linux"
    std::string target_arch;                   // "arm64" | "x64"
    std::string local_binary_sha256;
    std::string manifest_url = "https://catsandsoup.github.io/eod-releases/release_manifest.json";
    std::string motd_url = "https://catsandsoup.github.io/eod-releases/motd_feed.json";
    std::array<uint8_t, 32> ed25519_pubkey{};
    int check_timeout_ms = 5000;
    int download_timeout_ms = 30000;
    int max_boot_crashes_before_rollback = 2;
    bool allow_loopback_http = false;
    update_manifest::Ed25519VerifyFn verify_fn = update_manifest::default_ed25519_verify;
    std::shared_ptr<Transport> transport;
};

struct UiSnapshot {
    UpdateState state = UpdateState::Idle;
    bool show_update_banner = false;
    bool update_banner_queued = false;
    std::string available_version;
    float download_progress = 0.0f;
    uint64_t downloaded_bytes = 0;
    uint64_t total_bytes = 0;
    std::string status_notice;  // terse plain-English notice (e.g., rollback or error)

    bool show_motd = false;
    bool motd_queued = false;
    bool online_protocol_blocked = false;  // True when update_required blocks outdated online protocol (AC-20)
    std::optional<dev_notice::DevNotice> active_motd;
};

// Resolves the live installation root from argv[0]: on macOS, walks up from
// ".../Foo.app/Contents/MacOS/eod" to ".../Foo.app".
std::filesystem::path resolve_live_install_path(const std::filesystem::path &executable_path);

// OS-enforced non-blocking exclusive lock file (POSIX flock / Win32 CreateFileW exclusive share).
// Automatically released by the OS kernel on crash or hard kill.
class ScopedLockFile {
  public:
    explicit ScopedLockFile(std::filesystem::path path);
    ~ScopedLockFile();
    ScopedLockFile(const ScopedLockFile &) = delete;
    ScopedLockFile &operator=(const ScopedLockFile &) = delete;

    void release();
    bool acquired() const { return acquired_; }

  private:
    std::filesystem::path path_;
#ifdef _WIN32
    void *handle_ = nullptr;
#else
    int fd_ = -1;
#endif
    bool acquired_ = false;
};

// Atomic swap helpers (live-tested for macOS .app bundles and single binaries).
struct SwapResult {
    bool ok = false;
    std::string error;
    std::filesystem::path backup_path;
};

SwapResult atomic_swap_macos_app_bundle(
    const std::filesystem::path &live_app_bundle,
    const std::filesystem::path &staged_app_bundle,
    const std::filesystem::path &prev_backup_bundle);

SwapResult atomic_swap_binary_file(
    const std::filesystem::path &live_binary,
    const std::filesystem::path &staged_binary,
    const std::filesystem::path &prev_backup_binary);

SwapResult rollback_from_backup(
    const std::filesystem::path &live_path,
    const std::filesystem::path &prev_backup_path);

class Service {
  public:
    Service();
    ~Service();

    Service(const Service &) = delete;
    Service &operator=(const Service &) = delete;

    // Initializes paths, loads persisted dismissed MOTD IDs, checks boot-crash
    // rollback state (AC-12). Fast and non-blocking.
    BootOutcome initialize(const Config &cfg);

    // Call once the app reaches a healthy interactive frame (Hub).
    // Clears pending_update crash counter so rollback will not trigger.
    void mark_boot_ok();

    // Starts non-blocking background check for manifest + MOTD (AC-09, AC-13).
    // Returns immediately (<= 1 ms).
    void start_async_check();

    // Synchronous check (useful for deterministic tests).
    void run_check_sync();

    // Starts non-blocking download + SHA-256 verification of the pending delta plan.
    bool start_stage_download_async();

    // Synchronous download + verification (AC-11, AC-14).
    // On ANY tamper / SHA-256 mismatch, deletes all staged files immediately (fail closed).
    bool run_stage_download_sync();

    // Applies verified staged binary + delta content files atomically, backing up
    // the previous install to updater/prev/ and recording pending_version (AC-09).
    SwapResult apply_staged_update();

    // User clicked "Later" on update banner (dismisses banner for this session).
    void defer_update_banner();

    // User dismissed an MOTD notice (persisted to disk).
    void dismiss_motd(const std::string &notice_id);

    // Safe-zone coordination with Paint Shop (lock-free atomic; set from overlay_core.cpp).
    void set_paint_shop_blocked(bool blocked) { paint_shop_blocked_.store(blocked, std::memory_order_release); }
    bool paint_shop_blocked() const { return paint_shop_blocked_.load(std::memory_order_acquire); }

    // Main-thread frame poll (lock-free/fast, <= 16.6 ms; respects safe-zone AC-23, AC-68).
    // If in_race || paint_shop_dirty, banners/MOTD are queued instead of shown.
    UiSnapshot poll_snapshot(bool in_race, bool paint_shop_dirty, int64_t now_utc_epoch = 0);

    // AC-20: Returns true if update_required blocks outdated online protocol (offline/local play stays allowed).
    bool is_online_protocol_blocked(int64_t now_utc_epoch = 0) const;

    // AC-19 / AC-20: Triggers MOTD CTA (update_recommended -> updater, live event_countdown -> eod://join/CODE).
    bool trigger_motd_cta(const dev_notice::DevNotice &notice,
                          int64_t now_utc_epoch,
                          std::string &out_join_uri,
                          bool &out_started_updater);

    // Cancels background work and joins worker threads cleanly (0 orphan threads/locks).
    void shutdown();

    UpdateState state() const;
    std::string last_error() const;
    std::optional<update_manifest::ReleaseManifest> pending_manifest() const;
    std::optional<update_manifest::DeltaPlan> pending_delta() const;
    bool rolled_back_on_boot() const;
    std::string rollback_notice() const;

  private:
    struct PersistedState {
        std::string pending_version;
        int boot_attempts = 0;
        bool boot_ok = true;
        std::string prev_backup_path;
        std::string rollback_notice;
    };

    bool load_persisted_state(PersistedState &out) const;
    bool save_persisted_state(const PersistedState &st) const;
    void load_dismissed_motd();
    void save_dismissed_motd() const;
    void cleanup_staging_dir(const std::filesystem::path &dir) const;
    std::filesystem::path updater_dir() const;
    std::filesystem::path state_file_path() const;
    std::filesystem::path lock_file_path() const;
    std::filesystem::path dismissed_motd_path() const;

    Config cfg_{};
    bool initialized_ = false;
    std::atomic<bool> cancel_{false};
    std::atomic<bool> banner_deferred_{false};
    std::atomic<bool> paint_shop_blocked_{false};

    mutable std::mutex mtx_;
    UpdateState state_ = UpdateState::Idle;
    std::string last_error_;
    std::optional<update_manifest::ReleaseManifest> manifest_;
    std::optional<update_manifest::DeltaPlan> delta_;
    std::filesystem::path staged_version_dir_;
    std::filesystem::path staged_binary_path_;
    std::vector<std::pair<std::filesystem::path, std::string>> staged_content_files_;  // (staged_path, rel_path)
    uint64_t downloaded_bytes_ = 0;
    uint64_t total_bytes_ = 0;
    bool rolled_back_ = false;
    std::string rollback_notice_;
    dev_notice::DevNoticeCache motd_cache_;

    std::thread check_thread_;
    std::thread download_thread_;
};

// Process-wide singleton used by runtime/main.cpp, overlay_core.cpp, and play_ui.cpp.
Service &global_service();

// Embedded compile-time Ed25519 public key for official release manifests & MOTD feeds.
const std::array<uint8_t, 32> &official_ed25519_pubkey();

}  // namespace eod::updater
