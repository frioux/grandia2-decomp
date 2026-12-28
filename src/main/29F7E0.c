/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

s32 exponent(char *p0, s32 exp, s32 fmtch) {
    register char *p, *t;
    char expbuf[308];

    p = p0;
    *p++ = fmtch;
    if (exp < 0) {
        exp = -exp;
        *p++ = '-';
    } else
        *p++ = '+';
    t = expbuf + 308;
    if (exp > 9) {
        do {
            *--t = ((exp % 10) + '0');
        } while ((exp /= 10) > 9);
        *--t = ((exp) + '0');
        for (; t < expbuf + 308; *p++ = *t++);
    } else {
        *p++ = '0';
        *p++ = ((exp) + '0');
    }
    return (p - p0);
}
