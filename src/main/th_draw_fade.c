/* The renderer: the full-screen fade. */
#include "th_render.h"

extern ThQword thPacketBuffer[];
extern s32 thFadeColor;
extern f32 thFadeAlpha;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern f32 njScreen[];
extern s32 thFloatToFixed4(f32);
extern void vifDirectSend(ThQword *, s32);

/* write one quadword of the packet; PUTR stores the address first */
#define PUT(V, A)                              \
    {                                          \
        u64 *p = (u64 *)&thPacketBuffer[n];    \
        p[0] = (V);                            \
        p[1] = (A);                            \
    }                                          \
    n++
#define PUTR(V, A)                             \
    {                                          \
        u64 *p = (u64 *)&thPacketBuffer[n];    \
        p[1] = (A);                            \
        p[0] = (V);                            \
    }                                          \
    n++

/* Cover the screen with a strip in the fade's colour. */
void thDrawFade(void) {
    u32 color = (thFadeColor & 0xFFFFFF) | ((s32)(thFadeAlpha * 128.0f) << 24);
    u32 r, g, b, a;
    f32 corner[4][4];
    s32 i;
    s32 n;

    a = color >> 24;
    n = 0;
    PUT(0x1000000000000003UL, 0xE);
    PUTR(1, 0x1A);
    PUTR(0, 0x47);
    PUTR(0x44, 0x42);
    PUT(0x2026400000008004UL, 0x51);
    corner[0][0] = 0.0f;
    corner[0][1] = 0.0f;
    corner[1][0] = 0.0f;
    corner[1][1] = 480.0f;
    corner[2][0] = 640.0f;
    corner[2][1] = 0.0f;
    corner[3][0] = 640.0f;
    corner[3][1] = 480.0f;
    for (i = 0; i < 4; i++) {
        r = color & 0xFF;
        g = (color >> 8) & 0xFF;
        b = (color >> 16) & 0xFF;
        thPacketBuffer[n].w[0] = b;
        thPacketBuffer[n].w[1] = g;
        thPacketBuffer[n].w[2] = r;
        thPacketBuffer[n].w[3] = a;
        n++;
        thPacketBuffer[n].w[0] = thFloatToFixed4(corner[i][0] + (njDisplayOffsetX + 2048.0f - 640.0f + njScreen[3]));
        thPacketBuffer[n].w[1] = thFloatToFixed4(corner[i][1] + (njDisplayOffsetY + 2048.0f - 480.0f + njScreen[4]));
        thPacketBuffer[n].w[2] = 0;
        thPacketBuffer[n].w[3] = 1;
        n++;
    }
    vifDirectSend(thPacketBuffer, n);
}
