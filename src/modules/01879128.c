#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01879128(s32 a0) {
    s32 v4;
    v4 = ((M(s32, a0, 0x118)) + 0x1a4);
    *(f32 *)v4 = 1.0f;
    M(f32, v4, 0x4) = M(f32, a0, 0x80);
    M(s32, v4, 0x8) = 0;
    M(f32, v4, 0xc) = M(f32, a0, 0x88);
    M(s32, v4, 0x10) = 0;
}
