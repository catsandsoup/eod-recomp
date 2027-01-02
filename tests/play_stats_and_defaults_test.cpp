// play_stats_and_defaults_test.cpp - AC-07, AC-08, AC-05:
// - Opt-in play_stats records boot:ok, boot:iso_missing, ui:first_race_start, join:relay_fallback, join:fail_stage
// - Opt-out play_stats writes 0 bytes
// - Fresh Config (no eod.ini) defaults to analog triggers (RT=0x0200, LT=0x0100)
// - Plain-English join_reason mapping for stopped / no answer / not found
#include "core/config.h"
#include "play_stats.h"

#include <cstdio>
#include <filesystem>
#include <string>

static int g_pass = 0, g_fail = 0;
#define CHECK(cond) do { \
    if (cond) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        ++g_fail; \
    } \
} while (0)

int main() {
    namespace fs = std::filesystem;
    const fs::path tmp = fs::temp_directory_path() / "eod_play_stats_defaults_test";
    std::error_code ec;
    fs::remove_all(tmp, ec);
    fs::create_directories(tmp, ec);

    // AC-07: Opt-in funnel keys accepted and persisted
    {
        CHECK(play_stats::good_key("boot:ok"));
        CHECK(play_stats::good_key("boot:iso_missing"));
        CHECK(play_stats::good_key("ui:first_race_start"));
        CHECK(play_stats::good_key("join:relay_fallback"));
        CHECK(play_stats::good_key("join:fail_stage"));

        const std::string stats_file = (tmp / "stats_on.json").string();
        play_stats::Book book;
        book.open(stats_file, true);
        book.add("2027-01-02", "boot:ok", 1);
        book.add("2027-01-02", "boot:iso_missing", 1);
        book.add("2027-01-02", "ui:first_race_start", 1);
        book.add("2027-01-02", "join:relay_fallback", 2);
        book.add("2027-01-02", "join:fail_stage", 1);
        book.save();
        CHECK(fs::exists(stats_file));
        CHECK(fs::file_size(stats_file) > 0);
        const std::string payload = book.next("2027-01-03");
        CHECK(payload.find("\"boot:ok\":1") != std::string::npos);
        CHECK(payload.find("\"boot:iso_missing\":1") != std::string::npos);
        CHECK(payload.find("\"ui:first_race_start\":1") != std::string::npos);
        CHECK(payload.find("\"join:relay_fallback\":2") != std::string::npos);
        CHECK(payload.find("\"join:fail_stage\":1") != std::string::npos);
    }

    // AC-07: Opt-out records 0 bytes
    {
        const std::string stats_file = (tmp / "stats_off.json").string();
        play_stats::Book book;
        book.open(stats_file, false);
        book.add("2027-01-02", "boot:ok", 1);
        book.add("2027-01-02", "ui:first_race_start", 1);
        book.add("2027-01-02", "join:relay_fallback", 1);
        book.add("2027-01-02", "join:fail_stage", 1);
        book.save();
        CHECK(!fs::exists(stats_file));
        CHECK(book.next("2027-01-03").empty());
    }

    // AC-08: Fresh profile (no eod.ini) defaults to analog triggers RT (0x0200) / LT (0x0100)
    {
        g_config = Config{};
        const std::string missing_ini = (tmp / "nonexistent_eod.ini").string();
        config_load(missing_ini);
        CHECK(g_config.drive_pad[0] == 0x0200); // Gas = RT (R2)
        CHECK(g_config.drive_pad[1] == 0x0100); // Brake = LT (L2)
    }

    // AC-05: Plain-English join failure reasons
    {
        CHECK(play_stats::join_reason("Room not found. Check the code or ask your friend to host.") == "not found");
        CHECK(play_stats::join_reason("The room did not respond. Check your connection and try again.") == "no answer");
        CHECK(play_stats::join_reason("Could not reach the host. Check the address and that both of you are on the same network.") == "no answer");
    }

    fs::remove_all(tmp, ec);
    std::printf("[play_stats_and_defaults_test] passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
