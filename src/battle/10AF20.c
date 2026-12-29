#include "common.h"
#include "slots.h"

void BtlSortListAlloc(void *arg0, s32 arg1) {
    s32 temp_v0;

    (*(s32 *)((u8 *)(arg0) + 0)) = memAlloc(arg1 * 8);
    temp_v0 = memAlloc(arg1 * 4);
    (*(s32 *)((u8 *)(arg0) + 0xC)) = arg1;
    (*(s32 *)((u8 *)(arg0) + 4)) = temp_v0;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0;
}
