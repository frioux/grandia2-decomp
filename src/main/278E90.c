#include "common.h"

extern s32 SignalSema(s32);
extern s32 WaitSema(s32);

void func_00278E90(void *arg0, s32 arg1) {
    WaitSema((*(s32 *)((u8 *)(arg0) + 0x40)));
    (*(s32 *)((u8 *)(arg0) + 0x14)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x14)) + arg1);
    (*(s64 *)((u8 *)(arg0) + 0x48)) = (s64) (arg1 + (*(s64 *)((u8 *)(arg0) + 0x48)));
    SignalSema((*(s32 *)((u8 *)(arg0) + 0x40)));
}
