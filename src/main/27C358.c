/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_003F89A8;

s32 func_0027C358(s32 value) {
    s32 old = D_003F89A8;

    D_003F89A8 = value;
    return old;
}
