#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];

void func_0100ACF8(s32 a0, s32 a1) {
    s32 v8;
    v8 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1);
    M(f32, a0, 0x34) = *(f32 *)v8;
    M(f32, a0, 0x38) = M(f32, v8, 0x4);
    M(f32, a0, 0x3c) = M(f32, v8, 0x8);
    M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 3.0f);
}
