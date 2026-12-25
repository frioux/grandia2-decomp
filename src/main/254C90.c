#include "common.h"

extern s32 D_002E6528;
extern void *D_002E6AE0;

s32 func_00254C90(void) {
    s32 temp_v0;

    temp_v0 = D_002E6528 + 1;
    D_002E6528 = temp_v0;
    if (temp_v0 >= 2) {
        D_002E6528 = 0;
    }
    return D_002E6528;
}

s32 func_00254CB8(void) {
    return *(s32 *)((u8 *)(D_002E6AE0) + 0x10) + 0x1A;
}
