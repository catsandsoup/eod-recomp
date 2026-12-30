// Native C++20 Living World AI Director for Redwood County Open World.
// Drives real EOD cars via native controls (0x1B6C steer, 0x1B70 gas, 0x1B74 brake,
// 0x1B78 drivetrain engage, 0x1B7C handbrake, 0x1B90 gear):
//   - Unified Dual-Lane Road Graph (Section::RouteLines / RouteNodes / RouteLinks)
//   - Fast A* pathfinding across the county + Pure Pursuit lookahead steering
//   - Curvature lookahead braking (West Ridge Touge hairpins & 270-deg ramps)
//   - Forward-cone dynamic overtaking & lane-shifting + stuck/flipped auto-recovery
//   - Layer A: Infinite Per-Track Venue Races (AOI hydration bubble <650m, recycle >900m,
//              8s wrecked auto-respawn, Anoka Suicide Race half-reversed)
//   - Layer B: Endless Highway Traffic & Street-Racing Packs (200-900m AOI ring,
//              70% lane-obeying traffic, 30% aggressive 2-4 car A* racing packs)
#include "open_world_ai.h"
#include "open_world_road_graph.h"
#include "battle_layout.h"
#include "core/cpu.h"
#include "core/engine.h"
#include "core/memory.h"
#include "core/track_world.h"
#include "vfs/custom_map.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <map>
#include <queue>
#include <string>
#include <vector>
#include <unordered_map>

namespace open_world_ai {
namespace {

using namespace eod::open_world_graph;

constexpr uint32_t kMaxCars = battle_layout::kMaxCars;
constexpr uint32_t kInvalidNode = 0xFFFFFFFFu;
constexpr uint32_t kVenuePoolSize = 12u;

bool ram(uint32_t addr, uint32_t size) {
    return addr && !(addr & 3u) && size <= EE_RAM_SIZE && addr <= EE_RAM_SIZE - size;
}
float rf(uint32_t a) {
    uint32_t u = ee_r32(a);
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
void wf(uint32_t a, float f) {
    uint32_t u;
    std::memcpy(&u, &f, 4);
    ee_w32(a, u);
}
void write_controls(uint32_t car, float steer, float gas, float brake, float handbrake, int gear) {
    wf(car + 0x1B6C, steer);
    wf(car + 0x1B70, gas);
    wf(car + 0x1B74, brake);
    wf(car + 0x1B78, 1.0f);
    wf(car + 0x1B7C, handbrake);
    ee_w32(car + 0x1B90, uint32_t(gear));
}

// Teleport a car's physics body + quaternion + forces + car pose cleanly (matching live_link apply_car_pose)
bool teleport_car_to(uint32_t slot, float x, float y, float z, float yaw_rad) {
    const uint32_t count = ee_r32(0x494D28);
    const uint32_t bodies = ee_r32(0x494D30);
    const uint32_t wheels = ee_r32(0x494D34);
    if (slot >= count || slot >= kMaxCars || !ram(bodies, count * 0xB0u) || !ram(wheels, count * 0x1F0u))
        return false;
    const uint32_t body = bodies + 0xB0u * slot;
    const uint32_t wh = wheels + 0x1F0u * slot;
    const float sy = std::sin(yaw_rad), cy = std::cos(yaw_rad);
    const float qy = std::sin(yaw_rad * 0.5f), qw = std::cos(yaw_rad * 0.5f);
    // Body position
    wf(body + 0x00, x); wf(body + 0x04, y); wf(body + 0x08, z);
    // Body 3x3 basis: right=(cy,0,-sy), up=(0,1,0), forward=(sy,0,cy)
    wf(body + 0x10, cy);  wf(body + 0x14, 0.f); wf(body + 0x18, -sy);
    wf(body + 0x20, 0.f); wf(body + 0x24, 1.f); wf(body + 0x28, 0.f);
    wf(body + 0x30, sy);  wf(body + 0x34, 0.f); wf(body + 0x38, cy);
    // Body quaternion (x, y, z, w) at +0x40
    wf(body + 0x40, 0.f); wf(body + 0x44, qy); wf(body + 0x48, 0.f); wf(body + 0x4C, qw);
    // Zero linear vel (+0x50), angular vel (+0x60), accumulated force (+0x90), torque (+0xA0)
    for (uint32_t off : {0x50u, 0x60u, 0x90u, 0xA0u}) {
        wf(body + off + 0u, 0.f); wf(body + off + 4u, 0.f); wf(body + off + 8u, 0.f);
    }
    // Zero wheel suspension state & place 4 wheel hubs cleanly in yaw-aligned world space
    std::array<uint8_t, 0x1F0> zero_wh{};
    ee_write_block(wh, zero_wh.data(), zero_wh.size());
    static constexpr float kWheelLocal[4][3] = {
        {-0.85f, -0.35f,  1.45f},
        { 0.85f, -0.35f,  1.45f},
        {-0.85f, -0.35f, -1.45f},
        { 0.85f, -0.35f, -1.45f},
    };
    for (unsigned w = 0; w < 4; ++w) {
        const float lx = kWheelLocal[w][0], ly = kWheelLocal[w][1], lz = kWheelLocal[w][2];
        const uint32_t hub = wh + 0x40u + w * 0x10u;
        wf(hub + 0x00, x + cy * lx + sy * lz);
        wf(hub + 0x04, y + ly);
        wf(hub + 0x08, z - sy * lx + cy * lz);
    }
    // Mirror pose & zero velocity into Car object (+0x64..+0x90 pose, +0x104 vel, +0x110 angvel)
    const uint32_t car = ee_r32(battle_layout::kParticipantTable + slot * 4u);
    if (ram(car, 0x130u)) {
        wf(car + 0x64, cy);  wf(car + 0x68, 0.f); wf(car + 0x6C, -sy);
        wf(car + 0x70, 0.f); wf(car + 0x74, 1.f); wf(car + 0x78, 0.f);
        wf(car + 0x7C, sy);  wf(car + 0x80, 0.f); wf(car + 0x84, cy);
        wf(car + 0x88, x);   wf(car + 0x8C, y);   wf(car + 0x90, z);
        for (uint32_t off : {0x104u, 0x110u}) {
            wf(car + off + 0u, 0.f); wf(car + off + 4u, 0.f); wf(car + off + 8u, 0.f);
        }
    }
    return true;
}

struct VenueInfo {
    uint8_t region_id = 0;
    uint32_t first_node = 0;
    uint32_t node_count = 0;
    float cx = 0.0f, cz = 0.0f;
    bool is_suicide = false;
    std::string name;
};

struct GraphCache {
    uint64_t generation = 0;
    std::vector<eod::assets::RouteNode> nodes;
    std::vector<uint32_t> links;
    std::vector<uint32_t> hwy_nodes;   // non-venue highway/connector node indices
    std::vector<VenueInfo> venues;     // 13 outer venue race loops
    std::map<std::pair<int, int>, std::vector<uint32_t>> hwy_grid;  // 100 m spatial cells over hwy_nodes
    int active_venue = -1;             // currently hydrated venue index in `venues` (-1 = none)

    static std::pair<int, int> cell_of(float x, float z) {
        return {int(std::floor(x / 100.0f)), int(std::floor(z / 100.0f))};
    }

    bool ensure_loaded() {
        const uint64_t gen = eod::engine::active_generation();
        const eod::core::TrackWorld* world = eod::engine::active_track();
        if (!world || !gen) return false;
        if (gen == generation && !nodes.empty()) return true;

        generation = gen;
        nodes.clear();
        links.clear();
        hwy_nodes.clear();
        venues.clear();
        hwy_grid.clear();
        active_venue = -1;

        const auto rlines = world->file().get<eod::assets::RouteLine>(eod::assets::Section::RouteLines);
        const auto rnodes = world->file().get<eod::assets::RouteNode>(eod::assets::Section::RouteNodes);
        const auto rlinks = world->file().get<uint32_t>(eod::assets::Section::RouteLinks);
        if (rnodes.empty() || rlinks.empty()) return false;

        nodes.assign(rnodes.begin(), rnodes.end());
        links.assign(rlinks.begin(), rlinks.end());

        for (uint32_t i = 0; i < nodes.size(); ++i) {
            if ((nodes[i].flags & RN_VENUE_LOOP) == 0u) {
                hwy_nodes.push_back(i);
                hwy_grid[cell_of(nodes[i].pos[0], nodes[i].pos[2])].push_back(i);
            }
        }

        // Index the primary race loop for each outer track (region_id >= 2)
        std::map<uint8_t, VenueInfo> best_venue;
        for (const auto& rl : rlines) {
            if (rl.node_count < 8 || rl.first_node >= nodes.size()) continue;
            const auto& n0 = nodes[rl.first_node];
            if ((n0.flags & RN_VENUE_LOOP) == 0u) continue;
            const uint8_t reg = unpack_region_id(n0.lanes);
            if (reg < 2) continue;
            auto it = best_venue.find(reg);
            if (it == best_venue.end() || rl.node_count > it->second.node_count) {
                double sx = 0.0, sz = 0.0;
                const uint32_t end = std::min<uint32_t>(uint32_t(nodes.size()), rl.first_node + rl.node_count);
                for (uint32_t k = rl.first_node; k < end; ++k) {
                    sx += nodes[k].pos[0];
                    sz += nodes[k].pos[2];
                }
                const uint32_t cnt = std::max(1u, end - rl.first_node);
                VenueInfo vi;
                vi.region_id = reg;
                vi.first_node = rl.first_node;
                vi.node_count = end - rl.first_node;
                vi.cx = float(sx / cnt);
                vi.cz = float(sz / cnt);
                vi.is_suicide = (n0.flags & RN_SUICIDE_REV) != 0u;
                vi.name = std::string(world->str(rl.name));
                best_venue[reg] = std::move(vi);
            }
        }
        for (auto& [reg, vi] : best_venue) venues.push_back(std::move(vi));

        std::fprintf(stderr, "[open-world-ai] loaded road graph: %zu nodes (%zu hwy), %zu links, %zu venue loops\n",
                     nodes.size(), hwy_nodes.size(), links.size(), venues.size());
        return !hwy_nodes.empty();
    }

    uint32_t nearest_hwy_node(float x, float z, float max_r = 450.0f) const {
        const auto [cx0, cz0] = cell_of(x, z);
        const int rad = std::max(1, int(std::ceil(max_r / 100.0f)));
        float best_d2 = max_r * max_r;
        uint32_t best = kInvalidNode;
        for (int dz = -rad; dz <= rad; ++dz) {
            for (int dx = -rad; dx <= rad; ++dx) {
                auto it = hwy_grid.find({cx0 + dx, cz0 + dz});
                if (it == hwy_grid.end()) continue;
                for (uint32_t idx : it->second) {
                    const float ddx = nodes[idx].pos[0] - x, ddz = nodes[idx].pos[2] - z;
                    const float d2 = ddx * ddx + ddz * ddz;
                    if (d2 < best_d2) { best_d2 = d2; best = idx; }
                }
            }
        }
        return best;
    }

    // Fast A* pathfinding over the unified road graph (capped at 2000 expansions for <0.15ms runtime)
    bool plan_astar(uint32_t start, uint32_t goal, std::vector<uint32_t>& out_path) const {
        out_path.clear();
        if (start >= nodes.size() || goal >= nodes.size() || start == goal) return false;
        const float gx = nodes[goal].pos[0], gz = nodes[goal].pos[2];
        auto heur = [&](uint32_t u) -> float {
            return std::hypot(nodes[u].pos[0] - gx, nodes[u].pos[2] - gz) / 42.0f;
        };
        struct QItem {
            float f;
            uint32_t u;
            bool operator>(const QItem& o) const { return f > o.f; }
        };
        std::priority_queue<QItem, std::vector<QItem>, std::greater<QItem>> pq;
        std::unordered_map<uint32_t, float> g_score;
        std::unordered_map<uint32_t, uint32_t> parent;
        g_score.reserve(512);
        parent.reserve(512);
        g_score[start] = 0.0f;
        pq.push({heur(start), start});

        uint32_t best_reached = start;
        float best_h = heur(start);
        uint32_t expanded = 0;
        while (!pq.empty() && expanded < 2000) {
            const auto [f, u] = pq.top();
            pq.pop();
            if (u == goal) { best_reached = goal; break; }
            ++expanded;
            const float gu = g_score[u];
            const auto& nu = nodes[u];
            for (uint32_t li = 0; li < nu.link_count; ++li) {
                const uint32_t lidx = nu.first_link + li;
                if (lidx >= links.size()) continue;
                const uint32_t v = links[lidx];
                if (v >= nodes.size()) continue;
                const float d = std::hypot(nodes[v].pos[0] - nu.pos[0], nodes[v].pos[2] - nu.pos[2]);
                const float spd = std::max(10.0f, unpack_speed_limit_mps(nodes[v].lanes));
                const float ng = gu + d / spd;
                auto it = g_score.find(v);
                if (it == g_score.end() || ng < it->second) {
                    g_score[v] = ng;
                    parent[v] = u;
                    const float hv = heur(v);
                    if (hv < best_h) { best_h = hv; best_reached = v; }
                    pq.push({ng + hv, v});
                }
            }
        }
        if (best_reached == start) return false;
        uint32_t cur = best_reached;
        while (cur != start && out_path.size() < 256) {
            out_path.push_back(cur);
            auto it = parent.find(cur);
            if (it == parent.end()) break;
            cur = it->second;
        }
        std::reverse(out_path.begin(), out_path.end());
        return !out_path.empty();
    }
};

enum class AiRole : uint8_t { HighwayTraffic = 0, StreetRacer = 1, VenueRacer = 2 };

struct AiCarState {
    uint32_t car = 0;
    AiRole role = AiRole::HighwayTraffic;
    uint32_t cur_node = kInvalidNode;
    int venue_idx = -1;
    bool venue_reverse = false;  // Anoka Suicide Race half-reversed!
    std::vector<uint32_t> path;
    size_t path_pos = 0;
    float lat_offset = 0.0f;
    float last_t = 0.0f;
    float stuck_t = 0.0f;
    float reverse_until = 0.0f;
    float dead_since = -1.0f;
    bool hydrated = false;
};

GraphCache g_graph;
std::array<AiCarState, kMaxCars> g_ai{};
uint64_t g_rng = 0x454F444149323032ULL;

uint32_t next_rng() {
    g_rng = g_rng * 6364136223846793005ULL + 1442695040888963407ULL;
    return uint32_t(g_rng >> 32);
}

bool pos_has_clearance(float x, float z, uint32_t skip_slot, uint32_t count, float min_gap = 16.0f) {
    const float g2 = min_gap * min_gap;
    for (uint32_t i = 0; i < count && i < kMaxCars; ++i) {
        if (i == skip_slot) continue;
        const uint32_t c = ee_r32(battle_layout::kParticipantTable + i * 4u);
        if (!ram(c, 0x100u)) continue;
        const float dx = rf(c + 0x88) - x, dz = rf(c + 0x90) - z;
        if (dx * dx + dz * dz < g2) return false;
    }
    return true;
}

uint32_t pick_aoi_highway_node(float px, float pz, uint32_t slot, uint32_t count) {
    if (g_graph.hwy_nodes.empty()) return kInvalidNode;
    const auto [cx0, cz0] = GraphCache::cell_of(px, pz);
    std::vector<uint32_t> candidates;
    candidates.reserve(128);
    // Search 200 m .. 750 m ring around player
    for (int dz = -7; dz <= 7; ++dz) {
        for (int dx = -7; dx <= 7; ++dx) {
            auto it = g_graph.hwy_grid.find({cx0 + dx, cz0 + dz});
            if (it == g_graph.hwy_grid.end()) continue;
            for (uint32_t idx : it->second) {
                const float d = std::hypot(g_graph.nodes[idx].pos[0] - px, g_graph.nodes[idx].pos[2] - pz);
                if (d >= 180.0f && d <= 760.0f) candidates.push_back(idx);
            }
        }
    }
    if (candidates.empty()) return g_graph.hwy_nodes[next_rng() % g_graph.hwy_nodes.size()];
    for (int tries = 0; tries < 12; ++tries) {
        const uint32_t idx = candidates[next_rng() % candidates.size()];
        const auto& rn = g_graph.nodes[idx];
        if (pos_has_clearance(rn.pos[0], rn.pos[2], slot, count, 18.0f)) return idx;
    }
    return candidates[next_rng() % candidates.size()];
}

uint32_t next_link_for(uint32_t u, const AiCarState& st) {
    if (u >= g_graph.nodes.size()) return kInvalidNode;
    const auto& nu = g_graph.nodes[u];
    if (nu.link_count == 0) return kInvalidNode;
    if (nu.link_count == 1) {
        const uint32_t idx = nu.first_link;
        return idx < g_graph.links.size() ? g_graph.links[idx] : kInvalidNode;
    }
    // At junctions: Traffic stays on highway nodes when possible; picks randomly among valid links
    std::array<uint32_t, 8> opts{};
    uint32_t nopt = 0;
    for (uint32_t li = 0; li < nu.link_count && nopt < 8; ++li) {
        const uint32_t lidx = nu.first_link + li;
        if (lidx >= g_graph.links.size()) continue;
        const uint32_t v = g_graph.links[lidx];
        if (v >= g_graph.nodes.size()) continue;
        if (st.role == AiRole::HighwayTraffic && (g_graph.nodes[v].flags & RN_VENUE_LOOP)) continue;
        opts[nopt++] = v;
    }
    if (nopt == 0) {
        const uint32_t idx = nu.first_link;
        return idx < g_graph.links.size() ? g_graph.links[idx] : kInvalidNode;
    }
    return opts[next_rng() % nopt];
}

void hydrate_car_at_node(uint32_t slot, uint32_t node_idx, bool reverse_dir,
                         const eod::vfs::CustomMap* cmap) {
    if (node_idx >= g_graph.nodes.size()) return;
    const auto& rn = g_graph.nodes[node_idx];
    float y = rn.pos[1] + 0.55f;
    if (cmap) {
        eod::physics::MapContact hit{};
        if (cmap->collision.ground({rn.pos[0], rn.pos[1] + 3.0f, rn.pos[2]}, rn.pos[1] - 8.0f, hit)) {
            y = hit.point[1] + 0.55f;
        }
    }
    const float tx = reverse_dir ? -rn.tangent[0] : rn.tangent[0];
    const float tz = reverse_dir ? -rn.tangent[2] : rn.tangent[2];
    const float yaw = std::atan2(tx, tz);
    teleport_car_to(slot, rn.pos[0], y, rn.pos[2], yaw);
}

void update_venue_aoi(float px, float pz, uint32_t count, const eod::vfs::CustomMap* cmap) {
    if (g_graph.venues.empty() || count < 10) return;
    // Check if currently hydrated venue is > 900 m away -> recycle
    if (g_graph.active_venue >= 0 && g_graph.active_venue < int(g_graph.venues.size())) {
        const auto& v = g_graph.venues[g_graph.active_venue];
        if (std::hypot(px - v.cx, pz - v.cz) > 900.0f) {
            g_graph.active_venue = -1;
        }
    }
    // Check if player entered within 650 m of any outer venue -> hydrate Venue Pool!
    if (g_graph.active_venue < 0) {
        int nearest = -1;
        float best_d = 650.0f;
        for (int vi = 0; vi < int(g_graph.venues.size()); ++vi) {
            const float d = std::hypot(px - g_graph.venues[vi].cx, pz - g_graph.venues[vi].cz);
            if (d < best_d) { best_d = d; nearest = vi; }
        }
        if (nearest >= 0) {
            g_graph.active_venue = nearest;
            const auto& v = g_graph.venues[nearest];
            const uint32_t pool_start = (count > kVenuePoolSize + 1) ? (count - kVenuePoolSize) : 1u;
            const uint32_t pool_n = count - pool_start;
            for (uint32_t k = 0; k < pool_n; ++k) {
                const uint32_t sl = pool_start + k;
                auto& s = g_ai[sl];
                s.role = AiRole::VenueRacer;
                s.venue_idx = nearest;
                s.venue_reverse = v.is_suicide && ((k & 1u) != 0u);  // Anoka Suicide Race: half reversed!
                s.cur_node = v.first_node + (k * v.node_count / std::max(1u, pool_n)) % v.node_count;
                s.path.clear();
                s.path_pos = 0;
                s.stuck_t = 0.0f;
                s.hydrated = true;
                hydrate_car_at_node(sl, s.cur_node, s.venue_reverse, cmap);
            }
            std::fprintf(stderr, "[open-world-ai] Layer A hydrated %u cars into %s%s\n",
                         pool_n, v.name.c_str(), v.is_suicide ? " (SUICIDE RACE)" : "");
        }
    }
}

}  // namespace

void reset() {
    g_ai = {};
    g_graph.active_venue = -1;
}

bool drive_slot(uint32_t slot, uint32_t car, uint32_t master, uint32_t count) {
    const auto cmap = eod::vfs::active_map();
    if (!cmap || cmap->visual_track.empty()) return false;
    if (!g_graph.ensure_loaded()) return false;
    if (slot == 0 || slot >= kMaxCars) return false;

    const float now = rf(0x3CDACC);
    const float x = rf(car + 0x88), z = rf(car + 0x90);
    if (!std::isfinite(now) || !std::isfinite(x) || !std::isfinite(z)) return true;

    const bool active = ee_r32(master + 4) == 1 && ee_r32(0x3CF198) && !ee_r32(0x44744C) && !ee_r32(0x447454);
    const bool dead = ee_r32(master + 0x458 + slot * 0x50) != 0;

    auto& s = g_ai[slot];
    if (s.car != car || now < s.last_t) {
        s = {};
        s.car = car;
        s.last_t = now;
        const bool is_venue_slot = (count >= kVenuePoolSize + 4) && (slot >= count - kVenuePoolSize);
        if (is_venue_slot) {
            s.role = AiRole::HighwayTraffic;  // cruises highways until a venue hydrates it!
        } else {
            // 70% Cruising Highway Traffic, 30% Aggressive Street-Racing Packs
            s.role = ((slot % 10u) < 3u) ? AiRole::StreetRacer : AiRole::HighwayTraffic;
        }
    }
    const float dt = std::clamp(now - s.last_t, 0.0f, 0.1f);
    s.last_t = now;

    if (!active) {
        write_controls(car, 0.f, 0.f, 1.f, 0.f, -10);
        return true;
    }

    // Player 0 position for AOI rings
    const uint32_t p0_car = ee_r32(battle_layout::kParticipantTable);
    const float px = ram(p0_car, 0x100u) ? rf(p0_car + 0x88) : 0.0f;
    const float pz = ram(p0_car, 0x100u) ? rf(p0_car + 0x90) : 0.0f;

    // Update Layer A Venue AOI bubble once per frame (triggered on slot 1)
    if (slot == 1) update_venue_aoi(px, pz, count, cmap.get());

    // Auto-respawn wrecked cars after 8 s
    if (dead) {
        if (s.dead_since < 0.0f) s.dead_since = now;
        write_controls(car, 0.f, 0.f, 1.f, 0.f, -10);
        if (now - s.dead_since > 8.0f) {
            ee_w32(master + 0x458 + slot * 0x50, 0);  // clear wrecked flag
            s.dead_since = -1.0f;
            if (s.cur_node != kInvalidNode) hydrate_car_at_node(slot, s.cur_node, s.venue_reverse, cmap.get());
        }
        return true;
    }
    s.dead_since = -1.0f;

    // Layer A vs Layer B AOI hydration & recycling
    const bool in_active_venue = (s.role == AiRole::VenueRacer && s.venue_idx == g_graph.active_venue && s.venue_idx >= 0);
    if (s.role == AiRole::VenueRacer && !in_active_venue) {
        s.role = AiRole::HighwayTraffic;
        s.venue_idx = -1;
        s.venue_reverse = false;
        s.hydrated = false;
    }

    const float dist_to_player = std::hypot(x - px, z - pz);
    if (!in_active_venue && (!s.hydrated || dist_to_player > 950.0f || s.cur_node >= g_graph.nodes.size())) {
        const uint32_t spawn_node = pick_aoi_highway_node(px, pz, slot, count);
        if (spawn_node != kInvalidNode) {
            s.cur_node = spawn_node;
            s.path.clear();
            s.path_pos = 0;
            s.stuck_t = 0.0f;
            s.hydrated = true;
            hydrate_car_at_node(slot, spawn_node, false, cmap.get());
            // Street-Racing Packs plan a real A* route to a distant highway node!
            if (s.role == AiRole::StreetRacer && !g_graph.hwy_nodes.empty()) {
                const uint32_t goal = g_graph.hwy_nodes[next_rng() % g_graph.hwy_nodes.size()];
                g_graph.plan_astar(spawn_node, goal, s.path);
            }
        }
        return true;
    }

    // Advance current node along path / venue loop / highway links
    if (s.cur_node >= g_graph.nodes.size()) {
        s.cur_node = g_graph.nearest_hwy_node(x, z, 500.0f);
        if (s.cur_node == kInvalidNode) return true;
    }

    auto advance_node = [&](uint32_t u) -> uint32_t {
        if (in_active_venue) {
            const auto& v = g_graph.venues[s.venue_idx];
            const uint32_t rel = (u >= v.first_node && u < v.first_node + v.node_count) ? (u - v.first_node) : 0u;
            const uint32_t next_rel = s.venue_reverse ? ((rel + v.node_count - 1) % v.node_count)
                                                      : ((rel + 1) % v.node_count);
            return v.first_node + next_rel;
        }
        if (s.path_pos < s.path.size()) {
            return s.path[s.path_pos++];
        }
        if (s.role == AiRole::StreetRacer && !g_graph.hwy_nodes.empty()) {
            const uint32_t goal = g_graph.hwy_nodes[next_rng() % g_graph.hwy_nodes.size()];
            if (g_graph.plan_astar(u, goal, s.path)) {
                s.path_pos = 0;
                return s.path[s.path_pos++];
            }
        }
        const uint32_t nxt = next_link_for(u, s);
        return nxt != kInvalidNode ? nxt : u;
    };

    // Snap forward if close to current node
    for (int step = 0; step < 3; ++step) {
        const auto& cn = g_graph.nodes[s.cur_node];
        const float d = std::hypot(cn.pos[0] - x, cn.pos[2] - z);
        if (d < 16.0f) {
            s.cur_node = advance_node(s.cur_node);
        } else {
            break;
        }
    }

    const float vx = rf(car + 0x104), vz = rf(car + 0x10C);
    const float speed = std::hypot(vx, vz);
    if (!std::isfinite(speed) || speed > 110.0f) {
        hydrate_car_at_node(slot, s.cur_node, s.venue_reverse, cmap.get());
        write_controls(car, 0.f, 0.2f, 0.f, 0.f, -10);
        return true;
    }
    const float rx = rf(car + 0x64), rz = rf(car + 0x6C);
    const float uy = rf(car + 0x74);  // chassis up.y
    const float fx = rf(car + 0x7C), fz = rf(car + 0x84);

    // Pure Pursuit Lookahead + Curvature Lookahead Braking (scan 4 nodes ahead)
    const float lookahead_m = std::clamp(9.0f + speed * 0.55f, 9.0f, 34.0f);
    uint32_t target_node = s.cur_node;
    float accum_d = std::hypot(g_graph.nodes[target_node].pos[0] - x, g_graph.nodes[target_node].pos[2] - z);
    float min_speed_limit = unpack_speed_limit_mps(g_graph.nodes[target_node].lanes);
    uint32_t probe = target_node;
    size_t probe_path = s.path_pos;
    for (int k = 0; k < 5; ++k) {
        uint32_t nxt = kInvalidNode;
        if (in_active_venue) {
            const auto& v = g_graph.venues[s.venue_idx];
            const uint32_t rel = (probe >= v.first_node && probe < v.first_node + v.node_count) ? (probe - v.first_node) : 0u;
            nxt = v.first_node + (s.venue_reverse ? ((rel + v.node_count - 1) % v.node_count) : ((rel + 1) % v.node_count));
        } else if (probe_path < s.path.size()) {
            nxt = s.path[probe_path++];
        } else {
            const auto& np = g_graph.nodes[probe];
            if (np.link_count > 0 && np.first_link < g_graph.links.size()) nxt = g_graph.links[np.first_link];
        }
        if (nxt == kInvalidNode || nxt >= g_graph.nodes.size()) break;
        const float seg = std::hypot(g_graph.nodes[nxt].pos[0] - g_graph.nodes[probe].pos[0],
                                     g_graph.nodes[nxt].pos[2] - g_graph.nodes[probe].pos[2]);
        accum_d += seg;
        probe = nxt;
        if (accum_d <= lookahead_m + 10.0f) target_node = probe;
        min_speed_limit = std::min(min_speed_limit, unpack_speed_limit_mps(g_graph.nodes[probe].lanes));
    }

    // Forward-Cone Dynamic Overtaking & Lane-Shifting
    float desired_lat = 0.0f;
    float speed_cap_override = 1e9f;
    const float lane_hw = std::clamp(g_graph.nodes[target_node].width, 5.0f, 16.0f);
    for (uint32_t i = 0; i < count && i < kMaxCars; ++i) {
        if (i == slot) continue;
        const uint32_t oc = ee_r32(battle_layout::kParticipantTable + i * 4u);
        if (!ram(oc, 0x110u)) continue;
        const float ddx = rf(oc + 0x88) - x, ddz = rf(oc + 0x90) - z;
        const float fwd_d = ddx * fx + ddz * fz;
        if (fwd_d < 3.5f || fwd_d > 38.0f) continue;
        const float lat_d = ddx * rx + ddz * rz;
        if (std::abs(lat_d) < 3.5f) {
            // Slower car directly ahead: shift smoothly away to overtake!
            desired_lat = (lat_d >= 0.0f) ? -std::min(4.8f, lane_hw * 0.42f) : std::min(4.8f, lane_hw * 0.42f);
            if (fwd_d < 12.0f) speed_cap_override = std::min(speed_cap_override, std::hypot(rf(oc + 0x104), rf(oc + 0x10C)) * 0.9f);
            break;
        }
    }
    s.lat_offset += (desired_lat - s.lat_offset) * std::min(1.0f, dt * 3.5f);

    const auto& tn = g_graph.nodes[target_node];
    const float t_tan_x = s.venue_reverse ? -tn.tangent[0] : tn.tangent[0];
    const float t_tan_z = s.venue_reverse ? -tn.tangent[2] : tn.tangent[2];
    const float t_rx = t_tan_z, t_rz = -t_tan_x;
    const float tx = tn.pos[0] + t_rx * s.lat_offset;
    const float tz = tn.pos[2] + t_rz * s.lat_offset;

    const float dx = tx - x, dz = tz - z;
    const float dist = std::max(0.1f, std::hypot(dx, dz));
    const float local_lat = (dx * rx + dz * rz) / dist;
    const float local_fwd = (dx * fx + dz * fz) / dist;
    const float angle = std::atan2(local_lat, local_fwd);
    float steer = std::clamp(angle * 1.35f, -1.0f, 1.0f);

    // Stuck / Flipped Auto-Recovery
    if (speed < 1.2f || uy < 0.25f) {
        s.stuck_t += dt;
        if (s.stuck_t > 2.0f && s.stuck_t <= 3.5f && now > s.reverse_until) {
            s.reverse_until = now + 1.1f;
        } else if (s.stuck_t > 4.8f || uy < 0.1f) {
            hydrate_car_at_node(slot, s.cur_node, s.venue_reverse, cmap.get());
            s.stuck_t = 0.0f;
            s.reverse_until = 0.0f;
            write_controls(car, 0.f, 0.5f, 0.f, 0.f, -10);
            return true;
        }
    } else {
        s.stuck_t = std::max(0.0f, s.stuck_t - dt * 2.0f);
    }

    if (now < s.reverse_until) {
        write_controls(car, -steer * 0.7f, 0.85f, 0.f, 0.f, -1);
        return true;
    }

    // Target speed scaled by AI role + turn angle + overtaking clearance
    const float role_mult = (s.role == AiRole::StreetRacer) ? 1.22f
                          : (s.role == AiRole::VenueRacer ? 1.15f : 0.84f);
    float desired_speed = std::min(min_speed_limit * role_mult, speed_cap_override);
    if (std::abs(angle) > 0.45f) desired_speed = std::min(desired_speed, 16.0f);

    float gas = 1.0f, brake = 0.0f, handbrake = 0.0f;
    if (speed > desired_speed + 2.0f) {
        gas = 0.05f;
        brake = std::clamp((speed - desired_speed) * 0.12f, 0.15f, 0.85f);
    } else if (speed > desired_speed) {
        gas = 0.35f;
    }
    if (std::abs(angle) > 0.85f && speed > 14.0f) handbrake = 0.35f;

    write_controls(car, steer, gas, brake, handbrake, -10);
    return true;
}

namespace {
struct Registrar {
    Registrar() {
        g_drive_slot_hook = &drive_slot;
        g_reset_hook = &reset;
    }
} g_registrar;
}  // namespace

}  // namespace open_world_ai
