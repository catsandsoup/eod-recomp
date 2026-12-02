#include "audio_lobby_mix.h"

namespace eod::audio_mix {

void LobbyAudioMixer::set_settings(const MixSettings &s) {
    settings_.music_volume = std::clamp(s.music_volume, 0.0f, 1.0f);
    settings_.sfx_volume = std::clamp(s.sfx_volume, 0.0f, 1.0f);
    settings_.announcer_volume = std::clamp(s.announcer_volume, 0.0f, 1.0f);
    settings_.voice_volume = std::clamp(s.voice_volume, 0.0f, 1.0f);
    settings_.duck_music_on_voice = s.duck_music_on_voice;
    settings_.duck_factor = std::clamp(s.duck_factor, 0.1f, 1.0f);
    settings_.shuffle_menu_music = s.shuffle_menu_music;
}

void LobbyAudioMixer::set_playlist(std::vector<std::string> tracks, uint32_t seed) {
    playlist_ = std::move(tracks);
    cursor_ = 0;
    rng_state_ = seed ? seed : 0xA5A5A5A5u;
    if (settings_.shuffle_menu_music && playlist_.size() > 1) {
        // Deterministic Fisher-Yates shuffle.
        for (size_t i = playlist_.size() - 1; i > 0; --i) {
            rng_state_ = rng_state_ * 1664525u + 1013904223u;
            const size_t j = (rng_state_ >> 8) % (i + 1);
            std::swap(playlist_[i], playlist_[j]);
        }
    }
    current_track_ = playlist_.empty() ? std::string() : playlist_[0];
}

std::string LobbyAudioMixer::next_track() {
    if (playlist_.empty()) return {};
    cursor_ = (cursor_ + 1) % playlist_.size();
    if (cursor_ == 0 && settings_.shuffle_menu_music && playlist_.size() > 1) {
        for (size_t i = playlist_.size() - 1; i > 0; --i) {
            rng_state_ = rng_state_ * 1664525u + 1013904223u;
            const size_t j = (rng_state_ >> 8) % (i + 1);
            std::swap(playlist_[i], playlist_[j]);
        }
    }
    current_track_ = playlist_[cursor_];
    return current_track_;
}

void LobbyAudioMixer::set_voice_active(bool active, float dt_sec) {
    const float rate = active ? 10.0f : 3.5f; // fast attack, smooth release
    const float target = (active && settings_.duck_music_on_voice) ? 1.0f : 0.0f;
    const float step = std::clamp(dt_sec * rate, 0.0f, 1.0f);
    duck_blend_ += (target - duck_blend_) * step;
}

float LobbyAudioMixer::effective_music_gain() const {
    const float mult = 1.0f - duck_blend_ * (1.0f - settings_.duck_factor);
    return settings_.music_volume * mult;
}

void LobbyAudioMixer::mix_stereo_i16(int16_t *out_lr, size_t frames,
                                     const int16_t *music_lr,
                                     const int16_t *sfx_lr,
                                     const int16_t *announcer_lr,
                                     const int16_t *voice_lr) const {
    if (!out_lr || frames == 0) return;
    const float g_mus = effective_music_gain();
    const float g_sfx = settings_.sfx_volume;
    const float g_ann = settings_.announcer_volume;
    const float g_vox = settings_.voice_volume;
    constexpr float kInv = 1.0f / 32768.0f;

    for (size_t i = 0; i < frames * 2; ++i) {
        float sum = 0.0f;
        if (music_lr)     sum += static_cast<float>(music_lr[i]) * kInv * g_mus;
        if (sfx_lr)       sum += static_cast<float>(sfx_lr[i]) * kInv * g_sfx;
        if (announcer_lr) sum += static_cast<float>(announcer_lr[i]) * kInv * g_ann;
        if (voice_lr)     sum += static_cast<float>(voice_lr[i]) * kInv * g_vox;
        // AUD-001: Soft-clip limiter prevents harsh digital crackling on chaotic mutator frames.
        const float limited = (std::fabs(sum) > 0.85f) ? std::tanh(sum) : sum;
        const int32_t s = static_cast<int32_t>(std::lrint(std::clamp(limited, -1.0f, 1.0f) * 32767.0f));
        out_lr[i] = static_cast<int16_t>(s);
    }
}

LobbyAudioMixer &global_mixer() {
    static LobbyAudioMixer g;
    return g;
}

} // namespace eod::audio_mix
