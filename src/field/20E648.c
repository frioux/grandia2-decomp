#include "common.h"

extern s32 func_00208AE0(s32);
extern s32 D_00248F70;
extern s32 D_00248F78;

void func_0020E648(void) {
    s32 temp_v0;
    temp_v0 = func_00208AE0(0x60000);
    D_00248F70 = temp_v0;
    D_00248F78 = temp_v0 + 0x60000;
}
