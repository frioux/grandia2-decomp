/*
 * The debug page that calls up the other programs.
 */
#include "common.h"
#include "field_debug.h"

extern s32 gDebugProgramCursor;
extern char *gDebugProgramNames[];
extern s32 gDebugProgramIndex;
extern s32 gDebugProgramArg;
extern char gDebugProgramCursorMark[]; /* the cursor mark */

extern void FieldCallProgram(s32);

void DebugProgramCallPage(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugProgramCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugProgramCursor += 1;
        }
        if (gDebugProgramCursor >= 2) {
            gDebugProgramCursor = 0;
        }
        if (gDebugProgramCursor < 0) {
            gDebugProgramCursor = 1;
        }
        switch (gDebugProgramCursor) {
        case 0:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugProgramIndex -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugProgramIndex += 1;
            }
            if (gDebugProgramIndex > 0) {
                gDebugProgramIndex = 0;
            }
            if (gDebugProgramIndex < 0) {
                gDebugProgramIndex = 0;
            }
            if (gFieldPad->pressed & PAD_B) {
                if (gDebugProgramIndex == 0) {
                    FieldCallProgram(gDebugProgramArg);
                }
            }
            break;
        case 1:
            if (gDebugProgramIndex == 0) {
                if (gFieldPad->pressed & PAD_LEFT) {
                    gDebugProgramArg -= 1;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    gDebugProgramArg += 1;
                }
            }
            break;
        }
    }
    njPrintC(0xA0002, STR_0023C718);
    njPrintC((gDebugProgramCursor + 4) | 0x10000, gDebugProgramCursorMark);
    njPrint(0x20004, STR_0023C728, gDebugProgramNames[gDebugProgramIndex]);
    if (gDebugProgramIndex == 0) {
        njPrint(0x20005, STR_0023C740, gDebugProgramArg);
    }
}
