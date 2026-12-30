// Objects an event puts on a track (obstacle.val): what they are made of, weigh, sound like and burn like.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00101450(void), f_00119290(void), f_00120C50(void), f_00120D78(void), f_00125388(void), f_0012DC30(void), f_0012E870(void);
void f_0012F470(void), f_001337F0(void), f_00134D60(void), f_00134DB0(void), f_00151700(void), f_00151768(void), f_00179AF8(void);
void f_001C0820(void), f_001C0878(void), f_001C1240(void), f_001C1B20(void), f_001C1C60(void), f_001C1F68(void), f_0020D220(void);
void f_0020D538(void), f_0020D580(void), f_0020D650(void), f_0020D658(void), f_0020D8B8(void), f_0020DE68(void), f_0020E1C0(void);
void f_0020E1D8(void), f_0020E220(void), f_002110D8(void), f_00211150(void), f_00211160(void), f_00211200(void), f_002112E8(void);
void f_00211318(void), f_002114B0(void), f_00213238(void), f_00213588(void), f_002135F0(void), f_00213640(void), f_002139C0(void);
void f_00213B98(void), f_00213D60(void), f_002140B0(void), f_00214678(void), f_002149E8(void), f_00214B68(void), f_00215780(void);
void f_002158F0(void), f_00216ED0(void), f_00216F60(void), f_00217148(void), f_00217230(void), f_00226768(void), f_00227A90(void);
void f_002283E0(void), f_0022C0F8(void), f_0022C1E8(void), f_0022C4E8(void), f_0022C840(void), f_0022C9C8(void), f_0022CC28(void);
void f_0022CCB8(void), f_0022CE00(void), f_0022D1B8(void), f_0022D2F8(void), f_0022D8C8(void), f_0022D920(void), f_0022D978(void);
void f_0022D9D0(void), f_0022DA28(void), f_0022DC80(void), f_0022DEF0(void), f_0022E980(void), f_0022E9A8(void), f_0022EA10(void);
void f_0022EA38(void), f_0022EA58(void), f_0022EB08(void), f_0022EB60(void), f_0022EC48(void), f_0022ECB8(void), f_0022ED08(void);
void f_0022ED58(void), f_0022F1B0(void), f_0022FC58(void), f_0022FC80(void), f_0022FC88(void), f_0022FC98(void), f_002302C8(void);
void f_002305E0(void), f_00230820(void), f_00230BD8(void), f_00230CD8(void), f_00230D28(void), f_00238440(void), f_002DE250(void);
void f_002E27F8(void), f_0030A5F8(void), f_0030A600(void), f_0030A9F0(void), f_0030B108(void), f_00331DF0(void), f_0034B720(void);
void f_0034B808(void), f_0034B968(void), f_0034BDA8(void), f_0034C860(void), f_0034C930(void), f_0034C9C0(void), f_0034CE78(void);
void f_0034F620(void), f_0034FA48(void), f_0034FC68(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A7648(void);
void f_003A778C(void), f_003A7C70(void), f_003A7E30(void), f_003AB680(void);
}

using namespace decomp_lang;

static void decomp_0022C0F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    Num r5;
    Num r6;
    Num r11;
    if (frame.sp != self && frame.sp != self + 0xC) {
        r5 = f32(self + 4);
        r6 = f32(self + 8);
        Num r8 = f32(self + 0xC);
        f32(frame.sp) = r5 * f32(self + 0x14) - r6 * f32(self + 0x10);
        r11 = f32(self);
        f32(frame.sp + 4) = r6 * r8 - r11 * f32(self + 0x14);
        f32(frame.sp + 8) = r11 * f32(self + 0x10) - r5 * r8;
    } else {
        Num r18 = f32(self + 0x10);
        Num r19 = f32(self + 0x14);
        r5 = f32(self + 4);
        r6 = f32(self + 8);
        Num r20 = f32(self + 0xC);
        r11 = f32(self);
        f32(frame.sp) = r5 * r19 - r6 * r18;
        f32(frame.sp + 8) = r11 * r18 - r5 * r20;
        f32(frame.sp + 4) = r6 * r20 - r11 * r19;
    }
    if (f32(frame.sp) * f32(self + 0x18) + f32(frame.sp + 4) * f32(self + 0x1C) + f32(frame.sp + 8) * f32(self + 0x20) < 0.0f) {
        f32(self) = -r11;
        f32(self + 4) = -r5;
        f32(self + 8) = -r6;
    }
    return ret(self + 0x18);
}
DECOMP_PORT(0022C0F8, 0)

static void decomp_0022C1E8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v102;
    int32_t v24 = 0;
    if (call_at(i32(i32(c) + 0xC), 0x22C22C, c, 0x4094A8 /* "unfloat_frame64" */, c) == 0) {
        if (call_at(i32(i32(c) + 0xC), 0x22C3B8, c, 0x4094B8 /* "frame64" */) != 0) {
            int32_t v129 = call_at(i32(i32(c) + 0x14), 0x22C3D0, c, 0x4094B8 /* "frame64" */);
            v24 = call(f_001337F0, 0x22C3E0, b, 0x30, v129);
        }
        if (v24 == 0) {
            call_at(i32(i32(c) + 0x34), 0x22C404, frame.sp, c, 0x409488 /* "basis_x" */);
            int32_t v149 = i32(frame.sp + 8);
            u64(b) = u64(frame.sp);
            i32(b + 8) = v149;
            call_at(i32(i32(c) + 0x34), 0x22C438, frame.sp, c, 0x409490 /* "basis_y" */);
            int32_t v161 = i32(frame.sp + 8);
            u64(b + 0xC) = u64(frame.sp);
            i32(b + 0x14) = v161;
            call_at(i32(i32(c) + 0x34), 0x22C46C, frame.sp, c, 0x409498 /* "basis_z" */);
            int32_t v173 = i32(frame.sp + 8);
            u64(b + 0x18) = u64(frame.sp);
            i32(b + 0x20) = v173;
            call_at(i32(i32(c) + 0x34), 0x22C4A0, frame.sp, c, 0x4094A0 /* "origin" */);
            int32_t v185 = i32(frame.sp + 8);
            u64(b + 0x24) = u64(frame.sp);
            i32(b + 0x2C) = v185;
        }
        v102 = call(f_0022C0F8, 0x22C4C0, b);
    } else {
        if (call_at(i32(i32(c) + 0xC), 0x22C248, c, 0x4094A8 /* "unfloat_frame64" */) != 0) {
            int32_t v38 = call_at(i32(i32(c) + 0x14), 0x22C260, c, 0x4094A8 /* "unfloat_frame64" */);
            v24 = call(f_001337F0, 0x22C270, b, 0x30, v38);
        }
        if (v24 == 0) {
            call_at(i32(i32(c) + 0x34), 0x22C294, frame.sp, c, 0x409488 /* "basis_x" */);
            int32_t v58 = i32(frame.sp + 8);
            u64(b) = u64(frame.sp);
            i32(b + 8) = v58;
            call_at(i32(i32(c) + 0x34), 0x22C2C8, frame.sp, c, 0x409490 /* "basis_y" */);
            int32_t v70 = i32(frame.sp + 8);
            u64(b + 0xC) = u64(frame.sp);
            i32(b + 0x14) = v70;
            call_at(i32(i32(c) + 0x34), 0x22C2FC, frame.sp, c, 0x409498 /* "basis_z" */);
            int32_t v82 = i32(frame.sp + 8);
            u64(b + 0x18) = u64(frame.sp);
            i32(b + 0x20) = v82;
            call_at(i32(i32(c) + 0x34), 0x22C330, frame.sp, c, 0x4094A0 /* "origin" */);
            int32_t v94 = i32(frame.sp + 8);
            u64(b + 0x24) = u64(frame.sp);
            i32(b + 0x2C) = v94;
        }
        call(f_0022C0F8, 0x22C350, b);
        Num r99 = f32(self + 0x28);
        v102 = b + 0x24;
        f32(b + 0x24) = f32(b + 0x24) + f32(b + 0xC) * r99;
        f32(v102 + 4) = f32(v102 + 4) + f32(b + 0x10) * r99;
        f32(v102 + 8) = f32(v102 + 8) + f32(b + 0x14) * r99;
    }
    i32(b + 0x34) = c;
    return ret(v102);
}
DECOMP_PORT(0022C1E8, kDiffNoResult)

static void decomp_0022C4E8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r136;
    Num r137;
    Num r138;
    Num r139;
    Num r140;
    Num r141;
    Num r142;
    Num r146;
    int32_t v19;
    Num r147;
    Num r148;
    Num r152;
    Num r153;
    Num r157;
    Num r158;
    Num r159;
    Num r160;
    Num r164;
    int32_t v39;
    Num r168;
    int32_t v181;
    int32_t v60;
    int32_t v72;
    int32_t v84;
    int32_t v96;
    Num r105;
    Num r106;
    Num r109;
    Num r115;
    Num r116;
    Num r117;
    Num r121;
    Num r122;
    Num r123;
    v19 = call_at(i32(i32(b) + 0x54), 0x22C524, b, 0x4094D0 /* "local_frame" */, c, 0x410000);
    if (v19 == 0) {
        i32(self + 4) = 0;
        f32(self + 0x20) = 1.0f;
        f32(self) = 1.0f;
        i32(self + 8) = 0;
        i32(self + 0xC) = 0;
        f32(self + 0x10) = 1.0f;
        i32(self + 0x14) = 0;
        i32(self + 0x18) = 0;
        i32(self + 0x1C) = 0;
        i32(self + 0x24) = 0;
        i32(self + 0x2C) = 0;
        i32(self + 0x28) = 0;
    } else {
        if (call_at(i32(i32(v19) + 0xC), 0x22C54C, v19, 0x4094B8 /* "frame64" */) != 0) {
            v39 = call_at(i32(i32(v19) + 0x14), 0x22C564, v19, 0x4094B8 /* "frame64" */);
            if (call(f_001337F0, 0x22C574, self, 0x30, v39) != 0) goto L22C64C;
        }
        call_at(i32(i32(v19) + 0x34), 0x22C598, frame.sp, v19, 0x409488 /* "basis_x" */);
        v60 = i32(frame.sp + 8);
        u64(self) = u64(frame.sp);
        i32(self + 8) = v60;
        call_at(i32(i32(v19) + 0x34), 0x22C5CC, frame.sp, v19, 0x409490 /* "basis_y" */);
        v72 = i32(frame.sp + 8);
        u64(self + 0xC) = u64(frame.sp);
        i32(self + 0x14) = v72;
        call_at(i32(i32(v19) + 0x34), 0x22C600, frame.sp, v19, 0x409498 /* "basis_z" */);
        v84 = i32(frame.sp + 8);
        u64(self + 0x18) = u64(frame.sp);
        i32(self + 0x20) = v84;
        call_at(i32(i32(v19) + 0x34), 0x22C634, frame.sp, v19, 0x4094A0 /* "origin" */);
        v96 = i32(frame.sp + 8);
        u64(self + 0x24) = u64(frame.sp);
        i32(self + 0x2C) = v96;
L22C64C:
        call(f_0022C0F8, 0x22C654, self);
    }
    if (c != 0) {
        r105 = f32(self + 0x24);
        r106 = f32(self + 0x28);
        r109 = f32(self + 0x2C);
        r115 = f32(c + 0x10);
        r116 = f32(c + 0x1C);
        r117 = f32(c + 4);
        r121 = f32(c + 8);
        r122 = f32(c + 0x14);
        r123 = f32(c + 0x20);
        f32(self + 0x24) = r105 * f32(c) + r106 * f32(c + 0xC) + r109 * f32(c + 0x18);
        f32(self + 0x28) = r105 * r117 + r106 * r115 + r109 * r116;
        f32(self + 0x2C) = r105 * r121 + r106 * r122 + r109 * r123;
        f32(self + 0x24) = f32(self + 0x24) + f32(c + 0x24);
        f32(self + 0x28) = f32(self + 0x28) + f32(c + 0x28);
        f32(self + 0x2C) = f32(self + 0x2C) + f32(c + 0x2C);
        r136 = f32(c + 0xC);
        r137 = f32(c + 0x18);
        r138 = f32(c);
        r139 = f32(self);
        r140 = f32(self + 4);
        r141 = f32(self + 8);
        r142 = f32(self + 0xC);
        r146 = f32(self + 0x10);
        r147 = f32(self + 0x14);
        r148 = f32(self + 0x18);
        r152 = f32(self + 0x1C);
        r153 = f32(self + 0x20);
        r157 = f32(c + 4);
        r158 = f32(c + 0x10);
        r159 = f32(c + 0x1C);
        r160 = f32(c + 8);
        r164 = f32(c + 0x14);
        r168 = f32(c + 0x20);
        f32(self) = r138 * r139 + r136 * r140 + r137 * r141;
        f32(self + 0x20) = r160 * r148 + r164 * r152 + r168 * r153;
        f32(self + 0xC) = r138 * r142 + r136 * r146 + r137 * r147;
        f32(self + 0x18) = r138 * r148 + r136 * r152 + r137 * r153;
        f32(self + 4) = r157 * r139 + r158 * r140 + r159 * r141;
        f32(self + 0x10) = r157 * r142 + r158 * r146 + r159 * r147;
        f32(self + 0x1C) = r157 * r148 + r158 * r152 + r159 * r153;
        f32(self + 8) = r160 * r139 + r164 * r140 + r168 * r141;
        f32(self + 0x14) = r160 * r142 + r164 * r146 + r168 * r147;
    }
    v181 = 0;
    if (v19 != 0 || c != 0) v181 = 1;
    return ret(v181);
}
DECOMP_PORT(0022C4E8, 0)

static void decomp_0022C840(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v54;
    int32_t i = 0;
    int32_t v15 = 0;
    int32_t v17 = self + 0x18;
    int32_t v28 = call_at(i32(i32(b) + 0x14), 0x22C8A4, b, 0x4092C8 /* "model" */);
    int32_t v31 = i32(b);
    i32(self) = v28;
    Num r39 = call_f_at(i32(v31 + 0x24), 0x22C8C0, b, 0x4094E0 /* "extend_dist" */);
    int32_t v40 = i32(b);
    f32(self + 4) = r39;
    f32(self + 8) = call_f_at(i32(v40 + 0x24), 0x22C8DC, b, 0x4094F0 /* "cutoff_dist" */);
    for (;;) {
        v54 = call_at(i32(i32(b) + 0x58), 0x22C988, b, v15);
        if (v54 == 0) {
            i32(self + 0x8C) = i;
            return ret(v54);
        }
        int32_t v73 = call_at(i32(i32(b) + 0x58), 0x22C8F8, b, v15);
        int32_t v81 = call_at(i32(i32(v73) + 8), 0x22C90C, v73);
        if (call(f_003A72D8, 0x22C918, v81, 0x409500 /* "group" */) != 0) {
            ++v15;
        } else {
            ++i;
            call_at(i32(i32(v73) + 0x34), 0x22C93C, frame.sp, v73, 0x409508 /* "normal" */);
            int32_t v99 = i32(frame.sp + 8);
            u64(v17 - 0xC) = u64(frame.sp);
            i32(v17 - 4) = v99;
            i32(v17) = call_at(i32(i32(v73) + 0x1C), 0x22C968, v73, 0x409510);
            v17 += 0x10;
            ++v15;
        }
    }
}
DECOMP_PORT(0022C840, kDiffNoResult)

static void decomp_0022C9C8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v66;
    int32_t v67;
    int32_t v14;
    int32_t v144;
    int32_t v84;
    int32_t i;
    int32_t v25;
    uint64_t v32;
    uint64_t v33;
    int32_t v96;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    Num r104;
    int32_t v106;
    int32_t v47;
    int32_t v121;
    v14 = 0;
    i = 0;
    v25 = call_at(i32(i32(self) + 0x14), 0x22CA1C, self, 0x409220 /* "type" */, c);
    v32 = u64(0x409540);
    v33 = u64(0x409548);
    u64(frame.sp) = u64(0x409538);
    u64(frame.sp + 8) = v32;
    u64(frame.sp + 0x10) = v33;
    u64(frame.sp + 0x18) = u64(0x409550);
    v39 = 0;
    for (;;) {
        v40 = frame.sp + v39;
        v41 = i32(v40);
        if (v41 == 0) {
            v47 = i32(v40 + 4);
            break;
        }
        if (call_at(v41, 0x22CA94, v25) != 0) {
            v47 = i32(v40 + 4);
            break;
        }
        ++i;
        v39 = i * 8;
        if ((uint32_t)i >= (uint32_t)4) goto L22CAAC;
    }
    v14 = call_at(v47, 0x22CAA8, self);
L22CAAC:
    if (call(f_003A72D8, 0x22CAB8, v25, 0x409518 /* "composite" */) == 0) {
        f32(v14 + 0x28) = call_f_at(i32(i32(self) + 0x28), 0x22CBC0, self, 0x4094C0 /* "drop_height" */, Num(f32(v14 + 0x28)));
    } else {
        v66 = v14 + 0x60;
        v67 = call_at(i32(i32(self) + 0x14), 0x22CAD8, self, 0x4092C8 /* "model" */);
        call(f_003A7C70, 0x22CAE8, v66, v67, 0x10);
        i8(v14 + 0x6F) = 0;
        i32(v14 + 0x5C) = call(f_0022C4E8, 0x22CAFC, v14 + 0x2C, self, b);
        if (i8(v14 + 0x60) == 0) {
            i32(v14 + 0x28) = 0;
            v96 = i32(self);
        } else {
            v84 = call(f_0034B720, 0x22CB10, v66);
            f32(v14 + 0x28) = 0.0254f - f32(v84 + 0x30);
            call(f_0034B808, 0x22CB34, v84);
            v96 = i32(self);
        }
        r104 = call_f_at(i32(v96 + 0x28), 0x22CB58, self, 0x4094C0 /* "drop_height" */, Num(f32(v14 + 0x28)));
        v106 = i32(self);
        f32(v14 + 0x28) = r104;
        if (call_at(i32(v106 + 0x54), 0x22CB78, self, 0x409558 /* "shadow" */) != 0) {
            v121 = call_at(i32(i32(self) + 0x54), 0x22CB94, self, 0x409558 /* "shadow" */);
            call(f_0022C840, 0x22CBA0, v14 + 0x74, v121);
        }
    }
    if (c != 0) {
        v144 = call_at(i32(i32(self) + 0x14), 0x22CBE0, self, 0x409458 /* "name" */);
        call(f_003A7C70, 0x22CBF0, v14, v144, 0x20);
        i8(v14 + 0x1F) = 0;
    }
    return ret(v14);
}
DECOMP_PORT(0022C9C8, 0)

static void decomp_0022CC28(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    int32_t v29;
    u64(frame.sp + 0x168) = b;
    u64(frame.sp + 0x170) = c;
    u64(frame.sp + 0x178) = d;
    u64(frame.sp + 0x180) = e;
    u64(frame.sp + 0x188) = f;
    u64(frame.sp + 0x190) = g;
    u64(frame.sp + 0x198) = h;
    call(f_003AB680, 0x22CC60, frame.sp, self, frame.sp + 0x168);
    int32_t v21 = call(f_0012E870, 0x22CC70, 8, 0x409588 /* "class_file" */);
    int32_t v26 = call(f_00134DB0, 0x22CC7C, frame.sp);
    i32(v21) = v26;
    if (v26 == 0) {
        v29 = call(f_0022ED58, 0x22CCA4, v21, 3);
    } else {
        v29 = 0x3D0000;
        int32_t v30 = i32(0x3D2190);
        i32(0x3D2190) = v21;
        i32(v21 + 4) = v30;
    }
    return ret(v29);
}
DECOMP_PORT(0022CC28, kDiffNoResult)

static void decomp_0022CCB8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v19;
    int32_t v22;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    int32_t v40;
    int32_t v45;
    int32_t v53;
    int32_t v62;
    v6 = i32(0x3D21A0);
    for (;;) {
        if (v6 == 0) {
            v22 = i32(0x3D2190);
            v24 = 0;
            if (v22 != 0) {
                v26 = 0;
                for (;;) {
                    v27 = i32(v22);
                    v24 = call_at(i32(i32(v27) + 0xC), 0x22CD48, v27, v26);
                    if (v24 == 0) {
                        v22 = i32(v22 + 4);
                    } else {
                        v40 = v24;
                        if (call_at(0x22E1F8, 0x22CD5C, v24) == 0) {
                            ++v26;
                            continue;
                        }
                        v45 = call_at(i32(i32(v24) + 0x14), 0x22CD74, v40, 0x409458 /* "name" */);
                        if (call(f_003A72D8, 0x22CD80, v45, self) != 0) {
                            ++v26;
                            continue;
                        }
                        v22 = i32(v22 + 4);
                        if (v24 != 0) goto L22CDB0;
                    }
                    v26 = 0;
                    if (v22 == 0) {
                        if (v24 == 0) break;
                        v53 = v24;
                        goto L22CDB4;
                    }
                }
            }
            call(f_00331DF0, 0x22CDB0, 0x409598 /* "Can't find "%s"" */, self);
L22CDB0:
            v53 = v24;
L22CDB4:
            v62 = call(f_0022C9C8, 0x22CDC0, v53, 0, 1);
            call(f_0022DA28, 0x22CDD0, 0x3D21A0, v62);
            v19 = v62;
            break;
        }
        if (call(f_003A72D8, 0x22CCF8, self, v6) == 0) {
            v19 = v6;
            break;
        }
        v6 = i32(v6 + 0x20);
    }
    return ret(v19);
}
DECOMP_PORT(0022CCB8, 0)

static void decomp_0022CE00(void) {
    Frame frame(0xB0);
    int32_t v21 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r49;
    Num r50;
    Num r51;
    Num r52;
    Num r53;
    Num r54;
    Num r55;
    Num r56;
    Num r57;
    if ((c & 2) != 0) {
        int32_t v18 = self;
        int32_t v19 = i32(self + 0x24) != 0;
        int32_t v20 = i32(0x496500) ^ 1;
        v21 = v19 | 2;
        int32_t v22 = v20 != 0 ? v21 : v19;
        i32(0x496500) = v20;
        if (v18 != 0) {
            i32(frame.sp + 0x34) = 0;
            for (;;) {
                i32(frame.sp + 0x30) = 0;
                int32_t v26 = v18 + 0x50;
                int32_t v27 = v18 + 0x2C;
                if (frame.sp + 0x24 != v26) {
                    r49 = f32(b);
                    r50 = f32(b + 0xC);
                    r51 = f32(b + 0x18);
                    r52 = f32(b + 4);
                    f32(frame.sp + 0x24) = f32(v18 + 0x50) * r49 + f32(v26 + 4) * r50 + f32(v26 + 8) * r51;
                    r53 = f32(b + 0x10);
                    r54 = f32(b + 0x1C);
                    r55 = f32(b + 8);
                    f32(frame.sp + 0x28) = f32(v18 + 0x50) * r52 + f32(v26 + 4) * r53 + f32(v26 + 8) * r54;
                    r56 = f32(b + 0x14);
                    r57 = f32(b + 0x20);
                    f32(frame.sp + 0x2C) = f32(v18 + 0x50) * r55 + f32(v26 + 4) * r56 + f32(v26 + 8) * r57;
                } else {
                    Num r28 = f32(v18 + 0x50);
                    Num r29 = f32(frame.sp + 0x28);
                    Num r30 = f32(frame.sp + 0x2C);
                    Num r37 = f32(b + 4);
                    Num r38 = f32(b + 0x1C);
                    Num r39 = f32(b + 0x10);
                    Num r43 = f32(b + 8);
                    Num r44 = f32(b + 0x14);
                    Num r45 = f32(b + 0x20);
                    f32(v18 + 0x50) = r28 * f32(b) + r29 * f32(b + 0xC) + r30 * f32(b + 0x18);
                    f32(frame.sp + 0x28) = r28 * r37 + r29 * r39 + r30 * r38;
                    f32(frame.sp + 0x2C) = r28 * r43 + r29 * r44 + r30 * r45;
                    r49 = f32(b);
                    r50 = f32(b + 0xC);
                    r51 = f32(b + 0x18);
                    r52 = f32(b + 4);
                    r53 = f32(b + 0x10);
                    r54 = f32(b + 0x1C);
                    r55 = f32(b + 8);
                    r56 = f32(b + 0x14);
                    r57 = f32(b + 0x20);
                }
                Num r77 = f32(b + 0x28);
                Num r78 = f32(b + 0x2C);
                f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(b + 0x24);
                f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + r77;
                f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + r78;
                if (frame.sp != v27 && frame.sp != b) {
                    f32(frame.sp) = r49 * f32(v27) + r50 * f32(v27 + 4) + r51 * f32(v27 + 8);
                    f32(frame.sp + 0xC) = r49 * f32(v27 + 0xC) + r50 * f32(v27 + 0x10) + r51 * f32(v27 + 0x14);
                    f32(frame.sp + 0x18) = r49 * f32(v27 + 0x18) + r50 * f32(v27 + 0x1C) + r51 * f32(v27 + 0x20);
                    f32(frame.sp + 4) = r52 * f32(v27) + r53 * f32(v27 + 4) + r54 * f32(v27 + 8);
                    f32(frame.sp + 0x10) = r52 * f32(v27 + 0xC) + r53 * f32(v27 + 0x10) + r54 * f32(v27 + 0x14);
                    f32(frame.sp + 0x1C) = r52 * f32(v27 + 0x18) + r53 * f32(v27 + 0x1C) + r54 * f32(v27 + 0x20);
                    f32(frame.sp + 8) = r55 * f32(v27) + r56 * f32(v27 + 4) + r57 * f32(v27 + 8);
                    f32(frame.sp + 0x14) = r55 * f32(v27 + 0xC) + r56 * f32(v27 + 0x10) + r57 * f32(v27 + 0x14);
                    f32(frame.sp + 0x20) = r55 * f32(v27 + 0x18) + r56 * f32(v27 + 0x1C) + r57 * f32(v27 + 0x20);
                } else {
                    Num r139 = f32(v27 + 4);
                    Num r140 = f32(v27 + 8);
                    Num r141 = f32(v27);
                    Num r148 = f32(v27 + 0xC);
                    Num r152 = f32(v27 + 0x10);
                    Num r153 = f32(v27 + 0x14);
                    Num r154 = f32(v27 + 0x20);
                    Num r158 = f32(v27 + 0x18);
                    Num r162 = f32(v27 + 0x1C);
                    f32(frame.sp + 0x20) = r55 * r158 + r56 * r162 + r57 * r154;
                    f32(frame.sp) = r49 * r141 + r50 * r139 + r51 * r140;
                    f32(frame.sp + 0xC) = r49 * r148 + r50 * r152 + r51 * r153;
                    f32(frame.sp + 0x18) = r49 * r158 + r50 * r162 + r51 * r154;
                    f32(frame.sp + 4) = r52 * r141 + r53 * r139 + r54 * r140;
                    f32(frame.sp + 0x10) = r52 * r148 + r53 * r152 + r54 * r153;
                    f32(frame.sp + 0x1C) = r52 * r158 + r53 * r162 + r54 * r154;
                    f32(frame.sp + 8) = r55 * r141 + r56 * r139 + r57 * r140;
                    f32(frame.sp + 0x14) = r55 * r148 + r56 * r152 + r57 * r153;
                }
                int32_t v179 = i32(i32(v18 + 0x104) + 0xC);
                i32(frame.sp + 0x34) = i32(b + 0x34);
                i32(frame.sp + 0x30) = v22;
                v21 = call_at(v179, 0x22D188, v18, frame.sp, v179);
                v18 = i32(v18 + 0x24);
                if (v18 == 0) break;
                i32(frame.sp + 0x34) = 0;
            }
        }
    }
    return ret(v21);
}
DECOMP_PORT(0022CE00, 0)

static void decomp_0022D1B8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v11 = call(f_00134DB0, 0x22D1E0, self);
    int32_t v15 = 0x410000;
    if (v11 != 0) {
        int32_t v17 = v15 - 0x6A58;
        if (call_at(i32(i32(v11) + 0x10), 0x22D204, v11, v17) != 0) {
            int32_t v28 = 0;
            int32_t v33 = call_at(i32(i32(v11) + 8), 0x22D228, v11, v17);
            call(f_0022DC80, 0x22D230);
            int32_t v40 = i32(v33);
            for (;;) {
                int32_t v45 = call_at(i32(v40 + 0x58), 0x22D2B8, v33, v28);
                if (v45 == 0) break;
                int32_t v53 = call_at(i32(i32(v45) + 8), 0x22D244, v45);
                if (call(f_003A72D8, 0x22D250, v53, 0x409560 /* "object" */) != 0) {
                    ++v28;
                } else {
                    int32_t v66 = call_at(i32(i32(v45) + 0x14), 0x22D26C, v45, 0x409568 /* "dyno" */);
                    int32_t v70 = call(f_0022CCB8, 0x22D274, v66);
                    i32(frame.sp + 0x34) = 0;
                    i32(frame.sp + 0x30) = 0;
                    call(f_0022C1E8, 0x22D290, v70, frame.sp, v45);
                    call(f_0022CE00, 0x22D2A0, v70, frame.sp, 3);
                    ++v28;
                }
                v40 = i32(v33);
            }
        }
        v15 = call(f_00134D60, 0x22D2CC, v11);
    }
    return ret(v15);
}
DECOMP_PORT(0022D1B8, kDiffNoResult)

static void decomp_0022D2F8(void) {
    Frame frame(0x130);
    call(f_00151768, 0x22D32C, frame.sp, 0x4095B0 /* "eventwob" */, 0x4095A8 /* "objects" */);
    int32_t v16 = i32(frame.sp);
    if (v16 != 0) {
        int32_t v18 = 0;
        call(f_0022DC80, 0x22D340);
        for (;;) {
            int32_t v27 = call_at(i32(i32(v16) + 0x58), 0x22D3D0, v16, v18);
            if (v27 == 0) break;
            int32_t v35 = call_at(i32(i32(v27) + 8), 0x22D354, v27);
            if (call(f_003A72D8, 0x22D364, v35, 0x409560 /* "object" */) != 0) {
                ++v18;
            } else {
                int32_t v50 = call_at(i32(i32(v27) + 0x14), 0x22D384, v27, 0x409568 /* "dyno" */);
                int32_t v54 = call(f_0022CCB8, 0x22D38C, v50);
                i32(frame.sp + 0x44) = 0;
                i32(frame.sp + 0x40) = 0;
                call(f_0022C1E8, 0x22D3A8, v54, frame.sp + 0x10, v27);
                call(f_0022CE00, 0x22D3B8, v54, frame.sp + 0x10, 3);
                ++v18;
            }
        }
    }
    call(f_0022D1B8, 0x22D3E4, 0x4095C0 /* "def_objects.val" */);
    if (call(f_002DE250, 0x22D3EC) != 0 && call(f_002E27F8, 0x22D3FC, 2) != 0) call(f_0022D1B8, 0x22D40C, 0x4095D0 /* "c_career_win.val" */);
    int32_t v89 = frame.sp;
    if (call(f_002DE250, 0x22D414) != 0) {
        int32_t v90 = call(f_00120C50, 0x22D424);
        v89 = frame.sp;
        if (v90 == call(f_00120D78, 0x22D42C) - 1) {
            int32_t v104 = call(f_00211160, 0x22D454);
            call(f_003A7068, 0x22D468, frame.sp + 0x50, 0x4095F8 /* "*%s.trk/%s" */, v104, 0x4095E8 /* "c_eve_win.va0" */);
            i32(0x3D2188) = 1;
            call(f_0022D1B8, 0x22D478, frame.sp + 0x50);
            i32(0x3D2188) = 0;
            v89 = frame.sp;
        }
    }
    return ret(call(f_00151700, 0x22D488, v89, 2));
}
DECOMP_PORT(0022D2F8, kDiffNoResult)

static void decomp_0022D4A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    i32(0x3D21A0) = 0;
    call(f_0022CC28, 0x22D4D8, 0x409608 /* "race.res/obstacle.val" */, b, c, d, e, f, g, h);
    call(f_0022CC28, 0x22D4EC, 0x409620 /* "%s.trk/obstacle.val" */, self + 0xC);
    i32(0x3D2138) = 0;
    i32(0x3D213C) = 0;
    int32_t v41 = call(f_0012E870, 0x22D510, 0x1F6C8, 0x409358 /* "SolBuilder" */);
    i32(0x3D216C) = call(f_001C1F68, 0x22D518, v41);
    int32_t v48 = call(f_00211150, 0x22D520);
    int32_t v52 = call(f_00125388, 0x22D528, i32(v48 + 0x40));
    int32_t v55 = i32(v52 + 0x20);
    int32_t v63 = call_at(i32(i32(v55) + 0x18), 0x22D548, v55, 0x409000 /* "shortcut_side" */, 0x409010 /* "right" */);
    i32(0x3D2170) = call(f_003A72D8, 0x22D558, v63, 0x409018 /* "left" */) == 0;
    i32(0x3D217C) = 0;
    i32(0x3D2178) = call(f_0022DEF0, 0x22D574, 0x408FB0 /* "anim" */);
    int32_t v82 = call(f_0022DEF0, 0x22D588, 0x408FC8 /* "sound" */);
    i32(0x3D2174) = v82;
    return ret(v82);
}
DECOMP_PORT(0022D4A8, kDiffNoResult)

static void decomp_0022D5A8(void) {
    Frame frame(0x60);
    int32_t v6 = i32(0x3D216C);
    i32(0x3D2174) = 0;
    if (v6 != 0) call(f_001C0820, 0x22D5E0, v6, 3);
    i32(0x3D216C) = 0;
    call(f_0022D9D0, 0x22D5F0, 0x3D2138);
    call(f_0022D9D0, 0x22D5FC, 0x3D213C);
    call(f_0022D978, 0x22D608, 0x3D2194);
    call(f_0022D978, 0x22D614, 0x3D2198);
    int32_t v36 = i32(0x3D21A0);
    if (v36 == 0) {
        i32(0x3D21A0) = 0;
    } else {
        int32_t v40 = i32(v36 + 0x24);
        for (;;) {
            if (v40 != 0) {
                for (;;) {
                    int32_t v41 = i32(v40 + 0x24);
                    if (v40 != 0) call_at(i32(i32(v40 + 0x104) + 8), 0x22D650, v40, 3);
                    v40 = v41;
                    if (v40 == 0) break;
                }
            }
            int32_t v49 = i32(v36 + 0x20);
            if (v36 != 0) call_at(i32(i32(v36 + 0x104) + 8), 0x22D678, v36, 3);
            v36 = v49;
            if (v36 == 0) {
                i32(0x3D21A0) = 0;
                break;
            }
            v40 = i32(v36 + 0x24);
        }
    }
    call(f_0022D920, 0x22D6A0, 0x3D2190);
    return tail(frame, f_0022D8C8, 0x3D219C);
}
DECOMP_PORT(0022D5A8, kDiffNoResult)

static void decomp_0022D6C8(void) {
    Frame frame(0x50);
    int32_t v43;
    Num r8 = call_f(f_002114B0, 0x22D6E0);
    int32_t v10 = i32(0x3D2194);
    if (v10 == 0) {
        v43 = i32(0x3D219C);
    } else {
        for (;;) {
            int32_t v14 = call(f_00211200, 0x22D700, 0);
            int32_t v20 = 1;
            Num r22 = f32(v14 + 0x24) - f32(v10 + 0x24);
            f32(frame.sp) = r22;
            Num r25 = f32(v14 + 0x28) - f32(v10 + 0x28);
            f32(frame.sp + 4) = r25;
            Num r28 = f32(v14 + 0x2C) - f32(v10 + 0x2C);
            f32(frame.sp + 8) = r28;
            if (!(r22 * r22 + r25 * r25 + r28 * r28 < f32(v10 + 0x64))) v20 = 0;
            call(f_0022EB60, 0x22D764, v10, v20);
            call(f_0022EB08, 0x22D770, v10, r8);
            v10 = i32(v10 + 0x70);
            v43 = i32(0x3D219C);
            if (v10 == 0) break;
        }
    }
    int32_t v45 = 0x3D0000;
    if (v43 != 0) {
        int32_t v47 = v45 + 0x2188;
        int32_t v48 = i32(v43 + 0x14);
        for (;;) {
            if (v48 == 0) {
                v43 = i32(v43 + 0x18);
            } else {
                v45 = i32(v47 + 4);
                if (i32(v43 + 0xC) != v45) {
                    i32(v48 + 0x60) = 0;
                    i32(v48 + 0x58) = 1;
                } else {
                    i32(v48 + 0x54) = 1;
                    i32(v48 + 0x58) = 0;
                    i32(v48 + 0x5C) = 1;
                }
                v43 = i32(v43 + 0x18);
            }
            if (v43 == 0) break;
            v48 = i32(v43 + 0x14);
        }
    }
    return ret(v45);
}
DECOMP_PORT(0022D6C8, kDiffNoResult)

static void decomp_0022D7F0(void) {
    Frame frame(0x20);
    call(f_0034C9C0, 0x22D804);
    int32_t v8 = i32(0x3D2138);
    if (v8 != 0) {
        for (;;) {
            call(f_0022ECB8, 0x22D820, v8);
            v8 = i32(v8 + 0x38);
            if (v8 == 0) break;
        }
    }
    call(f_0034C930, 0x22D834);
    return tail(frame, f_0034C860);
}
DECOMP_PORT(0022D7F0, kDiffNoResult)

static void decomp_0022D848(void) {
    Frame frame(0x10);
    call(f_00119290, 0x22D85C, 0x496518);
    Num r12 = f32(0x3F0FF4);
    f32(0x49650C) = r12;
    f32(0x496504) = 0.78539824f;
    f32(0x3D2148) = 0.0f;
    f32(0x496510) = r12;
    f32(0x3D2140) = 0.0f;
    i32(0x496514) = (int32_t)0xFFFF0000u;
    i32(0x496508) = 0x7F000000;
    f32(0x3D2144) = 0.0f;
    return ret_f(0.0f, 0x7F000000);
}
DECOMP_PORT(0022D848, kDiffFloatRet)

static void decomp_0022D8C8(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v7 = i32(self);
    if (v7 == 0) {
        i32(self) = 0;
    } else {
        for (;;) {
            int32_t v8 = i32(v7 + 0x18);
            if (v7 != 0) v10 = call(f_0022E9A8, 0x22D8F8, v7, 3);
            v7 = v8;
            if (v7 == 0) {
                i32(self) = 0;
                break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0022D8C8, kDiffNoResult)

static void decomp_0022D920(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v7 = i32(self);
    if (v7 == 0) {
        i32(self) = 0;
    } else {
        for (;;) {
            int32_t v8 = i32(v7 + 4);
            if (v7 != 0) v10 = call(f_0022ED58, 0x22D950, v7, 3);
            v7 = v8;
            if (v7 == 0) {
                i32(self) = 0;
                break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0022D920, kDiffNoResult)

static void decomp_0022D978(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v7 = i32(self);
    if (v7 == 0) {
        i32(self) = 0;
    } else {
        for (;;) {
            int32_t v8 = i32(v7 + 0x70);
            if (v7 != 0) v10 = call(f_0022EA58, 0x22D9A8, v7, 3);
            v7 = v8;
            if (v7 == 0) {
                i32(self) = 0;
                break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0022D978, kDiffNoResult)

static void decomp_0022D9D0(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v7 = i32(self);
    if (v7 == 0) {
        i32(self) = 0;
    } else {
        for (;;) {
            int32_t v8 = i32(v7 + 0x38);
            if (v7 != 0) v10 = call(f_0022ED08, 0x22DA00, v7, 3);
            v7 = v8;
            if (v7 == 0) {
                i32(self) = 0;
                break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0022D9D0, kDiffNoResult)

static void decomp_0022DA28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    i32(b + 0x20) = v1;
    i32(self) = b;
    return ret(v1);
}
DECOMP_PORT(0022DA28, kDiffNoResult)

static void decomp_0022DA38(void) {
    i32(0x3D218C) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0022DA38, 0)

static void decomp_0022DA48(void) {
    i32(0x3D218C) = 1;
    return ret(1);
}
DECOMP_PORT(0022DA48, 0)

static void decomp_0022DA58(void) {
    return ret(i32(0x3D2184));
}
DECOMP_PORT(0022DA58, 0)

static void decomp_0022DA68(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x30) = 0;
    uint64_t v5 = u64(b + 8);
    uint64_t v6 = u64(b + 0x10);
    uint64_t v7 = u64(b + 0x18);
    u64(frame.sp) = u64(b);
    u64(frame.sp + 8) = v5;
    u64(frame.sp + 0x10) = v6;
    u64(frame.sp + 0x18) = v7;
    uint64_t v9 = u64(b + 0x28);
    u64(frame.sp + 0x20) = u64(b + 0x20);
    u64(frame.sp + 0x28) = v9;
    i32(frame.sp + 0x34) = 0;
    int32_t v11 = call(f_0022CCB8, 0x22DAE0, self, kKeep, v6, v7);
    Num r14 = f32(v11 + 0x28);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0xC) * r14;
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x10) * r14;
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x14) * r14;
    return ret(call(f_0022CE00, 0x22DB30, v11, frame.sp, 2));
}
DECOMP_PORT(0022DA68, kDiffNoResult)

static void decomp_0022DB40(void) {
    Frame frame(0x30);
    int32_t v11;
    int32_t v2 = 0x3D0000;
    int32_t v4 = i32(0x3D213C);
    if (v4 == 0) {
        v11 = i32(0x3D2194);
    } else {
        for (;;) {
            v2 = call(f_0022ECB8, 0x22DB68, v4);
            v4 = i32(v4 + 0x38);
            if (v4 == 0) {
                v11 = i32(0x3D2194);
                break;
            }
        }
    }
    if (v11 != 0) {
        for (;;) {
            v2 = call(f_0022EA10, 0x22DB98, v11);
            v11 = i32(v11 + 0x70);
            if (v11 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0022DB40, kDiffNoResult)

static void decomp_0022DBB8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    if (i32(setup_fix(self + 0x9A8)) != 0) call(f_0022D2F8, 0x22DBD4);
    call(f_0022E980, 0x22DBDC);
    i32(0x3D2184) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0022DBB8, kDiffNoResult)

static void decomp_0022DBF0(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v4 = i32(0x3D2194);
    if (v4 != 0) {
        for (;;) {
            v2 = call(f_0022EA38, 0x22DC10, v4);
            v4 = i32(v4 + 0x70);
            if (v4 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0022DBF0, kDiffNoResult)

static void decomp_0022DC30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022DC30, 0)

static void decomp_0022DC38(void) {
    i32(0x3D2180) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0022DC38, 0)

static void decomp_0022DC48(void) {
    i32(0x3D2180) = 1;
    return ret(1);
}
DECOMP_PORT(0022DC48, 0)

static void decomp_0022DC58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022DC58, 0)

static void decomp_0022DC60(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i16(frame.sp) = self;
    return ret(0);
}
DECOMP_PORT(0022DC60, 0)

static void decomp_0022DC78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022DC78, 0)

static void decomp_0022DC80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022DC80, kDiffNoResult)

static void decomp_0022DC88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022DC88, 0)

static void decomp_0022DC90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022DC90, 0)

static void decomp_0022DC98(void) {
    Frame frame(0x40);
    int32_t v15 = result();
    const int32_t self = arg(0);
    int32_t v8 = i32(self);
    if (v8 == 0) {
        i32(self) = 0;
    } else {
        int32_t v9 = i32(v8 + 0x24);
        for (;;) {
            if (v9 != 0) {
                for (;;) {
                    int32_t v10 = i32(v9 + 0x24);
                    if (v9 != 0) v15 = call_at(i32(i32(v9 + 0x104) + 8), 0x22DCE0, v9, 3);
                    v9 = v10;
                    if (v9 == 0) break;
                }
            }
            int32_t v18 = i32(v8 + 0x20);
            if (v8 != 0) v15 = call_at(i32(i32(v8 + 0x104) + 8), 0x22DD08, v8, 3);
            v8 = v18;
            if (v8 == 0) {
                i32(self) = 0;
                break;
            }
            v9 = i32(v8 + 0x24);
        }
    }
    return ret(v15);
}
DECOMP_PORT(0022DC98, 0)

static void decomp_0022DD30(void) {
    Frame frame(0x20);
    int32_t v12 = result();
    const int32_t self = arg(0);
    int32_t v5 = i32(self + 0x24);
    if (v5 != 0) {
        for (;;) {
            int32_t v7 = i32(v5 + 0x24);
            if (v5 != 0) v12 = call_at(i32(i32(v5 + 0x104) + 8), 0x22DD60, v5, 3);
            v5 = v7;
            if (v5 == 0) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(0022DD30, 0)

static void decomp_0022DD78(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v25;
    int32_t i = 0;
    call(f_0022DC80, 0x22DDAC);
    for (;;) {
        int32_t v21 = i;
        ++i;
        v25 = call_at(i32(i32(self) + 0x58), 0x22DE3C, self, v21);
        if (v25 == 0) return ret(v25);
        int32_t v42 = call_at(i32(i32(v25) + 8), 0x22DDC8, v25);
        if (call(f_003A72D8, 0x22DDD4, v42, 0x409560 /* "object" */) == 0) {
            int32_t v55 = call_at(i32(i32(v25) + 0x14), 0x22DDF0, v25, 0x409568 /* "dyno" */);
            int32_t v59 = call(f_0022CCB8, 0x22DDF8, v55);
            i32(frame.sp + 0x34) = 0;
            i32(frame.sp + 0x30) = 0;
            call(f_0022C1E8, 0x22DE14, v59, frame.sp, v25);
            call(f_0022CE00, 0x22DE24, v59, frame.sp, b);
        }
    }
}
DECOMP_PORT(0022DD78, 0)

static void decomp_0022DE70(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = call_at(i32(i32(self) + 0x14), 0x22DEA0, self, 0x409568 /* "dyno" */);
    int32_t v19 = call(f_0022CCB8, 0x22DEA8, v15);
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x30) = 0;
    call(f_0022C1E8, 0x22DEC4, v19, frame.sp, self);
    return ret(call(f_0022CE00, 0x22DED4, v19, frame.sp, b));
}
DECOMP_PORT(0022DE70, 0)

static void decomp_0022DEF0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v11;
    int32_t v12;
    int32_t v44;
    int32_t v17;
    int32_t v18;
    int32_t v31;
    v11 = i32(0x3D2190);
    v12 = 0;
    if (v11 != 0) {
        v17 = 0;
        for (;;) {
            v18 = i32(v11);
            v12 = call_at(i32(i32(v18) + 0xC), 0x22DF50, v18, v17);
            if (v12 == 0) {
                v11 = i32(v11 + 4);
            } else {
                v31 = v12;
                if (call_at(0x22E1C0, 0x22DF64, v12) == 0) {
                    ++v17;
                    continue;
                }
                v36 = call_at(i32(i32(v12) + 0x14), 0x22DF7C, v31, 0x409458 /* "name" */);
                if (call(f_003A72D8, 0x22DF88, v36, self) != 0) {
                    ++v17;
                    continue;
                }
                v11 = i32(v11 + 4);
                if (v12 != 0) goto L22DFB8;
            }
            v17 = 0;
            if (v11 == 0) {
                v44 = v12;
                if (v12 != 0) return ret(v44);
                break;
            }
        }
    }
    call(f_00331DF0, 0x22DFB8, 0x409598 /* "Can't find "%s"" */, self);
L22DFB8:
    v44 = v12;
    return ret(v44);
}
DECOMP_PORT(0022DEF0, 0)

static void decomp_0022DFE0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v11;
    int32_t v12;
    int32_t v44;
    int32_t v17;
    int32_t v18;
    int32_t v31;
    v11 = i32(0x3D2190);
    v12 = 0;
    if (v11 != 0) {
        v17 = 0;
        for (;;) {
            v18 = i32(v11);
            v12 = call_at(i32(i32(v18) + 0xC), 0x22E040, v18, v17);
            if (v12 == 0) {
                v11 = i32(v11 + 4);
            } else {
                v31 = v12;
                if (call_at(0x22E1F8, 0x22E054, v12) == 0) {
                    ++v17;
                    continue;
                }
                v36 = call_at(i32(i32(v12) + 0x14), 0x22E06C, v31, 0x409458 /* "name" */);
                if (call(f_003A72D8, 0x22E078, v36, self) != 0) {
                    ++v17;
                    continue;
                }
                v11 = i32(v11 + 4);
                if (v12 != 0) goto L22E0A8;
            }
            v17 = 0;
            if (v11 == 0) {
                v44 = v12;
                if (v12 != 0) return ret(v44);
                break;
            }
        }
    }
    call(f_00331DF0, 0x22E0A8, 0x409598 /* "Can't find "%s"" */, self);
L22E0A8:
    v44 = v12;
    return ret(v44);
}
DECOMP_PORT(0022DFE0, 0)

static void decomp_0022E0D0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    int32_t v11;
    int32_t v12;
    int32_t v44;
    int32_t v17;
    int32_t v18;
    int32_t v31;
    v11 = i32(0x3D2190);
    v12 = 0;
    if (v11 != 0) {
        v17 = 0;
        for (;;) {
            v18 = i32(v11);
            v12 = call_at(i32(i32(v18) + 0xC), 0x22E130, v18, v17);
            if (v12 == 0) {
                v11 = i32(v11 + 4);
            } else {
                v31 = v12;
                if (call_at(self, 0x22E144, v12) == 0) {
                    ++v17;
                    continue;
                }
                v36 = call_at(i32(i32(v12) + 0x14), 0x22E15C, v31, 0x409458 /* "name" */);
                if (call(f_003A72D8, 0x22E168, v36, b) != 0) {
                    ++v17;
                    continue;
                }
                v11 = i32(v11 + 4);
                if (v12 != 0) goto L22E198;
            }
            v17 = 0;
            if (v11 == 0) {
                v44 = v12;
                if (v12 != 0) return ret(v44);
                break;
            }
        }
    }
    call(f_00331DF0, 0x22E198, 0x409598 /* "Can't find "%s"" */, b);
L22E198:
    v44 = v12;
    return ret(v44);
}
DECOMP_PORT(0022E0D0, 0)

static void decomp_0022E1C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 8), 0x22E1D8, self);
    return ret(call(f_003A72D8, 0x22E1E8, v7, 0x409570 /* "object_properties" */) == 0);
}
DECOMP_PORT(0022E1C0, 0)

static void decomp_0022E1F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 8), 0x22E210, self);
    return ret(call(f_003A72D8, 0x22E220, v7, 0x409568 /* "dyno" */) == 0);
}
DECOMP_PORT(0022E1F8, 0)

static void decomp_0022E230(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_0022C9C8, 0x22E248, self, 0, 1);
    call(f_0022DA28, 0x22E25C, 0x3D21A0, v7);
    return ret(v7);
}
DECOMP_PORT(0022E230, 0)

static void decomp_0022E270(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v14 = 0;
    int32_t v16 = 0;
    int32_t v17 = call(f_0022C4E8, 0x22E2B0, frame.sp, self, 0);
    for (;;) {
        int32_t v27 = call_at(i32(i32(self) + 0x58), 0x22E310, self, v16);
        if (v27 == 0) return ret(v14);
        int32_t v44 = call_at(i32(i32(v27) + 8), 0x22E2CC, v27);
        if (call(f_003A7648, 0x22E2D8, v44, 0x409560 /* "object" */) != 0) {
            ++v16;
        } else {
            int32_t v55 = call(f_0022C9C8, 0x22E2F0, v27, v17 != 0 ? frame.sp : 0, 0);
            i32(v55 + 0x24) = v14;
            v14 = v55;
            ++v16;
        }
    }
}
DECOMP_PORT(0022E270, 0)

static void decomp_0022E348(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_003A72D8, 0x22E35C, self, 0x408FC8 /* "sound" */) == 0);
}
DECOMP_PORT(0022E348, 0)

static void decomp_0022E370(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_003A72D8, 0x22E384, self, 0x409528 /* "animation" */) == 0);
}
DECOMP_PORT(0022E370, 0)

static void decomp_0022E398(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_003A72D8, 0x22E3AC, self, 0x409518 /* "composite" */) == 0);
}
DECOMP_PORT(0022E398, 0)

static void decomp_0022E3C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r32;
    int32_t v23;
    int32_t v30;
    if (i8(b + 0x60) == 0) {
        i32(b + 0x28) = 0;
        v23 = i32(self);
    } else {
        int32_t v11 = call(f_0034B720, 0x22E3E8, b + 0x60);
        f32(b + 0x28) = 0.0254f - f32(v11 + 0x30);
        call(f_0034B808, 0x22E40C, v11);
        v23 = i32(self);
    }
    call_at(i32(v23 + 0x28), 0x22E434, self, 0x4094C0 /* "drop_height" */, Num(f32(b + 0x28)));
    v30 = result();
    r32 = result_f();
    f32(b + 0x28) = r32;
    return ret(v30);
}
DECOMP_PORT(0022E3C0, 0)

static void decomp_0022E450(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = call(f_003A7C70, 0x22E46C, self, b, c);
    i8(c + self - 1) = 0;
    return ret(v10);
}
DECOMP_PORT(0022E450, 0)

static void decomp_0022E488(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (call_at(i32(i32(b) + 0xC), 0x22E4C4, b, c, c) != 0) {
        int32_t v27 = call_at(i32(i32(b) + 0x14), 0x22E4DC, b, c);
        if (call(f_001337F0, 0x22E4EC, self, 0x30, v27) != 0) return ret(call(f_0022C0F8, 0x22E5CC, self));
    }
    call_at(i32(i32(b) + 0x34), 0x22E510, frame.sp, b, 0x409488 /* "basis_x" */);
    int32_t v48 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v48;
    call_at(i32(i32(b) + 0x34), 0x22E544, frame.sp, b, 0x409490 /* "basis_y" */);
    int32_t v60 = i32(frame.sp + 8);
    u64(self + 0xC) = u64(frame.sp);
    i32(self + 0x14) = v60;
    call_at(i32(i32(b) + 0x34), 0x22E578, frame.sp, b, 0x409498 /* "basis_z" */);
    int32_t v72 = i32(frame.sp + 8);
    u64(self + 0x18) = u64(frame.sp);
    i32(self + 0x20) = v72;
    call_at(i32(i32(b) + 0x34), 0x22E5AC, frame.sp, b, 0x4094A0 /* "origin" */);
    int32_t v84 = i32(frame.sp + 8);
    u64(self + 0x24) = u64(frame.sp);
    i32(self + 0x2C) = v84;
    return ret(call(f_0022C0F8, 0x22E5CC, self));
}
DECOMP_PORT(0022E488, 0)

static void decomp_0022E5E8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v10 = 0;
    if (call_at(i32(i32(self) + 0xC), 0x22E624, self, b, c, d) != 0) {
        int32_t v28 = call_at(i32(i32(self) + 0x14), 0x22E63C, self, b);
        v10 = call(f_001337F0, 0x22E64C, c, d, v28);
    }
    return ret(v10);
}
DECOMP_PORT(0022E5E8, 0)

static void decomp_0022E678(void) {
    Frame frame(0x50);
    int32_t v11 = call(f_0012E870, 0x22E6A4, 0x108, 0x409478 /* "SoundDI" */);
    i32(v11 + 0x104) = 0x409658;
    i32(v11 + 0x78) = 0;
    i32(v11 + 0x7C) = 0;
    i32(v11 + 0x74) = 0;
    i32(v11 + 0x100) = 0;
    i32(v11 + 0x5C) = 1;
    f32(v11 + 0x28) = -10.0f;
    i32(v11 + 0x24) = 0;
    i32(v11 + 0x20) = 0;
    call(f_003A5FD0, 0x22E6FC, v11, 0x61, 0x20);
    call(f_003A5FD0, 0x22E70C, v11 + 0x60, 0x61, 0x10);
    i32(v11 + 0x70) = -1;
    i32(v11 + 0x104) = 0x409638;
    return ret(v11);
}
DECOMP_PORT(0022E678, 0)

static void decomp_0022E738(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v20 = call(f_0012E870, 0x22E784, 0x168, 0x409460 /* "AnimDI" */);
    i32(v20 + 0x104) = 0x409658;
    i32(v20 + 0x78) = 0;
    i32(v20 + 0x7C) = 0;
    i32(v20 + 0x74) = 0;
    i32(v20 + 0x100) = 0;
    i32(v20 + 0x24) = 0;
    f32(v20 + 0x28) = -10.0f;
    i32(v20 + 0x20) = 0;
    i32(v20 + 0x5C) = 1;
    call(f_003A5FD0, 0x22E7E0, v20, 0x61, 0x20);
    call(f_003A5FD0, 0x22E7F4, v20 + 0x60, 0x61, 0x10);
    int32_t v46 = i32(self);
    i32(v20 + 0x70) = -1;
    int32_t v49 = i32(v46 + 0x14);
    i32(v20 + 0x104) = 0x409648;
    int32_t v52 = call_at(v49, 0x22E814, self, 0x4092C8 /* "model" */);
    int32_t v60 = call_at(i32(v46 + 0x18), 0x22E828, self, 0x409410 /* "anim_model" */, v52);
    int32_t v63 = i32(self);
    i32(v20 + 0x138) = v60;
    i32(v20 + 0x13C) = call_at(i32(v63 + 0x14), 0x22E844, self, 0x409420 /* "anim_stream" */, v63);
    i32(v20 + 0x15C) = 1;
    for (;;) {
        call(f_003A7068, 0x22E868, frame.sp, 0x409430 /* "anim_stream%d" */, i32(v20 + 0x15C) + 1);
        if (call_at(i32(i32(self) + 0xC), 0x22E87C, self, frame.sp) == 0) break;
        int32_t v93 = call_at(i32(i32(self) + 0x14), 0x22E894, self, frame.sp);
        int32_t v96 = i32(v20 + 0x15C);
        i32(v20 + v96 * 4 + 0x13C) = v93;
        i32(v20 + 0x15C) = v96 + 1;
        if (v96 + 1 >= 8) break;
    }
    int32_t v108 = call_at(i32(i32(self) + 0x30), 0x22E8D0, self, 0x409440 /* "looped" */, 1);
    int32_t v111 = i32(self);
    i32(v20 + 0x160) = v108;
    int32_t v118 = call_at(i32(v111 + 0x30), 0x22E8F0, self, 0x409448 /* "streaming" */, 1);
    int32_t v121 = i32(self);
    i32(v20 + 0x164) = v118;
    call_at(i32(v121 + 0x14), 0x22E90C, self, 0x409458 /* "name" */);
    return ret(v20);
}
DECOMP_PORT(0022E738, 0)

static void decomp_0022E940(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0012E870, 0x22E960, 0x188, 0x409368 /* "ObstacleDI" */);
    return ret(call(f_0022F1B0, 0x22E96C, v9, self));
}
DECOMP_PORT(0022E940, 0)

static void decomp_0022E980(void) {
    Frame frame(0x10);
    int32_t v5 = call(f_001C0878, 0x22E998, i32(0x3D216C));
    return tail(frame, f_00179AF8, v5);
}
DECOMP_PORT(0022E980, kDiffNoResult)

static void decomp_0022E9A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x14);
    if (v7 != 0) call_at(i32(i32(v7 + 0x80) + 8), 0x22E9D8, v7, 3);
    int32_t v17 = b & 1;
    i32(self + 0x14) = 0;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0022E9A8, kDiffNoResult)

static void decomp_0022EA10(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x58) != i32(0x3D218C)) return ret(0x3D0000);
    return tail(f_0020DE68, i32(self + 0x30), self);
}
DECOMP_PORT(0022EA10, kDiffNoResult)

static void decomp_0022EA38(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x54);
    if (v1 <= 0) return ret(v1);
    return tail(f_0022EC48, self);
}
DECOMP_PORT(0022EA38, kDiffNoResult)

static void decomp_0022EA58(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    call(f_0020D658, 0x22EA8C, i32(self + 0x30), 0, Num(0.0f));
    if (i32(self + 0x54) > 0) {
        int32_t v21 = i * 4;
        for (;;) {
            ++i;
            call(f_0020D650, 0x22EAB0, i32(self + v21 + 0x34));
            v21 = i * 4;
            if (i >= i32(self + 0x54)) break;
        }
    }
    int32_t v31 = call(f_0020D538, 0x22EAC8, i32(self + 0x30));
    if ((b & 1) == 0) return ret(v31);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0022EA58, kDiffNoResult)

static void decomp_0022EB08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    call(f_0020D8B8, 0x22EB20, i32(self + 0x30), x0);
    int32_t v12 = i32(self + 0x54) < 2;
    if (v12 == 0) {
        v12 = call(f_0020E1D8, 0x22EB38, i32(self + 0x30));
        if (v12 != 0) return tail(frame, f_0022EC48, self);
    }
    return ret(v12);
}
DECOMP_PORT(0022EB08, kDiffNoResult)

static void decomp_0022EB60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = 2;
    int32_t v8 = i32(self + 0x68);
    if (v8 != 2) {
        int32_t v11 = 0;
        if (i32(self + 0x5C) != 0 && b != 0) v11 = i32(self + 0x58) == i32(0x3D218C);
        v2 = 1;
        if (v8 == 0) {
            if (v11 == 0) {
                int32_t v37 = i32(0x3D217C);
                i32(self + 0x68) = 1;
                i32(0x3D217C) = v37 - 1;
                return tail(frame, f_0022EC48, self);
            }
        } else if (v8 == v2 && v11 != 0) {
            int32_t v21 = call(f_0020E1C0, 0x22EC04);
            int32_t v24 = i32(0x3D217C);
            v2 = v24 < v21;
            if (v2 != 0) {
                i32(self + 0x68) = 0;
                i32(0x3D217C) = v24 + 1;
                return tail(frame, f_0022EC48, self);
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(0022EB60, kDiffNoResult)

static void decomp_0022EC48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (i32(self + 0x68) == 1) return tail(frame, f_0020D658, i32(self + 0x30), 0, Num(0.0f));
    int32_t v11 = call(f_0012F470, 0x22EC78, 0, 0, i32(self + 0x54));
    return tail(frame, f_0020D658, i32(self + 0x30), i32(self + v11 * 4 + 0x34), Num(0.0f));
}
DECOMP_PORT(0022EC48, kDiffNoResult)

static void decomp_0022ECB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11 = call_at(i32(self + 0x34), 0x22ECDC, self + 4);
    return tail(frame, f_0034BDA8, i32(self), self + 4, -1, v11);
}
DECOMP_PORT(0022ECB8, kDiffNoResult)

static void decomp_0022ED08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0034B968, 0x22ED28, i32(self));
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0022ED08, kDiffNoResult)

static void decomp_0022ED58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_00134D60, 0x22ED80, v7);
    int32_t v13 = b & 1;
    i32(self) = 0;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0022ED58, kDiffNoResult)

static void decomp_0022EDB8(void) {
    return ret(1);
}
DECOMP_PORT(0022EDB8, 0)

static void decomp_0022EDC0(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    int32_t v15 = call(f_0012E870, 0x22EDF8, 0x1C, 0x409480 /* "EWSound" */);
    int32_t v19 = i32(0x3D2174);
    int32_t v21 = i32(b + 0x2C);
    u64(v15) = u64(b + 0x24);
    i32(v15 + 8) = v21;
    int32_t v26 = i32(b + 0x34);
    int32_t v29 = i32(v26);
    int32_t v30 = call_at(i32(i32(v19) + 0x14), 0x22EE38, v19, 0x408FC8 /* "sound" */);
    int32_t v38 = call_at(i32(v29 + 0x18), 0x22EE4C, v26, 0x408FC8 /* "sound" */, v30);
    int32_t v41 = i32(0x3D2174);
    int32_t v49 = i32(v26);
    Num r52 = call_f_at(i32(i32(v41) + 0x24), 0x22EE70, v41, 0x408FD0 /* "volume" */);
    Num r60 = call_f_at(i32(v49 + 0x28), 0x22EE84, v26, 0x408FD0 /* "volume" */, r52);
    int32_t v67 = call(f_00238440, 0x22EEA0, v38, 8, 0x3D2140, v15);
    i32(v15 + 0x14) = v67;
    if (v67 != 0 && !(r60 == f32(v67 + 4))) {
        f32(v67 + 4) = r60;
        i32(v67 + 0x64) = 1;
    }
    i32(v15 + 0xC) = i32(0x3D2188);
    return tail(frame, f_0022FC88, 0x3D219C, v15);
}
DECOMP_PORT(0022EDC0, 0)

static void decomp_0022EF08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0022FC58, self, b);
}
DECOMP_PORT(0022EF08, 0)

static void decomp_0022EF10(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v68;
    int32_t v72;
    Num r78;
    int32_t i;
    uint64_t v22;
    uint64_t v23;
    uint64_t v24;
    Num r89;
    uint64_t v26;
    int32_t v28;
    int32_t v32;
    int32_t v98;
    uint64_t v101;
    uint64_t v102;
    int32_t v39;
    uint64_t v103;
    uint64_t v105;
    int32_t v42;
    int32_t v108;
    int32_t v46;
    int32_t v49;
    int32_t v54;
    i = 0;
    v22 = u64(b + 8);
    v23 = u64(b + 0x10);
    v24 = u64(b + 0x18);
    u64(self + 0x108) = u64(b);
    u64(self + 0x110) = v22;
    u64(self + 0x118) = v23;
    u64(self + 0x120) = v24;
    v26 = u64(b + 0x28);
    u64(self + 0x128) = u64(b + 0x20);
    u64(self + 0x130) = v26;
    v28 = call(f_0012E870, 0x22EFC0, 0x74, 0x409468 /* "val-gob" */);
    v32 = i32(b + 0x34);
    i32(frame.sp) = v28;
    i32(v28 + 0x6C) = 0x409470 /* "unknown" */;
    v39 = call(f_0020D220, 0x22EFEC, i32(self + 0x138), i32(self + 0x164) != 0, 0);
    v42 = i32(self + 0x15C);
    i32(v28 + 0x30) = v39;
    i32(v28 + 0x54) = v42;
    if (v42 <= 0) {
        v54 = i32(v28 + 0x30);
    } else {
        v46 = i * 4;
        for (;;) {
            ++i;
            v49 = call(f_0020D580, 0x22F020, i32(self + v46 + 0x13C));
            v42 = i32(v28 + 0x54);
            i32(v28 + v46 + 0x34) = v49;
            v46 = i * 4;
            if (i >= v42) {
                v54 = i32(v28 + 0x30);
                break;
            }
        }
    }
    call(f_0020E220, 0x22F050, v54, v42 < 2);
    if (i32(self + 0x164) == 0) {
        i32(v28 + 0x68) = 2;
        call(f_0022EC48, 0x22F0E4, v28);
    } else {
        i32(v28 + 0x68) = 1;
        call(f_0022FC80, 0x22F06C, v28, 1);
        if (v32 != 0) {
            v68 = i32(0x3D2178);
            if (v68 != 0) {
                v72 = i32(v32);
                r78 = call_f_at(i32(i32(v68) + 0x24), 0x22F098, v68, 0x408FB8 /* "live_radius" */);
                f32(v28 + 0x64) = call_f_at(i32(v72 + 0x28), 0x22F0AC, v32, 0x408FB8 /* "live_radius" */, r78);
                goto L22F0C4;
            }
        }
        f32(v28 + 0x64) = 100.0f;
L22F0C4:
        r89 = f32(v28 + 0x64);
        f32(v28 + 0x64) = r89 * r89;
    }
    i32(v28 + 0x60) = 0;
    v98 = i32(frame.sp);
    v101 = u64(self + 0x110);
    v102 = u64(self + 0x118);
    v103 = u64(self + 0x120);
    u64(v98) = u64(self + 0x108);
    u64(v98 + 8) = v101;
    u64(v98 + 0x10) = v102;
    u64(v98 + 0x18) = v103;
    v105 = u64(self + 0x130);
    u64(v98 + 0x20) = u64(self + 0x128);
    u64(v98 + 0x28) = v105;
    v108 = i32(0x3D2188);
    i32(v28 + 0x70) = 0;
    i32(v28 + 0x58) = v108;
    return tail(frame, f_0022FC98, 0x3D2194, v28);
}
DECOMP_PORT(0022EF10, 0)

static void decomp_0022F198(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x104) = 0x409648;
    return tail(f_0022FC58, self, b);
}
DECOMP_PORT(0022F198, 0)

static void decomp_0022F1B0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v517;
    int32_t v262;
    int32_t v529;
    int32_t i;
    int32_t v541;
    int32_t v553;
    int32_t v42;
    uint64_t v44;
    int32_t v45;
    int32_t v557;
    int32_t v49;
    int32_t v56;
    int32_t v62;
    int32_t v319;
    int32_t v323;
    int32_t v326;
    int32_t v73;
    uint64_t v330;
    uint64_t v331;
    uint64_t v332;
    int32_t v333;
    int32_t v588;
    int32_t v592;
    Num r82;
    int32_t v89;
    int32_t v346;
    Num r94;
    int32_t v609;
    int32_t v356;
    int32_t v101;
    int32_t v613;
    Num r106;
    int32_t v113;
    int32_t v373;
    int32_t v631;
    int32_t v120;
    uint64_t v124;
    uint64_t v125;
    uint64_t v127;
    uint64_t v128;
    int32_t v383;
    uint64_t v130;
    int32_t v390;
    int32_t v401;
    int32_t v146;
    int32_t v150;
    int32_t v153;
    int32_t v156;
    int32_t v158;
    int32_t v161;
    int32_t v163;
    int32_t v166;
    int32_t v168;
    int32_t v171;
    int32_t v173;
    int32_t v176;
    int32_t v178;
    int32_t v181;
    int32_t v183;
    int32_t v186;
    int32_t v197;
    int32_t v204;
    int32_t j;
    int32_t v213;
    uint64_t v217;
    uint64_t v218;
    uint64_t v475;
    uint64_t v220;
    uint64_t v221;
    int32_t v476;
    int32_t k;
    int32_t v226;
    int32_t v483;
    int32_t v230;
    int32_t v232;
    int32_t v490;
    int32_t v496;
    int32_t v502;
    i32(self + 0x104) = 0x409658;
    i32(self + 0x78) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x100) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x28) = -10.0f;
    i32(self + 0x5C) = 1;
    i = 0;
    i32(frame.sp + 0x50) = self + 0x108;
    call(f_003A5FD0, 0x22F244, self, 0x61, 0x20);
    call(f_003A5FD0, 0x22F254, self + 0x60, 0x61, 0x10);
    i32(self + 0x70) = -1;
    i32(self + 0x104) = 0x4096A8;
    i32(self + 0x180) = 0;
    i32(self + 0x17C) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x15C) = 0;
    v42 = i32(b);
    v44 = u64(0x409318);
    v45 = i32(0x409320);
    u64(frame.sp) = v44;
    i32(frame.sp + 8) = v45;
    v49 = call_at(i32(v42 + 0x14), 0x22F2A8, b, 0x409220 /* "type" */, 0x410000, v44, v45);
    if (i32(frame.sp) != 0) {
        v56 = frame.sp;
        for (;;) {
            ++i;
            if (call(f_003A72D8, 0x22F2CC, i32(v56), v49) == 0) {
                i32(self + 0x108) = 0;
                goto L22F9AC;
            }
            v62 = i * 4;
            v56 = v62 + frame.sp;
            if (i32(v62 + frame.sp) == 0) break;
        }
    }
    v73 = i32(i32(b) + 0x28);
    i32(self + 0x108) = 0x4F425354;
    i32(self + 0x10C) = 0x74;
    r82 = call_f_at(v73, 0x22F32C, b, 0x409328 /* "mass" */, 0x74, v73, Num(1000.0f));
    v89 = i32(i32(b) + 0x28);
    f32(self + 0x110) = r82;
    r94 = call_f_at(v89, 0x22F354, b, 0x409330, Num(10000.0f));
    v101 = i32(i32(b) + 0x28);
    f32(self + 0x114) = r94;
    r106 = call_f_at(v101, 0x22F37C, b, 0x409338, Num(10000.0f));
    v113 = i32(i32(b) + 0x28);
    f32(self + 0x118) = r106;
    f32(self + 0x11C) = call_f_at(v113, 0x22F3A4, b, 0x409340, Num(10000.0f));
    v120 = i32(b);
    v124 = u64(0x4090F0);
    v125 = u64(0x4090F8);
    u64(frame.sp + 0x10) = u64(0x4090E8);
    u64(frame.sp + 0x18) = v124;
    u64(frame.sp + 0x20) = v125;
    v127 = u64(0x409108);
    v128 = u64(0x409110);
    u64(frame.sp + 0x28) = u64(0x409100);
    u64(frame.sp + 0x30) = v127;
    u64(frame.sp + 0x38) = v128;
    v130 = u64(0x409120);
    u64(frame.sp + 0x40) = u64(0x409118);
    u64(frame.sp + 0x48) = v130;
    if (call_at(i32(v120 + 0xC), 0x22F44C, b, 0x409128 /* "surf_type" */, v120, v128, 0x4090E8) == 0) {
        v197 = 0x64;
    } else {
        v146 = call_at(i32(i32(b) + 0x14), 0x22F46C, b, 0x409128 /* "surf_type" */);
        v150 = 0;
        v153 = call(f_003A72D8, 0x22F480, v146, i32(frame.sp + 0x10));
        v156 = i32(frame.sp + 0x18);
        if (v153 != 0) {
            v150 = 8;
            v158 = call(f_003A72D8, 0x22F494, v146, v156);
            v161 = i32(frame.sp + 0x20);
            if (v158 != 0) {
                v150 = 0x10;
                v163 = call(f_003A72D8, 0x22F4A8, v146, v161);
                v166 = i32(frame.sp + 0x28);
                if (v163 != 0) {
                    v150 = 0x18;
                    v168 = call(f_003A72D8, 0x22F4BC, v146, v166);
                    v171 = i32(frame.sp + 0x30);
                    if (v168 != 0) {
                        v150 = 0x20;
                        v173 = call(f_003A72D8, 0x22F4D0, v146, v171);
                        v176 = i32(frame.sp + 0x38);
                        if (v173 != 0) {
                            v150 = 0x28;
                            v178 = call(f_003A72D8, 0x22F4E4, v146, v176);
                            v181 = i32(frame.sp + 0x40);
                            if (v178 != 0) {
                                v150 = 0x30;
                                v183 = call(f_003A72D8, 0x22F4F8, v146, v181);
                                v186 = i32(frame.sp + 0x48);
                                if (v183 != 0) {
                                    v150 = 0x38;
                                    if (call(f_003A72D8, 0x22F50C, v146, v186) != 0) {
                                        call(f_00331DF0, 0x22F520, 0x409138 /* "eventwob: invalid surface type %s" */, v146);
                                        v197 = 0x64;
                                        goto L22F548;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        v197 = i32(frame.sp + v150 + 0x14);
    }
L22F548:
    v204 = i32(i32(b) + 0x28);
    j = 0;
    i32(self + 0x150) = v197;
    f32(self + 0x154) = call_f_at(v204, 0x22F570, b, 0x409348 /* "friction" */, v197, Num(1.0f));
    v213 = i32(b);
    v217 = u64(0x4091F0);
    v218 = u64(0x4091F8);
    u64(frame.sp) = u64(0x4091E8);
    u64(frame.sp + 8) = v217;
    u64(frame.sp + 0x10) = v218;
    v220 = u64(0x409208);
    v221 = u64(0x409210);
    u64(frame.sp + 0x18) = u64(0x409200);
    u64(frame.sp + 0x20) = v220;
    u64(frame.sp + 0x28) = v221;
    u64(frame.sp + 0x30) = u64(0x409218);
    v226 = call_at(i32(v213 + 0x14), 0x22F604, b, 0x409220 /* "type" */, v220, v221, 0x4091E8, 0x410000);
    v230 = frame.sp;
    for (;;) {
        v232 = j;
        if (call(f_003A72D8, 0x22F634, i32(v230), v226) == 0) {
            i32(self + 0x158) = j;
            if ((uint32_t)j >= (uint32_t)0xE) break;
            if (v232 == 0) {
                f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F678, b, 0x409240 /* "rad" */);
                break;
            }
            if (v232 != 4) {
                if (v232 != 5 && v232 != 7) {
                    if (v232 == 8) {
                        f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F720, b, 0x409278 /* "hit" */);
                        f32(self + 0x164) = call_f_at(i32(i32(b) + 0x24), 0x22F73C, b, 0x409280 /* "wid" */);
                        v262 = 0x409288 /* "len" */;
                        goto L22F748;
                    }
                    if (v232 != 9) {
                        if (v232 == 0xA) {
                            v356 = call_at(i32(i32(b) + 0x18), 0x22F7E8, b, 0x4092B0 /* "phys_model" */, 0x4092C0);
                            call(f_003A778C, 0x22F7F8, self + 0x160, v356);
                            v346 = i32(b);
                            if (i8(self + 0x160) != 0) goto L22F9B0;
                            v373 = call_at(i32(v346 + 0x18), 0x22F81C, b, 0x4092C8 /* "model" */, 0x4092C0);
                            call(f_003A778C, 0x22F828, self + 0x160, v373);
                            v383 = call(f_003A7E30, 0x22F834, self + 0x160, 0x2E);
                            if (v383 == 0) break;
                            v390 = i8(0x4092D4);
                            i32(v383) = i32(0x4092D0 /* ".pln" */);
                            i8(v383 + 4) = v390;
                            v346 = i32(b);
                            goto L22F9B0;
                        }
                        if (v232 == 0xB) {
                            v319 = call_at(i32(i32(b) + 0x14), 0x22F87C, b, 0x4092C8 /* "model" */);
                            v323 = call(f_0034B720, 0x22F884, v319);
                            v326 = i32(frame.sp + 0x50);
                            v330 = u64(v323 + 0x28);
                            v331 = u64(v323 + 0x30);
                            v332 = u64(v323 + 0x38);
                            v333 = i32(v323 + 0x40);
                            u64(v326 + 0x58) = v330;
                            u64(v326 + 0x60) = v331;
                            u64(v326 + 0x68) = v332;
                            i32(v326 + 0x70) = v333;
                            f32(self + 0x178) = call_f_at(i32(i32(b) + 0x28), 0x22F8E0, b, 0x4092D8 /* "front_top_z_adjust" */, kKeep, v326, v330, v331, Num(0.0f));
                            call(f_0034B808, 0x22F8EC, v323);
                            v346 = i32(b);
                            goto L22F9B0;
                        }
                        if (v232 == 0xC) {
                            f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F90C, b, 0x409240 /* "rad" */);
                            f32(self + 0x164) = call_f_at(i32(i32(b) + 0x24), 0x22F928, b, 0x409278 /* "hit" */);
                            i32(self + 0x168) = 0;
                            break;
                        }
                        if (v232 == 0xD) {
                            f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F94C, b, 0x409240 /* "rad" */);
                            f32(self + 0x164) = call_f_at(i32(i32(b) + 0x24), 0x22F968, b, 0x409288 /* "len" */);
                            f32(self + 0x168) = call_f_at(i32(i32(b) + 0x28), 0x22F988, b, 0x4092F0 /* "rolling_linear_decel_g" */, Num(0.0f)) * 9.81f;
                            break;
                        }
                        f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F698, b, 0x409248);
                        f32(self + 0x164) = call_f_at(i32(i32(b) + 0x24), 0x22F6B4, b, 0x409250);
                        v262 = 0x409258;
                        goto L22F748;
                    }
                    f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F7A0, b, 0x409290 /* "inner_rad" */);
                    v401 = 0x4092A0 /* "ring_rad" */;
                } else {
                    f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F778, b, 0x409240 /* "rad" */);
                    v401 = 0x409278 /* "hit" */;
                }
                f32(self + 0x164) = call_f_at(i32(i32(b) + 0x24), 0x22F7BC, b, v401);
                break;
            }
            f32(self + 0x160) = call_f_at(i32(i32(b) + 0x24), 0x22F6DC, b, 0x409260 /* "bottom_rad" */);
            f32(self + 0x164) = call_f_at(i32(i32(b) + 0x24), 0x22F6F8, b, 0x409270 /* "top_rad" */);
            v262 = 0x409278 /* "hit" */;
L22F748:
            f32(self + 0x168) = call_f_at(i32(i32(b) + 0x24), 0x22F758, b, v262);
            break;
        }
        ++j;
        v230 += 4;
        if (j == 0xE) call(f_00331DF0, 0x22F624, 0x409228 /* "Unknown obj type: "%s"" */, v226);
    }
L22F9AC:
    v346 = i32(b);
L22F9B0:
    v475 = u64(0x409318);
    v476 = i32(0x409320);
    u64(frame.sp) = v475;
    i32(frame.sp + 8) = v476;
    k = 0;
    v483 = call_at(i32(v346 + 0x14), 0x22F9E8, b, 0x409220 /* "type" */, 0x410000, v475, v476);
    if (i32(frame.sp) != 0) {
        v490 = frame.sp;
        for (;;) {
            ++k;
            if (call(f_003A72D8, 0x22FA0C, i32(v490), v483) == 0) {
                v502 = i32(b);
                goto L22FA48;
            }
            v496 = k * 4;
            v490 = v496 + frame.sp;
            if (i32(v496 + frame.sp) == 0) break;
        }
    }
    i32(self + 0x17C) = i32(self + 0x17C) | 4;
    v502 = i32(b);
L22FA48:
    if (call_at(i32(v502 + 0x30), 0x22FA60, b, 0x409160 /* "shortcut_indicator" */, 0) == 0) {
        v517 = i32(b);
    } else {
        i32(self + 0x17C) = i32(self + 0x17C) | 8;
        v517 = i32(b);
    }
    if (call_at(i32(v517 + 0x30), 0x22FA90, b, 0x409378 /* "facing_test" */, 0) == 0) {
        v529 = i32(b);
    } else {
        i32(self + 0x17C) = i32(self + 0x17C) | 1;
        v529 = i32(b);
    }
    if (call_at(i32(v529 + 0x30), 0x22FAC0, b, 0x409388 /* "facing_x_test" */, 0) == 0) {
        v541 = i32(b);
    } else {
        i32(self + 0x17C) = i32(self + 0x17C) | 0x20;
        v541 = i32(b);
    }
    if (call_at(i32(v541 + 0x30), 0x22FAF0, b, 0x409398 /* "flammable" */, 0) == 0) {
        i32(self + 0x180) = 0;
    } else {
        v553 = i32(b);
        v557 = i32(v553 + 0x1C);
        i32(self + 0x17C) = i32(self + 0x17C) | 2;
        i32(self + 0x180) = call_at(v557, 0x22FB18, b, 0x4093A8 /* "fire_flags" */, v553);
    }
    if (call_at(i32(i32(b) + 0x30), 0x22FB40, b, 0x4093B8 /* "flashing" */, 0) == 0) {
        if (call_at(i32(i32(b) + 0x30), 0x22FBB4, b, 0x4093C8 /* "fabric" */, 0) == 0) {
            i32(self + 0x184) = 0x4092C0;
        } else {
            v609 = i32(b);
            v613 = i32(v609 + 0x14);
            i32(self + 0x17C) = i32(self + 0x17C) | 0x40;
            i32(self + 0x184) = call_at(v613, 0x22FBDC, b, 0x4093F8 /* "effect" */, v609);
        }
    } else {
        if (call_at(i32(i32(b) + 0xC), 0x22FB5C, b, 0x4093C8 /* "fabric" */) != 0) call(f_00331DF0, 0x22FB6C, 0x4093D0 /* "eventwobs can't flash and have fabric" */);
        v588 = i32(b);
        v592 = i32(v588 + 0x14);
        i32(self + 0x17C) = i32(self + 0x17C) | 0x10;
        i32(self + 0x184) = call_at(v592, 0x22FB90, b, 0x4093F8 /* "effect" */, v588);
    }
    v631 = self;
    if (call_at(i32(i32(b) + 0x30), 0x22FC0C, b, 0x409400 /* "draw_last" */, 0) != 0) {
        i32(self + 0x17C) = i32(self + 0x17C) | 0x80;
        v631 = self;
    }
    return ret(v631);
}
DECOMP_PORT(0022F1B0, 0)

static void decomp_0022FC58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x104) = 0x409658;
    if ((b & 1) == 0) return ret(0x409658);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0022FC58, 0)

static void decomp_0022FC80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x5C) = b;
    return;
}
DECOMP_PORT(0022FC80, kDiffNoResult)

static void decomp_0022FC88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    i32(b + 0x18) = v1;
    i32(self) = b;
    return ret(v1);
}
DECOMP_PORT(0022FC88, 0)

static void decomp_0022FC98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    i32(b + 0x70) = v1;
    i32(self) = b;
    return ret(v1);
}
DECOMP_PORT(0022FC98, 0)

static void decomp_0022FCA8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r277;
    int32_t v23;
    int32_t v291;
    int32_t v44;
    int32_t v73;
    Num r138;
    int32_t v152;
    int32_t v183;
    int32_t v212;
    if ((i32(self + 0x17C) & 4) == 0) {
        int32_t v175 = call(f_0012E870, 0x22FFF8, 0x3C, 0x409050 /* "wall-gob" */);
        int32_t v178 = i32(self + 0x17C);
        if ((v178 & 8) == 0) {
            if ((v178 & 0x20) == 0) {
                if ((v178 & 1) == 0) {
                    v183 = 0x230680;
                } else {
                    v183 = 0x230778;
                }
            } else {
                v183 = 0x2306E0;
            }
        } else {
            v183 = 0x230690;
        }
        i32(v175) = call(f_0034CE78, 0x230050, self + 0x60);
        int32_t v196 = i32(self + 0x74);
        uint64_t v198 = u64(b + 8);
        uint64_t v199 = u64(b + 0x10);
        uint64_t v200 = u64(b + 0x18);
        u64(v175 + 4) = u64(b);
        u64(v175 + 0xC) = v198;
        u64(v175 + 0x14) = v199;
        u64(v175 + 0x1C) = v200;
        uint64_t v202 = u64(b + 0x28);
        u64(v175 + 0x24) = u64(b + 0x20);
        u64(v175 + 0x2C) = v202;
        i32(v175 + 0x34) = v183;
        if (v196 != 0) {
            int32_t v203 = call(f_0030A9F0, 0x2300C8);
            int32_t v207 = i32(self + 0x100);
            int32_t j = 0;
            int32_t v210 = -1;
            if (v207 <= 0) {
                v212 = v175 + 4;
                r277 = f32(self + 0x7C);
            } else {
                Num r211 = f32(v175 + 4);
                v212 = v175 + 4;
                int32_t v213 = j * 0x10;
                for (;;) {
                    int32_t v214 = v213 + self + 0x74;
                    if (frame.sp != v214 + 0xC) {
                        Num r236 = f32(v214 + 0xC);
                        f32(frame.sp) = r236 * r211 + f32(v214 + 0x10) * f32(v212 + 0xC) + f32(v214 + 0x14) * f32(v212 + 0x18);
                        f32(frame.sp + 4) = r236 * f32(v212 + 4) + f32(v214 + 0x10) * f32(v212 + 0x10) + f32(v214 + 0x14) * f32(v212 + 0x1C);
                        f32(frame.sp + 8) = r236 * f32(v212 + 8) + f32(v214 + 0x10) * f32(v212 + 0x14) + f32(v214 + 0x14) * f32(v212 + 0x20);
                    } else {
                        Num r217 = f32(frame.sp);
                        Num r218 = f32(frame.sp + 4);
                        Num r220 = f32(frame.sp + 8);
                        Num r224 = f32(v212 + 4);
                        Num r225 = f32(v212 + 0x1C);
                        Num r226 = f32(v212 + 0x10);
                        Num r230 = f32(v212 + 8);
                        Num r231 = f32(v212 + 0x14);
                        Num r232 = f32(v212 + 0x20);
                        f32(frame.sp) = r217 * r211 + r218 * f32(v212 + 0xC) + r220 * f32(v212 + 0x18);
                        f32(frame.sp + 4) = r217 * r224 + r218 * r226 + r220 * r225;
                        f32(frame.sp + 8) = r217 * r230 + r218 * r231 + r220 * r232;
                    }
                    int32_t v271 = self + v213 + 0x74;
                    if (f32(v203) * f32(frame.sp) + f32(v203 + 4) * f32(frame.sp + 4) + f32(v203 + 8) * f32(frame.sp + 8) < 0.0f) v210 &= ~(1 << (i32(v271 + 0x18) & 0x1F));
                    ++j;
                    v213 = j * 0x10;
                    if (j >= v207) {
                        r277 = f32(self + 0x7C);
                        break;
                    }
                }
            }
            call(f_0030A600, 0x230240, i32(self + 0x74), v212, v210, Num(f32(self + 0x78)), r277);
        }
        if ((i32(self + 0x17C) & 0x80) == 0) {
            call(f_00230820, 0x230270, 0x3D2138, v175);
            v291 = i32(self + 0x17C);
        } else {
            call(f_00230820, 0x23025C, 0x3D213C, v175);
            v291 = i32(self + 0x17C);
        }
        v23 = v291 & 0x40;
        if ((v291 & 2) != 0) {
            call(f_0030B108, 0x23028C, b, Num(f32(self + 0x160)));
            v23 = i32(self + 0x17C) & 0x40;
        }
        if (v23 != 0) v23 = call(f_002283E0, 0x2302A8, i32(self + 0x184), b);
    } else {
        int32_t v14 = i32(self + 0x158);
        if (v14 != 6 && v14 != 0xA && v14 != 9) {
            v23 = call(f_002302C8, 0x22FFE0, self, b);
        } else {
            call(f_002305E0, 0x22FD10, self, b);
            int32_t v36 = call(f_0012E870, 0x22FD20, 0x3C, 0x409050 /* "wall-gob" */);
            int32_t v39 = i32(self + 0x17C);
            if ((v39 & 8) == 0) {
                if ((v39 & 0x20) == 0) {
                    if ((v39 & 1) == 0) {
                        v44 = 0x230680;
                    } else {
                        v44 = 0x230778;
                    }
                } else {
                    v44 = 0x2306E0;
                }
            } else {
                v44 = 0x230690;
            }
            i32(v36) = call(f_0034CE78, 0x22FD78, self + 0x60);
            int32_t v57 = i32(self + 0x74);
            uint64_t v59 = u64(b + 8);
            uint64_t v60 = u64(b + 0x10);
            uint64_t v61 = u64(b + 0x18);
            u64(v36 + 4) = u64(b);
            u64(v36 + 0xC) = v59;
            u64(v36 + 0x14) = v60;
            u64(v36 + 0x1C) = v61;
            uint64_t v63 = u64(b + 0x28);
            u64(v36 + 0x24) = u64(b + 0x20);
            u64(v36 + 0x2C) = v63;
            i32(v36 + 0x34) = v44;
            if (v57 != 0) {
                int32_t v64 = call(f_0030A9F0, 0x22FDF0);
                int32_t v68 = i32(self + 0x100);
                int32_t i = 0;
                int32_t v71 = -1;
                if (v68 <= 0) {
                    v73 = v36 + 4;
                    r138 = f32(self + 0x7C);
                } else {
                    Num r72 = f32(v36 + 4);
                    v73 = v36 + 4;
                    int32_t v74 = i * 0x10;
                    for (;;) {
                        int32_t v75 = v74 + self + 0x74;
                        if (frame.sp != v75 + 0xC) {
                            Num r97 = f32(v75 + 0xC);
                            f32(frame.sp) = r97 * r72 + f32(v75 + 0x10) * f32(v73 + 0xC) + f32(v75 + 0x14) * f32(v73 + 0x18);
                            f32(frame.sp + 4) = r97 * f32(v73 + 4) + f32(v75 + 0x10) * f32(v73 + 0x10) + f32(v75 + 0x14) * f32(v73 + 0x1C);
                            f32(frame.sp + 8) = r97 * f32(v73 + 8) + f32(v75 + 0x10) * f32(v73 + 0x14) + f32(v75 + 0x14) * f32(v73 + 0x20);
                        } else {
                            Num r78 = f32(frame.sp);
                            Num r79 = f32(frame.sp + 4);
                            Num r81 = f32(frame.sp + 8);
                            Num r85 = f32(v73 + 4);
                            Num r86 = f32(v73 + 0x1C);
                            Num r87 = f32(v73 + 0x10);
                            Num r91 = f32(v73 + 8);
                            Num r92 = f32(v73 + 0x14);
                            Num r93 = f32(v73 + 0x20);
                            f32(frame.sp) = r78 * r72 + r79 * f32(v73 + 0xC) + r81 * f32(v73 + 0x18);
                            f32(frame.sp + 4) = r78 * r85 + r79 * r87 + r81 * r86;
                            f32(frame.sp + 8) = r78 * r91 + r79 * r92 + r81 * r93;
                        }
                        int32_t v132 = self + v74 + 0x74;
                        if (f32(v64) * f32(frame.sp) + f32(v64 + 4) * f32(frame.sp + 4) + f32(v64 + 8) * f32(frame.sp + 8) < 0.0f) v71 &= ~(1 << (i32(v132 + 0x18) & 0x1F));
                        ++i;
                        v74 = i * 0x10;
                        if (i >= v68) {
                            r138 = f32(self + 0x7C);
                            break;
                        }
                    }
                }
                call(f_0030A600, 0x22FF68, i32(self + 0x74), v73, v71, Num(f32(self + 0x78)), r138);
            }
            if ((i32(self + 0x17C) & 0x80) == 0) {
                call(f_00230820, 0x22FF98, 0x3D2138, v36);
                v152 = i32(self + 0x17C);
            } else {
                call(f_00230820, 0x22FF84, 0x3D213C, v36);
                v152 = i32(self + 0x17C);
            }
            v23 = v152 & 0x40;
            if ((v152 & 2) != 0) {
                call(f_0030B108, 0x22FFB4, b, Num(f32(self + 0x160)));
                v23 = i32(self + 0x17C) & 0x40;
            }
            if (v23 != 0) v23 = call(f_002283E0, 0x22FFD0, i32(self + 0x184), b);
        }
    }
    return ret(v23);
}
DECOMP_PORT(0022FCA8, 0)

static void decomp_002302C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v12;
    uint64_t v13;
    uint64_t v14;
    uint64_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v24;
    int32_t v27;
    int32_t v28;
    int32_t v32;
    int32_t v47;
    int32_t v49;
    int32_t v52;
    int32_t v53;
    Num r56;
    int32_t v62;
    int32_t v65;
    int32_t v69;
    int32_t v85;
    int32_t v88;
    int32_t v92;
    int32_t v95;
    int32_t v98;
    int32_t v102;
    int32_t v113;
    int32_t v121;
    int32_t v122;
    Num r125;
    v12 = u64(b + 8);
    v13 = u64(b + 0x10);
    v14 = u64(b + 0x18);
    u64(self + 0x120) = u64(b);
    u64(self + 0x128) = v12;
    u64(self + 0x130) = v13;
    u64(self + 0x138) = v14;
    v16 = u64(b + 0x28);
    u64(self + 0x140) = u64(b + 0x20);
    u64(self + 0x148) = v16;
    v17 = i32(b + 0x30);
    if ((v17 & 1) != 0) i32(self + 0x15C) = v17;
    v19 = i32(self + 0x17C);
    if ((v19 & 2) == 0) {
        if ((v19 & 0x10) == 0) {
            v95 = call(f_0012E870, 0x2304F4, 0x50, 0x409090 /* "EWObject" */);
            v98 = i32(self + 0x17C);
            v28 = v95;
            if ((v98 & 8) == 0) {
                if ((v98 & 0x20) == 0) {
                    if ((v98 & 1) == 0) {
                        v102 = 0x230680;
                    } else {
                        v102 = 0x230778;
                    }
                } else {
                    v102 = 0x2306E0;
                }
            } else {
                v102 = 0x230690;
            }
            v113 = v28 + 0x44;
            call(f_00213D60, 0x230554, v28, self + 0x108, self + 0x60);
            v121 = i32(self + 0x74);
            i32(v28) = 0x409718;
            i32(v28 + 0x44) = -1;
            i32(v28 + 0x40) = v102;
            i32(v113 + 4) = 0;
            i32(v113 + 8) = 0;
            if (v121 == 0) goto L3E9;
            v122 = call(f_0034CE78, 0x230588, v121);
            r125 = f32(self + 0x78);
            i32(v28 + 0x44) = v122;
            f32(v113 + 4) = r125;
            f32(v113 + 8) = f32(self + 0x7C);
            goto L2305B0;
        }
        v62 = call(f_0012E870, 0x230440, 0x50, 0x409078 /* "EWFlashingObject" */);
        v65 = i32(self + 0x17C);
        v28 = v62;
        if ((v65 & 8) == 0) {
            if ((v65 & 0x20) == 0) {
                if ((v65 & 1) == 0) {
                    v69 = 0x230680;
                } else {
                    v69 = 0x230778;
                }
            } else {
                v69 = 0x2306E0;
            }
        } else {
            v69 = 0x230690;
        }
        call(f_002139C0, 0x2304A0, v28, self + 0x108, self + 0x60, i32(self + 0x184));
        v47 = v28 + 0x44;
        v85 = i32(self + 0x74);
        i32(v28) = 0x4096B8;
        v52 = self + 0x74;
        i32(v28 + 0x44) = -1;
        i32(v28 + 0x40) = v69;
        i32(v47 + 4) = 0;
        i32(v47 + 8) = 0;
        if (v85 == 0) goto L3E9;
        v88 = call(f_0034CE78, 0x2304D8, v85);
        r56 = f32(v52 + 4);
        i32(v28 + 0x44) = v88;
    } else {
        v24 = call(f_0012E870, 0x230374, 0x58, 0x409060 /* "EWFlammableObject" */);
        v27 = i32(self + 0x17C);
        v28 = v24;
        if ((v27 & 8) == 0) {
            if ((v27 & 0x20) == 0) {
                if ((v27 & 1) == 0) {
                    v32 = 0x230680;
                } else {
                    v32 = 0x230778;
                }
            } else {
                v32 = 0x2306E0;
            }
        } else {
            v32 = 0x230690;
        }
        call(f_00213B98, 0x2303D4, v28, self + 0x108, self + 0x60, i32(self + 0x180));
        v47 = v28 + 0x4C;
        v49 = i32(self + 0x74);
        i32(v28) = 0x4096E8;
        v52 = self + 0x74;
        i32(v28 + 0x4C) = -1;
        i32(v28 + 0x48) = v32;
        i32(v47 + 4) = 0;
        i32(v47 + 8) = 0;
        if (v49 == 0) goto L3E9;
        v53 = call(f_0034CE78, 0x23040C, v49);
        r56 = f32(v52 + 4);
        i32(v28 + 0x4C) = v53;
    }
    f32(v47 + 4) = r56;
    f32(v47 + 8) = f32(v52 + 8);
L2305B0:
    call(f_0030A5F8, 0x2305B8, v28);
    v92 = v28;
    return tail(frame, f_002110D8, v92);
L3E9:
    v92 = v28;
    return tail(frame, f_002110D8, v92);
}
DECOMP_PORT(002302C8, 0)

static void decomp_002305E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 0x158);
    if (v4 == 9) return tail(f_001C1C60, i32(0x3D216C), b, Num(f32(self + 0x160)), Num(f32(self + 0x164)));
    if ((uint32_t)v4 >= (uint32_t)0xA) {
        if (v4 == 0xA) return tail(f_001C1B20, i32(0x3D216C), b, self + 0x160);
    } else if (v4 == 6) return tail(f_001C1240, i32(0x3D216C), b, Num(f32(self + 0x160) * 0.5f), Num(f32(self + 0x164) * 0.5f), Num(f32(self + 0x168) * 0.5f));
    return tail(f_00331DF0, 0x409020 /* "eventwob: unhandled static object subtype %x" */, v4, self);
}
DECOMP_PORT(002305E0, kDiffNoResult)

static void decomp_00230680(void) {
    return ret(-15);
}
DECOMP_PORT(00230680, 0)

static void decomp_00230690(void) {
    Frame frame(0x10);
    int32_t v15;
    int32_t v4 = call(f_002112E8, 0x2306A0, -1);
    int32_t v8 = call(f_00213238, 0x2306A8, v4);
    int32_t v14 = i32(v8 + 0x84) & 1;
    if (i32(0x3D2170) == 0) {
        v15 = v14 != 0;
    } else {
        v15 = v14 ^ 1;
    }
    return ret(v15 == 0 ? 0x21 : 0x11);
}
DECOMP_PORT(00230690, 0)

static void decomp_002306E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x2306F4);
    Num r13 = f32(self + 8);
    int32_t v14 = 1;
    Num r15 = f32(self + 0x24) - f32(v6 + 0x24);
    Num r16 = f32(self);
    Num r17 = f32(self + 4);
    f32(frame.sp) = r15;
    Num r21 = f32(self + 0x28) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r21;
    Num r24 = f32(self + 0x2C) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r24;
    if (!(r15 * r16 + r21 * r17 + r24 * r13 < 0.0f)) v14 = 0;
    return ret_f(r24, v14 == 0 ? 0x21 : 0x11);
}
DECOMP_PORT(002306E0, kDiffFloatRet)

static void decomp_00230778(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x23078C);
    Num r13 = f32(self + 0x18);
    Num r15 = f32(self + 0x24) - f32(v6 + 0x24);
    int32_t v16 = 1;
    f32(frame.sp) = r15;
    Num r20 = f32(self + 0x28) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r20;
    Num r23 = f32(self + 0x2C) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r23;
    Num r25 = f32(self + 0x1C);
    if (!(r15 * r13 + r20 * r25 + r23 * f32(self + 0x20) < 0.0f)) v16 = 0;
    return ret_f(r25, v16 == 0 ? 0x21 : 0x11);
}
DECOMP_PORT(00230778, kDiffFloatRet)

static void decomp_00230818(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0022FC58, self, b);
}
DECOMP_PORT(00230818, 0)

static void decomp_00230820(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    i32(b + 0x38) = v1;
    i32(self) = b;
    return ret(v1);
}
DECOMP_PORT(00230820, kDiffNoResult)

static void decomp_00230830(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r40;
    int32_t v18;
    Num r20;
    Num r12 = call_f(f_0034FA48, 0x230854, self + 0x28);
    Num r16 = call_f(f_0034F620, 0x23085C);
    call(f_00211318, 0x230864);
    v18 = result();
    r20 = result_f();
    Num r21 = r16 * r20;
    Num r22 = f32(self + 0x4C);
    Num r25 = r12 * (r21 * r21);
    if (!(r22 * r22 < r25)) {
        r40 = f32(self + 0x48);
    } else {
        Num r30 = f32(self + 0x48);
        r40 = r30 + -r30 * max(0.0f, min((sqrt(r25) - r22) / 5.0f, 1.0f));
    }
    return ret_f(r40, v18);
}
DECOMP_PORT(00230830, kDiffFloatRet)

static void decomp_002308D8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x44));
}
DECOMP_PORT(002308D8, 0)

static void decomp_002308E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11 = call_at(i32(self + 0x40), 0x230904, self + 4);
    return tail(frame, f_0034BDA8, i32(self + 0x3C), self + 4, -1, v11);
}
DECOMP_PORT(002308E0, 0)

static void decomp_00230930(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00230BD8, 0x230954, self + 0x44, 2);
    return tail(frame, f_002140B0, self, b);
}
DECOMP_PORT(00230930, 0)

static void decomp_00230970(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r40;
    int32_t v18;
    Num r20;
    Num r12 = call_f(f_0034FA48, 0x230994, self + 0x28);
    Num r16 = call_f(f_0034F620, 0x23099C);
    call(f_00211318, 0x2309A4);
    v18 = result();
    r20 = result_f();
    Num r21 = r16 * r20;
    Num r22 = f32(self + 0x54);
    Num r25 = r12 * (r21 * r21);
    if (!(r22 * r22 < r25)) {
        r40 = f32(self + 0x50);
    } else {
        Num r30 = f32(self + 0x50);
        r40 = r30 + -r30 * max(0.0f, min((sqrt(r25) - r22) / 5.0f, 1.0f));
    }
    return ret_f(r40, v18);
}
DECOMP_PORT(00230970, kDiffFloatRet)

static void decomp_00230A18(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x4C));
}
DECOMP_PORT(00230A18, 0)

static void decomp_00230A20(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call_at(i32(self + 0x48), 0x230A3C, self + 4);
    return tail(frame, f_00213640, self, v9);
}
DECOMP_PORT(00230A20, 0)

static void decomp_00230A58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00230BD8, 0x230A7C, self + 0x4C, 2);
    return tail(frame, f_002135F0, self, b);
}
DECOMP_PORT(00230A58, 0)

static void decomp_00230A98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r40;
    int32_t v18;
    Num r20;
    Num r12 = call_f(f_0034FA48, 0x230ABC, self + 0x28);
    Num r16 = call_f(f_0034F620, 0x230AC4);
    call(f_00211318, 0x230ACC);
    v18 = result();
    r20 = result_f();
    Num r21 = r16 * r20;
    Num r22 = f32(self + 0x4C);
    Num r25 = r12 * (r21 * r21);
    if (!(r22 * r22 < r25)) {
        r40 = f32(self + 0x48);
    } else {
        Num r30 = f32(self + 0x48);
        r40 = r30 + -r30 * max(0.0f, min((sqrt(r25) - r22) / 5.0f, 1.0f));
    }
    return ret_f(r40, v18);
}
DECOMP_PORT(00230A98, kDiffFloatRet)

static void decomp_00230B40(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x44));
}
DECOMP_PORT(00230B40, 0)

static void decomp_00230B48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11 = call_at(i32(self + 0x40), 0x230B6C, self + 4);
    return tail(frame, f_0034BDA8, i32(self + 0x3C), self + 4, -1, v11);
}
DECOMP_PORT(00230B48, 0)

static void decomp_00230B98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00230BD8, 0x230BBC, self + 0x44, 2);
    return tail(frame, f_00213588, self, b);
}
DECOMP_PORT(00230B98, 0)

static void decomp_00230BD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self);
    if (v8 != -1) call(f_0034B968, 0x230C04, v8);
    int32_t v14 = b & 1;
    if (v14 == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00230BD8, kDiffNoResult)

static void decomp_00230C38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00213588, self, b);
}
DECOMP_PORT(00230C38, 0)

static void decomp_00230C40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x230C54);
    Num r15 = f32(self + 0x28) - f32(v6 + 0x24);
    f32(frame.sp) = r15;
    Num r18 = f32(self + 0x2C) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r18;
    Num r22 = f32(self + 0x30) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r22;
    return ret_f(r15 * f32(v6 + 0x18) + r18 * f32(v6 + 0x1C) + r22 * f32(v6 + 0x20), v6);
}
DECOMP_PORT(00230C40, kDiffFloatRet)

static void decomp_00230CB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00230CB8, 0)

static void decomp_00230CC0(void) {
    return ret(0);
}
DECOMP_PORT(00230CC0, 0)

static void decomp_00230CC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00230CC8, 0)

static void decomp_00230CD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00230CD0, 0)

static void decomp_00230CD8(void) {
    Frame frame(0x10);
    call(f_00226768, 0x230CEC, 0x409748 /* "track.bsc" */);
    call(f_00216ED0, 0x230CF8, 0x409758 /* "track.bsp" */);
    call(f_00216F60, 0x230D04, 0x409768 /* "track.bpp" */);
    call(f_00215780, 0x230D14, Num(2.0f));
    return tail(frame, f_00214678, 0x409778 /* "track.grf" */);
}
DECOMP_PORT(00230CD8, kDiffNoResult)

static void decomp_00230D28(void) {
    Frame frame(0x10);
    call(f_002149E8, 0x230D38);
    call(f_00227A90, 0x230D40);
    call(f_00217148, 0x230D48);
    return tail(frame, f_002158F0);
}
DECOMP_PORT(00230D28, kDiffNoResult)

static void decomp_00230D58(void) {
    Frame frame(0x10);
    call(f_00217230, 0x230D68, 0);
    if (i32(0x496528) != 0) return tail(frame, f_00227A90);
    return tail(frame, f_00230D28);
}
DECOMP_PORT(00230D58, kDiffNoResult)

static void decomp_00230D88(void) {
    if (i32(0x496528) != 0) return tail(f_00101450);
    return tail(f_00214B68);
}
DECOMP_PORT(00230D88, kDiffNoResult)

static void decomp_00230DA8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x230DBC, 0x496520));
}
DECOMP_PORT(00230DA8, 0)

static void decomp_00230DC8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 8);
    i32(0x496528) = v7;
    if (v7 != 0) {
        call(f_00226768, 0x230E04, 0x409788 /* "ignored" */);
    } else {
        call(f_00230CD8, 0x230DF0);
    }
    call(f_00217230, 0x230E0C, i32(setup_fix(self + 0x9CC)));
    return ret(1);
}
DECOMP_PORT(00230DC8, kDiffNoResult)
