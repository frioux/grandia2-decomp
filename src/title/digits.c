/* Numbers to digits, most significant first; the number drawing's helpers. */
#include "common.h"

/* all the digits of a number, without its sign; returns how many */
s32 FldIntToDigits(s32 value, s8 *digits) {
    u8 n = 0;
    s32 started = 0;
    s32 div = 10000000;

    do {
        s32 d = value / div;

        if (d != 0 || started != 0) {
            started = 1;
            digits[n++] = d < 0 ? -d : d;
        }
        value -= d * div;
        div /= 10;
    } while (div != 0);
    if (n == 0) {
        digits[0] = 0;
        n = 1;
    }
    digits[n] = 0;
    return n;
}

/* the last `width` digits, without leading zeros; returns how many */
s32 FldIntToDigitsN(s32 value, s8 *digits, u8 width) {
    u8 n = 0;
    u32 i;

    for (i = width; i != 0; ) {
        s32 v = value;
        u8 j;

        i = (u8)(i - 1);
        for (j = 0; j < i; j++) {
            v /= 10;
        }
        if (v != 0) {
            digits[n++] = __builtin_abs(v % 10);
        }
    }
    if (n == 0) {
        digits[0] = 0;
        n = 1;
    }
    digits[n] = 0;
    return n;
}
