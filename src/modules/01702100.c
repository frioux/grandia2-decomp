#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A4C[];

void func_01702100(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    f32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    f32 v40;
    if (!(M(s32, a1, 0x8))) {
        v8 = ((M(s32, a1, 0xc)) + 0x108);
        vC = M(s32, v8, 0x4);
        v18 = 0;
        v14 = 0;
        v10 = (vC + 0x16c);
        while (v14 < M(s32, vC, 0x160)) {
            if (!v18) {
                v1C = v24 = M(f32, v10, 0x10);
                v20 = v28 = M(f32, v10, 0x18);
                v18 = (v18 + 1);
            } else {
                if (M(f32, v10, 0x10) < v1C) {
                    v1C = M(f32, v10, 0x10);
                } else if (M(f32, v10, 0x10) > v24) {
                    v24 = M(f32, v10, 0x10);
                }
                if (M(f32, v10, 0x18) < v20) {
                    v20 = M(f32, v10, 0x18);
                } else if (M(f32, v10, 0x18) > v28) {
                    v28 = M(f32, v10, 0x18);
                }
            }
            v14 = (v14 + 1);
            v10 = (v10 + 0x142c);
        }
        v2C = ((v1C + v24) * 0.5f);
        v30 = ((v20 + v28) * 0.5f);
        v40 = 0;
        v14 = 0;
        v10 = (vC + 0x16c);
        while (v14 < M(s32, vC, 0x160)) {
            v34 = (M(f32, v10, 0x10) - v2C);
            v38 = (M(f32, v10, 0x18) - v30);
            v3C = ((v34 * v34) + (v38 * v38));
            if (v3C > v40) {
                v40 = v3C;
            }
            v14 = (v14 + 1);
            v10 = (v10 + 0x142c);
        }
        v40 = (*(f32 (**)(f32))D_00100A4C)(v40);
        M(f32, a0, 0x58) = ((v40 / 9e+02f) * 1.8e+03f);
        M(f32, a0, 0x34) = v2C;
        M(f32, a0, 0x38) = 1.5e+02f;
        M(f32, a0, 0x3c) = v30;
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
