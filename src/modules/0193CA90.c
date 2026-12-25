#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080C0[];
extern u8 D_001080DC[];
extern u8 D_001080E0[];
extern u8 D_00108138[];

void func_0193CA90(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 204);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    M(s32, v8, 0x1c) = 1;
    M(s32, v8, 0xc) = (*(s32 (**)(s32))D_001080C0)(0x30000);
    (*(s32 (**)(s32, f32, f32, f32, f32))D_001080DC)(M(s32, v8, 0xc), 1.0f, 0.5f, 0.5f, 1.5f);
    (*(s32 (**)(s32, f32, f32))D_001080E0)(M(s32, v8, 0xc), 2e+02f, 8e+02f);
    (*(s32 (**)(s32))D_00108138)(M(s32, v8, 0xc));
}
