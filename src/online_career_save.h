#pragma once
// Online Co-op Career server save, PlayerSecret auth, isolated retry queue,
// verified "Download Save" backup export, and new-slot offline import (AC-57, AC-58, Grill #9).

#include "online_career_state.h"

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace online_career {

constexpr uint32_t kOnlineSaveVersion = 1;
constexpr uint32_t kServerSaveTimeoutMs = 5000;

struct OnlineSaveEnvelope {
    uint32_t save_version = kOnlineSaveVersion;
    std::string campaign_id;
    std::string player_id;
    uint64_t save_seq = 0;
    std::string updated_utc;
    NativeCareerProfile profile;
    std::string sha256;  // 64 lowercase hex over canonical compact profile JSON
};

struct ServerSaveRpcResult {
    bool ok = false;
    bool timed_out = false;
    bool conflict_stale_seq = false;
    bool auth_failed = false;
    uint64_t stored_seq = 0;
    std::string error;
};

// Path helpers (strictly isolated from offline saves/profile.json and saves/careers/*.json).
std::string player_secret_path(const std::string &user_data_root);
std::string retry_queue_dir(const std::string &user_data_root);
std::string backup_export_dir(const std::string &user_data_root);
std::string sanitize_filename_token(std::string_view token, std::string_view fallback = "campaign");
std::string default_backup_path(const std::string &user_data_root,
                                const std::string &campaign_id,
                                uint64_t save_seq);

// Generates (via OS CSPRNG) or loads the 32-byte (64-hex) per-install PlayerSecret.
// Never sends raw PlayerSecret over the network; call player_secret_sha256_hex() for RPC auth.
bool ensure_player_secret(const std::string &user_data_root, std::string &out_secret_hex, std::string &err);
std::string player_secret_sha256_hex(std::string_view secret_hex);
bool is_valid_hex64(std::string_view s) noexcept;

// Canonical JSON serialization & strict fail-closed deserialization with SHA-256 verification.
bool serialize_online_save(const OnlineSaveEnvelope &env, std::string &out_json, std::string &out_sha256, std::string &err);
bool deserialize_online_save(std::string_view json_text, OnlineSaveEnvelope &out, std::string &err);

// Verified "Download Save" export to local backup file (never touches offline saves/).
bool export_online_save_backup(const OnlineSaveEnvelope &env, const std::string &export_path,
                               std::string &out_sha256, std::string &err);

// Imports a verified backup into a brand-new offline Career slot (saves/careers/<new_id>.json)
// without modifying existing saves/profile.json or any pre-existing saves/careers/*.json.
bool import_online_save_to_new_offline_slot(const std::string &backup_path, const std::string &user_data_root,
                                            std::string &out_new_slot_id, std::string &out_new_slot_path,
                                            std::string &err);

// Deterministic in-memory server store for local testing and RPC contract verification.
class InMemoryServerSaveStore {
public:
    // Registers an allowed player_id -> SHA-256(PlayerSecret) binding.
    void register_player_secret_hash(const std::string &player_id, const std::string &secret_sha256_hex);

    // Atomic upsert: verifies secret hash, canonical JSON & SHA-256, rejects save_seq <= stored_seq.
    ServerSaveRpcResult upsert(const std::string &secret_sha256_hex, std::string_view payload_json);

    // Fetches the latest stored save JSON for (campaign_id, player_id).
    bool fetch(const std::string &secret_sha256_hex, const std::string &campaign_id,
               const std::string &player_id, std::string &out_payload_json, std::string &err) const;

    uint64_t stored_seq(const std::string &campaign_id, const std::string &player_id) const;

private:
    struct StoredRecord {
        uint64_t save_seq = 0;
        std::string payload_json;
    };
    std::map<std::string, std::string> auth_hashes_;  // player_id -> sha256(PlayerSecret)
    std::map<std::string, StoredRecord> records_;     // campaign_id + ":" + player_id -> record
};

// Client-side save manager with isolated local retry queue (<user_data_root>/online_save_queue/).
class OnlineSaveClient {
public:
    using UploadFn = std::function<ServerSaveRpcResult(const std::string &secret_sha256_hex,
                                                       const std::string &payload_json,
                                                       uint32_t timeout_ms)>;

    OnlineSaveClient(std::string user_data_root, UploadFn upload_fn);

    bool init_secret(std::string &err);
    const std::string &secret_sha256() const noexcept { return secret_sha256_hex_; }

    // Attempts immediate server save; on timeout/network failure, queues atomically in online_save_queue/.
    ServerSaveRpcResult save_or_queue(const OnlineSaveEnvelope &env, uint32_t timeout_ms = kServerSaveTimeoutMs);

    // Replays pending saves in online_save_queue/. Drops items superseded by higher server save_seq.
    size_t drain_retry_queue();

    // Number of pending queued saves on disk.
    size_t pending_queue_count() const;

private:
    std::string user_data_root_;
    std::string secret_sha256_hex_;
    UploadFn upload_fn_;

    bool enqueue_pending(const OnlineSaveEnvelope &env, const std::string &payload_json, std::string &err);
};

}  // namespace online_career
