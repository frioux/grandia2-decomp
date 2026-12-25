#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_0193A338(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x194);
    vC = 0;
    for (; vC < 64; vC = (vC + 1), v8 = (v8 + 24)) {
        if (*(s32 *)v8 <= 0) continue;
        switch (*(s32 *)v8) {
        case 1:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.5f);
            if (1.0f <= M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = 1.0f;
                (*(s32 *)v8)++;
            }
            break;
        case 2:
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.083333336f);
            if (M(f32, v8, 0x4) <= 0.0f) {
                *(s32 *)v8 = 0;
            }
            break;
        }
    }
}
