#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01511DA8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = (a0 + 0xfe0);
    v10 = 0;
    vC = 0;
    while (vC < 10) {
        while (0.0f < *(f32 *)v8) {
            v8 = (v8 + 32);
            v10 = (v10 + 1);
            if (v10 >= 0x140) return;
        }
        *(f32 *)v8 = 1.0f;
        M(s32, v8, 0x4) = (((s32)((((f32)(syRand())) / 32768.0f) * 16.0f)) + 8);
        M(f32, v8, 0x14) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 12.0f);
        M(f32, v8, 0x18) = (((((f32)(syRand())) / 32768.0f) * 7.2000003f) + 3.6000001f);
        M(f32, v8, 0x1c) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 12.0f);
        M(f32, v8, 0x8) = (M(f32, a1, 0x10) + (M(f32, v8, 0x14) * 2.0f));
        M(f32, v8, 0xc) = (M(f32, a1, 0x14) + (M(f32, v8, 0x18) * 2.0f));
        M(f32, v8, 0x10) = (M(f32, a1, 0x18) + (M(f32, v8, 0x1c) * 2.0f));
        vC = (vC + 1);
    }
}
