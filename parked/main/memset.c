/* score 905: newlib string routine with R5900 quadword instructions; the order of the set-up differs. */
#include "common.h"

void *memset(void *m, s32 c, u32 n) {
    char *s = (char *) m;
    if ((n >= 0x4) && (!(((u32) m) & 0xF))) {
        u64 *aligned = (u64 *) m;
        u64 pattern;
        u64 half;
        u32 fill = c & 0xFF;
        half = fill;
        do {
            half = (half << 8) | fill;
        }
        while (0);
        asm("pcpyh %0, %1" : "=r"(pattern) : "r"(half));
        if (n >= 0x20) {
            s128 quad;
            asm("pcpyld %0, %1, %1" : "=r"(quad) : "r"(pattern));
            do {
                *((s128 *) aligned) = quad;
                n -= 0x20;
                do {
                }
                while (0);
                aligned += 2;
                *((s128 *) aligned) = quad;
                aligned += 2;
            }
            while (n >= 0x20);
        }
        while (n >= 8) {
            *(aligned++) = pattern;
            n -= 8;
        }
        s = (char *) aligned;
    }
    while (n--) {
        *(s++) = c;
    }
    return m;
}
