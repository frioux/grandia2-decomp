#include "common.h"

extern void *D_0016E958[32];

s32 func_0012C2A0(void) {
    s32 i;
    s32 *p;

    i = 0;
    p = D_0016E958;
    if (*p != 0) {
        do {
            i++;
            p++;
        } while (i < 32 && *p != 0);
    }
    return i;
}
