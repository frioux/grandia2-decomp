#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

s32 func_01241DC0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    v18 = 0;
    v1C = a3;
    v10 = a2;
    v14 = (a2 + (a3 * 16));
    while (((u32)v10 < v14)) {
        if (0.0f < M(f32, v10, 0xc)) {
            M(f32, v10, 0xc) = (M(f32, v10, 0xc) - 0.03125f);
        } else if ((((M(s32, a1, 0x204c)) & 1) && (v18 <= 0))) {
            *(f32 *)v10 = (M(f32, a1, 0x14) + (M(f32, a1, 0x20) * M(f32, a1, 0x34)));
            M(f32, v10, 0x4) = (M(f32, a1, 0x18) + (M(f32, a1, 0x24) * M(f32, a1, 0x34)));
            M(f32, v10, 0x8) = (M(f32, a1, 0x1c) + (M(f32, a1, 0x28) * M(f32, a1, 0x34)));
            M(f32, v10, 0xc) = M(f32, a1, 0x3c);
            v18 = (v18 + 1);
        } else {
            v1C = (v1C - 1);
        }
        v10 = (v10 + 16);
    }
    return v1C;
}
