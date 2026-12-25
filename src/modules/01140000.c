#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01140058();
extern s32 func_011400A0();
extern s32 func_011400D8();

void func_01140000(s32 a0) {
    M(s32, a0, 0x18) = func_01140058;
    M(s32, a0, 0x1c) = func_011400A0;
    M(s32, a0, 0x14) = func_011400D8;
}
