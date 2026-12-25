#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_001082F8[];

void func_010539F8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 0x140);
    vC = ((*(s32 *)D_001082F8) + ((M(s32, a0, 0x58)) * 0x254));
    *(s32 *)v8 = 1;
    M(s32, v8, 0x14) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
    M(f32, v8, 0x18) = 1e+01f;
    M(f32, v8, 0x1c) = 2e+01f;
    M(f32, v8, 0x20) = 0.030000001f;
    M(f32, v8, 0x24) = 1.0f;
    M(f32, v8, 0x28) = -1.0f;
}
