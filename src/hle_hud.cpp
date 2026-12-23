// Native semantic HUD rows: translate their anchor while they build draw data.
// Never classify or modify GS vertices, world geometry, or generic UI objects.
#include "core/cpu.h"
#include "platform/display_rect.h"
#include "core/memory.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "battle_driver.h"
#include "decomp_hud_audio_cam.h"
extern "C" void f_0011DC30_orig();
extern "C" void f_00381D40_orig();
extern "C" void f_00382228_orig();
int eod_presentation_aspect();
namespace {
float read_float(uint32_t address) {
    const uint32_t bits=ee_r32(address);float value;
    std::memcpy(&value,&bits,sizeof value);return value;
}
void edge_rows(bool right,void (*original)()) {
    static const bool enabled=[] {
        const char *value=std::getenv("EOD_HUD_EDGE_ANCHORS");
        return !value || std::strcmp(value,"0")!=0;
    }();
    static const bool trace=std::getenv("EOD_HUD_TRACE")!=nullptr;
    static unsigned calls[2],lines[2];
    const int aspect=eod_presentation_aspect();
    const int view=g_ee.r[4].sw[0];
    const uint32_t count=ee_r32(0x003c41ac);
    // 0011D2C8 establishes this count and these native per-viewport rectangles.
    // Only the supported full-width solo / vertically split 2P layouts qualify.
    const bool valid=count>=1 && count<=2 && view>=0 && uint32_t(view)<count;
    const uint32_t address=valid ? 0x003c4310+uint32_t(view)*0x18+(right?8:4) : 0;
    const uint32_t saved=valid ? ee_r32(address) : 0;
    const float anchor=valid ? read_float(address) : 0;
    // The half-width is 320 native units in both supported layouts. Preserve
    // native overscan, panel widths, padding, animation, Y and centre positions.
    const auto ratio = aspect_ratio(aspect);
    const bool wide = 3 * ratio.width > 4 * ratio.height;
    float delta = 320.0f * ((3.0f * ratio.width) / (4.0f * ratio.height) - 1.0f);
    // 0011D2C8 copies each viewport's actual overscan alongside its bounds
    // (top, left, right, bottom; 20-byte stride). The retail wide layout
    // has already moved the left edge by 106 units and the right by 101.
    if (valid) {
        const float inset = read_float(0x003c42c0 + uint32_t(view)*20 + (right ? 8 : 4));
        if (inset == (right ? -53.0f : -58.0f)) delta -= 48.0f - inset;
    }
    const bool change=enabled && valid && wide && std::isfinite(anchor);
    if(trace) {
        const unsigned call=++calls[right];
        if(lines[right]<32 && (call<=8 || call%120==0)) {
            ++lines[right];
            std::fprintf(stderr,"[hud] side=%s view=%d count=%u aspect=%d anchor=%.9g shift=%.9g xscale=%.9g base=%.9g caller=%08x\n",
                right?"right":"left",view,count,aspect,double(anchor),
                change?double(right?delta:-delta):0.0,double(read_float(0x003dd658)),
                double(read_float(0x003dd65c)),g_ee.r[31].uw[0]);
        }
    }
    if(change) {
        const float shifted=anchor+(right?delta:-delta);uint32_t bits;
        std::memcpy(&bits,&shifted,sizeof bits);ee_w32(address,bits);
    }
    original(); // retain all native EE-register and draw-list effects
    if(change) ee_w32(address,saved); // host locals survive native register changes
}
}
// The free camera is for pictures and inspection: no race display in its view.
extern "C" void f_00119888() {if (!battle_driver_is_free_cam()) edge_rows(false,eod_hud_00119888);}
extern "C" void f_00119F40() {if (!battle_driver_is_free_cam()) edge_rows(true,eod_hud_00119F40);}

// 00128090 draws the skull indicator and its "x%d" count separately from
// the speed rows. It obtains the right edge at this call before placing both.
extern "C" void f_0011DC30() {
    if (g_ee.r[31].uw[0] == 0x001281b8) {
        edge_rows(true, f_0011DC30_orig);
        if (battle_driver_is_free_cam()) g_ee.fpr[0].f += 10000.0f;
    }
    else
        f_0011DC30_orig();
}

// GFX-004: Rollover-safe minimap blip XZ projection (>60deg pitch/roll).
// Projects vehicle forward onto XZ plane; falls back to signed up_xz (then +Z) when |forward_xz| < 1e-3f.
void eod_hud_project_minimap_blip(const float vehicle_pos[3],
                                  const float forward[3],
                                  const float up[3],
                                  const float ref_pos[3],
                                  float map_radius,
                                  float out_dir_xz[2],
                                  float *out_heading_rad,
                                  float out_map_xz[2]) {
    constexpr float kEps = 1e-3f;
    float dx_h = 0.0f, dz_h = 1.0f;
    const float fx = (forward && std::isfinite(forward[0])) ? forward[0] : 0.0f;
    const float fy = (forward && std::isfinite(forward[1])) ? forward[1] : 0.0f;
    const float fz = (forward && std::isfinite(forward[2])) ? forward[2] : 0.0f;
    const float fl_xz = std::sqrt(fx * fx + fz * fz);
    if (std::isfinite(fl_xz) && fl_xz >= kEps) {
        dx_h = fx / fl_xz;
        dz_h = fz / fl_xz;
    } else {
        const float sign = (fy > 0.0f) ? -1.0f : 1.0f;
        const float ux = (up && std::isfinite(up[0])) ? (sign * up[0]) : 0.0f;
        const float uz = (up && std::isfinite(up[2])) ? (sign * up[2]) : 0.0f;
        const float ul_xz = std::sqrt(ux * ux + uz * uz);
        if (std::isfinite(ul_xz) && ul_xz >= kEps) {
            dx_h = ux / ul_xz;
            dz_h = uz / ul_xz;
        }
    }
    if (out_dir_xz) {
        out_dir_xz[0] = dx_h;
        out_dir_xz[1] = dz_h;
    }
    if (out_heading_rad) {
        *out_heading_rad = std::atan2(dx_h, dz_h);
    }
    if (out_map_xz) {
        const float radius = (std::isfinite(map_radius) && map_radius > kEps) ? map_radius : 1.0f;
        const float px = (vehicle_pos && ref_pos && std::isfinite(vehicle_pos[0]) && std::isfinite(ref_pos[0]))
                             ? (vehicle_pos[0] - ref_pos[0])
                             : 0.0f;
        const float pz = (vehicle_pos && ref_pos && std::isfinite(vehicle_pos[2]) && std::isfinite(ref_pos[2]))
                             ? (vehicle_pos[2] - ref_pos[2])
                             : 0.0f;
        float nx = px / radius;
        float nz = pz / radius;
        const float r = std::sqrt(nx * nx + nz * nz);
        if (!std::isfinite(r)) {
            nx = 0.0f;
            nz = 0.0f;
        } else if (r > 1.0f) {
            nx /= r;
            nz /= r;
        }
        out_map_xz[0] = nx;
        out_map_xz[1] = nz;
    }
}

// v1.1.3 (BUG-014): Clamp a minimap icon center (cx, cy) with half-extent `half_size`
// strictly inside the active minimap bounding box [x0, x0 + w] x [y0 - h, y0].
// Also corrects the native f_00381D40 bug where Y offset was scaled by half_w instead of half_h.
void eod_hud_clamp_minimap_icon(float x0, float y0, float w, float h,
                                float half_size, float &cx, float &cy) {
    const float safe_w = (std::isfinite(w) && w > 0.0f) ? w : 0.0f;
    const float safe_h = (std::isfinite(h) && h > 0.0f) ? h : 0.0f;
    const float safe_half = (std::isfinite(half_size) && half_size > 0.0f) ? half_size : 0.0f;
    const float center_x = x0 + safe_w * 0.5f;
    const float center_y = y0 - safe_h * 0.5f;

    if (!std::isfinite(cx)) cx = center_x;
    if (!std::isfinite(cy)) {
        cy = center_y;
    } else if (safe_w > 1e-3f && std::fabs(safe_h - safe_w) > 1e-3f) {
        // Native f_00381D40 multiplied local_y by half_w instead of half_h.
        cy = center_y + (cy - center_y) * (safe_h / safe_w);
    }

    const float min_x = x0 + safe_half;
    const float max_x = x0 + safe_w - safe_half;
    const float min_y = (y0 - safe_h) + safe_half;
    const float max_y = y0 - safe_half;

    if (min_x <= max_x) {
        if (cx < min_x) cx = min_x;
        if (cx > max_x) cx = max_x;
    } else {
        cx = center_x;
    }
    if (min_y <= max_y) {
        if (cy < min_y) cy = min_y;
        if (cy > max_y) cy = max_y;
    } else {
        cy = center_y;
    }
}

namespace {
struct ActiveMinimapBox {
    bool active = false;
    float x0 = 0.0f, y0 = 0.0f, w = 0.0f, h = 0.0f;
};
ActiveMinimapBox g_active_minimap_box;

void write_float(uint32_t address, float value) {
    uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    ee_w32(address, bits);
}
}  // namespace

// Live PS2 minimap/radar draw wrapper (BUG-014):
// 1. Sanitizes the player forward XZ basis via eod_hud_project_minimap_blip so
//    frsqrt_ps2(1.0f, fx*fx + fz*fz) in f_00381D40 never produces NaN/Inf on
//    vehicle rollover (>60deg pitch/roll), preventing the minimap from turning black.
// 2. Records the active minimap bounding box so f_00382228 clamps all car blip icons
//    strictly inside the minimap frame.
extern "C" void f_00381D40() {
    if (battle_driver_is_free_cam()) return;
    const uint32_t mat_addr = g_ee.r[5].uw[0];
    const float x0 = g_ee.fpr[12].f;
    const float y0 = g_ee.fpr[13].f;
    const float w = g_ee.fpr[14].f;
    const float h = g_ee.fpr[15].f;

    bool patched_fwd = false;
    uint32_t saved_fx = 0, saved_fy = 0, saved_fz = 0;
    if (g_ram && mat_addr && (mat_addr & 3u) == 0 && mat_addr <= EE_RAM_SIZE - 0x30u) {
        saved_fx = ee_r32(mat_addr + 24u);
        saved_fy = ee_r32(mat_addr + 28u);
        saved_fz = ee_r32(mat_addr + 32u);
        const float up[3] = {
            read_float(mat_addr + 12u),
            read_float(mat_addr + 16u),
            read_float(mat_addr + 20u),
        };
        const float fwd[3] = {
            read_float(mat_addr + 24u),
            read_float(mat_addr + 28u),
            read_float(mat_addr + 32u),
        };
        const float pos[3] = {
            read_float(mat_addr + 36u),
            read_float(mat_addr + 40u),
            read_float(mat_addr + 44u),
        };
        float dir_xz[2] = {0.0f, 1.0f};
        eod_hud_project_minimap_blip(pos, fwd, up, pos, 400.0f, dir_xz, nullptr, nullptr);
        write_float(mat_addr + 24u, dir_xz[0]);
        write_float(mat_addr + 28u, 0.0f);
        write_float(mat_addr + 32u, dir_xz[1]);
        patched_fwd = true;
    }

    const ActiveMinimapBox prev_box = g_active_minimap_box;
    g_active_minimap_box = {std::isfinite(x0) && std::isfinite(y0) && std::isfinite(w) && std::isfinite(h) &&
                                w > 0.0f && h > 0.0f,
                            x0, y0, w, h};
    f_00381D40_orig();
    g_active_minimap_box = prev_box;

    if (patched_fwd) {
        ee_w32(mat_addr + 24u, saved_fx);
        ee_w32(mat_addr + 28u, saved_fy);
        ee_w32(mat_addr + 32u, saved_fz);
    }
}

// Live PS2 minimap/radar icon draw wrapper (BUG-014):
// Clamps blip coordinates strictly inside the active minimap bounding box.
extern "C" void f_00382228() {
    if (g_active_minimap_box.active) {
        float cx = g_ee.fpr[12].f;
        float cy = g_ee.fpr[13].f;
        const float half = g_ee.fpr[14].f;
        eod_hud_clamp_minimap_icon(g_active_minimap_box.x0, g_active_minimap_box.y0,
                                   g_active_minimap_box.w, g_active_minimap_box.h,
                                   half, cx, cy);
        g_ee.fpr[12].f = cx;
        g_ee.fpr[13].f = cy;
    }
    f_00382228_orig();
}
