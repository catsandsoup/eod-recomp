// stall_sampler.h - EOD_STALL_SAMPLE_MS EE-thread stall sampler (runtime/core/stall_sampler.cpp).
#pragma once

extern bool g_stall_sampler_off;
void stall_sampler_tick_slow();
// Called by service_events() on the EE thread; one branch once the env check has run.
inline void stall_sampler_tick() {
    if (!g_stall_sampler_off) stall_sampler_tick_slow();
}
// <env>=<file> (e.g. EOD_GS_PROFILE): the same ~1 ms sampling profile as EOD_EE_PROFILE, of the calling thread.
void stall_sampler_profile_this_thread(const char *env);
