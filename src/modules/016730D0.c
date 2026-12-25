#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_016730D0(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 0x7b8);
    v4 = 0;
    while (v4 < 0x100) {
        if (*(f32 *)v8 <= 0.0f) {
        } else {
            *(f32 *)v8 = (*(f32 *)v8 - M(f32, v8, 0x4));
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) + M(f32, v8, 0x20));
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) + (M(f32, v8, 0x24) - 2.0f));
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) + M(f32, v8, 0x28));
            M(f32, v8, 0x20) = (M(f32, v8, 0x20) * 0.95f);
            M(f32, v8, 0x24) = (M(f32, v8, 0x24) * 0.95f);
            M(f32, v8, 0x28) = (M(f32, v8, 0x28) * 0.95f);
            M(s32, v8, 0xc) = ((M(s32, v8, 0xc)) + (M(s32, v8, 0x10)));
        }
        v4 = (v4 + 1);
        v8 = (v8 + 44);
    }
}
