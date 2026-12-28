#include "common.h"

extern s32 D_0023B17C;

void func_00222178(s32 *arg0) {
    *arg0 = D_0023B17C;
}

extern s32 D_00249514;
extern u8 D_00249518[];

void func_00222188(void) {
    if (D_00249514 != 0) {
        (*(void (**)(s32))0x1009A4)(D_0023B17C);
        (*(void (**)(u8 *))0x1009AC)(D_00249518);
        D_00249514 = 0;
    }
}
