#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100618[];
extern u8 D_01495AF0[];

void func_01492B70(s32 a0) {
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
    v4 = (a0 + 0x61c);
    v28 = (a0 + 0x1e4);
    v2C = D_01495AF0;
    v24 = 0;
    v1C = v20 = 1.0f;
    v8 = 0;
    while (v8 < 0x140) {
        if (*(s32 *)v4 >= 0) {
            v10 = M(f32, v4, 0x4);
            v14 = M(f32, v4, 0x8);
            v18 = M(f32, v4, 0xc);
            (*(s32 (**)(s32, s32, s32))D_00100618)(((u8 *)&v10), *(s32 *)v4, 48);
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
