#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_00101970[];
extern u8 D_00108114[];
extern u8 D_00108118[];
extern u8 D_001082F8[];

void func_01500C68(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    v8 = (s32)((u8 *)&((struct { u8 pad[192]; struct { u8 b[0x1b8]; } e[1]; } *)a0)->e[a1]);
    vC = 0;
    while (vC < 11) {
        if (!(*(s32 *)v8)) break;
        vC = (vC + 1);
        v8 = (v8 + 40);
    }
    if (vC >= 11) return;
    *(s32 *)v8 = 1;
    M(s32, v8, 0xc) = 0;
    M(f32, v8, 0x1c) = -8.0f;
    vC = (*(s32 (**)(s32, s32))D_00108114)(a1, 1);
    v10 = (M(f32, ((a1 * 0x254) + (*(s32 *)D_001082F8)), 0x70) * 1.25f);
    v14 = (((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f);
    M(f32, v8, 0x10) = (*(f32 *)vC + ((*(f32 (**)(s32))D_00100A44)(((s32)(v14 * 65536.0f))) * v10));
    M(f32, v8, 0x18) = (M(f32, vC, 0x8) + ((*(f32 (**)(s32))D_00100598)(((s32)(v14 * 65536.0f))) * v10));
    M(f32, v8, 0x14) = ((*(f32 (**)(s32))D_00108118)(a1) + 2e+02f);
}
