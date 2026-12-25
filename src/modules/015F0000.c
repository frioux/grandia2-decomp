#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_015F0458();

s32 func_015F0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(68);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x1c) = 0;
    return func_015F0458;
}
