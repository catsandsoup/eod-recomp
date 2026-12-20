// gs.h - Graphics Synthesizer: GIF packet parsing, GS registers, local
// memory and rasterisation.
#pragma once
#include <cstdint>
#include <vector>

enum { GIF_PATH1 = 1, GIF_PATH2 = 2, GIF_PATH3 = 3 };
namespace native { struct SceneClear; struct DisplayCopy; struct BootstrapQuad; enum class ShadowPass : uint32_t; }

void gs_init();
// EE-thread shutdown: stop producers, drain GS/raster work, join all workers.
void gs_shutdown();
// Feeds qwc quadwords of GIF data on a path (packets may span calls).
void gif_transfer(int path, const uint8_t *data, uint32_t qwc, const native::SceneClear *clear = nullptr,
                  const native::DisplayCopy *copy = nullptr, native::ShadowPass shadow = {},
                  const native::BootstrapQuad *bootstrap_quad = nullptr);
// 0x367E10 restores the caller before sending the final A+D XYZ2 to the FIFO.
namespace gs {
constexpr uint32_t kMovieClearEnter = 0x3674a8;
constexpr uint32_t kMovieClearExit = 0x3679bc;
constexpr uint32_t kMovieClearKick[4] = {0x54002800, 0, 5, 0};
constexpr bool is_movie_clear_caller(uint32_t caller) {
    return caller == kMovieClearEnter || caller == kMovieClearExit;
}
}  // namespace gs
bool gs_native_movie_handoff_enabled();
void gif_movie_clear(const uint8_t *data, uint32_t caller);
uint32_t gif_reg_read(uint32_t off);
void gif_reg_write(uint32_t off, uint32_t v);

// PATH3 arbitration: GIF DMA data is queued and released packet by packet
// while PATH3 is not masked (VIF1 MSKPATH3 / GIF_MODE.M3R).
void gif_path3_enqueue(const uint8_t *data, uint32_t qwc);
// Runs queued PATH3 packets (max_packets < 0: all) if unmasked.  Returns
// true when the queue is empty.
bool gif_path3_run(int max_packets);
bool gif_path3_pending();
void gif_set_path3_mask(bool masked);

void gs_set_crt(int interlace, int mode, int ffmd);
uint32_t gs_get_imr();
void gs_put_imr(uint32_t v);
// Called at vblank start: presents the displayed framebuffer.
void gs_vblank();
// Editor-only marker ordered behind the first native race render submission.
void gs_editor_race_frame_submitted();
// SDL callback under the GS publication lock, after presenting/copying that image.
void gs_editor_preview_software_frame(bool offscreen);
// Game frames drawn so far (frame rate counter).
uint64_t gs_drawn_frames();
// Presents the last image again (with the in-game menu over it) while the game is paused.
void gs_overlay_redraw();
// Wakes the GS worker thread after a live resolution or VSync toggle (zero restart).
void gs_notify_display_change();
// A menu frame drawn while the menu holds the game (tests: screenshots, --frames).
void gs_menu_hold_frame(uint64_t n);
// Writes a debug screenshot of the current display to a PPM/PNG file.
bool gs_screenshot(const char *path);
// Reads back the current display framebuffer as RGBA8 pixels (0xAABBGGRR).
bool gs_read_display(std::vector<uint32_t> &img, int &w, int &h);
// Writes an RGBA8 pixel buffer (0xAABBGGRR) to a self-contained RGB8 PNG file.
bool gs_write_png(const char *path, const std::vector<uint32_t> &img, int w, int h);
// replays a GS capture (EOD_GS_DUMP) standalone; returns the exit code
int gs_replay(const char *path, int repeat);
