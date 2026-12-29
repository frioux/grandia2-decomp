/* score 4805: the disc's code also works 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

char *strchr(const char *s1, s32 i) {
    const u8 *s = (const u8 *) s1;
    u8 c = i;
    const u8 *aligned;
    u64 mask;
    if (!(((u32) s) & 7)) {
        mask |= mask << 8;
        mask |= mask << 16;
        mask |= mask << 32;
        mask = c;
        aligned = (const u64 *) s;
        while ((!((((*aligned) - 0x0101010101010101ULL) & (~(*aligned))) & 0x8080808080808080ULL)) && (!(((((*aligned) ^ mask) - 0x0101010101010101ULL) & (~((*aligned) ^ mask))) & 0x8080808080808080ULL))) {
            aligned++;
        }
        s = (const u8 *) aligned;
    }
    while ((*s) && ((*s) != c)) {
        s++;
    }
    do {
    }
    while (0);
    if ((*s) == c) {
        return (char *) s;
    }
    return 0;
}
