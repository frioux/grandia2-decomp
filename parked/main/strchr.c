/* score 5495: the disc's code also works 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - 0x0101010101010101ULL) & ~(x) & 0x8080808080808080ULL)

char *strchr(const char *s1, s32 i) {
    const u8 *s = (const u8 *)s1;
    u8 c = i;
    const u64 *aligned;
    u64 mask;

    if (!UNALIGNED(s)) {
        mask = c;
        mask |= mask << 8;
        mask |= mask << 16;
        mask |= mask << 32;
        aligned = (const u64 *)s;
        while (!DETECTNULL(*aligned) && !DETECTNULL(*aligned ^ mask)) {
            aligned++;
        }
        s = (const u8 *)aligned;
    }
    while (*s && *s != c) {
        s++;
    }
    if (*s == c) {
        return (char *)s;
    }
    return 0;
}
