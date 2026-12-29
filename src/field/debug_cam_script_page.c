/*
 * The debug camera script page: listing a script's commands and editing their
 * arguments.
 */
#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s32 gDebugCamScriptKindValues[]; /* a number per kind of script */
extern s16 gDebugCamScriptNumber;   /* script */
extern s16 gDebugCamScriptMode;   /* editor mode: menu, command list, arguments */
extern s16 gDebugCamScriptCount;   /* commands in the script */
extern s16 gDebugCamScriptMenuLine;   /* menu line */
extern u8 *gDebugCamScript;   /* the script */
extern s32 gCamScrFlags;
extern s16 gDebugCamScriptTop;     /* first command listed */
extern s16 gDebugCamScriptLine;     /* line */
extern s16 gDebugCamScriptPicked;     /* command picked */
extern s16 gDebugCamScriptArg;     /* argument shown */
extern s16 gDebugCamScriptArgCount;     /* argument count */
extern s8 gScriptArgKinds[8]; /* argument kinds */
extern u8 *gDebugCamScriptCommand;     /* the command being edited */
extern s8 gDebugCamScriptMarks[200]; /* lines changed */
extern char gDebugEditCursorMark[];

extern void DebugCamScriptCountCommands(void);
extern void DebugCamScriptMarksClear(void);
extern s32 DebugCamScriptMarksAny(void);
extern s32 FieldGetState(void);
extern void CamScrStart(s32);
extern u8 *CamScrGet(s32);
extern s32 CamScrStateGet(void);
extern u8 *DebugCamScriptNthCommand(s16);
extern void CamScriptArgKinds(u8 *);
extern u8 *DebugCamScriptFormatCommand(char *, u8 *);
extern void CamScriptFormatArg(char *, s32, s32);

extern void CamScriptList(void);
extern void CamScriptEditArg(void);
extern void DebugCamScriptListDraw(void);
extern void DebugCamScriptArgsDraw(void);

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

/* prints 14 entries of a list from the first one shown */
void DebugCamScriptListDraw(void) {
    char line[80];
    u8 *entry;
    s32 i;

    if (gDebugCamScriptCount < 15) {
        gDebugCamScriptTop = 0;
    } else if (gDebugCamScriptCount - 14 < gDebugCamScriptTop) {
        gDebugCamScriptTop = 0;
    }
    entry = DebugCamScriptNthCommand(gDebugCamScriptTop);
    for (i = 0; i < 14 && entry != 0; i++) {
        s32 n = gDebugCamScriptTop + i;

        (*(void (**)(char *, const char *, ...))sprintfSlot)(line, STR_0023F398, n + 1);
        entry = DebugCamScriptFormatCommand(line + 4, entry);
        if (gDebugCamScriptMode == 2 && n == gDebugCamScriptPicked) {
            njPrintColor(0xFFC04040);
            njPrint((i + 9) | 0x10000, line);
            njPrintColor(0xFFC0C0C0);
        } else if (gDebugCamScriptMarks[n] != 0) {
            njPrintColor(0xFFC08080);
            njPrint((i + 9) | 0x10000, line);
            njPrintColor(0xFFC0C0C0);
        } else {
            njPrint((i + 9) | 0x10000, line);
        }
    }
}

/* lists the values being edited, one a line */
void DebugCamScriptArgsDraw(void) {
    char line[64];
    char value[16];
    s32 *values = gDebugCamScriptCommand;
    s32 i;

    for (i = 0; i < gDebugCamScriptArgCount; i++) {
        (*(void (**)(char *, const char *, ...))sprintfSlot)(line, STR_0023F3A0, i + 1);
        CamScriptFormatArg(value, values[i + 1], gScriptArgKinds[i]);
        (*(void (**)(char *, char *))strcatSlot)(line, value);
        njPrint((i + 0x18) | 0x30000, line);
    }
}
