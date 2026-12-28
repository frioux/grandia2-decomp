#include "common.h"

extern s32 D_00249510;
extern s32 D_00249514;

void func_002220B0(void) {
    D_00249510 = 1;
    D_00249514 = 1;
}

void func_002220C8(void) {
    D_00249510 = 0;
}

s32 func_002220D8(void) {
    return D_00249510;
}

extern f32 D_0023B168;
extern s32 D_0023B17C;

void func_002220E8(void) {
    s32 v = (*(s32 (**)(f32))0x100688)(-D_0023B168);

    (*(void (**)(s32))0x1009A8)(v);
    (*(void (**)(s32))0x1009A4)(D_0023B17C);
    D_00249514 = 1;
}
