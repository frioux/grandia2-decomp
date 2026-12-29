#include "common.h"

/* The length in words of a list of chunks, its end mark included. */
s32 ChunkVListSize(s32 *chunk) {
    s32 size = 0;
    s32 count;

    for (;;) {
        if ((*chunk & 0xFFFF) == 0xFF) {
            return size + 1;
        }
        count = *chunk >> 16;
        size += count + 1;
        chunk += count + 1;
    }
}
