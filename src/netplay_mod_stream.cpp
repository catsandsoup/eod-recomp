#include "../runtime/core/host_file.h"
#include "netplay_mod_stream.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <random>
#include <sstream>

namespace netplay::mod_stream {
namespace {

// ---------------------------------------------------------------------------
// Portable FIPS 180-4 SHA-256 (zero external crypto dependencies for NFR-5).
// ---------------------------------------------------------------------------
struct Sha256 {
    uint32_t state[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u,
    };
    uint64_t total_bits = 0;
    uint8_t buf[64]{};
    size_t buf_len = 0;

    static uint32_t rotr(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }

    void transform(const uint8_t block[64]) {
        static constexpr uint32_t K[64] = {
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
            const uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            const uint32_t ch = (e & f) ^ ((~e) & g);
            const uint32_t temp1 = h + S1 + ch + K[i] + w[i];
            const uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t temp2 = S0 + maj;
            h = g; g = f; f = e; e = d + temp1;
            d = c; c = b; b = a; a = temp1 + temp2;
        }
        state[0] += a; state[1] += b; state[2] += c; state[3] += d;
        state[4] += e; state[5] += f; state[6] += g; state[7] += h;
    }

    void update(const void *data, size_t size) {
        const auto *p = static_cast<const uint8_t *>(data);
        total_bits += uint64_t(size) * 8ull;
        while (size > 0) {
            const size_t take = std::min(size, sizeof(buf) - buf_len);
            std::memcpy(buf + buf_len, p, take);
            buf_len += take;
            p += take;
            size -= take;
            if (buf_len == sizeof(buf)) {
                transform(buf);
                buf_len = 0;
            }
        }
    }

    std::string finish_hex() {
        buf[buf_len++] = 0x80u;
        if (buf_len > 56) {
            std::memset(buf + buf_len, 0, sizeof(buf) - buf_len);
            transform(buf);
            buf_len = 0;
        }
        std::memset(buf + buf_len, 0, 56 - buf_len);
        for (int i = 0; i < 8; ++i) {
            buf[56 + i] = static_cast<uint8_t>((total_bits >> ((7 - i) * 8)) & 0xFFu);
        }
        transform(buf);

        static constexpr char kHex[] = "0123456789abcdef";
        std::string hex;
        hex.reserve(64);
        for (uint32_t s : state) {
            for (int shift = 28; shift >= 0; shift -= 4) {
                hex.push_back(kHex[(s >> shift) & 0xFu]);
            }
        }
        return hex;
    }
};

uint32_t read_le32(const uint8_t *p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

void write_be32(std::vector<uint8_t> &out, uint32_t v) {
    out.push_back(uint8_t((v >> 24) & 0xFFu));
    out.push_back(uint8_t((v >> 16) & 0xFFu));
    out.push_back(uint8_t((v >> 8) & 0xFFu));
    out.push_back(uint8_t(v & 0xFFu));
}

bool read_be32(const uint8_t *&p, const uint8_t *e, uint32_t &out) {
    if (size_t(e - p) < 4) return false;
    out = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
    p += 4;
    return true;
}

void write_str(std::vector<uint8_t> &out, const std::string &s, size_t max_len) {
    const size_t n = std::min(s.size(), max_len);
    write_be32(out, static_cast<uint32_t>(n));
    out.insert(out.end(), s.begin(), s.begin() + static_cast<std::ptrdiff_t>(n));
}

bool read_str(const uint8_t *&p, const uint8_t *e, std::string &out, size_t max_len) {
    uint32_t n = 0;
    if (!read_be32(p, e, n) || n > max_len || size_t(e - p) < n) return false;
    out.assign(reinterpret_cast<const char *>(p), n);
    p += n;
    return true;
}

bool read_file_bytes(const fs::path &path, std::vector<uint8_t> &out, std::string &error) {
    std::error_code ec;
    const auto st = fs::symlink_status(path, ec);
    if (ec || !fs::is_regular_file(st)) {
        error = "Mod file '" + host_path_utf8(path.filename()) + "' is missing or not a regular file.";
        return false;
    }
    const auto sz = fs::file_size(path, ec);
    if (ec || sz == 0 || sz > maps::archive_limit) {
        error = "Mod file '" + host_path_utf8(path.filename()) + "' is empty or exceeds the 256 MB limit.";
        return false;
    }
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "Could not open mod file '" + host_path_utf8(path.filename()) + "'.";
        return false;
    }
    out.resize(static_cast<size_t>(sz));
    if (!in.read(reinterpret_cast<char *>(out.data()), static_cast<std::streamsize>(sz))) {
        out.clear();
        error = "Could not read mod file '" + host_path_utf8(path.filename()) + "'.";
        return false;
    }
    return true;
}

bool write_file_atomic(const fs::path &target, const void *data, size_t size, std::string &error) {
    std::error_code ec;
    fs::create_directories(target.parent_path(), ec);
    if (ec) {
        error = "Cannot create folder '" + host_path_utf8(target.parent_path()) + "': " + ec.message();
        return false;
    }
    const fs::path tmp = target.parent_path() /
                         (".tmp-" + std::to_string(std::random_device{}()) + "-" + host_path_utf8(target.filename()));
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) {
            error = "Cannot open '" + host_path_utf8(target.filename()) + "' for writing.";
            return false;
        }
        if (size > 0) {
            out.write(static_cast<const char *>(data), static_cast<std::streamsize>(size));
        }
        out.close();
        if (!out) {
            fs::remove(tmp, ec);
            error = "Failed writing '" + host_path_utf8(target.filename()) + "'.";
            return false;
        }
    }
    fs::rename(tmp, target, ec);
    if (ec) {
        fs::remove(tmp, ec);
        error = "Failed saving '" + host_path_utf8(target.filename()) + "': " + ec.message();
        return false;
    }
    return true;
}

bool validate_car_0tsr(const std::vector<uint8_t> &bytes, std::string &error) {
    if (bytes.size() < 0x28 || std::memcmp(bytes.data(), "0TSR", 4) != 0) {
        error = "Custom car data is corrupted (missing 0TSR archive header).";
        return false;
    }
    if (read_le32(bytes.data() + 8) != 6) {
        error = "Custom car uses an unsupported 0TSR archive version.";
        return false;
    }
    const uint32_t directory = read_le32(bytes.data() + 20);
    const uint32_t count = read_le32(bytes.data() + 24);
    constexpr uint32_t kEntrySize = 0x44;
    const uint64_t dir_end = uint64_t(directory) + uint64_t(count) * kEntrySize;
    if (count == 0 || directory < 0x28 || dir_end > bytes.size()) {
        error = "Custom car archive directory is truncated or corrupted.";
        return false;
    }
    for (uint32_t i = 0; i < count; ++i) {
        const uint8_t *entry = bytes.data() + directory + i * kEntrySize;
        const uint32_t member_size = read_le32(entry + 40);
        const uint64_t member_off = uint64_t(directory) + read_le32(entry + 44);
        if (entry[0] == '\0' || member_off + member_size > bytes.size()) {
            error = "Custom car archive contains an out-of-bounds member.";
            return false;
        }
    }
    return true;
}

bool validate_ustar_map_basic(const std::vector<uint8_t> &bytes, std::string &error) {
    if (bytes.size() < 1536) {
        error = "Custom map archive is too small or truncated.";
        return false;
    }
    if (std::memcmp(bytes.data() + 257, "ustar", 5) != 0) {
        error = "Custom map archive is corrupted (invalid USTAR header).";
        return false;
    }
    // Check first header tar checksum.
    size_t expected = 0;
    for (size_t i = 0; i < 512; ++i) {
        expected += (i >= 148 && i < 156) ? size_t(' ') : size_t(bytes[i]);
    }
    size_t recorded = 0;
    bool any_digit = false;
    for (size_t i = 148; i < 156; ++i) {
        const char c = static_cast<char>(bytes[i]);
        if (c == '\0' || c == ' ') continue;
        if (c < '0' || c > '7') {
            error = "Custom map archive header checksum is corrupted.";
            return false;
        }
        recorded = recorded * 8 + size_t(c - '0');
        any_digit = true;
    }
    if (!any_digit || recorded != expected) {
        error = "Custom map archive failed header checksum validation.";
        return false;
    }
    return true;
}

std::string lower_ascii(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

constexpr char kShareMagic[8] = {'E', 'O', 'D', 'S', 'H', 'R', '1', '\0'};

} // namespace

// ---------------------------------------------------------------------------
// SHA-256 & Validation Helpers
// ---------------------------------------------------------------------------
std::string sha256_bytes(const void *data, size_t size) {
    Sha256 h;
    if (data && size > 0) h.update(data, size);
    return h.finish_hex();
}

std::string sha256_bytes(const std::vector<uint8_t> &bytes) {
    return sha256_bytes(bytes.data(), bytes.size());
}

std::string sha256_string(const std::string &text) {
    return sha256_bytes(text.data(), text.size());
}

std::string sha256_file(const fs::path &path, std::string &error) {
    std::error_code ec;
    const auto st = fs::symlink_status(path, ec);
    if (ec || !fs::is_regular_file(st)) {
        error = "Cannot read mod file for hashing.";
        return {};
    }
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "Cannot open mod file for hashing.";
        return {};
    }
    Sha256 h;
    std::array<char, 65536> buf{};
    while (in) {
        in.read(buf.data(), static_cast<std::streamsize>(buf.size()));
        const auto got = in.gcount();
        if (got > 0) h.update(buf.data(), static_cast<size_t>(got));
    }
    if (in.bad()) {
        error = "I/O error while hashing mod file.";
        return {};
    }
    error.clear();
    return h.finish_hex();
}

bool validate_asset_bytes(maps::TransferKind kind,
                          const std::vector<uint8_t> &bytes,
                          std::string &error,
                          const MapValidatorFn &map_validator,
                          const fs::path &staged_file) {
    if (bytes.empty() || bytes.size() > maps::archive_limit) {
        error = "Mod payload is empty or exceeds the maximum size.";
        return false;
    }
    switch (kind) {
    case maps::TransferKind::Map: {
        if (!validate_ustar_map_basic(bytes, error)) return false;
        if (map_validator) {
            if (!staged_file.empty()) {
                return map_validator(staged_file, error);
            }
            // Write to temporary file for map_validator, then clean up.
            std::error_code ec;
            const fs::path tmp = fs::temp_directory_path(ec) /
                                 ("eod-val-" + std::to_string(std::random_device{}()) + ".eodmap");
            std::string write_err;
            if (!write_file_atomic(tmp, bytes.data(), bytes.size(), write_err)) {
                error = write_err;
                return false;
            }
            const bool ok = map_validator(tmp, error);
            fs::remove(tmp, ec);
            return ok;
        }
        return true;
    }
    case maps::TransferKind::Car:
        return validate_car_0tsr(bytes, error);
    case maps::TransferKind::Gametype:
    case maps::TransferKind::Preset: {
        mutator::GametypeConfig cfg;
        std::string parse_err;
        const std::string text(reinterpret_cast<const char *>(bytes.data()), bytes.size());
        if (!mutator::parse_gametype_json(text, cfg, parse_err)) {
            error = "Custom game preset is invalid or corrupted: " +
                    (parse_err.empty() ? std::string("bad JSON") : parse_err);
            return false;
        }
        return true;
    }
    case maps::TransferKind::ModPackage:  // checked by the mod library, which is the only place one can go
        error = "Mod packages cannot be received here.";
        return false;
    default:
        error = "Unsupported mod type received from host.";
        return false;
    }
}

// ---------------------------------------------------------------------------
// SessionManifest
// ---------------------------------------------------------------------------
void SessionManifest::recompute_hash() {
    if (items.empty()) {
        manifest_hash.clear();
        return;
    }
    Sha256 h;
    for (const auto &item : items) {
        const uint8_t k = static_cast<uint8_t>(item.kind);
        h.update(&k, 1);
        h.update(item.id.data(), item.id.size());
        h.update(item.hash.data(), item.hash.size());
        const uint8_t sz[4] = {
            uint8_t((item.size >> 24) & 0xFFu),
            uint8_t((item.size >> 16) & 0xFFu),
            uint8_t((item.size >> 8) & 0xFFu),
            uint8_t(item.size & 0xFFu),
        };
        h.update(sz, 4);
    }
    manifest_hash = h.finish_hex();
}

bool SessionManifest::valid() const {
    if (items.size() > kMaxSessionAssets || source_name.size() > 32) return false;
    if (items.empty()) return manifest_hash.empty();
    if (!maps::valid_sha256_hex(manifest_hash)) return false;
    for (const auto &item : items) {
        if (item.empty() || !item.valid()) return false;
    }
    SessionManifest check = *this;
    check.recompute_hash();
    return check.manifest_hash == manifest_hash;
}

// ---------------------------------------------------------------------------
// HostModStreamer
// ---------------------------------------------------------------------------
void HostModStreamer::clear() {
    manifest_ = {};
    payloads_.clear();
    for (auto &kv : peers_) {
        kv.second.verified_manifest_hash.clear();
        kv.second.active_asset_hash.clear();
        kv.second.progress_pct = 0;
        kv.second.bytes_received = 0;
        kv.second.bytes_total = 0;
        kv.second.stalled = false;
        kv.second.skipped = false;
        kv.second.failed = false;
        kv.second.error.clear();
    }
}

bool HostModStreamer::set_mods_root(const fs::path &mods_root, std::string &error) {
    if (mods_root.empty()) {
        error = "Mods folder is not configured.";
        return false;
    }
    std::error_code ec;
    fs::create_directories(mods_root / "maps", ec);
    fs::create_directories(mods_root / "cars", ec);
    fs::create_directories(mods_root / "gametypes", ec);
    if (ec) {
        error = "Could not initialize local mod folders: " + ec.message();
        return false;
    }
    mods_root_ = mods_root;
    return true;
}

bool HostModStreamer::set_active_session(const fs::path &mods_root,
                                         const std::optional<fs::path> &custom_map_file,
                                         const std::vector<fs::path> &custom_car_files,
                                         const std::optional<mutator::GametypeConfig> &active_preset,
                                         const std::string &version_tag,
                                         std::string &error) {
    if (!mods_root.empty()) {
        std::string root_err;
        if (!set_mods_root(mods_root, root_err)) {
            error = root_err;
            return false;
        }
    }

    SessionManifest next;
    next.source_name = sanitize_slug(source_name_, 24);
    std::map<std::string, HostedPayload> next_payloads;
    const std::string ver = version_tag.empty() ? "1.0" : sanitize_slug(version_tag, 24);

    if (custom_map_file && !custom_map_file->empty()) {
        std::vector<uint8_t> bytes;
        if (!read_file_bytes(*custom_map_file, bytes, error)) return false;
        if (!validate_ustar_map_basic(bytes, error)) return false;
        const std::string fname = host_path_utf8(custom_map_file->filename());
        if (!safe_relative_filename(fname)) {
            error = "Custom map filename contains unsupported characters.";
            return false;
        }
        maps::ContentOffer offer;
        offer.kind = maps::TransferKind::Map;
        offer.id = fname;
        offer.title = host_path_utf8(custom_map_file->stem()).substr(0, 160);
        offer.version = ver;
        offer.source = next.source_name;
        offer.hash = sha256_bytes(bytes);
        offer.size = static_cast<uint32_t>(bytes.size());
        if (!offer.valid()) {
            error = "Custom map metadata failed validation.";
            return false;
        }
        HostedPayload p;
        p.offer = offer;
        p.file_path = *custom_map_file;
        next_payloads[offer.hash] = std::move(p);
        next.items.push_back(std::move(offer));
    }

    for (const auto &car_path : custom_car_files) {
        if (next.items.size() >= kMaxSessionAssets) {
            error = "Too many custom mods active in one session (limit 16).";
            return false;
        }
        if (car_path.empty()) continue;
        std::vector<uint8_t> bytes;
        if (!read_file_bytes(car_path, bytes, error)) return false;
        if (!validate_car_0tsr(bytes, error)) return false;
        const std::string fname = host_path_utf8(car_path.filename());
        if (!safe_relative_filename(fname)) {
            error = "Custom car filename contains unsupported characters.";
            return false;
        }
        maps::ContentOffer offer;
        offer.kind = maps::TransferKind::Car;
        offer.id = fname;
        offer.title = host_path_utf8(car_path.stem()).substr(0, 160);
        offer.version = ver;
        offer.source = next.source_name;
        offer.hash = sha256_bytes(bytes);
        offer.size = static_cast<uint32_t>(bytes.size());
        if (!offer.valid()) {
            error = "Custom car metadata failed validation.";
            return false;
        }
        if (!next_payloads.count(offer.hash)) {
            HostedPayload p;
            p.offer = offer;
            p.file_path = car_path;
            next_payloads[offer.hash] = std::move(p);
            next.items.push_back(std::move(offer));
        }
    }

    for (const auto &package : packages_) {
        const fs::path &file = package.file;
        if (next.items.size() >= kMaxSessionAssets) {
            error = "Too many custom mods active in one session (limit 16).";
            return false;
        }
        std::error_code ec;
        maps::ContentOffer offer;
        offer.kind = maps::TransferKind::ModPackage;
        offer.id = host_path_utf8(file.filename());
        offer.title = package.title.substr(0, 160);
        offer.version = ver;
        offer.source = next.source_name;
        const auto size = fs::file_size(file, ec);
        if (ec || size > maps::archive_limit) {
            error = "\"" + offer.title + "\" is missing or too large to send to other players.";
            return false;
        }
        offer.size = static_cast<uint32_t>(size);
        offer.hash = sha256_file(file, error);
        if (offer.hash.empty()) return false;
        if (!offer.valid()) {
            error = "Mod package metadata failed validation.";
            return false;
        }
        HostedPayload p;
        p.offer = offer;
        p.file_path = file;
        next_payloads[offer.hash] = std::move(p);
        next.items.push_back(std::move(offer));
    }

    if (active_preset.has_value()) {
        if (next.items.size() >= kMaxSessionAssets) {
            error = "Too many custom mods active in one session (limit 16).";
            return false;
        }
        mutator::GametypeConfig clean_cfg = *active_preset;
        clean_cfg.sanitize();
        const std::string json_text = mutator::serialize_gametype_json(clean_cfg);
        std::vector<uint8_t> json_bytes(json_text.begin(), json_text.end());
        if (json_bytes.empty() || json_bytes.size() > maps::archive_limit) {
            error = "Custom game preset serialization is empty or oversized.";
            return false;
        }
        const std::string slug = mutator::slugify_gametype_id(
            clean_cfg.id.empty() ? clean_cfg.name : clean_cfg.id);
        maps::ContentOffer offer;
        offer.kind = maps::TransferKind::Preset;
        offer.id = slug + ".json";
        offer.title = (clean_cfg.name.empty() ? slug : clean_cfg.name).substr(0, 160);
        offer.version = ver;
        offer.source = next.source_name;
        offer.hash = sha256_bytes(json_bytes);
        offer.size = static_cast<uint32_t>(json_bytes.size());
        if (!offer.valid()) {
            error = "Custom game preset metadata failed validation.";
            return false;
        }
        HostedPayload p;
        p.offer = offer;
        p.memory = std::move(json_bytes);
        next_payloads[offer.hash] = std::move(p);
        next.items.push_back(std::move(offer));
    }

    next.recompute_hash();
    manifest_ = std::move(next);
    payloads_ = std::move(next_payloads);
    for (auto &kv : peers_) {
        kv.second.skipped = false;
        kv.second.stalled = false;
        kv.second.failed = false;
        kv.second.error.clear();
        kv.second.progress_pct = manifest_.manifest_hash.empty() ? 100 : 0;
    }
    error.clear();
    return true;
}

bool HostModStreamer::read_chunk(const std::string &hash, uint32_t index, std::vector<uint8_t> &out) const {
    const auto it = payloads_.find(hash);
    if (it == payloads_.end()) return false;
    const HostedPayload &p = it->second;
    const uint32_t len = p.offer.length(index);
    if (!len) return false;
    const size_t offset = size_t(index) * maps::chunk_bytes;
    if (!p.memory.empty()) {
        if (offset + len > p.memory.size()) return false;
        out.assign(p.memory.begin() + static_cast<std::ptrdiff_t>(offset),
                   p.memory.begin() + static_cast<std::ptrdiff_t>(offset + len));
        return true;
    }
    if (p.file_path.empty()) return false;
    std::ifstream in(p.file_path, std::ios::binary);
    if (!in) return false;
    out.resize(len);
    in.seekg(static_cast<std::streamoff>(offset));
    return bool(in.read(reinterpret_cast<char *>(out.data()), len));
}

void HostModStreamer::ensure_peer(uint8_t peer_id, const std::string &peer_name, uint64_t now_us) {
    auto &st = peers_[peer_id];
    st.peer_id = peer_id;
    st.peer_name = peer_name;
    if (!st.last_progress_us) st.last_progress_us = now_us;
}

void HostModStreamer::remove_peer(uint8_t peer_id) {
    peers_.erase(peer_id);
}

void HostModStreamer::on_peer_status(uint8_t peer_id,
                                     const std::string &verified_manifest_hash,
                                     const std::string &active_asset_hash,
                                     uint8_t progress_pct,
                                     uint32_t bytes_received,
                                     uint32_t bytes_total,
                                     bool failed,
                                     const std::string &error,
                                     uint64_t now_us) {
    auto &st = peers_[peer_id];
    st.peer_id = peer_id;
    const bool progressed = bytes_received > st.bytes_received ||
                            verified_manifest_hash != st.verified_manifest_hash ||
                            progress_pct > st.progress_pct;
    st.verified_manifest_hash = verified_manifest_hash;
    st.active_asset_hash = active_asset_hash;
    st.progress_pct = std::min<uint8_t>(progress_pct, 100);
    st.bytes_received = bytes_received;
    st.bytes_total = bytes_total;
    st.failed = failed;
    st.error = error;
    if (progressed || verified_manifest_hash == manifest_.manifest_hash) {
        st.last_progress_us = now_us;
        st.stalled = false;
    }
    if (verified_manifest_hash == manifest_.manifest_hash) {
        st.progress_pct = 100;
        st.skipped = false;
        st.stalled = false;
        st.failed = false;
        st.error.clear();
    }
}

void HostModStreamer::on_peer_chunk_served(uint8_t peer_id, uint64_t now_us) {
    auto it = peers_.find(peer_id);
    if (it != peers_.end()) {
        it->second.last_progress_us = now_us;
        it->second.stalled = false;
    }
}

bool HostModStreamer::set_peer_skipped(uint8_t peer_id, bool skip) {
    auto it = peers_.find(peer_id);
    if (it == peers_.end()) return false;
    it->second.skipped = skip;
    return true;
}

void HostModStreamer::poll_stalls(uint64_t now_us, uint64_t stall_timeout_us) {
    if (manifest_.manifest_hash.empty()) return;
    for (auto &kv : peers_) {
        PeerStreamState &st = kv.second;
        if (st.verified_manifest_hash == manifest_.manifest_hash || st.skipped) {
            st.stalled = false;
            continue;
        }
        if (st.last_progress_us && now_us > st.last_progress_us &&
            (now_us - st.last_progress_us) >= stall_timeout_us) {
            st.stalled = true;
        }
    }
}

bool HostModStreamer::peer_ready_for_start(uint8_t peer_id) const {
    if (manifest_.manifest_hash.empty()) return true;
    const auto it = peers_.find(peer_id);
    if (it == peers_.end()) return false;
    return it->second.verified_manifest_hash == manifest_.manifest_hash || it->second.skipped;
}

bool HostModStreamer::all_peers_ready_for_start() const {
    if (manifest_.manifest_hash.empty()) return true;
    for (const auto &kv : peers_) {
        if (!peer_ready_for_start(kv.first)) return false;
    }
    return true;
}

std::optional<uint8_t> HostModStreamer::first_stalled_peer() const {
    for (const auto &kv : peers_) {
        if ((kv.second.stalled || kv.second.failed) && !kv.second.skipped &&
            kv.second.verified_manifest_hash != manifest_.manifest_hash) {
            return kv.first;
        }
    }
    return std::nullopt;
}

const PeerStreamState *HostModStreamer::peer_state(uint8_t peer_id) const {
    const auto it = peers_.find(peer_id);
    return it == peers_.end() ? nullptr : &it->second;
}

std::vector<PeerStreamState> HostModStreamer::peer_states() const {
    std::vector<PeerStreamState> out;
    out.reserve(peers_.size());
    for (const auto &kv : peers_) out.push_back(kv.second);
    return out;
}

std::string HostModStreamer::lobby_progress_summary() const {
    if (manifest_.items.empty() || peers_.empty()) return {};
    size_t ready = 0;
    const PeerStreamState *slowest = nullptr;
    for (const auto &kv : peers_) {
        const auto &st = kv.second;
        if (st.verified_manifest_hash == manifest_.manifest_hash || st.skipped) {
            ++ready;
        } else if (!slowest || st.progress_pct < slowest->progress_pct) {
            slowest = &st;
        }
    }
    if (!slowest) return {};
    const std::string name = slowest->peer_name.empty() ? ("Player " + std::to_string(slowest->peer_id)) : slowest->peer_name;
    if (slowest->failed) {
        return name + "'s mod download failed — Kick or Skip to start";
    }
    if (slowest->stalled) {
        return name + "'s mod download stalled (" + std::to_string(slowest->progress_pct) + "%) — Kick or Skip to start";
    }
    return "Streaming session mods: " + std::to_string(ready) + "/" + std::to_string(peers_.size()) +
           " ready (" + name + " " + std::to_string(slowest->progress_pct) + "%)";
}

// ---------------------------------------------------------------------------
// GuestModStreamer
// ---------------------------------------------------------------------------
void GuestModStreamer::stop_fetch() {
    if (fetch_) fetch_->cancel = true;
    fetch_.reset();
}

void GuestModStreamer::deactivate_session() {
    stop_fetch();
    download_.clear();
    if (!session_overlay_dir_.empty()) {
        std::error_code ec;
        fs::remove_all(session_overlay_dir_, ec);
        session_overlay_dir_.clear();
    }
}

void GuestModStreamer::reset() {
    deactivate_session();
    manifest_ = {};
    verified_manifest_hash_.clear();
    queue_.clear();
    completed_items_ = 0;
    bytes_completed_ = 0;
    total_download_bytes_ = 0;
    next_request_us_ = 0;
    last_window_ = 0;
    stalled_ = false;
    failed_ = false;
    skipped_by_host_ = false;
    last_error_.clear();
    persisted_.clear();
    active_preset_.reset();
}

bool GuestModStreamer::try_satisfy_from_library(const maps::ContentOffer &offer, PersistedAsset &out) {
    if (mods_root_.empty()) return false;
    if (offer.kind == maps::TransferKind::ModPackage) {
        if (!package_store_ || !package_store_.has(offer.hash)) return false;
        out.kind = offer.kind; out.id = offer.id; out.title = offer.title; out.version = offer.version;
        out.source = offer.source; out.hash = offer.hash; out.already_present = true;
        return true;
    }
    const ContentKind ckind = static_cast<ContentKind>(offer.kind);
    const fs::path lib_dir = mods_root_ / content_kind_subdir(ckind);
    std::error_code ec;
    if (!fs::is_directory(lib_dir, ec)) return false;

    const std::string want_ext = lower_ascii(host_path_utf8(host_path(offer.id).extension()));
    for (fs::directory_iterator it(lib_dir, ec), end; !ec && it != end; it.increment(ec)) {
        const auto &entry = *it;
        if (!fs::is_regular_file(entry.symlink_status(ec))) continue;
        if (!want_ext.empty() && lower_ascii(host_path_utf8(entry.path().extension())) != want_ext) continue;
        if (entry.file_size(ec) != offer.size) continue;
        std::string hash_err;
        if (sha256_file(entry.path(), hash_err) != offer.hash) continue;

        std::vector<uint8_t> bytes;
        std::string val_err;
        if (!read_file_bytes(entry.path(), bytes, val_err)) continue;
        if (!validate_asset_bytes(offer.kind, bytes, val_err, map_validator_, entry.path())) continue;

        out.kind = offer.kind;
        out.id = offer.id;
        out.title = offer.title;
        out.version = offer.version;
        out.source = offer.source;
        out.hash = offer.hash;
        out.library_path = entry.path();
        out.already_present = true;
        out.renamed_clash = false;

        if (offer.kind == maps::TransferKind::Car && !session_overlay_dir_.empty()) {
            const fs::path overlay_car = session_overlay_dir_ / "DATA" / "CAR" / host_path(offer.id);
            if (!write_file_atomic(overlay_car, bytes.data(), bytes.size(), val_err)) {
                return false;
            }
            out.session_overlay_path = overlay_car;
        } else if (offer.kind == maps::TransferKind::Gametype || offer.kind == maps::TransferKind::Preset) {
            mutator::GametypeConfig cfg;
            const std::string text(reinterpret_cast<const char *>(bytes.data()), bytes.size());
            if (mutator::parse_gametype_json(text, cfg, val_err)) {
                active_preset_ = std::move(cfg);
            }
        }
        return true;
    }
    return false;
}

bool GuestModStreamer::persist_and_stage(const maps::ContentOffer &offer,
                                         const std::vector<uint8_t> &bytes,
                                         const fs::path *staged_file,
                                         PersistedAsset &out,
                                         std::string &error) {
    if (sha256_bytes(bytes) != offer.hash) {
        error = "Downloaded " + std::string(content_kind_name(static_cast<ContentKind>(offer.kind))) +
                " '" + offer.title + "' failed integrity check (corrupted data).";
        return false;
    }
    if (offer.kind == maps::TransferKind::ModPackage) {
        if (!package_store_ || !staged_file) {
            error = "The mod library is not available";
            return false;
        }
        if (!package_store_.install(*staged_file, error)) return false;
        out.kind = offer.kind; out.id = offer.id; out.title = offer.title; out.version = offer.version;
        out.source = offer.source; out.hash = offer.hash;
        return true;
    }
    if (!validate_asset_bytes(offer.kind, bytes, error, map_validator_, staged_file ? *staged_file : fs::path{})) {
        return false;
    }

    const ContentKind ckind = static_cast<ContentKind>(offer.kind);
    const fs::path lib_dir = mods_root_ / content_kind_subdir(ckind);
    ClashSafeTarget target;
    auto hasher = [](const fs::path &p, std::string &err) { return sha256_file(p, err); };
    if (!resolve_keep_both_destination(lib_dir, offer.id, offer.hash, offer.version, offer.source,
                                       hasher, target, error)) {
        return false;
    }

    // Persist into the guest's local library (Download & Keep, never overwriting same-name mods).
    if (offer.kind == maps::TransferKind::Gametype || offer.kind == maps::TransferKind::Preset) {
        mutator::GametypeConfig cfg;
        std::string parse_err;
        const std::string text(reinterpret_cast<const char *>(bytes.data()), bytes.size());
        if (!mutator::parse_gametype_json(text, cfg, parse_err)) {
            error = "Downloaded preset '" + offer.title + "' could not be parsed.";
            return false;
        }
        active_preset_ = cfg; // Keep exact host ruleset active for the online session!
    }
    if (!target.already_present) {
        if (!write_file_atomic(target.path, bytes.data(), bytes.size(), error)) return false;
    }

    out.kind = offer.kind;
    out.id = offer.id;
    out.title = offer.title;
    out.version = offer.version;
    out.source = offer.source;
    out.hash = offer.hash;
    out.library_path = target.path;
    out.already_present = target.already_present;
    out.renamed_clash = target.renamed_clash;

    if (offer.kind == maps::TransferKind::Car && !session_overlay_dir_.empty()) {
        const fs::path overlay_car = session_overlay_dir_ / "DATA" / "CAR" / host_path(offer.id);
        if (!write_file_atomic(overlay_car, bytes.data(), bytes.size(), error)) return false;
        out.session_overlay_path = overlay_car;
    }
    return true;
}

bool GuestModStreamer::start_next_download(uint64_t now_us, bool from_host_only) {
    stop_fetch();
    if (completed_items_ >= queue_.size()) {
        verified_manifest_hash_ = manifest_.manifest_hash;
        download_.clear();
        return true;
    }
    const auto &next = queue_[completed_items_];
    std::string err;
    if (!download_.open(mods_root_ / ".staging", next, now_us, err)) {
        last_error_ = "Could not start downloading '" + next.title + "': " + err;
        failed_ = true;
        download_.clear();
        return false;
    }
    next_request_us_ = 0;
    last_window_ = 0;
    stalled_ = false;
    if (!from_host_only && next.kind == maps::TransferKind::ModPackage && package_source_) {
        fetch_ = package_source_(next.hash, next.size, mods_root_ / ".staging" / (next.hash + ".online"));
        fetch_seen_ = fetch_status_us_ = 0;
        fetch_progress_us_ = now_us;
    }
    return true;
}

bool GuestModStreamer::poll_fetch(uint64_t now_us, const SendStatusFn &send_status) {
    const int state = fetch_->state;
    if (const uint64_t got = fetch_->received; got != fetch_seen_) { fetch_seen_ = got; fetch_progress_us_ = now_us; }
    if (state == workshop::PackageFetch::Done) {
        const auto done = std::move(fetch_);
        std::vector<uint8_t> payload;
        std::string err;
        std::error_code ec;
        const bool read = read_file_bytes(done->file, payload, err);
        if (read) finish_item(payload, done->file, now_us, send_status);
        fs::remove(done->file, ec);
        if (read) return true;
    } else if (state == workshop::PackageFetch::Running && now_us - fetch_progress_us_ < kFetchPatienceUs) {
        if (send_status && now_us - fetch_status_us_ >= 500000) {
            fetch_status_us_ = now_us;
            const auto p = progress();
            send_status(verified_manifest_hash_, download_.offer().hash, static_cast<uint8_t>(p.percent()),
                        static_cast<uint32_t>(p.bytes_received), static_cast<uint32_t>(p.bytes_total), false, "");
        }
        return true;
    }
    std::fprintf(stderr, "[netplay-mod] '%s' is not coming from the mod host; asking the lobby host\n", download_.offer().title.c_str());
    if (!start_next_download(now_us, true)) { fail_to_lobby(last_error_, send_status); return true; }
    return false;
}

void GuestModStreamer::fail_to_lobby(const std::string &reason, const SendStatusFn &send_status) {
    deactivate_session();
    queue_.clear();
    failed_ = true;
    last_error_ = reason;
    std::fprintf(stderr, "[netplay-mod] %s\n", reason.c_str());
    verified_manifest_hash_.clear();
    if (send_status) {
        send_status(verified_manifest_hash_, "", 0, 0, static_cast<uint32_t>(total_download_bytes_), true, last_error_);
    }
}

bool GuestModStreamer::apply_manifest(const fs::path &mods_root,
                                      const SessionManifest &remote_manifest,
                                      uint64_t now_us,
                                      std::string &out_error) {
    if (!remote_manifest.valid()) {
        out_error = "Received an invalid or corrupted mod manifest from the host. Returned to lobby.";
        fail_to_lobby(out_error, nullptr);
        return false;
    }
    // Do not wipe an in-progress download when the host re-broadcasts the same manifest!
    if (remote_manifest.manifest_hash == manifest_.manifest_hash && !failed_ &&
        (verified_manifest_hash_ == remote_manifest.manifest_hash || download_.active())) {
        out_error.clear();
        return true;
    }

    deactivate_session();
    mods_root_ = mods_root;
    manifest_ = remote_manifest;
    verified_manifest_hash_.clear();
    queue_.clear();
    completed_items_ = 0;
    bytes_completed_ = 0;
    total_download_bytes_ = 0;
    stalled_ = false;
    failed_ = false;
    skipped_by_host_ = false;
    last_error_.clear();
    persisted_.clear();
    active_preset_.reset();

    if (manifest_.items.empty()) {
        verified_manifest_hash_.clear();
        out_error.clear();
        return true;
    }

    std::error_code ec;
    session_overlay_dir_ = mods_root_ / ".session_overlay";
    fs::create_directories(session_overlay_dir_, ec);
    if (ec) {
        out_error = "Could not create session mod overlay folder: " + ec.message();
        fail_to_lobby(out_error, nullptr);
        return false;
    }

    for (const auto &item : manifest_.items) {
        total_download_bytes_ += item.size;
        PersistedAsset cached;
        if (try_satisfy_from_library(item, cached)) {
            persisted_.push_back(std::move(cached));
            bytes_completed_ += item.size;
        } else {
            queue_.push_back(item);
        }
    }

    if (queue_.empty()) {
        verified_manifest_hash_ = manifest_.manifest_hash;
        out_error.clear();
        return true;
    }

    if (!start_next_download(now_us)) {
        out_error = last_error_;
        return false;
    }
    out_error.clear();
    return true;
}

void GuestModStreamer::poll(uint64_t now_us,
                            const SendRequestFn &send_request,
                            const SendStatusFn &send_status,
                            uint64_t stall_timeout_us) {
    if (failed_ || ready() || !download_.active()) return;
    if (fetch_ && poll_fetch(now_us, send_status)) return;
    if (download_.is_stalled(now_us, stall_timeout_us)) {
        stalled_ = true;
        const auto &offer = download_.offer();
        last_error_ = "Download of " + std::string(maps::transfer_kind_label(offer.kind)) + " '" +
                      offer.title + "' stalled. Waiting for host or retry.";
        if (send_status) {
            const auto p = progress();
            send_status(verified_manifest_hash_, offer.hash, static_cast<uint8_t>(p.percent()),
                        static_cast<uint32_t>(p.bytes_received), static_cast<uint32_t>(p.bytes_total),
                        false, last_error_);
        }
    }
    // Ask for each window once as the first gap moves on; ask again for what is missing after a silent period.
    const uint32_t first = download_.window().first, end = std::min(first + maps::window_chunks * maps::window_blocks, download_.offer().chunks());
    if (now_us >= next_request_us_ && now_us >= download_.last_progress_us() + (last_window_ ? kDefaultRequestPeriodUs : 0)) last_window_ = first;
    for (last_window_ = std::max(last_window_, first); last_window_ < end; last_window_ += maps::window_chunks) {
        if (last_window_ != first && end != download_.offer().chunks() && end - last_window_ < maps::window_chunks) break;
        const auto win = download_.window(last_window_);
        if (win.missing && send_request) send_request(download_.offer().hash, win.first, win.missing);
        next_request_us_ = now_us + kDefaultRequestPeriodUs;
    }
}

bool GuestModStreamer::accept_chunk(const std::string &hash,
                                    uint32_t index,
                                    const uint8_t *data,
                                    size_t length,
                                    uint64_t now_us,
                                    const SendStatusFn &send_status) {
    if (failed_ || ready() || fetch_ || !download_.active() || hash != download_.offer().hash) return false;
    std::string err;
    if (!download_.accept(index, data, length, now_us, err)) {
        if (!err.empty()) {
            fail_to_lobby("Mod download failed: " + err, send_status);
        }
        return false;
    }
    stalled_ = false;
    if (!download_.complete()) {
        if (send_status && (index % 8 == 0)) {
            const auto p = progress();
            send_status(verified_manifest_hash_, hash, static_cast<uint8_t>(p.percent()),
                        static_cast<uint32_t>(p.bytes_received), static_cast<uint32_t>(p.bytes_total),
                        false, "");
        }
        return true;
    }

    std::vector<uint8_t> payload;
    if (!download_.read_staged(payload, err)) {
        fail_to_lobby("Mod download failed: " + err, send_status);
        return false;
    }

    return finish_item(payload, download_.path(), now_us, send_status);
}

bool GuestModStreamer::finish_item(const std::vector<uint8_t> &payload, const fs::path &staged_path, uint64_t now_us,
                                   const SendStatusFn &send_status) {
    const maps::ContentOffer completed_offer = download_.offer();
    std::string err;
    PersistedAsset persisted_item;
    if (!persist_and_stage(completed_offer, payload, &staged_path, persisted_item, err)) {
        fail_to_lobby("Corrupt or invalid host mod '" + completed_offer.title + "': " + err, send_status);
        return false;
    }
    persisted_.push_back(std::move(persisted_item));
    bytes_completed_ += completed_offer.size;
    ++completed_items_;
    download_.clear();

    if (!start_next_download(now_us)) {
        fail_to_lobby(last_error_, send_status);
        return false;
    }
    if (send_status) {
        const auto p = progress();
        send_status(verified_manifest_hash_, ready() ? std::string() : download_.offer().hash,
                    static_cast<uint8_t>(p.percent()),
                    static_cast<uint32_t>(p.bytes_received),
                    static_cast<uint32_t>(p.bytes_total),
                    false, "");
    }
    return true;
}

maps::TransferProgress GuestModStreamer::progress() const {
    maps::TransferProgress p;
    p.item_count = static_cast<uint32_t>(manifest_.items.size());
    p.bytes_total = total_download_bytes_;
    p.bytes_received = bytes_completed_ + (fetch_ ? fetch_->received.load() : download_.active() ? download_.received_bytes() : 0);
    p.failed = failed_;
    p.error = last_error_;
    p.stalled = stalled_;
    if (ready()) {
        p.complete = true;
        p.item_index = p.item_count;
        p.bytes_received = p.bytes_total;
        return p;
    }
    if (download_.active()) {
        const auto &offer = download_.offer();
        p.active = true;
        p.kind = offer.kind;
        p.id = offer.id;
        p.title = offer.title;
        p.item_index = static_cast<uint32_t>(persisted_.size());
        p.started_us = download_.started_us();
        p.last_progress_us = download_.last_progress_us();
        p.rate_bps = download_.rate_bps(download_.last_progress_us());
    }
    return p;
}

std::optional<fs::path> GuestModStreamer::active_map_path() const {
    for (const auto &item : persisted_) {
        if (item.kind == maps::TransferKind::Map && !item.library_path.empty()) {
            return item.library_path;
        }
    }
    return std::nullopt;
}

// ---------------------------------------------------------------------------
// RT-19: Single-File Discord Share Bundle (.eodshare) Export / Import
// ---------------------------------------------------------------------------
bool export_share_bundle(const ShareBundle &bundle,
                         const fs::path &out_file,
                         std::string &error,
                         const MapValidatorFn &map_validator) {
    struct RawMember {
        maps::TransferKind kind;
        std::string filename;
        std::string title;
        std::string version;
        std::vector<uint8_t> bytes;
    };
    std::vector<RawMember> members;

    if (bundle.map.has_value()) {
        const auto &m = *bundle.map;
        if (!safe_relative_filename(m.filename) ||
            !validate_asset_bytes(maps::TransferKind::Map, m.bytes, error, map_validator)) {
            if (error.empty()) error = "Invalid custom map in share bundle.";
            return false;
        }
        members.push_back({maps::TransferKind::Map, m.filename, m.title.empty() ? m.filename : m.title,
                           m.version.empty() ? bundle.version : m.version, m.bytes});
    }
    for (const auto &c : bundle.cars) {
        if (!safe_relative_filename(c.filename) ||
            !validate_asset_bytes(maps::TransferKind::Car, c.bytes, error)) {
            if (error.empty()) error = "Invalid custom car in share bundle.";
            return false;
        }
        members.push_back({maps::TransferKind::Car, c.filename, c.title.empty() ? c.filename : c.title,
                           c.version.empty() ? bundle.version : c.version, c.bytes});
    }
    if (bundle.preset.has_value()) {
        mutator::GametypeConfig cfg = *bundle.preset;
        cfg.sanitize();
        const std::string json_text = mutator::serialize_gametype_json(cfg);
        std::vector<uint8_t> json_bytes(json_text.begin(), json_text.end());
        const std::string slug = mutator::slugify_gametype_id(cfg.id.empty() ? cfg.name : cfg.id);
        members.push_back({maps::TransferKind::Preset, slug + ".json",
                           cfg.name.empty() ? slug : cfg.name, bundle.version, std::move(json_bytes)});
    }
    if (members.empty()) {
        error = "Nothing to export: choose a custom map, custom car, or custom game preset.";
        return false;
    }
    if (members.size() > kMaxSessionAssets) {
        error = "Too many assets in share bundle (limit 16).";
        return false;
    }

    std::vector<uint8_t> body;
    body.insert(body.end(), kShareMagic, kShareMagic + sizeof(kShareMagic));
    write_be32(body, 1u); // format version
    write_str(body, bundle.title.empty() ? "EoD Share Pack" : bundle.title, 160);
    write_str(body, bundle.author.empty() ? "Host" : bundle.author, 64);
    write_str(body, bundle.version.empty() ? "1.0.0" : bundle.version, 32);
    write_str(body, bundle.notes, 256);
    write_be32(body, static_cast<uint32_t>(members.size()));

    uint64_t total_payload = 0;
    for (const auto &m : members) {
        total_payload += m.bytes.size();
        if (total_payload > maps::archive_limit) {
            error = "Share bundle exceeds the 256 MB limit.";
            return false;
        }
        body.push_back(static_cast<uint8_t>(m.kind));
        write_str(body, m.filename, 96);
        write_str(body, m.title, 160);
        write_str(body, m.version, 32);
        const std::string h = sha256_bytes(m.bytes);
        write_str(body, h, 64);
        write_be32(body, static_cast<uint32_t>(m.bytes.size()));
        body.insert(body.end(), m.bytes.begin(), m.bytes.end());
    }

    const std::string bundle_hash = sha256_bytes(body);
    body.insert(body.end(), bundle_hash.begin(), bundle_hash.end());
    if (!write_file_atomic(out_file, body.data(), body.size(), error)) return false;
    error.clear();
    return true;
}

bool export_session_for_discord(const std::string &title,
                                const std::string &author,
                                const std::string &version,
                                const std::optional<fs::path> &custom_map_file,
                                const std::vector<fs::path> &custom_car_files,
                                const std::optional<mutator::GametypeConfig> &active_preset,
                                const fs::path &out_file,
                                std::string &error,
                                const MapValidatorFn &map_validator) {
    ShareBundle bundle;
    bundle.title = title;
    bundle.author = author;
    bundle.version = version.empty() ? "1.0.0" : version;
    if (custom_map_file && !custom_map_file->empty()) {
        ShareAsset asset;
        asset.kind = maps::TransferKind::Map;
        asset.filename = host_path_utf8(custom_map_file->filename());
        asset.title = host_path_utf8(custom_map_file->stem());
        asset.version = bundle.version;
        if (!read_file_bytes(*custom_map_file, asset.bytes, error)) return false;
        bundle.map = std::move(asset);
    }
    for (const auto &car_path : custom_car_files) {
        if (car_path.empty()) continue;
        ShareAsset asset;
        asset.kind = maps::TransferKind::Car;
        asset.filename = host_path_utf8(car_path.filename());
        asset.title = host_path_utf8(car_path.stem());
        asset.version = bundle.version;
        if (!read_file_bytes(car_path, asset.bytes, error)) return false;
        bundle.cars.push_back(std::move(asset));
    }
    bundle.preset = active_preset;
    return export_share_bundle(bundle, out_file, error, map_validator);
}

bool import_share_bundle(const fs::path &in_file,
                         const fs::path &mods_root,
                         const std::string &source_tag,
                         ImportResult &out,
                         std::string &error,
                         const MapValidatorFn &map_validator) {
    out = {};
    if (mods_root.empty()) {
        error = "Local mods library folder is not configured.";
        return false;
    }
    std::vector<uint8_t> raw;
    if (!read_file_bytes(in_file, raw, error)) return false;

    const std::string effective_source = source_tag.empty() ? "discord" : sanitize_slug(source_tag, 24);
    const std::string ext = lower_ascii(host_path_utf8(in_file.extension()));

    // Convenience: allow importing a standalone .eodmap or .json preset directly.
    if (raw.size() < sizeof(kShareMagic) || std::memcmp(raw.data(), kShareMagic, sizeof(kShareMagic)) != 0) {
        if (ext == ".eodmap" || ext == ".json") {
            const maps::TransferKind kind = (ext == ".eodmap") ? maps::TransferKind::Map : maps::TransferKind::Preset;
            if (!validate_asset_bytes(kind, raw, error, map_validator, kind == maps::TransferKind::Map ? in_file : fs::path{})) {
                return false;
            }
            const std::string hash = sha256_bytes(raw);
            const fs::path lib_dir = mods_root / content_kind_subdir(static_cast<ContentKind>(kind));
            ClashSafeTarget target;
            auto hasher = [](const fs::path &p, std::string &err) { return sha256_file(p, err); };
            if (!resolve_keep_both_destination(lib_dir, host_path_utf8(in_file.filename()), hash, "1.0",
                                               effective_source, hasher, target, error)) {
                return false;
            }
            if (kind == maps::TransferKind::Preset) {
                mutator::GametypeConfig cfg;
                std::string parse_err;
                const std::string text(reinterpret_cast<const char *>(raw.data()), raw.size());
                if (!mutator::parse_gametype_json(text, cfg, parse_err)) {
                    error = "Preset file is invalid or corrupted.";
                    return false;
                }
                out.imported_preset = cfg;
            }
            if (!target.already_present) {
                if (!write_file_atomic(target.path, raw.data(), raw.size(), error)) return false;
            }
            PersistedAsset saved;
            saved.kind = kind;
            saved.id = host_path_utf8(in_file.filename());
            saved.title = host_path_utf8(in_file.stem());
            saved.version = "1.0";
            saved.source = effective_source;
            saved.hash = hash;
            saved.library_path = target.path;
            saved.already_present = target.already_present;
            saved.renamed_clash = target.renamed_clash;
            out.title = saved.title;
            out.author = effective_source;
            out.version = "1.0";
            out.saved_items.push_back(std::move(saved));
            error.clear();
            return true;
        }
        error = "This file is not a valid EoD share bundle ('.eodshare'), map, or preset.";
        return false;
    }

    if (raw.size() < sizeof(kShareMagic) + 64 + 8) {
        error = "Share bundle is truncated or corrupted.";
        return false;
    }
    const size_t body_len = raw.size() - 64;
    const std::string expected_hash(reinterpret_cast<const char *>(raw.data() + body_len), 64);
    if (!maps::valid_sha256_hex(expected_hash) || sha256_bytes(raw.data(), body_len) != expected_hash) {
        error = "Share bundle failed integrity verification (file was modified or corrupted).";
        return false;
    }

    const uint8_t *p = raw.data() + sizeof(kShareMagic);
    const uint8_t *const e = raw.data() + body_len;
    uint32_t fmt_ver = 0;
    if (!read_be32(p, e, fmt_ver) || fmt_ver != 1u) {
        error = "Share bundle uses an unsupported format version.";
        return false;
    }
    std::string notes;
    uint32_t count = 0;
    if (!read_str(p, e, out.title, 160) || !read_str(p, e, out.author, 64) ||
        !read_str(p, e, out.version, 32) || !read_str(p, e, notes, 256) ||
        !read_be32(p, e, count) || count == 0 || count > kMaxSessionAssets) {
        error = "Share bundle header is truncated or contains invalid metadata.";
        return false;
    }

    struct ParsedMember {
        maps::TransferKind kind;
        std::string filename, title, version, hash;
        std::vector<uint8_t> bytes;
    };
    std::vector<ParsedMember> parsed;
    parsed.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        if (p >= e) {
            error = "Share bundle ended unexpectedly while reading mod entries.";
            return false;
        }
        ParsedMember m;
        const uint8_t k = *p++;
        if (k < static_cast<uint8_t>(maps::TransferKind::Map) ||
            k > static_cast<uint8_t>(maps::TransferKind::ModPackage)) {
            error = "Share bundle contains an unsupported mod type.";
            return false;
        }
        m.kind = static_cast<maps::TransferKind>(k);
        uint32_t m_size = 0;
        if (!read_str(p, e, m.filename, 96) || !read_str(p, e, m.title, 160) ||
            !read_str(p, e, m.version, 32) || !read_str(p, e, m.hash, 64) ||
            !read_be32(p, e, m_size) || !safe_relative_filename(m.filename) ||
            !maps::valid_sha256_hex(m.hash) || m_size == 0 || m_size > maps::archive_limit ||
            size_t(e - p) < m_size) {
            error = "Share bundle contains a malformed or unsafe mod entry.";
            return false;
        }
        m.bytes.assign(p, p + m_size);
        p += m_size;
        if (sha256_bytes(m.bytes) != m.hash) {
            error = "Mod '" + m.title + "' inside share bundle failed checksum verification.";
            return false;
        }
        if (!validate_asset_bytes(m.kind, m.bytes, error, map_validator)) {
            return false;
        }
        parsed.push_back(std::move(m));
    }
    if (p != e) {
        error = "Share bundle has unexpected trailing bytes.";
        return false;
    }

    // All members validated! Now persist clash-safely into mods_root.
    const std::string src_label = !out.author.empty() ? sanitize_slug(out.author, 24) : effective_source;
    auto hasher = [](const fs::path &fp, std::string &err) { return sha256_file(fp, err); };
    for (const auto &m : parsed) {
        const fs::path lib_dir = mods_root / content_kind_subdir(static_cast<ContentKind>(m.kind));
        ClashSafeTarget target;
        if (!resolve_keep_both_destination(lib_dir, m.filename, m.hash, m.version, src_label,
                                           hasher, target, error)) {
            return false;
        }
        if (m.kind == maps::TransferKind::Gametype || m.kind == maps::TransferKind::Preset) {
            mutator::GametypeConfig cfg;
            std::string parse_err;
            const std::string text(reinterpret_cast<const char *>(m.bytes.data()), m.bytes.size());
            if (!mutator::parse_gametype_json(text, cfg, parse_err)) {
                error = "Preset '" + m.title + "' inside share bundle is invalid.";
                return false;
            }
            out.imported_preset = cfg;
        }
        if (!target.already_present) {
            if (!write_file_atomic(target.path, m.bytes.data(), m.bytes.size(), error)) return false;
        }
        PersistedAsset saved;
        saved.kind = m.kind;
        saved.id = m.filename;
        saved.title = m.title;
        saved.version = m.version;
        saved.source = src_label;
        saved.hash = m.hash;
        saved.library_path = target.path;
        saved.already_present = target.already_present;
        saved.renamed_clash = target.renamed_clash;
        out.saved_items.push_back(std::move(saved));
    }

    error.clear();
    return true;
}

// ---------------------------------------------------------------------------
// Wire Codecs
// ---------------------------------------------------------------------------
void put_manifest(Writer &w, const SessionManifest &m) {
    w.str(m.source_name, 32);
    w.str(m.manifest_hash, 64);
    const size_t n = std::min(m.items.size(), kMaxSessionAssets);
    w.u8(static_cast<uint32_t>(n));
    for (size_t i = 0; i < n; ++i) {
        const auto &it = m.items[i];
        w.u8(static_cast<uint8_t>(it.kind));
        w.str(it.id, 96);
        w.str(it.title, 160);
        w.str(it.version, 32);
        w.str(it.source, 32);
        w.str(it.hash, 64);
        w.u32(it.size);
    }
}

bool get_manifest(Reader &r, SessionManifest &out) {
    SessionManifest m;
    m.source_name = r.str();
    m.manifest_hash = r.str();
    const uint32_t count = r.u8();
    if (!r.ok || count > kMaxSessionAssets) return false;
    m.items.reserve(count);
    for (uint32_t i = 0; i < count && r.ok; ++i) {
        maps::ContentOffer item;
        item.kind = static_cast<maps::TransferKind>(r.u8());
        item.id = r.str();
        item.title = r.str();
        item.version = r.str();
        item.source = r.str();
        item.hash = r.str();
        item.size = r.u32();
        if (!r.ok || item.empty() || !item.valid()) return false;
        m.items.push_back(std::move(item));
    }
    if (!r.ok || r.p != r.e || !m.valid()) return false;
    out = std::move(m);
    return true;
}

void put_mod_request(Writer &w, const std::string &hash, uint32_t first, uint32_t missing) {
    w.str(hash, 64);
    w.u32(first);
    w.u32(missing);
}

bool get_mod_request(Reader &r, std::string &hash, uint32_t &first, uint32_t &missing) {
    hash = r.str();
    first = r.u32();
    missing = r.u32();
    return r.ok && r.p == r.e && maps::valid_sha256_hex(hash) && missing != 0;
}

void put_mod_chunk(Writer &w, const std::string &hash, uint32_t index, const std::vector<uint8_t> &bytes) {
    w.str(hash, 64);
    w.u32(index);
    w.b.insert(w.b.end(), bytes.begin(), bytes.end());
}

bool get_mod_chunk(Reader &r, std::string &hash, uint32_t &index, const uint8_t *&data, size_t &length) {
    hash = r.str();
    index = r.u32();
    if (!r.ok || !maps::valid_sha256_hex(hash)) return false;
    data = r.p;
    length = static_cast<size_t>(r.e - r.p);
    return length > 0 && length <= maps::chunk_bytes;
}

void put_mod_status(Writer &w,
                    const std::string &verified_manifest_hash,
                    const std::string &active_hash,
                    uint8_t progress_pct,
                    uint32_t bytes_rx,
                    uint32_t bytes_total,
                    bool failed,
                    const std::string &error) {
    w.str(verified_manifest_hash, 64);
    w.str(active_hash, 64);
    w.u8(std::min<uint8_t>(progress_pct, 100));
    w.u32(bytes_rx);
    w.u32(bytes_total);
    w.u8(failed ? 1u : 0u);
    w.str(error, 160);
}

bool get_mod_status(Reader &r,
                    std::string &verified_manifest_hash,
                    std::string &active_hash,
                    uint8_t &progress_pct,
                    uint32_t &bytes_rx,
                    uint32_t &bytes_total,
                    bool &failed,
                    std::string &error) {
    verified_manifest_hash = r.str();
    active_hash = r.str();
    const uint32_t pct = r.u8();
    bytes_rx = r.u32();
    bytes_total = r.u32();
    const uint32_t f = r.u8();
    error = r.str();
    if (!r.ok || r.p != r.e || pct > 100 || f > 1) return false;
    if (!verified_manifest_hash.empty() && !maps::valid_sha256_hex(verified_manifest_hash)) return false;
    if (!active_hash.empty() && !maps::valid_sha256_hex(active_hash)) return false;
    progress_pct = static_cast<uint8_t>(pct);
    failed = (f != 0);
    return true;
}

void put_mod_skip(Writer &w, bool skipped, const std::string &reason) {
    w.u8(skipped ? 1u : 0u);
    w.str(reason, 160);
}

bool get_mod_skip(Reader &r, bool &skipped, std::string &reason) {
    const uint32_t s = r.u8();
    reason = r.str();
    if (!r.ok || r.p != r.e || s > 1) return false;
    skipped = (s != 0);
    return true;
}

uint64_t manifest_total_bytes(const SessionManifest &m) {
    uint64_t sum = 0;
    for (const auto &it : m.items) sum += it.size;
    return sum;
}

std::vector<LibraryModEntry> list_library_mods(const fs::path &mods_root) {
    std::vector<LibraryModEntry> out;
    struct DirSpec { const char *sub; maps::TransferKind kind; };
    static constexpr DirSpec kSpecs[] = {
        {"maps", maps::TransferKind::Map},
        {"cars", maps::TransferKind::Car},
        {"gametypes", maps::TransferKind::Gametype},
        {"packages", maps::TransferKind::ModPackage},
    };
    std::error_code ec;
    for (const auto &sp : kSpecs) {
        const fs::path dir = mods_root / sp.sub;
        if (!fs::is_directory(dir, ec)) continue;
        for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
            if (!fs::is_regular_file(it->symlink_status(ec))) continue;
            const fs::path p = it->path();
            const std::string fname = host_path_utf8(p.filename());
            if (fname.empty() || fname[0] == '.') continue;
            LibraryModEntry entry;
            entry.kind = sp.kind;
            entry.filename = fname;
            entry.path = p;
            entry.size_bytes = fs::file_size(p, ec);
            if (ec) entry.size_bytes = 0;
            // Clash-safe streamed mods carry "__v<ver>_<source>_<hash8>" tag.
            const size_t tag_pos = fname.find("__v");
            if (tag_pos != std::string::npos) {
                entry.is_streamed = true;
                entry.display_name = fname.substr(0, tag_pos);
                const size_t u1 = fname.find('_', tag_pos + 3);
                const size_t u2 = (u1 != std::string::npos) ? fname.find('_', u1 + 1) : std::string::npos;
                if (u1 != std::string::npos && u2 != std::string::npos && u2 > u1 + 1) {
                    entry.source_tag = "From " + fname.substr(u1 + 1, u2 - (u1 + 1));
                } else {
                    entry.source_tag = "From Host";
                }
            } else {
                entry.is_streamed = false;
                entry.display_name = host_path_utf8(p.stem());
                entry.source_tag = "Local";
            }
            out.push_back(std::move(entry));
        }
    }
    std::sort(out.begin(), out.end(), [](const LibraryModEntry &a, const LibraryModEntry &b) {
        if (a.is_streamed != b.is_streamed) return !a.is_streamed;
        return a.display_name < b.display_name;
    });
    return out;
}

bool delete_library_mod(const fs::path &mods_root, const fs::path &mod_path, std::string &error) {
    error.clear();
    std::error_code ec;
    const fs::path canon_root = fs::weakly_canonical(mods_root, ec);
    if (ec) { error = "Invalid mods directory."; return false; }
    const fs::path canon_target = fs::weakly_canonical(mod_path, ec);
    if (ec) { error = "Mod file not found."; return false; }
    // Ensure target is strictly inside mods_root.
    auto r_it = canon_root.begin();
    auto t_it = canon_target.begin();
    for (; r_it != canon_root.end(); ++r_it, ++t_it) {
        if (t_it == canon_target.end() || *r_it != *t_it) {
            error = "Refused to delete file outside mods directory.";
            return false;
        }
    }
    if (!fs::remove(canon_target, ec) || ec) {
        error = "Could not delete mod file.";
        return false;
    }
    return true;
}

size_t clear_streamed_mods(const fs::path &mods_root, std::string &error) {
    error.clear();
    size_t removed = 0;
    for (const auto &entry : list_library_mods(mods_root)) {
        if (!entry.is_streamed) continue;
        std::string err;
        if (delete_library_mod(mods_root, entry.path, err)) ++removed;
        else if (error.empty()) error = err;
    }
    return removed;
}

} // namespace netplay::mod_stream
