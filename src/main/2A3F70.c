/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct _reent {
    s32 _errno;
};
extern u8 ctypeTable[];
u64 _strtoul_r(struct _reent *rptr, const char *nptr, char **endptr, s32 base) {
    register const char *s = nptr;
    register u64 acc;
    register s32 c;
    register u64 cutoff;
    register s32 neg = 0, any, cutlim;

    do {
        c = *s++;
    } while ((ctypeTable[c] & 010));
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+')
        c = *s++;
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    cutoff = (u64)0xFFFFFFFFFFFFFFFFUL / (u64)base;
    cutlim = (u64)0xFFFFFFFFFFFFFFFFUL % (u64)base;
    for (acc = 0, any = 0;; c = *s++) {
        if ((ctypeTable[c] & 04))
            c -= '0';
        else if ((ctypeTable[c] & (01 | 02)))
            c -= (ctypeTable[c] & 01) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c >= base)
            break;
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim))
            any = -1;
        else {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0) {
        acc = 0xFFFFFFFFFFFFFFFFUL;
        rptr->_errno = 34;
    } else if (neg)
        acc = -acc;
    if (endptr != 0)
        *endptr = (char *)(any ? s - 1 : nptr);
    return (acc);
}
