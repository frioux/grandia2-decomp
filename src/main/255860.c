#include "common.h"

extern f32 D_002E6AE4, D_002E6AE8;
extern f32 D_0040B760[4][4], D_0040B7A0[4][4];
extern s32 D_0040B7E0[4][4];

void func_00255860(u8 *p) {
    *(s16 *)(p + 0x50) = 0;
}

void func_00255868(void) {
}

void func_00255870(void) {
}

void func_00255878(void) {
    f32 scale = D_002E6AE4 * D_002E6AE8;
    s32 i;

    for (i = 0; i < 4; i++) {
        D_0040B7E0[i][0] = scale * D_0040B760[i][0] * D_0040B7A0[i][0] * 128.0f;
        D_0040B7E0[i][1] = scale * D_0040B760[i][1] * D_0040B7A0[i][1] * 128.0f;
        D_0040B7E0[i][2] = scale * D_0040B760[i][2] * D_0040B7A0[i][2] * 128.0f;
        D_0040B7E0[i][3] = scale * D_0040B760[i][3] * D_0040B7A0[i][3] * 128.0f;
    }
}

u32 func_00255940(f32 v) {
    s32 whole;
    u16 low;
    u32 hi;

    whole = (low = v);
    v -= low;
    v *= 15.0f;
    hi = (whole = (u16)((u16)whole << 4));
    if (v >= 0.0f) {
        return hi | (u16)(s32)(v + 0.5f);
    }
    return (u16)(hi | (s32)(v - 0.5f));
}
