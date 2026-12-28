#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s16 D_00236C46;
extern s16 D_00236C4C; /* entries */
extern s16 D_00236C4E; /* first one shown */
extern s16 D_00236C52; /* the one picked */
extern s8 D_00246650[];
extern s32 func_0018D9D8(s32);
extern s32 func_0018DA98(char *, s32);

/* prints 14 entries of a list from the first one shown */
void func_0018D748(void) {
    char line[80];
    s32 entry;
    s32 i;

    if (D_00236C4C < 15) {
        D_00236C4E = 0;
    } else if (D_00236C4C - 14 < D_00236C4E) {
        D_00236C4E = 0;
    }
    entry = func_0018D9D8(D_00236C4E);
    for (i = 0; i < 14 && entry != 0; i++) {
        s32 n = D_00236C4E + i;

        (*(void (**)(char *, const char *, ...))sprintfSlot)(line, STR_0023F398, n + 1);
        entry = func_0018DA98(line + 4, entry);
        if (D_00236C46 == 2 && n == D_00236C52) {
            njPrintColor(0xFFC04040);
            njPrint((i + 9) | 0x10000, line);
            njPrintColor(0xFFC0C0C0);
        } else if (D_00246650[n] != 0) {
            njPrintColor(0xFFC08080);
            njPrint((i + 9) | 0x10000, line);
            njPrintColor(0xFFC0C0C0);
        } else {
            njPrint((i + 9) | 0x10000, line);
        }
    }
}

extern s16 D_00236C56;
extern s32 *D_00246720;
extern s8 gScriptArgKinds[];
extern void CamScriptFormatArg(char *, s32, s32);

/* lists the values being edited, one a line */
void func_0018D8E0(void) {
    char line[64];
    char value[16];
    s32 *values = D_00246720;
    s32 i;

    for (i = 0; i < D_00236C56; i++) {
        (*(void (**)(char *, const char *, ...))sprintfSlot)(line, STR_0023F3A0, i + 1);
        CamScriptFormatArg(value, values[i + 1], gScriptArgKinds[i]);
        (*(void (**)(char *, char *))func_0029C1D0Slot)(line, value);
        njPrint((i + 0x18) | 0x30000, line);
    }
}
