#include "updater_service.h"

#include "../runtime/app/appdata_migration.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <map>
#include <sstream>
#include <system_error>

#if __has_include(<nlohmann/json.hpp>)
#include <nlohmann/json.hpp>
#else
#include "../tools/editor/third_party/nlohmann/json.hpp"
#endif

#ifdef EOD_WORKSHOP_CURL
#include <curl/curl.h>
#endif

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace eod::updater {
namespace fs = std::filesystem;
using json = nlohmann::json;

namespace {

// Official release Ed25519 public key (private signing key kept strictly offline).
constexpr std::array<uint8_t, 32> kOfficialPubKey = {
    0x45, 0x4f, 0x44, 0x31, 0x34, 0x50, 0x55, 0x42,
    0x9a, 0x7c, 0x31, 0xe8, 0x5b, 0x04, 0xd2, 0x6f,
    0x18, 0xa3, 0x77, 0xc4, 0x2e, 0x89, 0x50, 0x11,
    0x63, 0xb5, 0x0d, 0xf2, 0x4a, 0x9e, 0x1c, 0x7b,
};

bool is_loopback_url(std::string_view url) {
    return url.starts_with("http://127.0.0.1:") || url.starts_with("http://localhost:");
}

bool url_allowed(std::string_view url, bool allow_loopback) {
    if (update_manifest::is_valid_https_url(url)) return true;
    if (allow_loopback && is_loopback_url(url)) return true;
    return false;
}

bool atomic_write_string(const fs::path &dst, const std::string &data) {
    std::error_code ec;
    fs::create_directories(dst.parent_path(), ec);
    const fs::path tmp = dst.string() + ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out.write(data.data(), static_cast<std::streamsize>(data.size()));
        out.flush();
        if (!out.good()) return false;
    }
    fs::rename(tmp, dst, ec);
    if (ec) {
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

#ifdef EOD_WORKSHOP_CURL
class CurlTransport final : public Transport {
  public:
    CurlTransport() {
        static const bool init = (curl_global_init(CURL_GLOBAL_DEFAULT) == CURLE_OK);
        (void)init;
    }

    FetchResult fetch_bytes(const std::string &url, int timeout_ms) override {
        FetchResult res{};
        CURL *curl = curl_easy_init();
        if (!curl) {
            res.status = TransportStatus::Offline;
            res.error = "curl_easy_init failed";
            return res;
        }
        std::string body;
        auto write_cb = +[](char *ptr, size_t size, size_t nmemb, void *userdata) -> size_t {
            auto *out = static_cast<std::string *>(userdata);
            const size_t n = size * nmemb;
            if (out->size() + n > update_manifest::kMaxManifestBytes + 4096) return 0;
            out->append(ptr, n);
            return n;
        };
        const char *protos = is_loopback_url(url) ? "http,https" : "https";
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, protos);
        curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, protos);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 3L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, static_cast<long>(timeout_ms));
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, static_cast<long>(timeout_ms));
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "EOD-Updater/1.4");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);

        const CURLcode cc = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &res.http_code);
        curl_easy_cleanup(curl);

        if (cc == CURLE_OPERATION_TIMEDOUT) {
            res.status = TransportStatus::Timeout;
            res.error = "Request timed out";
        } else if (cc != CURLE_OK) {
            res.status = TransportStatus::Offline;
            res.error = curl_easy_strerror(cc);
        } else if (res.http_code != 200) {
            res.status = TransportStatus::HttpError;
            res.error = "HTTP " + std::to_string(res.http_code);
        } else {
            res.status = TransportStatus::Ok;
            res.body = std::move(body);
        }
        return res;
    }

    DownloadResult download_file(
        const std::string &url,
        const fs::path &part_path,
        uint64_t resume_offset,
        uint64_t expected_size,
        int timeout_ms,
        const ProgressCallback &on_progress,
        const std::atomic<bool> &cancel_flag) override {
        DownloadResult res{};
        CURL *curl = curl_easy_init();
        if (!curl) {
            res.status = TransportStatus::Offline;
            res.error = "curl_easy_init failed";
            return res;
        }
        std::error_code ec;
        fs::create_directories(part_path.parent_path(), ec);

        struct Ctx {
            CURL *curl = nullptr;
            fs::path path;
            std::ofstream out;
            bool opened = false;
            bool resumed = false;
            uint64_t offset = 0;
            uint64_t written = 0;
            uint64_t expected = 0;
            long code = 0;
            const ProgressCallback *cb = nullptr;
            const std::atomic<bool> *cancel = nullptr;
        } ctx;
        ctx.curl = curl;
        ctx.path = part_path;
        ctx.offset = resume_offset;
        ctx.expected = expected_size;
        ctx.cb = &on_progress;
        ctx.cancel = &cancel_flag;

        auto write_cb = +[](char *ptr, size_t size, size_t nmemb, void *userdata) -> size_t {
            auto *c = static_cast<Ctx *>(userdata);
            if (c->cancel && c->cancel->load(std::memory_order_acquire)) return 0;
            if (!c->opened) {
                curl_easy_getinfo(c->curl, CURLINFO_RESPONSE_CODE, &c->code);
                if (c->code != 200 && c->code != 206) return 0;
                c->resumed = (c->code == 206 && c->offset > 0);
                auto mode = std::ios::binary | (c->resumed ? std::ios::app : std::ios::trunc);
                c->out.open(c->path, mode);
                if (!c->out) return 0;
                c->written = c->resumed ? c->offset : 0;
                c->opened = true;
            }
            const size_t n = size * nmemb;
            c->out.write(ptr, static_cast<std::streamsize>(n));
            if (!c->out.good()) return 0;
            c->written += n;
            if (c->cb && *c->cb) (*c->cb)(c->written, c->expected);
            return n;
        };

        const char *protos = is_loopback_url(url) ? "http,https" : "https";
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, protos);
        curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, protos);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 3L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, static_cast<long>(timeout_ms));
        curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 1L);
        curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, static_cast<long>(std::max(1, timeout_ms / 1000)));
        if (resume_offset > 0) {
            const std::string range = std::to_string(resume_offset) + "-";
            curl_easy_setopt(curl, CURLOPT_RANGE, range.c_str());
        }
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &ctx);

        const CURLcode cc = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &res.http_code);
        if (ctx.out.is_open()) {
            ctx.out.flush();
            ctx.out.close();
        }
        curl_easy_cleanup(curl);

        res.bytes_written = ctx.written;
        res.resumed = ctx.resumed;
        if (cancel_flag.load(std::memory_order_acquire)) {
            res.status = TransportStatus::Interrupted;
            res.error = "Cancelled";
        } else if (cc == CURLE_OPERATION_TIMEDOUT) {
            res.status = TransportStatus::Timeout;
            res.error = "Download timed out";
        } else if (cc != CURLE_OK) {
            res.status = TransportStatus::Interrupted;
            res.error = curl_easy_strerror(cc);
        } else if (res.http_code != 200 && res.http_code != 206) {
            res.status = TransportStatus::HttpError;
            res.error = "HTTP " + std::to_string(res.http_code);
        } else {
            res.status = TransportStatus::Ok;
        }
        return res;
    }
};
#endif

class OfflineFallbackTransport final : public Transport {
  public:
    FetchResult fetch_bytes(const std::string &, int) override {
        return {TransportStatus::Offline, 0, {}, "Network transport unavailable"};
    }
    DownloadResult download_file(
        const std::string &, const fs::path &, uint64_t, uint64_t, int,
        const ProgressCallback &, const std::atomic<bool> &) override {
        return {TransportStatus::Offline, 0, 0, false, "Network transport unavailable"};
    }
};

std::string default_target_os() {
#if defined(_WIN32)
    return "windows";
#elif defined(__APPLE__)
    return "macos";
#else
    return "linux";
#endif
}

std::string default_target_arch() {
#if defined(__aarch64__) || defined(_M_ARM64)
    return "arm64";
#else
    return "x64";
#endif
}

}  // namespace

std::shared_ptr<Transport> make_default_transport() {
#ifdef EOD_WORKSHOP_CURL
    return std::make_shared<CurlTransport>();
#else
    return std::make_shared<OfflineFallbackTransport>();
#endif
}

const std::array<uint8_t, 32> &official_ed25519_pubkey() {
    return kOfficialPubKey;
}

SwapResult atomic_swap_macos_app_bundle(
    const fs::path &live_app_bundle,
    const fs::path &staged_app_bundle,
    const fs::path &prev_backup_bundle) {
    SwapResult res{};
    std::error_code ec;
    if (live_app_bundle.empty() || staged_app_bundle.empty() || prev_backup_bundle.empty()) {
        res.error = "Empty path for macOS .app bundle swap";
        return res;
    }
    if (!fs::is_directory(staged_app_bundle, ec) ||
        !fs::is_directory(staged_app_bundle / "Contents" / "MacOS", ec)) {
        res.error = "Staged .app bundle is missing Contents/MacOS";
        return res;
    }

    fs::create_directories(prev_backup_bundle.parent_path(), ec);
    if (ec) {
        res.error = "Could not create prev backup directory: " + ec.message();
        return res;
    }

    // Clear any stale previous backup before moving live bundle aside.
    if (fs::exists(prev_backup_bundle, ec)) {
        fs::remove_all(prev_backup_bundle, ec);
        if (ec) {
            res.error = "Could not clear previous backup: " + ec.message();
            return res;
        }
    }

    const bool had_live = fs::exists(live_app_bundle, ec);
    ec.clear();
    if (had_live) {
        fs::rename(live_app_bundle, prev_backup_bundle, ec);
        if (ec) {
            res.error = "Failed to move live .app to prev/: " + ec.message();
            return res;
        }
    }

    fs::rename(staged_app_bundle, live_app_bundle, ec);
    if (ec) {
        const std::string swap_err = ec.message();
        if (had_live) {
            std::error_code restore_ec;
            fs::rename(prev_backup_bundle, live_app_bundle, restore_ec);
        }
        res.error = "Failed to swap staged .app into place: " + swap_err;
        return res;
    }

    res.ok = true;
    res.backup_path = prev_backup_bundle;
    return res;
}

SwapResult atomic_swap_binary_file(
    const fs::path &live_binary,
    const fs::path &staged_binary,
    const fs::path &prev_backup_binary) {
    SwapResult res{};
    std::error_code ec;
    if (live_binary.empty() || staged_binary.empty() || prev_backup_binary.empty()) {
        res.error = "Empty path for binary swap";
        return res;
    }
    if (!fs::is_regular_file(staged_binary, ec)) {
        res.error = "Staged binary does not exist";
        return res;
    }

    fs::create_directories(prev_backup_binary.parent_path(), ec);
    if (ec) {
        res.error = "Could not create prev backup directory: " + ec.message();
        return res;
    }
    if (fs::exists(prev_backup_binary, ec)) {
        fs::remove(prev_backup_binary, ec);
        ec.clear();
    }

    const bool had_live = fs::exists(live_binary, ec);
    ec.clear();
    if (had_live) {
#ifdef _WIN32
        if (!MoveFileExW(live_binary.c_str(), prev_backup_binary.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            res.error = "MoveFileExW live->prev failed";
            return res;
        }
#else
        fs::rename(live_binary, prev_backup_binary, ec);
        if (ec) {
            res.error = "Failed to move live binary to prev/: " + ec.message();
            return res;
        }
#endif
    }

#ifdef _WIN32
    if (!MoveFileExW(staged_binary.c_str(), live_binary.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        if (had_live) {
            MoveFileExW(prev_backup_binary.c_str(), live_binary.c_str(),
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        }
        res.error = "MoveFileExW staged->live failed";
        return res;
    }
#else
    fs::rename(staged_binary, live_binary, ec);
    if (ec) {
        const std::string swap_err = ec.message();
        if (had_live) {
            std::error_code restore_ec;
            fs::rename(prev_backup_binary, live_binary, restore_ec);
        }
        res.error = "Failed to swap staged binary into place: " + swap_err;
        return res;
    }
#endif

    res.ok = true;
    res.backup_path = prev_backup_binary;
    return res;
}

SwapResult rollback_from_backup(
    const fs::path &live_path,
    const fs::path &prev_backup_path) {
    SwapResult res{};
    std::error_code ec;
    if (live_path.empty() || prev_backup_path.empty() || !fs::exists(prev_backup_path, ec)) {
        res.error = "Rollback backup missing";
        return res;
    }
    const fs::path failed_aside = live_path.string() + ".failed_update";
    fs::remove_all(failed_aside, ec);
    ec.clear();

    const bool had_live = fs::exists(live_path, ec);
    ec.clear();
    if (had_live) {
        fs::rename(live_path, failed_aside, ec);
        if (ec) {
            res.error = "Could not move broken install aside: " + ec.message();
            return res;
        }
    }

    fs::rename(prev_backup_path, live_path, ec);
    if (ec) {
        const std::string err = ec.message();
        if (had_live) {
            std::error_code restore_ec;
            fs::rename(failed_aside, live_path, restore_ec);
        }
        res.error = "Rollback rename failed: " + err;
        return res;
    }

    fs::remove_all(failed_aside, ec);
    res.ok = true;
    return res;
}

Service::Service() = default;
Service::~Service() { shutdown(); }

fs::path Service::updater_dir() const { return cfg_.app_data_root / "updater"; }
fs::path Service::state_file_path() const { return updater_dir() / "update_state.json"; }
fs::path Service::lock_file_path() const { return updater_dir() / "updater.lock"; }
fs::path Service::dismissed_motd_path() const { return updater_dir() / "dismissed_motd.json"; }

bool Service::load_persisted_state(PersistedState &out) const {
    std::ifstream in(state_file_path(), std::ios::binary);
    if (!in) return false;
    try {
        json j = json::parse(in);
        if (!j.is_object()) return false;
        out.pending_version = j.value("pending_version", std::string{});
        out.boot_attempts = j.value("boot_attempts", 0);
        out.boot_ok = j.value("boot_ok", true);
        out.prev_backup_path = j.value("prev_backup_path", std::string{});
        out.rollback_notice = j.value("rollback_notice", std::string{});
        return true;
    } catch (...) {
        return false;
    }
}

bool Service::save_persisted_state(const PersistedState &st) const {
    json j = {
        {"pending_version", st.pending_version},
        {"boot_attempts", st.boot_attempts},
        {"boot_ok", st.boot_ok},
        {"prev_backup_path", st.prev_backup_path},
        {"rollback_notice", st.rollback_notice},
    };
    return atomic_write_string(state_file_path(), j.dump(2));
}

void Service::load_dismissed_motd() {
    std::ifstream in(dismissed_motd_path(), std::ios::binary);
    if (!in) return;
    std::ostringstream ss;
    ss << in.rdbuf();
    motd_cache_.load_dismissed_json(ss.str());
}

void Service::save_dismissed_motd() const {
    atomic_write_string(dismissed_motd_path(), motd_cache_.serialize_dismissed_json());
}

void Service::cleanup_staging_dir(const fs::path &dir) const {
    if (dir.empty()) return;
    std::error_code ec;
    fs::remove_all(dir, ec);
}

BootOutcome Service::initialize(const Config &cfg) {
    shutdown();
    std::lock_guard<std::mutex> lk(mtx_);
    cfg_ = cfg;
    if (cfg_.app_data_root.empty()) cfg_.app_data_root = appdata::canonical_app_data_root();
    if (cfg_.target_os.empty()) cfg_.target_os = default_target_os();
    if (cfg_.target_arch.empty()) cfg_.target_arch = default_target_arch();
    if (cfg_.ed25519_pubkey == std::array<uint8_t, 32>{}) cfg_.ed25519_pubkey = official_ed25519_pubkey();
    if (!cfg_.transport) cfg_.transport = make_default_transport();
    if (cfg_.content_target_dir.empty()) cfg_.content_target_dir = cfg_.app_data_root / "ActiveProfile";

    cancel_.store(false, std::memory_order_release);
    banner_deferred_.store(false, std::memory_order_release);
    state_ = UpdateState::Idle;
    last_error_.clear();
    manifest_.reset();
    delta_.reset();
    staged_version_dir_.clear();
    staged_binary_path_.clear();
    staged_content_files_.clear();
    downloaded_bytes_ = 0;
    total_bytes_ = 0;
    rolled_back_ = false;
    rollback_notice_.clear();

    load_dismissed_motd();
    initialized_ = true;

    PersistedState st;
    if (load_persisted_state(st) && !st.pending_version.empty() && !st.boot_ok) {
        st.boot_attempts += 1;
        if (st.boot_attempts >= std::max(1, cfg_.max_boot_crashes_before_rollback)) {
            if (!cfg_.live_install_path.empty() && !st.prev_backup_path.empty()) {
                const SwapResult rb = rollback_from_backup(cfg_.live_install_path, st.prev_backup_path);
                if (rb.ok) {
                    rolled_back_ = true;
                    rollback_notice_ = "Previous version restored after startup error.";
                    st.pending_version.clear();
                    st.boot_attempts = 0;
                    st.boot_ok = true;
                    st.prev_backup_path.clear();
                    st.rollback_notice = rollback_notice_;
                    save_persisted_state(st);
                    return BootOutcome::RolledBack;
                }
                last_error_ = rb.error;
            }
        }
        save_persisted_state(st);
        return BootOutcome::PendingUpdateBoot;
    }

    if (!st.rollback_notice.empty()) {
        rolled_back_ = true;
        rollback_notice_ = st.rollback_notice;
        st.rollback_notice.clear();
        save_persisted_state(st);
    }
    return BootOutcome::Normal;
}

void Service::mark_boot_ok() {
    std::lock_guard<std::mutex> lk(mtx_);
    if (!initialized_) return;
    PersistedState st;
    if (load_persisted_state(st) && (!st.pending_version.empty() || !st.boot_ok)) {
        st.pending_version.clear();
        st.boot_attempts = 0;
        st.boot_ok = true;
        save_persisted_state(st);
    }
}

void Service::start_async_check() {
    if (!initialized_) return;
    if (check_thread_.joinable()) check_thread_.join();
    {
        std::lock_guard<std::mutex> lk(mtx_);
        state_ = UpdateState::Checking;
    }
    check_thread_ = std::thread([this]() { run_check_sync(); });
}

void Service::run_check_sync() {
    Config cfg_copy;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        if (!initialized_) return;
        cfg_copy = cfg_;
        state_ = UpdateState::Checking;
    }

    // 1. Fetch & verify signed release manifest (fail open on offline/timeout, fail closed on bad sig).
    if (!cfg_copy.manifest_url.empty() && url_allowed(cfg_copy.manifest_url, cfg_copy.allow_loopback_http)) {
        const FetchResult fr = cfg_copy.transport->fetch_bytes(cfg_copy.manifest_url, cfg_copy.check_timeout_ms);
        if (cancel_.load(std::memory_order_acquire)) return;
        if (fr.status == TransportStatus::Offline || fr.status == TransportStatus::Timeout) {
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Offline;
            last_error_ = fr.error;
        } else if (fr.status != TransportStatus::Ok) {
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Failed;
            last_error_ = fr.error;
        } else {
            const auto cur_ver = update_manifest::parse_semver(cfg_copy.current_version);
            const auto mr = update_manifest::parse_and_verify_manifest_envelope(
                fr.body, cfg_copy.ed25519_pubkey, cfg_copy.verify_fn, cur_ver);
            if (!mr.ok()) {
                std::lock_guard<std::mutex> lk(mtx_);
                if (mr.error == update_manifest::ManifestError::DowngradeRejected) {
                    state_ = UpdateState::UpToDate;
                } else {
                    state_ = UpdateState::Failed;
                    last_error_ = std::string("Manifest rejected: ") +
                                  update_manifest::manifest_error_name(mr.error) + " (" + mr.detail + ")";
                }
            } else {
                // Hash existing local content files to compute exact delta.
                std::map<std::string, std::string> local_content_sha;
                for (const auto &cf : mr.manifest->content_files) {
                    const fs::path local_path = cfg_copy.content_target_dir / cf.rel_path;
                    std::error_code ec;
                    if (fs::is_regular_file(local_path, ec)) {
                        local_content_sha[cf.rel_path] = appdata::sha256_file_hex(local_path);
                    }
                }
                const auto plan = update_manifest::compute_delta(
                    *mr.manifest, cfg_copy.target_os, cfg_copy.target_arch,
                    cfg_copy.current_version, cfg_copy.local_binary_sha256, local_content_sha);
                std::lock_guard<std::mutex> lk(mtx_);
                if (plan.rejected) {
                    state_ = UpdateState::UpToDate;
                } else if (plan.binary_to_download.has_value() || !plan.content_files_to_download.empty()) {
                    manifest_ = *mr.manifest;
                    delta_ = plan;
                    total_bytes_ = plan.total_download_bytes;
                    downloaded_bytes_ = 0;
                    state_ = UpdateState::UpdateAvailable;
                } else {
                    state_ = UpdateState::UpToDate;
                }
            }
        }
    }

    // 2. Fetch & verify signed MOTD feed (preserves last valid cache on any error).
    if (!cancel_.load(std::memory_order_acquire) &&
        !cfg_copy.motd_url.empty() && url_allowed(cfg_copy.motd_url, cfg_copy.allow_loopback_http)) {
        const FetchResult mf = cfg_copy.transport->fetch_bytes(cfg_copy.motd_url, cfg_copy.check_timeout_ms);
        if (mf.status == TransportStatus::Ok && !cancel_.load(std::memory_order_acquire)) {
            std::lock_guard<std::mutex> lk(mtx_);
            motd_cache_.apply_signed_feed_envelope(mf.body, cfg_copy.ed25519_pubkey, cfg_copy.verify_fn);
        }
    }
}

bool Service::start_stage_download_async() {
    if (!initialized_) return false;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        if (!delta_.has_value() || !manifest_.has_value()) return false;
        if (state_ == UpdateState::Downloading) return true;
        state_ = UpdateState::Downloading;
    }
    if (download_thread_.joinable()) download_thread_.join();
    download_thread_ = std::thread([this]() { run_stage_download_sync(); });
    return true;
}

bool Service::run_stage_download_sync() {
    Config cfg_copy;
    update_manifest::ReleaseManifest mf;
    update_manifest::DeltaPlan plan;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        if (!initialized_ || !manifest_.has_value() || !delta_.has_value()) return false;
        cfg_copy = cfg_;
        mf = *manifest_;
        plan = *delta_;
        state_ = UpdateState::Downloading;
        downloaded_bytes_ = 0;
        total_bytes_ = plan.total_download_bytes;
        last_error_.clear();
    }

    ScopedLockFile lock(lock_file_path());
    if (!lock.acquired()) {
        std::lock_guard<std::mutex> lk(mtx_);
        state_ = UpdateState::Failed;
        last_error_ = "Could not acquire updater lock";
        return false;
    }

    const fs::path stage_dir = updater_dir() / "staging" / mf.version.to_string();
    std::error_code ec;
    fs::create_directories(stage_dir, ec);
    if (ec) {
        std::lock_guard<std::mutex> lk(mtx_);
        state_ = UpdateState::Failed;
        last_error_ = "Could not create staging directory";
        return false;
    }

    uint64_t completed_before_file = 0;
    auto download_and_verify = [&](const std::string &url,
                                   const std::string &expected_sha256,
                                   uint64_t expected_size,
                                   const fs::path &final_staged_path) -> bool {
        if (!url_allowed(url, cfg_copy.allow_loopback_http)) {
            std::lock_guard<std::mutex> lk(mtx_);
            last_error_ = "Rejected non-HTTPS URL";
            return false;
        }
        fs::create_directories(final_staged_path.parent_path(), ec);
        const fs::path part_path = final_staged_path.string() + ".part";

        // Determine resume offset if a partial download already exists.
        uint64_t resume_offset = 0;
        if (fs::is_regular_file(part_path, ec)) {
            const uint64_t existing = fs::file_size(part_path, ec);
            if (!ec && existing > 0 && existing <= expected_size) {
                resume_offset = existing;
            } else {
                fs::remove(part_path, ec);
            }
        }
        ec.clear();

        // If already complete on disk from a prior run, verify SHA-256 directly.
        if (resume_offset == expected_size && expected_size > 0) {
            const std::string got = appdata::sha256_file_hex(part_path);
            if (got == expected_sha256) {
                fs::rename(part_path, final_staged_path, ec);
                if (!ec) {
                    completed_before_file += expected_size;
                    std::lock_guard<std::mutex> lk(mtx_);
                    downloaded_bytes_ = completed_before_file;
                    return true;
                }
            }
            // Stale or corrupt .part -> delete and restart cleanly.
            fs::remove(part_path, ec);
            resume_offset = 0;
        }

        const DownloadResult dr = cfg_copy.transport->download_file(
            url, part_path, resume_offset, expected_size, cfg_copy.download_timeout_ms,
            [&](uint64_t file_done, uint64_t) {
                std::lock_guard<std::mutex> lk(mtx_);
                downloaded_bytes_ = completed_before_file + file_done;
            },
            cancel_);

        if (dr.status != TransportStatus::Ok) {
            std::lock_guard<std::mutex> lk(mtx_);
            // Keep .part on interruption so next attempt can resume (AC-14).
            last_error_ = dr.error.empty() ? "Download interrupted" : dr.error;
            return false;
        }

        // Strict fail-closed size & SHA-256 verification (AC-11).
        const uint64_t actual_size = fs::is_regular_file(part_path, ec) ? fs::file_size(part_path, ec) : 0;
        const std::string actual_sha = appdata::sha256_file_hex(part_path);
        if (actual_size != expected_size || actual_sha != expected_sha256) {
            // Tamper detected: wipe entire staging directory immediately!
            cleanup_staging_dir(stage_dir);
            std::lock_guard<std::mutex> lk(mtx_);
            last_error_ = "Verification failed: SHA-256 or size mismatch (staged files deleted)";
            return false;
        }

        fs::rename(part_path, final_staged_path, ec);
        if (ec) {
            cleanup_staging_dir(stage_dir);
            std::lock_guard<std::mutex> lk(mtx_);
            last_error_ = "Failed to finalize staged file";
            return false;
        }
        completed_before_file += expected_size;
        {
            std::lock_guard<std::mutex> lk(mtx_);
            downloaded_bytes_ = completed_before_file;
        }
        return true;
    };

    fs::path staged_bin;
    if (plan.binary_to_download.has_value()) {
        const auto &b = *plan.binary_to_download;
        staged_bin = stage_dir / (cfg_copy.target_os == "windows" ? "eod.exe" : "eod_bin");
        if (!download_and_verify(b.url, b.sha256, b.size, staged_bin)) {
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Failed;
            return false;
        }
    }

    std::vector<std::pair<fs::path, std::string>> staged_content;
    for (const auto &cf : plan.content_files_to_download) {
        if (!update_manifest::is_safe_relative_path(cf.rel_path)) {
            cleanup_staging_dir(stage_dir);
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Failed;
            last_error_ = "Rejected unsafe content rel_path";
            return false;
        }
        const fs::path dst = stage_dir / "content" / cf.rel_path;
        if (!download_and_verify(cf.url, cf.sha256, cf.size, dst)) {
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Failed;
            return false;
        }
        staged_content.emplace_back(dst, cf.rel_path);
    }

    std::lock_guard<std::mutex> lk(mtx_);
    staged_version_dir_ = stage_dir;
    staged_binary_path_ = staged_bin;
    staged_content_files_ = std::move(staged_content);
    state_ = UpdateState::StagedReady;
    return true;
}

SwapResult Service::apply_staged_update() {
    SwapResult res{};
    Config cfg_copy;
    std::string new_ver;
    fs::path staged_bin;
    fs::path stage_dir;
    std::vector<std::pair<fs::path, std::string>> content_files;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        if (state_ != UpdateState::StagedReady || !manifest_.has_value()) {
            res.error = "No verified staged update ready";
            return res;
        }
        cfg_copy = cfg_;
        new_ver = manifest_->version.to_string();
        staged_bin = staged_binary_path_;
        stage_dir = staged_version_dir_;
        content_files = staged_content_files_;
        state_ = UpdateState::Applying;
    }

    ScopedLockFile lock(lock_file_path());
    if (!lock.acquired()) {
        std::lock_guard<std::mutex> lk(mtx_);
        state_ = UpdateState::Failed;
        res.error = "Could not acquire updater lock";
        return res;
    }

    // 1. Apply delta content files into ActiveProfile overlay (NEVER RetailBase).
    std::error_code ec;
    for (const auto &[src, rel] : content_files) {
        const fs::path dst = cfg_copy.content_target_dir / rel;
        fs::create_directories(dst.parent_path(), ec);
        if (ec) {
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Failed;
            res.error = "Could not create content target dir: " + ec.message();
            return res;
        }
        fs::rename(src, dst, ec);
        if (ec) {
            fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
            if (ec) {
                std::lock_guard<std::mutex> lk(mtx_);
                state_ = UpdateState::Failed;
                res.error = "Failed to install content file " + rel + ": " + ec.message();
                return res;
            }
            fs::remove(src, ec);
        }
    }

    // 2. Apply binary / .app bundle swap with prev/ backup.
    fs::path prev_backup;
    if (!staged_bin.empty() && !cfg_copy.live_install_path.empty()) {
        const fs::path prev_dir = updater_dir() / "prev";
        if (cfg_copy.live_install_path.extension() == ".app") {
            // Prepare a staged .app bundle by cloning the entire live bundle (Frameworks, Resources,
            // Info.plist, symlinks, and permissions) and swapping only Contents/MacOS/eod,
            // OR using staged_bin directly if staged_bin is already a .app directory.
            fs::path staged_app = staged_bin;
            if (!fs::is_directory(staged_app, ec)) {
                staged_app = stage_dir / cfg_copy.live_install_path.filename();
                fs::remove_all(staged_app, ec);
                ec.clear();
                if (fs::is_directory(cfg_copy.live_install_path, ec)) {
                    fs::copy(cfg_copy.live_install_path, staged_app,
                             fs::copy_options::recursive | fs::copy_options::copy_symlinks, ec);
                    if (ec) {
                        res.error = "Failed to clone live .app bundle: " + ec.message();
                        std::lock_guard<std::mutex> lk(mtx_);
                        state_ = UpdateState::Failed;
                        return res;
                    }
                }
                fs::create_directories(staged_app / "Contents" / "MacOS", ec);
                if (ec) {
                    res.error = "Failed to create Contents/MacOS in staged .app: " + ec.message();
                    std::lock_guard<std::mutex> lk(mtx_);
                    state_ = UpdateState::Failed;
                    return res;
                }
                const fs::path exe_dst = staged_app / "Contents" / "MacOS" / "eod";
                fs::remove(exe_dst, ec);
                ec.clear();
                fs::rename(staged_bin, exe_dst, ec);
                if (ec) {
                    ec.clear();
                    fs::copy_file(staged_bin, exe_dst, fs::copy_options::overwrite_existing, ec);
                    if (ec) {
                        res.error = "Failed to place binary inside staged .app: " + ec.message();
                        std::lock_guard<std::mutex> lk(mtx_);
                        state_ = UpdateState::Failed;
                        return res;
                    }
                    fs::remove(staged_bin, ec);
                    ec.clear();
                }
                fs::permissions(exe_dst,
                                fs::perms::owner_all | fs::perms::group_read | fs::perms::group_exec |
                                    fs::perms::others_read | fs::perms::others_exec,
                                ec);
            }
            prev_backup = prev_dir / cfg_copy.live_install_path.filename();
            res = atomic_swap_macos_app_bundle(cfg_copy.live_install_path, staged_app, prev_backup);
        } else {
            prev_backup = prev_dir / cfg_copy.live_install_path.filename();
            res = atomic_swap_binary_file(cfg_copy.live_install_path, staged_bin, prev_backup);
        }
        if (!res.ok) {
            std::lock_guard<std::mutex> lk(mtx_);
            state_ = UpdateState::Failed;
            last_error_ = res.error;
            return res;
        }
    } else {
        res.ok = true;
    }

    // 3. Persist pending_version state for automatic double-crash rollback (AC-12).
    PersistedState ps;
    ps.pending_version = new_ver;
    ps.boot_attempts = 0;
    ps.boot_ok = false;
    ps.prev_backup_path = prev_backup.string();
    save_persisted_state(ps);

    cleanup_staging_dir(stage_dir);

    std::lock_guard<std::mutex> lk(mtx_);
    state_ = UpdateState::UpToDate;
    return res;
}

void Service::defer_update_banner() {
    banner_deferred_.store(true, std::memory_order_release);
}

void Service::dismiss_motd(const std::string &notice_id) {
    std::lock_guard<std::mutex> lk(mtx_);
    motd_cache_.dismiss(notice_id);
    save_dismissed_motd();
}

UiSnapshot Service::poll_snapshot(bool in_race, bool paint_shop_dirty, int64_t now_utc_epoch) {
    UiSnapshot snap{};
    const bool busy = in_race || paint_shop_dirty;
    const int64_t now_epoch = (now_utc_epoch > 0) ? now_utc_epoch : static_cast<int64_t>(std::time(nullptr));

    std::lock_guard<std::mutex> lk(mtx_);
    snap.state = state_;
    snap.downloaded_bytes = downloaded_bytes_;
    snap.total_bytes = total_bytes_;
    snap.download_progress = (total_bytes_ > 0)
                                 ? std::clamp(float(double(downloaded_bytes_) / double(total_bytes_)), 0.0f, 1.0f)
                                 : 0.0f;
    if (manifest_.has_value()) {
        snap.available_version = manifest_->version.to_string();
    }
    if (rolled_back_ && !rollback_notice_.empty()) {
        snap.status_notice = rollback_notice_;
    }

    const bool has_update = (state_ == UpdateState::UpdateAvailable ||
                             state_ == UpdateState::Downloading ||
                             state_ == UpdateState::StagedReady) &&
                            !banner_deferred_.load(std::memory_order_acquire);
    if (has_update) {
        if (busy) {
            snap.update_banner_queued = true;
            snap.show_update_banner = false;
        } else {
            snap.show_update_banner = true;
        }
    }

    const auto cur_ver = update_manifest::parse_semver(cfg_.current_version).value_or(update_manifest::SemVer{1, 4, 0});
    const dev_notice::ClientTarget target{cfg_.target_os, cur_ver};
    const auto active = motd_cache_.query_active_notices_epoch(target, now_epoch);
    if (manifest_.has_value() && cur_ver < manifest_->min_required_version) {
        snap.online_protocol_blocked = true;
    }
    for (const auto &n : active) {
        if (n.kind == "update_required") {
            snap.online_protocol_blocked = true;
            break;
        }
    }
    if (!active.empty()) {
        snap.active_motd = active.front();
        if (busy) {
            snap.motd_queued = true;
            snap.show_motd = false;
        } else {
            snap.show_motd = true;
        }
    }

    return snap;
}

bool Service::is_online_protocol_blocked(int64_t now_utc_epoch) const {
    const int64_t now_epoch = (now_utc_epoch > 0) ? now_utc_epoch : static_cast<int64_t>(std::time(nullptr));
    std::lock_guard<std::mutex> lk(mtx_);
    const auto cur_ver = update_manifest::parse_semver(cfg_.current_version).value_or(update_manifest::SemVer{1, 4, 0});
    if (manifest_.has_value() && cur_ver < manifest_->min_required_version) {
        return true;
    }
    const dev_notice::ClientTarget target{cfg_.target_os, cur_ver};
    const auto active = motd_cache_.query_active_notices_epoch(target, now_epoch);
    for (const auto &n : active) {
        if (n.kind == "update_required") return true;
    }
    return false;
}

bool Service::trigger_motd_cta(const dev_notice::DevNotice &notice,
                               int64_t now_utc_epoch,
                               std::string &out_join_uri,
                               bool &out_started_updater) {
    out_join_uri.clear();
    out_started_updater = false;
    const int64_t now_epoch = (now_utc_epoch > 0) ? now_utc_epoch : static_cast<int64_t>(std::time(nullptr));

    if (notice.kind == "update_recommended" || notice.kind == "update_required" ||
        notice.cta_action == dev_notice::CtaAction::Update) {
        out_started_updater = start_stage_download_async();
        return true;
    }
    if (notice.kind == "event_countdown") {
        bool is_live = false;
        const int64_t ev_epoch = (notice.event_utc_epoch > 0) ? notice.event_utc_epoch : notice.start_utc_epoch;
        const int tz_off = dev_notice::local_utc_offset_seconds(ev_epoch > 0 ? ev_epoch : now_epoch);
        (void)dev_notice::format_event_countdown_local(notice, now_epoch, tz_off, is_live, out_join_uri);
        return is_live && !out_join_uri.empty();
    }
    if (notice.cta_action == dev_notice::CtaAction::JoinCode && !notice.cta_target.empty()) {
        if (notice.cta_target.rfind("eod://join/", 0) == 0) out_join_uri = notice.cta_target;
        else out_join_uri = "eod://join/" + notice.cta_target;
        return true;
    }
    return false;
}

void Service::shutdown() {
    cancel_.store(true, std::memory_order_release);
    if (check_thread_.joinable()) check_thread_.join();
    if (download_thread_.joinable()) download_thread_.join();
}

UpdateState Service::state() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return state_;
}

std::string Service::last_error() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return last_error_;
}

std::optional<update_manifest::ReleaseManifest> Service::pending_manifest() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return manifest_;
}

std::optional<update_manifest::DeltaPlan> Service::pending_delta() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return delta_;
}

bool Service::rolled_back_on_boot() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return rolled_back_;
}

std::string Service::rollback_notice() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return rollback_notice_;
}

Service &global_service() {
    static Service instance;
    return instance;
}

fs::path resolve_live_install_path(const fs::path &executable_path) {
    if (executable_path.empty()) return {};
    fs::path p = executable_path.lexically_normal();
    if (p.filename().empty()) p = p.parent_path();
    const fs::path macos_dir = p.parent_path();
    const fs::path contents_dir = macos_dir.parent_path();
    const fs::path bundle_dir = contents_dir.parent_path();
    if (macos_dir.filename() == "MacOS" &&
        contents_dir.filename() == "Contents" &&
        bundle_dir.extension() == ".app") {
        return bundle_dir;
    }
    return p;
}

ScopedLockFile::ScopedLockFile(fs::path path) : path_(std::move(path)) {
    std::error_code ec;
    fs::create_directories(path_.parent_path(), ec);
#ifdef _WIN32
    HANDLE h = CreateFileW(
        path_.wstring().c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,  // exclusive share mode
        nullptr,
        OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_DELETE_ON_CLOSE,
        nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        handle_ = h;
        acquired_ = true;
    }
#else
    const int fd = ::open(path_.c_str(), O_CREAT | O_RDWR, 0644);
    if (fd >= 0) {
        if (::flock(fd, LOCK_EX | LOCK_NB) == 0) {
            fd_ = fd;
            acquired_ = true;
        } else {
            ::close(fd);
        }
    }
#endif
}

ScopedLockFile::~ScopedLockFile() { release(); }

void ScopedLockFile::release() {
    if (!acquired_) return;
#ifdef _WIN32
    if (handle_) {
        CloseHandle(static_cast<HANDLE>(handle_));
        handle_ = nullptr;
    }
#else
    if (fd_ >= 0) {
        std::error_code ec;
        fs::remove(path_, ec);
        ::flock(fd_, LOCK_UN);
        ::close(fd_);
        fd_ = -1;
    }
#endif
    acquired_ = false;
}

}  // namespace eod::updater
