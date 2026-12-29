#include "field_heap.h"
#include "slots.h"

/* records a block allocated elsewhere */
void FieldHeapRecord(void *block) {
    gFieldHeapList.entries[gFieldHeapList.count].block = block;
    gFieldHeapList.entries[gFieldHeapList.count].size = 0;
    gFieldHeapList.count++;
}

void FieldHeapFreeAll(void) {
    s32 i;
    s32 free;
    s32 largest;

    for (i = gFieldHeapList.count - 1; i >= 0; i--) {
        if (gFieldHeapList.entries[i].block != NULL) {
            memFree(gFieldHeapList.entries[i].block);
            syMallocStat(&free, &largest);
        }
        gFieldHeapList.entries[i].block = NULL;
        gFieldHeapList.entries[i].size = 0;
    }
}

/* Zeroes `size` bytes, rounded down to whole words. */
void FieldClearWords(s32 *dst, u32 size) {
    s32 *end = (s32 *) ((u8 *) dst + (size >> 2 << 2));

    while (dst < end) {
        *dst++ = 0;
    }
}
