// Exercise the real SPU2 mixer without devices or disc data. Including the
// implementation keeps the mixer internals out of the production public API.
#include "../runtime/iop/spu2.cpp"
#undef NDEBUG  // the checks are asserts; a release build would drop them
#include <cassert>

bool g_log_enabled[LOG_CAT_COUNT]{};
void log_write(LogCat, const char *, ...) {}
uint8_t* g_iop_ram=nullptr;
ProfCounter g_prof[P_COUNT];
thread_local ProfThread t_prof;
uint64_t platform_time_us(){return 0;}
bool platform_audio_open(int){return false;}
void platform_audio_submit(const int16_t*,int){}
int platform_audio_queued_frames(){return 0;}
void overlay_mix_audio(int16_t*,int){}
std::atomic<bool> g_movie_playing{false};
namespace custom_music {
static int test_host_slot=-1;
void host_begin_block(){}
std::vector<menu_music::Own> ready_files(){return {};}
bool host_active(int slot){return slot==test_host_slot;}
bool host_frame(int slot,int& l,int& r){l=r=12000;return host_active(slot);}
}

static int sample_voice(int core,int voice,uint32_t cur,uint32_t ssa,bool song,bool engine,bool custom,bool in_race,bool menu_song=false) {
 spu2_init();
 spu2_set_in_race(in_race);
 custom_music::test_host_slot=custom?voice:-1;
 Voice& v=g_core[core].v[voice];v.phase=SUSTAIN;v.env.level=0x7fff;
 v.env.increment=0;v.voll=v.volr=0x3fff;
 v.ssa=ssa;v.cur=cur;v.s_prev=v.s_cur=12000;v.pitch=0;
 if (song) music_blocks::set(v.cur,true);
 if (engine) spu2_mark_engine_ssa(v.ssa,true);
 if (menu_song) spu2_mark_menu_music_ssa(v.ssa,true);
 int16_t out[2]{};mix(out,1);assert(out[0]==out[1]);return out[0];
}

static int sample(int volume,int voice,bool song,bool custom=false,bool in_race=true) {
 g_config=Config();
 g_config.music_volume=volume;
 return sample_voice(0,voice,music_blocks::first,music_blocks::first,song,false,custom,in_race);
}

int main() {
 // 1. Defaults: menu music is quiet, everything else full.
 {
  Config def;
  assert(def.menu_music_volume==10);
  assert(def.music_volume==100);
  assert(def.engine_volume==100);
  assert(def.sfx_volume==100);
  assert(def.announcer_volume==100);
 }

 // 2. At 0% the menus are silent even while Race/Custom Music=100%.
 {
  g_config=Config(); g_config.menu_music_volume=0;
  assert(g_config.menu_music_volume==0 && g_config.music_volume==100);
  // Stock music on voice 1 (Channel 1 ring 0x1F4000..0x1FC000): silent with or without music_blocks tag.
  assert(sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,false)==0);
  assert(sample_voice(0,1,0x1F4000,0x1F4000,false,false,false,false)==0);
  // Stock music tagged on voice 0: also silent in menu.
  assert(sample_voice(0,0,music_blocks::first,music_blocks::first,true,false,false,false)==0);
  // Custom host music on voice 1 and voice 0: strictly silent in menu while race music is 100%.
  assert(sample_voice(0,1,0x1F4000,0x1F4000,false,false,true,false)==0);
  assert(sample_voice(0,0,music_blocks::first,music_blocks::first,false,false,true,false)==0);

  // Entering a race immediately plays both stock and custom music while menu_music_volume stays 0%.
  const int race_stock=sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,true);
  const int race_custom=sample_voice(0,1,0x1F4000,0x1F4000,false,false,true,true);
  assert(race_stock>1000 && race_custom>1000);

  // Returning to menu immediately silences both again.
  assert(sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,false)==0);
  assert(sample_voice(0,1,0x1F4000,0x1F4000,false,false,true,false)==0);

  // Raising menu_music_volume enables menu music proportionally without touching race music.
  g_config.menu_music_volume=50;
  const int menu_half=sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,false);
  assert(menu_half>500 && std::abs(menu_half*2-race_stock)<=4);
  g_config.menu_music_volume=100;
  assert(sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,false)==race_stock);
  // Retail menu music (song.sfx via Music::Play f_0023CE80) plays as a regular SPU2 SRAM voice
  // (Core 0/1 Voice 2..23), NOT on Stream Channel 1. It MUST be strictly silent
  // at menu_music_volume=0 even while sfx_volume=100, music_volume=100, and even if in_race=true.
  constexpr uint32_t kMenuSongSsa=0x050000;
  g_config.menu_music_volume=0;
  assert(sample_voice(0,5,kMenuSongSsa,kMenuSongSsa,false,false,false,false,true)==0);
  assert(sample_voice(1,3,kMenuSongSsa,kMenuSongSsa,false,false,false,true,true)==0);
  // Raising menu_music_volume scales song.sfx proportionally and independently of sfx_volume & music_volume.
  g_config.menu_music_volume=100;
  const int menu_sfx_full=sample_voice(0,5,kMenuSongSsa,kMenuSongSsa,false,false,false,false,true);
  assert(menu_sfx_full>1000);
  g_config.menu_music_volume=50;
  const int menu_sfx_half=sample_voice(0,5,kMenuSongSsa,kMenuSongSsa,false,false,false,false,true);
  assert(menu_sfx_half>500 && std::abs(menu_sfx_half*2-menu_sfx_full)<=4);
  // Muting SFX or Race Music does NOT mute menu song.sfx when menu_music_volume is non-zero.
  g_config.sfx_volume=0; g_config.music_volume=0;
  assert(sample_voice(0,5,kMenuSongSsa,kMenuSongSsa,false,false,false,false,true)==menu_sfx_half);
  // Resetting menu_music_volume back to 0 silences song.sfx even with sfx_volume=100 & music_volume=100.
  g_config=Config(); g_config.menu_music_volume=0;
  assert(sample_voice(0,5,kMenuSongSsa,kMenuSongSsa,false,false,false,false,true)==0);
  // Overwriting SPU2 SRAM clears menu_music_ssa classification so reused slots act as normal SFX.
  spu2_init();
  spu2_mark_menu_music_ssa(kMenuSongSsa,true);
  assert(spu2_is_menu_music_ssa(kMenuSongSsa));
  const uint8_t z[16]{};
  spu2_sram_write(kMenuSongSsa,z,sizeof z);
  assert(!spu2_is_menu_music_ssa(kMenuSongSsa));
 }

 // 3. Race music (stock + custom) scaling & isolation.
 const int stock=sample(100,0,true);assert(stock>1000);
 assert(sample(0,0,true)==0);
 assert(std::abs(sample(50,0,true)*2-stock)<=4);
 // Speech on the same streaming voice and engines/effects on other voices
 // retain their exact PCM contribution when the music slider is muted.
 assert(sample(0,0,false)==sample(100,0,false));
 assert(sample(0,2,true)==sample(100,2,true));
 const int custom=sample(100,0,false,true);assert(custom>1000);
 assert(sample(0,0,false,true)==0);
 assert(std::abs(sample(50,0,false,true)*2-custom)<=4);

 // 4. Granular Engine, SFX, and Announcer independence (zero cross-bleeding).
 {
  constexpr uint32_t kEngSsa=0x010000;
  constexpr uint32_t kSfxSsa=0x020000;
  g_config=Config();
  const int ann_full=sample_voice(0,0,0x1FC000,0x1FC000,false,false,false,true);
  const int eng_full=sample_voice(0,4,kEngSsa,kEngSsa,false,true,false,true);
  const int sfx_full=sample_voice(1,6,kSfxSsa,kSfxSsa,false,false,false,true);
  const int mus_full=sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,true);
  assert(ann_full>1000 && eng_full>1000 && sfx_full>1000 && mus_full>1000);

  // Mute Announcer only: engines, SFX, and race music unaffected.
  g_config=Config(); g_config.announcer_volume=0;
  assert(sample_voice(0,0,0x1FC000,0x1FC000,false,false,false,true)==0);
  assert(sample_voice(0,4,kEngSsa,kEngSsa,false,true,false,true)==eng_full);
  assert(sample_voice(1,6,kSfxSsa,kSfxSsa,false,false,false,true)==sfx_full);
  assert(sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,true)==mus_full);
  g_config.announcer_volume=50;
  assert(std::abs(sample_voice(0,0,0x1FC000,0x1FC000,false,false,false,true)*2-ann_full)<=4);

  // Mute Engine only: announcer, SFX, and race music unaffected.
  g_config=Config(); g_config.engine_volume=0;
  assert(sample_voice(0,4,kEngSsa,kEngSsa,false,true,false,true)==0);
  assert(sample_voice(0,0,0x1FC000,0x1FC000,false,false,false,true)==ann_full);
  assert(sample_voice(1,6,kSfxSsa,kSfxSsa,false,false,false,true)==sfx_full);
  assert(sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,true)==mus_full);
  g_config.engine_volume=50;
  assert(std::abs(sample_voice(0,4,kEngSsa,kEngSsa,false,true,false,true)*2-eng_full)<=4);

  // Mute SFX only: engine, announcer, and race music unaffected.
  g_config=Config(); g_config.sfx_volume=0;
  assert(sample_voice(1,6,kSfxSsa,kSfxSsa,false,false,false,true)==0);
  assert(sample_voice(0,4,kEngSsa,kEngSsa,false,true,false,true)==eng_full);
  assert(sample_voice(0,0,0x1FC000,0x1FC000,false,false,false,true)==ann_full);
  assert(sample_voice(0,1,0x1F4000,0x1F4000,true,false,false,true)==mus_full);
  g_config.sfx_volume=50;
  assert(std::abs(sample_voice(1,6,kSfxSsa,kSfxSsa,false,false,false,true)*2-sfx_full)<=4);

  // Reusing SPU RAM for another sound clears engine classification.
  spu2_init();
  spu2_mark_engine_ssa(kEngSsa,true);
  assert(spu2_is_engine_ssa(kEngSsa));
  const uint8_t zero[16]{};
  spu2_sram_write(kEngSsa,zero,sizeof zero);
  assert(!spu2_is_engine_ssa(kEngSsa));
 }

 // 5. Reusing a song ring for another sound removes old classification.
 sample(100,0,true);const uint8_t zero[16]{};
 spu2_sram_write(music_blocks::first,zero,sizeof zero);
 assert(!music_blocks::contains(music_blocks::first));
 // 6. The menus' own player: every song once, silent at 0, fades out for a race and carries on after it.
 {
  const char *path="menu_music_test.bnk";
  FILE *f=fopen(path,"wb");assert(f);
  for(int song=0;song<2;++song)for(int b=0;b<128*200;++b){uint8_t block[16]={0,0};for(int i=2;i<16;++i)block[i]=song?0x22:0x11;fwrite(block,1,16,f);}
  fclose(f);
  const uint32_t bytes=128*200*16;
  menu_music::set_bank(path,{{1,0,bytes},{2,bytes/2048,bytes}});
  assert(menu_music::ready());
  g_config=Config();g_config.menu_music_volume=100;
  // The game's own loop makes way for the player.
  assert(sample_voice(0,5,0x050000,0x050000,false,false,false,false,true)==0);
  std::vector<int16_t> out(48000*2);
  const auto play=[&](bool wanted,int volume){std::fill(out.begin(),out.end(),int16_t(0));menu_music::mix(out.data(),48000,wanted,volume);return int(out[out.size()-2]);};
  assert(play(true,0)==0);
  const int first=play(true,100);assert(first==4096||first==8192);
  assert(std::abs(play(true,10)*10-first)<=10);
  assert(play(false,100)==0&&out[100]!=0);  // fades, not cut
  assert(play(false,100)==0&&out[100]==0);
  assert(play(true,100)==first);            // the same song goes on
  bool other=false;for(int i=0;i<40;++i)other|=play(true,100)==(first==4096?8192:4096);
  assert(other);
  menu_music::reset();assert(!menu_music::ready());
  std::remove(path);
 }
 std::puts("Granular audio & menu music volume real mixer checks passed");
}
