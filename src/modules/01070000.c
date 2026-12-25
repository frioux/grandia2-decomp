#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01070068();
extern s32 func_01070108();

void func_01070000(s32 a0) {
    M(s32, a0, 0x18) = func_01070068;
    M(s32, a0, 0x14) = func_01070108;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 19;
    M(s32, a0, 0x2c) = 7;
}
