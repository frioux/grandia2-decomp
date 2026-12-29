#include "common.h"

extern u16 gMenuPage;
extern void DebugSaveTotalsDraw(void);
extern void DebugItemCountsDraw(void);
extern void DebugMemberStatsDraw(void);

void DebugStatusEditDraw(void) {
    switch (gMenuPage) {
    case 0xFFFF:
        DebugSaveTotalsDraw();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        DebugItemCountsDraw();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        DebugMemberStatsDraw();
        break;
    }
}
