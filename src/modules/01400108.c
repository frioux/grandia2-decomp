#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00100AA4[];
extern u8 D_00101970[];
extern u8 D_00108114[];
extern u8 D_001082F8[];

void func_01400108(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a0, 0x120);
    M(Block12, a1, 252) = *(Block12 *)((*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 6));
    M(Block12, a1, 0x108) = *(Block12 *)((*(s32 (**)(s32, s32))D_00108114)(M(s32, a1, 0xe4), 1));
    M(f32, a1, 0x108) = (M(f32, a1, 0x108) - M(f32, a1, 0xfc));
    M(f32, a1, 0x10c) = (M(f32, a1, 0x10c) - M(f32, a1, 0x100));
    M(f32, a1, 0x110) = (M(f32, a1, 0x110) - M(f32, a1, 0x104));
    M(f32, a1, 0xf4) = (*(f32 (**)(s32))D_00100AA4)((a1 + 0x108));
    M(f32, a1, 0xf8) = ((f32)(M(s16, v8, 0x1b4)));
    vC = (a1 + 0x114);
    v10 = (a1 + 0xd14);
    while (((u32)vC < v10)) {
        M(s32, vC, 0x10) = 0;
        vC = (vC + 24);
    }
    M(s32, a1, 0xd14) = 0;
    M(s32, a1, 0xd18) = 0;
    M(Block12, a1, 0xd1c) = M(Block12, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)D_001082F8)), 128);
    M(s32, a1, 0xd28) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65536.0f));
    M(s32, a1, 0xd2c) = 0;
}
