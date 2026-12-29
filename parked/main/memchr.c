/* score 2725: the disc's code also compares and copies 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

#pragma nosched

void *memchr(const void *src_void, s32 c, u32 length) {
    const u8 *src = src_void;
    u8 d = c;
    while ((((u32) src) & 7) && length) {
        if ((*src) == d) {
            return (void *) src;
        }
        src++;
        length--;
    }
    if (length >= 0x10) {
        const u64 *asrc = (const u64 *) src;
        u64 mask = d;
        mask |= mask << 0x10;
        mask |= mask << 16;
        mask |= mask << 32;
        if (length >= 0x10)
            do {
            if (((((*asrc) ^ mask) - 0x0101010101010101ULL) & (~((*asrc) ^ mask))) & 0x8080808080808080ULL) {
                break;
            }
            asrc++;
            length -= 0x10;
        }
        while (length >= 0x10);
        src = (const u8 *) asrc;
    }
    while (length--) {
        if ((*src) == d) {
            return (void *) src;
        }
        src++;
    }
    return 0;
}
