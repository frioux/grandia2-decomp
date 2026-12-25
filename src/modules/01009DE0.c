#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01009DE0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 68);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    M(f32, M(s32, v4, 0x34), 0x8) = M(f32, M(s32, v4, 0x3c), 0x8) = M(f32, a0, 0x80);
    M(f32, M(s32, v4, 0x34), 0xc) = M(f32, M(s32, v4, 0x3c), 0xc) = M(f32, a0, 0x84);
    M(f32, M(s32, v4, 0x34), 0x10) = M(f32, M(s32, v4, 0x3c), 0x10) = M(f32, a0, 0x88);
    M(s32, M(s32, v4, 0x34), 0x18) = M(s32, M(s32, v4, 0x3c), 0x18) = M(s32, a0, 0xa8);
}
