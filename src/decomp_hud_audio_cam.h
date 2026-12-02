// decomp_hud_audio_cam.h - Bit-exact C++ decompilation of SLUS_209.10 HUD rows,
// modal menu runner, camera director update, engine audio loader/mixer, and
// transmission shift-table builder (Task T9).
//
// Each entry point runs through diff_run() against its recompiled f_XXXXXXXX_orig()
// counterpart so EOD_DIFF proves bit-exact equivalence while all widescreen HUD,
// online Arcade auto-answer, 360 showroom orbit camera, and NASCAR ESFX/transmission
// hooks remain intact in their original wrapper files.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void eod_hud_00119888(void);    // HudDrawLeftRaceRows (0x00119888)
void eod_hud_00119F40(void);    // HudDrawRightSpeedRows (0x00119F40)
void eod_menu_00270C10(void);   // MenuRun (0x00270C10)
void eod_cam_001C31A0(void);    // CameraDirectorUpdate (0x001C31A0)
void eod_audio_0023C400(void);  // CarAudioLoadVal (0x0023C400)
void eod_audio_0023C8D0(void);  // CarAudioMixFrame (0x0023C8D0)
void eod_audio_00186DC8(void);  // CarBuildTransmission (0x00186DC8)

#ifdef __cplusplus
}
#endif
