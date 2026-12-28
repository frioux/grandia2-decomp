#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100478[];
extern u8 D_00100588[];
extern u8 D_00100598[];
extern u8 D_00100634[];
extern u8 D_00100638[];
extern u8 D_0010063C[];
extern u8 D_0010066C[];
extern u8 D_00100670[];
extern u8 D_00100A14[];
extern u8 D_00100A24[];
extern u8 D_00100A44[];
extern u8 D_00108114[];

#define v10 ((u8 *)&verts + 0)
#define v14 ((u8 *)&verts + 4)
#define v18 ((u8 *)&verts + 8)
#define v1C ((u8 *)&verts + 12)
#define v20 ((u8 *)&verts + 16)
#define v24 ((u8 *)&verts + 20)
#define v28 ((u8 *)&verts + 24)
#define v30 (*(f32 *)((u8 *)&verts + 32))
#define v730 (*(f32 *)((u8 *)&verts + 1824))

void func_0187F118(s32 a0) {
    s32 v4;
    s32 v8;
    union {
        struct { union { u32 w; f32 f; } a[7]; } v[66];
        struct { union { u32 w; f32 f; } a[14]; } p[33];
    } verts;
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v750;
    f32 v754;
    f32 v758;
    v4 = M(s32, a0, 0x118);
    (*(s32 (**)(void))D_0010066C)();
    (*(s32 (**)(s32))D_00100A14)((v4 + 12));
    (*(s32 (**)(s32))D_00100A24)(0);
    (*(s32 (**)(s32, s32))D_00100588)(0, 8);
    (*(s32 (**)(s32, s32))D_00100588)(1, 10);
    (*(s32 (**)(s32))D_0010063C)(1);
    v8 = 0;
    while (v8 < 33) {
        verts.p[v8].a[1].w = 0;
        verts.p[v8].a[3].f = verts.v[((v8 * 2) + 1)].a[3].f = (((f32)v8) / 3.2f);
        verts.v[((v8 * 2) + 1)].a[5].w = 0xffffff;
        verts.p[v8].a[6].w = 0xa0a0a0;
        verts.v[((v8 * 2) + 1)].a[6].w = 0;
        v8 = (v8 + 1);
    }
    v8 = 0;
    while (v8 < 33) {
        verts.p[v8].a[4].f = M(f32, v4, 0x30);
        verts.v[((v8 * 2) + 1)].a[4].f = (M(f32, v4, 0x30) + 1.0f);
        v750.w = 0xffffff;
        v750.sb[3] = ((s32)(M(f32, v4, 0x2c) * 1.6e+02f));
        verts.p[v8].a[5].w = v750.w;
        v754 = (*(f32 (**)(s32))D_00100A44)((v8 * 0x800));
        v758 = (*(f32 (**)(s32))D_00100598)((v8 * 0x800));
        v750.w = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 1);
        verts.v[((v8 * 2) + 1)].a[0].f = verts.p[v8].a[0].f = (*(f32 *)v750.w + ((v754 * 6.5e+02f) * M(f32, v4, 0x34)));
        verts.v[((v8 * 2) + 1)].a[2].f = verts.p[v8].a[2].f = (M(f32, v750.w, 0x8) + ((v758 * 6.5e+02f) * M(f32, v4, 0x34)));
        verts.v[((v8 * 2) + 1)].a[1].f = (M(f32, v4, 0x38) * 6e+02f);
        v8 = (v8 + 1);
    }
    v730 = v30;
    (*(s32 (**)(s32, s32))D_00100638)(((u8 *)v10), 66);
    v8 = 0;
    while (v8 < 33) {
        verts.p[v8].a[3].f = verts.v[((v8 * 2) + 1)].a[3].f = (((f32)v8) / 2.0f);
        v8 = (v8 + 1);
    }
    v8 = 0;
    while (v8 < 33) {
        verts.p[v8].a[4].f = M(f32, v4, 0x40);
        verts.v[((v8 * 2) + 1)].a[4].f = (M(f32, v4, 0x40) + 1.0f);
        v750.w = 0xffffff;
        v750.sb[3] = ((s32)(M(f32, v4, 0x3c) * 1.6e+02f));
        verts.p[v8].a[5].w = v750.w;
        v758 = (*(f32 (**)(s32))D_00100A44)((v8 * 0x800));
        v754 = (*(f32 (**)(s32))D_00100598)((v8 * 0x800));
        v750.w = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 1);
        verts.v[((v8 * 2) + 1)].a[0].f = verts.p[v8].a[0].f = (*(f32 *)v750.w + ((v758 * 6.5e+02f) * M(f32, v4, 0x44)));
        verts.v[((v8 * 2) + 1)].a[2].f = verts.p[v8].a[2].f = (M(f32, v750.w, 0x8) + ((v754 * 6.5e+02f) * M(f32, v4, 0x44)));
        verts.v[((v8 * 2) + 1)].a[1].f = (M(f32, v4, 0x48) * 8e+02f);
        v8 = (v8 + 1);
    }
    v730 = v30;
    (*(s32 (**)(s32, s32))D_00100638)(((u8 *)v10), 66);
    (*(s32 (**)(void))D_00100634)();
    (*(s32 (**)(s32, s32))D_00100588)(0, 8);
    (*(s32 (**)(s32, s32))D_00100588)(1, 6);
    (*(s32 (**)(void))D_00100670)();
    v750.w = (v4 + 76);
    v8 = 0;
    for (; v8 < 64; v8 = (v8 + 1), v750.w = (v750.w + 32)) {
        if (*(f32 *)v750.w <= 0.0f) continue;
        M(f32, M(s32, v4, 0x14), 0x8) = M(f32, v750.w, 0x4);
        M(f32, M(s32, v4, 0x14), 0xc) = M(f32, v750.w, 0x8);
        M(f32, M(s32, v4, 0x14), 0x10) = M(f32, v750.w, 0xc);
        M(s32, M(s32, v4, 0x14), 0x14) = M(s32, v750.w, 0x14);
        M(s32, M(s32, v4, 0x14), 0x18) = M(s32, v750.w, 0x18);
        M(s32, M(s32, v4, 0x14), 0x1c) = M(s32, v750.w, 0x1c);
        M(f32, M(s32, v4, 0x14), 0x20) = M(f32, M(s32, v4, 0x14), 0x24) = M(f32, M(s32, v4, 0x14), 0x28) = *(f32 *)v750.w;
        (*(s32 (**)(s32))D_00100478)(M(s32, v4, 0x14));
    }
}
