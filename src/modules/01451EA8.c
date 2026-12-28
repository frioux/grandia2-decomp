#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01451EA8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x2f8);
    v8 = 0;
    while (v8 < 16) {
        if (*(f32 *)v4 <= 0.0f) break;
        v8 = (v8 + 1);
        v4 = (v4 + 24);
    }
    if (v8 >= 16) return;
    *(f32 *)v4 = (((((f32)(syRand())) / 32768.0f) * 32.0f) + 8.0f);
    M(f32, v4, 0x4) = (((((((f32)(syRand())) / 32768.0f) - 0.5f) * 175.0f) * 2.0f) + M(f32, M(s32, a0, 0x4), 0x8));
    M(f32, v4, 0x8) = (((((f32)(syRand())) / 32768.0f) * 512.0f) + 128.0f);
    M(f32, v4, 0xc) = (((((((f32)(syRand())) / 32768.0f) - 0.5f) * 175.0f) * 2.0f) + M(f32, M(s32, a0, 0x4), 0x10));
    M(s32, v4, 0x10) = 0;
    M(s32, v4, 0x14) = 49;
    if (v8 & 1) {
        M(s32, v4, 0x14) = ((M(s32, v4, 0x14)) | 4);
    }
    if (v8 & 2) {
        M(s32, v4, 0x14) = ((M(s32, v4, 0x14)) | 8);
    }
}
