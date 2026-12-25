#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];
extern u8 D_001082F8[];
extern u8 D_00108338[];

void func_014800A8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    M(s32, a1, 0x28) = 0;
    M(s32, a1, 0x2c) = 0;
    M(s32, a1, 0x34) = 64;
    vC = (a1 + 0x1938);
    v8 = (a1 + 56);
    while (((u32)v8 < vC)) {
        *(s32 *)v8 = 0;
        v8 = (v8 + 100);
    }
    M(s32, a1, 0x1a28) = 0;
    v10 = *(s32 *)(*(s32 *)D_00108338);
    vC = *(s32 *)D_001082F8;
    while (v10) {
        if (v10 & 1) {
            ((struct { u8 pad[0x1938]; struct { s32 a; u8 p[16]; } e[1]; } *)a1)->e[M(s32, a1, 0x1a28)].a = vC;
            v8 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)vC, 1);
            ((struct { u8 pad[0x193c]; struct { f32 a; u8 p[16]; } e[1]; } *)a1)->e[M(s32, a1, 0x1a28)].a = *(f32 *)v8;
            ((struct { u8 pad[0x1940]; struct { f32 a; u8 p[16]; } e[1]; } *)a1)->e[M(s32, a1, 0x1a28)].a = (M(f32, v8, 0x4) + 5e+01f);
            ((struct { u8 pad[0x1944]; struct { f32 a; u8 p[16]; } e[1]; } *)a1)->e[M(s32, a1, 0x1a28)].a = M(f32, v8, 0x8);
            ((struct { u8 pad[0x1948]; struct { f32 a; u8 p[16]; } e[1]; } *)a1)->e[M(s32, a1, 0x1a28)].a = ((M(f32, vC, 0x70) * 2.0f) * (M(f32, vC, 0x70) * 2.0f));
            M(s32, a1, 0x1a28)++;
        }
        v10 = ((u32)v10 >> 1);
        vC = (vC + 0x254);
    }
    M(f32, a1, 0x1a2c) = (((f32)(M(s32, a1, 0x1a28))) / 8.0f);
}
