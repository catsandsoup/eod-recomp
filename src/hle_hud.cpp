// Native semantic HUD rows: translate their anchor while they build draw data.
// Never classify or modify GS vertices, world geometry, or generic UI objects.
#include "core/cpu.h"
#include "platform/display_rect.h"
#include "core/memory.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "decomp_hud_audio_cam.h"
extern "C" void f_0011DC30_orig();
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
extern "C" void f_00119888() {edge_rows(false,eod_hud_00119888);}
extern "C" void f_00119F40() {edge_rows(true,eod_hud_00119F40);}

// 00128090 draws the skull indicator and its "x%d" count separately from
// the speed rows. It obtains the right edge at this call before placing both.
extern "C" void f_0011DC30() {
    if (g_ee.r[31].uw[0] == 0x001281b8)
        edge_rows(true, f_0011DC30_orig);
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
