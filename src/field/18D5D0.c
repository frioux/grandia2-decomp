#include "common.h"
#include "field_debug.h"

extern s16 gDebugCamScriptMode;     /* editor mode */
extern s16 gDebugCamScriptArg;     /* argument shown */
extern s16 gDebugCamScriptArgCount;     /* argument count */
extern s8 gScriptArgKinds[];    /* argument kinds */
extern u8 *gDebugCamScriptCommand;     /* the command being edited */
extern char gDebugEditCursorMark[];

/* edits one argument of a camera script command */
void CamScriptEditArg(void) {
    s32 step = 0;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugCamScriptArg -= 1;
            if (gDebugCamScriptArg < 0) {
                gDebugCamScriptArg = gDebugCamScriptArgCount - 1;
            }
        } else if (gFieldPad->pressed & PAD_DOWN) {
            gDebugCamScriptArg += 1;
            if (gDebugCamScriptArgCount - 1 < gDebugCamScriptArg) {
                gDebugCamScriptArg = 0;
            }
        } else if (gFieldPad->pressed & PAD_RIGHT) {
            step = 1;
        } else if (gFieldPad->pressed & PAD_LEFT) {
            step = -1;
        } else if (gFieldPad->pressed & PAD_B) {
            gDebugCamScriptMode = 1;
        }
        if (step != 0) {
            switch (gScriptArgKinds[gDebugCamScriptArg]) {
            case 0:
                *(f32 *)(gDebugCamScriptCommand + gDebugCamScriptArg * 4 + 4) += step;
                break;
            case 1:
                *(s32 *)(gDebugCamScriptCommand + gDebugCamScriptArg * 4 + 4) += step;
                break;
            }
        }
    }
    njPrintC((gDebugCamScriptArg + 0x18) | 0x20000, gDebugEditCursorMark);
}
