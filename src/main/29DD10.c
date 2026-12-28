/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct _reent {
    s32 _errno;
};
extern const char ctypeTable[];
s64 _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base) {
    register const char *s = nptr;
    register u64 acc;
    register int c;
    register u64 cutoff;
    register int neg = 0, any, cutlim;

    do {
        c = *s++;
    } while (((ctypeTable)[(int)(c)] & 010));
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+')
        c = *s++;
    if ((base == 0 || base == 16) &&
        c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;

    cutoff = neg ? -(u64)(-0x7FFFFFFFFFFFFFFFLL - 1) : 0x7FFFFFFFFFFFFFFFLL;
    cutlim = cutoff % (u64)base;
    cutoff /= (u64)base;
    for (acc = 0, any = 0;; c = *s++) {
        if (((ctypeTable)[(int)(c)] & 04))
            c -= '0';
        else if (((ctypeTable)[(int)(c)] & (01 | 02)))
            c -= ((ctypeTable)[(int)(c)] & 01) ? 'A' - 10 : 'a' - 10;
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
        acc = neg ? (-0x7FFFFFFFFFFFFFFFLL - 1) : 0x7FFFFFFFFFFFFFFFLL;
        rptr->_errno = 34;
    } else if (neg)
        acc = -acc;
    if (endptr != 0)
        *endptr = (char *)(any ? s - 1 : nptr);
    return (acc);
}
