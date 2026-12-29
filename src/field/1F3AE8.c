#include "common.h"

extern s32 *FieldStaticAlloc32(s32);
extern u32 *D_002471A8;

void func_001F3AE8(void) {
    D_002471A8 = FieldStaticAlloc32(0x1000);
    *D_002471A8 = 0;
}
