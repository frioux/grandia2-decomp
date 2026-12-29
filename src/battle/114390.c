#include "common.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00114390;
extern volatile u32 btlFlags;
extern Pad00114390 btlPads[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern char dbgTestMenuTitleText[];
extern char dbgTestMenuLine1Text[];
extern char dbgTestMenuLine2Text[];
extern char dbgTestMenuLine3Text[];
extern char dbgTestMenuLine4Text[];
extern void DbgBtlScreenFxPage(void);
extern void DbgBtlMoviePage(void);
extern void SoundTest(void);
extern void DbgBtlDrawGrid(void);
extern void DbgBtlPrintCursor(s32, s32);

void DbgBtlTestMenu(void) {
    switch (((s32) btlFlags) & 0xFFFF) {
        case 0x1431:
            DbgBtlScreenFxPage();
            return;
        case 0x1432:
            DbgBtlMoviePage();
            return;
        case 0x1433:
            SoundTest();
            return;
        case 0x1434:
            DbgBtlDrawGrid();
            return;
    }
    if (btlPads[1].pressed & 0x10) {
        if ((--btlDebugCursor) < 0) {
            btlDebugCursor = 3;
        }
    } else
        if (btlPads[1].pressed & 0x20) {
        if ((++btlDebugCursor) >= 4) {
            btlDebugCursor = 0;
        }
    }
    if (btlPads[1].pressed & 4) {
        switch (btlDebugCursor) {
            case 0:
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlFlags |= 0x1431;
                btlDebugCursor = 0;
                break;
            case 1:
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlFlags |= 0x1432;
                btlDebugCursor = 0;
                break;
            case 2:
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlFlags |= 0x1433;
                btlDebugCursor = 0;
                break;
            case 3:
                btlFlags |= 0x1434;
                break;
        }
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, dbgTestMenuTitleText);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, dbgTestMenuLine1Text);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, dbgTestMenuLine2Text);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, dbgTestMenuLine3Text);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, dbgTestMenuLine4Text);
}
