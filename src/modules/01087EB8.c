#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];

void func_01087EB8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 32);
    vC = 0;
    while (vC < 4) {
        if (*(f32 *)v8 <= 0.0f) goto L107;
        if (M(f32, v8, 0x4) < 1.0f) {
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 6.25f);
            if (M(s32, v8, 0x8) < 8) {
                *(f32 *)v8 = M(f32, v8, 0x4) = (*(f32 (**)(s32))D_00100A44)(((M(s32, v8, 0x8)) * 0x800));
            } else {
                *(f32 *)v8 = M(f32, v8, 0x4) = 1.0f;
                if (vC == 3) {
                    M(s32, v4, 0x1c) = 0;
                }
            }
        } else {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.001953125f);
            if (!(M(s32, v4, 0x1c))) {
                M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.0078125f);
                *(f32 *)v8 = (*(f32 *)v8 - 0.03125f);
            }
        }
        M(s32, v8, 0x8)++;
        L107:;
        vC = (vC + 1);
        v8 = (v8 + 36);
    }
}
