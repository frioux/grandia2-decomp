#include "common.h"
#pragma nosched

s32 func_00148210(s32 *left, s32 rate) {
    s32 n = *left;
    s32 step;

    if (n <= 0) {
        return 0;
    }
    step = rate / 100;
    if (step >= 10) {
        step = step / 10 * 10;
        step++;
    } else if (step <= 0) {
        step = 1;
    }
    if (step > n) {
        step = n;
    }
    *left = n - step;
    return step;
}
