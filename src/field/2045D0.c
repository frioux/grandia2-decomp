#include "common.h"

extern s32 D_002395B4;

void func_002045D0(s32 arg0) {
    s32 (*new_var)(void *, s32, s32);
    void *temp_v1;
    temp_v1 = D_002395B4 + (arg0 * 0x5C);
    *((s32 *) (((u8 *) temp_v1) + 8)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0xC)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x10)) = 0;
    *((s16 *) (((u8 *) temp_v1) + 0)) = 0;
    *((s16 *) (((u8 *) temp_v1) + 2)) = 0;
    new_var = (s32 (*)(void *, s32, s32)) (*((s32 *) 0x10199C));
    *((s32 *) (((u8 *) temp_v1) + 0x50)) = 0;
    new_var(temp_v1 + 0x14, 0, 0x38);
}
