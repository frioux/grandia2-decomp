#include "common.h"

extern s32 D_0017FBC0;

s32 func_0017BB28(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(&D_0017FBC0) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(&D_0017FBC0) + 4) + (arg0 * 0x6C);
}
