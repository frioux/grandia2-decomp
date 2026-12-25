#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100618[];
extern u8 D_00108314[];
extern u8 D_01452D50[];

void func_01452208(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    v4 = (a0 + 0x2f8);
    v28 = (a0 + 224);
    v2C = D_01452D50;
    v24 = (-(M(s32, *(s32 *)D_00108314, 0x34)));
    v1C = v20 = 1.0f;
    v8 = 0;
    while (v8 < 16) {
        if (0.0f < *(f32 *)v4) {
            v10 = M(f32, v4, 0x4);
            v14 = M(f32, v4, 0x8);
            v18 = M(f32, v4, 0xc);
            (*(s32 (**)(s32, s32, s32))D_00100618)(((u8 *)&v10), ((M(s32, v4, 0x10)) / 2), M(s32, v4, 0x14));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 24);
    }
}
