#include "../src/netplay_mod_stream.h"
#include "../src/mutator_presets.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

void require(bool ok, const char *why) {
    if (!ok) {
        std::fprintf(stderr, "[netplay_mod_stream_test] FAIL: %s\n", why);
        throw std::runtime_error(why);
    }
}

void write_bytes(const fs::path &p, const std::vector<uint8_t> &bytes) {
    fs::create_directories(p.parent_path());
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    require(bool(out), "open write_bytes");
    out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    out.close();
    require(bool(out), "close write_bytes");
}

void write_text(const fs::path &p, const std::string &text) {
    write_bytes(p, std::vector<uint8_t>(text.begin(), text.end()));
}

std::vector<uint8_t> read_bytes(const fs::path &p) {
    std::ifstream in(p, std::ios::binary | std::ios::ate);
    require(bool(in), "open read_bytes");
    const auto sz = in.tellg();
    std::vector<uint8_t> out(static_cast<size_t>(sz));
    in.seekg(0);
    require(bool(in.read(reinterpret_cast<char *>(out.data()), sz)), "read_bytes");
    return out;
}

void put_le32(std::vector<uint8_t> &buf, size_t off, uint32_t v) {
    buf[off + 0] = uint8_t(v & 0xFFu);
    buf[off + 1] = uint8_t((v >> 8) & 0xFFu);
    buf[off + 2] = uint8_t((v >> 16) & 0xFFu);
    buf[off + 3] = uint8_t((v >> 24) & 0xFFu);
}

// Build a minimal valid Version 6 0TSR .car archive with distinct payload tag.
std::vector<uint8_t> make_fake_car_0tsr(const std::string &tag_payload) {
    // Layout: 0x28 header + 0x44 directory entry + payload
    const uint32_t header_sz = 0x28;
    const uint32_t dir_off = header_sz;
    const uint32_t entry_sz = 0x44;
    const uint32_t payload_off_rel = entry_sz; // relative to directory per arcade_mod_badges.cpp
    const uint32_t payload_sz = static_cast<uint32_t>(tag_payload.size());
    std::vector<uint8_t> out(dir_off + entry_sz + payload_sz, 0);
    std::memcpy(out.data(), "0TSR", 4);
    put_le32(out, 8, 6);        // version 6
    put_le32(out, 20, dir_off); // directory offset
    put_le32(out, 24, 1);       // 1 member

    const char *member_name = "physics.val";
    std::memcpy(out.data() + dir_off, member_name, std::strlen(member_name));
    put_le32(out, dir_off + 32, 1);               // type
    put_le32(out, dir_off + 36, 1);               // version
    put_le32(out, dir_off + 40, payload_sz);      // size
    put_le32(out, dir_off + 44, payload_off_rel); // offset relative to directory
    std::memcpy(out.data() + dir_off + entry_sz, tag_payload.data(), payload_sz);
    return out;
}

// Build a minimal valid USTAR .eodmap archive containing manifest.json + padding.
std::vector<uint8_t> make_fake_eodmap(const std::string &title, const std::string &extra_pad) {
    const std::string manifest = "{\"version\":1,\"title\":\"" + title + "\",\"base_arena\":\"AFTON\"}";
    const size_t data_padded = ((manifest.size() + 511) / 512) * 512;
    std::vector<uint8_t> tar(512 + data_padded + 1024 + extra_pad.size(), 0);
    const char *name = "manifest.json";
    std::memcpy(tar.data(), name, std::strlen(name));
    std::snprintf(reinterpret_cast<char *>(tar.data() + 100), 8, "%07o", 0644);
    std::snprintf(reinterpret_cast<char *>(tar.data() + 108), 8, "%07o", 0);
    std::snprintf(reinterpret_cast<char *>(tar.data() + 116), 8, "%07o", 0);
    std::snprintf(reinterpret_cast<char *>(tar.data() + 124), 12, "%011o", static_cast<unsigned>(manifest.size()));
    std::snprintf(reinterpret_cast<char *>(tar.data() + 136), 12, "%011o", 0);
    std::memset(tar.data() + 148, ' ', 8);
    tar[156] = '0';
    std::memcpy(tar.data() + 257, "ustar", 5);
    tar[262] = ' ';
    size_t sum = 0;
    for (size_t i = 0; i < 512; ++i) sum += tar[i];
    std::snprintf(reinterpret_cast<char *>(tar.data() + 148), 7, "%06o", static_cast<unsigned>(sum));
    tar[155] = ' ';
    std::memcpy(tar.data() + 512, manifest.data(), manifest.size());
    if (!extra_pad.empty()) {
        std::memcpy(tar.data() + 512 + data_padded + 1024, extra_pad.data(), extra_pad.size());
    }
    return tar;
}

void test_fr_lob_1_join_compat() {
    using namespace netplay;
    const auto same_ver_diff_mods = evaluate_join_compatibility(kProtocol, kProtocol, "aaaaaaaaaaaaaaaa", "bbbbbbbbbbbbbbbb");
    require(same_ver_diff_mods.protocol_ok, "FR-LOB-1: matching protocol allowed even when local mods differ");
    require(same_ver_diff_mods.local_mods_differ, "FR-LOB-1: differing local offline mods flagged as non-blocking");

    const auto same_ver_same_mods = evaluate_join_compatibility(kProtocol, kProtocol, "aaaaaaaaaaaaaaaa", "aaaaaaaaaaaaaaaa");
    require(same_ver_same_mods.protocol_ok && !same_ver_same_mods.local_mods_differ, "matching hash has no diff");

    const auto diff_proto = evaluate_join_compatibility(kProtocol, kProtocol - 1, "aaaaaaaaaaaaaaaa", "aaaaaaaaaaaaaaaa");
    require(!diff_proto.protocol_ok, "version mismatch still blocked");
}

void test_wire_roundtrip_and_fuzz(const netplay::mod_stream::SessionManifest &manifest) {
    using namespace netplay;
    using namespace netplay::mod_stream;

    Writer w;
    put_manifest(w, manifest);
    Reader r(w.b.data(), w.b.size());
    SessionManifest decoded;
    require(get_manifest(r, decoded) && r.p == r.e, "manifest wire round-trip");
    require(decoded.manifest_hash == manifest.manifest_hash && decoded.items.size() == manifest.items.size(),
            "manifest contents preserved");

    // Truncated manifest rejected cleanly (RT-21)
    Reader bad(w.b.data(), w.b.size() - 5);
    SessionManifest bad_out;
    require(!get_manifest(bad, bad_out), "truncated manifest rejected");

    // Request/status/skip round-trip
    Writer rw;
    put_mod_request(rw, manifest.items[0].hash, 32, 0x05u);
    Reader rr(rw.b.data(), rw.b.size());
    std::string h; uint32_t f = 0, m = 0;
    require(get_mod_request(rr, h, f, m) && h == manifest.items[0].hash && f == 32 && m == 5,
            "mod request round-trip");

    Writer sw;
    put_mod_status(sw, manifest.manifest_hash, manifest.items[0].hash, 75, 1500, 2000, false, "");
    Reader sr(sw.b.data(), sw.b.size());
    std::string vh, ah, err; uint8_t pct = 0; uint32_t rx = 0, tot = 0; bool failed = true;
    require(get_mod_status(sr, vh, ah, pct, rx, tot, failed, err) &&
            vh == manifest.manifest_hash && pct == 75 && !failed, "mod status round-trip");

    Writer kw;
    put_mod_skip(kw, true, "Skipped by host");
    Reader kr(kw.b.data(), kw.b.size());
    bool skipped = false; std::string reason;
    require(get_mod_skip(kr, skipped, reason) && skipped && reason == "Skipped by host", "mod skip round-trip");
}

void test_stream_download_and_keep_clash_safe(const fs::path &root) {
    using namespace netplay::mod_stream;
    const fs::path host_mods_dir = root / "host_mods";
    const fs::path guest_mods_dir = root / "guest_mods";

    const auto host_map = make_fake_eodmap("Sky Bowl", std::string(40000, 'M')); // exercises multi-window streaming
    const auto host_car = make_fake_car_0tsr("host_ratrod_physics_v2");
    const fs::path host_map_path = host_mods_dir / "maps" / "sky_bowl.eodmap";
    const fs::path host_car_path = host_mods_dir / "cars" / "ratrod.car";
    write_bytes(host_map_path, host_map);
    write_bytes(host_car_path, host_car);

    mutator::GametypeConfig host_preset = mutator::make_infection_preset();
    host_preset.id = "custom_infected";
    host_preset.name = "Custom Infected";
    host_preset.base_traits.gravity_scale = 0.65f;

    // Pre-populate guest library with DIFFERENT local mods of the EXACT SAME filenames (RT-3)!
    const auto local_guest_map = make_fake_eodmap("Guest Local Map", "guest_local_map_bytes");
    const auto local_guest_car = make_fake_car_0tsr("guest_local_ratrod_do_not_overwrite");
    mutator::GametypeConfig local_guest_preset = mutator::make_tips_tag_preset();
    local_guest_preset.id = "custom_infected";
    local_guest_preset.name = "Guest Personal Mode";
    const std::string local_guest_preset_json = mutator::serialize_gametype_json(local_guest_preset);

    const fs::path guest_existing_map = guest_mods_dir / "maps" / "sky_bowl.eodmap";
    const fs::path guest_existing_car = guest_mods_dir / "cars" / "ratrod.car";
    const fs::path guest_existing_gt = guest_mods_dir / "gametypes" / "custom_infected.json";
    write_bytes(guest_existing_map, local_guest_map);
    write_bytes(guest_existing_car, local_guest_car);
    write_text(guest_existing_gt, local_guest_preset_json);

    HostModStreamer host;
    host.set_source_name("AliceHost");
    std::string err;
    require(host.set_active_session(host_mods_dir, host_map_path, {host_car_path}, host_preset, "2.1", err),
            "host builds multi-kind session manifest");
    require(host.manifest().items.size() == 3, "manifest has map + car + preset");

    test_wire_roundtrip_and_fuzz(host.manifest());

    uint64_t t = 1000000;
    host.ensure_peer(1, "Bob", t);
    host.ensure_peer(2, "Charlie", t);
    require(!host.all_peers_ready_for_start(), "host waits before guests finish");

    GuestModStreamer guest;
    require(guest.apply_manifest(guest_mods_dir, host.manifest(), t, err), "guest applies manifest");
    require(!guest.ready(), "guest needs to download missing host mods");

    // Stream all 3 items using the sliding window poll/accept loop.
    int steps = 0;
    while (!guest.ready() && !guest.failed() && steps < 500) {
        t += 160000;
        guest.poll(
            t,
            [&](const std::string &hash, uint32_t first, uint32_t missing) {
                for (uint32_t i = 0; i < netplay::maps::window_chunks; ++i) {
                    if (!(missing & (1u << i))) continue;
                    std::vector<uint8_t> chunk;
                    if (host.read_chunk(hash, first + i, chunk)) {
                        guest.accept_chunk(hash, first + i, chunk.data(), chunk.size(), t,
                            [&](const std::string &vh, const std::string &ah, uint8_t pct,
                                uint32_t rx, uint32_t total, bool failed, const std::string &serr) {
                                host.on_peer_status(1, vh, ah, pct, rx, total, failed, serr, t);
                            });
                        host.on_peer_chunk_served(1, t);
                    }
                }
            },
            [&](const std::string &vh, const std::string &ah, uint8_t pct,
                uint32_t rx, uint32_t total, bool failed, const std::string &serr) {
                host.on_peer_status(1, vh, ah, pct, rx, total, failed, serr, t);
            });
        ++steps;
    }
    if (!guest.ready() || guest.failed()) {
        std::fprintf(stderr, "guest failed=%d ready=%d steps=%d err='%s'\n",
                     guest.failed(), guest.ready(), steps, guest.last_error().c_str());
    }
    require(guest.ready() && !guest.failed(), "guest completed multi-kind download cleanly");
    require(guest.persisted_assets().size() == 3, "guest persisted all 3 assets");
    require(guest.active_preset().has_value() && guest.active_preset()->base_traits.gravity_scale == 0.65f,
            "guest holds exact host preset in active session");

    // RT-3: Verify guest's original local mods were NEVER overwritten!
    require(read_bytes(guest_existing_map) == local_guest_map, "RT-3: guest local map untouched");
    require(read_bytes(guest_existing_car) == local_guest_car, "RT-3: guest local car untouched");
    require(read_bytes(guest_existing_gt) == std::vector<uint8_t>(local_guest_preset_json.begin(), local_guest_preset_json.end()),
            "RT-3: guest local preset untouched");

    // Verify all 3 streamed items were saved alongside with tagged clash-safe filenames!
    for (const auto &saved : guest.persisted_assets()) {
        require(saved.renamed_clash && !saved.already_present, "RT-3: clashed item saved under tagged filename");
        require(fs::is_regular_file(saved.library_path), "Download & Keep persisted file exists");
        require(saved.library_path != guest_existing_map &&
                saved.library_path != guest_existing_car &&
                saved.library_path != guest_existing_gt, "tagged path differs from local original");
    }

    // Verify session overlay staged the custom car, and deactivate_session cleans overlay while keeping library!
    require(fs::is_regular_file(guest.session_overlay_dir() / "DATA" / "CAR" / "ratrod.car"),
            "session overlay staged custom car");
    const fs::path overlay_dir_copy = guest.session_overlay_dir();
    guest.deactivate_session();
    require(!fs::exists(overlay_dir_copy), "session overlay removed on lobby exit");
    for (const auto &saved : guest.persisted_assets()) {
        require(fs::is_regular_file(saved.library_path), "FR-LOB-2: downloaded library files remain offline");
    }

    // Rejoining the same host reuses cached files with 0 bytes queued!
    GuestModStreamer guest_rejoin;
    require(guest_rejoin.apply_manifest(guest_mods_dir, host.manifest(), t, err), "rejoin applies manifest");
    require(guest_rejoin.ready(), "rejoin immediately ready from local library cache");
    for (const auto &saved : guest_rejoin.persisted_assets()) {
        require(saved.already_present, "rejoin reused cached library item");
    }

    // Host stall detection & skip for stuck downloader (Peer 2 = Charlie)
    require(!host.peer_ready_for_start(2), "stalled peer 2 not ready before skip");
    host.poll_stalls(t + kDefaultStallTimeoutUs + 1000);
    require(host.first_stalled_peer() == std::optional<uint8_t>(2), "host detects stalled peer 2");
    require(!host.lobby_progress_summary().empty(), "host provides plain-English stall summary");
    require(host.set_peer_skipped(2, true), "host skips stalled peer 2");
    require(host.peer_ready_for_start(2) && host.all_peers_ready_for_start(), "skipped peer unblocks lobby start");
}

void test_discord_export_import_and_corrupt_fallback(const fs::path &root) {
    using namespace netplay::mod_stream;
    const fs::path src_dir = root / "discord_src";
    const fs::path dst_dir = root / "discord_dst_mods";
    const fs::path share_file = root / "friday_night_pack.eodshare";

    const auto map_bytes = make_fake_eodmap("Discord Arena", "map_payload");
    const auto car_bytes = make_fake_car_0tsr("discord_muscle_car_v3");
    write_bytes(src_dir / "arena.eodmap", map_bytes);
    write_bytes(src_dir / "muscle.car", car_bytes);

    mutator::GametypeConfig preset = mutator::make_fiesta_roulette_preset();
    preset.id = "friday_fiesta";
    preset.name = "Friday Fiesta";

    std::string err;
    require(export_session_for_discord("Friday Night Pack", "Monty", "3.0",
                                       src_dir / "arena.eodmap", {src_dir / "muscle.car"},
                                       preset, share_file, err),
            "RT-19: export single-file Discord bundle");
    require(fs::is_regular_file(share_file), "share file created");

    // Pre-create a conflicting local car with same name to verify clash-safe Discord import!
    const auto existing_car = make_fake_car_0tsr("guest_existing_muscle");
    write_bytes(dst_dir / "cars" / "muscle.car", existing_car);

    ImportResult imported;
    require(import_share_bundle(share_file, dst_dir, "Discord", imported, err),
            "RT-19: import single-file Discord bundle");
    require(imported.saved_items.size() == 3, "imported map + car + preset");
    require(imported.imported_preset.has_value() && imported.imported_preset->name == "Friday Fiesta",
            "imported preset parsed cleanly");
    require(read_bytes(dst_dir / "cars" / "muscle.car") == existing_car,
            "RT-3: Discord import never overwrites same-name local car");

    // RT-21: Corrupt bundle must fail safely with plain-English message and zero side effects.
    const fs::path corrupt_file = root / "corrupt.eodshare";
    auto corrupt_bytes = read_bytes(share_file);
    corrupt_bytes[corrupt_bytes.size() / 2] ^= 0x5Au;
    write_bytes(corrupt_file, corrupt_bytes);

    ImportResult bad_import;
    require(!import_share_bundle(corrupt_file, dst_dir, "Discord", bad_import, err) && !err.empty(),
            "RT-21: corrupted share bundle rejected with plain-English error");

    // RT-21: Corrupt downloaded chunk on guest falls back cleanly without crashing.
    HostModStreamer host;
    require(host.set_active_session(src_dir, src_dir / "arena.eodmap", {}, std::nullopt, "1.0", err),
            "host setup for corrupt chunk test");
    GuestModStreamer corrupt_guest;
    require(corrupt_guest.apply_manifest(root / "corrupt_guest_mods", host.manifest(), 1000, err),
            "corrupt guest manifest");
    const auto &item = host.manifest().items[0];
    for (uint32_t i = 0; i < item.chunks(); ++i) {
        std::vector<uint8_t> chunk;
        require(host.read_chunk(item.hash, i, chunk), "read chunk");
        if (i == 0) chunk[0] ^= 0xFFu; // corrupt first byte!
        corrupt_guest.accept_chunk(item.hash, i, chunk.data(), chunk.size(), 2000 + i * 1000);
    }
    require(corrupt_guest.failed() && !corrupt_guest.ready() && !corrupt_guest.last_error().empty(),
            "RT-21: corrupted mod download fails cleanly with plain-English reason");
    require(!fs::exists(root / "corrupt_guest_mods" / "maps" / "arena.eodmap"),
            "RT-21: corrupt download never persisted to local library");
}

} // namespace

int main() {
    const fs::path root = fs::temp_directory_path() / "eod-netplay-mod-stream-test";
    std::error_code ec;
    fs::remove_all(root, ec);

    test_fr_lob_1_join_compat();
    test_stream_download_and_keep_clash_safe(root);
    test_discord_export_import_and_corrupt_fallback(root);

    fs::remove_all(root, ec);
    std::puts("netplay_mod_stream_test ok");
    return 0;
}
