/* score in the low thousands: the scan pointer is coalesced with the argument (a1 on the disc). */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

#define PCPYLD(d, s) asm("pcpyld %0, %1, %1" : "=r"(d) : "r"(s))
#define PCPYUD(d, a, b) asm("pcpyud %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PSUBB(d, a, b) asm("psubb %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PNOR(d, a) asm("pnor %0, $0, %1" : "=r"(d) : "r"(a))
#define PAND(d, a, b) asm("pand %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))

#define DETECTNULL(x, m1, m8) (((x) - (m1)) & ~(x) & (m8))

u32 strlen(const char *str) {
    const char *start = str;
    u64 mask01;
    u64 mask80;

    if ((((u32) str) & 7) == 0) {
        const u8 *a;

        mask01 = 0x0101010101010101ULL;
        a = (const u8 *) str;
        if ((((u32) str) & 15) == 0) {
            u128 ones;
            u128 highs;
            u128 word;
            u128 t;
            u64 hi;
            u64 found;

            PCPYLD(ones, mask01);
            word = *(const u128 *) a;
            mask80 = 0x8080808080808080ULL;
            PSUBB(t, word, ones);
            PNOR(word, word);
            PCPYLD(highs, mask80);
            PAND(t, t, word);
            PAND(t, t, highs);
            PCPYUD(hi, t, ones);
            asm("or %0, %1, %2" : "=r"(found) : "r"(hi), "r"(t));
            if (found == 0) {
                a += 16;
                word = *(const u128 *) a;
                PNOR(t, word);
                PSUBB(word, word, ones);
                PAND(word, word, t);
                PAND(t, word, highs);
                PCPYUD(hi, t, found);
                asm("or %0, %1, %2" : "=r"(hi) : "r"(hi), "r"(t));
                while (hi == 0) {
                    a += 16;
                    word = *(const u128 *) a;
                    PNOR(t, word);
                    PSUBB(word, word, ones);
                    PAND(word, word, t);
                    PAND(t, word, highs);
                    PCPYUD(hi, t, found);
                    asm("or %0, %1, %2" : "=r"(hi) : "r"(hi), "r"(t));
                }
            }
            str = (const char *) a;
        } else {
            mask80 = 0x8080808080808080ULL;
            while (!DETECTNULL(*(const u64 *) a, mask01, mask80)) {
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
