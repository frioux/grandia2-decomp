#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s16 gDebugCamScriptMode;
extern s16 gDebugCamScriptCount; /* entries */
extern s16 gDebugCamScriptTop; /* first one shown */
extern s16 gDebugCamScriptPicked; /* the one picked */
extern s8 gDebugCamScriptMarks[];
extern s32 DebugCamScriptNthCommand(s32);
extern s32 DebugCamScriptFormatCommand(char *, s32);

/* prints 14 entries of a list from the first one shown */
void DebugCamScriptListDraw(void) {
    char line[80];
    s32 entry;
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

extern s16 gDebugCamScriptArgCount;
extern s32 *gDebugCamScriptCommand;
extern s8 gScriptArgKinds[];
extern void CamScriptFormatArg(char *, s32, s32);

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
