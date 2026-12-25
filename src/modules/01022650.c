#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_010223A0(s32);
extern s32 func_010229E0(s32);

void func_01022650(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 116);
    *(f32 *)v8 = 0.5f;
    M(s32, v8, 0xc) = 0;
    M(f32, v8, 0x8) = 0.3f;
    M(f32, v8, 0x4) = 1.0f;
    M(f32, v8, 0x10) = M(f32, v4, 0x38);
    M(f32, v8, 0x14) = M(f32, v4, 0x3c);
    M(f32, v8, 0x18) = M(f32, v4, 0x40);
    func_010223A0(a0);
    func_010229E0(a0);
}
