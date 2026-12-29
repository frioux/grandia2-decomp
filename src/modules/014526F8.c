#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014526F8(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = (a0 + 0x48c);
    v8 = 0;
    while (v8 < 128) {
        if (*(s32 *)v4 == 1) {
            vC = (((((f32)(syRand())) / 32768.0f) * 2.0f) + 2.0f);
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 0.75f));
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) - vC);
            M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) + ((((((f32)(syRand())) / 32768.0f) - 0.5f) * 0.75f) + 0.075f));
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x14));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + vC);
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
            M(s32, v4, 0x4)++;
            if (M(f32, v4, 0x18) <= 0.0f) {
                *(s32 *)v4 = 0;
            }
            if (M(s32, v4, 0x4) >= 24) {
                M(s32, v4, 0x4) = 0;
            }
        }
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
