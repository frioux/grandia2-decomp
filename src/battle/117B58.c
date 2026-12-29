#include "common.h"

/* The length in halfwords of a list of chunks, its end mark included. */
s32 ChunkPListSize(s16 *chunk) {
    s32 size = 0;
    s32 type;
    s32 count;

    for (;;) {
        type = *(u8 *)chunk;
        if (type < 8) {
            chunk++;
            size++;
        } else if (type < 16) {
            chunk += 2;
            size += 2;
        } else if (type == 0xFF) {
            return size + 1;
        } else {
            chunk++;
            size++;
            count = *chunk;
            size += count + 1;
            chunk += count + 1;
        }
    }
}
