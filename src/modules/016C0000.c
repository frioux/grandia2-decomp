#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_016C0C00();

s32 func_016C0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x971c);
    v4 = M(s32, a0, 0x14);
    return func_016C0C00;
}
