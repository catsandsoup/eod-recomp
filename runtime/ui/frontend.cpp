// frontend.cpp - the front end's model (see frontend.h).
#include "../core/host_file.h"
#include "frontend.h"
#include "frontend_online.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_set>

#include "../app/game_frontend.h"
#include "results_screen.h"
#include "../../src/added_car_files.h"
#include "../../src/battle_layout.h"
#include "../../src/match_rules.h"
#include "../platform/keyboard_input.h"
#include "../../src/catalog_cache.h"
#include "../../src/detail_fov_policy.h"
#include "../../src/mutator_presets.h"
#include "../../src/netplay_mod_stream.h"

namespace fs = std::filesystem;

namespace frontend {

const char *tab_name(Tab t) {
    switch (t) {
    case Tab::Play: return "PLAY";
    case Tab::Mods: return "MODS";
    case Tab::Cheats: return "CHEATS";
    case Tab::Graphics: return "GRAPHICS";
    case Tab::Inputs: return "INPUTS";
    case Tab::Settings: return "SETTINGS";
    default: return "";
    }
}

int Repeater::step(int held, uint64_t now) {
    if (!held) { last_ = 0; next_ = 0; return 0; }
    if (held != last_) { last_ = held; next_ = now + 350; return held; }
    if (now >= next_) { next_ = now + 100; return held; }
    return 0;
}

uint8_t shape_axis(uint8_t v, int inner, int outer, int curve) {
    if (inner <= 0 && outer >= 100 && curve == 100) return v;  // the default: unchanged
    float f = ((int)v - 128) / (v < 128 ? 128.0f : 127.0f);
    float m = std::fabs(f);
    float lo = std::clamp(inner, 0, 90) / 100.0f, hi = std::clamp(outer / 100.0f, lo + 0.05f, 1.0f);
    if (m <= lo) return 128;
    m = std::min(1.0f, (m - lo) / (hi - lo));
    m = std::pow(m, std::clamp(curve, 50, 300) / 100.0f);
    int out = (int)std::lround(128 + (f < 0 ? -m * 128 : m * 127));
    return (uint8_t)std::clamp(out, 0, 255);
}

uint8_t shape_trigger(uint8_t v, int dz, int curve) {
    if (dz <= 0 && curve == 100) return v;
    const float lo = std::clamp(dz, 0, 90) / 100.0f;
    float m = v / 255.0f;
    if (m <= lo) return 0;
    m = std::pow((m - lo) / (1.0f - lo), std::clamp(curve, 50, 300) / 100.0f);
    return (uint8_t)std::clamp((int)std::lround(m * 255), 0, 255);
}

namespace {
std::string upper(std::string s);
std::unordered_set<const Menu *> &new_career_confirms() {
    static std::unordered_set<const Menu *> s;
    return s;
}
bool is_new_career_confirm(const Menu *m) { return new_career_confirms().count(m) != 0; }
void set_new_career_confirm(const Menu *m, bool on) {
    if (on) new_career_confirms().insert(m);
    else new_career_confirms().erase(m);
}
bool lookup_car_entry(const game_frontend::Network *net, const std::string &model, int &out_paints, uint32_t &out_base_veh, std::vector<uint32_t> *out_numbers = nullptr) {
    out_paints = 1;
    out_base_veh = 0;
    const std::string want = upper(model);
    std::vector<game_frontend::CarEntry> cars;
    bool live = false;  // the game's own list is complete: nothing to add
    if (net) { const auto snap = net->snapshot(); cars = snap.car_catalog; live = snap.catalog_ready; }
    if (cars.empty()) {
        cars = {
            {"Algar", "COMPACT", 0, 1, 4, false, false},
            {"Gladiator", "MIDSIZE", 1, 10, 6, false, false},
            {"Outlaw", "MUSCLE", 2, 107, 5, false, false},
            {"Bus", "SPECIAL", 3, 505, 2, false, false},
            {"Trailer", "TRAILERS", 3, 400, 1, true, false},
            {"Phantom", "MODDED", 2, 775, 2, false, true},
            {"Cup Car", "MODDED", 4, 777, 3, false, true},
        };
    } else if (!live) {
        auto has_model = [&](const std::string &name) {
            const std::string u = upper(name);
            for (const auto &e : cars) if (upper(e.model) == u) return true;
            return false;
        };
        if (!has_model("Phantom")) cars.push_back({"Phantom", "MODDED", 2, 775, 2, false, true});
        if (!has_model("Cup Car")) cars.push_back({"Cup Car", "MODDED", 4, 777, 3, false, true});
    }
    for (const auto &c : cars) {
        if (upper(c.model) == want) {
            out_paints = std::max(1, c.paint_count);
            out_base_veh = c.vehicle_num;
            if (out_numbers) *out_numbers = c.numbers;
            return true;
        }
    }
    return false;
}
uint32_t paint_number(const std::vector<uint32_t> &numbers, uint32_t base, int paint) {
    return size_t(paint) < numbers.size() ? numbers[size_t(paint)] : base + uint32_t(paint);
}
constexpr const char *kDefaultCars[4] = {"Gladiator", "Outlaw", "Bulldog", "Bus"};
}  // namespace

// ------------------------------------------------------------------ menu
Menu::Menu(Config &cfg) : cfg_(cfg) {
    set_new_career_confirm(this, false);
    for (int i = 0; i < 4; ++i) {
        split_seats_[i].active = (i < split_players_);
        split_seats_[i].pad_port = i;
        split_seats_[i].car_model = kDefaultCars[i];
        split_seats_[i].paint = i;
    }
    sync_draft_from_preset(mutator::PRESET_STANDARD);
}
Menu::~Menu() { set_new_career_confirm(this, false); }

void Menu::set_session_kind(game_frontend::SessionKind k) {
    set_new_career_confirm(this, false);
    session_kind_ = k;
    sub_screen_ = chooser_back_ = SubScreen::None;
    sel_[(int)Tab::Play] = 0;
    scroll_[(int)Tab::Play] = 0;
}

void Menu::set_sub_screen(SubScreen s) {
    if (s == SubScreen::None) leave_chooser(); else sub_screen_ = s;
    browser_cat_ = 0;
    browser_sel_ = browser_row_ = 0;
    if (s == SubScreen::RulesDrawer) {
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
    }
}

void Menu::set_home_selected(int idx) {
    home_sel_ = std::clamp(idx, 0, 5);
}

void Menu::set_multi_selected(int idx) {
    multi_sel_ = std::clamp(idx, 0, 2);
}

void Menu::activate_home_card(int idx, Effects &fx) {
    fx.sound = Sound::Select;
    switch (std::clamp(idx, 0, 5)) {
    case 5: open_dares(); break;
    case 0: // CONTINUE CAREER
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Career;
        sub_screen_ = SubScreen::None;
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
        break;
    case 1: // MULTIPLAYER -> 3-card Multiplayer Hub
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::MultiplayerHub;
        multi_sel_ = 0;
        break;
    case 2: // QUICK RACE -> Solo / Split-Screen / Custom Events
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Solo;
        sub_screen_ = SubScreen::None;
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
        break;
    case 3: // TRACK EDITOR
        fx.open_editor = true;
        break;
    case 4: // SETTINGS & GRAPHICS
        set_tab(Tab::Graphics);
        break;
    }
}

void Menu::activate_multi_card(int idx, Effects &fx) {
    fx.sound = Sound::Select;
    tab_ = Tab::Play;
    session_kind_ = game_frontend::SessionKind::Online;
    sub_screen_ = SubScreen::None;
    scroll_[(int)Tab::Play] = 0;
    const auto &r = rows_for(Tab::Play);
    auto focus_id = [&](const char *id) -> bool {
        for (size_t i = 0; i < r.size(); ++i) {
            if (r[i].id == id) { sel_[(int)Tab::Play] = (int)i; return true; }
        }
        return false;
    };
    auto focus_prefix = [&](const char *prefix) -> bool {
        const size_t len = std::char_traits<char>::length(prefix);
        for (size_t i = 0; i < r.size(); ++i) {
            if (r[i].id.compare(0, len, prefix) == 0) { sel_[(int)Tab::Play] = (int)i; return true; }
        }
        return false;
    };
    switch (std::clamp(idx, 0, 2)) {
    case 0: // QUICK MATCH: ready to join open LAN/Crew room or Garage Code
        if (!focus_prefix("crew:") && !focus_prefix("lan:") && !focus_id("code")) focus_id("host");
        break;
    case 1: // SERVER BROWSER: focus on LAN/Friends/Code + direct address
        online_browse_tab_ = 1;  // LOCAL NETWORK + DIRECT ADDRESS
        rows_for(Tab::Play);
        if (!focus_prefix("lan:") && !focus_prefix("crew:") && !focus_id("code")) focus_id("addr");
        break;
    case 2: // CREATE SERVER: focus on Host Game
        focus_id("host");
        break;
    }
}

void Menu::select_home_nav(int nav_idx) {
    if (online_modal_title() || unified_results::eve_pick_active()) return;
    set_new_career_confirm(this, false);
    if (first_run_) { first_run_ = false; cfg_.first_run_done = true; dirty_ = true; }
    details_ = false;
    chooser_back_ = SubScreen::None;
    status_.clear();
    switch (nav_idx) {
    case 0: // HOME
        close_map_picker();
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::HomeHub;
        break;
    case 1: // CAREER
        close_map_picker();
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Career;
        sub_screen_ = SubScreen::None;
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
        break;
    case 2: // QUICK RACE
        close_map_picker();
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Solo;
        sub_screen_ = SubScreen::None;
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
        break;
    case 3: // MULTIPLAYER
        close_map_picker();
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::MultiplayerHub;
        multi_sel_ = 0;
        break;
    case 4: // MODS
        set_tab(Tab::Mods);
        break;
    case 5: // SETTINGS
        set_tab(Tab::Settings);
        break;
    case 6: // CHEATS
        set_tab(Tab::Cheats);
        break;
    default:
        break;
    }
}

void Menu::set_browser_category(int c) {
    const int max_c = sub_screen_ == SubScreen::CarBrowser ? 7 : sub_screen_ == SubScreen::MapBrowser ? 2 : 3;
    browser_cat_ = std::clamp(c, 0, max_c);
    browser_sel_ = browser_row_ = 0;
}

// True when the retail track offers the contest (or the catalog is not loaded yet).
bool Menu::retail_track_offers(const std::string &track, const std::string &event) const {
    if (!net_) return true;
    const auto snap = net_->snapshot();
    for (size_t t = 0; t < snap.retail_tracks.size() && t < snap.retail_track_events.size(); ++t) {
        if (snap.retail_tracks[t] != track) continue;
        for (const auto &e : snap.retail_track_events[t])
            if (e == event || (event == "Battle" && e.compare(0, 6, "Battle") == 0)) return true;
        return false;
    }
    return true;
}

// A track that has the event: the wished one when it does, else the first in the list.
std::string Menu::track_for(const std::string &event, const std::string &wish) const {
    if (!net_) return wish;
    const auto tracks = net_->snapshot().retail_tracks;
    if (std::find(tracks.begin(), tracks.end(), wish) != tracks.end() && retail_track_offers(wish, event)) return wish;
    for (const auto &t : tracks) if (retail_track_offers(t, event)) return t;
    return offline_track_;
}

void Menu::fit_event_to_track() {
    if (!offline_custom_map_.empty() || retail_track_offers(offline_track_, offline_event_)) return;
    if (offline_preset_ > 0) {  // the party modes are played on a Battle
        offline_preset_ = mutator::PRESET_STANDARD;
        sync_draft_from_preset(mutator::PRESET_STANDARD);
        push_mutator_draft();
    }
    offline_event_ = "Battle";
    if (retail_track_offers(offline_track_, offline_event_)) return;
    const auto snap = net_->snapshot();
    for (size_t t = 0; t < snap.retail_tracks.size() && t < snap.retail_track_events.size(); ++t)
        if (snap.retail_tracks[t] == offline_track_ && !snap.retail_track_events[t].empty()) offline_event_ = snap.retail_track_events[t].front();
}

void Menu::launch_failed(const std::string &why) {
    if (dare_launched_) { open_dares(); launch_error_ = why; return; }
    select_home_nav(2);
    launch_error_ = why;
    set_status("The race could not start. " + why);
}

std::vector<Menu::BrowserItem> Menu::browser_items() const {
    std::vector<BrowserItem> out;
    game_frontend::Snapshot snap;
    if (net_) snap = net_->snapshot();

    if (sub_screen_ == SubScreen::CarBrowser) {
        // 0=ALL, 1=COMPACT, 2=MIDSIZE, 3=MUSCLE, 4=SPECIAL, 5=TRAILERS, 6=MODDED, 7=CAREER
        if (browser_cat_ == 7) {  // CAREER
            for (const auto &c : snap.career_cars) {
                BrowserItem it;
                it.id = "car:" + c.model;
                it.title = upper(c.model);
                it.subtitle = "Your paint";
                it.badge = c.category;
                it.car_num = c.vehicle_num;
                it.paint = c.paint;
                it.is_car = it.is_career = true;
                out.push_back(std::move(it));
            }
            return out;
        }
        static const char *kCatNames[7] = {"ALL", "COMPACT", "MIDSIZE", "MUSCLE", "SPECIAL", "TRAILERS", "MODDED"};
        std::vector<game_frontend::CarEntry> cars = snap.car_catalog;
        if (cars.empty()) {
            // Fallback list when unit-tested without EE RAM
            cars = {
                {"Algar", "COMPACT", 0, 1, 4, false, false},
                {"Gladiator", "MIDSIZE", 1, 10, 6, false, false},
                {"Outlaw", "MUSCLE", 2, 107, 5, false, false},
                {"Bus", "SPECIAL", 3, 505, 2, false, false},
                {"Trailer", "TRAILERS", 3, 400, 1, true, false},
                {"Phantom", "MODDED", 2, 775, 2, false, true},
                {"Cup Car", "MODDED", 4, 777, 3, false, true},
            };
        } else if (!snap.catalog_ready) {
            auto has_model = [&](const std::string &name) {
                const std::string u = upper(name);
                for (const auto &e : cars) if (upper(e.model) == u) return true;
                return false;
            };
            // Ensure built-in modded vehicles are always exposed alongside vanilla cars.
            if (!has_model("Phantom")) cars.push_back({"Phantom", "MODDED", 2, 775, 2, false, true});
            if (!has_model("Cup Car")) cars.push_back({"Cup Car", "MODDED", 4, 777, 3, false, true});
        }
        // Merge enabled user-installed car mods so both Solo and Split-Screen expose them.
        if (!snap.catalog_ready || snap.car_catalog.empty()) for (const auto &m : mods_.enabled_mods()) {
            if (m.second != eod::mods::Kind::Car) continue;
            const std::string u = upper(m.first);
            bool exists = false;
            for (const auto &e : cars) if (upper(e.model) == u) { exists = true; break; }
            if (!exists) cars.push_back({m.first, "MODDED", 4, 800, 1, false, true});
        }
        for (const auto &c : cars) {
            if (browser_cat_ > 0 && c.category != kCatNames[browser_cat_]) continue;
            BrowserItem it;
            it.id = "car:" + c.model;
            it.title = upper(added_car::title(c.model).empty() ? c.model : added_car::title(c.model));
            it.subtitle = c.category + "  •  " + std::to_string(c.paint_count) + (c.paint_count == 1 ? " PAINT" : " PAINTS");
            it.badge = c.is_modded ? "MODDED" : c.is_trailer ? "TRAILER" : c.category;
            it.car_num = c.vehicle_num;
            it.is_car = true;
            it.is_trailer = c.is_trailer;
            it.is_modded = c.is_modded;
            it.series = c.series;
            out.push_back(std::move(it));
        }
        return out;
    }
    if (sub_screen_ == SubScreen::MapBrowser) {
        // 0 = ALL, 1 = RETAIL TRACKS, 2 = MOD & CUSTOM MAPS
        {
            std::vector<std::string> tracks = snap.retail_tracks;
            if (tracks.empty()) {
                tracks = {"Anoka", "Bemidji", "Dennison", "Hastings", "HomeBase", "Mankato", "Springfield", "Welch", "Woodly"};
            }
            for (size_t i = 0; i < tracks.size(); ++i) {
                const auto &t = tracks[i];
                const std::string note = i < snap.retail_track_notes.size() ? snap.retail_track_notes[i] : std::string();
                if (browser_cat_ != 0 && note.empty() != (browser_cat_ == 1)) continue;  // a note: added by a mod
                BrowserItem it;
                it.id = "track:" + t;
                it.title = upper(t);
                it.subtitle = note.empty() ? "RETAIL ARENA" : upper(note);
                it.badge = note.empty() ? "RETAIL" : "MOD";
                it.track_art = t;
                out.push_back(std::move(it));
            }
        }
        if (browser_cat_ == 0 || browser_cat_ == 2) {
            std::vector<std::string> seen_maps;
            for (const auto &cm : snap.custom_maps) {
                BrowserItem it;
                it.id = "cmap:" + cm.id;
                it.title = upper(cm.title.empty() ? cm.id : cm.title);
                it.subtitle = cm.author.empty() ? cm.id : ("BY " + upper(cm.author));
                it.badge = "CUSTOM MAP";
                it.track_art = cm.base_arena.empty() ? "Anoka" : cm.base_arena;
                it.is_custom_map = true;
                seen_maps.push_back(cm.id);
                out.push_back(std::move(it));
            }
            for (const auto &cm : catalog_cache::global().maps()) {
                if (std::find(seen_maps.begin(), seen_maps.end(), cm.filename) != seen_maps.end()) continue;
                BrowserItem it;
                it.id = "cmap:" + cm.filename;
                it.title = upper(cm.title.empty() ? cm.filename : cm.title);
                it.subtitle = cm.author.empty() ? cm.filename : ("BY " + upper(cm.author));
                it.badge = "CUSTOM MAP";
                it.track_art = cm.base_arena.empty() ? "Anoka" : cm.base_arena;
                it.is_custom_map = true;
                out.push_back(std::move(it));
            }
        }
        return out;
    }

    // ModeBrowser: 0=ALL, 1=RETAIL, 2=PARTY & ARENA, 3=MY CUSTOM MODES
    if (browser_cat_ == 0 || browser_cat_ == 2) {
        static const struct { uint8_t preset; const char *art; bool feat; } kParty[] = {
            {mutator::PRESET_TIPS_TAG,        "Anoka",       true},
            {mutator::PRESET_BATTLE_ROYALE,   "Home",        true},
            {mutator::PRESET_DESTRUCTIONWARE, "Woodly",      true},
            {mutator::PRESET_INFECTION,       "Hastings",    false},
            {mutator::PRESET_FIESTA_ROULETTE, "Ashland", false},
            {mutator::PRESET_CHAIN_GANG,      "Mankato",     false},
        };
        for (const auto &p : kParty) {
            BrowserItem it;
            it.id = "preset:" + std::to_string(p.preset);
            it.title = mutator::preset_label(p.preset);
            it.subtitle = mutator::preset_description(p.preset);
            it.badge = p.feat ? "FEATURED" : "PARTY & ARENA";
            it.track_art = p.art;
            it.preset_id = p.preset;
            it.featured = p.feat;
            out.push_back(std::move(it));
        }
    }
    if (browser_cat_ == 0 || browser_cat_ == 1) {
        // Every retail contest the game defines, one entry per name; the art shows the selected
        // track when it offers the mode, else the first track that does. Battle (4 AI)/(8 AI)
        // collapse to one "Battle": AI BOTS sets the car count.
        static const struct { const char *name; const char *desc; } kDesc[] = {
            {"Battle", "Open-arena combat. Set AI BOTS and KILLS TO WIN below."},
            {"No-Rules Race", "Full-contact oval & dirt racing."},
            {"Figure-8 Jump Race", "High-speed intersection mayhem."},
            {"Demolition Derby", "Last car running in the pit."},
        };
        auto norm = [](const std::string &e) { return e.compare(0, 8, "Battle (") == 0 ? std::string("Battle") : e; };
        std::vector<std::string> names, arts;
        const size_t nt = std::min(snap.retail_tracks.size(), snap.retail_track_events.size());
        for (size_t t = 0; t < nt; ++t) {
            for (const auto &raw : snap.retail_track_events[t]) {
                if (raw == "Battle (1v1, humans only)") continue;
                const std::string e = norm(raw);
                auto f = std::find(names.begin(), names.end(), e);
                if (f == names.end()) { names.push_back(e); arts.push_back(snap.retail_tracks[t]); }
                else if (snap.retail_tracks[t] == offline_track_) arts[f - names.begin()] = offline_track_;
            }
        }
        if (names.empty()) { names = {"Battle", "No-Rules Race"}; arts = {"Anoka", "Woodly"}; }
        for (size_t i = 0; i < names.size(); ++i) {
            BrowserItem it;
            it.id = "retail:" + names[i];
            it.title = upper(names[i]);
            it.subtitle = "On " + arts[i] + " and more.";
            for (const auto &d : kDesc) if (names[i] == d.name) it.subtitle = d.desc;
            it.badge = "RETAIL";
            it.track_art = arts[i];
            it.preset_id = mutator::PRESET_STANDARD;
            out.push_back(std::move(it));
        }
    }
    if (browser_cat_ == 0 || browser_cat_ == 3) {
        std::vector<std::string> seen_modes;
        for (const auto &m : snap.modes) {
            if (!m.is_custom_json) continue;
            BrowserItem it;
            it.id = "custom:" + m.id;
            it.title = upper(m.name);
            it.subtitle = m.description;
            it.badge = "CUSTOM JSON";
            it.track_art = m.default_track.empty() ? "Anoka" : m.default_track;
            it.is_custom_mode = true;
            seen_modes.push_back(m.id);
            out.push_back(std::move(it));
        }
        for (const auto &g : catalog_cache::global().gametypes()) {
            if (std::find(seen_modes.begin(), seen_modes.end(), g.config.id) != seen_modes.end()) continue;
            BrowserItem it;
            it.id = "custom:" + g.config.id;
            it.title = upper(g.config.name.empty() ? g.config.id : g.config.name);
            it.subtitle = g.filename;
            it.badge = "CUSTOM JSON";
            it.track_art = g.config.default_track.empty() ? "Anoka" : g.config.default_track;
            it.is_custom_mode = true;
            out.push_back(std::move(it));
        }
        BrowserItem add;
        add.id = "save_new_mode";
        add.title = "+ SAVE CURRENT AS NEW MODE";
        add.subtitle = "Writes current ruleset to mods/gametypes/<id>.json";
        add.badge = "CREATE";
        add.track_art = offline_track_.empty() ? "Anoka" : offline_track_;
        add.is_save_new = true;
        out.push_back(std::move(add));
    }
    return out;
}

void Menu::activate_browser_item(int idx, Effects &fx) {
    const auto items = browser_items();
    if (idx < 0 || idx >= (int)items.size()) { fx.sound = Sound::Error; return; }
    const auto &it = items[idx];
    fx.sound = Sound::Select;
    if (it.is_save_new) {
        const std::string name = save_mode();
        set_status(name.empty() ? "The mode could not be saved." : "Saved as " + name);
        sub_screen_ = SubScreen::None;
        return;
    }
    if (sub_screen_ == SubScreen::CarBrowser) {
        if (it.is_car && it.id.compare(0, 4, "car:") == 0) {
            const std::string model = it.id.substr(4);
            const int seat = std::clamp(car_browser_seat_, 0, 3);
            split_seats_[seat].car_model = model;
            split_seats_[seat].vehicle_num = it.car_num;
            split_seats_[seat].paint = it.paint;
            if (seat == 0) pic_car_ = it.car_num;
            if (net_ && session_kind_ == game_frontend::SessionKind::Online) {
                game_frontend::Command opt{};
                opt.kind = game_frontend::Command::Kind::Option;
                opt.text = it.is_career ? "car_vehicle:" + std::to_string(it.car_num) : "car_model:" + model;
                net_->submit(std::move(opt));
            }
        }
        car_browser_seat_ = 0;
        leave_chooser();
        return;
    }
    if (sub_screen_ == SubScreen::MapBrowser) {
        if (it.is_custom_map) {
            offline_custom_map_ = it.id.substr(5);
            offline_track_ = it.track_art;
            if (net_ && session_kind_ == game_frontend::SessionKind::Online) {
                net_->submit({game_frontend::Command::Kind::SelectCustomMap, offline_custom_map_});
            }
        } else {
            offline_custom_map_.clear();
            offline_track_ = it.id.substr(6);
            fit_event_to_track();
            if (net_ && session_kind_ == game_frontend::SessionKind::Online) {
                net_->submit({game_frontend::Command::Kind::SelectCustomMap, ""});
            }
        }
        sub_screen_ = SubScreen::None;
        return;
    }
    // ModeBrowser selection
    if (it.id.compare(0, 7, "preset:") == 0) {
        offline_preset_ = it.preset_id;
        offline_event_ = "Battle";
        if (!retail_track_offers(offline_track_, offline_event_)) { offline_track_ = track_for(offline_event_, it.track_art); offline_custom_map_.clear(); }
        sync_draft_from_preset(it.preset_id);
        push_mutator_draft();
    } else if (it.id.compare(0, 7, "retail:") == 0) {
        offline_preset_ = mutator::PRESET_STANDARD;
        offline_event_ = it.id.substr(7);
        if (!retail_track_offers(offline_track_, offline_event_)) { offline_track_ = track_for(offline_event_, it.track_art); offline_custom_map_.clear(); }
        sync_draft_from_preset(mutator::PRESET_STANDARD);
        push_mutator_draft();
    } else if (it.is_custom_mode) {
        if (const auto *g = catalog_cache::global().find_gametype(it.id.substr(7))) {
            offline_preset_ = mutator::PRESET_CUSTOM_JSON;
            offline_event_ = "Battle";
            if (!retail_track_offers(offline_track_, offline_event_)) { offline_track_ = track_for(offline_event_, it.track_art); offline_custom_map_.clear(); }
            sync_draft_from_config(g->config, mutator::PRESET_CUSTOM_JSON);
            push_mutator_draft();
        } else fx.sound = Sound::Error;
    }
    sub_screen_ = SubScreen::None;
}

void Menu::set_rules_tab(int t) {
    rules_tab_ = std::clamp(t, 0, 3);
    sel_[(int)Tab::Play] = 0;
    scroll_[(int)Tab::Play] = 0;
}

void Menu::reset_rules() {
    mutator_draft_ = draft_base_;
    push_mutator_draft();
}

void Menu::set_quick_rail(bool on) {
    set_new_career_confirm(this, false);
    quick_rail_ = on;
    quick_scoreboard_ = false;
    save_prompt_ = false;
    sub_screen_ = SubScreen::None;
    if (on) {
        tab_ = Tab::Play;
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
    }
}

int Menu::distinct_chassis_count() const {
    std::vector<std::string> seen;
    const int n = session_kind_ == game_frontend::SessionKind::SplitScreen ? split_players_ : 1;
    for (int i = 0; i < n && i < 4; ++i) {
        const std::string &m = split_seats_[i].car_model;
        if (!m.empty() && std::find(seen.begin(), seen.end(), m) == seen.end()) seen.push_back(m);
    }
    return (int)seen.size();
}

void Menu::sync_draft_from_preset(uint8_t preset_id) {
    mutator::GametypeConfig cfg;
    if (mutator::build_preset(preset_id, cfg)) { sync_draft_from_config(cfg, preset_id); return; }
    cfg = {};
    cfg.id = "standard";
    cfg.name = "Standard (Vanilla)";
    sync_draft_from_config(cfg, preset_id);
    mutator_draft_.uses_weapons = true;
    mutator_draft_.custom_json.clear();
    draft_base_ = mutator_draft_;
}

void Menu::sync_draft_from_config(const mutator::GametypeConfig &cfg, uint8_t preset_id) {
    mutator_draft_ = game_frontend::MutatorDraft{};
    mutator_draft_.preset_id = preset_id;
    mutator_draft_.id = cfg.id;
    mutator_draft_.name = cfg.name;
    mutator_draft_.rule_flags = cfg.base_rule_flags;
    mutator_draft_.feat_bits = cfg.base_feats;
    mutator_draft_.tips_fuse_sec = cfg.tips_fuse_sec;
    mutator_draft_.fiesta_interval_sec = cfg.fiesta_interval_sec;
    mutator_draft_.shuffle_rounds = cfg.shuffle_rounds;
    mutator_draft_.rounds_to_win = cfg.rounds_to_win;
    mutator_draft_.gravity_scale = cfg.base_traits.gravity_scale;
    mutator_draft_.mass_scale = cfg.base_traits.mass_scale;
    mutator_draft_.grip_scale = cfg.base_traits.grip_scale;
    mutator_draft_.torque_scale = cfg.base_traits.torque_scale;
    mutator_draft_.top_speed_scale = cfg.base_traits.top_speed_scale;
    mutator_draft_.damage_taken_scale = cfg.base_traits.damage_taken_scale;
    mutator_draft_.chicken_force_scale = cfg.base_traits.chicken_force_scale;
    mutator_draft_.chicken_radius_scale = cfg.base_traits.chicken_radius_scale;
    mutator_draft_.chicken_reload_sec = cfg.base_traits.chicken_reload_sec;
    mutator_draft_.uses_weapons = mutator::config_uses_weapons(cfg);
    for (const auto &tr : cfg.base_triggers) {
        if (tr.kind == mutator::TriggerKind::RingOut) {
            mutator_draft_.storm_radius_m = tr.extents[0];
            mutator_draft_.storm_shrink_mps = tr.shrink_rate_mps;
            mutator_draft_.storm_dps = tr.dps_outside;
            break;
        }
    }
    mutator_draft_.custom_json = mutator::serialize_gametype_json(cfg);
    mutator_draft_.summary_lines.clear();
    mutator_draft_.summary_lines.push_back(mutator::preset_description(preset_id));
    if (!mutator_draft_.uses_weapons) mutator_draft_.summary_lines.push_back("Weapons: OFF (Mode Enforced)");
    else if (mutator_draft_.feat_bits & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR))
        mutator_draft_.summary_lines.push_back("Weapons: Chickens ON");
    if (mutator_draft_.rule_flags & mutator::RF_TIPS_TAG) {
        char buf[64];
        snprintf(buf, sizeof buf, "Personal Fuse: %.0fs | Immunity: 3.5s", mutator_draft_.tips_fuse_sec);
        mutator_draft_.summary_lines.push_back(buf);
    }
    draft_base_ = mutator_draft_;
}

void Menu::resolve_seats() {
    // A car whose mod was switched off or removed: back to the seat's first car.
    if (net_) if (const auto snap = net_->snapshot(); snap.catalog_ready && !snap.car_catalog.empty() && snap.car_catalog.size() != seats_checked_) {
        seats_checked_ = snap.car_catalog.size();
        for (size_t i = 0; i < split_seats_.size(); ++i) {
            const std::string want = upper(split_seats_[i].car_model);
            if (std::none_of(snap.car_catalog.begin(), snap.car_catalog.end(), [&](const auto &c) { return upper(c.model) == want; })) {
                split_seats_[i].car_model = kDefaultCars[i];
                split_seats_[i].vehicle_num = 0;
                split_seats_[i].paint = int(i);
            }
        }
    }
    for (auto &seat : split_seats_) {
        if (seat.vehicle_num != 0 || seat.car_model.empty()) continue;
        int pc = 1;
        uint32_t base_v = 0;
        std::vector<uint32_t> numbers;
        if (!lookup_car_entry(net_.get(), seat.car_model, pc, base_v, &numbers) || base_v == 0) continue;
        seat.paint = std::clamp(seat.paint, 0, std::max(1, pc) - 1);
        seat.vehicle_num = paint_number(numbers, base_v, seat.paint);
    }
}

int Menu::paint_count(int seat) const {
    int pc = 1;
    uint32_t base_v = 0;
    lookup_car_entry(net_.get(), split_seats_[size_t(std::clamp(seat, 0, 3))].car_model, pc, base_v);
    return std::max(1, pc);
}

int Menu::rules_changed() const {
    const auto &a = mutator_draft_, &b = draft_base_;
    int n = __builtin_popcount(a.feat_bits ^ b.feat_bits) + (a.shuffle_rounds != b.shuffle_rounds);
    using D = game_frontend::MutatorDraft;
    for (float D::*f : {&D::tips_fuse_sec, &D::storm_radius_m, &D::storm_shrink_mps, &D::storm_dps, &D::fiesta_interval_sec, &D::gravity_scale, &D::mass_scale,
                        &D::grip_scale, &D::torque_scale, &D::top_speed_scale, &D::damage_taken_scale, &D::chicken_force_scale, &D::chicken_reload_sec})
        n += std::fabs(a.*f - b.*f) > 0.001f;
    return n;
}

std::string Menu::save_mode() {
    push_mutator_draft();
    mutator::GametypeConfig cfg;
    std::string err;
    if (!net_ || !mutator::parse_gametype_json(mutator_draft_.custom_json, cfg, err)) return {};
    int n = 1;
    while (catalog_cache::global().find_gametype("my_mode_" + std::to_string(n))) ++n;
    cfg.id = "my_mode_" + std::to_string(n);
    cfg.name = "My mode " + std::to_string(n);
    cfg.default_track = offline_track_;
    game_frontend::Command c{};
    c.kind = game_frontend::Command::Kind::SaveCustomGametype;
    c.draft = mutator_draft_;
    c.draft.custom_json = mutator::serialize_gametype_json(cfg);
    net_->submit(std::move(c));
    return cfg.name;
}

HubPage *Menu::hub() const {
    using SK = game_frontend::SessionKind;
    if (!hub_ || error_active() || quick_rail_ || save_prompt_ || tab_ != Tab::Play || watch_.lost_seat() >= 0 || unified_results::eve_pick_active() || online_modal_title()) return nullptr;
    if (sub_screen_ == SubScreen::DaresHub) return dares_.get();
    if (sub_screen_ == SubScreen::HomeHub) return hub_.get();
    if (sub_screen_ == SubScreen::MultiplayerHub || net_busy_ || (session_kind_ != SK::Solo && session_kind_ != SK::SplitScreen)) return nullptr;
    return hub_.get();
}

void Menu::press(const std::string &id, Effects &fx) { Row r; r.id = id; r.kind = RowKind::Action; activate(r, fx); }
void Menu::step(const std::string &id, int dir, Effects &fx) { Row r; r.id = id; r.kind = RowKind::Choice; change(r, dir, fx); }

void Menu::leave_home(Effects &fx) {
    const bool at_main_menu = net_ && net_->snapshot().ee_state == 1; // EEStateKind::MainMenu
    if (cfg_.unified_frontend && at_main_menu) { fx.sound = Sound::None; return; }
    quick_rail_ = false;
    save_prompt_ = false;
    fx.close = true;
    fx.sound = Sound::Back;
}

void Menu::push_mutator_draft() {
    mutator::GametypeConfig cfg;
    std::string err;
    const bool saved = mutator_draft_.preset_id == mutator::PRESET_CUSTOM_JSON && !mutator_draft_.custom_json.empty() &&
                       mutator::parse_gametype_json(mutator_draft_.custom_json, cfg, err);
    if (!saved && !mutator::build_preset(mutator_draft_.preset_id, cfg)) {
        cfg.id = mutator_draft_.id.empty() ? "custom_rules" : mutator_draft_.id;
        cfg.name = mutator_draft_.name.empty() ? "Custom Rules" : mutator_draft_.name;
    }
    cfg.base_rule_flags = mutator_draft_.rule_flags;
    cfg.base_feats = mutator_draft_.feat_bits;
    cfg.tips_fuse_sec = mutator_draft_.tips_fuse_sec;
    cfg.fiesta_interval_sec = mutator_draft_.fiesta_interval_sec;
    cfg.shuffle_rounds = mutator_draft_.shuffle_rounds;
    cfg.rounds_to_win = mutator_draft_.rounds_to_win;
    cfg.base_traits.gravity_scale = mutator_draft_.gravity_scale;
    cfg.base_traits.mass_scale = mutator_draft_.mass_scale;
    cfg.base_traits.grip_scale = mutator_draft_.grip_scale;
    cfg.base_traits.torque_scale = mutator_draft_.torque_scale;
    cfg.base_traits.top_speed_scale = mutator_draft_.top_speed_scale;
    cfg.base_traits.damage_taken_scale = mutator_draft_.damage_taken_scale;
    cfg.base_traits.chicken_force_scale = mutator_draft_.chicken_force_scale;
    cfg.base_traits.chicken_radius_scale = mutator_draft_.chicken_radius_scale;
    cfg.base_traits.chicken_reload_sec = mutator_draft_.chicken_reload_sec;
    for (auto &tr : cfg.base_triggers) {
        if (tr.kind == mutator::TriggerKind::RingOut) {
            tr.extents[0] = tr.extents[2] = mutator_draft_.storm_radius_m;
            tr.shrink_rate_mps = mutator_draft_.storm_shrink_mps;
            tr.dps_outside = mutator_draft_.storm_dps;
        }
    }
    cfg.sanitize();
    mutator_draft_.uses_weapons = mutator::config_uses_weapons(cfg);
    mutator_draft_.custom_json = mutator::serialize_gametype_json(cfg);
    if (net_) {
        game_frontend::Command cmd{};
        cmd.kind = game_frontend::Command::Kind::UpdateMutatorDraft;
        cmd.draft = mutator_draft_;
        net_->submit(std::move(cmd));
    }
}

void Menu::take_seats(bool split, Effects &fx) {
    if (split) {
        // seat i of the match reads player port i: move each joined pad onto its seat's port
        fx.port_swaps = port_swaps_for(seat_devices_);
        for (size_t i = 0; i < seat_devices_.size(); ++i) {
            if (seat_devices_[i] == kKeyboardDevice) {
#ifndef _WIN32  // SDL builds: Config::keyboard_port picks the keyboard's player port
                if (cfg_.keyboard_port != (int)i + 1) { cfg_.keyboard_port = (int)i + 1; fx.input_layout = true; dirty_ = true; }
#endif  // Windows: the keyboard drives the first of ports 1/2 with no controller (keyboard_input::port_uses_keyboard)
            } else {
                seat_devices_[i] = (int)i;  // after the swaps
            }
            split_seats_[i].pad_port = seat_devices_[i] == kKeyboardDevice ? -1 : (int)i;
        }
        watch_.begin(seat_devices_);
    } else {
        watch_.end();
    }
}

void Menu::open_dares(DaresView view, int dare) {
    tab_ = Tab::Play;
    sub_screen_ = SubScreen::DaresHub;
    chooser_back_ = SubScreen::None;
    dares_ask_ = {view, dare};
    dares_asked_ = true;
}
bool Menu::take_dares_ask(DaresAsk &ask) {
    ask = dares_ask_;
    return std::exchange(dares_asked_, false);
}
void Menu::launch_event(const EventLaunch &e, Effects &fx) {
    if (!net_) return;
    resolve_seats();
    take_seats(e.split, fx);
    dare_launched_ = true;
    game_frontend::Command cmd{};
    cmd.kind = game_frontend::Command::Kind::LaunchTransition;
    auto &tr = cmd.transition;
    tr.target = e.split ? 4 : 3;
    tr.track = e.track;
    tr.event = e.event;
    tr.humans = e.split ? std::clamp(int(seat_devices_.size()), 2, 4) : 1;
    tr.ai_bots = e.ai < 0 ? -1 : std::min(e.ai, int(battle_layout::kMaxCars) - tr.humans);
    tr.laps = e.laps;
    tr.drivers = e.drivers;
    for (int i = 0; i < 4; ++i) {
        tr.seat_cars[i] = e.own_cars ? split_seats_[i].car_model : e.car;
        tr.seat_paints[i] = e.own_cars ? split_seats_[i].paint : i;
        tr.seat_vehicles[i] = e.own_cars ? split_seats_[i].vehicle_num : i ? 0 : e.vehicle;
    }
    net_->submit(std::move(cmd));
    fx.close = true;
}
void Menu::preselect_race(const std::string &track, const std::string &event) {
    select_home_nav(2);
    offline_track_ = track;
    offline_event_ = event;
    offline_custom_map_.clear();
    if (offline_preset_ > 0) { offline_preset_ = mutator::PRESET_STANDARD; sync_draft_from_preset(mutator::PRESET_STANDARD); push_mutator_draft(); }
    fit_event_to_track();
}
bool Menu::online_lobby() const {
    using P = game_frontend::Snapshot::Phase;
    const auto p = net_ ? net_->snapshot().phase : P::Offline;
    return p != P::Offline && p != P::Disconnected && p != P::Error;
}
bool Menu::play_online(const std::string &track, const std::string &event) {
    if (!net_ || !net_->snapshot().catalog_ready) return false;
    if (!online_lobby()) submit_join({game_frontend::Command::Kind::Host});
    game_frontend::Command c{};
    c.kind = game_frontend::Command::Kind::Option;
    c.text = "event:" + track + "|" + event;
    net_->submit(std::move(c));
    set_session_kind(game_frontend::SessionKind::Online);
    return true;
}
void Menu::start_lobby() {
    game_frontend::Command c{};
    c.kind = game_frontend::Command::Kind::Start;
    c.enabled = true;
    if (net_) net_->submit(std::move(c));
}
bool Menu::prize_on(uint32_t bit) const {
    return bit == mutator::FB_TURBO ? cfg_.cheat_turbo : bit == mutator::FB_CHICKEN_STRAIGHT ? cfg_.cheat_chickens : (cfg_.feat_prizes & bit) != 0;
}
uint32_t Menu::toggle_prize(uint32_t bit) {
    if (bit == mutator::FB_TURBO) cfg_.cheat_turbo = !cfg_.cheat_turbo;
    else if (bit == mutator::FB_CHICKEN_STRAIGHT) cfg_.cheat_chickens = !cfg_.cheat_chickens;
    else cfg_.feat_prizes ^= bit;
    dirty_ = true;
    // The two chicken prizes share the same shells: the game runs one or the other.
    const uint32_t other = bit == mutator::FB_CHICKEN_STRAIGHT ? mutator::FB_RAIN_CHICKENS : bit == mutator::FB_RAIN_CHICKENS ? mutator::FB_CHICKEN_STRAIGHT : 0;
    if (!other || !prize_on(bit) || !prize_on(other)) return 0;
    if (other == mutator::FB_CHICKEN_STRAIGHT) cfg_.cheat_chickens = false; else cfg_.feat_prizes &= ~other;
    return other;
}

void Menu::launch_offline_match(bool split, Effects &fx) {
    if (!net_) return;
    fit_event_to_track();
    dare_launched_ = false;
    take_seats(split, fx);
    game_frontend::Command cmd{};
    cmd.kind = game_frontend::Command::Kind::LaunchTransition;
    cmd.transition.target = split ? 4 : 3; // SplitScreen = 4, Solo = 3
    cmd.transition.track = offline_track_.empty() ? "Anoka" : offline_track_;
    cmd.transition.event = offline_preset_ > 0 ? "Battle" : (offline_event_.empty() ? "Battle" : offline_event_);
    cmd.transition.custom_map_id = offline_custom_map_;
    cmd.transition.gametype_preset = offline_preset_;
    cmd.transition.mutator_json = custom_rules_apply() && (offline_preset_ > 0 || rules_changed()) ? mutator_draft_.custom_json : "";
    cmd.transition.humans = split ? std::clamp((int)seat_devices_.size(), 2, 4) : 1;
    const int cap = static_cast<int>(battle_layout::kMaxCars);
    // GAME DEFAULT (-1): no override, the event's own retail roster for this human count.
    cmd.transition.ai_bots = offline_ai_bots_ < 0 ? -1 : std::min(offline_ai_bots_, std::max(0, cap - cmd.transition.humans));
    cmd.transition.laps = offline_laps_;
    cmd.transition.rules = offline_rules_;
    for (int i = 0; i < 4; ++i) {
        cmd.transition.seat_cars[i] = split_seats_[i].car_model;
        cmd.transition.seat_paints[i] = split_seats_[i].paint;
        cmd.transition.seat_vehicles[i] = split_seats_[i].vehicle_num;
    }
    net_->submit(std::move(cmd));
}

void Menu::launch_career(bool new_career) {
    if (!net_) return;
    game_frontend::Command cmd{};
    cmd.kind = game_frontend::Command::Kind::LaunchTransition;
    cmd.transition.target = 2; // Career = 2
    cmd.transition.career_place = career_warp_idx_;
    cmd.transition.career_eve = -1;
    cmd.transition.new_career = new_career;
    net_->submit(std::move(cmd));
}

void Menu::set_network(std::shared_ptr<game_frontend::Network> n) {
    net_ = std::move(n);
    online_dialog_ = OnlineDialog::None;
    joined_lobby_ = false;
    join_attempt_.reset();
}

void Menu::open() {
    set_new_career_confirm(this, false);
    close_map_picker();
    remove_player_.clear();
    details_ = false;
    music_open_ = false;
    if (music_) music_->rescan();
    status_.clear();
    rebind_ = -1;
    text_id_.clear();
    pending_width_ = cfg_.width;
    pending_height_ = cfg_.height;
    mods_.set_mods_root(host_.mods_root);
    mods_.set_local_author(cfg_.nickname);
    mods_live_ = false;  // refreshed by the next update() on the MODS tab
    mods_.refresh_library();
    bool net_active = false;
    if (net_) {
        const auto p = net_->snapshot().phase;
        net_active = (p != game_frontend::Snapshot::Phase::Offline &&
                      p != game_frontend::Snapshot::Phase::Disconnected &&
                      p != game_frontend::Snapshot::Phase::Error);
    }
    if (!quick_rail_ && !error_active() && tab_ == Tab::Play && !net_active) {
        sub_screen_ = SubScreen::HomeHub;
    }
    // First launch: text size, contrast and menu buttons before anything else (Game Accessibility Guidelines).
    if (!cfg_.first_run_done && !quick_rail_ && !error_active() && !net_active) {
        first_run_ = true;
        set_tab(Tab::Settings);
        sel_[(int)Tab::Settings] = 0;
        scroll_[(int)Tab::Settings] = 0;
    }
}

int Menu::nav_index() const {
    switch (tab_) {
    case Tab::Mods: return 4;
    case Tab::Settings: case Tab::Graphics: case Tab::Inputs: return 5;
    case Tab::Cheats: return 6;
    default: break;
    }
    if (sub_screen_ == SubScreen::HomeHub) return 0;
    if (sub_screen_ == SubScreen::MultiplayerHub || session_kind_ == game_frontend::SessionKind::Online) return 3;
    return session_kind_ == game_frontend::SessionKind::Career ? 1 : 2;
}

void Menu::step_nav(int dir) {
    workshop_from_ = dir;
    select_home_nav((nav_index() + dir + kNavCount) % kNavCount);
}

void Menu::set_tab(Tab t) {
    if (t != Tab::Play && (online_modal_title() || unified_results::eve_pick_active())) return;
    set_new_career_confirm(this, false);
    reset_confirm_ = -1;
    if (t != Tab::Play) {
        close_map_picker();
        sub_screen_ = SubScreen::None;
    } else if (sub_screen_ == SubScreen::HomeHub || sub_screen_ == SubScreen::MultiplayerHub) {
        sub_screen_ = SubScreen::None;
    }
    tab_ = t;
    details_ = false;
    status_.clear();
}

void Menu::select(int row) {
    if (sub_screen_ == SubScreen::HomeHub || sub_screen_ == SubScreen::MultiplayerHub) {
        sub_screen_ = SubScreen::None;
    }
    std::vector<Row> &r = rows_for(error_active() ? Tab::Count : tab_);
    if (row >= 0 && row < (int)r.size() && r[row].kind != RowKind::Header) sel_[error_active() ? (int)Tab::Count : (int)tab_] = row;
}

void Menu::show_error(const std::string &title, const std::string &message, bool offer_disc, bool fatal) {
    error_title_ = title;
    error_message_ = message;
    error_disc_ = offer_disc;
    error_fatal_ = fatal;
    browse_ = false;
    sel_[(int)Tab::Count] = 0;
}

std::vector<Row> &Menu::rows_for(Tab t) {
    rebuild(t);
    return rows_[(int)t];
}

void Menu::rebuild(Tab t) {
    std::vector<Row> &r = rows_[(int)t];
    // A roster update may insert rows above the selected control.
    const int old = sel_[(int)t];
    const std::string selected = t == Tab::Play && old >= 0 && old < (int)r.size() ? r[old].id : "";
    r.clear();
    switch (t) {
    case Tab::Play: {
        if (quick_rail_) rows_quick_rail(r);
        else if (sub_screen_ == SubScreen::RulesDrawer) rows_rules_drawer(r);
        else rows_play(r);
        if (focus_first_row_) { focus_first_row_ = false; sel_[(int)t] = 0; }
        else if (!selected.empty()) {
            auto it = std::find_if(r.begin(), r.end(), [&](const Row &row) { return row.id == selected; });
            if (it != r.end()) sel_[(int)t] = (int)(it - r.begin());
            else {
                // The selected row vanished (e.g. a LAN room expired): stay at the same place in the list
                // instead of jumping to the top, on the nearest selectable row.
                const int n = (int)r.size();
                int s = std::clamp(old, 0, std::max(0, n - 1));
                auto pickable = [&](int i) { return r[i].kind != RowKind::Header && r[i].kind != RowKind::Info; };
                int pick = 0;
                for (int d = 0; d < n; ++d) {
                    if (s + d < n && pickable(s + d)) { pick = s + d; break; }
                    if (s - d >= 0 && pickable(s - d)) { pick = s - d; break; }
                }
                sel_[(int)t] = pick;
            }
        }
        break;
    }
    case Tab::Mods: rows_mods(r); break;
    case Tab::Cheats: rows_cheats(r); break;
    case Tab::Graphics: rows_graphics(r); break;
    case Tab::Inputs: rows_inputs(r); break;
    case Tab::Settings: rows_settings(r); break;
    default: rows_error(r); break;
    }
}

namespace {
Row choice(const char *id, const char *label, const std::string &value, const char *note, const char *help) {
    Row r;
    r.id = id; r.kind = RowKind::Choice; r.label = label; r.value = value; r.note = note; r.help = help;
    return r;
}
Row toggle(const char *id, const char *label, bool on, const char *note, const char *help) {
    Row r = choice(id, label, on ? "ON" : "OFF", note, help);
    r.kind = RowKind::Toggle;
    r.checked = on;
    return r;
}
Row header(const char *label) {
    Row r;
    r.kind = RowKind::Header;
    r.label = label;
    r.enabled = false;
    return r;
}
Row info(const char *id, const char *label, const std::string &value, const char *help = "") {
    Row r;
    r.id = id; r.kind = RowKind::Info; r.label = label; r.value = value; r.help = help;
    return r;
}
Row action(const char *id, const char *label, const std::string &value, const char *help) {
    Row r;
    r.id = id; r.kind = RowKind::Action; r.label = label; r.value = value; r.help = help;
    return r;
}

const char *kDetails[] = {"original", "high", "maximum"};

int index_of(const char *const *list, int n, const std::string &v) {
    for (int i = 0; i < n; i++)
        if (v == list[i]) return i;
    return 0;
}
std::string upper(std::string s) {
    for (char &c : s) c = (char)toupper((unsigned char)c);
    return s;
}
std::string turbo_label(const Config &cfg, const HostInfo &host) {
    const bool controller = !host.device[0].empty() && host.device[0] != "Keyboard";
#ifdef _WIN32
    const bool keyboard = true;  // Win32 always uses the racing layout on port 0.
    const bool racing = true;
    const bool modern = true;
#else
    const bool keyboard = host.device[0] == "Keyboard";
    const bool racing = cfg.keyboard_layout == "racing";
    const bool modern = cfg.controller_layout == "modern";
#endif
    std::vector<int> keys;
    std::string binding;
    auto append = [&](const std::string &input) {
        if (!binding.empty()) binding += " / ";
        binding += input;
    };
    if (keyboard) {
        auto append_key = [&](int key) {
            if (!key || key == 0x70 || (racing && keyboard_input::reserved(key)) ||
                std::find(keys.begin(), keys.end(), key) != keys.end()) return;
#ifndef _WIN32
            if (key == 0x6D) return;  // The SDL keyboard backend has no Subtract mapping.
#endif
            keys.push_back(key);
            append(upper(key_name(key)));
        };
        std::istringstream configured(cfg.keys[KEY_L2]);
        for (std::string name; std::getline(configured, name, ',');) append_key(key_code(name));
#ifdef _WIN32
        // The driving backend adds these even when native L2 is rebound.
        append_key('Q');
        append_key('F');
#endif
    }
    if (controller) append(modern ? "RB / R1" : "LEFT TRIGGER");
    return "TURBO BOOST [" + (binding.empty() ? "NO P1 BINDING" : binding) + "]";
}
std::string percent(int v) { return std::to_string(v) + "%"; }
void incoming_voice_rows(std::vector<Row> &rows, const Config &cfg) {
    rows.push_back(choice("voicevolume", "INCOMING VOICE VOLUME", percent(cfg.voice_volume), "LIVE",
                          "Adjust other players from 0% (silent) to 200%."));
    rows.back().slider_fraction = cfg.voice_volume / 200.0f;
    rows.push_back(toggle("voicefocus", "LOWER GAME DURING SPEECH", cfg.lower_game_during_voice, "LIVE",
                          "Temporarily lower the game while another player speaks. Turn off for a fixed game level."));
}
}  // namespace
std::string online_turbo_label(const Config &cfg, const HostInfo &host) { return turbo_label(cfg, host); }
void online_voice_rows(std::vector<Row> &rows, const Config &cfg) { incoming_voice_rows(rows, cfg); }
namespace {
std::string curve_label(int v) {
    char b[32];
    snprintf(b, sizeof b, v == 100 ? "LINEAR" : "%.2f", v / 100.0);
    return b;
}
}  // namespace

std::vector<std::pair<int, int>> Menu::available_resolutions() const {
    std::vector<std::pair<int, int>> modes = host_.resolutions;
    if (modes.empty()) {
        modes = {{1280, 720}, {1920, 1080}, {1920, 1200}, {2560, 1080}, {2560, 1440}, {3840, 2160}};
    }
    if (cfg_.width >= 320 && cfg_.height >= 240) {
        const std::pair<int, int> cur{cfg_.width, cfg_.height};
        if (std::find(modes.begin(), modes.end(), cur) == modes.end()) modes.push_back(cur);
    }
    std::sort(modes.begin(), modes.end());
    modes.erase(std::unique(modes.begin(), modes.end()), modes.end());
    return modes;
}

void Menu::rows_graphics(std::vector<Row> &r) {
    if (pending_width_ <= 0 || pending_height_ <= 0) {
        pending_width_ = cfg_.width;
        pending_height_ = cfg_.height;
    }
    const bool res_pending = (pending_width_ != cfg_.width || pending_height_ != cfg_.height);
    const std::string res_label = std::to_string(pending_width_) + " x " + std::to_string(pending_height_);
    r.push_back(choice("resolution", "RESOLUTION", res_label, "LIVE",
                       "Display resolution. Use Left/Right to choose and Apply to switch immediately."));
    Row apply_row = action("apply_resolution", "APPLY RESOLUTION", res_pending ? "[ APPLY ]" : "[ ACTIVE ]",
                           "Applies the selected display resolution immediately.");
    apply_row.enabled = res_pending;
    r.push_back(apply_row);
    r.push_back(toggle("fullscreen", "FULLSCREEN", cfg_.fullscreen, "LIVE", "Borderless window over the whole screen."));
    r.push_back(toggle("vsync", "VSYNC", cfg_.vsync, "LIVE",
                       "Sync presentation to display refresh rate. Off unlocks uncapped FPS."));
    {
        const std::string v = cfg_.fps_limit < 0 ? "MATCH DISPLAY" : cfg_.fps_limit == 0 ? "UNCAPPED"
                                                                    : std::to_string(cfg_.fps_limit) + " FPS";
        Row row = choice("fps_limit", "FPS LIMIT", v, "LIVE",
                         "With VSync off, motion is smoothed above 60 FPS. MATCH DISPLAY caps just under the "
                         "refresh rate so G-SYNC / FreeSync stays active.");
        row.enabled = !cfg_.vsync;
        r.push_back(row);
    }
    r.push_back(choice("smooth", "SCREEN FILTERING", cfg_.smooth_display ? "SMOOTH (BILINEAR)" : "SHARP (NEAREST)", "LIVE",
                       "How the finished image is scaled to the window."));
    r.push_back(toggle("frameskip", "FRAME SKIPPING", cfg_.frame_skip, "LIVE",
                       "When drawing falls behind, frames are skipped so simulation keeps native speed."));
    r.push_back(choice("detail", "DETAIL PRESET", upper(kDetails[index_of(kDetails, 3, cfg_.detail)]), "LIVE",
                       "ORIGINAL: PS2 LODs & filtering. HIGH: extended draw/LODs tuned for 2P split-screen. "
                       "MAXIMUM: 4K/widescreen max draw distance, 16x anisotropic filtering, zero edge pop-in."));
    const int fov_clamped = eod_fov::clamp_fov_deg(cfg_.fov);
    const std::string fov_label = fov_clamped == eod_fov::kDefaultFovDeg
                                      ? (std::to_string(fov_clamped) + " DEG (DEFAULT)")
                                      : (std::to_string(fov_clamped) + " DEG");
    r.push_back(choice("fov", "FIELD OF VIEW", fov_label, "LIVE",
                       "3D camera field of view (60-120 deg). Updates projection and frustum culling live; HUD/minimap unaffected."));
    r.back().slider_fraction = float(fov_clamped - eod_fov::kMinFovDeg) /
                               float(eod_fov::kMaxFovDeg - eod_fov::kMinFovDeg);
    r.push_back(toggle("fps", "SHOW FRAME RATE", cfg_.show_fps, "LIVE", "Frame counter in the top right corner."));
    if (host_.plume_look != PlumeLook::Unavailable) {
        r.push_back(choice("plume_look", "PLUME LOOK", host_.plume_look == PlumeLook::Modern ? "MODERN" : "CLASSIC",
                           "LIVE", "Switches between Classic PS2 styling and Modern lighting. F9 also changes the look. "
                           "A paused race shows the new look when play resumes."));
        return;
    }
    if (!host_.legacy_modern_available) return;
    r.push_back(header("LEGACY GS RENDERER"));
    r.push_back(choice("modern", "GS LOOK", cfg_.modern_renderer ? "MODERN" : "ORIGINAL", "LIVE",
                       "MODERN redraws the race's world and cars with real-time lighting, soft sun shadows, "
                       "reflections and ambient occlusion. ORIGINAL uses the PS2 graphics."));
    auto pc = [&](const char *id, const char *label, int v, const char *help) {
        Row row = choice(id, label, v == 0 ? std::string("OFF") : percent(v), "LIVE", help);
        row.enabled = cfg_.modern_renderer;
        r.push_back(row);
    };
    pc("m_shadows", "SUN SHADOWS", cfg_.modern_shadows, "Strength of the sun's shadows (OFF also saves their drawing time).");
    Row ss = toggle("m_soft", "SOFT SHADOWS", cfg_.modern_soft_shadows, "LIVE",
                    "Shadows soften with distance from what casts them and stay sharp where they touch.");
    ss.enabled = cfg_.modern_renderer;
    r.push_back(ss);
    pc("m_refl", "REFLECTIONS", cfg_.modern_reflections, "Clear coat on car paint, sky reflections and highlights.");
    pc("m_ao", "AMBIENT OCCLUSION", cfg_.modern_ao, "Contact shading in creases, under cars and against walls.");
    pc("m_bloom", "BLOOM", cfg_.modern_bloom, "Glow around bright highlights.");
    pc("m_exposure", "EXPOSURE", cfg_.modern_exposure, "Overall brightness of the lit scene.");
    pc("m_haze", "DISTANCE HAZE", cfg_.modern_haze, "Atmospheric haze toward the horizon.");
    pc("m_grade", "COLOUR GRADE", cfg_.modern_grade, "Saturation and contrast of the filmic grade (OFF: neutral).");
    pc("m_vignette", "VIGNETTE", cfg_.modern_vignette, "Darkened screen corners.");
}

void Menu::rows_settings(std::vector<Row> &r) {
    if (first_run_)
        r.push_back(action("first_run_done", "CONTINUE TO MAIN MENU", "",
                           "Welcome. Set the text size, contrast and menu buttons you need, then continue. "
                           "Everything here stays under SETTINGS > GENERAL."));
    r.push_back(header("ACCESSIBILITY"));
    r.push_back(choice("text_size", "TEXT SIZE", percent(cfg_.text_size), "LIVE",
                       "Size of all menu text, from 100% (at least 26 pixels at 1080p) up to 200%. Lists scroll to fit."));
    r.back().slider_fraction = (std::clamp(cfg_.text_size, 100, 200) - 100) / 100.0f;
    r.push_back(toggle("high_contrast", "HIGH CONTRAST", cfg_.high_contrast, "LIVE",
                       "Black panels, white outlines and brighter text; pictures dim behind text."));
    static const char *const kActionNames[MENU_ACTION_COUNT] = {"ACCEPT", "BACK", "DETAILS", "RESET / FILTER",
                                                                 "PREVIOUS TAB", "NEXT TAB", "PREVIOUS SECTION", "NEXT SECTION"};
    for (int a = 0; a < MENU_ACTION_COUNT; ++a) {
        const std::string v = std::string(menu_button_name(cfg_.menu_pad[a], false)) + " / " + menu_button_name(cfg_.menu_pad[a], true);
        r.push_back(choice(("menu_pad" + std::to_string(a)).c_str(), (std::string("BUTTON: ") + kActionNames[a]).c_str(), v, "LIVE",
                           "Which controller button does this in menus. Taking a button from another action swaps them, "
                           "so every action always has a button. Enter and Esc on the keyboard always accept and go back."));
    }
    r.push_back(action("menu_pad_defaults", "RESTORE DEFAULT MENU BUTTONS", "", "Cross/A accept, Circle/B back, Square/X details, "
                       "Triangle/Y reset, L1/R1 tabs, L2/R2 sections."));
    r.push_back(header("AUDIO"));
    r.push_back(toggle("audio", "SOUND", cfg_.audio, "LIVE", "All game sound on or off."));
    auto vol_row = [&](const char *id, const char *label, int val, const char *help) {
        r.push_back(choice(id, label, percent(val), "LIVE", help));
        r.back().slider_fraction = std::clamp(val, 0, 100) / 100.0f;
    };
    vol_row("volume", "MASTER VOLUME", cfg_.volume,
            "Overall game and voice volume.");
    vol_row("menumusicvolume", "MENU MUSIC", cfg_.menu_music_volume,
            "Music in menus, hubs, and garages. Off (0%) by default; independent of Race Music.");
    vol_row("musicvolume", "RACE MUSIC", cfg_.music_volume,
            "In-race and custom soundtrack volume (independent of Menu Music, engines, SFX, and announcer).");
    vol_row("enginevolume", "ENGINE SOUNDS", cfg_.engine_volume,
            "Vehicle engine audio volume (independent of SFX, announcer, and music).");
    vol_row("sfxvolume", "SOUND EFFECTS", cfg_.sfx_volume,
            "Collisions, tires, explosions, crowd, and UI effects volume.");
    vol_row("announcervolume", "ANNOUNCER", cfg_.announcer_volume,
            "Race announcer and speech volume (independent of engines, SFX, and music).");
    incoming_voice_rows(r, cfg_);
    r.push_back(header("FRONT END & BOOT"));
    r.push_back(toggle("unified_fe", "UNIFIED PLAY HUB", cfg_.unified_frontend, "LIVE",
                       "Boot into the unified PC/Console PLAY Hub. Turn OFF for Classic PS2 Menus."));
    r.push_back(toggle("pause", "PAUSE GAME IN THIS MENU", cfg_.pause_in_menu, "LIVE",
                       "Holds the game while this menu is open (never during online play)."));
    r.push_back(toggle("fast_boot", "FAST BOOT", cfg_.fast_boot, "NEXT LAUNCH",
                       "Skips startup intro movies, title screen, and artificial loading delays."));
    r.push_back(toggle("skip_memcard", "SKIP MEMCARD DELAYS", cfg_.skip_memcard, "NEXT LAUNCH",
                       "Skips PS2 memory card boot hold delays while still loading your save."));
    r.push_back(header("DRIVING & NETWORK"));
    bool online_connected = false;
    if (net_) {
        const auto p = net_->snapshot().phase;
        online_connected = (p != game_frontend::Snapshot::Phase::Offline &&
                            p != game_frontend::Snapshot::Phase::Disconnected &&
                            p != game_frontend::Snapshot::Phase::Error);
    }
    r.push_back(toggle("recovery", "MANUAL RECOVERY ONLY", cfg_.manual_recovery, online_connected ? "HOST RULE ONLINE" : "LIVE",
                       "No automatic wrong-way or upside-down countdown for humans; SELECT still recovers. AI unchanged."));
    r.push_back(toggle("durability", "PER-CAR DURABILITY", cfg_.car_durability, online_connected ? "HOST RULE ONLINE" : "LIVE",
                       "Each car's own damage scale from its files (the game's menus already rate cars by it)."));
    Row nick = action("nickname", "SCREEN NAME", text_id_ == "nickname" ? text_ + "_" :
                      (cfg_.nickname.empty() ? "RANDOM" : cfg_.nickname), "Leave blank for a random name.");
    nick.kind = RowKind::Text;
    r.push_back(nick);
    r.push_back(choice("snapshot_buffer", "REMOTE CAR SMOOTHING", std::to_string(cfg_.snapshot_buffer_ms) + " ms", "LIVE",
                       "Longer buffering smooths uneven packet arrivals. Shorter buffering shows recent movement sooner."));
    r.push_back(header("DIAGNOSTICS"));
    r.push_back(toggle("verbose_logging", "VERBOSE LOGGING", cfg_.verbose_logging, "LIVE",
                       "Records detailed runtime diagnostics (frame pacing, rendering, audio, I/O) to the session log. "
                       "Can also be enabled with --verbose or EOD_VERBOSE=1."));
    r.push_back(toggle("visual_inspector", "VISUAL INSPECTOR (F9)", host_.visual_inspector_active, "LIVE",
                       "Pauses simulation and lets you click any 3D surface, car, or HUD/UI element to dump "
                       "debug_inspect/shot.png and debug_inspect/context.json."));
    r.push_back(info("log_path", "SESSION LOG",
                     host_.log_path.empty() ? "AUTO (APP SUPPORT / LOGS)" : host_.log_path,
                     "Persistent session logs are written automatically on every launch with automatic rotation."));
    r.push_back(info("crash_dir", "CRASH DUMPS",
                     host_.crash_dir.empty() ? "AUTO (APP SUPPORT / CRASHES)" : host_.crash_dir,
                     "Crash dumps (.dmp on Windows) and crash reports (.txt) are saved here automatically on a crash."));
}

void Menu::rows_inputs(std::vector<Row> &r) {
    r.push_back(header("PLAYERS"));
    for (int p = 0; p < 4; p++) {
        const std::string name = friendly_device_name(host_.device[p], host_.xbox[p]);
        std::string value = name.empty() ? "NOT CONNECTED" : upper(name);
        if (swap_from_ == p) value = "SWAP WITH...";
        const std::string id = "dev" + std::to_string(p + 1);
        const std::string label = "PLAYER " + std::to_string(p + 1);
        Row d = action(id.c_str(), label.c_str(), value,
                       swap_from_ >= 0 ? "Pick the second player to swap controllers with (B cancels)."
                                       : "Controllers fill free players as they are plugged in. Press A here, then on "
                                         "another player, to swap their controllers.");
        d.good = !name.empty();
        r.push_back(d);
    }
#ifndef _WIN32
    static const char *kb[] = {"AUTO", "OFF", "P1", "P2"};
    int k = std::clamp(cfg_.keyboard_port + 1, 0, 3);
    r.push_back(choice("kbport", "KEYBOARD & MOUSE", kb[k], "LIVE",
                       "AUTO: the keyboard is P1 alone, or P2 next to a P1 controller."));
    r.push_back(choice("padlayout", "CONTROLLER LAYOUT", cfg_.controller_layout == "modern" ? "TRIGGERS (DEFAULT)" : "ORIGINAL (PS2)",
                       "LIVE", "TRIGGERS: RT is analog gas and LT analog brake (proportional travel); RB/R1 (and R3) fire "
                       "chickens and turbo boost (L2). ORIGINAL: the PS2 mapping, triggers are L2/R2."));
    r.push_back(choice("kblayout", "KEYBOARD LAYOUT", cfg_.keyboard_layout == "racing" ? "RACING (WASD/ARROWS)" : "ORIGINAL (KEYS BELOW)",
                       "LIVE", "Racing: context-aware WASD and arrows. Original: the PS2 keys below."));
#endif
    r.push_back(toggle("vibration", "VIBRATION", cfg_.vibration, "LIVE", "Controller rumble."));
    for (int p = 0; p < 2; p++) {
        r.push_back(header(p ? "PLAYER 2 STICK" : "PLAYER 1 STICK"));
        const char *help = "Input mapping only: the car's physics is untouched.";
        r.push_back(choice(p ? "dz2" : "dz1", "INNER DEADZONE", percent(cfg_.stick_deadzone[p]), "LIVE", help));
        r.push_back(choice(p ? "out2" : "out1", "OUTER DEADZONE", percent(cfg_.stick_outer[p]), "LIVE", help));
        r.push_back(choice(p ? "curve2" : "curve1", "STEERING RESPONSE", curve_label(cfg_.stick_curve[p]), "LIVE",
                           "1.00 is linear. Higher values give finer steering near the centre (input mapping only)."));
        r.push_back(choice(p ? "tdz2" : "tdz1", "TRIGGER DEADZONE", percent(cfg_.trigger_deadzone[p]), "LIVE",
                           "Analog gas (RT) and brake (LT) travel ignored before the pedal starts (input mapping only)."));
        r.push_back(choice(p ? "tcurve2" : "tcurve1", "TRIGGER RESPONSE", curve_label(cfg_.trigger_curve[p]), "LIVE",
                           "1.00 is linear. The game reads the trigger as proportional gas/brake pressure."));
    }
    r.push_back(header("CONTROLLER BINDINGS (READ-ONLY)"));
    {
#ifdef _WIN32
        const bool modern = true;  // Driving uses analog triggers (RT/LT = gas/brake); RB/R1 = chicken launch / turbo.
#else
        const bool modern = cfg_.controller_layout == "modern";
#endif
        struct B { const char *pad, *ps2, *use; };
        const B list[] = {
            {"A / CROSS", "CROSS", "accept / gas (digital)"},
            {"B / CIRCLE", "CIRCLE", "back / change view"},
            {"X / SQUARE", "SQUARE", "brake (digital)"},
            {"Y / TRIANGLE", "TRIANGLE", "reverse"},
            {"LB / L1", "L1", "L1 (native; hold LB+RB for cheat combos)"},
            {"RB / R1", modern ? "L2" : "R1", modern ? "chicken launch / turbo boost" : "R1 (native)"},
            {modern ? "RT" : "RT / R2", modern ? "CROSS PRESSURE" : "R2", modern ? "analog gas" : "R2 (native)"},
            {modern ? "LT" : "LT / L2", modern ? "SQUARE PRESSURE" : "L2", modern ? "analog brake" : "L2: weapon (Battle) / look back"},
            {modern ? "RIGHT STICK CLICK" : "R3", modern ? "L2" : "R3", modern ? "chicken launch / turbo / look back" : "R3"},
            {modern ? "LEFT STICK CLICK" : "L3", modern ? "R2" : "L3", modern ? "R2 (reverse)" : "L3"},
            {"BACK / SELECT", "SELECT", "recover car"},
            {"START", "START", "pause; START+SELECT opens this menu"},
        };
        for (const B &b : list) {
            Row row = info("bind", b.pad, upper(std::string(b.ps2)) + "  -  " + upper(b.use),
                           "Controllers use this fixed mapping; the game's own controller options choose what each "
                           "PS2 button does. The labels for L1/R1/L2/R2 actions are from the game's default scheme.");
            r.push_back(row);
        }
    }
    r.push_back(header("KEYBOARD BINDINGS (PS2 BUTTONS)"));
    for (int i = 0; i < KEY_COUNT; i++) {
        Row b = action("key", upper(kPadKeyLabels[i]).c_str(), rebind_ == i ? "PRESS A KEY..." : upper(cfg_.keys[i].empty() ? "-" : cfg_.keys[i]),
                       "Select, then press the new key (Esc cancels). Controllers use the fixed DualShock layout: "
                       "A/Cross, B/Circle, X/Square, Y/Triangle, bumpers L1/R1, triggers L2/R2.");
        b.id = "key" + std::to_string(i);
        r.push_back(b);
    }
}

void Menu::rows_mods(std::vector<Row> &r) {
    using St = MusicSong::Status;
    music_songs_.clear();
    int done = 0, total = 0;
    bool scanning = false;
    if (music_) {
        music_songs_ = music_->songs();
        music_->progress(done, total, scanning);
    }
    if (music_open_) {
        int on = 0, skipped = 0;
        for (const MusicSong &m : music_songs_) {
            on += m.status == St::Ready && m.enabled;
            skipped += m.status == St::Skipped || m.status == St::Protected;
        }
        r.push_back(header("CUSTOM MUSIC"));
        if (scanning) {
            Row p = info("musicscan", "SCANNING MUSIC", std::to_string(done) + " / " + std::to_string(total),
                         "Decoding your songs in the background. Finished songs join the game's music right away.");
            r.push_back(p);
        }
        for (size_t i = 0; i < music_songs_.size(); i++) {
            const MusicSong &m = music_songs_[i];
            Row row;
            row.id = "song" + std::to_string(i);
            row.label = m.name;
            switch (m.status) {
            case St::Ready:
                row.kind = RowKind::Check;
                row.checked = m.enabled;
                row.note = "LIVE";
                row.help = "Plays in the game's music rotation (menus and races) with the original songs. "
                           "Takes effect the next time the game picks a song.";
                break;
            case St::Skipped:
            case St::Protected:
                row.kind = RowKind::Action;  // selectable, so the reason shows in the details panel
                row.id = "songx" + std::to_string(i);
                row.value = m.status == St::Protected ? "PROTECTED" : "SKIPPED";
                row.warn = true;
                row.help = (m.status == St::Protected ? "Protected: " : "Skipped: ") + m.reason;
                break;
            default:
                row.kind = RowKind::Info;
                row.value = m.status == St::Decoding ? "DECODING" : "WAITING";
                row.help = "Not decoded yet.";
                break;
            }
            r.push_back(row);
        }
        if (music_songs_.empty() && !scanning)
            r.push_back(info("musicnone", "NO SONGS FOUND", "", ("Put music files (MP3, M4A, FLAC, WAV...) in " + (music_ ? music_->folder() : std::string()) +
                                                                  " (folders are fine). They are found when this menu opens.").c_str()));
        r.push_back(action("musicback", "BACK", on == 0 && skipped == 0 ? "" : std::to_string(on) + " ON", "Back to the mods."));
        return;
    }
    // outside the music sub-list the MODS tab is the mod manager's grid (mod_manager.h), not rows
    if (net_) {
        const auto p = net_->snapshot().phase;
        mods_.set_online(p != game_frontend::Snapshot::Phase::Offline && p != game_frontend::Snapshot::Phase::Disconnected &&
                         p != game_frontend::Snapshot::Phase::Error);
    }
    if (music_) {
        int ready = 0, skipped = 0;
        for (const MusicSong &m : music_songs_) {
            ready += m.status == St::Ready;
            skipped += m.status == St::Skipped || m.status == St::Protected;
        }
        std::string v = std::to_string(ready) + (ready == 1 ? " SONG" : " SONGS");
        if (skipped) v += ", " + std::to_string(skipped) + " SKIPPED";
        if (scanning) v += "  SCANNING " + std::to_string(done) + "/" + std::to_string(total);
        mods_.set_music(true, v);
    } else {
        mods_.set_music(false, "");
    }
}

void Menu::rows_cheats(std::vector<Row> &r) {
    bool online_connected = false;
    if (net_) {
        const auto p = net_->snapshot().phase;
        online_connected = (p != game_frontend::Snapshot::Phase::Offline &&
                            p != game_frontend::Snapshot::Phase::Disconnected &&
                            p != game_frontend::Snapshot::Phase::Error);
    }
    auto fmt_x = [](float v) {
        char buf[32];
        snprintf(buf, sizeof buf, "%.2fX", v);
        return std::string(buf);
    };
    auto fmt_s = [](float v) {
        char buf[32];
        snprintf(buf, sizeof buf, "%.2f S", v);
        return std::string(buf);
    };
    r.push_back(header(online_connected ? "CAREER UNLOCKS (OFFLINE ONLY)" : "CAREER UNLOCKS"));
    r.push_back(toggle("unlock", "UNLOCK ALL", cfg_.unlock_all, "NEXT LAUNCH",
                       "All tracks, cars, dares and feat prizes unlocked out of the box."));
    r.push_back(toggle("career_cheats", "CHEATS IN CAREER", cfg_.career_cheats, "LIVE",
                       "Lets unlocked cheat feats work in Career too."));
    r.push_back(toggle("cu_money", "CAREER MONEY FLOOR", cfg_.career_money, "LIVE",
                       "Career money never drops below $10,000, so every car and part can be bought. Winnings still add."));
    r.push_back(toggle("cu_rank", "CAREER RANK ON TOP", cfg_.career_rank, "LIVE",
                       "Your Career rank is held at the top (shown 1st) without ending the Career."));
    r.push_back(toggle("cu_open", "ALL SHOPS AND EVES OPEN", cfg_.career_open, "LIVE",
                       "Upgrades, Time Challenges, Troy's Place, the dealer and every Eve are open from the start."));
    r.push_back(toggle("cu_cars", "DEALER SELLS EVERY CAR", cfg_.career_all_cars, "NEXT VISIT",
                       "The dealer shows a new page of cars on every visit and covers every car, The Phantom, the Cup Car and special vehicles."));
    r.push_back(toggle("cu_swap", "FREE CAR SWAPPING", cfg_.career_free_swap, "LIVE",
                       "Selling or trading a car refunds its full price, so you can try every car at no loss."));
    r.push_back(toggle("cu_kill", "KILLABLE CHALLENGERS", cfg_.career_killable, "LIVE",
                       "Highway and Malt Shop challengers in Career free roam can take full damage and be wrecked."));

    r.push_back(header(online_connected ? "GAMEPLAY CHEATS (OFFLINE ONLY)" : "GAMEPLAY CHEATS"));
    r.push_back(toggle("turbo", "TURBO BOOST", cfg_.cheat_turbo, "LIVE",
                       "Press RB / R1 (or L2 in classic controls) while driving for a burst of turbo speed."));
    r.push_back(toggle("chickens", "CHICKEN FIGHT", cfg_.cheat_chickens, "LIVE",
                       "Press RB / R1 (or L2 in classic controls) while driving to launch explosive chickens."));
    r.push_back(toggle("invincible", "INVINCIBILITY", cfg_.cheat_invincible, "LIVE",
                       "Your car takes no wreck damage. AI opponents still take normal damage."));

    r.push_back(header(online_connected ? "FEAT PRIZES (OFFLINE ONLY)" : "FEAT PRIZES"));
    static constexpr struct { uint32_t bit; const char *label, *help; } kPrizes[] = {
        {mutator::FB_DEADLY_AMBITION, "DEADLY AMBITION", "The leader's health slowly drains away."},
        {mutator::FB_RAIN_CHICKENS, "BUH-KWAWK", "Partly cloudy with a 100% chance of chickens. Turns Chicken Fight off."},
        {mutator::FB_HARDCORE, "HARDCORE MODE", "Possibly harder than you will enjoy."},
        {mutator::FB_FAST_FORWARD, "FAST FORWARD", "Impatient? Everything runs faster."},
        {mutator::FB_SEPIA, "OLDE TYME RACYNG", "Newly discovered racing footage from 1912."},
        {mutator::FB_AI_VENGEANCE, "AI VENGEANCE", "Vengeful drivers lay the smack down on you."},
        {mutator::FB_ONE_HIT_KILLS, "PRECIOUS CARS", "One hit and you are out."}};
    for (const auto &p : kPrizes) r.push_back(toggle(("prize:" + std::to_string(p.bit)).c_str(), p.label, prize_on(p.bit), "LIVE", p.help));

    r.push_back(header("CHEAT TUNING"));
    r.push_back(choice("turbo_scale", "TURBO POWER", fmt_x(cfg_.turbo_scale), "LIVE",
                       "Turbo boost thrust and top speed multiplier."));
    r.push_back(choice("chicken_reload", "CHICKEN RELOAD", fmt_s(cfg_.chicken_reload), "LIVE",
                       "Seconds between chicken shots."));
    r.push_back(choice("chicken_force", "CHICKEN BLAST FORCE", fmt_x(cfg_.chicken_force_scale), "LIVE",
                       "Explosion knockback force multiplier."));
    r.push_back(choice("chicken_size", "CHICKEN BLAST SIZE", fmt_x(cfg_.chicken_radius_scale), "LIVE",
                       "Explosion blast radius multiplier."));
}

const char *Menu::online_modal_title() const {
    if (tab_ != Tab::Play || error_active()) return nullptr;
    switch (online_dialog_) {
    case OnlineDialog::Connecting:
        return join_attempt_ && join_attempt_->kind == game_frontend::Command::Kind::Host
            ? "SETTING UP LOBBY" : "CONNECTING TO LOBBY";
    case OnlineDialog::Failure: return online_error_title_.empty() ? (joined_lobby_ ? "SESSION ENDED" : "CONNECTION FAILED") : online_error_title_.c_str();
    case OnlineDialog::None: return nullptr;
    }
    return nullptr;
}

void Menu::remember_join(const game_frontend::Command &command) {
    joined_lobby_ = false;
    join_attempt_ = std::make_unique<game_frontend::Command>(command);
}

void Menu::submit_join(game_frontend::Command command) {
    remember_join(command);
    net_->submit(std::move(command));
}

void Menu::cancel_join() {
    joined_lobby_ = false;
    join_attempt_.reset();
    online_dialog_ = OnlineDialog::None;
    if (net_) net_->submit({game_frontend::Command::Kind::Cancel});
}

void Menu::close_map_picker() {
    if (map_return_row_ >= 0) {
        sel_[int(Tab::Play)] = map_return_row_;
        map_return_row_ = -1;
    }
}

void Menu::rows_play(std::vector<Row> &r) {
    using SK = game_frontend::SessionKind;
    using P = game_frontend::Snapshot::Phase;
    game_frontend::Snapshot s;
    if (net_) {
        net_->viewing_online();
        s = net_->snapshot();
    }
    const bool net_busy = s.phase != P::Offline && s.phase != P::Disconnected && s.phase != P::Error;
    const bool net_failed = !net_busy && !s.error.empty();
    if (net_busy || net_failed) {
        session_kind_ = SK::Online;
        rows_online(r);
        return;
    }
    if (unified_results::eve_pick_active()) {  // Career Choose Eve (src/hle_career.cpp f_003711E8)
        session_kind_ = SK::Career;
        const unified_results::PickScreen pick = unified_results::eve_pick_screen();
        r.push_back(header(pick.title.c_str()));
        if (!pick.note.empty()) r.push_back(header(pick.note.c_str()));
        for (const auto &o : pick.options)
            r.push_back(action(("eve_pick_" + std::to_string(o.id)).c_str(), upper(o.name).c_str(), o.value, o.help.c_str()));
        r.push_back(action("eve_pick_back", pick.back_label.c_str(), "[ BACK ]", pick.back_help.c_str()));
        return;
    }
    static const char *kSessionLabels[4] = {"CAREER", "SOLO PLAY", "SPLIT-SCREEN", "ONLINE MULTIPLAYER"};
    r.push_back(choice("play_session", "SESSION", kSessionLabels[(int)session_kind_], "LIVE",
                       "Switch between Career, Solo Play, local Split-Screen (2 to 4 players), and Online Multiplayer."));
    if (session_kind_ == SK::Online) {
        rows_online(r);
        return;
    }
    online_dialog_ = OnlineDialog::None;
    pic_track_ = offline_track_;
    resolve_seats();
    pic_car_ = split_seats_[0].vehicle_num;
    if (session_kind_ == SK::Career) {
        if (is_new_career_confirm(this)) {
            r.push_back(header("START A NEW CAREER? EXISTING PROGRESS WILL BE OVERWRITTEN"));
            Row go = action("career_new_confirm", "YES, START NEW CAREER", "[ OVERWRITE ]",
                            "Start a New Career? Existing progress will be overwritten.");
            go.warn = true;
            r.push_back(go);
            r.push_back(action("career_new_cancel", "CANCEL", "[ KEEP SAVE ]",
                               "Keep your existing Career and go back."));
            return;
        }
        static const char *kPlaces[8] = {
            "HOME BASE", "MALT SHOP (TJ'S)", "CHOOSE NEXT EVE", "DEALER (SCRAPYARD)",
            "GARAGE & UPGRADES", "TIME GATE 1", "TIME GATE 2", "TROY'S PLACE"
        };
        r.push_back(header("CAREER COMMAND CENTER"));
        r.push_back(action("career_continue", "CONTINUE CAREER", "[ PLAY ]",
                           "Jump straight into Career Free Roam at your selected warp destination."));
        r.push_back(choice("career_warp", "WARP TARGET", kPlaces[std::clamp(career_warp_idx_, 0, 7)], "LIVE",
                           "Destination in Career Free Roam when continuing Career."));
        r.push_back(action("career_new", "NEW CAREER", "[ START NEW ]",
                           "Begin a fresh Career from rank 100."));
        return;
    }
    const bool split = (session_kind_ == SK::SplitScreen);
    r.push_back(header(split ? "SPLIT-SCREEN MATCH SETUP" : "SOLO MATCH SETUP"));
    if (split) {
        Row seats = action("seat_setup", "PLAYERS",
                           seat_devices_.size() >= 2 ? std::to_string(seat_devices_.size()) + " JOINED" : "PRESS TO JOIN",
                           "Each player presses A (Cross) on their own controller to join; the keyboard joins with Enter. "
                           "Player count = the players who joined (2 to 4).");
        seats.good = seat_devices_.size() >= 2;
        r.push_back(seats);
    }
    const std::string mode_val = (offline_preset_ == mutator::PRESET_DESTRUCTIONWARE)
                                     ? std::string("DESTR. WARE")
                                     : (offline_preset_ > 0 ? mutator::preset_label(offline_preset_) : upper(offline_event_));
    const std::string map_val = offline_custom_map_.empty() ? upper(offline_track_) : upper(offline_custom_map_);
    r.push_back(action("open_mode_browser", "BROWSE MODES", mode_val,
                       "Browse all default game modes, party modes, and custom modes."));
    r.push_back(action("open_map_browser", "BROWSE MAPS", map_val,
                       "Browse all retail tracks and installed custom maps."));
    if (!split) {
        r.push_back(action("open_car_browser", "BROWSE CARS", upper(split_seats_[0].car_model),
                           "Browse all vanilla and modded cars sorted by class."));
        r.push_back(choice("seat0_paint", "PAINT", "PAINT " + std::to_string(split_seats_[0].paint + 1), "NEXT MATCH",
                           "Cycle paint schemes for your selected car."));
        Row garage = action("seat0_garage", "GARAGE", "[ OPEN ]", "Customize your selected car before the match.");
        garage.enabled = split_seats_[0].vehicle_num != 0;
        r.push_back(garage);
    } else {
        for (int i = 0; i < split_players_ && i < 4; ++i) {
            const std::string id = "seat" + std::to_string(i) + "_car";
            const std::string lbl = "PLAYER " + std::to_string(i + 1) + " CAR";
            const std::string help = "Choose a car for Player " + std::to_string(i + 1) +
                                     " (Left/Right cycles all cars; Accept opens the car browser).";
            r.push_back(choice(id.c_str(), lbl.c_str(),
                               upper(split_seats_[i].car_model) + " (#" + std::to_string(split_seats_[i].paint + 1) + ")",
                               "NEXT MATCH", help.c_str()));
            Row garage = action(("seat" + std::to_string(i) + "_garage").c_str(),
                                ("PLAYER " + std::to_string(i + 1) + " GARAGE").c_str(),
                                "[ OPEN ]", "Customize this seat’s selected car.");
            garage.enabled = split_seats_[i].active && split_seats_[i].vehicle_num != 0;
            r.push_back(garage);
        }
        r.push_back(action("open_car_browser", "BROWSE CARS", upper(split_seats_[0].car_model),
                           "Browse all vanilla and modded cars sorted by class."));
    }
    uint32_t event_type_code = 0;
    for (size_t ti = 0; ti < s.retail_tracks.size() && ti < s.retail_track_events.size() && ti < s.retail_track_event_types.size(); ++ti) {
        if (s.retail_tracks[ti] != offline_track_) continue;
        const auto &evs = s.retail_track_events[ti];
        const auto &types = s.retail_track_event_types[ti];
        for (size_t ei = 0; ei < evs.size() && ei < types.size(); ++ei) {
            if (evs[ei] == offline_event_) { event_type_code = types[ei]; break; }
        }
        break;
    }
    const auto mode_group = match_rules::classify_mode(offline_event_, event_type_code, offline_preset_);
    if (match_rules::mode_uses_laps(mode_group)) {
        r.push_back(choice("play_laps", "LAPS", offline_laps_ < 1 ? std::string("GAME DEFAULT") : std::to_string(offline_laps_) + " LAPS",
                           "NEXT MATCH", "Races, Gauntlet and Detention: number of laps (1-50)."));
    }
    if (match_rules::mode_uses_kills(mode_group, offline_preset_)) {
        r.push_back(choice("play_kills", "KILLS TO WIN", match_rules::kills_label(offline_rules_.kills), "NEXT MATCH",
                           "Battle: net kills a driver needs to win (1-999)."));
    }
    if (match_rules::mode_uses_time_limit(mode_group)) {
        r.push_back(choice("play_time", "TIME LIMIT", match_rules::time_label(offline_rules_.time_limit_s), "NEXT MATCH",
                           "Soccer, Capture the Flag and Wrangling: match length."));
    }
    if (match_rules::mode_uses_flags(mode_group)) {
        r.push_back(choice("play_flags", "FLAGS TO WIN", match_rules::flags_label(offline_rules_.flags), "NEXT MATCH",
                           "Capture the Flag: captures a driver needs to win."));
    }
    if (match_rules::mode_uses_targets(mode_group)) {
        r.push_back(choice("play_targets", "TARGETS / ROLES", match_rules::targets_label(offline_rules_.targets), "NEXT MATCH",
                           "Gauntlet, Detention, Wrangling and Soccer: hearses, buses, quarries, or balls (GAME DEFAULT, ALL VS 1, or 2-127)."));
    }
    const int ai_fill = static_cast<int>(battle_layout::kMaxCars) - (split ? std::clamp(split_players_, 2, 4) : 1);
    const std::string ai_str = offline_ai_bots_ < 0 ? "GAME DEFAULT"
                             : offline_ai_bots_ == 0 ? "OFF (0 BOTS)"
                             : offline_ai_bots_ >= ai_fill ? "FILL (" + std::to_string(ai_fill) + " BOTS)"
                             : std::to_string(offline_ai_bots_) + " BOTS";
    const std::string ai_help = "Number of AI opponents to spawn (up to " + std::to_string(battle_layout::kMaxCars) + " cars in any event).";
    r.push_back(choice("play_ai", "AI BOTS", ai_str, "NEXT MATCH", ai_help.c_str()));
    r.push_back(action("open_rules_drawer", "CUSTOMIZE RULES", "[ X / CONFIGURE ]",
                       "Tune mode rules, weapons/feats, physics traits, and save custom JSON gametypes."));
    Row launch = action(split ? "launch_split" : "launch_solo",
                        split ? "START SPLIT-SCREEN" : "LAUNCH SOLO EVENT",
                        "[ >>> LAUNCH <<< ]",
                        "Launch directly into the configured match.");
    launch.good = true;
    r.push_back(launch);
}

void Menu::rows_rules_drawer(std::vector<Row> &r) {
    static const char *kTabs[4] = {"MODE RULES", "FEATS & WEAPONS", "PHYSICS & SCALE", "BOTS & ROLES"};
    game_frontend::Snapshot snap;
    if (net_) snap = net_->snapshot();
    using P = game_frontend::Snapshot::Phase;
    const bool online_connected = snap.phase != P::Offline && snap.phase != P::Disconnected && snap.phase != P::Error;
    const bool guest_ro = online_connected && !snap.is_host;
    const auto &draft = (guest_ro && !snap.mutator_draft.name.empty()) ? snap.mutator_draft : mutator_draft_;

    r.push_back(header((std::string(guest_ro ? "HOST RULES (READ-ONLY)  -  " : "CUSTOMIZE RULES  -  ") + kTabs[std::clamp(rules_tab_, 0, 3)]).c_str()));
    r.push_back(choice("rules_subtab", "SECTION", kTabs[std::clamp(rules_tab_, 0, 3)], "LIVE",
                       "Switch between Mode Rules, Feats & Weapons, Physics & Scale, and Bots & Roles."));
    auto fmt = [](float v, const char *u) { char b[32]; snprintf(b, sizeof b, "%.2f%s", v, u); return std::string(b); };
    auto ro_choice = [&](const char *id, const char *lbl, const std::string &val, const char *note, const char *help) {
        return guest_ro ? info(id, lbl, val, "Controlled by the host.") : choice(id, lbl, val, note, help);
    };
    auto ro_toggle = [&](const char *id, const char *lbl, bool on, const char *note, const char *help) {
        return guest_ro ? info(id, lbl, on ? "ON" : "OFF", "Controlled by the host.") : toggle(id, lbl, on, note, help);
    };
    if (rules_tab_ == 0) {
        r.push_back(ro_choice("draft_preset", "BASE PRESET", mutator::preset_label(draft.preset_id), "LIVE",
                              mutator::preset_description(draft.preset_id)));
        if (match_rules::mode_uses_tips_fuse(draft.preset_id, draft.rule_flags)) {
            r.push_back(ro_choice("draft_fuse", "TIPS FUSE", fmt(draft.tips_fuse_sec, " S"), "LIVE",
                                  "Personal Hot Potato fuse duration in Tips (Tag) mode."));
        }
        if (match_rules::mode_is_battle_royale(draft.preset_id, draft.rule_flags)) {
            r.push_back(ro_choice("draft_storm_r", "STORM START RADIUS", fmt(draft.storm_radius_m, " M"), "LIVE",
                                  "Initial safe-zone storm radius in Battle Royale."));
            r.push_back(ro_choice("draft_storm_s", "STORM SHRINK RATE", fmt(draft.storm_shrink_mps, " M/S"), "LIVE",
                                  "How fast the Battle Royale storm closes in."));
            r.push_back(ro_choice("draft_storm_dps", "STORM DAMAGE", fmt(draft.storm_dps * 100.0f, "%/S"), "LIVE",
                                  "Damage per second outside the safe zone."));
        }
        if (match_rules::mode_uses_fiesta_interval(draft.preset_id, draft.rule_flags)) {
            r.push_back(ro_choice("draft_fiesta", "FIESTA INTERVAL", fmt(draft.fiesta_interval_sec, " S"), "LIVE",
                                  "Seconds between trait & weapon rerolls in Fiesta Roulette."));
        }
        if (match_rules::mode_uses_shuffle_rounds(draft.preset_id)) {
            r.push_back(ro_toggle("draft_shuffle", "SHUFFLE MICRO-ROUNDS", draft.shuffle_rounds, "LIVE",
                                  "Randomize DestructionWare micro-round order."));
        }
    } else if (rules_tab_ == 1) {
        const bool wp_ok = draft.uses_weapons;
        constexpr uint32_t kChickenBits = mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR | mutator::FB_RAIN_CHICKENS;
        const bool chickens_on = wp_ok && (draft.feat_bits & kChickenBits) != 0;
        r.push_back(ro_toggle("draft_turbo", "TURBO BOOST", (draft.feat_bits & mutator::FB_TURBO) != 0, "LIVE",
                              "Enable RB / R1 (or L2 in classic controls) Turbo Boost."));
        if (wp_ok) {
            r.push_back(ro_toggle("draft_chickens", "CHICKEN FIGHT", (draft.feat_bits & mutator::FB_CHICKEN_STRAIGHT) != 0,
                                  "LIVE", "Enable straight-shot explosive chickens."));
        }
        if (chickens_on) {
            r.push_back(ro_choice("draft_chicken_reload", "CHICKEN RELOAD", fmt(draft.chicken_reload_sec, " S"),
                                  "LIVE", "Seconds between chicken shots."));
            r.push_back(ro_choice("draft_chicken_force", "CHICKEN BLAST FORCE", fmt(draft.chicken_force_scale, "X"),
                                  "LIVE", "Explosion knockback impulse multiplier."));
        }
        r.push_back(ro_toggle("draft_ohk", "ONE-HIT KILLS", (draft.feat_bits & mutator::FB_ONE_HIT_KILLS) != 0, "LIVE",
                              "Qualifying impacts instantly wreck opponents."));
        r.push_back(ro_toggle("draft_deadly", "DEADLY AMBITION", (draft.feat_bits & mutator::FB_DEADLY_AMBITION) != 0, "LIVE",
                              "1st-place car gradually loses health."));
        r.push_back(ro_toggle("draft_invincible", "INVINCIBLE CARS", (draft.feat_bits & mutator::FB_INVINCIBLE) != 0, "LIVE",
                              "Suppresses mechanical wreck damage."));
    } else if (rules_tab_ == 2) {
        r.push_back(ro_choice("draft_grav", "GRAVITY SCALE", fmt(draft.gravity_scale, "X"), "LIVE",
                              "Multiplies world gravity (0.25x Moon -> 2.50x Heavy)."));
        r.push_back(ro_choice("draft_mass", "CAR MASS SCALE", fmt(draft.mass_scale, "X"), "LIVE",
                              "Multiplies vehicle collision mass."));
        r.push_back(ro_choice("draft_grip", "TIRE GRIP SCALE", fmt(draft.grip_scale, "X"), "LIVE",
                              "Scales tire traction (low = ice drift, high = slot-car grip)."));
        r.push_back(ro_choice("draft_torque", "ENGINE TORQUE", fmt(draft.torque_scale, "X"), "LIVE",
                              "Scales drive acceleration and boost impulse."));
        r.push_back(ro_choice("draft_speed", "TOP SPEED CAP", fmt(draft.top_speed_scale, "X"), "LIVE",
                              "Scales maximum speed limit."));
        r.push_back(ro_choice("draft_dmg", "DAMAGE TAKEN", fmt(draft.damage_taken_scale, "X"), "LIVE",
                              "Scales collision damage received."));
    } else {
        const int shown_ai = online_connected ? snap.lobby_ai_count : offline_ai_bots_;
        const std::string ai_str = shown_ai < 0 || shown_ai > static_cast<int>(battle_layout::kMaxCars) ? "GAME DEFAULT"
                                 : shown_ai == static_cast<int>(battle_layout::kMaxCars) ? "FILL TO MAX"
                                 : shown_ai == 0 ? "OFF (0 BOTS)"
                                 : std::to_string(shown_ai) + " BOTS";
        const std::string ai_help = "Control AI opponent fill count up to " + std::to_string(battle_layout::kMaxCars) + " total cars.";
        r.push_back(ro_choice("play_ai", "AI BOT FILL", ai_str, "NEXT MATCH", ai_help.c_str()));
        if (!guest_ro) {
            r.push_back(action("draft_save_json", "SAVE AS CUSTOM JSON", "[ SAVE TO MODS/GAMETYPES ]",
                               "Auto-slugs and saves this ruleset to mods/gametypes/<id>.json (no keyboard required)."));
        }
    }
    r.push_back(action("rules_back", "DONE / BACK TO LOBBY", "[ BACK ]", "Return to the PLAY lobby."));
}

void Menu::rows_quick_rail(std::vector<Row> &r) {
    game_frontend::Snapshot s;
    if (net_) s = net_->snapshot();
    const bool in_career = (s.ee_state == 5 || s.ee_state == 6 || s.ee_state == 7);
    const bool in_career_roam = (s.ee_state == 6); // EEStateKind::CareerRoam
    const bool in_career_eve = (s.ee_state == 7); // EEStateKind::CareerEve
    const bool in_online = (s.phase == game_frontend::Snapshot::Phase::Racing ||
                            s.phase == game_frontend::Snapshot::Phase::Loading);
    if (save_prompt_) {
        r.push_back(header("LEAVE CAREER?"));
        r.push_back(action("save_jump_save", "SAVE & SWITCH", "[ SAVE FIRST ]",
                           "Save Career progress to Memory Card + Extended Garage before switching modes."));
        r.push_back(action("save_jump_discard", "SWITCH WITHOUT SAVING", "[ DISCARD ]",
                           "Exit Career cleanly without saving."));
        r.push_back(action("save_jump_cancel", "CANCEL", "[ STAY ]", "Return to the pause rail."));
        return;
    }
    r.push_back(header("QUICK PAUSE"));
    r.push_back(action("qr_resume", "RESUME DRIVING", "[ PLAY ]", "Close the quick rail and return to the action."));
    r.push_back(action("qr_scoreboard", "LIVE SCOREBOARD & RULES", quick_scoreboard_ ? "[ HIDE ]" : "[ SHOW ]",
                       "View the live roster, scores, roles, and active mutator rules."));
    if (in_career && !in_career_eve) {
        r.push_back(header("CAREER QUICK ACTIONS"));
        if (in_career_roam) {
            r.push_back(action("qr_paint_shop", "JUMP TO PAINT SHOP", "[ ENTER ]",
                               "Enter the garage with your current Career car. Save your paint and return to driving."));
        }
        r.push_back(action("qr_career_save", "SAVE CAREER NOW", "[ SAVE ]",
                           "Save your Career progress and extended garage immediately."));
        r.push_back(action("qr_warp_home", "WARP: HOME BASE", "[ WARP ]", "Teleport to your Trailer."));
        r.push_back(action("qr_warp_dealer", "WARP: DEALER", "[ WARP ]", "Teleport to Sweeny's Scrapyard."));
        r.push_back(action("qr_warp_garage", "WARP: GARAGE", "[ WARP ]", "Teleport to Upgrades & Paint."));
        r.push_back(action("qr_warp_malt", "WARP: MALT SHOP", "[ WARP ]", "Teleport to TJ's Diner."));
        r.push_back(action("qr_warp_troy", "WARP: TROY'S PLACE", "[ WARP ]", "Teleport to Troy's Place."));
        r.push_back(action("qr_warp_eve", "WARP: NEXT EVE", "[ WARP ]", "Teleport to Choose Eve."));
    } else if (!in_career && !in_online) {
        r.push_back(action("qr_rematch", "INSTANT REMATCH", "[ RESTART ]", "Relaunch this match immediately."));
    } else if (!in_career && s.is_host) {
        r.push_back(action("qr_next_round", "NEXT ROUND", "[ ADVANCE ]", "Advance to the next micro-round."));
        r.push_back(action("end_event", "BACK TO ONLINE LOBBY", "[ END RACE ]", "End the event and keep the room open."));
    }
    r.push_back(header("SWITCH MODE / JUMP TO"));
    const std::string crew_badge = s.crew.empty() ? "" : (" (" + std::to_string(s.crew.size()) + " CREW)");
    r.push_back(action("qr_jump_online", ("ONLINE MULTIPLAYER" + crew_badge).c_str(), "[ JUMP ]",
                       "Jump straight to Online Multiplayer (auto-unwinds cleanly)."));
    if (!in_career) {
        r.push_back(action("qr_jump_career", "CAREER MODE", "[ JUMP ]", "Jump straight to Career Free Roam."));
    }
    r.push_back(action("qr_jump_hub", "RETURN TO PLAY HUB", "[ HUB ]",
                       "Exit current session cleanly and return to the Unified PLAY Hub."));
    if (in_career || in_online || s.ee_state != 1) {
        Row force = action("qr_force_reset", "FORCE RESET TO PLAY HUB", "[ FORCE ]",
                           "Emergency exit from a stuck match, load, or Career back to the Play Hub.");
        force.warn = true;
        r.push_back(force);
    }
    r.push_back(action("qr_full_menu", "FULL MENU (MODS / CHEATS / GRAPHICS)", "[ OPEN ]",
                       "Open the full tabbed menu for Mods, Cheats, Graphics, Inputs, and Settings."));
}

void Menu::rows_error(std::vector<Row> &r) {
    if (browse_) {
        r.push_back(info("dir", "FOLDER", browse_dir_));
        for (const std::string &p : browse_entries_) {
            Row e;
            e.kind = RowKind::Action;
            if (p.empty()) {
                e.id = "use"; e.label = "USE THIS FOLDER"; e.value = "[ INSTALL ]";
                e.help = "The folder that holds SLUS_209.10, SYSTEM.CNF and DATA.";
            } else if (p == "..") {
                e.id = "up"; e.label = ".. (UP ONE FOLDER)";
            } else {
                fs::path fp(p);
                std::error_code ec;
                const bool dir = fs::is_directory(fp, ec);
                e.id = dir ? "dir:" + p : "file:" + p;
                e.label = fp.filename().string();
                e.value = dir ? ">" : "[ INSTALL ]";
                e.help = dir ? "Open this folder." : "Install the game from this disc image.";
            }
            r.push_back(e);
        }
        r.push_back(action("cancel", "BACK", "", ""));
        return;
    }
    if (error_disc_) r.push_back(action("browse", "CHOOSE YOUR DISC", "[ BROWSE ]",
                                        "Pick your North American v1.00 disc image (.iso, .bin/.cue) or the folder holding "
                                        "SLUS_209.10 and DATA. Your original files stay untouched."));
    if (error_fatal_) {  // a game panic: one plain choice (the id stays "quit"; the caller restarts the game)
        r.push_back(action("quit", "RETURN TO TITLE SCREEN", "", "Starts the game again from the title screen."));
        return;
    }
    r.push_back(action("retry", "TRY AGAIN", "", "Checks the content again."));
    r.push_back(action("quit", "QUIT", "", "Closes Eve of Destruction."));
}

void Menu::browse_into(const std::string &dir) {
    browse_ = true;
    browse_dir_ = dir;
    browse_entries_.clear();
    browse_entries_.push_back("");
    browse_entries_.push_back("..");
    std::error_code ec;
    std::vector<std::string> dirs, files;
    for (const auto &e : fs::directory_iterator(dir, fs::directory_options::skip_permission_denied, ec)) {
        const std::string name = e.path().filename().string();
        if (name.empty() || name[0] == '.') continue;
        std::error_code ec2;
        if (e.is_directory(ec2)) dirs.push_back(e.path().string());
        else {
            std::string ext = e.path().extension().string();
            for (char &c : ext) c = (char)tolower((unsigned char)c);
            if (ext == ".iso" || ext == ".bin" || ext == ".cue") files.push_back(e.path().string());
        }
    }
    std::sort(dirs.begin(), dirs.end());
    std::sort(files.begin(), files.end());
    for (auto &f : files) browse_entries_.push_back(f);
    for (auto &d : dirs) browse_entries_.push_back(d);
    sel_[(int)Tab::Count] = 1;
    scroll_[(int)Tab::Count] = 0;
}

void Menu::reset_tab(Tab t) {
    const Config d;
    switch (t) {
    case Tab::Graphics:
        cfg_.render_scale = 0; cfg_.aspect = "display"; cfg_.fullscreen = d.fullscreen; cfg_.vsync = d.vsync;
        cfg_.smooth_display = d.smooth_display; cfg_.frame_skip = d.frame_skip; cfg_.detail = d.detail; cfg_.fov = d.fov; cfg_.show_fps = d.show_fps;
        pending_width_ = cfg_.width; pending_height_ = cfg_.height;
        if (host_.legacy_modern_available && host_.plume_look == PlumeLook::Unavailable) {
            cfg_.modern_shadows = d.modern_shadows; cfg_.modern_soft_shadows = d.modern_soft_shadows;
            cfg_.modern_reflections = d.modern_reflections; cfg_.modern_ao = d.modern_ao; cfg_.modern_bloom = d.modern_bloom;
            cfg_.modern_vignette = d.modern_vignette; cfg_.modern_exposure = d.modern_exposure;
            cfg_.modern_haze = d.modern_haze; cfg_.modern_grade = d.modern_grade;
        }
        break;
    case Tab::Settings:
        cfg_.audio = d.audio; cfg_.volume = d.volume; cfg_.menu_music_volume = d.menu_music_volume;
        cfg_.music_volume = d.music_volume; cfg_.engine_volume = d.engine_volume;
        cfg_.sfx_volume = d.sfx_volume; cfg_.announcer_volume = d.announcer_volume;
        cfg_.voice_volume = d.voice_volume; cfg_.lower_game_during_voice = d.lower_game_during_voice;
        cfg_.unified_frontend = d.unified_frontend; cfg_.pause_in_menu = d.pause_in_menu;
        cfg_.fast_boot = d.fast_boot; cfg_.skip_memcard = d.skip_memcard;
        cfg_.manual_recovery = d.manual_recovery; cfg_.car_durability = d.car_durability;
        cfg_.verbose_logging = d.verbose_logging;
        break;
    case Tab::Inputs:
        for (int i = 0; i < KEY_COUNT; i++) cfg_.keys[i] = d.keys[i];
        for (int p = 0; p < 2; p++) {
            cfg_.stick_deadzone[p] = d.stick_deadzone[p]; cfg_.stick_outer[p] = d.stick_outer[p]; cfg_.stick_curve[p] = d.stick_curve[p];
            cfg_.trigger_deadzone[p] = d.trigger_deadzone[p]; cfg_.trigger_curve[p] = d.trigger_curve[p];
        }
        cfg_.vibration = d.vibration;
#ifndef _WIN32
        cfg_.keyboard_port = d.keyboard_port; cfg_.controller_layout = d.controller_layout; cfg_.keyboard_layout = d.keyboard_layout;
#endif
        break;
    case Tab::Mods:  // Y cycles the filter chips on this tab; the library keeps its own settings
        break;
    case Tab::Cheats:
        cfg_.unlock_all = d.unlock_all; cfg_.career_cheats = d.career_cheats;
        cfg_.career_money = d.career_money; cfg_.career_rank = d.career_rank; cfg_.career_open = d.career_open;
        cfg_.career_all_cars = d.career_all_cars; cfg_.career_free_swap = d.career_free_swap;
        cfg_.career_killable = d.career_killable;
        cfg_.cheat_turbo = d.cheat_turbo; cfg_.cheat_chickens = d.cheat_chickens; cfg_.cheat_invincible = d.cheat_invincible;
        cfg_.feat_prizes = d.feat_prizes;
        cfg_.turbo_scale = d.turbo_scale; cfg_.chicken_reload = d.chicken_reload;
        cfg_.chicken_force_scale = d.chicken_force_scale; cfg_.chicken_radius_scale = d.chicken_radius_scale;
        cfg_.battle_bots = d.battle_bots; cfg_.sp_battle_mode = d.sp_battle_mode;
        break;
    default: break;
    }
}

void Menu::move_selection(int dy) {
    std::vector<Row> &r = rows_for(error_active() ? Tab::Count : tab_);
    int &s = sel_[error_active() ? (int)Tab::Count : (int)tab_];
    if (r.empty()) return;
    const int n = (int)r.size();
    s = std::clamp(s, 0, n - 1);
    for (int i = 0; i < n; i++) {
        s = (s + dy + n) % n;
        if (r[s].kind != RowKind::Header && r[s].kind != RowKind::Info) return;
    }
}

void Menu::change(const Row &row, int dir, Effects &fx) {
    const std::string &id = row.id;
    if (id == "lock_room" || id == "late_join" || id == "hide_code") { activate_online(row, fx); return; }
    if (id == "plume_look") {
        fx.toggle_plume_look = true;
        fx.sound = Sound::Move;
        return;
    }
    auto step = [&](int &v, int lo, int hi, int by) { v = std::clamp(v + dir * by, lo, hi); };
    // cheat tuning moves in quarter steps, the same units a lobby shares
    auto stepq = [&](float &v, float lo, float hi) { v = std::clamp(std::round(v * 4.0f + (dir >= 0 ? 1 : -1)) / 4.0f, lo, hi); };
    auto cycle = [&](const char *const *list, int n, std::string &v) { v = list[(index_of(list, n, v) + dir + n) % n]; };
    if (id == "resolution") {
        const auto modes = available_resolutions();
        if (!modes.empty()) {
            const std::pair<int, int> cur{pending_width_ > 0 ? pending_width_ : cfg_.width,
                                          pending_height_ > 0 ? pending_height_ : cfg_.height};
            int idx = 0;
            for (size_t i = 0; i < modes.size(); ++i) {
                if (modes[i] == cur) { idx = (int)i; break; }
            }
            const int n = (int)modes.size();
            const int next = (idx + dir + n) % n;
            pending_width_ = modes[next].first;
            pending_height_ = modes[next].second;
        }
        fx.sound = Sound::Move;
        return;
    } else if (id == "fullscreen") { cfg_.fullscreen = !cfg_.fullscreen; fx.fullscreen = true; }
    else if (id == "vsync") { cfg_.vsync = !cfg_.vsync; fx.vsync = true; fx.save = true; }
    else if (id == "fps_limit") {
        static const int kLimits[] = {-1, 0, 60, 120, 144, 165, 240};
        int i = 0;
        while (i < 7 && kLimits[i] != cfg_.fps_limit) ++i;
        cfg_.fps_limit = kLimits[(i + 1) % 7];
        fx.vsync = true;
        fx.save = true;
    }
    else if (id == "smooth") cfg_.smooth_display = !cfg_.smooth_display;
    else if (id == "frameskip") cfg_.frame_skip = !cfg_.frame_skip;
    else if (id == "detail") { cycle(kDetails, 3, cfg_.detail); fx.save = true; }
    else if (id == "fov") { step(cfg_.fov, eod_fov::kMinFovDeg, eod_fov::kMaxFovDeg, eod_fov::kFovStepDeg); fx.save = true; }
    else if (id.compare(0, 4, "opt:") == 0 && net_) { game_frontend::Command c{}; c.kind = game_frontend::Command::Kind::Option; c.text = id.substr(4); c.value = (float)dir; net_->submit(c); fx.sound = Sound::Move; return; }
    else if (id == "ready" && net_) { game_frontend::Command c{}; c.kind = game_frontend::Command::Kind::Ready; c.enabled = !row.checked; net_->submit(c); fx.sound = Sound::Move; return; }
    else if (id == "mic" && net_) { game_frontend::Command c{}; c.kind = game_frontend::Command::Kind::MicrophoneEnabled; c.enabled = !row.checked; net_->submit(c); fx.sound = Sound::Move; return; }
    else if (id == "mute" && net_) { game_frontend::Command c{}; c.kind = game_frontend::Command::Kind::Muted; c.enabled = !row.checked; net_->submit(c); fx.sound = Sound::Move; return; }
    else if (id == "deafen" && net_) { game_frontend::Command c{}; c.kind = game_frontend::Command::Kind::Deafened; c.enabled = !row.checked; net_->submit(c); fx.sound = Sound::Move; return; }
    else if (id == "snapshot_buffer") step(cfg_.snapshot_buffer_ms, 60, 140, 20);
    else if (id == "fps") cfg_.show_fps = !cfg_.show_fps;
    else if (id == "modern") cfg_.modern_renderer = !cfg_.modern_renderer;
    else if (id == "m_shadows") step(cfg_.modern_shadows, 0, 150, 10);
    else if (id == "m_soft") cfg_.modern_soft_shadows = !cfg_.modern_soft_shadows;
    else if (id == "m_refl") step(cfg_.modern_reflections, 0, 200, 10);
    else if (id == "m_ao") step(cfg_.modern_ao, 0, 200, 10);
    else if (id == "m_bloom") step(cfg_.modern_bloom, 0, 200, 10);
    else if (id == "m_exposure") step(cfg_.modern_exposure, 50, 200, 5);
    else if (id == "m_haze") step(cfg_.modern_haze, 0, 200, 10);
    else if (id == "m_grade") step(cfg_.modern_grade, 0, 200, 10);
    else if (id == "m_vignette") step(cfg_.modern_vignette, 0, 200, 10);
    else if (id == "audio") { cfg_.audio = !cfg_.audio; fx.audio = true; }
    else if (id == "voicevolume") step(cfg_.voice_volume, 0, 200, 5);
    else if (id == "voicefocus") cfg_.lower_game_during_voice = !cfg_.lower_game_during_voice;
    else if (id == "menumusicvolume") { step(cfg_.menu_music_volume, 0, 100, 5); fx.audio = true; }
    else if (id == "musicvolume") { step(cfg_.music_volume, 0, 100, 5); fx.audio = true; }
    else if (id == "enginevolume") { step(cfg_.engine_volume, 0, 100, 5); fx.audio = true; }
    else if (id == "sfxvolume") { step(cfg_.sfx_volume, 0, 100, 5); fx.audio = true; }
    else if (id == "announcervolume") { step(cfg_.announcer_volume, 0, 100, 5); fx.audio = true; }
    else if (id == "volume") { step(cfg_.volume, 0, 100, 5); fx.audio = true; }
    else if (id == "pause") cfg_.pause_in_menu = !cfg_.pause_in_menu;
    else if (id == "unified_fe") { cfg_.unified_frontend = !cfg_.unified_frontend; fx.save = true; }
    else if (id == "fast_boot") cfg_.fast_boot = !cfg_.fast_boot;
    else if (id == "skip_memcard") cfg_.skip_memcard = !cfg_.skip_memcard;
    else if (id == "verbose_logging") { cfg_.verbose_logging = !cfg_.verbose_logging; fx.verbose_logging = true; }
    else if (id == "visual_inspector") { fx.toggle_visual_inspector = true; if (!host_.visual_inspector_active) fx.close = true; }
    else if (id == "text_size") step(cfg_.text_size, 100, 200, 10);
    else if (id == "high_contrast") cfg_.high_contrast = !cfg_.high_contrast;
    else if (id.compare(0, 8, "menu_pad") == 0 && id.size() == 9) {
        const int a = id[8] - '0';
        int i = 0;
        while (i < MENU_ACTION_COUNT && kMenuPadButtons[i] != cfg_.menu_pad[a]) ++i;
        menu_pad_assign(cfg_.menu_pad, a, kMenuPadButtons[(i + dir + MENU_ACTION_COUNT) % MENU_ACTION_COUNT]);
    }
    else if (id == "play_session") {
        const int next = ((int)session_kind_ + (dir >= 0 ? 1 : 3)) % 4;
        session_kind_ = (game_frontend::SessionKind)next;
        fx.sound = Sound::Move;
        // picking Split-Screen opens the seat screen until two players are in
        if (session_kind_ == game_frontend::SessionKind::SplitScreen && seat_devices_.size() < 2) open_seat_screen(last_source_);
        return;
    } else if (id == "career_warp") {
        career_warp_idx_ = (career_warp_idx_ + (dir >= 0 ? 1 : 7)) % 8;
        fx.sound = Sound::Move;
        return;
    } else if (id == "play_mode") {
        const int n = (int)mutator::preset_count();
        offline_preset_ = (uint8_t)(((int)offline_preset_ + (dir >= 0 ? 1 : n - 1)) % n);
        sync_draft_from_preset(offline_preset_);
        fx.sound = Sound::Move;
        return;
    } else if (id == "play_track") {
        std::vector<std::string> tracks;
        if (net_) tracks = net_->snapshot().retail_tracks;
        if (tracks.empty()) tracks = {"Anoka", "Bemidji", "Dennison", "Hastings", "HomeBase", "Mankato", "Springfield", "Welch", "Woodly"};
        int idx = 0;
        for (size_t i = 0; i < tracks.size(); ++i) if (tracks[i] == offline_track_) { idx = (int)i; break; }
        offline_track_ = tracks[(idx + (dir >= 0 ? 1 : (int)tracks.size() - 1)) % tracks.size()];
        offline_custom_map_.clear();
        fx.sound = Sound::Move;
        return;
    } else if (id.compare(0, 4, "seat") == 0 && id.size() >= 9 && id.compare(5, 4, "_car") == 0) {
        const int seat = std::clamp(id[4] - '0', 0, 3);
        std::vector<std::string> cars;
        bool live = false;
        auto add_unique = [&](const std::string &name) {
            if (name.empty()) return;
            if (std::find(cars.begin(), cars.end(), name) == cars.end()) cars.push_back(name);
        };
        if (net_) {
            const auto snap = net_->snapshot();
            live = snap.catalog_ready;
            for (const auto &c : snap.retail_cars) add_unique(c);
            for (const auto &ce : snap.car_catalog) add_unique(ce.model);
        }
        if (cars.empty()) {
            for (const char *c : {"Gladiator", "Outlaw", "Bulldog", "Bus", "Phantom", "Cup Car", "Algar", "Hearse", "Raven"})
                add_unique(c);
        } else if (!live) {
            add_unique("Phantom");
            add_unique("Cup Car");
        }
        if (!live) for (const auto &m : mods_.enabled_mods())
            if (m.second == eod::mods::Kind::Car) add_unique(m.first);
        int idx = 0;
        for (size_t i = 0; i < cars.size(); ++i) if (cars[i] == split_seats_[seat].car_model) { idx = (int)i; break; }
        split_seats_[seat].car_model = cars[(idx + (dir >= 0 ? 1 : (int)cars.size() - 1)) % cars.size()];
        split_seats_[seat].paint = 0;
        {
            int pc = 1;
            uint32_t base_v = 0;
            split_seats_[seat].vehicle_num = lookup_car_entry(net_.get(), split_seats_[seat].car_model, pc, base_v) ? base_v : 0;
            if (seat == 0) pic_car_ = split_seats_[0].vehicle_num;
        }
        fx.sound = Sound::Move;
        return;
    } else if (id.size() == 11 && id.compare(0, 4, "seat") == 0 && id.compare(5, 6, "_paint") == 0) {
        auto &seat = split_seats_[std::clamp(id[4] - '0', 0, 3)];
        int pc = 1;
        uint32_t base_v = 0;
        std::vector<uint32_t> numbers;
        lookup_car_entry(net_.get(), seat.car_model, pc, base_v, &numbers);
        const int count = std::max(1, pc);
        seat.paint = ((seat.paint + (dir >= 0 ? 1 : -1)) % count + count) % count;
        if (base_v != 0) seat.vehicle_num = paint_number(numbers, base_v, seat.paint);
        if (&seat == &split_seats_[0]) pic_car_ = seat.vehicle_num;
        fx.sound = Sound::Move;
        return;
    } else if (id == "play_kills" || id == "play_time" || id == "play_flags" || id == "play_targets") {
        if (id == "play_kills") offline_rules_.kills = match_rules::step_kills(offline_rules_.kills, dir);
        else if (id == "play_time") offline_rules_.time_limit_s = match_rules::step_time(offline_rules_.time_limit_s, dir);
        else if (id == "play_flags") offline_rules_.flags = match_rules::step_flags(offline_rules_.flags, dir);
        else offline_rules_.targets = match_rules::step_targets(offline_rules_.targets, dir);
        fx.sound = Sound::Move;
        return;
    } else if (id == "play_laps") {
        // GAME DEFAULT (-1) sits below 1 and wraps with 50.
        offline_laps_ = offline_laps_ < 1 ? (dir >= 0 ? 1 : 50) : offline_laps_ + (dir >= 0 ? 1 : -1);
        if (offline_laps_ < 1 || offline_laps_ > 50) offline_laps_ = -1;
        fx.sound = Sound::Move;
        return;
    } else if (id == "play_ai") {
        // -1 = GAME DEFAULT (the retail roster of the track + event), else 0..kMaxCars - humans, the top being
        // fill to kMaxCars; wraps like LAPS (every event type, solo and split screen).
        const int humans = session_kind_ == game_frontend::SessionKind::SplitScreen ? std::clamp(split_players_, 2, 4) : 1;
        const int fill = static_cast<int>(battle_layout::kMaxCars) - humans;
        offline_ai_bots_ = std::min(offline_ai_bots_, fill) + (dir >= 0 ? 1 : -1);
        if (offline_ai_bots_ > fill) offline_ai_bots_ = -1;
        else if (offline_ai_bots_ < -1) offline_ai_bots_ = fill;
        fx.sound = Sound::Move;
        return;
    } else if (id == "rules_subtab") {
        rules_tab_ = (rules_tab_ + (dir >= 0 ? 1 : 3)) % 4;
        fx.sound = Sound::Tab;
        return;
    } else if (id.compare(0, 6, "draft_") == 0) {
        if (net_) {
            const auto snap = net_->snapshot();
            using P = game_frontend::Snapshot::Phase;
            if (snap.phase != P::Offline && snap.phase != P::Disconnected && snap.phase != P::Error && !snap.is_host) {
                fx.sound = Sound::Error;
                return;
            }
        }
        if (id == "draft_preset") {
            const int n = (int)mutator::preset_count();
            const uint8_t next = (uint8_t)(((int)mutator_draft_.preset_id + (dir >= 0 ? 1 : n - 1)) % n);
            offline_preset_ = next;
            sync_draft_from_preset(next);
            push_mutator_draft();
            fx.sound = Sound::Move;
            return;
        } else if (id == "draft_fuse") { mutator_draft_.tips_fuse_sec = std::clamp(mutator_draft_.tips_fuse_sec + dir * 5.0f, 5.0f, 120.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_storm_r") { mutator_draft_.storm_radius_m = std::clamp(mutator_draft_.storm_radius_m + dir * 10.0f, 20.0f, 250.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_storm_s") { mutator_draft_.storm_shrink_mps = std::clamp(mutator_draft_.storm_shrink_mps + dir * 0.25f, 0.0f, 10.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_storm_dps") { mutator_draft_.storm_dps = std::clamp(mutator_draft_.storm_dps + dir * 0.02f, 0.0f, 1.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_fiesta") { mutator_draft_.fiesta_interval_sec = std::clamp(mutator_draft_.fiesta_interval_sec + dir * 5.0f, 5.0f, 120.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_shuffle") { mutator_draft_.shuffle_rounds = !mutator_draft_.shuffle_rounds; push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_turbo") { mutator_draft_.feat_bits ^= mutator::FB_TURBO; push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_chickens") { mutator_draft_.feat_bits ^= mutator::FB_CHICKEN_STRAIGHT; push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_chicken_reload") { mutator_draft_.chicken_reload_sec = std::clamp(mutator_draft_.chicken_reload_sec + dir * 0.25f, 0.25f, 10.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_chicken_force") { mutator_draft_.chicken_force_scale = std::clamp(mutator_draft_.chicken_force_scale + dir * 0.25f, 0.25f, 8.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_ohk") { mutator_draft_.feat_bits ^= mutator::FB_ONE_HIT_KILLS; push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_deadly") { mutator_draft_.feat_bits ^= mutator::FB_DEADLY_AMBITION; push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_invincible") { mutator_draft_.feat_bits ^= mutator::FB_INVINCIBLE; push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_grav") { mutator_draft_.gravity_scale = std::clamp(mutator_draft_.gravity_scale + dir * 0.10f, 0.10f, 4.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_mass") { mutator_draft_.mass_scale = std::clamp(mutator_draft_.mass_scale + dir * 0.15f, 0.25f, 5.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_grip") { mutator_draft_.grip_scale = std::clamp(mutator_draft_.grip_scale + dir * 0.10f, 0.20f, 3.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_torque") { mutator_draft_.torque_scale = std::clamp(mutator_draft_.torque_scale + dir * 0.10f, 0.25f, 3.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_speed") { mutator_draft_.top_speed_scale = std::clamp(mutator_draft_.top_speed_scale + dir * 0.10f, 0.40f, 3.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        else if (id == "draft_dmg") { mutator_draft_.damage_taken_scale = std::clamp(mutator_draft_.damage_taken_scale + dir * 0.10f, 0.0f, 5.0f); push_mutator_draft(); fx.sound = Sound::Move; return; }
        return;
    }
    else if (id == "unlock") { cfg_.unlock_all = !cfg_.unlock_all; fx.save = true; }
    else if (id == "career_cheats") { cfg_.career_cheats = !cfg_.career_cheats; fx.save = true; }
    else if (id == "bots") cfg_.battle_bots = !cfg_.battle_bots;
    else if (id == "spbattle") cfg_.sp_battle_mode = !cfg_.sp_battle_mode;
    else if (id == "offline_gametype") {
        const int n = static_cast<int>(mutator::preset_count());
        cfg_.offline_gametype = (std::clamp(cfg_.offline_gametype, 0, n - 1) + (dir >= 0 ? 1 : n - 1)) % n;
    }
    else if (id == "offline_ai_bots") {
        const int n = static_cast<int>(battle_layout::kMaxCars);  // 0 = auto, 1..kMaxCars-1 explicit
        cfg_.offline_ai_bots = (std::clamp(cfg_.offline_ai_bots, 0, n - 1) + (dir >= 0 ? 1 : n - 1)) % n;
    }
    else if (id == "recovery") cfg_.manual_recovery = !cfg_.manual_recovery;
    else if (id == "durability") cfg_.car_durability = !cfg_.car_durability;
    else if (id == "turbo") { toggle_prize(mutator::FB_TURBO); fx.save = true; }
    else if (id.compare(0, 6, "prize:") == 0) { toggle_prize(uint32_t(std::strtoul(id.c_str() + 6, nullptr, 10))); fx.save = true; }
    else if (id == "chickens") { toggle_prize(mutator::FB_CHICKEN_STRAIGHT); fx.save = true; }
    else if (id == "turbo_scale") { stepq(cfg_.turbo_scale, 1.0f, 4.0f); fx.save = true; }
    else if (id == "chicken_reload") { stepq(cfg_.chicken_reload, 0.25f, 10.0f); fx.save = true; }
    else if (id == "chicken_force") { stepq(cfg_.chicken_force_scale, 0.25f, 8.0f); fx.save = true; }
    else if (id == "chicken_size") { stepq(cfg_.chicken_radius_scale, 0.25f, 4.0f); fx.save = true; }
    else if (id == "invincible") { cfg_.cheat_invincible = !cfg_.cheat_invincible; fx.save = true; }
    else if (id == "vibration") cfg_.vibration = !cfg_.vibration;
    else if (id == "cu_money") { cfg_.career_money = !cfg_.career_money; fx.save = true; }
    else if (id == "cu_rank") { cfg_.career_rank = !cfg_.career_rank; fx.save = true; }
    else if (id == "cu_open") { cfg_.career_open = !cfg_.career_open; fx.save = true; }
    else if (id == "cu_cars") { cfg_.career_all_cars = !cfg_.career_all_cars; fx.save = true; }
    else if (id == "cu_swap") { cfg_.career_free_swap = !cfg_.career_free_swap; fx.save = true; }
    else if (id == "cu_kill") { cfg_.career_killable = !cfg_.career_killable; fx.save = true; }
#ifndef _WIN32
    else if (id == "kbport") { cfg_.keyboard_port = (cfg_.keyboard_port + 1 + dir + 4) % 4 - 1; fx.input_layout = true; }
    else if (id == "padlayout") { cfg_.controller_layout = cfg_.controller_layout == "modern" ? "original" : "modern"; fx.input_layout = true; }
    else if (id == "kblayout") { cfg_.keyboard_layout = cfg_.keyboard_layout == "racing" ? "original" : "racing"; fx.input_layout = true; }
#endif
    else if (id == "dz1" || id == "dz2") { step(cfg_.stick_deadzone[id[2] - '1'], 0, 50, 1); fx.input_layout = true; }
    else if (id == "out1" || id == "out2") { step(cfg_.stick_outer[id[3] - '1'], 50, 100, 1); fx.input_layout = true; }
    else if (id == "curve1" || id == "curve2") { step(cfg_.stick_curve[id[5] - '1'], 50, 300, 10); fx.input_layout = true; }
    else if (id == "tdz1" || id == "tdz2") { step(cfg_.trigger_deadzone[id[3] - '1'], 0, 50, 1); fx.input_layout = true; }
    else if (id == "tcurve1" || id == "tcurve2") { step(cfg_.trigger_curve[id[6] - '1'], 50, 300, 10); fx.input_layout = true; }
    else return;
    dirty_ = true;
    fx.sound = Sound::Move;
}

void Menu::activate(const Row &row, Effects &fx) {
    const std::string &id = row.id;
    if (!row.enabled) { fx.sound = Sound::Error; return; }
    if (id == "resolution" || id == "apply_resolution") {
        if (pending_width_ >= 320 && pending_height_ >= 240 &&
            (pending_width_ != cfg_.width || pending_height_ != cfg_.height)) {
            cfg_.width = pending_width_;
            cfg_.height = pending_height_;
            cfg_.aspect = "display";
            cfg_.render_scale = 0;
            cfg_.resolution_explicit = true;
            dirty_ = true;
            fx.resolution = true;
            fx.save = true;
            fx.sound = Sound::Select;
        } else {
            fx.sound = Sound::Move;
        }
        return;
    }
    if (id.size() == 12 && id.compare(0, 4, "seat") == 0 && id.compare(5, 7, "_garage") == 0 && id[4] >= '0' && id[4] <= '3') {
        const int seat = id[4] - '0';
        const auto &car = split_seats_[seat];
        if (!car.vehicle_num || car.car_model.empty() || (session_kind_ == game_frontend::SessionKind::SplitScreen && !car.active)) {
            fx.sound = Sound::Error;
            return;
        }
        fx.garage_request = {session_kind_ == game_frontend::SessionKind::SplitScreen ? native_garage::Origin::SplitScreen : native_garage::Origin::Solo,
                             car.vehicle_num, seat, car.car_model,
                             session_kind_ == game_frontend::SessionKind::SplitScreen ? car.pad_port : 0};
        fx.open_paint_shop = true;
        fx.sound = Sound::Select;
        return;
    }
    if (id.compare(0, 4, "seat") == 0 && id.size() >= 9 && id.compare(5, 4, "_car") == 0) {
        car_browser_seat_ = std::clamp(id[4] - '0', 0, 3);
        set_sub_screen(SubScreen::CarBrowser);
        fx.sound = Sound::Select;
        return;
    }
    if (activate_online(row, fx)) return;
    if (row.kind == RowKind::Toggle || row.kind == RowKind::Choice) { change(row, +1, fx); fx.sound = Sound::Select; return; }
    fx.sound = Sound::Select;
    if (id == "first_run_done") { select_home_nav(0); fx.save = true; return; }
    if (id == "menu_pad_defaults") {
        const Config d;
        for (int a = 0; a < MENU_ACTION_COUNT; ++a) cfg_.menu_pad[a] = d.menu_pad[a];
        dirty_ = true;
        return;
    }
    if (id == "music") { music_open_ = true; sel_[(int)Tab::Mods] = 0; scroll_[(int)Tab::Mods] = 0; return; }
    if (id == "musicback") { music_open_ = false; sel_[(int)Tab::Mods] = 0; scroll_[(int)Tab::Mods] = 0; fx.sound = Sound::Back; return; }
    if (id.compare(0, 4, "song") == 0 && row.kind == RowKind::Check) {
        const size_t i = (size_t)std::stoi(id.substr(4));
        if (music_ && i < music_songs_.size()) music_->set_enabled(music_songs_[i].rel, !music_songs_[i].enabled);
        return;
    }
    if (id.compare(0, 3, "key") == 0 && id.size() > 3) { rebind_ = std::stoi(id.substr(3)); return; }
    if (id.size() == 4 && id.compare(0, 3, "dev") == 0 && id[3] >= '1' && id[3] <= '4') {
        // Swap: pick one port, then another
        const int p = id[3] - '1';
        if (swap_from_ < 0) { swap_from_ = p; return; }
        if (swap_from_ != p) fx.port_swaps.emplace_back(std::min(swap_from_, p), std::max(swap_from_, p));
        else fx.sound = Sound::Back;
        swap_from_ = -1;
        return;
    }
    if (id == "seat_setup") { open_seat_screen(last_source_); return; }
    game_frontend::Command c{};
    if (id == "custom_map" && row.kind == RowKind::Action) {
        map_return_row_ = selected();
        sel_[int(Tab::Play)] = 1;
        scroll_[int(Tab::Play)] = 0;
        return;
    }
    if (id == "open_mode_browser") { set_sub_screen(SubScreen::ModeBrowser); return; }
    if (id == "open_map_browser") { set_sub_screen(SubScreen::MapBrowser); return; }
    if (id == "open_dares") { open_dares(DaresView::Pick, net_ ? net_->snapshot().dare : 0); return; }
    if (id == "open_car_browser") { car_browser_seat_ = 0; set_sub_screen(SubScreen::CarBrowser); return; }
    if (id == "open_rules_drawer") { set_sub_screen(SubScreen::RulesDrawer); return; }
    if (id == "rules_back") { set_sub_screen(SubScreen::None); fx.sound = Sound::Back; return; }
    if (id == "draft_save_json" && net_) {
        const std::string name = save_mode();
        set_status(name.empty() ? "The mode could not be saved." : "Saved as " + name);
        return;
    }
    if (id == "launch_solo") { launch_offline_match(false, fx); fx.close = true; return; }
    if (id == "launch_split") {
        if (seat_devices_.size() < 2) { open_seat_screen(last_source_); return; }
        launch_offline_match(true, fx);
        fx.close = true;
        return;
    }
    if (id.rfind("eve_pick_", 0) == 0) {
        unified_results::eve_pick_answer(id == "eve_pick_back" ? -1 : std::atoi(id.c_str() + 9));
        fx.close = true;
        return;
    }
    if (id == "career_continue") { launch_career(false); fx.close = true; return; }
    if (id == "career_new") {
        set_new_career_confirm(this, true);
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
        return;
    }
    if (id == "career_new_confirm") {
        set_new_career_confirm(this, false);
        launch_career(true);
        fx.close = true;
        return;
    }
    if (id == "career_new_cancel") {
        set_new_career_confirm(this, false);
        fx.sound = Sound::Back;
        return;
    }
    // Screen D Quick Rail actions
    if (id == "qr_resume") { quick_rail_ = false; save_prompt_ = false; fx.close = true; return; }
    if (id == "qr_paint_shop") {
        save_prompt_ = false;
        fx.garage_request = {native_garage::Origin::Career};
        fx.open_paint_shop = true;
        fx.sound = Sound::Select;
        return;
    }
    if (id == "qr_force_reset") {
        if (net_) {
            game_frontend::Command jc{};
            jc.kind = game_frontend::Command::Kind::LaunchTransition;
            jc.transition.target = 1; // TransitionTarget::Hub
            jc.transition.online_arg = "force_reset";
            net_->submit(std::move(jc));
        }
        quick_rail_ = false;
        save_prompt_ = false;
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::HomeHub;
        fx.sound = Sound::Back;
        return;
    }
    if (id == "qr_scoreboard") { quick_scoreboard_ = !quick_scoreboard_; return; }
    if (id == "qr_full_menu") { quick_rail_ = false; tab_ = Tab::Mods; return; }
    if (id == "qr_career_save" && net_) {
        net_->submit({game_frontend::Command::Kind::CareerSaveNow});  // runs now, on this (the EE) thread
        const game_frontend::Snapshot s = net_->snapshot();
        set_status(s.career_save_message.empty() ? "Career save failed." : s.career_save_message.c_str());
        return;
    }
    if (id.compare(0, 8, "qr_warp_") == 0 && net_) {
        int place = 0;
        if (id == "qr_warp_home") place = 0;
        else if (id == "qr_warp_malt") place = 1;
        else if (id == "qr_warp_eve") place = 2;
        else if (id == "qr_warp_dealer") place = 3;
        else if (id == "qr_warp_garage") place = 4;
        else if (id == "qr_warp_troy") place = 7;
        game_frontend::Command wc{};
        wc.kind = game_frontend::Command::Kind::CareerWarp;
        wc.value = (float)place;
        net_->submit(std::move(wc));
        quick_rail_ = false;
        fx.close = true;
        return;
    }
    if (id == "qr_rematch" && net_) {
        net_->submit({game_frontend::Command::Kind::InstantRematch});
        quick_rail_ = false;
        fx.close = true;
        return;
    }
    if (id == "qr_next_round" && net_) {
        net_->submit({game_frontend::Command::Kind::NextRound});
        quick_rail_ = false;
        fx.close = true;
        return;
    }
    if ((id == "qr_jump_online" || id == "qr_jump_career" || id == "qr_jump_hub") && net_) {
        const auto snap = net_->snapshot();
        const bool in_career = (snap.ee_state == 5 || snap.ee_state == 6 || snap.ee_state == 7);
        game_frontend::TransitionRequest req{};
        if (id == "qr_jump_career") { req.target = 2; req.career_place = career_warp_idx_; }
        else { req.target = 1; } // Hub (and switch to Online if qr_jump_online)
        if (id == "qr_jump_online") req.online_arg = "online";
        if (in_career) {
            pending_save_jump_ = req;
            save_prompt_ = true;
            sel_[(int)Tab::Play] = 0;
            return;
        }
        if (id == "qr_jump_online") session_kind_ = game_frontend::SessionKind::Online;
        game_frontend::Command jc{};
        jc.kind = game_frontend::Command::Kind::LaunchTransition;
        jc.transition = req;
        net_->submit(std::move(jc));
        quick_rail_ = false;
        if (id == "qr_jump_hub") { tab_ = Tab::Play; sub_screen_ = SubScreen::HomeHub; }
        if (id == "qr_jump_career") fx.close = true;
        return;
    }
    if ((id == "save_jump_save" || id == "save_jump_discard") && net_) {
        if (id == "save_jump_save") {  // save first (on this, the EE thread); a failed save keeps the player in the Career
            net_->submit({game_frontend::Command::Kind::CareerSaveNow});
            const game_frontend::Snapshot s = net_->snapshot();
            set_status(s.career_save_message.empty() ? "Career save failed." : s.career_save_message.c_str());
            if (!s.career_save_ok) { save_prompt_ = false; return; }
        }
        const bool want_online = (pending_save_jump_.online_arg == "online");
        game_frontend::Command jc{};
        jc.kind = game_frontend::Command::Kind::LaunchTransition;
        jc.transition = pending_save_jump_;
        if (want_online) jc.transition.online_arg.clear();
        net_->submit(std::move(jc));
        save_prompt_ = false;
        quick_rail_ = false;
        if (pending_save_jump_.target == 2) {
            fx.close = true;
        } else if (pending_save_jump_.target == 1) {
            tab_ = Tab::Play;
            if (want_online) {
                session_kind_ = game_frontend::SessionKind::Online;
                sub_screen_ = SubScreen::None;
            } else {
                sub_screen_ = SubScreen::HomeHub;
            }
        }
        return;
    }
    if (id == "save_jump_cancel") { save_prompt_ = false; fx.sound = Sound::Back; return; }
    if (id == "map_back") { close_map_picker(); fx.sound = Sound::Back; return; }
    if (id.compare(0, 4, "map:") == 0 && net_) {
        const auto s = net_->snapshot();
        const auto file = id.substr(4);
        const bool installed = file.empty() || std::any_of(s.custom_maps.begin(), s.custom_maps.end(),
            [&](const auto &map) { return map.id == file; });
        close_map_picker();
        if (!s.is_host || s.phase != game_frontend::Snapshot::Phase::Lobby || !installed) {
            fx.sound = Sound::Error;
            return;
        }
        net_->submit({game_frontend::Command::Kind::SelectCustomMap, file});
        return;
    }
    if (id == "join_retry" && net_ && join_attempt_) { submit_join(*join_attempt_); return; }
    if (id == "join_back" || (id == "leave" && online_modal_title())) { cancel_join(); return; }
    if (id.compare(0, 4, "lan:") == 0 && net_) { submit_join({game_frontend::Command::Kind::JoinAddress, id.substr(4)}); return; }
    if (id.compare(0, 5, "crew:") == 0 && net_) { submit_join({game_frontend::Command::Kind::JoinCrew, id.substr(5)}); return; }
    if (id == "host" && net_) { submit_join({game_frontend::Command::Kind::Host}); return; }
    if (id == "code" || id == "addr" || id == "nickname") { text_id_ = id; text_ = id == "nickname" ? cfg_.nickname : ""; return; }
    if (id.compare(0,5,"kick:") == 0 && net_) {
        if (remove_player_ != id) { remove_player_=id; return; }
        c.kind=game_frontend::Command::Kind::Kick; c.text=id.substr(5); net_->submit(c);
        remove_player_.clear(); return;
    }
    if (id == "ready" && net_) { c.kind = game_frontend::Command::Kind::Ready; c.enabled = !row.checked; net_->submit(c); return; }
    if (id == "profile_match" && net_) { net_->submit({game_frontend::Command::Kind::MatchContent}); return; }
    if (id == "end_event" && net_) { c.kind = game_frontend::Command::Kind::EndEvent; net_->submit(c); return; }
    if (id == "withdraw" && net_ && net_->snapshot().can_rejoin_lobby) {
        net_->submit({game_frontend::Command::Kind::RejoinLobby});
        return;
    }
    if (id == "leave" && net_) { joined_lobby_ = false; join_attempt_.reset(); c.kind = game_frontend::Command::Kind::Disconnect; net_->submit(c); return; }
    if (id == "mic" && net_) { c.kind = game_frontend::Command::Kind::MicrophoneEnabled; c.enabled = !row.checked; net_->submit(c); return; }
    if (id == "mute" && net_) { c.kind = game_frontend::Command::Kind::Muted; c.enabled = !row.checked; net_->submit(c); return; }
    if (id == "deafen" && net_) { c.kind = game_frontend::Command::Kind::Deafened; c.enabled = !row.checked; net_->submit(c); return; }
    // error screen
    if (id == "quit") { fx.quit = true; return; }
    if (id == "retry") { fx.retry = true; return; }
    if (id == "browse") {
        const char *home = getenv("HOME");
#ifdef _WIN32
        if (!home) home = getenv("USERPROFILE");
#endif
        browse_into(home ? home : "/");
        return;
    }
    if (id == "cancel") { browse_ = false; sel_[(int)Tab::Count] = 0; fx.sound = Sound::Back; return; }
    if (id == "up") { browse_into(fs::path(browse_dir_).parent_path().string()); return; }
    if (id.compare(0, 4, "dir:") == 0) { browse_into(id.substr(4)); return; }
    if (id == "use") { fx.choose_disc = true; fx.disc_path = browse_dir_; return; }
    if (id.compare(0, 5, "file:") == 0) { fx.choose_disc = true; fx.disc_path = id.substr(5); return; }
}

Effects Menu::update(const Input &in) {
    Effects fx;
    if (in.source >= 0) last_source_ = in.source;
    if (tab_ != Tab::Mods) mods_live_ = workshop_live_ = mods_advanced_ = false;
    else if (!mods_live_) { mods_.set_mods_root(host_.mods_root); mods_.open(now_ms_); mods_live_ = true; }
    // a split-screen player lost their controller: watch_match() resolves it; B / Start dismiss the notice
    if (watch_.lost_seat() >= 0) {
        if (in.back || in.close) { watch_.end(); fx.close = true; fx.sound = Sound::Back; }
        return fx;
    }
    const bool err = error_active();
    const Tab t = err ? Tab::Count : tab_;
    std::vector<Row> &rows = rows_for(t);
    int &sel = sel_[(int)t];
    if (online_modal_title()) {
        if (in.back) { cancel_join(); fx.sound = Sound::Back; return fx; }
        if (in.close || in.prev_tab || in.next_tab) return fx;
    }
    if (!rows.empty()) {
        sel = std::clamp(sel, 0, (int)rows.size() - 1);
        if (rows[sel].kind == RowKind::Header || rows[sel].kind == RowKind::Info) {
            const int before = sel;
            move_selection(+1);
            if (rows[sel].kind == RowKind::Header || rows[sel].kind == RowKind::Info) sel = before;
        }
    }
    // keyboard rebinding waits for one key
    if (rebind_ >= 0) {
        if (in.back || in.key == 0x1B) { rebind_ = -1; fx.sound = Sound::Back; return fx; }
        if (in.key) {
            const std::string name = ::key_name(in.key);
            if (!name.empty()) { cfg_.keys[rebind_] = name; dirty_ = true; fx.keys = true; fx.sound = Sound::Select; }
            else fx.sound = Sound::Error;
            rebind_ = -1;
        }
        return fx;
    }
    if (update_online(in, fx)) return fx;
    // text entry (online codes/addresses): typed characters, Backspace, Enter/Start confirms, Esc/Circle cancels
    if (!text_id_.empty()) {
        if (in.ch >= ' ' && in.ch <= '~' && text_.size() < 64) text_.push_back(in.ch);
        for (char pc : in.paste) if (pc >= ' ' && pc <= '~' && text_.size() < 64) text_.push_back(pc);
        if (in.erase && !text_.empty()) text_.pop_back();
        if (in.back) { text_id_.clear(); fx.sound = Sound::Back; return fx; }
        if (in.accept || in.close) {
            if (net_ && (!text_.empty() || text_id_ == "nickname")) {
                game_frontend::Command c{};
                c.kind = text_id_ == "nickname" ? game_frontend::Command::Kind::Nickname : text_id_ == "code" ? game_frontend::Command::Kind::JoinCode : game_frontend::Command::Kind::JoinAddress;
                c.text = text_;
                if (c.kind == game_frontend::Command::Kind::Nickname) {
                    dirty_ = true;
                    net_->submit(c);
                } else submit_join(std::move(c));
            }
            text_id_.clear();
            fx.sound = Sound::Select;
        }
        return fx;
    }
    // RESET DEFAULTS confirm: left/right pick KEEP or RESET, A confirms, B / Start keep everything
    if (reset_confirm_ >= 0) {
        if (err || tab_ == Tab::Play) { reset_confirm_ = -1; return fx; }
        if (in.dx) { reset_confirm_ = in.dx > 0 ? 1 : 0; fx.sound = Sound::Move; }
        if (in.back || in.close) { reset_confirm_ = -1; fx.sound = Sound::Back; }
        else if (in.accept) {
            const bool go = reset_confirm_ == 1;
            reset_confirm_ = -1;
            if (go) reset_current_tab(fx);
            else fx.sound = Sound::Back;
        }
        return fx;
    }
    if (hub_ && !err && tab_ == Tab::Play) {
        using P = game_frontend::Snapshot::Phase;
        const auto s = net_ ? net_->snapshot() : game_frontend::Snapshot{};
        const bool online = s.phase != P::Offline && s.phase != P::Disconnected && s.phase != P::Error;
        net_busy_ = online || !s.error.empty();
        if (HubPage *page = hub()) { page->update(*this, in, fx); return fx; }
    }
    if (!err && tab_ == Tab::Play && !quick_rail_ && sub_screen_ == SubScreen::SeatSetup) return update_seat_screen(in);
    // MODS tab: the Workshop, a full-screen place of its own
    if (!err && tab_ == Tab::Mods && !music_open_ && !mods_advanced_ && workshop_) {
        if (!workshop_live_) { workshop_->enter(workshop_from_); workshop_from_ = 0; workshop_live_ = true; return fx; }
        const auto phase = net_ ? net_->snapshot().phase : game_frontend::Snapshot::Phase::Offline;
        const bool in_lobby = phase != game_frontend::Snapshot::Phase::Offline && phase != game_frontend::Snapshot::Phase::Disconnected && phase != game_frontend::Snapshot::Phase::Error;
        const Page::Go go = workshop_->update(in, fx.sound, in_lobby);
        switch (go) {
        case Page::Go::Stay: break;
        case Page::Go::Home: select_home_nav(0); break;
        case Page::Go::PrevTab: step_nav(-1); break;
        case Page::Go::NextTab: step_nav(1); break;
        case Page::Go::Advanced: mods_advanced_ = true; break;
        case Page::Go::Race:
        case Page::Go::RaceSetup: {
            select_home_nav(2);
            offline_track_ = workshop_->track();
            offline_custom_map_.clear();
            fit_event_to_track();
            if (go == Page::Go::Race) { launch_offline_match(false, fx); fx.close = true; }
            break;
        }
        }
        return fx;
    }
    // Advanced: the mod manager grid (L2/R2 sections; L1/R1 switch top tabs)
    if (!err && tab_ == Tab::Mods && !music_open_) {
        mods_.poll(now_ms_);
        const bool modal = mods_.details_open() || mods_.confirm().what != ModConfirm::What::None;
        if (in.close && !modal) { quick_rail_ = false; save_prompt_ = false; fx.close = true; fx.sound = Sound::Back; return fx; }
        if ((in.prev_tab || in.next_tab) && !modal) {
            if (unified_results::eve_pick_active()) return fx;
            step_nav(in.next_tab ? 1 : -1);
            fx.sound = Sound::Tab;
            return fx;
        }
        if (in.section && !modal) {
            const int n = (int)ModSection::Count;
            mods_.set_section((ModSection)(((int)mods_.section() + in.section + n) % n));
            fx.sound = Sound::Tab;
            return fx;
        }
        if (in.back && !modal && mods_advanced_) { mods_advanced_ = false; fx.sound = Sound::Back; return fx; }  // to the Workshop
        if (in.back && !modal) { fx.close = true; fx.sound = Sound::Back; return fx; }
        switch (mods_.update(in, fx)) {
        case ModManager::Outcome::OpenMusic: music_open_ = true; sel_[(int)Tab::Mods] = 0; scroll_[(int)Tab::Mods] = 0; break;
        case ModManager::Outcome::PickFile:
            if (host_.file_picker) fx.pick_mod_file = true;
            else set_status("Put .eodmod / .eodshare files in " + host_.mods_root + "/import, then reopen this page");
            break;
        case ModManager::Outcome::Export: export_share(fx); break;
        default: break;
        }
        return fx;
    }
    // HomeHub: Wreckfest 2-style 5-card asymmetric photo-card landing screen
    if (!err && tab_ == Tab::Play && !quick_rail_ && sub_screen_ == SubScreen::HomeHub) {
        if (in.close || in.back) {
            leave_home(fx);
            return fx;
        }
        if (in.prev_tab || in.next_tab) {
            if (unified_results::eve_pick_active()) return fx;
            step_nav(in.next_tab ? 1 : -1);
            fx.sound = Sound::Tab;
            return fx;
        }
        // Spatial 2D bento grid navigation:
        // [0: Left tall] | [1: Center-top] | [3: Right-top]
        //                | [2: Center-bot] | [4: Right-bot]
        if (in.dx != 0) {
            static const int kRight[5] = {1, 3, 4, 0, 0};
            static const int kLeft[5]  = {3, 0, 0, 1, 2};
            home_sel_ = in.dx > 0 ? kRight[home_sel_] : kLeft[home_sel_];
            fx.sound = Sound::Move;
        }
        if (in.dy != 0) {
            static const int kDown[5] = {2, 2, 1, 4, 3};
            static const int kUp[5]   = {1, 2, 1, 4, 3};
            home_sel_ = in.dy > 0 ? kDown[home_sel_] : kUp[home_sel_];
            fx.sound = Sound::Move;
        }
        if (in.accept) {
            activate_home_card(home_sel_, fx);
            return fx;
        }
        return fx;
    }
    // MultiplayerHub: Wreckfest 2-style 3-card photo sub-menu (Quick Match / Server Browser / Create Server)
    if (!err && tab_ == Tab::Play && !quick_rail_ && sub_screen_ == SubScreen::MultiplayerHub) {
        if (in.close) { quick_rail_ = false; save_prompt_ = false; fx.close = true; fx.sound = Sound::Back; return fx; }
        if (in.back) { sub_screen_ = SubScreen::HomeHub; fx.sound = Sound::Back; return fx; }
        if (in.prev_tab || in.next_tab) {
            if (unified_results::eve_pick_active()) return fx;
            step_nav(in.next_tab ? 1 : -1);
            fx.sound = Sound::Tab;
            return fx;
        }
        if (in.dx != 0) {
            multi_sel_ = (multi_sel_ + in.dx + 3) % 3;
            fx.sound = Sound::Move;
        }
        if (in.accept) {
            activate_multi_card(multi_sel_, fx);
            return fx;
        }
        return fx;
    }
    // Screen B: Visual Mode, Map & Car Browser controller navigation
    if (!err && tab_ == Tab::Play && !quick_rail_ &&
        (sub_screen_ == SubScreen::ModeBrowser || sub_screen_ == SubScreen::MapBrowser || sub_screen_ == SubScreen::CarBrowser)) {
        if (in.back || in.close) { sub_screen_ = SubScreen::None; fx.sound = Sound::Back; return fx; }
        const int max_cat = sub_screen_ == SubScreen::CarBrowser ? 7 : sub_screen_ == SubScreen::MapBrowser ? 3 : 4;
        if (in.prev_tab || in.next_tab) { step_nav(in.next_tab ? 1 : -1); fx.sound = Sound::Tab; return fx; }
        if (in.section) {
            browser_cat_ = (browser_cat_ + (in.section > 0 ? 1 : max_cat - 1)) % max_cat;
            browser_sel_ = browser_row_ = 0;
            fx.sound = Sound::Tab;
            return fx;
        }
        const auto items = browser_items();
        const int n = (int)items.size();
        if (n > 0) {
            browser_sel_ = std::clamp(browser_sel_, 0, n - 1);
            if (in.dx) { browser_sel_ = (browser_sel_ + in.dx + n) % n; fx.sound = Sound::Move; }
            if (in.dy) { browser_sel_ = std::clamp(browser_sel_ + in.dy * 3, 0, n - 1); fx.sound = Sound::Move; }
            if (in.dx || in.dy) browser_row_ = std::max(0, browser_sel_ / 3 - 1);
            if (in.accept) { activate_browser_item(browser_sel_, fx); return fx; }
        }
        return fx;
    }
    // Screen C: Customize Rules Drawer L2/R2 switches pages (MODE RULES | FEATS & WEAPONS | PHYSICS & SCALE | BOTS & ROLES)
    if (!err && tab_ == Tab::Play && !quick_rail_ && sub_screen_ == SubScreen::RulesDrawer && in.section) {
        rules_tab_ = (rules_tab_ + (in.section > 0 ? 1 : 3)) % 4;
        sel_[(int)Tab::Play] = 0;
        scroll_[(int)Tab::Play] = 0;
        fx.sound = Sound::Tab;
        return fx;
    }
    // mouse: hovering a row selects it (rows are hit-tested by the view and passed via select())
    if (in.close && !err) { quick_rail_ = false; save_prompt_ = false; set_new_career_confirm(this, false); fx.close = true; fx.sound = Sound::Back; return fx; }
    if (!err && (in.prev_tab || in.next_tab)) {
        if (unified_results::eve_pick_active()) return fx;
        step_nav(in.next_tab ? 1 : -1);
        fx.sound = Sound::Tab;
        return fx;
    }
    // SETTINGS pages on L2/R2 (General | Graphics | Controls), wrapping
    if (!err && in.section && (tab_ == Tab::Settings || tab_ == Tab::Graphics || tab_ == Tab::Inputs)) {
        static constexpr Tab kPages[3] = {Tab::Settings, Tab::Graphics, Tab::Inputs};
        int i = tab_ == Tab::Graphics ? 1 : tab_ == Tab::Inputs ? 2 : 0;
        set_tab(kPages[(i + in.section + 3) % 3]);
        fx.sound = Sound::Tab;
        return fx;
    }
    if (in.back) {
        if (save_prompt_) { save_prompt_ = false; fx.sound = Sound::Back; return fx; }
        if (is_new_career_confirm(this)) { set_new_career_confirm(this, false); fx.sound = Sound::Back; return fx; }
        if (sub_screen_ != SubScreen::None) { sub_screen_ = SubScreen::None; fx.sound = Sound::Back; return fx; }
        if (map_return_row_ >= 0) { close_map_picker(); fx.sound = Sound::Back; return fx; }
        if (!remove_player_.empty()) { remove_player_.clear(); fx.sound=Sound::Back; return fx; }
        if (swap_from_ >= 0) { swap_from_ = -1; fx.sound = Sound::Back; return fx; }
        if (music_open_) { music_open_ = false; sel_[(int)Tab::Mods] = 0; scroll_[(int)Tab::Mods] = 0; fx.sound = Sound::Back; return fx; }
        if (details_) { details_ = false; fx.sound = Sound::Back; return fx; }
        if (err && browse_) { browse_ = false; sel_[(int)Tab::Count] = 0; fx.sound = Sound::Back; return fx; }
        if (!err && unified_results::eve_pick_active()) {
            unified_results::eve_pick_answer(-1); // explicit Back (screen 2 -> screen 1, screen 1 -> free roam)
            quick_rail_ = false;
            save_prompt_ = false;
            fx.close = true;
            fx.sound = Sound::Back;
            return fx;
        }
        if (!err) { quick_rail_ = false; save_prompt_ = false; fx.close = true; fx.sound = Sound::Back; }
        return fx;
    }
    if (in.dy) { move_selection(in.dy); fx.sound = Sound::Move; details_ = false; }
    if (rows.empty()) return fx;
    rows = rows_for(t);
    sel = std::clamp(sel, 0, (int)rows.size() - 1);
    const Row row = rows[sel];
    if (row.enabled && in.slider_fraction >= 0) {
        if (row.id == "voicevolume") {
            const int level = int(std::lround(std::clamp(in.slider_fraction, 0.0f, 1.0f) * 40)) * 5;
            if (cfg_.voice_volume != level) { cfg_.voice_volume = level; dirty_ = true; }
        } else if (row.id == "text_size") {
            const int level = 100 + int(std::lround(std::clamp(in.slider_fraction, 0.0f, 1.0f) * 10)) * 10;
            if (cfg_.text_size != level) { cfg_.text_size = level; dirty_ = true; }
        } else {
            auto set_pct = [&](int &target) {
                const int level = int(std::lround(std::clamp(in.slider_fraction, 0.0f, 1.0f) * 20)) * 5;
                if (target != level) { target = level; dirty_ = true; fx.audio = true; }
            };
            if (row.id == "volume") set_pct(cfg_.volume);
            else if (row.id == "menumusicvolume") set_pct(cfg_.menu_music_volume);
            else if (row.id == "musicvolume") set_pct(cfg_.music_volume);
            else if (row.id == "enginevolume") set_pct(cfg_.engine_volume);
            else if (row.id == "sfxvolume") set_pct(cfg_.sfx_volume);
            else if (row.id == "announcervolume") set_pct(cfg_.announcer_volume);
        }
    }
    if (in.dx && row.enabled && (row.kind == RowKind::Choice || row.kind == RowKind::Toggle)) change(row, in.dx, fx);
    if (in.accept && !(in.dx && row.slider_fraction >= 0)) activate(row, fx);
    if (in.details && !err && !online_modal_title()) {
        if (tab_ == Tab::Play && !quick_rail_ && sub_screen_ == SubScreen::None) {
            set_sub_screen(SubScreen::RulesDrawer);
        } else {
            details_ = !details_;
        }
        fx.sound = Sound::Select;
    }
    if (in.reset && !err && tab_ != Tab::Play) {
        reset_confirm_ = 0;
        fx.sound = Sound::Select;
    }
    if (fx.sound == Sound::None && in.dx) fx.sound = Sound::None;
    return fx;
}

void Menu::reset_current_tab(Effects &fx) {
    reset_tab(tab_);
    dirty_ = true;
    fx.sound = Sound::Select;
    fx.audio = fx.keys = fx.input_layout = fx.verbose_logging = true;
    if (tab_ == Tab::Graphics) {
        fx.fullscreen = fx.vsync = fx.resolution = fx.save = true;
    } else if (tab_ == Tab::Mods || tab_ == Tab::Cheats || tab_ == Tab::Settings) {
        fx.save = true;
    }
    set_status(std::string(tab_name(tab_)) + " reset to defaults");
}

// ------------------------------------------------------------------ split-screen seats
void Menu::open_seat_screen(int opener) {
    tab_ = Tab::Play;
    session_kind_ = game_frontend::SessionKind::SplitScreen;
    sub_screen_ = SubScreen::SeatSetup;
    seat_join_.open(opener);
    toast_.clear();
}

void Menu::commit_seats() {
    seat_devices_ = seat_join_.devices_in_order();
    split_players_ = std::clamp((int)seat_devices_.size(), 2, 4);
    for (int i = 0; i < 4; ++i) {
        split_seats_[i].active = i < (int)seat_devices_.size();
        split_seats_[i].pad_port = i < (int)seat_devices_.size() && seat_devices_[i] != kKeyboardDevice ? seat_devices_[i] : -1;
        split_seats_[i].device_label = i < (int)seat_devices_.size()
                                           ? (seat_devices_[i] == kKeyboardDevice ? "Keyboard" : friendly_device_name(host_.device[seat_devices_[i]], host_.xbox[seat_devices_[i]]))
                                           : "";
    }
}

Effects Menu::update_seat_screen(const Input &in) {
    Effects fx;
    SeatFrame f;
    for (int p = 0; p < 4; ++p) { f.connected[p] = in.port_connected[p]; f.pressed[p] = in.port_pressed[p]; }
    f.kb_accept = in.kb_accept;
    f.kb_back = in.kb_back;
    f.accept = cfg_.menu_pad[MENU_ACCEPT];
    f.back = cfg_.menu_pad[MENU_BACK];
    std::string t;
    switch (seat_join_.update(f, t)) {
    case SeatJoin::Result::Joined: fx.sound = Sound::Select; toast_.clear(); break;
    case SeatJoin::Result::Left: fx.sound = Sound::Back; toast_.clear(); break;
    case SeatJoin::Result::Dropped:
    case SeatJoin::Result::Refused: fx.sound = Sound::Error; toast_ = t; break;
    case SeatJoin::Result::Start: {
        commit_seats();
        leave_chooser();
        toast_.clear();
        const auto &r = rows_for(Tab::Play);
        for (size_t i = 0; i < r.size(); ++i) if (r[i].id == "launch_split") sel_[(int)Tab::Play] = (int)i;
        fx.sound = Sound::Select;
        break;
    }
    case SeatJoin::Result::Exit:
        if (seat_join_.can_start()) commit_seats();
        leave_chooser();
        toast_.clear();
        fx.sound = Sound::Back;
        break;
    default: break;
    }
    return fx;
}

Effects Menu::watch_match(const Input &in, bool split_gameplay) {
    Effects fx;
    if (!watch_.active() || (!split_gameplay && watch_.lost_seat() < 0)) return fx;
    const SeatWatch::Out o = watch_.update(in.port_connected, in.port_pressed, cfg_.menu_pad[MENU_ACCEPT]);
    if (o.lost >= 0) {
        toast_ = "Player " + std::to_string(o.lost + 1) + " controller disconnected";
        fx.open = true;
        fx.sound = Sound::Error;
    }
    if (o.swap.first >= 0) fx.port_swaps.push_back(o.swap);
    if (o.resumed) {
        toast_.clear();
        fx.close = true;
        fx.sound = Sound::Select;
    }
    return fx;
}

// SHARED WITH ME "Export to file": the selected custom map (if any), the active mode preset and enabled car mods.
void Menu::export_share(Effects &fx) {
    namespace ms = netplay::mod_stream;
    const fs::path root = host_path(host_.mods_root);
    std::optional<fs::path> map_file;
    std::vector<fs::path> car_files;
    for (const auto &e : ms::list_library_mods(root)) {
        if (!offline_custom_map_.empty() && e.kind == netplay::maps::TransferKind::Map &&
            (e.display_name == offline_custom_map_ || e.path.stem().string() == offline_custom_map_))
            map_file = e.path;
    }
    std::optional<mutator::GametypeConfig> preset;
    mutator::GametypeConfig g;
    if (offline_preset_ > 0 && mutator::build_preset(offline_preset_, g)) preset = g;
    const std::string title = offline_custom_map_.empty() ? "My EOD Pack" : offline_custom_map_;
    std::error_code ec;
    fs::create_directories(root / "export", ec);
    std::string name;
    for (char ch : title) name.push_back(std::isalnum((unsigned char)ch) ? ch : '_');
    const fs::path out = root / "export" / (name + ".eodshare");
    std::string err;
    if (!map_file && !preset) {
        set_status("Pick a custom map or a custom mode first, then export");
        fx.sound = Sound::Error;
        return;
    }
    if (ms::export_session_for_discord(title, cfg_.nickname.empty() ? "Player" : cfg_.nickname, "1.0", map_file, car_files, preset, out, err)) {
        set_status("Exported to " + host_path_utf8(out));
        fx.sound = Sound::Select;
    } else {
        set_status("Export failed: " + err);
        fx.sound = Sound::Error;
    }
}

std::string Menu::copy_text() {
    if (!net_ || tab_ != Tab::Play) return {};
    std::string code = net_->snapshot().code;
    if (!code.empty()) set_status("Garage Code " + code + " copied");
    return code;
}

}  // namespace frontend
