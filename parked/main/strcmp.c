/* score 2095: the 128-bit loop has the disc's shape; the first pointer is moved to another register. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

#define PCPYLD(d, s) asm("pcpyld %0, %1, %1" : "=r"(d) : "r"(s))
#define PCPYUD(d, a, b) asm("pcpyud %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PSUBB(d, a, b) asm("psubb %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PSUBW(d, a, b) asm("psubw %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define PNOR(d, a) asm("pnor %0, $0, %1" : "=r"(d) : "r"(a))
#define PAND(d, a, b) asm("pand %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))

#define UNALIGNED(x) ((u32)(x) & 7)
#define DETECTNULL(x) (((x) - m1) & ~(x) & m8)
#define DETECTNULL128(x)                                         \
    ({                                                           \
        u128 t_, n_;                                             \
        u64 hi_, r_;                                             \
        PSUBB(t_, x, ones);                                      \
        PNOR(n_, x);                                             \
        PAND(t_, t_, n_);                                        \
        PAND(t_, t_, highs);                                     \
        PCPYUD(hi_, t_, s1);                                      \
        asm("or %0, %1, %2" : "=r"(r_) : "r"(hi_), "r"(t_) : "memory");     \
        r_;                                                      \
    })
#define DIFFER128(x, y)                                          \
    ({                                                           \
        u128 t_;                                                 \
        u64 hi_, r_;                                             \
        PSUBW(t_, x, y);                                         \
        PCPYUD(hi_, t_, s1);                                      \
        asm("or %0, %1, %2" : "=r"(r_) : "r"(hi_), "r"(t_) : "memory");     \
        r_;                                                      \
    })

int strcmp(const char *s1, const char *s2) {
    const u64 *a1;
    const u64 *a2;

    if (!((((u32)s1 | (u32)s2)) & 7)) {
        u64 m1 = 0x0101010101010101ULL;
        u64 m8 = 0x8080808080808080ULL;

        if (!(((u32)s1 | (u32)s2) & 15)) {
            u128 ones, highs;

            PCPYLD(ones, m1);
            PCPYLD(highs, m8);
#define Q1 (*(const u128 *)s1)
#define Q2 (*(const u128 *)s2)
            if (!DIFFER128(Q1, Q2)) {
                do {
                    if (DETECTNULL128(Q1)) {
                        return 0;
                    }
                    s1 += 16;
                    s2 += 16;
                } while (!DIFFER128(Q1, Q2));
            }
        } else {
#define D1 (*(const u64 *)s1)
#define D2 (*(const u64 *)s2)
            if (D2 == D1) {
                do {
                    if (DETECTNULL(D1)) {
                        return 0;
                    }
                    s1 += 8;
                    s2 += 8;
                } while (D1 == D2);
            }
        }
    }
    while (*s1 != '\0' && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *(const u8 *)s1 - *(const u8 *)s2;
}
