#include "common.h"

extern s32 D_002E6AFC;
extern s32 D_40DAD0;

void func_0025F280(void) {
}

void func_0025F288(void) {
}

void func_0025F290(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0x3FF;
    var_v0 = &D_40DAD0;
    do {
        *(s32 *)((u8 *)(var_v0) + 0) = 0;
        var_v1 -= 1;
        *(s32 *)((u8 *)(var_v0) + 4) = 0;
        var_v0 += 2;
    } while (var_v1 >= 0);
    D_002E6AFC = 0;
}
