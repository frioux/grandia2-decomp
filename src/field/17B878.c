#include "common.h"
#include "field_debug.h"

extern s32 gDebugProgramCursor;
extern char *gDebugProgramNames[];
extern s32 gDebugProgramIndex;
extern s32 gDebugProgramArg;
extern char gDebugProgramCursorMark[]; /* the cursor mark */
extern void FieldCallProgram(s32);

void DebugProgramCallPage(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugProgramCursor -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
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
            if (gFieldPad->pressed & 0x40) {
                gDebugProgramIndex -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugProgramIndex += 1;
            }
            if (gDebugProgramIndex > 0) {
                gDebugProgramIndex = 0;
            }
            if (gDebugProgramIndex < 0) {
                gDebugProgramIndex = 0;
            }
            if (gFieldPad->pressed & 2) {
                if (gDebugProgramIndex == 0) {
                    FieldCallProgram(gDebugProgramArg);
                }
            }
            break;
        case 1:
            if (gDebugProgramIndex == 0) {
                if (gFieldPad->pressed & 0x40) {
                    gDebugProgramArg -= 1;
                }
                if (gFieldPad->pressed & 0x80) {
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
