#include "common.h"

extern s32 FieldStaticAlloc32(s32);
extern s32 D_00248F70;
extern s32 D_00248F78;

void func_0020E648(void) {
    s32 temp_v0;
    temp_v0 = FieldStaticAlloc32(0x60000);
    D_00248F70 = temp_v0;
    D_00248F78 = temp_v0 + 0x60000;
}
