#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod148CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    f32 vC;
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        v8 = M(s32, a1, 0xc);
        M(f32, a0, 0x58) = 8e+02f;
        M(f32, a0, 0x34) = M(f32, v8, 0x80);
        M(f32, a0, 0x38) = M(f32, UnitPartPosition(*(s32 *)v8, 1), 0x4);
        M(f32, a0, 0x3c) = M(f32, v8, 0x88);
        M(s32, a0, 0x4c) = 0x2000;
        M(s32, a0, 0x50) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        M(s32, a1, 0x4) = 0;
        break;
    case 2:
        if (M(s32, a1, 0x4) < 31) {
            vC = (1.0f - ((njCos((((M(s32, a1, 0x4)) * 0x8000) / 30)) * 0.5f) + 0.5f));
            M(f32, a0, 0x58) = ((vC * 8e+02f) + 8e+02f);
        }
        break;
    }
}
