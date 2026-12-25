#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108114[];

void func_01602B40(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(Block12 *)((u8 *)&v10) = M(Block12, M(s32, a1, 0xc), 128);
        v14 = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        M(f32, a0, 0x58) = 7.2e+02f;
        M(f32, a0, 0x34) = v10;
        M(f32, a0, 0x38) = (v14 + 1e+02f);
        M(f32, a0, 0x3c) = v18;
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    }
}
