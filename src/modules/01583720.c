#include "common.h"

s32 func_01583720(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    s32 v10;
    s32 v14;
    v14 = 0;
    vC = a1;
    v10 = (a1 + (a2 * 20));
    while (((u32)vC < v10)) {
        (*(s32 *)vC)++;
        if (((*(s32 *)vC >= 0) && (((*(s32 *)vC) >> 1) < 48))) {
            v14 = (v14 + 1);
        }
        vC = (vC + 20);
    }
    return v14;
}
