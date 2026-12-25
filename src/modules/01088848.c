#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

void func_01088848(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(s32, a1, 0x4) = 32;
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x58) = (((*(f32 (**)(s32))D_00100598)(((M(s32, a1, 0x4)) * 0x200)) * 1e+02f) + 3.4e+02f);
    if (M(s32, a1, 0x4) > 0) {
        M(s32, a1, 0x4)--;
    }
}
