#pragma once
// Wave 3 Phase 2 (RT-11 & AUD-001): Shuffled menu/lobby soundtrack, 4 independent
// volume sliders (Music/SFX/Announcer/Voice), Opus voice ducking, and soft-clip
// master limiter preventing distortion/crackling during high-chaos mutator rounds.
// Pure C++17 core (zero SDL/ImGui/OS audio deps; NFR-5).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace eod::audio_mix {

struct MixSettings {
    float music_volume = 0.80f;      // [0.0, 1.0]
    float sfx_volume = 0.90f;        // [0.0, 1.0]
    float announcer_volume = 0.85f;  // [0.0, 1.0]
    float voice_volume = 1.00f;      // [0.0, 1.0]
    bool duck_music_on_voice = true;
    float duck_factor = 0.30f;       // music gain multiplier while voice is active
    bool shuffle_menu_music = true;
};

class LobbyAudioMixer {
public:
    void set_settings(const MixSettings &s);
    const MixSettings &settings() const { return settings_; }

    // Configure playlist for menu/lobby soundtrack shuffle (RT-11).
    void set_playlist(std::vector<std::string> tracks, uint32_t seed);
    std::string next_track();
    const std::string &current_track() const { return current_track_; }

    // Update voice activity smoothing (called per audio block / 60Hz tick).
    void set_voice_active(bool active, float dt_sec = 1.0f / 60.0f);
    float effective_music_gain() const;

    // AUD-001: Mix music + sfx + announcer + voice into stereo PCM int16 buffer
    // with soft-clipping limiter (tanhf) so high-chaos mutators never crackle/clip.
    void mix_stereo_i16(int16_t *out_lr, size_t frames,
                        const int16_t *music_lr,
                        const int16_t *sfx_lr,
                        const int16_t *announcer_lr,
                        const int16_t *voice_lr) const;

private:
    MixSettings settings_{};
    std::vector<std::string> playlist_;
    size_t cursor_ = 0;
    uint32_t rng_state_ = 0x9E3779B9u;
    std::string current_track_;
    float duck_blend_ = 0.0f; // 0 = full music, 1 = fully ducked
};

LobbyAudioMixer &global_mixer();

} // namespace eod::audio_mix
