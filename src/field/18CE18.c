#include "common.h"
#include "field_debug.h"

extern s32 gDebugCamScriptKindValues[]; /* a number per kind of script */
extern s16 gDebugCamScriptNumber;   /* script */
extern s16 gDebugCamScriptMode;   /* editor mode: menu, command list, arguments */
extern s16 gDebugCamScriptCount;   /* commands in the script */
extern s16 gDebugCamScriptMenuLine;   /* menu line */
extern u8 *gDebugCamScript;   /* the script */
extern s32 gCamScrFlags;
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
extern s32 CamScrStateGet(void);

/* "CameraScript": plays and edits the camera scripts */
void DebugCameraScriptPage(void) {
    s32 kind;

    gDebugCamScript = CamScrGet(gDebugCamScriptNumber);
    DebugCamScriptCountCommands();
    njPrint(0xA0002, STR_0023F320);
    if (FieldGetState() != 2) {
        gDebugCamScriptNumber = 0;
        gDebugCamScriptMode = 0;
        DebugCamScriptMarksClear();
        return;
    }
    njPrint(0x30004, STR_0023F330, gDebugCamScriptNumber);
    if (gDebugCamScript == NULL) {
        if (gDebugCamScriptNumber > 0) {
            gDebugCamScriptNumber -= 1;
        }
        return;
    }
    kind = CamScrStateGet();
    njPrint(0xC0004, STR_0023F340, gDebugCamScriptCount);
    njPrint(0x180004, STR_0023F350, gDebugCamScriptKindValues[kind]);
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
    switch (gDebugCamScriptMode) {
    case 0:
        if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugCamScriptMenuLine -= 1;
                if (gDebugCamScriptMenuLine < 5 && (DebugCamScriptMarksAny() != 0 || kind == 2)) {
                    if (DebugCamScriptMarksAny() != 0) {
                        gDebugCamScriptMenuLine = 7;
                    } else {
                        gDebugCamScriptMenuLine = 6;
                    }
                } else if (gDebugCamScriptMenuLine < 4) {
                    if (DebugCamScriptMarksAny() != 0) {
                        gDebugCamScriptMenuLine = 7;
                    } else {
                        gDebugCamScriptMenuLine = 6;
                    }
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugCamScriptMenuLine += 1;
                if (gDebugCamScriptMenuLine >= 7 && DebugCamScriptMarksAny() == 0) {
                    if (kind == 2) {
                        gDebugCamScriptMenuLine = 5;
                    } else {
                        gDebugCamScriptMenuLine = 4;
                    }
                } else if (gDebugCamScriptMenuLine >= 8) {
                    if (kind == 2) {
                        gDebugCamScriptMenuLine = 5;
                    } else {
                        gDebugCamScriptMenuLine = 4;
                    }
                }
            }
            switch (gDebugCamScriptMenuLine) {
            case 4:
                if (gFieldPad->pressed & PAD_LEFT) {
                    gDebugCamScriptNumber -= 1;
                    if (gDebugCamScriptNumber < 0) {
                        gDebugCamScriptNumber = 0;
                    }
                }
                if ((gFieldPad->pressed & PAD_RIGHT) && CamScrGet(gDebugCamScriptNumber + 1) != NULL) {
                    gDebugCamScriptNumber += 1;
                }
                break;
            case 5:
                if ((gFieldPad->pressed & PAD_RIGHT) || (gFieldPad->held & PAD_B)) {
                    if (kind == 2) {
                        gCamScrFlags |= 1;
                    } else {
                        gCamScrFlags |= 2;
                        CamScrStart(gDebugCamScriptNumber);
                    }
                }
                break;
            case 6:
                if ((gFieldPad->pressed & PAD_RIGHT) || (gFieldPad->held & PAD_B)) {
                    gDebugCamScriptMode = 1;
                }
                break;
            case 7:
                if (gFieldPad->held & PAD_B) {
                    DebugCamScriptMarksClear();
                    if (kind == 2) {
                        gDebugCamScriptMenuLine = 5;
                    } else {
                        gDebugCamScriptMenuLine = 4;
                    }
                }
                break;
            }
        }
        njPrintC(gDebugCamScriptMenuLine | 0x20000, STR_0023F390);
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
