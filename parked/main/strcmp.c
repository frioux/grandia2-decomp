/* score 5025: the disc's code also compares and copies 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"
#pragma nosched

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - 0x0101010101010101ULL) & ~(x) & 0x8080808080808080ULL)

s32 strcmp(const char *s1, const char *s2) {
    const u64 *a1;
    const u64 *a2;

    if (!(UNALIGNED(s1) | UNALIGNED(s2))) {
        a1 = (const u64 *)s1;
        a2 = (const u64 *)s2;
        while (*a1 == *a2) {
            if (DETECTNULL(*a1)) {
                return 0;
            }
            a1++;
            a2++;
        }
        s1 = (const char *)a1;
        s2 = (const char *)a2;
    }
    while (*s1 != '\0' && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *(const u8 *)s1 - *(const u8 *)s2;
}
