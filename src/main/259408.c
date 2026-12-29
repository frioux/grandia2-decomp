#include "common.h"

extern void thTexSetFormat(s32, s32, u16, u16);

void sysPerfStatsGet(void) {
}

s32 thTexSlotSetFormat(s32 arg0, void *arg1) {
    thTexSetFormat(arg0 + 0x18, *(s32 *)((u8 *)(arg1) + 0), *(u16 *)((u8 *)(arg1) + 4), *(u16 *)((u8 *)(arg1) + 6));
    return 1;
}
