/* score 5395: the disc's code also compares and copies 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - 0x0101010101010101ULL) & ~(x) & 0x8080808080808080ULL)

char *strncpy(char *dst0, const char *src0, u32 count) {
    char *dst = dst0;
    const char *src = src0;
    u64 *aligned_dst;
    const u64 *aligned_src;

    if (!(UNALIGNED(src) | UNALIGNED(dst)) && count >= 8) {
        aligned_dst = (u64 *)dst;
        aligned_src = (const u64 *)src;
        while (count >= 8 && !DETECTNULL(*aligned_src)) {
            count -= 8;
            *aligned_dst++ = *aligned_src++;
        }
        dst = (char *)aligned_dst;
        src = (const char *)aligned_src;
    }
    while (count > 0) {
        --count;
        if ((*dst++ = *src++) == '\0') {
            break;
        }
    }
    while (count-- > 0) {
        *dst++ = '\0';
    }
    return dst0;
}
