// The short scenes before a race.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010B000(void), f_001155C8(void), f_00119290(void), f_00125388(void), f_0012DC38(void), f_0012E7D0(void), f_00175468(void);
void f_00175648(void), f_001766F8(void), f_00176710(void), f_00176768(void), f_001EBE78(void), f_001ED1E8(void), f_001ED1F0(void);
void f_001ED1F8(void), f_001ED248(void), f_001ED2E0(void), f_001ED340(void), f_001ED400(void), f_001ED940(void), f_001EE4C0(void);
void f_001EE6A0(void), f_001EEBF8(void), f_00207A58(void), f_00211200(void), f_00212500(void), f_002126C0(void), f_00212778(void);
void f_00212D58(void), f_002277D8(void), f_002A0F40(void), f_002A0F88(void), f_002A0FB0(void), f_002A10C0(void), f_002A1108(void);
void f_0032EF80(void), f_0032FAB0(void), f_00330790(void), f_00331DF0(void), f_00331E48(void), f_0034D7D0(void), f_0039BD68(void);
void f_0039C428(void), f_003A3CC8(void), f_003A4D78(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void);
void f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001EBE78(void) {
    Frame frame(0xC0);
    int32_t v17 = call(f_0012E7D0, 0x1EBEBC, 0x210, 0x401A18 /* "menu" */);
    i32(0x3CF33C) = v17;
    call(f_003A5FD0, 0x1EBED0, v17, 0, 0x210);
    int32_t v26 = i32(0x3CF33C);
    i32(v26 + 8) = 0xB;
    i32(v26 + 4) = 0x401A20 /* "INTERLUDE EDITOR" */;
    int32_t v32 = call(f_0012E7D0, 0x1EBEF4, 0xB0, 0x401A38);
    i32(v32 + 8) = 1;
    i32(v32 + 0xC) = 0;
    i32(v32 + 4) = 0x1EA6B8;
    i32(v32 + 0x14) = 0x1F0AF8;
    i32(v32 + 0x1C) = 0;
    i32(v32 + 0x18) = 2;
    i32(v32 + 0x24) = 0x1F0C88;
    i32(v32 + 0x28) = 3;
    i32(v32 + 0x2C) = 0;
    i32(v32 + 0x34) = 0x1F0C88;
    i32(v32 + 0x38) = 4;
    i32(v32 + 0x44) = 0x1F0C88;
    i32(v32 + 0x3C) = 0;
    i32(v32 + 0x48) = 5;
    i32(v32 + 0x54) = 0x1F0C88;
    i32(v32 + 0x4C) = 0;
    i32(v32 + 0x58) = 6;
    i32(v32 + 0x64) = 0x1F0C88;
    i32(v32 + 0x5C) = 0;
    i32(v32 + 0x68) = 7;
    i32(v32 + 0x6C) = 0;
    i32(v26) = v32;
    i32(v32) = 0x401A40 /* "Add text message..." */;
    i32(v32 + 0x10) = 0x401A58 /* "Set camera here..." */;
    i32(v32 + 0x20) = 0x401A70 /* "Add effect..." */;
    i32(v32 + 0x30) = 0x401A80 /* "Add sound..." */;
    i32(v32 + 0x40) = 0x401A90 /* "Teleport cars..." */;
    i32(v32 + 0x50) = 0x401AA8 /* "Set AI thinking..." */;
    i32(v32 + 0x60) = 0x401AC0 /* "Wait until..." */;
    i32(v32 + 0x78) = 0xB;
    i32(v32 + 0x70) = 0x401AD0 /* "List events..." */;
    i32(v32 + 0x74) = 0x1F0AC8;
    i32(v32 + 0x7C) = 0;
    i32(v32 + 0x80) = 0x401AE0 /* "Set duration" */;
    int32_t v93 = i32(0x3CF33C);
    i32(v32 + 0xA0) = 0x401B08 /* "Global event time..." */;
    i32(v32 + 0x90) = 0x401AF0 /* "Reload Interlude" */;
    i32(v32 + 0x88) = 0xC;
    i32(v32 + 0x8C) = 0;
    i32(v32 + 0x84) = 0x1EA6B8;
    i32(v32 + 0x98) = 8;
    i32(v32 + 0x9C) = 0;
    i32(v32 + 0x94) = 0x1F0C88;
    i32(v32 + 0xA8) = 9;
    i32(v32 + 0xAC) = 0;
    i32(v93 + 0x94) = 0x401B20 /* "GLOBAL EVENT TIME" */;
    i32(v93 + 0x98) = 3;
    i32(v32 + 0xA4) = 0x1F0C88;
    int32_t v103 = call(f_0012E7D0, 0x1EC0C4, 0x30, 0x401A38);
    int32_t v107 = i32(0x3CF33C);
    i32(v103 + 4) = 0x1EA6B8;
    i32(v103 + 8) = 0xA;
    i32(v103 + 0xC) = 0;
    i32(v103 + 0x10) = 0x401B40 /* "Turn Off" */;
    i32(v103 + 0x14) = 0x1EBDB8;
    i32(v103 + 0x20) = 0x401B50 /* "Cancel" */;
    i32(v103) = 0x401B38 /* "Set" */;
    i32(v103 + 0x1C) = 0;
    i32(v103 + 0x18) = 0;
    i32(v93 + 0x90) = v103;
    i32(v103 + 0x2C) = 0;
    i32(v107 + 0xA4) = 0x401B58 /* "SET GLOBAL TIME" */;
    i32(v107 + 0xA8) = 2;
    i32(v103 + 0x24) = 0x1F0C88;
    i32(v103 + 0x28) = 0;
    int32_t v129 = call(f_0012E7D0, 0x1EC160, 0x20, 0x401A38);
    int32_t v133 = i32(0x3CF33C);
    i32(v129) = 0x401B38 /* "Set" */;
    i32(v129 + 4) = 0x1EBDD8;
    i32(v129 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v129 + 8) = 0;
    i32(v129 + 0xC) = 0;
    i32(v107 + 0xA0) = v129;
    i32(v129 + 0x1C) = 0;
    i32(v133 + 0x84) = 0x401B68 /* "REALLY RELOAD?" */;
    i32(v133 + 0x88) = 2;
    i32(v129 + 0x14) = 0x1EAF10;
    i32(v129 + 0x18) = 0;
    int32_t v145 = call(f_0012E7D0, 0x1EC1C4, 0x20, 0x401A38);
    int32_t v149 = i32(0x3CF33C);
    i32(v145) = 0x401B78;
    i32(v145 + 0x10) = 0x401B80 /* "Yes, Reload" */;
    i32(v145 + 4) = 0x1F0C88;
    i32(v145 + 0x14) = 0x1EBCF8;
    i32(v145 + 8) = 0;
    i32(v145 + 0xC) = 0;
    i32(v133 + 0x80) = v145;
    i32(v145 + 0x1C) = 0;
    i32(v149 + 0xC4) = 0x401B90 /* "SET DURATION" */;
    i32(v149 + 0xC8) = 2;
    i32(v145 + 0x18) = 0;
    int32_t v165 = call(f_0012E7D0, 0x1EC238, 0x20, 0x401A38);
    int32_t v169 = i32(0x3CF33C);
    i32(v165) = 0x401BA0 /* "Set Duration" */;
    i32(v165 + 4) = 0x1EBC80;
    i32(v165 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v165 + 8) = 0;
    i32(v165 + 0xC) = 0;
    i32(v149 + 0xC0) = v165;
    i32(v165 + 0x1C) = 0;
    i32(v169 + 0x14) = 0x401BB0 /* "ENTER MSG TO DISPLAY" */;
    i32(v169 + 0x18) = 2;
    i32(v165 + 0x14) = 0x1EAF10;
    i32(v165 + 0x18) = 0;
    int32_t v183 = call(f_0012E7D0, 0x1EC2A4, 0x20, 0x401A38);
    int32_t v187 = i32(0x3CF33C);
    i32(v183) = 0x401BC8 /* "Set Message" */;
    i32(v183 + 4) = 0x1EAE90;
    i32(v183 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v183 + 8) = 0;
    i32(v183 + 0xC) = 0;
    i32(v169 + 0x10) = v183;
    i32(v183 + 0x1C) = 0;
    i32(v187 + 0x34) = 0x401BD8 /* "EFFECTS" */;
    i32(v187 + 0x38) = 2;
    i32(v183 + 0x14) = 0x1EAF10;
    i32(v183 + 0x18) = 0;
    int32_t v201 = call(f_0012E7D0, 0x1EC310, 0x20, 0x401A38);
    int32_t v204 = i32(0x3CF33C);
    i32(v201) = 0x401BE0 /* "Add Fadeout" */;
    i32(v201 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v204 + 0x24) = 0x401BF0 /* "MOVE CAM TO DEST" */;
    i32(v201 + 4) = 0x1EAE38;
    i32(v201 + 8) = 0;
    i32(v201 + 0xC) = 0;
    i32(v187 + 0x30) = v201;
    i32(v201 + 0x1C) = 0;
    i32(v204 + 0x28) = 2;
    i32(v201 + 0x14) = 0x1F0C88;
    i32(v201 + 0x18) = 0;
    int32_t v219 = call(f_0012E7D0, 0x1EC37C, 0x20, 0x401A38);
    int32_t v223 = i32(0x3CF33C);
    i32(v219) = 0x401C08 /* "Ok-I'm at the destination" */;
    i32(v219 + 8) = 0x20;
    i32(v219 + 4) = 0x1EA6C0;
    i32(v219 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v219 + 0xC) = 0;
    i32(v204 + 0x20) = v219;
    i32(v219 + 0x14) = 0x1EAE30;
    i32(v219 + 0x1C) = 0;
    i32(v223 + 0x204) = 0x401C28 /* "TRANSITION TIME? (SECS)" */;
    i32(v223 + 0x208) = 2;
    i32(v219 + 0x18) = 0;
    int32_t v238 = call(f_0012E7D0, 0x1EC3EC, 0x20, 0x401A38);
    int32_t v242 = i32(0x3CF33C);
    i32(v238) = 0x401C40 /* "Set Camera" */;
    i32(v238 + 4) = 0x1EA738;
    i32(v238 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v238 + 8) = 0;
    i32(v238 + 0xC) = 0;
    i32(v223 + 0x200) = v238;
    i32(v238 + 0x14) = 0x1EAE30;
    i32(v242 + 0x48) = 7;
    i32(v238 + 0x1C) = 0;
    i32(v242 + 0x44) = 0x401C50 /* "TYPE OF SOUND" */;
    i32(v238 + 0x18) = 0;
    int32_t v254 = call(f_0012E7D0, 0x1EC450, 0x70, 0x401A38);
    i32(v254 + 4) = 0x1F0888;
    i32(v254 + 0xC) = 0x3CF304;
    i32(v254 + 8) = 4;
    i32(v254 + 0x1C) = 0x3CF308;
    i32(v254 + 0x14) = 0x1F0870;
    i32(v254 + 0x18) = 4;
    int32_t v273 = i32(0x3CF33C);
    i32(v254 + 0x2C) = 0x3CF2FC;
    i32(v254 + 0x24) = 0x1F08B8;
    i32(v254 + 0x28) = 4;
    i32(v254 + 0x3C) = 0x3CF300;
    i32(v254 + 0x38) = 4;
    i32(v254 + 0x34) = 0x1F08A0;
    i32(v254 + 0x10) = 0x401C68 /* "Random" */;
    i32(v254) = 0x401C60 /* "Music" */;
    i32(v254 + 0x60) = 0x401B50 /* "Cancel" */;
    i32(v254 + 0x20) = 0x401C70 /* "Overlap" */;
    i32(v254 + 0x30) = 0x401C78 /* "Immediate" */;
    i32(v254 + 0x40) = 0x401C88 /* "Set Sample..." */;
    i32(v254 + 0x50) = 0x401C98 /* "Set Sound" */;
    i32(v273 + 0x1F4) = 0x401CA8 /* "SET SAMPLE ID" */;
    i32(v254 + 0x48) = 0x1F;
    i32(v273 + 0x1F8) = 2;
    i32(v254 + 0x44) = 0x1EA6B8;
    i32(v254 + 0x4C) = 0;
    i32(v254 + 0x54) = 0x1EB230;
    i32(v254 + 0x5C) = 0;
    i32(v254 + 0x58) = 0;
    i32(v242 + 0x40) = v254;
    i32(v254 + 0x6C) = 0;
    i32(v254 + 0x64) = 0x1F0C88;
    i32(v254 + 0x68) = 0;
    int32_t v307 = call(f_0012E7D0, 0x1EC598, 0x20, 0x401A38);
    int32_t v310 = i32(0x3CF33C);
    i32(frame.sp) = v310;
    i32(v307) = 0x401CB8 /* "Set Sample" */;
    i32(v307 + 4) = 0x1EB1F0;
    i32(v307 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v307 + 8) = 4;
    i32(v307 + 0xC) = 0;
    i32(v273 + 0x1F0) = v307;
    i32(v310 + 0x58) = 3;
    i32(v307 + 0x14) = 0x1EAF10;
    i32(v307 + 0x18) = 4;
    i32(v307 + 0x1C) = 0;
    i32(v310 + 0x54) = 0x401CC8 /* "TELEPORT TYPE" */;
    int32_t v326 = call(f_0012E7D0, 0x1EC60C, 0x30, 0x401A38);
    int32_t v331 = i32(0x3CF33C);
    i32(v326 + 4) = 0x1F07D0;
    i32(v326) = 0x401CD8 /* "Starting positions" */;
    i32(v326 + 8) = 0xD;
    i32(v326 + 0xC) = 0;
    i32(v326 + 0x10) = 0x401CF0 /* "World point" */;
    i32(v326 + 0x18) = 0x10;
    i32(v326 + 0x20) = 0x401B50 /* "Cancel" */;
    i32(v326 + 0x1C) = 0;
    i32(v326 + 0x14) = 0x1F07A8;
    int32_t v344 = i32(frame.sp);
    i32(v331 + 0xD4) = 0x401D00 /* "OFFSET" */;
    i32(v326 + 0x24) = 0x1EB330;
    i32(v344 + 0x50) = v326;
    i32(v326 + 0x2C) = 0;
    i32(v331 + 0xD8) = 2;
    i32(v326 + 0x28) = 0;
    int32_t v352 = call(f_0012E7D0, 0x1EC6A8, 0x20, 0x401A38);
    int32_t v356 = i32(0x3CF33C);
    i32(v352 + 4) = 0x1F05C0;
    i32(v352 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v352) = 0x401D08 /* "Continue" */;
    i32(v352 + 8) = 0xE;
    i32(v352 + 0xC) = 0;
    i32(v331 + 0xD0) = v352;
    i32(v352 + 0x14) = 0x1EB330;
    i32(v352 + 0x1C) = 0;
    i32(v356 + 0xE4) = 0x401D18 /* "TELEPORT WHO?" */;
    i32(v356 + 0xE8) = 2;
    i32(v352 + 0x18) = 0;
    int32_t v369 = call(f_0012E7D0, 0x1EC710, 0x20, 0x401A38);
    int32_t v372 = i32(0x3CF33C);
    i32(v369 + 8) = 0xF;
    i32(v369 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v369) = 0x401D08 /* "Continue" */;
    i32(v369 + 4) = 0x1F0540;
    i32(v372 + 0xF4) = 0x401D28 /* "EXCEPT WHO?" */;
    i32(v369 + 0xC) = 0;
    i32(v356 + 0xE0) = v369;
    i32(v369 + 0x14) = 0x1EB330;
    i32(v369 + 0x1C) = 0;
    i32(v372 + 0xF8) = 2;
    i32(v369 + 0x18) = 0;
    int32_t v388 = call(f_0012E7D0, 0x1EC780, 0x20, 0x401A38);
    int32_t v393 = i32(0x3CF33C);
    i32(v388 + 4) = 0x1F04A8;
    i32(v388 + 8) = 0x13;
    i32(v388 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v388) = 0x401D08 /* "Continue" */;
    i32(v388 + 0xC) = 0;
    i32(v372 + 0xF0) = v388;
    i32(v388 + 0x1C) = 0;
    i32(v393 + 0x104) = 0x401D38 /* "TELEPORT WHERE?" */;
    i32(v393 + 0x108) = 2;
    i32(v388 + 0x14) = 0x1EB330;
    i32(v388 + 0x18) = 0;
    int32_t v408 = call(f_0012E7D0, 0x1EC7F4, 0x20, 0x401A38);
    int32_t v413 = i32(0x3CF33C);
    i32(v408 + 8) = 0x11;
    i32(v408 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v408) = 0x401D08 /* "Continue" */;
    i32(v413 + 0x114) = 0x401D48 /* "FACING WHERE?" */;
    i32(v408 + 4) = 0x1F0708;
    i32(v413 + 0x118) = 2;
    i32(v408 + 0xC) = 0;
    i32(v393 + 0x100) = v408;
    i32(v408 + 0x1C) = 0;
    i32(v408 + 0x14) = 0x1EB330;
    i32(v408 + 0x18) = 0;
    int32_t v430 = call(f_0012E7D0, 0x1EC870, 0x20, 0x401A38);
    int32_t v435 = i32(0x3CF33C);
    i32(v430 + 4) = 0x1F06B0;
    i32(v430 + 8) = 0x12;
    i32(v430 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v430) = 0x401D08 /* "Continue" */;
    i32(v430 + 0xC) = 0;
    i32(v413 + 0x110) = v430;
    i32(v430 + 0x1C) = 0;
    i32(v435 + 0x124) = 0x401D58 /* "WHERE IS 2ND CAR?" */;
    i32(v435 + 0x128) = 2;
    i32(v430 + 0x14) = 0x1EB330;
    i32(v430 + 0x18) = 0;
    int32_t v452 = call(f_0012E7D0, 0x1EC8EC, 0x20, 0x401A38);
    int32_t v457 = i32(0x3CF33C);
    i32(v452) = 0x401D08 /* "Continue" */;
    i32(v452 + 4) = 0x1F0618;
    i32(v452 + 8) = 0xE;
    i32(v452 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v452 + 0xC) = 0;
    i32(v435 + 0x120) = v452;
    i32(v452 + 0x1C) = 0;
    i32(v457 + 0x134) = 0x401D70 /* "CAR SPEED?" */;
    i32(v457 + 0x138) = 2;
    i32(v452 + 0x14) = 0x1EB330;
    i32(v452 + 0x18) = 0;
    int32_t v474 = call(f_0012E7D0, 0x1EC968, 0x20, 0x401A38);
    int32_t v479 = i32(0x3CF33C);
    i32(v474) = 0x401D08 /* "Continue" */;
    i32(v474 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v479 + 0x64) = 0x401D80 /* "DO WHAT?" */;
    i32(v474 + 4) = 0x1EB380;
    i32(v474 + 8) = 0;
    i32(v474 + 0xC) = 0;
    i32(v479 + 0x68) = 6;
    i32(v457 + 0x130) = v474;
    i32(v474 + 0x1C) = 0;
    i32(v474 + 0x14) = 0x1EB330;
    i32(v474 + 0x18) = 0;
    int32_t v495 = call(f_0012E7D0, 0x1EC9E0, 0x60, 0x401A38);
    i32(v495 + 4) = 0x1F02C8;
    i32(v495 + 8) = 0x17;
    i32(v495 + 0xC) = 0;
    i32(v495 + 0x14) = 0x1F02F8;
    i32(v495 + 0x18) = 0x18;
    i32(v495 + 0x1C) = 0;
    int32_t v511 = i32(0x3CF33C);
    i32(v495 + 0x24) = 0x1F0238;
    i32(v495 + 0x28) = 0x18;
    i32(v495 + 0x2C) = 0;
    i32(v495 + 0x34) = 0x1EB9A0;
    i32(v495 + 0x30) = 0x401DB8 /* "Follow" */;
    i32(v495 + 0x38) = 0x1B;
    i32(v495 + 0x3C) = 0;
    i32(v495 + 0x20) = 0x401DA8 /* "Use Line" */;
    i32(v495 + 0x48) = 0x1B;
    i32(v495) = 0x401D90 /* "Move to point" */;
    i32(v495 + 0x10) = 0x401DA0 /* "Park" */;
    i32(v495 + 0x40) = 0x401DC0 /* "Follow with Line" */;
    i32(v495 + 0x44) = 0x1EB9E8;
    i32(v495 + 0x4C) = 0;
    i32(v495 + 0x50) = 0x401B50 /* "Cancel" */;
    i32(v479 + 0x60) = v495;
    i32(v495 + 0x5C) = 0;
    i32(v511 + 0x174) = 0x401DD8 /* "TO WHERE?" */;
    i32(v511 + 0x178) = 2;
    i32(v495 + 0x54) = 0x1F0C88;
    i32(v495 + 0x58) = 0;
    int32_t v539 = call(f_0012E7D0, 0x1ECAF4, 0x20, 0x401A38);
    int32_t v544 = i32(0x3CF33C);
    i32(v539 + 8) = 0x18;
    i32(v539 + 4) = 0x1F01D0;
    i32(v539 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v539) = 0x401D08 /* "Continue" */;
    i32(v539 + 0xC) = 0;
    i32(v511 + 0x170) = v539;
    i32(v539 + 0x14) = 0x1EBA30;
    i32(v539 + 0x1C) = 0;
    i32(v544 + 0x1B4) = 0x401DE8 /* "FOLLOW WHO?" */;
    i32(v544 + 0x1B8) = 2;
    i32(v539 + 0x18) = 0;
    int32_t v561 = call(f_0012E7D0, 0x1ECB70, 0x20, 0x401A38);
    int32_t v566 = i32(0x3CF33C);
    i32(frame.sp + 4) = v566;
    i32(v561) = 0x401D08 /* "Continue" */;
    i32(v561 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v561 + 4) = 0x1F0288;
    i32(v566 + 0x184) = 0x401DF8 /* "WHO?" */;
    i32(v561 + 8) = 0x18;
    i32(v561 + 0xC) = 0;
    i32(v544 + 0x1B0) = v561;
    i32(v561 + 0x14) = 0x1EBA30;
    i32(v561 + 0x1C) = 0;
    i32(v566 + 0x188) = 2;
    i32(v561 + 0x18) = 0;
    int32_t v581 = call(f_0012E7D0, 0x1ECBE8, 0x20, 0x401A38);
    int32_t v588 = i32(0x3CF33C);
    i32(v581 + 4) = 0x1F0168;
    i32(v581 + 8) = 0x19;
    i32(v581 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v581) = 0x401D08 /* "Continue" */;
    i32(v581 + 0xC) = 0;
    int32_t v599 = i32(frame.sp + 4);
    i32(v581 + 0x14) = 0x1EBA30;
    i32(v599 + 0x180) = v581;
    i32(v581 + 0x1C) = 0;
    i32(v588 + 0x194) = 0x401E00 /* "EXCEPT?" */;
    i32(v588 + 0x198) = 2;
    i32(v581 + 0x18) = 0;
    int32_t v602 = call(f_0012E7D0, 0x1ECC60, 0x20, 0x401A38);
    int32_t v607 = i32(0x3CF33C);
    i32(v602 + 8) = 0x1A;
    i32(v602 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v602) = 0x401D08 /* "Continue" */;
    i32(v602 + 4) = 0x1F00C8;
    i32(v607 + 0x1A4) = 0x401E08 /* "SPEED" */;
    i32(v602 + 0xC) = 0;
    i32(v588 + 0x190) = v602;
    i32(v602 + 0x14) = 0x1EBA30;
    i32(v602 + 0x1C) = 0;
    i32(v607 + 0x1A8) = 2;
    i32(v602 + 0x18) = 0;
    int32_t v622 = call(f_0012E7D0, 0x1ECCD4, 0x20, 0x401A38);
    i32(frame.sp + 8) = i32(0x3CF33C);
    i32(v622 + 4) = 0x1EBA58;
    i32(v622 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v622) = 0x401D08 /* "Continue" */;
    i32(v622 + 8) = 0;
    int32_t v638 = i32(frame.sp + 8);
    i32(v622 + 0xC) = 0;
    i32(v607 + 0x1A0) = v622;
    i32(v622 + 0x14) = 0x1EBA30;
    i32(v622 + 0x1C) = 0;
    i32(v638 + 0x74) = 0x401E10 /* "WAIT TYPE" */;
    i32(v638 + 0x78) = 2;
    i32(v622 + 0x18) = 0;
    int32_t v642 = call(f_0012E7D0, 0x1ECD4C, 0x20, 0x401A38);
    int32_t v647 = i32(0x3CF33C);
    i32(v642 + 4) = 0x1F0458;
    i32(v642) = 0x401E20 /* "Cross Point" */;
    i32(v642 + 8) = 0x14;
    i32(v642 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v642 + 0xC) = 0;
    i32(i32(frame.sp + 8) + 0x70) = v642;
    i32(v642 + 0x1C) = 0;
    i32(v647 + 0x144) = 0x401E30 /* "WAIT FOR WHOM?" */;
    i32(v647 + 0x148) = 2;
    i32(v642 + 0x14) = 0x1F0C88;
    i32(v642 + 0x18) = 0;
    int32_t v665 = call(f_0012E7D0, 0x1ECDCC, 0x20, 0x401A38);
    int32_t v670 = i32(0x3CF33C);
    i32(v665 + 8) = 0x15;
    i32(v665 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v665) = 0x401D08 /* "Continue" */;
    i32(v670 + 0x154) = 0x401E40 /* "EXCEPT FOR WHOM?" */;
    i32(v665 + 4) = 0x1F03F0;
    i32(v670 + 0x158) = 2;
    i32(v665 + 0xC) = 0;
    i32(v647 + 0x140) = v665;
    i32(v665 + 0x1C) = 0;
    i32(v665 + 0x14) = 0x1EB330;
    i32(v665 + 0x18) = 0;
    int32_t v687 = call(f_0012E7D0, 0x1ECE48, 0x20, 0x401A38);
    int32_t v694 = i32(0x3CF33C);
    i32(v687 + 4) = 0x1F0348;
    i32(v687 + 8) = 0x16;
    i32(v687) = 0x401D08 /* "Continue" */;
    i32(v687 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v687 + 0xC) = 0;
    i32(v670 + 0x150) = v687;
    i32(v694 + 0x168) = 2;
    i32(v687 + 0x1C) = 0;
    i32(v694 + 0x164) = 0x401E58 /* "WHAT POINT?" */;
    i32(v687 + 0x14) = 0x1EB330;
    i32(v687 + 0x18) = 0;
    int32_t v709 = call(f_0012E7D0, 0x1ECEC4, 0x20, 0x401A38);
    i32(frame.sp + 0xC) = i32(0x3CF33C);
    i32(v709 + 4) = 0x1EB7B8;
    i32(v709) = 0x401E68 /* "Set wait point" */;
    i32(v709 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v709 + 8) = 0;
    int32_t v727 = i32(frame.sp + 0xC);
    i32(v709 + 0xC) = 0;
    i32(v694 + 0x160) = v709;
    i32(v727 + 0xB8) = 6;
    i32(v709 + 0x14) = 0x1EB330;
    i32(v709 + 0x1C) = 0;
    i32(v727 + 0xB4) = 0x401E78 /* "EVENT LIST" */;
    i32(v709 + 0x18) = 0;
    int32_t v731 = call(f_0012E7D0, 0x1ECF44, 0x60, 0x401A38);
    i32(v731 + 4) = setup_fix(0x1F0970);
    i32(v731 + 0x14) = 0x1F08D0;
    i32(v731 + 8) = 0xB;
    i32(v731 + 0xC) = 0;
    i32(v731 + 0x24) = 0x1EAF18;
    i32(v731 + 0x1C) = 0;
    i32(v731 + 0x18) = 0xB;
    int32_t v747 = i32(0x3CF33C);
    i32(v731 + 0x28) = 0x1D;
    i32(v731 + 0x2C) = 0;
    i32(v731) = 0x401E88 /* "Move up" */;
    i32(v731 + 0x20) = 0x401EA0 /* "Change time" */;
    i32(v731 + 0x34) = 0x1EA6B8;
    i32(v731 + 0x38) = 0x1E;
    i32(v731 + 0x3C) = 0;
    i32(v731 + 0x10) = 0x401E90 /* "Move down" */;
    i32(v731 + 0x48) = 0x1C;
    i32(v731 + 0x50) = 0x401B50 /* "Cancel" */;
    i32(v731 + 0x40) = 0x401EC0 /* "Delete" */;
    i32(v731 + 0x30) = 0x401EB0 /* "Insert/Del time" */;
    i32(v731 + 0x4C) = 0;
    i32(v731 + 0x44) = 0x1F0C88;
    int32_t v776 = i32(frame.sp + 0xC);
    i32(v731 + 0x54) = 0x1F0AB8;
    i32(v776 + 0xB0) = v731;
    i32(v731 + 0x5C) = 0;
    i32(v747 + 0x1C4) = 0x401EC8 /* "REALLY DELETE?" */;
    i32(v747 + 0x1C8) = 2;
    i32(v731 + 0x58) = 0;
    int32_t v777 = call(f_0012E7D0, 0x1ED060, 0x20, 0x401A38);
    i32(frame.sp + 0x10) = i32(0x3CF33C);
    i32(v777 + 0x10) = 0x401EC0 /* "Delete" */;
    i32(v777 + 4) = 0x1F0C88;
    i32(v777) = 0x401B50 /* "Cancel" */;
    i32(v777 + 8) = 0xB;
    int32_t v793 = i32(frame.sp + 0x10);
    i32(v777 + 0xC) = 0;
    i32(v747 + 0x1C0) = v777;
    i32(v793 + 0x1D8) = 2;
    i32(v777 + 0x14) = 0x1F0A10;
    i32(v777 + 0x1C) = 0;
    i32(v777 + 0x18) = 0xB;
    i32(v793 + 0x1D4) = 0x401ED8 /* "SET TIME" */;
    int32_t v799 = call(f_0012E7D0, 0x1ED0E0, 0x20, 0x401A38);
    int32_t v804 = i32(0x3CF33C);
    i32(v799 + 4) = 0x1EAF88;
    i32(v799 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v799) = 0x401EE8 /* "Set time" */;
    i32(v799 + 8) = 0xB;
    i32(v799 + 0xC) = 0;
    i32(v804 + 0x1E8) = 2;
    int32_t v818 = i32(frame.sp + 0x10);
    i32(v799 + 0x14) = 0x1EAF10;
    i32(v818 + 0x1D0) = v799;
    i32(v799 + 0x1C) = 0;
    i32(v804 + 0x1E4) = 0x401ED8 /* "SET TIME" */;
    i32(v799 + 0x18) = 0xB;
    int32_t v823 = call(f_0012E7D0, 0x1ED164, 0x20, 0x401A38);
    i32(v823 + 4) = 0x1EB0E0;
    i32(v804 + 0x1E0) = v823;
    i32(v823 + 0x14) = 0x1EAF10;
    i32(v823 + 8) = 0xB;
    i32(v823 + 0xC) = 0;
    i32(v823 + 0x10) = 0x401B50 /* "Cancel" */;
    i32(v823) = 0x401EF8 /* "Add time" */;
    i32(v823 + 0x18) = 0xB;
    i32(v823 + 0x1C) = 0;
    i32(0x3CF230) = 0;
    i32(0x3CF234) = 0;
    return ret(v823);
}
DECOMP_PORT(001EBE78, kDiffNoResult)

static void decomp_001ED1E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_002A0F88, self, b, c, d);
}
DECOMP_PORT(001ED1E8, kDiffNoResult)

static void decomp_001ED1F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    return tail(f_002A0FB0, self, b, c, d, e);
}
DECOMP_PORT(001ED1F0, kDiffNoResult)

static void decomp_001ED1F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002A1108, 0x1ED214);
    call(f_001ED1E8, 0x1ED230, self, b, 0x3CF380, -1);
    return tail(frame, f_002A0F40);
}
DECOMP_PORT(001ED1F8, 0)

static void decomp_001ED248(void) {
    Frame frame(0x30);
    Num r5 = f32(kRaceClock);
    call(f_001766F8, 0x1ED268);
    Num r14 = f32(kRaceClock);
    Num r15 = r5 + 0.1f;
    if (r14 < r15 && r5 <= r14) {
        for (;;) {
            call(f_00175468, 0x1ED2A8);
            Num r23 = f32(kRaceClock);
            if (!(r23 < r15) || !(r5 <= r23)) break;
        }
    }
    return tail(frame, f_00176710);
}
DECOMP_PORT(001ED248, kDiffNoResult)

static void decomp_001ED2E0(void) {
    const int32_t self = arg(0);
    if (self == 0) {
        i8(i32(0x3CF238) + 0x3CF348) = 0xFF;
    } else {
        i8(0x3CF4B0) = u8(0x401658);
        i8(i32(0x3CF238) + 0x3CF348) = 0x1E;
    }
    i32(0x3CF2E4) = self;
    return tail(f_001155C8);
}
DECOMP_PORT(001ED2E0, 0)

static void decomp_001ED340(void) {
    Frame frame(0x40);
    int32_t v6 = u8(0x401658);
    i8(0x3CF380) = v6;
    int32_t v17 = i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C));
    call_at(i32(i32(0x3CF234) * 0x10 + v17 + 4), 0x1ED39C, v17, v6);
    int32_t v25 = i32(0x3CF230);
    int32_t v34 = i32(i32(0x3CF234) * 0x10 + i32(v25 * 0x10 + i32(0x3CF33C)) + 8);
    if (v34 != 0x22) {
        i32(0x3CF230) = v34;
        i32(0x3CF340) = v25;
        if (v25 != v34) i32(0x3CF234) = 0;
    } else {
        i32(0x3CF230) = i32(0x3CF340);
    }
    return ret(0x3D0000);
}
DECOMP_PORT(001ED340, kDiffNoResult)

static void decomp_001ED400(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6;
    int32_t length;
    int32_t v62;
    int32_t v15;
    v6 = self & 0xFFFF;
    if (v6 != 0x126) {
        if (v6 >= 0x127) {
            if (v6 == 0x128) {
                v62 = i32(0x3CF234) + 1;
                i32(0x3CF234) = v62;
                if (v62 >= 0) goto L1ED4C8;
                goto L1ED49C;
            }
            if (v6 == 0x12E) goto L1ED4F4;
            v15 = (uint32_t)(v6 - 0x41) < (uint32_t)0x3A;
        } else {
            if (v6 == 8) goto L1ED4F4;
            if (v6 == 0xD) {
                call(f_001ED340, 0x1ED464);
                return ret(1);
            }
            v15 = (uint32_t)(v6 - 0x41) < (uint32_t)0x3A;
        }
        if (v15 == 0 && (uint32_t)(v6 - 0x30) >= (uint32_t)0xA && v6 != 0x3A && v6 != 0x2E && v6 != 0x20 && v6 != 0x2D) return ret(1);
        length = call(f_003A78A0, 0x1ED56C, 0x3CF4B0);
        if ((uint32_t)length >= (uint32_t)0xFF) return ret(1);
        i8(length + 0x3CF4B0) = v6;
        i8(length + 0x3CF4B1) = 0;
        return ret(1);
L1ED4F4:
        if (call(f_003A78A0, 0x1ED504, 0x3CF4B0) == 0) return ret(1);
        i8(call(f_003A78A0, 0x1ED514, 0x3CF4B0) + 0x3CF4AF) = 0;
        return ret(1);
    }
    v62 = i32(0x3CF234) - 1;
    i32(0x3CF234) = v62;
    if (v62 < 0) goto L1ED49C;
L1ED4C8:
    if (v62 < i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C) + 8)) return ret(1);
    i32(0x3CF234) = 0;
    return ret(1);
L1ED49C:
    i32(0x3CF234) = i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C) + 8) - 1;
    return ret(1);
}
DECOMP_PORT(001ED400, 0)

static void decomp_001ED5A0(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13;
    Num r145;
    Num r146;
    Num r154;
    int32_t v29;
    uint64_t v155;
    uint64_t v160;
    int32_t v40;
    int32_t v172;
    int32_t v174;
    int32_t v47;
    int32_t v48;
    Num r56;
    Num r58;
    Num r66;
    Num r70;
    int32_t v77;
    Num r78;
    Num r82;
    Num r85;
    Num r87;
    Num r90;
    Num r93;
    Num r96;
    Num r99;
    Num r102;
    Num r105;
    Num r109;
    Num r119;
    i32(frame.sp + 0x54) = self;
    v13 = 1;
    call(f_002277D8, 0x1ED5FC, 1);
    v29 = call(f_00211200, 0x1ED604, -1);
    if (f32(v29 + 0x1C) < 0.1f) {
        v40 = i32(0x3DC978);
        v47 = i32(0x3DC97C);
        v48 = (v40 + (int32_t)((uint32_t)v40 >> 0x1F)) >> 1;
        r56 = to_float(b - v48);
        r58 = to_float(v48) / f32(0x3DD670);
        r66 = 10.0f;
        r70 = -to_float(c - ((v47 + (int32_t)((uint32_t)v47 >> 0x1F)) >> 1));
        v77 = 0;
        r78 = f32(v29 + 0x18) * r58;
        r82 = 10.0f;
        f32(frame.sp) = r78;
        r85 = f32(v29 + 0x1C) * r58;
        f32(frame.sp + 4) = r85;
        r87 = f32(v29 + 0x20) * r58;
        f32(frame.sp + 8) = r87;
        r90 = r78 + f32(v29) * r56;
        f32(frame.sp) = r90;
        r93 = r85 + f32(v29 + 4) * r56;
        f32(frame.sp + 4) = r93;
        r96 = r87 + f32(v29 + 8) * r56;
        f32(frame.sp + 8) = r96;
        r99 = r90 + f32(v29 + 0xC) * r70;
        f32(frame.sp) = r99;
        r102 = r93 + f32(v29 + 0x10) * r70;
        f32(frame.sp + 4) = r102;
        r105 = r96 + f32(v29 + 0x14) * r70;
        r109 = rsqrt(1.0f, r99 * r99 + r102 * r102 + r105 * r105);
        f32(frame.sp + 8) = r105 * r109;
        f32(frame.sp) = r99 * r109;
        f32(frame.sp + 4) = r102 * r109;
        call(f_00212778, 0x1ED78C, frame.sp + 0x20);
        r119 = f32(frame.sp);
        for (;;) {
            f32(frame.sp + 0x40) = f32(v29 + 0x24) + r119 * r82;
            f32(frame.sp + 0x44) = f32(v29 + 0x28) + f32(frame.sp + 4) * r82;
            f32(frame.sp + 0x48) = f32(v29 + 0x2C) + f32(frame.sp + 8) * r82;
            u64(frame.sp + 0x30) = u64(frame.sp + 0x40);
            i32(frame.sp + 0x38) = i32(frame.sp + 0x48);
            call(f_00212778, 0x1ED7FC, frame.sp + 0x20);
            v13 = call(f_00212500, 0x1ED810, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x10, frame.sp + 0x50) ^ 1;
            if (v13 == 0) {
                r145 = f32(frame.sp + 0x34);
                r146 = f32(frame.sp + 0x44);
                if (!(r146 < r145)) {
                    if (!(0.0254f < abs(r145 - r146))) break;
                    if (v77 != 0) r66 *= 0.5f;
                    r82 += r66;
                    goto L1ED86C;
                }
            }
            r66 *= 0.5f;
            v77 = 1;
            r82 -= r66;
L1ED86C:
            r154 = f32(frame.sp + 0x40);
            if (10000000.0f < r82) {
                v13 = 1;
                v155 = call_wide(f_003A3CC8, 0x1ED884, r154);
                v160 = call_wide(f_003A3CC8, 0x1ED890, Num(f32(frame.sp + 0x48)));
                call(f_00331E48, 0x1ED8A4, 0x401F08 /* "TERRAIN SYSTEM IS LYING: no terrain is really at %.2f, %.2f" */, v155, v160);
                goto L1ED8DC;
            }
            r119 = f32(frame.sp);
            if (!(0.01f < r66)) break;
        }
        v172 = i32(frame.sp + 0x54);
        if (v13 == 0) {
            v174 = i32(frame.sp + 0x38);
            u64(v172) = u64(frame.sp + 0x30);
            i32(v172 + 8) = v174;
        }
    }
L1ED8DC:
    call(f_002277D8, 0x1ED8E4, 0);
    return ret(v13 ^ 1);
}
DECOMP_PORT(001ED5A0, 0)

static void decomp_001ED930(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001ED930, 0)

static void decomp_001ED940(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v513;
    int32_t v525;
    int32_t v539;
    uint64_t v30;
    int32_t v44;
    int32_t v48;
    int32_t v67;
    int32_t v68;
    uint64_t v580;
    uint64_t v597;
    uint64_t v602;
    uint64_t v607;
    int32_t v98;
    int32_t v100;
    int32_t i;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    int32_t v109;
    Num r622;
    Num r623;
    Num r624;
    Num r627;
    Num r635;
    Num r637;
    int32_t v651;
    int32_t v652;
    uint64_t v144;
    uint64_t v149;
    int32_t v663;
    uint64_t v154;
    int32_t v676;
    int32_t v168;
    int32_t v169;
    int32_t v686;
    int32_t v692;
    int32_t v694;
    int32_t v697;
    Num r705;
    Num r707;
    int32_t v203;
    int32_t v205;
    int32_t j;
    int32_t v211;
    Num r723;
    int32_t v214;
    Num r728;
    Num r734;
    Num r738;
    uint64_t v227;
    uint64_t v745;
    uint64_t v750;
    uint64_t v242;
    uint64_t v755;
    uint64_t v257;
    uint64_t v772;
    uint64_t v777;
    uint64_t v782;
    int32_t v286;
    uint64_t v287;
    uint64_t v799;
    Num r290;
    uint64_t v804;
    uint64_t v809;
    uint64_t v301;
    uint64_t v828;
    int32_t v846;
    int32_t v341;
    int32_t v343;
    int32_t k;
    int32_t v345;
    int32_t v348;
    int32_t v357;
    uint64_t v367;
    uint64_t v372;
    uint64_t v389;
    uint64_t v410;
    uint64_t v429;
    uint64_t v446;
    uint64_t v463;
    uint64_t v480;
    int32_t v503;
    int32_t v505;
    int32_t m;
    int32_t v510;
    call(f_0032FAB0, 0x1ED984, b, frame.sp, 0x401F48);
    v30 = call_wide(f_003A3CC8, 0x1ED994, Num(f32(self)));
    call(f_0032FAB0, 0x1ED9A8, b, frame.sp, 0x401F58, v30);
    v44 = i32(self + 8);
    if ((uint32_t)v44 < (uint32_t)8) {
        v48 = v44;
        if (v48 == 1) {
            call(f_0032FAB0, 0x1EDA0C, b, frame.sp, 0x401F88);
            v580 = call_wide(f_003A3CC8, 0x1EDA2C, Num(f32(self + 0x54) * 57.295776f));
            call(f_0032FAB0, 0x1EDA40, b, frame.sp, 0x401F98, v580);
            v597 = call_wide(f_003A3CC8, 0x1EDA50, Num(f32(self + 0xC)));
            v602 = call_wide(f_003A3CC8, 0x1EDA5C, Num(f32(self + 0x10)));
            v607 = call_wide(f_003A3CC8, 0x1EDA68, Num(f32(self + 0x14)));
            call(f_0032FAB0, 0x1EDA84, b, frame.sp, 0x401FA8, v597, v602, v607);
            r622 = f32(self + 0x18);
            r623 = f32(self + 0x28);
            r624 = f32(self + 0x38);
            r627 = r622 + r623 + r624;
            if (!(0.0f < r627)) {
                v651 = 0;
                if (r622 < r623) v651 = 1;
                v652 = v651 * 0x10;
                if (f32(v652 + self + 0x18) < r624) {
                    v651 = 2;
                    v652 = 0x20;
                }
                v663 = v651 * 4;
                v676 = v651 * 0xC + self + 0x18;
                v686 = modulo(v651 + 1, 3) * 4;
                v692 = modulo(modulo(v651 + 1, 3) + 1, 3) * 4;
                v694 = modulo(v651 + 1, 3) * 0xC + self + 0x18;
                v697 = modulo(modulo(v651 + 1, 3) + 1, 3) * 0xC + self + 0x18;
                r705 = sqrt(f32(v652 + self + 0x18) - (f32(modulo(v651 + 1, 3) * 0x10 + self + 0x18) + f32(modulo(modulo(v651 + 1, 3) + 1, 3) * 0x10 + self + 0x18)) + 1.0f);
                r707 = 0.5f / r705;
                f32(v663 + frame.sp + 0x120) = r705 * 0.5f;
                f32(frame.sp + 0x12C) = (f32(v692 + v694) - f32(v686 + v697)) * r707;
                f32(v686 + frame.sp + 0x120) = (f32(v686 + v676) + f32(v663 + v694)) * r707;
                f32(v692 + frame.sp + 0x120) = (f32(v692 + v676) + f32(v663 + v697)) * r707;
            } else {
                r635 = sqrt(r627 + 1.0f);
                r637 = 0.5f / r635;
                f32(frame.sp + 0x12C) = r635 * 0.5f;
                f32(frame.sp + 0x120) = (f32(self + 0x2C) - f32(self + 0x34)) * r637;
                f32(frame.sp + 0x124) = (f32(self + 0x30) - f32(self + 0x20)) * r637;
                f32(frame.sp + 0x128) = (f32(self + 0x1C) - f32(self + 0x24)) * r637;
            }
            r723 = call_f(f_0039C428, 0x1EDC48, Num(f32(frame.sp + 0x12C)));
            r728 = call_f(f_0039BD68, 0x1EDC54, r723);
            r734 = f32(frame.sp + 0x120);
            if (!(1.1920929e-07f < abs(r728))) {
                i32(frame.sp + 0x110) = 0;
                i32(frame.sp + 0x114) = 0;
                i32(frame.sp + 0x118) = 0;
            } else {
                r738 = (r723 + r723) / r728;
                f32(frame.sp + 0x118) = f32(frame.sp + 0x128) * r738;
                f32(frame.sp + 0x110) = r734 * r738;
                f32(frame.sp + 0x114) = f32(frame.sp + 0x124) * r738;
            }
            v745 = call_wide(f_003A3CC8, 0x1EDCBC, Num(f32(frame.sp + 0x110)));
            v750 = call_wide(f_003A3CC8, 0x1EDCC8, Num(f32(frame.sp + 0x114)));
            v755 = call_wide(f_003A3CC8, 0x1EDCD4, Num(f32(frame.sp + 0x118)));
            call(f_0032FAB0, 0x1EDCF0, b, frame.sp, 0x401FC8, v745, v750, v755);
            v772 = call_wide(f_003A3CC8, 0x1EDD00, Num(f32(self + 0x3C)));
            v777 = call_wide(f_003A3CC8, 0x1EDD0C, Num(f32(self + 0x40)));
            v782 = call_wide(f_003A3CC8, 0x1EDD18, Num(f32(self + 0x44)));
            call(f_0032FAB0, 0x1EDD34, b, frame.sp, 0x401FE8, v772, v777, v782);
            v799 = call_wide(f_003A3CC8, 0x1EDD44, Num(f32(self + 0x48)));
            v804 = call_wide(f_003A3CC8, 0x1EDD50, Num(f32(self + 0x4C)));
            v809 = call_wide(f_003A3CC8, 0x1EDD5C, Num(f32(self + 0x50)));
            call(f_0032FAB0, 0x1EDD78, b, frame.sp, 0x402000, v799, v804, v809);
            v828 = call_wide(f_003A3CC8, 0x1EDD90, Num(f32(self + 0x58) - f32(self)));
            call(f_0032FAB0, 0x1EDDA4, b, frame.sp, 0x402018, v828);
            if (i32(self + 0x5C) == 0) {
                v846 = 0x402048;
            } else {
                v846 = 0x402040 /* "yes" */;
            }
            call(f_0032FAB0, 0x1EDDD4, b, frame.sp, 0x402030, v846);
            goto L1EE480;
        }
        if (v48 == 2) {
            call(f_0032FAB0, 0x1EDDF0, b, frame.sp, 0x402050);
            goto L1EE480;
        }
        if (v48 != 3) {
            if (v48 == 4) {
                call(f_0032FAB0, 0x1EDF18, b, frame.sp, 0x4020C0);
                v301 = call_wide(f_003A3CC8, 0x1EDF28, Num(f32(self + 0x214)));
                call(f_0032FAB0, 0x1EDF3C, b, frame.sp, 0x4020D8, v301);
                call(f_0032FAB0, 0x1EDF54, b, frame.sp, 0x4020E8, self + 0x10);
                call(f_0032FAB0, 0x1EDF6C, b, frame.sp, 0x4020F8, self + 0x110);
                v341 = i32(self + 0x210);
                v343 = 0x401558 /* "world_pt" */;
                k = 0;
                if (v341 <= 0) {
                    v348 = b;
                } else {
                    v345 = i8(v343);
                    for (;;) {
                        ++k;
                        if (v345 == 0) {
                            ++v343;
                        } else {
                            for (;;) {
                                ++v343;
                                if (i8(v343) == 0) {
                                    ++v343;
                                    break;
                                }
                            }
                        }
                        if (k >= v341) {
                            v348 = b;
                            break;
                        }
                        v345 = i8(v343);
                    }
                }
                call(f_0032FAB0, 0x1EDFE4, v348, frame.sp, 0x402108, v343);
                v357 = i32(self + 0x210);
                if (v357 == 1) {
                    v446 = call_wide(f_003A3CC8, 0x1EE02C, Num(f32(self + 0x218)));
                    call(f_0032FAB0, 0x1EE040, b, frame.sp, 0x402118, v446);
                    v463 = call_wide(f_003A3CC8, 0x1EE050, Num(f32(self + 0x21C)));
                    call(f_0032FAB0, 0x1EE064, b, frame.sp, 0x402128, v463);
                    v480 = call_wide(f_003A3CC8, 0x1EE074, Num(f32(self + 0x220)));
                    call(f_0032FAB0, 0x1EE088, b, frame.sp, 0x402140, v480);
                    v168 = b;
                    return ret(call(f_0032FAB0, 0x1EE490, v168, frame.sp, 0x4022C0));
                }
                if (v357 >= 2) {
                    if (v357 == 2) {
                        v410 = call_wide(f_003A3CC8, 0x1EE110, Num(f32(self + 0x220)));
                        call(f_0032FAB0, 0x1EE124, b, frame.sp, 0x402140, v410);
                        v286 = 0x402168;
                        v287 = call_wide(f_003A3CC8, 0x1EE134, Num(f32(self + 0x218)));
                        r290 = f32(self + 0x21C);
                        goto L1EE2BC;
                    }
                    v44 = i32(self + 0x210);
                } else {
                    if (v357 == 0) {
                        v367 = call_wide(f_003A3CC8, 0x1EE0A0, Num(f32(self + 0x218)));
                        v372 = call_wide(f_003A3CC8, 0x1EE0AC, Num(f32(self + 0x21C)));
                        call(f_0032FAB0, 0x1EE0C4, b, frame.sp, 0x402150, v367, v372);
                        v389 = call_wide(f_003A3CC8, 0x1EE0D4, Num(f32(self + 0x220)));
                        call(f_0032FAB0, 0x1EE0E8, b, frame.sp, 0x402140, v389);
                        v286 = 0x402168;
                        v287 = call_wide(f_003A3CC8, 0x1EE0F8, Num(f32(self + 0x224)));
                        r290 = f32(self + 0x228);
                        goto L1EE2BC;
                    }
                    v44 = i32(self + 0x210);
                }
                v169 = 0x402180 /* "interlude: unhandled teleport where type %d in export" */;
                goto L1EE478;
            }
            if (v48 != 5) {
                if (v48 != 6) {
                    if (v48 != 7) {
                        call(f_0032FAB0, 0x1ED9E4, b, frame.sp, 0x401F68);
                        v67 = self + 0xC;
                        v68 = 0x401F78;
                        goto L1EE458;
                    }
                    call(f_0032FAB0, 0x1EE430, b, frame.sp, 0x402270);
                    call(f_0032FAB0, 0x1EE44C, b, frame.sp, 0x401F78, self + 0x10C);
                    v67 = self + 0xC;
                    v68 = 0x402280;
                    goto L1EE458;
                }
                call(f_0032FAB0, 0x1EE2F8, b, frame.sp, 0x402208);
                v98 = i32(self + 0xC);
                v100 = 0x401618 /* "cross_pt" */;
                i = 0;
                if (v98 <= 0) {
                    v104 = self + 0x14;
                    v105 = self + 0x114;
                    v109 = b;
                } else {
                    v104 = self + 0x14;
                    v105 = self + 0x114;
                    v106 = i8(v100);
                    for (;;) {
                        ++i;
                        if (v106 == 0) {
                            ++v100;
                        } else {
                            for (;;) {
                                ++v100;
                                if (i8(v100) == 0) {
                                    ++v100;
                                    break;
                                }
                            }
                        }
                        if (i >= v98) {
                            v109 = b;
                            break;
                        }
                        v106 = i8(v100);
                    }
                }
                call(f_0032FAB0, 0x1EE394, v109, frame.sp, 0x402218, v100);
                call(f_0032FAB0, 0x1EE3A8, b, frame.sp, 0x4020E8, v104);
                call(f_0032FAB0, 0x1EE3BC, b, frame.sp, 0x4020F8, v105);
                v44 = i32(self + 0xC);
                if (v44 != 0) {
                    v169 = 0x402240 /* "interlude: unhandled wait type %d in export" */;
                    goto L1EE478;
                }
                v144 = call_wide(f_003A3CC8, 0x1EE3D8, Num(f32(self + 0x214)));
                v149 = call_wide(f_003A3CC8, 0x1EE3E4, Num(f32(self + 0x218)));
                v154 = call_wide(f_003A3CC8, 0x1EE3F0, Num(f32(self + 0x21C)));
                call(f_0032FAB0, 0x1EE40C, b, frame.sp, 0x402228, v144, v149, v154);
                v168 = b;
                return ret(call(f_0032FAB0, 0x1EE490, v168, frame.sp, 0x4022C0));
            }
            call(f_0032FAB0, 0x1EE158, b, frame.sp, 0x4021B8);
            call(f_0032FAB0, 0x1EE170, b, frame.sp, 0x4020E8, self + 0x10);
            call(f_0032FAB0, 0x1EE188, b, frame.sp, 0x4020F8, self + 0x110);
            v203 = i32(self + 0x210);
            v205 = 0x4015C8 /* "park" */;
            j = 0;
            if (v203 <= 0) {
                v214 = b;
            } else {
                v211 = i8(v205);
                for (;;) {
                    ++j;
                    if (v211 == 0) {
                        ++v205;
                    } else {
                        for (;;) {
                            ++v205;
                            if (i8(v205) == 0) {
                                ++v205;
                                break;
                            }
                        }
                    }
                    if (j >= v203) {
                        v214 = b;
                        break;
                    }
                    v211 = i8(v205);
                }
            }
            call(f_0032FAB0, 0x1EE224, v214, frame.sp, 0x4021C8, v205);
            v227 = call_wide(f_003A3CC8, 0x1EE238, Num(f32(self + 0x218)));
            call(f_0032FAB0, 0x1EE24C, b, frame.sp, 0x4020D8, v227);
            v242 = call_wide(f_003A3CC8, 0x1EE254, Num(f32(self + 0x21C)));
            call(f_0032FAB0, 0x1EE268, b, frame.sp, 0x4021D8, v242);
            v257 = call_wide(f_003A3CC8, 0x1EE270, Num(f32(self + 0x220)));
            call(f_0032FAB0, 0x1EE284, b, frame.sp, 0x4021E8, v257);
            call(f_0032FAB0, 0x1EE298, b, frame.sp, 0x4021F8, i32(self + 0x214));
            v168 = b;
            if (i32(self + 0x210) != 2) return ret(call(f_0032FAB0, 0x1EE490, v168, frame.sp, 0x4022C0));
            v286 = 0x402150;
            v287 = call_wide(f_003A3CC8, 0x1EE2B8, Num(f32(self + 0x21C)));
            r290 = f32(self + 0x220);
L1EE2BC:
            v429 = call_wide(f_003A3CC8, 0x1EE2C4, r290);
            call(f_0032FAB0, 0x1EE2DC, b, frame.sp, v286, v287, v429);
            v168 = b;
            return ret(call(f_0032FAB0, 0x1EE490, v168, frame.sp, 0x4022C0));
        }
        call(f_0032FAB0, 0x1EDE0C, b, frame.sp, 0x402060);
        v503 = i32(self + 0x10);
        v505 = 0x401510 /* "speech" */;
        m = 0;
        if (v503 <= 0) {
            v513 = b;
        } else {
            v510 = i8(v505);
            for (;;) {
                ++m;
                if (v510 == 0) {
                    ++v505;
                } else {
                    for (;;) {
                        ++v505;
                        if (i8(v505) == 0) {
                            ++v505;
                            break;
                        }
                    }
                }
                if (m >= v503) {
                    v513 = b;
                    break;
                }
                v510 = i8(v505);
            }
        }
        call(f_0032FAB0, 0x1EDEA0, v513, frame.sp, 0x402070, v505);
        if (i32(self + 0x14) == 0) {
            v525 = 0x402048;
        } else {
            v525 = 0x402040 /* "yes" */;
        }
        call(f_0032FAB0, 0x1EDECC, b, frame.sp, 0x402088, v525);
        if (i32(self + 0x18) == 0) {
            v539 = 0x402048;
        } else {
            v539 = 0x402040 /* "yes" */;
        }
        call(f_0032FAB0, 0x1EDEF8, b, frame.sp, 0x402098, v539);
        v67 = i32(self + 0xC);
        v68 = 0x4020B0;
L1EE458:
        call(f_0032FAB0, 0x1EE464, b, frame.sp, v68, v67);
        v168 = b;
        return ret(call(f_0032FAB0, 0x1EE490, v168, frame.sp, 0x4022C0));
    }
    v169 = 0x402290 /* "interlude: unhandled event type %d in export" */;
L1EE478:
    call(f_00331DF0, 0x1EE480, v169, v44);
L1EE480:
    v168 = b;
    return ret(call(f_0032FAB0, 0x1EE490, v168, frame.sp, 0x4022C0));
}
DECOMP_PORT(001ED940, kDiffNoResult)

static void decomp_001EE4C0(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    int32_t v91;
    int32_t v111;
    int32_t v124;
    int32_t v13 = call(f_0032EF80, 0x1EE4F0, self);
    i32(frame.sp + 0x110) = v13;
    if (v13 == -1) {
        v124 = call(f_003A7068, 0x1EE670, 0x3CF380, 0x402340 /* "Error: couldn't save interlude to %s!" */, self);
    } else {
        int32_t v18 = i32(0x3CF224);
        if (v18 == 0) {
            int32_t v20 = call(f_00176768, 0x1EE514);
            int32_t v24 = call(f_00125388, 0x1EE51C, i32(v20 + 0x40));
            int32_t v27 = i32(v24 + 0x20);
            if (call_at(i32(i32(v27) + 0xC), 0x1EE538, v27, 0x401390 /* "interlude_name" */) == 0) {
                int32_t v51 = call(f_00176768, 0x1EE574);
                v18 = call(f_0010B000, 0x1EE57C, i32(v51 + 0x14));
            } else {
                int32_t v37 = call(f_00176768, 0x1EE548);
                int32_t v41 = call(f_00125388, 0x1EE550, i32(v37 + 0x40));
                int32_t v44 = i32(v41 + 0x20);
                v18 = call_at(i32(i32(v44) + 0x14), 0x1EE564, v44, 0x401390 /* "interlude_name" */);
            }
        }
        call(f_0032FAB0, 0x1EE598, i32(frame.sp + 0x110), frame.sp, 0x4022F0, v18);
        int32_t i = 0;
        uint64_t v74 = call_wide(f_003A3CC8, 0x1EE5B0, Num(f32(0x3CF218)));
        call(f_0032FAB0, 0x1EE5C4, i32(frame.sp + 0x110), frame.sp, 0x402300, v74);
        if (i32(0x494F30) <= 0) {
            v91 = frame.sp + 0x110;
            v111 = i32(frame.sp + 0x110);
        } else {
            v91 = frame.sp + 0x110;
            for (;;) {
                int32_t v98 = i * 0x30C;
                ++i;
                call(f_001ED940, 0x1EE600, i32(0x494F38) + v98, i32(frame.sp + 0x110));
                if (i >= i32(0x494F30)) {
                    v111 = i32(frame.sp + 0x110);
                    break;
                }
            }
        }
        call(f_0032FAB0, 0x1EE638, v111, frame.sp, 0x402318);
        call(f_00330790, 0x1EE640, v91);
        v124 = call(f_003A7068, 0x1EE650, 0x3CF380, 0x402328 /* "Saved interlude to %s" */, self);
    }
    return ret(v124);
}
DECOMP_PORT(001EE4C0, kDiffNoResult)

static void decomp_001EE6A0(void) {
    Frame frame(0x1E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v2;
    int32_t v258;
    int32_t v259;
    int32_t v261;
    int32_t v13;
    int32_t v15;
    int32_t v25;
    int32_t v34;
    int32_t v35;
    int32_t v59;
    int32_t v75;
    int32_t v77;
    int32_t i;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v83;
    int32_t v116;
    int32_t v118;
    int32_t j;
    int32_t v120;
    int32_t v122;
    int32_t v123;
    int32_t v125;
    int32_t v128;
    int32_t v153;
    uint64_t v176;
    int32_t v187;
    int32_t v189;
    int32_t k;
    int32_t v191;
    int32_t v193;
    int32_t v194;
    int32_t v196;
    int32_t v199;
    int32_t v224;
    uint64_t v247;
    v2 = 0x490000;
    v13 = i32(0x494F30);
    v15 = c;
    if (v13 != 0) {
        v2 = i32(0x3CF23C) < v13;
        if (v2 != 0) {
            v25 = i32(self + 8);
            if ((uint32_t)v25 >= (uint32_t)8) {
                v2 = call(f_00331DF0, 0x1EEBC4, 0x402420 /* "Unhandled event type %d in display_action()" */, v25, c, d);
            } else {
                v2 = 0x402450;
                if (v25 != 1) {
                    if (v25 == 2) {
                        call(f_003A7068, 0x1EE744, frame.sp, 0x402370 /* "Effect type: Fade" */, c, d);
                    } else {
                        if (v25 == 3) {
                            v258 = i32(self + 0x10);
                            v35 = 0x402388 /* "Sound type: %s" */;
                            v34 = 0x401510 /* "speech" */;
                            v259 = 0;
                            if (v258 > 0) {
                                for (;;) {
                                    v261 = v259 + 1;
                                    if (i8(v34) == 0) {
                                        v259 = v261;
                                    } else {
                                        for (;;) {
                                            ++v34;
                                            if (i8(v34) == 0) {
                                                v259 = v261;
                                                break;
                                            }
                                        }
                                    }
                                    ++v34;
                                    if (v259 >= v258) break;
                                }
                            }
                        } else {
                            if (v25 == 4) {
                                v187 = i32(self + 0x210);
                                v189 = 0x401558 /* "world_pt" */;
                                k = 0;
                                if (v187 <= 0) {
                                    v191 = v15 + d;
                                    v193 = self + 0x10;
                                    v194 = self + 0x110;
                                    v199 = frame.sp;
                                } else {
                                    v191 = v15 + d;
                                    v193 = self + 0x10;
                                    v194 = self + 0x110;
                                    v196 = i8(v189);
                                    for (;;) {
                                        ++k;
                                        if (v196 == 0) {
                                            ++v189;
                                        } else {
                                            for (;;) {
                                                ++v189;
                                                if (i8(v189) == 0) {
                                                    ++v189;
                                                    break;
                                                }
                                            }
                                        }
                                        if (k >= v187) {
                                            v199 = frame.sp;
                                            break;
                                        }
                                        v196 = i8(v189);
                                    }
                                }
                                call(f_003A7068, 0x1EE84C, v199, 0x402398 /* "Teleport type: %s" */, v189, v187);
                                call(f_001ED1E8, 0x1EE868, b, v15, frame.sp, -1);
                                call(f_003A7068, 0x1EE878, frame.sp, 0x4023B0 /* "Who: %s" */, v193);
                                v224 = v191 + d;
                                call(f_001ED1E8, 0x1EE894, b, v191, frame.sp, -1);
                                call(f_003A7068, 0x1EE8A8, frame.sp, 0x4023B8 /* "Except: %s" */, v194);
                                v15 = v224 + d;
                                call(f_001ED1E8, 0x1EE8C4, b, v224, frame.sp, -1);
                                v247 = call_wide(f_003A3CC8, 0x1EE8D8, Num(f32(self + 0x214) * 2.25f));
                                call(f_003A7068, 0x1EE8E8, frame.sp, 0x4023C8 /* "Speed: %.2f" */, v247);
                                goto L1EEB98;
                            }
                            if (v25 == 5) {
                                v116 = i32(self + 0x210);
                                v118 = 0x4015C8 /* "park" */;
                                j = 0;
                                if (v116 <= 0) {
                                    v120 = v15 + d;
                                    v122 = self + 0x10;
                                    v123 = self + 0x110;
                                    v128 = frame.sp;
                                } else {
                                    v120 = v15 + d;
                                    v122 = self + 0x10;
                                    v123 = self + 0x110;
                                    v125 = i8(v118);
                                    for (;;) {
                                        ++j;
                                        if (v125 == 0) {
                                            ++v118;
                                        } else {
                                            for (;;) {
                                                ++v118;
                                                if (i8(v118) == 0) {
                                                    ++v118;
                                                    break;
                                                }
                                            }
                                        }
                                        if (j >= v116) {
                                            v128 = frame.sp;
                                            break;
                                        }
                                        v125 = i8(v118);
                                    }
                                }
                                call(f_003A7068, 0x1EE98C, v128, 0x4023D8 /* "Think type: %s" */, v118, v116);
                                call(f_001ED1E8, 0x1EE9A8, b, v15, frame.sp, -1);
                                call(f_003A7068, 0x1EE9B8, frame.sp, 0x4023B0 /* "Who: %s" */, v122);
                                v153 = v120 + d;
                                call(f_001ED1E8, 0x1EE9D4, b, v120, frame.sp, -1);
                                call(f_003A7068, 0x1EE9E8, frame.sp, 0x4023B8 /* "Except: %s" */, v123);
                                v15 = v153 + d;
                                call(f_001ED1E8, 0x1EEA04, b, v153, frame.sp, -1);
                                v176 = call_wide(f_003A3CC8, 0x1EEA18, Num(f32(self + 0x218) * 2.25f));
                                call(f_003A7068, 0x1EEA28, frame.sp, 0x4023C8 /* "Speed: %.2f" */, v176);
                                goto L1EEB98;
                            }
                            if (v25 == 6) {
                                v75 = i32(self + 0xC);
                                v77 = 0x401618 /* "cross_pt" */;
                                i = 0;
                                if (v75 <= 0) {
                                    v79 = self + 0x114;
                                    v80 = v15 + d;
                                    v82 = self + 0x14;
                                } else {
                                    v79 = self + 0x114;
                                    v80 = v15 + d;
                                    v82 = self + 0x14;
                                    v83 = i8(v77);
                                    for (;;) {
                                        ++i;
                                        if (v83 == 0) {
                                            ++v77;
                                        } else {
                                            for (;;) {
                                                ++v77;
                                                if (i8(v77) == 0) {
                                                    ++v77;
                                                    break;
                                                }
                                            }
                                        }
                                        if (i >= v75) break;
                                        v83 = i8(v77);
                                    }
                                }
                                call(f_003A7068, 0x1EEABC, frame.sp, 0x4023E8 /* "Wait type: %s" */, v77, v75);
                                call(f_001ED1E8, 0x1EEAD8, b, v15, frame.sp, -1);
                                call(f_003A7068, 0x1EEAE8, frame.sp, 0x4023B0 /* "Who: %s" */, v82);
                                v15 = v80 + d;
                                call(f_001ED1E8, 0x1EEB04, b, v80, frame.sp, -1);
                                v34 = v79;
                                v35 = 0x4023B8 /* "Except: %s" */;
                            } else if (v25 == 7) {
                                i8(frame.sp + 0x100) = u8(0x4023F8);
                                call(f_003A5FD0, 0x1EEB30, frame.sp + 0x101, 0, 0x31);
                                call(f_003A7C70, 0x1EEB44, frame.sp + 0x100, self + 0xC, 0x31);
                                call(f_003A7068, 0x1EEB58, frame.sp, 0x402400 /* "Title: %s" */, frame.sp + 0x100);
                                v59 = v15;
                                v15 += d;
                                call(f_001ED1E8, 0x1EEB74, b, v59, frame.sp, -1);
                                call(f_003A7C70, 0x1EEB84, frame.sp + 0x100, self + 0x10C, 0x31);
                                v34 = frame.sp + 0x100;
                                v35 = 0x402410 /* "Text: %s" */;
                            } else {
                                v34 = self + 0xC;
                                v35 = 0x402368 /* "Msg: %s" */;
                            }
                        }
                        call(f_003A7068, 0x1EEB98, frame.sp, v35, v34);
                    }
L1EEB98:
                    v2 = call(f_001ED1E8, 0x1EEBB0, b, v15, frame.sp, -1);
                }
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(001EE6A0, kDiffNoResult)

static void decomp_001EEBF8(void) {
    Frame frame(0x170);
    int32_t v30;
    int32_t v0 = 0x490000;
    if (i32(0x494F30) != 0) {
        int32_t v12 = call(f_002A10C0, 0x1EEC2C);
        int32_t v25 = 0x401470 /* "debug" */;
        int32_t v27 = i32(0x494F38) + i32(0x3CF23C) * 0x30C;
        int32_t v28 = i32(v27 + 8);
        int32_t v29 = 0;
        if (v28 <= 0) {
            v30 = v12 + 0xB4;
        } else {
            v30 = v12 + 0xB4;
            for (;;) {
                int32_t v33 = v29 + 1;
                if (i8(v25) == 0) {
                    v29 = v33;
                } else {
                    for (;;) {
                        ++v25;
                        if (i8(v25) == 0) {
                            v29 = v33;
                            break;
                        }
                    }
                }
                ++v25;
                if (v29 >= v28) break;
            }
        }
        call(f_003A7068, 0x1EECD0, frame.sp, 0x402470 /* "type: %s" */, v25, v29, 0x402470 /* "type: %s" */);
        call(f_001ED1E8, 0x1EECEC, 0x190, 0xB4, frame.sp, -1);
        uint64_t v51 = call_wide(f_003A3CC8, 0x1EECF4, Num(f32(v27)));
        call(f_003A7068, 0x1EED04, frame.sp, 0x402480 /* "t: %.2f" */, v51);
        call(f_001ED1E8, 0x1EED1C, 0x190, v30, frame.sp, -1);
        v0 = call(f_001EE6A0, 0x1EED40, i32(0x494F38) + i32(0x3CF23C) * 0x30C, 0x190, v30 + v12, v12);
    }
    return ret(v0);
}
DECOMP_PORT(001EEBF8, kDiffNoResult)

static void decomp_001EED68(void) {
    Frame frame(0x5F0);
    int32_t v15;
    Num r21;
    Num r24;
    Num r27;
    Num r31;
    Num r39;
    Num r41;
    Num r45;
    Num r46;
    Num r47;
    Num r48;
    Num r49;
    Num r52;
    int32_t v58;
    int32_t v59;
    int32_t v78;
    int32_t v79;
    int32_t v88;
    int32_t v93;
    int32_t v98;
    Num r100;
    int32_t v102;
    Num r103;
    int32_t v110;
    Num r114;
    Num r115;
    Num r116;
    Num r118;
    int32_t v120;
    Num r124;
    Num r125;
    Num r133;
    Num r138;
    Num r144;
    Num r146;
    int32_t v175;
    int32_t v199;
    Num r215;
    uint64_t v218;
    uint64_t v223;
    uint64_t v262;
    uint64_t v267;
    uint64_t v272;
    uint64_t v294;
    uint64_t v299;
    uint64_t v304;
    uint64_t v331;
    int32_t i;
    Num r369;
    Num r371;
    int32_t v374;
    int32_t v375;
    int32_t v380;
    Num r392;
    int32_t v396;
    int32_t v413;
    Num r427;
    int32_t v435;
    int32_t v440;
    int32_t v448;
    int32_t v455;
    int32_t j;
    int32_t v486;
    int32_t v487;
    int32_t v488;
    int32_t v489;
    int32_t v494;
    int32_t v502;
    int32_t v508;
    int32_t v511;
    int32_t v567;
    int32_t v577;
    int32_t v587;
    int32_t v597;
    int32_t v607;
    int32_t v655;
    int32_t v671;
    int32_t v687;
    int32_t v733;
    int32_t v754;
    int32_t v756;
    int32_t v757;
    int32_t v762;
    uint64_t v766;
    int32_t v773;
    int32_t v774;
    int32_t v775;
    int32_t k;
    int32_t v777;
    int32_t v778;
    int32_t v779;
    int32_t v782;
    int32_t v796;
    int32_t v839;
    int32_t v844;
    int32_t v846;
    int32_t v863;
    int32_t v865;
    int32_t v866;
    uint64_t v868;
    uint64_t v869;
    uint64_t v870;
    int32_t v871;
    uint64_t v873;
    uint64_t v874;
    uint64_t v875;
    int32_t v877;
    int32_t v878;
    Num r890;
    Num r892;
    Num r922;
    Num r924;
    v15 = call(f_002A10C0, 0x1EEDA4);
    r21 = f32(0x3CE988);
    i32(frame.sp + 0x538) = v15 + 6;
    r24 = f32(0x3CE998);
    r27 = f32(0x3CE9A8);
    i32(frame.sp + 0x53C) = frame.sp + 0x10;
    r31 = r21 + r24 + r27;
    i32(frame.sp + 0x534) = quotient(0x1B2, v15) * v15;
    if (!(0.0f < r31)) {
        v58 = 0;
        if (r21 < r24) v58 = 1;
        v59 = v58 * 0x10;
        if (f32(v59 + 0x3CE988) < r27) {
            v58 = 2;
            v59 = 0x20;
        }
        v78 = v58 * 0xC;
        v79 = v58 * 4;
        v88 = i32(frame.sp + 0x53C);
        v93 = modulo(v58 + 1, 3) * 4;
        v98 = modulo(v58 + 1, 3) * 0xC + 0x3CE988;
        r100 = f32(v93 + v78 + 0x3CE988);
        v102 = modulo(modulo(v58 + 1, 3) + 1, 3) * 0xC + 0x3CE988;
        r103 = f32(v79 + v98);
        v110 = modulo(modulo(v58 + 1, 3) + 1, 3) * 4;
        r114 = f32(v110 + v78 + 0x3CE988);
        r115 = f32(v79 + v102);
        r116 = f32(v110 + v98);
        r118 = f32(v93 + v102);
        v120 = i32(frame.sp + 0x53C);
        r124 = sqrt(f32(v59 + 0x3CE988) - (f32(modulo(v58 + 1, 3) * 0x10 + 0x3CE988) + f32(modulo(modulo(v58 + 1, 3) + 1, 3) * 0x10 + 0x3CE988)) + 1.0f);
        r125 = 0.5f / r124;
        f32(v79 + i32(frame.sp + 0x53C)) = r124 * 0.5f;
        f32(v120 + 0xC) = (r116 - r118) * r125;
        f32(v93 + v88) = (r100 + r103) * r125;
        f32(v110 + v120) = (r114 + r115) * r125;
    } else {
        r39 = f32(0x3CE990);
        r41 = f32(0x3CE9A0);
        r45 = f32(0x3CE994);
        r46 = sqrt(r31 + 1.0f);
        r47 = f32(0x3CE99C);
        r48 = f32(0x3CE9A4);
        r49 = f32(0x3CE98C);
        r52 = 0.5f / r46;
        f32(frame.sp + 0x1C) = r46 * 0.5f;
        f32(frame.sp + 0x18) = (r49 - r45) * r52;
        f32(frame.sp + 0x10) = (r47 - r48) * r52;
        f32(frame.sp + 0x14) = (r41 - r39) * r52;
    }
    r133 = call_f(f_0039C428, 0x1EEF90, Num(f32(frame.sp + 0x1C)));
    r138 = call_f(f_0039BD68, 0x1EEF9C, r133);
    r144 = f32(frame.sp + 0x10);
    if (!(1.1920929e-07f < abs(r138))) {
        i32(frame.sp + 8) = 0;
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
    } else {
        r146 = (r133 + r133) / r138;
        f32(frame.sp) = r144 * r146;
        f32(frame.sp + 4) = f32(frame.sp + 0x14) * r146;
        f32(frame.sp + 8) = f32(frame.sp + 0x18) * r146;
    }
    call(f_002A1108, 0x1EEFFC);
    if (i32(0x3CF210) == 0) {
        call(f_002A0FB0, 0x1EF068, 5, 5, 0x109, 0x6E, i32(0x494F00));
        call(f_002A0F88, 0x1EF084, 0xA, 0xA, 0x402498 /* "INTERLUDE" */, -256);
        if (i32(0x494F18) == 0) {
            v199 = 0x4024B8 /* "[INACTIVE]" */;
        } else {
            v199 = 0x4024A8 /* "[ACTIVE]" */;
        }
        call(f_002A0F88, 0x1EF0B8, 0x6E, 0xA, v199, -1);
        r215 = f32(kRaceClock) + f32(0x494F20);
        v218 = call_wide(f_003A3CC8, 0x1EF0E4, r215);
        v223 = call_wide(f_003A3CC8, 0x1EF0F0, Num(f32(0x494F20)));
        call(f_003A7068, 0x1EF104, frame.sp + 0x20, 0x4024C8 /* "T: %1.1f (%1.1f)" */, v218, v223);
        call(f_002A0F88, 0x1EF11C, 0xA, 0x19, frame.sp + 0x20, -1);
        call(f_003A7068, 0x1EF13C, frame.sp + 0x20, 0x4024E0 /* "E: %d/%d" */, i32(0x494F34), i32(0x494F30));
        call(f_002A0F88, 0x1EF154, 0x6E, 0x19, frame.sp + 0x20, -1);
        v262 = call_wide(f_003A3CC8, 0x1EF164, Num(f32(0x3CE9AC)));
        v267 = call_wide(f_003A3CC8, 0x1EF170, Num(f32(0x3CE9B0)));
        v272 = call_wide(f_003A3CC8, 0x1EF17C, Num(f32(0x3CE9B4)));
        call(f_003A7068, 0x1EF194, frame.sp + 0x20, 0x4024F0 /* "C: %5.1f, %5.1f, %5.1f" */, v262, v267, v272);
        call(f_002A0F88, 0x1EF1AC, 0xA, 0x32, frame.sp + 0x20, -1);
        v294 = call_wide(f_003A3CC8, 0x1EF1BC, Num(f32(frame.sp)));
        v299 = call_wide(f_003A3CC8, 0x1EF1C8, Num(f32(frame.sp + 4)));
        v304 = call_wide(f_003A3CC8, 0x1EF1D4, Num(f32(frame.sp + 8)));
        call(f_003A7068, 0x1EF1EC, frame.sp + 0x20, 0x402508 /* "R: %5.2f, %5.2f, %5.2f" */, v294, v299, v304);
        call(f_002A0F88, 0x1EF204, 0xA, 0x41, frame.sp + 0x20, (int32_t)0xFFC0C0C0u);
        v331 = call_wide(f_003A3CC8, 0x1EF228, Num(f32(0x3CE9B8) / 0.017453294f));
        call(f_003A7068, 0x1EF238, frame.sp + 0x20, 0x402520 /* "F: %3.0f" */, v331);
        call(f_002A0F88, 0x1EF250, 0xC8, 0x41, frame.sp + 0x20, -256);
        if (i32(0x494F30) == 0) {
            v375 = v15 + 0xA;
            v374 = i32(frame.sp + 0x538) + 0xA;
            v440 = i32(0x3CF230);
        } else {
            i = 0;
            call(f_002A0FB0, 0x1EF278, 0xA, 0x5A, 0x104, 0x69, 0x40000000);
            r369 = 250.0f / max(0.01f, f32(0x3CF218));
            if (i32(0x494F30) <= 0) {
                r371 = r215 * r369;
                v374 = i32(frame.sp + 0x538) + 0xA;
                v375 = v15 + 0xA;
            } else {
                r371 = r215 * r369;
                v374 = i32(frame.sp + 0x538) + 0xA;
                v375 = v15 + 0xA;
                for (;;) {
                    v380 = i32(0x494F38);
                    r392 = f32(v380 + i * 0x30C);
                    v396 = 0;
                    if (abs(r392 - f32(i32(0x3CF23C) * 0x30C + v380)) <= 1.1920929e-07f) v396 = 1;
                    ++i;
                    v413 = 0x104 >= to_int(r392 * r369 + 0.5f) + 0xA ? to_int(r392 * r369 + 0.5f) + 0xA : 0x104;
                    call(f_002A0FB0, 0x1EF368, v413, 0x5A, v413 + 1, 0x69, v396 != 0 ? -1 : (int32_t)0xFF000000u);
                    if (i >= i32(0x494F30)) break;
                }
            }
            r427 = r371 + 0.5f;
            v435 = 0x104 >= to_int(r427) + 0xA ? to_int(r427) + 0xA : 0x104;
            call(f_002A0FB0, 0x1EF3E0, v435, 0x5A, v435 + 1, 0x69, -256);
            v440 = i32(0x3CF230);
        }
        v448 = i32(0x3CF33C) + v440 * 0x10;
        v455 = v374;
        call(f_001ED1F0, 0x1EF448, 0x18E, 8, 0x258, i32(v448 + 8) * i32(frame.sp + 0x538) + v374, i32(0x494F00));
        j = 0;
        call(f_001ED1F0, 0x1EF464, 0x18E, 8, 0x258, v375, 0x32000000);
        call(f_001ED1E8, 0x1EF47C, 0x190, 0xA, i32(v448 + 4), -1);
        if (i32(v448 + 8) > 0) {
            v486 = i32(v448);
            for (;;) {
                v487 = j * 0x10;
                v488 = v487 + v486;
                v489 = i32(v488 + 0xC);
                if (v489 == 0) {
                    call(f_003A778C, 0x1EF4F0, frame.sp + 0x120, i32(v488));
                    v502 = i32(0x3CF234);
                } else {
                    if (i32(v489) == 0) {
                        v494 = 0x402540;
                    } else {
                        v494 = 0x402538;
                    }
                    call(f_003A7068, 0x1EF4DC, frame.sp + 0x120, 0x402530 /* "[%s] %s" */, v494, i32(v487 + v486));
                    v502 = i32(0x3CF234);
                }
                v508 = v455;
                v511 = v502 ^ j;
                v455 += i32(frame.sp + 0x538);
                ++j;
                call(f_001ED1E8, 0x1EF51C, 0x190, v508, frame.sp + 0x120, v511 == 0 ? -256 : -1);
                if (j >= i32(v448 + 8)) break;
                v486 = i32(v448);
            }
        }
        if (i32(0x3CF2E4) == 0) {
            call(f_003A7068, 0x1EF6A4, frame.sp + 0x20, 0x402598 /* "%c - Un/Pause" */, 0x70);
            call(f_001ED1E8, 0x1EF6C0, 0x10E, 5, frame.sp + 0x20, -1);
            call(f_003A7068, 0x1EF6D4, frame.sp + 0x20, 0x4025A8 /* "%c - Restart" */, 0x72);
            v655 = v15 * 2 + 5;
            call(f_001ED1E8, 0x1EF6F0, 0x10E, v15 + 5, frame.sp + 0x20, -1);
            call(f_003A7068, 0x1EF704, frame.sp + 0x20, 0x4025B8 /* "%c - Change Cam" */, 0x63);
            v671 = v655 + v15;
            call(f_001ED1E8, 0x1EF720, 0x10E, v655, frame.sp + 0x20, -1);
            call(f_003A7068, 0x1EF734, frame.sp + 0x20, 0x4025C8 /* "%c - +0.1 Secs" */, 0x69);
            v687 = v671 + v15;
            call(f_001ED1E8, 0x1EF750, 0x10E, v671, frame.sp + 0x20, -1);
            call(f_003A7068, 0x1EF764, frame.sp + 0x20, 0x4025D8 /* "%c - Save" */, 0x6C);
            call(f_001ED1E8, 0x1EF780, 0x10E, v687, frame.sp + 0x20, -1);
            call(f_003A7068, 0x1EF794, frame.sp + 0x20, 0x4025E8 /* "%c - Hide" */, 0x68);
            call(f_001ED1E8, 0x1EF7AC, 0x10E, v687 + v15, frame.sp + 0x20, -1);
        } else {
            call(f_001ED1F0, 0x1EF554, 0xC8, 0xC8, 0x190, v15 + 0xD4, i32(0x494F00));
            call(f_003A7068, 0x1EF56C, frame.sp + 0x20, 0x402548 /* "%s_" */, 0x3CF4B0);
            call(f_001ED1E8, 0x1EF584, 0xCE, 0xCE, frame.sp + 0x20, -1);
            if (i32(0x3CF2F4) != 0) {
                call(f_001ED1E8, 0x1EF5AC, 0x10E, 5, 0x402550 /* "VALID ENTRIES" */, -1);
                call(f_001ED1E8, 0x1EF5CC, 0x10E, v15 + 5, 0x402560 /* "(and combos of):" */, -1);
                v567 = v15 * 2 + 5;
                call(f_001ED1E8, 0x1EF5EC, 0x10E, v567, 0x401330 /* "all" */, -1);
                v577 = v567 + v15;
                call(f_001ED1E8, 0x1EF60C, 0x10E, v577, 0x401368 /* "even" */, -1);
                v587 = v577 + v15;
                call(f_001ED1E8, 0x1EF62C, 0x10E, v587, 0x401370 /* "odd" */, -1);
                v597 = v587 + v15;
                call(f_001ED1E8, 0x1EF64C, 0x10E, v597, 0x401348 /* "first" */, -1);
                v607 = v597 + v15;
                call(f_001ED1E8, 0x1EF66C, 0x10E, v607, 0x401338 /* "last" */, -1);
                call(f_001ED1E8, 0x1EF688, 0x10E, v607 + v15, 0x402578 /* "## (Car index in lineup)" */, -1);
            }
        }
        if (i32(0x3CF2E8) != 0) {
            v733 = 0;
            call(f_001ED1F0, 0x1EF7E4, 0xA, 0x7D, 0x104, v15 * 0xE + 0x7D, i32(0x494F00));
            call(f_001ED1E8, 0x1EF800, 0xA, 0x7D, 0x4025F8 /* "[ and ] Scroll" */, (int32_t)0xE6969696u);
            v754 = i32(0x3CF240) * 0xA;
            v756 = v15 * 2 + 0x7D;
            if (v754 < i32(0x494F30)) {
                v757 = v754;
                for (;;) {
                    v762 = v757 * 0x30C;
                    v766 = call_wide(f_003A3CC8, 0x1EF848, Num(f32(v762 + i32(0x494F38))));
                    v773 = 0x401470 /* "debug" */;
                    v774 = v762 + i32(0x494F38);
                    v775 = i32(v774 + 8);
                    k = 0;
                    if (v775 <= 0) {
                        v777 = v733 + 1;
                        v778 = v756 + v15;
                        v782 = i32(v774 + 4);
                    } else {
                        v777 = v733 + 1;
                        v778 = v756 + v15;
                        v779 = i8(v773);
                        for (;;) {
                            ++k;
                            if (v779 == 0) {
                                ++v773;
                            } else {
                                for (;;) {
                                    ++v773;
                                    if (i8(v773) == 0) {
                                        ++v773;
                                        break;
                                    }
                                }
                            }
                            if (k >= v775) {
                                v782 = i32(v774 + 4);
                                break;
                            }
                            v779 = i8(v773);
                        }
                    }
                    v733 = v777;
                    call(f_003A7068, 0x1EF8DC, frame.sp + 0x20, 0x402608 /* "%5.2f   %4d   %s" */, v766, v782, v773);
                    v796 = v756;
                    v756 = v778;
                    call(f_001ED1E8, 0x1EF910, 0xA, v796, frame.sp + 0x20, v757 != i32(0x3CF23C) ? -1 : -256);
                    if (v777 >= 0xA) break;
                    v757 = v754 + v777;
                    if (v757 >= i32(0x494F30)) break;
                }
            }
            if (v754 < i32(0x494F30) - 0xA) {
                call(f_001ED1E8, 0x1EF968, 0xA, v756, 0x402620, -1);
                call(f_001ED1E8, 0x1EF984, 0xA, v756 + v15 - 0xA, 0x402620, -1);
            }
            call(f_001EEBF8, 0x1EF98C);
        }
        call(f_002A0F40, 0x1EF994);
        v839 = i32(0x494F30);
        if (v839 > 0) {
            v844 = i32(frame.sp + 0x534);
            if (i32(0x3CF23C) >= v839) goto L1EFBB8;
            v846 = call(f_00211200, 0x1EF9C4, -1);
            call(f_0034D7D0, 0x1EF9CC, v846);
            call(f_00212D58, 0x1EF9D4);
            v863 = i32(0x3CF23C) * 0x30C + i32(0x494F38);
            v865 = frame.sp + 0x220;
            if ((v863 & 7) == 0) {
                v871 = v863 + 0x300;
                for (;;) {
                    v873 = u64(v863 + 8);
                    v874 = u64(v863 + 0x10);
                    v875 = u64(v863 + 0x18);
                    u64(v865) = u64(v863);
                    u64(v865 + 8) = v873;
                    u64(v865 + 0x10) = v874;
                    u64(v865 + 0x18) = v875;
                    v863 += 0x20;
                    v865 += 0x20;
                    if (v863 == v871) break;
                }
            } else {
                v866 = v863 + 0x300;
                for (;;) {
                    v868 = u64(v863 + 8);
                    v869 = u64(v863 + 0x10);
                    v870 = u64(v863 + 0x18);
                    u64(v865) = u64(v863);
                    u64(v865 + 8) = v868;
                    u64(v865 + 0x10) = v869;
                    u64(v865 + 0x18) = v870;
                    v863 += 0x20;
                    v865 += 0x20;
                    if (v863 == v866) break;
                }
            }
            v877 = i32(v863 + 8);
            u64(v865) = u64(v863);
            i32(v865 + 8) = v877;
            v878 = i32(frame.sp + 0x228);
            if (v878 != 5) {
                if (v878 >= 6) {
                    if (v878 != 6) {
                        v844 = i32(frame.sp + 0x534);
                        goto L1EFBB8;
                    }
                    call(f_00207A58, 0x1EFAF4, frame.sp + 0x434, Num(2.0f));
                    v844 = i32(frame.sp + 0x534);
                    goto L1EFBB8;
                }
                v844 = i32(frame.sp + 0x534);
                if (v878 != 4 || i32(frame.sp + 0x430) != 0) goto L1EFBB8;
                call(f_00212778, 0x1EFB10, frame.sp + 0x530);
                r890 = f32(frame.sp + 0x438);
                r892 = f32(frame.sp + 0x43C);
                f32(frame.sp + 0x10) = r890;
                i32(frame.sp + 0x14) = 0;
                f32(frame.sp + 0x18) = r892;
                f32(frame.sp + 0x14) = call_f(f_002126C0, 0x1EFB34, frame.sp + 0x530, r890, r892);
                call(f_00207A58, 0x1EFB50, i32(frame.sp + 0x53C), Num(2.0f));
                v844 = i32(frame.sp + 0x534);
                goto L1EFBB8;
            }
            v844 = i32(frame.sp + 0x534);
            if (i32(frame.sp + 0x430) != 2) goto L1EFBB8;
            call(f_00212778, 0x1EFB74, frame.sp + 0x532);
            r922 = f32(frame.sp + 0x43C);
            r924 = f32(frame.sp + 0x440);
            f32(frame.sp + 0x10) = r922;
            i32(frame.sp + 0x14) = 0;
            f32(frame.sp + 0x18) = r924;
            f32(frame.sp + 0x14) = call_f(f_002126C0, 0x1EFB98, frame.sp + 0x532, r922, r924);
            call(f_00207A58, 0x1EFBB4, i32(frame.sp + 0x53C), Num(2.0f));
        }
        v844 = i32(frame.sp + 0x534);
L1EFBB8:
        v175 = call(f_001ED1F8, 0x1EFBC0, 0xA, v844);
    } else {
        call(f_002A0FB0, 0x1EF024, 5, 5, 0x87, v15 + 0xF, i32(0x494F00));
        call(f_002A0F88, 0x1EF040, 0xA, 0xA, 0x402488 /* "HIDDEN ('H')" */, -1);
        v175 = call(f_002A0F40, 0x1EF048);
    }
    return ret(v175);
}
DECOMP_PORT(001EED68, 0)

static void decomp_001EFBF8(void) {
    if (i32(0x494F18) == 0) return tail(f_00331E48, 0x402628 /* "InterludeSkipToEnd: interlude not active!" */);
    f32(0x494F20) = min(100.0f, f32(0x3CF218)) - f32(kRaceClock);
    return ret(0x3D0000);
}
DECOMP_PORT(001EFBF8, kDiffNoResult)

static void decomp_001EFC40(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v7;
    int32_t v78;
    int32_t v45;
    int32_t v49;
    v5 = self & 0xFFFF;
    if (i32(0x3CF2E4) == 0) {
        if (v5 == 0x68) i32(0x3CF210) = i32(0x3CF210) ^ 1;
        v7 = 0;
        if (i32(0x3CF210) == 0) {
            if (v5 == 0x69) {
                call(f_001ED248, 0x1EFD68);
                v7 = 0;
            } else {
                if (v5 >= 0x6A) {
                    if (v5 == 0x72) {
                        call(f_00175648, 0x1EFD3C, 0x4200, 0);
                        i32(0x3CF214) = 1;
                    } else {
                        if (v5 < 0x73) {
                            v7 = 0;
                            if (v5 != 0x6C) return ret(v7);
                            call(f_001EE4C0, 0x1EFD58, 0x401980 /* "intrlude.txt" */);
                            v7 = 0;
                            return ret(v7);
                        }
                        if (v5 == 0x126) {
                            v78 = i32(0x3CF234) - 1;
                            i32(0x3CF234) = v78;
                            if (v78 < 0) goto L1EFDA0;
                        } else {
                            v7 = 0;
                            if (v5 != 0x128) return ret(v7);
                            v78 = i32(0x3CF234) + 1;
                            i32(0x3CF234) = v78;
                            if (v78 < 0) goto L1EFDA0;
                        }
                        if (v78 >= i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C) + 8)) {
                            i32(0x3CF234) = 0;
                            goto L1EFE70;
                        }
                        v7 = 0;
                        return ret(v7);
L1EFDA0:
                        i32(0x3CF234) = i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C) + 8) - 1;
                    }
                } else {
                    if (v5 == 0x5B) {
                        if (i32(0x3CF2E8) == 0) goto L1EFE70;
                        v45 = i32(0x3CF23C);
                        v49 = v45 - 1;
                        if (v45 <= 0) goto L1EFE50;
                        i32(0x3CF23C) = v49;
                    } else {
                        if (v5 < 0x5C) {
                            v7 = 0;
                            if (v5 != 0xD) return ret(v7);
                            call(f_001ED340, 0x1EFE70);
                            goto L1EFE70;
                        }
                        if (v5 != 0x5D) {
                            v7 = 0;
                            if (v5 != 0x63) return ret(v7);
                            i32(0x4950E8) = i32(0x4950E8) ^ 1;
                            goto L1EFE70;
                        }
                        if (i32(0x3CF2E8) == 0) goto L1EFE70;
                        v45 = i32(0x3CF23C);
                        v49 = v45 + 1;
                        if (v45 >= i32(0x494F30) - 1) goto L1EFE50;
                        i32(0x3CF23C) = v49;
                    }
                    v45 = v49;
L1EFE50:
                    i32(0x3CF240) = quotient(v45, 0xA);
                }
L1EFE70:
                v7 = 0;
            }
        }
    } else {
        v7 = call(f_001ED400, 0x1EFC60, v5);
    }
    return ret(v7);
}
DECOMP_PORT(001EFC40, 0)

static void decomp_001EFE80(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1EFE94, 0x494F10);
    Num r10 = f32(0x3F0FF4);
    f32(0x494F08) = r10;
    i32(0x494F04) = (int32_t)0xFFFF0000u;
    i32(0x494F00) = 0x7F000000;
    f32(0x494F0C) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(001EFE80, kDiffFloatRet)

static void decomp_001EFED0(void) {
    Frame frame(0x10);
    int32_t v10;
    call(f_001EBE78, 0x1EFEE0);
    if (u8(0x3CF348) != 0xFF) {
        int32_t i = 1;
        for (;;) {
            v10 = 0x3CF348;
            if ((uint32_t)i >= (uint32_t)0x37) break;
            if (u8(i + v10) == 0xFF) {
                v10 = 0x3D0000;
                i32(0x3CF238) = i;
                break;
            }
            ++i;
        }
    } else {
        v10 = 0x3D0000;
        i32(0x3CF238) = 0;
    }
    i32(0x3CF2E4) = 0;
    return ret(v10);
}
DECOMP_PORT(001EFED0, kDiffNoResult)

static void decomp_001EFF48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001EFF48, 0)

static void decomp_001EFF50(void) {
    int32_t v2 = i32(0x3CF23C);
    i32(0x3CF240) = quotient(v2, 0xA);
    return ret(quotient(v2, 0xA));
}
DECOMP_PORT(001EFF50, 0)

static void decomp_001EFF70(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x3CF234) + self;
    i32(0x3CF234) = v3;
    if (v3 < 0) {
        int32_t v10 = i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C) + 8);
        i32(0x3CF234) = v10 - 1;
        return ret(v10 - 1);
    }
    int32_t v19 = v3 < i32(i32(0x3CF230) * 0x10 + i32(0x3CF33C) + 8);
    if (v19 == 0) i32(0x3CF234) = 0;
    return ret(v19);
}
DECOMP_PORT(001EFF70, 0)

static void decomp_001EFFE0(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v4 = 0;
    for (;;) {
        int32_t v9 = v4 * 0x10;
        int32_t v10 = v9 + i32(0x3CF33C);
        int32_t v11 = i32(v10);
        int32_t v12 = i32(0x3CF33C);
        if (v11 != 0) {
            call(f_0012DC38, 0x1F0020, v11);
            v10 = v9 + i32(0x3CF33C);
            v12 = i32(0x3CF33C);
        }
        i32(v10) = 0;
        int32_t v18 = v4 * 0x10 + 0x10;
        int32_t v20 = i32(v18 + v12);
        int32_t v21 = v18 + v12;
        if (v20 != 0) {
            call(f_0012DC38, 0x1F0050, v20);
            v21 = v18 + i32(0x3CF33C);
        }
        int32_t v27 = i32(0x3CF33C);
        int32_t v28 = v4 * 0x10 + 0x20;
        i32(v21) = 0;
        int32_t v29 = v28 + v27;
        int32_t v30 = i32(v29);
        v4 += 3;
        if (v30 != 0) {
            call(f_0012DC38, 0x1F0080, v30);
            v29 = v28 + i32(0x3CF33C);
        }
        v35 = v4 < 0x21;
        i32(v29) = 0;
        if (v35 == 0) {
            int32_t v36 = i32(0x3CF33C);
            if (v36 == 0) {
                i32(0x3CF33C) = 0;
            } else {
                v35 = call(f_0012DC38, 0x1F00A8, v36);
                i32(0x3CF33C) = 0;
            }
            return ret(v35);
        }
    }
}
DECOMP_PORT(001EFFE0, 0)

static void decomp_001F00C8(void) {
    Frame frame(0x30);
    call(f_003A778C, 0x1F00EC, 0x3CF8D0, 0x3CF4B0);
    i8(0x3CF4B0) = u8(0x401658);
    if (i8(0x3CF8D0) == 0) {
        i32(0x3CF8D0) = i32(0x401328 /* "nobody" */);
        i8(0x3CF8D4) = i8(0x40132C);
        i8(0x3CF8D5) = i8(0x40132D);
        i8(0x3CF8D6) = i8(0x40132E);
    }
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF2EC) = 0;
    i32(0x3CF2F4) = 0;
    return ret(0x1F0C88);
}
DECOMP_PORT(001F00C8, 0)

static void decomp_001F0168(void) {
    Frame frame(0x30);
    call(f_003A778C, 0x1F018C, 0x3CF7D0, 0x3CF4B0);
    int32_t v14 = u8(0x401658);
    i8(0x3CF4B0) = v14;
    if (i8(0x3CF7D0) == 0) {
        v14 = 0x400000 /* "rdtrdmg.sfx" */;
        i32(0x3CF7D0) = i32(0x401330 /* "all" */);
    }
    return ret(v14);
}
DECOMP_PORT(001F0168, 0)

static void decomp_001F01D0(void) {
    Frame frame(0x20);
    i32(0x3CF2F4) = 1;
    f32(0x3CF9D0) = f32(0x3CF2C8);
    f32(0x3CF9D4) = f32(0x3CF2D0);
    call(f_001ED2E0, 0x1F0210, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F01D0, 0)

static void decomp_001F0238(void) {
    Frame frame(0x20);
    i32(0x3CF7C4) = 1;
    i32(0x3CF2F4) = 1;
    call(f_001ED2E0, 0x1F0260, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F0238, 0)

static void decomp_001F0288(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_003A4D78, 0x1F02A0, 0x3CF4B0);
    i8(0x3CF4B0) = u8(0x401658);
    i32(0x3CF9D8) = v6;
    return ret(v6);
}
DECOMP_PORT(001F0288, 0)

static void decomp_001F02C8(void) {
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF7C4) = 2;
    return ret(0x1F0C88);
}
DECOMP_PORT(001F02C8, 0)

static void decomp_001F02F8(void) {
    Frame frame(0x20);
    i32(0x3CF2F4) = 1;
    i32(0x3CF7C4) = 0;
    call(f_001ED2E0, 0x1F0320, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F02F8, 0)

static void decomp_001F0348(void) {
    Frame frame(0x30);
    call(f_003A778C, 0x1F036C, 0x3CF6B8, 0x3CF4B0);
    i8(0x3CF4B0) = u8(0x401658);
    if (i8(0x3CF6B8) == 0) {
        i32(0x3CF6B8) = i32(0x401328 /* "nobody" */);
        i8(0x3CF6BC) = i8(0x40132C);
        i8(0x3CF6BD) = i8(0x40132D);
        i8(0x3CF6BE) = i8(0x40132E);
    }
    call(f_001ED2E0, 0x1F03BC, 0);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0C88;
    return ret(0x1F0C88);
}
DECOMP_PORT(001F0348, 0)
