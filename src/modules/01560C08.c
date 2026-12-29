#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01560C08(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v10 = (s32)((u8 *)&((struct { u8 pad[8]; struct { u8 b[68]; } e[1]; } *)a0)->e[a1]);
    vC = M(s32, v10, 0x40) = func_0010F410(0x2000);
    v8 = 0;
    while (v8 < 128) {
        v14 = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * 2.0f) * (((f32)(syRand())) / 32768.0f));
        M(f32, vC, 0x30) = (((v14 + 1.0f) * 8.0f) - 4.0f);
        M(f32, vC, 0x4) = (M(f32, v10, 0x20) + (M(f32, v10, 0x14) * v14));
        v14 = (1.0f - __builtin_fabsf(v14));
        *(f32 *)vC = (M(f32, v10, 0x1c) + (((M(f32, v10, 0x10) * v14) * 1.42f) * ((((f32)(syRand())) / 32768.0f) - 0.5f)));
        M(f32, vC, 0x8) = (M(f32, v10, 0x24) + (((M(f32, v10, 0x10) * v14) * 1.42f) * ((((f32)(syRand())) / 32768.0f) - 0.5f)));
        M(f32, vC, 0xc) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 6e+01f);
        M(f32, vC, 0x10) = (-1e+01f - ((((f32)(syRand())) / 32768.0f) * 4e+01f));
        M(f32, vC, 0x18) = (-1e+01f - ((((f32)(syRand())) / 32768.0f) * 4e+01f));
        M(f32, vC, 0x1c) = (((((f32)(syRand())) / 32768.0f) * 4e+01f) + 1e+01f);
        M(f32, vC, 0x24) = (((((f32)(syRand())) / 32768.0f) * 4e+01f) + 1e+01f);
        M(f32, vC, 0x28) = (((((f32)(syRand())) / 32768.0f) * 4e+01f) + 1e+01f);
        M(f32, vC, 0x14) = M(f32, vC, 0x20) = M(f32, vC, 0x2c) = 0.0f;
        M(s32, vC, 0x34) = ((s32)(((((f32)(syRand())) / 32768.0f) - 0.5f) * 1024.0f));
        M(s32, vC, 0x38) = ((s32)((((f32)(syRand())) / 32768.0f) * 65535.0f));
        M(s32, vC, 0x3c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65535.0f));
        v8 = (v8 + 1);
        vC = (vC + 64);
    }
    v14 = (((f32)(syRand())) / 32768.0f);
    if (v14 < 0.33f) {
        SePlayHeld(0x5ed, (v10 + 28));
        return;
    }
    if (v14 < 0.66f) {
        SePlayHeld(0x5ee, (v10 + 28));
        return;
    }
    SePlayHeld(0x5ef, (v10 + 28));
}
