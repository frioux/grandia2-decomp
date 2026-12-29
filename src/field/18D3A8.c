#include "common.h"
#include "field_debug.h"

extern s16 gDebugCamScriptMode;     /* editor mode */
extern s16 gDebugCamScriptCount;     /* commands in the script */
extern s16 gDebugCamScriptTop;     /* first command listed */
extern s16 gDebugCamScriptLine;     /* line */
extern s16 gDebugCamScriptPicked;     /* command picked */
extern s16 gDebugCamScriptArg;     /* argument shown */
extern s16 gDebugCamScriptArgCount;     /* argument count */
extern s8 gScriptArgKinds[];    /* argument kinds */
extern u8 *gDebugCamScriptCommand;     /* the command being edited */
extern u8 gDebugCamScriptMarks[];      /* lines changed */
extern char gDebugEditCursorMark[];
extern u8 *DebugCamScriptNthCommand(s16);
extern void CamScriptArgKinds(u8 *);

/* moves through the command list and opens a command's arguments */
void CamScriptList(void) {
    s32 i;
    s32 editable;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            if (gDebugCamScriptLine >= 3 || gDebugCamScriptTop == 0) {
                gDebugCamScriptLine -= 1;
                if (gDebugCamScriptLine < 0) {
                    gDebugCamScriptLine = 0;
                }
            } else {
                gDebugCamScriptTop -= 1;
            }
        } else if (gFieldPad->pressed & PAD_DOWN) {
            if (gDebugCamScriptLine < 11 || gDebugCamScriptTop >= gDebugCamScriptCount - 14) {
                gDebugCamScriptLine += 1;
                if (gDebugCamScriptLine >= 14) {
                    gDebugCamScriptLine = 13;
                }
            } else {
                gDebugCamScriptTop += 1;
            }
        } else if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugCamScriptPicked = gDebugCamScriptTop + gDebugCamScriptLine;
            gDebugCamScriptCommand = DebugCamScriptNthCommand(gDebugCamScriptPicked);
            CamScriptArgKinds(gDebugCamScriptCommand);
            if (gDebugCamScriptArgCount > 0) {
                editable = 0;
                for (i = 0; i < 8; i++) {
                    if ((u8)gScriptArgKinds[i] < 2) {
                        editable = 1;
                        break;
                    }
                }
                if (editable) {
                    gDebugCamScriptMarks[gDebugCamScriptTop + gDebugCamScriptLine] = 1;
                    gDebugCamScriptArg = 0;
                    gDebugCamScriptMode = 2;
                }
            }
        } else if (gFieldPad->pressed & PAD_LEFT) {
            gDebugCamScriptMode = 0;
        }
    }
    njPrintC((gDebugCamScriptLine + 9) | 0x40000, gDebugEditCursorMark);
}
