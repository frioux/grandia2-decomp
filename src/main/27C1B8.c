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
