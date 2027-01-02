#pragma once

#include "update_manifest.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace eod::dev_notice {

using Ed25519VerifyFn = update_manifest::Ed25519VerifyFn;
using SemVer = update_manifest::SemVer;

constexpr size_t kMaxTitleLen = 64;
constexpr size_t kMaxBodyLen = 280;
constexpr size_t kMaxIdLen = 64;
constexpr size_t kMaxCtaLabelLen = 48;
constexpr size_t kMaxNoticeFeedBytes = 64u * 1024u;
constexpr size_t kMaxNoticeJsonDepth = 16u;
constexpr size_t kMaxNotices = 64u;
constexpr size_t kMaxDismissedIds = 1024u;

// Validates strict UTF-8 encoding and rejects C0/DEL, C1 control characters
// (U+0080..U+009F), and Unicode Bidi override/isolate/mark characters.
bool is_valid_safe_utf8(std::string_view s);

enum class CtaAction {
    Update,
    JoinCode,
    OpenTab,
    OpenUrlHttps,
    Rsvp,
    Dismiss,
};

std::optional<CtaAction> parse_cta_action(std::string_view s);
const char *cta_action_name(CtaAction action);

// Parses strict ISO-8601 UTC timestamp "YYYY-MM-DDTHH:MM:SSZ" into Unix epoch seconds.
std::optional<int64_t> parse_iso8601_utc(std::string_view s);

struct DevNotice {
    std::string id;
    std::string kind = "daily_motd";
    std::string title;
    std::string body;
    CtaAction cta_action = CtaAction::Dismiss;
    std::string cta_label;
    std::string cta_target;
    std::vector<std::string> target_oses;  // empty => all OSes
    std::optional<SemVer> min_version;
    std::optional<SemVer> max_version;
    std::string start_utc;
    std::string end_utc;
    int64_t start_utc_epoch = 0;
    int64_t end_utc_epoch = 0;
    std::string event_utc;          // Optional ISO-8601 UTC start time for event_countdown (AC-19)
    int64_t event_utc_epoch = 0;
    uint32_t rsvp_count = 0;        // Live RSVP count for event_countdown (AC-19)
    int32_t priority = 0;
};

// Returns the host's local UTC offset in seconds (east of UTC) for `utc_epoch`
// (or current wall-clock time if `utc_epoch <= 0`).
int local_utc_offset_seconds(int64_t utc_epoch = 0);

// Formats an event_countdown notice into local time + RSVP count, switching to 1-click
// eod://join/CODE once now_utc_epoch >= event_utc_epoch (AC-19).
// If `now_utc_epoch <= 0`, defaults to current wall-clock UTC time.
std::string format_event_countdown_local(const DevNotice &notice,
                                         int64_t now_utc_epoch,
                                         int local_tz_offset_sec,
                                         bool &out_is_live,
                                         std::string &out_join_uri);

struct ClientTarget {
    std::string os;  // "windows", "macos", or "linux"
    SemVer version;
};

enum class NoticeRejectReason {
    InvalidObject,
    InvalidId,
    InvalidKind,
    TitleEmptyOrTooLong,
    TitleNotPrintableAscii,
    BodyEmptyOrTooLong,
    ControlCharDetected,
    InvalidUtf8,
    UnsafeUnicodeControl,
    ImGuiInjectionDetected,
    HtmlTagDetected,
    FormatSpecifierDetected,
    UnknownCtaAction,
    InvalidCtaLabel,
    InvalidCtaUrl,
    InvalidCtaTarget,
    InvalidTargetOs,
    InvalidVersionRange,
    InvalidTimeWindow,
    DuplicateId,
};

struct RejectedNoticeInfo {
    size_t index = 0;
    NoticeRejectReason reason = NoticeRejectReason::InvalidObject;
    std::string detail;
};

enum class FeedError {
    Ok = 0,
    NullVerifier,
    PayloadTooLarge,
    JsonDepthExceeded,
    MissingSignature,
    InvalidSignatureFormat,
    SignatureVerificationFailed,
    InvalidEnvelope,
    InvalidJson,
    MissingNoticesArray,
    TooManyNotices,
};

struct FeedApplyResult {
    FeedError error = FeedError::Ok;
    std::string detail;
    size_t accepted_count = 0;
    std::vector<RejectedNoticeInfo> rejected;

    bool ok() const { return error == FeedError::Ok; }
};

class DevNoticeCache {
public:
    // Verifies Ed25519 signature over exact `payload_json` bytes BEFORE parsing.
    // On ANY verification or top-level parse failure, leaves the previously cached
    // valid notices completely untouched (fail-closed cache preservation).
    // Individual unsafe/malformed notice entries inside a validly signed feed
    // are dropped cleanly and recorded in `result.rejected`.
    FeedApplyResult apply_signed_feed(
        std::string_view payload_json,
        std::string_view ed25519_sig,
        const std::array<uint8_t, 32> &pubkey,
        Ed25519VerifyFn verify_fn = update_manifest::default_ed25519_verify);

    // Parses `{ "payload_json": "<exact json>", "ed25519_sig": "<hex|b64>" }`,
    // verifies Ed25519 signature over `payload_json`, and applies the feed.
    // Preserves previous valid cache on failure.
    FeedApplyResult apply_signed_feed_envelope(
        std::string_view envelope_json,
        const std::array<uint8_t, 32> &pubkey,
        Ed25519VerifyFn verify_fn = update_manifest::default_ed25519_verify);

    // All currently cached validated notices (unfiltered).
    const std::vector<DevNotice> &cached_notices() const { return cached_notices_; }

    // Filters cached notices for `target` at `now_utc_iso` ("YYYY-MM-DDTHH:MM:SSZ"),
    // excluding dismissed IDs, wrong OS, out-of-range numeric semver, and expired
    // or future time windows. Returns empty vector if `now_utc_iso` is invalid.
    std::vector<DevNotice> query_active_notices(
        const ClientTarget &target,
        std::string_view now_utc_iso) const;

    std::vector<DevNotice> query_active_notices_epoch(
        const ClientTarget &target,
        int64_t now_utc_epoch) const;

    // Dismissal persistence.
    void dismiss(std::string_view id);
    bool is_dismissed(std::string_view id) const;
    const std::set<std::string> &dismissed_ids() const { return dismissed_ids_; }
    std::string serialize_dismissed_json() const;
    bool load_dismissed_json(std::string_view json_str);

private:
    std::vector<DevNotice> cached_notices_;
    std::set<std::string> dismissed_ids_;
};

const char *feed_error_name(FeedError err);
const char *reject_reason_name(NoticeRejectReason reason);

}  // namespace eod::dev_notice
