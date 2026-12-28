/* score 1645: same shape as the disc's; the registers of the constants and of the saved destination differ. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

#define PCPYLD(d, s) asm("pcpyld %0, %1, %1" : "=r"(d) : "r"(s))
#define PCPYUD(d, a, b) asm("pcpyud %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PSUBB(d, a, b) asm("psubb %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PNOR(d, a) asm("pnor %0, $0, %1" : "=r"(d) : "r"(a))
#define PAND(d, a, b) asm("pand %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))

#define DETECTNULL(x) (((x) - m1) & ~(x) & m8)
#define DETECTNULL128(x)                                         \
    ({                                                           \
        u128 t_, n_;                                             \
        u64 hi_, r_;                                             \
        PSUBB(t_, x, ones);                                      \
        PNOR(n_, x);                                             \
        PAND(t_, t_, n_);                                        \
        PAND(t_, t_, highs);                                     \
        PCPYUD(hi_, t_, x);                                      \
        asm("or %0, %1, %2" : "=r"(r_) : "r"(t_), "r"(hi_));     \
        r_;                                                      \
    })

char *strcpy(char *dst0, const char *src0) {
    char *dst = dst0;
    const char *src = src0;
    if (!(((u32)src | (u32)dst) & 7)) {
        u64 m1 = 0x0101010101010101ULL;
        u64 m8 = 0x8080808080808080ULL;
        if (!(((u32)src | (u32)dst) & 15)) {
            u128 *d;
            const u128 *s;
            u128 ones, highs, word;

            s = (const u128 *)src;
            d = (u128 *)dst;
            PCPYLD(ones, m1);
            word = *s;
            PCPYLD(highs, m8);
            if (!DETECTNULL128(word)) {
                do {
                    *d++ = word;
                    s++;
                    word = *s;
                } while (!DETECTNULL128(word));
            }
            dst = (char *)d;
            src = (const char *)s;
        } else {
            u64 *d = (u64 *)dst;
            const u64 *s = (const u64 *)src;
            while (!DETECTNULL(*s)) {
                *d++ = *s++;
            }
            dst = (char *)d;
            src = (const char *)s;
        }
    }
    while ((*dst++ = *src++)) {
    }
    return dst0;
}
