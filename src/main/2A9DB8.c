/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 Deci2Call(s32, void *);
void sceDeci2ExLock(s32 arg0) {
    s32 buf[4];
    buf[0] = arg0;
    Deci2Call(-8, buf);
}
