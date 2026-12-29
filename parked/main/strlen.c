/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* score 1465: the structure is right; the mask of ones is kept in another register, which moves
   the other constants. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

#define LBLOCKMASK 0x0101010101010101UL
#define HBLOCKMASK 0x8080808080808080UL
#define DETECTNULL(x) (((x) - lows) & ~(x) & HBLOCKMASK)

#define PCPYLD(d, s, t) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "r"(s), "r"(t))
#define PCPYUD(d, s, t) __asm__("pcpyud %0, %1, %2" : "=r"(d) : "r"(s), "r"(t))
#define PSUBB(d, s, t) __asm__("psubb %0, %1, %2" : "=r"(d) : "r"(s), "r"(t))
#define PAND(d, s, t) __asm__("pand %0, %1, %2" : "=r"(d) : "r"(s), "r"(t))
#define PNOR(d, s) __asm__("pnor %0, $0, %1" : "=r"(d) : "r"(s))
#define POR64(d, s, t) __asm__("or %0, %1, %2" : "=r"(d) : "r"(s), "r"(t))

/* nonzero if one of the sixteen bytes of x is zero */
#define DETECTNULL128(found, x, other) ({ \
    u128 _t, _n; u64 _hi; \
    PSUBB(_t, x, ones); \
    PNOR(_n, x); \
    PAND(_t, _t, _n); \
    PAND(_t, _t, highs); \
    PCPYUD(_hi, _t, other); \
    POR64(found, _hi, _t); \
    found; })

u32 strlen(const char *str) {
    const char *start = str;

    if (((long)str & 7) == 0) {
        unsigned long lows;
        s32 quadoff = (long)str & 15;

        lows = LBLOCKMASK;
        if (quadoff == 0) {
            u128 *quad = (u128 *)str;
            u128 ones;
            u128 highs;
            u64 found;

            PCPYLD(ones, lows, lows);
            PCPYLD(highs, HBLOCKMASK, HBLOCKMASK);
            if (!DETECTNULL128(found, *quad, ones)) {
                do {
                    quad++;
                } while (!DETECTNULL128(found, *quad, found));
            }
            str = (const char *)quad;
        } else {
            unsigned long *aligned = (unsigned long *)str;

            if (!DETECTNULL(*aligned)) {
                do {
                    aligned++;
                } while (!DETECTNULL(*aligned));
            }
            str = (const char *)aligned;
        }
    }
    while (*str) {
        str++;
    }
    return str - start;
}
