#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];
extern u8 D_001082F8[];
extern s32 func_01641430(s32, s32, s32, s32);

void func_016411D8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    s32 v20[64];
    s32 v120;
    s32 v124;
    v8 = (a0 + 24);
    M(s32, a0, 0x7c) = ((((M(s32, v8, 0x34)) + (M(s32, v8, 0x2c))) - (M(s32, v8, 0x20))) + 10);
    v124 = *(s32 *)(M(s32, a0, 0x78));
    switch (M(s32, a0, 0xc84)) {
    case 142:
    case 143:
        v124 = M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v124]), 0x4);
        break;
    }
    v120 = 0;
    v4 = 1;
    while (v4 < 64) {
        v10 = (*(s32 (**)(s32, s32))D_00108114)(v124, v4);
        if (0.0f < M(f32, v10, 0xc)) {
            v20[v120++] = v10;
        }
        if (M(f32, v10, 0xc) < 0.0f) break;
        v4 = (v4 + 1);
    }
    if (!v120) {
        v10 = (*(s32 (**)(s32, s32))D_00108114)(v124, 1);
        v20[v120++] = v10;
        M(f32, v20[(v120 - 1)], 0xc) = 5.0f;
    }
    vC = (a0 + 128);
    while ((u32)(a0 + 0xc80) > vC) {
        func_01641430(vC, a0, ((u8 *)v20), v120);
        vC = (vC + 48);
    }
}
