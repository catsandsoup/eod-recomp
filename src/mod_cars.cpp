#include "mod_cars.h"

#include "added_car_files.h"
#include "battle_layout.h"
#include "cooker/retail_formats.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "iop/iop.h"
#include "mods/mod_library.h"
#include "mods/mod_package.h"
#include "mods/mod_worker.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <memory>

extern "C" {
void f_0012A620_orig(void);
void f_0012A680_orig(void);
void f_0012A700_orig(void);
void f_0012C898_orig(void);
void port_00164218(void);
void f_00111F10_orig(void);
void f_00112A70_orig(void);
void f_00112948_orig(void);
void f_00112A08_orig(void);
void f_002A7B10_orig(void);
void f_00112298_orig(void);
void f_002B99C8_orig(void);
void f_00131460(void);  // open an archive's list
void f_00132720(void);  // close it
void f_00132890(void);  // open an archive and keep its resident members in memory
void f_00132798(void);  // close it
}

namespace mod_cars {
namespace {
namespace fs = std::filesystem;
namespace layout = battle_layout;
constexpr uint32_t kVehicleTable = 0x003CBEE4, kDriverTable = 0x003CBEE0, kVehicleCount = 0x00439704, kDriverCount = 0x00439700;
constexpr uint32_t kHumans = 0x00439708, kHumanCount = 0x00439858, kStride = 0x54;
constexpr uint32_t kClass = 4;  // stock cars: outside the disc's compact, midsize, muscle and special

std::vector<std::unique_ptr<const std::vector<Series>>> g_lists;  // never freed: other threads keep references
std::atomic<const std::vector<Series> *> g_list{nullptr};
uint64_t g_revision = 0;

// Guest tables. The disc's own blocks stay allocated and are handed back before the game frees them.
uint32_t g_disc_vehicles = 0, g_disc_drivers = 0, g_disc_nv = 0, g_disc_nd = 0;
std::vector<std::string> g_open;  // archives the running race holds
bool g_career = false;             // Career ranks and lists every driver there is: it only knows the disc's
int g_holds = 0;                  // times the game opened race.res

std::string lower(std::string s) {
    for (char &c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
bool ieq(const std::string &a, const std::string &b) { return lower(a) == lower(b); }
std::string guest_text(uint32_t at, uint32_t size) {
    std::string s;
    for (uint32_t i = 0; i < size && at < EE_RAM_SIZE - size && ee_r8(at + i); ++i) s.push_back(char(ee_r8(at + i)));
    return s;
}
void put_text(uint32_t at, const std::string &s, uint32_t size) {
    for (uint32_t i = 0; i < size; ++i) ee_w8(at + i, i < s.size() && i + 1 < size ? uint8_t(s[i]) : 0);
}

bool describe(const fs::path &res, Series &s, std::string &err) {
    eod::cooker::Archive a;
    std::vector<uint8_t> raw;
    std::vector<eod::cooker::KeyValueSection> secs;
    if (!a.open(res, err, false)) return false;
    if (!a.read_member("mod_cars.val", raw)) { err = "it has no car list"; return false; }
    if (!eod::cooker::parse_key_value_table(raw.data(), raw.size(), secs, err)) return false;
    for (const auto &x : secs) {
        const auto text = [&](const char *k) { const auto *v = x.find(k); return v ? *v : std::string(); };
        const auto number = [&](const char *k, int lo, int hi, int none) { const auto *v = x.find(k); return v ? std::clamp(std::atoi(v->c_str()), lo, hi) : none; };
        if (x.name == "series") {
            s.id = text("id"); s.name = text("name"); s.surface = text("surface"); s.wheels = text("wheels");
        } else if (x.name == "gears") {
            for (const auto &[track, v] : x.pairs) {
                std::array<float, 5> g{};
                if (std::sscanf(v.c_str(), "%f %f %f %f %f", &g[0], &g[1], &g[2], &g[3], &g[4]) == 5 && std::all_of(g.begin(), g.end(), [](float f) { return f > 0.1f && f < 20; }))
                    s.gears[lower(track)] = g;
            }
        } else if (x.name == "car") {
            Car c;
            c.chassis = text("chassis"); c.name = text("name");
            c.speed = number("speed", 1, 10, 5); c.handling = number("handling", 1, 10, 5); c.durability = number("durability", 1, 10, 5);
            s.cars.push_back(std::move(c));
        } else if (x.name == "driver") {
            Driver d;
            d.number = uint32_t(number("number", 0, 999, 0)); d.name = text("name"); d.chassis = text("chassis"); d.display_number = text("display_number");
            d.color = uint32_t(std::strtoul(text("body_color").c_str(), nullptr, 0)); d.rank = uint32_t(number("rank", 0, 1000, 50));
            s.drivers.push_back(std::move(d));
        }
    }
    const auto plain = [](const std::string &t, size_t max) { return !t.empty() && t.size() <= max && std::all_of(t.begin(), t.end(), [](unsigned char c) { return std::isalnum(c) || c == '_'; }); };
    if (s.id.empty() || s.name.empty() || s.cars.empty() || s.drivers.empty() || !plain(s.wheels, 3)) { err = "its car list is incomplete"; return false; }
    for (const auto &c : s.cars) if (!plain(c.chassis, 10)) { err = "it has an unusable car name"; return false; }
    for (const auto &d : s.drivers) {
        // 600-774 is free on the disc and in the older integrated packs.
        if (d.number < 600 || d.number > 774 || d.name.empty() || d.name.size() > 63 || d.display_number.size() > 7 ||
            std::none_of(s.cars.begin(), s.cars.end(), [&](const Car &c) { return c.chassis == d.chassis; }) ||
            !a.find(std::to_string(d.number) + ".tex")) { err = "driver " + std::to_string(d.number) + " is unusable"; return false; }
    }
    return true;
}

// Is the player's car one of ours? The humans' chosen numbers are set before a roster is drawn.
std::vector<const Series *> human_series() {
    std::vector<const Series *> out;
    const uint32_t n = std::min(ee_r32(kHumanCount), 4u);
    for (uint32_t i = 0; i < n; ++i) out.push_back(series_of(ee_r32(kHumans + i * kStride + 4)));
    return out;
}

// The field is drawn from the people's own cars, class and model; nobody else drives a trailer, so a person who does
// would leave it empty (the picker then gives up: "infinite loop finding eligible vehicles"). While it draws, their
// trailer passes for an ordinary car. The race itself is set up afterwards, from the vehicle number, with the trailer.
class TrailersPassForCars {
public:
    TrailersPassForCars() {
        const uint32_t vehicles = ee_r32(kVehicleTable), n = ee_r32(kVehicleCount), people = ee_r32(kHumanCount);
        if (!n || n > 4096 || people > 8 || vehicles + n * kStride >= EE_RAM_SIZE) return;
        const auto trailer = [&](uint32_t v) { return (ee_r32(v + 0x44) & 1u) != 0; };
        uint32_t car = 0;
        for (uint32_t i = 0; i < n && !car; ++i)
            if (const uint32_t v = vehicles + i * kStride; !trailer(v) && ee_r32(v + 0x40) == 2 && ee_r8(v + 8)) car = v;
        for (uint32_t h = 0; h < people && car; ++h)
            for (uint32_t i = 0; i < n; ++i) {
                const uint32_t v = vehicles + i * kStride;
                if (ee_r32(v + 4) != ee_r32(kHumans + h * kStride + 4) || !trailer(v)) continue;
                Kept &k = kept_.emplace_back(Kept{v, {}});
                std::memcpy(k.bytes.data(), ee_ptr(v), kStride);
                std::memcpy(ee_ptr(v + 8), ee_ptr(car + 8), kStride - 8);
            }
    }
    ~TrailersPassForCars() { for (const Kept &k : kept_) std::memcpy(ee_ptr(k.at), k.bytes.data(), kStride); }
    TrailersPassForCars(const TrailersPassForCars &) = delete;
    TrailersPassForCars &operator=(const TrailersPassForCars &) = delete;
private:
    struct Kept { uint32_t at; std::array<uint8_t, kStride> bytes; };
    std::vector<Kept> kept_;
};

// Runs `body` with only the disc's cars and drivers in the tables.
void with_disc_field(void (*body)(void), bool unless_human_drives_added = true) {
    const auto humans = unless_human_drives_added ? human_series() : std::vector<const Series *>();
    const uint32_t nv = ee_r32(kVehicleCount), nd = ee_r32(kDriverCount);
    const bool hide = g_disc_nv && nv > g_disc_nv && std::all_of(humans.begin(), humans.end(), [](const Series *s) { return !s; });
    if (hide) { ee_w32(kVehicleCount, g_disc_nv); ee_w32(kDriverCount, g_disc_nd); }
    {
        const TrailersPassForCars pass;
        body();
    }
    if (hide && ee_r32(kVehicleTable) == layout::kModCarVehicles) { ee_w32(kVehicleCount, nv); ee_w32(kDriverCount, nd); }
}

void native_with_text(void (*fn)(void), const std::string &text) {
    const EEState saved = g_ee;
    put_text(layout::kModCarText, text, 32);
    g_ee.r[4].ud[0] = layout::kModCarText;
    fn();
    g_ee = saved;
}
void open_shared() {
    if (g_holds++) return;
    for (const Series &s : list()) {
        g_open.push_back(lower(s.archive_name));
        native_with_text(f_00132890, g_open.back());
        native_with_text(f_00131460, g_open.back());
    }
}
void close_shared() {
    if (g_holds == 0 || --g_holds) return;
    for (const auto &name : g_open) {
        native_with_text(f_00132720, name);
        native_with_text(f_00132798, name);
    }
    g_open.clear();
}

const bool g_registered = [] {
    added_car::body_file = [](const std::string &chassis) { const Car *c = car(chassis); return c ? c->file : fs::path(); };
    added_car::paint_archive = [](uint32_t number) { const Series *s = series_of(number); return s ? s->archive : fs::path(); };
    added_car::wheel_archive = [](const std::string &prefix) { for (const Series &s : list()) if (ieq(s.wheels, prefix)) return s.archive; return fs::path(); };
    added_car::paint_label = [](uint32_t number) { const Driver *d = driver(number); return !d ? std::string() : d->display_number == "0" ? d->name : d->display_number + " " + d->name; };
    added_car::body_title = [](const std::string &chassis) { const Car *c = car(chassis); return c ? c->name : std::string(); };
    added_car::body_texture = [](std::string_view t) {  // the converter names a body's paint sheet <chassis>.tex
        if (t.size() < 5 || t.substr(t.size() - 4) != ".tex") return false;
        t.remove_suffix(4);
        const auto same = [](char a, char b) { return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b)); };
        for (const Series &s : list()) for (const Car &c : s.cars) if (std::equal(t.begin(), t.end(), c.chassis.begin(), c.chassis.end(), same)) return true;
        return false;
    };
    return true;
}();
}  // namespace

const std::vector<Series> &list() {
    static const std::vector<Series> none;
    const auto *l = g_list.load(std::memory_order_acquire);
    return l ? *l : none;
}
const Driver *driver(uint32_t number) {
    for (const Series &s : list()) for (const Driver &d : s.drivers) if (d.number == number) return &d;
    return nullptr;
}
const Series *series_of(uint32_t number) {
    for (const Series &s : list()) for (const Driver &d : s.drivers) if (d.number == number) return &s;
    return nullptr;
}
const Car *car(const std::string &chassis, const Series **series) {
    for (const Series &s : list()) for (const Car &c : s.cars) if (ieq(c.chassis, chassis)) { if (series) *series = &s; return &c; }
    return nullptr;
}
const std::array<float, 5> *gears(const std::string &series, const std::string &track) {
    for (const Series &s : list()) {
        if (s.id != series) continue;
        auto it = s.gears.find(lower(track));
        if (it == s.gears.end()) it = s.gears.find("kenyon");
        return it == s.gears.end() ? nullptr : &it->second;
    }
    return nullptr;
}

bool sync() {
    if (g_career) return false;  // picked up when Career is left
    using namespace eod::mods;
    Library &lib = global_library();
    if (!lib.is_open()) return false;
    global_worker().install_dropped();
    const uint64_t revision = lib.revision();
    if (revision == g_revision) return false;
    g_revision = revision;
    auto next = std::make_unique<std::vector<Series>>();
    for (const auto &m : lib.list()) {
        if (!m.enabled || m.m.kind != Kind::Car || !adds_only_cars(m.m)) continue;
        const auto same = std::find_if(list().begin(), list().end(), [&](const Series &o) { return o.mod_id == m.m.id && o.package_sha256 == m.package_sha256; });
        Series s;
        std::string err;
        if (same != list().end()) s = *same;
        else {
            std::map<std::string, fs::path> bodies;
            for (const auto &f : m.m.files) {
                const fs::path p = m.dir / "content" / f.path;
                if (lower(p.extension().string()) == ".car") bodies[lower(p.stem().string())] = p;
                else s.archive = p;
            }
            s.mod_id = m.m.id;
            s.package_sha256 = m.package_sha256;
            s.archive_name = s.archive.filename().string();
            if (!describe(s.archive, s, err)) { std::fprintf(stderr, "[mods] cars in \"%s\" are not usable: %s\n", m.m.title.c_str(), err.c_str()); continue; }
            for (Car &c : s.cars) if (const auto b = bodies.find(lower(c.chassis)); b != bodies.end()) c.file = b->second; else err = c.chassis + " has no body file";
            if (!err.empty()) { std::fprintf(stderr, "[mods] cars in \"%s\" are not usable: %s\n", m.m.title.c_str(), err.c_str()); continue; }
        }
        const bool taken = std::any_of(next->begin(), next->end(), [&](const Series &o) {
            return ieq(o.archive_name, s.archive_name) || ieq(o.wheels, s.wheels) ||
                   std::any_of(o.cars.begin(), o.cars.end(), [&](const Car &a) { return std::any_of(s.cars.begin(), s.cars.end(), [&](const Car &b) { return ieq(a.chassis, b.chassis); }); }) ||
                   std::any_of(o.drivers.begin(), o.drivers.end(), [&](const Driver &a) { return std::any_of(s.drivers.begin(), s.drivers.end(), [&](const Driver &b) { return a.number == b.number; }); });
        });
        if (taken) std::fprintf(stderr, "[mods] \"%s\": another mod already adds these cars\n", m.m.title.c_str());
        else next->push_back(std::move(s));
    }
    // The same order on every machine, whatever order the mods were installed in.
    std::sort(next->begin(), next->end(), [](const Series &a, const Series &b) { return a.drivers[0].number < b.drivers[0].number; });
    size_t cars = 0;
    for (const Series &s : *next) cars += s.drivers.size();
    std::fprintf(stderr, "[mods] %zu added car series, %zu cars\n", next->size(), cars);
    g_list.store(next.get(), std::memory_order_release);
    g_lists.push_back(std::move(next));
    return true;
}

uint32_t disc_vehicle_count() { return g_disc_nv ? g_disc_nv : ee_r32(kVehicleCount); }

void apply() {
    const uint32_t vehicles = ee_r32(kVehicleTable), drivers = ee_r32(kDriverTable);
    if (!vehicles || !drivers || g_career) return;
    if (vehicles != layout::kModCarVehicles) {
        const uint32_t nv = ee_r32(kVehicleCount), nd = ee_r32(kDriverCount);
        if (!nv || !nd || list().empty()) return;
        if (nv > layout::kModCarVehicleCapacity || nd > layout::kModCarDriverCapacity) { std::fprintf(stderr, "[mods] the car tables are full\n"); return; }
        g_disc_vehicles = vehicles; g_disc_drivers = drivers; g_disc_nv = nv; g_disc_nd = nd;
        for (uint32_t i = 0; i < nv * kStride; i += 4) ee_w32(layout::kModCarVehicles + i, ee_r32(vehicles + i));
        for (uint32_t i = 0; i < nd * kStride; i += 4) ee_w32(layout::kModCarDrivers + i, ee_r32(drivers + i));
        ee_w32(kVehicleTable, layout::kModCarVehicles);
        ee_w32(kDriverTable, layout::kModCarDrivers);
    }
    uint32_t nv = g_disc_nv, nd = g_disc_nd, stats = 0;
    for (const Series &s : list()) {
        const std::string prefix = "*" + lower(s.archive_name) + "/";
        for (const Driver &d : s.drivers) {
            bool free = nv < layout::kModCarVehicleCapacity && nd < layout::kModCarDriverCapacity;
            for (uint32_t i = 0; free && i < g_disc_nv; ++i) free = ee_r32(layout::kModCarVehicles + i * kStride + 4) != d.number;
            for (uint32_t i = 0; free && i < g_disc_nd; ++i) free = ee_r32(layout::kModCarDrivers + i * kStride + 4) != d.number;
            if (!free) { std::fprintf(stderr, "[mods] no room for car %u\n", d.number); continue; }  // the game stops on a repeated number
            const uint32_t v = layout::kModCarVehicles + nv * kStride, r = layout::kModCarDrivers + nd * kStride;
            for (uint32_t i = 0; i < kStride; i += 4) { ee_w32(v + i, 0); ee_w32(r + i, 0); }
            ee_w32(v, nv);
            ee_w32(v + 4, d.number);
            put_text(v + 8, d.chassis, 32);
            put_text(v + 0x28, prefix + std::to_string(d.number) + ".tex", 16);
            ee_w32(v + 0x38, 2);
            ee_w32(v + 0x3C, d.color);
            ee_w32(v + 0x40, kClass);
            ee_w32(v + 0x48, 0x3FFFF);
            put_text(v + 0x4C, d.display_number, 8);
            ee_w32(r, nd);
            ee_w32(r + 4, d.number);
            put_text(r + 8, d.name, 64);
            ee_w32(r + 0x48, d.rank);
            ee_w32(r + 0x4C, nv);
            ++nv; ++nd;
        }
        for (const Car &c : s.cars) {
            if (stats == layout::kModCarStatsCapacity) break;
            const uint32_t at = layout::kModCarStats + stats++ * layout::kModCarStatsStride;
            ee_w32(at, at + 20);
            ee_w32(at + 4, uint32_t(c.speed)); ee_w32(at + 8, uint32_t(c.handling)); ee_w32(at + 12, uint32_t(c.durability)); ee_w32(at + 16, 0);
            put_text(at + 20, c.chassis, 12);
        }
    }
    for (; stats < layout::kModCarStatsCapacity; ++stats) ee_w32(layout::kModCarStats + stats * layout::kModCarStatsStride, 0);
    ee_w32(kVehicleCount, nv);
    ee_w32(kDriverCount, nd);
}

// Each AI car takes a driver from the series of a human (shared out when humans drive different ones). An AI next to a
// human in a disc car stays a disc car. Repeats are named by the caller, as in every field larger than its roster.
uint32_t disc_drivers() { return g_disc_nd; }
void assign_field(uint32_t description) {
    const auto humans = human_series();
    if (std::all_of(humans.begin(), humans.end(), [](const Series *s) { return !s; })) return;
    const uint32_t n = std::min(ee_r32(description + layout::setup_off(0x98C)), layout::kSetupCapacity);
    std::vector<uint32_t> taken;
    for (uint32_t i = 0; i < humans.size(); ++i) taken.push_back(ee_r32(kHumans + i * kStride + 4));
    std::map<const Series *, std::vector<uint32_t>> deck;
    uint32_t seed = ee_r32(0x003CDACC) ^ 0x9E3779B9u;
    const auto random = [&] { seed = seed * 1664525u + 1013904223u; return seed >> 8; };
    const auto shuffled = [&](const Series &s) {
        std::vector<uint32_t> v;
        for (const Driver &d : s.drivers) if (std::find(taken.begin(), taken.end(), d.number) == taken.end()) v.push_back(d.number);
        for (size_t i = v.size(); i > 1; --i) std::swap(v[i - 1], v[random() % i]);
        return v;
    };
    uint32_t turn = 0;
    for (uint32_t i = 0; i < n; ++i) {
        const uint32_t record = description + layout::kSetupRecords + i * layout::kSetupStride, now = ee_r32(record + 0x68);
        const bool human = std::find(taken.begin(), taken.end(), now) != taken.end() && ee_r32(record + 0x6C) == now;
        if (human) continue;
        const uint32_t vehicle = ee_r32(record + 0x6C);
        const bool known = [&] { for (uint32_t k = 0; k < g_disc_nd; ++k) if (ee_r32(layout::kModCarDrivers + k * kStride + 4) == now) return true; return series_of(now) != nullptr; }();
        if (!known || (vehicle != now && !series_of(vehicle))) continue;  // ghosts and cars the event itself assigns
        const Series *s = humans[turn++ % humans.size()];
        if (!s) {
            if (series_of(now)) {  // a stray pick from an added series: any disc driver with a car of their own
                for (uint32_t k = random() % g_disc_nd, tries = 0; tries < g_disc_nd; ++tries, k = (k + 1) % g_disc_nd) {
                    const uint32_t number = ee_r32(layout::kModCarDrivers + k * kStride + 4), v = ee_r32(layout::kModCarDrivers + k * kStride + 0x4C);
                    if (number > 999 || v >= g_disc_nv || ee_r32(layout::kModCarVehicles + v * kStride + 4) != number || (ee_r32(layout::kModCarVehicles + v * kStride + 0x44) & 1) || ee_r32(layout::kModCarVehicles + v * kStride + 0x40) > 2) continue;
                    ee_w32(record + 0x68, number); ee_w32(record + 0x6C, number);
                    break;
                }
            }
            continue;
        }
        auto &d = deck[s];
        if (d.empty()) d = shuffled(*s);
        if (d.empty()) {  // the pace car's only driver is the human, and that number means "the player": keep the driver, take the car
            ee_w32(record + 0x6C, s->drivers[0].number);
            continue;
        }
        ee_w32(record + 0x68, d.back());
        ee_w32(record + 0x6C, d.back());
        d.pop_back();
    }
}

int disc_row(const std::string &disc_path) {
    std::string p = lower(disc_path);
    std::replace(p.begin(), p.end(), '/', '\\');
    const auto under = [&](std::string_view dir) { return p.starts_with(dir) ? p.substr(dir.size()) : std::string(); };
    fs::path file;
    std::string key, mod;
    if (const std::string name = under("data\\car\\"); name.ends_with(".car")) {
        const Series *s = nullptr;
        if (const Car *c = car(name.substr(0, name.size() - 4), &s)) { file = c->file; key = s->package_sha256; mod = s->mod_id; }
    } else if (const std::string res = under("data\\res\\"); !res.empty()) {
        for (const Series &s : list()) if (ieq(s.archive_name, res)) { file = s.archive; key = s.package_sha256; mod = s.mod_id; }
    }
    if (file.empty()) return -1;
    const std::string name = file.filename().string();
    if (const int row = iop_stream_added_file(name, key); row >= 0) return row;
    return iop_stream_set_added_file(name, eod::mods::read_mod_file(mod, file), key);
}
}  // namespace mod_cars

// ---------------------------------------------------------------- guest hooks
extern "C" void f_0012A680(void) {  // allocates and fills the vehicle and driver tables
    mod_cars::g_career = false;     // a forced restart leaves Career without returning from it
    f_0012A680_orig();
    mod_cars::apply();
}
extern "C" void f_0012A620(void) {  // frees them
    using namespace mod_cars;
    if (g_disc_nv && ee_r32(kVehicleTable) == layout::kModCarVehicles) {
        ee_w32(kVehicleTable, g_disc_vehicles);
        ee_w32(kDriverTable, g_disc_drivers);
        g_disc_nv = g_disc_nd = 0;
    }
    f_0012A620_orig();
}
extern "C" void f_0012A700(void) { mod_cars::with_disc_field(f_0012A700_orig); }  // draws a roster for menus and Career
void mod_cars_draw_roster(void (*native)(void)) { mod_cars::with_disc_field(native); }

extern "C" void f_00112298(void) {  // all of Career, from its loading to the way back to the main menu
    using namespace mod_cars;
    g_career = true;
    with_disc_field(f_00112298_orig, false);
    g_career = false;
}

// The game's own car screens list four classes and stop on any other; split-screen still builds their lists.
extern "C" void f_002A7B10(void) { mod_cars::with_disc_field(f_002A7B10_orig, false); }
extern "C" void f_002B99C8(void) { mod_cars::with_disc_field(f_002B99C8_orig, false); }

extern "C" void f_0012C898(void) {  // stats of a chassis; stops the game on an unknown one
    using namespace mod_cars;
    const std::string chassis = guest_text(g_ee.r[4].uw[0], 32);
    if (car(chassis))
        for (uint32_t i = 0; i < layout::kModCarStatsCapacity; ++i) {
            const uint32_t at = layout::kModCarStats + i * layout::kModCarStatsStride;
            if (ee_r32(at) && ieq(guest_text(at + 20, 12), chassis)) { g_ee.r[2].ud[0] = at; return; }
        }
    f_0012C898_orig();
}
extern "C" void f_00164218(void) {  // class of a chassis
    if (mod_cars::car(mod_cars::guest_text(g_ee.r[4].uw[0], 32))) { g_ee.r[2].ud[0] = mod_cars::kClass; return; }
    port_00164218();
}
extern "C" void f_00111F10(void) {  // loads what every race shares
    f_00111F10_orig();
    mod_cars::open_shared();
}
extern "C" void f_00112A70(void) {
    f_00112A70_orig();
    mod_cars::open_shared();
}
extern "C" void f_00112948(void) {
    mod_cars::close_shared();
    f_00112948_orig();
}
extern "C" void f_00112A08(void) {
    mod_cars::close_shared();
    f_00112A08_orig();
}
