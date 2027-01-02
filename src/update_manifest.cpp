#include "update_manifest.h"

#include <algorithm>
#include <cctype>
#include <limits>
#include <set>
#include <tuple>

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

namespace eod::update_manifest {
namespace {

using json = nlohmann::json;

bool is_ascii_digit(char c) {
    return c >= '0' && c <= '9';
}

bool is_printable_ascii_no_ctrl(std::string_view s) {
    for (unsigned char c : s) {
        if (c < 0x20 || c >= 0x7F) {
            return false;
        }
    }
    return true;
}

bool parse_u32_strict(std::string_view s, uint32_t &out) {
    if (s.empty() || s.size() > 10) {
        return false;
    }
    uint64_t val = 0;
    for (char c : s) {
        if (!is_ascii_digit(c)) {
            return false;
        }
        val = val * 10u + static_cast<uint64_t>(c - '0');
        if (val > std::numeric_limits<uint32_t>::max()) {
            return false;
        }
    }
    out = static_cast<uint32_t>(val);
    return true;
}

int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
}

int b64_value(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return 26 + (c - 'a');
    if (c >= '0' && c <= '9') return 52 + (c - '0');
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

bool decode_b64_exact_64(std::string_view s, std::array<uint8_t, 64> &out) {
    // 64 bytes -> 86 base64 chars (unpadded) or 88 chars ending with "==".
    if (s.size() == 88) {
        if (s[86] != '=' || s[87] != '=') {
            return false;
        }
        s = s.substr(0, 86);
    } else if (s.size() != 86) {
        return false;
    }

    size_t out_idx = 0;
    for (size_t i = 0; i < 84; i += 4) {
        const int v0 = b64_value(s[i]);
        const int v1 = b64_value(s[i + 1]);
        const int v2 = b64_value(s[i + 2]);
        const int v3 = b64_value(s[i + 3]);
        if (v0 < 0 || v1 < 0 || v2 < 0 || v3 < 0) {
            return false;
        }
        const uint32_t triple = (static_cast<uint32_t>(v0) << 18) |
                                (static_cast<uint32_t>(v1) << 12) |
                                (static_cast<uint32_t>(v2) << 6) |
                                static_cast<uint32_t>(v3);
        out[out_idx++] = static_cast<uint8_t>((triple >> 16) & 0xFFu);
        out[out_idx++] = static_cast<uint8_t>((triple >> 8) & 0xFFu);
        out[out_idx++] = static_cast<uint8_t>(triple & 0xFFu);
    }

    // Final 2 chars -> 1 byte (4 trailing bits MUST be zero).
    const int v0 = b64_value(s[84]);
    const int v1 = b64_value(s[85]);
    if (v0 < 0 || v1 < 0) {
        return false;
    }
    if ((v1 & 0x0F) != 0) {
        return false;
    }
    out[out_idx++] = static_cast<uint8_t>((v0 << 2) | (v1 >> 4));
    return out_idx == 64;
}

bool extract_positive_u64(const json &obj, const char *key, uint64_t &out) {
    if (!obj.contains(key)) {
        return false;
    }
    const auto &v = obj.at(key);
    if (v.is_number_unsigned()) {
        const uint64_t n = v.get<uint64_t>();
        if (n == 0) return false;
        out = n;
        return true;
    }
    if (v.is_number_integer()) {
        const int64_t n = v.get<int64_t>();
        if (n <= 0) return false;
        out = static_cast<uint64_t>(n);
        return true;
    }
    return false;
}

bool is_safe_identifier(std::string_view s) {
    if (s.empty() || s.size() > 128) {
        return false;
    }
    for (unsigned char c : s) {
        if (c <= 0x20 || c >= 0x7F || c == '/' || c == '\\' || c == ':') {
            return false;
        }
    }
    return s != "." && s != "..";
}

std::string ascii_to_lower(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if (c >= 'A' && c <= 'Z') {
            out.push_back(static_cast<char>(c - 'A' + 'a'));
        } else {
            out.push_back(static_cast<char>(c));
        }
    }
    return out;
}

bool is_windows_reserved_device_name(std::string_view seg) {
    const size_t dot = seg.find('.');
    const std::string_view stem = (dot == std::string_view::npos) ? seg : seg.substr(0, dot);
    if (stem.size() != 3 && stem.size() != 4) {
        return false;
    }
    char up[4] = {0, 0, 0, 0};
    for (size_t i = 0; i < stem.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(stem[i]);
        up[i] = (c >= 'a' && c <= 'z') ? static_cast<char>(c - 'a' + 'A') : static_cast<char>(c);
    }
    const std::string_view u(up, stem.size());
    if (stem.size() == 3) {
        return u == "CON" || u == "PRN" || u == "AUX" || u == "NUL";
    }
    // stem.size() == 4: COM1..COM9, LPT1..LPT9
    const bool is_com_or_lpt = (u.substr(0, 3) == "COM" || u.substr(0, 3) == "LPT");
    return is_com_or_lpt && (up[3] >= '1' && up[3] <= '9');
}

bool checked_add_u64(uint64_t a, uint64_t b, uint64_t &out) {
    if (b > std::numeric_limits<uint64_t>::max() - a) {
        return false;
    }
    out = a + b;
    return true;
}

ManifestResult make_error(ManifestError err, std::string detail) {
    ManifestResult r;
    r.error = err;
    r.detail = std::move(detail);
    return r;
}

ManifestResult make_json_limit_error(JsonLimitError err, std::string_view context) {
    if (err == JsonLimitError::PayloadTooLarge) {
        return make_error(ManifestError::PayloadTooLarge,
                          std::string(context) + " exceeds maximum allowed byte size");
    }
    return make_error(ManifestError::JsonDepthExceeded,
                      std::string(context) + " exceeds maximum allowed JSON nesting depth");
}

ManifestResult validate_binary_entry(const json &entry,
                                     std::optional<std::string_view> fallback_key,
                                     BinaryArtifact &out) {
    if (!entry.is_object()) {
        return make_error(ManifestError::InvalidBinaryEntry, "binary entry must be a JSON object");
    }

    std::string os;
    std::string arch;
    if (entry.contains("os") && entry.at("os").is_string()) {
        os = entry.at("os").get<std::string>();
    }
    if (entry.contains("arch") && entry.at("arch").is_string()) {
        arch = entry.at("arch").get<std::string>();
    }
    if ((os.empty() || arch.empty()) && fallback_key.has_value()) {
        const size_t dash = fallback_key->find('-');
        if (dash != std::string_view::npos && dash > 0 && dash + 1 < fallback_key->size()) {
            if (os.empty()) os = std::string(fallback_key->substr(0, dash));
            if (arch.empty()) arch = std::string(fallback_key->substr(dash + 1));
        }
    }

    if (!is_safe_identifier(os) || !is_safe_identifier(arch)) {
        return make_error(ManifestError::InvalidBinaryEntry, "binary entry has missing or invalid os/arch");
    }

    if (!entry.contains("url") || !entry.at("url").is_string()) {
        return make_error(ManifestError::NonHttpsUrlRejected, "binary entry missing url string");
    }
    const std::string url = entry.at("url").get<std::string>();
    if (!is_valid_https_url(url)) {
        return make_error(ManifestError::NonHttpsUrlRejected, "binary url must be a valid https:// URL");
    }

    if (!entry.contains("sha256") || !entry.at("sha256").is_string()) {
        return make_error(ManifestError::InvalidSha256Rejected, "binary entry missing sha256 string");
    }
    const std::string sha256 = entry.at("sha256").get<std::string>();
    if (!is_valid_sha256_hex(sha256)) {
        return make_error(ManifestError::InvalidSha256Rejected, "binary sha256 must be 64 lowercase hex chars");
    }

    uint64_t size = 0;
    if (!extract_positive_u64(entry, "size", size)) {
        return make_error(ManifestError::InvalidSizeRejected, "binary size must be a positive integer");
    }

    out.os = std::move(os);
    out.arch = std::move(arch);
    out.url = std::move(url);
    out.sha256 = std::move(sha256);
    out.size = size;
    return ManifestResult{};
}

ManifestResult parse_verified_manifest_payload(std::string_view payload_json,
                                               std::optional<SemVer> current_version) {
    const JsonLimitError lim = check_json_limits(payload_json, kMaxManifestBytes, kMaxJsonNestingDepth);
    if (lim != JsonLimitError::Ok) {
        return make_json_limit_error(lim, "manifest payload");
    }

    const json doc = json::parse(payload_json.begin(), payload_json.end(), nullptr, false);
    if (doc.is_discarded() || !doc.is_object()) {
        return make_error(ManifestError::InvalidJson, "manifest payload is not a valid JSON object");
    }

    if (!doc.contains("version") || !doc.at("version").is_string()) {
        return make_error(ManifestError::InvalidVersion, "manifest missing version string");
    }
    const auto version = parse_semver(doc.at("version").get<std::string>());
    if (!version.has_value()) {
        return make_error(ManifestError::InvalidVersion, "manifest version is not valid semver");
    }

    if (!doc.contains("min_required_version") || !doc.at("min_required_version").is_string()) {
        return make_error(ManifestError::InvalidMinRequiredVersion, "manifest missing min_required_version string");
    }
    const auto min_req = parse_semver(doc.at("min_required_version").get<std::string>());
    if (!min_req.has_value()) {
        return make_error(ManifestError::InvalidMinRequiredVersion, "min_required_version is not valid semver");
    }

    if (*version < *min_req) {
        return make_error(ManifestError::InvalidVersionOrder,
                          "manifest version must be >= min_required_version");
    }
    if (current_version.has_value() && *version <= *current_version) {
        return make_error(ManifestError::DowngradeRejected,
                          "manifest version must be strictly greater than current client version");
    }

    ReleaseManifest manifest;
    manifest.version = *version;
    manifest.min_required_version = *min_req;

    if (!doc.contains("binaries")) {
        return make_error(ManifestError::MissingOrInvalidBinaries, "manifest missing binaries");
    }
    const auto &bins = doc.at("binaries");
    std::set<std::pair<std::string, std::string>> seen_targets;

    if (bins.is_array()) {
        if (bins.empty() || bins.size() > kMaxBinaries) {
            return make_error(ManifestError::MissingOrInvalidBinaries, "binaries array is empty or exceeds max entries");
        }
        for (const auto &entry : bins) {
            BinaryArtifact art;
            ManifestResult vr = validate_binary_entry(entry, std::nullopt, art);
            if (vr.error != ManifestError::Ok) {
                return vr;
            }
            if (!seen_targets.emplace(art.os, art.arch).second) {
                return make_error(ManifestError::DuplicateEntryRejected, "duplicate binary os/arch target");
            }
            manifest.binaries.push_back(std::move(art));
        }
    } else if (bins.is_object()) {
        if (bins.empty() || bins.size() > kMaxBinaries) {
            return make_error(ManifestError::MissingOrInvalidBinaries, "binaries object is empty or exceeds max entries");
        }
        for (auto it = bins.begin(); it != bins.end(); ++it) {
            BinaryArtifact art;
            ManifestResult vr = validate_binary_entry(it.value(), it.key(), art);
            if (vr.error != ManifestError::Ok) {
                return vr;
            }
            if (!seen_targets.emplace(art.os, art.arch).second) {
                return make_error(ManifestError::DuplicateEntryRejected, "duplicate binary os/arch target");
            }
            manifest.binaries.push_back(std::move(art));
        }
    } else {
        return make_error(ManifestError::MissingOrInvalidBinaries, "binaries must be an array or object");
    }

    uint64_t total_content_bytes = 0;
    if (doc.contains("content_files")) {
        const auto &cf = doc.at("content_files");
        if (!cf.is_array()) {
            return make_error(ManifestError::InvalidContentFiles, "content_files must be a JSON array");
        }
        if (cf.size() > kMaxContentFiles) {
            return make_error(ManifestError::InvalidContentFiles, "content_files exceeds maximum allowed entries");
        }
        std::set<std::string> seen_ids;
        std::set<std::string> seen_paths_lower;
        for (const auto &entry : cf) {
            if (!entry.is_object()) {
                return make_error(ManifestError::InvalidContentEntry, "content_files entry must be a JSON object");
            }
            if (!entry.contains("id") || !entry.at("id").is_string() ||
                !entry.contains("vfs_layer") || !entry.at("vfs_layer").is_string() ||
                !entry.contains("rel_path") || !entry.at("rel_path").is_string() ||
                !entry.contains("url") || !entry.at("url").is_string() ||
                !entry.contains("sha256") || !entry.at("sha256").is_string()) {
                return make_error(ManifestError::InvalidContentEntry, "content_files entry missing required string fields");
            }

            ContentFileEntry cfe;
            cfe.id = entry.at("id").get<std::string>();
            cfe.vfs_layer = entry.at("vfs_layer").get<std::string>();
            cfe.rel_path = entry.at("rel_path").get<std::string>();
            cfe.url = entry.at("url").get<std::string>();
            cfe.sha256 = entry.at("sha256").get<std::string>();

            if (!is_safe_identifier(cfe.id) || !is_safe_identifier(cfe.vfs_layer)) {
                return make_error(ManifestError::InvalidContentEntry, "content_files entry has invalid id or vfs_layer");
            }
            if (!is_safe_relative_path(cfe.rel_path)) {
                return make_error(ManifestError::PathTraversalRejected, "unsafe rel_path rejected: " + cfe.rel_path);
            }
            if (!is_valid_https_url(cfe.url)) {
                return make_error(ManifestError::NonHttpsUrlRejected, "content_files url must be a valid https:// URL");
            }
            if (!is_valid_sha256_hex(cfe.sha256)) {
                return make_error(ManifestError::InvalidSha256Rejected, "content_files sha256 must be 64 lowercase hex chars");
            }
            if (!extract_positive_u64(entry, "size", cfe.size)) {
                return make_error(ManifestError::InvalidSizeRejected, "content_files size must be a positive integer");
            }
            if (!checked_add_u64(total_content_bytes, cfe.size, total_content_bytes)) {
                return make_error(ManifestError::InvalidSizeRejected, "content_files total size overflows uint64_t");
            }
            if (!seen_ids.insert(cfe.id).second ||
                !seen_paths_lower.insert(ascii_to_lower(cfe.rel_path)).second) {
                return make_error(ManifestError::DuplicateEntryRejected, "duplicate content_files id or case-insensitive rel_path");
            }
            manifest.content_files.push_back(std::move(cfe));
        }
    }

    // Verify that no binary + all content_files sum can overflow uint64_t.
    for (const auto &bin : manifest.binaries) {
        uint64_t combined = 0;
        if (!checked_add_u64(bin.size, total_content_bytes, combined)) {
            return make_error(ManifestError::InvalidSizeRejected, "manifest total download size overflows uint64_t");
        }
    }

    if (doc.contains("highlights")) {
        const auto &hl = doc.at("highlights");
        if (!hl.is_array()) {
            return make_error(ManifestError::InvalidHighlights, "highlights must be a JSON array");
        }
        if (hl.size() > kMaxHighlights) {
            return make_error(ManifestError::InvalidHighlights, "highlights exceeds maximum allowed entries");
        }
        for (const auto &item : hl) {
            if (!item.is_string()) {
                return make_error(ManifestError::InvalidHighlights, "highlights entries must be strings");
            }
            std::string s = item.get<std::string>();
            if (!is_printable_ascii_no_ctrl(s)) {
                return make_error(ManifestError::InvalidHighlights, "highlights contains control characters");
            }
            manifest.highlights.push_back(std::move(s));
        }
    }

    std::sort(manifest.binaries.begin(), manifest.binaries.end(),
              [](const BinaryArtifact &a, const BinaryArtifact &b) {
                  return std::tie(a.os, a.arch) < std::tie(b.os, b.arch);
              });
    std::sort(manifest.content_files.begin(), manifest.content_files.end(),
              [](const ContentFileEntry &a, const ContentFileEntry &b) {
                  return std::tie(a.rel_path, a.id) < std::tie(b.rel_path, b.id);
              });

    ManifestResult ok;
    ok.error = ManifestError::Ok;
    ok.manifest = std::move(manifest);
    return ok;
}

}  // namespace

bool default_ed25519_verify(const uint8_t *msg,
                            size_t msg_len,
                            const uint8_t sig[64],
                            const uint8_t pubkey[32]) {
    if (sig == nullptr || pubkey == nullptr) {
        return false;
    }
    if (msg == nullptr && msg_len > 0) {
        return false;
    }
    static const uint8_t kEmpty = 0;
    const uint8_t *data = (msg_len == 0) ? &kEmpty : msg;
    return crypto_ed25519_check(sig, pubkey, data, msg_len) == 0;
}

std::string SemVer::to_string() const {
    return std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
}

std::optional<SemVer> parse_semver(std::string_view s) {
    if (s.empty()) {
        return std::nullopt;
    }
    const size_t dot1 = s.find('.');
    if (dot1 == std::string_view::npos) {
        return std::nullopt;
    }
    const std::string_view major_sv = s.substr(0, dot1);
    const std::string_view rest = s.substr(dot1 + 1);
    const size_t dot2 = rest.find('.');

    uint32_t major = 0;
    uint32_t minor = 0;
    uint32_t patch = 0;

    if (!parse_u32_strict(major_sv, major)) {
        return std::nullopt;
    }
    if (dot2 == std::string_view::npos) {
        if (!parse_u32_strict(rest, minor)) {
            return std::nullopt;
        }
        patch = 0;
    } else {
        const std::string_view minor_sv = rest.substr(0, dot2);
        const std::string_view patch_sv = rest.substr(dot2 + 1);
        if (patch_sv.find('.') != std::string_view::npos) {
            return std::nullopt;
        }
        if (!parse_u32_strict(minor_sv, minor) || !parse_u32_strict(patch_sv, patch)) {
            return std::nullopt;
        }
    }
    return SemVer{major, minor, patch};
}

bool is_valid_sha256_hex(std::string_view s) {
    if (s.size() != 64) {
        return false;
    }
    for (char c : s) {
        const bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool is_valid_https_url(std::string_view url) {
    constexpr std::string_view kPrefix = "https://";
    if (url.size() <= kPrefix.size() || url.substr(0, kPrefix.size()) != kPrefix) {
        return false;
    }
    for (unsigned char c : url) {
        if (c <= 0x20 || c >= 0x7F || c == '<' || c == '>' || c == '\\') {
            return false;
        }
    }
    const std::string_view after_scheme = url.substr(kPrefix.size());
    const size_t authority_end = after_scheme.find_first_of("/?#");
    const std::string_view authority =
        (authority_end == std::string_view::npos) ? after_scheme : after_scheme.substr(0, authority_end);
    if (authority.empty() || authority.find('@') != std::string_view::npos) {
        return false;
    }
    const size_t colon = authority.find(':');
    const std::string_view host = (colon == std::string_view::npos) ? authority : authority.substr(0, colon);
    if (host.empty() || host.front() == '.' || host.back() == '.') {
        return false;
    }
    return true;
}

JsonLimitError check_json_limits(std::string_view raw, size_t max_bytes, size_t max_depth) {
    if (raw.size() > max_bytes) {
        return JsonLimitError::PayloadTooLarge;
    }
    bool in_string = false;
    bool escaped = false;
    size_t depth = 0;
    for (char c : raw) {
        if (in_string) {
            if (escaped) {
                escaped = false;
            } else if (c == '\\') {
                escaped = true;
            } else if (c == '"') {
                in_string = false;
            }
            continue;
        }
        if (c == '"') {
            in_string = true;
        } else if (c == '{' || c == '[') {
            ++depth;
            if (depth > max_depth) {
                return JsonLimitError::JsonDepthExceeded;
            }
        } else if (c == '}' || c == ']') {
            if (depth > 0) {
                --depth;
            }
        }
    }
    return JsonLimitError::Ok;
}

bool is_safe_relative_path(std::string_view rel_path) {
    constexpr size_t kMaxRelativePathLen = 240u;
    if (rel_path.empty() || rel_path.size() > kMaxRelativePathLen) {
        return false;
    }
    if (rel_path.front() == '/' || rel_path.back() == '/') {
        return false;
    }
    for (unsigned char c : rel_path) {
        if (c < 0x20 || c >= 0x7F || c == '\\' || c == ':' ||
            c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') {
            return false;
        }
    }
    size_t pos = 0;
    while (pos <= rel_path.size()) {
        const size_t slash = rel_path.find('/', pos);
        const std::string_view seg =
            (slash == std::string_view::npos) ? rel_path.substr(pos) : rel_path.substr(pos, slash - pos);
        if (seg.empty() || seg == "." || seg == "..") {
            return false;
        }
        if (seg.back() == '.' || seg.back() == ' ') {
            return false;
        }
        if (is_windows_reserved_device_name(seg)) {
            return false;
        }
        if (slash == std::string_view::npos) {
            break;
        }
        pos = slash + 1;
    }
    return true;
}

bool decode_ed25519_sig(std::string_view encoded, std::array<uint8_t, 64> &out_sig) {
    if (encoded.size() == 128) {
        for (size_t i = 0; i < 64; ++i) {
            const int hi = hex_nibble(encoded[2 * i]);
            const int lo = hex_nibble(encoded[2 * i + 1]);
            if (hi < 0 || lo < 0) {
                return false;
            }
            out_sig[i] = static_cast<uint8_t>((hi << 4) | lo);
        }
        return true;
    }
    return decode_b64_exact_64(encoded, out_sig);
}

bool verify_ed25519_bytes(std::string_view payload,
                          std::string_view sig_encoded,
                          const std::array<uint8_t, 32> &pubkey,
                          Ed25519VerifyFn verify_fn) {
    if (verify_fn == nullptr) {
        return false;
    }
    std::array<uint8_t, 64> sig_bytes{};
    if (!decode_ed25519_sig(sig_encoded, sig_bytes)) {
        return false;
    }
    static const uint8_t kEmpty = 0;
    const uint8_t *msg_ptr =
        payload.empty() ? &kEmpty : reinterpret_cast<const uint8_t *>(payload.data());
    return verify_fn(msg_ptr, payload.size(), sig_bytes.data(), pubkey.data());
}

ManifestError verify_upgrade_allowed(const ReleaseManifest &manifest,
                                     const SemVer &current_version) {
    if (manifest.version < manifest.min_required_version) {
        return ManifestError::InvalidVersionOrder;
    }
    if (manifest.version <= current_version) {
        return ManifestError::DowngradeRejected;
    }
    return ManifestError::Ok;
}

ManifestError verify_upgrade_allowed(const ReleaseManifest &manifest,
                                     std::string_view current_version) {
    const auto parsed = parse_semver(current_version);
    if (!parsed.has_value()) {
        return ManifestError::InvalidVersion;
    }
    return verify_upgrade_allowed(manifest, *parsed);
}

ManifestResult parse_and_verify_manifest(
    std::string_view payload_json,
    std::string_view ed25519_sig,
    const std::array<uint8_t, 32> &pubkey,
    Ed25519VerifyFn verify_fn,
    std::optional<SemVer> current_version) {
    if (verify_fn == nullptr) {
        return make_error(ManifestError::NullVerifier, "Ed25519 verifier callback is null");
    }
    const JsonLimitError lim = check_json_limits(payload_json, kMaxManifestBytes, kMaxJsonNestingDepth);
    if (lim != JsonLimitError::Ok) {
        return make_json_limit_error(lim, "manifest payload");
    }
    if (ed25519_sig.empty()) {
        return make_error(ManifestError::MissingSignature, "ed25519_sig is empty");
    }
    std::array<uint8_t, 64> sig_bytes{};
    if (!decode_ed25519_sig(ed25519_sig, sig_bytes)) {
        return make_error(ManifestError::InvalidSignatureFormat, "ed25519_sig is not valid 64-byte hex or base64");
    }
    static const uint8_t kEmpty = 0;
    const uint8_t *msg_ptr =
        payload_json.empty() ? &kEmpty : reinterpret_cast<const uint8_t *>(payload_json.data());
    if (!verify_fn(msg_ptr, payload_json.size(), sig_bytes.data(), pubkey.data())) {
        return make_error(ManifestError::SignatureVerificationFailed, "Ed25519 signature verification failed");
    }
    return parse_verified_manifest_payload(payload_json, current_version);
}

ManifestResult parse_and_verify_manifest_envelope(
    std::string_view envelope_json,
    const std::array<uint8_t, 32> &pubkey,
    Ed25519VerifyFn verify_fn,
    std::optional<SemVer> current_version) {
    if (verify_fn == nullptr) {
        return make_error(ManifestError::NullVerifier, "Ed25519 verifier callback is null");
    }
    const JsonLimitError lim = check_json_limits(envelope_json, kMaxManifestBytes, kMaxJsonNestingDepth);
    if (lim != JsonLimitError::Ok) {
        return make_json_limit_error(lim, "manifest envelope");
    }
    const json env = json::parse(envelope_json.begin(), envelope_json.end(), nullptr, false);
    if (env.is_discarded() || !env.is_object()) {
        return make_error(ManifestError::InvalidEnvelope, "signed envelope is not a valid JSON object");
    }
    if (!env.contains("ed25519_sig") || !env.at("ed25519_sig").is_string() ||
        env.at("ed25519_sig").get_ref<const std::string &>().empty()) {
        return make_error(ManifestError::MissingSignature, "signed envelope missing non-empty ed25519_sig");
    }
    if (!env.contains("payload_json") || !env.at("payload_json").is_string() ||
        env.at("payload_json").get_ref<const std::string &>().empty()) {
        return make_error(ManifestError::InvalidEnvelope, "signed envelope missing non-empty payload_json");
    }

    const std::string &payload_json = env.at("payload_json").get_ref<const std::string &>();
    const std::string &sig = env.at("ed25519_sig").get_ref<const std::string &>();
    return parse_and_verify_manifest(payload_json, sig, pubkey, verify_fn, current_version);
}

DeltaPlan compute_delta(
    const ReleaseManifest &manifest,
    std::string_view target_os,
    std::string_view target_arch,
    std::string_view local_binary_sha256,
    const std::map<std::string, std::string> &local_content_sha256) {
    DeltaPlan plan;

    if (manifest.version < manifest.min_required_version) {
        plan.rejected = true;
        plan.error = ManifestError::InvalidVersionOrder;
        return plan;
    }

    for (const auto &bin : manifest.binaries) {
        if (bin.os == target_os && bin.arch == target_arch) {
            plan.binary_found = true;
            if (bin.sha256 != local_binary_sha256) {
                if (!checked_add_u64(plan.total_download_bytes, bin.size, plan.total_download_bytes)) {
                    DeltaPlan rejected;
                    rejected.rejected = true;
                    rejected.error = ManifestError::InvalidSizeRejected;
                    return rejected;
                }
                plan.binary_to_download = bin;
            }
            break;
        }
    }

    std::vector<ContentFileEntry> sorted_content = manifest.content_files;
    std::sort(sorted_content.begin(), sorted_content.end(),
              [](const ContentFileEntry &a, const ContentFileEntry &b) {
                  return std::tie(a.rel_path, a.id) < std::tie(b.rel_path, b.id);
              });

    for (const auto &cfe : sorted_content) {
        const auto it = local_content_sha256.find(cfe.rel_path);
        if (it == local_content_sha256.end() || it->second != cfe.sha256) {
            if (!checked_add_u64(plan.total_download_bytes, cfe.size, plan.total_download_bytes)) {
                DeltaPlan rejected;
                rejected.rejected = true;
                rejected.error = ManifestError::InvalidSizeRejected;
                return rejected;
            }
            plan.content_files_to_download.push_back(cfe);
        }
    }

    return plan;
}

DeltaPlan compute_delta(
    const ReleaseManifest &manifest,
    std::string_view target_os,
    std::string_view target_arch,
    std::string_view current_version,
    std::string_view local_binary_sha256,
    const std::map<std::string, std::string> &local_content_sha256) {
    const ManifestError upgrade_err = verify_upgrade_allowed(manifest, current_version);
    if (upgrade_err != ManifestError::Ok) {
        DeltaPlan rejected;
        rejected.rejected = true;
        rejected.error = upgrade_err;
        return rejected;
    }
    return compute_delta(manifest, target_os, target_arch, local_binary_sha256, local_content_sha256);
}

const char *manifest_error_name(ManifestError err) {
    switch (err) {
        case ManifestError::Ok: return "Ok";
        case ManifestError::NullVerifier: return "NullVerifier";
        case ManifestError::PayloadTooLarge: return "PayloadTooLarge";
        case ManifestError::JsonDepthExceeded: return "JsonDepthExceeded";
        case ManifestError::MissingSignature: return "MissingSignature";
        case ManifestError::InvalidSignatureFormat: return "InvalidSignatureFormat";
        case ManifestError::SignatureVerificationFailed: return "SignatureVerificationFailed";
        case ManifestError::InvalidEnvelope: return "InvalidEnvelope";
        case ManifestError::InvalidJson: return "InvalidJson";
        case ManifestError::InvalidVersion: return "InvalidVersion";
        case ManifestError::InvalidMinRequiredVersion: return "InvalidMinRequiredVersion";
        case ManifestError::InvalidVersionOrder: return "InvalidVersionOrder";
        case ManifestError::DowngradeRejected: return "DowngradeRejected";
        case ManifestError::MissingOrInvalidBinaries: return "MissingOrInvalidBinaries";
        case ManifestError::InvalidBinaryEntry: return "InvalidBinaryEntry";
        case ManifestError::InvalidContentFiles: return "InvalidContentFiles";
        case ManifestError::InvalidContentEntry: return "InvalidContentEntry";
        case ManifestError::InvalidHighlights: return "InvalidHighlights";
        case ManifestError::PathTraversalRejected: return "PathTraversalRejected";
        case ManifestError::NonHttpsUrlRejected: return "NonHttpsUrlRejected";
        case ManifestError::InvalidSha256Rejected: return "InvalidSha256Rejected";
        case ManifestError::InvalidSizeRejected: return "InvalidSizeRejected";
        case ManifestError::DuplicateEntryRejected: return "DuplicateEntryRejected";
    }
    return "Unknown";
}

}  // namespace eod::update_manifest
