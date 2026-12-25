#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01080060();
extern s32 func_010800C8();

void func_01080000(s32 a0) {
    M(s32, a0, 0x18) = func_01080060;
    M(s32, a0, 0x14) = func_010800C8;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 28;
    M(s32, a0, 0x2c) = 0;
}
