#include "common.h"

extern s32 sysCheckCardSpace(s32);
typedef struct  {
    s32 a;
    s32 b;
} S;
extern S sysCardSlotState;
extern s32 sysCardSlotStateChanged;

s32 sysCardEventCallback(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 1) {
        if (arg2 == 0xFFFFFF03) {
            *((s32 *) ((arg0 * 4) + ((u8 *) (&sysCardSlotState)))) = 8;
        } else {
            *((s32 *) ((arg0 * 4) + ((u8 *) (&sysCardSlotState)))) = sysCheckCardSpace(arg0);
        }
        sysCardSlotStateChanged = 1;
    }
    if (arg1 == 2) {
        sysCardSlotStateChanged = 1;
        *((s32 *) ((arg0 * 4) + ((u8 *) (&sysCardSlotState)))) = 0;
    }
    return 0;
}

s32 sysCardCheckResult(void) {
    if ((sysCardSlotState.a != 8) && (sysCardSlotState.b != 8)) {
        if ((sysCardSlotState.a == 0) && (sysCardSlotState.b == 0)) {
            return 0;
        }
        if (sysCardSlotState.a == 1) {
            if (sysCardSlotState.b == 2) {
                return 3;
            }
            goto one;
        }
        if (sysCardSlotState.b == 2) {
            return 2;
        }
        goto eight;
    one:
        return 1;
    }
eight:
    return 8;
}
