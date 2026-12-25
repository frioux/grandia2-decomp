#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108114[];

void func_016923C8(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20;
    if (!(M(s32, a1, 0x8))) {
        *(Block12 *)((u8 *)v10) = M(Block12, M(s32, a1, 0xc), 128);
        v10[1] = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        v20 = ((M(f32, M(s32, a1, 0xc), 0x70) / -1e+02f) + 3.8f);
        if (v20 < 1.8f) {
            v20 = 1.8f;
        }
        M(f32, a0, 0x58) = ((M(f32, M(s32, a1, 0xc), 0x70) * 2.0f) * v20);
        M(f32, a0, 0x34) = v10[0];
        M(f32, a0, 0x38) = v10[1];
        M(f32, a0, 0x3c) = v10[2];
        M(s32, a0, 0x4c) = 0x2c00;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
