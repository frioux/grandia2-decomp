#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001082F8[];

void func_01600550(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    M(s32, a1, 0x150) = 0;
    M(s32, a1, 0x154) = 0;
    M(s32, a1, 0x158) = 0;
    M(s32, a1, 0x15c) = 0;
    M(s32, a1, 0x160) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65536.0f));
    M(f32, a1, 0x164) = (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x70) * 2.5f);
    M(f32, a1, 0x168) = 1.0f;
    v10 = 0;
    while (v10 < 2) {
        ((struct { u8 pad[0x16c]; struct { s32 a; } e[1]; } *)a1)->e[v10].a = -1;
        v10 = (v10 + 1);
    }
    v8 = (a1 + 0x174);
    vC = (a1 + 0xa74);
    while (((u32)v8 < vC)) {
        *(s32 *)v8 = 48;
        v8 = (v8 + 16);
    }
    M(s32, a1, 0xa74) = 0;
    M(s32, a1, 0xa78) = -1;
    M(s32, a1, 0xa7c) = -1;
    M(s32, a1, 0xa80) = -1;
}
