#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];

void func_01062E90(s32 a0, s32 a1) {
    s32 v8;
    v8 = ((M(s32, a1, 0xc)) + 128);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 2.8e+02f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + ((*(f32 (**)(s32))D_00100A44)(M(s32, M(s32, a1, 0xc), 0xa8)) * 1e+02f));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + ((*(f32 (**)(s32))D_00100598)(M(s32, M(s32, a1, 0xc), 0xa8)) * 1e+02f));
        M(s32, a0, 0x4c) = 0x3200;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x6200) & 0xffff);
        M(s32, a0, 0x54) = 0x400;
        M(s32, a1, 0x8)++;
    }
}
