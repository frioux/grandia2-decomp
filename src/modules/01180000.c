#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01180050();
extern s32 func_011800B8();

void func_01180000(s32 a0) {
    M(s32, a0, 0x18) = func_01180050;
    M(s32, a0, 0x14) = func_011800B8;
    M(s32, a0, 0x1c) = 0;
}
