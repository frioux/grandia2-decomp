#include "common.h"

extern s32 D_00246828;
extern s32 D_0024682C;
extern s32 D_00246830;

s32 func_001B6FB0(u32 value, u8 *out, u32 divisor) {
    s32 started = 0;
    u32 digit;

    divisor *= 10;
    D_00246828 = 0;
    while (divisor != 0) {
        digit = value / divisor;
        if (digit != 0 || started) {
            started = 1;
            out[D_00246828++] = digit;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    if (D_00246828 == 0) {
        out[0] = 0;
        D_00246828 = 1;
    }
    out[D_00246828] = 0;
    return D_00246828;
}

s32 func_001B7058(s32 value, u8 *out) {
    s32 started = 0;
    s32 divisor = 10000000;
    s32 digit;

    D_0024682C = 0;
    while (divisor != 0) {
        digit = value / divisor;
        if (digit != 0 || started) {
            started = 1;
            out[D_0024682C++] = digit < 0 ? -digit : digit;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    if (D_0024682C == 0) {
        out[0] = 0;
        D_0024682C = 1;
    }
    out[D_0024682C] = 0;
    return D_0024682C;
}

s32 func_001B7110(s32 value, u8 *out, s32 length) {
    s32 quotient;
    s32 i;

    D_00246830 = 0;
    while (length != 0) {
        length--;
        quotient = value;
        for (i = 0; i < length; i++) {
            quotient /= 10;
        }
        if (quotient != 0) {
            out[D_00246830++] = abs(quotient % 10);
        }
    }
    if (D_00246830 == 0) {
        out[0] = 0;
        D_00246830 = 1;
    }
    out[D_00246830] = 0;
    return D_00246830;
}
