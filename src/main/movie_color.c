/* The colour the movie's picture is drawn with. */
#include "common.h"

extern f32 movBrightness, movDarknessScale;
extern f32 movVertexColor[4][4], movVertexColorScale[4][4];
extern s32 movDrawColor[4][4];

/* Brightness, darkness and the two sets of corner colours into the GS's 0-128. */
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

/* A coordinate in the GS's 12.4 fixed point, rounded. */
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
