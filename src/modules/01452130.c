#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01452130(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x2f8);
    v8 = 0;
    while (v8 < 16) {
        if (0.0f < *(f32 *)v4) {
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + *(f32 *)v4);
            M(s32, v4, 0x10)++;
            if (M(s32, v4, 0x10) >= 32) {
                *(s32 *)v4 = 0;
            }
        }
        v8 = (v8 + 1);
        v4 = (v4 + 24);
    }
}
