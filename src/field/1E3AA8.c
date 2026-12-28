#include "common.h"

extern void *occTable;

s32 OccGet(s32 arg0) {
    return *(s32 *)((u8 *)(occTable) + 4) + (arg0 * 0x78);
}
