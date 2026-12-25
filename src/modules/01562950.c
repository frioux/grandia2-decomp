#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01562950(s32 a0) {
    s32 v4;
    v4 = 0;
    while (v4 < 128) {
        if (M(f32, a0, 0x30) < 0.0f) {
            M(f32, a0, 0x4) = (M(f32, a0, 0x4) + M(f32, a0, 0x30));
        }
        M(f32, a0, 0x30) = (M(f32, a0, 0x30) - 0.5f);
        v4 = (v4 + 1);
        a0 = (a0 + 64);
    }
}
