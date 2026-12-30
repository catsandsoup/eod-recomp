#!/usr/bin/env python3
"""Static recompiler: MIPS R5900 (PS2 EE) machine code -> C.

Reads build/functions.json (from analyze.py) and writes:
  <out>/funcs.h        prototypes for every recompiled function
  <out>/rec_NNN.c      function bodies
  <out>/table.c        address -> function lookup table (indirect calls)

Every EE function becomes `void f_XXXXXXXX(void)` operating on the global
CPU state `g_ee` declared in runtime/include/ee.h.  Semantics of the more
involved instructions live in inline helpers in ee.h so that the generated
code stays readable and the behaviour can be tuned in one place.
"""
import argparse
import json
import hashlib
import os
import sys

import rabbitizer as rz

sys.path.insert(0, os.path.dirname(__file__))
from elf import Elf  # noqa: E402

rz.config.pseudos_enablePseudos = False
CAT = rz.InstrCategory.R5900
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def sx16(v):
    return v - 0x10000 if v & 0x8000 else v


def hx(v):
    return "0x%X" % (v & 0xFFFFFFFF)


def simm(v):
    """C literal for a signed immediate."""
    return "%d" % v


class Unsupported(Exception):
    pass


# ---------------------------------------------------------------- registers
def R(n):
    return "R[%d]" % n


def U32(n):
    return "0u" if n == 0 else "R[%d].uw[0]" % n


def S32(n):
    return "0" if n == 0 else "R[%d].sw[0]" % n


def U64(n):
    return "0ull" if n == 0 else "R[%d].ud[0]" % n


def S64(n):
    return "0ll" if n == 0 else "R[%d].sd[0]" % n


def set64(n, expr):
    if n == 0:
        return ""
    return "R[%d].ud[0] = (uint64_t)(%s);" % (n, expr)


def set_s32(n, expr):
    """Write a 32-bit result sign-extended to 64 bits."""
    if n == 0:
        return ""
    return "R[%d].sd[0] = (int64_t)(int32_t)(%s);" % (n, expr)


def F(n):
    return "FPR[%d].f" % n


def FU(n):
    return "FPR[%d].u" % n


# ------------------------------------------------------------ instructions
def _battle_layout():
    """Constants shared with src/battle_layout.h (single source of truth)."""
    text = open(os.path.join(ROOT, "src", "battle_layout.h")).read()
    values = {}
    import re
    for name, expr in re.findall(r"constexpr uint32_t (k\w+) = ([^;]+);", text):
        expr = re.sub(r"\bk\w+\b", lambda m: str(values[m.group(0)]), expr)
        # C++ semantics: integer division and unsigned literal suffixes.
        expr = re.sub(r"\b(0x[0-9A-Fa-f]+|\d+)[uU]\b", r"\1", expr).replace("/", "//")
        values[name] = int(eval(expr, {"__builtins__": {}}))  # noqa: S307 - literal arithmetic only
    return values


BATTLE = _battle_layout()

# Eve contest table: SLUS_209.10 keeps 320 x 0x28 contests at 0x003C61A8 and every
# access is one of these twelve `addiu rt, rs(=0x003C0000), 0x61A8/0x61AC` sites in
# the Eve module (0x123A58-0x1257xx); a whole-ELF scan finds no other reference.
# They now address the runtime-owned table in kernel RAM, and the append limit
# (slti 0x140 at 0x124054) follows the larger capacity. Native contests keep their
# indices, contents and order; only additional contests can use the new room.
CONTEST_TABLE_SITES = {
    0x00123AC8: 0x250661A8, 0x001240A4: 0x248461A8, 0x001249E8: 0x245661AC,
    0x00124FA0: 0x244261A8, 0x0012511C: 0x244261A8, 0x001252D4: 0x244261A8,
    0x00125320: 0x254761A8, 0x00125394: 0x244261A8, 0x001253E0: 0x254761A8,
    0x00125474: 0x244261A8, 0x001254D4: 0x244261A8, 0x00125740: 0x256461A8,
}
# BattleMaster (0x166B00-0x168000 only): ranking/spawn/count words move past a
# larger participant array and the factory allocates the larger object.
_BATTLE_OFFSET = {0x594: BATTLE["kRanking"], 0x5A4: BATTLE["kSpawnIndex"],
                  0x5A8: BATTLE["kCount"], 0x5AC: BATTLE["kMasterSize"]}
_BATTLE_SITES = {
    0x00166DB8: 0x8E2205A8, 0x00166DD4: 0x8E2205A8, 0x0016727C: 0x8E0305A8,
    0x00167288: 0x8E0B05A8, 0x00167298: 0x26140594, 0x00167338: 0x8E0B05A8,
    0x001673FC: 0x8E8405A8, 0x00167468: 0x8E8405A8, 0x00167684: 0x8D6C05A8,
    0x00167690: 0x25700594, 0x001676A8: 0x8D6C05A8, 0x001676E0: 0x25700594,
    0x0016778C: 0x8D6C05A8, 0x001678BC: 0xACC205A8, 0x001678EC: 0x8CC305A8,
    0x0016797C: 0x8E8305A8, 0x001679BC: 0x8E8305A8, 0x00167B6C: 0xAE2205A4,
    0x00167BF0: 0x8C8205A8, 0x00167C74: 0x8C8205A4, 0x00167D84: 0x8E0205A8,
    0x00167DD8: 0x8E0205A8, 0x00167E00: 0x8E0505A8, 0x00167E04: 0x26040594,
    0x00167F4C: 0x240405AC,
}
WORD_PATCHES = {0x00124054: (0x28A20140, 0x28A20000 | BATTLE["kContestCapacity"])}
# AutoShop init (0x2E2FC0) reads every "vehicle" section of buycar.val into
# ASCarList, a heap block of exactly 0xA28 bytes = 130 records x 0x14 with no
# bound check; retail has exactly 130 vehicles. Any added purchasable vehicle
# (Phantom/Cup dealer records) writes past the block, so MemFree panics on the
# footer cookie when Career starts. Only the allocation size changes (a delay
# slot `addiu $a0,$zero,0xA28` of the jal to the allocator at 0x2E31D0):
# native records keep their index and layout, the extra room is simply unused.
ASCARLIST_ALLOC_SITE = 0x002E31D4
ASCARLIST_NATIVE_BYTES, ASCARLIST_RECORD_BYTES, ASCARLIST_CAPACITY = 0xA28, 0x14, 512
assert ASCARLIST_NATIVE_BYTES == 130 * ASCARLIST_RECORD_BYTES
WORD_PATCHES[ASCARLIST_ALLOC_SITE] = (0x24040000 | ASCARLIST_NATIVE_BYTES,
                                      0x24040000 | (ASCARLIST_CAPACITY * ASCARLIST_RECORD_BYTES))
# Race setup / world description (battle_layout.h kSetup*): owner functions keep the WD at sp+0 of
# their frame. Their frame grows by kSetupGrowth and every sp offset >= kSetupTail moves up with it;
# the WD is registered live while the frame exists (ee.h eod_setup_enter/leave). Callee sites with an
# immediate in [0x960, kSetupEnd] go through eod_setup_fix, which moves only addresses inside a live
# WD tail. 0x2A2C98 GameDoSingle is also C++ (src/decomp_session_eve.cpp, same layout).
SETUP_OWNERS = {0x002A2C98: 0x1930, 0x002A30B0: 0xB50, 0x002A34E0: 0xBA0, 0x002B7380: 0xC60,
                0x002C9A60: 0x1810, 0x002DDC08: 0x2250, 0x003694D0: 0xB40, 0x00114CE8: 0xAE0}
# Native sp offset of the DAVMap chassis request each owner passes to 0x12A700 (battle_layout kChassis*).
SETUP_CHASSIS = {0x002A2C98: 0x9E0, 0x002A30B0: 0x9E0, 0x002A34E0: 0xA00, 0x002B7380: 0xAE0,
                 0x002C9A60: 0x9E0, 0x002DDC08: 0x9E0, 0x003694D0: 0x9E0}
SETUP_FIX_LO, SETUP_FIX_HI = 0x960, BATTLE["kSetupEnd"]
SETUP_LS = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,
            0x1A, 0x1B, 0x1E, 0x1F, 0x31, 0x37, 0x39, 0x3F, 0x36, 0x3E}
# The world's global WD (0x495250) moves to kSetupGlobal (grown layout). Its only references are these
# base-pointer sites (scan: lui 0x49 + imm in [0x5250, 0x5C28)); later accesses go through the pointer.
SETUP_GLOBAL_SITES = {0x0020E414: 0x24495250, 0x0020F7C0: 0x24635250, 0x00210D48: 0x26305250,
                      0x00210DA8: 0xAE235250, 0x002110A0: 0x8C625258, 0x00211158: 0x24425BE0,
                      0x00211168: 0x2442525C, 0x002116EC: 0x24A55250}
# WD clear / replay sizes: 0x210E5C memset(WD) (owner frame or global), 0x210D90 memset(global),
# 0x2116F4/0x20EBEC replay writes, 0x2115C4/0x211658 replay reads (whole grown WD; 0x210E90 checks +4 == 0x9D8, kept).
SETUP_SIZE_SITES = {0x00210E5C: 0x240609D8, 0x00210D90: 0x240609D8, 0x002116F4: 0x240609D8,
                    0x002115C4: 0x240609D8, 0x00211658: 0x240609D8, 0x0020EBEC: 0x240609D8}  # replay read/write
# Participant car table 0x447458 (20 pointers) -> kParticipantTable (kParticipantWords). Every native
# reference is one of these lui+addiu base sites; loop bounds follow the larger table.
PARTICIPANT_SITES = {0x00176BD4: 0x24427458, 0x001772C0: 0x24427458, 0x00178AD0: 0x24427458,
                     0x00179A10: 0x24427458, 0x00178BF8: 0x24547458, 0x0017748C: 0x26E77458,
                     0x001793E0: 0x24507458}
_PW = BATTLE["kParticipantWords"]
WORD_PATCHES[0x00176BD0] = (0x24030013, 0x24030000 | (_PW - 1))        # clear: counter (10 per pass)
WORD_PATCHES[0x00176BD8] = (0x2442004C, 0x24420000 | ((_PW - 1) * 4))  # clear: top word
WORD_PATCHES[0x001793DC] = (0x24110013, 0x24110000 | (_PW - 1))        # deferred-event drain
WORD_PATCHES[0x00178D68] = (0x2A620014, 0x2A620000 | _PW)              # per-slot loop bound
# Immediate remaps (new immediates may exceed 16 bits; emitted in C). va -> (native word, new imm).
IMM_REMAP = {}
# CarMgr::info (battle_layout.h kCarMgr*): counters and index tables follow kMaxCars records.
_CM = {0x1770: BATTLE["kCarMgrCounters"], 0x1774: BATTLE["kCarMgrCounters"] + 4,
       0x1778: BATTLE["kCarMgrTableA"], 0x17C8: BATTLE["kCarMgrTableB"]}
for _va, _word in {0x002130CC: 0x8C431770, 0x002130E0: 0x8CC21770, 0x00213114: 0xAC891778,
                   0x0021311C: 0xACC917C8, 0x002131FC: 0x8C8217C8, 0x00213224: 0x8C821778,
                   0x0021325C: 0x8C621770, 0x0021326C: 0x8C621774, 0x002133E4: 0x8C621770,
                   0x002133F8: 0xAC621770, 0x00213410: 0x8C621774, 0x00213424: 0xAC621774}.items():
    IMM_REMAP[_va] = (_word, _CM[_word & 0xFFFF])
# Engine smoke manager (heap 0xFC, ptr 0x3D9458, ctor 0x2ED840): 20 car records of 0xC then three
# words at +0xF0/+0xF4/+0xF8. Grown to kMaxCars records; the three words follow them.
_SM = BATTLE["kMaxCars"] * 0xC
WORD_PATCHES[0x002E8804] = (0x240400FC, 0x24040000 | (_SM + 0xC))   # MemAllocNamed size
for _va, _word in {
    0x002E8C5C: 0x8E0400F8,
    0x002E8C78: 0x8E0400F4,
    0x002E8C80: 0xAE0000F8,
    0x002E8C94: 0x8E0400F0,
    0x002E8C9C: 0xAE0000F4,
    0x002E8CB8: 0xAE0000F0,
    0x002E8CFC: 0x8E0400F0,
    0x002E8D04: 0x8E0400F4,
    0x002E8D08: 0x8E0400F8,
    0x002E8E58: 0x8E2400F0,
    0x002E8F80: 0x8E2400F4,
    0x002E90F0: 0x8E2400F8,
    0x002E92C8: 0xAE2200F0,
    0x002E9470: 0xAE2200F4,
    0x002E961C: 0xAE2200F8,
    0x002ED960: 0x8E0400F0,
    0x002ED978: 0x8E0400F4,
    0x002ED98C: 0x8E0400F8,
    0x002ED9C8: 0x8E0400F0,
    0x002ED9DC: 0x8E0400F4,
    0x002ED9F0: 0x8E0400F8,
}.items():
    IMM_REMAP[_va] = (_word, _SM + (_word & 0xFFFF) - 0xF0)
# Exhaust smoke manager (heap 0x198, ptr 0x3D945C, ctor 0x2ED808): 20 car records of 0x14 then two
# words at +0x190/+0x194. Grown like the engine smoke manager.
_XM = BATTLE["kMaxCars"] * 0x14
WORD_PATCHES[0x002E8868] = (0x24040198, 0x24040000 | (_XM + 8))
for _va, _word in {
    0x002E9664: 0x8E040194,
    0x002E9680: 0x8E040190,
    0x002E9688: 0xAE000194,
    0x002E96A4: 0xAE000190,
    0x002E96EC: 0x8E040190,
    0x002E96F0: 0x8E040194,
    0x002E9854: 0xAE220190,
    0x002E99B0: 0xAE220194,
    0x002ED688: 0x8C850194,
    0x002ED724: 0x8C850190,
    0x002ED778: 0x8E040190,
    0x002ED790: 0x8E040194,
    0x002ED7CC: 0x8E040190,
    0x002ED7E0: 0x8E040194,
}.items():
    IMM_REMAP[_va] = (_word, _XM + (_word & 0xFFFF) - 0x190)
# Per-car manager structs: N native records then tail fields. (sites, tail lo, tail hi, new tail lo);
# words are read from the ELF in check_patch_sites, which checks each is a load/store into [lo, hi).
STRUCT_GROW = [
    # ExhaustTorchMan (0x4CC, made by BackfireMan ctor 0x30F400): 20 car records of 0x3C, tail +0x4B0..+0x4CC.
    ([0x30E32C, 0x30E334, 0x30E37C, 0x30E398, 0x30E3C0, 0x30E3CC, 0x30E3FC, 0x30E400, 0x30E84C, 0x30E86C,
      0x30E878, 0x30E8C0, 0x30E8C4, 0x30E8CC, 0x30EAE4, 0x30EAE8, 0x30EAF0, 0x30F3E0, 0x30F62C, 0x30F63C,
      0x30F640, 0x30F6C4, 0x30F6D4, 0x30F740, 0x30F764, 0x30F774, 0x30F78C, 0x30F790, 0x30F7A0, 0x30F7A4,
      0x30F7AC, 0x30F7D8, 0x30F7E4, 0x30F7F0, 0x30F81C], 0x4B0, 0x4CC, BATTLE["kMaxCars"] * 0x3C),
    # NoRulesSubtaskMgr (0xAC, ptr 0x3CD94C, ctor 0x1689E0): +4 cursor, +8 20 car records of 8, count at
    # +0xA8 (= records +0xA0, set by 0x168DF8, walked by 0x16BD38: with the old count it freed 20 cars only, and the
    # hit listeners of the others stayed on the list 0x3CD9E0. A later race closed that list into a circle: 0x168EE0 hung).
    ([0x168E18, 0x16BD54, 0x16BD7C], 0xA0, 0xA4, BATTLE["kMaxCars"] * 8),
    ([0x1690CC], 0xA8, 0xAC, 8 + BATTLE["kMaxCars"] * 8),
]
WORD_PATCHES[0x001689EC] = (0x240400AC, 0x24040000 | (0xC + BATTLE["kMaxCars"] * 8))
# GauntletSubtaskMgr (0x59C, ctor 0x1476C8, this+4 at 0x3CD588): 20 car records of 0x18 at +8, count +0x1E8,
# cursor +0x1EC, six {state*, _} at +0x1F0, state objects +0x220..+0x234, subobject +0x234..+0x59C. 0x147BF8
# fills one record per driver (0x1BC348), so car 20 overwrote the count and state pointers (indirect call
# through a float at 0x147DB8). The tail moves past kMaxCars records.
_GSM = 8 + BATTLE["kMaxCars"] * 0x18
STRUCT_GROW.append(([
    0x147724, 0x147730, 0x147734, 0x147740, 0x147748, 0x147750, 0x14776C, 0x147774, 0x14777C, 0x147784,
    0x14778C, 0x147794, 0x1477B0, 0x1477B4, 0x1477BC, 0x1477C0, 0x1477C4, 0x1477C8, 0x147830, 0x147838,
    0x147840, 0x147848, 0x147850, 0x147854, 0x14785C, 0x147AAC, 0x147B38, 0x147B68, 0x147B7C, 0x147B90,
    0x147BA4, 0x147BB8, 0x147BCC, 0x147C20, 0x147C44, 0x147C80, 0x147C88, 0x147C90, 0x147C98, 0x147CA0,
    0x147CA8, 0x147CAC, 0x147D40, 0x147DA0, 0x148F04, 0x148F20, 0x148F34, 0x148F40, 0x148F50, 0x148F84,
    0x148F88, 0x149004, 0x14900C, 0x149014, 0x149060,
], 0x1E8, 0x59C, _GSM))
WORD_PATCHES[0x001476DC] = (0x2404059C, 0x24040000 | (_GSM + 0x59C - 0x1E8))
_TM = BATTLE["kMaxCars"] * 0x3C
WORD_PATCHES[0x0030F41C] = (0x240404CC, 0x24040000 | (_TM + 0x1C))  # ExhaustTorchMan size
WORD_PATCHES[0x0030F3D4] = (0x240604B0, 0x24060000 | _TM)           # record clears
WORD_PATCHES[0x0030F80C] = (0x240604B0, 0x24060000 | _TM)
# SkidDustMan (0x154, ptr 0x3D9464, ctor 0x2ED0D0): 20 cars x 4 wheel floats at +0, five particle-system
# pointers at +0x140..+0x154. 0x2ED068 halves CarCount()*4 floats every update, so past 20 cars it halved the
# tail pointers and the draw queue (0x2F00B8) called through garbage.
STRUCT_GROW.append(([0x2EACC4, 0x2EACE0, 0x2EACE8, 0x2EACFC, 0x2EAD04, 0x2EAD18, 0x2EAD20, 0x2EAD34, 0x2EAD90,
                     0x2EADA4, 0x2EADB8, 0x2EADCC, 0x2EADE0, 0x2EAE20, 0x2EAE38, 0x2EAE4C, 0x2EAE60, 0x2EAE74,
                     0x2EAEB4, 0x2EAEBC, 0x2EAEC4, 0x2EAECC, 0x2EAED0, 0x2EB16C, 0x2EB334, 0x2EB4EC, 0x2EB698,
                     0x2EB82C, 0x2EB99C, 0x2EB9C8, 0x2EBC84, 0x2EBCA0, 0x2EBCA4], 0x140, 0x154, BATTLE["kMaxCars"] * 0x10))
WORD_PATCHES[0x002E88A0] = (0x24040154, 0x24040000 | (BATTLE["kMaxCars"] * 0x10 + 0x14))  # SkidDustMan size
WORD_PATCHES[0x002EAFF0] = (0x24060140, 0x24060000 | (BATTLE["kMaxCars"] * 0x10))         # record clear
# Exhaust smoke manager (already sized for kMaxCars at 0x2E8868) cleared only 20 records of 0x14.
WORD_PATCHES[0x002ED524] = (0x24060190, 0x24060000 | (BATTLE["kMaxCars"] * 0x14))
# BackfireMan (ptr 0x3DC098): +0 torch manager, then 20 car records of 0x14 and no tail.
WORD_PATCHES[0x0030ACC8] = (0x24040194, 0x24040000 | (4 + BATTLE["kMaxCars"] * 0x14))
# Physics mass/contact lists (0x1DD050 MassListInit(n), called once by 0x185300 with n = 20): size them
# for the grid. dmg_car_info (0x495118, 0x202BE0): 20 car records of 0x30 and no tail.
WORD_PATCHES[0x0018530C] = (0x24040014, 0x24040000 | BATTLE["kMaxCars"])
WORD_PATCHES[0x00202BEC] = (0x240403C0, 0x24040000 | (BATTLE["kMaxCars"] * 0x30))
WORD_PATCHES[0x002031AC] = (0x28A20014, 0x28A20000 | BATTLE["kMaxCars"])
WORD_PATCHES[0x00203138] = (0x28620014, 0x28620000 | BATTLE["kMaxCars"])
# g_DriverTable 0x485230 (20 Driver*, count 0x48522C) -> kDriverTable (kMaxCars). Every native reference
# is a lui 0x48 + addiu/load with immediate 0x5230 (checked in check_patch_sites).
DRIVER_SITES = [
    0x001B4350, 0x001B46FC, 0x001B4714, 0x001B4834, 0x001B4D38, 0x001B4FB8, 0x001B511C, 0x001B524C,
    0x001B53EC, 0x001B5578, 0x001B55CC, 0x001B5698, 0x001B5700, 0x001B5930, 0x001B5A2C, 0x001B5A7C,
    0x001B5ADC, 0x001B5B54, 0x001B5BAC, 0x001B5C04, 0x001B5CE8, 0x001B5E18, 0x001B5F3C, 0x001B5FFC,
    0x001B6030, 0x001B60EC, 0x001B6150, 0x001B6224, 0x001B6250, 0x001B63F4, 0x001B66CC, 0x001B6908,
    0x001B6B08, 0x001B6CAC, 0x001B6E34, 0x001B7208, 0x001B741C, 0x001B75B8, 0x001B7780, 0x001B781C,
    0x001B7904, 0x001B7938, 0x001B7A78, 0x001B7AFC, 0x001B7C6C, 0x001B7CB0, 0x001B8C48, 0x001B8DEC,
    0x001B8F04, 0x001B9028, 0x001B916C, 0x001B9298, 0x001B96D4, 0x001B97AC, 0x001B9B2C, 0x001B9E44,
    0x001B9F2C, 0x001B9FDC, 0x001BA040, 0x001BA304, 0x001BA364, 0x001BA3B0, 0x001BA49C, 0x001BA658,
    0x001BA6A8, 0x001BA7B0, 0x001BA89C, 0x001BAAAC, 0x001BAC68, 0x001BAD8C, 0x001BAE34, 0x001BB050,
    0x001BB134, 0x001BB188, 0x001BB5C0, 0x001BB688, 0x001BB8C4, 0x001BBAA8, 0x001BBB38, 0x001BBB6C,
    0x001BBBCC, 0x001BBCB4, 0x001BBD94, 0x001BBEF0, 0x001BBF18, 0x001BBF74, 0x001BC048, 0x001BC14C,
    0x001BC190, 0x001BC210, 0x001BC22C, 0x001BC268, 0x001BC28C, 0x001BC2C8, 0x001BC330,
    # addiu off a copied 0x480000 base (move rX, rY after the lui) in the ranking sort 0x1B75A0, the
    # player swap 0x1B78B8 and 0x1B9800 / 0x1BB290; past 20 cars they read garbage driver pointers.
    0x001B76D8, 0x001B7708, 0x001B7980, 0x001B990C, 0x001B995C, 0x001BB2AC,
]
DRIVER_SITE_SET = set(DRIVER_SITES)
# AI chase targets 0x3CD968 (int[20]) -> kAiChaseTable; the chain walk at 0x16CD04 stops after kMaxCars.
PARTICIPANT_SITES_AI = {0x0016C0BC: 0x2463D968, 0x0016CC28: 0x2447D968}
# MotiveTG {best, score[]} block +0x18 -> grown element tail (battle_layout.h kMotiveScores/kMotiveTGSize).
for _va, _w in ((0x168998, 0x240700C4), (0x169968, 0x240700C4)):   # pool element size (warm-up, alloc)
    WORD_PATCHES[_va] = (_w, 0x24070000 | BATTLE["kMotiveTGSize"])
WORD_PATCHES[0x00169A34] = (0x26550018, 0x26550000 | BATTLE["kMotiveScores"])  # s5 = &block (best, rolls, sub +0x40)
WORD_PATCHES[0x00169B38] = (0xAE400018, 0xAE400000 | BATTLE["kMotiveScores"])  # best = 0
WORD_PATCHES[0x0016CD04] = (0x28A20014, 0x28A20000 | BATTLE["kMaxCars"])
# DAVMap chassis cap 30 (0x12A700) -> kChassisCapacity (request struct grown, battle_layout.h).
WORD_PATCHES[0x0012AB20] = (0x2A42001F, 0x2A420000 | (BATTLE["kChassisCapacity"] + 1))
WORD_PATCHES[0x0012AB38] = (0x2A42001F, 0x2A420000 | (BATTLE["kChassisCapacity"] + 1))
WORD_PATCHES[0x0012AB5C] = (0x2408001E, 0x24080000 | BATTLE["kChassisCapacity"])
# WrangleMaster (0x1597E8) allocates its grown master (chase targets moved to +kWrangleTargets, one word per car).
WORD_PATCHES[0x001597FC] = (0x24040060, 0x24040000 | (BATTLE["kWrangleTargets"] + BATTLE["kMaxCars"] * 4))
# StopAndGoMgr (0x1714B0) keeps a 0x1C record per car at +0xA4, room for 20; one more car wrote over +0x2D8 and past
# the end. The records move behind the native object (only 0x171BB4 addresses them), one per possible car.
WORD_PATCHES[0x001714E8] = (0x240402DC, 0x24040000 | (0x2DC + BATTLE["kMaxCars"] * 0x1C))
WORD_PATCHES[0x00171BB4] = (0x244200A4, 0x24420000 | 0x2DC)
# RosterSelectContest (0x12AEF0) frame (0x280) growth constants:
# sp+0x00 special-chassis string pointers (20 -> kChassisCapacity),
# sp+0x50 chassis-used flags (32 -> kChassisCapacity), sp+0xD0 driver-used flags (32 -> kChassisCapacity).
_FS = (max(0, (BATTLE["kChassisCapacity"] - 20) * 4) + 15) & ~15
_FW = max(0, (BATTLE["kChassisCapacity"] - 32) * 4)
# C inserted before an instruction: (code, extra local label targets). Native word checked like a patch.
INJECT_BEFORE = {
    # Awards eve_info records keep kAwardsEntries entries per event (battle_layout.h).
    0x00200B8C: (0x18400027, "if (R[2].sw[0] > %d) R[2].sd[0] = %d;" % (BATTLE["kAwardsEntries"], BATTLE["kAwardsEntries"]), []),
    0x00200CE0: (0x18400026, "if (R[2].sw[0] > %d) R[2].sd[0] = %d;" % (BATTLE["kAwardsEntries"], BATTLE["kAwardsEntries"]), []),
    0x00200C2C: (0xDFBF0070, "eod_awards_fix_humans(R[19].uw[0]);", []),
    0x00200D7C: (0xDFBF0070, "eod_awards_fix_humans(R[19].uw[0]);", []),
    0x00201BB8: (0x3C02003D, "if (R[5].sw[0] > %d) R[5].sd[0] = %d;" % (BATTLE["kAwardsEntries"], BATTLE["kAwardsEntries"]), []),
    # RaceSetParticipantResult(slot, place): slot 20 and up wrote over the next fields and records.
    0x002018E0: (0x3C02003D, "if (R[4].uw[0] >= %du) return;" % BATTLE["kAwardsEntries"], []),
    # DAVMap generic drivers (0x12AEF0): the retail roster holds fewer named drivers than a big grid needs
    # and the best-ranked search (0x12B530) fails forever once every one is used. Clear the used flags
    # (sp+0x19C -> flags, a3 candidates) and search again so drivers repeat instead.
    # A fallback pass that still placed nobody (no free chassis left) ends the fill instead of spinning.
    0x0012B594: (0x2402FFFF, "{ if (R[19].sw[0] == -1) {"
                 " if (g_davmap_last == R[20].sw[0]) {"
                 "   const int32_t m = (int32_t)MEM_LW(R[21].uw[0] + %#xu); int any_c = 0;"
                 "   for (int32_t k = 0; k < m; ++k) if (MEM_LW(R[29].uw[0] + %#xu + 4u * k)) { any_c = 1; MEM_SW(R[29].uw[0] + %#xu + 4u * k, 0); }"
                 "   if (g_davmap_fallback && !any_c) goto L_0012B718; g_davmap_fallback = 1;"
                 " }"
                 " g_davmap_last = R[20].sw[0]; const uint32_t f = MEM_LW(R[29].uw[0] + %#xu); int any = 0;"
                 " const int32_t lim = R[7].sw[0] - (int32_t)MEM_LW(R[29].uw[0] + %#xu);"
                 " for (int32_t n = 0; n < lim; ++n) if (MEM_LW(f + 4u * n)) { any = 1; MEM_SW(f + 4u * n, 0); }"
                 " if (any) goto L_0012B530; } }" % (
                     0x7C + BATTLE["kDavmapShift"],
                     0x50 + _FS, 0x50 + _FS,
                     0x19C + _FS + 2 * _FW,
                     0x16C + _FS + 2 * _FW,
                 ), [0x0012B530, 0x0012B718]),
    # A whole pass of repeated drivers matched no free chassis (its car is not one any driver owns): in that
    # pass a driver takes any free chassis entry.
    # ... except a special chassis the event reserves for the humans (Gauntlet hearse, Detention bus): the human
    # loop (0x12B7A4) later looks for a free one, so a 128-car fill must not hand it to an AI driver.
    0x0012B68C: (0x54820014, "{ extern int eod_davmap_human_special(uint32_t); if (g_davmap_fallback && !MEM_LW(R[29].uw[0] + %#xu + R[5].uw[0])"
                 " && !eod_davmap_human_special(R[4].uw[0])) R[2].ud[0] = R[4].ud[0]; }" % (0x50 + _FS), []),
    0x0012B664: (0x10400027, "if (g_davmap_fallback) R[2].ud[0] = 1;", []),  # and skip the class check (12BEB8)
    0x0012AEF0: (0x27BDFD80, "g_davmap_fallback = 0; g_davmap_last = -1;", []),
    # Chain Race odd car count (0x1116E0): native half = floor(n/2) marks ceil(n/2) TrailerCars, so the extra
    # TrailerCar pairs with TrailerCar[0] (or self-tethers if n==1). Advance start to ceil(n/2) so floor(n/2)
    # pairs are chained and the odd car runs cleanly as a solo unchained racer.
    0x00111BAC: (0x0245182A, "if (R[5].sw[0] & 1) R[18].sd[0] = (int64_t)(R[18].sw[0] + 1);", []),
    # 128 render: ModelLoad (0x34BB10) instance id = car slot (keys the livery remaps). Retail .mod files bake
    # max_instances (proto+16, 50 for car bodies) texture-handle arrays at proto+20[inst]; slots past it get
    # their own array (src/render_queue.cpp eod_model_instance_table) instead of panicking (0x34BC9C check),
    # released with the instance record (0x34B968).
    0x0034BCD0: (0x00063080, "{ extern uint32_t eod_model_instance_table(uint32_t, uint32_t, uint32_t, uint32_t);"
                 " R[3].sd[0] = (int64_t)(int32_t)eod_model_instance_table(R[18].uw[0], R[20].uw[0], R[16].uw[0], R[3].uw[0]); }", []),
    0x0034BAE0: (0xAC400010, "{ extern void eod_model_instance_release(uint32_t); eod_model_instance_release(R[2].uw[0]); }", []),
}
# DAVMap struct {n; driver[30] +4; m +0x7C; chassis[30] +0x80} (0x12A700 a0, RosterSelectContest
# 0x12AEF0 in/out): both arrays grown to kChassisCapacity, so m and chassis[] move up by kDavmapShift.
STRUCT_GROW.append(([0x12AB7C, 0x12AC2C, 0x12AD6C, 0x12AE34, 0x12AE60,
                     0x12B098, 0x12B0A8, 0x12B0E8, 0x12B1C0, 0x12B1D4, 0x12B240, 0x12B330, 0x12B360, 0x12B3E8,
                     0x12B454, 0x12B47C, 0x12B498, 0x12B66C, 0x12B678, 0x12B6D4, 0x12B6D8, 0x12B734, 0x12B7FC,
                     0x12B80C, 0x12B834, 0x12B848, 0x12B864, 0x12B8C0, 0x12B900,
                     0x12C4B8, 0x12C508, 0x12C518, 0x12C548, 0x12BC70, 0x12BE60,
                     # struct users via the Eve's DAVMap global (relocated below) or an owner copy
                     0x11FA58, 0x11FAC4, 0x11FB4C, 0x11FB58, 0x11FB84, 0x11FD94, 0x11FE94, 0x11FEB0,
                     0x11FFA8, 0x120018, 0x12008C, 0x1200B4, 0x1200CC,
                     0x120190, 0x120194, 0x120200, 0x120204, 0x12027C, 0x120294, 0x1202BC, 0x1202CC, 0x1202DC,
                     0x1202E8, 0x120314, 0x120418, 0x120520, 0x120534, 0x1221EC, 0x122230, 0x122248,
                     0x369928, 0x36993C, 0x111E14, 0x111E28] + [_va for _va in range(0x12BBD8, 0x12BC6C, 4)],
                    0x7C, 0xF8, 0x7C + BATTLE["kDavmapShift"]))
# RosterSelectContest frame (0x280): special-chassis ptrs sp+0x00 (20), chassis-used sp+0x50 (32), driver-used sp+0xD0 (32).
FRAME_GROW = {0x0012AEF0: (0x280, [(0x50, _FS), (0xD0, _FS + _FW), (0x150, _FS + 2 * _FW)])}
# Particle update 0x2E8A70 keeps one int per car at sp+0 (room for 20) and memsets CarCount()*4 of it.
FRAME_GROW[0x002E8A70] = (0xD0, [(0x50, (BATTLE["kMaxCars"] - 20) * 4)])
# Same in the effects update 0x30AEA0: memset(sp, 1, CarCount()*4) over room for 20, saved s0..s7/ra at sp+0x50.
FRAME_GROW[0x0030AEA0] = (0xE0, [(0x50, (BATTLE["kMaxCars"] - 20) * 4)])
# HUD standings 0x105510 keeps 20 x 0xC entries at sp+0x100..0x1F0 before count at sp+0x1F0 and saved regs.
# ... and the race results struct (kResultsBytes, native 0x100) at sp+0..0x100 below it.
_RG = BATTLE["kResultsGrow"]
FRAME_GROW[0x00105510] = (0x300, [(0x100, _RG), (0x1F0, _RG + (((BATTLE["kMaxCars"] - 20) * 0xC + 15) & ~15))])
# Every other lifted caller keeps the results struct at sp+0..0x100 (1D9B60 a0 = sp).
for _fa, _fs in ((0x00102808, 0x540), (0x001039B0, 0x500), (0x00105270, 0x1A0), (0x001141F8, 0x160), (0x00204620, 0x170)):
    FRAME_GROW[_fa] = (_fs, [(0x100, _RG)])
# Results fillers (master vtable+116, 0x1D9B60, 0x1D9C78, 0x1141F8) clear the whole grown struct.
for _va in (0x1407CC, 0x14170C, 0x14632C, 0x146B44, 0x149A70, 0x149ADC, 0x14C83C, 0x1531AC, 0x157DFC,
            0x159C80, 0x15CDF4, 0x161670, 0x164C84, 0x166248, 0x1662BC, 0x16FB5C, 0x174864, 0x1D9B90,
            0x1D9CD0, 0x11420C,
            0x159D04, 0x1616E4, 0x16723C):  # Wrangle / 0x3F6D88 master / Battle vtable+116
    WORD_PATCHES[_va] = (0x24060100, 0x24060000 | BATTLE["kResultsBytes"])
# Physics contact pool (0x176CA8 -> 0x17D3A8 MassList/ext_imp_tab: 512 -> 4096) & Phob list (0x176B8C: 512 -> 2048).
WORD_PATCHES[0x00176CA8] = (0x24040200, 0x24041000)
WORD_PATCHES[0x00176B8C] = (0x24040800, 0x24042000)
# SoundManager: snd_tab 304 -> 2048 Sound* (0x239730), DestroyWhenStopped queue 32 -> 256 (STRUCT_GROW +0x1E4..+0x20C).
WORD_PATCHES[0x00239730] = (0x240404C0, 0x24042000)
WORD_PATCHES[0x00237680] = (0x2404020C, 0x2404058C)  # SoundManager size 0x20C + (256-32)*4
WORD_PATCHES[0x0023A8FC] = (0x2C620020, 0x2C620100)  # sltiu 32 -> 256
# Voice table (0x23D8C8 allocates and clears it, four loops search it): 512 -> 2048. 128 cars with layered engines
# hold up to six voices each.
for _va in (0x23D8EC, 0x23D8F4):
    WORD_PATCHES[_va] = ((0x24040800, 0x24042000) if _va == 0x23D8EC else (0x24060800, 0x24062000))
for _va, _old in ((0x23D358, 0x2A420200), (0x23D584, 0x2A420200), (0x23D718, 0x2A220200), (0x23D884, 0x2A220200)):
    WORD_PATCHES[_va] = (_old, _old + 0x600)
STRUCT_GROW.append(([
    0x239764, 0x23979C, 0x2397E8, 0x2398C0, 0x2398CC, 0x2398F0, 0x239908, 0x2399F0, 0x239A00, 0x239A44,
    0x239A70, 0x239B80, 0x239C0C, 0x239C30, 0x239C34, 0x239C5C, 0x239D88, 0x239D90, 0x239D94, 0x239D9C,
    0x239DA0, 0x239DB0, 0x239DB4, 0x239DB8, 0x239E00, 0x239E08, 0x239E0C, 0x239E44, 0x239E50, 0x239E64,
    0x239E80, 0x239E90, 0x239EA4, 0x239EB0, 0x239EDC, 0x239EF0, 0x23A614, 0x23A734, 0x23A798, 0x23A894,
    0x23A8A8, 0x23A8F4, 0x23A8F8, 0x23A918, 0x23A928, 0x23A974, 0x23A97C, 0x23AA88, 0x23AA8C, 0x23AA98,
    0x23AAA4, 0x23AAA8, 0x23AAB4, 0x23AABC, 0x23AAC8, 0x23AB1C, 0x23AB24, 0x23AC30, 0x23AC34, 0x23AC40,
    0x23AC4C, 0x23AC50, 0x23AC5C, 0x23AC64, 0x23AC70, 0x23ACD8, 0x23AD08, 0x23AD14, 0x23AD20, 0x23AD34,
    0x23AD38, 0x23AD48, 0x23AD50, 0x23AD6C, 0x23AD78, 0x23ADAC, 0x23ADB0, 0x23ADB4, 0x23ADC0, 0x23ADCC,
    0x23ADD0, 0x23ADDC, 0x23ADE4, 0x23ADF0, 0x23AF7C, 0x23AF80, 0x23AFB4, 0x23AFC8, 0x23AFCC, 0x23B224,
    0x23B230, 0x23B25C, 0x23B270, 0x23B2BC, 0x23B2C0, 0x23B2F4, 0x23B308, 0x23B30C,
], 0x1E4, 0x20C, 0x1E4 + (256 - 32) * 4))
# Tire list 32 -> 128 unique tire specs (0x1B24C0 init unrolled x16, 0x1B23D0 search cap).
WORD_PATCHES[0x001B24CC] = (0x24040C80, 0x24043200)  # 128 * 0x64
WORD_PATCHES[0x001B24E4] = (0x2403001F, 0x2403007F)  # 127
WORD_PATCHES[0x001B24E8] = (0x24420C6C, 0x244231EC)  # 127 * 0x64 + 0x50
WORD_PATCHES[0x001B23D0] = (0x28C20020, 0x28C20080)  # slti 128
# 128 render: DMA packet manager A (*0x3E5978, GraphicsInit 0x3656E0) holds two frame buffers of 0x9D08 qwc,
# sized for 20 cars; past that every PacketReserve (0x366D30/0x366C88) fails and car/HUD/overlay packets drop.
# Scale with kMaxCars in 1 MiB units: s2 = qwc (lui), a0 = bytes (lui + ori 0) for both 0x12E7D0 allocations.
_PKT_MB = (0x9D08 * BATTLE["kMaxCars"] // 20 + 0xFFFF) >> 16
WORD_PATCHES[0x00365730] = (0x34129D08, 0x3C120000 | _PKT_MB)
for _va in (0x00365758, 0x0036576C):
    WORD_PATCHES[_va] = (0x3C040009, 0x3C040000 | (_PKT_MB << 4))
for _va in (0x00365760, 0x00365780):
    WORD_PATCHES[_va] = (0x3484D080, 0x34840000)
# 128 render: ModelLoad instance >= baked max_instances is valid (see INJECT_BEFORE 0x34BCD0): skip its Panic.
WORD_PATCHES[0x0034BC9C] = (0x0206102A, 0x34020001)
# FootballMaster (Red Rover) end-zone flags int[20] +0x40 -> +kFootballFlags of the grown object (battle_layout.h).
WORD_PATCHES[0x0013F438] = (0x24040094, 0x24040000 | BATTLE["kFootballMasterSize"])  # ctor alloc (lifted copy)
WORD_PATCHES[0x00143964] = (0x24840040, 0x24840000 | BATTLE["kFootballFlags"])       # clear
WORD_PATCHES[0x00143C2C] = (0x26120040, 0x26120000 | BATTLE["kFootballFlags"])       # set per participant
WORD_PATCHES[0x00143D84] = (0x8C430040, 0x8C430000 | BATTLE["kFootballFlags"])       # read by car index
# Model instance table 4096 -> kModelSlots records of 0x14 (battle_layout.h): allocation and clear in 0x34D1F8
# (lui/ori 0x14000), and every scan bound (slti 0x1000): relink 0x34B818, ModelLoad 0x34BB10, teardown 0x34D088.
_MODEL_BYTES = BATTLE["kModelSlots"] * 0x14
for _va, _old in ((0x0034D200, 0x3C040001), (0x0034D238, 0x3C060001)):
    WORD_PATCHES[_va] = (_old, (_old & 0xFFFF0000) | (_MODEL_BYTES >> 16))
for _va, _old in ((0x0034D210, 0x34844000), (0x0034D248, 0x34C64000)):
    WORD_PATCHES[_va] = (_old, (_old & 0xFFFF0000) | (_MODEL_BYTES & 0xFFFF))
for _va, _old in ((0x0034B928, 0x2AC21000), (0x0034BC28, 0x28E21000), (0x0034BC44, 0x28E21000),
                  (0x0034BD50, 0x2AA21000), (0x0034D19C, 0x2A021000)):
    WORD_PATCHES[_va] = (_old, (_old & 0xFFFF0000) | BATTLE["kModelSlots"])
# SPU samples 256 -> 512 (0x7000 < 0x8000 signed 16-bit imm; 0x33AE14 unrolled x4).
WORD_PATCHES[0x0033A668] = (0x24043800, 0x24047000)
WORD_PATCHES[0x0033A6B8] = (0x24063800, 0x24067000)
WORD_PATCHES[0x0033AE14] = (0x2A220100, 0x2A220200)
# CarFlag tables (0x32C348): 20 -> kMaxCars (mesh 0x68, tab 0x38, frame 0x30).
WORD_PATCHES[0x0032C368] = (0x24040820, 0x24040000 | (BATTLE["kMaxCars"] * 0x68))
WORD_PATCHES[0x0032C374] = (0x24030013, 0x24030000 | (BATTLE["kMaxCars"] - 1))
WORD_PATCHES[0x0032C3F8] = (0x24040460, 0x24040000 | (BATTLE["kMaxCars"] * 0x38))
WORD_PATCHES[0x0032C400] = (0x24030013, 0x24030000 | (BATTLE["kMaxCars"] - 1))
WORD_PATCHES[0x0032C430] = (0x240403C0, 0x24040000 | (BATTLE["kMaxCars"] * 0x30))
WORD_PATCHES[0x0032C444] = (0x24030013, 0x24030000 | (BATTLE["kMaxCars"] - 1))
# CarChunkSys (0x3068D0, size 0x137C): car_tex[20] at +4..+0x54, tail +0x54..+0x137C; 0x306470 frees x10.
# 128 modes: the vtable methods spawn 0x305DC8 (+0x18, chunk count +0x1378, records +0x78, +0x74) and update
# 0x305F30 use the tail too; unmoved they read the count from the uninitialised 0xE3 fill (unmapped read64,
# ra 0x305E2C, chunk records written far outside the object).
_CC_SLOTS = BATTLE["kCarChunkSlots"]
_CC_SHIFT = (_CC_SLOTS - 20) * 4
STRUCT_GROW.append(([
    0x305E00, 0x305E20, 0x305ECC, 0x305EF8, 0x305F00, 0x305F58, 0x305FA4,
    0x306368, 0x306380, 0x306408, 0x306414, 0x306418, 0x30641C, 0x306434,
    0x30667C, 0x306688, 0x3066A8, 0x306704, 0x306708, 0x306710, 0x306740,
    0x306744, 0x306754, 0x306760, 0x306774, 0x3067D4, 0x3067E0, 0x3067F8,
    0x306828, 0x30685C, 0x3068B8,
], 0x54, 0x137C, 0x54 + _CC_SHIFT))
WORD_PATCHES[0x003068EC] = (0x2404137C, 0x24040000 | (0x137C + _CC_SHIFT))
WORD_PATCHES[0x0030647C] = (0x24120013, 0x24120000 | (_CC_SLOTS - 1))
WORD_PATCHES[0x00306600] = (0x2A020014, 0x2A020000 | _CC_SLOTS)
WORD_PATCHES[0x00306614] = (0x2A020014, 0x2A020000 | _CC_SLOTS)
WORD_PATCHES[0x0030663C] = (0x2A030014, 0x2A030000 | _CC_SLOTS)
# StuntMaster (0x15C708, size 0x5B0): +0x508 rank[20], +0x558 order[20], +0x5A8 timer_obj*, +0x5AC done_flag.
STRUCT_GROW.append(([0x15D630, 0x15D674], 0x558, 0x5A8, 0x508 + BATTLE["kMaxCars"] * 4))
STRUCT_GROW.append(([
    0x15C850, 0x15CCB4, 0x15CDB8, 0x15CDDC, 0x15CDE8, 0x15D270, 0x15D284, 0x15D2C8, 0x15D2DC, 0x15D364,
    0x15D3F4, 0x15D410, 0x15D470, 0x15D488, 0x15D4BC, 0x15D4DC, 0x15D5F8, 0x15D838, 0x15D954,
], 0x5A8, 0x5B0, 0x508 + 2 * BATTLE["kMaxCars"] * 4))
WORD_PATCHES[0x0015C71C] = (0x240405B0, 0x24040000 | (0x508 + 2 * BATTLE["kMaxCars"] * 4 + 8))
# KillDerbyMaster (0x13F780, size 0x5C4): +8 rec[20] stride 0x48, tail +0x5A8..+0x5C4.
STRUCT_GROW.append(([
    0x13F7E4, 0x13F804, 0x13F808, 0x13F868, 0x13F870, 0x13F898, 0x1407B4, 0x1407C0, 0x1407F0, 0x1407FC,
    0x140838, 0x14088C, 0x140898, 0x140974, 0x140984, 0x140988, 0x140990, 0x1409F0, 0x1409F4, 0x140A2C,
    0x140A60, 0x140A84, 0x140AE8, 0x140AEC, 0x140B08, 0x140B1C, 0x140B5C, 0x140B80, 0x140BB0, 0x140CDC,
    0x140D14, 0x140D5C, 0x140D6C, 0x140D78, 0x140D84, 0x140D90, 0x140D9C, 0x140DA8, 0x140DB4, 0x140DC0,
    0x140DCC, 0x140DE4, 0x140DE8, 0x140DEC, 0x140DF0, 0x140DF4, 0x140DF8, 0x140EE8, 0x140EEC, 0x14113C,
    0x143E68, 0x143EAC, 0x143FB8, 0x143FBC, 0x1440F0, 0x1440F4, 0x144378, 0x1443E8, 0x1443EC, 0x144400,
    0x14440C, 0x144428, 0x144434, 0x144458, 0x144470, 0x144588, 0x1445D8, 0x144664, 0x1446B4, 0x144764,
    0x144770,
], 0x5A8, 0x5C4, BATTLE["kKillDerbyTail"]))
WORD_PATCHES[0x0013F79C] = (0x240405C4, 0x24040000 | BATTLE["kKillDerbySize"])
# DemoDerbyMaster (0x13F3F0, native size 0xD0): +0x2C has 20 x 8-byte hit timers, num_cars at +0xCC.
_DDM_NUM_CARS = 0x2C + BATTLE["kRaceMasterSlots"] * 8
STRUCT_GROW.append(([
    0x13F748, 0x14122C, 0x141268, 0x14127C, 0x14129C, 0x1412D8, 0x141588, 0x1449A0,
], 0xCC, 0xD0, _DDM_NUM_CARS))
WORD_PATCHES[0x0013F620] = (0x240400D0, 0x24040000 | (_DDM_NUM_CARS + 4))
# Slot initialisers loop 20 records: KillDerbyMaster 0x140718 (x5) / 0x140D38 (x10), DemoDerbyMaster 0x141310 /
# 0x141430 (x10). They step whole groups, so they cover kRaceMasterSlots (kMaxCars rounded up to 10).
for _va, _w in ((0x14078C, 0x2E220014), (0x140DDC, 0x2E420014), (0x14137C, 0x2E220014), (0x1414EC, 0x2E420014)):
    WORD_PATCHES[_va] = (_w, (_w & 0xFFFF0000) | BATTLE["kRaceMasterSlots"])
# TrailerMaster (0x174710, native 0x250): 20 car records of 0x1C at +0xC, tail +0x23C..+0x250 (leader, rank,
# active, finished, mode) -> battle_layout::kTrailerMasterTail. The wrapped C++ (src/decomp_race_trailer_chain.cpp)
# already uses the grown layout; these keep the lifted originals (EOD_DIFF reference) on it too.
STRUCT_GROW.append(([
    0x174750, 0x17479C, 0x1747B4, 0x174850, 0x174854, 0x17485C, 0x174888, 0x1748A0, 0x174A84, 0x174A90,
    0x174B50, 0x174BA4, 0x174BD8, 0x174BE4, 0x174DA0, 0x174DDC, 0x174DE8, 0x174E08, 0x174F00, 0x174F08,
    0x174F28, 0x174F40, 0x174F4C, 0x174F64, 0x174F78, 0x174FF4, 0x175160,
], 0x23C, 0x250, BATTLE["kTrailerMasterTail"]))
WORD_PATCHES[0x00174730] = (0x24040250, 0x24040000 | BATTLE["kTrailerMasterSize"])
# DAVMap special-chassis unique-paint loop (0x12A700 L_0012AC78): when all retail paints for a chassis
# (e.g. School Bus ~12, Hearse ~2) are used, the loop exits with R[18] == 0 leaving DAVMap->chassis[i] unset.
# Wrap/repeat a valid paint via f_00128BE8(name, (i + k) % R[17]) so the slot is never 0/garbage.
INJECT_BEFORE[0x0012ACF8] = (
    0x0203102A,
    "{ if (R[18].ud[0] == 0ull && R[17].sw[0] > 0) {"
    " const uint64_t saved_v1 = R[3].ud[0];"
    " const uint32_t name = MEM_LW(R[29].uw[0] + R[23].uw[0]);"
    " const uint32_t n = R[17].uw[0];"
    " const uint32_t base_i = (R[16].uw[0] > 0u) ? (R[16].uw[0] - 1u) : 0u;"
    " for (uint32_t k = 0; k < n; ++k) {"
    "   R[4].sd[0] = (int64_t)(int32_t)name;"
    "   R[5].sd[0] = (int64_t)(int32_t)((base_i + k) % n);"
    "   f_00128BE8();"
    "   const uint32_t info = R[2].uw[0];"
    "   if (info) {"
    "     const int32_t vid = (int32_t)MEM_LW(info + 4u);"
    "     MEM_SW(R[30].uw[0] + R[20].uw[0], (uint32_t)vid);"
    "     if (vid < 800) break;"
    "   }"
    " }"
    " R[3].ud[0] = saved_v1; } }",
    [],
)
# EveTracker inline driver_ids[30] (+0x1820..+0x1897 before eve_id at +0x1898) copy loops in
# f_0011F9E8 and f_00120150: clamp count to 30 so >30-car matches never overwrite eve_id.
for _va, _w in ((0x0011FC44, 0x1840000D), (0x0011FD38, 0x1840000E), (0x0011FE48, 0x1840000E),
                (0x001203D4, 0x1840000D), (0x001204C8, 0x1840000E)):
    INJECT_BEFORE[_va] = (_w, "if (R[2].sw[0] > 30) R[2].sd[0] = 30;", [])
# DAVMap chassis pick (0x12B9B8): draws a2 chassis without repeats from the sp+0 used flags of n = s4 candidates;
# with more cars than candidates the probe loop (0x12BB40) spins forever. Clear the flags once all are used so
# chassis repeat; no candidates at all ends the picks.
INJECT_BEFORE[0x0012BB18] = (0x24040001, "{ const uint32_t f = R[29].uw[0]; const int32_t n = R[20].sw[0];"
                             " if (n <= 0) goto L_0012BB90; int32_t i = 0; while (i < n && MEM_LW(f + 4u * i)) ++i;"
                             " if (i == n) for (i = 0; i < n; ++i) MEM_SW(f + 4u * i, 0); }", [0x0012BB90])
# DAVMap random fill (0x12ADB0 loop): picks unused eligible vehicles (flags sp+0xA00, n = s6) and panics after
# 100*n tries. A grid bigger than the eligible set needs repeats: after 20*n fruitless tries clear the flags
# (only if a flag is set, i.e. a vehicle was picked since the last clear, so an empty eligible set still reaches
# the panic). 128 lifecycle: stateless; a function static here kept the last clear's pick count across worlds,
# so a restarted event stalling at the same count never cleared and panicked "davmap: infinite loop".
INJECT_BEFORE[0x0012ADB0] = (0x26B50001, "{ const int32_t n = R[22].sw[0];"
                             " if (n > 0 && R[21].sw[0] >= 20 * n) { int any = 0;"
                             " for (int32_t i = 0; i < n; ++i) if (MEM_LW(R[19].uw[0] + 4u * i)) { any = 1; MEM_SW(R[19].uw[0] + 4u * i, 0); }"
                             " if (any) R[21].sd[0] = 0; } }", [])
# The Eve's DAVMap global (native 0x439578, 0xF8 bytes) lives at kDavmapGlobal in the grown layout.
DAVMAP_GLOBAL_SITES = {0x0011FA38: (0x24639578, 0), 0x0011FF88: (0x24459578, 0), 0x00120170: (0x24659578, 0),
                       0x00120548: (0x24439578, 0), 0x001206F8: (0x24C69578, 0), 0x001221E4: (0x24539578, 0),
                       0x001207C8: (0x248495F8, 0x80 + BATTLE["kDavmapShift"])}
# Inline 0xF8-byte struct copies (0x20-byte loop to +0xE0, then a 0x18 tail): at the tail, copy the whole
# grown struct from (src - 0xE0) to (dst - 0xE0); the native tail then rewrites the same bytes.
for _va, _w, _d, _s in ((0x0011FAFC, 0x68820007, 3, 4), (0x0012005C, 0x68A20007, 4, 5),
                        (0x00120240, 0x68A30007, 2, 5), (0x001205EC, 0x68C80007, 3, 6)):
    INJECT_BEFORE[_va] = (_w, "{ const uint32_t d = R[%d].uw[0] - 0xE0u, s = R[%d].uw[0] - 0xE0u;"
                              " for (uint32_t i = 0; i < %#xu; i += 4) MEM_SW(d + i, MEM_LW(s + i)); }"
                              % (_d, _s, BATTLE["kDavmapSize"]), [])
# Absolute retargets {va: (word, new address)}: addiu sets rt, a load/store uses the address.
_SK = BATTLE["kAiSkillTable"]
ABS_SITES = {0x0015EE24: (0xE6E1D768, _SK), 0x0015EFB4: (None, _SK), 0x0015EFB8: (None, _SK),
             0x0015F074: (None, _SK), 0x0015F078: (None, _SK), 0x0015F0A8: (None, _SK), 0x0015F0AC: (None, _SK),
             0x0015F3A8: (None, _SK), 0x0015F3B4: (None, _SK + 0xC), 0x0015F5AC: (None, _SK),
             0x0015F630: (None, _SK), 0x0015F63C: (None, _SK + 0xC), 0x0015F6A0: (None, _SK), 0x0015F6B0: (None, _SK + 0xC),
             0x0015F718: (None, _SK), 0x0015F728: (None, _SK + 0xC), 0x0015F788: (None, _SK), 0x0015F794: (None, _SK + 0xC),
             0x0015F7C0: (None, _SK), 0x0015F7CC: (None, _SK + 0xC)}
for _va in (0x137E14, 0x137F04, 0x137FE0, 0x1380E0, 0x138114, 0x138E9C, 0x138EB4, 0x138ED0):
    ABS_SITES[_va] = (None, BATTLE["kAiCarInfoTable"])
for _va in (0x1B429C, 0x1B4E74, 0x1B5D60, 0x1B7050, 0x1BB724, 0x1BBAB4, 0x1BBB44, 0x1BC318):
    ABS_SITES[_va] = (None, BATTLE["kContestOrder"])
for _va in (0x1B43A8, 0x1B523C, 0x1B5800, 0x1B5974, 0x1B726C, 0x1B75B4, 0x1B770C, 0x1B77BC, 0x1B7810, 0x1B7B9C,
            0x1B98EC, 0x1BAA7C, 0x1BC300, 0x1BB710,
            # plain loads of entry 0: the leader (0x485280), the first car still running (0x485288), the gap to the
            # leader. Left on the old, empty table, car 0 always led and a finisher drove on until car 0 was home.
            0x1B52C0, 0x1B7314, 0x1B76B0):
    ABS_SITES[_va] = (None, BATTLE["kContestRankA"])
for _va in (0x1B5244, 0x1B7874, 0x1BAC64, 0x1BC2E8, 0x1BB720):
    ABS_SITES[_va] = (None, BATTLE["kContestRankB"])
for _va in (0x1B4698, 0x1B46BC, 0x1B46F4, 0x1B4744, 0x1B4AA8, 0x1BB974, 0x1BBED8):
    ABS_SITES[_va] = (None, BATTLE["kContestObjs"])
WORD_PATCHES[0x001B4750] = (0x24060054, 0x24060000 | ((BATTLE["kMaxCars"] + 1) * 4))  # memset objs + count
# Incident monitor per-car flags 0x3D7250 (0x3D7238 + 0x18) -> battle_layout kIncidentFlags; cleared with the block.
for _va in (0x00256408, 0x00256468):  # addiu v0, s3, 0x7238 (then +0x18)
    ABS_SITES[_va] = (0x26627238, BATTLE["kIncidentFlags"] - 0x18)
ABS_SITES[0x00256620] = (0x246C7250, BATTLE["kIncidentFlags"])
# Mark, "everybody is out", ask and count: without these four a wreck of cars 112 to 115 wrote into the crowd's sound at 0x3D72C0.
for _va, _w in ((0x00255FE0, 0x24637238), (0x002562E8, 0x24C47238), (0x00258084, 0x24637238), (0x002667B8, 0x25027238)):
    ABS_SITES[_va] = (_w, BATTLE["kIncidentFlags"] - 0x18)
INJECT_BEFORE[0x002573CC] = (0x24847238, "for (uint32_t i = 0; i < %du; ++i) MEM_SB(%#xu + i, 0);"
                             % (BATTLE["kMaxCars"], BATTLE["kIncidentFlags"]), [])
# Announcer race order, one byte per car (battle_layout kAnnouncer*). Its line picker 0x255A88 calls 0x242380 and 0x2434C0,
# which rank the whole field in two stack lists of 20: past 20 cars they ran over the picker's saved registers, and it
# picked the same line forever (race frozen).
for _va in (0x24312C, 0x251260, 0x251270, 0x251458, 0x251730, 0x251740, 0x251908, 0x251918, 0x251F68, 0x252128, 0x252328,
            0x2528A8, 0x252FBC, 0x253000, 0x255CA8, 0x256908, 0x256EC4, 0x25721C, 0x257458, 0x2618E0, 0x262200, 0x2623D0,
            0x2634E0, 0x263BC8, 0x264438, 0x2653D0):
    ABS_SITES[_va] = (None, BATTLE["kAnnouncerOrder"])
ABS_SITES[0x002515B8] = (0x90440CF9, BATTLE["kAnnouncerOrder"] + 1)  # the car in second place
ABS_SITES[0x00257230] = (0x24840D10, BATTLE["kAnnouncerPlaceA"])
ABS_SITES[0x00257244] = (0x24840D28, BATTLE["kAnnouncerPlaceB"])
for _va in (0x256AE8, 0x257460, 0x25FBFC, 0x26518C):
    ABS_SITES[_va] = (None, BATTLE["kAnnouncerBest"])
INJECT_BEFORE[0x00257214] = (0x3C04004A, "MEM_SW(0x3D22C4u, %#xu); MEM_SW(0x3D22C8u, %#xu);"
                             % (BATTLE["kAnnouncerPlaceA"], BATTLE["kAnnouncerPlaceB"]), [])
for _va in (0x00257224, 0x00257238, 0x0025724C):  # clears
    WORD_PATCHES[_va] = (0x24060014, 0x24060000 | BATTLE["kMaxCars"])
WORD_PATCHES[0x00257454] = (0x24190014, 0x24190000 | (BATTLE["kMaxCars"] - 1))  # best place before the start: last
WORD_PATCHES[0x002574CC] = (0x2A280014, 0x2A280000 | BATTLE["kMaxCars"])  # clear loop, 5 a turn
_AN = ((BATTLE["kMaxCars"] - 20) * 4 + 15) & ~15
for _fa in (0x00242380, 0x002434C0):
    FRAME_GROW[_fa] = (0x140, [(0x50, _AN), (0xA0, 2 * _AN)])
_RR = BATTLE["kRaceRecords"]
for _va in (0x1AF400, 0x1AF44C, 0x1AF460, 0x1AF490, 0x1AF538, 0x1AF5DC, 0x1AF5E4, 0x1AF660, 0x1AF690, 0x1AF6A0,
            0x1AF6B4, 0x1AF880, 0x1AF8C4, 0x1AF928, 0x1B00D4, 0x1B0194, 0x1B034C, 0x1B04BC, 0x1B052C, 0x1B0540,
            0x1B05F8, 0x1B0688, 0x1B06C4, 0x1B06FC, 0x1B0774, 0x1B08C8, 0x1B15E8, 0x1B1668, 0x1B1688, 0x1B16D0,
            0x1B16E4):
    ABS_SITES[_va] = (None, _RR)
for _va in (0x1AF678, 0x1AFBEC, 0x1B01E4, 0x1B0F3C, 0x1B1138, 0x1B171C):
    ABS_SITES[_va] = (None, _RR + 0x44)
ABS_SITES[0x1B0D0C] = (None, _RR + 0x28)
for _va in (0x1AF648, 0x1B1730):
    ABS_SITES[_va] = (None, _RR + BATTLE["kRaceRecordCount"])
for _va in (0x18543C, 0x187C80, 0x187E70):
    ABS_SITES[_va] = (None, BATTLE["kCarObjList"])
for _va in (0x1B02DC, 0x1B06C8, 0x1B06EC, 0x1B078C, 0x1B1700):
    ABS_SITES[_va] = (None, BATTLE["kRaceStandings"])
for _va in (0x1B037C, 0x1B0394, 0x1B068C, 0x1B14F4, 0x1B150C):
    ABS_SITES[_va] = (None, BATTLE["kRacePairs"])
ABS_SITES[0x1B061C] = (None, BATTLE["kRacePairs"] + 4)
# 128 hud: world tick lead-lap flags int[20] 0x484F58 (battle_layout.h kLeadLapFlags); driver 87 hit 0x4850B4.
for _va in (0x1B5A4C, 0x1B5B80):
    ABS_SITES[_va] = (None, BATTLE["kLeadLapFlags"])
WORD_PATCHES[0x001B4360] = (0x24060050, 0x24060000 | (BATTLE["kDriverWords"] * 4))  # memset driver table (DRIVER_SITES; 128 modes: all 130 words)
WORD_PATCHES[0x001B4720] = (0x24060050, 0x24060000 | (BATTLE["kMaxCars"] * 4))
_LT = BATTLE["kLapTableSlots"]
WORD_PATCHES[0x001B003C] = (0x24040054, 0x24040000 | ((_LT + 1) * 4))  # CarLapTable alloc
WORD_PATCHES[0x001B0084] = (0x24060050, 0x24060000 | (_LT * 4))        # CarLapTable clear
WORD_PATCHES[0x001B0054] = (0x24110014, 0x24110000 | _LT)              # capacity / RaceResults count
WORD_PATCHES[0x001B00B8] = (0x24040230, 0x24040000 | (_LT * 0x1C))     # RaceResults alloc
WORD_PATCHES[0x001AFFD0] = (0x2C620014, 0x2C620000 | _LT)
WORD_PATCHES[0x001B19A4] = (0x2E220014, 0x2E220000 | _LT)
_CS = BATTLE["kContestSlots"]
WORD_PATCHES[0x001B42E0] = (0x240B0013, 0x240B0000 | (_CS - 1))   # order init: last slot (ten per pass)
WORD_PATCHES[0x001BB830] = (0x28C20014, 0x28C20000 | _CS)         # rank rebuild: five per pass
WORD_PATCHES[0x001B43B0] = (0x24060050, 0x24060000 | (_CS * 4))   # memset rank A
_AIC_LAST = BATTLE["kAiCarInfoSlots"] - 1  # five-at-a-time walks count down from here
WORD_PATCHES[0x00137EF4] = (0x24110013, 0x24110000 | _AIC_LAST)
WORD_PATCHES[0x00137FD0] = (0x24130013, 0x24130000 | _AIC_LAST)
# Grid-sized locals: 0x15F7E8 copies each record's driver to sp+0 (room for 20); 0x15ED10 keeps 0xC per car at
# sp+0x5B0 (room for 20).
FRAME_GROW[0x0015F7E8] = (0x80, [(0x50, (BATTLE["kMaxCars"] - 20) * 4)])
for _va in (0x143100, 0x143140, 0x145654):
    ABS_SITES[_va] = (None, BATTLE["kAiDriverState"])
for _va in (0x16913C, 0x16918C, 0x169C40, 0x169E78, 0x16BC3C, 0x16BFD0, 0x16CB1C, 0x16E328, 0x16E380, 0x16E46C,
            0x16E528, 0x16E570, 0x191A10, 0x191FF0, 0x192358, 0x1923F0, 0x195BAC, 0x195BE8, 0x195C2C, 0x1964A8,
            0x196718, 0x19697C, 0x196FDC, 0x198788, 0x1987B0, 0x1987E0, 0x198830, 0x19204C, 0x194E58):
    ABS_SITES[_va] = (None, BATTLE["kDriverObjs"])
WORD_PATCHES[0x00194F34] = (0x2A220014, 0x2A220000 | BATTLE["kMaxCars"])
_DL = ((BATTLE["kMaxCars"] - 23) * 4 + 15) & ~15   # 0x194E18 stack driver lists (23 each native)
FRAME_GROW[0x00194E18] = (0x130, [(0x60, _DL), (0xC0, 2 * _DL)])
for _va in (0x220C38, 0x220E98, 0x220FE0, 0x221048, 0x2210A0, 0x2210D8):
    ABS_SITES[_va] = (None, BATTLE["kWheelTable"])
# Interlude / rolling-start cars 0x494F50 (20 x 0x14) -> kInterludeCars (kMaxCars x 0x14).
for _va in (0x1E8A48, 0x1E9698, 0x1E96CC, 0x1E99D4):
    ABS_SITES[_va] = (None, BATTLE["kInterludeCars"])
WORD_PATCHES[0x001E8A50] = (0x24060190, 0x24060000 | (BATTLE["kMaxCars"] * 0x14))
WORD_PATCHES[0x001E9DFC] = (0x2AE20014, 0x2AE20000 | BATTLE["kMaxCars"])
# Weapon registry 0x3CE3F8 (16 x 0xC, count +0xC0) -> kWeaponRegistry (kMaxCars x 0xC, count kWeaponRegistryCount).
for _va in (0x17DDB4, 0x17DE38, 0x17DE7C, 0x17DEBC):
    ABS_SITES[_va] = (None, BATTLE["kWeaponRegistry"])
# TrailerCar* table 0x3CF1A8 (20 ptrs) -> kTrailerCars (kMaxCars ptrs).
for _va in (0x1DAE7C, 0x1DB194, 0x1DB3E8, 0x1DBCB0):
    ABS_SITES[_va] = (None, BATTLE["kTrailerCars"])
# SPU command batch 0x4B2780 (200x0xC) & 0x4B3100 (200x8) -> kSpuCmdBatchA/B (kSpuCmdCap=1024).
for _va in (0x33B8BC, 0x33B8F4, 0x33B904, 0x33B954, 0x33BA8C):
    ABS_SITES[_va] = (None, BATTLE["kSpuCmdBatchA"])
for _va in (0x33B944, 0x33B9A0):
    ABS_SITES[_va] = (None, BATTLE["kSpuCmdBatchB"])
WORD_PATCHES[0x0033BA6C] = (0x288200C8, 0x28820000 | BATTLE["kSpuCmdCap"])
# Eve chassis handle scratch table 0x439500 (30 words) -> kEveChassisHandles (kChassisCapacity words).
for _va in (0x11FB78, 0x1200A0, 0x1202A8, 0x120308):
    ABS_SITES[_va] = (None, BATTLE["kEveChassisHandles"])
# Texture remap table 0x4CA6E8 (256 x 0x2C) -> kTexRemaps (kTexRemapCap entries): 0x34CA70 append, 0x34B448 lookup.
for _va, _w in ((0x34B490, 0x2663A6E8), (0x34CA98, 0x2504A6E8)):
    ABS_SITES[_va] = (_w, BATTLE["kTexRemaps"])
# Derby AI registry 0x482698 {ptr[20]; count} -> kDerbyAiList {ptr[kMaxCars]; count}: ctor 0x197890 appends
# one per derby AI driver without a bound, dtor 0x197758 removes, 0x194E18 updates each.
for _va, _w in ((0x19518C, 0x24432698), (0x197760, 0x24E92698), (0x19777C, 0x8CE22698), (0x1977A0, 0xACE22698),
                (0x19789C, 0x24C62698)):
    ABS_SITES[_va] = (_w, BATTLE["kDerbyAiList"])
# DriverMgr lists of the non-racing car types -> battle_layout kPaceCarList / kWreckerList / kTrailerDriverList
_CTRL_LIST_COUNTS = {}  # merged into IMM_REMAP_EXTRA below
# ({ptr[kMaxCars]; count}): base addresses, counts (native +0x20 / +8 / +0x20 off the base) and clear sizes.
for _va, _w, _dst in ((0x1B436C, 0x272450B8, "kPaceCarList"), (0x1B4380, 0x244450E0, "kWreckerList"),
                      (0x1B4394, 0x24645148, "kTrailerDriverList"), (0x1B4724, 0x26A450E0, "kWreckerList"),
                      (0x1B4734, 0x26C450B8, "kPaceCarList"), (0x1B4754, 0x27C45148, "kTrailerDriverList"),
                      (0x1B48B4, 0x263150B8, "kPaceCarList"), (0x1B4950, 0x263150E0, "kWreckerList"),
                      (0x1B4A24, 0x26315148, "kTrailerDriverList"), (0x1B4AFC, 0x26C350E0, "kWreckerList"),
                      (0x1B4B94, 0x26C250E0, "kWreckerList"), (0x1B4BE4, 0x26C350B8, "kPaceCarList"),
                      (0x1B4C7C, 0x26C250B8, "kPaceCarList"), (0x1B514C, 0x260350B8, "kPaceCarList"),
                      (0x1B5164, 0x260350B8, "kPaceCarList"), (0x1B51A4, 0x268350E0, "kWreckerList"),
                      (0x1B51E4, 0x26A35148, "kTrailerDriverList"), (0x1B5D18, 0x8E4450B8, "kPaceCarList"),
                      (0x1B5D24, 0x8E4450B8, "kPaceCarList"), (0x1B68C8, 0x248250B8, "kPaceCarList"),
                      (0x1B68D8, 0x8C8450B8, "kPaceCarList"), (0x1B7C08, 0x8E0450B8, "kPaceCarList"),
                      (0x1B7C30, 0x8E0450B8, "kPaceCarList"), (0x1B7C54, 0x8C4450B8, "kPaceCarList"),
                      (0x1B90E0, 0x8E0450B8, "kPaceCarList"), (0x1B9108, 0x8E0450B8, "kPaceCarList")):
    ABS_SITES[_va] = (_w, BATTLE[_dst])
for _va, _w in ((0x1B48BC, 0x8E320020), (0x1B48E0, 0x8E330020), (0x1B4928, 0x8E240020), (0x1B4944, 0xAE240020),
                (0x1B4C04, 0x8C620020), (0x1B4C38, 0x8E820020), (0x1B5168, 0x8C620020), (0x1B5194, 0x8E420020),
                (0x1B68CC, 0x8C430020), (0x1B4A30, 0x8E320020), (0x1B4A68, 0x8E230020), (0x1B4A88, 0xAE230020),
                (0x1B51E8, 0x8C620020), (0x1B5214, 0x8E420020), (0x1B4958, 0x8E320008), (0x1B497C, 0x8E330008),
                (0x1B49C4, 0x8E240008), (0x1B49E0, 0xAE240008), (0x1B4B1C, 0x8C620008), (0x1B4B50, 0x8E820008),
                (0x1B51A8, 0x8C620008), (0x1B51D4, 0x8E420008)):
    _CTRL_LIST_COUNTS[_va] = (_w, BATTLE["kMaxCars"] * 4)
for _va, _w in ((0x1B4374, 0x24060024), (0x1B4388, 0x2406000C), (0x1B439C, 0x24060024), (0x1B4730, 0x2406000C),
                (0x1B4740, 0x24060024), (0x1B4760, 0x24060024)):
    WORD_PATCHES[_va] = (_w, 0x24060000 | BATTLE["kCtrlListSize"])
WORD_PATCHES[0x00220C40] = (0x24060280, 0x24060000 | (BATTLE["kWheelEntries"] * 4))
WORD_PATCHES[0x002210C8] = (0x2412009F, 0x24120000 | (BATTLE["kWheelEntries"] - 1))
for _va in (0x227E3C, 0x227F60, 0x228180):
    ABS_SITES[_va] = (None, BATTLE["kWeaponObjs"])
WORD_PATCHES[0x00227ECC] = (0x2CC20014, 0x2CC20000 | BATTLE["kWeaponObjSlots"])
# Streaming request buffers (battle_layout.h kStreamReqs): base, stride, RPC size and the full check.
for _va in (0x33D238, 0x33D30C, 0x33D400, 0x33DBA4):
    ABS_SITES[_va] = (None, BATTLE["kStreamReqs"])
for _va, _w in ((0x33D21C, 0x24030140), (0x33D2D4, 0x24080140), (0x33D308, 0x24030140), (0x33D3F0, 0x24060140),
                (0x33DB84, 0x24060140)):
    WORD_PATCHES[_va] = (_w, (_w & 0xFFFF0000) | BATTLE["kStreamReqStride"])
for _va in (0x33D418, 0x33DBBC):
    WORD_PATCHES[_va] = (0x28620010, 0x28620000 | BATTLE["kStreamReqCap"])
FRAME_GROW[0x0015ED10] = (0x760, [(0x6A0, ((BATTLE["kMaxCars"] - 20) * 0xC + 15) & ~15)])
# Incident tick 0x1B6D68 builds a 0x7C struct at sp+0 for 0x257630/0x2568C0: count sp+0x28, one car ptr per
# driver at sp+0x2C (room for 20) right below the saved s0..s2/ra at sp+0x80. Past 20 drivers it smashed them
# and the caller's frame (0x1B6070's saved s0 = 0x179A20's step counter: endless world steps, strm panic).
_ITG = ((BATTLE["kMaxCars"] - 20) * 4 + 15) & ~15
FRAME_GROW[0x001B6D68] = (0xC0, [(0x80, _ITG)])
WORD_PATCHES[0x001B6D7C] = (0x2406007C, 0x2406007C + _ITG)   # memset the grown struct
# Standings sorts keep one int per driver (count 0x48522C) at sp+0 (room for 20) below saved regs at sp+0x50:
# 0x1B7A00 (UpdateDriverStandings tail, qsort 0x3A6130) and 0x1B4CB8.
FRAME_GROW[0x001B7A00] = (0x110, [(0x50, (BATTLE["kMaxCars"] - 20) * 4)])
FRAME_GROW[0x001B4CB8] = (0xB0, [(0x50, (BATTLE["kMaxCars"] - 20) * 4)])
# Debug "set %f %f" (0x15F1C0) stores one int per AI car (0x1385F8) at sp+0x10 (room for 20) below the sp+0x60
# buffer and saved regs; "dump follow" (0x1BA2B0) collects drivers at sp+0 (room for 4) below a name buffer.
FRAME_GROW[0x0015F1C0] = (0xC0, [(0x60, (BATTLE["kMaxCars"] - 20) * 4)])
FRAME_GROW[0x001BA2B0] = (0xC0, [(0x10, (BATTLE["kMaxCars"] - 4) * 4)])
# KillDerbyMaster (count at +0x2408 = kMaxCars slots) keeps one int per car at sp+0 (room for 20) right below
# its saved registers at sp+0x50: the tie list of the standings 0x144418 and the survivor list of the match end
# 0x1440B8. Past 20 cars they overwrote the saved s0 of 0x179A20's step loop (endless world steps, 0 frames drawn).
FRAME_GROW[0x00144418] = (0x70, [(0x50, ((BATTLE["kMaxCars"] - 20) * 4 + 15) & ~15)])
FRAME_GROW[0x001440B8] = (0x100, [(0x50, ((BATTLE["kMaxCars"] - 20) * 4 + 15) & ~15)])
IMM_REMAP_EXTRA = {0x0012B350: (0xAC8200D0, 0xD0 + _FW),
                   # WrangleMaster chase targets +0x40 -> battle_layout kWrangleTargets (update, reset, HUD arrow)
                   0x0015A08C: (0x26120040, BATTLE["kWrangleTargets"]), 0x0015A700: (0x26240040, BATTLE["kWrangleTargets"]),
                   0x0015B1D4: (0x8C420040, BATTLE["kWrangleTargets"]),
                   0x0017DDB8: (0x8C6200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DDE0: (0x8CC200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DDEC: (0xACC200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DE14: (0x8CC200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DE3C: (0x8CE200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DE4C: (0x8CE300C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DE5C: (0x8CE200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DE68: (0xACE200C0, BATTLE["kMaxCars"] * 0xC),
                   0x0017DE80: (0x8C4300C0, BATTLE["kMaxCars"] * 0xC),
                   0x00195190: (0x8C620050, BATTLE["kMaxCars"] * 4), 0x001951BC: (0x8E420050, BATTLE["kMaxCars"] * 4),
                   0x00197768: (0x8D280050, BATTLE["kMaxCars"] * 4), 0x00197790: (0xAD220050, BATTLE["kMaxCars"] * 4),
                   0x001977CC: (0xAD220050, BATTLE["kMaxCars"] * 4), 0x001978A8: (0x8CC50050, BATTLE["kMaxCars"] * 4),
                   0x001978C0: (0xACC50050, BATTLE["kMaxCars"] * 4),
                   0x001B469C: (0x8C430050, BATTLE["kMaxCars"] * 4), 0x001B46D0: (0x8E220050, BATTLE["kMaxCars"] * 4),
                   0x001B46E4: (0x8E220050, BATTLE["kMaxCars"] * 4), 0x001B4AB0: (0x8CA40050, BATTLE["kMaxCars"] * 4),
                   0x001B4AD8: (0xACA40050, BATTLE["kMaxCars"] * 4),
                   0x001B0098: (0xAE110050, BATTLE["kLapTableSlots"] * 4), 0x001B057C: (0x8C430050, BATTLE["kLapTableSlots"] * 4),
                   0x001B05B4: (0x8C620050, BATTLE["kLapTableSlots"] * 4), 0x001B0EDC: (0x8C430050, BATTLE["kLapTableSlots"] * 4),
                   0x001B0F18: (0x8C620050, BATTLE["kLapTableSlots"] * 4), 0x001B1548: (0x8CC20050, BATTLE["kLapTableSlots"] * 4),
                   0x001AF418: (0x8C6409A4, BATTLE["kRaceRecordCount"]),
                   0x001AF498: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001AF53C: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001AF5EC: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001AF664: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001AF6BC: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001AF888: (0x8CE309A4, BATTLE["kRaceRecordCount"]),
                   0x001AF8A4: (0x8CE409A4, BATTLE["kRaceRecordCount"]),
                   0x001AF8C8: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001AF930: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001B019C: (0xAC8009A4, BATTLE["kRaceRecordCount"]),
                   0x001B02E8: (0x8EA209A4, BATTLE["kRaceRecordCount"]),
                   0x001B02F4: (0xAEA209A4, BATTLE["kRaceRecordCount"]),
                   0x001B0350: (0x8C4209A4, BATTLE["kRaceRecordCount"]),
                   0x001B04E4: (0x8E0209A4, BATTLE["kRaceRecordCount"]),
                   0x001B04F0: (0x8E0209A4, BATTLE["kRaceRecordCount"]),
                   0x001B0554: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001B05FC: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001B0690: (0x8C4409A4, BATTLE["kRaceRecordCount"]),
                   0x001B06CC: (0x8E0509A4, BATTLE["kRaceRecordCount"]),
                   0x001B06D8: (0x8E0209A4, BATTLE["kRaceRecordCount"]),
                   0x001B070C: (0x8CA309A4, BATTLE["kRaceRecordCount"]),
                   0x001B0778: (0x8C6209A4, BATTLE["kRaceRecordCount"]),
                   0x001B07BC: (0x8E6209A4, BATTLE["kRaceRecordCount"]),
                   0x001B1670: (0x8C8209A4, BATTLE["kRaceRecordCount"]),
                   0x001B16AC: (0x8CE209A4, BATTLE["kRaceRecordCount"]),
                   0x00192054: (0x261E0050, BATTLE["kMaxCars"] * 4),  # 0x191F58 driver objs end ptr
                   0x001B42A4: (0x244C004C, (BATTLE["kContestSlots"] - 1) * 4)}  # order init: end pointer  # driver flag store through sp + i*4
for _va, _word in _BATTLE_SITES.items():
    WORD_PATCHES[_va] = (_word, (_word & 0xFFFF0000) | _BATTLE_OFFSET[_word & 0xFFFF])



# PhysMessage header (battle_layout.h kPhysMsg*): per-driver records move from +0x3B0 to the grown header tail.
IMM_REMAP_EXTRA.update({0x00176CF4: (0x24A53974, BATTLE["kPhysMsgHeader"]),   # pool size = header + objects
                        0x00177418: (0x26623974, BATTLE["kPhysMsgHeader"]),   # first object message
                        0x001795F4: (0x24423974, BATTLE["kPhysMsgHeader"]),
                        0x0020EFA4: (0x26323974, BATTLE["kPhysMsgHeader"]),
                        0x001B6B20: (0x246303B0, BATTLE["kPhysMsgDrivers"]),  # driver record copy
                        0x00153628: (0x248403B0, BATTLE["kPhysMsgDrivers"]),  # P2PMaster
                        0x0020EFF8: (0x241103B0, BATTLE["kPhysMsgDrivers"])}) # render -> CarMgr::info
IMM_REMAP_EXTRA.update(_CTRL_LIST_COUNTS)
# 128 modes: Checker::pool (0x168728 / 0x16A460, TGChecker 0x40 bytes, 40 = two per car) is a non-panicking pool
# (+0 = 0): once empty 0x12FBE0 returns 0 and 0x16A4F0 builds the checker at address 0, which links node 0x14
# into the trigger list 0x3CD9E0 as a self-loop (0x168EE0 spins forever: School Bus Race hang at 128 cars).
for _va in (0x00168750, 0x0016A4A0):  # both lazy creators (the first allocation makes the pool)
    WORD_PATCHES[_va] = (0x24060028, 0x24060000 | (2 * BATTLE["kMaxCars"]))
# 128 modes: Last Man Race elimination threshold (0x1B9650 lap line): v0 = cars - lap + 1 becomes the native
# scaled survivor count for any lap count (src/last_man.cpp); slt s6, v0, a1 (rank) then decides.
INJECT_BEFORE[0x001B9A00] = (0x0045B02A, "{ extern int32_t eod_last_man_survivors(uint32_t, int32_t);"
                             " R[2].sd[0] = (int64_t)eod_last_man_survivors(R[17].uw[0], R[5].sw[0]); }", [])
# 128 modes: race state loops over the driver table (all drivers +0x94 state / finish: race end 0x1B96D8,
# 0x1B88E0 x4, 0x1BAD10 x2, 0x1BB538) count down from 19 in steps of five or ten; past 20 cars the race never
# ended for the rest. From kMaxCars - 1 they cover 130 words (battle_layout kDriverWords, tail zero).
for _va, _w in ((0x1B8DF0, 0x24110013), (0x1B8F0C, 0x24050013), (0x1B902C, 0x24120013), (0x1B9170, 0x24110013),
                (0x1B96D8, 0x24050013), (0x1BAD90, 0x24040013), (0x1BAE38, 0x24050013), (0x1BB5C4, 0x24130013)):
    WORD_PATCHES[_va] = (_w, (_w & 0xFFFF0000) | (BATTLE["kMaxCars"] - 1))
# 128 modes: P2PMaster ranks int[20] +0x6EA8 and tail +0x6EF8..+0x6F18 move past kMaxCars 0x30 records
# (battle_layout.h kP2P*). Sites: the vtable methods 0x1523B0..0x154450 and 0x157958 (via the master at 0x3CD6C0).
STRUCT_GROW.append(([0x1535FC, 0x1540D8, 0x1531EC, 0x153340, 0x152CE8, 0x153848, 0x153880, 0x153D34, 0x153D68,
                     0x153FB4, 0x154080], 0x6EA8, 0x6EF8, BATTLE["kP2PRanks"]))
STRUCT_GROW.append(([0x1535F0, 0x1536C4, 0x1540E4, 0x1531D0, 0x1531DC, 0x153218, 0x152D6C, 0x1537D0, 0x1537DC,
                     0x15382C, 0x153864, 0x153A0C, 0x153A4C, 0x153B30, 0x153B84, 0x153CF8, 0x153D4C, 0x153EF4,
                     0x153F34, 0x153FF0, 0x154078, 0x152CDC, 0x154144, 0x1579DC,
                     0x152D50, 0x152CD4, 0x152D58,
                     0x153BF0, 0x153CE0, 0x15383C, 0x153CE8,
                     0x153D20, 0x154020, 0x152D9C, 0x153194, 0x1531A0,
                     0x1532A4, 0x1533B8, 0x1537C8, 0x154014, 0x152DAC, 0x153738,
                     0x1532C4, 0x1532F4, 0x1533DC, 0x152DE0, 0x152DDC,
                     0x1540F4, 0x1533D8, 0x154044, 0x152DFC,
                     0x1532C0, 0x1532FC, 0x152DF4, 0x154060], 0x6EF8, 0x6F18, BATTLE["kP2PTail"]))
WORD_PATCHES[0x001523C4] = (0x24046F18, 0x34040000 | BATTLE["kP2PSize"])  # ori: size > 0x7FFF
# Visual-car list accesses. The first 20 slots stay in EE RAM for compatibility.
# Indexed reads keep their slot IDs. Ordered reads use a scoped, dense view for
# the two renderers and the per-car transform update. Original and EOD_DIFF
# still execute the equivalent guest operations in the runtime helpers.
VISUAL_CAR_TRAVERSALS = {0x0020F4A0, 0x00218E68, 0x0021C370}
VISUAL_CAR_SLOT_READS = {
    0x0020F5AC: 0x8C430000,  # orphan auxiliary camera
    0x00218FF8: 0x8C540000,  # current viewport car
    0x0021C148: 0x8C620000,  # shared chassis
    0x0021CA34: 0x8C820000,  # orphan slot accessor
    0x00227B48: 0x8C650000, 0x00227CDC: 0x8C660000, 0x00227FC0: 0x8CA40000,  # weapon helpers
    0x002E7518: 0x8EA40000, 0x002E77F0: 0x8C420000,  # car audio
    0x00307158: 0x8C450000, 0x0030CE70: 0x8CA40000,  # effects
    0x0031C144: 0x8C640000, 0x0032DD48: 0x8C430000,  # water and effects
}
VISUAL_CAR_ORDERED_READS = {
    0x0020F4CC: 0x8E040000,                                  # frame renderer
    0x00218EA0: 0x8E421C90, 0x00218EBC: 0x8C500000,          # LOD pass
    0x00218FB8: 0x8C620000, 0x00218FE8: 0x8CC41C90,
    0x0021900C: 0x8C440000, 0x00219034: 0x8C620000,          # non-viewport cars
    0x0021C38C: 0x8C441C90, 0x0021C3A8: 0x8E040000,          # transform update
}
VISUAL_CAR_LIMITS = {
    0x0020F4C0: 0x2A220014, 0x00218FC4: 0x28A20014, 0x0021903C: 0x29620014,
}
# The LOD batch builds a second array (other cars) in the first 80 stack bytes.
# Only accesses to that array can extend into host storage. Its saved registers
# and all other guest stack accesses stay at their original offsets.
VISUAL_CAR_BATCH_READS = {
    0x0021909C: 0x8FA80000, 0x00219150: 0x8D480000, 0x002191F8: 0x8D480004,
    0x002193AC: 0x8FA40000, 0x002193BC: 0x8E040000, 0x002193CC: 0x8E040000,
    0x002193E8: 0x8E040000, 0x002193F8: 0x8E040004, 0x00219400: 0x8E040008,
    0x00219404: 0x8E04000C, 0x00219414: 0x8E040000, 0x00219440: 0x8FA40000,
    0x00219450: 0x8E040000, 0x00219460: 0x8E040000, 0x00219478: 0x8E040000,
    0x00219488: 0x8E040004, 0x00219490: 0x8E040008, 0x00219494: 0x8E04000C,
    0x002194A4: 0x8E040000, 0x002194C0: 0x8C500000,
}
VISUAL_CAR_REGISTER, VISUAL_CAR_UNREGISTER, VISUAL_CAR_BATCH_WRITE = 0x00217FD8, 0x00218290, 0x00219020
VISUAL_CAR_RESETS = {0x0021DF68: 0xAC911CE0, 0x0021E080: 0xAC601CE0}
VISUAL_CAR_BATCH_OWNER = 0x00218E8C
VISUAL_CAR_COCKPIT_CALL = 0x00219520
VISUAL_CAR_PATCH_SITES = {
    **VISUAL_CAR_SLOT_READS, **VISUAL_CAR_ORDERED_READS, **VISUAL_CAR_LIMITS,
    **VISUAL_CAR_BATCH_READS, **VISUAL_CAR_RESETS,
    VISUAL_CAR_REGISTER: 0xAC710000, VISUAL_CAR_UNREGISTER: 0xAC400000,
    VISUAL_CAR_BATCH_WRITE: 0xAC640000, VISUAL_CAR_BATCH_OWNER: 0x8C820040,
    VISUAL_CAR_COCKPIT_CALL: 0x0C08630E,
}


def check_patch_sites(elf):
    """Refuse to translate a different executable with these addresses."""
    for va in DRIVER_SITES:
        w = elf.read32(va)
        if w & 0xFFFF != 0x5230 or ((w >> 26) != 0x09 and (w >> 26) not in SETUP_LS):
            raise SystemExit("driver table site %08x: %08x" % (va, w))
    for va, (old, _c, _l) in INJECT_BEFORE.items():
        if elf.read32(va) != old:
            raise SystemExit("inject site %08x: expected %08x, found %08x" % (va, old, elf.read32(va)))
    # A loop that was half moved reads the old, empty table: 0x1B46BC / 0x1B46F4 were missed once, so no driver
    # was ever freed and each race pinned 15 MB. Every use of a moved address near a listed site must be listed.
    for va in list(ABS_SITES):
        w = elf.read32(va)
        for near in range(va - 0x100, va + 0x100, 4):
            n = elf.read32(near)
            if near not in ABS_SITES and (n & 0xFFFF) == (w & 0xFFFF) and (n >> 26) in (0x09, 0x23, 0x2B) and (w >> 26) == 0x09:
                raise SystemExit("abs site %08x (%08x) uses the moved table of %08x but is not listed" % (near, n, va))
    for va, (old, new) in list(ABS_SITES.items()):
        w = elf.read32(va)
        if (w & 0xFFFF) not in (0xD768, 0xD774, 0xD110, 0x5030, 0x52F0, 0x5340, 0x50F0, 0x3F30, 0x3F74, 0x3F58, 0x48D4, 0xE4F8, 0x48E0, 0x3E90, 0x3E94, 0xD528, 0xE718, 0x1E10, 0x20A8, 0x8240, 0x4F50, 0xE3F8, 0xF1A8, 0x2780, 0x3100, 0x9500, 0xA6E8, 0x2698, 0x50B8, 0x50E0, 0x5148, 0x4F58, 0x7238, 0x7250, 0x0CF8, 0x0CF9, 0x0D10, 0x0D28, 0x0D40) or (old is not None and w != old):
            raise SystemExit("abs site %08x: %08x" % (va, w))
        ABS_SITES[va] = (w, new)
    for va, (old, new) in IMM_REMAP_EXTRA.items():
        if elf.read32(va) != old:
            raise SystemExit("imm site %08x" % va)
        IMM_REMAP[va] = (old, new)
    for sites, lo, hi, new_lo in STRUCT_GROW:
        for va in sites:
            w = elf.read32(va)
            if lo == 0x7C and hi == 0xF8 and 0x12BBD8 <= va < 0x12BC6C and (((w >> 21) & 31) == 29 or not (((w >> 26) in SETUP_LS or (w >> 26) == 0x09) and lo <= (w & 0xFFFF) < hi)):
                continue  # 12BBD8 copy prologue: only its struct tail accesses

            imm = w & 0xFFFF
            if ((w >> 26) not in SETUP_LS and (w >> 26) != 0x09) or not lo <= imm < hi:
                raise SystemExit("struct grow site %08x: %08x is not a load/store in [%x, %x)" % (va, w, lo, hi))
            IMM_REMAP[va] = (w, new_lo + imm - lo)
    for va, (old, _new) in WORD_PATCHES.items():
        if elf.read32(va) != old:
            raise SystemExit("patch site %08x: expected %08x, found %08x" % (va, old, elf.read32(va)))
    for va, old in VISUAL_CAR_PATCH_SITES.items():
        if elf.read32(va) != old:
            raise SystemExit("visual car site %08x: expected %08x, found %08x" % (va, old, elf.read32(va)))
    for va, old in {**SETUP_GLOBAL_SITES, **SETUP_SIZE_SITES, **PARTICIPANT_SITES, **PARTICIPANT_SITES_AI, **{k: v[0] for k, v in DAVMAP_GLOBAL_SITES.items()},
                    **{k: v[0] for k, v in IMM_REMAP.items()}}.items():
        if elf.read32(va) != old:
            raise SystemExit("race setup site %08x: expected %08x, found %08x" % (va, old, elf.read32(va)))
    for va, old in CONTEST_TABLE_SITES.items():
        if elf.read32(va) != old:
            raise SystemExit("contest site %08x: expected %08x, found %08x" % (va, old, elf.read32(va)))


def m_ls(gen, name, w, va, rs, rt, rd, sa, imm, si, ea):
    return getattr(gen, "i_" + name)(w, va, rs, rt, rd, sa, imm, si, ea)


class Gen:
    def __init__(self, elf, funcs, tables, hle, syms=None):
        self.elf = elf
        self.funcs = funcs          # set of function start addresses
        self.tables = tables        # jr_addr -> targets
        self.hle = hle              # addr -> replaced (body not generated)
        self.syms = syms or {}      # addr -> (name, tag, note)

    def word(self, va):
        patch = WORD_PATCHES.get(va)
        return patch[1] if patch else self.elf.read32(va)

    def addr_expr(self, base, off):
        if base == 0:
            return hx(off)
        if off == 0:
            return "R[%d].uw[0]" % base
        return "(R[%d].uw[0] + %s)" % (base, simm(off))

    def op(self, va, davmap_stack=False, setup_owner=None):
        """Return C for one non-control-flow instruction."""
        w = self.word(va)
        i = rz.Instruction(w, va, CAT)
        name = i.getOpcodeName()
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        rd = (w >> 11) & 31
        sa = (w >> 6) & 31
        imm = w & 0xFFFF
        si = sx16(imm)
        if va in IMM_REMAP:
            si = IMM_REMAP[va][1]
        ea = self.addr_expr(rs, si)
        if va in CONTEST_TABLE_SITES:
            # Absolute runtime-owned table: the paired lui of 0x003C0000 may be
            # shared with Eve-table accesses, so only this addiu changes.
            return set_s32(rt, hx(BATTLE["kContestTable"] + si - 0x61A8))
        if va in VISUAL_CAR_PATCH_SITES:
            if va in VISUAL_CAR_SLOT_READS:
                return set_s32(rt, f"eod_visual_car_slot_read({ea})")
            if va in VISUAL_CAR_ORDERED_READS:
                return set_s32(rt, f"eod_visual_car_ordered_read(eod_visual_cars, {ea})")
            if va in VISUAL_CAR_LIMITS:
                return set64(rt, f"{S64(rs)} < eod_visual_car_order_limit(eod_visual_cars)")
            if va in VISUAL_CAR_BATCH_READS:
                return set_s32(rt, f"eod_visual_car_batch_read(eod_visual_cars, {ea})")
            if va == VISUAL_CAR_BATCH_OWNER:
                return set_s32(rt, f"eod_visual_car_batch_owner_slot({U32(rs)})")
            if va == VISUAL_CAR_BATCH_WRITE:
                return f"eod_visual_car_batch_write(eod_visual_cars, {ea}, {U32(rt)});"
            if va == VISUAL_CAR_REGISTER:
                return f"eod_visual_car_register({ea}, {U32(rt)});"
            if va == VISUAL_CAR_UNREGISTER:
                return f"eod_visual_car_unregister({ea}, {U32(16)});"
            return "eod_visual_car_reset(); " + self.i_sw(w, va, rs, rt, rd, sa, imm, si, ea)
        if va in PARTICIPANT_SITES:
            return set_s32(rt, hx(BATTLE["kParticipantTable"]))
        if va in PARTICIPANT_SITES_AI:
            return set_s32(rt, hx(BATTLE["kAiChaseTable"]))
        if va in DAVMAP_GLOBAL_SITES:
            return set_s32(rt, hx(BATTLE["kDavmapGlobal"] + DAVMAP_GLOBAL_SITES[va][1]))
        if va in ABS_SITES:
            if name in ("addiu", "daddiu"):
                return set_s32(rt, hx(ABS_SITES[va][1]))
            return m_ls(self, name, w, va, rs, rt, rd, sa, imm, si, hx(ABS_SITES[va][1]))
        if va in DRIVER_SITE_SET:
            if name in ("addiu", "daddiu"):
                return set_s32(rt, hx(BATTLE["kDriverTable"]))
            return m_ls(self, name, w, va, rs, rt, rd, sa, imm, si, hx(BATTLE["kDriverTable"]))
        if va in SETUP_GLOBAL_SITES:
            native = BATTLE["kSetupGlobalNative"]
            target = (0x00490000 + si) - native
            moved = hx(BATTLE["kSetupGlobal"] + (target + BATTLE["kSetupGrowth"] if target >= BATTLE["kSetupTail"] else target))
            if name in ("addiu", "daddiu"):
                return set_s32(rt, moved)
            ea = moved
            return m_ls(self, name, w, va, rs, rt, rd, sa, imm, si, ea)
        if va in SETUP_SIZE_SITES:
            size = BATTLE["kSetupClear"] + BATTLE["kSetupGrowth"]
            if va == 0x00210E5C:  # a0 = the WD being cleared
                return set_s32(rt, "(eod_setup_is_wd(%s) ? %s : %s)" % (U32(4), hx(size), hx(BATTLE["kSetupClear"])))
            return set_s32(rt, hx(size))
        if setup_owner is not None and rs == 29:
            chassis = SETUP_CHASSIS.get(getattr(self, 'cur_func', None))
            cgrow = BATTLE["kChassisGrowth"] if chassis is not None else 0
            growth = BATTLE["kSetupGrowth"] + cgrow
            if name in ("addiu", "daddiu", "addi") and rt == 29 and si in (-setup_owner, setup_owner):
                if si < 0:
                    return set_s32(29, "%s - %s" % (U32(29), hx(setup_owner + growth))) + " eod_setup_enter(R[29].uw[0]);"
                return "eod_setup_leave(R[29].uw[0]); " + set_s32(29, "%s + %s" % (U32(29), hx(setup_owner + growth)))
            if si >= BATTLE["kSetupTail"]:
                shift = BATTLE["kSetupGrowth"]
                if chassis is not None and si >= chassis + BATTLE["kChassisArrayEnd"]:
                    shift += cgrow
                ea = "(%s + %s)" % (U32(29), hx(si + shift))
                if name in ("addiu", "daddiu", "addi"):
                    return set_s32(rt, ea)
        elif rs not in (0, 29) and SETUP_FIX_LO <= si <= SETUP_FIX_HI:
            if name in ("addiu", "daddiu", "addi"):
                return set_s32(rt, "eod_setup_fix(%s + %s)" % (U32(rs), hx(si)))
            if (w >> 26) in SETUP_LS:
                ea = "eod_setup_fix(%s)" % ea
        grow = FRAME_GROW.get(getattr(self, 'cur_func', None))
        if grow and grow[1][-1][1] and rs == 29:
            frame, steps = grow
            total = steps[-1][1]
            if name in ("addiu", "daddiu", "addi") and rt == 29 and si in (-frame, frame):
                return set_s32(29, "%s %s %s" % (U32(29), "-" if si < 0 else "+", hx(frame + total)))
            shift = 0
            for at, sh in steps:
                if si >= at:
                    shift = sh
            if shift:
                ea = "(%s + %s)" % (U32(29), hx(si + shift))
                if name in ("addiu", "daddiu", "addi"):
                    return set_s32(rt, ea)
        if davmap_stack and rs == 29:
            # DAVMapMakeForEve's used-vehicle array begins at sp+A00 and
            # occupies320 words before locals at sp+F00. With >320 vehicle
            # records its native clear corrupts spilled arguments (F28) and
            # eventually saved registers. Relocate only the following slots;
            # all earlier arrays/call argument homes keep their native layout.
            if si >= 0xF00:
                ea = "(%s + eod_davmap_stack_growth)" % ea
            if name in ("addiu", "addi"):
                if rt == 29 and si in (-0x1010, 0x1010):
                    sign = "-" if si < 0 else "+"
                    return set_s32(rt, "%s + %s %s eod_davmap_stack_growth" % (U32(rs), hx(si), sign))
                if si >= 0xF00:
                    return set_s32(rt, "%s + %s + eod_davmap_stack_growth" % (U32(rs), hx(si)))

        # COP1 encodings rabbitizer doesn't know
        if (w & 0xFFE0003F) == 0x46000004:
            return "%s = fsqrt_ps2(%s);" % (F(sa), F(rt))
        if (w >> 26) == 0 and (w & 0x3F) in (0x00, 0x02, 0x03, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F) and rd == 0:
            return ""  # shift into $zero: no effect (also covers data words executed as code)
        if (w >> 26) == 0x10 and rd == 25 and rs in (0, 4):
            if rs == 0:
                return set_s32(rt, "ee_mfpc(%d)" % (w & 0x7FF))
            return "ee_mtpc(%d, %s);" % (w & 0x7FF, U32(rt))

        m = getattr(self, "i_" + name.replace(".", "_"), None)
        if m is None:
            if not i.isValid():
                return "ee_bad_instruction(%s, %s);" % (hx(va), hx(w))
            raise Unsupported("%08x: %s" % (va, i.disassemble()))
        return m(w, va, rs, rt, rd, sa, imm, si, ea)

    # ---- ALU
    def i_nop(self, *a):
        return ""

    def i_sync(self, *a):
        return ""

    def i_sync_p(self, *a):
        return ""

    def i_cache(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_cache(%d, %s);" % (rt, ea)

    def i_lui(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "(int64_t)(int32_t)%s" % hx(imm << 16))

    def i_addiu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rt, "%s + %s" % (U32(rs), hx(si)))

    i_addi = i_addiu

    def i_daddiu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "%s + (uint64_t)(int64_t)%s" % (U64(rs), simm(si)))

    i_daddi = i_daddiu

    def i_slti(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "%s < %sll" % (S64(rs), simm(si)))

    def i_sltiu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "%s < (uint64_t)(int64_t)%s" % (U64(rs), simm(si)))

    def i_andi(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "%s & %s" % (U64(rs), hx(imm)))

    def i_ori(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "%s | %s" % (U64(rs), hx(imm)))

    def i_xori(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rt, "%s ^ %s" % (U64(rs), hx(imm)))

    def i_addu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s + %s" % (U32(rs), U32(rt)))

    i_add = i_addu

    def i_subu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s - %s" % (U32(rs), U32(rt)))

    i_sub = i_subu

    def i_daddu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        if rt == 0:
            return set64(rd, U64(rs))
        if rs == 0:
            return set64(rd, U64(rt))
        return set64(rd, "%s + %s" % (U64(rs), U64(rt)))

    i_dadd = i_daddu

    def i_dsubu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s - %s" % (U64(rs), U64(rt)))

    i_dsub = i_dsubu

    def i_and(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s & %s" % (U64(rs), U64(rt)))

    def i_or(self, w, va, rs, rt, rd, sa, imm, si, ea):
        if rt == 0:
            return set64(rd, U64(rs))
        return set64(rd, "%s | %s" % (U64(rs), U64(rt)))

    def i_xor(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s ^ %s" % (U64(rs), U64(rt)))

    def i_nor(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "~(%s | %s)" % (U64(rs), U64(rt)))

    def i_slt(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s < %s" % (S64(rs), S64(rt)))

    def i_sltu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s < %s" % (U64(rs), U64(rt)))

    def i_movz(self, w, va, rs, rt, rd, sa, imm, si, ea):
        if rd == 0:
            return ""
        return "if (%s == 0) %s" % (U64(rt), set64(rd, U64(rs)))

    def i_movn(self, w, va, rs, rt, rd, sa, imm, si, ea):
        if rd == 0:
            return ""
        return "if (%s != 0) %s" % (U64(rt), set64(rd, U64(rs)))

    # shifts
    def i_sll(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s << %d" % (U32(rt), sa))

    def i_srl(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s >> %d" % (U32(rt), sa))

    def i_sra(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s >> %d" % (S32(rt), sa))

    def i_sllv(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s << (%s & 31)" % (U32(rt), U32(rs)))

    def i_srlv(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s >> (%s & 31)" % (U32(rt), U32(rs)))

    def i_srav(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rd, "%s >> (%s & 31)" % (S32(rt), U32(rs)))

    def i_dsll(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s << %d" % (U64(rt), sa))

    def i_dsrl(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s >> %d" % (U64(rt), sa))

    def i_dsra(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s >> %d" % (S64(rt), sa))

    def i_dsll32(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s << %d" % (U64(rt), sa + 32))

    def i_dsrl32(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s >> %d" % (U64(rt), sa + 32))

    def i_dsra32(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s >> %d" % (S64(rt), sa + 32))

    def i_dsllv(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s << (%s & 63)" % (U64(rt), U32(rs)))

    def i_dsrlv(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s >> (%s & 63)" % (U64(rt), U32(rs)))

    def i_dsrav(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "%s >> (%s & 63)" % (S64(rt), U32(rs)))

    # multiply / divide (pipeline 0 and 1)
    def _mul(self, kind, pipe, rs, rt, rd):
        return "ee_%s(%d, %d, %d, %d);" % (kind, pipe, rd, rs, rt)

    def i_mult(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("mult", 0, rs, rt, rd)

    def i_multu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("multu", 0, rs, rt, rd)

    def i_mult1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("mult", 1, rs, rt, rd)

    def i_multu1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("multu", 1, rs, rt, rd)

    def i_madd(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("madd", 0, rs, rt, rd)

    def i_maddu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("maddu", 0, rs, rt, rd)

    def i_madd1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("madd", 1, rs, rt, rd)

    def i_maddu1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._mul("maddu", 1, rs, rt, rd)

    def i_div(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_div(0, %d, %d);" % (rs, rt)

    def i_divu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_divu(0, %d, %d);" % (rs, rt)

    def i_div1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_div(1, %d, %d);" % (rs, rt)

    def i_divu1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_divu(1, %d, %d);" % (rs, rt)

    def i_mfhi(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "g_ee.hi.ud[0]")

    def i_mflo(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "g_ee.lo.ud[0]")

    def i_mfhi1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "g_ee.hi.ud[1]")

    def i_mflo1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "g_ee.lo.ud[1]")

    def i_mthi(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.hi.ud[0] = %s;" % U64(rs)

    def i_mtlo(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.lo.ud[0] = %s;" % U64(rs)

    def i_mthi1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.hi.ud[1] = %s;" % U64(rs)

    def i_mtlo1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.lo.ud[1] = %s;" % U64(rs)

    def i_mfsa(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set64(rd, "g_ee.sa")

    def i_mtsa(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.sa = %s & 127;" % U32(rs)

    def i_mtsab(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.sa = ((%s ^ %s) & 15) * 8;" % (U32(rs), hx(imm))

    def i_mtsah(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "g_ee.sa = ((%s ^ %s) & 7) * 16;" % (U32(rs), hx(imm))

    # ---- loads / stores
    def _load(self, fn, rt, ea, signed64):
        if rt == 0:
            return "(void)%s(%s);" % (fn, ea)
        return set64(rt, "%s(%s)" % (fn, ea)) if not signed64 else set64(rt, "(int64_t)%s(%s)" % (fn, ea))

    def i_lb(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("(int8_t)MEM_LB", rt, ea, True)

    def i_lbu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("MEM_LB", rt, ea, False)

    def i_lh(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("(int16_t)MEM_LH", rt, ea, True)

    def i_lhu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("MEM_LH", rt, ea, False)

    def i_lw(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("(int32_t)MEM_LW", rt, ea, True)

    def i_lwu(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("MEM_LW", rt, ea, False)

    def i_ld(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return self._load("MEM_LD", rt, ea, False)

    def i_lq(self, w, va, rs, rt, rd, sa, imm, si, ea):
        if rt == 0:
            return "(void)MEM_LW(%s);" % ea
        return "MEM_LQ(%s, &R[%d]);" % (ea, rt)

    def i_lwl(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rt == 0 else "ee_lwl(%d, %s);" % (rt, ea)

    def i_lwr(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rt == 0 else "ee_lwr(%d, %s);" % (rt, ea)

    def i_ldl(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rt == 0 else "ee_ldl(%d, %s);" % (rt, ea)

    def i_ldr(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rt == 0 else "ee_ldr(%d, %s);" % (rt, ea)

    def i_sb(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SB(%s, (uint8_t)%s);" % (ea, U32(rt))

    def i_sh(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SH(%s, (uint16_t)%s);" % (ea, U32(rt))

    def i_sw(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SW(%s, %s);" % (ea, U32(rt))

    def i_sd(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SD(%s, %s);" % (ea, U64(rt))

    def i_sq(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SQ(%s, &R[%d]);" % (ea, rt)

    def i_swl(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_swl(%d, %s);" % (rt, ea)

    def i_swr(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_swr(%d, %s);" % (rt, ea)

    def i_sdl(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_sdl(%d, %s);" % (rt, ea)

    def i_sdr(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_sdr(%d, %s);" % (rt, ea)

    def i_lwc1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "%s = MEM_LW(%s);" % (FU(rt), ea)

    def i_swc1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SW(%s, %s);" % (ea, FU(rt))

    def i_lqc2(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_LQ(%s, (R128*)&VU0.vf[%d]);" % (ea, rt) if rt else "(void)0;"

    def i_sqc2(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "MEM_SQ(%s, (const R128*)&VU0.vf[%d]);" % (ea, rt)

    # ---- system
    def i_syscall(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_syscall(%s);" % hx(va)

    def i_break(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_break(%s, %s);" % (hx(va), hx(w))

    def i_ei(self, *a):
        return "ee_ei();"

    def i_di(self, *a):
        return "ee_di();"

    def i_mfc0(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rt, "ee_mfc0(%d)" % rd) if rt else "(void)ee_mfc0(%d);" % rd

    def i_mtc0(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_mtc0(%d, %s);" % (rd, U32(rt))

    # ---- FPU
    def i_mfc1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rt, FU(rd))

    def i_mtc1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "%s = %s;" % (FU(rd), U32(rt))

    def i_cfc1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rt, "ee_cfc1(%d)" % rd)

    def i_ctc1(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "ee_ctc1(%d, %s);" % (rd, U32(rt))

    def _f3(self, w):
        return (w >> 6) & 31, (w >> 11) & 31, (w >> 16) & 31   # fd, fs, ft

    def i_add_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fadd_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_sub_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fsub_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_mul_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fmul_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_div_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fdiv_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_sqrt_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fsqrt_ps2(%s);" % (F(fd), F(ft))

    def i_rsqrt_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = frsqrt_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_abs_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = %s & 0x7FFFFFFFu;" % (FU(fd), FU(fs))

    def i_neg_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = %s ^ 0x80000000u;" % (FU(fd), FU(fs))

    def i_mov_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = %s;" % (FU(fd), FU(fs))

    def i_max_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fmax_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_min_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fmin_ps2(%s, %s);" % (F(fd), F(fs), F(ft))

    def i_adda_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FACC = fadd_ps2(%s, %s);" % (F(fs), F(ft))

    def i_suba_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FACC = fsub_ps2(%s, %s);" % (F(fs), F(ft))

    def i_mula_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FACC = fmul_ps2(%s, %s);" % (F(fs), F(ft))

    def i_madda_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FACC = fadd_ps2(FACC, fmul_ps2(%s, %s));" % (F(fs), F(ft))

    def i_msuba_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FACC = fsub_ps2(FACC, fmul_ps2(%s, %s));" % (F(fs), F(ft))

    def i_madd_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fadd_ps2(FACC, fmul_ps2(%s, %s));" % (F(fd), F(fs), F(ft))

    def i_msub_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = fsub_ps2(FACC, fmul_ps2(%s, %s));" % (F(fd), F(fs), F(ft))

    def i_cvt_s_w(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "%s = (float)FPR[%d].s;" % (F(fd), fs)

    def i_cvt_w_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FPR[%d].s = fcvtw_ps2(%s);" % (fd, F(fs))

    def i_c_eq_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FCC = fcmp_eq(%s, %s);" % (F(fs), F(ft))

    def i_c_lt_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FCC = fcmp_lt(%s, %s);" % (F(fs), F(ft))

    def i_c_le_s(self, w, *a):
        fd, fs, ft = self._f3(w)
        return "FCC = fcmp_le(%s, %s);" % (F(fs), F(ft))

    def i_c_f_s(self, w, *a):
        return "FCC = 0;"

    # ---- COP2 (VU0 macro mode)
    def i_qmfc2_ni(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rt == 0 else "memcpy(&R[%d], &VU0.vf[%d], 16);" % (rt, rd)

    i_qmfc2_i = i_qmfc2_ni

    def i_qmtc2_ni(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rd == 0 else "memcpy(&VU0.vf[%d], &R[%d], 16);" % (rd, rt)

    def i_qmtc2_i(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "" if rd == 0 else "vu0_sync(); memcpy(&VU0.vf[%d], &R[%d], 16);" % (rd, rt)

    def i_cfc2_ni(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rt, "vu0_cfc2(%d)" % rd) if rt else ""

    def i_cfc2_i(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return set_s32(rt, "(vu0_sync(), vu0_cfc2(%d))" % rd) if rt else "vu0_sync();"

    def i_ctc2_ni(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "vu0_ctc2(%d, %s);" % (rd, U32(rt))

    def i_ctc2_i(self, w, va, rs, rt, rd, sa, imm, si, ea):
        return "vu0_sync(); vu0_ctc2(%d, %s);" % (rd, U32(rt))

    def vu_macro(self, w, va):
        return "vu0_macro(%s);" % hx(w)

    # ---- MMI (128-bit parallel)
    def _mmi(self, name, w):
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        rd = (w >> 11) & 31
        sa = (w >> 6) & 31
        return "mmi_%s(%d, %d, %d, %d);" % (name, rd, rs, rt, sa)


MMI_OPS = """paddh padduw paddw pand pcgth pcpyh pcpyld pcpyud pextlb pextlh pextlw
pextub pextuw phmadh pinth pmaxh pminh pnor por ppacb ppach psllh psrah psrlh
psrlw psubb psubw pxor qfsrv paddb psubh paddsw psubsw pcgtw pcgtb pceqw pceqh
pceqb pmaxw pminw pextlb pexeh pexew prevh pexch pexcw pmfhi pmflo pmthi pmtlo
pcpyh pcpyld pcpyud pinteh pmultw pmultuw pmaddw pmadduw psllvw psrlvw psravw
psraw psllw paddub psubub pabsh pabsw padsbh pmulth pmaddh phmsbh pdivw pdivuw
pdivbw pmfhl.lw pmfhl.uw pmfhl.slw pmfhl.lh pmfhl.sh pmthl.lw pext5 ppac5 plzcw""".split()


def _make_mmi(name):
    def f(self, w, *a):
        return self._mmi(name.replace(".", "_"), w)
    return f


for _n in MMI_OPS:
    setattr(Gen, "i_" + _n.replace(".", "_"), _make_mmi(_n))


# Fixed, unrolled transfers in the retail car physics producer. The loop counters,
# delay slots and EE interrupt checks around these blocks stay in generated code.
PHYSICS_TRANSFERS = {
    # address: (upload, EE base register, qwords, alternate VF1/VF2)
    0x1DE8D8: (True, 16, 11, True),
    0x1DE944: (True, 18, 3, False),
    0x1DE968: (True, 2, 4, False),
    0x1DE9B0: (True, 2, 12, True),
    0x1DECFC: (False, 16, 11, True),
    0x1DED74: (False, 18, 3, False),
    0x1DED98: (False, 2, 4, False),
}


def physics_transfer(gen, va):
    upload, base, count, alternating = PHYSICS_TRANSFERS[va]
    for row in range(count):
        vf = 1 + (row % 2 if alternating else 0)
        mem = ((0x36 if upload else 0x3E) << 26) | (base << 21) | (vf << 16) | (row * 16)
        if upload:
            pair = (mem, 0x4BE1037D | (vf << 11))  # LQC2 then SQI
        else:
            pair = (0x4BE00B7C | (vf << 16), mem)  # LQI then SQC2
        if (gen.word(va + row * 8), gen.word(va + row * 8 + 4)) != pair:
            raise SystemExit("unexpected physics transfer at %08x" % (va + row * 8))
    name = "stage" if upload else "collect"
    return f"eod_physics_{name}({U32(base)}, {count}, {int(alternating)});", count * 2


# Native blocks inside retail matrix and VIF initialization producers.
# Check every word and interior branch target before replacing a block.
NATIVE_MATRIX_BLOCKS = {
    0x38A60C: ((0x4BE821BC, 0x4BE828BD, 0x4BE830BE, 0x4BE83A4B), "eod_matrix_product_column();"),
    0x38AE8C: ((0x4BE0012C, 0x4A202128, 0x4BE5233D, 0x4BE62B3D, 0x4BE7333D), "eod_matrix_identity_rows();"),
    0x3590A0: ((0x4BE1033C,), "eod_matrix_seed_camera_row();"),
    # VPU_STAT.VBS1 is owned by the offload worker. Keep the polling back edge.
    0x3892CC: ((0x4846E800,), "R[6].ud[0] = eod_vif1_worker_status();"),
    0x3892EC: ((0x4846E800,), "R[6].ud[0] = eod_vif1_worker_status();"),
    0x3894C8: ((0x4846E800,), "R[6].ud[0] = eod_vif1_worker_status();"),
    # Write-only FBRST reads as zero. The reset strobe has no latched state.
    0x388930: ((0x4844E000, 0x34840200, 0x48C4E000), "R[4].ud[0] = 0x200;"),
}


# --------------------------------------------------------- function emitter
class FuncEmitter:
    def __init__(self, gen, start, addrs, kind):
        self.g = gen
        self.start = start
        self.addrs = addrs
        self.aset = set(addrs)
        self.kind = kind
        self.labels = set()
        self.calls = set()
        self.lines = []

    def ins(self, va):
        return rz.Instruction(self.g.word(va), va, CAT)

    def is_func(self, va):
        return va in self.g.funcs

    def local(self, va):
        """Can va be reached with a goto inside this function?"""
        return va in self.aset and (va == self.start or not self.is_func(va))

    def ref(self, va):
        self.calls.add(va)
        return "f_%08X" % va

    def jump_to(self, target, back_edge_check=True):
        """C statement(s) transferring control to target (no delay slot)."""
        if self.local(target):
            self.labels.add(target)
            if target <= self.cur and back_edge_check:
                if self.g.hle.get(target) == "idle":
                    return "{ IDLE_CHECK(); goto L_%08X; }" % target
                return "{ IRQ_CHECK(); goto L_%08X; }" % target
            return "goto L_%08X;" % target
        if target in self.g.funcs:
            return "{ %s(); return; }" % self.ref(target)
        return "{ ee_jump_unknown(%s); return; }" % hx(target)

    def collect_labels(self):
        for va in self.addrs:
            i = self.ins(va)
            if i.isBranch() or i.getOpcodeName() == "j":
                t = i.getBranchVramGeneric() if i.isBranch() else i.getInstrIndexAsVram()
                if self.local(t):
                    self.labels.add(t)
            if va in INJECT_BEFORE:
                self.labels.update(INJECT_BEFORE[va][2])
            if va in self.g.tables:
                for t in self.g.tables[va]["targets"]:
                    if self.local(t):
                        self.labels.add(t)

    def delay(self, va):
        """C for the delay slot instruction at va."""
        i = self.ins(va)
        if i.hasDelaySlot():
            return "ee_bad_instruction(%s, 0); /* branch in delay slot */" % hx(va)
        return self.g_op(va)

    def g_op(self, va):
        i = self.ins(va)
        w = i.getRaw()
        # COP2 macro instructions (CO bit set)
        if (w >> 26) == 0x12 and (w >> 25) & 1:
            return self.g.vu_macro(w, va)
        frame = SETUP_OWNERS.get(self.start, 0)
        self.g.cur_func = self.start
        return self.g.op(va, davmap_stack=self.start == 0x0012A700, setup_owner=frame if frame else None)

    def branch_cond(self, i, w):
        name = i.getOpcodeName()
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        base = name[:-1] if i.isBranchLikely() else name
        if base == "beq":
            return "%s == %s" % (U64(rs), U64(rt))
        if base == "bne":
            return "%s != %s" % (U64(rs), U64(rt))
        if base == "blez":
            return "%s <= 0" % S64(rs)
        if base == "bgtz":
            return "%s > 0" % S64(rs)
        if base == "bltz":
            return "%s < 0" % S64(rs)
        if base == "bgez":
            return "%s >= 0" % S64(rs)
        if base == "bc1f":
            return "!FCC"
        if base == "bc1t":
            return "FCC"
        if base == "bc0f":
            return "!ee_cpcond0()"
        if base == "bc0t":
            return "ee_cpcond0()"
        raise Unsupported(name)

    def emit(self):
        g = self.g
        out = self.lines
        self.collect_labels()
        body = []
        if self.start == 0x0012A700:
            # Native profiles have <=320 vehicles and retain exact stack
            # addresses. Larger opt-in rosters get an aligned scratch extension
            # derived from the same native count used by the clear loop.
            body += ["  const uint32_t eod_davmap_vehicle_count = MEM_LW(0x00439704);",
                     "  const uint32_t eod_davmap_stack_growth = eod_davmap_vehicle_count > 320 ? ((eod_davmap_vehicle_count - 320) * 4 + 15) & ~15u : 0;"]
        addrs = self.addrs
        n = len(addrs)
        k = 0
        if addrs and addrs[0] != self.start:
            # code at lower addresses was pulled in (tail jumps): enter at the top
            self.labels.add(self.start)
            body.append("  goto L_%08X;" % self.start)
        while k < n:
            va = addrs[k]
            self.cur = va
            i = self.ins(va)
            w = i.getRaw()
            name = i.getOpcodeName()
            lab = ("L_%08X:; /* %s */" % (va, g.syms[va][0]) if va in g.syms else "L_%08X:;" % va) if va in self.labels else None
            if lab:
                body.append(lab)
            if va in INJECT_BEFORE:
                body.append("  " + INJECT_BEFORE[va][1])
            if va in NATIVE_MATRIX_BLOCKS:
                expected, call = NATIVE_MATRIX_BLOCKS[va]
                span = list(range(va, va + len(expected) * 4, 4))
                if (addrs[k:k + len(expected)] != span or any(a in self.labels for a in span[1:]) or
                        tuple(g.word(a) for a in span) != expected):
                    raise SystemExit("unexpected native matrix/VIF block at %08x" % va)
                body.append("  " + call)
                k += len(expected)
                continue
            if self.start == 0x002EF6E0:
                if va == 0x002EF96C:
                    if w != 0x4A000038:
                        raise SystemExit("unexpected ribbon VCALLMS at %08x" % va)
                    body.append("  eod_ribbon_strip_build();")
                    k += 1
                    continue
                if w == 0x4BE1137C:
                    # LQI VF1,(VI2++) and LQI VF2,(VI2++) return a position
                    # and its attributes before the EE stores either qword.
                    if addrs[k+1] != va+4 or g.word(va+4) != 0x4BE2137C or va+4 in self.labels:
                        raise SystemExit("unexpected ribbon readback at %08x" % va)
                    body.append("  eod_ribbon_next_vertex();")
                    k += 2
                    continue
                if w in (0x48461801, 0x48C21000, 0x4A0002FF):
                    call = {0x48461801: set_s32(6, "(vu0_sync(), VU0.vi[3] & 0xffffu)"),
                            0x48C21000: "VU0.vi[2] = R[2].uw[0] & 0xffffu;",
                            0x4A0002FF: "eod_vu0_interlock();"}[w]
                    body.append("  " + call)
                    k += 1
                    continue
            if self.start == 0x001DE7B0:
                if va == 0x1DEA4C:
                    if w != 0x4A000038:
                        raise SystemExit("unexpected vehicle physics launch at %08x" % va)
                    body.append("  eod_vehicle_physics_step();")
                    k += 1
                    continue
                if va in PHYSICS_TRANSFERS:
                    call, words = physics_transfer(g, va)
                    span = range(va, va + words * 4, 4)
                    if addrs[k:k + words] != list(span) or any(a in self.labels for a in span[1:]):
                        raise SystemExit("non-contiguous or targeted physics transfer at %08x" % va)
                    body.append("  " + call)
                    k += words
                    continue
                if w == 0x4A0002FF:  # VNOP interlocks with pending Q/P
                    body.append("  eod_physics_interlock();")
                    k += 1
                    while (k < n and addrs[k] == addrs[k - 1] + 4 and
                           addrs[k] not in self.labels and g.word(addrs[k]) == w):
                        k += 1
                    continue
                if w in (0x48C20801, 0x48C30800, 0x48C21000, 0x48C41800):
                    body.append(f"  VU0.vi[{(w >> 11) & 31}] = {U32((w >> 16) & 31)} & 0xFFFFu;")
                    k += 1
                    continue
            if name == "eret":
                body.append("  ee_eret();")
                body.append("  return;")
                k += 1
                continue
            if not i.hasDelaySlot():
                if not i.isValid() and not ((w & 0xFFE0003F) == 0x46000004 or ((w >> 26) == 0x10 and ((w >> 11) & 31) == 25)
                                            or ((w >> 26) == 0 and (w & 0x3F) in (0x00, 0x02, 0x03, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F) and ((w >> 11) & 31) == 0)):
                    body.append("  ee_bad_instruction(%s, %s);" % (hx(va), hx(w)))
                    body.append("  return;")
                    k += 1
                    continue
                c = self.g_op(va)
                if c:
                    body.append("  " + c)
                if name == "eret":
                    body.append("  return;")
                    k += 1
                    continue
                nxt = va + 4
                k += 1
                if (k >= n or addrs[k] != nxt):
                    body.append("  " + self.jump_to(nxt, False))
                continue

            # control transfer with delay slot
            dva = va + 4
            dcode = self.delay(dva)
            after = va + 8
            k += 1
            if k < n and addrs[k] == dva:
                k += 1  # consume delay slot
            dslot_is_target = dva in self.labels
            if name == "jal":
                t = i.getInstrIndexAsVram()
                body.append("  R[31].ud[0] = %s; %s" % (hx(after), dcode))
                if va == VISUAL_CAR_COCKPIT_CALL:
                    body.append(f"  if (!eod_visual_cars || {U32(4)}) {self.ref(t)}();")
                elif t in g.funcs:
                    sym = g.syms.get(t)
                    comment = (" /* %s */" % sym[0]) if sym else ""
                    body.append("  %s();%s" % (self.ref(t), comment))
                else:
                    body.append("  ee_call_unknown(%s);" % hx(t))
                self.fallthrough(body, after, k)
            elif name == "jalr":
                rs = (w >> 21) & 31
                rd = (w >> 11) & 31
                body.append("  { uint32_t t = %s; %s %s ee_call(t); }" % (
                    U32(rs), ("R[%d].ud[0] = %s;" % (rd, hx(after))) if rd else "", dcode))
                self.fallthrough(body, after, k)
            elif name == "jr":
                rs = (w >> 21) & 31
                if rs == 31:
                    body.append("  %s" % dcode)
                    body.append("  return;")
                elif va in g.tables:
                    body.append("  { uint32_t t = %s; %s" % (U32(rs), dcode))
                    body.append("    switch (t) {")
                    for t in sorted(set(g.tables[va]["targets"])):
                        body.append("    case %s: %s" % (hx(t), self.jump_to(t)))
                    body.append("    default: ee_jump(t); return; } }")
                else:
                    body.append("  { uint32_t t = %s; %s ee_jump(t); return; }" % (U32(rs), dcode))
            elif name == "j":
                t = i.getInstrIndexAsVram()
                body.append("  %s" % dcode)
                body.append("  " + self.jump_to(t))
            elif i.isBranch():
                t = i.getBranchVramGeneric()
                cond = self.branch_cond(i, w)
                likely = i.isBranchLikely()
                uncond = i.isUnconditionalBranch()
                if uncond:
                    body.append("  %s" % dcode)
                    body.append("  " + self.jump_to(t))
                elif likely:
                    body.append("  if (%s) { %s %s }" % (cond, dcode, self.jump_to(t)))
                    self.fallthrough(body, after, k)
                else:
                    body.append("  { int c_ = %s; %s if (c_) %s }" % (cond, dcode, self.jump_to(t)))
                    self.fallthrough(body, after, k)
            else:
                raise Unsupported("%08x %s" % (va, i.disassemble()))
            if dslot_is_target:
                # something branches straight into our delay slot: emit it again
                body.append("  " + self.jump_to(after, False))
                body.append("L_%08X:;" % dva)
                body.append("  " + dcode)
                body.append("  " + self.jump_to(after, False))
        return body

    def fallthrough(self, body, after, k):
        if k >= len(self.addrs) or self.addrs[k] != after:
            body.append("  " + self.jump_to(after, False))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(ROOT, "gen"))
    ap.add_argument("--bucket", type=lambda x: int(x, 0), default=0x6000, help="bytes of code per output file")
    ap.add_argument("--only", help="comma separated list of function addresses (debug)")
    args = ap.parse_args()

    elf = Elf(os.path.join(ROOT, "SLUS_209.10"))
    check_patch_sites(elf)
    # This VIF0 DMA chain uploads exactly 65 pairs to address zero. The
    # producer at 0x2EF6E0 draws the returned list with ImmediateVertex.
    from vurecomp import Prog
    payload = elf.file_offset(0x003BD2C8)
    code = elf.data[payload:payload + 65 * 8]
    if (elf.read32(0x003BD2C4) != 0x4A410000 or
            hashlib.sha256(code).hexdigest() != "394294ebf9a48171d5b8faa78eb533d9e5a84c47efc8be3eb5984f9a2dae02d8"):
        raise SystemExit("unexpected ribbon microprogram")
    ribbon = Prog(0, code.ljust(4096, b"\0"), [0], flags=True)
    ribbon.analyze()
    ribbon_code = "\n".join(ribbon.emit("ribbon_strip", fixed_entry=True))
    os.makedirs(args.out, exist_ok=True)
    write_if_changed(os.path.join(args.out, "ribbon_strip.inc"), ribbon_code + "\n")
    fj = json.load(open(os.path.join(ROOT, "build", "functions.json")))
    funcs = {f["addr"]: f for f in fj["functions"]}
    tables = {int(k): v for k, v in fj["jump_tables"].items()}
    hle = load_hle(os.path.join(ROOT, "config", "hle.txt"))
    syms = load_symbols(os.path.join(ROOT, "config", "symbols.txt"))
    gen = Gen(elf, set(funcs), tables, hle, syms)

    os.makedirs(args.out, exist_ok=True)
    only = set(int(x, 16) for x in args.only.split(",")) if args.only else None

    files = []
    errors = 0
    for addr in sorted(funcs):
        if only and addr not in only:
            continue
        f = funcs[addr]
        mode = hle.get(addr, "")
        if mode == "replace":
            continue
        fname = "f_%08X_orig" % addr if mode == "wrap" else "f_%08X" % addr
        addrs = [a for (lo, hi) in f["ranges"] for a in range(lo, hi, 4)]
        fe = FuncEmitter(gen, addr, addrs, f["kind"])
        try:
            body = fe.emit()
        except Unsupported as e:
            print("unsupported in %08x: %s" % (addr, e))
            errors += 1
            body = ["  ee_bad_instruction(%s, 0); /* unsupported: %s */" % (hx(addr), str(e).replace("*/", ""))]
        sym = syms.get(addr)
        if sym:
            sname, stag, snote = sym
            tag_s = (" %s" % stag) if stag else ""
            note_s = (" -- %s" % snote.replace("*/", "* /")) if snote else ""
            hdr_comment = "/* %08X %s%s (%s, %d instructions)%s */" % (
                addr, sname, tag_s, f["kind"], len(addrs), note_s)
        else:
            hdr_comment = "/* %08X  (%s, %d instructions) */" % (addr, f["kind"], len(addrs))
        context = addr in VISUAL_CAR_TRAVERSALS
        if context and mode != "wrap":
            raise SystemExit("visual car traversal %08x requires a wrap" % addr)
        signature = (f"f_{addr:08X}_cars(VisualCarTraversal *eod_visual_cars)"
                     if context else f"{fname}(void)")
        text = ["", hdr_comment, f"void {signature} {{", "  EE_FUNC_ENTRY(0x%08X);" % addr]
        text += [l for l in body if l.strip()]
        text.append("}")
        if context:
            text.append(f"void {fname}(void) {{ f_{addr:08X}_cars(NULL); }}")
        # bucket by address so that local changes only touch one file
        bucket = (addr - 0x100000) // args.bucket
        while len(files) <= bucket:
            files.append([])
        files[bucket].append("\n".join(text))

    hdr = ["/* generated by tools/recomp.py - do not edit */", "#pragma once", "#ifdef __cplusplus",
           'extern "C" {', "#endif"]
    for addr in sorted(funcs):
        hdr.append("void f_%08X(void);" % addr)
        if hle.get(addr) == "wrap":
            hdr.append("void f_%08X_orig(void);" % addr)
    hdr += ["#ifdef __cplusplus", "}", "#endif", ""]
    write_if_changed(os.path.join(args.out, "funcs.h"), "\n".join(hdr))

    for n, chunk in enumerate(files):
        src = ["/* generated by tools/recomp.py - do not edit */", '#include "ee.h"', '#include "funcs.h"', ""]
        if any("eod_matrix_" in function or "eod_vif1_" in function for function in chunk):
            src.insert(3, '#include "matrix_producer.h"')
        if any("eod_visual_car_" in function for function in chunk):
            src.insert(3, '#include "visual_car_list.h"')
        if any("eod_physics_stage(" in function for function in chunk):
            src.insert(3, '#include "physics_transfer.h"')
        src += chunk
        write_if_changed(os.path.join(args.out, "rec_%03d.c" % n), "\n".join(src) + "\n")
    # remove stale files
    for fn in os.listdir(args.out):
        if fn.startswith("rec_") and fn.endswith(".c") and int(fn[4:7]) >= len(files):
            os.remove(os.path.join(args.out, fn))

    tab = ["/* generated by tools/recomp.py - do not edit */", '#include "ee.h"', '#include "funcs.h"', "",
           "const EEFuncEntry ee_func_table[] = {"]
    for addr in sorted(funcs):
        tab.append("  { 0x%08X, f_%08X }," % (addr, addr))
    import binascii
    tab += ["};", "const unsigned ee_func_table_size = %d;" % len(funcs),
            "const uint32_t ee_elf_crc32 = 0x%08X;" % (binascii.crc32(elf.data) & 0xFFFFFFFF),
            "const uint32_t ee_elf_size = %d;" % len(elf.data), ""]
    write_if_changed(os.path.join(args.out, "table.c"), "\n".join(tab))
    print("wrote %d files, %d functions, %d errors" % (len(files), len(funcs), errors))
    if not only and not errors and os.path.abspath(args.out) == os.path.join(ROOT, "gen"):
        import gen_inputs
        gen_inputs.write_stamp(args.out)
    return 1 if errors else 0


def load_symbols(path):
    """config/symbols.txt: '<addr> <name> [V|I]  # <note>'."""
    out = {}
    if os.path.exists(path):
        for raw in open(path):
            body, _, comment = raw.partition("#")
            parts = body.split()
            if len(parts) >= 2:
                addr = int(parts[0], 16)
                name = parts[1]
                tag = parts[2] if len(parts) >= 3 and parts[2] in ("[V]", "[I]") else ""
                out[addr] = (name, tag, comment.strip())
    return out


def load_hle(path):
    """config/hle.txt: '<addr> replace|wrap [name]'.

    replace: no code is generated; the runtime defines f_<addr>.
    wrap:    the original is generated as f_<addr>_orig and the runtime
             defines f_<addr> (which may call the original).
    idle:    <addr> heads a loop that polls memory an interrupt handler
             changes; its back edge waits for the next event (IDLE_CHECK).
    """
    out = {}
    if os.path.exists(path):
        for line in open(path):
            line = line.split("#")[0].strip()
            if line:
                parts = line.split()
                mode = parts[1] if len(parts) > 1 else "replace"
                if mode not in ("replace", "wrap", "idle"):
                    raise SystemExit("hle.txt: bad mode %r" % mode)
                out[int(parts[0], 16)] = mode
    return out


def write_if_changed(path, text):
    if os.path.exists(path) and open(path).read() == text:
        return
    open(path, "w").write(text)


if __name__ == "__main__":
    sys.exit(main())
