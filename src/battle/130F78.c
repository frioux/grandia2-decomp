#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110C30;

extern Pad00110C30 btlPads[];
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern void DbgBtlPrintCursor(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define NUMBER ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)
typedef struct {
    u32 b0 : 8, b1 : 8, b2 : 8, b3 : 8;
    u32 b4 : 8, b5 : 8, b6 : 8, b7 : 8;
} Flags00130F78;

extern Flags00130F78 fxTraceColors[];
extern char dbgTraceColorPageTitleText[];
extern char dbgTraceColorPageDebugUnitText[];
extern char dbgTraceColorPageLine1Text[];
extern char dbgTraceColorPageLine2Text[];
extern char dbgTraceColorPageLine3Text[];
extern char dbgTraceColorPageLine4Text[];
extern char dbgTraceColorPageLine5Text[];

/* The debug menu's page for editing the battle's flags a byte at a time. */
void DbgBtlTraceColorPage(void) {
    f32 step;

    if (btlPads[1].pressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 8;
        }
    } else if (btlPads[1].pressed & 0x20) {
        if (++btlDebugCursor >= 9) {
            btlDebugCursor = 0;
        }
    } else if (btlPads[1].pressed & 0xC0) {
        step = 1.0f;
        if (btlPads[1].held & 4) {
            step = 16.0f;
        }
        if (btlPads[1].pressed & 0x40) {
            step = -step;
        }
        switch (btlDebugCursor) {
        case 0:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = 0x3F;
                }
            } else {
                if (++btlDebugUnit >= 0x40) {
                    btlDebugUnit = 0;
                }
            }
            break;
        case 1:
            fxTraceColors[btlDebugUnit].b3 += (s32)step;
            break;
        case 2:
            fxTraceColors[btlDebugUnit].b2 += (s32)step;
            break;
        case 3:
            fxTraceColors[btlDebugUnit].b1 += (s32)step;
            break;
        case 4:
            fxTraceColors[btlDebugUnit].b0 += (s32)step;
            break;
        case 5:
            fxTraceColors[btlDebugUnit].b7 += (s32)step;
            break;
        case 6:
            fxTraceColors[btlDebugUnit].b6 += (s32)step;
            break;
        case 7:
            fxTraceColors[btlDebugUnit].b5 += (s32)step;
            break;
        case 8:
            fxTraceColors[btlDebugUnit].b4 += (s32)step;
            break;
        }
    }
    PRINT(0x10007, dbgTraceColorPageTitleText);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    PRINT(0x30009, dbgTraceColorPageDebugUnitText, btlDebugUnit);
    PRINT(0x3000A, dbgTraceColorPageLine1Text);
    PRINT(0x9000B, dbgTraceColorPageLine2Text);
    PRINT(0x9000C, dbgTraceColorPageLine3Text);
    PRINT(0x9000D, dbgTraceColorPageLine4Text);
    PRINT(0x3000E, dbgTraceColorPageLine5Text);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x9000F, dbgTraceColorPageLine2Text);
    PRINT(0x90010, dbgTraceColorPageLine3Text);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x90011, dbgTraceColorPageLine4Text);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000A, fxTraceColors[btlDebugUnit].b3, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000B, fxTraceColors[btlDebugUnit].b2, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000C, fxTraceColors[btlDebugUnit].b1, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000D, fxTraceColors[btlDebugUnit].b0, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000E, fxTraceColors[btlDebugUnit].b7, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000F, fxTraceColors[btlDebugUnit].b6, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE0010, fxTraceColors[btlDebugUnit].b5, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE0011, fxTraceColors[btlDebugUnit].b4, 2);
}
