/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002AB880(s32 *, s32 *, s32);
extern s32 D_003FA724;
extern s32 *D_003FA74C;
extern s32 D_114C6B8;
extern void memset(s32 *, s32, s32);
extern s32 D_003FA744;

s32 func_002A8370(void) {
    s32 var_s0;

    var_s0 = 0;
    if (func_002AB880(&D_114C6B8, &D_003FA724, 4) != 0) {
        var_s0 = func_002AB880(&D_114C6B8, D_003FA74C, 4) != 0;
    }
    return var_s0;
}

s32 func_002A83D8(void) {
    D_003FA744 = 0;
    memset(&D_114C6B8, 0, 4);
    return 0;
}
