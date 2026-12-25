#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100478[];
extern u8 D_001004D8[];
extern u8 D_001004DC[];
extern u8 D_001004E0[];

void func_01493738(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x3e1c);
    (*(s32 (**)(f32, f32, f32))D_001004DC)(1.0f, 1.0f, 1.0f);
    (*(s32 (**)(f32, f32))D_001004E0)(0.0f, 1.0f);
    (*(s32 (**)(f32, f32, f32))D_001004D8)(0.0f, 1.0f, 0.0f);
    v8 = 0;
    while (v8 < 240) {
        if (0.0f < *(f32 *)v4) {
            M(f32, M(s32, a0, 0x4c), 0x8) = M(f32, v4, 0x4);
            M(f32, M(s32, a0, 0x4c), 0xc) = M(f32, v4, 0x8);
            M(f32, M(s32, a0, 0x4c), 0x10) = M(f32, v4, 0xc);
            M(s32, M(s32, a0, 0x4c), 0x14) = M(s32, v4, 0x1c);
            M(s32, M(s32, a0, 0x4c), 0x18) = M(s32, v4, 0x20);
            M(s32, M(s32, a0, 0x4c), 0x1c) = M(s32, v4, 0x24);
            M(f32, M(s32, a0, 0x4c), 0x20) = M(f32, M(s32, a0, 0x4c), 0x24) = M(f32, M(s32, a0, 0x4c), 0x28) = *(f32 *)v4;
            (*(s32 (**)(s32))D_00100478)(M(s32, a0, 0x4c));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 52);
    }
}
