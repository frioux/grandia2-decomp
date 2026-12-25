#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001081D8[];
extern u8 D_00108214[];
extern u8 D_001082F8[];
extern s32 func_013511D0();
extern s32 func_01351820(s32);
extern s32 func_01352520();

void func_013515E8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 180);
    if (M(f32, v4, 0x1c) <= 0.0f) {
    } else {
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + -1.0f);
        *(f32 *)v4 = (*(f32 *)v4 + M(f32, v4, 0x10));
        M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x14));
        M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x18));
        if (1.0f <= M(f32, v4, 0x1c)) {
            v8 = ((*(s32 *)D_001082F8) + ((M(s32, a0, 0x58)) * 0x254));
            if (M(f32, v4, 0x4) <= 2e+01f) {
                M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 0.0625f);
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 32, a0, func_01352520);
                (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(20, 1e+01f, 5.0f, 5.0f, 2.0f, 0);
                func_01351820(a0);
                M(s32, a0, 0x104) = func_013511D0;
            }
            M(s32, v4, 0xc) = (((M(s32, v4, 0xc)) + 0x1000) & 0xffff);
        } else {
            M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 0.0625f);
            if (M(f32, v4, 0x1c) <= 0.0f) {
                v8 = M(s32, a0, 0x118);
                M(s32, v4, 0x1c) = 0;
                (*(s32 (**)(s32))D_001081D8)(M(s32, v8, 0xa8));
            }
        }
    }
}
