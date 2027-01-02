#include "dev_notice.h"
#include "update_manifest.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#if __has_include(<nlohmann/json.hpp>)
#include <nlohmann/json.hpp>
#else
#include "../tools/editor/third_party/nlohmann/json.hpp"
#endif

#if __has_include("monocypher-ed25519.h")
#include "monocypher-ed25519.h"
#else
#include "../third_party/monocypher/monocypher-ed25519.h"
#endif

namespace {

using json = nlohmann::json;
using namespace eod::update_manifest;
using namespace eod::dev_notice;

int g_passed = 0;
int g_failed = 0;

#define CHECK(cond, msg)                                                       \
    do {                                                                       \
        if (cond) {                                                            \
            ++g_passed;                                                        \
        } else {                                                               \
            ++g_failed;                                                        \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ << " ("      \
                      << (msg) << ")\n";                                       \
        }                                                                      \
    } while (0)

struct EphemeralKeypair {
    std::array<uint8_t, 64> secret{};
    std::array<uint8_t, 32> pub{};

    static EphemeralKeypair generate() {
        EphemeralKeypair kp;
        std::random_device rd;
        std::array<uint8_t, 32> seed{};
        for (auto &b : seed) {
            b = static_cast<uint8_t>(rd() & 0xFFu);
        }
        crypto_ed25519_key_pair(kp.secret.data(), kp.pub.data(), seed.data());
        return kp;
    }

    std::string sign_hex(std::string_view msg) const {
        std::array<uint8_t, 64> sig{};
        static const uint8_t kEmpty = 0;
        const uint8_t *ptr = msg.empty() ? &kEmpty : reinterpret_cast<const uint8_t *>(msg.data());
        crypto_ed25519_sign(sig.data(), secret.data(), ptr, msg.size());
        static constexpr char kHex[] = "0123456789abcdef";
        std::string out;
        out.reserve(128);
        for (uint8_t b : sig) {
            out.push_back(kHex[(b >> 4) & 0x0Fu]);
            out.push_back(kHex[b & 0x0Fu]);
        }
        return out;
    }

    std::string sign_b64(std::string_view msg) const {
        std::array<uint8_t, 64> sig{};
        static const uint8_t kEmpty = 0;
        const uint8_t *ptr = msg.empty() ? &kEmpty : reinterpret_cast<const uint8_t *>(msg.data());
        crypto_ed25519_sign(sig.data(), secret.data(), ptr, msg.size());
        static constexpr char kB64[] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        std::string out;
        out.reserve(88);
        for (size_t i = 0; i < 63; i += 3) {
            const uint32_t t = (static_cast<uint32_t>(sig[i]) << 16) |
                               (static_cast<uint32_t>(sig[i + 1]) << 8) |
                               static_cast<uint32_t>(sig[i + 2]);
            out.push_back(kB64[(t >> 18) & 0x3Fu]);
            out.push_back(kB64[(t >> 12) & 0x3Fu]);
            out.push_back(kB64[(t >> 6) & 0x3Fu]);
            out.push_back(kB64[t & 0x3Fu]);
        }
        const uint32_t last = static_cast<uint32_t>(sig[63]) << 16;
        out.push_back(kB64[(last >> 18) & 0x3Fu]);
        out.push_back(kB64[(last >> 12) & 0x3Fu]);
        out.push_back('=');
        out.push_back('=');
        return out;
    }
};

std::string make_envelope(const std::string &payload_json, const std::string &sig) {
    json env = {
        {"payload_json", payload_json},
        {"ed25519_sig", sig},
    };
    return env.dump();
}

std::string repeat_hex(char c) {
    return std::string(64, c);
}

std::string build_valid_manifest_json() {
    json j = {
        {"version", "1.4.2"},
        {"min_required_version", "1.4.0"},
        {"binaries",
         {
             {"linux-x64",
              {{"url", "https://releases.eod.example/v1.4.2/eod-linux-x64"},
               {"sha256", repeat_hex('a')},
               {"size", 12345678}}},
             {"windows-x64",
              {{"url", "https://releases.eod.example/v1.4.2/eod-win-x64.exe"},
               {"sha256", repeat_hex('b')},
               {"size", 13456789}}},
         }},
        {"content_files",
         {
             {{"id", "mod_z"},
              {"vfs_layer", "official_patch"},
              {"rel_path", "content/z_track.pak"},
              {"url", "https://releases.eod.example/v1.4.2/z_track.pak"},
              {"sha256", repeat_hex('3')},
              {"size", 3000}},
             {{"id", "mod_a"},
              {"vfs_layer", "official_patch"},
              {"rel_path", "content/a_audio.pak"},
              {"url", "https://releases.eod.example/v1.4.2/a_audio.pak"},
              {"sha256", repeat_hex('1')},
              {"size", 1000}},
             {{"id", "mod_m"},
              {"vfs_layer", "official_patch"},
              {"rel_path", "content/m_models.pak"},
              {"url", "https://releases.eod.example/v1.4.2/m_models.pak"},
              {"sha256", repeat_hex('2')},
              {"size", 2000}},
         }},
        {"highlights", {"Delta updater", "Signed MOTD feed"}},
    };
    return j.dump();
}

void test_1_valid_manifest_and_deterministic_delta() {
    std::cout << "[TEST 1] Valid Ed25519-signed manifest + deterministic delta diffing\n";
    const auto kp = EphemeralKeypair::generate();
    const std::string payload = build_valid_manifest_json();

    // Hex signature via detached API
    const std::string sig_hex = kp.sign_hex(payload);
    const ManifestResult r_hex = parse_and_verify_manifest(payload, sig_hex, kp.pub);
    CHECK(r_hex.ok(), "valid hex-signed manifest must succeed");
    CHECK((r_hex.manifest->version == SemVer{1, 4, 2}), "parsed version 1.4.2");
    CHECK((r_hex.manifest->min_required_version == SemVer{1, 4, 0}), "parsed min_required_version 1.4.0");
    CHECK(r_hex.manifest->binaries.size() == 2, "parsed 2 binaries");
    CHECK(r_hex.manifest->content_files.size() == 3, "parsed 3 content_files");
    CHECK(r_hex.manifest->highlights.size() == 2, "parsed 2 highlights");

    // Base64 signature via signed envelope API
    const std::string sig_b64 = kp.sign_b64(payload);
    const std::string envelope = make_envelope(payload, sig_b64);
    const ManifestResult r_env = parse_and_verify_manifest_envelope(envelope, kp.pub);
    CHECK(r_env.ok(), "valid b64-signed manifest envelope must succeed");

    // Deterministic delta: binary differs, a_audio.pak unchanged, m_models.pak changed, z_track.pak missing
    const std::map<std::string, std::string> local_hashes = {
        {"content/a_audio.pak", repeat_hex('1')},
        {"content/m_models.pak", repeat_hex('f')},
    };
    const DeltaPlan plan = compute_delta(*r_env.manifest, "linux", "x64", repeat_hex('0'), local_hashes);
    CHECK(plan.binary_found, "linux-x64 binary found");
    CHECK(plan.binary_to_download.has_value(), "changed binary included in delta");
    CHECK(plan.content_files_to_download.size() == 2, "only 2 differing/missing content files in delta");
    CHECK(plan.content_files_to_download[0].rel_path == "content/m_models.pak", "deterministic sorted order [0]");
    CHECK(plan.content_files_to_download[1].rel_path == "content/z_track.pak", "deterministic sorted order [1]");
    CHECK(plan.total_download_bytes == 12345678u + 2000u + 3000u, "exact total_download_bytes");

    // Up-to-date delta: everything matches -> zero downloads
    const std::map<std::string, std::string> all_match = {
        {"content/a_audio.pak", repeat_hex('1')},
        {"content/m_models.pak", repeat_hex('2')},
        {"content/z_track.pak", repeat_hex('3')},
    };
    const DeltaPlan empty_plan = compute_delta(*r_env.manifest, "linux", "x64", repeat_hex('a'), all_match);
    CHECK(empty_plan.binary_found, "binary found when up to date");
    CHECK(!empty_plan.binary_to_download.has_value(), "unchanged binary skipped");
    CHECK(empty_plan.content_files_to_download.empty(), "unchanged content_files skipped");
    CHECK(empty_plan.total_download_bytes == 0u, "0 bytes when up to date");
}

void test_2_tampered_manifest_rejected() {
    std::cout << "[TEST 2] 1-byte tampered manifest payload rejected\n";
    const auto kp = EphemeralKeypair::generate();
    const auto other_kp = EphemeralKeypair::generate();
    const std::string payload = build_valid_manifest_json();
    const std::string sig = kp.sign_hex(payload);

    // Flip 1 byte in payload_json
    std::string tampered = payload;
    const size_t pos = tampered.find("1.4.2");
    CHECK(pos != std::string::npos, "found version in payload");
    tampered[pos + 4] = '3';  // 1.4.2 -> 1.4.3 (1-byte tamper)

    const ManifestResult r1 = parse_and_verify_manifest(tampered, sig, kp.pub);
    CHECK(!r1.ok() && r1.error == ManifestError::SignatureVerificationFailed,
          "1-byte tampered detached manifest rejected");

    const ManifestResult r2 = parse_and_verify_manifest_envelope(make_envelope(tampered, sig), kp.pub);
    CHECK(!r2.ok() && r2.error == ManifestError::SignatureVerificationFailed,
          "1-byte tampered envelope manifest rejected");

    // Wrong public key
    const ManifestResult r3 = parse_and_verify_manifest(payload, sig, other_kp.pub);
    CHECK(!r3.ok() && r3.error == ManifestError::SignatureVerificationFailed,
          "wrong public key rejected");
}

void test_3_unsigned_missing_sig_null_verifier_rejected() {
    std::cout << "[TEST 3] Unsigned / missing-signature / null-verifier manifest rejected\n";
    const auto kp = EphemeralKeypair::generate();
    const std::string payload = build_valid_manifest_json();
    const std::string sig = kp.sign_hex(payload);

    // Empty signature
    const ManifestResult r_empty = parse_and_verify_manifest(payload, "", kp.pub);
    CHECK(!r_empty.ok() && r_empty.error == ManifestError::MissingSignature,
          "empty signature rejected");

    // Unsigned envelope (no ed25519_sig field)
    const std::string unsigned_env = json({{"payload_json", payload}}).dump();
    const ManifestResult r_unsigned = parse_and_verify_manifest_envelope(unsigned_env, kp.pub);
    CHECK(!r_unsigned.ok() && r_unsigned.error == ManifestError::MissingSignature,
          "unsigned envelope rejected");

    // Malformed signature format
    const ManifestResult r_badfmt = parse_and_verify_manifest(payload, "not_a_valid_sig", kp.pub);
    CHECK(!r_badfmt.ok() && r_badfmt.error == ManifestError::InvalidSignatureFormat,
          "malformed signature format rejected");

    // Null verifier callback MUST fail closed even with a valid signature
    const ManifestResult r_null1 = parse_and_verify_manifest(payload, sig, kp.pub, nullptr);
    CHECK(!r_null1.ok() && r_null1.error == ManifestError::NullVerifier,
          "null verifier rejected in detached API");

    const ManifestResult r_null2 = parse_and_verify_manifest_envelope(make_envelope(payload, sig), kp.pub, nullptr);
    CHECK(!r_null2.ok() && r_null2.error == ManifestError::NullVerifier,
          "null verifier rejected in envelope API");
}

void test_4_path_traversal_and_non_https_rejected() {
    std::cout << "[TEST 4] Path traversal, non-HTTPS URLs, bad SHA-256, and zero size rejected\n";
    const auto kp = EphemeralKeypair::generate();

    const std::vector<std::string> bad_paths = {
        "../evil",
        "/etc/passwd",
        "a\\..\\b",
        "C:\\evil",
        "content/../../etc/passwd",
        "content//double",
        "content/./dot",
        "trailing/",
    };
    for (const auto &bad_path : bad_paths) {
        CHECK(!is_safe_relative_path(bad_path), "is_safe_relative_path rejects: " + bad_path);
        json j = json::parse(build_valid_manifest_json());
        j["content_files"][0]["rel_path"] = bad_path;
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::PathTraversalRejected,
              "manifest rejects unsafe rel_path: " + bad_path);
    }

    // Embedded null byte in rel_path
    std::string nul_path = "content/a";
    nul_path.push_back('\0');
    nul_path += "b.pak";
    CHECK(!is_safe_relative_path(nul_path), "is_safe_relative_path rejects embedded NUL byte");

    // Non-HTTPS URLs
    const std::vector<std::string> bad_urls = {
        "http://releases.eod.example/v1.4.2/eod",
        "javascript:alert(1)",
        "file:///etc/passwd",
        "https://",
        "https://evil.example/a b",
    };
    for (const auto &bad_url : bad_urls) {
        CHECK(!is_valid_https_url(bad_url), "is_valid_https_url rejects: " + bad_url);
        json j = json::parse(build_valid_manifest_json());
        j["binaries"]["linux-x64"]["url"] = bad_url;
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::NonHttpsUrlRejected,
              "manifest rejects non-HTTPS binary URL: " + bad_url);
    }

    // Bad SHA-256 (uppercase / wrong length)
    {
        json j = json::parse(build_valid_manifest_json());
        j["binaries"]["linux-x64"]["sha256"] = std::string(64, 'A');
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidSha256Rejected,
              "uppercase SHA-256 rejected");
    }

    // Zero size
    {
        json j = json::parse(build_valid_manifest_json());
        j["content_files"][0]["size"] = 0;
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidSizeRejected,
              "zero size rejected");
    }
}

void test_5_valid_motd_dismissal_and_cache_preservation() {
    std::cout << "[TEST 5] Valid signed MOTD, dismissal persistence, and fail-closed cache preservation\n";
    const auto kp = EphemeralKeypair::generate();

    const json feed1 = {
        {"notices",
         {
             {{"id", "motd_2027_01"},
              {"kind", "daily_motd"},
              {"title", "Weekend Chaos Event"},
              {"body", "Join the Saturday arena brawl at 20:00 UTC!"},
              {"cta_action", "join_code"},
              {"cta_label", "Join Now"},
              {"cta_target", "CHAOS99"},
              {"os", {"linux", "windows"}},
              {"min_version", "1.4.0"},
              {"max_version", "1.4.9"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"},
              {"priority", 10}},
         }},
    };
    const std::string p1 = feed1.dump();
    DevNoticeCache cache;
    const FeedApplyResult r1 = cache.apply_signed_feed_envelope(make_envelope(p1, kp.sign_hex(p1)), kp.pub);
    CHECK(r1.ok() && r1.accepted_count == 1 && r1.rejected.empty(), "valid signed MOTD feed accepted");

    const ClientTarget linux_142{"linux", SemVer{1, 4, 2}};
    auto active = cache.query_active_notices(linux_142, "2027-01-02T04:00:00Z");
    CHECK(active.size() == 1 && active[0].id == "motd_2027_01", "active notice matches target");

    // Dismiss & persist across simulated restart
    cache.dismiss("motd_2027_01");
    CHECK(cache.query_active_notices(linux_142, "2027-01-02T04:00:00Z").empty(), "dismissed notice hidden");
    const std::string persisted_json = cache.serialize_dismissed_json();

    DevNoticeCache restarted;
    CHECK(restarted.load_dismissed_json(persisted_json), "dismissed JSON reloaded cleanly");
    const FeedApplyResult r_re = restarted.apply_signed_feed(p1, kp.sign_hex(p1), kp.pub);
    CHECK(r_re.ok(), "restarted cache loaded feed");
    CHECK(restarted.query_active_notices(linux_142, "2027-01-02T04:00:00Z").empty(),
          "dismissal persisted across restart");

    // Bad/missing signature or null verifier MUST preserve last valid cache
    const json feed2 = {{"notices", json::array()}};
    const std::string p2 = feed2.dump();

    const FeedApplyResult r_missing = cache.apply_signed_feed(p2, "", kp.pub);
    CHECK(!r_missing.ok() && r_missing.error == FeedError::MissingSignature, "missing sig rejected");
    CHECK(cache.cached_notices().size() == 1 && cache.cached_notices()[0].id == "motd_2027_01",
          "last valid cache preserved on missing signature");

    std::string tampered_p2 = p2;
    const std::string valid_sig_p2 = kp.sign_hex(p2);
    tampered_p2.push_back(' ');  // 1-byte tamper
    const FeedApplyResult r_tampered = cache.apply_signed_feed(tampered_p2, valid_sig_p2, kp.pub);
    CHECK(!r_tampered.ok() && r_tampered.error == FeedError::SignatureVerificationFailed,
          "1-byte tampered MOTD feed rejected");
    CHECK(cache.cached_notices().size() == 1 && cache.cached_notices()[0].id == "motd_2027_01",
          "last valid cache preserved on tampered feed");

    const FeedApplyResult r_null = cache.apply_signed_feed(p2, valid_sig_p2, kp.pub, nullptr);
    CHECK(!r_null.ok() && r_null.error == FeedError::NullVerifier, "null verifier rejected for MOTD");
    CHECK(cache.cached_notices().size() == 1 && cache.cached_notices()[0].id == "motd_2027_01",
          "last valid cache preserved on null verifier");
}

void test_6_window_os_semver_and_length_filtering() {
    std::cout << "[TEST 6] Expired, future-window, wrong-OS, numeric semver (1.10 > 1.9), and >280-char MOTDs\n";
    const auto kp = EphemeralKeypair::generate();

    const std::string body_280(280, 'x');
    const std::string body_281(281, 'x');
    const std::string title_65(65, 'T');

    const json feed = {
        {"notices",
         {
             // Expired
             {{"id", "expired_1"},
              {"title", "Old News"},
              {"body", "Already ended."},
              {"cta_action", "dismiss"},
              {"start_utc", "2026-12-01T00:00:00Z"},
              {"end_utc", "2026-12-31T23:59:59Z"}},
             // Future
             {{"id", "future_1"},
              {"title", "Upcoming"},
              {"body", "Not started yet."},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-02-01T00:00:00Z"},
              {"end_utc", "2027-02-10T00:00:00Z"}},
             // Wrong OS (macos only)
             {{"id", "macos_only"},
              {"title", "Mac Patch"},
              {"body", "macOS Metal tweak."},
              {"cta_action", "update"},
              {"os", "macos"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Numeric semver: max_version 1.9.9 (must NOT match 1.10.0)
             {{"id", "legacy_1_9"},
              {"title", "Upgrade to 1.10"},
              {"body", "For 1.9 users only."},
              {"cta_action", "update"},
              {"min_version", "1.9"},
              {"max_version", "1.9.9"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Numeric semver: min_version 1.10 (must match 1.10.0, NOT 1.9.9)
             {{"id", "modern_1_10"},
              {"title", "Welcome to 1.10"},
              {"body", body_280},
              {"cta_action", "open_tab"},
              {"cta_target", "play"},
              {"min_version", "1.10"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // > 280 chars body -> rejected at parse time
             {{"id", "too_long_body"},
              {"title", "Too Long"},
              {"body", body_281},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // > 64 chars title -> rejected at parse time
             {{"id", "too_long_title"},
              {"title", title_65},
              {"body", "Short body."},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
         }},
    };

    const std::string payload = feed.dump();
    DevNoticeCache cache;
    const FeedApplyResult r = cache.apply_signed_feed(payload, kp.sign_hex(payload), kp.pub);
    CHECK(r.ok(), "signed feed parsed");
    CHECK(r.accepted_count == 5, "5 structurally valid notices accepted");
    CHECK(r.rejected.size() == 2, "2 over-length notices rejected");
    CHECK(r.rejected[0].reason == NoticeRejectReason::BodyEmptyOrTooLong, ">280-char body rejected");
    CHECK(r.rejected[1].reason == NoticeRejectReason::TitleEmptyOrTooLong, ">64-char title rejected");

    // Numeric semver check: 1.10.0 > 1.9.9
    const auto v1_9 = parse_semver("1.9");
    const auto v1_10 = parse_semver("1.10");
    CHECK(v1_9.has_value() && v1_10.has_value() && *v1_10 > *v1_9, "numeric semver 1.10 > 1.9");

    const auto active_1_10 = cache.query_active_notices({"linux", SemVer{1, 10, 0}}, "2027-01-02T04:00:00Z");
    CHECK(active_1_10.size() == 1 && active_1_10[0].id == "modern_1_10",
          "1.10.0 on linux sees ONLY modern_1_10 (expired, future, macos_only, legacy_1_9 excluded)");

    const auto active_1_9 = cache.query_active_notices({"linux", SemVer{1, 9, 5}}, "2027-01-02T04:00:00Z");
    CHECK(active_1_9.size() == 1 && active_1_9[0].id == "legacy_1_9",
          "1.9.5 on linux sees ONLY legacy_1_9");
}

void test_7_sanitizer_and_cta_allowlist() {
    std::cout << "[TEST 7] HTML tags, %n/%s, control chars, http:// CTA URL, and unknown cta_action rejected\n";
    const auto kp = EphemeralKeypair::generate();

    const json feed = {
        {"notices",
         {
             // HTML tag in body
             {{"id", "xss_body"},
              {"title", "Clean Title"},
              {"body", "Click <script>alert(1)</script> now"},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Printf format specifiers %n / %s
             {{"id", "fmt_spec"},
              {"title", "Clean Title"},
              {"body", "Crash %n%n%s%p%x"},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Control char (ESC / BEL / CR)
             {{"id", "ctrl_char"},
              {"title", "Clean Title"},
              {"body", std::string("Ansi \x1b[31mred")},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Non-HTTPS CTA URL (http://)
             {{"id", "http_cta"},
              {"title", "Insecure Link"},
              {"body", "Visit site"},
              {"cta_action", "open_url_https"},
              {"cta_target", "http://insecure.example/patch"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // javascript: CTA URL
             {{"id", "js_cta"},
              {"title", "JS Link"},
              {"body", "Visit site"},
              {"cta_action", "open_url_https"},
              {"cta_target", "javascript:alert(1)"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Unknown cta_action
             {{"id", "unknown_cta"},
              {"title", "Bad Action"},
              {"body", "Run arbitrary command"},
              {"cta_action", "exec_shell"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Valid HTTPS CTA URL (should be accepted!)
             {{"id", "valid_https"},
              {"title", "Patch Notes"},
              {"body", "Read the v1.4 release notes."},
              {"cta_action", "open_url_https"},
              {"cta_label", "Read Notes"},
              {"cta_target", "https://eod.example/releases/1.4"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // Valid RSVP action
             {{"id", "valid_rsvp"},
              {"title", "Derby Night"},
              {"body", "RSVP for Friday night derby!"},
              {"cta_action", "rsvp"},
              {"cta_target", "evt_fri_01"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
         }},
    };

    const std::string payload = feed.dump();
    DevNoticeCache cache;
    const FeedApplyResult r = cache.apply_signed_feed(payload, kp.sign_hex(payload), kp.pub);
    CHECK(r.ok(), "feed applied cleanly with 0 crashes");
    CHECK(r.accepted_count == 2, "only the 2 safe notices accepted");
    CHECK(r.rejected.size() == 6, "all 6 unsafe notices rejected");

    CHECK(r.rejected[0].reason == NoticeRejectReason::HtmlTagDetected, "HTML <script> rejected");
    CHECK(r.rejected[1].reason == NoticeRejectReason::FormatSpecifierDetected, "%n/%s rejected");
    CHECK(r.rejected[2].reason == NoticeRejectReason::ControlCharDetected, "control char rejected");
    CHECK(r.rejected[3].reason == NoticeRejectReason::InvalidCtaUrl, "http:// CTA URL rejected");
    CHECK(r.rejected[4].reason == NoticeRejectReason::InvalidCtaUrl, "javascript: CTA URL rejected");
    CHECK(r.rejected[5].reason == NoticeRejectReason::UnknownCtaAction, "unknown cta_action rejected");
}

void test_8_anti_downgrade_and_version_order() {
    std::cout << "[TEST 8] Anti-downgrade / replay protection & version >= min_required_version\n";
    const auto kp = EphemeralKeypair::generate();

    // 1. manifest.version < min_required_version rejected during parse
    {
        json j = json::parse(build_valid_manifest_json());
        j["version"] = "1.4.0";
        j["min_required_version"] = "1.4.2";
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidVersionOrder,
              "manifest with version < min_required_version rejected");
    }

    const std::string payload = build_valid_manifest_json();  // version 1.4.2, min_required 1.4.0
    const std::string sig = kp.sign_hex(payload);
    const std::string env = make_envelope(payload, sig);

    // 2. manifest.version == current_version rejected
    {
        const ManifestResult r_det = parse_and_verify_manifest(payload, sig, kp.pub, default_ed25519_verify, SemVer{1, 4, 2});
        CHECK(!r_det.ok() && r_det.error == ManifestError::DowngradeRejected,
              "detached manifest rejected when manifest.version == current_version");

        const ManifestResult r_env = parse_and_verify_manifest_envelope(env, kp.pub, default_ed25519_verify, SemVer{1, 4, 2});
        CHECK(!r_env.ok() && r_env.error == ManifestError::DowngradeRejected,
              "envelope manifest rejected when manifest.version == current_version");
    }

    // 3. manifest.version < current_version (old validly-signed manifest replay) rejected
    {
        const ManifestResult r_old = parse_and_verify_manifest(payload, sig, kp.pub, default_ed25519_verify, SemVer{1, 5, 0});
        CHECK(!r_old.ok() && r_old.error == ManifestError::DowngradeRejected,
              "old validly-signed manifest rejected when manifest.version < current_version");
    }

    // 4. manifest.version > current_version allowed
    const ManifestResult r_up = parse_and_verify_manifest(payload, sig, kp.pub, default_ed25519_verify, SemVer{1, 4, 1});
    CHECK(r_up.ok(), "upgrade manifest accepted when manifest.version > current_version");

    // 5. verify_upgrade_allowed + compute_delta with current_version
    const ReleaseManifest &m = *r_up.manifest;
    CHECK(verify_upgrade_allowed(m, "1.4.1") == ManifestError::Ok, "verify_upgrade_allowed accepts 1.4.1 -> 1.4.2");
    CHECK(verify_upgrade_allowed(m, "1.4.2") == ManifestError::DowngradeRejected, "verify_upgrade_allowed rejects equal version");
    CHECK(verify_upgrade_allowed(m, "1.5.0") == ManifestError::DowngradeRejected, "verify_upgrade_allowed rejects downgrade");
    CHECK(verify_upgrade_allowed(m, "not-a-semver") == ManifestError::InvalidVersion, "verify_upgrade_allowed rejects invalid semver");

    const std::map<std::string, std::string> empty_local;
    const DeltaPlan plan_eq = compute_delta(m, "linux", "x64", "1.4.2", repeat_hex('0'), empty_local);
    CHECK(plan_eq.rejected && plan_eq.error == ManifestError::DowngradeRejected &&
              !plan_eq.binary_to_download.has_value() && plan_eq.content_files_to_download.empty() &&
              plan_eq.total_download_bytes == 0u,
          "compute_delta rejects equal version with empty plan");

    const DeltaPlan plan_down = compute_delta(m, "linux", "x64", "2.0.0", repeat_hex('0'), empty_local);
    CHECK(plan_down.rejected && plan_down.error == ManifestError::DowngradeRejected &&
              !plan_down.binary_to_download.has_value() && plan_down.content_files_to_download.empty() &&
              plan_down.total_download_bytes == 0u,
          "compute_delta rejects downgrade with empty plan");

    const DeltaPlan plan_ok = compute_delta(m, "linux", "x64", "1.4.0", repeat_hex('0'), empty_local);
    CHECK(!plan_ok.rejected && plan_ok.error == ManifestError::Ok && plan_ok.binary_to_download.has_value() &&
              plan_ok.content_files_to_download.size() == 3,
          "compute_delta allows valid upgrade 1.4.0 -> 1.4.2");
}

void test_9_pre_parse_limits_and_array_caps() {
    std::cout << "[TEST 9] Pre-parse byte-size caps, JSON nesting-depth limits, and array length caps\n";
    const auto kp = EphemeralKeypair::generate();

    // String-literal brackets and escaped quotes must NOT trigger false-positive depth errors
    const std::string brackets_in_string = R"({"msg":"[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[","esc":"\\\"[[[[[[[[[[[[[[[[[[[[\\\""})";
    CHECK(check_json_limits(brackets_in_string, 1024, 16) == JsonLimitError::Ok,
          "brackets inside JSON string literals do not false-positive depth limit");

    // Deeply nested JSON (50 deep) rejected BEFORE json::parse
    const std::string deep_json = std::string(50, '[') + std::string(50, ']');
    CHECK(check_json_limits(deep_json, 1024, 16) == JsonLimitError::JsonDepthExceeded,
          "check_json_limits rejects 50-deep nesting");

    {
        const ManifestResult r_det = parse_and_verify_manifest(deep_json, kp.sign_hex(deep_json), kp.pub);
        CHECK(!r_det.ok() && r_det.error == ManifestError::JsonDepthExceeded,
              "detached manifest rejects 50-deep JSON before parse");

        const ManifestResult r_env = parse_and_verify_manifest_envelope(deep_json, kp.pub);
        CHECK(!r_env.ok() && r_env.error == ManifestError::JsonDepthExceeded,
              "envelope manifest rejects 50-deep JSON before parse");
    }

    // Oversized manifest (> 256 KB) rejected BEFORE json::parse
    {
        const std::string huge_manifest(kMaxManifestBytes + 1, ' ');
        const ManifestResult r_det = parse_and_verify_manifest(huge_manifest, kp.sign_hex("x"), kp.pub);
        CHECK(!r_det.ok() && r_det.error == ManifestError::PayloadTooLarge,
              "detached manifest > 256 KB rejected before parse");

        const ManifestResult r_env = parse_and_verify_manifest_envelope(huge_manifest, kp.pub);
        CHECK(!r_env.ok() && r_env.error == ManifestError::PayloadTooLarge,
              "envelope manifest > 256 KB rejected before parse");
    }

    // Oversized & deeply nested MOTD payloads (> 64 KB / 50 deep) rejected BEFORE json::parse
    {
        DevNoticeCache cache;
        const std::string huge_motd(kMaxNoticeFeedBytes + 1, ' ');
        const FeedApplyResult r_det = cache.apply_signed_feed(huge_motd, kp.sign_hex("x"), kp.pub);
        CHECK(!r_det.ok() && r_det.error == FeedError::PayloadTooLarge,
              "detached MOTD > 64 KB rejected before parse");

        const FeedApplyResult r_env = cache.apply_signed_feed_envelope(huge_motd, kp.pub);
        CHECK(!r_env.ok() && r_env.error == FeedError::PayloadTooLarge,
              "envelope MOTD > 64 KB rejected before parse");

        const FeedApplyResult r_deep_det = cache.apply_signed_feed(deep_json, kp.sign_hex(deep_json), kp.pub);
        CHECK(!r_deep_det.ok() && r_deep_det.error == FeedError::JsonDepthExceeded,
              "detached MOTD 50-deep JSON rejected before parse");

        const FeedApplyResult r_deep_env = cache.apply_signed_feed_envelope(deep_json, kp.pub);
        CHECK(!r_deep_env.ok() && r_deep_env.error == FeedError::JsonDepthExceeded,
              "envelope MOTD 50-deep JSON rejected before parse");

        CHECK(!cache.load_dismissed_json(huge_motd), "load_dismissed_json rejects > 64 KB payload");
        CHECK(!cache.load_dismissed_json(deep_json), "load_dismissed_json rejects 50-deep JSON");
    }

    // Array length caps: content_files > 512, highlights > 64, notices > 64, dismissed > 1024
    {
        json j = json::parse(build_valid_manifest_json());
        j["content_files"] = json::array();
        for (size_t i = 0; i < kMaxContentFiles + 1; ++i) {
            j["content_files"].push_back({
                {"id", "c" + std::to_string(i)},
                {"vfs_layer", "p"},
                {"rel_path", "c/" + std::to_string(i) + ".pak"},
                {"url", "https://eod.example/" + std::to_string(i)},
                {"sha256", repeat_hex('1')},
                {"size", 10},
            });
        }
        const std::string p = j.dump();
        CHECK(p.size() <= kMaxManifestBytes, "513 content_files test payload fits under 256 KB");
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidContentFiles,
              "content_files > 512 rejected");
    }
    {
        json j = json::parse(build_valid_manifest_json());
        j["highlights"] = json::array();
        for (size_t i = 0; i < kMaxHighlights + 1; ++i) {
            j["highlights"].push_back("H" + std::to_string(i));
        }
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidHighlights,
              "highlights > 64 rejected");
    }
    {
        json feed = {{"notices", json::array()}};
        for (size_t i = 0; i < kMaxNotices + 1; ++i) {
            feed["notices"].push_back({
                {"id", "n" + std::to_string(i)},
                {"title", "T"},
                {"body", "B"},
                {"cta_action", "dismiss"},
                {"start_utc", "2027-01-01T00:00:00Z"},
                {"end_utc", "2027-01-10T00:00:00Z"},
            });
        }
        const std::string p = feed.dump();
        CHECK(p.size() <= kMaxNoticeFeedBytes, "65 notices test payload fits under 64 KB");
        DevNoticeCache cache;
        const FeedApplyResult r = cache.apply_signed_feed(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == FeedError::TooManyNotices, "notices > 64 rejected");
    }
    {
        json dismissed = json::array();
        for (size_t i = 0; i < kMaxDismissedIds + 1; ++i) {
            dismissed.push_back("d" + std::to_string(i));
        }
        const std::string p = dismissed.dump();
        CHECK(p.size() <= kMaxNoticeFeedBytes, "1025 dismissed IDs test payload fits under 64 KB");
        DevNoticeCache cache;
        CHECK(!cache.load_dismissed_json(p), "dismissed > 1024 rejected");
    }
}

void test_10_windows_path_safety_case_collisions_and_u64_overflow() {
    std::cout << "[TEST 10] Windows reserved device names, forbidden chars, >240 path, case collisions, uint64_t overflow\n";
    const auto kp = EphemeralKeypair::generate();

    const std::vector<std::string> win_bad_paths = {
        "content/NUL.pak",
        "content/nul.pak",
        "CON",
        "con",
        "PRN.dat",
        "AUX",
        "COM1.txt",
        "com9.pak",
        "LPT1",
        "LPT9.bin",
        "dir/file.",
        "dir/file ",
        "dir./file.pak",
        "dir /file.pak",
        "content/a*b.pak",
        "content/a?b.pak",
        "content/a\"b.pak",
        "content/a<b.pak",
        "content/a>b.pak",
        "content/a|b.pak",
        "content/" + std::string(233, 'a'),  // 8 + 233 = 241 > 240
    };
    for (const auto &bad : win_bad_paths) {
        CHECK(!is_safe_relative_path(bad), "is_safe_relative_path rejects Windows-unsafe path: " + bad);
        json j = json::parse(build_valid_manifest_json());
        j["content_files"][0]["rel_path"] = bad;
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::PathTraversalRejected,
              "manifest rejects Windows-unsafe rel_path: " + bad);
    }

    // 240-char valid path and non-reserved names starting with reserved prefix (e.g. console.pak) are allowed
    CHECK(is_safe_relative_path("content/" + std::string(232, 'a')), "240-char safe path allowed");
    CHECK(is_safe_relative_path("content/console.pak"), "console.pak (not reserved CON) allowed");

    // Case-insensitive duplicate path collision (content/Audio.pak vs content/audio.pak)
    {
        json j = json::parse(build_valid_manifest_json());
        j["content_files"][0]["rel_path"] = "content/Audio.pak";
        j["content_files"][1]["rel_path"] = "content/audio.pak";
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::DuplicateEntryRejected,
              "case-insensitive duplicate rel_path (Audio.pak vs audio.pak) rejected");
    }

    // uint64_t overflow in content_files sum during manifest parse
    {
        json j = json::parse(build_valid_manifest_json());
        j["content_files"][0]["size"] = std::numeric_limits<uint64_t>::max() - 10u;
        j["content_files"][1]["size"] = 100u;
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidSizeRejected,
              "uint64_t overflow across content_files rejected at parse time");
    }

    // uint64_t overflow in binary + content_files sum during manifest parse
    {
        json j = json::parse(build_valid_manifest_json());
        j["binaries"]["linux-x64"]["size"] = std::numeric_limits<uint64_t>::max() - 100u;
        const std::string p = j.dump();
        const ManifestResult r = parse_and_verify_manifest(p, kp.sign_hex(p), kp.pub);
        CHECK(!r.ok() && r.error == ManifestError::InvalidSizeRejected,
              "uint64_t overflow across binary + content_files rejected at parse time");
    }

    // Direct compute_delta overflow guard on manually constructed ReleaseManifest
    {
        ReleaseManifest m;
        m.version = SemVer{1, 4, 2};
        m.min_required_version = SemVer{1, 4, 0};
        m.binaries.push_back({"linux", "x64", "https://eod.example/b", repeat_hex('a'),
                              std::numeric_limits<uint64_t>::max() - 5u});
        m.content_files.push_back({"c1", "p", "content/a.pak", "https://eod.example/a", repeat_hex('1'), 10u});
        const DeltaPlan plan = compute_delta(m, "linux", "x64", "1.4.0", repeat_hex('0'), {});
        CHECK(plan.rejected && plan.error == ManifestError::InvalidSizeRejected && plan.total_download_bytes == 0u,
              "compute_delta rejects uint64_t total_download_bytes overflow");
    }
}

void test_11_motd_imgui_utf8_bidi_c1_and_strict_cta_targets() {
    std::cout << "[TEST 11] MOTD ImGui ## injection, Bidi/C1/UTF-8 controls, and strict per-action cta_target\n";
    const auto kp = EphemeralKeypair::generate();

    // Direct UTF-8 safety checks for invalid UTF-8 sequences
    CHECK(is_valid_safe_utf8("Caf\xC3\xA9 racer!"), "valid UTF-8 accepted");
    CHECK(!is_valid_safe_utf8(std::string("\xFF\xFE")), "invalid UTF-8 0xFF 0xFE rejected");
    CHECK(!is_valid_safe_utf8(std::string("\xE2\x80")), "truncated 3-byte UTF-8 rejected");
    CHECK(!is_valid_safe_utf8(std::string("\xC0\xAF")), "overlong UTF-8 rejected");
    CHECK(!is_valid_safe_utf8(std::string("\xED\xA0\x80")), "UTF-16 surrogate in UTF-8 rejected");
    CHECK(!is_valid_safe_utf8(std::string("bad \xE2\x80\xAE bidi")), "Bidi RLO U+202E rejected");
    CHECK(!is_valid_safe_utf8(std::string("bad \xE2\x81\xA6 isolate")), "Bidi LRI U+2066 rejected");
    CHECK(!is_valid_safe_utf8(std::string("bad \xC2\x85 nel")), "C1 NEL U+0085 rejected");

    // Raw invalid UTF-8 bytes in signed feed payload rejected fail-closed
    {
        std::string raw_bad_utf8 =
            R"({"notices":[{"id":"bad_u","title":"T","body":"bad )";
        raw_bad_utf8.push_back(static_cast<char>(0xFF));
        raw_bad_utf8 +=
            R"(","cta_action":"dismiss","start_utc":"2027-01-01T00:00:00Z","end_utc":"2027-01-10T00:00:00Z"}]})";
        DevNoticeCache cache;
        const FeedApplyResult r = cache.apply_signed_feed(raw_bad_utf8, kp.sign_hex(raw_bad_utf8), kp.pub);
        CHECK(!r.ok() && r.error == FeedError::InvalidJson, "raw invalid UTF-8 in feed JSON rejected");
    }

    const json feed = {
        {"notices",
         {
             // 0: ImGui ## in id
             {{"id", "bad##id"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 1: ImGui ### in title
             {{"id", "imgui_title"},
              {"title", "Click###hidden_id"},
              {"body", "Clean body"},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 2: ImGui ## in body
             {{"id", "imgui_body"},
              {"title", "Clean"},
              {"body", "Text with ##widget_override"},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 3: ImGui ## in cta_label
             {{"id", "imgui_cta"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "dismiss"},
              {"cta_label", "OK##spoof"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 4: Unicode Bidi override U+202E in body
             {{"id", "bidi_body"},
              {"title", "Clean"},
              {"body", std::string("Spoof \xE2\x80\xAEreversed")},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 5: C1 control U+0085 in body
             {{"id", "c1_body"},
              {"title", "Clean"},
              {"body", std::string("Line\xC2\x85" "break")},
              {"cta_action", "dismiss"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 6: open_url_https with ## in URL
             {{"id", "url_imgui"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "open_url_https"},
              {"cta_target", "https://eod.example/news##frag"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 7: invalid join_code (spaces / empty / bad prefix)
             {{"id", "bad_join"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "join_code"},
              {"cta_target", "BAD CODE!"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 8: invalid open_tab (not in allowlist)
             {{"id", "bad_tab"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "open_tab"},
              {"cta_target", "debug_console"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 9: dismiss with non-empty cta_target
             {{"id", "bad_dismiss"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "dismiss"},
              {"cta_target", "unexpected"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 10: invalid rsvp target (slash)
             {{"id", "bad_rsvp"},
              {"title", "Clean"},
              {"body", "Clean body"},
              {"cta_action", "rsvp"},
              {"cta_target", "../evil_evt"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 11: VALID eod://join/ join_code + valid UTF-8 body
             {{"id", "valid_join_uri"},
              {"title", "Night Race"},
              {"body", "Caf\xC3\xA9 racer derby starts soon!"},
              {"cta_action", "join_code"},
              {"cta_label", "Join"},
              {"cta_target", "eod://join/RACE_2027-01"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
             // 12: VALID open_tab (workshop)
             {{"id", "valid_tab_ws"},
              {"title", "Workshop"},
              {"body", "Check out new community tracks."},
              {"cta_action", "open_tab"},
              {"cta_target", "workshop"},
              {"start_utc", "2027-01-01T00:00:00Z"},
              {"end_utc", "2027-01-10T00:00:00Z"}},
         }},
    };

    const std::string payload = feed.dump();
    DevNoticeCache cache;
    const FeedApplyResult r = cache.apply_signed_feed(payload, kp.sign_hex(payload), kp.pub);
    CHECK(r.ok(), "adversarial MOTD feed parsed cleanly");
    CHECK(r.accepted_count == 2, "only the 2 valid notices accepted");
    CHECK(r.rejected.size() == 11, "all 11 adversarial notices rejected");

    CHECK(r.rejected[0].reason == NoticeRejectReason::ImGuiInjectionDetected, "ImGui ## in id rejected");
    CHECK(r.rejected[1].reason == NoticeRejectReason::ImGuiInjectionDetected, "ImGui ### in title rejected");
    CHECK(r.rejected[2].reason == NoticeRejectReason::ImGuiInjectionDetected, "ImGui ## in body rejected");
    CHECK(r.rejected[3].reason == NoticeRejectReason::ImGuiInjectionDetected, "ImGui ## in cta_label rejected");
    CHECK(r.rejected[4].reason == NoticeRejectReason::UnsafeUnicodeControl, "Unicode Bidi U+202E rejected");
    CHECK(r.rejected[5].reason == NoticeRejectReason::UnsafeUnicodeControl, "C1 control U+0085 rejected");
    CHECK(r.rejected[6].reason == NoticeRejectReason::InvalidCtaUrl, "open_url_https with ## rejected");
    CHECK(r.rejected[7].reason == NoticeRejectReason::InvalidCtaTarget, "invalid join_code rejected");
    CHECK(r.rejected[8].reason == NoticeRejectReason::InvalidCtaTarget, "invalid open_tab rejected");
    CHECK(r.rejected[9].reason == NoticeRejectReason::InvalidCtaTarget, "dismiss with non-empty target rejected");
    CHECK(r.rejected[10].reason == NoticeRejectReason::InvalidCtaTarget, "invalid rsvp event id rejected");
}

}  // namespace

int main() {
    test_1_valid_manifest_and_deterministic_delta();
    test_2_tampered_manifest_rejected();
    test_3_unsigned_missing_sig_null_verifier_rejected();
    test_4_path_traversal_and_non_https_rejected();
    test_5_valid_motd_dismissal_and_cache_preservation();
    test_6_window_os_semver_and_length_filtering();
    test_7_sanitizer_and_cta_allowlist();
    test_8_anti_downgrade_and_version_order();
    test_9_pre_parse_limits_and_array_caps();
    test_10_windows_path_safety_case_collisions_and_u64_overflow();
    test_11_motd_imgui_utf8_bidi_c1_and_strict_cta_targets();

    std::cout << "\n=== SUMMARY: passed=" << g_passed << " failed=" << g_failed << " ===\n";
    return (g_failed == 0) ? 0 : 1;
}
