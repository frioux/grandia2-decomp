#include "common.h"

extern s32 SignalSema(s32);
extern s32 WaitSema(s32);
extern s32 func_00279768(void *, void *);

s32 func_00279958(void *arg0, void *arg1) {
    s32 temp_a2;
    s32 var_s2;
    void *temp_v1;

    var_s2 = 0;
    WaitSema((*(s32 *)((u8 *)(arg0) + 0x40)));
    if ((*(s32 *)((u8 *)(arg0) + 0x58)) < (*(s32 *)((u8 *)(arg0) + 0x54))) {
        func_00279768(arg0, arg1);
        var_s2 = 1;
        temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x50));
        temp_v1 = ((*(s32 *)((u8 *)(arg0) + 0x5C)) * 0x18) + temp_a2;
        (*(s32 *)((u8 *)(temp_v1) + 0x10)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x10));
        (*(s64 *)((u8 *)(temp_v1) + 0)) = (s64) (*(s64 *)((u8 *)(arg1) + 0));
        (*(s32 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x5C)) * 0x18) + temp_a2)) + 0x14)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x14));
        (*(s64 *)((u8 *)(temp_v1) + 8)) = (s64) (*(s64 *)((u8 *)(arg1) + 8));
        (*(s32 *)((u8 *)(arg0) + 0x58)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x58)) + 1);
        (*(s32 *)((u8 *)(arg0) + 0x5C)) = (s32) ((s32) ((*(s32 *)((u8 *)(arg0) + 0x5C)) + 1) % (s32) (*(s32 *)((u8 *)(arg0) + 0x54)));
    }
    SignalSema((*(s32 *)((u8 *)(arg0) + 0x40)));
    return var_s2;
}
