#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01440E90(s32 a0) {
    f32 v4;
    v4 = (((((f32)(syRand())) / 32768.0f) * 2.0f) + 2.0f);
    M(f32, a0, 0x18) = (M(f32, a0, 0x18) - v4);
    M(f32, a0, 0x14) = (M(f32, a0, 0x14) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 0.75f));
    M(f32, a0, 0x1c) = (M(f32, a0, 0x1c) + ((((((f32)(syRand())) / 32768.0f) - 0.5f) * 0.75f) + 0.05f));
    M(f32, a0, 0x8) = (M(f32, a0, 0x8) + M(f32, a0, 0x14));
    M(f32, a0, 0xc) = (M(f32, a0, 0xc) + v4);
    M(f32, a0, 0x10) = (M(f32, a0, 0x10) + M(f32, a0, 0x1c));
    if (M(f32, a0, 0x18) <= 0.0f) {
        *(s32 *)a0 = 0;
    }
    M(s32, a0, 0x4)++;
    if (M(s32, a0, 0x4) >= 24) {
        M(s32, a0, 0x4) = 0;
    }
}
