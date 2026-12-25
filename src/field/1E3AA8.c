#include "common.h"

extern void *D_00238F68;

s32 func_001E3AA8(s32 arg0) {
    return *(s32 *)((u8 *)(D_00238F68) + 4) + (arg0 * 0x78);
}
