#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108114[];

void func_01A02710(s32 a0, s32 a1) {
    if (!(M(s32, a1, 0x8))) {
        M(f32, a0, 0x58) = 3.5e+02f;
        M(Block12, a0, 52) = *(Block12 *)((*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 30));
        M(s32, a0, 0x4c) = 0x2200;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x6800) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
