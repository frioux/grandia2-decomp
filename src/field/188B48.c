#include "common.h"

extern u16 gMenuPage;
extern void DebugSaveTotalsInput(void);
extern void DebugItemCountsInput(void);
extern void DebugMemberStatsInput(void);

void DebugStatusEditInput(void) {
    switch (gMenuPage) {
    case 0xFFFF:
        DebugSaveTotalsInput();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        DebugItemCountsInput();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        DebugMemberStatsInput();
        break;
    }
}

extern u16 gMenuPage;

s32 DebugStatusEditPageCheck(void) {
    s32 last = 0x130;
    u16 key = gMenuPage;

    if (key != 0xFFFF && key != 0x100 && key != 0x110 && key != 0x120 && key != last) {
        return 0x1000;
    }
}
