#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_01560458();

s32 func_01560000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x358);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x4) = 0;
    vC = (v4 + 8);
    v8 = 0;
    while (v8 < 12) {
        *(s32 *)vC = 0;
        M(s32, vC, 0x40) = 0;
        v8 = (v8 + 1);
        vC = (vC + 68);
    }
    return func_01560458;
}
