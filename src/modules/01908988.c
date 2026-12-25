#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080C4[];
extern u8 D_001080D8[];
extern u8 D_0010822C[];

void func_01908988(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 48);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
    case 3:
    case 5:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.25f);
        if (1.0f <= M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
            (*(s32 *)v8)++;
        }
        break;
    case 2:
    case 4:
    case 6:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.083333336f);
        if (M(f32, v8, 0x4) <= 0.0f) {
            M(s32, v8, 0x4) = 0;
            (*(s32 *)v8)++;
            if (*(s32 *)v8 >= 7) {
                *(s32 *)v8 = 0;
                (*(s32 (**)(s32))D_001080C4)(M(s32, v8, 0x8));
                M(s32, v8, 0x8) = -1;
                return;
            } else {
                (*(s32 (**)(s32, s32))D_0010822C)(0x12f, 0);
            }
        }
        break;
    }
    if (M(s32, v8, 0x8) >= 0) {
        (*(s32 (**)(s32, f32))D_001080D8)(M(s32, v8, 0x8), (M(f32, v8, 0x4) * 0.5f));
    }
}
