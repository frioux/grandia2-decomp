#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100618[];
extern u8 D_01445480[];

void func_01440B00(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    v28 = (a1 + 208);
    v2C = D_01445480;
    v24 = 0;
    v1C = v20 = ((((f32)(32 - (M(s32, a0, 0x4)))) * 0.015625f) + 0.5f);
    v10 = M(f32, a0, 0x8);
    v14 = M(f32, a0, 0xc);
    v18 = M(f32, a0, 0x10);
    (*(s32 (**)(s32, s32, s32))D_00100618)(((u8 *)&v10), ((M(s32, a0, 0x4)) / 2), 48);
}
