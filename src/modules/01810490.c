#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01810490(s32 a0, s32 a1) {
    M(s32, a0, 0x1c) = ((M(s32, a0, 0x1c)) + 0x100);
    M(s32, a0, 0x1c) = ((M(s32, a0, 0x1c)) & 0xffff);
    switch (*(s32 *)a0) {
    case 1:
        M(f32, a1, 0xcc) = 1.0f;
        M(f32, a0, 0x14) = (M(f32, a0, 0x14) + ((M(f32, a1, 0x2c) - 5e+01f) / 16.0f));
        M(f32, a0, 0x20) = (M(f32, a0, 0x20) + (((M(f32, a1, 0x2c) - 5e+01f) / 16.0f) * 1.2f));
        M(f32, a0, 0x24) = (M(f32, a0, 0x24) + 0.01f);
        M(s32, a0, 0x4)++;
        if (M(s32, a0, 0x4) >= 16) {
            M(s32, a0, 0x4) = 0;
            *(s32 *)a0 = 2;
            EnvLightSetIntensity(M(s32, a0, 0x28), 1.0f);
        } else {
            EnvLightSetIntensity(M(s32, a0, 0x28), (((f32)(M(s32, a0, 0x4))) * 0.0625f));
        }
        break;
    case 2:
        M(f32, a0, 0x20) = (M(f32, a0, 0x20) + (((M(f32, a1, 0x2c) - 5e+01f) / 16.0f) * 1.2f));
        M(f32, a0, 0x24) = (M(f32, a0, 0x24) + 0.01f);
        M(s32, a0, 0x4)++;
        if (M(s32, a0, 0x4) >= 128) {
            M(s32, a0, 0x4) = 0;
            *(s32 *)a0 = 3;
        }
        break;
    case 3:
        M(f32, a0, 0x14) = (M(f32, a0, 0x14) + ((M(f32, a1, 0x2c) - 5e+01f) / 128.0f));
        M(f32, a0, 0x18) = (M(f32, a0, 0x18) - 0.03125f);
        M(s32, a0, 0x4)++;
        if (M(s32, a0, 0x4) >= 32) {
            *(s32 *)a0 = 0;
            M(s32, a1, 0xcc) = 0;
            EnvLightFree(M(s32, a0, 0x28));
        } else {
            M(f32, a1, 0xcc) = (((f32)(255 - ((M(s32, a0, 0x4)) * 8))) * 0.003921569f);
            EnvLightSetIntensity(M(s32, a0, 0x28), (1.0f - (((f32)(M(s32, a0, 0x4))) * 0.03125f)));
        }
        break;
    }
}
