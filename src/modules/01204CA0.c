#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01204CA0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (M(f32, a1, 0x44) < (((f32)((u32)(M(s32, M(s32, a1, 0xc), 0x4)))) - 1.0f)) {
        M(f32, a1, 0x44) = (M(f32, a1, 0x44) + 0.5f);
    }
    M(f32, a1, 0x4a8) = (M(f32, a1, 0x4a8) - 0.008333334f);
    v8 = 16;
    vC = (a1 + 0x4ac);
    v10 = (a1 + 0x6ec);
    while (((u32)vC < v10)) {
        if (0.0f < M(f32, vC, 0x20)) {
            *(f32 *)vC = (*(f32 *)vC + M(f32, vC, 0xc));
            M(f32, vC, 0x4) = (M(f32, vC, 0x4) + M(f32, vC, 0x10));
            M(f32, vC, 0x8) = (M(f32, vC, 0x8) + M(f32, vC, 0x14));
            M(s32, vC, 0x18) = ((M(s32, vC, 0x18)) + (M(s32, vC, 0x1c)));
            M(f32, vC, 0x20) = (M(f32, vC, 0x20) - 0.008333334f);
            M(f32, vC, 0x10) = (M(f32, vC, 0x10) - 0.5f);
            if (M(f32, vC, 0x4) < 0.0f) {
                M(f32, vC, 0x4) = (M(f32, vC, 0x4) * -1.0f);
                M(f32, vC, 0x10) = (M(f32, vC, 0x10) * -0.8f);
            }
        } else {
            v8 = (v8 - 1);
        }
        vC = (vC + 36);
    }
    if (!((!(M(f32, a1, 0x44) >= (((f32)((u32)(M(s32, M(s32, a1, 0xc), 0x4)))) - 1.0f)) || v8) || !(M(f32, a1, 0x4a8) <= 0.0f))) {
        M(s32, a0, 0x50)++;
        M(s32, a0, 0x54) = 0;
    }
}
