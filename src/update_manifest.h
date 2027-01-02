#pragma once

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace eod::update_manifest {

// Fail-closed Ed25519 verification callback.
// Returns true ONLY if `sig` is a valid Ed25519 signature over `msg[0..msg_len)`
// under `pubkey`. Passing nullptr to any verification API MUST fail closed.
using Ed25519VerifyFn = bool (*)(const uint8_t *msg,
                                 size_t msg_len,
                                 const uint8_t sig[64],
                                 const uint8_t pubkey[32]);

// Production Ed25519 verifier backed by vendored Monocypher (RFC 8032 SHA-512).
bool default_ed25519_verify(const uint8_t *msg,
                            size_t msg_len,
                            const uint8_t sig[64],
                            const uint8_t pubkey[32]);

struct SemVer {
    uint32_t major = 0;
    uint32_t minor = 0;
    uint32_t patch = 0;

    auto operator<=>(const SemVer &) const = default;
    std::string to_string() const;
};

// Parses "MAJOR.MINOR" (patch=0) or "MAJOR.MINOR.PATCH" with strict numeric digits.
std::optional<SemVer> parse_semver(std::string_view s);

// Pre-parse resource limits (enforced BEFORE nlohmann::json::parse()).
constexpr size_t kMaxManifestBytes = 256u * 1024u;
constexpr size_t kMaxJsonNestingDepth = 16u;
constexpr size_t kMaxBinaries = 64u;
constexpr size_t kMaxContentFiles = 512u;
constexpr size_t kMaxHighlights = 64u;

enum class JsonLimitError {
    Ok = 0,
    PayloadTooLarge,
    JsonDepthExceeded,
};

// Fast, zero-allocation pre-parse guard enforcing raw byte size and JSON
// container nesting depth while properly ignoring brackets inside string literals.
JsonLimitError check_json_limits(std::string_view raw, size_t max_bytes, size_t max_depth);

// Validation helpers (fail-closed).
bool is_valid_sha256_hex(std::string_view s);
bool is_valid_https_url(std::string_view url);
bool is_safe_relative_path(std::string_view rel_path);

// Decodes a 64-byte Ed25519 signature from 128-char hex or RFC 4648 base64.
bool decode_ed25519_sig(std::string_view encoded, std::array<uint8_t, 64> &out_sig);

// Verifies an Ed25519 signature over exact payload bytes. Fails closed on null
// verifier, malformed signature, or verification failure.
bool verify_ed25519_bytes(std::string_view payload,
                          std::string_view sig_encoded,
                          const std::array<uint8_t, 32> &pubkey,
                          Ed25519VerifyFn verify_fn = default_ed25519_verify);

struct BinaryArtifact {
    std::string os;
    std::string arch;
    std::string url;
    std::string sha256;
    uint64_t size = 0;
};

struct ContentFileEntry {
    std::string id;
    std::string vfs_layer;
    std::string rel_path;
    std::string url;
    std::string sha256;
    uint64_t size = 0;
};

struct ReleaseManifest {
    SemVer version;
    SemVer min_required_version;
    std::vector<BinaryArtifact> binaries;
    std::vector<ContentFileEntry> content_files;
    std::vector<std::string> highlights;
};

enum class ManifestError {
    Ok = 0,
    NullVerifier,
    PayloadTooLarge,
    JsonDepthExceeded,
    MissingSignature,
    InvalidSignatureFormat,
    SignatureVerificationFailed,
    InvalidEnvelope,
    InvalidJson,
    InvalidVersion,
    InvalidMinRequiredVersion,
    InvalidVersionOrder,
    DowngradeRejected,
    MissingOrInvalidBinaries,
    InvalidBinaryEntry,
    InvalidContentFiles,
    InvalidContentEntry,
    InvalidHighlights,
    PathTraversalRejected,
    NonHttpsUrlRejected,
    InvalidSha256Rejected,
    InvalidSizeRejected,
    DuplicateEntryRejected,
};

struct ManifestResult {
    ManifestError error = ManifestError::Ok;
    std::string detail;
    std::optional<ReleaseManifest> manifest;

    bool ok() const { return error == ManifestError::Ok && manifest.has_value(); }
};

// Strictly verifies that `manifest.version >= manifest.min_required_version`
// and `manifest.version > current_version` (preventing downgrade/replay attacks).
ManifestError verify_upgrade_allowed(const ReleaseManifest &manifest,
                                     const SemVer &current_version);
ManifestError verify_upgrade_allowed(const ReleaseManifest &manifest,
                                     std::string_view current_version);

// Verifies `ed25519_sig` over the exact bytes of `payload_json` BEFORE parsing
// `payload_json` as a ReleaseManifest. Fails closed on any error.
// If `current_version` is supplied, strictly rejects `manifest.version <= *current_version`.
ManifestResult parse_and_verify_manifest(
    std::string_view payload_json,
    std::string_view ed25519_sig,
    const std::array<uint8_t, 32> &pubkey,
    Ed25519VerifyFn verify_fn = default_ed25519_verify,
    std::optional<SemVer> current_version = std::nullopt);

// Parses a signed JSON envelope `{ "payload_json": "<exact json>", "ed25519_sig": "<hex|b64>" }`,
// verifies the Ed25519 signature over the exact bytes of `payload_json`, and then
// parses and validates the inner ReleaseManifest. Fails closed on any error.
// If `current_version` is supplied, strictly rejects `manifest.version <= *current_version`.
ManifestResult parse_and_verify_manifest_envelope(
    std::string_view envelope_json,
    const std::array<uint8_t, 32> &pubkey,
    Ed25519VerifyFn verify_fn = default_ed25519_verify,
    std::optional<SemVer> current_version = std::nullopt);

struct DeltaPlan {
    bool rejected = false;
    ManifestError error = ManifestError::Ok;
    bool binary_found = false;
    std::optional<BinaryArtifact> binary_to_download;
    std::vector<ContentFileEntry> content_files_to_download;
    uint64_t total_download_bytes = 0;
};

// Computes the deterministic delta download plan for `(target_os, target_arch)`
// given the local binary SHA-256 and a map of `rel_path -> local SHA-256`.
// Only the binary (if its SHA-256 differs) and content_files[] whose SHA-256
// differs or is missing locally are returned, sorted deterministically by
// `(rel_path, id)`.
DeltaPlan compute_delta(
    const ReleaseManifest &manifest,
    std::string_view target_os,
    std::string_view target_arch,
    std::string_view local_binary_sha256,
    const std::map<std::string, std::string> &local_content_sha256);

// Anti-downgrade delta computation: strictly verifies `manifest.version > current_version`
// (and `manifest.version >= manifest.min_required_version`). On rejection, returns an
// empty plan with `rejected == true` and `error == ManifestError::DowngradeRejected`
// (or `InvalidVersion` / `InvalidVersionOrder`).
DeltaPlan compute_delta(
    const ReleaseManifest &manifest,
    std::string_view target_os,
    std::string_view target_arch,
    std::string_view current_version,
    std::string_view local_binary_sha256,
    const std::map<std::string, std::string> &local_content_sha256);

const char *manifest_error_name(ManifestError err);

}  // namespace eod::update_manifest
