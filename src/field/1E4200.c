#include "common.h"

extern void *D_00238F68;

s16 OccGetState(s16 arg0) {
    if (arg0 < *(s32 *)((u8 *)(D_00238F68) + 0)) {
        return *(s16 *)((u8 *)(((arg0 * 0x78) + *(s32 *)((u8 *)(D_00238F68) + 4))) + 2);
    }
    return -1;
}
