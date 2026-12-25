#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01043228(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 44);
    v8 = 0;
    while (v8 < 4) {
        if (*(f32 *)v4 <= 0.0f) {
        } else if (M(f32, v4, 0x4) < 1.0f) {
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.0625f);
            *(f32 *)v4 = (*(f32 *)v4 + 0.0625f);
            if (1.0f < *(f32 *)v4) {
                *(f32 *)v4 = 1.0f;
            }
        } else {
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.0625f);
            *(f32 *)v4 = (*(f32 *)v4 - 0.03125f);
        }
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
