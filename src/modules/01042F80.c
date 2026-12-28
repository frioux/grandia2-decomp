#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01042F80(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 44);
    v8 = 0;
    while (v8 < 4) {
        *(f32 *)v4 = 0.4f;
        M(f32, v4, 0x4) = ((((f32)v8) * 0.2f) + -0.4f);
        M(f32, v4, 0x8) = ((M(f32, a0, 0x80) - 2e+01f) + ((((f32)(syRand())) / 32768.0f) * 4e+01f));
        M(f32, v4, 0xc) = (((((f32)(syRand())) / 32768.0f) * 1e+02f) + 5e+01f);
        M(f32, v4, 0x10) = ((M(f32, a0, 0x88) - 2e+01f) + ((((f32)(syRand())) / 32768.0f) * 4e+01f));
        M(s32, v4, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        M(s32, v4, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        M(s32, v4, 0x1c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
