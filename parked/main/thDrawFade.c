/* score 20 (was 200): only the constants 26 and 1 of the PRMODECONT pair are
 * in each other's register. Writing the packet with PUT/PUTR macros and
 * thPacketBuffer[n++], as src/main/th_packet.c does, fixed the rest.
 *
 * Both constants' registers live for two references; sched1 leaves the life of
 * 26 one insn longer than that of 1, so 1 wins a3. It needs an insn between
 * the two sd in sched1 (or the `or` of color out from between the two li).
 * No change: colour expression forms, statement order (random search), PUT
 * spellings and static inline helpers, a variable for 1 or 26, loop forms,
 * permuter 9 min. do { } while (0) around a PUT scores 3000+. */
#include "common.h"

typedef union {
    f32 f[4];
    s32 i[4];
} Corner;
typedef union { struct { u64 value; u64 address; } reg; u32 w[4]; s32 i[4]; f32 f[4]; } Qword;
extern Qword thPacketBuffer[];
extern s32 thFadeColor;
extern f32 thFadeAlpha;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern f32 njScreen[];
extern s32 thFloatToFixed4(f32);
extern void vifDirectSend(void *, s32);

/* write one qword of the packet; PUTR stores the address first */
#define PUT(V, A) { u64 *p = (u64 *)&thPacketBuffer[n]; p[0] = (V); p[1] = (A); } n++
#define PUTR(V, A) { u64 *p = (u64 *)&thPacketBuffer[n]; p[1] = (A); p[0] = (V); } n++

void thDrawFade(void) {
    u32 color = (thFadeColor & 0xFFFFFF) | (((s32) (thFadeAlpha * 128.0f)) << 24);
    u32 b, a, r, g;
    Corner corner[4];
    u32 *rgba;
    s32 *xyz;
    s32 i;
    s32 n;
    r = color & 0xFF;
    b = (color >> 16) & 0xFF;
    g = (color >> 8) & 0xFF;
    a = color >> 24;
    n = 0;
    PUT(0x1000000000000003UL, 0xE);
    PUTR(1, 0x1A);
    PUTR(0, 0x47);
    PUTR(0x44, 0x42);
    PUT(0x2026400000008004UL, 0x51);
    corner[0].f[0] = 0.0f;
    corner[0].f[1] = 0.0f;
    corner[1].f[0] = 0.0f;
    corner[1].f[1] = 480.0f;
    corner[2].f[0] = 640.0f;
    corner[2].f[1] = 0.0f;
    corner[3].f[0] = 640.0f;
    corner[3].f[1] = 480.0f;
    for (i = 0; i < 4; i++) {
        thPacketBuffer[n].w[0] = b;
        thPacketBuffer[n].w[1] = g;
        thPacketBuffer[n].w[2] = r;
        thPacketBuffer[n].w[3] = a;
        n++;
        thPacketBuffer[n].w[0] = thFloatToFixed4(corner[i].f[0] + ((f32)njDisplayOffsetX + 2048.0f - 640.0f + njScreen[3]));
        thPacketBuffer[n].w[1] = thFloatToFixed4(corner[i].f[1] + ((f32)njDisplayOffsetY + 2048.0f - 480.0f + njScreen[4]));
        thPacketBuffer[n].w[2] = 0;
        thPacketBuffer[n].w[3] = 1;
        n++;
    }
    vifDirectSend(thPacketBuffer, n);
}
