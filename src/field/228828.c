#include "common.h"

extern void *D_0023B2C4;

s32 func_00228828(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(D_0023B2C4) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(D_0023B2C4) + 4) + (arg0 * 0x30);
}
