// mod_manager.cpp - see mod_manager.h.
#include "mod_manager.h"
#include <cctype>

#include <algorithm>
#include <cstdio>
#include <system_error>

#include "../../src/catalog_cache.h"
#include "../../src/netplay_mod_stream.h"
#include "../core/host_file.h"
#include "frontend.h"

namespace frontend {

namespace fs = std::filesystem;
using eod::mods::Kind;

const char *mod_section_label(ModSection s) {
    switch (s) {
    case ModSection::Installed: return "INSTALLED";
    case ModSection::Downloads: return "DOWNLOADS";
    case ModSection::FileShare: return "FILE SHARE";
    case ModSection::MadeByYou: return "MADE BY YOU";
    default: return "";
    }
}

const char *mod_filter_label(ModFilter f) {
    static const char *k[] = {"ALL", "TRACKS", "CARS", "SKINS", "MODES", "TEXTURES", "MUSIC"};
    return (int)f < (int)ModFilter::Count ? k[(int)f] : "";
}

bool mod_filter_matches(ModFilter f, Kind k) {
    switch (f) {
    case ModFilter::All: return true;
    case ModFilter::Tracks: return k == Kind::Track;
    case ModFilter::Cars: return k == Kind::Car;
    case ModFilter::Skins: return k == Kind::Skin;
    case ModFilter::Modes: return k == Kind::Mode || k == Kind::Gameplay;
    case ModFilter::Textures: return k == Kind::Texture || k == Kind::Interface;
    case ModFilter::Music: return k == Kind::Music || k == Kind::Audio;
    default: return false;
    }
}

const char *mod_kind_label(Kind k) {
    switch (k) {
    case Kind::Track: return "Track";
    case Kind::Car: return "Car";
    case Kind::Skin: return "Skin";
    case Kind::Mode: return "Game mode";
    case Kind::Gameplay: return "Gameplay";
    case Kind::Texture: return "Textures";
    case Kind::Music: return "Music";
    case Kind::Audio: return "Sounds";
    case Kind::Interface: return "Interface";
    }
    return "";
}

namespace {
std::string size_text(uint64_t bytes) {
    char b[32];
    if (bytes >= (1ull << 30)) std::snprintf(b, sizeof b, "%.1f GB", bytes / (double)(1ull << 30));
    else if (bytes >= (1ull << 20)) std::snprintf(b, sizeof b, "%.1f MB", bytes / (double)(1ull << 20));
    else std::snprintf(b, sizeof b, "%llu KB", (unsigned long long)((bytes + 1023) / 1024));
    return b;
}
std::string job_state(const eod::mods::JobStatus &j) {
    using S = eod::mods::JobStatus;
    switch (j.state) {
    case S::Queued: return "Queued";
    case S::Running: return j.key.rfind("uninstall:", 0) == 0 ? "Removing" : "Installing";
    case S::Retrying: return "Retrying in " + std::to_string((j.retry_in_ms + 999) / 1000) + "s";
    case S::Done: return "Done";
    case S::Failed: return "Failed";
    case S::Cancelled: return "Cancelled";
    }
    return "";
}
bool unfinished(const eod::mods::JobStatus &j) {
    using S = eod::mods::JobStatus;
    return j.state == S::Queued || j.state == S::Running || j.state == S::Retrying;
}
bool ends_with(const std::string &s, const char *suf) {
    const size_t n = std::char_traits<char>::length(suf);
    if (s.size() < n) return false;
    for (size_t i = 0; i < n; ++i)
        if (std::tolower((unsigned char)s[s.size() - n + i]) != suf[i]) return false;
    return true;
}
ModCard builtin(const char *title, const char *kind, const char *desc) {
    ModCard c;
    c.type = ModCard::Type::Builtin;
    c.key = title;
    c.title = title;
    c.kind = kind;
    c.author = "Built-in";
    c.description = desc;
    c.on = c.locked = true;
    return c;
}
}  // namespace

ModManager::ModManager() = default;

eod::mods::Library &ModManager::lib() const { return lib_ ? *lib_ : eod::mods::global_library(); }
eod::mods::Worker &ModManager::worker() const { return worker_ ? *worker_ : eod::mods::global_worker(); }
bool ModManager::library_open() const { return lib().is_open(); }

void ModManager::open(uint64_t now_ms) {
    details_ = false;
    confirm_ = {};
    toast_.clear();
    refresh();
    if (library_open()) scan_import_folder();
    polled_ = false;
    poll(now_ms);
}

void ModManager::refresh() {
    installed_ = lib().list();
    received_.clear();
    if (!mods_root_.empty()) {
        for (const auto &e : netplay::mod_stream::list_library_mods(host_path(mods_root_)))
            received_.push_back({e.display_name, e.source_tag, host_path_utf8(e.path), e.size_bytes, e.is_streamed});
    }
    dirty_ = true;
}

void ModManager::poll(uint64_t now_ms) {
    if (!library_open()) return;
    if (polled_ && now_ms - last_poll_ms_ < 250) return;
    polled_ = true;
    last_poll_ms_ = now_ms;
    std::vector<eod::mods::JobStatus> next = worker().snapshot();
    bool finished = false, changed = next.size() != jobs_.size();
    for (size_t i = 0; i < next.size(); ++i) {
        const eod::mods::JobStatus *old = nullptr;
        for (const auto &o : jobs_) if (o.key == next[i].key) old = &o;
        if (!old || old->state != next[i].state || old->progress != next[i].progress || old->retry_in_ms / 1000 != next[i].retry_in_ms / 1000)
            changed = true;
        if (next[i].state == eod::mods::JobStatus::Done && (!old || old->state != eod::mods::JobStatus::Done)) {
            finished = true;
            // a package dropped in <root>/import/ moves to import/imported/ once installed (no re-hash next time)
            const std::string key = next[i].key;
            if (key.rfind("install:", 0) == 0 && !mods_root_.empty()) {
                const fs::path pkg = host_path(key.substr(8));
                std::error_code ec;
                if (pkg.parent_path() == host_path(mods_root_) / "import") {
                    fs::create_directories(pkg.parent_path() / "imported", ec);
                    fs::rename(pkg, pkg.parent_path() / "imported" / pkg.filename(), ec);
                }
            }
        }
    }
    jobs_ = std::move(next);
    if (finished) installed_ = lib().list();
    if (changed || finished) dirty_ = true;
}

void ModManager::scan_import_folder() {
    if (mods_root_.empty()) return;
    const fs::path dir = host_path(mods_root_) / "import";
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) { fs::create_directories(dir, ec); return; }
    for (const auto &e : fs::directory_iterator(dir, ec)) {
        if (!e.is_regular_file(ec)) continue;
        const std::string name = e.path().filename().string();
        if (ends_with(name, ".eodmod") || ends_with(name, ".eodshare")) import_file(host_path_utf8(e.path()));
    }
}

void ModManager::import_file(const std::string &path) {
    if (ends_with(path, ".eodmod")) {
        if (!library_open()) { toast_ = "Mods unavailable in this mode"; return; }
        worker().install_file(host_path(path));
        toast_ = "Installing " + host_path(path).filename().string();
        polled_ = false;
    } else if (ends_with(path, ".eodshare")) {
        netplay::mod_stream::ImportResult res;
        std::string err;
        if (netplay::mod_stream::import_share_bundle(host_path(path), host_path(mods_root_), "Local", res, err)) {
            toast_ = "Imported " + (res.title.empty() ? host_path(path).filename().string() : res.title);
            std::error_code ec;
            fs::rename(host_path(path), host_path(path + ".imported"), ec);
            catalog_cache::global().refresh(mods_root_);
            refresh();
        } else {
            toast_ = "Import failed: " + err;
        }
    } else {
        toast_ = "Pick a .eodmod or .eodshare file";
    }
    dirty_ = true;
}

std::vector<std::pair<std::string, Kind>> ModManager::enabled_mods() const {
    std::vector<std::pair<std::string, Kind>> out;
    for (const auto &m : installed_)
        if (m.enabled) out.emplace_back(m.m.title, m.m.kind);
    return out;
}

void ModManager::set_section(ModSection s) {
    if (s == section_) return;
    section_ = s;
    details_ = false;
    confirm_ = {};
    if (s == ModSection::FileShare && library_open()) scan_import_folder();
    dirty_ = true;
}

void ModManager::set_filter(ModFilter f) {
    filter_ = f;
    dirty_ = true;
}

const std::vector<ModCard> &ModManager::cards() {
    if (dirty_) rebuild();
    return cards_;
}

void ModManager::rebuild() {
    dirty_ = false;
    // focus follows its card (by key) across filter changes and list refreshes within a section
    std::string keep_key;
    ModCard::Type keep_type = ModCard::Type::Info;
    const int f0 = focus_[(int)section_];
    if (built_section_ == section_ && f0 >= 0 && f0 < (int)cards_.size()) {
        keep_key = cards_[f0].key;
        keep_type = cards_[f0].type;
    }
    built_section_ = section_;
    cards_.clear();
    const bool open = library_open();
    auto info = [&](const std::string &title, const std::string &desc) {
        ModCard c;
        c.type = ModCard::Type::Info;
        c.title = title;
        c.description = desc;
        c.focusable = false;
        c.wide = true;
        cards_.push_back(c);
    };
    auto mod_card = [&](const eod::mods::Library::Installed &m) {
        ModCard c;
        c.type = ModCard::Type::Mod;
        c.key = m.m.id;
        c.title = m.m.title.empty() ? m.m.id : m.m.title;
        c.kind = mod_kind_label(m.m.kind);
        c.author = m.m.author;
        c.version = "v" + std::to_string(m.m.version);
        uint64_t bytes = 0;
        for (const auto &f : m.m.files) bytes += f.size;
        c.size = size_text(bytes);
        c.files = m.m.files.size();
        c.description = m.m.description;
        c.on = m.enabled;
        c.conflict = !m.conflicts_with.empty();
        for (const std::string &id : m.conflicts_with) {
            std::string t = id;
            for (const auto &o : installed_) if (o.m.id == id && !o.m.title.empty()) t = o.m.title;
            c.conflicts.push_back(t);
        }
        for (const std::string &id : m.m.depends) {
            std::string t = id + " (missing)";
            for (const auto &o : installed_) if (o.m.id == id) t = o.m.title.empty() ? id : o.m.title;
            c.depends.push_back(t);
        }
        if (m.m.has_preview) c.preview = host_path_utf8(m.dir / "preview.png");
        else if (m.m.kind == eod::mods::Kind::Track)
            for (const auto &f : m.m.files) {
                std::string up = f.path;
                for (char &ch : up) ch = (char)std::toupper((unsigned char)ch);
                if (up.rfind("DATA/TRACKS/", 0) == 0 && up.size() > 16 && up.compare(up.size() - 4, 4, ".TRK") == 0) {
                    c.retail_track = f.path.substr(12, f.path.size() - 16);
                    break;
                }
            }
        return c;
    };
    switch (section_) {
    case ModSection::Installed: {
        if (online_) info("Online game: the host's mods are in use", "Online, the host decides gameplay mods; they are checked when you join. Custom Music stays local.");
        ModCard t;
        t.type = ModCard::Type::UseLocal;
        t.title = "Use mods in local games";
        t.on = open && lib().use_local();
        t.focusable = open;
        t.wide = true;
        t.description = "Solo, Split-Screen and Career use your enabled mods. Online games always use the host's mods.";
        cards_.push_back(t);
        t.type = ModCard::Type::AllowGameplay;
        t.title = "Allow gameplay mods";
        t.on = open && lib().allow_gameplay();
        t.description = "Off: only cosmetic mods (skins, textures, music, sounds) load in local games.";
        cards_.push_back(t);
        if (!open) info("Mods unavailable in this mode", "The mod library is closed in this mode (automated tests or native-only runs).");
        if (filter_ == ModFilter::All || filter_ == ModFilter::Cars) {
            cards_.push_back(builtin("The Phantom", "Car", "Bonus muscle car available in Solo, Split-Screen, and Online matches."));
            cards_.push_back(builtin("NASCAR Cup Car", "Car", "Bonus stock car with custom wheels and engine audio."));
        }
        if (music_ && (filter_ == ModFilter::All || filter_ == ModFilter::Music)) {
            ModCard m;
            m.type = ModCard::Type::Music;
            m.key = "music";
            m.title = "Custom Music";
            m.kind = "Music";
            m.author = "Your songs";
            m.state = music_summary_;
            m.description = "Your own songs, played with the game's original music in menus and races. Pick which ones are on.";
            m.on = true;
            cards_.push_back(m);
        }
        for (const auto &m : installed_)
            if (mod_filter_matches(filter_, m.m.kind)) cards_.push_back(mod_card(m));
        break;
    }
    case ModSection::Downloads: {
        if (!open) { info("Mods unavailable in this mode", "The mod library is closed in this mode."); break; }
        int live = 0;
        for (const auto &j : jobs_) {
            ModCard c;
            c.type = ModCard::Type::Job;
            c.key = j.key;
            c.title = j.title.empty() ? j.key : j.title;
            c.state = job_state(j);
            c.progress = j.state == eod::mods::JobStatus::Done ? 1.0f : j.progress;
            c.retry_in_s = j.state == eod::mods::JobStatus::Retrying ? (j.retry_in_ms + 999) / 1000 : -1;
            c.conflict = j.state == eod::mods::JobStatus::Failed;
            c.description = j.error.empty() ? c.state : j.error;
            c.wide = true;
            live += unfinished(j);
            cards_.push_back(c);
        }
        if (jobs_.empty()) info("Nothing downloading", "Mods you install or receive appear here while they install.");
        if (live > 0) {
            ModCard c;
            c.type = ModCard::Type::CancelAll;
            c.title = "Cancel all";
            c.state = std::to_string(live) + " active";
            c.description = "Stops every queued or running install.";
            c.wide = true;
            cards_.push_back(c);
        }
        break;
    }
    case ModSection::FileShare: {
        ModCard c;
        c.wide = true;
        c.type = ModCard::Type::Import;
        c.title = "Import file";
        c.description = "Pick a .eodmod or .eodshare file, or drop files in " + (mods_root_.empty() ? std::string("mods") : mods_root_) +
                        "/import (checked each time this page opens).";
        c.focusable = open;
        cards_.push_back(c);
        c.type = ModCard::Type::Export;
        c.title = "Export to file";
        c.description = "Saves your selected custom map, mode and cars as a .eodshare file to send to friends.";
        c.focusable = true;
        cards_.push_back(c);
        size_t streamed = 0;
        for (const auto &r : received_) {
            ModCard e;
            e.type = ModCard::Type::Received;
            e.wide = true;
            e.key = r.path;
            e.title = r.name;
            e.state = r.tag;
            e.size = size_text(r.size);
            e.description = "Saved in " + r.path + ". Press A to delete.";
            streamed += r.streamed;
            cards_.push_back(e);
        }
        if (received_.empty()) info("Nothing received yet", "Custom maps, cars and modes from online lobbies are saved here.");
        if (streamed > 0) {
            ModCard e;
            e.type = ModCard::Type::ClearReceived;
            e.wide = true;
            e.title = "Clear all received";
            e.state = std::to_string(streamed) + " from lobbies";
            e.description = "Deletes everything downloaded from online lobbies. Your own files stay.";
            cards_.push_back(e);
        }
        break;
    }
    case ModSection::MadeByYou: {
        if (!open) { info("Mods unavailable in this mode", "The mod library is closed in this mode."); break; }
        for (const auto &m : installed_)
            if (!local_author_.empty() && m.m.author == local_author_ && mod_filter_matches(filter_, m.m.kind))
                cards_.push_back(mod_card(m));
        if (cards_.empty())
            info("Nothing made by you yet", "Mods you build in the World Editor and mods signed with your player name show up here.");
        break;
    }
    default: break;
    }
    if (!keep_key.empty() || keep_type != ModCard::Type::Info)
        for (int i = 0; i < (int)cards_.size(); ++i)
            if (cards_[i].type == keep_type && cards_[i].key == keep_key) { focus_[(int)section_] = i; break; }
    clamp_focus();
}

void ModManager::clamp_focus() {
    int &f = focus_[(int)section_];
    const int n = (int)cards_.size();
    if (n == 0) { f = 0; return; }
    f = std::clamp(f, 0, n - 1);
    if (cards_[f].focusable) return;
    for (int d = 1; d < n; ++d) {
        if (f + d < n && cards_[f + d].focusable) { f += d; return; }
        if (f - d >= 0 && cards_[f - d].focusable) { f -= d; return; }
    }
}

void ModManager::set_focus(int i) {
    cards();
    if (i >= 0 && i < (int)cards_.size() && cards_[i].focusable) focus_[(int)section_] = i;
}

const ModCard *ModManager::focused() {
    const auto &c = cards();
    const int f = focus();
    return f >= 0 && f < (int)c.size() && c[f].focusable ? &c[f] : nullptr;
}

// Grid: wide cards take a whole row; other cards fill rows of kColumns.
void ModManager::move_focus(int dx, int dy) {
    const auto &c = cards();
    const int n = (int)c.size();
    if (n == 0) return;
    std::vector<int> row(n), col(n);
    int r = 0, k = 0;
    for (int i = 0; i < n; ++i) {
        if (c[i].wide) { if (k) { ++r; k = 0; } row[i] = r; col[i] = 0; ++r; continue; }
        row[i] = r; col[i] = k;
        if (++k == kColumns) { ++r; k = 0; }
    }
    int &f = focus_[(int)section_];
    if (dx) {
        for (int i = f + dx; i >= 0 && i < n && row[i] == row[f]; i += dx)
            if (c[i].focusable) { f = i; return; }
        return;
    }
    if (!dy) return;
    for (int target = row[f] + dy; target >= 0 && target <= row[n - 1]; target += dy) {
        int best = -1;
        for (int i = 0; i < n; ++i)
            if (row[i] == target && c[i].focusable && (best < 0 || std::abs(col[i] - col[f]) < std::abs(col[best] - col[f]))) best = i;
        if (best >= 0) { f = best; return; }
    }
}

std::vector<std::string> ModManager::details_actions() {
    const ModCard *c = focused();
    std::vector<std::string> a;
    if (!c) return a;
    if (c->type == ModCard::Type::Mod) {
        a = {c->on ? "TURN OFF" : "TURN ON", "MOVE UP", "MOVE DOWN", "UNINSTALL"};
    } else if (c->type == ModCard::Type::Job) {
        a = {"RETRY", "CANCEL"};
    } else if (c->type == ModCard::Type::Received) {
        a = {"DELETE"};
    }
    a.push_back("CLOSE");
    return a;
}

void ModManager::ask(ModConfirm::What w, const std::string &key, const std::string &title, const std::string &msg) {
    confirm_ = {w, key, title, msg, 0};
}

void ModManager::move_in_order(std::string id, int dir, Effects &fx) {
    int idx = -1;
    for (size_t i = 0; i < installed_.size(); ++i) if (installed_[i].m.id == id) idx = (int)i;
    const int to = idx + dir;
    if (idx < 0 || to < 0 || to >= (int)installed_.size()) { fx.sound = Sound::Error; return; }
    lib().move(id, to);
    installed_ = lib().list();
    fx.remount_mods = true;
    fx.sound = Sound::Move;
    dirty_ = true;
    // focus follows the moved card
    const auto &c = cards();
    for (size_t i = 0; i < c.size(); ++i) if (c[i].type == ModCard::Type::Mod && c[i].key == id) focus_[(int)section_] = (int)i;
}

void ModManager::run_confirm(Effects &fx) {
    const ModConfirm c = confirm_;
    confirm_ = {};
    std::string err;
    switch (c.what) {
    case ModConfirm::What::Uninstall:
        worker().uninstall(c.key);
        toast_ = "Removing " + c.title;
        polled_ = false;
        fx.remount_mods = true;
        break;
    case ModConfirm::What::Delete:
        netplay::mod_stream::delete_library_mod(host_path(mods_root_), host_path(c.key), err);
        catalog_cache::global().refresh(mods_root_);
        toast_ = err.empty() ? "Deleted " + c.title : err;
        refresh();
        break;
    case ModConfirm::What::ClearAll:
        netplay::mod_stream::clear_streamed_mods(host_path(mods_root_), err);
        catalog_cache::global().refresh(mods_root_);
        toast_ = err.empty() ? "Cleared everything received from lobbies" : err;
        refresh();
        break;
    case ModConfirm::What::CancelAll:
        worker().cancel_all();
        polled_ = false;
        toast_ = "Cancelled all installs";
        break;
    default: break;
    }
    details_ = false;
    fx.sound = Sound::Select;
}

void ModManager::activate(const ModCard &c, Effects &fx, Outcome &out) {
    fx.sound = Sound::Select;
    switch (c.type) {
    case ModCard::Type::UseLocal:
        lib().set_use_local(!lib().use_local());
        fx.remount_mods = true;
        dirty_ = true;
        break;
    case ModCard::Type::AllowGameplay:
        lib().set_allow_gameplay(!lib().allow_gameplay());
        fx.remount_mods = true;
        dirty_ = true;
        break;
    case ModCard::Type::Builtin:
        toast_ = "Built-in content is always on";
        fx.sound = Sound::Error;
        break;
    case ModCard::Type::Music: out = Outcome::OpenMusic; break;
    case ModCard::Type::Mod:
        lib().set_enabled(c.key, !c.on);
        installed_ = lib().list();
        fx.remount_mods = true;
        dirty_ = true;
        break;
    case ModCard::Type::Job:
        details_ = true;
        details_sel_ = 0;
        break;
    case ModCard::Type::CancelAll: ask(ModConfirm::What::CancelAll, "", "Cancel all", "Stop every queued and running install?"); break;
    case ModCard::Type::Import: out = Outcome::PickFile; break;
    case ModCard::Type::Export: out = Outcome::Export; break;
    case ModCard::Type::Received: ask(ModConfirm::What::Delete, c.key, c.title, "Delete " + c.title + " from this PC?"); break;
    case ModCard::Type::ClearReceived:
        ask(ModConfirm::What::ClearAll, "", "Clear all received", "Delete everything downloaded from online lobbies?");
        break;
    default: fx.sound = Sound::Error; break;
    }
}

ModManager::Outcome ModManager::update(const Input &in, Effects &fx) {
    Outcome out = Outcome::None;
    if (in.dx || in.dy || in.accept || in.back) toast_.clear();
    // confirm dialog: A runs the focused choice, B keeps, left/right/up/down switch Keep <-> action
    if (confirm_.what != ModConfirm::What::None) {
        if (in.back) { confirm_ = {}; fx.sound = Sound::Back; return out; }
        if (in.dx || in.dy) { confirm_.choice ^= 1; fx.sound = Sound::Move; }
        if (in.accept) {
            if (confirm_.choice == 1) run_confirm(fx);
            else { confirm_ = {}; fx.sound = Sound::Back; }
        }
        return out;
    }
    // details pane: up/down picks an action, A runs it, B/X closes (focus stays on the card)
    if (details_) {
        const ModCard *c = focused();
        const auto actions = details_actions();
        if (in.back || in.details || !c) { details_ = false; fx.sound = Sound::Back; return out; }
        if (in.dy) { details_sel_ = std::clamp(details_sel_ + in.dy, 0, (int)actions.size() - 1); fx.sound = Sound::Move; }
        if (in.move && c->type == ModCard::Type::Mod) move_in_order(c->key, in.move, fx);
        if (in.accept) {
            const std::string a = actions[std::clamp(details_sel_, 0, (int)actions.size() - 1)];
            const ModCard card = *c;
            if (a == "CLOSE") { details_ = false; fx.sound = Sound::Back; }
            else if (a == "TURN ON" || a == "TURN OFF") activate(card, fx, out);
            else if (a == "MOVE UP") move_in_order(card.key, -1, fx);
            else if (a == "MOVE DOWN") move_in_order(card.key, +1, fx);
            else if (a == "UNINSTALL") ask(ModConfirm::What::Uninstall, card.key, card.title, "Uninstall " + card.title + "?");
            else if (a == "DELETE") ask(ModConfirm::What::Delete, card.key, card.title, "Delete " + card.title + " from this PC?");
            else if (a == "RETRY") { fx.sound = worker().retry(card.key) ? Sound::Select : Sound::Error; polled_ = false; }
            else if (a == "CANCEL") { worker().cancel(card.key); polled_ = false; fx.sound = Sound::Select; }
        }
        return out;
    }
    if (in.reset) {  // Y: next filter chip
        set_filter((ModFilter)(((int)filter_ + 1) % (int)ModFilter::Count));
        fx.sound = Sound::Tab;
        return out;
    }
    if (in.dx || in.dy) { move_focus(in.dx, in.dy); fx.sound = Sound::Move; }
    if (in.page) { for (int i = 0; i < 3; ++i) move_focus(0, in.page); fx.sound = Sound::Move; }
    const ModCard *c = focused();
    if (!c) return out;
    if (in.move) {
        if (c->type == ModCard::Type::Mod) move_in_order(c->key, in.move, fx);
        else fx.sound = Sound::Error;
    }
    if (in.details) {
        if (c->type == ModCard::Type::Mod || c->type == ModCard::Type::Job || c->type == ModCard::Type::Received ||
            c->type == ModCard::Type::Builtin || c->type == ModCard::Type::Music) {
            details_ = true;
            details_sel_ = 0;
            fx.sound = Sound::Select;
        }
    }
    if (in.accept) {
        const ModCard card = *c;
        activate(card, fx, out);
    }
    return out;
}

}  // namespace frontend
