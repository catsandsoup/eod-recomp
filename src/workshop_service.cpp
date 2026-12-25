// workshop_service.cpp - see workshop_service.h.
#include "workshop_service.h"

#include "../runtime/mods/mod_library.h"
#include "../runtime/mods/mod_package.h"
#include "play_stats.h"
#include "../runtime/core/crash_context.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <functional>
#include <mutex>
#include <set>
#include <thread>

#ifdef EOD_WORKSHOP_CURL
#include <curl/curl.h>
#elif defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#endif

namespace workshop {
namespace {

namespace fs = std::filesystem;
namespace mods = eod::mods;
using Json = nlohmann::json;
using Clock = std::chrono::steady_clock;
// The same files at two addresses: some countries and networks block one of them.
constexpr const char *kCatalogs[] = {"https://catsandsoup.github.io/eod-mods/catalog.json",
                                     "https://raw.githubusercontent.com/catsandsoup/eod-mods/main/catalog.json"};
constexpr uint64_t kMaxCatalog = 4u << 20, kMaxPicture = 24u << 20, kMaxPackage = 2ull << 30;

std::string u8(const fs::path &p) { const auto s = p.u8string(); return {s.begin(), s.end()}; }
bool is_sha(const std::string &s) { return s.size() == 64 && s.find_first_not_of("0123456789abcdef") == s.npos; }
std::string str(const Json &j, const char *k) { const auto it = j.find(k); return it != j.end() && it->is_string() ? it->get<std::string>() : std::string(); }
uint64_t num(const Json &j, const char *k) { const auto it = j.find(k); return it != j.end() && it->is_number_unsigned() ? it->get<uint64_t>() : 0; }
bool loopback(const std::string &url) { return url.starts_with("http://127.0.0.1:"); }
bool url_ok(const std::string &url) { return (url.starts_with("https://") && url.size() > 8) || loopback(url); }

// A relative path of plain characters: it is appended to a base address and never leaves it.
bool path_ok(const std::string &p) {
    if (p.empty() || p.size() > 300 || p[0] == '/' || p.find("..") != p.npos) return false;
    return std::all_of(p.begin(), p.end(), [](unsigned char c) { return isalnum(c) || c == '/' || c == '-' || c == '_' || c == '.'; });
}

// ---- HTTPS -------------------------------------------------------------------------------------
struct Get {
    std::string url;
    uint64_t from = 0;                              // ask for the rest of a file from here
    std::function<bool(bool resumed)> begin;        // before the first byte; resumed = the server honoured `from`
    std::function<bool(const char *, size_t)> body; // false = stop
    std::function<bool()> keep_going;
    long code = 0;
};
enum class Net { Ok, Stopped, Offline, Refused };

#ifdef EOD_WORKSHOP_CURL
struct CurlState { CURL *curl; Get *get; bool begun = false; };
size_t on_body(char *data, size_t one, size_t n, void *user) {
    auto &s = *static_cast<CurlState *>(user);
    if (!s.begun) {
        s.begun = true;
        curl_easy_getinfo(s.curl, CURLINFO_RESPONSE_CODE, &s.get->code);
        if (s.get->code != 200 && s.get->code != 206) return 0;
        if (s.get->begin && !s.get->begin(s.get->code == 206)) return 0;
    }
    return s.get->body(data, one * n) ? one * n : 0;
}
Net http_get(Get &g) {
    static const bool ready = curl_global_init(CURL_GLOBAL_DEFAULT) == CURLE_OK;
    // One handle per thread keeps the connection open: far from the server, setting up a new one takes longer than a picture.
    struct Kept { CURL *curl = nullptr; ~Kept() { if (curl) curl_easy_cleanup(curl); } };
    thread_local Kept kept;
    if (ready && !kept.curl) kept.curl = curl_easy_init();
    CURL *curl = kept.curl;
    if (!curl) return Net::Offline;
    curl_easy_reset(curl);
    CurlState state{curl, &g};
    const char *protocols = loopback(g.url) ? "http,https" : "https";
    curl_easy_setopt(curl, CURLOPT_URL, g.url.c_str());
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, protocols);
    curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, protocols);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 3L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "EOD");
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 1L);  // 30 s without data, never a limit on the whole file
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, 30L);
    const std::string rest = std::to_string(g.from) + "-";
    if (g.from) curl_easy_setopt(curl, CURLOPT_RANGE, rest.c_str());  // a server that cannot continue sends the whole file
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, on_body);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &state);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_XFERINFODATA, &g);
    curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, +[](void *user, curl_off_t, curl_off_t, curl_off_t, curl_off_t) -> int {
        const auto &get = *static_cast<Get *>(user);
        return get.keep_going && !get.keep_going() ? 1 : 0;
    });
    const CURLcode rc = curl_easy_perform(curl);
    if (!g.code) curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &g.code);
    if (g.keep_going && !g.keep_going()) return Net::Stopped;
    if (g.code >= 400 || (g.code && g.code != 200 && g.code != 206)) return Net::Refused;
    return rc == CURLE_OK ? Net::Ok : Net::Offline;
}
#elif defined(_WIN32)
struct Handle { HINTERNET h = nullptr; ~Handle() { if (h) WinHttpCloseHandle(h); } };
Net http_get(Get &g) {
    const std::wstring url(g.url.begin(), g.url.end());  // path_ok / url_ok: ASCII only
    URL_COMPONENTS parts{sizeof parts};
    parts.dwHostNameLength = parts.dwUrlPathLength = parts.dwExtraInfoLength = DWORD(-1);
    if (!WinHttpCrackUrl(url.c_str(), DWORD(url.size()), 0, &parts)) return Net::Refused;
    const std::wstring host(parts.lpszHostName, parts.dwHostNameLength);
    const std::wstring path(parts.lpszUrlPath, parts.dwUrlPathLength + parts.dwExtraInfoLength);
    // One session per thread keeps connections open: far from the server, setting up a new one takes longer than a picture.
    thread_local Handle session;
    if (!session.h) session.h = WinHttpOpen(L"EOD", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session.h) return Net::Offline;
    WinHttpSetTimeouts(session.h, 10000, 10000, 30000, 30000);
    Handle conn{WinHttpConnect(session.h, host.c_str(), parts.nPort, 0)};
    if (!conn.h) return Net::Offline;
    Handle req{WinHttpOpenRequest(conn.h, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                  parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)};
    if (!req.h) return Net::Offline;
    DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP, redirects = 3;
    WinHttpSetOption(req.h, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof policy);
    WinHttpSetOption(req.h, WINHTTP_OPTION_MAX_HTTP_AUTOMATIC_REDIRECTS, &redirects, sizeof redirects);
    const std::wstring range = g.from ? L"Range: bytes=" + std::to_wstring(g.from) + L"-" : std::wstring();
    if (!WinHttpSendRequest(req.h, range.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : range.c_str(), DWORD(range.size()), WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(req.h, nullptr))
        return Net::Offline;
    DWORD code = 0, size = sizeof code;
    WinHttpQueryHeaders(req.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &size, WINHTTP_NO_HEADER_INDEX);
    g.code = long(code);
    if (code != 200 && code != 206) return Net::Refused;
    if (g.begin && !g.begin(code == 206)) return Net::Stopped;
    std::vector<char> buffer(64 * 1024);
    for (;;) {
        if (g.keep_going && !g.keep_going()) return Net::Stopped;
        DWORD read = 0;
        if (!WinHttpReadData(req.h, buffer.data(), DWORD(buffer.size()), &read)) return Net::Offline;
        if (!read) return Net::Ok;
        if (!g.body(buffer.data(), read)) return Net::Stopped;
    }
}
#else
Net http_get(Get &) { return Net::Offline; }
#endif

// ---- catalogue ---------------------------------------------------------------------------------
struct Catalog {
    std::vector<std::string> mirrors;  // package base addresses, tried in order
    std::vector<Item> items;
    std::vector<Shelf> shelves;
    std::vector<Collection> collections;
};

Picture parse_picture(const Json &j, const char *key) {
    const auto it = j.find(key);
    if (it == j.end() || !it->is_object()) return {};
    Picture p{str(*it, "file"), str(*it, "sha256")};
    return path_ok(p.file) && is_sha(p.sha256) ? p : Picture{};
}
std::vector<std::string> parse_ids(const Json &j, const char *key) {
    std::vector<std::string> out;
    if (const auto it = j.find(key); it != j.end() && it->is_array())
        for (const auto &v : *it) if (v.is_string() && mods::is_mod_id(v.get<std::string>())) out.push_back(v.get<std::string>());
    return out;
}

// One bad entry is skipped; the rest stay usable. False only when the whole file is not a catalogue we know.
bool parse_catalog(const std::string &text, const std::string &base, Catalog &out) {
    const Json j = Json::parse(text, nullptr, false);
    if (!j.is_object() || num(j, "schema") != 1 || !j.contains("mods") || !j["mods"].is_array()) return false;
    if (const auto it = j.find("mirrors"); it != j.end() && it->is_array())
        for (const auto &m : *it) if (m.is_string() && url_ok(m.get<std::string>())) out.mirrors.push_back(m.get<std::string>());
    if (out.mirrors.empty()) out.mirrors.push_back(base);
    for (auto &m : out.mirrors) if (m.back() != '/') m += '/';
    std::set<std::string> seen;
    for (const auto &m : j["mods"]) {
        if (!m.is_object()) continue;
        Item item;
        item.id = str(m, "id");
        item.title = str(m, "title");
        item.author = str(m, "author");
        item.summary = str(m, "summary");
        item.updated = str(m, "updated");
        const auto kind = mods::parse_kind(str(m, "kind"));
        if (!mods::is_mod_id(item.id) || item.title.empty() || item.title.size() > 80 || !kind || !seen.insert(item.id).second) continue;
        item.kind = *kind;
        item.depends = parse_ids(m, "depends");
        item.hero = parse_picture(m, "hero");
        item.tile = parse_picture(m, "tile");
        if (const auto it = m.find("versions"); it != m.end() && it->is_array())
            for (const auto &v : *it) {
                if (!v.is_object()) continue;
                Release r;
                r.version = uint32_t(num(v, "version"));
                r.size = num(v, "size");
                r.date = str(v, "date");
                r.note = str(v, "note");
                r.file = str(v, "file");
                r.sha256 = str(v, "sha256");
                r.game_min = str(v, "game_min");
                r.withdrawn = v.value("withdrawn", false);
                if (r.version && r.size && r.size < kMaxPackage && path_ok(r.file) && is_sha(r.sha256)) item.versions.push_back(std::move(r));
            }
        std::sort(item.versions.begin(), item.versions.end(), [](const Release &a, const Release &b) { return a.version > b.version; });
        if (item.newest()) out.items.push_back(std::move(item));
    }
    if (const auto it = j.find("shelves"); it != j.end() && it->is_array())
        for (const auto &s : *it) if (s.is_object()) out.shelves.push_back({str(s, "title"), str(s, "note"), str(s, "collection"), parse_ids(s, "mods")});
    if (const auto it = j.find("collections"); it != j.end() && it->is_array())
        for (const auto &c : *it)
            if (c.is_object()) out.collections.push_back({str(c, "id"), str(c, "title"), str(c, "tile"), str(c, "summary"), parse_picture(c, "hero"), parse_ids(c, "mods")});
    return true;
}

std::array<int, 3> parse_version(const std::string &s) {
    std::array<int, 3> v{};
    std::sscanf(s.c_str(), "%d.%d.%d", &v[0], &v[1], &v[2]);
    return v;
}

}  // namespace

const Release *Item::newest() const {
    for (const Release &r : versions) if (!r.withdrawn) return &r;
    return nullptr;
}
const Item *Snapshot::find(const std::string &id) const {
    for (const Item &i : items) if (i.id == id) return &i;
    return nullptr;
}
Status Snapshot::of(const std::string &id) const {
    const auto it = status.find(id);
    return it == status.end() ? Status{} : it->second;
}

struct Service::Impl {
    struct Job { std::string id; uint32_t version = 0; bool update = false; };
    size_t good_mirror = 0;  // mod thread only
    struct Owned { uint32_t version = 0; bool kept = false; };

    mutable std::mutex mu;
    std::condition_variable cv, picture_cv;
    bool quit = false, want_refresh = true, dirty = true;
    bool save_wanted = false;  // the queue changed; written by the mod thread, also in the middle of a download
    std::atomic<bool> racing{false};
    std::atomic<uint64_t> revision{1};
    std::shared_ptr<const Snapshot> current = std::make_shared<Snapshot>();
    std::string game_version;
    fs::path root;
    Catalog catalog;
    Snapshot::Online online = Snapshot::Online::Loading;
    std::deque<Job> jobs;             // front = running
    std::string running, stop_id;     // stop_id: the running download the player stopped
    float progress = 0;
    std::map<std::string, std::string> failed;
    std::map<std::string, Owned> owned;
    std::deque<std::function<void()>> commands;  // library changes asked for by the player
    std::deque<Picture> pictures;
    std::set<std::string> pictures_seen, pictures_ready;
    std::map<std::string, int> picture_tries;
    std::thread worker, painter;
    Clock::time_point last_fetch{}, last_publish{};
    std::vector<std::string> catalog_urls;
    std::string base;  // folder of the catalogue in use; pictures are beside it
    struct Fetching { std::thread thread; std::shared_ptr<PackageFetch> fetch; };
    std::vector<Fetching> fetches;

    mods::Library &lib() { return mods::global_library(); }
    fs::path state_file() const { return root / "workshop.json"; }
    fs::path cache_dir() const { return root / ".workshop"; }
    fs::path part_file(const Job &j) const { return root / ".downloads" / (j.id + "-v" + std::to_string(j.version) + ".part"); }

    bool too_new(const Release &r) const {
        return !r.game_min.empty() && isdigit((unsigned char)game_version.c_str()[0]) && parse_version(game_version) < parse_version(r.game_min);
    }

    void load_state() {
        std::string text, err;
        if (!mods::read_small_file(state_file(), text, 4u << 20, err)) return;
        const Json j = Json::parse(text, nullptr, false);
        if (!j.is_object()) return;
        if (const auto it = j.find("mods"); it != j.end() && it->is_object())
            for (const auto &[id, v] : it->items())
                if (mods::is_mod_id(id) && v.is_object()) owned[id] = {uint32_t(num(v, "version")), v.value("kept", false)};
        if (const auto it = j.find("downloads"); it != j.end() && it->is_array())
            for (const auto &v : *it)
                if (v.is_object() && mods::is_mod_id(str(v, "id"))) jobs.push_back({str(v, "id"), uint32_t(num(v, "version")), v.value("update", false)});
    }
    void save_state() {
        save_wanted = false;  // mu held
        Json m = Json::object(), d = Json::array();
        for (const auto &[id, o] : owned) m[id] = {{"version", o.version}, {"kept", o.kept}};
        for (const Job &j : jobs) d.push_back({{"id", j.id}, {"version", j.version}, {"update", j.update}});
        std::string err;
        mods::write_file_atomic(state_file(), Json{{"mods", m}, {"downloads", d}}.dump(1) + "\n", err);
    }

    const Release *release(const Item &item, uint32_t version) const {
        for (const Release &r : item.versions) if (r.version == version) return &r;
        return nullptr;
    }

    // Rebuilds the snapshot from the catalogue, the library and the queue. Mod thread only.
    void publish() {
        const auto installed = lib().list();
        auto next = std::make_shared<Snapshot>();
        std::lock_guard lk(mu);
        dirty = false;
        next->online = online;
        next->items = catalog.items;
        next->shelves = catalog.shelves;
        next->collections = catalog.collections;
        for (const Item &i : next->items)
            if (const Release *r = i.newest(); r && too_new(*r))
                next->status[i.id] = {State::NeedsGame, 0, 0, false, "Needs game version " + r->game_min + ". Update the game to install it."};
        for (const auto &m : installed) {
            auto it = std::find_if(next->items.begin(), next->items.end(), [&](const Item &i) { return i.id == m.m.id; });
            if (it == next->items.end()) {
                Item local;
                local.id = m.m.id;
                local.title = m.m.title;
                local.author = m.m.author;
                local.summary = m.m.description;
                local.kind = m.m.kind;
                it = next->items.insert(next->items.end(), std::move(local));
            }
            it->local_size = 0;
            for (const auto &f : m.m.files) it->local_size += f.size;
            if (m.m.has_preview) it->local_picture = u8(m.dir / "preview.png");
            const auto own = owned.find(m.m.id);
            next->status[m.m.id] = {m.enabled ? State::Installed : State::Off, 0, m.m.version, own != owned.end() && own->second.kept, {}};
        }
        for (const auto &[id, why] : failed) {
            Status &s = next->status[id];
            if (s.state == State::None) s.state = State::Failed;
            s.error = why;
        }
        for (const Job &j : jobs) {
            if (j.update) continue;  // updates are silent: the installed version stays playable
            Status &s = next->status[j.id];
            s.state = State::Downloading;
            s.progress = j.id == running ? progress : 0.f;
        }
        current = std::move(next);
        last_publish = Clock::now();
        revision.fetch_add(1, std::memory_order_release);
    }

    void fetch_catalog() {
        std::string text, from, err;
        Catalog next;
        bool good = false;
        long code = 0;
        for (const std::string &url : catalog_urls) {
            text.clear();
            next = {};
            from = url.substr(0, url.rfind('/') + 1);
            Get g{url};
            g.body = [&](const char *p, size_t n) { text.append(p, n); return text.size() <= kMaxCatalog; };
            g.keep_going = [&] { std::lock_guard lk(mu); return !quit; };
            const Net net = http_get(g);
            code = g.code;
            if ((good = net == Net::Ok && parse_catalog(text, from, next)) || net == Net::Stopped) break;
        }
        if (good) mods::write_file_atomic(cache_dir() / "catalog.json", text, err);
        std::lock_guard lk(mu);
        last_fetch = Clock::now();
        if (good) { catalog = std::move(next); base = from; }
        online = good ? Snapshot::Online::Ready : Snapshot::Online::Unreachable;
        if (!good) std::fprintf(stderr, "[workshop] catalogue not available (HTTP %ld)\n", code);
        dirty = true;
    }

    // Installed mods the player has not frozen on a version move to the newest release, however they were installed.
    void plan_updates() {
        if (mods::online_session_active()) return;
        const auto installed = lib().list();
        std::lock_guard lk(mu);
        bool added = false;
        for (const auto &m : installed) {
            const auto own = owned.find(m.m.id);
            if ((own != owned.end() && own->second.kept) || failed.count(m.m.id)) continue;
            for (const Item &i : catalog.items) {
                const Release *r = i.id == m.m.id ? i.newest() : nullptr;
                if (!r || r->version <= m.m.version || too_new(*r) || r->size >= 500'000'000) continue;
                if (std::any_of(jobs.begin(), jobs.end(), [&](const Job &j) { return j.id == i.id; })) continue;
                jobs.push_back({i.id, r->version, true});
                added = true;
            }
        }
        if (added) save_state();
    }

    // Empty = installed. "stopped" = the player or a race interrupted it.
    struct Trouble { std::string step, detail; long http = 0; uint32_t version = 0; uint64_t bytes = 0, size = 0; } trouble;  // of the running job, for the error report
    std::string run(const Job &job) {
        trouble = {"catalogue", {}, 0, job.version};
        Item item;
        Release rel;
        std::vector<std::string> mirrors;
        {
            std::lock_guard lk(mu);
            const auto it = std::find_if(catalog.items.begin(), catalog.items.end(), [&](const Item &i) { return i.id == job.id; });
            const Release *r = it == catalog.items.end() ? nullptr : release(*it, job.version);
            if (!r) return "It is no longer in the Workshop.";
            item = *it;
            rel = *r;
            mirrors = catalog.mirrors;
        }
        trouble.step = "disk";
        trouble.version = rel.version;
        trouble.size = rel.size;
        const fs::path part = part_file(job);
        std::error_code ec;
        fs::create_directories(part.parent_path(), ec);
        const auto space = fs::space(part.parent_path(), ec);
        if (!ec && space.available < rel.size * 2 + (64u << 20)) return "Not enough space on this computer.";
        std::string err;
        const auto wanted = [&] {
            std::lock_guard lk(mu);
            if (save_wanted) save_state();
            return !quit && stop_id != job.id && !racing.load();
        };
        // The address that worked last goes first. A download that still gets further is never given up.
        size_t at = good_mirror % mirrors.size();
        uint64_t best = 0;
        const int most = std::max(4, int(mirrors.size()) * 2);
        for (int attempt = 0;; ++attempt, ++at) {
            bool damaged = false;
            trouble.step = "download";
            uint64_t have = fs::exists(part, ec) ? fs::file_size(part, ec) : 0;
            if (ec || have > rel.size) { fs::remove(part, ec); have = 0; }
            Net net = Net::Ok;
            if (have < rel.size) {
                std::ofstream out;
                Get g{mirrors[at % mirrors.size()] + rel.file, have};
                bool disk_ok = true;
                g.keep_going = wanted;
                g.begin = [&](bool resumed) {
                    if (!resumed) have = 0;
                    out.open(part, std::ios::binary | (resumed ? std::ios::app : std::ios::trunc));
                    return disk_ok = out.good();
                };
                g.body = [&](const char *p, size_t n) {
                    if (have + n > rel.size) return false;
                    out.write(p, std::streamsize(n));
                    have += n;
                    std::lock_guard lk(mu);
                    progress = float(double(have) / double(rel.size));
                    dirty = true;
                    if (Clock::now() - last_publish > std::chrono::milliseconds(100)) cv.notify_all();
                    return disk_ok = out.good();
                };
                net = http_get(g);
                out.close();
                trouble.http = g.code;
                trouble.bytes = have;
                trouble.detail = std::string(net == Net::Offline ? "offline" : net == Net::Refused ? "refused" : "short") + ", address " + std::to_string(at % mirrors.size());
                if (!disk_ok) return "It could not be saved to disk.";
                if (!wanted()) return "stopped";
                if (g.code == 416) { fs::remove(part, ec); have = 0; }  // the rest we asked for does not exist
            }
            if (net == Net::Ok || have == rel.size) {
                if (have == rel.size && mods::sha256_file(part, err) == rel.sha256) break;
                fs::remove(part, ec);  // the wrong file, or a short one: never build on it
                damaged = true;
            } else if (have > best) {
                best = have;
                attempt = 0;
            }
            if (attempt >= most) return damaged ? "The download arrived damaged. Try again later." : net == Net::Refused ? "The download is not available right now." : "The connection dropped. Try again.";
            std::unique_lock lk(mu);
            // The next address straight away; a pause once all of them have been tried.
            const auto pause = std::chrono::seconds((at + 1) % mirrors.size() ? 0 : std::min(8, 1 << attempt));
            cv.wait_for(lk, pause, [&] { return quit || stop_id == job.id || racing.load(); });
        }
        good_mirror = at % mirrors.size();
        if (!wanted()) return "stopped";
        trouble.step = "install";
        trouble.detail.clear();
        mods::Manifest m;
        if (!mods::read_manifest(part, m, err) || m.id != item.id || m.version != rel.version || m.kind != item.kind) {
            fs::remove(part, ec);
            return "The file does not match the Workshop. Nothing was changed.";
        }
        bool was_off = false;
        for (const auto &i : lib().list()) {
            if (i.m.id != job.id) continue;
            was_off = !i.enabled;
            if (i.m.version >= rel.version && i.package_sha256 != rel.sha256 && !lib().uninstall(job.id, err)) return "It is in use right now. Try again after the race.";
        }
        if (!lib().install(part, err)) {
            std::fprintf(stderr, "[workshop] %s: %s\n", item.title.c_str(), err.c_str());
            trouble.detail = err;
            return mods::last_failure() == mods::Failure::NoSpace ? "Not enough space on this computer." : "It could not be installed.";
        }
        if (was_off) lib().set_enabled(job.id, false);
        lib().gc();
        fs::remove(part, ec);
        std::lock_guard lk(mu);
        const Release *top = item.newest();
        owned[job.id] = {rel.version, top && rel.version < top->version};
        return {};
    }

    // Progress reaches the screen from here while run() is busy on the mod thread.
    void work() {
        std::unique_lock lk(mu);
        while (!quit && !lib().is_open()) cv.wait_for(lk, std::chrono::milliseconds(200));
        if (quit) return;
        root = lib().root();
        const char *dev = std::getenv("EOD_WORKSHOP_URL");
        if (dev && url_ok(dev)) catalog_urls = {dev};
        else catalog_urls.assign(std::begin(kCatalogs), std::end(kCatalogs));
        base = catalog_urls[0].substr(0, catalog_urls[0].rfind('/') + 1);
        std::error_code ec;
        fs::create_directories(cache_dir(), ec);
        load_state();
        std::string text, err;
        if (mods::read_small_file(cache_dir() / "catalog.json", text, kMaxCatalog, err)) {
            Catalog cached;
            if (parse_catalog(text, base, cached)) catalog = std::move(cached);
        }
        uint64_t library_seen = ~0ull;
        while (!quit) {
            if (racing.load()) { cv.wait_for(lk, std::chrono::milliseconds(500)); continue; }
            if (save_wanted) save_state();
            if (!commands.empty()) {
                auto command = std::move(commands.front());
                commands.pop_front();
                lk.unlock();
                command();
                lk.lock();
                dirty = true;
                continue;
            }
            const uint64_t rev = lib().revision();
            if (dirty || rev != library_seen) {
                library_seen = rev;
                lk.unlock();
                publish();
                lk.lock();
                continue;
            }
            if (want_refresh || Clock::now() - last_fetch > std::chrono::hours(1)) {
                want_refresh = false;
                last_fetch = Clock::now();
                lk.unlock();
                fetch_catalog();
                plan_updates();
                lk.lock();
                continue;
            }
            // The queue waits for the catalogue: after a restart it says where the rest of each file is.
            if (!jobs.empty() && !(catalog.items.empty() && online == Snapshot::Online::Loading) &&
                !(jobs.front().update && mods::online_session_active())) {
                const Job job = jobs.front();
                running = job.id;
                stop_id.clear();
                progress = 0;
                dirty = true;
                lk.unlock();
                publish();
                const std::string why = run(job);
                if (why.empty()) play_stats::count("dlok:" + job.id.substr(0, 8));
                if (!why.empty() && why != "stopped")
                    crash_context::problem("download", {{"mod", job.id}, {"mod_version", std::to_string(trouble.version)}, {"step", trouble.step}, {"error", why}, {"detail", trouble.detail},
                                                        {"http", std::to_string(trouble.http)}, {"bytes", std::to_string(trouble.bytes)}, {"size", std::to_string(trouble.size)}, {"update", job.update ? "1" : "0"}});
                lk.lock();
                const bool stopped = why == "stopped", by_player = stop_id == job.id;
                running.clear();
                if (!stopped || by_player) {
                    std::erase_if(jobs, [&](const Job &j) { return j.id == job.id && j.version == job.version; });
                    if (by_player) fs::remove(part_file(job), ec);
                    if (!why.empty() && !stopped && !job.update) failed[job.id] = why;
                    save_state();
                }
                stop_id.clear();
                dirty = true;
                continue;
            }
            cv.wait_for(lk, std::chrono::milliseconds(250));
        }
    }

    void paint() {
        std::unique_lock lk(mu);
        while (!quit) {
            if (pictures.empty() || racing.load() || base.empty()) { picture_cv.wait_for(lk, std::chrono::milliseconds(500)); continue; }
            const Picture p = pictures.front();
            pictures.pop_front();
            const fs::path file = cache_dir() / p.sha256;
            // The list's own address first, then the others.
            int &tries = picture_tries[p.sha256];
            const std::string &other = catalog_urls[size_t(tries) % catalog_urls.size()];
            const std::string url = (tries ? other.substr(0, other.rfind('/') + 1) : base) + p.file;
            lk.unlock();
            std::string bytes, err;
            std::error_code ec;
            bool good = fs::exists(file, ec);
            if (!good) {
                Get g{url};
                g.body = [&](const char *d, size_t n) { bytes.append(d, n); return bytes.size() <= kMaxPicture; };
                g.keep_going = [&] { std::lock_guard l(mu); return !quit; };
                good = http_get(g) == Net::Ok && mods::sha256_hex(bytes) == p.sha256 && mods::write_file_atomic(file, bytes, err);
            }
            lk.lock();
            if (good) { pictures_ready.insert(p.sha256); revision.fetch_add(1); }
            else if (++tries < 8) {
                pictures.push_back(p);
                if (tries > 1) picture_cv.wait_for(lk, std::chrono::seconds(2), [&] { return quit; });
            }
        }
    }
};

Service::~Service() {
    if (!impl_) return;
    { std::lock_guard lk(impl_->mu); impl_->quit = true; }
    impl_->cv.notify_all();
    impl_->picture_cv.notify_all();
    if (impl_->worker.joinable()) impl_->worker.join();
    if (impl_->painter.joinable()) impl_->painter.join();
    for (auto &f : impl_->fetches) { f.fetch->cancel = true; f.thread.join(); }
}
Service::Impl *Service::impl() {
    if (!impl_) impl_ = std::make_shared<Impl>();
    return impl_.get();
}
void Service::start(const std::string &game_version) {
    Impl *s = impl();
    if (s->worker.joinable()) return;
    s->game_version = game_version;
    s->worker = std::thread([s] { s->work(); });
    s->painter = std::thread([s] { s->paint(); });
}
void Service::set_racing(bool on) {
    if (impl_ && impl_->racing.exchange(on) != on) impl_->cv.notify_all();
}
uint64_t Service::revision() const { return impl_ ? impl_->revision.load(std::memory_order_acquire) : 0; }
std::shared_ptr<const Snapshot> Service::snapshot() const {
    static const auto none = std::make_shared<const Snapshot>();
    if (!impl_) return none;
    std::lock_guard lk(impl_->mu);
    if (impl_->running.empty()) return impl_->current;
    // the mod thread is inside a download: hand out its progress without waiting for it
    const auto it = impl_->current->status.find(impl_->running);
    if (it == impl_->current->status.end() || it->second.state != State::Downloading || it->second.progress == impl_->progress) return impl_->current;
    auto next = std::make_shared<Snapshot>(*impl_->current);
    next->status[impl_->running].progress = impl_->progress;
    impl_->current = next;
    return next;
}
void Service::refresh() {
    Impl *s = impl();
    std::lock_guard lk(s->mu);
    if (Clock::now() - s->last_fetch < std::chrono::minutes(1) && s->online == Snapshot::Online::Ready) return;
    s->want_refresh = true;
    s->online = Snapshot::Online::Loading;
    s->dirty = true;
    s->cv.notify_all();
}
void Service::install(const std::string &id, uint32_t version) {
    Impl *s = impl();
    std::lock_guard lk(s->mu);
    std::vector<std::string> todo{id};
    bool added = false;
    for (size_t n = 0; n < todo.size() && n < 64; ++n) {  // the mod, then what it needs
        const auto it = std::find_if(s->catalog.items.begin(), s->catalog.items.end(), [&](const Item &i) { return i.id == todo[n]; });
        if (it == s->catalog.items.end()) continue;
        const Release *r = n == 0 && version ? s->release(*it, version) : it->newest();
        if (!r || s->too_new(*r)) continue;
        if (n && s->current->of(todo[n]).version) continue;
        s->failed.erase(todo[n]);
        std::erase_if(s->jobs, [&](const Impl::Job &j) { return j.id == todo[n] && j.id != s->running; });
        if (std::none_of(s->jobs.begin(), s->jobs.end(), [&](const Impl::Job &j) { return j.id == todo[n]; })) s->jobs.push_back({todo[n], r->version, false});
        added = true;
        for (const auto &d : it->depends) if (std::find(todo.begin(), todo.end(), d) == todo.end()) todo.push_back(d);
    }
    if (!added) return;
    // shown at once, before the mod thread gets to it
    auto next = std::make_shared<Snapshot>(*s->current);
    for (const auto &j : s->jobs) if (!j.update) next->status[j.id].state = State::Downloading;
    s->current = std::move(next);
    s->revision.fetch_add(1);
    s->save_wanted = true;
    s->cv.notify_all();
}
void Service::stop(const std::string &id) {
    Impl *s = impl();
    std::lock_guard lk(s->mu);
    if (s->running == id) s->stop_id = id;
    else std::erase_if(s->jobs, [&](const Impl::Job &j) { return j.id == id; });
    s->save_wanted = true;
    s->dirty = true;
    s->cv.notify_all();
}
void Service::remove(const std::vector<std::string> &ids) {
    Impl *s = impl();
    std::lock_guard lk(s->mu);
    s->commands.push_back([s, ids] {
        for (const auto &id : ids) {
            std::string err;
            const bool ok = s->lib().uninstall(id, err);
            std::lock_guard l(s->mu);
            if (ok) { s->owned.erase(id); s->failed.erase(id); std::erase_if(s->jobs, [&](const Impl::Job &j) { return j.id == id; }); }
            else { s->failed[id] = "It is in use right now. Try again after the race."; std::fprintf(stderr, "[workshop] remove: %s\n", err.c_str()); }
            s->save_state();
        }
    });
    s->cv.notify_all();
}
void Service::set_on(const std::string &id, bool on) {
    Impl *s = impl();
    std::lock_guard lk(s->mu);
    s->commands.push_back([s, id, on] { s->lib().set_enabled(id, on); });
    s->cv.notify_all();
}
std::shared_ptr<PackageFetch> Service::fetch_package(const std::string &sha256, uint64_t size, const fs::path &to) {
    if (!impl_ || !is_sha(sha256)) return nullptr;
    Impl *s = impl_.get();
    std::vector<std::string> urls;
    std::lock_guard lk(s->mu);
    for (const Item &i : s->catalog.items)
        for (const Release &r : i.versions)
            if (urls.empty() && r.sha256 == sha256 && r.size == size)
                for (const auto &m : s->catalog.mirrors) urls.push_back(m + r.file);
    if (urls.empty() || s->quit) return nullptr;
    std::erase_if(s->fetches, [](Impl::Fetching &f) {
        if (f.fetch->state == PackageFetch::Running) return false;
        f.thread.join();
        return true;
    });
    auto fetch = std::make_shared<PackageFetch>();
    fetch->file = to;
    s->fetches.push_back({std::thread([fetch, urls = std::move(urls), sha256, size] {
        std::error_code ec;
        std::string err;
        for (const auto &url : urls) {
            if (fetch->cancel) break;
            fetch->received = 0;
            std::ofstream out(fetch->file, std::ios::binary | std::ios::trunc);
            Get g{url};
            g.keep_going = [&] { return !fetch->cancel; };
            g.body = [&](const char *p, size_t n) {
                if (fetch->received + n > size) return false;
                out.write(p, std::streamsize(n));
                fetch->received += n;
                return out.good();
            };
            const Net net = http_get(g);
            out.close();
            if (net == Net::Ok && out.good() && fetch->received == size && mods::sha256_file(fetch->file, err) == sha256 && !fetch->cancel) {
                fetch->state = PackageFetch::Done;
                return;
            }
        }
        fs::remove(fetch->file, ec);
        fetch->state = PackageFetch::Failed;
    }), fetch});
    return fetch;
}
std::string Service::picture(const Picture &p) {
    if (p.sha256.empty()) return {};
    Impl *s = impl();
    std::lock_guard lk(s->mu);
    if (s->pictures_ready.count(p.sha256)) return u8(s->cache_dir() / p.sha256);
    if (s->pictures_seen.insert(p.sha256).second) { s->pictures.push_back(p); s->picture_cv.notify_all(); }
    return {};
}

Service &service() {
    static Service s;
    return s;
}

}  // namespace workshop
