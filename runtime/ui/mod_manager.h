// mod_manager.h - what the menus do with mods outside the Workshop: the order they load in, bringing files in and
// out, installs that are running, and what came from online lobbies. No drawing: Mod settings (menu_screens.cpp) shows it.
// Every disk read happens in open()/refresh()/a player action, never per frame.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "../mods/mod_library.h"
#include "../mods/mod_worker.h"

namespace frontend {

class ModManager {
  public:
    using Installed = eod::mods::Library::Installed;
    struct Received { std::string name, tag, path; uint64_t size = 0; bool streamed = false; };  // streamed: from a lobby

    // Tests bind their own library and worker; the default is the game's.
    void bind(eod::mods::Library *lib, eod::mods::Worker *worker) { lib_ = lib; worker_ = worker; }
    void set_mods_root(const std::string &root) { mods_root_ = root; }
    const std::string &mods_root() const { return mods_root_; }
    eod::mods::Library &lib() const;
    bool library_open() const { return lib().is_open(); }

    void open(uint64_t now_ms);    // the page opened: read the lists and take in what lies in <root>/import
    void poll(uint64_t now_ms);    // running installs, at most every 250 ms
    void refresh();                // both lists, from disk
    void refresh_library() { installed_ = lib().list(); }  // from memory

    const std::vector<Installed> &installed() const { return installed_; }  // loaded in this order: the last one wins
    const std::vector<Received> &received() const { return received_; }
    const std::vector<eod::mods::JobStatus> &jobs() const { return jobs_; }
    static bool unfinished(const eod::mods::JobStatus &j);
    std::vector<std::pair<std::string, eod::mods::Kind>> enabled_mods() const;  // title, kind

    // Each returns the sentence to show the player.
    std::string import_file(const std::string &path);  // .eodmod installs, .eodshare joins the received files
    std::string save_as_file(const std::string &id);   // into <root>/export
    std::string uninstall(const std::string &id);
    std::string remove_received(const std::string &path);
    std::string clear_received();
    void set_enabled(const std::string &id, bool on);
    bool move(const std::string &id, int by);          // +1: wins over one more
    bool retry(const std::string &job);
    void cancel(const std::string &job);
    void cancel_all();

  private:
    eod::mods::Worker &worker() const;
    void scan_import_folder();
    std::string title_of(const std::string &id) const;

    eod::mods::Library *lib_ = nullptr;
    eod::mods::Worker *worker_ = nullptr;
    std::string mods_root_;
    std::vector<Installed> installed_;
    std::vector<eod::mods::JobStatus> jobs_;
    std::vector<Received> received_;
    uint64_t last_poll_ms_ = 0;
    bool polled_ = false;
};

}  // namespace frontend
