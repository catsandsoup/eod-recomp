// play_stats.cpp - see play_stats.h. The file, the row that leaves, and the fixed words in it.
#include "play_stats.h"

#include "../runtime/core/host_file.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <random>
#include <vector>

namespace play_stats {
namespace {
using Json = nlohmann::json;
namespace fs = std::filesystem;

bool sign(char c) { return std::isalnum((unsigned char)c) || (c && std::string_view(" .,'&+/()#!-_").find(c) != std::string_view::npos); }
std::string random_id() {
    std::random_device rd;
    std::string s;
    for (int i = 0; i < 4; ++i) { char b[9]; std::snprintf(b, sizeof b, "%08x", unsigned(rd())); s += b; }
    return s;
}
bool is_id(const std::string &s) { return s.size() == 32 && s.find_first_not_of("0123456789abcdef") == s.npos; }
bool is_day(const std::string &s) { return s.size() == 10 && s[4] == '-' && s[7] == '-' && s.find_first_not_of("0123456789-") == s.npos; }
long long day_number(const std::string &d) {  // days in the civil calendar
    int y = std::stoi(d.substr(0, 4));
    const int m = std::stoi(d.substr(5, 2)), k = std::stoi(d.substr(8, 2));
    y -= m <= 2;
    return 365ll * y + y / 4 - y / 100 + y / 400 + (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + k;
}
Counts counts_of(const Json &j) {
    Counts out;
    if (j.is_object()) for (const auto &[k, v] : j.items()) if (v.is_number_integer() && good_key(k) && out.size() < size_t(Book::kMostKeys)) out[k] = v.get<long long>();
    return out;
}
std::string below(int v, const std::vector<int> &edges) {  // the lower edge of the class: "60" is 60 to the next edge
    int at = 0;
    for (const int e : edges) if (v >= e) at = e;
    return std::to_string(at);
}
}  // namespace

bool good_key(std::string_view key) {
    const size_t at = key.find(':');
    const std::string_view kind = key.substr(0, at), what = at == key.npos ? "x" : key.substr(at + 1);
    if (kind.empty() || kind.size() > 8 || what.empty() || what.size() > 32) return false;
    for (const char c : kind) if (c < 'a' || c > 'z') return false;
    for (const char c : what) if (!sign(c)) return false;
    return true;
}
std::string plain(std::string_view text, size_t most) {
    std::string out;
    for (const char c : text) if (sign(c) && out.size() < most) out += c;
    while (!out.empty() && out.back() == ' ') out.pop_back();
    return out;
}
std::string gpu_name(const std::string &text) { return plain(text.substr(0, text.find('|')), 48); }
std::string pad_kind(const std::string &device) {
    std::string d;
    for (const char c : device) d += char(std::tolower((unsigned char)c));
    const auto has = [&](const char *w) { return d.find(w) != d.npos; };
    if (d.empty() || d == "none" || has("keyboard")) return "keyboard";
    if (has("xbox") || has("xinput") || has("360")) return "xbox";
    if (has("dualsense") || has("dualshock") || has("playstation") || has("ps4") || has("ps5") || has("ps3")) return "playstation";
    if (has("switch") || has("nintendo") || has("joy-con")) return "nintendo";
    return "other";
}
std::string screen_class(int w, int h) {
    if (w <= 0 || h <= 0) return "unknown";
    const std::string tall = h < 800 ? "720p" : h < 1000 ? "900p" : h < 1260 ? "1080p" : h < 1700 ? "1440p" : h < 2400 ? "4K" : "5K";
    return tall + (w * 9 > h * 18 ? " wide" : "");
}
std::string ping_class(int ms) { return below(ms, {50, 100, 150, 250}); }
std::string fps_class(int fps) { return below(fps, {30, 45, 58, 90, 118, 180}); }
std::string cars_class(int cars) { return cars <= 8 ? "1-8" : cars <= 16 ? "9-16" : cars <= 32 ? "17-32" : cars <= 64 ? "33-64" : "65-128"; }

// The messages of src/netplay_session.cpp can hold a version, a map or a player's own words; only the cause leaves.
std::string join_reason(const std::string &error) {
    static constexpr std::pair<const char *, const char *> kCauses[] = {
        {"different game version", "version"}, {"older lobby", "version"}, {"password", "password"}, {"friends only", "friends only"},
        {"event is running", "race running"}, {"is full", "full"}, {"has locked", "full"}, {"oom not found", "not found"}, {"obby not found", "not found"}, {"not hosting", "not found"},
        {"connect directly", "network"}, {"reach the internet", "no internet"}, {"service unavailable", "no answer"},
        {"did not respond", "no answer"}, {"did not arrive", "no answer"}, {"not reach the host", "no answer"}, {"ost connection", "lost"},
        {"closed the game", "host left"}, {"network port", "port in use"}, {"Garage Code", "typing"}, {"address does not", "typing"},
        {"ownload", "mods"}, {"mod ", "mods"}, {" map", "mods"}, {"content", "game files"}, {"disc", "game files"}, {"compatib", "game files"}};
    for (const auto &[words, cause] : kCauses) if (error.find(words) != error.npos) return cause;
    return "other";
}

void Book::open(const std::string &file, bool on) {
    file_ = file;
    on_ = on;
    days_.clear();
    id_.clear();
    asked_.clear();
    changed_ = false;
    std::error_code ec;
    if (!on) { fs::remove(host_path(file), ec); return; }
    std::ifstream in(host_path(file), std::ios::binary);
    const Json j = Json::parse(in, nullptr, false);
    if (j.is_object()) {
        if (const auto it = j.find("id"); it != j.end() && it->is_string()) id_ = *it;
        if (const auto it = j.find("days"); it != j.end() && it->is_object()) for (const auto &[day, d] : it->items()) {
            if (!is_day(day) || !d.is_object()) continue;
            Day &to = days_[day];
            to.n = counts_of(d.value("n", Json()));
            to.state = counts_of(d.value("state", Json()));
            if (const auto p = d.find("part"); p != d.end() && p->is_number_integer()) to.part = *p;
            if (const auto s = d.find("send"); s != d.end() && s->is_string()) to.send = *s;
        }
    }
    if (!is_id(id_)) { id_ = random_id(); days_.clear(); changed_ = true; }
}
void Book::add(const std::string &day, const std::string &key, long long n) {
    if (!on_ || n <= 0 || !is_day(day) || !good_key(key)) return;
    Counts &c = days_[day].n;
    if (c.size() >= size_t(kMostKeys) && !c.count(key)) return;
    c[key] += n;
    changed_ = true;
}
void Book::state(const std::string &day, const Counts &now) {
    if (!on_ || !is_day(day)) return;
    Counts kept;
    for (const auto &[k, n] : now) if (good_key(k) && kept.size() < size_t(kMostKeys)) kept[k] = n;
    Counts &to = days_[day].state;
    if (to != kept) { to = std::move(kept); changed_ = true; }
}
std::string Book::next(const std::string &today) {
    if (!on_) return {};
    std::erase_if(days_, [&](const auto &d) { return day_number(today) - day_number(d.first) > kKeepDays || (d.first < today && d.second.send.empty() && d.second.n.empty()); });
    for (auto &[day, d] : days_) {
        if (d.send.empty()) {
            if (d.n.empty() || d.part >= kPartsPerDay + (day < today)) continue;
            Json row = {{"v", 1}, {"id", id_}, {"day", day}, {"part", ++d.part}, {"n", d.n}, {"state", d.state}};
            for (const char *k : {"version", "os", "gpu", "screen", "lang", "pad"}) { const auto it = facts_.find(k); row[k] = plain(it == facts_.end() ? "" : it->second, 48); }
            d.send = row.dump();
            d.n.clear();
            changed_ = true;
        }
        asked_ = day;
        return d.send;
    }
    return {};
}
void Book::answered(bool forget) {
    if (const auto it = days_.find(asked_); forget && it != days_.end()) { it->second.send.clear(); changed_ = true; }
    asked_.clear();
}
void Book::save() {
    if (!on_ || !changed_ || file_.empty()) return;
    Json days = Json::object();
    for (const auto &[day, d] : days_) days[day] = {{"n", d.n}, {"state", d.state}, {"part", d.part}, {"send", d.send}};
    const fs::path to = host_path(file_), part = host_path(file_ + ".part");
    {
        std::ofstream out(part, std::ios::binary | std::ios::trunc);
        out << Json{{"id", id_}, {"days", days}}.dump();
        if (!out) return;
    }
    std::error_code ec;
    fs::rename(part, to, ec);
    if (ec) fs::remove(part, ec); else changed_ = false;
}

}  // namespace play_stats
