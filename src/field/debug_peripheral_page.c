/*
 * The debug peripheral page.
 */
#include "common.h"
#include "field_debug.h"

extern s8 D_00236B7D;
extern s8 gFieldAreaMapOpen;
extern u8 gFieldMenuOpen;
extern s8 gDebugItemViewOpen;
extern s32 gDebugPeripheralCursor;
extern s32 gDebugPeripheralRunMode;
extern s32 gDebugPeripheralCursorLine;
extern s32 gFieldRunMode;
extern char *gDebugRunModeNames[];

extern void CamTiltFramesSet(f32);
extern f32 CamTiltFramesGet(void);
extern void CamTurnSpeedSet(f32);
extern f32 CamTurnSpeedGet(void);

void MenuOpenFlagsClear(void) {
    gDebugItemViewOpen = 0;
    gFieldAreaMapOpen = 0;
    gFieldMenuOpen = 0;
    D_00236B7D = 0;
}

void DebugPeripheralPage(void) {
    f32 value;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugPeripheralCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugPeripheralCursor += 1;
        }
        if (gDebugPeripheralCursor >= 3) {
            gDebugPeripheralCursor = 0;
        }
        if (gDebugPeripheralCursor < 0) {
            gDebugPeripheralCursor = 2;
        }
        switch (gDebugPeripheralCursor) {
        case 0:
            gDebugPeripheralCursorLine = 0;
            gDebugPeripheralRunMode = gFieldRunMode;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugPeripheralRunMode -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugPeripheralRunMode += 1;
            }
            if (gDebugPeripheralRunMode < 0) {
                gDebugPeripheralRunMode = 0;
            }
            if (gDebugPeripheralRunMode >= 3) {
                gDebugPeripheralRunMode = 2;
            }
            gFieldRunMode = gDebugPeripheralRunMode;
            break;
        case 1:
            gDebugPeripheralCursorLine = gDebugPeripheralCursor;
            value = CamTurnSpeedGet();
            if (gFieldPad->pressed & PAD_LEFT) {
                value -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                value += 0.1f;
            }
            CamTurnSpeedSet(value);
            break;
        case 2:
            gDebugPeripheralCursorLine = gDebugPeripheralCursor;
            value = CamTiltFramesGet();
            if (gFieldPad->pressed & PAD_LEFT) {
                value -= 1.0f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                value += 1.0f;
            }
            CamTiltFramesSet(value);
            break;
        }
    }
    njPrintC(0x50003, STR_0023E988);
    njPrintC((gDebugPeripheralCursorLine + 4) | 0x10000, STR_0023E998);
    njPrint(0x50004, STR_0023E9A0, gDebugRunModeNames[gFieldRunMode]);
    njPrint(0x50005, STR_0023E9C0, CamTurnSpeedGet());
    njPrint(0x50006, STR_0023E9E0, CamTiltFramesGet());
}
