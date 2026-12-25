#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010806C[];

void func_01036B40(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0xe28);
    if (*(f32 *)v8 <= 0.0f) return;
    M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x14));
    M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
    M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
    if (1.0f <= *(f32 *)v8) {
        M(s32, v8, 0x4)--;
        if (M(s32, v8, 0x4) <= 0) {
            (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
            *(f32 *)v8 = (*(f32 *)v8 - 0.020833334f);
        }
    } else {
        *(f32 *)v8 = (*(f32 *)v8 - 0.020833334f);
    }
}
