#include "common.h"

extern s32 D_002397B4;
extern s32 D_00239788;

s32 func_00207778(void) {
    return D_002397B4;
}

s32 func_00207788(u32 arg0) {
    u32 temp_a0;
    s32 *temp_new;
    temp_a0 = arg0 >> 0x10;
    if (((s32) temp_a0) < 0) {
        return 0;
    }
    temp_new = (u8 *) (((arg0 & 0xF) * 4) + (*((s32 *) ((temp_a0 * 4) + ((u8 *) (&D_00239788))))));
    return *temp_new;
}
