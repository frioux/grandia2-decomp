#include "common.h"
#include "field_debug.h"

extern s16 D_00236C46;     /* editor mode */
extern s16 gDebugCamScriptCount;     /* commands in the script */
extern s16 gDebugCamScriptTop;     /* first command listed */
extern s16 D_00236C50;     /* line */
extern s16 D_00236C52;     /* command picked */
extern s16 D_00236C54;     /* argument shown */
extern s16 D_00236C56;     /* argument count */
extern s8 gScriptArgKinds[];    /* argument kinds */
extern u8 *D_00246720;     /* the command being edited */
extern u8 gDebugCamScriptMarks[];      /* lines changed */
extern char D_0023F390[];
extern u8 *DebugCamScriptNthCommand(s16);
extern void CamScriptArgKinds(u8 *);

/* moves through the command list and opens a command's arguments */
void CamScriptList(void) {
    s32 i;
    s32 editable;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            if (D_00236C50 >= 3 || gDebugCamScriptTop == 0) {
                D_00236C50 -= 1;
                if (D_00236C50 < 0) {
                    D_00236C50 = 0;
                }
            } else {
                gDebugCamScriptTop -= 1;
            }
        } else if (gFieldPad->pressed & 0x20) {
            if (D_00236C50 < 11 || gDebugCamScriptTop >= gDebugCamScriptCount - 14) {
                D_00236C50 += 1;
                if (D_00236C50 >= 14) {
                    D_00236C50 = 13;
                }
            } else {
                gDebugCamScriptTop += 1;
            }
        } else if (gFieldPad->pressed & 0x80) {
            D_00236C52 = gDebugCamScriptTop + D_00236C50;
            D_00246720 = DebugCamScriptNthCommand(D_00236C52);
            CamScriptArgKinds(D_00246720);
            if (D_00236C56 > 0) {
                editable = 0;
                for (i = 0; i < 8; i++) {
                    if ((u8)gScriptArgKinds[i] < 2) {
                        editable = 1;
                        break;
                    }
                }
                if (editable) {
                    gDebugCamScriptMarks[gDebugCamScriptTop + D_00236C50] = 1;
                    D_00236C54 = 0;
                    D_00236C46 = 2;
                }
            }
        } else if (gFieldPad->pressed & 0x40) {
            D_00236C46 = 0;
        }
    }
    njPrintC((D_00236C50 + 9) | 0x40000, D_0023F390);
}
