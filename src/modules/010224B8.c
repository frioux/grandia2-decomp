#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108214[];

void func_010224B8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 80);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        if (M(s32, v8, 0x4) >= 12) {
            (*(s32 *)v8)++;
        }
        break;
    case 2:
        if (M(s32, v8, 0x4) == 20) {
            (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(0, 5.0f, 5.0f, 1e+01f, 1e+01f, 0);
        }
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.05f);
        if (M(f32, v8, 0x8) <= 0.0f) {
            *(s32 *)v8 = 0;
        }
    }
    M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 1e+01f);
    M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) + 5e+01f);
    M(s32, v8, 0x4)++;
}
