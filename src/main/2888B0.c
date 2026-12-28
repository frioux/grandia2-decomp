#include "common.h"

extern s32 D_003F8D6C;

s32 func_00288788(void);
s32 func_002888F0(s32, s32, s32);
s32 func_002888B0(s32 arg0, s32 arg1, s32 arg2) {
    if (D_003F8D6C != 3) {
        return func_002888F0(arg0, arg1, arg2);
    }
    return func_00288788();
}
