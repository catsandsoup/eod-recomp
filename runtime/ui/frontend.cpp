// frontend.cpp - the front end's model (see frontend.h).
#include "../core/host_file.h"
#include "frontend.h"
#include "../platform/trigger_driving_map.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "../app/game_frontend.h"
#include "quick_eve.h"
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
std::string upper(std::string s) {
    for (char &c : s) c = (char)toupper((unsigned char)c);
    return s;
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
    for (int i = 0; i < 4; ++i) {
        split_seats_[i].active = (i < split_players_);
        split_seats_[i].pad_port = i;
        split_seats_[i].car_model = kDefaultCars[i];
        split_seats_[i].paint = i;
    }
    sync_draft_from_preset(mutator::PRESET_STANDARD);
}
Menu::~Menu() = default;

void Menu::set_session_kind(game_frontend::SessionKind k) {
    session_kind_ = k;
    sub_screen_ = chooser_back_ = SubScreen::None;
}

void Menu::set_sub_screen(SubScreen s) {
    if (s == SubScreen::None) leave_chooser(); else sub_screen_ = s;
    browser_cat_ = 0;
}

void Menu::activate_home_card(int idx, Effects &fx) {
    fx.sound = Sound::Select;
    switch (std::clamp(idx, 0, 5)) {
    case 5: open_dares(); break;
    case 0: // CONTINUE CAREER
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Career;
        sub_screen_ = SubScreen::None;
        break;
    case 1: // MULTIPLAYER -> 3-card Multiplayer Hub
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::MultiplayerHub;
        break;
    case 2: // QUICK RACE -> Solo / Split-Screen / Custom Events
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Solo;
        sub_screen_ = SubScreen::None;
        break;
    case 4: // SETTINGS & GRAPHICS
        set_tab(Tab::Graphics);
        break;
    }
}

void Menu::select_home_nav(int nav_idx) {
    if (unified_results::eve_pick_active()) return;
    if (first_run_) { first_run_ = false; cfg_.first_run_done = true; dirty_ = true; }
    chooser_back_ = SubScreen::None;
    status_.clear();
    switch (nav_idx) {
    case 0: // HOME
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::HomeHub;
        break;
    case 1: // CAREER
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Career;
        sub_screen_ = SubScreen::None;
        break;
    case 2: // QUICK RACE
        tab_ = Tab::Play;
        session_kind_ = game_frontend::SessionKind::Solo;
        sub_screen_ = SubScreen::None;
        break;
    case 3: // MULTIPLAYER
        tab_ = Tab::Play;
        sub_screen_ = SubScreen::MultiplayerHub;
        break;
    case 4: // MODS
        set_tab(Tab::Mods);
        break;
    case 5: // SETTINGS: the first of its pages, or the last when coming back from Cheats
        set_tab(tab_ == Tab::Cheats ? Tab::Settings : Tab::Graphics);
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

std::vector<std::string> Menu::events_on(const std::string &track) const {
    const auto snap = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    std::vector<std::string> out;
    for (size_t t = 0; t < snap.retail_tracks.size() && t < snap.retail_track_events.size(); ++t) {
        if (snap.retail_tracks[t] != track) continue;
        for (const std::string &raw : snap.retail_track_events[t]) {  // Battle comes in several sizes: one name, and Opponents says how many
            if (raw == "Battle (1v1, humans only)") continue;
            const std::string e = raw.compare(0, 8, "Battle (") == 0 ? "Battle" : raw;
            if (std::find(out.begin(), out.end(), e) == out.end()) out.push_back(e);
        }
        break;
    }
    return out;
}
std::vector<std::string> Menu::tracks_with_events() const {
    std::vector<std::string> out;
    const auto snap = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    for (size_t t = 0; t < snap.retail_tracks.size() && t < snap.retail_track_events.size(); ++t) if (!snap.retail_track_events[t].empty()) out.push_back(snap.retail_tracks[t]);
    return out;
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
    if (!mutator::preset_fits(static_cast<uint8_t>(offline_preset_), offline_custom_map_.empty() ? offline_track_ : "")) {
        offline_preset_ = mutator::PRESET_STANDARD;
        sync_draft_from_preset(mutator::PRESET_STANDARD);
        push_mutator_draft();
    }
    if (!offline_custom_map_.empty()) {  // a map on the empty arena has no racing line: only a Battle can be played there
        const auto tracks = net_ ? net_->snapshot().retail_tracks : std::vector<std::string>{};
        if (std::find(tracks.begin(), tracks.end(), offline_track_) == tracks.end()) offline_event_ = "Battle";
        return;
    }
    if (retail_track_offers(offline_track_, offline_event_)) return;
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
    if (quick_eve::stage() == quick_eve::Stage::Racing) { quick_eve::not_started(); set_tab(Tab::Play); launch_error_ = why; return; }
    if (dare_launched_) { open_dares(); launch_error_ = why; return; }
    if (net_ && net_->snapshot().phase == game_frontend::Snapshot::Phase::Lobby) { select_home_nav(3); launch_error_ = why; return; }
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
            {mutator::PRESET_DESTRUCTIONWARE, "Woodly",      true},
            {mutator::PRESET_INFECTION,       "Hastings",    false},
            {mutator::PRESET_FIESTA_ROULETTE, "Ashland", false},
            {mutator::PRESET_CROWN_RUN,       "Gilroy",      true},
            {mutator::PRESET_BURN_THE_HAY,    "Mankato",     true},
        };
        for (const auto &p : kParty) {
            if (!mutator::preset_offered(p.preset)) continue;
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
            {"Battle", "Wreck other cars to score. First to the target wins."},
            {"No-Rules Race", "A race with full contact. Finish first to win."},
            {"Figure-8 Jump Race", "A crossing and a jump on every lap. Finish first to win."},
            {"Demolition Derby", "Wreck the other cars to score. Most points wins."},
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
            it.badge = "My mode";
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
            it.badge = "My mode";
            it.track_art = g.config.default_track.empty() ? "Anoka" : g.config.default_track;
            it.is_custom_mode = true;
            out.push_back(std::move(it));
        }
        BrowserItem add;
        add.id = "save_new_mode";
        add.title = "Save as my own mode";
        add.subtitle = "Saves these rules as a mode.";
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
            const bool lobby = net_ && session_kind_ == game_frontend::SessionKind::Online;
            if (!car_browser_for_.empty()) set_field_car(car_browser_for_, int(it.car_num));
            else if (!lobby) {  // the lobby's car is not the one for Quick Race
                split_seats_[seat].car_model = model;
                split_seats_[seat].vehicle_num = it.car_num;
                split_seats_[seat].paint = it.paint;
            } else {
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
            fit_event_to_track();
            if (net_ && session_kind_ == game_frontend::SessionKind::Online) {
                net_->submit({game_frontend::Command::Kind::SelectCustomMap, offline_custom_map_});
            }
        } else {
            offline_custom_map_.clear();
            offline_track_ = it.id.substr(6);
            fit_event_to_track();
            if (net_ && session_kind_ == game_frontend::SessionKind::Online) {
                net_->submit({game_frontend::Command::Kind::SelectCustomMap, ""});
                lobby_option("set:track:" + offline_track_);
            }
        }
        sub_screen_ = SubScreen::None;
        return;
    }
    // ModeBrowser selection
    if (it.id.compare(0, 7, "preset:") == 0) {
        offline_preset_ = it.preset_id;
        offline_event_ = "Battle";
        if (!retail_track_offers(offline_track_, offline_event_) || !mutator::preset_fits(static_cast<uint8_t>(it.preset_id), offline_custom_map_.empty() ? offline_track_ : "")) { offline_track_ = track_for(offline_event_, it.track_art); offline_custom_map_.clear(); }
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
    if (session_kind_ == game_frontend::SessionKind::Online) lobby_option("set:mode:" + std::to_string(offline_preset_) + "|" + offline_event_);
    sub_screen_ = SubScreen::None;
}

void Menu::lobby_option(const std::string &text) {
    game_frontend::Command c{};
    c.kind = game_frontend::Command::Kind::Option;
    c.text = text;
    if (net_) net_->submit(std::move(c));
}

void Menu::reset_rules() {
    mutator_draft_ = draft_base_;
    push_mutator_draft();
}

void Menu::set_quick_rail(bool on) {
    quick_rail_ = on;
    sub_screen_ = SubScreen::None;
    if (on) {
        tab_ = Tab::Play;
    }
}

void Menu::sync_draft_from_preset(uint8_t preset_id) {
    mutator::GametypeConfig cfg;
    if (mutator::build_preset(preset_id, cfg)) { sync_draft_from_config(cfg, preset_id); return; }
    cfg = {};
    cfg.id = "standard";
    cfg.name = "Standard";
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
    if (!mutator_draft_.uses_weapons) mutator_draft_.summary_lines.push_back("No weapons");
    else if (mutator_draft_.feat_bits & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR))
        mutator_draft_.summary_lines.push_back("Chicken launchers on");
    if (mutator_draft_.rule_flags & mutator::RF_TIPS_TAG) {
        char buf[64];
        snprintf(buf, sizeof buf, "%.0f seconds to pass it on", mutator_draft_.tips_fuse_sec);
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
    if (error_active()) return error_disc_ && setup_ ? setup_.get() : race_.get();
    if (watch_.lost_seat() >= 0 || unified_results::active() || unified_results::replay().on || unified_results::eve_pick_active() || unified_results::eve_pick_closing() || first_run_ || asks_play_stats()) return race_.get();
    if (tab_ != Tab::Play) return tab_ != Tab::Mods || mod_settings_ ? screens_.get() : nullptr;
    if (quick_rail_ || quick_eve::showing()) return race_.get();
    if (sub_screen_ == SubScreen::DaresHub) return dares_.get();
    if (sub_screen_ == SubScreen::HomeHub) return hub_.get();
    if (net_busy_ || sub_screen_ == SubScreen::MultiplayerHub || session_kind_ == SK::Online) {
        const bool choosing = sub_screen_ == SubScreen::MapBrowser || sub_screen_ == SubScreen::ModeBrowser || sub_screen_ == SubScreen::CarBrowser || sub_screen_ == SubScreen::RulesDrawer;
        return choosing && net_busy_ ? hub_.get() : online_.get();
    }
    return session_kind_ == SK::Solo || session_kind_ == SK::SplitScreen ? hub_.get() : race_.get();
}


void Menu::leave_online() {
    join_attempt_.reset();
    sub_screen_ = SubScreen::MultiplayerHub;
    if (net_) net_->submit({game_frontend::Command::Kind::Disconnect});
}
void Menu::quit_game() {
    using namespace std::chrono_literals;
    const bool told = net_busy_;
    if (told) leave_online();
    quit_at_ = std::chrono::steady_clock::now() + (told ? 600ms : 0ms);  // the goodbye is sent a few times
}
void Menu::choose_for_lobby(SubScreen s) {
    if (!net_) return;
    const auto snap = net_->snapshot();
    if (!own_setup_) own_setup_ = std::make_unique<RaceSetup>(RaceSetup{offline_track_, offline_event_, offline_custom_map_, offline_preset_, mutator_draft_, draft_base_});
    car_browser_seat_ = 0;
    session_kind_ = game_frontend::SessionKind::Online;
    offline_track_ = snap.track_pic;
    offline_custom_map_ = snap.custom_map_id;
    offline_preset_ = snap.mutator_draft.preset_id;
    for (const auto &o : snap.options) if (o.id == "mode") offline_event_ = offline_preset_ ? "Battle" : o.value;
    sync_draft_from_preset(offline_preset_);
    if (!snap.mutator_draft.custom_json.empty()) mutator_draft_ = snap.mutator_draft;
    set_sub_screen(s);
}
bool Menu::open_online_garage(Effects &fx) {
    const auto s = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    if (s.phase != game_frontend::Snapshot::Phase::Lobby || s.ready || !s.car_pic) return false;
    const auto car = std::find_if(s.car_catalog.begin(), s.car_catalog.end(), [&](const auto &c) {
        return wears(c, s.car_pic);
    });
    if (car == s.car_catalog.end()) return false;
    fx.garage_request = {native_garage::Origin::Online, s.car_pic, 0, car->model};
    fx.open_paint_shop = true;
    return true;
}
bool Menu::over_race() const { return net_ && net_->snapshot().ee_state > 1; }

void Menu::leave_race(int nav) {
    quick_eve::leave();
    if (net_) {
        game_frontend::Command c{};
        c.kind = game_frontend::Command::Kind::LaunchTransition;
        c.transition.target = 1;  // TransitionTarget::Hub
        net_->submit(std::move(c));
    }
    quick_rail_ = false;
    select_home_nav(nav);
}
void Menu::force_home() {
    quick_eve::leave();
    if (net_) {
        game_frontend::Command c{};
        c.kind = game_frontend::Command::Kind::LaunchTransition;
        c.transition.target = 1;
        c.transition.online_arg = "force_reset";
        net_->submit(std::move(c));
    }
    quick_rail_ = false;
    watch_.end();
    select_home_nav(0);
}
bool Menu::keyboard_can_drive(int seat) const {
#ifdef _WIN32  // the keyboard drives the first of ports 1 and 2 without a controller
    if (seat > 1) return false;
#endif
    return seat >= 0 && seat < int(seat_devices_.size()) && std::find(seat_devices_.begin(), seat_devices_.end(), kKeyboardDevice) == seat_devices_.end();
}
void Menu::keyboard_takes_lost_seat(Effects &fx) {
    const int seat = watch_.lost_seat();
    if (!keyboard_can_drive(seat)) return;
    seat_devices_[size_t(seat)] = kKeyboardDevice;
    split_seats_[size_t(seat)].pad_port = -1;
#ifndef _WIN32
    cfg_.keyboard_port = seat + 1;
    fx.input_layout = dirty_ = true;
#endif
    watch_.begin(seat_devices_);
    fx.close = true;
}

void Menu::leave_home(Effects &fx) {
    if (!over_race()) { fx.sound = Sound::None; return; }
    quick_rail_ = false;
    fx.close = true;
    fx.sound = Sound::Back;
}

bool Menu::custom_rules_apply() const {
    return !*mutator::preset_match(static_cast<uint8_t>(offline_preset_));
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
    dare_launched_ = !e.eve;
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
    tr.rules.difficulty = cfg_.ai_difficulty;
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
    cmd.transition.rules.difficulty = cfg_.ai_difficulty;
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
    join_attempt_.reset();
}

void Menu::open() {
    if (music_) music_->rescan();
    status_.clear();
    if (race_) race_->opened();  // a second Pause in one race starts afresh: new standings, Keep driving chosen
    mods_.set_mods_root(host_.mods_root);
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
    if (quick_rail_) { set_tab(tab_ == Tab::Cheats ? Tab::Settings : Tab::Cheats); return; }  // over a race there are only these two
    workshop_from_ = dir;
    select_home_nav((nav_index() + dir + kNavCount) % kNavCount);
}

void Menu::set_tab(Tab t) {
    if (t != Tab::Play && (unified_results::eve_pick_active())) return;
    if (t != Tab::Play) {
        sub_screen_ = SubScreen::None;
    } else if (sub_screen_ == SubScreen::HomeHub || sub_screen_ == SubScreen::MultiplayerHub) {
        sub_screen_ = SubScreen::None;
    }
    if (t != Tab::Mods) mod_settings_ = false;
    tab_ = t;
    status_.clear();
}

void Menu::show_error(const std::string &title, const std::string &message, bool offer_disc, bool fatal) {
    error_title_ = title;
    error_message_ = message;
    error_disc_ = offer_disc;
    error_fatal_ = fatal;
}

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

void Menu::remember_join(const game_frontend::Command &command) {
    join_attempt_ = std::make_unique<game_frontend::Command>(command);
}

void Menu::submit_join(game_frontend::Command command) {
    remember_join(command);
    net_->submit(std::move(command));
}

void Menu::cancel_join() {
    join_attempt_.reset();
    if (net_) net_->submit({game_frontend::Command::Kind::Cancel});
}

void Menu::pick_field_car(const std::string &rule) {
    if (online_lobby()) choose_for_lobby(SubScreen::CarBrowser); else set_sub_screen(SubScreen::CarBrowser);
    car_browser_seat_ = 0;
    car_browser_for_ = rule;
}
void Menu::set_field_car(const std::string &rule, int number) {
    if (online_lobby()) { lobby_option("set:" + rule + ":" + std::to_string(number)); return; }
    (rule == "hunted_car" ? offline_rules_.hunted_car : offline_rules_.other_car) = number;
}
match_rules::ModeRuleGroup Menu::mode_group() {
    resolve_seats();
    uint32_t type = 0;
    const auto s = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    for (size_t t = 0; t < s.retail_tracks.size() && t < s.retail_track_events.size() && t < s.retail_track_event_types.size(); ++t) {
        if (s.retail_tracks[t] != offline_track_) continue;
        const auto &events = s.retail_track_events[t];
        const auto &types = s.retail_track_event_types[t];
        for (size_t e = 0; e < events.size() && e < types.size(); ++e) if (events[e] == offline_event_) { type = types[e]; break; }
        break;
    }
    return match_rules::classify_mode(offline_event_, type, uint8_t(offline_preset_));
}
// The numbers the picked mode goes by, by id: how long, how many, which goal.
std::vector<std::string> Menu::goals() {
    const auto group = mode_group();
    std::vector<std::string> out;
    if (match_rules::mode_uses_laps(group)) out.push_back("play_laps");
    if (match_rules::mode_uses_kills(group, offline_preset_, mutator_draft_.rule_flags)) out.push_back("play_kills");
    if (match_rules::mode_uses_time_limit(group)) out.push_back("play_time");
    if (match_rules::mode_uses_flags(group)) out.push_back("play_flags");
    if (match_rules::mode_uses_targets(group)) out.push_back("play_targets");
    return out;
}

std::vector<Menu::Rule> Menu::rules(int part) const {
    const auto snap = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    const bool guest = online_lobby() && !snap.is_host;
    const auto &d = guest && !snap.mutator_draft.name.empty() ? snap.mutator_draft : mutator_draft_;
    std::vector<Rule> out;
    const auto number = [&](const char *id, float v, const char *unit) { char b[32]; snprintf(b, sizeof b, "%.2f%s", v, unit); out.push_back({id, b}); };
    const auto flag = [&](const char *id, uint32_t bit) { out.push_back({id, d.feat_bits & bit ? "ON" : "OFF"}); };
    if (part == 0) {
        out.push_back({"draft_preset", mutator::preset_label(d.preset_id)});
        if (match_rules::mode_uses_tips_fuse(d.preset_id, d.rule_flags)) number("draft_fuse", d.tips_fuse_sec, " S");
        if (match_rules::mode_has_safe_zone(d.rule_flags)) {
            number("draft_storm_r", d.storm_radius_m, " M");
            number("draft_storm_s", d.storm_shrink_mps, " M/S");
            number("draft_storm_dps", d.storm_dps * 100.0f, "%/S");
        }
        if (match_rules::mode_uses_fiesta_interval(d.preset_id, d.rule_flags)) number("draft_fiesta", d.fiesta_interval_sec, " S");
        if (match_rules::mode_uses_shuffle_rounds(d.preset_id)) out.push_back({"draft_shuffle", d.shuffle_rounds ? "ON" : "OFF"});
    } else if (part == 1) {
        constexpr uint32_t kChickens = mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR | mutator::FB_RAIN_CHICKENS;
        flag("draft_turbo", mutator::FB_TURBO);
        // Only a Battle gives every car a launcher; a lobby has a switch of its own for the other events.
        const bool launchers = d.uses_weapons && (d.preset_id || offline_event_.rfind("Battle", 0) == 0);
        if (launchers) flag("draft_chickens", mutator::FB_CHICKEN_STRAIGHT);
        if (launchers && (d.feat_bits & kChickens)) {
            number("draft_chicken_reload", d.chicken_reload_sec, " S");
            number("draft_chicken_force", d.chicken_force_scale, "X");
        }
        flag("draft_ohk", mutator::FB_ONE_HIT_KILLS);
        flag("draft_deadly", mutator::FB_DEADLY_AMBITION);
        flag("draft_invincible", mutator::FB_INVINCIBLE);
    } else if (part == 2) {
        number("draft_grav", d.gravity_scale, "X");
        number("draft_mass", d.mass_scale, "X");
        number("draft_grip", d.grip_scale, "X");
        number("draft_torque", d.torque_scale, "X");
        number("draft_speed", d.top_speed_scale, "X");
        number("draft_dmg", d.damage_taken_scale, "X");
    } else {
        out.push_back({"play_ai", ""});
        if (!guest) out.push_back({"draft_save_json", "", true});
    }
    return out;
}

void Menu::reset_tab(Tab t) {
    const Config d;
    switch (t) {
    case Tab::Graphics:
        cfg_.render_scale = 0; cfg_.aspect = "display"; cfg_.fullscreen = d.fullscreen; cfg_.vsync = d.vsync;
        cfg_.smooth_display = d.smooth_display; cfg_.frame_skip = d.frame_skip; cfg_.detail = d.detail; cfg_.fov = d.fov; cfg_.show_fps = d.show_fps;
        break;
    case Tab::Settings:
        cfg_.audio = d.audio; cfg_.volume = d.volume; cfg_.menu_music_volume = d.menu_music_volume;
        cfg_.music_volume = d.music_volume; cfg_.engine_volume = d.engine_volume;
        cfg_.sfx_volume = d.sfx_volume; cfg_.announcer_volume = d.announcer_volume;
        cfg_.voice_volume = d.voice_volume; cfg_.lower_game_during_voice = d.lower_game_during_voice;
        cfg_.pause_in_menu = d.pause_in_menu;
        cfg_.fast_boot = d.fast_boot; cfg_.skip_memcard = d.skip_memcard;
        cfg_.manual_recovery = d.manual_recovery; cfg_.car_durability = d.car_durability;
        cfg_.verbose_logging = d.verbose_logging;
        break;
    case Tab::Inputs:
        for (int i = 0; i < KEY_COUNT; i++) cfg_.keys[i] = d.keys[i];
        cfg_.turbo_keys = d.turbo_keys;
        for (int p = 0; p < 2; p++) {
            cfg_.stick_deadzone[p] = d.stick_deadzone[p]; cfg_.stick_outer[p] = d.stick_outer[p]; cfg_.stick_curve[p] = d.stick_curve[p];
            cfg_.trigger_deadzone[p] = d.trigger_deadzone[p]; cfg_.trigger_curve[p] = d.trigger_curve[p];
        }
        std::copy(std::begin(d.vibration), std::end(d.vibration), cfg_.vibration);
        std::copy(std::begin(d.drive_pad), std::end(d.drive_pad), cfg_.drive_pad);
#ifndef _WIN32
        cfg_.keyboard_port = d.keyboard_port; cfg_.keyboard_layout = d.keyboard_layout;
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

void Menu::step(const std::string &id, int dir, Effects &fx) {
    using D = game_frontend::MutatorDraft;
    const int by = dir >= 0 ? 1 : -1;
    fx.sound = Sound::Move;
    if (id.size() >= 9 && id.compare(0, 4, "seat") == 0) {
        auto &seat = split_seats_[size_t(std::clamp(id[4] - '0', 0, 3))];
        int paints = 1;
        uint32_t base = 0;
        std::vector<uint32_t> numbers;
        if (id.compare(5, std::string::npos, "_paint") == 0) {
            lookup_car_entry(net_.get(), seat.car_model, paints, base, &numbers);
            const int count = std::max(1, paints);
            seat.paint = ((seat.paint + by) % count + count) % count;
            if (base) seat.vehicle_num = paint_number(numbers, base, seat.paint);
            return;
        }
        if (id.compare(5, std::string::npos, "_car") != 0) return;
        const auto cars = car_names();
        const int n = int(cars.size()), at = int(std::find(cars.begin(), cars.end(), seat.car_model) - cars.begin());
        seat.car_model = cars[size_t(((at < n ? at : 0) + by + n) % n)];
        seat.paint = 0;
        seat.vehicle_num = lookup_car_entry(net_.get(), seat.car_model, paints, base) ? base : 0;
        return;
    }
    if (id == "play_kills") { offline_rules_.kills = match_rules::step_kills(offline_rules_.kills, dir); return; }
    if (id == "play_time") { offline_rules_.time_limit_s = match_rules::step_time(offline_rules_.time_limit_s, dir); return; }
    if (id == "play_flags") { offline_rules_.flags = match_rules::step_flags(offline_rules_.flags, dir); return; }
    if (id == "play_targets") { offline_rules_.targets = match_rules::step_targets(offline_rules_.targets, dir); return; }
    if (id == "play_laps") {  // the usual number (-1) sits below 1 and goes round with 50
        offline_laps_ = offline_laps_ < 1 ? (by > 0 ? 1 : 50) : offline_laps_ + by;
        if (offline_laps_ < 1 || offline_laps_ > 50) offline_laps_ = -1;
        return;
    }
    if (id == "play_ai") {  // -1 = the track's own field, else 0 up to a full grid; goes round
        const int humans = session_kind_ == game_frontend::SessionKind::SplitScreen ? std::clamp(split_players_, 2, 4) : 1;
        const int fill = int(battle_layout::kMaxCars) - humans;
        offline_ai_bots_ = std::min(offline_ai_bots_, fill) + by;
        if (offline_ai_bots_ > fill) offline_ai_bots_ = -1;
        else if (offline_ai_bots_ < -1) offline_ai_bots_ = fill;
        return;
    }
    if (online_lobby() && !hosting()) { fx.sound = Sound::Error; return; }  // the host's rules
    if (id == "draft_preset") {
        const int n = int(mutator::preset_count());
        int next = mutator_draft_.preset_id;
        do next = (next + (by < 0 ? n - 1 : 1)) % n; while (!mutator::preset_offered(next));
        offline_preset_ = uint8_t(next);
        sync_draft_from_preset(offline_preset_);
        push_mutator_draft();
        return;
    }
    if (id == "draft_shuffle") { mutator_draft_.shuffle_rounds = !mutator_draft_.shuffle_rounds; push_mutator_draft(); return; }
    static constexpr struct { const char *id; uint32_t bit; } kFlags[] = {{"draft_turbo", mutator::FB_TURBO}, {"draft_chickens", mutator::FB_CHICKEN_STRAIGHT},
        {"draft_ohk", mutator::FB_ONE_HIT_KILLS}, {"draft_deadly", mutator::FB_DEADLY_AMBITION}, {"draft_invincible", mutator::FB_INVINCIBLE}};
    for (const auto &f : kFlags) if (id == f.id) { mutator_draft_.feat_bits ^= f.bit; push_mutator_draft(); return; }
    static constexpr struct { const char *id; float D::*value; float by, low, high; } kNumbers[] = {
        {"draft_fuse", &D::tips_fuse_sec, 5, 5, 120}, {"draft_storm_r", &D::storm_radius_m, 10, 20, 250}, {"draft_storm_s", &D::storm_shrink_mps, 0.25f, 0, 10},
        {"draft_storm_dps", &D::storm_dps, 0.02f, 0, 1}, {"draft_fiesta", &D::fiesta_interval_sec, 5, 5, 120}, {"draft_chicken_reload", &D::chicken_reload_sec, 0.25f, 0.25f, 10},
        {"draft_chicken_force", &D::chicken_force_scale, 0.25f, 0.25f, 8}, {"draft_grav", &D::gravity_scale, 0.10f, 0.10f, 4}, {"draft_mass", &D::mass_scale, 0.15f, 0.40f, 5},
        {"draft_grip", &D::grip_scale, 0.10f, 0.20f, 3}, {"draft_torque", &D::torque_scale, 0.10f, 0.25f, 3}, {"draft_speed", &D::top_speed_scale, 0.10f, 0.40f, 3},
        {"draft_dmg", &D::damage_taken_scale, 0.10f, 0, 5}};
    for (const auto &n : kNumbers) if (id == n.id) {
        float &v = mutator_draft_.*n.value;
        v = std::clamp(v + float(dir) * n.by, n.low, n.high);
        push_mutator_draft();
        return;
    }
    fx.sound = Sound::None;
}

// Every car by name, the added ones last.
std::vector<std::string> Menu::car_names() const {
    std::vector<std::string> cars;
    const auto add = [&](const std::string &name) { if (!name.empty() && std::find(cars.begin(), cars.end(), name) == cars.end()) cars.push_back(name); };
    const auto snap = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    for (const auto &c : snap.retail_cars) add(c);
    for (const auto &c : snap.car_catalog) add(c.model);
    if (snap.catalog_ready) return cars;
    if (cars.empty()) for (const char *c : {"Gladiator", "Outlaw", "Bulldog", "Bus", "Algar", "Hearse", "Raven"}) add(c);
    add("Phantom");
    add("Cup Car");
    for (const auto &m : mods_.enabled_mods()) if (m.second == eod::mods::Kind::Car) add(m.first);
    return cars;
}

void Menu::press(const std::string &id, Effects &fx) {
    fx.sound = Sound::Select;
    if (id.size() >= 9 && id.compare(0, 4, "seat") == 0 && id[4] >= '0' && id[4] <= '3') {
        const int seat = id[4] - '0';
        if (id.compare(5, std::string::npos, "_car") == 0) { car_browser_seat_ = seat; set_sub_screen(SubScreen::CarBrowser); return; }
        if (id.compare(5, std::string::npos, "_garage") != 0) return;
        const auto &car = split_seats_[size_t(seat)];
        const bool split = session_kind_ == game_frontend::SessionKind::SplitScreen;
        if (!car.vehicle_num || car.car_model.empty() || (split && !car.active)) { fx.sound = Sound::Error; return; }
        fx.garage_request = {split ? native_garage::Origin::SplitScreen : native_garage::Origin::Solo, car.vehicle_num, seat, car.car_model, split ? car.pad_port : 0};
        fx.open_paint_shop = true;
        return;
    }
    if (id == "seat_setup") open_seat_screen(last_source_);
    else if (id == "open_mode_browser") set_sub_screen(SubScreen::ModeBrowser);
    else if (id == "open_map_browser") set_sub_screen(SubScreen::MapBrowser);
    else if (id == "open_car_browser") { car_browser_seat_ = 0; set_sub_screen(SubScreen::CarBrowser); }
    else if (id == "open_rules_drawer") set_sub_screen(SubScreen::RulesDrawer);
    else if (id == "rules_back") { set_sub_screen(SubScreen::None); fx.sound = Sound::Back; }
    else if (id == "draft_save_json") {
        const std::string name = save_mode();
        set_status(name.empty() ? "The mode could not be saved." : "Saved as " + name);
    }
    else if (id == "launch_solo") { launch_offline_match(false, fx); fx.close = true; }
    else if (id == "launch_split") {
        if (seat_devices_.size() < 2) { open_seat_screen(last_source_); return; }
        launch_offline_match(true, fx);
        fx.close = true;
    }
    else if (id == "leave") leave_online();
    else if (id == "quit") fx.quit = true;
    else if (id == "retry") fx.retry = true;
}

// Back, Start and Esc uncover only something that is being driven. With nothing behind the menu they lead to Home.
Effects Menu::update(const Input &in) {
    Effects fx = update_page(in);
    if (quit_at_ && std::chrono::steady_clock::now() >= *quit_at_) { quit_at_.reset(); fx.quit = true; }
    if (own_setup_ && sub_screen_ != SubScreen::MapBrowser && sub_screen_ != SubScreen::ModeBrowser && sub_screen_ != SubScreen::RulesDrawer) {
        const auto own = std::exchange(own_setup_, nullptr);
        offline_track_ = own->track; offline_event_ = own->event; offline_custom_map_ = own->map; offline_preset_ = own->preset;
        mutator_draft_ = own->draft; draft_base_ = own->base;
    }
    if (fx.close && (in.back || in.close) && !in.accept && net_ && !over_race() && !error_active()) {
        fx.close = false;
        select_home_nav(0);
    }
    return fx;
}

Effects Menu::update_page(const Input &in) {
    using P = game_frontend::Snapshot::Phase;
    Effects fx;
    if (in.source >= 0) last_source_ = in.source;
    if (tab_ != Tab::Mods) workshop_live_ = mod_settings_ = false;
    const auto s = net_ ? net_->snapshot() : game_frontend::Snapshot{};
    const bool online = s.phase != P::Offline && s.phase != P::Disconnected && s.phase != P::Error;
    net_busy_ = online || !s.error.empty();
    // What Pause stood over has ended by itself (an online race did): on to where that leads.
    if (quick_rail_ && net_ && !over_race() && s.phase != P::Racing && s.phase != P::Loading && s.phase != P::WaitingForStart) {
        quick_rail_ = false;
        if (tab_ == Tab::Play) select_home_nav(online_lobby() ? 3 : 0);
    }
    if (HubPage *page = hub()) { page->update(*this, in, fx); return fx; }
    // the Workshop, a full-screen place of its own
    if (error_active() || tab_ != Tab::Mods || !workshop_) return fx;
    if (!workshop_live_) { workshop_->enter(workshop_from_); workshop_from_ = 0; workshop_live_ = true; return fx; }
    const Page::Go go = workshop_->update(in, fx.sound, online);
    switch (go) {
    case Page::Go::Stay: break;
    case Page::Go::Home: select_home_nav(0); break;
    case Page::Go::PrevTab: step_nav(-1); break;
    case Page::Go::NextTab: step_nav(1); break;
    case Page::Go::Settings:
        mods_.set_mods_root(host_.mods_root);
        mods_.open(now_ms_);
        mod_settings_ = true;
        break;
    case Page::Go::Race:
    case Page::Go::RaceSetup:
        select_home_nav(2);
        offline_track_ = workshop_->track();
        offline_custom_map_.clear();
        fit_event_to_track();
        if (go == Page::Go::Race) { launch_offline_match(false, fx); fx.close = true; }
        break;
    }
    return fx;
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
        if (split_seats_[i].pad_port >= 0 && split_seats_[i].device_label == "Keyboard") split_seats_[i].device_label = "Controller " + std::to_string(split_seats_[i].pad_port + 1);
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

// The added track and the mode picked in Quick Race, as one file for a friend.
std::string Menu::save_setup_as_file() {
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
        return "Pick an added track or a party mode in Quick Race first";
    }
    if (!ms::export_session_for_discord(title, cfg_.nickname.empty() ? "Player" : cfg_.nickname, "1.0", map_file, car_files, preset, out, err)) return "It could not be saved: " + err;
    return "Saved as " + host_path_utf8(out.filename());
}

std::string Menu::copy_text() {
    if (!net_ || tab_ != Tab::Play) return {};
    std::string code = net_->snapshot().code;
    if (!code.empty()) set_status("Garage Code " + code + " copied");
    return code;
}

}  // namespace frontend
