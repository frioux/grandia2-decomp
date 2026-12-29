#include "common.h"

extern void *occTable;

s16 OccGetState(s16 arg0) {
    if (arg0 < *(s32 *)((u8 *)(occTable) + 0)) {
        return *(s16 *)((u8 *)(((arg0 * 0x78) + *(s32 *)((u8 *)(occTable) + 4))) + 2);
    }
    return -1;
}
