#include "common.h"

extern void *D_00238EF8;

s32 func_001E1B18(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(D_00238EF8) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(D_00238EF8) + 4) + (arg0 * 0x70);
}
