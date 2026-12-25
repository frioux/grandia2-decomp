#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100618[];
extern u8 D_00100980[];
extern u8 D_01495D70[];

void func_01492700(s32 a0) {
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
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    v4 = (a0 + 0x21c);
    v28 = (a0 + 92);
    v2C = D_01495D70;
    v20 = 1.0f;
    v8 = 0;
    while (v8 < 32) {
        if (0.0f < *(f32 *)v4) {
            v24 = ((v8 * 0x3157) & 0xffff);
            v1C = M(f32, v4, 0x1c);
            v10 = M(f32, v4, 0x4);
            v14 = M(f32, v4, 0x8);
            v18 = M(f32, v4, 0xc);
            v34 = v38 = v3C = 1.0f;
            v30 = *(f32 *)v4;
            (*(s32 (**)(s32))D_00100980)(((u8 *)&v30));
            (*(s32 (**)(s32, s32, s32))D_00100618)(((u8 *)&v10), 0, 51);
            v30 = v34 = v38 = v3C = 1.0f;
            (*(s32 (**)(s32))D_00100980)(((u8 *)&v30));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
