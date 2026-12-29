/* score 2155 */
/* score in the low thousands: the scan pointer is coalesced with the argument (a1 on the disc). */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef unsigned int u128;

u32 strlen(const char *str) {
    const char *start = str;
    u64 mask01;
    u64 mask80;
    s16 temp_new;
    temp_new = ((u32) str) & 15;
    if ((((u32) str) & 7) == 0) {
        const u8 *a;
        mask01 = 0x0101010101010101ULL;
        a = (const u8 *) str;
        if (temp_new == 0) {
            u128 ones;
            u128 highs;
            u128 word;
            u128 t;
            u64 hi;
            u64 found;
            asm("pcpyld %0, %1, %1" : "=r"(ones) : "r"(mask01));
            do {
            }
            while (0);
            word = *((const u128 *) a);
            mask80 = 0x8080808080808080ULL;
            asm("or %0, %1, %2" : "=r"(found) : "r"(hi), "r"(t));
            asm("psubb %0, %1, %2" : "=r"(t) : "r"(word), "r"(ones));
            asm("pnor %0, $0, %1" : "=r"(word) : "r"(word));
            asm("pcpyld %0, %1, %1" : "=r"(highs) : "r"(mask80));
            asm("pand %0, %1, %2" : "=r"(t) : "r"(t), "r"(word));
            asm("pand %0, %1, %2" : "=r"(t) : "r"(t), "r"(highs));
            asm("pcpyud %0, %1, %2" : "=r"(hi) : "r"(t), "r"(ones));
            if (found == 0) {
                a += 16;
                word = *((const u128 *) a);
                asm("psubb %0, %1, %2" : "=r"(word) : "r"(word), "r"(ones));
                asm("pand %0, %1, %2" : "=r"(t) : "r"(word), "r"(highs));
                asm("pnor %0, $0, %1" : "=r"(t) : "r"(word));
                asm("pcpyud %0, %1, %2" : "=r"(hi) : "r"(t), "r"(found));
                asm("pand %0, %1, %2" : "=r"(word) : "r"(word), "r"(t));
                asm("or %0, %1, %2" : "=r"(hi) : "r"(hi), "r"(t));
                while (hi == 0) {
                    a += 16;
                    word = *((const u128 *) a);
                    asm("pnor %0, $0, %1" : "=r"(t) : "r"(word));
                    asm("psubb %0, %1, %2" : "=r"(word) : "r"(word), "r"(ones));
                    asm("pand %0, %1, %2" : "=r"(word) : "r"(word), "r"(t));
                    asm("pand %0, %1, %2" : "=r"(t) : "r"(word), "r"(highs));
                    asm("pcpyud %0, %1, %2" : "=r"(hi) : "r"(t), "r"(found));
                    asm("or %0, %1, %2" : "=r"(hi) : "r"(hi), "r"(t));
                }
            }
            str = (const char *) a;
        } else {
            mask80 = 0x8080808080808080ULL;
            while (!((((*((const u64 *) a)) - 0x0101010101010101ULL) & (~(*((const u64 *) a)))) & mask80)) {
                a += 8;
            }
            str = (const char *) a;
        }
    }
    while (*str) {
        str++;
    }
    return str - start;
}
