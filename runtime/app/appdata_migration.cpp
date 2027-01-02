#include "appdata_migration.h"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <system_error>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <shlobj.h>
#include <windows.h>
#endif

namespace eod::appdata {
namespace fs = std::filesystem;

namespace {

// Self-contained FIPS 180-4 SHA-256 (zero external crypto library dependency).
struct Sha256Ctx {
    uint32_t state[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u,
    };
    uint64_t total_bits = 0;
    uint8_t buf[64] = {};
    size_t buf_len = 0;

    static inline uint32_t rotr(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }

    void compress(const uint8_t block[64]) {
        static constexpr uint32_t k[64] = {
            0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
            0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
            0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
            0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
            0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
            0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
            0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
            0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u,
        };
        uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (uint32_t(block[i * 4]) << 24) | (uint32_t(block[i * 4 + 1]) << 16) |
                   (uint32_t(block[i * 4 + 2]) << 8) | uint32_t(block[i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
        uint32_t e = state[4], f = state[5], g = state[6], h = state[7];
        for (int i = 0; i < 64; ++i) {
            const uint32_t s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            const uint32_t ch = (e & f) ^ ((~e) & g);
            const uint32_t temp1 = h + s1 + ch + k[i] + w[i];
            const uint32_t s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t temp2 = s0 + maj;
            h = g; g = f; f = e; e = d + temp1;
            d = c; c = b; b = a; a = temp1 + temp2;
        }
        state[0] += a; state[1] += b; state[2] += c; state[3] += d;
        state[4] += e; state[5] += f; state[6] += g; state[7] += h;
    }

    void update(const uint8_t *data, size_t len) {
        total_bits += uint64_t(len) * 8u;
        size_t off = 0;
        if (buf_len > 0) {
            const size_t take = std::min(len, size_t(64) - buf_len);
            std::memcpy(buf + buf_len, data, take);
            buf_len += take;
            off += take;
            if (buf_len == 64) {
                compress(buf);
                buf_len = 0;
            }
        }
        while (off + 64 <= len) {
            compress(data + off);
            off += 64;
        }
        if (off < len) {
            buf_len = len - off;
            std::memcpy(buf, data + off, buf_len);
        }
    }

    std::string final_hex() {
        uint8_t pad[64] = {};
        pad[0] = 0x80u;
        const size_t pad_len = (buf_len < 56) ? (56 - buf_len) : (120 - buf_len);
        const uint64_t bits = total_bits;
        update(pad, pad_len);
        uint8_t len_be[8];
        for (int i = 0; i < 8; ++i) len_be[i] = uint8_t((bits >> (56 - i * 8)) & 0xffu);
        update(len_be, 8);
        static constexpr char kHex[] = "0123456789abcdef";
        std::string out(64, '0');
        for (int i = 0; i < 8; ++i) {
            const uint32_t v = state[i];
            for (int j = 0; j < 8; ++j) {
                out[size_t(i * 8 + j)] = kHex[(v >> (28 - j * 4)) & 0xfu];
            }
        }
        return out;
    }
};

constexpr const char *kMigrationMarkerName = ".migration_complete_v14";

bool is_temp_artifact(const fs::path &p) {
    const std::string name = p.filename().string();
    if (name.ends_with(".migrate_tmp") || name.ends_with(".part") || name.ends_with(".tmp")) return true;
    return false;
}

bool atomic_write_text(const fs::path &dst, const std::string &content) {
    std::error_code ec;
    fs::create_directories(dst.parent_path(), ec);
    const fs::path tmp = dst.string() + ".migrate_tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out.write(content.data(), static_cast<std::streamsize>(content.size()));
        out.flush();
        if (!out.good()) return false;
    }
    fs::rename(tmp, dst, ec);
    if (ec) {
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

bool copy_file_verified(const fs::path &src, const fs::path &dst, const std::string &expected_sha) {
    std::error_code ec;
    fs::create_directories(dst.parent_path(), ec);
    if (ec) return false;
    const fs::path tmp = dst.string() + ".migrate_tmp";
    fs::remove(tmp, ec);
    ec.clear();
    fs::copy_file(src, tmp, fs::copy_options::overwrite_existing, ec);
    if (ec) {
        fs::remove(tmp, ec);
        return false;
    }
    const std::string got_sha = sha256_file_hex(tmp);
    if (got_sha.empty() || got_sha != expected_sha) {
        fs::remove(tmp, ec);
        return false;
    }
    fs::rename(tmp, dst, ec);
    if (ec) {
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

fs::path platform_app_data_with_name(const char *folder_name) {
#if defined(_WIN32)
    wchar_t local[MAX_PATH];
    if (SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, local) == S_OK) {
        return fs::path(local) / folder_name;
    }
    if (const wchar_t *env_local = _wgetenv(L"LOCALAPPDATA"); env_local && *env_local) {
        return fs::path(env_local) / folder_name;
    }
    return {};
#elif defined(__APPLE__)
    if (const char *home = std::getenv("HOME"); home && *home) {
        return fs::path(home) / "Library" / "Application Support" / folder_name;
    }
    return {};
#else
    if (const char *xdg = std::getenv("XDG_DATA_HOME"); xdg && *xdg) {
        return fs::path(xdg) / folder_name;
    }
    if (const char *home = std::getenv("HOME"); home && *home) {
        return fs::path(home) / ".local" / "share" / folder_name;
    }
    return {};
#endif
}

}  // namespace

std::string sha256_bytes_hex(const uint8_t *data, size_t len) {
    Sha256Ctx ctx;
    if (data && len > 0) ctx.update(data, len);
    return ctx.final_hex();
}

std::string sha256_bytes_hex(std::string_view data) {
    return sha256_bytes_hex(reinterpret_cast<const uint8_t *>(data.data()), data.size());
}

std::string sha256_file_hex(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    Sha256Ctx ctx;
    std::array<char, 65536> buf{};
    while (in.good()) {
        in.read(buf.data(), static_cast<std::streamsize>(buf.size()));
        const std::streamsize got = in.gcount();
        if (got > 0) ctx.update(reinterpret_cast<const uint8_t *>(buf.data()), static_cast<size_t>(got));
    }
    if (in.bad()) return {};
    return ctx.final_hex();
}

fs::path canonical_app_data_root() {
#if defined(_WIN32)
    if (const wchar_t *ov = _wgetenv(L"EOD_APP_SUPPORT"); ov && *ov) return fs::path(ov);
#else
    if (const char *ov = std::getenv("EOD_APP_SUPPORT"); ov && *ov) return fs::path(ov);
#endif
    return platform_app_data_with_name("EveOfDestruction");
}

fs::path legacy_app_data_root() {
    return platform_app_data_with_name("TDEODRecomp");
}

MigrationReport migrate_legacy_app_data(
    const fs::path &legacy_dir,
    const fs::path &target_dir,
    const fs::path &backup_dir_override) {
    MigrationReport rep{};
    if (legacy_dir.empty() || target_dir.empty()) return rep;

    std::error_code ec;
    const fs::path marker = target_dir / kMigrationMarkerName;
    if (fs::is_regular_file(marker, ec)) {
        rep.already_complete = true;
        return rep;
    }

    if (!fs::is_directory(legacy_dir, ec)) {
        return rep;
    }
    const fs::path canon_legacy = fs::weakly_canonical(legacy_dir, ec);
    ec.clear();
    const fs::path canon_target = fs::weakly_canonical(target_dir, ec);
    if (!canon_legacy.empty() && canon_legacy == canon_target) {
        return rep;
    }

    fs::create_directories(target_dir, ec);
    if (ec) {
        rep.ok = false;
        rep.error = "Could not create target app-data directory: " + ec.message();
        return rep;
    }

    // Step 1: Safe backup of legacy_dir (never clobber an existing backup from a prior attempt).
    const fs::path backup_dir = backup_dir_override.empty()
                                    ? (legacy_dir.parent_path() / "TDEODRecomp.backup_v14")
                                    : backup_dir_override;
    if (!backup_dir.empty() && !fs::exists(backup_dir, ec)) {
        ec.clear();
        fs::create_directories(backup_dir, ec);
        if (!ec) {
            bool backup_ok = true;
            for (const auto &entry : fs::recursive_directory_iterator(
                     legacy_dir, fs::directory_options::skip_permission_denied, ec)) {
                if (ec) { backup_ok = false; ec.clear(); continue; }
                if (entry.is_symlink(ec)) { ec.clear(); continue; }
                ec.clear();
                const fs::path rel = fs::relative(entry.path(), legacy_dir, ec);
                if (ec || rel.empty()) { backup_ok = false; ec.clear(); continue; }
                if (entry.is_directory(ec)) {
                    ec.clear();
                    fs::create_directories(backup_dir / rel, ec);
                    if (ec) { backup_ok = false; ec.clear(); }
                } else if (entry.is_regular_file(ec) && !is_temp_artifact(entry.path())) {
                    ec.clear();
                    fs::create_directories((backup_dir / rel).parent_path(), ec);
                    if (ec) { backup_ok = false; ec.clear(); continue; }
                    fs::copy_file(entry.path(), backup_dir / rel, fs::copy_options::overwrite_existing, ec);
                    if (ec) { backup_ok = false; ec.clear(); }
                } else {
                    ec.clear();
                }
            }
            rep.backup_created = backup_ok;
        }
    }

    // Step 2: Copy & SHA-256 verify every regular file from legacy_dir -> target_dir.
    std::vector<fs::path> files;
    for (const auto &entry : fs::recursive_directory_iterator(
             legacy_dir, fs::directory_options::skip_permission_denied, ec)) {
        if (ec) {
            rep.ok = false;
            rep.error = "Directory walk failed: " + ec.message();
            return rep;
        }
        if (entry.is_symlink(ec)) {
            ec.clear();
            continue;
        }
        ec.clear();
        if (entry.is_regular_file(ec) && !is_temp_artifact(entry.path())) {
            files.push_back(entry.path());
        }
        ec.clear();
    }

    for (const auto &src : files) {
        const fs::path rel = fs::relative(src, legacy_dir, ec);
        if (ec || rel.empty()) {
            rep.ok = false;
            rep.error = "Failed to compute relative path for " + src.string();
            return rep;
        }
        const fs::path dst = target_dir / rel;
        const std::string src_sha = sha256_file_hex(src);
        if (src_sha.empty()) {
            rep.ok = false;
            rep.error = "Failed to hash source file " + src.string();
            return rep;
        }

        if (fs::is_regular_file(dst, ec)) {
            const std::string dst_sha = sha256_file_hex(dst);
            if (dst_sha == src_sha) {
                ++rep.files_verified;
            } else {
                // Target already has newer/different content; never clobber.
                ++rep.files_skipped_existing;
            }
            continue;
        }
        ec.clear();

        if (!copy_file_verified(src, dst, src_sha)) {
            rep.ok = false;
            rep.error = "SHA-256 verification failed migrating " + rel.string();
            return rep;
        }
        ++rep.files_copied;
        ++rep.files_verified;
    }

    // Step 3: Write atomic completion marker only after 100% SHA-256 verification.
    const std::string marker_body =
        "v1.4_migration_ok\ncopied=" + std::to_string(rep.files_copied) +
        "\nverified=" + std::to_string(rep.files_verified) +
        "\nskipped=" + std::to_string(rep.files_skipped_existing) + "\n";
    if (!atomic_write_text(marker, marker_body)) {
        rep.ok = false;
        rep.error = "Could not write migration completion marker";
        return rep;
    }

    rep.performed = true;
    return rep;
}

MigrationReport ensure_migrated() {
#if defined(_WIN32)
    if (const wchar_t *ov = _wgetenv(L"EOD_APP_SUPPORT"); ov && *ov) return {};
#else
    if (const char *ov = std::getenv("EOD_APP_SUPPORT"); ov && *ov) return {};
#endif
    return migrate_legacy_app_data(legacy_app_data_root(), canonical_app_data_root());
}

}  // namespace eod::appdata
