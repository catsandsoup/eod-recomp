// Lists of words and of columns.
// Files: donfont.gtx, uifnt.gtx, a_check.img, a_radio.img, arenacb.gtx, a_cdetect.img, a_caret2.img, donfontsm.gtx, EYCCB.gtx, check.img, radio.img,
// cdetect.img, bnkg.gtx, avianbi.gtx, ariblk-.gtx, caret2.img, euroswhi.gtx, evelyn-h.gtx, garnbr2.gtx, gravr.gtx, euroswhi2.gtx.
// Names it looks up (settings, widgets, parts): StringList, StringListItem, column_wids, column_offs, submenu_item.
// State: 0x3DD620, 0x3D7404, 0x3DD610, 0x3DD5F0, 0x410860, 0x410858.
// Called by: menu_eves, career_choice, career_results, car_viewer, ui_loading, home_challenges, bets, dialogs, town.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"

extern "C" {
void f_001111E8(void), f_0011F9A0(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0020EEC0(void), f_00274048(void);
void f_00274170(void), f_002743B0(void), f_002743F0(void), f_00274E00(void), f_00274F80(void), f_00274FC8(void), f_002750A0(void);
void f_00275108(void), f_00275170(void), f_00275218(void), f_00275298(void), f_00275600(void), f_00278418(void), f_002788F8(void);
void f_00279338(void), f_002795A0(void), f_00279610(void), f_002796F8(void), f_00279768(void), f_00279C70(void), f_00279CF8(void);
void f_00279D28(void), f_0027A1D8(void), f_00331E48(void), f_003A3CC8(void), f_003A5E1C(void), f_003A5FD0(void), f_003A6130(void);
void f_003A7068(void), f_003A72D8(void), f_003A738C(void), f_003A778C(void), f_003A78A0(void), f_003A7C70(void);
}

using namespace decomp_lang;

// StringListInit
static void decomp_00273790(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(self) = i32(frame.sp);
    i32(self + 4) = i32(frame.sp + 4);
    i32(self + 8) = 0;
    i32(self + 0x10) = call(f_0012E7D0, 0x2737F0, i32(frame.sp) * 4, 0x410780 /* "StringList" */);
    i32(frame.sp + 8) = 0;
    for (;;) {
        if (i32(frame.sp + 8) >= i32(frame.sp)) return ret(self);
        int32_t v36 = i32(frame.sp + 8);
        int32_t v39 = i32(self + 0x10);
        i32(v36 * 4 + v39) = call(f_0012E7D0, 0x273844, i32(frame.sp + 4) + 1, 0x410790 /* "StringListItem" */);
        i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
    }
}
DECOMP_PORT(00273790, 0)

// StringListDestroy
static void decomp_00273890(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = 0;
    for (;;) {
        if (i32(frame.sp + 4) >= i32(self)) {
            if (i32(self + 0x10) != 0) call(f_0012DC38, 0x273940, i32(self + 0x10));
            int32_t v18 = i32(frame.sp) & 1;
            if (v18 != 0) v18 = call(f_0012DC30, 0x273964, self);
            return ret(v18);
        }
        if (i32(i32(frame.sp + 4) * 4 + i32(self + 0x10)) != 0) call(f_0012DC38, 0x27390C, i32(i32(frame.sp + 4) * 4 + i32(self + 0x10)));
        i32(frame.sp + 4) = i32(frame.sp + 4) + 1;
    }
}
DECOMP_PORT(00273890, 0)

// StringListAdd
static void decomp_00273988(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    int32_t v12 = i32(self + 8) < i32(self);
    if (v12 != 0) {
        call(f_003A7C70, 0x2739E4, i32(i32(self + 8) * 4 + i32(self + 0x10)), i32(frame.sp), i32(self + 4));
        i8(i32(self + 4) + i32(i32(self + 8) * 4 + i32(self + 0x10)) - 1) = 0;
        i8(i32(i32(self + 8) * 4 + i32(self + 0x10)) + i32(self + 4)) = u8(frame.sp + 4);
        i32(self + 8) = i32(self + 8) + 1;
        v12 = call(f_00279D28, 0x273A4C, self);
    }
    return ret(v12);
}
DECOMP_PORT(00273988, kDiffNoResult)

// StringListAt
static void decomp_00273A88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    if (i32(frame.sp) >= 0 && i32(frame.sp) < i32(self + 8)) {
        if (i32(frame.sp + 4) != 0) i32(i32(frame.sp + 4)) = i8(i32(i32(frame.sp) * 4 + i32(self + 0x10)) + i32(self + 4));
        v29 = i32(i32(frame.sp) * 4 + i32(self + 0x10));
    } else {
        if (i32(frame.sp + 4) != 0) i32(i32(frame.sp + 4)) = 0;
        v29 = 0;
    }
    return ret(v29);
}
DECOMP_PORT(00273A88, 0)

// StringListRemove
static void decomp_00273B50(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    i32(frame.sp) = b;
    if (i32(frame.sp) >= 0 && i32(frame.sp) < i32(self + 8)) {
        i32(frame.sp + 4) = i32(frame.sp);
        for (;;) {
            if (i32(frame.sp + 4) + 1 >= i32(self + 8)) {
                i32(self + 8) = i32(self + 8) - 1;
                v21 = call(f_00279D28, 0x273C20, self);
                break;
            }
            call(f_003A778C, 0x273BF4, i32(i32(frame.sp + 4) * 4 + i32(self + 0x10)), i32(i32(frame.sp + 4) * 4 + i32(self + 0x10) + 4));
            i32(frame.sp + 4) = i32(frame.sp + 4) + 1;
        }
    } else {
        v21 = call(f_00331E48, 0x273C3C, 0x4107C8 /* "Entry %d does not exist" */, i32(frame.sp));
    }
    return ret(v21);
}
DECOMP_PORT(00273B50, 0)

// StringListCompare
static void decomp_00273C58(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v29;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = i32(i32(frame.sp));
    i32(frame.sp + 0xC) = i32(i32(frame.sp + 4));
    i8(frame.sp + 0x10) = u8(i32(frame.sp + 8) + i32(0x3D7404));
    i8(frame.sp + 0x11) = u8(i32(frame.sp + 0xC) + i32(0x3D7404));
    if (i8(frame.sp + 0x10) != i8(frame.sp + 0x11)) {
        v29 = i8(frame.sp + 0x10) - i8(frame.sp + 0x11);
    } else {
        v29 = call(f_003A72D8, 0x273CD8, i32(frame.sp + 8), i32(frame.sp + 0xC));
    }
    return ret(v29);
}
DECOMP_PORT(00273C58, 0)

// StringListSort
static void decomp_00273D20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(0x3D7404) = i32(self + 4);
    return ret(call(f_003A6130, 0x273D60, i32(self + 0x10), i32(self + 8), 4, 0x273C58));
}
DECOMP_PORT(00273D20, kDiffNoResult)

// FormatAndCall
static void decomp_00273D80(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    i32(frame.sp) = self;
    u64(frame.sp + 0xA0) = c;
    u64(frame.sp + 0xA8) = d;
    u64(frame.sp + 0xB0) = e;
    u64(frame.sp + 0xB8) = f;
    u64(frame.sp + 0xC0) = g;
    u64(frame.sp + 0xC8) = h;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = frame.sp + 0xA0;
    i32(frame.sp + 0xC) = i32(frame.sp);
    for (;;) {
        call(f_003A778C, 0x273E00, i32(frame.sp + 0xC), i32(frame.sp + 4));
        int32_t length = call(f_003A78A0, 0x273E0C, i32(frame.sp + 4));
        i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + length + 1;
        int32_t v36 = i32(frame.sp + 8);
        i32(frame.sp + 8) = v36 + 8;
        i32(frame.sp + 4) = i32(v36);
        if (i32(frame.sp + 4) == 0) {
            int32_t v43 = i32(frame.sp + 0xC);
            i8(v43) = 0;
            return ret(v43);
        }
    }
}
DECOMP_PORT(00273D80, kDiffNoResult)

// UITableInit
static void decomp_00273E88(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    i32(self + 0xC) = i32(frame.sp);
    i32(self + 8) = 0;
    i32(self + 4) = i32(frame.sp + 4);
    i32(self + 0x18) = call(f_0012E7D0, 0x273EEC, i32(frame.sp + 4) * 4, 0x4107E0 /* "column_wids" */);
    i32(self + 0x1C) = call(f_0012E7D0, 0x273F10, i32(frame.sp + 4) * 4, 0x4107F0 /* "column_offs" */);
    i32(self + 0x10) = i32(frame.sp);
    i32(self + 0x2C) = -1;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0x55495442;
    i32(self + 0x14) = 0;
    i32(frame.sp + 0xC) = 0;
    for (;;) {
        if (i32(frame.sp + 0xC) >= i32(frame.sp + 4)) {
            i32(self) = call(f_0012E7D0, 0x274004, i32(frame.sp) * i32(self + 0x14), 0x410800 /* "UITable:buf" */);
            call(f_00274048, 0x274014, self);
            return ret(self);
        }
        i32(i32(frame.sp + 0xC) * 4 + i32(self + 0x18)) = i32(i32(frame.sp + 0xC) * 4 + i32(frame.sp + 8));
        i32(i32(frame.sp + 0xC) * 4 + i32(self + 0x1C)) = i32(self + 0x14);
        i32(self + 0x14) = i32(self + 0x14) + i32(i32(frame.sp + 0xC) * 4 + i32(self + 0x18)) + 1;
        i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
    }
}
DECOMP_PORT(00273E88, 0)

// UITableClear
static void decomp_00274048(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x274080, i32(self), 0, i32(self + 0xC) * i32(self + 0x14));
    i32(self + 8) = 0;
    i32(self + 0x20) = 0;
    int32_t v19 = i32(self + 0x24);
    i32(self + 0x24) = v19 + 1;
    return ret(v19);
}
DECOMP_PORT(00274048, kDiffNoResult)

// UITableDestroy
static void decomp_002740B0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    if (i32(self + 0x18) != 0) call(f_0012DC38, 0x2740E4, i32(self + 0x18));
    if (i32(self + 0x1C) != 0) call(f_0012DC38, 0x274104, i32(self + 0x1C));
    if (i32(self) != 0) call(f_0012DC38, 0x274124, i32(self));
    int32_t v25 = i32(frame.sp) & 1;
    if (v25 != 0) v25 = call(f_0012DC30, 0x274148, self);
    return ret(v25);
}
DECOMP_PORT(002740B0, kDiffNoResult)

// UITableCell
static void decomp_00274170(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = i32(frame.sp) * i32(self + 0x14) + i32(self) + i32(i32(frame.sp + 4) * 4 + i32(self + 0x1C));
    return ret(i32(frame.sp + 8));
}
DECOMP_PORT(00274170, 0)

// UITableGet
static void decomp_002741E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    i32(frame.sp + 0xC) = call(f_00274170, 0x274218, self, i32(frame.sp), i32(frame.sp + 4));
    if (i32(frame.sp + 8) != 0) i32(i32(frame.sp + 8)) = i8(i32(frame.sp + 0xC));
    return ret(i32(frame.sp + 0xC) + 1);
}
DECOMP_PORT(002741E0, 0)

// UITableSet
static void decomp_00274268(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    i32(frame.sp + 0xC) = e;
    i32(frame.sp + 0x10) = call(f_00274170, 0x2742A4, self, i32(frame.sp), i32(frame.sp + 4));
    if (i32(self + 8) < i32(frame.sp) + 1) i32(self + 8) = i32(frame.sp) + 1;
    i32(frame.sp + 0x14) = i32(i32(frame.sp + 4) * 4 + i32(self + 0x18));
    i8(i32(frame.sp + 0x10)) = u8(frame.sp + 0xC);
    call(f_003A7C70, 0x274310, i32(frame.sp + 0x10) + 1, i32(frame.sp + 8), i32(frame.sp + 0x14));
    i8(i32(frame.sp + 0x10) + i32(frame.sp + 0x14)) = 0;
    int32_t v43 = i32(self + 0x24);
    i32(self + 0x24) = v43 + 1;
    return ret(v43);
}
DECOMP_PORT(00274268, kDiffNoResult)

// UITableSetRowsShown
static void decomp_00274348(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(self + 0x10) = i32(frame.sp);
    i32(self + 0x24) = i32(self + 0x24) + 1;
    int32_t v12 = i32(self + 0x2C);
    if (v12 >= 0) v12 = call(f_002743F0, 0x274394, self, i32(self + 0x2C));
    return ret(v12);
}
DECOMP_PORT(00274348, kDiffNoResult)

// UITableSetFirstRow
static void decomp_002743B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(self + 0x20) = i32(frame.sp);
    i32(self + 0x24) = i32(self + 0x24) + 1;
    return ret(self);
}
DECOMP_PORT(002743B0, kDiffNoResult)

// UITableShowRow
static void decomp_002743F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(self + 0x24) = i32(self + 0x24) + 1;
    i32(self + 0x2C) = i32(frame.sp);
    return ret(call(f_002743B0, 0x274440, self, quotient(i32(frame.sp), i32(self + 0x10))));
}
DECOMP_PORT(002743F0, kDiffNoResult)

// UITableRowUp
static void decomp_00274460(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = i32(frame.sp);
    if (i32(i32(frame.sp + 4) + 0x20) > 0) call(f_002743B0, 0x2744A8, i32(frame.sp + 4), i32(i32(frame.sp + 4) + 0x20) - 1);
    return ret(0);
}
DECOMP_PORT(00274460, 0)

// UITablePageDown
static void decomp_002744D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = i32(frame.sp);
    int32_t v10 = call(f_00279610, 0x274500, i32(frame.sp + 4));
    int32_t v15 = call(f_002795A0, 0x274510, i32(frame.sp + 4));
    i32(frame.sp + 8) = quotient(v10 + v15 - 1, call(f_002795A0, 0x274520, i32(frame.sp + 4)));
    if (i32(i32(frame.sp + 4) + 0x20) + 1 < i32(frame.sp + 8)) call(f_002743B0, 0x27456C, i32(frame.sp + 4), i32(i32(frame.sp + 4) + 0x20) + 1);
    return ret(0);
}
DECOMP_PORT(002744D0, 0)

// FileNameFromPath
static void decomp_00274598(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = i32(frame.sp);
    for (;;) {
        if (i8(i32(frame.sp + 8)) == 0) {
            call(f_003A738C, 0x274628, i32(frame.sp + 8), i32(frame.sp + 4));
            int32_t length = call(f_003A78A0, 0x274634, i32(frame.sp + 4));
            int32_t v22 = length + i32(frame.sp + 8);
            i8(v22 + 1) = 0;
            return ret(v22);
        }
        for (;;) {
            i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
            if (i8(i32(frame.sp + 8)) == 0) {
                i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
                break;
            }
        }
    }
}
DECOMP_PORT(00274598, kDiffNoResult)

// TextNextWord
static void decomp_00274668(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = i32(frame.sp);
    i32(frame.sp + 8) = 0;
    for (;;) {
        i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
        for (;;) {
            int32_t v9 = i32(frame.sp + 4);
            int32_t v10 = i8(v9);
            i32(frame.sp + 4) = v9 + 1;
            if (v10 == 0) {
                if (i8(i32(frame.sp + 4)) != 0) break;
                return ret(i32(frame.sp + 8));
            }
        }
    }
}
DECOMP_PORT(00274668, 0)

// NamedCountsAdd
static void decomp_00274708(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    call(f_003A778C, 0x274750, self + i32(self + 0x120) * 0x24 + 4, i32(frame.sp));
    int32_t v24 = i32(self + 0x120);
    i32(self + v24 * 0x24) = i32(frame.sp + 4);
    i32(self + 0x120) = v24 + 1;
    return ret(call(f_00279CF8, 0x274784, self));
}
DECOMP_PORT(00274708, 0)

// SubmenuItemsInit
static void decomp_002747A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(self + 4) = i32(frame.sp);
    i32(self) = call(f_0012E7D0, 0x2747F0, i32(frame.sp) * 0x28, 0x410810 /* "submenu_item" */);
    i32(self + 8) = 0;
    return ret(self);
}
DECOMP_PORT(002747A8, 0)

// SubmenuItemsDestroy
static void decomp_00274828(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    if (i32(self) != 0) call(f_0012DC38, 0x27485C, i32(self));
    int32_t v15 = i32(frame.sp) & 1;
    if (v15 != 0) v15 = call(f_0012DC30, 0x274880, self);
    return ret(v15);
}
DECOMP_PORT(00274828, 0)

// SubmenuItemsAdd
static void decomp_002748A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    int32_t v12 = i32(self + 8);
    i32(frame.sp + 0xC) = i32(self) + v12 * 0x28;
    i32(self + 8) = v12 + 1;
    call(f_003A778C, 0x274900, i32(frame.sp + 0xC), i32(frame.sp));
    i32(i32(frame.sp + 0xC) + 0x20) = i32(frame.sp + 4);
    int32_t v27 = i32(frame.sp + 0xC);
    i32(v27 + 0x24) = i32(frame.sp + 8);
    return ret(v27);
}
DECOMP_PORT(002748A8, 0)

// SubmenuItemsAt
static void decomp_00274938(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    return ret(i32(frame.sp) * 0x28 + i32(self));
}
DECOMP_PORT(00274938, 0)

// DecimalNumberSourceInit
static void decomp_00274980(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    i32(frame.sp) = b;
    f32(frame.sp + 4) = x0;
    f32(frame.sp + 8) = x1;
    f32(frame.sp + 0xC) = x2;
    f32(frame.sp + 0x10) = x3;
    f32(frame.sp + 0x14) = x4;
    call(f_00279768, 0x2749BC, self);
    i32(self) = 0x410A68;
    i32(self + 0x18) = i32(frame.sp);
    f32(self + 4) = f32(frame.sp + 4);
    f32(self + 8) = f32(frame.sp + 8);
    f32(self + 0xC) = f32(frame.sp + 0x10);
    f32(self + 0x10) = f32(frame.sp + 0x14);
    i32(self + 0x1C) = 0;
    f32(frame.sp + 0x18) = f32(frame.sp + 0xC);
    for (;;) {
        if (!(0.001f < f32(frame.sp + 0x18) - to_float(to_int(f32(frame.sp + 0x18)))) || i32(self + 0x1C) >= 4) {
            f32(self + 0x14) = f32(frame.sp + 0xC) / (f32(frame.sp + 8) - f32(frame.sp + 4));
            return ret(self);
        }
        i32(self + 0x1C) = i32(self + 0x1C) + 1;
        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) * 10.0f;
    }
}
DECOMP_PORT(00274980, kDiffNoResult)

// DecimalNumberSourceGetText
static void decomp_00274AD0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    uint64_t v23 = call_wide(f_003A3CC8, 0x274B30, Num((f32(self + 8) - f32(self + 4)) * f32(i32(self + 0x18)) + f32(self + 4) + 0.0004f));
    return ret(call(f_003A7068, 0x274B4C, i32(frame.sp), 0x410820 /* "%1.*f" */, i32(self + 0x1C), v23));
}
DECOMP_PORT(00274AD0, 0)

// DecimalNumberSourceGetFraction
static void decomp_00274B68(void) {
    const int32_t self = arg(0);
    return ret_f((f32(i32(self + 0x18)) - f32(self + 0xC)) / (f32(self + 0x10) - f32(self + 0xC)), self);
}
DECOMP_PORT(00274B68, kDiffFloatRet)

// DecimalNumberSourceSetFraction
static void decomp_00274BB8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    f32(frame.sp) = x0;
    Num r21 = call_f(f_00279338, 0x274C04, self, Num((f32(self + 0x10) - f32(self + 0xC)) * f32(frame.sp) + f32(self + 0xC)), Num(f32(self + 0x14)));
    int32_t v22 = i32(self + 0x18);
    f32(v22) = r21;
    return ret_f(r21, v22);
}
DECOMP_PORT(00274BB8, kDiffFloatRet)

// WholeNumberSourceGetText
static void decomp_00274C28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    return ret(call(f_003A7068, 0x274C60, i32(frame.sp), i32(self + 0x10), i32(i32(self + 4))));
}
DECOMP_PORT(00274C28, 0)

// UiStyleByKind
static void decomp_00274C80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    if (i32(frame.sp + 4) >= 3) i32(frame.sp + 4) = 1;
    return ret(i32(i32(frame.sp) * 4 + i32(frame.sp + 4) * 0x10 + 0x4A1850));
}
DECOMP_PORT(00274C80, 0)

// LayoutItemFill
static void decomp_00274CF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    // reads register 2 on entry: v32
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = e;
    i32(frame.sp + 0x14) = f;
    i32(frame.sp + 0x18) = g;
    i32(i32(frame.sp)) = i32(frame.sp + 0x10);
    i32(i32(frame.sp + 8)) = i32(frame.sp + 0x10) + i32(frame.sp + 0x18) - 0x1A;
    int32_t v19 = i32(frame.sp + 0x18);
    i32(i32(frame.sp + 4)) = i32(frame.sp + 0x10) + ((v19 + (int32_t)((uint32_t)(v19 >> 0x1F) >> 0x1F)) >> 1);
    i32(i32(frame.sp + 0xC)) = i32(frame.sp + 0x14) + 4;
    return;
}
DECOMP_PORT(00274CF8, kDiffNoResult)

// UiServiceRace
static void decomp_00274E00(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_0011F9A0, 0x274E18);
    if (v5 != 0) v5 = call(f_0020EEC0, 0x274E28);
    return ret(v5);
}
DECOMP_PORT(00274E00, kDiffNoResult)

// UiServiceRaceStep
static void decomp_00274E40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    call(f_00274E00, 0x274E5C);
    return ret(0);
}
DECOMP_PORT(00274E40, 0)

// LabelListInit
static void decomp_00274E80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    i32(frame.sp + 0xC) = e;
    i32(self) = i32(frame.sp);
    i32(self + 4) = i32(frame.sp + 4);
    i32(self + 0x10) = i32(frame.sp + 8);
    i32(self + 8) = i32(frame.sp + 8);
    for (;;) {
        if (i32(self + 8) >= 5) {
            i32(self + 0x14) = i32(frame.sp + 0xC);
            i32(self + 0xC) = 0;
            i32(self + 0x18) = 0;
            return ret(self);
        }
        i32(self + 8) = i32(self + 8) + i32(self + 0x10);
    }
}
DECOMP_PORT(00274E80, 0)

// LabelListDestroy
static void decomp_00274F20(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    int32_t v10 = i32(frame.sp) & 1;
    if (v10 != 0) v10 = call(f_0012DC30, 0x274F58, self);
    return ret(v10);
}
DECOMP_PORT(00274F20, 0)

// LabelListValue
static void decomp_00274F80(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0xC) * 4 + i32(self)));
}
DECOMP_PORT(00274F80, 0)

// LabelListLabel
static void decomp_00274FC8(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0xC) * 4 + i32(self + 4)));
}
DECOMP_PORT(00274FC8, 0)

// LabelListNext
static void decomp_00275010(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = i32(self + 0xC) + 1;
    if (i32(self + 0xC) >= i32(self + 0x10)) i32(self + 0xC) = 0;
    return ret(self);
}
DECOMP_PORT(00275010, kDiffNoResult)

// LabelListPrevious
static void decomp_00275058(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = i32(self + 0xC) - 1;
    if (i32(self + 0xC) < 0) i32(self + 0xC) = i32(self + 0x10) - 1;
    return ret(self);
}
DECOMP_PORT(00275058, kDiffNoResult)

// LabelListSetIndex
static void decomp_002750A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(self + 0xC) = i32(frame.sp);
    for (;;) {
        if (i32(self + 0xC) < i32(self + 0x10)) return ret(self);
        i32(self + 0xC) = i32(self + 0xC) - i32(self + 0x10);
    }
}
DECOMP_PORT(002750A0, kDiffNoResult)

// LabelListIndexAfter
static void decomp_00275108(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = i32(self + 0xC) + i32(frame.sp);
    return ret(call(f_00275170, 0x275144, self, i32(frame.sp + 4)));
}
DECOMP_PORT(00275108, 0)

// LabelListWrap
static void decomp_00275170(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = i32(frame.sp);
    for (;;) {
        if (i32(frame.sp + 4) >= i32(self + 8)) {
            i32(frame.sp + 4) = i32(frame.sp + 4) - i32(self + 8);
        } else {
            for (;;) {
                if (i32(frame.sp + 4) >= 0) return ret(i32(frame.sp + 4));
                i32(frame.sp + 4) = i32(frame.sp + 4) + i32(self + 8);
            }
        }
    }
}
DECOMP_PORT(00275170, 0)

// LabelListValueAt
static void decomp_00275218(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = i32(self + 0xC);
    call(f_002750A0, 0x27524C, self, i32(frame.sp));
    i32(frame.sp + 8) = call(f_00274F80, 0x275258, self);
    call(f_002750A0, 0x27526C, self, i32(frame.sp + 4));
    return ret(i32(frame.sp + 8));
}
DECOMP_PORT(00275218, 0)

// LabelListLabelAt
static void decomp_00275298(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = i32(self + 0xC);
    call(f_002750A0, 0x2752CC, self, i32(frame.sp));
    i32(frame.sp + 8) = call(f_00274FC8, 0x2752D8, self);
    call(f_002750A0, 0x2752EC, self, i32(frame.sp + 4));
    return ret(i32(frame.sp + 8));
}
DECOMP_PORT(00275298, 0)

// LabelListValueAfter
static void decomp_00275318(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = call(f_00275108, 0x275344, self, i32(frame.sp));
    return ret(call(f_00275218, 0x275358, self, i32(frame.sp + 4)));
}
DECOMP_PORT(00275318, 0)

// LabelListLabelAfter
static void decomp_00275388(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = call(f_00275108, 0x2753B4, self, i32(frame.sp));
    return ret(call(f_00275298, 0x2753C8, self, i32(frame.sp + 4)));
}
DECOMP_PORT(00275388, 0)

// LabelListReset
static void decomp_002753F8(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0;
    return ret(self);
}
DECOMP_PORT(002753F8, 0)

// ItemRowsInit
static void decomp_00275420(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(frame.sp) = b;
    i32(frame.sp + 4) = c;
    i32(frame.sp + 8) = d;
    i32(frame.sp + 0xC) = 0;
    for (;;) {
        if (i32(frame.sp + 0xC) >= i32(frame.sp + 4)) {
            i32(self + 0x40) = i32(frame.sp + 4);
            i32(self + 0x44) = i32(frame.sp + 8);
            return ret(self);
        }
        call(f_003A778C, 0x275498, self + i32(frame.sp + 0xC) * 0x10, i32(i32(frame.sp + 0xC) * 4 + i32(frame.sp)));
        i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
    }
}
DECOMP_PORT(00275420, 0)

// ItemRowsDestroy
static void decomp_002754E8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    i32(self + 0x40) = 0;
    int32_t v10 = i32(frame.sp) & 1;
    if (v10 != 0) v10 = call(f_0012DC30, 0x275524, self);
    return ret(v10);
}
DECOMP_PORT(002754E8, kDiffNoResult)

// ItemRowsCount
static void decomp_00275548(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x40));
}
DECOMP_PORT(00275548, 0)

// ItemRowsExtra
static void decomp_00275580(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x44));
}
DECOMP_PORT(00275580, 0)

// ItemRowsAt
static void decomp_002755B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = b;
    return ret(self + i32(frame.sp) * 0x10);
}
DECOMP_PORT(002755B8, 0)

// UiStyleOfFile
static void decomp_00275600(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v13;
    i32(frame.sp) = self;
    int32_t v10 = i32(0x410860);
    u64(frame.sp + 0x10) = u64(0x410858);
    i32(frame.sp + 0x18) = v10;
    i32(frame.sp + 0x20) = 0;
    for (;;) {
        if ((uint32_t)i32(frame.sp + 0x20) >= (uint32_t)3) {
            v13 = 0;
            break;
        }
        if (call(f_003A72D8, 0x275680, i32(frame.sp + i32(frame.sp + 0x20) * 4 + 0x10), i32(frame.sp)) == 0) {
            v13 = 1;
            break;
        }
        i32(frame.sp + 0x20) = i32(frame.sp + 0x20) + 1;
    }
    return ret(v13);
}
DECOMP_PORT(00275600, 0)

// UiStylesMake
static void decomp_002756D0(void) {
    Frame frame(0xF20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2173;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = call(f_0027A1D8, 0x275710, 0xFF, 0, 0xFF, 0);
    i32(frame.sp + 0x10) = call(f_0027A1D8, 0x275730, 0, 0, 0, 0);
    i32(frame.sp + 0x14) = 0x1A;
    if (i32(frame.sp) != 1) {
        i32(frame.sp + 0xEC0) = 0x410938 /* "donfont.gtx" */;
        i32(frame.sp + 0x18) = call(f_0027A1D8, 0x276D14, 0x3F, 0xFF, 1, 1);
        call(f_003A5FD0, 0x276D34, frame.sp + 0x770, 0, 0x48);
        i32(frame.sp + 0x770) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0x774) = 25.0f;
        i32(frame.sp + 0x778) = 0x14;
        i32(frame.sp + 0x77C) = call(f_0027A1D8, 0x276D6C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x780) = call(f_0027A1D8, 0x276D88, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0x784) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x788) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x78C) = call(f_0027A1D8, 0x276DB4, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x790) = 3;
        i32(frame.sp + 0x798) = call(f_0027A1D8, 0x276DD8, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x79C) = call(f_0027A1D8, 0x276DF4, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x7A0) = i32(frame.sp + 0x18);
        i32(frame.sp + 0x7A4) = i32(frame.sp + 0x18);
        i32(frame.sp + 0x7A8) = 4;
        i32(frame.sp + 0x7AC) = 3;
        call(f_003A5FD0, 0x276E30, frame.sp + 0x7B8, 0, 0x48);
        i32(frame.sp + 0x7B8) = 0x410848 /* "uifnt.gtx" */;
        f32(frame.sp + 0x7BC) = 1.0f;
        i32(frame.sp + 0x7C0) = 0x21;
        i32(frame.sp + 0x7C4) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x7C8) = -1;
        i32(frame.sp + 0x7CC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7D0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7D4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x7D8) = 0x20;
        i32(frame.sp + 0x7DC) = 0x11;
        i32(frame.sp + 0x7E0) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x7E4) = -1;
        i32(frame.sp + 0x7E8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7EC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7F0) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x7F4) = 0x20;
        i32(frame.sp + 0x7F8) = 0x11;
        i32(frame.sp + 0x7FC) = 0x410948 /* "a_check.img" */;
        call(f_003A5FD0, 0x276EF8, frame.sp + 0x800, 0, 0x48);
        i32(frame.sp + 0x800) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0x804) = 1.0f;
        i32(frame.sp + 0x808) = 0x21;
        i32(frame.sp + 0x80C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x810) = -1;
        i32(frame.sp + 0x814) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x818) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x81C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x820) = 0x22;
        i32(frame.sp + 0x824) = 0x1D;
        i32(frame.sp + 0x828) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x82C) = -1;
        i32(frame.sp + 0x830) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x834) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x838) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x83C) = 0x22;
        i32(frame.sp + 0x840) = 0x1D;
        i32(frame.sp + 0x844) = 0x410958 /* "a_radio.img" */;
        call(f_003A5FD0, 0x276FBC, frame.sp + 0x848, 0, 0x48);
        i32(frame.sp + 0x848) = 0x410838 /* "arenacb.gtx" */;
        i32(frame.sp + 0x850) = 9;
        i32(frame.sp + 0x854) = call(f_0027A1D8, 0x276FE8, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x858) = call(f_0027A1D8, 0x277004, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0x85C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x860) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x864) = call(f_0027A1D8, 0x277030, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x870) = call(f_0027A1D8, 0x27704C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0x874) = call(f_0027A1D8, 0x277068, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0x878) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x87C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x880) = 4;
        call(f_003A5FD0, 0x27709C, frame.sp + 0x890, 0, 0x48);
        i32(frame.sp + 0x890) = 0x410838 /* "arenacb.gtx" */;
        f32(frame.sp + 0x894) = 20.0f;
        i32(frame.sp + 0x898) = 9;
        i32(frame.sp + 0x89C) = call(f_0027A1D8, 0x2770D8, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x8A0) = call(f_0027A1D8, 0x2770F4, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0x8A4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8A8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8AC) = call(f_0027A1D8, 0x277120, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x8B8) = call(f_0027A1D8, 0x27713C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0x8BC) = call(f_0027A1D8, 0x277158, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0x8C0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8C4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8C8) = 4;
        call(f_003A5FD0, 0x27718C, frame.sp + 0x8D8, 0, 0x48);
        i32(frame.sp + 0x8D8) = 0x410848 /* "uifnt.gtx" */;
        f32(frame.sp + 0x8DC) = 1.0f;
        i32(frame.sp + 0x8E0) = 0x14;
        i32(frame.sp + 0x8E4) = (int32_t)0xFF00FF00u;
        i32(frame.sp + 0x8E8) = (int32_t)colours::cyan();
        i32(frame.sp + 0x8EC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8F0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8F4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x8F8) = 0x17;
        i32(frame.sp + 0x8FC) = 8;
        i32(frame.sp + 0x900) = (int32_t)colours::blue();
        i32(frame.sp + 0x904) = (int32_t)colours::cyan();
        i32(frame.sp + 0x908) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x90C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x910) = (int32_t)colours::dark_grey();
        i32(frame.sp + 0x914) = 0x17;
        i32(frame.sp + 0x918) = 8;
        call(f_003A5FD0, 0x27726C, frame.sp + 0x920, 0, 0x48);
        i32(frame.sp + 0x920) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0x924) = 1.0f;
        i32(frame.sp + 0x928) = 0x24;
        i32(frame.sp + 0x92C) = -1;
        i32(frame.sp + 0x930) = -1;
        i32(frame.sp + 0x934) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x938) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x93C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x940) = 0x30;
        i32(frame.sp + 0x944) = 0x11;
        i32(frame.sp + 0x948) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x94C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x950) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x954) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x958) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x95C) = 0x30;
        i32(setup_fix(frame.sp + 0x960)) = 0x11;
        i32(setup_fix(frame.sp + 0x964)) = setup_fix(0x410968 /* "a_cdetect.img" */);
        call(f_003A5FD0, 0x277330, setup_fix(frame.sp + 0x968), 0, 0x48);
        i32(setup_fix(frame.sp + 0x968)) = i32(frame.sp + 0xEC0);
        f32(setup_fix(frame.sp + 0x96C)) = 18.0f;
        i32(setup_fix(frame.sp + 0x970)) = 9;
        i32(setup_fix(frame.sp + 0x974)) = call(f_0027A1D8, 0x277368, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(setup_fix(frame.sp + 0x978)) = call(f_0027A1D8, 0x277384, 0xE6, 0x96, 0x96, 0x96);
        i32(setup_fix(frame.sp + 0x97C)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x980)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x984)) = (int32_t)0xFF000000u;
        i32(setup_fix(frame.sp + 0x988)) = 6;
        i32(setup_fix(frame.sp + 0x990)) = call(f_0027A1D8, 0x2773C0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(setup_fix(frame.sp + 0x994)) = call(f_0027A1D8, 0x2773DC, 0xE6, 0x96, 0x96, 0x96);
        i32(setup_fix(frame.sp + 0x998)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x99C)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x9A0)) = 4;
        i32(setup_fix(frame.sp + 0x9A4)) = 6;
        call(f_003A5FD0, 0x277418, setup_fix(frame.sp + 0x9B0), 0, 0x48);
        i32(setup_fix(frame.sp + 0x9B0)) = 0x410848 /* "uifnt.gtx" */;
        f32(setup_fix(frame.sp + 0x9B4)) = 20.0f;
        i32(setup_fix(frame.sp + 0x9B8)) = 0x41;
        i32(setup_fix(frame.sp + 0x9BC)) = call(f_0027A1D8, 0x277454, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(setup_fix(frame.sp + 0x9C0)) = call(f_0027A1D8, 0x277470, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(setup_fix(frame.sp + 0x9C4)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x9C8)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x9CC)) = call(f_0027A1D8, 0x27749C, 0xE6, 0x96, 0x96, 0x96);
        i32(setup_fix(frame.sp + 0x9D4)) = 2;
        i32(setup_fix(frame.sp + 0x9D8)) = call(f_0027A1D8, 0x2774C0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(setup_fix(frame.sp + 0x9DC)) = call(f_0027A1D8, 0x2774DC, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(setup_fix(frame.sp + 0x9E0)) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x9E4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x9E8) = call(f_0027A1D8, 0x277508, 0xE6, 0x96, 0x96, 0x96);
        i32(frame.sp + 0x9F0) = 2;
        call(f_003A5FD0, 0x27752C, frame.sp + 0x9F8, 0, 0x48);
        i32(frame.sp + 0x9F8) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0x9FC) = 24.0f;
        i32(frame.sp + 0xA00) = 0xA;
        i32(frame.sp + 0xA04) = -1;
        i32(frame.sp + 0xA08) = -256;
        i32(frame.sp + 0xA0C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA10) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA14) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xA20) = (int32_t)0xFF00FF00u;
        i32(frame.sp + 0xA24) = -256;
        i32(frame.sp + 0xA28) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA2C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA30) = (int32_t)0xFF000000u;
        call(f_003A5FD0, 0x2775C4, frame.sp + 0xA40, 0, 0x48);
        i32(frame.sp + 0xA40) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xA44) = 24.0f;
        i32(frame.sp + 0xA48) = 9;
        i32(frame.sp + 0xA4C) = -1;
        i32(frame.sp + 0xA50) = -256;
        i32(frame.sp + 0xA54) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA58) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA5C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xA68) = -256;
        i32(frame.sp + 0xA6C) = -256;
        i32(frame.sp + 0xA70) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA74) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA78) = 4;
        call(f_003A5FD0, 0x27765C, frame.sp + 0xA88, 0, 0x48);
        i32(frame.sp + 0xA88) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xA8C) = 30.0f;
        i32(frame.sp + 0xA90) = 9;
        i32(frame.sp + 0xA94) = call(f_0027A1D8, 0x277694, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xA98) = -256;
        i32(frame.sp + 0xA9C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAA0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAA4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xAA8) = 5;
        i32(frame.sp + 0xAAC) = 4;
        i32(frame.sp + 0xAB0) = call(f_0027A1D8, 0x2776E4, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xAB4) = -256;
        i32(frame.sp + 0xAB8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xABC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAC0) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xAC4) = 2;
        i32(frame.sp + 0xAC8) = 4;
        call(f_003A5FD0, 0x277734, frame.sp + 0xAD0, 0, 0x48);
        i32(frame.sp + 0xAD0) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xAD4) = 24.0f;
        i32(frame.sp + 0xAD8) = 9;
        i32(frame.sp + 0xADC) = call(f_0027A1D8, 0x27776C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xAE0) = call(f_0027A1D8, 0x277788, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xAE4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAE8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAEC) = call(f_0027A1D8, 0x2777B4, 0x64, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xAF8) = call(f_0027A1D8, 0x2777D0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xAFC) = call(f_0027A1D8, 0x2777EC, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xB00) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB04) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB08) = 4;
        call(f_003A5FD0, 0x277820, frame.sp + 0xB18, 0, 0x48);
        i32(frame.sp + 0xB18) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xB1C) = 1.0f;
        i32(frame.sp + 0xB20) = 0x21;
        i32(frame.sp + 0xB24) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB28) = -1;
        i32(frame.sp + 0xB2C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB30) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB34) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xB38) = 0x14;
        i32(frame.sp + 0xB3C) = 0xD;
        i32(frame.sp + 0xB40) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB44) = -1;
        i32(frame.sp + 0xB48) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB4C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB50) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xB54) = 0x14;
        i32(frame.sp + 0xB58) = 0xD;
        i32(frame.sp + 0xB5C) = 0x410948 /* "a_check.img" */;
        call(f_003A5FD0, 0x2778E4, frame.sp + 0xB60, 0, 0x48);
        i32(frame.sp + 0xB60) = 0x410848 /* "uifnt.gtx" */;
        f32(frame.sp + 0xB64) = 24.0f;
        i32(frame.sp + 0xB68) = 0xC;
        i32(frame.sp + 0xB6C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB70) = -1;
        i32(frame.sp + 0xB74) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB78) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB7C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB84) = 2;
        i32(frame.sp + 0xB88) = call(f_0027A1D8, 0x27795C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xB8C) = call(f_0027A1D8, 0x277978, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xB90) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB94) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB98) = 4;
        i32(frame.sp + 0xBA0) = 2;
        call(f_003A5FD0, 0x2779B4, frame.sp + 0xBA8, 0, 0x48);
        i32(frame.sp + 0xBA8) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xBAC) = 30.0f;
        i32(frame.sp + 0xBB0) = 0xC;
        i32(frame.sp + 0xBB4) = call(f_0027A1D8, 0x2779EC, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xBB8) = -1;
        i32(frame.sp + 0xBBC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBC0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBC4) = call(f_0027A1D8, 0x277A24, 0xE6, 0x96, 0x96, 0x96);
        i32(frame.sp + 0xBCC) = 2;
        i32(frame.sp + 0xBD0) = call(f_0027A1D8, 0x277A48, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xBD4) = call(f_0027A1D8, 0x277A64, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xBD8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBDC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBE0) = 4;
        i32(frame.sp + 0xBE8) = 2;
        call(f_003A5FD0, 0x277AA0, frame.sp + 0xBF0, 0, 0x48);
        i32(frame.sp + 0xBF0) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xBF4) = 1.0f;
        i32(frame.sp + 0xBF8) = 9;
        i32(frame.sp + 0xBFC) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC00) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC04) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC08) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC18) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC1C) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC20) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC24) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC2C) = 2;
        i32(frame.sp + 0xC30) = 2;
        i32(frame.sp + 0xC34) = setup_fix(0x410978 /* "a_caret2.img" */);
        call(f_003A5FD0, 0x277B34, frame.sp + 0xC38, 0, 0x48);
        i32(frame.sp + 0xC38) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xC3C) = 32.0f;
        i32(frame.sp + 0xC40) = 0x11;
        i32(frame.sp + 0xC44) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC48) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC4C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC50) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC54) = 4;
        i32(frame.sp + 0xC58) = 0x23;
        i32(frame.sp + 0xC5C) = 0xF;
        i32(frame.sp + 0xC60) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC64) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC68) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC6C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC70) = 4;
        i32(frame.sp + 0xC74) = 0x23;
        i32(frame.sp + 0xC78) = 0x10;
        call(f_003A5FD0, 0x277BDC, frame.sp + 0xC80, 0, 0x48);
        i32(frame.sp + 0xC80) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xC84) = 25.0f;
        i32(frame.sp + 0xC88) = 9;
        i32(frame.sp + 0xC8C) = call(f_0027A1D8, 0x277C14, 0x3C, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xC90) = call(f_0027A1D8, 0x277C30, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xC94) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC98) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCA8) = call(f_0027A1D8, 0x277C5C, 0xFF, 0xFF, 0xFF, 0);
        i32(frame.sp + 0xCAC) = call(f_0027A1D8, 0x277C78, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xCB0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCB4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCB8) = 2;
        call(f_003A5FD0, 0x277CAC, frame.sp + 0xCC8, 0, 0x48);
        i32(frame.sp + 0xCC8) = setup_fix(0x410988 /* "donfontsm.gtx" */);
        f32(frame.sp + 0xCCC) = -1.0f;
        i32(frame.sp + 0xCD0) = 9;
        i32(frame.sp + 0xCD4) = call(f_0027A1D8, 0x277CE8, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xCD8) = call(f_0027A1D8, 0x277D04, 0x96, 0xC8, 0xC8, 0xC8);
        i32(frame.sp + 0xCDC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCE0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCE4) = call(f_0027A1D8, 0x277D30, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xCF0) = call(f_0027A1D8, 0x277D4C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xCF4) = call(f_0027A1D8, 0x277D68, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xCF8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCFC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD00) = 4;
        call(f_003A5FD0, 0x277D9C, frame.sp + 0xD10, 0, 0x48);
        i32(frame.sp + 0xD10) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xD14) = 1.0f;
        i32(frame.sp + 0xD18) = 0xC;
        i32(frame.sp + 0xD1C) = call(f_0027A1D8, 0x277DD4, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD20) = call(f_0027A1D8, 0x277DF0, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD24) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD28) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD38) = call(f_0027A1D8, 0x277E1C, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD3C) = call(f_0027A1D8, 0x277E38, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD40) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD44) = i32(frame.sp + 0x10);
        call(f_003A5FD0, 0x277E64, frame.sp + 0xD58, 0, 0x48);
        i32(frame.sp + 0xD58) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xD5C) = 1.0f;
        i32(frame.sp + 0xD60) = 9;
        i32(frame.sp + 0xD64) = call(f_0027A1D8, 0x277E9C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xD68) = call(f_0027A1D8, 0x277EB8, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xD6C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD70) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD74) = 2;
        i32(frame.sp + 0xD80) = call(f_0027A1D8, 0x277EEC, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD84) = call(f_0027A1D8, 0x277F08, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD88) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD8C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD90) = 2;
        call(f_003A5FD0, 0x277F3C, frame.sp + 0xDA0, 0, 0x48);
        i32(frame.sp + 0xDA0) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xDA4) = 24.0f;
        i32(frame.sp + 0xDA8) = 9;
        i32(frame.sp + 0xDAC) = call(f_0027A1D8, 0x277F74, 0x28, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDB0) = call(f_0027A1D8, 0x277F90, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDB4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDB8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDBC) = (int32_t)0xFF545454u;
        i32(frame.sp + 0xDC8) = call(f_0027A1D8, 0x277FC8, 0x28, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDCC) = call(f_0027A1D8, 0x277FE4, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xDD0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDD4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDD8) = (int32_t)0xFF545454u;
        call(f_003A5FD0, 0x27801C, frame.sp + 0xDE8, 0, 0x48);
        i32(frame.sp + 0xDE8) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xDEC) = 20.0f;
        i32(frame.sp + 0xDF0) = 9;
        i32(frame.sp + 0xDF4) = call(f_0027A1D8, 0x278054, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDF8) = call(f_0027A1D8, 0x278070, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xDFC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE00) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE10) = call(f_0027A1D8, 0x27809C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xE14) = call(f_0027A1D8, 0x2780B8, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xE18) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE1C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE20) = 2;
        call(f_003A5FD0, 0x2780EC, frame.sp + 0xE30, 0, 0x48);
        i32(frame.sp + 0xE30) = 0x410848 /* "uifnt.gtx" */;
        f32(frame.sp + 0xE34) = 22.0f;
        i32(frame.sp + 0xE38) = 0xC;
        i32(frame.sp + 0xE3C) = call(f_0027A1D8, 0x278128, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xE40) = call(f_0027A1D8, 0x278144, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xE44) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE48) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE4C) = call(f_0027A1D8, 0x278170, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xE58) = call(f_0027A1D8, 0x27818C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xE5C) = call(f_0027A1D8, 0x2781A8, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xE60) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE64) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE68) = 4;
        call(f_003A5FD0, 0x2781DC, frame.sp + 0xE78, 0, 0x48);
        i32(frame.sp + 0xE78) = i32(frame.sp + 0xEC0);
        f32(frame.sp + 0xE7C) = 24.0f;
        i32(frame.sp + 0xE80) = 0xA;
        i32(frame.sp + 0xE84) = -1;
        i32(frame.sp + 0xE88) = -256;
        i32(frame.sp + 0xE8C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE90) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE98) = 6;
        i32(frame.sp + 0xEA0) = call(f_0027A1D8, 0x278244, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xEA4) = -1;
        i32(frame.sp + 0xEA8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xEAC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xEB0) = 4;
        i32(frame.sp + 0xEB4) = 6;
        call(f_003A5E1C, 0x278290, frame.sp + 0x20, frame.sp + 0x770, 0x750);
        i32(frame.sp + 0xEC4) = 0;
        for (;;) {
            if (i32(frame.sp + 0xEC4) >= 0x1A) break;
            call(f_003A5E1C, 0x2782EC, i32(frame.sp + 0xEC4) * 0x48 + i32(frame.sp + 4), i32(frame.sp + 0xEC4) * 0x48 + frame.sp + 0x20, 0x48);
            i32(frame.sp + 0xEC4) = i32(frame.sp + 0xEC4) + 1;
        }
    } else {
        i32(frame.sp + 0x18) = 0x410848 /* "uifnt.gtx" */;
        call(f_003A5FD0, 0x275774, frame.sp + 0x770, 0, 0x48);
        i32(frame.sp + 0x770) = 0x410868 /* "EYCCB.gtx" */;
        f32(frame.sp + 0x774) = 25.0f;
        i32(frame.sp + 0x778) = 9;
        i32(frame.sp + 0x77C) = call(f_0027A1D8, 0x2757B0, 0x3C, 0, 0, 0);
        i32(frame.sp + 0x780) = call(f_0027A1D8, 0x2757CC, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0x784) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x788) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x798) = call(f_0027A1D8, 0x2757F8, 0xFF, 0xFF, 0xFF, 0);
        i32(frame.sp + 0x79C) = call(f_0027A1D8, 0x275814, 0xFF, 0, 0, 0);
        i32(frame.sp + 0x7A0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7A4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7A8) = 2;
        call(f_003A5FD0, 0x275848, frame.sp + 0x7B8, 0, 0x48);
        i32(frame.sp + 0x7B8) = i32(frame.sp + 0x18);
        f32(frame.sp + 0x7BC) = 1.0f;
        i32(frame.sp + 0x7C0) = 0x21;
        i32(frame.sp + 0x7C4) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x7C8) = -1;
        i32(frame.sp + 0x7CC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7D0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7D4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x7D8) = 0x20;
        i32(frame.sp + 0x7DC) = 0x11;
        i32(frame.sp + 0x7E0) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x7E4) = -1;
        i32(frame.sp + 0x7E8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7EC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x7F0) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x7F4) = 0x20;
        i32(frame.sp + 0x7F8) = 0x11;
        i32(frame.sp + 0x7FC) = 0x410878 /* "check.img" */;
        call(f_003A5FD0, 0x27590C, frame.sp + 0x800, 0, 0x48);
        i32(frame.sp + 0x800) = i32(frame.sp + 0x18);
        f32(frame.sp + 0x804) = 1.0f;
        i32(frame.sp + 0x808) = 0x21;
        i32(frame.sp + 0x80C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x810) = -1;
        i32(frame.sp + 0x814) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x818) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x81C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x820) = 0x22;
        i32(frame.sp + 0x824) = 0x1D;
        i32(frame.sp + 0x828) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x82C) = -1;
        i32(frame.sp + 0x830) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x834) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x838) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x83C) = 0x22;
        i32(frame.sp + 0x840) = 0x1D;
        i32(frame.sp + 0x844) = 0x410888 /* "radio.img" */;
        call(f_003A5FD0, 0x2759D0, frame.sp + 0x848, 0, 0x48);
        i32(frame.sp + 0x848) = 0x410838 /* "arenacb.gtx" */;
        i32(frame.sp + 0x850) = 9;
        i32(frame.sp + 0x854) = call(f_0027A1D8, 0x2759FC, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x858) = call(f_0027A1D8, 0x275A18, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0x85C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x860) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x864) = call(f_0027A1D8, 0x275A44, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0x870) = call(f_0027A1D8, 0x275A60, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0x874) = call(f_0027A1D8, 0x275A7C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0x878) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x87C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x880) = 4;
        call(f_003A5FD0, 0x275AB0, frame.sp + 0x890, 0, 0x48);
        i32(frame.sp + 0x890) = i32(frame.sp + 0x18);
        f32(frame.sp + 0x894) = 0.8f;
        i32(frame.sp + 0x898) = 9;
        i32(frame.sp + 0x89C) = -1;
        i32(frame.sp + 0x8A0) = -1;
        i32(frame.sp + 0x8A4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8A8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8AC) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x8B0) = 4;
        i32(frame.sp + 0x8B4) = -3;
        i32(frame.sp + 0x8B8) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x8BC) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x8C0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8C4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8C8) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x8CC) = 4;
        i32(frame.sp + 0x8D0) = -3;
        call(f_003A5FD0, 0x275B6C, frame.sp + 0x8D8, 0, 0x48);
        i32(frame.sp + 0x8D8) = i32(frame.sp + 0x18);
        f32(frame.sp + 0x8DC) = 1.0f;
        i32(frame.sp + 0x8E0) = 0x14;
        i32(frame.sp + 0x8E4) = (int32_t)0xFF00FF00u;
        i32(frame.sp + 0x8E8) = (int32_t)colours::cyan();
        i32(frame.sp + 0x8EC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8F0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x8F4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x8F8) = 0x17;
        i32(frame.sp + 0x8FC) = 8;
        i32(frame.sp + 0x900) = (int32_t)colours::blue();
        i32(frame.sp + 0x904) = (int32_t)colours::cyan();
        i32(frame.sp + 0x908) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x90C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x910) = (int32_t)colours::dark_grey();
        i32(frame.sp + 0x914) = 0x17;
        i32(frame.sp + 0x918) = 8;
        call(f_003A5FD0, 0x275C48, frame.sp + 0x920, 0, 0x48);
        i32(frame.sp + 0x920) = i32(frame.sp + 0x18);
        f32(frame.sp + 0x924) = 1.0f;
        i32(frame.sp + 0x928) = 0x24;
        i32(frame.sp + 0x92C) = -1;
        i32(frame.sp + 0x930) = -1;
        i32(frame.sp + 0x934) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x938) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x93C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x940) = 0x30;
        i32(frame.sp + 0x944) = 0x11;
        i32(frame.sp + 0x948) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x94C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0x950) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x954) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x958) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x95C) = 0x30;
        i32(setup_fix(frame.sp + 0x960)) = 0x11;
        i32(setup_fix(frame.sp + 0x964)) = 0x410898 /* "cdetect.img" */;
        call(f_003A5FD0, 0x275D0C, setup_fix(frame.sp + 0x968), 0, 0x48);
        i32(setup_fix(frame.sp + 0x968)) = 0x4108A8 /* "bnkg.gtx" */;
        f32(setup_fix(frame.sp + 0x96C)) = 18.0f;
        i32(setup_fix(frame.sp + 0x970)) = 9;
        i32(setup_fix(frame.sp + 0x974)) = call(f_0027A1D8, 0x275D48, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(setup_fix(frame.sp + 0x978)) = call(f_0027A1D8, 0x275D64, 0xE6, 0x96, 0x96, 0x96);
        i32(setup_fix(frame.sp + 0x97C)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x980)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x984)) = (int32_t)0xFF000000u;
        i32(setup_fix(frame.sp + 0x988)) = 6;
        i32(setup_fix(frame.sp + 0x990)) = call(f_0027A1D8, 0x275DA0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(setup_fix(frame.sp + 0x994)) = call(f_0027A1D8, 0x275DBC, 0xE6, 0x96, 0x96, 0x96);
        i32(setup_fix(frame.sp + 0x998)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x99C)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x9A0)) = call(f_0027A1D8, 0x275DE8, 0xFF, 0xB0, 0xB6, 0xD6);
        i32(setup_fix(frame.sp + 0x9A4)) = 6;
        call(f_003A5FD0, 0x275E0C, setup_fix(frame.sp + 0x9B0), 0, 0x48);
        i32(setup_fix(frame.sp + 0x9B0)) = i32(frame.sp + 0x18);
        f32(setup_fix(frame.sp + 0x9B4)) = 1.0f;
        i32(setup_fix(frame.sp + 0x9B8)) = 9;
        i32(setup_fix(frame.sp + 0x9BC)) = -1;
        i32(setup_fix(frame.sp + 0x9C0)) = -256;
        i32(setup_fix(frame.sp + 0x9C4)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x9C8)) = i32(frame.sp + 0x10);
        i32(setup_fix(frame.sp + 0x9CC)) = (int32_t)0xFF000000u;
        i32(setup_fix(frame.sp + 0x9D8)) = (int32_t)0xFF00FF00u;
        i32(setup_fix(frame.sp + 0x9DC)) = -256;
        i32(setup_fix(frame.sp + 0x9E0)) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x9E4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0x9E8) = (int32_t)0xFF000000u;
        call(f_003A5FD0, 0x275EA4, frame.sp + 0x9F8, 0, 0x48);
        i32(frame.sp + 0x9F8) = i32(frame.sp + 0x18);
        f32(frame.sp + 0x9FC) = 24.0f;
        i32(frame.sp + 0xA00) = 0xA;
        i32(frame.sp + 0xA04) = -1;
        i32(frame.sp + 0xA08) = -256;
        i32(frame.sp + 0xA0C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA10) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA14) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xA20) = (int32_t)0xFF00FF00u;
        i32(frame.sp + 0xA24) = -256;
        i32(frame.sp + 0xA28) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA2C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA30) = (int32_t)0xFF000000u;
        call(f_003A5FD0, 0x275F3C, frame.sp + 0xA40, 0, 0x48);
        i32(frame.sp + 0xA40) = 0x4108B8 /* "avianbi.gtx" */;
        f32(frame.sp + 0xA44) = 20.0f;
        i32(frame.sp + 0xA48) = 9;
        i32(frame.sp + 0xA4C) = call(f_0027A1D8, 0x275F78, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xA50) = call(f_0027A1D8, 0x275F94, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xA54) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA58) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA68) = call(f_0027A1D8, 0x275FC0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xA6C) = call(f_0027A1D8, 0x275FDC, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xA70) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA74) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xA78) = 4;
        call(f_003A5FD0, 0x276010, frame.sp + 0xA88, 0, 0x48);
        i32(frame.sp + 0xA88) = i32(frame.sp + 0x18);
        f32(frame.sp + 0xA8C) = 30.0f;
        i32(frame.sp + 0xA90) = 9;
        i32(frame.sp + 0xA94) = call(f_0027A1D8, 0x276048, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xA98) = -256;
        i32(frame.sp + 0xA9C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAA0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAA4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xAA8) = 5;
        i32(frame.sp + 0xAAC) = 4;
        i32(frame.sp + 0xAB0) = call(f_0027A1D8, 0x276098, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xAB4) = -256;
        i32(frame.sp + 0xAB8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xABC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAC0) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xAC4) = 2;
        i32(frame.sp + 0xAC8) = 4;
        call(f_003A5FD0, 0x2760E8, frame.sp + 0xAD0, 0, 0x48);
        i32(frame.sp + 0xAD0) = 0x4108A8 /* "bnkg.gtx" */;
        f32(frame.sp + 0xAD4) = 26.0f;
        i32(frame.sp + 0xAD8) = 9;
        i32(frame.sp + 0xADC) = call(f_0027A1D8, 0x276124, 0xFF, 0x6B, 0x25, 0x25);
        i32(frame.sp + 0xAE0) = call(f_0027A1D8, 0x276140, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xAE4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAE8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xAEC) = (int32_t)0xFF545454u;
        i32(frame.sp + 0xAF8) = call(f_0027A1D8, 0x276178, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xAFC) = call(f_0027A1D8, 0x276194, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xB00) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB04) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB08) = (int32_t)0xFF545454u;
        call(f_003A5FD0, 0x2761CC, frame.sp + 0xB18, 0, 0x48);
        i32(frame.sp + 0xB18) = i32(frame.sp + 0x18);
        f32(frame.sp + 0xB1C) = 1.0f;
        i32(frame.sp + 0xB20) = 0x21;
        i32(frame.sp + 0xB24) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB28) = -1;
        i32(frame.sp + 0xB2C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB30) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB34) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xB38) = 0x14;
        i32(frame.sp + 0xB3C) = 0xD;
        i32(frame.sp + 0xB40) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB44) = -1;
        i32(frame.sp + 0xB48) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB4C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB50) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xB54) = 0x14;
        i32(frame.sp + 0xB58) = 0xD;
        i32(frame.sp + 0xB5C) = 0x410878 /* "check.img" */;
        call(f_003A5FD0, 0x276290, frame.sp + 0xB60, 0, 0x48);
        i32(frame.sp + 0xB60) = 0x4108C8 /* "ariblk-.gtx" */;
        f32(frame.sp + 0xB64) = 24.0f;
        i32(frame.sp + 0xB68) = 0xC;
        i32(frame.sp + 0xB6C) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xB70) = -1;
        i32(frame.sp + 0xB74) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB78) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB7C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xB84) = 2;
        i32(frame.sp + 0xB88) = call(f_0027A1D8, 0x276304, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xB8C) = call(f_0027A1D8, 0x276320, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xB90) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB94) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xB98) = 4;
        i32(frame.sp + 0xBA0) = 2;
        call(f_003A5FD0, 0x27635C, frame.sp + 0xBA8, 0, 0x48);
        i32(frame.sp + 0xBA8) = 0x4108C8 /* "ariblk-.gtx" */;
        f32(frame.sp + 0xBAC) = 24.0f;
        i32(frame.sp + 0xBB0) = 0xC;
        i32(frame.sp + 0xBB4) = (int32_t)0xFFA8A8A8u;
        i32(frame.sp + 0xBB8) = -1;
        i32(frame.sp + 0xBBC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBC0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBC4) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xBCC) = 2;
        i32(frame.sp + 0xBD0) = call(f_0027A1D8, 0x2763D0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xBD4) = call(f_0027A1D8, 0x2763EC, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xBD8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBDC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xBE0) = 4;
        i32(frame.sp + 0xBE8) = 2;
        call(f_003A5FD0, 0x276428, frame.sp + 0xBF0, 0, 0x48);
        i32(frame.sp + 0xBF0) = i32(frame.sp + 0x18);
        f32(frame.sp + 0xBF4) = 1.0f;
        i32(frame.sp + 0xBF8) = 9;
        i32(frame.sp + 0xBFC) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC00) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC04) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC08) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC18) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC1C) = i32(frame.sp + 0xC);
        i32(frame.sp + 0xC20) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC24) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC2C) = 2;
        i32(frame.sp + 0xC30) = 2;
        i32(frame.sp + 0xC34) = 0x4108D8 /* "caret2.img" */;
        call(f_003A5FD0, 0x2764BC, frame.sp + 0xC38, 0, 0x48);
        i32(frame.sp + 0xC38) = 0x4108E8 /* "euroswhi.gtx" */;
        f32(frame.sp + 0xC3C) = 30.0f;
        i32(frame.sp + 0xC40) = 0x11;
        i32(frame.sp + 0xC44) = call(f_0027A1D8, 0x2764F8, 0x50, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xC48) = call(f_0027A1D8, 0x276514, 0x50, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xC4C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC50) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC58) = 0x23;
        i32(frame.sp + 0xC5C) = 0xF;
        i32(frame.sp + 0xC60) = call(f_0027A1D8, 0x276550, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xC64) = call(f_0027A1D8, 0x27656C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xC68) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC6C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC70) = 4;
        i32(frame.sp + 0xC74) = 0x23;
        i32(frame.sp + 0xC78) = 0xF;
        call(f_003A5FD0, 0x2765B0, frame.sp + 0xC80, 0, 0x48);
        i32(frame.sp + 0xC80) = 0x410868 /* "EYCCB.gtx" */;
        f32(frame.sp + 0xC84) = 25.0f;
        i32(frame.sp + 0xC88) = 9;
        i32(frame.sp + 0xC8C) = call(f_0027A1D8, 0x2765EC, 0x3C, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xC90) = call(f_0027A1D8, 0x276608, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xC94) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xC98) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCA8) = call(f_0027A1D8, 0x276634, 0xFF, 0xFF, 0xFF, 0);
        i32(frame.sp + 0xCAC) = call(f_0027A1D8, 0x276650, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xCB0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCB4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCB8) = 2;
        call(f_003A5FD0, 0x276684, frame.sp + 0xCC8, 0, 0x48);
        i32(frame.sp + 0xCC8) = 0x4108F8 /* "evelyn-h.gtx" */;
        f32(frame.sp + 0xCCC) = 1.0f;
        i32(frame.sp + 0xCD0) = 0xC;
        i32(frame.sp + 0xCD4) = call(f_0027A1D8, 0x2766C0, 0xD0, 0, 0, 0);
        i32(frame.sp + 0xCD8) = call(f_0027A1D8, 0x2766DC, 0xD0, 0, 0, 0);
        i32(frame.sp + 0xCDC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCE0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCF0) = call(f_0027A1D8, 0x276708, 0xD0, 0, 0, 0);
        i32(frame.sp + 0xCF4) = call(f_0027A1D8, 0x276724, 0xD0, 0, 0, 0);
        i32(frame.sp + 0xCF8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xCFC) = i32(frame.sp + 0x10);
        call(f_003A5FD0, 0x276750, frame.sp + 0xD10, 0, 0x48);
        i32(frame.sp + 0xD10) = 0x410908 /* "garnbr2.gtx" */;
        f32(frame.sp + 0xD14) = 28.0f;
        i32(frame.sp + 0xD18) = 0xC;
        i32(frame.sp + 0xD1C) = call(f_0027A1D8, 0x27678C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xD20) = call(f_0027A1D8, 0x2767A8, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xD24) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD28) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD2C) = call(f_0027A1D8, 0x2767D4, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xD38) = call(f_0027A1D8, 0x2767F0, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xD3C) = call(f_0027A1D8, 0x27680C, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xD40) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD44) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD48) = 4;
        call(f_003A5FD0, 0x276840, frame.sp + 0xD58, 0, 0x48);
        i32(frame.sp + 0xD58) = 0x410918 /* "gravr.gtx" */;
        f32(frame.sp + 0xD5C) = 1.0f;
        i32(frame.sp + 0xD60) = 9;
        i32(frame.sp + 0xD64) = call(f_0027A1D8, 0x27687C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xD68) = call(f_0027A1D8, 0x276898, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xD6C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD70) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD74) = 2;
        i32(frame.sp + 0xD80) = call(f_0027A1D8, 0x2768CC, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD84) = call(f_0027A1D8, 0x2768E8, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xD88) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD8C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xD90) = 2;
        call(f_003A5FD0, 0x27691C, frame.sp + 0xDA0, 0, 0x48);
        i32(frame.sp + 0xDA0) = 0x4108A8 /* "bnkg.gtx" */;
        f32(frame.sp + 0xDA4) = 26.0f;
        i32(frame.sp + 0xDA8) = 9;
        i32(frame.sp + 0xDAC) = call(f_0027A1D8, 0x276958, 0xFF, 0x6B, 0x25, 0x25);
        i32(frame.sp + 0xDB0) = call(f_0027A1D8, 0x276974, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xDB4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDB8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDBC) = (int32_t)0xFF545454u;
        i32(frame.sp + 0xDC8) = call(f_0027A1D8, 0x2769AC, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDCC) = call(f_0027A1D8, 0x2769C8, 0xFF, 0, 0, 0);
        i32(frame.sp + 0xDD0) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDD4) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xDD8) = (int32_t)0xFF545454u;
        call(f_003A5FD0, 0x276A00, frame.sp + 0xDE8, 0, 0x48);
        i32(frame.sp + 0xDE8) = 0x410928 /* "euroswhi2.gtx" */;
        f32(frame.sp + 0xDEC) = 18.0f;
        i32(frame.sp + 0xDF0) = 0x11;
        i32(frame.sp + 0xDF4) = call(f_0027A1D8, 0x276A3C, 0x50, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDF8) = call(f_0027A1D8, 0x276A58, 0x50, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xDFC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE00) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE08) = 0x23;
        i32(frame.sp + 0xE0C) = 0xF;
        i32(frame.sp + 0xE10) = call(f_0027A1D8, 0x276A94, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xE14) = call(f_0027A1D8, 0x276AB0, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xE18) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE1C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE20) = 4;
        i32(frame.sp + 0xE24) = 0x23;
        i32(frame.sp + 0xE28) = 0xF;
        call(f_003A5FD0, 0x276AF4, frame.sp + 0xE30, 0, 0x48);
        i32(frame.sp + 0xE30) = i32(frame.sp + 0x18);
        f32(frame.sp + 0xE34) = 22.0f;
        i32(frame.sp + 0xE38) = 0xC;
        i32(frame.sp + 0xE3C) = call(f_0027A1D8, 0x276B2C, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xE40) = call(f_0027A1D8, 0x276B48, 0x5C, 0x3F, 0x12, 0);
        i32(frame.sp + 0xE44) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE48) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE4C) = call(f_0027A1D8, 0x276B74, 0xFF, 0xFF, 0xFF, 0xFF);
        i32(frame.sp + 0xE58) = call(f_0027A1D8, 0x276B90, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xE5C) = call(f_0027A1D8, 0x276BAC, 0xFF, 0xFF, 0xD0, 0x3F);
        i32(frame.sp + 0xE60) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE64) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE68) = 4;
        call(f_003A5FD0, 0x276BE0, frame.sp + 0xE78, 0, 0x48);
        i32(frame.sp + 0xE78) = i32(frame.sp + 0x18);
        f32(frame.sp + 0xE7C) = 24.0f;
        i32(frame.sp + 0xE80) = 0xA;
        i32(frame.sp + 0xE84) = -1;
        i32(frame.sp + 0xE88) = -256;
        i32(frame.sp + 0xE8C) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE90) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xE94) = (int32_t)0xFF000000u;
        i32(frame.sp + 0xEA0) = (int32_t)0xFFFF0000u;
        i32(frame.sp + 0xEA4) = -1;
        i32(frame.sp + 0xEA8) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xEAC) = i32(frame.sp + 0x10);
        i32(frame.sp + 0xEB0) = (int32_t)0xFF000000u;
        call(f_003A5E1C, 0x276C78, frame.sp + 0x20, frame.sp + 0x770, 0x750);
        i32(frame.sp + 0xEC0) = 0;
        for (;;) {
            if (i32(frame.sp + 0xEC0) >= 0x1A) break;
            call(f_003A5E1C, 0x276CD4, i32(frame.sp + 0xEC0) * 0x48 + i32(frame.sp + 4), i32(frame.sp + 0xEC0) * 0x48 + frame.sp + 0x20, 0x48);
            i32(frame.sp + 0xEC0) = i32(frame.sp + 0xEC0) + 1;
        }
    }
    i32(frame.sp + 0xEC4) = 0;
    for (;;) {
        v2173 = i32(frame.sp + 0xEC4);
        if (v2173 >= 0x1A) return ret(v2173);
        if (i32(frame.sp) == 0) {
            if (call(f_00275600, 0x27834C, i32(i32(frame.sp + 0xEC4) * 0x48 + i32(frame.sp + 4))) == 0) i32(i32(frame.sp + 0xEC4) * 0x48 + i32(frame.sp + 4)) = 0x410838 /* "arenacb.gtx" */;
            i32(i32(frame.sp + 0xEC4) * 0x48 + i32(frame.sp + 4) + 0x44) = 0;
        }
        i32(frame.sp + 0xEC4) = i32(frame.sp + 0xEC4) + 1;
    }
}
DECOMP_PORT(002756D0, kDiffNoResult)

// TestPageDestroy
static void decomp_002783C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_001111E8, 0x2783F8, self, b));
}
DECOMP_PORT(002783C8, 0)

// DecimalNumberSourceDestroy
static void decomp_00278418(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_002796F8, 0x278448, self, b));
}
DECOMP_PORT(00278418, 0)

// UiListsStaticEnd
static void decomp_00278468(void) {
    Frame frame(0x30);
    int32_t v9 = 0x4A1780;
    for (;;) {
        v9 -= 0x18;
        call_at(i32(i32(v9 + 0x14) + 8), 0x2784D0, v9, 0);
        if (v9 == 0x4A1600) {
            call(f_002788F8, 0x278524, 0x4A1790, 2);
            return ret(call(f_00278418, 0x278538, 0x4A1798, 2));
        }
    }
}
DECOMP_PORT(00278468, 0)

// TestPageInit
static void decomp_00278558(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00279C70, 0x27857C, self);
    i32(self + 0x14) = setup_fix(0x4109D8);
    return ret(self);
}
DECOMP_PORT(00278558, kDiffNoResult)
