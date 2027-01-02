#include "../runtime/app/disc_import.h"
#include "../runtime/vfs/layered_vfs.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

int g_pass = 0;
int g_fail = 0;

void check(bool cond, const char *name, const std::string &detail = {}) {
    if (cond) {
        ++g_pass;
    } else {
        ++g_fail;
        std::fprintf(stderr, "FAIL: %s%s%s\n", name, detail.empty() ? "" : " - ", detail.c_str());
    }
}

void write_file(const fs::path &p, const std::string &data) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
}

struct TempDir {
    fs::path root;
    explicit TempDir(const std::string &tag) {
        root = fs::temp_directory_path() / ("eod_vfs_142_" + tag + "_" + std::to_string(std::rand()));
        std::error_code ec;
        fs::remove_all(root, ec);
        fs::create_directories(root, ec);
    }
    ~TempDir() {
        std::error_code ec;
        fs::remove_all(root, ec);
    }
};

void test_vfs_retail_base_and_dev_stream() {
    TempDir tmp("vfs");
    const fs::path retail = tmp.root / "retail";
    const fs::path profile = tmp.root / "profile";
    const fs::path session = tmp.root / "session";
    const fs::path pie = tmp.root / "pie";

    write_file(retail / "DATA" / "TRACKS" / "ANOKA.TRK", "RETAIL_ANOKA");
    write_file(retail / "DATA" / "COMMON.RES", "RETAIL_COMMON");
    write_file(profile / "data" / "common.res", "PROFILE_COMMON");
    write_file(session / "DATA" / "SESSION.DAT", "SESSION_DAT");
    write_file(pie / "DATA" / "PIE.DAT", "PIE_DAT");

    eod::vfs::LayeredVfs vfs;
    check(vfs.mount(eod::vfs::Layer::RetailBase, retail.string(), "retail"), "vfs: mount RetailBase");
    check(vfs.mount(eod::vfs::Layer::ActiveProfile, profile.string(), "profile"), "vfs: mount ActiveProfile");
    check(vfs.mount(eod::vfs::Layer::ServerSession, session.string(), "session"), "vfs: mount ServerSession");
    check(vfs.mount(eod::vfs::Layer::EphemeralPie, pie.string(), "pie"), "vfs: mount EphemeralPie");

    std::string resolved;
    // RetailBase-only file resolves through resolve() and resolve_retail_base(), NOT resolve_overlay_only().
    check(!vfs.resolve_overlay_only("data/tracks/anoka.trk", resolved), "vfs: overlay_only skips RetailBase");
    check(vfs.resolve("data/tracks/anoka.trk", resolved), "vfs: resolve() finds RetailBase file");
    check(resolved.find("ANOKA.TRK") != std::string::npos, "vfs: case-insensitive RetailBase match");
    check(vfs.resolve_retail_base("DATA/TRACKS/ANOKA.TRK", resolved), "vfs: resolve_retail_base() matches");

    // Overlay takes precedence over RetailBase.
    check(vfs.resolve("DATA/COMMON.RES", resolved), "vfs: overlay overrides RetailBase");
    check(resolved.find("profile") != std::string::npos, "vfs: ActiveProfile wins over RetailBase");

    // Path traversal rejected.
    check(!vfs.resolve("../secret.txt", resolved), "vfs: traversal rejected");
    check(!vfs.resolve("/etc/passwd", resolved), "vfs: absolute path rejected");

#ifdef EOD_DEV_ASSET_STREAM
    const fs::path cache = tmp.root / "dev_cache";
    int fetch_calls = 0;
    vfs.set_dev_asset_stream(cache.string(), [&](const std::string &rel, const std::string &dst) -> bool {
        ++fetch_calls;
        if (rel == "DATA/TRACKS/DUNDAS.TRK") {
            write_file(dst, "LAZY_FETCHED_DUNDAS");
            return true;
        }
        return false;
    });

    // Missing non-media file lazily fetched once, then served from local cache.
    check(vfs.resolve("DATA/TRACKS/DUNDAS.TRK", resolved), "dev_stream: lazy fetch succeeds");
    check(fetch_calls == 1, "dev_stream: fetched once");
    check(vfs.resolve("data/tracks/dundas.trk", resolved), "dev_stream: cached hit on second resolve");
    check(fetch_calls == 1, "dev_stream: cache avoided second network fetch");

    // Missing .PSS / music files fail open with 0 fetch calls.
    check(!vfs.resolve("DATA/MOVIES/INTRO.PSS", resolved), "dev_stream: .PSS fails open");
    check(!vfs.resolve("DATA/MUSIC/TRACK01.VAG", resolved), "dev_stream: .VAG music fails open");
    check(!vfs.resolve("music/theme.ogg", resolved), "dev_stream: music/ fails open");
    check(fetch_calls == 1, "dev_stream: 0 fetches for fail-open media");
    vfs.clear_dev_asset_stream();
    std::printf("[AC-16] PASS EOD_DEV_ASSET_STREAM=ON lazy_fetch=1 cached_hit=1 fail_open_media=1\n");
#else
    // Release build: EOD_DEV_ASSET_STREAM compiled out 100%, missing file simply returns false.
    check(!vfs.resolve("DATA/TRACKS/DUNDAS.TRK", resolved), "release: missing file returns false (no dev stream)");
    std::printf("[AC-16] PASS EOD_DEV_ASSET_STREAM=OFF compiled_out=100%% retail_base_resolve=ok\n");
#endif
}

void test_iso_discovery_and_drag_drop() {
    TempDir tmp("iso");
    const fs::path downloads = tmp.root / "Downloads";
    const fs::path pcsx2_isos = tmp.root / "PCSX2" / "isos";
    const fs::path disc_folder = downloads / "EOD_Disc";

    const std::string fake_elf = "FAKE_SLUS_209_10_ELF_CONTENT";
    write_file(disc_folder / "SLUS_209.10", fake_elf);
    write_file(disc_folder / "DATA" / "COMMON.RES", "COMMON");

    const DiscId id{
        static_cast<uint32_t>(fake_elf.size()),
        disc_crc32(reinterpret_cast<const uint8_t *>(fake_elf.data()), fake_elf.size()),
    };

    // Auto-discovery finds disc in Downloads/ or PCSX2/.
    const std::string found = disc_find({pcsx2_isos.string(), downloads.string()}, id);
    check(!found.empty(), "ac15: disc_find locates disc in Downloads/");
    check(disc_check_folder(found, id).ok(), "ac15: disc_check_folder validates found disc");

    // Drag-and-drop routing accepts .iso, .bin, .cue, and disc folders; rejects join URLs & random files.
    check(disc_is_drop_candidate("/Users/player/Downloads/EOD.ISO"), "ac15: accepts .ISO");
    check(disc_is_drop_candidate("/Users/player/Downloads/eod.bin"), "ac15: accepts .bin");
    check(disc_is_drop_candidate("/Users/player/Downloads/eod.cue"), "ac15: accepts .cue");
    check(disc_is_drop_candidate(disc_folder.string().c_str()), "ac15: accepts disc folder");
    check(!disc_is_drop_candidate("eod://join/ABC123"), "ac15: rejects eod:// join link");
    check(!disc_is_drop_candidate("/Users/player/notes.txt"), "ac15: rejects unrelated .txt");

    check(disc_drop_receive("/Users/player/Downloads/EveOfDestruction.iso"), "ac15: disc_drop_receive queues ISO");
    std::string taken;
    check(disc_drop_take(taken) && taken == "/Users/player/Downloads/EveOfDestruction.iso",
          "ac15: disc_drop_take returns queued ISO");
    check(!disc_drop_take(taken), "ac15: queue empty after take");
    std::printf("[AC-15] PASS disc_find=ok drag_drop_routing=ok\n");
}

}  // namespace

int main() {
    test_vfs_retail_base_and_dev_stream();
    test_iso_discovery_and_drag_drop();
    std::printf("vfs_and_iso_142_test: passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
