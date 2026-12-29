#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110C30;

extern volatile u32 btlFlags;
extern Pad00110C30 btlPads[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern char dbgEnvMenuTitleText[];
extern char dbgEnvMenuLine1Text[];
extern char dbgEnvMenuLine2Text[];
extern char dbgEnvMenuLine3Text[];
extern char dbgEnvMenuLine4Text[];
extern char dbgEnvMenuLine5Text[];
extern char dbgEnvMenuLine6Text[];
extern void DbgBtlCameraPage(void);
extern void DbgBtlEnvLightPage(void);
extern void DbgBtlFieldPage(void);
extern void DebugEnvPage(void);
extern void DbgBtlTraceColorPage(void);
extern void DebugEncountPage(void);
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)

/* The first page of the debug menu. */
void DbgBtlEnvMenu(void) {
    switch ((s32)btlFlags & 0xFFF0) {
    case 0x1110:
        DbgBtlCameraPage();
        return;
    case 0x1120:
        DbgBtlEnvLightPage();
        return;
    case 0x1130:
        DbgBtlFieldPage();
        return;
    case 0x1140:
        DebugEnvPage();
        return;
    case 0x1150:
        DbgBtlTraceColorPage();
        return;
    case 0x1160:
        DebugEncountPage();
        return;
    }
    if (btlPads[1].pressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 5;
        }
    } else if (btlPads[1].pressed & 0x20) {
        if (++btlDebugCursor >= 6) {
            btlDebugCursor = 0;
        }
    }
    if (btlPads[1].pressed & 4) {
        switch (btlDebugCursor) {
        case 0:
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlFlags |= 0x1110;
            btlDebugCursor = 0;
            break;
        case 1:
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlFlags |= 0x1120;
            btlDebugCursor = 0;
            break;
        case 2:
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlFlags |= 0x1130;
            btlDebugCursor = 0;
            break;
        case 3:
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlFlags |= 0x1140;
            btlDebugCursor = 0;
            break;
        case 4:
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlFlags |= 0x1150;
            btlDebugCursor = 0;
            break;
        case 5:
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlFlags |= 0x1160;
            btlDebugCursor = 0;
            break;
        }
    }
    PRINT(0x10007, dbgEnvMenuTitleText);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    PRINT(0x30009, dbgEnvMenuLine1Text);
    PRINT(0x3000A, dbgEnvMenuLine2Text);
    PRINT(0x3000B, dbgEnvMenuLine3Text);
    PRINT(0x3000C, dbgEnvMenuLine4Text);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, dbgEnvMenuLine5Text);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000E, dbgEnvMenuLine6Text);
}
