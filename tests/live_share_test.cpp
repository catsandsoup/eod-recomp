// The host's track edits reach every guest: in order, complete, over a bad line, and also for somebody who comes late.
#include "../src/live_share.h"
#include "../src/live_edit.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <random>

using Json = nlohmann::json;
using namespace eod::live_share;

static std::vector<Json> g_made;
namespace eod::live_edit {
void prepare(const Json &) {}
bool handle(const std::string &cmd, const Json &req, Json &reply) {
    g_made.push_back(req);
    reply = {{"ok", cmd != "entity.delete"}, {"error", cmd == "entity.delete" ? "The game does not have it" : ""}};
    return true;
}
}

static int g_failed = 0;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); ++g_failed; } } while (0)

static Json move(int id, float x) { return {{"cmd", "entity.transform"}, {"entity_id", id}, {"transform", {x}}, {"id", 77}}; }

// Runs both ends until the guest has everything. Returns the milliseconds it took.
static int carry(const Journal &host, Sender &sender, Receiver &guest, double loss, unsigned seed) {
    std::mt19937 random(seed);
    const auto lost = [&] { return std::uniform_real_distribution<>(0, 1)(random) < loss; };
    std::uint64_t now = 1000000, acked = 0;
    for (int ms = 0; ms < 120000; ms += 16, now += 16000) {
        bool news = false;
        for (const auto &p : sender.next(host, now, 6)) if (!lost()) news |= guest.take(p);
        if ((news || now - acked >= 500000) && !lost()) {
            acked = now;
            sender.wants(guest.want_seq(), guest.want_offset(), guest.applied(), guest.refused(), now);
        }
        guest.apply(100);
        if (guest.applied() == host.last() && sender.applied() == host.last()) return ms;
    }
    return -1;
}

int main() {
    const auto file = std::filesystem::temp_directory_path() / ("live_share_test_" + std::to_string(std::rand()) + ".model");
    { std::ofstream out(file, std::ios::binary); for (int i = 0; i < 50000; ++i) out.put(char(i * 7)); }
    Journal host;
    CHECK(!host.add({{"cmd", "world.raycast"}}) && !host.add({{"cmd", "model.load"}, {"path", "/nowhere"}}) && host.last() == 0);
    CHECK(host.add({{"cmd", "model.load"}, {"asset_key", "custom/a"}, {"path", file.string()}}));
    CHECK(host.add({{"cmd", "entity.spawn"}, {"entity", {{"id", 1}}}}));
    CHECK(host.add({{"cmd", "scene.resync"}, {"environment", "AFTON"}, {"entities", Json::array()}}));
    CHECK(host.size() == 2);                             // the resync replaces the object, not the model
    CHECK(host.add({{"cmd", "terrain.new"}, {"n", 512}, {"extent", 2048}}));
    for (int i = 0; i < 300; ++i) CHECK(host.add(move(5, float(i))));
    CHECK(host.size() == 4);                             // a drag is where it ended
    const Json patch = {{"x", 1}, {"z", 2}, {"w", 4}, {"h", 4}, {"heights", 1.5}}, paint = {{"x", 1}, {"z", 2}, {"w", 4}, {"h", 4}, {"surface", 3}};
    CHECK(host.add({{"cmd", "terrain.patch"}, {"patches", {patch}}}) && host.add({{"cmd", "terrain.patch"}, {"patches", {paint}}}));
    CHECK(host.size() == 6);                             // paint does not replace the shape of the same ground
    CHECK(host.add({{"cmd", "entity.delete"}, {"entity_id", 9}}));

    for (const double loss : {0.0, 0.3}) {
        g_made.clear();
        Sender sender;
        Receiver guest;
        CHECK(sender.next(host, 1, 6).empty() && !sender.heard());      // an old game never asks, so nothing is sent
        const int ms = carry(host, sender, guest, loss, 7);
        std::printf("loss %.0f %%: %d ms for %zu bytes\n", loss * 100, ms, host.bytes());
        CHECK(ms >= 0 && ms < (loss > 0 ? 60000 : 1500) && sender.heard());
        CHECK(g_made.size() == host.size() && guest.refused() == 1 && sender.refused() == 1 && guest.problem() == "The game does not have it");
        CHECK(g_made[0]["cmd"] == "model.load" && !g_made[0].contains("path") && g_made[0]["file"].get_binary().size() == 50000 && g_made[0]["file"].get_binary()[9] == 63);
        CHECK(g_made[1]["cmd"] == "scene.resync" && g_made[3]["transform"][0] == 299.f && !g_made[3].contains("id"));
        // Edits while everybody drives.
        Journal more = host;
        g_made.clear();
        more.add(move(5, 1000));
        more.add({{"cmd", "chaos.clean"}});
        CHECK(carry(more, sender, guest, loss, 8) >= 0);
        CHECK(g_made.size() == 2 && g_made[0]["transform"][0] == 1000.f && g_made[1]["cmd"] == "chaos.clean");
        g_made.clear();
        guest.leave();
        CHECK(g_made.size() == 3 && guest.want_seq() == 1);             // the guest's own next race is untouched
        guest.leave();
        CHECK(g_made.size() == 3);
    }

    // An entry that disappears half way through is skipped, not waited for.
    {
        Journal j;
        j.add({{"cmd", "group.set"}, {"group", "a"}, {"items", std::string(5000, 'x')}});
        Sender sender; Receiver guest;
        sender.wants(1, 0, 0, 0, 1);
        const auto first = sender.next(j, 10, 2);
        CHECK(first.size() == 2);
        for (const auto &p : first) guest.take(p);
        j.add({{"cmd", "group.set"}, {"group", "a"}, {"items", Json::array()}});
        CHECK(carry(j, sender, guest, 0, 1) >= 0);
    }

    // What a hostile host may not do.
    CHECK(Journal::decode(Json::to_cbor(Json{{"cmd", "model.load"}, {"asset_key", "a"}, {"path", "/etc/passwd"}})).is_null());
    CHECK(Journal::decode(Json::to_cbor(Json{{"cmd", "terrain.load"}, {"path", "/etc/passwd"}})).is_null());
    CHECK(Journal::decode(Json::to_cbor(Json{{"cmd", "sys.quit"}})).is_null());
    CHECK(Journal::decode({1, 2, 3}).is_null() && Journal::decode({}).is_null());
    Receiver guest;
    const std::uint8_t junk[4] = {9, 9, 9, 9};
    CHECK(!guest.take({1, 0, 0xFFFFFFFFu, 0, 1, junk, 4}) && !guest.take({1, 0, 4, 2, 1, junk, 4}) && !guest.take({5, 3, 4, 0, 5, junk, 4}));
    CHECK(guest.take({1, 0, 4, 0, 1, junk, 4}));
    guest.apply(100);
    CHECK(guest.applied() == 1 && guest.refused() == 1);
    std::filesystem::remove(file);
    std::puts(g_failed ? "FAILED" : "live_share_test passed");
    return g_failed != 0;
}
