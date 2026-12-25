#include "common.h"

extern s32 func_002A5F10(s32, s32);
extern s32 func_002A5FE0();
extern s32 D_003FA728;

s32 func_002A5000(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 == 0) {
        if (D_003FA728 == 0) {
            if (func_002A5FE0() != 0) {
                D_003FA728 = 1;
                goto block_4;
            }
            goto block_5;
        }
        block_4:
        return func_002A5F10(arg1, arg2);
    }
    block_5:
    return -1;
}
