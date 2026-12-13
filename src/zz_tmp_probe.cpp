// TEMP probe (delete before commit)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "core/cpu.h"
#include "core/memory.h"
#include <cstdio>
extern "C" void f_0016C7C8_orig(void);
extern "C" void f_0016C7C8(void) {
    uint32_t a0 = g_ee.r[4].uw[0], ra = g_ee.r[31].uw[0];
    uint32_t c = ee_r32(a0 + 0xC);
    uint32_t vt = c ? ee_r32(c) : 0;
    if (c && (vt < 0x3F0000 || vt > 0x400000))
        { uint32_t sp = g_ee.r[29].uw[0]; fprintf(stderr, "[probe] 16C7C8 obj=%08x vt=%08x child=%08x ra=%08x up=%08x s0..: %08x %08x %08x %08x\n", a0, ee_r32(a0), c, ra, ee_r32(sp+0x20), ee_r32(sp+0x30), ee_r32(sp+0x40), ee_r32(sp+0x50), ee_r32(sp+0x60)); for (int i=0;i<0x100;i+=4) fprintf(stderr, "%08x%c", ee_r32(sp+i), (i%32==28)?10:32); }
    { uint32_t p = ee_r32(0x3CD950); fprintf(stderr, "[probe] pool=%08x store=%08x free=%08x size=%x count=%u live=%u livecnt=%u\n", p, ee_r32(p+0xC), ee_r32(p+0x10), ee_r32(p+0x14), ee_r32(p+0x18), ee_r32(p+0x1C), ee_r32(0x3CD954)); }
    f_0016C7C8_orig();
}
namespace {
uint8_t *g_w, *g_pg; bool g_hit; int g_n;
LONG CALLBACK veh(EXCEPTION_POINTERS *e) {
    auto *r = e->ExceptionRecord;
    if (r->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && g_pg) {
        uint8_t *a = (uint8_t *)r->ExceptionInformation[1];
        if (a < g_pg || a >= g_pg + 4096) return EXCEPTION_CONTINUE_SEARCH;
        DWORD o; VirtualProtect(g_pg, 4096, PAGE_READWRITE, &o);
        g_hit = a >= g_w && a < g_w + 4;
        e->ContextRecord->EFlags |= 0x100;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (r->ExceptionCode == EXCEPTION_SINGLE_STEP && g_pg) {
        if (g_hit && g_n++ < 40) {
            uint32_t v; memcpy(&v, g_w, 4);
            fprintf(stderr, "[watch] =%08x ra=%08x a0=%08x s0=%08x s1=%08x sp=%08x rip=%p\n", v, g_ee.r[31].uw[0], g_ee.r[4].uw[0], g_ee.r[16].uw[0], g_ee.r[17].uw[0], g_ee.r[29].uw[0], (void*)e->ContextRecord->Rip);
        }
        DWORD o; VirtualProtect(g_pg, 4096, PAGE_READONLY, &o);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
}
extern "C" void f_001699B0_orig(void);
extern "C" void f_001699B0(void) {
    uint32_t obj = g_ee.r[4].uw[0];
    f_001699B0_orig();
    fprintf(stderr, "[probe] ctor obj=%08x ret=%08x +78=%08x a1=%08x\n", obj, g_ee.r[2].uw[0], ee_r32(obj+0x78), g_ee.r[5].uw[0]);
    if (obj == 0x01B49AC0 && !g_pg) {
        g_w = g_ram + obj + 0x78; g_pg = (uint8_t *)((uintptr_t)g_w & ~(uintptr_t)4095);
        AddVectoredExceptionHandler(1, veh);
        DWORD o; VirtualProtect(g_pg, 4096, PAGE_READONLY, &o);
        fprintf(stderr, "[watch] armed\n");
    }
}
extern "C" void f_0013D9A8_orig(void);
extern "C" void f_0013D9A8(void) {
    static int n; if (n++ < 40) fprintf(stderr, "[ideal] a0=%x g188=%x ra=%x\n", g_ee.r[4].uw[0], ee_r32(0x3CD188), g_ee.r[31].uw[0]);
    f_0013D9A8_orig();
}
extern "C" void f_0013E358_orig(void);
extern "C" void f_0013E358(void) {
    fprintf(stderr, "[ideal-set] a0=%x ra=%x\n", g_ee.r[4].uw[0], g_ee.r[31].uw[0]);
    f_0013E358_orig();
}
