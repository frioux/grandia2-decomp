#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081E8[];

void func_018791A0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 0x1a4);
    if (*(f32 *)v8 <= 0.0f) return;
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, v4, 0xc), 0, 6);
    M(s32, v8, 0x10)++;
    if (M(s32, v8, 0x10) >= 64) {
        *(s32 *)v8 = 0;
    }
}
