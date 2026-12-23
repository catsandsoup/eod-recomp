// mod_package.cpp - mod.json schema 2, SHA-256, and the .eodmod USTAR reader/writer (see mod_package.h).
#include "mod_package.h"

#include "../../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <random>
#include <set>
#include <system_error>
#include <unordered_map>
#ifdef _WIN32
#include <io.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace eod::mods {
namespace {

using Json = nlohmann::json;
using OrderedJson = nlohmann::ordered_json;
constexpr size_t kBuf = 64 * 1024;
constexpr size_t kMaxManifestBytes = 4u << 20;
constexpr uint64_t kMaxPreviewBytes = 32u << 20;
constexpr uint64_t kMaxSingleFile = (1ull << 33) - 1;  // 11 octal digits in the USTAR size field

thread_local Failure t_failure = Failure::None;

constexpr std::array<const char *, 9> kKindNames{"track", "car",   "skin",  "mode",     "gameplay",
                                                 "texture", "music", "audio", "interface"};

bool fail(std::string &err, Failure f, std::string msg) {
    note_failure(f);
    err = std::move(msg);
    return false;
}

// I/O errors are retried unless the disk is full or the thing is simply not there.
Failure classify(std::error_code ec) {
    if (ec == std::errc::no_space_on_device) return Failure::NoSpace;
    if (ec == std::errc::no_such_file_or_directory || ec == std::errc::not_a_directory) return Failure::Permanent;
    return Failure::Transient;
}

bool fail_io(std::string &err, const std::string &what, std::error_code ec) {
    const Failure f = classify(ec);
    if (f == Failure::NoSpace) return fail(err, f, "Not enough disk space: " + what);
    return fail(err, f, what + ": " + ec.message());
}

bool fail_errno(std::string &err, const std::string &what) {
    const int e = errno ? errno : EIO;
    return fail_io(err, what, std::error_code(e, std::generic_category()));
}

std::string u8(const fs::path &p) {
    const auto s = p.generic_u8string();
    return std::string(s.begin(), s.end());
}
fs::path from_u8(std::string_view s) { return fs::path(std::u8string(s.begin(), s.end())); }

bool is_hex(std::string_view s, size_t n) {
    return s.size() == n && std::all_of(s.begin(), s.end(), [](char c) {
               return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
           });
}

std::string lower(std::string s) {
    for (char &c : s) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
    return s;
}

// ---------------------------------------------------------------- SHA-256 (FIPS 180-4)
class Sha256 {
  public:
    void update(const void *data, size_t n) {
        const auto *p = static_cast<const uint8_t *>(data);
        total_ += n;
        while (n) {
            const size_t take = std::min(n, size_t(64) - used_);
            std::memcpy(block_ + used_, p, take);
            used_ += take, p += take, n -= take;
            if (used_ == 64) block(block_), used_ = 0;
        }
    }
    std::string hex() {
        const uint64_t bits = total_ * 8;
        const uint8_t pad = 0x80;
        update(&pad, 1);
        const uint8_t zero = 0;
        while (used_ != 56) update(&zero, 1);
        uint8_t len[8];
        for (int i = 0; i < 8; ++i) len[i] = uint8_t(bits >> (56 - 8 * i));
        update(len, 8);
        static const char *digits = "0123456789abcdef";
        std::string out;
        for (uint32_t v : h_)
            for (int s = 28; s >= 0; s -= 4) out.push_back(digits[(v >> s) & 15]);
        return out;
    }

  private:
    static uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
    void block(const uint8_t *b) {
        static constexpr uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; ++i)
            w[i] = uint32_t(b[4 * i]) << 24 | uint32_t(b[4 * i + 1]) << 16 | uint32_t(b[4 * i + 2]) << 8 | b[4 * i + 3];
        for (int i = 16; i < 64; ++i) {
            const uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = h_[0], bb = h_[1], c = h_[2], d = h_[3], e = h_[4], f = h_[5], g = h_[6], h = h_[7];
        for (int i = 0; i < 64; ++i) {
            const uint32_t t1 = h + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
            const uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & bb) ^ (a & c) ^ (bb & c));
            h = g, g = f, f = e, e = d + t1, d = c, c = bb, bb = a, a = t1 + t2;
        }
        h_[0] += a, h_[1] += bb, h_[2] += c, h_[3] += d, h_[4] += e, h_[5] += f, h_[6] += g, h_[7] += h;
    }
    uint32_t h_[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint8_t block_[64]{};
    size_t used_ = 0;
    uint64_t total_ = 0;
};

// ---------------------------------------------------------------- USTAR
void put_octal(char *field, size_t width, uint64_t v) {  // width-1 digits + NUL
    std::memset(field, '0', width - 1);
    field[width - 1] = '\0';
    for (size_t i = width - 1; i-- > 0 && v; v >>= 3) field[i] = char('0' + (v & 7));
}

bool make_header(const std::string &name, uint64_t size, char (&h)[512], std::string &err) {
    std::memset(h, 0, sizeof h);
    std::string_view base = name, prefix;
    if (name.size() > 100) {
        size_t cut = name.rfind('/', 155);
        while (cut != std::string::npos && name.size() - cut - 1 > 100) cut = std::string::npos;
        if (cut == std::string::npos || cut == 0) return fail(err, Failure::Permanent, "File path too long for a mod package: " + name);
        prefix = std::string_view(name).substr(0, cut);
        base = std::string_view(name).substr(cut + 1);
    }
    std::memcpy(h, base.data(), base.size());
    std::memcpy(h + 345, prefix.data(), prefix.size());
    put_octal(h + 100, 8, 0644);
    put_octal(h + 108, 8, 0);
    put_octal(h + 116, 8, 0);
    put_octal(h + 124, 12, size);
    put_octal(h + 136, 12, 0);  // mtime 0: deterministic packages
    h[156] = '0';
    std::memcpy(h + 257, "ustar", 6);
    h[263] = '0', h[264] = '0';
    std::memset(h + 148, ' ', 8);
    unsigned sum = 0;
    for (unsigned char c : h) sum += c;
    put_octal(h + 148, 7, sum);
    h[155] = ' ';
    return true;
}

bool parse_octal(std::string_view f, uint64_t &out) {
    out = 0;
    while (!f.empty() && (f.front() == ' ')) f.remove_prefix(1);
    while (!f.empty() && (f.back() == '\0' || f.back() == ' ')) f.remove_suffix(1);
    if (f.empty() || f.size() > 11) return false;
    for (char c : f) {
        if (c < '0' || c > '7') return false;
        out = out * 8 + uint64_t(c - '0');
    }
    return true;
}

struct Member {
    bool end = false;
    std::string name;
    uint64_t size = 0;
};

class TarIn {
  public:
    explicit TarIn(const fs::path &p) : in_(p, std::ios::binary) {}
    bool ok() const { return bool(in_); }

    bool next(Member &m, std::string &err) {
        char h[512];
        if (!in_.read(h, 512)) return fail(err, Failure::Permanent, "Mod package is truncated");
        if (std::all_of(h, h + 512, [](char c) { return c == 0; })) { m = Member{true}; return true; }
        unsigned sum = 0;
        for (int i = 0; i < 512; ++i) sum += (i >= 148 && i < 156) ? ' ' : static_cast<unsigned char>(h[i]);
        uint64_t stored = 0;
        if (std::memcmp(h + 257, "ustar", 5) != 0 || !parse_octal(std::string_view(h + 148, 8), stored) || stored != sum)
            return fail(err, Failure::Permanent, "Mod package is damaged (bad archive header)");
        if (h[156] != '0' && h[156] != '\0')
            return fail(err, Failure::Permanent, "Mod package contains a link or folder entry, which is not allowed");
        std::string name(h, strnlen(h, 100));
        const std::string prefix(h + 345, strnlen(h + 345, 155));
        if (!prefix.empty()) name = prefix + "/" + name;
        if (!parse_octal(std::string_view(h + 124, 12), m.size))
            return fail(err, Failure::Permanent, "Mod package is damaged (bad size)");
        m.end = false;
        m.name = std::move(name);
        return true;
    }
    // Streams the member body to sink(data, n) and hashes it; consumes the padding.
    template <class Sink> bool body(uint64_t size, Sha256 *sha, Sink &&sink, std::string &err) {
        std::vector<char> buf(kBuf);
        uint64_t left = size;
        while (left) {
            const size_t take = size_t(std::min<uint64_t>(left, kBuf));
            if (!in_.read(buf.data(), std::streamsize(take))) return fail(err, Failure::Permanent, "Mod package is truncated");
            if (sha) sha->update(buf.data(), take);
            if (!sink(buf.data(), take)) return false;
            left -= take;
        }
        const uint64_t pad = (512 - size % 512) % 512;
        if (pad && !in_.ignore(std::streamsize(pad))) return fail(err, Failure::Permanent, "Mod package is truncated");
        return true;
    }

  private:
    std::ifstream in_;
};

bool read_member0(TarIn &tar, Manifest &m, std::string &err) {
    if (!tar.ok()) return fail_errno(err, "Cannot open mod package");
    Member mem;
    if (!tar.next(mem, err)) return false;
    if (mem.end || mem.name != "mod.json" || mem.size > kMaxManifestBytes)
        return fail(err, Failure::Permanent, "Not a mod package: mod.json must come first");
    std::string json;
    json.reserve(size_t(mem.size));
    if (!tar.body(mem.size, nullptr, [&](const char *d, size_t n) { json.append(d, n); return true; }, err)) return false;
    if (!parse_manifest(json, m, err)) {
        note_failure(Failure::Permanent);
        return false;
    }
    return true;
}

}  // namespace

// ---------------------------------------------------------------- failure tracking
Failure last_failure() { return t_failure; }
void note_failure(Failure f) {
    if (f == Failure::None) { t_failure = Failure::None; return; }
    if (static_cast<int>(f) > static_cast<int>(t_failure)) t_failure = f;
}

// ---------------------------------------------------------------- manifest
const char *kind_name(Kind k) { return kKindNames[static_cast<size_t>(k)]; }

std::optional<Kind> parse_kind(std::string_view s) {
    for (size_t i = 0; i < kKindNames.size(); ++i)
        if (s == kKindNames[i]) return static_cast<Kind>(i);
    return std::nullopt;
}

bool is_mod_id(std::string_view s) { return is_hex(s, 32); }

bool is_safe_content_path(std::string_view p) {
    if (p.empty() || p.size() > 400 || p.front() == '/' || p.back() == '/') return false;
    for (unsigned char c : p)
        if (c < 0x20 || c == 0x7f || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' ||
            c == '>' || c == '|')
            return false;
    size_t pos = 0;
    while (pos <= p.size()) {
        const size_t end = std::min(p.find('/', pos), p.size());
        const std::string_view part = p.substr(pos, end - pos);
        if (part.empty() || part == "." || part == ".." || part.back() == ' ' || part.back() == '.') return false;
        pos = end + 1;
    }
    return true;
}

bool validate_manifest(const Manifest &m, std::string &err) {
    auto bad = [&](std::string msg) { err = "mod.json: " + std::move(msg); return false; };
    if (m.schema != kManifestSchema) return bad("unsupported schema");
    if (!is_mod_id(m.id)) return bad("id must be 32 lowercase hex characters");
    if (m.version < 1) return bad("version must be 1 or higher");
    if (static_cast<size_t>(m.kind) >= kKindNames.size()) return bad("unknown kind");
    if (m.title.empty() || m.title.size() > 128) return bad("title must be 1-128 characters");
    if (m.author.size() > 128 || m.description.size() > 8192) return bad("author or description too long");
    if (m.tags.size() > 32) return bad("too many tags");
    for (const auto &t : m.tags) if (t.empty() || t.size() > 32) return bad("tags must be 1-32 characters");
    if (m.game_min.size() > 32 || !std::all_of(m.game_min.begin(), m.game_min.end(),
                                               [](char c) { return (c >= '0' && c <= '9') || c == '.'; }))
        return bad("game_min must look like 1.1.0");
    if (m.depends.size() > 256 || m.retail_refs.size() > 4096) return bad("too many dependencies");
    for (const auto &d : m.depends) if (!is_mod_id(d) || d == m.id) return bad("bad dependency id");
    for (const auto &r : m.retail_refs) if (!is_hex(r, 64)) return bad("retail_refs must be sha256 hex");
    if (m.files.size() > kMaxFiles) return bad("too many files");
    uint64_t total = 0;
    std::set<std::string> seen;
    for (const auto &f : m.files) {
        if (!is_safe_content_path(f.path)) return bad("unsafe file path: " + f.path);
        if (!is_hex(f.sha256, 64)) return bad("bad sha256 for " + f.path);
        if (f.size > kMaxSingleFile) return bad("file too large: " + f.path);
        total += f.size;
        if (total > kMaxTotalBytes) return bad("package larger than 8 GiB");
        if (!seen.insert(lower(f.path)).second) return bad("duplicate file path: " + f.path);
    }
    return true;
}

bool parse_manifest(std::string_view text, Manifest &out, std::string &err) {
    const Json j = Json::parse(text.begin(), text.end(), nullptr, false);
    if (j.is_discarded() || !j.is_object()) { err = "mod.json is not valid JSON"; return false; }
    Manifest m;
    auto str = [&](const char *key, std::string &dst, bool required) {
        auto it = j.find(key);
        if (it == j.end()) return !required;
        if (!it->is_string()) return false;
        dst = it->get<std::string>();
        return true;
    };
    auto strs = [&](const char *key, std::vector<std::string> &dst) {
        auto it = j.find(key);
        if (it == j.end()) return true;
        if (!it->is_array()) return false;
        for (const auto &v : *it) {
            if (!v.is_string()) return false;
            dst.push_back(v.get<std::string>());
        }
        return true;
    };
    auto schema = j.find("schema");
    if (schema == j.end() || !schema->is_number_integer()) { err = "mod.json: missing schema"; return false; }
    m.schema = schema->get<int>();
    auto ver = j.find("version");
    if (ver != j.end()) {
        if (!ver->is_number_unsigned() || ver->get<uint64_t>() > UINT32_MAX) { err = "mod.json: bad version"; return false; }
        m.version = ver->get<uint32_t>();
    }
    std::string kind;
    if (!str("id", m.id, true) || !str("kind", kind, true) || !str("title", m.title, true) ||
        !str("author", m.author, false) || !str("description", m.description, false) ||
        !str("game_min", m.game_min, false) || !strs("tags", m.tags) || !strs("depends", m.depends) ||
        !strs("retail_refs", m.retail_refs)) {
        err = "mod.json: missing or mistyped field";
        return false;
    }
    const auto k = parse_kind(kind);
    if (!k) { err = "mod.json: unknown kind \"" + kind + "\""; return false; }
    m.kind = *k;
    if (auto p = j.find("has_preview"); p != j.end()) {
        if (!p->is_boolean()) { err = "mod.json: bad has_preview"; return false; }
        m.has_preview = p->get<bool>();
    }
    if (auto files = j.find("files"); files != j.end()) {
        if (!files->is_array()) { err = "mod.json: files must be a list"; return false; }
        if (files->size() > kMaxFiles) { err = "mod.json: too many files"; return false; }
        for (const auto &f : *files) {
            FileEntry e;
            if (!f.is_object() || !f.contains("path") || !f["path"].is_string() || !f.contains("sha256") ||
                !f["sha256"].is_string() || !f.contains("size") || !f["size"].is_number_unsigned()) {
                err = "mod.json: bad file entry";
                return false;
            }
            e.path = f["path"].get<std::string>();
            e.sha256 = f["sha256"].get<std::string>();
            e.size = f["size"].get<uint64_t>();
            m.files.push_back(std::move(e));
        }
    }
    if (!validate_manifest(m, err)) return false;
    out = std::move(m);
    return true;
}

std::string serialize_manifest(const Manifest &m) {
    OrderedJson j;
    j["schema"] = m.schema;
    j["id"] = m.id;
    j["version"] = m.version;
    j["kind"] = kind_name(m.kind);
    j["title"] = m.title;
    j["author"] = m.author;
    j["description"] = m.description;
    j["tags"] = m.tags;
    j["game_min"] = m.game_min;
    j["depends"] = m.depends;
    j["retail_refs"] = m.retail_refs;
    j["has_preview"] = m.has_preview;
    OrderedJson files = OrderedJson::array();
    for (const auto &f : m.files) files.push_back({{"path", f.path}, {"sha256", f.sha256}, {"size", f.size}});
    j["files"] = std::move(files);
    return j.dump(2) + "\n";
}

// ---------------------------------------------------------------- files
std::string sha256_hex(std::string_view bytes) {
    Sha256 s;
    s.update(bytes.data(), bytes.size());
    return s.hex();
}

std::string sha256_file(const fs::path &file, std::string &err) {
    std::ifstream in(file, std::ios::binary);
    if (!in) { fail_errno(err, "Cannot open " + u8(file)); return {}; }
    Sha256 s;
    std::vector<char> buf(kBuf);
    while (in) {
        in.read(buf.data(), std::streamsize(buf.size()));
        if (in.gcount() > 0) s.update(buf.data(), size_t(in.gcount()));
    }
    if (!in.eof()) { fail_errno(err, "Cannot read " + u8(file)); return {}; }
    return s.hex();
}

std::string random_hex(size_t bytes) {
    static thread_local std::mt19937_64 rng{[] {
        std::random_device rd;
        return (uint64_t(rd()) << 32) ^ rd();
    }()};
    static const char *digits = "0123456789abcdef";
    std::string out;
    for (size_t i = 0; i < bytes; ++i) {
        const auto b = unsigned(rng() & 0xff);
        out.push_back(digits[b >> 4]);
        out.push_back(digits[b & 15]);
    }
    return out;
}

bool write_file_atomic(const fs::path &path, std::string_view bytes, std::string &err) {
    fs::path tmp = path;
    tmp += ".tmp";
    {
        std::FILE *f = nullptr;
#ifdef _WIN32
        f = _wfopen(tmp.c_str(), L"wb");
#else
        f = std::fopen(tmp.c_str(), "wb");
#endif
        if (!f) return fail_errno(err, "Cannot write " + u8(tmp));
        bool ok = std::fwrite(bytes.data(), 1, bytes.size(), f) == bytes.size() && std::fflush(f) == 0;
        if (ok) {
#ifdef _WIN32
            ok = _commit(_fileno(f)) == 0;
#else
            ok = ::fsync(fileno(f)) == 0;
#endif
        }
        const int saved = errno;
        if (std::fclose(f) != 0) ok = false;
        if (!ok) {
            errno = saved;
            fail_errno(err, "Cannot write " + u8(tmp));
            std::error_code ignore;
            fs::remove(tmp, ignore);
            return false;
        }
    }
    std::error_code ec;
    fs::rename(tmp, path, ec);
    if (ec) {
        std::error_code ignore;
        fs::remove(tmp, ignore);
        return fail_io(err, "Cannot replace " + u8(path), ec);
    }
    return true;
}

bool read_small_file(const fs::path &path, std::string &out, size_t limit, std::string &err) {
    std::error_code ec;
    const auto size = fs::file_size(path, ec);
    if (ec) return fail_io(err, "Cannot read " + u8(path), ec);
    if (size > limit) return fail(err, Failure::Permanent, u8(path) + " is too large");
    std::ifstream in(path, std::ios::binary);
    out.assign(size_t(size), '\0');
    if (!in || !in.read(out.data(), std::streamsize(size))) return fail_errno(err, "Cannot read " + u8(path));
    return true;
}

// ---------------------------------------------------------------- packages
bool write_package(const fs::path &src_dir, Manifest m, const fs::path &out, std::string &err, const fs::path &preview) {
    note_failure(Failure::None);
    std::error_code ec;
    if (!fs::is_directory(src_dir, ec)) return fail(err, Failure::Permanent, "Mod folder not found: " + u8(src_dir));
    m.files.clear();
    const fs::path picture = preview.empty() ? src_dir / "preview.png" : preview;
    m.has_preview = fs::is_regular_file(fs::symlink_status(picture, ec));
    std::vector<std::pair<std::string, fs::path>> sources;
    for (fs::recursive_directory_iterator it(src_dir, ec), end; it != end; it.increment(ec)) {
        if (ec) return fail_io(err, "Cannot list " + u8(src_dir), ec);
        const auto st = it->symlink_status(ec);
        if (fs::is_symlink(st)) return fail(err, Failure::Permanent, "Mod folder contains a link: " + u8(it->path()));
        if (fs::is_directory(st)) continue;
        if (!fs::is_regular_file(st)) return fail(err, Failure::Permanent, "Unsupported file: " + u8(it->path()));
        const std::string rel = u8(it->path().lexically_relative(src_dir));
        if (rel == "mod.json" || rel == "preview.png") continue;
        if (!is_safe_content_path(rel)) return fail(err, Failure::Permanent, "Unsupported file name: " + rel);
        sources.emplace_back(rel, it->path());
    }
    if (ec) return fail_io(err, "Cannot list " + u8(src_dir), ec);
    std::sort(sources.begin(), sources.end());
    for (const auto &[rel, path] : sources) {
        FileEntry e{rel, sha256_file(path, err), fs::file_size(path, ec)};
        if (e.sha256.empty()) return false;
        if (ec) return fail_io(err, "Cannot read " + u8(path), ec);
        m.files.push_back(std::move(e));
    }
    if (!validate_manifest(m, err)) return fail(err, Failure::Permanent, err);

    fs::path tmp = out;
    tmp += ".tmp";
    std::ofstream o(tmp, std::ios::binary | std::ios::trunc);
    if (!o) return fail_errno(err, "Cannot write " + u8(tmp));
    std::vector<char> buf(kBuf);
    auto put = [&](const std::string &name, uint64_t size, auto &&fill) {
        char h[512];
        if (!make_header(name, size, h, err)) return false;
        o.write(h, 512);
        if (!fill()) return false;
        static const char zeros[512] = {};
        o.write(zeros, std::streamsize((512 - size % 512) % 512));
        return bool(o) || fail_errno(err, "Cannot write " + u8(tmp));
    };
    auto copy = [&](const fs::path &src, uint64_t size) {
        std::ifstream in(src, std::ios::binary);
        if (!in) return fail_errno(err, "Cannot open " + u8(src));
        for (uint64_t left = size; left;) {
            const size_t take = size_t(std::min<uint64_t>(left, buf.size()));
            if (!in.read(buf.data(), std::streamsize(take)))
                return fail(err, Failure::Transient, u8(src) + " changed while packing");
            o.write(buf.data(), std::streamsize(take));
            left -= take;
        }
        return true;
    };
    const std::string json = serialize_manifest(m);
    bool ok = put("mod.json", json.size(), [&] { o.write(json.data(), std::streamsize(json.size())); return true; });
    if (ok && m.has_preview) {
        const auto size = fs::file_size(picture, ec);
        ok = !ec && size <= kMaxPreviewBytes
                 ? put("preview.png", size, [&] { return copy(picture, size); })
                 : fail(err, Failure::Permanent, "preview.png is missing or larger than 32 MiB");
    }
    for (size_t i = 0; ok && i < sources.size(); ++i)
        ok = put("content/" + m.files[i].path, m.files[i].size, [&] { return copy(sources[i].second, m.files[i].size); });
    if (ok) {
        static const char zeros[1024] = {};
        o.write(zeros, sizeof zeros);
        o.flush();
        ok = bool(o) || fail_errno(err, "Cannot write " + u8(tmp));
    }
    o.close();
    if (ok) {
        fs::rename(tmp, out, ec);
        if (ec) ok = fail_io(err, "Cannot create " + u8(out), ec);
    }
    if (!ok) fs::remove(tmp, ec);
    return ok;
}

bool read_manifest(const fs::path &pkg, Manifest &out, std::string &err) {
    note_failure(Failure::None);
    TarIn tar(pkg);
    return read_member0(tar, out, err);
}

bool extract_package(const fs::path &pkg, const fs::path &dest_dir, std::string &err) {
    note_failure(Failure::None);
    std::error_code ec;
    auto abort = [&] {
        std::error_code ignore;
        fs::remove_all(dest_dir, ignore);
        return false;
    };
    TarIn tar(pkg);
    Manifest m;
    if (!read_member0(tar, m, err)) return false;
    fs::create_directories(dest_dir / "content", ec);
    if (ec) return fail_io(err, "Cannot create " + u8(dest_dir), ec), abort();

    std::unordered_map<std::string, size_t> index;
    for (size_t i = 0; i < m.files.size(); ++i) index.emplace(m.files[i].path, i);
    std::vector<bool> seen(m.files.size(), false);
    bool preview_seen = false;
    for (;;) {
        Member mem;
        if (!tar.next(mem, err)) return abort();
        if (mem.end) break;
        fs::path target;
        const FileEntry *entry = nullptr;
        if (mem.name == "preview.png") {
            if (!m.has_preview || preview_seen || mem.size > kMaxPreviewBytes)
                return fail(err, Failure::Permanent, "Mod package has an unexpected preview.png"), abort();
            preview_seen = true;
            target = dest_dir / "preview.png";
        } else {
            constexpr std::string_view kPrefix = "content/";
            const std::string_view rel = std::string_view(mem.name).substr(0, kPrefix.size()) == kPrefix
                                             ? std::string_view(mem.name).substr(kPrefix.size())
                                             : std::string_view{};
            if (!is_safe_content_path(rel))
                return fail(err, Failure::Permanent, "Mod package contains an unsafe path: " + mem.name), abort();
            auto it = index.find(std::string(rel));
            if (it == index.end() || seen[it->second])
                return fail(err, Failure::Permanent, "Mod package contains a file its mod.json does not list: " + mem.name), abort();
            seen[it->second] = true;
            entry = &m.files[it->second];
            if (entry->size != mem.size)
                return fail(err, Failure::Permanent, "Mod package file has the wrong size: " + mem.name), abort();
            target = dest_dir / "content" / from_u8(rel);
            fs::create_directories(target.parent_path(), ec);
            if (ec) return fail_io(err, "Cannot create " + u8(target.parent_path()), ec), abort();
        }
        std::ofstream o(target, std::ios::binary | std::ios::trunc);
        if (!o) return fail_errno(err, "Cannot write " + u8(target)), abort();
        Sha256 sha;
        const bool ok = tar.body(mem.size, &sha, [&](const char *d, size_t n) {
            if (o.write(d, std::streamsize(n))) return true;
            return fail_errno(err, "Cannot write " + u8(target));
        }, err);
        o.close();
        if (!ok) return abort();
        if (!o) return fail_errno(err, "Cannot write " + u8(target)), abort();
        if (entry && sha.hex() != entry->sha256)
            return fail(err, Failure::Permanent, "Mod package is damaged: " + entry->path + " does not match its checksum"), abort();
    }
    if (std::find(seen.begin(), seen.end(), false) != seen.end() || preview_seen != m.has_preview)
        return fail(err, Failure::Permanent, "Mod package is missing files its mod.json lists"), abort();
    const std::string json = serialize_manifest(m);
    std::ofstream mj(dest_dir / "mod.json", std::ios::binary | std::ios::trunc);
    mj.write(json.data(), std::streamsize(json.size()));
    mj.close();
    if (!mj) return fail_errno(err, "Cannot write " + u8(dest_dir / "mod.json")), abort();
    return true;
}

}  // namespace eod::mods
