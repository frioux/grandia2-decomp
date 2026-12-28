#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100588[];
extern u8 D_00100598[];
extern u8 D_00100634[];
extern u8 D_00100638[];
extern u8 D_0010063C[];
extern u8 D_00100A24[];
extern u8 D_00100A44[];
extern s32 func_015621D8(s32, s32, f32, f32);
extern s32 func_01562A08(s32);

#define v10 ((u8 *)&verts + 0)
#define v14 ((u8 *)&verts + 4)
#define v18 ((u8 *)&verts + 8)
#define v1C ((u8 *)&verts + 12)
#define v20 ((u8 *)&verts + 16)
#define v24 ((u8 *)&verts + 20)
#define v28 ((u8 *)&verts + 24)
#define v30 (*(f32 *)((u8 *)&verts + 32))
#define v3B0 (*(f32 *)((u8 *)&verts + 928))

#define v3E0 ((f32 *)((u8 *)quad3e0 + 0))
#define v3F0 (*(s32 *)((u8 *)quad3e0 + 16))
#define v3FC (*(f32 *)((u8 *)quad3e0 + 28))
#define v400 (*(f32 *)((u8 *)quad3e0 + 32))
#define v404 (*(f32 *)((u8 *)quad3e0 + 36))
#define v408 (*(f32 *)((u8 *)quad3e0 + 40))
#define v40C (*(f32 *)((u8 *)quad3e0 + 44))
#define v418 (*(f32 *)((u8 *)quad3e0 + 56))
#define v41C (*(f32 *)((u8 *)quad3e0 + 60))
#define v420 (*(f32 *)((u8 *)quad3e0 + 64))
#define v424 (*(f32 *)((u8 *)quad3e0 + 68))
#define v428 (*(f32 *)((u8 *)quad3e0 + 72))

void func_015616D0(s32 a0) {
    s32 v4;
    s32 v8;
    union {
        struct { union { u32 w; f32 f; } a[7]; } v[34];
        struct { union { u32 w; f32 f; } a[14]; } p[17];
    } verts;
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v3D0;
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v3D4;
    f32 v3D8;
    f32 v3DC;
    union { u32 w; f32 f; } quad3e0[4][6];
    f32 v440[4];
    (*(s32 (**)(s32))D_00100A24)(1);
    (*(s32 (**)(s32, s32))D_00100588)(0, 8);
    (*(s32 (**)(s32, s32))D_00100588)(1, 10);
    (*(s32 (**)(s32))D_0010063C)(1);
    v8 = (a0 + 8);
    v4 = 0;
    while (v4 < 17) {
        verts.p[v4].a[1].w = 0;
        verts.p[v4].a[3].f = verts.v[((v4 * 2) + 1)].a[3].f = ((f32)v4);
        verts.v[((v4 * 2) + 1)].a[5].w = 0xffffff;
        verts.p[v4].a[6].w = 0x808080;
        verts.v[((v4 * 2) + 1)].a[6].w = 0;
        v4 = (v4 + 1);
    }
    v4 = 0;
    while (v4 < 12) {
        if ((*(s32 *)v8 <= 0) || (M(f32, v8, 0x28) <= 0.0f)) {
        } else {
            v3D0.w = 0;
            while (v3D0.w < 17) {
                verts.p[v3D0.w].a[4].f = M(f32, v8, 0x2c);
                verts.v[((v3D0.w * 2) + 1)].a[4].f = (M(f32, v8, 0x2c) + 1.0f);
                v3D4.w = 0xffffff;
                v3D4.sb[3] = ((s32)(M(f32, v8, 0x28) * 2.4e+02f));
                verts.p[v3D0.w].a[5].w = v3D4.w;
                v3D8 = (*(f32 (**)(s32))D_00100A44)((v3D0.w * 0x1000));
                v3DC = (*(f32 (**)(s32))D_00100598)((v3D0.w * 0x1000));
                verts.v[((v3D0.w * 2) + 1)].a[0].f = verts.p[v3D0.w].a[0].f = (M(f32, v8, 0x1c) + (((M(f32, v8, 0x10) * 1.3f) * v3D8) * M(f32, v8, 0x30)));
                verts.v[((v3D0.w * 2) + 1)].a[2].f = verts.p[v3D0.w].a[2].f = (M(f32, v8, 0x24) + (((M(f32, v8, 0x10) * 1.3f) * v3DC) * M(f32, v8, 0x30)));
                verts.v[((v3D0.w * 2) + 1)].a[1].f = (M(f32, v8, 0x34) * 2e+02f);
                v3D0.w = (v3D0.w + 1);
            }
            v3B0 = v30;
            (*(s32 (**)(s32, s32))D_00100638)(((u8 *)v10), 34);
        }
        v4 = (v4 + 1);
        v8 = (v8 + 68);
    }
    v8 = (a0 + 8);
    v4 = 0;
    while (v4 < 12) {
        if ((*(s32 *)v8 <= 0) || (M(f32, v8, 0x28) <= 0.0f)) {
        } else {
            v3D4.w = 0;
            while (v3D4.w < 17) {
                v3D0.w = 0xffffff;
                v3D0.sb[3] = ((s32)(M(f32, v8, 0x28) * 64.0f));
                verts.p[v3D4.w].a[5].w = v3D0.w;
                v3DC = (*(f32 (**)(s32))D_00100A44)((v3D4.w * 0x1000));
                v3D8 = (*(f32 (**)(s32))D_00100598)((v3D4.w * 0x1000));
                verts.v[((v3D4.w * 2) + 1)].a[0].f = verts.p[v3D4.w].a[0].f = (M(f32, v8, 0x1c) + (((M(f32, v8, 0x10) * 1.05f) * v3DC) * M(f32, v8, 0x38)));
                verts.v[((v3D4.w * 2) + 1)].a[2].f = verts.p[v3D4.w].a[2].f = (M(f32, v8, 0x24) + (((M(f32, v8, 0x10) * 1.05f) * v3D8) * M(f32, v8, 0x38)));
                verts.v[((v3D4.w * 2) + 1)].a[1].f = (M(f32, v8, 0x3c) * 6e+02f);
                v3D4.w = (v3D4.w + 1);
            }
            v3B0 = v30;
            (*(s32 (**)(s32, s32))D_00100638)(((u8 *)v10), 34);
        }
        v4 = (v4 + 1);
        v8 = (v8 + 68);
    }
    (*(s32 (**)(void))D_00100634)();
    (*(s32 (**)(s32, s32))D_00100588)(0, 8);
    (*(s32 (**)(s32, s32))D_00100588)(1, 6);
    (*(s32 (**)(s32))D_00100A24)(0);
    if (M(s32, a0, 0x4)) {
        v3D0.w = (a0 + 8);
        v3D4.w = 0;
        while (v3D4.w < 12) {
            if (M(s32, v3D0.w, 0x40)) {
                func_01562A08(M(s32, v3D0.w, 0x40));
            }
            v3D4.w = (v3D4.w + 1);
            v3D0.w = (v3D0.w + 68);
        }
    } else {
        (*(s32 (**)(s32))D_0010063C)(1);
        v3D0.w = (a0 + 8);
        v440[0] = 0.25f;
        v440[1] = -1.0f;
        v440[2] = -1.0f;
        v3E0[3] = v408 = 0.0f;
        v424 = 1.0f;
        v3F0 = 0;
        v40C = v428 = 1.0f;
        v3D4.w = 0;
        while (v3D4.w < 12) {
            if ((*(s32 *)v3D0.w <= 0) || (M(f32, v3D0.w, 0x8) <= 0.0f)) {
            } else {
                v400 = v41C = M(f32, v3D0.w, 0x20);
                v3E0[0] = M(f32, v3D0.w, 0x1c);
                v3E0[2] = M(f32, v3D0.w, 0x24);
                v418 = (M(f32, v3D0.w, 0x1c) + ((*(f32 (**)(s32))D_00100A44)(M(s32, v3D0.w, 0x18)) * M(f32, v3D0.w, 0x10)));
                v420 = (M(f32, v3D0.w, 0x24) + ((*(f32 (**)(s32))D_00100598)(M(s32, v3D0.w, 0x18)) * M(f32, v3D0.w, 0x10)));
                v8 = 1;
                while (v8 < 5) {
                    v3E0[1] = (M(f32, v3D0.w, 0x20) + M(f32, v3D0.w, 0x14));
                    v3FC = v418;
                    v404 = v420;
                    v418 = (M(f32, v3D0.w, 0x1c) + ((*(f32 (**)(s32))D_00100A44)((s32)((u8 *)&((struct { u8 b[0x4000]; } *)(M(s32, v3D0.w, 0x18)))[v8])) * M(f32, v3D0.w, 0x10)));
                    v420 = (M(f32, v3D0.w, 0x24) + ((*(f32 (**)(s32))D_00100598)((s32)((u8 *)&((struct { u8 b[0x4000]; } *)(M(s32, v3D0.w, 0x18)))[v8])) * M(f32, v3D0.w, 0x10)));
                    func_015621D8(((u8 *)v3E0), ((u8 *)v440), M(f32, v3D0.w, 0x8), M(f32, v3D0.w, 0xc));
                    v3E0[1] = (M(f32, v3D0.w, 0x20) - M(f32, v3D0.w, 0x14));
                    func_015621D8(((u8 *)v3E0), ((u8 *)v440), M(f32, v3D0.w, 0x8), M(f32, v3D0.w, 0xc));
                    v8 = (v8 + 1);
                }
            }
            v3D4.w = (v3D4.w + 1);
            v3D0.w = (v3D0.w + 68);
        }
        (*(s32 (**)(void))D_00100634)();
    }
}
