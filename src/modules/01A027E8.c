#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];

void func_01A027E8(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1.1e+03f;
        M(f32, a0, 0x34) = (M(f32, M(s32, a1, 0xc), 0x80) + ((*(f32 (**)(s32))D_00100A44)(M(s32, M(s32, a1, 0xc), 0xa8)) * 1.2e+03f));
        M(f32, a0, 0x38) = 3e+02f;
        M(f32, a0, 0x3c) = (M(f32, M(s32, a1, 0xc), 0x88) + ((*(f32 (**)(s32))D_00100598)(M(s32, M(s32, a1, 0xc), 0xa8)) * 1.2e+03f));
        M(s32, a0, 0x4c) = 0x2d00;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x7000) & 0xffff);
        M(s32, a0, 0x54) = -0xc00;
        M(s32, a1, 0x8)++;
    }
}
