#include "common.h"

extern s32 D_002395B4;

s32 McProgressCallback(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_t0;
    temp_t0 = D_002395B4 + (arg0 * 0x5C);
    *((s32 *) (((u8 *) temp_t0) + 8)) = (s32) ((arg3 >= arg2) ? (arg2) : (arg3));
    *((s32 *) (((u8 *) temp_t0) + 0xC)) = arg3;
    *((s32 *) (((u8 *) temp_t0) + 0x10)) = arg1;
    return 0;
}

void func_002049A0(s32 arg0) {
    (*(void (**)(s32, s32, s32, s32, s32)) 0x100234)(arg0, 0, 0, 0, 0);
}
