#include "common.h"

extern s32 D_00237238;

s32 func_0019C2C0(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(&D_00237238) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(&D_00237238) + 4) + (arg0 * 0x6C);
}
