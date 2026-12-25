#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_010091C0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 108);
    vC = 0;
    for (; vC < 4; vC = (vC + 1), v8 = (v8 + 24)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.5f);
        if (M(f32, v8, 0x4) > (((f32)((u32)(M(s32, M(s32, v4, 0x68), 0x4)))) - 1.0f)) {
            M(s32, v8, 0x4) = 0;
        }
    }
}
