#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108114[];

void func_014C34A0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    if (!(M(s32, a1, 0x8))) {
        v8 = M(s32, a1, 0x10);
        vC = M(s32, v8, 0x14);
        *(Block12 *)((u8 *)&v10) = M(Block12, M(s32, a1, 0xc), 128);
        v14 = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        M(f32, a0, 0x58) = 9e+02f;
        M(f32, a0, 0x34) = v10;
        M(f32, a0, 0x38) = (v14 + 1e+02f);
        M(f32, a0, 0x3c) = v18;
        if (0x8000 < M(s32, a0, 0x28)) {
            M(s32, a0, 0x50) = (s32)((u8 *)&((struct { u8 b[0x600]; } *)(M(s32, a0, 0x50)))[M(s32, vC, 0x44)]);
        }
        if (0x7fff >= M(s32, a0, 0x28)) {
            M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) - ((M(s32, vC, 0x44)) * 0x600));
        }
        M(s32, a1, 0x8)++;
    }
}
