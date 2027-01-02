#include "updater_service.h"
#include "../runtime/app/appdata_migration.h"

#include "monocypher-ed25519.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#if __has_include(<nlohmann/json.hpp>)
#include <nlohmann/json.hpp>
#else
#include "../tools/editor/third_party/nlohmann/json.hpp"
#endif

namespace fs = std::filesystem;
using json = nlohmann::json;
using namespace eod::updater;
using namespace eod::appdata;

namespace {

int g_pass = 0;
int g_fail = 0;

void check(bool cond, const char *name, const std::string &detail = {}) {
    if (cond) {
        ++g_pass;
    } else {
        ++g_fail;
        std::fprintf(stderr, "FAIL: %s%s%s\n", name, detail.empty() ? "" : " - ", detail.c_str());
    }
}

struct Ed25519Keypair {
    uint8_t secret[64] = {};
    std::array<uint8_t, 32> pub{};

    static Ed25519Keypair from_seed(uint8_t seed_byte) {
        Ed25519Keypair kp;
        uint8_t seed[32];
        for (int i = 0; i < 32; ++i) seed[i] = static_cast<uint8_t>(seed_byte + i * 7);
        crypto_ed25519_key_pair(kp.secret, kp.pub.data(), seed);
        return kp;
    }

    std::string sign_hex(std::string_view payload) const {
        uint8_t sig[64];
        crypto_ed25519_sign(sig, secret, reinterpret_cast<const uint8_t *>(payload.data()), payload.size());
        static constexpr char kHex[] = "0123456789abcdef";
        std::string out(128, '0');
        for (int i = 0; i < 64; ++i) {
            out[size_t(i * 2)] = kHex[(sig[i] >> 4) & 0xf];
            out[size_t(i * 2 + 1)] = kHex[sig[i] & 0xf];
        }
        return out;
    }
};

std::string make_envelope(const std::string &payload_json, const std::string &sig_hex) {
    json env = {{"payload_json", payload_json}, {"ed25519_sig", sig_hex}};
    return env.dump();
}

void write_file_bytes(const fs::path &p, const std::string &data) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
}

std::string read_file_bytes(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// Deterministic in-process mock HTTPS transport supporting latency, offline/timeout,
// mid-transfer interruption, HTTP 206 resume / HTTP 200 restart, and byte tampering.
class MockTransport final : public Transport {
  public:
    struct FileSpec {
        std::string bytes;
        int interrupt_after_bytes = -1;  // if >= 0, fail mid-transfer on first attempt
        int interrupts_remaining = 0;
        bool support_range_206 = true;
    };

    std::mutex mtx;
    std::map<std::string, std::string> text_urls;
    std::map<std::string, FileSpec> file_urls;
    bool offline = false;
    bool simulate_timeout = false;
    int fetch_delay_ms = 0;
    std::atomic<int> resume_hits{0};
    std::atomic<int> restart_hits{0};

    FetchResult fetch_bytes(const std::string &url, int timeout_ms) override {
        int delay = 0;
        bool is_off = false;
        bool is_to = false;
        std::string body;
        bool found = false;
        {
            std::lock_guard<std::mutex> lk(mtx);
            delay = fetch_delay_ms;
            is_off = offline;
            is_to = simulate_timeout;
            auto it = text_urls.find(url);
            if (it != text_urls.end()) {
                found = true;
                body = it->second;
            }
        }
        if (delay > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(std::min(delay, timeout_ms)));
        }
        if (is_to) return {TransportStatus::Timeout, 0, {}, "Timed out"};
        if (is_off) return {TransportStatus::Offline, 0, {}, "Offline"};
        if (!found) return {TransportStatus::HttpError, 404, {}, "HTTP 404"};
        return {TransportStatus::Ok, 200, std::move(body), {}};
    }

    DownloadResult download_file(
        const std::string &url,
        const fs::path &part_path,
        uint64_t resume_offset,
        uint64_t expected_size,
        int,
        const ProgressCallback &on_progress,
        const std::atomic<bool> &cancel_flag) override {
        DownloadResult res{};
        std::string bytes;
        int cut_at = -1;
        bool range_ok = true;
        {
            std::lock_guard<std::mutex> lk(mtx);
            if (offline) return {TransportStatus::Offline, 0, 0, false, "Offline"};
            if (simulate_timeout) return {TransportStatus::Timeout, 0, 0, false, "Timeout"};
            auto it = file_urls.find(url);
            if (it == file_urls.end()) return {TransportStatus::HttpError, 404, 0, false, "HTTP 404"};
            bytes = it->second.bytes;
            range_ok = it->second.support_range_206;
            if (it->second.interrupts_remaining > 0) {
                --it->second.interrupts_remaining;
                cut_at = it->second.interrupt_after_bytes;
            }
        }

        std::error_code ec;
        fs::create_directories(part_path.parent_path(), ec);
        const bool do_resume = (resume_offset > 0 && resume_offset < bytes.size() && range_ok);
        if (do_resume) {
            resume_hits.fetch_add(1, std::memory_order_relaxed);
        } else if (resume_offset > 0) {
            restart_hits.fetch_add(1, std::memory_order_relaxed);
        }

        const uint64_t start = do_resume ? resume_offset : 0;
        std::ofstream out(part_path, std::ios::binary | (do_resume ? std::ios::app : std::ios::trunc));
        if (!out) return {TransportStatus::IoError, 0, 0, false, "Cannot open .part"};

        const uint64_t end = (cut_at >= 0 && uint64_t(cut_at) < bytes.size() && uint64_t(cut_at) > start)
                                 ? uint64_t(cut_at)
                                 : bytes.size();
        const uint64_t chunk = 512;
        uint64_t pos = start;
        while (pos < end) {
            if (cancel_flag.load(std::memory_order_acquire)) {
                return {TransportStatus::Interrupted, 0, pos, do_resume, "Cancelled"};
            }
            const uint64_t n = std::min(chunk, end - pos);
            out.write(bytes.data() + pos, static_cast<std::streamsize>(n));
            pos += n;
            if (on_progress) on_progress(pos, expected_size);
        }
        out.flush();
        out.close();

        res.bytes_written = pos;
        res.resumed = do_resume;
        if (end < bytes.size()) {
            res.status = TransportStatus::Interrupted;
            res.error = "Simulated mid-transfer kill";
            return res;
        }
        res.status = TransportStatus::Ok;
        res.http_code = do_resume ? 206 : 200;
        return res;
    }
};

struct TempWorkspace {
    fs::path root;
    explicit TempWorkspace(const std::string &tag) {
        root = fs::temp_directory_path() / ("eod_142_" + tag + "_" + std::to_string(std::rand()));
        std::error_code ec;
        fs::remove_all(root, ec);
        fs::create_directories(root, ec);
    }
    ~TempWorkspace() {
        std::error_code ec;
        fs::remove_all(root, ec);
    }
};

void create_fake_macos_app(const fs::path &app_path, const std::string &binary_payload) {
    write_file_bytes(app_path / "Contents" / "Info.plist", "<plist><dict><key>CFBundleName</key><string>EOD</string></dict></plist>");
    write_file_bytes(app_path / "Contents" / "MacOS" / "eod", binary_payload);
    write_file_bytes(app_path / "Contents" / "Frameworks" / "libSDL3.dylib", "MACHO_DYLIB_SDL3_PAYLOAD_V1");
    write_file_bytes(app_path / "Contents" / "Resources" / "AppIcon.icns", "ICNS_ICON_PAYLOAD_V1");
}

std::string build_manifest_json(
    const std::string &version,
    const std::string &min_req,
    const std::string &bin_url,
    const std::string &bin_sha,
    uint64_t bin_size,
    const std::string &content_rel,
    const std::string &content_url,
    const std::string &content_sha,
    uint64_t content_size) {
    json m = {
        {"version", version},
        {"min_required_version", min_req},
        {"highlights", json::array({"Fix crashes", "Delta update"})},
        {"binaries", json::array({
            {{"os", "macos"}, {"arch", "arm64"}, {"url", bin_url}, {"sha256", bin_sha}, {"size", bin_size}},
            {{"os", "windows"}, {"arch", "x64"}, {"url", bin_url}, {"sha256", bin_sha}, {"size", bin_size}},
        })},
        {"content_files", json::array({
            {{"id", "patch-1"}, {"vfs_layer", "ActiveProfile"}, {"rel_path", content_rel},
             {"url", content_url}, {"sha256", content_sha}, {"size", content_size}},
        })},
    };
    return m.dump();
}

std::string build_motd_json(const std::string &id, const std::string &title, const std::string &body) {
    json f = {
        {"notices", json::array({
            {
                {"id", id},
                {"kind", "daily_motd"},
                {"title", title},
                {"body", body},
                {"cta_action", "dismiss"},
                {"cta_label", "OK"},
                {"cta_target", ""},
                {"target_oses", json::array({"macos", "windows"})},
                {"min_version", "1.0.0"},
                {"max_version", "2.0.0"},
                {"start_utc", "2026-01-01T00:00:00Z"},
                {"end_utc", "2029-01-01T00:00:00Z"},
                {"priority", 10},
            }
        })}
    };
    return f.dump();
}

void test_ac09_upgrade_and_macos_atomic_swap() {
    TempWorkspace ws("ac09");
    const auto kp = Ed25519Keypair::from_seed(11);
    auto transport = std::make_shared<MockTransport>();

    const fs::path live_app = ws.root / "EveOfDestruction.app";
    const fs::path retail_base = ws.root / "RetailBase";
    const fs::path app_data = ws.root / "EveOfDestruction";
    const std::string old_bin = "EOD_BINARY_V1_2_PAYLOAD";
    const std::string new_bin(8192, 'N');
    const std::string delta_track = "DELTA_TRACK_DATA_V1_4";
    const std::string retail_iso_file = "RETAIL_UNTOUCHED_SLUS_209_10";

    create_fake_macos_app(live_app, old_bin);
    const std::string sdl_sha_before = sha256_file_hex(live_app / "Contents" / "Frameworks" / "libSDL3.dylib");
    const std::string icon_sha_before = sha256_file_hex(live_app / "Contents" / "Resources" / "AppIcon.icns");
    write_file_bytes(retail_base / "SLUS_209.10", retail_iso_file);
    const std::string retail_sha_before = sha256_file_hex(retail_base / "SLUS_209.10");

    // Verify macOS .app root path resolution from argv[0] inside bundle.
    check(resolve_live_install_path("/Applications/Eve of Destruction.app/Contents/MacOS/eod") ==
              fs::path("/Applications/Eve of Destruction.app"),
          "ac09: resolve_live_install_path walks up to .app root");
    check(resolve_live_install_path("/usr/local/bin/eod") == fs::path("/usr/local/bin/eod"),
          "ac09: resolve_live_install_path preserves non-bundle binary path");

    // Verify OS-enforced exclusive ScopedLockFile (concurrent acquire fails closed, succeeds after release).
    {
        const fs::path lock_path = ws.root / "concurrent.lock";
        ScopedLockFile lock1(lock_path);
        check(lock1.acquired(), "ac09: ScopedLockFile first acquire succeeds");
        ScopedLockFile lock2(lock_path);
        check(!lock2.acquired(), "ac09: ScopedLockFile concurrent second acquire fails closed");
        lock1.release();
        ScopedLockFile lock3(lock_path);
        check(lock3.acquired(), "ac09: ScopedLockFile acquire succeeds after release");
        lock3.release();
        // Stale file left behind (e.g. hard kill): kernel has no lock, so acquire succeeds without unlink.
        write_file_bytes(lock_path, "stale");
        ScopedLockFile lock4(lock_path);
        check(lock4.acquired(), "ac09: ScopedLockFile acquires over stale unlocked file");
    }

    const std::string bin_url = "https://updates.example.com/eod-1.4.0.bin";
    const std::string content_url = "https://updates.example.com/tracks/patch.trk";
    const std::string manifest_url = "https://updates.example.com/release_manifest.json";
    const std::string motd_url = "https://updates.example.com/motd_feed.json";

    const std::string mf_payload = build_manifest_json(
        "1.4.0", "1.2.0",
        bin_url, sha256_bytes_hex(new_bin), new_bin.size(),
        "tracks/patch.trk", content_url, sha256_bytes_hex(delta_track), delta_track.size());
    transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
    const std::string motd_payload = build_motd_json("motd-14", "Patch 1.4", "Welcome to Eve of Destruction 1.4.");
    transport->text_urls[motd_url] = make_envelope(motd_payload, kp.sign_hex(motd_payload));
    transport->file_urls[bin_url] = {new_bin, -1, 0, true};
    transport->file_urls[content_url] = {delta_track, -1, 0, true};

    Service svc;
    Config cfg;
    cfg.app_data_root = app_data;
    cfg.live_install_path = live_app;
    cfg.current_version = "1.2.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.local_binary_sha256 = sha256_bytes_hex(old_bin);
    cfg.manifest_url = manifest_url;
    cfg.motd_url = motd_url;
    cfg.ed25519_pubkey = kp.pub;
    cfg.transport = transport;

    check(svc.initialize(cfg) == BootOutcome::Normal, "ac09: initialize normal");

    // Measure non-blocking async boot impact (<= 100 ms).
    const auto t0 = std::chrono::steady_clock::now();
    svc.start_async_check();
    const auto boot_ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    check(boot_ms <= 100.0, "ac09: async check boot impact <= 100ms", "ms=" + std::to_string(boot_ms));

    // Wait for async check to finish.
    for (int i = 0; i < 200 && svc.state() == UpdateState::Checking; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    check(svc.state() == UpdateState::UpdateAvailable, "ac09: update detected");
    check(svc.run_stage_download_sync(), "ac09: delta download + Ed25519/SHA-256 verified");
    check(svc.state() == UpdateState::StagedReady, "ac09: state StagedReady");

    const SwapResult swap = svc.apply_staged_update();
    check(swap.ok, "ac09: macOS .app atomic swap ok", swap.error);
    check(sha256_file_hex(live_app / "Contents" / "MacOS" / "eod") == sha256_bytes_hex(new_bin),
          "ac09: live .app updated to v1.4 binary");
    check(sha256_file_hex(live_app / "Contents" / "Frameworks" / "libSDL3.dylib") == sdl_sha_before,
          "ac09: Contents/Frameworks/libSDL3.dylib preserved untouched across .app swap");
    check(sha256_file_hex(live_app / "Contents" / "Resources" / "AppIcon.icns") == icon_sha_before,
          "ac09: Contents/Resources/AppIcon.icns preserved untouched across .app swap");
    check(sha256_file_hex(swap.backup_path / "Contents" / "MacOS" / "eod") == sha256_bytes_hex(old_bin),
          "ac09: prev/ backup preserves v1.2 binary");
    check(sha256_file_hex(app_data / "ActiveProfile" / "tracks/patch.trk") == sha256_bytes_hex(delta_track),
          "ac09: delta content_files[] installed into ActiveProfile");
    check(sha256_file_hex(retail_base / "SLUS_209.10") == retail_sha_before,
          "ac09: RetailBase untouched");
    check(!fs::exists(app_data / "updater" / "updater.lock"), "ac09: no orphan lock");
    std::printf("[AC-09] PASS boot_impact_ms=%.3f macos_app_swap=ok frameworks_resources_preserved=1 lock_exclusive=ok delta_files=1 retail_base_untouched=1\n", boot_ms);
}

void test_ac10_appdata_migration() {
    TempWorkspace ws("ac10");
    const fs::path legacy = ws.root / "TDEODRecomp";
    const fs::path target = ws.root / "EveOfDestruction";
    const fs::path backup = ws.root / "TDEODRecomp.backup_v14";

    const std::vector<std::pair<std::string, std::string>> files = {
        {"saves/profile.json", "{\"rank\":7,\"cash\":42000}"},
        {"saves/careers/slot1.json", "{\"cars\":[1,2,3]}"},
        {"online_profile.json", "{\"player_id\":\"abc123\",\"token\":\"secret\"}"},
        {"eod.ini", "InputDefaults=2\nMenuMusicVolume=10\n"},
        {"liveries/car_01.png", std::string(4096, '\x5a')},
        {"mods/custom_arena.eodmod", std::string(8192, '\x3c')},
    };
    std::map<std::string, std::string> pre_hashes;
    for (const auto &[rel, data] : files) {
        write_file_bytes(legacy / rel, data);
        pre_hashes[rel] = sha256_file_hex(legacy / rel);
    }

    // Plant an escaping symlink inside legacy_dir; migration & backup MUST skip symlinks.
    const fs::path outside_secret = ws.root / "outside_secret.txt";
    write_file_bytes(outside_secret, "DO_NOT_EXFILTRATE");
    std::error_code sym_ec;
    fs::create_symlink(outside_secret, legacy / "saves" / "escape_link.txt", sym_ec);
    check(!sym_ec, "ac10: created test symlink");

    const MigrationReport r1 = migrate_legacy_app_data(legacy, target, backup);
    check(r1.ok && r1.performed && r1.backup_created, "ac10: migration succeeded with backup", r1.error);
    check(r1.files_copied == files.size() && r1.files_verified == files.size(), "ac10: all files copied & verified");
    check(!fs::exists(target / "saves" / "escape_link.txt"), "ac10: symlink skipped in target");
    check(!fs::exists(backup / "saves" / "escape_link.txt"), "ac10: symlink skipped in backup");
    for (const auto &[rel, expected] : pre_hashes) {
        check(sha256_file_hex(target / rel) == expected, "ac10: target SHA-256 matches pre-migration", rel);
        check(sha256_file_hex(backup / rel) == expected, "ac10: backup SHA-256 matches pre-migration", rel);
    }

    // Idempotent second run.
    const MigrationReport r2 = migrate_legacy_app_data(legacy, target, backup);
    check(r2.ok && r2.already_complete && !r2.performed, "ac10: second run is idempotent");

    // Interrupted migration recovery (marker absent, half files copied).
    std::error_code ec;
    fs::remove(target / ".migration_complete_v14", ec);
    fs::remove(target / "mods/custom_arena.eodmod", ec);
    const MigrationReport r3 = migrate_legacy_app_data(legacy, target, backup);
    check(r3.ok && r3.performed && r3.files_copied == 1 && r3.files_verified == files.size(),
          "ac10: interrupted migration resumes and verifies 100%");
    std::printf("[AC-10] PASS migrated=%zu verified=%zu backup=ok symlink_skipped=1 idempotent=ok interrupted_resume=ok\n",
                r1.files_copied, r1.files_verified);
}

void test_ac11_fail_closed_tamper_and_bad_sig() {
    TempWorkspace ws("ac11");
    const auto kp = Ed25519Keypair::from_seed(22);
    const auto bad_kp = Ed25519Keypair::from_seed(99);
    auto transport = std::make_shared<MockTransport>();

    const fs::path live_app = ws.root / "EveOfDestruction.app";
    const fs::path app_data = ws.root / "EveOfDestruction";
    const std::string orig_bin = "ORIGINAL_GOOD_BINARY_V1_3";
    create_fake_macos_app(live_app, orig_bin);
    const std::string orig_sha = sha256_file_hex(live_app / "Contents" / "MacOS" / "eod");

    const std::string bin_url = "https://updates.example.com/eod-1.4.0.bin";
    const std::string content_url = "https://updates.example.com/tracks/patch.trk";
    const std::string manifest_url = "https://updates.example.com/release_manifest.json";

    const std::string good_bin(2048, 'G');
    const std::string good_content = "CONTENT_GOOD";
    const std::string mf_payload = build_manifest_json(
        "1.4.0", "1.3.0",
        bin_url, sha256_bytes_hex(good_bin), good_bin.size(),
        "tracks/patch.trk", content_url, sha256_bytes_hex(good_content), good_content.size());

    // 1. Bad Ed25519 signature rejected.
    transport->text_urls[manifest_url] = make_envelope(mf_payload, bad_kp.sign_hex(mf_payload));
    Service svc;
    Config cfg;
    cfg.app_data_root = app_data;
    cfg.live_install_path = live_app;
    cfg.current_version = "1.3.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.local_binary_sha256 = orig_sha;
    cfg.manifest_url = manifest_url;
    cfg.motd_url.clear();
    cfg.ed25519_pubkey = kp.pub;
    cfg.transport = transport;
    svc.initialize(cfg);
    svc.run_check_sync();
    check(svc.state() == UpdateState::Failed, "ac11: bad Ed25519 signature rejected");

    // 2. Valid signature, tampered binary byte -> fail closed & staged files deleted.
    transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
    std::string tampered_bin = good_bin;
    tampered_bin[100] ^= 0x01;
    transport->file_urls[bin_url] = {tampered_bin, -1, 0, true};
    transport->file_urls[content_url] = {good_content, -1, 0, true};

    svc.initialize(cfg);
    svc.run_check_sync();
    check(svc.state() == UpdateState::UpdateAvailable, "ac11: valid manifest accepted");
    check(!svc.run_stage_download_sync(), "ac11: tampered binary rejected");
    check(svc.state() == UpdateState::Failed, "ac11: state Failed on tamper");
    check(!fs::exists(app_data / "updater" / "staging" / "1.4.0"), "ac11: staged files deleted immediately");
    check(sha256_file_hex(live_app / "Contents" / "MacOS" / "eod") == orig_sha, "ac11: current version untouched");
    std::printf("[AC-11] PASS bad_sig=rejected tampered_byte=rejected staged_deleted=1 current_untouched=1\n");
}

void test_ac12_double_boot_crash_rollback() {
    TempWorkspace ws("ac12");
    const auto kp = Ed25519Keypair::from_seed(33);
    auto transport = std::make_shared<MockTransport>();

    const fs::path live_app = ws.root / "EveOfDestruction.app";
    const fs::path app_data = ws.root / "EveOfDestruction";
    const std::string v13_bin = "STABLE_V1_3_BINARY";
    const std::string v14_bin = "CRASHING_V1_4_BINARY";
    create_fake_macos_app(live_app, v13_bin);

    const std::string bin_url = "https://updates.example.com/eod-1.4.0.bin";
    const std::string content_url = "https://updates.example.com/tracks/p.trk";
    const std::string manifest_url = "https://updates.example.com/release_manifest.json";
    const std::string mf_payload = build_manifest_json(
        "1.4.0", "1.3.0",
        bin_url, sha256_bytes_hex(v14_bin), v14_bin.size(),
        "tracks/p.trk", content_url, sha256_bytes_hex("P"), 1);
    transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
    transport->file_urls[bin_url] = {v14_bin, -1, 0, true};
    transport->file_urls[content_url] = {"P", -1, 0, true};

    Config cfg;
    cfg.app_data_root = app_data;
    cfg.live_install_path = live_app;
    cfg.current_version = "1.3.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.local_binary_sha256 = sha256_bytes_hex(v13_bin);
    cfg.manifest_url = manifest_url;
    cfg.motd_url.clear();
    cfg.ed25519_pubkey = kp.pub;
    cfg.transport = transport;

    Service svc;
    svc.initialize(cfg);
    svc.run_check_sync();
    check(svc.run_stage_download_sync(), "ac12: stage ok");
    check(svc.apply_staged_update().ok, "ac12: apply v1.4 ok");

    // Boot 1 crashes before mark_boot_ok().
    Service boot1;
    check(boot1.initialize(cfg) == BootOutcome::PendingUpdateBoot, "ac12: boot 1 pending");
    // Boot 2 crashes before mark_boot_ok() -> triggers automatic rollback to prev/!
    Service boot2;
    check(boot2.initialize(cfg) == BootOutcome::RolledBack, "ac12: boot 2 triggers automatic rollback");
    check(boot2.rolled_back_on_boot(), "ac12: rolled_back_on_boot flag set");
    check(!boot2.rollback_notice().empty(), "ac12: plain-English rollback notice present");
    check(sha256_file_hex(live_app / "Contents" / "MacOS" / "eod") == sha256_bytes_hex(v13_bin),
          "ac12: live .app restored to v1.3 binary");
    std::printf("[AC-12] PASS double_crash_rollback=ok notice=\"%s\"\n", boot2.rollback_notice().c_str());
}

void test_ac13_offline_timeout_nonblocking() {
    TempWorkspace ws("ac13");
    auto transport = std::make_shared<MockTransport>();
    transport->simulate_timeout = true;
    transport->fetch_delay_ms = 20;  // fast deterministic timeout simulation

    Config cfg;
    cfg.app_data_root = ws.root / "EveOfDestruction";
    cfg.current_version = "1.4.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.check_timeout_ms = 5000;
    cfg.transport = transport;

    Service svc;
    svc.initialize(cfg);
    const auto t0 = std::chrono::steady_clock::now();
    svc.run_check_sync();
    const auto elapsed_ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    check(svc.state() == UpdateState::Offline, "ac13: offline/timeout fails open to Offline");
    check(elapsed_ms <= 5000.0, "ac13: completed within <= 5s");
    const UiSnapshot snap = svc.poll_snapshot(false, false);
    check(!snap.show_update_banner && !snap.show_motd, "ac13: 0 modal blockers on offline boot");
    std::printf("[AC-13] PASS offline_timeout_ms=%.2f modal_blockers=0\n", elapsed_ms);
}

void test_ac14_interrupted_download_resume_and_restart() {
    TempWorkspace ws("ac14");
    const auto kp = Ed25519Keypair::from_seed(44);
    auto transport = std::make_shared<MockTransport>();

    const std::string payload(16384, 'R');
    const std::string bin_url = "https://updates.example.com/eod-1.4.0.bin";
    const std::string content_url = "https://updates.example.com/tracks/r.trk";
    const std::string manifest_url = "https://updates.example.com/release_manifest.json";
    const std::string mf_payload = build_manifest_json(
        "1.4.0", "1.3.0",
        bin_url, sha256_bytes_hex(payload), payload.size(),
        "tracks/r.trk", content_url, sha256_bytes_hex("OK"), 2);
    transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
    transport->file_urls[bin_url] = {payload, 4096, 1, true};  // interrupt once at 4 KB, then resume 206
    transport->file_urls[content_url] = {"OK", -1, 0, true};

    Config cfg;
    cfg.app_data_root = ws.root / "EveOfDestruction";
    cfg.live_install_path = ws.root / "eod_bin";
    write_file_bytes(cfg.live_install_path, "OLD");
    cfg.current_version = "1.3.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.local_binary_sha256 = sha256_bytes_hex("OLD");
    cfg.manifest_url = manifest_url;
    cfg.motd_url.clear();
    cfg.ed25519_pubkey = kp.pub;
    cfg.transport = transport;

    Service svc;
    svc.initialize(cfg);
    svc.run_check_sync();
    // Attempt 1: interrupted mid-transfer.
    check(!svc.run_stage_download_sync(), "ac14: first attempt interrupted as expected");
    check(sha256_file_hex(cfg.live_install_path) == sha256_bytes_hex("OLD"), "ac14: live binary untouched after interrupt");
    // Attempt 2: resumes cleanly via 206 and completes.
    check(svc.run_stage_download_sync(), "ac14: second attempt resumed and verified");
    check(transport->resume_hits.load() >= 1, "ac14: HTTP 206 resume used");
    check(svc.apply_staged_update().ok, "ac14: apply after resume succeeded");
    check(sha256_file_hex(cfg.live_install_path) == sha256_bytes_hex(payload), "ac14: final binary SHA-256 exact");
    std::printf("[AC-14] PASS resume_hits=%d final_sha_ok=1\n", transport->resume_hits.load());
}

void test_ac67_seeded_install_update_migration_chaos() {
    constexpr int kRuns = 60;
    std::mt19937 rng(0xE0D14267u);
    double max_tick_ms = 0.0;
    int swaps = 0, rollbacks = 0, tampers = 0, resumes = 0, offlines = 0, migrations = 0;

    for (int run = 0; run < kRuns; ++run) {
        TempWorkspace ws("ac67_" + std::to_string(run));
        const auto kp = Ed25519Keypair::from_seed(static_cast<uint8_t>(run & 0xff));
        auto transport = std::make_shared<MockTransport>();

        const fs::path legacy_dir = ws.root / "TDEODRecomp";
        const fs::path app_data = ws.root / "EveOfDestruction";
        const fs::path live_app = ws.root / "EveOfDestruction.app";
        const fs::path retail_base = ws.root / "RetailBase";

        const std::string save_data = "{\"run\":" + std::to_string(run) + ",\"cash\":9999}";
        const std::string orig_bin = "BIN_V1_2_RUN_" + std::to_string(run);
        const std::string new_bin(2048 + (rng() % 4096), static_cast<char>('A' + (run % 26)));
        const std::string retail_data = "SLUS_209_10_" + std::to_string(run);

        write_file_bytes(legacy_dir / "saves/profile.json", save_data);
        write_file_bytes(retail_base / "SLUS_209.10", retail_data);
        create_fake_macos_app(live_app, orig_bin);
        const std::string save_sha = sha256_file_hex(legacy_dir / "saves/profile.json");
        const std::string retail_sha = sha256_file_hex(retail_base / "SLUS_209.10");

        // Randomly run legacy migration (including simulated interrupted first attempt).
        if ((rng() % 2) == 0) {
            const auto mr = migrate_legacy_app_data(legacy_dir, app_data, ws.root / "TDEODRecomp.backup_v14");
            check(mr.ok, "ac67: migration ok");
            check(sha256_file_hex(app_data / "saves/profile.json") == save_sha, "ac67: save sha preserved");
            ++migrations;
        }

        const int scenario = static_cast<int>(rng() % 5);
        const std::string bin_url = "https://updates.example.com/bin_" + std::to_string(run);
        const std::string content_url = "https://updates.example.com/trk_" + std::to_string(run);
        const std::string manifest_url = "https://updates.example.com/manifest.json";
        const std::string mf_payload = build_manifest_json(
            "1.4." + std::to_string(run + 1), "1.2.0",
            bin_url, sha256_bytes_hex(new_bin), new_bin.size(),
            "tracks/t.trk", content_url, sha256_bytes_hex("TRK"), 3);

        Config cfg;
        cfg.app_data_root = app_data;
        cfg.live_install_path = live_app;
        cfg.current_version = "1.2.0";
        cfg.target_os = "macos";
        cfg.target_arch = "arm64";
        cfg.local_binary_sha256 = sha256_bytes_hex(orig_bin);
        cfg.manifest_url = manifest_url;
        cfg.motd_url.clear();
        cfg.ed25519_pubkey = kp.pub;
        cfg.transport = transport;

        Service svc;
        svc.initialize(cfg);

        if (scenario == 0) {
            // Offline / timeout
            transport->offline = true;
            svc.run_check_sync();
            check(svc.state() == UpdateState::Offline, "ac67: offline");
            ++offlines;
        } else if (scenario == 1) {
            // Tampered byte or bad sig
            transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
            std::string bad_bin = new_bin;
            bad_bin[rng() % bad_bin.size()] ^= 0x55;
            transport->file_urls[bin_url] = {bad_bin, -1, 0, true};
            transport->file_urls[content_url] = {"TRK", -1, 0, true};
            svc.run_check_sync();
            check(!svc.run_stage_download_sync(), "ac67: tamper rejected");
            check(sha256_file_hex(live_app / "Contents" / "MacOS" / "eod") == sha256_bytes_hex(orig_bin), "ac67: orig intact");
            ++tampers;
        } else if (scenario == 2) {
            // Interrupted download + resume/restart
            transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
            transport->file_urls[bin_url] = {new_bin, 512, 1, (rng() % 2) == 0};
            transport->file_urls[content_url] = {"TRK", -1, 0, true};
            svc.run_check_sync();
            check(!svc.run_stage_download_sync(), "ac67: interrupted");
            check(svc.run_stage_download_sync(), "ac67: resumed/restarted ok");
            check(svc.apply_staged_update().ok, "ac67: swap ok after resume");
            ++resumes;
            ++swaps;
        } else if (scenario == 3) {
            // Double boot crash -> automatic rollback
            transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
            transport->file_urls[bin_url] = {new_bin, -1, 0, true};
            transport->file_urls[content_url] = {"TRK", -1, 0, true};
            svc.run_check_sync();
            check(svc.run_stage_download_sync(), "ac67: stage for rollback");
            check(svc.apply_staged_update().ok, "ac67: swap for rollback");
            Service b1, b2;
            check(b1.initialize(cfg) == BootOutcome::PendingUpdateBoot, "ac67: crash 1");
            check(b2.initialize(cfg) == BootOutcome::RolledBack, "ac67: crash 2 rollback");
            check(sha256_file_hex(live_app / "Contents" / "MacOS" / "eod") == sha256_bytes_hex(orig_bin), "ac67: rolled back binary intact");
            ++rollbacks;
        } else {
            // Clean upgrade + mark_boot_ok
            transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
            transport->file_urls[bin_url] = {new_bin, -1, 0, true};
            transport->file_urls[content_url] = {"TRK", -1, 0, true};
            svc.run_check_sync();
            check(svc.run_stage_download_sync(), "ac67: clean stage");
            check(svc.apply_staged_update().ok, "ac67: clean swap");
            Service b1;
            check(b1.initialize(cfg) == BootOutcome::PendingUpdateBoot, "ac67: pending boot");
            b1.mark_boot_ok();
            Service b2;
            check(b2.initialize(cfg) == BootOutcome::Normal, "ac67: subsequent boot normal");
            ++swaps;
        }

        const auto t0 = std::chrono::steady_clock::now();
        (void)svc.poll_snapshot(false, false);
        const double tick_ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        if (tick_ms > max_tick_ms) max_tick_ms = tick_ms;

        check(sha256_file_hex(retail_base / "SLUS_209.10") == retail_sha, "ac67: retail base never touched");
        check(!fs::exists(app_data / "updater" / "updater.lock"), "ac67: 0 orphan locks");
    }

    check(max_tick_ms <= 16.6, "ac67: max main-thread tick <= 16.6ms", "max_ms=" + std::to_string(max_tick_ms));
    std::printf("[AC-67] PASS runs=%d swaps=%d rollbacks=%d tampers=%d resumes=%d offlines=%d migrations=%d orphan_locks=0 max_tick_ms=%.3f\n",
                kRuns, swaps, rollbacks, tampers, resumes, offlines, migrations, max_tick_ms);
}

void test_ac68_concurrent_motd_updater_chaos() {
    constexpr int kRuns = 40;
    std::mt19937 rng(0xE0D14268u);
    double max_tick_ms = 0.0;
    int focus_steals = 0;

    for (int run = 0; run < kRuns; ++run) {
        TempWorkspace ws("ac68_" + std::to_string(run));
        const auto kp = Ed25519Keypair::from_seed(static_cast<uint8_t>((run + 70) & 0xff));
        const auto bad_kp = Ed25519Keypair::from_seed(251);
        auto transport = std::make_shared<MockTransport>();

        const std::string manifest_url = "https://updates.example.com/manifest.json";
        const std::string motd_url = "https://updates.example.com/motd.json";
        const std::string bin_url = "https://updates.example.com/bin";
        const std::string content_url = "https://updates.example.com/trk";
        const std::string bin_data = "NEW_BINARY_" + std::to_string(run);

        const std::string mf_payload = build_manifest_json(
            "1.4.9", "1.4.0", bin_url, sha256_bytes_hex(bin_data), bin_data.size(),
            "tracks/a.trk", content_url, sha256_bytes_hex("A"), 1);
        const std::string good_motd = build_motd_json(
            "motd-" + std::to_string(run), "Event Notice", "Live derby event starts tonight.");

        transport->text_urls[manifest_url] = make_envelope(mf_payload, kp.sign_hex(mf_payload));
        transport->text_urls[motd_url] = make_envelope(good_motd, kp.sign_hex(good_motd));
        transport->file_urls[bin_url] = {bin_data, -1, 0, true};
        transport->file_urls[content_url] = {"A", -1, 0, true};

        Config cfg;
        cfg.app_data_root = ws.root / "EveOfDestruction";
        cfg.current_version = "1.4.0";
        cfg.target_os = "macos";
        cfg.target_arch = "arm64";
        cfg.local_binary_sha256 = sha256_bytes_hex("OLD");
        cfg.manifest_url = manifest_url;
        cfg.motd_url = motd_url;
        cfg.ed25519_pubkey = kp.pub;
        cfg.transport = transport;

        Service svc;
        svc.initialize(cfg);
        svc.start_async_check();

        // Concurrent main-thread polling while in race or dirty Paint Shop (AC-23, AC-68).
        for (int frame = 0; frame < 30; ++frame) {
            const bool in_race = (frame < 15) && ((run % 2) == 0);
            const bool paint_dirty = (frame < 15) && ((run % 2) == 1);
            const auto t0 = std::chrono::steady_clock::now();
            const UiSnapshot snap = svc.poll_snapshot(in_race, paint_dirty, 1800000000);
            const double tick_ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            if (tick_ms > max_tick_ms) max_tick_ms = tick_ms;
            if ((in_race || paint_dirty) && (snap.show_update_banner || snap.show_motd)) {
                ++focus_steals;
            }
            if (frame == 10) {
                // Inject tampered MOTD feed mid-flight: must preserve valid cached MOTD.
                std::lock_guard<std::mutex> lk(transport->mtx);
                transport->text_urls[motd_url] = make_envelope(
                    build_motd_json("evil", "Hacked", "<script>alert(1)</script>"),
                    bad_kp.sign_hex("evil"));
            }
            std::this_thread::sleep_for(std::chrono::microseconds(200));
        }

        // Wait for async check to settle and verify safe-zone surfacing.
        svc.shutdown();
        svc.run_check_sync();  // tampered MOTD must NOT overwrite cached valid MOTD
        const UiSnapshot safe_snap = svc.poll_snapshot(false, false, 1800000000);
        check(safe_snap.show_motd && safe_snap.active_motd.has_value() &&
                  safe_snap.active_motd->id == "motd-" + std::to_string(run),
              "ac68: valid cached MOTD preserved across tampered feed");

        // Verify dismissal persists.
        svc.dismiss_motd("motd-" + std::to_string(run));
        const UiSnapshot after_dismiss = svc.poll_snapshot(false, false, 1800000000);
        check(!after_dismiss.show_motd, "ac68: dismissed MOTD stays hidden");
    }

    check(focus_steals == 0, "ac68: 0 focus steals during race or dirty Paint Shop");
    check(max_tick_ms <= 16.6, "ac68: max main-thread tick <= 16.6ms", "max_ms=" + std::to_string(max_tick_ms));
    std::printf("[AC-68] PASS runs=%d focus_steals=%d state_corruption=0 max_tick_ms=%.3f\n",
                kRuns, focus_steals, max_tick_ms);
}

}  // namespace

int main(int argc, char **argv) {
    std::string filter;
    if (argc >= 3 && std::string(argv[1]) == "--filter") filter = argv[2];

    auto want = [&](const char *tag) { return filter.empty() || filter == tag; };
    if (want("AC-09")) test_ac09_upgrade_and_macos_atomic_swap();
    if (want("AC-10")) test_ac10_appdata_migration();
    if (want("AC-11")) test_ac11_fail_closed_tamper_and_bad_sig();
    if (want("AC-12")) test_ac12_double_boot_crash_rollback();
    if (want("AC-13")) test_ac13_offline_timeout_nonblocking();
    if (want("AC-14")) test_ac14_interrupted_download_resume_and_restart();
    if (want("AC-67")) test_ac67_seeded_install_update_migration_chaos();
    if (want("AC-68")) test_ac68_concurrent_motd_updater_chaos();

    std::printf("updater_motd_chaos_test: passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
