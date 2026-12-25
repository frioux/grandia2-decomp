#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01062B40(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 144);
    v8 = 0;
    while (v8 < 64) {
        if (*(f32 *)v4 <= 0.0f) {
        } else {
            *(f32 *)v4 = (*(f32 *)v4 - 0.020833334f);
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x14));
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) - 0.05f);
            M(s32, v4, 0x18) = ((M(s32, v4, 0x18)) + (M(s32, v4, 0x1c)));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
