// spu2.h - SPU2 sound processor (2 cores x 24 voices, 2MB sound RAM),
// programmed at the level of the IOP's libsd (sceSd*) API.
#pragma once
#include <cstdint>

void spu2_init();

// libsd parameter entries: (param << 8 | 0x80 for core params) | voice << 1 | core
void spu2_set_param(uint16_t entry, uint16_t value);
uint16_t spu2_get_param(uint16_t entry);
void spu2_set_switch(uint16_t entry, uint32_t value);
uint32_t spu2_get_switch(uint16_t entry);
void spu2_set_addr(uint16_t entry, uint32_t value);
uint32_t spu2_get_addr(uint16_t entry);
void spu2_set_core_attr(uint16_t entry, uint16_t value);
uint16_t spu2_get_core_attr(uint16_t entry);

// Voice transfer: IOP memory <-> sound RAM (completes immediately).
int spu2_voice_trans(int channel, int mode, uint32_t iop_addr, uint32_t spu_addr, uint32_t size);
// Block transfer: AutoDMA PCM input from IOP memory (played in real time).
int spu2_block_trans(int channel, int mode, uint32_t iop_addr, uint32_t size, uint32_t start);
uint32_t spu2_block_trans_status(int channel);
// The EE wrote IOP memory there (SIF DMA): refills of a streamed block transfer buffer.
void spu2_iop_written(uint32_t addr, uint32_t size);
// Direct sound RAM write (for HLE modules that stream into it).
void spu2_sram_write(uint32_t spu_addr, const uint8_t *src, uint32_t size);

// Interrupt callbacks: transfer completion (per channel) and SPU2 IRQ (per core).
void spu2_set_callbacks(void (*trans_done)(int channel), void (*irq)(int core));

// Produces the audio due since the last call (wall clock driven).
void spu2_update();
// While the game is held behind a menu nothing above runs: keeps the menu music and menu sounds going.
void spu2_held_update();
// Forget the audio due while the game was held (in-game menu): resume without a drop.
void spu2_skip_held_time();

// Audio mixing context & voice classification for granular volume controls.
// in_race == false selects Menu Music volume (0% by default); true selects Race Music volume.
void spu2_set_in_race(bool in_race);
bool spu2_is_in_race();
// Marks/clears a 16-byte-aligned SPU2 Sound RAM sample start address (ssa) as an engine sound.
void spu2_mark_engine_ssa(uint32_t ssa, bool is_engine);
bool spu2_is_engine_ssa(uint32_t ssa);
// Marks/clears a 16-byte-aligned SPU2 Sound RAM sample start address (ssa) as menu music (e.g. song.sfx).
void spu2_mark_menu_music_ssa(uint32_t ssa, bool is_menu_music);
bool spu2_is_menu_music_ssa(uint32_t ssa);
