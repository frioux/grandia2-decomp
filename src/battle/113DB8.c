#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x44];
    u32 pressed;
} Pad00161808;
extern volatile u32 btlFlags;
extern Pad00161808 btlPads;
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern char dbgEtcMenuTitleText[];
extern char dbgEtcMenuLine1Text[];
extern char dbgEtcMenuLine2Text[];
extern void DebugItemDataPage(void);
extern void DebugMagicDataPage(void);
extern void DbgBtlPrintCursor(s32, s32);

void DebugEtcMenu(void) {
    switch (btlFlags & 0xFFF0) {
        case 0x1310:
            DebugItemDataPage();
            break;
        case 0x1320:
            DebugMagicDataPage();
            break;
        default:
            if (btlPads.pressed & 0x10) {
            if ((--btlDebugCursor) < 0) {
                btlDebugCursor = 1;
            }
        } else
            if (btlPads.pressed & 0x20) {
            if ((++btlDebugCursor) >= 2) {
                btlDebugCursor = 0;
            }
        }
            if (btlPads.pressed & 4) {
            switch (btlDebugCursor) {
                case 0:
                    btlDebugItem = 0;
                    btlDebugUnit = 0;
                    btlFlags |= 0x1310;
                    btlDebugCursor = 0;
                    break;
                case 1:
                    btlDebugItem = 0;
                    btlDebugUnit = 0;
                    btlFlags |= 0x1320;
                    btlDebugCursor = 0;
                    break;
            }
        }
            (*((void (**)(s32, const char *)) njPrintSlot))(0x10007, dbgEtcMenuTitleText);
            DbgBtlPrintCursor(1, btlDebugCursor + 9);
            (*((void (**)(s32, const char *)) njPrintSlot))(0x30009, dbgEtcMenuLine1Text);
            (*((void (**)(s32, const char *)) njPrintSlot))(0x3000A, dbgEtcMenuLine2Text);
            break;
    }
}
