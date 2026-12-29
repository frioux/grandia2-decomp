/* score 5200: the disc's code also works 16 bytes at a time with MMI instructions. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

s32 strncmp(const char *s1, const char *s2, s32 n) {
    const u64 *a1;
    const u64 *a2;
    s32 temp_new;
    if (n == 0) {
        return 0;
    }
    temp_new = (*a1) - 0x0101010101010101ULL;
    if (!((((s16) s1) & 7) | (((u32) s2) & 7))) {
        a1 = (const u64 *) s1;
        a2 = (const u64 *) s2;
        while ((n >= 8) && ((*a1) == (*a2))) {
            n -= 8;
            if ((n == 0) || (((~(*a1)) & temp_new) & 0x8080808080808080ULL)) {
                return 0;
            }
            a1++;
            do {
                a2++;
            }
            while (0);
        }
        s1 = (const char *) a1;
        s2 = (const char *) a2;
    }
    while (((n--) != 0) && ((*s1) == (*s2))) {
        if ((n == 0) || ((*s1) == '\0')) {
            return 0;
        }
        s1++;
        s2++;
    }
    return (*((const u8 *) s1)) - (*((const u8 *) s2));
}
