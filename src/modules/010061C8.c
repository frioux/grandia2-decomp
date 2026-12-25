#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];

void func_010061C8(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3e+02f;
        M(f32, a0, 0x34) = (M(f32, M(s32, a1, 0xc), 0x80) + ((*(f32 (**)(s32))D_00100A44)(M(s32, M(s32, a1, 0xc), 0xa8)) * M(f32, M(s32, a1, 0xc), 0x70)));
        M(f32, a0, 0x3c) = (M(f32, M(s32, a1, 0xc), 0x88) + ((*(f32 (**)(s32))D_00100598)(M(s32, M(s32, a1, 0xc), 0xa8)) * M(f32, M(s32, a1, 0xc), 0x70)));
        M(f32, a0, 0x38) = 1.7e+02f;
        M(s32, a0, 0x4c) = 0x5000;
        M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1800);
        M(s32, a0, 0x54) = -0x1800;
        M(s32, a1, 0x8)++;
    }
}
