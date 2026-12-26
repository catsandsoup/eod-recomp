// stream.cpp - HLE of Monster Games' stream.irx ("MGI_Streamer", RPC
// 0x8000021A): disc access and audio streaming for the game.
//
// RPC functions (from the module's dispatcher at 0x0000):
//   1  StreamInit(cfg[64]): cfg[1] must be version 4.  Replies with the disc
//      table of contents: 256 entries x 24 bytes, built from the ISO9660
//      directories exactly like the module does (each directory's records
//      ".", "..", sorted names, then its subdirectories recursively).
//      Entry: [0] ISO flags (2 = dir), [1..15] name without ";1",
//      +0x10 LSN, +0x14 size in bytes.
//   2  Read{lsn, sectors, ee_buffer, ee_status}: sectors are copied into EE
//      memory and 0 is written to ee_status when done (the EE writes -1
//      before issuing the request).
//   3  Stream requests (audio): at +0x40, n (word 0) entries {lsn, bytes,
//      flags}: flags bits 8-11 = channel, bit 0 = clear the channel's queue
//      first.  The data (SPU ADPCM, mono) is fed into a looping ring buffer
//      in sound RAM played by one SPU2 voice per channel; the game sets
//      that voice's volume and pitch itself (see "Audio streaming" below).
//   4  Debug command
//
// The "disc" is the game directory: SLUS_209.10, SYSTEM.CNF and DATA/.
// Sectors are assigned to files in TOC order.
#include "../core/host_file.h"
#include <unordered_map>
#include <mutex>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../core/crash_context.h"
#include "../core/eod_tracy.h"
#include "../core/log.h"
#include "../platform/platform.h"
#include "custom_music.h"
#include "iop.h"
#include "menu_music.h"
#include "music_core.h"
#include "music_blocks.h"
#include "spu2.h"

namespace {

uint32_t rd32(const uint8_t *p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
void wr32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }

constexpr int kMaxToc = 256;
constexpr uint32_t kSector = 2048;

struct DiscFile {
    std::string host_path;
    uint32_t lsn, sectors;
    uint64_t size;
    std::vector<uint8_t> synthetic;  // contents for files missing from the disc dump
};

struct TocEntry {
    uint8_t flags;
    std::string name;
    uint32_t lsn, size;
};

std::vector<DiscFile> g_files;  // sorted by lsn
std::vector<TocEntry> g_toc;
uint32_t g_next_lsn = 0x100;
bool g_built;

std::string upper(std::string s) {
    for (char &c : s) c = (char)toupper((unsigned char)c);
    return s;
}

struct Node {
    std::string name;  // ISO name (upper case)
    std::string host;
    bool dir;
    uint64_t size;
    uint32_t lsn = 0, sectors = 0;
    std::vector<Node> children;
    std::vector<uint8_t> synthetic;
};

// Sound banks the game cannot run without: an empty bank keeps it going
// (without those sounds) when the dump lacks them.
void add_fallbacks(Node &data) {
    const char *banks[] = {"SPEECH.BNK"};
    for (const char *b : banks) {
        bool have = false;
        for (auto &c : data.children)
            if (c.name == b) have = true;
        if (have) continue;
        Node n;
        n.name = b;
        n.dir = false;
        n.synthetic = {'k', 'n', 'a', 'B', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        n.size = n.synthetic.size();
        WARN("stream: %s missing from the game data - using an empty sound bank", b);
        data.children.push_back(std::move(n));
    }
}

void scan(Node &n) {
    std::vector<DirEntryInfo> list;
    platform_list_dir(n.host.c_str(), list);
    for (auto &e : list) {
        Node c;
        c.name = upper(e.name);
        c.host = n.host + "/" + e.name;
        c.dir = e.is_dir;
        c.size = e.size;
        if (c.dir) scan(c);
        n.children.push_back(std::move(c));
    }
    // ISO9660 orders records by name
    std::sort(n.children.begin(), n.children.end(), [](const Node &a, const Node &b) { return a.name < b.name; });
}

void assign(Node &n) {
    if (n.dir) {
        n.lsn = g_next_lsn;
        n.sectors = 1;
        g_next_lsn += 1;
        for (auto &c : n.children) assign(c);
    } else {
        n.lsn = g_next_lsn;
        n.sectors = (uint32_t)((n.size + kSector - 1) / kSector);
        g_next_lsn += n.sectors ? n.sectors : 1;
        g_files.push_back({n.host, n.lsn, n.sectors, n.size, n.synthetic});
    }
}

// Mirrors the module's directory walk (sub_04e74).
void build_toc(const Node &dir, const Node *parent) {
    if ((int)g_toc.size() >= kMaxToc) return;
    size_t start = g_toc.size();
    g_toc.push_back({2, ".", dir.lsn, kSector});
    g_toc.push_back({2, "..", parent ? parent->lsn : dir.lsn, kSector});
    for (const Node &c : dir.children) {
        if ((int)g_toc.size() >= kMaxToc) {
            WARN("stream: too many entries for the TOC (%s)", c.host.c_str());
            break;
        }
        g_toc.push_back({(uint8_t)(c.dir ? 2 : 0), c.name, c.lsn, c.dir ? kSector : (uint32_t)c.size});
    }
    size_t end = g_toc.size();
    (void)start;
    (void)end;
    for (const Node &c : dir.children)
        if (c.dir) build_toc(c, &dir);
}

static void merge_overlay(Node &target, const std::string &overlay_dir) {
    std::vector<DirEntryInfo> list;
    platform_list_dir(overlay_dir.c_str(), list);
    for (auto &e : list) {
        std::string u = upper(e.name);
        std::string child_host = overlay_dir + "/" + e.name;
        auto it = std::find_if(target.children.begin(), target.children.end(),
                               [&](const Node &n) { return n.name == u; });
        if (it != target.children.end()) {
            if (it->dir && e.is_dir) {
                merge_overlay(*it, child_host);
            } else if (!it->dir && !e.is_dir) {
                LOG(LOG_FILE, "stream: overlay file %s replaces %s (%zu -> %llu bytes)",
                    child_host.c_str(), it->host.c_str(), (size_t)it->size, (unsigned long long)e.size);
                it->host = child_host;
                it->size = e.size;
                it->synthetic.clear(); // a real overlay bank supersedes any missing-disc fallback
            }
        } else {
            Node c;
            c.name = u;
            c.host = child_host;
            c.dir = e.is_dir;
            c.size = e.size;
            if (c.dir) scan(c);
            LOG(LOG_FILE, "stream: overlay file added: %s (%s)", u.c_str(), child_host.c_str());
            target.children.push_back(std::move(c));
        }
    }
    std::sort(target.children.begin(), target.children.end(),
              [](const Node &a, const Node &b) { return a.name < b.name; });
}

static void apply_mod_overlays(Node &root) {
    // Match FILEIO: only the explicitly selected mod participates. Merge before
    // assigning sectors so newly added cars are visible to the native streamer.
    const char *env_mod = getenv("EOD_MOD_DIR");
    if (!env_mod || !*env_mod) return;
    char data_dir[1024];
    if (!platform_find_file(env_mod, "DATA", data_dir, sizeof data_dir)) return;
    for (auto &child : root.children) {
        if (child.name == "DATA" && child.dir) {
            merge_overlay(child, data_dir);
            return;
        }
    }
}

void build_disc() {
    if (g_built) return;
    EOD_ZONE_SCOPED_N("stream.build_disc");
    g_built = true;
    Node root;
    root.name = "";
    root.host = g_game_root;
    root.dir = true;
    // only the disc contents, not whatever else lives next to it
    std::vector<DirEntryInfo> list;
    platform_list_dir(root.host.c_str(), list);
    for (auto &e : list) {
        std::string u = upper(e.name);
        if (u != "DATA" && u != "SLUS_209.10" && u != "SYSTEM.CNF") continue;
        Node c;
        c.name = u;
        c.host = root.host + "/" + e.name;
        c.dir = e.is_dir;
        c.size = e.size;
        if (c.dir) scan(c);
        if (c.dir && u == "DATA") {
            add_fallbacks(c);
            std::sort(c.children.begin(), c.children.end(),
                      [](const Node &a, const Node &b) { return a.name < b.name; });
        }
        root.children.push_back(std::move(c));
    }
    apply_mod_overlays(root);
    std::sort(root.children.begin(), root.children.end(),
              [](const Node &a, const Node &b) { return a.name < b.name; });
    assign(root);
    build_toc(root, nullptr);
    for (const DiscFile &f : g_files)
        LOG(LOG_FILE, "stream: lsn %7u-%7u %s", f.lsn, f.lsn + f.sectors, f.host_path.c_str());
    LOG(LOG_FILE, "stream: virtual disc with %u files, %u sectors, %u TOC entries", (unsigned)g_files.size(), g_next_lsn,
        (unsigned)g_toc.size());
}

// Files from outside the disc, held in memory so their mods can be updated or removed while mounted. Their sectors
// follow the disc's; the guest finds them through the table's last rows, which the disc leaves empty.
struct AddedFile { std::string name, key; uint32_t lsn = 0; std::vector<uint8_t> bytes; };
constexpr size_t kMaxAdded = 64;
std::mutex g_added_mutex;
std::vector<AddedFile> g_added;  // index i has table row kMaxToc - 1 - i
int added_row(size_t i) { return kMaxToc - 1 - int(i); }

// Reads `bytes` starting at sector `lsn` (may span files; gaps read as zero).
void disc_read(uint32_t lsn, uint8_t *out, uint32_t bytes) {
    EOD_ZONE_SCOPED_N("stream.disc_read");
    EOD_PLOT("stream.read_kb", bytes / 1024);
    memset(out, 0, bytes);
    uint64_t pos = (uint64_t)lsn * kSector, end = pos + bytes;
    if (end > (uint64_t)g_next_lsn * kSector) {
        std::lock_guard<std::mutex> lock(g_added_mutex);
        for (const AddedFile &f : g_added) {
            const uint64_t fs = (uint64_t)f.lsn * kSector, a = std::max(pos, fs), b = std::min<uint64_t>(end, fs + f.bytes.size());
            if (a >= b) continue;
            memcpy(out + (a - pos), f.bytes.data() + (a - fs), (size_t)(b - a));
            if (eod_profile::has_suffix_ci(f.name.c_str(), ".trk")) std::snprintf(crash_context::track, sizeof crash_context::track, "%s", f.name.c_str());
        }
    }
    const bool prof = eod_profile::enabled();
    for (const DiscFile &f : g_files) {
        uint64_t fs = (uint64_t)f.lsn * kSector, fe = fs + f.size;
        if (fe <= pos || fs >= end) continue;
        uint64_t a = std::max(pos, fs), b = std::min(end, fe);
        const size_t chunk = (size_t)(b - a);
        const bool is_trk = eod_profile::has_suffix_ci(f.host_path.c_str(), ".trk");
        if (is_trk) std::snprintf(crash_context::track, sizeof crash_context::track, "%s", f.host_path.c_str() + f.host_path.find_last_of("/\\") + 1);
        const bool is_car = !is_trk && eod_profile::has_suffix_ci(f.host_path.c_str(), ".car");
        const uint64_t t0 = (prof && (is_trk || is_car)) ? eod_profile::now_ns() : 0;
        if (!f.synthetic.empty()) {
            memcpy(out + (a - pos), f.synthetic.data() + (a - fs), chunk);
        } else {
            // Disc files stay open (read-only): an open per streamed chunk cost ~3% of the EE
            // thread in races (EOD_EE_PROFILE).
            static std::mutex open_mutex;
            static std::unordered_map<std::string, FILE *> open_files;
            std::lock_guard<std::mutex> lock(open_mutex);
            FILE *&h = open_files[f.host_path];
            if (!h) h = host_fopen(f.host_path.c_str(), "rb");
            if (!h) continue;
            fseek(h, (long)(a - fs), SEEK_SET);
            size_t got = fread(out + (a - pos), 1, chunk, h);
            (void)got;
        }
        if (t0) {
            const eod_profile::Phase ph = is_trk ? eod_profile::PHASE_TRK_LOAD : eod_profile::PHASE_CAR_LOAD;
            eod_profile::add_phase_ns(ph, eod_profile::now_ns() - t0);
            eod_profile::add_io_bytes(ph, chunk);
        }
    }
}

uint32_t g_cfg[16];

// ------------------------------------------------------------ audio streaming
// As stream.irx's SpuChannel: voice `voice` of core 0 loops over a ring
// buffer in sound RAM (loop start flags on its first block, loop end+repeat
// on its last); the writer stays ahead of the voice's play address, with
// queued data or silence.
struct StreamChannel {
    int voice;
    uint32_t start, size;  // ring buffer in sound RAM
    uint16_t pitch;        // default; the game sets its own
    bool running = false;
    // bytes written to / played from the ring since the start (a write
    // position alone can't tell a full ring from an empty one)
    uint64_t written = 0, played = 0;
    uint32_t last_play = 0;  // ring offset of the voice at the last update
    struct Req {
        uint32_t lsn, bytes;
        // A custom (host) song: virtual id; its PCM is mixed by the SPU2 in place of the
        // ADPCM, while this ring holds silence (see custom_music.h).
        bool song = false;
        uint32_t host = 0;
        bool preloaded = false, started = false;
        uint64_t start_at = 0;  // ring stream position where the song begins
    };
    std::vector<Req> queue;
    uint32_t done = 0;  // bytes of queue[0] already fed
};
StreamChannel g_chan[2] = {{0, 0x1FC000, 0x4000, 0x1FD}, {1, 0x1F4000, 0x8000, 0x751}};

uint16_t voice_entry(int voice, uint16_t param) { return (uint16_t)(param | (voice << 1)); }

// Writes `n` bytes (multiple of 16) at ring offset `off` from the queue, or silence.
void feed(StreamChannel &c, uint32_t off, uint32_t n, uint64_t base) {
    static std::vector<uint8_t> buf;
    buf.assign(n, 0);
    std::vector<bool> song_blocks((n + 15) / 16, false);
    uint32_t got = 0;
    while (got < n && !c.queue.empty()) {
        StreamChannel::Req &r = c.queue.front();
        if (r.host) {  // a custom song plays through the mixer: the ring holds silence meanwhile
            if (!r.preloaded) {
                r.preloaded = true;
                r.start_at = base + got;
                custom_music::host_preload((int)(&c - g_chan), r.host);
            }
            break;
        }
        uint32_t take = std::min(n - got, r.bytes - c.done);
        // read whole sectors around the wanted bytes
        uint64_t pos = (uint64_t)r.lsn * kSector + c.done;
        uint32_t first = (uint32_t)(pos / kSector), skip = (uint32_t)(pos % kSector);
        uint32_t secs = (skip + take + kSector - 1) / kSector;
        static std::vector<uint8_t> tmp;
        tmp.resize((size_t)secs * kSector);
        disc_read(first, tmp.data(), secs * kSector);
        for (uint32_t i = got / 16; i < (got + take + 15) / 16; ++i) song_blocks[i] = r.song;
        memcpy(buf.data() + got, tmp.data() + skip, take);
        got += take;
        c.done += take;
        if (c.done >= r.bytes) {
            c.queue.erase(c.queue.begin());
            c.done = 0;
        }
    }
    for (uint32_t i = 0; i < n; i += 16) {
        uint8_t &f = buf[i + 1];
        if (i >= got) {
            buf[i] = 0;
            f = 2;  // silence
            memset(&buf[i + 2], 0, 14);
        } else {
            f &= ~7u;
        }
        uint32_t o = off + i;
        if (o == 0) f |= 6;               // loop start
        if (o == c.size - 16) f |= 3;     // loop end + repeat
    }
    spu2_sram_write(c.start + off, buf.data(), n);
    for (uint32_t i = 0; i < n; i += 16) music_blocks::set(c.start + ((off + i) % c.size), song_blocks[i / 16]);
}

void start_channel(StreamChannel &c) {
    feed(c, 0, c.size, 0);  // the whole ring is ahead of the voice
    c.written = c.size;
    c.played = 0;
    c.last_play = 0;
    spu2_set_addr(voice_entry(c.voice, 0x2040), c.start);
    spu2_set_param(voice_entry(c.voice, 0x0000), 0x3FFF);
    spu2_set_param(voice_entry(c.voice, 0x0100), 0x3FFF);
    spu2_set_param(voice_entry(c.voice, 0x0200), c.pitch);
    spu2_set_switch(0x1500, 1u << c.voice);
    c.running = true;
}

// Follows the voice's play position (false: the voice was moved elsewhere).
bool track_voice(StreamChannel &c) {
    uint32_t nax = spu2_get_addr(voice_entry(c.voice, 0x2240));
    if (nax < c.start || nax >= c.start + c.size) return false;
    uint32_t play = (nax - c.start) & ~15u;
    c.played += (play + c.size - c.last_play) % c.size;
    c.last_play = play;
    return true;
}

// Clearing a channel (a new song, or stopping the music when leaving a race)
// also drops what the ring holds ahead of the voice: up to 2.6 s of music,
// which would otherwise play on over the menu's.  The ring is rewritten from
// just ahead of the voice.
void drop_ahead(StreamChannel &c) {
    if (!c.running || !track_voice(c)) return;
    uint64_t keep = c.played + 0x200;
    if (c.written <= keep) return;
    LOG(LOG_SND, "stream: channel %d cleared, %u bytes ahead of the voice dropped", (int)(&c - g_chan),
        (unsigned)(c.written - keep));
    c.written = keep;
}


// ------------------------------------------------------- custom music (host songs)
// The 13 retail songs are the big records of DATA/SPEECH.BNK; a stream request whose
// {lsn, bytes} names one is "the game queued a song", and may be replaced by a custom one.
bool g_bank_read;
uint32_t g_bank_lsn;
std::vector<music::BankRecord> g_music_recs;

void read_bank() {
    g_bank_read = true;
    for (const DiscFile &f : g_files) {
        std::string n = f.host_path.substr(f.host_path.find_last_of("/\\") + 1);
        if (upper(n) != "SPEECH.BNK") continue;
        uint8_t hdr[16];
        disc_read(f.lsn, hdr, sizeof hdr);
        uint32_t count = rd32(hdr + 8);
        if (memcmp(hdr, "knaB", 4) || count > 100000) return;
        std::vector<uint8_t> tab((size_t)16 + count * 12);
        uint32_t secs = (uint32_t)((tab.size() + kSector - 1) / kSector);
        std::vector<uint8_t> raw((size_t)secs * kSector);
        disc_read(f.lsn, raw.data(), (uint32_t)raw.size());
        g_bank_lsn = f.lsn;
        g_music_recs = music::parse_bank_music(raw.data(), tab.size());
        if (f.synthetic.empty()) menu_music::set_bank(f.host_path, g_music_recs);
        LOG(LOG_SND, "stream: SPEECH.BNK at lsn %u, %zu music records", f.lsn, g_music_recs.size());
        return;
    }
}

// 0: play the queued song; otherwise the virtual id of the custom song replacing it.
// When allow_custom is false (e.g. flags&1 channel-clear requests), only classifies `song`
// without consuming an entry from the custom music shuffle bag.
uint32_t custom_for(uint32_t lsn, uint32_t bytes, bool &song, bool allow_custom) {
    if (!g_bank_read) read_bank();
    const music::BankRecord *r = music::find_music_record(g_music_recs, g_bank_lsn, lsn, bytes);
    song = r != nullptr;
    if (!r || !allow_custom) return 0;
    const uint32_t v = custom_music::pick_for_native();
    LOG(LOG_SND, "stream: song %u queued -> %s%x", r->id, v ? "custom song id " : "native, bag says ", v);
    return v;
}

}  // namespace

// Keeps the stream voices' ring buffers ahead of playback (called often).
void iop_stream_update() {
    for (StreamChannel &c : g_chan) {
        if (!c.running) continue;
        if (!track_voice(c)) continue;  // voice was moved: leave it
        // writable: up to 0x200 bytes before the play position
        uint64_t limit = c.played + c.size - 0x200;
        uint32_t avail = limit > c.written ? (uint32_t)std::min<uint64_t>(limit - c.written, c.size) : 0;
        // custom song at the front: start it when the voice reaches it, drop it once it ended
        if (!c.queue.empty() && c.queue.front().host) {
            StreamChannel::Req &r = c.queue.front();
            const int slot = (int)(&c - g_chan);
            if (r.preloaded && !r.started && c.played >= r.start_at) {
                r.started = true;
                custom_music::host_start(slot);
                LOG(LOG_SND, "stream: channel %d custom song %x starts", slot, r.host);
            }
            if (r.started && custom_music::host_finished(slot)) {
                LOG(LOG_SND, "stream: channel %d custom song %x ended", slot, r.host);
                custom_music::host_stop(slot);
                c.queue.erase(c.queue.begin());
                c.done = 0;
                drop_ahead(c);  // all that was written ahead is silence: the next song follows at once
                limit = c.played + c.size - 0x200;
            }
        }
        avail = limit > c.written ? (uint32_t)std::min<uint64_t>(limit - c.written, c.size) : 0;
        avail &= ~0x3Fu;
        while (avail) {
            uint32_t wpos = (uint32_t)(c.written % c.size);
            uint32_t n = std::min(avail, c.size - wpos);
            feed(c, wpos, n, c.written);
            c.written += n;
            avail -= n;
        }
    }
}

static int write_added_row(size_t i) {  // with g_added_mutex held
    const AddedFile &f = g_added[i];
    uint8_t e[24] = {};
    memcpy(e + 1, f.name.data(), f.name.size());
    wr32(e + 0x10, f.lsn);
    wr32(e + 0x14, (uint32_t)f.bytes.size());
    ee_write_block(0x004B6900 + added_row(i) * sizeof e, e, sizeof e);
    return added_row(i);
}

int iop_stream_added_file(const std::string &name, const std::string &key) {
    std::lock_guard<std::mutex> lock(g_added_mutex);
    for (size_t i = 0; i < g_added.size(); ++i)
        if (g_added[i].name == name && g_added[i].key == key && !key.empty()) return write_added_row(i);
    return -1;
}

int iop_stream_set_added_file(const std::string &name, std::vector<uint8_t> bytes, const std::string &key) {
    if (!g_built || bytes.empty() || name.size() > 14) return -1;
    std::lock_guard<std::mutex> lock(g_added_mutex);
    size_t i = 0;
    while (i < g_added.size() && g_added[i].name != name) ++i;
    if (i == g_added.size()) {
        if (i == kMaxAdded || g_toc.size() > (size_t)added_row(i)) return -1;
        g_added.push_back({name});
    }
    AddedFile &f = g_added[i];
    // The game caches windows of 16 sectors and fetches the one after what it reads, so files stay windows apart and a
    // new version of a file gets new sectors.
    static uint32_t next = 0;
    f.lsn = next = (std::max(next, g_next_lsn + 64) + 15) & ~15u;
    next += (uint32_t)((bytes.size() + kSector - 1) / kSector) + 64;
    f.key = key;
    f.bytes = std::move(bytes);
    return write_added_row(i);
}

void iop_stream_init() {
    const char *off = getenv("EOD_NO_CUSTOM_MUSIC");
    if (!off || off[0] != '1') custom_music::init_default();
    iop_register_server(0x8000021A, "stream", [](const RpcCall &c, uint8_t *buf) -> uint32_t {
        switch (c.fno) {
        case 1: {  // StreamInit
            memcpy(g_cfg, buf, sizeof g_cfg);
            if (g_cfg[1] != 4) WARN("stream: protocol version %u (expected 4)", g_cfg[1]);
            build_disc();
            if (!g_bank_read) read_bank();
            memset(buf, 0, kMaxToc * 24);
            for (size_t i = 0; i < g_toc.size(); i++) {
                uint8_t *e = buf + i * 24;
                e[0] = g_toc[i].flags;
                strncpy(reinterpret_cast<char *>(e + 1), g_toc[i].name.c_str(), 15);
                wr32(e + 0x10, g_toc[i].lsn);
                wr32(e + 0x14, g_toc[i].size);
            }
            return kMaxToc * 24;
        }
        case 2: {  // Read
            uint32_t lsn = rd32(buf), sectors = rd32(buf + 4), dst = rd32(buf + 8), status = rd32(buf + 12);
            uint32_t bytes = sectors * kSector;
            static std::vector<uint8_t> tmp;
            tmp.resize(bytes);
            disc_read(lsn, tmp.data(), bytes);
            ee_write_block(dst & 0x1FFFFFFF, tmp.data(), bytes);
            ee_w32(status & 0x0FFFFFFF, 0);
            LOG(LOG_FILE, "stream read lsn %u x%u -> %08x", lsn, sectors, dst);
            return 0;
        }
        case 3: {  // stream (audio) requests
            uint32_t n = std::min<uint32_t>(rd32(buf), (c.in_size - 0x40) / 16);
            for (uint32_t i = 0; i < n; i++) {
                const uint8_t *e = buf + 0x40 + i * 16;
                uint32_t lsn = rd32(e), bytes = rd32(e + 4), flags = rd32(e + 8);
                uint32_t ch = (flags >> 8) & 15;
                LOG(LOG_SND, "stream: channel %u request lsn %u, %u bytes, flags %x", ch, lsn, bytes, flags);
                if (ch > 1) continue;
                StreamChannel &sc = g_chan[ch];
                if (flags & 1) {
                    custom_music::host_stop((int)ch);
                    sc.queue.clear();
                    sc.done = 0;
                    drop_ahead(sc);
                }
                if (lsn != 0xFFFFFFFFu && bytes && bytes != 0xFFFFFFFFu) {
                    StreamChannel::Req rq{lsn, bytes};
                    bool matched_song = false;
                    const bool allow_custom = !(flags & 1);
                    const uint32_t custom_id = custom_for(lsn, bytes, matched_song, allow_custom);
                    // Stream channel 1 is exclusively the game's music channel (menus & races).
                    // Always classify it as music even if flags&1 was set or the record is shorter than kMusicMinBytes.
                    rq.song = (ch == 1) || matched_song;
                    rq.host = custom_id;
                    sc.queue.push_back(rq);
                }
                if (!sc.running && !sc.queue.empty()) start_channel(sc);
                if (flags & 1) iop_stream_update();  // refill the dropped part now
            }
            return 0;
        }
        case 4:  // debug command
            return 0;
        }
        WARN("stream: unknown function %u", c.fno);
        return 0;
    });
}
