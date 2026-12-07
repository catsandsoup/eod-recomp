// gs_mem.h - GS local memory (4MB) and the swizzled pixel layouts.
#pragma once
#include <cstdint>

namespace gs {

constexpr uint32_t kVramSize = 4 * 1024 * 1024;
extern uint8_t *vram;  // 4MB, accessed as 32-bit words / 16-bit / bytes / nibbles

enum PSM : uint32_t {
    PSMCT32 = 0x00,
    PSMCT24 = 0x01,
    PSMCT16 = 0x02,
    PSMCT16S = 0x0A,
    PSMT8 = 0x13,
    PSMT4 = 0x14,
    PSMT8H = 0x1B,
    PSMT4HL = 0x24,
    PSMT4HH = 0x2C,
    PSMZ32 = 0x30,
    PSMZ24 = 0x31,
    PSMZ16 = 0x32,
    PSMZ16S = 0x3A,
};

void mem_init();

// Write tracking per 8KB page, so decoded textures know when they are stale:
// g_page_gen[p] is the g_vram_clock value of the last write to page p.
constexpr uint32_t kPages = kVramSize / 8192;
extern uint32_t g_page_gen[kPages];
extern uint32_t g_vram_clock;
// Pages (first, count; wrapping at kPages) holding rectangle x,y,w,h of a
// buffer.  Conservative: may include a page or so too many.
void page_range(uint32_t bp, uint32_t bw, uint32_t psm, int x, int y, int w, int h, uint32_t &first, uint32_t &count);
void vram_mark(uint32_t bp, uint32_t bw, uint32_t psm, int x, int y, int w, int h);

// Address of pixel (x,y) in the unit natural for the format:
// 32-bit formats -> word index, 16-bit -> halfword index, 8-bit -> byte
// index, 4-bit -> nibble index.  bp = block pointer, bw = width / 64.
uint32_t addr32(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr32z(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr16(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr16s(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr16z(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr16sz(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr8(int x, int y, uint32_t bp, uint32_t bw);
uint32_t addr4(int x, int y, uint32_t bp, uint32_t bw);

// Raw access by format (values in the format's native width).
uint32_t read_pixel(uint32_t psm, int x, int y, uint32_t bp, uint32_t bw);
void write_pixel(uint32_t psm, int x, int y, uint32_t bp, uint32_t bw, uint32_t v);

inline uint32_t &word(uint32_t a) { return reinterpret_cast<uint32_t *>(vram)[a & 0xFFFFF]; }
inline uint16_t &half(uint32_t a) { return reinterpret_cast<uint16_t *>(vram)[a & 0x1FFFFF]; }
inline uint8_t &byte(uint32_t a) { return vram[a & 0x3FFFFF]; }
inline uint32_t nibble(uint32_t a) { return (vram[(a >> 1) & 0x3FFFFF] >> ((a & 1) * 4)) & 0xF; }
inline void set_nibble(uint32_t a, uint32_t v) {
    uint8_t &b = vram[(a >> 1) & 0x3FFFFF];
    b = (a & 1) ? (uint8_t)((b & 0x0F) | (v << 4)) : (uint8_t)((b & 0xF0) | (v & 0xF));
}

inline int bits_per_pixel(uint32_t psm) {
    switch (psm) {
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S: return 16;
    case PSMT8: return 8;
    case PSMT4: return 4;
    case PSMCT24: case PSMZ24: return 24;
    default: return 32;
    }
}

// R0.2a Resident Native GPU Texture & Shadow GS VRAM bridge (implemented in gs.cpp).
struct ShadowSlot;
struct ShadowVramStats;
bool shadow_vram_enabled();
const ShadowSlot *shadow_lookup_slot(uint32_t dbp);
void shadow_materialize_slot(uint32_t dbp);
void shadow_materialize_pages(uint32_t first, uint32_t count);
void shadow_invalidate_pages(uint32_t first, uint32_t count, bool materialize_before_drop = true);
void shadow_reset();
uint32_t shadow_store_epoch();
void shadow_clut_flush_before_store_clear();
ShadowVramStats &shadow_stats();

}  // namespace gs
