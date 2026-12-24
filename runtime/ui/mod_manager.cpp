// mod_manager.cpp - see mod_manager.h.
#include "mod_manager.h"

#include <algorithm>
#include <cctype>
#include <system_error>

#include "../../src/catalog_cache.h"
#include "../../src/netplay_mod_stream.h"
#include "../core/host_file.h"

namespace frontend {

namespace fs = std::filesystem;
using eod::mods::JobStatus;

namespace {
bool ends_with(const std::string &s, const char *suf) {
    const size_t n = std::char_traits<char>::length(suf);
    if (s.size() < n) return false;
    for (size_t i = 0; i < n; ++i)
        if (std::tolower((unsigned char)s[s.size() - n + i]) != suf[i]) return false;
    return true;
}
}  // namespace

eod::mods::Library &ModManager::lib() const { return lib_ ? *lib_ : eod::mods::global_library(); }
eod::mods::Worker &ModManager::worker() const { return worker_ ? *worker_ : eod::mods::global_worker(); }
bool ModManager::unfinished(const JobStatus &j) { return j.state == JobStatus::Queued || j.state == JobStatus::Running || j.state == JobStatus::Retrying; }

void ModManager::open(uint64_t now_ms) {
    refresh();
    if (library_open()) scan_import_folder();
    polled_ = false;
    poll(now_ms);
}

void ModManager::refresh() {
    installed_ = lib().list();
    received_.clear();
    if (mods_root_.empty()) return;
    for (const auto &e : netplay::mod_stream::list_library_mods(host_path(mods_root_)))
        received_.push_back({e.display_name, e.source_tag, host_path_utf8(e.path), e.size_bytes, e.is_streamed});
}

void ModManager::poll(uint64_t now_ms) {
    if (!library_open()) return;
    if (polled_ && now_ms - last_poll_ms_ < 250) return;
    polled_ = true;
    last_poll_ms_ = now_ms;
    std::vector<JobStatus> next = worker().snapshot();
    bool finished = false;
    for (const auto &j : next) {
        const auto old = std::find_if(jobs_.begin(), jobs_.end(), [&](const JobStatus &o) { return o.key == j.key; });
        if (j.state != JobStatus::Done || (old != jobs_.end() && old->state == JobStatus::Done)) continue;
        finished = true;
        // a package dropped in <root>/import/ moves to import/imported/ once installed (no re-hash next time)
        if (j.key.rfind("install:", 0) != 0 || mods_root_.empty()) continue;
        const fs::path pkg = host_path(j.key.substr(8));
        std::error_code ec;
        if (pkg.parent_path() != host_path(mods_root_) / "import") continue;
        fs::create_directories(pkg.parent_path() / "imported", ec);
        fs::rename(pkg, pkg.parent_path() / "imported" / pkg.filename(), ec);
    }
    jobs_ = std::move(next);
    if (finished) refresh_library();
}

void ModManager::scan_import_folder() {
    if (mods_root_.empty()) return;
    const fs::path dir = host_path(mods_root_) / "import";
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) { fs::create_directories(dir, ec); return; }
    std::vector<std::string> found;
    for (const auto &e : fs::directory_iterator(dir, ec)) {
        const std::string path = host_path_utf8(e.path());
        if (e.is_regular_file(ec) && (ends_with(path, ".eodmod") || ends_with(path, ".eodshare"))) found.push_back(path);
    }
    for (const auto &path : found) import_file(path);
}

std::string ModManager::import_file(const std::string &path) {
    if (ends_with(path, ".eodmod")) {
        if (!library_open()) return "Mods cannot be added right now";
        worker().install_file(host_path(path));
        polled_ = false;
        return "Adding " + host_path_utf8(host_path(path).filename());
    }
    if (!ends_with(path, ".eodshare")) return "Pick a .eodmod or .eodshare file";
    netplay::mod_stream::ImportResult res;
    std::string err;
    if (!netplay::mod_stream::import_share_bundle(host_path(path), host_path(mods_root_), "Local", res, err)) return "That file could not be used: " + err;
    std::error_code ec;
    fs::rename(host_path(path), host_path(path + ".imported"), ec);
    catalog_cache::global().refresh(mods_root_);
    refresh();
    return "Added " + (res.title.empty() ? host_path_utf8(host_path(path).filename()) : res.title);
}

std::string ModManager::title_of(const std::string &id) const {
    for (const auto &m : installed_) if (m.m.id == id && !m.m.title.empty()) return m.m.title;
    return id;
}

std::string ModManager::save_as_file(const std::string &id) {
    std::string err;
    const fs::path made = eod::mods::session_package(id, err);
    if (made.empty()) return "That mod could not be saved: " + err;
    const fs::path dir = host_path(mods_root_) / "export";
    std::error_code ec;
    fs::create_directories(dir, ec);
    std::string name;
    for (const char c : title_of(id)) name += std::isalnum((unsigned char)c) ? c : '_';
    fs::copy_file(made, dir / (name + ".eodmod"), fs::copy_options::overwrite_existing, ec);
    return ec ? "That mod could not be saved: " + ec.message() : "Saved as " + name + ".eodmod";
}

std::vector<std::pair<std::string, eod::mods::Kind>> ModManager::enabled_mods() const {
    std::vector<std::pair<std::string, eod::mods::Kind>> out;
    for (const auto &m : installed_) if (m.enabled) out.emplace_back(m.m.title, m.m.kind);
    return out;
}

void ModManager::set_enabled(const std::string &id, bool on) { lib().set_enabled(id, on); refresh_library(); }

bool ModManager::move(const std::string &id, int by) {
    const auto it = std::find_if(installed_.begin(), installed_.end(), [&](const Installed &m) { return m.m.id == id; });
    const int to = int(it - installed_.begin()) + by;
    if (it == installed_.end() || to < 0 || to >= int(installed_.size())) return false;
    lib().move(std::string(id), to);
    refresh_library();
    return true;
}

std::string ModManager::uninstall(const std::string &id) {
    worker().uninstall(id);
    polled_ = false;
    return "Removing " + title_of(id);
}

std::string ModManager::remove_received(const std::string &path) {
    std::string err;
    netplay::mod_stream::delete_library_mod(host_path(mods_root_), host_path(path), err);
    catalog_cache::global().refresh(mods_root_);
    refresh();
    return err.empty() ? "Deleted" : err;
}

std::string ModManager::clear_received() {
    std::string err;
    netplay::mod_stream::clear_streamed_mods(host_path(mods_root_), err);
    catalog_cache::global().refresh(mods_root_);
    refresh();
    return err.empty() ? "Deleted" : err;
}

bool ModManager::retry(const std::string &job) { polled_ = false; return worker().retry(job); }
void ModManager::cancel(const std::string &job) { worker().cancel(job); polled_ = false; }
void ModManager::cancel_all() { worker().cancel_all(); polled_ = false; }

}  // namespace frontend
