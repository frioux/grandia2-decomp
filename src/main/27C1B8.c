#include "common.h"

extern void iopCommand(s32, s32, s32, s32);

s32 audioDecDelete(void) {
    return 0x1;
}

s32 audioDecIsPreset(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x50) >= *(s32 *)((u8 *)(arg0) + 0x48);
}

s32 audioDecStart(s32 *arg0) {
    iopCommand(0x218, 1, 0, 0);
    *arg0 = 2;
    return 0;
}

void _sceDmaBzero(s8 *arg0, s32 arg1) {
    s32 var_v0;
    s8 *var_a0;

    var_a0 = arg0;
    var_v0 = arg1 - 1;
    if (arg1 != 0) {
        do {
            *var_a0 = 0;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}
