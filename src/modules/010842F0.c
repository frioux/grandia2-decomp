#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108140[];

void func_010842F0(s32 a0) {
    s32 v4;
    v4 = (a0 + 28);
    M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.16666667f);
    M(s32, v4, 0x1c) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65536.0f));
    (*(s32 (**)(s32, s32))D_00108140)(0x3ad, (v4 + 16));
}
