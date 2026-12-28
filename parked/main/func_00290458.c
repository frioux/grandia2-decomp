/* 85: the order of the stores into the two root nodes. */
#include "common.h"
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
    for (i = 0x3F; i >= 0; i--) {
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
