#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081E8[];

void func_018771E8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 16);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.05f);
        if (1.0f <= M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
            (*(s32 *)v8)++;
        }
        break;
    case 2:
        break;
    case 3:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.025f);
        if (M(f32, v8, 0x4) <= 0.0f) {
            M(s32, v8, 0x4) = 0;
            *(s32 *)v8 = 0;
            M(s32, a0, 0x104) = 0;
        }
        break;
    }
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0xc), 0, -5);
}
