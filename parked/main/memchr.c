/* score 4290: the disc's code also compares and copies 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"
#pragma nosched

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - 0x0101010101010101ULL) & ~(x) & 0x8080808080808080ULL)

void *memchr(const void *src_void, s32 c, u32 length) {
    const u8 *src = src_void;
    u8 d = c;

    while (((u32)src & 7) && length) {
        if (*src == d) {
            return (void *)src;
        }
        src++;
        length--;
    }
    if (length >= 8) {
        const u64 *asrc = (const u64 *)src;
        u64 mask = d;

        mask |= mask << 8;
        mask |= mask << 16;
        mask |= mask << 32;
        while (length >= 8) {
            if (DETECTNULL(*asrc ^ mask)) {
                break;
            }
            asrc++;
            length -= 8;
        }
        src = (const u8 *)asrc;
    }
    while (length--) {
        if (*src == d) {
            return (void *)src;
        }
        src++;
    }
    return 0;
}
