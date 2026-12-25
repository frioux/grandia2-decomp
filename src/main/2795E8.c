#include "common.h"

extern void SignalSema(s32);
extern void WaitSema(s32);

s32 func_002795E8(void *arg0) {
    s32 temp_s1;

    WaitSema(*(s32 *)((u8 *)(arg0) + 0x40));
    temp_s1 = *(s32 *)((u8 *)(arg0) + 0x44);
    SignalSema(*(s32 *)((u8 *)(arg0) + 0x40));
    return temp_s1;
}

s32 func_00279628(void *arg0) {
    s32 temp_s1;

    WaitSema(*(s32 *)((u8 *)(arg0) + 0x40));
    temp_s1 = (*(s32 *)((u8 *)(arg0) + 0x10) << 0xB) + *(s32 *)((u8 *)(arg0) + 0x14);
    SignalSema(*(s32 *)((u8 *)(arg0) + 0x40));
    return temp_s1;
}
