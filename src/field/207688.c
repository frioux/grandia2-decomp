#include "common.h"

extern s32 D_00247404;

void func_00207688(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        D_00247404 |= 1 << arg0;
        return;
    }
    D_00247404 = (s32) (D_00247404 & (~(1 << arg0)));
}
