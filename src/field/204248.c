#include "common.h"

extern void *D_002395B0;

s32 func_00204248(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(D_002395B0) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(D_002395B0) + 4) + (arg0 * 0x2C);
}
