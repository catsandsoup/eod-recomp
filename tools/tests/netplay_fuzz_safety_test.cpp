// Headless fuzz & safety test for Phase 2 RT-11 (audio mix/ducking/soft-clip) &
// RT-21 (malformed/truncated/oversized v3 packet rejection -> 0 crashes).
#include "../../src/audio_lobby_mix.h"
#include "../../src/netplay_safety.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

int main() {
    // 1. Fuzz all 28 Wave 3 packet kinds with empty, truncated, random, and oversized buffers.
    uint32_t rng = 0x12345678u;
    for (uint8_t kind : netplay::v3::kAllKindV3) {
        auto r0 = netplay::safety::validate_v3_packet(kind, nullptr, 0);
        assert(!r0.ok && !r0.plain_reason.empty());

        std::vector<uint8_t> big(5000, 0xAB);
        auto rbig = netplay::safety::validate_v3_packet(kind, big.data(), big.size());
        assert(!rbig.ok);

        for (int trial = 0; trial < 32; ++trial) {
            rng = rng * 1664525u + 1013904223u;
            const size_t n = 1 + (rng % 128);
            std::vector<uint8_t> buf(n);
            for (auto &b : buf) { rng = rng * 1664525u + 1013904223u; b = static_cast<uint8_t>(rng >> 24); }
            (void)netplay::safety::validate_v3_packet(kind, buf.data(), buf.size());
        }
    }

    // 2. Bug report & replay ring buffer bounds.
    const auto rep = netplay::safety::format_bug_report("1.4", "Trailer Race", "Welch", 210, "Host disconnected");
    assert(rep.find("EOD-RECOMP 1.4") != std::string::npos);
    netplay::safety::ReplayRecorder rec;
    for (uint32_t i = 0; i < 6500; ++i) rec.push({i, 0, {0, 0, 0}, 0, 0, 0});
    assert(rec.size() == netplay::safety::ReplayRecorder::kMaxFrames);

    // 3. AUD-001 + RT-11: Audio voice ducking & soft-clip limiter never overflow int16.
    eod::audio_mix::LobbyAudioMixer mix;
    mix.set_playlist({"TrackA", "TrackB", "TrackC"}, 42);
    assert(!mix.current_track().empty());
    mix.set_voice_active(true, 0.5f);
    assert(mix.effective_music_gain() < 0.5f);

    std::vector<int16_t> loud(64, 30000), out(64, 0);
    mix.mix_stereo_i16(out.data(), 32, loud.data(), loud.data(), loud.data(), loud.data());
    for (int16_t s : out) assert(s > 0 && s <= 32767);

    std::puts("PASS netplay_fuzz_safety_test");
    return 0;
}
