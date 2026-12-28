#include "common.h"

extern f32 D_0023B168;
extern s32 D_0023B17C;
extern s32 D_00249514;

void func_002220E8(void) {
    s32 v = (*(s32 (**)(f32))0x100688)(-D_0023B168);

    (*(void (**)(s32))0x1009A8)(v);
    (*(void (**)(s32))0x1009A4)(D_0023B17C);
    D_00249514 = 1;
}
