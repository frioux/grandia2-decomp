/* Parked: score 280. */
#include "common.h"

s32 ChunkVListSize(s32 *p) {
    s32 *q = p;
    s32 size = 0;
    s32 word;
    s32 count;

    do {
        word = *q;
        if ((word & 0xFFFF) == 0xFF) {
            break;
        }
        count = word >> 16;
        size++;
        size += count;
        q = (s32 *)((u8 *)q + (count * 4 + 4));
    } while (1);
    return size + 1;
}
