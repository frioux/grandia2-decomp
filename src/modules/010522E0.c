#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081D8[];

void func_010522E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 232);
    vC = 0;
    while (vC < 12) {
        if (*(f32 *)v8 <= 0.0f) {
        } else if (0.0f < M(f32, v8, 0x1c)) {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + (M(f32, v8, 0x10) * M(f32, v8, 0x1c)));
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + (M(f32, v8, 0x14) * M(f32, v8, 0x1c)));
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + (M(f32, v8, 0x18) * M(f32, v8, 0x1c)));
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) - 0.02f);
            if (1.25f < M(f32, v8, 0x1c)) {
                M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 1.25f);
            } else {
                M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 0.125f);
            }
            if (M(f32, v8, 0x1c) <= 0.0f) {
                M(f32, v8, 0x14) = 1.5f;
            }
        } else if (0.0f < M(f32, v8, 0x24)) {
            M(f32, v8, 0x24) = (M(f32, v8, 0x24) - 0.125f);
            if (M(f32, v8, 0x24) <= 0.0f) {
                (*(s32 (**)(s32))D_001081D8)(M(s32, v8, 0x20));
            }
        } else {
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x14));
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) - 0.25f);
            *(f32 *)v8 = (*(f32 *)v8 - 0.020833334f);
        }
        vC = (vC + 1);
        v8 = (v8 + 40);
    }
}
