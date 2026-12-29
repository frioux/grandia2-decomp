#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod113CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(s32, a0, 0x54) = -0x800;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    case 1:
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(f32, a0, 0x40) = (*(f32 *)vC + (njSin(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1000)) * 1024.0f));
        M(f32, a0, 0x48) = (M(f32, vC, 0x8) + (njCos(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1000)) * 1024.0f));
        if (((M(s32, a1, 0x4)) & 2)) {
            M(f32, a0, 0x38) = ((M(f32, v8, 0x4) + 1e+02f) + ((njCos(((M(s32, a1, 0x4)) * 0x400)) + 1.0f) * 5e+01f));
            M(f32, a0, 0x44) = (((njCos(((M(s32, a1, 0x4)) * 0x400)) + 1.0f) * 5e+01f) + 3e+02f);
        } else {
            M(f32, a0, 0x38) = ((M(f32, v8, 0x4) + 1e+02f) - ((njCos(((M(s32, a1, 0x4)) * 0x400)) + 1.0f) * 5e+01f));
            M(f32, a0, 0x44) = (3e+02f - ((njCos(((M(s32, a1, 0x4)) * 0x400)) + 1.0f) * 5e+01f));
        }
        M(s32, a1, 0x4)++;
        if (M(s32, a1, 0x4) >= 32) {
            M(s32, a1, 0x8)++;
        }
        break;
    }
}
