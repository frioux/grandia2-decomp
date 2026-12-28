/* score 3765: the disc's code also works 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"
#pragma nosched

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - 0x0101010101010101ULL) & ~(x) & 0x8080808080808080ULL)

char *strncat(char *s1, const char *s2, u32 n) {
    char *s = s1;
    const u64 *aligned;

    if (!UNALIGNED(s1)) {
        aligned = (const u64 *)s1;
        while (!DETECTNULL(*aligned)) {
            aligned++;
        }
        s1 = (char *)aligned;
    }
    while (*s1) {
        s1++;
    }
    while (n-- != 0 && (*s1++ = *s2++)) {
        if (n == 0) {
            *s1 = '\0';
        }
    }
    return s;
}
