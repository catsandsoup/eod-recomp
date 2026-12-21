#include "cooker/retail_formats.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <unordered_map>
#include <unordered_set>

namespace eod::cooker {
namespace {

constexpr uint32_t kEmptySlot = 0xE3E3E3E3u;
constexpr uint32_t kNodeGroup  = 0x000u;
constexpr uint32_t kNodeLeaf   = 0x004u;
constexpr uint32_t kNodeCondA  = 0x101u;
constexpr uint32_t kNodeSphere = 0x102u;
constexpr uint32_t kNodeCondB  = 0x103u;

inline uint32_t rd_u32(const uint8_t *p, size_t o) {
    uint32_t v = 0;
    std::memcpy(&v, p + o, 4);
    return v;
}
inline int32_t rd_s32(const uint8_t *p, size_t o) {
    int32_t v = 0;
    std::memcpy(&v, p + o, 4);
    return v;
}
inline uint16_t rd_u16(const uint8_t *p, size_t o) {
    uint16_t v = 0;
    std::memcpy(&v, p + o, 2);
    return v;
}
inline float rd_f32(const uint8_t *p, size_t o) {
    float v = 0.0f;
    std::memcpy(&v, p + o, 4);
    return v;
}
inline float bits_to_f32(uint32_t u) {
    float f = 0.0f;
    std::memcpy(&f, &u, 4);
    return f;
}

std::string read_cstr(const uint8_t *p, size_t max_len) {
    const size_t n = ::strnlen(reinterpret_cast<const char *>(p), max_len);
    return std::string(reinterpret_cast<const char *>(p), n);
}

uint64_t fnv1a64(const void *data, size_t len, uint64_t h = 0xCBF29CE484222325ull) {
    const uint8_t *p = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < len; ++i) {
        h ^= p[i];
        h *= 0x100000001B3ull;
    }
    return h;
}

void compute_model_bounds(DecodedModel &m) {
    bool any = false;
    float lo[3] = {0.f, 0.f, 0.f}, hi[3] = {0.f, 0.f, 0.f};
    uint64_t gh = 0xCBF29CE484222325ull;
    uint32_t tris = 0;
    for (const auto &part : m.parts) {
        tris += static_cast<uint32_t>(part.indices.size() / 3u);
        gh = fnv1a64(&part.geometry_hash, sizeof(part.geometry_hash), gh);
        for (const auto &v : part.vertices) {
            if (!any) {
                for (int k = 0; k < 3; ++k) lo[k] = hi[k] = v.pos[k];
                any = true;
            } else {
                for (int k = 0; k < 3; ++k) {
                    lo[k] = std::min(lo[k], v.pos[k]);
                    hi[k] = std::max(hi[k], v.pos[k]);
                }
            }
        }
    }
    m.tri_count = tris;
    m.geometry_hash = gh;
    if (any) {
        for (int k = 0; k < 3; ++k) {
            m.bbox_min[k] = lo[k];
            m.bbox_max[k] = hi[k];
            m.center[k] = 0.5f * (lo[k] + hi[k]);
        }
        float max_r2 = 0.0f;
        for (const auto &part : m.parts) {
            for (const auto &v : part.vertices) {
                const float dx = v.pos[0] - m.center[0];
                const float dy = v.pos[1] - m.center[1];
                const float dz = v.pos[2] - m.center[2];
                max_r2 = std::max(max_r2, dx * dx + dy * dy + dz * dz);
            }
        }
        m.radius = std::sqrt(max_r2);
    }
}

void recompute_hashes_after_shift(DecodedModel &m) {
    uint64_t mh = 0xCBF29CE484222325ull;
    for (auto &part : m.parts) {
        uint64_t h = fnv1a64(part.texture.data(), part.texture.size());
        h = fnv1a64(part.vertices.data(), part.vertices.size() * sizeof(MeshVertex), h);
        part.geometry_hash = fnv1a64(part.indices.data(), part.indices.size() * sizeof(uint32_t), h);
        mh = fnv1a64(&part.geometry_hash, sizeof(part.geometry_hash), mh);
    }
    m.geometry_hash = mh;
}

void decode_part_stream(const uint8_t *buf, size_t start, size_t end, DecodedPart &part) {
    constexpr size_t kSlots = 1024;
    std::vector<std::array<uint32_t, 4>> slot_data(kSlots, {0, 0, 0, 0});
    std::vector<std::array<uint32_t, 4>> raw_data(kSlots, {0, 0, 0, 0});
    std::vector<uint8_t> slot_valid(kSlots, 0);
    std::vector<uint8_t> raw_valid(kSlots, 0);
    std::vector<uint8_t> slot_vl(kSlots, 0);

    uint32_t cl = 1, wl = 1, mode = 0, mask = 0;
    uint32_t row_reg[4] = {0, 0, 0, 0};
    uint32_t col_reg[4] = {0, 0, 0, 0};
    int32_t last_program = -1;

    auto flush_batch = [&]() {
        if (!slot_valid[0]) return;
        if (last_program == 4) return; // program 4 = extruded shadow-volume proxy batches, never drawn

        const uint32_t nverts = slot_data[0][0] & 0x7FFFu;
        if (nverts < 3 || nverts > 256) return;

        float soff = 0.0f, toff = 0.0f;
        if (slot_valid[198]) {
            const float su = bits_to_f32(slot_data[198][0]);
            const float sv = bits_to_f32(slot_data[198][1]);
            if (std::isfinite(su)) soff = su;
            if (std::isfinite(sv)) toff = sv;
        }
        float offset[3] = {0.f, 0.f, 0.f};
        if (slot_valid[199]) {
            for (int k = 0; k < 3; ++k) {
                const float f = bits_to_f32(slot_data[199][k]);
                offset[k] = std::isfinite(f) ? f : 0.0f;
            }
        }

        struct StripV {
            MeshVertex v;
            DentBinding dent;
            bool adc = false;
        };
        std::vector<StripV> strip;
        strip.reserve(nverts);

        for (uint32_t i = 0; i < nverts; ++i) {
            const uint32_t q_nrm = 1u + 3u * i;
            const uint32_t q_pos = 2u + 3u * i;
            const uint32_t q_uv  = 3u + 3u * i;
            if (q_pos >= kSlots || !slot_valid[q_pos]) break;

            StripV sv{};
            const float px = bits_to_f32(slot_data[q_pos][0]);
            const float py = bits_to_f32(slot_data[q_pos][1]);
            const float pz = bits_to_f32(slot_data[q_pos][2]);
            sv.v.pos[0] = (std::isfinite(px) ? px : 0.0f) + offset[0];
            sv.v.pos[1] = (std::isfinite(py) ? py : 0.0f) + offset[1];
            sv.v.pos[2] = (std::isfinite(pz) ? pz : 0.0f) + offset[2];

            if (q_nrm < kSlots && (raw_valid[q_nrm] & 1u)) {
                sv.adc = ((raw_valid[q_nrm] & 8u) != 0) && ((raw_data[q_nrm][3] & 0x80u) != 0);
                if ((slot_data[q_nrm][0] & 0xFFFFFF00u) == 0x47800000u) {
                    // V4-8 normal unpacked with STROW = 0x47800000
                    sv.v.has_color = false;
                    sv.v.normal[0] = (static_cast<float>(raw_data[q_nrm][0] & 0xFFu) - 128.0f) / 127.0f;
                    sv.v.normal[1] = (static_cast<float>(raw_data[q_nrm][1] & 0xFFu) - 128.0f) / 127.0f;
                    sv.v.normal[2] = (static_cast<float>(raw_data[q_nrm][2] & 0xFFu) - 128.0f) / 127.0f;
                } else {
                    // Baked RGB vertex color (V4-5 shifted <<3 or V4-8 byte)
                    sv.v.color[0] = static_cast<uint8_t>(raw_data[q_nrm][0] & 0xFFu);
                    sv.v.color[1] = static_cast<uint8_t>(raw_data[q_nrm][1] & 0xFFu);
                    sv.v.color[2] = static_cast<uint8_t>(raw_data[q_nrm][2] & 0xFFu);
                    sv.v.color[3] = 0x80u;
                    sv.v.has_color = true;
                    sv.v.normal[0] = 0.0f;
                    sv.v.normal[1] = 1.0f;
                    sv.v.normal[2] = 0.0f;
                }
            } else {
                sv.v.normal[0] = 0.0f;
                sv.v.normal[1] = 1.0f;
                sv.v.normal[2] = 0.0f;
            }

            if (q_uv < kSlots && slot_valid[q_uv]) {
                const float u = bits_to_f32(slot_data[q_uv][0]);
                const float w = bits_to_f32(slot_data[q_uv][1]);
                sv.v.uv[0] = (std::isfinite(u) ? u : 0.0f) + soff;
                sv.v.uv[1] = (std::isfinite(w) ? w : 0.0f) + toff;
            }
            // As in the race VU1 0x2E0 draw, skin words are reverse-ordered
            // from qword 150 and their two float weights have a 32768 bias.
            if (last_program == 0x5C) {
                const uint32_t skin = 150u + nverts - 1u - i;
                if (skin < kSlots && slot_valid[skin]) {
                    const auto& q = slot_data[skin];
                    const float wa = bits_to_f32(q[2]) - 32768.f;
                    const float wb = bits_to_f32(q[3]) - 32768.f;
                    if (q[0] <= 164u && q[1] <= 164u && std::isfinite(wa) && std::isfinite(wb) &&
                        std::abs(wa) <= 2.f && std::abs(wb) <= 2.f) {
                        sv.dent.bone[0]=static_cast<uint16_t>(q[0]);
                        sv.dent.bone[1]=static_cast<uint16_t>(q[1]);
                        sv.dent.weight[0]=wa;sv.dent.weight[1]=wb;sv.dent.valid=true;
                    }
                }
            }
            strip.push_back(sv);
        }
        if (strip.size() < 3) return;

        const uint32_t base_v = static_cast<uint32_t>(part.vertices.size());
        part.batch_starts.push_back(base_v);
        for (const auto &sv : strip) { part.vertices.push_back(sv.v); part.dent_bindings.push_back(sv.dent); }

        uint32_t run_start = 0;
        for (uint32_t i = 0; i < strip.size(); ++i) {
            if (strip[i].adc && (i == 0 || !strip[i - 1].adc)) run_start = i;
            if (i >= 2 && !strip[i].adc) {
                uint32_t a = i - 2, b = i - 1, c = i;
                if (((i - run_start) & 1u) != 0) std::swap(a, b);
                if (part.keep_strip_triangles) {
                    part.strip_indices.push_back(base_v + a);
                    part.strip_indices.push_back(base_v + b);
                    part.strip_indices.push_back(base_v + c);
                }
                const auto &pa = strip[a].v.pos, &pb = strip[b].v.pos, &pc = strip[c].v.pos;
                if ((pa[0] == pb[0] && pa[1] == pb[1] && pa[2] == pb[2]) ||
                    (pb[0] == pc[0] && pb[1] == pc[1] && pb[2] == pc[2]) ||
                    (pa[0] == pc[0] && pa[1] == pc[1] && pa[2] == pc[2])) {
                    continue;
                }
                const float e1x = pb[0] - pa[0], e1y = pb[1] - pa[1], e1z = pb[2] - pa[2];
                const float e2x = pc[0] - pa[0], e2y = pc[1] - pa[1], e2z = pc[2] - pa[2];
                const float gx = e1y * e2z - e1z * e2y;
                const float gy = e1z * e2x - e1x * e2z;
                const float gz = e1x * e2y - e1y * e2x;
                if (gx * gx + gy * gy + gz * gz < 1e-12f) continue;

                const float vnx = strip[a].v.normal[0] + strip[b].v.normal[0] + strip[c].v.normal[0];
                const float vny = strip[a].v.normal[1] + strip[b].v.normal[1] + strip[c].v.normal[1];
                const float vnz = strip[a].v.normal[2] + strip[b].v.normal[2] + strip[c].v.normal[2];
                if (gx * vnx + gy * vny + gz * vnz < 0.0f) std::swap(b, c);
                part.indices.push_back(base_v + a);
                part.indices.push_back(base_v + b);
                part.indices.push_back(base_v + c);
            }
        }
    };

    size_t cursor = start;
    while (cursor + 4 <= end) {
        const uint32_t code = rd_u32(buf, cursor);
        cursor += 4;
        const uint32_t cmd = (code >> 24) & 0x7Fu;
        const uint32_t num = (code >> 16) & 0xFFu;
        const uint32_t imm = code & 0xFFFFu;

        if (cmd == 0x00 || cmd == 0x02 || cmd == 0x03 || cmd == 0x04 ||
            cmd == 0x06 || cmd == 0x07 || cmd == 0x10 || cmd == 0x11 || cmd == 0x13) {
            continue;
        } else if (cmd == 0x01) {
            cl = std::max<uint32_t>(1u, imm & 0xFFu);
            wl = std::max<uint32_t>(1u, (imm >> 8) & 0xFFu);
        } else if (cmd == 0x05) {
            mode = imm & 3u;
        } else if (cmd == 0x20) {
            if (cursor + 4 > end) break;
            mask = rd_u32(buf, cursor);
            cursor += 4;
        } else if (cmd == 0x30) {
            if (cursor + 16 > end) break;
            for (int k = 0; k < 4; ++k) row_reg[k] = rd_u32(buf, cursor + k * 4);
            cursor += 16;
        } else if (cmd == 0x31) {
            if (cursor + 16 > end) break;
            for (int k = 0; k < 4; ++k) col_reg[k] = rd_u32(buf, cursor + k * 4);
            cursor += 16;
        } else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) {
            if (cmd != 0x17) last_program = static_cast<int32_t>(imm);
            flush_batch();
            // Clear per-batch vertex slots (0..197) while preserving part-level UV/position offsets in 198..199.
            std::fill(slot_valid.begin(), slot_valid.begin() + 198, 0);
            std::fill(raw_valid.begin(), raw_valid.begin() + 198, 0);
        } else if (cmd == 0x4A) {
            cursor += size_t(num ? num : 256u) * 8u;
        } else if (cmd == 0x50 || cmd == 0x51) {
            cursor += size_t(imm ? imm : 65536u) * 16u;
        } else if (cmd >= 0x60) {
            const uint32_t vn = (cmd >> 2) & 3u;
            const uint32_t vl = cmd & 3u;
            const bool masked = ((cmd >> 4) & 1u) != 0;
            const uint32_t comps = vn + 1u;
            const uint32_t n = num ? num : 256u;
            const uint32_t bpe = (vl == 3u) ? 2u : ((vl == 0u ? 4u : (vl == 1u ? 2u : 1u)) * comps);
            const uint32_t byte_len = (n * bpe + 3u) & ~3u;
            const uint32_t base_addr = imm & 0x3FFu;
            const bool usn = ((imm >> 14) & 1u) != 0;
            if (cursor + byte_len > end) break;

            size_t data_pos = cursor;
            for (uint32_t i = 0; i < n; ++i) {
                uint32_t e[4] = {0, 0, 0, 0};
                uint32_t e_len = comps;
                if (vl == 3u) {
                    const uint16_t pk = rd_u16(buf, data_pos);
                    data_pos += 2;
                    e[0] = (pk & 0x1Fu) << 3;
                    e[1] = ((pk >> 5) & 0x1Fu) << 3;
                    e[2] = ((pk >> 10) & 0x1Fu) << 3;
                    e[3] = ((pk >> 15) & 1u) << 7;
                    e_len = 4;
                } else {
                    for (uint32_t c = 0; c < comps; ++c) {
                        if (vl == 0u) {
                            e[c] = rd_u32(buf, data_pos);
                            data_pos += 4;
                        } else if (vl == 1u) {
                            const uint16_t h = rd_u16(buf, data_pos);
                            data_pos += 2;
                            e[c] = usn ? uint32_t(h) : uint32_t(int32_t(int16_t(h)));
                        } else {
                            const uint8_t b = buf[data_pos++];
                            e[c] = usn ? uint32_t(b) : uint32_t(int32_t(int8_t(b)));
                        }
                    }
                }
                const uint32_t dst = (wl <= cl) ? (base_addr + (i / wl) * cl + (i % wl)) : (base_addr + i);
                const uint32_t cyc = (wl <= cl) ? (i % wl) : i;
                if (dst < kSlots) {
                    const uint32_t cyc_clamped = std::min(cyc, 3u);
                    for (uint32_t c = 0; c < 4u; ++c) {
                        uint32_t m = masked ? ((mask >> (cyc_clamped * 8u + c * 2u)) & 3u) : 0u;
                        if (c >= e_len) {
                            if (masked) m = 1u;
                            else continue;
                        }
                        if (m == 0u) {
                            uint32_t v = e[c];
                            raw_data[dst][c] = v;
                            raw_valid[dst] |= static_cast<uint8_t>(1u << c);
                            if (mode == 1u) v += row_reg[c];
                            else if (mode == 2u) { v += row_reg[c]; row_reg[c] = v; }
                            slot_data[dst][c] = v;
                        } else if (m == 1u) {
                            slot_data[dst][c] = row_reg[c];
                        } else if (m == 2u) {
                            slot_data[dst][c] = col_reg[cyc_clamped];
                        }
                    }
                    slot_valid[dst] = 1;
                    slot_vl[dst] = static_cast<uint8_t>(vl);
                }
            }
            cursor += byte_len;
        } else {
            break;
        }
    }
}

} // namespace

const char *scene_subtype_name(uint32_t subtype) {
    static constexpr const char *kNames[] = {
        "Simple Model", "Point-Facing", "Axis-Facing", "Dyno", "Sky", "Multi-Facing", "Old Flag",
        "Rotator", "Crowd", "Sun", "People", "People-Zone", "Animation", "Pit-Arm", "Unknown",
        "Ambient", "Shadow", "SunBright", "FogColor", "NamedPoint", "Optional Terrain", "Old Banner",
        "Linear Path", "Linear Drone", "Leader Board", "Cross Fader", "Flare Source", "Fireworks",
        "Water", "Effect source", "Hermite path", "Hermite drone", "Fabric", "Facing Test",
    };
    return subtype < (sizeof(kNames) / sizeof(kNames[0])) ? kNames[subtype] : "Unknown";
}

static bool decode_mesh_part_impl(const uint8_t *data, size_t size, uint32_t part_offset, DecodedPart &out,
                                  bool keep_strip_triangles) {
    out = DecodedPart{};
    out.keep_strip_triangles = keep_strip_triangles;
    if (!data || size_t(part_offset) + 0x38u > size) return false;
    if (std::memcmp(data + part_offset, "4SPS", 4) != 0) return false;
    const uint32_t part_size = rd_u32(data, part_offset + 4);
    if (part_size < 0x38u || size_t(part_offset) + part_size > size) return false;
    out.texture = read_cstr(data + part_offset + 8, 16);
    out.group = rd_u32(data, part_offset + 24);
    decode_part_stream(data, size_t(part_offset) + 0x38u, size_t(part_offset) + part_size, out);
    uint64_t h = fnv1a64(out.texture.data(), out.texture.size());
    h = fnv1a64(out.vertices.data(), out.vertices.size() * sizeof(MeshVertex), h);
    out.geometry_hash = fnv1a64(out.indices.data(), out.indices.size() * sizeof(uint32_t), h);
    return true;
}

bool decode_mesh_part(const uint8_t *data, size_t size, uint32_t part_offset, DecodedPart &out) {
    return decode_mesh_part_impl(data, size, part_offset, out, false);
}

bool decode_model_file(const uint8_t *data, size_t size, DecodedModel &out, std::string &error) {
    out = DecodedModel{};
    if (!data || size < 0x58u) {
        error = "Truncated MODL header";
        return false;
    }
    const uint32_t rec_tbl = rd_u32(data, 0x14);
    if (rec_tbl < 0x58u || rec_tbl > size || (rec_tbl - 0x58u) % 4u != 0u) {
        error = "Invalid MODL record table offset";
        return false;
    }
    out.radius = rd_f32(data, 0x18);
    for (int k = 0; k < 3; ++k) out.center[k] = rd_f32(data, 0x1C + k * 4);
    out.bbox_min = {rd_f32(data, 0x28), rd_f32(data, 0x30), rd_f32(data, 0x38)};
    out.bbox_max = {rd_f32(data, 0x2C), rd_f32(data, 0x34), rd_f32(data, 0x3C)};
    out.header_center = out.center;
    out.header_bbox_min = out.bbox_min;
    out.header_bbox_max = out.bbox_max;

    const uint32_t nslots = (rec_tbl - 0x58u) / 4u;
    for (uint32_t i = 0; i < nslots; ++i) {
        const uint32_t o = rd_u32(data, 0x58u + i * 4u);
        if (o == kEmptySlot || size_t(o) + 8u > size) continue;
        if (std::memcmp(data + o, "4SPS", 4) == 0) {
            DecodedPart p;
            if (decode_mesh_part(data, size, o, p) && (!p.indices.empty() || !p.vertices.empty())) {
                out.parts.push_back(std::move(p));
            }
        } else if (std::memcmp(data + o, "TJRM", 4) == 0) {
            if (size_t(o) + 12u <= size) {
                const uint32_t n = std::min<uint32_t>(rd_u32(data, o + 8), 512u);
                size_t mp = size_t(o) + 12u;
                for (uint32_t k = 0; k < n && mp + 80u <= size; ++k, mp += 80u) {
                    DecodedMarker mk{};
                    mk.name = read_cstr(data + mp, 32);
                    for (int r = 0; r < 9; ++r) mk.rot[r] = rd_f32(data, mp + 32 + r * 4);
                    for (int r = 0; r < 3; ++r) mk.pos[r] = rd_f32(data, mp + 68 + r * 4);
                    out.markers.push_back(std::move(mk));
                }
            }
        }
    }
    compute_model_bounds(out);
    error.clear();
    return true;
}

bool decode_scene_model(const uint8_t *data, size_t size, uint32_t model_offset,
                             uint32_t subtype, const std::string &subtype_name,
                        DecodedModel &out, std::string &error, bool keep_strip_triangles) {
    out = DecodedModel{};
    out.model_offset = model_offset;
    out.subtype = subtype;
    out.subtype_name = subtype_name;
    if (!data || size_t(model_offset) + 0x40u > size) {
        error = "Scene model header out of range";
        return false;
    }
    const uint32_t n_parts = rd_u32(data, model_offset + 0x00);
    const uint32_t part_tbl = rd_u32(data, model_offset + 0x04);
    const uint32_t n_extra = rd_u32(data, model_offset + 0x08);
    const uint32_t n_inst  = rd_u32(data, model_offset + 0x10);
    if (n_parts > 4096u || n_extra > 256u || n_inst > 8192u) {
        error = "Implausible scene model header";
        return false;
    }
    if (size_t(model_offset) + part_tbl + size_t(n_parts) * 4u > size) {
        error = "Scene model part table out of range";
        return false;
    }
    out.radius = rd_f32(data, model_offset + 0x18);
    for (int k = 0; k < 3; ++k) out.center[k] = rd_f32(data, model_offset + 0x1C + k * 4);
    out.bbox_min = {rd_f32(data, model_offset + 0x28), rd_f32(data, model_offset + 0x30), rd_f32(data, model_offset + 0x38)};
    out.bbox_max = {rd_f32(data, model_offset + 0x2C), rd_f32(data, model_offset + 0x34), rd_f32(data, model_offset + 0x3C)};
    out.header_center = out.center;
    out.header_bbox_min = out.bbox_min;
    out.header_bbox_max = out.bbox_max;

    out.parts.reserve(n_parts);
    for (uint32_t i = 0; i < n_parts; ++i) {
        const uint32_t rel = rd_u32(data, size_t(model_offset) + part_tbl + i * 4u);
        if (rel == 0u || rel == kEmptySlot) continue;
        DecodedPart part;
        if (decode_mesh_part_impl(data, size, model_offset + rel, part, keep_strip_triangles) &&
            (!part.indices.empty() || !part.vertices.empty())) {
            out.parts.push_back(std::move(part));
        }
    }
    compute_model_bounds(out);
    error.clear();
    return true;
}

bool parse_scene_graph(const uint8_t *data, size_t size, DecodedScene &out, std::string &error,
                bool include_lod_siblings) {
    out = DecodedScene{};
    if (!data || size < 12u) {
        error = "Scene graph payload too short";
        return false;
    }
    const uint32_t root = rd_u32(data, 0);
    const uint32_t mlist_a = rd_u32(data, 4);
    if (mlist_a > 0 && size_t(mlist_a) + 0x98u <= size) {
        const uint32_t tex_cnt = rd_u32(data, mlist_a + 12u * 4u);
        const uint32_t tex_off = rd_u32(data, mlist_a + 13u * 4u);
        if (tex_cnt <= 2048u && size_t(mlist_a) + tex_off + size_t(tex_cnt) * 0x1Cu <= size) {
            out.mlist_textures.reserve(tex_cnt);
            for (uint32_t i = 0; i < tex_cnt; ++i) {
                out.mlist_textures.push_back(read_cstr(data + mlist_a + tex_off + size_t(i) * 0x1Cu, 16));
            }
        }
    }

    struct StackItem {
        uint32_t node;
        int32_t lod_level;
        int32_t cond_mode;
        bool lod_primary;
        uint32_t sphere;
    };
    std::vector<StackItem> stack;
    if (root) stack.push_back({root, -1, -1, true, 0u});
    std::unordered_set<uint32_t> visited;
    std::unordered_map<uint32_t, size_t> model_by_offset;

    while (!stack.empty()) {
        StackItem top = stack.back();
        stack.pop_back();
        uint32_t n = top.node;
        std::vector<StackItem> chain;
        while (n) {
            if ((n & 3u) || size_t(n) + 8u > size || !visited.insert(n).second) break;
            const uint32_t t = rd_u32(data, n);
            const uint32_t next_sib = rd_u32(data, n + 4);
            if (t == kNodeGroup) {
                if (size_t(n) + 0x18u > size) break;
                const uint32_t count = std::min<uint32_t>(rd_u32(data, n + 0x14), 4096u);
                for (uint32_t i = 0; i < count && size_t(n) + 0x20u + i * 8u <= size; ++i) {
                    if (!include_lod_siblings && i > 0) break;
                    const uint32_t child = rd_u32(data, n + 0x1Cu + i * 8u);
                    const int32_t lod = (count > 1) ? static_cast<int32_t>(i) : top.lod_level;
                    if (child) chain.push_back({child, lod, top.cond_mode, top.lod_primary && (count <= 1 || i == 0), top.sphere});
                }
            } else if (t == kNodeCondA || t == kNodeSphere || t == kNodeCondB) {
                if (size_t(n) + 0x20u > size) break;
                const uint32_t child = rd_u32(data, n + 8);
                int32_t cm = top.cond_mode;
                if (t == kNodeCondA) cm = rd_s32(data, n + 0xC);
                else if (t == kNodeCondB) cm = rd_s32(data, n + 0x1C);
                if (child) chain.push_back({child, top.lod_level, cm, top.lod_primary, t == kNodeSphere ? n : top.sphere});
            } else if (t == kNodeLeaf) {
                const uint32_t m = rd_u32(data, n + 8);
                if (m && size_t(m) + 0x18u <= size) {
                    SceneLeaf ref{};
                    ref.node_offset = n;
                    ref.record_offset = m;
                    ref.kind = rd_u32(data, m);
                    const uint32_t mod_rel = rd_u32(data, m + 8);
                    ref.model_offset = m + mod_rel;
                    ref.lod_level = top.lod_level;
                    ref.cond_mode = top.cond_mode;
                    ref.lod_primary = top.lod_primary;
                    ref.last_sphere_node = top.sphere;
                    if (ref.kind == 1u) {
                        ref.subtype = rd_u32(data, m + 0x10);
                        ref.subtype_name = scene_subtype_name(ref.subtype);
                        if (ref.subtype == 3u && size_t(m) + 0x30u <= size) ref.dyno_mode = rd_s32(data, m + 0x2C);
                        if (ref.subtype == 3u && size_t(m) + 0x74u <= size && rd_s32(data, m + 0x2C) != -1) {
                            ref.has_dyno_matrix = true;
                            for (int k = 0; k < 12; ++k) ref.dyno_matrix[k] = rd_f32(data, m + 0x38 + k * 4);
                        } else if (ref.subtype == 20u && size_t(m) + 0x30u <= size) {
                            ref.cond_mode = rd_s32(data, m + 0x2C);
                        }
                    } else {
                        ref.subtype_name = "Simple Model";
                    }

                    if (mod_rel != 0u && ref.model_offset < size) {
                        if (model_by_offset.find(ref.model_offset) == model_by_offset.end()) {
                            DecodedModel dm;
                            std::string merr;
                            if (decode_scene_model(data, size, ref.model_offset,
                                                        ref.subtype, ref.subtype_name, dm, merr) &&
                                !dm.parts.empty()) {
                                model_by_offset[ref.model_offset] = out.unique_models.size();
                                out.unique_models.push_back(std::move(dm));
                            }
                        }
                        if (model_by_offset.count(ref.model_offset)) {
                            out.leaves.push_back(std::move(ref));
                        }
                    }
                }
            } else {
                break;
            }
            n = next_sib;
        }
        for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
            stack.push_back(*it);
        }
    }
    error.clear();
    return true;
}

void recenter_model_to_base_origin(DecodedModel &model) {
    if (model.parts.empty()) return;
    const float sx = 0.5f * (model.bbox_min[0] + model.bbox_max[0]);
    const float sy = model.bbox_min[1];
    const float sz = 0.5f * (model.bbox_min[2] + model.bbox_max[2]);
    for (auto &part : model.parts) {
        for (auto &v : part.vertices) {
            v.pos[0] -= sx;
            v.pos[1] -= sy;
            v.pos[2] -= sz;
        }
    }
    compute_model_bounds(model);
    uint64_t mh = 0xCBF29CE484222325ull;
    for (auto &part : model.parts) {
        uint64_t h = fnv1a64(part.texture.data(), part.texture.size());
        for (const auto &v : part.vertices) {
            const int32_t q[3] = {
                static_cast<int32_t>(std::llround(v.pos[0] * 1000.0f)),
                static_cast<int32_t>(std::llround(v.pos[1] * 1000.0f)),
                static_cast<int32_t>(std::llround(v.pos[2] * 1000.0f)),
            };
            h = fnv1a64(q, sizeof(q), h);
        }
        h = fnv1a64(part.indices.data(), part.indices.size() * sizeof(uint32_t), h);
        part.geometry_hash = h;
        mh = fnv1a64(&part.geometry_hash, sizeof(part.geometry_hash), mh);
    }
    model.geometry_hash = mh;
}

} // namespace eod::cooker
