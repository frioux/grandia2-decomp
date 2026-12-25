#include "common.h"

extern s32 D_00187C48;
extern s32 D_00187C50;
extern s32 D_00189F20;

void func_0017BEB8(void) {
    (*(s32 (**)(s32 *))0x1008AC)(&D_00187C48);
    (*(s32 (**)(s32 *))0x1008AC)(&D_00187C50);
    (*(s32 (**)(s32 *))0x1008AC)(&D_00189F20);
}
