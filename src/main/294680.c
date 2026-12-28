/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_003F9F8C)(s32);
s32 func_00295DA8(s32);

s32 func_00294680(s32 arg0) {
    s32 old;

    if (func_00295DA8(1) != 0) {
        return 0;
    }
    old = (s32)D_003F9F8C;
    D_003F9F8C = (void (*)(s32))arg0;
    return old;
}
