#include "common.h"
#include "field_debug.h"

extern char *gDebugErrorLines[];
extern void NoteLogClear(void);
extern void NoteLogGet(s32, char **);

/* the last 24 error messages, and a button to clear them */
void DebugErrorPage(void) {
    s32 i;

    njPrintC(0x20002, STR_0023CE48);
    njPrintC(0x20003, STR_0023CE58);
    if ((gFieldPad->held & PAD_Y) && (gFieldPad->pressed & PAD_B)) {
        NoteLogClear();
    }
    NoteLogGet(0x1E, gDebugErrorLines);
    for (i = 0; i < 24; i++) {
        if (gDebugErrorLines[i] != 0) {
            njPrint((i + 6) | 0x20000, STR_0023CE68, gDebugErrorLines[i]);
        }
    }
}
