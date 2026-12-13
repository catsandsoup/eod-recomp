// native_feed.cpp - EE and VIF1 side of the native renderer (native_renderer.h).
#include "core/trace.h"
#include "native_renderer.h"
#include "editor_environment.h"
#include "vfs/custom_map.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <array>
#include <map>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

#define XXH_INLINE_ALL
#include <xxhash.h>

#include "../core/config.h"
#include "../core/diff_harness.h"
#include "../core/eod_tracy.h"
#include "../core/host_file.h"
#include "../core/limit_tracker.h"
#include "../core/log.h"
#include "../core/memory.h"
#include "../core/r7_audit.h"
#include "../hw/offload.h"
#include "../gs/gs_mem.h"
#include "../gs/modern_scene.h"
#include "../vu/scene_capture.h"
#include "../vu/scene_emit.h"
#include "scene_tap.h"
#include "sun_cascades.h"
#include "static_immediate.h"
#include "vif_mesh.h"
#include "world_visibility.h"
#include "vu.h"

extern uint64_t kernel_vblank_count();
extern uint32_t g_vif1_dma_tag;  // runtime/hw/hw.cpp: DMA tag VIF1 is reading
namespace gs { extern bool g_replaying; }

namespace native {

std::atomic<uint64_t> g_track_gen{0};

bool enabled() {
    static const bool on = [] {
#ifdef EOD_R7_RELEASE
        scene_tap::set_enabled(true);
        std::fprintf(stderr, "[native] renderer on (EOD_R7_RELEASE): Plume native-only\n");
        return true;
#else
        const char *e = std::getenv("EOD_NATIVE");
        const char *only = std::getenv("EOD_NATIVE_ONLY");
        const bool v = (e && *e ? *e != '0' : g_config.native_renderer) || (only && *only && *only != '0');
        if (v) {
            scene_tap::set_enabled(true);
            std::fprintf(stderr, "[native] renderer on: queued 3D objects, track world, water, shadows and flares drawn by plume\n");
        }
        return v;
#endif
    }();
    return on;
}

const editor_environment::Override *environment_override() {
#ifdef EOD_PLUME
    static const auto settings = [] {
        editor_environment::Override out;
        const char *root = std::getenv("EOD_MOD_DIR");
        if (!root || !*root) return out;
        const std::string path = std::string(root) + "/env_override.ini";
        FILE *file = host_fopen(path.c_str(), "rb");
        if (!file) return out;
        char data[8192];
        const size_t size = std::fread(data, 1, sizeof data, file);
        const bool complete = std::feof(file) != 0 && !std::ferror(file);
        std::fclose(file);
        if (complete) {
            std::istringstream stream(std::string(data, size));
            editor_environment::parse(stream, out);
        }
        return out;
    }();
    if (!settings.track.empty()) return &settings;
#endif
    return nullptr;
}

bool scene_clear_enabled() {
#ifdef EOD_PLUME
    static const bool enabled = [] {
        const char *value = std::getenv("EOD_NATIVE_SCENE_CLEAR");
        return !value || value[0] != '0';
    }();
    return enabled;
#else
    return false;
#endif
}

bool bootstrap_quad_enabled() {
#ifdef EOD_PLUME
    static const bool enabled = [] {
        const char *value = std::getenv("EOD_NATIVE_BOOT_QUAD");
        return !value || value[0] != '0';
    }();
    return enabled;
#else
    return false;
#endif
}

// Tag updates follow VIF1 DMA work in producer order. The optional VU1
// worker consumes the previous transfer before it sees a new value.
static BootstrapQuad g_bootstrap_quad;
static bool g_bootstrap_quad_pending;

void ee_tag_bootstrap_quad(const BootstrapQuad &quad) {
    offload_run([quad] {
        g_bootstrap_quad = quad;
        g_bootstrap_quad_pending = true;
    });
}

bool take_bootstrap_quad(uint32_t dma_tag, uint32_t qwc, BootstrapQuad &quad) {
    if (dma_tag != kBootstrapQuadDmaTag || qwc != kBootstrapQuadDirectQwc || !g_bootstrap_quad_pending)
        return false;
    g_bootstrap_quad_pending = false;
    quad = g_bootstrap_quad;
    return true;
}

bool bootstrap_raster_enabled() {
#ifdef EOD_PLUME
    static const bool enabled = [] {
        const char *value = std::getenv("EOD_NATIVE_BOOTSTRAP_RASTER");
        return !value || value[0] != '0';
    }();
    return enabled && native_only();
#else
    return false;
#endif
}

bool display_copy_enabled() {
#ifdef EOD_PLUME
    static const bool enabled = [] {
        const char *value = std::getenv("EOD_NATIVE_DISPLAY_COPY");
        return !value || value[0] != '0';
    }();
    return enabled;
#else
    return false;
#endif
}

bool sun_cascades_enabled() {
#ifdef EOD_PLUME
    static const bool enabled = [] {
        const char *value = std::getenv("EOD_NATIVE_SUN_CASCADES");
        return !value || value[0] == '1';
    }();
    return enabled;
#else
    return false;
#endif
}

namespace {

bool full_shadow_pass_enabled() {
#ifdef EOD_PLUME
    static const bool on = [] {
        const char *value = std::getenv("EOD_NATIVE_SHADOW_PASS");
        return !value || value[0] != '0';
    }();
    return on && (native_only() || sun_cascades_enabled());
#else
    return false;
#endif
}

bool split_shadow_pass_enabled() {
#ifdef EOD_R7_RELEASE
    return true;
#elif defined(EOD_PLUME)
    static const bool on = [] {
        const char *value = std::getenv("EOD_NATIVE_SPLIT_SHADOW_PASS");
        return value && value[0] == '1';
    }();
    return on;
#else
    return false;
#endif
}

bool shadow_pass_enabled() { return full_shadow_pass_enabled() || split_shadow_pass_enabled(); }

// EE-thread selection, latched before ShadowTargetOpen for both ordered DIRECT packets.
bool g_hybrid_shadow_cascades = false;
int g_retail_split_y = -1;
bool g_retail_quad_view = false;

ShadowPass shadow_reservation(uint32_t ra, uint32_t qwc) {
    if (ra != 0x362a34 && ra != 0x362f34) return ShadowPass::None;
    const bool prepare = ra == 0x362a34;
    // 0x363218 saves the actual main viewport before using the temporary 320px target.
    constexpr uint32_t rt = 0x4d8bd8;
    if (MEM_LW(rt) != 320 || MEM_LW(rt + 0x10) != 0x19f || MEM_LW(rt + 0x14) != 2 ||
        MEM_LW(rt + 0x18) != 0x15f || MEM_LW(rt + 0x1c) != 0x32) return ShadowPass::None;
    const auto x = MEM_LW(rt + 0x28), y = MEM_LW(rt + 0x2c);
    const auto w = MEM_LW(rt + 0x30), h = MEM_LW(rt + 0x34);
    if (MEM_LW(rt + 4) != h) return ShadowPass::None;
    for (unsigned v = 0; v < std::size(kShadowViewports); ++v) {
        const auto &viewport = kShadowViewports[v];
        if (x != unsigned(viewport.x) || y != unsigned(viewport.y) ||
            w != unsigned(viewport.width) || h != unsigned(viewport.height)) continue;
        if (v == 0) {
            if (!full_shadow_pass_enabled() || (!native_only() && !g_hybrid_shadow_cascades))
                return ShadowPass::None;
        } else {
            const bool active_view = w == 320 ? g_retail_quad_view : int(y) == g_retail_split_y;
            if (!split_shadow_pass_enabled() || !active_view) return ShadowPass::None;
        }
        const auto pass = ShadowPass(2 * v + (prepare ? 1 : 2));
        return qwc == shadow_direct_qwc(pass) + 1 ? pass : ShadowPass::None;
    }
    return ShadowPass::None;
}

bool g_editor_environment = false;

#ifdef EOD_PLUME
bool matches_loaded_graf(const editor_environment::Override &settings) {
    const uint32_t graf = ee_r32(0x003D1C18); // 0x214678: loaded track.grf data
    if (graf < 8 || graf >= EE_RAM_SIZE || (graf & 3) || ee_r32(graf - 4) != 0x4D474921) return false;
    const uint32_t record = ee_r32(graf - 8); // 0x130D90: record back-pointer, before payload
    constexpr uint32_t stride = 0x44;
    for (const uint32_t list : {0x0043A0E0u, 0x0043A0E4u}) {
        uint32_t archive = ee_r32(list);
        for (unsigned i = 0; i < 256 && archive && !(archive & 3) && archive <= EE_RAM_SIZE - 0x144; ++i) {
            const uint32_t entries = ee_r32(archive + 0x124), count = ee_r32(archive + 0x140);
            if (entries && record >= entries && record < EE_RAM_SIZE && !(record & 3) &&
                (record - entries) % stride == 0 && (record - entries) / stride < count) {
                char name[64]{};
                ee_read_string(archive, name, sizeof name);
                return editor_environment::applies(settings, name, true);
            }
            archive = ee_r32(archive + 0x120);
        }
    }
    return false;
}
#endif

constexpr uint32_t kBatchPacketRa = 0x3613E0;  // reserve in 0x3613C0: the DMA REF to a batch's VIF data

// Camera packet inputs (0x35B3D0)
constexpr uint32_t kCameraRotation = 0x3E57A8, kCameraPosition = 0x3E57CC;
constexpr uint32_t kViewport = 0x4D7C20, kNear = 0x4D7C10, kFar = 0x4D7C14, kFovScale = 0x4D7C1C;
constexpr uint32_t kAspect = 0x3DD658;

float rf(uint32_t a) {
    const uint32_t u = MEM_LW(a);
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// ---- mesh cache (EE thread) ----
// A vertex of a camera-facing batch (VU1 0x350, MSCAL 0x6A): p + wa C[a] + wb C[b], where C are the
// sun quad corners at VU1 qwords 0xAC..0xAF (bone 29..32 = qword 143 + bone).
struct FacingVertex {
    uint32_t vertex;
    uint8_t corner[2];      // bone - 29 (4 = not a corner: no offset)
    float weight[2];        // lane - 32768 = byte / 256
};
// A skinned vertex (R3, docs/NATIVE_RENDERER.md "Stage R3"): the skin word the program reads at
// TOP+149+n-k, bone fields as VU1 qword bases.
//   offset (0x2E0/0xD48/0x15A8, V4-8 or V1-8): p' = wa D[a] + wb D[b] + p, D = qword bone+143 xyz
//   matrix (0x318/0x24B0): p' = wa Pa + wb Pb, P = c0 x + c1 y + c2 z + c3 w with the columns at
//   qwords bone+144..147; the normal turns with c0..c2 the same way
struct SkinVertex {
    uint32_t vertex;
    uint8_t matrix;         // 1 = matrix palette, 0 = dent offsets
    uint16_t bone[2];
    float weight[2];        // lane - 32768
    float w;                // the position qword's w lane
    int8_t n[3];            // the attribute bytes - 128 (matrix: rotated with the palette)
    bool has_n;
};
using DentPart = std::vector<vifmesh::DentChunk>;

struct CacheEntry {
    uint64_t hash = 0;
    uint64_t checked = ~0ull;  // vblank the hash was last compared
    uint32_t id = 0;
    uint64_t world_track_gen = 0;
    uint32_t world_qwc = 0;
    float bmin[3] = {0.0f, 0.0f, 0.0f};
    float bmax[3] = {0.0f, 0.0f, 0.0f};
    bool has_bounds = false;
    // camera-facing parts and skinned batches keep their decoded geometry on the EE side and get a
    // transient mesh per draw
    std::vector<Vertex> base;
    std::vector<uint32_t> indices;
    std::vector<FacingVertex> facing;
    std::vector<SkinVertex> skin;
    std::shared_ptr<const DentPart> dent;
    int32_t k_delta = 0;  // the decoded mesh's TEX1.K delta (Mesh::k_delta), for the transient copies
    bool k_kick = false, k_mixed = false;
    std::vector<Mesh::KRun> k_runs;
    // Cached posed dent meshes keyed by exact referenced VU1 dent qwords (100% bit-exact)
    bool dent_qwords_ready = false;
    bool dent_has_matrix = false;
    std::vector<uint32_t> dent_qwords;
    struct PosedDentCache {
        uint64_t hash = 0;
        std::vector<uint32_t> words;
        std::shared_ptr<Mesh> mesh;
    };
    std::vector<PosedDentCache> posed_cache;
    uint32_t posed_cache_next = 0;
};
std::unordered_map<uint32_t, CacheEntry> g_cache;
struct CacheDmSlot {
    uint32_t batch = ~0u;
    CacheEntry *entry = nullptr;
};
constexpr uint32_t kCacheDmMask = 4095u;
CacheDmSlot g_cache_dm[kCacheDmMask + 1];

void clear_cache_dm() {
    for (auto &s : g_cache_dm) {
        s.batch = ~0u;
        s.entry = nullptr;
    }
}

uint64_t update_track_gen() {
    const uint32_t graf = ee_r32(0x003D1C18);  // 0x214678: loaded track.grf data
    const uint32_t mlist = MEM_LW(0x4D6F10);   // kMlist
    uint64_t sig = (uint64_t(graf) << 32) ^ uint64_t(mlist);
    if (graf >= 8 && graf <= EE_RAM_SIZE - 16 && !(graf & 3)) {
        sig ^= (uint64_t(ee_r32(graf - 8)) << 17) ^ uint64_t(ee_r32(graf)) ^
               (uint64_t(ee_r32(graf + 4)) << 29);
    }
    static uint64_t last_sig = 0;
    if (sig && sig != last_sig) {
        last_sig = sig;
        const uint64_t next = g_track_gen.fetch_add(1, std::memory_order_acq_rel) + 1;
        for (auto it = g_cache.begin(); it != g_cache.end();) {
            it = (it->second.world_track_gen != 0 && it->second.world_track_gen != next)
                     ? g_cache.erase(it)
                     : std::next(it);
        }
        clear_cache_dm();
    }
    return g_track_gen.load(std::memory_order_acquire);
}

void copy_k(Mesh *m, const CacheEntry &c) {
    m->k_delta = c.k_delta;
    m->k_kick = c.k_kick;
    m->k_mixed = c.k_mixed;
    m->k_runs = c.k_runs;
}
uint32_t g_next_mesh = 1;
vifmesh::Decoder *g_decoder;
vifmesh::Mesh g_scratch;
std::vector<uint8_t> g_bytes;

// ---- shared EE <-> VIF1 (g_mutex; lock skipped when EOD_VU1_THREAD offload is off) ----
std::mutex g_mutex;
struct FeedLock {
    std::unique_lock<std::mutex> lk;
    FeedLock() {
        if (offload_active()) lk = std::unique_lock<std::mutex>(g_mutex);
    }
};
struct CustomWorldDraw {
    Packet packet;
    std::shared_ptr<const eod::vfs::CustomMap> map;
};
template <typename T>
struct SmallPacketMap {
    std::vector<std::pair<uint32_t, T>> items;
    bool empty() const { return items.empty(); }
    template <typename SpanFn>
    void erase_overlap(uint32_t addr, uint32_t end, SpanFn &&span_bytes) {
        if (items.empty()) return;
        for (size_t i = 0; i < items.size();) {
            const uint32_t a = items[i].first;
            if (a < end && a + span_bytes(items[i].second) > addr) {
                if (i + 1 < items.size()) items[i] = std::move(items.back());
                items.pop_back();
            } else {
                ++i;
            }
        }
    }
    void insert_or_assign(uint32_t addr, T val) {
        for (auto &kv : items) {
            if (kv.first == addr) {
                kv.second = std::move(val);
                return;
            }
        }
        items.emplace_back(addr, std::move(val));
    }
    template <typename Pred>
    bool take(uint32_t addr, Pred &&pred, T &out) {
        if (items.empty()) return false;
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i].first == addr) {
                if (!pred(items[i].second)) return false;
                out = std::move(items[i].second);
                if (i + 1 < items.size()) items[i] = std::move(items.back());
                items.pop_back();
                return true;
            }
        }
        return false;
    }
};
SmallPacketMap<CustomWorldDraw> g_custom_world_packets;
SmallPacketMap<SceneClear> g_scene_clear_packets;
SmallPacketMap<DisplayCopy> g_display_copy_packets;
SmallPacketMap<ShadowPass> g_shadow_pass_packets;
struct Tagged {
    uint32_t end;
    Packet packet;
    bool range;  // any DMA tag in [start, end) (immediate geometry); else the REF to batch + 0x38
    bool retire_world_leaf = false;
    std::shared_ptr<const WorldTextureIndices> world_indices{};
    std::shared_ptr<const DentPart> dent{};
    std::unique_ptr<QueueMaterial> queue_material{};
    std::shared_ptr<Mesh> geometry{};  // immutable transient geometry owned by this DMA range
    bool empty_bypass = false;  // committed DMA packet with 0 drawable triangles (e.g. empty ImmediateBegin/End)
};
// Cache-friendly 2-level chunked sorted flat map (B=64 leaf blocks) + Tagged slot pool.
// Eliminates per-packet std::map heap allocations, RB-tree pointer chasing, and scales O(1)
// with reservation span (large PacketReserve qwc + trim_prev is a single integer write).
struct TagTable {
    static constexpr uint32_t kLeafCap = 64;
    static constexpr uint32_t kLeafHalf = 32;

    struct Leaf {
        uint32_t count = 0;
        uint32_t keys[kLeafCap];
        uint32_t ends[kLeafCap];
        uint32_t slots[kLeafCap];
    };

    struct Slot {
        uint32_t start = 0;
        bool alive = false;
        Tagged val{};
    };

    std::vector<Slot> pool;
    std::vector<uint32_t> free_slots;
    std::vector<uint32_t> block_min;  // first key of each leaf (L1-resident)
    std::vector<Leaf *> leaves;
    std::vector<Leaf *> free_leaves;
    uint32_t live_count = 0;
    uint32_t last_bi = 0;
    uint32_t last_ei = 0;

    TagTable() {
        pool.reserve(4096);
        pool.emplace_back();  // slot 0 unused
        block_min.reserve(128);
        leaves.reserve(128);
    }

    ~TagTable() {
        for (Leaf *l : leaves) delete l;
        for (Leaf *l : free_leaves) delete l;
    }

    bool empty() const { return live_count == 0; }

    Leaf *alloc_leaf() {
        if (!free_leaves.empty()) {
            Leaf *l = free_leaves.back();
            free_leaves.pop_back();
            l->count = 0;
            return l;
        }
        return new Leaf();
    }

    uint32_t alloc_slot(uint32_t addr, Tagged &&val) {
        uint32_t slot = 0;
        if (!free_slots.empty()) {
            slot = free_slots.back();
            free_slots.pop_back();
        } else {
            slot = (uint32_t)pool.size();
            pool.emplace_back();
        }
        Slot &s = pool[slot];
        s.start = addr;
        s.alive = true;
        s.val = std::move(val);
        ++live_count;
        return slot;
    }

    void free_slot(uint32_t slot) {
        Slot &s = pool[slot];
        s.val = Tagged{};
        s.start = 0;
        s.alive = false;
        free_slots.push_back(slot);
        --live_count;
    }

    // Returns index of leaf that could contain addr (or leaves.size() if addr > all keys).
    uint32_t locate_leaf(uint32_t addr) const {
        const uint32_t n = (uint32_t)block_min.size();
        if (n == 0) return 0;
        uint32_t lo = 0, hi = n;
        while (lo < hi) {
            const uint32_t mid = (lo + hi) >> 1;
            if (block_min[mid] <= addr) lo = mid + 1;
            else hi = mid;
        }
        return lo == 0 ? 0 : lo - 1;
    }

    static uint32_t leaf_lower_bound(const Leaf *l, uint32_t addr) {
        uint32_t lo = 0, hi = l->count;
        while (lo < hi) {
            const uint32_t mid = (lo + hi) >> 1;
            if (l->keys[mid] < addr) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    void remove_at(uint32_t bi, uint32_t ei) {
        Leaf *l = leaves[bi];
        free_slot(l->slots[ei]);
        const uint32_t tail = l->count - ei - 1;
        if (tail) {
            std::memmove(l->keys + ei, l->keys + ei + 1, tail * sizeof(uint32_t));
            std::memmove(l->ends + ei, l->ends + ei + 1, tail * sizeof(uint32_t));
            std::memmove(l->slots + ei, l->slots + ei + 1, tail * sizeof(uint32_t));
        }
        --l->count;
        if (l->count == 0) {
            free_leaves.push_back(l);
            leaves.erase(leaves.begin() + bi);
            block_min.erase(block_min.begin() + bi);
        } else if (ei == 0) {
            block_min[bi] = l->keys[0];
        }
    }

    void erase_overlap(uint32_t addr, uint32_t end, bool trim_prev) {
        if (live_count == 0) return;
        uint32_t bi = locate_leaf(addr);
        Leaf *l = leaves[bi];
        uint32_t ei = leaf_lower_bound(l, addr);

        // Check predecessor entry (largest key < addr)
        if (ei > 0) {
            const uint32_t pei = ei - 1;
            if (l->ends[pei] > addr) {
                if (trim_prev) {
                    l->ends[pei] = addr;
                    pool[l->slots[pei]].val.end = addr;
                } else {
                    remove_at(bi, pei);
                    if (bi >= leaves.size()) return;
                    l = leaves[bi];
                    ei = pei;
                }
            }
        } else if (bi > 0) {
            Leaf *pl = leaves[bi - 1];
            const uint32_t pei = pl->count - 1;
            if (pl->ends[pei] > addr) {
                if (trim_prev) {
                    pl->ends[pei] = addr;
                    pool[pl->slots[pei]].val.end = addr;
                } else {
                    const uint32_t prev_blocks = (uint32_t)leaves.size();
                    remove_at(bi - 1, pei);
                    if (leaves.size() < prev_blocks) --bi;
                    if (bi >= leaves.size()) return;
                    l = leaves[bi];
                }
            }
        }

        // Erase all entries with key in [addr, end)
        while (bi < leaves.size()) {
            l = leaves[bi];
            if (ei >= l->count) {
                ++bi;
                ei = 0;
                continue;
            }
            if (l->keys[ei] >= end) break;
            uint32_t erase_end = ei;
            while (erase_end < l->count && l->keys[erase_end] < end) {
                free_slot(l->slots[erase_end]);
                ++erase_end;
            }
            const uint32_t removed = erase_end - ei;
            const uint32_t tail = l->count - erase_end;
            if (tail) {
                std::memmove(l->keys + ei, l->keys + erase_end, tail * sizeof(uint32_t));
                std::memmove(l->ends + ei, l->ends + erase_end, tail * sizeof(uint32_t));
                std::memmove(l->slots + ei, l->slots + erase_end, tail * sizeof(uint32_t));
            }
            l->count -= removed;
            if (l->count == 0) {
                free_leaves.push_back(l);
                leaves.erase(leaves.begin() + bi);
                block_min.erase(block_min.begin() + bi);
                ei = 0;
            } else {
                if (ei == 0) block_min[bi] = l->keys[0];
                if (erase_end == l->count + removed) {
                    ++bi;
                    ei = 0;
                } else {
                    break;
                }
            }
        }
    }

    Tagged &insert(uint32_t addr, Tagged &&val) {
        const uint32_t end_val = val.end;
        if (leaves.empty()) {
            Leaf *l = alloc_leaf();
            const uint32_t slot = alloc_slot(addr, std::move(val));
            l->keys[0] = addr;
            l->ends[0] = end_val;
            l->slots[0] = slot;
            l->count = 1;
            leaves.push_back(l);
            block_min.push_back(addr);
            return pool[slot].val;
        }
        uint32_t bi = locate_leaf(addr);
        Leaf *l = leaves[bi];
        uint32_t ei = leaf_lower_bound(l, addr);
        if (ei < l->count && l->keys[ei] == addr) {
            const uint32_t slot = l->slots[ei];
            l->ends[ei] = end_val;
            pool[slot].val = std::move(val);
            return pool[slot].val;
        }
        if (l->count == kLeafCap) {
            Leaf *r = alloc_leaf();
            const uint32_t move_n = kLeafCap - kLeafHalf;
            std::memcpy(r->keys, l->keys + kLeafHalf, move_n * sizeof(uint32_t));
            std::memcpy(r->ends, l->ends + kLeafHalf, move_n * sizeof(uint32_t));
            std::memcpy(r->slots, l->slots + kLeafHalf, move_n * sizeof(uint32_t));
            r->count = move_n;
            l->count = kLeafHalf;
            leaves.insert(leaves.begin() + bi + 1, r);
            block_min.insert(block_min.begin() + bi + 1, r->keys[0]);
            if (ei > kLeafHalf) {
                ++bi;
                l = r;
                ei -= kLeafHalf;
            }
        }
        const uint32_t slot = alloc_slot(addr, std::move(val));
        const uint32_t tail = l->count - ei;
        if (tail) {
            std::memmove(l->keys + ei + 1, l->keys + ei, tail * sizeof(uint32_t));
            std::memmove(l->ends + ei + 1, l->ends + ei, tail * sizeof(uint32_t));
            std::memmove(l->slots + ei + 1, l->slots + ei, tail * sizeof(uint32_t));
        }
        l->keys[ei] = addr;
        l->ends[ei] = end_val;
        l->slots[ei] = slot;
        ++l->count;
        if (ei == 0) block_min[bi] = addr;
        return pool[slot].val;
    }

    Tagged *find_exact(uint32_t addr) {
        if (live_count == 0) return nullptr;
        const uint32_t bi = locate_leaf(addr);
        const Leaf *l = leaves[bi];
        const uint32_t ei = leaf_lower_bound(l, addr);
        if (ei < l->count && l->keys[ei] == addr) return &pool[l->slots[ei]].val;
        return nullptr;
    }

    void erase_exact(uint32_t addr) {
        if (live_count == 0) return;
        const uint32_t bi = locate_leaf(addr);
        const Leaf *l = leaves[bi];
        const uint32_t ei = leaf_lower_bound(l, addr);
        if (ei < l->count && l->keys[ei] == addr) remove_at(bi, ei);
    }

    Tagged *find_containing(uint32_t tag, uint32_t *out_start = nullptr) {
        if (live_count == 0) return nullptr;
        // Fast O(1) MRU cursor check (vu1_bypass_dma_tag -> vu1_start hits same tag, or sequential next)
        if (last_bi < leaves.size()) {
            const Leaf *cl = leaves[last_bi];
            if (last_ei < cl->count) {
                if (tag >= cl->keys[last_ei] && tag < cl->ends[last_ei]) {
                    if (out_start) *out_start = cl->keys[last_ei];
                    return &pool[cl->slots[last_ei]].val;
                }
                const uint32_t nxt = last_ei + 1;
                if (nxt < cl->count && tag >= cl->keys[nxt] && tag < cl->ends[nxt]) {
                    last_ei = nxt;
                    if (out_start) *out_start = cl->keys[nxt];
                    return &pool[cl->slots[nxt]].val;
                }
            }
        }
        const uint32_t bi = locate_leaf(tag);
        const Leaf *l = leaves[bi];
        if (tag < l->keys[0]) return nullptr;
        // upper_bound(tag) - 1 inside leaf
        uint32_t lo = 0, hi = l->count;
        while (lo < hi) {
            const uint32_t mid = (lo + hi) >> 1;
            if (l->keys[mid] <= tag) lo = mid + 1;
            else hi = mid;
        }
        if (lo == 0) return nullptr;
        const uint32_t ei = lo - 1;
        if (tag < l->ends[ei]) {
            last_bi = bi;
            last_ei = ei;
            if (out_start) *out_start = l->keys[ei];
            return &pool[l->slots[ei]].val;
        }
        return nullptr;
    }

    template <typename Fn>
    void for_each(Fn &&fn) const {
        for (size_t i = 1; i < pool.size(); ++i) {
            if (pool[i].alive) fn(pool[i].start, pool[i].val);
        }
    }
};
TagTable g_tags;                       // batch packet start -> record; latest writer wins
std::vector<Mesh *> g_new_meshes;      // decoded, not yet in the GS stream

// An immediate draw can reserve several DMA ranges. Keep their keys until
// End so closing one HUD/effect draw never walks every resident world tag.
// A subsequent reservation can overwrite an address before End, so validate
// the current mesh identity under g_mutex on every lookup.
struct TransientTags {
    std::vector<uint32_t> starts;

    void finish(const Packet &packet, bool committed, const std::shared_ptr<Mesh> &geometry) {
        for (uint32_t address : starts) {
            Tagged *t = g_tags.find_exact(address);
            if (!t || !t->range || t->packet.mesh != packet.mesh) continue;
            if (!committed) {
                g_tags.erase_exact(address);
            } else if (!geometry || geometry->indices.empty()) {
                t->empty_bypass = true;
                t->packet.mesh = 0;
            } else {
                t->packet.itop = packet.itop;
                t->geometry = geometry;
            }
        }
        starts.clear();
    }
};
TransientTags g_water_tags, g_flare_tags, g_imm_tags, g_particle_tags, g_sprite_tags;

// ---- EE state ----
bool g_in_object = false;
Packet g_current;
std::shared_ptr<Mesh> g_current_geometry;
std::shared_ptr<const DentPart> g_current_dent;
uint64_t g_frame_vb = ~0ull;
uint32_t g_serial = 0;
// counters (EE frame)
uint32_t g_records = 0, g_tagged = 0, g_meshes_decoded = 0, g_mesh_fail = 0;

// ---- EE state: track world (0x358BD0) and water (0x325728) ----
constexpr uint32_t kImmBeginRa = 0x3614CC;      // reserve in 0x361468 (immediate geometry begin)
constexpr uint32_t kImmVertexRa = 0x3617E4;     // reserve in 0x361708 (next chunk)
constexpr uint32_t kImmMoreRa = 0x364DF0;       // reserve in 0x364D18 (strip continuation)
constexpr uint32_t kPartReserveRa = 0x364034;   // reserve in 0x363FF8 (particles)
constexpr uint32_t kSpriteReserveRa = 0x364584; // reserve in 0x364548 (simple effect sprites)
constexpr uint32_t kAtlasReserveRa = 0x3642F4;  // reserve in 0x3642B8 (atlas effect sprites)
constexpr uint32_t kMlist = 0x4D6F10;           // the mlist 0x358BD0 draws (set by 0x3582B8)
constexpr uint32_t kMaterialPacket = 0x4D7C54;  // material packet 0x35BA10 sends (sun quad for 0x6A)
bool g_in_water = false;
bool g_in_flare = false;
bool g_in_shadow = false;
bool g_in_particle = false;
bool g_in_sprite = false;
bool g_in_imm = false;
bool g_imm_cockpit = false;
bool g_imm_hud = false;
int32_t g_shadow_intensity = 0;
Packet g_shadow_cam;
int32_t g_world_pass = 0;
struct WorldLeaf {
    uint32_t address;
    Packet packet;
    std::shared_ptr<Mesh> geometry;
};
std::vector<WorldLeaf> g_leaves;  // this texture record's REFs, until its commit
Packet g_water;
std::shared_ptr<Mesh> g_water_mesh;
Packet g_flare;
std::shared_ptr<Mesh> g_flare_mesh;
Packet g_particle;
std::shared_ptr<Mesh> g_particle_mesh;
float g_particle_scale = 0.0f;
uint32_t g_particle_count = 0;
bool g_particle_alpha_set = false;
Packet g_sprite;
std::shared_ptr<Mesh> g_sprite_mesh;
uint32_t g_sprite_count = 0;
bool g_sprite_alpha_set = false;
Packet g_imm;
std::shared_ptr<Mesh> g_imm_mesh;
bool g_imm_alpha_set = false;
// counters (EE frame)
struct WorldCounts {
    uint32_t passes = 0, leaves = 0, facing = 0, no_quad = 0, nomesh = 0, dropped_records = 0, dropped_leaves = 0;
    uint32_t water_draws = 0, water_vertices = 0, water_tris = 0;
    uint32_t shadow_batches = 0, shadow_inside_skips = 0, flare_draws = 0, flare_vertices = 0, flare_tris = 0;
    uint32_t particle_draws = 0, particle_quads = 0, sprite_draws = 0, sprite_quads = 0;
    uint32_t imm_draws = 0, imm_verts = 0, imm_tris = 0, cockpit_draws = 0, sphere_imm_draws = 0, hud_draws = 0;
};
WorldCounts g_wc;

// ---- EE state: VU1 uploads and skinning (stage R3) ----
constexpr uint32_t kVuQwords = 1024;            // VU1 data memory
struct Upload {
    uint32_t qword = 0, comps = 0, count = 0;
    uint64_t frame = 0;
    std::vector<uint32_t> data;                 // count * comps words, as the packet carries them
};
std::unordered_map<uint32_t, Upload> g_uploads;  // packet -> upload (the latest build of that packet)
uint32_t g_vu[kVuQwords][4];                     // the bone qwords as the uploads in effect left them
uint32_t g_vu_from[kVuQwords];                   // packet that wrote each qword (0 = none yet)
uint8_t  g_vu_comps[kVuQwords];                  // component count (3=dent/quad, 4=bone matrix) of last write
uint32_t g_applied = 0;                          // material packet last applied
uint64_t g_applied_frame = ~0ull;
struct SkinCounts {
    uint32_t records = 0, posed = 0, undented = 0, matrix = 0, offset = 0, facing = 0, no_upload = 0;
    uint32_t uploads = 0, palettes = 0, dents = 0, quads = 0, uncovered = 0;
};
SkinCounts g_sc;
struct SkinTotals {
    uint64_t pose_checks = 0, pose_words = 0, pose_mismatch = 0;
};
SkinTotals g_st;
void apply_material();
std::shared_ptr<Mesh> posed_mesh(CacheEntry &c, const Packet &p);
std::shared_ptr<Mesh> facing_queue_mesh(const CacheEntry &c, uint32_t batch);

// ---- VIF1 state ----
uint64_t g_sent_key = ~0ull;  // (frame << 32 | serial) of the record whose kicks are being sent
bool g_obj_active = false;

uint64_t log_every() {
    static const uint64_t n = [] {
        const char *e = std::getenv("EOD_NATIVE_LOG");
        return e ? std::strtoull(e, nullptr, 10) : 300ull;
    }();
    return n;
}

bool read_guest(void *, uint64_t addr, void *dst, size_t n) {
    ee_read_block((uint32_t)addr, dst, (uint32_t)n);
    return true;
}

// The record's batch as a mesh id, decoding it when it is new or its data changed.
// World parts (track.grf, prelit V4-5) decode with raw strip winding (fix_winding = false); they
// are drawn without culling.
uint32_t mesh_for(uint32_t batch, uint64_t vb, bool world = false, CacheEntry **entry = nullptr) {
    CacheDmSlot &dm = g_cache_dm[(batch >> 4) & kCacheDmMask];
    CacheEntry *cp = (dm.batch == batch) ? dm.entry : nullptr;
    if (!cp) {
        if (g_cache.bucket_count() < 8192) g_cache.reserve(8192);
        cp = &g_cache[batch];
        dm.batch = batch;
        dm.entry = cp;
    }
    CacheEntry &c = *cp;
    if (entry) *entry = &c;
    if (c.checked == vb && c.id) return c.id;
    const uint64_t tgen = world ? g_track_gen.load(std::memory_order_acquire) : 0;
    const uint32_t qwc = MEM_LW(batch + 0x34);
    if (qwc == 0 || qwc > 0x10000) return 0;
    if (world && tgen != 0 && c.world_track_gen == tgen && c.id && c.world_qwc == qwc &&
        c.facing.empty() && c.skin.empty()) {
        c.checked = vb;
        return c.id;
    }
    const uint32_t bytes = 0x38 + qwc * 16;
    const uint32_t phys = batch & 0x1FFFFFFFu;
    const uint8_t *src = nullptr;
    if (phys <= EE_RAM_SIZE && bytes <= EE_RAM_SIZE - phys) {
        src = g_ram + phys;
    } else {
        g_bytes.resize(bytes);
        ee_read_block(batch, g_bytes.data(), bytes);
        src = g_bytes.data();
    }
    const uint64_t h = XXH3_64bits(src, bytes);
    c.checked = vb;
    if (c.id && c.hash == h) return c.id;
    c.base.clear();
    c.indices.clear();
    c.facing.clear();
    c.skin.clear();
    c.dent_qwords_ready = false;
    c.dent_has_matrix = false;
    c.dent_qwords.clear();
    c.posed_cache.clear();
    c.posed_cache_next = 0;
    if (!g_decoder) g_decoder = new vifmesh::Decoder();
    g_scratch.clear();
    vifmesh::Options opt;
    opt.fix_winding = !world;
#ifdef EOD_PLUME
    opt.keep_dent_chunks = !world;
#else
    opt.keep_dent_chunks = !world && queue_dent_check_enabled();
#endif
    opt.keep_shadow_extrusion_faces = true;
    opt.keep_camera_facing_faces = true;
    const vifmesh::Status st = g_decoder->decode_vif(src + 0x38, qwc * 16, g_scratch, opt);
    c.dent.reset();
    if (!g_scratch.dent_chunks.empty())
        c.dent = std::make_shared<const DentPart>(std::move(g_scratch.dent_chunks));
    auto *m = new Mesh();
    m->id = g_next_mesh++;
    m->replaces = c.id;
    m->batch = batch;
    m->skinned = false;
    if (st != vifmesh::Status::Ok) g_mesh_fail++;
    bool has_shadow = false;
    for (size_t bi = 0; bi < g_scratch.batches.size(); bi++) {
        const vifmesh::Batch &b = g_scratch.batches[bi];
        // TEX1.K delta: VU1 `mtir vi1, vf13z` (batch qword 198 z, low 16 bits, signed), kicked when
        // not positive with K = template + z + 1000 (docs/NATIVE_RENDERER.md "Stage R5", A2)
        const int16_t z = (int16_t)(b.q198_zw[0] & 0xFFFF);
        const int32_t delta = (int16_t)(uint16_t)(z + 1000);
        if (bi == 0) {
            m->k_delta = delta;
            m->k_kick = z <= 0;
        } else if (m->k_kick != (z <= 0) || (m->k_kick && m->k_delta != delta)) {
            m->k_mixed = true;
        }
        // one decode, one part: the batch's indices are m->indices[first_index, + index_count)
        if (b.index_count) m->k_runs.push_back({b.first_index, b.index_count, delta, z <= 0});
        if (b.shadow) has_shadow = true;
        if (b.skin != vifmesh::Skin::None) {
            m->skinned = true;
            for (uint32_t v = b.first_vertex; v < b.first_vertex + b.vertex_count; v++) {
                const vifmesh::Vertex &s = g_scratch.vertices[v];
                if (!(s.flags & vifmesh::kHasSkin)) continue;
                SkinVertex k{};
                k.vertex = v;
                k.matrix = b.skin == vifmesh::Skin::Matrix ? 1 : 0;
                for (int j = 0; j < 2; j++) k.bone[j] = s.bone[j], k.weight[j] = s.weight[j];
                k.w = s.pos_w;
                k.has_n = (s.flags & vifmesh::kHasNormal) != 0;
                for (int j = 0; j < 3; j++) k.n[j] = (int8_t)std::lround(std::fmax(-128.0, std::fmin(127.0, (double)s.normal[j] * 127.0)));
                c.skin.push_back(k);
            }
        }
        if (b.program != 0x6A) continue;
        for (uint32_t v = b.first_vertex; v < b.first_vertex + b.vertex_count; v++) {
            const vifmesh::Vertex &s = g_scratch.vertices[v];
            FacingVertex f{v, {4, 4}, {0, 0}};
            if (s.flags & vifmesh::kHasAux) {
                for (int k = 0; k < 2; k++) {
                    const int corner = (int)s.aux[k] + 143 - 0xAC;  // lq 143(vi5): qword 143 + bone
                    f.corner[k] = corner >= 0 && corner < 4 ? (uint8_t)corner : 4;
                    f.weight[k] = (float)s.aux[2 + k] / 256.0f;  // V4-8 offset 32768.0f: lane - 32768
                }
            }
            c.facing.push_back(f);
        }
    }
    m->vertices.resize(g_scratch.vertices.size());
    for (size_t i = 0; i < g_scratch.vertices.size(); i++) {
        const vifmesh::Vertex &s = g_scratch.vertices[i];
        Vertex &d = m->vertices[i];
        std::memcpy(d.p, s.pos, 12);
        std::memcpy(d.uv, s.uv, 8);
        if (s.flags & vifmesh::kHasNormal) {
            for (int k = 0; k < 3; k++)
                d.n[k] = (int8_t)std::lround(std::fmax(-128.0, std::fmin(127.0, (double)s.normal[k] * 127.0)));
            d.n[3] = 1;
        } else {
            d.n[0] = d.n[1] = d.n[2] = d.n[3] = 0;
        }
        std::memcpy(d.c, s.color, 4);
    }
    // indices are part-relative; one part per batch
    m->indices.reserve(g_scratch.indices.size());
    for (const vifmesh::Part &p : g_scratch.parts)
        for (uint32_t i = 0; i < p.index_count; i++)
            m->indices.push_back(p.first_vertex + g_scratch.indices[p.first_index + i]);
    // 2026 Remaster: compute smooth area-weighted vertex normals (with 45-deg crease split) for
    // prelit world geometry (n[3] == 0). Classic ignores n[0..2] when n[3] == 0; Modern uses them
    // to eliminate flat-shaded facets on hills, banked turns and curved walls.
    if (world && m->indices.size() >= 3 && !m->vertices.empty()) {
        const size_t nv = m->vertices.size();
        const size_t nt = m->indices.size() / 3;
        struct FaceN { float x, y, z; };
        std::vector<FaceN> fn(nt);
        std::vector<float> vnx(nv, 0.0f), vny(nv, 0.0f), vnz(nv, 0.0f);
        // Hash coincident positions (quantized to 1 cm) so adjacent strips weld smoothly
        auto pos_key = [](const float p[3]) -> uint64_t {
            const int64_t ix = (int64_t)std::llround(p[0] * 100.0f);
            const int64_t iy = (int64_t)std::llround(p[1] * 100.0f);
            const int64_t iz = (int64_t)std::llround(p[2] * 100.0f);
            return ((uint64_t)(ix & 0x1FFFFF) << 42) | ((uint64_t)(iy & 0x1FFFFF) << 21) | (uint64_t)(iz & 0x1FFFFF);
        };
        std::unordered_map<uint64_t, FaceN> weld;
        weld.reserve(nv);
        for (size_t t = 0; t < nt; ++t) {
            const uint32_t i0 = m->indices[t * 3], i1 = m->indices[t * 3 + 1], i2 = m->indices[t * 3 + 2];
            if (i0 >= nv || i1 >= nv || i2 >= nv) continue;
            const auto &v0 = m->vertices[i0], &v1 = m->vertices[i1], &v2 = m->vertices[i2];
            const float e1x = v1.p[0] - v0.p[0], e1y = v1.p[1] - v0.p[1], e1z = v1.p[2] - v0.p[2];
            const float e2x = v2.p[0] - v0.p[0], e2y = v2.p[1] - v0.p[1], e2z = v2.p[2] - v0.p[2];
            const float nx = e1y * e2z - e1z * e2y;
            const float ny = e1z * e2x - e1x * e2z;
            const float nz = e1x * e2y - e1y * e2x;
            fn[t] = {nx, ny, nz};
            const uint32_t idx[3] = {i0, i1, i2};
            for (uint32_t vi : idx) {
                vnx[vi] += nx; vny[vi] += ny; vnz[vi] += nz;
                auto &w = weld[pos_key(m->vertices[vi].p)];
                // Flip-consistent accumulation if strip winding alternates
                const float d = w.x * nx + w.y * ny + w.z * nz;
                const float s = (d < 0.0f) ? -1.0f : 1.0f;
                w.x += nx * s; w.y += ny * s; w.z += nz * s;
            }
        }
        for (size_t vi = 0; vi < nv; ++vi) {
            Vertex &v = m->vertices[vi];
            if (v.n[3] != 0) continue;
            const float l_loc = std::sqrt(vnx[vi] * vnx[vi] + vny[vi] * vny[vi] + vnz[vi] * vnz[vi]);
            if (l_loc < 1e-6f) continue;
            const float lx = vnx[vi] / l_loc, ly = vny[vi] / l_loc, lz = vnz[vi] / l_loc;
            const auto it = weld.find(pos_key(v.p));
            float rx = lx, ry = ly, rz = lz;
            if (it != weld.end()) {
                const float lw = std::sqrt(it->second.x * it->second.x + it->second.y * it->second.y + it->second.z * it->second.z);
                if (lw > 1e-6f) {
                    const float wx = it->second.x / lw, wy = it->second.y / lw, wz = it->second.z / lw;
                    const float cos_a = std::fabs(lx * wx + ly * wy + lz * wz);
                    // Only smooth across angles < 45 deg (preserve sharp 90-deg curbs, hay bales, walls!)
                    if (cos_a > 0.707f) {
                        const float s = (lx * wx + ly * wy + lz * wz) < 0.0f ? -1.0f : 1.0f;
                        rx = wx * s; ry = wy * s; rz = wz * s;
                    }
                }
            }
            v.n[0] = (int8_t)std::lround(std::fmax(-127.0f, std::fmin(127.0f, rx * 127.0f)));
            v.n[1] = (int8_t)std::lround(std::fmax(-127.0f, std::fmin(127.0f, ry * 127.0f)));
            v.n[2] = (int8_t)std::lround(std::fmax(-127.0f, std::fmin(127.0f, rz * 127.0f)));
        }
    }
    c.hash = h;
    c.id = m->id;
    c.k_delta = m->k_delta;
    c.k_kick = m->k_kick;
    c.k_mixed = m->k_mixed;
    if (!m->vertices.empty()) {
        for (int k = 0; k < 3; ++k) c.bmin[k] = c.bmax[k] = m->vertices.front().p[k];
        for (const Vertex &v : m->vertices) {
            for (int k = 0; k < 3; ++k) {
                if (v.p[k] < c.bmin[k]) c.bmin[k] = v.p[k];
                if (v.p[k] > c.bmax[k]) c.bmax[k] = v.p[k];
            }
        }
        c.has_bounds = true;
    } else {
        c.has_bounds = false;
    }
    if (world && tgen != 0 && c.facing.empty() && c.skin.empty()) {
        c.world_track_gen = tgen;
        c.world_qwc = qwc;
    } else {
        c.world_track_gen = 0;
        c.world_qwc = 0;
    }
    {
        // the runs must tile the index list (one part, batches in order)
        uint32_t next = 0;
        for (const Mesh::KRun &kr : m->k_runs) next = kr.first == next ? next + kr.count : ~0u;
        if (!m->k_mixed || g_scratch.parts.size() != 1 || next != m->indices.size()) {
            static uint32_t untiled = 0;  // mixed TEX1.K, runs not tiling the indices: drawn with the first K
            if (m->k_mixed && untiled++ < 3)
                std::fprintf(stderr, "[native] batch %08x: TEX1.K runs do not tile its indices (first run's K used)\n", batch);
            m->k_runs.clear();
        }
    }
    c.k_runs = m->k_runs;
    if (!c.facing.empty() || !c.skin.empty() || has_shadow) {
        c.base = m->vertices;
        c.indices = m->indices;
    }
    g_meshes_decoded++;
    {
        FeedLock lk;
        g_new_meshes.push_back(m);
    }
    return c.id;
}

// What the EE submitted per frame, for the GS side's P1 check (take_expected).
using Expect = Expected;
std::mutex g_expect_mutex;
std::map<uint64_t, Expect> g_expect;

void publish_expected() {
    if (g_frame_vb == ~0ull) return;
    std::lock_guard<std::mutex> lk(g_expect_mutex);
    Expect &e = g_expect[g_frame_vb];
    e.world += g_wc.leaves;
    e.water += g_wc.water_draws;
    e.queue += g_records;
    e.shadow += g_wc.shadow_batches;
    e.flare += g_wc.flare_draws;
    e.particle += g_wc.particle_draws;
    e.sprite += g_wc.sprite_draws;
    e.immediate += g_wc.imm_draws + g_wc.sphere_imm_draws;
    e.cockpit += g_wc.cockpit_draws;
    e.hud += g_wc.hud_draws;
}

void roll(uint64_t vb) {
    if (vb == g_frame_vb) return;
    publish_expected();
    if (g_frame_vb != ~0ull && log_every() && (log_every() == 1 || g_frame_vb / log_every() != vb / log_every())) {
        std::fprintf(stderr, "[native] ee vb %llu records %u tagged %u meshes decoded %u (failed %u) cached %zu\n",
                     (unsigned long long)g_frame_vb, g_records, g_tagged, g_meshes_decoded, g_mesh_fail, g_cache.size());
        std::fprintf(stderr,
                     "[native] ee vb %llu world passes %u leaves %u (camera-facing %u, no sun quad %u, no mesh %u) "
                     "dropped (no packet space) records %u leaves %u | water draws %u vertices %u triangles %u | "
                     "shadows %u (camera inside %u) flares %u (verts %u tris %u) | particles %u (%u) sprites %u (%u) imm %u+%u cockpit %u hud %u\n",
                     (unsigned long long)g_frame_vb, g_wc.passes, g_wc.leaves, g_wc.facing, g_wc.no_quad, g_wc.nomesh,
                     g_wc.dropped_records, g_wc.dropped_leaves, g_wc.water_draws, g_wc.water_vertices, g_wc.water_tris,
                     g_wc.shadow_batches, g_wc.shadow_inside_skips, g_wc.flare_draws, g_wc.flare_vertices, g_wc.flare_tris,
                     g_wc.particle_draws, g_wc.particle_quads, g_wc.sprite_draws, g_wc.sprite_quads,
                     g_wc.imm_draws, g_wc.sphere_imm_draws, g_wc.cockpit_draws, g_wc.hud_draws);
    }
    if (g_frame_vb != ~0ull && log_every() && (log_every() == 1 || g_frame_vb / log_every() != vb / log_every())) {
        std::fprintf(stderr,
                     "[native] ee vb %llu skin records %u posed %u (matrix %u, dents %u, undented %u, no upload %u, "
                     "uncovered refs %u) camera-facing queue records %u | uploads %u (palettes %u, dents %u, sun quads %u) "
                     "kept %zu | P2 pose checks %llu words %llu mismatched %llu\n",
                     (unsigned long long)g_frame_vb, g_sc.records, g_sc.posed, g_sc.matrix, g_sc.offset, g_sc.undented,
                     g_sc.no_upload, g_sc.uncovered, g_sc.facing, g_sc.uploads, g_sc.palettes, g_sc.dents, g_sc.quads,
                     g_uploads.size(), (unsigned long long)g_st.pose_checks, (unsigned long long)g_st.pose_words,
                     (unsigned long long)g_st.pose_mismatch);
    }
    if (g_frame_vb != ~0ull) {
        // uploads are rebuilt every frame; packets not rebuilt for 16 vblanks are released
        for (auto it = g_uploads.begin(); it != g_uploads.end();)
            it = it->second.frame + 16 < vb ? g_uploads.erase(it) : std::next(it);
        limit_note("native VU1 upload packets", g_uploads.size(), 0, 0);
    }
    g_sc = SkinCounts();
    g_frame_vb = vb;
    g_serial = g_records = g_tagged = 0;
    g_meshes_decoded = g_mesh_fail = 0;
    g_wc = WorldCounts();
}

// Fog state as the decompiled setters left it (src/native_fog.cpp). Initial values: 0x360E18.
struct FogState {
    uint32_t flags = 0;            // *0x4D8BC8 before the first 0x365540 (bit 3 clear either way)
    uint32_t fogcol = 0xFF;        // 0x360E18: *0x4D8B80 = 0xFF
    float range[3] = {200.0f, 1000.0f, 0.5f};  // 0x360E18: 0x43480000, 0x447A0000, 0x3F000000
};
FogState g_fog;

// Texture LOD and blend state as the decompiled setters left it (src/native_texstate.cpp).
// Initial values: 0x360E18 / 0x365578 (sel 1, K 0, MXL 1, bias 1.0 -> (int)(16 - 1000) = -984).
struct TexState {
    int32_t k = 0;
    uint32_t mxl = 1, bias_k = 0xFC28FC28u, blend_sel = 1;
};
TexState g_tex;

// The camera packet inputs (0x35B3D0) as they are now.
void fill_camera(Packet &p) {
    p.editor_environment = g_editor_environment;
    p.fge = (g_fog.flags >> 3) & 1;  // 0x3620A8: PRIM.FGE = (flags & 8) << 2
    p.flags = g_fog.flags;
    p.blend_sel = g_tex.blend_sel;
    p.tex_k = g_tex.k;
    p.tex_mxl = g_tex.mxl;
    p.bias_k = g_tex.bias_k;
    p.fogcol = g_fog.fogcol & 0xFFFFFF;
    for (int i = 0; i < 3; i++) p.fog_range[i] = g_fog.range[i];
    for (int i = 0; i < 9; i++) p.rotation[i] = rf(kCameraRotation + 4u * (uint32_t)i);
    for (int i = 0; i < 3; i++) p.position[i] = rf(kCameraPosition + 4u * (uint32_t)i);
    for (int i = 0; i < 4; i++) p.viewport[i] = rf(kViewport + 4u * (uint32_t)i);
    p.near_z = rf(kNear);
    {
        // the GS 1 / Q is the native screen w / fw, fw = *0x4D7C1C * width * 0.5 (0x35B3D0 fVar7):
        // measured (EOD_NATIVE_QCHECK) to 5 digits on every textured vertex checked
        const float fw = rf(kFovScale) * rf(kViewport + 8) * 0.5f;
        p.w_scale = fw > 0.0f ? 1.0f / fw : 1.0f;
    }
    p.far_z = rf(kFar);
    p.fov_scale = rf(kFovScale);
    p.aspect = rf(kAspect);
}

// The model matrix and colours of a matrix packet (0x35CD28; layout as scene_tap::object).
void read_matrix_packet(uint32_t packet, Packet &p) {
    std::memset(p.model, 0, sizeof p.model);
    if (!packet) {
        p.model[0] = p.model[5] = p.model[10] = 1;
        return;
    }
    for (int row = 0; row < 3; ++row)
        for (int c = 0; c < 4; ++c) p.model[row * 4 + c] = rf(packet + 0x10 + 16u * (uint32_t)c + 4u * (uint32_t)row);
    for (int i = 0; i < 4; i++) {
        p.colour_a[i] = rf(packet + 0x50 + 4u * (uint32_t)i);
        p.colour_b[i] = rf(packet + 0x60 + 4u * (uint32_t)i);
        p.light[i] = rf(packet + 0x70 + 4u * (uint32_t)i);
    }
}

// Once per mlist (EOD_NATIVE_WORLD_LIST=1): which display objects each pass calls (vtable +0x14).
void describe_mlist(uint32_t fp) {
    static std::vector<uint32_t> seen;
    for (uint32_t s : seen)
        if (s == fp) return;
    seen.push_back(fp);
    const uint32_t list = MEM_LW(fp + 0x90);
    for (uint32_t pass = 0; pass < 5; pass++) {
        const uint32_t pr = fp + 0x38 + pass * 16;
        const int32_t tf = (int32_t)MEM_LW(pr), te = (int32_t)MEM_LW(pr + 4);
        const int32_t of = (int32_t)MEM_LW(pr + 8), oe = (int32_t)MEM_LW(pr + 12);
        std::map<uint32_t, uint32_t> fns;
        for (int32_t k = of; k < oe && k - of < 4096; k++) {
            const uint32_t obj = MEM_LW(list + 4u * (uint32_t)k);
            fns[obj ? MEM_LW(MEM_LW(obj) + 0x14) : 0]++;
        }
        std::string s;
        for (auto &f : fns) {
            char t[32];
            std::snprintf(t, sizeof t, " %06x:%u", f.first, f.second);
            s += t;
        }
        std::fprintf(stderr, "[native] world mlist %08x pass %u texture records %d..%d objects %d..%d draw fns:%s\n", fp,
                     pass, tf, te, of, oe, s.c_str());
        // the texture name of each record's first part (4SPS +8)
        std::string names;
        for (int32_t r = tf; r < te && r - tf < 512; r++) {
            const uint32_t rec = MEM_LW(fp + 0x34) + (uint32_t)r * 0x1C;
            const uint32_t part = MEM_LW(MEM_LW(fp + 0x2C) + MEM_LW(rec + 0x14) * 12 + 8);
            char n[17] = {};
            for (int k = 0; k < 16 && part; k++) n[k] = (char)MEM_LB(part + 8 + (uint32_t)k);
            names += " ";
            names += n;
        }
        std::fprintf(stderr, "[native] world mlist %08x pass %u textures:%s\n", fp, pass, names.c_str());
    }
}

}  // namespace

float bits_f(uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

void screen_matrix(const Packet &p, double a[4][4], bool vu_rounding) {
    // 0x35B3D0, in its single-precision order
    const float n = p.near_z, f = p.far_z, w = p.viewport[2], h = p.viewport[3];
    const float fw = p.fov_scale * w * 0.5f;                                      // q5 x, y scale
    const float cx = p.viewport[0] + 2047.9375f + w * 0.5f - 320.0f;              // screen centre
    const float cy = p.viewport[1] + 2047.9375f + h * 0.5f - 224.0f;
    const float sy = bits_f(0xBF6EEEF0u) / p.aspect;                              // -0.9333 / aspect
    const float zk = f * n * bits_f(0x477FDB00u) / (f - n);                       // depth: zk / z + zb
    const float zb = (n * bits_f(0xC77FDC00u) + f) / (f - n);
    if (vu_rounding) {
        // VU1 setup 0x0000 rounds V * M before multiplying by P. The double-precision
        // (P * V) * M reconstruction can shift vertices across GS 12.4 fixed-point boundaries.
        float vm[3][4];
        for (int r = 0; r < 3; r++) {
            const float *rot = &p.rotation[r * 3];
            const float t = -(rot[0] * p.position[0] + rot[1] * p.position[1] + rot[2] * p.position[2]);
            for (int c = 0; c < 4; c++)
                vm[r][c] = rot[0] * p.model[c] + rot[1] * p.model[4 + c] + rot[2] * p.model[8 + c];
            vm[r][3] += t;
        }
        const float yf = sy * fw;
        for (int c = 0; c < 4; c++) {
            a[0][c] = fw * vm[0][c] + cx * vm[2][c];
            a[1][c] = yf * vm[1][c] + cy * vm[2][c];
            a[2][c] = zb * vm[2][c] + (c == 3 ? zk : 0.0f);
            a[3][c] = vm[2][c];
        }
        return;
    }
    // view: R (x - c), rows of R at 0x3E57A8
    double V[4][4] = {};
    for (int r = 0; r < 3; r++) {
        double t = 0;
        for (int c = 0; c < 3; c++) {
            V[r][c] = p.rotation[r * 3 + c];
            t += (double)p.rotation[r * 3 + c] * p.position[c];
        }
        V[r][3] = -t;
    }
    V[3][3] = 1;
    // viewport x projection (q5..8): x' = fw x + cx z, y' = sy fw y + cy z, z' = zk + zb z, w' = z
    const double P[4][4] = {{fw, 0, cx, 0}, {0, (double)sy * fw, cy, 0}, {0, 0, zb, zk}, {0, 0, 1, 0}};
    double M[4][4] = {};
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++) M[r][c] = p.model[r * 4 + c];
    M[3][3] = 1;
    double PV[4][4];
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            PV[r][c] = 0;
            for (int k = 0; k < 4; k++) PV[r][c] += P[r][k] * V[k][c];
        }
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            a[r][c] = 0;
            for (int k = 0; k < 4; k++) a[r][c] += PV[r][k] * M[k][c];
        }
}

void ee_environment_world(bool drawing) {
    g_editor_environment = false;
#ifdef EOD_PLUME
    if (drawing && enabled()) {
        if (const auto *settings = environment_override())
            g_editor_environment = matches_loaded_graf(*settings);
    }
#else
    (void)drawing;
#endif
}

void ee_frame_begin() {
    if (!enabled()) return;
    roll(kernel_vblank_count());
}

void ee_object(uint32_t batch) {
    if (!enabled()) return;
    const uint64_t vb = kernel_vblank_count();
    if (g_frame_vb == ~0ull) roll(vb);
    const scene_tap::Object *o = scene_tap::last_object();
    Packet &p = g_current;
    std::memset(&p, 0, sizeof p);
    p.frame = g_frame_vb;  // frames run from one FrameBegin in a new vblank to the next (as EOD_RENDER_TRACE)
    p.serial = g_serial++;
    p.batch = batch;
    if (o) {
        std::memcpy(p.model, o->model, sizeof p.model);
        std::memcpy(p.colour_a, o->colour_a, 16);
        std::memcpy(p.colour_b, o->colour_b, 16);
        std::memcpy(p.light, o->light, 16);
        p.texture_key = o->texture_key;
        p.layer = o->layer;
    } else {
        p.model[0] = p.model[5] = p.model[10] = 1;
    }
    fill_camera(p);
    CacheEntry *c = nullptr;
    p.mesh = mesh_for(p.batch, vb, false, &c);
    g_current_dent = c && p.mesh ? c->dent : nullptr;
    g_current_geometry.reset();
    if (c && p.mesh && !c->skin.empty()) g_current_geometry = posed_mesh(*c, p);
    else if (c && p.mesh && !c->facing.empty()) g_current_geometry = facing_queue_mesh(*c, p.batch);
    if (g_current_geometry) p.mesh = g_current_geometry->id;
    g_records++;
    g_in_object = true;
}

void ee_object_end() {
    g_in_object = false;
    g_current_dent.reset();
    g_current_geometry.reset();
}

namespace {
std::unique_ptr<QueueMaterial> queue_material(const Packet &p, const DentPart &chunks);
}

void ee_packet_reserved(uint32_t addr, uint32_t qwc, uint32_t ra, const SceneClear *clear) {
    if (!addr) return;
    const bool batch = g_in_object && ra == kBatchPacketRa;
    const bool is_imm_ra = (ra == kImmBeginRa || ra == kImmVertexRa || ra == kImmMoreRa);
    const bool water = g_in_water && is_imm_ra;
    const bool flare = !water && g_in_flare && is_imm_ra;
    const bool imm = !water && !flare && g_in_imm && is_imm_ra;
    const bool part = g_in_particle && ra == kPartReserveRa;
    const bool spr = g_in_sprite && (ra == kSpriteReserveRa || ra == kAtlasReserveRa);
    const uint32_t end = addr + (qwc ? qwc : 1) * 16;
    FeedLock lk;
    if (!g_custom_world_packets.empty())
        g_custom_world_packets.erase_overlap(addr, end, [](const CustomWorldDraw &) { return 16u; });
    if (!g_scene_clear_packets.empty())
        g_scene_clear_packets.erase_overlap(addr, end, [](const SceneClear &sc) {
            return (scene_clear_qwc(sc.target) + 1u) * 16u;
        });
    if (clear) g_scene_clear_packets.insert_or_assign(addr, *clear);
    if (!g_display_copy_packets.empty())
        g_display_copy_packets.erase_overlap(addr, end, [](const DisplayCopy &) {
            return (kDisplayCopyDirectQwc + 1u) * 16u;
        });
    if (shadow_pass_enabled() && !diff_in_original_side()) {
        if (!g_shadow_pass_packets.empty())
            g_shadow_pass_packets.erase_overlap(addr, end, [](const ShadowPass &sp) {
                return (shadow_direct_qwc(sp) + 1u) * 16u;
            });
        const ShadowPass pass = shadow_reservation(ra, qwc);
        if (pass != ShadowPass::None) g_shadow_pass_packets.insert_or_assign(addr, pass);
    }
    if (!batch && !water && !flare && !imm && !part && !spr && g_tags.empty()) return;
    // trim or drop older entries this range overlaps (trimming preserves a committed packet whose
    // unused reserved tail was reclaimed by the next PacketReserve at `addr > prev->first`)
    g_tags.erase_overlap(addr, end, true);
    if (water) {  // every VU1 start under this packet's DMA tags draws the water surface
        g_tags.insert(addr, Tagged{end, g_water, true});
        g_water_tags.starts.push_back(addr);
        return;
    }
    if (flare) {  // every VU1 start under this packet's DMA tags draws the flare bucket
        g_tags.insert(addr, Tagged{end, g_flare, true});
        g_flare_tags.starts.push_back(addr);
        return;
    }
    if (imm) {  // general immediate geometry or cockpit quad
        g_tags.insert(addr, Tagged{end, g_imm, true});
        g_imm_tags.starts.push_back(addr);
        return;
    }
    if (part) {  // particle stream
        g_tags.insert(addr, Tagged{end, g_particle, true});
        g_particle_tags.starts.push_back(addr);
        return;
    }
    if (spr) {  // simple or atlas effect sprite stream
        g_tags.insert(addr, Tagged{end, g_sprite, true});
        g_sprite_tags.starts.push_back(addr);
        return;
    }
    if (!batch) return;  // any other packet there replaces a record's tag
    auto &tag = g_tags.insert(addr, Tagged{end, g_current, false, false, {}, g_current_dent});
    tag.geometry = g_current_geometry;
    if (tag.dent && tag.dent->size() >= 4)
        tag.queue_material = queue_material(tag.packet, *tag.dent);
    g_tagged++;
}

bool take_scene_clear(uint32_t dma_tag, uint32_t qwc, SceneClear &clear) {
    if ((qwc != kSceneClearDirectQwc && qwc != 6) || !scene_clear_enabled()) return false;
    FeedLock lk;
    return g_scene_clear_packets.take(dma_tag, [&](const SceneClear &sc) {
        return qwc == scene_clear_qwc(sc.target);
    }, clear);
}

void ee_tag_display_copy(uint32_t addr, const DisplayCopy &copy) {
    FeedLock lk;
    g_display_copy_packets.insert_or_assign(addr, copy);
}

bool take_display_copy(uint32_t dma_tag, uint32_t qwc, DisplayCopy &copy) {
    if (qwc != kDisplayCopyDirectQwc || !display_copy_enabled()) return false;
    FeedLock lk;
    return g_display_copy_packets.take(dma_tag, [](const DisplayCopy &) { return true; }, copy);
}

ShadowPass take_shadow_pass(uint32_t dma_tag, uint32_t qwc) {
    if ((qwc != kShadowPrepareDirectQwc && qwc != shadow_composite_qwc(640) &&
         qwc != shadow_composite_qwc(320)) || !shadow_pass_enabled())
        return ShadowPass::None;
    FeedLock lk;
    ShadowPass pass = ShadowPass::None;
    if (!g_shadow_pass_packets.take(dma_tag, [&](const ShadowPass &sp) {
        return shadow_direct_qwc(sp) == qwc;
    }, pass))
        return ShadowPass::None;
    return pass;
}

// ---- track world (0x358BD0, src/native_world.cpp) --------------------------------------------
void ee_world_pass(int32_t pass, uint32_t) {
    if (!enabled()) return;
    roll(kernel_vblank_count());
#ifdef EOD_TRACY
    // Trace the first world view in a frame, before secondary cameras can replace it.
    static uint64_t last_camera_frame = ~0ull;
    if (last_camera_frame != g_frame_vb) {
        last_camera_frame = g_frame_vb;
        const uint32_t participants = ee_r32(0x48522C);
        for (uint32_t slot = 0; participants <= 20 && slot < participants; ++slot) {
            const uint32_t car = ee_r32(0x447458 + slot * 4);
            if (!car || (car & 3) || car > EE_RAM_SIZE - 0x1C34 || ee_r32(car + 0x1E0) != 0x50) continue;
            const float camera_y = rf(kCameraPosition + 4);
            const float car_y = rf(car + 0x8C);
            TracyPlot("Player car height", double(car_y));
            TracyPlot("World camera height", double(camera_y));
            TracyPlot("Camera above player", double(camera_y - car_y));
            EOD_PLOT("Player camera view", ee_r32(0x48CB8C));
            static const bool log = std::getenv("EOD_CAMERA_MOTION_LOG") != nullptr;
            if (log) std::fprintf(stderr, "[camera-motion] vb=%llu car=%.4f,%.4f,%.4f camera=%.4f,%.4f,%.4f view=%u\n",
                                  (unsigned long long)g_frame_vb, rf(car + 0x88), car_y, rf(car + 0x90),
                                  rf(kCameraPosition), camera_y, rf(kCameraPosition + 8), ee_r32(0x48CB8C));
            break;
        }
    }
#endif
    update_track_gen();
    g_world_pass = pass;
    g_leaves.clear();
    g_wc.passes++;
    static const bool describe = std::getenv("EOD_NATIVE_WORLD_LIST") != nullptr;
    if (describe && MEM_LW(kMlist)) describe_mlist(MEM_LW(kMlist));
}

void ee_custom_world(uint32_t tag, std::shared_ptr<const eod::vfs::CustomMap> map) {
    static std::weak_ptr<const eod::vfs::CustomMap> last_map;
    static uint32_t mesh_id;
    if (last_map.lock() != map) {
        last_map = map;
        mesh_id = g_next_mesh++;
    }
    if (enabled()) roll(kernel_vblank_count());
    Packet p{};
    p.kind = KIND_WORLD;
    p.mesh = mesh_id;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.itop = 0x80;
    p.texture_key = p.layer = -1;
    p.model[0] = p.model[5] = p.model[10] = 1.0f;
    fill_camera(p);
    p.flags = 0x2C0; // opaque colour, depth test and depth write
    p.fge = 0;
    FeedLock lock;
    g_custom_world_packets.insert_or_assign(tag, {p, std::move(map)});
    if (enabled()) ++g_wc.leaves;
}

void vif_custom_world(uint32_t tag) {
    CustomWorldDraw draw;
    {
        FeedLock lock;
        if (!g_custom_world_packets.take(tag, [](const CustomWorldDraw &) { return true; }, draw)) return;
    }
    // Upload once per selected map, even if several split-screen cameras draw it.
    static uint32_t last_mesh;
    if (last_mesh != draw.packet.mesh) {
        auto mesh = std::make_unique<Mesh>();
        mesh->id = draw.packet.mesh;
        mesh->replaces = last_mesh;
        mesh->vertices.resize(draw.map->vertices.size());
        for (size_t i = 0; i < mesh->vertices.size(); ++i) {
            Vertex &v = mesh->vertices[i];
            std::copy_n(draw.map->vertices[i].data(), 3, v.p);
            for (int c = 0; c < 3; ++c) {
                const float color = i < draw.map->colors.size() ? draw.map->colors[i][c] : 1.f;
                v.c[c] = uint8_t(std::lround(std::clamp(color, 0.f, 1.f) * 255.f));
            }
            v.c[3] = 0x80;
        }
        mesh->indices = draw.map->indices;
        last_mesh = mesh->id;
        Mesh *owned = mesh.release();
        post(CMD_CUSTOM_WORLD_MESH, &owned, sizeof owned);
    }
    post(CMD_CUSTOM_WORLD, &draw.packet, sizeof draw.packet);
}

void ee_world_pass_end() {
    g_leaves.clear();
    if (g_leaves.capacity() > 4096) g_leaves.shrink_to_fit();  // released when unused
}

namespace {
// The sun quad corners (VU1 qwords 0xAC..0xAF) from the material packet 0x35BA10 sends with the
// world packet (0x34C1F0 -> 0x35CBD8 -> 0x35A810(p, 4, 0x1D, 3, 4): V3-32 x4 to 0x8F + 0x1D).
bool sun_quad(float c[4][3], uint32_t &alpha) {
    const uint32_t p = MEM_LW(kMaterialPacket);
    if (!p || p >= 0x2000000) return false;
    const uint32_t unpack = MEM_LW(p + 4);
    if ((unpack & 0x6F0003FFu) != (0x68000000u | ((0x8Fu + 0x1Du) & 0x3FF)) || ((unpack >> 16) & 0xFF) != 4) return false;
    for (int k = 0; k < 4; k++)
        for (int i = 0; i < 3; i++) c[k][i] = rf(p + 8 + 12u * (uint32_t)k + 4u * (uint32_t)i);
    alpha = MEM_LW(p + 8 + 8) & 0xFF;  // mfir.w of corner a's z: the low byte 0x80 the EE wrote
    return true;
}

// A camera-facing part as this view sees it: a transient mesh (released by the GS after use).
std::shared_ptr<Mesh> facing_mesh(const CacheEntry &c, uint32_t part, uint32_t &alpha) {
    float q[4][3];
    if (!sun_quad(q, alpha)) {
        g_wc.no_quad++;
        return {};
    }
    auto m = std::make_shared<Mesh>();
    m->id = g_next_mesh++;
    m->replaces = 0;
    m->batch = part;
    m->skinned = false;
    m->transient = true;
    m->vertices = c.base;
    copy_k(m.get(), c);
    m->indices = c.indices;
    for (const FacingVertex &f : c.facing) {
        Vertex &v = m->vertices[f.vertex];
        for (int k = 0; k < 2; k++)
            if (f.corner[k] < 4)
                for (int i = 0; i < 3; i++) v.p[i] += f.weight[k] * q[f.corner[k]][i];
    }
    return m;
}
}  // namespace

namespace {
// The material packet in effect (*(0x4D7C54): set by 0x35DDC8 for a queue record, by 0x34C1F0 for
// the world passes) is the last upload the DMA chain sends VU1 before the next batch (0x35BA10 REFs
// it). Its words go into the model of the VU1 bone qwords.
void apply_material() {
    const uint32_t m = MEM_LW(kMaterialPacket);
    if (m == g_applied && g_applied_frame == g_frame_vb) return;
    g_applied = m;
    g_applied_frame = g_frame_vb;
    auto it = g_uploads.find(m);
    if (it == g_uploads.end()) return;
    const Upload &u = it->second;
    for (uint32_t i = 0; i < u.count; i++) {
        const uint32_t q = (u.qword + i) % kVuQwords;
        for (uint32_t c = 0; c < 4; c++) g_vu[q][c] = c < u.comps ? u.data[i * u.comps + c] : 0;
        g_vu_from[q] = m;
        g_vu_comps[q] = (uint8_t)u.comps;
    }
}

inline float vf(uint32_t q, int c) {
    float f;
    std::memcpy(&f, &g_vu[q % kVuQwords][c], 4);
    return f;
}

// EOD_NATIVE_SKIN_CHECK=1: the bone qwords each posed record used, compared on the VIF1 thread with
// what VU1 holds when the record's program starts (verification only; the feed never reads VU1).
bool skin_check() {
    static const bool on = [] {
        const char *e = std::getenv("EOD_NATIVE_SKIN_CHECK");
        return e && *e && *e != '0';
    }();
    return on;
}
struct UsedQwords {
    std::vector<std::pair<uint32_t, std::array<uint32_t, 3>>> q;  // qword, xyz the host used
};
std::mutex g_used_mutex;
std::map<uint64_t, UsedQwords> g_used;  // (frame << 32 | serial) -> qwords

// A skinned batch as this record poses it: a transient mesh, or the bind-pose mesh when every dent
// it reads is zero (p + 0 = p).
std::shared_ptr<Mesh> posed_mesh(CacheEntry &c, const Packet &p) {
    apply_material();
    g_sc.records++;
    if (!g_uploads.count(g_applied)) g_sc.no_upload++;
    if (!c.dent_qwords_ready) {
        c.dent_qwords_ready = true;
        c.dent_has_matrix = false;
        c.dent_qwords.clear();
        for (const SkinVertex &k : c.skin) {
            if (k.matrix) {
                c.dent_has_matrix = true;
                c.dent_qwords.clear();
                break;
            }
            for (int j = 0; j < 2; j++) {
                c.dent_qwords.push_back((k.bone[j] + 143u) % kVuQwords);
            }
        }
        if (!c.dent_qwords.empty()) {
            std::sort(c.dent_qwords.begin(), c.dent_qwords.end());
            c.dent_qwords.erase(std::unique(c.dent_qwords.begin(), c.dent_qwords.end()), c.dent_qwords.end());
        }
    }
    bool any = false, matrix = c.dent_has_matrix;
    uint64_t dent_hash = 0;
    static std::vector<uint32_t> dent_key_words;
    const bool can_cache_dent = !matrix && !skin_check() && !look_modern() && !c.dent_qwords.empty();
    if (can_cache_dent) {
        const size_t nq = c.dent_qwords.size();
        dent_key_words.resize(nq * 3);
        uint32_t *kw = dent_key_words.data();
        for (size_t qi = 0; qi < nq; ++qi) {
            const uint32_t q = c.dent_qwords[qi];
            if (!g_vu_from[q]) g_sc.uncovered++;
            if (g_vu_comps[q] == 3) {
                const uint32_t w0 = g_vu[q][0], w1 = g_vu[q][1], w2 = g_vu[q][2];
                kw[qi * 3 + 0] = w0;
                kw[qi * 3 + 1] = w1;
                kw[qi * 3 + 2] = w2;
                if ((w0 | w1 | w2) & 0x7FFFFFFFu) any = true;
            } else {
                kw[qi * 3 + 0] = 0;
                kw[qi * 3 + 1] = 0;
                kw[qi * 3 + 2] = 0;
            }
        }
        if (!any) {
            g_sc.undented++;
            return {};
        }
        dent_hash = XXH3_64bits(kw, nq * 3 * sizeof(uint32_t));
        for (const auto &ce : c.posed_cache) {
            if (ce.hash == dent_hash && ce.words.size() == nq * 3 &&
                std::memcmp(ce.words.data(), kw, nq * 3 * sizeof(uint32_t)) == 0) {
                g_sc.offset++;
                g_sc.posed++;
                return ce.mesh;
            }
        }
    } else if (!matrix) {
        for (const SkinVertex &k : c.skin) {
            for (int j = 0; j < 2; j++) {
                const uint32_t q = (k.bone[j] + 143u) % kVuQwords;
                if (!g_vu_from[q]) g_sc.uncovered++;
                if ((g_vu[q][0] | g_vu[q][1] | g_vu[q][2]) & 0x7FFFFFFFu) any = true;
            }
        }
        if (!any) {
            g_sc.undented++;
            return {};
        }
    }
    auto m = std::make_shared<Mesh>();
    m->id = g_next_mesh++;
    m->replaces = 0;
    m->batch = p.batch;
    m->skinned = true;
    m->transient = true;
    m->posed = true;
    m->bind = c.id;
    m->vertices = c.base;
    copy_k(m.get(), c);
    m->indices = c.indices;
    UsedQwords used;
    auto note = [&](uint32_t q) {
        if (!skin_check()) return;
        q %= kVuQwords;
        for (auto &u : used.q)
            if (u.first == q) return;
        used.q.push_back({q, {g_vu[q][0], g_vu[q][1], g_vu[q][2]}});
    };
    // Matrix palettes: each bone's 4 qwords read once per pose, not per vertex (was the hottest
    // loop in ee_object). `uncovered` now counts per bone, not per vertex.
    static float bone_rows[kVuQwords][4][3];
    static uint32_t bone_gen[kVuQwords];
    static uint32_t gen = 0;
    if (++gen == 0) std::memset(bone_gen, 0, sizeof bone_gen), gen = 1;
    auto bone = [&](uint32_t b) -> const float (*)[3] {
        const uint32_t s = b % kVuQwords;
        if (bone_gen[s] != gen) {
            bone_gen[s] = gen;
            for (uint32_t cc = 0; cc < 4; cc++) {
                note(b + cc);
                if (!g_vu_from[(b + cc) % kVuQwords]) g_sc.uncovered++;
                for (int i = 0; i < 3; i++) bone_rows[s][cc][i] = vf(b + cc, i);
            }
        }
        return bone_rows[s];
    };
    for (const SkinVertex &k : c.skin) {
        Vertex &v = m->vertices[k.vertex];
        const float x = v.p[0], y = v.p[1], z = v.p[2], w = k.w;
        float out[3];
        if (k.matrix) {
            float P[2][3], N[2][3];
            for (int j = 0; j < 2; j++) {
                const float (*r)[3] = bone(k.bone[j] + 144u);
                // mulax / madday / maddaz / maddw: c0 x + c1 y + c2 z + c3 w
                for (int i = 0; i < 3; i++) {
                    P[j][i] = r[0][i] * x + r[1][i] * y + r[2][i] * z + r[3][i] * w;
                    N[j][i] = r[0][i] * (k.n[0] / 128.0f) + r[1][i] * (k.n[1] / 128.0f) +
                              r[2][i] * (k.n[2] / 128.0f);
                }
            }
            // mulaz / maddw: wa Pa + wb Pb
            for (int i = 0; i < 3; i++) out[i] = P[0][i] * k.weight[0] + P[1][i] * k.weight[1];
            if (k.has_n)
                for (int i = 0; i < 3; i++) {
                    const float n = (N[0][i] * k.weight[0] + N[1][i] * k.weight[1]) * 128.0f;
                    v.n[i] = (int8_t)std::lround(std::fmax(-128.0f, std::fmin(127.0f, n)));
                }
        } else {
            const uint32_t a = (k.bone[0] + 143u) % kVuQwords, b = (k.bone[1] + 143u) % kVuQwords;
            note(a);
            note(b);
            // mulaz / maddaw / maddw: wa D[a] + wb D[b] + p * 1
            // Guard against stale 4x4 bone-palette floats left in qwords 0x90.. when a detached
            // panel or non-dented sub-mesh draws without a fresh V3-32 dent upload.
            const bool va_ok = (g_vu_comps[a] == 3);
            const bool vb_ok = (g_vu_comps[b] == 3);
            for (int i = 0; i < 3; i++) {
                float da = va_ok ? vf(a, i) : 0.0f;
                float db = vb_ok ? vf(b, i) : 0.0f;
                if (!std::isfinite(da) || std::fabs(da) > 2.5f) da = 0.0f;
                if (!std::isfinite(db) || std::fabs(db) > 2.5f) db = 0.0f;
                out[i] = da * k.weight[0] + db * k.weight[1] + v.p[i];
            }
        }
        // the program projects (x, y, z, w) with the raw w lane: the same point is (x, y, z) / w
        const float iw = (w != 0.0f && w != 1.0f) ? 1.0f / w : 1.0f;
        for (int i = 0; i < 3; i++) v.p[i] = out[i] * iw;
    }
    // 2026 Remaster: recompute surface normals on dented car panels directly from the deformed
    // triangle geometry so crumpled hoods, doors and fenders catch crisp specular creases and reflections.
    if (!matrix && look_modern() && m->indices.size() >= 3) {
        const size_t nv = m->vertices.size();
        std::vector<float> nx(nv, 0.0f), ny(nv, 0.0f), nz(nv, 0.0f);
        for (size_t t = 0; t + 2 < m->indices.size(); t += 3) {
            const uint32_t i0 = m->indices[t], i1 = m->indices[t + 1], i2 = m->indices[t + 2];
            if (i0 >= nv || i1 >= nv || i2 >= nv) continue;
            const auto &v0 = m->vertices[i0], &v1 = m->vertices[i1], &v2 = m->vertices[i2];
            const float e1x = v1.p[0] - v0.p[0], e1y = v1.p[1] - v0.p[1], e1z = v1.p[2] - v0.p[2];
            const float e2x = v2.p[0] - v0.p[0], e2y = v2.p[1] - v0.p[1], e2z = v2.p[2] - v0.p[2];
            const float fnx = e1y * e2z - e1z * e2y;
            const float fny = e1z * e2x - e1x * e2z;
            const float fnz = e1x * e2y - e1y * e2x;
            const uint32_t idx[3] = {i0, i1, i2};
            for (uint32_t vi : idx) {
                const auto &orig = c.base[vi];
                if (orig.n[3] == 0) continue;
                const float d = fnx * orig.n[0] + fny * orig.n[1] + fnz * orig.n[2];
                const float s = d < 0.0f ? -1.0f : 1.0f;
                nx[vi] += fnx * s;
                ny[vi] += fny * s;
                nz[vi] += fnz * s;
            }
        }
        for (size_t vi = 0; vi < nv; ++vi) {
            Vertex &v = m->vertices[vi];
            if (v.n[3] == 0) continue;
            const auto &orig = c.base[vi];
            const float dx = v.p[0] - orig.p[0], dy = v.p[1] - orig.p[1], dz = v.p[2] - orig.p[2];
            const float disp2 = dx * dx + dy * dy + dz * dz;
            if (disp2 < 1e-5f) continue;
            const float len = std::sqrt(nx[vi] * nx[vi] + ny[vi] * ny[vi] + nz[vi] * nz[vi]);
            if (len < 1e-6f) continue;
            const float blend = std::fmin(1.0f, std::sqrt(disp2) * 12.0f);
            const float ox = orig.n[0] / 127.0f, oy = orig.n[1] / 127.0f, oz = orig.n[2] / 127.0f;
            float rx = ox * (1.0f - blend) + (nx[vi] / len) * blend;
            float ry = oy * (1.0f - blend) + (ny[vi] / len) * blend;
            float rz = oz * (1.0f - blend) + (nz[vi] / len) * blend;
            const float rlen = std::sqrt(rx * rx + ry * ry + rz * rz);
            if (rlen > 1e-6f) {
                v.n[0] = (int8_t)std::lround(std::fmax(-127.0f, std::fmin(127.0f, (rx / rlen) * 127.0f)));
                v.n[1] = (int8_t)std::lround(std::fmax(-127.0f, std::fmin(127.0f, (ry / rlen) * 127.0f)));
                v.n[2] = (int8_t)std::lround(std::fmax(-127.0f, std::fmin(127.0f, (rz / rlen) * 127.0f)));
            }
        }
    }
    if (matrix) g_sc.matrix++;
    else g_sc.offset++;
    g_sc.posed++;
    if (can_cache_dent) {
        constexpr size_t kMaxPosedCache = 24;
        CacheEntry::PosedDentCache entry{dent_hash, dent_key_words, m};
        if (c.posed_cache.size() < kMaxPosedCache) {
            c.posed_cache.push_back(std::move(entry));
        } else {
            c.posed_cache[c.posed_cache_next % kMaxPosedCache] = std::move(entry);
            c.posed_cache_next++;
        }
    }
    if (skin_check()) {
        std::lock_guard<std::mutex> lk(g_used_mutex);
        g_used[p.frame << 32 | p.serial] = std::move(used);
        while (g_used.size() > 65536) g_used.erase(g_used.begin());
    }
    return m;
}

// A camera-facing batch (VU1 0x350) drawn through the queue: corners from the bone qwords in effect.
std::shared_ptr<Mesh> facing_queue_mesh(const CacheEntry &c, uint32_t batch) {
    apply_material();
    auto m = std::make_shared<Mesh>();
    m->id = g_next_mesh++;
    m->replaces = 0;
    m->batch = batch;
    m->skinned = false;
    m->transient = true;
    m->vertices = c.base;
    copy_k(m.get(), c);
    m->indices = c.indices;
    for (const FacingVertex &f : c.facing) {
        Vertex &v = m->vertices[f.vertex];
        for (int k = 0; k < 2; k++)
            if (f.corner[k] < 4)
                for (int i = 0; i < 3; i++) v.p[i] += f.weight[k] * vf(0xACu + f.corner[k], i);
    }
    g_sc.facing++;
    return m;
}
}  // namespace

void ee_vu1_upload(uint32_t packet, uint32_t qword, uint32_t comps, uint32_t count, uint32_t src) {
    if (!enabled() || !packet) return;
    Upload &u = g_uploads[packet];
    u.qword = qword;
    u.comps = comps;
    u.count = count;
    u.frame = kernel_vblank_count();
    u.data.resize((size_t)count * comps);
    for (uint32_t i = 0; i < count * comps; i++) u.data[i] = MEM_LW(src + 4 * i);
    if (packet == g_applied) g_applied = 0;  // rebuilt: apply it again when it is in effect
    g_sc.uploads++;
    if (comps == 4) g_sc.palettes++;
    else if (qword == 0x90) g_sc.dents++;
    else if (qword == 0xAC) g_sc.quads++;
}

void ee_pose_check(uint32_t packet, uint32_t bones, uint32_t count) {
    if (!skin_check() || !enabled()) return;
    auto it = g_uploads.find(packet);
    if (it == g_uploads.end()) return;
    const Upload &u = it->second;
    g_st.pose_checks++;
    for (uint32_t b = 0; b < count; b++)
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t c = 0; c < 4; c++) {
                // the fed qword r of bone b against row r of the 3x4 pose matrix (w: 0, 0, 0, 1)
                const size_t i = ((size_t)b * 4 + r) * 4 + c;
                const uint32_t fed = i < u.data.size() ? u.data[i] : ~0u;
                const uint32_t pose = c < 3 ? MEM_LW(bones + b * 0x30 + r * 12 + c * 4) : (r == 3 ? 0x3F800000u : 0u);
                g_st.pose_words++;
                if (fed != pose) g_st.pose_mismatch++;
            }
}

static WorldTextureBinding g_world_texture;
static std::shared_ptr<const WorldTextureIndices> g_world_indices;

static std::shared_ptr<const WorldTextureIndices> snapshot_world_indices(uint32_t texture, uint32_t levels) {
    static const bool enabled = [] {
        const char *value = std::getenv("EOD_NATIVE_WORLD_INDICES");
        return (!value || value[0] != '0') || std::getenv("EOD_NATIVE_WORLD_INDICES_CHECK");
    }();
    if (!enabled) return {};

    // Own a version of each load. A relocated heap address is reusable across tracks.
    uint32_t source[kWorldTextureLevels];
    for (uint32_t level = 0; level < levels; ++level) {
        const uint32_t bytes = world_texture_index_bytes(level + 1) - world_texture_index_bytes(level);
        source[level] = ee_r32(texture + 0x24 + 4 * level);
        if (!source[level] || (source[level] & 15) || source[level] > EE_RAM_SIZE - bytes) return {};
    }
    struct WorldSnapshotEntry {
        uint64_t last_use = 0;
        std::shared_ptr<const WorldTextureIndices> indices;
    };
    static uint64_t use_seq = 0;
    static std::unordered_map<uint32_t, WorldSnapshotEntry> snapshots;
    if (snapshots.size() >= 4096 && !snapshots.count(texture)) {
        auto oldest = snapshots.begin();
        for (auto it = snapshots.begin(); it != snapshots.end(); ++it) {
            if (it->second.last_use < oldest->second.last_use) oldest = it;
        }
        snapshots.erase(oldest);
    }
    auto &slot = snapshots[texture];
    slot.last_use = ++use_seq;
    auto &cached = slot.indices;
    if (cached && cached->levels == levels) {
        bool equal = true;
        for (uint32_t level = 0; level < levels && equal; ++level) {
            const uint32_t offset = world_texture_index_bytes(level);
            const uint32_t bytes = world_texture_index_bytes(level + 1) - offset;
            equal = !std::memcmp(cached->data + offset, g_ram + source[level], bytes);
        }
        if (equal) return cached;
    }
    static uint64_t next_version = 0;
    auto snapshot = std::make_shared<WorldTextureIndices>();
    snapshot->version = ++next_version;
    snapshot->levels = levels;
    for (uint32_t level = 0; level < levels; ++level) {
        const uint32_t offset = world_texture_index_bytes(level);
        const uint32_t end = world_texture_index_bytes(level + 1);
        std::memcpy(snapshot->data + offset, g_ram + source[level], end - offset);
        snapshot->mip_hashes[level] = XXH3_64bits(snapshot->data, end);
    }
    cached = snapshot;
    return snapshot;
}


namespace {

// Map the CT32 transfer words to the original linear eight-bit asset bytes.
struct QueueIndexLayout {
    std::array<uint16_t, queue_texture_offset(kQueueTextureLevels)> lanes{};
    bool valid = false;

    QueueIndexLayout() {
        std::array<uint16_t, kQueueTextureWidth * kQueueTextureHeight / 4> words;
        for (uint32_t l = 0; l < kQueueTextureLevels; ++l) {
            const uint32_t width = kQueueTextureWidth >> l, height = kQueueTextureHeight >> l;
            const auto first = queue_texture_offset(l);
            if (height < 32) {
                for (uint32_t i = 0; i < width * height; ++i) lanes[first + i] = uint16_t(first + i);
                continue;
            }
            const uint32_t transfer_width = width / 2, transfer_height = height / 2;
            const uint32_t pitch = (transfer_width + 63) / 64;
            words.fill(UINT16_MAX);
            for (uint32_t y = 0; y < transfer_height; ++y)
                for (uint32_t x = 0; x < transfer_width; ++x) {
                    const uint32_t word = gs::addr32(x, y, 0, pitch);
                    if (word >= words.size()) return;
                    words[word] = uint16_t(first + 4 * (y * transfer_width + x));
                }
            for (uint32_t y = 0; y < height; ++y)
                for (uint32_t x = 0; x < width; ++x) {
                    const uint32_t address = gs::addr8(x, y, 0, (width + 63) / 64);
                    const uint32_t word = address / 4;
                    if (word >= words.size() || words[word] == UINT16_MAX) return;
                    lanes[first + y * width + x] = uint16_t(words[word] + (address & 3));
                }
        }
        valid = true;
    }
};

DrawSurface queue_draw_surface() {
    return {
        (ee_r32(0x4D8B90) & 0x1FF) * 32,
        (ee_r32(0x4D8B98) >> 6) & 0x3F,
        ee_r32(0x4D8B94) & 0x3F,
        0,
        (ee_r32(0x4D8BD0) & 0x1FF) * 32,
        (ee_r32(0x4D8BD4) & 0xF) | 0x30,
        {int32_t(ee_r32(0x4D8B9C) & 0x7FF), int32_t(ee_r32(0x4D8BA4) & 0x7FF),
         int32_t(ee_r32(0x4D8BA0) & 0x7FF), int32_t(ee_r32(0x4D8BA8) & 0x7FF)},
        0x6BFF, 0x71FF,
    };
}

uint32_t queue_triangles(const vifmesh::DentChunk &chunk) {
    return std::count_if(chunk.vertices.begin() + 2, chunk.vertices.end(),
                         [](const auto &v) { return !(v.adc & 0x8000); });
}

std::unique_ptr<QueueMaterial> queue_material(const Packet &p, const DentPart &chunks) {
    EOD_TRACE_ZONE("native_feed.queue_material");
#ifndef EOD_PLUME
    (void)p;
    (void)chunks;
    return {};
#else
    if (!p.mesh || p.flags != 0x6C0 || p.texture_key < 0 || ee_r32(0x4D8BC8) != 0x6C0 ||
        ee_r32(0x4D2D38) != uint32_t(p.texture_key))
        return {};
    const uint32_t table = ee_r32(0x4D2D30);
    constexpr uint32_t stride = 0x44;
    if (!table || table >= EE_RAM_SIZE || uint32_t(p.texture_key) >= (EE_RAM_SIZE - table) / stride)
        return {};
    const uint32_t entry = table + uint32_t(p.texture_key) * stride;
    uint32_t texture = ee_r32(entry + 0x38);
    if (!texture) texture = ee_r32(entry + 0x18);
    if (!texture || texture > EE_RAM_SIZE - 0x44 || (texture & 3) ||
        MEM_LB(texture + 0x0C) || ee_r32(texture + 0x10) != 4 || ee_r32(texture + 0x14) != 0 ||
        ee_r32(texture + 0x18) != 0x00070008 || MEM_LB(texture + 0x1C) != kQueueTextureLevels)
        return {};
    const uint32_t palette = ee_r32(texture + 0x40);
    if (!palette || palette > EE_RAM_SIZE - 256 * sizeof(uint32_t) || (palette & 3)) return {};
    const uint32_t next_bank = ee_r32(0x3E5820);
    if (next_bank >= 2) return {};
    uint32_t base = ee_r32(0x4D7D64 + (1 - next_bank) * 12);
    if (base >= 0x4000) return {};
    static const QueueIndexLayout layout;
    if (!layout.valid) fatal("invalid queue PSMT8 transfer layout");

    struct Snapshot {
        uint64_t last_frame = ~0ull;
        uint64_t fingerprint = 0;
        uint32_t entry = 0;
        uint32_t palette = 0;
        uint8_t function = 0xFF;
        std::array<uint32_t, kQueueTextureLevels> sources{};
        std::shared_ptr<const QueueTexture> decoded;
    };
    static std::unordered_map<uint32_t, Snapshot> snapshots;
    std::array<uint32_t, kQueueTextureLevels> sources;
    std::array<uint16_t, kQueueTextureLevels> bases;
    for (uint32_t l = 0; l < kQueueTextureLevels; ++l) {
        const uint32_t bytes = queue_texture_offset(l + 1) - queue_texture_offset(l);
        sources[l] = ee_r32(texture + 0x24 + 4 * l);
        if (!sources[l] || (sources[l] & 15) || sources[l] > EE_RAM_SIZE - bytes) return {};
        bases[l] = uint16_t(base & 0x3FFF);
        base += (bytes + 255) / 256;
    }
    const uint8_t function = ee_r32(texture + 8) ? 3 : 0;
    if (snapshots.size() >= 4096 && !snapshots.count(texture)) {
        auto oldest = snapshots.begin();
        for (auto it = snapshots.begin(); it != snapshots.end(); ++it) {
            if (it->second.last_frame < oldest->second.last_frame) oldest = it;
        }
        snapshots.erase(oldest);
    }
    auto &snapshot = snapshots[texture];
    const bool same_binding = snapshot.decoded && snapshot.entry == entry &&
                              snapshot.palette == palette && snapshot.function == function &&
                              snapshot.sources == sources;
    bool equal = same_binding && snapshot.last_frame == p.frame;
    uint64_t fp = snapshot.fingerprint;
    if (!equal) {
        auto mix_u64 = [](uint64_t h, uint64_t v) -> uint64_t {
            h ^= v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
            return h * 0x100000001B3ull;
        };
        fp = 0x9E3779B97F4A7C15ull;
        fp = mix_u64(fp, (uint64_t(entry) << 32) | texture);
        fp = mix_u64(fp, (uint64_t(palette) << 32) | (uint32_t(function) << 16) | kQueueTextureLevels);
        fp = mix_u64(fp, (uint64_t(ee_r32(texture + 0x10)) << 32) | ee_r32(texture + 0x18));
        for (uint32_t l = 0; l < kQueueTextureLevels; ++l) fp = mix_u64(fp, sources[l]);
        // Fast O(1) strided sample: 16 uint64 words across the 1024-byte palette
        const uint8_t *pal_ptr = g_ram + palette;
        for (uint32_t i = 0; i < 16; ++i) {
            uint64_t w = 0;
            std::memcpy(&w, pal_ptr + i * 64, sizeof(w));
            fp = mix_u64(fp, w);
        }
        // Fast O(1) strided sample: 32 uint64 words across 32 KB mip0 + head/tail words of mip1..mip5
        const uint8_t *mip0_ptr = g_ram + sources[0];
        for (uint32_t i = 0; i < 32; ++i) {
            uint64_t w = 0;
            std::memcpy(&w, mip0_ptr + i * 1024 + ((i * 24) & 56), sizeof(w));
            fp = mix_u64(fp, w);
        }
        for (uint32_t l = 1; l < kQueueTextureLevels; ++l) {
            const uint32_t bytes = queue_texture_offset(l + 1) - queue_texture_offset(l);
            uint64_t w0 = 0, w1 = 0;
            std::memcpy(&w0, g_ram + sources[l], sizeof(w0));
            std::memcpy(&w1, g_ram + sources[l] + bytes - sizeof(w1), sizeof(w1));
            fp = mix_u64(fp, w0 ^ w1);
        }
        equal = same_binding && snapshot.fingerprint == fp;
    }
    if (!equal) {
        auto decoded = std::make_shared<QueueTexture>();
        for (uint32_t i = 0; i < decoded->colors.size(); ++i) {
            const uint32_t index = (i & ~0x18u) | ((i & 8u) << 1) | ((i & 16u) >> 1);
            decoded->colors[i] = ee_r32(palette + 4 * index);
        }
        decoded->function = function;
        decoded->palette_hash = 0x9E3779B97F4A7C15ull;
        for (uint32_t color : decoded->colors) {
            decoded->palette_hash = (decoded->palette_hash ^ color) * 0x100000001B3ull;
            decoded->palette_hash ^= decoded->palette_hash >> 29;
        }
        for (uint32_t l = 0; l < kQueueTextureLevels; ++l) {
            const uint32_t begin = queue_texture_offset(l);
            const uint32_t end = queue_texture_offset(l + 1);
            const uint8_t *src = g_ram + sources[l];
            for (uint32_t i = begin; i < end; ++i)
                decoded->indices[i] = src[layout.lanes[i] - begin];
        }
        decoded->content_hash = XXH3_64bits(decoded->indices.data(), decoded->indices.size());
        snapshot.decoded = std::move(decoded);
        snapshot.fingerprint = fp;
        snapshot.entry = entry;
        snapshot.palette = palette;
        snapshot.function = function;
        snapshot.sources = sources;
    }
    snapshot.last_frame = p.frame;
    auto material = std::make_unique<QueueMaterial>();
    material->texture = snapshot.decoded;
    material->bases = bases;
    material->surface = queue_draw_surface();
    if (!chunks.front().ordered || int16_t(chunks.front().texture_k) > 0 || !queue_triangles(chunks.front()) ||
        std::any_of(chunks.begin() + 1, chunks.end(), [](const auto &chunk) {
            return int16_t(chunk.texture_k) <= 0;
        }))
        return material;
    for (const auto &chunk : chunks) material->triangles += queue_triangles(chunk);
    material->bias = uint32_t(p.tex_k + int16_t(chunks.front().texture_k) + 1000) & 0xFFF;
    if (material->bias & 0x800) material->bias -= 0x1000;
    const DrawSurface &d = material->surface;
    // The token for a previous draw is reusable only for the same geometry,
    // material, target, scissor and ordered LOD state.
    const uint32_t surface[] = {d.color_base, d.color_pitch, d.color_format, d.color_mask,
        d.depth_base, d.depth_format, uint32_t(d.scissor[0]), uint32_t(d.scissor[1]),
        uint32_t(d.scissor[2]), uint32_t(d.scissor[3]), d.origin_x, d.origin_y};
    const uint64_t key[] = {p.mesh, snapshot.decoded->content_hash, snapshot.decoded->palette_hash,
        uint32_t(material->bias), XXH3_64bits(surface, sizeof surface), function};
    struct ReadyEntry {
        uint64_t last_frame = 0;
        std::shared_ptr<QueueReady> token;
    };
    static std::unordered_map<uint64_t, ReadyEntry> ready;
    const uint64_t id = XXH3_64bits(key, sizeof key);
    if (ready.size() >= 16384 && !ready.count(id)) {
        auto oldest = ready.begin();
        for (auto it = ready.begin(); it != ready.end(); ++it) {
            if (it->second.last_frame < oldest->second.last_frame) oldest = it;
        }
        ready.erase(oldest);
    }
    auto &entry_ready = ready[id];
    entry_ready.last_frame = p.frame;
    if (!entry_ready.token) entry_ready.token = std::make_shared<QueueReady>();
    material->readiness = entry_ready.token;
    return material;
#endif
}

}  // namespace

void ee_world_material(int32_t slot) {
    g_world_texture = {};
    g_world_indices.reset();
    if (!enabled() || slot < 0 || ee_r32(0x4D2D38) != uint32_t(slot)) return;
    const uint32_t table = ee_r32(0x4D2D30);
    constexpr uint32_t stride = 0x44;
    if (!table || table >= EE_RAM_SIZE || uint32_t(slot) >= (EE_RAM_SIZE - table) / stride) return;
    const uint32_t entry = table + uint32_t(slot) * stride;
    uint32_t texture = ee_r32(entry + 0x38);
    if (!texture) texture = ee_r32(entry + 0x18);
    if (!texture || texture > EE_RAM_SIZE - 0x44 || (texture & 3)) return;
    if (MEM_LB(texture + 0xC) || ee_r32(texture + 0x10) != 8 || ee_r32(texture + 0x14) != 0 ||
        ee_r32(texture + 0x18) != 0x00070007)
        return;
    const uint32_t levels = MEM_LB(texture + 0x1C);
    const uint32_t palette = ee_r32(texture + 0x40);
    if (!levels || levels > 7 || !palette || palette > EE_RAM_SIZE - 24 * sizeof(uint32_t) || (palette & 3))
        return;

    const uint32_t next_bank = ee_r32(0x3E5820);
    if (next_bank >= 2) return;
    // 0x35F4F4 selected this bank and 0x35F57C advanced the cursor.
    uint32_t base = ee_r32(0x4D7D64 + (1 - next_bank) * 12);
    if (base >= 0x4000) return;
    for (uint32_t level = 0; level < levels; ++level) {
        const uint32_t side = 128u >> level;
        g_world_texture.bases[level] = uint16_t(base & 0x3FFF);
        g_world_texture.pitches[level] = uint8_t((side + 63) / 64);
        base += (side * side + 511) / 512;  // 0x35F350: 4-bit image in 256-byte blocks
    }
    g_world_texture.levels = uint8_t(levels);
    g_world_texture.function = ee_r32(texture + 8) ? 3 : 0;
    uint64_t hash = 0x9E3779B97F4A7C15ull;
    for (uint32_t i = 0; i < 16; ++i) {
        const uint32_t color = ee_r32(palette + 4 * (i + (i & 8)));
        g_world_texture.colors[i] = color;
        hash = (hash ^ color) * 0x100000001B3ull;
        hash ^= hash >> 29;
    }
    g_world_texture.hash = hash;
    g_world_indices = snapshot_world_indices(texture, levels);
    if (g_world_indices) g_world_texture.index_version = g_world_indices->version;
}

void ee_world_leaf(uint32_t ref_qword, uint32_t part, uint32_t matrix_packet, uint32_t itop) {
    if (!enabled()) return;
    apply_material();  // WorldPacketBegin (0x35BA10) sent the material in effect before these REFs
    const uint64_t vb = kernel_vblank_count();
    Packet p;
    std::memset(&p, 0, sizeof p);
    read_matrix_packet(matrix_packet, p);
    p.kind = KIND_WORLD;
    p.pass = (uint32_t)g_world_pass;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.batch = part;
    p.itop = itop;  // ITOP the EE wrote in the REF's VIF codes (vertex alpha = its low byte)
    p.texture_key = -1;
    p.layer = -1;
    fill_camera(p);
    if (itop == 0x80) p.world_texture = g_world_texture;
    // The world packet's 0x35BA10 call has committed these EE render-state
    // inputs through 0x3620A8. Bases here use the renderer's 256-byte units.
    p.world_surface = {
        (ee_r32(0x4D8B90) & 0x1FF) * 32,
        (ee_r32(0x4D8B98) >> 6) & 0x3F,
        ee_r32(0x4D8B94) & 0x3F,
        0,
        (ee_r32(0x4D8BD0) & 0x1FF) * 32,
        (ee_r32(0x4D8BD4) & 0xF) | 0x30,
        {int32_t(ee_r32(0x4D8B9C) & 0x7FF), int32_t(ee_r32(0x4D8BA4) & 0x7FF),
         int32_t(ee_r32(0x4D8BA0) & 0x7FF), int32_t(ee_r32(0x4D8BA8) & 0x7FF)},
        0x6BFF, 0x71FF,
    };
    CacheEntry *c = nullptr;
    p.mesh = mesh_for(part, vb, true, &c);
    if (p.mesh && c && c->k_kick && !c->k_mixed)
        p.world_lod = {uint16_t(p.tex_k + c->k_delta), uint8_t(p.tex_mxl & 7), true};
    if (!p.mesh) g_wc.nomesh++;
    std::shared_ptr<Mesh> geometry;
    if (c && !c->facing.empty() && p.mesh) {
        uint32_t alpha = 0x80;
        geometry = facing_mesh(*c, part, alpha);
        if (geometry) p.mesh = geometry->id;
        p.itop = (itop & ~0xFFu) | alpha;
        g_wc.facing++;
    }
    g_leaves.push_back({ref_qword, p, std::move(geometry)});
}

// The texture record's packet commit: its REFs are what VIF1 will read; tag each with its leaf.
void ee_world_record(bool committed) {
    if (!enabled()) return;
    if (!committed) {
        g_wc.dropped_records++;
        g_wc.dropped_leaves += (uint32_t)g_leaves.size();
        g_leaves.clear();
        return;
    }
    static const char *retire = std::getenv("EOD_NATIVE_WORLD_RETIRE");
    const bool retire_enabled = (!retire || retire[0] != '0') && !diff_in_original_side();
    FeedLock lk;
    for (auto &l : g_leaves) {
        const uint32_t a = l.address;
        g_tags.erase_overlap(a, a + 16, false);
        const Packet &leaf = l.packet;
        const bool eligible = retire_enabled && leaf.itop == 0x80 && leaf.mesh != 0;
        Tagged &t = g_tags.insert(a, Tagged{a + 16, leaf, false, eligible,
                                            leaf.world_texture.index_version ? g_world_indices : nullptr});
        t.geometry = std::move(l.geometry);
        g_wc.leaves++;
    }
    g_leaves.clear();
}

// ---- water surface (0x325728): immediate geometry 0x35DF10 / 0x361708 / 0x361BC8 -------------
// begin runs before ImmediateBegin, so the packets it reserves are the water's
void ee_water_begin(uint32_t surface) {
    if (!enabled()) return;
    roll(kernel_vblank_count());
    Packet &p = g_water;
    std::memset(&p, 0, sizeof p);
    read_matrix_packet(MEM_LW(0x4D7C48), p);  // the matrix packet in effect (0x35E018)
    p.kind = KIND_WATER;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.batch = surface;
    p.pass = g_wc.water_draws;  // the water draw's order in this EE frame: in split screen, the view
    p.itop = 0x200;  // 0x361468 writes ITOP 0x200 (0x04000200) before MSCAL 0x4E
    p.texture_key = (int32_t)MEM_LW(surface + 0x3C);
    p.layer = -1;
    fill_camera(p);
    g_water_mesh = std::make_shared<Mesh>();
    g_water_mesh->id = g_next_mesh++;
    g_water_mesh->replaces = 0;
    g_water_mesh->batch = surface;
    g_water_mesh->skinned = false;
    g_water_mesh->transient = true;
    p.mesh = g_water_mesh->id;
    g_water_tags.starts.clear();
    g_in_water = true;
}

// One vertex as 0x361708 builds it: colour halved to the GS scale with rounding, the packed word's
// bytes 2, 1, 0 are the R, G, B lanes; ADC (no triangle) for strip 0, so each tile is 2 triangles.
bool ee_in_water() { return g_in_water && g_water_mesh; }

void ee_water_vertex(const float xyz[3], const float st[2], uint32_t colour, uint32_t strip) {
    if (!g_in_water || !g_water_mesh) return;
    uint32_t c = (colour >> 1) & 0x7F7F7F7Fu;
    c += (c & 0x40404040u) >> 6;
    Vertex v{};
    for (int i = 0; i < 3; i++) v.p[i] = xyz[i];
    v.uv[0] = st[0];
    v.uv[1] = st[1];
    v.c[0] = (uint8_t)(c >> 16);
    v.c[1] = (uint8_t)(c >> 8);
    v.c[2] = (uint8_t)c;
    v.c[3] = (uint8_t)(c >> 24);
    Mesh &m = *g_water_mesh;
    const uint32_t i = (uint32_t)m.vertices.size();
    m.vertices.push_back(v);
    g_wc.water_vertices++;
    if (strip && i >= 2) {
        m.indices.push_back(i - 2);
        m.indices.push_back(i - 1);
        m.indices.push_back(i);
        g_wc.water_tris++;
    }
}

void ee_water_end(bool drawn) {
    if (!g_in_water) return;
    g_in_water = false;
    FeedLock lk;
    // the tags this draw's packets got stay (they only match VU1 starts inside those packets)
    auto geometry = std::move(g_water_mesh);
    g_water_tags.finish(g_water, drawn, geometry);
    if (!drawn || !geometry || geometry->indices.empty()) return;
    g_wc.water_draws++;
    {  // per viewport (split screen: one per view)
        static std::map<uint32_t, std::array<uint64_t, 3>> views;
        auto &n = views[g_water.pass];
        n[0]++;
        n[1] += geometry->vertices.size();
        n[2] += geometry->indices.size() / 3;
        if ((n[0] & 127) == 0)
            for (auto &v : views)
                std::fprintf(stderr, "[native] water submitted, view %u of the frame: draws %llu vertices %llu triangles %llu\n",
                             v.first + 1, (unsigned long long)v.second[0], (unsigned long long)v.second[1],
                             (unsigned long long)v.second[2]);
    }
    // the guest asks ImmediateBegin for 0x3000 vertices; the native mesh grows with the surface
    limit_note("water surface vertices (0x35DF10 request 0x3000)", geometry->vertices.size(), 0, 0x3000);
}

// ---- projected shadows (0x34C7D0 / 0x35D170 / 0x34C798, src/native_shadows_flares.cpp) ---------
// Snapshots the main-viewport camera/projection before 0x363218 overwrites 0x4D7C20 with the PS2
// 320x512 shadow RT viewport. Each shadow batch is extruded on the EE using the exact VU1 0x0020
// formula (0x3BE4C0) and rendered by Plume into an adaptive full-RenderScale host shadow buffer.
void ee_fog_range(float start, float end, float density) {
    g_fog.range[0] = start;
    g_fog.range[1] = end;
    g_fog.range[2] = density;
}
void ee_fog_colour(uint32_t rgb) { g_fog.fogcol = rgb; }
void ee_render_flags(uint32_t flags) { g_fog.flags = flags; }
void ee_tex_lod(int32_t k_template, uint32_t mxl, uint32_t bias_k) {
    g_tex.k = k_template;
    g_tex.mxl = mxl;
    g_tex.bias_k = bias_k;
}
void ee_blend_select(uint32_t sel) { g_tex.blend_sel = sel; }

void ee_shadow_begin(int32_t alpha, bool retail_single_view, int retail_split_y, bool retail_quad_view) {
    if (!enabled()) return;
    roll(kernel_vblank_count());
    std::memset(&g_shadow_cam, 0, sizeof g_shadow_cam);
    fill_camera(g_shadow_cam);
    g_shadow_cam.retail_shadow_view = retail_single_view;
    g_retail_split_y = retail_split_y;
    g_retail_quad_view = retail_quad_view;
    g_hybrid_shadow_cascades = sun_cascades_enabled() && look_modern() && retail_single_view;
    // 0x363480: intensity = (alpha >> 1) + (alpha >> 7) in GS 0..128 alpha units
    const int32_t half = (alpha - (alpha >> 31)) >> 1;
    const int32_t adj = (alpha < 0 ? alpha + 0x7F : alpha) >> 7;
    g_shadow_intensity = half + adj;
    // record the PS2 320x512 cap vs the un-clamped main viewport size
    const uint32_t vw = (uint32_t)std::max(0.0f, g_shadow_cam.viewport[2]);
    const uint32_t vh = (uint32_t)std::max(0.0f, g_shadow_cam.viewport[3]);
    limit_note("shadow RT width (0x35DA30 320 cap)", vw, 0, 320);
    limit_note("shadow RT height (0x35DA30 512 cap)", vh, 0, 512);
    g_in_shadow = true;
}

void ee_shadow_opened(bool opened) {
    if (!opened) g_in_shadow = false;
}

namespace {
std::shared_ptr<Mesh> shadow_extruded_mesh(const CacheEntry &c, const Packet &p) {
    if (c.base.empty() || c.indices.empty()) return {};
    // VU1 0x3BE4C0 0x16f8..0x17b8: vf1 = -M^T * (light.xyz * light.w)
    double vf1[3];
    for (int col = 0; col < 3; col++) {
        double s = 0.0;
        for (int row = 0; row < 3; row++) s += (double)p.model[row * 4 + col] * (double)p.light[row];
        vf1[col] = -s * (double)p.light[3];
    }
    const double extrude = (double)p.colour_b[3];  // 0x35CD28 q[5].w = *(float*)0x4D7D18
    auto m = std::make_shared<Mesh>();
    m->id = g_next_mesh++;
    m->replaces = 0;
    m->batch = p.batch;
    m->skinned = false;
    m->transient = true;
    m->vertices = c.base;
    copy_k(m.get(), c);
    for (Vertex &v : m->vertices) {
        // VU1 0x3BE4C0 0x0130..0x0170: d = dot(n, vf1), e = min(max(0, d) * 65535, extrude)
        const double d = (double)v.n[0] * vf1[0] + (double)v.n[1] * vf1[1] + (double)v.n[2] * vf1[2];
        if (d > 0.0) {
            const double e = std::fmin(d * 65535.0, extrude);
            v.p[0] += (float)(vf1[0] * e);
            v.p[1] += (float)(vf1[1] * e);
            v.p[2] += (float)(vf1[2] * e);
        }
        v.n[3] = 0;  // prelit
        v.c[0] = v.c[1] = v.c[2] = v.c[3] = 15;  // 0x363708 RGB 15 (the shader writes one 5-bit step)
    }
    m->indices = c.indices;
    return m;
}
}  // namespace

namespace {
// Camera position (Packet::position, world) in the volume's model space (Packet::model, row-major
// 3x4 model -> world), tested against the extruded volume's box shrunk by 2%: only clearly inside.
bool camera_inside_volume(const Mesh &m, const Packet &p) {
    if (m.vertices.empty()) return false;
    const float *M = p.model;
    const double a = M[0], b = M[1], c = M[2], d = M[4], e = M[5], f = M[6], g = M[8], h = M[9], i = M[10];
    const double det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    if (std::fabs(det) < 1e-12) return false;
    const double wx = p.position[0] - M[3], wy = p.position[1] - M[7], wz = p.position[2] - M[11];
    const double lx = ((e * i - f * h) * wx - (b * i - c * h) * wy + (b * f - c * e) * wz) / det;
    const double ly = (-(d * i - f * g) * wx + (a * i - c * g) * wy - (a * f - c * d) * wz) / det;
    const double lz = ((d * h - e * g) * wx - (a * h - b * g) * wy + (a * e - b * d) * wz) / det;
    float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
    for (const Vertex &v : m.vertices)
        for (int k = 0; k < 3; k++) lo[k] = std::min(lo[k], v.p[k]), hi[k] = std::max(hi[k], v.p[k]);
    const double l[3] = {lx, ly, lz};
    for (int k = 0; k < 3; k++) {
        const double pad = (hi[k] - lo[k]) * 0.02;
        if (l[k] <= lo[k] + pad || l[k] >= hi[k] - pad) return false;
    }
    return true;
}
}  // namespace

void ee_shadow_batch(uint32_t batch, uint32_t pass, uint32_t clip_flag, uint32_t mat_pkt, uint32_t ref_qword) {
    if (!enabled() || !g_in_shadow || !ref_qword) return;
    roll(kernel_vblank_count());
    Packet p = g_shadow_cam;  // main-viewport camera/projection (not the 320x512 clamped RT!)
    const uint32_t mp = (mat_pkt == 0xFFFFFFFFu) ? MEM_LW(0x4D7C48) : mat_pkt;
    read_matrix_packet(mp, p);
    p.kind = KIND_SHADOW;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.batch = batch;
    p.pass = (uint32_t)g_shadow_intensity;
    // 0x363218: target size and the saved main view (0x35E300), read by 0x362968 and 0x362E70
    p.shadow_rt[0] = (int32_t)MEM_LW(0x4D8BD8);
    p.shadow_rt[1] = (int32_t)MEM_LW(0x4D8BDC);
    for (int i = 0; i < 4; i++) p.shadow_rt[2 + i] = (int32_t)MEM_LW(0x4D8C00 + 4 * i);
    p.itop = (pass & 1u) | (clip_flag ? 0x200u : 0u);
    p.texture_key = -1;
    p.layer = -1;
    CacheEntry *c = nullptr;
    const uint32_t base_id = mesh_for(batch, g_frame_vb, false, &c);
    auto geometry = c && base_id ? shadow_extruded_mesh(*c, p) : nullptr;
    if (geometry && camera_inside_volume(*geometry, p)) {
        // Camera inside this car's shadow volume (low views such as Rear/Bumper on a tall car): a
        // z-pass volume counts inverted there and the whole screen region goes black. Draw nothing
        // for this volume (degenerate triangles keep the native bypass of the VU1 packet).
        for (Vertex &v : geometry->vertices) v.p[0] = v.p[1] = v.p[2] = 0.0f;
        g_wc.shadow_inside_skips++;
    }
    p.mesh = geometry ? geometry->id : 0;
    FeedLock lk;
    g_tags.erase_overlap(ref_qword, ref_qword + 16, false);
    Tagged &t = g_tags.insert(ref_qword, Tagged{ref_qword + 16, p, false});
    t.geometry = std::move(geometry);
    g_wc.shadow_batches++;
}

void ee_shadow_end() {
    g_in_shadow = false;
}

// ---- sun glare & light flares (0x304D50, src/native_shadows_flares.cpp) ------------------------
void ee_flare_begin(uint32_t tex_slot) {
    if (!enabled()) return;
    roll(kernel_vblank_count());
    Packet &p = g_flare;
    std::memset(&p, 0, sizeof p);
    read_matrix_packet(MEM_LW(0x4D7C48), p);
    p.kind = KIND_FLARE;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.batch = tex_slot;
    p.pass = g_wc.flare_draws;
    p.itop = 0x200;  // ImmediateBegin writes ITOP 0x200.
    p.texture_key = (int32_t)tex_slot;
    p.layer = -1;
    fill_camera(p);  // 0x34D9A8 already installed the 2D screen camera
    g_flare_mesh = std::make_shared<Mesh>();
    g_flare_mesh->id = g_next_mesh++;
    g_flare_mesh->replaces = 0;
    g_flare_mesh->batch = tex_slot;
    g_flare_mesh->skinned = false;
    g_flare_mesh->transient = true;
    p.mesh = g_flare_mesh->id;
    g_flare_tags.starts.clear();
    g_in_flare = true;
}

bool ee_in_flare() { return g_in_flare && g_flare_mesh; }

void ee_flare_vertex(const float xyz[3], const float st[2], uint32_t colour, uint32_t strip) {
    if (!g_in_flare || !g_flare_mesh) return;
    uint32_t c = (colour >> 1) & 0x7F7F7F7Fu;
    c += (c & 0x40404040u) >> 6;
    Vertex v{};
    for (int i = 0; i < 3; i++) v.p[i] = xyz[i];
    v.uv[0] = st[0];
    v.uv[1] = st[1];
    v.c[0] = (uint8_t)(c >> 16);
    v.c[1] = (uint8_t)(c >> 8);
    v.c[2] = (uint8_t)c;
    v.c[3] = (uint8_t)(c >> 24);
    Mesh &m = *g_flare_mesh;
    const uint32_t i = (uint32_t)m.vertices.size();
    m.vertices.push_back(v);
    g_wc.flare_vertices++;
    if (strip && i >= 2) {
        m.indices.push_back(i - 2);
        m.indices.push_back(i - 1);
        m.indices.push_back(i);
        g_wc.flare_tris++;
    }
}

void ee_flare_end(bool drawn) {
    if (!g_in_flare) return;
    g_in_flare = false;
    FeedLock lk;
    auto geometry = std::move(g_flare_mesh);
    g_flare_tags.finish(g_flare, drawn, geometry);
    if (!drawn || !geometry || geometry->indices.empty()) return;
    g_wc.flare_draws++;
}

// ---- particles (0x363B98 / 0x3639D0 / 0x363B68, VU1 0x08E0, src/native_effects_imm.cpp) --------
void ee_particle_begin(float scale) {
    if (!enabled()) return;
    roll(kernel_vblank_count());
    Packet &p = g_particle;
    std::memset(&p, 0, sizeof p);
    p.model[0] = p.model[5] = p.model[10] = 1.0f;  // world space (VU1 0x08E0 uses view-proj vf2..vf5)
    p.kind = KIND_PARTICLE;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.itop = 0x280;
    p.texture_key = -1;
    p.layer = -1;
    fill_camera(p);
    g_particle_mesh = std::make_shared<Mesh>();
    g_particle_mesh->id = g_next_mesh++;
    g_particle_mesh->replaces = 0;
    g_particle_mesh->skinned = false;
    g_particle_mesh->transient = true;
    p.mesh = g_particle_mesh->id;
    g_particle_scale = scale;
    g_particle_count = 0;
    g_particle_alpha_set = false;
    g_particle_tags.starts.clear();
    g_in_particle = true;
}

void ee_particle_add(int32_t col_rgb, int32_t col_alpha, float size, float x, float y, float z, float angle) {
    if (!g_in_particle || !g_particle_mesh) return;
    const float *rot = g_particle.rotation;
    const float rx = rot[0], ry = rot[1], rz = rot[2];  // camera right
    const float ux = rot[3], uy = rot[4], uz = rot[5];  // camera up
    const float c = std::cos(angle), s = std::sin(angle);
    // rotated camera right & up axes in world space
    const float rpx = c * rx - s * ux, rpy = c * ry - s * uy, rpz = c * rz - s * uz;
    const float upx = s * rx + c * ux, upy = s * ry + c * uy, upz = s * rz + c * uz;
    const float rgb_base = (float)((uint32_t)(col_rgb >> 1) & 0xFFu);
    const uint8_t alpha = (uint8_t)std::min(128u, (uint32_t)(col_alpha >> 1) & 0xFFu);
    if (!g_particle_alpha_set) {
        g_particle.itop = 0x200u | alpha;
        g_particle_alpha_set = true;
    }
    const float half_scale = 0.5f * g_particle_scale;
    // 4 corners: (-R'-U'), (+R'-U'), (-R'+U'), (+R'+U')
    static constexpr float kSx[4] = {-1.0f, 1.0f, -1.0f, 1.0f};
    static constexpr float kSy[4] = {-1.0f, -1.0f, 1.0f, 1.0f};
    static constexpr float kU[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    static constexpr float kV[4] = {1.0f, 1.0f, 0.0f, 0.0f};
    Mesh &m = *g_particle_mesh;
    if (m.billboards.size() < scene::kMaxEffectBillboardsPerStream &&
        g_wc.particle_quads + g_wc.sprite_quads < scene::kMaxEffectBillboardsPerVblank) {
        const auto rgb = (uint8_t)rgb_base;
        m.billboards.push_back({{x, y, z}, size, {0.0f, 1.0f, 1.0f, 0.0f},
                                angle, half_scale, {rgb, rgb, rgb, alpha}});
    }
    const uint32_t base = (uint32_t)m.vertices.size();
    for (int k = 0; k < 4; k++) {
        const float dx = kSx[k] * rpx + kSy[k] * upx;
        const float dy = kSx[k] * rpy + kSy[k] * upy;
        const float dz = kSx[k] * rpz + kSy[k] * upz;
        Vertex v{};
        v.p[0] = x + size * dx;
        v.p[1] = y + size * dy;
        v.p[2] = z + size * dz;
        v.uv[0] = kU[k];
        v.uv[1] = kV[k];
        float shade = 1.0f - half_scale * (1.0f - std::max(-1.0f, std::min(1.0f, dy)));
        if (shade < 0.0f) shade = 0.0f;
        if (shade > 1.0f) shade = 1.0f;
        const uint8_t rgb = (uint8_t)std::min(128.0f, rgb_base * shade);
        v.c[0] = v.c[1] = v.c[2] = rgb;
        v.c[3] = alpha;
        m.vertices.push_back(v);
    }
    m.indices.push_back(base + 0);
    m.indices.push_back(base + 1);
    m.indices.push_back(base + 2);
    m.indices.push_back(base + 1);
    m.indices.push_back(base + 3);
    m.indices.push_back(base + 2);
    g_particle_count++;
    g_wc.particle_quads++;
}

void ee_particle_end(bool drawn) {
    if (!g_in_particle) return;
    g_in_particle = false;
    FeedLock lk;
    auto geometry = std::move(g_particle_mesh);
    g_particle_tags.finish(g_particle, drawn, geometry);
    if (!drawn || !geometry || geometry->indices.empty()) return;
    limit_note("particle stream count (0x363FF8 16/pkt cap)", g_particle_count, 0, 16);
    g_wc.particle_draws++;
}

// ---- effect sprites (0x363F48/0x363DE8 VU1 0x01B8 & 0x363D78/0x363C18 VU1 0x05E0) --------------
void ee_sprite_begin(int32_t grid_size) {
    if (!enabled()) return;
    roll(kernel_vblank_count());
    Packet &p = g_sprite;
    std::memset(&p, 0, sizeof p);
    p.model[0] = p.model[5] = p.model[10] = 1.0f;  // world space (VU1 0x01B8/0x05E0 uses view-proj vf2..vf5)
    p.kind = KIND_SPRITE;
    p.pass = grid_size == 64 ? 8u : grid_size == 16 ? 4u : grid_size == 4 ? 2u : 1u;  // atlas grid dim (Modern VFX)
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.itop = 0x280;
    p.texture_key = -1;
    p.layer = -1;
    fill_camera(p);
    g_sprite_mesh = std::make_shared<Mesh>();
    g_sprite_mesh->id = g_next_mesh++;
    g_sprite_mesh->replaces = 0;
    g_sprite_mesh->skinned = false;
    g_sprite_mesh->transient = true;
    p.mesh = g_sprite_mesh->id;
    g_sprite_count = 0;
    g_sprite_alpha_set = false;
    g_sprite_tags.starts.clear();
    g_in_sprite = true;
}

namespace {
void emit_sprite_quad(const uint32_t col[4], float x, float y, float z, float size,
                      float u0, float v0, float u1, float v1) {
    const float *rot = g_sprite.rotation;
    const float rx = rot[0], ry = rot[1], rz = rot[2];
    const float ux = rot[3], uy = rot[4], uz = rot[5];
    const uint8_t r = (uint8_t)std::min(128u, col[0] & 0xFFu);
    const uint8_t g = (uint8_t)std::min(128u, col[1] & 0xFFu);
    const uint8_t b = (uint8_t)std::min(128u, col[2] & 0xFFu);
    const uint8_t a = (uint8_t)std::min(128u, col[3] & 0xFFu);
    if (!g_sprite_alpha_set) {
        g_sprite.itop = 0x200u | a;
        g_sprite_alpha_set = true;
    }
    // 4 corners: top-left (-R+U), top-right (+R+U), bottom-left (-R-U), bottom-right (+R-U)
    const float sx[4] = {-1.0f, 1.0f, -1.0f, 1.0f};
    const float sy[4] = {1.0f, 1.0f, -1.0f, -1.0f};
    const float us[4] = {u0, u1, u0, u1};
    const float vs[4] = {v0, v0, v1, v1};
    Mesh &m = *g_sprite_mesh;
    if (m.billboards.size() < scene::kMaxEffectBillboardsPerStream &&
        g_wc.particle_quads + g_wc.sprite_quads < scene::kMaxEffectBillboardsPerVblank)
        m.billboards.push_back({{x, y, z}, size, {u0, v0, u1, v1}, 0.0f, 0.0f, {r, g, b, a}});
    const uint32_t base = (uint32_t)m.vertices.size();
    for (int k = 0; k < 4; k++) {
        Vertex v{};
        v.p[0] = x + size * (sx[k] * rx + sy[k] * ux);
        v.p[1] = y + size * (sx[k] * ry + sy[k] * uy);
        v.p[2] = z + size * (sx[k] * rz + sy[k] * uz);
        v.uv[0] = us[k];
        v.uv[1] = vs[k];
        v.c[0] = r;
        v.c[1] = g;
        v.c[2] = b;
        v.c[3] = a;
        m.vertices.push_back(v);
    }
    m.indices.push_back(base + 0);
    m.indices.push_back(base + 1);
    m.indices.push_back(base + 2);
    m.indices.push_back(base + 1);
    m.indices.push_back(base + 3);
    m.indices.push_back(base + 2);
    g_sprite_count++;
    g_wc.sprite_quads++;
}
}  // namespace

void ee_sprite_add(const uint32_t col[4], int32_t flip, float size, float x, float y, float z) {
    if (!g_in_sprite || !g_sprite_mesh) return;
    // flip 0: (0,0)-(1,1), 1: (1,0)-(0,1), 2: (1,1)-(0,0), 3: (0,1)-(1,0)
    const bool flip_u = (flip == 1 || flip == 2);
    const bool flip_v = (flip == 2 || flip == 3);
    emit_sprite_quad(col, x, y, z, size, flip_u ? 1.0f : 0.0f, flip_v ? 1.0f : 0.0f,
                     flip_u ? 0.0f : 1.0f, flip_v ? 0.0f : 1.0f);
}

void ee_atlas_sprite_add(const uint32_t col[4], int32_t tile, int32_t grid_shift, int32_t grid_mask,
                         float size, float x, float y, float z) {
    if (!g_in_sprite || !g_sprite_mesh) return;
    const float inv_dim = 1.0f / (float)(1 << (grid_shift & 31));
    const float u0 = (float)(tile & grid_mask) * inv_dim;
    const float v0 = (float)(tile >> (grid_shift & 31)) * inv_dim;
    emit_sprite_quad(col, x, y, z, size, u0, v0, u0 + inv_dim, v0 + inv_dim);
}

void ee_sprite_end(bool drawn) {
    if (!g_in_sprite) return;
    g_in_sprite = false;
    FeedLock lk;
    auto geometry = std::move(g_sprite_mesh);
    g_sprite_tags.finish(g_sprite, drawn, geometry);
    if (!drawn || !geometry || geometry->indices.empty()) return;
    limit_note("sprite stream count (0x364548/0x3642B8 33/pkt cap)", g_sprite_count, 0, 33);
    g_wc.sprite_draws++;
}

// ---- general immediate geometry & cockpit quad (0x35DF10 / 0x361708 / 0x361BC8 / 0x35CAA0) -----
void ee_imm_begin(bool cockpit, bool hud) {
    if (!enabled() || g_in_water || g_in_flare) return;
    roll(kernel_vblank_count());
    Packet &p = g_imm;
    std::memset(&p, 0, sizeof p);
    read_matrix_packet(MEM_LW(0x4D7C48), p);
    p.kind = cockpit ? KIND_COCKPIT : hud ? KIND_HUD : KIND_IMMEDIATE;
    p.frame = g_frame_vb;
    p.serial = g_serial++;
    p.itop = 0x280;
    p.texture_key = -1;
    p.layer = -1;
    fill_camera(p);
    g_imm_mesh = std::make_shared<Mesh>();
    g_imm_mesh->id = g_next_mesh++;
    g_imm_mesh->replaces = 0;
    g_imm_mesh->skinned = false;
    g_imm_mesh->transient = true;
    p.mesh = g_imm_mesh->id;
    g_imm_cockpit = cockpit;
    g_imm_hud = hud && !cockpit;
    g_imm_alpha_set = false;
    g_imm_tags.starts.clear();
    g_in_imm = true;
}

bool ee_in_imm() { return g_in_imm && g_imm_mesh; }

void ee_imm_vertex(const float xyz[3], const float st[2], uint32_t colour, uint32_t strip, float spark_age) {
    if (!g_in_imm || !g_imm_mesh) return;
    uint32_t c = (colour >> 1) & 0x7F7F7F7Fu;
    c += (c & 0x40404040u) >> 6;
    const uint8_t a = (uint8_t)((c >> 24) & 0xFFu);
    if (!g_imm_alpha_set) {
        g_imm.itop = 0x200u | a;
        g_imm_alpha_set = true;
    }
    Vertex v{};
    for (int i = 0; i < 3; i++) v.p[i] = xyz[i];
    v.uv[0] = st[0];
    v.uv[1] = st[1];
    v.c[0] = (uint8_t)(c >> 16);
    v.c[1] = (uint8_t)(c >> 8);
    v.c[2] = (uint8_t)c;
    v.c[3] = a;
    Mesh &m = *g_imm_mesh;
    if (std::isfinite(spark_age) && spark_age >= 0.0f) {
        // A prelit immediate vertex has no normal. Reserve zero for unknown age.
        v.n[0] = (int8_t)(1 + std::lround(std::min(1.0f, spark_age) * 126.0f));
        m.has_spark_age = true;
    }
    const uint32_t idx = (uint32_t)m.vertices.size();
    m.vertices.push_back(v);
    g_wc.imm_verts++;
    if (strip && idx >= 2) {
        m.indices.push_back(idx - 2);
        m.indices.push_back(idx - 1);
        m.indices.push_back(idx);
        g_wc.imm_tris++;
    }
}

void ee_imm_end(bool drawn) {
    if (!g_in_imm) return;
    g_in_imm = false;
    FeedLock lk;
    auto geometry = std::move(g_imm_mesh);
    g_imm_tags.finish(g_imm, drawn, geometry);
    if (!drawn || !geometry || geometry->indices.empty()) return;
    limit_note("immediate geometry vertices (0x361468 60/chunk cap)", geometry->vertices.size(), 0, 60);
    if (g_imm_cockpit) g_wc.cockpit_draws++;
    else if (g_imm_hud) g_wc.hud_draws++;
    else g_wc.imm_draws++;
}

// ---- sphere-tested pre-built immediate geometry (0x361C30 <- 0x361ED8 <- 0x34EE70/0x34EEB8) ----
void ee_sphere_imm(uint32_t buf_obj, uint32_t ref_qword) {
    if (!enabled() || !buf_obj || !ref_qword) return;
    roll(kernel_vblank_count());
    const uint32_t buf = MEM_LW(buf_obj);
    const int32_t qwc = (int16_t)MEM_LH(buf_obj + 16);
    if (!buf || (buf & 15) || qwc <= 0 || buf >= EE_RAM_SIZE || uint32_t(qwc) > (EE_RAM_SIZE - buf) / 16)
        return;
    const uint32_t end_addr = buf + uint32_t(qwc) * 16;
    auto m = std::make_unique<Mesh>();
    m->id = g_next_mesh++;
    m->replaces = 0;
    m->batch = buf;
    m->skinned = false;
    m->transient = true;
    uint8_t first_alpha = 0x80;
    bool have_alpha = false;
    for (uint32_t p = buf; p < end_addr;) {
        StaticImmediateChunk chunk{};
        if (!decode_static_immediate_chunk(g_ram + p, end_addr - p, chunk)) {
#ifdef EOD_R7_RELEASE
            fatal("unsupported ImmStatic VIF packet at %08x (REF %08x, offset %u of %u bytes)",
                  buf, ref_qword, p - buf, end_addr - buf);
#else
            return;
#endif
        }
        const uint32_t nverts = chunk.emitted;
        const uint32_t col_base = p + uint32_t(chunk.colors);
        const uint32_t vert_base = p + uint32_t(chunk.vertices);
        const uint32_t base_v = (uint32_t)m->vertices.size();
        for (uint32_t i = 0; i < nverts; i++) {
            const uint32_t cw = MEM_LW(col_base + i * 4u);
            const uint32_t va = vert_base + i * 24u;
            Vertex v{};
            v.p[0] = rf(va + 0);
            v.p[1] = rf(va + 4);
            v.p[2] = rf(va + 8);
            v.uv[0] = rf(va + 12);
            v.uv[1] = rf(va + 16);
            const uint8_t a = (uint8_t)(MEM_LW(va + 20) & 0xFFu);
            if (!have_alpha) { first_alpha = a; have_alpha = true; }
            v.c[0] = (uint8_t)(cw & 0xFFu);
            v.c[1] = (uint8_t)((cw >> 8) & 0xFFu);
            v.c[2] = (uint8_t)((cw >> 16) & 0xFFu);
            v.c[3] = a;
            m->vertices.push_back(v);
            const bool adc = (cw & 0x80000000u) != 0;
            if (!adc && i >= 2) {
                m->indices.push_back(base_v + i - 2);
                m->indices.push_back(base_v + i - 1);
                m->indices.push_back(base_v + i);
            }
        }
        p += uint32_t(chunk.bytes);
    }
    if (m->indices.empty()) {
        FeedLock lk;
        g_tags.erase_overlap(ref_qword, ref_qword + 16, false);
        Tagged empty_tag{ref_qword + 16, Packet{}, true};
        empty_tag.packet.kind = KIND_IMMEDIATE;
        empty_tag.empty_bypass = true;
        g_tags.insert(ref_qword, std::move(empty_tag));
        return;
    }
    Packet pkt{};
    read_matrix_packet(MEM_LW(0x4D7C48), pkt);
    pkt.kind = KIND_IMMEDIATE;
    pkt.frame = g_frame_vb;
    pkt.serial = g_serial++;
    pkt.batch = buf;
    pkt.itop = 0x200u | first_alpha;
    pkt.texture_key = -1;
    pkt.layer = -1;
    fill_camera(pkt);
    pkt.mesh = m->id;
    FeedLock lk;
    g_tags.erase_overlap(ref_qword, ref_qword + 16, false);
    Tagged &t = g_tags.insert(ref_qword, Tagged{ref_qword + 16, pkt, true});
    t.geometry = std::move(m);
    g_wc.sphere_imm_draws++;
}

void ee_finish_submissions() {
    publish_expected();
}

// At a process cutoff the EE may have authored the next chain without launching it.
// Count only distinct records still held by live DMA tags and never received by the GS.
Expected ee_pending_at_shutdown(uint64_t frame, const std::vector<bool> &received) {
    Expected pending;
    std::vector<bool> counted = received;
    FeedLock lk;
    g_tags.for_each([&](uint32_t, const Tagged &tag) {
        const Packet &p = tag.packet;
        if (tag.empty_bypass || p.frame != frame) return;
        if (p.serial >= counted.size()) counted.resize(size_t(p.serial) + 1);
        if (counted[p.serial]) return;
        counted[p.serial] = true;
        switch (p.kind) {
        case KIND_QUEUE: ++pending.queue; break;
        case KIND_WORLD: ++pending.world; break;
        case KIND_WATER: ++pending.water; break;
        case KIND_SHADOW: ++pending.shadow; break;
        case KIND_FLARE: ++pending.flare; break;
        case KIND_PARTICLE: ++pending.particle; break;
        case KIND_SPRITE: ++pending.sprite; break;
        case KIND_IMMEDIATE: ++pending.immediate; break;
        case KIND_COCKPIT: ++pending.cockpit; break;
        case KIND_HUD: ++pending.hud; break;
        }
    });
    return pending;
}

void take_expected(uint64_t before, std::map<uint64_t, Expected> &out) {
    std::lock_guard<std::mutex> lk(g_expect_mutex);
    while (!g_expect.empty() && g_expect.begin()->first < before) {
        out[g_expect.begin()->first] = g_expect.begin()->second;
        g_expect.erase(g_expect.begin());
    }
}

int native_only_level() {
#ifdef EOD_R7_RELEASE
    return 1;
#else
    if (gs::g_replaying) return 0;
    static const int level = [] {
        const char *e = std::getenv("EOD_NATIVE_ONLY");
        if (e && *e) return *e != '0' ? std::atoi(e) : 0;
#ifdef EOD_PLUME
        auto env_set = [](const char *name) {
            const char *v = std::getenv(name);
            return v && *v && std::strcmp(v, "0") != 0;
        };
        const char *plume = std::getenv("EOD_PLUME");
        if (plume && plume[0] == '0') return 0;
        const char *nat = std::getenv("EOD_NATIVE");
        if (nat && nat[0] == '0') return 0;
        if (!g_config.native_renderer) return 0;
        if (env_set("EOD_MODERN") || env_set("EOD_GS_CENSUS") || env_set("EOD_GS_TRACE") ||
            env_set("EOD_GS_DUMP") || env_set("EOD_SCENE_CAPTURE") || env_set("EOD_SCENE_EMIT") ||
            env_set("EOD_NATIVE_CHECK") || env_set("EOD_NATIVE_SKIN_CHECK") ||
            env_set("EOD_NATIVE_WORLD_INDICES_CHECK") || env_set("EOD_NATIVE_VTX_CHECK") ||
            env_set("EOD_NATIVE_WORLD_STRIPS") || env_set("EOD_GS_REPLAY_FORCE") || env_set("EOD_DIFF"))
            return 0;
        return 1;
#else
        return 0;
#endif
    }();
    return level;
#endif
}

bool native_only() {
    const bool v = native_only_level() != 0;
    if (v) {
        static const bool logged = [] {
#ifdef EOD_R7_RELEASE
            std::fprintf(stderr, "[native] EOD_R7_RELEASE: Plume native-only active (legacy GS rasterizer excluded)\n");
#else
            std::fprintf(stderr, "[native] native-only: the GS emulator and VU1 draw nothing (Plume draws the frame)\n");
#endif
            return true;
        }();
        (void)logged;
    }
    return v;
}

// EOD_NATIVE_CHECK=1: the derived model -> screen matrix against the one VU1 uses for the record
// (vf4..vf7 after the setup program 0x0000), as the largest error relative to the column size.
void check(const Packet &p) {
    static const bool on = std::getenv("EOD_NATIVE_CHECK") != nullptr;
    if (!on) return;
    static double worst = 0;
    static uint64_t n = 0, last_vb = 0;
    double a[4][4];
    screen_matrix(p, a);
    double err = 0;
    for (int c = 0; c < 4; c++) {
        double mag = 0, d = 0;
        for (int r = 0; r < 4; r++) {
            mag = std::fmax(mag, std::fabs(a[r][c]));
            d = std::fmax(d, std::fabs(a[r][c] - (double)g_vu1.vf[4 + c].f[r]));
        }
        err = std::fmax(err, d / std::fmax(mag, 1e-6));
    }
    worst = std::fmax(worst, err);
    n++;
    if (p.frame / 300 > last_vb / 300 || n == 1) {
        std::fprintf(stderr, "[native] check vb %llu: %llu records, worst relative matrix error %.3g (this %.3g)\n",
                     (unsigned long long)p.frame, (unsigned long long)n, worst, err);
        last_vb = p.frame;
    }
}

// P2 (EOD_NATIVE_SKIN_CHECK=1): the bone qwords a posed record used against VU1 data memory as the
// record's first program starts (the material packet REF precedes the batch in the DMA chain).
void vu_check(uint64_t key, uint32_t program) {
    UsedQwords u;
    {
        std::lock_guard<std::mutex> lk(g_used_mutex);
        auto it = g_used.find(key);
        if (it == g_used.end()) return;
        u = std::move(it->second);
        g_used.erase(it);
    }
    static uint64_t records = 0, words = 0, bad = 0, logged = 0, last = 0;
    records++;
    for (auto &q : u.q) {
        const uint8_t *m = g_vu1.mem + (size_t)q.first * 16;
        for (int c = 0; c < 3; c++) {
            uint32_t w;
            std::memcpy(&w, m + 4 * c, 4);
            words++;
            if (w != q.second[c]) {
                bad++;
                if (logged++ < 16)
                    std::fprintf(stderr, "[native] P2 vu mismatch frame %llu serial %u prog %04x qword %03x lane %d host %08x vu1 %08x\n",
                                 (unsigned long long)(key >> 32), (uint32_t)key, program, q.first, c, q.second[c], w);
            }
        }
    }
    if (records == 1 || records / 4096 != last) {
        last = records / 4096;
        std::fprintf(stderr, "[native] P2 bone qwords vs VU1: records %llu words %llu mismatched %llu\n",
                     (unsigned long long)records, (unsigned long long)words, (unsigned long long)bad);
    }
}

namespace {

struct DentInputChecks {
    uint64_t matched[2][2]{};  // [TOP bank][MSCNT]
    uint64_t unknown, vertices, nonpositive_k;
};

DentInputChecks g_dent_checks;

struct QueueCandidate {
    std::shared_ptr<const DentPart> chunks;
    std::shared_ptr<QueueReady> readiness;
    uint64_t frame = 0;
    uint32_t serial = 0, dma = 0;
    bool selected = false;
};
QueueCandidate g_queue_candidate;
uint64_t g_queue_candidates, g_queue_ready, g_queue_selected[2], g_queue_removed_triangles, g_queue_removed_qwords;

void queue_candidate_report() {
    std::fprintf(stderr, "[native] queue dent producer: candidates=%llu ready=%llu low=%llu high=%llu "
                 "triangles=%llu qwords=%llu\n",
                 (unsigned long long)g_queue_candidates, (unsigned long long)g_queue_ready,
                 (unsigned long long)g_queue_selected[0], (unsigned long long)g_queue_selected[1],
                 (unsigned long long)g_queue_removed_triangles, (unsigned long long)g_queue_removed_qwords);
}

void report_dent_inputs() {
    std::fprintf(stderr, "[native] queue dent input: TOP 0e0 MSCAL=%llu MSCNT=%llu, "
                 "TOP 270 MSCAL=%llu MSCNT=%llu, vertices=%llu nonpositive_k=%llu unknown=%llu\n",
                 (unsigned long long)g_dent_checks.matched[0][0], (unsigned long long)g_dent_checks.matched[0][1],
                 (unsigned long long)g_dent_checks.matched[1][0], (unsigned long long)g_dent_checks.matched[1][1],
                 (unsigned long long)g_dent_checks.vertices, (unsigned long long)g_dent_checks.nonpositive_k,
                 (unsigned long long)g_dent_checks.unknown);
}

}  // namespace

bool queue_dent_candidate(size_t launch_word, QueueDentChunk &candidate) {
    auto &active = g_queue_candidate;
    if (active.selected || active.dma != g_vif1_dma_tag || !active.readiness ||
        !active.readiness->ready.load(std::memory_order_acquire))
        return false;
    const auto &chunks = *active.chunks;
    for (size_t i = 1; i + 2 < chunks.size(); ++i) {
        const auto &chunk = chunks[i];
        if (chunk.launch_word != launch_word || !queue_triangles(chunk)) continue;
        candidate.vertices = unsigned(chunk.vertices.size());
        candidate.overwrite = unsigned(chunks[i + 2].vertices.size());
        candidate.omission.frame = active.frame;
        candidate.omission.serial = active.serial;
        candidate.omission.reference = queue_dent_check_enabled();
        return true;
    }
    return false;
}

void queue_dent_selected(uint32_t top, const QueueStripOmission &omission) {
    g_queue_candidate.selected = true;
    ++g_queue_selected[top == 0x270];
    g_queue_removed_triangles += omission.terminal.triangle_attempts;
    g_queue_removed_qwords += 1 + 3 * omission.terminal.vertices;
    post(CMD_QUEUE_STRIP, &omission, sizeof omission);
}

bool queue_dent_check_enabled() {
    static const bool on = [] {
        const char *e = std::getenv("EOD_NATIVE_QUEUE_DENT_CHECK");
        return e && e[0] == '1' && !e[1];
    }();
    return on;
}

void check_queue_dent_input(uint32_t top, size_t launch_word, bool continuation) {
    if (diff_in_original_side()) return;
    static const bool reported = (diff_add_exit_report(report_dent_inputs), true);
    (void)reported;
    std::shared_ptr<const DentPart> part;
    uint32_t batch = 0;
    {
        FeedLock lk;
        Tagged *found = g_tags.find_exact(g_vif1_dma_tag);
        if (!found || found->packet.kind != KIND_QUEUE || found->range)
            return;
        batch = found->packet.batch;
        if (MEM_LW(g_vif1_dma_tag + 4) != batch + 0x38) return;
        part = found->dent;
    }
    if (!part) {
        ++g_dent_checks.unknown;
        return;
    }
    const auto found = std::lower_bound(part->begin(), part->end(), launch_word,
        [](const vifmesh::DentChunk &c, size_t word) { return c.launch_word < word; });
    if (found == part->end() || found->launch_word != launch_word || found->continuation != continuation)
        fatal("queue dent launch does not match batch %08x word %zu TOP %03x", batch, launch_word, top);

    const auto &c = *found;
    const uint8_t *memory = g_vu1.mem + 16 * top;
    const auto same = [&](uint32_t qword, const void *expected, size_t bytes) {
        return std::memcmp(memory + 16 * qword, expected, bytes) == 0;
    };
    uint32_t k;
    std::memcpy(&k, memory + 16 * 198 + 8, 4);
    if (!same(0, &c.strip, sizeof c.strip) ||
        !same(198, c.texture_origin, sizeof c.texture_origin) || k != c.texture_k ||
        !same(199, c.position_origin, sizeof c.position_origin))
        fatal("queue dent origins or strip differ for batch %08x word %zu TOP %03x", batch, launch_word, top);

    for (size_t i = 0; i < c.vertices.size(); ++i) {
        const auto &v = c.vertices[i];
        uint32_t normal = 1 + 3 * i;
        uint32_t skin_qword = 150 + c.vertices.size() - 1 - i;
        uint16_t adc;
        uint32_t skin[4];
        std::memcpy(&adc, memory + 16 * normal + 12, sizeof adc);
        std::memcpy(skin, memory + 16 * skin_qword, sizeof skin);
        float weight[2];
        std::memcpy(weight, skin + 2, sizeof weight);
        weight[0] -= 32768.f;
        weight[1] -= 32768.f;
        if (!same(normal, v.normal, sizeof v.normal) || adc != v.adc ||
            !same(normal + 1, v.position, sizeof v.position) || !same(normal + 2, v.texture, sizeof v.texture) ||
            uint16_t(skin[0]) != v.bone[0] || uint16_t(skin[1]) != v.bone[1] ||
            std::memcmp(weight, v.weight, sizeof weight))
            fatal("queue dent vertex %zu differs for batch %08x word %zu TOP %03x", i, batch, launch_word, top);
    }
    ++g_dent_checks.matched[top == 0x270][continuation];
    g_dent_checks.vertices += c.vertices.size();
    g_dent_checks.nonpositive_k += int16_t(k) <= 0;
}

bool vu1_bypass_enabled() {
#ifdef EOD_R7_RELEASE
    return plume_ready();
#elif defined(EOD_PLUME)
    static const bool env_on = [] {
        const char *v = std::getenv("EOD_R7_VU1_BYPASS");
        return !v || !*v || v[0] != '0' || v[1] != '\0';
    }();
    static const bool diag_off = [] {
        const char *const vars[] = {
            "EOD_VU_INTERP", "EOD_VU_CHECK", "EOD_VU_REC", "EOD_VU_DUMP", "EOD_VU_STATS",
            "EOD_GS_DUMP", "EOD_GS_DUMP_COLD_START", "EOD_GS_CENSUS", "EOD_GS_TRACE",
            "EOD_NATIVE_CHECK", "EOD_VERTEX_CHECK", "EOD_NATIVE_SKIN_CHECK",
            "EOD_NATIVE_QCHECK", "EOD_NATIVE_PASSES", "EOD_VIF_CHECK",
            "EOD_NATIVE_WORLD_RETIRE_CHECK", "EOD_NATIVE_WORLD_CLIPPED_CHECK",
            "EOD_NATIVE_QUEUE_DENT_CHECK", "EOD_NATIVE_WORLD_TEXTURE_CHECK",
            "EOD_NATIVE_WORLD_INDICES_CHECK", "EOD_NATIVE_WORLD_SURFACE_CHECK",
            "EOD_R5A2_OFF", "EOD_GS_SKIPALL", "EOD_MODERN",
        };
        for (const char *name : vars) {
            const char *v = std::getenv(name);
            if (v && *v && (v[0] != '0' || v[1] != '\0')) return true;
        }
        return false;
    }();
    return env_on && !diag_off && enabled() && plume_ready() && !diff_in_original_side() &&
           !scene_capture::g_on && !scene_emit::capture_requested() && !scene_emit::observing_vu() &&
           !(modern::g_on && modern::live()) && !g_log_enabled[LOG_VU];
#else
    return false;
#endif
}

bool vu1_bypass_dma_tag(uint32_t tag) {
    if (!vu1_bypass_enabled()) return false;
    FeedLock lk;
    Tagged *t = g_tags.find_containing(tag);
    if (!t) return false;
    if (t->range) {
        // Range tags (imm/hud/water/flare/particle/sprite/sphere_imm) only contain draw UNPACKs
        // for VU1 0x0270/0x08E0/0x01B8/0x05E0, never 0x2538 A+D state packets.
        return t->empty_bypass ||
               (t->packet.mesh != 0 && t->packet.kind < KIND_COUNT);
    }
    if ((MEM_LW(tag + 4) & 0x7FFFFFFFu) != t->packet.batch + 0x38) return false;
    return t->packet.mesh != 0 && t->packet.kind < KIND_COUNT;
}

namespace {
// First VU1 start of a batch VIF stream: MSCAL/MSCALF program (imm * 8) and the ITOP in effect.
// False on MSCNT first, STCYCL fill mode, or an unknown command.
bool scan_batch_start(const uint32_t *w, uint32_t words, uint32_t &program, uint32_t &itop) {
    int cl = 1, wl = 1;  // retail streams never use fill mode (vif_mesh.h FillMode); some UNPACK before STCYCL
    for (uint32_t i = 0; i < words;) {
        const uint32_t code = w[i], cmd = (code >> 24) & 0x7F, imm = code & 0xFFFF;
        uint32_t size = 1;
        if (cmd >= 0x60) {
            if (wl > cl) return false;
            const uint32_t num = ((code >> 16) & 0xFF) ? ((code >> 16) & 0xFF) : 256;
            const uint32_t bits = (32u >> (cmd & 3)) * (((cmd >> 2) & 3) + 1);
            size += (num * bits + 31) / 32;
        } else {
            switch (cmd) {
            case 0x00: case 0x02: case 0x03: case 0x05: case 0x06: case 0x07:
            case 0x10: case 0x11: case 0x13: break;
            case 0x01: cl = imm & 0xFF; wl = (imm >> 8) & 0xFF; break;
            case 0x04: itop = imm & 0x3FF; break;
            case 0x14: case 0x15: program = imm * 8; return true;
            case 0x20: size = 2; break;
            case 0x30: case 0x31: size = 5; break;
            default: return false;  // MSCNT, MPG, DIRECT...: leave it to the VIF
            }
        }
        i += size;
    }
    return false;
}
}  // namespace

uint64_t g_batch_ref[8];  // calls, off, untagged, not-queue, no-mesh, scan-fail, not-bypassed, skipped
void batch_ref_report() {
    std::fprintf(stderr, "[native] dma batch ref: calls=%llu off=%llu untagged=%llu other_kind=%llu no_mesh=%llu "
                 "scan_fail=%llu not_bypassed=%llu skipped=%llu\n",
                 (unsigned long long)g_batch_ref[0], (unsigned long long)g_batch_ref[1], (unsigned long long)g_batch_ref[2],
                 (unsigned long long)g_batch_ref[3], (unsigned long long)g_batch_ref[4], (unsigned long long)g_batch_ref[5],
                 (unsigned long long)g_batch_ref[6], (unsigned long long)g_batch_ref[7]);
}

bool dma_batch_ref(uint32_t tag, uint32_t addr, uint32_t qwc) {
    static const bool on = [] { const char *e = std::getenv("EOD_DMA_BATCH_SKIP"); return !e || e[0] != '0'; }();
    static const bool hooked = (diff_add_exit_report(batch_ref_report), true);
    (void)hooked;
    ++g_batch_ref[0];
    if (!on || !qwc || !vu1_bypass_enabled() || diff_in_original_side()) { ++g_batch_ref[1]; return false; }
    {
        FeedLock lk;
        uint32_t start = 0;
        const Tagged *t = g_tags.find_containing(tag, &start);
        if (!t || t->range || t->empty_bypass || start != tag || t->packet.batch + 0x38 != addr) {
            ++g_batch_ref[2];
            return false;
        }
        static const bool world = [] { const char *e = std::getenv("EOD_DMA_WORLD_SKIP"); return !e || e[0] != '0'; }();
        if (t->packet.kind != KIND_QUEUE && !(world && t->packet.kind == KIND_WORLD)) { ++g_batch_ref[3]; return false; }
        if (t->packet.mesh == 0) { ++g_batch_ref[4]; return false; }
    }
    uint32_t program = 0, itop = 0;
    const uint32_t *tag_vif = reinterpret_cast<const uint32_t *>(g_ram + (tag & (EE_RAM_SIZE - 1)) + 8);
    for (int i = 0; i < 2; i++)
        if (((tag_vif[i] >> 24) & 0x7F) == 0x04) itop = tag_vif[i] & 0x3FF;
    if ((addr & 0x80000000u) || addr + qwc * 16 > EE_RAM_SIZE) return false;
    if (!scan_batch_start(reinterpret_cast<const uint32_t *>(g_ram + addr), qwc * 4, program, itop)) {
        ++g_batch_ref[5];
        return false;
    }
    WorldTextureLod lod{};
    bool continuation = false, bypass = false;
    vu1_start(program, itop, false, lod, continuation, &bypass);
    ++g_batch_ref[bypass ? 7 : 6];
    return bypass;
}

// A reservation is spatial provenance, not permission to skip another VU
// program that happens to lie within it. Each immediate sender emits these
// draw entries (0x361468, 0x364068, 0x3645B8 and 0x364328).
bool range_draw_program(uint32_t kind, uint32_t program) {
    switch (kind) {
    case KIND_PARTICLE: return program == 0x08e0;
    case KIND_SPRITE: return program == 0x01b8 || program == 0x05e0;
    case KIND_WATER: case KIND_FLARE: case KIND_IMMEDIATE: case KIND_COCKPIT: case KIND_HUD:
        return program == 0x0270;
    default: return false;
    }
}

bool vu1_start(uint32_t program, uint32_t itop, bool continuation, WorldTextureLod &world_lod,
               bool &clipped_world_continuation, bool *bypass_vu1) {
    if (bypass_vu1) *bypass_vu1 = false;
    if (!enabled()) return false;
    static bool g_obj_bypassed = false;
    if (program != 0x0D48) g_queue_candidate = {};
    const uint32_t tag = g_vif1_dma_tag;
    std::vector<Mesh *> meshes;
    Packet p;
    std::shared_ptr<const WorldTextureIndices> world_indices;
    std::unique_ptr<QueueMaterial> indexed_queue;
    bool found = false;
    bool empty_bypass = false;
    bool retire_world_leaf = false;
    std::shared_ptr<Mesh> geometry;
    {
        FeedLock lk;
        uint32_t tag_start = 0;
        Tagged *t = g_tags.find_containing(tag, &tag_start);
        if (t) {
            // the tag VIF1 reads must still be the record's DMA REF to its batch data
            if (t->range ? continuation || range_draw_program(t->packet.kind, program)
                         : (MEM_LW(tag + 4) & 0x7FFFFFFF) == t->packet.batch + 0x38) {
                if (t->empty_bypass) {
                    empty_bypass = true;
                } else {
                    p = t->packet;
                    geometry = t->geometry;
                    if (program == 0x0618 && itop == 0x280 && p.itop == itop &&
                        p.kind == KIND_WORLD && tag == tag_start && !t->range &&
                        !diff_in_original_side())
                        clipped_world_continuation = true;
                    if (p.kind == KIND_QUEUE && program == 0x02E0 && itop == 0x80 && tag == tag_start) {
                        indexed_queue = std::move(t->queue_material);
                        if (indexed_queue && indexed_queue->readiness && !diff_in_original_side()) {
                            static const bool hooked = (diff_add_exit_report(queue_candidate_report), true);
                            (void)hooked;
                            g_queue_candidate = {t->dent, indexed_queue->readiness, p.frame, p.serial, tag};
                            ++g_queue_candidates;
                            g_queue_ready += indexed_queue->readiness->ready.load(std::memory_order_acquire);
                        }
                    }
                    if (program == 0x0270 && itop == 0x80) {
                        world_indices = std::move(t->world_indices);
                        if (!world_indices) p.world_texture.index_version = 0;
                    }
                    if (tag == tag_start && t->retire_world_leaf) {
                        // Consume the commit at its first MSCAL. A continuation or stale
                        // reference may still use the marker but cannot retire another leaf.
                        t->retire_world_leaf = false;
                        retire_world_leaf = program == 0x0270 && itop == 0x80;
                    }
                    found = true;
                }
            }
        }
        if (found && !g_new_meshes.empty()) meshes.swap(g_new_meshes);
    }
    if (empty_bypass) {
        if (g_obj_active) {
            if (!g_obj_bypassed) post(CMD_OFF, nullptr, 0);
            g_obj_active = false;
            g_obj_bypassed = false;
            g_sent_key = ~0ull;
        }
        if (bypass_vu1 && vu1_bypass_enabled() &&
            program != 0x2538 && program != 0x25F0 && program != 0x0000 && program != 0x24D8) {
            *bypass_vu1 = true;
        }
        return false;
    }
    if (!found) {
        if (g_obj_active) {
            if (!g_obj_bypassed) post(CMD_OFF, nullptr, 0);
            g_obj_active = false;
            g_obj_bypassed = false;
            g_sent_key = ~0ull;
        }
        return false;
    }
    for (Mesh *m : meshes) post(CMD_MESH, &m, sizeof m);
    const uint64_t key = p.frame << 32 | p.serial;
    if (g_obj_active && key == g_sent_key) {
        if (g_obj_bypassed && bypass_vu1) *bypass_vu1 = true;
        return false;  // another program/continuation of the same record
    }
    if (skin_check() && p.kind == KIND_QUEUE) vu_check(key, program);
    if (p.kind == KIND_QUEUE) p.itop = itop;  // world, water, shadow, flare carry the ITOP their EE packet sets
    p.program = program;
    if (p.kind != KIND_SHADOW && p.kind != KIND_PARTICLE && p.kind != KIND_SPRITE) check(p);  // shadow uses main-viewport cam; particles/sprites use vf2..vf5
    static uint64_t sent_index_version;
    if (world_indices && sent_index_version != world_indices->version) {
        post(CMD_WORLD_TEXTURE_INDICES, world_indices.get(),
             offsetof(WorldTextureIndices, data) + world_texture_index_bytes(world_indices->levels));
        sent_index_version = world_indices->version;
    }
    const bool do_bypass = bypass_vu1 != nullptr && vu1_bypass_enabled() &&
                           p.mesh != 0 && p.kind < KIND_COUNT;
    if (geometry) {
        auto *source = new std::shared_ptr<Mesh>(std::move(geometry));
        post(CMD_TRANSIENT_MESH, &source, sizeof source);
    }
    if (do_bypass && !indexed_queue) {
        post(CMD_OBJ_FINALIZE, &p, sizeof p);
        g_obj_active = true;
        g_obj_bypassed = true;
        g_sent_key = key;
        clipped_world_continuation = false;
        *bypass_vu1 = true;
        return false;
    }
    post(CMD_OBJ, &p, sizeof p);
    if (indexed_queue) {
        auto *owned = indexed_queue.release();
        post(CMD_QUEUE_MATERIAL, &owned, sizeof owned);
    }
    if (do_bypass) {
        post(CMD_DIRECT_FINALIZE, nullptr, 0);
        g_obj_active = true;
        g_obj_bypassed = true;
        g_sent_key = key;
        clipped_world_continuation = false;
        *bypass_vu1 = true;
        return false;
    }
    g_obj_active = true;
    g_obj_bypassed = false;
    g_sent_key = key;
    if (retire_world_leaf) world_lod = p.world_lod;
    return retire_world_leaf;
}

}  // namespace native
