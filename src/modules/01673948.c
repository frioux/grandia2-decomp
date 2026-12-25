#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_001081D4[];
extern u8 D_001081DC[];

void func_01673948(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = (a0 + 56);
    v14 = 0;
    while (v14 < 16) {
        if (!(*(s32 *)v10)) break;
        v14 = (v14 + 1);
        v10 = (v10 + 60);
    }
    if (v14 >= 16) return;
    *(s32 *)v10 = (M(s32, a0, 0x18) < 11 ? 1 : 2);
    M(s32, v10, 0x4) = 0;
    M(s32, v10, 0x8) = 0;
    M(f32, v10, 0xc) = 5e+01f;
    M(s32, v10, 0x10) = 0;
    M(Block12, v10, 24) = *(Block12 *)a2;
    M(Block12, v10, 36) = *(Block12 *)a1;
    M(Block12, v10, 48) = *(Block12 *)a3;
    M(s32, v10, 0x14) = (*(s32 (**)(s32, s32, s32, s32, f32, f32))D_001081D4)((v10 + 24), 0, 24, 4, 0.0f, 3e+01f);
    (*(s32 (**)(s32, u32, s32))D_001081DC)(M(s32, v10, 0x14), 0xffa0a0ff, 0x6010e0);
}
