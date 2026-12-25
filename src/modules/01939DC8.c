#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01939DC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 244);
    vC = 0;
    while (vC < 10) {
        *(s32 *)v8 = 1;
        M(s32, v8, 0xc) = 0;
        M(s32, v8, 0x8) = (vC * 0x1999);
        vC = (vC + 1);
        v8 = (v8 + 16);
    }
    M(f32, M(s32, v4, 0xc), 0x8) = M(f32, a0, 0x80);
    M(s32, M(s32, v4, 0xc), 0xc) = 0;
    M(f32, M(s32, v4, 0xc), 0x10) = M(f32, a0, 0x88);
}
