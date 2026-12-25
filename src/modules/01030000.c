#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01030070();
extern s32 func_010300D8();
extern s32 func_01031B50();

void func_01030000(s32 a0) {
    M(s32, a0, 0x18) = func_01030070;
    M(s32, a0, 0x14) = func_01031B50;
    M(s32, a0, 0x1c) = func_010300D8;
    M(s32, a0, 0x28) = 24;
    M(s32, a0, 0x2c) = 25;
}
