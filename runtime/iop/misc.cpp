// misc.cpp - small IOP services: iopheap, multitap, Logitech USB devices.
#include <cstring>
#include <map>

#include "../core/log.h"
#include "../platform/pad_script.h"
#include "../platform/platform.h"
#include "iop.h"

namespace {
uint32_t rd32(const uint8_t *p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
void wr32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }

bool g_tap_opened;

// Blocks the game took from the heap, and those it gave back. The film player takes the same sizes for every film.
struct HeapBlock { uint32_t size; bool used; };
std::map<uint32_t, HeapBlock> g_heap_blocks;

uint32_t heap_take(uint32_t size) {
    size = (size + 63) & ~63u;
    auto best = g_heap_blocks.end();
    for (auto it = g_heap_blocks.begin(); it != g_heap_blocks.end(); ++it)
        if (!it->second.used && it->second.size >= size && (best == g_heap_blocks.end() || it->second.size < best->second.size)) best = it;
    if (best == g_heap_blocks.end()) best = g_heap_blocks.emplace(iop_alloc(size), HeapBlock{size, true}).first;
    best->second.used = true;
    return best->first;
}
bool heap_give_back(uint32_t address) {
    const auto it = g_heap_blocks.find(address);
    if (it == g_heap_blocks.end() || !it->second.used) return false;
    it->second.used = false;
    return true;
}
}  // namespace

bool iop_port_has_multitap(unsigned port) {
    if (port != 0 || !g_tap_opened) return false;
    if (pad_script_spec(2) || pad_script_spec(3) || pad_script_spec(4)) return true;
    HostPadState p2{}, p3{};
    platform_get_pad(2, &p2);
    platform_get_pad(3, &p3);
    return p2.connected || p3.connected;
}

void iop_misc_init() {
    // iopheap: sceSifAllocIopHeap / sceSifFreeIopHeap / sceSifLoadIopHeap
    iop_register_server(0x80000003, "iopheap", [](const RpcCall &c, uint8_t *buf) -> uint32_t {
        switch (c.fno) {
        case 1: {
            uint32_t size = rd32(buf);
            uint32_t a = heap_take(size);
            LOG(LOG_IOP, "AllocIopHeap(%u) = %08x", size, a);
            wr32(buf, a);
            return 4;
        }
        case 2: {
            const uint32_t a = rd32(buf);
            const bool known = heap_give_back(a);
            LOG(LOG_IOP, "FreeIopHeap(%08x)%s", a, known ? "" : ": not a block in use");
            wr32(buf, known ? 0 : uint32_t(-1));
            return 4;
        }
        default:
            WARN("iopheap fno %u not implemented", c.fno);
            wr32(buf, 0);
            return 4;
        }
    });

    // Retail libmtap (EE 0x390D20–0x391178) sends 128-byte blocks, fno 1.
    // MTAPMAN.IRX's port open succeeds even if its subsequent connection query is false.
    g_tap_opened = false;
    constexpr uint32_t open = 0x80000901, close = 0x80000902, connection = 0x80000903;
    constexpr uint32_t priority = 0x80000904, version = 0x80000905;
    auto mtap = [](const RpcCall &c, uint8_t *buf) -> uint32_t {
        constexpr uint32_t packet_size = 128;
        const uint32_t port = c.in_size >= 4 ? rd32(buf) : UINT32_MAX;
        memset(buf, 0, packet_size);
        if (c.fno != 1) return packet_size;
        uint32_t result = 0;
        switch (c.sid) {
        case open:
            if (port == 0) {
                g_tap_opened = true;
                const bool scripted_tap = pad_script_spec(2) || pad_script_spec(3) || pad_script_spec(4);
                const bool attached = iop_port_has_multitap(0);
                LOG(LOG_PAD, "multitap port 0 %s",
                    scripted_tap ? "connected (scripted)" : (attached ? "connected (3P/4P)" : "absent"));
            }
            result = port < 4;
            break;
        case close:
            if (port == 0) g_tap_opened = false;
            result = port < 4;
            break;
        case connection:
            result = iop_port_has_multitap(port);
            break;
        case priority:
            // This SDK call is unused by EoD. There are no multitap IOP threads to reprioritize.
            return packet_size;
        case version:
            wr32(buf, 0x302);  // MTAPMAN.IRX version at 0x19C4
            return packet_size;
        }
        wr32(buf + 4, result);
        return packet_size;
    };
    for (uint32_t sid : {open, close, connection, priority, version})
        iop_register_server(sid, "mtapman", mtap);

    // Logitech USB wheel/keyboard (lgdev.irx, liblgdev): report the expected
    // module version and no devices.
    iop_register_server(0x046D046D, "lgdev", [](const RpcCall &c, uint8_t *buf) -> uint32_t {
        memset(buf, 0, c.recv_size);
        if (c.fno == 12) wr32(buf + 4, 0x010B1900);  // lgDevInit: module version
        else LOG(LOG_IOP, "lgdev fno %u", c.fno);
        return c.recv_size;
    });
}
