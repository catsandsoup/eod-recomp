// mod_package.h - .eodmod packages: USTAR archive, member 0 = mod.json, optional preview.png, then content/<path>.
// Package fingerprint = sha256 of the whole .eodmod file (streamed, 64 KiB buffer). Members carry mtime 0, so
// write_package output is byte-identical for identical inputs (legacy conversion relies on that to stay idempotent).
#pragma once

#include "mod_types.h"

#include <filesystem>
#include <string>
#include <string_view>

namespace eod::mods {

namespace fs = std::filesystem;

// Why the last failing call on THIS thread failed (thread-local; reset at entry of every function below and of
// Library::install/uninstall). Worker retries Transient only.
enum class Failure : uint8_t { None, Transient, Permanent, NoSpace };
Failure last_failure();
void note_failure(Failure f);                     // keeps the most severe-for-retry answer: NoSpace/Permanent win

std::string sha256_hex(std::string_view bytes);
std::string sha256_file(const fs::path &file, std::string &err);   // streamed; "" on error
std::string random_hex(size_t bytes);                               // new mod ids (16 bytes), staging names

// Atomic replace: write <path>.tmp, flush + fsync where available, rename over <path>.
bool write_file_atomic(const fs::path &path, std::string_view bytes, std::string &err);
bool read_small_file(const fs::path &path, std::string &out, size_t limit, std::string &err);

// Packs every regular file under src_dir (except top-level mod.json / preview.png) as content/<rel>; fills
// m.files (sorted by path) and m.has_preview from src_dir, validates m, writes out atomically.
bool write_package(const fs::path &src_dir, Manifest m, const fs::path &out, std::string &err,
                   const fs::path &preview = {});  // default: src_dir/preview.png
bool read_manifest(const fs::path &pkg, Manifest &out, std::string &err);   // reads member 0 only
// Writes dest_dir/mod.json, dest_dir/preview.png (if any), dest_dir/content/<path> (content/ always exists).
// Verifies every member against the manifest (hash, size, listed exactly once, all present); rejects traversal,
// links, directories, unlisted members, > kMaxFiles / kMaxTotalBytes. On failure dest_dir is removed.
bool extract_package(const fs::path &pkg, const fs::path &dest_dir, std::string &err);

}  // namespace eod::mods
