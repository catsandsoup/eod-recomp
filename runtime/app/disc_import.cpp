// disc_import.cpp - see disc_import.h.
#include "../core/host_file.h"
#include "disc_import.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
#endif

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <array>
#include <cctype>
#include <chrono>
#include <fstream>
#include <vector>

#include "iso9660.h"

namespace fs = std::filesystem;

namespace {

constexpr size_t kChunk = 4 << 20;

std::string basename_of(const std::string &p) {
    std::string s = p;
    while (s.size() > 1 && s.back() == '/') s.pop_back();
    size_t k = s.find_last_of("/\\");
    return k == std::string::npos ? s : s.substr(k + 1);
}

std::string lower_ext(const std::string &p) {
    std::string b = basename_of(p);
    size_t dot = b.find_last_of('.');
    if (dot == std::string::npos) return "";
    std::string e = b.substr(dot + 1);
    for (char &c : e) c = (char)tolower((unsigned char)c);
    return e;
}

std::string curly(const std::string &p) { return "“" + basename_of(p) + "”"; }

DiscResult result(DiscStatus s, const std::string &msg) {
    DiscResult r;
    r.status = s;
    r.message = msg;
    return r;
}

std::string gb(uint64_t bytes) {
    char buf[32];
    snprintf(buf, sizeof buf, "%.1f GB", (double)bytes / 1e9);
    return buf;
}

struct SrcFile {
    std::string rel;  // path in the source, with the source's spelling
    uint64_t size;
};

// Files of the disc, from a folder or an image.
struct DepthGuard { int &depth; DepthGuard(int &d): depth(d) { ++depth; } ~DepthGuard(){ --depth; } };

class Source {
  public:
    virtual ~Source() = default;
    // Resolves a path case-insensitively. real gets the source's spelling.
    virtual bool find(const std::string &rel, bool &is_dir, uint64_t &size, std::string &real) = 0;
    virtual bool list_files(const std::string &dir, std::vector<SrcFile> &out) = 0;  // recursive
    // Streams a file to cb in chunks; false on a read error or when cb says stop.
    virtual bool read_file(const SrcFile &f, const std::function<bool(const uint8_t *, size_t)> &cb) = 0;
};

bool ci_equal(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i])) return false;
    return true;
}

FILE *open_read(const std::string &path) {
#ifdef _WIN32
    return _wfopen(host_path(path).c_str(), L"rb");
#else
    return fopen(path.c_str(), "rb");
#endif
}

// Lock the destination, rather than the UI: every importer entry point shares it.
// The lock file is deliberately retained; unlinking it would allow a second inode
// to be locked by another process while the first process still holds its lock.
class ImportLock {
#ifdef _WIN32
    HANDLE handle_ = INVALID_HANDLE_VALUE;
#else
    int handle_ = -1;
#endif
public:
    explicit ImportLock(const fs::path &path) {
#ifdef _WIN32
        handle_ = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
#else
        handle_ = ::open(path.c_str(), O_CREAT | O_RDWR, 0600);
        if (handle_ >= 0 && flock(handle_, LOCK_EX | LOCK_NB) != 0) { close(handle_); handle_ = -1; }
#endif
    }
    bool acquired() const {
#ifdef _WIN32
        return handle_ != INVALID_HANDLE_VALUE;
#else
        return handle_ >= 0;
#endif
    }
    ~ImportLock() {
#ifdef _WIN32
        if (acquired()) CloseHandle(handle_);
#else
        if (acquired()) close(handle_);
#endif
    }
};

std::string ci_child(const std::string &dir, const std::string &name) {
    std::error_code ec;
    std::string hit;
    for (fs::directory_iterator it(host_path(dir), ec), end; !ec && it != end; it.increment(ec)) {
        auto child = host_path_utf8(it->path().filename());
        if (ci_equal(child, name)) { hit = child; if (hit == name) break; }
    }
    return hit;
}

class FolderSource : public Source {
  public:
    explicit FolderSource(std::string root) : root_(std::move(root)) {}

    bool find(const std::string &rel, bool &is_dir, uint64_t &size, std::string &real) override {
        std::string cur = root_, out;
        size_t pos = 0;
        while (pos < rel.size()) {
            size_t slash = rel.find('/', pos);
            std::string part = rel.substr(pos, slash == std::string::npos ? std::string::npos : slash - pos);
            pos = slash == std::string::npos ? rel.size() : slash + 1;
            std::string r = ci_child(cur, part);
            if (r.empty()) return false;
            cur += "/" + r;
            out += (out.empty() ? "" : "/") + r;
        }
        std::error_code ec;
        auto path = host_path(cur);
        is_dir = fs::is_directory(path, ec);
        if (ec) return false;
        size = is_dir ? 0 : fs::file_size(path, ec);
        if (ec) return false;
        real = out;
        return true;
    }

    bool list_files(const std::string &dir, std::vector<SrcFile> &out) override {
        if (depth_ >= 64) return false;
        DepthGuard guard(depth_);
        std::error_code ec;
        auto path = host_path(root_) / host_path(dir);
        for (fs::directory_iterator it(path, ec), end; !ec && it != end; it.increment(ec)) {
            const auto &entry = *it;
            auto name = host_path_utf8(entry.path().filename());
            if (name == ".DS_Store") continue;
            if (entry.is_symlink(ec)) continue;
            if (ec) return false;
            std::string rel = dir + "/" + name;
            if (entry.is_directory(ec)) {
                if (!list_files(rel, out)) return false;
            } else if (entry.is_regular_file(ec)) {
                auto size = entry.file_size(ec);
                if (ec) return false;
                out.push_back({rel, size});
            }
            if (ec) return false;
        }
        if (ec) return false;
        return true;
    }

    bool read_file(const SrcFile &f, const std::function<bool(const uint8_t *, size_t)> &cb) override {
        FILE *in = open_read(root_ + "/" + f.rel);
        if (!in) return false;
        std::vector<uint8_t> buf(kChunk);
        uint64_t left = f.size;
        bool ok = true;
        while (left > 0) {
            size_t want = left < kChunk ? (size_t)left : kChunk;
            if (fread(buf.data(), 1, want, in) != want) {
                ok = false;
                break;
            }
            left -= want;
            if (!cb(buf.data(), want)) {
                ok = false;
                break;
            }
        }
        fclose(in);
        return ok;
    }

  private:
    int depth_ = 0;
    std::string root_;
};

class IsoSource : public Source {
  public:
    bool open(const std::string &path, std::string *err) { return iso_.open_file(path, err); }

    bool find(const std::string &rel, bool &is_dir, uint64_t &size, std::string &real) override {
        Iso9660::Entry e;
        if (!iso_.find(rel, e)) return false;
        is_dir = e.is_dir;
        size = e.size;
        // rebuild the disc's spelling component by component
        real.clear();
        Iso9660::Entry cur = iso_.root();
        size_t pos = 0;
        while (pos < rel.size()) {
            size_t slash = rel.find('/', pos);
            std::string part = rel.substr(pos, slash == std::string::npos ? std::string::npos : slash - pos);
            pos = slash == std::string::npos ? rel.size() : slash + 1;
            std::vector<Iso9660::Entry> kids;
            iso_.list(cur, kids);
            for (auto &k : kids)
                if (ci_equal(k.name, part)) {
                    cur = k;
                    real += (real.empty() ? "" : "/") + k.name;
                    break;
                }
        }
        return true;
    }

    bool list_files(const std::string &dir, std::vector<SrcFile> &out) override {
        if (depth_ >= 64) return false;
        DepthGuard guard(depth_);
        std::vector<Iso9660::Entry> kids;
        if (!iso_.list(dir, kids)) return false;
        for (auto &k : kids) {
            std::string rel = dir + "/" + k.name;
            if (k.is_dir) {
                if (!list_files(rel, out)) return false;
            } else {
                out.push_back({rel, k.size});
            }
        }
        return true;
    }

    bool read_file(const SrcFile &f, const std::function<bool(const uint8_t *, size_t)> &cb) override {
        Iso9660::Entry e;
        if (!iso_.find(f.rel, e)) return false;
        std::vector<uint8_t> buf(kChunk);
        uint64_t off = 0;
        while (off < e.size) {
            size_t want = e.size - off < kChunk ? (size_t)(e.size - off) : kChunk;
            if (!iso_.read(e, off, buf.data(), want)) return false;
            off += want;
            if (!cb(buf.data(), want)) return false;
        }
        return true;
    }

  private:
    int depth_ = 0;
    Iso9660 iso_;
};

// The .bin named by the first FILE line of a .cue sheet.
std::string bin_of_cue(const std::string &cue) {
    FILE *f = open_read(cue);
    if (!f) return "";
    char line[1024];
    std::string bin;
    while (fgets(line, sizeof line, f)) {
        const char *p = strstr(line, "FILE");
        if (!p) continue;
        const char *a = strchr(p, '"');
        const char *b = a ? strchr(a + 1, '"') : nullptr;
        if (a && b) bin = std::string(a + 1, b);
        break;
    }
    fclose(f);
    if (bin.empty()) return "";
    return host_path_utf8(host_path(cue).parent_path() / host_path(bin));
}

DiscResult check_elf(Source &src, const DiscId &id, const std::string &source_path, SrcFile &elf) {
    bool is_dir = false;
    uint64_t size = 0;
    std::string real;
    if (!src.find("SLUS_209.10", is_dir, size, real) || is_dir)
        return result(DiscStatus::NoElf,
                      curly(source_path) + " doesn't hold Eve of Destruction. Choose the game's disc image, or the top "
                          "folder of a copied disc: the one with SLUS_209.10 and DATA in it.");
    elf = {real, size};
    uint32_t crc = 0;
    if (!src.read_file(elf, [&](const uint8_t *p, size_t n) {
            crc = disc_crc32(p, n, crc);
            return true;
        }))
        return result(DiscStatus::IoError, "Could not read SLUS_209.10 from " + curly(source_path) + ".");
    if (size != id.elf_size || crc != id.elf_crc32) {
        fprintf(stderr, "SLUS_209.10: %llu bytes, checksum %08X; expected %u bytes, checksum %08X\n",
                (unsigned long long)size, crc, id.elf_size, id.elf_crc32);
        return result(DiscStatus::WrongVersion, "This is a different version of the game. Eve of Destruction needs the North American one, version 1.00.");
    }
    return DiscResult();
}

DiscResult no_data() {
    return result(DiscStatus::NoData,
                  "The DATA folder is missing: SLUS_209.10 was found, but not the DATA folder next to it. "
                  "Copy the whole disc, including the DATA folder, and try again.");
}

// Opens an image or a folder. source becomes the image inside when a folder holds just that.
DiscResult open_source(std::string &source, std::unique_ptr<Source> &src) {
    while (source.size() > 1 && source.back() == '/') source.pop_back();
    if (!fs::exists(host_path(source)))
        return result(DiscStatus::NotFound, curly(source) + " could not be found.");

    std::string ext = lower_ext(source);
    if (fs::is_directory(host_path(source))) {
        // A folder: the disc's files, or a folder holding a single disc image.
        std::string elf = ci_child(source, "SLUS_209.10");
        if (elf.empty()) {
            std::vector<std::string> images;
            for (const auto &entry : fs::directory_iterator(host_path(source))) {
                const auto name = host_path_utf8(entry.path().filename());
                if (!name.empty() && name[0] != '.' && lower_ext(name) == "iso" && entry.is_regular_file())
                    images.push_back(host_path_utf8(entry.path()));
            }
            if (images.size() == 1) { source = images[0]; return open_source(source, src); }
        }
        src.reset(new FolderSource(source));
    } else {
        if (ext == "zip" || ext == "7z" || ext == "rar" || ext == "gz")
            return result(DiscStatus::NotDisc, curly(source) +
                                                   " is a compressed archive. Unzip it first to extract the "
                                                   "disc image, then choose the .iso file inside.");
        std::string image = source;
        if (ext == "cue") {
            image = bin_of_cue(source);
            if (image.empty() || !fs::exists(host_path(image)))
                return result(DiscStatus::NotFound, "The .bin file named in " + curly(source) + " was not found.");
        }
        auto iso = std::make_unique<IsoSource>();
        std::string err;
        if (!iso->open(image, &err))
            return result(DiscStatus::NotDisc,
                          curly(image) + " isn't a disc image the game can use. Choose the game's .iso file, or the "
                                          "folder with SLUS_209.10 and DATA in it.");
        src = std::move(iso);
    }
    return DiscResult();
}

struct Finished { uint64_t size; uint32_t crc; };

}  // namespace

uint32_t disc_crc32(const uint8_t *p, size_t n, uint32_t crc) {
    // Eight bytes a step: both halves of an import run every byte of the game through this.
    static const auto t = [] {
        std::array<std::array<uint32_t, 256>, 8> t{};
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            t[0][i] = c;
        }
        for (uint32_t i = 0; i < 256; i++) for (size_t k = 1; k < 8; k++) t[k][i] = t[0][t[k - 1][i] & 0xFF] ^ (t[k - 1][i] >> 8);
        return t;
    }();
    uint32_t c = crc ^ 0xFFFFFFFFu;
    for (; n >= 8; p += 8, n -= 8) {
        c ^= uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
        c = t[7][c & 0xFF] ^ t[6][c >> 8 & 0xFF] ^ t[5][c >> 16 & 0xFF] ^ t[4][c >> 24] ^ t[3][p[4]] ^ t[2][p[5]] ^ t[1][p[6]] ^ t[0][p[7]];
    }
    for (; n; ++p, --n) c = t[0][(c ^ *p) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}

DiscResult disc_recover_install(const std::string &dest) try {
    const auto path = fs::absolute(host_path(dest));
    const auto old = host_path(host_path_utf8(path) + ".old");
    const auto work = host_path(host_path_utf8(path) + ".unfinished"), list = host_path(host_path_utf8(path) + ".unfinished.list");
    const bool leftover = fs::exists(path) && (fs::exists(work) || fs::exists(list));
    if (!leftover && (fs::exists(path) || !fs::exists(old))) return {};
    ImportLock lock(host_path(host_path_utf8(path) + ".import-lock"));
    if (!lock.acquired()) return result(DiscStatus::IoError, "Another copy may be installing the game disc. Try again when it finishes.");
    if (!fs::exists(path) && fs::exists(old)) fs::rename(old, path);
    if (leftover) { fs::remove_all(work); fs::remove(list); }
    return {};
} catch (const fs::filesystem_error &e) {
    return result(DiscStatus::IoError, "Could not restore the previous game installation: " + e.code().message());
}

DiscResult disc_check_folder(const std::string &dir, const DiscId &id) {
    std::error_code ec;
    if (dir.empty() || !fs::is_directory(host_path(dir), ec))
        return result(DiscStatus::NotFound, "No game disc has been set up yet.");
    FolderSource src(dir);
    SrcFile elf;
    DiscResult r = check_elf(src, id, dir, elf);
    if (!r.ok()) return r;
    bool is_dir = false;
    uint64_t size = 0;
    std::string real;
    if (!src.find("DATA", is_dir, size, real) || !is_dir) return no_data();
    return DiscResult();
}

DiscResult disc_check(const std::string &source0, const DiscId &id) try {
    std::string source = source0;
    std::unique_ptr<Source> src;
    if (DiscResult r = open_source(source, src); !r.ok()) return r;
    SrcFile elf;
    if (DiscResult r = check_elf(*src, id, source, elf); !r.ok()) return r;
    bool is_dir = false;
    uint64_t size = 0;
    std::string real;
    return src->find("DATA", is_dir, size, real) && is_dir ? DiscResult() : no_data();
} catch (const fs::filesystem_error &e) {
    return result(DiscStatus::IoError, "Could not read " + curly(source0) + ": " + e.code().message());
}

std::string disc_find(const std::vector<std::string> &places, const DiscId &id) {
    const auto usable = [&](const fs::path &p) {
        const std::string ext = lower_ext(host_path_utf8(p));
        std::error_code ec;
        const bool folder = fs::is_directory(p, ec);
        if (folder ? ci_child(host_path_utf8(p), "SLUS_209.10").empty() : ext != "iso" && ext != "cue") return false;
        return disc_check(host_path_utf8(p), id).ok();
    };
    for (const auto &place : places) {
        const fs::path top = host_path(place);
        std::error_code ec;
        if (place.empty() || !fs::is_directory(top, ec)) continue;
        if (usable(top)) return place;
        std::vector<fs::path> folders;
        const auto look = [&](const fs::path &dir, bool deeper) -> std::string {
            std::error_code e;
            for (fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied, e), end; !e && it != end; it.increment(e)) {
                const std::string name = host_path_utf8(it->path().filename());
                if (name.empty() || name[0] == '.') continue;
                if (usable(it->path())) return host_path_utf8(it->path());
                std::error_code e2;
                if (deeper && it->is_directory(e2) && !it->is_symlink(e2)) folders.push_back(it->path());
            }
            return "";
        };
        if (auto hit = look(top, true); !hit.empty()) return hit;
        for (const auto &f : folders) if (auto hit = look(f, false); !hit.empty()) return hit;
    }
    return "";
}

DiscResult disc_import(const std::string &source0, const std::string &dest, const DiscId &id,
                       const DiscProgress &progress) try {
    std::string source = source0;
    std::unique_ptr<Source> src;
    if (DiscResult opened = open_source(source, src); !opened.ok()) return opened;

    SrcFile elf;
    DiscResult r = check_elf(*src, id, source, elf);
    if (!r.ok()) return r;
    bool is_dir = false;
    uint64_t size = 0;
    std::string data_dir;
    if (!src->find("DATA", is_dir, size, data_dir) || !is_dir) return no_data();

    std::vector<SrcFile> files;
    files.push_back(elf);
    std::string cnf;
    if (src->find("SYSTEM.CNF", is_dir, size, cnf) && !is_dir) files.push_back({cnf, size});
    if (!src->list_files(data_dir, files))
        return result(DiscStatus::IoError, "Could not read the DATA folder of " + curly(source) + ".");
    uint64_t total = 0;
    for (const SrcFile &f : files) total += f.size;

    // room for the copy (and a little slack)
    fs::path dest_path = fs::absolute(host_path(dest));
    std::error_code ec;
    fs::create_directories(dest_path.parent_path(), ec);
    if (ec) return result(DiscStatus::IoError, "Could not create the installation folder: " + ec.message());
    ImportLock lock(host_path(host_path_utf8(dest_path) + ".import-lock"));
    if (!lock.acquired()) return result(DiscStatus::IoError,
        "Could not open the installation folder for writing. Another copy may be installing the disc; close it and try again, or check folder permissions.");
    const fs::path old = host_path(host_path_utf8(dest_path) + ".old");
    // Recover a prior process interrupted between the two final renames.
    if (!fs::exists(dest_path) && fs::exists(old)) fs::rename(old, dest_path);
    // A killed import can leave its uniquely named temporary copy. The lock
    // proves no writer is using these reserved paths, so reclaim it before the
    // free-space check rather than making the next attempt need twice the room.
    const std::string partial_prefix = host_path_utf8(dest_path.filename()) + ".partial.";
    for (const auto &entry : fs::directory_iterator(dest_path.parent_path())) {
        if (host_path_utf8(entry.path().filename()).compare(0, partial_prefix.size(), partial_prefix) == 0)
            fs::remove_all(entry.path());
    }
    const fs::path work = host_path(host_path_utf8(dest_path) + ".unfinished"), list = host_path(host_path_utf8(dest_path) + ".unfinished.list");
    uint32_t files_id = 0;  // which files this copy is made of
    for (const SrcFile &f : files) {
        const std::string line = f.rel + "|" + std::to_string(f.size) + "\n";
        files_id = disc_crc32((const uint8_t *)line.data(), line.size(), files_id);
    }
    // What an earlier import finished. A file without its line here was cut short and is copied again.
    std::map<std::string, Finished> finished;
    uint64_t have = 0;
    {
        std::ifstream in(list, std::ios::binary);
        std::string line;
        if (std::getline(in, line) && line == std::to_string(files_id)) {
            while (std::getline(in, line)) {
                unsigned crc = 0;
                unsigned long long bytes = 0;
                int at = 0;
                if (in.eof() || sscanf(line.c_str(), "%x %llu %n", &crc, &bytes, &at) != 2 || !at) continue;
                const std::string rel = line.substr(size_t(at));
                std::error_code e;
                if (fs::file_size(work / host_path(rel), e) == bytes && !e) finished[rel] = {bytes, crc};
            }
        }
        for (const SrcFile &f : files) if (auto it = finished.find(f.rel); it != finished.end()) { if (it->second.size == f.size) have += f.size; else finished.erase(it); }
    }
    if (finished.empty()) fs::remove_all(work, ec);
    const auto write_list = [&] {
        std::ofstream out(list, std::ios::binary | std::ios::trunc);
        out << files_id << '\n';
        for (const auto &[rel, f] : finished) { char b[40]; snprintf(b, sizeof b, "%08x %llu ", f.crc, (unsigned long long)f.size); out << b << rel << '\n'; }
        out.flush();
        return bool(out);
    };
    const auto space = fs::space(dest_path.parent_path(), ec);
    if (!ec) {
        const uint64_t free_bytes = space.available, need = total - have + (64u << 20);
        if (free_bytes < need)
            return result(DiscStatus::NoSpace, "Not enough free disk space: the game files need " + gb(need) +
                                                   ", and " + gb(free_bytes) + " is free.");
    }
    fs::create_directories(work, ec);
    if (ec || !write_list()) return result(DiscStatus::IoError, "Could not create the import folder. Check folder permissions, then try again.");

    uint64_t done = 0;
    bool cancelled = false;
    if (progress && !progress(0, total * 2, files[0].rel)) return result(DiscStatus::Cancelled, "Cancelled.");
    std::ofstream log(list, std::ios::binary | std::ios::app);
    for (const SrcFile &f : files) {
        if (finished.count(f.rel)) {
            done += f.size;
            if (progress && !progress(done, total * 2, f.rel)) return result(DiscStatus::Cancelled, "Cancelled.");
            continue;
        }
        fs::path out_path = work / host_path(f.rel);
        fs::create_directories(out_path.parent_path(), ec);
        FILE *out = host_fopen(host_path_utf8(out_path).c_str(), "wb");
        if (!out)
            return result(DiscStatus::IoError, "Could not write " + host_path_utf8(out_path) + ": " + strerror(errno));
        bool write_ok = true;
        uint32_t crc = 0;
        bool ok = src->read_file(f, [&](const uint8_t *p, size_t n) {
            if (fwrite(p, 1, n, out) != n) {
                write_ok = false;
                return false;
            }
            crc = disc_crc32(p, n, crc);
            done += n;
            if (progress && !progress(done, total * 2, f.rel)) {
                cancelled = true;
                return false;
            }
            return true;
        });
        if (fclose(out) != 0) write_ok = false;
        if (cancelled) return result(DiscStatus::Cancelled, "Cancelled.");
        if (!write_ok)
            return result(DiscStatus::IoError, "Could not write " + host_path_utf8(out_path) + " (is the disk full?).");
        if (!ok) return result(DiscStatus::IoError, "Could not read " + f.rel + " from " + curly(source) + ".");
        if (&f == &files[0] && crc != id.elf_crc32)
            return result(DiscStatus::IoError, "SLUS_209.10 changed while it was being copied. Try again.");
        finished[f.rel] = {f.size, crc};
        char b[40];
        snprintf(b, sizeof b, "%08x %llu ", crc, (unsigned long long)f.size);
        log << b << f.rel << '\n';
        log.flush();
    }
    log.close();

    // read the copy back
    FolderSource copy(host_path_utf8(work));
    for (const SrcFile &f : files) {
        uint32_t crc = 0;
        const bool ok = copy.read_file(f, [&](const uint8_t *p, size_t n) {
            crc = disc_crc32(p, n, crc);
            done += n;
            if (progress && !progress(done, total * 2, f.rel)) { cancelled = true; return false; }
            return true;
        });
        if (cancelled) return result(DiscStatus::Cancelled, "Cancelled.");
        if (!ok || crc != finished[f.rel].crc) {  // only this one is copied again next time
            finished.erase(f.rel);
            write_list();
            return result(DiscStatus::IoError, curly(f.rel) + " was damaged on its way to this computer. Try again: only that file is copied again.");
        }
    }

    // swap the new copy in
    fs::remove_all(old, ec);
    if (ec) return result(DiscStatus::IoError, "Could not remove the previous installation backup: " + ec.message());
    if (fs::exists(dest_path, ec)) {
        fs::rename(dest_path, old, ec);
        if (ec) return result(DiscStatus::IoError, "Could not replace " + dest + ": " + ec.message());
    }
    fs::rename(work, dest_path, ec);
    if (ec) {
        std::string message = ec.message();
        std::error_code restore;
        if (fs::exists(old)) fs::rename(old, dest_path, restore);
        return result(DiscStatus::IoError, "Could not move the game files into " + dest + ": " + message);
    }
    fs::remove_all(old, ec);
    fs::remove(list, ec);
    return DiscResult();
} catch (const fs::filesystem_error &e) {
    return result(DiscStatus::IoError, "Could not access the selected disc or installation folder: " + e.code().message());
}

namespace {
std::mutex g_drop_mtx;
std::string g_pending_drop_path;
}  // namespace

bool disc_is_drop_candidate(const char *path) {
    if (!path || !*path) return false;
    std::string s(path);
    // Reject URLs (handled by join_link::receive).
    if (s.find("://") != std::string::npos) return false;
    std::string low = s;
    for (char &c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (low.ends_with(".iso") || low.ends_with(".bin") || low.ends_with(".cue")) return true;
    std::error_code ec;
    const fs::path p = host_path(s);
    if (fs::is_directory(p, ec)) {
        for (const auto &entry : fs::directory_iterator(p, fs::directory_options::skip_permission_denied, ec)) {
            if (ec) break;
            std::string name = entry.path().filename().string();
            for (char &c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (name == "slus_209.10") return true;
        }
    }
    return false;
}

bool disc_drop_receive(const char *path) {
    if (!disc_is_drop_candidate(path)) return false;
    std::lock_guard<std::mutex> lk(g_drop_mtx);
    g_pending_drop_path = path;
    return true;
}

bool disc_drop_take(std::string &out_path) {
    std::lock_guard<std::mutex> lk(g_drop_mtx);
    if (g_pending_drop_path.empty()) return false;
    out_path.swap(g_pending_drop_path);
    g_pending_drop_path.clear();
    return true;
}
