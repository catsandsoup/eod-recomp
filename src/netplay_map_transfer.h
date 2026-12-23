#pragma once

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>

namespace netplay::maps {
namespace fs = std::filesystem;
constexpr uint32_t chunk_bytes = 1024;
constexpr uint32_t relay_transfer_limit = 16u << 20;   // 16 MB cap over Sydney Oracle UDP relay (INV-STREAM-SCOPE-CAP)
constexpr uint32_t direct_transfer_limit = 64u << 20;  // 64 MB cap over direct P2P / LAN
constexpr uint32_t archive_limit = direct_transfer_limit;
constexpr uint32_t window_chunks = 32;
constexpr uint32_t window_blocks = 4;  // windows a mod download keeps in flight
constexpr uint64_t default_stall_timeout_us = 15000000ull;

inline bool exceeds_transport_cap(uint64_t total_bytes, bool via_relay) {
    return total_bytes > (via_relay ? static_cast<uint64_t>(relay_transfer_limit)
                                    : static_cast<uint64_t>(direct_transfer_limit));
}

enum class TransferKind : uint8_t {
    Map = 1,
    Car = 2,
    Gametype = 3,
    Preset = 4,
    ModPackage = 5,
};

inline const char *transfer_kind_label(TransferKind kind) {
    switch (kind) {
    case TransferKind::Map: return "Custom Map";
    case TransferKind::Car: return "Custom Car";
    case TransferKind::Gametype: return "Gametype";
    case TransferKind::Preset: return "Custom Game Preset";
    case TransferKind::ModPackage: return "Mod Package";
    default: return "Mod";
    }
}

inline bool valid_sha256_hex(const std::string &hash) {
    return hash.size() == 64 && hash.find_first_not_of("0123456789abcdef") == hash.npos;
}

inline bool safe_offer_id(const std::string &id) {
    if (id.empty() || id.size() > 96 || id == "." || id == ".." || id.find("..") != id.npos) return false;
    for (unsigned char c : id) {
        if (c < 0x20 || c == 0x7F || c == '/' || c == '\\' || c == ':' ||
            c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') {
            return false;
        }
    }
    return true;
}

struct Offer {
    std::string hash, title;
    uint32_t size = 0;

    bool valid() const {
        if (hash.empty()) return title.empty() && size == 0;
        return valid_sha256_hex(hash) &&
               !title.empty() && title.size() <= 160 && size > 0 && size <= archive_limit;
    }
    uint32_t chunks() const { return (size + chunk_bytes - 1) / chunk_bytes; }
    uint32_t length(uint32_t index) const {
        return index < chunks() ? std::min(chunk_bytes, size - index * chunk_bytes) : 0;
    }
};

// Generalized multi-kind asset offer for FR-LOB-2 (maps, cars, gametypes, presets).
struct ContentOffer {
    TransferKind kind = TransferKind::Map;
    std::string id;
    std::string title;
    std::string version;
    std::string source;
    std::string hash;
    uint32_t size = 0;

    bool empty() const {
        return hash.empty() && id.empty() && title.empty() && size == 0;
    }

    bool valid() const {
        if (empty()) return true;
        const uint8_t k = static_cast<uint8_t>(kind);
        if (k < static_cast<uint8_t>(TransferKind::Map) || k > static_cast<uint8_t>(TransferKind::ModPackage))
            return false;
        if (!valid_sha256_hex(hash) || !safe_offer_id(id)) return false;
        if (title.empty() || title.size() > 160) return false;
        if (version.size() > 32 || source.size() > 32) return false;
        return size > 0 && size <= archive_limit;
    }

    uint32_t chunks() const { return (size + chunk_bytes - 1) / chunk_bytes; }
    uint32_t length(uint32_t index) const {
        return index < chunks() ? std::min(chunk_bytes, size - index * chunk_bytes) : 0;
    }

    Offer to_map_offer() const {
        return {hash, title, size};
    }

    static ContentOffer from_map_offer(const Offer &o, const std::string &filename = {},
                                       const std::string &ver = {}, const std::string &src = {}) {
        ContentOffer out;
        if (o.hash.empty()) return out;
        out.kind = TransferKind::Map;
        out.id = filename.empty() ? (o.hash + ".eodmap") : filename;
        out.title = o.title;
        out.version = ver.substr(0, 32);
        out.source = src.substr(0, 32);
        out.hash = o.hash;
        out.size = o.size;
        return out;
    }
};

struct TransferProgress {
    TransferKind kind = TransferKind::Map;
    std::string id;
    std::string title;
    uint32_t item_index = 0;
    uint32_t item_count = 0;
    uint64_t bytes_received = 0;
    uint64_t bytes_total = 0;
    uint32_t rate_bps = 0;
    uint64_t started_us = 0;
    uint64_t last_progress_us = 0;
    bool active = false;
    bool complete = false;
    bool stalled = false;
    bool failed = false;
    std::string error;

    int percent() const {
        if (complete) return 100;
        if (!bytes_total) return 0;
        return static_cast<int>(std::min<uint64_t>(100, (100ULL * bytes_received) / bytes_total));
    }

    std::string status_text() const {
        if (failed) return error.empty() ? "Mod download failed." : error;
        if (complete) return "All session mods ready";
        if (!active) return "Idle";
        std::string text = std::string("Downloading ") + transfer_kind_label(kind) + ": " +
                           (title.empty() ? id : title) + " (" + std::to_string(percent()) + "%";
        if (item_count > 1) {
            text += ", " + std::to_string(item_index + 1) + "/" + std::to_string(item_count);
        }
        text += ")";
        if (stalled) text += " - Stalled";
        return text;
    }
};

struct Window { uint32_t first = 0, missing = 0; };

// Each request identifies holes in the current window. Duplicate/reordered UDP
// replies are harmless; a lost request or reply is retried by the next poll.
class Download {
public:
    Download() = default;
    Download(const Download &) = delete;
    Download &operator=(const Download &) = delete;
    ~Download() { clear(); }

    bool open(const fs::path &cache, const Offer &offer, std::string &error) {
        clear();
        if (!offer.valid() || !offer.size) { error = "Invalid map offer"; return false; }
        std::error_code ec;
        fs::create_directories(cache, ec);
        if (ec) { error = ec.message(); return false; }
        fs::path dir = cache / (".incoming-" + std::to_string(std::random_device{}()) +
                                "-" + std::to_string(std::random_device{}()));
        if (!fs::create_directory(dir, ec)) { error = "Cannot create map download folder"; return false; }
        stage_ = dir;
        file_.open(path(), std::ios::binary | std::ios::out | std::ios::trunc);
        if (!file_) { error = "Cannot stage map download"; clear(); return false; }
        offer_ = offer;
        received_.assign(offer.chunks(), false);
        return true;
    }
    fs::path path() const { return stage_ / "download.eodmap"; }
    bool complete() const { return offer_.size && first_ == offer_.chunks(); }
    uint32_t received_bytes() const { return bytes_; }
    uint32_t total_bytes() const { return offer_.size; }
    uint32_t received_chunks() const { return chunks_done_; }
    uint32_t total_chunks() const { return offer_.chunks(); }
    const Offer &offer() const { return offer_; }
    int percent() const {
        if (!offer_.size) return 0;
        return static_cast<int>(std::min<uint64_t>(100, (100ULL * bytes_) / offer_.size));
    }
    Window window() const {
        Window result{first_, 0};
        for (uint32_t i = 0; i < window_chunks && first_ + i < received_.size(); ++i)
            if (!received_[first_ + i]) result.missing |= uint32_t(1) << i;
        return result;
    }
    bool accept(uint32_t index, const uint8_t *data, size_t length, std::string &error) {
        if (!data && length) { error = "Corrupt chunk payload"; return false; }
        if (index < first_ || index - first_ >= window_chunks || !length ||
            length != offer_.length(index) || received_[index]) return false;
        file_.seekp(std::streamoff(index) * chunk_bytes);
        file_.write(reinterpret_cast<const char *>(data), length);
        if (!file_) { error = "Failed writing map download"; return false; }
        received_[index] = true;
        bytes_ += static_cast<uint32_t>(length);
        ++chunks_done_;
        while (first_ < received_.size() && received_[first_]) ++first_;
        if (complete()) {
            file_.close();
            if (!file_) { error = "Failed closing map download"; return false; }
        }
        return true;
    }
    void clear() {
        if (file_.is_open()) file_.close();
        file_.clear();
        if (!stage_.empty()) {
            std::error_code ec;
            fs::remove(path(), ec);
            fs::remove(stage_, ec);
            stage_.clear();
        }
        offer_ = {};
        first_ = bytes_ = chunks_done_ = 0;
        received_.clear();
    }
private:
    fs::path stage_;
    Offer offer_;
    std::ofstream file_;
    std::vector<bool> received_;
    uint32_t first_ = 0, bytes_ = 0, chunks_done_ = 0;
};

// Staged multi-kind content download supporting maps, cars, gametypes, presets,
// and mod bundles with rate/stall telemetry and crash-proof cleanup.
class ContentDownload {
public:
    ContentDownload() = default;
    ContentDownload(const ContentDownload &) = delete;
    ContentDownload &operator=(const ContentDownload &) = delete;
    ~ContentDownload() { clear(); }

    bool open(const fs::path &cache_dir, const ContentOffer &offer, uint64_t now_us, std::string &error) {
        clear();
        if (!offer.valid() || !offer.size) {
            error = "Invalid or empty host mod offer.";
            return false;
        }
        std::error_code ec;
        fs::create_directories(cache_dir, ec);
        if (ec) {
            error = "Cannot access mod cache directory: " + ec.message();
            return false;
        }
        const fs::path dir = cache_dir / (".incoming-mod-" + std::to_string(std::random_device{}()) +
                                          "-" + std::to_string(std::random_device{}()));
        if (!fs::create_directory(dir, ec)) {
            error = "Cannot create mod staging folder: " + ec.message();
            return false;
        }
        stage_ = dir;
        file_.open(path(), std::ios::binary | std::ios::out | std::ios::trunc);
        if (!file_) {
            error = "Cannot stage mod download.";
            clear();
            return false;
        }
        offer_ = offer;
        received_.assign(offer.chunks(), false);
        started_us_ = last_progress_us_ = now_us;
        return true;
    }

    fs::path path() const { return stage_.empty() ? fs::path{} : (stage_ / "payload.part"); }
    const ContentOffer &offer() const { return offer_; }
    bool active() const { return offer_.size > 0 && !stage_.empty(); }
    bool complete() const { return offer_.size > 0 && first_ == offer_.chunks(); }
    uint32_t received_bytes() const { return bytes_; }
    uint32_t total_bytes() const { return offer_.size; }
    uint64_t started_us() const { return started_us_; }
    uint64_t last_progress_us() const { return last_progress_us_; }

    int percent() const {
        if (!offer_.size) return 0;
        return static_cast<int>(std::min<uint64_t>(100, (100ULL * bytes_) / offer_.size));
    }

    uint32_t rate_bps(uint64_t now_us) const {
        if (now_us <= started_us_ || !bytes_) return 0;
        const uint64_t elapsed_us = now_us - started_us_;
        if (elapsed_us < 10000) return 0;
        return static_cast<uint32_t>((uint64_t(bytes_) * 1000000ull) / elapsed_us);
    }

    bool is_stalled(uint64_t now_us, uint64_t timeout_us = default_stall_timeout_us) const {
        return active() && !complete() && now_us > last_progress_us_ && (now_us - last_progress_us_ >= timeout_us);
    }

    // The missing chunks of the window_chunks starting at `from` (default: the first missing one).
    Window window(uint32_t from = UINT32_MAX) const {
        Window result{from == UINT32_MAX ? first_ : from, 0};
        for (uint32_t i = 0; i < window_chunks && result.first + i < received_.size(); ++i)
            if (!received_[result.first + i]) result.missing |= uint32_t(1) << i;
        return result;
    }

    bool accept(uint32_t index, const uint8_t *data, size_t length, uint64_t now_us, std::string &error) {
        if (!active()) { error = "No active mod download."; return false; }
        if (!data && length) { error = "Corrupt mod chunk data."; return false; }
        if (index >= received_.size() || index < first_ || index - first_ >= window_chunks * window_blocks ||
            !length || length != offer_.length(index) || received_[index]) {
            return false;
        }
        file_.seekp(std::streamoff(index) * chunk_bytes);
        file_.write(reinterpret_cast<const char *>(data), static_cast<std::streamsize>(length));
        if (!file_) {
            error = "Failed writing staged mod file.";
            return false;
        }
        received_[index] = true;
        bytes_ += static_cast<uint32_t>(length);
        last_progress_us_ = now_us;
        while (first_ < received_.size() && received_[first_]) ++first_;
        if (complete()) {
            file_.close();
            if (!file_) {
                error = "Failed closing staged mod file.";
                return false;
            }
        }
        return true;
    }

    bool read_staged(std::vector<uint8_t> &out, std::string &error) const {
        if (!complete()) { error = "Mod download is incomplete."; return false; }
        std::ifstream in(path(), std::ios::binary | std::ios::ate);
        if (!in) { error = "Cannot open staged mod file."; return false; }
        const auto sz = in.tellg();
        if (sz < 0 || static_cast<uint64_t>(sz) != offer_.size) {
            error = "Staged mod file size does not match host manifest.";
            return false;
        }
        out.resize(static_cast<size_t>(sz));
        if (sz > 0 && !in.seekg(0).read(reinterpret_cast<char *>(out.data()), sz)) {
            out.clear();
            error = "Cannot read staged mod file.";
            return false;
        }
        return true;
    }

    void clear() {
        if (file_.is_open()) file_.close();
        file_.clear();
        if (!stage_.empty()) {
            std::error_code ec;
            fs::remove(path(), ec);
            fs::remove(stage_, ec);
            stage_.clear();
        }
        offer_ = {};
        first_ = bytes_ = 0;
        started_us_ = last_progress_us_ = 0;
        received_.clear();
    }

private:
    fs::path stage_;
    ContentOffer offer_;
    std::ofstream file_;
    std::vector<bool> received_;
    uint32_t first_ = 0, bytes_ = 0;
    uint64_t started_us_ = 0, last_progress_us_ = 0;
};
}

