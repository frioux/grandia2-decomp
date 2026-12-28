#include "field_heap.h"

/* records a block allocated elsewhere */
void FieldHeapRecord(void *block) {
    D_0023A440.entries[D_0023A440.count].block = block;
    D_0023A440.entries[D_0023A440.count].size = 0;
    D_0023A440.count++;
}

void FieldHeapFreeAll(void) {
    s32 i;
    s32 free;
    s32 largest;

    for (i = D_0023A440.count - 1; i >= 0; i--) {
        if (D_0023A440.entries[i].block != NULL) {
            (*(void (**)(void *)) 0x101798)(D_0023A440.entries[i].block);
            (*(void (**)(s32 *, s32 *)) 0x1017B8)(&free, &largest);
        }
        D_0023A440.entries[i].block = NULL;
        D_0023A440.entries[i].size = 0;
    }
}

/* Zeroes `size` bytes, rounded down to whole words. */
void FieldClearWords(s32 *dst, u32 size) {
    s32 *end = (s32 *) ((u8 *) dst + (size >> 2 << 2));

    while (dst < end) {
        *dst++ = 0;
    }
}
