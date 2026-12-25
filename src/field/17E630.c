#include "common.h"
#include "field_debug.h"

extern char *D_00245938[];
extern void func_002077C8(void);
extern void func_002078E0(s32, char **);

/* the last 24 error messages, and a button to clear them */
void DebugErrorPage(void) {
    s32 i;

    DebugPuts(0x20002, STR_0023CE48);
    DebugPuts(0x20003, STR_0023CE58);
    if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 2)) {
        func_002077C8();
    }
    func_002078E0(0x1E, D_00245938);
    for (i = 0; i < 24; i++) {
        if (D_00245938[i] != 0) {
            DebugPrintf((i + 6) | 0x20000, STR_0023CE68, D_00245938[i]);
        }
    }
}
