#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_01690B28();

s32 func_01690000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x176c);
    v4 = M(s32, a0, 0x14);
    return func_01690B28;
}
