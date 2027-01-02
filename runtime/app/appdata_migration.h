#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

namespace eod::appdata {

// Self-contained FIPS 180-4 SHA-256 helpers (lowercase 64-char hex).
std::string sha256_bytes_hex(const uint8_t *data, size_t len);
std::string sha256_bytes_hex(std::string_view data);
// Returns empty string on I/O failure.
std::string sha256_file_hex(const std::filesystem::path &path);

// Unified v1.4 application data root:
//   macOS:   ~/Library/Application Support/EveOfDestruction
//   Windows: %LOCALAPPDATA%\EveOfDestruction
//   Linux:   $XDG_DATA_HOME/EveOfDestruction (else ~/.local/share/EveOfDestruction)
// Respects EOD_APP_SUPPORT override if set.
std::filesystem::path canonical_app_data_root();

// Legacy v1.2/v1.3 application data root (TDEODRecomp).
std::filesystem::path legacy_app_data_root();

struct MigrationReport {
    bool performed = false;
    bool already_complete = false;
    bool backup_created = false;
    bool ok = true;
    size_t files_copied = 0;
    size_t files_verified = 0;
    size_t files_skipped_existing = 0;
    std::string error;
};

// Migrates legacy TDEODRecomp/ app data into EveOfDestruction/:
//  1. Idempotent: returns already_complete=true if marker exists.
//  2. Safely backs up legacy_dir to backup_dir (default: <parent>/TDEODRecomp.backup_v14)
//     if backup does not already exist.
//  3. Copies every file via atomic temp+rename and verifies SHA-256 equality on every file.
//  4. Never clobbers an existing file in target_dir with different contents.
//  5. Writes .migration_complete_v14 atomically only after 100% SHA-256 verification.
MigrationReport migrate_legacy_app_data(
    const std::filesystem::path &legacy_dir,
    const std::filesystem::path &target_dir,
    const std::filesystem::path &backup_dir_override = {});

// Convenience entry point called once during startup before loading eod.ini/saves.
// No-op if EOD_APP_SUPPORT is explicitly set or legacy dir is absent.
MigrationReport ensure_migrated();

}  // namespace eod::appdata
