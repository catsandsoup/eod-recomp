#include "dev_notice.h"

#include <algorithm>
#include <ctime>
#include <set>
#include <tuple>

#if __has_include(<nlohmann/json.hpp>)
#include <nlohmann/json.hpp>
#else
#include "../tools/editor/third_party/nlohmann/json.hpp"
#endif

namespace eod::dev_notice {
namespace {

using json = nlohmann::json;

bool is_ascii_digit(char c) {
    return c >= '0' && c <= '9';
}

bool parse_fixed_digits(std::string_view s, size_t offset, size_t count, int &out) {
    if (offset + count > s.size()) {
        return false;
    }
    int val = 0;
    for (size_t i = 0; i < count; ++i) {
        const char c = s[offset + i];
        if (!is_ascii_digit(c)) {
            return false;
        }
        val = val * 10 + (c - '0');
    }
    out = val;
    return true;
}

bool is_leap_year(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int days_in_month(int y, int m) {
    static constexpr int kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && is_leap_year(y)) return 29;
    return kDays[m - 1];
}

// Howard Hinnant's portable civil date -> days since 1970-01-01.
int64_t days_from_civil(int64_t y, unsigned m, unsigned d) {
    y -= (m <= 2) ? 1 : 0;
    const int64_t era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = (153 * (m + (m > 2 ? static_cast<unsigned>(-3) : 9)) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

bool has_control_chars(std::string_view s) {
    for (unsigned char c : s) {
        if (c < 0x20 || c == 0x7F) {
            return true;
        }
    }
    return false;
}

bool is_printable_ascii(std::string_view s) {
    for (unsigned char c : s) {
        if (c < 0x20 || c >= 0x7F) {
            return false;
        }
    }
    return true;
}

bool has_html_tag_chars(std::string_view s) {
    return s.find('<') != std::string_view::npos || s.find('>') != std::string_view::npos;
}

bool has_printf_specifier_char(std::string_view s) {
    return s.find('%') != std::string_view::npos;
}

bool has_imgui_id_separator(std::string_view s) {
    return s.find("##") != std::string_view::npos;
}

enum class Utf8CheckResult {
    Ok,
    InvalidUtf8,
    UnsafeControlOrBidi,
};

bool is_unsafe_unicode_codepoint(uint32_t cp) {
    // C0 controls + DEL
    if (cp < 0x20u || cp == 0x7Fu) {
        return true;
    }
    // C1 control characters (U+0080..U+009F)
    if (cp >= 0x80u && cp <= 0x9Fu) {
        return true;
    }
    // Unicode Bidi override / isolate / mark characters
    if (cp == 0x061Cu || cp == 0x200Eu || cp == 0x200Fu ||
        (cp >= 0x202Au && cp <= 0x202Eu) ||
        (cp >= 0x2066u && cp <= 0x2069u)) {
        return true;
    }
    return false;
}

Utf8CheckResult validate_utf8_and_unicode_controls(std::string_view s) {
    size_t i = 0;
    const size_t n = s.size();
    while (i < n) {
        const uint8_t b0 = static_cast<uint8_t>(s[i]);
        uint32_t cp = 0;
        if (b0 < 0x80u) {
            cp = b0;
            i += 1;
        } else if ((b0 & 0xE0u) == 0xC0u) {
            if (i + 1 >= n) return Utf8CheckResult::InvalidUtf8;
            const uint8_t b1 = static_cast<uint8_t>(s[i + 1]);
            if ((b1 & 0xC0u) != 0x80u) return Utf8CheckResult::InvalidUtf8;
            cp = (static_cast<uint32_t>(b0 & 0x1Fu) << 6) | static_cast<uint32_t>(b1 & 0x3Fu);
            if (cp < 0x80u) return Utf8CheckResult::InvalidUtf8;  // overlong
            i += 2;
        } else if ((b0 & 0xF0u) == 0xE0u) {
            if (i + 2 >= n) return Utf8CheckResult::InvalidUtf8;
            const uint8_t b1 = static_cast<uint8_t>(s[i + 1]);
            const uint8_t b2 = static_cast<uint8_t>(s[i + 2]);
            if ((b1 & 0xC0u) != 0x80u || (b2 & 0xC0u) != 0x80u) {
                return Utf8CheckResult::InvalidUtf8;
            }
            cp = (static_cast<uint32_t>(b0 & 0x0Fu) << 12) |
                 (static_cast<uint32_t>(b1 & 0x3Fu) << 6) |
                 static_cast<uint32_t>(b2 & 0x3Fu);
            if (cp < 0x800u || (cp >= 0xD800u && cp <= 0xDFFFu)) {
                return Utf8CheckResult::InvalidUtf8;  // overlong or UTF-16 surrogate
            }
            i += 3;
        } else if ((b0 & 0xF8u) == 0xF0u) {
            if (i + 3 >= n) return Utf8CheckResult::InvalidUtf8;
            const uint8_t b1 = static_cast<uint8_t>(s[i + 1]);
            const uint8_t b2 = static_cast<uint8_t>(s[i + 2]);
            const uint8_t b3 = static_cast<uint8_t>(s[i + 3]);
            if ((b1 & 0xC0u) != 0x80u || (b2 & 0xC0u) != 0x80u || (b3 & 0xC0u) != 0x80u) {
                return Utf8CheckResult::InvalidUtf8;
            }
            cp = (static_cast<uint32_t>(b0 & 0x07u) << 18) |
                 (static_cast<uint32_t>(b1 & 0x3Fu) << 12) |
                 (static_cast<uint32_t>(b2 & 0x3Fu) << 6) |
                 static_cast<uint32_t>(b3 & 0x3Fu);
            if (cp < 0x10000u || cp > 0x10FFFFu) {
                return Utf8CheckResult::InvalidUtf8;  // overlong or > U+10FFFF
            }
            i += 4;
        } else {
            return Utf8CheckResult::InvalidUtf8;
        }

        if (is_unsafe_unicode_codepoint(cp)) {
            return Utf8CheckResult::UnsafeControlOrBidi;
        }
    }
    return Utf8CheckResult::Ok;
}

std::optional<NoticeRejectReason> check_text_safety(std::string_view s, bool require_printable_ascii) {
    if (has_control_chars(s)) {
        return NoticeRejectReason::ControlCharDetected;
    }
    if (require_printable_ascii) {
        if (!is_printable_ascii(s)) {
            return NoticeRejectReason::TitleNotPrintableAscii;
        }
    } else {
        const Utf8CheckResult utf8_res = validate_utf8_and_unicode_controls(s);
        if (utf8_res == Utf8CheckResult::InvalidUtf8) {
            return NoticeRejectReason::InvalidUtf8;
        }
        if (utf8_res == Utf8CheckResult::UnsafeControlOrBidi) {
            return NoticeRejectReason::UnsafeUnicodeControl;
        }
    }
    if (has_imgui_id_separator(s)) {
        return NoticeRejectReason::ImGuiInjectionDetected;
    }
    if (has_html_tag_chars(s)) {
        return NoticeRejectReason::HtmlTagDetected;
    }
    if (has_printf_specifier_char(s)) {
        return NoticeRejectReason::FormatSpecifierDetected;
    }
    return std::nullopt;
}

bool is_join_code_token(std::string_view s) {
    if (s.empty() || s.size() > 32) {
        return false;
    }
    for (unsigned char c : s) {
        const bool ok = (c >= 'A' && c <= 'Z') ||
                        (c >= 'a' && c <= 'z') ||
                        (c >= '0' && c <= '9') ||
                        c == '_' || c == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool is_valid_join_code_target(std::string_view s) {
    constexpr std::string_view kPrefix = "eod://join/";
    if (s.size() > kPrefix.size() && s.substr(0, kPrefix.size()) == kPrefix) {
        return is_join_code_token(s.substr(kPrefix.size()));
    }
    return is_join_code_token(s);
}

bool is_valid_open_tab_target(std::string_view s) {
    return s == "play" || s == "online" || s == "career" || s == "paint" ||
           s == "mods" || s == "settings" || s == "workshop";
}

bool is_valid_rsvp_target(std::string_view s) {
    if (s.empty() || s.size() > 64) {
        return false;
    }
    for (unsigned char c : s) {
        const bool ok = (c >= 'A' && c <= 'Z') ||
                        (c >= 'a' && c <= 'z') ||
                        (c >= '0' && c <= '9') ||
                        c == '.' || c == '_' || c == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool is_known_os(std::string_view os) {
    return os == "windows" || os == "macos" || os == "linux";
}

FeedApplyResult make_feed_error(FeedError err, std::string detail) {
    FeedApplyResult r;
    r.error = err;
    r.detail = std::move(detail);
    return r;
}

FeedApplyResult make_json_limit_feed_error(update_manifest::JsonLimitError err,
                                           std::string_view context) {
    if (err == update_manifest::JsonLimitError::PayloadTooLarge) {
        return make_feed_error(FeedError::PayloadTooLarge,
                               std::string(context) + " exceeds maximum allowed byte size");
    }
    return make_feed_error(FeedError::JsonDepthExceeded,
                           std::string(context) + " exceeds maximum allowed JSON nesting depth");
}

std::optional<RejectedNoticeInfo> validate_single_notice(
    const json &entry,
    size_t idx,
    std::set<std::string> &seen_ids,
    DevNotice &out) {
    auto reject = [&](NoticeRejectReason reason, std::string detail) -> RejectedNoticeInfo {
        return RejectedNoticeInfo{idx, reason, std::move(detail)};
    };

    if (!entry.is_object()) {
        return reject(NoticeRejectReason::InvalidObject, "notice entry is not a JSON object");
    }

    // id
    if (!entry.contains("id") || !entry.at("id").is_string()) {
        return reject(NoticeRejectReason::InvalidId, "missing id string");
    }
    const std::string id = entry.at("id").get<std::string>();
    if (has_imgui_id_separator(id)) {
        return reject(NoticeRejectReason::ImGuiInjectionDetected, "id contains ImGui ## separator");
    }
    if (id.empty() || id.size() > kMaxIdLen || !is_printable_ascii(id) ||
        has_html_tag_chars(id) || has_printf_specifier_char(id)) {
        return reject(NoticeRejectReason::InvalidId, "id is empty, too long, or contains unsafe chars");
    }
    if (!seen_ids.insert(id).second) {
        return reject(NoticeRejectReason::DuplicateId, "duplicate notice id: " + id);
    }

    // kind (optional, default "daily_motd")
    std::string kind = "daily_motd";
    if (entry.contains("kind")) {
        if (!entry.at("kind").is_string()) {
            return reject(NoticeRejectReason::InvalidKind, "kind must be a string");
        }
        kind = entry.at("kind").get<std::string>();
        if (kind.empty() || kind.size() > 32 || !is_printable_ascii(kind) ||
            has_imgui_id_separator(kind) || has_html_tag_chars(kind) || has_printf_specifier_char(kind)) {
            return reject(NoticeRejectReason::InvalidKind, "kind is invalid");
        }
    }

    // title: <= 64 printable ASCII, no control chars, no ##, no HTML tags, no '%'
    if (!entry.contains("title") || !entry.at("title").is_string()) {
        return reject(NoticeRejectReason::TitleEmptyOrTooLong, "missing title string");
    }
    const std::string title = entry.at("title").get<std::string>();
    if (title.empty() || title.size() > kMaxTitleLen) {
        return reject(NoticeRejectReason::TitleEmptyOrTooLong, "title must be 1..64 chars");
    }
    if (auto bad = check_text_safety(title, true); bad.has_value()) {
        return reject(*bad, "title failed safety check");
    }

    // body: <= 280 chars, valid UTF-8, no C0/C1/Bidi controls, no ##, no HTML tags, no '%'
    if (!entry.contains("body") || !entry.at("body").is_string()) {
        return reject(NoticeRejectReason::BodyEmptyOrTooLong, "missing body string");
    }
    const std::string body = entry.at("body").get<std::string>();
    if (body.empty() || body.size() > kMaxBodyLen) {
        return reject(NoticeRejectReason::BodyEmptyOrTooLong, "body must be 1..280 chars");
    }
    if (auto bad = check_text_safety(body, false); bad.has_value()) {
        return reject(*bad, "body failed safety check");
    }

    // cta_action: strict allowlist
    if (!entry.contains("cta_action") || !entry.at("cta_action").is_string()) {
        return reject(NoticeRejectReason::UnknownCtaAction, "missing cta_action string");
    }
    const auto cta_action = parse_cta_action(entry.at("cta_action").get<std::string>());
    if (!cta_action.has_value()) {
        return reject(NoticeRejectReason::UnknownCtaAction, "cta_action not in allowlist");
    }

    // cta_label (optional)
    std::string cta_label;
    if (entry.contains("cta_label")) {
        if (!entry.at("cta_label").is_string()) {
            return reject(NoticeRejectReason::InvalidCtaLabel, "cta_label must be a string");
        }
        cta_label = entry.at("cta_label").get<std::string>();
        if (cta_label.size() > kMaxCtaLabelLen) {
            return reject(NoticeRejectReason::InvalidCtaLabel, "cta_label exceeds max length");
        }
        if (auto bad = check_text_safety(cta_label, true); bad.has_value()) {
            return reject(*bad, "cta_label failed safety check");
        }
    }

    // cta_target / cta_url (strict per-CtaAction validation)
    std::string cta_target;
    if (entry.contains("cta_target")) {
        if (!entry.at("cta_target").is_string()) {
            return reject(NoticeRejectReason::InvalidCtaTarget, "cta_target must be a string");
        }
        cta_target = entry.at("cta_target").get<std::string>();
    } else if (entry.contains("cta_url")) {
        if (!entry.at("cta_url").is_string()) {
            return reject(NoticeRejectReason::InvalidCtaTarget, "cta_url must be a string");
        }
        cta_target = entry.at("cta_url").get<std::string>();
    }

    switch (*cta_action) {
        case CtaAction::OpenUrlHttps:
            if (!update_manifest::is_valid_https_url(cta_target) ||
                has_imgui_id_separator(cta_target)) {
                return reject(NoticeRejectReason::InvalidCtaUrl,
                              "open_url_https requires a valid https:// URL without ##");
            }
            break;
        case CtaAction::JoinCode:
            if (!is_valid_join_code_target(cta_target)) {
                return reject(NoticeRejectReason::InvalidCtaTarget,
                              "join_code requires [A-Za-z0-9_-]{1,32} or eod://join/[A-Za-z0-9_-]{1,32}");
            }
            break;
        case CtaAction::OpenTab:
            if (!is_valid_open_tab_target(cta_target)) {
                return reject(NoticeRejectReason::InvalidCtaTarget,
                              "open_tab target is not in strict tab allowlist");
            }
            break;
        case CtaAction::Update:
        case CtaAction::Dismiss:
            if (!cta_target.empty()) {
                return reject(NoticeRejectReason::InvalidCtaTarget,
                              "update/dismiss cta_target must be empty");
            }
            break;
        case CtaAction::Rsvp:
            if (!is_valid_rsvp_target(cta_target)) {
                return reject(NoticeRejectReason::InvalidCtaTarget,
                              "rsvp requires event ID matching [A-Za-z0-9._-]{1,64}");
            }
            break;
    }

    // os targeting (optional: string or array of strings; "all" or omitted => all OSes)
    std::vector<std::string> target_oses;
    if (entry.contains("os")) {
        const auto &os_field = entry.at("os");
        if (os_field.is_string()) {
            const std::string os_val = os_field.get<std::string>();
            if (os_val != "all") {
                if (!is_known_os(os_val)) {
                    return reject(NoticeRejectReason::InvalidTargetOs, "unknown os value: " + os_val);
                }
                target_oses.push_back(os_val);
            }
        } else if (os_field.is_array()) {
            bool all_flag = false;
            for (const auto &item : os_field) {
                if (!item.is_string()) {
                    return reject(NoticeRejectReason::InvalidTargetOs, "os array elements must be strings");
                }
                const std::string os_val = item.get<std::string>();
                if (os_val == "all") {
                    all_flag = true;
                } else if (is_known_os(os_val)) {
                    target_oses.push_back(os_val);
                } else {
                    return reject(NoticeRejectReason::InvalidTargetOs, "unknown os value: " + os_val);
                }
            }
            if (all_flag) {
                target_oses.clear();
            }
        } else {
            return reject(NoticeRejectReason::InvalidTargetOs, "os must be a string or array of strings");
        }
    }

    // min_version / max_version (optional semver)
    std::optional<SemVer> min_ver;
    std::optional<SemVer> max_ver;
    if (entry.contains("min_version") && !entry.at("min_version").is_null()) {
        if (!entry.at("min_version").is_string()) {
            return reject(NoticeRejectReason::InvalidVersionRange, "min_version must be a string");
        }
        min_ver = update_manifest::parse_semver(entry.at("min_version").get<std::string>());
        if (!min_ver.has_value()) {
            return reject(NoticeRejectReason::InvalidVersionRange, "invalid min_version semver");
        }
    }
    if (entry.contains("max_version") && !entry.at("max_version").is_null()) {
        if (!entry.at("max_version").is_string()) {
            return reject(NoticeRejectReason::InvalidVersionRange, "max_version must be a string");
        }
        max_ver = update_manifest::parse_semver(entry.at("max_version").get<std::string>());
        if (!max_ver.has_value()) {
            return reject(NoticeRejectReason::InvalidVersionRange, "invalid max_version semver");
        }
    }
    if (min_ver.has_value() && max_ver.has_value() && *max_ver < *min_ver) {
        return reject(NoticeRejectReason::InvalidVersionRange, "max_version < min_version");
    }

    // start_utc / end_utc (required ISO-8601 UTC)
    if (!entry.contains("start_utc") || !entry.at("start_utc").is_string() ||
        !entry.contains("end_utc") || !entry.at("end_utc").is_string()) {
        return reject(NoticeRejectReason::InvalidTimeWindow, "missing start_utc or end_utc string");
    }
    const std::string start_utc = entry.at("start_utc").get<std::string>();
    const std::string end_utc = entry.at("end_utc").get<std::string>();
    const auto start_epoch = parse_iso8601_utc(start_utc);
    const auto end_epoch = parse_iso8601_utc(end_utc);
    if (!start_epoch.has_value() || !end_epoch.has_value() || *end_epoch < *start_epoch) {
        return reject(NoticeRejectReason::InvalidTimeWindow, "invalid start_utc/end_utc window");
    }

    int32_t priority = 0;
    if (entry.contains("priority") && entry.at("priority").is_number_integer()) {
        priority = entry.at("priority").get<int32_t>();
    }

    std::string event_utc;
    int64_t event_utc_epoch = 0;
    if (entry.contains("event_utc") && !entry.at("event_utc").is_null()) {
        if (!entry.at("event_utc").is_string()) {
            return reject(NoticeRejectReason::InvalidTimeWindow, "event_utc must be a string");
        }
        event_utc = entry.at("event_utc").get<std::string>();
        const auto ev_epoch = parse_iso8601_utc(event_utc);
        if (!ev_epoch.has_value()) {
            return reject(NoticeRejectReason::InvalidTimeWindow, "invalid event_utc timestamp");
        }
        event_utc_epoch = *ev_epoch;
    }

    uint32_t rsvp_count = 0;
    if (entry.contains("rsvp_count") && entry.at("rsvp_count").is_number_unsigned()) {
        rsvp_count = entry.at("rsvp_count").get<uint32_t>();
    }

    out.id = id;
    out.kind = std::move(kind);
    out.title = title;
    out.body = body;
    out.cta_action = *cta_action;
    out.cta_label = std::move(cta_label);
    out.cta_target = std::move(cta_target);
    out.target_oses = std::move(target_oses);
    out.min_version = min_ver;
    out.max_version = max_ver;
    out.start_utc = start_utc;
    out.end_utc = end_utc;
    out.start_utc_epoch = *start_epoch;
    out.end_utc_epoch = *end_epoch;
    out.event_utc = std::move(event_utc);
    out.event_utc_epoch = event_utc_epoch;
    out.rsvp_count = rsvp_count;
    out.priority = priority;
    return std::nullopt;
}

}  // namespace

std::optional<CtaAction> parse_cta_action(std::string_view s) {
    if (s == "update") return CtaAction::Update;
    if (s == "join_code") return CtaAction::JoinCode;
    if (s == "open_tab") return CtaAction::OpenTab;
    if (s == "open_url_https") return CtaAction::OpenUrlHttps;
    if (s == "rsvp") return CtaAction::Rsvp;
    if (s == "dismiss") return CtaAction::Dismiss;
    return std::nullopt;
}

const char *cta_action_name(CtaAction action) {
    switch (action) {
        case CtaAction::Update: return "update";
        case CtaAction::JoinCode: return "join_code";
        case CtaAction::OpenTab: return "open_tab";
        case CtaAction::OpenUrlHttps: return "open_url_https";
        case CtaAction::Rsvp: return "rsvp";
        case CtaAction::Dismiss: return "dismiss";
    }
    return "unknown";
}

std::optional<int64_t> parse_iso8601_utc(std::string_view s) {
    // Strict format: YYYY-MM-DDTHH:MM:SSZ (20 chars)
    if (s.size() != 20) {
        return std::nullopt;
    }
    if (s[4] != '-' || s[7] != '-' || s[10] != 'T' ||
        s[13] != ':' || s[16] != ':' || s[19] != 'Z') {
        return std::nullopt;
    }
    int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
    if (!parse_fixed_digits(s, 0, 4, year) ||
        !parse_fixed_digits(s, 5, 2, month) ||
        !parse_fixed_digits(s, 8, 2, day) ||
        !parse_fixed_digits(s, 11, 2, hour) ||
        !parse_fixed_digits(s, 14, 2, minute) ||
        !parse_fixed_digits(s, 17, 2, second)) {
        return std::nullopt;
    }
    if (year < 1970 || year > 9999) return std::nullopt;
    if (month < 1 || month > 12) return std::nullopt;
    if (day < 1 || day > days_in_month(year, month)) return std::nullopt;
    if (hour < 0 || hour > 23) return std::nullopt;
    if (minute < 0 || minute > 59) return std::nullopt;
    if (second < 0 || second > 59) return std::nullopt;

    const int64_t days = days_from_civil(year, static_cast<unsigned>(month), static_cast<unsigned>(day));
    return days * 86400LL + static_cast<int64_t>(hour) * 3600LL +
           static_cast<int64_t>(minute) * 60LL + static_cast<int64_t>(second);
}

bool is_valid_safe_utf8(std::string_view s) {
    return validate_utf8_and_unicode_controls(s) == Utf8CheckResult::Ok;
}

int local_utc_offset_seconds(int64_t utc_epoch) {
    const int64_t effective_epoch =
        (utc_epoch > 0) ? utc_epoch : static_cast<int64_t>(std::time(nullptr));
    const std::time_t tt = static_cast<std::time_t>(effective_epoch);
    std::tm local_tm{};
#ifdef _WIN32
    if (localtime_s(&local_tm, &tt) != 0) return 0;
    std::tm utc_tm{};
    if (gmtime_s(&utc_tm, &tt) != 0) return 0;
    const int64_t local_days = days_from_civil(
        local_tm.tm_year + 1900,
        static_cast<unsigned>(local_tm.tm_mon + 1),
        static_cast<unsigned>(local_tm.tm_mday));
    const int64_t utc_days = days_from_civil(
        utc_tm.tm_year + 1900,
        static_cast<unsigned>(utc_tm.tm_mon + 1),
        static_cast<unsigned>(utc_tm.tm_mday));
    const int64_t local_sec = local_days * 86400LL +
                              static_cast<int64_t>(local_tm.tm_hour) * 3600LL +
                              static_cast<int64_t>(local_tm.tm_min) * 60LL +
                              static_cast<int64_t>(local_tm.tm_sec);
    const int64_t utc_sec = utc_days * 86400LL +
                            static_cast<int64_t>(utc_tm.tm_hour) * 3600LL +
                            static_cast<int64_t>(utc_tm.tm_min) * 60LL +
                            static_cast<int64_t>(utc_tm.tm_sec);
    return static_cast<int>(local_sec - utc_sec);
#else
    if (localtime_r(&tt, &local_tm) == nullptr) return 0;
    return static_cast<int>(local_tm.tm_gmtoff);
#endif
}

std::string format_event_countdown_local(const DevNotice &notice,
                                         int64_t now_utc_epoch,
                                         int local_tz_offset_sec,
                                         bool &out_is_live,
                                         std::string &out_join_uri) {
    out_is_live = false;
    out_join_uri.clear();

    if (now_utc_epoch <= 0) {
        now_utc_epoch = static_cast<int64_t>(std::time(nullptr));
    }

    const int64_t ev = (notice.event_utc_epoch > 0) ? notice.event_utc_epoch : notice.start_utc_epoch;
    const int64_t local_sec = ev + static_cast<int64_t>(local_tz_offset_sec);
    int64_t day_sec = local_sec % 86400;
    if (day_sec < 0) day_sec += 86400;
    const int hh = static_cast<int>(day_sec / 3600);
    const int mm = static_cast<int>((day_sec % 3600) / 60);

    char time_buf[16];
    std::snprintf(time_buf, sizeof(time_buf), "%02d:%02d", hh, mm);

    if (now_utc_epoch >= ev) {
        out_is_live = true;
        if (notice.cta_target.rfind("eod://join/", 0) == 0) {
            out_join_uri = notice.cta_target;
        } else if (!notice.cta_target.empty()) {
            out_join_uri = "eod://join/" + notice.cta_target;
        }
        return std::string("LIVE NOW (") + time_buf + ") — RSVP: " + std::to_string(notice.rsvp_count) + " — Join";
    }

    const int64_t rem = ev - now_utc_epoch;
    const int64_t rem_h = rem / 3600;
    const int64_t rem_m = (rem % 3600) / 60;
    return std::string("Starts ") + time_buf + " local (in " + std::to_string(rem_h) + "h " +
           std::to_string(rem_m) + "m) — RSVP: " + std::to_string(notice.rsvp_count);
}

FeedApplyResult DevNoticeCache::apply_signed_feed(
    std::string_view payload_json,
    std::string_view ed25519_sig,
    const std::array<uint8_t, 32> &pubkey,
    Ed25519VerifyFn verify_fn) {
    if (verify_fn == nullptr) {
        return make_feed_error(FeedError::NullVerifier, "Ed25519 verifier callback is null");
    }
    const update_manifest::JsonLimitError lim =
        update_manifest::check_json_limits(payload_json, kMaxNoticeFeedBytes, kMaxNoticeJsonDepth);
    if (lim != update_manifest::JsonLimitError::Ok) {
        return make_json_limit_feed_error(lim, "notice feed payload");
    }
    if (ed25519_sig.empty()) {
        return make_feed_error(FeedError::MissingSignature, "ed25519_sig is empty");
    }
    std::array<uint8_t, 64> sig_bytes{};
    if (!update_manifest::decode_ed25519_sig(ed25519_sig, sig_bytes)) {
        return make_feed_error(FeedError::InvalidSignatureFormat, "ed25519_sig is not valid 64-byte hex or base64");
    }
    static const uint8_t kEmpty = 0;
    const uint8_t *msg_ptr =
        payload_json.empty() ? &kEmpty : reinterpret_cast<const uint8_t *>(payload_json.data());
    if (!verify_fn(msg_ptr, payload_json.size(), sig_bytes.data(), pubkey.data())) {
        return make_feed_error(FeedError::SignatureVerificationFailed, "Ed25519 signature verification failed");
    }

    const json doc = json::parse(payload_json.begin(), payload_json.end(), nullptr, false);
    if (doc.is_discarded() || !doc.is_object()) {
        return make_feed_error(FeedError::InvalidJson, "feed payload is not a valid JSON object");
    }
    if (!doc.contains("notices") || !doc.at("notices").is_array()) {
        return make_feed_error(FeedError::MissingNoticesArray, "feed payload missing notices array");
    }

    const auto &arr = doc.at("notices");
    if (arr.size() > kMaxNotices) {
        return make_feed_error(FeedError::TooManyNotices, "notices array exceeds maximum allowed entries");
    }

    std::vector<DevNotice> next_notices;
    std::set<std::string> seen_ids;
    FeedApplyResult result;
    result.error = FeedError::Ok;

    for (size_t i = 0; i < arr.size(); ++i) {
        DevNotice parsed;
        auto rej = validate_single_notice(arr[i], i, seen_ids, parsed);
        if (rej.has_value()) {
            result.rejected.push_back(std::move(*rej));
        } else {
            next_notices.push_back(std::move(parsed));
        }
    }

    std::sort(next_notices.begin(), next_notices.end(),
              [](const DevNotice &a, const DevNotice &b) {
                  if (a.priority != b.priority) return a.priority > b.priority;
                  return std::tie(a.start_utc_epoch, a.id) < std::tie(b.start_utc_epoch, b.id);
              });

    cached_notices_ = std::move(next_notices);
    result.accepted_count = cached_notices_.size();
    return result;
}

FeedApplyResult DevNoticeCache::apply_signed_feed_envelope(
    std::string_view envelope_json,
    const std::array<uint8_t, 32> &pubkey,
    Ed25519VerifyFn verify_fn) {
    if (verify_fn == nullptr) {
        return make_feed_error(FeedError::NullVerifier, "Ed25519 verifier callback is null");
    }
    const update_manifest::JsonLimitError lim =
        update_manifest::check_json_limits(envelope_json, kMaxNoticeFeedBytes, kMaxNoticeJsonDepth);
    if (lim != update_manifest::JsonLimitError::Ok) {
        return make_json_limit_feed_error(lim, "notice feed envelope");
    }
    const json env = json::parse(envelope_json.begin(), envelope_json.end(), nullptr, false);
    if (env.is_discarded() || !env.is_object()) {
        return make_feed_error(FeedError::InvalidEnvelope, "signed envelope is not a valid JSON object");
    }
    if (!env.contains("ed25519_sig") || !env.at("ed25519_sig").is_string() ||
        env.at("ed25519_sig").get_ref<const std::string &>().empty()) {
        return make_feed_error(FeedError::MissingSignature, "signed envelope missing non-empty ed25519_sig");
    }
    if (!env.contains("payload_json") || !env.at("payload_json").is_string() ||
        env.at("payload_json").get_ref<const std::string &>().empty()) {
        return make_feed_error(FeedError::InvalidEnvelope, "signed envelope missing non-empty payload_json");
    }

    const std::string &payload_json = env.at("payload_json").get_ref<const std::string &>();
    const std::string &sig = env.at("ed25519_sig").get_ref<const std::string &>();
    return apply_signed_feed(payload_json, sig, pubkey, verify_fn);
}

std::vector<DevNotice> DevNoticeCache::query_active_notices(
    const ClientTarget &target,
    std::string_view now_utc_iso) const {
    const auto now_epoch = parse_iso8601_utc(now_utc_iso);
    if (!now_epoch.has_value()) {
        return {};
    }
    return query_active_notices_epoch(target, *now_epoch);
}

std::vector<DevNotice> DevNoticeCache::query_active_notices_epoch(
    const ClientTarget &target,
    int64_t now_utc_epoch) const {
    std::vector<DevNotice> out;
    for (const auto &n : cached_notices_) {
        if (is_dismissed(n.id)) {
            continue;
        }
        if (!n.target_oses.empty()) {
            const bool os_match = std::find(n.target_oses.begin(), n.target_oses.end(), target.os) !=
                                  n.target_oses.end();
            if (!os_match) {
                continue;
            }
        }
        if (n.min_version.has_value() && target.version < *n.min_version) {
            continue;
        }
        if (n.max_version.has_value() && target.version > *n.max_version) {
            continue;
        }
        if (now_utc_epoch < n.start_utc_epoch || now_utc_epoch > n.end_utc_epoch) {
            continue;
        }
        out.push_back(n);
    }
    return out;
}

void DevNoticeCache::dismiss(std::string_view id) {
    if (id.empty() || id.size() > kMaxIdLen || !is_printable_ascii(id) ||
        has_imgui_id_separator(id) || has_html_tag_chars(id) || has_printf_specifier_char(id)) {
        return;
    }
    if (dismissed_ids_.size() >= kMaxDismissedIds &&
        dismissed_ids_.find(std::string(id)) == dismissed_ids_.end()) {
        return;
    }
    dismissed_ids_.emplace(id);
}

bool DevNoticeCache::is_dismissed(std::string_view id) const {
    return dismissed_ids_.find(std::string(id)) != dismissed_ids_.end();
}

std::string DevNoticeCache::serialize_dismissed_json() const {
    json j = json::array();
    for (const auto &id : dismissed_ids_) {
        j.push_back(id);
    }
    return j.dump();
}

bool DevNoticeCache::load_dismissed_json(std::string_view json_str) {
    const update_manifest::JsonLimitError lim =
        update_manifest::check_json_limits(json_str, kMaxNoticeFeedBytes, kMaxNoticeJsonDepth);
    if (lim != update_manifest::JsonLimitError::Ok) {
        return false;
    }
    const json j = json::parse(json_str.begin(), json_str.end(), nullptr, false);
    if (j.is_discarded() || !j.is_array() || j.size() > kMaxDismissedIds) {
        return false;
    }
    std::set<std::string> next;
    for (const auto &item : j) {
        if (!item.is_string()) {
            return false;
        }
        const std::string id = item.get<std::string>();
        if (id.empty() || id.size() > kMaxIdLen || !is_printable_ascii(id) ||
            has_imgui_id_separator(id) || has_html_tag_chars(id) || has_printf_specifier_char(id)) {
            return false;
        }
        next.insert(id);
    }
    dismissed_ids_ = std::move(next);
    return true;
}

const char *feed_error_name(FeedError err) {
    switch (err) {
        case FeedError::Ok: return "Ok";
        case FeedError::NullVerifier: return "NullVerifier";
        case FeedError::PayloadTooLarge: return "PayloadTooLarge";
        case FeedError::JsonDepthExceeded: return "JsonDepthExceeded";
        case FeedError::MissingSignature: return "MissingSignature";
        case FeedError::InvalidSignatureFormat: return "InvalidSignatureFormat";
        case FeedError::SignatureVerificationFailed: return "SignatureVerificationFailed";
        case FeedError::InvalidEnvelope: return "InvalidEnvelope";
        case FeedError::InvalidJson: return "InvalidJson";
        case FeedError::MissingNoticesArray: return "MissingNoticesArray";
        case FeedError::TooManyNotices: return "TooManyNotices";
    }
    return "Unknown";
}

const char *reject_reason_name(NoticeRejectReason reason) {
    switch (reason) {
        case NoticeRejectReason::InvalidObject: return "InvalidObject";
        case NoticeRejectReason::InvalidId: return "InvalidId";
        case NoticeRejectReason::InvalidKind: return "InvalidKind";
        case NoticeRejectReason::TitleEmptyOrTooLong: return "TitleEmptyOrTooLong";
        case NoticeRejectReason::TitleNotPrintableAscii: return "TitleNotPrintableAscii";
        case NoticeRejectReason::BodyEmptyOrTooLong: return "BodyEmptyOrTooLong";
        case NoticeRejectReason::ControlCharDetected: return "ControlCharDetected";
        case NoticeRejectReason::InvalidUtf8: return "InvalidUtf8";
        case NoticeRejectReason::UnsafeUnicodeControl: return "UnsafeUnicodeControl";
        case NoticeRejectReason::ImGuiInjectionDetected: return "ImGuiInjectionDetected";
        case NoticeRejectReason::HtmlTagDetected: return "HtmlTagDetected";
        case NoticeRejectReason::FormatSpecifierDetected: return "FormatSpecifierDetected";
        case NoticeRejectReason::UnknownCtaAction: return "UnknownCtaAction";
        case NoticeRejectReason::InvalidCtaLabel: return "InvalidCtaLabel";
        case NoticeRejectReason::InvalidCtaUrl: return "InvalidCtaUrl";
        case NoticeRejectReason::InvalidCtaTarget: return "InvalidCtaTarget";
        case NoticeRejectReason::InvalidTargetOs: return "InvalidTargetOs";
        case NoticeRejectReason::InvalidVersionRange: return "InvalidVersionRange";
        case NoticeRejectReason::InvalidTimeWindow: return "InvalidTimeWindow";
        case NoticeRejectReason::DuplicateId: return "DuplicateId";
    }
    return "Unknown";
}

}  // namespace eod::dev_notice
