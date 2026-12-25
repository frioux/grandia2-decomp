#include "common.h"

s32 func_01583800(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = a0;
    vC = (a0 + (a1 * 28));
    while (((u32)v8 < vC)) {
        (*(s32 *)v8)++;
        v8 = (v8 + 28);
    }
    return 0;
}
