/* score 5780: the disc's code also works 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - 0x0101010101010101ULL) & ~(x) & 0x8080808080808080ULL)

s32 strncmp(const char *s1, const char *s2, u32 n) {
    const u64 *a1;
    const u64 *a2;

    if (n == 0) {
        return 0;
    }
    if (!(UNALIGNED(s1) | UNALIGNED(s2))) {
        a1 = (const u64 *)s1;
        a2 = (const u64 *)s2;
        while (n >= 8 && *a1 == *a2) {
            n -= 8;
            if (n == 0 || DETECTNULL(*a1)) {
                return 0;
            }
            a1++;
            a2++;
        }
        s1 = (const char *)a1;
        s2 = (const char *)a2;
    }
    while (n-- != 0 && *s1 == *s2) {
        if (n == 0 || *s1 == '\0') {
            return 0;
        }
        s1++;
        s2++;
    }
    return *(const u8 *)s1 - *(const u8 *)s2;
}
