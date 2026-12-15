// mod_manager.h - the MODS tab model: INSTALLED | DOWNLOADS | SHARED WITH ME | MY MODS (L2/R2), filter chips (Y),
// a 3-column tile grid with wide rows, a details pane (X) and confirm dialogs. No ImGui, no OS dialogs: the Menu
// (frontend.h) routes input here and applies the outcome; frontend_draw.cpp draws cards().
// Data: eod::mods::Library (installed mods, load order, toggles) and Worker::snapshot() (jobs, polled <= 4x/s),
// plus the online File Share library (src/netplay_mod_stream.h). Every disk read happens in refresh()/open()/a
// player action, never per frame; cards() is rebuilt only when its inputs change.
// Invariants: focus never rests on a non-focusable card; focus is remembered per section and survives details,
// confirms and filter changes (clamped); a confirm dialog opens on "Keep" (choice 0); built-ins are locked.
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "../mods/mod_library.h"
#include "../mods/mod_worker.h"

namespace frontend {

struct Input;
struct Effects;

enum class ModSection : uint8_t { Installed, Downloads, FileShare, MadeByYou, Count };
enum class ModFilter : uint8_t { All, Tracks, Cars, Skins, Modes, Textures, Music, Count };
const char *mod_section_label(ModSection s);  // "INSTALLED", ...
const char *mod_filter_label(ModFilter f);    // "ALL", "TRACKS", ...
bool mod_filter_matches(ModFilter f, eod::mods::Kind k);
const char *mod_kind_label(eod::mods::Kind k);  // "Track", "Car", ...

struct ModCard {
    enum class Type : uint8_t {
        UseLocal, AllowGameplay,     // INSTALLED setting rows (wide)
        Mod, Builtin, Music,         // tiles
        Job, CancelAll,              // DOWNLOADS (wide)
        Import, Export, Received, ClearReceived,  // SHARED WITH ME (wide)
        Info                         // a message row (not focusable)
    };
    Type type = Type::Info;
    std::string key;                 // mod id / job key / received file path
    std::string title, kind, author, version, size, state, description;
    std::string preview;             // the mod's own preview.png path; "" = none
    std::string retail_track;        // Track mods with no preview.png: the retail track they replace
                                     // (DATA/TRACKS/<NAME>.TRK), shown with that track's own loading-screen art
    bool on = false, locked = false, conflict = false, focusable = true, wide = false;
    float progress = -1;             // jobs: 0..1
    int retry_in_s = -1;
    size_t files = 0;
    std::vector<std::string> conflicts, depends;
};

struct ModConfirm {
    enum class What : uint8_t { None, Uninstall, Delete, ClearAll, CancelAll } what = What::None;
    std::string key, title, message;
    int choice = 0;  // 0 = Keep (default), 1 = the destructive action
};

class ModManager {
public:
    // Outcomes the Menu acts on (UI routing that needs Menu state).
    enum class Outcome { None, OpenMusic, Export, PickFile };

    ModManager();
    // Tests (and tools) bind their own library/worker; default = eod::mods::global_library()/global_worker().
    void bind(eod::mods::Library *lib, eod::mods::Worker *worker) { lib_ = lib; worker_ = worker; }
    void set_mods_root(const std::string &root) { mods_root_ = root; }
    void set_local_author(const std::string &a) { local_author_ = a; }
    void set_online(bool on) { if (on != online_) { online_ = on; dirty_ = true; } }  // a session is connected
    void set_music(bool available, const std::string &summary) {
        if (available == music_ && summary == music_summary_) return;
        music_ = available;
        music_summary_ = summary;
        dirty_ = true;
    }

    // The tab opened: refresh the library list, the File Share list and the job snapshot; scan <root>/import/.
    void open(uint64_t now_ms);
    void refresh();                   // library + File Share lists (disk)
    void refresh_library() { installed_ = lib().list(); dirty_ = true; }  // in-memory copy, no disk
    void poll(uint64_t now_ms);       // worker snapshot, at most every 250 ms; refreshes when a job finished
    bool library_open() const;

    // One frame of input for the Mods tab (the music sub-list is handled by the Menu's rows).
    Outcome update(const Input &in, Effects &fx);

    ModSection section() const { return section_; }
    void set_section(ModSection s);
    ModFilter filter() const { return filter_; }
    void set_filter(ModFilter f);
    const std::vector<ModCard> &cards();
    int focus() { cards(); return focus_[(int)section_]; }  // after a pending rebuild
    void set_focus(int i);            // mouse hover/click; ignored on non-focusable cards
    const ModCard *focused();
    bool details_open() const { return details_; }
    int details_choice() const { return details_sel_; }
    std::vector<std::string> details_actions();  // for the focused card ("UNINSTALL", "MOVE UP", ...)
    const ModConfirm &confirm() const { return confirm_; }
    void set_confirm_choice(int c) { if (confirm_.what != ModConfirm::What::None) confirm_.choice = c ? 1 : 0; }
    const std::string &toast() const { return toast_; }
    void import_file(const std::string &path);   // .eodmod -> worker install, .eodshare -> File Share import
    // Enabled installed mods (for the car browser): title + kind.
    std::vector<std::pair<std::string, eod::mods::Kind>> enabled_mods() const;
    // Grid geometry used by navigation and the view.
    static constexpr int kColumns = 1;  // a list (cards fill rows of kColumns)

private:
    eod::mods::Library &lib() const;
    eod::mods::Worker &worker() const;
    void rebuild();
    void move_focus(int dx, int dy);
    void clamp_focus();
    void scan_import_folder();
    void activate(const ModCard &c, Effects &fx, Outcome &out);
    void run_confirm(Effects &fx);
    void ask(ModConfirm::What w, const std::string &key, const std::string &title, const std::string &msg);
    void move_in_order(std::string id, int dir, Effects &fx);  // id by value: cards() rebuilds

    eod::mods::Library *lib_ = nullptr;
    eod::mods::Worker *worker_ = nullptr;
    std::string mods_root_, local_author_, music_summary_;
    bool music_ = false, online_ = false;
    ModSection section_ = ModSection::Installed;
    ModFilter filter_ = ModFilter::All;
    std::array<int, (int)ModSection::Count> focus_{};
    bool details_ = false;
    int details_sel_ = 0;
    ModConfirm confirm_;
    std::string toast_;
    std::vector<eod::mods::Library::Installed> installed_;
    std::vector<eod::mods::JobStatus> jobs_;
    struct Received { std::string name, tag, path; uint64_t size = 0; bool streamed = false; };
    std::vector<Received> received_;
    std::vector<ModCard> cards_;
    bool dirty_ = true;
    ModSection built_section_ = ModSection::Count;  // section cards_ was built for
    uint64_t last_poll_ms_ = 0;
    bool polled_ = false;
};

}  // namespace frontend
