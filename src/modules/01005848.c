#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];
extern u8 D_0010805C[];
extern s32 func_01005940();

void func_01005848(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    }
    M(s32, a1, 0x4)++;
    M(f32, a0, 0x58) = (((*(f32 (**)(s32))D_00100A44)(((M(s32, a1, 0x4)) * 0x2aa)) * 4e+02f) + 3.3e+02f);
    if (M(s32, a1, 0x4) >= 24) {
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 48, M(s32, a1, 0xc), func_01005940);
    }
}
