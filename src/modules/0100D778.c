#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[13]; } Block52;

extern u8 D_00108114[];
extern u8 D_00108234[];

void func_0100D778(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 120);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 1;
    M(s32, v8, 0x8) = 0;
    vC = M(s32, a0, 0x120);
    v10[0] = M(s32, vC, 0x28);
    M(Block52, v8, 36) = *(Block52 *)((*(s32 (**)(s32, s32))D_00108234)(M(s32, a0, 0x20), ((u8 *)v10)));
    M(s32, v8, 0x54) = 0;
    M(s32, v8, 0x24) = ((M(s32, v8, 0x24)) & 0xfffffff8);
    M(f32, v8, 0x2c) = M(f32, v8, 0x30) = M(f32, v8, 0x34) = 0.0f;
    M(s32, v8, 0x38) = M(s32, v8, 0x3c) = M(s32, v8, 0x40) = 0;
    M(f32, v8, 0x44) = M(f32, v8, 0x48) = M(f32, v8, 0x4c) = 1.0f;
    v10[1] = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, M(s32, vC, 0x28));
    M(f32, v8, 0xc) = *(f32 *)v10[1];
    M(f32, v8, 0x10) = M(f32, v10[1], 0x4);
    M(f32, v8, 0x14) = M(f32, v10[1], 0x8);
    M(f32, v8, 0x18) = 3e+01f;
    M(f32, v8, 0x1c) = ((f32)(M(s32, a0, 0xa8)));
    M(s32, v8, 0x20) = 0;
    M(s32, v8, 0x58) = 0;
    M(s32, v8, 0x64) = 0;
    M(s32, v8, 0x68) = -1;
}
