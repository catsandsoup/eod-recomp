// Names and records: which event type and which track a name stands for.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00107F60(void), f_0010A258(void), f_0010A2F8(void), f_0010B830(void), f_00125388(void), f_001255A0(void), f_00128930(void);
void f_0012DC38(void), f_00134620(void), f_00274598(void), f_002DD0E0(void), f_00331DF0(void), f_003A5FD0(void), f_003A7068(void);
void f_003A72D8(void), f_003A7648(void);
}

using namespace decomp_lang;

static void decomp_001095A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v3 = i32(self + 0x18);
    i32(frame.sp) = 0;
    int32_t i = 0;
    int32_t v5 = frame.sp;
    for (;;) {
        if (v3 == i32(v5)) {
            v7 = 0;
            break;
        }
        ++i;
        v5 += 4;
        if (i != 0) {
            v7 = 1;
            break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(001095A0, 0)

static void decomp_001095E0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t i;
    int32_t v18;
    int32_t j;
    int32_t v27;
    int32_t v31;
    call(f_00331DF0, 0x109610, 0x3EC630 /* "Don't call GetTrackEventCount, use eves or contests" */);
    i = 0;
    if (self != 0) {
        for (;;) {
            j = 0;
            if (i32(0x436CE0) <= 0) break;
            for (;;) {
                v27 = j * 0x74;
                v31 = call(f_003A72D8, 0x109668, self, v27 + 0x434838);
                v35 = i32(0x436CE0);
                if (v31 == 0) {
                    v35 = i32(0x436CE0);
                    if (i32(v27 + 0x4348A0) == i) {
                        if (v27 == (int32_t)0xFFBCB7D0u) goto L109698;
                        ++i;
                        break;
                    }
                }
                ++j;
                if (j >= v35) goto L109698;
            }
        }
L109698:
        v18 = i != 0 ? i : 1;
    } else {
        v18 = i32(0x436CE0);
    }
    return ret(v18);
}
DECOMP_PORT(001095E0, 0)

static void decomp_001096C8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t i;
    int32_t v31;
    int32_t v35;
    int32_t v39;
    int32_t v43;
    int32_t v44;
    int32_t v53;
    uint64_t v55;
    uint64_t v56;
    uint64_t v57;
    uint64_t v59;
    uint64_t v60;
    uint64_t v61;
    uint64_t v62;
    uint64_t v63;
    i = 0;
    call(f_00331DF0, 0x10970C, 0x3EC5F8 /* "Don't call GetTrackEventInfo(%s, %d): use EveGetInfo" */, b, c);
    if (i32(0x436CE0) <= 0) {
        v43 = self;
    } else {
        for (;;) {
            v31 = i * 0x74;
            v35 = call(f_003A72D8, 0x109738, b, v31 + 0x434838);
            v39 = i32(0x436CE0);
            if (v35 == 0) {
                v39 = i32(0x436CE0);
                if (i32(v31 + 0x4348A0) == c) {
                    v43 = self;
                    if (v31 == (int32_t)0xFFBCB7D0u) break;
                    v44 = v31 + 0x434830;
                    goto L109784;
                }
            }
            ++i;
            if (i >= v39) {
                v43 = self;
                break;
            }
        }
    }
    v44 = 0x436C70;
L109784:
    v53 = v44 + 0x60;
    if (((v44 | v43) & 7) == 0) {
        for (;;) {
            v59 = u64(v44 + 8);
            v60 = u64(v44 + 0x10);
            v61 = u64(v44 + 0x18);
            u64(v43) = u64(v44);
            u64(v43 + 8) = v59;
            u64(v43 + 0x10) = v60;
            u64(v43 + 0x18) = v61;
            v44 += 0x20;
            v43 += 0x20;
            if (v44 == v53) break;
        }
    } else {
        for (;;) {
            v55 = u64(v44 + 8);
            v56 = u64(v44 + 0x10);
            v57 = u64(v44 + 0x18);
            u64(v43) = u64(v44);
            u64(v43 + 8) = v55;
            u64(v43 + 0x10) = v56;
            u64(v43 + 0x18) = v57;
            v44 += 0x20;
            v43 += 0x20;
            if (v44 == v53) break;
        }
    }
    v62 = u64(v44);
    v63 = u64(v44 + 8);
    u64(v43) = v62;
    u64(v43 + 8) = v63;
    return ret(v62);
}
DECOMP_PORT(001096C8, 0)

static void decomp_00109870(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v39;
    int32_t v28;
    int32_t i = 0;
    call(f_00331DF0, 0x1098B4, 0x3EC5F8 /* "Don't call GetTrackEventInfo(%s, %d): use EveGetInfo" */, self, b);
    if (i32(0x436CE0) > 0) {
        for (;;) {
            v28 = i * 0x74;
            int32_t v32 = call(f_003A72D8, 0x1098E0, self, v28 + 0x434838);
            int32_t v36 = i32(0x436CE0);
            if (v32 == 0) {
                v36 = i32(0x436CE0);
                if (i32(v28 + 0x4348A0) == b) {
                    v39 = v28 + 0x434830;
                    if (v39 == 0) break;
                    return ret(v39);
                }
            }
            ++i;
            if (i >= v36) break;
        }
    }
    v39 = 0x436C70;
    return ret(v39);
}
DECOMP_PORT(00109870, 0)

static void decomp_00109948(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = self;
    call(f_00331DF0, 0x10996C, 0x3EC5B0 /* "Don't Call GetEventInfo (%d), use EveGetInfo or EveGetContes" */, b);
    int32_t v20 = b * 0x74 + 0x434830;
    int32_t v24 = v20 + 0x60;
    if (((v20 | v4) & 7) == 0) {
        for (;;) {
            uint64_t v30 = u64(v20 + 8);
            uint64_t v31 = u64(v20 + 0x10);
            uint64_t v32 = u64(v20 + 0x18);
            u64(v4) = u64(v20);
            u64(v4 + 8) = v30;
            u64(v4 + 0x10) = v31;
            u64(v4 + 0x18) = v32;
            v20 += 0x20;
            v4 += 0x20;
            if (v20 == v24) break;
        }
    } else {
        for (;;) {
            uint64_t v26 = u64(v20 + 8);
            uint64_t v27 = u64(v20 + 0x10);
            uint64_t v28 = u64(v20 + 0x18);
            u64(v4) = u64(v20);
            u64(v4 + 8) = v26;
            u64(v4 + 0x10) = v27;
            u64(v4 + 0x18) = v28;
            v20 += 0x20;
            v4 += 0x20;
            if (v20 == v24) break;
        }
    }
    uint64_t v33 = u64(v20);
    uint64_t v34 = u64(v20 + 8);
    u64(v4) = v33;
    u64(v4 + 8) = v34;
    return ret(v33);
}
DECOMP_PORT(00109948, 0)

static void decomp_00109A58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00331DF0, 0x109A78, 0x3EC5B0 /* "Don't Call GetEventInfo (%d), use EveGetInfo or EveGetContes" */, self);
    return ret(self * 0x74 + 0x434830);
}
DECOMP_PORT(00109A58, 0)

static void decomp_00109AA0(void) {
    Frame frame(0x10);
    call(f_00331DF0, 0x109AB4, 0x3EC580 /* "Don't call GetEventCount: use eves or contests" */);
    return ret(i32(0x436CE0));
}
DECOMP_PORT(00109AA0, 0)

static void decomp_00109AC8(void) {
    return ret(0);
}
DECOMP_PORT(00109AC8, 0)

static void decomp_00109AD0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v12;
    if (i32(0x3C39D4) == 0) {
        int32_t i = 0;
        if (i32(0x4347F4) > 0) {
            for (;;) {
                int32_t v19 = 0x3EBDC0 /* "invalid" */;
                if (i >= 0) {
                    int32_t v22 = i32(0x4347F0);
                    if (i < i32(0x4347F4)) v19 = v22 + i * 0x40;
                }
                if (call(f_003A72D8, 0x109B58, self, v19) == 0) {
                    v12 = i32(0x434820) + i * 0x40;
                    return ret(v12);
                }
                ++i;
                if (i >= i32(0x4347F4)) break;
            }
        }
        call(f_00331DF0, 0x109B84, 0x3EC558 /* "GetTrackLongName: Track %s not found" */, self);
        v12 = 0;
    } else {
        v12 = self;
    }
    return ret(v12);
}
DECOMP_PORT(00109AD0, 0)

static void decomp_00109BA8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v12;
    if (i32(0x3C39D4) == 0) {
        int32_t i = 0;
        if (i32(0x4347F4) > 0) {
            for (;;) {
                int32_t v19 = 0x3EBDC0 /* "invalid" */;
                if (i >= 0) {
                    int32_t v22 = i32(0x4347F0);
                    if (i < i32(0x4347F4)) v19 = v22 + i * 0x40;
                }
                if (call(f_003A72D8, 0x109C30, self, v19) == 0) {
                    v12 = i32(0x434810) + i * 0x40;
                    return ret(v12);
                }
                ++i;
                if (i >= i32(0x4347F4)) break;
            }
        }
        call(f_00331DF0, 0x109C5C, 0x3EC558 /* "GetTrackLongName: Track %s not found" */, self);
        v12 = 0;
    } else {
        v12 = self;
    }
    return ret(v12);
}
DECOMP_PORT(00109BA8, 0)

static void decomp_00109C80(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v12;
    if (i32(0x3C39D4) == 0) {
        int32_t i = 0;
        if (i32(0x4347F4) > 0) {
            for (;;) {
                int32_t v19 = 0x3EBDC0 /* "invalid" */;
                if (i >= 0) {
                    int32_t v22 = i32(0x4347F0);
                    if (i < i32(0x4347F4)) v19 = v22 + i * 0x40;
                }
                if (call(f_003A72D8, 0x109D08, self, v19) == 0) {
                    v12 = i32(0x434800) + i * 0x40;
                    return ret(v12);
                }
                ++i;
                if (i >= i32(0x4347F4)) break;
            }
        }
        call(f_00331DF0, 0x109D34, 0x3EC530 /* "GetFriendlyName: Track %s not found" */, self);
        v12 = 0;
    } else {
        v12 = self;
    }
    return ret(v12);
}
DECOMP_PORT(00109C80, 0)

static void decomp_00109D58(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v25;
    int32_t i = 0;
    if (i32(0x4347F4) > 0) {
        for (;;) {
            int32_t v16 = 0x3EBDC0 /* "invalid" */;
            if (i >= 0) {
                int32_t v19 = i32(0x4347F0);
                if (i < i32(0x4347F4)) v16 = v19 + i * 0x40;
            }
            if (call(f_003A72D8, 0x109DC0, self, v16) == 0) {
                v25 = i;
                return ret(v25);
            }
            ++i;
            if (i >= i32(0x4347F4)) break;
        }
    }
    v25 = -1;
    return ret(v25);
}
DECOMP_PORT(00109D58, 0)

static void decomp_00109E08(void) {
    const int32_t self = arg(0);
    if (self >= 0 && self < i32(0x4347F4)) return ret(i32(0x4347F0) + self * 0x40);
    return ret(0x3EBDC0 /* "invalid" */);
}
DECOMP_PORT(00109E08, 0)

static void decomp_00109E40(void) {
    return ret(i32(0x4347F4));
}
DECOMP_PORT(00109E40, 0)

static void decomp_00109E50(void) {
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v15;
    int32_t v18;
    int32_t v21;
    int32_t v4 = 0;
    int32_t v6 = i32(0x3ECB30) - self;
    if (v6 < 0) v6 = 0 - v6;
    int32_t v8 = 0x2710;
    if (v6 < 0x2710) v8 = v6;
    int32_t v10 = i32(0x3ECB34) - self;
    if (v10 < 0) v10 = 0 - v10;
    if (v10 >= v8) {
        v12 = i32(0x3ECB38);
    } else {
        v8 = v10;
        v4 = 1;
        v12 = i32(0x3ECB38);
    }
    int32_t v13 = v12 - self;
    if (v13 < 0) v13 = 0 - v13;
    if (v13 >= v8) {
        v15 = i32(0x3ECB3C);
    } else {
        v8 = v13;
        v4 = 2;
        v15 = i32(0x3ECB3C);
    }
    int32_t v16 = v15 - self;
    if (v16 < 0) v16 = 0 - v16;
    if (v16 >= v8) {
        v18 = i32(0x3ECB40);
    } else {
        v8 = v16;
        v4 = 3;
        v18 = i32(0x3ECB40);
    }
    int32_t v19 = v18 - self;
    if (v19 < 0) v19 = 0 - v19;
    if (v19 >= v8) {
        v21 = i32(0x3ECB44);
    } else {
        v8 = v19;
        v4 = 4;
        v21 = i32(0x3ECB44);
    }
    int32_t v22 = v21 - self;
    if (v22 < 0) v22 = 0 - v22;
    if (v22 < v8) v4 = 5;
    return ret(v4);
}
DECOMP_PORT(00109E50, 0)

static void decomp_00109F38(void) {
    const int32_t self = arg(0);
    if (i32(0x3ECB30) != self && i32(0x3ECB34) != self && i32(0x3ECB38) != self && i32(0x3ECB3C) != self && i32(0x3ECB40) != self) return ret(1);
    return ret(0);
}
DECOMP_PORT(00109F38, 0)

static void decomp_00109FC0(void) {
    const int32_t self = arg(0);
    if ((uint32_t)self >= (uint32_t)6) return ret(0x10);
    return ret(i32(self * 4 + 0x3ECB30));
}
DECOMP_PORT(00109FC0, 0)

static void decomp_00109FE8(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v22;
    int32_t v27;
    int32_t v31;
    int32_t v35;
    int32_t v97;
    int32_t v115;
    int32_t v133;
    v15 = 0;
    call(f_003A5FD0, 0x10A02C, 0x434380, 0, 0x200);
    v22 = self == 0 ? 4 : 6;
    if (v22 >= 0) {
        v27 = (v22 + 1) & 3;
        v31 = 0x3ECB30;
        if (v22 + 1 > 0) {
            if (v27 == 0) goto L10A120;
            if (v27 >= 2) {
                v35 = i32(0x3ECB30);
                if (v27 >= 3) {
                    ++v15;
                    call(f_003A7068, 0x10A088, frame.sp, 0x3EC528 /* "%d Cars" */, v35);
                    v31 += 4;
                    call(f_00274598, 0x10A098, 0x434380, frame.sp);
                    if (v15 >= 6) return ret(0x434380);
                }
                if (v15 == 5) {
                    call(f_003A7068, 0x10A0C8, frame.sp, 0x3EC4B0 /* "Custom" */);
                } else {
                    call(f_003A7068, 0x10A0B8, frame.sp, 0x3EC528 /* "%d Cars" */, i32(v31));
                }
                call(f_00274598, 0x10A0D4, 0x434380, frame.sp);
                ++v15;
                v31 += 4;
                if (v15 >= 6) return ret(0x434380);
            }
        }
        if (v15 == 5) {
            call(f_003A7068, 0x10A108, frame.sp, 0x3EC4B0 /* "Custom" */);
        } else {
            call(f_003A7068, 0x10A0F8, frame.sp, 0x3EC528 /* "%d Cars" */, i32(v31));
        }
        call(f_00274598, 0x10A114, 0x434380, frame.sp);
        ++v15;
        v31 += 4;
L10A218:
        for (;;) {
            if (v15 < 6 && v22 >= v15) break;
            return ret(0x434380);
        }
L10A120:
        if (v15 == 5) {
            call(f_003A7068, 0x10A144, frame.sp, 0x3EC4B0 /* "Custom" */);
        } else {
            call(f_003A7068, 0x10A134, frame.sp, 0x3EC528 /* "%d Cars" */, i32(v31));
        }
        call(f_00274598, 0x10A150, 0x434380, frame.sp);
        v97 = v15 + 1;
        if (v97 < 6) {
            if (v97 == 5) {
                call(f_003A7068, 0x10A184, frame.sp, 0x3EC4B0 /* "Custom" */);
            } else {
                call(f_003A7068, 0x10A174, frame.sp, 0x3EC528 /* "%d Cars" */, i32(v31 + 4));
            }
            call(f_00274598, 0x10A190, 0x434380, frame.sp);
            v115 = v15 + 2;
            if (v115 < 6) {
                if (v115 == 5) {
                    call(f_003A7068, 0x10A1C4, frame.sp, 0x3EC4B0 /* "Custom" */);
                } else {
                    call(f_003A7068, 0x10A1B4, frame.sp, 0x3EC528 /* "%d Cars" */, i32(v31 + 8));
                }
                call(f_00274598, 0x10A1D0, 0x434380, frame.sp);
                v133 = v15 + 3;
                if (v133 < 6) {
                    if (v133 == 5) {
                        call(f_003A7068, 0x10A204, frame.sp, 0x3EC4B0 /* "Custom" */);
                    } else {
                        call(f_003A7068, 0x10A1F4, frame.sp, 0x3EC528 /* "%d Cars" */, i32(v31 + 0xC));
                    }
                    call(f_00274598, 0x10A210, 0x434380, frame.sp);
                    v15 += 4;
                    v31 += 0x10;
                    goto L10A218;
                }
            }
        }
    }
    return ret(0x434380);
}
DECOMP_PORT(00109FE8, 0)

static void decomp_0010A258(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v6 = 0x1E < self ? self : 0x21;
    if ((uint32_t)(v6 - 0x1F) >= (uint32_t)8) {
        call(f_00331DF0, 0x10A2E4, 0x3EC508 /* "Race: Unset Race type %d" */, v6);
        v16 = 0;
    } else if (v6 == 0x20) {
        v16 = 6;
    } else if (v6 == 0x21) {
        v16 = 0xA;
    } else if (v6 == 0x22) {
        v16 = 0xF;
    } else if (v6 == 0x23) {
        v16 = 0x14;
    } else if (v6 == 0x24) {
        v16 = 0x19;
    } else if (v6 == 0x25) {
        v16 = 0x32;
    } else if (v6 == 0x26) {
        v16 = 0x64;
    } else {
        v16 = 4;
    }
    return ret(v16);
}
DECOMP_PORT(0010A258, 0)

static void decomp_0010A2F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0010A258, 0x10A314, self);
    int32_t v14 = call(f_00125388, 0x10A320, b);
    int32_t v17 = i32(v14 + 0xC);
    return ret(0 >= quotient(v17 * v9 + 0x32, 0x64) ? 1 : quotient(v17 * v9 + 0x32, 0x64));
}
DECOMP_PORT(0010A2F8, 0)

static void decomp_0010A358(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    int32_t v69;
    int32_t v42;
    int32_t v19 = 0x1F;
    call(f_003A5FD0, 0x10A3AC, 0x434180, 0, 0x200);
    int32_t v26 = frame.sp + 0xF8;
    for (;;) {
        int32_t v30 = call(f_0010A2F8, 0x10A3C4, v19, self);
        uint64_t v38 = u64(0x3EBEC0);
        uint64_t v39 = u64(0x3EBEC8);
        u64(frame.sp + 0x100) = u64(0x3EBEB8);
        u64(frame.sp + 0x108) = v38;
        u64(frame.sp + 0x110) = v39;
        u64(frame.sp + 0x118) = u64(0x3EBED0);
        if ((uint32_t)(v19 - 0x1F) >= (uint32_t)8) {
            v42 = i32(v26);
        } else {
            v42 = i32(v26 + 8);
        }
        int32_t v43 = 0x3EBAF0;
        if (v30 != 1) v43 = 0x3EC500;
        call(f_003A7068, 0x10A43C, frame.sp, 0x3EC4F0 /* "%s - %d Lap%s" */, v42, v30, v43);
        int32_t v49 = v26 + 4;
        call(f_00274598, 0x10A44C, 0x434180, frame.sp);
        int32_t v57 = call(f_0010A2F8, 0x10A458, v19 + 1, self);
        uint64_t v65 = u64(0x3EBEC0);
        uint64_t v66 = u64(0x3EBEC8);
        u64(frame.sp + 0x100) = u64(0x3EBEB8);
        u64(frame.sp + 0x108) = v65;
        u64(frame.sp + 0x110) = v66;
        u64(frame.sp + 0x118) = u64(0x3EBED0);
        if ((uint32_t)(v19 - 0x1E) >= (uint32_t)8) {
            v69 = i32(v26 + 4);
        } else {
            v69 = i32(v49 + 8);
        }
        int32_t v70 = 0x3EC500;
        if (v57 == 1) v70 = 0x3EBAF0;
        call(f_003A7068, 0x10A4D0, frame.sp, 0x3EC4F0 /* "%s - %d Lap%s" */, v69, v57, v70);
        v19 += 2;
        call(f_00274598, 0x10A4E0, 0x434180, frame.sp);
        v26 += 8;
        if (v19 >= 0x27) return ret(0x434180);
    }
}
DECOMP_PORT(0010A358, 0)

static void decomp_0010A520(void) {
    Frame frame(0x80);
    int32_t v65;
    int32_t v78;
    int32_t v91;
    int32_t v104;
    call(f_003A5FD0, 0x10A55C, 0x433F80, 0, 0x200);
    uint64_t v20 = u64(0x3EBEC0);
    uint64_t v21 = u64(0x3EBEC8);
    u64(frame.sp) = u64(0x3EBEB8);
    u64(frame.sp + 8) = v20;
    u64(frame.sp + 0x10) = v21;
    u64(frame.sp + 0x18) = u64(0x3EBED0);
    call(f_00274598, 0x10A5B4, 0x433F80, i32(frame.sp + 4));
    uint64_t v33 = u64(0x3EBEC0);
    uint64_t v34 = u64(0x3EBEC8);
    u64(frame.sp) = u64(0x3EBEB8);
    u64(frame.sp + 8) = v33;
    u64(frame.sp + 0x10) = v34;
    u64(frame.sp + 0x18) = u64(0x3EBED0);
    call(f_00274598, 0x10A614, 0x433F80, i32(frame.sp + 8));
    uint64_t v45 = u64(0x3EBEC0);
    uint64_t v46 = u64(0x3EBEC8);
    u64(frame.sp) = u64(0x3EBEB8);
    u64(frame.sp + 8) = v45;
    u64(frame.sp + 0x10) = v46;
    u64(frame.sp + 0x18) = u64(0x3EBED0);
    int32_t v52 = 0x23;
    call(f_00274598, 0x10A680, 0x433F80, i32(frame.sp + 0xC));
    int32_t v57 = frame.sp + 8;
    for (;;) {
        uint64_t v61 = u64(0x3EBEC0);
        uint64_t v62 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v61;
        u64(frame.sp + 0x10) = v62;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        if ((uint32_t)(v52 - 0x1F) >= (uint32_t)8) {
            v65 = i32(v57);
        } else {
            v65 = i32(v57 + 8);
        }
        call(f_00274598, 0x10A6F0, 0x433F80, v65);
        uint64_t v74 = u64(0x3EBEC0);
        uint64_t v75 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v74;
        u64(frame.sp + 0x10) = v75;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        int32_t v77 = v57 + 4;
        if ((uint32_t)(v52 - 0x1E) >= (uint32_t)8) {
            v78 = i32(v57 + 4);
        } else {
            v78 = i32(v77 + 8);
        }
        call(f_00274598, 0x10A758, 0x433F80, v78);
        uint64_t v87 = u64(0x3EBEC0);
        uint64_t v88 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v87;
        u64(frame.sp + 0x10) = v88;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        int32_t v90 = v57 + 8;
        if ((uint32_t)(v52 - 0x1D) >= (uint32_t)8) {
            v91 = i32(v57 + 8);
        } else {
            v91 = i32(v90 + 8);
        }
        call(f_00274598, 0x10A7C0, 0x433F80, v91);
        uint64_t v100 = u64(0x3EBEC0);
        uint64_t v101 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v100;
        u64(frame.sp + 0x10) = v101;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        int32_t v103 = v57 + 0xC;
        if ((uint32_t)(v52 - 0x1C) >= (uint32_t)8) {
            v104 = i32(v57 + 0xC);
        } else {
            v104 = i32(v103 + 8);
        }
        v52 += 4;
        call(f_00274598, 0x10A82C, 0x433F80, v104);
        v57 += 0x10;
        if (v52 >= 0x27) return ret(0x433F80);
    }
}
DECOMP_PORT(0010A520, 0)

static void decomp_0010A860(void) {
    Frame frame(0x80);
    int32_t v26;
    int32_t v39;
    int32_t v52;
    int32_t v65;
    int32_t v12 = 0x1F;
    call(f_003A5FD0, 0x10A89C, 0x433D80, 0, 0x200);
    int32_t v18 = frame.sp - 8;
    for (;;) {
        uint64_t v22 = u64(0x3EBEC0);
        uint64_t v23 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v22;
        u64(frame.sp + 0x10) = v23;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        if ((uint32_t)(v12 - 0x1F) >= (uint32_t)8) {
            v26 = i32(v18);
        } else {
            v26 = i32(v18 + 8);
        }
        call(f_00274598, 0x10A900, 0x433D80, v26);
        uint64_t v35 = u64(0x3EBEC0);
        uint64_t v36 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v35;
        u64(frame.sp + 0x10) = v36;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        int32_t v38 = v18 + 4;
        if ((uint32_t)(v12 - 0x1E) >= (uint32_t)8) {
            v39 = i32(v18 + 4);
        } else {
            v39 = i32(v38 + 8);
        }
        call(f_00274598, 0x10A968, 0x433D80, v39);
        uint64_t v48 = u64(0x3EBEC0);
        uint64_t v49 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v48;
        u64(frame.sp + 0x10) = v49;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        int32_t v51 = v18 + 8;
        if ((uint32_t)(v12 - 0x1D) >= (uint32_t)8) {
            v52 = i32(v18 + 8);
        } else {
            v52 = i32(v51 + 8);
        }
        call(f_00274598, 0x10A9D0, 0x433D80, v52);
        uint64_t v61 = u64(0x3EBEC0);
        uint64_t v62 = u64(0x3EBEC8);
        u64(frame.sp) = u64(0x3EBEB8);
        u64(frame.sp + 8) = v61;
        u64(frame.sp + 0x10) = v62;
        u64(frame.sp + 0x18) = u64(0x3EBED0);
        int32_t v64 = v18 + 0xC;
        if ((uint32_t)(v12 - 0x1C) >= (uint32_t)8) {
            v65 = i32(v18 + 0xC);
        } else {
            v65 = i32(v64 + 8);
        }
        v12 += 4;
        call(f_00274598, 0x10AA3C, 0x433D80, v65);
        v18 += 0x10;
        if (v12 >= 0x27) return ret(0x433D80);
    }
}
DECOMP_PORT(0010A860, 0)

static void decomp_0010AA70(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v7 = i32(0x3EC4A8);
    u64(frame.sp) = u64(0x3EC4A0);
    i32(frame.sp + 8) = v7;
    if ((uint32_t)self >= (uint32_t)3) {
        v10 = 0x3EBDC0 /* "invalid" */;
    } else {
        v10 = i32(frame.sp + self * 4);
    }
    return ret(v10);
}
DECOMP_PORT(0010AA70, 0)

static void decomp_0010AAC0(void) {
    Frame frame(0x70);
    call(f_003A5FD0, 0x10AAF4, 0x433B80, 0, 0x200);
    uint64_t v19 = u64(0x3EC460);
    int32_t v20 = i32(0x3EC468);
    u64(frame.sp) = u64(0x3EC458);
    u64(frame.sp + 8) = v19;
    i32(frame.sp + 0x10) = v20;
    call(f_00274598, 0x10AB30, 0x433B80, i32(frame.sp));
    uint64_t v28 = u64(0x3EC460);
    int32_t v29 = i32(0x3EC468);
    u64(frame.sp) = u64(0x3EC458);
    u64(frame.sp + 8) = v28;
    i32(frame.sp + 0x10) = v29;
    call(f_00274598, 0x10AB68, 0x433B80, i32(frame.sp + 4));
    uint64_t v37 = u64(0x3EC460);
    int32_t v38 = i32(0x3EC468);
    u64(frame.sp) = u64(0x3EC458);
    u64(frame.sp + 8) = v37;
    i32(frame.sp + 0x10) = v38;
    call(f_00274598, 0x10ABA0, 0x433B80, i32(frame.sp + 8));
    uint64_t v46 = u64(0x3EC460);
    int32_t v47 = i32(0x3EC468);
    u64(frame.sp) = u64(0x3EC458);
    u64(frame.sp + 8) = v46;
    i32(frame.sp + 0x10) = v47;
    call(f_00274598, 0x10ABD8, 0x433B80, i32(frame.sp + 0xC));
    uint64_t v55 = u64(0x3EC460);
    int32_t v56 = i32(0x3EC468);
    u64(frame.sp) = u64(0x3EC458);
    u64(frame.sp + 8) = v55;
    i32(frame.sp + 0x10) = v56;
    call(f_00274598, 0x10AC10, 0x433B80, i32(frame.sp + 0x10));
    return ret(0x433B80);
}
DECOMP_PORT(0010AAC0, 0)

static void decomp_0010AC30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v11;
    uint64_t v7 = u64(0x3EC460);
    int32_t v8 = i32(0x3EC468);
    u64(frame.sp) = u64(0x3EC458);
    u64(frame.sp + 8) = v7;
    i32(frame.sp + 0x10) = v8;
    if ((uint32_t)self >= (uint32_t)5) {
        v11 = 0x3EBDC0 /* "invalid" */;
    } else {
        v11 = i32(frame.sp + self * 4);
    }
    return ret(v11);
}
DECOMP_PORT(0010AC30, 0)

static void decomp_0010AC90(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v34;
    call(f_0010B830, 0x10ACB8, 0x434680);
    i32(frame.sp + 0x10) = i32(0x434684);
    call(f_0010B830, 0x10ACD0, 0x434670);
    i32(frame.sp + 0x14) = i32(0x434674);
    call(f_0010B830, 0x10ACE8, 0x434660);
    i32(frame.sp + 0x18) = i32(0x434664);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    if ((uint32_t)self >= (uint32_t)3) {
        v34 = 0x3EBDC0 /* "invalid" */;
    } else {
        v34 = i32(frame.sp + self * 4);
    }
    return ret(v34);
}
DECOMP_PORT(0010AC90, 0)

static void decomp_0010AD40(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v34;
    call(f_0010B830, 0x10AD68, 0x434620);
    i32(frame.sp + 0x10) = i32(0x434624);
    call(f_0010B830, 0x10AD80, 0x434610);
    i32(frame.sp + 0x14) = i32(0x434614);
    call(f_0010B830, 0x10AD98, 0x434600);
    i32(frame.sp + 0x18) = i32(0x434604);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    if ((uint32_t)self >= (uint32_t)3) {
        v34 = 0x3EBDC0 /* "invalid" */;
    } else {
        v34 = i32(frame.sp + self * 4);
    }
    return ret(v34);
}
DECOMP_PORT(0010AD40, 0)

static void decomp_0010ADF0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v49;
    call(f_0010B830, 0x10AE18, 0x4345C0);
    i32(frame.sp + 0x20) = i32(0x4345C4);
    call(f_0010B830, 0x10AE30, 0x4345B0);
    i32(frame.sp + 0x24) = i32(0x4345B4);
    call(f_0010B830, 0x10AE48, 0x4345A0);
    i32(frame.sp + 0x28) = i32(0x4345A4);
    call(f_0010B830, 0x10AE60, 0x434590);
    i32(frame.sp + 0x2C) = i32(0x434594);
    call(f_0010B830, 0x10AE78, 0x434580);
    i32(frame.sp + 0x30) = i32(0x434584);
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    i32(frame.sp + 0x10) = i32(frame.sp + 0x30);
    if ((uint32_t)self >= (uint32_t)5) {
        v49 = 0x3EBDC0 /* "invalid" */;
    } else {
        v49 = i32(frame.sp + self * 4);
    }
    return ret(v49);
}
DECOMP_PORT(0010ADF0, 0)

static void decomp_0010AEE0(void) {
    // reads register 2 on entry: v2
    return ret_f(0.5f);
}
DECOMP_PORT(0010AEE0, kDiffFloatRet | kDiffNoResult)

static void decomp_0010AEF0(void) {
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v1 = i32(0x3C3A70);
    int32_t v2 = 0x3C3A70;
    for (;;) {
        if (v1 == 0) {
            v4 = i32(0x3C3A70);
            break;
        }
        v2 += 0xC;
        if (v1 == self) {
            v4 = i32(v2);
            if (v4 != 0) break;
            v4 = i32(0x3C3A70);
            break;
        }
        v1 = i32(v2);
    }
    return ret(v4);
}
DECOMP_PORT(0010AEF0, 0)

static void decomp_0010AF28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v8 = 0x3C3A70;
    if (i32(0x3C3A70) != 0) {
        int32_t v10 = i32(v8 + 4);
        for (;;) {
            if (call(f_003A7648, 0x10AF58, v10, self) == 0) {
                v15 = i32(v8);
                return ret(v15);
            }
            v8 += 0xC;
            if (i32(v8) == 0) break;
            v10 = i32(v8 + 4);
        }
    }
    call(f_00331DF0, 0x10AF84, 0x3EC3F0 /* "race: can't get event type from %s" */, self);
    v15 = 0;
    return ret(v15);
}
DECOMP_PORT(0010AF28, 0)

// EventTypeGetDisplayName
static void decomp_0010AFA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v5 = i32(0x3C3A70);
    int32_t v7 = 0x3C3A70;
    if (v5 != 0) {
        for (;;) {
            if (v5 == self) {
                v8 = i32(v7 + 8);
                return ret(v8);
            }
            v7 += 0xC;
            int32_t v9 = i32(v7);
            v5 = v9;
            if (v9 == 0) break;
        }
    }
    call(f_00331DF0, 0x10AFE8, 0x3EC3B8 /* "race: can't find event type for 0x%x" */, self);
    v8 = 0x3EC3E8 /* "unknown" */;
    return ret(v8);
}
DECOMP_PORT_INSIDE(0010AFA0, 0)

static void decomp_0010B000(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v5 = i32(0x3C3A70);
    int32_t v7 = 0x3C3A70;
    if (v5 != 0) {
        for (;;) {
            if (v5 == self) {
                v8 = i32(v7 + 4);
                return ret(v8);
            }
            v7 += 0xC;
            int32_t v9 = i32(v7);
            v5 = v9;
            if (v9 == 0) break;
        }
    }
    call(f_00331DF0, 0x10B048, 0x3EC3B8 /* "race: can't find event type for 0x%x" */, self);
    v8 = 0x3EC3E0;
    return ret(v8);
}
DECOMP_PORT(0010B000, 0)

static void decomp_0010B060(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    uint64_t v7 = u64(0x3EBEC0);
    uint64_t v8 = u64(0x3EBEC8);
    u64(frame.sp) = u64(0x3EBEB8);
    u64(frame.sp + 8) = v7;
    u64(frame.sp + 0x10) = v8;
    u64(frame.sp + 0x18) = u64(0x3EBED0);
    int32_t v12 = self * 4 - 0x7C;
    if ((uint32_t)(self - 0x1F) >= (uint32_t)8) v12 = self * 4 - 0x84;
    return ret(i32(frame.sp + v12));
}
DECOMP_PORT(0010B060, 0)

static void decomp_0010B0D8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v25;
    int32_t v32;
    int32_t v41;
    int32_t v43;
    int32_t v52;
    int32_t v54;
    int32_t v64;
    int32_t v66;
    int32_t v75;
    int32_t v77;
    int32_t v86;
    int32_t v88;
    int32_t v97;
    v17 = 0;
    call(f_003A5FD0, 0x10B128, 0x433980, 0, 0x200);
    v25 = self == 0 ? 3 : 2;
    if (v25 != 0) {
        v32 = v25 & 3;
        if (v25 > 0) {
            if (v32 == 0) goto L10B238;
            if (v32 >= 2) {
                if (v32 >= 3) {
                    call(f_00274598, 0x10B174, 0x433980, 0x3EBDF8 /* "No Flags" */);
                    ++v17;
                }
                v41 = v17 < 2;
                if (v17 == 1) {
                    v43 = 0x3EBE08 /* "Black Flags" */;
                } else {
                    if (v41 == 0) {
                        if (v17 == 2) {
                            v43 = 0x3EBE18 /* "All Flags" */;
                            goto L10B1CC;
                        }
                    } else if (v17 == 0) {
                        v43 = 0x3EBDF8 /* "No Flags" */;
                        goto L10B1CC;
                    }
                    call(f_00331DF0, 0x10B1C8, 0x3EBE28 /* "Unknown rules: %d" */, v17);
                    v43 = 0;
                }
L10B1CC:
                ++v17;
                call(f_00274598, 0x10B1D8, 0x433980, v43);
            }
        }
        v52 = v17 < 2;
        if (v17 == 1) {
            v54 = 0x3EBE08 /* "Black Flags" */;
        } else {
            if (v52 == 0) {
                if (v17 == 2) {
                    v54 = 0x3EBE18 /* "All Flags" */;
                    goto L10B22C;
                }
            } else if (v17 == 0) {
                v54 = 0x3EBDF8 /* "No Flags" */;
                goto L10B22C;
            }
            call(f_00331DF0, 0x10B228, 0x3EBE28 /* "Unknown rules: %d" */, v17);
            v54 = 0;
        }
L10B22C:
        ++v17;
L10B384:
        for (;;) {
            call(f_00274598, 0x10B38C, 0x433980, v54);
            if (v17 < v25) break;
            return ret(0x433980);
        }
L10B238:
        v64 = v17 < 2;
        if (v17 == 1) {
            v66 = 0x3EBE08 /* "Black Flags" */;
        } else {
            if (v64 == 0) {
                if (v17 == 2) {
                    v66 = 0x3EBE18 /* "All Flags" */;
                    goto L10B28C;
                }
            } else if (v17 == 0) {
                v66 = 0x3EBDF8 /* "No Flags" */;
                goto L10B28C;
            }
            call(f_00331DF0, 0x10B288, 0x3EBE28 /* "Unknown rules: %d" */, v17);
            v66 = 0;
        }
L10B28C:
        call(f_00274598, 0x10B294, 0x433980, v66);
        v75 = v17 + 1;
        if (v75 == 1) {
            v77 = 0x3EBE08 /* "Black Flags" */;
        } else {
            if (v75 >= 2) {
                if (v75 == 2) {
                    v77 = 0x3EBE18 /* "All Flags" */;
                    goto L10B2DC;
                }
            } else if (v75 == 0) {
                v77 = 0x3EBDF8 /* "No Flags" */;
                goto L10B2DC;
            }
            call(f_00331DF0, 0x10B2D8, 0x3EBE28 /* "Unknown rules: %d" */, v75);
            v77 = 0;
        }
L10B2DC:
        call(f_00274598, 0x10B2E4, 0x433980, v77);
        v86 = v17 + 2;
        if (v86 == 1) {
            v88 = 0x3EBE08 /* "Black Flags" */;
        } else {
            if (v86 >= 2) {
                if (v86 == 2) {
                    v88 = 0x3EBE18 /* "All Flags" */;
                    goto L10B32C;
                }
            } else if (v86 == 0) {
                v88 = 0x3EBDF8 /* "No Flags" */;
                goto L10B32C;
            }
            call(f_00331DF0, 0x10B328, 0x3EBE28 /* "Unknown rules: %d" */, v86);
            v88 = 0;
        }
L10B32C:
        call(f_00274598, 0x10B334, 0x433980, v88);
        v97 = v17 + 3;
        if (v97 == 1) {
            v54 = 0x3EBE08 /* "Black Flags" */;
        } else {
            if (v97 >= 2) {
                if (v97 == 2) {
                    v54 = 0x3EBE18 /* "All Flags" */;
                    goto L10B37C;
                }
            } else if (v97 == 0) {
                v54 = 0x3EBDF8 /* "No Flags" */;
                goto L10B37C;
            }
            call(f_00331DF0, 0x10B378, 0x3EBE28 /* "Unknown rules: %d" */, v97);
            v54 = 0;
        }
L10B37C:
        v17 += 4;
        goto L10B384;
    }
    return ret(0x433980);
}
DECOMP_PORT(0010B0D8, 0)

static void decomp_0010B3D0(void) {
    Frame frame(0x60);
    call(f_003A5FD0, 0x10B404, 0x433780, 0, 0x200);
    u64(frame.sp) = u64(0x3EBDF0);
    call(f_00274598, 0x10B428, 0x433780, i32(frame.sp));
    u64(frame.sp) = u64(0x3EBDF0);
    call(f_00274598, 0x10B448, 0x433780, i32(frame.sp + 4));
    return ret(0x433780);
}
DECOMP_PORT(0010B3D0, 0)

static void decomp_0010B468(void) {
    Frame frame(0x60);
    call(f_003A5FD0, 0x10B49C, 0x433580, 0, 0x200);
    int32_t v19 = i32(0x3EBDB8);
    u64(frame.sp) = u64(0x3EBDB0);
    i32(frame.sp + 8) = v19;
    call(f_00274598, 0x10B4C8, 0x433580, i32(frame.sp + 4));
    int32_t v27 = i32(0x3EBDB8);
    u64(frame.sp) = u64(0x3EBDB0);
    i32(frame.sp + 8) = v27;
    call(f_00274598, 0x10B4F0, 0x433580, i32(frame.sp + 8));
    return ret(0x433580);
}
DECOMP_PORT(0010B468, 0)

static void decomp_0010B510(void) {
    Frame frame(0x60);
    call(f_003A5FD0, 0x10B544, 0x433380, 0, 0x200);
    int32_t v19 = i32(0x3EBDB8);
    u64(frame.sp) = u64(0x3EBDB0);
    i32(frame.sp + 8) = v19;
    call(f_00274598, 0x10B570, 0x433380, i32(frame.sp));
    int32_t v27 = i32(0x3EBDB8);
    u64(frame.sp) = u64(0x3EBDB0);
    i32(frame.sp + 8) = v27;
    call(f_00274598, 0x10B598, 0x433380, i32(frame.sp + 4));
    int32_t v35 = i32(0x3EBDB8);
    u64(frame.sp) = u64(0x3EBDB0);
    i32(frame.sp + 8) = v35;
    call(f_00274598, 0x10B5C0, 0x433380, i32(frame.sp + 8));
    return ret(0x433380);
}
DECOMP_PORT(0010B510, 0)

static void decomp_0010B5E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    if (self == 1) {
        v9 = 0x3EBE08 /* "Black Flags" */;
    } else {
        if (self >= 2) {
            if (self == 2) {
                v9 = 0x3EBE18 /* "All Flags" */;
                return ret(v9);
            }
        } else if (self == 0) {
            v9 = 0x3EBDF8 /* "No Flags" */;
            return ret(v9);
        }
        call(f_00331DF0, 0x10B64C, 0x3EBE28 /* "Unknown rules: %d" */, self);
        v9 = 0;
    }
    return ret(v9);
}
DECOMP_PORT(0010B5E0, 0)

static void decomp_0010B660(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    u64(frame.sp) = u64(0x3EBDF0);
    if ((uint32_t)self >= (uint32_t)2) {
        v9 = 0x3EBDC0 /* "invalid" */;
    } else {
        v9 = i32(frame.sp + self * 4);
    }
    return ret(v9);
}
DECOMP_PORT(0010B660, 0)

static void decomp_0010B6A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v7 = i32(0x3EBDB8);
    u64(frame.sp) = u64(0x3EBDB0);
    i32(frame.sp + 8) = v7;
    if ((uint32_t)self >= (uint32_t)3) {
        v10 = 0x3EBDC0 /* "invalid" */;
    } else {
        v10 = i32(frame.sp + self * 4);
    }
    return ret(v10);
}
DECOMP_PORT(0010B6A8, 0)

static void decomp_0010B6F8(void) {
    Frame frame(0x50);
    call(f_001255A0, 0x10B71C);
    call(f_002DD0E0, 0x10B724);
    int32_t v15 = call(f_00128930, 0x10B72C);
    int32_t v18 = i32(0x434800);
    if (v18 != 0) v15 = call(f_0012DC38, 0x10B740, v18);
    i32(0x434800) = 0;
    int32_t v22 = i32(0x434810);
    i32(0x434804) = 0;
    if (v22 != 0) v15 = call(f_0012DC38, 0x10B75C, v22);
    i32(0x434810) = 0;
    int32_t v27 = i32(0x434820);
    i32(0x434814) = 0;
    if (v27 != 0) v15 = call(f_0012DC38, 0x10B77C, v27);
    i32(0x434820) = 0;
    int32_t v32 = i32(0x4347F0);
    i32(0x434824) = 0;
    if (v32 != 0) v15 = call(f_0012DC38, 0x10B79C, v32);
    i32(0x4347F0) = 0;
    i32(0x4347F4) = 0;
    return ret(v15);
}
DECOMP_PORT(0010B6F8, kDiffNoResult)

static void decomp_0010B7C0(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00107F60, 0x10B7E0, frame.sp, self);
    call(f_00107F60, 0x10B7F0, frame.sp + 0x100, b);
    return ret(call(f_003A72D8, 0x10B7FC, frame.sp, frame.sp + 0x100));
}
DECOMP_PORT(0010B7C0, 0)

static void decomp_0010B810(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_003A72D8, 0x10B820, self, b));
}
DECOMP_PORT(0010B810, 0)

static void decomp_0010B830(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == i32(0x3CD008)) return ret(0x3D0000);
    return tail(f_00134620, self);
}
DECOMP_PORT(0010B830, kDiffNoResult)
