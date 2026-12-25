#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081E8[];

void func_01009EC0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 68);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.0625f);
        if (1.0f <= M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
            (*(s32 *)v8)++;
            M(s32, v8, 0xc) = 0;
        }
        if (0.75f <= M(f32, v8, 0x4)) {
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.015625f);
        }
        break;
    case 2:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.015625f);
        if (1.0f < M(f32, v8, 0x8)) {
            M(f32, v8, 0x8) = 1.0f;
        }
        M(s32, v8, 0xc)++;
        if (M(s32, v8, 0xc) >= 97) {
            (*(s32 *)v8)++;
        }
        if (M(s32, v8, 0xc) == 64) {
            M(f32, a0, 0x3c) = 0.5f;
        }
        break;
    case 3:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.03125f);
        if (M(f32, v8, 0x4) <= 0.0f) {
            M(s32, v8, 0x4) = 0;
            *(s32 *)v8 = 0;
        }
        M(f32, v8, 0x8) = M(f32, v8, 0x4);
        M(s32, v8, 0xc)++;
        break;
    }
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0x34), 0, 4);
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0x3c), 0, 2);
}
