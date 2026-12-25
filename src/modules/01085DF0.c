#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern s32 func_01085EB8();

void func_01085DF0(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 8e+02f;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    }
    M(s32, a1, 0x4)++;
    if (M(s32, a1, 0x4) >= 24) {
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 96, M(s32, a1, 0xc), func_01085EB8);
    }
}
