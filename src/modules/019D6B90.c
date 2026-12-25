#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081E8[];

void func_019D6B90(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 68);
    if (M(s32, v4, 0x38) <= 0) return;
    switch (M(s32, v4, 0x38)) {
    case 1:
        M(f32, v4, 0x40) = (M(f32, v4, 0x40) + 0.01171875f);
        M(f32, v4, 0x3c) = (M(f32, v4, 0x3c) + 0.015625f);
        if (1.0f <= M(f32, v4, 0x3c)) {
            M(f32, v4, 0x3c) = 1.0f;
            M(s32, v4, 0x38)++;
        }
        break;
    case 2:
        break;
    case 3:
        M(f32, v4, 0x40) = (M(f32, v4, 0x40) - 0.0125f);
        M(f32, v4, 0x3c) = (M(f32, v4, 0x3c) - 0.015625f);
        if (M(f32, v4, 0x3c) <= 0.0f) {
            M(s32, v4, 0x38) = 0;
        }
        break;
    }
    vC = 0;
    while (vC < 6) {
        *(s32 *)v8 = ((*(s32 *)v8) + 0xaaa);
        vC = (vC + 1);
        v8 = (v8 + 12);
    }
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0x10), 0, -4);
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0x14), 0, -2);
}
