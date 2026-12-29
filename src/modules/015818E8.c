#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod158CameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20;
    f32 v24;
    M(s32, a1, 0x4)++;
    v8 = ((M(s32, a1, 0xc)) + 0x108);
    vC = M(s32, *(s32 *)v8, 0x14);
    v10 = (vC + 4);
    switch (M(s32, a1, 0x8)) {
    case 0:
        v18 = ((M(s32, a1, 0xc)) + 128);
        v1C = ((M(s32, *(s32 *)v8, 0x18)) + 128);
        M(s32, v8, 0x4) = -64;
        M(f32, a0, 0x58) = 9e+02f;
        M(f32, a0, 0x34) = *(f32 *)v18;
        M(f32, a0, 0x38) = (M(f32, v18, 0x4) + 1.5e+02f);
        M(f32, a0, 0x3c) = M(f32, v18, 0x8);
        M(s32, a0, 0x4c) = 0x4000;
        v20 = (*(f32 *)v18 - *(f32 *)v1C);
        v24 = (M(f32, v18, 0x8) - M(f32, v1C, 0x8));
        M(s32, a0, 0x50) = (((s32)((((double)(atan2f(v20, v24))) * 65536.0) / 6.283184)) - ((M(s32, v8, 0x4)) * 30));
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) + (M(s32, v8, 0x4))) & 0xffff);
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 3.0f);
        v14 = (((M(s32, a1, 0x4)) * 0x8000) / ((M(s32, v10, 0xc0)) + 90));
        M(s32, a0, 0x4c) = (((s32)(((njCos(v14) * 0.5f) + 0.5f) * 7168.0f)) + 0x2400);
        break;
    case 2:
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    case 3:
        if (M(s32, a1, 0x4) < 121) {
            M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) + ((((M(s32, v8, 0x4)) * (120 - (M(s32, a1, 0x4)))) / 120) & 0xffff));
            M(f32, a0, 0x58) = (M(f32, a0, 0x58) + ((1.0f - (((f32)(M(s32, a1, 0x4))) / 1.2e+02f)) * 3.0f));
        }
        break;
    }
}
