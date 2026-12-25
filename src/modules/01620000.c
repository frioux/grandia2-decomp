#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_01620078();
extern s32 func_016214A0(s32, s32);

s32 func_01620000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0xcbc);
    v4 = M(s32, a0, 0x14);
    func_016214A0(v4, a0);
    return func_01620078;
}
