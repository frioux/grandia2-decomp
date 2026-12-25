#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_001080C0[];
extern u8 D_001080D4[];
extern u8 D_001080DC[];
extern u8 D_001080E0[];

void func_01810330(s32 a0, s32 a1) {
    s32 v8;
    v8 = a1;
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(Block12, v8, 8) = *(Block12 *)a0;
    M(s32, v8, 0x14) = 0;
    M(f32, v8, 0x18) = 1.0f;
    M(s32, v8, 0x1c) = 0;
    M(s32, v8, 0x20) = 0;
    M(s32, v8, 0x24) = 0;
    M(s32, v8, 0x28) = (*(s32 (**)(s32))D_001080C0)(0x50000);
    (*(s32 (**)(s32, f32, f32, f32))D_001080D4)(M(s32, v8, 0x28), M(f32, v8, 0x8), (M(f32, v8, 0xc) + 1.6e+02f), M(f32, v8, 0x10));
    (*(s32 (**)(s32, f32, f32, f32, f32))D_001080DC)(M(s32, v8, 0x28), 1.0f, 1.0f, 0.5f, 0.4f);
    (*(s32 (**)(s32, f32, f32))D_001080E0)(M(s32, v8, 0x28), 3.2e+02f, 6.4e+02f);
}
