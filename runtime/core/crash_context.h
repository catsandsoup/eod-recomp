// crash_context.h - what the engine tells the crash reporter (src/crash_report_upload.cpp). Header only and without
// dependencies: tests that link one engine file do not need the reporter.
#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace crash_context {
inline std::atomic<uint64_t> beats{0};     // grows with every world step or held menu frame; still = frozen
inline void (*on_beat)() = nullptr;        // same thread as beat(); set once at start-up
inline void (*on_fatal)(const char *message) = nullptr;  // fatal(): the game gives up without a crash
inline char track[40] = "";                // file name of the last track read from the disc or a mod; game thread only
inline char gpu[384] = "";                 // name, driver and video memory, written once by the renderer

// An error that is not a crash, sent with the crash reports: problem("download", {{"step", "install"}, ...}).
// Plain facts only; any thread, never blocks on the network. Does nothing while reports are off.
using Fields = std::vector<std::pair<std::string, std::string>>;
inline void (*on_problem)(const char *type, const Fields &fields) = nullptr;
inline void problem(const char *type, const Fields &fields) {
    if (on_problem) on_problem(type, fields);
}

// The last picture of the game itself (never the menu and text layer). The reporter sets Wanted every few seconds, the
// renderer makes one asynchronous GPU copy and sets Ready; the reporter reads it on its own thread and sets Idle.
inline constexpr int kPictureW = 960, kPictureH = 540;
enum Picture { Idle, Wanted, Ready };
inline std::atomic<int> picture{Idle};
inline const uint32_t *picture_rgba = nullptr;

inline void beat() {
    beats.fetch_add(1, std::memory_order_relaxed);
    if (on_beat) on_beat();
}
}  // namespace crash_context
