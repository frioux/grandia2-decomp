#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_018771A0(s32 a0) {
    s32 v4;
    v4 = ((M(s32, a0, 0x118)) + 16);
    *(s32 *)v4 = 1;
    M(s32, v4, 0x4) = 0;
}
