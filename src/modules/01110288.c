#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_011118B0();
extern s32 func_01111E08();

void func_01110288(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0x238);
    *(s32 *)v4 = 0;
    v8 = 0;
    while (v8 < 16) {
        ((struct { u8 pad[56]; struct { s32 a; u8 p[28]; } e[1]; } *)v4)->e[v8].a = 0;
        v8 = (v8 + 1);
    }
    M(s32, a0, 0xf4) = func_011118B0;
    M(s32, a0, 0xfc) = func_01111E08;
}
