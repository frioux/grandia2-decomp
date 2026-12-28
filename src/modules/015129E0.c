#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100628[];
extern u8 D_0010080C[];
extern u8 D_0010087C[];
extern u8 D_00100938[];
extern u8 D_00100A44[];
extern u8 D_00100A74[];

#define v10 ((u8 *)verts + 0)
#define v14 ((u8 *)verts + 4)
#define v18 ((u8 *)verts + 8)
#define v1C (*(f32 *)((u8 *)verts + 12))
#define v20 (*(s32 *)((u8 *)verts + 16))
#define v24 ((u8 *)verts + 20)
#define v34 (*(f32 *)((u8 *)verts + 36))
#define v38 (*(f32 *)((u8 *)verts + 40))
#define v4C (*(f32 *)((u8 *)verts + 60))
#define v50 (*(s32 *)((u8 *)verts + 64))
#define v64 (*(f32 *)((u8 *)verts + 84))
#define v68 (*(f32 *)((u8 *)verts + 88))
#define v7C (*(f32 *)((u8 *)verts + 108))
#define v80 (*(f32 *)((u8 *)verts + 112))
#define v94 (*(f32 *)((u8 *)verts + 132))
#define v98 (*(f32 *)((u8 *)verts + 136))
#define vAC (*(f32 *)((u8 *)verts + 156))
#define vB0 (*(f32 *)((u8 *)verts + 160))
#define vC4 (*(f32 *)((u8 *)verts + 180))
#define vC8 (*(f32 *)((u8 *)verts + 184))
#define vDC (*(f32 *)((u8 *)verts + 204))
#define vE0 (*(f32 *)((u8 *)verts + 208))
#define vF4 (*(f32 *)((u8 *)verts + 228))
#define vF8 (*(f32 *)((u8 *)verts + 232))
#define v10C (*(f32 *)((u8 *)verts + 252))
#define v110 (*(f32 *)((u8 *)verts + 256))
#define v124 (*(f32 *)((u8 *)verts + 276))
#define v128 (*(f32 *)((u8 *)verts + 280))
#define v13C (*(s32 *)((u8 *)verts + 300))
#define v140 (*(f32 *)((u8 *)verts + 304))
#define v154 (*(f32 *)((u8 *)verts + 324))
#define v158 (*(f32 *)((u8 *)verts + 328))
#define v16C (*(s32 *)((u8 *)verts + 348))
#define v170 (*(f32 *)((u8 *)verts + 352))
#define v184 (*(f32 *)((u8 *)verts + 372))
#define v188 (*(f32 *)((u8 *)verts + 376))
#define v19C (*(f32 *)((u8 *)verts + 396))
#define v1A0 (*(s32 *)((u8 *)verts + 400))
#define v1B4 (*(f32 *)((u8 *)verts + 420))
#define v1B8 (*(f32 *)((u8 *)verts + 424))

void func_015129E0(s32 a0) {
    s32 v4;
    s32 v8;
    union { u32 w; f32 f; } verts[18][6];
    s32 v1C0;
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v1C4;
    s32 v1C8;
    f32 v1CC;
    v8 = (a0 + 20);
    v1C = 0.25f;
    v20 = 0;
    v34 = 0.4375f;
    v38 = 0.3125f;
    v4C = 0.75f;
    v50 = 0;
    v64 = 0.5625f;
    v68 = 0.3125f;
    v7C = 1.0f;
    v80 = 0.25f;
    v94 = 0.6875f;
    v98 = 0.4375f;
    vAC = 1.0f;
    vB0 = 0.75f;
    vC4 = 0.6875f;
    vC8 = 0.5625f;
    vDC = 0.75f;
    vE0 = 1.0f;
    vF4 = 0.5625f;
    vF8 = 0.6875f;
    v10C = 0.25f;
    v110 = 1.0f;
    v124 = 0.4375f;
    v128 = 0.6875f;
    v13C = 0;
    v140 = 0.75f;
    v154 = 0.3125f;
    v158 = 0.5625f;
    v16C = 0;
    v170 = 0.25f;
    v184 = 0.3125f;
    v188 = 0.4375f;
    v19C = 0.25f;
    v1A0 = 0;
    v1B4 = 0.4375f;
    v1B8 = 0.3125f;
    v4 = 0;
    while (v4 < 18) {
        verts[v4][0].f = (((verts[v4][3].f - 0.5f) * 2.0f) * 1.8e+02f);
        verts[v4][1].w = 0;
        verts[v4][2].f = (((verts[v4][4].f - 0.5f) * 2.0f) * 1.8e+02f);
        v4 = (v4 + 1);
    }
    v4 = 0;
    for (; v4 < 3; v4 = (v4 + 1), v8 = (v8 + 244)) {
        if (M(f32, v8, 0x8) <= 0.0f) continue;
        v1C0 = 0;
        while (v1C0 < 3) {
            v1C4.w = 0xffffffff;
            if (!v1C0) {
                v1C4.sb[3] = ((s32)(M(f32, v8, 0x8) * 255.0f));
            } else {
                v1C4.sb[3] = ((s32)((M(f32, v8, 0x8) * 192.0f) * (1.0f - (((f32)v1C0) / 3.0f))));
            }
            v1C8 = 0;
            while (v1C8 < 18) {
                verts[v1C8][5].w = v1C4.w;
                v1C8 = (v1C8 + 1);
            }
            (*(s32 (**)(void))D_0010087C)();
            v1CC = ((struct { u8 pad[12]; struct { f32 a; u8 p[52]; } e[1]; } *)v8)->e[v1C0].a;
            v1C8 = ((struct { u8 pad[128]; struct { s32 a; u8 p[52]; } e[1]; } *)v8)->e[v1C0].a;
            (*(s32 (**)(s32, f32, f32, f32))D_00100A74)(0, (M(f32, a0, 0x8) + ((*(f32 (**)(s32))D_00100A44)(v1C8) * ((1.8e+02f - (v1CC * 1.8e+02f)) - 2e+01f))), M(f32, a0, 0xc), (M(f32, a0, 0x10) + ((*(f32 (**)(s32))D_00100598)(v1C8) * ((1.8e+02f - (v1CC * 1.8e+02f)) - 2e+01f))));
            (*(s32 (**)(s32, f32, f32, f32))D_00100938)(0, v1CC, v1CC, v1CC);
            (*(s32 (**)(s32, s32))D_00100628)(((u8 *)v10), 18);
            (*(s32 (**)(void))D_0010080C)();
            v1C0 = (v1C0 + 1);
        }
    }
}
