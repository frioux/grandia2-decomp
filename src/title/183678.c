#include "common.h"

extern s32 D_0018C9B0;

s32 func_00183678(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(&D_0018C9B0) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(&D_0018C9B0) + 4) + (arg0 * 0x6C);
}
