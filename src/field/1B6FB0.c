#include "common.h"

extern s32 fldUIntDigitCount;
extern s32 fldIntDigitCount;
extern s32 fldIntDigitCountN;

s32 FldUIntToDigits(u32 value, u8 *out, u32 divisor) {
    s32 started = 0;
    u32 digit;

    divisor *= 10;
    fldUIntDigitCount = 0;
    while (divisor != 0) {
        digit = value / divisor;
        if (digit != 0 || started) {
            started = 1;
            out[fldUIntDigitCount++] = digit;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    if (fldUIntDigitCount == 0) {
        out[0] = 0;
        fldUIntDigitCount = 1;
    }
    out[fldUIntDigitCount] = 0;
    return fldUIntDigitCount;
}

s32 FldIntToDigits(s32 value, u8 *out) {
    s32 started = 0;
    s32 divisor = 10000000;
    s32 digit;

    fldIntDigitCount = 0;
    while (divisor != 0) {
        digit = value / divisor;
        if (digit != 0 || started) {
            started = 1;
            out[fldIntDigitCount++] = digit < 0 ? -digit : digit;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    if (fldIntDigitCount == 0) {
        out[0] = 0;
        fldIntDigitCount = 1;
    }
    out[fldIntDigitCount] = 0;
    return fldIntDigitCount;
}

s32 FldIntToDigitsN(s32 value, u8 *out, s32 length) {
    s32 quotient;
    s32 i;

    fldIntDigitCountN = 0;
    while (length != 0) {
        length--;
        quotient = value;
        for (i = 0; i < length; i++) {
            quotient /= 10;
        }
        if (quotient != 0) {
            out[fldIntDigitCountN++] = abs(quotient % 10);
        }
    }
    if (fldIntDigitCountN == 0) {
        out[0] = 0;
        fldIntDigitCountN = 1;
    }
    out[fldIntDigitCountN] = 0;
    return fldIntDigitCountN;
}
