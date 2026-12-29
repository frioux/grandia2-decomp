#include "common.h"
/* G: 8 */

extern s32 func_00290338(s32);
extern s32 func_00290358();
extern void func_00290B88();
extern void func_00290EB0();
extern void func_00292380();
extern void func_002938D8();
extern s32 D_00401904;
extern s8 D_00401910;
extern void func_002902D8(s32, s32);
extern void func_00290458();
extern void func_00291640();
extern void func_00293470();
extern s32 D_00401908;
extern s32 D_0040190C;

s32 func_002903A8(s32 arg0, s8 arg1) {
    s32 temp_v0;

    D_00401910 = arg1;
    D_00401904 = arg0;
    D_00401904 = func_00290358();
    func_00290EB0();
    func_00292380();
    func_002938D8();
    func_00290B88();
    temp_v0 = func_00290338(D_00401904);
    D_00401904 = temp_v0;
    return (s32) (temp_v0 - arg0) >> 4;
}

void func_00290408(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_00401908 = arg0;
    D_0040190C = arg1;
    func_00290458();
    func_00291640();
    func_00293470();
    func_002902D8(arg2, arg3);
}

/* G: 8 */

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 columns;
    s32 rows;
    s32 unk20;
} Node;
extern Node dbgWindows[];
extern s32 D_01141ED0[];
extern s32 D_00401908;
extern s32 D_0040190C;
extern s32 D_00401A58;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;

void func_00290458(void) {
    s32 i;

    if (D_00401908 == 0x280) {
        dbgCellWidth = 8;
    } else {
        dbgCellWidth = 4;
    }
    if (D_0040190C == 0x1C0) {
        dbgCellHeight = 0x20;
    } else {
        dbgCellHeight = 8;
    }
    D_00401A58 = 0;
    for (i = 0; i < 0x40; i++) {
        D_01141ED0[i] = 0;
    }
    for (i = 0; i < 0x40; i++) {
        dbgWindows[i].unk0 = 0;
        dbgWindows[i].unk4 = 0;
        dbgWindows[i].unk8 = 0;
        dbgWindows[i].unkC = 0;
    }
    dbgWindows[0].unkC = 4;
    dbgWindows[1].unk8 = 0x3F;
    dbgWindows[0].unk0 = 1;
    dbgWindows[1].unkC = 0;
    dbgWindows[1].unk4 = 0;
    dbgWindows[1].unk0 = -1;
    dbgWindows[0].unk4 = -1;
    dbgWindows[0].unk10 = 0;
    dbgWindows[0].unk14 = 0;
    dbgWindows[0].columns = D_00401908 / dbgCellWidth;
    dbgWindows[0].rows = D_0040190C / dbgCellHeight;
    dbgWindows[0].unk20 = 0;
}
