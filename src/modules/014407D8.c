#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_014407D8(s32 a0) {
    M(f32, a0, 0x8) = (M(f32, a0, 0x8) + M(f32, a0, 0x14));
    M(f32, a0, 0xc) = (M(f32, a0, 0xc) + M(f32, a0, 0x18));
    M(f32, a0, 0x10) = (M(f32, a0, 0x10) + M(f32, a0, 0x1c));
    M(s32, a0, 0x4)++;
    if (M(s32, a0, 0x4) >= 32) {
        *(s32 *)a0 = 0;
    }
}
