/*
 * The test mode page of the debug menu, and the kept files and cache it
 * prints.
 */
#include "common.h"
#include "field_debug.h"

extern s32 gDebugTestModeCursor;
extern s32 gDebugTestModeFormat;
extern s32 gFieldObjKeptFile;
extern s32 gFieldObjKeptFileSize;
extern s32 gFieldTenantKeptFile;
extern s32 gFieldTenantKeptFileSize;
extern s32 gFieldCache;

extern void GphWipeStart(s32, s32, s32);

extern void DebugTestModePrint();

void DebugTestModePage(void) {
    DebugPrintf(0x10002, (char *)&gDebugTestModeFormat, gDebugTestModeCursor);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_TRIGGER_R) {
            if (++gDebugTestModeCursor >= 4) {
                gDebugTestModeCursor = 0;
            }
        }
    }
    if (gDebugTestModeCursor == 0) {
        DebugTestModePrint();
    }
}

void DebugTestModePrint(void) {
    DebugPrintf(0x20014, STR_0023BD10, gFieldObjKeptFile);
    DebugPrintf(0x190014, STR_0023BD20, gFieldObjKeptFileSize);
    DebugPrintf(0x20015, STR_0023BD30, gFieldTenantKeptFile);
    DebugPrintf(0x190015, STR_0023BD40, gFieldTenantKeptFileSize);
    DebugPrintf(0x20016, STR_0023BD50, gFieldCache);
    if ((gFieldPad->held & PAD_X) && (gFieldPad->pressed & PAD_B)) {
        GphWipeStart(5, 0, 0);
    }
}
