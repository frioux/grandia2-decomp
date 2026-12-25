#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100AA4[];

void func_01653170(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    v10 = (M(f32, a0, 0x74) - M(f32, a0, 0x68));
    v14 = (M(f32, a0, 0x78) - M(f32, a0, 0x6c));
    v18 = (M(f32, a0, 0x7c) - M(f32, a0, 0x70));
    v20 = (M(f32, a0, 0x80) - M(f32, a0, 0x68));
    v24 = (M(f32, a0, 0x84) - M(f32, a0, 0x6c));
    v28 = (M(f32, a0, 0x88) - M(f32, a0, 0x70));
    M(f32, a0, 0x5c) = ((v14 * v28) - (v18 * v24));
    M(f32, a0, 0x60) = ((v18 * v20) - (v10 * v28));
    M(f32, a0, 0x64) = ((v10 * v24) - (v14 * v20));
    (*(s32 (**)(s32))D_00100AA4)((a0 + 92));
}
