#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108064[];
extern u8 D_00108140[];
extern f32 func_014B0C80(s32);
extern s32 func_014B1A80(s32, s32, s32);

s32 func_014B1038(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!(M(s32, a0, 0x8))) {
        return 0;
    }
    switch (*(s32 *)a0) {
    case 0:
        if (M(s32, a1, 0xc) == M(s32, a0, 0x4)) {
            (*(s32 (**)(s32, s32))D_00108140)(0x5a5, ((M(s32, a0, 0x8)) + 128));
            M(s32, a0, 0x4) = -1;
            (*(s32 *)a0)++;
        }
        break;
    case 1:
        vC = ((((M(s32, a0, 0x4)) + 12) / 24) + 8);
        v10 = ((((M(s32, a0, 0x4)) + 12) / 24) + 4);
        M(s32, a0, 0x4)++;
        if (M(s32, a0, 0x4) < 96) {
            M(s32, a0, 0x220) = ((M(s32, a0, 0x220)) - 21);
            M(s32, a0, 0x224) = ((M(s32, a0, 0x224)) + 10);
        }
        v8 = 0;
        while (v8 < 12) {
            M(s32, a0, 0x21c) = ((M(s32, a0, 0x21c)) - (func_014B1A80((s32)((u8 *)&((struct { u8 pad[12]; struct { u8 b[44]; } e[1]; } *)a0)->e[v8]), M(s32, a0, 0x4), vC)));
            v8 = (v8 + 1);
        }
        M(f32, M(s32, a0, 0x8), 0x10) = (func_014B0C80(M(s32, a0, 0x4)) * 0.5f);
        M(f32, M(s32, a0, 0x8), 0x14) = 2.0f;
        M(f32, M(s32, a0, 0x8), 0x18) = 2.0f;
        M(f32, M(s32, a0, 0x8), 0x1c) = 1.5f;
        if (M(s32, a0, 0x4) == 64) {
            (*(s32 (**)(s32, s32, s32))D_00108064)(M(s32, a1, 0x18), M(s32, a0, 0x8), M(s32, M(s32, a0, 0x8), 0xa8));
        }
        if (!(M(s32, a0, 0x21c))) {
            (*(s32 *)a0)++;
        }
        break;
    case 2:
        M(f32, M(s32, a0, 0x8), 0x10) = M(f32, M(s32, a0, 0x8), 0x14) = M(f32, M(s32, a0, 0x8), 0x18) = M(f32, M(s32, a0, 0x8), 0x1c) = 0.0f;
        M(s32, a0, 0x8) = 0;
        return 1;
    }
    return 0;
}
