#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlFrameCountPtr[];

void func_010434F0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 172);
    v8 = 0;
    for (; v8 < 4; v8 = (v8 + 1), v4 = (v4 + 40)) {
        if (*(f32 *)v4 <= 0.0f) continue;
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) + (njSin(M(s32, v4, 0x18)) * M(f32, v4, 0x1c)));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njCos(M(s32, v4, 0x18)) * M(f32, v4, 0x1c)));
        M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * 0.95f);
        if (M(f32, v4, 0x4) < 1.0f) {
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.125f);
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + 0.125f);
            *(f32 *)v4 = (*(f32 *)v4 + 0.125f);
            if (1.0f < *(f32 *)v4) {
                *(f32 *)v4 = 1.0f;
            }
        } else {
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.03125f);
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + 0.015625f);
            *(f32 *)v4 = (*(f32 *)v4 - 0.015625f);
        }
        if (!((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 1)) {
            M(s32, v4, 0x20)++;
            if (M(s32, v4, 0x20) >= 4) {
                M(s32, v4, 0x20) = 0;
            }
        }
    }
}
