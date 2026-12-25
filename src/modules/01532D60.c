#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108114[];

void func_01532D60(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    if (!(M(s32, a1, 0x8))) {
        *(Block12 *)((u8 *)v10) = M(Block12, M(s32, a1, 0xc), 128);
        v10[1] = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        M(f32, a0, 0x58) = 3.2e+02f;
        M(f32, a0, 0x34) = v10[0];
        M(f32, a0, 0x38) = v10[1];
        M(f32, a0, 0x3c) = v10[2];
        M(s32, a0, 0x4c) = 0x4400;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
        M(s32, a0, 0x54) = 0x180;
        M(s32, a1, 0x8)++;
    }
}
