#include "common.h"

extern u16 *D_00182870;
extern u16 *D_00182874;
extern s32 D_00183184;

void func_0017B148(s32 x, s32 y, s32 stride, u16 color) {
    u16 *buffer = D_00182870;
    u16 *temp_new;
    if (D_00183184 == 1) {
        buffer = D_00182874;
    }
    temp_new = (u16 *) ((((u8 *) buffer) + ((y * stride) * 2)) + (x * 2));
    *temp_new = color;
}
