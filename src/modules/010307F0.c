#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod103UnitCallback(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = ((M(s32, a0, 0x11c)) + 0x1c0);
    v4 = 0;
    while (v4 < 4) {
        if (*(f32 *)v8 <= 0.0f) {
        } else {
            *(f32 *)v8 = (*(f32 *)v8 - 0.0625f);
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.05f);
        }
        v4 = (v4 + 1);
        v8 = (v8 + 24);
    }
    v8 = M(s32, a0, 0x11c);
    v4 = 0;
    while (v4 < 16) {
        if (*(f32 *)v8 <= 0.0f) {
        } else {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + M(f32, v8, 0x10));
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x14));
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
            M(f32, v8, 0x10) = (M(f32, v8, 0x10) * 0.95f);
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) * 0.95f);
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) * 0.95f);
            *(f32 *)v8 = (*(f32 *)v8 - 0.041666668f);
        }
        v4 = (v4 + 1);
        v8 = (v8 + 28);
    }
}
