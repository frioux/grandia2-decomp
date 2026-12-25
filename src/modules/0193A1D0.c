#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108114[];

void func_0193A1D0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a0, 0x118);
    vC = (v8 + 0x194);
    v10 = 0;
    while (v10 < 64) {
        if (*(s32 *)vC <= 0) break;
        v10 = (v10 + 1);
        vC = (vC + 24);
    }
    if (v10 >= 64) return;
    *(s32 *)vC = 1;
    M(s32, vC, 0x4) = 0;
    M(s32, vC, 0x8) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 15.0f));
    v10 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, a1);
    M(f32, vC, 0xc) = *(f32 *)v10;
    M(f32, vC, 0x10) = M(f32, v10, 0x4);
    M(f32, vC, 0x14) = M(f32, v10, 0x8);
}
