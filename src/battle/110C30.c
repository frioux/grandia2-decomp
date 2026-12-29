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
extern char D_00166930[];
extern char D_00166940[];
extern char D_00166950[];
extern char D_00166960[];
extern char D_00166970[];
extern char D_00166978[];
extern char D_00166980[];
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
    PRINT(0x10007, D_00166930);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    PRINT(0x30009, D_00166940);
    PRINT(0x3000A, D_00166950);
    PRINT(0x3000B, D_00166960);
    PRINT(0x3000C, D_00166970);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, D_00166978);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000E, D_00166980);
}
