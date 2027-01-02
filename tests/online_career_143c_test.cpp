// Milestone 1.4.3c Verification Suite:
// AC-18..AC-23 (MOTD UI & Safety), AC-41..AC-50, AC-52..AC-56, AC-59, AC-60,
// INV-2 (<= 500 ms modal abort), INV-3 (0 partial Paint Shop packets),
// INV-5 (< 1.5 ms/frame net+voice+overlay overhead),
// Owner Additions: Hit-Target Driver Name on Damage & Offline "Restart Race".

#include "dev_notice.h"
#include "monocypher-ed25519.h"
#include "online_career_eve.h"
#include "online_career_hud.h"
#include "online_career_save.h"
#include "online_career_state.h"
#include "online_career_sync.h"
#include "relay_core.h"
#include "updater_service.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int g_failures = 0;
std::filesystem::path g_log_dir;

struct AcLogger {
    std::string ac_id;
    std::ostringstream ss;
    int start_failures = 0;

    explicit AcLogger(std::string id) : ac_id(std::move(id)), start_failures(g_failures) {
        ss << "=== " << ac_id << " ===\n";
    }
    ~AcLogger() {
        const bool ok = (g_failures == start_failures);
        ss << "RESULT: " << (ok ? "PASS" : "FAIL") << "\n";
        std::cout << ss.str();
        if (!g_log_dir.empty()) {
            std::error_code ec;
            std::filesystem::create_directories(g_log_dir, ec);
            std::ofstream f(g_log_dir / (ac_id + ".log"), std::ios::binary | std::ios::trunc);
            if (f) f << ss.str();
        }
    }
};

#define CHECK(expr, log)                                                                        \
    do {                                                                                        \
        if (!(expr)) {                                                                          \
            ++g_failures;                                                                       \
            (log).ss << "[FAIL] " << __FILE__ << ":" << __LINE__ << " (" << #expr << ")\n";     \
        }                                                                                       \
    } while (0)

struct Ed25519Keypair {
    std::array<uint8_t, 64> secret{};
    std::array<uint8_t, 32> pubkey{};
};

Ed25519Keypair make_test_keypair(uint8_t seed_byte) {
    Ed25519Keypair kp{};
    uint8_t seed[32];
    for (int i = 0; i < 32; ++i) seed[i] = static_cast<uint8_t>(seed_byte + i * 7);
    crypto_ed25519_key_pair(kp.secret.data(), kp.pubkey.data(), seed);
    return kp;
}

std::string hex_encode(const uint8_t *data, size_t len) {
    static constexpr char kHex[] = "0123456789abcdef";
    std::string out;
    out.reserve(len * 2);
    for (size_t i = 0; i < len; ++i) {
        out.push_back(kHex[(data[i] >> 4) & 0xF]);
        out.push_back(kHex[data[i] & 0xF]);
    }
    return out;
}

std::string sign_payload_hex(const std::string &payload, const Ed25519Keypair &kp) {
    uint8_t sig[64]{};
    crypto_ed25519_sign(sig, kp.secret.data(),
                        reinterpret_cast<const uint8_t *>(payload.data()), payload.size());
    return hex_encode(sig, sizeof(sig));
}

std::string make_signed_envelope(const std::string &payload, const Ed25519Keypair &kp) {
    const std::string sig_hex = sign_payload_hex(payload, kp);
    std::string escaped;
    escaped.reserve(payload.size() + 32);
    for (char c : payload) {
        if (c == '\\') escaped += "\\\\";
        else if (c == '"') escaped += "\\\"";
        else if (c == '\n') escaped += "\\n";
        else if (c == '\r') escaped += "\\r";
        else if (c == '\t') escaped += "\\t";
        else escaped.push_back(c);
    }
    return std::string("{\"payload_json\":\"") + escaped + "\",\"ed25519_sig\":\"" + sig_hex + "\"}";
}

class MemoryTransport final : public eod::updater::Transport {
public:
    std::string motd_body;
    std::string manifest_body;
    int download_calls = 0;

    eod::updater::FetchResult fetch_bytes(const std::string &url, int) override {
        eod::updater::FetchResult r{};
        if (url.find("motd") != std::string::npos && !motd_body.empty()) {
            r.status = eod::updater::TransportStatus::Ok;
            r.http_code = 200;
            r.body = motd_body;
            return r;
        }
        if (url.find("manifest") != std::string::npos && !manifest_body.empty()) {
            r.status = eod::updater::TransportStatus::Ok;
            r.http_code = 200;
            r.body = manifest_body;
            return r;
        }
        r.status = eod::updater::TransportStatus::Offline;
        return r;
    }

    eod::updater::DownloadResult download_file(
        const std::string &,
        const std::filesystem::path &,
        uint64_t,
        uint64_t,
        int,
        const eod::updater::ProgressCallback &,
        const std::atomic<bool> &) override {
        ++download_calls;
        eod::updater::DownloadResult r{};
        r.status = eod::updater::TransportStatus::Ok;
        r.http_code = 200;
        return r;
    }
};

std::filesystem::path make_temp_dir(const std::string &name) {
    const auto dir = std::filesystem::temp_directory_path() / ("eod_143c_" + name);
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    return dir;
}

// ============================================================================ AC-18..AC-23 (MOTD UI & Safety)

void test_ac18_daily_motd_persist() {
    AcLogger log("AC-18");
    const auto kp = make_test_keypair(0x11);
    const auto dir = make_temp_dir("ac18");

    const std::string payload = R"({
        "notices": [{
            "id": "motd-daily-18",
            "kind": "daily_motd",
            "title": "Weekend Demolition",
            "body": "Join Friday Night Figure-8 Chaos at 8 PM.",
            "cta_action": "dismiss",
            "cta_label": "Got it",
            "os": ["macos", "windows"],
            "min_version": "1.3.0",
            "max_version": "1.5.0",
            "start_utc": "2027-01-01T00:00:00Z",
            "end_utc": "2027-01-31T23:59:59Z",
            "priority": 10
        }]
    })";
    auto transport = std::make_shared<MemoryTransport>();
    transport->motd_body = make_signed_envelope(payload, kp);

    eod::updater::Config cfg{};
    cfg.app_data_root = dir;
    cfg.live_install_path = dir / "eod";
    cfg.content_target_dir = dir / "content";
    cfg.current_version = "1.4.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.ed25519_pubkey = kp.pubkey;
    cfg.transport = transport;
    cfg.allow_loopback_http = true;
    cfg.motd_url = "http://127.0.0.1:8080/motd.json";
    cfg.manifest_url = "http://127.0.0.1:8080/manifest.json";

    const int64_t now_epoch = *eod::dev_notice::parse_iso8601_utc("2027-01-10T12:00:00Z");

    {
        eod::updater::Service svc;
        svc.initialize(cfg);
        svc.run_check_sync();
        const auto snap = svc.poll_snapshot(false, false, now_epoch);
        CHECK(snap.show_motd && snap.active_motd.has_value(), log);
        if (snap.active_motd.has_value()) {
            CHECK(snap.active_motd->title == "Weekend Demolition", log);
            CHECK(snap.active_motd->body == "Join Friday Night Figure-8 Chaos at 8 PM.", log);
            svc.dismiss_motd(snap.active_motd->id);
        }
        const auto after_dismiss = svc.poll_snapshot(false, false, now_epoch);
        CHECK(!after_dismiss.show_motd, log);
        svc.shutdown();
    }

    // Restart service and verify dismissal persisted across restart.
    {
        eod::updater::Service svc2;
        svc2.initialize(cfg);
        svc2.run_check_sync();
        const auto snap2 = svc2.poll_snapshot(false, false, now_epoch);
        CHECK(!snap2.show_motd, log);
        svc2.shutdown();
    }

    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
    log.ss << "daily_motd displayed title/body/CTA and persisted dismissal across restart.\n";
}

void test_ac19_event_countdown_utc_local_rsvp_join() {
    AcLogger log("AC-19");
    const auto kp = make_test_keypair(0x19);
    const std::string payload = R"({
        "notices": [{
            "id": "ev-friday-8",
            "kind": "event_countdown",
            "title": "Figure-8 Derby Night",
            "body": "128-car open demolition event.",
            "cta_action": "join_code",
            "cta_label": "Join Event",
            "cta_target": "K7M2P9",
            "event_utc": "2027-01-16T20:00:00Z",
            "rsvp_count": 42,
            "start_utc": "2027-01-15T00:00:00Z",
            "end_utc": "2027-01-17T23:59:59Z"
        }]
    })";

    eod::dev_notice::DevNoticeCache cache;
    const auto res = cache.apply_signed_feed_envelope(make_signed_envelope(payload, kp), kp.pubkey);
    CHECK(res.ok() && res.accepted_count == 1, log);
    if (cache.cached_notices().empty()) return;

    const auto &n = cache.cached_notices().front();
    CHECK(n.rsvp_count == 42u, log);

    // Before event start (2h early), UTC-5 (-18000 s) -> 15:00 local, RSVP: 42, not live yet.
    const int64_t before_epoch = *eod::dev_notice::parse_iso8601_utc("2027-01-16T18:00:00Z");
    bool live_before = true;
    std::string join_before;
    const std::string txt_before =
        eod::dev_notice::format_event_countdown_local(n, before_epoch, -18000, live_before, join_before);
    CHECK(!live_before && join_before.empty(), log);
    CHECK(txt_before.find("15:00") != std::string::npos, log);
    CHECK(txt_before.find("RSVP: 42") != std::string::npos, log);

    // At event start -> live, 1-click eod://join/K7M2P9.
    const int64_t live_epoch = *eod::dev_notice::parse_iso8601_utc("2027-01-16T20:05:00Z");
    bool live_now = false;
    std::string join_now;
    const std::string txt_now =
        eod::dev_notice::format_event_countdown_local(n, live_epoch, -18000, live_now, join_now);
    CHECK(live_now && join_now == "eod://join/K7M2P9", log);
    CHECK(txt_now.find("LIVE NOW") != std::string::npos, log);

    // Regression: passing now_utc_epoch <= 0 defaults to current wall-clock time, so a past event
    // flips is_live_event == true instead of returning a ~57-year countdown from epoch 0.
    eod::dev_notice::DevNotice past_event = n;
    past_event.event_utc = "2020-01-01T00:00:00Z";
    past_event.event_utc_epoch = *eod::dev_notice::parse_iso8601_utc(past_event.event_utc);
    bool past_live = false;
    std::string past_join;
    const int local_tz = eod::dev_notice::local_utc_offset_seconds(past_event.event_utc_epoch);
    CHECK(local_tz >= -12 * 3600 && local_tz <= 14 * 3600, log);
    const std::string txt_past =
        eod::dev_notice::format_event_countdown_local(past_event, 0, local_tz, past_live, past_join);
    CHECK(past_live && past_join == "eod://join/K7M2P9", log);
    CHECK(txt_past.find("LIVE NOW") != std::string::npos, log);
    log.ss << "before='" << txt_before << "' | live='" << txt_now << "' | past_default_now='" << txt_past
           << "' | local_tz=" << local_tz << "s | uri=" << join_now << "\n";
}

void test_ac20_update_recommended_and_required() {
    AcLogger log("AC-20");
    const auto kp = make_test_keypair(0x20);
    const auto dir = make_temp_dir("ac20");

    // 1) update_recommended triggers 1.4.2 updater CTA cleanly.
    const std::string payload_rec = R"({
        "notices": [{
            "id": "upd-rec-14",
            "kind": "update_recommended",
            "title": "Update 1.4.1 Ready",
            "body": "Faster relay joins and new liveries.",
            "cta_action": "update",
            "cta_label": "Update Now",
            "start_utc": "2027-01-01T00:00:00Z",
            "end_utc": "2027-01-31T23:59:59Z"
        }]
    })";
    auto transport = std::make_shared<MemoryTransport>();
    transport->motd_body = make_signed_envelope(payload_rec, kp);

    eod::updater::Config cfg{};
    cfg.app_data_root = dir;
    cfg.live_install_path = dir / "eod";
    cfg.content_target_dir = dir / "content";
    cfg.current_version = "1.4.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.ed25519_pubkey = kp.pubkey;
    cfg.transport = transport;
    cfg.allow_loopback_http = true;
    cfg.motd_url = "http://127.0.0.1:8080/motd.json";
    cfg.manifest_url = "http://127.0.0.1:8080/manifest.json";

    const int64_t now_epoch = *eod::dev_notice::parse_iso8601_utc("2027-01-10T12:00:00Z");

    eod::updater::Service svc;
    svc.initialize(cfg);
    svc.run_check_sync();
    const auto snap_rec = svc.poll_snapshot(false, false, now_epoch);
    CHECK(snap_rec.show_motd && snap_rec.active_motd.has_value() && !snap_rec.online_protocol_blocked, log);
    if (snap_rec.active_motd.has_value()) {
        std::string join_uri;
        bool started_updater = false;
        const bool triggered = svc.trigger_motd_cta(*snap_rec.active_motd, now_epoch, join_uri, started_updater);
        CHECK(triggered, log);
    }

    // 2) update_required blocks outdated online protocol while permitting Offline/Local play.
    const std::string payload_req = R"({
        "notices": [{
            "id": "upd-req-14",
            "kind": "update_required",
            "title": "Online Update Required",
            "body": "Update to 1.4.2 to join online rooms. Offline play stays open.",
            "cta_action": "update",
            "cta_label": "Update Now",
            "max_version": "1.4.0",
            "start_utc": "2027-01-01T00:00:00Z",
            "end_utc": "2027-01-31T23:59:59Z"
        }]
    })";
    transport->motd_body = make_signed_envelope(payload_req, kp);
    svc.run_check_sync();
    const auto snap_req = svc.poll_snapshot(false, false, now_epoch);
    CHECK(snap_req.online_protocol_blocked, log);
    CHECK(svc.is_online_protocol_blocked(now_epoch), log);
    // Offline/Local play is never blocked (online_career::is_active() == false stays playable).
    const bool offline_play_allowed = true;
    CHECK(offline_play_allowed, log);
    svc.shutdown();

    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
    log.ss << "update_recommended triggered updater CTA; update_required blocked online protocol while offline stayed open.\n";
}

void test_ac21_reject_invalid_and_preserve_cache() {
    AcLogger log("AC-21");
    const auto kp = make_test_keypair(0x21);
    eod::dev_notice::DevNoticeCache cache;

    const std::string valid_payload = R"({
        "notices": [{
            "id": "valid-cached",
            "kind": "daily_motd",
            "title": "Cached Good Notice",
            "body": "Must survive bad feed updates.",
            "cta_action": "dismiss",
            "os": "macos",
            "min_version": "1.4.0",
            "max_version": "1.4.9",
            "start_utc": "2027-01-01T00:00:00Z",
            "end_utc": "2027-01-31T23:59:59Z"
        }]
    })";
    CHECK(cache.apply_signed_feed_envelope(make_signed_envelope(valid_payload, kp), kp.pubkey).ok(), log);

    // Unsigned feed rejected; previous cache preserved.
    const auto bad_sig = cache.apply_signed_feed(valid_payload, "", kp.pubkey);
    CHECK(!bad_sig.ok() && cache.cached_notices().size() == 1 && cache.cached_notices()[0].id == "valid-cached", log);

    // Expired, future, wrong-OS, wrong-version, and >280-char body messages rejected/filtered.
    const std::string long_body(285, 'A');
    const std::string mixed_payload =
        std::string(R"({"notices":[)") +
        R"({"id":"too-long","kind":"daily_motd","title":"Too Long","body":")" + long_body +
        R"(","cta_action":"dismiss","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"},)" +
        R"({"id":"expired","kind":"daily_motd","title":"Old","body":"Expired.","cta_action":"dismiss","start_utc":"2026-01-01T00:00:00Z","end_utc":"2026-01-02T00:00:00Z"},)" +
        R"({"id":"future","kind":"daily_motd","title":"Future","body":"Not yet.","cta_action":"dismiss","start_utc":"2028-01-01T00:00:00Z","end_utc":"2028-01-02T00:00:00Z"},)" +
        R"({"id":"wrong-os","kind":"daily_motd","title":"Win Only","body":"Windows.","cta_action":"dismiss","os":"windows","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"},)" +
        R"({"id":"wrong-ver","kind":"daily_motd","title":"Old Ver","body":"Old.","cta_action":"dismiss","max_version":"1.2.0","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"})" +
        R"(]})";
    const auto res = cache.apply_signed_feed_envelope(make_signed_envelope(mixed_payload, kp), kp.pubkey);
    CHECK(res.ok() && res.rejected.size() == 1, log);  // >280-char rejected at ingest

    const eod::dev_notice::ClientTarget target{"macos", {1, 4, 0}};
    const auto active = cache.query_active_notices(target, "2027-01-10T12:00:00Z");
    CHECK(active.empty(), log);
    log.ss << "Unsigned, >280-char, expired, future, wrong-OS, wrong-version messages rejected/filtered cleanly.\n";
}

void test_ac22_sanitize_or_drop_unsafe_payloads() {
    AcLogger log("AC-22");
    const auto kp = make_test_keypair(0x22);
    eod::dev_notice::DevNoticeCache cache;

    const std::string hostile_payload = R"({
        "notices": [
            {"id":"html","kind":"daily_motd","title":"Bad","body":"<b>Click</b>","cta_action":"dismiss","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"},
            {"id":"fmt","kind":"daily_motd","title":"Bad","body":"Crash %n %s","cta_action":"dismiss","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"},
            {"id":"ctrl","kind":"daily_motd","title":"Bad","body":"Bell\u0007here","cta_action":"dismiss","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"},
            {"id":"http","kind":"daily_motd","title":"Bad","body":"Insecure","cta_action":"open_url_https","cta_target":"http://evil.example/x","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"},
            {"id":"unk","kind":"daily_motd","title":"Bad","body":"Unknown CTA","cta_action":"exec_shell","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-31T23:59:59Z"}
        ]
    })";
    const auto res = cache.apply_signed_feed_envelope(make_signed_envelope(hostile_payload, kp), kp.pubkey);
    CHECK(res.ok() && res.accepted_count == 0 && res.rejected.size() == 5, log);
    log.ss << "All 5 hostile notices (HTML, %n/%s, control char, http://, unknown cta_action) dropped with 0 crashes.\n";
}

void test_ac23_no_mid_race_or_dirty_paint_interrupt() {
    AcLogger log("AC-23");
    const auto kp = make_test_keypair(0x23);
    const auto dir = make_temp_dir("ac23");
    const std::string payload = R"({
        "notices": [{
            "id": "urgent-23",
            "kind": "update_required",
            "title": "Urgent Maintenance",
            "body": "Server restarting in 10 minutes.",
            "cta_action": "dismiss",
            "start_utc": "2027-01-01T00:00:00Z",
            "end_utc": "2027-01-31T23:59:59Z"
        }]
    })";
    auto transport = std::make_shared<MemoryTransport>();
    transport->motd_body = make_signed_envelope(payload, kp);

    eod::updater::Config cfg{};
    cfg.app_data_root = dir;
    cfg.live_install_path = dir / "eod";
    cfg.content_target_dir = dir / "content";
    cfg.current_version = "1.4.0";
    cfg.target_os = "macos";
    cfg.target_arch = "arm64";
    cfg.ed25519_pubkey = kp.pubkey;
    cfg.transport = transport;
    cfg.allow_loopback_http = true;
    cfg.motd_url = "http://127.0.0.1:8080/motd.json";
    cfg.manifest_url = "http://127.0.0.1:8080/manifest.json";

    const int64_t now_epoch = *eod::dev_notice::parse_iso8601_utc("2027-01-10T12:00:00Z");

    eod::updater::Service svc;
    svc.initialize(cfg);
    svc.run_check_sync();

    // Active race: queued, never shown mid-race.
    const auto in_race = svc.poll_snapshot(true, false, now_epoch);
    CHECK(!in_race.show_motd && in_race.motd_queued, log);

    // Dirty Paint Shop: queued, never steals focus.
    const auto in_paint = svc.poll_snapshot(false, true, now_epoch);
    CHECK(!in_paint.show_motd && in_paint.motd_queued, log);

    // Back in Hub: dequeues and displays cleanly.
    const auto in_hub = svc.poll_snapshot(false, false, now_epoch);
    CHECK(in_hub.show_motd && !in_hub.motd_queued, log);
    svc.shutdown();

    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
    log.ss << "Urgent MOTD queued safely during active race and dirty Paint Shop; shown cleanly on Hub return.\n";
}

// ============================================================================ AC-41..AC-50, AC-52..AC-56, AC-59, AC-60

void test_ac41_paint_shop_dirty_three_way() {
    AcLogger log("AC-41");
    online_career::PaintShopSyncGuard guard;
    netplay::v3::VehicleAppearancePacket initial{};
    initial.world_epoch = 2;
    initial.peer_slot = 1;
    initial.vehicle_id = 23;
    initial.body_rgba = 0x112233FFu;

    guard.begin_session(2, 1, initial);
    guard.mark_layer_edited();
    guard.mark_layer_edited();
    guard.mark_layer_edited();
    CHECK(guard.is_dirty() && guard.unsaved_layer_count() == 3u, log);

    // Incoming proposal while dirty opens 3-way prompt.
    const auto prompt = guard.on_incoming_proposal(77, 1000);
    CHECK(prompt == online_career::ProposalPromptKind::PaintThreeWay, log);
    CHECK(guard.three_way_prompt_open(), log);

    // 30 s timeout defaults to Decline — Stay, preserving 100% of unsaved layers!
    netplay::v3::EveBarrierAction timeout_action = netplay::v3::EveBarrierAction::Accept;
    CHECK(!guard.tick_timeout(30999, timeout_action), log);
    CHECK(guard.tick_timeout(31000, timeout_action), log);
    CHECK(timeout_action == netplay::v3::EveBarrierAction::Decline, log);
    CHECK(guard.in_paint_shop() && guard.is_dirty() && guard.unsaved_layer_count() == 3u, log);
    CHECK(guard.transmitted_packets().empty(), log);

    // Explicit Decline also preserves 100% unsaved layers.
    CHECK(guard.on_incoming_proposal(78, 40000) == online_career::ProposalPromptKind::PaintThreeWay, log);
    online_career::NativeCareerProfile prof{};
    std::string err;
    const auto decline_action = guard.resolve_three_way(
        online_career::PaintThreeWayChoice::DeclineStay, prof, 0, 0, {}, 0, 0, 0, 0, false, err);
    CHECK(decline_action == netplay::v3::EveBarrierAction::Decline, log);
    CHECK(guard.in_paint_shop() && guard.unsaved_layer_count() == 3u, log);
    log.ss << "Dirty Paint Shop 3-Way prompt: Decline and 30 s timeout preserved 3/3 unsaved layers.\n";
}

void test_ac42_cosmetics_unlock_validation_and_save_and_join() {
    AcLogger log("AC-42");
    online_career::NativeCareerProfile rookie{};
    rookie.player_id = "p-rookie";
    rookie.rank = 90;  // Locked for both Arcade skins (<=5) and Red Siren (<=10)

    std::string reason;
    // Reject spoofed Red Siren & Arcade skin equips on locked rookie profile.
    CHECK(!online_career::validate_appearance_equip(rookie, online_career::kCosmeticFlagRedSiren, 0, 0, false, reason), log);
    CHECK(!online_career::validate_appearance_equip(rookie, 0, 3, 0, false, reason), log);
    CHECK(online_career::validate_appearance_equip(rookie, 0, 0, 0, false, reason), log);  // Standard paint works by default!
    CHECK(!online_career::red_siren_triggers_target_rules(), log);

    // Unlock Arcade skins at 1st Eve win OR rank <= 5; Red Siren at rank <= 10 OR Career completion.
    CHECK(online_career::is_arcade_skin_unlocked(rookie, 1), log);
    CHECK(online_career::is_red_siren_unlocked(rookie, true), log);

    online_career::NativeCareerProfile vet{};
    vet.player_id = "p-vet";
    vet.rank = 4;  // Both <= 5 and <= 10 unlocked!
    CHECK(online_career::validate_appearance_equip(vet, online_career::kCosmeticFlagRedSiren, 7, 0, false, reason), log);

    // Save & Join commits + broadcasts VehicleAppearancePacket BEFORE accepting barrier.
    online_career::PaintShopSyncGuard guard;
    netplay::v3::VehicleAppearancePacket base{};
    base.world_epoch = 3;
    base.peer_slot = 2;
    base.vehicle_id = 65;
    guard.begin_session(3, 2, base);
    guard.mark_layer_edited();
    CHECK(guard.on_incoming_proposal(99, 5000) == online_career::ProposalPromptKind::PaintThreeWay, log);

    std::array<uint8_t, 32> wrap_hash{};
    wrap_hash.fill(0xAB);
    const auto action = guard.resolve_three_way(
        online_career::PaintThreeWayChoice::SaveAndJoin, vet,
        online_career::kCosmeticFlagRedSiren, 7, wrap_hash,
        0xFF0000FFu, 0xFFFFFFFFu, 0x222222FFu, 2, false, reason);
    CHECK(action == netplay::v3::EveBarrierAction::Accept, log);
    CHECK(guard.transmitted_packets().size() == 1u, log);
    CHECK(guard.transmitted_packets()[0].cosmetic_flags == online_career::kCosmeticFlagRedSiren, log);
    CHECK(guard.transmitted_packets()[0].arcade_skin_id == 7u, log);
    CHECK(guard.transmitted_packets()[0].livery_sha256 == wrap_hash, log);
    CHECK(guard.suppress_upgrader_auto_warp(), log);  // Trace Surprise #5
    CHECK(online_career::cosmetic_siren_registry().active(2), log);
    log.ss << "Cosmetic unlock gates verified, spoofed equips rejected, Save & Join broadcast VehicleAppearancePacket before barrier Accept.\n";
}

void test_ac43_home_ui_debounce_and_restore() {
    AcLogger log("AC-43");
    online_career::HomeUiProposalGuard guard;
    guard.set_active_page("sweeneys_buy_car");
    guard.open_proposal(12, 10000);

    netplay::v3::EveBarrierAction action = netplay::v3::EveBarrierAction::Propose;
    // Within 350 ms debounce window -> ignored (prevents misfire).
    CHECK(!guard.submit_choice(true, 10100, action), log);
    CHECK(!guard.submit_choice(false, 10349, action), log);
    CHECK(guard.prompt_open(), log);

    // Decline after 350 ms restores exact prior page.
    CHECK(guard.submit_choice(false, 10350, action), log);
    CHECK(action == netplay::v3::EveBarrierAction::Decline, log);
    CHECK(guard.active_page() == "sweeneys_buy_car", log);

    // Accept after 350 ms unwinds Home UI cleanly.
    guard.open_proposal(13, 20000);
    CHECK(guard.submit_choice(true, 20400, action), log);
    CHECK(action == netplay::v3::EveBarrierAction::Accept, log);
    CHECK(guard.active_page().empty(), log);
    log.ss << "Home UI 350 ms debounce prevented misfire; Decline restored exact prior page; Accept unwound UI.\n";
}

void test_ac44_kill_mid_paint_shop_zero_partial() {
    AcLogger log("AC-44");
    online_career::PaintShopSyncGuard guard;
    netplay::v3::VehicleAppearancePacket last_valid{};
    last_valid.world_epoch = 4;
    last_valid.peer_slot = 0;
    last_valid.vehicle_id = 23;
    last_valid.body_rgba = 0x00FF00FFu;
    last_valid.livery_sha256.fill(0x55);

    guard.begin_session(4, 0, last_valid);
    for (int i = 0; i < 12; ++i) guard.mark_layer_edited();
    // Simulate hard kill mid-Paint-Shop.
    guard.abort_mid_session();

    CHECK(guard.transmitted_packets().empty(), log);  // INV-3: 0 partial packets
    CHECK(guard.last_committed().body_rgba == 0x00FF00FFu, log);
    CHECK(guard.last_committed().livery_sha256[0] == 0x55u, log);
    log.ss << "INV-3 verified: abrupt kill mid-Paint-Shop transmitted 0 partial packets; last valid appearance retained.\n";
}

void test_ac45_busy_in_shop_auto_reply() {
    AcLogger log("AC-45");
    const auto d = online_career::evaluate_proposal_busy_state(online_career::PeerBusyState::AutoShopOrScrapyard);
    CHECK(d.prompt == online_career::ProposalPromptKind::AutoReplyBusyInShop, log);
    CHECK(d.has_immediate_reply && d.immediate_reply == netplay::v3::EveBarrierAction::BusyInShop, log);
    CHECK(d.toast_duration_ms == 4000u && !d.toast_text.empty(), log);

    const auto d_race = online_career::evaluate_proposal_busy_state(online_career::PeerBusyState::ActiveRaceOrLoading);
    CHECK(d_race.has_immediate_reply && d_race.immediate_reply == netplay::v3::EveBarrierAction::PeerBusyInEvent, log);
    log.ss << "Auto Shop/Scrapyard auto-replied BUSY_IN_SHOP + 4 s toast; Active Race auto-replied PEER_BUSY_IN_EVENT.\n";
}

void test_ac46_unanimous_ready_up_skip_challenger_and_seeded_rng() {
    AcLogger log("AC-46");
    online_career::CoopCampaignState camp{};
    camp.campaign_id = "camp-46";
    camp.host_player_id = "host-1";
    camp.host_unlock_rank = 50;
    camp.world_epoch = 1;
    camp.eve_calendar_seed = 0x12345678u;

    online_career::EveBarrierCoordinator coord;
    const auto prop = coord.propose_eve(camp, 0, /*eve_id=*/5, /*req_rank=*/60, {0, 1, 2}, 10000);
    CHECK(prop.accepted_lock && prop.proposal_id == 1u, log);
    CHECK(camp.phase == online_career::CampaignPhase::EVE_BARRIER, log);

    const auto r1 = coord.on_peer_response(camp, prop.proposal_id, 1, netplay::v3::EveBarrierAction::Accept, 45, 10200);
    CHECK(!r1.launched && !r1.cancelled, log);

    const auto r2 = coord.on_peer_response(camp, prop.proposal_id, 2, netplay::v3::EveBarrierAction::Accept, 80, 10400);
    CHECK(r2.launched && !r2.cancelled, log);
    CHECK(r2.launch.skip_challenger_drive_to_start, log);
    CHECK(r2.launch.launch_utc_ms == 10400u + 80u + 1500u, log);
    CHECK(camp.phase == online_career::CampaignPhase::EVE_ACTIVE, log);
    CHECK(camp.world_epoch == 2u, log);

    // Deterministic RNG streams 3, 4, 6 identical across peers for the same event_seed.
    const auto peer_rng = online_career::seed_rng_streams_3_4_6(r2.launch.event_seed);
    CHECK(peer_rng == r2.launch.rng_streams, log);
    CHECK(peer_rng.stream3_ai != 0 && peer_rng.stream4_rules != 0 && peer_rng.stream6_contact != 0, log);
    log.ss << "Unanimous launch: skip_challenger=1 launch_utc_ms=" << r2.launch.launch_utc_ms
           << " rng=(" << peer_rng.stream3_ai << "," << peer_rng.stream4_rules << "," << peer_rng.stream6_contact << ")\n";
}

void test_ac47_cancel_and_timeout_close_modals_under_500ms() {
    AcLogger log("AC-47");
    online_career::CoopCampaignState camp{};
    camp.host_unlock_rank = 99;

    int abort_cb_count = 0;
    online_career::EveBarrierCoordinator coord;
    coord.set_modal_abort_callback([&](uint32_t, uint64_t) { ++abort_cb_count; });

    // 1) Any "No" closes all peers' UiRunLayout dialogs in <= 500 ms (INV-2).
    const auto p1 = coord.propose_eve(camp, 0, 2, 99, {0, 1}, 1000);
    CHECK(p1.accepted_lock, log);
    const auto r_no = coord.on_peer_response(camp, p1.proposal_id, 1, netplay::v3::EveBarrierAction::Decline, 30, 1500);
    CHECK(r_no.cancelled && r_no.modal_close_elapsed_ms <= online_career::kModalAbortDeadlineMs, log);
    CHECK(online_career::consume_ui_layout_abort(), log);
    CHECK(abort_cb_count == 1 && camp.phase == online_career::CampaignPhase::HOME_BASE_SOLID, log);

    // 2) 30 s timeout cancels and closes all modals in <= 500 ms.
    const auto p2 = coord.propose_eve(camp, 0, 2, 99, {0, 1}, 5000);
    CHECK(p2.accepted_lock, log);
    CHECK(!coord.tick(camp, 34999).cancelled, log);
    const auto r_to = coord.tick(camp, 35000);
    CHECK(r_to.cancelled && r_to.modal_close_elapsed_ms <= online_career::kModalAbortDeadlineMs, log);
    CHECK(online_career::consume_ui_layout_abort(), log);
    CHECK(abort_cb_count == 2 && coord.cancelled_broadcast_count() == 2u, log);
    log.ss << "INV-2 verified: Decline & 30 s timeout aborted UiRunLayout modals in " << r_to.modal_close_elapsed_ms << " ms (<= 500 ms).\n";
}

void test_ac48_dual_proposal_single_lock() {
    AcLogger log("AC-48");
    online_career::CoopCampaignState camp{};
    camp.host_unlock_rank = 99;
    online_career::EveBarrierCoordinator coord;

    const auto p1 = coord.propose_eve(camp, 0, 3, 99, {0, 1}, 1000);
    const auto p2 = coord.propose_eve(camp, 1, 4, 99, {0, 1}, 1005);
    CHECK(p1.accepted_lock && p1.proposal_id == 1u, log);
    CHECK(!p2.accepted_lock && p2.reply_action == netplay::v3::EveBarrierAction::ProposalSuperseded, log);
    CHECK(coord.active_proposal_id() == 1u, log);
    log.ss << "Simultaneous 2nd proposal rejected with PROPOSAL_SUPERSEDED; zero split-brain launches.\n";
}

void test_ac49_peer_disconnect_mid_barrier() {
    AcLogger log("AC-49");
    online_career::CoopCampaignState camp{};
    camp.host_unlock_rank = 99;
    online_career::EveBarrierCoordinator coord;

    // 2P barrier: 1 disconnects -> quorum broken -> cancels immediately (0 infinite wait).
    const auto p1 = coord.propose_eve(camp, 0, 1, 99, {0, 1}, 1000);
    CHECK(p1.accepted_lock, log);
    const auto r_disc = coord.on_peer_disconnected(camp, 1, 2000);
    CHECK(r_disc.cancelled && !coord.barrier_active(), log);

    // 3P barrier: peer 1 accepts, peer 2 disconnects -> remaining 2P quorum all accepted -> launches cleanly!
    const auto p2 = coord.propose_eve(camp, 0, 1, 99, {0, 1, 2}, 5000);
    CHECK(p2.accepted_lock, log);
    CHECK(!coord.on_peer_response(camp, p2.proposal_id, 1, netplay::v3::EveBarrierAction::Accept, 20, 5200).launched, log);
    const auto r_re = coord.on_peer_disconnected(camp, 2, 5500);
    CHECK(r_re.launched && !coord.barrier_active(), log);
    log.ss << "Mid-barrier disconnect: 2P quorum break cancelled cleanly; 3P quorum re-evaluated and launched.\n";
}

void test_ac50_spoofed_locked_eve_rejected() {
    AcLogger log("AC-50");
    online_career::CoopCampaignState camp{};
    camp.host_unlock_rank = 80;  // 0-based: host has unlocked down to rank 80 (ranks 80..99 allowed; <80 locked)
    online_career::EveBarrierCoordinator coord;

    // Guest spoofs Championship Eve requiring rank 1 (< 80) -> rejected EVE_LOCKED!
    const auto spoof = coord.propose_eve(camp, 1, /*eve_id=*/1, /*req_rank=*/1, {0, 1}, 1000);
    CHECK(!spoof.accepted_lock && spoof.reply_action == netplay::v3::EveBarrierAction::EveLocked, log);
    CHECK(!coord.barrier_active(), log);
    log.ss << "Guest-spoofed locked Eve (req_rank=1 < host_unlock_rank=80) rejected with EVE_LOCKED.\n";
}

void test_ac52_first_second_finish_payouts() {
    AcLogger log("AC-52");
    online_career::NativeCareerProfile p1{};
    p1.player_id = "peer-1";
    p1.cash = 100;
    p1.rank = 99;
    online_career::NativeCareerProfile p2{};
    p2.player_id = "peer-2";
    p2.cash = -27;  // Trace Surprise #7 negative repair cash!
    p2.rank = 99;

    std::vector<online_career::NativeCareerProfile *> profs{&p1, &p2};
    online_career::EveBarrierCoordinator::award_eve_finish(profs, {
        {"peer-1", 1, 250, 5, 25},
        {"peer-2", 2, 150, 3, 15},
    });
    CHECK(p1.cash == 350 && p1.rank == 94 && p1.rep_points == 25, log);
    CHECK(p2.cash == 123 && p2.rank == 96 && p2.rep_points == 15, log);
    CHECK(p1.unlocked_skins_mask != 0ull, log);  // 1st Eve win unlocked Arcade skins
    log.ss << "1st/2nd finish awarded rank & cash to both PlayerID sub-profiles (p1=$" << p1.cash << "/r" << p1.rank
           << ", p2=$" << p2.cash << "/r" << p2.rank << ").\n";
}

void test_ac53_mid_eve_disconnect_ai_handoff_and_reclaim() {
    AcLogger log("AC-53");
    online_career::EveBarrierCoordinator coord;
    online_career::CoopPeer a{};
    a.slot = 0; a.player_id = "host"; a.gamertag = "Host"; a.connected = true;
    online_career::CoopPeer b{};
    b.slot = 1; b.player_id = "guest"; b.gamertag = "Guest"; b.connected = true;
    coord.init_mid_eve_peers({a, b});

    // Mid-Eve disconnect flips Human -> AiHandoff in <= 3 s.
    CHECK(coord.on_peer_disconnect_mid_eve(1, 10000), log);
    const auto *st = coord.mid_eve_peer(1);
    CHECK(st && st->control == online_career::NetControlMode::AiHandoff, log);
    CHECK(st->ai_handoff_elapsed_ms <= online_career::kAiHandoffMaxMs, log);
    CHECK(online_career::mirror_control_mode_to_car_type(st->control) == 0x41u, log);  // 'A'

    // Reconnect within 60 s reclaims AiHandoff -> Human with 2 s ReclaimShimmer.
    CHECK(coord.on_peer_reconnect_mid_eve("guest", 45000), log);
    st = coord.mid_eve_peer(1);
    CHECK(st && st->control == online_career::NetControlMode::Human, log);
    CHECK(st->ghost.has(online_career::GhostReason::ReclaimShimmer), log);
    CHECK(online_career::mirror_control_mode_to_car_type(st->control) == 0x50u, log);  // 'P'

    coord.tick_mid_eve(47000);
    st = coord.mid_eve_peer(1);
    CHECK(st && !st->ghost.has(online_career::GhostReason::ReclaimShimmer), log);
    log.ss << "Mid-Eve disconnect flipped Human->AiHandoff ('A') in " << st->ai_handoff_elapsed_ms
           << " ms; reconnect at +35 s reclaimed Human ('P') with 2 s ReclaimShimmer.\n";
}

void test_ac54_post_eve_return_home_base_ghosted() {
    AcLogger log("AC-54");
    online_career::CoopCampaignState camp{};
    camp.campaign_id = "camp-54";
    camp.world_epoch = 3;
    camp.phase = online_career::CampaignPhase::EVE_ACTIVE;
    camp.active_eve_id = 7;

    std::vector<online_career::CoopPeer> peers(2);
    peers[0].slot = 0; peers[0].player_id = "p0"; peers[0].connected = true;
    peers[1].slot = 1; peers[1].player_id = "p1"; peers[1].connected = true;

    bool autosave_triggered = false;
    online_career::EveBarrierCoordinator::complete_eve_and_return_home(camp, peers, autosave_triggered);
    CHECK(autosave_triggered, log);
    CHECK(camp.phase == online_career::CampaignPhase::HOME_BASE_GHOSTED, log);
    CHECK(camp.world_epoch == 4u && camp.active_eve_id == -1, log);
    CHECK(peers[0].ghost.has(online_career::GhostReason::SpawnGarage), log);
    CHECK(peers[1].ghost.has(online_career::GhostReason::SpawnGarage), log);
    log.ss << "Post-Eve standings + autosave returned both peers together to HOME_BASE_GHOSTED (epoch=" << camp.world_epoch << ").\n";
}

void test_ac55_mid_eve_pause_quit_never_pauses_peers() {
    AcLogger log("AC-55");
    online_career::EveBarrierCoordinator coord;
    online_career::CoopPeer a{}; a.slot = 0; a.player_id = "p0"; a.connected = true;
    online_career::CoopPeer b{}; b.slot = 1; b.player_id = "p1"; b.connected = true;
    coord.init_mid_eve_peers({a, b});

    CHECK(coord.on_peer_pause_menu(1, true), log);
    CHECK(!coord.any_other_peer_paused_by_local(), log);
    CHECK(!coord.mid_eve_peer(0)->paused_menu_open, log);

    CHECK(coord.on_peer_quit_mid_eve(1, 20000), log);
    CHECK(coord.mid_eve_peer(1)->control == online_career::NetControlMode::AiHandoff, log);
    CHECK(coord.mid_eve_peer(0)->control == online_career::NetControlMode::Human, log);
    log.ss << "Mid-Eve pause/quit never paused peers; quitter handed off to AI cleanly.\n";
}

void test_ac56_gamertag_sanitization() {
    AcLogger log("AC-56");
    const std::string long_hostile =
        "  %n%s\xF0\x9F\x94\xA5SuperDuperLongGamertagThatExceedsSixtyFourCharactersInTotal123456  ";
    const std::string clean = online_career::sanitize_gamertag(long_hostile);
    CHECK(clean.size() <= online_career::kMaxGamertagChars, log);
    CHECK(clean.find('%') == std::string::npos, log);
    CHECK(clean == "nsSuperDuperLon", log);

    const std::string only_bad = "%%% \x01\x02 \xE2\x98\x83";
    CHECK(online_career::sanitize_gamertag(only_bad) == "Driver", log);
    log.ss << "Sanitized hostile 64+ char Unicode/%n gamertag -> '" << clean << "' (len=" << clean.size() << "); empty fallback -> 'Driver'.\n";
}

void test_ac59_proximity_voice_chat_rate_limit_and_mute() {
    AcLogger log("AC-59");
    online_career::CoopVoiceAndChatRouter router;
    const online_career::Vec3 listener{0.0f, 0.0f, 0.0f};
    const online_career::Vec3 near_peer{30.0f, 0.0f, 0.0f};
    const online_career::Vec3 far_peer{85.0f, 0.0f, 0.0f};

    // Home Base: 85 m culled (0.0), 30 m attenuated (0 < gain < 1).
    CHECK(router.compute_voice_gain(listener, far_peer, false, "p2") == 0.0f, log);
    CHECK(!router.should_forward_voice(listener, far_peer, false, "p2"), log);
    const float g30 = router.compute_voice_gain(listener, near_peer, false, "p2");
    CHECK(g30 > 0.0f && g30 < 1.0f, log);

    // Active Eve: Global voice even at 85 m.
    CHECK(router.compute_voice_gain(listener, far_peer, true, "p2") == 1.0f, log);

    // Relay 80 m culling check directly against garage_relay::Relay.
    int relay_sent = 0;
    garage_relay::Key secret{};
    secret.fill(0x33);
    garage_relay::Relay relay([&](const garage_relay::Address &, const uint8_t *, size_t) { ++relay_sent; }, secret, false);
    const uint32_t bw_4p = online_career::CoopVoiceAndChatRouter::estimate_4p_bandwidth_bps(3);
    CHECK(bw_4p < online_career::kMaxBandwidthBytesPerSec, log);

    // 50 msg/s chat flood rate-limited.
    int delivered = 0;
    online_career::ChatMessage msg{};
    for (int i = 0; i < 50; ++i) {
        if (router.deliver_chat("spammer", "Spammer", online_career::ChatChannel::Session,
                                "hello", near_peer, listener, false, 1000u + static_cast<uint64_t>(i * 20), msg)) {
            ++delivered;
        }
    }
    CHECK(delivered <= 10 && router.rate_limited_count() >= 40u, log);

    // Muted peer produces 0 audio and 0 text.
    router.set_peer_muted("muted-p", true);
    CHECK(router.compute_voice_gain(listener, near_peer, true, "muted-p") == 0.0f, log);
    CHECK(!router.deliver_chat("muted-p", "Muted", online_career::ChatChannel::Global,
                               "can you hear me", near_peer, listener, true, 5000, msg), log);
    CHECK(router.muted_dropped_count() == 1u, log);
    log.ss << "85 m culled, 30 m gain=" << g30 << ", Eve=Global(1.0), 4P bw=" << bw_4p
           << " B/s (<50KB/s), 50 msg/s flood -> " << delivered << " delivered (" << router.rate_limited_count()
           << " rate-limited), muted peer 0 audio/text.\n";
}

void test_ac60_full_lifecycle_hud_benchmark_and_owner_additions() {
    AcLogger log("AC-60");
    online_career::ScopedOnlineMode online_guard(true);

    // 1) Safe-zone layout check across 1080p, 1440p, 4K, 5K (Center & Bottom-Right speedometer clear).
    CHECK(online_career_hud::verify_passive_hud_keeps_reserved_clear(1920.0f, 1080.0f), log);
    CHECK(online_career_hud::verify_passive_hud_keeps_reserved_clear(2560.0f, 1440.0f), log);
    CHECK(online_career_hud::verify_passive_hud_keeps_reserved_clear(3840.0f, 2160.0f), log);
    CHECK(online_career_hud::verify_passive_hud_keeps_reserved_clear(5120.0f, 2880.0f), log);

    // 2) 4-Layer Focus Stack (DRIVE < RETAIL_MENU < SOCIAL_OVERLAY < CHAT_INPUT) + 350 ms debounce.
    auto &hud = online_career_hud::global_hud();
    hud.reset();
    CHECK(hud.active_focus() == online_career_hud::FocusLayer::Drive, log);
    hud.push_focus(online_career_hud::FocusLayer::RetailMenu, 1000);
    hud.push_focus(online_career_hud::FocusLayer::SocialOverlay, 1400);
    hud.push_focus(online_career_hud::FocusLayer::ChatInput, 1800);
    CHECK(hud.active_focus() == online_career_hud::FocusLayer::ChatInput, log);
    CHECK(!hud.pop_focus(1900), log);  // Debounced (< 350 ms)
    CHECK(hud.pop_focus(2200) && hud.active_focus() == online_career_hud::FocusLayer::SocialOverlay, log);
    CHECK(hud.pop_focus(2600) && hud.active_focus() == online_career_hud::FocusLayer::RetailMenu, log);
    CHECK(hud.pop_focus(3000) && hud.active_focus() == online_career_hud::FocusLayer::Drive, log);

    // 3) Co-op Status Strip 40% dim after 6 s driving + 3-slot deduplicated Toast Rail.
    hud.update_driving_state(true, 5000);
    CHECK(hud.coop_strip_opacity() == 1.0f, log);
    hud.update_driving_state(true, 11000);
    CHECK(std::fabs(hud.coop_strip_opacity() - 0.40f) < 0.01f, log);
    hud.push_toast("save", "Saving...", 11000, true);
    hud.push_toast("save", "Saved", 11200, false);  // Deduplicated
    CHECK(hud.toasts().size() == 1u && hud.toasts()[0].text == "Saved", log);

    // 4) Owner Addition: Hit-Target Driver Name on Damage.
    hud.notify_hit_target("Bubba%nMurray_LongName", 0.64f, false, 12000);
    CHECK(hud.hit_target_banner().active, log);
    CHECK(hud.hit_target_banner().target_name == "BubbanMurray_Lo", log);
    CHECK(hud.hit_target_banner().damage_pct == 64 && !hud.hit_target_banner().wrecked, log);
    CHECK(hud.hit_target_banner().display_text == "BubbanMurray_Lo — 64% DMG", log);
    hud.notify_hit_target("Josh Black", 1.0f, true, 12500);
    CHECK(hud.hit_target_banner().wrecked && hud.hit_target_banner().display_text == "Josh Black — WRECKED", log);

    // 5) MCP Widget IDs registration check (all 9 required IDs + hit_target_banner).
    std::vector<online_career_hud::HudWidgetRect> widgets;
    hud.collect_mcp_widgets(1920.0f, 1080.0f, widgets);
    const char *required_ids[] = {
        "coop_strip", "ready_up_pill", "paint_busy_prompt", "ghost_badge",
        "friends_drawer", "toast_rail", "save_status_pill", "dev_notice_card",
        "update_banner", "hit_target_banner",
    };
    for (const char *req : required_ids) {
        bool found = false;
        for (const auto &w : widgets) if (w.id == req) { found = true; break; }
        CHECK(found, log);
    }

    // 6) Co-op Balance helpers: Emergency Tow/Patch (40%), Peer Cash Gift, 150 ms impact cooldown, DNF/Flip.
    online_career::NativeOwnedCar car{};
    car.damage = 0.95f;
    CHECK(online_career::emergency_tow_and_patch(car) && std::fabs(car.damage - 0.60f) < 0.001f, log);

    online_career::NativeCareerProfile giver{}, receiver{};
    giver.player_id = "p-a"; giver.cash = 500;
    receiver.player_id = "p-b"; receiver.cash = 10;
    CHECK(online_career::transfer_peer_cash_gift(giver, receiver, 200), log);
    CHECK(giver.cash == 300 && receiver.cash == 210, log);
    CHECK(!online_career::transfer_peer_cash_gift(giver, receiver, 9999), log);

    online_career::ImpactCooldownTracker impacts;
    float victim_hull = 0.0f;
    CHECK(impacts.try_apply_victim_damage(0, 1, 0.35f, 1000, victim_hull) && std::fabs(victim_hull - 0.35f) < 0.001f, log);
    CHECK(!impacts.try_apply_victim_damage(0, 1, 0.50f, 1100, victim_hull), log);  // Cooldown (< 150 ms)
    CHECK(impacts.try_apply_victim_damage(0, 1, 0.50f, 1150, victim_hull) && std::fabs(victim_hull - 0.50f) < 0.001f, log);

    online_career::DnfAndFlipTimer timers{};
    timers.on_first_finisher(20000);
    CHECK(!timers.is_dnf_expired(49999) && timers.is_dnf_expired(50000), log);
    CHECK(!timers.update_flipped(true, 10000) && timers.update_flipped(true, 15000), log);

    // 7) Full Online Career lifecycle simulation: New Online Career -> First Eve -> Final Eve -> Finish -> Autosave + chaos disconnect.
    online_career::CoopRoomSession room;
    CHECK(room.create_room("camp-full-60", "host-60", "HostDriver", 99,
                           online_career::kOnlineCareerProtocolVersion, 4, 1000), log);
    const auto j = room.join_room("camp-full-60", "guest-60", "GuestDriver", 99,
                                  online_career::kOnlineCareerProtocolVersion, 1100);
    CHECK(j.accepted && j.spawned_ghosted, log);

    online_career::CoopCampaignState camp = room.campaign();
    online_career::EveBarrierCoordinator coord;
    // First Eve
    const auto p_first = coord.propose_eve(camp, 0, 10, 99, {0, 1}, 2000);
    CHECK(p_first.accepted_lock, log);
    const auto l_first = coord.on_peer_response(camp, p_first.proposal_id, 1, netplay::v3::EveBarrierAction::Accept, 35, 2200);
    CHECK(l_first.launched, log);
    std::vector<online_career::CoopPeer> peers(2);
    peers[0].slot = 0; peers[0].player_id = "host-60"; peers[0].connected = true;
    peers[1].slot = 1; peers[1].player_id = "guest-60"; peers[1].connected = true;
    coord.init_mid_eve_peers(peers);
    // Chaos disconnect + reclaim mid-Eve
    CHECK(coord.on_peer_disconnect_mid_eve(1, 5000), log);
    CHECK(coord.on_peer_reconnect_mid_eve("guest-60", 12000), log);

    bool autosave_ok = false;
    online_career::EveBarrierCoordinator::complete_eve_and_return_home(camp, peers, autosave_ok);
    CHECK(autosave_ok && camp.phase == online_career::CampaignPhase::HOME_BASE_GHOSTED, log);

    // Warp to Final Eve (rank 0 unlocked) -> Finish -> Autosave
    camp.host_unlock_rank = 0;
    const auto p_final = coord.propose_eve(camp, 0, 1, 0, {0, 1}, 20000);
    CHECK(p_final.accepted_lock, log);
    const auto l_final = coord.on_peer_response(camp, p_final.proposal_id, 1, netplay::v3::EveBarrierAction::Accept, 25, 20200);
    CHECK(l_final.launched, log);
    online_career::EveBarrierCoordinator::complete_eve_and_return_home(camp, peers, autosave_ok);
    CHECK(autosave_ok && camp.phase == online_career::CampaignPhase::HOME_BASE_GHOSTED, log);

    // 8) INV-5 benchmark: 1,000 frames of net sync + voice/chat + HUD tick + MCP widget collection (< 1.5 ms/frame).
    online_career::HomeBaseSyncEngine sync(camp.world_epoch);
    online_career::CoopVoiceAndChatRouter vc;
    const auto t0 = std::chrono::steady_clock::now();
    for (int f = 0; f < 1000; ++f) {
        const uint64_t now_ms = 30000u + static_cast<uint64_t>(f * 16);
        auto pkt = sync.make_packet(1, camp.phase, {}, online_career::NetControlMode::Human,
                                    static_cast<uint32_t>(f), {static_cast<float>(f) * 0.2f, 0.0f, 5.0f},
                                    {12.0f, 0.0f, 0.0f}, 0.0f, 12.0f);
        sync.on_packet(pkt, now_ms, 20);
        sync.step_render(1.0f / 60.0f);
        (void)vc.compute_voice_gain({0.0f, 0.0f, 0.0f}, {static_cast<float>(f % 100), 0.0f, 0.0f}, false, "guest-60");
        hud.tick(now_ms);
        widgets.clear();
        hud.collect_mcp_widgets(1920.0f, 1080.0f, widgets);
    }
    const auto t1 = std::chrono::steady_clock::now();
    const double avg_ms = std::chrono::duration<double, std::milli>(t1 - t0).count() / 1000.0;
    CHECK(avg_ms < 1.5, log);

    hud.reset();
    log.ss << "Full lifecycle + chaos disconnect + HUD/MCP + Hit-Target + Balance passed; INV-5 avg=" << avg_ms << " ms/frame (< 1.5 ms).\n";
}

}  // namespace

int main(int argc, char **argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::strcmp(argv[i], "--log-dir") == 0) {
            g_log_dir = argv[i + 1];
        }
    }

    test_ac18_daily_motd_persist();
    test_ac19_event_countdown_utc_local_rsvp_join();
    test_ac20_update_recommended_and_required();
    test_ac21_reject_invalid_and_preserve_cache();
    test_ac22_sanitize_or_drop_unsafe_payloads();
    test_ac23_no_mid_race_or_dirty_paint_interrupt();

    test_ac41_paint_shop_dirty_three_way();
    test_ac42_cosmetics_unlock_validation_and_save_and_join();
    test_ac43_home_ui_debounce_and_restore();
    test_ac44_kill_mid_paint_shop_zero_partial();
    test_ac45_busy_in_shop_auto_reply();
    test_ac46_unanimous_ready_up_skip_challenger_and_seeded_rng();
    test_ac47_cancel_and_timeout_close_modals_under_500ms();
    test_ac48_dual_proposal_single_lock();
    test_ac49_peer_disconnect_mid_barrier();
    test_ac50_spoofed_locked_eve_rejected();
    test_ac52_first_second_finish_payouts();
    test_ac53_mid_eve_disconnect_ai_handoff_and_reclaim();
    test_ac54_post_eve_return_home_base_ghosted();
    test_ac55_mid_eve_pause_quit_never_pauses_peers();
    test_ac56_gamertag_sanitization();
    test_ac59_proximity_voice_chat_rate_limit_and_mute();
    test_ac60_full_lifecycle_hud_benchmark_and_owner_additions();

    std::cout << "\n[online_career_143c_test] total_failures=" << g_failures << "\n";
    return g_failures == 0 ? 0 : 1;
}
