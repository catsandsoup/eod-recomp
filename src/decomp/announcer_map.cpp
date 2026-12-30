// Which speech sample belongs to which driver, car and track.
// State: 0x40F460, 0x40F458, 0x3F0FF4, 0x4A15C8, 0x4A15CC.
// Called by: announcer_facts, announcer_lines, voices, announcer_events, announcer_accidents.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012A220(void), f_0012A270(void), f_0012A560(void), f_002674A0(void), f_002DE250(void), f_002E0568(void);
void f_00331E48(void);
}

using namespace decomp_lang;

// SpeechOfDriverName
static void decomp_002674A0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t i;
    int32_t v23;
    int32_t v25;
    int32_t v27;
    uint64_t v32;
    int32_t v33;
    int32_t v37;
    int32_t v40;
    int32_t v42;
    int32_t v46;
    int32_t v56;
    v12 = b;
    i = 0;
    for (;;) {
        v23 = v12 ^ 0x3E7;
        if (i >= call(f_0012A270, 0x2674F8)) break;
        v25 = v12;
        if (i == 0x3E7) {
            v23 = v12 ^ 0x3E7;
            break;
        }
        v27 = call(f_0012A220, 0x2674E8, v25, i);
        ++i;
        v12 = v27 != 0 ? 0x3E7 : v12;
    }
    v32 = u64(0x40F460);
    u64(frame.sp) = u64(0x40F458);
    u64(frame.sp + 8) = v32;
    v33 = v23 != 0 ? v12 : -1;
    if (v33 >= 0) {
        v46 = call(f_0012A560, 0x26757C, v33);
        if (v46 == 0) {
            call(f_00331E48, 0x267598, 0x40F468 /* "Couldn't find DriverInfo for driver %d (d_num %d)" */, v33, v12);
            v56 = 0xDAD;
            return ret(v56);
        }
        v40 = i32(v46 + 0x50);
    } else if (call(f_002DE250, 0x26754C) == 0) {
        v42 = call(f_0012A560, 0x26756C, b);
        v40 = i32(v42 + 0x50);
    } else {
        v37 = call(f_002E0568, 0x26755C);
        v40 = i32(v37);
    }
    if (v40 != -1) {
        if (self != (int32_t)0x85000000u) {
            if ((uint32_t)(int32_t)0x85000000u < (uint32_t)self) {
                if (self == (int32_t)0x87000000u) {
                    v56 = v40 + 2;
                    return ret(v56);
                }
                if ((uint32_t)(int32_t)0x87000000u < (uint32_t)self) {
                    v56 = v40 + 3;
                    if (self == (int32_t)0x88000000u) return ret(v56);
                    v56 = 0xDAD;
                    if (self != (int32_t)0x89000000u) return ret(v56);
                    v56 = v40 + 4;
                    return ret(v56);
                }
                v56 = 0xDAD;
                if (self != (int32_t)0x86000000u) return ret(v56);
            } else if (self != (int32_t)0x82000000u) {
                if ((uint32_t)(int32_t)0x82000000u >= (uint32_t)self) {
                    v56 = 0xDAD;
                    if (self == (int32_t)0x81000000u) goto L267668;
                    return ret(v56);
                }
                v56 = v40;
                if (self == (int32_t)0x83000000u) return ret(v56);
                v56 = 0xDAD;
                if (self != (int32_t)0x84000000u) return ret(v56);
            }
            v56 = v40 + 1;
            return ret(v56);
        }
L267668:
        v56 = v40;
    } else {
        call(f_00331E48, 0x2675BC, 0x40F4A0 /* "Couldn't find base sample for driver number %d" */, v12);
        v56 = 0xDAD;
    }
    return ret(v56);
}
DECOMP_PORT(002674A0, 0)

// SpeechOfCode
static void decomp_002676B0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v10;
    int32_t v11;
    int32_t v39;
    int32_t v41;
    uint64_t v45;
    uint64_t v46;
    uint64_t v47;
    uint64_t v48;
    uint64_t v49;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    if (self != 0x1454) {
        v6 = self;
        if (self < 0) {
            v10 = self & (int32_t)0xFF000000u;
            v11 = self & 0xFFFFFF;
            if (v10 != (int32_t)0x86000000u) {
                if ((uint32_t)(int32_t)0x86000000u < (uint32_t)v10) {
                    if (v10 != (int32_t)0x89000000u) {
                        if ((uint32_t)(int32_t)0x89000000u < (uint32_t)v10) {
                            if (v10 == (int32_t)0x8A000000u) {
                                v52 = 0x40F540;
                                v54 = frame.sp;
                                for (;;) {
                                    v45 = u64(v52);
                                    v46 = u64(v52 + 8);
                                    v47 = u64(v52 + 0x10);
                                    v48 = u64(v52 + 0x18);
                                    u64(v54) = v45;
                                    u64(v54 + 8) = v46;
                                    u64(v54 + 0x10) = v47;
                                    u64(v54 + 0x18) = v48;
                                    v52 += 0x20;
                                    v54 += 0x20;
                                    if (v52 == 0x40F5A0) {
                                        v49 = i32(v52);
                                        i32(v54) = v49;
                                        if ((uint32_t)v11 < (uint32_t)0x1A) goto L26796C;
                                        v51 = 0x40F5A8 /* "spchmap: Can't find a place sid for place %d" */;
                                        break;
                                    }
                                }
                            } else {
                                v6 = 0x1453;
                                if (v10 != (int32_t)0x8B000000u) return ret(v6);
                                v39 = 0x40F5D8;
                                v41 = frame.sp;
                                for (;;) {
                                    v45 = u64(v39 + 8);
                                    v46 = u64(v39 + 0x10);
                                    v47 = u64(v39 + 0x18);
                                    u64(v41) = u64(v39);
                                    u64(v41 + 8) = v45;
                                    u64(v41 + 0x10) = v46;
                                    u64(v41 + 0x18) = v47;
                                    v39 += 0x20;
                                    v41 += 0x20;
                                    if (v39 == 0x40F618) {
                                        v48 = u64(v39);
                                        v49 = u64(v39 + 8);
                                        u64(v41) = v48;
                                        u64(v41 + 8) = v49;
                                        if ((uint32_t)v11 < (uint32_t)0x15) goto L26796C;
                                        v51 = 0x40F628 /* "spchmap: Can't find a laps to go sid for laps %d" */;
                                        break;
                                    }
                                }
                            }
                            call(f_00331E48, 0x267880, v51, v11, v49, v45, v46, v47, v48);
                            v6 = 0x1454;
                            return ret(v6);
L26796C:
                            v6 = i32(frame.sp + v11 * 4 - 4);
                            return ret(v6);
                        }
                        if (v10 != (int32_t)0x87000000u) {
                            v6 = 0x1453;
                            if (v10 != (int32_t)0x88000000u) return ret(v6);
                        }
                    }
                } else if (v10 != (int32_t)0x83000000u) {
                    if ((uint32_t)(int32_t)0x83000000u < (uint32_t)v10) {
                        if (v10 != (int32_t)0x84000000u) {
                            v6 = 0x1453;
                            if (v10 != (int32_t)0x85000000u) return ret(v6);
                        }
                    } else if (v10 != (int32_t)0x81000000u) {
                        v6 = 0x1453;
                        if (v10 != (int32_t)0x82000000u) return ret(v6);
                    }
                }
            }
            v6 = call(f_002674A0, 0x2677AC, v10, v11);
        }
    } else {
        v6 = 0x146E;
    }
    return ret(v6);
}
DECOMP_PORT(002676B0, 0)

// AnnouncerMapStaticInit
static void decomp_00267988(void) {
    Frame frame(0x10);
    call(f_00119290, 0x26799C, 0x4A15D0);
    Num r10 = f32(0x3F0FF4);
    f32(0x4A15C8) = r10;
    f32(0x4A15CC) = r10;
    return ret_f(r10, 0x4A0000);
}
DECOMP_PORT(00267988, kDiffFloatRet)

// SpeechCodeIsCar
static void decomp_002679C0(void) {
    const int32_t self = arg(0);
    return ret((uint32_t)(self - 0x1457) < (uint32_t)0x18);
}
DECOMP_PORT(002679C0, 0)

// SpeechCodeLapsToGo
static void decomp_002679D0(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x8B000000u);
}
DECOMP_PORT(002679D0, 0)

// SpeechCodePlace
static void decomp_002679E0(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x8A000000u);
}
DECOMP_PORT(002679E0, 0)

// SpeechCodeKind9
static void decomp_002679F0(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x89000000u);
}
DECOMP_PORT(002679F0, 0)

// SpeechCodeKind8
static void decomp_00267A00(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x88000000u);
}
DECOMP_PORT(00267A00, 0)

// SpeechCodeKind7
static void decomp_00267A10(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x87000000u);
}
DECOMP_PORT(00267A10, 0)

// SpeechCodeKind6
static void decomp_00267A20(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x86000000u);
}
DECOMP_PORT(00267A20, 0)

// SpeechCodeKind5
static void decomp_00267A30(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x85000000u);
}
DECOMP_PORT(00267A30, 0)

// SpeechCodeKind4
static void decomp_00267A40(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x84000000u);
}
DECOMP_PORT(00267A40, 0)

// SpeechCodeKind3
static void decomp_00267A50(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x83000000u);
}
DECOMP_PORT(00267A50, 0)

// SpeechCodeKind2
static void decomp_00267A60(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x82000000u);
}
DECOMP_PORT(00267A60, 0)

// SpeechCodeKind1
static void decomp_00267A70(void) {
    const int32_t self = arg(0);
    return ret(self | (int32_t)0x81000000u);
}
DECOMP_PORT(00267A70, 0)

// SpeechCodeKindOf
static void decomp_00267A80(void) {
    const int32_t self = arg(0);
    return ret(self & (int32_t)0xFF000000u);
}
DECOMP_PORT(00267A80, 0)

// SpeechCodeNumber
static void decomp_00267A90(void) {
    const int32_t self = arg(0);
    return ret(self & 0xFFFFFF);
}
DECOMP_PORT(00267A90, 0)

// SpeechOfLapsToGo
static void decomp_00267AA0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    uint64_t v12;
    uint64_t v13;
    uint64_t v14;
    int32_t v24;
    int32_t v5 = 0x40F5D8;
    int32_t v8 = frame.sp;
    for (;;) {
        v12 = u64(v5 + 8);
        v13 = u64(v5 + 0x10);
        v14 = u64(v5 + 0x18);
        u64(v8) = u64(v5);
        u64(v8 + 8) = v12;
        u64(v8 + 0x10) = v13;
        u64(v8 + 0x18) = v14;
        v5 += 0x20;
        v8 += 0x20;
        if (v5 == 0x40F618) {
            uint64_t v17 = u64(v5);
            uint64_t v18 = u64(v5 + 8);
            u64(v8) = v17;
            u64(v8 + 8) = v18;
            if ((uint32_t)self < (uint32_t)0x15) {
                v24 = i32(frame.sp + self * 4 - 4);
            } else {
                call(f_00331E48, 0x267B90, 0x40F628 /* "spchmap: Can't find a laps to go sid for laps %d" */, self, v17, v18, v12, v13, v14);
                v24 = 0x1454;
            }
            return ret(v24);
        }
    }
}
DECOMP_PORT(00267AA0, 0)

// SpeechOfPlace
static void decomp_00267BB8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    uint64_t v11;
    uint64_t v12;
    uint64_t v13;
    uint64_t v14;
    int32_t v22;
    int32_t v5 = 0x40F540;
    int32_t v8 = frame.sp;
    for (;;) {
        v11 = u64(v5);
        v12 = u64(v5 + 8);
        v13 = u64(v5 + 0x10);
        v14 = u64(v5 + 0x18);
        u64(v8) = v11;
        u64(v8 + 8) = v12;
        u64(v8 + 0x10) = v13;
        u64(v8 + 0x18) = v14;
        v5 += 0x20;
        v8 += 0x20;
        if (v5 == 0x40F5A0) {
            int32_t v16 = i32(v5);
            i32(v8) = v16;
            if ((uint32_t)self < (uint32_t)0x1A) {
                v22 = i32(frame.sp + self * 4 - 4);
            } else {
                call(f_00331E48, 0x267C90, 0x40F5A8 /* "spchmap: Can't find a place sid for place %d" */, self, v16, v11, v12, v13, v14);
                v22 = 0x1454;
            }
            return ret(v22);
        }
    }
}
DECOMP_PORT(00267BB8, 0)
