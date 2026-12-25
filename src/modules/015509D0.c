#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108114[];
extern u8 D_00108118[];
extern u8 D_0010811C[];
extern u8 D_001082F8[];

void func_015509D0(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    s32 v10;
    s32 v14;
    vC = (s32)((u8 *)&((struct { u8 pad[4]; struct { u8 b[64]; } e[1]; } *)a0)->e[a1]);
    v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[a1]);
    *(s32 *)vC = 1;
    M(s32, vC, 0x4) = a2;
    M(s32, vC, 0x8) = 0;
    M(f32, vC, 0xc) = 1.0f;
    M(f32, vC, 0x10) = (M(f32, v10, 0x70) * 2.0f);
    M(f32, vC, 0x14) = ((*(f32 (**)(s32))D_00108118)(a1) - (*(f32 (**)(s32))D_0010811C)(a1));
    M(s32, vC, 0x18) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65535.0f));
    v14 = (*(s32 (**)(s32, s32))D_00108114)(a1, 1);
    M(f32, vC, 0x1c) = *(f32 *)v14;
    M(f32, vC, 0x20) = M(f32, v14, 0x4);
    M(f32, vC, 0x24) = M(f32, v14, 0x8);
    M(s32, vC, 0x28) = 0;
    M(s32, vC, 0x2c) = 0;
}
