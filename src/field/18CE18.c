#include "common.h"
#include "field_debug.h"

extern s32 D_00236C30[]; /* a number per kind of script */
extern s16 D_00236C44;   /* script */
extern s16 D_00236C46;   /* editor mode: menu, command list, arguments */
extern s16 gDebugCamScriptCount;   /* commands in the script */
extern s16 D_00236C58;   /* menu line */
extern u8 *gDebugCamScript;   /* the script */
extern s32 D_0023AE68;
extern void CamScriptList(void);
extern void CamScriptEditArg(void);
extern void DebugCamScriptListDraw(void);
extern void DebugCamScriptArgsDraw(void);
extern void DebugCamScriptCountCommands(void);
extern void DebugCamScriptMarksClear(void);
extern s32 DebugCamScriptMarksAny(void);
extern s32 FieldGetState(void);
extern void CamScrStart(s32);
extern u8 *CamScrGet(s32);
extern s32 func_00213F20(void);

/* "CameraScript": plays and edits the camera scripts */
void DebugCameraScriptPage(void) {
    s32 kind;

    gDebugCamScript = CamScrGet(D_00236C44);
    DebugCamScriptCountCommands();
    njPrint(0xA0002, STR_0023F320);
    if (FieldGetState() != 2) {
        D_00236C44 = 0;
        D_00236C46 = 0;
        DebugCamScriptMarksClear();
        return;
    }
    njPrint(0x30004, STR_0023F330, D_00236C44);
    if (gDebugCamScript == NULL) {
        if (D_00236C44 > 0) {
            D_00236C44 -= 1;
        }
        return;
    }
    kind = func_00213F20();
    njPrint(0xC0004, STR_0023F340, gDebugCamScriptCount);
    njPrint(0x180004, STR_0023F350, D_00236C30[kind]);
    if (kind == 0 || kind == 3) {
        njPrint(0x30005, STR_0023F360);
    } else {
        njPrint(0x30005, STR_0023F368);
    }
    njPrint(0x30006, STR_0023F370);
    njPrint(0x30007, STR_0023F378);
    if (DebugCamScriptMarksAny() != 0 || kind == 2) {
        njPrintC(0x20004, STR_0023F388);
    }
    if (DebugCamScriptMarksAny() == 0) {
        njPrintC(0x20007, STR_0023F388);
    }
    switch (D_00236C46) {
    case 0:
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x10) {
                D_00236C58 -= 1;
                if (D_00236C58 < 5 && (DebugCamScriptMarksAny() != 0 || kind == 2)) {
                    if (DebugCamScriptMarksAny() != 0) {
                        D_00236C58 = 7;
                    } else {
                        D_00236C58 = 6;
                    }
                } else if (D_00236C58 < 4) {
                    if (DebugCamScriptMarksAny() != 0) {
                        D_00236C58 = 7;
                    } else {
                        D_00236C58 = 6;
                    }
                }
            } else if (gFieldPad->pressed & 0x20) {
                D_00236C58 += 1;
                if (D_00236C58 >= 7 && DebugCamScriptMarksAny() == 0) {
                    if (kind == 2) {
                        D_00236C58 = 5;
                    } else {
                        D_00236C58 = 4;
                    }
                } else if (D_00236C58 >= 8) {
                    if (kind == 2) {
                        D_00236C58 = 5;
                    } else {
                        D_00236C58 = 4;
                    }
                }
            }
            switch (D_00236C58) {
            case 4:
                if (gFieldPad->pressed & 0x40) {
                    D_00236C44 -= 1;
                    if (D_00236C44 < 0) {
                        D_00236C44 = 0;
                    }
                }
                if ((gFieldPad->pressed & 0x80) && CamScrGet(D_00236C44 + 1) != NULL) {
                    D_00236C44 += 1;
                }
                break;
            case 5:
                if ((gFieldPad->pressed & 0x80) || (gFieldPad->held & 2)) {
                    if (kind == 2) {
                        D_0023AE68 |= 1;
                    } else {
                        D_0023AE68 |= 2;
                        CamScrStart(D_00236C44);
                    }
                }
                break;
            case 6:
                if ((gFieldPad->pressed & 0x80) || (gFieldPad->held & 2)) {
                    D_00236C46 = 1;
                }
                break;
            case 7:
                if (gFieldPad->held & 2) {
                    DebugCamScriptMarksClear();
                    if (kind == 2) {
                        D_00236C58 = 5;
                    } else {
                        D_00236C58 = 4;
                    }
                }
                break;
            }
        }
        njPrintC(D_00236C58 | 0x20000, STR_0023F390);
        break;
    case 1:
        CamScriptList();
        return DebugCamScriptListDraw();
    case 2:
        CamScriptEditArg();
        DebugCamScriptListDraw();
        return DebugCamScriptArgsDraw();
    }
    return; /* without it the case above falls to the end and loses its tail call */
}
