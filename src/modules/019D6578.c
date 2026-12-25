#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_019D6578(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 36);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x8) = 0;
    M(f32, v8, 0x10) = 1.0f;
    M(f32, M(s32, v4, 0x8), 0x8) = M(f32, M(s32, v4, 0xc), 0x8) = M(f32, M(s32, v4, 0x8), 0xc) = M(f32, M(s32, v4, 0xc), 0xc) = M(f32, M(s32, v4, 0x8), 0x10) = M(f32, M(s32, v4, 0xc), 0x10) = 0.0f;
}
