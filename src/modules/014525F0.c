#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void FxMod145Spawn2(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = (a1 + 0x48c);
    vC = 0;
    while (vC < 128) {
        if (!*(s32 *)v8) {
            break;
        }
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
    if (vC >= 128) {
    } else {
        *(s32 *)v8 = 1;
        M(s32, v8, 0x4) = 0;
        M(f32, v8, 0x8) = *(f32 *)a0;
        M(f32, v8, 0xc) = M(f32, a0, 0x4);
        M(f32, v8, 0x10) = M(f32, a0, 0x8);
        M(s32, v8, 0x14) = 0;
        M(f32, v8, 0x18) = 512.0f;
        M(s32, v8, 0x1c) = 0;
    }
}
