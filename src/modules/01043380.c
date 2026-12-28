#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01043380(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 172);
    v8 = 0;
    while (v8 < 4) {
        *(f32 *)v4 = 0.4f;
        M(s32, v4, 0x4) = 0;
        M(f32, v4, 0x8) = 1.0f;
        M(s32, v4, 0xc) = 0;
        M(f32, v4, 0x10) = M(f32, a0, 0x80);
        M(f32, v4, 0x14) = M(f32, a0, 0x88);
        if (v8 < 2) {
            M(s32, v4, 0x18) = ((M(s32, a0, 0xa8)) + (!v8 ? 0x2000 : 0x6000));
            M(s32, v4, 0x24) = 0;
        } else {
            M(s32, v4, 0x18) = ((M(s32, a0, 0xa8)) - (v8 == 2 ? 0x2000 : 0x6000));
            M(s32, v4, 0x24) = 1;
        }
        M(f32, v4, 0x1c) = 2.0f;
        M(s32, v4, 0x20) = v8;
        v8 = (v8 + 1);
        v4 = (v4 + 40);
    }
}
