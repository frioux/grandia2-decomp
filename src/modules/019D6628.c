#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081E8[];

void func_019D6628(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 36);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.03125f);
        if (1.0f <= M(f32, v8, 0x8)) {
            M(f32, v8, 0x8) = 1.0f;
            M(s32, v8, 0x4) = 0;
            (*(s32 *)v8)++;
        }
        break;
    case 2:
        break;
    case 3:
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) - 0.0052083335f);
        if (M(f32, v8, 0x10) <= 0.5f) {
            (*(s32 *)v8)++;
        }
        break;
    case 4:
        break;
    case 5:
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + 0.015625f);
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.015625f);
        if (M(f32, v8, 0x8) <= 0.0f) {
            *(s32 *)v8 = 0;
        }
        break;
    }
    M(s32, v8, 0xc) = ((M(s32, v8, 0xc)) - 0x276);
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0x8), 0, 4);
    M(s32, v8, 0x4)++;
}
