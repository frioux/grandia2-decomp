/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void (*sceCdCbfunc)(s32);
s32 sceCdSync(s32);

s32 sceCdCallback(s32 arg0) {
    s32 old;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    old = (s32)sceCdCbfunc;
    sceCdCbfunc = (void (*)(s32))arg0;
    return old;
}
