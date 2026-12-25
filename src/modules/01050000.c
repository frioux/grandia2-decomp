#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01050060();
extern s32 func_010500C8();

void func_01050000(s32 a0) {
    M(s32, a0, 0x18) = func_01050060;
    M(s32, a0, 0x14) = func_010500C8;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 26;
    M(s32, a0, 0x2c) = 0;
}
