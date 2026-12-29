/* How much of a total the result screen counts out in a frame; alone, the one
 * function here built without the first scheduling pass. */
#include "common.h"
#pragma nosched

s32 BtlResultCountStep(s32 *left, s32 rate) {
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
