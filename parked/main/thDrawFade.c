/* score 200: two constants of the packet's head are in each other's register, and the order around the loop's set-up. */
#include "common.h"

typedef union {
    f32 f[4];
    s32 i[4];
} Corner;
extern u64 thPacketBuffer[];
extern s32 thFadeColor;
extern f32 thFadeAlpha;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern f32 njScreen[];
extern s32 thFloatToFixed4(f32);
extern void vifDirectSend(void *, s32);

void thDrawFade(void) {
    u32 color = (thFadeColor & 0xFFFFFF) | (((s32) (thFadeAlpha * 128.0f)) << 24);
    u32 b, a, r, g;
    Corner corner[4];
    u32 *rgba;
    s32 *xyz;
    s32 i;
    r = color & 0xFF;
    b = (color >> 16) & 0xFF;
    g = (color >> 8) & 0xFF;
    a = color >> 24;
    thPacketBuffer[0] = 0x1000000000000003UL;
    thPacketBuffer[1] = 0xE;
    thPacketBuffer[3] = 0x1A;
    thPacketBuffer[2] = 1;
    thPacketBuffer[5] = 0x47;
    thPacketBuffer[7] = 0x42;
    thPacketBuffer[6] = 0x44;
    thPacketBuffer[8] = 0x2026400000008004UL;
    thPacketBuffer[9] = 0x51;
    thPacketBuffer[4] = 0;
    corner[0].f[0] = 0.0f;
    corner[0].f[1] = 0.0f;
    corner[1].f[0] = 0.0f;
    corner[1].f[1] = 480.0f;
    corner[2].f[0] = 640.0f;
    corner[2].f[1] = 0.0f;
    corner[3].f[0] = 640.0f;
    corner[3].f[1] = 480.0f;
    rgba = (u32 *) (thPacketBuffer + 10);
    xyz = (s32 *) (thPacketBuffer + 12);
    for (i = 0; i < 4; i++) {
        rgba[0] = b;
        rgba[1] = g;
        rgba[2] = r;
        rgba[3] = a;
        xyz[0] = thFloatToFixed4(corner[i].f[0] + ((f32)njDisplayOffsetX + 2048.0f - 640.0f + njScreen[3]));
        xyz[1] = thFloatToFixed4(corner[i].f[1] + ((f32)njDisplayOffsetY + 2048.0f - 480.0f + njScreen[4]));
        xyz[2] = 0;
        xyz[3] = 1;
        rgba += 8;
        xyz += 8;
    }
    vifDirectSend(thPacketBuffer, 13);
}
