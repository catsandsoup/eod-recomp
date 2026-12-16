#import <Cocoa/Cocoa.h>
#include <atomic>

#include "../core/host_file.h"
#include "macos_app.h"
#include "../core/config.h"
#include <filesystem>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <map>
#include <sstream>
#include <CommonCrypto/CommonDigest.h>

// A small target keeps the synchronous copy cancellable while Cocoa events are
// pumped between chunks. The importer owns cleanup and preserves prior installs.
@interface EODDiscCancel : NSObject
@property(nonatomic) BOOL cancelled;
- (void)cancel:(id)sender;
@end
@implementation EODDiscCancel
- (void)cancel:(id)sender { (void)sender; self.cancelled = YES; }
@end

namespace fs = std::filesystem;
static std::string config_path;
static bool bundle_flag(NSString *key) {
    return [[[NSBundle mainBundle] infoDictionary][key] isEqual:@YES];
}

void mac_app_apply_bundle_defaults() {
#ifdef EOD_PLUME
    if (bundle_flag(@"EODPreferNativeRenderer")) g_config.native_renderer = true;
#endif
}

static NSString *ns(const std::string &s) { return [NSString stringWithUTF8String:s.c_str()]; }
static void error(const std::string &s) {
    NSAlert *a = [NSAlert new]; a.messageText = @"Eve of Destruction"; a.informativeText = ns(s); [a runModal];
}
std::string mac_app_support() {
    if (const char *p = getenv("EOD_APP_SUPPORT")) return p;
    NSString *p = NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES).firstObject;
    return std::string(p.UTF8String) + "/TDEODRecomp";
}

// The one player-facing content root. It is composed offline by
// tools/build_integrated_profile.py (Phantom, Battle catalogs, NASCAR Cup, with every
// native record preserved) and shipped inside the app. INTEGRATED.MANIFEST lists
// "sha256 size relative-path" for every file; all required files must be listed
// and match, so a damaged or half-copied root is an error, never a quieter game.
static const char *const kIntegratedRequired[] = {
    "DATA/RES/COMMON.RES", "DATA/RES/CT.RES", "DATA/RES/UICAR.RES", "DATA/RES/RACE.RES",
    "DATA/CAR/PHANTOM.CAR", "DATA/CAR/CUPCAR.CAR"};

static bool sha256_file(const fs::path &path, std::string &hex, uintmax_t &size) {
    FILE *f = fopen(path.c_str(), "rb");
    if (!f) return false;
    CC_SHA256_CTX ctx; CC_SHA256_Init(&ctx);
    std::vector<unsigned char> buffer(1 << 20);
    size = 0;
    size_t n;
    while ((n = fread(buffer.data(), 1, buffer.size(), f)) > 0) { CC_SHA256_Update(&ctx, buffer.data(), (CC_LONG)n); size += n; }
    const bool ok = !ferror(f);
    fclose(f);
    unsigned char digest[CC_SHA256_DIGEST_LENGTH]; CC_SHA256_Final(digest, &ctx);
    char text[CC_SHA256_DIGEST_LENGTH * 2 + 1];
    for (int i = 0; i < CC_SHA256_DIGEST_LENGTH; i++) snprintf(text + i * 2, 3, "%02x", digest[i]);
    hex = text;
    return ok;
}

std::string mac_app_validate_integrated(const std::string &root) {
    std::error_code ec;
    if (!fs::is_directory(root, ec)) return "The built-in game content folder is missing: " + root;
    std::ifstream manifest(fs::path(root) / "INTEGRATED.MANIFEST");
    if (!manifest) return "The built-in game content has no INTEGRATED.MANIFEST: " + root;
    std::map<std::string, std::pair<std::string, uintmax_t>> listed;
    std::string line;
    while (std::getline(manifest, line)) {
        std::istringstream in(line);
        std::string hash, name; uintmax_t size = 0;
        if (!(in >> hash >> size >> name)) { if (line.empty()) continue; return "The built-in game content manifest is damaged."; }
        if (hash.size() != 64 || name.empty() || name[0] == '/' || name.find("..") != std::string::npos)
            return "The built-in game content manifest is damaged.";
        listed[name] = {hash, size};
    }
    for (const char *required : kIntegratedRequired) {
        auto it = listed.find(required);
        if (it == listed.end()) return std::string("The built-in game content is incomplete (not listed): ") + required;
        std::string hash; uintmax_t size = 0;
        const fs::path path = fs::path(root) / required;
        if (!fs::is_regular_file(path, ec) || ec) return std::string("The built-in game content is missing ") + required;
        if (!sha256_file(path, hash, size) || size != it->second.second || hash != it->second.first)
            return std::string("The built-in game content is damaged: ") + required;
    }
    return "";
}

static bool activate_integrated(std::string *why, bool allow_missing, bool *loaded) {
    if (loaded) *loaded = false;
    std::vector<fs::path> candidates;
    if (NSString *resources = [NSBundle mainBundle].resourcePath)
        candidates.push_back(fs::path(resources.UTF8String) / "Mods" / "integrated");
    candidates.push_back(fs::path(mac_app_support()) / "mods" / "integrated");
    fs::path root = candidates.back();
    candidates.push_back(fs::path(mac_app_support()) / "bundle-mods" / "integrated");
    bool missing = true;
    for (const auto &candidate : candidates) {
        std::error_code ec;
        const auto status = fs::symlink_status(candidate, ec);
        if (ec == std::errc::no_such_file_or_directory || (!ec && status.type() == fs::file_type::not_found))
            continue;
        // A dangling symlink, unreadable path, or partial install still needs validation.
        missing = false;
        root = candidate;
        break;
    }
    if (allow_missing && missing) return true;
    const std::string problem = mac_app_validate_integrated(root.string());
    if (!problem.empty()) { if (why) *why = problem; return false; }
    if (setenv("EOD_MOD_DIR", root.c_str(), 1) != 0) { if (why) *why = "Could not select the built-in game content."; return false; }
    if (loaded) *loaded = true;
    return true;
}

bool mac_app_activate_integrated(std::string *why) {
    return activate_integrated(why, false, nullptr);
}

bool mac_app_select_mods(bool headless) { return mac_app_select_mods(headless, nullptr); }

bool mac_app_select_mods(bool headless, std::string *problem) {
    // Automation and an explicit developer overlay never open or override anything.
    if (headless || getenv("EOD_MOD_DIR")) return true;
    // Explicit diagnostic only: retail game without Phantom, Battle or NASCAR content.
    if (const char *native = getenv("EOD_NATIVE_ONLY")) if (native[0] == '1') {
        fprintf(stderr, "EOD_NATIVE_ONLY=1: launching the retail game without the integrated content\n");
        return true;
    }
    // Public packages and unbundled builds default to disc-only (matching Windows).
    // Only a bundle explicitly packaged with EODIntegratedContentOptional=NO requires the integrated pack.
    // Installed overlays in Application Support can still be auto-switched when joining a modded host.
    const bool require_integrated = [[[NSBundle mainBundle] infoDictionary][@"EODIntegratedContentOptional"] isEqual:@NO];
    if (!require_integrated) return true;
    std::string why;
    bool loaded = false;
    if (activate_integrated(&why, false, &loaded)) {
        // Everything lockable is unlocked by default in the player path, whatever eod.ini says; the
        // stored file is not rewritten. EOD_UNLOCK_ALL stays an explicit override. The native
        // mechanism (src/game_patches.cpp) writes global prize/feat/track flags, so Career shares them.
        if (loaded && !getenv("EOD_UNLOCK_ALL")) g_config.unlock_all = true;
        return true;
    }
    fprintf(stderr, "Integrated content: %s\n", why.c_str());
    if (problem) {  // shown in-game by the front end (runtime/ui) instead of a Cocoa alert
        *problem = why + "\n\nEve of Destruction will not start with only part of the game. Reinstall or restore the app, "
                         "or restore the previous copy from backup.";
        return false;
    }
    [NSApplication sharedApplication];
    [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    [NSApp activateIgnoringOtherApps:YES];
    error(why + "\n\nEve of Destruction will not start with only part of the game. Reinstall or restore the app, or restore the previous copy from backup.");
    return false;
}

bool mac_app_prepare(std::string &data, const std::string &config, bool headless, const DiscId &id) {
    return mac_app_prepare(data, config, headless, id, nullptr);
}

static DiscResult select_disc(const std::string &source, std::string &data, const std::string &config,
                              const DiscId &id, const DiscProgress &progress = {}) {
    std::error_code ec;
    std::string selected;
    if (disc_check_folder(source, id).ok()) {
        selected = host_path_utf8(fs::absolute(host_path(source), ec).lexically_normal());
        if (ec) return {DiscStatus::IoError, "Could not resolve the selected disc folder."};
    } else {
        selected = mac_app_support() + "/disc";
        DiscResult result = disc_import(source, selected, id, progress);
        if (!result.ok()) return result;
    }
    if (selected == g_config.data_dir) { data = selected; return {}; }
    fs::create_directories(fs::path(config).parent_path(), ec);
    Config updated = g_config;
    updated.data_dir = selected;
    if (!config_save(config, updated))
        return {DiscStatus::IoError, "Could not save your disc location. Check the settings folder permissions."};
    g_config.data_dir = data = selected;
    return {};
}

std::string mac_app_install_disc(const std::string &source, const std::string &config, const DiscId &id) {
    std::string selected;
    return select_disc(source, selected, config, id).message;
}

bool mac_app_prepare(std::string &data, const std::string &config, bool headless, const DiscId &id, std::string *problem) {
    config_path = config;
    const std::string support = mac_app_support();
    const auto recovery = disc_recover_install(support + "/disc");
    if (!recovery.ok()) fprintf(stderr, "%s\n", recovery.message.c_str());
    std::error_code ec;
    fs::create_directories(support + "/memcard", ec);
    if (ec) { fprintf(stderr, "Application Support: %s\n", ec.message().c_str()); return false; }
    if (g_config.memcard_dir.empty()) g_config.memcard_dir = support + "/memcard";
    if (const char *p = getenv("EOD_DATA")) if (data.empty()) data = p;
    if (!data.empty()) {
        // Validate before main's fatal-error path: platform_init has not yet
        // established whether SDL dialogs are allowed for this launch.
        DiscResult r = select_disc(data, data, config, id);
        if (r.ok()) return true;
        if (problem && !headless) { *problem = r.message; return false; }
        if (headless) fprintf(stderr, "%s\n", r.message.c_str());
        else {
            [NSApplication sharedApplication];
            [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
            [NSApp activateIgnoringOtherApps:YES];
            error(r.message);
        }
        return false;
    }
    data = support + "/disc";
    if (disc_check_folder(data, id).ok()) return true;
    if (headless) { fprintf(stderr, "No valid installed disc. Pass --data DIR or EOD_DATA; headless mode never opens dialogs.\n"); return false; }
    if (problem) {  // first run: the in-game disc chooser (runtime/ui) replaces the Cocoa panels
        *problem = "No game disc is installed yet. Choose your North American v1.00 disc image (.iso, .bin/.cue) or the "
                   "folder that holds SLUS_209.10, SYSTEM.CNF and DATA. It is copied into the app's folder; your "
                   "original files stay untouched.";
        return false;
    }
    [NSApplication sharedApplication];
    [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    [NSApp activateIgnoringOtherApps:YES];
    for (;;) {
        NSOpenPanel *picker = [NSOpenPanel openPanel];
        picker.title = @"Choose your Eve of Destruction disc";
        picker.message = @"Choose your North American v1.00 ISO, or the folder containing SLUS_209.10, SYSTEM.CNF and DATA. Your original files stay untouched.";
        picker.canChooseFiles = YES; picker.canChooseDirectories = YES; picker.allowsMultipleSelection = NO;
        if ([picker runModal] != NSModalResponseOK) return false;
        NSPanel *panel = [[NSPanel alloc] initWithContentRect:NSMakeRect(0,0,470,150) styleMask:NSWindowStyleMaskTitled backing:NSBackingStoreBuffered defer:NO];
        panel.title = @"Installing your disc";
        NSTextField *label = [NSTextField labelWithString:@"Checking game version…"];
        label.frame = NSMakeRect(20,100,430,30); [panel.contentView addSubview:label];
        NSProgressIndicator *bar = [[NSProgressIndicator alloc] initWithFrame:NSMakeRect(20,70,430,20)];
        bar.indeterminate = NO; bar.minValue = 0; bar.maxValue = 100; [panel.contentView addSubview:bar];
        EODDiscCancel *cancel = [EODDiscCancel new];
        NSButton *cancelButton = [NSButton buttonWithTitle:@"Cancel" target:cancel action:@selector(cancel:)];
        cancelButton.frame = NSMakeRect(350,20,100,30); cancelButton.keyEquivalent = @"\x1b";
        [panel.contentView addSubview:cancelButton];
        [panel center]; [panel makeKeyAndOrderFront:nil];
        DiscResult r = select_disc(picker.URL.path.UTF8String, data, config, id, [&](uint64_t done, uint64_t total, const std::string &file) {
            bar.doubleValue = total ? 100.0 * done / total : 0;
            label.stringValue = ns("Copying " + file); [panel displayIfNeeded];
            NSEvent *event;
            while ((event = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:[NSDate distantPast]
                                                 inMode:NSDefaultRunLoopMode dequeue:YES])) [NSApp sendEvent:event];
            return !cancel.cancelled;
        });
        [panel orderOut:nil];
        if (r.status == DiscStatus::Cancelled) return false;
        if (r.ok()) return true;
        error(r.message);
    }
}

bool mac_app_settings() {
    [NSApplication sharedApplication];
    NSAlert *a = [NSAlert new]; a.messageText = @"Settings";
    a.informativeText = @"Press F2 during play for Controls and player 2 help, including current device assignments. Window size, fullscreen, smoothing, volume, key bindings, cheats, multipliers, damage scaling and manual recovery apply now. Aspect ratio, camera projection and other changes apply on the next launch. PS2 key fields below apply only to the Original keyboard preset. Multiple keys may be separated by commas.";
    [a addButtonWithTitle:@"Save"]; [a addButtonWithTitle:@"Cancel"];
    struct Field { std::string label; std::string value; };
    std::vector<Field> fields = {
        {"Renderer",g_config.renderer}, {"Internal resolution (0 auto, 1–8 Vulkan)",std::to_string(g_config.render_scale)},
        {"Window width (points)",std::to_string(g_config.width)}, {"Window height (points)",std::to_string(g_config.height)},
        {"Fullscreen",std::to_string(g_config.fullscreen)}, {"VSync",std::to_string(g_config.vsync)},
        {"Aspect (next launch)",g_config.aspect}, {"Smooth display",std::to_string(g_config.smooth_display)},
        {"Frame skip",std::to_string(g_config.frame_skip)}, {"Audio enabled",std::to_string(g_config.audio)},
        {"Volume (0–100)",std::to_string(g_config.volume)}, {"Keyboard port (-1 auto, 0 off, 1, 2)",std::to_string(g_config.keyboard_port)},
        {"Vibration",std::to_string(g_config.vibration)}, {"Memory card folder",g_config.memcard_dir}, {"Disc folder",g_config.data_dir},
        {"Controller layout",g_config.controller_layout}, {"Keyboard layout",g_config.keyboard_layout}, {"Detail (next launch)",g_config.detail},
        {"Manual recovery only",std::to_string(g_config.manual_recovery)},
        {"Chicken fight (L2 fires chickens)",std::to_string(g_config.cheat_chickens)},
        {"Turbo boost (L2 boosts)",std::to_string(g_config.cheat_turbo)},
        {"Single player battle mode",std::to_string(g_config.sp_battle_mode)},
        {"Unlock all out of box",std::to_string(g_config.unlock_all)},
        {"Battle bots (next event)",std::to_string(g_config.battle_bots)},
        {"Invincibility (all humans)",std::to_string(g_config.cheat_invincible)},
        {"Allow cheats in Career",std::to_string(g_config.career_cheats)},
        {"Per-car damage scaling",std::to_string(g_config.car_durability)},
        {"Turbo multiplier (0.1–100)",std::to_string(g_config.turbo_scale)},
        {"Chicken force (0.1–100)",std::to_string(g_config.chicken_force_scale)},
        {"Chicken radius (0.1–100)",std::to_string(g_config.chicken_radius_scale)}
    };
    const int key_start = static_cast<int>(fields.size());
    for (int i=0;i<KEY_COUNT;i++) fields.push_back({kPadKeyLabels[i],g_config.keys[i]});
    NSScrollView *scroll = [[NSScrollView alloc] initWithFrame:NSMakeRect(0,0,560,430)]; scroll.hasVerticalScroller = YES;
    NSView *view = [[NSView alloc] initWithFrame:NSMakeRect(0,0,540,fields.size()*32)];
    NSMutableArray<NSControl *> *inputs = [NSMutableArray new];
    for (size_t i=0;i<fields.size();i++) {
        CGFloat y = (fields.size()-i-1)*32;
        NSTextField *label=[NSTextField labelWithString:ns(fields[i].label)]; label.frame=NSMakeRect(0,y+5,215,22); [view addSubview:label];
        NSControl *input;
        if (i==4 || i==5 || i==7 || i==8 || i==9 || i==12 || (i>=18 && i<=26)) {
            NSButton *check=[NSButton checkboxWithTitle:@"Enabled" target:nil action:nil];
            check.state=fields[i].value=="1" ? NSControlStateValueOn : NSControlStateValueOff;
            input=check;
        } else if (i==0 || i==6 || i==15 || i==16 || i==17) {
            NSPopUpButton *popup=[[NSPopUpButton alloc] initWithFrame:NSZeroRect pullsDown:NO];
            if (i==17) {
                [popup addItemsWithTitles:@[@"Original",@"High",@"Maximum"]];
                [popup selectItemAtIndex:fields[i].value=="maximum" ? 2 : fields[i].value=="high" ? 1 : 0];
            } else if (i==16) {
                [popup addItemsWithTitles:@[@"Original (PS2 keys)",@"Racing (WASD + arrows)"]];
                [popup selectItemAtIndex:fields[i].value=="racing" ? 1 : 0];
            } else if (i==15) {
                [popup addItemsWithTitles:@[@"Original (PS2)",@"Modern (analog triggers)"]];
                [popup selectItemAtIndex:fields[i].value=="modern" ? 1 : 0];
            } else {
                [popup addItemsWithTitles:i==0 ? @[@"software",@"vulkan"] : @[@"auto",@"4:3",@"16:9",@"stretch"]];
                [popup selectItemWithTitle:ns(fields[i].value)];
            }
            input=popup;
        } else {
            NSTextField *text=[[NSTextField alloc] initWithFrame:NSZeroRect];
            text.stringValue=ns(fields[i].value); input=text;
        }
        if (i==18) input.toolTip=@"Explore without automatic wrong-way, upside-down or off-track countdown resets. SELECT still recovers your car. Applies when you save; AI recovery is unchanged.";
        if (i==19) input.toolTip=@"Press L2 to fire a chicken; release before firing again. Also toggle live with L1+R1+D-Pad Up or L3+R3.";
        if (i==23) input.toolTip=@"Experimental AI opponents with native weapons and respawns; navigation can stall at obstacles. Applies when starting the next event.";
        if (i==20) input.toolTip=@"Enables supercharged turbo boost on holding L2. Also toggle live with L1+R1+D-Pad Right.";
        if (i==24) input.toolTip=@"Protects all human players (P1–P4). AI still take damage. Existing damage remains. Applies when saved.";
        input.frame=NSMakeRect(220,y,310,26); [view addSubview:input]; [inputs addObject:input];
    }
    scroll.documentView=view; [view scrollPoint:NSMakePoint(0,view.frame.size.height)]; a.accessoryView=scroll;
    if ([a runModal]!=NSAlertFirstButtonReturn) return false;
    Config c=g_config;
    auto value=[&](int i)->std::string {
        NSControl *input=inputs[i];
        if (i==17) { NSInteger n=((NSPopUpButton *)input).indexOfSelectedItem; return n==2 ? "maximum" : n==1 ? "high" : "original"; }
        if (i==16) return ((NSPopUpButton *)input).indexOfSelectedItem==1 ? "racing" : "original";
        if (i==15) return ((NSPopUpButton *)input).indexOfSelectedItem==1 ? "modern" : "original";
        if ([input isKindOfClass:[NSPopUpButton class]]) return std::string(((NSPopUpButton *)input).titleOfSelectedItem.UTF8String);
        if ([input isKindOfClass:[NSButton class]]) return ((NSButton *)input).state==NSControlStateValueOn ? "1" : "0";
        return std::string(input.stringValue.UTF8String);
    };
    auto number=[&](int i,int lo,int hi){return std::max(lo,std::min(hi,atoi(value(i).c_str())));};
    c.renderer=value(0); c.render_scale=number(1,0,kMaxRenderScale); c.width=number(2,320,16384); c.height=number(3,240,16384);
    c.fullscreen=number(4,0,1); c.vsync=number(5,0,1); c.aspect=value(6);
    c.smooth_display=number(7,0,1); c.frame_skip=number(8,0,1); c.audio=number(9,0,1); c.volume=number(10,0,100);
    c.keyboard_port=number(11,-1,2); c.vibration=number(12,0,1); c.memcard_dir=value(13); c.data_dir=value(14);
    c.controller_layout=value(15);c.keyboard_layout=value(16);
    c.detail=value(17);
    c.manual_recovery=number(18,0,1);
    c.cheat_chickens=number(19,0,1);
    c.cheat_turbo=number(20,0,1);
    c.sp_battle_mode=number(21,0,1);
    c.unlock_all=number(22,0,1);
    c.battle_bots=number(23,0,1);
    c.cheat_invincible=number(24,0,1);
    c.career_cheats=number(25,0,1);
    c.car_durability=number(26,0,1);
    float *scales[] = {&c.turbo_scale, &c.chicken_force_scale, &c.chicken_radius_scale};
    for (int i=0;i<3;i++) {
        const auto text = value(27+i);
        char *end = nullptr;
        float n = strtof(text.c_str(), &end);
        if (!std::isfinite(n) || end == text.c_str() || *end || n < 0.1f || n > 100.f) {
            error("Multipliers must be numbers between 0.1 and 100."); return false;
        }
        *scales[i] = n;
    }
    for(int i=0;i<KEY_COUNT;i++) c.keys[i]=value(key_start+i);
    if (c.aspect!="display" && c.aspect!="16:10" && c.aspect!="auto" && c.aspect!="4:3" && c.aspect!="16:9" && c.aspect!="stretch") { error("Aspect must be display, auto (game option), 4:3, 16:9, 16:10 or stretch."); return false; }
    if (c.renderer!="software" && c.renderer!="vulkan") { error("Renderer must be software (or vulkan in a build with Vulkan support)."); return false; }
    if (!config_save(config_path,c)) { error("Could not save settings. Check the settings folder permissions."); return false; }
    g_config=c; return true;
}

bool mac_app_quit_keys_held() {
    if (![[NSRunningApplication currentApplication] isActive]) return false;
    const CGEventFlags flags = CGEventSourceFlagsState(kCGEventSourceStateCombinedSessionState);
    return (flags & kCGEventFlagMaskCommand) && CGEventSourceKeyState(kCGEventSourceStateCombinedSessionState, 0x0C /* kVK_ANSI_Q */);
}

// The close button's rectangle in global display coordinates (CoreGraphics: origin top-left of the main display),
// written on the main thread and read by the stall watchdog thread.
static std::atomic<int64_t> g_close_xy{0}, g_close_wh{0};
static std::atomic<uint32_t> g_close_window{0};

void mac_app_note_close_button() {
    static int skip = 0;
    if (skip++ % 30) return;  // the window rarely moves; twice a second is plenty
    NSWindow *win = [NSApp mainWindow] ?: [NSApp keyWindow];
    if (!win) for (NSWindow *w in [NSApp windows]) if ([w isVisible]) { win = w; break; }
    NSButton *b = win ? [win standardWindowButton:NSWindowCloseButton] : nil;
    if (!b || !win.screen) { g_close_window.store(0); return; }
    NSRect r = [win convertRectToScreen:[b convertRect:b.bounds toView:nil]];
    const CGFloat top = NSMaxY(NSScreen.screens.firstObject.frame);  // Cocoa y-up -> CoreGraphics y-down
    const int32_t x = (int32_t)r.origin.x, y = (int32_t)(top - NSMaxY(r)), w = (int32_t)r.size.width, h = (int32_t)r.size.height;
    g_close_xy.store(((int64_t)x << 32) | (uint32_t)y);
    g_close_wh.store(((int64_t)w << 32) | (uint32_t)h);
    g_close_window.store((uint32_t)win.windowNumber);
}

bool mac_app_close_button_held() {
    const uint32_t win = g_close_window.load();
    if (!win || !CGEventSourceButtonState(kCGEventSourceStateCombinedSessionState, kCGMouseButtonLeft)) return false;
    CGEventRef e = CGEventCreate(nullptr);
    if (!e) return false;
    const CGPoint p = CGEventGetLocation(e);
    CFRelease(e);
    const int64_t xy = g_close_xy.load(), wh = g_close_wh.load();
    const double x = (double)(int32_t)(xy >> 32), y = (double)(int32_t)(uint32_t)xy;
    const double w = (double)(int32_t)(wh >> 32), h = (double)(int32_t)(uint32_t)wh;
    if (p.x < x || p.x > x + w || p.y < y || p.y > y + h) return false;
    // Only when no other app's window covers the button: the first normal-layer on-screen window under the
    // cursor (front to back) must be the game window.
    bool ours = false;
    if (CFArrayRef list = CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly | kCGWindowListExcludeDesktopElements, kCGNullWindowID)) {
        for (CFIndex i = 0; i < CFArrayGetCount(list); ++i) {
            CFDictionaryRef d = (CFDictionaryRef)CFArrayGetValueAtIndex(list, i);
            int layer = 0, num = 0;
            CFNumberGetValue((CFNumberRef)CFDictionaryGetValue(d, kCGWindowLayer), kCFNumberIntType, &layer);
            if (layer != 0) continue;
            CGRect b;
            if (!CGRectMakeWithDictionaryRepresentation((CFDictionaryRef)CFDictionaryGetValue(d, kCGWindowBounds), &b) ||
                !CGRectContainsPoint(b, p)) continue;
            CFNumberGetValue((CFNumberRef)CFDictionaryGetValue(d, kCGWindowNumber), kCFNumberIntType, &num);
            ours = (uint32_t)num == win;
            break;
        }
        CFRelease(list);
    }
    return ours;
}
