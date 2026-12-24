#include "../runtime/platform/display_rect.h"
#include "../runtime/platform/presentation.h"
#include <thread>
#include "../runtime/platform/screenshot_size.h"
#include "../runtime/core/config.h"
#include "../runtime/platform/platform.h"
#include <cstdio>
#include <string>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#ifdef EOD_DISPLAY_BACKEND_TEST
extern "C" { uint8_t *g_ram = nullptr; }
uint64_t kernel_vblank_count() { return 0; }
uint64_t kernel_menu_hold_frames() { return 0; }
bool mac_app_quit_keys_held() { return false; }
bool mac_app_close_button_held() { return false; }
void mac_app_note_close_button() {}
void gs_editor_preview_software_frame(bool) {} // no renderer/GS in this CPU-only display test
uint64_t platform_time_us() { return 0; }
bool mac_app_settings() { return false; }
std::string mac_app_support() { return "."; }  // the fatal-error log path (platform_fatal_message)
#endif
static int failures;
static void rect(int aspect,int width,int height,DisplayRect expected) {
    auto got=display_rect(aspect,width,height);
    if(got.x!=expected.x || got.y!=expected.y || got.width!=expected.width || got.height!=expected.height) {
        fprintf(stderr,"rect aspect%d %dx%d -> %d,%d %dx%d\n",aspect,width,height,got.x,got.y,got.width,got.height);++failures;
    }
}
int main() {
    for(int launch=0;launch<=3;launch++) {
        if(presentation::for_context(launch,true)!=launch) ++failures;
        if(presentation::for_context(launch,false)!=((launch==1 || launch==3) ? 0 : launch)) ++failures;
        if(presentation::from_tag(presentation::tag(launch))!=launch) ++failures;
    }
    if(presentation::from_tag(0)!=-1 || presentation::from_tag(0x41535007)!=-1) ++failures;
    presentation::set(0);
    bool independent=false;
    std::thread worker([&] {
        independent=presentation::current(3)==3; // EE override never leaks to GS thread
        presentation::set(1);
        independent=independent && presentation::current(3)==1;
    });worker.join();
    if(!independent || presentation::current(3)!=0) ++failures;
    presentation::set(-1);
    const int panel = drawable_aspect(3024,1964);
    if (!custom_aspect(panel) || presentation::from_tag(presentation::tag(panel)) != panel ||
        drawable_aspect(1920,1080) != 1 || drawable_aspect(1920,1200) != 3 ||
        drawable_aspect(640,480) != 0 || drawable_aspect(0,0) != 0) ++failures;
    presentation::set_drawable_size(3024,1676);
    presentation::swapchain_aspect.store(panel);
    presentation::set_drawable_size(3024,1898);
    if (presentation::active_drawable() != panel) ++failures;
    presentation::swapchain_aspect.store(-1);
    if (presentation::active_drawable() != drawable_aspect(3024,1898)) ++failures;
    auto screen=screenshot_size(640,448,6,nullptr,nullptr,3024,1898);
    if (!screen.composed || !screen.valid || screen.width!=3024 || screen.height!=1898) ++failures;
    rect(panel,3024,1964,{0,0,3024,1964});
    rect(panel,1512,982,{0,0,1512,982});
    presentation::set(panel);
    if (presentation::current(0) != panel) ++failures;
    presentation::set(-1);
    rect(3,3840,2400,{0,0,3840,2400});
    rect(1,3840,2400,{0,120,3840,2160});
    rect(3,3840,2160,{192,0,3456,2160});
    rect(0,3840,2160,{480,0,2880,2160});
    rect(3,3024,1964,{0,37,3024,1890}); // MBP: avoid stretching into the extra top/bottom area
    rect(1,3024,1964,{0,131,3024,1701});
    rect(3,2880,1800,{0,0,2880,1800});
    rect(2,3840,2400,{0,0,3840,2400});
    rect(3,0,2400,{0,0,0,0});
    auto size=screenshot_size(640,448,6,"3840","2400");
    if(!size.valid || !size.composed || size.width!=3840 || size.height!=2400) ++failures;
    auto native=screenshot_size(640,448,6,nullptr,nullptr);
    if(!native.valid || native.composed || native.width!=3840 || native.height!=2688) ++failures;
    if(screenshot_size(640,448,6,"3840",nullptr).valid || screenshot_size(640,448,6,"90000","2400").valid ||
       screenshot_size(640,448,6,"3840x","2400").valid || screenshot_size(640,448,6,"0","2400").valid) ++failures;
    if(display_aspect("4:3")!=0 || display_aspect("16:9")!=1 || display_aspect("stretch")!=2 || display_aspect("16:10")!=3) ++failures;
#ifdef EOD_DISPLAY_BACKEND_TEST
    PlatformConfig startup;startup.aspect=1;
    platform_configure_display(startup); // no SDL_Init, window, audio or controller discovery
    g_config.aspect="4:3"; // a later Settings save must not change this launch's camera/composition
    int x,y,w,h;platform_display_rect(3840,2400,&x,&y,&w,&h);
    if(x || y!=120 || w!=3840 || h!=2160) ++failures;
    presentation::set(presentation::from_tag(presentation::tag(0))); // ordered menu frame
    platform_display_rect(3840,2400,&x,&y,&w,&h);
    if(x!=320 || y || w!=3200 || h!=2400) ++failures;
    presentation::set(presentation::from_tag(presentation::tag(1))); // ordered widescreen frame
    platform_display_rect(3840,2400,&x,&y,&w,&h);
    if(x || y!=120 || w!=3840 || h!=2160) ++failures;
    presentation::set(-1);
#endif
    std::string file=(std::filesystem::temp_directory_path()/"eod-aspect-config.XXXXXX").string();
    int fd=mkstemp(file.data());if(fd<0)return 2;close(fd);
    Config saved,loaded;
    if(saved.aspect!="display") ++failures;
    saved.width=1920;saved.height=1200;
    for (const char *aspect : {"display", "auto", "4:3", "16:9", "16:10", "stretch"}) for(int scale:{6,7,8}) {
        saved.aspect=aspect;
        saved.render_scale=scale;
        if(!config_save(file,saved) || !config_load(file,loaded) || loaded.aspect!=aspect || loaded.render_scale!=scale)
            ++failures;
    }
    std::filesystem::remove(file);
    if(failures) { fprintf(stderr,"display composition: %d failure(s)\n",failures);return 1; }
    puts("4K/MBP aspect rectangles, output capture dimensions, and 16:10 config round-trip passed (CPU only)");
}
