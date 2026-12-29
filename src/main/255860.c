#include "common.h"

extern f32 movBrightness, movDarknessScale;
extern f32 movVertexColor[4][4], movVertexColorScale[4][4];
extern s32 movDrawColor[4][4];

void gdFsStop(u8 *p) {
    *(s16 *)(p + 0x50) = 0;
}

void func_00255868(void) {
}

void func_00255870(void) {
}

void movUpdateColors(void) {
    f32 scale = movBrightness * movDarknessScale;
    s32 i;

    for (i = 0; i < 4; i++) {
        movDrawColor[i][0] = scale * movVertexColor[i][0] * movVertexColorScale[i][0] * 128.0f;
        movDrawColor[i][1] = scale * movVertexColor[i][1] * movVertexColorScale[i][1] * 128.0f;
        movDrawColor[i][2] = scale * movVertexColor[i][2] * movVertexColorScale[i][2] * 128.0f;
        movDrawColor[i][3] = scale * movVertexColor[i][3] * movVertexColorScale[i][3] * 128.0f;
    }
}

u32 movFloatToFixed4(f32 v) {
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
