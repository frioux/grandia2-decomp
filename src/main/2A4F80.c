/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A5DC0(s32, s32);
extern s32 sceTtyInit();
extern s32 D_003FA728;

s32 func_002A4F80(s32 arg0, s32 arg1, s32 arg2) {
    if (((u32) (arg0 - 1)) < 2U) {
        if (D_003FA728 == 0) {
            if (sceTtyInit() != 0) {
                D_003FA728 = 1;
                goto block_4;
            }
            goto block_5;
        }
        block_4:
        return func_002A5DC0(arg1, arg2);
    }
    block_5:
    return -1;
}
