// pad.cpp - padman.irx HLE (RPC 0x80000100/0x80000101) for the SDK 2.8
// "libpad" (protocol version 4).
//
// Commands arrive as a 128-byte block with the command code in word 0 and
// the result returned in word 3 (words 4, 5 or 7 for the commands that
// read it there, see iop_pad_init).  After scePadPortOpen the IOP writes a
// 128-byte pad_data structure into one of the two halves of the EE pad
// area every frame (the EE picks the half with the newer frame counter):
//   0x00 data[32]      raw controller reply (mode id, buttons, sticks...)
//   0x20 actDirections[2], 0x28 actAlignments[2], 0x30 actData[32]
//   0x50 modeTable[4]  0x58 frame  0x60 length
//   0x64 modeConfig 0x65 modeCurId 0x66 model 0x67 buttonDataReady
//   0x68 nrOfModes 0x69 modeCurOffs 0x6A nrOfActuators 0x6B numActComb
//   0x6D mode 0x6E lock 0x6F actLevel 0x70 state 0x71 reqState
//   0x72 currentTask 0x73 runTask
#include "chord_guard.h"
#include <cstring>

#include "../core/log.h"
#include "../platform/pad_script.h"
#include "../platform/platform.h"
#include "iop.h"

#if defined(__GNUC__) || defined(__clang__)
__attribute__((weak)) uint16_t game_patches_suppressed_buttons() { return 0; }
#endif

namespace {

enum { PAD_STATE_DISCONN = 0, PAD_STATE_STABLE = 6 };
enum { PAD_RSTAT_COMPLETE = 0, PAD_RSTAT_FAILED = 1, PAD_RSTAT_BUSY = 2 };

struct Port {
    bool open = false;
    uint32_t pad_area = 0;   // EE address of 2 x 128 bytes
    uint32_t iop_buf = 0;    // IOP address receiving EE actuator data
    uint32_t actuator_frame = 0; // last consumed EE -> IOP DMA sequence
    uint32_t frame = 0;
    bool analog = true;      // DualShock analog mode
    bool pressure = false;   // pressure sensitive buttons enabled
    uint8_t lock = 0;
    uint8_t req_state = PAD_RSTAT_COMPLETE;
    uint8_t act_align[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
};

Port g_ports[2][4];  // [port][multitap slot]

uint32_t rd32(const uint8_t *p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
void wr32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }

void set_actuators(int port, int slot, const uint8_t *data);

void read_actuator_dma(int port, int slot) {
    Port &p = g_ports[port][slot];
    if (!p.iop_buf) return;
    // The target SDK 2.8 libpad uses a separate 32-byte, double-buffered
    // EE -> IOP packet, independent of the IOP -> EE pad status frame.
    // 0x00390678: {sequence, command=1, length=6, actuator bytes[6]}.
    // 0x0038F878 increments sequence and chooses destination (sequence & 1).
    const uint8_t *newest = nullptr;
    uint32_t sequence = p.actuator_frame;
    for (int half = 0; half < 2; half++) {
        const uint8_t *packet = g_iop_ram + p.iop_buf + half * 32;
        uint32_t next = rd32(packet);
        if ((int32_t)(next - sequence) <= 0) continue;
        if (rd32(packet + 4) != 1 || rd32(packet + 8) != 6) continue;
        sequence = next;
        newest = packet;
    }
    if (newest) {
        p.actuator_frame = sequence;
        set_actuators(port, slot, newest + 12);
    }
}

void write_pad_data(int port, int slot) {
    Port &p = g_ports[port][slot];
    HostPadState hs;
    // Host indices 0 and 1 are the standalone pads. With a scripted multitap
    // (EOD_PAD_SCRIPT_SLOT1..3), slots 1..3 on port 0 use host indices 2..4.
    // With physical 3P/4P controllers on a multitap, port 0 slots 0..3 map
    // directly to host indices 0..3 so all 4 controllers appear in the lobby.
    const bool scripted_tap = pad_script_spec(2) || pad_script_spec(3) || pad_script_spec(4);
    if (iop_port_has_multitap(0) && !scripted_tap) {
        if (port == 0) platform_get_pad(slot, &hs);
    } else if (slot == 0) {
        platform_get_pad(port, &hs);
    } else if (iop_port_has_multitap(port)) {
        platform_get_pad(slot + 1, &hs);
    }
    uint8_t d[128] = {};
    uint8_t mode = !p.analog ? 0x41 : p.pressure ? 0x79 : 0x73;
    static chord_guard::Guard chord[2];   // Start+Select opens the in-game menu: the game never sees that chord
    uint16_t b_clean = slot == 0 && hs.connected ? chord[port].filter(hs.buttons) : hs.buttons;
    if (port == 0 && slot == 0) b_clean &= ~game_patches_suppressed_buttons();
    else b_clean &= ~(game_patches_suppressed_buttons() & PAD_START);  // every player pauses through the quick pause menu
    uint16_t btn = (uint16_t)~b_clean;  // active low
    d[0] = 0x00;
    d[1] = mode;
    d[2] = (uint8_t)btn;
    d[3] = (uint8_t)(btn >> 8);
    d[4] = hs.rx;
    d[5] = hs.ry;
    d[6] = hs.lx;
    d[7] = hs.ly;
    // Ensure pressure[0..11] is populated cleanly for digital buttons when not already analog
    // (esp. Cross pressure[6]=255 when PAD_CROSS is pressed), while preserving sub-threshold
    // analog trigger pulls and clearing buttons suppressed by chord_guard / game_patches.
    static const uint16_t kPressureOrder[12] = {
        PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN, PAD_TRIANGLE, PAD_CIRCLE,
        PAD_CROSS, PAD_SQUARE, PAD_L1, PAD_R1, PAD_L2, PAD_R2
    };
    uint8_t pressure[12];
    memcpy(pressure, hs.pressure, 12);
    for (int i = 0; i < 12; i++) {
        if ((b_clean & kPressureOrder[i]) && pressure[i] == 0) {
            pressure[i] = 255;
        } else if ((hs.buttons & kPressureOrder[i]) && !(b_clean & kPressureOrder[i])) {
            pressure[i] = 0;
        }
    }
    memcpy(d + 8, pressure, 12);
    uint32_t len = mode == 0x41 ? 4 : mode == 0x73 ? 8 : 20;
    // actuators: 0 = small motor (on/off), 1 = large motor (0-255)
    memcpy(d + 0x28, p.act_align, 6);
    const uint8_t act[8] = {0, 1, 0, 50, 1, 1, 1, 100};
    memcpy(d + 0x30, act, 8);
    // mode table: digital, DualShock
    d[0x50] = 4;
    d[0x52] = 7;
    wr32(d + 0x58, ++p.frame);
    wr32(d + 0x60, len);
    d[0x64] = 2;      // modeConfig: configurable device
    d[0x65] = mode;   // modeCurId
    d[0x66] = 3;      // model: DualShock 2
    d[0x67] = 1;      // buttonDataReady
    d[0x68] = 2;      // nrOfModes
    d[0x69] = p.analog ? 1 : 0;
    d[0x6A] = 2;      // nrOfActuators
    d[0x6B] = 1;      // numActComb
    d[0x6D] = p.analog ? 1 : 0;
    d[0x6E] = p.lock;
    d[0x70] = hs.connected ? PAD_STATE_STABLE : PAD_STATE_DISCONN;
    d[0x71] = p.req_state;
    d[0x72] = 1;      // currentTask
    // DS2 buttonInfo pressure mask (0x0003FFFF little-endian at d[0x79..0x7C]):
    // lets scePadInfoButtonMask -> scePadInfoPressMode -> scePadEnterPressMode enable
    // pressure mode (0x79, len=20) so d[8..19] pressure bytes reach the game.
    d[0x79] = 0xFF;
    d[0x7A] = 0xFF;
    d[0x7B] = 0x03;
    d[0x7C] = 0x00;
    if (!hs.connected) d[1] = 0;
    ee_write_block(p.pad_area + (p.frame & 1) * 128, d, 128);

    read_actuator_dma(port, slot);
}

// Actuator payload from SDK 2.8 DMA or the PS2SDK SET_ACTDIR RPC:
// one byte per actuator slot, routed by the alignment
// from scePadSetActAlign (0 = small motor, on/off; 1 = large motor, 0-255).
void set_actuators(int port, int slot, const uint8_t *data) {
    Port &p = g_ports[port][slot];
    uint8_t small = 0, large = 0;
    for (int i = 0; i < 6; i++) {
        if (p.act_align[i] == 0) small = data[i];
        else if (p.act_align[i] == 1) large = data[i];
    }
    const bool scripted_tap = pad_script_spec(2) || pad_script_spec(3) || pad_script_spec(4);
    int host_port = -1;
    if (iop_port_has_multitap(0) && !scripted_tap) {
        if (port == 0 && slot >= 0 && slot < 4) host_port = slot;
    } else if (slot == 0) {
        host_port = port;
    }
    if (host_port < 0) return;
    LOG(LOG_PAD, "pad %d vibration small %d large %d", host_port, small, large);
    platform_set_vibration(host_port, small ? 1 : 0, large);
}

}  // namespace

// Called every vblank.
void iop_pad_vblank() {
    for (int i = 0; i < 2; i++)
        for (int s = 0; s < 4; s++)
            if (g_ports[i][s].open && g_ports[i][s].pad_area) write_pad_data(i, s);
}

void iop_pad_init() {
    auto handler = [](const RpcCall &c, uint8_t *buf) -> uint32_t {
        uint32_t cmd = rd32(buf);
        int port = (int)(rd32(buf + 4) & 1);
        int slot = (int)(rd32(buf + 8) & 3);
        uint32_t result = 1;
        uint32_t result_off = 0xC;  // where the game's libpad reads this command's result
        switch (cmd) {
        case 0x01: {  // OPEN(port, slot, padArea)
            Port &p = g_ports[port][slot];
            p.open = true;
            p.pad_area = rd32(buf + 0x10);
            if (!p.iop_buf) p.iop_buf = iop_alloc(64);
            memset(g_iop_ram + p.iop_buf, 0, 64);
            p.actuator_frame = 0;
            p.req_state = PAD_RSTAT_COMPLETE;
            LOG(LOG_PAD, "pad open port %d slot %d area %08x", port, rd32(buf + 8), p.pad_area);
            wr32(buf + 0x14, p.iop_buf);
            write_pad_data(port, slot);
            break;
        }
        case 0x06: {  // SET_MMODE(port, slot, mode, lock)
            result_off = 0x14;  // read at 0039062C
            Port &p = g_ports[port][slot];
            p.analog = rd32(buf + 0xC) != 0;
            p.lock = (uint8_t)rd32(buf + 0x10);
            p.req_state = PAD_RSTAT_COMPLETE;
            LOG(LOG_PAD, "pad port %d slot %d main mode %s lock %d", port, slot, p.analog ? "analog" : "digital", p.lock);
            break;
        }
        case 0x07:  // PS2SDK SET_ACTDIR(port, slot, data[6]): vibration
            result_off = 0x14;
            set_actuators(port, slot, buf + 0xC);
            g_ports[port][slot].req_state = PAD_RSTAT_COMPLETE;
            break;
        case 0x08: {  // SET_ACTALIGN(port, slot, align[6])
            result_off = 0x14;  // read at 003907C8
            Port &p = g_ports[port][slot];
            memcpy(p.act_align, buf + 0xC, 6);
            p.req_state = PAD_RSTAT_COMPLETE;
            break;
        }
        case 0x09:  // GET_BTNMASK
            result = 0x3FFFF;
            break;
        case 0x0A: {  // SET_BTNINFO: enables pressure sensitive buttons
            result_off = 0x10;  // read at 00390930
            Port &p = g_ports[port][slot];
            p.pressure = rd32(buf + 0xC) != 0;
            p.req_state = PAD_RSTAT_COMPLETE;
            LOG(LOG_PAD, "pad port %d slot %d pressure mode %d", port, slot, p.pressure);
            break;
        }
        case 0x0B:  // SET_VREF
            result_off = 0x1C;  // read at 00390B0C
            break;
        case 0x0C:  // GET_PORTMAX
            result = 2;
            break;
        case 0x0D:  // GET_SLOTMAX
            result = iop_port_has_multitap(port) ? 4 : 1;
            break;
        case 0x0E:  // CLOSE
            g_ports[port][slot].open = false;
            if (slot == 0) platform_set_vibration(port, 0, 0);
            break;
        case 0x0F:  // END
        case 0x10:  // INIT
            break;
        case 0x12:  // GET_MODVER: libpad 4.x
            result = 0x400;
            break;
        default:
            LOG(LOG_PAD, "padman command %x", cmd);
        }
        (void)c;
        wr32(buf + result_off, result);
        return 128;
    };
    iop_register_server(0x80000100, "padman", handler);
    iop_register_server(0x80000101, "padman_ext", handler);
}
