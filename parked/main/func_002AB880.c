/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* score 830: memcmp; the disc keeps the pointers in a0/a1 and advances the
 * second with movz. */
#include "common.h"

s32 func_002AB880(const u8 *s1, const u8 *s2, u32 n) {
    if (n >= 0x10 && !(((long)s1 | (long)s2) & 0xF)) {
        do {
            s128 d;
            long hi;
            s128 x = *((const s128 *)s1)++;
            s128 y = *(const s128 *)s2;
            asm("pxor %0,%1,%2" : "=r"(d) : "r"(y), "r"(x));
            asm("pcpyud %0,%1,%2" : "=r"(hi) : "r"(d), "r"(n));
            asm("or %0,%1,%2" : "=r"(hi) : "r"(hi), "r"(d));
            if (hi != 0) {
                ((const s128 *)s1)--;
                break;
            }
            ((const s128 *)s2)++;
            n -= 0x10;
        } while (n >= 0x10);
    }
    while (n--) {
        if (*s1 != *s2) {
            return *s1 - *s2;
        }
        s1++;
        s2++;
    }
    return 0;
}
