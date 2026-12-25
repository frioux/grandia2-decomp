#include "common.h"
#pragma nosched

extern s32 D_0016E958[];

s32 func_0012C2A0(void) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (D_0016E958[i] == 0) {
            break;
        }
    }
    return i;
}
