#include "common.h"
/* G: 8 */

extern s32 dbgPacketEnd(s32);
extern s32 dbgPacketBegin();
extern void dbgWindowsDraw();
extern void dbgWindowsInput();
extern void dbgWidgetsUpdate();
extern void dbgMenusUpdate();
extern s32 dbgPacket;
extern s8 dbgKey;
extern void dbgFontInit(s32, s32);
extern void dbgWindowsInit();
extern void dbgWidgetsInit();
extern void dbgMenusInit();
extern s32 dbgScreenWidth;
extern s32 dbgScreenHeight;

s32 dbgUiUpdate(s32 arg0, s8 arg1) {
    s32 temp_v0;

    dbgKey = arg1;
    dbgPacket = arg0;
    dbgPacket = dbgPacketBegin();
    dbgWindowsInput();
    dbgWidgetsUpdate();
    dbgMenusUpdate();
    dbgWindowsDraw();
    temp_v0 = dbgPacketEnd(dbgPacket);
    dbgPacket = temp_v0;
    return (s32) (temp_v0 - arg0) >> 4;
}

void dbgUiInit(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    dbgScreenWidth = arg0;
    dbgScreenHeight = arg1;
    dbgWindowsInit();
    dbgWidgetsInit();
    dbgMenusInit();
    dbgFontInit(arg2, arg3);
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
extern s32 dbgWindowLayers[];
extern s32 dbgScreenWidth;
extern s32 dbgScreenHeight;
extern s32 dbgWindowCount;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;

void dbgWindowsInit(void) {
    s32 i;

    if (dbgScreenWidth == 0x280) {
        dbgCellWidth = 8;
    } else {
        dbgCellWidth = 4;
    }
    if (dbgScreenHeight == 0x1C0) {
        dbgCellHeight = 0x20;
    } else {
        dbgCellHeight = 8;
    }
    dbgWindowCount = 0;
    for (i = 0; i < 0x40; i++) {
        dbgWindowLayers[i] = 0;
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
    dbgWindows[0].columns = dbgScreenWidth / dbgCellWidth;
    dbgWindows[0].rows = dbgScreenHeight / dbgCellHeight;
    dbgWindows[0].unk20 = 0;
}
