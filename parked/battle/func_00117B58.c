/* Parked: score 230. */
#include "common.h"

s32 ChunkPListSize(u8 *p) {
    s32 size = 0;
    s16 code;
    s32 count;
    if (1)
        do {
        code = *p;
        if (code < 8) {
            size++;
            p += 0x1;
        } else
            if (code < 16) {
            size += 0x4;
            p += 0x2;
        } else
            if (code == 0xFF) {
            break;
        } else {
            p += 2;
            size += 2;
            do {
            }
            while (0);
            count = *((s16 *) p);
            size += count;
            p += (count * 2) + 2;
        }
    }
    while (1);
    return size + 1;
}
