#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];

void func_01612850(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 128.0f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + ((*(f32 (**)(s32))D_00100A44)(M(s32, M(s32, a1, 0xc), 0xa8)) * 4e+01f));
        M(f32, a0, 0x38) = 1.4e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + ((*(f32 (**)(s32))D_00100598)(M(s32, M(s32, a1, 0xc), 0xa8)) * 4e+01f));
        M(s32, a0, 0x4c) = 0x2800;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0xa000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
