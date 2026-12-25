#include "common.h"

extern u8 D_00108158[];

void func_010B0048(s32 a0, s32 a1) {
    goto L8;
    L8:;
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
