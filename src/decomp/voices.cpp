// Speech as sound: the queue, the mixer and the snippets in memory.
// Limits: 2,048 snippets (8 KB table); a full table prints "Out of sounds!".
// Memory it takes, bytes: "Voicemixer" 12, "Voicesnd" 76, "snd_table" 8192.
// State: 0x3D22B0, 0x496734, 0x496738, 0x3D22D0, 0x3D22A0, 0x496728, 0x3D22D4, 0x3D7268, 0x3D6048, 0x3D60F8.
// Called by: announcer, announcer_facts, sound, announcer_accidents.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/announcer.h"
#include "layout/sound.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012ED48(void), f_0012ED60(void);
void f_00179888(void), f_001BBEE8(void), f_0023B9B8(void), f_0023BC78(void), f_0023BFD0(void), f_0023C0C0(void), f_0023C228(void);
void f_0023C3D0(void), f_0023D7B0(void), f_0023D920(void), f_0023DC70(void), f_0023DD98(void), f_002663C0(void), f_002676B0(void);
void f_002679C0(void), f_00269440(void), f_00269448(void), f_002A0F40(void), f_002A0F88(void), f_002A0FB0(void), f_002A1108(void);
void f_00331DF0(void), f_00331E48(void), f_00337718(void), f_0033AC38(void), f_0033AC78(void), f_0033ACB8(void), f_0033B2E0(void);
void f_0033BA58(void), f_0033BB08(void), f_0033BB18(void), f_0033BB20(void), f_0033BB28(void), f_0033BB30(void), f_0033BB38(void);
void f_0033BB60(void), f_0033BB80(void), f_0033BB88(void), f_0033BBC0(void), f_0033BC08(void), f_0033BC58(void), f_0033BCC0(void);
void f_0033BD78(void), f_0033BD98(void), f_0033BDF0(void), f_0033BE70(void), f_003A3BC8(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// VoiceMixerAdd
static void decomp_0023D1C0(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x23D1D8, 0xC, 0x40A870 /* "Voicemixer" */);
    int32_t v10 = call(f_0023D920, 0x23D1E0, v6);
    return tail(frame, f_0023B9B8, v10, 0);
}
DECOMP_PORT(0023D1C0, kDiffNoResult)

// VoiceMixerFreeAll
static void decomp_0023D1F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v6 = 0;
    int32_t v11 = i32(self + 4);
    for (;;) {
        int32_t v12 = v6 * 4;
        int32_t v14 = i32(v12 + v11);
        int32_t v15 = v6 + 1;
        if (v14 != 0) {
            v15 = v6 + 1;
            if (call_at(i32(i32(v14) + 0x20), 0x23D244, v14) != 3) {
                int32_t v24 = i32(v12 + i32(self + 4));
                call_at(i32(i32(v24) + 0x1C), 0x23D268, v24);
                v15 = v6 + 1;
            }
        }
        int32_t v32 = v15 * 4;
        int32_t v34 = i32(v32 + i32(self + 4));
        int32_t v35 = v6 + 2;
        if (v34 != 0) {
            v35 = v6 + 2;
            if (call_at(i32(i32(v34) + 0x20), 0x23D294, v34) != 3) {
                int32_t v44 = i32(v32 + i32(self + 4));
                call_at(i32(i32(v44) + 0x1C), 0x23D2B8, v44);
                v35 = v6 + 2;
            }
        }
        int32_t v52 = v35 * 4;
        int32_t v54 = i32(v52 + i32(self + 4));
        int32_t v55 = v6 + 3;
        if (v54 != 0) {
            v55 = v6 + 3;
            if (call_at(i32(i32(v54) + 0x20), 0x23D2E4, v54) != 3) {
                int32_t v64 = i32(v52 + i32(self + 4));
                call_at(i32(i32(v64) + 0x1C), 0x23D308, v64);
                v55 = v6 + 3;
            }
        }
        int32_t v72 = v55 * 4;
        int32_t v74 = i32(v72 + i32(self + 4));
        v6 += 4;
        if (v74 != 0 && call_at(i32(i32(v74) + 0x20), 0x23D334, v74) != 3) {
            int32_t v83 = i32(v72 + i32(self + 4));
            call_at(i32(i32(v83) + 0x1C), 0x23D358, v83);
        }
        if (v6 >= 0x800) return tail(frame, f_0033B2E0);
        v11 = i32(self + 4);
    }
}
DECOMP_PORT(0023D1F8, 0)

// VoiceMixerHasFile
static void decomp_0023D380(void) {
    const int32_t b = arg(1);
    return tail(f_0033AC38, b);
}
DECOMP_PORT(0023D380, 0)

// VoiceMixerLoadFile
static void decomp_0023D388(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0033BE70, b, c);
}
DECOMP_PORT(0023D388, 0)

// VoiceMixerUnloadFile
static void decomp_0023D398(void) {
    const int32_t b = arg(1);
    return tail(f_0033AC78, b);
}
DECOMP_PORT(0023D398, 0)

// VoiceMixerFreeMemory
static void decomp_0023D3A0(void) {
    return tail(f_0033BDF0);
}
DECOMP_PORT(0023D3A0, 0)

// VoiceMixerUpdate
static void decomp_0023D3A8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v29;
    int32_t v32;
    int32_t v35;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v53;
    int32_t v58;
    int32_t v59;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v86;
    int32_t v91;
    int32_t v92;
    voice_sound::speech_volume() = call_f(f_0023C0C0, 0x23D3D8);
    f32(0x3D22A4) = call_f(f_0023BC78, 0x23D3E4);
    i32(0x496728) = i32(0x496728) + 1;
    v24 = call(f_00337718, 0x23D400);
    v29 = v24 - i32(self + 8);
    i32(0x496734) = v29;
    if ((uint32_t)v29 >= (uint32_t)0xC9) i32(0x496734) = 0xC8;
    i32(self + 8) = v24;
    v32 = 0;
    v35 = i32(self + 4);
    for (;;) {
        v38 = i32(v32 * 4 + v35);
        v39 = v32 + 1;
        if (v38 != 0) {
            v40 = 1;
            v41 = call(f_0023BFD0, 0x23D454);
            if (v41 == 0) {
                v40 = 0;
            } else if (v41 == 2) v40 = 2;
            call(f_0033BB08, 0x23D46C, v40);
            if (i32(v38 + 8) == 0) {
                v53 = i32(v38 + 4);
            } else {
                call(f_0023DC70, 0x23D480, v38);
                v53 = i32(v38 + 4);
            }
            if (v53 != 1) {
                i32(v38 + 0x48) = 0;
            } else {
                v58 = i32(v38 + 0x30);
                v59 = i32(v38 + 0x48) + i32(0x496734);
                i32(v38 + 0x3C) = i32(v38 + 0x3C) + 1;
                i32(v38 + 0x48) = v59;
                if (v58 == 0) {
                    v39 = v32 + 1;
                    if ((uint32_t)i32(v38 + 0x44) >= (uint32_t)v59) goto L23D4DC;
                    call_at(i32(i32(v38) + 0x1C), 0x23D4D0, v38, v58);
                    v39 = v32 + 1;
                    goto L23D4DC;
                }
            }
            v39 = v32 + 1;
L23D4DC:
            v35 = i32(self + 4);
        }
        v72 = i32(v39 * 4 + v35);
        if (v72 == 0) {
            v32 += 2;
        } else {
            v73 = 1;
            v74 = call(f_0023BFD0, 0x23D4FC);
            if (v74 == 0) {
                v73 = 0;
            } else if (v74 == 2) v73 = 2;
            call(f_0033BB08, 0x23D514, v73);
            if (i32(v72 + 8) == 0) {
                v86 = i32(v72 + 4);
            } else {
                call(f_0023DC70, 0x23D528, v72);
                v86 = i32(v72 + 4);
            }
            if (v86 != 1) {
                i32(v72 + 0x48) = 0;
            } else {
                v91 = i32(v72 + 0x30);
                v92 = i32(v72 + 0x48) + i32(0x496734);
                i32(v72 + 0x3C) = i32(v72 + 0x3C) + 1;
                i32(v72 + 0x48) = v92;
                if (v91 == 0) {
                    if ((uint32_t)i32(v72 + 0x44) >= (uint32_t)v92) {
                        v32 += 2;
                        goto L23D584;
                    }
                    call_at(i32(i32(v72) + 0x1C), 0x23D578, v72, v91);
                    v32 += 2;
                    goto L23D584;
                }
            }
            v32 += 2;
        }
L23D584:
        if (v32 >= 0x800) return tail(frame, f_0033B2E0);
        v35 = i32(self + 4);
    }
}
DECOMP_PORT(0023D3A8, 0)

// VoiceMixerCreateSound
static void decomp_0023D5B8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v38;
    int32_t v74;
    int32_t i = 0;
    int32_t v28 = i32(self + 4);
    for (;;) {
        v38 = i * 4;
        if (i32(v28) == 0) {
            int32_t v41 = call(f_0012E870, 0x23D658, 0x4C, 0x40A930 /* "Voicesnd" */);
            i32(v41) = 0x40A950;
            i32(v41 + 0x38) = i;
            i32(v41 + 4) = 3;
            i32(v41 + 0x2C) = d;
            i32(v41 + 0x40) = 0;
            i32(v41 + 0x3C) = 0;
            i32(v41 + 8) = 0;
            i32(v41 + 0xC) = 0;
            i32(v41 + 0x30) = 0;
            i32(v41 + 0x34) = 0;
            int32_t v46 = call(f_0033ACB8, 0x23D68C, b);
            i32(v41 + 0xC) = v46;
            if (v46 != 0) {
                Num r52 = call_f(f_0033BD78, 0x23D69C, v46);
                f32(v41 + 0x40) = r52;
                i32(v41 + 0x44) = call(f_003A3BC8, 0x23D6B0, Num((r52 * 1.02f + 0.1f) * 1000.0f));
                f32(v41 + 0x1C) = 1.0f;
                i32(v41 + 0x14) = 0;
                i32(v41 + 0x10) = 0;
                f32(v41 + 0x18) = 1.0f;
                i32(v41 + 0x20) = 0;
                i32(v41 + 0x24) = 0;
                i32(v41 + 0x28) = 0;
            }
            if (call_at(i32(i32(v41) + 0xC), 0x23D6E0, v41) != 0) {
                v74 = v41;
                i32(v38 + i32(self + 4)) = v41;
                break;
            }
            call_at(i32(i32(v41) + 8), 0x23D6FC, v41, 3);
            v74 = 0;
            break;
        }
        ++i;
        v28 += 4;
        if (i >= 0x800) {
            call(f_00331E48, 0x23D730, 0x40A940 /* "Out of sounds!" */, 0x410000);
            v74 = 0;
            break;
        }
    }
    return ret(v74);
}
DECOMP_PORT(0023D5B8, 0)

// VoicesStaticInit
static void decomp_0023D770(void) {
    Frame frame(0x10);
    call(f_00119290, 0x23D784, 0x496720);
    i32(0x49671C) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0023D770, 0)

// VoicesUnusedNothing1
static void decomp_0023D7A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023D7A0, 0)

// VoiceMixerNothing
static void decomp_0023D7A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023D7A8, 0)

// VoiceMixerForget
static void decomp_0023D7B0(void) {
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v1 = i32(self + 4);
    i32(c * 4 + v1) = 0;
    return ret(v1);
}
DECOMP_PORT(0023D7B0, kDiffNoResult)

// VoiceSoundMixer_End
static void decomp_0023D7C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v9 = 0;
    call(f_00269440, 0x23D7EC);
    int32_t v13 = i32(self + 4);
    int32_t v14 = 0;
    for (;;) {
        int32_t v16 = i32(v14 + v13);
        int32_t v17 = v9 + 1;
        if (v16 != 0) {
            call(f_00331DF0, 0x23D810, 0x40A900 /* "VoiceSoundMixer::End: unfreed sound! (%x)" */, v16);
            v13 = i32(self + 4);
            v17 = v9 + 1;
        }
        int32_t v24 = i32(v17 * 4 + v13);
        int32_t v25 = v9 + 2;
        if (v24 != 0) {
            call(f_00331DF0, 0x23D834, 0x40A900 /* "VoiceSoundMixer::End: unfreed sound! (%x)" */, v24);
            v13 = i32(self + 4);
            v25 = v9 + 2;
        }
        int32_t v32 = i32(v25 * 4 + v13);
        int32_t v33 = v9 + 3;
        if (v32 != 0) {
            call(f_00331DF0, 0x23D858, 0x40A900 /* "VoiceSoundMixer::End: unfreed sound! (%x)" */, v32);
            v13 = i32(self + 4);
            v33 = v9 + 3;
        }
        int32_t v40 = i32(v33 * 4 + v13);
        if (v40 == 0) {
            v9 += 4;
        } else {
            call(f_00331DF0, 0x23D87C, 0x40A900 /* "VoiceSoundMixer::End: unfreed sound! (%x)" */, v40);
            v13 = i32(self + 4);
            v9 += 4;
        }
        v14 = v9 * 4;
        if (v9 >= 0x800) {
            if (v13 == 0) {
                i32(self + 4) = 0;
            } else {
                call(f_0012DC38, 0x23D8A0, v13);
                i32(self + 4) = 0;
            }
            i32(0x496738) = 0;
            return ret(0x490000);
        }
    }
}
DECOMP_PORT(0023D7C8, 0)

// VoiceMixerBegin
static void decomp_0023D8C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(0x496738) = self;
    int32_t v10 = call(f_0012E7D0, 0x23D8F0, 0x2000, 0x40A8F0 /* "snd_table" */);
    i32(self + 4) = v10;
    call(f_003A5FD0, 0x23D904, v10, 0, 0x2000);
    call(f_00269448, 0x23D90C);
    return ret(1);
}
DECOMP_PORT(0023D8C8, 0)

// VoiceMixerInit
static void decomp_0023D920(void) {
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    i32(self) = 0x40A9B0;
    return ret(self);
}
DECOMP_PORT(0023D920, 0)

// VoiceSoundNothing1
static void decomp_0023D938(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023D938, 0)

// VoiceSoundNothing2
static void decomp_0023D940(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023D940, 0)

// VoiceSoundLength
static void decomp_0023D948(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x40));
}
DECOMP_PORT(0023D948, kDiffFloatRet)

// VoiceSoundNo3D
static void decomp_0023D950(void) {
    return tail(f_00331DF0, 0x40A8C8 /* "SndVoice::Set3D" */);
}
DECOMP_PORT(0023D950, 0)

// VoiceSoundSetReverb
static void decomp_0023D960(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::reverb(self) = x0;
    return;
}
DECOMP_PORT(0023D960, 0)

// VoiceSoundSetBalance
static void decomp_0023D968(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::balance(self) = x0;
    return;
}
DECOMP_PORT(0023D968, 0)

// VoiceSoundSetFrontBack
static void decomp_0023D970(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::front_back(self) = x0;
    return;
}
DECOMP_PORT(0023D970, 0)

// VoiceSoundSetPriority
static void decomp_0023D978(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::priority(self) = x0;
    return;
}
DECOMP_PORT(0023D978, 0)

// VoiceSoundSetPitch
static void decomp_0023D980(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::pitch(self) = x0;
    return;
}
DECOMP_PORT(0023D980, 0)

// VoiceSoundZero
static void decomp_0023D988(void) {
    return ret(0);
}
DECOMP_PORT(0023D988, 0)

// VoiceSoundSetVolume
static void decomp_0023D990(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::volume(self) = x0;
    return;
}
DECOMP_PORT(0023D990, 0)

// VoiceSoundSetLoudest
static void decomp_0023D998(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    voice_sound::loudest(self) = x0;
    return;
}
DECOMP_PORT(0023D998, 0)

// VoiceSoundContinue
static void decomp_0023D9A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = 1;
    if (voice_sound::is_paused(self) != 0) {
        voice_sound::is_paused(self) = 0;
        if (i32(self + 4) == v8) {
            v8 = voice_sound::stream(self);
            if (v8 == 0) {
                int32_t v11 = i32(self + 0xC);
                if (v11 != 0) {
                    v8 = call(f_0033BCC0, 0x23D9E8, v11);
                    voice_sound::stream(self) = v8;
                }
                if (v8 != 0) {
                    call(f_0023DC70, 0x23D9FC, self);
                    int32_t v20 = voice_sound::stream(self);
                    if (voice_sound::loops(self) == 0) return tail(frame, f_0033BC08, v20);
                    return tail(frame, f_0033BBC0, v20);
                }
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(0023D9A0, 0)

// VoiceSoundPause
static void decomp_0023DA38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = voice_sound::is_paused(self);
    if (v6 == 0) {
        v6 = 0x490000;
        if (i32(self + 4) != 3) {
            int32_t v12 = i32(v6 + 0x672C);
            int32_t v13 = voice_sound::stream(self);
            voice_sound::is_paused(self) = 1;
            i32(v6 + 0x672C) = v12 + 1;
            if (v13 != 0) {
                v6 = call(f_0033BB88, 0x23DA88, v13);
                int32_t v18 = voice_sound::stream(self);
                if (v18 != 0) {
                    v6 = call(f_0033BC58, 0x23DA9C, v18);
                    voice_sound::stream(self) = 0;
                }
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(0023DA38, 0)

// VoiceSoundState
static void decomp_0023DAB0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    if (v1 == 1 && voice_sound::is_paused(self) != 0) return ret(2);
    return ret(v1);
}
DECOMP_PORT(0023DAB0, 0)

// VoiceSoundChangeFile
static void decomp_0023DAE0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = 0;
    int32_t v13 = call(f_0033ACB8, 0x23DB0C, b);
    if (v13 == 0) {
        call(f_00331E48, 0x23DB38, 0x40A880 /* "voicesnd: Can't rebind to %s" */, b);
    } else {
        v12 = 1;
        call(f_0033BD98, 0x23DB24, i32(self + 0xC));
        i32(self + 0xC) = v13;
    }
    return ret(v12);
}
DECOMP_PORT(0023DAE0, 0)

// VoiceSoundStop
static void decomp_0023DB58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = voice_sound::stream(self);
    if (v6 != 0) {
        call(f_0033BB88, 0x23DB7C, v6);
        int32_t v11 = voice_sound::stream(self);
        if (v11 != 0) {
            call(f_0033BC58, 0x23DB90, v11);
            voice_sound::stream(self) = 0;
        }
    }
    voice_sound::is_paused(self) = 0;
    i32(self + 4) = 3;
    return ret(3);
}
DECOMP_PORT(0023DB58, 0)

// VoiceSoundPlayLoop
static void decomp_0023DBB0(void) {
    const int32_t self = arg(0);
    voice_sound::loops(self) = 1;
    return tail(f_0023DD98, self);
}
DECOMP_PORT(0023DBB0, 0)

// VoiceSoundPlayOnce
static void decomp_0023DBC0(void) {
    const int32_t self = arg(0);
    voice_sound::loops(self) = 0;
    return tail(f_0023DD98, self);
}
DECOMP_PORT(0023DBC0, 0)

// VoiceSoundHasFile
static void decomp_0023DBD0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC) != 0);
}
DECOMP_PORT(0023DBD0, 0)

// VoiceSoundDestroy
static void decomp_0023DBE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v15;
    int32_t v19;
    int32_t v30;
    i32(self) = 0x40A950;
    v9 = voice_sound::stream(self);
    if (v9 != 0) {
        call(f_0033BB88, 0x23DC14, v9);
        v15 = voice_sound::stream(self);
        if (v15 == 0) {
            v19 = i32(self + 0xC);
            goto L23DC30;
        }
        call(f_0033BC58, 0x23DC28, v15);
        voice_sound::stream(self) = 0;
    }
    v19 = i32(self + 0xC);
L23DC30:
    if (v19 == 0) {
        v30 = self;
    } else {
        call(f_0033BD98, 0x23DC40, v19);
        call(f_0023D7B0, 0x23DC54, i32(0x496738), kKeep, i32(self + 0x38));
        v30 = self;
    }
    return tail(frame, f_0023C3D0, v30, b);
}
DECOMP_PORT(0023DBE0, 0)

// VoiceSoundLoudness
static void decomp_0023DC70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r2 = 0.0f;
    if (voice_sound::is_paused(self) == 0) {
        r2 = voice_sound::volume(self);
        if (i32(self + 0x2C) == 0) r2 *= voice_sound::speech_volume();
    }
    call(f_0033BB80, 0x23DCB0, voice_sound::stream(self), r2);
    call(f_0033BB60, 0x23DCBC, voice_sound::stream(self), Num(voice_sound::pitch(self)));
    call(f_0033BB38, 0x23DCC8, voice_sound::stream(self), Num(voice_sound::priority(self)));
    call(f_0033BB28, 0x23DCD4);
    call(f_0033BB20, 0x23DCE0);
    call(f_0033BB18, 0x23DCEC);
    return tail(frame, f_0033BB30, voice_sound::stream(self), Num(voice_sound::loudest(self)));
}
DECOMP_PORT(0023DC70, kDiffNoResult)

// VoiceMixerCaps
static void decomp_0023DD08(void) {
    i32(0x496710) = 0;
    i32(0x496718) = 0x30;
    i32(0x496714) = 0;
    return ret(0x496710);
}
DECOMP_PORT(0023DD08, 0)

// VoiceMixerGetName
static void decomp_0023DD28(void) {
    return ret(0x40A860 /* "Voice Mixer" */);
}
DECOMP_PORT(0023DD28, 0)

// VoiceMixerDestroy
static void decomp_0023DD38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0023C228, self, b);
}
DECOMP_PORT(0023DD38, 0)

// MixerSoundDestroy2
static void decomp_0023DD40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A530;
    if ((b & 1) == 0) return ret(0x40A530);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0023DD40, 0)

// VoicesUnusedZero1
static void decomp_0023DD68(void) {
    return ret(0);
}
DECOMP_PORT(0023DD68, 0)

// MixerDestroy2
static void decomp_0023DD70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x40A4F0;
    if ((b & 1) == 0) return ret(0x40A4F0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0023DD70, 0)

// VoiceSoundPlay
static void decomp_0023DD98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0xC);
    int32_t v7 = voice_sound::stream(self);
    if (v6 != 0 && v7 == 0) {
        int32_t v8 = call(f_0033BCC0, 0x23DDC4, v6);
        v7 = v8;
        voice_sound::stream(self) = v8;
    }
    if (v7 != 0) {
        i32(self + 0x48) = 0;
        call(f_0023DC70, 0x23DDE0, self);
        if (voice_sound::loops(self) == 0) {
            call(f_0033BC08, 0x23DE04, voice_sound::stream(self));
        } else {
            call(f_0033BBC0, 0x23DDF4, voice_sound::stream(self));
        }
    }
    i32(self + 0x3C) = 0;
    i32(self + 4) = 1;
    return ret(1);
}
DECOMP_PORT(0023DD98, 0)

// VoicesZeroVolume
static void decomp_0023DE20(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0023DE20, kDiffFloatRet)

// VoicesUnusedNothing2
static void decomp_0023DE30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE30, 0)

// VoicesUnusedNothing3
static void decomp_0023DE38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE38, 0)

// VoicesUnusedNothing4
static void decomp_0023DE40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE40, 0)

// VoicesUnusedZero2
static void decomp_0023DE48(void) {
    return ret(0);
}
DECOMP_PORT(0023DE48, 0)

// VoicesUnusedNothing5
static void decomp_0023DE50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE50, 0)

// VoicesUnusedNothing6
static void decomp_0023DE58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE58, 0)

// VoicesUnusedNothing7
static void decomp_0023DE60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE60, 0)

// VoicesUnusedNothing8
static void decomp_0023DE68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE68, 0)

// VoicesUnusedNothing9
static void decomp_0023DE70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE70, 0)

// VoicesUnusedNothing10
static void decomp_0023DE78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0023DE78, 0)

// SoundDashDraw
static void decomp_0023DE80(void) {
    Frame frame(0x1B0);
    int32_t v8 = 0;
    call(f_002A1108, 0x23DEC0);
    call(f_002A0F88, 0x23DEDC, 0xC, 0xC, 0x40AA90 /* "SOUND DASH" */, (int32_t)0xFF2D2DC8u);
    call(f_002A0FB0, 0x23DEF4, 7, 7, 0xC8, 0x2A0, (int32_t)0x8C000000u);
    for (;;) {
        call(f_0033BA58, 0x23DF00, kKeep, frame.sp);
        int32_t v41 = v8 + 1;
        int32_t v42 = quotient(v8, 0x18);
        int32_t v43 = modulo(v8, 0x18);
        int32_t v48 = v8 + 2;
        int32_t v49 = v8 + 3;
        int32_t v50 = v8 + 4;
        int32_t v51 = v8 + 5;
        v8 += 6;
        call(f_002A0F88, 0x23DF44, v42 != 0 ? 0x78 : 0x14, v43 * 0xE + 0x1A, frame.sp, -256);
        call(f_0033BA58, 0x23DF50, kKeep, frame.sp);
        call(f_002A0F88, 0x23DF7C, quotient(v41, 0x18) != 0 ? 0x78 : 0x14, modulo(v41, 0x18) * 0xE + 0x1A, frame.sp, -256);
        call(f_0033BA58, 0x23DF88, kKeep, frame.sp);
        call(f_002A0F88, 0x23DFB4, quotient(v48, 0x18) != 0 ? 0x78 : 0x14, modulo(v48, 0x18) * 0xE + 0x1A, frame.sp, -256);
        call(f_0033BA58, 0x23DFC0, kKeep, frame.sp);
        call(f_002A0F88, 0x23DFEC, quotient(v49, 0x18) != 0 ? 0x78 : 0x14, modulo(v49, 0x18) * 0xE + 0x1A, frame.sp, -256);
        call(f_0033BA58, 0x23DFF8, kKeep, frame.sp);
        call(f_002A0F88, 0x23E024, quotient(v50, 0x18) != 0 ? 0x78 : 0x14, modulo(v50, 0x18) * 0xE + 0x1A, frame.sp, -256);
        call(f_0033BA58, 0x23E030, kKeep, frame.sp);
        call(f_002A0F88, 0x23E05C, quotient(v51, 0x18) != 0 ? 0x78 : 0x14, modulo(v51, 0x18) * 0xE + 0x1A, frame.sp, -256);
        if (v8 >= 0x30) return ret(call(f_002A0F40, 0x23E070));
    }
}
DECOMP_PORT(0023DE80, 0)

// VoicesStaticInit2
static void decomp_0023E0A0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x23E0B4, 0x496748);
    i32(0x496740) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0023E0A0, 0)

// AnnouncerZero
static void decomp_0023E0D0(void) {
    return ret(0);
}
DECOMP_PORT(0023E0D0, 0)

// AnnouncerSayPieces
static void decomp_0023E0D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v34;
    int32_t v36;
    int32_t v37;
    Num r40;
    int32_t v42;
    int32_t i;
    int32_t v13;
    int32_t v15;
    Num r47;
    Num r48;
    int32_t v54;
    int32_t v23;
    int32_t v58;
    i = 0;
    if (i32(self) != 0x1452) {
        v13 = self;
        for (;;) {
            v15 = call(f_002676B0, 0x23E118, i32(v13));
            if (v15 == 0x1454) break;
            v23 = i32(0x3D2420);
            if (call(f_002679C0, 0x23E134, v15) == 0) {
                v34 = v15 * 4;
                v36 = i32(v23 + v34 + 4);
                v37 = 0xFF;
                if (v36 != 0) v37 = u8(v36 + 1);
                r40 = f32(v23 + v34 + 0x51AC);
                v42 = 0;
                if (!(r40 < 0.0f)) {
                    if (v37 == 0xFF) goto L23E1CC;
                    r47 = to_float(v37);
                    r48 = announcer::race_time();
                    if (r40 + (r47 + r47) < r48) {
                        v42 = 1;
                        goto L23E1CC;
                    }
                    v33 = v42;
                    if (!(r48 < r40)) goto L23E1D0;
                }
                v42 = 1;
L23E1CC:
                v33 = v42;
            } else {
                v33 = call(f_002663C0, 0x23E148, v23, v15, 0) != 0;
            }
L23E1D0:
            ++i;
            if (v33 == 0) break;
            v54 = i * 4;
            if (i >= 8) goto L23E204;
            v13 = v54 + self;
            if (i32(v13) == 0x1452) goto L23E204;
        }
        v58 = 0;
        return ret(v58);
    }
L23E204:
    v58 = 1;
    return ret(v58);
}
DECOMP_PORT(0023E0D8, 0)

// AnnouncerStartNodeOfEve
static void decomp_0023E228(void) {
    const int32_t self = arg(0);
    int32_t v0;
    int32_t v16;
    int32_t v17;
    int32_t v4;
    int32_t v5;
    int32_t v7;
    v0 = 0;
    v4 = announcer::race_type();
    v5 = 0x3D22E0;
    for (;;) {
        v7 = v0 * 8;
        if (i32(v5) == v4) break;
        v7 = v0 * 8 + 8;
        if (i32(v5 + 8) == v4) break;
        v0 += 2;
        v5 += 0x10;
        if ((uint32_t)v0 >= (uint32_t)0x26) goto L23E278;
    }
    v16 = (i32(v7 + 0x3D22E4) & 0x20) != 0;
    if (v16 != 0) return ret(v16);
L23E278:
    v17 = i32(0x3C4190);
    if ((v17 & 1) == 0) {
        v16 = 0x3D0000;
    } else {
        v16 = 0x3D0000;
        if ((v17 & 0x200) != 0) return ret(v16);
    }
    if (i32(v16 + 0x22B4) != 0) return tail(f_0012ED48, self, 0);
    return ret(v16);
}
DECOMP_PORT(0023E228, kDiffNoResult)

// AnnouncerStopSentence
static void decomp_0023E2C8(void) {
    announcer::node() = -1;
    announcer::last_event_time() = -999.0f;
    i32(0x3D22D0) = 0;
    return tail(f_0012ED60, 0);
}
DECOMP_PORT(0023E2C8, 0)

// AnnouncerUpdate
static void decomp_0023E2F8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t driver2;
    int32_t v138;
    int32_t v142;
    int32_t v87;
    int32_t driver3;
    int32_t v89;
    int32_t v28;
    int32_t v171;
    int32_t v159;
    int32_t v96;
    int32_t v97;
    int32_t driver4;
    int32_t v101;
    Num r38;
    uint64_t v103;
    uint64_t v104;
    uint64_t v105;
    uint64_t v107;
    uint64_t v108;
    uint64_t v109;
    uint64_t v111;
    uint64_t v112;
    int32_t driver;
    int32_t v52;
    int32_t v122;
    int32_t v126;
    v28 = call(f_00179888, 0x23E348);
    if (v28 == 0) {
        v28 = 0x3D0000;
        if (announcer::is_on() != 0) {
            v28 = announcer::is_silenced();
            if (v28 != 0) {
                v28 = 0x4A0000;
                if (i32(0x3D22D0) == 0) goto L23E384;
            }
            if (c == 0) return ret(v28);
            v28 = 0x4A0000;
L23E384:
            r38 = f32(v28 + 0xCCC);
            i32(0x3D22D0) = b;
            announcer::last_event_time() = r38;
            if (b != 0) announcer::is_silenced() = 0;
            call(f_003A5FD0, 0x23E3B0, 0x3D6048, 0, 0xDC);
            v28 = 0x410000;
            if ((uint32_t)self < (uint32_t)0x10) {
                v28 -= 0x5240;
                if (self == 0) {
                    u64(0x3D6048) = u64(0x3D7270);
                    u64(0x3D6050) = u64(0x3D7278);
                    u64(0x3D6058) = u64(0x3D7280);
                    announcer::node() = 0;
                    driver3 = call(f_001BBEE8, 0x23E428, announcer_facts::car());
                    v159 = call_at(i32(i32(driver3) + 0x18), 0x23E43C, driver3);
                    f32(0x3D6060) = f32(v159 + 0x44);
                    driver4 = call(f_001BBEE8, 0x23E44C, announcer_facts::other_car());
                    v171 = call_at(i32(i32(driver4) + 0x18), 0x23E460, driver4);
                    f32(0x3D6064) = f32(v171 + 0x44);
                } else {
                    if (self == 1) {
                        v87 = i32(0x3D6044);
                        announcer::node() = 0xC8;
                        if (v87 != -1) {
                            v89 = v87 * 0x78 + 0x3D242C;
                        } else {
                            v89 = 0;
                        }
                        v96 = v89;
                        v97 = 0x3D6068;
                        v101 = v96 + 0x60;
                        if (((v96 | 0x3D6068) & 7) == 0) {
                            for (;;) {
                                v107 = u64(v96 + 8);
                                v108 = u64(v96 + 0x10);
                                v109 = u64(v96 + 0x18);
                                u64(v97) = u64(v96);
                                u64(v97 + 8) = v107;
                                u64(v97 + 0x10) = v108;
                                u64(v97 + 0x18) = v109;
                                v96 += 0x20;
                                v97 += 0x20;
                                if (v96 == v101) break;
                            }
                        } else {
                            for (;;) {
                                v103 = u64(v96 + 8);
                                v104 = u64(v96 + 0x10);
                                v105 = u64(v96 + 0x18);
                                u64(v97) = u64(v96);
                                u64(v97 + 8) = v103;
                                u64(v97 + 0x10) = v104;
                                u64(v97 + 0x18) = v105;
                                v96 += 0x20;
                                v97 += 0x20;
                                if (v96 == v101) break;
                            }
                        }
                        v111 = u64(v96 + 8);
                        v112 = u64(v96 + 0x10);
                        u64(v97) = u64(v96);
                        u64(v97 + 8) = v111;
                        u64(v97 + 0x10) = v112;
                        driver = call(f_001BBEE8, 0x23E594, announcer_facts::accident_car());
                        v122 = call_at(i32(i32(driver) + 0x1C), 0x23E5A8, driver);
                        v126 = i32(v122 + 0x118);
                        u64(0x3D60E0) = u64(v122 + 0x110);
                        i32(0x3D60E8) = v126;
                        v28 = 0x3D7220;
                        if (announcer_facts::accident_kind() != 0xA) goto L23E770;
                        driver2 = call(f_001BBEE8, 0x23E5D8, announcer_facts::accident_other_car());
                        v138 = call_at(i32(i32(driver2) + 0x1C), 0x23E5EC, driver2);
                        v142 = i32(v138 + 0x118);
                        u64(0x3D60EC) = u64(v138 + 0x110);
                        i32(0x3D60F4) = v142;
                        v28 = 0x3D7220;
                        goto L23E770;
                    }
                    if (self == 2) {
                        v52 = 0x384;
                    } else {
                        if (self == 4) {
                            announcer::node() = 0x19F;
                            u64(0x3D60F8) = u64(0x3D7288);
                            u64(0x3D6100) = u64(0x3D7290);
                            u64(0x3D6108) = u64(0x3D7298);
                            i32(0x3D6110) = i32(0x3D72A0);
                            goto L23E76C;
                        }
                        if (self == 5) {
                            announcer::node() = 0x1AA;
                            u64(0x3D60F8) = u64(0x3D7288);
                            u64(0x3D6100) = u64(0x3D7290);
                            u64(0x3D6108) = u64(0x3D7298);
                            i32(0x3D6110) = i32(0x3D72A0);
                            goto L23E76C;
                        }
                        if (self == 6) {
                            v52 = 0x2BC;
                        } else if (self == 7) {
                            v52 = 0x2C6;
                        } else if (self == 8) {
                            v52 = 0x2D0;
                        } else {
                            if (self == 0xA) {
                                announcer_facts::told_car() = d;
                                announcer::node() = 0x2DA;
                                goto L23E76C;
                            }
                            if (self == 0xB) {
                                announcer_facts::told_number() = e;
                                announcer::node() = 0x2F8;
                                i32(0x3D6118) = d;
                                goto L23E76C;
                            }
                            if (self == 0xC) {
                                i32(0x3D6120) = d;
                                announcer::node() = 0x302;
                                goto L23E76C;
                            }
                            if (self == 0xD) {
                                v52 = 0x30C;
                            } else if (self == 0xE) {
                                v52 = 0x320;
                            } else {
                                if (self != 0xF) return ret(v28);
                                v52 = 0x354;
                            }
                        }
                    }
                    announcer::node() = v52;
                }
L23E76C:
                v28 = 0x3D7220;
L23E770:
                announcer::event() = c;
                i32(v28 + 0x14) = h;
                i32(v28 + 4) = d;
                i32(v28 + 8) = e;
                i32(v28 + 0xC) = f;
                i32(v28 + 0x10) = g;
            }
        }
    }
    return ret(v28);
}
DECOMP_PORT(0023E2F8, 0)
